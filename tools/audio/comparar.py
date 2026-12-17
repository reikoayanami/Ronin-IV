#!/usr/bin/env python3
# RKO (22/11/26 20:12) — T8.18 (C): el comparador de WAV del port frente a los de Dolphin (o de dos WAV cualesquiera de 16 bits). Solo lee; escribe en la
# salida estándar. Tres órdenes:
#   par REF OTRO      alinea OTRO con REF por correlación (FFT de la mezcla mono), y da el desfase, la ganancia de mínimos cuadrados, la
#                     diferencia de nivel, el residuo (SNR), los recortes, una tabla por ventanas (RMS de cada uno, diferencia, correlación y
#                     desfase local) y el espectro por bandas de octava (Welch) de los dos.
#   mezcla DSP DTK    dentro de un mismo lado (port o Dolphin), el nivel de los efectos (la salida de la DSP, 32 029 Hz) frente a la música (el
#                     DTK con su volumen, 48 043 Hz): RMS por ventanas, clasificadas en «solo música», «solo efectos» y «juntos», la relación
#                     efectos/música, y los recortes de la suma como la hace la consola (sat16 de la DSP remuestreada + la música, sat16).
#   cola WAV          la cola de un sonido desde --t: curva de decaimiento (integral de Schroeder), EDT y RT60 estimado (T20), y los picos de
#                     la autocorrelación entre 20 y 600 ms (los retardos de la reverb y del eco).
# DEFINICIONES (las de tools/audio/niveles.py): dBFS = 20·log10(x/32768); RMS por canal o de la mezcla mono (L+R)/2 donde se dice; recorte =
# |x| ≥ 32767. Frecuencias: 54 MHz/1124 (≈ 48 043; la cabecera de Dolphin dice 48 042) y 54 MHz/1686 (≈ 32 029; Dolphin, 32 028): dos WAV
# a ±3 Hz se toman a la misma frecuencia; entre 32 y 48 kHz el cociente es exacto, 3/2 (resample_poly de scipy, Kaiser β 5: solo para medir).
#   mezclar DSP DTK S escribe en S la mezcla de los dos volcados como la AI (para escuchar los de Dolphin junto al WAV del port).
# Desfase > 0 = OTRO va retrasado respecto a REF (lo que suena en REF en t, suena en OTRO en t + desfase).
import argparse
import math
import os
import sys

import numpy as np
from scipy import signal

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from niveles import leer_wav, db, fdb  # noqa: E402

HZ_48, HZ_32 = 54e6 / 1124, 54e6 / 1686


def nominal(hz):
    if abs(hz - HZ_48) < 60:   # 48 000, 48 042, 48 043
        return 48
    if abs(hz - HZ_32) < 60:   # 32 000, 32 028, 32 029
        return 32
    return hz


def cargar(ruta, desde=None, hasta=None):
    hz, m = leer_wav(ruta)
    x = m.astype(np.float64)
    if x.shape[1] == 1:
        x = np.repeat(x, 2, axis=1)
    return hz, x[:, :2]


def a_frecuencia(x, hz, hz_obj):
    a, b = nominal(hz), nominal(hz_obj)
    if a == b:
        return x
    if (a, b) == (32, 48):
        return signal.resample_poly(x, 3, 2, axis=0, window=('kaiser', 5.0))
    if (a, b) == (48, 32):
        return signal.resample_poly(x, 2, 3, axis=0, window=('kaiser', 5.0))
    from fractions import Fraction
    f = Fraction(int(round(hz_obj)), int(round(hz))).limit_denominator(1000)
    return signal.resample_poly(x, f.numerator, f.denominator, axis=0)


def tramo(x, hz, desde, hasta):
    i0 = int(round((desde or 0.0) * hz))
    i1 = len(x) if hasta is None else min(len(x), int(round(hasta * hz)))
    return x[i0:i1]


