#!/usr/bin/env python3
"""Deterministic checks for the native 3DS input (docs/input.md).

    python3 tools/input_check.py nm NM_TXT [--allow-transitional] [--obj-dir DIR]
    python3 tools/input_check.py grep [--allow-transitional]
    python3 tools/input_check.py trace FF7_LOG [--baseline BASE_FF7_LOG]
    python3 tools/input_check.py remap FF7_LOG
    python3 tools/input_check.py --selftest

nm     NM_TXT is `arm-none-eabi-nm -C build/target/ff7-3ds.elf` output. Fails on any linked PC keyboard,
       mouse or joystick symbol (DI_*, Joystick_*, plat_key_state, Input_IsKeyDown, g_InputMouse*, ...).
       --allow-transitional permits only the TRANSITIONAL(textentry) set, and only while the object files
       (--obj-dir, default build/target/obj, read as ELF) show menu_name_entry_screen.cpp.o as its sole user.
grep   Comment-stripped scan of the C/C++ sources under game/ and port/ (minus port/exclude/*.txt) for PC
       input identifiers (DI_, DIK_, VK_*, WM_KEYDOWN, Joystick, GetAsyncKeyState, ...). MOUSE_DIR_* may
       appear only as the second argument of a MenuCursor_Read* call or in its enum.
trace  An INPUT_TRACE ff7.log of tools/scenarios/input_sweep.json. Splits the `input: game held` lines
       into presses (held leaves 0 until it returns to 0), names each press by the 3DS controls that were
       down (the line's `hid` word, or the base build's `input: down` lines) and checks every control's
       first press against the expected held word: pressed equals held on its first line and it ends
       with held 0. The touch Menu button must inject Triangle (00000010) after "Field Start", followed by
       "START OF MENU SYSTEM". --baseline compares each control's first press with the same scenario's
       log from the earlier PC-style input build: identical held/pressed sequences (chords: held only, since
       two keys never land in the same frame twice).
remap  The ff7.log of tools/scenarios/input_remap.json: a fresh boot logs "controls.cfg missing"; the
       saved controls.cfg is valid (mode 1, CANCEL on Y, SWITCH on B, the rest default); after it Y gives
       CANCEL (00010040) and B gives SWITCH (00800080).
--selftest  controls.cfg vectors, table sanity (also against port/3ds/input_3ds.c), the comment
       stripper, the grep rules and the trace/remap parsers on synthetic logs.

Exit status 0 when everything holds. Standard library only.
"""
import argparse
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# ---- the contract (port/3ds/input_native.h, port/3ds/input_3ds.c) ----------------------------------------
CONTROLS = ["NONE", "A", "B", "X", "Y", "L", "R", "ZL", "ZR", "START", "SELECT",
            "DPAD_UP", "DPAD_DOWN", "DPAD_LEFT", "DPAD_RIGHT",
            "CSTICK_UP", "CSTICK_DOWN", "CSTICK_LEFT", "CSTICK_RIGHT"]
CTL = {name: i for i, name in enumerate(CONTROLS)}
ACTIONS = ["OK", "CANCEL", "MENU", "SWITCH", "PAGEUP", "PAGEDOWN", "CAMERA", "TARGET", "ASSIST", "START",
           "UP", "DOWN", "LEFT", "RIGHT"]
ACT = {name: i for i, name in enumerate(ACTIONS)}
ACTION_MASK = [0x01000020, 0x00010040, 0x00000010, 0x00800080, 0x00000004, 0x00000008, 0x00000001, 0x00000002,
               0x00000100, 0x00000800, 0x00021000, 0x00044000, 0x00088000, 0x00102000]
BUTTON_ACTIONS = 10  # OK..START are remappable; UP..RIGHT are fixed
PSX_BIT_ACTION = {0x1: "CAMERA", 0x2: "TARGET", 0x4: "PAGEUP", 0x8: "PAGEDOWN", 0x10: "MENU", 0x20: "OK",
                  0x40: "CANCEL", 0x80: "SWITCH", 0x100: "ASSIST", 0x800: "START", 0x1000: "UP",
                  0x2000: "RIGHT", 0x4000: "DOWN", 0x8000: "LEFT"}
CFG_SIZE = 24

# libctru HID bits -> the names tools/azahar_run.py presses (D-pad arms are UP/DOWN/LEFT/RIGHT).
HID_BITS = [(0, "A"), (1, "B"), (2, "SELECT"), (3, "START"), (4, "RIGHT"), (5, "LEFT"), (6, "UP"), (7, "DOWN"),
            (8, "R"), (9, "L"), (10, "X"), (11, "Y"), (14, "ZL"), (15, "ZR"), (20, "TOUCH"),
            (24, "CSTICK_RIGHT"), (25, "CSTICK_LEFT"), (26, "CSTICK_UP"), (27, "CSTICK_DOWN"),
            (28, "CPAD_RIGHT"), (29, "CPAD_LEFT"), (30, "CPAD_UP"), (31, "CPAD_DOWN")]
# Order of the names in a chord's label ("L+R").
LABEL_ORDER = ["A", "B", "X", "Y", "L", "R", "ZL", "ZR", "START", "SELECT", "UP", "DOWN", "LEFT", "RIGHT",
               "CPAD_UP", "CPAD_DOWN", "CPAD_LEFT", "CPAD_RIGHT", "CSTICK_UP", "CSTICK_DOWN", "CSTICK_LEFT",
               "CSTICK_RIGHT", "TOUCH"]


