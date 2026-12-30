// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

// Test aid, off by default: `SimCopter.Traffic.JamTest 1` crowds the streets round the player and
// keeps traffic jams from ending on their own. Nothing here comes from the original game.
//
// While it is on, a jam ends only when somebody clears it: the megaphone, or a dispatched police car.
// Any new rule that lets a jam or a blocked car sort itself out has to ask IsOn() first.
namespace SimCopterJamTest
{
// The cars are kept close to the player, because spreading them over the usual 65-tile radius would
// take thousands of actors to look crowded.
constexpr float SpawnRadiusCm = 8000.0f;    // 20 tiles
constexpr float DespawnRadiusCm = 12000.0f; // 30 tiles

// Upper bound of `SimCopter.Traffic.JamTestCars`. A saved game may hold this many.
constexpr int32 MaxCars = 2000;

SIMCOPTERREMAKE_API bool IsOn();
SIMCOPTERREMAKE_API void SetOn(bool bOn);

// `SimCopter.Traffic.JamTestCars`: how many cars to keep round the player while the mode is on.
SIMCOPTERREMAKE_API int32 GetCarCount();
}
