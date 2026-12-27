#!/usr/bin/env python3
"""Generate the README's pictures (docs/media/*.png) from emulator run outputs.

    tools/readme_media.py capture OUTDIR      run tools/scenarios/media_capture.json in Azahar on ff7-3ds.3dsx
    tools/readme_media.py compose RUNDIR      compose docs/media/*.png from a run folder (no emulator needed)
    tools/readme_media.py compose RUNDIR --pc PC_DIALOGUE.png --out docs/media

`capture` is `tools/transition_check.py run` (the Azahar harness of tools/azahar_run.py plus the 0.1 s top-screen
burst that records the battle swirl) with the media scenario: title, the opening movie, the first field, a
dialogue box, the field-to-battle swirl, the battle (command menu open), and the field again with the companion UI
showing the party and items. It takes about five minutes and needs the game data on the Azahar profile's SD
card (docs/testing-azahar.md). Run outputs go under ~/.local/share/ff7-3ds/runs.

`compose` needs only Pillow and the run folder. Every picture is a "3DS frame": the 400x240 top screen above the
320x240 bottom screen, centred on a dark background, scaled 2x with nearest-neighbour, with the same margins.
It also writes one side-by-side comparison of the PC game
and the 3DS build on the same dialogue frame (the PC frame is a capture of the owner's Steam copy of the game,
`--pc`; see docs/testing-pc.md). The output is deterministic: the same run folder gives the same bytes. Each file
is quantised to a palette and optimised until it is under 300 KB (the limit tools/publication_scan.py enforces).

The animated clips (docs/media/clip-*.gif) are made by tools/readme_gifs.py, not here.

Only emulator captures of the port are committed; no game asset file is ever copied into the repository.
"""
import argparse
import json
import os
import subprocess
import sys

from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import make_banner  # noqa: E402  (the banner art and pixel font)

MAX_BYTES = 300 * 1024
BG = (16, 18, 26)
BEZEL = (52, 58, 78)
TEXT = (226, 232, 244)
DIM = (150, 160, 184)
SCALE = 2
MARGIN = 32          # around the screens, in output pixels
GAP = 32             # between the two screens
TOP, BOTTOM = (400, 240), (320, 240)
GAME_BOX = (40, 0, 360, 240)  # the game's 4:3 area inside the top screen
DEFAULT_PC = os.path.expanduser("~/.local/share/ff7-3ds/runs/dialogue-pc-1/pc/pc-dialog-b.png")
DEFAULT_RUN = os.path.expanduser("~/.local/share/ff7-3ds/runs/media-1")

# The pictures: output name -> (top screen file, bottom screen file) in the run folder.
FRAMES = {
    "3ds-title": ("top-title.png", "bottom-title.png"),
    "3ds-movie": ("top-movie.png", "bottom-movie.png"),
    "3ds-field": ("top-field.png", "bottom-field.png"),
    "3ds-battle": ("top-battle.png", "bottom-battle.png"),
    "3ds-field-ui": ("top-back-on-field.png", "bottom-back-on-field.png"),
}


def font(size):
    try:
        return ImageFont.load_default(size=size)
    except TypeError:  # Pillow older than 10.1
        return ImageFont.load_default()


def load(path, size):
    im = Image.open(path).convert("RGB")
    if im.size != size:
        raise SystemExit(f"readme_media: {path} is {im.size}, expected {size}")
    return im


def frame_3ds(top, bottom):
    """The 3DS frame: top above bottom (centred), dark background, 2x nearest-neighbour, equal margins."""
    w = TOP[0] * SCALE
    h = (TOP[1] + BOTTOM[1]) * SCALE + GAP
    img = Image.new("RGB", (w + 2 * MARGIN, h + 2 * MARGIN), BG)
    d = ImageDraw.Draw(img)
    for im, y in ((top, MARGIN), (bottom, MARGIN + TOP[1] * SCALE + GAP)):
        big = im.resize((im.width * SCALE, im.height * SCALE), Image.NEAREST)
        x = MARGIN + (w - big.width) // 2
        d.rectangle((x - 2, y - 2, x + big.width + 1, y + big.height + 1), outline=BEZEL, width=2)
        img.paste(big, (x, y))
    return img


