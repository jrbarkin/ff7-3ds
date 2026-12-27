#!/usr/bin/env python3
"""Azahar test harness for the FF7-3DS port: launch, screens, input, scenarios, GDB.

Library use:
    from azahar_run import AzaharRun
    with AzaharRun("ff7-3ds.3dsx", "out/run1") as run:
        run.wait_log(r"START OF CREDITS", timeout=60)
        run.screenshot("credits")          # out/run1/top-credits.png + bottom-credits.png
        run.press("A"); run.tap(160, 120)

CLI:
    tools/azahar_run.py run ff7-3ds.3dsx OUTDIR [--seconds 30] [--shot-every 5]
                         [--scenario s.json] [--gdb-backtrace AT_SECONDS]
See docs/testing-azahar.md.  Python 3 stdlib; Pillow required for screenshots.
"""
import argparse
import atexit
import ctypes as C
import glob
import io
import json
import os
import re
import select
import shutil
import signal
import socket
import subprocess
import sys
import tempfile
import threading
import time
from pathlib import Path

try:
    from PIL import Image
except ImportError:  # cropping falls back to ImageMagick convert
    Image = None

REPO = Path(__file__).resolve().parent.parent
TOP_SIZE = (400, 240)
BOTTOM_SIZE = (320, 240)
# Requested layout: Azahar custom layout, in window pixels. The screen rectangles are DETECTED
# from the first screenshot (background is magenta), the request only aims at 1:1 scale.
TOP_ORIGIN = (0, 0)
BOTTOM_ORIGIN = (40, 240)
LAYOUT_CUSTOM = 6  # Settings::LayoutOption::CustomLayout (layouts_to_cycle = 0..6)

# Azahar default keyboard profile (qt-config.ini [Controls] profiles\1\button_*: the value is the
# Qt key code = ASCII upper case, e.g. button_a=65 'A') -> X keysym names.
BUTTON_KEYS = {
    "A": "a", "B": "s", "X": "z", "Y": "x", "L": "q", "R": "w",
    "START": "m", "SELECT": "n",
    "UP": "t", "DOWN": "g", "LEFT": "f", "RIGHT": "h",
    "ZL": "1", "ZR": "2",
    "CPAD_UP": "Up", "CPAD_DOWN": "Down", "CPAD_LEFT": "Left", "CPAD_RIGHT": "Right",
}


# ---- process hygiene -------------------------------------------------------------------------
# Children (Xvfb, Azahar) must die with the runner however it exits. Layers: own session +
# process-group kill in stop(), atexit and signal handlers, PR_SET_PDEATHSIG for a SIGKILLed
# parent, and a detached watchdog (azahar_reap.py --watch) that also removes the profile copy.
_LIVE_RUNS = []
_HANDLERS_INSTALLED = [False]


def _die_with_parent():
    """preexec_fn: SIGKILL this child when the launching thread/process dies (Linux)."""
    try:
        C.CDLL("libc.so.6", use_errno=True).prctl(1, signal.SIGKILL, 0, 0, 0)  # PR_SET_PDEATHSIG
    except Exception:
        pass
    if os.getppid() == 1:  # the parent was already gone before prctl took effect
        os._exit(1)


def _stop_all():
    for run in list(_LIVE_RUNS):
        try:
            run.stop()
        except Exception:
            pass


def _on_signal(signum, _frame):
    _stop_all()
    signal.signal(signum, signal.SIG_DFL)
    os.kill(os.getpid(), signum)


def _install_handlers():
    if _HANDLERS_INSTALLED[0]:
        return
    _HANDLERS_INSTALLED[0] = True
    atexit.register(_stop_all)
    if threading.current_thread() is threading.main_thread():
        for sig in (signal.SIGTERM, signal.SIGINT, signal.SIGHUP):
            signal.signal(sig, _on_signal)


def variant_u32(value):
    """Qt QSettings text form of the 8-byte user variant Azahar uses for integer layout keys."""
    raw = bytes([0, 0, 0, 0x84, 0, 0, 0, 0]) + int(value).to_bytes(4, "big")
    return "@Variant(" + "".join("\\0" if b == 0 else "\\x%x" % b for b in raw) + ")"


def ini_set(text, section, key, value):
    """Set key (and clear its \\default flag) inside [section] of a Qt ini text."""
    lines = text.split("\n")
    head = "[%s]" % section
    start = next((i for i, l in enumerate(lines) if l.strip() == head), None)
    if start is None:
        lines += ["", head]
        start = len(lines) - 1
    end = start + 1
    while end < len(lines) and not lines[end].startswith("["):
        end += 1
    body = [l for l in lines[start + 1:end]
            if not (l.startswith(key + "=") or l.startswith(key + "\\default="))]
    while body and body[-1] == "":
        body.pop()
    body += ["%s=%s" % (key, value), "%s\\default=false" % key, ""]
    return "\n".join(lines[:start + 1] + body + lines[end:])


def find_validation():
    """AZAHAR_VALIDATION if set; else the strict-alignment build (tools/azahar-strict) if it was built; else the
    official extracted AppImage in ~/.local/share/ff7-3ds/azahar-validation; else the old /tmp location."""
    env = os.environ.get("AZAHAR_VALIDATION")
    if env:
        return env
    home = os.path.expanduser("~/.local/share/ff7-3ds")
    for cand in (os.path.join(home, "azahar-strict/dist/strict"), os.path.join(home, "azahar-validation")):
        if os.path.exists(os.path.join(cand, "squashfs-root/AppRun")):
            return cand
    hits = sorted(glob.glob("/tmp/ff7-3ds-validation.*"))
    return hits[-1] if hits else "/tmp/ff7-3ds-validation.SZM7iijr"


def free_port():
    with socket.socket() as s:
        s.bind(("127.0.0.1", 0))
        return s.getsockname()[1]


BG_COLOR = (255, 0, 255)  # Azahar background colour (qt-config [Renderer] bg_*)


