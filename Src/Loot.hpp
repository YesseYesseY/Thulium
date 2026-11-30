#pragma once
#include "Engine/DataTable.hpp"
#include "Engine/KismetMathLibrary.hpp"
#include "FortniteGame/FortLootTierData.hpp"
#include "FortniteGame/FortLootPackageData.hpp"
#include "FortniteGame/ItemAndCount.hpp"

// Idk where else to put this, there isn't really a AFortLootThingy or whatever, closest thing is UFortKismetLibrary::PickLootDrops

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
};

struct LTData
{
    float Weight;
    std::string LootPackage;
    std::vector<int32> WeightArray;
    std::vector<int32> MinArray;
    bool PointsToWorldList;

    LTData()
    {
    }

    LTData(FFortLootTierData* Data)
        : Weight(Data->Weight)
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

    static std::vector<FItemAndCount> PickLoot(FName TierGroup)
    {
        std::vector<FItemAndCount> Ret;

        if (!LTDs.contains(TierGroup))
        {
            MsgBox("TierGroup '{}' not found", TierGroup.ToString());
            return Ret;
        }

        auto& LT = LTDs[TierGroup].RandomItem();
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
}
