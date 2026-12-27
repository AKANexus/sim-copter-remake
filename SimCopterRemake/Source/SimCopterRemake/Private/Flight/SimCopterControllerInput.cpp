// Copyright Epic Games, Inc. All Rights Reserved.

#include "Flight/SimCopterControllerInput.h"
#include "Ground/SimCopterDispatch.h"

namespace SimCopterControllerInput
{
FDispatchSelection GetDispatchSelection(const int32 Slot)
{
	using SimCopterDispatch::EService;
	static const FDispatchSelection Entries[DispatchSlotCount] = {
		{static_cast<int32>(EService::FireTruck), false, TEXT("Fire Truck")},
		{static_cast<int32>(EService::Police), false, TEXT("Police")},
		{static_cast<int32>(EService::Ambulance), false, TEXT("Ambulance")},
		{static_cast<int32>(EService::Police), true, TEXT("Police (Chase)")},
	};
	return Slot >= 0 && Slot < DispatchSlotCount ? Entries[Slot] : FDispatchSelection{INDEX_NONE, false, TEXT("")};
}

bool UpdateAnalogActivity(const float Value, float& LastActiveValue)
{
	const bool bActive = FMath::Abs(Value) > 0.25f && FMath::Abs(Value - LastActiveValue) > 0.1f;
	// Accumulate small movements against the last meaningful position, not the previous frame.
	if (bActive || FMath::Abs(Value) < 0.15f) LastActiveValue = Value;
	return bActive;
}

bool IsStickStillHeld(const FVector2D& Held, const FVector2D& Stick)
{
	constexpr double CentredSize = 0.15;
	constexpr double PushedFurther = 0.3;
	constexpr double SameDirectionCosine = 0.866; // Within 30 degrees.
	const double HeldSize = Held.Size();
	const double StickSize = Stick.Size();
	return HeldSize >= CentredSize && StickSize >= CentredSize &&
		StickSize <= HeldSize + PushedFurther &&
		FVector2D::DotProduct(Held, Stick) >= SameDirectionCosine * HeldSize * StickSize;
}

FFlightRouting ResolveFlightRouting(
	const float LeftStickX,
	const float LeftStickY,
	const bool bModifierHeld,
	const float LeftTriggerValue,
	const float RightTriggerValue,
	const bool bSlideLeftHeld,
	const bool bSlideRightHeld)
{
	FFlightRouting Routing;
	const float ClampedLeftX = FMath::Clamp(LeftStickX, -1.0f, 1.0f);
	const float ClampedLeftY = FMath::Clamp(LeftStickY, -1.0f, 1.0f);
	Routing.PitchAxisPercent = FMath::RoundToInt(-ClampedLeftY * 100.0f);

	if (bModifierHeld)
	{
		// Analog alternative to LB/RB: R3 leaves the left stick free, so its X axis feeds the
		// original joystick slide.
		Routing.SlideAxisPercent = FMath::RoundToInt(ClampedLeftX * 100.0f);
	}
	else
	{
		Routing.TurnAxisPercent = FMath::RoundToInt(ClampedLeftX * 100.0f);
	}

	Routing.SlideCommand = (bSlideRightHeld ? 1 : 0) - (bSlideLeftHeld ? 1 : 0);

	const bool bRightTriggerHeld =
		FMath::Clamp(RightTriggerValue, 0.0f, 1.0f) > TriggerPressedThreshold;
	Routing.CollectiveCommand =
		(bRightTriggerHeld ? 1 : 0) -
		(FMath::Clamp(LeftTriggerValue, 0.0f, 1.0f) > TriggerPressedThreshold ? 1 : 0);

	return Routing;
}

FVector2D GetRadialSlotDirection(const int32 Index, const int32 SlotCount)
{
	if (SlotCount <= 0) return FVector2D::ZeroVector;
	const float Angle = 2.0f * UE_PI * static_cast<float>(Index) / SlotCount;
	// Slate Y is down; physical gamepad Y is up. Painting and picking share this layout.
	return FVector2D(FMath::Sin(Angle), -FMath::Cos(Angle));
}

int32 ResolveRadialIndex(
	const FVector2D& Stick,
	const int32 SlotCount,
	const int32 CurrentIndex,
	const float DeadZone)
{
	if (SlotCount <= 0)
	{
		return INDEX_NONE;
	}

	const int32 SafeCurrent = FMath::Clamp(CurrentIndex, 0, SlotCount - 1);
	if (Stick.SizeSquared() < FMath::Square(FMath::Max(0.0f, DeadZone)))
	{
		return INDEX_NONE;
	}

	const FVector2D ScreenDirection = Stick;
	int32 BestIndex = SafeCurrent;
	double BestDot = -TNumericLimits<double>::Max();
	for (int32 Index = 0; Index < SlotCount; ++Index)
	{
		const double Dot = FVector2D::DotProduct(ScreenDirection, GetRadialSlotDirection(Index, SlotCount));
		if (Dot > BestDot)
		{
			BestDot = Dot;
			BestIndex = Index;
		}
	}
	return BestIndex;
}
}
