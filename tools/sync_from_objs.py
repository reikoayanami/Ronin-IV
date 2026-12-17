#!/usr/bin/env python3
# RKO (26/09/26 13:10) — Sincroniza symbols.txt/splits.txt con los objetos compilados de TU que casan (v2).
# Fases: 1) análisis sin escribir (código por alineamiento, datos por relocs/nombre/contenido/secciones enteras);
# 2) validación de externos (nombre real sobre otro nombre real ⇒ la TU no casa de verdad y se excluye);
# 3) aplicación solo con las TU válidas (+ símbolos pad_ para el relleno a 4). Lista válida → build/sync_good.txt.
# Tiene en cuenta el dead stripping del linker (el .o puede traer funciones/datos que el DOL no conserva):
#  1) .text/.init: alineamiento secuencial de las funciones del .o dentro del rango de la TU en splits.txt;
#     una función se coloca si sus bytes coinciden con el DOL en el cursor (palabras con reloc: solo opcode),
#     si no, se considera eliminada. El cursor debe acabar en el final del rango.
#  2) datos: cada objeto que sobrevive está referenciado; su dirección sale de las instrucciones ya colocadas
#     (R_PPC_EMB_SDA21, pares ADDR16_HA/LO) o de punteros ADDR32 en datos ya colocados (varias pasadas).
#  3) renombra en symbols.txt (nombre, tipo, scope) y añade a la TU los rangos de datos en splits.txt.
# Uso: tools/sync_from_objs.py [--version G4NJDA] [--dry-run] TU [TU…]
import argparse
import collections
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SECS = (".text", ".init", ".data", ".rodata", ".sdata", ".sdata2", ".bss", ".sbss", ".sbss2", ".ctors", ".dtors")
CODE = (".text", ".init")
SYM_RE = re.compile(r"^(\S+) = (\.\w+):0x([0-9A-F]+);(.*)$")
SDA_BASE, SDA2_BASE = 0x8027E920, 0x8027FCA0


class Dol:
    def __init__(self, ver):
        self.d = (ROOT / f"orig/{ver}/sys/main.dol").read_bytes()
        self.offs = struct.unpack_from(">18I", self.d, 0); self.va = struct.unpack_from(">18I", self.d, 0x48)
        self.sz = struct.unpack_from(">18I", self.d, 0x90)

    def read(self, a, n):
        for o, s, z in zip(self.offs, self.va, self.sz):
            if z and s <= a and a + n <= s + z:
                return self.d[o + a - s:o + a - s + n]
        return None

    def u32(self, a):
        b = self.read(a, 4); return None if b is None else int.from_bytes(b, "big")

    def u16(self, a):
        b = self.read(a, 2); return None if b is None else int.from_bytes(b, "big")


