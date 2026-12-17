#!/usr/bin/env python3
# RKO (26/09/26 20:45) — T5.8: bucle de decomp de una TU de juego en una sola herramienta (política de velocidad de
# docs/f5_workflow.md). Sustituye a los scripts temporales de build/ (fdiff.py, try.sh, variants.py…).
#
#   tu.py split  TU START END      mueve los límites .text de la TU en config/G4NJDA/splits.txt (crea la entrada)
#   tu.py fns    TU|START-END      lista las funciones del rango (symbols.txt) con tamaño y parches de SCON4
#   tu.py m2c    TU|START-END      borrador m2c de todas las funciones del rango → build/m2c/<nombre>.c
#   tu.py diff   TU [FN…]          compila el .o y compara cada función con el DOL (relocs ignoradas); clasifica:
#                                  OK · REG (solo registros: aplicar el tope de 15 min) · DIFF (forma distinta)
#   tu.py asm    TU FN [FN…]       imprime el bloque `#if defined(__MWERKS__) asm … #else` de cada función
#   tu.py perm   TU FN [--max N]   permuta el bloque de declaraciones de FN en el fuente y deja el mejor orden
#   tu.py link   TU [TU…]          sync_from_objs + sg4jda_config + build limpio de G4NJDA y SG4JDA (hash)
#
# TU = nombre corto (slib_memory) o ruta (game/slib_memory.c). Solo G4NJDA (SG4JDA se deriva en `link`).
import argparse
import itertools
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from elf_sym import syms  # noqa: E402

V = "G4NJDA"
SYMS = ROOT / "config" / V / "symbols.txt"
SPLITS = ROOT / "config" / V / "splits.txt"
SYM_RE = re.compile(r"^(\S+) = (\.\w+):0x([0-9A-F]+);(.*)$", re.M)


def unit(tu):
    tu = tu if "/" in tu else f"game/{tu}"
    return tu if tu.endswith((".c", ".cpp", ".C")) else tu + ".c"


def run(cmd, **kw):
    return subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, **kw)


def symbols():
    out = {}
    for m in SYM_RE.finditer(SYMS.read_text()):
        z = re.search(r"size:0x([0-9A-F]+)", m.group(4))
        out[m.group(1)] = (m.group(2), int(m.group(3), 16), int(z.group(1), 16) if z else 0)
    return out


def text_range(tu):
    t = SPLITS.read_text()
    m = re.search(rf"^{re.escape(unit(tu))}:\n\t\.text\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)", t, re.M)
    if not m:
        sys.exit(f"{unit(tu)} no tiene .text en splits.txt")
    return int(m.group(1), 16), int(m.group(2), 16)


def parse_range(arg):
    if re.fullmatch(r"(0x)?[0-9A-Fa-f]{8}-(0x)?[0-9A-Fa-f]{8}", arg):
        a, b = arg.split("-")
        return int(a, 16), int(b, 16), f"{int(a, 16):08X}"
    lo, hi = text_range(arg)
    return lo, hi, Path(unit(arg)).stem


def functions(lo, hi):
    return sorted((a, n, z) for n, (s, a, z) in symbols().items() if s == ".text" and lo <= a < hi)


def dol_reader():
    d = (ROOT / "orig" / V / "sys" / "main.dol").read_bytes()
    offs, va, sz = (struct.unpack_from(">18I", d, o) for o in (0, 0x48, 0x90))

    def read(addr, n):
        for o, s, z in zip(offs, va, sz):
            if z and s <= addr < s + z:
                return d[o + addr - s:o + addr - s + n]
        return b""
    return read


# ---- clasificación de diferencias ----
D_FORM = set(range(7, 16)) | set(range(32, 56))  # addi, lwz, stw, lfd…: bits 11-15 son inmediato, no registro


