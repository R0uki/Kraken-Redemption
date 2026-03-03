#include "WonderJam26/Public/Knife.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"

AKnife::AKnife()
{
    PrimaryActorTick.bCanEverTick = false;
    KnifeMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("KnifeMesh"));
    RootComponent = KnifeMesh;
    
    BladeCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BladeCollision"));
    BladeCollision->SetupAttachment(RootComponent);
    
    BladeCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    BladeCollision->SetCollisionResponseToAllChannels(ECR_Overlap);
    BladeCollision->SetGenerateOverlapEvents(true);
}

void AKnife::BeginPlay()
{
    Super::BeginPlay();

    if (BladeCollision)
    {
        BladeCollision->OnComponentBeginOverlap.AddDynamic(this, &AKnife::OnBladeOverlap);
    }
}

void AKnife::OnBladeOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (!OtherActor || OtherActor == this) return;

    TArray<UActorComponent*> AllComponents;
    OtherActor->GetComponents(UActorComponent::StaticClass(), AllComponents);

    for (UActorComponent* Comp : AllComponents)
    {
        if (Comp && Comp->GetClass()->GetName().Contains("AC_Cuttable"))
        {
            UE_LOG(LogTemp,Warning,TEXT("DID WORK"));
            if (CutSound)
                UGameplayStatics::PlaySoundAtLocation(this, CutSound, GetActorLocation());
            OnHitCuttableComponent(OtherActor);
            break;
        }
    }
}