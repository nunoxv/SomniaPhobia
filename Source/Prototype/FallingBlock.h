// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Materials/MaterialInterface.h"
#include "GameFramework/Actor.h"
#include "FallingBlock.generated.h"

class UStaticMeshComponent;
class UBoxComponent;

UCLASS()
class PROTOTYPE_API AFallingBlock : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AFallingBlock();
	
	// Call this to reset the block back to its roof position
	UFUNCTION(BlueprintCallable, Category = "Falling Block")
	void ResetBlock();
			
	FORCEINLINE bool ShouldResetOnPlayerDeath() const { return bResetOnPlayerDeath; }
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	// How long to wait after the player overlaps before the block starts shaking
	UPROPERTY(EditAnywhere, Category = "Trap Settings")
	float FallDelay = 4.0f;
	
	UFUNCTION()
	void HandleLoopChanged(int32 NewLoop);
	
	UPROPERTY(EditAnywhere, Category = "Materials")
	UMaterialInterface* DefaultMaterial;

	UPROPERTY(EditAnywhere, Category = "Materials")
	UMaterialInterface* DiscoveredMaterial;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
private:

	UPROPERTY(VisibleAnywhere, Category = "Materials")
	bool bMaterialChanged = false;
	
	UPROPERTY(EditAnywhere, Category = "Falling Block|Config")
	bool bResetOnPlayerDeath = true;
	
	// Components
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* BlockMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UBoxComponent* TriggerZone;

	// Configurable Properties
	UPROPERTY(EditAnywhere, Category = "Falling Block|Config")
	float ShakeDuration = 3.0f;

	UPROPERTY(EditAnywhere, Category = "Falling Block|Config")
	float ShakeAmplitude = 10.0f;

	UPROPERTY(EditAnywhere, Category = "Falling Block|Config")
	float ShakeFrequency = 25.0f;

	FVector InitialLocation;
	FRotator InitialRotation;

	bool bIsShaking = false;
	bool bIsFalling = false;
	bool bHasTriggered = false;
	float ShakeStartTime = 0.0f;
	float NoiseOffsetX = 0.0f;
	float NoiseOffsetY = 0.0f;
	
	FTimerHandle FallTimerHandle;

	// FUNCTIONS
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, 
						UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, 
						bool bFromSweep, const FHitResult& SweepResult);
	void BeginShaking();
	//void BeginShaking();

	void RandomizeNoise();
	void StartFalling();

};
