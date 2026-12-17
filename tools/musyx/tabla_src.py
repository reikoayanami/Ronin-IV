#!/usr/bin/env python3
# RKO (20/11/26 01:17) — T8.16 (B): genera la TABLA PROPIA del remuestreo polifase de 4 taps del renderizador AX del host
# (port/src/audio/mx_voz_tabla.inc; ADR 007, decisión técnica 9: la ROM de coeficientes de la DSP NO se usa) y mide su respuesta.
#
# Diseño (documentado también en port/include/audio/mx_voz.h):
#   - 4 taps y 256 fases: la fase es (fracción de 16 bits) >> 8. Los 4 taps son las 4 últimas muestras de entrada x[k-3..k]
#     (las last_samples del _PB) y la salida cae entre x[k-2] y x[k-1], a la fracción f = fase/256: el tap t está a d = t - 1 - f
#     muestras de entrada del punto de salida.
#   - núcleo h(d) = fc·sinc(fc·d)·w(d/2), |d| < 2, con sinc(x) = sin(πx)/(πx) y w la ventana de Kaiser de β = BETAS[coefSelect] sobre [-1, 1].
#     (β = 5: probados 1,5-6 con --medir --beta=; 5 da la mejor SINAD mínima, ≥ 62 dB, y ≥ 47 dB de rechazo en [0,9;1,1]·Fin)
#     RKO (22/11/26 21:30) — T8.18 (D): un β POR TABLA (BETAS). La 1 (la que usa GNT4 siempre) pasa a β = 7,1: con β = 5 a los efectos
#     les faltaban agudos frente a Dolphin (−2 a −6 dB entre 8 y 13 kHz de salida; build/t818/orq/informe_c.md). β = 7,1 sale de AJUSTAR
#     por mínimos cuadrados la respuesta |H(F)| de esta familia a la MEDIDA de la tabla que usa Dolphin 2606 (su dsp_coef.bin libre, solo
#     leído para medir; nada copiado; build/t818/d/ajustar_beta.py): error ≤ 0,05 dB en F/Fin ∈ [0,05; 0,75]. Coincide con la ventana que
#     documenta el generador de esa tabla libre (Dolphin docs/DSP/free_dsp_rom/generate_coefs.py: Kaiser π·9/4 sobre sinc(0,75·x), «roughly
#     equivalent» a la DROM según su LEEME). Las tablas 0 y 2 se quedan en β = 5 (su mejor ajuste da 5,05 y 5,15: ya casan).
#     Precio: más imágenes por encima de la Nyquist de la entrada (−20 dB frente a −26 dB con un tono a 0,35·Fin), las mismas que Dolphin;
#     sin alias en GNT4 (relaciones 0x7800-0x9000 < 1: siempre sube de frecuencia).
#     fc es el corte en fracción de la Nyquist de la ENTRADA. Una tabla por coefSelect del _PB (MusyX: hwSetPolyPhaseFilter, 0-2;
#     por defecto 1): 0 → fc = 0,5, 1 → fc = 0,75, 2 → fc = 1,0 (los «8, 12 y 16 kHz» de la familia AX a 32 kHz de salida, aquí
#     relativos a la entrada porque la tabla no depende de la relación).
#   - cada fase se normaliza a ganancia 1 en continua (sin modulación de la continua entre fases) y se cuantiza a Q14 (s16) con la
#     suma EXACTA 16384 (el residuo del redondeo va al tap mayor). Con fc = 1 la fase 0 es [0, 16384, 0, 0]: relación 1,0 con la tabla
#     2 = las muestras tal cual.
#   - Q14 y no Q15: un tap de 1,0 no cabe en s16 Q15. En el C: (Σ c·x + 8192) >> 14 (suelo explícito) y saturación a s16.
# El fichero generado lleva su cabecera RKO con la hora de generación; el C solo lo incluye. Determinista: math de CPython (doble IEEE);
# la tabla se versiona, así que el libm del que la genera no afecta al port.
#
# Uso:  python3 tools/musyx/tabla_src.py            (escribe port/src/audio/mx_voz_tabla.inc)
#       python3 tools/musyx/tabla_src.py --medir    (solo mide la respuesta, sin escribir: necesita numpy; --beta=B prueba otro β en las 3)
#       python3 tools/musyx/tabla_src.py --comprobar (sale con 1 si el .inc versionado no es el que genera este guion)
import math
import os
import sys
import time

