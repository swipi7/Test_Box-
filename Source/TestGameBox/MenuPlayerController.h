// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MenuPlayerController.generated.h"


class UMeinMenuWidget;
class UMyUserWidget;
class USettingsMenuWidget;
class UUserWidget;

UENUM(BlueprintType)
enum class ESettingsOpenedFrom : uint8
{
	None,
	MainMenu,
	PauseMenu
};

/**
 * 
 */
UCLASS()
class TESTGAMEBOX_API AMenuPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void ShowMainMenu();

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void ShowPauseMenu();

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void ShowSettingsFromMain();

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void ShowSettingsFromPause();

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void BackFromSettings();

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void ResumeGame();

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void StartGame();

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void QuitToDesktop();

	UFUNCTION(BlueprintCallable, Category = "Menu")
	void OpenMainMenuLevel();

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Menu")
	TSubclassOf<UMeinMenuWidget> MainMenuClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Menu")
	TSubclassOf<UMyUserWidget> PauseMenuClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Menu")
	TSubclassOf<USettingsMenuWidget> SettingsMenuClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Levels")
	FName GameLevelName = "Level_1";

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Levels")
	FName MainMenuLevelName = "MenuLevel";

	UPROPERTY(BlueprintReadOnly, Category = "Menu")
	ESettingsOpenedFrom SettingsOpenedFrom = ESettingsOpenedFrom::None;

	UPROPERTY(BlueprintReadOnly, Category = "Menu")
	bool bIsPausedMenuOpen = false;

	UPROPERTY()
	UMeinMenuWidget* MainMenuRef = nullptr;

	UPROPERTY()
	UMyUserWidget* PauseMenuRef = nullptr;

	UPROPERTY()
	USettingsMenuWidget* SettingsRef = nullptr;

private:
	void ApplyMenuInputMode(UUserWidget* FocusWidget);
	void ApplyTopDownGameInputMode();
	void TogglePauseMenu();

};
