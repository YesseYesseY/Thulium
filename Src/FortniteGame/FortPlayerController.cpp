#include "FortPlayerController.hpp"
#include "BuildingStructuralSupportSystem.hpp"
#include "FortDecoTool_ContextTrap.hpp"
#include "FortWeap_EditingTool.hpp"
#include "FortPickup.hpp"

void AFortPlayerController::ServerEditBuildingActorHook(AFortPlayerController* This, ABuildingSMActor* BuildingActorToEdit,
        UClass* NewBuildingClass, int32 RotationIterations, bool bMirrored)
{
    BuildingActorToEdit->ReplaceBuildingActor(NewBuildingClass, RotationIterations, bMirrored, This);
}

void AFortPlayerController::ServerEndEditingBuildingActorHook(AFortPlayerController* This, ABuildingSMActor* BuildingActorToStopEditing)
{
    BuildingActorToStopEditing->EditingPlayer = nullptr;
    BuildingActorToStopEditing->OnRep_EditingPlayer();
}

void AFortPlayerController::ServerBeginEditingBuildingActorHook(AFortPlayerController* This, ABuildingSMActor* BuildingActorToEdit)
{
    static auto EditToolItemDef = UObject::FindObject<UFortItemDefinition>(L"/Game/Items/Weapons/BuildingTools/EditTool.EditTool");
    auto ItemEntry = This->WorldInventory->FindItemEntry(EditToolItemDef);
    if (!ItemEntry)
        return;

    auto EditTool = (AFortWeap_EditingTool*)This->GetPawn<AFortPawn>()->EquipItemEntry(ItemEntry);
    EditTool->EditActor = BuildingActorToEdit;
    EditTool->OnRep_EditActor();

    BuildingActorToEdit->EditingPlayer = This->GetPlayerState<AFortPlayerStateZone>();
    BuildingActorToEdit->OnRep_EditingPlayer();
}

void AFortPlayerController::ServerRepairBuildingActorHook(AFortPlayerController* This, ABuildingSMActor* BuildingActorToRepair)
{
    BuildingActorToRepair->RepairBuilding(This, 10);
}

void AFortPlayerController::ServerCreateBuildingActorHook(AFortPlayerController* This, const FBuildingClassData& BuildingClassData,
        const FVector& BuildLoc, const FRotator& BuildRot, bool bMirrored)
{
    auto BuildClass = BuildingClassData.BuildingClass;

    static auto SupportSystem = UBuildingStructuralSupportSystem::Get();
    TArray<ABuildingActor*> ExistingBuildings;

    if (SupportSystem->CanPlaceBuildingClass(BuildClass, BuildLoc, BuildRot, bMirrored, &ExistingBuildings))
    {
        auto Build = UWorld::GetWorld()->SpawnActor<ABuildingSMActor>(BuildingClassData.BuildingClass, BuildLoc, BuildRot);
        Build->SetMirrored(bMirrored);
        Build->InitializeKismetSpawnedBuildingActor(Build, This);

        for (auto Actor : ExistingBuildings)
            Actor->K2_DestroyActor();

        ExistingBuildings.Free();
    }
}

void AFortPlayerController::ServerAcknowledgePossessionHook(AFortPlayerController* This, APawn* Pawn)
{
    This->AcknowledgedPawn = Pawn;
}

void AFortPlayerController::ServerExecuteInventoryItemHook(AFortPlayerController* This, const FGuid& ItemGuid)
{
    auto ItemEntry = This->WorldInventory->FindItemEntry(ItemGuid);
    if (!ItemEntry)
        return;

    auto Weapon = This->GetPawn<AFortPawn>()->EquipItemEntry(ItemEntry);
    if (auto DecoTool = Weapon->Cast<AFortDecoTool>())
    {
        DecoTool->ItemDefinition = ItemEntry->ItemDefinition;
        DecoTool->OnRep_ItemDefinition();

        if (auto ContextTrapWeapon = Weapon->Cast<AFortDecoTool_ContextTrap>())
            ContextTrapWeapon->ContextTrapItemDefinition = ItemEntry->ItemDefinition;
    }
}

void AFortPlayerController::ServerAttemptInventoryDropHook(AFortPlayerController* This, const FGuid& ItemGuid, int32 Count)
{
    auto ItemEntry = This->WorldInventory->FindItemEntry(ItemGuid);
    if (!ItemEntry)
        return;

    UFortItemDefinition* ItemDef = ItemEntry->ItemDefinition;

    if (This->WorldInventory->RemoveItem(ItemGuid, Count))
    {
        auto Pickup = AFortPickup::Spawn(This->Pawn->K2_GetActorLocation());
        Pickup->SetItemDef(ItemDef, Count);

        // TODO Inventory drops works like container drops. This will be scuffed until I implement that.
        Pickup->TossVelocity({ 0, 500.0f, 500.0f });
    }
}
