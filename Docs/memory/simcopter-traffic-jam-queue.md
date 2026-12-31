# SimCopter traffic jams: cars queue, they do not manoeuvre

*"A blocked car does not move, and only same-direction traffic blocks."*

*Recorded 2026-08-06.*

## A jam grows, and every car in it is freed on its own (2026-12-30)

- **Joining.** Two seconds behind a car with the jam flag, half of the cars join its jam
  (`FUN_0049fe30`, event 0x19) and the other half try to turn round. The dice are rolled on every
  update, so a car with no room to turn joins almost at once. **The third car turns a background jam
  into a mission** (`JamCarCount >= 3`).
- **Starting.** Anything else that blocks a car for 20 s (30 s for the helicopter) rolls
  `1 in (0x40 >> tier)`: a new jam, or the one within three rings if there is one (`FUN_004a2240`).
- **Turning round** (`FUN_0049ea70`, `FUN_0049e9a0`): not on tiles `0x23`-`0x2b`, and not while a car
  on this tile or the one half a tile ahead is oncoming or crossing.
- **Freeing.** One car at a time, event 0x1b each: the megaphone (`FUN_0049d7e0`), water
  (`FUN_0049d660`), or a service vehicle touching it (`FUN_004a22e0`). The jam is over when as many
  have been freed as joined. The megaphone also makes a car that is merely stuck turn round.

- **Announcing.** A jam of one or two cars is silent, and neither the map nor the mission list shows it
  (`FUN_004a7a10` returns before the message for category 2). The third car brings the message, the
  voice, the map and the list together (`FUN_004a89c0`, event 0x19).
- **Turning round.** The original swaps lanes on the spot (`FUN_0049e9a0`); here the car drives round. So
  it needs the space free, also of standing cars (`IsInTurningSpace`), and while `TurnRoundSeconds` runs
  it waits for nobody and everybody waits for it. Without that it met a car half way and blocked both lanes.
- **Ending** (`FUN_004a73e0`). Only a background jam dissolves after 90 s. From the third car on it is a
  mission: it nags with event 0x2d and ends when every car is free. The remake had no such test, so the
  mission completed one frame after the third car and left its cars jammed for good.

A jammed car is never removed for distance, and one that disappears any other way counts as freed.

Port: `ResolveBlockedCars`, `ReleaseJammedCar`, `TryTurnAround`; tests `SimCopter.Traffic.BlockedCar`,
`SimCopter.Missions.TrafficJamLastsUntilEveryCarIsFree`.

## One car at a time on a junction (2026-12-31)

`FUN_0049ee30`, result 1: a car does not drive onto a junction tile (`0x27`-`0x2b`) while any other
vehicle is on it, whichever way that one is going. It waits half its length + 13 units before the edge.

- **Exempt:** police cars, ambulances and fire engines, and a car already on a junction tile.
- `veh+0x127` lets a car in regardless, until its next tile (`FUN_0049e270` clears it). **Waiting never
  raises it.** The megaphone does, for a car stuck for 5 s that cannot turn round (`FUN_0049d7e0`).
- A car can stop on the junction when its exit is full, and then it blocks every road into it. The
  U-turn after 20 s is what ends that.
- **Not ported:** a person anywhere on the junction tile also stops the car there. The remake's
  pavements are part of that tile, so cars would probably hardly ever move.

Port: `TryGetJunctionAhead`, `ChooseNextAtJunction`, inside `ApplyCarBlocking`; test
`SimCopter.Traffic.Junction`. Whose turn it is gets decided before the tile, because the remake's cars
need room to brake.

## Making way (2026-12-30)

`FUN_0049dad0` tells the ordinary cars on a vehicle's own tile and the eight round it to pull over.
**Only police on the way to a call, getaway cars and speeders give the order**; fire engines and
ambulances do not. A car refuses on a junction or just before one, while something is already blocking
it, and when another car on its tile has pulled over (`FUN_0049df60`). It moves up to 13 units to the
side (`FUN_0049ed20`) and drives on 4 s after the last order (`FUN_0049e0c0`).

So **cars standing in a queue do not make way**. In the original the police car gets through anyway:
blocked by a jammed car, it frees it and takes it off the map (`FUN_0049be50`, result 4). The remake
frees it and leaves it on the road. A car that cannot get far enough to the side gives up and drives
on, or the police car would wait for it while its own order keeps it there.

Only a moving car gives the order: in `FUN_0049be50` it is part of driving on. A police car stuck in a queue
used to repeat it for ever, which held the cars around it and so itself.

Port: `OrderCarsToMakeWay`, `TryOrderPullOver`, `UpdatePullOver`.

## CHANGE: police clear a jam from where they stand (fork only)

Not in the original. A police car that has arrived (an F5 car waiting at the spotlight counts), or
that traffic holds up on the way, frees a car
every 1.5 s within three tiles, jammed ones first and from the front of the queue, then makes the ones
that are merely stuck turn round (`WorkOnTrafficJam`). No car disappears. It replaces the old
shortcut that ended the whole jam the moment the police arrived. The car does not drive home while a
jammed car is still in reach.

