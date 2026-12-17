#!/usr/bin/env python3
# RKO (16/10/26 18:33) — T5.68: frame data de cada acción a partir del volcado SCON4_FRAMEDATA del port
# (port/src/os/framedata.c; columnas en tools/framedata/README.md).
#
# Uso:
#   framedata.py VOLCADO.tsv [VOLCADO2.tsv …] [--hueco N] [--detalle [--todas]]
#       tabla por acción (curso) del luchador del hueco N (0 por defecto): arranque, activos, total, recuperación,
#       ventaja en golpe y en bloqueo, daño, aturdimiento y guardia; con --detalle, una fila por ejecución. Con varios
#       volcados (p. ej. las tres pasadas fd_aire, fd_golpe y fd_bloqueo) junta las ejecuciones de todos.
#   framedata.py VOLCADO.tsv --estado F0 F1 [--hueco N]
#       estado de todos los luchadores frame a frame entre F0 y F1 (para comprobar a mano).
#
# Definiciones (todas en frames lógicos, contados desde la primera fila de la acción = frame 1):
#   ejecución    filas seguidas con la misma acción en curso (+0x240); empieza otra cuando cambia o cuando el contador
#                de la acción (+0x258, «fa») vuelve atrás (la misma acción otra vez).
#   arranque     frame de la acción en que la caja de golpe del luchador pasa a activa (g_activo: +0x15C ≠ -1) y puede
#                golpear (g_aturd: +0x2C8 ≠ 0); el golpe puede conectar en ese mismo frame.
#   activos      frames con la caja activa y que puede golpear (si hay varios tramos, la suma; el detalle los lista).
#                RKO (16/10/26 19:31) — T5.68 (rev-framedata): fn_8003D548, la única puerta hacia damage_stuff en el
#                bucle de colisiones (code_800376b0.c), devuelve 0 con +0x2C8 = 0 aunque +0x15C ≠ -1: ↑A (227) y el
#                agarre al aire (400) tienen el temporizador activo en el 11 y el 13 con 0/0/0 y esa caja no golpea
#                nunca (el golpe de 227 es su proyectil). tramos_temp (detalle) son las ventanas del temporizador
#                solo, las que script_check.py compara con los 0x21/07.
#   total        frames hasta el primero en que el luchador vuelve a estar libre (libre = bit 0x10000000 de +0x12C: el
#                paso «de pie» de get_chr_action aceptó entradas en ese frame); una acción nueva puede empezar ahí.
#   recuperación total − (último frame activo).
#   cadena       la acción siguiente es otro ataque que empieza antes de que el luchador vuelva a estar libre (combo
#                o cancelación): esa ejecución no da total, recuperación ni ventaja (la columna dice cuál siguió).
#   ataque       ejecución con la caja de golpe activa en algún frame o con el estado de ataque al empezar (bits
#                0x80000000/0x40000000 de +0x128, los que pone el script de la acción); solo en ellas se buscan golpes.
#   golpe        el rival recibe un golpe (su contador +0x950 cambia) durante la ejecución; «bloqueo» si en ese
#                frame su +0x12C lleva 0x02000000 (damage_stuff: guardia), «golpe» si lleva 0x04000000.
#   ventaja      (primer frame libre del rival tras el golpe) − (primer frame libre del atacante); positiva = el
#                atacante actúa antes. Con varios golpes en la ejecución, la del último.
#   inactivo     frames desde el (último) golpe hasta el primer frame libre del rival: el aturdimiento REAL medido. Las
#                columnas hitstun/blockstun son los campos +0x2E4/+0x2D8 que deja damage_stuff (frames de la curva de
#                retroceso que estira el script de la reacción, 0x15/05 y 0x15/02-06), no lo que tarda en poder actuar.
#   daño         vida que pierde el rival (vida antes del golpe − la mínima en los 3 frames siguientes; el juego la
#                resta un frame después, en damage_handler); guardia = lo que baja su indicador de guardia (en el mismo
#                frame). RKO (16/10/26 19:22) — T5.68 (rev-framedata): con golpes a 1-3 frames uno de otro (proyectiles
#                de 225/227) la ventana de cada uno acaba donde empieza el siguiente; antes se contaba dos veces (225
#                bloqueado daba 4 de daño y eran 2).
#   parón        frames en que el juego no actualiza al luchador (frozen(): misma acción, fa y temporizadores con
#                velocidad ≠ 0; choques y golpes con parón global, la técnica del rival). Arranque, activos, total y
#                recuperación NO los cuentan (son frames de la acción); la ventaja y «inactivo» sí (frames lógicos: un
#                parón global retrasa a los dos por igual). El detalle da cuántos hubo en la ejecución (columna paron).
#   cortada      el propio luchador recibe un golpe (su +0x950 cambia) y la acción acaba en ese frame o el siguiente, o
#                lo agarran (pasa a una acción ≥ 0x1000): no da arranque, total ni ventaja y la tabla no la cuenta
#                (antes salía como «aire» con el total de su reacción; p. ej. en un VS COM).
#   primer_golpe frame de la acción en que el rival recibe el primer golpe (para los golpes que no salen de la caja del
#                propio luchador, marcados con «*»: proyectiles y efectos, el arranque es este).
#   derribo      el rival se levanta del suelo (bit 0x40000 de su +0x128, invulnerable: fn_8003C7DC) antes de volver a
#                estar libre: la ventaja incluye la caída y el levantarse.
#   agarre       el rival pasa a una acción ≥ 0x1000 (la que le pone quien agarra); «dano»: le baja la vida sin golpe
#                anotado en +0x950.
# Las ejecuciones que empiezan antes del primer frame libre del luchador (la presentación del combate) no cuentan.
import argparse
import csv
import os
import sys
from collections import OrderedDict, defaultdict


