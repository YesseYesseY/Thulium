#pragma once
#include "../Engine/FastArraySerializerItem.hpp"
#include "FortItemDefinition.hpp"

struct FFortItemEntry : public FFastArraySerializerItem
{
    STATIC_STRUCT(FFortItemEntry);

    STRUCT_PROP(UFortItemDefinition*, ItemDefinition);
    STRUCT_PROP(FGuid, ItemGuid);
    STRUCT_PROP(int32, Count);
    STRUCT_PROP(int32, LoadedAmmo);
};
