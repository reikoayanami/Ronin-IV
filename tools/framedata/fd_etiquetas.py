#!/usr/bin/env python3
# RKO (21/10/26 19:40) — T5.71 s2 (framedata): genera tools/framedata/etiquetas.json, la etiqueta (notación) y la nota de
# cada acción medida de cada personaje, por versión. Junta dos pruebas:
#   - estática (tabla_entrada.py): la entrada fija del DOL, la tabla de entrada del script, las continuaciones al conectar
#     (+0x800 = n → 400 + n) y las acciones que pide el código de otra (+0x23C);
#   - de los volcados (fd_entradas.py): el tramo del guion que precede a cada ejecución y la acción anterior del tramo.
# La etiqueta sale de la estática; los volcados confirman (o marcan con «?» lo que solo se ve ahí). Las entradas con
# "manual": true del fichero se conservan tal cual al regenerarlo (notas revisadas a mano). Solo números de acción,
# etiquetas y notas: nada de datos del juego.
# Uso: fd_etiquetas.py --version G4NJDA DIR [PJ …] [--iso ISO] [--salida tools/framedata/etiquetas.json]
#      (sin PJ: los que tengan DIR/pjN.tabla.tsv; actualiza solo esa versión y esos personajes)
import argparse
import csv
import glob
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.dont_write_bytecode = True
sys.path.insert(0, HERE)
import fd_entradas  # noqa: E402
import tabla_entrada  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(HERE))
X_TECNICAS = range(289, 300)      # movimientos 129-139: la X y sus variantes (tabla de entrada con el botón X)


def medidas(d, pj):
    with open(os.path.join(d, f"pj{pj}.tabla.tsv"), encoding="utf-8") as f:
        return [r for r in csv.DictReader((l for l in f if not l.startswith("#")), delimiter="\t")]


def corto_de(d, pj):
    for p in sorted(glob.glob(os.path.join(d, f"pj{pj}_*.fd.tsv"))):
        if os.path.exists(p):
            with open(p, encoding="utf-8") as f:
                for r in csv.DictReader((l for l in f if not l.startswith("#")), delimiter="\t"):
                    if r["hueco"] == "0":
                        return r["nombre"]
    return tabla_entrada.CORTOS[pj]


def nota_condiciones(r):
    c = [x for x in r.get("condiciones", []) if x not in ("sin otra técnica en curso",)]
    return "; ".join(c)


def etiqueta_directa(acc, r):
    """(etiqueta, nota) de una acción con entrada fija o de la tabla del script"""
    e = r["entrada"]
    notas = []
    est = r.get("estado", "")
    if "modo (+0x854 & 2) activo" in r.get("condiciones", []):
        e += " modo"      # la misma entrada con el modo del bit 2 de +0x854 (Sasuke, Kakashi, Naruto…: tras su 4X)
    if "rival de espaldas" in est:
        e += " espalda"
        notas.append("agarre con el rival de espaldas")
    elif "agarre en el suelo" in est:
        notas.append("agarre")
    elif "agarre en el aire" in est:
        notas.append("agarre en el aire")
    if "X" in r["entrada"]:
        notas.append("técnica de chakra")
    cond = nota_condiciones(r)
    if cond:
        notas.append(cond)
    for o in r.get("otras", []):
        notas.append(f"también con {o['entrada']}" + (f" ({o['estado']})" if o.get("estado") else ""))
    return e, ", ".join(notas)


