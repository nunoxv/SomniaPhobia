// Fill out your copyright notice in the Description page of Project Settings.


#include "HouseBase.h"
#include "FallingTile.h"
#include "LoopGameInstance.h"
#include "NiagaraFunctionLibrary.h"
#include "PrototypeGameMode.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AHouseBase::AHouseBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	EntryTrigger = CreateDefaultSubobject<UBoxComponent>(TEXT("EntryTrigger"));
	RootComponent = EntryTrigger;
	EntryTrigger->OnComponentBeginOverlap.AddDynamic(this, &AHouseBase::OnPlayerEnter);
}

// Called when the game starts or when spawned
void AHouseBase::BeginPlay()
{
	Super::BeginPlay();
	
	// Find the GameMode and plug into the broadcast
	if (APrototypeGameMode* GM = Cast<APrototypeGameMode>(GetWorld()->GetAuthGameMode()))
	{
		GM->OnLoopChanged.AddDynamic(this, &AHouseBase::HandleLoopChanged);
	}
	
	TArray<UChildActorComponent*> ChildActors;
	GetComponents<UChildActorComponent>(ChildActors);

	if (ChildActors.Num() > 0)
	{
		ChildActors[0]->SetHiddenInGame(HouseType != EHouseType::Trap, true);
	}
	OnLoopRestarted();
}

void AHouseBase::OnLoopRestarted()
{
	ULoopGameInstance* LoopGI = Cast<ULoopGameInstance>(GetGameInstance());
	if (!LoopGI) return;

	if (LoopGI->IsHouseDestroyed(HouseID))
	{
		EntryTrigger->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		GetWorldTimerManager().ClearTimer(TrapTimerHandle);
        
		SwapHouseVisuals(true); 

		if (FloorTile)
		{
			FloorTile->HideTile();
		}
	}
	else
	{
		EntryTrigger->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		GetWorldTimerManager().ClearTimer(TrapTimerHandle);
        
		SwapHouseVisuals(false);
		
	}
}

void AHouseBase::OnPlayerEnter(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor->IsA(ACharacter::StaticClass()))
	{
		EntryTrigger->SetCollisionEnabled(ECollisionEnabled::NoCollision);

		if (HouseType == EHouseType::Exploding)
		{
			if (ULoopGameInstance* LoopGI = Cast<ULoopGameInstance>(GetGameInstance()))
			{
				LoopGI->MarkHouseDestroyed(HouseID);
			}
			GetWorldTimerManager().SetTimer(TrapTimerHandle, this, &AHouseBase::TriggerExplosion, 3.0f, false);
		}
		else if (HouseType == EHouseType::Trap)
		{
			if (ULoopGameInstance* LoopGI = Cast<ULoopGameInstance>(GetGameInstance()))
			{
				LoopGI->MarkHouseDestroyed(HouseID);
			}
			TriggerLockdown();
		}
	}
}

void AHouseBase::TriggerExplosion()
{
	FVector BlastLocation = GetActorLocation(); 
    
	UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), ExplosionVFX, BlastLocation);
	UGameplayStatics::PlaySoundAtLocation(this, ExplosionSound, BlastLocation);
    
	SwapHouseVisuals(true);
    
	if (APrototypeGameMode* GM = Cast<APrototypeGameMode>(UGameplayStatics::GetGameMode(GetWorld())))
	{
		GM->PlayerFell(UGameplayStatics::GetPlayerController(GetWorld(), 0));
	}
}

void AHouseBase::TriggerLockdown()
{
	GetWorldTimerManager().SetTimer(TrapTimerHandle, this, &AHouseBase::ExecuteDoorClose, DoorCloseDelay, false);
}

void AHouseBase::ExecuteDoorClose()
{
	UGameplayStatics::PlaySoundAtLocation(this, DoorCloseSound, GetActorLocation());
	BP_AnimateDoorsClose();
	GetWorldTimerManager().SetTimer(TrapTimerHandle, this, &AHouseBase::ExecuteFloorFall, FloorFallDelay, false);
}

void AHouseBase::ExecuteFloorFall()
{
	if (FloorTile)
	{
		FloorTile->StartFallSequence();
	}
    
	SwapHouseVisuals(true);

	if (APrototypeGameMode* GM = Cast<APrototypeGameMode>(UGameplayStatics::GetGameMode(GetWorld())))
	{
		GM->PlayerFell(UGameplayStatics::GetPlayerController(GetWorld(), 0));
	}
}

void AHouseBase::SwapHouseVisuals(bool bIsRuined)
{
	TArray<UActorComponent*> NormalMeshes = GetComponentsByTag(UStaticMeshComponent::StaticClass(), FName("Normal"));
	TArray<UActorComponent*> RuinedMeshes = GetComponentsByTag(UStaticMeshComponent::StaticClass(), FName("Ruined"));

	for (UActorComponent* Comp : NormalMeshes)
	{
		if (UStaticMeshComponent* Mesh = Cast<UStaticMeshComponent>(Comp))
		{
			Mesh->SetVisibility(!bIsRuined);
			Mesh->SetCollisionEnabled(bIsRuined ? ECollisionEnabled::NoCollision : ECollisionEnabled::QueryAndPhysics);
		}
	}
	
	for (UActorComponent* Comp : RuinedMeshes)
	{
		if (UStaticMeshComponent* Mesh = Cast<UStaticMeshComponent>(Comp))
		{
			Mesh->SetVisibility(bIsRuined);
			Mesh->SetCollisionEnabled(bIsRuined ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
		}
	}
}

void AHouseBase::HandleLoopChanged(int32 NewLoop)
{
	OnLoopRestarted(); 
}