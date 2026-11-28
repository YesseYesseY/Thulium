#pragma once
#include "../Engine/PlayerController.hpp"
#include "FortInventory.hpp"
#include "BuildingClassData.hpp"
#include "BuildingSMActor.hpp"

class AFortPlayerController : public APlayerController
{
    STATIC_CLASS(AFortPlayerController);

    CLASS_PROP(AFortInventory*, WorldInventory);

public:
    static void ServerCreateBuildingActorHook(AFortPlayerController* This, const FBuildingClassData& BuildingClassData, const FVector& BuildLoc,
            const FRotator& BuildRot, bool bMirrored);
    static void ServerRepairBuildingActorHook(AFortPlayerController* This, ABuildingSMActor* BuildingActorToRepair);
    static void ServerBeginEditingBuildingActorHook(AFortPlayerController* This, ABuildingSMActor* BuildingActorToEdit);
    static void ServerEndEditingBuildingActorHook(AFortPlayerController* This, ABuildingSMActor* BuildingActorToStopEditing);
    static void ServerEditBuildingActorHook(AFortPlayerController* This, ABuildingSMActor* BuildingActorToEdit,
            UClass* NewBuildingClass, int32 RotationIterations, bool bMirrored);

    static void ServerAcknowledgePossessionHook(AFortPlayerController* This, APawn* Pawn);

    static void ServerExecuteInventoryItemHook(AFortPlayerController* This, const FGuid& ItemGuid);
    static void ServerAttemptInventoryDropHook(AFortPlayerController* This, const FGuid& ItemGuid, int32 Count);

public:
    static void Init()
    {
        auto Class = StaticClass();
        Class->HookAllVTables("ServerCreateBuildingActor", ServerCreateBuildingActorHook);
        Class->HookAllVTables("ServerRepairBuildingActor", ServerRepairBuildingActorHook);
        Class->HookAllVTables("ServerBeginEditingBuildingActor", ServerBeginEditingBuildingActorHook);
        Class->HookAllVTables("ServerEndEditingBuildingActor", ServerEndEditingBuildingActorHook);
        Class->HookAllVTables("ServerEditBuildingActor", ServerEditBuildingActorHook);

        Class->HookAllVTables("ServerAcknowledgePossession", ServerAcknowledgePossessionHook);

        Class->HookAllVTables("ServerExecuteInventoryItem", ServerExecuteInventoryItemHook);
        Class->HookAllVTables("ServerAttemptInventoryDrop", ServerAttemptInventoryDropHook);
    }
};