In the jam test mode a blocked car never turns round by itself.

A car they free that still has a standing car in front of it is sent back at once, if there is room
(`TryTurnAround`).

**On the way, its own path comes first** (`ClearWayForPolice`). After 1.5 s behind a standing car the police
car sees to one car every 0.5 s, starting with the one at its bumper: it frees it, or makes it turn round.
When there is no room for that, the oncoming lane stops short of the turning space for 2 s
(`TurnWaitSeconds`, `GetSpeedScaleForWaitingTurn`). Before, it began at the front of the queue, waited 5 s
for each car, and any oncoming car cancelled the turn: 110 s to reach a call (game log, 2026-12-31 00:30Z).

A car that has stood aside for 10 s in all drives on and ignores the order until no police car on a call
is next to it any more (`MaxPulledOverSeconds`, `bDonePullingOver`). The original has no such limit.

## Cars stop for people

`FUN_0049ee30` walks the tile lists for people as well as cars. An entry without the vehicle flag
`0x10` blocks with no heading test, and one with the person flag `8` (the flag `FUN_004c9000` uses to
index the person table) returns **result 3**. `FUN_0049be50` handles it like any block: the car does
not move, and it never steers round. An earlier version of this note said retail cars cannot see
people. That was wrong.

- The person's blocking radius is their own plus `0x20000` (2 units), tested against the usual probe
  point, so the gap is both radii plus 7 units.
- After 20 s an ordinary car rolls for a jam or tries a U-turn (`ResolveBlockedCars`).

`ApplyPeopleBlocking` ports it for everybody standing in the street, rioters included, in both AI
modes. It replaced `ApplyRioterAvoidance`, a remake invention that steered cars round a riot without
checking that they stayed on the road.

**Two differences, both because the remake's cars carry velocity:** they brake over
`PeopleBrakingDistanceCm`, and they look for people along the route (target, then the next node)
instead of at one point ahead. Looking along the heading stops cars for the pavement at corners.

Somebody who steps out too late is still hit: [[simcopter-vehicle-knockdown]].

**Traps:**

1. `UpdateTrafficInteractions` has an **early `return` for `TrafficAiMode::Original`** (the default)
   with its own pass list. A new pass has to be added to both branches.
2. `UpdateSpeeders` and `UpdateCriminalCars` run later and **overwrite the speed scale**, so any limit
   set in the traffic passes is lost for them. `ApplyBlocksToFleeingCars` puts this one back.

Ported as `SimCopterTrafficJam` (`Public/Ground/SimCopterTrafficJam.h`) plus
`ASimCopterTrafficSystemActor::ApplyTrafficJamQueue`. Tests: `SimCopter.Traffic.JamBlockerDirection`,
`SimCopter.Traffic.JamQueueSpacing`, `SimCopter.Traffic.JamHornThresholds`.

## The two facts the whole thing rests on

`FUN_0049be50` is the per-tick vehicle update; the step it wants to take goes to **`FUN_0049ee30`**,
the move core, which answers with a result code and the blocker.

1. **A blocked car does not move.** Any result but 0 skips the advance outright. `FUN_0049be50`
   accumulates the held time at `veh+0xaf` and does *nothing else* until 20 s (`0x140001`), when it
   turns round (`FUN_0049ea70`) or rolls
   `1-in-(0x40 >> difficulty)` for a jam mission. **There is no nudge, no lane change and no
   reverse anywhere in it.** Cars stack nose to tail behind whatever stopped.

2. **Only same-direction traffic blocks.** `FUN_0049ee30` takes the dot product of the two cars'
   16.16 heading vectors and uses it twice: the effective blocking radius is scaled by
   `(1 + dot) / 2`, and the forward probe also requires `veh[0x127] * 0x2666 + 0x8000 <= dot`
   (i.e. `dot >= 0.5 + 0.15 * yieldCount`). **An oncoming car has a blocking radius of zero and is
   ignored entirely**, so a queue down one side never stops the other side — and two cars sharing a
   heading can never resolve each other away and swap places.

Other numbers off the same pair:

* Probe point = `pos + heading * (radius + 5 units)`; the tile lookup takes 8 more. So the resting
  centre-to-centre gap is `myRadius + 5 units + leaderRadius`. **Use half the body length for the
  radii** (`GetVehicleHalfLengthCm`). With the remake's 33.75 cm capsule it comes to 98.75 cm, and the
  bodies are about 100 cm long or more, so queues stood bumper in bumper.
* `veh+0x127` is a **pass for the current tile**, not a count of times a car gave way: see the junction
  section above.
* Horn: `veh+0xaf > 0x50000` (5 s held) rolls `rand() & 0x3f`; a car flying the **jam flag 0x200**
  takes its own branch at the top of the function and rolls `rand() & 0xf` every update with no
  time gate. The remake had only the second one.

