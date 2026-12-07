#include "QuestionDatabase.h"
#include "Zadanie3.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"

FString UQuestionDatabase::GetDefaultQuestionsPath()
{
	return FPaths::Combine(FPaths::ProjectContentDir(), TEXT("Data"), TEXT("Questions.json"));
}

bool UQuestionDatabase::LoadFromFile(const FString& FilePath)
{
	Questions.Reset();
	LoadError = FText::GetEmpty();

	FString JsonText;
	if (!FFileHelper::LoadFileToString(JsonText, *FilePath))
	{
		UE_LOG(LogMillionaire, Error, TEXT("Questions file not found or unreadable: %s"), *FilePath);
		LoadError = FText::FromString(TEXT("Nepodarilo sa nájsť súbor s otázkami (Data/Questions.json)."));
		return false;
	}

	TSharedPtr<FJsonObject> Root;
	const TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(JsonText);
	if (!FJsonSerializer::Deserialize(Reader, Root) || !Root.IsValid())
	{
		UE_LOG(LogMillionaire, Error, TEXT("Questions file is not valid JSON: %s (%s)"), *FilePath, *Reader->GetErrorMessage());
		LoadError = FText::FromString(TEXT("Súbor s otázkami je poškodený (neplatný JSON)."));
		return false;
	}

	const TArray<TSharedPtr<FJsonValue>>* Entries = nullptr;
	if (!Root->TryGetArrayField(TEXT("questions"), Entries) || Entries == nullptr)
	{
		UE_LOG(LogMillionaire, Error, TEXT("Questions file has no \"questions\" array: %s"), *FilePath);
		LoadError = FText::FromString(TEXT("Súbor s otázkami neobsahuje pole \"questions\"."));
		return false;
	}

	TSet<int32> SeenIds;
	for (int32 Index = 0; Index < Entries->Num(); ++Index)
	{
		const TSharedPtr<FJsonObject>* Obj = nullptr;
		if (!(*Entries)[Index].IsValid() || !(*Entries)[Index]->TryGetObject(Obj) || Obj == nullptr)
		{
			UE_LOG(LogMillionaire, Warning, TEXT("Question entry #%d is not a JSON object, skipped."), Index);
			continue;
		}

		FMillionaireQuestion Question;
		if (!ParseQuestion(*Obj, Index, Question))
		{
			continue;
		}

		if (SeenIds.Contains(Question.Id))
		{
			UE_LOG(LogMillionaire, Warning, TEXT("Question entry #%d: duplicate id %d, skipped."), Index, Question.Id);
			continue;
		}

		SeenIds.Add(Question.Id);
		Questions.Add(MoveTemp(Question));
	}

	if (Questions.Num() == 0)
	{
		UE_LOG(LogMillionaire, Error, TEXT("Questions file contains no valid question: %s"), *FilePath);
		LoadError = FText::FromString(TEXT("Súbor s otázkami neobsahuje žiadnu platnú otázku."));
		return false;
	}

	for (int32 Difficulty = MinDifficulty; Difficulty <= MaxDifficulty; ++Difficulty)
	{
		const int32 Count = Questions.FilterByPredicate([Difficulty](const FMillionaireQuestion& Q) { return Q.Difficulty == Difficulty; }).Num();
		if (Count == 0)
		{
			UE_LOG(LogMillionaire, Warning, TEXT("No question with difficulty %d, a lower difficulty will be used instead."), Difficulty);
		}
	}

	UE_LOG(LogMillionaire, Log, TEXT("Loaded %d valid questions (of %d entries) from %s"), Questions.Num(), Entries->Num(), *FilePath);
	return true;
}

