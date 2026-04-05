// Fill out your copyright notice in the Description page of Project Settings.


#include "MenuPlayerController.h"
#include "MeinMenuWidget.h"
#include "MyUserWidget.h"
#include "SettingsMenuWidget.h"

#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"


void AMenuPlayerController::BeginPlay()
{
	Super::BeginPlay();

	bShowMouseCursor = true;
	bEnableClickEvents = true;
	bEnableMouseOverEvents = true;

	const FString CurrentLevelName = UGameplayStatics::GetCurrentLevelName(this, true);

	if (CurrentLevelName == MainMenuLevelName.ToString())
	{
		ShowMainMenu();
	}
	else
	{
		ApplyTopDownGameInputMode();
	}
}

void AMenuPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (InputComponent)
	{
		FInputActionBinding& PauseBinding =
			InputComponent->BindAction("Pause", IE_Pressed, this, &AMenuPlayerController::TogglePauseMenu);

		PauseBinding.bExecuteWhenPaused = true;
	}
}

void AMenuPlayerController::ApplyMenuInputMode(UUserWidget* FocusWidget)
{
	FInputModeUIOnly InputMode;

	if (FocusWidget)
	{
		InputMode.SetWidgetToFocus(FocusWidget->TakeWidget());
	}

	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);

	SetInputMode(InputMode);
	bShowMouseCursor = true;
	bEnableClickEvents = true;
	bEnableMouseOverEvents = true;

	SetIgnoreMoveInput(true);
	SetIgnoreLookInput(true);
}

void AMenuPlayerController::ApplyTopDownGameInputMode()
{
	FInputModeGameAndUI InputMode;
	InputMode.SetHideCursorDuringCapture(false);
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);

	SetInputMode(InputMode);
	bShowMouseCursor = true;
	bEnableClickEvents = true;
	bEnableMouseOverEvents = true;

	SetIgnoreMoveInput(false);
	SetIgnoreLookInput(false);
}

void AMenuPlayerController::ShowMainMenu()
{
	if (PauseMenuRef)
	{
		PauseMenuRef->RemoveFromParent();
		PauseMenuRef = nullptr;
	}

	if (SettingsRef)
	{
		SettingsRef->RemoveFromParent();
		SettingsRef = nullptr;
	}

	if (!MainMenuRef && MainMenuClass)
	{
		MainMenuRef = CreateWidget<UMeinMenuWidget>(this, MainMenuClass);
		if (MainMenuRef)
		{
			MainMenuRef->InitMenu(this);
			MainMenuRef->AddToViewport();
			MainMenuRef->SetKeyboardFocus();
		}
	}
	else if (MainMenuRef)
	{
		MainMenuRef->SetVisibility(ESlateVisibility::Visible);
	}

	ApplyMenuInputMode(MainMenuRef);
}

void AMenuPlayerController::ShowPauseMenu()
{
	if (!PauseMenuRef && PauseMenuClass)
	{
		PauseMenuRef = CreateWidget<UMyUserWidget>(this, PauseMenuClass);
		if (PauseMenuRef)
		{
			PauseMenuRef->InitMenu(this);
			PauseMenuRef->AddToViewport();
		}
	}
	else if (PauseMenuRef)
	{
		PauseMenuRef->SetVisibility(ESlateVisibility::Visible);
	}

	SetPause(true);
	bIsPausedMenuOpen = true;

	ApplyMenuInputMode(PauseMenuRef);
}

void AMenuPlayerController::ShowSettingsFromMain()
{
	SettingsOpenedFrom = ESettingsOpenedFrom::MainMenu;

	if (MainMenuRef)
	{
		MainMenuRef->SetVisibility(ESlateVisibility::Hidden);
	}

	if (!SettingsRef && SettingsMenuClass)
	{
		SettingsRef = CreateWidget<USettingsMenuWidget>(this, SettingsMenuClass);
		if (SettingsRef)
		{
			SettingsRef->InitMenu(this);
			SettingsRef->AddToViewport();
		}
	}
	else if (SettingsRef)
	{
		SettingsRef->SetVisibility(ESlateVisibility::Visible);
	}

	ApplyMenuInputMode(SettingsRef);
}

void AMenuPlayerController::ShowSettingsFromPause()
{
	SettingsOpenedFrom = ESettingsOpenedFrom::PauseMenu;

	if (PauseMenuRef)
	{
		PauseMenuRef->SetVisibility(ESlateVisibility::Hidden);
	}

	if (!SettingsRef && SettingsMenuClass)
	{
		SettingsRef = CreateWidget<USettingsMenuWidget>(this, SettingsMenuClass);
		if (SettingsRef)
		{
			SettingsRef->InitMenu(this);
			SettingsRef->AddToViewport();
		}
	}
	else if (SettingsRef)
	{
		SettingsRef->SetVisibility(ESlateVisibility::Visible);
	}

	ApplyMenuInputMode(SettingsRef);
}

void AMenuPlayerController::BackFromSettings()
{
	if (SettingsRef)
	{
		SettingsRef->SetVisibility(ESlateVisibility::Hidden);
	}

	if (SettingsOpenedFrom == ESettingsOpenedFrom::MainMenu)
	{
		if (MainMenuRef)
		{
			MainMenuRef->SetVisibility(ESlateVisibility::Visible);
			ApplyMenuInputMode(MainMenuRef);
		}
	}
	else if (SettingsOpenedFrom == ESettingsOpenedFrom::PauseMenu)
	{
		if (PauseMenuRef)
		{
			PauseMenuRef->SetVisibility(ESlateVisibility::Visible);
			ApplyMenuInputMode(PauseMenuRef);
		}
	}

	SettingsOpenedFrom = ESettingsOpenedFrom::None;
}

void AMenuPlayerController::ResumeGame()
{
	if(PauseMenuRef)
		{
			PauseMenuRef->RemoveFromParent();
			PauseMenuRef = nullptr;
 }

	if (SettingsRef)
	{
		SettingsRef->RemoveFromParent();
		 SettingsRef = nullptr;
	}

	SetPause(false);
	bIsPausedMenuOpen = false;
	SettingsOpenedFrom = ESettingsOpenedFrom::None;

	ApplyTopDownGameInputMode();
}

void AMenuPlayerController::StartGame()
{
	SetPause(false);
	UGameplayStatics::OpenLevel(this, GameLevelName);
}

void AMenuPlayerController::QuitToDesktop()
{
	UKismetSystemLibrary::QuitGame(this, this, EQuitPreference::Quit, true);
}

void AMenuPlayerController::OpenMainMenuLevel()
{
	SetPause(false);
	UGameplayStatics::OpenLevel(this, MainMenuLevelName);
}

void AMenuPlayerController::TogglePauseMenu()
{
	const FString CurrentLevelName = UGameplayStatics::GetCurrentLevelName(this, true);

	if (CurrentLevelName == MainMenuLevelName.ToString())
	{
		return;
	}

	if (!bIsPausedMenuOpen)
	{
		ShowPauseMenu();
	}
	else if (SettingsRef && SettingsRef->IsVisible())
	{
		BackFromSettings();
	}
	else
	{
		ResumeGame();
	}
}