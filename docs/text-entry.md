# Text entry (naming screens)

Naming uses the 3DS system keyboard applet (libctru `swkbd`). Nothing in the game expects a PC keyboard.
FF7's own pad-driven glyph grid stays in the code as a fallback.

## Screens

Every naming screen goes through the field opcode MENU (0x49) request 6, which calls
`Menu_NameEntryModuleUpdate(arg)` in `game/src/ff7/src/menu/english/menu_name_entry_screen.cpp`.

| Field | Entity | arg | Character |
| --- | --- | --- | --- |
| md1_1 | `av_m` (Biggs) | 0 | Cloud; the name is also copied to `chars[6]` for Young Cloud |
| md1_1 | `ba` (Barret) | 1 | Barret, just before Barret's run tip (line 42) |
| mds7pb_1 | | 2 | Tifa |
| chrin_1b | | 3 | Aeris |
| blin68_2 | | 4 | Red XIII |
| yougan2 | YUFI | 5 | Yuffie |
| games | | 6 | Cait Sith (template reset first) |
| sininb2 | | 7 | Vincent (template reset first) |
| rcktin2 | | 8 | Cid |
| frcyo (two calls), elmin4_2 | | 100 | Chocobo (arg 0x64 or more becomes id 9) |

Characters 0..8 take 9 glyphs (`gSavemap.chars[id].name`, 0xFF at the tenth byte). The chocobo takes 6 glyphs
(`gSavemap.chocoboName`); its 0xFF terminator lands on the byte after them, as in retail. Defaults come from
`g_DefaultCharacterNameGlyphsById`.

## Flow

1. `Menu_NameEntryInit` runs as before (template reset, portraits, default name in the buffer).
2. On the first frame with the fade finished, `Menu_NameEntryFrame` calls `plat_textentry_request` with the
   default name, the kernel text "Please enter a name." as the hint, and the length limit (9, or 6).
   Pad input to the glyph grid is ignored while the request is open.
3. `plat_textentry_service()` (port/3ds/textentry_swkbd.c) runs once per frame from the main loop, before
   `plat_input_poll` and outside any Citro3D frame. It runs the applet: normal keyboard, left button "Default",
   right button "OK", not empty or blank, a filter callback that rejects characters outside the set ("Use
   letters, digits and common punctuation"), HOME, reset and power allowed. Afterwards it calls
   `plat_input_suppress_until_release` so the press that closed the keyboard does not reach the game.
4. The name entry polls the result in the same frame:

| Result | Action |
| --- | --- |
| OK | Validate again (Azahar's HLE applet does not run the filter callback). If anything was stripped, the text is blank or too long, ask again with the cleaned text and a hint. Otherwise convert to glyphs, fill `g_MenuNameEntryBuffer` and commit. |
| Default | `Menu_LoadDefaultNameEntryBuffer`, then commit. FF7 has no cancel; this matches the PC's Default followed by Select. |
| HOME | The service asks again on the next frame. |
| Reset or power | The main loop exits. |
| Any other applet error | Logged once; the pad glyph grid (Circle/Cross/D-pad) takes over. |

The commit (`Menu_NameEntryCommitBuffer`, shared with the grid's Select command) writes the savemap, starts the
fade out and logs `name: char <id> button <1 OK, 0 Default, -1 grid> text '<utf8>'`. The join is finished by
`Menu_NameEntryFinishJoiningCharacter` when the fade ends, as before.

## Character set and limitation

FF7 glyph g is ASCII g+0x20 for the printable ASCII range ' '..'~' (glyphs 0x00..0x5E), a superset of the PC grid's
70 characters. Rejected: DEL, controls, every non-ASCII character, and any byte that could become a text control
code (0xE0 and up) or the 0xFF terminator. `port/3ds/textentry_convert.c` does the conversion (pure C, tested on the
host); it strips what is not allowed and truncates to the limit.

Limitation: the font has Latin-1 letters above glyph 0x5E, but `port/3ds/ui_state.cpp` drops glyphs above 0x5E, so
they are not offered. To lift it, let `ui_state.cpp` draw those glyphs and extend `te_char_ok` and the converter with
the Latin-1 map; the converter vectors in `tools/name_check.py` then change accordingly.

## Automation

Azahar uses its HLE software keyboard (a Qt dialog, shown as a small window in the emulated screen area) and writes
`SWKBD input dialog finished, text=..., button=...` to `azahar_log.txt` (button 1 = right/OK, 0 = left/Default).
`tools/azahar_run.py` has the scenario step `{"swkbd": {"text": "Zack", "button": "ok"|"default", "timeout": 60}}`;
see [testing-azahar.md](testing-azahar.md). `tools/azahar_state.py` reads the names back from the savemap
(`char_name_0..8`, `chocobo_name`, `name_entry_active`, group `names`). Scenarios: `tools/scenarios/name_swkbd.json`
(Zack by keyboard, Barret by Default, screenshot of line 42) and `tools/scenarios/to_name_entry.json`.

Checks: `python3 tools/name_check.py --selftest` builds the converter with the host `cc` and runs the vectors (ASCII
round trip, 'Zäck€' stripped to 'Zck', 12 characters cut to 9 or 6, blank rejected, no output byte at or above 0x5F or
0xFF inside the name). With no host C compiler the selftest skips with a notice; that is a known limitation, and the
vectors then only run where a compiler exists. `python3 tools/name_check.py report RUN` checks the `name:` lines of a
run folder.

Screenshots must be taken after the dialog closes; the screen crops assume the magenta layout.
The system applet itself (layout, touch input, HOME handling) is only checked on hardware.
