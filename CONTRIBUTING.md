# Contributing

Issues and pull requests are welcome, especially bug reports with a way to reproduce them. Read the
[README](README.md), [docs/README.md](docs/README.md) (the documentation index), [docs/architecture.md](docs/architecture.md),
[docs/port-plan.md](docs/port-plan.md) and [docs/backlog.md](docs/backlog.md) first, and follow the
[Code of Conduct](CODE_OF_CONDUCT.md). Use the issue forms for bug reports (attach `ff7.log` and the perf CSVs) and
feature requests; the pull request template has the checklist below.

- The port replaces the platform layer of the decomp. Keep the decomp's names, signatures and layouts, edit
  files in place with minimal diffs, and never add a Win32 emulation layer. Mark unfinished work with
  `PORT-STUB(<area>)`.
- Build only through `tools/dkp` so everyone uses the same toolchain (`tools/dkp make -j6`, and `tools/dkp make cia`
  if you touch the Makefile, `config/` or the banner).
- Fix root causes. Where practical, add a deterministic check (a scenario with a numeric threshold, a
  frame-compare detector or a trace assertion) that fails before the fix and passes after. See the
  "Verification principle" in the port plan.
- Do not claim something works unless you built it and observed it. Say whether you tested in Azahar or on
  hardware.
- Never include game data, saves, firmware or private paths, and no screenshots except our own emulator captures in
  `docs/media/` (made by `tools/readme_media.py`; the publication scan allows only PNGs under 300 KB there). Run
  `python3 tools/publication_scan.py` and `python3 tools/doc_check.py` before opening a pull request (CI runs both).
- Code you copy from elsewhere needs its source, license and revision recorded in
  [docs/provenance.md](docs/provenance.md) and [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md), and the
  license must be compatible with GPL-3.0.
- Contributions are under GPL-3.0. Tell us in the pull request if AI tools wrote significant parts, and what
  you did to check them.
