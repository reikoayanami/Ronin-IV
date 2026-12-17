#!/usr/bin/env python3
# RKO (21/10/26 19:31) — T5.71 s2 (framedata): qué entrada del guion precede a cada acción medida. Lee, de las pasadas de
# fd_todos.sh (DIR/pjN_ESC.pad y DIR/pjN_ESC.detalle.tsv; no hacen falta los volcados .fd.tsv), los eventos de mando del
# combate (desde el primer «SX± 200», el paseo antes de cada ataque) agrupados en tramos de ataque, y para cada ejecución
# de hueco 0 el último tramo que empezó antes de ella y la acción anterior del mismo tramo (la cadena: 289 → 403…).
# Notación del tramo: con el volcado DIR/pjN_ESC.fd.tsv, la dirección real del personaje (columna ent, ya en espejo) en el
# frame en que aparece el botón; sin él, la del guion suponiendo que P1 mira a la derecha (SX+ = 6, SX- = 4, SY+ = 8,
# SY- = 2). «SY+» solo y luego un botón = j.<botón>; una dirección sola y luego la dirección con el botón = <dir><botón>
# (la cadena de la tabla de entrada pide X pulsado sin dirección nueva).
# Uso: fd_entradas.py DIR PJ… [--json]   (salida: pj, acción, entrada, acción anterior, pasada, resultado, n)
import argparse
import csv
import json
import os
import sys
from collections import Counter

HERE = os.path.dirname(os.path.abspath(__file__))
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.join(os.path.dirname(HERE), "pad"))
import padgen  # noqa: E402

DIRS = {"SX+": "6", "SX-": "4", "SY+": "8", "SY-": "2"}


def tramos(pad):
    """[(frame de la primera entrada, notación)] de los ataques del guion"""
    events, _, _, _ = padgen.build(open(pad, encoding="utf-8").read().splitlines())
    out, cur, combate = [], [], False
    for start, dur, _acts, txt in events:
        f = txt.split()
        act = f[1]
        if act.startswith("SX") and dur >= 100:      # paseo: cierra el tramo anterior
            combate = True
            if cur:
                out.append(cur)
            cur = []
            continue
        if not combate or act == "-":
            continue
        cur.append((start, act))
    if cur:
        out.append(cur)
    res = []
    for t in out:
        toks = [a.split(",") for _, a in t]
        dirs = "".join(DIRS[x] for x in toks[-1] if x in DIRS)
        btn = "".join(x for x in toks[-1] if x not in DIRS)
        if len(toks) == 2 and toks[0] == ["SY+"] and btn and not dirs:
            nota = "j." + btn
        elif btn:
            nota = (dirs or "5") + btn
        else:
            nota = dirs or "-"
        res.append((t[0][0], nota))
    return res


def ejecuciones(det):
    with open(det, encoding="utf-8") as f:
        return [r for r in csv.DictReader((l for l in f if not l.startswith("#")), delimiter="\t")]


# RKO (21/10/26 19:46) — T5.71 s2: con el volcado, la dirección sale de la entrada real del personaje (+0x3BE, columna
# ent: 1 adelante, 2 atrás, 4 arriba, 8 abajo, ya en espejo) en el frame en que el botón aparece en ent_nueva, no del stick
# del guion: si los luchadores se cruzan (tras una técnica final), SX+ deja de ser «adelante» (Kakashi: →X daba 291, ←X).
NUM = {0: "5", 1: "6", 2: "4", 4: "8", 8: "2", 9: "3", 10: "1", 5: "9", 6: "7"}
BTN = [(0x10, "B"), (0x20, "A"), (0x200, "Y"), (0x2000, "X"), (0x4000, "Z")]


def entradas_volcado(fd):
    """{frame: (ent, ent_nueva)} de hueco 0"""
    out = {}
    with open(fd, encoding="utf-8") as f:
        for r in csv.DictReader((l for l in f if not l.startswith("#")), delimiter="\t"):
            if r["hueco"] == "0":
                out[int(r["frame"])] = (int(r["ent"], 16), int(r["ent_nueva"], 16))
    return out


def nota_real(ev, s, nota):
    """la notación del tramo con la dirección real del personaje (o la del guion si no se ve el botón)"""
    for fr in range(s, s + 16):
        if fr not in ev:
            continue
        ent, nueva = ev[fr]
        btn = "".join(n for b, n in BTN if nueva & b)
        if not btn:
            continue
        if nota.startswith("j."):
            return "j." + btn
        return NUM.get(ent & 0xF, f"{ent & 0xF:x}") + btn
    return nota


def pj_entradas(d, pj):
    """{acción: Counter((entrada, anterior, pasada, resultado))}"""
    out = {}
    for fn in sorted(os.listdir(d)):
        if not (fn.startswith(f"pj{pj}_") and fn.endswith(".detalle.tsv")):
            continue
        esc = fn[len(f"pj{pj}_"):-len(".detalle.tsv")]
        pad = os.path.join(d, f"pj{pj}_{esc}.pad")
        if not os.path.exists(pad):
            continue
        tr = tramos(pad)
        fd = os.path.join(d, f"pj{pj}_{esc}.fd.tsv")
        if os.path.exists(fd):
            ev = entradas_volcado(fd)
            tr = [(s, nota_real(ev, s, n)) for s, n in tr]
        prev_tramo, prev_acc = None, None
        for r in ejecuciones(os.path.join(d, fn)):
            fr, acc = int(r["frame"]), int(r["accion"])
            k = None
            for i, (s, _n) in enumerate(tr):
                if s <= fr:
                    k = i
            if k is None:
                continue
            ent = tr[k][1]
            ant = prev_acc if prev_tramo == k else None
            out.setdefault(acc, Counter())[(ent, ant, esc, r["resultado"])] += 1
            prev_tramo, prev_acc = k, acc
    return out


def main():
    ap = argparse.ArgumentParser(description="entrada del guion que precede a cada acción medida")
    ap.add_argument("dir")
    ap.add_argument("pj", nargs="+", type=int)
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args()
    todo = {pj: pj_entradas(a.dir, pj) for pj in a.pj}
    if a.json:
        json.dump({str(pj): {str(acc): [{"entrada": e, "anterior": p, "pasada": s, "resultado": r, "n": n}
                                        for (e, p, s, r), n in sorted(c.items(), key=lambda x: str(x))]
                             for acc, c in sorted(v.items())} for pj, v in todo.items()},
                  sys.stdout, ensure_ascii=False, indent=1)
        return
    print("pj\taccion\tentrada\tanterior\tpasada\tresultado\tn")
    for pj, v in todo.items():
        for acc in sorted(v):
            for (e, p, s, r), n in sorted(v[acc].items(), key=lambda x: str(x)):
                print(f"{pj}\t{acc}\t{e}\t{'-' if p is None else p}\t{s}\t{r}\t{n}")


if __name__ == "__main__":
    main()
