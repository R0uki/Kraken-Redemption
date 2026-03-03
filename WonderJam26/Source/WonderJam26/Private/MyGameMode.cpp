// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGameMode.h"
#include "PNJ.h"
#include "CocktailTemplate.h"
#include "Kismet/GameplayStatics.h"
#include "Components/AudioComponent.h"

void AMyGameMode::BeginPlay()
{
	Super::BeginPlay();

	if (BgMusic)
		BgAudioComp = UGameplayStatics::SpawnSound2D(this, BgMusic);

	if (AmbianceSound)
		UGameplayStatics::SpawnSound2D(this, AmbianceSound);

	PNJSpawner();
}

UDataTable* AMyGameMode::GetRecetteList()
{
	return RecetteList;
}

void AMyGameMode::PNJSpawner()
{
	UWorld* World = GetWorld();
	if (World)
	{
		int32 RandPnj = FMath::RandRange(0, SpawnPNJClass.Num() - 1);		
		
		APNJ* SpawnedPNJ = World->SpawnActor<APNJ>(SpawnPNJClass[RandPnj] ,SpawnPNJTransform.GetLocation(), SpawnPNJTransform.Rotator());

		if (!SpawnedPNJ)
			return;
		
		ActuelClient = SpawnedPNJ;
		SpawnedPNJ->WaitCallback = [this]() {
			this->PNJSpawner();};
	}
}

void AMyGameMode::VerifyClientRecette(TArray<TSubclassOf<AIngredient>> GivenRecetteIngrediant)
{
	bool bRecetteOk = ActuelClient->VerifyGivenRecette(GivenRecetteIngrediant);
	if (bRecetteOk)
	{
		UE_LOG(LogTemp, Warning, TEXT("Recette OK"));
		UCocktailTemplate* recette = ActuelClient->GetCharacterRecette();

		if (recette)
		{
			OnGoldChanged.Broadcast(recette->Gold);
		}
		if (HappyMusic)
			HappyAudioComp = UGameplayStatics::SpawnSound2D(this, HappyMusic);

		ActuelClient->StartResultRecette(true, [this]() {
			if (HappyAudioComp)
			{
				HappyAudioComp->Stop();
				HappyAudioComp = nullptr;
			}
			this->PNJSpawner();
		});
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Recette PAS OK"));
		OnHealthChanged.Broadcast();
		if (UnhappyMusic)
			UGameplayStatics::PlaySound2D(this, UnhappyMusic);

		ActuelClient->StartResultRecette(false, [this]() {
			this->PNJSpawner();
		});
	}
}

APNJ* AMyGameMode::GetActalClient()
{
	return ActuelClient;
}

void AMyGameMode::VerreExploded()
{
	UE_LOG(LogTemp, Warning, TEXT("Verre Exploded"));
	OnHealthChanged.Broadcast();
}
