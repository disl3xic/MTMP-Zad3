#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "MillionaireSettings.generated.h"

class USoundBase;

/**
 * Project Settings > Game > Milionár.
 * Sound hooks and timing. Every sound may stay empty; the game then runs silently.
 */
UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "Milionár"))
class ZADANIE3_API UMillionaireSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UMillionaireSettings();

	virtual FName GetCategoryName() const override { return TEXT("Game"); }

	/** Background music in the main menu (set the sound to Looping). */
	UPROPERTY(Config, EditAnywhere, Category = "Sounds")
	TSoftObjectPtr<USoundBase> MenuMusic;

	/** Background music while a question is shown (set the sound to Looping). */
	UPROPERTY(Config, EditAnywhere, Category = "Sounds")
	TSoftObjectPtr<USoundBase> QuestionMusic;

	/** Tension sound after the player locks in the final answer. */
	UPROPERTY(Config, EditAnywhere, Category = "Sounds")
	TSoftObjectPtr<USoundBase> FinalAnswerSound;

	UPROPERTY(Config, EditAnywhere, Category = "Sounds")
	TSoftObjectPtr<USoundBase> CorrectSound;

	UPROPERTY(Config, EditAnywhere, Category = "Sounds")
	TSoftObjectPtr<USoundBase> WrongSound;

	UPROPERTY(Config, EditAnywhere, Category = "Sounds")
	TSoftObjectPtr<USoundBase> LifelineSound;

	/** Played when the player wins 1 000 000 €. */
	UPROPERTY(Config, EditAnywhere, Category = "Sounds")
	TSoftObjectPtr<USoundBase> WinSound;

	/** Volume of the background music, so that the one-shot effects stay audible over it. */
	UPROPERTY(Config, EditAnywhere, Category = "Sounds", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float MusicVolume = 0.4f;

	/** Seconds between locking the final answer and revealing the correct one. */
	UPROPERTY(Config, EditAnywhere, Category = "Timing", meta = (ClampMin = "0.0"))
	float RevealDelay = 2.0f;

	/** Seconds between the reveal and the next question / result screen. */
	UPROPERTY(Config, EditAnywhere, Category = "Timing", meta = (ClampMin = "0.0"))
	float NextQuestionDelay = 2.0f;
};
