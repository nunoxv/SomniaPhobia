// Copyright Epic Games, Inc. All Rights Reserved.

#include "PrototypeGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/Character.h"
#include "LoopGameInstance.h"

class AHouseBase;
class ULoopGameInstance;

APrototypeGameMode::APrototypeGameMode()
{
	// stub
}

void APrototypeGameMode::BeginPlay()
{
    Super::BeginPlay();

    // Start a repeating global timer that triggers lightning strikes
    GetWorldTimerManager().SetTimer(
        LightningTimerHandle,
        this,
        &APrototypeGameMode::SpawnLightning,
        LightningInterval,
        true,
        LightningInterval
    );
    
    if (LoopWidgetClass)
    {
        APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
        if (PC)
        {
            UUserWidget* LoopWidget = CreateWidget<UUserWidget>(PC, LoopWidgetClass);
            if (LoopWidget)
            {
                LoopWidget->AddToViewport();
            }
        }
    }
}

void APrototypeGameMode::PlayerFell(AController* DeadPlayer)
{
    if (!DeadPlayer || bIsRespawning) return;
    bIsRespawning = true; 

    GetWorldTimerManager().ClearTimer(LightningTimerHandle);

    TArray<AActor*> ActiveStrikes;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), ALightningStrike::StaticClass(), ActiveStrikes);
    for (AActor* Strike : ActiveStrikes)
    {
        if (Strike) Strike->Destroy(); 
    }

    FTimerHandle TimerHandle;
    FTimerDelegate Delegate;
    Delegate.BindUFunction(this, FName("DoRespawn"), DeadPlayer);
    GetWorldTimerManager().SetTimer(TimerHandle, Delegate, RespawnDelay, false);
}

void APrototypeGameMode::DoRespawn(AController* Controller)
{
    if (!Controller) return;

    if (APawn* OldPawn = Controller->GetPawn())
    {
        OldPawn->Destroy();
    }
    
    if (ULoopGameInstance* LoopGI = Cast<ULoopGameInstance>(GetGameInstance()))
    {
        LoopGI->CurrentLoop++; 
        LoopCount = LoopGI->CurrentLoop; 
    }
    
    TArray<AActor*> FoundHazards;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), AHazardTrigger::StaticClass(), FoundHazards);
    for (AActor* HazardActor : FoundHazards)
    {
        if (AHazardTrigger* Hazard = Cast<AHazardTrigger>(HazardActor))
        {
            Hazard->ResetHazard();
        }
    }
    
        switch (LoopCount)
        {
            case 2:
                LightningInterval = 25.0f; 
                break;
            case 8:
                LightningInterval = 20.0f; 
                break;
            default:
                LightningInterval = 30.0f; 
                break;
        }
    
    OnLoopChanged.Broadcast(LoopCount);
    
    RestartPlayer(Controller);

    GetWorldTimerManager().SetTimer(LightningTimerHandle,this,&APrototypeGameMode::SpawnLightning,LightningInterval,true,
        LightningInterval 
    );

    bIsRespawning = false; 
}

void APrototypeGameMode::SpawnLightning()
{
    if (!LightningClass) return; 

    ACharacter* Player = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
    if (!Player) return;

    // Spawn the lightning actor exactly at the player location
    FVector SpawnLocation = Player->GetActorLocation();
    FRotator SpawnRotation = FRotator::ZeroRotator;

    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    GetWorld()->SpawnActor<ALightningStrike>(LightningClass, SpawnLocation, SpawnRotation, SpawnParams);
}