def desfase(a, b, lag_max):
    """el desfase d (en muestras) que maximiza sum a[t]·b[t + d] con |d| ≤ lag_max; y la correlación normalizada en ese punto"""
    n = len(a) + len(b) - 1
    nf = 1 << (n - 1).bit_length()
    c = np.fft.irfft(np.conj(np.fft.rfft(a, nf)) * np.fft.rfft(b, nf), nf)
    # c[k] = sum a[t] b[t + k] (k ≥ 0), c[nf - k] = desfase −k
    lag_max = min(lag_max, len(a) - 1, len(b) - 1)
    lags = np.concatenate((np.arange(-lag_max, 0), np.arange(0, lag_max + 1)))
    vals = np.concatenate((c[nf - lag_max:], c[:lag_max + 1]))
    k = int(np.argmax(vals))
    d = int(lags[k])
    aa, bb = solapar(a, b, d)
    den = math.sqrt(float(np.dot(aa, aa)) * float(np.dot(bb, bb)))
    return d, (float(np.dot(aa, bb)) / den if den > 0 else 0.0)


def solapar(a, b, d):
    """los trozos de a y b que caen juntos con b retrasado d muestras"""
    if d >= 0:
        bb = b[d:]
        aa = a[:len(bb)]
    else:
        aa = a[-d:]
        bb = b[:len(aa)]
    n = min(len(aa), len(bb))
    return aa[:n], bb[:n]


def inicio(m, hz, umbral=-60.0):
    """la primera muestra de la primera ventana de 10 ms que suena (RMS ≥ umbral dBFS)"""
    w = max(1, int(hz * 0.01))
    k = len(m) // w
    e = np.sqrt((m[:k * w].reshape(k, w) ** 2).mean(axis=1))
    i = np.nonzero(e >= 32768.0 * 10 ** (umbral / 20.0))[0]
    return int(i[0] * w) if len(i) else 0


def rms(v):
    return float(np.sqrt(np.mean(v * v))) if len(v) else 0.0


def recortes(x):
    return int((np.abs(x) >= 32767).sum())


def bandas(x, hz):
    f, p = signal.welch(x, fs=hz, nperseg=8192, axis=0)
    fila = []
    c = 31.25
    while c * math.sqrt(2) <= hz / 2:
        lo, hi = c / math.sqrt(2), c * math.sqrt(2)
        sel = (f >= lo) & (f < hi)
        e = float(p[sel].sum() * (f[1] - f[0])) if sel.any() else 0.0
        fila.append((c, 10 * math.log10(e / 32768.0 ** 2) if e > 0 else -math.inf))
        c *= 2
    return fila


