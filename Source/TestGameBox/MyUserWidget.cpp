// Fill out your copyright notice in the Description page of Project Settings.


#include "MyUserWidget.h"
#include "Components/Button.h"
#include "MenuPlayerController.h"


bool UMyUserWidget::Initialize()
{
	const bool bSuccess = Super::Initialize();

	if (Button_Continue)
	{
		Button_Continue->OnClicked.AddDynamic(this, &UMyUserWidget::HandleContinueClicked);
	}

	if (Button_Options)
	{
		Button_Options->OnClicked.AddDynamic(this, &UMyUserWidget::HandleOptionsClicked);
	}

	if (Button_MainMenu)
	{
		Button_MainMenu->OnClicked.AddDynamic(this, &UMyUserWidget::HandleMainMenuClicked);
	}

	return bSuccess;
}

void UMyUserWidget::InitMenu(AMenuPlayerController* InController)
{
	ControllerRef = InController;
}

void UMyUserWidget::HandleContinueClicked()
{
	if (ControllerRef)
	{
		ControllerRef->ResumeGame();
	}
}

void UMyUserWidget::HandleOptionsClicked()
{
	if (ControllerRef)
	{
		ControllerRef->ShowSettingsFromPause();
	}
}

void UMyUserWidget::HandleMainMenuClicked()
{
	if (ControllerRef)
	{
		ControllerRef->OpenMainMenuLevel();
	}
}