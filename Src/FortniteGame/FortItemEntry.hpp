#pragma once
#include "../Engine/FastArraySerializerItem.hpp"
#include "FortWeaponItemDefinition.hpp"
#include "FortBaseWeaponStats.hpp"

struct FFortItemEntry : public FFastArraySerializerItem
{
    STATIC_STRUCT(FFortItemEntry);

    STRUCT_PROP(UFortItemDefinition*, ItemDefinition);
    STRUCT_PROP(FGuid, ItemGuid);
    STRUCT_PROP(int32, Count);
    STRUCT_PROP(int32, LoadedAmmo);
    STRUCT_PROP(bool, bIsDirty);

    void FillAmmo()
    {
        if (auto WeaponDef = ItemDefinition->Cast<UFortWeaponItemDefinition>())
        {
            if (auto Stats = WeaponDef->WeaponStatHandle.GetRow<FFortBaseWeaponStats>())
            {
                LoadedAmmo = Stats->ClipSize;
            }
        }
    }

    void New(UFortItemDefinition* itemDefinition, int32 count)
    {
        Reset();
        ItemGuid = FGuid();
        ItemDefinition = itemDefinition;
        Count = count;
        FillAmmo();
    }
};
