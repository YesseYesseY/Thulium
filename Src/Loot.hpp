#pragma once
#include "Engine/DataTable.hpp"

// Idk where else to put this, there isn't really a AFortLootThingy or whatever, closest thing is UFortKismetLibrary::PickLootDrops

namespace Loot
{
    void AddData(UDataTable* DataTable)
    {
        if (!DataTable)
            return;

        MsgBox("{}", DataTable->GetFullName());
    }
}
