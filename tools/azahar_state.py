#!/usr/bin/env python3
"""Read decomp globals of a running Azahar through its GDB stub (GDB remote protocol, stdlib only).

Symbols come from build/target/ff7-3ds.elf (parsed here, no toolchain needed). Each read halts the
emulated CPU (Ctrl-C byte), reads memory with `m addr,len` packets and resumes (`c`), so a read costs
a few milliseconds of emulated time and only game state (not pixels) is observed.

Library use:
    st = GameState(port)                  # Azahar started with [Debugging] use_gdbstub on `port`
    st.attach()                           # connect and resume the (initially halted) emulator
    st.read(["module", "field_id"])       # {'module': 'credits', 'field_id': 0}
    st.wait_state({"module": "field"}, timeout=60)
    st.close()

The harness (tools/azahar_run.py) does this for the scenario steps `read_state` and `wait_state`.
CLI against an already running stub:   tools/azahar_state.py --port N [names ...]   (--list).
Readers are curated in READERS below; add one with a (symbol, offset, decoder) entry.
"""
import argparse
import json
import socket
import struct
import sys
import time
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
DEFAULT_ELF = REPO / "build/target/ff7-3ds.elf"

# enum GameMode (game/include/ff7/enums/main.h)
GAME_MODES = {
    0x00: "none", 0x01: "field", 0x02: "battle", 0x03: "world_map", 0x05: "menu", 0x06: "highway",
    0x07: "chocobo_race", 0x08: "snowboard", 0x09: "fort_condor", 0x0A: "submarine",
    0x0B: "jet_coaster", 0x0C: "disc_check", 0x0D: "field_service", 0x0E: "snowboard_2",
    0x10: "reenter_field", 0x11: "menu_after_battle", 0x13: "quit", 0x14: "title_menu",
    0x15: "continue_game", 0x16: "new_game", 0x17: "battle_swirl", 0x18: "unused_18",
    0x19: "ending_movie", 0x1A: "game_over", 0x1B: "credits", 0x1C: "ending_credits",
}


class StateError(RuntimeError):
    pass


# --- ELF symbols ------------------------------------------------------------------------------
def load_symbols(elf):
    """name -> (addr, size) for the ELF32 little-endian symbol table; also sorted function list."""
    data = Path(elf).read_bytes()
    if data[:4] != b"\x7fELF" or data[4] != 1:
        raise StateError("%s is not an ELF32 file" % elf)
    shoff, = struct.unpack_from("<I", data, 0x20)
    shentsize, shnum = struct.unpack_from("<HH", data, 0x2E)
    secs = [struct.unpack_from("<IIIIIIIIII", data, shoff + i * shentsize) for i in range(shnum)]
    syms, funcs = {}, []
    for sh in secs:
        if sh[1] != 2:  # SHT_SYMTAB
            continue
        strtab = secs[sh[6]]
        stroff = strtab[4]
        for off in range(sh[4], sh[4] + sh[5], 16):
            nm, val, size, info, _o, shndx = struct.unpack_from("<IIIBBH", data, off)
            if not nm or shndx == 0:
                continue
            end = data.index(b"\0", stroff + nm)
            name = data[stroff + nm:end].decode("latin1")
            typ = info & 0xF
            if typ in (0, 1, 2):  # NOTYPE, OBJECT, FUNC
                syms.setdefault(name, (val, size))
            if typ == 2 and val:
                funcs.append((val & ~1, size, name))
    funcs.sort()
    return syms, funcs


