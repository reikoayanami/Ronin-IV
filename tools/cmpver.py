#!/usr/bin/env python3
# RKO (29/10/26 08:36) — T5.76 (A): ¿la función es igual en G4NJDA y en SG4JDA? Junta build/t575/rev/versiones/cmpver.py (código)
# y cmpdata.py (datos que referencia), del revisor de T5.75. SCON4 parchea en el sitio (mismas direcciones), así que se comparan
# los bytes de [addr, addr+size) en los dos main.dol, se listan las palabras distintas (G4/SG4) y las filas de
# docs/scon4/inventory.csv que caen dentro. Con --datos, además, los datos (.sdata2/.sdata/.data/.rodata) que referencia la
# función en el asm de dtk de G4NJDA y si sus bytes cambian en SG4JDA (.bss/.sbss no tienen bytes en el DOL).
# Para qué: antes de portar, saber si el C del port tiene que distinguir las versiones (ppcdiff solo compara contra G4NJDA).
# Uso:
#   tools/cmpver.py FN…                    nombres de G4NJDA (symbols.txt) o direcciones (0x8011BB64 / 8011BB64; vale una
#                                          dirección de dentro de la función)
#   tools/cmpver.py -f LISTA [FN…]          LISTA: una función por línea, o un TSV (se toma la 1.ª columna que sea un nombre
#                                          o dirección conocidos; si no, la 2.ª); las líneas con # se saltan
#   tools/cmpver.py --datos FN…             añade la línea de datos de cada función (formato de cmpdata.py)
#   tools/cmpver.py --tsv [--datos] FN…     una fila por función: nombre, dirección, tamaño, sg4, código, palabras, inventario,
#                                          datos, datos_distintos (para el inventario de T5.76)
# Solo lectura. Lee orig/{G4NJDA,SG4JDA}/sys/main.dol, config/*/symbols.txt, docs/scon4/inventory.csv y build/G4NJDA/asm.
import argparse, bisect, glob, json, os, re, struct, sys

R = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))


def dol(p, bss_none=False):
    """Lector de direcciones de un DOL: rd(addr, n) → bytes (o None / ValueError fuera de las secciones con bytes)."""
    b = open(p, 'rb').read()
    offs = struct.unpack('>18I', b[0:72]); addrs = struct.unpack('>18I', b[72:144]); sizes = struct.unpack('>18I', b[144:216])
    secs = [(a, s, o) for o, a, s in zip(offs, addrs, sizes) if s]

    def rd(addr, n):
        for a, s, o in secs:
            if a <= addr and addr + n <= a + s: return b[o + addr - a: o + addr - a + n]
        if bss_none: return None
        raise ValueError(hex(addr))
    return rd


