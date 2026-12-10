// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameUserSettings.h"
#include "MyGameUserSettings.generated.h"

/**
 * 
 */
UCLASS()
class PROTOTYPE_API UMyGameUserSettings : public UGameUserSettings
{
	GENERATED_BODY()
	
public:
	UMyGameUserSettings();

	// Helper function to easily get our custom settings
	UFUNCTION(BlueprintCallable, Category = "Settings")
	static UMyGameUserSettings* GetMyGameUserSettings();

	// The 'Config' specifier tells Unreal to save this to the .ini file
	UPROPERTY(Config)
	float BrightnessSliderValue;

	UPROPERTY(Config)
	float SensitivitySliderValue;
	
};
