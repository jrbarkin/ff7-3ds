#!/usr/bin/env python3
"""Check a preservetest.3dsx run on the strict build. Usage: check_preserve.py <run dir>
PASS when the three PRESERVE runs report result=ok (registers, VFP registers and NZCVQ unchanged
across the ALIGNFAULT call-out; ldm loaded the same bytes as without the patch) and exactly the two
expected ALIGNFAULT lines appear (the ldm at PRESERVE_ldm, logged once although it runs misaligned
twice, and the flush ldm)."""
import re, sys
from pathlib import Path
text = (Path(sys.argv[1]) / "azahar_log.txt").read_text(errors="replace")
m = re.search(r"PRESERVE pcs ldm=0x([0-9a-f]+) flush=0x([0-9a-f]+)", text)
problems = []
if not m:
    print("RESULT: FAIL (no PRESERVE pcs line)"); sys.exit(1)
ldm_pc, flush_pc = int(m.group(1), 16), int(m.group(2), 16)
for label in ("misaligned-first", "misaligned-again", "aligned"):
    if not re.search(rf"PRESERVE {label} addr=0x[0-9a-f]+ result=ok mismatches=0", text):
        problems.append(f"{label}: no result=ok line")
problems += [l for l in re.findall(r"PRESERVE .*mismatch word.*", text)]
faults = [(int(a, 16), int(b, 16)) for a, b in re.findall(r"ALIGNFAULT pc=0x([0-9A-F]{8}) addr=0x([0-9A-F]{8})", text)]
want = [(ldm_pc, 0x0800C142), (flush_pc, 0x0800C141)]
if [f[0] for f in faults] != [w[0] for w in want]:
    problems.append(f"ALIGNFAULT pcs {[hex(f[0]) for f in faults]} != {[hex(w[0]) for w in want]}")
for p in problems:
    print("PROBLEM:", p)
print("RESULT:", "PASS" if not problems else "FAIL")
sys.exit(1 if problems else 0)
