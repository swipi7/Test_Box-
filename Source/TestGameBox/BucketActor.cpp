// Fill out your copyright notice in the Description page of Project Settings.


#include "BucketActor.h"
#include "Components/StaticMeshComponent.h"
#include "MyTestCharacter.h"
#include "TestGameStateBox.h"
#include "Engine/Engine.h"


// Sets default values
ABucketActor::ABucketActor()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    RootComponent = MeshComponent;

    // Можно оставить Block (лучше для LineTrace)
    MeshComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    MeshComponent->SetCollisionResponseToAllChannels(ECR_Block);


}

// Called when the game starts or when spawned
void ABucketActor::BeginPlay()
{
	Super::BeginPlay();
	
    
    GameStateRef = GetWorld()->GetGameState<ATestGameStateBox>();

    if (!GameStateRef && GEngine)
        GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("GameState not found!"));
}

int32 ABucketActor::AddGarbage(int32 Amount)
{
    if (GEngine)
        GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Yellow, TEXT("AddGarbage CALLED"));

    if (bIsFull || CurrentAmount >= MaxCapacity)
    {
        if (GEngine)
            GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Red, TEXT("Bucket FULL"));
        return 0;
    }

    int32 Space = MaxCapacity - CurrentAmount;
    int32 Added = FMath::Min(Space, Amount);

    CurrentAmount += Added;

    // Вызываем ивент обновления
    OnBucketUpdated.Broadcast(CurrentAmount, MaxCapacity);

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Green,
            FString::Printf(TEXT("Bucket %d: %d / %d"), BucketID, CurrentAmount, MaxCapacity));
    }

    // Проверяем, заполнилось ли ведро
    if (CurrentAmount >= MaxCapacity && !bIsFull)
    {
        bIsFull = true;

        if (GEngine)
            GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Yellow,
                FString::Printf(TEXT("Bucket %d is FULL!"), BucketID));

        // ВЫЗЫВАЕМ ИВЕНТ ЗАПОЛНЕНИЯ ВЕДРА
        OnBucketFull.Broadcast();
    }

    // Всегда сообщаем GameState о добавлении мусора
    if (GameStateRef)
    {
        for (int32 i = 0; i < Added; i++)
        {
            GameStateRef->AddGarbageToBucket(BucketID);
        }
    }

    return Added;
}

float ABucketActor::GetFillPercent() const
{
    if (MaxCapacity == 0) return 0.f;
    return (float)CurrentAmount / (float)MaxCapacity;
}


