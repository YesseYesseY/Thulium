#include "../Engine/World.hpp"
#include "FortPickupAthena.hpp"
#include "FortPlayerController.hpp"

AFortPickup* AFortPickup::Spawn(FVector Pos)
{
    auto Ret = UWorld::GetWorld()->SpawnActor<AFortPickupAthena>(Pos);
    Ret->PickupLocationData.LootInitialPosition = Pos;
    Ret->OnRep_PickupLocationData();
    return Ret;
}


bool AFortPickup::GivePickupToPlayerHook(AFortPickup* This, int64 a2)
{
    if (!This)
        return false;

    auto Pawn = This->PickupLocationData.PickupTarget;
    if (!Pawn)
        return false;

    auto Controller = Pawn->GetController<AFortPlayerController>();
    if (!Controller)
        return false;

    Controller->WorldInventory->AddItem(This->PrimaryPickupItemEntry.ItemDefinition, This->PrimaryPickupItemEntry.Count);

    This->K2_DestroyActor();
    return true;
}