def read(path):
    with open(path, newline="") as f:
        lines = (ln for ln in f if not ln.startswith("#"))
        return list(csv.DictReader(lines, delimiter="\t"))


def ints(r, *keys):
    return [int(r[k]) for k in keys]


def by_slot(rows):
    """→ {hueco: {frame: fila}} (y la lista de frames ordenada de cada hueco)"""
    out = defaultdict(dict)
    for r in rows:
        out[int(r["hueco"])][int(r["frame"])] = r
    return out


def main_slots(slots):
    """luchadores principales: sin el bit 0x01000000 de +0x0 (acompañantes y copias)"""
    res = []
    for s, fr in slots.items():
        r = next(iter(fr.values()))
        if not (int(r["f0"], 16) & 0x01000000):
            res.append(s)
    return sorted(res)


def runs(seq):
    """[(a, b)] de tramos seguidos de valores verdaderos en una lista de (k, bool)"""
    out, start, prev = [], None, None
    for k, v in seq:
        if v and start is None:
            start = k
        if not v and start is not None:
            out.append((start, prev))
            start = None
        prev = k
    if start is not None:
        out.append((start, prev))
    return out


def executions(fr):
    """ejecuciones de acciones de un luchador: [(frame inicial, frame final, acción)]"""
    frames = sorted(fr)
    out = []
    cur = None
    for i, f in enumerate(frames):
        r = fr[f]
        a = int(r["curso"])
        fa = float(r["fa"])
        new = cur is None or a != cur[2] or fa < prevfa or f != frames[i - 1] + 1
        if new:
            if cur is not None:
                out.append((cur[0], frames[i - 1], cur[2]))
            cur = (f, None, a)
        prevfa = fa
    if cur is not None:
        out.append((cur[0], frames[-1], cur[2]))
    return [e for e in out if e[2] >= 0]


def first_free(fr, start, limit=600):
    """primer frame ≥ start con libre = 1 (o None)"""
    for f in range(start, start + limit):
        r = fr.get(f)
        if r is None:
            return None
        if r["libre"] == "1":
            return f
    return None


def frozen(fr, f):
    """RKO (16/10/26 19:36) — T5.68 (rev-framedata): parón en el frame f: misma acción, mismo fa y mismos
    temporizadores del golpe que en f − 1 con la velocidad +0x238 ≠ 0, es decir, fn_80017088 no corrió (el juego no
    actualizó al luchador: parón global de un choque o de un golpe, o el del rival durante una técnica)"""
    r, p = fr.get(f), fr.get(f - 1)
    return (r is not None and p is not None and r["curso"] == p["curso"] and r["fa"] == p["fa"] and r["vel"] != "0"
            and r["g_espera"] == p["g_espera"] and r["g_dur"] == p["g_dur"])


