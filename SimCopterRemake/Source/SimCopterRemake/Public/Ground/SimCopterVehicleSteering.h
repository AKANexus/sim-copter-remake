// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

// Driving where the car points.
//
// In the original the two cannot disagree: FUN_0049e700 takes the car's position and its rotation
// from the same entry of a fixed path through the tile, and moves it along that entry's direction.
//
// DIVERGENCE: the remake's cars steer freely between road nodes instead of following those paths.
// What is kept is the result. A car only ever moves along its own heading, and it turns by driving
// round a curve, so it cannot turn on the spot either.
namespace SimCopterVehicleSteering
{
// The tightest curve a car drives. Half the distance between the two lanes, so that a U-turn at a
// dead end comes out in the other lane.
constexpr float TurnRadiusCm = 80.0f;

// How far to the side of a passed node a car may be and still count as having reached it.
constexpr float PassedTargetDistanceCm = 180.0f;

// The new yaw, in degrees, after driving TravelCm towards something DistanceToTargetCm away in the
// direction of DesiredYawDegrees. The curve tightens for a target that is too close for
// TurnRadiusCm; without that the car would circle it for ever.
SIMCOPTERREMAKE_API float GetSteeredYawDegrees(
	float YawDegrees,
	float DesiredYawDegrees,
	float TravelCm,
	float DistanceToTargetCm);

// Is the target beside or behind the car, and close? Then turning back for it would be a full circle
// in the middle of the road, and the car should carry on to the next one.
SIMCOPTERREMAKE_API bool HasPassedTarget(const FVector2D& ToTarget, const FVector2D& Forward);

// Where the lane of one straight road meets the lane of the next, relative to where the two centre
// lines meet. Directions are unit vectors in the city's local space, where a car keeps to (-Y, X) of
// its direction of travel. Not meant for a U-turn, where the two lanes never meet.
SIMCOPTERREMAKE_API FVector2D GetLaneCornerOffset(
	const FVector2D& Incoming,
	const FVector2D& Outgoing,
	float LaneOffsetCm);
}
