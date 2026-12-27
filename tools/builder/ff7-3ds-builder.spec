# PyInstaller spec of the standalone FF7-3DS builder (one file, Python and a static ffmpeg inside).
# Do not run it by hand: tools/builder/build.py downloads and checks ffmpeg, then calls
#   pyinstaller tools/builder/ff7-3ds-builder.spec
# with FF7_FFMPEG_DIR pointing at the folder that holds ffmpeg and ffprobe.
import os

ffdir = os.environ["FF7_FFMPEG_DIR"]
exe = ".exe" if os.name == "nt" else ""
tools = os.path.abspath(os.path.join(SPECPATH, ".."))

a = Analysis(
    [os.path.join(tools, "prepare_sd.py")],
    pathex=[tools],
    binaries=[(os.path.join(ffdir, "ffmpeg" + exe), "."), (os.path.join(ffdir, "ffprobe" + exe), ".")],
    hiddenimports=["movie_convert", "winreg"] if os.name == "nt" else ["movie_convert"],
    excludes=["tkinter", "unittest", "pydoc", "test"],
)
pyz = PYZ(a.pure)
exe_ = EXE(
    pyz, a.scripts, a.binaries, a.datas, [],
    name="ff7-3ds-builder",
    console=True,
    upx=False,
    strip=False,
)
