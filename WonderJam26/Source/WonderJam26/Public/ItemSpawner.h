#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ItemSpawner.generated.h"

UCLASS()
class WONDERJAM26_API AItemSpawner : public AActor
{
	GENERATED_BODY()
    
public:    
	AItemSpawner();

protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawner")
	TSubclassOf<AActor> ItemClassToSpawn;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Spawner")
	float RespawnDelay;

	UPROPERTY()
	AActor* CurrentSpawnedItem;

	UFUNCTION()
	void SpawnItem();

	UFUNCTION()
	void OnItemDestroyed(AActor* DestroyedActor);
};