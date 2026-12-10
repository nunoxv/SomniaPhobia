// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "StaminaComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStaminaChanged, float, NewStamina);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnExhausted);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRecovered);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class PROTOTYPE_API UStaminaComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UStaminaComponent();

	//Blueprint callable function to modify stamina
	UPROPERTY(BlueprintAssignable, Category = "Stamina")
	FOnStaminaChanged OnStaminaChanged;

	//Blueprint callable function to notify exhaustion and recovery
	UPROPERTY(BlueprintAssignable, Category = "Stamina")
	FOnExhausted OnExhausted;

	UPROPERTY(BlueprintAssignable, Category = "Stamina")
	FOnRecovered OnRecovered;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float MaxStamina = 100.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float DrainRate = 20.f;      

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float RecoveryRate = 10.f;  

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float RecoveryDelay = 1.5f;  

	//State
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stamina")
	float CurrentStamina;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stamina")
	bool bExhausted = false;

	UFUNCTION(BlueprintCallable, Category = "Stamina")
	void DrainStamina(float DeltaTime);

	UFUNCTION(BlueprintCallable, Category = "Stamina")
	void RecoverStamina(float DeltaTime);

	UFUNCTION(BlueprintPure, Category = "Stamina")
	float GetStaminaPercent() const { return CurrentStamina / MaxStamina; }

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

private:
	float TimeSinceLastDrain = 0.f;
		
};
