// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MyTestCharacter.generated.h"

UCLASS()
class TESTGAMEBOX_API AMyTestCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AMyTestCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// Инвентарь
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	int32 GarbageCount = 0;

	UFUNCTION(BlueprintCallable)
	void AddGarbage();
	UFUNCTION(BlueprintImplementableEvent)
	void OnGarbageUpdate(int32 NewCount);


	void TryDepositGarbage();

};
