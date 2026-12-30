// Copyright Epic Games, Inc. All Rights Reserved.

#if WITH_DEV_AUTOMATION_TESTS

#include "Ground/SimCopterVehicleSteering.h"
#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FSimCopterVehicleSteeringTest,
	"SimCopter.Traffic.VehicleSteering",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSimCopterVehicleSteeringTest::RunTest(const FString& Parameters)
{
	using namespace SimCopterVehicleSteering;

	TestEqual(TEXT("A stopped car does not turn"), GetSteeredYawDegrees(10.0f, 90.0f, 0.0f, 400.0f), 10.0f);
	TestEqual(TEXT("It does not turn past the target"), GetSteeredYawDegrees(88.0f, 90.0f, 40.0f, 400.0f), 90.0f, 0.001f);
	TestEqual(
		TEXT("One radius along the curve is one radian"),
		GetSteeredYawDegrees(0.0f, 170.0f, TurnRadiusCm, 400.0f),
		57.2958f,
		0.01f);
	TestEqual(TEXT("It turns the short way round"), GetSteeredYawDegrees(170.0f, -170.0f, 400.0f, 400.0f), 190.0f, 0.01f);
	TestTrue(
		TEXT("A close target tightens the curve"),
		GetSteeredYawDegrees(0.0f, 170.0f, 10.0f, 80.0f) > GetSteeredYawDegrees(0.0f, 170.0f, 10.0f, 400.0f));

	const FVector2D East(1.0, 0.0);
	TestFalse(TEXT("Still ahead"), HasPassedTarget(FVector2D(100.0, 20.0), East));
	TestTrue(TEXT("Beside and behind"), HasPassedTarget(FVector2D(-5.0, 120.0), East));
	TestFalse(TEXT("Behind but far away: turn round for it"), HasPassedTarget(FVector2D(-400.0, 0.0), East));

	const FVector2D North(0.0, 1.0);
	TestTrue(TEXT("Straight on: simply the lane"), GetLaneCornerOffset(East, East, 80.0f).Equals(FVector2D(0.0, 80.0), 0.01));
	TestTrue(TEXT("Towards the lane's side: the near corner"), GetLaneCornerOffset(East, North, 80.0f).Equals(FVector2D(-80.0, 80.0), 0.01));
	TestTrue(TEXT("Away from it: the far corner"), GetLaneCornerOffset(East, -North, 80.0f).Equals(FVector2D(80.0, 80.0), 0.01));
	const FVector2D Diagonal = FVector2D(1.0, 1.0).GetSafeNormal();
	TestEqual(TEXT("Still in the incoming lane at a diagonal"), GetLaneCornerOffset(East, Diagonal, 80.0f).Y, 80.0, 0.01);

	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
