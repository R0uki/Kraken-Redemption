// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Engine/DataTable.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "Ingredient.h"
#include "CocktailTemplate.generated.h"

/**
 *
 */
UCLASS()
class WONDERJAM26_API UCocktailTemplate : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cocktail")
	FString Nom;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cocktail")
	int32 Gold;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cocktail")
	TArray<TSubclassOf<AIngredient>> Ingredients;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cocktail")
	UStaticMesh* Mesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cocktail")
	UMaterialInterface* CocktailMaterial;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UTexture2D* Icon;
};

/** Struct utilisée comme ligne de DataTable pour les recettes */
USTRUCT(BlueprintType)
struct WONDERJAM26_API FCocktailRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cocktail")
	UCocktailTemplate* Recipe = nullptr;
};
