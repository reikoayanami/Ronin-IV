#!/usr/bin/env python3
# RKO (18/11/26 23:33) — T8.10 (A): pasado de build/t89/c/ a tools/musyx/oraculo/: escenarios.tsv de esta carpeta y --lista TSV (repetible; por defecto
# todas las build/t8*/orq/lista_*.tsv) para avisar de las funciones con C que quedan en stub o se interpretan.
# RKO (18/11/26 20:44) — T8.9 (C): compara dos salidas de bateria.sh (REF y OTRA): por escenario, el SCON4_PAD_LOG frame a frame (columnas: cola, fila,
# escena, botones, hash .data..bss, hash del montón), lo determinista del log (.res: escenas, MUSYX-FIN con la ARAM de MusyX, su .bss/.sbss/.sdata
# y la DSP virtual, fallos del híbrido, rc) y qué funciones de las listas se quedaron en stub (.unimpl.tsv) o se
# interpretaron (.hyb.tsv). IGUAL = .frames y .res idénticos. Uso: compara.py REF OTRA [--solo ,n1,n2,]   Sale con 0 si todo es IGUAL y 1 si no.
import glob, os, sys

R = str(__import__('pathlib').Path(__file__).resolve().parents[3])
COLS = ['frame', 'cola', 'fila', 'escena', 'botones', 'hash', 'montón']


def lineas(p):
    try:
        return [l.rstrip('\n') for l in open(p, encoding='utf-8', errors='replace') if not l.startswith('#')]
    except FileNotFoundError:
        return None


def leer_listas(rutas):
    m = {}
    for p in rutas:
        tramo = os.path.basename(p)[len('lista_'):-len('.tsv')] if os.path.basename(p).startswith('lista_') else os.path.basename(p)
        for l in open(p, encoding='utf-8'):
            if l.startswith('#') or not l.strip():
                continue
            c = l.rstrip('\n').split('\t')
            try:
                m[int(c[2], 16)] = (c[3], f'{tramo} {c[0]}')
            except (IndexError, ValueError):  # otro formato (las listas de T8.5/T8.6): no es de MusyX
                continue
    return m


def tabla(p, lista):
    out = []
    if os.path.exists(p):
        for l in open(p, encoding='utf-8'):
            c = l.split('\t')
            if c[0].startswith('0x') and int(c[0], 16) in lista:
                out.append(f'{c[1]}({lista[int(c[0], 16)][1]})')
    return out


def main():
    a = sys.argv[1:]
    solo = None
    if '--solo' in a:
        i = a.index('--solo'); solo = a[i + 1]; del a[i:i + 2]
    # RKO (19/11/26 17:25) — T8.15 (C): --escenarios TSV (la lista que usó bateria.sh; por defecto escenarios.tsv de esta carpeta)
    esc = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'escenarios.tsv')
    if '--escenarios' in a:
        i = a.index('--escenarios'); esc = a[i + 1]; del a[i:i + 2]
    rutas = []
    while '--lista' in a:
        i = a.index('--lista'); rutas.append(a[i + 1]); del a[i:i + 2]
    if not rutas:
        rutas = sorted(glob.glob(f'{R}/build/t8*/orq/lista_*.tsv'))
    ref, otra = a
    nombres = []
    for l in open(esc, encoding='utf-8'):
        if l.startswith('#') or not l.strip():
            continue
        n = l.split('\t')[0]
        if solo and f',{n},' not in solo:
            continue
        nombres.append(n)
    lista = leer_listas(rutas)
    mal = 0
    for n in nombres:
        fa, fb = lineas(f'{ref}/{n}.frames'), lineas(f'{otra}/{n}.frames')
        ra, rb = lineas(f'{ref}/{n}.res'), lineas(f'{otra}/{n}.res')
        if fa is None or fb is None or ra is None or rb is None:
            print(f'{n}: FALTA ({"ref" if fa is None or ra is None else "otra"})'); mal += 1; continue
        msg = []
        if fa != fb:
            k = next((i for i in range(min(len(fa), len(fb))) if fa[i] != fb[i]), min(len(fa), len(fb)))
            if k < min(len(fa), len(fb)):
                ca, cb = fa[k].split(), fb[k].split()
                dif = [COLS[j] if j < len(COLS) else str(j) for j in range(max(len(ca), len(cb))) if (ca[j:j + 1] != cb[j:j + 1])]
                ndif = sum(1 for x, y in zip(fa, fb) if x != y)
                msg.append(f'frames: primer frame distinto {ca[0]} (columnas {",".join(dif)}), {ndif} filas distintas de {min(len(fa), len(fb))}')
            else:
                msg.append(f'frames: longitudes {len(fa)} y {len(fb)}')
        if ra != rb:
            k = next((i for i in range(min(len(ra), len(rb))) if ra[i] != rb[i]), min(len(ra), len(rb)))
            la = ra[k] if k < len(ra) else '(nada)'
            lb = rb[k] if k < len(rb) else '(nada)'
            msg.append(f'log: «{la}» frente a «{lb}»')
        fin = next((l for l in rb if l.startswith('MUSYX-FIN')), 'sin MUSYX-FIN')
        estado = 'IGUAL' if not msg else 'DISTINTO'
        mal += estado != 'IGUAL'
        print(f'{n}: {estado} ({len(fb)} frames; {fin.split(" ", 2)[2] if fin.startswith("MUSYX-FIN") else fin})')
        for m in msg:
            print(f'    {m}')
        un = tabla(f'{otra}/{n}.unimpl.tsv', lista)
        if un:
            print(f'    en stub (UNIMPL), de las listas: {" ".join(un)}')
        hy = tabla(f'{otra}/{n}.hyb.tsv', lista)
        if hy:
            print(f'    interpretadas (asm), de las listas: {len(hy)}: {" ".join(hy[:12])}')
    print(f'{len(nombres) - mal}/{len(nombres)} IGUAL')
    return 1 if mal else 0


if __name__ == '__main__':
    sys.exit(main())
