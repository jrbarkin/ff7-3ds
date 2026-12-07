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
Readers are curated in R below; add one with a (symbol, offset, decoder) entry.

Writers (`write_state`): the same halt/resume cycle with GDB 'M addr,len:hex' packets.
    st.write({"gil": 99999, "limit_gauge_0": 255})     curated writers (W below; names, see --list)
    st.write({"raw": {"symbol": "gSavemap", "offset": 0xB7C, "hex": "9f860100"}})
A curated writer may poke several copies of one value (the savemap record and the battle copies); raw
is one poke ("deref": true treats the symbol as a pointer; "hex" is the little-endian bytes).

Save files: build_save_file / fix_savemap_checksum / GameState.capture_savemap make a PC-format save
(save/saveNN.ff7: magic 0x06277371, a byte, a slot-present mask word, 15 savemaps of 0x10F4 bytes) from
a running game's gSavemap; tools/azahar_run.py installs such files before boot (--save-file).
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

    def write_mem(self, addr, data):
        while data:
            chunk, data = data[:0x200], data[0x200:]
            r = self.command("M%x,%x:%s" % (addr, len(chunk), chunk.hex()))
            if r != b"OK":
                raise StateError("cannot write %d bytes at 0x%08x (%s)" % (len(chunk), addr, r[:8].decode()))
            addr += len(chunk)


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


def _hex2(b):
    return "0x%04x" % int.from_bytes(b, "little")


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

# Per party slot N (0..2): the savemap record of party[N] (via=("party", N): offset is added to
# +0x54 + 0x84 * party[N]), and the battle copies. In battle three copies of HP and the limit gauge
# exist: gSavemap.chars[].hp / limitBar (kept across battles), g_BattleState.partyStats[N] (BattlePartyActor,
# 0x34 each at +0x2a8; limitGauge is the 0..255 value and loadLimitGauge the goal the HUD gauge rises to),
# g_MenuPartyStats[N] (0x440 each; hp +0x10, limitGauge +0x1a with the gauge in its high byte, limitLevel
# +0x20; the battle HUD draws this) and the combatant (gBattleAiGlobals.combatants[N] at +0x3c, 0x68 each,
# curHp +0x2c, the HP damage is taken from).
PARTY_STAT = 0x2A8   # BattleState.partyStats
PARTY_STAT_SZ = 0x34
MENU_STAT_SZ = 0x440
COMBATANT = 0x3C
COMBATANT_SZ = 0x68
for _n in range(3):
    reader("hp_%d" % _n, "party slot %d: savemap record hp (+0x2c)" % _n, "gSavemap", 0x2C, 2, _u(2), ("party", _n))
    reader("max_hp_%d" % _n, "party slot %d: savemap record maxHp (+0x38)" % _n, "gSavemap", 0x38, 2, _u(2), ("party", _n))
    reader("limit_level_%d" % _n, "party slot %d: savemap record limitLevel (+0x0e)" % _n, "gSavemap", 0x0E, 1, _u(1), ("party", _n))
    reader("limit_bar_%d" % _n, "party slot %d: savemap record limitBar (+0x0f)" % _n, "gSavemap", 0x0F, 1, _u(1), ("party", _n))
    reader("battle_hp_%d" % _n, "battle: combatant %d curHp" % _n, "gBattleAiGlobals", COMBATANT + COMBATANT_SZ * _n + 0x2C, 4, _s(4))
    reader("battle_menu_hp_%d" % _n, "battle: g_MenuPartyStats[%d].hp" % _n, "g_MenuPartyStats", MENU_STAT_SZ * _n + 0x10, 2, _s(2))
    reader("battle_limit_gauge_%d" % _n, "battle: g_MenuPartyStats[%d].limitGauge high byte (the HUD gauge, 0..255)" % _n,
           "g_MenuPartyStats", MENU_STAT_SZ * _n + 0x1A, 2, lambda b: int.from_bytes(b, "little") >> 8)
    reader("battle_limit_goal_%d" % _n, "battle: partyStats[%d].loadLimitGauge (the goal the HUD gauge rises to)" % _n,
           "DAT_009a8b10", PARTY_STAT + PARTY_STAT_SZ * _n + 0x0A, 2, _s(2))
    reader("battle_limit_gauge_state_%d" % _n, "battle: partyStats[%d].limitGauge" % _n,
           "DAT_009a8b10", PARTY_STAT + PARTY_STAT_SZ * _n + 0x08, 2, _s(2))
    reader("battle_limit_level_%d" % _n, "battle: g_MenuPartyStats[%d].limitLevel" % _n, "g_MenuPartyStats",
           MENU_STAT_SZ * _n + 0x20, 1, _u(1))
    reader("battle_limit_flags_%d" % _n, "battle: actor %d limitFlags (bit 0 = limit ready)" % _n, "DAT_009a8b10",
           0x44 * _n + 0x08, 2, _hex2)

