#!/usr/bin/env python3
"""Convert the Steam Edition movies into the 3DS movie format (Theora video + Vorbis audio in Ogg).

The Steam Edition's movies (ff7/workingdir/data/movies/*.avi and data/lang-<xx>/movies/*.avi) are
Matroska files despite the extension: VP8 at 1280x896 (a few at other sizes) and Vorbis audio. The
3DS plays them as `<base>.ogv` from `sdmc:/3ds/ff7-3ds/data/movies_3ds/` (docs/movies.md):

  video   Theora, 320x224 (the PS1 and 1998 PC movie size), yuv420p, the source's own frame rate
          (15 fps, 30 for a few), one output frame per source frame, so frame numbers match the
          game's camera and script data. The frame count is stored as FF7_FRAMES in the Theora
          comment header.
          Sources of another shape are fitted: within 10% of 10:7 they are cropped, otherwise padded.
  audio   the source's Vorbis packets, copied unchanged (no second lossy generation); other codecs
          are encoded to Vorbis. Movies without audio stay without.

Usage:
  tools/movie_convert.py                      # every movie, into ~/.local/share/ff7-3ds/sd-data/movies_3ds
  tools/movie_convert.py --only eidoslogo opening --out /tmp/m
  tools/movie_convert.py --list               # what would be converted, nothing written
  tools/movie_convert.py --jobs 8 --quality 8
  tools/movie_convert.py --verify [--only ...] # decode outputs and sources, check frame alignment
  tools/movie_convert.py --check-dumps DIR    # compare FMV_DUMP_FRAMES dumps from the 3DS with the sources

The output is deterministic: single-threaded encoders, bit-exact muxing (fixed Ogg serial numbers, no
encoder or date tags), metadata stripped. It is idempotent: `movies_3ds.json` in the output folder
records each output's source (path, size, mtime) and recipe; an output whose record matches is skipped
(`--force` re-encodes). Outputs are written to a temporary name and renamed when complete. The source
files are only ever read: the output folder may not be inside a source folder, and since the outputs
are derived from the game's copyrighted movies it may not be inside a git work tree either.

Frame numbering is checked on every conversion: the source must be constant frame rate (packet i at
i / fps), every Ogg page of the output's Theora stream must end exactly one packet, and the frame numbers
of the coded packets must start at 0, rise strictly and stay below the source's frame count. `--verify`
goes further: it decodes each output (repeating the picture over the unchanged frames that left no
packet) and its source, and compares them frame by frame at offsets -1, 0 and +1; offset 0 must match
best, else the movie's frame numbers are off.
"""
import argparse
import concurrent.futures
import glob
import hashlib
import json
import math
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import time

RECIPE_VERSION = 2
OUT_W, OUT_H = 320, 224
DEFAULT_STEAM = os.path.expanduser(
    "~/.local/share/Steam/steamapps/common/FINAL FANTASY VII Steam Edition/ff7/workingdir/data")
DEFAULT_OUT = os.path.expanduser("~/.local/share/ff7-3ds/sd-data/movies_3ds")
MANIFEST = "movies_3ds.json"


def find_tool(name):
    """A bundled static ffmpeg/ffprobe first (the standalone builder ships one: next to the executable or in
    its PyInstaller bundle, optionally in an ffmpeg/ folder), else the one on PATH, else the bare name."""
    exe = name + (".exe" if sys.platform == "win32" else "")
    bases = [getattr(sys, "_MEIPASS", None),
             os.path.dirname(sys.executable) if getattr(sys, "frozen", False) else None,
             os.path.dirname(os.path.abspath(__file__))]
    for base in bases:
        for sub in ("", "ffmpeg"):
            if base:
                cand = os.path.join(base, sub, exe)
                if os.path.isfile(cand):
                    return cand
    return shutil.which(name) or name


