// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NiagaraSystem.h"
#include "GameFramework/Actor.h"
#include "HouseBase.generated.h"

class UBoxComponent;
class AFallingTile;

UENUM(BlueprintType)
enum class EHouseType : uint8
{
	Safe,
	Exploding,
	Trap
};

UCLASS()
class PROTOTYPE_API AHouseBase : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AHouseBase();
	
	// Called by the GameMode when the player respawns
	void OnLoopRestarted();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Explosionlight")
	UNiagaraSystem* ExplosionVFX;
	
protected:	
	UFUNCTION()
	void HandleLoopChanged(int32 NewLoop);
	
	// Audio
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "House | Audio")
	USoundBase* ExplosionSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "House | Audio")
	USoundBase* DoorCloseSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "House | Audio")
	USoundBase* FloorFallSound;
    
	/** Reference to the single floor tile that should fall in this house */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trap | Lockdown")
	AFallingTile* FloorTile;

	/** Blueprint hook to easily animate doors sliding or slamming shut using Timelines */
	UFUNCTION(BlueprintImplementableEvent, Category = "Trap | Lockdown")
	void BP_AnimateDoorsClose();
	
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	// Helper function to handle the arrays
	void SwapHouseVisuals(bool bIsRuined);
	
	// How far the explosion blast wave reaches (in centimeters)
	UPROPERTY(EditAnywhere, Category = "House Settings|Explosion")
	float ExplosionRadius = 600.f;

	// How hard loose objects get thrown away
	UPROPERTY(EditAnywhere, Category = "House Settings|Explosion")
	float ExplosionStrength = 3000.f;
	
	// Unique ID set in the editor for each house (e.g., "House_Village_01")
	UPROPERTY(EditInstanceOnly, Category = "House Settings")
	FName HouseID;

	UPROPERTY(EditAnywhere, Category = "House Settings")
	EHouseType HouseType;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UBoxComponent* EntryTrigger;

	UFUNCTION()
	void OnPlayerEnter(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, 
					   UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, 
					   bool bFromSweep, const FHitResult& SweepResult);

	// Trap Logic
	void TriggerExplosion();
	void TriggerLockdown();

	// Visual swapping
	UFUNCTION(BlueprintImplementableEvent, Category = "House Events")
	void SetupAsNormal();

	UFUNCTION(BlueprintImplementableEvent, Category = "House Events")
	void SetupAsRuined();
	
	
	/** Time in seconds after player enters before the doors slam shut */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trap | Lockdown")
	float DoorCloseDelay = 3.0f;

	/** Time in seconds after doors close before the floor starts to fall */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Trap | Lockdown")
	float FloorFallDelay = 4.5f;

	// The sequential steps of the trap
	void ExecuteDoorClose();
	void ExecuteFloorFall();
	
private:
	FTimerHandle TrapTimerHandle;
	UChildActorComponent* TrapChildActor = nullptr;
};
