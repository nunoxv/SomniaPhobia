// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "StaminaComponent.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "PrototypeCharacter.generated.h"

class ULevelSequence;
class UInputComponent;
class ULevelSequencePlayer;
class USkeletalMeshComponent;
class UCameraComponent;
class UInputAction;
struct FInputActionValue;

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);

/**
 *  A basic first person character
 */
UCLASS(abstract)
class APrototypeCharacter : public ACharacter
{
	GENERATED_BODY()

	/** Pawn mesh: first person view (arms; seen only by self) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	USkeletalMeshComponent* FirstPersonMesh;

	/** First person camera */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FirstPersonCameraComponent;

protected:
	
	// A fallback sound if the surface isn't found in the map
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Footsteps Sound")
	USoundBase* DefaultFootstepSound;

	// Footstep Sounds
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Footsteps Sound")
	TMap<TEnumAsByte<EPhysicalSurface>, USoundBase*> FootstepSounds;
	
	// Stamina Sfx
	UPROPERTY(EditAnywhere, Category = "Audio")
	USoundBase* HeavyBreathingSound;

	UPROPERTY()
	UAudioComponent* HeavyBreathingAudio;
	
	/** Interact Input Action */
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* InteractAction;

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	class UInputAction* LookAction;

	/** Mouse Look Input Action */
	UPROPERTY(EditAnywhere, Category ="Input")
	class UInputAction* MouseLookAction;


	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stamina",
		meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UStaminaComponent> StaminaComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	class UInputAction* SprintAction;	
	
	// The character maximum speed while sprinting
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float SprintSpeed = 504.0f;

	// The character maximum speed while walking
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float WalkSpeed = 280.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Stamina")
	bool bIsSprinting = false;

	UFUNCTION(BlueprintCallable, Category = "Stamina")
	void StartSprinting();
	
	UFUNCTION(BlueprintCallable, Category = "Stamina")
	void StopSprinting();
	
	void Interact();

	
public:
	APrototypeCharacter();
	
	void StartWakeUpSequence();
	
	UFUNCTION(BlueprintCallable, Category = "Audio|Footsteps")
	void PlayFootstepSound();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	float MouseSensitivity = 1.0f;
	
	UPROPERTY(EditAnywhere, Category="UI")
	TSubclassOf<class UPauseMenu> PauseMenuClass;

	UPROPERTY()
	UPauseMenu* PauseMenu;

protected:
	
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Cinematics")
	TSubclassOf<class UWakeUpWidget> BlinkWidgetClass;

	UPROPERTY(EditDefaultsOnly, Category = "Cinematics")
	ULevelSequence* WakeUpSequence;
	
	// Keeps the widget in memory so EndWakeUpSequence can safely remove it from screen
	UPROPERTY()
	UWakeUpWidget* ActiveBlinkWidget;

	// Prevents Unreal Garbage Collection from destroying the sequence player while running
	UPROPERTY()
	ULevelSequencePlayer* ActiveSequencePlayer;

	// The function that runs when the timer finishes
	void EndWakeUpSequence();

	FTimerHandle WakeUpTimerHandle;
	
	// The speed at which the color fades in and out
	UPROPERTY(EditDefaultsOnly, Category = "Exhaustion")
	float ExhaustionFadeSpeed = 2.0f;

	/** Called from Input Actions for movement input */
	void MoveInput(const FInputActionValue& Value);

	/** Called from Input Actions for looking input */
	void LookInput(const FInputActionValue& Value);

	/** Handles aim inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoAim(float Yaw, float Pitch);

	/** Handles move inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float Right, float Forward);

	/** Handles jump start inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpStart();

	/** Handles jump end inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpEnd();
	
	/** Set up input action bindings */
	virtual void SetupPlayerInputComponent(UInputComponent* InputComponent) override;

public:

	/** Returns the first person mesh **/
	USkeletalMeshComponent* GetFirstPersonMesh() const { return FirstPersonMesh; }

	/** Returns first person camera component **/
	UCameraComponent* GetFirstPersonCameraComponent() const { return FirstPersonCameraComponent; }

	virtual void Tick(float DeltaTime) override;

	
private:
	
	UFUNCTION()
	void PlayHeavyBreathing();

	UFUNCTION()
	void StopHeavyBreathing();
	void TogglePause();
	
	UFUNCTION()
	void EnableExhaustionEffect();
	UFUNCTION()
	void DisableExhaustionEffect();
	
	bool bIsExhausted = false;
	float CurrentSaturation = 1.0f;
};