def default_map(new3ds=True):
    m = [CTL["A"], CTL["B"], CTL["X"], CTL["Y"], CTL["L"], CTL["R"],
         CTL["ZL"] if new3ds else 0, CTL["ZR"] if new3ds else 0, CTL["SELECT"], CTL["START"],
         CTL["DPAD_UP"], CTL["DPAD_DOWN"], CTL["DPAD_LEFT"], CTL["DPAD_RIGHT"]]
    return m


def bindable(c):
    return CTL["A"] <= c <= CTL["SELECT"] or CTL["CSTICK_UP"] <= c <= CTL["CSTICK_RIGHT"]


def map_valid(m):
    if len(m) != len(ACTIONS):
        return False
    seen = set()
    for a in range(BUTTON_ACTIONS):
        if m[a] == 0:
            continue
        if not bindable(m[a]) or m[a] in seen:
            return False
        seen.add(m[a])
    return list(m[BUTTON_ACTIONS:]) == default_map()[BUTTON_ACTIONS:]


def cfg_encode(mode, m):
    b = bytearray(b"F73I" + bytes([1, mode, len(ACTIONS), 0]) + bytes(m))
    s = sum(b) & 0xFFFF
    return bytes(b + struct.pack("<H", s))


def cfg_decode(b):
    """(mode, map) for a valid controls.cfg, else (None, reason)."""
    if len(b) != CFG_SIZE:
        return None, "size %d" % len(b)
    if b[:4] != b"F73I":
        return None, "magic"
    if b[4] != 1:
        return None, "version %d" % b[4]
    if b[5] > 1:
        return None, "mode %d" % b[5]
    if b[6] != len(ACTIONS) or b[7] != 0:
        return None, "count/pad"
    if struct.unpack("<H", b[22:24])[0] != sum(b[:22]) & 0xFFFF:
        return None, "checksum"
    m = list(b[8:22])
    if not map_valid(m):
        return None, "map"
    return b[5], m


def held_for(m, controls):
    """The held word the C code computes for a set of pressed button controls (no Circle Pad)."""
    held = 0
    for a in range(BUTTON_ACTIONS):
        if m[a] and CONTROLS[m[a]] in controls:
            held |= ACTION_MASK[a]
    for a, arm in zip(range(10, 14), ("DPAD_UP", "DPAD_DOWN", "DPAD_LEFT", "DPAD_RIGHT")):
        if arm in controls:
            held |= ACTION_MASK[a]
    return held


def expected_presses(new3ds=True):
    """Physical control label -> held word, for the default map (input_sweep.json)."""
    m = default_map(new3ds)
    exp = {}
    for name in ("A", "B", "X", "Y", "L", "R", "ZL", "ZR", "SELECT", "START"):
        h = held_for(m, {name})
        if h:
            exp[name] = h
    exp["L+R"] = held_for(m, {"L", "R"})
    for d in ("UP", "DOWN", "LEFT", "RIGHT"):
        exp[d] = held_for(m, {"DPAD_" + d})
        exp["CPAD_" + d] = exp[d]
    exp["TOUCH"] = ACTION_MASK[ACT["MENU"]]  # the bottom screen's Menu button
    return exp


