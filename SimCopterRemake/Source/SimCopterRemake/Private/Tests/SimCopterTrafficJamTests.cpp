// Copyright Epic Games, Inc. All Rights Reserved.

#include "CoreMinimal.h"
#include "Ground/SimCopterTrafficJam.h"
#include "Misc/AutomationTest.h"

using namespace SimCopterTrafficJam;

namespace
{
// The remake's tile and vehicle capsule, which is what the queue's numbers land on in the game:
// ASimCopterTrafficSystemActor::TileSize 400 over 64 original units, and the 135 cm vehicle capsule
// through SimCopterGroundAgent's 0.25 PopulationWorldScale.
constexpr float CmPerOriginalUnit = 400.0f / 64.0f;
constexpr float VehicleRadiusCm = 135.0f * 0.25f;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FSimCopterTrafficJamBlockerTest,
	"SimCopter.Traffic.JamBlockerDirection",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSimCopterTrafficJamBlockerTest::RunTest(const FString& Parameters)
{
	// FUN_0049ee30 scales the blocking radius by (1 + dot) / 2.
	TestEqual(TEXT("A car on my heading imposes its whole radius"), GetHeadingBlockScale(1.0f), 1.0f);
	TestEqual(TEXT("One crossing perpendicular imposes half of it"), GetHeadingBlockScale(0.0f), 0.5f);
	TestEqual(TEXT("One coming the other way imposes none"), GetHeadingBlockScale(-1.0f), 0.0f);
	TestEqual(TEXT("The scale never goes negative"), GetHeadingBlockScale(-4.0f), 0.0f);

	// ...and the forward probe additionally wants dot >= 0x8000 + 0x2666 * veh[0x127].
	TestTrue(TEXT("Dead ahead, same way: a blocker"), IsSameDirectionBlocker(1.0f, 0));
	TestTrue(TEXT("Exactly 60 degrees off is still a blocker"), IsSameDirectionBlocker(0.5f, 0));
	TestFalse(TEXT("Just outside the cone is not"), IsSameDirectionBlocker(0.49f, 0));
	TestFalse(TEXT("Crossing traffic is not"), IsSameDirectionBlocker(0.0f, 0));

	// This is the property the whole two-way street rests on: a queue down one side must never take
	// the cars coming the other way as blockers, or one jam stops the entire road.
	TestFalse(TEXT("Oncoming traffic is never a blocker"), IsSameDirectionBlocker(-1.0f, 0));

	// veh+0x127: the longer a car has been yielding the stricter it gets about what counts.
	TestTrue(TEXT("Ticket 0 accepts a 60 degree blocker"), IsSameDirectionBlocker(0.5f, 0));
	TestFalse(TEXT("Ticket 1 no longer does"), IsSameDirectionBlocker(0.5f, 1));
	TestTrue(TEXT("Ticket 1 wants 0.65"), IsSameDirectionBlocker(0.65f, 1));
	TestTrue(TEXT("A negative ticket is treated as none"), IsSameDirectionBlocker(0.5f, -3));

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FSimCopterTrafficJamSpacingTest,
	"SimCopter.Traffic.JamQueueSpacing",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSimCopterTrafficJamSpacingTest::RunTest(const FString& Parameters)
{
	// FUN_0049ee30's probe is pos + heading * (radius + 5 units), tested against the leader's own
	// radius, so the resting centre-to-centre gap is both radii plus five units.
	const float HoldCm = GetQueueHoldDistanceCm(VehicleRadiusCm, VehicleRadiusCm, CmPerOriginalUnit);
	TestEqual(TEXT("Two stock cars hold both radii plus five units apart"), HoldCm, 33.75f + 33.75f + 31.25f);

	// The rendered car body is ~70 cm long (a 100 cm cube at the vehicle proxy's 2.8 x 0.25 scale),
	// so the original's own spacing is already wide enough that a queue does not visibly interpenetrate.
	TestTrue(TEXT("...which clears the rendered body length"), HoldCm > 70.0f);

	TestEqual(
		TEXT("A zero unit scale degrades to bumper to bumper rather than negative"),
		GetQueueHoldDistanceCm(VehicleRadiusCm, VehicleRadiusCm, 0.0f),
		67.5f);

	// The speed ramp: stopped at the hold distance, stopped inside it, moving outside it.
	constexpr float SlowCm = 300.0f;
	TestEqual(TEXT("At the hold distance the car is stopped"), GetQueueSpeedScale(HoldCm, HoldCm, SlowCm), 0.0f);
	TestEqual(TEXT("Inside it too - never a creep"), GetQueueSpeedScale(HoldCm * 0.5f, HoldCm, SlowCm), 0.0f);
	TestEqual(TEXT("Nose to nose is still a full stop"), GetQueueSpeedScale(0.0f, HoldCm, SlowCm), 0.0f);
	TestEqual(TEXT("Beyond the band the car runs at full speed"), GetQueueSpeedScale(HoldCm + SlowCm, HoldCm, SlowCm), 1.0f);
	TestEqual(TEXT("...and stays there further out"), GetQueueSpeedScale(HoldCm + SlowCm * 4.0f, HoldCm, SlowCm), 1.0f);

	// Monotonic across the band, and biased low: a car that only starts braking at the end of the
	// band coasts into the back of the queue, which is how the pile-up looked.
	float Previous = -1.0f;
	for (int32 Step = 0; Step <= 10; ++Step)
	{
		const float Distance = HoldCm + SlowCm * (static_cast<float>(Step) / 10.0f);
		const float Scale = GetQueueSpeedScale(Distance, HoldCm, SlowCm);
		TestTrue(TEXT("The approach ramp never falls as the gap opens"), Scale >= Previous);
		Previous = Scale;
	}
	TestTrue(
		TEXT("Halfway through the band the car is already well under half speed"),
		GetQueueSpeedScale(HoldCm + SlowCm * 0.5f, HoldCm, SlowCm) < 0.3f);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FSimCopterTrafficJamHornTest,
	"SimCopter.Traffic.JamHornThresholds",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSimCopterTrafficJamHornTest::RunTest(const FString& Parameters)
{
	// veh+0xaf in 16.16 seconds against DAT_005039a0's frame delta: 0x50000 and 0x140001.
	TestEqual(TEXT("The horn opens at five seconds held"), HornHeldSeconds, 5.0f);
	TestEqual(TEXT("The reroute / jam roll waits twenty"), RerouteHeldSeconds, 20.0f);

	// FUN_0049be50's two rolls: rand() & 0xf on the jam flag's own branch, rand() & 0x3f otherwise.
	TestEqual(TEXT("A jammed car honks one update in sixteen"), JammedHornOneIn, 16);
	TestEqual(TEXT("A merely held one, one in sixty-four"), HeldHornOneIn, 64);
	TestTrue(TEXT("The jammed car is the noisier of the two"), JammedHornOneIn < HeldHornOneIn);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FSimCopterTrafficPeopleBlockingTest,
	"SimCopter.Traffic.PeopleBlocking",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSimCopterTrafficPeopleBlockingTest::RunTest(const FString& Parameters)
{
	// A person's 32 cm capsule through the same 0.25 scale.
	constexpr float PersonRadiusCm = 8.0f;

	// FUN_0049ee30: the probe is my radius + 5 units ahead, against the person's radius + 2 units.
	TestEqual(
		TEXT("A car stops both radii plus seven units from somebody"),
		GetPersonHoldDistanceCm(VehicleRadiusCm, PersonRadiusCm, CmPerOriginalUnit),
		33.75f + 8.0f + 43.75f);

	const float HalfWidth = GetPersonBlockHalfWidthCm(16.0f, PersonRadiusCm, CmPerOriginalUnit);
	TestTrue(TEXT("Nobody the bodywork would hit is outside the width"), HalfWidth >= 16.0f + PersonRadiusCm);
	// The lane is 0.20 of a tile from the centre line and the pavement 0.34.
	TestTrue(TEXT("Somebody on the pavement beside the lane is not in the road"), HalfWidth < 400.0f * (0.34f - 0.20f));

	// East for one tile, then a right-angle turn north.
	const FVector2D Path[] = { FVector2D(0.0, 0.0), FVector2D(400.0, 0.0), FVector2D(400.0, 400.0) };
	TestEqual(TEXT("Straight ahead"), GetDistanceAlongPathCm(Path, FVector2D(150.0, 10.0), HalfWidth), 150.0f, 0.01f);
	TestEqual(TEXT("Round the corner"), GetDistanceAlongPathCm(Path, FVector2D(390.0, 100.0), HalfWidth), 500.0f, 0.01f);
	TestTrue(TEXT("Straight on past the corner is not where the car is going"), GetDistanceAlongPathCm(Path, FVector2D(500.0, 0.0), HalfWidth) < 0.0f);
	TestTrue(TEXT("Behind the car"), GetDistanceAlongPathCm(Path, FVector2D(-20.0, 0.0), HalfWidth) < 0.0f);
	TestTrue(TEXT("On the pavement"), GetDistanceAlongPathCm(Path, FVector2D(150.0, 56.0), HalfWidth) < 0.0f);

	TestEqual(TEXT("At the stopping point the car is stopped"), GetStoppingSpeedScale(0.0f, 200.0f), 0.0f);
	TestEqual(TEXT("Past it too"), GetStoppingSpeedScale(-50.0f, 200.0f), 0.0f);
	TestEqual(TEXT("With the whole distance left it keeps its speed"), GetStoppingSpeedScale(200.0f, 200.0f), 1.0f);
	TestEqual(TEXT("A quarter of the distance leaves half the speed"), GetStoppingSpeedScale(50.0f, 200.0f), 0.5f, 0.001f);

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FSimCopterTrafficCarBlockingTest,
	"SimCopter.Traffic.CarBlocking",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSimCopterTrafficCarBlockingTest::RunTest(const FString& Parameters)
{
	constexpr float RadiiSum = 2.0f * VehicleRadiusCm;
	const FVector2D East(1.0, 0.0);
	const FVector2D West(-1.0, 0.0);
	const FVector2D North(0.0, 1.0);
	const FVector2D Path[] = { FVector2D(0.0, 0.0), FVector2D(400.0, 0.0), FVector2D(400.0, 400.0) };

	TestEqual(TEXT("The car in front"), GetDistanceToCarAheadCm(Path, FVector2D(200.0, 5.0), East, RadiiSum), 200.0f, 0.01f);
	TestEqual(TEXT("The car in front, already round the corner"), GetDistanceToCarAheadCm(Path, FVector2D(400.0, 100.0), North, RadiiSum), 500.0f, 0.01f);
	TestTrue(TEXT("Oncoming traffic does not block"), GetDistanceToCarAheadCm(Path, FVector2D(200.0, 0.0), West, RadiiSum) < 0.0f);
	TestTrue(TEXT("Nor does the other lane, 160 cm away"), GetDistanceToCarAheadCm(Path, FVector2D(200.0, 160.0), East, RadiiSum) < 0.0f);
	TestTrue(TEXT("Nor does a car crossing"), GetDistanceToCarAheadCm(Path, FVector2D(200.0, 0.0), North, RadiiSum) < 0.0f);
	TestTrue(TEXT("Nor does the car behind"), GetDistanceToCarAheadCm(Path, FVector2D(-50.0, 0.0), East, RadiiSum) < 0.0f);

	// 0 waits for 1, 1 for 2, 2 for 0: the last one has to go. 3 waits for 0 and is no part of it.
	TArray<FCarWait> Waits;
	const int32 Pairs[][2] = { { 0, 1 }, { 1, 2 }, { 2, 0 }, { 3, 0 } };
	for (const int32 (&Pair)[2] : Pairs)
	{
		FCarWait Wait;
		Wait.Waiter = Pair[0];
		Wait.Blocker = Pair[1];
		Waits.Add(Wait);
	}
	RemoveCircularWaits(Waits, 4);
	TestEqual(TEXT("Only the wait that closes the circle is dropped"), Waits.Num(), 3);
	for (const FCarWait& Wait : Waits)
	{
		TestTrue(TEXT("Car 2 is free to go"), Wait.Waiter != 2);
	}

	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FSimCopterTrafficBlockedCarTest,
	"SimCopter.Traffic.BlockedCar",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSimCopterTrafficBlockedCarTest::RunTest(const FString& Parameters)
{
	TestTrue(TEXT("Two seconds behind a jammed car is still waiting"),
		GetBlockedCarAction(2.0f, true, false, 1, 0) == EBlockedCarAction::Wait);
	TestTrue(TEXT("After that half of them join the jam"),
		GetBlockedCarAction(2.1f, true, false, 1, 4) == EBlockedCarAction::JoinJam);
	TestTrue(TEXT("And the other half want to turn round"),
		GetBlockedCarAction(2.1f, true, false, 1, 5) == EBlockedCarAction::TurnAround);
	TestTrue(TEXT("Any other blockage is waited out for 20 seconds"),
		GetBlockedCarAction(20.0f, false, false, 1, 0) == EBlockedCarAction::Wait);
	TestTrue(TEXT("1 in 32 then starts a jam in an easy city"),
		GetBlockedCarAction(20.1f, false, false, 1, 32) == EBlockedCarAction::StartJam);
	TestTrue(TEXT("The rest want to turn round"),
		GetBlockedCarAction(20.1f, false, false, 1, 31) == EBlockedCarAction::TurnAround);
	TestTrue(TEXT("A harder city jams sooner"),
		GetBlockedCarAction(20.1f, false, false, 3, 8) == EBlockedCarAction::StartJam);
	TestTrue(TEXT("The helicopter gets 30 seconds"),
		GetBlockedCarAction(29.0f, false, true, 1, 0) == EBlockedCarAction::Wait);

	TestTrue(TEXT("A straight road"), CanTurnAroundOnTile(0x1D));
	TestFalse(TEXT("A bend"), CanTurnAroundOnTile(0x23));
	TestFalse(TEXT("A crossroads"), CanTurnAroundOnTile(0x2B));

	const FVector2D Forward(1.0, 0.0);
	TestTrue(TEXT("A car beside it in the other lane leaves no room to turn"),
		IsInTurningSpace(FVector2D(50.0, -160.0), Forward, 100.0f, 100.0f, 80.0f));
	TestTrue(TEXT("Nor does one that has just gone past"),
		IsInTurningSpace(FVector2D(-200.0, -160.0), Forward, 100.0f, 100.0f, 80.0f));
	TestFalse(TEXT("One standing further along the other lane does not matter"),
		IsInTurningSpace(FVector2D(300.0, -160.0), Forward, 100.0f, 100.0f, 80.0f));
	TestFalse(TEXT("Nor does one on the next road"),
		IsInTurningSpace(FVector2D(50.0, -400.0), Forward, 100.0f, 100.0f, 80.0f));

	TestEqual(TEXT("An oncoming car stops short of a car that waits to turn"),
		GetSpeedScaleForWaitingTurn(300.0f, 100.0f, 100.0f, 80.0f, 200.0f), 0.0f);
	TestFalse(TEXT("And where it stops, it is out of the way"),
		IsInTurningSpace(FVector2D(285.0, -160.0), Forward, 100.0f, 100.0f, 80.0f));
	TestEqual(TEXT("One already in the way drives on"),
		GetSpeedScaleForWaitingTurn(200.0f, 100.0f, 100.0f, 80.0f, 200.0f), 1.0f);
	TestEqual(TEXT("So does one whose road does not lead past it"),
		GetSpeedScaleForWaitingTurn(-1.0f, 100.0f, 100.0f, 80.0f, 200.0f), 1.0f);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FSimCopterTrafficJunctionTest,
	"SimCopter.Traffic.Junction",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSimCopterTrafficJunctionTest::RunTest(const FString& Parameters)
{
	TestEqual(TEXT("A car stops its radius plus 13 units short of the junction"),
		GetJunctionHoldDistanceCm(VehicleRadiusCm, CmPerOriginalUnit), 33.75f + 81.25f, 0.01f);

	// A junction tile from 400 to 800, reached from the west, then left to the north.
	const FVector2D Center(600.0, 0.0);
	const FVector2D Path[] = { FVector2D(100.0, 80.0), FVector2D(520.0, 80.0), FVector2D(520.0, 400.0) };
	TestEqual(TEXT("Distance to its edge"), GetDistanceToTileCm(Path, Center, 200.0f), 300.0f, 0.01f);
	TestEqual(TEXT("On the second part of the path"),
		GetDistanceToTileCm(Path, FVector2D(600.0, 400.0), 200.0f), 420.0f + 120.0f, 0.01f);
	TestEqual(TEXT("Already on it"), GetDistanceToTileCm(Path, FVector2D(100.0, 0.0), 200.0f), 0.0f, 0.01f);
	TestTrue(TEXT("A tile the path does not touch"), GetDistanceToTileCm(Path, FVector2D(600.0, 1200.0), 200.0f) < 0.0f);
	TestTrue(TEXT("A tile behind the car"), GetDistanceToTileCm(Path, FVector2D(-400.0, 0.0), 200.0f) < 0.0f);

	FJunctionCar Line[3];
	Line[0].DistanceCm = 150.0f;
	Line[1].DistanceCm = 120.0f;
	Line[2].DistanceCm = 250.0f;
	TestEqual(TEXT("The nearest goes first"), ChooseNextAtJunction(Line), 1);
	Line[0].WaitSeconds = 3.0f;
	TestEqual(TEXT("But not before one that has been waiting"), ChooseNextAtJunction(Line), 0);
	Line[2].bHasTurn = true;
	TestEqual(TEXT("Whoever has the turn keeps it"), ChooseNextAtJunction(Line), 2);
	Line[1].bService = true;
	TestEqual(TEXT("Except for a police car"), ChooseNextAtJunction(Line), 1);
	Line[1].bHeldUp = true;
	Line[2].bHeldUp = true;
	TestEqual(TEXT("A car that cannot move does not use up a turn"), ChooseNextAtJunction(Line), 0);
	Line[0].bHeldUp = true;
	TestEqual(TEXT("Nobody can go"), ChooseNextAtJunction(Line), -1);

	return true;
}
