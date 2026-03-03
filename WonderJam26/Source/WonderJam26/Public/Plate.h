// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Plate.generated.h"

UCLASS()
class WONDERJAM26_API APlate : public AActor
{
	GENERATED_BODY()

public:
	APlate();

	UPROPERTY()
	class UBoxComponent* BoxComponent;

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void StartVerifyPlayerRecette(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
