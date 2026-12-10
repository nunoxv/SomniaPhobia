// Fill out your copyright notice in the Description page of Project Settings.

#include "SettingsMenu.h"

#include "EngineUtils.h"
#include "MainMenu.h"
#include "MyGameUserSettings.h"
#include "PauseMenu.h"
#include "PrototypeCharacter.h"
#include "Components/Button.h"
#include "Components/Slider.h"
#include "Components/TextBlock.h"
#include "GameFramework/GameUserSettings.h"
#include "Kismet/GameplayStatics.h"

class UMyGameUserSettings;

void USettingsMenu::NativeConstruct()
{
	Super::NativeConstruct();

	if (ResolutionLeftButton)
	{
		ResolutionLeftButton->OnClicked.AddDynamic(this, &USettingsMenu::PreviousResolution);
	}

	if (ResolutionRightButton)
	{
		ResolutionRightButton->OnClicked.AddDynamic(this, &USettingsMenu::NextResolution);
	}

	if (DisplayModeLeftButton)
	{
		DisplayModeLeftButton->OnClicked.AddDynamic(this, &USettingsMenu::PreviousDisplayMode);
	}

	if (DisplayModeRightButton)
	{
		DisplayModeRightButton->OnClicked.AddDynamic(this, &USettingsMenu::NextDisplayMode);
	}
	
	if (BrightnessSlider)
	{
		BrightnessSlider->OnValueChanged.AddDynamic(this, &USettingsMenu::OnBrightnessChanged);
	}
	
	if (SensitivitySlider)
	{
		SensitivitySlider->OnValueChanged.AddDynamic(this, &USettingsMenu::OnSensitivityChanged);
	}

	Resolutions =
	{
		FIntPoint(1280,720),
		FIntPoint(1920,1080),
		FIntPoint(2560,1440)
	};

	DisplayModes =
	{
		EWindowMode::Windowed,
		EWindowMode::WindowedFullscreen,
		EWindowMode::Fullscreen
	};

	LoadCurrentSettings();

	SetIsFocusable(true);
	SetKeyboardFocus();
}

void USettingsMenu::SetParentMainMenu(UUserWidget* InParentMenu)
{
	ParentMenu = InParentMenu;

	// Check what type of menu passed itself in, and update the enum accordingly
	if (ParentMenu->IsA(UPauseMenu::StaticClass()))
	{
		OpenedFrom = ESettingsCaller::PauseMenu;
	}
	else
	{
		OpenedFrom = ESettingsCaller::MainMenu;
	}
}


void USettingsMenu::CloseMenu()
{
	APlayerController* PC = GetOwningPlayer();
    
	if (ParentMenu)
	{
		ParentMenu->SetVisibility(ESlateVisibility::Visible);
        
		if (PC)
		{
			FInputModeUIOnly InputMode;
			InputMode.SetWidgetToFocus(ParentMenu->TakeWidget());
			PC->SetInputMode(InputMode);
		}
	}
	RemoveFromParent();
}

void USettingsMenu::LoadCurrentSettings()
{
	UGameUserSettings* Settings = GEngine->GetGameUserSettings();

	if (!Settings)
	{
		return;
	}

	FIntPoint CurrentRes = Settings->GetScreenResolution();

	for (int32 i = 0; i < Resolutions.Num(); i++)
	{
		if (Resolutions[i] == CurrentRes)
		{
			CurrentResolutionIndex = i;
			break;
		}
	}

	CurrentDisplayModeIndex = (int32)Settings->GetFullscreenMode();

	UpdateResolutionText();
	UpdateDisplayModeText();
	
	if (UMyGameUserSettings* CustomSettings = UMyGameUserSettings::GetMyGameUserSettings())
	{
		if (BrightnessSlider) BrightnessSlider->SetValue(CustomSettings->BrightnessSliderValue);
		if (SensitivitySlider) SensitivitySlider->SetValue(CustomSettings->SensitivitySliderValue);
	}
}

