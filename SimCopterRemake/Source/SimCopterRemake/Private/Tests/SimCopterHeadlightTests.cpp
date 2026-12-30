// Copyright Epic Games, Inc. All Rights Reserved.

#include "City/SimCopterDayNight.h"
#include "City/SimCopterDayNightFog.h"
#include "CoreMinimal.h"
#include "Ground/SimCopterGroundAgent.h"
#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FSimCopterHeadlightHoursTest,
	"SimCopter.Traffic.HeadlightHours",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSimCopterHeadlightHoursTest::RunTest(const FString& Parameters)
{
	// The same call USimCopterDayNightSubsystem::Refresh makes.
	const auto ScaleAtHour = [](const float Hour)
	{
		return ASimCopterGroundAgent::ComputeHeadlightIntensityScale(SimCopterDayNightFog::ComputeNightAlpha(
			Hour,
			SimCopterDayNight::DefaultSunriseHour,
			SimCopterDayNight::DefaultSunsetHour,
			SimCopterDayNight::DefaultFadeDurationHours,
			SimCopterDayNightFog::DefaultDayLengthHours,
			/*bSmoothFade=*/true));
	};

	// FUN_004a03a0: the beam cards are hidden by day and shown at night.
	for (float Hour = 7.0f; Hour <= 18.0f; Hour += 0.5f)
	{
		TestEqual(FString::Printf(TEXT("Headlights are off at %.1f"), Hour), ScaleAtHour(Hour), 0.0f);
	}
	for (const float Hour : {19.0f, 22.0f, 0.0f, 3.0f, 6.0f})
	{
		TestEqual(FString::Printf(TEXT("Headlights are full at %.1f"), Hour), ScaleAtHour(Hour), 1.0f);
	}

	TestEqual(TEXT("Halfway through sunset they are at half"), ScaleAtHour(18.5f), 0.5f);
	TestEqual(TEXT("Halfway through sunrise they are at half"), ScaleAtHour(6.5f), 0.5f);

	return true;
}
