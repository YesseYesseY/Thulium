#pragma once
#include "../CoreUObject.hpp"
#include "FortResourceType.hpp"
#include "FortResourceItemDefinition.hpp"

class UFortKismetLibrary : public UObject
{
    STATIC_CLASS(UFortKismetLibrary);

    static UFortResourceItemDefinition* K2_GetResourceItemDefinition(EFortResourceType ResourceType)
    {
        UFUNC_STATIC("K2_GetResourceItemDefinition");
        struct {
            EFortResourceType ResourceType;
            UFortResourceItemDefinition* Ret;
        } Args { ResourceType };
        DefaultObj()->ProcessEvent(Func, &Args);
        return Args.Ret;
    }

    static void PickLootDropsHook(UObject* Object, FFrame* Stack, bool* Ret);

    static void Init()
    {
        StaticClass()->HookUFunc("PickLootDrops", PickLootDropsHook);
    }
};