FASES = 256
TAPS = 4
_BETA_ARG = next((float(a.split('=')[1]) for a in sys.argv if a.startswith('--beta=')), None)   # solo para --medir
BETAS = (5.0, 7.1, 5.0) if _BETA_ARG is None else (_BETA_ARG,) * 3
BETA = BETAS[0]
CORTES = (0.5, 0.75, 1.0)
UNO = 1 << 14

RAIZ = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SALIDA = os.path.join(RAIZ, "port", "src", "audio", "mx_voz_tabla.inc")


def i0(x):
    """Bessel modificada de primera especie, orden 0 (serie)."""
    s, t, k = 1.0, 1.0, 1
    while True:
        t *= (x / (2.0 * k)) ** 2
        s += t
        if t < 1e-17 * s:
            return s
        k += 1


def nucleo(d, fc, beta=BETA):
    if abs(d) >= 2.0:
        return 0.0
    x = fc * d
    sinc = 1.0 if x == 0.0 else math.sin(math.pi * x) / (math.pi * x)
    u = d / 2.0
    w = i0(beta * math.sqrt(max(0.0, 1.0 - u * u))) / i0(beta)
    return fc * sinc * w


def fase_real(p, fc, beta=BETA):
    f = p / FASES
    c = [nucleo(t - 1 - f, fc, beta) for t in range(TAPS)]
    s = sum(c)
    return [v / s for v in c]


def fase_q14(p, fc, beta=BETA):
    c = fase_real(p, fc, beta)
    q = [int(math.floor(v * UNO + 0.5)) for v in c]
    r = UNO - sum(q)
    if r:
        m = max(range(TAPS), key=lambda i: (abs(c[i]), -i))
        q[m] += r
    assert sum(q) == UNO and all(-32768 <= v <= 32767 for v in q)
    return q


def tablas(betas=BETAS):
    return [[fase_q14(p, fc, b) for p in range(FASES)] for fc, b in zip(CORTES, betas)]


def texto(tab):
    hora = time.strftime("%d/%m/%y %H:%M")
    o = []
    o.append(f"/* RKO ({hora}) — T8.16 (B), T8.18 (D): GENERADO por tools/musyx/tabla_src.py (no editar a mano). Tabla propia del remuestreo polifase")
    o.append(f" * de 4 taps del renderizador AX del host: [coefSelect 0-2][fase 0-{FASES - 1}][tap 0-3], Q14, cada fase suma 16384.")
    o.append(f" * Kaiser β = {', '.join(str(b) for b in BETAS)} y cortes {', '.join(str(c) for c in CORTES)} de la Nyquist de la entrada (por coefSelect).")
    o.append(" * Diseño: port/include/audio/mx_voz.h y tools/musyx/tabla_src.py. */")
    o.append(f"static const int16_t mxv_src_tabla[{len(CORTES)}][{FASES}][{TAPS}] = {{")
    for k, t in enumerate(tab):
        o.append(f"    {{ /* coefSelect {k}: fc = {CORTES[k]}, β = {BETAS[k]} */")
        for p in range(0, FASES, 4):
            fila = " ".join("{%6d,%6d,%6d,%6d}," % tuple(t[p + i]) for i in range(4))
            o.append("        " + fila)
        o.append("    },")
    o.append("};")
    return "\n".join(o) + "\n"


def cuerpo(s):
    """el .inc sin su primera línea (la hora)"""
    return s.split("\n", 1)[1]


