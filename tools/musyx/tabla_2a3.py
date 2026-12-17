#!/usr/bin/env python3
# RKO (20/11/26 07:00) — T8.17 (B): genera la TABLA PROPIA del remuestreo 2 → 3 de los efectos de MusyX en la salida del host (de 32 029 Hz, la DSP,
# a 48 043 Hz, la AI; port/src/audio/efectos_2a3.inc, la usa port/src/audio/efectos.c) y mide su respuesta frente a la interpolación lineal
# de T8.16 (que sigue disponible con SCON4_AUDIO_REMUESTREO=lineal).
#
# Diseño (documentado también en port/include/audio/efectos.h):
#   - 2 → 3 exacto (54 MHz/1686 → 54 MHz/1124): un prototipo FIR a 3 × 32 029 = 96 087 Hz, de N = 97 taps simétricos (j = 0..96, centro
#     en 48), sinc de corte FC (fracción de la Nyquist de la ENTRADA, 16 014,5 Hz) con ventana de Kaiser β = BETA y ganancia 3 (la del
#     relleno con ceros). La salida m está en el índice 2m del prototipo y la entrada k en el 3k: y[m] = Σ_k x[k]·h[2m − 3k]. La fase de la
#     salida es p = 2m mod 3 (0, 2, 1, 0, 2, 1…: 240 salidas por bloque de 160 entradas, el mismo dibujo en cada bloque) y usa los taps
#     h[p + 3i] (33, 32 y 32) sobre las entradas k0 − i, con k0 = (2m − p)/3 la más nueva.
#   - cada fase se cuantiza a Q15 (s16; el tap mayor, ≈ 0,92, cabe) con la suma EXACTA 32768 (el residuo del redondeo va al tap mayor):
#     ganancia 1 en continua en las tres fases, sin modulación de la continua. En el C: y = suelo((Σ c·x + 16384) / 32768) en 64 bits, sin
#     saturar (lo que pase de 16 bits lo satura la suma con la música, donde la consola satura: efectos.h).
#   - retardo del grupo: (N − 1)/2 = 48 muestras del prototipo = 24 muestras de salida EXACTAS (N − 1 múltiplo de 4): el C escribe cada
#     bloque 24 muestras antes y el remuestreo no añade retardo (la salida m cae en la entrada 2m/3).
#   - FC = 0,92 (14,7 kHz) y β = 7: banda pasante hasta ≈ 12,5 kHz (las muestras de GNT4 son de 15-18 kHz con el corte de coefSelect 1 a
#     ≈ 5-6 kHz: casi nada por encima), imágenes (32 029 − f) rechazadas ≥ 70 dB desde ≈ 17 kHz. Medido con --medir.
# El fichero generado lleva su cabecera RKO con la hora de generación; el C solo lo incluye. Determinista: math de CPython (doble IEEE);
# la tabla se versiona, así que el libm del que la genera no afecta al port.
#
# Uso:  python3 tools/musyx/tabla_2a3.py             (escribe port/src/audio/efectos_2a3.inc)
#       python3 tools/musyx/tabla_2a3.py --medir     (SOLO mide la respuesta, la de la tabla y la de la lineal; necesita numpy)
#       python3 tools/musyx/tabla_2a3.py --comprobar (sale con 1 si el .inc versionado no es el que genera este guion)
#       Cualquier otra opción: el uso, y no escribe nada.
import math
import os
import sys
import time

N = 97
CENTRO = (N - 1) // 2
FC = 0.92
BETA = 7.0
UNO = 1 << 15
FASES = 3
TAPS = (N + 2) // 3  # 33 (las fases 1 y 2 llevan un 0 al final)
FIN = 32029.0

RAIZ = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SALIDA = os.path.join(RAIZ, "port", "src", "audio", "efectos_2a3.inc")


def i0(x):
    """Bessel modificada de primera especie, orden 0 (serie)."""
    s, t, k = 1.0, 1.0, 1
    while True:
        t *= (x / (2.0 * k)) ** 2
        s += t
        if t < 1e-17 * s:
            return s
        k += 1


