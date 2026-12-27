# Input

The port reads the 3DS controls natively. No C code expects a PC keyboard, joystick or mouse. The game logic
above the platform layer is unchanged: it still consumes its own button bits, the 32-bit held and pressed words
of `Input_Update` (`game/src/lib/src/file/file_input_poll_bindings.cpp`, enum `InputButton` in
`game/include/lib/enums/file.h`).

| Piece | File |
| --- | --- |
| Contract (actions, controls, map, touch, `controls.cfg`) | `port/3ds/input_native.h` |
| HID scan, action map, Circle Pad, touch injection, `controls.cfg` | `port/3ds/input_3ds.c` |
| Held and pressed words, auto-repeat | `game/src/lib/src/file/file_input_poll_bindings.cpp` |
| Config > Controller remap screen | `game/src/ff7/src/menu/english/menu_input_config.cpp` |
| Normal / Customize switch | `game/src/ff7/src/menu/english/menu_config_screen.cpp` |
| Touch buttons | `port/3ds/ui_draw.c` |
| Checks | `tools/input_check.py`, `tools/scenarios/input_sweep.json`, `tools/scenarios/input_remap.json` |

## Actions and game bits

Each action of FF7's Config > Controller screen has a fixed mask in the game's held word. The mask follows the
action, not the physical button, so a remap moves the whole mask. Besides the PSX pad bit, the PC game's fixed
bindings set a few extra bits (the Escape key and joystick buttons 1 and 3, the four cursor-key bits); the port
keeps them bit for bit, so INPUT_TRACE logs match the earlier keyboard and joystick build.

| Action | Mask | PSX bit | Extras |
| --- | --- | --- | --- |
| OK | `0x01000020` | Circle | `0x1000000` |
| CANCEL | `0x00010040` | Cross | `0x10000` |
| MENU | `0x00000010` | Triangle | |
| SWITCH | `0x00800080` | Square | `0x800000` |
| PAGEUP | `0x00000004` | L1 | |
| PAGEDOWN | `0x00000008` | R1 | |
| CAMERA | `0x00000001` | L2 | |
| TARGET | `0x00000002` | R2 | |
| ASSIST | `0x00000100` | Select | |
| START | `0x00000800` | Start | |
| UP / DOWN / LEFT / RIGHT | `0x00021000` / `0x00044000` / `0x00088000` / `0x00102000` | directions | cursor bits `0x20000`..`0x100000` |

`0x200000` (Enter) and `0x400000` (mouse) are never produced.

## Default controls

| 3DS control | Action | Game bits |
| --- | --- | --- |
| A | OK | Circle |
| B | CANCEL | Cross |
| X | MENU | Triangle |
| Y | SWITCH | Square |
| L / R | PAGEUP / PAGEDOWN | L1 / R1 |
| ZL / ZR (New 3DS) | CAMERA / TARGET | L2 / R2 |
| SELECT | ASSIST | Select |
| START | START | Start |
| D-pad, Circle Pad | UP, DOWN, LEFT, RIGHT | directions |
| C-stick | unbound (bindable on a New 3DS) | |

On an Old 3DS, CAMERA and TARGET are unbound: the bottom screen shows L2 and R2 touch buttons, and either action
can be remapped to a physical button.

