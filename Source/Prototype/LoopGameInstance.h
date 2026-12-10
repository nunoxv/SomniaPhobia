// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "LoopGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class PROTOTYPE_API ULoopGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:
	// Tracks what loop we are currently on
	UPROPERTY(BlueprintReadWrite, Category = "Loop State")
	int32 CurrentLoop = 1;

	// Stores the unique IDs of houses that are now inaccessible
	UPROPERTY(BlueprintReadWrite, Category = "Loop State")
	TSet<FName> DestroyedHouseIDs;

	UFUNCTION(BlueprintCallable, Category = "Loop State")
	void MarkHouseDestroyed(FName HouseID) 
	{
		DestroyedHouseIDs.Add(HouseID);
	}

	UFUNCTION(BlueprintPure, Category = "Loop State")
	bool IsHouseDestroyed(FName HouseID) 
	{
		return DestroyedHouseIDs.Contains(HouseID);
	} 
};
