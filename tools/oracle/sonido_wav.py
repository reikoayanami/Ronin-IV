#!/usr/bin/env python3
# RKO (22/11/26 20:16) — T8.18 (A): los WAV del volcado de audio de Dolphin 2606 (tools/oracle/sonido_dolphin.sh).
#   sonido_wav.py juntar DIR_AUDIO SALIDA   junta los <ID>_<fecha>_{dsp,dtk}dump[N].wav de Dolphin: Dolphin abre un fichero nuevo
#       cada vez que cambia la frecuencia de la AI (WaveFile.cpp AddStereoSamplesBE: «{basename}{índice}.wav») y, si se le para a
#       la fuerza, deja en la cabecera el tamaño provisional (100 MB): aquí el tamaño sale del fichero. Escribe SALIDA/wav.tsv (tipo,
#       fichero, frecuencia de la cabecera, muestras, primera muestra acumulada desde el arranque del sonido) y SALIDA/dsp.wav y
#       SALIDA/dtk.wav con el tramo final a la frecuencia de la AI (cabecera 32029 / 48043 Hz, como los WAV del port; la de Dolphin
#       dice 32028 / 48042 = la parte entera de 108 MHz / 3372 y / 2248). Los originales no se tocan.
#   sonido_wav.py comparar A.wav B.wav      iguales byte a byte en los datos o la primera muestra distinta (determinismo)
#   sonido_wav.py parecido A.wav B.wav [DESDE HASTA]   (RKO 22/11/26 20:31) A frente a B en segundos [DESDE, HASTA): desfase por
#       correlación (±0,5 s), ganancia B/A por mínimos cuadrados, SNR del resto (dB) y RMS de cada uno (HLE frente a LLE)
#   sonido_wav.py info F.wav                frecuencia, canales, muestras, pico, RMS y cuántas muestras no son cero
import array
import hashlib
import math
import os
import re
import sys

FREC = {"dsp": 32029, "dtk": 48043}   # 54 MHz/1686 y 54 MHz/1124 redondeadas (las de la AI, docs/f8/audio.md §2)


def leer(p):
    """→ (frecuencia, canales, bits, datos) de un WAV PCM; el tamaño de «data» sale del fichero si la cabecera es provisional."""
    b = open(p, "rb").read()
    if b[:4] != b"RIFF" or b[8:12] != b"WAVE":
        raise SystemExit(f"{p}: no es un WAV")
    i, fmt, data = 12, None, None
    while i + 8 <= len(b):
        cid, n = b[i:i + 4], int.from_bytes(b[i + 4:i + 8], "little")
        if cid == b"fmt ":
            fmt = b[i + 8:i + 8 + n]
        elif cid == b"data":
            data = b[i + 8:min(len(b), i + 8 + n)]
            break
        i += 8 + n + (n & 1)
    if fmt is None or data is None:
        raise SystemExit(f"{p}: sin fmt o data")
    ch, frec, bits = int.from_bytes(fmt[2:4], "little"), int.from_bytes(fmt[4:8], "little"), int.from_bytes(fmt[14:16], "little")
    if bits != 16:
        raise SystemExit(f"{p}: {bits} bits")
    data = data[:len(data) - len(data) % (2 * ch)]
    return frec, ch, bits, data


def escribir(p, frec, data, ch=2):
    with open(p, "wb") as f:
        f.write(b"RIFF" + (36 + len(data)).to_bytes(4, "little") + b"WAVEfmt " + (16).to_bytes(4, "little"))
        f.write((1).to_bytes(2, "little") + ch.to_bytes(2, "little") + frec.to_bytes(4, "little"))
        f.write((frec * 2 * ch).to_bytes(4, "little") + (2 * ch).to_bytes(2, "little") + (16).to_bytes(2, "little"))
        f.write(b"data" + len(data).to_bytes(4, "little") + data)


def juntar(d, out):
    filas = []
    for tipo in ("dsp", "dtk"):
        fs = []
        for n in os.listdir(d):
            m = re.match(rf"^(.*)_{tipo}dump(\d*)\.wav$", n)
            if m:
                fs.append((int(m.group(2) or 0), n))
        fs.sort()
        acum, partes = 0, []
        for _, n in fs:
            frec, ch, _, data = leer(os.path.join(d, n))
            ns = len(data) // (2 * ch)
            filas.append((tipo, n, frec, ns, acum))
            partes.append((frec, data))
            acum += ns
        if not partes:
            print(f"!! sin volcado {tipo} en {d}")
            continue
        # el tramo final a la frecuencia de la AI: los ficheros del final con la misma frecuencia que el último
        k = len(partes)
        while k > 0 and partes[k - 1][0] == partes[-1][0]:
            k -= 1
        data = b"".join(p[1] for p in partes[k:])
        escribir(os.path.join(out, f"{tipo}.wav"), FREC[tipo], data)
        ini = sum(len(p[1]) for p in partes[:k]) // 4
        print(f"{tipo}.wav: {len(data) // 4} muestras a {partes[-1][0]} Hz (cabecera de Dolphin) desde la muestra {ini} del volcado; "
              f"{len(partes)} fichero(s); md5 datos {hashlib.md5(data).hexdigest()}")
    with open(os.path.join(out, "wav.tsv"), "w") as f:
        f.write("tipo\tfichero\tfrec_cabecera\tmuestras\tprimera\n")
        for r in filas:
            f.write("\t".join(map(str, r)) + "\n")