def etiquetas_pj(stat, dyn, filas):
    out = {}

    def base(a):
        r = stat.get(a)
        if r and r.get("entrada"):
            return etiqueta_directa(a, r)[0]
        return None

    for fila in filas:
        acc = int(fila["accion"])
        r = stat.get(acc, {})
        vistos = dyn.get(acc, {})
        ents = sorted({e for (e, _p, _s, _r) in vistos})
        ants = sorted({p for (_e, p, _s, _r) in vistos if p is not None})
        pruebas = []
        if r.get("entrada"):
            et, nota = etiqueta_directa(acc, r)
            pruebas.append(r["fuente"])
            if vistos and r["fuente"] != "fija (fn_800185D4)":
                pruebas.append("volcado: tras " + "/".join(ents))
            if ants:   # RKO (21/10/26 20:36) — la misma acción encadenada detrás de otra en el mismo tramo (Akamaru: 179 → 177)
                lb = [base(a) or str(a) for a in ants]
                nota += ("; " if nota else "") + "también sale sola tras " + "/".join(f"{a} ({l})" for a, l in zip(ants, lb))
                pruebas.append("volcado: tras " + "/".join(map(str, ants)) + " en el mismo tramo")
        elif r.get("continua_de"):
            # RKO (21/10/26 20:12) — el dueño estático es la última entrada de chr_tbl antes del +0x800: si SCON4 movió o
            # comparte el código (Kakashi 289 → 403 con la escritura tras la entrada de 288), manda la acción anterior
            # del volcado
            src = [s for s in r["continua_de"] if s in ants] or ants or r["continua_de"]
            lb = [base(s) or str(s) for s in src]
            # final = continuación de una técnica de X (por su entrada: en SCON4 el 2X de Ino es la 300)
            final = any(s in X_TECNICAS or "X" in (stat.get(s, {}).get("entrada") or "") for s in src)
            et = "/".join(dict.fromkeys(lb)) + (" final" if final else " conecta")
            nota = ("técnica final: sigue a " if final else "sigue al conectar a ") + \
                "/".join(f"{s} ({l})" for s, l in zip(src, lb)) + " y agarra al rival"
            if final and not ants:
                nota += " (no conectó en las pasadas)"
            pruebas.append("continuación (+0x800 en el código de " + "/".join(map(str, r["continua_de"])) + ")")
            if ants and not set(ants) & set(r["continua_de"]):
                pruebas.append("ese código no es el de la entrada de chr_tbl de la acción anterior (compartido o movido)")
            if ants:
                pruebas.append("volcado: tras " + "/".join(map(str, ants)))
        elif r.get("pedida_por"):
            src = [s for s in r["pedida_por"] if s in ants] or ants or r["pedida_por"]
            lb = [base(s) or str(s) for s in src]
            et = "/".join(dict.fromkeys(lb)) + " sigue"
            nota = "golpe que encadena solo: lo pide el código de " + "/".join(f"{s} ({l})" for s, l in zip(src, lb))
            pruebas.append("pedida (+0x23C en el código de " + "/".join(map(str, r["pedida_por"])) + ")")
            if ants:
                pruebas.append("volcado: tras " + "/".join(map(str, ants)))
        elif vistos:
            if ants:
                lb = [base(a) or str(a) for a in ants]
                et = "/".join(dict.fromkeys(lb)) + " sigue?"
                nota = "sin entrada en el script; en los volcados sale tras " + "/".join(f"{a} ({l})" for a, l in zip(ants, lb))
            else:
                et = "/".join(ents) + "?"
                nota = "sin entrada en el script; en los volcados sale con " + "/".join(ents)
            pruebas.append("solo volcado")
        else:
            continue
        out[str(acc)] = {"etiqueta": et, "nota": nota, "pruebas": "; ".join(pruebas)}
    # RKO (21/10/26 20:20) — cambio de modo: un 4X «modo … inactivo» medido cuando también se mide una X «modo … activo»
    # (Sasuke 292 y 290, Kakashi 291 y 290, Naruto 292 y 291): en los guiones el 4X va justo antes de la última X y esa
    # sale en el modo, así que es el 4X el que lo activa (prueba de los volcados, no del script)
    con_modo = [k for k, v in out.items() if "modo (+0x854 & 2) activo" in v["nota"]]
    if con_modo:
        for k, v in out.items():
            if "modo (+0x854 & 2) inactivo" in v["nota"] and v["etiqueta"].startswith("4X"):
                v["nota"] += "; activa el modo: la X de después sale como " + "/".join(sorted(con_modo, key=int))
                v["pruebas"] += "; modo: volcado (la X siguiente)"
    # la misma etiqueta en dos acciones (dos ramas del mismo código: Kankurō 289 → 403 y 404): «(2)», «(3)»… por número
    vistas = {}
    for k in sorted(out, key=int):
        e = out[k]["etiqueta"]
        vistas[e] = vistas.get(e, 0) + 1
        if vistas[e] > 1 and not out[k].get("manual"):
            out[k]["etiqueta"] = f"{e} ({vistas[e]})"
            out[k]["nota"] += "; otra rama del mismo código"
    return out


def main():
    ap = argparse.ArgumentParser(description="etiquetas.json: acción → etiqueta y nota")
    ap.add_argument("dir")
    ap.add_argument("pj", nargs="*", type=int)
    ap.add_argument("--version", required=True, choices=["G4NJDA", "SG4JDA"])
    ap.add_argument("--iso")
    ap.add_argument("--salida", default=os.path.join(HERE, "etiquetas.json"))
    a = ap.parse_args()
    iso = a.iso or os.path.join(ROOT, f"orig/{a.version}/{a.version}.iso")
    pjs = a.pj or sorted(int(f[2:-10]) for f in os.listdir(a.dir) if f.startswith("pj") and f.endswith(".tabla.tsv")
                         and f[2:-10].isdigit())
    try:
        with open(a.salida, encoding="utf-8") as f:
            todo = json.load(f)
    except FileNotFoundError:
        todo = {}
    ver = todo.setdefault(a.version, {})
    for pj in pjs:
        stat = tabla_entrada.personaje(iso, pj)
        dyn = fd_entradas.pj_entradas(a.dir, pj)
        nuevo = etiquetas_pj(stat, dyn, medidas(a.dir, pj))
        viejo = ver.get(str(pj), {})
        acc_v = viejo.get("acciones", {})
        for k, v in acc_v.items():
            if v.get("manual"):
                nuevo[k] = v
        ent = {"corto": corto_de(a.dir, pj), "acciones": dict(sorted(nuevo.items(), key=lambda x: int(x[0])))}
        for k in ("nombre", "identificacion"):
            if k in viejo:
                ent[k] = viejo[k]
        ver[str(pj)] = ent
        sin = [k for k, v in nuevo.items() if v["etiqueta"].endswith("?")]
        print(f"{a.version} pj {pj:2d} {ent['corto']}: {len(nuevo)} acciones" + (f"; dudosas {sin}" if sin else ""),
              file=sys.stderr)
    todo[a.version] = dict(sorted(ver.items(), key=lambda x: int(x[0])))
    with open(a.salida, "w", encoding="utf-8") as f:
        json.dump(dict(sorted(todo.items())), f, ensure_ascii=False, indent=1)
        f.write("\n")


if __name__ == "__main__":
    main()