def probe(ffprobe, path):
    """Stream facts of one source movie."""
    out = subprocess.run([ffprobe, "-v", "error", "-count_packets", "-show_entries",
                          "stream=index,codec_type,codec_name,width,height,r_frame_rate,sample_rate,channels,"
                          "nb_read_packets:stream_disposition=attached_pic:format=duration",
                          "-of", "json", path], check=True, capture_output=True, text=True).stdout
    j = json.loads(out)
    info = {"video": None, "audio": None, "duration": float(j.get("format", {}).get("duration", 0) or 0)}
    for s in j.get("streams", []):
        if s.get("codec_type") == "video" and info["video"] is None and not s.get("disposition", {}).get("attached_pic"):
            num, den = (s.get("r_frame_rate") or "15/1").split("/")
            info["video"] = {"index": s["index"], "codec": s.get("codec_name"), "w": int(s["width"]),
                             "h": int(s["height"]), "fps_num": int(num), "fps_den": int(den or 1),
                             "frames": int(s.get("nb_read_packets") or 0)}
        elif s.get("codec_type") == "audio" and info["audio"] is None:
            info["audio"] = {"index": s["index"], "codec": s.get("codec_name"),
                             "rate": int(s.get("sample_rate") or 0), "channels": int(s.get("channels") or 0)}
    return info


def video_filter(w, h):
    """Scale (and crop or pad) a w x h picture with square pixels to OUT_W x OUT_H."""
    target = OUT_W / OUT_H
    aspect = w / h
    if abs(aspect - target) / target < 0.01:
        return f"scale={OUT_W}:{OUT_H}:flags=area"
    if abs(aspect - target) / target <= 0.10:
        # Close to 10:7 (4:3 is 6.7% narrower): crop the excess rows or columns, centred.
        if aspect < target:
            ch = int(round(w / target / 2)) * 2
            crop = f"crop={w}:{ch}:0:{(h - ch) // 2}"
        else:
            cw = int(round(h * target / 2)) * 2
            crop = f"crop={cw}:{h}:{(w - cw) // 2}:0"
        return f"{crop},scale={OUT_W}:{OUT_H}:flags=area"
    # Far from 10:7 (16:9): fit inside and pad with black, centred.
    if aspect > target:
        sw, sh = OUT_W, int(round(OUT_W / aspect / 2)) * 2
    else:
        sw, sh = int(round(OUT_H * aspect / 2)) * 2, OUT_H
    return (f"scale={sw}:{sh}:flags=area,"
            f"pad={OUT_W}:{OUT_H}:{(OUT_W - sw) // 2}:{(OUT_H - sh) // 2}:black")


def recipe(info, quality, gop):
    """Everything that determines an output's bytes, besides the source file itself."""
    v, a = info["video"], info["audio"]
    r = {"version": RECIPE_VERSION, "w": OUT_W, "h": OUT_H, "quality": quality, "gop": gop,
         "vf": video_filter(v["w"], v["h"]) if v else None,
         "fps": f"{v['fps_num']}/{v['fps_den']}" if v else None, "frames": v["frames"] if v else None,
         "audio": None if not a else ("copy" if a["codec"] == "vorbis" else "libvorbis-q3")}
    return r


def ffmpeg_args(ffmpeg, src, dst, info, rec):
    v, a = info["video"], info["audio"]
    args = [ffmpeg, "-nostdin", "-hide_banner", "-v", "error", "-y", "-i", src,
            "-map", f"0:{v['index']}"]
    if a:
        args += ["-map", f"0:{a['index']}"]
    args += ["-map_metadata", "-1", "-map_chapters", "-1",
             "-vf", rec["vf"], "-pix_fmt", "yuv420p", "-color_range", "tv",
             "-fps_mode", "passthrough",
             "-c:v", "libtheora", "-q:v", str(rec["quality"]), "-g", str(rec["gop"]), "-threads", "1"]
    if a:
        if rec["audio"] == "copy":
            args += ["-c:a", "copy"]
        else:
            args += ["-c:a", "libvorbis", "-q:a", "3"]
    # One packet per Ogg page: libtheora codes an unchanged frame as a zero-byte packet, which FFmpeg drops,
    # so the frame numbers have gaps. With a page per packet every packet carries its own granule position
    # and the player still knows each frame's number (a gap means "the previous picture again").
    # The frame count goes into the Theora comment header: the player needs it to end on time when the
    # last frames are unchanged ones that left no packet (see below).
    args += ["-metadata:s:v:0", f"FF7_FRAMES={v['frames']}"]
    args += ["-fflags", "+bitexact", "-flags:v", "+bitexact", "-flags:a", "+bitexact",
             "-page_duration", "1", "-f", "ogg", dst]
    return args


def sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def ogg_theora_frames(path):
    """The 0-based frame index of every coded Theora packet, read from the Ogg page granules.

    Raises ValueError when the file is not a sequence of Ogg pages or a Theora data page does not end exactly
    one packet (then not every packet would carry its own frame number)."""
    with open(path, "rb") as f:
        data = f.read()
    pos, serial, shift, headers, frames = 0, None, 0, 0, []
    while pos + 27 <= len(data):
        if data[pos:pos + 4] != b"OggS":
            raise ValueError(f"{path}: no Ogg page at {pos}")
        gran, ser = struct.unpack_from("<qI", data, pos + 6)
        nseg = data[pos + 26]
        segs = data[pos + 27:pos + 27 + nseg]
        body = pos + 27 + nseg
        if serial is None and data[body:body + 7] == b"\x80theora":
            serial = ser
            shift = ((data[body + 40] & 3) << 3) | (data[body + 41] >> 5)
        if ser == serial:
            ends = sum(1 for n in segs if n < 255)
            if headers < 3:
                headers += ends
            elif gran >= 0 or ends:
                if ends != 1 or gran < 0:
                    raise ValueError(f"{path}: Theora page at {pos} ends {ends} packets (granule {gran})")
                # Theora 3.2.1 granules count frames (1-based): frame index = count - 1.
                frames.append((gran >> shift) + (gran & ((1 << shift) - 1)) - 1)
        pos = body + sum(segs)
    if pos != len(data):
        raise ValueError(f"{path}: {len(data) - pos} bytes after the last Ogg page")
    return frames


def source_frame_times(ffprobe, path, v):
    """Checks that the source's video packets are at i / fps (constant frame rate, none missing or doubled);
    returns the packet count. Raises ValueError otherwise."""
    out = subprocess.run([ffprobe, "-v", "error", "-select_streams", str(v["index"]), "-show_entries",
                          "packet=pts_time", "-of", "csv=p=0", path], check=True, capture_output=True,
                         text=True).stdout
    times = sorted(float(t) for t in out.split() if t and t != "N/A")
    fps = v["fps_num"] / v["fps_den"]
    for i, t in enumerate(times):
        if abs(t * fps - i) > 0.25:
            raise ValueError(f"source packet {i} is at {t:.4f} s, not frame {i} at {fps:g} fps "
                             "(a variable frame rate would misnumber the output)")
    return len(times)


def check_frames(frames, n):
    """The coded output frames must start at 0, rise strictly and stay below the source's n frames."""
    if not frames:
        raise ValueError("no coded video packets")
    if frames[0] != 0:
        raise ValueError(f"the first coded frame is {frames[0]}, not 0")
    for a, b in zip(frames, frames[1:]):
        if b <= a:
            raise ValueError(f"frame numbers go from {a} to {b}")
    if frames[-1] >= n:
        raise ValueError(f"frame numbers run to {frames[-1]}, the source has {n} frames")


def in_git_work_tree(path):
    p = os.path.realpath(path)
    while True:
        if os.path.exists(os.path.join(p, ".git")):
            return p
        parent = os.path.dirname(p)
        if parent == p:
            return None
        p = parent


PSNR_RE = re.compile(r"\[(psnr@\w+) @ [^\]]*\] PSNR y:([\d.]+|inf)")


