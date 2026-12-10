// Fill out your copyright notice in the Description page of Project Settings.

#include "HazardTrigger.h"
#include "PrototypeGameMode.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Character.h"

// Sets default values
AHazardTrigger::AHazardTrigger()
{
	PrimaryActorTick.bCanEverTick = false;

	// Trigger Setup...
	FallTriggerZone = CreateDefaultSubobject<UBoxComponent>(TEXT("FallTriggerZone"));
	FallTriggerZone->SetupAttachment(RootComponent);
	FallTriggerZone->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	FallTriggerZone->SetCollisionResponseToAllChannels(ECR_Ignore);
	FallTriggerZone->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	FallTriggerZone->SetBoxExtent(FVector(100.f, 100.f, 100.f));

	FallingObjectMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FallingObject"));
	FallingObjectMesh->SetupAttachment(RootComponent);
	FallingObjectMesh->SetRelativeLocation(FVector(0.f, 0.f, 500.f));
	
	// Events
	FallTriggerZone->OnComponentBeginOverlap.AddDynamic(this, &AHazardTrigger::OnOverlapBegin);
	FallingObjectMesh->OnComponentHit.AddDynamic(this, &AHazardTrigger::OnFallingObjectHit);
}

// Called when the game starts or when spawned
void AHazardTrigger::BeginPlay()
{
	Super::BeginPlay();

	FallingObjectMesh->SetSimulatePhysics(false);
	FallingObjectMesh->SetEnableGravity(true);
	FallingObjectMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	FallingObjectMesh->SetNotifyRigidBodyCollision(true);

	FallingObjectMesh->BodyInstance.bLockXTranslation = true;
	FallingObjectMesh->BodyInstance.bLockYTranslation = true;

	FallingObjectMesh->BodyInstance.bLockXRotation = true;
	FallingObjectMesh->BodyInstance.bLockYRotation = true;
	FallingObjectMesh->BodyInstance.bLockZRotation = true;

	InitialLocation = FallingObjectMesh->GetRelativeLocation();
	InitialRotation = FallingObjectMesh->GetRelativeRotation();
}

// Called every frame
void AHazardTrigger::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AHazardTrigger::SpawnFallingObject()
{
	FallingObjectMesh->SetSimulatePhysics(true);
	FallingObjectMesh->WakeAllRigidBodies();

	UE_LOG(LogTemp, Warning, TEXT("Falling object activated"));
}

void AHazardTrigger::OnOverlapBegin(
	UPrimitiveComponent* OverlappedComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (bHasBeenTriggered)
	{
		return;
	}

	if (!Cast<ACharacter>(OtherActor))
	{
		return;
	}

	bHasBeenTriggered = true;

	SpawnFallingObject();
}

void AHazardTrigger::OnFallingObjectHit(
	UPrimitiveComponent* HitComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	FVector NormalImpulse,
	const FHitResult& Hit)
{
	ACharacter* Character = Cast<ACharacter>(OtherActor);
	if (!Character) return;
	
	float ImpactThreshold = 500.0f; 
	if (NormalImpulse.Size() < ImpactThreshold)
	{
		return; 
	}

	APrototypeGameMode* GameMode = Cast<APrototypeGameMode>(GetWorld()->GetAuthGameMode());
	if (!GameMode) return;

	UE_LOG(LogTemp, Warning, TEXT("Player crushed with force: %f"), NormalImpulse.Size());

	GameMode->PlayerFell(Character->GetController());
}

void AHazardTrigger::ResetHazard()
{
	// 1. Reset the trigger lock
	bHasBeenTriggered = false;

	// 2. Stop physics simulation
	FallingObjectMesh->SetSimulatePhysics(false);

	// 3. Kill any lingering velocity/momentum from the previous fall
	FallingObjectMesh->SetPhysicsLinearVelocity(FVector::ZeroVector);
	FallingObjectMesh->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);

	// 4. Snap back to the original starting position
	FallingObjectMesh->SetRelativeLocation(InitialLocation);
	FallingObjectMesh->SetRelativeRotation(InitialRotation);
    
	UE_LOG(LogTemp, Warning, TEXT("Hazard Reset"));
}