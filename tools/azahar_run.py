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
    env = os.environ.get("AZAHAR_VALIDATION")
    if env:
        return env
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

    def mouse(self, down):
        self.t.XTestFakeButtonEvent(self.h, 1, 1 if down else 0, 0)
        self.x.XFlush(self.h)


class AzaharRun:
    def __init__(self, threedsx, outdir, gdb_port=None, log_filter=None, validation=None,
                 template=None, keep_profile=False, screen=(1280, 1024)):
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

    def collect(self):
        """Copy ff7.log, azahar_log.txt, texdump/, save/ and perf/ into the output folder."""
        for src, dst in ((self.guest_log, "ff7.log"), (self.emu_log, "azahar_log.txt")):
            try:
                shutil.copyfile(src, self.out / dst)
            except OSError as e:
                print("collect: %s: %s" % (dst, e), file=sys.stderr)
        base = self.profile / "data/azahar-emu/sdmc/3ds/ff7-3ds"
        for d in ("texdump", "save", "perf"):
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
      {"read_state": ["module", "field_id", ...]}   decomp globals via the GDB stub (azahar_state.py);
                                                    the values are stored in the step's report record
      {"wait_state": {"module": "field"}, "timeout": 60}   poll until every reader has the value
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
            elif "read_state" in step:
                rec["state"] = run.state_reader().read(step["read_state"])
            elif "wait_state" in step:
                rec["state"] = run.state_reader().wait_state(
                    step["wait_state"], float(step.get("timeout", 30)))
            elif "screenshot" in step:
                top, bottom = run.screenshot(step["screenshot"], bool(step.get("full")))
                rec["files"] = [top.name, bottom.name]
            else:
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
    if a.scenario:
        data = json.loads(Path(a.scenario).read_text())
        steps = data["steps"] if isinstance(data, dict) else data
    uses_state = any(k in st for st in steps for k in ("read_state", "wait_state"))
    if uses_state and a.gdb_backtrace is not None:
        raise SystemExit("state steps and --gdb-backtrace both need the single GDB stub client")
    port = free_port() if (a.gdb_backtrace is not None or uses_state) else None
    with AzaharRun(a.threedsx, out, gdb_port=port, keep_profile=a.keep_profile) as run:
        run.elf = REPO / a.elf
        report["display"] = run.display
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
    r.set_defaults(fn=cmd_run)
    a = ap.parse_args(argv)
    return a.fn(a)


if __name__ == "__main__":
    sys.exit(main())