# --- GDB remote protocol ----------------------------------------------------------------------
class GdbStub:
    def __init__(self, port, host="127.0.0.1", timeout=10):
        self.sock = socket.create_connection((host, port), timeout=timeout)
        self.sock.settimeout(timeout)
        self.buf = b""

    def close(self):
        try:
            self.sock.close()
        except OSError:
            pass

    @staticmethod
    def _frame(payload):
        return b"$" + payload + b"#" + b"%02x" % (sum(payload) & 0xFF)

    def _fill(self, timeout):
        self.sock.settimeout(timeout)
        try:
            chunk = self.sock.recv(65536)
        except socket.timeout:
            return False
        if not chunk:
            raise StateError("GDB stub closed the connection")
        self.buf += chunk
        return True

    def recv_packet(self, timeout=10):
        """Next $...# packet payload (acks '+' and stray bytes skipped); acknowledges it."""
        end = time.monotonic() + timeout
        while True:
            s = self.buf.find(b"$")
            if s >= 0:
                e = self.buf.find(b"#", s)
                if e >= 0 and len(self.buf) >= e + 3:
                    payload = self.buf[s + 1:e]
                    self.buf = self.buf[e + 3:]
                    self.sock.sendall(b"+")
                    return payload
            elif b"$" not in self.buf:
                self.buf = b""
            left = end - time.monotonic()
            if left <= 0 or not self._fill(left):
                raise StateError("GDB stub: no packet within %.0fs" % timeout)

    def send(self, payload):
        if isinstance(payload, str):
            payload = payload.encode()
        self.sock.sendall(self._frame(payload))

    def command(self, payload, timeout=10):
        self.send(payload)
        return self.recv_packet(timeout)

    def interrupt(self, timeout=10):
        """Ctrl-C; returns the stop reply."""
        self.sock.sendall(b"\x03")
        while True:
            p = self.recv_packet(timeout)
            if p[:1] in (b"S", b"T", b"W", b"X"):
                return p

    def cont(self):
        self.send("c")

    def read_mem(self, addr, length):
        out = b""
        while length > 0:
            n = min(length, 0x400)
            r = self.command("m%x,%x" % (addr, n))
            if r[:1] == b"E" or len(r) != 2 * n:
                raise StateError("cannot read %d bytes at 0x%08x (%s)" % (n, addr, r[:8].decode()))
            out += bytes.fromhex(r.decode())
            addr += n
            length -= n
        return out


# --- readers ----------------------------------------------------------------------------------
# Each reader: (symbol, offset, nbytes, decoder, deref).  deref=True: the symbol holds a pointer and
# offset applies to its target.  Decoders get the raw bytes.
def _u(n):
    return lambda b: int.from_bytes(b, "little")


def _s(n):
    return lambda b: int.from_bytes(b, "little", signed=True)


def _cstr(b):
    return b.split(b"\0", 1)[0].decode("latin1")


def _hex(b):
    return "0x%08x" % int.from_bytes(b, "little")


def _list(b):
    return list(b)


def _glyphs(b):
    """FF7 name glyphs (ASCII - 0x20, 0xFF ends the name) to text."""
    out = ""
    for v in b:
        if v == 0xFF:
            break
        out += chr(v + 0x20) if v <= 0x5E else "?"
    return out


R = {}  # name -> (doc, symbol, offset, nbytes, decoder, deref)


def reader(name, doc, sym, off, n, dec, deref=False):
    R[name] = (doc, sym, off, n, dec, deref)


reader("module_id", "g_EngineGameMode (enum GameMode value)", "g_EngineGameMode", 0, 2, _s(2))
reader("prev_module_id", "g_EnginePreviousMode", "g_EnginePreviousMode", 0, 2, _s(2))
reader("field_id", "g_FieldCurrentMapId", "g_FieldCurrentMapId", 0, 2, _u(2))
reader("field_name", "g_FieldCurrentMapName (string)", "g_FieldCurrentMapName", 0, 32, _cstr)
reader("location_id", "gSavemap.locationId (+0xb96)", "gSavemap", 0xB96, 2, _s(2))
reader("party", "gSavemap.party[3] (+0x4f8; 0xFF = empty)", "gSavemap", 0x4F8, 3, _list)
reader("gil", "gSavemap.gil (+0xb7c)", "gSavemap", 0xB7C, 4, _s(4))
reader("play_seconds", "gSavemap.seconds (+0xb80)", "gSavemap", 0xB80, 4, _u(4))
reader("play_clock", "gSavemap.playClock h/m/s/frames (+0xbb4)", "gSavemap", 0xBB4, 4, _list)
reader("story_progress", "gSavemap.storyProgress (+0xba4)", "gSavemap", 0xBA4, 2, _u(2))
reader("menu_module_id", "g_MenuModuleId", "g_MenuModuleId", 0, 4, _s(4))
reader("menu_module_active", "g_MenuModuleActive", "g_MenuModuleActive", 0, 4, _s(4))
reader("menu_top_level_active", "g_MenuTopLevelActive", "g_MenuTopLevelActive", 0, 4, _s(4))
reader("menu_overlay_active", "g_MenuOverlayActive", "g_MenuOverlayActive", 0, 4, _s(4))
for _i in range(9):  # gSavemap.chars[i].name: +0x54 + i*0x84 + 0x10
    reader("char_name_%d" % _i, "gSavemap.chars[%d].name (+0x%x, 12 glyph bytes)" % (_i, 0x64 + _i * 0x84),
           "gSavemap", 0x64 + _i * 0x84, 12, _glyphs)
