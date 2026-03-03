#include "WonderJam26/Public/Hammer.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"

AHammer::AHammer()
{
	PrimaryActorTick.bCanEverTick = false;

	HammerMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HammerMesh"));
	RootComponent = HammerMesh;

	HeadCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("HeadCollision"));
	HeadCollision->SetupAttachment(RootComponent);
    
	HeadCollision->SetGenerateOverlapEvents(true);
	HeadCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	HeadCollision->SetCollisionResponseToAllChannels(ECR_Overlap);
}

void AHammer::BeginPlay()
{
	Super::BeginPlay();

	if (HeadCollision)
	{
		HeadCollision->OnComponentBeginOverlap.AddDynamic(this, &AHammer::OnHeadOverlap);
	}
}

void AHammer::OnHeadOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || OtherActor == this) return;

	TArray<UActorComponent*> AllComponents;
	OtherActor->GetComponents(UActorComponent::StaticClass(), AllComponents);

	for (UActorComponent* Comp : AllComponents)
	{
		if (Comp && Comp->GetClass()->GetName().Contains("AC_Breakable"))
		{
			UE_LOG(LogTemp,Warning,TEXT("BONK"));
			if (CrushSound)
				UGameplayStatics::PlaySoundAtLocation(this, CrushSound, GetActorLocation());
			OnHitSmashableActor(OtherActor);
			break;
		}
	}
}