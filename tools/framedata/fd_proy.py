#!/usr/bin/env python3
# RKO (13/11/26 19:14) — T7.23 (A): frame data de los PROYECTILES, aparte de framedata.py (que no cambia: sus golpes de proyectil salen con «*»).
# Lee el TSV de SCON4_FRAMEDATA_EXTRA (port/src/os/framedata.c: una fila por frame lógico y proyectil, campos de VisorProy en
# port/include/os/visor_data.h) y el de SCON4_FRAMEDATA de la MISMA ejecución (el estado del dueño y del rival), y da por proyectil:
#   accion, fa_sale   la acción del dueño (curso) y su frame (fa) en el primer frame en que el proyectil existe (create_projectile)
#   arranque          fa del dueño en el primer frame en que el proyectil PUEDE golpear (golpea = 1: +0x10 con 0x20 y sin 0x8000,
#                     +0x18 ≠ -1, +0x28 ≠ 0; lo que mira fn_8005F910): el mismo criterio de framedata.py (el golpe puede conectar
#                     en ese mismo frame) contado sobre la acción que lo lanzó
#   activos           frames con golpea = 1 (si hay varios tramos, la suma; «tramos» los da)
#   vida              frames desde que sale hasta el último en que está en su lista
#   golpe             fa del dueño en el frame en que el rival anota el número de golpe del proyectil (+0x2C = golpe_recib del rival,
#                     con su contador n_recib cambiando), y si fue bloqueado (+0x12C con 0x02000000) o golpe (0x04000000)
#   alcance           distancia horizontal (x/z) máxima, mientras golpea, de su posición (+0x100) a la del dueño cuando salió
#   dano, aturd       +0x20 y +0x28 (sin el escalado de apply_projectile_flags por tipo de golpe)
# Uso: fd_proy.py SALIDA.x.tsv SALIDA.fd.tsv [--resumen]   (--resumen: una fila por dueño, acción y tipo, con la mediana)
import argparse
import csv
import math
import statistics
import sys


def leer(ruta):
    with open(ruta, encoding="utf-8") as f:
        return list(csv.DictReader((l for l in f if not l.startswith("#")), delimiter="\t"))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("extra")
    ap.add_argument("fd")
    ap.add_argument("--resumen", action="store_true")
    a = ap.parse_args()
    estado = {}  # (frame, hueco) → fila del luchador
    for r in leer(a.fd):
        estado[(int(r["frame"]), int(r["hueco"]))] = r
    proys = {}  # (obj, serie) → filas en orden
    for r in leer(a.extra):
        if r["fila"] != "proy":
            continue
        proys.setdefault((r["obj"], r["serie"]), []).append(r)
    salida = []
    for (obj, serie), filas in proys.items():
        filas.sort(key=lambda r: int(r["frame"]))
        f0 = int(filas[0]["frame"])
        h = int(filas[0]["dueno_hueco"])
        d0 = estado.get((f0, h))
        if d0 is None:
            continue
        x0, z0 = float(d0["x"]), float(d0["z"])
        act = [r for r in filas if r["golpea"] == "1"]
        tramos, prev = 0, None
        for r in act:
            fr = int(r["frame"])
            if prev is None or fr != prev + 1:
                tramos += 1
            prev = fr
        arranque = alcance = golpe = res = "-"
        if act:
            fa1 = estado.get((int(act[0]["frame"]), h))
            if fa1 is not None and fa1["curso"] == d0["curso"]:
                arranque = fa1["fa"]
            alcance = "%.1f" % max(math.hypot(float(r["x"]) - x0, float(r["z"]) - z0) for r in act)
        num = filas[0]["num"]
        nums = {r["num"] for r in filas}
        fin = int(filas[-1]["frame"])
        for fr in range(f0, fin + 3):  # el rival anota el golpe en el frame en que conecta
            for k in range(12):
                if k == h:
                    continue
                v, w = estado.get((fr, k)), estado.get((fr - 1, k))
                if v is None or w is None or v["n_recib"] == w["n_recib"] or v["golpe_recib"] not in nums:
                    continue
                dd = estado.get((fr, h))
                golpe = dd["fa"] if dd is not None and dd["curso"] == d0["curso"] else "f%d" % (fr - f0)
                f12c = int(v["f12c"], 16)
                res = "bloqueo" if f12c & 0x02000000 else "golpe" if f12c & 0x04000000 else "?"
                break
            if golpe != "-":
                break
        salida.append({
            "frame": f0, "dueno": h, "pj": d0["pj"], "nombre": d0["nombre"], "accion": d0["curso"], "fa_sale": d0["fa"],
            "tipo": filas[0]["tipo"], "serie": serie, "num": num, "arranque": arranque, "activos": len(act), "tramos": tramos,
            "vida": fin - f0 + 1, "golpe": golpe, "resultado": res, "alcance": alcance, "dano": filas[0]["dano"],
            "aturd": filas[0]["aturd"],
        })
    salida.sort(key=lambda r: (r["frame"], int(r["serie"])))
    w = csv.writer(sys.stdout, delimiter="\t", lineterminator="\n")
    if not a.resumen:
        cols = list(salida[0].keys()) if salida else ["frame"]
        w.writerow(cols)
        for r in salida:
            w.writerow([r[c] for c in cols])
        return
    grupos = {}
    for r in salida:
        grupos.setdefault((r["dueno"], r["pj"], r["nombre"], r["accion"], r["tipo"]), []).append(r)
    w.writerow(["dueno", "pj", "nombre", "accion", "tipo", "n", "arranque", "activos", "vida", "golpe", "alcance", "dano", "aturd"])

    def med(v):
        v = [float(x) for x in v if x not in ("-",) and not str(x).startswith("f")]
        return "-" if not v else ("%g" % statistics.median(v))

    for (h, pj, nom, acc, tipo), rs in sorted(grupos.items(), key=lambda kv: (kv[0][0], int(kv[0][3]), int(kv[0][4]))):
        w.writerow([h, pj, nom, acc, tipo, len(rs), med(r["arranque"] for r in rs), med(r["activos"] for r in rs),
                    med(r["vida"] for r in rs), med(r["golpe"] for r in rs), med(r["alcance"] for r in rs), rs[0]["dano"], rs[0]["aturd"]])


if __name__ == "__main__":
    main()
