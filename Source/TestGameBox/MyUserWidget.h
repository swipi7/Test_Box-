// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MyUserWidget.generated.h"


class UButton;
class AMenuPlayerController;
/**
 * 
 */
UCLASS()
class TESTGAMEBOX_API UMyUserWidget : public UUserWidget
{
	GENERATED_BODY()
	

public:
	UFUNCTION(BlueprintCallable)
	void InitMenu(AMenuPlayerController* InController);

protected:
	virtual bool Initialize() override;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget), Category = "PauseMenu")
	UButton* Button_Continue;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget), Category = "PauseMenu")
	UButton* Button_Options;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget), Category = "PauseMenu")
	UButton* Button_MainMenu;

	UFUNCTION()
	void HandleContinueClicked();

	UFUNCTION()
	void HandleOptionsClicked();

	UFUNCTION()
	void HandleMainMenuClicked();

	UPROPERTY()
	AMenuPlayerController* ControllerRef = nullptr;
};
