#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InputActionValue.h"
#include "TentacleController.generated.h"

UCLASS()
class WONDERJAM26_API ATentacleController : public APlayerController
{
	GENERATED_BODY()

public:
	ATentacleController();

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	// --- LES ASSETS INPUT ---
	UPROPERTY(EditDefaultsOnly, Category = "Tentacle|Input")
	class UInputMappingContext* SharedMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Tentacle|Input")
	class UInputAction* MoveActionKB;

	UPROPERTY(EditDefaultsOnly, Category = "Tentacle|Input")
	class UInputAction* MoveActionGP;
	
	UPROPERTY(EditDefaultsOnly, Category = "Tentacle|Input")
	class UInputAction* MoveActionMouse;
	
	UPROPERTY(EditDefaultsOnly, Category = "Tentacle|Input")
	class UInputAction* GrabActionKB;

	UPROPERTY(EditDefaultsOnly, Category = "Tentacle|Input")
	class UInputAction* GrabActionMouse;

	UPROPERTY(EditDefaultsOnly, Category = "Tentacle|Input")
	class UInputAction* GrabActionGP;

	// --- GRAB ---
	void GrabKB(const FInputActionValue& Value);
	void GrabMouse(const FInputActionValue& Value);
	void GrabGP(const FInputActionValue& Value);

	// --- LES 3 TENTACULES ---
	UPROPERTY()
	class ATentaclePawn* TentacleKB;

	
	UPROPERTY()
	class ATentaclePawn* TentacleMouse;

	UPROPERTY()
	class ATentaclePawn* TentacleGP;

	// --- CALLBACKS ---
	void MoveKB(const FInputActionValue& Value);
	void MoveGP(const FInputActionValue& Value);
	void MoveMouse(const FInputActionValue& Value);
	
	

};