def comparar(a, b):
    fa, _, _, da = leer(a)
    fb, _, _, db = leer(b)
    if da == db:
        print(f"IGUALES: {len(da) // 4} muestras, md5 {hashlib.md5(da).hexdigest()}")
        return 0
    n = min(len(da), len(db))
    i = next((k for k in range(0, n, 4) if da[k:k + 4] != db[k:k + 4]), n)
    print(f"DISTINTOS: {len(da) // 4} y {len(db) // 4} muestras; primera distinta {i // 4} ({i / 4 / FREC['dtk']:.3f} s a 48 kHz, "
          f"{i / 4 / FREC['dsp']:.3f} s a 32 kHz)")
    return 1


def info(p):
    frec, ch, _, data = leer(p)
    a = array.array("h", data)
    if sys.byteorder != "little":
        a.byteswap()
    pico = max((abs(x) for x in a), default=0)
    rms = math.sqrt(sum(x * x for x in a) / len(a)) if a else 0.0
    nz = sum(1 for x in a if x)
    print(f"{p}: {frec} Hz, {ch} canales, {len(a) // ch} muestras ({len(a) / ch / frec:.2f} s), pico {pico}, RMS {rms:.1f}, "
          f"no cero {nz} de {len(a)}, md5 datos {hashlib.md5(data).hexdigest()}")


def parecido(a, b, desde=None, hasta=None):
    import numpy as np
    fa, _, _, da = leer(a)
    fb, _, _, db = leer(b)
    x = np.frombuffer(da, "<i2").reshape(-1, 2).astype(np.float64)
    y = np.frombuffer(db, "<i2").reshape(-1, 2).astype(np.float64)
    i0 = int((desde or 0) * fa); i1 = int(hasta * fa) if hasta else min(len(x), len(y))
    i1 = min(i1, len(x), len(y))
    xs, ys = x[i0:i1].sum(1), y[i0:i1].sum(1)
    n = 1 << int(np.ceil(np.log2(2 * len(xs))))
    c = np.fft.irfft(np.fft.rfft(ys, n) * np.conj(np.fft.rfft(xs, n)), n)
    m = int(0.5 * fa)
    lags = np.r_[np.arange(0, m + 1), np.arange(-m, 0)]
    vals = np.r_[c[:m + 1], c[-m:]]
    lag = int(lags[np.argmax(vals)])
    if lag >= 0: xa, ya = x[i0:i1 - lag], y[i0 + lag:i1]
    else: xa, ya = x[i0 - lag:i1], y[i0:i1 + lag]
    g = float((xa * ya).sum() / max((xa * xa).sum(), 1e-9))
    r = ya - g * xa
    snr = 10 * np.log10(max((ya * ya).sum(), 1e-9) / max((r * r).sum(), 1e-9))
    rms = lambda v: float(np.sqrt((v * v).mean())) if len(v) else 0.0
    ig = int(np.sum(xa != ya))
    print(f"desfase {lag} muestras ({lag / fa * 1000:.2f} ms); ganancia B/A {g:.4f} ({20 * np.log10(abs(g) or 1e-9):+.2f} dB); "
          f"SNR del resto {snr:.1f} dB; RMS A {rms(xa):.1f} B {rms(ya):.1f}; muestras distintas (tras el desfase) {ig} de {xa.size}")


if __name__ == "__main__":
    if len(sys.argv) == 4 and sys.argv[1] == "juntar":
        juntar(sys.argv[2], sys.argv[3])
    elif len(sys.argv) == 4 and sys.argv[1] == "comparar":
        sys.exit(comparar(sys.argv[2], sys.argv[3]))
    elif len(sys.argv) in (4, 6) and sys.argv[1] == "parecido":
        parecido(sys.argv[2], sys.argv[3], *(float(x) for x in sys.argv[4:6]))
    elif len(sys.argv) == 3 and sys.argv[1] == "info":
        info(sys.argv[2])
    else:
        print(__doc__ or open(__file__).read().split("import array")[0])
        sys.exit(2)
