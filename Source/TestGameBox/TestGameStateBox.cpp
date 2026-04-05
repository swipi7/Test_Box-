// Fill out your copyright notice in the Description page of Project Settings.


#include "TestGameStateBox.h"
#include "Net/UnrealNetwork.h"
#include "Engine/Engine.h"


ATestGameStateBox::ATestGameStateBox()
{
    Bucket1GarbageCount = 0;
    Bucket2GarbageCount = 0;
    bBucket1Full = false;
    bBucket2Full = false;
    TotalGarbageCount = 0;
    CollectedGarbageCount = 0;
}

void ATestGameStateBox::RegisterGarbage()
{
    TotalGarbageCount++;

    if (GEngine)
        GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Cyan,
            FString::Printf(TEXT("Garbage spawned: %d"), TotalGarbageCount));
}

void ATestGameStateBox::OnGarbageCollected()
{
    CollectedGarbageCount++;

    if (GEngine)
        GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Green,
            FString::Printf(TEXT("Garbage collected: %d / %d"), CollectedGarbageCount, TotalGarbageCount));

    OnGarbageCollectedEvent.Broadcast();
}

void ATestGameStateBox::AddGarbageToBucket(int32 BucketID)
{
    if (BucketID == 1 && !bBucket1Full)
    {
        Bucket1GarbageCount++;

        if (GEngine)
            GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Green,
                FString::Printf(TEXT("Bucket 1: %d / %d"), Bucket1GarbageCount, GarbageNeeded));

        if (Bucket1GarbageCount >= GarbageNeeded)
        {
            bBucket1Full = true;
            if (GEngine)
                GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Yellow, TEXT("Bucket 1 is FULL!"));
        }
    }
    else if (BucketID == 2 && !bBucket2Full)
    {
        Bucket2GarbageCount++;

        if (GEngine)
            GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Green,
                FString::Printf(TEXT("Bucket 2: %d / %d"), Bucket2GarbageCount, GarbageNeeded));

        if (Bucket2GarbageCount >= GarbageNeeded)
        {
            bBucket2Full = true;
            if (GEngine)
                GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Yellow, TEXT("Bucket 2 is FULL!"));
        }
    }

    CheckVictory();
}

void ATestGameStateBox::CheckVictory()
{
    if (bBucket1Full && bBucket2Full)
    {
        if (GEngine)
            GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("VICTORY! Broadcasting OnVictory..."));

        OnVictory.Broadcast();
    }
}

void ATestGameStateBox::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    
}