reader("chocobo_name", "gSavemap.chocoboName (+0xda4, 6 glyph bytes)", "gSavemap", 0xDA4, 6, _glyphs)
reader("name_entry_active", "g_MenuNameEntryActive", "g_MenuNameEntryActive", 0, 4, _s(4))
reader("menu_cursor", "g_MenuMainCursorIndex", "g_MenuMainCursorIndex", 0, 1, _u(1))
reader("menu_new_game_chosen", "g_MenuTitleNewGameChosen", "g_MenuTitleNewGameChosen", 0, 4, _s(4))
reader("menu_exit_requested", "g_MenuExitRequested", "g_MenuExitRequested", 0, 4, _s(4))
reader("input_held", "g_InputHeldMask", "g_InputHeldMask", 0, 4, _hex)
reader("input_pressed", "g_InputPressedMask", "g_InputPressedMask", 0, 4, _hex)
reader("frame_field", "g_FieldFrameCounter", "g_FieldFrameCounter", 0, 4, _s(4))
reader("frame_menu", "g_MenuTopLevelFrameCount", "g_MenuTopLevelFrameCount", 0, 4, _s(4))
reader("frame_battle", "g_BattleFrameCount", "g_BattleFrameCount", 0, 4, _s(4))
# activeModule is at +0x9F0 of *g_pGfxEngineContext; its frame callback is +0x10 into it.
reader("module_frame_fn", "activeModule.frame (GfxEngineContext+0x9F0+0x10), address",
       "g_pGfxEngineContext", 0x9F0 + 0x10, 4, _hex, deref=True)

# Composite names: expanded to several readers, then post-processed.
GROUPS = {
    "module": ["module_id", "module_frame_fn"],
    "module_frame": ["module_frame_fn"],
    "menu": ["menu_module_id", "menu_module_active", "menu_top_level_active", "menu_overlay_active",
             "menu_cursor", "menu_new_game_chosen", "menu_exit_requested"],
    "names": ["char_name_%d" % i for i in range(9)] + ["chocobo_name", "name_entry_active"],
    "input": ["input_held", "input_pressed"],
    "frames": ["frame_field", "frame_menu", "frame_battle"],
    "save": ["party", "gil", "play_seconds", "play_clock", "location_id", "story_progress"],
    "field": ["field_id", "field_name", "location_id"],
    "all": None,
}


