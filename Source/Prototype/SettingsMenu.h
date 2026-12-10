// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SettingsMenu.generated.h"

UENUM(BlueprintType)
enum class ESettingsCaller : uint8
{
    MainMenu,
    PauseMenu
};

UCLASS()
class PROTOTYPE_API USettingsMenu : public UUserWidget
{
    GENERATED_BODY()
    
public:
    
    // ONE function to set the parent menu
    void SetParentMainMenu(class UUserWidget* InParentMenu);

    // ONE variable to hold the reference
    UPROPERTY()
    class UUserWidget* ParentMenu;
    
protected:

    virtual void NativeConstruct() override;
    
    virtual FReply NativeOnKeyDown(
        const FGeometry& InGeometry,
        const FKeyEvent& InKeyEvent) override;

    UPROPERTY(BlueprintReadWrite)
    ESettingsCaller OpenedFrom = ESettingsCaller::MainMenu;
    
    UFUNCTION()
    void OnBrightnessChanged(float Value);

    UFUNCTION()
    void OnSensitivityChanged(float Value);
    
    // Display Mode
    UPROPERTY(meta = (BindWidget))
    class UButton* DisplayModeLeftButton;

    UPROPERTY(meta = (BindWidget))
    class UButton* DisplayModeRightButton;

    UPROPERTY(meta = (BindWidget))
    class UTextBlock* DisplayModeText;

    // Resolution
    UPROPERTY(meta = (BindWidget))
    class UButton* ResolutionLeftButton;

    UPROPERTY(meta = (BindWidget))
    class UButton* ResolutionRightButton;

    UPROPERTY(meta = (BindWidget))
    class UTextBlock* ResolutionText;

    // Sliders
    UPROPERTY(meta = (BindWidget))
    class USlider* BrightnessSlider;

    UPROPERTY(meta = (BindWidget))
    class USlider* SensitivitySlider;

    UPROPERTY(meta = (BindWidget))
    class USlider* MasterVolumeSlider;

    UPROPERTY(meta = (BindWidget))
    class USlider* MusicVolumeSlider;

    UPROPERTY(meta = (BindWidget))
    class USlider* SFXVolumeSlider;

private:

    // Resolution Data
    TArray<FIntPoint> Resolutions;
    int32 CurrentResolutionIndex = 0;

    // Display Modes
    TArray<EWindowMode::Type> DisplayModes;
    int32 CurrentDisplayModeIndex = 0;

    // Button Events
    UFUNCTION()
    void PreviousResolution();

    UFUNCTION()
    void NextResolution();

    UFUNCTION()
    void PreviousDisplayMode();

    UFUNCTION()
    void NextDisplayMode();
    
    UFUNCTION()
    void CloseMenu();

    void LoadCurrentSettings();
    void UpdateResolutionText();
    void UpdateDisplayModeText();
};