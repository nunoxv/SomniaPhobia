#include "FallingTile.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Character.h"
#include "TimerManager.h"

AFallingTile::AFallingTile()
{

    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.bStartWithTickEnabled = true;

    TileMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TileMesh"));
    RootComponent = TileMesh;


    OverlapBox = CreateDefaultSubobject<UBoxComponent>(TEXT("OverlapBox"));
    OverlapBox->SetupAttachment(RootComponent);
    OverlapBox->SetBoxExtent(FVector(48.f, 48.f, 10.f));
    OverlapBox->SetRelativeLocation(FVector(0.f, 0.f, 15.f));
    OverlapBox->SetCollisionProfileName(TEXT("OverlapAll"));
}

void AFallingTile::BeginPlay()
{
    Super::BeginPlay();
    
    TileMesh->SetSimulatePhysics(false);
    TileMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

    SpawnLocation       = GetActorLocation();
    SpawnRotation       = GetActorRotation(); 
    CurrentFallLocation = SpawnLocation;

    NoiseOffsetX = FMath::FRandRange(0.f, 100.f);
    NoiseOffsetY = FMath::FRandRange(0.f, 100.f);

    BindOverlapIfNeeded();
}

void AFallingTile::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (bIsShaking && !bIsFalling)
    {
        const float T = GetWorld()->GetTimeSeconds();

        const float Intensity = FMath::Clamp(
            (T - ShakeStartTime) / FallDelay, 0.f, 1.f);

        const float NoiseX = FMath::PerlinNoise1D(T * ShakeFrequency + NoiseOffsetX);
        const float NoiseY = FMath::PerlinNoise1D(T * ShakeFrequency + NoiseOffsetY);

        SetActorLocation(SpawnLocation + FVector(
            NoiseX * ShakeAmplitude * Intensity,
            NoiseY * ShakeAmplitude * Intensity * 0.5f,
            0.f
        ));

        SetActorRotation(SpawnRotation + FRotator(
            NoiseY * 2.5f * Intensity,
            0.f,
            NoiseX * 3.5f * Intensity
        ));

        return; 
    }

    if (bIsFalling)
    {
        FallCurrentSpeed      += FallAcceleration * DeltaTime;
        CurrentFallLocation.Z -= FallCurrentSpeed * DeltaTime;
        SetActorLocation(CurrentFallLocation);

        FRotator Rot = GetActorRotation();
        Rot.Pitch += TumbleSpeed * DeltaTime;
        Rot.Roll  += TumbleSpeed * 0.7f * DeltaTime;
        SetActorRotation(Rot);

        const float FallDistance = SpawnLocation.Z - CurrentFallLocation.Z;
        if (!bHasBroken && FallDistance >= BreakDepth)
        {
            SpawnBreakChunks();
        }
    }
}

void AFallingTile::BindOverlapIfNeeded()
{
    OverlapBox->OnComponentBeginOverlap.RemoveDynamic(
        this, &AFallingTile::OnOverlapBegin);

    if (TileType != ETileType::Stable)
    {
        OverlapBox->OnComponentBeginOverlap.AddDynamic(
            this, &AFallingTile::OnOverlapBegin);
    }
}

void AFallingTile::OnOverlapBegin(UPrimitiveComponent* OverlappedComp,
    AActor* OtherActor, UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (bHasBeenTriggered || !Cast<ACharacter>(OtherActor)) return;

    bHasBeenTriggered = true;
    StartFallSequence();
}


void AFallingTile::StartFallSequence()
{
    if (TileType == ETileType::Instant)
    {
        BeginFalling();
    }
    else if (TileType == ETileType::Shaky)
    {
        BeginShaking();
    }
}

void AFallingTile::BeginShaking()
{
    bIsShaking     = true;
    ShakeStartTime = GetWorld()->GetTimeSeconds();

    GetWorldTimerManager().SetTimer(
        FallTimerHandle, this, &AFallingTile::BeginFalling, FallDelay, false);
}

