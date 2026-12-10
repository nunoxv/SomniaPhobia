// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LightningStrike.generated.h"

class UNiagaraComponent;
class UNiagaraSystem;

UCLASS()
class PROTOTYPE_API ALightningStrike : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALightningStrike();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;


	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lightning")
	UNiagaraSystem* SparksVFX;

	// How long sparks follow the player before the strike (should match StrikeDelay)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lightning")
	float SparksLeadTime = 3.0f;

	// Random offset radius around player (cm)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lightning")
	float StrikeRadius = 800.0f;

	// Delay between warning and actual strike (seconds)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lightning")
	float StrikeDelay = 5.0f;

	// Height above ground to start the trace
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lightning")
	float TraceStartHeight = 5000.0f;

	// Damage radius
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lightning")
	float DamageRadius = 200.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lightning")
	UNiagaraSystem* LightningVFX;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lightning")
	class USoundBase* ThunderSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lightning")
	FName ShelterVolumeTag = "LightningShelter";
	
	UPROPERTY(EditAnywhere, Category="Lightning")
	float SparksFollowDelay = 0.4f;

private:
	
	FTimerHandle SparksTimerHandle;
	
	FTimerHandle AttachSparksTimerHandle;
   
	
	UPROPERTY(EditAnywhere, Category="Lightning")
	float WarningDuration = 3.0f;
	
	UPROPERTY()
	UNiagaraComponent* ActiveSparksComponent;

	void StartSparks();
	void StopSparks();
	
	FTimerHandle StrikeTimerHandle;
	FTimerHandle DelayedStrikeTimerHandle;
	FVector PendingStrikeLocation;

	void AttemptStrike();
	UFUNCTION()
	void AttachSparksToPlayer();
	void ExecuteStrike();
	bool IsLocationInsideShelter(const FVector& Location) const;
	bool IsPlayerInsideShelter() const;
	FVector GetRandomStrikeLocation() const;
};
