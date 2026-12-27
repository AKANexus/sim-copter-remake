# Controller Support

The game uses Xbox-style button names below. Controller input is context-sensitive so the same
buttons can cover flight, dispatch, tools, and passengers without removing
the existing keyboard and mouse controls.

## Helicopter

| Control | Action |
| --- | --- |
| Left stick | Analog equivalent of `WASD`: forward/back pitch and coordinated left/right turn. Selects a segment while a radial is open |
| Right stick | Free look: pan/orbit the camera like holding the right mouse button, also while a radial is open |
| `RT` / `LT` | Climb / descend; on the ground these also hold engine start / shutdown |
| `LB` / `RB` | Slide left / right, equivalent to `Q` / `E` |
| `A` | Open the tool radial; press again to select |
| `B` | Open the dispatch radial; press again to select |
| `Y` | Exit the helicopter when it is safely landed |
| View / Back | Cycle camera view |
| Menu / Start | Pause or resume |
| `L3` | Show / hide contextual button help |
| `R3` + left-stick X | Analog lateral slide |
| `R3` + `X` (Square on PlayStation) | Toggle the spotlight |

Camera zoom and framing height in the helicopter are keyboard and mouse only for now. The
controller has free look and view cycling.

## Dispatch radial

Press `B` to open the dispatch radial, point at Fire Truck, Police, Ambulance, or Police (Chase) with the left
stick, and press `B` again to send it.

| Control while the radial is open | Action |
| --- | --- |
| `Y` | Recall every active dispatch and chase vehicle, then close |
| `B` | Dispatch the highlighted service; with the stick centred, Cancel closes without dispatching |

The spotlight determines the dispatch and chase tile. Recall All is immediate and does not require
a valid spotlight target; the original Shift+F2-F5 bindings retain their selected-service,
spotlight-local release behavior.

## Tool radial and use

Press `A` to open the tool radial, point with the left stick, and press `A` again to equip the
highlighted installed tool. With the stick centred, Cancel closes the radial and keeps the current tool.

| Control | Action |
| --- | --- |
| `X` | Activate the equipped tool; held tools remain active until `X` is released |
| `A`, then `X` | Open passenger selection |
| D-pad up/down with bucket selected | Raise/lower the bucket |
| D-pad up/down with rescue harness selected | Raise/lower the harness |
| D-pad left/right with megaphone selected | Select the previous/next message |

The radial only contains tools installed on and available to the current helicopter.

## Passengers

Press `A` to open the tool radial, then `X` to enter passenger-selection mode. The selected seat is highlighted on the dashboard.

| Control in passenger-selection mode | Action |
| --- | --- |
| D-pad left/right | Select a passenger |
| `A` | Open the Drop / Cancel confirmation |
| D-pad left/up or right/down | Select Drop or Cancel |
| `A` | Confirm the highlighted choice |
| `B` | Back out one level; press again to leave passenger mode |
| `X` | Leave passenger mode immediately |

## On foot

| Control | Action |
| --- | --- |
| Left stick | Move |
| Right stick | Look |
| `A` | Jump |
| `X` | Put down a carried mission person |
| `Y` | Enter a nearby helicopter |
| Menu / Start | Pause or resume |

Mission-person pickup remains proximity-driven, as in the existing on-foot mission flow.

## Menus

The front end, city and save pickers, pause/settings pages, confirmation dialogs,
hangar pages and airport check-up use spatial controller navigation:

- Left stick or D-pad moves the gold outline toward the control in that direction,
  using its on-screen position. Disabled controls are skipped; focus stops at the edge.
  Outlines follow the visible artwork: the main and pause menus use their recessed
  label bezels, city previews use rounded openings, and dialog buttons follow their
  frames. These visual bounds scale with the page without changing mouse hit regions.
- `A` activates the outlined button, hotspot or checkbox.
- On a slider, list, dropdown or text field, `A` enters the control. The outline turns
  green while adjusting. Use the stick or D-pad to adjust sliders or select list entries,
  then `A` to confirm. Text entry itself uses the platform's text input.
- `B` first leaves an active control, then cancels or goes back one page. On the root
  main menu it stays on the menu; choose Quit and press `A` to exit.
