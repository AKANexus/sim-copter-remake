// Copyright Epic Games, Inc. All Rights Reserved.

#include "Ground/SimCopterVehicleSteering.h"

namespace SimCopterVehicleSteering
{
float GetSteeredYawDegrees(
	const float YawDegrees,
	const float DesiredYawDegrees,
	const float TravelCm,
	const float DistanceToTargetCm)
{
	const float Radius = FMath::Max(1.0f, FMath::Min(TurnRadiusCm, DistanceToTargetCm * 0.5f));
	const float MaxStep = FMath::RadiansToDegrees(FMath::Max(0.0f, TravelCm) / Radius);
	return YawDegrees + FMath::Clamp(
		FMath::FindDeltaAngleDegrees(YawDegrees, DesiredYawDegrees), -MaxStep, MaxStep);
}

bool HasPassedTarget(const FVector2D& ToTarget, const FVector2D& Forward)
{
	return ToTarget.SizeSquared() <= FMath::Square(PassedTargetDistanceCm) &&
		FVector2D::DotProduct(ToTarget, Forward) <= 0.0;
}

FVector2D GetLaneCornerOffset(const FVector2D& Incoming, const FVector2D& Outgoing, const float LaneOffsetCm)
{
	const double Spread = FMath::Max(0.1, 1.0 + FVector2D::DotProduct(Incoming, Outgoing));
	return FVector2D(-Incoming.Y - Outgoing.Y, Incoming.X + Outgoing.X) * (LaneOffsetCm / Spread);
}
}
