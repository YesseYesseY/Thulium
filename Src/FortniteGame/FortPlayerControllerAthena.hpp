#pragma once
#include "FortPlayerControllerPvP.hpp"
#include "FortGameModeAthena.hpp"
#include "FortKismetLibrary.hpp"
#include "BP_GeodeScripting_C.hpp"
#include "FortPickupAthena.hpp"
#include "Tiered_Athena_FloorLoot_Warmup_C.hpp"
#include "Tiered_Athena_FloorLoot_01_C.hpp"
#include "BuildingItemCollectorActor.hpp"
#include "FortInteractInterface.hpp"

class AFortPlayerControllerAthena : public AFortPlayerControllerPvP
{
    STATIC_CLASS(AFortPlayerControllerAthena);

public:
    static inline void (*ServerLoadingScreenDroppedOriginal)(AFortPlayerControllerAthena*) = nullptr;
    static void ServerLoadingScreenDroppedHook(AFortPlayerControllerAthena* This)
    {
        ServerLoadingScreenDroppedOriginal(This);

        // I want this in HandleStartingNewPlayer but it gets buggy on builds below 4.4
        static auto StartingItems = UWorld::GetWorld()->GetGameMode<AFortGameModeAthena>()->StartingItems;
        static auto Pickaxe = UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Weapons/WID_Harvest_Pickaxe_Athena_C_T01.WID_Harvest_Pickaxe_Athena_C_T01");
        auto Inventory = This->WorldInventory;
        if (Inventory->Num() <= 0)
        {
            Inventory->AddItem(Pickaxe, 1);
            for (auto& thing : StartingItems)
                Inventory->AddItem(thing.Item, thing.Count);
        }

        static bool SpawnedFloorLoot = false;
        if (!SpawnedFloorLoot)
        {
            SpawnedFloorLoot = true;

            auto WarmupLoot = UGameplayStatics::GetAllActorsOfClass<ATiered_Athena_FloorLoot_Warmup_C>();
            for (auto Container : WarmupLoot)
                Container->SpawnLoot();
            WarmupLoot.Free();

            auto FloorLoot = UGameplayStatics::GetAllActorsOfClass<ATiered_Athena_FloorLoot_01_C>();
            for (auto Container : FloorLoot)
                Container->SpawnLoot();
            FloorLoot.Free();

            auto Vendings = UGameplayStatics::GetAllActorsOfClass<ABuildingItemCollectorActor>();
            for (auto Container : Vendings)
            {
                // MsgBox("0x{:X}", (uintptr_t)(*Container->GetInterfaceAddress(UFortInteractInterface::StaticClass())));
                Loot::PickVendingLoot(Container);
            }
            Vendings.Free();
        }
    }

    static void ServerCheatHook(AFortPlayerControllerAthena* This, const FString& FMsg)
    {
        auto Msg = FMsg.ToWString();

        if (Msg.starts_with(L"server "))
        {
            UKismetSystemLibrary::ExecuteConsoleCommand(Msg.substr(7).c_str());
        }
        else if (Msg == L"pickuptest")
        {
            static auto TestItemDef = UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Weapons/WID_Assault_AutoHigh_Athena_SR_Ore_T03.WID_Assault_AutoHigh_Athena_SR_Ore_T03");
            auto TestPickup = AFortPickup::Spawn(This->Pawn->K2_GetActorLocation());
            TestPickup->SetItemDef(TestItemDef, 1);
            TestPickup->TossVelocity({ 0, 500.0f, 500.0f });
        }
        else if (Msg == L"tilted")
        {
            This->Pawn->K2_TeleportTo({ 27657.0f, -65548.0f, 2820.0f });
        }
        else if (Msg == L"retail")
        {
            This->Pawn->K2_TeleportTo({ 23098.0f, 45101.0f, 1277.0f });
        }
        else if (Msg == L"supplydrop")
        {
            UKismetSystemLibrary::ExecuteConsoleCommand(L"spawnsupplydrop", This);
        }
        else if (Msg == L"llama")
        {
            static auto LlamaClass = UObject::FindClassFast("AthenaSupplyDrop_Llama_C");
            if (!LlamaClass)
                return;

            auto Pos = This->Pawn->K2_GetActorLocation();
            Pos.X += 200.0f;
            UWorld::GetWorld()->SpawnActor(LlamaClass, Pos);
        }
        else if (Msg == L"dumpobjects")
        {
            UObject::Objects->Dump();
            MsgBox("Dumped Objects");
        }
        else if (Msg == L"devloadout")
        {
            static std::vector<UFortItemDefinition*> Items = {
                UFortKismetLibrary::K2_GetResourceItemDefinition(EFortResourceType::Wood),
                UFortKismetLibrary::K2_GetResourceItemDefinition(EFortResourceType::Stone),
                UFortKismetLibrary::K2_GetResourceItemDefinition(EFortResourceType::Metal),

                UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Ammo/AthenaAmmoDataShells.AthenaAmmoDataShells"),
                UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Ammo/AthenaAmmoDataEnergyCell.AthenaAmmoDataEnergyCell"),
                UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Ammo/AthenaAmmoDataBulletsMedium.AthenaAmmoDataBulletsMedium"),
                UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Ammo/AthenaAmmoDataBulletsLight.AthenaAmmoDataBulletsLight"),
                UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Ammo/AthenaAmmoDataBulletsHeavy.AthenaAmmoDataBulletsHeavy"),
                UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Ammo/AmmoDataRockets.AmmoDataRockets"),
                UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Weapons/WID_Assault_AutoHigh_Athena_SR_Ore_T03.WID_Assault_AutoHigh_Athena_SR_Ore_T03"),
                UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Weapons/WID_Shotgun_SlugFire_Athena_SR.WID_Shotgun_SlugFire_Athena_SR"),
                UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Weapons/WID_Sniper_BoltAction_Scope_Athena_SR_Ore_T03.WID_Sniper_BoltAction_Scope_Athena_SR_Ore_T03"),
                UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Consumables/KnockGrenade/Athena_KnockGrenade.Athena_KnockGrenade"),
                UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Consumables/Shields/Athena_Shields.Athena_Shields"),
                UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Traps/TID_ContextTrap_Athena.TID_ContextTrap_Athena"),
                UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Traps/TID_Floor_Player_Campfire_Athena.TID_Floor_Player_Campfire_Athena"),
                UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Traps/TID_Floor_Player_Launch_Pad_Athena.TID_Floor_Player_Launch_Pad_Athena"),
            };

            auto Inventory = This->WorldInventory;
            for (auto& thing : Items)
                Inventory->AddItem(thing);
        }
        else if (Msg == L"startevent")
        {
            if (GameVersion != 4.5f)
                return;

            ABP_GeodeScripting_C::Get()->TestLaunch(60.0f);
        }
    }

public:
    static void Init()
    {
        auto Class = StaticClass();
        Class->HookVTable("ServerLoadingScreenDropped", ServerLoadingScreenDroppedHook, &ServerLoadingScreenDroppedOriginal);
        Class->HookVTable("ServerCheat", ServerCheatHook);
    }
};
