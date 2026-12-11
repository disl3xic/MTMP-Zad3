#include "MillionaireGameSubsystem.h"
#include "Zadanie3.h"
#include "QuestionDatabase.h"
#include "MillionaireSettings.h"
#include "MillionaireSaveGame.h"
#include "Components/AudioComponent.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"

namespace MillionaireRules
{
	static const int32 Prizes[UMillionaireGameSubsystem::NumLevels] =
	{
		100, 200, 300, 500, 1000,
		2000, 4000, 8000, 16000, 32000,
		64000, 125000, 250000, 500000, 1000000
	};

	static const int32 SafeLevels[] = { 5, 10 };

	static const TCHAR* SaveSlot = TEXT("Millionaire");

	static const TCHAR* AnswerLetters[4] = { TEXT("A"), TEXT("B"), TEXT("C"), TEXT("D") };

	/** Chance that the audience favours the correct answer: ~90 % at level 1, ~50 % at level 15. */
	static constexpr float AudienceCorrectEasy = 0.90f;
	static constexpr float AudienceCorrectHard = 0.50f;

	/** Chance that the phone friend names the correct answer. */
	static constexpr float PhoneCorrectEasy = 0.95f;
	static constexpr float PhoneCorrectHard = 0.45f;
}

void UMillionaireGameSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	Database = NewObject<UQuestionDatabase>(this);
	ReloadQuestions();
	LoadBestPrize();
}

void UMillionaireGameSubsystem::Deinitialize()
{
	ClearTimers();
	StopTension();
	StopMusic();
	Super::Deinitialize();
}

// ==================================================================== Questions

bool UMillionaireGameSubsystem::AreQuestionsLoaded() const
{
	return Database != nullptr && Database->IsLoaded();
}

FText UMillionaireGameSubsystem::GetQuestionsLoadError() const
{
	return Database != nullptr ? Database->GetLoadError() : FText::GetEmpty();
}

bool UMillionaireGameSubsystem::ReloadQuestions()
{
	return Database != nullptr && Database->LoadFromFile(UQuestionDatabase::GetDefaultQuestionsPath());
}

// ==================================================================== Game flow

bool UMillionaireGameSubsystem::StartNewGame()
{
	ClearTimers();
	StopTension();

	UsedQuestionIds.Reset();
	HiddenAnswers.Reset();
	CurrentQuestion = FMillionaireQuestion();
	CurrentLevel = 1;
	SelectedAnswer = INDEX_NONE;
	FinalPrize = 0;
	bNewBestPrize = false;
	Outcome = EMillionaireOutcome::None;
	Phase = EMillionairePhase::Idle;
	bFiftyFiftyUsed = false;
	bAudienceUsed = false;
	bPhoneFriendUsed = false;

	if (!AreQuestionsLoaded())
	{
		UE_LOG(LogMillionaire, Error, TEXT("StartNewGame: no questions loaded."));
		return false;
	}

	if (!LoadNextQuestion())
	{
		return false;
	}

	PlayMusic(GetDefault<UMillionaireSettings>()->QuestionMusic);
	return true;
}

bool UMillionaireGameSubsystem::LoadNextQuestion()
{
	HiddenAnswers.Reset();
	SelectedAnswer = INDEX_NONE;

	if (!Database->PickQuestion(CurrentLevel, UsedQuestionIds, CurrentQuestion))
	{
		Phase = EMillionairePhase::Idle;
		return false;
	}

	UsedQuestionIds.Add(CurrentQuestion.Id);
	Phase = EMillionairePhase::AwaitingAnswer;
	OnQuestionChanged.Broadcast(CurrentLevel, CurrentQuestion);
	return true;
}