# Composite names: expanded to several readers, then post-processed.
GROUPS = {
    "module": ["module_id", "module_frame_fn"],
    "module_frame": ["module_frame_fn"],
    "menu": ["menu_module_id", "menu_module_active", "menu_top_level_active", "menu_overlay_active",
             "menu_cursor", "menu_new_game_chosen", "menu_exit_requested"],
    "names": ["char_name_%d" % i for i in range(9)] + ["chocobo_name", "name_entry_active"],
    "input": ["input_held", "input_pressed"],
    "frames": ["frame_field", "frame_menu", "frame_battle"],
    "battle": ["battle_hp_0", "battle_hp_1", "battle_hp_2", "battle_limit_gauge_0", "battle_limit_gauge_1",
               "battle_limit_gauge_2", "battle_limit_level_0", "battle_limit_level_1", "battle_limit_level_2"],
    "party_hp": ["hp_0", "hp_1", "hp_2", "max_hp_0", "max_hp_1", "max_hp_2"],
    "save": ["party", "gil", "play_seconds", "play_clock", "location_id", "story_progress"],
    "field": ["field_id", "field_name", "location_id"],
    "all": None,
}
GROUPS["limit"] = ["limit_level_0", "limit_bar_0", "limit_level_1", "limit_bar_1", "limit_level_2", "limit_bar_2"] + \
    ["battle_limit_gauge_%d" % i for i in range(3)] + ["battle_limit_goal_%d" % i for i in range(3)] + \
    ["battle_limit_level_%d" % i for i in range(3)] + ["battle_limit_flags_%d" % i for i in range(3)]


# --- writers ----------------------------------------------------------------------------------
# W: name -> (doc, [pokes]); a poke is (symbol, offset, nbytes, transform(value) -> int, via) with via as in
# the readers (None, True = symbol is a pointer, ("party", N) = savemap record of party[N]).
W = {}


def writer(name, doc, *pokes):
    W[name] = (doc, list(pokes))


def _id(v):
    return v


writer("gil", "gSavemap.gil (+0xb7c), int32", ("gSavemap", 0xB7C, 4, _id, None))
for _n in range(3):
    # the battle copies come first: Battle_WritePartyStateBackToSavemap copies them back at battle end
    writer("hp_%d" % _n, "current HP of party slot %d: savemap record (+0x2c), battle party stat (+0x0e), "
           "g_MenuPartyStats (+0x10), the actor runtime hp (g_BattleState.actors[N] +0x3c) and the combatant's "
           "curHp (+0x2c)" % _n,
           ("gSavemap", 0x2C, 2, _id, ("party", _n)),
           ("DAT_009a8b10", PARTY_STAT + PARTY_STAT_SZ * _n + 0x0E, 2, _id, None),
           ("g_MenuPartyStats", MENU_STAT_SZ * _n + 0x10, 2, _id, None),
           ("DAT_009a8b10", 0x44 * _n + 0x3C, 2, _id, None),
           ("gBattleAiGlobals", COMBATANT + COMBATANT_SZ * _n + 0x2C, 4, _id, None))
    writer("limit_gauge_%d" % _n, "limit gauge (0..255, 255 = full) of party slot %d in battle, instantly: the HUD "
           "gauge (g_MenuPartyStats +0x1a, value << 8), partyStats.limitGauge and its goal loadLimitGauge. 255 "
           "fills the bar but does not set limit-ready; use limit_fill_%d for that. Also the savemap limitBar "
           "(+0x0f), which the port's bottom-screen companion UI shows in battle" % (_n, _n),
           ("gSavemap", 0x0F, 1, _id, ("party", _n)),
           ("g_MenuPartyStats", MENU_STAT_SZ * _n + 0x1A, 2, lambda v: (v & 0xFF) << 8, None),
           ("DAT_009a8b10", PARTY_STAT + PARTY_STAT_SZ * _n + 0x08, 2, lambda v: v & 0xFF, None),
           ("DAT_009a8b10", PARTY_STAT + PARTY_STAT_SZ * _n + 0x0A, 2, lambda v: v & 0xFF, None))
    writer("limit_fill_%d" % _n, "limit goal of party slot %d: the battle loop then raises the HUD gauge by 4 a "
           "frame and, at 255, sets limit-ready and shows the banner (the natural path)" % _n,
           ("DAT_009a8b10", PARTY_STAT + PARTY_STAT_SZ * _n + 0x0A, 2, lambda v: v & 0xFF, None))
    writer("limit_level_%d" % _n, "limit level of party slot %d (the savemap record's limitLevel +0x0e, "
           "partyStats.limitLevelIndex +0x05 and g_MenuPartyStats.limitLevel +0x20); 0xFF in the battle copy "
           "means no limit. The level's limit-attack parameters are not rewritten" % _n,
           ("gSavemap", 0x0E, 1, _id, ("party", _n)),
           ("DAT_009a8b10", PARTY_STAT + PARTY_STAT_SZ * _n + 0x05, 1, _id, None),
           ("g_MenuPartyStats", MENU_STAT_SZ * _n + 0x20, 1, _id, None))
    writer("limit_bar_%d" % _n, "savemap limitBar of party slot %d (+0x0f), the value the next battle starts with" % _n,
           ("gSavemap", 0x0F, 1, _id, ("party", _n)))
    writer("max_hp_%d" % _n, "savemap maxHp of party slot %d (+0x38)" % _n, ("gSavemap", 0x38, 2, _id, ("party", _n)))