# ---------------------------------------------------------------- medida
def src_entero(x, ratio, tab, frac0=0):
    """el algoritmo del C (mx_voz.c, mxv_src_4taps): salida primero, luego avanza; historial de 4"""
    h = [0, 0, 0, 0]
    pos = 0
    frac = frac0
    out = []
    n_out = int((len(x) - 8) * 65536 // ratio)
    for _ in range(n_out):
        c = tab[frac >> 8]
        acc = c[0] * h[0] + c[1] * h[1] + c[2] * h[2] + c[3] * h[3] + 8192
        y = acc >> 14
        out.append(max(-32768, min(32767, y)))
        frac += ratio
        while frac >= 65536:
            frac -= 65536
            h = h[1:] + [x[pos]]
            pos += 1
    return out


def medir():
    import numpy as np

    print(f"tabla: {FASES} fases × {TAPS} taps, Kaiser β={BETAS}, Q14")
    tab = tablas()
    for k, fc in enumerate(CORTES):
        # la respuesta del prototipo cuantizado: h(d) en la rejilla d = -2 + j/FASES, j = 0..4·FASES-1
        hq = np.zeros(TAPS * FASES)
        for p in range(FASES):
            for t in range(TAPS):
                d = t - 1 - p / FASES
                j = int(round((d + 2) * FASES))
                if 0 <= j < TAPS * FASES:
                    hq[j] = tab[k][p][t] / UNO
        N = 1 << 18
        H = np.abs(np.fft.rfft(hq, N)) / FASES  # ganancia 1 en continua
        F = np.arange(len(H)) * FASES / N        # en unidades de la frecuencia de entrada
        def g(f):
            return 20 * np.log10(H[int(round(f * N / FASES))] + 1e-30)
        paso = ", ".join(f"{f:.2f}:{g(f):+.2f}" for f in (0.05, 0.1, 0.2, 0.3, 0.4, 0.45))
        para = 20 * np.log10(H[F >= 0.75].max() + 1e-30)
        para2 = 20 * np.log10(H[(F >= 0.9) & (F <= 1.1)].max() + 1e-30)
        print(f"coefSelect {k} (fc={fc}, β={BETAS[k]}): ganancia dB en f/Fin {{{paso}}}; máx. ≥0,75·Fin {para:+.1f} dB; máx. en [0,9;1,1]·Fin {para2:+.1f} dB")
        # seno a 1 kHz en 32 029 Hz por el algoritmo entero, a varias relaciones: SINAD a la salida
        for ratio_f in (0.5, 0.75, 1.0, 1.0 + 1 / 3000, 1.5, 2.0):
            ratio = int(round(ratio_f * 65536))
            fin = 32029.0
            f0 = 1000.0 if ratio_f <= 1.0 else 1000.0 / ratio_f * 0.9
            n = 40000
            x = [int(round(12000 * math.sin(2 * math.pi * f0 * i / fin))) for i in range(n)]
            y = np.array(src_entero(x, ratio, tab[k]), dtype=float)[200:-200]
            fo = f0 * ratio / 65536  # en la salida (también a 32 029 Hz: la DSP de MusyX)
            ii = np.arange(len(y))
            A = np.column_stack([np.sin(2 * np.pi * fo / fin * ii), np.cos(2 * np.pi * fo / fin * ii), np.ones(len(y))])
            sol, *_ = np.linalg.lstsq(A, y, rcond=None)
            res = y - A @ sol
            amp = math.hypot(sol[0], sol[1])
            sinad = 20 * math.log10((amp / math.sqrt(2)) / (res.std() + 1e-12))
            print(f"    relación {ratio_f:.5f}: seno {f0:.0f} Hz → amplitud {amp / 12000:.4f}, SINAD {sinad:.1f} dB")


def main():
    # RKO (20/11/26 01:57) — T8.16 (R): una opción desconocida (p. ej. --help) no reescribe el .inc versionado
    malas = [a for a in sys.argv[1:] if a not in ("--comprobar", "--medir") and not a.startswith("--beta=")]
    if malas:
        print("opción desconocida: %s (uso: tabla_src.py [--comprobar | --medir] [--beta=B])" % " ".join(malas))
        return 2
    tab = tablas()
    s = texto(tab)
    if "--comprobar" in sys.argv:
        try:
            with open(SALIDA, encoding="utf-8") as f:
                actual = f.read()
        except OSError:
            print("falta", SALIDA)
            return 1
        if cuerpo(actual) != cuerpo(s):
            print("mx_voz_tabla.inc no es el que genera tabla_src.py")
            return 1
        print("mx_voz_tabla.inc OK")
        return 0
    if "--medir" in sys.argv:
        # RKO (22/11/26 21:30) — T8.18 (D): --medir ya NO reescribe el .inc (con --beta= lo cambiaba sin querer: la lección de T8.16)
        medir()
        return 0
    if _BETA_ARG is not None:
        print("--beta= solo vale con --medir (no se escribe una tabla de prueba)")
        return 2
    with open(SALIDA, "w", encoding="utf-8") as f:
        f.write(s)
    print("escrito", SALIDA)
    return 0


if __name__ == "__main__":
    sys.exit(main())