def classify(ours, orig):
    """OK, REG o DIFF para dos cuerpos de función (bytes). Relocs (campo a 0 en el .o) = iguales."""
    if len(ours) != len(orig):
        return "DIFF", [f"tamaño {len(ours):#x} ≠ {len(orig):#x}"]
    reg_only, lines = True, []
    for k in range(0, len(ours), 4):
        x, y = struct.unpack(">I", ours[k:k + 4])[0], struct.unpack(">I", orig[k:k + 4])[0]
        if x == y or x >> 26 == 18:  # iguales o `b/bl` (destino por reloc)
            continue
        op = x >> 26
        if op == y >> 26 and (x & 0xFFFF) == 0 and (x >> 21) & 31 == (y >> 21) & 31:
            continue  # @sda21/@l/@ha: inmediato a 0 por reloc
        mask = 0x03FF0000 if op in D_FORM else 0x03FFF800
        if op in D_FORM and (x & 0xFFFF) == 0:
            mask |= 0xFFFF  # inmediato por reloc (@l/@sda21): solo cuentan los registros
        if (x ^ y) & ~mask or op != y >> 26:
            reg_only = False
        lines.append(f"  +{k:03x}: nuestro {x:08x}  original {y:08x}")
    if not lines:
        return "OK", []
    return ("REG" if reg_only else "DIFF"), lines


def obj_path(tu):
    return ROOT / "build" / V / "src" / Path(unit(tu)).with_suffix(".o")


def compile_tu(tu):
    run(["python3", "configure.py", "--version", V])
    r = run(["ninja", str(obj_path(tu).relative_to(ROOT))])
    if r.returncode:
        err = [l for l in r.stdout.splitlines() if l.startswith("#")]
        return "\n".join(err[-8:]) or r.stdout[-800:]
    return None


def diff_counts(tu, names=None, verbose=False):
    err = compile_tu(tu)
    if err:
        return None, err
    S, read, addr = syms(str(obj_path(tu))), dol_reader(), symbols()
    lo, hi = text_range(tu)
    res = {}
    for a, n, z in functions(lo, hi):
        key = next((k for k in S if k == n or k.split("__F")[0] == n.split("__F")[0]), None)
        if names and n not in names and (key not in names):
            continue
        if key is None:
            res[n] = ("FALTA", [])
            continue
        res[n] = classify(S[key], read(a, len(S[key])))
    return res, None


def cmd_diff(a):
    res, err = diff_counts(a.tu, set(a.fns) or None)
    if err:
        sys.exit(err)
    for n, (k, lines) in res.items():
        print(f"{k:5} {n}" + (f"  ({len(lines)} palabras)" if lines else ""))
        if a.v and lines:
            print("\n".join(lines))
    tot = sum(1 for k, _ in res.values() if k == "OK")
    print(f"-- {tot}/{len(res)} OK")


def cmd_split(a):
    t = SPLITS.read_text()
    u = unit(a.tu)
    lo, hi = int(a.start, 16), int(a.end, 16)
    m = re.search(rf"^{re.escape(u)}:\n\t\.text\s+start:0x[0-9A-F]+ end:0x[0-9A-F]+", t, re.M)
    new = f"{u}:\n\t.text       start:0x{lo:08X} end:0x{hi:08X}"
    if m:
        t = t[:m.start()] + new + t[m.end():]
    else:
        sys.exit(f"{u} no está en splits.txt: añádelo a mano en su sitio (orden de enlace)")
    SPLITS.write_text(t)
    print(new)


def cmd_fns(a):
    lo, hi, _ = parse_range(a.tu)
    inv = [l.split(",") for l in (ROOT / "docs/scon4/inventory.csv").read_text().splitlines()[1:]]
    for addr, n, z in functions(lo, hi):
        p = [f"{r[3]}@{r[0]}" for r in inv if addr <= int(r[0], 16) < addr + z]
        print(f"{addr:08X} {z:#6x} {n}" + (f"   SCON4: {' '.join(p)}" if p else ""))


def fn_asm_blocks(lo, hi):
    out = []
    for f in sorted((ROOT / "build" / V / "asm").rglob("*.s")):
        src = f.read_text(errors="replace")
        for m in re.finditer(r"^\.fn (\S+),.*?$(.*?)^\.endfn \1", src, re.S | re.M):
            am = re.search(r"/\* ([0-9A-F]{8}) ", m.group(2))
            if am and lo <= int(am.group(1), 16) < hi:
                out.append((int(am.group(1), 16), m.group(1), m.group(0)))
    return sorted(dict((x[0], x) for x in out).values())


