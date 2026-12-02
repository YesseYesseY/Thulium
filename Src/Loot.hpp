#pragma once
#include "Engine/DataTable.hpp"
#include "Engine/KismetMathLibrary.hpp"
#include "FortniteGame/FortLootTierData.hpp"
#include "FortniteGame/FortLootPackageData.hpp"
#include "FortniteGame/ItemAndCount.hpp"
#include "FortniteGame/BuildingItemCollectorActor.hpp"
#include "FortniteGame/FortKismetLibrary.hpp"

// Idk where else to put this, there isn't really a AFortLootThingy or whatever, closest thing is UFortKismetLibrary::PickLootDrops

static int32 RandomWeightedIndex(const std::vector<float>& Vec)
{
    float TotalWeight = 0.0f;
    for (float Weight : Vec)
        TotalWeight += Weight;

    float Randy = UKismetMathLibrary::RandomFloatInRange(0, TotalWeight);
    float Total = 0.0f;

    for (int32 i = 0; i < Vec.size(); i++)
    {
        float Weight = Vec[i];
        Total += Weight;
        if (Total >= Randy)
        {
            return i;
        }
    }

    return 0;
}

template <typename T>
struct WeightedArray
{
    std::vector<T> Items;
    float TotalWeight;

    void Add(T Item)
    {
        Items.push_back(Item);
        TotalWeight += Item.Weight;
    }

    T& RandomItem()
    {
        float Randy = UKismetMathLibrary::RandomFloatInRange(0, TotalWeight);
        float Total = 0.0f;

        for (auto& Item : Items)
        {
            Total += Item.Weight;
            if (Total >= Randy)
            {
                return Item;
            }
        }

        return Items[0];
    }

    T& RandomItemTiered(int32 Tier)
    {
        float TotalTierWeight = 0.0f;
        for (auto& Item : Items)
            if (Item.Tier == Tier)
                TotalTierWeight += Item.Weight;

        float Randy = UKismetMathLibrary::RandomFloatInRange(0, TotalTierWeight);
        float Total = 0.0f;

        for (auto& Item : Items)
        {
            if (Item.Tier != Tier)
                continue;

            Total += Item.Weight;
            if (Total >= Randy)
            {
                return Item;
            }
        }

        return Items[0];
    }
};

struct LTData
{
    float Weight;
    int32 Tier;
    std::string LootPackage;
    std::vector<int32> WeightArray;
    std::vector<int32> MinArray;
    bool PointsToWorldList;

    LTData()
    {
    }

    LTData(FFortLootTierData* Data)
        : Weight(Data->Weight)
        , Tier(Data->LootTier)
        , LootPackage(Data->LootPackage.ToString())
        , PointsToWorldList(LootPackage.starts_with("WorldList."))
    {
        for (int32 thing : Data->LootPackageCategoryWeightArray)
            WeightArray.push_back(thing);

        for (int32 thing : Data->LootPackageCategoryMinArray)
            MinArray.push_back(thing);
    }
};

struct LPData
{
    float Weight;
    int32 Count;
    std::string LootPackageCall;
    UFortItemDefinition* ItemDefinition;

    LPData(FFortLootPackageData* Data)
        : Weight(Data->Weight)
        , Count(Data->Count)
        , LootPackageCall(Data->LootPackageCall.ToString())
        , ItemDefinition(Data->ItemDefinition.Get())
    {
    }
};

// LTD stuffs
// NumLootPackageDrops = Same as LPCMinA combined TODO check examples where it's not an integer
// LootPackageCategoryWeightArray = Chance it processes that index in the package
// LootPackageCategoryMinArray = How many times it processes it
// LootPackageCategoryMaxArray = TODO check examples where it's not filled with -1
// MinWorldLevel/MaxWorldLevel = TODO check if used in BR
// LootTier = TODO I forgot what uses this
// bAllowBonusLootDrops = TODO check if used in BR

namespace Loot
{
    extern inline std::unordered_map<FName, WeightedArray<LTData>> LTDs = {};
    extern inline std::unordered_map<std::string, WeightedArray<LPData>> LPDs = {};
    extern inline std::vector<float> VendingRarityWeights = { 10.0f, 20.0f, 20.0f, 7.5f, 5.0f };

    static void AddData(UDataTable* DataTable)
    {
        if (!DataTable)
            return;

        if (DataTable->RowStruct == FFortLootTierData::StaticStruct())
        {
            for (auto& Thing : DataTable->RowMap)
            {
                auto Data = (FFortLootTierData*)Thing.Value();
                LTDs[Data->TierGroup].Add(LTData(Data));
            }
        }
        else if (DataTable->RowStruct == FFortLootPackageData::StaticStruct())
        {
            for (auto& Thing : DataTable->RowMap)
            {
                auto Data = (FFortLootPackageData*)Thing.Value();
                LPDs[Data->LootPackageID.ToString()].Add(LPData(Data));
            }
        }
    }

#define ADD_WL() \
        int32 Count = WL.Count; \
        auto ItemDef = WL.ItemDefinition; \
        if (!ItemDef || !Count) continue; \
        int32 MaxStackSize = ItemDef->MaxStackSize; \
        for (auto& thing : Ret) \
        { \
            if (thing.Item == ItemDef && thing.Count < MaxStackSize) \
            { \
                int32 ToAdd = std::min(MaxStackSize - thing.Count, Count); \
                thing.Count += ToAdd; \
                Count -= ToAdd; \
            } \
        } \
        while (Count > 0) \
        { \
            int32 NewCount = std::min(Count, MaxStackSize); \
            Ret.push_back(FItemAndCount(ItemDef, NewCount)); \
            Count -= NewCount; \
        }

    static std::vector<FItemAndCount> PickLoot(FName TierGroup, int32 Tier = -1)
    {
        std::vector<FItemAndCount> Ret;

        if (!LTDs.contains(TierGroup))
        {
            MsgBox("TierGroup '{}' not found", TierGroup.ToString());
            return Ret;
        }

        auto& LT = Tier == -1 ? LTDs[TierGroup].RandomItem() : LTDs[TierGroup].RandomItemTiered(Tier);
        auto& LP = LPDs[LT.LootPackage];

        if (LT.PointsToWorldList)
        {
            for (int32 i = 0; i < LT.MinArray[0]; i++)
            {
                auto& WL = LP.RandomItem();
                ADD_WL();
            }
            return Ret;
        }

        for (int32 i = 0; i < LT.WeightArray.size(); i++)
        {
            if (!LT.WeightArray[i]) continue;

            for (int32 j = 0; j < LT.MinArray[i]; j++)
            {
                auto& WL = LPDs[LP.Items[i].LootPackageCall].RandomItem();
                ADD_WL();
            }
        }

        return Ret;
    }

    static void PickVendingLoot(ABuildingItemCollectorActor* Vending)
    {
        if (Vending->ItemCollections[0].OutputItem)
            return;

        int32 Tier = RandomWeightedIndex(VendingRarityWeights);
        Vending->StartingGoalLevel = Tier;

        for (int32 i = 0; i < 3; i++)
        {
            auto Loot = PickLoot(Vending->DefaultItemLootTierGroupName, Tier);
            Vending->ItemCollections.Get<FColletorUnitInfo>(i).OutputItem = (UFortWorldItemDefinition*)Loot[0].Item;
        }
    }
}
