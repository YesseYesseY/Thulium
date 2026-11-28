#pragma once
#include "../Engine/DataTableRowHandle.hpp"
#include "FortWorldItemDefinition.hpp"

class UFortWeaponItemDefinition : public UFortWorldItemDefinition
{
    STATIC_CLASS(UFortWeaponItemDefinition);

    CLASS_PROP(FDataTableRowHandle, WeaponStatHandle);
};