# --- save files -------------------------------------------------------------------------------
SAVE_MAGIC = 0x06277371
SAVE_SLOTS = 15
SAVEMAP_SIZE = 0x10F4


def crc16(data):
    """Menu_SaveChecksumCrc16 (CRC-16/CCITT, init 0xFFFF, result inverted)."""
    crc = 0xFFFF
    for b in data:
        crc ^= b << 8
        for _ in range(8):
            crc = ((crc << 1) ^ 0x1021) & 0xFFFF if crc & 0x8000 else (crc << 1) & 0xFFFF
    return ~crc & 0xFFFF


def fix_savemap_checksum(savemap):
    sm = bytearray(savemap)
    sm[0:4] = crc16(sm[4:4 + 4336]).to_bytes(4, "little")
    return bytes(sm)


def fill_preview_header(savemap):
    """The load screen's slot preview (level, party, name, HP/MP, gil, time, location) from the record
    data, as Savemap_BuildPreviewHeader does (window colours are left as they are)."""
    sm = bytearray(savemap)
    party = sm[0x4F8:0x4FB]
    sm[0x5:0x8] = party
    for cid in party:
        if cid < 9:
            rec = 0x54 + 0x84 * cid
            sm[0x4] = sm[rec + 1]
            name = bytes(sm[rec + 0x10:rec + 0x20][:16])
            name = name.split(b"\xff")[0] + b"\xff" if b"\xff" in name else name
            sm[0x8:0x18] = name.ljust(16, b"\0")
            sm[0x18:0x20] = bytes(sm[rec + 0x2C:rec + 0x2E] + sm[rec + 0x38:rec + 0x3A] +
                                  sm[rec + 0x30:rec + 0x32] + sm[rec + 0x3A:rec + 0x3C])
            break
    sm[0x20:0x24] = sm[0xB7C:0xB80]
    sm[0x24:0x28] = sm[0xB80:0xB84]
    loc = bytes(sm[0xF0C:0xF0C + 0x18])
    loc = loc.split(b"\xff")[0] + b"\xff" if b"\xff" in loc else loc
    sm[0x28:0x28 + 0x18] = loc.ljust(0x18, b"\0")
    return bytes(sm)


def build_save_file(savemaps, cursor=0):
    """A save/saveNN.ff7 image. savemaps: {slot 0..14: 0x10F4 bytes, checksum already valid}; the other
    slots are zero (absent in the load screen's list)."""
    mask = 0
    body = bytearray(SAVE_SLOTS * SAVEMAP_SIZE)
    for slot, sm in savemaps.items():
        if len(sm) != SAVEMAP_SIZE or not 0 <= slot < SAVE_SLOTS:
            raise StateError("bad savemap for slot %r (%d bytes)" % (slot, len(sm)))
        body[slot * SAVEMAP_SIZE:(slot + 1) * SAVEMAP_SIZE] = sm
        mask |= 1 << slot
    return struct.pack("<IBI", SAVE_MAGIC, cursor, mask) + bytes(body)


