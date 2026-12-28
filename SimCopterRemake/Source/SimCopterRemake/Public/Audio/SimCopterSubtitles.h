// Subtitles for the spoken clips in sound\english: the dispatcher, the pilot's megaphone, and the
// police and paramedic lines.
//
// REMAKE ADDITION, not a port: the original has no subtitles. The text lives in
// Config/VoiceSubtitles.json, keyed by WAV name, and is generated from the transcription
// spreadsheet by Tools/Subtitles/xlsx_to_json.py. A clip with no text simply shows nothing.

#pragma once

#include "CoreMinimal.h"

/** Who is talking. Decides the label, and each speaker owns at most one line on screen. */
enum class ESimCopterSubtitleSpeaker : uint8
{
	Dispatch,
	Megaphone,
	Paramedic,
	Police,
	Other,
};

/** WAV name -> spoken text. */
class SIMCOPTERREMAKE_API FSimCopterSubtitleTable
{
public:
	/** Replaces the table on success; leaves it alone and fills OutError on failure. */
	bool Parse(const FString& Json, FString& OutError);

	/** Case-insensitive, no extension. Null when the clip has no text. */
	const FString* Find(const FString& WavName) const;

	int32 Num() const { return Lines.Num(); }

	/** Config/VoiceSubtitles.json, loaded once. */
	static const FSimCopterSubtitleTable& Get();
	static FString GetConfigPath();

	/** The original's file-name families: D/DIS/L dispatch, MG_ megaphone, MDVC medic, POL police. */
	static ESimCopterSubtitleSpeaker GetSpeaker(const FString& WavName);
	static FText GetSpeakerLabel(ESimCopterSubtitleSpeaker Speaker);

private:
	/** Keyed by lowercase WAV name. */
	TMap<FString, FString> Lines;
};

/** The lines on screen right now. Free of Slate and of the clock so it can be tested. */
class SIMCOPTERREMAKE_API FSimCopterSubtitleTrack
{
public:
	struct FLine
	{
		ESimCopterSubtitleSpeaker Speaker = ESimCopterSubtitleSpeaker::Other;
		FString Text;
		double EndTime = 0.0;
	};

	/**
	 * A dispatch call is four clips of about 1.5 s back to back, so a line has to outlive its clip
	 * a little: this covers the gap to the next one and leaves the last readable.
	 */
	static constexpr double HoldSeconds = 0.75;

	/** Replaces whatever the same speaker was saying. Empty text is ignored. */
	void Show(ESimCopterSubtitleSpeaker Speaker, const FString& Text, double DurationSeconds, double Now);
	void Clear(ESimCopterSubtitleSpeaker Speaker);
	void Clear() { Lines.Reset(); }

	/** "Speaker: text", one line per speaker still talking, oldest first. Empty when silent. */
	FText GetText(double Now) const;

private:
	TArray<FLine> Lines;
};
