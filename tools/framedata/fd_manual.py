#!/usr/bin/env python3
# RKO (17/10/26 08:22) — T5.69: de las tablas combinadas por personaje (fd_todos.sh: pjN.tabla.tsv, las tres pasadas juntas)
# a las filas de la subpágina docs/manual/framedata.html (JSON: {pj: {"corto", "filas"}}). Notas automáticas: derriba,
# agarre, en el aire, proyectil (golpe sin caja propia), no conectó, cortada. Uso: fd_manual.py DIR PJ… > datos.json
# RKO (21/10/26 19:50) — T5.71 s2: la etiqueta y la nota de cada acción salen de tools/framedata/etiquetas.json (por versión
# y personaje; lo genera fd_etiquetas.py con la tabla de entrada del script y los volcados, y se puede corregir a mano con
# "manual": true). Sin entrada en el fichero, la notación por número de movimiento de antes y «sin etiquetar».
# --version G4NJDA|SG4JDA (por defecto la de la variable ISO, o G4NJDA); --etiquetas otro fichero. El nombre corto sale
# del volcado de una pasada (golpe, golpe_sg4…) y, si ya no está (LIMPIEZA), de etiquetas.json; con "nombre" en etiquetas.json (los
# personajes identificados en T5.71 s2) va también en la salida.
# Uso: fd_manual.py DIR PJ… [--version SG4JDA] [--etiquetas F] > datos.json
import argparse
import csv
import glob
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
NOTACION = {0: "5B", 1: "6B", 2: "4B", 3: "2B", 16: "5A", 17: "6A", 18: "4A", 19: "2A",
            64: "j.B", 65: "j.A", 66: "8B", 67: "8A", 129: "X"}


def guion(v):
    return "—" if v in ("-", "", None) else v


def fila(r, et=None):
    mov = int(r["mov"])
    acc = int(r["accion"])
    notas = []
    if et is not None:
        nota_mov = et["etiqueta"]
        if et.get("nota"):
            notas.append(et["nota"])
        agarre_dicho = "agarr" in et.get("nota", "")
    else:
        nota_mov = NOTACION.get(mov)
        if mov == 129:
            notas.append("técnica de chakra")
        if nota_mov is None:
            nota_mov = "—"
            notas.append("agarre o técnica final (sin etiquetar)" if r["agarre"] != "0" else "sin etiquetar")
        agarre_dicho = nota_mov == "—"
    if mov in (64, 65) and "aire" not in " ".join(notas):
        notas.append("en el aire")
    if mov in (66, 67):
        notas.append("con ↑")
    arr = r["arranque"]
    if arr == "-" and r["primer_golpe"] != "-" and r["agarre"] == "0":
        arr = r["primer_golpe"]
        notas.append("proyectil o golpe sin caja propia: arranque = primer golpe")
    if r["agarre"] != "0" and not agarre_dicho:
        notas.append("agarre")
    if r["derribo"] not in ("0", "-"):
        notas.append("derriba")
    if r["n_golpe"] == "0" and r["n_bloqueo"] == "0" and mov not in (64, 65) and r["agarre"] == "0":
        notas.append("no conectó en las pasadas")
    if r["n_cortada"] != "0":
        notas.append("cortada por otra acción")
    act = r["activos"]
    return {"mov": nota_mov, "acc": acc, "arr": guion(arr), "act": "—" if act in ("0", "-") else act,
            "tot": guion(r["total"]), "rec": guion(r["recup"]), "vg": guion(r["ventaja_golpe"]),
            "vb": guion(r["ventaja_bloqueo"]), "dmg": guion(r["dano"]), "grd": guion(r["guardia_rival"]),
            "notas": ", ".join(notas)}


def corto_volcado(d, pj):
    """el nombre corto del hueco 0 en el volcado de cualquier pasada (golpe, golpe_sg4…)"""
    for p in sorted(glob.glob(f"{d}/pj{pj}_*.fd.tsv")):
        with open(p, encoding="utf-8") as f:
            for r in csv.DictReader((l for l in f if not l.startswith("#")), delimiter="\t"):
                if r["hueco"] == "0":
                    return r["nombre"]
    return None


def main():
    ap = argparse.ArgumentParser(description="tablas por personaje → filas de la subpágina de frame data")
    ap.add_argument("dir")
    ap.add_argument("pj", nargs="+", type=int)
    ap.add_argument("--version", default=os.environ.get("ISO", "G4NJDA"), choices=["G4NJDA", "SG4JDA"])
    ap.add_argument("--etiquetas", default=os.path.join(HERE, "etiquetas.json"))
    a = ap.parse_args()
    try:
        with open(a.etiquetas, encoding="utf-8") as f:
            ets = json.load(f).get(a.version, {})
    except FileNotFoundError:
        ets = {}
    out = {}
    for pj in a.pj:
        ep = ets.get(str(pj), {})
        acc_et = ep.get("acciones", {})
        corto = corto_volcado(a.dir, pj) or ep.get("corto")
        with open(f"{a.dir}/pj{pj}.tabla.tsv", encoding="utf-8") as f:
            filas = [fila(r, acc_et.get(r["accion"]))
                     for r in csv.DictReader((l for l in f if not l.startswith("#")), delimiter="\t")]
        out[pj] = {"corto": corto, "filas": filas}
        if "nombre" in ep:
            out[pj]["nombre"] = ep["nombre"]
    json.dump(out, sys.stdout, ensure_ascii=False, separators=(",", ":"))


if __name__ == "__main__":
    main()
