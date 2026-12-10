// Fill out your copyright notice in the Description page of Project Settings.

#include "MainMenuGameMode.h"
#include "MainMenu.h"
#include "Blueprint/UserWidget.h"

void AMainMenuGameMode::BeginPlay()
{
	Super::BeginPlay();

	if (!MainMenuClass)
		return;

	UMainMenu* Menu = CreateWidget<UMainMenu>(GetWorld(),MainMenuClass);

	Menu->AddToViewport();

	APlayerController* PC = GetWorld()->GetFirstPlayerController();

	FInputModeUIOnly Mode;

	Mode.SetWidgetToFocus(Menu->TakeWidget());

	PC->SetInputMode(Mode);

	PC->bShowMouseCursor = true;
}