// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PauseMenu.generated.h"

/**
 * 
 */
UCLASS()
class PROTOTYPE_API UPauseMenu : public UUserWidget
{
	GENERATED_BODY()
	
	
public:
	UPROPERTY(EditAnywhere, Category="UI")
	TSubclassOf<class USettingsMenu> SettingsWidgetClass;
	
protected:

	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	class UButton* ResumeButton;

	UPROPERTY(meta = (BindWidget))
	class UButton* SettingsButton;

	UPROPERTY(meta = (BindWidget))
	class UButton* MainMenuButton;



	UFUNCTION()
	void ResumeGame();

	UFUNCTION()
	void OpenSettings();

	UFUNCTION()
	void ReturnToMainMenu();
	
};
