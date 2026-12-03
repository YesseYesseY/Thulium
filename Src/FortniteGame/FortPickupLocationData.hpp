#pragma once
#include "../CoreUObject.hpp"
#include "FortPawn.hpp"

struct FFortPickupLocationData
{
    STATIC_STRUCT(FFortPickupLocationData);

    STRUCT_PROP(AFortPawn*, PickupTarget);
    STRUCT_PROP(FVector, LootInitialPosition);
    STRUCT_PROP(uint8, TossState);
};