def prototipo():
    """h[j] real, ganancia 3 en continua (a la frecuencia del prototipo, 3·Fin; corte FC·Fin/2 → FC/3 de su Nyquist)"""
    wc = FC / 3.0
    h = []
    for j in range(N):
        d = j - CENTRO
        x = wc * d
        sinc = 1.0 if d == 0 else math.sin(math.pi * x) / (math.pi * x)
        u = d / CENTRO
        w = i0(BETA * math.sqrt(max(0.0, 1.0 - u * u))) / i0(BETA)
        h.append(3.0 * wc * sinc * w)
    return h


def tabla():
    """[fase][tap] en Q15, cada fase suma 32768"""
    h = prototipo()
    t = []
    for p in range(FASES):
        c = [h[p + 3 * i] if p + 3 * i < N else 0.0 for i in range(TAPS)]
        s = sum(c)
        q = [int(round(v / s * UNO)) for v in c]
        k = max(range(TAPS), key=lambda i: abs(q[i]))
        q[k] += UNO - sum(q)
        t.append(q)
    return t


def texto(t):
    hora = time.strftime("%d/%m/%y %H:%M")
    s = [f"/* RKO ({hora}) — T8.17 (B): GENERADO por tools/musyx/tabla_2a3.py (no editar a mano). Tabla propia del remuestreo 2 → 3 de los",
         f" * efectos (32 029 → 48 043 Hz): [fase 0-2][tap 0-{TAPS - 1}], Q15, cada fase suma 32768; el tap i de la fase p multiplica la entrada",
         f" * k0 − i. Prototipo de {N} taps a 3·32 029 Hz, Kaiser β = {BETA}, corte {FC} de la Nyquist de la entrada; retardo 24 salidas. */",
         f"#define AU_FX_2A3_TAPS {TAPS}",
         f"static const int16_t au_fx_2a3_tabla[3][{TAPS}] = {{"]
    for p in range(FASES):
        s.append(f"    {{ /* fase {p} */")
        for i in range(0, TAPS, 11):
            s.append("        " + " ".join(f"{v:6d}," for v in t[p][i:i + 11]))
        s.append("    },")
    s.append("};")
    return "\n".join(s) + "\n"


def cuerpo(s):
    """el .inc sin su primera línea (la hora)"""
    return s.split("\n", 1)[1]


