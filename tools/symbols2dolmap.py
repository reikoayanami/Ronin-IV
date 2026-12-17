#!/usr/bin/env python3
# RKO (26/09/26 10:15) — Exporta config/<VER>/symbols.txt a:
#   build/<VER>/<VER>.map           mapa CodeWarrior/Dolphin ("<sec> section layout"), para Dolphin (Maps/<ID>.map)
#   build/<VER>/ghidra_symbols.txt  "nombre 0xDIRECCIÓN f|l|o [tamaño]" para tools/ghidra/ImportScon4Symbols.java
# Uso: tools/symbols2dolmap.py [--version G4NJDA|SG4JDA|all] [--install-dolphin]
import argparse
import re
import shutil
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SYM_RE = re.compile(r"^(\S+) = (\.\w+):0x([0-9A-Fa-f]+);(.*)$")
DOLPHIN_MAPS = Path.home() / ".local/share/dolphin-emu/Maps"


def export(ver):
    rows = []
    for line in (ROOT / f"config/{ver}/symbols.txt").read_text().splitlines():
        m = SYM_RE.match(line)
        if not m:
            continue
        name, sec, addr, rest = m.group(1), m.group(2), int(m.group(3), 16), m.group(4)
        size = int(re.search(r"size:0x([0-9A-Fa-f]+)", rest).group(1), 16) if "size:0x" in rest else 0
        kind = "f" if "type:function" in rest else "l" if "type:label" in rest else "o"
        rows.append((sec, addr, size, name, kind))
    out = ROOT / f"build/{ver}"
    out.mkdir(parents=True, exist_ok=True)

    # Mapa Dolphin: una tabla por sección; Dolphin lee "addr size vaddr align name" (hex, 8 dígitos)
    lines = []
    for sec in dict.fromkeys(r[0] for r in rows):
        lines.append(f"{sec} section layout")
        lines.append("  Starting        Virtual")
        lines.append("  address  Size   address")
        lines.append("  -----------------------")
        for s, addr, size, name, kind in sorted(r for r in rows if r[0] == sec):
            if kind == "l":
                continue                                   # las etiquetas no tienen tamaño: no van al mapa
            lines.append(f"  {addr - 0x80000000 & 0xFFFFFFFF:08x} {size:06x} {addr:08x}  4 {name}")
        lines.append("")
    (out / f"{ver}.map").write_text("\n".join(lines) + "\n")

    g = [f"{name} 0x{addr:08X} {kind} {size}" for sec, addr, size, name, kind in sorted(rows, key=lambda r: r[1])]
    (out / "ghidra_symbols.txt").write_text("\n".join(g) + "\n")
    nf = sum(1 for r in rows if r[4] == "f")
    print(f"{ver}: {len(rows)} símbolos ({nf} funciones) → {out / (ver + '.map')}, {out / 'ghidra_symbols.txt'}")
    return out / f"{ver}.map"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--version", default="all")
    ap.add_argument("--install-dolphin", action="store_true", help=f"copiar el mapa a {DOLPHIN_MAPS}")
    args = ap.parse_args()
    vers = ["G4NJDA", "SG4JDA"] if args.version == "all" else [args.version]
    for v in vers:
        m = export(v)
        if args.install_dolphin:
            DOLPHIN_MAPS.mkdir(parents=True, exist_ok=True)
            shutil.copy(m, DOLPHIN_MAPS / m.name)
            print(f"  instalado en {DOLPHIN_MAPS / m.name}")


if __name__ == "__main__":
    sys.exit(main())
