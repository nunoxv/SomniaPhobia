// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SettingsMenu.h" // Needed for ESettingsCaller
#include "Blueprint/UserWidget.h"
#include "LevelSelection.generated.h"

UCLASS()
class PROTOTYPE_API ULevelSelection : public UUserWidget
{
	GENERATED_BODY()
    
public:
    
	virtual void NativeConstruct() override;
    
	void SetParentMainMenu( UUserWidget* InParentMenu) { ParentMenu = InParentMenu; }

	UPROPERTY()
	 UUserWidget* ParentMenu;
    
	UPROPERTY(meta=(BindWidget))
	 UButton* PlayButton;
    
	UFUNCTION()
	void OnPlayClicked();

protected:
    
	UPROPERTY(EditDefaultsOnly, Category = "Loading Screen")
	TSubclassOf<UUserWidget> LoadingScreenWidgetClass;
	
	virtual FReply NativeOnKeyDown(
		const FGeometry& InGeometry,
		const FKeyEvent& InKeyEvent) override;

	UPROPERTY(BlueprintReadWrite)
	ESettingsCaller OpenedFrom = ESettingsCaller::MainMenu;
    
private:
    
	UFUNCTION()
	void CloseMenu();
};