def fn_addr(name):
    """dirección de una función según symbols.txt"""
    for l in open(ROOT / "config" / V / "symbols.txt"):
        m = re.match(rf"{re.escape(name)} = \.text:0x([0-9A-F]+);", l)
        if m:
            return int(m.group(1), 16)
    raise KeyError(name)


def cmd_m2c(a):
    lo, hi, name = parse_range(a.tu)
    blocks = fn_asm_blocks(lo, hi)
    tmp = ROOT / "build" / "m2c" / f"{name}.s"
    tmp.parent.mkdir(parents=True, exist_ok=True)
    text = "\n".join(b[2] for b in blocks) + "\n"
    # tablas de salto de los switch (m2c las necesita para seguir los bctr)
    jts = set(re.findall(r"\b(jumptable_[0-9A-F]{8})@", text))
    if jts:
        # RKO (27/09/26 10:15) — T5.22: dtk escribe las entradas como `función+0xNN` y los destinos no llevan etiqueta:
        # se reescriben como `.L_DIRECCIÓN` y la etiqueta se inserta delante de su instrucción (m2c las necesita).
        starts = {b[1]: b[0] for b in blocks} if blocks and len(blocks[0]) > 1 and isinstance(blocks[0][0], int) else {}
        data = ".section .data\n"
        targets = set()
        for f in sorted((ROOT / "build" / V / "asm").rglob("*.s")):
            src = f.read_text(errors="replace")
            for m in re.finditer(r"^\.obj (jumptable_[0-9A-F]{8}),.*?^\.endobj \1", src, re.S | re.M):
                if m.group(1) in jts:
                    def ent(e):
                        fn, off = e.group(1), int(e.group(2), 16)
                        addr = fn_addr(fn) + off
                        targets.add(addr)
                        return f".4byte .L_{addr:08X}"
                    data += re.sub(r"\.4byte (\w+)\+0x([0-9A-F]+)", ent, m.group(0)) + "\n"
        out_lines = []
        have = set(int(x, 16) for x in re.findall(r"^\.L_([0-9A-F]{8}):", text, re.M))
        for l in text.split("\n"):
            mm = re.match(r"/\* ([0-9A-F]{8}) ", l)
            if mm and int(mm.group(1), 16) in targets and int(mm.group(1), 16) not in have:
                out_lines.append(f".L_{mm.group(1)}:")
            out_lines.append(l)
        text = "\n".join(out_lines) + data
    tmp.write_text(text)
    r = run(["python3", "build/tools/m2c/m2c.py", "--target", "ppc-mwcc-c", str(tmp)])
    out = tmp.with_suffix(".c")
    out.write_text(r.stdout + (f"\n/* m2c stderr:\n{r.stderr}\n*/\n" if r.stderr else ""))
    print(f"{len(blocks)} funciones → {out.relative_to(ROOT)}")


