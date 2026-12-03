#include "../Engine/World.hpp"
#include "FortPickupAthena.hpp"
#include "FortPlayerController.hpp"

AFortPickup* AFortPickup::Spawn(FVector Pos)
{
    auto Ret = UWorld::GetWorld()->SpawnActor<AFortPickupAthena>(Pos);
    Ret->PickupLocationData.LootInitialPosition = Pos;
    Ret->OnRep_PickupLocationData();
    return Ret;
}


bool AFortPickup::GivePickupToPlayerHook(AFortPickup* This, int64 a2)
{
    if (!This)
        return false;

    auto Pawn = This->PickupLocationData.PickupTarget;
    if (!Pawn)
        return false;

    auto Controller = Pawn->GetController<AFortPlayerController>();
    if (!Controller)
        return false;

    Controller->WorldInventory->AddItem(This->PrimaryPickupItemEntry);

    This->K2_DestroyActor();
    return true;
}

void AFortPickup::TossVelocity(FVector Velocity)
{
    // Reversed from 0x1199230 on 7.30-CL-4834550
    if (IsActorTickEnabled())
        SetNetDormancy(1);
    else
        FlushNetDormancy();
    bReplicateMovement = true;
    NetPriority = 3.0f;

    if (MovementComponent)
    {
        MovementComponent->Velocity = Velocity;
        MovementComponent->MaxSpeed = std::sqrt((Velocity.X * Velocity.X) + (Velocity.Y * Velocity.Y) + (Velocity.Z * Velocity.Z));
    }

    Tossed();
    // TODO Func 0x1192370 on 7.30-CL-4834550
    ForceNetUpdate();
}

void AFortPickup::TossFromActor(AActor* Actor, float LootTossConeHalfAngle, const FRotator& LootTossDirection, float LootTossSpeed)
{
    float v12 = -0.5f;
    int v13 = -((int)(float)(-0.5f - (float)((float)(LootTossConeHalfAngle * (1.0f/18.0f)) + (float)(LootTossConeHalfAngle * (1.0f/18.0f)))) >> 1);
    int v14 = -((int)(float)(-0.5f - (float)((float)((float)v13 * 0.5f) + (float)((float)v13 * 0.5f))) >> 1);
    if (v14 <= 1)
        v14 = 1;

    int Step = UKismetMathLibrary::RandomInteger(v13);

    auto ActorRotation = Actor->K2_GetActorRotation();
    auto xmmRot = *(__m128*)&ActorRotation;
    float v21 = _mm_shuffle_ps(xmmRot, xmmRot, 85).m128_f32[0] + LootTossDirection.Yaw;

    FRotator v31 = { 0.0f, 0.0f, 0.0f };
    v31.Pitch = ActorRotation.Pitch + LootTossDirection.Pitch;
    v31.Roll = ActorRotation.Roll + LootTossDirection.Roll;

    float v22 = 1.0f / (float)v14;
    float v23 = (float)((float)(Step / 2 % v14 + 1) * LootTossConeHalfAngle) * v22;
    if (Step % 2 == 1)
        v23 *= -1.0f;
    v31.Yaw = v21 + v23;

    float v24 = (float)(LootTossConeHalfAngle * 0.004363323f) * v22;
    float v25 = (float)((float)-(((Step - 1) / (2 * v14) + 1)
                     / ((int)(float)(v12
                                   - (float)((float)((float)v13 / (float)(2 * v14))
                                           + (float)((float)v13 / (float)(2 * v14)))) >> 1))
            * (float)(LootTossSpeed - (float)(LootTossSpeed * 0.7f)))
    + (float)(LootTossSpeed * 0.7f);

    FVector v26 = v31.Vector();
    auto v27 = UKismetMathLibrary::RandomUnitVectorInEllipticalConeInRadians(v26, v24, 1.0f);
    FVector Vel = FVector(v25 * v27.X, v25 * v27.Y, v25 * v27.Z);

    TossVelocity(Vel);
}

void AFortPickup::TossFromContainer(ABuildingContainer* Container)
{
    TossFromActor(Container, Container->LootTossConeHalfAngle_Athena, Container->LootTossDirection_Athena, Container->LootTossSpeed_Athena);

    TossedFromContainer();
}
