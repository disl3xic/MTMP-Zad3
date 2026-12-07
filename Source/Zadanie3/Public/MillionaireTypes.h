#pragma once

#include "CoreMinimal.h"
#include "MillionaireTypes.generated.h"

/** One quiz question loaded from Content/Data/Questions.json. */
USTRUCT(BlueprintType)
struct ZADANIE3_API FMillionaireQuestion
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Millionaire")
	int32 Id = 0;

	/** 1..15, matches the prize ladder level. */
	UPROPERTY(BlueprintReadOnly, Category = "Millionaire")
	int32 Difficulty = 1;

	UPROPERTY(BlueprintReadOnly, Category = "Millionaire")
	FString Category;

	UPROPERTY(BlueprintReadOnly, Category = "Millionaire")
	FString Question;

	/** Exactly 4 answers: A, B, C, D. */
	UPROPERTY(BlueprintReadOnly, Category = "Millionaire")
	TArray<FString> Answers;

	/** Index of the correct answer, 0..3. */
	UPROPERTY(BlueprintReadOnly, Category = "Millionaire")
	int32 CorrectIndex = 0;
};

/** Where the game currently is. The UI uses it to enable or disable input. */
UENUM(BlueprintType)
enum class EMillionairePhase : uint8
{
	/** No game running (menu). */
	Idle,
	/** Waiting for the player to pick an answer. */
	AwaitingAnswer,
	/** Final answer chosen, suspense before reveal. */
	AnswerLocked,
	/** Correct answer shown, waiting before moving on. */
	Revealed,
	/** Game finished, result is known. */
	GameOver
};

/** How the game ended. */
UENUM(BlueprintType)
enum class EMillionaireOutcome : uint8
{
	None,
	/** Answered all 15 questions. */
	Won,
	/** Answered wrong, falls back to the guaranteed prize. */
	Lost,
	/** Walked away with the current winnings. */
	WalkedAway
};
