#!/usr/bin/env python3
# RKO (07/11/26 08:10) — T7.19 (A): la comparación del lockstep L1 con imagen (tools/verify/lockstep.sh; docs/f7/verificacion.md §4.1). Sale de
# build/t718/rev/cmp_lockstep.py (T7.14 C y revisores). Por escenario, frente a la referencia de T5.80 (REF/esc/<n>/real.*) y entre variantes:
#   sin0           SCON4_PAD_LOG BYTE A BYTE igual que la referencia (cabecera incluida): sin SCON4_PAD_FIFO el registro no cambia.
#   sin/nulo/ven   columnas 1 a 7 de SCON4_PAD_LOG fila a fila iguales a la referencia (frame, cola, fila, escena, botones, hash de
#                  .data..bss y del montón con SCON4_PAD_HEAP=1), y la 8.ª (hash de la FIFO desde la fila anterior, SCON4_PAD_FIFO)
#                  igual entre ellas; SCON4_GXFIFO_LOG (límite de copia) igual entre ellas copia a copia (bytes, hash, frame lógico y
#                  escena) y sin errores de gxdec.
#   todas          código de salida, última PAD-ESCENA y el informe de UNIMPL (stubs y llamadas) iguales a la referencia.
# Uso: lockstep.py --sal SAL [--ref REF] [--lista F] [--variantes sin0,sin,nulo,ven] [--tsv SALIDA] [--unimpl-portadas N1,N2…]
#   --unimpl-portadas (RKO 14/11/26 09:28 — T8.1 orq): nombres de stubs de la referencia que ya tienen C en el port; se quitan del informe de
#   UNIMPL de la referencia antes de comparar (el resto, con sus llamadas, tiene que seguir igual). Repetible.
#   --nombre-ref NOMBRE (RKO 19/11/26 17:25 — T8.15 A): cómo se llama la referencia en el resumen (por defecto T5.80; con lockstep.sh --sonido,
#   ref_sonido).
#   (RKO 23/11/26 21:33 — T8.24 B) La columna del vídeo (SCON4_PAD_VIDEO, la última; lockstep.sh --videos): si la cabecera de la referencia
#   la trae («video(…»), en sin/nulo/ven la fila tiene 9 columnas y la última tiene que ser igual a la de la referencia fila a fila (en sin0
#   ya entra en el byte a byte). Sin ella en la cabecera, todo como antes.
#   --lista: «escenario frames» o la lista de T5.80 (1.ª columna); por defecto SAL/lista.txt. Sale con 0 si todo es IGUAL y 1 si algo
#   es DISTINTO o falta; 2 uso.
import argparse
import os
import re
import sys

R = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
CON_FIFO = ('sin', 'nulo', 'ven')


def leer_rc_ref(ref):
    rc = {}
    p = os.path.join(ref, 'lote.out')
    if os.path.exists(p):
        for l in open(p, errors='replace'):
            m = re.match(r'^(\S+) real rc=(\d+)', l)
            if m:
                rc[m.group(1)] = m.group(2)
    return rc


def filas(p):
    """[(campos…)] de SCON4_PAD_LOG sin comentarios, o None si falta. Una última línea sin «\\n» (el port cayó con el búfer de
    stdio a medias: sg4_modo_3mc_score sale con 139 desde T5.80) no cuenta: dónde se corta depende del largo de las filas."""
    if not os.path.exists(p):
        return None
    ls = open(p, errors='replace').read().splitlines(True)
    if ls and not ls[-1].endswith('\n'):
        ls.pop()
    return [tuple(l.split()) for l in ls if l.strip() and not l.startswith('#')]


def ult(p):
    if not os.path.exists(p):
        return '-'
    e = [l for l in open(p, errors='replace') if l.startswith('PAD-ESCENA')]
    return e[-1].strip() if e else '-'


def unimpl(p):
    if not os.path.exists(p):
        return None
    return [tuple(l.rstrip('\n').split('\t')[:3]) for l in open(p, errors='replace') if not l.startswith('direccion')]


def con_video(p):
    """T8.24 (B): ¿la cabecera de SCON4_PAD_LOG trae la columna del vídeo (SCON4_PAD_VIDEO)?"""
    if not os.path.exists(p):
        return False
    for l in open(p, errors='replace'):
        if not l.startswith('#'):
            return False
        if ' video(' in l:
            return True
    return False


def fifo(p):
    """{copia: (bytes, hash, lógico, escena)}, frames con error de gxdec (columna «error=» o el resumen «# gxdec … N con error»)"""
    if not os.path.exists(p):
        return None, 0
    d = {}
    err = 0
    res = None
    ls = open(p, errors='replace').read().splitlines(True)
    # RKO (07/11/26 10:49) — T7.19 (R): como en filas(), una última línea sin «\n» (proceso matado a mitad de escritura) no cuenta
    if ls and not ls[-1].endswith('\n'):
        ls.pop()
    for l in ls:
        if l.startswith('#'):
            m = re.search(r'gxdec \(T7\.8.*?(\d+) con error', l)
            if m:
                res = int(m.group(1))
            continue
        x = l.split()
        if len(x) >= 3:
            d[int(x[0])] = tuple(x[1:5])
        if 'error=' in l:
            err += 1
    return d, (res if res is not None else err)


