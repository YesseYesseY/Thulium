#pragma once
#include "../Engine/Actor.hpp"

class AFortPlayerController;

class ABuildingActor : public AActor
{
    STATIC_CLASS(ABuildingActor);

    void InitializeKismetSpawnedBuildingActor(ABuildingActor* BuildingOwner, AFortPlayerController* SpawningController)
    {
        UFUNC("InitializeKismetSpawnedBuildingActor");

        struct {
            ABuildingActor* BuildingOwner;
            AFortPlayerController* SpawningController;
        } Args { BuildingOwner, SpawningController };
        ProcessEvent(Func, &Args);
    }

    void SilentDie()
    {
        UFUNC("SilentDie");
        ProcessEvent(Func);
    }
};
