#pragma once
#include "World.hpp"
#include "PlayerController.hpp"

class UKismetSystemLibrary : public UObject
{
    STATIC_CLASS(UKismetSystemLibrary);

    static void ExecuteConsoleCommand(const wchar_t* Cmd, APlayerController* Player = nullptr)
    {
        static auto Func = UObject::FindFunction(L"/Script/Engine.KismetSystemLibrary:ExecuteConsoleCommand");
        struct
        {
            UObject* WorldContext;
            FString Command;
            APlayerController* Player;
        } Args { UWorld::GetWorld(), Cmd, Player };
        DefaultObj()->ProcessEvent(Func, &Args);
    }

    static std::string GetEngineVersion()
    {
        static auto Func = UObject::FindFunction(L"/Script/Engine.KismetSystemLibrary:GetEngineVersion");
        FString Ver;
        DefaultObj()->ProcessEvent(Func, &Ver);
        auto Ret = Ver.ToString();
        Ver.Free();
        return Ret;
    }
};

