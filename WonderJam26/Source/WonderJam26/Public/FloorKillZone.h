#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FloorKillZone.generated.h"

class UBoxComponent;

UCLASS()
class WONDERJAM26_API AFloorKillZone : public AActor
{
	GENERATED_BODY()
    
public:    
	AFloorKillZone();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "KillZone")
	UBoxComponent* KillBox;

	UFUNCTION()
	void OnZoneOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};