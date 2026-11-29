#pragma once
#include "PersistentObjectPtr.hpp"
#include "SoftObjectPath.hpp"

struct FSoftObjectPtr : public TPersistentObjectPtr<FSoftObjectPath>
{
};

template <typename T>
struct TSoftObjectPtr
{
    inline T* Get()
    {
        return (T*)SoftObjectPtr.Get();
    }

    FSoftObjectPtr SoftObjectPtr;
};
