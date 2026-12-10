// Fill out your copyright notice in the Description page of Project Settings.

#include "MainMenu.h"

#include "Credits.h"
#include "LevelSelection.h"
#include "SettingsMenu.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"

void UMainMenu::NativeConstruct()
{
	Super::NativeConstruct();

	if (PlayButton)
	{
		PlayButton->OnClicked.AddDynamic(this, &UMainMenu::OnPlayClicked);
	}

	if (SettingsButton)
	{
		SettingsButton->OnClicked.AddDynamic(this, &UMainMenu::OnSettingsClicked);
	}
	
	if (CreditsButton)
	{
		CreditsButton->OnClicked.AddDynamic(this, &UMainMenu::OnCreditsClicked);
	}

	if (QuitButton)
	{
		QuitButton->OnClicked.AddDynamic(this, &UMainMenu::OnQuitClicked);
	}

	SetIsFocusable(true);
	SetKeyboardFocus();
}

void UMainMenu::OnPlayClicked()
{
	if (!LevelSelectionWidgetClass)
	{
		return;
	}

	ULevelSelection* Menu = CreateWidget<ULevelSelection>(
		GetOwningPlayer(),
		LevelSelectionWidgetClass);

	if (!Menu)
	{
		return;
	}

	Menu->SetParentMainMenu(this);

	SetVisibility(ESlateVisibility::Hidden);

	Menu->AddToViewport(100);
	Menu->SetIsFocusable(true);
	Menu->SetKeyboardFocus();
}

void UMainMenu::OnSettingsClicked()
{
	if (!SettingsWidgetClass)
	{
		return;
	}

	USettingsMenu* Menu = CreateWidget<USettingsMenu>(GetOwningPlayer(),SettingsWidgetClass);

	if (!Menu)
	{
		return;
	}

	Menu->SetParentMainMenu(this);

	SetVisibility(ESlateVisibility::Hidden);

	Menu->AddToViewport(100);
	Menu->SetIsFocusable(true);
	Menu->SetKeyboardFocus();
}

void UMainMenu::OnCreditsClicked()
{
	if (!CreditsWidgetClass)
	{
		return;
	}

	UCredits* Menu = CreateWidget<UCredits>(GetOwningPlayer(), CreditsWidgetClass);

	if (!Menu)
	{
		return;
	}

	Menu->SetParentMenu(this);

	SetVisibility(ESlateVisibility::Hidden);

	Menu->AddToViewport(100);
	Menu->SetIsFocusable(true);
	Menu->SetKeyboardFocus();
}

void UMainMenu::OnQuitClicked()
{
	UKismetSystemLibrary::QuitGame(
		this,
		GetOwningPlayer(),
		EQuitPreference::Quit,
		false);
}