def asm_text(name, body, sec_of):
    lines = []
    for l in body.splitlines()[1:]:
        l = re.sub(r"^/\*.*?\*/\s*", "", l).strip()
        if not l or l.startswith(".endfn"):
            continue
        l = re.sub(r"\.L_([0-9A-F]+)", r"lbl_\1", l)

        def sda(m):
            s = sec_of(m.group(1))
            return f"{m.group(1)}({'r2' if s in ('.sdata2', '.sbss2') else 'r13'})"
        l = re.sub(r"(\w+)@sda21\(r0\)", sda, l)
        # `li rX, sym@sda21` (dirección de un dato pequeño) → la rX, sym(r13|r2) (MWCC no acepta el primero)
        l = re.sub(r"li (r\d+), (\w+)@sda21",
                   lambda m: f"la {m.group(1)}, {m.group(2)}({'r2' if sec_of(m.group(2)) in ('.sdata2', '.sbss2') else 'r13'})", l)
        l = l.replace("crclr cr1eq", "crclr 6").replace("crset cr1eq", "crset 6")  # sintaxis de MWCC
        l = re.sub(r"\bqr([0-7])\b", r"\1", l)  # RKO (27/09/26 11:20) — T5.21: psq_l/psq_st: el GQR va por número
        l = re.sub(r"\bbl (\w+?)__F\w+", r"bl \1", l)  # funciones C++: MWCC manglea el nombre corto
        mm = re.match(r"clrlslwi (r\d+), (r\d+), (\d+), (\d+)", l)
        if mm:
            d, s_, b, n = mm.group(1), mm.group(2), int(mm.group(3)), int(mm.group(4))
            l = f"rlwinm {d}, {s_}, {n}, {b - n}, {31 - n}"
        lines.append(l if l.endswith(":") else "    " + l)
    # RKO (27/09/26 13:02) — T5.28: el ensamblador en línea de MWCC convierte «bXX lbl; blr; lbl:» en bNXXlr (una
    # instrucción menos): ese salto se emite con su codificación (opword, bc sobre cr0 a +8).
    enc = {"beq": 0x41820008, "bne": 0x40820008, "blt": 0x41800008, "bge": 0x40800008, "bgt": 0x41810008,
           "ble": 0x40810008}
    for i in range(len(lines) - 2):
        mm = re.match(r"    (beq|bne|blt|bge|bgt|ble) (lbl_\w+)$", lines[i])
        if mm and lines[i + 1] == "    blr" and lines[i + 2] == mm.group(2) + ":":
            lines[i] = f"    opword 0x{enc[mm.group(1)]:08X} /* {mm.group(1)} +8: MWCC lo juntaría con el blr */"
    return lines


def cmd_asm(a):
    S = symbols()
    lo, hi = text_range(a.tu)
    blocks = {n: b for _, n, b in fn_asm_blocks(lo, hi)}
    for fn in a.fns:
        if fn not in blocks:
            sys.exit(f"{fn} no está en el asm de {unit(a.tu)}")
        body = asm_text(fn, blocks[fn], lambda s: S.get(s, ("",))[0])
        refs = sorted(set(re.findall(r"\b((?:lbl|fn)_[0-9A-F]{8}|[A-Za-z_]\w*)\((?:r2|r13)\)", "\n".join(body))))
        print("#if defined(__MWERKS__)")
        print(f"/* NONMATCHING en C: <motivo>. El DOL usa el asm original; el port, el C. */")
        if refs:
            print(f"/* declarar antes (extern con tipo y tamaño reales): {', '.join(refs)} */")
        print(f"asm <firma de {fn}> {{\n    nofralloc")
        print("\n".join(body))
        print("}\n#else\n/* …C del port… */\n#endif\n")


def cmd_asmify(a):
    """RKO (27/09/26 11:07) — T5.24: pasa funciones ya escritas en C a asm original en el DOL sin tocar el C del port:
    la definición `tipo nombre(...) {` … `}` (a columna 0) queda envuelta en
    `#if defined(__MWERKS__)` asm … `#else` C `#endif`. La firma del asm es la del C."""
    S = symbols()
    lo, hi = text_range(a.tu)
    blocks = {n: b for _, n, b in fn_asm_blocks(lo, hi)}
    src = ROOT / "src" / unit(a.tu)
    text = src.read_text()
    for fn in a.fns:
        if fn not in blocks:
            sys.exit(f"{fn} no está en el asm de {unit(a.tu)}")
        m = re.search(rf"^([^\n#/ ][^\n;]*?\b{re.escape(fn)}\([^;{{]*?\)) \{{\n.*?^\}}\n", text, re.S | re.M)
        if not m:
            sys.exit(f"no encuentro la definición C de {fn} en {src}")
        sig = re.sub(r"^static\s+", "", m.group(1))
        body = asm_text(fn, blocks[fn], lambda s: S.get(s, ("",))[0])
        new = (f"#if defined(__MWERKS__)\n/* NONMATCHING en C: {a.why}. El DOL usa el asm original; el port, el C. */\n"
               f"asm {sig} {{\n    nofralloc\n" + "\n".join(body) + "\n}\n#else\n" + m.group(0) + "#endif\n")
        text = text[:m.start()] + new + text[m.end():]
        print(f"{fn}: asm en el DOL")
    src.write_text(text)


