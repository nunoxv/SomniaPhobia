// Fill out your copyright notice in the Description page of Project Settings.a


#include "Credits.h"

void UCredits::NativeConstruct()
{
	Super::NativeConstruct();

	// Ensure the widget can receive keyboard input to detect the Escape key
	SetIsFocusable(true);
	SetKeyboardFocus();
}

void UCredits::SetParentMenu(UUserWidget* InParentMenu)
{
	ParentMenu = InParentMenu;
}

void UCredits::CloseMenu()
{
	if (ParentMenu)
	{
		// Make the Main Menu visible and interactive again
		ParentMenu->SetVisibility(ESlateVisibility::Visible);
		ParentMenu->SetIsFocusable(true);
		ParentMenu->SetKeyboardFocus();
	}

	// Destroy the credits widget
	RemoveFromParent();
}

FReply UCredits::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	// Check if the user pressed Escape
	if (InKeyEvent.GetKey() == EKeys::Escape)
	{
		CloseMenu();
		return FReply::Handled();
	}

	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}