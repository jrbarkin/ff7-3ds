#!/bin/bash
# Boot a 3DSX headless in Azahar with a private copy of the emulator profile, capture
# screenshots and logs. Safe to run several at once.
#
#   tools/azahar_boot.sh <file.3dsx> <outdir> [seconds=60] [shot-every=15]
#
# Env overrides:
#   AZAHAR_VALIDATION  folder with squashfs-root/AppRun and xvfb/usr/bin/Xvfb
#   AZAHAR_PROFILE     template profile (data/azahar-emu/sdmc holds the game data)
#   AZAHAR_GDB=1       start with the GDB stub on port $AZAHAR_GDB_PORT (default 24689),
#                      emulation waits for a debugger to attach
# Outputs in <outdir>: shot-NNN.png (whole X screen), ff7.log (the game's plat_log),
# azahar_log.txt (emulator), events.txt.
set -u
V=${AZAHAR_VALIDATION:-}
if [ -z "$V" ]; then
  for c in "$HOME/.local/share/ff7-3ds/azahar-strict/dist/strict" "$HOME/.local/share/ff7-3ds/azahar-validation" /tmp/ff7-3ds-validation.SZM7iijr; do
    if [ -e "$c/squashfs-root/AppRun" ]; then V=$c; break; fi
  done
fi
T=${AZAHAR_PROFILE:-$HOME/.local/share/ff7-3ds/azahar-profile}
X=$(realpath "$1"); OUT=$(realpath -m "$2"); SECS=${3:-60}; EVERY=${4:-15}
mkdir -p "$OUT"
# Per-run profile copies live beside the template (same btrfs volume, so cp --reflink is free), never on tmpfs.
RUNS=${AZAHAR_RUNS:-$(dirname "$T")/run-profiles}
mkdir -p "$RUNS"
P=$(mktemp -d "$RUNS/ff7-azahar.XXXXXX")
XPID=""; APID=""; WPID=""
HERE=$(dirname "$(readlink -f "$0")")
# Children die with this shell however it ends: trap for normal/INT/TERM/HUP exits, PR_SET_PDEATHSIG
# (a python exec wrapper) for kill -9, and a detached janitor that removes the profile copy.
cleanup() {
  trap - EXIT INT TERM HUP
  [ -n "$APID" ] && { kill -- -"$APID" 2>/dev/null; sleep 1; kill -9 -- -"$APID" 2>/dev/null; }
  [ -n "$XPID" ] && { kill -- -"$XPID" 2>/dev/null; kill -9 -- -"$XPID" 2>/dev/null; }
  [ -n "$WPID" ] && kill "$WPID" 2>/dev/null
  rm -rf "$P"
}
trap cleanup EXIT
trap 'exit 130' INT
trap 'exit 143' TERM
trap 'exit 129' HUP
python3 -I "$HERE/azahar_reap.py" --watch $$ --profile "$P" </dev/null >/dev/null 2>&1 &
WPID=$!
mkdir -p "$P/tmp"
cp -a --reflink=auto "$T/." "$P/"
# The template's SD data is a symlink to one shared tree, and the game writes files into it at boot
# (primitive mesh bank .P files): give each run its own reflinked copy so parallel runs can't collide.
D="$P/data/azahar-emu/sdmc/3ds/ff7-3ds/data"
if [ -L "$D" ]; then S=$(readlink -f "$D"); rm "$D"; cp -a --reflink=auto "$S" "$D"; fi
rm -f "$P/data/azahar-emu/sdmc/3ds/ff7-3ds/ff7.log" "$P/data/azahar-emu/log/azahar_log.txt"
mkdir -p "$P/config/azahar-emu"
# Debug.Emulated carries svcOutputDebugString (e.g. the MEMDEBUG heap checker's reports).
printf '[Miscellaneous]\nlog_filter=%s\nlog_filter\\default=false\n' \
  "${AZAHAR_LOG_FILTER:-*:Info Debug.Emulated:Debug}" >> "$P/config/azahar-emu/qt-config.ini"
if [ "${AZAHAR_GDB:-0}" = 1 ]; then
  mkdir -p "$P/config/azahar-emu"
  printf '[Debugging]\nuse_gdbstub=true\nuse_gdbstub\\default=false\ngdbstub_port=%s\ngdbstub_port\\default=false\n' \
    "${AZAHAR_GDB_PORT:-24689}" >> "$P/config/azahar-emu/qt-config.ini"
fi
# Let Xvfb choose a free display atomically (-displayfd), so parallel runs never collide.
DFILE="$OUT/display.txt"; rm -f "$DFILE"
TMPDIR="$P/tmp" setsid python3 -c 'import ctypes,os,sys;ctypes.CDLL("libc.so.6").prctl(1,9,0,0,0);os.execvp(sys.argv[1],sys.argv[1:])' \
  "$V/xvfb/usr/bin/Xvfb" -displayfd 3 -screen 0 1280x1024x24 -nolisten tcp 3>"$DFILE" > "$OUT/xvfb.log" 2>&1 &
XPID=$!
for i in $(seq 1 50); do [ -s "$DFILE" ] && break; sleep 0.2; done
DISP=":$(tr -dc 0-9 < "$DFILE")"
[ "$DISP" = ":" ] && { echo "Xvfb did not start" >> "$OUT/events.txt"; exit 1; }
env HOME="$P" XDG_CONFIG_HOME="$P/config" XDG_DATA_HOME="$P/data" TMPDIR="$P/tmp" DISPLAY="$DISP" QT_QPA_PLATFORM=xcb \
  setsid python3 -c 'import ctypes,os,sys;ctypes.CDLL("libc.so.6").prctl(1,9,0,0,0);os.execvp(sys.argv[1],sys.argv[1:])' "$V/squashfs-root/AppRun" --fullscreen "$X" > "$OUT/azahar.stdout" 2>&1 &
APID=$!
echo "display=$DISP profile=$P pid=$APID" > "$OUT/events.txt"
t=0
while [ "$t" -lt "$SECS" ]; do
  sleep "$EVERY"; t=$((t + EVERY))
  DISPLAY="$DISP" import -window root "$OUT/shot-$(printf %03d $t).png" 2>>"$OUT/import.log"
  kill -0 "$APID" 2>/dev/null || { echo "azahar exited at ${t}s" >> "$OUT/events.txt"; break; }
done
kill -- -"$APID" 2>/dev/null; sleep 1; kill -9 -- -"$APID" 2>/dev/null
kill -- -"$XPID" 2>/dev/null
cp "$P/data/azahar-emu/sdmc/3ds/ff7-3ds/ff7.log" "$OUT/ff7.log" 2>/dev/null || echo "no ff7.log" >> "$OUT/events.txt"
cp "$P/data/azahar-emu/log/azahar_log.txt" "$OUT/azahar_log.txt" 2>/dev/null
# debug outputs the game may write next to its log (texture dumps, saves, perf/session-*.csv)
for d in texdump save perf; do
  [ -d "$P/data/azahar-emu/sdmc/3ds/ff7-3ds/$d" ] && cp -a "$P/data/azahar-emu/sdmc/3ds/ff7-3ds/$d" "$OUT/"
done
echo "$OUT"