# ---------------------------------------------------------------- el algoritmo del C (efectos.c) y la medida
def fir_entero(x, t):
    """y[m] para m = 0..1,5·len(x)−1, con historia a cero: como el C (suelo de (acc + 16384) >> 15)"""
    y = []
    for m in range(len(x) * 3 // 2):
        p = (2 * m) % 3
        k0 = (2 * m - p) // 3
        acc = 16384
        for i in range(TAPS):
            k = k0 - i
            if 0 <= k < len(x):
                acc += t[p][i] * x[k]
        y.append(acc >> 15)  # >> de Python = suelo
    return y


def lineal_entero(x):
    """la de T8.16 (efectos.c colocar): salida m en la entrada −1 + 2m/3, división entera de C (trunca hacia 0)"""
    def cdiv(a, b):
        q = abs(a) // abs(b)
        return q if (a >= 0) == (b > 0) else -q
    y = []
    xp = [0] + list(x)
    for m in range(len(x) * 3 // 2):
        k, fr = (2 * m) // 3, (2 * m) % 3
        y.append(xp[k] if fr == 0 else cdiv(xp[k] * (3 - fr) + xp[k + 1] * fr, 3))
    return y


def medir():
    import numpy as np

    t = tabla()
    fout = 1.5 * FIN
    print(f"tabla 2 → 3: prototipo de {N} taps, FC = {FC}, Kaiser β = {BETA}, Q15; taps por fase {TAPS}; sumas {[sum(r) for r in t]}")
    # respuesta del prototipo cuantizado (el que se usa: la fase p da los taps p + 3i)
    hq = np.zeros(N)
    for p in range(FASES):
        for i in range(TAPS):
            if p + 3 * i < N:
                hq[p + 3 * i] = t[p][i] / UNO
    M = 1 << 18
    H = np.abs(np.fft.rfft(hq, M)) / 3.0
    F = np.arange(len(H)) * 3 * FIN / M

    def g(f):
        return 20 * np.log10(H[int(round(f * M / (3 * FIN)))] + 1e-30)
    # la lineal como filtro: triángulo de 5 taps a 3·Fin (1/3, 2/3, 1, 2/3, 1/3)
    hl = np.array([1, 2, 3, 2, 1]) / 3.0
    HL = np.abs(np.fft.rfft(hl, M)) / 3.0

    def gl(f):
        return 20 * np.log10(HL[int(round(f * M / (3 * FIN)))] + 1e-30)
    print("respuesta (dB) en la banda pasante: f (Hz)  tabla  lineal")
    for f in (1000, 4000, 8000, 10000, 12000, 13000, 14000, 15000, 16000):
        print(f"    {f:6d}  {g(f):+7.2f}  {gl(f):+7.2f}")
    print("imágenes (32 029 − f) que llegan a la salida (dB, la peor en la banda):")
    for a, b in ((16014.5, 17000), (17000, 18000), (18000, 20000), (20000, 24021)):
        sel = (F >= a) & (F <= b)
        print(f"    {a:7.0f}-{b:7.0f} Hz: tabla {20 * np.log10(H[sel].max() + 1e-30):+7.1f}  lineal {20 * np.log10(HL[sel].max() + 1e-30):+7.1f}")
    sel = F >= 24021.5  # lo que se pliega al diezmar por 2 (por encima de la Nyquist de salida)
    print(f"    > 24 021 Hz (se pliega): tabla {20 * np.log10(H[sel].max() + 1e-30):+7.1f}  lineal {20 * np.log10(HL[sel].max() + 1e-30):+7.1f}")
    # senos por el algoritmo entero: SINAD (todo lo que no es el seno) a 48 043 Hz
    print("senos por el C (amplitud 12 000; SINAD = seno / resto, en la salida a 48 043 Hz):")
    for f0 in (440.0, 1000.0, 3000.0, 6000.0, 10000.0, 14000.0):
        n = 32029
        x = [int(round(12000 * math.sin(2 * math.pi * f0 * i / FIN))) for i in range(n)]
        res_t = []
        for nombre, y in (("tabla", fir_entero(x, t)), ("lineal", lineal_entero(x))):
            y = np.array(y[600:-600], dtype=float)
            ii = np.arange(len(y)) + 600
            A = np.column_stack([np.sin(2 * np.pi * f0 / fout * ii), np.cos(2 * np.pi * f0 / fout * ii), np.ones(len(y))])
            sol, *_ = np.linalg.lstsq(A, y, rcond=None)
            r = y - A @ sol
            amp = math.hypot(sol[0], sol[1])
            res_t.append(f"{nombre} amplitud {amp / 12000:.4f} SINAD {20 * math.log10((amp / math.sqrt(2)) / (r.std() + 1e-12)):5.1f} dB")
        print(f"    {f0:6.0f} Hz: " + "; ".join(res_t))
    # el retardo: un impulso en la entrada k cae (con la colocación del C, 24 antes) en la salida 1,5·k
    x = [0] * 400
    x[200] = 30000
    y = fir_entero(x, t)
    pico = max(range(len(y)), key=lambda i: abs(y[i]))
    print(f"impulso en la entrada 200: pico en la salida {pico} (− 24 = {pico - 24}; 1,5·200 = 300), valor {y[pico]}, "
          f"sobreoscilación máx. {min(y) / 30000:+.3f}")
    # escalón saturado (lo peor para la saturación posterior): sobreoscilación
    x = [0] * 200 + [32767] * 400
    y = fir_entero(x, t)
    print(f"escalón de 0 a 32767: máx. {max(y)} ({max(y) / 32767:.4f}), mín. {min(y)}")


def main():
    malas = [a for a in sys.argv[1:] if a not in ("--comprobar", "--medir")]
    if malas:
        print("opción desconocida: %s (uso: tabla_2a3.py [--comprobar | --medir]); no se escribe nada" % " ".join(malas))
        return 2
    t = tabla()
    s = texto(t)
    if "--medir" in sys.argv:
        medir()
        return 0
    if "--comprobar" in sys.argv:
        try:
            with open(SALIDA, encoding="utf-8") as f:
                actual = f.read()
        except OSError:
            print("falta", SALIDA)
            return 1
        if cuerpo(actual) != cuerpo(s):
            print("efectos_2a3.inc no es el que genera tabla_2a3.py")
            return 1
        print("efectos_2a3.inc OK")
        return 0
    with open(SALIDA, "w", encoding="utf-8") as f:
        f.write(s)
    print("escrito", SALIDA)
    return 0


if __name__ == "__main__":
    sys.exit(main())