void USettingsMenu::NextResolution()
{
	CurrentResolutionIndex++;

	if (CurrentResolutionIndex >= Resolutions.Num())
	{
		CurrentResolutionIndex = 0;
	}

	UpdateResolutionText();

	UGameUserSettings* Settings = GEngine->GetGameUserSettings();

	if (Settings)
	{
		Settings->SetScreenResolution(Resolutions[CurrentResolutionIndex]);
		Settings->ApplySettings(false);
		Settings->SaveSettings();
	}
}
void USettingsMenu::PreviousResolution()
{
	CurrentResolutionIndex--;

	if (CurrentResolutionIndex < 0)
	{
		CurrentResolutionIndex = Resolutions.Num() - 1;
	}

	UpdateResolutionText();
	
	UGameUserSettings* Settings = GEngine->GetGameUserSettings();
	
	if (Settings)
	{
		Settings->SetScreenResolution(Resolutions[CurrentResolutionIndex]);
		Settings->ApplySettings(false);
		Settings->SaveSettings();
	}
}

void USettingsMenu::UpdateResolutionText()
{
	if (!ResolutionText)
		return;

	const FIntPoint& Res = Resolutions[CurrentResolutionIndex];

	ResolutionText->SetText(
		FText::FromString(
			FString::Printf(TEXT("%d x %d"), Res.X, Res.Y)
		)
	);
}

void USettingsMenu::NextDisplayMode()
{
	CurrentDisplayModeIndex++;

	if (CurrentDisplayModeIndex >= DisplayModes.Num())
	{
		CurrentDisplayModeIndex = 0;
	}

	UpdateDisplayModeText();

	UGameUserSettings* Settings = GEngine->GetGameUserSettings();

	if (Settings)
	{
		Settings->SetFullscreenMode(DisplayModes[CurrentDisplayModeIndex]);
		Settings->ApplySettings(false);
		Settings->SaveSettings();
	}
}
void USettingsMenu::PreviousDisplayMode()
{
	CurrentDisplayModeIndex--;

	if (CurrentDisplayModeIndex < 0)
	{
		CurrentDisplayModeIndex = DisplayModes.Num() - 1;
	}

	UpdateDisplayModeText();
	
	UGameUserSettings* Settings = GEngine->GetGameUserSettings();

	if (Settings)
	{
		Settings->SetFullscreenMode(DisplayModes[CurrentDisplayModeIndex]);
		Settings->ApplySettings(false);
		Settings->SaveSettings();
	}
}

void USettingsMenu::UpdateDisplayModeText()
{
	if (!DisplayModeText) return;

	switch (DisplayModes[CurrentDisplayModeIndex])
	{
	case EWindowMode::Fullscreen:
		DisplayModeText->SetText(FText::FromString("Fullscreen"));
		break;
	case EWindowMode::WindowedFullscreen:
		DisplayModeText->SetText(FText::FromString("Borderless"));
		break;
	case EWindowMode::Windowed:
		DisplayModeText->SetText(FText::FromString("Windowed"));
		break;
	}
}

void USettingsMenu::OnSensitivityChanged(float Value)
{
	// Apply runtime effect
	float NewSensitivity = FMath::Lerp(0.2f, 3.0f, Value);
	if (APrototypeCharacter* Player = Cast<APrototypeCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0)))
	{
		Player->MouseSensitivity = NewSensitivity;
	}

	// Save to file
	if (UMyGameUserSettings* CustomSettings = UMyGameUserSettings::GetMyGameUserSettings())
	{
		CustomSettings->SensitivitySliderValue = Value;
		CustomSettings->SaveSettings();
	}
}

void USettingsMenu::OnBrightnessChanged(float Value)
{
	// Apply runtime effect
	float Gamma = FMath::Lerp(0.5f, 2.0f, Value);
	for (TActorIterator<APostProcessVolume> It(GetWorld()); It; ++It)
	{
		It->Settings.bOverride_ColorGamma = true;
		It->Settings.ColorGamma = FVector4(Gamma, Gamma, Gamma, 1.0f);
	}

	// Save to file
	if (UMyGameUserSettings* CustomSettings = UMyGameUserSettings::GetMyGameUserSettings())
	{
		CustomSettings->BrightnessSliderValue = Value;
		CustomSettings->SaveSettings();
	}
}

FReply USettingsMenu::NativeOnKeyDown(
	const FGeometry& InGeometry,
	const FKeyEvent& InKeyEvent)
{
	if (InKeyEvent.GetKey() == EKeys::Escape)
	{
		CloseMenu();
		return FReply::Handled();
	}

	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

