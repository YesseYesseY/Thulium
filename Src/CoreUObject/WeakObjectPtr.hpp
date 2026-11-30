#pragma once
#include "Object.hpp"

struct FWeakObjectPtr
{
    inline FWeakObjectPtr()
    {
        Reset();
    }

    inline FWeakObjectPtr(UObject* Object)
    {
        Set(Object);
    }

    inline void Reset()
    {
        ObjectIndex = -1;
        ObjectSerialNumber = 0;
    }

    inline void Set(UObject* Object)
    {
        if (!Object)
        {
            Reset();
            return;
        }

        ObjectIndex = Object->Index;
        ObjectSerialNumber = UObject::Objects->AllocateSerialNumber(Object->Index);
    }

    UObject* Get() const
    {
        if (ObjectSerialNumber == 0)
            return nullptr;

        if (ObjectIndex < 0)
            return nullptr;

        auto Item = UObject::Objects->GetItem(ObjectIndex);
        if (!Item)
            return nullptr;

        if (ObjectSerialNumber != Item->SerialNumber)
            return nullptr;

        return Item->Object;
    }

    int32 ObjectIndex;
    int32 ObjectSerialNumber;
};
