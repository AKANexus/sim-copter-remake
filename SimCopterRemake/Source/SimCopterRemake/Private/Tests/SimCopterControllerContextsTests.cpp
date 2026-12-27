#if WITH_DEV_AUTOMATION_TESTS
#include "Engine/World.h"
#include "Flight/SimCopterHelicopterPawn.h"
#include "GameFramework/InputSettings.h"
#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSimCopterControllerContextsTest, "SimCopter.Controller.Contexts",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSimCopterControllerContextsTest::RunTest(const FString& Parameters)
{
	const UWorld::InitializationValues Init = UWorld::InitializationValues()
		.AllowAudioPlayback(false).CreatePhysicsScene(false).CreateNavigation(false).CreateAISystem(false);
	UWorld* World = UWorld::CreateWorld(EWorldType::Game, false, NAME_None, nullptr, true, ERHIFeatureLevel::Num, &Init);
	ASimCopterHelicopterPawn* Pawn = World->SpawnActor<ASimCopterHelicopterPawn>();
	using EMode = ESimCopterControllerMode;
	Pawn->ControllerCancelPressed();
	TestTrue(TEXT("B does nothing outside the menu"), Pawn->ControllerMode == EMode::None);
	Pawn->ControllerPrimaryPressed();
	TestTrue(TEXT("A opens the menu on dispatch"), Pawn->ControllerMode == EMode::DispatchWheel);
	TestEqual(TEXT("Menu opens with no implicit dispatch"), Pawn->ControllerRadialIndex, INDEX_NONE);
	Pawn->UpdateControllerInput();
	TestTrue(TEXT("The menu stays open without holding A"), Pawn->ControllerMode == EMode::DispatchWheel);
	Pawn->ControllerLeftY(1.0f);
	Pawn->UpdateControllerRadialSelection();
	TestEqual(TEXT("Pointing up highlights Fire Truck"), Pawn->ControllerRadialIndex, 0);
	Pawn->ControllerLeftY(0.0f);
	Pawn->UpdateControllerRadialSelection();
	TestEqual(TEXT("Centring clears the highlight"), Pawn->ControllerRadialIndex, INDEX_NONE);
	Pawn->ControllerPrimaryPressed();
	TestTrue(TEXT("A with no service highlighted closes the menu"), Pawn->ControllerMode == EMode::None);
	Pawn->ControllerPrimaryPressed();
	Pawn->ControllerCancelPressed();
	TestTrue(TEXT("B closes the menu from dispatch"), Pawn->ControllerMode == EMode::None);
	Pawn->ControllerPrimaryPressed();
	Pawn->ControllerUsePressed();
	TestTrue(TEXT("X recalls and closes the menu"), Pawn->ControllerMode == EMode::None);
	TestFalse(TEXT("X in the menu does not use the tool"), Pawn->bPrimaryToolUseHeld);

	// D-pad right: tools.
	Pawn->ControllerPrimaryPressed();
	Pawn->ControllerLeftY(-1.0f);
	Pawn->ControllerDPadRightPressed();
	TestTrue(TEXT("D-pad right opens tools"), Pawn->ControllerMode == EMode::ToolWheel);
	Pawn->ControllerToolWheelTools = {ESimCopterHelicopterTool::WaterBucket, ESimCopterHelicopterTool::Megaphone};
	Pawn->UpdateControllerRadialSelection();
	TestEqual(TEXT("The direction held for a service picks no tool"), Pawn->ControllerRadialIndex, INDEX_NONE);
	Pawn->ControllerLeftY(0.0f);
	Pawn->UpdateControllerRadialSelection();
	const ESimCopterHelicopterTool ToolBefore = Pawn->SelectedTool;
	Pawn->ControllerPrimaryPressed();
	TestTrue(TEXT("A with no tool highlighted closes the menu"), Pawn->ControllerMode == EMode::None);
	Pawn->ControllerPrimaryPressed();
	Pawn->ControllerDPadRightPressed();
	Pawn->ControllerCancelPressed();
	TestTrue(TEXT("B closes the menu from tools"), Pawn->ControllerMode == EMode::None);
	Pawn->ControllerPrimaryPressed();
	Pawn->ControllerDPadRightPressed();
	Pawn->ControllerDPadRightPressed();
	TestTrue(TEXT("Tools are the last page on the right"), Pawn->ControllerMode == EMode::ToolWheel);
	Pawn->ControllerDPadLeftPressed();
	TestTrue(TEXT("D-pad left goes from tools to dispatch"), Pawn->ControllerMode == EMode::DispatchWheel);
	TestTrue(TEXT("Leaving tools keeps the tool"), Pawn->SelectedTool == ToolBefore);
	Pawn->ControllerDPadRightPressed();
	Pawn->ControllerToolWheelTools = {ESimCopterHelicopterTool::WaterBucket, ESimCopterHelicopterTool::Megaphone};
	Pawn->ControllerLeftY(-1.0f);
	Pawn->ControllerPrimaryPressed();
	TestTrue(TEXT("A equips the highlighted tool"), Pawn->SelectedTool == ESimCopterHelicopterTool::Megaphone);
	TestTrue(TEXT("Equipping closes the menu"), Pawn->ControllerMode == EMode::None);
	Pawn->ControllerLeftY(0.0f);
	Pawn->UpdateControllerInput();

	// D-pad left: passengers.
	Pawn->ControllerPrimaryPressed();
	Pawn->ControllerDPadLeftPressed();
	TestTrue(TEXT("D-pad left opens passengers"), Pawn->ControllerMode == EMode::PassengerSelect);
	Pawn->ControllerEnterExitPressed();
	TestTrue(TEXT("Y with nobody aboard does nothing"), Pawn->ControllerMode == EMode::PassengerSelect);
	Pawn->MissionPassengerSlots.AddDefaulted(2);
	Pawn->ControllerPassengerSlot = 0;
	Pawn->ControllerDPadDownPressed();
	TestEqual(TEXT("D-pad down selects the next passenger"), Pawn->ControllerPassengerSlot, 1);
	Pawn->ControllerDPadUpPressed();
	TestEqual(TEXT("D-pad up selects the previous passenger"), Pawn->ControllerPassengerSlot, 0);
	Pawn->ControllerDPadUpReleased();
	Pawn->ControllerDPadDownReleased();
	Pawn->ControllerPrimaryPressed();
	TestTrue(TEXT("A does not act on a passenger"), Pawn->ControllerMode == EMode::PassengerSelect);
	Pawn->ControllerEnterExitPressed();
	TestTrue(TEXT("Y asks before dropping"), Pawn->ControllerMode == EMode::PassengerConfirm);
	Pawn->ControllerPassengerConfirmChoice = 1;
	Pawn->ControllerPrimaryPressed();
	TestTrue(TEXT("A confirms the chosen Cancel action"), Pawn->ControllerMode == EMode::PassengerSelect);
	TestEqual(TEXT("Cancel keeps the passenger"), Pawn->MissionPassengerSlots.Num(), 2);
	Pawn->ControllerEnterExitPressed();
	Pawn->ControllerCancelPressed();
	TestTrue(TEXT("B in the confirmation only cancels the drop"), Pawn->ControllerMode == EMode::PassengerSelect);
	Pawn->ControllerDPadRightPressed();
	TestTrue(TEXT("D-pad right goes from passengers to dispatch"), Pawn->ControllerMode == EMode::DispatchWheel);
	Pawn->ControllerDPadLeftPressed();
	Pawn->ControllerCancelPressed();
	TestTrue(TEXT("B closes the menu from passengers"), Pawn->ControllerMode == EMode::None);
	Pawn->ControllerDPadLeftReleased();
	Pawn->ControllerDPadRightReleased();

	// The left stick changes role with the wheel.
	Pawn->bEngineRunning = true;
	Pawn->ControllerLeftY(1.0f);
	Pawn->UpdateControllerInput();
	TestEqual(TEXT("Left stick pitches in flight"), Pawn->BuildFlightInputs().PitchAxis, -100);
	Pawn->ControllerPrimaryPressed();
	Pawn->UpdateControllerInput();
	TestEqual(TEXT("Flying forward does not highlight a service as the wheel opens"), Pawn->ControllerRadialIndex, INDEX_NONE);
	TestEqual(TEXT("An open wheel takes pitch from the helicopter"), Pawn->BuildFlightInputs().PitchAxis, 0);
	Pawn->ControllerLeftX(1.0f);
	Pawn->ControllerLeftY(0.0f);
	Pawn->ControllerRightTrigger(1.0f);
	Pawn->UpdateControllerInput();
	TestEqual(TEXT("Left stick right highlights the second service"), Pawn->ControllerRadialIndex, 1);
	TestEqual(TEXT("An open wheel takes turn from the helicopter"), Pawn->BuildFlightInputs().TurnAxis, 0);
	TestEqual(TEXT("RT still climbs with a wheel open"), Pawn->BuildFlightInputs().ClimbCommand, 1);
	Pawn->ControllerRightTrigger(0.0f);
	Pawn->CloseControllerMode();
	Pawn->UpdateControllerInput();
	TestEqual(TEXT("The direction that chose a segment does not turn the helicopter"), Pawn->BuildFlightInputs().TurnAxis, 0);
	Pawn->ControllerLeftX(0.0f);
	Pawn->UpdateControllerInput();
	Pawn->ControllerLeftX(1.0f);
	Pawn->UpdateControllerInput();
	TestEqual(TEXT("After centring, the stick flies again"), Pawn->BuildFlightInputs().TurnAxis, 100);
	Pawn->ControllerLeftX(0.0f);
	Pawn->UpdateControllerInput();
	Pawn->bEngineRunning = false;

	const float ZoomBefore = Pawn->CameraZoomAlpha;
	Pawn->bControllerModifierHeld = true;
	Pawn->ControllerRightX(1.0f);
	Pawn->ControllerRightY(1.0f);
	Pawn->UpdateControllerInput();
	Pawn->UpdateCamera(0.05f);
	TestEqual(TEXT("R3 + right stick never zooms"), Pawn->CameraZoomAlpha, ZoomBefore);
	Pawn->bControllerModifierHeld = false;
	Pawn->CameraYawOffsetDeg = 0.0f;
	Pawn->UpdateCamera(0.05f);
	TestTrue(TEXT("Right stick orbits the camera in flight"), Pawn->CameraYawOffsetDeg > 0.0f);
	Pawn->CameraYawOffsetDeg = 0.0f;
	Pawn->ControllerMode = ESimCopterControllerMode::DispatchWheel;
	Pawn->UpdateCamera(0.05f);
	TestTrue(TEXT("Right stick still orbits the camera with a wheel open"), Pawn->CameraYawOffsetDeg > 0.0f);
	Pawn->ControllerMode = ESimCopterControllerMode::None;
	Pawn->ControllerRightX(0.0f);
	Pawn->ControllerRightY(0.0f);

	Pawn->bEngineRunning = true;
	Pawn->ControllerSlideLeftPressed();
	TestTrue(TEXT("LB feeds the original slide-left key"), Pawn->BuildFlightInputs().bSlideLeftKey);
	Pawn->ControllerSlideLeftReleased();
	Pawn->ControllerSlideRightPressed();
	TestTrue(TEXT("RB feeds the original slide-right key"), Pawn->BuildFlightInputs().bSlideRightKey);
	Pawn->ControllerSlideRightReleased();
	TestFalse(TEXT("Releasing RB stops the slide"), Pawn->BuildFlightInputs().bSlideRightKey);
	Pawn->bEngineRunning = false;
	Pawn->GroundClearanceCm = 0;
	Pawn->bIsLanded = false;
	TestFalse(TEXT("Exit hint eligibility requires landed, even at zero clearance"), Pawn->CanExitHelicopter());
	Pawn->bIsLanded = true;
	TestTrue(TEXT("Landed helicopter can offer exit"), Pawn->CanExitHelicopter());
	Pawn->ControllerMode = ESimCopterControllerMode::None;
	Pawn->bSpotlightTargetFrozen = true; // Test aim accumulation without a city trace.
	Pawn->SpotlightAimPitchInput = Pawn->SpotlightAimYawInput = 0;
	Pawn->SpotlightAimPitch1616 = Pawn->SpotlightAimYaw1616 = 0;
	for (bool bModifier : {false, true})
	{
		Pawn->bControllerModifierHeld = bModifier;
		Pawn->ControllerDPadUpPressed();
		Pawn->ControllerDPadRightPressed();
		Pawn->UpdateControllerToolManipulation();
		Pawn->UpdateSpotlightTarget(0.05f);
		TestEqual(TEXT("D-pad never changes spotlight pitch"), Pawn->SpotlightAimPitch1616, 0);
		TestEqual(TEXT("D-pad never changes spotlight yaw"), Pawn->SpotlightAimYaw1616, 0);
		Pawn->ControllerDPadUpReleased();
		Pawn->ControllerDPadRightReleased();
	}
	Pawn->SpotlightAimPitchInput = 1;
	Pawn->UpdateSpotlightTarget(0.05f);
	TestTrue(TEXT("Keyboard spotlight input still adjusts aim"), Pawn->SpotlightAimPitch1616 != 0);
	Pawn->bControllerModifierHeld = false;
	Pawn->SelectedTool = ESimCopterHelicopterTool::Megaphone;
	Pawn->SelectedMegaphoneMessage = static_cast<ESimCopterMegaphoneMessage>(0);
	Pawn->ControllerDPadUpPressed();
	Pawn->ControllerDPadDownPressed();
	TestEqual(TEXT("Vertical D-pad does not change megaphone message"), static_cast<int32>(Pawn->SelectedMegaphoneMessage), 0);
	Pawn->ControllerDPadRightPressed();
	TestEqual(TEXT("Right selects next message"), static_cast<int32>(Pawn->SelectedMegaphoneMessage), 1);
	Pawn->ControllerDPadLeftPressed();
	TestEqual(TEXT("Left selects previous message"), static_cast<int32>(Pawn->SelectedMegaphoneMessage), 0);
	Pawn->ControllerDPadLeftPressed();
	TestEqual(TEXT("Left wraps to last message"), static_cast<int32>(Pawn->SelectedMegaphoneMessage), static_cast<int32>(ESimCopterMegaphoneMessage::Count) - 1);
	World->DestroyWorld(false);

	// The hint must retain every keyboard alternative as well as the controller trigger.
	UInputSettings* Settings = UInputSettings::GetInputSettings();
	const FInputAxisKeyMapping Extra(TEXT("SimCopterCollective"), EKeys::F10, 1.0f);
	Settings->AddAxisMapping(Extra, false);
	const FString Hint = ASimCopterHelicopterPawn::GetCollectiveUpKeyDisplayName().ToString();
	TestTrue(TEXT("Hint includes a second live climb binding"), Hint.Contains(EKeys::F10.GetDisplayName().ToString()));
	TestFalse(TEXT("Keyboard hint excludes the controller trigger"), Hint.Contains(TEXT("RT")));
	const FString PadHint = ASimCopterHelicopterPawn::GetCollectiveUpKeyDisplayName(true).ToString();
	TestEqual(TEXT("Controller hint names only RT"), PadHint, FString(TEXT("RT")));
	TestFalse(TEXT("Controller hint excludes keyboard alternatives"), PadHint.Contains(TEXT("F10")));
	TestEqual(TEXT("Controller exit hint names Y"), ASimCopterHelicopterPawn::GetExitHelicopterKeyDisplayName(true).ToString(), FString(TEXT("Y")));
	Settings->RemoveAxisMapping(Extra, false);
	return true;
}
#endif
