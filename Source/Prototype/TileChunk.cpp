// Fill out your copyright notice in the Description page of Project Settings.

#include "TileChunk.h"
#include "TimerManager.h"

// Sets default values
ATileChunk::ATileChunk()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;
	
	ChunkMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ChunkMesh"));
    RootComponent = ChunkMesh;
    ChunkMesh->SetSimulatePhysics(true);
    ChunkMesh->SetCollisionProfileName(TEXT("PhysicsActor"));
}

void ATileChunk::BeginPlay()
{
	Super::BeginPlay();
	 GetWorldTimerManager().SetTimer(LifeTimerHandle, this,
            &ATileChunk::FadeAndDestroy, LifeTime - FadeTime, false);
	
}

void ATileChunk::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (!bFading) return;
    
        FadeElapsed += DeltaTime;
        const float Alpha = FMath::Clamp(1.f - (FadeElapsed / FadeTime), 0.f, 1.f);
    
        FVector Loc = GetActorLocation();
        Loc.Z -= 40.f * DeltaTime;
        SetActorLocation(Loc);
        SetActorScale3D(FVector(Alpha));
    
        if (FadeElapsed >= FadeTime)
        {
            Destroy();
        }
}

void ATileChunk::Launch(FVector Impulse, UStaticMesh* Mesh, UMaterialInterface* Mat)
{
    if (Mesh)
    {
        ChunkMesh->SetStaticMesh(Mesh);
    }
    if (Mat)
    {
        ChunkMesh->SetMaterial(0, Mat);
    }

    ChunkMesh->AddImpulse(Impulse, NAME_None, /*bVelChange=*/true);

    const FVector AngularVel = FVector(
        FMath::FRandRange(-300.f, 300.f),
        FMath::FRandRange(-300.f, 300.f),
        FMath::FRandRange(-200.f, 200.f)
    );
    ChunkMesh->SetPhysicsAngularVelocityInDegrees(AngularVel);
}

void ATileChunk::FadeAndDestroy()
{
    bFading = true;
	SetActorTickEnabled(true); // added
	
	ChunkMesh->SetSimulatePhysics(false);
	ChunkMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}
