// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LevelIntroManager.generated.h"

class ULevelIntro;

UCLASS()
class PROTOTYPE_API ALevelIntroManager : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ALevelIntroManager();

protected:

	virtual void BeginPlay() override;

	void ShowNextLine();

	void FinishIntro();

	UPROPERTY(EditAnywhere)
	TSubclassOf<ULevelIntro> IntroWidgetClass;

private:

	UPROPERTY()
	ULevelIntro* IntroWidget;

	TArray<FString> IntroLines;

	int32 CurrentLine;

	FTimerHandle LineTimer;
};