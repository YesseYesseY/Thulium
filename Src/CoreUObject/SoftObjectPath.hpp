#pragma once
#include "../Basic.hpp"
#include "Name.hpp"

struct FSoftObjectPath
{
    FName AssetPathName;
    FString SubPathString;

    inline bool IsValid() const
    {
        return !AssetPathName.IsNone();
    }

    inline bool IsNull() const
    {
        return AssetPathName.IsNone();
    }

    UObject* ResolveObject() const
    {
        if (IsNull())
            return nullptr;

        auto PathString = AssetPathName.ToWString().c_str();

        auto Object = UObject::FindObject(PathString);

        if (!Object)
            Object = UObject::LoadObject(PathString);

        return Object;
    }
};
