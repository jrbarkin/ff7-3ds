# Roadmap

Direction, not a promise. Current problems are in [docs/backlog.md](docs/backlog.md), the architecture is in
[docs/architecture.md](docs/architecture.md) and the plan in [docs/port-plan.md](docs/port-plan.md).

## Where it stands (v0.1.0-alpha.5)

| Goal | State |
| --- | --- |
| Boot to the first field and first battle in Azahar | Done |
| Fix the issues from the first play-through (UI during movies, dialogue text, battle swirl, scroll black bar) | Done, each with a deterministic check |
| Prebuilt releases: `.3dsx`, installable `.cia` and the SD data builder | Done, with a standalone builder for Linux and Windows ([docs/releasing.md](docs/releasing.md)) |
| The game's data tables read from the player's own `ff7_en`, not carried in the program | Done in alpha.5 ([docs/provenance.md](docs/provenance.md)) |
| First run on a real New 3DS with performance logging | Done, and a hardware session for each test build since |
| Play through the opening and the first areas on a New 3DS | The first reactor, its boss included. Further: not yet |
| The game's own speed, and smooth movies, on a New 3DS | Done in alpha.4: fields 30 fps, battles 15, menus 60, the rates the game asks for; movies without late frames |
| HOME button and quitting | Done in alpha.5 for HOME (alpha.4's fix was not the cause); HOME then Close and Menu > Quit since alpha.4. Sleep mode and HOME while saving: not yet tried on a console |
| The game's memory laid out as on the PC (frozen scenes, cameras, some effects and minigames) | Fixed in alpha.5. The summons, Fort Condor and the submarine game: not yet checked by eye on a console |
| Stereoscopic 3D on the top screen | Battles: done, with the 3D slider. Fields: experimental, off by default ([docs/stereo.md](docs/stereo.md)) |
| Menus, saving and loading, name entry (3DS system keyboard) | Partly: most menus have not been tested one by one |
| World map and minigames | Not tested |
| Old 3DS support | Untested. On a New 3DS in its Old 3DS mode: movies 15 fps, battles 12 with the old pacing (15 expected with the new one), fields 16-21 of 30 |
| A release that is no longer an alpha | After a longer play-through on hardware |

## Next

- **Field 3D as a feature:** backgrounds with consistent depth (cut-out tiles joined to the rest of their object, or
  a depth estimate the builder makes from the player's own files), depth scaled per field from its walkable floor,
  then on by default. The PC 3D viewer (`tools/scene_viewer.py`) previews it without a console.
- **Old 3DS fields at full speed:** model transforms on the GPU and a direct driver path past the Direct3D
  translation layer.
- **Further on hardware:** past the first reactor, the world map and the minigames; sleep mode, HOME while saving,
  and the summons.

Deferred: a picture using the full 400-pixel width (it needs many per-effect fixes). Not planned: 60 fps (the game's logic is tied to its frame rate).

Everything is checked deterministically where possible: scripted scenarios, frame comparison with the PC
game and call-stream traces, rather than by eye alone.
