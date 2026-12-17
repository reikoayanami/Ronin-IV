#!/usr/bin/env python3
# RKO (26/09/26 07:20) — Genera config/SG4JDA/{symbols,splits}.txt a partir de los de G4NJDA + extra/codes.json
# de la ISO de SCON4. SCON4 2.1.0 tiene el mismo layout de DOL que G4NJDA; solo cambia la cueva EXI2 (código C2
# inyectado por GNTool) y ~33 palabras/datos sueltos (que no afectan a símbolos ni splits).
#
#  - splits: las tres TU vanilla que ocupan la cueva (AmcExi2Stubs.c, odenotstub.c, DebuggerDriver.c,
#    0x80196824-0x801972DC) se sustituyen por una sola unidad de ensamblador `scon4/exi2_cave.s`.
#  - symbols: se eliminan los símbolos vanilla dentro de la zona usada por el mod y se crea uno por bloque C2
#    (`scon4_c2_<grupo>_<n>`, sin tamaño: dtk fija los límites). Las referencias de MetroTRK a
#    Hu_IsStub/AMC_IsStub/DB* quedan como relocs a esos bloques (mismas direcciones → mismos bytes).
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SRC, DST = ROOT / "config/G4NJDA", ROOT / "config/SG4JDA"
CAVE_START, CAVE_UNIT_END = 0x80196824, 0x801972DC
CAVE_UNITS = ("dolphin/amcstubs/AmcExi2Stubs.c:", "dolphin/odenotstub/odenotstub.c:",
              "dolphin/OdemuExi2/DebuggerDriver.c:")
SYM_RE = re.compile(r"^(\S+) = \.text:0x([0-9A-F]+);")


def load_codes():
    out = ROOT / "build/codes.json"
    if not out.exists():
        subprocess.run([str(ROOT / "build/tools/dtk"), "vfs", "cp",
                        "orig/SG4JDA/SG4JDA.iso:files/extra/codes.json", str(out)], cwd=ROOT, check=True)
    return json.loads(out.read_text())


def slug(text):
    s = re.sub(r"\[.*?\]", "", text).strip().lower()
    return re.sub(r"[^a-z0-9]+", "_", s).strip("_")[:40]


