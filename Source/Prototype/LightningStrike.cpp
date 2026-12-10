// Fill out your copyright notice in the Description page of Project Settings.


#include "LightningStrike.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "PrototypeGameMode.h"

// Sets default values
ALightningStrike::ALightningStrike()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

}

// Called when the game starts or when spawned
void ALightningStrike::BeginPlay()
{
	Super::BeginPlay();
	AttemptStrike();
}

void ALightningStrike::AttemptStrike()
{
	if (IsPlayerInsideShelter())
	{
		Destroy(); 
		return;
	}
	
	if (IsLocationInsideShelter(PendingStrikeLocation))
	{
		Destroy(); // Clean up if target location is safe
		return;
	}

	float SparksDelay = FMath::Max(0.f, StrikeDelay - WarningDuration);

	GetWorldTimerManager().SetTimer(
	   SparksTimerHandle,
	   this,
	   &ALightningStrike::StartSparks,
	   SparksDelay,
	   false
	);

	GetWorldTimerManager().SetTimer(
	   DelayedStrikeTimerHandle,
	   this,
	   &ALightningStrike::ExecuteStrike,
	   StrikeDelay,
	   false
	);
}

void ALightningStrike::ExecuteStrike()
{
	StopSparks();
	
	PendingStrikeLocation = GetRandomStrikeLocation();
	
	if (IsLocationInsideShelter(PendingStrikeLocation))
	{
		Destroy();
		return;
	}

	if (LightningVFX)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), LightningVFX, PendingStrikeLocation);
	}

	if (ThunderSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, ThunderSound, PendingStrikeLocation);
	}

	ACharacter* Player = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	if (Player)
	{
		float DistanceToPlayer = FVector::Dist(PendingStrikeLocation, Player->GetActorLocation());
        
		if (DistanceToPlayer <= DamageRadius)
		{
			APrototypeGameMode* GM = Cast<APrototypeGameMode>(GetWorld()->GetAuthGameMode());
			if (GM)
			{
				AController* PC = Player->GetController();
				if (PC)
				{
					GM->PlayerFell(PC);
				}
			}
		}
	}
	DrawDebugSphere(GetWorld(), PendingStrikeLocation, DamageRadius, 12, FColor::Yellow, false, 2.0f);
	Destroy();
}

bool ALightningStrike::IsLocationInsideShelter(const FVector& Location) const
{
	TArray<AActor*> ShelterVolumes;
	UGameplayStatics::GetAllActorsWithTag(GetWorld(), ShelterVolumeTag, ShelterVolumes);

	for (AActor* Volume : ShelterVolumes)
	{
		if (!Volume) continue;

		// Use the actor's bounding box for a fast check
		FBox Bounds = Volume->GetComponentsBoundingBox();
		if (Bounds.IsInsideOrOn(Location))
		{
			return true;
		}
	}
	return false;
}

bool ALightningStrike::IsPlayerInsideShelter() const
{
	ACharacter* Player = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	if (!Player) return false;

	return IsLocationInsideShelter(Player->GetActorLocation());
}

FVector ALightningStrike::GetRandomStrikeLocation() const
{
	ACharacter* Player = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
	FVector BaseLocation = Player ? Player->GetActorLocation() : GetActorLocation();

	FVector TraceStart = BaseLocation + FVector(0.0f, 0.0f, TraceStartHeight);
	FVector TraceEnd   = BaseLocation + FVector(0.0f, 0.0f, -1000.0f);

	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
    
	if (Player)
	{
		Params.AddIgnoredActor(Player);
	}

	bool bHit = GetWorld()->LineTraceSingleByChannel(
	   Hit, TraceStart, TraceEnd, ECC_WorldStatic, Params);

	return bHit ? Hit.ImpactPoint : BaseLocation;
}

void ALightningStrike::StartSparks()
{
	ACharacter* Player = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);

	if (!Player || !SparksVFX)
		return;

	FVector GroundLocation = Player->GetActorLocation();
	GroundLocation.Z -= 90.f;

	ActiveSparksComponent =
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(),
			SparksVFX,
			GroundLocation
		);

	GetWorldTimerManager().SetTimer(
		AttachSparksTimerHandle,
		this,
		&ALightningStrike::AttachSparksToPlayer,
		SparksFollowDelay,
		false
	);
}

void ALightningStrike::StopSparks()
{
	if (ActiveSparksComponent && ActiveSparksComponent->IsValidLowLevel())
	{
		ActiveSparksComponent->DeactivateImmediate();
		ActiveSparksComponent->DestroyComponent();
		ActiveSparksComponent = nullptr;
	}
}

void ALightningStrike::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	GetWorldTimerManager().ClearTimer(SparksTimerHandle);
	GetWorldTimerManager().ClearTimer(DelayedStrikeTimerHandle);
    
	StopSparks();

	Super::EndPlay(EndPlayReason);
}

void ALightningStrike::AttachSparksToPlayer()
{
	ACharacter* Player = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);

	if (!Player || !ActiveSparksComponent)
		return;

	ActiveSparksComponent->AttachToComponent(Player->GetRootComponent(),FAttachmentTransformRules::KeepWorldTransform);
}