// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

// Pure controller-routing helpers. Keeping the context switch out of the pawn makes the
// modifier behavior independently testable: the left stick must never feed turn and slide
// during the same frame.
namespace SimCopterControllerInput
{
constexpr int32 DispatchSlotCount = 4;
struct FDispatchSelection
{
	int32 ServiceIndex;
	bool bChaseSpotlight;
	const TCHAR* Label;
};
SIMCOPTERREMAKE_API FDispatchSelection GetDispatchSelection(int32 Slot);

constexpr float RadialDeadZone = 0.45f;
constexpr float TriggerPressedThreshold = 0.25f;

// The left stick both flies and selects in a wheel. When a wheel opens or closes, the direction
// the thumb already holds belongs to the old role. Held is the stick at that moment; this stays
// true until the stick centres, turns to another direction or is pushed clearly further.
SIMCOPTERREMAKE_API bool IsStickStillHeld(const FVector2D& Held, const FVector2D& Stick);

// Detect deliberate analog movement; neutral noise and held reports are not new device use.
SIMCOPTERREMAKE_API bool UpdateAnalogActivity(float Value, float& LastActiveValue);

struct SIMCOPTERREMAKE_API FFlightRouting
{
	// Original joystick percentage range. Pitch is inverted here because the original joystick
	// path expects forward stick as a negative axis (FUN_00485f50).
	int32 PitchAxisPercent = 0;
	int32 TurnAxisPercent = 0;
	int32 SlideAxisPercent = 0;

	// +1 is right, -1 is left. LB/RB are buttons, so they map to the original's slide keys.
	int32 SlideCommand = 0;

	// +1 is up, -1 is down. The flight model's collective is digital in the original even when
	// the attitude controls come from analog joystick axes.
	int32 CollectiveCommand = 0;
};

// Left stick is the analog equivalent of WASD. LB/RB slide left/right, and R3 is an analog slide
// modifier: while held, left X feeds the original joystick slide axis instead of the coordinated
// turn axis. RT is up and LT is down.
SIMCOPTERREMAKE_API FFlightRouting ResolveFlightRouting(
	float LeftStickX,
	float LeftStickY,
	bool bModifierHeld,
	float LeftTriggerValue,
	float RightTriggerValue,
	bool bSlideLeftHeld = false,
	bool bSlideRightHeld = false);

SIMCOPTERREMAKE_API FVector2D GetRadialSlotDirection(int32 Index, int32 SlotCount);

// Radial slot zero is at twelve o'clock and the remaining slots proceed clockwise. Returning
// INDEX_NONE inside the dead zone removes the highlight: release from centre does nothing.
// Stick is in screen space, like the painted wheel: up is negative Y.
SIMCOPTERREMAKE_API int32 ResolveRadialIndex(
	const FVector2D& Stick,
	int32 SlotCount,
	int32 CurrentIndex,
	float DeadZone = RadialDeadZone);
}