def orden_par(a):
    hz_r, r = cargar(a.ref)
    hz_o, o = cargar(a.otro)
    o = a_frecuencia(o, hz_o, hz_r)
    hz = hz_r
    r = tramo(r, hz, a.desde, a.hasta)
    o = tramo(o, hz, a.desde_otro if a.desde_otro is not None else a.desde, a.hasta_otro if a.hasta_otro is not None else a.hasta)
    if a.desfase is not None:
        d, cor = int(round(a.desfase * hz)), None
    else:
        # los volcados de Dolphin traen ceros desde el arranque (segundos): la búsqueda va alrededor de la diferencia entre los primeros
        # instantes que suenan de los dos (--sin-inicio: alrededor de 0)
        d0 = 0 if a.sin_inicio else inicio(o.mean(axis=1), hz) - inicio(r.mean(axis=1), hz)
        rm, om = r.mean(axis=1), o.mean(axis=1)
        if d0 >= 0:
            d, cor = desfase(rm, om[d0:], int(a.lag_max * hz))
        else:
            d, cor = desfase(rm[-d0:], om, int(a.lag_max * hz))
        d += d0
    rr, oo = solapar(r, o, d)
    print(f'# par: REF {a.ref} ({hz_r} Hz, {len(r) / hz:.3f} s del tramo)')
    print(f'#      OTRO {a.otro} ({hz_o} Hz{" → " + str(hz_r) if nominal(hz_o) != nominal(hz_r) else ""}, {len(o) / hz:.3f} s del tramo)')
    print(f'desfase  {d} muestras = {1000.0 * d / hz:.3f} ms' + (f'  (correlación normalizada {cor:.5f})' if cor is not None else '  (dado)'))
    print(f'solape   {len(rr) / hz:.3f} s')
    m_r, m_o = rr.mean(axis=1), oo.mean(axis=1)
    den = float(np.dot(m_o, m_o))
    g = float(np.dot(m_r, m_o)) / den if den > 0 else 0.0
    res = m_r - g * m_o
    snr = 10 * math.log10(float(np.dot(m_r, m_r)) / float(np.dot(res, res))) if np.dot(res, res) > 0 else math.inf
    print(f'ganancia REF ≈ g·OTRO: g = {g:.5f} ({20 * math.log10(abs(g)) if g else -math.inf:+.3f} dB); residuo: SNR {snr:.2f} dB')
    for c, nom in enumerate(('L', 'R')):
        dd = rr[:, c] - oo[:, c]
        print(f'canal {nom}: RMS REF {fdb(db(rms(rr[:, c])))}  OTRO {fdb(db(rms(oo[:, c])))}  dif {db(rms(rr[:, c])) - db(rms(oo[:, c])):+.3f} dB;  '
              f'pico REF {fdb(db(np.abs(rr[:, c]).max()))} OTRO {fdb(db(np.abs(oo[:, c]).max()))};  recortes REF {recortes(rr[:, c])} OTRO {recortes(oo[:, c])};  '
              f'|REF−OTRO| máx {np.abs(dd).max():.0f}, iguales {100.0 * np.mean(np.abs(dd) < 0.5):.2f} %')
    if a.ventana > 0:
        w = int(round(a.ventana * hz))
        lm = int(round(a.lag_local * hz))
        print(f'# ventanas de {a.ventana:g} s (t en el eje de REF, desde el inicio del tramo): t_s  rms_REF  rms_OTRO  (dBFS)  dif_dB  corr  desfase_local_ms')
        t0 = max(0, d) * 0 + (max(0, -d))
        for i in range(0, len(rr) - w + 1, w):
            br, bo = m_r[i:i + w], m_o[i:i + w]
            er, eo = rms(br), rms(bo)
            if er < 3.0 and eo < 3.0:
                print(f'{(t0 + i) / hz:8.2f}  {fdb(db(er))}  {fdb(db(eo))}   silencio')
                continue
            dl, cl = desfase(br, bo, lm) if lm > 0 else (0, float(np.dot(br, bo)) / math.sqrt(max(1e-9, np.dot(br, br) * np.dot(bo, bo))))
            print(f'{(t0 + i) / hz:8.2f}  {fdb(db(er))}  {fdb(db(eo))}  {db(er) - db(eo):+7.2f}  {cl:6.3f}  {1000.0 * dl / hz:+8.2f}')
    if a.trozos > 0:
        # cada trozo de REF que suena, buscado por su cuenta en OTRO (±--lag-trozo alrededor del desfase global): para escenarios que no van
        # frame a frame (las cargas de Dolphin gastan frames; docs/f7/verificacion.md §0.3) y para medir la ganancia de cada sonido
        w = int(round(a.trozos * hz))
        lt = int(round(a.lag_trozo * hz))
        mr_all, mo_all = r.mean(axis=1), o.mean(axis=1)
        print(f'# trozos de {a.trozos:g} s de REF buscados en OTRO (±{a.lag_trozo:g} s del desfase global): t_REF_s  rms_REF  desfase_ms  corr  '
              f'g_dB (REF − OTRO, mínimos cuadrados)  dif_rms_dB')
        gs = []
        for i in range(0, len(mr_all) - w + 1, w):
            br = mr_all[i:i + w]
            if rms(br) < 30.0:
                continue
            j0 = max(0, i + d - lt)
            j1 = min(len(mo_all), i + d + w + lt)
            bo = mo_all[j0:j1]
            if len(bo) < w:
                continue
            dl, cl = desfase(br, bo, min(lt + abs(i + d - j0), len(bo) - 1))
            aa, bb = solapar(br, bo, dl)
            den = float(np.dot(bb, bb))
            gl = float(np.dot(aa, bb)) / den if den > 0 else 0.0
            gdb = 20 * math.log10(abs(gl)) if gl else -math.inf
            if cl > 0.9:
                gs.append(gdb)
            print(f'{i / hz:8.2f}  {fdb(db(rms(br)))}  {1000.0 * (j0 + dl - i) / hz:+10.2f}  {cl:6.3f}  {gdb:+7.2f}  {db(rms(aa)) - db(rms(bb)):+7.2f}')
        if gs:
            print(f'trozos con corr > 0,9: {len(gs)}; g_dB p10 {np.percentile(gs, 10):+.2f}  p50 {np.median(gs):+.2f}  p90 {np.percentile(gs, 90):+.2f}')
    if a.bandas:
        br, bo = bandas(m_r, hz), bandas(m_o, hz)
        print('# espectro (Welch, mezcla mono) por bandas de octava: centro_Hz  REF_dB  OTRO_dB  dif_dB (REF − OTRO)')
        for (c, er), (_, eo) in zip(br, bo):
            print(f'{c:8.0f}  {er:7.1f}  {eo:7.1f}  {er - eo:+6.1f}')
    return 0


