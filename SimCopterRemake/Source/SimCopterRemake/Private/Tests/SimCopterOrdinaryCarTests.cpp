#if WITH_DEV_AUTOMATION_TESTS

#include "Formats/MaxisMeshLibrary.h"
#include "Ground/SimCopterOrdinaryCar.h"
#include "Ground/SimCopterSportsCar.h"
#include "Misc/AutomationTest.h"
#include "Misc/Paths.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FSimCopterOrdinaryCarTest,
	"SimCopter.Traffic.OrdinaryCars",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)
bool FSimCopterOrdinaryCarTest::RunTest(const FString& Parameters)
{
	// FUN_0049b740: how many of the original 110 rolls give each of its six models. The sports car
	// has ten rolls of its own after them.
	TMap<FString, int32> Models;
	for (int32 Roll = 0; Roll < FSimCopterOrdinaryCar::ModelRollCount; ++Roll)
	{
		++Models.FindOrAdd(FSimCopterOrdinaryCar::GetModelTableName(Roll));
	}
	TestEqual(TEXT("Six original models and the sports car"), Models.Num(), 7);
	TestEqual(TEXT("Sports car"), Models.FindRef(FSimCopterSportsCar::TableName), 10);
	TestEqual(TEXT("AUTO"), Models.FindRef(TEXT("AUTO")), 10);
	TestEqual(TEXT("AUTO2"), Models.FindRef(TEXT("AUTO2")), 40);
	TestEqual(TEXT("AUTO3"), Models.FindRef(TEXT("AUTO3")), 10);
	TestEqual(TEXT("AUTO4"), Models.FindRef(TEXT("AUTO4")), 10);
	TestEqual(TEXT("AUTO5"), Models.FindRef(TEXT("AUTO5")), 20);
	TestEqual(TEXT("AUTO6"), Models.FindRef(TEXT("AUTO6")), 20);

	// FUN_004a2060's two rolls: twelve ramps, and never the greys.
	TSet<int32> Ramps;
	for (int32 First = 0; First < 13; ++First)
	{
		for (int32 Second = 0; Second < 5; ++Second)
		{
			const int32 Ramp = FSimCopterOrdinaryCar::ResolvePaintRamp(First, Second);
			TestTrue(TEXT("Every roll is a paint ramp"), FSimCopterOrdinaryCar::IsPaintRamp(Ramp));
			Ramps.Add(Ramp);
		}
	}
	TestEqual(TEXT("Twelve colours"), Ramps.Num(), 12);
	TestEqual(TEXT("A grey roll lands on ramps 4..8, low end"), FSimCopterOrdinaryCar::ResolvePaintRamp(2, 0), 4);
	TestEqual(TEXT("A grey roll lands on ramps 4..8, high end"), FSimCopterOrdinaryCar::ResolvePaintRamp(2, 4), 8);

	FMaxisMeshObject Pickup;
	Pickup.Header.Id = 0x7e;
	Pickup.Faces.SetNum(3);
	Pickup.Faces[0].FaceType = 0x0f;
	Pickup.Faces[0].MaterialIndex = 0xa0; // body
	Pickup.Faces[1].FaceType = 0x0f;
	Pickup.Faces[1].MaterialIndex = 0x30; // tyres and bumpers
	Pickup.Faces[2].FaceType = 0x0b;
	Pickup.Faces[2].MaterialIndex = 0xa0; // not a flat polygon

	FMaxisMeshObject Unpainted = Pickup;
	TestEqual(TEXT("Ramp 0 leaves the authored colour"), FSimCopterOrdinaryCar::PaintBody(Unpainted, 0), 0);
	TestEqual(TEXT("Only the body is painted"), FSimCopterOrdinaryCar::PaintBody(Pickup, 6), 1);
	TestEqual(TEXT("Body takes the lit shade of the new ramp"), int32(Pickup.Faces[0].MaterialIndex), 0x67);
	TestEqual(TEXT("Tyres keep their colour"), int32(Pickup.Faces[1].MaterialIndex), 0x30);
	TestEqual(TEXT("Other face types keep their colour"), int32(Pickup.Faces[2].MaterialIndex), 0xa0);

	FMaxisMeshObject Sports = FSimCopterSportsCar::BuildMeshObject();
	bool bIndicesValid = true;
	for (const FMaxisMeshFace& Face : Sports.Faces)
	{
		bIndicesValid &= Face.VertexIndices.Num() >= 3;
		for (const uint16 Index : Face.VertexIndices)
		{
			bIndicesValid &= Sports.Vertices.IsValidIndex(Index);
		}
	}
	TestTrue(TEXT("Every sports car face is a valid polygon"), bIndicesValid);
	TestEqual(TEXT("The sports car body is painted"), FSimCopterOrdinaryCar::PaintBody(Sports, 6), 29);

	for (const int32 ServiceId : {0x11c, 0x11d, 0x11e, 0x11f})
	{
		FMaxisMeshObject Service;
		Service.Header.Id = ServiceId;
		Service.Faces.SetNum(1);
		Service.Faces[0].FaceType = 0x0f;
		Service.Faces[0].MaterialIndex = 0xa0;
		TestEqual(TEXT("Service and burglar cars are not painted"), FSimCopterOrdinaryCar::PaintBody(Service, 6), 0);
	}

	const FString GameRoot = FPaths::ConvertRelativePathToFull(
		FPaths::Combine(FPaths::ProjectDir(), TEXT("../Reference/SimCopterOriginalGame")));
	if (!FPaths::DirectoryExists(FPaths::Combine(GameRoot, TEXT("GEO"))))
	{
		AddInfo(TEXT("Original game GEO reference not present; skipping the shipped-model check."));
		return true;
	}
	FMaxisMeshLibrary MeshLibrary;
	FString Error;
	if (!TestTrue(TEXT("Loads the shipped GEO"), MeshLibrary.LoadFromOriginalGameRoot(GameRoot, Error)))
	{
		return false;
	}
	struct FExpectedBody
	{
		const TCHAR* TableName;
		int32 FaceCount;
	};
	const FExpectedBody Bodies[] = {
		{TEXT("AUTO"), 16}, {TEXT("AUTO2"), 16}, {TEXT("AUTO3"), 31},
		{TEXT("AUTO4"), 21}, {TEXT("AUTO5"), 18}, {TEXT("AUTO6"), 18}};
	for (const FExpectedBody& Expected : Bodies)
	{
		const FMaxisMeshObject* Shipped = MeshLibrary.FindObjectByTableName(Expected.TableName);
		if (TestNotNull(Expected.TableName, Shipped))
		{
			FMaxisMeshObject Car = *Shipped;
			TestEqual(Expected.TableName, FSimCopterOrdinaryCar::PaintBody(Car, 6), Expected.FaceCount);
		}
	}
	return true;
}
#endif
