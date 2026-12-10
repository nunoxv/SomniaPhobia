// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Credits.generated.h"

/**
 * 
 */
UCLASS()
class PROTOTYPE_API UCredits : public UUserWidget
{
	GENERATED_BODY()
	
public:
	// Call this from the Main Menu when creating the Credits widget
	UFUNCTION(BlueprintCallable, Category = "Menu Setup")
	void SetParentMenu(UUserWidget* InParentMenu);
	
	

protected:
	virtual void NativeConstruct() override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

private:
	UFUNCTION()
	void CloseMenu();

	// Stores a reference to the Main Menu so we can turn it back on
	UPROPERTY()
	UUserWidget* ParentMenu;
	
};