def cmd_perm(a):
    src = ROOT / "src" / unit(a.tu)
    base = src.read_text()
    m = re.search(rf"^[^\n;]*\b{re.escape(a.fn.split('__F')[0])}\([^)]*\)\s*{{\n((?:    [^\n]+;\n)+)\n", base, re.M)
    if not m:
        sys.exit("no encuentro el bloque de declaraciones (líneas `    tipo nombre;` seguidas de una línea en blanco)")
    decl = m.group(1).splitlines(keepends=True)
    fixed = [d for d in decl if "=" in d]  # con inicializador: se quedan delante en su orden
    free = [d for d in decl if d not in fixed]
    best = (10 ** 9, None)
    for i, p in enumerate(itertools.permutations(free)):
        if i >= a.max:
            break
        s = base[:m.start(1)] + "".join(fixed + list(p)) + base[m.end(1):]
        src.write_text(s)
        res, err = diff_counts(a.tu, {a.fn})
        n = 10 ** 6 if err or not res else sum(len(v[1]) for v in res.values())
        if n < best[0]:
            best = (n, s)
            print(n, [d.strip() for d in p], flush=True)
        if n == 0:
            break
    src.write_text(best[1] if best[1] else base)
    print(f"mejor: {best[0]} palabras distintas")


def cmd_link(a):
    tus = [unit(t) for t in a.tus]
    for t in tus:
        err = compile_tu(t)
        if err:
            sys.exit(f"{t}: {err}")
    r = run(["python3", "tools/sync_from_objs.py", *tus])
    print(r.stdout.strip().splitlines()[-1] if r.stdout.strip() else r.stderr[-400:])
    run(["python3", "tools/sg4jda_config.py", "--force-active"])
    ok = True
    for v in ("SG4JDA", "G4NJDA"):
        for f in ("main.elf", "main.dol"):
            (ROOT / "build" / v / f).unlink(missing_ok=True)
        run(["python3", "configure.py", "--version", v])
        r = run(["ninja"], timeout=1800)
        line = next((l for l in r.stdout.splitlines() if "main.dol:" in l), None)
        print(line or f"{v}: FALLO\n" + "\n".join(r.stdout.splitlines()[-15:]))
        ok &= bool(line and line.endswith("OK"))
    sys.exit(0 if ok else 1)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    sp = ap.add_subparsers(dest="cmd", required=True)
    p = sp.add_parser("split"); p.add_argument("tu"); p.add_argument("start"); p.add_argument("end"); p.set_defaults(f=cmd_split)
    p = sp.add_parser("fns"); p.add_argument("tu"); p.set_defaults(f=cmd_fns)
    p = sp.add_parser("m2c"); p.add_argument("tu"); p.set_defaults(f=cmd_m2c)
    p = sp.add_parser("diff"); p.add_argument("tu"); p.add_argument("fns", nargs="*"); p.add_argument("-v", action="store_true")
    p.set_defaults(f=cmd_diff)
    p = sp.add_parser("asm"); p.add_argument("tu"); p.add_argument("fns", nargs="+"); p.set_defaults(f=cmd_asm)
    p = sp.add_parser("asmify"); p.add_argument("tu"); p.add_argument("fns", nargs="+")
    p.add_argument("--why", default="diferencias de registros/estructura tras el tope de 15 min"); p.set_defaults(f=cmd_asmify)
    p = sp.add_parser("perm"); p.add_argument("tu"); p.add_argument("fn"); p.add_argument("--max", type=int, default=720)
    p.set_defaults(f=cmd_perm)
    p = sp.add_parser("link"); p.add_argument("tus", nargs="+"); p.set_defaults(f=cmd_link)
    a = ap.parse_args()
    a.f(a)


if __name__ == "__main__":
    main()
