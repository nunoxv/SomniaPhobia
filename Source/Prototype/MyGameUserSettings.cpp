// Fill out your copyright notice in the Description page of Project Settings.

#include "MyGameUserSettings.h"

UMyGameUserSettings::UMyGameUserSettings()
{
	// Default values if no save file exists
	BrightnessSliderValue = 0.5f; 
	SensitivitySliderValue = 0.5f;
}

UMyGameUserSettings* UMyGameUserSettings::GetMyGameUserSettings()
{
	return Cast<UMyGameUserSettings>(UGameUserSettings::GetGameUserSettings());
}

