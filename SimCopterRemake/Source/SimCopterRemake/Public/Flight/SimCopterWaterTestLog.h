// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

// TEMPORARY, test branch only: counts water drops and flame hits so a play session's log shows how
// much water a fire took. Lines are tagged [WaterTest]. Not for main or upstream.
namespace SimCopterWaterTest
{
	struct FCounters
	{
		int32 CannonFired = 0;
		int32 CannonLanded = 0;
		int32 CannonHits = 0;
		int32 BucketFired = 0;
		int32 TruckFired = 0;
		// Bucket and fire-truck drops are the same particle type, so they are counted together here.
		int32 BucketOrTruckLanded = 0;
		int32 BucketOrTruckHits = 0;
		bool bImpactIsCannon = false;
		int32 FlameHits[0x8c] = {};

		FString ToString() const
		{
			return FString::Printf(
				TEXT("totals: cannon fired %d (%d lb) landed %d hit %d | bucket fired %d, truck fired %d, landed %d hit %d"),
				CannonFired, CannonFired * 10, CannonLanded, CannonHits,
				BucketFired, TruckFired, BucketOrTruckLanded, BucketOrTruckHits);
		}
	};

	inline FCounters Counters;
}