void AFallingTile::BeginFalling()
{
    bIsShaking = false;
    CurrentFallLocation = GetActorLocation();
    
    FallCurrentSpeed = 0.f;
    bIsFalling       = true;

    TileMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    OverlapBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    GetWorldTimerManager().SetTimer(HideTimerHandle, this, &AFallingTile::HideTile, HideDelay, false);
}

void AFallingTile::HideTile()
{
    bIsFalling = false;
    SetActorHiddenInGame(true);
    SetActorEnableCollision(false);
    bIsReadyForReset = true;
}

void AFallingTile::SpawnBreakChunks()
{
    bHasBroken = true;

    UWorld* World = GetWorld();
    if (!World || !ChunkClass) return;

    TileMesh->SetVisibility(false);
    UMaterialInterface* Mat    = TileMesh->GetMaterial(0);
    const FVector       Origin = GetActorLocation();

    for (int32 i = 0; i < ChunkCount; i++)
    {
        const FVector Offset = FVector(
            FMath::FRandRange(-40.f, 40.f),
            FMath::FRandRange(-40.f, 40.f),
            FMath::FRandRange( 5.f,  20.f)   
        );

        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

        AActor* Spawned = World->SpawnActor<AActor>(ChunkClass, Origin + Offset, FRotator(
                FMath::FRandRange(0.f, 360.f),
                FMath::FRandRange(0.f, 360.f),
                FMath::FRandRange(0.f, 360.f)
            ),
            Params
        );

        if (!Spawned) continue;

        // 2. Track this chunk so we can safely delete it when the loop resets
        SpawnedChunks.Add(Spawned);

        UStaticMeshComponent* ChunkComp = Spawned->FindComponentByClass<UStaticMeshComponent>();
        if (!ChunkComp) continue;
        
        if (ChunkMeshes.Num() > 0)
        {
            ChunkComp->SetStaticMesh(ChunkMeshes[FMath::RandRange(0, ChunkMeshes.Num() - 1)]);
        }

        if (Mat) ChunkComp->SetMaterial(0, Mat);

        ChunkComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
        ChunkComp->SetCollisionProfileName(TEXT("PhysicsActor"));
        ChunkComp->SetSimulatePhysics(true);

        const FVector Outward = (Offset.GetSafeNormal() + FVector(0.f, 0.f, -0.5f)).GetSafeNormal();
        const float Strength = FMath::FRandRange(ChunkImpulseStrength * 0.6f, ChunkImpulseStrength * 1.4f);

        ChunkComp->AddImpulse(Outward * Strength, NAME_None, true);
        ChunkComp->SetPhysicsAngularVelocityInDegrees(FVector(
            FMath::FRandRange(-300.f, 300.f),
            FMath::FRandRange(-300.f, 300.f),
            FMath::FRandRange(-200.f, 200.f)
        ));
    }
}

void AFallingTile::ResetTile(ETileType NewType)
{
    GetWorldTimerManager().ClearTimer(FallTimerHandle);
    GetWorldTimerManager().ClearTimer(HideTimerHandle);

    for (AActor* Chunk : SpawnedChunks)
    {
        if (Chunk)
        {
            Chunk->Destroy();
        }
    }
    SpawnedChunks.Empty();

    TileType            = NewType;
    bHasBeenTriggered   = false;
    bIsShaking          = false;
    bIsFalling          = false;
    bHasBroken          = false;
    bIsReadyForReset    = false;
    FallCurrentSpeed    = 0.f;

    SetActorLocation(SpawnLocation);
    CurrentFallLocation = SpawnLocation;
    SetActorRotation(SpawnRotation); 

    SetActorHiddenInGame(false);
    SetActorEnableCollision(true);
    TileMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    TileMesh->SetVisibility(true);
    OverlapBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

    NoiseOffsetX = FMath::FRandRange(0.f, 100.f);
    NoiseOffsetY = FMath::FRandRange(0.f, 100.f);

    BindOverlapIfNeeded();
}



void AFallingTile::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    GetWorldTimerManager().ClearAllTimersForObject(this);
    Super::EndPlay(EndPlayReason);
}