def read_save_file(data):
    """Inverse of build_save_file: {slot: savemap bytes} of the slots whose mask bit is set."""
    magic, _cursor, mask = struct.unpack_from("<IBI", data)
    if magic != SAVE_MAGIC:
        raise StateError("not a PC FF7 save (magic 0x%08x)" % magic)
    return {i: data[9 + i * SAVEMAP_SIZE:9 + (i + 1) * SAVEMAP_SIZE] for i in range(SAVE_SLOTS) if mask >> i & 1}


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

    def _addr(self, sym, off, via):
        """Address of sym+off; via: True = sym holds a pointer; ("party", N) = off is inside the savemap
        record of party[N]. None when the pointer is NULL or the party slot is empty. Call while halted."""
        base = self._sym(sym)
        if via is True:
            base = int.from_bytes(self.stub.read_mem(base, 4), "little")
            if not base:
                return None
        elif via:
            cid = self.stub.read_mem(self._sym("gSavemap") + 0x4F8 + via[1], 1)[0]
            if cid >= 9:
                return None
            off += 0x54 + 0x84 * cid
        return base + off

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
                addr = self._addr(sym, off, deref)
                raw[k] = None if addr is None else dec(self.stub.read_mem(addr, n))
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

    # --- writing ---
    def write(self, values):
        """Halt, poke every value, resume. values: {writer: number, ...} and/or "raw": {...} (or a list
        of them). Returns {name: [(address, hex), ...]} of what was written; a writer whose party slot is
        empty raises (nothing is written for that name)."""
        if not self.stub:
            raise StateError("not attached")
        plan = []   # (name, sym, off, nbytes, data, via)
        for name, val in values.items():
            if name == "raw":
                for r in (val if isinstance(val, list) else [val]):
                    data = bytes.fromhex(r["hex"])
                    plan.append(("raw:%s+0x%x" % (r["symbol"], int(r.get("offset", 0))), r["symbol"],
                                 int(r.get("offset", 0)), data, bool(r.get("deref"))))
            elif name in W:
                for sym, off, n, xf, via in W[name][1]:
                    v = int(str(xf(int(str(val), 0) if isinstance(val, str) else int(val))), 0)
                    plan.append((name, sym, off, (v & ((1 << (8 * n)) - 1)).to_bytes(n, "little"), via))
            else:
                raise StateError("unknown state writer %r (known: %s)" % (name, ", ".join(sorted(W))))
        self.stub.interrupt()
        self.running = False
        done = {}
        try:
            for name, sym, off, data, via in plan:
                addr = self._addr(sym, off, via)
                if addr is None:
                    raise StateError("%s: target not available (NULL pointer or empty party slot)" % name)
                self.stub.write_mem(addr, data)
                if self.stub.read_mem(addr, len(data)) != data:
                    raise StateError("%s: read-back differs at 0x%08x" % (name, addr))
                done.setdefault(name, []).append(("0x%08x" % addr, data.hex()))
        finally:
            self.stub.cont()
            self.running = True
        return done

    def capture_savemap(self):
        """gSavemap (0x10F4 bytes) of the running game, with the preview header (the save screen's
        Savemap_BuildPreviewHeader) and checksum filled in, ready for build_save_file."""
        self.stub.interrupt()
        self.running = False
        try:
            raw = self.stub.read_mem(self._sym("gSavemap"), SAVEMAP_SIZE)
        finally:
            self.stub.cont()
            self.running = True
        return fix_savemap_checksum(fill_preview_header(raw))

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


def selftest():
    """No emulator needed: the save-file builder round-trips and the checksum matches the game's rule;
    the writers and readers name existing structure offsets consistently."""
    sm = bytearray(SAVEMAP_SIZE)
    sm[0x4F8:0x4FB] = bytes([0, 0xFF, 0xFF])
    sm[0x54 + 0x10:0x54 + 0x14] = bytes([0x23, 0x4C, 0x4F, 0xFF])
    sm[0x54 + 1] = 7
    out = fix_savemap_checksum(fill_preview_header(bytes(sm)))
    img = build_save_file({0: out, 3: out})
    assert len(img) == 9 + SAVE_SLOTS * SAVEMAP_SIZE and img[:4] == b"\x71\x73\x27\x06"
    back = read_save_file(img)
    assert sorted(back) == [0, 3] and back[0] == out
    assert int.from_bytes(out[:4], "little") == crc16(out[4:4 + 4336]) and out[4] == 7
    assert crc16(b"123456789") == (~0x29B1 & 0xFFFF)  # CRC-16/CCITT-FALSE check value 0x29B1, inverted
    for name, (_doc, pokes) in W.items():
        assert pokes and all(p[2] in (1, 2, 4) for p in pokes), name
    return 0


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("names", nargs="*", help="readers or groups (default: module field save)")
    ap.add_argument("--port", type=int)
    ap.add_argument("--elf", default=str(DEFAULT_ELF))
    ap.add_argument("--list", action="store_true", help="list readers and writers and exit")
    ap.add_argument("--selftest", action="store_true", help="check the save-file builder and tables, exit")
    a = ap.parse_args(argv)
    if a.selftest:
        return selftest()
    if a.list:
        for k, v in R.items():
            print("%-22s %s" % (k, v[0]))
        for k, v in W.items():
            print("%-22s write: %s" % (k, v[0]))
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
