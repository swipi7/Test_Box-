// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MeinMenuWidget.generated.h"

class UButton;
class AMenuPlayerController;
/**
 * 
 */
UCLASS()
class TESTGAMEBOX_API UMeinMenuWidget : public UUserWidget
{
	GENERATED_BODY()
public:
	UFUNCTION(BlueprintCallable)
	void InitMenu(AMenuPlayerController* InController);

protected:
	virtual bool Initialize() override;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget), Category = "MainMenu")
	UButton* Button_Play;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget), Category = "MainMenu")
	UButton* Button_Settings;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget), Category = "MainMenu")
	UButton* Button_Quit;

	UFUNCTION()
	void HandlePlayClicked();

	UFUNCTION()
	void HandleSettingsClicked();

	UFUNCTION()
	void HandleQuitClicked();

	UPROPERTY()
	AMenuPlayerController* ControllerRef = nullptr;
};
