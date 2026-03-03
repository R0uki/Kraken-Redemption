// Fill out your copyright notice in the Description page of Project Settings.

#include "Verre.h"

#include "MyGameMode.h"
#include "Recette.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "Components/BoxComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"

AVerre::AVerre()
{
    PrimaryActorTick.bCanEverTick = true;

    // Sphère root : gère à la fois la physique (block sol/murs) et la détection d'ingrédients
    IngredientSphere = CreateDefaultSubobject<USphereComponent>(TEXT("IngredientSphere"));
    RootComponent = IngredientSphere;
    IngredientSphere->SetSphereRadius(40.0f);
    
    IngredientSphere->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    IngredientSphere->SetCollisionObjectType(ECC_WorldDynamic);
    
    // On bloque tout par défaut pour que la physique fonctionne au drop (sol, murs)
    IngredientSphere->SetCollisionResponseToAllChannels(ECR_Block);
    
    // Exceptions pour éviter l'explosion de collision et détecter les objets
    IngredientSphere->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap);
    IngredientSphere->SetCollisionResponseToChannel(ECC_PhysicsBody, ECR_Overlap); // Laisse entrer les ingrédients
    IngredientSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore); // Ne repousse pas le joueur

    IngredientSphere->SetGenerateOverlapEvents(true);

    Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    Mesh->SetupAttachment(IngredientSphere);
    Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision); // visuel uniquement, IngredientSphere gère tout

    ExplosionMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("ExplosionMesh"));
    ExplosionMeshComp->SetupAttachment(IngredientSphere);
    ExplosionMeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    ExplosionMeshComp->SetVisibility(false);
}

void AVerre::BeginPlay()
{
    Super::BeginPlay();

    IngredientSphere->OnComponentBeginOverlap.AddDynamic(this, &AVerre::OnIngredientOverlap);

    if (Mesh->GetMaterial(0))
    {
       DynamicMaterial = Mesh->CreateDynamicMaterialInstance(0);
    }
}

// ── Tick ──────────────────────────────────────────────────────────────────────

void AVerre::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (IngredientsInside.IsEmpty()) return;
    if (!bIsBeingShaken || bShakeComplete || DeltaTime <= 0.0f) return;

    const float CurrentZ = GetActorLocation().Z;
    const float ZVelocity = (CurrentZ - LastZ) / DeltaTime;
    LastZ = CurrentZ;

    if (FMath::Abs(ZVelocity) < ShakeVelocityThreshold) return;

    const bool bMovingUp = ZVelocity > 0.0f;

    if (!bDirectionInitialized)
    {
        bDirectionInitialized = true;
        bLastMovingUp = bMovingUp;

        if (ShakeSound && !ShakeAudioComp)
            ShakeAudioComp = UGameplayStatics::SpawnSoundAttached(ShakeSound, IngredientSphere);

        return;
    }

    if (bMovingUp != bLastMovingUp)
    {
        bLastMovingUp = bMovingUp;
        CurrentShakeCount++;

        if (CurrentShakeCount >= RequiredShakeCount)
            OnShakeComplete();
    }
}

// ── Grab / Release ────────────────────────────────────────────────────────────

void AVerre::OnGrabbed_Implementation()
{
    if (SM_Grabbed)
       Mesh->SetStaticMesh(SM_Grabbed);

    // On coupe la physique et on passe en QueryOnly pendant la prise en main
    IngredientSphere->SetSimulatePhysics(false);
    IngredientSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

    bShakeComplete = false;
    bIsBeingShaken = true;
    CurrentShakeCount = 0;
    bDirectionInitialized = false;
    LastZ = GetActorLocation().Z;
}

void AVerre::OnReleased_Implementation()
{
    // On remet SM_Default seulement si le shake n'est pas terminé
    // (si bShakeComplete == true, la recette a potentiellement changé le mesh → on le garde)
    if (!bShakeComplete && SM_Default)
        Mesh->SetStaticMesh(SM_Default);

    // Rétablit les collisions complètes et relance la gravité
    IngredientSphere->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    IngredientSphere->SetSimulatePhysics(true);

    if (!bShakeComplete)
    {
        bIsBeingShaken = false;
        CurrentShakeCount = 0;

        if (ShakeAudioComp)
        {
            ShakeAudioComp->Stop();
            ShakeAudioComp = nullptr;
        }
    }
}

// ── Shake ─────────────────────────────────────────────────────────────────────

