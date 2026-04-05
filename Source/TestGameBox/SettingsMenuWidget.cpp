// Fill out your copyright notice in the Description page of Project Settings.


#include "SettingsMenuWidget.h"
#include "Components/Button.h"
#include "Components/Slider.h"
#include "Components/TextBlock.h"
#include "Components/ComboBoxString.h"
#include "GameFramework/GameUserSettings.h"
#include "MenuPlayerController.h"

bool USettingsMenuWidget::Initialize()
{
	const bool bSuccess = Super::Initialize();

	if (Button_Back)
	{
		Button_Back->OnClicked.AddDynamic(this, &USettingsMenuWidget::HandleBackClicked);
	}

	if (Slider_Volume)
	{
		Slider_Volume->OnValueChanged.AddDynamic(this, &USettingsMenuWidget::HandleVolumeChanged);
	}

	if (Combo_Resolution)
	{
		Combo_Resolution->OnSelectionChanged.AddDynamic(this, &USettingsMenuWidget::HandleResolutionChanged);
	}

	return bSuccess;
}

void USettingsMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	FillResolutionOptions();

	if (Slider_Volume)
	{
		Slider_Volume->SetValue(1.0f);
	}

	RefreshVolumeText();
}

void USettingsMenuWidget::InitMenu(AMenuPlayerController* InController)
{
	ControllerRef = InController;
}

void USettingsMenuWidget::HandleBackClicked()
{
	if (ControllerRef)
	{
		ControllerRef->BackFromSettings();
	}
}

void USettingsMenuWidget::HandleVolumeChanged(float Value)
{
	RefreshVolumeText();

	// Здесь позже можно подключить реальное изменение громкости через SoundMix / SoundClass
}

void USettingsMenuWidget::HandleResolutionChanged(FString SelectedItem, ESelectInfo::Type SelectionType)
{
	UGameUserSettings* Settings = GEngine ? GEngine->GetGameUserSettings() : nullptr;
	if (!Settings)
	{
		return;
	}

	if (SelectedItem == TEXT("1280x720"))
	{
		Settings->SetScreenResolution(FIntPoint(1280, 720));
	}
	else if (SelectedItem == TEXT("1920x1080"))
	{
		Settings->SetScreenResolution(FIntPoint(1920, 1080));
	}
	else if (SelectedItem == TEXT("2560x1440"))
	{
		Settings->SetScreenResolution(FIntPoint(2560, 1440));
	}

	Settings->ApplySettings(false);
}

void USettingsMenuWidget::RefreshVolumeText()
{
	if (!Slider_Volume || !Text_VolumeValue)
	{
		return;
	}

	const int32 Percent = FMath::RoundToInt(Slider_Volume->GetValue() * 100.0f);
	Text_VolumeValue->SetText(FText::FromString(FString::Printf(TEXT("%d%%"), Percent)));
}

void USettingsMenuWidget::FillResolutionOptions()
{
	if (!Combo_Resolution)
	{
		return;
	}

	Combo_Resolution->ClearOptions();
	Combo_Resolution->AddOption(TEXT("1280x720"));
	Combo_Resolution->AddOption(TEXT("1920x1080"));
	Combo_Resolution->AddOption(TEXT("2560x1440"));
	Combo_Resolution->SetSelectedOption(TEXT("1920x1080"));
}