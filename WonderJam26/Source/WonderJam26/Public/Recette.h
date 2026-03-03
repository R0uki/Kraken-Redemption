// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CocktailTemplate.h"
#include "PNJ.h"
#include "UObject/Class.h"
#include "Recette.generated.h"

/**
 * 
 */
USTRUCT(BlueprintType)
struct FRecette : public FTableRowBase
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Recette")
	UCocktailTemplate* RecetteList;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Recette")
	float TimeToPrepare = 60.0f;

	
};
