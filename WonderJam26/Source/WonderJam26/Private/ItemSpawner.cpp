#include "WonderJam26/Public/ItemSpawner.h"
#include "TimerManager.h"

AItemSpawner::AItemSpawner()
{
	PrimaryActorTick.bCanEverTick = false; 
	RespawnDelay = 0.5f; 
}

void AItemSpawner::BeginPlay()
{
	Super::BeginPlay();
	SpawnItem();
}

void AItemSpawner::SpawnItem()
{
	if (!ItemClassToSpawn || !GetWorld()) return;

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	CurrentSpawnedItem = GetWorld()->SpawnActor<AActor>(ItemClassToSpawn, GetActorLocation(), GetActorRotation(), SpawnParams);

	if (CurrentSpawnedItem)
	{
		UPrimitiveComponent* RootComp = Cast<UPrimitiveComponent>(CurrentSpawnedItem->GetRootComponent());
		if (RootComp)
		{
			RootComp->SetSimulatePhysics(false);
            
			RootComp->SetPhysicsLinearVelocity(FVector::ZeroVector);
			RootComp->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
		}
		CurrentSpawnedItem->OnDestroyed.AddDynamic(this, &AItemSpawner::OnItemDestroyed);
	}
}

void AItemSpawner::OnItemDestroyed(AActor* DestroyedActor)
{
	CurrentSpawnedItem = nullptr;

	FTimerHandle TimerHandle;
	GetWorld()->GetTimerManager().SetTimer(TimerHandle, this, &AItemSpawner::SpawnItem, RespawnDelay, false);
}