def analyse(slots, slot):
    fr = slots[slot]
    rivals = [s for s in main_slots(slots) if s != slot]
    res = []
    first = first_free(fr, min(fr), limit=len(fr) + 1)
    exs = executions(fr)
    for ix, (f0, f1, act) in enumerate(exs):
        if first is None or f0 < first:
            continue
        r0 = fr[f0]
        nxt = exs[ix + 1] if ix + 1 < len(exs) and exs[ix + 1][0] == f1 + 1 else None
        act_rows = [(f, fr[f]) for f in range(f0, f1 + 1)]
        # frame de la acción sin los parones (en un VS COM, un ↓B de Neji: 10 frames de parón global con la caja
        # activa; contados en frames lógicos daba 13 activos y son 3): kk[f] = frames de la acción hasta f
        free_raw = first_free(fr, f0 + 1)
        kk, c = {}, 0
        for f in range(f0, max(f1, free_raw or f1) + 1):
            if f == f0 or not frozen(fr, f):
                c += 1
            kk[f] = c
        timer = runs([(kk[f], r["g_activo"] == "1") for f, r in act_rows])
        active = runs([(kk[f], r["g_activo"] == "1" and r["g_aturd"] != "0") for f, r in act_rows])
        # golpes recibidos por los rivales durante la ejecución: cambio de su contador +0x950 (damage_stuff y los
        # proyectiles anotan ahí el número de golpe); agarre = el rival pasa a una acción ≥ 0x1000 (las que pone el
        # que agarra, check_new_action) y daño sin golpe anotado = vida que baja sin cambio del contador (agarres)
        hits = []
        is_attack = bool(timer) or bool(int(r0["f128"], 16) & 0xC0000000)
        for s in (rivals if is_attack else []):
            rf = slots[s]
            ring = set()
            evs = []
            for f in range(f0, f1 + 1):
                a, b = rf.get(f - 1), rf.get(f)
                if a is None or b is None:
                    continue
                ev = None
                if a["n_recib"] != b["n_recib"]:
                    f12c = int(b["f12c"], 16)
                    kind = "bloqueo" if f12c & 0x02000000 else "golpe" if f12c & 0x04000000 else "?"
                    mine = b["golpe_recib"] == fr[f]["g_num"] and fr[f]["g_num"] != "0"
                    ev = dict(tipo=kind, propio=mine)
                    ring.update(range(f, f + 4))
                elif int(b["curso"]) >= 0x1000 and int(a["curso"]) < 0x1000:
                    ev = dict(tipo="agarre", propio=True)
                elif int(b["vida"]) < int(a["vida"]) and f not in ring:
                    ev = dict(tipo="dano", propio=True)
                if ev is None:
                    continue
                ev.update(rival=s, frame=f, k=kk[f], hitstun=int(b["hitstun"]), blockstun=int(b["blockstun"]),
                          rcurso=int(b["curso"]))
                evs.append(ev)
            # RKO (16/10/26 19:22) — T5.68 (rev-framedata): daño y guardia de cada golpe con ventanas que no se pisan.
            # La vida baja un frame después del golpe (damage_handler) y la guardia en el mismo (damage_stuff): la
            # ventana de un golpe llega hasta 3 frames después, pero no más allá del frame del siguiente (vida) o del
            # anterior a él (guardia); si se tocan, el siguiente parte del mínimo que dejó el anterior.
            vend = gend = vmin = gmin = None
            for i, ev in enumerate(evs):
                f = ev["frame"]
                nf = evs[i + 1]["frame"] if i + 1 < len(evs) else None
                v_hi = f + 3 if nf is None else min(f + 3, nf)
                g_hi = f + 3 if nf is None else min(f + 3, nf - 1)
                v0 = vmin if vend is not None and f - 1 <= vend else int(rf[f - 1]["vida"])
                g0 = gmin if gend is not None and f - 1 <= gend else int(rf[f - 1]["guardia"])
                vmin = min(int(rf[g]["vida"]) for g in range(f, v_hi + 1) if g in rf)
                gmin = min(int(rf[g]["guardia"]) for g in range(f, g_hi + 1) if g in rf)
                vend, gend = v_hi, g_hi
                ev["dano"] = max(0, v0 - vmin)
                ev["guardia"] = max(0, g0 - gmin)
            hits += evs
        hits.sort(key=lambda x: x["frame"])
        # RKO (16/10/26 19:22) — T5.68 (rev-framedata): acción cortada: el propio luchador recibe un golpe (su +0x950
        # cambia) y la ejecución acaba en ese frame o el siguiente (la reacción la sustituye), o lo agarran
        own = next((f for f in range(f0, f1 + 1) if f - 1 in fr and fr[f]["n_recib"] != fr[f - 1]["n_recib"]), None)
        after = fr.get(f1 + 1)
        # (sin contar los parones: con un parón global tras el golpe, la acción sigue en curso hasta que acaba)
        cut = (own is not None and kk[f1] - kk[own] <= 1) or (
            act < 0x1000 and after is not None and int(after["curso"]) >= 0x1000)
        free = free_raw
        if cut:
            free = None
        # cadena: la acción siguiente es otro ataque que empieza antes de volver a estar libre (cancelación o combo)
        chain = None
        if nxt is not None and int(fr[nxt[0]]["f128"], 16) & 0xC0000000 and (free is None or free > nxt[0]):
            chain = nxt[2]
            free = None
        total = kk[free - 1] if free is not None else None   # sin parones (= free − f0 si no los hay)
        f_end = free - 1 if free is not None else f1
        e = OrderedDict()
        e["frame"] = f0
        e["accion"] = act
        e["mov"] = int(r0["mov"])
        e["dur"] = f1 - f0 + 1
        e["paron"] = (f_end - f0 + 1) - kk[f_end]
        e["cadena"] = chain
        e["arranque"] = active[0][0] if active else None
        e["activos"] = sum(b - a + 1 for a, b in active) if active else 0
        e["tramos"] = ",".join(f"{a}-{b}" for a, b in active)
        e["tramos_temp"] = ",".join(f"{a}-{b}" for a, b in timer)
        e["total"] = total
        e["recup"] = (total - active[-1][1]) if (active and total is not None) else None
        first_act = next((r for f, r in act_rows if r["g_activo"] == "1"), None)
        src = first_act or r0
        e["g_dano"], e["g_aturd"], e["g_guardia"], e["g_ang"], e["g_dir"] = ints(
            src, "g_dano", "g_aturd", "g_guardia", "g_ang", "g_dir")
        e["f138"] = src["f138"]
        e["resultado"] = "aire"
        e["ventaja"] = None
        e["primer_golpe"] = hits[0]["k"] if hits else None
        e["derribo"] = None
        if hits:
            h = hits[-1]
            kinds = [x["tipo"] for x in hits]
            main = next((t for t in ("agarre", "golpe", "bloqueo") if t in kinds), h["tipo"])
            e["resultado"] = main + ("" if all(x["propio"] for x in hits) else "*")
            rf = slots[h["rival"]]
            rfree = first_free(rf, h["frame"] + 1)
            if rfree is not None and free is not None:
                e["ventaja"] = rfree - free
            if rfree is not None:
                e["derribo"] = int(any(int(rf[g]["f128"], 16) & 0x40000 for g in range(h["frame"], rfree) if g in rf))
            if rfree is not None:
                e["inactivo"] = rfree - h["frame"]
            e["golpes"] = ";".join(f"{x['k']}:{x['tipo']}:{x['dano']}:{x['guardia']}" for x in hits)
            e["dano"] = sum(x["dano"] for x in hits)
            e["guardia_rival"] = sum(x["guardia"] for x in hits)
            e["hitstun"] = h["hitstun"]
            e["blockstun"] = h["blockstun"]
        if cut:
            e["resultado"] = "cortada"
            e["cortada_en"] = kk[own] if own is not None else kk[f1] + 1
        e["ataque"] = is_attack
        res.append(e)
    return res


