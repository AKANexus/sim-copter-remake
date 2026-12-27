#include "Audio/SimCopterSubtitles.h"

#include "Dom/JsonObject.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"

#define LOCTEXT_NAMESPACE "SimCopterSubtitles"

DEFINE_LOG_CATEGORY_STATIC(LogSimCopterSubtitles, Log, All);

bool FSimCopterSubtitleTable::Parse(const FString& Json, FString& OutError)
{
	TSharedPtr<FJsonObject> Root;
	const TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(Json);
	if (!FJsonSerializer::Deserialize(Reader, Root) || !Root.IsValid())
	{
		OutError = TEXT("not a JSON object");
		return false;
	}

	const TSharedPtr<FJsonObject>* LinesObject = nullptr;
	if (!Root->TryGetObjectField(TEXT("lines"), LinesObject))
	{
		OutError = TEXT("missing the 'lines' object");
		return false;
	}

	TMap<FString, FString> Parsed;
	for (const auto& Entry : (*LinesObject)->Values)
	{
		const FString Name(*Entry.Key);
		FString Text;
		if (!Entry.Value.IsValid() || !Entry.Value->TryGetString(Text))
		{
			OutError = FString::Printf(TEXT("'%s' is not a string"), *Name);
			return false;
		}
		Text.TrimStartAndEndInline();
		if (!Text.IsEmpty())
		{
			Parsed.Add(Name.ToLower(), Text);
		}
	}

	Lines = MoveTemp(Parsed);
	OutError.Reset();
	return true;
}

const FString* FSimCopterSubtitleTable::Find(const FString& WavName) const
{
	return Lines.Find(WavName.ToLower());
}

FString FSimCopterSubtitleTable::GetConfigPath()
{
	return FPaths::Combine(FPaths::ProjectDir(), TEXT("Config/VoiceSubtitles.json"));
}

const FSimCopterSubtitleTable& FSimCopterSubtitleTable::Get()
{
	static const FSimCopterSubtitleTable Table = []
	{
		FSimCopterSubtitleTable Result;
		FString Json, Error;
		const FString Path = GetConfigPath();
		if (!FFileHelper::LoadFileToString(Json, *Path))
		{
			UE_LOG(LogSimCopterSubtitles, Warning, TEXT("No subtitles: '%s' could not be read."), *Path);
		}
		else if (!Result.Parse(Json, Error))
		{
			UE_LOG(LogSimCopterSubtitles, Warning, TEXT("No subtitles: '%s' ignored, %s."), *Path, *Error);
		}
		return Result;
	}();
	return Table;
}

ESimCopterSubtitleSpeaker FSimCopterSubtitleTable::GetSpeaker(const FString& WavName)
{
	const auto IsNumbered = [&WavName](const TCHAR* Prefix)
	{
		const int32 Length = FCString::Strlen(Prefix);
		return WavName.StartsWith(Prefix, ESearchCase::IgnoreCase)
			&& WavName.Len() > Length
			&& FChar::IsDigit(WavName[Length]);
	};

	// The digit matters: the root folder has DOUSE, DIVE1 and LASER, which are not dispatch lines.
	if (IsNumbered(TEXT("D")) || IsNumbered(TEXT("DIS")) || IsNumbered(TEXT("L")))
	{
		return ESimCopterSubtitleSpeaker::Dispatch;
	}
	if (IsNumbered(TEXT("MG_")))
	{
		return ESimCopterSubtitleSpeaker::Megaphone;
	}
	if (IsNumbered(TEXT("MDVC")))
	{
		return ESimCopterSubtitleSpeaker::Paramedic;
	}
	if (IsNumbered(TEXT("POL")))
	{
		return ESimCopterSubtitleSpeaker::Police;
	}
	return ESimCopterSubtitleSpeaker::Other;
}

FText FSimCopterSubtitleTable::GetSpeakerLabel(const ESimCopterSubtitleSpeaker Speaker)
{
	switch (Speaker)
	{
	case ESimCopterSubtitleSpeaker::Dispatch:  return LOCTEXT("Dispatch", "Dispatch");
	case ESimCopterSubtitleSpeaker::Megaphone: return LOCTEXT("Megaphone", "Megaphone");
	case ESimCopterSubtitleSpeaker::Paramedic: return LOCTEXT("Paramedic", "Paramedic");
	case ESimCopterSubtitleSpeaker::Police:    return LOCTEXT("Police", "Police");
	default:                                   return FText::GetEmpty();
	}
}

void FSimCopterSubtitleTrack::Show(
	const ESimCopterSubtitleSpeaker Speaker,
	const FString& Text,
	const double DurationSeconds,
	const double Now)
{
	if (Text.IsEmpty())
	{
		return;
	}
	Lines.RemoveAll([Speaker, Now](const FLine& Line)
	{
		return Line.Speaker == Speaker || Now >= Line.EndTime;
	});
	Lines.Add(FLine{ Speaker, Text, Now + FMath::Max(DurationSeconds, 0.0) + HoldSeconds });
}

void FSimCopterSubtitleTrack::Clear(const ESimCopterSubtitleSpeaker Speaker)
{
	Lines.RemoveAll([Speaker](const FLine& Line) { return Line.Speaker == Speaker; });
}

FText FSimCopterSubtitleTrack::GetText(const double Now) const
{
	FString Result;
	for (const FLine& Line : Lines)
	{
		if (Now >= Line.EndTime)
		{
			continue;
		}
		if (!Result.IsEmpty())
		{
			Result += TEXT("\n");
		}
		const FText Label = FSimCopterSubtitleTable::GetSpeakerLabel(Line.Speaker);
		if (!Label.IsEmpty())
		{
			Result += Label.ToString() + TEXT(": ");
		}
		Result += Line.Text;
	}
	return FText::FromString(Result);
}

#undef LOCTEXT_NAMESPACE
