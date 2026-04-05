// Fill out your copyright notice in the Description page of Project Settings.


#include "MyTestCharacter.h"
#include "BucketActor.h"
#include "Components/CapsuleComponent.h"
#include "EngineUtils.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
AMyTestCharacter::AMyTestCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

    //// Настройка Capsule для Overlap
    //GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    //GetCapsuleComponent()->SetCollisionResponseToAllChannels(ECR_Overlap);
    //GetCapsuleComponent()->SetGenerateOverlapEvents(true);

   
    GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);

  
    GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    GetCapsuleComponent()->SetCollisionResponseToAllChannels(ECR_Block);

   
    GetCharacterMovement()->MaxWalkSpeed = 600.f;

  
    if (GetMesh())
    {
        GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, -96.f));
        GetMesh()->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
    }

}

// Called when the game starts or when spawned
void AMyTestCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AMyTestCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AMyTestCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAction("Deposit", IE_Pressed, this, &AMyTestCharacter::TryDepositGarbage);

}

void AMyTestCharacter::AddGarbage()
{
    GarbageCount++;
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Red, TEXT("AddGarbage CALLED"));
    }

    OnGarbageUpdate(GarbageCount);

    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Green, TEXT("Event SENT"));
    }
}

void AMyTestCharacter::TryDepositGarbage()
{
    FVector Start = GetActorLocation();
    FVector End = Start + GetActorForwardVector() * 500.f;

    FHitResult Hit;

    FCollisionQueryParams Params;
    Params.AddIgnoredActor(this); // игнорируем себя

    bool bHit = GetWorld()->LineTraceSingleByChannel(
        Hit,
        Start,
        End,
        ECC_Visibility,
        Params
    );

    if (!bHit || !Hit.GetActor())
    {
        if (GEngine)
            GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Red, TEXT("Trace MISS"));
        return;
    }

    
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Yellow, Hit.GetActor()->GetName());
    }

    
    ABucketActor* Bucket = Cast<ABucketActor>(Hit.GetActor());

    if (!Bucket && Hit.GetComponent())
    {
        Bucket = Cast<ABucketActor>(Hit.GetComponent()->GetOwner());
    }

    if (!Bucket)
    {
        if (GEngine)
            GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Red, TEXT("Not a bucket"));
        return;
    }

    
    if (GarbageCount > 0)
    {
        int32 Added = Bucket->AddGarbage(GarbageCount);

       
        GarbageCount -= Added;

        OnGarbageUpdate(GarbageCount);

        if (GEngine)
        {
            if (Added > 0)
            {
                GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Green, TEXT("Deposited!"));
            }
            else
            {
                GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Red, TEXT("Bucket FULL"));
            }
        }
    }
}
