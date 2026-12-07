#!/bin/bash
# Build the two ALIGNFAULT self-test programs (devkitARM, through tools/dkp) and run them on a validation folder.
#   tools/azahar-strict/selftest/run_selftests.sh [validation dir, default ~/.local/share/ff7-3ds/azahar-strict/dist/strict]
# aligntest: each misaligned access class once; check_selftest.py wants every faulting class logged with its exact
#   pc and addr, and the ones the ARM11 allows (ldr, str, ldrh, strh, ldrsh) not logged.
# preservetest: registers, VFP registers, flags and loaded bytes are the same across the logging path.
set -u
HERE=$(cd "$(dirname "$0")" && pwd)
REPO=$(cd "$HERE/../.." && pwd)
V=${1:-$HOME/.local/share/ff7-3ds/azahar-strict/dist/strict}
R=$HOME/.local/share/ff7-3ds/runs
cd "$REPO"
tools/dkp make -C tools/azahar-strict/selftest >/dev/null && tools/dkp make -C tools/azahar-strict/selftest/preserve >/dev/null || exit 1
export AZAHAR_VALIDATION=$V
rc=0
python3 tools/azahar_run.py run "$HERE/aligntest.3dsx" "$R/strict-selftest-align" --seconds 15 > "$R/strict-selftest-align.out" 2>&1
python3 "$HERE/check_selftest.py" "$R/strict-selftest-align" || rc=1
sleep 8
python3 tools/azahar_run.py run "$HERE/preserve/preservetest.3dsx" "$R/strict-selftest-preserve" --seconds 12 > "$R/strict-selftest-preserve.out" 2>&1
python3 "$HERE/preserve/check_preserve.py" "$R/strict-selftest-preserve" || rc=1
exit $rc
