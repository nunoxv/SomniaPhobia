#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FallingTile.generated.h"

UENUM(BlueprintType)
enum class ETileType : uint8
{
    Stable,
    Shaky,
    Instant
};

UCLASS()
class PROTOTYPE_API AFallingTile : public AActor
{
    GENERATED_BODY()

public:
    AFallingTile();

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;
    virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

    /** Safety check to prevent the House from resetting us before we cache our layout */
    bool bHasCachedLayout;

    /** Keeps track of spawned chunks so we can wipe them on reset */
    UPROPERTY()
    TArray<AActor*> SpawnedChunks;

public:
    UPROPERTY(VisibleAnywhere) 
    UStaticMeshComponent* TileMesh;
    
    UPROPERTY(VisibleAnywhere)
    class UBoxComponent*  OverlapBox;

    // Tile config
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Tile")
    ETileType TileType = ETileType::Shaky;

    // Shake 
    UPROPERTY(EditAnywhere, Category="Shake")
    float ShakeAmplitude  = 5.f;

    UPROPERTY(EditAnywhere, Category="Shake")
    float ShakeFrequency  = 16.f;

    UPROPERTY(EditAnywhere, Category="Shake")
    float FallDelay = 1.2f; 

    //  Fall
    UPROPERTY(EditAnywhere, Category="Fall")
    float FallAcceleration = 980.f;

    UPROPERTY(EditAnywhere, Category="Fall")
    float TumbleSpeed      = 60.f;

    UPROPERTY(EditAnywhere, Category="Fall")
    float BreakDepth       = 120.f;

    UPROPERTY(EditAnywhere, Category="Fall")
    float HideDelay        = 3.f;   // seconds after BeginFalling to hide tile

    // ── Chunks ────────────────────────────────────────────────────
    UPROPERTY(EditAnywhere, Category="Break")
    TArray<UStaticMesh*> ChunkMeshes;

    UPROPERTY(EditAnywhere, Category="Break")
    TSubclassOf<AActor> ChunkClass;

    UPROPERTY(EditAnywhere, Category="Break")
    int32 ChunkCount = 6;

    UPROPERTY(EditAnywhere, Category="Break")
    float ChunkImpulseStrength = 400.f;

    void ResetTile(ETileType NewType);
    void HideTile();
    void StartFallSequence();

private:
    // State
    bool  bHasBeenTriggered = false;
    bool  bIsShaking        = false;
    bool  bIsFalling        = false;
    bool  bHasBroken        = false;
    bool  bIsReadyForReset  = false;

    // Position
    FVector SpawnLocation;
    FRotator SpawnRotation;
    FVector CurrentFallLocation;

    // Per-tile variance
    float NoiseOffsetX     = 0.f;
    float NoiseOffsetY     = 0.f;
    float FallCurrentSpeed = 0.f;
    float ShakeStartTime   = 0.f;

    // Timers
    FTimerHandle FallTimerHandle;
    FTimerHandle HideTimerHandle;

    // Functions
    void BindOverlapIfNeeded();
    void BeginShaking();
    void BeginFalling();
    void SpawnBreakChunks();

    UFUNCTION()
    void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
        bool bFromSweep, const FHitResult& SweepResult);
};