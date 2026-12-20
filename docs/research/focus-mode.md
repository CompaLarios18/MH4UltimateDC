# Focus mode: a crosshair and finer aim (USA v1.3.0)

Idea from the Switch mod "True Focus Mode" (MHGU): hold a button, a crosshair shows, and aiming at a
monster gets easier. This is the port's own version, written from scratch for MH4U; nothing of the
Switch mod's code or data is used.

## Stage 1 (done): crosshair and a slower mouse camera

No new hook point, so the code library doesn't need rebuilding.

- `mh4u.ini`: `focus = <3DS button>` (`MH4U_FOCUS`; off by default; pick a button the game doesn't use
  for something you need, as with `kick`), `focus_turn = 0.4` (`MH4U_FOCUS_TURN`: the mouse camera's speed
  while held, 0.05 to 1), `focus_y = 0.45` (`MH4U_FOCUS_Y`: the crosshair's height, 0 top, 1 bottom).
- `MhPadUpdate` reads the button from the held word (`sPad+0x8c`) into `focus_active`.
- `CameraTurnByInput` multiplies the mouse's turn (yaw and pitch, before the angle units) by `focus_turn`
  while it is held. The C-stick's own turn is the game's and is not changed.
- The app draws the crosshair (`port/app/ui/crosshair.cpp`) while `Hooks::FocusActive()` and
  `Hooks::CameraTurnActive()` are both true and the in-game menu is closed.

To check in the game: that the pad bit of the chosen button is what `PAD_BITS` says, and where on the
screen the hunter's attacks really go from the camera (the camera looks at the hunter from behind, so the
screen's middle is not where the weapon points: tune `focus_y` until the crosshair sits on the point the
hunter's forward direction reaches at the usual fighting distance).

## Stage 2 (not started): pull the camera toward a monster part

What is already known (camera.md): the main camera's rig is at `sMhCamera+0xe40`, its position at rig+0x00
and its look-at target at rig+0x10, yaw and pitch as u16 angles at rig+0x84/+0x80 (the hook already writes
them), and `uMhCamera::getProjMatrix` (hooked) gives the projection. So the camera's ray is known without
decompiling more.

What is missing, to find in the user's own dump (never committed):

1. **The monsters' positions**: the list of live large monsters and, per monster, its position and its
   part hit spheres (MT Framework class names are in `mt-classes.md`; look for the enemy manager and an
   `uEm*` model's joint or hit-sphere array). A logging-only hook on a per-frame enemy update is the
   cheapest way to confirm a candidate: log the first float triple of the object each frame while a monster
   walks and check that it changes with it.
2. **The player's position** (to pick the monster in front of the hunter, not behind): the object the
   camera calls `player` in `updatePlayerCamera 0x00c0095c`; `0x00bff694` (the L reset) reads the player's
   angle, which also gives the facing field.

Then stage 2 is small: while focused, take the monster part nearest the camera's ray inside a narrow cone,
and ease the rig's yaw/pitch toward it by a few percent a frame (the same writes `CameraTurnByInput`
makes). A hook that only reads game state and moves the camera needs no difftest of a replaced function;
if one has to replace a function, decompile and verify it first (`docs/AGENT_WORKFLOW.md`).
