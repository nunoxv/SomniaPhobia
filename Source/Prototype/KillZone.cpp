// Fill out your copyright notice in the Description page of Project Settings.

#include "KillZone.h"
#include "PrototypeGameMode.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

// Sets default values
AKillZone::AKillZone()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	KillBox = CreateDefaultSubobject<UBoxComponent>(TEXT("KillBox"));
	RootComponent = KillBox;

	KillBox->SetBoxExtent(FVector(5000.f, 5000.f, 50.f));
	KillBox->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	KillBox->OnComponentBeginOverlap.AddDynamic(this, &AKillZone::OnOverlapBegin);
}

// Called when the game starts or when spawned
void AKillZone::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void AKillZone::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AKillZone::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (bTriggered) return;

	ACharacter* Player = Cast<ACharacter>(OtherActor);
	if (!Player) return;

	bTriggered = true;

	APrototypeGameMode* GM = Cast<APrototypeGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
	if (GM)
	{
		GM->PlayerFell(Player->GetController());
	}

	FTimerHandle ResetTimer;
	GetWorldTimerManager().SetTimer(ResetTimer, [this]()
		{
			bTriggered = false;
		}, 3.0f, false);
}

