// Copyright Epic Games, Inc. All Rights Reserved.

#include "Ground/SimCopterTrafficJam.h"

namespace SimCopterTrafficJam
{
float GetHeadingBlockScale(const float HeadingDot)
{
	// FUN_0049ee30: iVar11 = FixMul(otherRadius, (dot + 0x10000) >> 1).
	return FMath::Max(0.0f, (1.0f + FMath::Clamp(HeadingDot, -1.0f, 1.0f)) * 0.5f);
}

bool IsSameDirectionBlocker(const float HeadingDot, const int32 YieldCount)
{
	// FUN_0049ee30: `*(int *)(param_1 + 0x127) * 0x2666 + 0x8000 <= iVar13`.
	const float Threshold = SameDirectionDot +
		SameDirectionDotPerYield * static_cast<float>(FMath::Max(0, YieldCount));
	return HeadingDot >= Threshold;
}

float GetQueueHoldDistanceCm(
	const float FollowerRadiusCm,
	const float LeaderRadiusCm,
	const float CmPerOriginalUnit)
{
	return FMath::Max(0.0f, FollowerRadiusCm) +
		FMath::Max(0.0f, LeaderRadiusCm) +
		BlockProbeOriginalUnits * FMath::Max(0.0f, CmPerOriginalUnit);
}

float GetQueueSpeedScale(
	const float ForwardDistanceCm,
	const float HoldDistanceCm,
	const float SlowDistanceCm)
{
	if (ForwardDistanceCm <= HoldDistanceCm)
	{
		return 0.0f;
	}

	const float Band = FMath::Max(1.0f, SlowDistanceCm);
	const float Alpha = FMath::Clamp((ForwardDistanceCm - HoldDistanceCm) / Band, 0.0f, 1.0f);
	return Alpha * Alpha;
}

float GetPersonHoldDistanceCm(
	const float CarRadiusCm,
	const float PersonRadiusCm,
	const float CmPerOriginalUnit)
{
	return FMath::Max(0.0f, CarRadiusCm) +
		FMath::Max(0.0f, PersonRadiusCm) +
		(BlockProbeOriginalUnits + PersonBlockPaddingOriginalUnits) * FMath::Max(0.0f, CmPerOriginalUnit);
}

float GetPersonBlockHalfWidthCm(
	const float CarBodyHalfWidthCm,
	const float PersonRadiusCm,
	const float CmPerOriginalUnit)
{
	return FMath::Max(0.0f, PersonRadiusCm) + FMath::Max(
		PersonBlockPaddingOriginalUnits * FMath::Max(0.0f, CmPerOriginalUnit),
		CarBodyHalfWidthCm);
}

float GetDistanceAlongPathCm(
	const TConstArrayView<FVector2D> Path,
	const FVector2D& Point,
	const float HalfWidthCm)
{
	float Travelled = 0.0f;
	for (int32 Index = 0; Index + 1 < Path.Num(); ++Index)
	{
		const FVector2D Segment = Path[Index + 1] - Path[Index];
		const float Length = static_cast<float>(Segment.Size());
		if (Length <= KINDA_SMALL_NUMBER)
		{
			continue;
		}

		const FVector2D Direction = Segment / Length;
		const FVector2D ToPoint = Point - Path[Index];
		const float Along = static_cast<float>(FVector2D::DotProduct(ToPoint, Direction));
		const float Lateral = static_cast<float>(FMath::Abs(FVector2D::CrossProduct(Direction, ToPoint)));
		if (Along >= 0.0f && Along <= Length && Lateral <= HalfWidthCm)
		{
			return Travelled + Along;
		}
		Travelled += Length;
	}
	return -1.0f;
}

float GetStoppingSpeedScale(const float GapCm, const float BrakingDistanceCm)
{
	return FMath::Sqrt(FMath::Clamp(GapCm / FMath::Max(1.0f, BrakingDistanceCm), 0.0f, 1.0f));
}

float GetDistanceToCarAheadCm(
	const TConstArrayView<FVector2D> Path,
	const FVector2D& OtherLocation,
	const FVector2D& OtherHeading,
	const float RadiiSumCm)
{
	float Travelled = 0.0f;
	for (int32 Index = 0; Index + 1 < Path.Num(); ++Index)
	{
		const FVector2D Segment = Path[Index + 1] - Path[Index];
		const float Length = static_cast<float>(Segment.Size());
		if (Length <= KINDA_SMALL_NUMBER)
		{
			continue;
		}

		const float HeadingDot = static_cast<float>(FVector2D::DotProduct(Segment / Length, OtherHeading));
		if (IsSameDirectionBlocker(HeadingDot, /*YieldCount=*/0))
		{
			const FVector2D Points[] = { Path[Index], Path[Index + 1] };
			const float Along = GetDistanceAlongPathCm(
				Points, OtherLocation, RadiiSumCm * GetHeadingBlockScale(HeadingDot));
			if (Along >= 0.0f)
			{
				return Travelled + Along;
			}
		}
		Travelled += Length;
	}
	return -1.0f;
}

void RemoveCircularWaits(TArray<FCarWait>& Waits, const int32 NumCars)
{
	TArray<TArray<int32>> BlockersByCar;
	BlockersByCar.SetNum(NumCars);
	TArray<FCarWait> Kept;
	Kept.Reserve(Waits.Num());

	for (const FCarWait& Wait : Waits)
	{
		// Does the blocker already wait for this car, directly or through others?
		bool bCircular = false;
		TArray<int32> Pending;
		TSet<int32> Seen;
		Pending.Add(Wait.Blocker);
		while (Pending.Num() > 0 && !bCircular)
		{
			const int32 Car = Pending.Pop();
			if (Seen.Contains(Car))
			{
				continue;
			}
			Seen.Add(Car);
			bCircular = Car == Wait.Waiter;
			for (const int32 Next : BlockersByCar[Car])
			{
				Pending.Add(Next);
			}
		}
		if (!bCircular)
		{
			BlockersByCar[Wait.Waiter].Add(Wait.Blocker);
			Kept.Add(Wait);
		}
	}
	Waits = MoveTemp(Kept);
}

EBlockedCarAction GetBlockedCarAction(
	const float HeldSeconds,
	const bool bBehindJammedCar,
	const bool bBehindHelicopter,
	const int32 DifficultyTier,
	const int32 Roll)
{
	if (bBehindJammedCar && HeldSeconds > JoinJamHeldSeconds)
	{
		return (Roll & 1) == 0 ? EBlockedCarAction::JoinJam : EBlockedCarAction::TurnAround;
	}
	if (HeldSeconds <= (bBehindHelicopter ? HelicopterHeldSeconds : RerouteHeldSeconds))
	{
		return EBlockedCarAction::Wait;
	}
	return Roll % (0x40 >> FMath::Clamp(DifficultyTier, 0, 6)) == 0
		? EBlockedCarAction::StartJam
		: EBlockedCarAction::TurnAround;
}

bool CanTurnAroundOnTile(const uint8 BuildingId)
{
	return BuildingId < 0x23 || BuildingId > 0x2B;
}

float GetSpeedScaleForWaitingTurn(
	const float DistanceAheadCm,
	const float HalfLengthCm,
	const float OtherHalfLengthCm,
	const float TurnRadiusCm,
	const float BrakingDistanceCm)
{
	constexpr float MarginCm = 40.0f;
	const float Reach = HalfLengthCm + OtherHalfLengthCm + TurnRadiusCm;
	return DistanceAheadCm < Reach
		? 1.0f
		: GetStoppingSpeedScale(DistanceAheadCm - Reach - MarginCm, BrakingDistanceCm);
}

bool IsInTurningSpace(
	const FVector2D& ToOther,
	const FVector2D& Heading,
	const float HalfLengthCm,
	const float OtherHalfLengthCm,
	const float TurnRadiusCm)
{
	// The other lane is two radii away, and a car in it reaches about half a lane further. The bonnet
	// swings one radius ahead, and the car ends up beside where it started.
	const double Along = FVector2D::DotProduct(ToOther, Heading);
	const double Lateral = FMath::Abs(FVector2D::CrossProduct(Heading, ToOther));
	const double Reach = HalfLengthCm + OtherHalfLengthCm + TurnRadiusCm;
	return Lateral < TurnRadiusCm * 3.0 && FMath::Abs(Along) < Reach;
}
}
