#if WITH_DEV_AUTOMATION_TESTS
#include "Camera/CameraComponent.h"
#include "Engine/World.h"
#include "Flight/SimCopterHelicopterPawn.h"
#include "GameFramework/SpringArmComponent.h"
#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSimCopterCameraViewsTest, "SimCopter.Camera.Views",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSimCopterCameraViewsTest::RunTest(const FString& Parameters)
{
	using EView = ESimCopterCameraMode;

	TestTrue(TEXT("An old Orbit save opens in Chase"), CameraModeFromSavedValue(1) == EView::Chase);
	TestTrue(TEXT("Top down survives a save"),
		CameraModeFromSavedValue(static_cast<uint8>(EView::TopDown)) == EView::TopDown);
	TestTrue(TEXT("Cockpit survives a save"),
		CameraModeFromSavedValue(static_cast<uint8>(EView::Cockpit)) == EView::Cockpit);

	const UWorld::InitializationValues Init = UWorld::InitializationValues()
		.AllowAudioPlayback(false).CreatePhysicsScene(false).CreateNavigation(false).CreateAISystem(false);
	UWorld* World = UWorld::CreateWorld(EWorldType::Game, false, NAME_None, nullptr, true, ERHIFeatureLevel::Num, &Init);
	ASimCopterHelicopterPawn* Pawn = World->SpawnActor<ASimCopterHelicopterPawn>();

	// Holds the right stick for two seconds, long enough to reach any limit. The viewport delivers
	// stick up as -1.
	auto HoldRightStick = [Pawn](const float Right, const float Up)
	{
		Pawn->ControllerRightX(Right);
		Pawn->ControllerRightY(-Up);
		for (int32 Frame = 0; Frame < 40; ++Frame)
		{
			Pawn->UpdateCamera(0.05f);
		}
		Pawn->ControllerRightX(0.0f);
		Pawn->ControllerRightY(0.0f);
	};
	auto ViewPitch = [Pawn]() { return Pawn->CameraBoom->GetComponentRotation().Pitch; };

	TestTrue(TEXT("Starts in Chase"), Pawn->GetCameraMode() == EView::Chase);
	TestFalse(TEXT("Chase leaves the light to the pilot"), Pawn->ShouldSpotlightFollowCamera());

	Pawn->CycleCameraMode();
	TestTrue(TEXT("Second view is Top down"), Pawn->GetCameraMode() == EView::TopDown);
	TestTrue(TEXT("The light follows the Top down camera"), Pawn->ShouldSpotlightFollowCamera());
	Pawn->UpdateCamera(0.05f);
	TestTrue(TEXT("Top down rests looking straight down"), ViewPitch() < -88.0);
	HoldRightStick(0.0f, 1.0f);
	TestTrue(TEXT("Stick up raises Top down to the horizon"), FMath::IsNearlyEqual(ViewPitch(), 0.0, 0.1));
	HoldRightStick(0.0f, -1.0f);
	TestTrue(TEXT("Stick down stops at straight down"), ViewPitch() < -88.0);

	// Numpad aim must not move behind the player's back while the camera owns the light.
	Pawn->SpotlightAimPitch1616 = 0x10000;
	Pawn->SpotlightAimPitchInput = 1.0f;
	Pawn->bSpotlightTargetFrozen = true;
	Pawn->UpdateSpotlightTarget(0.05f);
	TestEqual(TEXT("The pilot's aim is kept for later"), Pawn->SpotlightAimPitch1616, 0x10000);
	Pawn->SpotlightAimPitchInput = 0.0f;

	Pawn->CycleCameraMode();
	TestTrue(TEXT("Third view is Cockpit"), Pawn->GetCameraMode() == EView::Cockpit);
	TestEqual(TEXT("A view opens centred"), Pawn->CameraPitchOffsetDeg, 0.0f);
	HoldRightStick(1.0f, 1.0f);
	TestEqual(TEXT("Cockpit stops at the right limit"), Pawn->CameraYawOffsetDeg, Pawn->CockpitGimbalYawLimitDeg);
	TestEqual(TEXT("Cockpit stops at the upper limit"), Pawn->CameraPitchOffsetDeg, Pawn->CockpitGimbalPitchLimitDeg);
	TestTrue(TEXT("The upper limit reaches the view"),
		FMath::IsNearlyEqual(ViewPitch(), static_cast<double>(Pawn->CockpitGimbalPitchLimitDeg), 0.1));
	HoldRightStick(-1.0f, -1.0f);
	TestEqual(TEXT("Cockpit stops at the left limit"), Pawn->CameraYawOffsetDeg, -Pawn->CockpitGimbalYawLimitDeg);
	TestEqual(TEXT("Cockpit stops at the lower limit"), Pawn->CameraPitchOffsetDeg, -Pawn->CockpitGimbalPitchLimitDeg);

	// The gimbal is still turned to its lower left limit here.
	FVector Muzzle, CannonDirection, ToolDirection;
	Pawn->ResolveWaterCannonMuzzle(Muzzle, CannonDirection);
	Pawn->ResolveToolMuzzle(Muzzle, ToolDirection);
	TestTrue(TEXT("The water cannon points where the Cockpit camera looks"),
		CannonDirection.Equals(Pawn->CameraBoom->GetForwardVector(), 0.001));
	TestTrue(TEXT("The other tools stay on the airframe"),
		ToolDirection.Equals(Pawn->ModelPivot->GetForwardVector(), 0.001));

	Pawn->CycleCameraMode();
	Pawn->UpdateCamera(0.05f);
	Pawn->ResolveWaterCannonMuzzle(Muzzle, CannonDirection);
	TestTrue(TEXT("Outside Cockpit the cannon is back on the airframe"),
		CannonDirection.Equals(Pawn->ModelPivot->GetForwardVector(), 0.001));
	TestTrue(TEXT("The fourth press is back in Chase"), Pawn->GetCameraMode() == EView::Chase);

	World->DestroyWorld(false);
	return true;
}
#endif
