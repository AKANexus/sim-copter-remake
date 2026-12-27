# Changes

Personal changes in this fork: how I prefer the game or the tooling to work. They live only on
this fork's `main`. Any of them could be suggested to the
[original project](https://github.com/JamesIV4/sim-copter-remake) later, but none has been.

Bug fixes meant for the original project go in [FIXES.MD](FIXES.MD).

- **Registrados**: noted, to be handled eventually.
- **Em andamento**: being worked on now.
- **Encerrados**: done and merged into this fork's `main`.

Newest first in each section. Each entry says what changed, why it differs from the original
project, and which PR brought it in.

## Registrados

None yet.

## Em andamento

None yet.

## Encerrados

### Xbox controller layout in the helicopter

[PR 3](https://github.com/AKANexus/sim-copter-remake/pull/3), 2026-12-27

| Control | Original project | This fork |
| --- | --- | --- |
| Hold `A` | Climb | Tool wheel |
| Hold `B` | Descend | Dispatch wheel |
| `LB` / `RB` | Tool wheel / dispatch wheel | Slide left / right |
| `RT` / `LT` | Climb / descend, shared with `A` / `B` | The only climb / descend controls |
| `R3` + right stick, `R3` + triggers | Camera zoom and framing | Removed from the controller |

- The wheels have no cancel button. Releasing `A` or `B` with the right stick centred closes the
  wheel without doing anything.
- The right stick is still free look, except while a wheel is open.
- Keyboard, mouse, on-foot and menu controls are unchanged.

Full layout: [Docs/ControllerSupport.md](Docs/ControllerSupport.md).

### Build script finds Unreal in other folders

[PR 2](https://github.com/AKANexus/sim-copter-remake/pull/2), 2026-12-27

`RebuildUnrealCpp.bat` only worked with Unreal at `C:\GameDev\UE_5.8`. It now tries the `UE_ROOT`
environment variable, then that folder, then the Epic Games Launcher's registry entry for 5.8.

Building through `UE_ROOT` is confirmed. The registry lookup is not: on the one machine tried, the
launcher had not registered 5.8.
