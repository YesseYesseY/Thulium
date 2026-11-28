#pragma once
#include "DataTable.hpp"

struct FDataTableRowHandle
{
    UDataTable* DataTable;
    FName RowName;

    template <typename T>
    T* GetRow() const
    {
        if (!DataTable)
            return nullptr;

        return DataTable->FindRow<T>(RowName);
    }
};
