#!/usr/bin/env python3
# RKO (20/11/26 06:56) — T8.17 (C): informe de niveles de un WAV del port (o de cualquier WAV PCM de 16 bits): pico, RMS global y por ventanas,
# recortes, continua y silencio, en texto, para escuchar con datos y comparar con Dolphin en T8.18 (mismas ventanas, mismas cuentas).
#   python3 -I tools/audio/niveles.py [--ventana S] [--silencio DBFS] [--resumen] WAV [WAV…]
# Sin --resumen, el detalle de cada WAV (cabecera, por canal, ventanas de --ventana segundos —1 por defecto—, silencio); con --resumen, una
# línea por WAV (para la tabla del kit, tools/audio/escuchar.sh). Solo lee los ficheros; escribe en la salida estándar.
# DEFINICIONES (no cambiarlas sin cambiar el comparador de T8.18):
#   dBFS = 20·log10(x / 32768); pico = máx |x|; RMS = sqrt(media x²) del canal.
#   recorte = muestra con |x| ≥ 32767 (el tope de 16 bits; -32768 cuenta); «tramos» = rachas seguidas de recortes en un canal.
#   silencio = ventana de 50 ms cuyo RMS (de los dos canales juntos) es < --silencio dBFS (-60 por defecto); el tramo de silencio más largo,
#   en ventanas seguidas. Los percentiles de RMS (p10/p50/p90/p99) son de las ventanas de 50 ms que NO son silencio.
#   continua = media del canal (en unidades de muestra).
import argparse
import math
import struct
import sys

import numpy as np

SIL_VENT = 0.050


