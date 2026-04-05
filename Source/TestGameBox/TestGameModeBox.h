// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TestGameModeBox.generated.h"

/**
 * 
 */
UCLASS()
class TESTGAMEBOX_API ATestGameModeBox : public AGameModeBase
{
	GENERATED_BODY()
	
public:
    UFUNCTION(BlueprintCallable, Category = "Game")
    void EndGame();

protected:
    virtual void BeginPlay() override;

    UFUNCTION()
    void OnVictory();
};