bool UMillionaireGameSubsystem::SubmitAnswer(int32 AnswerIndex)
{
	if (!CanInteract() || AnswerIndex < 0 || AnswerIndex > 3 || IsAnswerHidden(AnswerIndex))
	{
		return false;
	}

	SelectedAnswer = AnswerIndex;
	Phase = EMillionairePhase::AnswerLocked;
	OnAnswerLocked.Broadcast(SelectedAnswer);

	const UMillionaireSettings* Settings = GetDefault<UMillionaireSettings>();
	// Remember the tension sound so it can be cut off at the reveal.
	TensionComponent = PlayOneShot(Settings->FinalAnswerSound);

	if (Settings->RevealDelay > 0.0f)
	{
		GetGameInstance()->GetTimerManager().SetTimer(RevealTimer, FTimerDelegate::CreateUObject(this, &ThisClass::RevealAnswer), Settings->RevealDelay, false);
	}
	else
	{
		RevealAnswer();
	}
	return true;
}

void UMillionaireGameSubsystem::RevealAnswer()
{
	if (Phase != EMillionairePhase::AnswerLocked)
	{
		return;
	}

	StopTension();

	const bool bCorrect = SelectedAnswer == CurrentQuestion.CorrectIndex;
	Phase = EMillionairePhase::Revealed;

	const UMillionaireSettings* Settings = GetDefault<UMillionaireSettings>();
	PlayOneShot(bCorrect ? Settings->CorrectSound : Settings->WrongSound);

	OnAnswerRevealed.Broadcast(SelectedAnswer, CurrentQuestion.CorrectIndex, bCorrect);

	if (Settings->NextQuestionDelay > 0.0f)
	{
		GetGameInstance()->GetTimerManager().SetTimer(ContinueTimer, FTimerDelegate::CreateUObject(this, &ThisClass::ContinueAfterReveal), Settings->NextQuestionDelay, false);
	}
	else
	{
		ContinueAfterReveal();
	}
}

void UMillionaireGameSubsystem::ContinueAfterReveal()
{
	if (Phase != EMillionairePhase::Revealed)
	{
		return;
	}

	if (SelectedAnswer != CurrentQuestion.CorrectIndex)
	{
		FinishGame(EMillionaireOutcome::Lost, GetGuaranteedPrize());
		return;
	}

	if (CurrentLevel >= NumLevels)
	{
		FinishGame(EMillionaireOutcome::Won, GetPrizeForLevel(NumLevels));
		return;
	}

	++CurrentLevel;
	if (!LoadNextQuestion())
	{
		// Out of questions: keep what was won so far instead of getting stuck.
		UE_LOG(LogMillionaire, Error, TEXT("Ran out of questions at level %d, ending the game."), CurrentLevel);
		FinishGame(EMillionaireOutcome::WalkedAway, GetCurrentWinnings());
	}
}

bool UMillionaireGameSubsystem::WalkAway()
{
	if (!CanInteract())
	{
		return false;
	}

	FinishGame(EMillionaireOutcome::WalkedAway, GetCurrentWinnings());
	return true;
}

void UMillionaireGameSubsystem::AbortGame()
{
	ClearTimers();
	StopTension();
	Phase = EMillionairePhase::Idle;
	Outcome = EMillionaireOutcome::None;
}

void UMillionaireGameSubsystem::FinishGame(EMillionaireOutcome InOutcome, int32 Prize)
{
	ClearTimers();
	StopTension();

	Phase = EMillionairePhase::GameOver;
	Outcome = InOutcome;
	FinalPrize = Prize;

	bNewBestPrize = FinalPrize > BestPrize;
	if (bNewBestPrize)
	{
		BestPrize = FinalPrize;
		SaveBestPrize();
	}

	if (Outcome == EMillionaireOutcome::Won)
	{
		// The win fanfare plays alone; the background music keeps running otherwise.
		StopMusic();
		PlayOneShot(GetDefault<UMillionaireSettings>()->WinSound);
	}

	UE_LOG(LogMillionaire, Log, TEXT("Game over: outcome %d, prize %d EUR."), static_cast<int32>(Outcome), FinalPrize);
	OnGameOver.Broadcast(Outcome == EMillionaireOutcome::Won, FinalPrize, Outcome);
}

