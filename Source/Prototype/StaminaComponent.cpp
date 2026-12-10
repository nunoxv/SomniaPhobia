// Fill out your copyright notice in the Description page of Project Settings.

#include "StaminaComponent.h"

// Sets default values for this component's properties
UStaminaComponent::UStaminaComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UStaminaComponent::BeginPlay()
{
	Super::BeginPlay();
	CurrentStamina = MaxStamina;
}

void UStaminaComponent::DrainStamina(float DeltaTime)
{
    if (bExhausted) return;

    TimeSinceLastDrain = 0.f;
    CurrentStamina = FMath::Clamp(CurrentStamina - DrainRate * DeltaTime, 0.f, MaxStamina);
    OnStaminaChanged.Broadcast(CurrentStamina);

    if (CurrentStamina <= 0.f)
    {
        bExhausted = true;
        OnExhausted.Broadcast();
    }
}

void UStaminaComponent::RecoverStamina(float DeltaTime)
{
    TimeSinceLastDrain += DeltaTime;
    if (TimeSinceLastDrain < RecoveryDelay) return;

    CurrentStamina = FMath::Clamp(CurrentStamina + RecoveryRate * DeltaTime, 0.f, MaxStamina);
    OnStaminaChanged.Broadcast(CurrentStamina);
    
    if (bExhausted && CurrentStamina >= MaxStamina * 0.25f)
    {
        bExhausted = false;
        OnRecovered.Broadcast();
    }
}