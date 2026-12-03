#pragma once
#include "../CoreUObject.hpp"

class UKismetMathLibrary : public UObject
{
    STATIC_CLASS(UKismetMathLibrary);

    static int32 RandomInteger(int32 Max)
    {
        static auto Func = UObject::FindFunction(L"/Script/Engine.KismetMathLibrary:RandomInteger");
        struct
        {
            int32 Max;
            int32 Ret;
        } Args { Max };
        DefaultObj()->ProcessEvent(Func, &Args);
        return Args.Ret;
    }

    static float RandomFloatInRange(float Min, float Max)
    {
        static auto Func = UObject::FindFunction(L"/Script/Engine.KismetMathLibrary:RandomFloatInRange");
        struct
        {
            float Min;
            float Max;
            float Ret;
        } Args { Min, Max };
        DefaultObj()->ProcessEvent(Func, &Args);
        return Args.Ret;
    }

    static bool RandomBoolWithWeight(float Weight)
    {
        UFUNC_STATIC("RandomBoolWithWeight");
        struct
        {
            float Weight;
            bool Ret;
        } Args { Weight };
        DefaultObj()->ProcessEvent(Func, &Args);
        return Args.Ret;
    }

    static FVector RandomUnitVectorInEllipticalConeInRadians(const FVector& ConeDir, float MaxYawInRadians, float MaxPitchInRadians)
    {
        static auto Func = UObject::FindFunction(L"/Script/Engine.KismetMathLibrary:RandomUnitVectorInEllipticalConeInRadians");
        struct
        {
            FVector ConeDir;
            float MaxYawInRadians;
            float MaxPitchInRadians;
            FVector Ret;
        } Args { ConeDir, MaxYawInRadians, MaxPitchInRadians };
        DefaultObj()->ProcessEvent(Func, &Args);
        return Args.Ret;
    }

    static FVector TransformLocation(const FTransform& translivesmatter, const FVector& Location)
    {
        static auto Func = UObject::FindFunction(L"/Script/Engine.KismetMathLibrary:TransformLocation");
        struct
        {
            FTransform translivesmatter;
            FVector Location;
            FVector Ret;
        } Args { translivesmatter, Location };
        DefaultObj()->ProcessEvent(Func, &Args);
        return Args.Ret;
    }
};

