#include "WonderJam26/Public/InfiniteGameMode.h"
#include "Kismet/GameplayStatics.h"

AInfiniteGameMode::AInfiniteGameMode()
{
	MaxLives = 3;
	CurrentLives = MaxLives;
	CurrentMoney = 0;
}

void AInfiniteGameMode::BeginPlay()
{
	Super::BeginPlay();

	CurrentLives = MaxLives;
	CurrentMoney = 0;

	OnLifeChanged(CurrentLives);
	OnMoneyChanged(CurrentMoney, 0);
}

void AInfiniteGameMode::RemoveLife()
{
	if (CurrentLives > 0)
	{
		CurrentLives--;
		
		OnLifeChanged(CurrentLives);

		if (CurrentLives <= 0)
		{
			OnGameOver();
		}
	}
}

void AInfiniteGameMode::AddMoney(int32 Amount)
{
	if (CurrentLives > 0 && Amount > 0)
	{
		CurrentMoney += Amount;
        
		OnMoneyChanged(CurrentMoney, Amount);
	}
}