#!/usr/bin/env python3
# RKO (29/10/26 08:50) — T5.76 (A): ¿qué guiones .seq usan un grupo/subopcode de la VM (o un evento del 0x2A/00) y con qué
# operandos? Generaliza build/t575/rev/bb64/scan2a.py (revisor de T5.75). Recorre los .seq de fpack/seq*.fpk (descomprimidos con
# tools/fpk_ref.lzs) y los .seq sueltos de la FST (SCON4 sustituye guiones de personaje sin tocar el .fpk) de una o las dos ISO.
# HEURÍSTICO: no desensambla. Toma como instrucción toda palabra alineada a 4 cuyo byte alto es el grupo (y el siguiente el
# subopcode); en datos, tablas o literales puede haber falsos positivos (p. ej. un float 0x2A00…), y se cuentan las palabras de
# operando como si fueran instrucciones. Sirve para responder «¿lo usa algún guion?» y «¿qué valores toma este operando?»;
# lo que salga se mira a mano.
# Uso:
#   tools/seq_scan.py --grupo 0x2A --sub 0x00 --evento 0x3D [--hist 4]        (lo de scan2a.py: pc[0..5] tras el evento)
#   tools/seq_scan.py --grupo 0x61 --sub 0x2D [--ops 4] [--hist 0] [--iso SG4JDA]
#   tools/seq_scan.py --grupo 0x61 --resumen                                    (todos los subopcodes: cuántas veces y dónde)
#   --iso G4NJDA | SG4JDA | ambas (por defecto) | RUTA de una ISO
#   --evento IDX: como scan2a, la palabra de evento es una de las 3 siguientes con (w & 0xFFFF) == IDX y (w >> 16) < 0x100; los
#                 operandos (pc[0..]) son las palabras que la siguen. Sin --evento, los operandos son las palabras tras la
#                 instrucción.
#   --ops N (6): palabras de operando que se imprimen;  --hist K: histograma de pc[K] (por defecto 4 con --evento, 0 sin él)
#   --resumen: sin líneas por aparición; cuántas por fichero y por subopcode.  --todos-fpk: todos los .fpk, no solo seq*.fpk.
# Código de salida: 0 si hay alguna aparición, 1 si no (como grep).
# Ejecutar con tools/aislar.sh -m 4G (lee las ISO enteras: ~1,4 GB cada una, por partes). Solo lectura.
import argparse, collections, os, struct, sys
sys.dont_write_bytecode = True
R = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
sys.path.insert(0, os.path.join(R, 'tools'))
from fpk_ref import lzs  # noqa: E402

ISOS = {'G4NJDA': 'orig/G4NJDA/G4NJDA.iso', 'SG4JDA': 'orig/SG4JDA/SG4JDA.iso'}


def fst(f):
    """[(ruta, offset, tamaño)] de los ficheros de la FST, en su orden."""
    f.seek(0x424); off, fsz = struct.unpack(">II", f.read(8)); f.seek(off); F = f.read(fsz)
    n = struct.unpack_from(">I", F, 8)[0]; strs = n * 12; ends = []; out = []
    for i in range(1, n):
        w, a, b = struct.unpack_from(">III", F, i * 12)
        while ends and i >= ends[-1][0]: ends.pop()
        nm = F[strs + (w & 0xFFFFFF):F.index(b"\0", strs + (w & 0xFFFFFF))].decode("latin1")
        path = "/".join([e[1] for e in ends] + [nm])
        if w >> 24 & 1: ends.append((b, nm))
        else: out.append((path, a, b))
    return out


def fpk_entries(f, a, b):
    """[(nombre, datos)] de un .fpk (descomprimidos); los que fallen se saltan, como en scan2a."""
    f.seek(a); pk = f.read(b)
    try: count, table = struct.unpack_from(">II", pk, 4)
    except struct.error: return []
    out = []
    for k in range(count):
        try: nm, o, cs, sz = struct.unpack_from(">16s4xIII", pk, table + k * 32)
        except struct.error: break
        nm = nm.split(b"\0")[0].decode(errors='replace')
        try: d = pk[o:o + cs] if cs == sz else lzs(pk[o:o + cs], sz)
        except Exception: continue
        out.append((nm, d))
    return out