def swirl_frame(run):
    """The middle swirl frame of the burst: (the top screen image, its file name)."""
    with open(os.path.join(run, "transition_check.json")) as f:
        rows = json.load(f)["rows"]
    swirl = [r for r in rows if r["verdict"] == "swirl"]
    if not swirl:
        raise SystemExit("readme_media: no swirl frame in transition_check.json (did the transition play?)")
    pick = swirl[len(swirl) // 2 - 1 if len(swirl) > 2 else 0]
    return load(os.path.join(run, "burst", pick["file"]), TOP), pick["file"]


def save_png(img, path, what=""):
    """Quantise, optimise and write; shrink the palette until the file is under MAX_BYTES."""
    for colors in (256, 192, 128, 96, 64, 48, 32):
        q = img.quantize(colors=colors, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
        q.save(path, optimize=True)
        if os.path.getsize(path) < MAX_BYTES:
            return colors
    raise SystemExit(f"readme_media: {path} stays over {MAX_BYTES} bytes")


def text_size(d, s, f):
    box = d.textbbox((0, 0), s, font=f)
    return box[2] - box[0], box[3] - box[1]


def comparison(pc_path, top3ds):
    """PC and 3DS side by side on the same dialogue frame, both at 640x480."""
    pc = Image.open(pc_path).convert("RGB")
    if pc.size != (640, 480):
        pc = pc.resize((640, 480), Image.LANCZOS)
    # both pictures are 640x448 inside the 4:3 frame (the game's 320x224 picture, doubled); drop the letterbox bars
    pc = pc.crop((0, 16, 640, 464))
    port = top3ds.crop((40, 0, 360, 224)).resize((640, 448), Image.NEAREST)
    m, gap, label_h = MARGIN, MARGIN, 44
    img = Image.new("RGB", (m * 2 + 640 * 2 + gap, m * 2 + label_h + 448), BG)
    d = ImageDraw.Draw(img)
    f = font(24)
    for i, (im, label) in enumerate(((pc, "PC (Steam Edition, original)"), (port, "FF7-3DS (3DS, in Azahar)"))):
        x = m + i * (640 + gap)
        tw, _ = text_size(d, label, f)
        d.text((x + (640 - tw) // 2, m), label, font=f, fill=TEXT)
        y = m + label_h
        d.rectangle((x - 2, y - 2, x + 641, y + 448), outline=BEZEL, width=2)
        img.paste(im, (x, y))
    return img


def compose(run, out, pc):
    os.makedirs(out, exist_ok=True)
    tops, bottoms = {}, {}
    written = {}

    def put(name, img):
        written[name] = save_png(img, os.path.join(out, name + ".png"))

    for name, (t, b) in FRAMES.items():
        tops[name] = load(os.path.join(run, t), TOP)
        bottoms[name] = load(os.path.join(run, b), BOTTOM)
        put(name, frame_3ds(tops[name], bottoms[name]))
    sw, _ = swirl_frame(run)
    put("3ds-swirl", frame_3ds(sw, bottoms["3ds-field"]))
    dlg = load(os.path.join(run, "top-dialogue.png"), TOP)
    if pc and os.path.exists(pc):
        put("pc-vs-3ds", comparison(pc, dlg))
    else:
        print(f"readme_media: no PC capture at {pc}, pc-vs-3ds.png not written", file=sys.stderr)
    for name, colors in sorted(written.items()):
        p = os.path.join(out, name + ".png")
        im = Image.open(p)
        print(f"{name + '.png':22} {im.width}x{im.height} {os.path.getsize(p) // 1024:4d} KB  ({colors} colours)")


def capture(outdir):
    cmd = [sys.executable, os.path.join(HERE, "transition_check.py"), "run", os.path.join(ROOT, "ff7-3ds.3dsx"),
           outdir, "--scenario", os.path.join(HERE, "scenarios", "media_capture.json")]
    print("running:", " ".join(cmd), flush=True)
    def die_with_parent():  # transition_check must not outlive this runner
        import ctypes, signal
        ctypes.CDLL("libc.so.6").prctl(1, signal.SIGKILL, 0, 0, 0)
    return subprocess.run(cmd, cwd=ROOT, preexec_fn=die_with_parent).returncode


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    c = sub.add_parser("capture", help="run the media scenario in Azahar")
    c.add_argument("outdir", nargs="?", default=DEFAULT_RUN)
    m = sub.add_parser("compose", help="compose docs/media from a run folder")
    m.add_argument("rundir", nargs="?", default=DEFAULT_RUN)
    m.add_argument("--pc", default=DEFAULT_PC, help="PC capture of the dialogue frame (640x480)")
    m.add_argument("--out", default=os.path.join(ROOT, "docs", "media"))
    a = ap.parse_args(argv)
    if a.cmd == "capture":
        return capture(a.outdir)
    compose(a.rundir, a.out, a.pc)
    return 0


if __name__ == "__main__":
    sys.exit(main())
