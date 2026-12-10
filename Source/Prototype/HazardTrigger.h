// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "HazardTrigger.generated.h"

class UBoxComponent;

UCLASS()
class PROTOTYPE_API AHazardTrigger : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AHazardTrigger();
	
	// Call this from your GameMode when the player respawns
	UFUNCTION(BlueprintCallable, Category = "Hazard")
	void ResetHazard();
	
	// Object Time to fall
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Fall Time")
	float FallTime;
	
	//StaticMesh
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* FallingObjectMesh;

	// Trigger box
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UBoxComponent* FallTriggerZone;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
private:
	void SpawnFallingObject();

	
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, 
						UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, 
						bool bFromSweep, const FHitResult& SweepResult);
	
	UFUNCTION()
	void OnFallingObjectHit(
		UPrimitiveComponent* HitComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		FVector NormalImpulse,
		const FHitResult& Hit);
	
	bool bTriggerOnlyOnce = true;
	bool bHasBeenTriggered = false;
	
	FVector InitialLocation;
	FRotator InitialRotation;

};
