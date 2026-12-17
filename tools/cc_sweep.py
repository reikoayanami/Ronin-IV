#!/usr/bin/env python3
# RKO (26/09/26 10:45) — Barrido de compiladores MWCC para identificar versión y flags del código de juego (T3.1).
# 1) Elige funciones de TU del juego (config/G4NJDA/symbols.txt + asm de dtk) y genera borradores C con m2c
#    (--valid-syntax). 2) Compila cada borrador con cada combinación compilador × flags (wibo). 3) Compara la
#    función del .o con el DOL original palabra a palabra (en palabras con reloc solo cuenta el opcode).
# Los borradores de m2c no son exactos: la señal es la combinación que MÁS se acerca (media y nº de 100 %).
# Uso: tools/cc_sweep.py [--per-tu 3] [--max 24] [--jobs 14] [--compilers GC/1.3.2,GC/2.6,...]
import argparse
import collections
import concurrent.futures as cf
import json
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
B = ROOT / "build/cc_sweep"
M2C = ROOT / "build/tools/m2c/m2c.py"
WIBO = ROOT / "build/tools/wibo"
COMPILERS = ["GC/1.2.5n", "GC/1.3", "GC/1.3.2", "GC/2.0", "GC/2.5", "GC/2.6", "GC/2.7", "GC/3.0a3"]
BASE = ["-nodefaults", "-proc", "gekko", "-align", "powerpc", "-enum", "int", "-fp", "hardware",
        "-Cpp_exceptions", "off", "-inline", "auto", "-maxerrors", "1", "-nosyspath", "-RTTI", "off",
        "-fp_contract", "on", "-str", "reuse", "-multibyte", "-i", str(M2C.parent), "-i", str(B / "src"), "-i", str(ROOT / "tests/cc_sweep"), "-c"]
VARIANTS = {
    "c O4,p": ["-lang", "c", "-O4,p"], "c O4,s": ["-lang", "c", "-O4,s"],
    "c++ O4,p": ["-lang", "c++", "-O4,p"], "c++ O4,s": ["-lang", "c++", "-O4,s"],
}


def dol_reader():
    d = (ROOT / "orig/G4NJDA/sys/main.dol").read_bytes()
    offs = struct.unpack_from(">18I", d, 0); va = struct.unpack_from(">18I", d, 0x48); sz = struct.unpack_from(">18I", d, 0x90)
    def read(a, n):
        for o, s, z in zip(offs, va, sz):
            if z and s <= a < s + z:
                return d[o + a - s:o + a - s + n]
    return read


