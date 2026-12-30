// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

struct FMaxisMeshObject;

// The model and the random body colour of an ordinary car.
//
// SCHOOK: OrdinaryCarConstruct 0x0049b740
//
// The original's fifty street cars pick one of six models. Police cars, ambulances and fire trucks
// are separate pools that only drive when dispatched, so they are never ordinary traffic.
//
// SCHOOK: PaintVehicleBody 0x004a2060
//
// FUN_0049dbb0 calls it for every vehicle whose object id is outside 0x11c..0x11f, so the fire
// truck, police car, burglar's car and ambulance keep the colours authored in the GEO. It rolls one
// of the sixteen-shade palette ramps and moves the faces authored in the model's body ramp to it.
struct SIMCOPTERREMAKE_API FSimCopterOrdinaryCar
{
	// FUN_0049b740 rolls rand() % 110 and compares it against 10, 50, 60, 70, 90 and 110.
	static constexpr int32 OriginalModelRollCount = 110;

	// This fork adds ten rolls for the sports car, which makes it as rare as the pickup and leaves
	// the odds of the six original models relative to each other as they were.
	static constexpr int32 ModelRollCount = OriginalModelRollCount + 10;
	static const TCHAR* GetModelTableName(int32 ModelRoll);

	// Paint ramps are 1..13 (palette 0x10..0xdf); anything else means "leave the authored colour".
	// Ramp 3, the greys of the tyres and bumpers, is never rolled.
	static constexpr int32 RampCount = 13;
	static constexpr int32 GreyRamp = 3;

	// The original re-lights every face within its ramp: FUN_00470c70 adds
	// floor(16 * (0.1 + 0.4 * N.L1 + 0.3 * N.L2)) to the ramp's first index by day. An upward face
	// gets 0.1 + 0.4 * 0.5 + 0.3 * 0.5 = 0.45, which is shade 7. Unreal does the lighting here, so
	// that shade is the paint's albedo; the authored shade 0 is close to black in most ramps.
	static constexpr int32 LitShade = 7;

	static bool IsPaintRamp(int32 Ramp)
	{
		return Ramp >= 1 && Ramp <= RampCount && Ramp != GreyRamp;
	}

	// The two rolls of FUN_004a2060: rand() % 13 + 1 and, only when that lands on the greys,
	// rand() % 5 + 4. Both arguments are raw non-negative random numbers.
	static int32 ResolvePaintRamp(int32 FirstRoll, int32 GreyReroll);

	// Palette ramp the model's body is authored in, or INDEX_NONE for a model that is not painted.
	static int32 GetBodyRamp(int32 ObjectId);

	// Repaints the body faces in place. Returns how many changed.
	static int32 PaintBody(FMaxisMeshObject& Object, int32 PaintRamp);
};
