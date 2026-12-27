# Strict-alignment Azahar

Azahar 2127.1, built from source with two patches, that writes an emulator log line for every misaligned
access that would fault on the 3DS's ARM11 CPU:

    Core.ARM11 <Error> core/arm/dynarmic/arm_dynarmic.cpp:AlignmentFault:111: ALIGNFAULT pc=0x003E589C addr=0x004EB1CE size=4 kind=vldr (would fault on ARM11 hardware)

Each instruction address is logged once, then the access runs exactly as in the official emulator.
`tools/azahar_log_check.py` fails any run that has such a line, and `tools/azahar_run.py` uses this build
when it exists (see [docs/testing-azahar.md](../../docs/testing-azahar.md)).

## Why

The ARM11 runs with unaligned support on (SCTLR.U=1). A misaligned LDR, STR, LDRH, STRH or LDRSH works, but
these raise an alignment fault (a Luma "data abort", DFSR 1) on a misaligned address:

- LDM/STM, including multi-register PUSH/POP;
- LDRD/STRD;
- VLDR/VSTR, VLDM/VSTM and VPUSH/VPOP;
- LDREX/STREX and their H and D forms;
- SWP.

The official Azahar, like every dynarmic-based 3DS emulator, doesn't model this, so the first hardware runs
crashed in places the emulator never showed. On the build that crashed on a New 3DS, this one reproduces the
console's fault: `pc=0x003E589C addr=0x004EB1CE kind=vldr` in NormalizeVectorFixed, during the first battle.

## Build

    tools/azahar-strict/build.sh               # about 5 min (16 cores, warm ccache); first run also clones the source
    VANILLA=1 tools/azahar-strict/build.sh     # the same source without the patches, for comparison

It needs podman and the official Azahar 2127.1 AppImage, extracted (`$AZAHAR_OFFICIAL`, default
`~/.local/share/ff7-3ds/azahar-validation`, with `squashfs-root/` and `xvfb/`). The build runs in a Debian
trixie container with clang 19 and Qt 6.8.2, which is how the official AppImage is built. The resulting
binary replaces `usr/bin/azahar` in a copy of the official `squashfs-root`, so it runs against the official
bundled libraries. The output goes to `$AZAHAR_STRICT_WORK/dist/strict`
(default `~/.local/share/ff7-3ds/azahar-strict`).

The source is Azahar tag 2127.1, commit `b354888d38e94d3d0df487ffa8be5759b1741ff4` (the hash embedded in the
official binary), with dynarmic at `a46601580d5512d324104f985b5f0209dc980ddc`.

## Self-test

    tools/azahar-strict/selftest/run_selftests.sh [validation folder]

- `aligntest` runs each access class once at a misaligned address. It requires every faulting class to be
  logged with its exact pc and addr, and none of the allowed ones.
- `preservetest` requires registers, VFP registers, flags and the loaded bytes to be unchanged by the logging
  path. On the vanilla build `aligntest` fails, as it should.

## Design

- **The check.** The A32 translator inserts a new IR op, `A32CheckAlignment(vaddr, pc, kind)`, before the first
  access of each instruction that needs alignment.
  - The pc is `current_location.PC()` at translation time: exact, and it costs nothing at run time.
  - The op is marked as having side effects, so dead-code elimination keeps it.
- **x64 emitter.**
  - The aligned path is `test vaddr, align-1; jnz far`. An aligned constant address emits nothing.
  - The far path, emitted out of line:
    1. switches to the host MXCSR;
    2. aligns the stack;
    3. saves the caller-saved registers;
    4. calls a new `UserCallbacks::AlignmentFault(pc, vaddr, kind)`;
    5. restores everything and jumps back.
  - The access itself is emitted by dynarmic's unchanged code (page table, fastmem or callbacks), so its
    behaviour can't change.
- **Switch.** `UserConfig::detect_alignment_faults` defaults to false; Azahar turns it on. Azahar logs each pc
  once (a set behind a mutex, shared by the cores) at Error level, which also flushes the log file at once.
- **Speed.** The five-scenario regression ran within about 2 s of the vanilla build's 6.5 minutes.
- **Not covered:**
  - code no scenario runs;
  - plain loads and stores to Device memory;
  - LDC/STC, RFE/SRS and NEON (not used by 3DS user code);
  - Azahar's interpreter backends (the JIT is the default);
  - the arm64 and riscv64 host backends: they get a no-op stub and are untested.

## Licences

- `patches/0001-dynarmic-alignfault.patch` modifies dynarmic (0BSD) and is offered under 0BSD.
- `patches/0002-azahar-alignfault.patch` modifies Azahar (GPL-3.0, like this project).