def orden_mezcla(a):
    hz_m, mu = cargar(a.dtk)
    hz_e, ef = cargar(a.dsp)
    ef48 = a_frecuencia(ef, hz_e, hz_m)
    n = min(len(mu), len(ef48))
    mu, ef48 = tramo(mu[:n], hz_m, a.desde, a.hasta), tramo(ef48[:n], hz_m, a.desde, a.hasta)
    hz = hz_m
    w = int(round(a.ventana * hz))
    umbral = 32768.0 * 10 ** (a.umbral / 20.0)
    clases = {'solo_musica': [], 'solo_efectos': [], 'juntos': [], 'silencio': []}
    for i in range(0, len(mu) - w + 1, w):
        em, ee = rms(mu[i:i + w].ravel()), rms(ef48[i:i + w].ravel())
        k = ('juntos' if ee >= umbral else 'solo_musica') if em >= umbral else ('solo_efectos' if ee >= umbral else 'silencio')
        clases[k].append((i / hz, em, ee))
    # la suma como la consola: la DSP sale saturada a 16 bits (ya lo está en el WAV) y la AI suma la música; sat16
    suma = np.round(ef48) + mu
    print(f'# mezcla: DSP {a.dsp} ({hz_e} Hz) + DTK {a.dtk} ({hz_m} Hz); {len(mu) / hz:.2f} s; ventanas de {1000 * a.ventana:g} ms, umbral {a.umbral:g} dBFS')
    print(f'RMS global (dos canales): música {fdb(db(rms(mu.ravel())))}  efectos {fdb(db(rms(ef48.ravel())))} dBFS;  '
          f'picos música {fdb(db(np.abs(mu).max()))}  efectos (32 kHz) {fdb(db(np.abs(ef).max()))}')
    print(f'recortes: DSP (en su WAV a 32 kHz) {recortes(ef)};  la suma sat16 a 48 kHz: {int((np.abs(suma) > 32767).sum())} muestras')
    for k in ('solo_musica', 'solo_efectos', 'juntos', 'silencio'):
        v = clases[k]
        if not v:
            print(f'{k:<13} 0 ventanas')
            continue
        em = np.array([x[1] for x in v])
        ee = np.array([x[2] for x in v])
        txt = f'{k:<13} {len(v):6d} ventanas ({len(v) * a.ventana:7.1f} s): música p50 {fdb(db(float(np.median(em))))}  efectos p50 {fdb(db(float(np.median(ee))))}'
        txt += f'  | música p90 {fdb(db(float(np.percentile(em, 90))))}  efectos p90 {fdb(db(float(np.percentile(ee, 90))))}'
        if k == 'juntos':
            rel = 20 * np.log10(ee / em)
            txt += f'  | efectos − música: p10 {np.percentile(rel, 10):+.1f}  p50 {np.median(rel):+.1f}  p90 {np.percentile(rel, 90):+.1f} dB'
        print(txt)
    # relación de energía (RMS) en todo lo que suena
    em = rms(mu.ravel())
    ee = rms(ef48.ravel())
    if em > 0 and ee > 0:
        print(f'efectos − música (RMS de todo el tramo): {20 * math.log10(ee / em):+.2f} dB')
    if a.tabla:
        print('# t_s  musica_dBFS  efectos_dBFS  clase')
        todas = sorted((x[0], x[1], x[2], k) for k, v in clases.items() for x in v)
        for t, em, ee, k in todas:
            print(f'{t:8.2f}  {fdb(db(em))}  {fdb(db(ee))}  {k}')
    return 0


