#pragma once
#include "FortPlayerControllerPvP.hpp"
#include "FortGameModeAthena.hpp"
#include "FortKismetLibrary.hpp"
#include "BP_GeodeScripting_C.hpp"
#include "FortPickupAthena.hpp"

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
        else if (Msg == L"dumpobjects")
        {
            UObject::Objects->Dump();
            MsgBox("Dumped Objects");
        }
        else if (Msg == L"devloadout")
        {
            static std::vector<std::pair<UFortItemDefinition*, int32>> Items = {
                { UFortKismetLibrary::K2_GetResourceItemDefinition(EFortResourceType::Wood), 999 },
                { UFortKismetLibrary::K2_GetResourceItemDefinition(EFortResourceType::Stone), 999 },
                { UFortKismetLibrary::K2_GetResourceItemDefinition(EFortResourceType::Metal), 999 },

                { UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Ammo/AthenaAmmoDataShells.AthenaAmmoDataShells"), 999 },
                { UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Ammo/AthenaAmmoDataEnergyCell.AthenaAmmoDataEnergyCell"), 999 },
                { UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Ammo/AthenaAmmoDataBulletsMedium.AthenaAmmoDataBulletsMedium"), 999 },
                { UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Ammo/AthenaAmmoDataBulletsLight.AthenaAmmoDataBulletsLight"), 999 },
                { UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Ammo/AthenaAmmoDataBulletsHeavy.AthenaAmmoDataBulletsHeavy"), 999 },
                { UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Ammo/AmmoDataRockets.AmmoDataRockets"), 999 },
                { UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Weapons/WID_Assault_AutoHigh_Athena_SR_Ore_T03.WID_Assault_AutoHigh_Athena_SR_Ore_T03"), 1 },
                { UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Weapons/WID_Shotgun_SlugFire_Athena_SR.WID_Shotgun_SlugFire_Athena_SR"), 1 },
                { UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Weapons/WID_Sniper_BoltAction_Scope_Athena_SR_Ore_T03.WID_Sniper_BoltAction_Scope_Athena_SR_Ore_T03"), 1 },
                { UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Consumables/KnockGrenade/Athena_KnockGrenade.Athena_KnockGrenade"), 1 },
                { UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Consumables/Shields/Athena_Shields.Athena_Shields"), 3 },
                { UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Traps/TID_ContextTrap_Athena.TID_ContextTrap_Athena"), 999 },
                { UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Traps/TID_Floor_Player_Campfire_Athena.TID_Floor_Player_Campfire_Athena"), 999 },
                { UObject::FindObject<UFortItemDefinition>(L"/Game/Athena/Items/Traps/TID_Floor_Player_Launch_Pad_Athena.TID_Floor_Player_Launch_Pad_Athena"), 999 },
            };

            auto Inventory = This->WorldInventory;
            for (auto& thing : Items)
                Inventory->AddItem(thing.first, thing.second);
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
