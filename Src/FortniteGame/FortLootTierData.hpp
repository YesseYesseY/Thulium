#pragma once
#include "../Engine/TableRowBase.hpp"

struct FFortLootTierData : public FTableRowBase
{
    STATIC_STRUCT(FFortLootTierData);

    STRUCT_PROP(FName, TierGroup);
    STRUCT_PROP(float, Weight);
    STRUCT_PROP(int32, LootTier);
    STRUCT_PROP(FName, LootPackage);
    STRUCT_PROP(float, NumLootPackageDrops);
    STRUCT_PROP(TArray<int32>, LootPackageCategoryWeightArray);
    STRUCT_PROP(TArray<int32>, LootPackageCategoryMinArray);
};
