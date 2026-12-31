// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

// Queuing behind a traffic jam, decoded from the original's vehicle move core.
//
// FUN_0049be50 is the per-tick "advance along the road" routine every vehicle in the original
// runs. The step it wants to take is offered to FUN_0049ee30, which answers with a result code and,
// when it refuses, the thing that is in the way. The whole of the original's traffic-jam behaviour
// falls out of two properties of that pair:
//
//   1. A BLOCKED CAR DOES NOT MOVE. Any result but 0 skips the advance entirely; FUN_0049be50
//      accumulates the held time at veh+0xaf and does nothing else until it reaches 20 s
//      (0x140001), when an ordinary car turns round (FUN_0049ea70) or rolls the
//      1-in-(0x40 >> difficulty) that raises a jam mission. There is no nudging, no lane
//      change and no backing up anywhere in it. Cars stack up nose to tail behind whatever stopped,
//      which is what a SimCopter jam looks like.
//
//   2. ONLY SAME-DIRECTION TRAFFIC BLOCKS. FUN_0049ee30 measures the two cars' headings against
//      each other (a dot product of their 16.16 direction vectors) and uses it twice: the effective
//      blocking radius is scaled by (1 + dot) / 2, and the forward probe additionally requires
//      `veh[0x127] * 0x2666 + 0x8000 <= dot`. A car coming the other way therefore has a blocking
//      radius of zero and is ignored outright - so a queue down one side of the street never stops
//      the other side, while two cars sharing a heading can never slip past one another.
//
// veh+0x127 is a pass for the tile a car is on; FUN_0049e270 clears it on the next one. Any value but
// 0 lets the car onto an occupied junction. It goes up when a car on one junction tile moves on to
// another, when two cars touch, and when the megaphone reaches a car that has been stuck for 5 seconds
// and cannot turn round (FUN_0049d7e0). It never goes up from waiting. Because it also sits on the left
// of that test, it makes the car stricter about what counts as a blocker.
//
// Functions:
//
//   FUN_0049be50  the per-tick vehicle update: the horn, the held-time accumulator at veh+0xaf,
//                 and the reroute / jam roll once it runs out.
//   FUN_0049ee30  the move core. The probe point tested for a blocker is
//                 pos + heading * (radius + 5 units); the tile lookup takes another 8 units.
//                 Result 0 = clear, 1 = an intersection another car holds, 4 = blocked by a
//                 vehicle, 3/5/6/7 = people and static objects, 0xc = a pass-through overlap.
//   FUN_004a22e0  the touch handler the current-position overlap calls, already ported as
//                 ASimCopterTrafficSystemActor::ApplyCollisionCarFireRoll.
namespace SimCopterTrafficJam
{
// FUN_0049ee30's probe: the point tested for a blocker is the car's own position advanced along its
// heading by its collision radius plus five units. A car therefore comes to rest with its centre
// one of its own radii, plus five units, plus the leader's radius behind the leader's centre.
constexpr float BlockProbeOriginalUnits = 5.0f;

// The same probe adds eight more units before it looks up which tile to search. Not used by the
// remake's queue (which searches agents, not tile lists) but it is the reason a car notices the
// next tile's occupants slightly before it reaches them.
constexpr float TileProbeOriginalUnits = 8.0f;

// The 0x8000 / 0x2666 pair in `veh[0x127] * 0x2666 + 0x8000 <= dot`, in 16.16.
constexpr float SameDirectionDot = 0.5f;
constexpr float SameDirectionDotPerYield = 0.15f;

// veh+0xaf thresholds in seconds. DAT_005039a0 is the frame delta in 16.16 seconds (clamped to
// 0xccc = 0.05 s), so the accumulator is plain seconds: 0x50000 and 0x140001.
constexpr float HornHeldSeconds = 5.0f;
constexpr float RerouteHeldSeconds = 20.0f;

// FUN_0049be50's two horn rolls. A car flying the jam flag 0x200 takes its own branch at the top of
// the function and rolls rand() & 0xf every update; anything else that has merely been held longer
// than HornHeldSeconds rolls rand() & 0x3f.
constexpr int32 JammedHornOneIn = 16;
constexpr int32 HeldHornOneIn = 64;

// (1 + dot) / 2, clamped at zero. A car on the same heading has to respect the leader's full
// radius, one crossing perpendicular respects half of it, and one coming the other way respects
// none of it.
SIMCOPTERREMAKE_API float GetHeadingBlockScale(float HeadingDot);

// `veh[0x127] * 0x2666 + 0x8000 <= dot`: is that car in front actually going my way? YieldCount is
// the original's veh+0x127. A car queued in a jam has none, so the remake passes 0 and gets the
// plain 60-degree cone.
SIMCOPTERREMAKE_API bool IsSameDirectionBlocker(float HeadingDot, int32 YieldCount);

// Centre-to-centre distance a follower holds behind the car in front of it, from FUN_0049ee30's
// probe: my radius + 5 units + the leader's radius. Pass half the length of the bodies, not the
// remake's collision radius, which is much shorter than a car.
SIMCOPTERREMAKE_API float GetQueueHoldDistanceCm(
	float FollowerRadiusCm,
	float LeaderRadiusCm,
	float CmPerOriginalUnit);

// Speed scale for a follower whose leader's centre is ForwardDistanceCm ahead along its heading.
//
// DIVERGENCE, and a deliberate one: the original is physics-less and binary - the car either takes
// its whole step or takes none of it, so it stops dead the frame the probe reports a blocker. The
// remake's cars carry velocity, so a hard zero would be a visible snap and any braking at all
// overshoots a stop line placed exactly at the hold distance. This spends the approach band
// quadratically instead, which is already slow well before the hold distance and reaches zero at
// it, so the queue closes up smoothly and still parks at the original's spacing.
SIMCOPTERREMAKE_API float GetQueueSpeedScale(
	float ForwardDistanceCm,
	float HoldDistanceCm,
	float SlowDistanceCm);

// --- People in the road --------------------------------------------------------------------------
//
// FUN_0049ee30 walks the same tile lists for people as for cars. Anything there without the vehicle
// flag 0x10 blocks outright - a person (flag 8) is result 3 - with no heading test, and
// FUN_0049be50 answers it like every other block: the car does not move. It never steers round.

// `iVar11 = puVar1[4] + 0x20000`: the original's allowance on top of the person's own radius.
constexpr float PersonBlockPaddingOriginalUnits = 2.0f;

// Centre-to-centre distance a car holds in front of somebody: the probe's reach plus the person's
// padded radius.
SIMCOPTERREMAKE_API float GetPersonHoldDistanceCm(
	float CarRadiusCm,
	float PersonRadiusCm,
	float CmPerOriginalUnit);

// Half the width of road a person has to be standing in to block a car. The original uses the
// padded radius alone; the remake's cars can also hit people, so it is never narrower than the
// bodywork that would.
SIMCOPTERREMAKE_API float GetPersonBlockHalfWidthCm(
	float CarBodyHalfWidthCm,
	float PersonRadiusCm,
	float CmPerOriginalUnit);

// How far along Path (the road the car is about to drive, starting at the car) Point is, or a
// negative number if it is further than HalfWidthCm to either side of all of it.
//
// DIVERGENCE: the original only tests one point just ahead, because its cars stop within the frame.
// The remake's need room to brake, and looking further along the car's heading instead of along its
// route would stop it for people on the pavement at every corner.
SIMCOPTERREMAKE_API float GetDistanceAlongPathCm(
	TConstArrayView<FVector2D> Path,
	const FVector2D& Point,
	float HalfWidthCm);

// The fraction of its speed a car may keep with GapCm left before the point it has to stop at.
// The square root is what constant braking looks like, so the car arrives at the stop instead of
// creeping towards it.
SIMCOPTERREMAKE_API float GetStoppingSpeedScale(float GapCm, float BrakingDistanceCm);

// --- The car in front ----------------------------------------------------------------------------

// Route distance from a car to another one ahead of it, or a negative number if the other is not in
// its way. Same rules as FUN_0049ee30: only cars going the same way count, and the room they take up
// shrinks with the angle between the two.
//
// DIVERGENCE: "the same way" is measured against the route at the point where the other car is, not
// against this car's heading. The remake's cars start to brake far enough back for the road to have
// turned in between.
SIMCOPTERREMAKE_API float GetDistanceToCarAheadCm(
	TConstArrayView<FVector2D> Path,
	const FVector2D& OtherLocation,
	const FVector2D& OtherHeading,
	float RadiiSumCm);

// One car waiting for another. Both are indices into the caller's list of cars.
struct FCarWait
{
	int32 Waiter = 0;
	int32 Blocker = 0;
	float SpeedScale = 1.0f;
	// It waits for its turn at a junction rather than behind the other car.
	bool bJunction = false;
};

// Drops every wait that would close a circle of cars all waiting for one another, so that at least
// one of them can always go. Earlier entries win.
//
// DIVERGENCE: the original has no such check. Its cars only leave a deadlock by the U-turn after 20
// seconds.
SIMCOPTERREMAKE_API void RemoveCircularWaits(TArray<FCarWait>& Waits, int32 NumCars);

// --- Junctions -----------------------------------------------------------------------------------
//
// FUN_0049ee30, result 1: a car does not drive onto a junction tile (0x27 to 0x2b) while any other
// vehicle is on it, whichever way that one is going. A car already on a junction ignores the rule, so
// it can always leave, and so do police cars, ambulances and fire engines.

// Centre to tile edge: the car stops where the tile probe (half its length + 5 units + 8 units) would
// reach the junction.
SIMCOPTERREMAKE_API float GetJunctionHoldDistanceCm(float CarHalfLengthCm, float CmPerOriginalUnit);

// How far along Path the square tile begins, 0 if the path starts on it, or a negative number if the
// path never gets there. Path and TileCenter are in the city's own axes.
SIMCOPTERREMAKE_API float GetDistanceToTileCm(
	TConstArrayView<FVector2D> Path,
	const FVector2D& TileCenter,
	float TileHalfSizeCm);

// The first car in line on one of the roads into a free or busy junction.
struct FJunctionCar
{
	float DistanceCm = 0.0f;
	// How long it has been first in line without getting its turn.
	float WaitSeconds = 0.0f;
	bool bHasTurn = false;
	// Police car, ambulance or fire engine.
	bool bService = false;
	// Somebody on foot or the helicopter is in its way, so it could not use its turn.
	bool bHeldUp = false;
};

// Index of the car that goes next, or INDEX_NONE.
//
// DIVERGENCE: the original needs no such choice, because its cars stop within the frame: whichever
// moves onto the tile first has it. The remake's need room to brake, so it is settled beforehand. A car
// keeps its turn until it has used it; the next one goes to whoever has waited longest.
SIMCOPTERREMAKE_API int32 ChooseNextAtJunction(TConstArrayView<FJunctionCar> Cars);

// --- Blocked for too long ------------------------------------------------------------------------
//
// What an ordinary car does about being blocked (FUN_0049be50). The held time at veh+0xaf starts
// over as soon as the car moves; until it moves, the dice are rolled again on every update.

// 0x20000: behind a car that is part of a jam (flag 0x200).
constexpr float JoinJamHeldSeconds = 2.0f;
// 0x1e0001: behind the player's helicopter (result 7). Everything else is RerouteHeldSeconds.
constexpr float HelicopterHeldSeconds = 30.0f;
// The original's longest frame, 0xccc. Rolling at that rate keeps the odds independent of the
// remake's frame rate.
constexpr float BlockedRollSeconds = 0.05f;
// FUN_004a2240: a car that would start a jam joins the one within three rings of tiles instead.
constexpr int32 JoinNearbyJamRings = 3;

enum class EBlockedCarAction : uint8
{
	Wait,
	TurnAround, // FUN_0049ea70 and FUN_0049e9a0, if there is room for it
	JoinJam,    // FUN_0049fe30 with the jam of the car in front
	StartJam    // FUN_004a9a10(0x800), or the jam next door
};

// Roll is any non-negative random number.
SIMCOPTERREMAKE_API EBlockedCarAction GetBlockedCarAction(
	float HeldSeconds,
	bool bBehindJammedCar,
	bool bBehindHelicopter,
	int32 DifficultyTier,
	int32 Roll);

// FUN_0049ea70: no U-turn on bends, junctions or crossroads (0x23 to 0x2b).
SIMCOPTERREMAKE_API bool CanTurnAroundOnTile(uint8 BuildingId);

// --- Making way ----------------------------------------------------------------------------------

// FUN_0049ed20: a car that is told to stop first moves up to 0xd0000 to the side.
constexpr float PullOverOriginalUnits = 13.0f;
// FUN_0049e0c0: it drives on 0x40000 after the last order.
constexpr float PullOverWaitSeconds = 4.0f;
// CHANGE, not in the original: a car that has stood aside this long drives on, and takes no further
// order until the police car (or whoever gave it) is gone.
constexpr float MaxPulledOverSeconds = 10.0f;

// --- CHANGE, not in the original: police clear their own way --------------------------------------

// How long traffic holds a police car up before it starts to move the cars in front of it.
constexpr float PoliceHeldUpSeconds = 1.5f;
// How often it then sees to a car.
constexpr float PoliceClearWaySeconds = 0.5f;
// A car that police told to turn round, and that has no room yet, holds the oncoming lane this long.
constexpr float TurnWaitSeconds = 2.0f;

// The speed left to an oncoming car, when DistanceAheadCm away along its road a car waits to turn round.
// It stops just short of the space the turn needs (IsInTurningSpace). One already in it drives on out.
SIMCOPTERREMAKE_API float GetSpeedScaleForWaitingTurn(
	float DistanceAheadCm,
	float HalfLengthCm,
	float OtherHalfLengthCm,
	float TurnRadiusCm,
	float BrakingDistanceCm);

// Is another car, whatever it is doing, standing on the piece of road a car drives over when it turns
// round? Not in the original, where the car changes lanes on the spot (FUN_0049e9a0).
// Cars going the same way are not asked about: they are in the lane it leaves.
SIMCOPTERREMAKE_API bool IsInTurningSpace(
	const FVector2D& ToOther,
	const FVector2D& Heading,
	float HalfLengthCm,
	float OtherHalfLengthCm,
	float TurnRadiusCm);

// A turn that takes longer than this has gone wrong, and the car goes back to the normal rules.
constexpr float MaxTurnRoundSeconds = 6.0f;
// The turn is over once the car points this much the other way.
constexpr float TurnRoundDoneDot = 0.9f;
}