def detect_screens(img, bg=BG_COLOR):
    """Locate the two screens in a whole-X-screen image.  Azahar's custom layout renders into a
    viewport cleared to the background colour (magenta here; the rest of the window is black), and
    places the screens inside it at the offsets we configured.  The viewport is the bounding box of
    the background colour, so the screens are origin + TOP_ORIGIN / BOTTOM_ORIGIN at native size.
    The result is checked against the background margins around the screens; raises when the
    layout is not the expected 1:1 one.  Returns ((l,t,r,b) top, (l,t,r,b) bottom)."""
    from PIL import ImageChops
    px = img.convert("RGB")
    inv = ImageChops.difference(px, Image.new("RGB", px.size, bg)).convert("L").point(
        lambda v: 0 if v else 255)  # 255 where the pixel is the background colour
    box = inv.getbbox()
    if box is None:
        raise RuntimeError("no Azahar background colour in the screenshot (window not up yet?)")
    ox, oy = box[0], box[1]
    top = (ox + TOP_ORIGIN[0], oy + TOP_ORIGIN[1], ox + TOP_ORIGIN[0] + TOP_SIZE[0],
           oy + TOP_ORIGIN[1] + TOP_SIZE[1])
    bottom = (ox + BOTTOM_ORIGIN[0], oy + BOTTOM_ORIGIN[1], ox + BOTTOM_ORIGIN[0] + BOTTOM_SIZE[0],
              oy + BOTTOM_ORIGIN[1] + BOTTOM_SIZE[1])
    probes = [(top[2], top[1] + 10),                      # right of the top screen
              (bottom[0] - 1, bottom[1] + 10),            # left of the bottom screen
              (bottom[2], bottom[1] + 10),                # right of the bottom screen
              (bottom[0] + 10, bottom[3])]                # below the bottom screen
    if box[2] - box[0] < BOTTOM_ORIGIN[0] + BOTTOM_SIZE[0] or \
            any(inv.getpixel(p) != 255 for p in probes):
        raise RuntimeError("unexpected Azahar layout: viewport %s, screens not at native size" % (box,))
    return top, bottom


class XInput:
    """XTest keyboard/mouse injection into one X display (ctypes, libX11 + libXtst)."""

    def __init__(self, display):
        self.x = C.CDLL("libX11.so.6")
        self.t = C.CDLL("libXtst.so.6")
        x, t = self.x, self.t
        x.XOpenDisplay.argtypes = [C.c_char_p]
        x.XOpenDisplay.restype = C.c_void_p
        x.XStringToKeysym.argtypes = [C.c_char_p]
        x.XStringToKeysym.restype = C.c_ulong
        x.XKeysymToKeycode.argtypes = [C.c_void_p, C.c_ulong]
        x.XKeysymToKeycode.restype = C.c_ubyte
        x.XFlush.argtypes = x.XCloseDisplay.argtypes = [C.c_void_p]
        t.XTestFakeKeyEvent.argtypes = t.XTestFakeButtonEvent.argtypes = [
            C.c_void_p, C.c_uint, C.c_int, C.c_ulong]
        t.XTestFakeMotionEvent.argtypes = [C.c_void_p, C.c_int, C.c_int, C.c_int, C.c_ulong]
        # A window can vanish between XQueryTree and a later call: ignore X errors (default aborts).
        self._on_error = C.CFUNCTYPE(C.c_int, C.c_void_p, C.c_void_p)(lambda d, e: 0)
        x.XSetErrorHandler.argtypes = [C.c_void_p]
        x.XSetErrorHandler(self._on_error)
        self.h = x.XOpenDisplay(display.encode())
        if not self.h:
            raise RuntimeError("cannot open X display " + display)

    def close(self):
        self.x.XCloseDisplay(self.h)

    def _code(self, name):
        code = self.x.XKeysymToKeycode(self.h, self.x.XStringToKeysym(name.encode()))
        if not code:
            raise ValueError("no X keycode for keysym " + name)
        return code

    def keys_down(self, names):
        for n in names:
            self.t.XTestFakeKeyEvent(self.h, self._code(n), 1, 0)
        self.x.XFlush(self.h)

    def keys_up(self, names):
        for n in reversed(list(names)):
            self.t.XTestFakeKeyEvent(self.h, self._code(n), 0, 0)
        self.x.XFlush(self.h)

    def move(self, px, py):
        self.t.XTestFakeMotionEvent(self.h, -1, px, py, 0)
        self.x.XFlush(self.h)

    # --- window helpers (no window manager on Xvfb: raise and focus by hand) ---------------------
    def _wname(self, win):
        """Window title: _NET_WM_NAME (Qt sets this one) or the legacy WM_NAME."""
        x = self.x
        x.XFetchName.argtypes = [C.c_void_p, C.c_ulong, C.POINTER(C.c_char_p)]
        x.XInternAtom.argtypes = [C.c_void_p, C.c_char_p, C.c_int]
        x.XInternAtom.restype = C.c_ulong
        x.XGetWindowProperty.argtypes = [
            C.c_void_p, C.c_ulong, C.c_ulong, C.c_long, C.c_long, C.c_int, C.c_ulong,
            C.POINTER(C.c_ulong), C.POINTER(C.c_int), C.POINTER(C.c_ulong), C.POINTER(C.c_ulong),
            C.POINTER(C.POINTER(C.c_ubyte))]
        atype, fmt, n, after = C.c_ulong(), C.c_int(), C.c_ulong(), C.c_ulong()
        data = C.POINTER(C.c_ubyte)()
        prop = x.XInternAtom(self.h, b"_NET_WM_NAME", 0)
        utf8 = x.XInternAtom(self.h, b"UTF8_STRING", 0)
        if x.XGetWindowProperty(self.h, win, prop, 0, 256, 0, utf8, C.byref(atype), C.byref(fmt),
                                C.byref(n), C.byref(after), C.byref(data)) == 0 and data and n.value:
            name = C.string_at(data, n.value).decode(errors="replace")
            x.XFree(data)
            return name
        name = C.c_char_p()
        if x.XFetchName(self.h, win, C.byref(name)) and name.value:
            out = name.value.decode(errors="replace")
            x.XFree(name)
            return out
        return None

    class _Attrs(C.Structure):
        _fields_ = [("x", C.c_int), ("y", C.c_int), ("width", C.c_int), ("height", C.c_int),
                    ("border_width", C.c_int), ("depth", C.c_int), ("visual", C.c_void_p),
                    ("root", C.c_ulong), ("klass", C.c_int), ("bit_gravity", C.c_int),
                    ("win_gravity", C.c_int), ("backing_store", C.c_int),
                    ("backing_planes", C.c_ulong), ("backing_pixel", C.c_ulong),
                    ("save_under", C.c_int), ("colormap", C.c_ulong), ("map_installed", C.c_int),
                    ("map_state", C.c_int), ("all_event_masks", C.c_long),
                    ("your_event_mask", C.c_long), ("do_not_propagate_mask", C.c_long),
                    ("override_redirect", C.c_int), ("screen", C.c_void_p)]

    def geometry(self, win):
        """(x, y, w, h, viewable) of a window."""
        a = self._Attrs()
        self.x.XGetWindowAttributes.argtypes = [C.c_void_p, C.c_ulong, C.POINTER(self._Attrs)]
        if not self.x.XGetWindowAttributes(self.h, win, C.byref(a)):
            return None
        self.x.XSync.argtypes = [C.c_void_p, C.c_int]
        return (a.x, a.y, a.width, a.height, a.map_state == 2)

    def top_windows(self, depth=2):
        """[(window id, name)] of the named windows under the root (Qt may reparent: depth 2)."""
        x = self.x
        x.XDefaultRootWindow.argtypes = [C.c_void_p]
        x.XDefaultRootWindow.restype = C.c_ulong
        x.XQueryTree.argtypes = [C.c_void_p, C.c_ulong, C.POINTER(C.c_ulong), C.POINTER(C.c_ulong),
                                 C.POINTER(C.POINTER(C.c_ulong)), C.POINTER(C.c_uint)]
        x.XFree.argtypes = [C.c_void_p]
        out = []

        def walk(win, d):
            root, parent = C.c_ulong(), C.c_ulong()
            kids, n = C.POINTER(C.c_ulong)(), C.c_uint()
            if not x.XQueryTree(self.h, win, C.byref(root), C.byref(parent), C.byref(kids), C.byref(n)):
                return
            ids = [kids[i] for i in range(n.value)]
            if kids:
                x.XFree(kids)
            for k in ids:
                name = self._wname(k)
                if name:
                    out.append((k, name))
                if d > 1:
                    walk(k, d - 1)

        walk(x.XDefaultRootWindow(self.h), depth)
        return out

    def focus(self, win):
        x = self.x
        x.XRaiseWindow.argtypes = [C.c_void_p, C.c_ulong]
        x.XSetInputFocus.argtypes = [C.c_void_p, C.c_ulong, C.c_int, C.c_ulong]
        x.XRaiseWindow(self.h, win)
        x.XSetInputFocus(self.h, win, 1, 0)  # RevertToPointerRoot, CurrentTime
        x.XFlush(self.h)

    def type_text(self, text, delay=0.03):
        """Type ASCII text: keysym = character code, Shift when the unshifted keycode differs."""
        x = self.x
        x.XKeycodeToKeysym.argtypes = [C.c_void_p, C.c_ubyte, C.c_int]
        x.XKeycodeToKeysym.restype = C.c_ulong
        shift = self._code("Shift_L")
        for ch in text:
            sym = ord(ch)
            code = x.XKeysymToKeycode(self.h, sym)
            if not code:
                raise ValueError("no X keycode for %r" % ch)
            need_shift = x.XKeycodeToKeysym(self.h, code, 0) != sym
            if need_shift:
                self.t.XTestFakeKeyEvent(self.h, shift, 1, 0)
            self.t.XTestFakeKeyEvent(self.h, code, 1, 0)
            self.t.XTestFakeKeyEvent(self.h, code, 0, 0)
            if need_shift:
                self.t.XTestFakeKeyEvent(self.h, shift, 0, 0)
            x.XFlush(self.h)
            time.sleep(delay)

    def mouse(self, down):
        self.t.XTestFakeButtonEvent(self.h, 1, 1 if down else 0, 0)
        self.x.XFlush(self.h)