class GameState:
    def __init__(self, port, elf=DEFAULT_ELF, host="127.0.0.1"):
        self.port, self.host = port, host
        self.syms, self.funcs = load_symbols(elf)
        self.stub = None
        self.running = False

    # --- connection ---
    def attach(self, tries=40):
        last = None
        for _ in range(tries):
            try:
                self.stub = GdbStub(self.port, self.host)
                self.stub.command("?")          # Azahar halts at start until a client attaches
                self.stub.cont()
                self.running = True
                return self
            except (OSError, StateError) as e:
                last = e
                if self.stub:
                    self.stub.close()
                    self.stub = None
                time.sleep(0.5)
        raise StateError("cannot attach to the GDB stub on port %d: %s" % (self.port, last))

    def close(self):
        if self.stub:
            try:
                if not self.running:
                    self.stub.cont()
                self.stub.send("D")
            except (OSError, StateError):
                pass
            self.stub.close()
            self.stub = None

    # --- reading ---
    def symbolize(self, addr):
        addr &= ~1
        for start, size, name in self.funcs:
            if start <= addr < start + max(size, 1):
                return name if addr == start else "%s+0x%x" % (name, addr - start)
        return None

    def _sym(self, name):
        if name not in self.syms:
            raise StateError("symbol %s not in the ELF (stale build?)" % name)
        return self.syms[name][0]

    def expand(self, names):
        out = []
        for n in names:
            if n == "all":
                out += [k for k in R if k not in out]
            elif n in GROUPS:
                out += [k for k in GROUPS[n] if k not in out]
            elif n in R:
                if n not in out:
                    out.append(n)
            else:
                raise StateError("unknown state reader %r (known: %s)" % (
                    n, ", ".join(sorted(list(R) + list(GROUPS)))))
        return out

    def read(self, names):
        """Halt, read every named value, resume. Returns an ordered dict of decoded values; the
        composite `module` also gives module (name), module_fn (symbol) next to module_id."""
        if isinstance(names, str):
            names = [names]
        want = self.expand(names)
        if not self.stub:
            raise StateError("not attached")
        self.stub.interrupt()
        self.running = False
        raw = {}
        try:
            for k in want:
                _doc, sym, off, n, dec, deref = R[k]
                base = self._sym(sym)
                if deref:
                    ptr = int.from_bytes(self.stub.read_mem(base, 4), "little")
                    if not ptr:
                        raw[k] = None
                        continue
                    base = ptr
                raw[k] = dec(self.stub.read_mem(base + off, n))
        finally:
            self.stub.cont()
            self.running = True
        return self._post(raw, names)

    def _post(self, raw, names):
        out = dict(raw)
        if raw.get("module_id") is not None:
            out["module"] = GAME_MODES.get(raw["module_id"], "unknown_%d" % raw["module_id"])
        if raw.get("module_frame_fn"):
            out["module_frame"] = self.symbolize(int(raw["module_frame_fn"], 16))
        if "play_clock" in raw:
            h, m, s, _f = raw["play_clock"]
            out["play_clock"] = "%02d:%02d:%02d" % (h, m, s)
        # the composite `module` (and the bare module_id/module names) also yields the derived values
        want = set(self.expand(names))
        if "module_id" in want:
            want.add("module")
        if "module_frame_fn" in want:
            want.add("module_frame")
        return {k: v for k, v in out.items() if k in want}

    # --- waiting ---
    @staticmethod
    def matches(value, want):
        """want: a value, a list of alternatives, or a string compared case-insensitively; hex
        strings and ints compare numerically."""
        if isinstance(want, list):
            return any(GameState.matches(value, w) for w in want)
        if isinstance(want, str) and isinstance(value, str):
            return want.lower() == value.lower()
        try:
            return int(str(value), 0) == int(str(want), 0)
        except (TypeError, ValueError):
            return value == want

    def wait_state(self, conds, timeout=60, interval=0.4):
        """Poll until every {reader: wanted} holds. Returns the matching snapshot; raises
        TimeoutError (message has the last snapshot)."""
        end = time.monotonic() + timeout
        names = list(conds)
        last = None
        while True:
            last = self.read(names)
            if all(self.matches(last.get(k), v) for k, v in conds.items()):
                return last
            if time.monotonic() >= end:
                raise TimeoutError("state not reached %s; last %s" % (json.dumps(conds), json.dumps(last)))
            time.sleep(interval)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("names", nargs="*", help="readers or groups (default: module field save)")
    ap.add_argument("--port", type=int)
    ap.add_argument("--elf", default=str(DEFAULT_ELF))
    ap.add_argument("--list", action="store_true", help="list readers and exit")
    a = ap.parse_args(argv)
    if a.list:
        for k, v in R.items():
            print("%-22s %s" % (k, v[0]))
        for k, v in GROUPS.items():
            print("%-22s group: %s" % (k, "everything" if v is None else " ".join(v)))
        return 0
    if not a.port:
        ap.error("--port is required")
    st = GameState(a.port, a.elf).attach()
    try:
        print(json.dumps(st.read(a.names or ["module", "field", "save"]), indent=2))
    finally:
        st.close()
    return 0


if __name__ == "__main__":
    sys.exit(main())
