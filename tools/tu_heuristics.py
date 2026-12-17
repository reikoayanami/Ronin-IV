#!/usr/bin/env python3
# RKO (26/09/26 08:00) — Heurística de fronteras de TU por pools de constantes .sdata2 (CodeWarrior).
# CW emite las constantes const-small (.sdata2: floats/doubles literales) de cada TU en un bloque contiguo y
# deduplica dentro de la TU, pero NO entre TUs: un valor repetido (0.0f, 1.0f, 0x4330000080000000…) marca el
# inicio de un pool nuevo. Las funciones que usan un pool pertenecen a la misma TU.
#   --validate : compara con las TU conocidas (splits del mapa) → precisión / exhaustividad
#   (sin flag) : propone fronteras dentro de los objetos auto de código
import argparse
import bisect
import json
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
VER = "G4NJDA"
SDATA2 = (0x80277CA0, 0x8027C560)


def load_symbols():
    syms = {}
    for line in (ROOT / f"config/{VER}/symbols.txt").read_text().splitlines():
        m = re.match(r"^(\S+) = (\.\w+):0x([0-9A-F]+);(.*)$", line)
        if m:
            sz = re.search(r"size:0x([0-9A-F]+)", m.group(4))
            syms.setdefault(m.group(1), []).append((m.group(2), int(m.group(3), 16), int(sz.group(1), 16) if sz else 0,
                                                    "data:string" in m.group(4)))
    return syms


def dol_reader():
    d = (ROOT / f"orig/{VER}/sys/main.dol").read_bytes()
    offs = struct.unpack_from(">18I", d, 0); addrs = struct.unpack_from(">18I", d, 0x48)
    sizes = struct.unpack_from(">18I", d, 0x90)
    def read(a, n):
        for o, s, z in zip(offs, addrs, sizes):
            if z and s <= a < s + z:
                return d[o + a - s:o + a - s + n]
        return b""
    return read


FAMILIES = {
    "sd2": lambda sec, is_str: sec == ".sdata2",                                    # constantes literales
    "str": lambda sec, is_str: is_str and sec in (".rodata", ".data", ".sdata"),    # cadenas literales
}


def family_pools(syms, read, fam):
    objs = sorted((a, z) for v in syms.values() for sec, a, z, s in v if FAMILIES[fam](sec, s) and z)
    pool_of, seen, pid = {}, set(), 0
    for a, z in objs:
        val = read(a, z)
        if val in seen:
            pid += 1; seen = set()
        seen.add(val)
        pool_of[a] = pid
    return pool_of


def functions_with_refs(syms, pools, read):
    """Recorre los .s de build/<VER>/asm de las unidades actuales: función → {(familia, pool)} referenciados."""
    cfg = json.loads((ROOT / f"build/{VER}/config.json").read_text())
    by_addr = {}
    target = {}                                          # símbolo → (familia, pool)
    for fam, pool_of in pools.items():
        for n, v in syms.items():
            for sec, a, z, s in v:
                if FAMILIES[fam](sec, s) and a in pool_of:
                    target[n] = (fam, pool_of[a], read(a, z), a)
    for u in cfg["units"]:
        asm = ROOT / f"build/{VER}/asm" / (re.sub(r"\.(c|cpp|s)$", "", u["name"]) + ".s")
        if not asm.exists():
            continue
        cur = None
        for line in asm.read_text().splitlines():
            m = re.match(r"^# \.(?:text|init):0x[0-9A-F]+ \| 0x([0-9A-F]+) \| size", line)
            if m:
                cur = int(m.group(1), 16); by_addr.setdefault(cur, {"unit": u["name"], "pools": set()})
                continue
            if cur is not None:
                for s in re.findall(r"(\w+)@(?:sda21|ha|l)\b", line):
                    if s in target:
                        fam, pid, val, addr = target[s]
                        by_addr[cur]["pools"].add((fam, pid))
                        by_addr[cur].setdefault("vals", set()).add((fam, val, addr))
    return dict(sorted(by_addr.items()))


def boundaries(funcs, fams):
    """Frontera antes de g si alguna familia la indica (todos sus pools > máximo de la TU actual) y ninguna
    familia indica continuación (reusar un pool ya visto en la TU)."""
    out, cur_max, last_ref = [], {f: -1 for f in fams}, None
    for a, f in funcs.items():
        if not f["pools"]:
            continue
        new = cont = False
        for fam in fams:
            ps = [p for q, p in f["pools"] if q == fam]
            if not ps or cur_max[fam] < 0:
                continue
            if min(ps) > cur_max[fam]: new = True
            else: cont = True
        if new and not cont:
            out.append((last_ref, a))              # frontera en algún punto de (última con refs, a]
            cur_max = {fam: -1 for fam in fams}
        for q, p in f["pools"]:
            cur_max[q] = max(cur_max[q], p)
        last_ref = a
    return out


