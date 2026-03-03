#include "WonderJam26/Public/FloorKillZone.h"
#include "Components/BoxComponent.h"

AFloorKillZone::AFloorKillZone()
{
	PrimaryActorTick.bCanEverTick = false;

	KillBox = CreateDefaultSubobject<UBoxComponent>(TEXT("KillBox"));
	RootComponent = KillBox;
    
	KillBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	KillBox->SetCollisionResponseToAllChannels(ECR_Overlap);
	KillBox->SetGenerateOverlapEvents(true);
}

void AFloorKillZone::BeginPlay()
{
	Super::BeginPlay();

	if (KillBox)
	{
		KillBox->OnComponentBeginOverlap.AddDynamic(this, &AFloorKillZone::OnZoneOverlap);
	}
}

void AFloorKillZone::OnZoneOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || OtherActor == this) return;
	
	if (OtherActor->ActorHasTag(FName("Catchable")))
	{
		UE_LOG(LogTemp, Warning, TEXT("Nettoyage : %s est tombé par terre et a été détruit."), *OtherActor->GetName());
        
		OtherActor->Destroy();
	}
}