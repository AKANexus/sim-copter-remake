#if WITH_DEV_AUTOMATION_TESTS

#include "Engine/World.h"
#include "Formats/SimCity2000Reader.h"
#include "Ground/SimCopterCriminalCar.h"
#include "Ground/SimCopterGroundAgent.h"
#include "Ground/SimCopterTrafficSystemActor.h"
#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSimCopterSpeederTicketTest,
	"SimCopter.Crime.SpeederTicket",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FSimCopterSpeederTicketTest::RunTest(const FString& Parameters)
{
	const UWorld::InitializationValues InitValues = UWorld::InitializationValues()
		.AllowAudioPlayback(false).CreatePhysicsScene(false).CreateNavigation(false)
		.CreateAISystem(false).ShouldSimulatePhysics(false);
	UWorld* World = UWorld::CreateWorld(EWorldType::Game, false, NAME_None, nullptr, true,
		ERHIFeatureLevel::Num, &InitValues);
	ASimCopterTrafficSystemActor* Traffic = World->SpawnActor<ASimCopterTrafficSystemActor>();
	Traffic->PeopleTileClasses.Init(7, FSimCity2000City::TileCount);
	Traffic->ActiveTileSize = 400.0f;
	// Nobody is really spawned here: the officer is placed by hand below.
	Traffic->GroundAgentClass = nullptr;

	ASimCopterGroundAgent* Speeder = World->SpawnActor<ASimCopterGroundAgent>();
	ASimCopterGroundAgent* PoliceCar = World->SpawnActor<ASimCopterGroundAgent>();
	ASimCopterGroundAgent* Officer = World->SpawnActor<ASimCopterGroundAgent>();
	Speeder->SetOwner(Traffic);
	PoliceCar->SetOwner(Traffic);
	Officer->SetOwner(Traffic);
	Speeder->SetActorLocation(FVector(200.0f, 200.0f, 0.0f));
	PoliceCar->SetActorLocation(FVector(600.0f, 200.0f, 0.0f));
	Officer->SetActorLocation(FVector(600.0f, 250.0f, 0.0f));
	Traffic->VehicleAgents.Add(Speeder);

	auto& Police = Traffic->DispatchVehicles[int32(SimCopterDispatch::EService::Police)];
	Police.SetNum(1);
	Police[0].Agent = PoliceCar;
	Police[0].State = ESimCopterDispatchVehicleState::OnScene;

	// FUN_0049b060 case 3: flag 0x800 and stopped (0x20), nothing less.
	const FVector OfficerLocation = Officer->GetActorLocation();
	TestNull(TEXT("An ordinary car is not in the officer's pool"),
		Traffic->FindNearestServiceVehicleAgent(OfficerLocation, 3));
	Speeder->MakeSpeeder();
	TestNull(TEXT("A Speeder still driving is not found"),
		Traffic->FindNearestServiceVehicleAgent(OfficerLocation, 3));

	// The officer stays in the car until the Speeder has come to a halt.
	Traffic->RunDispatchOnSceneAction(SimCopterDispatch::EService::Police, Police[0]);
	TestTrue(TEXT("The officer waits while the Speeder brakes"), Police[0].bOfficerWaitingForSpeeder);
	TestFalse(TEXT("Nobody got out"), Police[0].bOfficerDeployed);

	Speeder->MarkStopped();
	TestTrue(TEXT("A stopped Speeder is found"),
		Traffic->FindNearestServiceVehicleAgent(OfficerLocation, 3) == Speeder);

	// Arriving is not a capture. The officer getting back in is.
	Traffic->RunDispatchOnSceneAction(SimCopterDispatch::EService::Police, Police[0]);
	TestFalse(TEXT("The wait ends once the Speeder stops"), Police[0].bOfficerWaitingForSpeeder);
	TestTrue(TEXT("Police arrival leaves the Speeder uncaught"), Speeder->IsSpeeder());

	Traffic->NotifyCrewMemberMessagedVehicle(*Officer, 1);
	TestTrue(TEXT("Someone with no police car books nobody"), Speeder->IsSpeeder());

	Officer->SetBehaviorStartingVehicle(PoliceCar);
	Traffic->NotifyCrewMemberMessagedVehicle(*Officer, 1);
	TestFalse(TEXT("The returning officer books the Speeder"), Speeder->IsSpeeder());
	TestFalse(TEXT("The booked car is free to go"), Speeder->IsStopped());

	World->DestroyWorld(false);
	return true;
}

#endif
