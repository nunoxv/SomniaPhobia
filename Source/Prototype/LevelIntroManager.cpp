// Fill out your copyright notice in the Description page of Project Settings.

#include "LevelIntroManager.h"

#include "LevelIntro.h"
#include "PrototypeCharacter.h"
#include "Blueprint/UserWidget.h"

ALevelIntroManager::ALevelIntroManager()
{
    PrimaryActorTick.bCanEverTick = false;
}

void ALevelIntroManager::BeginPlay()
{
    Super::BeginPlay();

    // 1. Level check FIRST before touching UI or controls
    FString CurrentLevel = GetWorld()->GetMapName();
    CurrentLevel.RemoveFromStart(GetWorld()->StreamingLevelsPrefix);

    if (CurrentLevel != TEXT("Lvl_Level1"))
    {
       Destroy();
       return;
    }

    IntroLines =
    {
       TEXT("I don't know where I am."),
       TEXT("The last thing I remember is darkness... then nothing."),
       TEXT("This isn't a hospital."),
       TEXT("It's too quiet."),
       TEXT("I need to find a way out.")
    };

    CurrentLine = 0;

    APlayerController* PC = GetWorld()->GetFirstPlayerController();

    if (!PC)
       return;

    PC->SetIgnoreMoveInput(true);
    PC->SetIgnoreLookInput(true);

    //PC->PlayerCameraManager->SetManualCameraFade(1.f,FLinearColor::Black,true);

    // Create widget
    if (IntroWidgetClass)
    {
       IntroWidget = CreateWidget<ULevelIntro>(PC, IntroWidgetClass);

       if (IntroWidget)
       {
          IntroWidget->AddToViewport();
       }
    }

    ShowNextLine();
}

void ALevelIntroManager::ShowNextLine()
{
    if (!IntroWidget)
       return;

    if (CurrentLine >= IntroLines.Num())
    {
       FinishIntro();
       return;
    }

    IntroWidget->SetIntroText(IntroLines[CurrentLine]);

    CurrentLine++;

    GetWorld()->GetTimerManager().SetTimer(
       LineTimer,
       this,
       &ALevelIntroManager::ShowNextLine,
       3.f,
       false
    );
}

void ALevelIntroManager::FinishIntro()
{
    if (IntroWidget)
    {
       IntroWidget->RemoveFromParent();
    }

    APlayerController* PC = GetWorld()->GetFirstPlayerController();

    if (!PC)
       return;

    PC->SetIgnoreMoveInput(false);
    PC->SetIgnoreLookInput(false);

    //PC->PlayerCameraManager->SetManualCameraFade(0.f, FLinearColor::Black, false);

    APrototypeCharacter* PlayerChar = Cast<APrototypeCharacter>(PC->GetPawn());    
    if (PlayerChar)
    {
       PlayerChar->StartWakeUpSequence();
    }

    Destroy();
}