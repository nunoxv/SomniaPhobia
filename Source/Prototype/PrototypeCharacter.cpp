// Copyright Epic Games, Inc. All Rights Reserved.

#include "PrototypeCharacter.h"
#include "Camera/CameraComponent.h"	
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "EngineUtils.h"
#include "InteractableInterface.h"
#include "LevelSequencePlayer.h"
#include "MyGameUserSettings.h"
#include "PauseMenu.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Prototype.h"
#include "WakeUpWidget.h"
#include "Components/AudioComponent.h"

class ALevelSequenceActor;
class UMyGameUserSettings;

APrototypeCharacter::APrototypeCharacter()
{
	StaminaComponent = CreateDefaultSubobject<UStaminaComponent>(TEXT("StaminaComponent"));

	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);
	
	HeavyBreathingAudio = CreateDefaultSubobject<UAudioComponent>(TEXT("HeavyBreathingAudio"));
	HeavyBreathingAudio->SetupAttachment(RootComponent);
	HeavyBreathingAudio->bAutoActivate = false;
	
	// Create the first person mesh that will be viewed only by this character's owner
	FirstPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("First Person Mesh"));

	FirstPersonMesh->SetupAttachment(GetMesh());
	FirstPersonMesh->SetOnlyOwnerSee(true);
	FirstPersonMesh->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
	FirstPersonMesh->SetCollisionProfileName(FName("NoCollision"));

	// Create the Camera Component	
	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("First Person Camera"));
	FirstPersonCameraComponent->SetupAttachment(FirstPersonMesh, FName("head"));
	FirstPersonCameraComponent->SetRelativeLocationAndRotation(FVector(-2.8f, 5.89f, 0.0f), FRotator(0.0f, 90.0f, -90.0f));
	FirstPersonCameraComponent->bUsePawnControlRotation = true;
	FirstPersonCameraComponent->bEnableFirstPersonFieldOfView = true;
	FirstPersonCameraComponent->bEnableFirstPersonScale = true;
	FirstPersonCameraComponent->FirstPersonFieldOfView = 70.0f;
	FirstPersonCameraComponent->FirstPersonScale = 0.6f;
	FirstPersonCameraComponent->PostProcessSettings.bOverride_ColorSaturation = true;
	FirstPersonCameraComponent->PostProcessSettings.ColorSaturation = FVector4(1.f, 1.f, 1.f, 1.f);
	
	// configure the character comps
	GetMesh()->SetOwnerNoSee(true);
	GetMesh()->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::WorldSpaceRepresentation;

	GetCapsuleComponent()->SetCapsuleSize(34.0f, 96.0f);

	// Realistic Jump Configuration

	// Gravity and Jump Force
	GetCharacterMovement()->GravityScale = 1.8f; 
	GetCharacterMovement()->JumpZVelocity = 650.0f; 

	// Air Control
	GetCharacterMovement()->AirControl = 0.0f;

	// Momentum
	GetCharacterMovement()->BrakingDecelerationFalling = 0.0f;

	// Falling Friction
	GetCharacterMovement()->FallingLateralFriction = 0.0f;
}

void APrototypeCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	if (UMyGameUserSettings* CustomSettings = UMyGameUserSettings::GetMyGameUserSettings())
	{
		MouseSensitivity = FMath::Lerp(0.2f, 3.0f, CustomSettings->SensitivitySliderValue);

		float Gamma = FMath::Lerp(0.5f, 2.0f, CustomSettings->BrightnessSliderValue);
		for (TActorIterator<APostProcessVolume> It(GetWorld()); It; ++It)
		{
			It->Settings.bOverride_ColorGamma = true;
			It->Settings.ColorGamma = FVector4(Gamma, Gamma, Gamma, 1.0f);
		}
	}

	StaminaComponent->OnExhausted.AddDynamic(this, &APrototypeCharacter::StopSprinting);
	StaminaComponent->OnExhausted.AddDynamic(this, &APrototypeCharacter::PlayHeavyBreathing);
	StaminaComponent->OnRecovered.AddDynamic(this, &APrototypeCharacter::StopHeavyBreathing);
	StaminaComponent->OnExhausted.AddDynamic(this, &APrototypeCharacter::EnableExhaustionEffect);
	StaminaComponent->OnRecovered.AddDynamic(this, &APrototypeCharacter::DisableExhaustionEffect);
}

void APrototypeCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// Target is 0 (gray) if exhausted, 1 (full color) if not
	float TargetSaturation = bIsExhausted ? 0.0f : 1.0f;

	// Only update if we haven't reached our target yet
	if (!FMath::IsNearlyEqual(CurrentSaturation, TargetSaturation, 0.01f))
	{
		// Smoothly interpolate from the current value to the target value
		CurrentSaturation = FMath::FInterpTo(CurrentSaturation, TargetSaturation, DeltaTime, ExhaustionFadeSpeed);

		FirstPersonCameraComponent->PostProcessSettings.ColorSaturation = 
			FVector4(CurrentSaturation, CurrentSaturation, CurrentSaturation, 1.0f);
	}

	if (bIsSprinting)
		StaminaComponent->DrainStamina(DeltaTime);
	else
		StaminaComponent->RecoverStamina(DeltaTime);
}


void APrototypeCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{	
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &APrototypeCharacter::DoJumpStart);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &APrototypeCharacter::DoJumpEnd);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APrototypeCharacter::MoveInput);

		// Looking/Aiming
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &APrototypeCharacter::LookInput);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &APrototypeCharacter::LookInput);

		//Sprint 
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Started, this, &APrototypeCharacter::StartSprinting);
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed, this, &APrototypeCharacter::StopSprinting);

		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Completed, this, &APrototypeCharacter::Interact);

	}
	else
	{
		UE_LOG(LogPrototype, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

void APrototypeCharacter::StartSprinting()
{
	if (StaminaComponent->bExhausted) return;
	bIsSprinting = true;
	GetCharacterMovement()->MaxWalkSpeed = SprintSpeed; // sprinting speed
}

void APrototypeCharacter::StopSprinting()
{
	bIsSprinting = false;
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed; // walking speed
}

void APrototypeCharacter::MoveInput(const FInputActionValue& Value)
{
	// get the Vector2D move axis
	FVector2D MovementVector = Value.Get<FVector2D>();

	// pass the axis values to the move input
	DoMove(MovementVector.X, MovementVector.Y);

}

void APrototypeCharacter::LookInput(const FInputActionValue& Value)
{
	// get the Vector2D look axis
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// pass the axis values to the aim input
	DoAim(LookAxisVector.X, LookAxisVector.Y);

}

void APrototypeCharacter::DoAim(float Yaw, float Pitch)
{
	if (GetController())
	{
		AddControllerYawInput(Yaw * MouseSensitivity);
		AddControllerPitchInput(Pitch * MouseSensitivity);
	}
}

void APrototypeCharacter::DoMove(float Right, float Forward)
{
	if (GetController())
	{
		// pass the move inputs
		AddMovementInput(GetActorRightVector(), Right);
		AddMovementInput(GetActorForwardVector(), Forward);
	}
}

void APrototypeCharacter::DoJumpStart()
{
	// pass Jump to the character
	Jump();
}

void APrototypeCharacter::DoJumpEnd()
{
	// pass StopJumping to the character
	StopJumping();
}

void APrototypeCharacter::Interact()
{
	FHitResult HitResult;
	FVector Start = GetPawnViewLocation();
	FVector End = Start + GetViewRotation().Vector() * 5000.f;

	TArray<AActor*> ActorsToIgnore = { this };
	ETraceTypeQuery TraceChannel =
		UEngineTypes::ConvertToTraceType(ECollisionChannel::ECC_Visibility);

	bool bHit = UKismetSystemLibrary::LineTraceSingle(
		GetWorld(), Start, End, TraceChannel,
		false, ActorsToIgnore, EDrawDebugTrace::None,
		HitResult, true
	);

	if (bHit)
	{
		AActor* HitActor = HitResult.GetActor();
		if (HitActor && HitActor->Implements<UInteractableInterface>())
		{
			IInteractableInterface::Execute_OnToggled(HitActor);
		}
	}
}

void APrototypeCharacter::PlayHeavyBreathing()
{
	if (HeavyBreathingSound && HeavyBreathingAudio)
	{
		HeavyBreathingAudio->SetSound(HeavyBreathingSound);
		HeavyBreathingAudio->Play();
	}
}

void APrototypeCharacter::StopHeavyBreathing()
{
	if (HeavyBreathingAudio)
	{
		HeavyBreathingAudio->Stop();
	}
}

void APrototypeCharacter::TogglePause()
{
	APlayerController* PC = Cast<APlayerController>(GetController());

	if (!PC)
		return;

	if (UGameplayStatics::IsGamePaused(GetWorld()))
	{
		UGameplayStatics::SetGamePaused(GetWorld(), false);

		if (PauseMenu)
		{
			PauseMenu->RemoveFromParent();
			PauseMenu = nullptr;
		}

		PC->bShowMouseCursor = false;

		FInputModeGameOnly InputMode;
		PC->SetInputMode(InputMode);
	}
	else
	{
		UGameplayStatics::SetGamePaused(GetWorld(), true);

		PauseMenu =
			CreateWidget<UPauseMenu>(
				PC,
				PauseMenuClass);

		PauseMenu->AddToViewport();

		PC->bShowMouseCursor = true;

		FInputModeUIOnly InputMode;
		InputMode.SetWidgetToFocus(PauseMenu->TakeWidget());

		PC->SetInputMode(InputMode);
	}
}

void APrototypeCharacter::EnableExhaustionEffect()
{
	bIsExhausted = true;
    
	FirstPersonCameraComponent->PostProcessBlendWeight = 1.0f;
	FirstPersonCameraComponent->PostProcessSettings.bOverride_ColorSaturation = true;
}

void APrototypeCharacter::DisableExhaustionEffect()
{
	bIsExhausted = false;
}

void APrototypeCharacter::EndWakeUpSequence()
{
	// 1. Remove the blink widget from viewport so it doesn't block clicks
	if (ActiveBlinkWidget)
	{
		ActiveBlinkWidget->RemoveFromParent();
		ActiveBlinkWidget = nullptr;
	}

	// 2. Safely get the Player Controller (with fallback)
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC)
	{
		PC = GetWorld()->GetFirstPlayerController();
	}

	if (PC)
	{
		// 3. Re-enable character input & clear any leftover ignore flags
		EnableInput(PC);
		PC->ResetIgnoreInputFlags();

		// 4. Force Input Mode back to pure gameplay
		FInputModeGameOnly InputMode;
		PC->SetInputMode(InputMode);
		PC->bShowMouseCursor = false;

		// 5. Force camera view target back to this character
		PC->SetViewTarget(this);
	}
}

void APrototypeCharacter::StartWakeUpSequence()
{
	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC)
	{
		PC = GetWorld()->GetFirstPlayerController();
	}

	if (BlinkWidgetClass)
	{
		ActiveBlinkWidget = CreateWidget<UWakeUpWidget>(GetWorld(), BlinkWidgetClass);       
		if (ActiveBlinkWidget)
		{
			ActiveBlinkWidget->AddToViewport();
			ActiveBlinkWidget->PlayBlink(); 
		}
	}

	if (WakeUpSequence)
	{
		ALevelSequenceActor* OutActor = nullptr;
		ActiveSequencePlayer = ULevelSequencePlayer::CreateLevelSequencePlayer(
		   GetWorld(), WakeUpSequence, FMovieSceneSequencePlaybackSettings(), OutActor);
        
		if (ActiveSequencePlayer)
		{
			ActiveSequencePlayer->Play();
		}
	}

	if (PC)
	{
		DisableInput(PC);
		GetWorldTimerManager().SetTimer(WakeUpTimerHandle, this, &APrototypeCharacter::EndWakeUpSequence, 4.0f, false);
	}
}

void APrototypeCharacter::PlayFootstepSound()
{
    if (GetCharacterMovement()->IsFalling())
    {
       return;
    }

    FVector Start = GetActorLocation();
    
    // Increased the trace distance from 20 to 50 just in case your capsule hovers slightly above the ground
    float HalfHeight = GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
    FVector End = Start - FVector(0.f, 0.f, HalfHeight + 50.f);

    FHitResult HitResult;
    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(this);
    QueryParams.bReturnPhysicalMaterial = true; 
	
    bool bHit = GetWorld()->LineTraceSingleByChannel(
       HitResult, 
       Start, 
       End, 
       ECC_Visibility, 
       QueryParams
    );

    if (bHit)
    {
       EPhysicalSurface SurfaceType = UPhysicalMaterial::DetermineSurfaceType(HitResult.PhysMaterial.Get());
       
       USoundBase* SoundToPlay = DefaultFootstepSound;

       if (FootstepSounds.Contains(SurfaceType))
       {
          SoundToPlay = FootstepSounds[SurfaceType];
       }

       if (SoundToPlay)
       {
          UGameplayStatics::PlaySoundAtLocation(this, SoundToPlay, HitResult.Location);
       }
    }
}