def verify_one(ffmpeg, ffprobe, base, src, out_dir):
    """Checks that the output's frame numbers line up with the source's frames.

    The output's coded pictures are decoded in packet order and numbered from the Ogg granules (as the 3DS player
    numbers them; FFmpeg's Ogg demuxer guesses wrong timestamps after a run of unchanged frames that left no
    packet), each repeated up to the next coded frame. That sequence is compared with the source, scaled by the
    same recipe, frame by frame (luma PSNR) at offsets -1, 0 and +1 over the whole movie. Offset 0 must match
    best; a movie with too little motion to tell is reported as static."""
    dst = os.path.join(out_dir, base + ".ogv")
    if not os.path.exists(dst):
        return base, None, "no output"
    info = probe(ffprobe, src)
    v = info["video"]
    frames = ogg_theora_frames(dst)
    n = v["frames"]
    size = OUT_W * OUT_H
    dec = subprocess.Popen([ffmpeg, "-nostdin", "-v", "error", "-i", dst, "-map", "0:v:0", "-fps_mode", "passthrough",
                            "-pix_fmt", "gray", "-f", "rawvideo", "-"], stdout=subprocess.PIPE)
    with tempfile.TemporaryDirectory(prefix="movie_verify_") as tmpd:
        seq = os.path.join(tmpd, "out.y")
        decoded = 0
        with open(seq, "wb") as f:
            for j, k in enumerate(frames):
                pic = dec.stdout.read(size)
                if len(pic) != size:
                    break
                decoded += 1
                upto = frames[j + 1] if j + 1 < len(frames) else n
                for _ in range(k, upto):
                    f.write(pic)
        dec.stdout.close()
        if dec.wait() != 0 or decoded != len(frames):
            return base, {"error": f"decoded {decoded} pictures for {len(frames)} coded frames"}, "failed"
        rate = f"{v['fps_num']}/{v['fps_den']}"
        tb = f"{v['fps_den']}/{v['fps_num']}"  # both inputs on the same frame-numbered time base
        graph = (f"[0:v]settb={tb},setpts=N,split=3[o0][o1][o2];"
                 f"[1:v]{video_filter(v['w'], v['h'])},format=gray,settb={tb},setpts=N,split=5[s0][s1][s2][s3][s4];"
                 f"[o1]trim=start_frame=1,setpts=N[o1t];[s2]trim=start_frame=1,setpts=N[s2t];"
                 f"[s4]trim=start_frame=1,setpts=N[s4t];"
                 f"[o0][s0]psnr@same;[o1t][s1]psnr@outahead;[o2][s2t]psnr@outbehind;[s3][s4t]psnr@srcmotion")
        proc = subprocess.run([ffmpeg, "-nostdin", "-hide_banner", "-v", "info",
                               "-f", "rawvideo", "-pix_fmt", "gray", "-s", f"{OUT_W}x{OUT_H}", "-r", rate, "-i", seq,
                               "-i", src, "-filter_complex", graph, "-an", "-f", "null", "-"],
                              capture_output=True, text=True)
    got = {m.group(1): (math.inf if m.group(2) == "inf" else float(m.group(2)))
           for m in PSNR_RE.finditer(proc.stderr)}
    if proc.returncode != 0 or len(got) != 4:
        return base, {"error": proc.stderr.strip()[-1500:]}, "failed"
    same, ahead, behind = got["psnr@same"], got["psnr@outahead"], got["psnr@outbehind"]
    motion = got["psnr@srcmotion"]  # source frame i against i + 1: how much the picture moves
    r = {"psnr_same": same, "psnr_out_ahead": ahead, "psnr_out_behind": behind, "psnr_source_motion": motion,
         "margin_db": round(same - max(ahead, behind), 2)}
    if same >= max(ahead, behind) + 0.5:
        return base, r, "aligned"
    if motion >= same - 1.0:
        return base, r, "static"  # the source moves less between frames than the coding error: can't tell
    return base, r, "MISALIGNED"


