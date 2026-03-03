#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Hammer.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class USoundBase;

UCLASS()
class WONDERJAM26_API AHammer : public AActor
{
	GENERATED_BODY()
    
public:    
	AHammer();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hammer")
	UStaticMeshComponent* HammerMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hammer")
	UBoxComponent* HeadCollision;

	UFUNCTION()
	void OnHeadOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UPROPERTY(EditDefaultsOnly, Category = "Hammer|Audio")
	USoundBase* CrushSound;

	// L'événement qu'on va appeler dans le Blueprint du Marteau
	UFUNCTION(BlueprintImplementableEvent, Category = "Hammer Event")
	void OnHitSmashableActor(AActor* HitActor);
};