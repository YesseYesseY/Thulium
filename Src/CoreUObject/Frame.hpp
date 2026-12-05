#pragma once
#include "Field.hpp"

struct FFrame
{
    OFFSET_PROP(UObject*, Object);
    OFFSET_PROP(uint8*, Code);
    OFFSET_PROP(uint8*, MostRecentPropertyAddress);
    OFFSET_PROP(UField*, PropertyChainForCompiledIn);

    static inline void (*sep)(void*, void*, void*) = nullptr;
    static inline void (*step)(void* a1, void* a2, void* a3) = nullptr;

    void Step(void* a1)
    {
        if (Code)
        {
            step(this, Object, a1);
        }
        else
        {
            UField* Property = PropertyChainForCompiledIn;
            PropertyChainForCompiledIn = Property->Next;
            sep(this, a1, Property);
        }
    }

    template <typename T>
    T& StepRef(void* a1)
    {
        MostRecentPropertyAddress = nullptr;

        Step(a1);

        return (MostRecentPropertyAddress != nullptr) ? *(T*)(MostRecentPropertyAddress) : *(T*)a1;
    }

    void End()
    {
        Code += !!Code;
    }

    static void Init()
    {
        auto Func = UObject::FindFunction(L"/Script/FortniteGame.FortKismetLibrary:PickLootDrops");

        if (!Func)
        {
            MsgBox("Failed to find UFortKismetLibrary::PickLootDrops");
            return;
        }

        // TODO Make memcury improvements so below never happens again
        step = decltype(step)(Memcury::Scanner(Func->Func).ScanForOpCode(0xE8).RelativeOffset(1).Get());
        sep = decltype(sep)(Memcury::Scanner(Func->Func).ScanForOpCode(0xE8, 1).RelativeOffset(1).Get());

        _offset_Object = 24;
        _offset_Code = 32;
        _offset_MostRecentPropertyAddress = 56;
        _offset_PropertyChainForCompiledIn = 128;
    }
};

#define FRAME_PROP(Type, Name) \
    Type Name; \
    Stack->Step(&Name)

#define FRAME_PROP_REF(Type, Name) \
    Type Temp_##Name; \
    Type& Name = Stack->StepRef<Type>(&Temp_##Name)

#define FRAME_END() Stack->End()
