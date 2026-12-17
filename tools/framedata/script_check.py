#!/usr/bin/env python3
# RKO (16/10/26 18:40) — T5.68: contraste de la frame data medida (framedata.py) con los parámetros de la caja de golpe
# que escribe el script del personaje (chr/<nombre>/0000.seq de la ISO): las instrucciones del grupo 0x21 que tiene
# el código de cada acción de chr_tbl (desde su entrada de la tabla de +0x30 hasta la acción siguiente en el fichero):
#   0x21/07  set_hitbox_timer(kind, t0, t1): palabra siguiente = t0 << 16 | t1 (frames desde la llamada: se activa
#            al cabo de t0 y se apaga al cabo de t1, los dos temporizadores corren a la vez; chr_act.c)
#   0x21/05  set_pow_dmg_grd: palabras siguientes = pow << 16 | dmg, grd << 16 (daño a la vida, aturdimiento, guardia)
#   0x21/06  set_ang_dir: palabra siguiente = ang << 16 | dir (s16; dir cambia de signo con el espejo)
# Comprueba, para cada ventana activa medida [a, b] (frames de la acción), que hay un 0x21/07 con t1 − t0 = b − a + 1
# y t0 ≤ a (la llamada cae en el frame a − t0 + 1), y que el daño, el aturdimiento, la guardia y el ángulo medidos en el
# primer frame activo están entre los 0x21/05 / 0x21/06 de la acción (multiplicador de ataque +0x2C4 = 1.0, el de
# partida). El script tiene ramas, así que se buscan coincidencias, no se ejecuta. El tramo de código de una acción va
# de su entrada de la tabla a la siguiente del fichero; si ahí no hay ningún 0x21/07, se mira 0x600 B más allá (código
# compartido por varias acciones o que sigue detrás de otra entrada; la columna lo marca con «+0x600»).
# Uso: script_check.py VOLCADO.tsv [VOLCADO2.tsv …] [--hueco N] [--iso orig/G4NJDA/G4NJDA.iso]
import argparse
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
# RKO (16/10/26 19:22) — T5.68 (rev-framedata): sin __pycache__ al importar framedata.py y seq_dump.py (lo dejaban en
# tools/framedata/ y tools/ en cada ejecución)
sys.dont_write_bytecode = True
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.dirname(HERE))
import framedata  # noqa: E402
from seq_dump import extract  # noqa: E402


def s16(v):
    return v - 0x10000 if v & 0x8000 else v


def action_table(d):
    """{acción: desplazamiento del código} de la tabla de chr_tbl (+0x30; acaba donde empieza el primer código)"""
    tbl, i, end = {}, 0, len(d)
    while 0x30 + 4 * i < end:
        o = struct.unpack_from(">I", d, 0x30 + 4 * i)[0]
        if 0x30 < o < len(d):
            tbl[i] = o
            end = min(end, o)
        i += 1
    return tbl


def script_params(d, tbl, act, ext=False):
    """0x21/07, 0x21/05 y 0x21/06 del código de la acción: hasta la entrada siguiente de la tabla, o (ext) 0x600 B
    más allá si en ese tramo no hay ningún 0x21/07 (código que sigue detrás de la entrada de otra acción)"""
    if act not in tbl:
        return None
    o = tbl[act]
    nxt = min([x for x in tbl.values() if x > o] + [len(d)])
    if ext:
        nxt = max(nxt, o + 0x600)
    timers, pdg, angs = [], [], []
    for p in range(o, min(nxt, len(d) - 12), 4):
        w, a, b = struct.unpack_from(">III", d, p)
        if w >> 16 == 0x2107:
            timers.append((p - o, (w >> 8) & 0xFF, s16(a >> 16), s16(a & 0xFFFF)))
        elif w >> 16 == 0x2105:
            pdg.append((a >> 16, a & 0xFFFF, b >> 16))
        elif w >> 16 == 0x2106:
            angs.append((s16(a >> 16), s16(a & 0xFFFF)))
    if not timers and not ext:
        r = script_params(d, tbl, act, True)
        if r["timers"]:
            r["ext"] = True
            return r
    return dict(off=o, timers=timers, pdg=pdg, angs=angs, ext=ext)


