// Copyright Epic Games, Inc. All Rights Reserved.

#include "Ground/SimCopterVehiclePaint.h"

#include "Formats/MaxisMeshReader.h"

int32 FSimCopterVehiclePaint::ResolvePaintRamp(int32 FirstRoll, int32 GreyReroll)
{
	const int32 Ramp = FirstRoll % RampCount + 1;
	return Ramp == GreyRamp ? GreyReroll % 5 + 1 + GreyRamp : Ramp;
}

int32 FSimCopterVehiclePaint::GetBodyRamp(int32 ObjectId)
{
	switch (ObjectId)
	{
	case 0x07a: return 0x8; // AUTO
	case 0x07d: return 0x5; // AUTO2 "station"
	case 0x07e: return 0xa; // AUTO3 "trukk", the pickup
	case 0x12a: return 0x8; // AUTO4 "Kar"
	case 0x12b: return 0x3; // AUTO5 "wagon"
	case 0x12c: return 0x5; // AUTO6 "vann"
	default: return INDEX_NONE;
	}
}

int32 FSimCopterVehiclePaint::PaintBody(FMaxisMeshObject& Object, int32 PaintRamp)
{
	const int32 BodyRamp = GetBodyRamp(Object.Header.Id);
	if (BodyRamp == INDEX_NONE || !IsPaintRamp(PaintRamp))
	{
		return 0;
	}

	int32 PaintedFaces = 0;
	for (FMaxisMeshFace& Face : Object.Faces)
	{
		// Face type 15 is the flat palette-coloured polygon; the headlight cards are type 11.
		if (Face.FaceType == 0x0f && (Face.MaterialIndex >> 4) == BodyRamp)
		{
			const int32 Shade = FMath::Min((Face.MaterialIndex & 0x0f) + LitShade, 0x0f);
			Face.MaterialIndex = static_cast<uint8>(PaintRamp * 0x10 + Shade);
			++PaintedFaces;
		}
	}
	return PaintedFaces;
}