class Obj:
    def __init__(self, path):
        d = self.d = path.read_bytes()
        shoff = struct.unpack_from(">I", d, 0x20)[0]; shnum, shstrndx = struct.unpack_from(">HH", d, 0x30)
        sh = [struct.unpack_from(">10I", d, shoff + i * 40) for i in range(shnum)]
        nm = lambda sec, off: d[sh[sec][4] + off:d.index(b"\0", sh[sec][4] + off)].decode()
        names = [nm(shstrndx, s[0]) for s in sh]
        self.secs = {i: (names[i], sh[i][5], sh[i][4], sh[i][1] == 8) for i in range(shnum)
                     if names[i] in SECS and sh[i][5]}                    # idx → (nombre, tamaño, offset, nobits)
        symtab = next(i for i, s in enumerate(sh) if s[1] == 2)
        self.sym = {}
        for k in range(1, sh[symtab][5] // 16):
            st_name, value, size, info, other, shndx = struct.unpack_from(">IIIBBH", d, sh[symtab][4] + k * 16)
            self.sym[k] = dict(name=nm(sh[symtab][6], st_name) if st_name else "", value=value, size=size,
                               typ=info & 0xF, bind=info >> 4, shndx=shndx)
        self.relocs = collections.defaultdict(list)                        # sección → [(off, tipo, símbolo, addend)]
        for s in sh:
            if s[1] == 4 and s[7] in self.secs:
                for r in range(s[5] // 12):
                    off, info, addend = struct.unpack_from(">IIi", d, s[4] + r * 12)
                    self.relocs[s[7]].append((off, info & 0xFF, info >> 8, addend))

    def content(self, shndx, off, n):
        name, size, fo, nobits = self.secs[shndx]
        return None if nobits else self.d[fo + off:fo + off + n]

    def objects(self, shndx):
        """Símbolos con tamaño (funciones/objetos, incluidos locales @…) de una sección, en orden."""
        return sorted((s["value"], s["size"], k) for k, s in self.sym.items()
                      if s["shndx"] == shndx and s["size"] and s["typ"] in (1, 2))


def masked_equal(a, b, reloc_offs):
    if a is None or b is None or len(a) != len(b):
        return False
    for k in range(0, len(a), 4):
        if k in reloc_offs:
            if a[k] >> 2 != b[k] >> 2: return False
        elif a[k:k + 4] != b[k:k + 4]:
            return False
    return True


def masked_equal_bytes(a, b, reloc_offs):
    """Como masked_equal pero admite tamaños no múltiplos de 4 (datos)."""
    if a is None or b is None or len(a) != len(b):
        return False
    compared = 0
    for k in range(0, len(a), 4):
        if k in reloc_offs: continue
        if a[k:k + 4] != b[k:k + 4]: return False
        compared += 1
    return compared > 0                                   # solo punteros (tablas de salto): no es prueba


def place_code(obj, dol, shndx, start):
    """Alineamiento secuencial de funciones desde `start`; devuelve ({sym_idx: dirección}, cursor final)."""
    relo = obj.relocs.get(shndx, [])
    placed, cur = {}, start
    for value, size, k in obj.objects(shndx):
        rel = {(o - value) & ~3 for o, t, s, a in relo if value <= o < value + size}
        if masked_equal(obj.content(shndx, value, size), dol.read(cur, size), rel):
            placed[k] = cur
            cur += size
            while cur % 4: cur += 1
    return placed, cur


def locate_data(obj, dol, addr, externs, conflicts):
    """Completa `addr` con los objetos de datos referenciados desde lo ya colocado."""
    sec_base = {}
    for _ in range(8):
        grew = False
        for isec, rl in obj.relocs.items():
            ha = {}
            placed = sorted((obj.sym[k]["value"], obj.sym[k]["value"] + obj.sym[k]["size"], k)
                            for k in addr if obj.sym[k]["shndx"] == isec)
            for off, typ, si, addend in sorted(rl):
                s = obj.sym.get(si)
                host = next((k for lo, hi, k in placed if lo <= off < hi), None)
                if not s or host is None:
                    continue
                pc = addr[host] + off - obj.sym[host]["value"]
                if typ == 109:                                         # R_PPC_EMB_SDA21
                    w = dol.u32(pc & ~3)
                    ra, imm = (w >> 16) & 31, w & 0xFFFF
                    imm -= 0x10000 if imm & 0x8000 else 0
                    base = {13: SDA_BASE, 2: SDA2_BASE, 0: 0}.get(ra)
                    if base is None: continue
                    target = base + imm
                elif typ == 10:                                        # R_PPC_REL24 (b/bl)
                    w = dol.u32(pc & ~3)
                    if w is None or w >> 26 != 18: continue            # no es b/bl en el DOL
                    li = w & 0x03FFFFFC
                    li -= 0x04000000 if li & 0x02000000 else 0
                    target = (pc & ~3) + li
                elif typ == 1:                                         # R_PPC_ADDR32
                    target = dol.u32(pc)
                elif typ == 6:                                         # R_PPC_ADDR16_HA
                    ha[(si, addend)] = dol.u16(pc); continue
                elif typ == 4 and (si, addend) in ha:                  # R_PPC_ADDR16_LO
                    lo16 = dol.u16(pc); lo16 -= 0x10000 if lo16 & 0x8000 else 0
                    target = (ha[(si, addend)] << 16) + lo16
                else:
                    continue
                if target is None or not (0x80000000 <= target < 0x81800000):
                    continue                                   # decodificación inválida (no es RAM de GC)
                if s["shndx"] == 0 and s["name"] and typ in (109, 4, 1, 10):
                    externs.setdefault(s["name"], set()).add(target - addend)
                if s["shndx"] not in obj.secs:
                    continue
                off_in_sec = s["value"] + addend
                if s["typ"] in (1, 2) and s["size"]:
                    k, a = si, target - addend
                else:                                                  # símbolo de sección / sin tamaño
                    # base de sección + desplazamiento en la instrucción: la sección se conservó entera
                    sb = target - off_in_sec
                    if sec_base.setdefault(s["shndx"], sb) != sb:
                        conflicts.add((f"base de {obj.secs[s['shndx']][0]}", sec_base[s["shndx"]], sb))
                    cand = [(v, sz, kk) for v, sz, kk in obj.objects(s["shndx"]) if v <= off_in_sec < v + sz]
                    if not cand: continue
                    v, sz, k = cand[0]
                    a = target - (off_in_sec - v)
                if k not in addr:
                    addr[k] = a; grew = True
                elif addr[k] != a:
                    conflicts.add((obj.sym[k]["name"] or f"@{obj.sym[k]['value']:X}", addr[k], a))
        for shndx, sb in sec_base.items():                            # sección entera conservada
            for v, sz, k in obj.objects(shndx):
                if k not in addr:
                    addr[k] = sb + v; grew = True
        if not grew:
            break


def analyze(unit, args, dol, splits, by_name, pre_externs):
    """Fase 1 (sin escribir): colocación de código/datos de una TU. Devuelve dict o (None, motivo)."""
    obj = Obj(ROOT / "build" / args.version / "src" / (re.sub(r"\.(c|cpp|C|o)$", "", unit) + ".o"))
    blk = re.search(rf"^{re.escape(unit)}:[^\n]*\n((?:\t[^\n]*\n)*)", splits, re.M)
    ranges = {m.group(1): (int(m.group(2), 16), int(m.group(3), 16))
              for m in re.finditer(r"\t(\.\w+)\s+start:0x([0-9A-F]+) end:0x([0-9A-F]+)", blk.group(1))}
    addr = {}
    for shndx, (sname, size, fo, nobits) in obj.secs.items():
        if sname in CODE:
            lo, hi = ranges[sname]
            placed, cur = place_code(obj, dol, shndx, lo)
            if cur != hi:
                return None, f"{sname}: el alineamiento acaba en 0x{cur:08X}, la TU en 0x{hi:08X}"
            addr.update(placed)
    conflicts, externs = set(), {}
    locate_data(obj, dol, addr, externs, conflicts)
    for shndx, (sname, size, fo, nobits) in obj.secs.items():          # por nombre
        if sname in CODE: continue
        for v, sz, k in obj.objects(shndx):
            nm_ = obj.sym[k]["name"]
            if k in addr or not nm_ or nm_.startswith("@"): continue
            cands = set(pre_externs.get(nm_, ())) | {a for sec, a in by_name.get(nm_, []) if sec == sname}
            if len(cands) == 1:
                addr[k] = cands.pop()
    for shndx, (sname, size, fo, nobits) in obj.secs.items():          # relleno de huecos por contenido
        if sname in CODE or nobits: continue
        objs = obj.objects(shndx)
        relo = {o for o, *_ in obj.relocs.get(shndx, [])}
        for _ in range(3):
            for i, (v, sz, k) in enumerate(objs):
                if k in addr: continue
                prev = next(((vv, ss, kk) for vv, ss, kk in reversed(objs[:i]) if kk in addr), None)
                if prev is None: continue
                cur = addr[prev[2]] + prev[1]
                align = 1 << (min(3, (v & -v).bit_length() - 1)) if v else 4
                while cur % max(align, 1): cur += 1
                rel = {(o - v) & ~3 for o in relo if v <= o < v + sz}
                used = {addr[kk] for vv, ss, kk in objs if kk in addr}
                if cur not in used and masked_equal_bytes(obj.content(shndx, v, sz), dol.read(cur, sz), rel):
                    addr[k] = cur
    seen_at = {}
    for k, a in addr.items():
        s = obj.sym[k]
        if s["size"] and s["typ"] in (1, 2):
            key = (s["shndx"], a)
            if key in seen_at and seen_at[key] != k:
                conflicts.add((f"{obj.sym[seen_at[key]]['name']}/{s['name']}", a, a))
            seen_at[key] = k
    if conflicts:
        n, a1, a2 = sorted(conflicts)[0]
        return None, f"{len(conflicts)} referencia(s) incoherente(s), p.ej. {n} en 0x{a1:08X} y 0x{a2:08X}"
    rng, pads, missing = [], [], []
    for shndx, (sname, size, fo, nobits) in obj.secs.items():
        if sname in CODE: continue
        objs = obj.objects(shndx)
        pts = [(addr[k], addr[k] + obj.sym[k]["size"]) for v, sz, k in objs if k in addr]
        if pts:
            last = max(p[1] for p in pts)
            rng.append((sname, min(p[0] for p in pts), (last + 3) & ~3))
            if last % 4 and not nobits:                              # relleno hasta 4: símbolo explícito
                pads.append((sname, last, ((last + 3) & ~3) - last))
        miss = [obj.sym[k]["name"] or f"@{v:X}" for v, sz, k in objs if k not in addr]
        if miss:
            missing.append(f"{sname}: {len(miss)} sin ubicar (¿eliminados?): {', '.join(miss[:4])}")
    syms = []
    for k, a in addr.items():
        s = obj.sym[k]
        if not s["name"]: continue
        syms.append((s["name"], obj.secs[s["shndx"]][0], a, s["size"], "function" if s["typ"] == 2 else "object",
                     {0: "local", 1: "global", 2: "weak"}.get(s["bind"], "local")))
    return dict(syms=syms, ranges=rng, externs={n: set(v) for n, v in externs.items()}, missing=missing,
                pads=pads), None


GENERIC = re.compile(r"(lbl|fn|jumptable|gap)_[0-9A-F]+(_\w+)?$")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--version", default="G4NJDA"); ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("-v", "--verbose", action="store_true"); ap.add_argument("units", nargs="+")
    args = ap.parse_args()
    cfg = ROOT / "config" / args.version
    dol = Dol(args.version)
    splits = (cfg / "splits.txt").read_text()
    lines = (cfg / "symbols.txt").read_text().splitlines()
    by_name, name_at = collections.defaultdict(list), collections.defaultdict(list)
    for l in lines:
        m = SYM_RE.match(l)
        if m:
            by_name[m.group(1)].append((m.group(2), int(m.group(3), 16)))
            name_at[int(m.group(3), 16)].append((m.group(1), "type:label" in m.group(4)))
    # fase 1: análisis (dos pasadas: la primera solo reúne externos para la colocación por nombre)
    pre_externs = {}
    for unit in args.units:
        r, why = analyze(unit, args, dol, splits, by_name, {})
        if r:
            for n, v in r["externs"].items(): pre_externs.setdefault(n, set()).update(v)
    results, report = {}, []
    for unit in args.units:
        r, why = analyze(unit, args, dol, splits, by_name, pre_externs)
        if r: results[unit] = r
        else: report.append(f"✗ {unit}: {why}")
    # fase 2: validación de externos contra symbols.txt (y entre TU)
    while True:
        ext = collections.defaultdict(lambda: collections.defaultdict(set))   # nombre → dir → {TU}
        defined = {}                                                         # nombre → dir definida por una TU buena
        for unit, r in results.items():
            for n, sec, a, *_ in r["syms"]:
                if not n.startswith("@") and _[-1] != "local": defined.setdefault(n, a)
            for n, addrs in r["externs"].items():
                for a in addrs: ext[n][a].add(unit)
        bad = {}
        for n, per in ext.items():
            if len(per) > 1:
                for a, us in per.items():
                    for u in us: bad[u] = f"externo {n} en varias direcciones {sorted(hex(x) for x in per)}"
                continue
            (a, us), = per.items()
            if n in defined and defined[n] != a:
                for u in us: bad[u] = f"externo {n} en 0x{a:08X} pero otra TU lo define en 0x{defined[n]:08X}"
                continue
            here = name_at.get(a, [])
            real = [nm for nm, is_label in here if not is_label]         # las etiquetas no cuentan
            # misma dirección y mismo nombre (aunque sea etiqueta, p.ej. _dtors del linker) ⇒ coherente
            if not real or n in real or n in (nm for nm, _l in here) or any(GENERIC.match(nm) for nm in real):
                continue
            for u in us: bad[u] = f"externo {n} cae en 0x{a:08X}, que ya se llama {real[0]}"
        if not bad:
            break
        for u, why in bad.items():
            if u in results:
                report.append(f"✗ {u}: {why} → NO casa de verdad"); results.pop(u)
    # fase 3: aplicar
    at = {}
    for i, l in enumerate(lines):
        m = SYM_RE.match(l)
        if m: at.setdefault((m.group(2), int(m.group(3), 16)), i)
    placed_at, placed_names, total = set(), set(), 0
    def put(name, sec, a, size, kind, bind, keep_size=False):
        nonlocal total
        placed_at.add((sec, a)); placed_names.add(name)
        new = f"{name} = {sec}:0x{a:08X}; // type:{kind}" + (f" size:0x{size:X}" if size else "") + f" scope:{bind}"
        i = at.get((sec, a))
        if i is None:
            lines.append(new); at[(sec, a)] = len(lines) - 1; total += 1; return
        m = SYM_RE.match(lines[i])
        rest = re.sub(r"\s*scope:\w+", "", m.group(4))
        if not keep_size:
            rest = re.sub(r"type:\w+", f"type:{kind}", rest)
            if size:
                rest = re.sub(r"size:0x[0-9A-Fa-f]+", f"size:0x{size:X}", rest) if "size:0x" in rest \
                    else rest.replace(f"type:{kind}", f"type:{kind} size:0x{size:X}")
        nl = f"{name} = {sec}:0x{a:08X};{rest} scope:{bind}"
        if nl != lines[i]:
            lines[i] = nl; total += 1
    ext_all = {}
    for unit, r in results.items():
        for s in r["syms"]: put(*s)
        for sec, a, n in r["pads"]:
            put(f"pad_{a:08X}", sec, a, n, "object", "local")
        for n, addrs in r["externs"].items(): ext_all.setdefault(n, set()).update(addrs)
    for n, addrs in ext_all.items():                  # externos validados: nombre real, scope global
        a = next(iter(addrs))
        if n in placed_names: continue
        i = next((i for (sec, aa), i in at.items() if aa == a and "type:label" not in lines[i]), None)
        if i is None:
            report.append(f"? externo {n} @0x{a:08X} sin símbolo en symbols.txt"); continue
        m = SYM_RE.match(lines[i])
        put(n, m.group(2), a, 0, "function" if "type:function" in m.group(4) else "object", "global", keep_size=True)
    # limpieza: símbolos antiguos dentro de objetos colocados o de rangos asignados; duplicados de nombre
    spans = collections.defaultdict(list)
    for l in lines:
        m = SYM_RE.match(l)
        if m and (m.group(2), int(m.group(3), 16)) in placed_at:
            sz = re.search(r"size:0x([0-9A-Fa-f]+)", m.group(4))
            if sz and int(sz.group(1), 16) > 1:
                a = int(m.group(3), 16); spans[m.group(2)].append((a, a + int(sz.group(1), 16)))
    for r in results.values():
        for sec, lo, hi in r["ranges"]: spans[sec].append((lo - 1, hi))
    inside = lambda sec, a: any(lo < a < hi for lo, hi in spans.get(sec, []))
    out, dropped = [], 0
    for l in lines:
        m = SYM_RE.match(l)
        if m and (m.group(2), int(m.group(3), 16)) not in placed_at:
            sec, a = m.group(2), int(m.group(3), 16)
            if inside(sec, a) or m.group(1) in placed_names:
                dropped += 1; continue
            sz = re.search(r"size:0x([0-9A-Fa-f]+)", m.group(4))
            if sz and GENERIC.match(m.group(1)):
                end = a + int(sz.group(1), 16)
                cut = min((lo + 1 for lo, hi in spans.get(sec, []) if a < lo + 1 < end), default=None)
                if cut is not None: l = l.replace(sz.group(0), f"size:0x{cut - a:X}")
        out.append(l)
    lines = out
    for unit, r in results.items():
        m = re.search(rf"^{re.escape(unit)}:[^\n]*\n((?:\t[^\n]*\n)*)", splits, re.M)
        extra = "".join(f"\t{s:<11} start:0x{a:08X} end:0x{b:08X}\n" for s, a, b in r["ranges"]
                        if f"\t{s:<11} start:0x{a:08X}" not in m.group(1))
        splits = splits[:m.end()] + extra + splits[m.end():]
    good = sorted(results)
    (ROOT / "build/sync_good.txt").write_text("\n".join(good) + "\n")
    print(f"TU={len(args.units)} (casan de verdad: {len(good)}) símbolos actualizados={total} "
          f"rangos de datos={sum(len(r['ranges']) for r in results.values())} absorbidos={dropped}")
    for x in report: print(" ", x)
    if args.verbose:
        for u, r in results.items():
            for mm in r["missing"]: print(f"  · {u} {mm}")
    if not args.dry_run:
        (cfg / "symbols.txt").write_text("\n".join(lines) + "\n")
        (cfg / "splits.txt").write_text(splits)
    return 0


if __name__ == "__main__":
    sys.exit(main())