def main():
    ap = argparse.ArgumentParser(description="frame data medida frente al script del personaje")
    ap.add_argument("tsv", nargs="+")
    ap.add_argument("--hueco", type=int, default=0)
    ap.add_argument("--iso", default=os.path.join(os.path.dirname(os.path.dirname(HERE)), "orig/G4NJDA/G4NJDA.iso"))
    a = ap.parse_args()
    execs, name = [], None
    for path in a.tsv:
        rows = framedata.read(path)
        slots = framedata.by_slot(rows)
        name = name or next(iter(slots[a.hueco].values()))["nombre"]
        # las ejecuciones cortadas por un golpe al propio luchador no dan ventanas completas (rev-framedata)
        execs += [e for e in framedata.analyse(slots, a.hueco) if e["ataque"] and e["resultado"] != "cortada"]
    d = extract(a.iso, "fpack/seq0000.fpk", f"chr/{name}/0000.seq")
    tbl = action_table(d)
    print(f"# chr/{name}/0000.seq ({len(d):#x} B, {len(tbl)} acciones en chr_tbl) frente a {len(execs)} ejecuciones")
    print("\t".join(["accion", "mov", "codigo", "0x21/07 (t0,t1)", "ventana medida", "llamada en", "ventana",
                     "dano/aturd/guardia", "params", "ang", "angulo"]))
    seen = {}
    for e in execs:
        seen.setdefault(e["accion"], []).append(e)
    bad = 0
    for act, es in sorted(seen.items()):
        sp = script_params(d, tbl, act)
        if sp is None:
            print(f"{act}\t{es[0]['mov']}\t-\tsin entrada en chr_tbl")
            continue
        tms = (",".join(f"({t0},{t1})" for _, _, t0, t1 in sp["timers"]) or "-") + (" (+0x600)" if sp["ext"] else "")
        wins = sorted({w for x in es for w in (x["tramos_temp"].split(",") if x["tramos_temp"] else [])})
        calls, wok = [], []
        # RKO (16/10/26 19:40) — T5.68 (rev-framedata): con t0 = 0 la caja se activa en la llamada (set_hitbox_timer) y
        # con t0 = 1 también (fn_80017088 descuenta en el mismo frame, después del script): t0 efectivo = max(t0, 1),
        # activos = t1 − t0e y llamada = primer frame activo − t0e + 1. Con t1 − t0 contaba 9 activos para el (0,9)
        # del B aéreo de Neji (224) y son 8.
        tm = [(max(t0, 1), t1) for _, _, t0, t1 in sp["timers"]]
        for w in wins:
            lo, hi = (int(v) for v in w.split("-"))
            m = [t0 for t0, t1 in tm if t1 >= 0 and hi - lo + 1 <= t1 - t0 and t0 <= lo]
            # una ventana más corta que t1 − t0 solo vale si el golpe la cortó (damage_stuff apaga +0x15C)
            exact = [t0 for t0, t1 in tm if t1 >= 0 and hi - lo + 1 == t1 - t0 and t0 <= lo]
            if exact:
                calls.append(str(lo - exact[0] + 1))
                wok.append("OK")
            elif m and any(x["resultado"] != "aire" and w in x["tramos_temp"].split(",") for x in es):
                calls.append(str(lo - m[0] + 1))
                wok.append("OK(cortada por el golpe)")
            else:
                calls.append("?")
                wok.append("≠")
        # rev-framedata (16/10/26 19:31): ventanas y parámetros del temporizador (tramos_temp), golpee o no la caja
        first = next((x for x in es if x["tramos_temp"]), None)
        if first is not None:
            meas = (first["g_dano"], first["g_aturd"], first["g_guardia"])
            pok = "OK" if meas in sp["pdg"] else "≠"
            # sin 0x21/06 en la acción, el ángulo es el que dejó la anterior: no se compara
            aok = ("OK" if any(first["g_ang"] == ang for ang, _ in sp["angs"]) else "≠") if sp["angs"] else "-"
        else:
            meas, pok, aok = None, "-", "-"
        bad += wok.count("≠") + (pok == "≠") + (aok == "≠")
        print("\t".join(str(v) for v in [
            act, es[0]["mov"], f"+{sp['off']:#x}", tms, ",".join(wins) or "-", ",".join(calls) or "-",
            ",".join(wok) or "sin caja medida", "/".join(map(str, meas)) if meas else "-",
            ",".join("/".join(map(str, p)) for p in sp["pdg"]) or "-", pok + " " + aok,
            ",".join(str(ang) for ang, _ in sp["angs"]) or "-"]))
    print(f"# discrepancias: {bad}")


if __name__ == "__main__":
    main()
