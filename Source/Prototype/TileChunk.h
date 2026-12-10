// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TileChunk.generated.h"

UCLASS()
class PROTOTYPE_API ATileChunk : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATileChunk();
	
	 UPROPERTY(VisibleAnywhere)
        UStaticMeshComponent* ChunkMesh;
    
        // Call immediately after spawning to launch the shard
        void Launch(FVector Impulse, UStaticMesh* Mesh, UMaterialInterface* Mat);
	

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
private:
    UPROPERTY(EditAnywhere, Category="Chunk")
    float LifeTime = 2.5f;

    FTimerHandle LifeTimerHandle;

    UFUNCTION()
    void FadeAndDestroy();

    float FadeElapsed   = 0.f;
    bool  bFading       = false;
	
	UPROPERTY(EditAnywhere, Category="Chunk")
	float FadeTime = 0.4f;

};
