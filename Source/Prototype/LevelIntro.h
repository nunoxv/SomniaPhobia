// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "LevelIntro.generated.h"

class UTextBlock;
/**
 * 
 */
UCLASS()
class PROTOTYPE_API ULevelIntro : public UUserWidget
{
	GENERATED_BODY()
	
public:
	virtual void NativeConstruct() override;

	UFUNCTION(BlueprintCallable)
	void SetIntroText(const FString& NewText);
	
protected:

	UPROPERTY(meta=(BindWidget))
	UTextBlock* IntroText;
};