def strong_boundaries(funcs):
    """Frontera antes de g solo con prueba directa: g usa un valor que la TU actual ya usaba en OTRA dirección
    (CW deduplica constantes dentro de una TU, nunca entre TUs)."""
    out, seen, last_ref = [], {}, None
    for a, f in funcs.items():
        vals = f.get("vals")
        if not vals:
            continue
        if any(seen.get((fam, v), addr) != addr for fam, v, addr in vals):
            out.append((last_ref, a)); seen = {}
        for fam, v, addr in vals:
            seen.setdefault((fam, v), addr)
        last_ref = a
    return out


def main():
    ap = argparse.ArgumentParser(); ap.add_argument("--validate", action="store_true")
    ap.add_argument("--families", default="sd2,str"); ap.add_argument("--strong", action="store_true")
    args = ap.parse_args()
    fams = args.families.split(",")
    syms = load_symbols(); read = dol_reader()
    pools = {f: family_pools(syms, read, f) for f in fams}
    funcs = functions_with_refs(syms, pools, read)
    addrs = list(funcs)
    unit_of = {a: f["unit"] for a, f in funcs.items()}
    print(f"pools: {', '.join(f'{f}={max(p.values()) + 1}' for f, p in pools.items())}; funciones: {len(funcs)}, "
          f"con refs: {sum(1 for f in funcs.values() if f['pools'])}")
    bs = strong_boundaries(funcs) if args.strong else boundaries(funcs, fams)
    named = lambda a: not unit_of[a].startswith("auto_")
    idx = {a: i for i, a in enumerate(addrs)}
    true_b = {(addrs[i], addrs[i + 1]) for i in range(len(addrs) - 1)
              if named(addrs[i]) and named(addrs[i + 1]) and unit_of[addrs[i]] != unit_of[addrs[i + 1]]}
    def hit(lo, hi):
        return any((addrs[j - 1], addrs[j]) in true_b for j in range(idx[lo] + 1, idx[hi] + 1))
    pred = [(lo, hi) for lo, hi in bs if named(lo) and named(hi)]
    tp = sum(1 for lo, hi in pred if hit(lo, hi))
    users = {}
    for a, f in funcs.items():
        if f["pools"] and named(a): users.setdefault(unit_of[a], []).append(a)
    order = sorted(users, key=lambda u: users[u][0])
    found = sum(1 for k in range(len(order) - 1)
                if any(users[order[k]][-1] <= lo and hi <= users[order[k + 1]][0] for lo, hi in pred))
    prec = 100 * tp / max(1, len(pred)); rec = 100 * found / max(1, len(order) - 1)
    print(f"VALIDACIÓN (TU con nombre): predichas={len(pred)} correctas={tp} precisión={prec:.1f}%  |  "
          f"fronteras detectables={len(order) - 1} encontradas={found} exhaustividad={rec:.1f}%")
    if args.validate:
        return
    name = {}
    for n, v in syms.items():
        for sec, a, z, s in v: name.setdefault(a, n)
    auto = [(lo, hi) for lo, hi in bs if unit_of[lo].startswith("auto_") and unit_of[hi] == unit_of[lo]]
    inside = [(lo, hi) for lo, hi in pred if unit_of[lo] == unit_of[hi]]
    md = ["<!-- RKO (26/09/26 08:40) — generado por tools/tu_heuristics.py; no editar a mano -->",
          "# Fronteras de TU candidatas (heurística de constantes .sdata2)", "",
          "CodeWarrior deduplica las constantes literales dentro de una TU pero no entre TUs: si una función usa un "
          "valor que la TU actual ya tenía **en otra dirección**, empieza una TU nueva (`--strong`).", "",
          f"Validación contra las TU del mapa: **precisión {prec:.0f}%**, **exhaustividad {rec:.0f}%** "
          f"({tp}/{len(pred)} correctas; {found}/{len(order) - 1} fronteras detectables). Parte de los "
          "\"falsos positivos\" están en `game/seq.c`, que probablemente son varias TU (ver abajo).", "",
          "**No se aplican a `splits.txt`**: cada frontera se confirma al decompilar la zona (F5). La frontera real "
          "está en algún punto del intervalo (última función con constantes de la TU anterior, primera de la nueva].", "",
          f"## Dentro de objetos auto ({len(auto)})", "",
          "| Objeto | Después de | Antes de (inclusive) |", "|---|---|---|"]
    md += [f"| {unit_of[lo]} | `{name.get(lo, hex(lo))}` 0x{lo:08X} | `{name.get(hi, hex(hi))}` 0x{hi:08X} |" for lo, hi in auto]
    md += ["", f"## Dentro de TU con nombre del mapa ({len(inside)}) — posibles TU agrupadas de más", "",
           "| TU | Después de | Antes de |", "|---|---|---|"]
    md += [f"| {unit_of[lo]} | `{name.get(lo, hex(lo))}` | `{name.get(hi, hex(hi))}` |" for lo, hi in inside]
    (ROOT / "docs/tu_proposals.md").write_text("\n".join(md) + "\n")
    print(f"propuestas: {len(auto)} en objetos auto, {len(inside)} dentro de TU con nombre → docs/tu_proposals.md")


if __name__ == "__main__":
    sys.exit(main())
