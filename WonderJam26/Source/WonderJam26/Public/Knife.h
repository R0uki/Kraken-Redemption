#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Knife.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class USoundBase;

UCLASS()
class WONDERJAM26_API AKnife : public AActor
{
	GENERATED_BODY()
    
public:    
	AKnife();

protected:
	virtual void BeginPlay() override;
	
	UFUNCTION(BlueprintImplementableEvent, Category = "Knife Event")
	void OnHitCuttableComponent(AActor* CuttableActor);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Knife")
	UStaticMeshComponent* KnifeMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Knife")
	UBoxComponent* BladeCollision;

	UPROPERTY(EditDefaultsOnly, Category = "Knife|Audio")
	USoundBase* CutSound;

	UFUNCTION()
	void OnBladeOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};