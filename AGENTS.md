# FF7-3DS

The project ports the ff7-pc-decomp source natively to the Nintendo 3DS. Follow [the port plan](docs/port-plan.md) and [the backlog](docs/backlog.md).

- Build only through `tools/dkp` (the pinned devkitARM container). Target ARMv6K with libctru, Citro3D and NDSP. Keep host tools out of the target link.
- Edit decomp files in place and keep the names and signatures other files use. Replace Windows, DirectX, WinMM and x86-assembly code with native 3DS code. Never add a Win32 emulation layer.
- Stay inside your area's write scope (port plan). Ask the lead before changing shared contracts.
- Mark every first-pass gap with `PORT-STUB(<area>)`. Don't report something as working unless it was built and observed.
- Prefer deterministic checks (scenario with a numeric threshold, frame compare, trace assertion) over judgment; see "Verification principle" in the port plan.
- Keep game data, captures and builds out of git, and run `python3 tools/publication_scan.py` and `python3 tools/doc_check.py` before committing docs or tools. Nothing is pushed or published without the owner's approval.
- The project is GPL-3.0; record any copied code in `docs/provenance.md` and `THIRD_PARTY_NOTICES.md`.
