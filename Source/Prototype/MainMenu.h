// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MainMenu.generated.h"

/**
 * 
 */
UCLASS()
class PROTOTYPE_API UMainMenu : public UUserWidget
{
	GENERATED_BODY()
	
protected:

	virtual void NativeConstruct() override;
	
	UPROPERTY(meta=(BindWidget))
	class UButton* PlayButton;

	UPROPERTY(meta=(BindWidget))
	class UButton* SettingsButton;
	
	UPROPERTY(meta=(BindWidget))
	class UButton* CreditsButton;

	UPROPERTY(meta=(BindWidget))
	class UButton* QuitButton;

	UFUNCTION()
	void OnPlayClicked();

	UFUNCTION()
	void OnSettingsClicked();

	UFUNCTION()
	void OnQuitClicked();
	
	UFUNCTION()
	void OnCreditsClicked();

public:

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<class USettingsMenu> SettingsWidgetClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Menu")
	TSubclassOf<class ULevelSelection> LevelSelectionWidgetClass;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Menu")
	TSubclassOf<class UCredits> CreditsWidgetClass;
};