# ---- ELF objects (nm -u without binutils) -----------------------------------------------------------------
def elf_symbols(path):
    """(undefined, defined-global) symbol names of an ELF32 object."""
    with open(path, "rb") as f:
        data = f.read()
    if data[:4] != b"\x7fELF" or data[4] != 1:
        raise ValueError("%s: not ELF32" % path)
    e = "<" if data[5] == 1 else ">"
    shoff = struct.unpack_from(e + "I", data, 0x20)[0]
    shentsize, shnum = struct.unpack_from(e + "HH", data, 0x2E)
    secs = [struct.unpack_from(e + "10I", data, shoff + i * shentsize) for i in range(shnum)]
    undef, defined = set(), set()
    for sh in secs:
        if sh[1] != 2:  # SHT_SYMTAB
            continue
        stroff = secs[sh[6]][4]
        entsize = sh[9] or 16
        for k in range(sh[5] // entsize):
            st_name, _, _, st_info, _, st_shndx = struct.unpack_from(e + "IIIBBH", data, sh[4] + k * entsize)
            if not st_name:
                continue
            s0 = stroff + st_name
            name = data[s0:data.index(b"\0", s0)].decode("latin-1")
            if st_shndx == 0:
                undef.add(name)
            elif st_info >> 4 in (1, 2):  # GLOBAL, WEAK
                defined.add(name)
    return undef, defined


# ---- nm ------------------------------------------------------------------------------------------------------
NM_FORBIDDEN = [r"DI_\w+", r"Joystick_\w+", r"plat_input_dik_\w+", r"plat_input_joy_state", r"plat_key_state",
                r"Input_IsKeyDown", r"Input_IsMouseButtonDown", r"Input_GetMouseDirMask", r"Input_GetMouseRepeatMask",
                r"Input_PollMouseBuffered", r"Input_CaptureAnySource", r"g_InputKeyboard\w*", r"g_InputMouse\w*",
                r"g_Joystick\w*", r"g_InputJoystick\w*", r"g_pDirectInput", r"Menu_DebugHotkeyPoll",
                r"Input_ApplyAltKeyboardBindings_\w+", r"Battle_HandleDebugKeyMessage"]
NM_FORBIDDEN_RE = re.compile(r"(?:%s)\Z" % "|".join(NM_FORBIDDEN))
# TRANSITIONAL(textentry): inert, used only by the name entry screen until the system keyboard lands.
# Menu_DebugHotkeyPoll is defined in that file itself (the text-entry area deletes it).
TRANSITIONAL_SYMBOLS = ["DI_KeyboardGetState", "DI_KeyboardGetNextEvent", "DI_KeyboardFlushBuffer",
                        "Input_LoadKeyboardDefaults", "DAT_009a85e8", "Menu_DebugHotkeyPoll"]
TRANSITIONAL_USER = "menu_name_entry_screen.cpp.o"


def parse_nm(text):
    out = []
    for line in text.splitlines():
        parts = line.split(None, 2)
        if len(parts) == 3:
            out.append((parts[1], parts[2].split("(")[0].strip()))
        elif len(parts) == 2:
            out.append((parts[0], parts[1].split("(")[0].strip()))
    return out


def object_users(obj_dir, names):
    """name -> (referencing objects, defining objects), basenames."""
    users = {n: (set(), set()) for n in names}
    for dirpath, _, files in os.walk(obj_dir):
        for fn in files:
            if not fn.endswith(".o"):
                continue
            undef, defined = elf_symbols(os.path.join(dirpath, fn))
            for n in names:
                if n in undef:
                    users[n][0].add(fn)
                if n in defined:
                    users[n][1].add(fn)
    return users


def cmd_nm(args):
    with open(args.nm_txt) as f:
        syms = parse_nm(f.read())
    names = sorted({n for t, n in syms if t not in "Uuw"})
    bad = [n for n in names if NM_FORBIDDEN_RE.match(n)]
    present_trans = [n for n in TRANSITIONAL_SYMBOLS if n in names]
    ok = True
    users = {}
    if present_trans:
        if not os.path.isdir(args.obj_dir):
            print("FAIL: object directory %s not found (needed to check the transitional users)" % args.obj_dir)
            return 1
        users = object_users(args.obj_dir, present_trans)
    for n in present_trans:
        refs, defs = users[n]
        sole = refs <= {TRANSITIONAL_USER} and (refs or TRANSITIONAL_USER in defs)
        print("transitional %-26s defined in %s, referenced by %s: %s" % (
            n, ", ".join(sorted(defs)) or "?", ", ".join(sorted(refs)) or "(none outside it)",
            "only the name entry screen" if sole else "OTHER USERS"))
        if not sole:
            ok = False
    for n in bad:
        if args.allow_transitional and n in present_trans:
            continue
        print("FORBIDDEN linked symbol: %s" % n)
        ok = False
    if present_trans and not args.allow_transitional:
        print("FAIL: transitional symbols linked (pass --allow-transitional while text entry is pending)")
        ok = False
    print("RESULT: %s (%d symbols, %d forbidden, %d transitional)" % ("PASS" if ok else "FAIL", len(names),
                                                                       len(bad), len(present_trans)))
    return 0 if ok else 1


# ---- grep ----------------------------------------------------------------------------------------------------
GREP_TOKENS = [r"\bDI_\w*", r"\bDIK_\w*", r"\bDIMOFS_\w*", r"\bINPUT_SOURCE_\w*", r"(?:\b|(?<=_))Joystick\w*",
               r"\bJOYINFO\w*", r"\bJOYCAPS\w*", r"\bjoyGet\w*", r"(?:\b|(?<=_))DirectInput\w*", r"\bGetAsyncKeyState\b",
               r"\bGetKeyState\b", r"\bplat_key_state\b", r"\bplat_input_dik_\w*", r"\bplat_input_joy_\w*",
               r"\bVK_\w+", r"\bWM_(?:KEYDOWN|KEYUP|CHAR|SYSKEY\w*|MOUSE\w*|[LRM]BUTTON\w*)\b",
               r"\bg_InputMouse\w*", r"\bg_InputKeyboard\w*", r"\bg_InputJoystick\w*", r"\bInputMouseState\w*",
               r"\bMOUSE_BUTTON_\d_PRESSED\b"]
GREP_RE = re.compile("|".join(GREP_TOKENS))
MOUSE_DIR_RE = re.compile(r"\bMOUSE_DIR_\w+")
MOUSE_DIR_ARG_RE = re.compile(r"\bMenuCursor_Read\w*\s*\(\s*[^,()]*(?:\([^()]*\)[^,()]*)*,\s*(MOUSE_DIR_\w+)\s*[,)]")
MOUSE_DIR_ENUM_FILE = "game/include/lib/enums/file.h"
GREP_TRANSITIONAL = {
    "DI_KeyboardGetState": {"game/src/lib/src/input/input.cpp", "game/include/lib/api/input.h",
                            "game/src/ff7/src/menu/english/menu_name_entry_screen.cpp"},
    "DIK_LSHIFT": {MOUSE_DIR_ENUM_FILE, "game/src/ff7/src/menu/english/menu_name_entry_screen.cpp"},
}
GREP_TRANSITIONAL["DI_KeyboardGetNextEvent"] = GREP_TRANSITIONAL["DI_KeyboardGetState"]
GREP_TRANSITIONAL["DI_KeyboardFlushBuffer"] = GREP_TRANSITIONAL["DI_KeyboardGetState"]
for _k in ("DIK_RSHIFT", "DIK_SPACE", "DIK_BACK", "DIK_SEMICOLON", "DIK_EQUALS"):
    GREP_TRANSITIONAL[_k] = GREP_TRANSITIONAL["DIK_LSHIFT"]


def strip_comments(src):
    """Blank out // and /* */ comments (keeping newlines, strings and character literals)."""
    out, i, n = [], 0, len(src)
    while i < n:
        c = src[i]
        if c == "/" and src.startswith("//", i):
            j = src.find("\n", i)
            j = n if j < 0 else j
            out.append(" " * (j - i))
            i = j
        elif c == "/" and src.startswith("/*", i):
            j = src.find("*/", i + 2)
            j = n if j < 0 else j + 2
            out.append("".join("\n" if ch == "\n" else " " for ch in src[i:j]))
            i = j
        elif c in "\"'":
            j = i + 1
            while j < n and src[j] != c and src[j] != "\n":
                j += 2 if src[j] == "\\" else 1
            j = min(j + 1, n)
            out.append(src[i:j])
            i = j
        else:
            out.append(c)
            i += 1
    return "".join(out)


def grep_text(rel, text, allow_transitional):
    """(violations, allowed transitional hits) as (rel, line, token) for one source text."""
    code = strip_comments(text)
    bad, trans = [], []

    def line_of(pos):
        return code.count("\n", 0, pos) + 1

    for m in GREP_RE.finditer(code):
        tok = m.group(0)
        hit = (rel, line_of(m.start()), tok)
        if allow_transitional and rel in GREP_TRANSITIONAL.get(tok, ()):
            trans.append(hit)
        else:
            bad.append(hit)
    allowed = {m.start(1) for m in MOUSE_DIR_ARG_RE.finditer(code)}
    enum_span = None
    if rel == MOUSE_DIR_ENUM_FILE:
        em = re.search(r"enum\s+MouseDir\s*\{[^}]*\}", code)
        enum_span = em.span() if em else None
    for m in MOUSE_DIR_RE.finditer(code):
        if m.start() in allowed or (enum_span and enum_span[0] <= m.start() < enum_span[1]):
            continue
        bad.append((rel, line_of(m.start()), m.group(0) + " (not a MenuCursor_Read* second argument)"))
    return bad, trans


def excluded_files():
    out = set()
    d = os.path.join(ROOT, "port", "exclude")
    for fn in sorted(os.listdir(d)) if os.path.isdir(d) else []:
        if fn.endswith(".txt"):
            with open(os.path.join(d, fn)) as f:
                for line in f:
                    line = line.split("#", 1)[0].strip()
                    if line:
                        out.add(line)
    return out


def cmd_grep(args):
    skip = excluded_files()
    bad, trans, nfiles = [], [], 0
    for top in ("game", "port"):
        for dirpath, dirs, files in os.walk(os.path.join(ROOT, top)):
            dirs.sort()
            for fn in sorted(files):
                if not fn.endswith((".c", ".cpp", ".h")):
                    continue
                path = os.path.join(dirpath, fn)
                rel = os.path.relpath(path, ROOT).replace(os.sep, "/")
                if rel in skip:
                    continue
                nfiles += 1
                with open(path, encoding="utf-8", errors="replace") as f:
                    b, t = grep_text(rel, f.read(), args.allow_transitional)
                bad += b
                trans += t
    for rel, line, tok in trans:
        print("transitional (allowed): %s:%d: %s" % (rel, line, tok))
    for rel, line, tok in bad:
        print("PC input reference: %s:%d: %s" % (rel, line, tok))
    print("RESULT: %s (%d files, %d references, %d transitional)" % ("PASS" if not bad else "FAIL", nfiles,
                                                                       len(bad), len(trans)))
    return 0 if not bad else 1


# ---- trace ---------------------------------------------------------------------------------------------------
GAME_RE = re.compile(r"input: game held ([0-9a-fA-F]{8}) pressed ([0-9a-fA-F]{8})(?: hid ([0-9a-fA-F]{8}))?")
DOWN_RE = re.compile(r"input: down ([0-9a-fA-F]+) held ([0-9a-fA-F]+)")


def hid_label(bits):
    down = {name for bit, name in HID_BITS if bits & (1 << bit)}
    names = [name for name in LABEL_ORDER if name in down]
    if "TOUCH" in names and len(names) > 1:
        names.remove("TOUCH")
    return "+".join(names)


def parse_presses(text):
    """(presses, marks). A press: dict(label, lines=[(held, pressed)], line=log line number of its start).
    marks: list of (log line number, text) for the module markers."""
    presses, marks = [], []
    cur, pending = None, 0
    for no, line in enumerate(text.splitlines(), 1):
        d = DOWN_RE.search(line)
        if d:
            pending |= int(d.group(1), 16) | int(d.group(2), 16)
            continue
        g = GAME_RE.search(line)
        if not g:
            if "Field Start" in line or "START OF MENU SYSTEM" in line or "controls.cfg" in line:
                marks.append((no, line))
            continue
        held, pressed = int(g.group(1), 16), int(g.group(2), 16)
        hid = int(g.group(3), 16) if g.group(3) else None
        if cur is None:
            if held == 0:
                continue
            cur = {"lines": [], "hid": 0, "line": no}
        cur["lines"].append((held, pressed))
        if hid is not None:
            cur["hid"] |= hid
        if held == 0:
            bits = cur["hid"] | pending
            cur["label"] = hid_label(bits) or "TOUCH"  # no physical control: an injected (touch) action
            presses.append(cur)
            cur, pending = None, 0
    if cur is not None:
        cur["label"] = hid_label(cur["hid"] | pending) or "TOUCH"
        cur["open"] = True
        presses.append(cur)
    return presses, marks


def first_press(presses, label, after=0):
    for p in presses:
        if p["label"] == label and p["line"] > after:
            return p
    return None


def judge(p, want):
    """'' when the press gives `want`, else the reason."""
    if p is None:
        return "no press seen"
    if p.get("open"):
        return "never released"
    lines = p["lines"]
    if lines[-1][0] != 0:
        return "release line not 0"
    chord = "+" in p["label"]
    if chord:
        top = max(h for h, _ in lines)
        if top != want or any(h & ~want for h, _ in lines):
            return "held %08x, want %08x" % (top, want)
        if lines[0][1] != lines[0][0]:
            return "first pressed %08x != held %08x" % (lines[0][1], lines[0][0])
        return ""
    if lines[0][0] != want:
        return "held %08x, want %08x" % (lines[0][0], want)
    if lines[0][1] != lines[0][0]:
        return "pressed %08x != held %08x" % (lines[0][1], lines[0][0])
    return ""


def chord_norm(lines):
    """Held words of a chord press without the partial-chord frames around the full chord."""
    top = max(h for h, _ in lines)
    return [h for h, _ in lines if h in (top, 0)]


def check_trace(text, base_text=None, new3ds=True, out=print):
    presses, marks = parse_presses(text)
    exp = expected_presses(new3ds)
    ok = True
    out("%-10s %-8s %-10s %-10s %s" % ("control", "expect", "held", "pressed", "verdict"))
    for label, want in exp.items():
        if label == "TOUCH":
            continue
        p = first_press(presses, label)
        why = judge(p, want)
        out("%-10s %08x %-10s %-10s %s" % (label, want, "%08x" % p["lines"][0][0] if p else "-",
                                         "%08x" % p["lines"][0][1] if p else "-", "ok" if not why else "FAIL: " + why))
        ok &= not why
    field = next((no for no, t in marks if "Field Start" in t), None)
    tp = first_press(presses, "TOUCH", after=field or 0) if field else None
    why = "no Field Start" if field is None else judge(tp, exp["TOUCH"])
    if not why:
        menu = next((no for no, t in marks if "START OF MENU SYSTEM" in t and no > tp["line"]), None)
        if menu is None:
            why = "no START OF MENU SYSTEM after the touch"
    out("%-10s %08x %-10s %-10s %s" % ("TOUCH Menu", exp["TOUCH"], "%08x" % tp["lines"][0][0] if tp else "-",
                                       "%08x" % tp["lines"][0][1] if tp else "-", "ok" if not why else "FAIL: " + why))
    ok &= not why
    if not new3ds:  # Old 3DS: CAMERA and TARGET have no button (ZL/ZR give nothing) but the L2/R2 touch buttons
        for label in ("ZL", "ZR"):
            p = first_press(presses, label)
            why = "" if p is None else "gave %08x, want nothing (unbound)" % p["lines"][0][0]
            out("%-10s %-8s %-10s %-10s %s" % (label, "none", "%08x" % p["lines"][0][0] if p else "-", "-",
                                               "ok" if not why else "FAIL: " + why))
            ok &= not why
        later = [p for p in presses if p["label"] == "TOUCH" and tp and p["line"] > tp["line"]]
        for label, act in (("TOUCH L2", "CAMERA"), ("TOUCH R2", "TARGET")):
            want = ACTION_MASK[ACT[act]]
            p = next((q for q in later if q["lines"][0][0] == want), None)
            why = judge(p, want)
            out("%-10s %08x %-10s %-10s %s" % (label, want, "%08x" % p["lines"][0][0] if p else "-",
                                               "%08x" % p["lines"][0][1] if p else "-", "ok" if not why else "FAIL: " + why))
            ok &= not why
    if base_text is not None:
        base, base_marks = parse_presses(base_text)
        bfield = next((no for no, t in base_marks if "Field Start" in t), 0)
        out("baseline comparison (first press of each control):")
        for label in exp:
            if label == "TOUCH":
                a, b = tp, first_press(base, "TOUCH", after=bfield)
            else:
                a, b = first_press(presses, label), first_press(base, label)
            if a is None or b is None:
                out("  %-10s FAIL: missing in %s" % (label, "this log" if a is None else "the baseline"))
                ok = False
                continue
            if "+" in label:
                same = chord_norm(a["lines"]) == chord_norm(b["lines"])
                seq = " ".join("%08x" % h for h in chord_norm(a["lines"]))
                bseq = " ".join("%08x" % h for h in chord_norm(b["lines"]))
            else:
                same = a["lines"] == b["lines"]
                seq = " ".join("%08x/%08x" % hp for hp in a["lines"])
                bseq = " ".join("%08x/%08x" % hp for hp in b["lines"])
            out("  %-10s %s  %s" % (label, "identical" if same else "DIFFERENT", seq if same else seq + "  base " + bseq))
            ok &= same
        # Informational: the whole run's held/pressed stream (it also depends on when the game polls).
        mine = [hp for p in presses for hp in p["lines"]]
        theirs = [hp for p in base for hp in p["lines"]]
        out("whole log: %d and %d held/pressed lines, %s (informational)" % (
            len(mine), len(theirs), "identical" if mine == theirs else "different"))
    out("RESULT: %s" % ("PASS" if ok else "FAIL"))
    return ok


def log_new3ds(text):
    return "(Old 3DS)" not in text


def cmd_trace(args):
    with open(args.log, errors="replace") as f:
        text = f.read()
    base = None
    if args.baseline:
        with open(args.baseline, errors="replace") as f:
            base = f.read()
    return 0 if check_trace(text, base, log_new3ds(text)) else 1


# ---- remap ---------------------------------------------------------------------------------------------------
SAVED_RE = re.compile(r"input: saved controls\.cfg ([0-9a-f]{48})")


def check_remap(text, out=print):
    ok = True
    new3ds = log_new3ds(text)
    if "input: controls.cfg missing" in text:
        out("fresh boot: controls.cfg missing: ok")
    else:
        out("FAIL: the boot did not log 'input: controls.cfg missing'")
        ok = False
    lines = text.splitlines()
    saves = [(no, line) for no, line in enumerate(lines, 1) if SAVED_RE.search(line)]
    no = len(lines) + 1
    if not saves:
        out("FAIL: no 'input: saved controls.cfg' line")
        ok = False
    else:
        no, line = saves[-1]
        raw = bytes.fromhex(SAVED_RE.search(line).group(1))
        mode, m = cfg_decode(raw)
        want = default_map(new3ds)
        want[ACT["CANCEL"]], want[ACT["SWITCH"]] = CTL["Y"], CTL["B"]
        if mode is None:
            out("FAIL: saved controls.cfg invalid (%s): %s" % (m, raw.hex()))
            ok = False
        elif mode != 1 or m != want:
            out("FAIL: saved mode %d map %s, want mode 1 map %s" % (mode, m, want))
            ok = False
        else:
            out("saved controls.cfg: mode 1, CANCEL=Y, SWITCH=B, checksum ok: ok")
    presses, _ = parse_presses(text)
    # The [OK] press that opens the capture must not become the binding (the menu can run two logical frames
    # on one scan): every A press before the save stays OK.
    stray = [p for p in presses if p["label"] == "A" and p["line"] < no
             and any(h not in (0, ACTION_MASK[ACT["OK"]]) for h, _ in p["lines"])]
    if stray:
        out("FAIL: an A press changed meaning before the save (log line %d: %s): the capture took the [OK] press"
            % (stray[0]["line"], " ".join("%08x" % h for h, _ in stray[0]["lines"])))
        ok = False
    else:
        out("A kept OK until the save (the press that opened the capture was not bound): ok")
    for label, act in (("Y", "CANCEL"), ("B", "SWITCH")):
        p = first_press(presses, label, after=no)
        why = judge(p, ACTION_MASK[ACT[act]])
        out("after the save %s -> %s %08x: %s" % (label, act, ACTION_MASK[ACT[act]], "ok" if not why else "FAIL: " + why))
        ok &= not why
    out("RESULT: %s" % ("PASS" if ok else "FAIL"))
    return ok


def cmd_remap(args):
    with open(args.log, errors="replace") as f:
        return 0 if check_remap(f.read()) else 1


# ---- self-test -----------------------------------------------------------------------------------------------
def c_tables():
    """k_action_mask and k_ctl_key from port/3ds/input_3ds.c."""
    with open(os.path.join(ROOT, "port", "3ds", "input_3ds.c")) as f:
        src = strip_comments(f.read())
    body = re.search(r"k_action_mask\[PLAT_ACT_COUNT\]\s*=\s*\{(.*?)\};", src, re.S).group(1)
    masks = [int(x, 16) for x in re.findall(r"0x([0-9a-fA-F]+)u?", body)]
    body = re.search(r"k_ctl_key\[PLAT_CTL_COUNT\]\s*=\s*\{(.*?)\};", src, re.S).group(1)
    keys = [k.strip() for k in body.split(",") if k.strip()]
    return masks, keys


def selftest():
    fails = []

    def check(name, cond):
        print(("ok   " if cond else "FAIL ") + name)
        if not cond:
            fails.append(name)

    quiet = lambda *a: None  # noqa: E731
    # tables
    check("action masks are disjoint", all(not (ACTION_MASK[i] & ACTION_MASK[j])
                                           for i in range(14) for j in range(i)))
    check("each PSX bit maps to the action whose mask holds it",
          all(ACTION_MASK[ACT[a]] & bit for bit, a in PSX_BIT_ACTION.items()))
    check("every action has a PSX bit", sorted(PSX_BIT_ACTION.values()) == sorted(ACTIONS))
    masks, keys = c_tables()
    check("input_3ds.c k_action_mask matches", masks == ACTION_MASK)
    want_keys = ["0", "KEY_A", "KEY_B", "KEY_X", "KEY_Y", "KEY_L", "KEY_R", "KEY_ZL", "KEY_ZR", "KEY_START",
                 "KEY_SELECT", "KEY_DUP", "KEY_DDOWN", "KEY_DLEFT", "KEY_DRIGHT", "KEY_CSTICK_UP",
                 "KEY_CSTICK_DOWN", "KEY_CSTICK_LEFT", "KEY_CSTICK_RIGHT"]
    check("input_3ds.c k_ctl_key follows PlatControl order", keys == want_keys)
    exp = expected_presses(True)
    check("sweep table: A B X Y", (exp["A"], exp["B"], exp["X"], exp["Y"]) == (0x01000020, 0x00010040, 0x10, 0x00800080))
    check("sweep table: L R ZL ZR SELECT START L+R",
          (exp["L"], exp["R"], exp["ZL"], exp["ZR"], exp["SELECT"], exp["START"], exp["L+R"]) ==
          (4, 8, 1, 2, 0x100, 0x800, 0xc))
    check("sweep table: directions", (exp["UP"], exp["DOWN"], exp["LEFT"], exp["RIGHT"], exp["CPAD_LEFT"]) ==
          (0x21000, 0x44000, 0x88000, 0x102000, 0x88000))
    check("Old 3DS: ZL and ZR unbound", "ZL" not in expected_presses(False) and default_map(False)[6:8] == [0, 0])
    # controls.cfg
    m = default_map()
    b = cfg_encode(0, m)
    check("cfg: 24 bytes, round trip", len(b) == 24 and cfg_decode(b) == (0, m))
    check("cfg: default vector", b.hex() == "463733490100" "0e00" "0102030405060708" "0a090b0c0d0e" + "%04x" %
          struct.unpack(">H", struct.pack("<H", sum(b[:22])))[0])
    r = list(m)
    r[ACT["CANCEL"]], r[ACT["SWITCH"]] = CTL["Y"], CTL["B"]
    rb = cfg_encode(1, r)
    check("cfg: remap vector", rb.hex() == "4637334901010e000104030205060708" "0a090b0c0d0e" + rb[22:].hex()
          and cfg_decode(rb) == (1, r))
    bad = {"size": b[:23], "magic": b"X" + b[1:], "version": b[:4] + b"\x02" + b[5:],
           "mode": b[:5] + b"\x02" + b[6:], "count": b[:6] + b"\x0d" + b[7:], "pad": b[:7] + b"\x01" + b[8:],
           "checksum": b[:22] + bytes([b[22] ^ 1, b[23]])}
    for why, data in bad.items():
        check("cfg: rejects bad %s" % why, cfg_decode(data)[0] is None)
    dup = list(m)
    dup[ACT["OK"]] = CTL["B"]
    check("cfg: rejects a control bound twice", cfg_decode(cfg_encode(0, dup))[0] is None)
    dpad = list(m)
    dpad[ACT["OK"]] = CTL["DPAD_UP"]
    check("cfg: rejects a D-pad arm on a button action", cfg_decode(cfg_encode(0, dpad))[0] is None)
    moved = list(m)
    moved[ACT["UP"]] = CTL["DPAD_DOWN"]
    check("cfg: rejects moved directions", cfg_decode(cfg_encode(0, moved))[0] is None)
    cs = list(m)
    cs[ACT["CAMERA"]], cs[ACT["TARGET"]] = 0, CTL["CSTICK_UP"]
    check("cfg: accepts unbound and C-stick bindings", cfg_decode(cfg_encode(1, cs)) == (1, cs))
    # comment stripping and grep rules
    src = 'a = VK_F1; // VK_F2\n/* WM_KEYDOWN\n */ s = "// not a comment VK_TAB"; c = \'/\';\n'
    st = strip_comments(src)
    check("strip: comments gone, lines kept", "VK_F2" not in st and "WM_KEYDOWN" not in st and st.count("\n") == 3)
    check("strip: strings kept", "VK_TAB" in st)
    bad_, _ = grep_text("x.c", src, False)
    check("grep: flags code, not comments", sorted(t for _, _, t in bad_) == ["VK_F1", "VK_TAB"])
    bad_, _ = grep_text("x.c", "g_JoystickOutput x; int g_MenuKeyConfigJoystickSlot; MIDI_X; Joystick_Poll();", False)
    check("grep: identifier-start rules", sorted(t for _, _, t in bad_) == ["JoystickOutput", "Joystick_Poll"])
    ok_src = "if (MenuCursor_ReadRepeat(INPUT_UP, MOUSE_DIR_UP)) x(); y = MenuCursor_ReadPressedOrRepeat(f(a), MOUSE_DIR_LEFT, 1);"
    check("grep: MOUSE_DIR_ as MenuCursor_Read* second argument is allowed", grep_text("x.c", ok_src, False)[0] == [])
    check("grep: MOUSE_DIR_ elsewhere is flagged", len(grep_text("x.c", "m = MOUSE_DIR_UP;", False)[0]) == 1)
    nes = "game/src/ff7/src/menu/english/menu_name_entry_screen.cpp"
    bad_, tr = grep_text(nes, "DI_KeyboardFlushBuffer(); k = DIK_LSHIFT;", True)
    check("grep: transitional allowed only with the flag, only in its files", bad_ == [] and len(tr) == 2 and
          len(grep_text(nes, "DI_KeyboardFlushBuffer();", False)[0]) == 1 and
          len(grep_text("x.c", "DI_KeyboardFlushBuffer();", True)[0]) == 1)
    # trace parser: the native build's lines
    def g(h, p, hid):
        return "input: game held %08x pressed %08x hid %08x" % (h, p, hid)
    lines = [g(0x40 | 0x10000, 0x10040, 2), g(0, 0, 0),
             g(0x4, 0x4, 0x200), g(0xc, 0x8, 0x300), g(0, 0, 0),
             g(0x21000, 0x21000, 1 << 30), g(0, 0, 0), "Field Start", g(0x10, 0x10, 1 << 20), g(0, 0, 1 << 20),
             "START OF MENU SYSTEM"]
    pr, _ = parse_presses("\n".join(lines))
    check("trace: labels", [p["label"] for p in pr] == ["B", "L+R", "CPAD_UP", "TOUCH"])
    check("trace: judge single, chord", judge(pr[0], 0x10040) == "" and judge(pr[1], 0xc) == "" and
          judge(pr[0], 0x40) != "")
    # the PC-style base build: labels from the `input: down` lines
    base = ["input: down 00000002 held 00000002", "input: game held 00010040 pressed 00010040 kbd9C 00 circleBind 5/5",
            "input: game held 00000000 pressed 00000000 kbd9C 00 circleBind 5/5",
            "input: down 00000300 held 00000300", "input: game held 0000000c pressed 0000000c kbd9C 00 circleBind 5/5",
            "input: game held 00000000 pressed 00000000 kbd9C 00 circleBind 5/5"]
    bp, _ = parse_presses("\n".join(base))
    check("trace: base labels", [p["label"] for p in bp] == ["B", "L+R"])
    check("trace: chord normal form ignores the partial frame", chord_norm(pr[1]["lines"]) == chord_norm(bp[1]["lines"]))
    def sweep(new3ds, touches):
        lines = []
        for name, want in expected_presses(new3ds).items():
            if name == "TOUCH":
                continue
            hid = 0
            for part in name.split("+"):
                hid |= 1 << dict((n, b) for b, n in HID_BITS)[part]
            lines += [g(want, want, hid), g(0, 0, 0)]
        lines += ["Field Start", g(0x10, 0x10, 1 << 20), g(0, 0, 0), "START OF MENU SYSTEM"]
        for held in touches:
            lines += [g(held, held, 1 << 20), g(0, 0, 0)]
        return lines

    full = sweep(True, [])
    check("trace: a complete synthetic sweep passes", check_trace("\n".join(full), "\n".join(full), out=quiet))
    check("trace: Old 3DS sweep (no ZL/ZR lines, L2/R2 touch) passes",
          check_trace("\n".join(sweep(False, [1, 2])), new3ds=False, out=quiet))
    check("trace: Old 3DS fails when ZL gives L2", not check_trace("\n".join(sweep(True, [1, 2])), new3ds=False, out=quiet))
    check("trace: Old 3DS fails without the R2 touch", not check_trace("\n".join(sweep(False, [1])), new3ds=False, out=quiet))
    broken = "\n".join(full).replace(g(0x10040, 0x10040, 2), g(0x40, 0x40, 2))
    check("trace: a wrong held word fails", not check_trace(broken, out=quiet))
    check("trace: a missing menu fails", not check_trace("\n".join(full[:-1]), out=quiet))
    # remap
    rl = ["input: native 3DS input (New 3DS)", "input: controls.cfg missing",
          "input: saved controls.cfg " + rb.hex(), g(0x10040, 0x10040, 1 << 11), g(0, 0, 0),
          g(0x800080, 0x800080, 2), g(0, 0, 0)]
    check("remap: synthetic pass", check_remap("\n".join(rl), out=quiet))
    taken = rl[:2] + [g(0x01000020, 0x01000020, 1), g(0x00010040, 0x00010040, 1), g(0, 0, 0)] + rl[2:]
    check("remap: the [OK] press taken as the binding fails", not check_remap("\n".join(taken), out=quiet))
    check("remap: wrong file fails", not check_remap("\n".join(rl).replace(rb.hex(), b.hex()), out=quiet))
    check("remap: no swap fails", not check_remap("\n".join(rl).replace(g(0x800080, 0x800080, 2), g(0x10040, 0x10040, 2)),
                                                  out=quiet))
    print("RESULT: %s" % ("PASS" if not fails else "FAIL (%d)" % len(fails)))
    return 0 if not fails else 1


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--selftest", action="store_true", help="run the built-in tests")
    sub = ap.add_subparsers(dest="cmd")
    p = sub.add_parser("nm", help="check linked symbols")
    p.add_argument("nm_txt")
    p.add_argument("--allow-transitional", action="store_true")
    p.add_argument("--obj-dir", default=os.path.join(ROOT, "build", "target", "obj"))
    p = sub.add_parser("grep", help="scan the sources")
    p.add_argument("--allow-transitional", action="store_true")
    p = sub.add_parser("trace", help="check an INPUT_TRACE sweep log")
    p.add_argument("log")
    p.add_argument("--baseline")
    p = sub.add_parser("remap", help="check an input_remap.json log")
    p.add_argument("log")
    args = ap.parse_args()
    if args.selftest:
        return selftest()
    if args.cmd == "nm":
        return cmd_nm(args)
    if args.cmd == "grep":
        return cmd_grep(args)
    if args.cmd == "trace":
        return cmd_trace(args)
    if args.cmd == "remap":
        return cmd_remap(args)
    ap.print_help()
    return 2


if __name__ == "__main__":
    sys.exit(main())
