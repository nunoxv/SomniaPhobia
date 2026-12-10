// Fill out your copyright notice in the Description page of Project Settings.

#include "LevelSelection.h"

#include "MoviePlayer.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"

void ULevelSelection::NativeConstruct()
{
	Super::NativeConstruct();

	if (PlayButton)
	{
		PlayButton->OnClicked.AddDynamic(this, &ULevelSelection::OnPlayClicked);
	}
	
	SetIsFocusable(true);
	SetKeyboardFocus();
}

void ULevelSelection::CloseMenu()
{
	if (ParentMenu)
	{
		ParentMenu->SetVisibility(ESlateVisibility::Visible);
		ParentMenu->SetIsFocusable(true);
		ParentMenu->SetKeyboardFocus();
	}

	RemoveFromParent();
}

void ULevelSelection::OnPlayClicked()
{
	if (IsMoviePlayerEnabled() && LoadingScreenWidgetClass != nullptr)
	{
		UUserWidget* LoadingWidget = CreateWidget<UUserWidget>(GetWorld(), LoadingScreenWidgetClass);
		if (LoadingWidget)
		{
			// 3. Configure the loading screen attributes
			FLoadingScreenAttributes LoadingScreen;
			LoadingScreen.bAutoCompleteWhenLoadingCompletes = true; // Auto closes when map finishes loading
			LoadingScreen.bWaitForManualStop = false;
			LoadingScreen.bAllowEngineTick = false;
            
			LoadingScreen.WidgetLoadingScreen = LoadingWidget->TakeWidget();

			GetMoviePlayer()->SetupLoadingScreen(LoadingScreen);
		}
	}
	UGameplayStatics::OpenLevel(this, TEXT("Lvl_Level1"));
}

FReply ULevelSelection::NativeOnKeyDown(const FGeometry& InGeometry,const FKeyEvent& InKeyEvent)

{
	if (InKeyEvent.GetKey() == EKeys::Escape)
	{
		CloseMenu();
		return FReply::Handled();
	}

	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}