# RKO (22/11/26 20:14) — T8.18 (C): «mezclar»: la mezcla de dos volcados (DSP + DTK) como la AI: la DSP (32 029 Hz) llevada a 48 043 Hz y sumada a la
# música con saturación a 16 bits. Para escuchar los volcados de Dolphin lado a lado con el WAV del port. Remuestreo: «hermite» = Hermite cúbico
# con las derivadas por diferencias centradas de 5 puntos (6 muestras, 3.er orden: la familia que usa Dolphin según su comentario, que cita a
# Niemitalo 2001; aquí deducido de la definición, no copiado) o «poly» (resample_poly de scipy).
def hermite6(x, num, den):
    """remuestrea x (n×c) por num/den con el Hermite de 6 puntos; t = k·den/num"""
    n = len(x)
    m = (n - 3) * num // den
    t = np.arange(m, dtype=np.float64) * den / num
    i = np.floor(t).astype(np.int64)
    f = (t - i)[:, None]
    xp = np.pad(x, ((2, 3), (0, 0)))
    y = [xp[i + 2 + k] for k in (-2, -1, 0, 1, 2, 3)]   # y[-2] … y[3]
    m0 = (y[0] - 8 * y[1] + 8 * y[3] - y[4]) / 12.0
    m1 = (y[1] - 8 * y[2] + 8 * y[4] - y[5]) / 12.0
    p0, p1 = y[2], y[3]
    f2, f3 = f * f, f * f * f
    return (2 * f3 - 3 * f2 + 1) * p0 + (f3 - 2 * f2 + f) * m0 + (-2 * f3 + 3 * f2) * p1 + (f3 - f2) * m1


def escribir_wav(ruta, x, hz):
    import struct
    d = np.clip(np.round(x), -32768, 32767).astype('<i2').tobytes()
    with open(ruta, 'wb') as fo:
        fo.write(b'RIFF' + struct.pack('<I', 36 + len(d)) + b'WAVEfmt ' + struct.pack('<IHHIIHH', 16, 1, 2, hz, hz * 4, 4, 16) +
                 b'data' + struct.pack('<I', len(d)) + d)


def orden_mezclar(a):
    hz_m, mu = cargar(a.dtk)
    hz_e, ef = cargar(a.dsp)
    if nominal(hz_e) == 32 and nominal(hz_m) == 48:
        ef48 = hermite6(ef, 3, 2) if a.remuestreo == 'hermite' else signal.resample_poly(ef, 3, 2, axis=0, window=('kaiser', 5.0))
    else:
        ef48 = a_frecuencia(ef, hz_e, hz_m)
    d = int(round(a.retardo_dsp * 48043))
    if d > 0:
        ef48 = np.concatenate((np.zeros((d, 2)), ef48))
    elif d < 0:
        ef48 = ef48[-d:]
    n = max(len(mu), len(ef48))
    mu = np.pad(mu, ((0, n - len(mu)), (0, 0)))
    ef48 = np.pad(ef48, ((0, n - len(ef48)), (0, 0)))
    x = np.clip(np.round(ef48), -32768, 32767) * a.g_dsp + mu * a.g_dtk
    rec = int((np.abs(x) > 32767).sum())
    escribir_wav(a.salida, x, 48043)
    print(f'mezclar: {a.salida}: {n / 48043:.2f} s a 48 043 Hz; remuestreo {a.remuestreo}; recortes de la suma {rec}')
    return 0


def orden_cola(a):
    hz, x = cargar(a.wav)
    m = tramo(x, hz, a.t, a.t + a.dur).mean(axis=1)
    if len(m) < hz * 0.05:
        print('cola: tramo demasiado corto', file=sys.stderr)
        return 1
    e = m * m
    sch = np.cumsum(e[::-1])[::-1]
    if sch[0] <= 0:
        print('cola: silencio')
        return 0
    edc = 10 * np.log10(np.maximum(sch / sch[0], 1e-30))

    def cruce(nivel):
        k = np.nonzero(edc <= nivel)[0]
        return k[0] / hz if len(k) else math.nan
    t5, t10, t25, t35 = cruce(-5), cruce(-10), cruce(-25), cruce(-35)
    print(f'# cola de {a.wav} desde {a.t:g} s, {a.dur:g} s (mezcla mono; Schroeder)')
    print(f'RMS del tramo {fdb(db(rms(m)))} dBFS; decaimiento: −10 dB a {1000 * t10:.0f} ms, −25 a {1000 * t25:.0f} ms, −35 a {1000 * t35:.0f} ms')
    edt = 6 * t10 if not math.isnan(t10) else math.nan
    t20 = 3 * (t25 - t5) if not (math.isnan(t25) or math.isnan(t5)) else math.nan
    print(f'EDT ≈ {edt:.2f} s;  RT60 (T20) ≈ {t20:.2f} s')
    ac = signal.fftconvolve(m, m[::-1], mode='full')[len(m) - 1:]
    ac = ac / ac[0]
    lo, hi = int(0.020 * hz), min(len(ac) - 1, int(0.600 * hz))
    pk, _ = signal.find_peaks(ac[lo:hi], distance=int(0.010 * hz))
    pk = pk + lo
    top = sorted(pk, key=lambda k: -ac[k])[:a.picos]
    print('# picos de la autocorrelación (20-600 ms): retardo_ms  valor')
    for k in sorted(top):
        print(f'{1000 * k / hz:9.1f}  {ac[k]:+.3f}')
    return 0


