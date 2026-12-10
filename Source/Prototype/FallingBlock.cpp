// Fill out your copyright notice in the Description page of Project Settings.


#include "FallingBlock.h"

#include "PrototypeGameMode.h"
#include "GameFramework/Character.h"
#include "TimerManager.h"
#include "Components/BoxComponent.h"


class APrototypeGameMode;
// Sets default values
// Sets default values
AFallingBlock::AFallingBlock()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;
    
	// Block Mesh
	BlockMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BlockMesh"));
	SetRootComponent(BlockMesh);
	BlockMesh->SetMobility(EComponentMobility::Movable);

	// Trigger Zone
	TriggerZone = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerZone"));
    
	TriggerZone->SetupAttachment(RootComponent);
	TriggerZone->SetBoxExtent(FVector(100.f, 100.f, 200.f));
	TriggerZone->SetRelativeLocation(FVector(0.f, 0.f, -220.f));

	
	//Shake values
	ShakeDuration = 1.0f;
	ShakeAmplitude = 8.0f;
	ShakeFrequency = 15.0f;
}

// Called when the game starts or when spawned
void AFallingBlock::BeginPlay()
{
	Super::BeginPlay();
	
	BlockMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	BlockMesh->SetCollisionProfileName(TEXT("BlockAll"));
	BlockMesh->SetSimulatePhysics(false);
	BlockMesh->SetEnableGravity(true);
	
	
	TriggerZone->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	TriggerZone->SetCollisionResponseToAllChannels(ECR_Ignore);
	TriggerZone->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	
	if (APrototypeGameMode* GM = Cast<APrototypeGameMode>(GetWorld()->GetAuthGameMode()))
	{
		GM->OnLoopChanged.AddDynamic(this, &AFallingBlock::HandleLoopChanged);
	}

	InitialLocation = GetActorLocation();
	InitialRotation = GetActorRotation();

	RandomizeNoise();

	if (BlockMesh->GetNumMaterials() > 0)
	{
		DefaultMaterial = BlockMesh->GetMaterial(0);
	}
	
	TriggerZone->OnComponentBeginOverlap.AddDynamic(this,&AFallingBlock::OnOverlapBegin);
}


// Called every frame
void AFallingBlock::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bIsShaking || bIsFalling)
	{
		return;
	}

	const float CurrentTime = GetWorld()->GetTimeSeconds();
	const float Elapsed = CurrentTime - ShakeStartTime;

	const float Intensity = FMath::Clamp(
		Elapsed / ShakeDuration,
		0.f,
		1.f
	);

	const float NoiseX = FMath::PerlinNoise1D(CurrentTime * ShakeFrequency + NoiseOffsetX);

	const float NoiseY = FMath::PerlinNoise1D(CurrentTime * ShakeFrequency + NoiseOffsetY);
	
	const FVector ShakeOffset(
		NoiseX * ShakeAmplitude * Intensity,
		NoiseY * ShakeAmplitude * Intensity,
		0.f
	);

	SetActorLocation(InitialLocation + ShakeOffset);
	
	if (Elapsed >= ShakeDuration)
	{
		StartFalling();
	}
}

void AFallingBlock::OnOverlapBegin(
    UPrimitiveComponent* OverlappedComp,
    AActor* OtherActor,
    UPrimitiveComponent* OtherComp,
    int32 OtherBodyIndex,
    bool bFromSweep,
    const FHitResult& SweepResult)
{
    if (bHasTriggered)
    {
       return;
    }

    if (Cast<ACharacter>(OtherActor) == nullptr)
    {
       return;
    }

    bHasTriggered = true;
    TriggerZone->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    if (FallDelay <= 0.f)
    {
        BeginShaking();
    }
    else
    {
        GetWorldTimerManager().SetTimer(
            FallTimerHandle, 
            this, 
            &AFallingBlock::BeginShaking, 
            FallDelay, 
            false
        );
    }
}

void AFallingBlock::BeginShaking()
{
	bIsShaking = true;
	ShakeStartTime = GetWorld()->GetTimeSeconds();
    
	SetActorTickEnabled(true);
}
 
void AFallingBlock::StartFalling()
{
	if (bIsFalling)
	{
		return;
	}

	bMaterialChanged = true;

	bIsShaking = false;
	bIsFalling = true;

	SetActorTickEnabled(false);
	SetActorLocation(FVector(InitialLocation.X,InitialLocation.Y,GetActorLocation().Z));

	BlockMesh->SetSimulatePhysics(true);
	BlockMesh->WakeRigidBody(); 
}

void AFallingBlock::ResetBlock()
{
	GetWorldTimerManager().ClearTimer(FallTimerHandle);

	bIsShaking = false;
	bIsFalling = false;
	bHasTriggered = false;

	SetActorTickEnabled(false);

	BlockMesh->SetSimulatePhysics(false);
	BlockMesh->SetPhysicsLinearVelocity(FVector::ZeroVector);
	BlockMesh->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);

	SetActorLocation(InitialLocation);
	SetActorRotation(InitialRotation);
	SetActorLocation(InitialLocation, false, nullptr, ETeleportType::TeleportPhysics);
	SetActorRotation(InitialRotation, ETeleportType::TeleportPhysics);
	
	TriggerZone->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

	RandomizeNoise();

	if (bMaterialChanged)
	{
		if (DiscoveredMaterial)
		{
			BlockMesh->SetMaterial(0, DiscoveredMaterial);
		}
	}
	else
	{
		if (DefaultMaterial)
		{
			BlockMesh->SetMaterial(0, DefaultMaterial);
		}
	}
}

void AFallingBlock::RandomizeNoise()
{
	NoiseOffsetX = FMath::FRandRange(0.f, 1000.f);
	NoiseOffsetY = FMath::FRandRange(0.f, 1000.f);
}

void AFallingBlock::HandleLoopChanged(int32 NewLoop)
{
	if (ShouldResetOnPlayerDeath())
	{
		ResetBlock();
	}
}