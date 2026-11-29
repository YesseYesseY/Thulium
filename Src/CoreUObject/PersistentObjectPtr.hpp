#pragma once
#include "WeakObjectPtr.hpp"

template <typename T>
struct TPersistentObjectPtr
{
    mutable FWeakObjectPtr WeakPtr;
    mutable int32 TagAtLastTest;
    T ObjectID;

    inline UObject* Get() const
    {
        UObject* Object = WeakPtr.Get();
        if (!Object && ObjectID.IsValid())
        {
            Object = ObjectID.ResolveObject();
            WeakPtr.Set(Object);
        }
        return Object;
    }
};