Directions: each axis on its own, so diagonals work. A held D-pad arm decides its axis; otherwise the Circle Pad
counts beyond 23 of about 156 (the PC joystick's 35%/65% thresholds). The C-stick counts only when an action is
bound to it.

## Touch buttons

The bottom-screen buttons are semantic and fixed: Menu (MENU), OK, Cancel, Start, and on an Old 3DS, once a game
is running, L2 (CAMERA) and R2 (TARGET) under the party cards. Each injects its action for 4 polls; touching again
extends it. Mark writes a performance marker ([performance-logging.md](performance-logging.md)).

## Remapping

Config > Controller: Normal is the default map; Customize is the saved custom map. With Customize selected, OK
opens the remap screen, one "3DS" column:

- the ten button actions (OK .. START) can be bound to A, B, X, Y, L, R, ZL, ZR, START, SELECT, and on a New 3DS
  the four C-stick directions;
- the four direction rows are fixed (D-pad and Circle Pad); choosing one plays the invalid sound;
- OK on a row, then the new button. A button already bound to another action swaps the two, as the PC editor did.
  The new map is live at once; `Input_Update(0)` right after the bind leaves no pressed edge for the next frame.
  `plat_input_capture` reports each press once, and the screen drops the presses of the frame that opened the
  capture (where the PC flushed its keyboard buffer): the menu can run two logical frames on one scan
  (`Menu_ModuleFrame` catching up), and without that the OK press itself became the binding;
- CANCEL (whatever it is bound to now) leaves the screen; leaving Config saves `controls.cfg`.

The map is applied when the held word is built, so a remap takes effect on the next frame. Swapping can leave an
action unbound (on an Old 3DS, binding CAMERA to A leaves OK unbound); the touch OK, Cancel, Menu and Start
buttons still work then.

## `controls.cfg`

`sdmc:/3ds/ff7-3ds/controls.cfg`, 24 bytes, replaces the PC's `ff7input.cfg`:

| Offset | Size | Value |
| --- | --- | --- |
| 0 | 4 | `F73I` |
| 4 | 1 | version 1 |
| 5 | 1 | mode: 0 Normal, 1 Customize |
| 6 | 1 | count 14 |
| 7 | 1 | 0 |
| 8 | 14 | the custom map: one PlatControl per action, in action order (`input_native.h`) |
| 22 | 2 | sum of bytes 0..21, little-endian |

The file always holds the custom map, also in Normal mode, so switching back to Customize finds it. A missing or
invalid file (size, magic, version, mode, count, checksum, a control bound twice, a D-pad arm on a button
action, moved directions) gives the defaults. Boot logs one of `input: controls.cfg loaded <hex>`,
`input: controls.cfg missing` or `input: controls.cfg invalid`; saving logs `input: saved controls.cfg <48 hex>`.

## Platform chords

Not part of the map and not remappable: START+SELECT quits to the Homebrew Launcher (shell), L+R+SELECT writes a
performance marker, ZL+ZR+SELECT (New 3DS) switches the frame pacer between `pace=game` and `pace=vblank` while
playing, with a log line and a performance marker ([frame pacing](performance-logging.md#frame-pacing-stage-1-pacegamevblank)).
The game also sees the three buttons (L2, R2 and Select), as it sees L+R+SELECT. The battle flee chord stays semantic: L1+R1, that is PAGEUP+PAGEDOWN, wherever they are bound.

## One scan per frame

`plat_input_poll` (main loop, once per frame) is the only `hidScanInput`. The shell's quit check, the performance
marker and the bottom-screen UI read the same scan. `plat_input_held` recomputes the held word from that scan and
the current map on every call, so the game's repeated `Input_Update` calls in one frame agree.

After a system applet (the text-entry keyboard), `plat_input_suppress_until_release` makes the controls and the
touch held at the next scan count as released until they are let go, so the press that closed the applet does not
reach the game.

## Checks

```sh
tools/dkp make -j6 EXTRA_DEFS="-DINPUT_TRACE"
python3 tools/azahar_run.py run ff7-3ds.3dsx ~/.local/share/ff7-3ds/runs/input-sweep --scenario tools/scenarios/input_sweep.json
python3 tools/input_check.py trace ~/.local/share/ff7-3ds/runs/input-sweep/ff7.log [--baseline BASE_LOG]
python3 tools/azahar_run.py run ff7-3ds.3dsx ~/.local/share/ff7-3ds/runs/input-remap --scenario tools/scenarios/input_remap.json
python3 tools/input_check.py remap ~/.local/share/ff7-3ds/runs/input-remap/ff7.log
tools/dkp sh -c '$DEVKITARM/bin/arm-none-eabi-nm -C build/target/ff7-3ds.elf' > ~/.local/share/ff7-3ds/runs/input-nm.txt
python3 tools/input_check.py nm ~/.local/share/ff7-3ds/runs/input-nm.txt --allow-transitional
python3 tools/input_check.py grep --allow-transitional
python3 tools/input_check.py --selftest
```

- With `-DINPUT_TRACE`, `Input_Update` logs every change of the held word:
  `input: game held %08x pressed %08x hid %08x` (`hid` is the raw `hidKeysHeld`). The prefix is the one the
  earlier keyboard and joystick build logged, so the two traces compare.
- `trace`: `input_sweep.json` presses every control alone at the title (B X Y L R ZL ZR SELECT, L+R, the D-pad
  and Circle Pad directions, START and A), then in the first field taps the Menu touch button and opens the menu
  with X. Each control's first press must give the held word above with pressed equal to held, then held 0;
  the touch button must give `00000010` and open the menu (`START OF MENU SYSTEM` after `Field Start`).
  `--baseline` compares each control's first press with the same scenario on a build with the earlier PC-style input
  (with `-DINPUT_TRACE`; that build's source is not in this repository's history).
- Old 3DS: the same check on a profile copy with `is_new_3ds=false` in its `qt-config.ini` (`AZAHAR_PROFILE`), with
  `tools/scenarios/input_sweep_old3ds.json`, which also taps the L2 and R2 touch buttons. `trace` reads the model
  from the log (`input: native 3DS input (Old 3DS)`) and then requires ZL and ZR to give nothing and the touch
  buttons to give `00000001` and `00000002`.
- `remap`: `input_remap.json` binds CANCEL to Y in Config > Controller and leaves with Y twice. The fresh boot
  must log `controls.cfg missing`, the saved file must be mode 1 with CANCEL on Y and SWITCH on B, and afterwards
  Y gives `00010040` and B `00800080`.
- `nm` and `grep`: no linked symbol and no source line (comments aside) refers to the PC keyboard, mouse or
  joystick, except the transitional list below.

## What the PC input became

- DirectInput keyboard and mouse, WinMM joystick (`game/src/lib/src/input/input.cpp`), the binding table and its
  defaults, the key and mouse capture, cursor and mouse-repeat functions: removed. `Input_LoadAllDefaults` loads
  the native default map.
- The window message handlers the module tables install (`App_OnKeyMessage`, `App_OnMouseMessage`,
  `Field_ModuleMouse`, `GameOver_ModuleKeyboard`, `Mini_CoasterKeyboard`, `Mini_CondorKeyboard`): empty, kept as
  symbols. Unreferenced keyboard code (`Battle_HandleDebugKeyMessage`, `Input_IsCtrlF2Down`, the submarine's
  debug keys, the condor and chocobo alternate keyboard bindings): deleted.
- The menu cursor readers keep their `mouseMask` argument and ignore it.
- `plat_key_state` (`port/3ds/platform.h`) and the `WM_KEY*`, `WM_CHAR`, `WM_SYSKEY*`, `WM_*BUTTON*`,
  `WM_MOUSEMOVE` and `VK_*` codes: removed.

## PORT-STUBs

- `PORT-STUB(input)` in `game/src/ff7/condor/condor_input_latch_cursor.cpp`: Fort Condor's cursor mode followed
  the PC mouse (buttons as Circle and Cross, motion through the engine context's cursor). Nothing turns it on now
  (its F12 toggle is gone), so it stays dormant until a touch-screen cursor drives the cursor position.

## Transitional, until the text-entry area lands

The name entry screen (`game/src/ff7/src/menu/english/menu_name_entry_screen.cpp`, text-entry area) still types
from a PC keyboard. Until its 3DS system-keyboard rewrite is merged these stay, inert, marked
`TRANSITIONAL(textentry)` and used only by that file; `tools/input_check.py nm|grep --allow-transitional` checks
exactly that:

- `DI_KeyboardGetState`, `DI_KeyboardGetNextEvent`, `DI_KeyboardFlushBuffer` (return 0), in
  `game/src/lib/src/input/input.cpp` and `game/include/lib/api/input.h`;
- `Input_LoadKeyboardDefaults` (a no-op) and the unused `g_InputBindings` (`DAT_009a85e8[3][25]`), in
  `file_input_poll_bindings.cpp` and `game/include/lib/api/file.h`;
- `DIK_LSHIFT`, `DIK_RSHIFT`, `DIK_SPACE`, `DIK_BACK`, `DIK_SEMICOLON`, `DIK_EQUALS` in
  `game/include/lib/enums/file.h`;
- `Menu_DebugHotkeyPoll`, defined and called in the name entry screen itself.

Then the lead deletes them and excludes `game/src/lib/src/input/input.cpp` through `port/exclude/input.txt`.