void AVerre::OnShakeComplete()
{
    bIsBeingShaken = false;
    bShakeComplete = true;

    if (ShakeAudioComp)
    {
        ShakeAudioComp->Stop();
        ShakeAudioComp = nullptr;
    }

    CheckRecipe();
}

// ── Ingrédients ───────────────────────────────────────────────────────────────

void AVerre::AddIngredient(TSubclassOf<AIngredient> IngredientClass)
{
    if (!IngredientClass) return;

    // AddUnique : un même type d'ingrédient ne peut pas être compté deux fois
    IngredientsInside.AddUnique(IngredientClass);
}

void AVerre::ClearIngredients()
{
    IngredientsInside.Empty();
}

void AVerre::OnIngredientOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
    bool bFromSweep, const FHitResult& SweepResult)
{
    // On n'accepte plus d'ingrédients une fois le cocktail prêt
    if (bShakeComplete) return;

    // 1. L'acteur doit avoir le tag "Ingredient"
    if (!OtherActor || !OtherActor->ActorHasTag(FName("Ingredient"))) return;

    // 2. Le composant Box de l'acteur doit avoir le tag "Coupe_Ingredient"
    UBoxComponent* Box = OtherActor->FindComponentByClass<UBoxComponent>();
    if (!Box || !Box->ComponentHasTag(FName("Coupe_Ingredient"))) return;

    AIngredient* Ingredient = Cast<AIngredient>(OtherActor);
    if (!Ingredient) return;

    AddIngredient(Ingredient->GetClass());
    if (IngredientAddSound)
        UGameplayStatics::PlaySoundAtLocation(this, IngredientAddSound, GetActorLocation());
    Ingredient->Destroy();
}

// ── Recette ───────────────────────────────────────────────────────────────────

void AVerre::CheckRecipe()
{
    if (IngredientsInside.IsEmpty()) return;
    if (!RecettesDataTable) return;

    for (const FName& RowName : RecettesDataTable->GetRowNames())
    {
        const FRecette* Row = RecettesDataTable->FindRow<FRecette>(RowName, TEXT("CheckRecipe"));
        if (!Row || !Row->RecetteList) continue;

        const TArray<TSubclassOf<AIngredient>>& Required = Row->RecetteList->Ingredients;

        if (Required.Num() != IngredientsInside.Num()) continue;

        if (CompareIngredients(Required, IngredientsInside))
        {
            OnRecetteReussie(Row->RecetteList);
            return;
        }
    }

    AMyGameMode* GM = Cast<AMyGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
    if (GM)
        GM->VerreExploded();

    
    // Joue le son et l'animation d'explosion puis détruit le verre
    if (ExplosionSound)
        UGameplayStatics::PlaySoundAtLocation(this, ExplosionSound, GetActorLocation());

    Mesh->SetVisibility(false);
    IngredientSphere->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    IngredientSphere->SetSimulatePhysics(false);

    if (ExplosionAnim && ExplosionMeshComp)
    {
        ExplosionMeshComp->SetVisibility(true);
        ExplosionMeshComp->PlayAnimation(ExplosionAnim, false);

        const float AnimDuration = ExplosionAnim->GetPlayLength();
        FTimerHandle ExplosionTimer;
        GetWorldTimerManager().SetTimer(ExplosionTimer, [this]()
        {
            Destroy();
        }, AnimDuration, false);
    }
    else
    {
        Destroy();
    }
}

bool AVerre::CompareIngredients(const TArray<TSubclassOf<AIngredient>>& Required,
                                const TArray<TSubclassOf<AIngredient>>& Actual) const
{
    TArray<TSubclassOf<AIngredient>> Remaining = Actual;

    for (const TSubclassOf<AIngredient>& ReqClass : Required)
    {
       const int32 Index = Remaining.Find(ReqClass);
       if (Index == INDEX_NONE) return false;

       Remaining.RemoveAt(Index);
    }

    return true;
}

void AVerre::OnRecetteReussie_Implementation(UCocktailTemplate* RecetteTrouvee)
{
    if (!RecetteTrouvee) return;

    UE_LOG(LogTemp, Log, TEXT("[Verre] Recette reussie : %s"), *RecetteTrouvee->Nom);

    if (RecetteTrouvee->Mesh)
    {
        Mesh->SetStaticMesh(RecetteTrouvee->Mesh);
        Mesh->SetRelativeScale3D(FVector(0.35f));

        if (RecetteTrouvee->CocktailMaterial)
            Mesh->SetMaterial(0, RecetteTrouvee->CocktailMaterial);
    }

}