def fmt(v):
    return "-" if v is None else str(v)


def join_vals(vals):
    vals = [v for v in vals if v is not None]
    if not vals:
        return "-"
    uniq = sorted(set(vals), key=lambda x: (str(type(x)), x))
    return "/".join(str(v) for v in uniq)


def table(execs):
    groups = OrderedDict()
    for e in execs:
        if not e["ataque"]:
            continue
        groups.setdefault(e["accion"], []).append(e)
    # RKO (16/10/26 19:22) — T5.68 (rev-framedata): + n_cortada (ejecuciones cortadas por un golpe al propio luchador,
    # que no entran en ninguna otra columna) e inact_golpe/inact_bloqueo (aturdimiento real medido, ver «inactivo»)
    cols = ["accion", "mov", "n_aire", "n_golpe", "n_bloqueo", "n_cortada", "agarre", "arranque", "activos", "tramos",
            "total", "recup", "primer_golpe", "ventaja_golpe", "derribo", "ventaja_bloqueo", "dano", "guardia_rival",
            "hitstun", "blockstun", "inact_golpe", "inact_bloqueo", "g_dano", "g_aturd", "g_guardia", "g_ang", "f138"]
    out = ["\t".join(cols)]
    for act, es_all in sorted(groups.items()):
        es = [e for e in es_all if e["resultado"] != "cortada"]
        air = [e for e in es if e["resultado"] == "aire"]
        hit = [e for e in es if e["resultado"].startswith(("golpe", "agarre", "dano"))]
        blk = [e for e in es if e["resultado"].startswith("bloqueo")]
        row = [act, es_all[0]["mov"], len(air), len(hit), len(blk), len(es_all) - len(es),
               int(any(e["resultado"].startswith("agarre") for e in es)),
               join_vals([e["arranque"] for e in es]), join_vals([e["activos"] for e in es]),
               join_vals([e["tramos"] or None for e in es]),
               join_vals([e["total"] for e in (air or es)]), join_vals([e["recup"] for e in (air or es)]),
               join_vals([e["primer_golpe"] for e in es]),
               join_vals([e["ventaja"] for e in hit]), join_vals([e["derribo"] for e in hit]),
               join_vals([e["ventaja"] for e in blk]),
               join_vals([e.get("dano") for e in hit]), join_vals([e.get("guardia_rival") for e in blk]),
               join_vals([e.get("hitstun") for e in hit]), join_vals([e.get("blockstun") for e in blk]),
               join_vals([e.get("inactivo") for e in hit]), join_vals([e.get("inactivo") for e in blk]),
               join_vals([e["g_dano"] for e in es]), join_vals([e["g_aturd"] for e in es]),
               join_vals([e["g_guardia"] for e in es]), join_vals([e["g_ang"] for e in es]),
               join_vals([e["f138"] for e in es])]
        out.append("\t".join(fmt(v) for v in row))
    return "\n".join(out)


