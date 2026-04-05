// Fill out your copyright notice in the Description page of Project Settings.


#include "GarbareActor.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/Engine.h"
#include "MyTestCharacter.h"
#include "TestGameStateBox.h"
#include "Components/CapsuleComponent.h"

AGarbareActor::AGarbareActor()
{
    PrimaryActorTick.bCanEverTick = false;

    // Создаём меш куба
    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    RootComponent = MeshComponent;

    // Настройки коллизии для Overlap
    MeshComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    MeshComponent->SetCollisionResponseToAllChannels(ECR_Overlap);
    MeshComponent->SetGenerateOverlapEvents(true);

    // Привязка события Overlap
    MeshComponent->OnComponentBeginOverlap.AddDynamic(this, &AGarbareActor::OnOverlapBegin);

}

void AGarbareActor::BeginPlay()
{
    Super::BeginPlay();

    // Если MeshToUse задан ? применяем его
    if (MeshToUse)
    {
        MeshComponent->SetStaticMesh(MeshToUse);
    }
    // Получить GameState
    GameStateRef = GetWorld()->GetGameState<ATestGameStateBox>();
}

void AGarbareActor::OnOverlapBegin(
    UPrimitiveComponent* OverlappedComp,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult)
{
    if (!OtherActor) return;

    if (AMyTestCharacter* Player = Cast<AMyTestCharacter>(OtherActor))
    {
        if (GEngine)
            GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Blue, TEXT("Picked Garbage"));

        Player->AddGarbage();

        // СООБЩАЕМ GAMESTATE О СБОРЕ
        if (GameStateRef)
        {
            GameStateRef->OnGarbageCollected();
        }

        Destroy();
    }
}