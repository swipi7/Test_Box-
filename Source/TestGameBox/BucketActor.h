// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BucketActor.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBucketUpdated, int32, CurrentAmount, int32, MaxCapacity);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBucketFull);

UCLASS()
class TESTGAMEBOX_API ABucketActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABucketActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	

    UFUNCTION(BlueprintCallable, Category = "Bucket")
    int32 AddGarbage(int32 Amount);

    UFUNCTION(BlueprintPure, Category = "Bucket")
    float GetFillPercent() const;

    UPROPERTY(BlueprintAssignable, Category = "Bucket")
    FOnBucketUpdated OnBucketUpdated;

    UPROPERTY(BlueprintAssignable, Category = "Bucket")
    FOnBucketFull OnBucketFull;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bucket")
    int32 BucketID = 0;  // 1 или 2

protected:
    

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
    class UStaticMeshComponent* MeshComponent;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bucket")
    int32 MaxCapacity = 3;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Bucket")
    int32 CurrentAmount = 0;

private:
    UPROPERTY()
    class ATestGameStateBox* GameStateRef;

    bool bIsFull = false;

};
