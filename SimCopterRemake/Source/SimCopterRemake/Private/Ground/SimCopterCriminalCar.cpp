// Copyright Epic Games, Inc. All Rights Reserved.

#include "Ground/SimCopterCriminalCar.h"

#include "Flight/SimCopterSpotlight.h"

namespace SimCopterCriminalCar
{
namespace
{
// FUN_004a01f0's three early-outs, as 16.16 upper bounds on the horizontal distance from the
// beam's ground point. The cone widens with the beam's length, so a longer shot marks a wider
// patch of road.
constexpr int32 BandMarkRadius1616[] = {
	0x300000, // band 0: 48.0
	0x480000, // band 1: 72.0
	0x600000, // band 2: 96.0
};

// FUN_0049d980's speed multipliers, 16.16.
constexpr int32 BandSpeedMultiplier1616[] = {
	0x10de1, // band 0: 1.0542
	0x150d7, // band 1: 1.3158
	0x18590, // band 2: 1.5217
};

// The multiplier a fleeing car runs at when the beam is not on it.
constexpr int32 UnmarkedFleeingMultiplier1616 = 0x1c000; // 1.75

// FUN_004b89e0's own factors for a CARROBBR in state 2. Ghidra drops the x87 half of that function,
// so they are read from the executable: 2.0, times the band's factor while the beam is on it.
constexpr float BurglarFleeingMultiplier = 2.0f;
constexpr float BurglarBandFactor[] = {
	1.0f / 1.66f, // band 0
	1.0f / 1.33f, // band 1
	1.0f / 1.15f, // band 2
};

constexpr float Fixed1616ToFloat = 1.0f / 65536.0f;
}

bool IsPursuitTarget(const int32 MessageId, const bool bFleeing)
{
	// FUN_0049dab0: obj[0x14] == 0x11e || (obj[5] & 8).
	return MessageId == CriminalCarMessageId || bFleeing;
}

float GetSpotlightMarkRadiusOriginalUnits(const int32 Band)
{
	if (Band < 0 || Band >= UE_ARRAY_COUNT(BandMarkRadius1616))
	{
		// FUN_004a01f0 returns without marking for any band it does not recognise, which is
		// band 3 - the beam is too long to mark anything.
		return 0.0f;
	}
	return static_cast<float>(BandMarkRadius1616[Band]) * Fixed1616ToFloat;
}

int32 AccumulateSpotlightMark(const int32 Current, const bool bLit, const bool bSpotlightActive)
{
	if (!bSpotlightActive)
	{
		// FUN_004a01f0's DAT_00503aa0 == 3 branch zeroes the counter outright. Taking the beam
		// off a car un-marks it completely rather than letting it fade.
		return 0;
	}
	if (!bLit || Current >= SpotlightMarkMax)
	{
		return Current;
	}
	return Current + SpotlightMarkStep;
}

int32 FadeSpotlightMark(const int32 Current, const int32 Ticks)
{
	return FMath::Max(0, Current - FMath::Max(0, Ticks));
}

float GetFleeingSpeedMultiplier(const bool bFleeing, const int32 SpotlightMark, const int32 Band)
{
	if (!bFleeing)
	{
		// FUN_0049d980 leaves the base speed alone unless obj[5] & 8 is set.
		return 1.0f;
	}
	if (SpotlightMark > 0 && Band >= 0 && Band < UE_ARRAY_COUNT(BandSpeedMultiplier1616))
	{
		return static_cast<float>(BandSpeedMultiplier1616[Band]) * Fixed1616ToFloat;
	}
	return static_cast<float>(UnmarkedFleeingMultiplier1616) * Fixed1616ToFloat;
}

float GetBurglarSpeedMultiplier(const EState State, const int32 SpotlightMark, const int32 Band)
{
	if (State != EState::Fleeing)
	{
		return 1.0f;
	}
	if (SpotlightMark > 0 && Band >= 0 && Band < UE_ARRAY_COUNT(BurglarBandFactor))
	{
		return BurglarFleeingMultiplier * BurglarBandFactor[Band];
	}
	return BurglarFleeingMultiplier;
}

bool AcceptsStopOrder(
	const EState State,
	const int32 SpotlightMark,
	const int32 CallerMessageId,
	const bool bAlreadyStopping)
{
	// FUN_004b89a0, in its own order.
	if (State == EState::BurglarOutside || State == EState::Leaving)
	{
		return false;
	}

	// A police caller overrides the state machine entirely - but only against a car the player
	// has actually lit up. This single test is what makes the spotlight the pursuit mechanic.
	if (CallerMessageId == PoliceCarMessageId && SpotlightMark != 0)
	{
		return true;
	}

	if (State != EState::Stopping && State != EState::SeekingBurglaryStop)
	{
		return false;
	}
	// veh[4] & 0x30: already decelerating, or already at rest.
	return !bAlreadyStopping;
}

int32 GetOfficerPersonState(const bool bHasTarget, const bool bTargetIsSpeeder)
{
	return (bHasTarget && bTargetIsSpeeder) ? OfficerStateAgainstFleeing : OfficerStateDefault;
}

bool IsWithinChaseStopOrderRange(const FIntPoint& PoliceTile, const FIntPoint& TargetTile)
{
	// FUN_004beda0(1) walks the full square ring, so a diagonal neighbour counts.
	return FMath::Abs(PoliceTile.X - TargetTile.X) <= ChaseStopOrderRings &&
		FMath::Abs(PoliceTile.Y - TargetTile.Y) <= ChaseStopOrderRings;
}

bool MayChaseArrive(const bool bHasTargetCar, const bool bTargetHalting, const bool bCriminalOnFootNear)
{
	return bHasTargetCar ? bTargetHalting : bCriminalOnFootNear;
}

bool IsBurglarAboard(const EState State, const EDoorPhase DoorPhase, const bool bDriverReturned)
{
	if (State == EState::BurglarOutside)
	{
		return bDriverReturned || DoorPhase != EDoorPhase::None;
	}
	// FUN_004b8b60 places the person as aDrOpen ends and aDrClose starts.
	return DoorPhase != EDoorPhase::ClosingForBurglary;
}

int32 GetTileStepDistance(const FIntPoint& A, const FIntPoint& B)
{
	// FUN_0049b000: octile, larger axis plus half the smaller.
	const int32 DeltaX = FMath::Abs(A.X - B.X);
	const int32 DeltaY = FMath::Abs(A.Y - B.Y);
	return DeltaY < DeltaX ? (DeltaY >> 1) + DeltaX : DeltaY + (DeltaX >> 1);
}
}
