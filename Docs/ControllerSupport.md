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
| `A` | Open the menu, starting on the dispatch radial |
| `X` | Use the equipped tool |
| D-pad | Work the equipped tool, see below |
| `Y` | Exit the helicopter when it is safely landed |
| View / Back | Cycle camera view: Chase, Top down, Cockpit |
| Menu / Start | Pause or resume |
| `L3` | Show / hide contextual button help |
| `R3` + left-stick X | Analog lateral slide |
| `R3` + `X` (Square on PlayStation) | Toggle the spotlight |

In Top down and Cockpit the right stick turns a gimballed camera, up looks up, and it stays where it
is left. Changing view centres it again.

| View | Right stick |
| --- | --- |
| Chase | Orbits the helicopter |
| Top down | All the way round, from straight down up to the horizon. The spotlight points where the camera looks |
| Cockpit | 45 degrees to each side, 25 degrees up and down |

Camera zoom and framing height in the helicopter are keyboard and mouse only for now. The
controller has free look and view cycling.

## Menu: dispatch

The menu has three pages side by side: passengers, dispatch and tools. D-pad left/right moves between
them, and `B` closes the menu from any page. `A` opens it on the dispatch radial. Point at Fire Truck, Police, Ambulance, or Police (Chase) with
the left stick.

| Control | Action |
| --- | --- |
| `A` | Dispatch the highlighted service and close. With the stick centred, it just closes |
| `X` | Recall the dispatched vehicle closest to the spotlight or sent there, of any service, and close |
| D-pad left | Go to passengers |
| D-pad right | Go to tools |
| `B` | Close the menu |

The spotlight determines the dispatch and chase tile, and `X` reaches vehicles
within two tiles of it or sent to within four, so a vehicle still on its way can be recalled. The recalled
vehicle drives back to its station; vehicles already returning are skipped. The controller has no recall-all;
the button on the dispatch card still does it. The original Shift+F2-F5 bindings retain their
selected-service, spotlight-local release behavior.

## Menu: tools

Point with the left stick. The radial only contains tools installed on and available to the current helicopter.

| Control | Action |
| --- | --- |
| `A` | Equip the highlighted tool and close. With the stick centred, it just closes |
| D-pad left | Go to dispatch |
| `B` | Close the menu, keeping the current tool |

## Menu: passengers

The selected seat is highlighted on the dashboard.

| Control | Action |
| --- | --- |
| D-pad up/down | Select a passenger |
| `Y` | Open the Drop / Cancel confirmation for the selected passenger |
| D-pad right | Go to dispatch |
| `B` | Close the menu |

In the confirmation, D-pad left/right switches between Drop and Cancel (up is Drop, down is Cancel), `A`
confirms and `B` goes back to the passengers.

## Using the equipped tool

| Tool | `X` | D-pad |
| --- | --- | --- |
| Water bucket | Hold to dump water | Up/down raises/lowers the bucket |
| Water cannon | Hold to spray | |
| Megaphone | Broadcast the message | Left/right selects the previous/next message |
| Tear gas | Fire a canister | |
| Rescue harness | Lower or stow it fully | Up/down raises/lowers the harness |
| Apache machine gun | Hold to fire | |
| Apache missile | Fire a missile | |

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
- On the hangar's Upgrades page each item, icon and description, is one selection. `A` on it
  moves the outline to Buy, or to Sell if you own it; if you cannot afford it, the outline stays on
  the item. After a purchase or sale it returns to the item. `B` goes to Done, and with Done
  selected `A` or `B` leaves the page. On the other hangar pages `B` goes straight back, and on
  the hangar's main page it leaves the hangar.
- Hangar catalog tabs and equipment hotspots are included. Settings scroll to reveal
  the selected control. The original main-menu lamps and city preview selection follow
  controller navigation.

Menus show the selection outline without a button-help text strip. Keyboard and mouse
retain their existing controls. The check-up panel owns UI input while open and returns it
to flight when closed.

## Wheel layout and input contexts

The wheels use a compact segmented ring with a clear selected rim. The hub is empty so the
view behind it stays visible, and the title sits under the ring.
They scale down to fit small viewports. Slot zero is above the hub and slots proceed
clockwise. Painting and selection share `GetRadialSlotDirection`; the left stick
reports up as positive Y (Unreal's viewport only negates the right stick), so the pawn flips it for selection. The former constraint-canvas labels
were offset twice because slots default to centre alignment, so the visible labels
were displaced from their selection directions.

Police (Chase) is a separate fourth segment, using the police service in spotlight-chase mode.
With the stick centred nothing is highlighted, and `A` closes the menu without selecting. The wheel fades out over
0.25 seconds; the activated segment turns gold and fades over 0.75 seconds. Actions take effect
immediately, and the fading wheel never captures input. `B` closes the menu
and does nothing outside it. Triggers and LB/RB remain available for altitude and sliding while using wheels.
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
