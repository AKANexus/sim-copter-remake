// Copyright Epic Games, Inc. All Rights Reserved.

#if WITH_DEV_AUTOMATION_TESTS

#include "Flight/SimCopterControllerInput.h"
#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FSimCopterControllerFlightRoutingTest,
	"SimCopter.Controller.FlightRouting",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FSimCopterControllerFlightRoutingTest::RunTest(const FString& Parameters)
{
	using namespace SimCopterControllerInput;

	const FFlightRouting Flight = ResolveFlightRouting(
		/*LeftStickX=*/0.65f,
		/*LeftStickY=*/0.8f,
		/*LeftTriggerValue=*/0.0f,
		/*RightTriggerValue=*/1.0f);
	TestEqual(TEXT("left Y reaches original analog pitch percentage"), Flight.PitchAxisPercent, -80);
	TestEqual(TEXT("left X is coordinated turn"), Flight.TurnAxisPercent, 65);
	TestEqual(TEXT("the left stick never slides"), Flight.SlideCommand, 0);
	TestEqual(TEXT("RT raises collective"), Flight.CollectiveCommand, 1);

	const FFlightRouting Opposed = ResolveFlightRouting(
		0.0f, 0.0f, 1.0f, 1.0f);
	TestEqual(TEXT("LT lowers collective"), ResolveFlightRouting(0, 0, 1, 0).CollectiveCommand, -1);
	TestEqual(TEXT("LT and RT together cancel vertical flight"), Opposed.CollectiveCommand, 0);

	const FFlightRouting Left = ResolveFlightRouting(0, 0, 0, 0, true, false);
	TestEqual(TEXT("LB slides left"), Left.SlideCommand, -1);
	TestEqual(TEXT("LB does not touch the collective"), Left.CollectiveCommand, 0);
	TestEqual(TEXT("RB slides right"), ResolveFlightRouting(0, 0, 0, 0, false, true).SlideCommand, 1);
	TestEqual(TEXT("LB plus RB cancels"), ResolveFlightRouting(0, 0, 0, 0, true, true).SlideCommand, 0);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FSimCopterControllerRadialSelectionTest,
	"SimCopter.Controller.RadialSelection",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FSimCopterControllerRadialSelectionTest::RunTest(const FString& Parameters)
{
	using namespace SimCopterControllerInput;

	TestEqual(TEXT("centring the stick clears the highlight"), ResolveRadialIndex(FVector2D(0.1f, 0.1f), 4, 2), INDEX_NONE);
	TestEqual(TEXT("up selects slot zero"), ResolveRadialIndex(FVector2D(0.0f, -1.0f), 4, 2), 0);
	TestEqual(TEXT("right proceeds clockwise"), ResolveRadialIndex(FVector2D(1.0f, 0.0f), 4, 0), 1);
	TestEqual(TEXT("down selects opposite slot"), ResolveRadialIndex(FVector2D(0.0f, 1.0f), 4, 0), 2);
	TestEqual(TEXT("left wraps to final slot"), ResolveRadialIndex(FVector2D(-1.0f, 0.0f), 4, 0), 3);
	TestEqual(TEXT("empty radial has no selection"), ResolveRadialIndex(FVector2D(0.0f, 1.0f), 0, 0), INDEX_NONE);
	const FVector2D Forward(0.0f, 1.0f);
	TestTrue(TEXT("a held direction keeps its old role"), IsStickStillHeld(Forward, FVector2D(0.1f, 0.95f)));
	TestTrue(TEXT("easing off without centring keeps the old role"), IsStickStillHeld(Forward, FVector2D(0.0f, 0.5f)));
	TestFalse(TEXT("centring hands the stick over"), IsStickStillHeld(Forward, FVector2D::ZeroVector));
	TestFalse(TEXT("another direction hands the stick over"), IsStickStillHeld(Forward, FVector2D(1.0f, 0.0f)));
	TestFalse(TEXT("pushing clearly further hands the stick over"), IsStickStillHeld(FVector2D(0.0f, 0.3f), Forward));
	TestFalse(TEXT("a centred stick is never held over"), IsStickStillHeld(FVector2D::ZeroVector, Forward));
	const auto Police = GetDispatchSelection(1);
	const auto Chase = GetDispatchSelection(3);
	TestEqual(TEXT("Police chase uses the same police service"), Chase.ServiceIndex, Police.ServiceIndex);
	TestFalse(TEXT("Normal Police does not chase"), Police.bChaseSpotlight);
	TestTrue(TEXT("Police (Chase) is a distinct wheel command"), Chase.bChaseSpotlight);
	TestEqual(TEXT("Invalid dispatch slot cannot dispatch"), GetDispatchSelection(4).ServiceIndex, INDEX_NONE);
	float LastAnalog = 0;
	TestFalse(TEXT("Idle stick noise is not device use"), UpdateAnalogActivity(0.05f, LastAnalog));
	bool bSawSlowMovement = false;
	for (float Value = 0.1f; Value < 0.6f; Value += 0.05f)
		bSawSlowMovement |= UpdateAnalogActivity(Value, LastAnalog);
	TestTrue(TEXT("Slow deliberate stick movement switches device"), bSawSlowMovement);
	LastAnalog = 1;
	TestFalse(TEXT("Held analog reports do not steal the keyboard hint"), UpdateAnalogActivity(1, LastAnalog));
	TestFalse(TEXT("Returning to centre is not new controller use"), UpdateAnalogActivity(0, LastAnalog));
	TestTrue(TEXT("A fresh trigger squeeze switches device"), UpdateAnalogActivity(0.8f, LastAnalog));

	// Point at every painted sector for every tool count and the dispatch wheel.
	for (int32 Count = 1; Count <= 8; ++Count)
	{
		for (int32 Index = 0; Index < Count; ++Index)
		{
			const FVector2D Painted = GetRadialSlotDirection(Index, Count);
			TestEqual(TEXT("Physical stick points at the painted label"),
				ResolveRadialIndex(Painted, Count, 0), Index);
		}
	}
	TestTrue(TEXT("Slot zero is painted above the hub"), GetRadialSlotDirection(0, 4).Equals(FVector2D(0, -1)));
	TestTrue(TEXT("Slot one is painted right of the hub"), GetRadialSlotDirection(1, 4).Equals(FVector2D(1, 0)));


	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
