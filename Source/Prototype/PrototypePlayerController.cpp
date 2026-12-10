// Copyright Epic Games, Inc. All Rights Reserved.

#include "PrototypePlayerController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "PauseMenu.h"
#include "PrototypeCameraManager.h"
#include "Blueprint/UserWidget.h"
#include "Prototype.h"
#include "Widgets/Input/SVirtualJoystick.h"
#include "Kismet/GameplayStatics.h"

APrototypePlayerController::APrototypePlayerController()
{
	// set the player camera manager class
	PlayerCameraManagerClass = APrototypeCameraManager::StaticClass();
}

void APrototypePlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	FInputModeGameOnly InputMode;
	SetInputMode(InputMode);
	bShowMouseCursor = false;
	
	// only spawn touch controls on local player controllers
	if (SVirtualJoystick::ShouldDisplayTouchInterface() && IsLocalPlayerController())
	{
		// spawn the mobile controls widget
		MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);

		if (MobileControlsWidget)
		{
			// add the controls to the player screen
			MobileControlsWidget->AddToPlayerScreen(0);

		} else {
			
			UE_LOG(LogPrototype, Error, TEXT("Could not spawn mobile controls widget."));
		}

	}
}

void APrototypePlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// only add IMCs for local player controllers
	if (IsLocalPlayerController())
	{
		// Add Input Mapping Context
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}

			// only add these IMCs if we're not using mobile touch input
			if (!SVirtualJoystick::ShouldDisplayTouchInterface())
			{
				for (UInputMappingContext* CurrentContext : MobileExcludedMappingContexts)
				{
					Subsystem->AddMappingContext(CurrentContext, 0);
				}
			}
		}
	}
	
	if (UEnhancedInputComponent* EnhancedInput =
	Cast<UEnhancedInputComponent>(InputComponent))
	{
		EnhancedInput->BindAction(
			PauseAction,
			ETriggerEvent::Started,
			this,
			&APrototypePlayerController::TogglePause);
	}
}

void APrototypePlayerController::TogglePause(const FInputActionValue& Value)
{
	if (UGameplayStatics::IsGamePaused(GetWorld()))
	{
		UGameplayStatics::SetGamePaused(GetWorld(), false);

		if (PauseMenuWidget)
		{
			PauseMenuWidget->RemoveFromParent();
			PauseMenuWidget = nullptr;
		}

		bShowMouseCursor = false;

		FInputModeGameOnly InputMode;
		SetInputMode(InputMode);
	}
	else
	{
		UGameplayStatics::SetGamePaused(GetWorld(), true);

		PauseMenuWidget = CreateWidget<UPauseMenu>(
			this,
			PauseMenuClass);

		if (PauseMenuWidget)
		{
			PauseMenuWidget->AddToViewport(100);

			bShowMouseCursor = true;

			FInputModeUIOnly InputMode;
			InputMode.SetWidgetToFocus(PauseMenuWidget->TakeWidget());
			SetInputMode(InputMode);
		}
	}
}
