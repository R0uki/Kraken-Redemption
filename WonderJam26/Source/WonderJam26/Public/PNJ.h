// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CocktailTemplate.h"
#include "GameFramework/Character.h"
#include "PNJ.generated.h"

UCLASS()
class WONDERJAM26_API APNJ : public ACharacter
{
	GENERATED_BODY()

public:
	APNJ();
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	UFUNCTION()
	bool VerifyGivenRecette(TArray<TSubclassOf<AIngredient>> GivenRecetteIngrediant);

	void StartResultRecette(bool RecetteIsGood, TFunction<void()> OnComplete);

	void InitRandomRecette();

	UCocktailTemplate* GetCharacterRecette() const;
	TFunction<void()> SavedCallback;
	TFunction<void()> WaitCallback;
protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="UI")
	class UWidgetComponent* RecetteWidget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UCocktailTemplate* CharacterRecette;

	void UpdateScaleProgress();
	void HelicopterHelicopter();

	FTimerHandle DeathTimerHandle;
	FTimerHandle WaitingTimerHandle;
	

	FVector StartScale;
	FVector TargetScale = FVector(3.0f);
    
	float ElapsedTime = 0.0f;
	float Duration = 2.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FTransform CharacterTransform;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FVector Helicopter;
private:
	


	FVector StartLocation;
	FVector TargetLocation;
	
	float MoveDuration = 4.0f;
	float MoveElapsedTime = 0.0f;

	bool bIsMoving = false;
	bool bIsHelicopper = false;
};