void UMillionaireGameSubsystem::ClearTimers()
{
	if (const UGameInstance* GameInstance = GetGameInstance())
	{
		GameInstance->GetTimerManager().ClearTimer(RevealTimer);
		GameInstance->GetTimerManager().ClearTimer(ContinueTimer);
	}
}

// ==================================================================== Prize ladder

int32 UMillionaireGameSubsystem::GetPrizeForLevel(int32 Level)
{
	return (Level >= 1 && Level <= NumLevels) ? MillionaireRules::Prizes[Level - 1] : 0;
}

bool UMillionaireGameSubsystem::IsSafeLevel(int32 Level)
{
	for (const int32 Safe : MillionaireRules::SafeLevels)
	{
		if (Safe == Level)
		{
			return true;
		}
	}
	return false;
}

int32 UMillionaireGameSubsystem::GetGuaranteedPrize() const
{
	for (int32 Level = CurrentLevel - 1; Level >= 1; --Level)
	{
		if (IsSafeLevel(Level))
		{
			return GetPrizeForLevel(Level);
		}
	}
	return 0;
}

int32 UMillionaireGameSubsystem::GetCurrentWinnings() const
{
	return GetPrizeForLevel(CurrentLevel - 1);
}

FText UMillionaireGameSubsystem::FormatPrize(int32 Prize)
{
	// Slovak style: thousands separated by a space, "1 000 000 €".
	FString Digits = FString::FromInt(FMath::Abs(Prize));
	FString Grouped;
	for (int32 i = 0; i < Digits.Len(); ++i)
	{
		if (i > 0 && (Digits.Len() - i) % 3 == 0)
		{
			Grouped.AppendChar(TEXT(' '));
		}
		Grouped.AppendChar(Digits[i]);
	}
	return FText::FromString(FString::Printf(TEXT("%s%s €"), Prize < 0 ? TEXT("-") : TEXT(""), *Grouped));
}

// ==================================================================== Lifelines

float UMillionaireGameSubsystem::GetLevelAlpha() const
{
	return FMath::Clamp(static_cast<float>(CurrentLevel - 1) / static_cast<float>(NumLevels - 1), 0.0f, 1.0f);
}

TArray<int32> UMillionaireGameSubsystem::GetVisibleAnswers() const
{
	TArray<int32> Visible;
	for (int32 i = 0; i < 4; ++i)
	{
		if (!IsAnswerHidden(i))
		{
			Visible.Add(i);
		}
	}
	return Visible;
}

TArray<int32> UMillionaireGameSubsystem::UseFiftyFifty()
{
	TArray<int32> Removed;
	if (bFiftyFiftyUsed || !CanInteract())
	{
		return Removed;
	}

	TArray<int32> Wrong;
	for (int32 i = 0; i < 4; ++i)
	{
		if (i != CurrentQuestion.CorrectIndex)
		{
			Wrong.Add(i);
		}
	}

	// Keep one random wrong answer, hide the other two.
	Wrong.RemoveAt(FMath::RandRange(0, Wrong.Num() - 1));
	Removed = Wrong;
	HiddenAnswers = Wrong;
	bFiftyFiftyUsed = true;

	PlayOneShot(GetDefault<UMillionaireSettings>()->LifelineSound);
	return Removed;
}

