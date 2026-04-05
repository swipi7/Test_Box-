// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "TestGameStateBox.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnVictoryDelegate);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGarbageCollectedDelegate);
UCLASS()
class TESTGAMEBOX_API ATestGameStateBox : public AGameStateBase
{
	GENERATED_BODY()
	
public:
    ATestGameStateBox();

    UPROPERTY(BlueprintReadOnly, Category = "Game")
    int32 Bucket1GarbageCount;

    UPROPERTY(BlueprintReadOnly, Category = "Game")
    int32 Bucket2GarbageCount;

    
    UPROPERTY(BlueprintReadOnly, Category = "Game")
    int32 TotalGarbageCount;

    UPROPERTY(BlueprintReadOnly, Category = "Game")
    int32 CollectedGarbageCount;

    UFUNCTION(BlueprintCallable, Category = "Game")
    void AddGarbageToBucket(int32 BucketID);

    UFUNCTION(BlueprintCallable, Category = "Game")
    void RegisterGarbage();

    UFUNCTION(BlueprintCallable, Category = "Game")
    void OnGarbageCollected();  

    UPROPERTY(BlueprintAssignable, Category = "Game")
    FOnVictoryDelegate OnVictory;

    UPROPERTY(BlueprintAssignable, Category = "Game")
    FOnGarbageCollectedDelegate OnGarbageCollectedEvent;  

protected:
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

private:
    void CheckVictory();

    bool bBucket1Full = false;
    bool bBucket2Full = false;
    const int32 GarbageNeeded = 3;

};
