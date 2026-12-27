#if WITH_DEV_AUTOMATION_TESTS
#include "Engine/World.h"
#include "Ground/SimCopterGroundAgent.h"
#include "Misc/AutomationTest.h"
#include "UObject/UnrealType.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSimCopterVehicleRoadSpeedTest,
	"SimCopter.Traffic.VehicleRoadSpeed",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FSimCopterVehicleRoadSpeedTest::RunTest(const FString& Parameters)
{
	const FFloatProperty* Speed = FindFProperty<FFloatProperty>(
		ASimCopterGroundAgent::StaticClass(), TEXT("MovementSpeedCmPerSec"));
	if (!TestNotNull(TEXT("Agent speed property"), Speed))
	{
		return false;
	}
	const UWorld::InitializationValues Init = UWorld::InitializationValues()
		.AllowAudioPlayback(false).CreatePhysicsScene(false).CreateNavigation(false).CreateAISystem(false);
	UWorld* World = UWorld::CreateWorld(EWorldType::Game, false, NAME_None, nullptr, true, ERHIFeatureLevel::Num, &Init);
	ASimCopterGroundAgent* Car = World->SpawnActor<ASimCopterGroundAgent>();

	// FUN_0049dbb0: 36..47 units per second, at 6.25 cm per unit.
	for (const float RoadSpeed : {225.0f, 259.0f, 293.75f})
	{
		Car->ConfigureAgent(ESimCopterGroundAgentKind::Vehicle, FString(), FString(), RoadSpeed);
		TestEqual(TEXT("A vehicle drives at the speed it was placed with"),
			Speed->GetPropertyValue_InContainer(Car), RoadSpeed);
	}

	World->DestroyWorld(false);
	return true;
}
#endif
