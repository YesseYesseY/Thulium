#pragma once
#include "FortWorldItemDefinition.hpp"

struct FColletorUnitInfo
{
    STATIC_STRUCT(FColletorUnitInfo);

    STRUCT_PROP(UFortWorldItemDefinition*, InputItem);
    STRUCT_PROP(UFortWorldItemDefinition*, OutputItem);
};
