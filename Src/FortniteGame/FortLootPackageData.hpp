#pragma once
#include "../Engine/TableRowBase.hpp"
#include "FortItemDefinition.hpp"

struct FFortLootPackageData : public FTableRowBase
{
    STATIC_STRUCT(FFortLootPackageData);

    STRUCT_PROP(FName, LootPackageID);
    STRUCT_PROP(float, Weight);
    STRUCT_PROP(int32, Count);
    STRUCT_PROP(FString, LootPackageCall);
    STRUCT_PROP(TSoftObjectPtr<UFortItemDefinition>, ItemDefinition);
};
