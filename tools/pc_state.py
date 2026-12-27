#!/usr/bin/env python3
"""Read game state from the running Steam Edition FF7 process (read-only, /proc/PID/mem).

    tools/pc_state.py [--pid N | --display :2 | --instance DIR] [--json] [--watch SECONDS]
    tools/pc_state.py --read 0x00dbfd38 --size 64      # raw bytes at a retail address

HOW IT WORKS (see docs/testing-pc.md for the evidence)
  FFVII.exe (the 2026 Steam build, app 3837340) is a 64-bit program that hosts the 32-bit 1.02 game
  `ff7/resources/ff7_1.02/ff7_en` as a flat 32-bit address space inside one host mapping. The
  guest image sits at its linked addresses: guest virtual address VA lives at host address
  ARENA + VA. The Steam build keeps the retail data layout: the 1453 initialised globals that
  tools/pc_symbols.py could match by content all have delta 0 against the decomp's
  `// GLOBAL: FF7 0x...` addresses, so the decomp's retail addresses are valid here unchanged
  (checked live for every global below; see GLOBALS).
  ARENA moves between runs (ASLR, 0x96d0440 on the runs observed), so it is found at start
  by searching the process for a signature of the exe's .text.

Needs ptrace-level access to the process: same user and kernel.yama.ptrace_scope 0 (the machine
here), or the process being a descendant of the reader. Nothing is written to the game.
Python 3 stdlib only.
"""
import argparse
import json
import os
import re
import struct
import sys
import time
from pathlib import Path

STEAM_EXE = Path.home() / ".local/share/Steam/steamapps/common/FINAL FANTASY VII Steam Edition/ff7/resources/ff7_1.02/ff7_en"
TEXT_VA, TEXT_RAW = 0x402000, 0x1200  # .text at VA 0x401000 / raw 0x200: this is 0x1000 into it
SIG_LEN = 64

# name: (retail address, struct format, what). Addresses from the decomp's GLOBAL markers.
GLOBALS = {
    "game_mode": (0x00CBF9DC, "<h", "g_EngineGameMode: the active module (enum GameMode)"),
    "previous_mode": (0x00CC0D84, "<h", "g_EnginePreviousMode"),
    "field_map_id": (0x00CFF468, "<H", "g_FieldCurrentMapId: field map id the field module loaded"),
    "field_entry_map_id": (0x00CC15D0, "<h", "g_FieldEntryMapId"),
    "input_held": (0x009A85D4, "<I", "g_InputHeldMask: PSX-style button mask held this frame"),
    "input_pressed": (0x009A85E0, "<I", "g_InputPressedMask: buttons newly pressed this frame"),
    "movie_playing": (0x009A1010, "<i", "g_Movie_isPlaying: the movie player is running (opening FMV, cutscenes)"),
    "field_map_name": (0x00CC1EF0, "128s", "g_FieldCurrentMapName: 'name\\name' path of the field"),
}
SAVEMAP = 0x00DBFD38  # gSavemap; layout in game/include/ff7/savemap.h
CHAR_SIZE = 0x84

GAME_MODES = {
    0x00: "NONE", 0x01: "FIELD", 0x02: "BATTLE", 0x03: "WORLD_MAP", 0x05: "MENU", 0x06: "HIGHWAY",
    0x07: "CHOCOBO_RACE", 0x08: "SNOWBOARD", 0x09: "FORT_CONDOR", 0x0A: "SUBMARINE",
    0x0B: "JET_COASTER", 0x0C: "DISC_CHECK", 0x0D: "FIELD_SERVICE", 0x0E: "SNOWBOARD_2",
    0x10: "REENTER_FIELD", 0x11: "MENU_AFTER_BATTLE", 0x13: "QUIT", 0x14: "TITLE_MENU",
    0x15: "CONTINUE_GAME", 0x16: "NEW_GAME", 0x17: "BATTLE_SWIRL", 0x18: "UNUSED_18",
    0x19: "ENDING_MOVIE", 0x1A: "GAME_OVER", 0x1B: "CREDITS", 0x1C: "ENDING_CREDITS",
}
MODE_BY_NAME = {v: k for k, v in GAME_MODES.items()}

# FF7 text encoding for the characters that appear in names (A-Z, a-z, 0-9, a little punctuation).
_FF7_TEXT = {}
for _i, _c in enumerate("0123456789"):
    _FF7_TEXT[0x10 + _i] = _c
for _i, _c in enumerate("ABCDEFGHIJKLMNOPQRSTUVWXYZ"):
    _FF7_TEXT[0x21 + _i] = _c
for _i, _c in enumerate("abcdefghijklmnopqrstuvwxyz"):
    _FF7_TEXT[0x41 + _i] = _c
_FF7_TEXT.update({0x00: " ", 0x0D: "-", 0x0E: ".", 0x0F: ",", 0x1E: "!", 0x1F: "?"})