def leer_wav(ruta):
    with open(ruta, 'rb') as f:
        d = f.read()
    if len(d) < 12 or d[0:4] != b'RIFF' or d[8:12] != b'WAVE':
        raise ValueError('no es un WAV RIFF')
    p = 12
    fmt = None
    datos = None
    while p + 8 <= len(d):
        cid, n = d[p:p + 4], struct.unpack('<I', d[p + 4:p + 8])[0]
        cuerpo = d[p + 8:p + 8 + n]
        if cid == b'fmt ':
            fmt = struct.unpack('<HHIIHH', cuerpo[:16])
        elif cid == b'data':
            # un WAV cortado (SIGTERM: tamaños 0, T8.3) lleva n = 0: se toma hasta el final
            datos = d[p + 8:] if n == 0 or p + 8 + n > len(d) else cuerpo
            break
        p += 8 + n + (n & 1)
    if fmt is None or datos is None:
        raise ValueError('falta fmt o data')
    tag, canales, hz, _, _, bits = fmt
    if tag != 1 or bits != 16:
        raise ValueError(f'solo PCM de 16 bits (formato {tag}, {bits} bits)')
    m = np.frombuffer(datos[:len(datos) // (2 * canales) * 2 * canales], dtype='<i2')
    return hz, m.reshape(-1, canales)


def db(x):
    return -math.inf if x <= 0 else 20.0 * math.log10(x / 32768.0)


def fdb(x):
    return '  -inf' if x == -math.inf else f'{x:6.1f}'


def rachas(mask):
    if not mask.any():
        return 0
    d = np.diff(np.concatenate(([0], mask.astype(np.int8), [0])))
    return int((d == 1).sum())


def medir(ruta, ventana, umbral):
    hz, m = leer_wav(ruta)
    n, nc = m.shape
    x = m.astype(np.float64)
    r = {'ruta': ruta, 'hz': hz, 'canales': nc, 'n': n, 'seg': n / hz if hz else 0.0, 'canal': []}
    for c in range(nc):
        v = x[:, c]
        a = np.abs(m[:, c].astype(np.int32))
        rec = a >= 32767
        r['canal'].append({
            'pico': int(a.max()) if n else 0,
            'rms': float(np.sqrt(np.mean(v * v))) if n else 0.0,
            'dc': float(v.mean()) if n else 0.0,
            'recortes': int(rec.sum()),
            'tramos': rachas(rec),
        })
    # silencio y percentiles en ventanas de 50 ms (los dos canales juntos)
    w = max(1, int(round(SIL_VENT * hz)))
    k = n // w
    if k:
        e = (x[:k * w] ** 2).reshape(k, w * nc).mean(axis=1)
        rms_w = np.sqrt(e)
        sil = rms_w < 32768.0 * 10 ** (umbral / 20.0)
        largo, cur, ini, mejor_ini = 0, 0, 0, 0
        for i, s in enumerate(sil):
            if s:
                if cur == 0:
                    ini = i
                cur += 1
                if cur > largo:
                    largo, mejor_ini = cur, ini
            else:
                cur = 0
        no_sil = rms_w[~sil]
        r['sil'] = (int(sil.sum()), k, largo * w / hz, mejor_ini * w / hz)
        r['pct'] = [db(float(np.percentile(no_sil, q))) for q in (10, 50, 90, 99)] if len(no_sil) else [-math.inf] * 4
    else:
        r['sil'] = (0, 0, 0.0, 0.0)
        r['pct'] = [-math.inf] * 4
    # ventanas largas
    wv = max(1, int(round(ventana * hz)))
    filas = []
    for i in range(0, n, wv):
        b = m[i:i + wv].astype(np.int32)
        bf = b.astype(np.float64)
        filas.append((i / hz, [float(np.sqrt(np.mean(bf[:, c] ** 2))) for c in range(nc)],
                      [int(np.abs(b[:, c]).max()) for c in range(nc)], int((np.abs(b) >= 32767).sum())))
    r['ventanas'] = filas
    return r


NOMBRE_CANAL = ['L', 'R', 'C3', 'C4', 'C5', 'C6']


def detalle(r, ventana, umbral):
    o = []
    o.append(f"# niveles: {r['ruta']}")
    o.append(f"# {r['hz']} Hz, {r['canales']} canales, 16 bits, {r['n']} muestras por canal = {r['seg']:.3f} s")
    o.append('# canal   pico  pico_dBFS  rms_dBFS  continua  recortes  tramos')
    for c, k in enumerate(r['canal']):
        o.append(f"{NOMBRE_CANAL[c]:<6} {k['pico']:6d}     {fdb(db(k['pico']))}    {fdb(db(k['rms']))}  {k['dc']:8.1f}  {k['recortes']:8d}  {k['tramos']:6d}")
    ns, k, largo, ini = r['sil']
    o.append(f"# silencio (ventanas de 50 ms con RMS < {umbral:g} dBFS): {ns} de {k} ({100.0 * ns / k if k else 0:.1f} %); el tramo más largo, "
             f"{largo:.2f} s desde {ini:.2f} s")
    o.append('# RMS de las ventanas de 50 ms que suenan (dBFS): p10 ' +
             f"{fdb(r['pct'][0]).strip()}  p50 {fdb(r['pct'][1]).strip()}  p90 {fdb(r['pct'][2]).strip()}  p99 {fdb(r['pct'][3]).strip()}")
    cab = '  '.join(f'rms_{NOMBRE_CANAL[c]}' for c in range(r['canales'])) + '  ' + '  '.join(f'pico_{NOMBRE_CANAL[c]}' for c in range(r['canales']))
    o.append(f'# ventanas de {ventana:g} s (dBFS): t_s  {cab}  recortes')
    for t, rms, pico, rec in r['ventanas']:
        o.append(f'{t:8.2f}  ' + '  '.join(fdb(db(v)) for v in rms) + '  ' + '  '.join(fdb(db(v)) for v in pico) + f'  {rec:6d}')
    return '\n'.join(o)


def cabecera_resumen():
    return ('# wav                                  s      pico_L pico_R  rms_L  rms_R  (dBFS)  recortes_L recortes_R  silencio_%  '
            'p50_dBFS  p99_dBFS')


def resumen(r):
    import os
    c = r['canal'] + [r['canal'][0]] * (2 - len(r['canal']))
    ns, k, _, _ = r['sil']
    return (f"{os.path.basename(r['ruta']):<34} {r['seg']:7.1f}  {fdb(db(c[0]['pico']))} {fdb(db(c[1]['pico']))} {fdb(db(c[0]['rms']))} "
            f"{fdb(db(c[1]['rms']))}          {c[0]['recortes']:10d} {c[1]['recortes']:10d}  {100.0 * ns / k if k else 0:10.1f}  "
            f"{fdb(r['pct'][1])}    {fdb(r['pct'][3])}")


def main():
    ap = argparse.ArgumentParser(description='informe de niveles de WAV PCM de 16 bits (solo lee)')
    ap.add_argument('--ventana', type=float, default=1.0, help='segundos por ventana en el detalle (1)')
    ap.add_argument('--silencio', type=float, default=-60.0, help='umbral de silencio en dBFS para las ventanas de 50 ms (-60)')
    ap.add_argument('--resumen', action='store_true', help='una línea por WAV')
    ap.add_argument('wav', nargs='+')
    a = ap.parse_args()
    if a.ventana <= 0:
        ap.error('--ventana > 0')
    rc = 0
    if a.resumen:
        print(cabecera_resumen())
    for w in a.wav:
        try:
            r = medir(w, a.ventana, a.silencio)
        except (OSError, ValueError) as e:
            print(f'niveles: {w}: {e}', file=sys.stderr)
            rc = 1
            continue
        print(resumen(r) if a.resumen else detalle(r, a.ventana, a.silencio))
        if not a.resumen and len(a.wav) > 1:
            print()
    return rc


if __name__ == '__main__':
    sys.exit(main())
