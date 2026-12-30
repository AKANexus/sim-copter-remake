// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

struct FMaxisMeshObject;

// The sports car: an ordinary-traffic model that the original game does not have.
//
// It is built in code because the GEO packs are the player's own copy of the original files. It
// follows the rules of AUTO..AUTO6 in SIM3D2.MAX: flat palette colours, black windows, eight-sided
// wheels, a body authored in one palette ramp so that PaintBody can repaint it, +Z as the nose.
struct SIMCOPTERREMAKE_API FSimCopterSportsCar
{
	// Also what saves and replays store, like the table name of an original model.
	static const TCHAR* const TableName;

	// The original object ids are 0..399 across the three packs, so this one cannot collide.
	static constexpr int32 ObjectId = 0x200;
	static constexpr int32 BodyRamp = 0x8;

	static bool IsTableName(const FString& Name);
	static FMaxisMeshObject BuildMeshObject();
};