def primera_dif(a, b, cols):
    """índice de la primera fila distinta en esas columnas (o en el número de filas), o None"""
    for i, (x, y) in enumerate(zip(a, b)):
        if x[cols] != y[cols]:
            return i
    return None if len(a) == len(b) else min(len(a), len(b))


def frame_de(fs, i):
    return fs[i][0] if i is not None and i < len(fs) else 'fin'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--sal', required=True)
    ap.add_argument('--ref', default=os.path.join(R, 'build', 't580', 'rev'))
    ap.add_argument('--lista')
    ap.add_argument('--variantes', default='sin0,sin,nulo,ven')
    ap.add_argument('--tsv')
    ap.add_argument('--unimpl-portadas', action='append', default=[])
    # RKO (19/11/26 17:25) — T8.15 (A): el nombre de la referencia en el resumen (lockstep.sh --sonido pasa «ref_sonido»); por defecto, el de siempre
    ap.add_argument('--nombre-ref', default='T5.80')
    a = ap.parse_args()
    variantes = [v for v in a.variantes.split(',') if v]
    for v in variantes:
        if v not in ('sin0',) + CON_FIFO:
            print(f'lockstep.py: variante {v} no vale', file=sys.stderr)
            return 2
    lista = a.lista or os.path.join(a.sal, 'lista.txt')
    portadas = {x for v in a.unimpl_portadas for x in v.split(',') if x}
    rcref = leer_rc_ref(a.ref)
    cab = ['escenario', 'filas'] + variantes + ['col. 8', 'FIFO por copia', 'resultado', 'primer frame distinto']
    tabla = []
    mal = 0
    nfilas = ncopias = 0
    por_var = {v: 0 for v in variantes}
    for l in open(lista):
        if not l.strip() or l.startswith('#'):
            continue
        n = l.split()[0]
        rb = os.path.join(a.ref, 'esc', n, 'real')
        ref = filas(rb + '.frames')
        refrc, refult, refun = rcref.get(n), ult(rb + '.log'), unimpl(rb + '.unimpl.tsv')
        vid = con_video(rb + '.frames')   # T8.24 (B): la referencia lleva la columna del vídeo
        if refun is not None and portadas:
            refun = [u for u in refun if u[1] not in portadas]
        celdas = {}
        primeros = []   # (frame, qué)
        datos = {}
        for v in variantes:
            b = os.path.join(a.sal, 'esc', n, v)
            fs = filas(b + '.frames')
            rc = open(b + '.rc').read().strip() if os.path.exists(b + '.rc') else None
            if fs is None or ref is None:
                celdas[v] = 'FALTA'
                primeros.append((-1, f'{v}: falta'))
                continue
            datos[v] = (b, fs)
            notas = []
            if v == 'sin0':
                igual = open(b + '.frames', 'rb').read() == open(rb + '.frames', 'rb').read()
                if not igual:
                    # la primera línea distinta, con los comentarios (la cabecera también cuenta)
                    la = open(b + '.frames', errors='replace').read().splitlines(True)
                    lb = open(rb + '.frames', errors='replace').read().splitlines(True)
                    i = next((k for k, (x, y) in enumerate(zip(la, lb)) if x != y), min(len(la), len(lb)))
                    x = la[i] if i < len(la) else ''
                    f = int(x.split()[0]) if x and not x.startswith('#') and x.split()[0].isdigit() else None
                    notas.append(f'bytes≠ desde ' + (f'f{f}' if f is not None else ('la cabecera' if x.startswith('#') else 'el final')))
                    primeros.append((f if f is not None else 10**9, f'{v}: registro'))
            else:
                i6 = primera_dif(fs, ref, slice(0, 7))
                if i6 is not None:
                    malas = [k + 1 for k in range(7) if i6 < min(len(fs), len(ref)) and fs[i6][k:k + 1] != ref[i6][k:k + 1]]
                    notas.append(f'col. {",".join(map(str, malas)) or "filas"}≠ desde f{frame_de(fs, i6)}')
                    primeros.append((int(frame_de(fs, i6)) if i6 < len(fs) else 10**9, f'{v}: col. 1-7'))
                if any(len(x) != (9 if vid else 8) or not re.fullmatch(r'[0-9a-f]{16}', x[7]) for x in fs):
                    notas.append('sin col. 8' + (' o sin la del vídeo' if vid else ''))
                if vid:   # T8.24 (B): la columna del vídeo (la última) igual a la de la referencia fila a fila
                    iv = primera_dif(fs, ref, slice(-1, None))
                    if iv is not None:
                        notas.append(f'col. vídeo≠ desde f{frame_de(fs, iv)}')
                        primeros.append((int(frame_de(fs, iv)) if iv < len(fs) else 10**9, f'{v}: col. vídeo'))
            if len(fs) != len(ref):
                notas.append(f'{len(fs)}/{len(ref)} filas')
            if rc != refrc:
                notas.append(f'rc {rc}/{refrc}')
            u = ult(b + '.log')
            if u != refult:
                notas.append('otra última PAD-ESCENA')
            if unimpl(b + '.unimpl.tsv') != refun:
                notas.append('otro UNIMPL')
            if notas:
                primeros.append((10**9, f'{v}: ' + ', '.join(notas)))
            else:
                por_var[v] += 1
            celdas[v] = 'igual' if not notas else 'DISTINTO (' + '; '.join(notas) + ')'
            nfilas += len(fs)
        # col. 8 y FIFO por copia entre las variantes con FIFO (la primera presente es la base)
        conf = [v for v in variantes if v in CON_FIFO and v in datos]
        c8 = fcop = '-'
        if len(conf) >= 1:
            base = conf[0]
            fb = datos[base][1]
            d8 = []
            for v in conf[1:]:
                i = primera_dif(datos[v][1], fb, slice(7, 8))
                if i is not None:
                    d8.append(f'{v}≠{base} desde f{frame_de(datos[v][1], i)}')
                    primeros.append((int(frame_de(datos[v][1], i)) if i < len(datos[v][1]) else 10**9, f'col. 8 {v}'))
            c8 = 'igual' if not d8 else 'DISTINTO (' + '; '.join(d8) + ')'
            if len(conf) == 1:
                c8 = 'solo ' + base
            xb, eb = fifo(datos[base][0] + '.fifo')
            if xb is None:
                fcop = 'FALTA .fifo'
                primeros.append((-1, f'{base}: falta .fifo'))
            else:
                notas = []
                ncopias += len(xb)
                if eb:
                    notas.append(f'gxdec: {eb} con error en {base}')
                for v in conf[1:]:
                    xv, ev = fifo(datos[v][0] + '.fifo')
                    if xv is None:
                        notas.append(f'falta .fifo de {v}')
                        continue
                    kk = sorted(set(xb) | set(xv))
                    dif = [k for k in kk if xb.get(k, (None,))[:2] != xv.get(k, (None,))[:2]]
                    ctx = [k for k in kk if xb.get(k) != xv.get(k)]
                    if dif:
                        notas.append(f'{v}: {len(dif)} copias con otro hash desde la {dif[0]}')
                    elif ctx:
                        notas.append(f'{v}: {len(ctx)} copias con otro lógico/escena desde la {ctx[0]}')
                    if ev:
                        notas.append(f'gxdec: {ev} con error en {v}')
                    if dif or ctx:
                        k0 = (dif or ctx)[0]
                        lg = (xb.get(k0) or xv.get(k0))
                        f0 = int(lg[2]) if lg and len(lg) > 2 and lg[2].isdigit() else 10**9
                        primeros.append((f0, f'FIFO {v} copia {k0}'))
                    elif ev:
                        primeros.append((10**9, f'gxdec {v}'))
                if eb:
                    primeros.append((10**9, f'gxdec {base}'))
                fcop = f'{len(xb)} copias, igual' if not notas else 'DISTINTO (' + '; '.join(notas) + ')'
        ok = not primeros
        if not ok:
            mal += 1
        p0 = '-'
        if primeros:
            f, q = min(primeros)
            p0 = (f'f{f} ({q})' if 0 <= f < 10**9 else q)
        tabla.append([n, str(len(ref) if ref else 0)] + [celdas.get(v, '-') for v in variantes] + [c8, fcop,
                                                                                            'IGUAL' if ok else 'DISTINTO', p0])
    for t in tabla:
        if t[-2] != 'IGUAL':
            print('  '.join(t))
    print(f'lockstep L1: {len(tabla) - mal} IGUAL, {mal} DISTINTO de {len(tabla)} escenarios ({nfilas} filas de SCON4_PAD_LOG '
          f'comparadas; {ncopias} copias de la FIFO en la base)')
    print(f'por variante (igual a {a.nombre_ref}): ' + ', '.join(f'{v} {por_var[v]}/{len(tabla)}' for v in variantes)
          + ('; sin0 = byte a byte' if 'sin0' in variantes else ''))
    if a.tsv:
        with open(a.tsv, 'w') as t:
            t.write('\t'.join(cab) + '\n')
            for f in tabla:
                t.write('\t'.join(f) + '\n')
    return 1 if mal else 0


if __name__ == '__main__':
    sys.exit(main())