def main():
    blocks = []
    for grp in load_codes():
        n = 0
        for c in grp["codes"]:
            if c["type"] == "C2":
                n += 1
                blocks.append((int(c["hijackedAddress"], 16), f"scon4_c2_{slug(grp['name'])}_{n}",
                               len(c["bytes"]) // 2))
    blocks.sort()
    used_end = max(a + n for a, _, n in blocks)          # fin real del último bloque (bytes del C2)
    sym_out, dropped = [], []
    for line in (SRC / "symbols.txt").read_text().splitlines():
        m = SYM_RE.match(line)
        if m and CAVE_START <= int(m.group(2), 16) < used_end:
            dropped.append(m.group(1)); continue
        sym_out.append(line)
    new = []
    # sin tamaño: dtk fija los límites con su análisis de flujo (MetroTRK hace `bl` a direcciones dentro de
    # los bloques, que dtk convierte en funciones propias; un tamaño fijo provocaría solapes)
    for addr, name, _ in blocks:
        new.append(f"{name} = .text:0x{addr:08X}; // type:function scope:global")
    # insertar en orden de dirección
    def key(l):
        m = SYM_RE.match(l); return int(m.group(2), 16) if m else -1
    pos = next(i for i, l in enumerate(sym_out) if key(l) > CAVE_START)
    sym_out[pos:pos] = new
    DST.mkdir(exist_ok=True)
    (DST / "symbols.txt").write_text("\n".join(sym_out) + "\n")

    text = (SRC / "splits.txt").read_text()
    head, _, rest = text.partition("\n\n")
    units = [u for u in re.split(r"\n\n+", rest.strip()) if u.strip()]
    idx = [i for i, u in enumerate(units) if u.startswith(CAVE_UNITS)]
    assert len(idx) == 3 and idx == list(range(idx[0], idx[0] + 3)), idx
    units[idx[0]:idx[0] + 3] = [f"scon4/exi2_cave.s: comment:0\n\t.text       start:0x{CAVE_START:08X} end:0x{CAVE_UNIT_END:08X}"]
    (DST / "splits.txt").write_text(head + "\n\n" + "\n\n".join(units) + "\n")
    print(f"bloques C2={len(blocks)} zona usada 0x{CAVE_START:08X}-0x{used_end:08X} "
          f"símbolos vanilla eliminados={len(dropped)} ({', '.join(dropped[:6])}…)")




# RKO (26/09/26 08:45) — T3.3: la cueva de SCON4 sobrescribe DebuggerDriver/AmcExi2Stubs; las funciones del SDK
# que solo usaba ese código vanilla quedan sin referencias y el linker las eliminaría, pero en el SCON4 real
# siguen ahí (es un parche binario). Se añaden a `force_active` de config/SG4JDA/config.yml de forma iterativa.
def force_active_pass(max_iter=6):
    import json as _json
    for it in range(max_iter):
        subprocess.run([sys.executable, "configure.py", "--version", "SG4JDA", "--map"], cwd=ROOT, check=True,
                       capture_output=True)
        elf = ROOT / "build/SG4JDA/main.elf"
        if elf.exists(): elf.unlink()
        subprocess.run(["ninja", "build/SG4JDA/main.elf"], cwd=ROOT, capture_output=True)
        mp = (ROOT / "build/SG4JDA/main.elf.MAP").read_text(errors="replace")
        linked = set(re.findall(r"^\s+[0-9a-f]{8} [0-9a-f]{6} [0-9a-f]{8}\s+\d+ (\S+)", mp, re.M))
        bn = (ROOT / "build.ninja").read_text()
        link = bn[re.search(r"^build build/SG4JDA/main\.elf[^:\n]*: link", bn, re.M).start():]
        link = link[:link.index("\n\n")] if "\n\n" in link else link
        cfg = _json.loads((ROOT / "build/SG4JDA/config.json").read_text())
        src_objs = set(re.findall(r"build/SG4JDA/src/(\S+?)\.o", link))
        compiled = {u["name"] for u in cfg["units"] if re.sub(r"\.(c|cpp|s)$", "", u["name"]) in src_objs}
        spl = (DST / "splits.txt").read_text()
        ranges = []
        for u in compiled:
            m = re.search(rf"^{re.escape(u)}:[^\n]*\n((?:\t[^\n]*\n)*)", spl, re.M)
            if m:
                ranges += [(s, int(a, 16), int(b, 16)) for s, a, b in
                           re.findall(r"\t(\.\w+)\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)", m.group(1))]
        lines = (DST / "symbols.txt").read_text().splitlines()
        yml = (DST / "config.yml").read_text()
        have = set(re.findall(r"^- (\S+)$", yml[yml.index("force_active:"):], re.M)) if "force_active:" in yml else set()
        added = []
        for l in lines:
            m = re.match(r"^(\S+) = (\.\w+):0x([0-9A-F]+);(.*)$", l)
            if not m or m.group(1) in linked or m.group(1) in have or m.group(1).startswith(("pad_", "@")):
                continue
            if "type:label" in m.group(4) or "scope:local" in m.group(4):
                continue
            # lbl_/fn_: nombres de dtk sin símbolo real en el .o compilado (datos anónimos, @stringBase…) → no aparecen
            # en el MAP aunque el linker los conserve (RKO 26/09/26 08:55, T3.4)
            if re.match(r"^(lbl|fn|jumptable|gap)_[0-9A-F]", m.group(1)):
                continue
            a = int(m.group(3), 16)
            if any(s == m.group(2) and lo <= a < hi for s, lo, hi in ranges):
                added.append(m.group(1))
        if added:                                    # dtk solo aplica FORCEACTIVE de config.yml a TU compiladas
            if "force_active:" not in yml:
                yml += ("# RKO — funciones del SDK que solo usaba el código que la cueva de SCON4 sobrescribe\n"
                        "force_active:\n")
            yml += "".join(f"- {n}\n" for n in added)
            (DST / "config.yml").write_text(yml)
        print(f"force_active pasada {it + 1}: {len(added)} símbolo(s) {added[:6]}")
        if not added:
            break
    subprocess.run([sys.executable, "configure.py"], cwd=ROOT, capture_output=True)


if __name__ == "__main__":
    rc = main()
    if "--force-active" in sys.argv:          # tras regenerar: fijar las funciones que la cueva deja huérfanas
        force_active_pass()
    sys.exit(rc)
