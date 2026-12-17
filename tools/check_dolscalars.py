#!/usr/bin/env python3
# RKO (27/09/26 12:39) — T5.26: el port lee la RAM de consola tal cual (big-endian): una global del DOL con valor inicial (.data,
# .sdata, .sdata2, .rodata) declarada como escalar desnudo (f32/f64/s32/u32/s16/u16) se lee mal en el port. Hay que
# declararla con los tipos de gmem.h (gf32, gs32… y usar .v). Lista las declaraciones que rompen la regla.
# Uso: tools/check_dolscalars.py [--fix-report]   → código 1 si hay alguna
import re, sys, pathlib
ROOT = pathlib.Path(__file__).resolve().parent.parent
sec = {}
for l in open(ROOT / "config/G4NJDA/symbols.txt"):
    m = re.match(r"(\S+) = \.(\w+):0x", l)
    if m:
        sec[m.group(1)] = m.group(2)
INIT = {"data", "sdata", "sdata2", "rodata", "sdata2"}
decl = re.compile(r"^\s*extern\s+(?:const\s+)?(f32|f64|s32|u32|s16|u16|int|float|double)\s+([^;]+);")
# RKO (27/09/26 13:43) — T5.30: tampoco se desreferencia RAM de consola como escalar nativo (*DP(u32, p) lee/escribe al revés)
nat = re.compile(r"\*\s*DP\(\s*(?:u|s)(?:16|32)\b|\*\s*DP\(\s*f(?:32|64)\b")
bad = []
for f in sorted((ROOT / "src").rglob("*.c")) + sorted((ROOT / "include").rglob("*.h")):
    for n, line in enumerate(f.read_text(errors="replace").splitlines(), 1):
        if nat.search(line):
            bad.append((f.relative_to(ROOT), n, "*DP(escalar nativo)", "→ DP(gXX, …)->v", "RAM BE"))
        m = decl.match(line)
        if not m:
            continue
        for name in re.findall(r"\b(lbl_[0-9A-F]{8})\b(?!\s*\()", m.group(2)):
            if sec.get(name) in INIT:
                bad.append((f.relative_to(ROOT), n, m.group(1), name, sec[name]))
for b in bad:
    print(f"{b[0]}:{b[1]}: {b[2]} {b[3]} (.{b[4]})")
sys.exit(1 if bad else 0)
