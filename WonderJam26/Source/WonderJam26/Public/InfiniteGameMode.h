#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "InfiniteGameMode.generated.h"

UCLASS()
class WONDERJAM26_API AInfiniteGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AInfiniteGameMode();

protected:
	virtual void BeginPlay() override;

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bar Rules")
	int32 MaxLives;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Bar Rules")
	int32 CurrentLives;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Bar Rules")
	int32 CurrentMoney;

	UFUNCTION(BlueprintCallable, Category = "Bar Rules")
	void RemoveLife();

	UFUNCTION(BlueprintCallable, Category = "Bar Rules")
	void AddMoney(int32 Amount);

	UFUNCTION(BlueprintImplementableEvent, Category = "Bar Rules|UI")
	void OnLifeChanged(int32 NewLives);

	UFUNCTION(BlueprintImplementableEvent, Category = "Bar Rules|UI")
	void OnMoneyChanged(int32 CurrentTotalMoney, int32 AddedAmount);

	UFUNCTION(BlueprintImplementableEvent, Category = "Bar Rules|UI")
	void OnGameOver();
};