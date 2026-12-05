#pragma once
#include "BuildingGameplayActor.hpp"

class AFortAthenaSupplyDrop : public ABuildingGameplayActor
{
    STATIC_CLASS(AFortAthenaSupplyDrop);

    static void SpawnPickupHook(AFortAthenaSupplyDrop* This, FFrame* Stack, AFortPickup** Ret)
    {
        FRAME_PROP(UFortWorldItemDefinition*, ItemDefinition);
        FRAME_PROP(int32, NumberToSpawn);
        FRAME_PROP(AFortPawn*, TriggeringPawn);
        FRAME_PROP(FVector, Position);
        FRAME_PROP(FVector, Direction);
        FRAME_END();

        auto Pickup = AFortPickup::Spawn(Position);
        Pickup->SetItemDef(ItemDefinition, NumberToSpawn);
        Pickup->TossVelocity(Direction * 100.0f);

        *Ret = Pickup;
    }

    static void Init()
    {
        StaticClass()->HookUFunc("SpawnPickup", SpawnPickupHook);
    }
};
