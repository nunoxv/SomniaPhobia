// Fill out your copyright notice in the Description page of Project Settings.

#include "LevelIntro.h"
#include "Components/TextBlock.h"

void ULevelIntro::NativeConstruct()
{
	Super::NativeConstruct();
}

void ULevelIntro::SetIntroText(const FString& NewText)
{
	if (IntroText)
	{
		IntroText->SetText(FText::FromString(NewText));
	}
}