// Fill out your copyright notice in the Description page of Project Settings.


#include "Plate.h"

#include "MyGameMode.h"
#include "Verre.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"


APlate::APlate()
{
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	BoxComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("OverlapBox"));
	BoxComponent->SetupAttachment(RootComponent);
}

void APlate::BeginPlay()
{
	Super::BeginPlay();

	BoxComponent->OnComponentBeginOverlap.AddDynamic(this, &APlate::StartVerifyPlayerRecette);
}

void APlate::StartVerifyPlayerRecette(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AVerre* Verre = Cast<AVerre>(OtherActor);
	if (!Verre || !Verre->bShakeComplete)
		return;

	AMyGameMode* GM = Cast<AMyGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
	if (!GM)
		return;

	APNJ* ActuelPNJ = GM->GetActalClient();
	if (ActuelPNJ)
	{
		GM->VerifyClientRecette(Verre->IngredientsInside);
	}

	OtherActor->Destroy();
}