bool UQuestionDatabase::ParseQuestion(const TSharedPtr<FJsonObject>& Obj, int32 EntryIndex, FMillionaireQuestion& Out) const
{
	int32 Id = 0;
	if (!Obj->TryGetNumberField(TEXT("id"), Id))
	{
		UE_LOG(LogMillionaire, Warning, TEXT("Question entry #%d: missing or invalid \"id\", skipped."), EntryIndex);
		return false;
	}

	int32 Difficulty = 0;
	if (!Obj->TryGetNumberField(TEXT("difficulty"), Difficulty) || Difficulty < MinDifficulty || Difficulty > MaxDifficulty)
	{
		UE_LOG(LogMillionaire, Warning, TEXT("Question id %d: \"difficulty\" must be %d..%d, skipped."), Id, MinDifficulty, MaxDifficulty);
		return false;
	}

	FString QuestionText;
	if (!Obj->TryGetStringField(TEXT("question"), QuestionText) || QuestionText.TrimStartAndEnd().IsEmpty())
	{
		UE_LOG(LogMillionaire, Warning, TEXT("Question id %d: missing or empty \"question\", skipped."), Id);
		return false;
	}

	TArray<FString> Answers;
	if (!Obj->TryGetStringArrayField(TEXT("answers"), Answers) || Answers.Num() != 4)
	{
		UE_LOG(LogMillionaire, Warning, TEXT("Question id %d: \"answers\" must be an array of exactly 4 strings, skipped."), Id);
		return false;
	}

	for (const FString& Answer : Answers)
	{
		if (Answer.TrimStartAndEnd().IsEmpty())
		{
			UE_LOG(LogMillionaire, Warning, TEXT("Question id %d: an answer is empty, skipped."), Id);
			return false;
		}
	}

	int32 Correct = -1;
	if (!Obj->TryGetNumberField(TEXT("correct"), Correct) || Correct < 0 || Correct > 3)
	{
		UE_LOG(LogMillionaire, Warning, TEXT("Question id %d: \"correct\" must be 0..3, skipped."), Id);
		return false;
	}

	Out.Id = Id;
	Out.Difficulty = Difficulty;
	Obj->TryGetStringField(TEXT("category"), Out.Category);
	Out.Question = QuestionText;
	Out.Answers = MoveTemp(Answers);
	Out.CorrectIndex = Correct;
	return true;
}

bool UQuestionDatabase::PickFromDifficulty(int32 Difficulty, const TSet<int32>& UsedIds, FMillionaireQuestion& OutQuestion) const
{
	TArray<const FMillionaireQuestion*> Candidates;
	for (const FMillionaireQuestion& Q : Questions)
	{
		if (Q.Difficulty == Difficulty && !UsedIds.Contains(Q.Id))
		{
			Candidates.Add(&Q);
		}
	}

	if (Candidates.Num() == 0)
	{
		return false;
	}

	OutQuestion = *Candidates[FMath::RandRange(0, Candidates.Num() - 1)];
	return true;
}

bool UQuestionDatabase::PickQuestion(int32 Difficulty, const TSet<int32>& UsedIds, FMillionaireQuestion& OutQuestion) const
{
	Difficulty = FMath::Clamp(Difficulty, MinDifficulty, MaxDifficulty);

	// Spec: nearest lower difficulty first.
	for (int32 D = Difficulty; D >= MinDifficulty; --D)
	{
		if (PickFromDifficulty(D, UsedIds, OutQuestion))
		{
			if (D != Difficulty)
			{
				UE_LOG(LogMillionaire, Warning, TEXT("No unused question with difficulty %d, used difficulty %d instead."), Difficulty, D);
			}
			return true;
		}
	}

	// Last resort so the game can continue: nearest higher difficulty.
	for (int32 D = Difficulty + 1; D <= MaxDifficulty; ++D)
	{
		if (PickFromDifficulty(D, UsedIds, OutQuestion))
		{
			UE_LOG(LogMillionaire, Warning, TEXT("No unused question with difficulty <= %d, used difficulty %d instead."), Difficulty, D);
			return true;
		}
	}

	UE_LOG(LogMillionaire, Error, TEXT("No unused question left for difficulty %d."), Difficulty);
	return false;
}
