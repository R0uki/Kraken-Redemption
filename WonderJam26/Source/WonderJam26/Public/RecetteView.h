// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Ingredient.h"
#include "Blueprint/UserWidget.h"
#include "RecetteView.generated.h"

/**
 * 
 */
UCLASS()
class WONDERJAM26_API URecetteView : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<TSubclassOf<AIngredient>> Ingredients;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* RecetteIcon;
};