class AzaharRun:
    def __init__(self, threedsx, outdir, gdb_port=None, log_filter=None, validation=None,
                 template=None, keep_profile=False, screen=(1280, 1024), save_files=None, registry=None,
                 qt_u32=None):
        self.registry = list(registry or [])  # lines written to sdmc:/3ds/ff7-3ds/registry.txt before boot
        self.qt_u32 = list(qt_u32 or [])      # (section, key, int) set in qt-config.ini as Azahar's integer variant
        self.threedsx = str(Path(threedsx).resolve())
        self.out = Path(outdir).resolve()
        self.out.mkdir(parents=True, exist_ok=True)
        self.validation = Path(validation or find_validation())
        self.template = Path(template or os.environ.get("AZAHAR_PROFILE")
                             or Path.home() / ".local/share/ff7-3ds/azahar-profile")
        self.gdb_port = gdb_port
        self.log_filter = log_filter or os.environ.get(
            "AZAHAR_LOG_FILTER", "*:Info Debug.Emulated:Debug")
        self.keep_profile = keep_profile
        self.screen = screen
        self.shot_n = 0
        self.rects = None  # (top, bottom) screen rectangles in X-screen pixels, found on first shot
        self.t0 = None
        self.profile = self.xvfb = self.azahar = self.display = self.input = None
        self._held = []
        self.save_files = list(save_files or [])  # installed into sdmc:/3ds/ff7-3ds/save/ before boot
        self.state = None  # azahar_state.GameState once a state step runs (needs gdb_port)
        self.elf = REPO / "build/target/ff7-3ds.elf"

    def state_reader(self):
        if self.state is None:
            if not self.gdb_port:
                raise RuntimeError("no GDB stub port: state steps need the stub enabled at launch")
            sys.path.insert(0, str(Path(__file__).resolve().parent))
            from azahar_state import GameState
            self.state = GameState(self.gdb_port, self.elf).attach()
        return self.state

    # --- lifecycle -------------------------------------------------------------------------
    def __enter__(self):
        try:
            self.start()
        except BaseException:
            self.stop()
            raise
        return self

    def __exit__(self, *exc):
        self.stop()

    @property
    def guest_log(self):
        return self.profile / "data/azahar-emu/sdmc/3ds/ff7-3ds/ff7.log"

    @property
    def emu_log(self):
        return self.profile / "data/azahar-emu/log/azahar_log.txt"

    def _write_config(self):
        cfg = self.profile / "config/azahar-emu"
        cfg.mkdir(parents=True, exist_ok=True)
        path = cfg / "qt-config.ini"
        text = path.read_text() if path.exists() else ""
        sets = [("Miscellaneous", "log_filter", self.log_filter),
                # A newer Azahar release opens an "Update available" dialog over the screens that takes the input.
                ("Miscellaneous", "check_for_update_on_start", "false"),
                ("Layout", "layout_option", variant_u32(LAYOUT_CUSTOM)),
                ("Layout", "custom_top_x", variant_u32(TOP_ORIGIN[0])),
                ("Layout", "custom_top_y", variant_u32(TOP_ORIGIN[1])),
                ("Layout", "custom_top_width", variant_u32(TOP_SIZE[0])),
                ("Layout", "custom_top_height", variant_u32(TOP_SIZE[1])),
                ("Layout", "custom_bottom_x", variant_u32(BOTTOM_ORIGIN[0])),
                ("Layout", "custom_bottom_y", variant_u32(BOTTOM_ORIGIN[1])),
                ("Layout", "custom_bottom_width", variant_u32(BOTTOM_SIZE[0])),
                ("Layout", "custom_bottom_height", variant_u32(BOTTOM_SIZE[1])),
                ("Layout", "filter_mode", "false"),
                ("Renderer", "bg_red", "1"), ("Renderer", "bg_green", "0"),
                ("Renderer", "bg_blue", "1"),
                ("Layout", "mono_render_option", variant_u32(0))]
        sets += [(sec, key, variant_u32(val)) for sec, key, val in self.qt_u32]
        if self.gdb_port:
            sets += [("Debugging", "use_gdbstub", "true"),
                     ("Debugging", "gdbstub_port", variant_u32(self.gdb_port))]
        for sec, key, val in sets:
            text = ini_set(text, sec, key, val)
        path.write_text(text)

    def start(self):
        xvfb = self.validation / "xvfb/usr/bin/Xvfb"
        apprun = self.validation / "squashfs-root/AppRun"
        for p in (xvfb, apprun):
            if not p.exists():
                raise RuntimeError("missing %s (set AZAHAR_VALIDATION)" % p)
        # The profile is ~2 GB; copy it onto the template's filesystem so cp --reflink is instant
        # and uses no space (btrfs). /tmp is a small tmpfs without reflinks.
        base = Path(os.environ.get("AZAHAR_RUN_TMP") or self.template.parent / "run-tmp")
        base.mkdir(parents=True, exist_ok=True)
        _install_handlers()
        try:
            from azahar_reap import reap_stale
            reap_stale(6 * 3600, [base])  # leftovers of killed runs (never live-*)
        except Exception as e:
            print("azahar_run: stale reap skipped: %s" % e, file=sys.stderr)
        self.profile = Path(tempfile.mkdtemp(prefix="ff7-azahar.", dir=base))
        _LIVE_RUNS.append(self)
        self._start_watchdog()
        subprocess.run(["cp", "-a", "--reflink=auto", str(self.template) + "/.", str(self.profile)],
                       check=True)
        # The template's SD data folder is a symlink to one shared tree. The game writes files into
        # it at boot (the primitive mesh bank, TF2D.P..SGT3D.P) and reads them back, so parallel runs
        # sharing it truncate each other's files mid-read and lose the field background. Give every
        # run its own reflinked copy (metadata only on btrfs, ~30 ms).
        data = self.profile / "data/azahar-emu/sdmc/3ds/ff7-3ds/data"
        if data.is_symlink():
            target = data.resolve()
            data.unlink()
            subprocess.run(["cp", "-a", "--reflink=auto", str(target), str(data)], check=True)
        for stale in (self.guest_log, self.emu_log):
            stale.unlink(missing_ok=True)
        self.installed_saves = self.install_saves()
        if self.registry:  # the port's registry overlay (port/3ds/shell_registry.c), e.g. "1 4 Stereo 01000000"
            reg = self.profile / "data/azahar-emu/sdmc/3ds/ff7-3ds/registry.txt"
            reg.write_text("".join(l + "\n" for l in self.registry))
        self._write_config()
        self._start_xvfb(xvfb)
        env = dict(os.environ, HOME=str(self.profile), XDG_CONFIG_HOME=str(self.profile / "config"),
                   XDG_DATA_HOME=str(self.profile / "data"), DISPLAY=self.display,
                   QT_QPA_PLATFORM="xcb", TMPDIR=str(self.profile / "tmp"))
        self.azahar = subprocess.Popen(
            [str(apprun), "--fullscreen", self.threedsx], env=env, start_new_session=True,
            preexec_fn=_die_with_parent,
            stdout=open(self.out / "azahar.stdout", "w"), stderr=subprocess.STDOUT)
        self.t0 = time.monotonic()
        self.input = XInput(self.display)
        self.input.move(self.screen[0] // 2, self.screen[1] // 2)  # pointer over the window

    @property
    def save_dir(self):
        return self.profile / "data/azahar-emu/sdmc/3ds/ff7-3ds/save"

    def install_saves(self):
        """Copy the run's save files into the profile's sdmc:/3ds/ff7-3ds/save/ (the game maps its
        "save/saveNN.ff7" there, see port/3ds/file_paths.c), replacing whatever the template holds so a
        run starts from exactly these files. Entries: a file ("save00.ff7"-style names are kept; any
        other name needs "SRC=saveNN.ff7"), or a directory (every *.ff7 in it). Returns the names."""
        if not self.save_files:
            return []
        dst = self.save_dir
        shutil.rmtree(dst, ignore_errors=True)
        dst.mkdir(parents=True)
        names = []
        for spec in self.save_files:
            src, _, name = str(spec).partition("=")
            src = Path(src)
            files = sorted(src.glob("*.ff7")) if src.is_dir() else [src]
            if not files:
                raise RuntimeError("no .ff7 files in %s" % src)
            for f in files:
                if not f.is_file():
                    raise RuntimeError("save file not found: %s" % f)
                target = name if (name and not src.is_dir()) else f.name
                if not re.fullmatch(r"save\d\d\.ff7", target):
                    raise RuntimeError("%s: the game reads save00.ff7..save09.ff7; give SRC=saveNN.ff7" % f)
                shutil.copyfile(f, dst / target)
                names.append(target)
        return names

    def _start_watchdog(self):
        """Detached janitor: when this process dies by any means (even SIGKILL) it kills every
        process whose HOME/TMPDIR is under the profile and removes the profile copy. Ends quietly on a normal stop()."""
        self.watchdog = subprocess.Popen(
            [sys.executable, "-I", str(Path(__file__).with_name("azahar_reap.py")), "--watch",
             str(os.getpid()), "--profile", str(self.profile)],
            start_new_session=True, stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL,
            stderr=subprocess.DEVNULL)

    def _tmpenv(self):
        """Scratch files (xkbcomp keymaps, Qt) go beside the profile, not in the quota-limited /tmp."""
        scratch = self.profile / "tmp"
        scratch.mkdir(exist_ok=True)
        return dict(os.environ, TMPDIR=str(scratch))

    def _start_xvfb(self, xvfb):
        """Private Xvfb on a free display (-displayfd). Retries: xkbcomp needs scratch space in
        /tmp and fails transiently when the disk quota is full."""
        for attempt in range(5):
            rd, wr = os.pipe()
            self.xvfb = subprocess.Popen(
                [str(xvfb), "-displayfd", str(wr), "-screen", "0", "%dx%dx24" % self.screen,
                 "-nolisten", "tcp"], pass_fds=(wr,), stdout=open(self.out / "xvfb.log", "w"),
                stderr=subprocess.STDOUT, start_new_session=True, env=self._tmpenv(),
                preexec_fn=_die_with_parent)
            os.close(wr)
            ready, _, _ = select.select([rd], [], [], 15)
            data = os.read(rd, 16).decode().strip() if ready else ""
            os.close(rd)
            if data:
                self.display = ":" + data
                return
            self.xvfb.kill()
            self.xvfb.wait()
            time.sleep(2)
        raise RuntimeError("private Xvfb did not start (see xvfb.log)")

    def alive(self):
        return self.azahar is not None and self.azahar.poll() is None

    def elapsed(self):
        return time.monotonic() - self.t0

    def stop(self):
        if self.state:
            try:
                self.state.close()
            except Exception:
                pass
            self.state = None
        if self.input:
            try:
                if self._held:
                    self.input.keys_up(self._held)
                self.input.close()
            except Exception:
                pass
            self.input = None
        for proc in (self.azahar, self.xvfb):
            if proc and proc.poll() is None:
                try:
                    os.killpg(proc.pid, signal.SIGTERM)
                    proc.wait(timeout=4)
                except Exception:
                    try:
                        os.killpg(proc.pid, signal.SIGKILL)
                    except Exception:
                        pass
        if self.profile:
            try:
                self.collect()
            finally:
                if not self.keep_profile:
                    shutil.rmtree(self.profile, ignore_errors=True)
                self.profile = None
        if self in _LIVE_RUNS:
            _LIVE_RUNS.remove(self)
        wd = getattr(self, "watchdog", None)
        if wd and wd.poll() is None:
            wd.kill()
            wd.wait()

    def capture_save(self, spec):
        """{"slot": 0, "file": "save00.ff7"} (both optional): save the running game's gSavemap as slot
        `slot` of a PC-format save file in <out>/captured_saves/ and, when "keep" is a directory, also there."""
        sys.path.insert(0, str(Path(__file__).resolve().parent))
        from azahar_state import build_save_file
        spec = spec if isinstance(spec, dict) else {"file": spec}
        sm = self.state_reader().capture_savemap()
        name = spec.get("file", "save00.ff7")
        data = build_save_file({int(spec.get("slot", 0)): sm})
        dsts = [self.out / "captured_saves"] + ([Path(spec["keep"]).expanduser()] if spec.get("keep") else [])
        for d in dsts:
            d.mkdir(parents=True, exist_ok=True)
            (d / name).write_bytes(data)
        return str(dsts[-1] / name)

    def collect(self):
        """Copy ff7.log, azahar_log.txt, texdump/, save/, perf/ and stereo/ (the StereoDump eyes and the SceneDump
        scenes, docs/stereo.md) into the output folder."""
        for src, dst in ((self.guest_log, "ff7.log"), (self.emu_log, "azahar_log.txt")):
            try:
                shutil.copyfile(src, self.out / dst)
            except OSError as e:
                print("collect: %s: %s" % (dst, e), file=sys.stderr)
        base = self.profile / "data/azahar-emu/sdmc/3ds/ff7-3ds"
        for d in ("texdump", "save", "perf", "stereo"):
            if (base / d).is_dir():
                shutil.copytree(base / d, self.out / d, dirs_exist_ok=True)

    # --- log -------------------------------------------------------------------------------
    def log_text(self):
        try:
            return self.guest_log.read_text(errors="replace")
        except OSError:
            return ""

    def wait_log(self, pattern, timeout=30.0, poll=0.2):
        """Wait for a regex in ff7.log. Returns the matched text, or None on timeout/exit."""
        rx = re.compile(pattern)
        end = time.monotonic() + timeout
        while True:
            m = rx.search(self.log_text())
            if m:
                return m.group(0)
            if time.monotonic() >= end or not self.alive():
                return None
            time.sleep(poll)

    # --- 3DS keyboard applet (Azahar's HLE software keyboard dialog) --------------------------------
    SWKBD_TITLE = "Software Keyboard"
    SWKBD_LOG = re.compile(r"SWKBD input dialog finished, text=(.*?), button=(\d+)")

    def emu_log_text(self):
        try:
            return self.emu_log.read_text(errors="replace")
        except OSError:
            return ""

    def swkbd(self, text, button="ok", timeout=60.0, default_keys=None):
        """Fill the keyboard dialog and close it with OK (Return) or Default (the left button).
        Waits for the dialog to close and for its azahar_log line. Fails (raises) on timeout, on an
        unexpected extra window (a validation message box) and when the log shows another text/button.
        Returns the record stored in the report."""
        if button not in ("ok", "default"):
            raise ValueError("swkbd button must be 'ok' or 'default'")
        seen = len(self.SWKBD_LOG.findall(self.emu_log_text()))
        end = time.monotonic() + timeout
        win = None
        while win is None:
            cands = self.swkbd_windows()
            win = cands[0][0] if cands else None
            if win is None:
                if time.monotonic() >= end or not self.alive():
                    raise TimeoutError("no keyboard dialog within %ss; windows: %s" % (
                        timeout, [(w, n, self.input.geometry(w)) for w, n in self.input.top_windows(3)]))
                time.sleep(0.2)
        # every other visible window now (the emulator's own) must stay the only ones
        baseline = {w for w, _ in self.input.top_windows(3) if (self.input.geometry(w) or (0, 0, 0, 0, 0))[4]}
        time.sleep(1.0)  # let Qt finish laying the dialog out
        self.input.focus(win)
        time.sleep(0.3)
        self.swkbd_n = getattr(self, "swkbd_n", 0) + 1
        self.dialog_shot("swkbd%d-open" % self.swkbd_n, win)
        if text is not None:
            self.input.keys_down(["Control_L", "a"])
            self.input.keys_up(["Control_L", "a"])
            time.sleep(0.1)
            self.input.type_text(text)
        time.sleep(0.3)
        if button == "ok":
            self.input.keys_down(["Return"])
            self.input.keys_up(["Return"])
        else:
            for k, combo in enumerate(default_keys or self.SWKBD_DEFAULT_KEYS):
                self.input.keys_down(combo)
                self.input.keys_up(combo)
                time.sleep(0.3)
                self.dialog_shot("swkbd%d-default%d" % (self.swkbd_n, k), win)
        # wait for the dialog to go away and for the log line
        extra = None
        extra_polls = 0
        closed_once = False
        line = None
        while True:
            now = {w: n for w, n in self.input.top_windows(3)
                   if (self.input.geometry(w) or (0, 0, 0, 0, 0))[4]}
            extra = next((n for w, n in now.items() if w not in baseline), None)
            extra_polls = extra_polls + 1 if extra else 0
            if extra_polls >= 5 and not (closed_once and len(self.SWKBD_LOG.findall(self.emu_log_text())) > seen):
                raise RuntimeError("unexpected extra window %r (validation message?)" % extra)
            found = self.SWKBD_LOG.findall(self.emu_log_text())
            closed = win not in now
            closed_once = closed_once or closed
            if closed and len(found) > seen:
                line = found[seen]
                break
            if time.monotonic() >= end or not self.alive():
                raise TimeoutError("swkbd did not finish (closed=%s, log lines %d>%d)" %
                                   (closed, len(found), seen))
            time.sleep(0.2)
        rec = {"text": line[0], "button": int(line[1]), "typed": text, "requested_button": button}
        if text is not None and button == "ok" and rec["text"] != text:
            raise RuntimeError("swkbd text %r, typed %r" % (rec["text"], text))
        return rec

    def dialog_shot(self, name, win):
        """Crop of the dialog window from the X screen, saved as <name>.png (debug record)."""
        try:
            g = self.input.geometry(win)
            # window origin is relative to its parent; the dialog is a root child
            img = Image.open(io.BytesIO(self.grab())).convert("RGB")
            img.crop((g[0], g[1], g[0] + g[2], g[1] + g[3])).save(self.out / (name + ".png"))
        except Exception as e:
            print("dialog_shot: %s" % e, file=sys.stderr)

    def swkbd_windows(self):
        """Visible dialog-sized windows named like the keyboard dialog: Azahar's QtKeyboardDialog is
        titled 'Software Keyboard' in its source but shows up as 'Azahar' on Xvfb (no window manager)."""
        out = []
        for w, n in self.input.top_windows(3):
            g = self.input.geometry(w)
            if g and g[4] and n in (self.SWKBD_TITLE, "Azahar") and g[2] >= 100 and g[3] >= 60 \
                    and g[2] * g[3] < 400 * 300:
                out.append((w, n))
        return out

    # keystrokes tried, in order, to press the dialog's left (Default) button
    SWKBD_DEFAULT_KEYS = [["Tab"], ["space"]]

    # --- screens ---------------------------------------------------------------------------
    def grab(self):
        """Whole X screen as PNG bytes."""
        env = dict(os.environ, DISPLAY=self.display)
        return subprocess.run(["import", "-window", "root", "png:-"], env=env, check=True,
                              capture_output=True, timeout=15).stdout

    def screenshot(self, name=None, full=False):
        """Save top-<tag>.png (400x240) and bottom-<tag>.png (320x240); tag is NNN or `name`.
        Returns (top_path, bottom_path)."""
        tag = name if name else "%03d" % self.shot_n
        self.shot_n += 1
        data = self.grab()
        top, bottom = self.out / ("top-%s.png" % tag), self.out / ("bottom-%s.png" % tag)
        if full:
            (self.out / ("full-%s.png" % tag)).write_bytes(data)
        img = Image.open(io.BytesIO(data)).convert("RGB")
        if self.rects is None:
            self.rects = detect_screens(img)
        for rect, size, dst in ((self.rects[0], TOP_SIZE, top), (self.rects[1], BOTTOM_SIZE, bottom)):
            crop = img.crop(rect)
            if crop.size != size:  # not native: resample, the report records the mismatch
                crop = crop.resize(size, Image.NEAREST)
            crop.save(dst)
        return top, bottom

    # --- input -----------------------------------------------------------------------------
    @staticmethod
    def _names(buttons):
        if isinstance(buttons, str):
            buttons = [buttons]
        out = []
        for b in buttons:
            key = BUTTON_KEYS.get(b.upper())
            if key is None:
                raise ValueError("unknown button %r (known: %s)" % (b, ", ".join(BUTTON_KEYS)))
            out.append(key)
        return out

    def press(self, buttons, seconds=0.25):
        """Hold button(s) for `seconds`, then release."""
        names = self._names(buttons)
        self.input.keys_down(names)
        self._held = names
        time.sleep(seconds)
        self.input.keys_up(names)
        self._held = []

    hold = press

    def tap(self, x, y, seconds=0.25):
        """Touch the bottom screen at (x, y) in 320x240 bottom-screen pixels."""
        if not (0 <= x < BOTTOM_SIZE[0] and 0 <= y < BOTTOM_SIZE[1]):
            raise ValueError("tap outside the 320x240 bottom screen")
        if self.rects is None:
            self.screenshot("layout")  # detect the screen rectangles first
        left, top, right, bottom = self.rects[1]
        self.input.move(left + int(x * (right - left) / BOTTOM_SIZE[0]),
                        top + int(y * (bottom - top) / BOTTOM_SIZE[1]))
        time.sleep(0.05)
        self.input.mouse(True)
        time.sleep(seconds)
        self.input.mouse(False)


# --- scenarios --------------------------------------------------------------------------------
def run_scenario(run, steps, report):
    """Steps (dicts, one op key each):
      {"wait": 2.5}
      {"wait_log": "regex", "timeout": 30}          fails the step on timeout
      {"press": "A" | ["A","UP"], "seconds": 0.25}  (alias "hold")
      {"tap": [x, y], "seconds": 0.25}
      {"screenshot": "name"}                        optional "full": true
      {"swkbd": {"text": "Zack", "button": "ok"|"default", "timeout": 60}}   fill the 3DS keyboard dialog
                                                    (Azahar's 'Software Keyboard' window) and close it;
                                                    the dialog's text/button are stored in the record
      {"read_state": ["module", "field_id", ...]}   decomp globals via the GDB stub (azahar_state.py);
                                                    the values are stored in the step's report record
      {"wait_state": {"module": "field"}, "timeout": 60}   poll until every reader has the value
      {"write_state": {"gil": 99999, "limit_gauge_0": 255, "hp_1": 50}}   write decomp globals through the
                                                    stub (GDB 'M' packets: halt, write, read back, resume);
                                                    names are the curated writers of azahar_state.py (W; list
                                                    them with `azahar_state.py --list`): gil, hp_N, max_hp_N,
                                                    limit_gauge_N (instant, party slot N = 0..2, battle),
                                                    limit_fill_N (raise the goal; the loop fills the bar and sets
                                                    limit-ready), limit_level_N, limit_bar_N. Raw form, any
                                                    symbol of the ELF: {"write_state": {"raw": {"symbol":
                                                    "gSavemap", "offset": 2940, "hex": "9f860100"}}} ("hex" is
                                                    little-endian bytes; "deref": true when the symbol holds a
                                                    pointer; a list of raw objects is fine). The step record
                                                    has the addresses and bytes written.
      {"capture_save": {"slot": 0, "file": "save00.ff7", "keep": "DIR"}}   write the running game's savemap
                                                    as a PC-format save file into <out>/captured_saves/
                                                    (and DIR): a save made by this build for later runs.
    A scenario file may be a list of steps or {"save_files": [...], "steps": [...]}; save_files (and the
    --save-file option) are installed into the run's sdmc:/3ds/ff7-3ds/save/ before boot, see
    AzaharRun.install_saves. Relative paths in the file resolve against the scenario's folder.
    """
    ok = True
    for i, step in enumerate(steps):
        t = time.monotonic()
        rec = {"index": i, "step": step, "t_start": round(run.elapsed(), 2), "ok": True}
        try:
            if not run.alive():
                raise RuntimeError("Azahar is no longer running")
            if "wait" in step:
                time.sleep(float(step["wait"]))
            elif "wait_log" in step:
                m = run.wait_log(step["wait_log"], float(step.get("timeout", 30)))
                rec["match"] = m
                if m is None:
                    raise TimeoutError("log pattern not seen: %s" % step["wait_log"])
            elif "press" in step or "hold" in step:
                run.press(step.get("press", step.get("hold")), float(step.get("seconds", 0.25)))
            elif "tap" in step:
                run.tap(step["tap"][0], step["tap"][1], float(step.get("seconds", 0.25)))
            elif "swkbd" in step:
                sw = step["swkbd"]
                rec["swkbd"] = run.swkbd(sw.get("text"), sw.get("button", "ok"),
                                         float(sw.get("timeout", 60)))
            elif "read_state" in step:
                rec["state"] = run.state_reader().read(step["read_state"])
            elif "write_state" in step:
                rec["written"] = run.state_reader().write(step["write_state"])
            elif "capture_save" in step:
                rec["file"] = run.capture_save(step["capture_save"])
            elif "wait_state" in step:
                rec["state"] = run.state_reader().wait_state(
                    step["wait_state"], float(step.get("timeout", 30)))
            elif "screenshot" in step:
                top, bottom = run.screenshot(step["screenshot"], bool(step.get("full")))
                rec["files"] = [top.name, bottom.name]
            else:
                if "burst_start" in step or "burst_stop" in step:
                    raise ValueError("burst_start/burst_stop are run by tools/transition_check.py run (and readme_media.py), "
                                     "not by azahar_run.py: run this scenario through transition_check.py")
                raise ValueError("unknown step")
        except Exception as e:  # recorded; the scenario stops at the first failure
            rec.update(ok=False, error="%s: %s" % (type(e).__name__, e))
            ok = False
        rec["duration"] = round(time.monotonic() - t, 2)
        report["steps"].append(rec)
        if not rec["ok"]:
            break
    return ok


# --- GDB --------------------------------------------------------------------------------------
def gdb_backtrace(run, port, at_seconds, out_path, elf, repo=REPO, timeout=90):
    """Attach arm-none-eabi-gdb (devkitARM container, host network) to Azahar's stub, continue,
    interrupt after at_seconds, dump threads and backtraces to out_path.  True on success."""
    env = dict(os.environ, DKP_NETWORK="host", DKP_STDIN="1")
    # the image's PATH lacks devkitARM/bin for a bare exec, so go through sh
    cmd = [str(repo / "tools/dkp"), "sh", "-c",
           'exec "$DEVKITARM/bin/arm-none-eabi-gdb" -nx -q "$0"', str(elf)]
    gdb = subprocess.Popen(cmd, env=env, cwd=repo, stdin=subprocess.PIPE, stdout=open(out_path, "w"),
                           stderr=subprocess.STDOUT, text=True, bufsize=1)

    def send(s):
        gdb.stdin.write(s + "\n")
        gdb.stdin.flush()

    send("set pagination off")
    send("set confirm off")
    send("set width 0")
    send("set remotetimeout 30")
    send("echo ---ATTACH---\\n")
    send("target remote 127.0.0.1:%d" % port)
    send("echo ---RUNNING---\\n")
    send("continue &")
    t_cont = time.monotonic()
    while time.monotonic() - t_cont < at_seconds and run.alive() and gdb.poll() is None:
        time.sleep(0.1)
    if gdb.poll() is not None:
        return False
    send("interrupt")
    time.sleep(3)
    send("echo ---THREADS---\\n")
    send("info threads")
    send("echo ---BACKTRACE---\\n")
    send("thread apply all bt full")
    send("echo ---END---\\n")
    time.sleep(8)
    send("detach")
    send("quit")
    try:
        gdb.wait(timeout=timeout)
    except subprocess.TimeoutExpired:
        gdb.kill()
    return "---BACKTRACE---" in Path(out_path).read_text(errors="replace")


# --- CLI --------------------------------------------------------------------------------------
def cmd_run(a):
    out = Path(a.outdir)
    report = {"threedsx": str(a.threedsx), "scenario": a.scenario, "steps": [], "ok": True}
    steps = []
    saves = list(a.save_file or [])
    if a.scenario:
        data = json.loads(Path(a.scenario).read_text())
        steps = data["steps"] if isinstance(data, dict) else data
        if isinstance(data, dict):
            for spec in data.get("save_files", []):
                src, eq, name = spec.partition("=")
                p = Path(src).expanduser()
                saves.append(str(p if p.is_absolute() else Path(a.scenario).resolve().parent / p) + eq + name)
    report["save_files"] = saves
    uses_state = any(k in st for st in steps
                     for k in ("read_state", "wait_state", "write_state", "capture_save"))
    if uses_state and a.gdb_backtrace is not None:
        raise SystemExit("state steps and --gdb-backtrace both need the single GDB stub client")
    port = free_port() if (a.gdb_backtrace is not None or uses_state) else None
    qt_u32 = []
    for spec in a.qt_u32 or []:
        name, _, val = spec.partition("=")
        sec, _, key = name.partition("/")
        qt_u32.append((sec, key, int(val)))
    report["registry"] = list(a.registry or [])
    report["qt_u32"] = list(a.qt_u32 or [])
    with AzaharRun(a.threedsx, out, gdb_port=port, keep_profile=a.keep_profile,
                   save_files=saves, registry=a.registry, qt_u32=qt_u32) as run:
        run.elf = REPO / a.elf
        report["display"] = run.display
        if saves:
            report["installed_saves"] = run.installed_saves
        th = None
        gdb_ok = [False]
        if a.gdb_backtrace is not None:
            # Azahar halts at start until a debugger attaches; the timer starts at `continue`.
            th = threading.Thread(target=lambda: gdb_ok.__setitem__(0, gdb_backtrace(
                run, port, a.gdb_backtrace, out / "gdb-backtrace.txt", REPO / a.elf)))
            time.sleep(a.gdb_delay)
            th.start()
        if steps:
            report["ok"] = run_scenario(run, steps, report)
        else:
            nxt = a.shot_every
            while run.elapsed() < a.seconds and run.alive():
                time.sleep(0.2)
                if a.shot_every and run.elapsed() >= nxt:
                    try:
                        run.screenshot()
                    except Exception as e:
                        report.setdefault("errors", []).append(str(e))
                    nxt += a.shot_every
        if th:
            th.join()
            report["gdb_backtrace"] = {"file": "gdb-backtrace.txt", "ok": gdb_ok[0]}
            report["ok"] = report["ok"] and gdb_ok[0]
        report["azahar_alive_at_end"] = run.alive()
        report["seconds"] = round(run.elapsed(), 1)
    # What the emulator logs and survives but a real 3DS does not (unmapped accesses: kernel panic or data
    # abort on hardware). See tools/azahar_log_check.py.
    import azahar_log_check
    try:
        found = azahar_log_check.scan((out / "azahar_log.txt").read_text(errors="replace"))
        report["azahar_log"] = {"ok": not found, "findings": found}
    except OSError as e:
        found = None
        report["azahar_log"] = {"ok": False, "error": str(e)}
    report["ok"] = report["ok"] and report["azahar_log"]["ok"]
    # The port's own asserts ("... ASSERT FAILED ..." in ff7.log: file layer, mesh bank, GPU at shutdown, input not
    # polled) are bugs by definition; none appears in a normal run.
    try:
        asserts = [l for l in (out / "ff7.log").read_text(errors="replace").splitlines() if "ASSERT FAILED" in l]
    except OSError:
        asserts = []
    report["game_asserts"] = asserts[:20]
    report["ok"] = report["ok"] and not asserts
    (out / "report.json").write_text(json.dumps(report, indent=2))
    print(json.dumps({k: v for k, v in report.items() if k != "steps"}, indent=2))
    return 0 if report["ok"] else 1


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    r = sub.add_parser("run", help="launch a 3DSX, optionally run a scenario / GDB backtrace")
    r.add_argument("threedsx")
    r.add_argument("outdir")
    r.add_argument("--seconds", type=float, default=30, help="duration when no scenario is given")
    r.add_argument("--shot-every", type=float, default=5, help="periodic screenshots (0 = none)")
    r.add_argument("--scenario", help="JSON scenario file")
    r.add_argument("--gdb-backtrace", type=float, metavar="AT_SECONDS", default=None,
                   help="start with the GDB stub, interrupt AT_SECONDS after `continue`, dump bt")
    r.add_argument("--gdb-delay", type=float, default=4, help="seconds before gdb attaches")
    r.add_argument("--elf", default="build/target/ff7-3ds.elf", help="ELF, relative to the repo")
    r.add_argument("--keep-profile", action="store_true")
    r.add_argument("--save-file", action="append", metavar="PATH[=saveNN.ff7]",
                   help="install a save file (or a folder of *.ff7) into the run's sdmc save folder before "
                        "boot; repeatable; the scenario header's \"save_files\" does the same")
    r.add_argument("--registry", action="append", metavar="LINE",
                   help="a line of the run's sdmc:/3ds/ff7-3ds/registry.txt (port/3ds/shell_registry.c), e.g. "
                        "\"1 4 Stereo 01000000\" (Graphics key, REG_DWORD 1); repeatable")
    r.add_argument("--qt-u32", action="append", metavar="SECTION/KEY=N",
                   help="set an integer qt-config.ini key, e.g. Layout/factor_3d=100 (the 3D slider); repeatable")
    r.set_defaults(fn=cmd_run)
    a = ap.parse_args(argv)
    return a.fn(a)


if __name__ == "__main__":
    sys.exit(main())
