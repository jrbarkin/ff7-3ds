## Change

What changed, and why. Link the backlog item or issue if there is one.

## Checklist

- [ ] Built with `tools/dkp make -j6` (and `tools/dkp make cia` if the Makefile, `config/` or the banner changed).
- [ ] Ran the relevant scenario or check (name it and say Azahar or real hardware), or say why none applies.
- [ ] If this fixes a bug: a deterministic check was added (a scenario with a threshold, a frame-compare detector or a trace assertion) that fails before the fix and passes after, or the reason none exists is stated.
- [ ] `python3 tools/doc_check.py` passes (the documentation matches the tree).
- [ ] `python3 tools/publication_scan.py` passes.
- [ ] No game data, saves, firmware or retail screenshots (README images are our own emulator captures only).
- [ ] Copied or derived code has its source and license recorded in `docs/provenance.md` and `THIRD_PARTY_NOTICES.md`, and is GPL-3.0 compatible.
- [ ] The change is under GPL-3.0, the project's license.

## How it was tested

Azahar scenario, real hardware, or not tested (say why).

If AI tools wrote significant parts, say so and say how you checked them.
