#pragma once
#include "FortPlayerPawn.hpp"
#include "FortPickup.hpp"

class AFortPlayerPawnAthena : public AFortPlayerPawn
{
    STATIC_CLASS(AFortPlayerPawnAthena);

    static void ServerHandlePickupHook(AFortPlayerPawn* This, AFortPickup* Pickup, float InFlyTime, const FVector& InStartDirection, bool bPlayPickupSound)
    {
        Pickup->SetPickupTarget(This, InFlyTime / 3, InStartDirection);
    }

    static void Init()
    {
        auto Class = StaticClass();
        Class->HookVTable("ServerHandlePickup", ServerHandlePickupHook);
    }
};