def detail(execs, only_attacks):
    cols = ["volcado", "frame", "accion", "mov", "dur", "cadena", "resultado", "arranque", "activos", "tramos", "total", "recup",
            "primer_golpe", "ventaja", "derribo", "golpes", "dano", "guardia_rival", "hitstun", "blockstun", "inactivo",
            "cortada_en", "tramos_temp", "paron", "g_dano", "g_aturd", "g_guardia", "g_ang", "g_dir", "f138"]
    out = ["\t".join(cols)]
    for e in execs:
        if only_attacks and not e["ataque"]:
            continue
        out.append("\t".join(fmt(e.get(c)) for c in cols))
    return "\n".join(out)


def state(slots, f0, f1):
    keys = ["frame", "hueco", "nombre", "curso", "mov", "fa", "libre", "ent", "g_espera", "g_dur", "g_activo",
            "g_num", "n_recib", "golpe_recib", "vida", "guardia", "hitstun", "blockstun", "f128", "f12c", "x", "y"]
    print("\t".join(keys))
    for f in range(f0, f1 + 1):
        for s in sorted(slots):
            r = slots[s].get(f)
            if r is not None:
                print("\t".join(r[k] for k in keys))


def main():
    ap = argparse.ArgumentParser(description="frame data desde SCON4_FRAMEDATA")
    ap.add_argument("tsv", nargs="+")
    ap.add_argument("--hueco", type=int, default=0)
    ap.add_argument("--detalle", action="store_true", help="una fila por ejecución")
    ap.add_argument("--todas", action="store_true", help="con --detalle, también las acciones que no son ataques")
    ap.add_argument("--estado", nargs=2, type=int, metavar=("F0", "F1"))
    a = ap.parse_args()
    execs = []
    for path in a.tsv:
        slots = by_slot(read(path))
        if not slots:
            sys.exit(f"framedata: {path}: sin filas de combate")
        if a.estado:
            state(slots, *a.estado)
            return
        if a.hueco not in slots:
            sys.exit(f"framedata: {path}: no hay hueco {a.hueco} (hay {sorted(slots)})")
        for e in analyse(slots, a.hueco):
            e["volcado"] = os.path.basename(path)
            execs.append(e)
    print(detail(execs, not a.todas) if a.detalle else table(execs))


if __name__ == "__main__":
    main()
