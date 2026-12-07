# Roadmap

Direction, not a promise. Current problems are in [docs/backlog.md](docs/backlog.md), the architecture is in
[docs/architecture.md](docs/architecture.md) and the plan in [docs/port-plan.md](docs/port-plan.md).

| Goal | State |
| --- | --- |
| Boot to the first field and first battle in Azahar | Done |
| Fix the issues from the first play-through (UI during movies, dialogue text, battle swirl, scroll black bar) | Done in Azahar, each with a deterministic check |
| Prebuilt releases: `.3dsx`, installable `.cia` and the SD data builder | First public preview, `v0.1.0-alpha.1` ([docs/releasing.md](docs/releasing.md)) |
| First run on a real New 3DS with performance logging | Not done |
| Play through the opening and the first areas without crashes | Not done |
| Menus, saving and loading, name entry (on-screen keyboard) | Partly |
| World map and minigames | Not tested |
| Performance work driven by on-device logs (movie upload, memory) | Not started |
| Stereoscopic 3D on the top screen | Planned |
| Old 3DS support | Secondary, untested |
| A release that is no longer an alpha | After hardware testing and a playable opening |

Everything is checked deterministically where possible: scripted scenarios, frame comparison with the PC
game and call-stream traces, rather than by eye alone.