def ff7_text(raw):
    out = []
    for b in raw:
        if b == 0xFF:
            break
        out.append(_FF7_TEXT.get(b, "?"))
    return "".join(out)


def find_pids():
    """Host PIDs of running FFVII.exe processes (the game, not the Proton `steam.exe` shim)."""
    out = []
    for d in Path("/proc").iterdir():
        if not d.name.isdigit():
            continue
        try:
            cmd = (d / "cmdline").read_bytes().replace(b"\0", b" ").decode("utf-8", "replace")
        except OSError:
            continue
        # the Wine process shows the Windows path as argv[0]; the pressure-vessel/proton wrappers do not
        if re.match(r"Z:.+FINAL FANTASY VII Steam Edition.FFVII\.exe\s*$", cmd):
            out.append(int(d.name))
    return sorted(out)


def process_env(pid):
    try:
        raw = (Path("/proc/%d/environ" % pid)).read_bytes()
    except OSError:
        return {}
    return dict(kv.split("=", 1) for kv in raw.decode("utf-8", "replace").split("\0") if "=" in kv)


def pick_pids_by_display(display):
    return [p for p in find_pids() if process_env(p).get("DISPLAY") == display]


def pick_pid(pid=None, display=None, instance=None):
    """Select the game process: explicit pid, else by the DISPLAY it was started with (the isolated
    instance's Xvfb), else by the FF7PC_INSTANCE marker/compat dir, else the only one running."""
    if pid:
        return pid
    cands = find_pids()
    if display:
        cands = [p for p in cands if process_env(p).get("DISPLAY") == display]
    if instance:
        cands = [p for p in cands if str(instance) in process_env(p).get("STEAM_COMPAT_DATA_PATH", "")]
    if len(cands) != 1:
        raise RuntimeError("expected one FFVII.exe process, found %d: %s (use --pid/--display/--instance)"
                           % (len(cands), cands))
    return cands[0]


class PcState:
    def __init__(self, pid, exe=STEAM_EXE):
        self.pid = pid
        self.fd = os.open("/proc/%d/mem" % pid, os.O_RDONLY)
        raw = Path(exe).read_bytes()
        self.sig = raw[TEXT_RAW:TEXT_RAW + SIG_LEN]
        self.arena = self._find_arena()

    def close(self):
        os.close(self.fd)

    def __enter__(self):
        return self

    def __exit__(self, *exc):
        self.close()

    def _host_read(self, addr, n):
        return os.pread(self.fd, n, addr)

    def _find_arena(self):
        """Host address of guest VA 0: where the exe's .text signature sits, minus its VA."""
        hits = []
        for line in open("/proc/%d/maps" % self.pid):
            m = re.match(r"([0-9a-f]+)-([0-9a-f]+) (\S+)", line)
            lo, hi, perms = int(m[1], 16), int(m[2], 16), m[3]
            if perms[:2] != "rw" or hi - lo < 0x4000000 or hi - lo > 0x20000000 or hi > 0x100000000:
                continue
            try:
                buf = self._host_read(lo, hi - lo)
            except OSError:
                continue
            i = buf.find(self.sig)
            while i >= 0:
                hits.append(lo + i - TEXT_VA)
                i = buf.find(self.sig, i + 1)
        if len(hits) != 1:
            raise RuntimeError("guest address space not found (signature hits: %s)" % [hex(h) for h in hits])
        return hits[0]

    def read(self, va, size):
        """Bytes at guest virtual address `va` (a retail address)."""
        return self._host_read(self.arena + va, size)

    def u(self, va, fmt):
        return struct.unpack(fmt, self.read(va, struct.calcsize(fmt)))[0]

    # --- the useful view -------------------------------------------------------------------
    def snapshot(self):
        g = {}
        for name, (va, fmt, _doc) in GLOBALS.items():
            v = self.u(va, fmt)
            g[name] = v.split(b"\0")[0].decode("latin-1") if isinstance(v, bytes) else v
        sm = self.read(SAVEMAP, 0x10F4)
        mode = g["game_mode"]
        field_name = g["field_map_name"].split("\\")[-1] if g["field_map_name"] else ""
        party_ids = list(sm[0x4F8:0x4FB])
        chars = []
        for i in range(9):
            r = sm[0x54 + i * CHAR_SIZE:0x54 + (i + 1) * CHAR_SIZE]
            chars.append({"slot": i, "id": r[0], "name": ff7_text(r[0x10:0x1C]), "level": r[1],
                          "hp": struct.unpack_from("<H", r, 0x2C)[0], "max_hp": struct.unpack_from("<H", r, 0x38)[0],
                          "mp": struct.unpack_from("<h", r, 0x30)[0], "max_mp": struct.unpack_from("<H", r, 0x3A)[0],
                          "exp": struct.unpack_from("<i", r, 0x3C)[0]})
        party = [chars[p] for p in party_ids if p < 9]
        return {
            "pid": self.pid,
            "arena": "0x%x" % self.arena,
            "game_mode": mode,
            "game_mode_name": GAME_MODES.get(mode, "?"),
            "previous_mode": g["previous_mode"],
            "previous_mode_name": GAME_MODES.get(g["previous_mode"], "?"),
            "input_held": g["input_held"],
            "input_pressed": g["input_pressed"],
            "movie_playing": bool(g["movie_playing"]),
            "field_id": g["field_map_id"],
            "field_name": field_name,
            "field_entry_id": g["field_entry_map_id"],
            "savemap_location_id": struct.unpack_from("<h", sm, 0xB96)[0],
            "savemap_location": ff7_text(sm[0xF0C:0xF0C + 0x18]),
            "gil": struct.unpack_from("<i", sm, 0xB7C)[0],
            "play_seconds": struct.unpack_from("<I", sm, 0xB80)[0],
            "story_progress": struct.unpack_from("<H", sm, 0xBA4)[0],
            "party_ids": [p for p in party_ids if p != 0xFF],
            "party": party,
        }

    def wait(self, predicate, timeout=60.0, poll=0.25):
        """Poll snapshots until predicate(snapshot) is true; returns it, or None on timeout."""
        end = time.monotonic() + timeout
        while time.monotonic() < end:
            s = self.snapshot()
            if predicate(s):
                return s
            time.sleep(poll)
        return None


