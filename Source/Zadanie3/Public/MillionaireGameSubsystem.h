#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "TimerManager.h"
#include "MillionaireTypes.h"
#include "MillionaireGameSubsystem.generated.h"

class UQuestionDatabase;
class UAudioComponent;
class USoundBase;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnMillionaireQuestionChanged, int32, Level, const FMillionaireQuestion&, Question);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMillionaireAnswerLocked, int32, SelectedIndex);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnMillionaireAnswerRevealed, int32, SelectedIndex, int32, CorrectIndex, bool, bWasCorrect);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnMillionaireGameOver, bool, bWon, int32, Prize, EMillionaireOutcome, Outcome);

/**
 * Holds the whole game state and rules of "Milionár": questions, prize ladder,
 * safe levels, lifelines, answer reveal timing and sound hooks.
 * The UMG widgets only call these functions and listen to the delegates.
 */
UCLASS()
class ZADANIE3_API UMillionaireGameSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	static constexpr int32 NumLevels = 15;

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	// ---------------------------------------------------------------- Questions

	/** True when the question file was loaded and has at least one valid question. */
	UFUNCTION(BlueprintPure, Category = "Millionaire|Questions")
	bool AreQuestionsLoaded() const;

	/** Slovak error message to show in the menu when loading failed; empty otherwise. */
	UFUNCTION(BlueprintPure, Category = "Millionaire|Questions")
	FText GetQuestionsLoadError() const;

	/** Re-reads Content/Data/Questions.json (e.g. after editing it). Returns true on success. */
	UFUNCTION(BlueprintCallable, Category = "Millionaire|Questions")
	bool ReloadQuestions();

	// ---------------------------------------------------------------- Game flow

	/** Resets everything and shows the first question. Returns false if no question is available. */
	UFUNCTION(BlueprintCallable, Category = "Millionaire|Game")
	bool StartNewGame();

	UFUNCTION(BlueprintPure, Category = "Millionaire|Game")
	FMillionaireQuestion GetCurrentQuestion() const { return CurrentQuestion; }

	/**
	 * Locks in the final answer (0..3). After RevealDelay the correct answer is revealed
	 * (OnAnswerRevealed), after NextQuestionDelay the game continues (OnQuestionChanged or OnGameOver).
	 * Ignored when not waiting for an answer or the answer is hidden by 50:50.
	 */
	UFUNCTION(BlueprintCallable, Category = "Millionaire|Game")
	bool SubmitAnswer(int32 AnswerIndex);

	/** Ends the game with the current winnings. Only possible while waiting for an answer. */
	UFUNCTION(BlueprintCallable, Category = "Millionaire|Game")
	bool WalkAway();

	/** Stops a running game and its timers without a result (e.g. back to menu). */
	UFUNCTION(BlueprintCallable, Category = "Millionaire|Game")
	void AbortGame();

	UFUNCTION(BlueprintPure, Category = "Millionaire|Game")
	EMillionairePhase GetPhase() const { return Phase; }

	/** True when the player may click an answer, a lifeline or walk away. */
	UFUNCTION(BlueprintPure, Category = "Millionaire|Game")
	bool CanInteract() const { return Phase == EMillionairePhase::AwaitingAnswer; }

	UFUNCTION(BlueprintPure, Category = "Millionaire|Game")
	EMillionaireOutcome GetOutcome() const { return Outcome; }

	/** Prize at the end of the last finished game. */
	UFUNCTION(BlueprintPure, Category = "Millionaire|Game")
	int32 GetFinalPrize() const { return FinalPrize; }

	/** True if the answer was removed by 50:50. */
	UFUNCTION(BlueprintPure, Category = "Millionaire|Game")
	bool IsAnswerHidden(int32 AnswerIndex) const { return HiddenAnswers.Contains(AnswerIndex); }

	// ---------------------------------------------------------------- Prize ladder

	/** Level of the question being played, 1..15. */
	UFUNCTION(BlueprintPure, Category = "Millionaire|Ladder")
	int32 GetCurrentLevel() const { return CurrentLevel; }

	UFUNCTION(BlueprintPure, Category = "Millionaire|Ladder")
	static int32 GetNumLevels() { return NumLevels; }

	/** Prize in € for level 1..15; 0 for anything else. */
	UFUNCTION(BlueprintPure, Category = "Millionaire|Ladder")
	static int32 GetPrizeForLevel(int32 Level);

	/** Levels 5 (1 000 €) and 10 (32 000 €). */
	UFUNCTION(BlueprintPure, Category = "Millionaire|Ladder")
	static bool IsSafeLevel(int32 Level);

	/** Prize kept after a wrong answer: the last safe level already reached, or 0. */
	UFUNCTION(BlueprintPure, Category = "Millionaire|Ladder")
	int32 GetGuaranteedPrize() const;

	/** Prize for the questions already answered (kept when walking away). */
	UFUNCTION(BlueprintPure, Category = "Millionaire|Ladder")
	int32 GetCurrentWinnings() const;

	/** "1 000 000 €" */
	UFUNCTION(BlueprintPure, Category = "Millionaire|Ladder")
	static FText FormatPrize(int32 Prize);

	/** Highest prize ever won on this computer (saved between sessions). */
	UFUNCTION(BlueprintPure, Category = "Millionaire|Ladder")
	int32 GetBestPrize() const { return BestPrize; }

	/** True if the last finished game set a new best prize. */
	UFUNCTION(BlueprintPure, Category = "Millionaire|Ladder")
	bool WasNewBestPrize() const { return bNewBestPrize; }

	// ---------------------------------------------------------------- Lifelines

	/** Hides two random wrong answers. Returns their indices (empty if not possible). */
	UFUNCTION(BlueprintCallable, Category = "Millionaire|Lifelines")
	TArray<int32> UseFiftyFifty();

	/** Returns 4 percentages for A..D that add up to 100 (empty if not possible). */
	UFUNCTION(BlueprintCallable, Category = "Millionaire|Lifelines")
	TArray<int32> UseAudience();

	/** Returns the friend's Slovak sentence (empty if not possible). */
	UFUNCTION(BlueprintCallable, Category = "Millionaire|Lifelines")
	FText UsePhoneFriend();

	UFUNCTION(BlueprintPure, Category = "Millionaire|Lifelines")
	bool IsFiftyFiftyUsed() const { return bFiftyFiftyUsed; }

	UFUNCTION(BlueprintPure, Category = "Millionaire|Lifelines")
	bool IsAudienceUsed() const { return bAudienceUsed; }

	UFUNCTION(BlueprintPure, Category = "Millionaire|Lifelines")
	bool IsPhoneFriendUsed() const { return bPhoneFriendUsed; }

	// ---------------------------------------------------------------- Sound

	/** Starts the menu music (call from the main menu). Silent if no sound is assigned. */
	UFUNCTION(BlueprintCallable, Category = "Millionaire|Sound")
	void PlayMenuMusic();

	UFUNCTION(BlueprintCallable, Category = "Millionaire|Sound")
	void StopMusic();

	// ---------------------------------------------------------------- Events

	UPROPERTY(BlueprintAssignable, Category = "Millionaire|Events")
	FOnMillionaireQuestionChanged OnQuestionChanged;

	/** The player locked in a final answer (show it orange). */
	UPROPERTY(BlueprintAssignable, Category = "Millionaire|Events")
	FOnMillionaireAnswerLocked OnAnswerLocked;

	/** Correct answer is known (green), the selected one red if wrong. */
	UPROPERTY(BlueprintAssignable, Category = "Millionaire|Events")
	FOnMillionaireAnswerRevealed OnAnswerRevealed;

	UPROPERTY(BlueprintAssignable, Category = "Millionaire|Events")
	FOnMillionaireGameOver OnGameOver;

