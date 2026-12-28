# SimCopter water gameplay

*"Water/bucket/cannon gameplay — the douse comes from particle impact (strength = `(5.0 - life) / 5.0`), never from the bucket; plan at Docs/WaterGameplayDecompilePlan.md"*

*Recorded 2026-07-24; ported into the repo 2026-07-29.*

**Scoped 2026-07-24; full plan at repo `Docs/WaterGameplayDecompilePlan.md`.**
The remake's bucket fill/dump is a hand-written approximation, not a port. Traps
worth keeping out of band:

- **The bucket never douses.** `FUN_00488060` emits ONE type-6 particle per
  frame; `FUN_00490690` (the only caller of `FUN_004a50c0`) douses when that
  particle hits a burning cell. It is handed the remaining life
  (`p[1]`, starts `0x50000` = 5.0s, decays by the frame delta), quartered for
  bucket water (flag `0x40`) and full for cannon water (flag `0x20`), and uses
  `(0x50000 - that) / 0x50000` as the strength, on the first flame in range only.
  Only the cell the drop landed in is searched: the building's own footprint, never the street or
  the building next door, even when they are inside Fire Radius.
  So a drop gets **stronger** as it flies, and cannon water is weak up close. An
  earlier note here said the opposite and the port followed it. A per-frame douse from the bucket
  position cannot reproduce any of that.
- **There is a water cannon**, entirely absent from the remake: input action
  `0x10`, capability bit `DAT_00504060 & 0x10`, emitter `heli[0x57] = 5`, muzzle
  speed = Cannon Force, drains half the dump rate. Shares the emitter slot with
  the Apache's weapons.
- Water is **pounds** in `heli[0x74]`, capped at heli.twk Ctrl8 `Max Load`, and
  fill/dump rates are applied **per frame with no delta scaling**.
  The remake spends them on a fixed 1/30 s clock (`FWaterTankClock`, `TankFrame1616`, one drop
  per tick), never on the flight substep: that emptied the tank at least twice too fast. 30 fps
  is a chosen reference: `FUN_00449850` has no frame limiter, so the original's rate followed the
  computer. Droplet flight stays on its own 0.05 s step (`SimulationStep1616`).
- Fill needs all three of: bucket is the deployed attachment (`heli[0x70]==0`),
  bucket Y under `FUN_004ae7a0` + `0x20000`, and `DAT_005bde80[tile] < 10`
  (that grid writes 0/5 for water+shore, `0x10`+ for land).
- The rope is a **20-node chain** (`FUN_0046ec60(0x14,0x78,...)`) with two end
  models, GEO `0x141`/`0x142`; its swing velocity times Water Throw is what
  scatters dumped water sideways.
- **Water is not solid to the rope.** `FUN_004883a0` stops nodes at the `FUN_004ae7a0`
  surface and only tests placed objects. The water quads share the terrain mesh, so a sweep
  that includes it parks the bucket two units up, exactly on the fill tolerance.
- Scooping picks up a **person** (`FUN_004c0c40`), released with behaviour
  `0x125` when the bucket empties.
- Blocked the same way as [[simcopter-mission-system]]'s fire damage: bucket
  strikes route through `FUN_0049a4f0` modes `0x11`/`0x12` into `DAT_0058d728`.
- **The water gauge is solved and ported (2026-07-31).** Its owner is not missing,
  it is in the Ghidra gap after `FUN_00454ee0` - read it out of the bytes, not the
  exports. The flap tick `0x00455300` computes `heli[0x74] * 11 / maxLoad[type]`
  every fourth frame and `0x00455700` repaints **eleven 5x10 cells from page
  (16, 43)** out of `WATERGGE.BMP`, which is exactly 15x10: full water | meniscus |
  empty. The row is `level` full cells, then **one** meniscus (skipped when the tank
  is full), then empties. Unlike flap3's canister lamps, all three states have to be
  drawn - `flap0.bmp` ships the *empty* gauge with the meniscus printed at x 16, so a
  partly full tank has to paint over it. Divide by the **heli.twk** max load, not the
  static table's. See [[simcopter-cockpit-flaps]].