DUMP_RE = re.compile(r"movie_(?P<name>.+)_(?P<frame>\d+)_(?P<w>\d+)x(?P<h>\d+)\.rgb565$")


def psnr_rgb(a, b):
    mse = sum((x - y) * (x - y) for x, y in zip(a, b)) / len(a)
    return math.inf if mse == 0 else 10 * math.log10(255 * 255 / mse)


def check_dumps(ffmpeg, ffprobe, sources, dump_dir):
    """Compares each FMV_DUMP_FRAMES dump (the picture the 3DS player made for frame k) with source frames
    k - 2 .. k + 2 scaled by the recipe: the best match must be frame k."""
    bad = 0
    rows = []
    by_name = {k.lower(): v for k, v in sources.items()}
    for path in sorted(glob.glob(os.path.join(dump_dir, "movie_*.rgb565"))):
        m = DUMP_RE.search(os.path.basename(path))
        if not m or m["name"].lower() not in by_name:
            continue
        k, w, h = int(m["frame"]), int(m["w"]), int(m["h"])
        src = by_name[m["name"].lower()]
        v = probe(ffprobe, src)["video"]
        lo = max(0, k - 2)
        raw = subprocess.run([ffmpeg, "-nostdin", "-v", "error", "-i", src, "-vf",
                              f"select='between(n\\,{lo}\\,{k + 2})',{video_filter(v['w'], v['h'])},"
                              f"format=yuv420p,crop={w}:{h}:0:0",
                              "-fps_mode", "passthrough", "-pix_fmt", "rgb24", "-f", "rawvideo", "-"],
                             check=True, capture_output=True).stdout
        with open(path, "rb") as f:
            d = f.read()
        dump = bytearray()
        for (px,) in struct.iter_unpack("<H", d[:w * h * 2]):
            r, g, b = px >> 11, (px >> 5) & 63, px & 31
            dump += bytes(((r << 3) | (r >> 2), (g << 2) | (g >> 4), (b << 3) | (b >> 2)))
        size = w * h * 3
        scores = {lo + i: psnr_rgb(dump[::7], raw[i * size:(i + 1) * size][::7]) for i in range(len(raw) // size)}
        best = max(scores, key=scores.get)
        ok = k in scores and scores[k] >= scores[best] - 0.01  # a doubled source frame ties with its twin
        bad += not ok
        rows.append((os.path.basename(path), k, best, scores))
        print(f"{'ok' if ok else 'WRONG':>5}  {os.path.basename(path):40} best match source frame {best}  " +
              "  ".join(f"{f}:{p:.1f}dB" for f, p in sorted(scores.items())))
    print(f"{len(rows)} dumps, {bad} wrong")
    return 1 if bad or not rows else 0


def find_sources(dirs, only):
    """{base name: path}; a later folder overrides an earlier one (a language folder beats data/movies)."""
    found = {}
    for d in dirs:
        if not os.path.isdir(d):
            print(f"warning: no source folder {d}", file=sys.stderr)
            continue
        for name in sorted(os.listdir(d)):
            if not name.lower().endswith(".avi"):
                continue
            base = name[:-4]
            for k in [k for k in found if k.lower() == base.lower()]:
                del found[k]
            found[base] = os.path.join(d, name)
    if only:
        want = {o.lower().removesuffix(".avi") for o in only}
        found = {k: v for k, v in found.items() if k.lower() in want}
        missing = want - {k.lower() for k in found}
        if missing:
            print(f"warning: not found: {', '.join(sorted(missing))}", file=sys.stderr)
    return dict(sorted(found.items(), key=lambda kv: kv[0].lower()))


def convert_one(ffmpeg, ffprobe, base, src, out_dir, quality, gop, manifest, force):
    st = os.stat(src)
    info = probe(ffprobe, src)
    if not info["video"]:
        return base, {"error": "no video stream"}, "skipped"
    rec = recipe(info, quality, gop)
    dst = os.path.join(out_dir, base + ".ogv")
    key = {"source": src, "source_size": st.st_size, "source_mtime_ns": st.st_mtime_ns, "recipe": rec}
    old = manifest.get(base)
    if (not force and old and os.path.exists(dst) and all(old.get(k) == v for k, v in key.items())
            and old.get("size") == os.path.getsize(dst)):
        return base, old, "up to date"
    tmp = dst + ".tmp"
    t0 = time.time()
    proc = subprocess.run(ffmpeg_args(ffmpeg, src, tmp, info, rec), capture_output=True, text=True)
    if proc.returncode != 0:
        if os.path.exists(tmp):
            os.remove(tmp)
        return base, {"error": proc.stderr.strip()[-2000:]}, "failed"
    v, a = info["video"], info["audio"]
    try:
        n = source_frame_times(ffprobe, src, v)
        if n != v["frames"]:
            raise ValueError(f"{n} timed packets, {v['frames']} counted")
        frames = ogg_theora_frames(tmp)
        check_frames(frames, v["frames"])
    except (ValueError, subprocess.CalledProcessError) as e:
        os.remove(tmp)
        return base, {"error": f"frame numbering: {e}"}, "failed"
    os.replace(tmp, dst)
    entry = dict(key)
    entry.update({"size": os.path.getsize(dst), "sha256": sha256(dst), "duration": round(info["duration"], 3),
                  "frames": v["frames"], "coded_frames": len(frames), "last_coded_frame": frames[-1],
                  "source_video": f"{v['codec']} {v['w']}x{v['h']} {v['fps_num']}/{v['fps_den']}",
                  "source_audio": f"{a['codec']} {a['rate']} Hz {a['channels']} ch" if a else None,
                  "encode_seconds": round(time.time() - t0, 1)})
    return base, entry, "converted"


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0],
                                 formatter_class=argparse.RawDescriptionHelpFormatter, epilog=__doc__)
    ap.add_argument("--steam-data", default=DEFAULT_STEAM,
                    help="the Steam Edition ff7/workingdir/data folder (default: %(default)s)")
    ap.add_argument("--lang", default="en", help="language folder whose movies override data/movies (default: en)")
    ap.add_argument("--src", action="append", help="source folder(s) instead of the Steam ones; later wins")
    ap.add_argument("--out", default=DEFAULT_OUT, help="output folder (default: %(default)s)")
    ap.add_argument("--only", nargs="+", help="convert only these base names (e.g. eidoslogo opening)")
    ap.add_argument("--quality", type=int, default=8, help="Theora quality 0..10 (default: %(default)s)")
    ap.add_argument("--gop", type=int, default=150, help="maximum frames between key frames (default: %(default)s)")
    ap.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) // 2), help="parallel encodes")
    ap.add_argument("--force", action="store_true", help="re-encode even when the output is up to date")
    ap.add_argument("--list", action="store_true", help="list the sources and their recipes, write nothing")
    ap.add_argument("--verify", action="store_true",
                    help="decode the outputs and the sources and check their frames line up (no encoding)")
    ap.add_argument("--check-dumps", metavar="DIR",
                    help="compare FMV_DUMP_FRAMES dumps (movie_<name>_<frame>_<w>x<h>.rgb565) with the sources")
    ap.add_argument("--ffmpeg", default=find_tool("ffmpeg"))
    ap.add_argument("--ffprobe", default=find_tool("ffprobe"))
    args = ap.parse_args(argv)

    dirs = args.src or [os.path.join(args.steam_data, "movies"),
                        os.path.join(args.steam_data, f"lang-{args.lang}", "movies")]
    sources = find_sources(dirs, args.only)
    if not sources:
        print("no movies found", file=sys.stderr)
        return 1
    out_dir = os.path.realpath(os.path.expanduser(args.out))
    for d in dirs:
        rd = os.path.realpath(d)
        if out_dir == rd or out_dir.startswith(rd + os.sep):
            print(f"refusing to write inside a source folder: {out_dir}", file=sys.stderr)
            return 1
    repo = in_git_work_tree(out_dir)
    if repo and not (args.verify or args.check_dumps or args.list):
        print(f"refusing to write inside the git work tree {repo}: the converted movies are derived from the "
              "game's movies and stay out of every repository", file=sys.stderr)
        return 1

    if args.check_dumps:
        return check_dumps(args.ffmpeg, args.ffprobe, sources, args.check_dumps)

    if args.verify:
        bad = 0
        with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, args.jobs)) as pool:
            futs = [pool.submit(verify_one, args.ffmpeg, args.ffprobe, base, src, out_dir)
                    for base, src in sources.items()]
            done = {}
            for fut in concurrent.futures.as_completed(futs):
                base, r, status = fut.result()
                done[base] = (r, status)
                print(f"{status:>10}  {base}", flush=True)
        print(f"\n{'movie':12} {'status':>10} {'same':>7} {'ahead':>7} {'behind':>7} {'margin':>7} {'motion':>7}"
              "  (luma PSNR in dB; motion: source frame against the next)")
        for base in sorted(done, key=str.lower):
            r, status = done[base]
            bad += status in ("MISALIGNED", "failed")
            if r and "psnr_same" in r:
                print(f"{base:12} {status:>10} {r['psnr_same']:7.2f} {r['psnr_out_ahead']:7.2f} "
                      f"{r['psnr_out_behind']:7.2f} {r['margin_db']:7.2f} {r['psnr_source_motion']:7.2f}")
            else:
                print(f"{base:12} {status:>10}  {(r or {}).get('error', '')[-300:]}")
        counts = {}
        for r, status in done.values():
            counts[status] = counts.get(status, 0) + 1
        print("total: " + ", ".join(f"{n} {k}" for k, n in sorted(counts.items())))
        return 1 if bad else 0

    if args.list:
        for base, src in sources.items():
            info = probe(args.ffprobe, src)
            rec = recipe(info, args.quality, args.gop) if info["video"] else None
            print(f"{base:12} {info['duration']:8.2f}s {os.path.getsize(src):>11,}  {src}\n    {rec}")
        return 0

    os.makedirs(out_dir, exist_ok=True)
    man_path = os.path.join(out_dir, MANIFEST)
    manifest = {}
    if os.path.exists(man_path):
        with open(man_path) as f:
            manifest = json.load(f).get("movies", {})

    results = {}
    failed = 0
    with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, args.jobs)) as pool:
        futs = [pool.submit(convert_one, args.ffmpeg, args.ffprobe, base, src, out_dir, args.quality, args.gop,
                            manifest, args.force) for base, src in sources.items()]
        for fut in concurrent.futures.as_completed(futs):
            base, entry, status = fut.result()
            results[base] = (entry, status)
            if status == "failed":
                failed += 1
                print(f"{base}: FAILED\n{entry['error']}", file=sys.stderr)
            elif status != "skipped":
                manifest[base] = entry
            print(f"{status:>10}  {base}", flush=True)

    tmp = man_path + ".tmp"
    with open(tmp, "w") as f:
        json.dump({"format": "theora+vorbis/ogg", "size": [OUT_W, OUT_H], "movies": dict(sorted(manifest.items()))},
                  f, indent=1, sort_keys=False)
        f.write("\n")
    os.replace(tmp, man_path)

    print(f"\n{'movie':12} {'seconds':>8} {'source':>12} {'3ds':>11}  status")
    tot_src = tot_out = 0
    for base in sorted(results, key=str.lower):
        entry, status = results[base]
        if "size" not in entry:
            print(f"{base:12} {'':8} {'':12} {'':11}  {status}")
            continue
        tot_src += entry["source_size"]
        tot_out += entry["size"]
        print(f"{base:12} {entry['duration']:8.2f} {entry['source_size']:>12,} {entry['size']:>11,}  {status}")
    print(f"{'total':12} {'':8} {tot_src:>12,} {tot_out:>11,}  ({len(results)} movies, {failed} failed) -> {out_dir}")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
