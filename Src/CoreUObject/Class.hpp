#pragma once
#include "Struct.hpp"
#include "Function.hpp"

class UClass : public UStruct
{
    STATIC_CLASS(UClass);

    OFFSET_PROP(UObject*, DefaultObject);

    static void Init()
    {
        _offset_DefaultObject = 0xF8;
    }

    void HookVTable(int32 Idx, void* Hook, void** Original = nullptr);
    void HookVTable(const std::string& Name, void* Hook, void** Original = nullptr);

    void HookAllVTables(int32 Idx, void* Hook);
    void HookAllVTables(const std::string& Name, void* Hook);

    void HookUFunc(UFunction* Func, void* Hook);
    void HookUFunc(const std::string& Name, void* Hook);

    template <typename T>
    void HookVTable(const std::string& Name, void* Hook, T* Original)
    {
        HookVTable(Name, Hook, (void**)Original);
    }
};
