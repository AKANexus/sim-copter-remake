// Copyright Epic Games, Inc. All Rights Reserved.

#include "CoreMinimal.h"
#include "Engine/World.h"
#include "Ground/SimCopterCriminalCar.h"
#include "Ground/SimCopterGroundAgent.h"
#include "Ground/SimCopterTrafficSystemActor.h"
#include "Misc/AutomationTest.h"

using namespace SimCopterCriminalCar;

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FSimCopterCriminalCarTargetTest,
	"SimCopter.Crime.PursuitTargetFilter",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSimCopterCriminalCarTargetTest::RunTest(const FString& Parameters)
{
	// FUN_0049dab0: obj[0x14] == 0x11e || (obj[5] & 8).
	TestTrue(TEXT("The criminal car is a target by id alone"), IsPursuitTarget(CriminalCarMessageId, false));
	TestTrue(TEXT("Anything fleeing is a target whatever it is"), IsPursuitTarget(0x11d, true));
	TestFalse(TEXT("An ordinary car parked up is not"), IsPursuitTarget(0x11c, false));

	// FUN_004b9e40: the officer's state depends on what the car was doing.
	TestEqual(TEXT("No target deploys the plain officer"), GetOfficerPersonState(false, false), 8);
	TestEqual(TEXT("A burglar, moving or not, deploys the officer who chases on foot"),
		GetOfficerPersonState(true, false), 8);
	TestEqual(TEXT("An ambient Speeder deploys the 0xe officer"), GetOfficerPersonState(true, true), 0xe);
	TestEqual(TEXT("Every deployed officer uses retail behavior class 0xe"), OfficerBehaviorClass, 0xe);

	// FUN_004a6e60 / FUN_0049be50: the ambient Speeder is maintained independently of the
	// burglar mission and uses fixed frame/reward cadences.
	TestEqual(TEXT("The ambient Speeder pool is rechecked every 64 ticks"),
		SpeederDesignationFrameMask + 1u, 64u);
	TestEqual(TEXT("Waiting For Cops repeats every ten seconds"),
		SpeederWaitingRewardSeconds, 10.0f);

	// FUN_0049b000: octile - the larger axis plus half the smaller.
	TestEqual(TEXT("Same tile"), GetTileStepDistance(FIntPoint(10, 10), FIntPoint(10, 10)), 0);
	TestEqual(TEXT("Straight run of 4"), GetTileStepDistance(FIntPoint(10, 10), FIntPoint(14, 10)), 4);
	TestEqual(TEXT("Diagonal 4,4 is 4 + 2"), GetTileStepDistance(FIntPoint(10, 10), FIntPoint(14, 14)), 6);
	TestEqual(TEXT("3,1 is 3 + 0"), GetTileStepDistance(FIntPoint(10, 10), FIntPoint(13, 11)), 3);
	TestEqual(TEXT("The metric is symmetric"),
		GetTileStepDistance(FIntPoint(14, 11), FIntPoint(10, 10)),
		GetTileStepDistance(FIntPoint(10, 10), FIntPoint(14, 11)));

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FSimCopterCriminalCarSpotlightTest,
	"SimCopter.Crime.SpotlightMark",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSimCopterCriminalCarSpotlightTest::RunTest(const FString& Parameters)
{
	// FUN_004a01f0: +2 a tick, and it stops climbing at 10.
	int32 Mark = 0;
	for (int32 Tick = 0; Tick < 4; ++Tick)
	{
		Mark = AccumulateSpotlightMark(Mark, /*bLit=*/true, /*bSpotlightActive=*/true);
	}
	TestEqual(TEXT("Four lit ticks give 8"), Mark, 8);

	Mark = AccumulateSpotlightMark(Mark, true, true);
	TestEqual(TEXT("The fifth reaches the cap"), Mark, SpotlightMarkMax);
	Mark = AccumulateSpotlightMark(Mark, true, true);
	TestEqual(TEXT("...and it does not climb past it"), Mark, SpotlightMarkMax);

	// In the cone, out of the cone: the counter holds rather than decaying.
	TestEqual(TEXT("A tick out of the cone holds the mark"), AccumulateSpotlightMark(6, false, true), 6);

	// The light going out wipes it - the original's DAT_00503aa0 == 3 branch.
	TestEqual(TEXT("Switching the light off clears the mark"), AccumulateSpotlightMark(SpotlightMarkMax, true, false), 0);
	TestEqual(TEXT("...even for a car that was not lit anyway"), AccumulateSpotlightMark(4, false, false), 0);

	// The cone's ground radius widens with the beam's length.
	TestEqual(TEXT("Band 0 marks within 48 units"), GetSpotlightMarkRadiusOriginalUnits(0), 48.0f);
	TestEqual(TEXT("Band 1 within 72"), GetSpotlightMarkRadiusOriginalUnits(1), 72.0f);
	TestEqual(TEXT("Band 2 within 96"), GetSpotlightMarkRadiusOriginalUnits(2), 96.0f);
	TestEqual(TEXT("Band 3 is too far to mark anything"), GetSpotlightMarkRadiusOriginalUnits(3), 0.0f);
	TestEqual(TEXT("A missing band marks nothing"), GetSpotlightMarkRadiusOriginalUnits(INDEX_NONE), 0.0f);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FSimCopterCriminalCarSpeedTest,
	"SimCopter.Crime.SpeederSpeed",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSimCopterCriminalCarSpeedTest::RunTest(const FString& Parameters)
{
	constexpr float Tolerance = 0.001f;

	// FUN_0049d980. A car that is not fleeing is untouched.
	TestEqual(TEXT("An ordinary car keeps its speed"), GetFleeingSpeedMultiplier(false, 0, 1), 1.0f, Tolerance);
	TestEqual(TEXT("...even one that has somehow been marked"),
		GetFleeingSpeedMultiplier(false, SpotlightMarkMax, 0), 1.0f, Tolerance);

	// An unmarked Speeder runs flat out.
	TestEqual(TEXT("An unmarked Speeder runs at 1.75x"), GetFleeingSpeedMultiplier(true, 0, 1), 1.75f, Tolerance);

	// Marked, the beam drags it down - and the tighter the band the more it drags.
	const float Band0 = GetFleeingSpeedMultiplier(true, 2, 0);
	const float Band1 = GetFleeingSpeedMultiplier(true, 2, 1);
	const float Band2 = GetFleeingSpeedMultiplier(true, 2, 2);
	TestEqual(TEXT("Band 0 slows it to 1.054x"), Band0, 1.0542f, 0.001f);
	TestEqual(TEXT("Band 1 to 1.316x"), Band1, 1.3158f, 0.001f);
	TestEqual(TEXT("Band 2 to 1.522x"), Band2, 1.5217f, 0.001f);
	TestTrue(TEXT("A tighter beam always slows it more"), Band0 < Band1 && Band1 < Band2);
	TestTrue(TEXT("Any marked band beats running free"), Band2 < 1.75f);

	// Band 3 is out of the table, so a car marked at that range is not actually slowed.
	TestEqual(TEXT("Band 3 leaves the speeder at full speed"),
		GetFleeingSpeedMultiplier(true, SpotlightMarkMax, 3), 1.75f, Tolerance);

	// The relationship the whole chase depends on: even the fastest speeder running flat out has
	// to stay under the helicopter's own airspeed ceiling, or the player can never follow one and
	// the spotlight step is unreachable. The remake had this inverted while ambient cars ran at
	// 115 units/s instead of the authored 36..47.
	const float FastestSpeeder =
		static_cast<float>(RoadSpeedMaxUnitsPerSecond) * GetFleeingSpeedMultiplier(true, 0, INDEX_NONE);
	TestTrue(
		FString::Printf(TEXT("The fastest speeder (%.1f u/s) stays under the helicopter (%.1f u/s)"),
			FastestSpeeder, HelicopterTopSpeedUnitsPerSecond),
		FastestSpeeder < HelicopterTopSpeedUnitsPerSecond);

	// ...and once it is lit, the slowest marked speeder drops to roughly ordinary traffic speed,
	// which is what lets a police car close on it.
	const float SlowestMarked =
		static_cast<float>(RoadSpeedMinUnitsPerSecond) * GetFleeingSpeedMultiplier(true, 2, 0);
	TestTrue(
		FString::Printf(TEXT("A tightly lit speeder (%.1f u/s) is near ordinary traffic speed"), SlowestMarked),
		SlowestMarked < static_cast<float>(RoadSpeedMaxUnitsPerSecond));

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FSimCopterCriminalCarStopOrderTest,
	"SimCopter.Crime.PullOverOrder",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSimCopterCriminalCarStopOrderTest::RunTest(const FString& Parameters)
{
	// FUN_004b89a0's truth table. This is the heart of the pursuit: a police order only lands on
	// a car the player has already lit up.
	TestTrue(TEXT("A marked car pulls over for the police"),
		AcceptsStopOrder(EState::Cruising, 2, PoliceCarMessageId, false));
	TestFalse(TEXT("An unmarked cruising car ignores the police"),
		AcceptsStopOrder(EState::Cruising, 0, PoliceCarMessageId, false));

	// The police override beats the flags a self-stop would respect.
	TestTrue(TEXT("A marked car pulls over even while already decelerating"),
		AcceptsStopOrder(EState::Cruising, SpotlightMarkMax, PoliceCarMessageId, true));

	// Two states refuse outright, marked or not: the burglar is outside, or the car is leaving.
	TestFalse(TEXT("A car waiting for its burglar ignores the order"),
		AcceptsStopOrder(EState::BurglarOutside, SpotlightMarkMax, PoliceCarMessageId, false));
	TestFalse(TEXT("A leaving car ignores the order"),
		AcceptsStopOrder(EState::Leaving, SpotlightMarkMax, PoliceCarMessageId, false));

	// A non-police caller falls through to the plain state test, which only two states pass.
	TestTrue(TEXT("A car seeking its burglary stop stops for anyone"),
		AcceptsStopOrder(EState::SeekingBurglaryStop, 0, 0, false));
	TestTrue(TEXT("A car already pulling over accepts a repeat"),
		AcceptsStopOrder(EState::Stopping, 0, 0, false));
	TestFalse(TEXT("A cruising car does not stop for a non-police caller"),
		AcceptsStopOrder(EState::Cruising, 0, 0, false));
	TestFalse(TEXT("A fleeing car does not stop for a non-police caller"),
		AcceptsStopOrder(EState::Fleeing, 0, 0, false));
	TestFalse(TEXT("...and a car already stopping is not re-ordered"),
		AcceptsStopOrder(EState::SeekingBurglaryStop, 0, 0, true));

	// An unmarked fleeing car is exactly the case the player has to solve with the searchlight:
	// the police can reach it and still not be able to stop it.
	TestFalse(TEXT("An unmarked fleeing car cannot be stopped at all"),
		AcceptsStopOrder(EState::Fleeing, 0, PoliceCarMessageId, false));
	TestTrue(TEXT("...but one tick of searchlight is enough to make it stoppable"),
		AcceptsStopOrder(EState::Fleeing, SpotlightMarkStep, PoliceCarMessageId, false));

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FSimCopterCriminalCarChaseRangeTest,
	"SimCopter.Crime.ChaseRange",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSimCopterCriminalCarChaseRangeTest::RunTest(const FString& Parameters)
{
	// FUN_0049dad0: FUN_004beda0(1) around the police car, diagonals included.
	const FIntPoint Police(10, 82);
	TestTrue(TEXT("Same tile"), IsWithinChaseStopOrderRange(Police, Police));
	TestTrue(TEXT("Next tile along"), IsWithinChaseStopOrderRange(Police, FIntPoint(11, 82)));
	TestTrue(TEXT("Diagonal neighbour"), IsWithinChaseStopOrderRange(Police, FIntPoint(9, 81)));
	TestFalse(TEXT("Two tiles off is too far"), IsWithinChaseStopOrderRange(Police, FIntPoint(12, 82)));
	TestFalse(TEXT("Across the map is too far"), IsWithinChaseStopOrderRange(Police, FIntPoint(78, 70)));

	// Every tile an order can be given from is also close enough for the police car to halt.
	TestTrue(TEXT("A police car that gave the order halts there"),
		GetTileStepDistance(Police, FIntPoint(9, 81)) < ChaseHaltTileSteps);
	TestTrue(TEXT("A chasing car outpaces a lit getaway car"),
		ChaseSpeedMultiplier > GetBurglarSpeedMultiplier(EState::Fleeing, SpotlightMarkMax, 2));
	TestTrue(TEXT("...but not one that has lost the light"),
		ChaseSpeedMultiplier < GetBurglarSpeedMultiplier(EState::Fleeing, 0, 2));

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FSimCopterBurglarSpeedTest,
	"SimCopter.Crime.BurglarSpeed",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSimCopterBurglarSpeedTest::RunTest(const FString& Parameters)
{
	// FUN_004b89e0: only state 2 is faster than ordinary traffic.
	TestEqual(TEXT("Cruising is road speed"), GetBurglarSpeedMultiplier(EState::Cruising, 0, 0), 1.0f);
	TestEqual(TEXT("Looking for a stop is road speed"),
		GetBurglarSpeedMultiplier(EState::SeekingBurglaryStop, 0, 0), 1.0f);
	TestEqual(TEXT("Lit from band 0"), GetBurglarSpeedMultiplier(EState::Fleeing, 2, 0), 1.2048f, 0.001f);
	TestEqual(TEXT("Lit from band 1"), GetBurglarSpeedMultiplier(EState::Fleeing, 2, 1), 1.5038f, 0.001f);
	TestEqual(TEXT("Lit from band 2"), GetBurglarSpeedMultiplier(EState::Fleeing, 2, 2), 1.7391f, 0.001f);
	TestEqual(TEXT("Out of the light"), GetBurglarSpeedMultiplier(EState::Fleeing, 0, 0), 2.0f);

	// FUN_0049be50: the mark runs down once the light is off the car.
	TestEqual(TEXT("One tick takes one off"), FadeSpotlightMark(SpotlightMarkMax, 1), SpotlightMarkMax - 1);
	TestEqual(TEXT("Ten ticks clear a full mark"), FadeSpotlightMark(SpotlightMarkMax, 10), 0);
	TestEqual(TEXT("It stops at zero"), FadeSpotlightMark(1, 5), 0);
	TestEqual(TEXT("No tick, no fade"), FadeSpotlightMark(4, 0), 4);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FSimCopterPoliceChaseSpeedTest,
	"SimCopter.Crime.ChaseSpeed",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSimCopterPoliceChaseSpeedTest::RunTest(const FString& Parameters)
{
	const UWorld::InitializationValues Init = UWorld::InitializationValues()
		.AllowAudioPlayback(false).CreatePhysicsScene(false).CreateNavigation(false).CreateAISystem(false);
	UWorld* World = UWorld::CreateWorld(EWorldType::Game, false, NAME_None, nullptr, true, ERHIFeatureLevel::Num, &Init);
	ASimCopterTrafficSystemActor* Traffic = World->SpawnActor<ASimCopterTrafficSystemActor>();
	ASimCopterGroundAgent* Car = World->SpawnActor<ASimCopterGroundAgent>();
	Car->AgentKind = ESimCopterGroundAgentKind::Vehicle;
	Car->MovementSpeedCmPerSec = 400.0f;
	Car->SetMoveTarget(FVector(1000000.0f, 0.0f, 0.0f));

	auto& Fleet = Traffic->DispatchVehicles[static_cast<int32>(SimCopterDispatch::EService::Police)];
	Fleet.SetNum(1);
	Fleet[0].Agent = Car;
	Fleet[0].State = ESimCopterDispatchVehicleState::Chasing;
	Fleet[0].DestinationTile = FIntPoint(INDEX_NONE, INDEX_NONE);

	// A dispatched car is outside the traffic pool, so nothing resets its speed scale between
	// frames. Ten seconds of chase must hold 1.8x, not reach 1.8 to the power of the frame count.
	const float FrameSeconds = 1.0f / 60.0f;
	const auto Drive = [&]()
	{
		for (int32 Frame = 0; Frame < 600; ++Frame)
		{
			Traffic->UpdateOneDispatchVehicle(SimCopterDispatch::EService::Police, 0, FrameSeconds);
			Car->UpdateMovement(FrameSeconds);
		}
	};
	Drive();
	TestEqual(TEXT("A long chase holds 1.8x"),
		static_cast<float>(Car->GetCurrentVelocityCmPerSec().Size()), 400.0f * ChaseSpeedMultiplier, 1.0f);
	TestFalse(TEXT("The chasing car stays on the map"), Car->GetActorLocation().ContainsNaN());

	Fleet[0].State = ESimCopterDispatchVehicleState::Returning;
	Drive();
	TestEqual(TEXT("A recalled car drops back to its road speed"),
		static_cast<float>(Car->GetCurrentVelocityCmPerSec().Size()), 400.0f, 1.0f);

	World->DestroyWorld(false);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FSimCopterCriminalCarBurglarAboardTest,
	"SimCopter.Crime.BurglarAboard",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSimCopterCriminalCarBurglarAboardTest::RunTest(const FString& Parameters)
{
	// The officer waits through all of these...
	TestTrue(TEXT("Driving"), IsBurglarAboard(EState::Cruising, EDoorPhase::None, false));
	TestTrue(TEXT("Pulling over"), IsBurglarAboard(EState::Stopping, EDoorPhase::None, false));
	TestTrue(TEXT("Door opening"), IsBurglarAboard(EState::Stopping, EDoorPhase::OpeningForBurglary, false));
	TestTrue(TEXT("Just back"), IsBurglarAboard(EState::BurglarOutside, EDoorPhase::None, true));
	TestTrue(TEXT("Back, door closing"),
		IsBurglarAboard(EState::BurglarOutside, EDoorPhase::ClosingForReturn, true));

	// ...and gets out for these.
	TestFalse(TEXT("Out, door closing behind them"),
		IsBurglarAboard(EState::Stopping, EDoorPhase::ClosingForBurglary, false));
	TestFalse(TEXT("On foot"), IsBurglarAboard(EState::BurglarOutside, EDoorPhase::None, false));

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FSimCopterChaseArrivalTest,
	"SimCopter.Crime.ChaseArrival",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSimCopterChaseArrivalTest::RunTest(const FString& Parameters)
{
	TestFalse(TEXT("Never parks for a car still driving"), MayChaseArrive(true, false, false));
	TestFalse(TEXT("...even with a criminal on foot nearby"), MayChaseArrive(true, false, true));
	TestTrue(TEXT("Parks once its target is halting"), MayChaseArrive(true, true, false));
	TestFalse(TEXT("Keeps following the light with nobody there"), MayChaseArrive(false, false, false));
	TestTrue(TEXT("Lets the officer out for a criminal on foot"), MayChaseArrive(false, false, true));
	return true;
}
