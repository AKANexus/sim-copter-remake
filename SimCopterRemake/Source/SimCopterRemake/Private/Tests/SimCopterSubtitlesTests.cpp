// The subtitle table and the on-screen track. Neither needs audio or a viewport.

#if WITH_DEV_AUTOMATION_TESTS

#include "Audio/SimCopterSoundTable.h"
#include "Audio/SimCopterSubtitles.h"
#include "Misc/AutomationTest.h"
#include "Misc/FileHelper.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FSimCopterSubtitlesParseTest,
	"SimCopter.Subtitles.Parse",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSimCopterSubtitlesParseTest::RunTest(const FString& Parameters)
{
	FSimCopterSubtitleTable Table;
	FString Error;
	TestTrue(TEXT("Valid table parses"), Table.Parse(
		TEXT("{\"lines\":{\"d1000\":\" Alert. \",\"MG_00_00\":\"Move along.\",\"pol1\":\"  \"}}"), Error));
	TestEqual(TEXT("A blank line is not an entry"), Table.Num(), 2);

	const FString* Line = Table.Find(TEXT("D1000"));
	TestTrue(TEXT("Lookup ignores case"), Line != nullptr && *Line == TEXT("Alert."));
	TestTrue(TEXT("Keys ignore case"), Table.Find(TEXT("mg_00_00")) != nullptr);
	TestTrue(TEXT("A clip with no text has no subtitle"), Table.Find(TEXT("pol1")) == nullptr);

	TestFalse(TEXT("Broken JSON is refused"), Table.Parse(TEXT("{"), Error));
	TestFalse(TEXT("Missing 'lines' is refused"), Table.Parse(TEXT("{}"), Error));
	TestFalse(TEXT("A non-string line is refused"), Table.Parse(TEXT("{\"lines\":{\"d1000\":[]}}"), Error));
	TestEqual(TEXT("A refused table keeps the previous lines"), Table.Num(), 2);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FSimCopterSubtitlesSpeakerTest,
	"SimCopter.Subtitles.Speaker",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSimCopterSubtitlesSpeakerTest::RunTest(const FString& Parameters)
{
	const auto Is = [](const TCHAR* Wav, const ESimCopterSubtitleSpeaker Speaker)
	{
		return FSimCopterSubtitleTable::GetSpeaker(Wav) == Speaker;
	};
	TestTrue(TEXT("D1000"), Is(TEXT("D1000"), ESimCopterSubtitleSpeaker::Dispatch));
	TestTrue(TEXT("dis053"), Is(TEXT("dis053"), ESimCopterSubtitleSpeaker::Dispatch));
	TestTrue(TEXT("L001"), Is(TEXT("L001"), ESimCopterSubtitleSpeaker::Dispatch));
	TestTrue(TEXT("mg_04_09"), Is(TEXT("mg_04_09"), ESimCopterSubtitleSpeaker::Megaphone));
	TestTrue(TEXT("mdvc1"), Is(TEXT("mdvc1"), ESimCopterSubtitleSpeaker::Paramedic));
	TestTrue(TEXT("pol6"), Is(TEXT("pol6"), ESimCopterSubtitleSpeaker::Police));
	TestTrue(TEXT("DOUSE is an effect"), Is(TEXT("DOUSE"), ESimCopterSubtitleSpeaker::Other));
	TestTrue(TEXT("LASER is an effect"), Is(TEXT("LASER"), ESimCopterSubtitleSpeaker::Other));
	TestTrue(TEXT("POLICESI is a siren"), Is(TEXT("POLICESI"), ESimCopterSubtitleSpeaker::Other));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FSimCopterSubtitlesTrackTest,
	"SimCopter.Subtitles.Track",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSimCopterSubtitlesTrackTest::RunTest(const FString& Parameters)
{
	using ESpeaker = ESimCopterSubtitleSpeaker;
	constexpr double Hold = FSimCopterSubtitleTrack::HoldSeconds;

	FSimCopterSubtitleTrack Track;
	TestTrue(TEXT("Silent at first"), Track.GetText(0.0).IsEmpty());

	Track.Show(ESpeaker::Dispatch, TEXT("One."), 2.0, 10.0);
	TestEqual(TEXT("Shown while the clip plays"), Track.GetText(11.0).ToString(), FString(TEXT("Dispatch: One.")));
	TestFalse(TEXT("Held a little past the clip"), Track.GetText(12.0 + Hold * 0.5).IsEmpty());
	TestTrue(TEXT("Then gone"), Track.GetText(12.0 + Hold).IsEmpty());

	Track.Show(ESpeaker::Dispatch, TEXT("Two."), 2.0, 12.0);
	TestEqual(TEXT("The next clip replaces the held line"), Track.GetText(12.1).ToString(), FString(TEXT("Dispatch: Two.")));

	Track.Show(ESpeaker::Megaphone, TEXT("Move."), 1.0, 12.5);
	TestEqual(TEXT("Two speakers share the screen"), Track.GetText(12.6).ToString(),
		FString(TEXT("Dispatch: Two.\nMegaphone: Move.")));

	Track.Clear(ESpeaker::Dispatch);
	TestEqual(TEXT("Clearing one speaker leaves the other"), Track.GetText(12.6).ToString(), FString(TEXT("Megaphone: Move.")));
	Track.Clear();
	TestTrue(TEXT("Clearing all silences it"), Track.GetText(12.6).IsEmpty());

	Track.Show(ESpeaker::Police, FString(), 1.0, 20.0);
	TestTrue(TEXT("Empty text shows nothing"), Track.GetText(20.1).IsEmpty());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FSimCopterSubtitlesShippedTableTest,
	"SimCopter.Subtitles.ShippedTable",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSimCopterSubtitlesShippedTableTest::RunTest(const FString& Parameters)
{
	FString Json, Error;
	FSimCopterSubtitleTable Table;
	TestTrue(TEXT("Config/VoiceSubtitles.json is readable"),
		FFileHelper::LoadFileToString(Json, *FSimCopterSubtitleTable::GetConfigPath()));
	TestTrue(TEXT("Config/VoiceSubtitles.json parses"), Table.Parse(Json, Error));

	// Every dispatcher line the game can queue has to have text, or a call shows with a hole in it.
	for (const SimCopterSound::FSoundSlot& Slot : SimCopterSound::GetSlotTable())
	{
		if (FSimCopterSubtitleTable::GetSpeaker(Slot.Wav) == ESimCopterSubtitleSpeaker::Dispatch)
		{
			TestTrue(*FString::Printf(TEXT("%s has a subtitle"), Slot.Wav), Table.Find(Slot.Wav) != nullptr);
		}
	}
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
