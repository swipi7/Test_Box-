// Fill out your copyright notice in the Description page of Project Settings.


#include "TestGameModeBox.h"
#include "TestGameStateBox.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

void ATestGameModeBox::BeginPlay()
{
    Super::BeginPlay();

    if (GEngine)
        GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("GameMode BeginPlay"));

    // 
    APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
    if (PC)
    {
        PC->SetPause(false);

        FInputModeGameAndUI InputMode;
        InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
        InputMode.SetHideCursorDuringCapture(false);

        PC->SetInputMode(InputMode);
        PC->bShowMouseCursor = true;

        if (GEngine)
            GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green, TEXT("Input restored (GameAndUI)"));
    }

    // Подписка на победу
    if (ATestGameStateBox* GS = GetWorld()->GetGameState<ATestGameStateBox>())
    {
        GS->OnVictory.AddDynamic(this, &ATestGameModeBox::OnVictory);

        if (GEngine)
            GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Subscribed to OnVictory"));
    }
    else
    {
        if (GEngine)
            GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("GameState NOT found!"));
    }
}

void ATestGameModeBox::OnVictory()
{
    if (GEngine)
        GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("OnVictory RECEIVED!"));

    EndGame();
}

void ATestGameModeBox::EndGame()
{
    if (GEngine)
        GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("EndGame CALLED!"));

    APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
    if (PC)
    {
        // Ставим игру на паузу
        PC->SetPause(true);

       
        FInputModeGameAndUI InputMode;
        InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
        InputMode.SetHideCursorDuringCapture(false);

        PC->SetInputMode(InputMode);
        PC->bShowMouseCursor = true;

        if (GEngine)
            GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("GAME PAUSED (GameAndUI)"));
    }
    else
    {
        if (GEngine)
            GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("PlayerController NOT found!"));
    }
}