def matches(snap, cond):
    """Scenario condition: {"mode": "FIELD"|0x01, "not_mode": ..., "field": 116 | "md1stin", "movie": true|false, "gil_min": n}."""
    if "mode" in cond:
        want = cond["mode"]
        want = MODE_BY_NAME[want.upper()] if isinstance(want, str) else want
        if snap["game_mode"] != want:
            return False
    if "not_mode" in cond:
        no = cond["not_mode"]
        no = MODE_BY_NAME[no.upper()] if isinstance(no, str) else no
        if snap["game_mode"] == no:
            return False
    if "field" in cond:
        f = cond["field"]
        if isinstance(f, int):
            if snap["field_id"] != f:
                return False
        elif f.lower() not in snap["field_name"].lower():
            return False
    if "movie" in cond and snap["movie_playing"] != bool(cond["movie"]):
        return False
    if "gil_min" in cond and snap["gil"] < cond["gil_min"]:
        return False
    return True


def format_snapshot(s):
    lines = ["pid %d  arena %s" % (s["pid"], s["arena"]),
             "mode      0x%02x %s (previous 0x%02x %s)" % (s["game_mode"], s["game_mode_name"],
                                                          s["previous_mode"], s["previous_mode_name"]),
             "field     id %d  name %r  (savemap location %d %r)" % (
                 s["field_id"], s["field_name"], s["savemap_location_id"], s["savemap_location"]),
             "gil %d   play time %ds   story progress 0x%04x" % (s["gil"], s["play_seconds"], s["story_progress"])]
    for c in s["party"]:
        lines.append("party     %-8s lv%-2d HP %d/%d  MP %d/%d  EXP %d" % (
            c["name"], c["level"], c["hp"], c["max_hp"], c["mp"], c["max_mp"], c["exp"]))
    return "\n".join(lines)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--pid", type=int)
    ap.add_argument("--display", help="select the process started with this DISPLAY (e.g. the isolated one)")
    ap.add_argument("--instance", help="select by a substring of its STEAM_COMPAT_DATA_PATH")
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--watch", type=float, metavar="SECONDS", help="print a line per change for SECONDS")
    ap.add_argument("--read", type=lambda s: int(s, 0), help="hex-dump SIZE bytes at this retail address")
    ap.add_argument("--size", type=int, default=64)
    a = ap.parse_args(argv)
    pid = pick_pid(a.pid, a.display, a.instance)
    with PcState(pid) as st:
        if a.read is not None:
            data = st.read(a.read, a.size)
            for i in range(0, len(data), 16):
                print("0x%08x  %s" % (a.read + i, data[i:i + 16].hex(" ")))
            return 0
        if a.watch:
            end, last = time.monotonic() + a.watch, None
            while time.monotonic() < end:
                s = st.snapshot()
                key = (s["game_mode"], s["field_id"], s["gil"], tuple((c["hp"], c["level"]) for c in s["party"]))
                if key != last:
                    print("%7.1f  %s" % (time.monotonic() - (end - a.watch), json.dumps(s) if a.json else
                                         "mode %s field %d %s gil %d party %s" % (
                                             s["game_mode_name"], s["field_id"], s["field_name"], s["gil"],
                                             [(c["name"], c["level"], c["hp"]) for c in s["party"]])))
                    last = key
                time.sleep(0.1)
            return 0
        s = st.snapshot()
        print(json.dumps(s, indent=1) if a.json else format_snapshot(s))
    return 0


if __name__ == "__main__":
    sys.exit(main())