def buscar(d, a):
    """Apariciones en un .seq: [(i, palabra, evento|None, pc[])]."""
    W = [struct.unpack_from('>I', d, k)[0] for k in range(0, len(d) - 3, 4)]
    out = []
    for i, w in enumerate(W):
        if w >> 24 != a.grupo or (a.sub is not None and (w >> 16) & 0xFF != a.sub): continue
        if a.evento is None:
            out.append((i, w, None, W[i + 1:i + 1 + a.ops])); continue
        for j in range(i + 1, min(i + 4, len(W))):
            if W[j] & 0xFFFF == a.evento and W[j] >> 16 < 0x100:
                out.append((i, w, W[j], W[j + 1:j + 1 + a.ops])); break
    return out


def etiqueta(a):
    s = f'0x{a.grupo:02X}' + ('' if a.sub is None else f'/{a.sub:02X}')
    return s + (f' con índice {a.evento:#x}' if a.evento is not None else '')


def escanear(iso, nombre, a):
    tot = 0; hist = collections.Counter(); porsub = collections.Counter(); porfich = collections.Counter()
    tot2 = 0; hist2 = collections.Counter(); nf = 0
    K = a.hist

    def fila(pref, i, w, ev, pc):
        if a.resumen: return
        evs = f' ev={ev:08X}' if ev is not None else ''
        print(f"{pref} +{4*i:05X} op={w:08X}{evs} pc[0..{a.ops - 1}]={' '.join(f'{x:08X}' for x in pc)}")

    with open(iso, 'rb') as f:
        files = fst(f)
        fpks = [x for x in files if x[0].lower().endswith('.fpk')
                and (a.todos_fpk or (x[0].lower().startswith('fpack/seq')))]
        for path, off, ln in fpks:
            for nm, d in fpk_entries(f, off, ln):
                if not nm.endswith('.seq'): continue
                for i, w, ev, pc in buscar(d, a):
                    tot += 1; hist[pc[K] if len(pc) > K else None] += 1
                    porsub[(w >> 16) & 0xFF] += 1; porfich[f'{path} {nm}'] += 1
                    fila(f'{path} {nm}', i, w, ev, pc)
        hs = "-" if a.resumen and a.sub is None else dict(hist)   # con todos los subopcodes el histograma no dice nada
        print(f"# {nombre}: {tot} {etiqueta(a)}; pc[{K}]: {hs}")
        for path, off, ln in files:
            if not path.lower().endswith('.seq'): continue
            f.seek(off); d = f.read(ln); nf += 1
            for i, w, ev, pc in buscar(d, a):
                tot2 += 1; hist2[pc[K] if len(pc) > K else None] += 1
                porsub[(w >> 16) & 0xFF] += 1; porfich[f'suelto {path}'] += 1
                fila(f'suelto {path}', i, w, ev, pc)
        hs = "-" if a.resumen and a.sub is None else dict(hist2)
        print(f"# sueltos: {nf} .seq; {tot2} {etiqueta(a)}; pc[{K}]: {hs}")
    if a.resumen:
        if a.sub is None:
            print('# por subopcode: ' + ', '.join(f'{s:02X}={n}' for s, n in sorted(porsub.items())))
        print(f'# ficheros: {len(porfich)}')
        for k, n in sorted(porfich.items(), key=lambda x: (-x[1], x[0])): print(f'{n:6d}  {k}')
    return tot + tot2


def main():
    ap = argparse.ArgumentParser(description='Qué .seq usan un grupo/subopcode de la VM y con qué operandos (heurístico).')
    ap.add_argument('--iso', default='ambas', help='G4NJDA, SG4JDA, ambas o la ruta de una ISO')
    ap.add_argument('--grupo', type=lambda x: int(x, 0), required=True)
    ap.add_argument('--sub', type=lambda x: int(x, 0))
    ap.add_argument('--evento', type=lambda x: int(x, 0))
    ap.add_argument('--ops', type=int, default=6)
    ap.add_argument('--hist', type=int)
    ap.add_argument('--resumen', action='store_true')
    ap.add_argument('--todos-fpk', action='store_true')
    a = ap.parse_args()
    if a.hist is None: a.hist = 4 if a.evento is not None else 0
    if a.hist >= a.ops: ap.error('--hist debe ser menor que --ops')
    isos = ['G4NJDA', 'SG4JDA'] if a.iso == 'ambas' else [a.iso]
    total = 0
    for v in isos:
        rel = ISOS.get(v, v)
        p = rel if os.path.isabs(rel) else os.path.join(R, rel)
        if not os.path.exists(p): print(f'# falta la ISO {p}', file=sys.stderr); continue
        total += escanear(p, rel, a)
    return 0 if total else 1


if __name__ == '__main__':
    sys.exit(main())
