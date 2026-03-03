#include "WonderJam26/Public/TentaclePawn.h"

#include "Knife.h"
#include "Verre.h"

ATentaclePawn::ATentaclePawn()
{
    PrimaryActorTick.bCanEverTick = true;

    BaseAnchor = CreateDefaultSubobject<USceneComponent>(TEXT("BaseAnchor"));
    RootComponent = BaseAnchor;

    GrabSphere = CreateDefaultSubobject<USphereComponent>(TEXT("GrabSphere"));
    GrabSphere->SetupAttachment(RootComponent);
    GrabSphere->SetSphereRadius(32.0f);
    GrabSphere->SetCollisionProfileName(TEXT("BlockAllDynamic")); 

    TentacleSpline = CreateDefaultSubobject<USplineComponent>(TEXT("TentacleSpline"));
    TentacleSpline->SetupAttachment(RootComponent);
    
    HatMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HatMesh"));
    HatMeshComponent->SetupAttachment(GrabSphere); 
    HatMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ATentaclePawn::BeginPlay()
{
    Super::BeginPlay();
    
    TentacleSpline->ClearSplinePoints();
    TentacleSpline->AddSplinePoint(FVector::ZeroVector, ESplineCoordinateSpace::Local); // Point 0 (Base)
    TentacleSpline->AddSplinePoint(FVector(0, 0, 100), ESplineCoordinateSpace::Local);  // Point 1 (Milieu)
    TentacleSpline->AddSplinePoint(FVector(0, 0, 200), ESplineCoordinateSpace::Local);  // Point 2 (Main)
}

void ATentaclePawn::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    
    if (!CurrentMoveInput.IsNearlyZero())
    {
        FVector NewLocation = GrabSphere->GetRelativeLocation() + (CurrentMoveInput * MoveSpeed * DeltaTime);
        
        NewLocation = NewLocation.GetClampedToMaxSize(MaxReach);
        GrabSphere->SetRelativeLocation(NewLocation);
    }

    FVector BaseLoc = BaseAnchor->GetComponentLocation();
    FVector HandLoc = GrabSphere->GetComponentLocation();

    TentacleSpline->SetLocationAtSplinePoint(0, BaseLoc, ESplineCoordinateSpace::World);
    TentacleSpline->SetLocationAtSplinePoint(2, HandLoc, ESplineCoordinateSpace::World);

    FVector MidPoint = (BaseLoc + HandLoc) / 2.0f;
    float Wobble = FMath::Sin(GetWorld()->GetTimeSeconds() * 3.0f) * 20.0f;
    MidPoint.Z -= 50.0f; 
    MidPoint.X += Wobble; 

    TentacleSpline->SetLocationAtSplinePoint(1, MidPoint, ESplineCoordinateSpace::World);

    TentacleSpline->UpdateSpline();
}

void ATentaclePawn::TryGrab()
{
    if (GrabbedActor) return;
    TArray<AActor*> OverlappingActors;
    GrabSphere->GetOverlappingActors(OverlappingActors);

    for (AActor* Actor : OverlappingActors)
    {
        if (Actor->ActorHasTag(FName("Catchable")))
        {
            GrabbedActor = Actor;

            UPrimitiveComponent* RootComp = Cast<UPrimitiveComponent>(GrabbedActor->GetRootComponent());
            if (RootComp)
            {
                RootComp->SetSimulatePhysics(false);
            }

            if (AVerre* Shaker = Cast<AVerre>(GrabbedActor))
            {
                Shaker->OnGrabbed();
            }

            GrabbedActor->AttachToComponent(GrabSphere, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
            
            break; 
        }
    }
}

void ATentaclePawn::ReleaseGrab()
{
    if (GrabbedActor)
    {
        // 1. Détacher
        GrabbedActor->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);

        // 2. Réactiver la physique pour qu'il tombe sur le comptoir
        UPrimitiveComponent* RootComp = Cast<UPrimitiveComponent>(GrabbedActor->GetRootComponent());
        if (RootComp)
        {
            RootComp->SetSimulatePhysics(true);
        }
        if (AVerre* Shaker = Cast<AVerre>(GrabbedActor))
        {
            Shaker->OnReleased();
        }


        // 3. On vide la variable
        GrabbedActor = nullptr;
    }
}