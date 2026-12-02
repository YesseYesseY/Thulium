#pragma once
#include "BuildingGameplayActor.hpp"
#include "ColletorUnitInfo.hpp"

class ABuildingItemCollectorActor : public ABuildingGameplayActor
{
    STATIC_CLASS(ABuildingItemCollectorActor);

    CLASS_PROP(TArray<FColletorUnitInfo>, ItemCollections);
    CLASS_PROP(FName, DefaultItemLootTierGroupName);
    CLASS_PROP(int32, StartingGoalLevel);
};