## Cars stop behind the car in front (Original AI mode)

`ApplyCarBlocking` replaces `ApplyVehicleFollowing` in the default mode. It finds the car ahead along
the route, stops at the same hold distance as the jam queue, and applies to every car, not only to a
jam. `ResolveVehicleOverlaps` no longer pushes anybody there: `FUN_0049ee30` only reports the touch.

- Two cars touching at an angle: the one that is further along goes first. The original compares
  `veh+0x127`.
- `RemoveCircularWaits` guarantees that a circle of cars never waits for itself.
- **A stopped car blocks the road unless it is beside the lane.** The original ignores every one
  (flags `0x30`), because it has pulled over (`FUN_0049ed20`).
- Service vehicles queue too. Parked at a scene they block nobody.
- A car held here does not sound its horn; only the jam queue counts `JamHeldSeconds`.

## What was wrong in the remake

Nothing *created* the pile-up on purpose — three separate systems did between them:

* `ApplyVehicleFollowing` never reaches zero. Inside the stop distance it returns **0.18** (or 0.12
  in the slow band), so a queue creeps into the car in front until every car is standing in the
  same place. It is the only speed rule ordinary traffic has, and it cannot express a stop.
* `ResolveVehicleOverlaps` split the separation push between both cars **and added a velocity
  impulse**, which walked the stopped lead car down the road and conveyor-belted the jam with it.
* `UpdateVehicleBlockageRecovery` (`bLongBlockedInJam` — the name says it) backs a car up, offsets
  it laterally and drives it round the blocker. That is a remake invention with no counterpart in
  `FUN_0049be50`, and it is what let cars pass each other in a jam.
* The **stoplight queue** (`ApplyTrafficLights`) is the wrong shape for a jam even when it works:
  it drives every car on an approach to a slot measured off one shared stop line, so they converge
  on the same few metres instead of trailing back from where the jam actually is.

## The port

`ApplyTrafficJamQueue` runs **first** in `UpdateTrafficInteractions`, in both AI modes, and owns the
cars in a jam for the whole frame. Everything after it only ever *lowers* a speed scale, so its
braking survives; the passes that would move a car sideways all check `IsVehicleHeldInTrafficJam`.

1. Early-out if no `bMissionJammed` car exists — **a tick with no jam costs one map scan and changes
   nothing**, which is what keeps this scoped to jams.
2. Find each car's blocker: nearest car ahead within `TrafficJamQueueLookAheadCm`, gated on the dot
   cone and on a lane width scaled by `GetHeadingBlockScale`. Also gated on height, so a jam on a
   bridge deck cannot stop the road underneath.
3. Breadth-first from the jammed cars over the reverse edges. Each car has at most one blocker, so
   the relation is a forest and the walk reaches exactly the queue.
4. Each follower brakes against **the car in front of it**, not against the jam. That distinction is
   the whole fix: measuring against the jam's own position makes every car want the same road.

Supporting changes: `ApplyVehicleFollowing` skips `bJamQueued` cars entirely (its creep is what
closed the queue up); in Modernized mode `ResolveVehicleOverlaps` pushes only the **follower** and
adds no impulse when either car is held; `UpdateVehicleBlockageRecovery` and `ApplyTrafficLights` both skip held cars; a
car joining the queue has any bypass in flight cancelled.

**The one divergence is deliberate and named in `GetQueueSpeedScale`:** the original is physics-less
and stops dead, but the remake's cars carry velocity, so the approach is a quadratic ramp over
`TrafficJamQueueSlowDistanceCm` instead. It reaches zero at the original's own spacing.

## Testing jams

`SimCopter.Traffic.JamTest 1`, or **Jam test** in the debug panel, crowds the streets round the player
and stops jams from ending on their own (`Ground/SimCopterJamTest.h`). Only the megaphone and the police
clear them. **Any new rule that lets a blocked car get out by itself, such as the original's 20-second
reroute, has to do nothing while `SimCopterJamTest::IsOn()`.** Test: `SimCopter.Missions.TrafficJamExpiry`.

## Traps

* **`TrafficFlowMode` is never assigned at runtime** — `ESimCopterTrafficFlowMode::TrafficJam` is
  dead. It is an editor-only toggle, and `TrafficAiMode` defaults to `Original`, where the stoplight
  queue and blockage recovery never ran in the first place. Do not read a jam's behaviour off it.
* `bMissionOnFire` also sets `bMissionJammed`, so **a burning car forms a proper queue too**. That
  is correct.
* Emergency vehicles are not in `VehicleAgents` (they are the dispatch pools), so no traffic pass
  includes them: they drive through the queue, and ordinary cars drive through them. Pre-existing,
  unchanged, and worth knowing before chasing "the ambulance ignored my jam".

Related: [[simcopter-people-logic-next]] (the traffic AI port), [[simcopter-emergency-dispatch]],
[[simcopter-sound]] (the horn ids).
