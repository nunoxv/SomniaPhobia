// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "HazardTrigger.h"
#include "LightningStrike.h"
#include "GameFramework/GameModeBase.h"
#include "PrototypeGameMode.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLoopChanged, int32, NewLoopCount);

/**
 *  Simple GameMode for a first person game
 */
UCLASS(abstract)
class APrototypeGameMode : public AGameModeBase
{
	GENERATED_BODY()


protected:
    UPROPERTY(EditDefaultsOnly, Category = "Loop")
    float RespawnDelay = 1.0f;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
    TSubclassOf<UUserWidget> LoopWidgetClass;
    
    virtual void BeginPlay() override;

    
public:
	APrototypeGameMode();

    UFUNCTION(BlueprintCallable, Category = "Loop")
    void PlayerFell(AController* DeadPlayer);

    UPROPERTY(BlueprintAssignable, Category = "Loop")
    FOnLoopChanged OnLoopChanged;
    
    //Ligtning Settings
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lightning")
    TSubclassOf<ALightningStrike> LightningClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Lightning")
    float LightningInterval = 15.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Loop")
    int32 LoopCount = 0;
   
private:
    FTimerHandle LightningTimerHandle;
    bool bIsRespawning = false;
    
    UFUNCTION()
    void DoRespawn(AController* Controller);
    void SpawnLightning();
};



