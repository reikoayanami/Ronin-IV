#!/usr/bin/env python3
# RKO (26/09/26 07:40) — Inventario de diferencias main.dol G4NJDA → SG4JDA (SCON4 2.1.0).
# Agrupa los bytes distintos en rangos contiguos (por palabra de 4 bytes en código) y los clasifica:
#   hook-C2         instrucción vanilla sustituida por `b` hacia la cueva (codes.json, C2 targetAddress)
#   escritura-04    palabra escrita por un código 04 de codes.json
#   cueva           código inyectado en la cueva EXI2 (0x80196824-0x801972DC)
#   codigo-no-doc   cambio en .init/.text que codes.json no explica
#   dato            cambio en secciones de datos (traducción, tablas…)
# Salida: docs/scon4/inventory.csv + resumen en docs/scon4/inventory.md. Verifica que se clasifican todos los bytes.
import collections
import csv
import json
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
VAN, MOD = ROOT / "orig/G4NJDA/sys/main.dol", ROOT / "orig/SG4JDA/sys/main.dol"
CAVE = (0x80196824, 0x801972DC)
SEC_NAMES = {0x80003100: ".init", 0x800056C0: ".text", 0x801FD800: ".ctors", 0x801FD820: ".dtors",
             0x801FD840: ".rodata", 0x80205C40: ".data", 0x80276920: ".sdata", 0x80277CA0: ".sdata2"}


def dol_sections(d):
    offs = struct.unpack_from(">18I", d, 0); addrs = struct.unpack_from(">18I", d, 0x48)
    sizes = struct.unpack_from(">18I", d, 0x90)
    return [(offs[i], addrs[i], sizes[i], i < 7) for i in range(18) if sizes[i]]


def load_symbols():
    syms = []
    for line in (ROOT / "config/G4NJDA/symbols.txt").read_text().splitlines():
        m = re.match(r"^(\S+) = (\.\w+):0x([0-9A-F]+);.*?size:0x([0-9A-F]+)", line)
        if m:
            syms.append((int(m.group(3), 16), int(m.group(4), 16), m.group(1)))
    syms.sort()
    return syms


def containing(syms, addr):
    lo, hi = 0, len(syms)
    while lo < hi:
        mid = (lo + hi) // 2
        if syms[mid][0] <= addr: lo = mid + 1
        else: hi = mid
    for a, s, n in reversed(syms[max(0, lo - 3):lo]):
        if a <= addr < a + max(s, 1):
            return f"{n}+0x{addr - a:X}"
    return ""


def load_codes():
    p = ROOT / "build/codes.json"
    if not p.exists():
        subprocess.run([str(ROOT / "build/tools/dtk"), "vfs", "cp",
                        "orig/SG4JDA/SG4JDA.iso:files/extra/codes.json", str(p)], cwd=ROOT, check=True)
    hooks, writes = {}, {}
    for g in json.loads(p.read_text()):
        for c in g["codes"]:
            t = int(c["targetAddress"], 16)
            if c["type"] == "C2":
                hooks[t] = g["name"]
            elif c["type"] == "04":
                writes[t] = g["name"]
    return hooks, writes


def main():
    van, mod = VAN.read_bytes(), MOD.read_bytes()
    assert len(van) == len(mod), "tamaños de DOL distintos"
    secs = dol_sections(van)
    assert secs == dol_sections(mod), "layout de secciones distinto"
    syms = load_symbols()
    hooks, writes = load_codes()

    diff_bytes = [o for o in range(len(van)) if van[o] != mod[o]]
    header = [o for o in diff_bytes if o < 0x100]
    rows, classified = [], 0
    for off, addr, size, is_text in secs:
        offs = [o for o in diff_bytes if off <= o < off + size]
        if not offs:
            continue
        # rangos contiguos (en código, alineados a palabra; en datos, por byte con hueco ≤ 3)
        grp = []
        for o in offs:
            if grp and o - grp[-1][-1] <= (4 if is_text else 3):
                grp[-1].append(o)
            else:
                grp.append([o])
        for g in grp:
            a0 = addr + g[0] - off
            a1 = addr + g[-1] - off + 1
            if is_text:
                a0 &= ~3; a1 = (a1 + 3) & ~3
            o0, o1 = off + (a0 - addr), off + (a1 - addr)
            if not is_text:
                cls, src = "dato", ""
            elif CAVE[0] <= a0 < CAVE[1]:
                cls, src = "cueva", "codes.json (bloques C2)"
            else:
                words = range(a0, a1, 4)
                if any(w in hooks for w in words):
                    cls, src = "hook-C2", "; ".join(sorted({hooks[w] for w in words if w in hooks}))
                elif any(w in writes for w in words):
                    cls, src = "escritura-04", "; ".join(sorted({writes[w] for w in words if w in writes}))
                else:
                    cls, src = "codigo-no-doc", ""
            sec = next((n for base, n in sorted(SEC_NAMES.items()) if base <= a0), "?")
            nb = sum(1 for o in g)
            classified += nb
            rows.append({"addr": f"0x{a0:08X}", "end": f"0x{a1:08X}", "seccion": sec, "clase": cls,
                         "bytes_distintos": nb, "simbolo_vanilla": containing(syms, a0),
                         "origen": src, "vanilla": van[o0:o1].hex() if o1 - o0 <= 32 else van[o0:o0 + 32].hex() + "…",
                         "scon4": mod[o0:o1].hex() if o1 - o0 <= 32 else mod[o0:o0 + 32].hex() + "…"})
    if header:
        rows.append({"addr": "cabecera", "end": "", "seccion": "DOL", "clase": "cabecera",
                     "bytes_distintos": len(header), "simbolo_vanilla": "", "origen": "", "vanilla": "", "scon4": ""})
        classified += len(header)

    out = ROOT / "docs/scon4"; out.mkdir(parents=True, exist_ok=True)
    with open(out / "inventory.csv", "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0].keys()), lineterminator="\n"); w.writeheader(); w.writerows(rows)

    by = collections.defaultdict(lambda: [0, 0])
    for r in rows:
        by[r["clase"]][0] += 1; by[r["clase"]][1] += r["bytes_distintos"]
    nodoc = [r for r in rows if r["clase"] == "codigo-no-doc"]
    md = ["<!-- RKO (26/09/26 07:40) — generado por tools/scon4_diff.py; no editar a mano -->",
          "# Inventario de cambios de SCON4 2.1.0 en main.dol", "",
          f"`main.dol` G4NJDA (`0eb4cc3b…`) → SG4JDA (`40bb9529…`): **{len(diff_bytes)} bytes distintos**, "
          f"**{classified} clasificados** en {len(rows)} rangos. Detalle: `inventory.csv`.", "",
          "| Clase | Rangos | Bytes |", "|---|---|---|"]
    md += [f"| {k} | {v[0]} | {v[1]} |" for k, v in sorted(by.items(), key=lambda kv: -kv[1][1])]
    md += ["", f"## Código no documentado en codes.json ({len(nodoc)} rangos)", "",
           "| Dirección | Función vanilla | Vanilla → SCON4 |", "|---|---|---|"]
    md += [f"| {r['addr']} | `{r['simbolo_vanilla']}` | `{r['vanilla']}` → `{r['scon4']}` |" for r in nodoc]
    (out / "inventory.md").write_text("\n".join(md) + "\n")
    print(f"bytes distintos={len(diff_bytes)} clasificados={classified} rangos={len(rows)} "
          + " ".join(f"{k}={v[1]}B/{v[0]}r" for k, v in by.items()))
    return 0 if classified == len(diff_bytes) else 1


if __name__ == "__main__":
    sys.exit(main())
