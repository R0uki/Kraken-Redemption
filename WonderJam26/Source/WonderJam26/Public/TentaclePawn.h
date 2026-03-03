#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Components/SphereComponent.h"
#include "Components/SplineComponent.h"
// On a supprimé le #include "InputActionValue.h"
#include "TentaclePawn.generated.h"

UCLASS()
class WONDERJAM26_API ATentaclePawn : public APawn
{
	GENERATED_BODY()

public:
	ATentaclePawn();

protected:
	virtual void BeginPlay() override;


public: 
	virtual void Tick(float DeltaTime) override;
    

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tentacle|Components")
	class USceneComponent* BaseAnchor;

	// La sphere qui gère les collisions et que le joueur contrôle
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tentacle|Components")
	class USphereComponent* GrabSphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Tentacle|Components")
	class USplineComponent* TentacleSpline;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Cosmetic")
	UStaticMeshComponent* HatMeshComponent;

	// Vitesse de déplacement de la main
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tentacle|Settings")
	float MoveSpeed = 600.0f;

	// Distance max 
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Tentacle|Settings")
	float MaxReach = 800.0f;

	// Vecteur de mouvement
	FVector CurrentMoveInput;
	
	void TryGrab();
	void ReleaseGrab();

	// On stocke ce qu'on tient
	UPROPERTY()
	AActor* GrabbedActor;
};