// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WakeUpWidget.generated.h"

/**
 * 
 */
UCLASS()
class PROTOTYPE_API UWakeUpWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	// C++ can call this, but Blueprints will define what it actually does
	UFUNCTION(BlueprintImplementableEvent, Category = "Cinematics")
	void PlayBlink();
	
};
