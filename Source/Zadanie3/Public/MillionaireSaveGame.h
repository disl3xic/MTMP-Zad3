#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "MillionaireSaveGame.generated.h"

/** Persistent player data: the best prize ever won. Stored in Saved/SaveGames/Millionaire.sav. */
UCLASS()
class ZADANIE3_API UMillionaireSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY()
	int32 BestPrize = 0;
};
