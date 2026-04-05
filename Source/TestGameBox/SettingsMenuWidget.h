// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SettingsMenuWidget.generated.h"


class UButton;
class USlider;
class UComboBoxString;
class UTextBlock;
class AMenuPlayerController;
/**
 * 
 */
UCLASS()
class TESTGAMEBOX_API USettingsMenuWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable)
	void InitMenu(AMenuPlayerController* InController);

protected:
	virtual bool Initialize() override;
	virtual void NativeConstruct() override;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget), Category = "Settings")
	UButton* Button_Back;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget), Category = "Settings")
	USlider* Slider_Volume;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget), Category = "Settings")
	UTextBlock* Text_VolumeValue;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget), Category = "Settings")
	UComboBoxString* Combo_Resolution;

	UFUNCTION()
	void HandleBackClicked();

	UFUNCTION()
	void HandleVolumeChanged(float Value);

	UFUNCTION()
	void HandleResolutionChanged(FString SelectedItem, ESelectInfo::Type SelectionType);

	void RefreshVolumeText();
	void FillResolutionOptions();

	UPROPERTY()
	AMenuPlayerController* ControllerRef = nullptr;

};
