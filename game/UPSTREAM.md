# Upstream: ff7-pc-decomp

`game/src`, `game/include` and `game/config/objects.tsv` were imported unmodified from
https://github.com/dudhasch/ff7-pc-decomp at commit `927dc44f31a401107b0893104bf09b004548fab4`
(2026-11-12). That upstream commit is the baseline: every difference from it in these paths is a port change and
must be a reviewable diff. This repository's history starts with 0.1.0-alpha.5, where the files already carry the
port's changes, so compare with upstream's own checkout.

`game/UPSTREAM-README.md` is upstream's README, kept verbatim. Its build instructions (a Python build script,
the `toolchain/` folder and `config/toolchain.sha256`) describe the upstream repository, which builds a byte-identical
Windows `ff7.exe`; only `src`, `include` and `config/objects.tsv` are vendored here, and this project builds
with `tools/dkp` instead (see [docs/build.md](../docs/build.md)).

## Licensing and publication

The upstream author dedicates their own contribution under CC0 ([`LICENSE`](LICENSE)). The game logic it
reconstructs belongs to Square Enix, and the CC0 dedication cannot grant those rights. The owner has decided
to publish this repository with the decomp vendored in `game/`, under the project's GPL-3.0 for the port's
own code, with the rights position stated in the [README](../README.md#legal) and in
[THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md). The repository contains no game files, movies, music or
Nintendo files (some single constants and short tables of the game's data are still in `game/`, see
[docs/provenance.md](../docs/provenance.md)), and `tools/publication_scan.py` checks that before anything is published. If a rights holder
objects to the vendored source, remove `game/` from the public tree; the maintainers will act on a notice sent through the repository's GitHub contact channels.
