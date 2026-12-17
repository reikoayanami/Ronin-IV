#!/usr/bin/env python3
# RKO (06/11/26 07:59) — T7.16 (C): de una partida grabada en el port (--grabar / SCON4_PAD_RECORD) a una tabla ANCLADA que reproduce
# lo mismo en Dolphin (T-DOL, @pad_replay) y en el port, para comparar los dos lados con lo que jugó el usuario (la pausa, T7.15).
#
# La sesión se juega con un guion de «sesión» (tools/pad/ssim/sesion_*.pad): la tabla anclada lleva el juego hasta la última ancla
# (p. ej. los luchadores libres, mem=0x80243A20,1) y en cuanto acaba («guion anclado y después vivo», port/src/input/entrada.c)
# manda el mando del usuario. La grabación tiene TODAS las filas inyectadas por frame absoluto; la última ancla se dispara en el
# mismo frame F en la sesión y en cualquier reproducción del guion solo (antes de F, la entrada es la de la tabla), así que:
#   tabla = las anclas y acciones del guion de sesión (sin su espera final) + las filas grabadas desde F, relativas a esa ancla,
#           con las palabras tal cual (botones, sticks, palanca C y gatillos: nada pasa por el texto de padgen).
# Dolphin absorbe sus cargas en las anclas; desde la última, el desfase es 0 (medido en los combates de T7.16).
#
# Uso: grabacion.py SESION.pad GRABACION.tsv --F F [--salida BASE]
#      grabacion.py SESION.pad GRABACION.tsv --port-err ERR [--salida BASE]   (ERR = stderr de la sesión o de una reproducción
#                                                                               del guion: la línea «ANCLA k f=F» de la última)
#   Salida: BASE.anc (texto, SCON4_PAD_REPLAY del port) y BASE.bin (ANC2, para tdol_anclado.sh); un resumen en stderr.
#   Avisos: palabras de puerto (w2, analógicos/err) o de canales (w12) de la grabación distintas de las de la cabecera P del guion
#   (el binario solo tiene una cabecera: en el port, la grabación tal cual sigue siendo la referencia exacta).
# Comprobación recomendada: el port con BASE.anc y con la grabación (SCON4_PAD_REPLAY) dan las mismas columnas 6 y 7 de
# SCON4_PAD_LOG (build/t716/c/sesion/prueba.sh lo hace con un mando virtual).
import argparse
import os
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "pad"))
import padgen  # noqa: E402


def leer_grabacion(ruta):
    filas = {}
    for ln in open(ruta):
        if ln.startswith("#") or not ln.strip(): continue
        v = [int(x, 16) for x in ln.split()]
        if len(v) != 14: raise SystemExit(f"grabacion: fila con {len(v)} campos (esperaba 14): {ln.strip()[:80]}")
        filas[v[0]] = v[1:]
    return filas


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("sesion"); ap.add_argument("grabacion")
    ap.add_argument("--F", type=int, help="frame de la última ancla en el port")
    ap.add_argument("--port-err", help="stderr con las líneas ANCLA (de la sesión o de una reproducción del guion)")
    ap.add_argument("--salida", help="base de los ficheros de salida (por defecto, la grabación sin .tsv + _anclada)")
    a = ap.parse_args()
    script = [ln for ln in open(a.sesion).read().splitlines()]
    bloques, ports = padgen.build_anclada(script)
    if len(bloques) < 2: raise SystemExit("grabacion: el guion de sesión no tiene anclas")
    kult = len(bloques) - 2
    F = a.F
    if F is None and a.port_err:
        for ln in open(a.port_err, errors="replace"):
            m = re.match(rf"ANCLA {kult} f=(\d+)", ln)
            if m: F = int(m.group(1))
    if F is None: raise SystemExit(f"grabacion: falta el frame de la última ancla ({kult}): --F o --port-err con «ANCLA {kult} f=…»")
    filas = leer_grabacion(a.grabacion)
    w2, w12 = padgen.words_p(ports)
    ult = max(filas)
    # las acciones del guion tras la última ancla (la espera final de la sesión): se quitan; desde F manda la grabación
    bloques[-1] = (bloques[-1][0], [])
    anclas = [b[0] for b in bloques[1:]]
    segs = [(k - 1, d, h, m, w) for k, (_, ev) in enumerate(bloques) for d, h, m, w in padgen.segments(ev)]
    run, avisos, n_act = None, {}, 0
    nuevos = []
    for fr in range(F, ult + 2):
        key = None
        if fr <= ult:
            v = filas.get(fr)
            if v is None: raise SystemExit(f"grabacion: falta la fila del frame {fr}")
            for p in range(4):
                if v[3 * p + 2] != w2[p]: avisos.setdefault(f"w2 del puerto {p + 1}", (fr, v[3 * p + 2], w2[p]))
            if v[12] != w12: avisos.setdefault("w12 (canales)", (fr, v[12], w12))
            ws = [(v[3 * p], v[3 * p + 1]) for p in range(4)]
            mask = sum(1 << p for p in range(4) if ws[p] != (0, 0))
            key = (mask, tuple(ws[p] for p in range(4) if mask >> p & 1)) if mask else None
        d = fr - F
        if run and (key != run[2] or d - run[0] >= padgen.LARGO_MAX):
            nuevos.append((kult, run[0], run[1], run[2][0], list(run[2][1]))); run = None
        if key is not None:
            n_act += 1
            if run: run[1] = d
            else: run = [d, d, key]
    fin = ult - F
    nuevos.append((kult, fin, fin, 0, []))                  # marca de fin (como una espera final de padgen)
    segs += nuevos
    base = a.salida or re.sub(r"\.tsv$", "", a.grabacion) + "_anclada"
    nombre = f"{a.sesion} + {a.grabacion} desde F={F}"
    open(base + ".anc", "w").write(padgen.texto_anclada(anclas, segs, ports, nombre))
    open(base + ".bin", "wb").write(padgen.binario_anclada(anclas, segs, ports))
    sys.stderr.write(f"grabacion: ancla {kult} en F={F}; {ult - F + 1} frames grabados desde ahí ({n_act} con entrada) → "
                     f"{len(nuevos) - 1} segmentos; {base}.anc y {base}.bin\n")
    for k, (fr, v, e) in avisos.items():
        sys.stderr.write(f"grabacion: AVISO: {k} distinta de la cabecera desde el frame {fr} ({v:08x} ≠ {e:08x}): el binario "
                         f"usa la de la cabecera\n")


if __name__ == "__main__":
    main()
