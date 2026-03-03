#include "WonderJam26/Public/TentacleController.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Kismet/GameplayStatics.h"
#include "WonderJam26/Public/TentaclePawn.h"

ATentacleController::ATentacleController()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ATentacleController::BeginPlay()
{
	Super::BeginPlay();

	// Activer l'IMC
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(SharedMappingContext, 0);
	}

	// Trouver les tentacules grâce aux Tags
	TArray<AActor*> FoundTentacles;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ATentaclePawn::StaticClass(), FoundTentacles);

	for (AActor* Actor : FoundTentacles)
	{
		if (Actor->ActorHasTag("PlayerKB")) TentacleKB = Cast<ATentaclePawn>(Actor);
		else if (Actor->ActorHasTag("PlayerMouse")) TentacleMouse = Cast<ATentaclePawn>(Actor);
		else if (Actor->ActorHasTag("PlayerGP")) TentacleGP = Cast<ATentaclePawn>(Actor);
	}
}

void ATentacleController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
	{
		// Clavier
		EnhancedInputComponent->BindAction(MoveActionKB, ETriggerEvent::Triggered, this, &ATentacleController::MoveKB);
		EnhancedInputComponent->BindAction(MoveActionKB, ETriggerEvent::Completed, this, &ATentacleController::MoveKB);

		// Manette
		EnhancedInputComponent->BindAction(MoveActionGP, ETriggerEvent::Triggered, this, &ATentacleController::MoveGP);
		EnhancedInputComponent->BindAction(MoveActionGP, ETriggerEvent::Completed, this, &ATentacleController::MoveGP);
		
		// Souris
		EnhancedInputComponent->BindAction(MoveActionMouse, ETriggerEvent::Triggered, this, &ATentacleController::MoveMouse);
		EnhancedInputComponent->BindAction(MoveActionMouse, ETriggerEvent::Completed, this, &ATentacleController::MoveMouse);
		
		// Clavier - GRAB
		EnhancedInputComponent->BindAction(GrabActionKB, ETriggerEvent::Started, this, &ATentacleController::GrabKB);
		EnhancedInputComponent->BindAction(GrabActionKB, ETriggerEvent::Completed, this, &ATentacleController::GrabKB);

		// Souris
		EnhancedInputComponent->BindAction(GrabActionMouse, ETriggerEvent::Started, this, &ATentacleController::GrabMouse);
		EnhancedInputComponent->BindAction(GrabActionMouse, ETriggerEvent::Completed, this, &ATentacleController::GrabMouse);

		// Manette
		EnhancedInputComponent->BindAction(GrabActionGP, ETriggerEvent::Started, this, &ATentacleController::GrabGP);
		EnhancedInputComponent->BindAction(GrabActionGP, ETriggerEvent::Completed, this, &ATentacleController::GrabGP);
	}
}


void ATentacleController::MoveKB(const FInputActionValue& Value)
{
	if (TentacleKB)
	{
		FVector2D MoveInput = Value.Get<FVector2D>();
		// X = Gauche/Droite, Y de l'input (Haut/Bas) va dans le Z d'Unreal (Hauteur)
		TentacleKB->CurrentMoveInput = FVector(MoveInput.X, 0.0f, MoveInput.Y); 
	}
}

void ATentacleController::MoveGP(const FInputActionValue& Value)
{
	if (TentacleGP)
	{
		FVector2D MoveInput = Value.Get<FVector2D>();
		// Pareil pour la manette
		TentacleGP->CurrentMoveInput = FVector(MoveInput.X, 0.0f, MoveInput.Y);
	}
}

void ATentacleController::MoveMouse(const FInputActionValue& Value)
{
	if (TentacleMouse)
	{
		FVector2D MouseDelta = Value.Get<FVector2D>();
		TentacleMouse->CurrentMoveInput = FVector(MouseDelta.X, 0.0f, MouseDelta.Y); 
	}
}

void ATentacleController::GrabKB(const FInputActionValue& Value)
{
	UE_LOG(LogTemp, Warning, TEXT("Grab keyboard"));

	if (TentacleKB) Value.Get<bool>() ? TentacleKB->TryGrab() : TentacleKB->ReleaseGrab();
}

void ATentacleController::GrabMouse(const FInputActionValue& Value)
{
	UE_LOG(LogTemp, Warning, TEXT("Grab Mouse"));

	if (TentacleMouse) Value.Get<bool>() ? TentacleMouse->TryGrab() : TentacleMouse->ReleaseGrab();
}

void ATentacleController::GrabGP(const FInputActionValue& Value)
{
	UE_LOG(LogTemp, Warning, TEXT("Grab Gamepad"));

	if (TentacleGP) Value.Get<bool>() ? TentacleGP->TryGrab() : TentacleGP->ReleaseGrab();
}