def main():
    ap = argparse.ArgumentParser(description='comparador de WAV (port frente a Dolphin): par, mezcla, cola. Solo lee')
    sub = ap.add_subparsers(dest='orden', required=True)
    p = sub.add_parser('par', help='alinear y comparar dos WAV')
    p.add_argument('ref')
    p.add_argument('otro')
    p.add_argument('--desde', type=float, default=None, help='segundo de inicio del tramo (en los dos, salvo --desde-otro)')
    p.add_argument('--hasta', type=float, default=None)
    p.add_argument('--desde-otro', type=float, default=None)
    p.add_argument('--hasta-otro', type=float, default=None)
    p.add_argument('--lag-max', type=float, default=5.0, help='desfase máximo buscado, s (5)')
    p.add_argument('--desfase', type=float, default=None, help='desfase dado (s), sin buscar')
    p.add_argument('--sin-inicio', action='store_true', help='buscar el desfase alrededor de 0 y no del primer instante que suena')
    p.add_argument('--ventana', type=float, default=1.0, help='s por ventana de la tabla (1; 0 = sin tabla)')
    p.add_argument('--lag-local', type=float, default=0.02, help='desfase local máximo por ventana, s (0,02)')
    p.add_argument('--bandas', action='store_true', help='espectro por bandas de octava')
    p.add_argument('--trozos', type=float, default=0.0, help='s por trozo: cada trozo de REF que suena, alineado por su cuenta (0 = no)')
    p.add_argument('--lag-trozo', type=float, default=2.0, help='búsqueda de cada trozo alrededor del desfase global, s (2)')
    m = sub.add_parser('mezcla', help='efectos frente a música en un mismo lado')
    m.add_argument('dsp')
    m.add_argument('dtk')
    m.add_argument('--desde', type=float, default=None)
    m.add_argument('--hasta', type=float, default=None)
    m.add_argument('--ventana', type=float, default=0.1, help='s por ventana (0,1)')
    m.add_argument('--umbral', type=float, default=-50.0, help='dBFS para «suena» (−50)')
    m.add_argument('--tabla', action='store_true', help='la tabla por ventanas')
    c = sub.add_parser('cola', help='la cola (reverb/eco) desde un instante')
    c.add_argument('wav')
    c.add_argument('--t', type=float, required=True)
    c.add_argument('--dur', type=float, default=2.0)
    c.add_argument('--picos', type=int, default=8)
    z = sub.add_parser('mezclar', help='escribe la mezcla DSP + DTK (como la AI) en un WAV a 48 043 Hz, para escuchar')
    z.add_argument('dsp')
    z.add_argument('dtk')
    z.add_argument('salida')
    z.add_argument('--remuestreo', choices=('hermite', 'poly'), default='hermite')
    z.add_argument('--retardo-dsp', type=float, default=0.0, help='s que se retrasa la DSP respecto a la música (0)')
    z.add_argument('--g-dsp', type=float, default=1.0)
    z.add_argument('--g-dtk', type=float, default=1.0)
    a = ap.parse_args()
    return {'par': orden_par, 'mezcla': orden_mezcla, 'cola': orden_cola, 'mezclar': orden_mezclar}[a.orden](a)


if __name__ == '__main__':
    sys.exit(main())
