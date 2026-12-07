#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "MillionaireTypes.h"
#include "QuestionDatabase.generated.h"

/**
 * Loads questions from a JSON file at runtime, validates every entry
 * and picks random questions by difficulty without repeats.
 */
UCLASS(BlueprintType)
class ZADANIE3_API UQuestionDatabase : public UObject
{
	GENERATED_BODY()

public:
	/** Lowest and highest allowed difficulty (= prize ladder levels). */
	static constexpr int32 MinDifficulty = 1;
	static constexpr int32 MaxDifficulty = 15;

	/** Default location: <Project>/Content/Data/Questions.json */
	static FString GetDefaultQuestionsPath();

	/**
	 * Loads and validates the file. Invalid entries are skipped with a warning.
	 * Returns false if the file is missing, unreadable or contains no valid question.
	 */
	bool LoadFromFile(const FString& FilePath);

	/** True when at least one valid question was loaded. */
	UFUNCTION(BlueprintPure, Category = "Millionaire|Questions")
	bool IsLoaded() const { return Questions.Num() > 0; }

	/** Slovak error message for the menu; empty when loading succeeded. */
	UFUNCTION(BlueprintPure, Category = "Millionaire|Questions")
	FText GetLoadError() const { return LoadError; }

	UFUNCTION(BlueprintPure, Category = "Millionaire|Questions")
	int32 GetQuestionCount() const { return Questions.Num(); }

	/**
	 * Picks a random question of the given difficulty whose id is not in UsedIds.
	 * If none is left, tries the nearest lower difficulty, then the nearest higher one.
	 */
	bool PickQuestion(int32 Difficulty, const TSet<int32>& UsedIds, FMillionaireQuestion& OutQuestion) const;

private:
	bool ParseQuestion(const TSharedPtr<class FJsonObject>& Obj, int32 EntryIndex, FMillionaireQuestion& Out) const;
	bool PickFromDifficulty(int32 Difficulty, const TSet<int32>& UsedIds, FMillionaireQuestion& OutQuestion) const;

	UPROPERTY()
	TArray<FMillionaireQuestion> Questions;

	FText LoadError;
};
