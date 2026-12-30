# Camera views

*"Three views, as in the original; what the executable does, and what the remake does differently"*

## The original

`DAT_00503aa0` is the view. `FUN_004796c0` (input action `0x15`) steps it 0, 1, 2 and back to 0, and
puts the name on screen from the string table. 3 is on foot, not a helicopter view.

| Value | Name on screen | String |
| --- | --- | --- |
| 0 | Chase #1 / #2 / #3 View (`FUN_0047ba20` cycles the three presets) | `0x2a0`-`0x2a2` |
| 1 | Cockpit View | `0x29e` |
| 2 | Overhead View | `0x29f` |

**The water cannon is visible in the original's Cockpit view.** Entering it hides the body node
`heli[0x29]` (`FUN_0046f610(node, 1)` hides). `FUN_00484d20` shows the cannon node `heli[0x28]`
whenever equipment bit `0x10` is set, with no test of the view, and copies the body's transform onto
it every frame. The bracket and the cable follow the same rule. This is from the decompile, not from
watching the original run.

## The remake

Chase, Top down, Cockpit. The order and both gimbals are remake choices.

- **`ESimCopterCameraMode` skips value 1.** It was an Orbit view, and the values are written into
  saves. `CameraModeFromSavedValue` turns it into Chase. The per-view arrays keep four slots because
  the save writes the pan array whole.
- **Top down** hangs level under the belly, so its pitch limit is the real horizon. The hull and
  rotors are hidden: at the horizon, half the screen is above it. Everything hidden there
  still casts its shadow. That is `SetCastHiddenShadow`, set on each component, because neither
  visibility nor that flag reaches the attached parts. Cockpit hides the hull without it.
- **The Top down crosshair is on the surface plumb below the cable**, not at a fixed distance. The
  camera sits ahead of the cable, so any other depth marks a different spot.
- **Cockpit** is ahead of the nose, in front of the real muzzle. `ResolveToolMuzzle` moves the start
  of a shot forward along the firing line in that view, or spray and tracers cross the lens.
- **The water cannon turns with the Cockpit camera**, barrel, jet and crosshair
  (`ResolveWaterCannonMuzzle`). The original fires it along the body's forward axis. Tear gas and the
  Apache weapons still do that, so the crosshair moves with the camera only when the cannon is the
  selected tool. The helicopter's own speed is added along the airframe, not along the barrel.
- Limits are `CockpitGimbalYawLimitDeg` and `CockpitGimbalPitchLimitDeg` on the pawn.
- **The spotlight follows the camera through `ShouldSpotlightFollowCamera`.** The aim is the point in
  the middle of the screen, traced from the camera, so it is right from a boom view too. The pilot's
  own aim is not touched meanwhile and comes back when the condition ends.
- **Do not decide anything about the simulation from a component's visibility.** The harness cable
  used to pick its anchor by whether the bracket was drawn, so changing view moved the cable.
- The engine viewport negates `Gamepad_RightY`: stick up arrives as -1.