def pick_functions(per_tu, maxn):
    sizes = {}
    for l in (ROOT / "config/G4NJDA/symbols.txt").read_text().splitlines():
        m = re.match(r"^(\S+) = \.text:0x([0-9A-F]+);.*type:function size:0x([0-9A-F]+)", l)
        if m: sizes[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
    cfg = json.loads((ROOT / "build/G4NJDA/config.json").read_text())
    picks = []
    for u in cfg["units"]:
        if not u["name"].startswith("game/"): continue
        asm = ROOT / "build/G4NJDA/asm" / (re.sub(r"\.(c|cpp)$", "", u["name"]) + ".s")
        fns = [m for m in re.findall(r"^\.fn (\S+),", asm.read_text(), re.M)
               if m in sizes and 0x30 <= sizes[m][1] <= 0x180 and not m.startswith("fn_")]
        for fn in fns[:per_tu]:
            picks.append((u["name"], fn, asm, *sizes[fn]))
    return picks[:maxn]


def draft(unit, fn, asm):
    out = B / "src" / f"{fn}.c"
    r = subprocess.run([sys.executable, str(M2C), "--target", "ppc-mwcc-c", "--valid-syntax", "-f", fn, str(asm)],
                       capture_output=True, text=True)
    if r.returncode or "M2C_ERROR" in r.stdout or not r.stdout.strip():
        return None
    out.write_text('#include "types.h"\n#include "m2c_macros.h"\n' + r.stdout)
    return out


def elf_function(obj, name):
    d = obj.read_bytes()
    shoff = struct.unpack_from(">I", d, 0x20)[0]; shnum, shstrndx = struct.unpack_from(">HH", d, 0x30)
    sh = [struct.unpack_from(">10I", d, shoff + i * 40) for i in range(shnum)]
    strs = lambda sec, off: d[sh[sec][4] + off:d.index(b"\0", sh[sec][4] + off)].decode()
    names = [strs(shstrndx, s[0]) for s in sh]
    symtab = next(i for i, s in enumerate(sh) if s[1] == 2)
    for k in range(sh[symtab][5] // 16):
        st_name, st_value, st_size, info, other, shndx = struct.unpack_from(">IIIBBH", d, sh[symtab][4] + k * 16)
        sname = strs(sh[symtab][6], st_name)
        if (sname == name or sname.startswith(name + "__")) and shndx < shnum and st_size:
            code = d[sh[shndx][4] + st_value:sh[shndx][4] + st_value + st_size]
            relocd = set()
            for i, s in enumerate(sh):
                if s[1] == 4 and s[7] == shndx:            # SHT_RELA sobre la sección de la función
                    for r in range(s[5] // 12):
                        off = struct.unpack_from(">I", d, s[4] + r * 12)[0]
                        if st_value <= off < st_value + st_size: relocd.add((off - st_value) & ~3)
            return code, relocd
    return None, None


def score(code, relocd, orig):
    n = max(len(code), len(orig)) // 4
    eq = 0
    for k in range(0, min(len(code), len(orig)), 4):
        a, b = code[k:k + 4], orig[k:k + 4]
        if k in relocd: eq += a[0] >> 2 == b[0] >> 2
        else: eq += a == b
    return eq / n if n else 0


def compile_one(src, fn, comp, var, orig):
    obj = B / "obj" / comp.replace("/", "_") / var.replace(" ", "_").replace(",", "") / f"{fn}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    cmd = [str(WIBO), str(ROOT / "build/compilers" / comp / "mwcceppc.exe"), *BASE, *VARIANTS[var], str(src), "-o", str(obj)]
    r = subprocess.run(cmd, capture_output=True, text=True, timeout=60)
    if r.returncode or not obj.exists():
        return None
    code, relocd = elf_function(obj, fn)
    return None if code is None else score(code, relocd, orig)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--per-tu", type=int, default=3); ap.add_argument("--max", type=int, default=24)
    ap.add_argument("--jobs", type=int, default=14); ap.add_argument("--hand-only", action="store_true"); ap.add_argument("--compilers", default=",".join(COMPILERS))
    args = ap.parse_args()
    (B / "src").mkdir(parents=True, exist_ok=True)
    (B / "src" / "types.h").write_text(
        "typedef signed char s8; typedef unsigned char u8; typedef signed short s16; typedef unsigned short u16;\n"
        "typedef signed long s32; typedef unsigned long u32; typedef signed long long s64;\n"
        "typedef unsigned long long u64; typedef float f32; typedef double f64;\n")
    read = dol_reader()
    cases = []
    hand = {f.stem: f for f in (ROOT / "tests/cc_sweep").glob("*.c")}
    if args.hand_only:
        syms = {m.group(1): (int(m.group(2), 16), int(m.group(3), 16)) for m in
                re.finditer(r"^(\S+) = \.text:0x([0-9A-F]+);.*size:0x([0-9A-F]+)",
                            (ROOT / "config/G4NJDA/symbols.txt").read_text(), re.M)}
        cases = [("manual", fn, src, read(*syms[fn])) for fn, src in sorted(hand.items())]
    for unit, fn, asm, addr, size in ([] if args.hand_only else pick_functions(args.per_tu, args.max * 3)):
        if fn in hand:
            cases.append((unit, fn, hand[fn], read(addr, size))); continue
        src = draft(unit, fn, asm)
        if src:
            cases.append((unit, fn, src, read(addr, size)))
        if len(cases) >= args.max: break
    print(f"casos: {len(cases)} ({sum(1 for c in cases if c[2].parent.name == 'cc_sweep')} escritos a mano) "
          f"de {len(set(c[0] for c in cases))} TU")
    comps = args.compilers.split(",")
    jobs = {}
    with cf.ThreadPoolExecutor(args.jobs) as ex:
        for unit, fn, src, orig in cases:
            for comp in comps:
                for var in VARIANTS:
                    jobs[ex.submit(compile_one, src, fn, comp, var, orig)] = (unit, fn, comp, var)
        res = {jobs[f]: f.result() for f in cf.as_completed(jobs)}
    table = collections.defaultdict(list)
    for (unit, fn, comp, var), s in res.items():
        table[(comp, var)].append(s)
    rows = []
    for (comp, var), ss in table.items():
        ok = [s for s in ss if s is not None]
        rows.append((sum(ok) / len(ok) if ok else 0, sum(1 for s in ok if s >= 0.999), len(ok), len(ss), comp, var))
    rows.sort(reverse=True)
    print(f"{'compilador':10} {'variante':9} {'media':>6} {'100%':>5} {'compila':>8}")
    for mean, full, ok, tot, comp, var in rows:
        print(f"{comp:10} {var:9} {100 * mean:5.1f}% {full:5} {ok:4}/{tot}")
    json.dump({f"{c}|{v}|{u}|{f}": s for (u, f, c, v), s in res.items()}, open(B / "results.json", "w"), indent=0)


if __name__ == "__main__":
    sys.exit(main())
