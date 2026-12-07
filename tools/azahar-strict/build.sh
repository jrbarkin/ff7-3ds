#!/bin/bash
# Build Azahar 2127.1 from source with the ALIGNFAULT patches (see README.md), in a podman container, and
# package a validation folder for tools/azahar_run.py.
#
#   tools/azahar-strict/build.sh               strict build: patches applied; validation folder <work>/dist/strict
#   VANILLA=1 tools/azahar-strict/build.sh     the same source without the patches: <work>/dist/vanilla
#   INCREMENTAL=1 ...                          keep the build directory (default: reconfigure; ccache keeps that cheap)
#
# Work folder: $AZAHAR_STRICT_WORK (default ~/.local/share/ff7-3ds/azahar-strict). It gets src/ (cloned here
# on first use: tag 2127.1 with submodules, about 1.3 GB), build-*/, .ccache/ and dist/.
# Official emulator: $AZAHAR_OFFICIAL (default ~/.local/share/ff7-3ds/azahar-validation), the extracted
# AppImage (squashfs-root/ and xvfb/). It is only read: the package is a copy of its squashfs-root with
# usr/bin/azahar replaced, so the new binary runs against the official bundled libraries.
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
WORK=${AZAHAR_STRICT_WORK:-$HOME/.local/share/ff7-3ds/azahar-strict}
OFFICIAL=${AZAHAR_OFFICIAL:-$HOME/.local/share/ff7-3ds/azahar-validation}
TAG=2127.1
COMMIT=b354888d38e94d3d0df487ffa8be5759b1741ff4   # the hash embedded in the official 2127.1 binary
IMG=localhost/azahar-strict-build:trixie
if [ "${VANILLA:-0}" = 1 ]; then VARIANT=vanilla; else VARIANT=strict; fi
OUT=$WORK/build-$VARIANT
mkdir -p "$WORK"
cd "$WORK"

if [ ! -d src/.git ]; then
  git clone --branch "$TAG" --recurse-submodules --jobs 8 https://github.com/azahar-emu/azahar src
fi
if [ "$(git -C src rev-parse HEAD)" != "$COMMIT" ]; then
  echo "ERROR: $WORK/src is not at $COMMIT (tag $TAG)" >&2; exit 1
fi

# patch_state <repo dir> <patch>: prints clean | applied | conflict
patch_state() {
  if git -C "$1" apply --check "$2" 2>/dev/null; then echo clean
  elif git -C "$1" apply --reverse --check "$2" 2>/dev/null; then echo applied
  else echo conflict; fi
}
for pair in "src/externals/dynarmic:0001-dynarmic-alignfault.patch" "src:0002-azahar-alignfault.patch"; do
  dir=$WORK/${pair%%:*}; patch=$HERE/patches/${pair#*:}
  state=$(patch_state "$dir" "$patch")
  if [ "$state" = conflict ]; then echo "ERROR: $patch neither applies nor reverses cleanly in $dir" >&2; exit 1; fi
  if [ "$VARIANT" = strict ] && [ "$state" = clean ]; then git -C "$dir" apply "$patch"; echo "applied $patch"; fi
  if [ "$VARIANT" = vanilla ] && [ "$state" = applied ]; then git -C "$dir" apply --reverse "$patch"; echo "reversed $patch"; fi
done

podman build -t "$IMG" -f "$HERE/Dockerfile" "$HERE"
if [ "${INCREMENTAL:-0}" != 1 ]; then rm -rf "$OUT"; fi
mkdir -p "$OUT" "$WORK/.ccache"
podman run --rm --userns=keep-id -v "$WORK":"$WORK":z -w "$OUT" -e CCACHE_DIR="$WORK/.ccache" \
  -e HOME=/tmp -e JOBS="$(nproc)" "$IMG" bash -ec '
  if [ ! -f build.ninja ]; then
  cmake "'"$WORK"'/src" -G Ninja -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_C_COMPILER=clang-19 -DCMAKE_CXX_COMPILER=clang++-19 -DCMAKE_LINKER=/usr/bin/ld.lld-19 \
    -DCMAKE_EXE_LINKER_FLAGS=-fuse-ld=lld -DCMAKE_SHARED_LINKER_FLAGS=-fuse-ld=lld \
    -DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache \
    -DENABLE_ROOM_STANDALONE=OFF -DENABLE_DISCORD_RPC=OFF -DENABLE_TESTS=OFF -DENABLE_QT_TRANSLATION=OFF
  fi
  ninja -j"$JOBS" azahar
  strip -s bin/Release/azahar -o bin/Release/azahar.stripped
  # The official AppImage binary has RUNPATH $ORIGIN/../lib (set by linuxdeploy); do the same.
  patchelf --set-rpath "\$ORIGIN/../lib" bin/Release/azahar.stripped
'
PKG=$WORK/dist/$VARIANT
rm -rf "$PKG"; mkdir -p "$PKG"
cp -a --reflink=auto "$OFFICIAL/squashfs-root" "$PKG/squashfs-root"
cp -a --reflink=auto "$OFFICIAL/xvfb" "$PKG/xvfb"
cp "$OUT/bin/Release/azahar.stripped" "$PKG/squashfs-root/usr/bin/azahar"
echo "packaged: $PKG  (use: AZAHAR_VALIDATION=$PKG)"
