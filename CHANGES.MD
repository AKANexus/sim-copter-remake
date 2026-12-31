# Changes

Personal changes in this fork: how I prefer the game or the tooling to work. They live only on
this fork's `main`. Any of them could be suggested to the
[original project](https://github.com/JamesIV4/sim-copter-remake) later, but none has been.

Bug fixes meant for the original project go in [FIXES.MD](FIXES.MD).

- **Registrados**: noted, to be handled eventually.
- **Em andamento**: being worked on now.
- **Encerrados**: done and merged into this fork's `main`, or closed as not needed.

Newest first in each section. Each entry says what changed, why it differs from the original
project, and which PR brought it in.

## Registrados

### Traffic on Unreal's MassTraffic

Replace the traffic rules with MassTraffic, the traffic system Epic made for its City Sample. It already
has lanes, following distances and traffic lights.

**Why it waits.** It would have to be fitted to this game: lanes built from any SimCity 2000 city, and the
Speeder, the burglar, dispatched vehicles, the megaphone and traffic jams on top. The current rules are
being corrected first, in [FIXES.MD](FIXES.MD#vehicle-driving). Come back to this if that is not enough.

### Firefighter radio

A radio voice for the firefighters, like the ones the police and the paramedics have.

### Camera adjustment mode

A mode, entered with a key, an option or a menu, that pauses all game mechanics (vehicles, mission
timers, fuel use and so on) while the player adjusts the chase camera with the sticks or with
`W` `A` `S` `D` `Q` `E` `R` `F`. Leaving the mode unpauses everything.

## Em andamento

### Emergency lights light the street

[PR 35](https://github.com/AKANexus/sim-copter-remake/pull/35), open. Not built or tested in the game yet.

The flashing lights of dispatched police cars, fire trucks and ambulances light the street around them a
little. The original has no such light. `SimCopter.Dispatch.RoofLightGlow` in the console sets the
strength: 1 is the default, 0 is off.

The ambulance also gets two red and two white lamps on its roof, because its original model has none.

**Builds on** the police lights fix in [FIXES.MD](FIXES.MD#police-cars-have-no-flashing-lights)
([PR 34](https://github.com/AKANexus/sim-copter-remake/pull/34)).

### Police clear a traffic jam one car at a time

[PR 37](https://github.com/AKANexus/sim-copter-remake/pull/37), open. Tested in part; the latest version is not built or tested yet.

Police at the scene (F4), at the spotlight (F5) or held up by traffic free one car every 1.5 seconds,
within three tiles, from the front of the queue. No car disappears. A freed car that cannot drive on turns
round at once, if there is room.

On the way to a call they clear their own path first, starting with the car right in front. If it has no room
to turn round, the oncoming lane stops and makes room.

A car that has stood aside for the police for 10 seconds drives on, and ignores the order until that police
car is gone. The original has no such limit.

In the original, police free a car only by running into it, and it is taken off the map (`FUN_0049be50`).
Before this change, the whole jam ended when F4 police arrived, and F5 police did nothing.

**Builds on** the traffic fixes in [FIXES.MD](FIXES.MD#only-one-car-is-ever-in-a-traffic-jam) and the jam
test mode below.

### Traffic jam test mode

[PR 33](https://github.com/AKANexus/sim-copter-remake/pull/33), open. Not built or tested in the game yet.

`SimCopter.Traffic.JamTest 1` in the console, or **Jam test** in the debug panel (`Ctrl+Alt+D`), crowds
the streets for testing traffic jams. `SimCopter.Traffic.JamTest 0` goes back to normal traffic. It is
always off when the game starts.

| | Normal | Jam test |
| --- | --- | --- |
| Cars | 160, up to 65 tiles from the player | 600, up to 20 tiles from the player |
| A traffic jam nobody clears | Ends after 90 seconds, or when the player flies away from it | Never ends |

The megaphone and the police still clear jams. `SimCopter.Traffic.JamTestCars` sets the number of cars.

## Encerrados

### Sports car in the traffic

[PR 25](https://github.com/AKANexus/sim-copter-remake/pull/25), 2026-12-30. Tested in the game.

A seventh model for ordinary traffic: a low sports car with a rear wing, drawn like the original
cars (flat colours, black windows, eight-sided wheels) and painted in the same random colours. About
8% of cars, as common as the pickup. The original game has six models and none is a sports car.

The Speeder always drives one. In the original game it can be any ordinary car. The burglar keeps their
own car.

The console command `SimCopter.Speeder.Show 1` gives the nearest Speeder a floating tag like the
missions have, for testing. `SimCopter.Speeder.Show 0` turns it off.

**Builds on** the traffic generation fix in [FIXES.MD](FIXES.MD)
([PR 24](https://github.com/AKANexus/sim-copter-remake/pull/24)).

### Console, AI debug and debug camera keys

[PR 26](https://github.com/AKANexus/sim-copter-remake/pull/26), 2026-12-30. Tested in the game.

| | Original project | This fork |
| --- | --- | --- |
| Console | `~` | `'` |
| AI debug (Unreal's Gameplay Debugger) | `'` | `F10` |
| Debug camera | `;` | `F11` |
| Full screen | `F11` or `Alt+Enter` | `Alt+Enter` |

**Why.** On a Brazilian keyboard, `'` is the key left of `1`, and it opened the AI debug instead of
the console.

### Aim the dispatch with the camera

**Not implemented.** Closed on 2026-12-27 as not needed, because the Top down view from
[PR 9](https://github.com/AKANexus/sim-copter-remake/pull/9) already covers it: there, the
searchlight follows the camera, also while choosing what to dispatch.

The idea was for the searchlight to follow the camera while the dispatch wheel was open, in any view,
and to return to its previous position afterwards.

### Whole helicopter shadow in the Top down view

[PR 18](https://github.com/AKANexus/sim-copter-remake/pull/18), 2026-12-27. Tested in the game.

The helicopter stays invisible in the Top down view, but its whole shadow is on the ground. Before,
only the hull cast one. The rotors, the water cannon and the harness bracket now do too.

**Builds on** [PR 9](https://github.com/AKANexus/sim-copter-remake/pull/9), which created this view.

### Subtitles for voices

[PR 17](https://github.com/AKANexus/sim-copter-remake/pull/17), 2026-12-27. Tested in the game.

English subtitles for the dispatcher, the pilot's megaphone, and the police and paramedic voices,
with a switch in Settings > Options > Interface. The original game has none. The text of all 144
clips has been checked by ear.

### The original burglar's reaction to the spotlight

[PR 13](https://github.com/AKANexus/sim-copter-remake/pull/13), 2026-12-27. Tested in the game.

The burglar drives like ordinary traffic until the spotlight finds them, and then flees. In the
original project it is the other way round: fast until lit, then slower.

| Burglar's car | Original project | This fork, as in the original game |
| --- | --- | --- |
| Not lit yet | 1.75x | 1.0x |
| Lit from up to 2 tiles | 1.05x | 1.20x |
| Lit from 2 to 4 tiles | 1.32x | 1.50x |
| Lit from 4 to 6 tiles | 1.52x | 1.74x |
| Out of the light, for about 20 s | 1.75x | 2.0x |

The car also stops counting as lit about half a second after the light leaves it. In the original
project it counts as lit while the spotlight is on, wherever it points. The police can only stop a lit
car, so the light has to stay on it.

**Why.** This is how the original game does it (`FUN_004b89e0`, `FUN_0049be50`). The original project
gave the burglar the rule of the ambient Speeder, which is unchanged here.

**Builds on** two fixes in [FIXES.MD](FIXES.MD): the police chase (PR 11) and the vehicle speed (PR 12).

### Toggle the spotlight with R3 alone

[PR 10](https://github.com/AKANexus/sim-copter-remake/pull/10), 2026-12-27

Clicking R3 toggles the spotlight. In the original project, R3 is a modifier: holding it turns the
left stick into a slide, makes `X` toggle the spotlight, and blocks the winch and megaphone controls
on the D-pad.

**Why.** `LB` and `RB` already slide the helicopter, so R3 is free for the spotlight, with no
combination to hold.

### Rework the three views

[PR 9](https://github.com/AKANexus/sim-copter-remake/pull/9), 2026-12-27

The view button steps through three views, as in the original game, instead of the four of the
original project: Chase, Top down, Cockpit.

- **Chase:** unchanged. The camera adjustment mode above is a separate item.
- **Top down:** a camera immediately below the helicopter, like the onboard camera of a police
  helicopter.
  - A crosshair marks the point straight down, to aim the bucket and the harness.
  - The camera turns to any angle but not above the horizon, and the helicopter is never visible.
  - The searchlight follows the camera, and returns to its previous position on leaving the view.
- **Cockpit:** a camera immediately in front of the helicopter, limited to 45 degrees left and right
  and 25 degrees up and down.
  - The water cannon is visible when fitted. The decompiled original does the same.
  - The water cannon turns with the camera, and the jet goes where the camera points.
- The second view of the original project, Orbit, was removed.

### Easier hangar with the controller

[PR 7](https://github.com/AKANexus/sim-copter-remake/pull/7), 2026-12-27. Merged before being compiled or tested in the game.

Three changes to the hangar's Upgrades page:

- **One selection per item.** The yellow selection border could land on an item's icon or on its
  description, and both do the same thing. It now surrounds the whole item.
- **Jump to the right button.** Choosing an item moves the selection to Buy if the player does not
  own it, or to Sell if they do. If they cannot afford it, the selection stays on the item. After a
  purchase or sale it returns to the item.
- **`B` goes to Done.** With Done selected, both `A` and `B` leave the page.

In the rest of the hangar, `B` is now Back: Catalog, Mission Log and Inventory return to the hangar's
main page, and from there `B` leaves the hangar. Before, `B` did nothing there. The other menus
already worked this way, except the main menu, where `B` still does nothing.

### One controller menu on A

[PR 8](https://github.com/AKANexus/sim-copter-remake/pull/8), 2026-12-27

`A` opens a menu with dispatch, tools and passengers, instead of one wheel on `A` and another on `B`.
Nothing has to be held.

| Where | `A` | `B` | `X` | `Y` | D-pad |
| --- | --- | --- | --- | --- | --- |
| Dispatch (opens first) | Dispatch | Close | Recall the unit closest to the spotlight | | Left: passengers. Right: tools |
| Tools | Equip | Close | | | Left: dispatch |
| Passengers | | Close | | Drop, after a confirmation | Right: dispatch. Up/down: choose the passenger |

- The left stick, instead of the right one, points at the option. The centre of the
  wheel is empty, and `A` with nothing highlighted just closes the menu.
- The helicopter does not respond to the left stick while a wheel is open. `RT` / `LT` and
  `LB` / `RB` still work, and the right stick stays free look.
- A direction already held when a wheel opens or closes is ignored until the stick centres or
  changes direction.
- `X` in the dispatch wheel also reaches a unit still on its way, when the spotlight is near the place
  it was sent to.
- The controller no longer recalls every dispatched vehicle at once. The original game has something
  close to the new `X`: Shift+F2-F5, which releases one chosen service around the spotlight.
- Outside the menu, `B` does nothing.

### Xbox controller layout in the helicopter

[PR 3](https://github.com/AKANexus/sim-copter-remake/pull/3), 2026-12-27. PR 8 above later replaced the wheels described here.

| Control | Original project | This fork |
| --- | --- | --- |
| Hold `A` | Climb | Tool wheel |
| Hold `B` | Descend | Dispatch wheel |
| `LB` / `RB` | Tool wheel / dispatch wheel | Slide left / right |
| `RT` / `LT` | Climb / descend, shared with `A` / `B` | The only climb / descend controls |
| `R3` + right stick, `R3` + triggers | Camera zoom and framing | Removed from the controller |

- The wheels have no cancel button. Releasing `A` or `B` with the right stick centred closes the
  wheel without doing anything.
- The right stick selects the option while a wheel is open, as in the original project. The rest of
  the time it is still free look.
- Keyboard, mouse, on-foot and menu controls are unchanged.

Full layout: [Docs/ControllerSupport.md](Docs/ControllerSupport.md).

### Build script finds Unreal in other folders

[PR 2](https://github.com/AKANexus/sim-copter-remake/pull/2), 2026-12-27

`RebuildUnrealCpp.bat` only worked with Unreal at `C:\GameDev\UE_5.8`. It now tries the `UE_ROOT`
environment variable, then that folder, then the Epic Games Launcher's registry entry for 5.8.

Building through `UE_ROOT` is confirmed. The registry lookup is not: on the one machine tried, the
launcher had not registered 5.8.
