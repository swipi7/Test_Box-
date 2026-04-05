// Fill out your copyright notice in the Description page of Project Settings.


#include "MeinMenuWidget.h"
#include "Components/Button.h"
#include "MenuPlayerController.h"

bool UMeinMenuWidget::Initialize()
{
	const bool bSuccess = Super::Initialize();

	if (Button_Play)
	{
		Button_Play->OnClicked.AddDynamic(this, &UMeinMenuWidget::HandlePlayClicked);
	}

	if (Button_Settings)
	{
		Button_Settings->OnClicked.AddDynamic(this, &UMeinMenuWidget::HandleSettingsClicked);
	}

	if (Button_Quit)
	{
		Button_Quit->OnClicked.AddDynamic(this, &UMeinMenuWidget::HandleQuitClicked);
	}

	return bSuccess;
}

void UMeinMenuWidget::InitMenu(AMenuPlayerController* InController)
{
	ControllerRef = InController;
}

void UMeinMenuWidget::HandlePlayClicked()
{
	if (ControllerRef)
	{
		ControllerRef->StartGame();
	}
}

void UMeinMenuWidget::HandleSettingsClicked()
{
	if (ControllerRef)
	{
		ControllerRef->ShowSettingsFromMain();
	}
}

void UMeinMenuWidget::HandleQuitClicked()
{
	if (ControllerRef)
	{
		ControllerRef->QuitToDesktop();
	}
}