- Hangar catalog tabs and equipment hotspots are included. Settings scroll to reveal
  the selected control. The original main-menu lamps and city preview selection follow
  controller navigation.

Menus show the selection outline without a button-help text strip. Keyboard and mouse
retain their existing controls. The check-up panel owns UI input while open and returns it
to flight when closed.

## Wheel layout and input contexts

The wheels use a compact segmented ring with a clear selected rim and a central title.
They scale down to fit small viewports. Slot zero is above the hub and slots proceed
clockwise. Painting and selection share `GetRadialSlotDirection`; the left stick
reports up as positive Y (Unreal's viewport only negates the right stick), so the pawn flips it for selection. The former constraint-canvas labels
were offset twice because slots default to centre alignment, so the visible labels
were displaced from their selection directions.

Police (Chase) is a separate fourth segment, using the police service in spotlight-chase mode.
One press opens a wheel and a second press of the same button selects. The centre of the wheel is Cancel,
highlighted whenever the stick is centred, and selecting it does nothing. The wheel fades out over
0.25 seconds; the activated segment turns gold and fades over 0.75 seconds. Actions take effect
immediately, and the fading wheel never captures input. Y recalls all and
closes the wheel. A and B do nothing inside the other button's wheel. A and B retain select/confirm and back/cancel in
the passenger menu. Triggers and LB/RB remain available for altitude and sliding while using wheels.
The helicopter ignores the left stick while a wheel is open, as if it were centred. The direction the stick
already holds when a wheel opens or closes keeps its old role until the stick centres, turns to another direction
or is pushed clearly further: flying forward highlights nothing, and choosing a segment does not jerk the aircraft. On foot, A remains jump.

Controller support is a remake-specific scheme; these changes route through the
existing flight, tool and dispatch implementations without changing retail simulation
rules. The original digital collective still uses a trigger threshold of 0.25;
opposed climb/descent commands cancel, as do LB and RB together. LB/RB are digital, so they use
the original slide-key ramp (FUN_00485f50); R3 + left stick uses its joystick path.

The takeoff hint follows the last-used device. Keyboard/mouse activity shows every
live keyboard binding for climb and exit; controller activity shows the controller
alternatives (RT for takeoff, Y for exit by default). It updates while visible,
filters out the other device, and is hidden while a wheel or passenger menu is open.
Neutral stick noise, repeated held-axis reports and releases do not change device.

## Tool cards and contextual button help

The entire card containing the active tool has a broad, soft gold halo. The shared
water card glows for either the bucket or cannon, and the Apache card glows for either
weapon. Individual buttons do not receive selection borders.

Controller help sits at the bottom left immediately above the map, with 16 HUD-scaled
pixels of padding below it. It starts collapsed. Clicking the left stick toggles the
contextual rows; the stick-click icon and Show help / Hide help row always remain.
The setting lasts across helicopter and on-foot possession for the current session.

Expanded help uses imported Kenney Input Prompts icons, and only includes actions for
the current tool, wheel, passenger selection, held R3 or on-foot context.
Exit helicopter appears only while landed and safe to exit.
The megaphone's broadcast row includes the current message; the D-pad icon explains
how to change it without broadcasting. X / Square broadcasts. No top-of-screen tool
help panel is shown. Wheel and passenger control hints live in this list too.

L3 is no longer spotlight toggle. Hold R3 and press X / Square to toggle the spotlight.
D-pad spotlight aiming has been removed with or without R3 held.
Keyboard spotlight aiming remains unchanged.

The active input event's Unreal device descriptor selects Xbox or PlayStation glyphs,
including DualShock, DualSense and Sony identifiers. Switching controllers switches
icons. Unknown and XInput descriptors use Xbox glyphs; a remapping driver that exposes
a PlayStation pad only as a virtual Xbox pad hides the physical brand from Unreal.

Icons: [Kenney Input Prompts](https://kenney.nl/assets/input-prompts), CC0. The selected
PNG files and license are in Content/Slate/ControllerIcons and staged loose for Slate
in packaged builds. No engine plugin or external runtime dependency was added.
