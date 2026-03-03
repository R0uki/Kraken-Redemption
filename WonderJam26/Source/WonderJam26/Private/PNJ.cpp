// Fill out your copyright notice in the Description page of Project Settings.


#include "PNJ.h"

#include "MyGameMode.h"
#include "RecetteView.h"
#include "Components/WidgetComponent.h"
#include "Kismet/GameplayStatics.h"


APNJ::APNJ()
{
	PrimaryActorTick.bCanEverTick = true;

	RecetteWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("RecetteWidget"));
	RecetteWidget->SetupAttachment(RootComponent);
	RecetteWidget->SetWidgetSpace(EWidgetSpace::Screen); // fait face à la caméra
	RecetteWidget->SetDrawSize(FVector2D(500.0f, 110.0f));
}

void APNJ::BeginPlay()
{
	Super::BeginPlay();

	InitRandomRecette();
	
	if (CharacterRecette != nullptr)
	{
		URecetteView* RecetteWidgetRef = Cast<URecetteView>(RecetteWidget->GetUserWidgetObject());

		RecetteWidgetRef->Ingredients = CharacterRecette->Ingredients;
		RecetteWidgetRef->RecetteIcon = CharacterRecette->Icon;
	}

	StartLocation = GetActorLocation();
	TargetLocation = CharacterTransform.GetLocation();
	
	MoveElapsedTime = 0.0f;
	bIsMoving = true;

	StartScale = GetActorScale3D();
	TargetScale = FVector(4.0f); 
	GetWorld()->GetTimerManager().SetTimer(WaitingTimerHandle, this, &APNJ::UpdateScaleProgress, 0.01f, true);
}

void APNJ::UpdateScaleProgress()
{
	ElapsedTime += 0.01f;
	float Alpha = FMath::Clamp(ElapsedTime / Duration, 0.0f, 1.0f);

	FVector NewScale = FMath::Lerp(StartScale, TargetScale, Alpha);
	SetActorScale3D(NewScale);

	if (Alpha >= 1.0f)
	{
		if (GetWorld()->GetTimerManager().IsTimerActive(WaitingTimerHandle))
		{
			GetWorld()->GetTimerManager().ClearTimer(WaitingTimerHandle);
			if (WaitCallback)
			{
				GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Red, TEXT("EndWaiting"));
				WaitCallback();
			}
		}
		else
		{
			GetWorld()->GetTimerManager().ClearTimer(DeathTimerHandle);
			if (SavedCallback) {
				SavedCallback(); 
			}
		}

		this->Destroy();
	}
}

void APNJ::HelicopterHelicopter()
{
	ElapsedTime += 0.01f;
	float Alpha = FMath::Clamp(ElapsedTime / Duration, 0.0f, 1.0f);

	FVector NewLocation = FMath::Lerp(StartLocation, TargetLocation, Alpha);
	SetActorLocation(NewLocation);

	AddActorLocalRotation(FRotator(20.0f, 20.0f, 20.0f));

	if (Alpha >= 1.0f)
	{
		GetWorld()->GetTimerManager().ClearTimer(DeathTimerHandle);

		if (SavedCallback) {
			SavedCallback(); 
		}
		this->Destroy();
	}
}

void APNJ::InitRandomRecette()
{
	if (!GetWorld())
		return;

	AMyGameMode* GM = Cast<AMyGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
	if (GM)
	{
		UDataTable* AllRectte = GM->GetRecetteList();
		if (!AllRectte)
			return;
		
		TArray<FName> RowNames = AllRectte->GetRowNames();

		if (RowNames.Num() > 0)
		{
			int32 RandNbr = FMath::RandRange(0, RowNames.Num() - 1);
			FName RandName = RowNames[RandNbr];

			FRecette* RandRow = AllRectte->FindRow<FRecette>(RandName, TEXT("Random Selection"));

			if (RandRow)
			{
				CharacterRecette = RandRow->RecetteList;
				Duration = RandRow->TimeToPrepare;
			}
		}
	}
}

void APNJ::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bIsMoving)
	{
		MoveElapsedTime += DeltaTime;
        
		float Alpha = FMath::Clamp(MoveElapsedTime / MoveDuration, 0.0f, 1.0f);

		FVector NewLocation = FMath::Lerp(StartLocation, TargetLocation, Alpha);
		SetActorLocation(NewLocation);

		if (Alpha >= 1.0f)
		{
			bIsMoving = false;
		}
	}
}

void APNJ::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

bool APNJ::VerifyGivenRecette(TArray<TSubclassOf<AIngredient>> GivenRecetteIngrediant)
{
	TArray<TSubclassOf<AIngredient>> CharacterRecetteIngrediant = CharacterRecette->Ingredients;

	for (const TSubclassOf<AIngredient>& Ingredient : CharacterRecetteIngrediant)
	{
		if (!GivenRecetteIngrediant.Contains(Ingredient))
		{
			return false;
		}
	}
	
	return true;
}

void APNJ::StartResultRecette(bool RecetteIsGood, TFunction<void()> OnComplete)
{
	RecetteWidget->SetHiddenInGame(true);
	SavedCallback = OnComplete;
	Duration = 2.0f;
	
	ElapsedTime = 0.0f;
	if (RecetteIsGood)
	{
		StartLocation = GetActorLocation();
		TargetLocation = Helicopter;
		GetWorld()->GetTimerManager().SetTimer(DeathTimerHandle, this, &APNJ::HelicopterHelicopter, 0.01f, true);
	}
	else
	{
		StartScale = GetActorScale3D();
		TargetScale = FVector(7.0f); 
		GetWorld()->GetTimerManager().SetTimer(DeathTimerHandle, this, &APNJ::UpdateScaleProgress, 0.01f, true);
	}
}

UCocktailTemplate* APNJ::GetCharacterRecette() const
{
	return CharacterRecette;
}

