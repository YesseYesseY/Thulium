#pragma once
#include "../Engine/Actor.hpp"
#include "../Engine/ProjectileMovementComponent.hpp"
#include "../Engine/World.hpp"
#include "../Engine/KismetMathLibrary.hpp"
#include "FortItemEntry.hpp"
#include "FortPickupLocationData.hpp"
#include "BuildingContainer.hpp"

class AFortPickup : public AActor
{
    STATIC_CLASS(AFortPickup);

    CLASS_PROP(FFortItemEntry, PrimaryPickupItemEntry);
    CLASS_PROP(UProjectileMovementComponent*, MovementComponent);
    CLASS_PROP(bool, bTossedFromContainer);
    CLASS_PROP(FFortPickupLocationData, PickupLocationData);
    CLASS_PROP_SAFE(bool, bTossed);
    CLASS_PROP_SAFE(uint32, PickupSourceTypeFlags);

    UFUNC_BASIC(OnRep_PrimaryPickupItemEntry);
    UFUNC_BASIC(OnRep_PickupLocationData);

private:
    static inline void (*_SetPickupTarget)(AFortPickup*, AFortPawn*, float, const FVector&);

public:
    void SetPickupTarget(AFortPawn* PickupTarget, float FlyTime, const FVector& StartDirection)
    {
        _SetPickupTarget(this, PickupTarget, FlyTime, StartDirection);
    }

public:
    static bool GivePickupToPlayerHook(AFortPickup* This, int64 a2);

public:
    void SetItemDef(UFortItemDefinition* ItemDef, int32 Count = -1)
    {
        PrimaryPickupItemEntry.ItemDefinition = ItemDef;
        if (Count != -1)
            PrimaryPickupItemEntry.Count = Count;
        OnRep_PrimaryPickupItemEntry();
    }

    void SetItemEntry(FFortItemEntry& ItemEntry)
    {
        memcpy(&PrimaryPickupItemEntry, &ItemEntry, FFortItemEntry::Size());
    }

    void FillAmmo()
    {
        PrimaryPickupItemEntry.FillAmmo();
    }

    void Tossed()
    {
        if (bTossed_Exists())
            bTossed = true;
        if (PickupSourceTypeFlags_Exists())
            PickupSourceTypeFlags |= 16; // Tossed
    }

    // TODO
    void TossedFromContainer()
    {
        bTossedFromContainer = true;
        if (PickupSourceTypeFlags_Exists())
            PickupSourceTypeFlags |= 4; // Container
    }

    void TossVelocity(FVector Velocity);
    void TossFromActor(AActor* Actor, float LootTossConeHalfAngle, const FRotator& LootTossDirection, float LootTossSpeed);
    void TossFromContainer(ABuildingContainer* Container);

public:
    static AFortPickup* Spawn(FVector Pos);

    static void Init()
    {
        // AFortPickup::SetPickupTarget and AFortPickup::GivePickupToPlayer
        {
            auto Func = UObject::FindFunction(L"/Script/FortniteGame.FortMissionLibrary:SpawnMissionItemPickup");
            if (!Func)
            {
                MsgBox("Failed to find UFortMissionLibrary::SpawnMissionItemPickup");
                return;
            }

            auto Scanner = Memcury::Scanner(Func->Func)
                .ScanForOpCode(0xE8, 10)
                .RelativeOffset(1)
                .ScanForOpCode(0x39, 1)
                .ScanForOpCode(0xE8)
                .RelativeOffset(1);

            if (!Scanner.IsValid())
            {
                MsgBox("Failed to find AFortPickup::SetPickupTarget");
                return;
            }

            _SetPickupTarget = decltype(_SetPickupTarget)(Scanner.Get());

            auto Addr = Scanner.ScanForOpCode(0xE9, 2)
                .ScanForOpCode(0xE8)
                .RelativeOffset(1)
                .ScanForOpCode(0xBA, 2)
                .ScanForOpCode(0x33)
                .ScanForOpCode(0x8D)
                .RelativeOffset(3)
                .ScanForOpCode(0xFF, 1)
                .AbsoluteOffset(3)
                .GetAs<int32*>();

            if (!Addr)
            {
                MsgBox("Failed to find AFortPickup::GivePickupToPlayer");
                return;
            }

            StaticClass()->HookAllVTables(*Addr / 8, GivePickupToPlayerHook);
        }
    }
};
