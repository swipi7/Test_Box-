// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GarbageSpawner.generated.h"

UCLASS()
class TESTGAMEBOX_API AGarbageSpawner : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AGarbageSpawner();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

    UPROPERTY()
    class ATestGameStateBox* GameStateRef;

public:
    //  ласс актора, который будем спавнить
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
    TSubclassOf<AActor> ActorToSpawn;

    // Ќастраиваемые параметры спавна
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
    int32 SpawnCount = 10;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
    int32 MaxAttempts = 50;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
    float MinDistance = 200.f;

private:
    // —писок уже заспавненных позиций
    TArray<FVector> SpawnedLocations;

    // ѕроверка, что CandidateLocation не слишком близко к уже существующим
    bool IsValidLocation(const FVector& CandidateLocation) const;
};