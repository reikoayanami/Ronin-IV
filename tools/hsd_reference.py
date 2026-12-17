#!/usr/bin/env python3
# RKO (26/09/26 09:20) — T3.6: inventario de referencia HSD (sysdolphin) + HVQM4 de GNT4 frente a wowjinxy/KAR.
# NO copia código: el src/sysdolphin de KAR viene de doldecomp/kar, que no tiene licencia (ver docs/PROVENANCE.md).
# Solo cruza nombres y tamaños de función (symbols.txt de ambos proyectos) para priorizar el trabajo de F5.
# Uso: tools/hsd_reference.py [--kar DIR]   (por defecto clona el espejo local en build/ref/KAR)
import argparse
import re
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MIRROR = Path.home() / "Projects/scon4-mirrors/KAR.git"
OUT = ROOT / "docs/hsd_reference.md"


def text_syms(path):
    d = {}
    for line in Path(path).read_text().splitlines():
        m = re.match(r"^(\S+) = \.text:0x([0-9A-F]+);.*type:function size:0x([0-9A-F]+)", line)
        if m:
            d[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
    return d


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--kar", type=Path, default=ROOT / "build/ref/KAR")
    args = ap.parse_args()
    if not args.kar.exists():
        subprocess.run(["git", "clone", "-q", str(MIRROR), str(args.kar)], check=True)
    kar_rev = subprocess.run(["git", "-C", str(args.kar), "rev-parse", "HEAD"], capture_output=True, text=True).stdout.strip()
    g = text_syms(ROOT / "config/G4NJDA/symbols.txt")
    k = text_syms(args.kar / "config/GKYE01/symbols.txt")
    kcfg = (args.kar / "configure.py").read_text()
    kar_status = {m.group(2): m.group(1) for m in re.finditer(r'Object\((\w+),\s*"([^"]+)"', kcfg)}
    spl = (ROOT / "config/G4NJDA/splits.txt").read_text()

    rows, tot = [], [0, 0, 0, 0, 0]
    for m in re.finditer(r"^((?:sysdolphin|hvqm4)/[^:]+):\n((?:\t[^\n]*\n)*)", spl, re.M):
        unit = m.group(1)
        rs = [(int(a, 16), int(b, 16)) for a, b in re.findall(r"\.text\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)", m.group(2))]
        fns = [(n, s) for n, (a, s) in g.items() if any(lo <= a < hi for lo, hi in rs)]
        named = [n for n, s in fns if n in k]
        same = [(n, s) for n, s in fns if n in k and k[n][1] == s]
        b, bs = sum(s for _, s in fns), sum(s for _, s in same)
        base = unit.split("/")[-1]
        st = kar_status.get(base, "—")
        rows.append((unit, len(fns), len(named), len(same), b, bs, st))
        for i, v in enumerate((len(fns), len(named), len(same), b, bs)):
            tot[i] += v

    lines = [
        "<!-- RKO (26/09/26 09:20) — generado por tools/hsd_reference.py; no editar a mano -->",
        "# Referencia HSD (sysdolphin) + HVQM4: GNT4 frente a Kirby Air Ride",
        "",
        f"Comparado con [wowjinxy/KAR](https://github.com/wowjinxy/KAR) @ `{kar_rev[:12]}` (GKYE01).",
        "",
        "> **Solo referencia; no se copia código.** El `src/sysdolphin` de KAR procede de `doldecomp/kar`, que no tiene",
        "> licencia (tampoco `doldecomp/melee`, con el mismo HSD). Está pedido permiso: `docs/permissions/doldecomp-kar.md`.",
        "> Mientras no llegue, el HSD se decompila en F5 con C propio (GPL-3.0-or-later).",
        "",
        "**Mismo tamaño** = misma función con el mismo nombre y el mismo tamaño en KAR: casi seguro es el mismo código",
        "(la misma versión de la librería). Son los candidatos más rápidos de F5. **KAR** es el estado de esa TU en el",
        "configure.py de KAR (`Matching` = su fuente reproduce el binario de KAR).",
        "",
        "| TU de GNT4 | funciones | con nombre en KAR | mismo tamaño | bytes | % bytes mismo tamaño | KAR |",
        "|---|---:|---:|---:|---:|---:|---|",
    ]
    for unit, f, n, s, b, bs, st in rows:
        lines.append(f"| `{unit}` | {f} | {n} | {s} | {b} | {bs * 100 // max(b, 1)} % | {st} |")
    lines += [
        f"| **Total** | **{tot[0]}** | **{tot[1]}** | **{tot[2]}** | **{tot[3]}** | **{tot[4] * 100 // max(tot[3], 1)} %** | |",
        "",
        "## Lectura",
        "- `baselib` (dobj, aobj, fobj, jobj, robj, wobj, spline, list, memory, class, texp*, id…) es casi idéntico",
        "  al de KAR: es la misma generación de HSD. Es lo primero que se decompila en F5.",
        "- `particle` (generator, psinterpret, psdisptev) difiere mucho: la versión de GNT4 es otra; se trabaja desde cero.",
        "- `bytecode.c` difiere en tamaño; `cobj`, `mtx`, `tev`, `controller`, `shadow` y `archive` se parecen a medias.",
        "- HVQM4: KAR solo tiene el reproductor (`HVQM4PlayerDx.c`); el decodificador de GNT4 coincide en nombre y",
        "  tamaño con los símbolos de KAR, pero en KAR tampoco hay fuente (está en asm).",
        "- Compilador de KAR para estas TU: GC/1.3.2 con `-O4,p -fp_contract on -inline all -I- -cwd source` (el mismo",
        "  compilador que el juego de GNT4; se comprobará en F5 con `tools/cc_sweep.py`).",
        "",
    ]
    OUT.write_text("\n".join(lines))
    print(f"{OUT.relative_to(ROOT)}: {len(rows)} TU, {tot[2]}/{tot[0]} funciones mismo tamaño "
          f"({tot[4]}/{tot[3]} B = {tot[4] * 100 // max(tot[3], 1)} %)")


if __name__ == "__main__":
    main()
