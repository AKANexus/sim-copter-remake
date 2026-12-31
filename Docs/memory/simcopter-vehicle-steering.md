# SimCopter vehicle steering: cars go where they point

*"Position and rotation come from one table entry, so a car cannot slide."*

*Recorded 2026-12-30.*

In the original, `FUN_0049e700` reads the car's position and its rotation from the same entry of a
fixed path through the tile, and moves it along that entry's direction. There is no sideways motion.

The remake's cars steer freely between road nodes. `UpdateMovement` used to turn the body at
420 deg/s but ease the velocity **vector** at 3/s, so the nose finished a turn in about 0.2 s and the
car kept sliding for about a second. Now only the speed is eased, and the car moves along its own yaw
(`Ground/SimCopterVehicleSteering.h`). The curve itself is the remake's (DIVERGENCE), as before.

**Trap:** a car that cannot slide can miss a target. If a node ends up beside or behind it, it drives a
full circle to get back. `HasPassedTarget`, used by `IsNearMoveTarget`, counts such a node as reached.
Two turns on neighbouring tiles always need it.

**The lane has to end where it meets the next one.** The guidance line used to run from the lane at
one tile to a point offset only for the *outgoing* road. Before a turn towards the kerb that point is
on the centre line, so a car drifted out over the whole last tile and then turned back across, like a
lorry. `MakeVehicleRouteTargetLocation` now ends at the corner of the two lanes
(`GetLaneCornerOffset`). On corner tiles (`0x23`-`0x26`), whose road is drawn diagonally from edge to
edge, the lane bends twice, and `TryMakeVehicleLaneGuidanceTarget` follows both parts. The old corner
clips made up for the sliding and are gone (they also had left and right swapped). Dispatched vehicles
get the same guidance; they are not in `VehicleAgents`.

Checked in a simulation outside Unreal, 200 to 515 cm/s at 20 to 144 fps, on ordinary turns, corner
tiles, staircases and U-turns: no sideways motion, no circles, never outside the lane before a turn,
and at most 41 cm inside it in the curve.

Related: [[simcopter-traffic-jam-queue]].
