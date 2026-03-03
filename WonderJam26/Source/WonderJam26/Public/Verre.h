// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DataTable.h"
#include "Ingredient.h"
#include "Animation/AnimSequence.h"
#include "Verre.generated.h"

class UCocktailTemplate;
class USphereComponent;
class USkeletalMeshComponent;
class USoundBase;
class UAudioComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnVerreExplosedSignature);

UCLASS()
class WONDERJAM26_API AVerre : public AActor
{
	GENERATED_BODY()

public:
	AVerre();

	// ── Composants ──────────────────────────────────────────────────────────

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Verre")
	UStaticMeshComponent* Mesh;

	/** Sphère de détection des ingrédients. Ajustez le rayon dans les defaults BP. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Verre")
	USphereComponent* IngredientSphere;

	/** Skeletal Mesh joué lors de l'explosion (caché par défaut). Assignez le mesh dans les Class Defaults BP. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Verre|VFX")
	USkeletalMeshComponent* ExplosionMeshComp;

	// ── Meshes ──────────────────────────────────────────────────────────────

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Verre|Mesh")
	UStaticMesh* SM_Default;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Verre|Mesh")
	UStaticMesh* SM_Grabbed;

	// ── Shake ────────────────────────────────────────────────────────────────

	/** Nombre de demi-mouvements verticaux requis pour valider le shake (ex: 6 = 3 allers-retours). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Verre|Shake")
	int32 RequiredShakeCount = 10;

	/** Vitesse verticale minimale (cm/s) pour qu'un mouvement compte comme shake. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Verre|Shake")
	float ShakeVelocityThreshold = 300.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Verre|Shake")
	int32 CurrentShakeCount = 0;

	UPROPERTY(BlueprintReadWrite, Category = "Verre|Shake")
	bool bIsBeingShaken = false;

	UPROPERTY(BlueprintReadWrite, Category = "Verre|Shake")
	bool bShakeComplete = false;

	// ── Ingrédients ─────────────────────────────────────────────────────────

	/** Liste des classes d'ingrédients actuellement dans le verre. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Verre|Recipe")
	TArray<TSubclassOf<AIngredient>> IngredientsInside;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Verre|Recipe")
	UDataTable* RecettesDataTable;

	/** Animation Sequence à jouer sur ExplosionMeshComp quand le shake échoue. À assigner dans les Class Defaults BP. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Verre|VFX")
	UAnimSequence* ExplosionAnim;

	/** Son joué quand le verre explose (mauvaise recette). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Verre|VFX")
	USoundBase* ExplosionSound;

	/** Son joué en boucle pendant le shake (doit avoir Looping activé). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Verre|Audio")
	USoundBase* ShakeSound;

	/** Son joué quand un ingrédient entre dans le verre. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Verre|Audio")
	USoundBase* IngredientAddSound;
	
	/** Appelé par le tentacule quand il saisit le verre. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Verre")
	void OnGrabbed();

	/** Appelé par le tentacule quand il relâche le verre. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Verre")
	void OnReleased();

	/** Ajoute un ingrédient dans le verre (sans doublon). */
	UFUNCTION(BlueprintCallable, Category = "Verre|Recipe")
	void AddIngredient(TSubclassOf<AIngredient> IngredientClass);

	/** Vide complètement le verre. */
	UFUNCTION(BlueprintCallable, Category = "Verre|Recipe")
	void ClearIngredients();

	/**
	 * Vérifie si les ingrédients du verre correspondent à une recette du DataTable.
	 * Appelé automatiquement à la fin du shake. Exposé pour tests BP.
	 */
	UFUNCTION(BlueprintCallable, Category = "Verre|Recipe")
	void CheckRecipe();

	/**
	 * Appelé quand une recette correspond.
	 * Implémentation C++ par défaut : log. Overridez en BP pour les effets visuels/sonores.
	 */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Verre")
	void OnRecetteReussie(UCocktailTemplate* RecetteTrouvee);

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	float LastZ = 0.0f;
	bool bLastMovingUp = false;
	bool bDirectionInitialized = false;

	UPROPERTY()
	UAudioComponent* ShakeAudioComp;

	UPROPERTY()
	UMaterialInstanceDynamic* DynamicMaterial;

	UFUNCTION()
	void OnShakeComplete();

	/**
	 * Callback de la IngredientSphere (OnComponentBeginOverlap).
	 * L'acteur entrant doit avoir le tag "Coupe_Ingredient" pour être accepté.
	 */
	UFUNCTION()
	void OnIngredientOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	bool CompareIngredients(const TArray<TSubclassOf<AIngredient>>& Required,
	                        const TArray<TSubclassOf<AIngredient>>& Actual) const;
};
