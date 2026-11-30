#pragma once
#include "../CoreUObject.hpp"

class UDataTable : public UObject
{
    STATIC_CLASS(UDataTable);

    CLASS_PROP(UScriptStruct*, RowStruct);

    OFFSET_PROP(TMap<FName COMMA uint8*>, RowMap);

    template <typename T>
    T* FindRow(FName RowName)
    {
        for (auto& Thing : RowMap)
        {
            if (Thing.Key() == RowName)
                return (T*)Thing.Value();
        }

        return nullptr;
    }

public:
    static void Init()
    {
        _offset_RowMap = 0x30;
    }
};