private:
	bool LoadNextQuestion();
	void RevealAnswer();
	void ContinueAfterReveal();
	void FinishGame(EMillionaireOutcome InOutcome, int32 Prize);
	void ClearTimers();

	/** 0 at level 1, 1 at level 15. */
	float GetLevelAlpha() const;
	/** Indices 0..3 not hidden by 50:50. */
	TArray<int32> GetVisibleAnswers() const;

	void PlayMusic(const TSoftObjectPtr<USoundBase>& Sound);
	UAudioComponent* PlayOneShot(const TSoftObjectPtr<USoundBase>& Sound);
	void StopTension();

	void LoadBestPrize();
	void SaveBestPrize() const;

	UPROPERTY()
	TObjectPtr<UQuestionDatabase> Database;

	UPROPERTY()
	TObjectPtr<UAudioComponent> MusicComponent;

	UPROPERTY()
	TObjectPtr<UAudioComponent> TensionComponent;

	FMillionaireQuestion CurrentQuestion;
	TSet<int32> UsedQuestionIds;
	TArray<int32> HiddenAnswers;

	EMillionairePhase Phase = EMillionairePhase::Idle;
	EMillionaireOutcome Outcome = EMillionaireOutcome::None;
	int32 CurrentLevel = 1;
	int32 SelectedAnswer = INDEX_NONE;
	int32 FinalPrize = 0;
	int32 BestPrize = 0;
	bool bNewBestPrize = false;

	bool bFiftyFiftyUsed = false;
	bool bAudienceUsed = false;
	bool bPhoneFriendUsed = false;

	FTimerHandle RevealTimer;
	FTimerHandle ContinueTimer;
};
