// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Recette.h"
#include "CocktailTemplate.h"
#include "GameFramework/GameMode.h"
#include "MyGameMode.generated.h"

class USoundBase;
class UAudioComponent;

/**
 * 
 */

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnHealthChangedSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGoldChangedSignature, int32, GoldGained);

UCLASS()
class WONDERJAM26_API AMyGameMode : public AGameMode
{
	GENERATED_BODY()

public:
	void BeginPlay() override;
	
	UFUNCTION()
	UDataTable* GetRecetteList();

	UFUNCTION()
	void PNJSpawner();

	UFUNCTION()
	void VerifyClientRecette(TArray<TSubclassOf<AIngredient>> GivenRecetteIngrediant);

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<TSubclassOf<APNJ>> SpawnPNJClass;

	UFUNCTION()
	APNJ* GetActalClient();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 gold;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 TotalPlayerHealth = 10;

	UPROPERTY(BlueprintAssignable, Category = "Score")
	FOnHealthChangedSignature OnHealthChanged;

	UPROPERTY(BlueprintAssignable, Category = "Score")
	FOnGoldChangedSignature OnGoldChanged;

	/** Appelé quand un verre explose (mauvais shake). Décrémente la vie et notifie le widget. */
	UFUNCTION()
	void VerreExploded();

	// ── Audio ────────────────────────────────────────────────────────────────

	/** Musique de fond du niveau (doit être configurée en loop dans le Sound Asset). */
	UPROPERTY(EditAnywhere, Category = "Audio")
	USoundBase* BgMusic;

	/** Son d'ambiance joué en boucle par-dessus la musique (bruits de fond, foule, etc.). */
	UPROPERTY(EditAnywhere, Category = "Audio")
	USoundBase* AmbianceSound;

	/** Son joué quand le client est content de sa commande. */
	UPROPERTY(EditAnywhere, Category = "Audio")
	USoundBase* HappyMusic;

	/** Son joué quand le client n'est pas content de sa commande. */
	UPROPERTY(EditAnywhere, Category = "Audio")
	USoundBase* UnhappyMusic;

private:
	UPROPERTY()
	UAudioComponent* BgAudioComp;

	UPROPERTY()
	UAudioComponent* HappyAudioComp;
	UPROPERTY()
	APNJ* ActuelClient;
	
	UPROPERTY(EditAnywhere)
	UDataTable* RecetteList;

	UPROPERTY(EditAnywhere)
	FTransform SpawnPNJTransform;
};
