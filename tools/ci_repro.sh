#!/bin/sh
# Reproducibility check: two clean builds must produce a byte-identical ff7-3ds.3dsx.
# Runs inside the devkitARM container (CI runs it there; locally: tools/dkp sh tools/ci_repro.sh).
#   JOBS=4 tools/dkp sh tools/ci_repro.sh
# SOURCE_DATE_EPOCH pins __DATE__ and __TIME__ (GCC honours it), which the performance log embeds as its
# build id; everything else in the build is already deterministic.
set -eu
jobs=${JOBS:-4}
export SOURCE_DATE_EPOCH=${SOURCE_DATE_EPOCH:-1700000000}

build() {
    make clean >&2
    make -j"$jobs" >&2
    sha256sum ff7-3ds.3dsx | cut -d' ' -f1
}

first=$(build)
second=$(build)
echo "build 1: $first"
echo "build 2: $second"
if [ "$first" != "$second" ]; then
    echo "ci_repro: the two clean builds differ" >&2
    exit 1
fi
echo "ci_repro: byte-identical rebuild"
