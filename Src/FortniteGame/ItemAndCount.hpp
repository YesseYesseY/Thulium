#pragma once
#include "FortItemDefinition.hpp"

struct FItemAndCount
{
    int32 Count;
    UFortItemDefinition* Item;

    FItemAndCount()
        : Count(0)
        , Item(nullptr)
    {
    }

    FItemAndCount(UFortItemDefinition* itemDef, int32 count)
        : Count(count)
        , Item(itemDef)
    {
    }
};