TArray<int32> UMillionaireGameSubsystem::UseAudience()
{
	TArray<int32> Percents;
	if (bAudienceUsed || !CanInteract())
	{
		return Percents;
	}

	const float Alpha = GetLevelAlpha();
	const TArray<int32> Visible = GetVisibleAnswers();
	const int32 Correct = CurrentQuestion.CorrectIndex;

	// Which visible answer gets the biggest share.
	int32 Favourite = Correct;
	const float CorrectChance = FMath::Lerp(MillionaireRules::AudienceCorrectEasy, MillionaireRules::AudienceCorrectHard, Alpha);
	if (FMath::FRand() >= CorrectChance)
	{
		TArray<int32> WrongVisible = Visible;
		WrongVisible.Remove(Correct);
		if (WrongVisible.Num() > 0)
		{
			Favourite = WrongVisible[FMath::RandRange(0, WrongVisible.Num() - 1)];
		}
	}

	// Random weights; the favourite always gets a clearly bigger weight,
	// the gap shrinks on harder questions so the vote looks less certain.
	float Weights[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
	float Total = 0.0f;
	for (const int32 i : Visible)
	{
		Weights[i] = (i == Favourite)
			? FMath::FRandRange(30.0f, 60.0f) + (1.0f - Alpha) * 40.0f
			: FMath::FRandRange(5.0f, 28.0f);
		Total += Weights[i];
	}

	// Normalise to 100 using the largest remainder method so the sum is exact.
	Percents.Init(0, 4);
	float Remainders[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
	int32 Sum = 0;
	for (const int32 i : Visible)
	{
		const float Exact = Weights[i] / Total * 100.0f;
		Percents[i] = FMath::FloorToInt(Exact);
		Remainders[i] = Exact - Percents[i];
		Sum += Percents[i];
	}
	while (Sum < 100)
	{
		int32 Best = Visible[0];
		for (const int32 i : Visible)
		{
			if (Remainders[i] > Remainders[Best])
			{
				Best = i;
			}
		}
		++Percents[Best];
		Remainders[Best] = -1.0f;
		++Sum;
	}

	bAudienceUsed = true;
	PlayOneShot(GetDefault<UMillionaireSettings>()->LifelineSound);
	return Percents;
}

FText UMillionaireGameSubsystem::UsePhoneFriend()
{
	if (bPhoneFriendUsed || !CanInteract())
	{
		return FText::GetEmpty();
	}

	const float Alpha = GetLevelAlpha();
	const TArray<int32> Visible = GetVisibleAnswers();
	const int32 Correct = CurrentQuestion.CorrectIndex;

	int32 Pick = Correct;
	const float CorrectChance = FMath::Lerp(MillionaireRules::PhoneCorrectEasy, MillionaireRules::PhoneCorrectHard, Alpha);
	if (FMath::FRand() >= CorrectChance)
	{
		TArray<int32> WrongVisible = Visible;
		WrongVisible.Remove(Correct);
		if (WrongVisible.Num() > 0)
		{
			Pick = WrongVisible[FMath::RandRange(0, WrongVisible.Num() - 1)];
		}
	}

	// Confidence falls with difficulty, with some noise; a wrong guess sounds less sure.
	float Confidence = (1.0f - Alpha) + FMath::FRandRange(-0.25f, 0.25f);
	if (Pick != Correct)
	{
		Confidence -= 0.2f;
	}

	const FString Answer = FString::Printf(TEXT("%s – %s"), MillionaireRules::AnswerLetters[Pick], *CurrentQuestion.Answers[Pick]);

	static const TCHAR* Sure[] =
	{
		TEXT("Ahoj! To je jednoduché, určite je to {0}. Som si úplne istý."),
		TEXT("Toto viem naisto! Správna odpoveď je {0}. Daj na mňa."),
	};
	static const TCHAR* Medium[] =
	{
		TEXT("Hmm, myslím si, že je to {0}. Nie som si úplne istý, ale tipoval by som to."),
		TEXT("Počkaj... Asi {0}. Tak na sedemdesiat percent."),
	};
	static const TCHAR* Unsure[] =
	{
		TEXT("Ťažká otázka... Možno {0}? Ale je to skôr tip, vôbec si nie som istý."),
		TEXT("Prepáč, toto neviem. Ak musím hádať, tak {0}, ale nespoliehaj sa na mňa."),
	};

	const TCHAR* Format = nullptr;
	if (Confidence > 0.66f)
	{
		Format = Sure[FMath::RandRange(0, UE_ARRAY_COUNT(Sure) - 1)];
	}
	else if (Confidence > 0.33f)
	{
		Format = Medium[FMath::RandRange(0, UE_ARRAY_COUNT(Medium) - 1)];
	}
	else
	{
		Format = Unsure[FMath::RandRange(0, UE_ARRAY_COUNT(Unsure) - 1)];
	}

	bPhoneFriendUsed = true;
	PlayOneShot(GetDefault<UMillionaireSettings>()->LifelineSound);
	return FText::FromString(FString::Format(Format, { Answer }));
}

// ==================================================================== Sound

void UMillionaireGameSubsystem::PlayMenuMusic()
{
	PlayMusic(GetDefault<UMillionaireSettings>()->MenuMusic);
}

void UMillionaireGameSubsystem::PlayMusic(const TSoftObjectPtr<USoundBase>& Sound)
{
	USoundBase* Loaded = Sound.IsNull() ? nullptr : Sound.LoadSynchronous();

	// The same track keeps playing (e.g. one background music for menu and game).
	if (Loaded != nullptr && IsValid(MusicComponent) && MusicComponent->Sound == Loaded && MusicComponent->IsPlaying())
	{
		return;
	}

	StopMusic();

	UWorld* World = GetGameInstance() ? GetGameInstance()->GetWorld() : nullptr;
	if (Loaded == nullptr || World == nullptr)
	{
		return;
	}

	const float Volume = GetDefault<UMillionaireSettings>()->MusicVolume;
	MusicComponent = UGameplayStatics::CreateSound2D(World, Loaded, Volume, 1.0f, 0.0f, nullptr, /*bPersistAcrossLevelTransition*/ true, /*bAutoDestroy*/ false);
	if (MusicComponent != nullptr)
	{
		MusicComponent->Play();
	}
}

void UMillionaireGameSubsystem::StopMusic()
{
	if (IsValid(MusicComponent))
	{
		MusicComponent->Stop();
		MusicComponent->DestroyComponent();
	}
	MusicComponent = nullptr;
}

UAudioComponent* UMillionaireGameSubsystem::PlayOneShot(const TSoftObjectPtr<USoundBase>& Sound)
{
	USoundBase* Loaded = Sound.IsNull() ? nullptr : Sound.LoadSynchronous();
	UWorld* World = GetGameInstance() ? GetGameInstance()->GetWorld() : nullptr;
	if (Loaded == nullptr || World == nullptr)
	{
		return nullptr;
	}

	return UGameplayStatics::SpawnSound2D(World, Loaded);
}

void UMillionaireGameSubsystem::StopTension()
{
	if (IsValid(TensionComponent))
	{
		TensionComponent->Stop();
	}
	TensionComponent = nullptr;
}

// ==================================================================== Best prize

void UMillionaireGameSubsystem::LoadBestPrize()
{
	BestPrize = 0;
	if (UGameplayStatics::DoesSaveGameExist(MillionaireRules::SaveSlot, 0))
	{
		if (const UMillionaireSaveGame* Save = Cast<UMillionaireSaveGame>(UGameplayStatics::LoadGameFromSlot(MillionaireRules::SaveSlot, 0)))
		{
			BestPrize = FMath::Max(0, Save->BestPrize);
		}
	}
}

void UMillionaireGameSubsystem::SaveBestPrize() const
{
	UMillionaireSaveGame* Save = Cast<UMillionaireSaveGame>(UGameplayStatics::CreateSaveGameObject(UMillionaireSaveGame::StaticClass()));
	if (Save == nullptr)
	{
		return;
	}
	Save->BestPrize = BestPrize;
	if (!UGameplayStatics::SaveGameToSlot(Save, MillionaireRules::SaveSlot, 0))
	{
		UE_LOG(LogMillionaire, Warning, TEXT("Could not save the best prize."));
	}
}
