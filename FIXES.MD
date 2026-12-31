# Fixes

Bug fixes meant for the [original project](https://github.com/JamesIV4/sim-copter-remake). Each one
has its own branch, cut from the original project's `main` and holding only that fix, and is also
merged into this fork's `main`. Nothing is sent before it has been tested in the game.

Personal changes go in [CHANGES.MD](CHANGES.MD).

- **Registrados**: noted, to be handled eventually.
- **Em andamento**: being worked on now.
- **Encerrados**: resolved and merged. A fix stays in Em andamento until it has been tested in
  the game and sent to the original project, even if it is already in this fork's `main`, unless I close
  it earlier. The table shows what has been sent.

Fixes that already have code:

| Fix | In this fork's `main` | Tested in game | Sent to the original project |
| --- | --- | --- | --- |
| [Transport passengers sent into the water](#transport-passengers-sent-into-the-water) | Yes | Yes | No, waiting for my review |
| [UFO flies in every city](#ufo-flies-in-every-city) | Yes | Yes | No, waiting for my review |
| [Yellow selection borders misaligned in windowed mode](#yellow-selection-borders-misaligned-in-windowed-mode) | Yes | Alignment confirmed; dark edge seen in a screenshot | No, waiting for my review |
| [Police never catch the burglar on foot](#police-never-catch-the-burglar-on-foot) | Yes | Yes | No, waiting for my review |
| [All vehicles drive twice as fast](#all-vehicles-drive-twice-as-fast) | Yes | Yes | No, waiting for my review |
| [Burglar car flees without its acceleration sound](#burglar-car-flees-without-its-acceleration-sound) | Yes | Yes | No, waiting for my review |
| [Chasing police car turns back mid-road](#chasing-police-car-turns-back-mid-road) | Yes | Yes | No, waiting for my review |
| [Police give up while the burglar is still driving](#police-give-up-while-the-burglar-is-still-driving) | Yes | Yes | No, waiting for my review |
| [Voice lines missing when calling a unit](#voice-lines-missing-when-calling-a-unit) | Yes | Yes | No, waiting for my review |
| [Emergency sirens never turn off](#emergency-sirens-never-turn-off) | Yes | Yes | No, waiting for my review |
| [Water runs out too fast in the air](#water-runs-out-too-fast-in-the-air) | Yes | Yes | No, waiting for my review |
| [Water cannon puts fires out with a single drop](#water-cannon-puts-fires-out-with-a-single-drop) | Yes | Yes | No, waiting for my review |
| [Bucket sits on top of the water and does not fill](#bucket-sits-on-top-of-the-water-and-does-not-fill) | Yes | Yes | No, waiting for my review |
| [Traffic generation](#traffic-generation) | Yes | Yes | No, waiting for my review |
| [Officer never tickets the Speeder](#officer-never-tickets-the-speeder) | Yes | Yes | No, waiting for my review |
| [Car headlights stay on during the day](#car-headlights-stay-on-during-the-day) | Yes | Yes | No, waiting for my review |
| [Cars run people over](#cars-run-people-over) | No, PR open | No | No |
| [Vehicles ignore the vehicles in front of them](#vehicles-ignore-the-vehicles-in-front-of-them) | No, PR open | No | No |
| [Cars stop for the debug camera](#cars-stop-for-the-debug-camera) | No, PR open | No | No |
| [Vehicles skate along the streets](#vehicles-skate-along-the-streets) | No, PR open | No | No |
| [Only one car is ever in a traffic jam](#only-one-car-is-ever-in-a-traffic-jam) | No, PR open | No | No |
| [Cars do not make way for police](#cars-do-not-make-way-for-police) | No, PR open | No | No |
| [Intersections are always chaotic](#intersections-are-always-chaotic) | No, PR open | No | No |
| [Police cars have no flashing lights](#police-cars-have-no-flashing-lights) | No, PR open | No | No |
| [Returning vehicles cannot be called again](#returning-vehicles-cannot-be-called-again) | No, PR open | No | No |
| [Black trees and signs](#black-trees-and-signs) | No, on hold | No | No |

The first sixteen compile in Unreal. Their automation tests have not been run.

## Registrados

### Vehicle driving

Decided on 2026-12-30: correct the current rules one at a time instead of rewriting the vehicle AI. The
first seven corrections are in [Em andamento](#em-andamento). Replacing the
rules with Unreal's own traffic system is kept as an idea in [CHANGES.MD](CHANGES.MD).

#### Vehicles get too close to burning vehicles

**Bug.** Vehicles drive up far too close to a vehicle that is on fire.

**Related.** With [PR 31](https://github.com/AKANexus/sim-copter-remake/pull/31) they stop behind it like
behind any other car. Check whether that is far enough.

#### Stopped cars do not always pull over to the side

**Bug.** Cars stopped by the megaphone or the water jet do not always stop at the side of the road.

**Original game, from the decompile.** A car that is ordered to stop slides sideways, up to 13 units
(`FUN_0049ed20`). It is not allowed to stop on or just before an intersection (`FUN_0049df60`).

**Related.** [PR 36](https://github.com/AKANexus/sim-copter-remake/pull/36) ports this for cars that make
way for police, but not for the megaphone or water.

### Right-click menu to undispatch one vehicle is missing

**Bug.** The remake has no way to cancel one specific vehicle by clicking on it.

**Original game, from memory.** Right-clicking a dispatched vehicle opened a menu with an option to
cancel its dispatch.

**Checked so far.** The original executable has the text "Undispatch" (string 96) right after the
vehicle names "Police Car", "Ambulance" and "Fire Truck" (strings 93-95), which fits such a menu. The
function that opens it has not been found yet. In the remake, the right mouse button moves the
camera, so the two uses have to be reconciled.

**Related.** "Recall only the service under the spotlight" in [CHANGES.MD](CHANGES.MD).

### Sun leaks through the hangar roof

**Bug.** On entering the hangar on foot, sunlight leaks through the roof. Seen from the entrance, one
slope of the ceiling is lit bright yellow all over, as if the roof cast no shadow on its own inside,
while the walls and floor stay dark. The other slope is much dimmer, with a blurred black patch.

### Game starts before the city finishes rendering

**Bug.** For a few seconds after the loading screen goes away, the engine is still finishing the
city and the game stutters. The game is already running by then: cars move and the player can move
too.

**Severity:** low.

**Wanted.** The loading screen leaves, and play starts, only once the city is ready and the
stuttering is over.

**Checked so far.** `ASimCopterGameMode::FinishStartupCamera` closes the loading screen
(`USimCopterLoadingSubsystem::Finish`) as soon as the player is placed and the camera is reset. It
does not wait for rendering to settle. World rendering is turned off during loading and back on in
that same function, so the city's first frames are drawn only once the screen is leaving. The cause
of the stutter (shader compilation, texture streaming or something else) has not been measured.

### Black trees and signs

- **Status:** on hold. The draft is not in this fork's `main` and has not been compiled.
- **Original issue:** none known
- **Fork PR:** [PR 4](https://github.com/AKANexus/sim-copter-remake/pull/4), draft
- **Branch to send:** none yet. The draft's branch starts from this fork's `main`, so it needs a
  clean one.

**Bug.** Trees and signs draw as opaque black slabs when `Tools/Unreal/BakeCityAtlas.py` has not
been run.

**Proposed fix.** Use the material that respects transparency for those images even without the
bake.

**Workaround.** Run the bake script.

## Em andamento

The next seven are meant to be tested together. The branch
[`claude/traffic-test`](https://github.com/AKANexus/sim-copter-remake/tree/claude/traffic-test) is this fork's `main` plus
all of them, the emergency lights and the traffic changes in [CHANGES.MD](CHANGES.MD), for testing only.
Two earlier versions of it compiled and were tried in the game on 2026-12-30. What failed then has been
corrected since, but not tested again.

### Cars run people over

- **Status:** PR open. Not compiled in Unreal and not tested in the game yet.
- **Original issue:** none known
- **Fork PR:** [PR 29](https://github.com/AKANexus/sim-copter-remake/pull/29)
- **Branch to send:** [`claude/project-thread-3njatc`](https://github.com/AKANexus/sim-copter-remake/tree/claude/project-thread-3njatc)

**Bug.** Cars drive over people. They react only to rioters, and steer round those without checking that
they stay on the road: one was seen driving between the houses.

**Original game, from the decompile.** A person in the road stops the car (`FUN_0049ee30` result 3,
`FUN_0049be50`). It never steers round anybody.

**Cause.** The project's notes said, wrongly, that the original's cars cannot see people.

**Fix.** Cars brake, stop in their lane and wait for whoever is in the road. Somebody who steps out right
in front of a car can still be hit.

**How to test.** At a riot, cars should stop in their lane and never leave the road. They should not stop
for people who are only on the pavement, above all at corners.

**Known limit.** A car waits for as long as somebody stands in front of it. Dispatched vehicles are not
changed.

### Vehicles ignore the vehicles in front of them

- **Status:** PR open. Not compiled in Unreal and not tested in the game yet.
- **Original issue:** none known
- **Fork PR:** [PR 31](https://github.com/AKANexus/sim-copter-remake/pull/31)
- **Branch to send:** [`claude/traffic-follow-stop`](https://github.com/AKANexus/sim-copter-remake/tree/claude/traffic-follow-stop)
  It sits on top of the branch from [Cars run people over](#cars-run-people-over), so that one goes
  first.

**Bug.** Cars drive into the car in front and push it.

**Original game, from the decompile.** A car with another ahead of it, going the same way, does not move
(`FUN_0049ee30` result 4). Cars that touch are never pushed.

**Cause.** `ApplyVehicleFollowing` never went below 12% of the speed, and `ResolveVehicleOverlaps`
pushed cars apart.

**Fix.** Cars stop behind the one ahead, with a gap between the bodies, and nobody is pushed. When two touch at an angle, the one that is
further along goes first.

**How to test.** Queues should stop with a gap and drive off again. Watch an intersection for a few
minutes: queues should keep dissolving.

**Known limit.** Cars can still overlap at intersections, and wait for as long as the car in front is
stopped, until [the traffic jam fix](#only-one-car-is-ever-in-a-traffic-jam) is in.

### Cars stop for the debug camera

- **Status:** PR open. Not compiled in Unreal and not tested in the game yet.
- **Original issue:** none known
- **Fork PR:** [PR 30](https://github.com/AKANexus/sim-copter-remake/pull/30)
- **Branch to send:** [`claude/traffic-free-camera`](https://github.com/AKANexus/sim-copter-remake/tree/claude/traffic-free-camera)

**Bug.** Cars stop in front of the debug camera.

**Cause.** `ApplyPlayerRoadBlocking` asks Unreal for the player's pawn, which can be the debug camera's
own. Not confirmed in a running game.

**Fix.** Look for the helicopter or the pilot on foot instead.

**How to test.** Put the debug camera at car height in a street: cars should drive through it. They
should still stop for the helicopter and for the pilot.

### Vehicles skate along the streets

- **Status:** PR open. Not compiled in Unreal and not tested in the game yet.
- **Original issue:** none known
- **Fork PR:** [PR 32](https://github.com/AKANexus/sim-copter-remake/pull/32)
- **Branch to send:** [`claude/vehicle-steering`](https://github.com/AKANexus/sim-copter-remake/tree/claude/vehicle-steering)

**Bug.** Vehicles slide too much while driving. In the last tile before a turn they also swing to the
left before turning right, like a truck.

**Original game, from the decompile.** A car's position and rotation come from the same entry of a fixed
path (`FUN_0049e700`), so it cannot slide.

**Cause.** `ASimCopterGroundAgent::UpdateMovement` turned the body in about 0.2 seconds, but took about a
second to turn the movement. In the last tile before a turn, cars aimed at the middle of the road
instead of their lane (`MakeVehicleRouteTargetLocation`).

**Fix.** Vehicles always move the way they point, stay in their lane right up to the turn, and turn by
driving round a curve. The remake's free
curves are kept.

**How to test.** Follow cars through turns, dead ends, diagonal roads and corners close together. No car
should slide, circle or leave the road. Check that a police car still reaches its call.

### Only one car is ever in a traffic jam

- **Status:** PR open. Not compiled in Unreal and not tested in the game yet.
- **Original issue:** none known
- **Fork PR:** [PR 38](https://github.com/AKANexus/sim-copter-remake/pull/38)
- **Branch to send:** [`claude/traffic-jam-spread`](https://github.com/AKANexus/sim-copter-remake/tree/claude/traffic-jam-spread)
  It sits on top of the branches from PRs 29, 31 and 32, so those go first.

**Bug.** The cars behind a jammed car never join the jam. Freeing the first car ends it.

**Original game, from the decompile.** A car held for 2 seconds behind a jammed one joins the jam or turns
round. Any other blocked car may start a jam, or turns round, after 20 seconds (`FUN_0049be50`,
`FUN_0049ea70`). Every car is freed on its own, by megaphone (`FUN_0049d7e0`), water (`FUN_0049d660`) or a
service vehicle touching it (`FUN_004a22e0`).

**Cause.** The remake jammed one car per mission and never added others. A jam that became a mission
also ended one frame later and left its cars stuck for good, so nobody could free them (seen in the game
on 2026-12-30; `FUN_004a73e0` keeps it open).

**Fix.** The rules above. The jam ends when every car has been freed.
A jam is announced only when its third car joins, which is also when the map and the mission list show
it (`FUN_004a7a10`, `FUN_004a89c0`). A car turns round only with the space free, and the others wait until it
has finished; it used to stop across both lanes (seen in the game on 2026-12-30).

**How to test.** Wait near a jam: more cars should join. Free them one at a time with the megaphone and
with water. The mission should end only after the last one.

**Known limit.** A car that turns round can briefly clip the one in front.

### Cars do not make way for police

- **Status:** PR open. Not compiled in Unreal and not tested in the game yet.
- **Original issue:** none known
- **Fork PR:** [PR 36](https://github.com/AKANexus/sim-copter-remake/pull/36)
- **Branch to send:** [`claude/traffic-make-way`](https://github.com/AKANexus/sim-copter-remake/tree/claude/traffic-make-way)
  It sits on top of the branch from [the traffic jam fix](#only-one-car-is-ever-in-a-traffic-jam), so
  that one goes first.

**Bug.** Cars do not move aside for police on a call, and dispatched vehicles drive through other cars.

**Original game, from the decompile.** Police on a call, getaway cars and Speeders order the cars around
them to pull over (`FUN_0049dad0`): up to 13 units to the side (`FUN_0049ed20`), but not at a junction or
in a queue (`FUN_0049df60`). Fire engines and ambulances give no such order.

**Cause.** This was never ported, and dispatched vehicles were left out of every rule about other cars.

**Fix.** Cars pull over and drive on 4 seconds later. Only a moving police car gives the order: one stuck in
traffic used to hold the cars around it for ever (seen in the game on 2026-12-30). Dispatched vehicles stop behind cars, and free a
jammed car they reach.

**How to test.** Call the police with F4 on a busy street: cars should move aside. Check that police, fire
trucks and ambulances still reach their calls.

**Known limit.** Cars standing in a queue do not make way, as in the original.

### Intersections are always chaotic

- **Status:** PR open. Not compiled in Unreal and not tested in the game yet.
- **Original issue:** none known
- **Fork PR:** [PR 39](https://github.com/AKANexus/sim-copter-remake/pull/39)
- **Branch to send:** [`claude/traffic-intersections`](https://github.com/AKANexus/sim-copter-remake/tree/claude/traffic-intersections)
  It sits on top of the branch from [the making way fix](#cars-do-not-make-way-for-police), so that one
  goes first.

**Bug.** Vehicles do not take turns at intersections.

**Original game, from the decompile.** A car does not drive onto an intersection tile while another
vehicle is on it (`FUN_0049ee30` result 1). Police cars, ambulances and fire engines ignore the rule.

**Cause.** The rule was never ported.

**Fix.** One car at a time. When several wait, the one that has waited longest goes first.

**How to test.** Watch a busy intersection for a few minutes: one car at a time, and every road should get
its turn. Look for places where nobody moves any more.

**Known limit.** Queues get longer, so there will be more traffic jams, as in the original.

### Police cars have no flashing lights

- **Status:** PR open. Not compiled in Unreal and not tested in the game yet.
- **Original issue:** none known
- **Fork PR:** [PR 34](https://github.com/AKANexus/sim-copter-remake/pull/34)
- **Branch to send:** [`claude/project-thread-3mgtnr`](https://github.com/AKANexus/sim-copter-remake/tree/claude/project-thread-3mgtnr)

**Bug.** Dispatched police cars have no flashing red and blue lights on the roof. Fire trucks lack
theirs too.

**Original game, from the decompile.** The lights are on from the station (`FUN_004be0c0`) until the
vehicle is sent home (`FUN_004bdb50`), so they also flash at the scene. An ambulance keeps them on all
the way back.

**Cause.** The lights are marked in the car's model, but the remake never read those marks for vehicles,
only for the helicopter and the buildings.

**Fix.** Police cars and fire trucks read the marks and follow the original's rule. The size of the lamps
is the remake's. The ambulance's original model has no lights, so it stays without. Its lamps and the light
on the street are in [CHANGES.MD](CHANGES.MD#emergency-lights-light-the-street).

**How to test.** Call the police with F4 and with F5. The lights should flash red and blue on the way and
at the scene, and go out when the car heads back. Repeat with a fire truck (F2).

**Known limit.** Cars in replays do not show the lights.

### Returning vehicles cannot be called again

- **Status:** PR open. Not compiled in Unreal and not tested in the game yet.
- **Original issue:** none known
- **Fork PR:** [PR 40](https://github.com/AKANexus/sim-copter-remake/pull/40)
- **Branch to send:** [`claude/project-thread-cktaif`](https://github.com/AKANexus/sim-copter-remake/tree/claude/project-thread-cktaif)

**Bug.** A police car, fire truck or ambulance on its way back to its station cannot take a new call, even
when it is the closest one. After loading a saved game, a station whose vehicle is still out can send a
second one.

**Original game, from the decompile and the player's executable.** Each station has one vehicle, and sends
another only once it is back. A vehicle driving home can be called again: the closest one answers, whether
it is that vehicle or a free station (`FUN_004bc250`, `FUN_004b9e40`). Police, fire trucks and ambulances
follow the same rules, with at most five vehicles of each out in the city.

**Cause.** The project's notes said, wrongly, that only a vehicle parked at its station could be called
again, and none ever parks there. Saved games did not keep how many vehicles each station had out.

**Fix.** A returning vehicle can be called again, and the counts are rebuilt when a game is loaded.

**How to test.** Call the police with F4, send the car back with Shift+F4, then call again near it: the same
car should turn round. Repeat with a fire truck (F2) and an ambulance (F3). Then save with a police car out,
load, and call the police next to its station: that station should not send another.

**Known limit.** With several stations in the city, a second call while the first car is busy still brings a
car from another station, as in the original.

### Car headlights stay on during the day

- **Status:** merged into this fork's `main` and confirmed in the game. Waiting for my review before it is sent.
- **Original issue:** none known
- **Fork PR:** [PR 28](https://github.com/AKANexus/sim-copter-remake/pull/28)
- **Branch to send:** [`claude/project-thread-n9wtat`](https://github.com/AKANexus/sim-copter-remake/tree/claude/project-thread-n9wtat)

**Bug.** Cars drive with their headlights on even in daylight, and the beam is visible in front of
them.

**Severity:** low.

**Original game, from the decompile.** The headlight beams are hidden by day and shown at night
(`FUN_004a03a0`).

**Cause.** The code is the same in the original project's `main` (`11977d3`).
`ASimCopterGroundAgent::RefreshHeadlightVisibility` never looked at the time of day.

**Fix.** The headlights follow the same night fade as the street lamps: off from 07:00 to 18:00, full
from 19:00 to 06:00. This covers every ground vehicle, including the emergency ones. The original only
switched them on and off; the fade is the remake's.

**How to test.** Set a static time of day in Settings: no headlights at noon, all of them on at
midnight. Then let the clock run through sunset: they should come on with the street lamps. Low Power
Graphics keeps them off at any hour, as before.

### Officer never tickets the Speeder

- **Status:** merged into this fork's `main` and confirmed in the game. Waiting for my review before it is sent.
- **Original issue:** none known
- **Fork PR:** [PR 27](https://github.com/AKANexus/sim-copter-remake/pull/27)
- **Branch to send:** [`claude/project-thread-rm5leq`](https://github.com/AKANexus/sim-copter-remake/tree/claude/project-thread-rm5leq)

**Bug.** Police stop the Speeder, but the officer never talks to the driver. Either the officer gives up
and the Speeder is left waiting, or "Speeder Caught!" appears as soon as the police car arrives.

**Original game, from the decompile and `people.df`.** The officer walks to the stopped car, talks to
the driver for several seconds and goes back to the police car (BHAV 1402). Only then is the capture
paid and the Speeder drives off (`FUN_004b9e40` case 4, `FUN_0049be50`).

**Cause.** The code is the same in the original project's `main` (`11977d3`). The officer's search for
the car covers only the burglar's cars, while `FUN_0049b060` also includes the stopped Speeder. The
capture is paid on arrival, and the officer can get out while the Speeder is still braking.

**Fix.** The search includes the stopped Speeder, the officer waits until it has stopped, and the
capture is paid when the officer gets back in.

**How to test.** Light the Speeder and call the police in chase mode (F5). The officer should walk to
the car, talk and walk back, and "Speeder Caught!" should appear only then. Check too that a burglar
is still chased on foot.

**Related.** Pulling over for the megaphone is still open: [Stopped cars do not always pull over to the
side](#stopped-cars-do-not-always-pull-over-to-the-side).

### Water runs out too fast in the air

- **Status:** ready to send, waiting for my review. Nothing has been sent.
- **Original issue:** none known
- **Fork PR:** [PR 21](https://github.com/AKANexus/sim-copter-remake/pull/21)
- **Branch to send:** [`claude/water-flow-rate`](https://github.com/AKANexus/sim-copter-remake/tree/claude/water-flow-rate)

**Bug.** The helicopters seem to carry less water than in the original, or the water cannon seems to
spend much more per second. The capacity is right; the water is spent too fast.

**Original game, from the player's executable, the decompile and `heli.twk`.** The tank holds the
helicopter's `Max Load`, and fuel and passengers do not reduce it. Each game frame the cannon spends
10 lb (`FUN_00484d20`), the bucket dumps 21 lb (`FUN_00488060`) and filling adds 30 lb
(`FUN_00487bb0`). None of them is scaled by time, so the original also depends on its frame rate.

**Cause.** The remake used the same capacities and per-frame amounts, but applied them on
every flight step (`ASimCopterHelicopterPawn::UpdateRopeAndBucket`). A step is at most 1/60 s, so
there are at least about 60 per second, and one per frame above 60 fps. A frame slightly longer than
1/60 s runs two steps, so 59 fps can spend water about 118 times per second. Against an original
running at 30 fps, water is spent at least twice as fast: a full Jet Ranger tank lasts 5.2 s on the
cannon at 30 steps per second, 2.6 s at 60 and 1.1 s at 144. Filling is faster by
the same factor. The droplets' flight already runs on a fixed 0.05 s step
(`SimulationStep1616`); the tank did not.

**Reference.** 30 fps is a choice, not a recovered figure. The original's main loop (`FUN_00449850`)
has no frame limiter, so its rate depended on the computer.

**Fix.** Filling, dumping and the cannon run on a fixed 1/30 s step (`TankFrame1616`), one drop per
step. The droplets' flight keeps its own 0.05 s step.

**How to test.** Test it together with the next fix. Hold the cannon with a full tank: a Jet Ranger should last about 5 seconds
and a Dauphin about 12, at any frame rate.

### Water cannon puts fires out with a single drop

- **Status:** ready to send, waiting for my review. Nothing has been sent.
- **Original issue:** none known
- **Fork PR:** [PR 22](https://github.com/AKANexus/sim-copter-remake/pull/22)
- **Branch to send:** [`claude/water-douse-strength`](https://github.com/AKANexus/sim-copter-remake/tree/claude/water-douse-strength)

**Bug.** Each cannon drop is much stronger than in the original at normal range, which partly hides
the fast drain above. Fixing only the drain would make the cannon too strong.

**Original game, from the player's executable and the decompile.** `FUN_004a50c0` receives the drop's
remaining life but uses `(5.0 - life) / 5.0` as its strength, so a drop gets stronger as it flies. It
also takes health from only one flame, the first one in range, and only looks at the building the
drop landed on (`FUN_00490690` passes that cell).

**Cause.** `ASimCopterMissionSystemActor::ApplyWaterParticleImpact` passed the remaining life
itself as the strength, although the comment on `DouseAtLocalOffset` has the right formula. Calculated
for the easiest difficulty and one flame, after 1 s of flight: the cannon needs 9 drops in the
original and 1 in the remake; the bucket needs 3 and 2. `DouseAtLocalOffset` also hit every flame in
range, and accepted drops that landed next to the burning building.

**Fix.** The drop's strength uses the original formula and is spent on one flame, and only drops that
land on the burning building's own tiles count. Fire trucks use the
bucket's kind of drop, so theirs changes too.

**How to test.** Put out a building fire with the cannon and another with the bucket. The cannon
should need several drops per flame, and fewer from farther away.

**Measured in the game.** One fire at difficulty 3, on a 3x3 building with five flames, cannon only:
each flame took 8 to 13 hits. 51 of the 175 drops fired hit a flame, and the fire took 1,750 lb.

**Known limit.** On buildings larger than one tile, the flames are placed around the mission's tile
in the remake. The original places them around the building's centre.

### Bucket sits on top of the water and does not fill

- **Status:** ready to send, waiting for my review. Nothing has been sent.
- **Original issue:** none known
- **Fork PR:** [PR 23](https://github.com/AKANexus/sim-copter-remake/pull/23)
- **Branch to send:** [`claude/bucket-floats-on-water`](https://github.com/AKANexus/sim-copter-remake/tree/claude/bucket-floats-on-water)

**Bug.** Sometimes the bucket does not go into the water. It lies on the surface with the end of the
rope bent, and collects nothing.

**Original game, from the decompile.** The rope's nodes stop exactly at the surface (`FUN_004883a0`),
and the bucket fills up to 2 units above it (`FUN_00487bb0`). A bucket lying on the water always
fills.

**Cause, from the code.** The remake's water mesh is solid to the rope. When a node touches it,
`ASimCopterHelicopterPawn::StepRopeState` adds the 1-unit collision radius twice, so the bucket rests
2 units above the water, exactly at the fill limit. Tiny differences then decide whether it fills. It
shows when the helicopter is low enough for the rope to go slack.

**Checked so far.** A simplified simulation of the rope outside Unreal: hovering or moving slowly, the
remake's bucket stays at about 2.0 units and, depending on the height, fills all, about half or none
of the time. With the original's rule it always fills. Not measured in the game.

**Not caused by the water fixes.** The same code is in the original project's `main` (`11977d3`), and
the build where the bug was seen was compiled before PRs 21 and 22 existed.

**Fix.** Water no longer blocks the rope, and the nodes stop at the surface itself, as in the
original. Land and buildings keep blocking it. Touching water no longer spills the bucket.

**How to test.** Hover low over water with the
rope fully lowered and slack. The bucket should always fill.

### Transport passengers sent into the water

- **Status:** ready to send, waiting for my review. Nothing has been sent.
- **Original issue:** [issue 5](https://github.com/JamesIV4/sim-copter-remake/issues/5)
- **Fork PR:** [PR 1](https://github.com/AKANexus/sim-copter-remake/pull/1)
- **Branch to send:** [`claude/project-thread-908p61`](https://github.com/AKANexus/sim-copter-remake/tree/claude/project-thread-908p61)

**Bug.** When no suitable building was found, the destination was the pickup point mirrored across
the map, without checking the tile. On a coastal city that can be open sea.

**Fix.** As in the original game (`FUN_004a7a10`), the destination is the building the mission
placer chose, and the pickup is a second building rolled around it.

**How to test.** Start a new transport mission in a coastal city. One already active in an older
save keeps its old destination.

**Known limit.** MedEvac still uses the old fallback in a city with no hospital.

**Overlap.** The original project's
[PR 10](https://github.com/JamesIV4/sim-copter-remake/pull/10), by someone else, ports the same rule
inside a much larger change. If it is merged first, this fix is probably no longer needed.

### UFO flies in every city

- **Status:** ready to send, waiting for my review. Nothing has been sent.
- **Original issue:** none known
- **Fork PR:** [PR 5](https://github.com/AKANexus/sim-copter-remake/pull/5)
- **Branch to send:** [`claude/project-thread-fti3nt`](https://github.com/AKANexus/sim-copter-remake/tree/claude/project-thread-fti3nt)

**Bug.** The UFO was always enabled. In the original game it appears only once an Apache has been
placed (`FUN_00484790` sets `DAT_00504084`).

**Fix.** The UFO flies only if the city has the Apache's military parking tile (XBLD `0xe7`) or an
Apache is in play. In the shipped cities, the tile is in career cities 25-29 and `volcano.sc2`.

**How to test.** On city load, the log prints `Apache pad: yes` or `Apache pad: no`. With `no` and
no Apache in play, the UFO should never appear.

**Overlap.** The branch conflicts with the original project's
[PR 10](https://github.com/JamesIV4/sim-copter-remake/pull/10), which does not change when the UFO
flies.

### Yellow selection borders misaligned in windowed mode

- **Status:** ready to send, waiting for my review. Nothing has been sent.
- **Original issue:** none known
- **Fork PR:** [PR 7](https://github.com/AKANexus/sim-copter-remake/pull/7), which also has personal changes
- **Branch to send:** [`claude/menu-selection-border`](https://github.com/AKANexus/sim-copter-remake/tree/claude/menu-selection-border)

**Bug.** With the Xbox controller, the yellow selection borders in the menus line up only in full
screen. In windowed mode they are shifted by the window's position on the desktop. They also vanish
over light images, such as the hangar's upgrades page.

**Fix.** The border is now placed in window coordinates instead of desktop coordinates. All menus
share this code. The border is also slightly thicker, with a dark edge on both sides.

**Tested so far.** Alignment confirmed in the game. The dark edge compiles and shows up on
the upgrades page.

**How to test.** Run in a window away from the top-left corner of the screen and move through the
menus with the controller. The border should stay on the selected item, also after moving the
window.

### Police never catch the burglar on foot

- **Status:** merged into this fork's `main` and confirmed in the game. Waiting for my review before it is sent.
- **Original issue:** none known
- **Fork PR:** [PR 11](https://github.com/AKANexus/sim-copter-remake/pull/11)
- **Branch to send:** [`claude/project-thread-6mb3lv`](https://github.com/AKANexus/sim-copter-remake/tree/claude/project-thread-6mb3lv)

**Bug.** The burglar stops and gets out while the dispatched police car is still far away. By the
time it arrives, the burglar is back in the car. The officer gets out, finds nobody and gives up at
once.

**Cause.** The code is the same in the original project's `main` (`11977d3`).

1. *The stop order ignores distance.* In spotlight chase, `UpdateOneDispatchVehicle` measures from
   the police car's **destination**, which was just set to the burglar's tile, so the check always
   passes. Any lit burglar is stopped from anywhere on the map. In the original game
   (`FUN_0049dad0`, called from `FUN_004b9e40`), the police car must be at most one tile away.
2. *The police car arrives too late.* It must reach the burglar's exact tile. In the original it
   stops itself once the burglar's car has stopped less than two tile steps away.
3. *The wrong officer can be sent.* The remake picks the "talk to the speeder" officer (state 14)
   whenever the target is moving. In the original only the ambient Speeder (flag `0x800`) gets that
   one. A burglar always gets the officer who chases on foot (state 8).

With the police far away, and the helicopter not within four tiles, the burglar follows the "nobody
near" path of BHAV 1303: robs, returns to the car and drives off. With either one near, the burglar
runs away on foot instead.

**Not the cause.** The police cars seen in ordinary traffic are scenery and give no orders. They are
not in the original game's traffic list (`FUN_0049b740`).

**Fix.** The stop order needs the police car at most one tile away, the police car stops beside the
stopped burglar, and a burglar always gets the foot-chase officer. Two additions make that work: a
chasing police car runs at the original's 1.8x speed (`FUN_004be6b0`), or it could never catch up,
and the officer waits in the car until the burglar is out.

**How to test.** Start a Burglar mission, call the police in chase mode and keep the light on the
car. It should keep driving until the police car is beside it. The burglar should then run away on
foot with the officer behind. The log prints `Dispatch: police officer (state 8) got out`.

**Related.** Not the same cause as [Vehicle driving](#vehicle-driving). PR 13, a personal change in
[CHANGES.MD](CHANGES.MD), later changed how fast the burglar flees in this fork.

### All vehicles drive twice as fast

- **Status:** merged into this fork's `main` and confirmed in the game. Waiting for my review before it is sent.
- **Original issue:** none known
- **Fork PR:** [PR 12](https://github.com/AKANexus/sim-copter-remake/pull/12)
- **Branch to send:** [`claude/fix-vehicle-speed-floor`](https://github.com/AKANexus/sim-copter-remake/tree/claude/fix-vehicle-speed-floor)

**Bug.** Every vehicle drives about twice as fast as in the original game. A burglar or a speeder
goes faster than the first helicopter, so the spotlight cannot be kept on it.

**Cause.** The code is the same in the original project's `main` (`11977d3`). The traffic system
gives each vehicle its original speed, 225 to 294 cm/s (`FUN_0049dbb0`), but `ApplyAgentShape` then
raises anything below 520 cm/s to 520. All vehicles end up at the same 520, and the burglar, speeder
and police multipliers are applied on top.

**Measured in the game.** An ordinary car crossed 10 tiles in 7.6 seconds. At 520 cm/s that takes
7.7 seconds. In the original it takes 14 to 18. With the fix, it took about 14.5.

**Fix.** Remove the 520 minimum for vehicles.

**How to test.** In a new session, time an ordinary car over 10 tiles in a straight line: 14 to 18
seconds. A saved game keeps the old speed for vehicles already on the map.

### Burglar car flees without its acceleration sound

- **Status:** merged into this fork's `main` and confirmed in the game. Waiting for my review before it is sent.
- **Original issue:** none known
- **Fork PR:** [PR 14](https://github.com/AKANexus/sim-copter-remake/pull/14)
- **Branch to send:** [`claude/burglar-accel-sound`](https://github.com/AKANexus/sim-copter-remake/tree/claude/burglar-accel-sound)

**Bug.** When the spotlight makes the burglar's car flee, it speeds up in silence. The original
plays `accel2.wav`.

**Cause.** The code is the same in the original project's `main` (`11977d3`). `UpdateCriminalCars`
changes the car's state but never plays the sound that `FUN_004b8630` case 0 plays (`0x2a`).

**Fix.** Play the sound at the car when it goes from cruising to fleeing, unless it is already
playing. As in the original, a car looking for a place to stop starts fleeing without it.

**Not included.** The original also spawns a small effect behind the car at that moment
(`FUN_004af220`, type 6).

**How to test.** Start a Burglar mission and light the car while it is driving normally. The sound
should play once as it speeds up, and again only if it is caught after 20 seconds out of the light.

### Chasing police car turns back mid-road

- **Status:** merged into this fork's `main` and confirmed in the game. Waiting for my review before it is sent.
- **Original issue:** none known
- **Fork PR:** [PR 15](https://github.com/AKANexus/sim-copter-remake/pull/15)
- **Branch to send:** [`claude/police-chase-replan`](https://github.com/AKANexus/sim-copter-remake/tree/claude/police-chase-replan)

**Bug.** In spotlight chase, the police car takes far too long to reach the burglar.

**Cause.** The code is the same in the original project's `main` (`11977d3`). Each time the burglar
reaches a new tile, `TryRetargetDispatchVehicle` plans the route again from the centre of the police
car's own tile. If the car has already passed that centre, it turns back.

**Fix.** Plan from the road node the car is already driving to, as `FUN_004be5e0` does.

**How to test.** Call one police car in chase mode and watch it from above as it closes in. It
should never turn round in the middle of a road.

### Police give up while the burglar is still driving

- **Status:** merged into this fork's `main` and confirmed in the game. Waiting for my review before it is sent.
- **Original issue:** none known
- **Fork PR:** [PR 16](https://github.com/AKANexus/sim-copter-remake/pull/16)
- **Branch to send:** [`claude/police-chase-early-stop`](https://github.com/AKANexus/sim-copter-remake/tree/claude/police-chase-early-stop).
  It sits on top of the branch from [Police never catch the burglar on
  foot](#police-never-catch-the-burglar-on-foot), so that one goes first.

**Bug.** Police cars park near the burglar, the burglar keeps driving, and the officers report "No
suspect in area".

**Cause.** A chasing police car parked as soon as it reached its destination tile. In the original
(`FUN_004b9e40` case 2) it halts only when the burglar's car is stopping.

**Fix.** Keep chasing until the burglar's car is stopping. As in the original, chase mode (F5)
never lets an officer out for someone on foot or for a riot. That is what the normal call (F4) is
for.

**How to test.** Chase the burglar with two or three police cars, moving the light off the car now
and then. No police car should park until the burglar is stopping.

### Voice lines missing when calling a unit

- **Status:** merged into this fork's `main` and confirmed in the game. Waiting for my review before it is sent.
- **Original issue:** none known
- **Fork PR:** [PR 19](https://github.com/AKANexus/sim-copter-remake/pull/19)
- **Branch to send:** [`claude/dispatch-replies`](https://github.com/AKANexus/sim-copter-remake/tree/claude/dispatch-replies)

**Bug.** The voice lines that should play when the player calls a unit are missing.

**Original game, from the decompile.** The dispatcher answers with one of four lines per service, from
`sound\English`:

| Service | On its way | No unit free | No route | Recalled |
| --- | --- | --- | --- | --- |
| Police | `dis100` | `dis094` | `dis103` | `dis097` |
| Fire | `dis101` | `dis095` | `dis104` | `dis098` |
| Ambulance | `dis102` | `dis096` | `dis105` | `dis099` |

`FUN_004bcc80` loads them, and the order was checked in the executable. `FUN_004bc680` plays the first
three and `FUN_0049b3f0` the last. `FUN_004ba930` also plays the police "no route" line when a chase
loses its way.

**Fix.** Play them, through the same queue as the mission announcements.

**Only in this fork.** Recalling with X on the controller also plays the line, and the subtitles from
PR 17 show it. Neither is in the branch to send.

**How to test.** Point the spotlight at a street and call each service (F2 fire, F3 ambulance, F4
police). Keep calling the same one until none is free. Aim more than four tiles from any road for
"no route". Recall with Shift and the same key with the light on the vehicle, and with X in the
controller's menu.

### Emergency sirens never turn off

- **Status:** merged into this fork's `main` and confirmed in the game. Waiting for my review before it is sent.
- **Original issue:** none known
- **Fork PR:** [PR 20](https://github.com/AKANexus/sim-copter-remake/pull/20)
- **Branch to send:** [`claude/project-thread-lolakt`](https://github.com/AKANexus/sim-copter-remake/tree/claude/project-thread-lolakt)

**Bug.** The police siren stays on after the officer gets out and while the car drives back to the
station. It should be off in both cases. The remake does the same with ambulances and fire trucks.

**Original game, from the decompile.** The three services follow the same rule. The siren plays only
while the vehicle drives to the call, and stops when the vehicle halts there, before the crew gets
out. It stays off during the work and on the way back.

| Service | Update function | Siren call | Plays in |
| --- | --- | --- | --- |
| Police | `FUN_004b9e40` | `0x4ba75d`, `0x4ba3cf` | Driving to the call (state 4) and F5 chase (state 3) |
| Ambulance | `FUN_004b8f60` | `0x4b91d0` | Driving to the call (state 4) |
| Fire truck | `0x4b94b0`, not in the Ghidra export | `0x4b96fd` | Driving to the call (state 4) |

Each call reports the vehicle's distance through `FUN_004bdc20`, and the mixer `FUN_004a1d50` plays
one siren per service for the nearest vehicle that reported. While spraying, the fire truck plays the
hose sound (`0x14`) instead.

**Cause.** The code is the same in the original project's `main` (`11977d3`).
`UpdateEmergencySirenAudio` took the nearest vehicle of each service in any state.

**Fix.** Only vehicles driving to a call or chasing count.

**How to test.** Call each service (F2 fire, F3 ambulance, F4 police), one vehicle at a time. The siren
should stop when the vehicle parks, before the crew gets out, and stay off on the way back. Repeat with
the police in chase mode (F5) and after recalling a vehicle that is still on its way. With two vehicles
of the same service out, the siren keeps playing while one of them is still driving to the call.

## Encerrados

### Traffic generation

- **Status:** closed. Merged into this fork's `main` and confirmed in the game. Not sent to the original
  project; that still waits for my review.
- **Original issue:** none known
- **Fork PR:** [PR 24](https://github.com/AKANexus/sim-copter-remake/pull/24)
- **Branch to send:** [`claude/project-thread-hxx5ba`](https://github.com/AKANexus/sim-copter-remake/tree/claude/project-thread-hxx5ba)

**Bug.** Every car of the same model has the same colour, usually almost black. Police cars and
ambulances drive around in ordinary traffic, and all models are equally common.

**Original game, from the decompile.** Ordinary traffic has six models with fixed odds
(`FUN_0049b740`): `AUTO2` 36%, `AUTO5` and `AUTO6` 18% each, `AUTO`, `AUTO3` (the pickup) and `AUTO4`
9% each. Each car then gets one of twelve colours at random (`FUN_004a2060`). Police cars, ambulances
and fire trucks belong to separate pools for dispatch. They and the burglar's car are not painted.

**Cause.** The remake drew from eight models with equal odds, including the police car and the
ambulance, and never ported the painting.

**Fix.** Port both draws. Dispatched vehicles do not change. The colour is kept in saves and replays.

**How to test.** In a new session, watch the streets: cars of the same model should come in different
colours, with no police car or ambulance unless you call one. Then call each service, and save and
load to check that the cars keep their colours. A save made before this fix keeps the police cars and
ambulances already on the map.
