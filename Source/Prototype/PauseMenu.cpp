// Fill out your copyright notice in the Description page of Project Settings.

#include "PauseMenu.h"

#include "SettingsMenu.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"

void UPauseMenu::NativeConstruct()
{
	Super::NativeConstruct();

	if (ResumeButton)
	{
		ResumeButton->OnClicked.AddDynamic(this, &UPauseMenu::ResumeGame);
	}

	if (SettingsButton)
	{
		SettingsButton->OnClicked.AddDynamic(this, &UPauseMenu::OpenSettings);
	}

	if (MainMenuButton)
	{
		MainMenuButton->OnClicked.AddDynamic(this, &UPauseMenu::ReturnToMainMenu);
	}
}

void UPauseMenu::ResumeGame()
{
	APlayerController* PC = GetOwningPlayer();

	UGameplayStatics::SetGamePaused(GetWorld(), false);

	RemoveFromParent();

	PC->bShowMouseCursor = false;

	FInputModeGameOnly InputMode;

	PC->SetInputMode(InputMode);
}

void UPauseMenu::OpenSettings()
{
	// 1. Safety Check: Ensure the class is actually assigned in Blueprint
	if (!SettingsWidgetClass)
	{
		UE_LOG(LogTemp, Error, TEXT("OpenSettings Failed: SettingsWidgetClass is NULL! Assign it in your PauseMenu Blueprint."));
		return;
	}

	APlayerController* PC = GetOwningPlayer();
	if (!PC) return;

	USettingsMenu* Menu = CreateWidget<USettingsMenu>(PC, SettingsWidgetClass);
	if (!Menu)
	{
		UE_LOG(LogTemp, Error, TEXT("OpenSettings Failed: Could not create USettingsMenu widget."));
		return;
	}

	Menu->SetParentMainMenu(this);

	SetVisibility(ESlateVisibility::Hidden);
	Menu->AddToViewport(100);

	FInputModeUIOnly InputMode;
	InputMode.SetWidgetToFocus(Menu->TakeWidget());
	PC->SetInputMode(InputMode);
}

void UPauseMenu::ReturnToMainMenu()
{
	UGameplayStatics::SetGamePaused(GetWorld(), false);
	UGameplayStatics::OpenLevel(this,TEXT("Lvl_MainMenu"));
}