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

Checked in a simulation outside Unreal, 225 to 515 cm/s at 20 to 144 fps: no sideways motion, no
circles, and no wider off the centre line than before. Diagonal road tiles were not simulated.

Related: [[simcopter-traffic-jam-queue]].