def funcs_de(v):
    """nombre → (dirección, tamaño) de las funciones de .text de symbols.txt de la versión v."""
    d = {}
    for l in open(f'{R}/config/{v}/symbols.txt'):
        m = re.match(r'(\S+) = \.text:0x([0-9A-F]+); // type:function size:0x([0-9A-F]+)', l)
        if m: d[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
    return d


def simbolos_g4():
    """nombre → (sección, dirección, tamaño) de todos los símbolos con tamaño de G4NJDA (para los datos)."""
    d = {}
    for l in open(f'{R}/config/G4NJDA/symbols.txt'):
        m = re.match(r'(\S+) = (\.\w+):0x([0-9A-F]+); // (?:type:\w+ )?size:0x([0-9A-F]+)', l)
        if m: d[m.group(1)] = (m.group(2), int(m.group(3), 16), int(m.group(4), 16))
    return d


def asm_g4():
    """nombre → cuerpo del asm de dtk. Primero las unidades vigentes (config.json); luego el resto del árbol (setdefault)."""
    base = f'{R}/build/G4NJDA'
    files = []
    try:
        for u in json.load(open(f'{base}/config.json'))['units']:
            p = f"{base}/asm/{re.sub(r'[.](c|cpp|cp|C|o|s)$', '', u['name'])}.s"
            if os.path.exists(p): files.append(p)
    except (OSError, ValueError, KeyError):
        pass
    files += [f for f in sorted(glob.glob(f'{base}/asm/**/*.s', recursive=True)) if f not in set(files)]
    src = {}
    for f in files:
        t = open(f, errors='replace').read()
        for m in re.finditer(r'^\.fn (\S+),.*?$(.*?)^\.endfn \1', t, re.S | re.M): src.setdefault(m.group(1), m.group(2))
    return src


def resolver(q, fn4, starts, byaddr):
    """Nombre o dirección → nombre de G4NJDA (o None)."""
    q = q.strip()
    if q in fn4: return q
    m = re.fullmatch(r'(?:0x|fn_|func_|lbl_)?([0-9A-Fa-f]{8})', q)   # fn_X del asm de dtk aunque symbols.txt la renombre
    if m:
        a = int(m.group(1), 16)
        i = bisect.bisect_right(starts, a) - 1
        if i >= 0:
            n = byaddr[starts[i]]
            if starts[i] <= a < starts[i] + fn4[n][1]: return n
    return None


def leer_lista(path, fn4, starts, byaddr):
    out = []
    for l in open(path, errors='replace'):
        if not l.strip() or l.lstrip().startswith('#'): continue
        cols = l.rstrip('\n').split('\t') if '\t' in l else l.split()
        for c in cols[:2]:
            n = resolver(c, fn4, starts, byaddr)
            if n: out.append(n); break
        else:
            print(f'aviso: {path}: sin función reconocible en «{l.strip()[:60]}»', file=sys.stderr)
    return out


def main():
    ap = argparse.ArgumentParser(description='Compara el código (y con --datos, los datos) de funciones entre G4NJDA y SG4JDA.')
    ap.add_argument('funcs', nargs='*', help='nombres o direcciones de G4NJDA')
    ap.add_argument('-f', dest='lista', action='append', default=[], help='fichero con funciones (una por línea o TSV)')
    ap.add_argument('--datos', action='store_true', help='comparar también los datos que referencia cada función')
    ap.add_argument('--tsv', action='store_true', help='una fila TSV por función')
    a = ap.parse_args()
    fn4, fns = funcs_de('G4NJDA'), funcs_de('SG4JDA')
    byaddr = {v[0]: k for k, v in fn4.items()}
    starts = sorted(byaddr)
    lista = []
    for p in a.lista: lista += leer_lista(p, fn4, starts, byaddr)
    for q in a.funcs:
        n = resolver(q, fn4, starts, byaddr)
        if n is None: print(f'aviso: {q}: no es una función de G4NJDA', file=sys.stderr)
        else: lista.append(n)
    if not lista: ap.error('ninguna función')
    g4 = dol(f'{R}/orig/G4NJDA/sys/main.dol'); sg = dol(f'{R}/orig/SG4JDA/sys/main.dol')
    inv = [l.rstrip('\n').split(',') for l in open(f'{R}/docs/scon4/inventory.csv').read().splitlines()[1:]]
    if a.datos:
        g4b = dol(f'{R}/orig/G4NJDA/sys/main.dol', True); sgb = dol(f'{R}/orig/SG4JDA/sys/main.dol', True)
        sym, src = simbolos_g4(), asm_g4()
    if a.tsv:
        print('\t'.join(['nombre', 'direccion', 'tamano', 'sg4', 'codigo', 'palabras', 'inventario', 'datos', 'datos_distintos']))
    tot = totd = 0
    for fn in lista:
        ad, n = fn4[fn]; a2, n2 = fns.get(fn, (None, None))
        x, y = g4(ad, n), sg(ad, n)
        dif = [i for i in range(0, n, 4) if x[i:i+4] != y[i:i+4]]
        pin = [r for r in inv if ad <= int(r[0], 16) < ad + n]
        st = 'IGUAL' if not dif and not pin else 'DISTINTA'
        if dif or pin: tot += 1
        sg4 = '=' if (a2, n2) == (ad, n) else (hex(a2) if a2 else 'falta')
        # datos referenciados
        dlinea, dest, dlist = None, '-', []
        if a.datos:
            body = src.get(fn) or src.get(f'fn_{ad:08X}')   # el asm de dtk puede llevar el nombre viejo (fn_X)
            if body is None:
                dlinea, dest = f'{fn}: sin asm', 'sin_asm'
            else:
                refs = sorted(set(re.findall(r'\b((?:lbl|jumptable|@)[\w@.$]*?)(?:@sda21|@ha|@l)\b', body))
                              | set(re.findall(r'\b(lbl_[0-9A-F]{8})\b', body)))
                out = []
                for r in refs:
                    if r not in sym: out.append(f'{r}?'); continue
                    sec, sa, sn = sym[r]
                    if sec in ('.bss', '.sbss', '.sbss2', '.text'): continue
                    u, v = g4b(sa, sn), sgb(sa, sn)
                    if u != v:
                        nd = sum(1 for i in range(0, sn, 4) if u[i:i+4] != v[i:i+4])
                        out.append(f'{r}({sec},{sn:#x}: {nd} palabras distintas; G4 {u[:16].hex()} SG4 {v[:16].hex()})')
                        dlist.append(r)
                distintos = bool([o for o in out if not o.endswith('?')])
                totd += distintos
                dest = 'distintos' if distintos else 'iguales'
                dlinea = f"{fn}: {len(refs)} refs; {'iguales' if not out else ' '.join(out)}"
        if a.tsv:
            print('\t'.join([fn, f'{ad:08X}', f'{n:#x}', sg4, st, str(len(dif)), str(len(pin)), dest, ','.join(dlist)]))
            continue
        print(f"{fn:30s} {ad:08X} {n:#7x} SG4={sg4} {st} palabras_distintas={len(dif)} inventario={len(pin)}")
        for i in dif[:12]:
            print(f"    +{i:#x} {ad+i:08X}: G4 {x[i:i+4].hex()}  SG4 {y[i:i+4].hex()}")
        for r in pin: print(f"    inv: {','.join(r)}")
        if dlinea is not None: print(dlinea)
    if not a.tsv:
        print(f"funciones con diferencias: {tot} de {len(lista)}")
        if a.datos: print('funciones con datos distintos:', totd)


if __name__ == '__main__':
    main()
