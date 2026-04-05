// Fill out your copyright notice in the Description page of Project Settings.

#include "GarbageSpawner.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"
#include "Kismet/KismetMathLibrary.h"
#include "Engine/Engine.h"
#include "GarbareActor.h"
#include "TestGameStateBox.h"

AGarbageSpawner::AGarbageSpawner()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AGarbageSpawner::BeginPlay()
{
    Super::BeginPlay();

    // Ïîëó÷èòü GameState
    GameStateRef = GetWorld()->GetGameState<ATestGameStateBox>();
    if (!GameStateRef)
    {
        if (GEngine)
            GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red,
                TEXT("GameState not found! Make sure you set correct GameState class in Project Settings"));
    }

    if (!ActorToSpawn)
    {
        if (GEngine)
            GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("ActorToSpawn No!"));
        return;
    }

    if (GEngine)
        GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("GarbageSpawner BeginPlay"));

    for (int32 i = 0; i < SpawnCount; ++i)
    {
        bool FoundLocation = false;

        for (int32 Attempt = 0; Attempt < MaxAttempts; ++Attempt)
        {
            if (FoundLocation) break;

            FVector CandidateLocation;
            CandidateLocation.X = FMath::RandRange(-1000.f, 1000.f);
            CandidateLocation.Y = FMath::RandRange(-1000.f, 1000.f);
            CandidateLocation.Z = 0.f;

            FHitResult HitResult;
            FVector StartLocation = CandidateLocation + FVector(0, 0, 1000.f);
            FVector EndLocation = CandidateLocation - FVector(0, 0, 1000.f);

            FCollisionQueryParams Params;
            Params.bTraceComplex = true;
            Params.AddIgnoredActor(this);

            bool bHit = GetWorld()->LineTraceSingleByChannel(HitResult, StartLocation, EndLocation, ECC_WorldStatic, Params);

            DrawDebugLine(GetWorld(), StartLocation, EndLocation, FColor::Blue, false, 5.f, 0, 2.f);

            if (!bHit)
            {
                if (GEngine)
                    GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Red, TEXT("LineTrace No zemly"));
                continue;
            }

            CandidateLocation.Z = HitResult.ImpactPoint.Z + 5.f;

            if (!IsValidLocation(CandidateLocation))
            {
                if (GEngine)
                    GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Yellow, TEXT("Slihkom blizko"));
                continue;
            }

            FRotator RandomRotation = FRotator(0.f, FMath::RandRange(0.f, 360.f), 0.f);
            FActorSpawnParameters SpawnParams;

            AActor* SpawnedActor = GetWorld()->SpawnActor<AActor>(ActorToSpawn, CandidateLocation, RandomRotation, SpawnParams);

            if (SpawnedActor)
            {
                SpawnedLocations.Add(CandidateLocation);
                FoundLocation = true;

                // ÐÅÃÈÑÒÐÈÐÓÅÌ ÌÓÑÎÐ Â GAMESTATE
                if (GameStateRef)
                {
                    GameStateRef->RegisterGarbage();
                }

                DrawDebugSphere(GetWorld(), CandidateLocation, 50.f, 12, FColor::Green, true, 5.f);

                if (GEngine)
                    GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green,
                        FString::Printf(TEXT("Spawned at: X=%.0f Y=%.0f Z=%.0f"),
                            CandidateLocation.X, CandidateLocation.Y, CandidateLocation.Z));
            }
        }
    }
}

bool AGarbageSpawner::IsValidLocation(const FVector& CandidateLocation) const
{
    for (const FVector& ExistingLocation : SpawnedLocations)
    {
        if (FVector::DistSquared(CandidateLocation, ExistingLocation) < FMath::Square(MinDistance))
        {
            return false;
        }
    }
    return true;
}