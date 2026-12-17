#!/usr/bin/env python3
# RKO (22/11/26 20:16) — T8.18 (B): compara dos trazas «SV1» del sonido (formato en port/include/os/sontraza.h y build/t818/AVISOS.md):
# la del port (SCON4_SONIDO_TRAZA) y la de Dolphin (log del T-DOL con los ganchos de tools/tdol/sonido.hooks; se toma cada línea desde
# «SV1 »). También vale port contra port (determinismo, o el port con un parche frente al del árbol).
#
# Qué compara:
#  1. VIDAS DE LAS VOCES: cada vida es VS (hwStart) … VE (salDeactivateVoice con la voz activa) de una voz de la DSP, con su muestra (SP,
#     hwInitSamplePlayback) y el efecto que la pidió (FX, sndFXStartPara, en el mismo rt). Las dos listas de vidas se casan por la
#     secuencia de (efecto, muestra) con difflib; de cada pareja se compara la voz, la duración en ms de audio (rt/256), el retraso FX→VS,
#     el corte (VB = hwBreak, VK = hwKeyOff, natural) y el desfase de frame y de rt entre los dos lados (que solo debería cambiar en las
#     cargas: Dolphin carga más despacio).
#  2. DTK: la secuencia de órdenes del DVD-stream (DP preparar, DX cancelar, DE parar al final, DS «¿suena?», DA dirección), sus
#     resultados (DC) y el AI-stream (AI), casadas por secuencia; la LATENCIA de cada orden = tb del DC − tb de la emisión (ticks de
#     40,5 MHz; en Dolphin también DI, fin en la unidad); y los volúmenes y el estado del AI-stream (AV/AR/AP) y de MusyX (MV/MM).
# Uso: sontraza_cmp.py A B [--nombres port,dolphin] [--salida PREFIJO] [--max N] [--vidas] [--dtk]
#   Sin --vidas ni --dtk, las dos partes. Con --salida, PREFIJO.vidas.tsv y PREFIJO.dtk.tsv con todas las parejas.
#   Código de salida: 0 = iguales en lo comparado (secuencias, voces, duraciones, retrasos y resultados), 1 = diferencias, 2 = error.
import argparse
import difflib
import sys
from collections import Counter, defaultdict

DSPVOICE_SIZE = 0xF8   # sizeof(DSPvoice) (port/include/musyx/mx_tipos.h; mx_dspctrl.h: «salNumVoices × 0xF8 B»)
TB_HZ = 40_500_000     # time base de la consola = reloj virtual del port
CMD = {"DP": "preparar", "DX": "cancelar", "DE": "parar-al-final", "DS": "suena?", "DA": "direccion"}


def leer(ruta):
    ev = []
    with open(ruta, "r", errors="replace") as fh:
        for n, linea in enumerate(fh, 1):
            i = linea.find("SV1 ")
            if i < 0:
                continue
            c = linea[i:].split()
            if len(c) < 5:
                continue
            try:
                e = {"ev": c[1], "f": int(c[2]), "rt": int(c[3], 16), "tb": int(c[4], 16),
                     "a": [int(x, 16) for x in c[5:9]], "n": n}
            except ValueError:
                continue
            ev.append(e)
    # tb y rt en 32 bits: se desenvuelven (monótonos)
    for k in ("tb", "rt"):
        alto, prev = 0, None
        for e in ev:
            if prev is not None and e[k] + alto < prev - (1 << 31):
                alto += 1 << 32
            e[k] += alto
            prev = e[k]
    return ev


def vidas(ev):
    """las vidas de las voces y unos contadores de eventos"""
    activa = {}           # voz → vida abierta
    smp = {}              # voz → última muestra preparada
    fx_rt = []            # FX sin voz todavía: (rt, evento)
    out = []
    ignorados = Counter()
    for e in ev:
        t = e["ev"]
        if t == "FX":
            fx_rt.append(e)
        elif t == "SP":
            smp[e["a"][0]] = e["a"][1]
        elif t == "VS":
            v = e["a"][0]
            fx = None
            # el FX del mismo frame más reciente aún sin voz (synthFXStart arranca la primera voz en la misma llamada). Hasta un tic de
            # diferencia en rt: en Dolphin la interrupción del tic puede caer entre la entrada de sndFXStartPara (el gancho) y su
            # hwDisableIrq; en el port solo al rehabilitar interrupciones
            for j in range(len(fx_rt) - 1, -1, -1):
                if 0 <= e["rt"] - fx_rt[j]["rt"] <= 1280 and fx_rt[j]["f"] == e["f"]:
                    fx = fx_rt.pop(j)
                    break
            viejos = [x for x in fx_rt if e["rt"] - x["rt"] >= 256 * 1000]
            fx_rt = [x for x in fx_rt if e["rt"] - x["rt"] < 256 * 1000]
            for x in viejos:   # FX que no arrancó voz (o cuya línea VS se perdió en la UART de Dolphin): entra como «sin voz»
                out.append({"v": -1, "smp": -1, "fid": x["a"][0], "fx": x, "ini": x, "fin": None, "corte": "sin-voz", "est": -1})
            if v in activa:   # salActivateVoice sin VE previo: no debería (salActivateVoice llama a salDeactivateVoice); en Dolphin, una
                ignorados["VS-sobre-activa"] += 1   # línea VE perdida en la UART: la vida anterior se guarda sin fin (duración None)
                out.append(activa.pop(v))
            activa[v] = {"v": v, "smp": smp.get(v, -1), "fid": fx["a"][0] if fx else -1, "fx": fx, "ini": e, "fin": None,
                         "corte": "natural", "est": e["a"][1] if len(e["a"]) > 1 else -1}
        elif t in ("VB", "VK"):
            v = e["a"][0]
            if v in activa and activa[v]["corte"] == "natural":
                activa[v]["corte"] = t
        elif t == "VE":
            if len(e["a"]) < 2 or (e["a"][0] - e["a"][1]) % DSPVOICE_SIZE:
                ignorados["VE-raro"] += 1
                continue
            v = (e["a"][0] - e["a"][1]) // DSPVOICE_SIZE
            if v not in activa:
                ignorados["VE-inactiva"] += 1   # salDeactivateVoice vuelve sin hacer nada (state == 0)
                continue
            vida = activa.pop(v)
            vida["fin"] = e
            out.append(vida)
    for v, vida in activa.items():
        out.append(vida)   # vivas al acabar la traza
    for x in fx_rt:
        out.append({"v": -1, "smp": -1, "fid": x["a"][0], "fx": x, "ini": x, "fin": None, "corte": "sin-voz", "est": -1})
    out.sort(key=lambda x: (x["ini"]["n"]))
    return out, ignorados


def ficha(vd):
    return "%s:%s" % ("fx%04x" % vd["fid"] if vd["fid"] >= 0 else "macro", "%04x" % vd["smp"] if vd["smp"] >= 0 else "?")


def dur(vd):
    return None if vd["fin"] is None else (vd["fin"]["rt"] - vd["ini"]["rt"]) / 256.0


def retraso(vd):
    return None if vd["fx"] is None else (vd["ini"]["rt"] - vd["fx"]["rt"]) / 256.0


def comparar_vidas(A, B, nom, maxn, salida):
    va, ia = vidas(A)
    vb, ib = vidas(B)
    # se casan por el EFECTO (fid) solo: una vida «sin voz» (línea VS perdida en Dolphin) casa con la suya y no corre la secuencia
    fa, fb = ["fx%04x" % x["fid"] if x["fid"] >= 0 else "macro:%04x" % x["smp"] for x in va], \
        ["fx%04x" % x["fid"] if x["fid"] >= 0 else "macro:%04x" % x["smp"] for x in vb]
    sm = difflib.SequenceMatcher(None, fa, fb, autojunk=False)
    parejas, solo_a, solo_b = [], [], []
    for op, i1, i2, j1, j2 in sm.get_opcodes():
        if op == "equal":
            parejas += list(zip(va[i1:i2], vb[j1:j2]))
        else:
            solo_a += va[i1:i2]
            solo_b += vb[j1:j2]
    dif = Counter()
    filas = []
    desf = []   # (f de A, desfase de frame B−A, desfase de rt en ms)
    ejemplos = defaultdict(list)
    for x, y in parejas:
        d = []
        if "sin-voz" in (x["corte"], y["corte"]):
            dif["sin-voz"] += 1   # el efecto está en los dos lados; en uno, sin voz (o sin la línea VS): no se comparan los campos
            filas.append((x, y, ["sin-voz"], y["ini"]["f"] - x["ini"]["f"], (y["ini"]["rt"] - x["ini"]["rt"]) / 256.0))
            if len(ejemplos["sin-voz"]) < maxn:
                ejemplos["sin-voz"].append((x, y))
            continue
        if x["smp"] != y["smp"]:
            d.append("muestra")
        if x["v"] != y["v"]:
            d.append("voz")
        if dur(x) != dur(y):
            d.append("duracion")
        if retraso(x) != retraso(y):
            d.append("retraso")
        if x["corte"] != y["corte"]:
            d.append("corte")
        df = y["ini"]["f"] - x["ini"]["f"]
        drt = (y["ini"]["rt"] - x["ini"]["rt"]) / 256.0
        desf.append((x["ini"]["f"], df, drt))
        for k in d:
            dif[k] += 1
            if len(ejemplos[k]) < maxn:
                ejemplos[k].append((x, y))
        filas.append((x, y, d, df, drt))
    print("== Vidas de las voces: %s %d, %s %d (eventos ignorados: %s %s / %s %s)" %
          (nom[0], len(va), nom[1], len(vb), nom[0], dict(ia) or "-", nom[1], dict(ib) or "-"))
    print("   casadas por efecto: %d; solo en %s: %d; solo en %s: %d" % (len(parejas), nom[0], len(solo_a), nom[1], len(solo_b)))
    print("   diferencias en las casadas: %s" % (dict(dif) if dif else "ninguna (voz, duración, retraso FX→VS y corte iguales)"))
    # la duración por tipo de corte: con VK/VB el corte lo manda el juego por frames (16,68 ms) y la fase frente al tic de 5 ms puede no ser
    # la misma en los dos lados: diferencias de ±5 ms ahí son de alineación, no del sonido
    hd = defaultdict(Counter)
    for x, y in parejas:
        if dur(x) is not None and dur(y) is not None:
            hd["%s/%s" % (x["corte"], y["corte"])][dur(y) - dur(x)] += 1
    for k, c in sorted(hd.items()):
        print("     Δduración (%s − %s, ms) con corte %s: %s" % (nom[1], nom[0], k, dict(c.most_common(8))))
    for k, lst in ejemplos.items():
        for x, y in lst:
            print("     %-9s %s f=%d/%d voz %d/%d dur %s/%s ms retraso %s/%s corte %s/%s" %
                  (k, ficha(x), x["ini"]["f"], y["ini"]["f"], x["v"], y["v"], dur(x), dur(y), retraso(x), retraso(y), x["corte"], y["corte"]))
    for lado, lst in ((nom[0], solo_a), (nom[1], solo_b)):
        for x in lst[:maxn]:
            print("     solo %s: %s f=%d rt=%.0f ms voz %d dur %s corte %s" % (lado, ficha(x), x["ini"]["f"], x["ini"]["rt"] / 256.0, x["v"], dur(x),
                                                                       x["corte"]))
    # tramos de desfase constante (frame y ms de audio)
    tramos = []
    for f, df, drt in desf:
        if not tramos or tramos[-1][2] != df or tramos[-1][3] != drt:
            tramos.append([f, f, df, drt, 1])
        else:
            tramos[-1][1] = f
            tramos[-1][4] += 1
    print("   desfase (%s − %s) en frames: %s; en ms de audio: %s; tramos de desfase constante: %d" %
          (nom[1], nom[0], dict(Counter(d[1] for d in desf).most_common(6)), dict(Counter(d[2] for d in desf).most_common(6)), len(tramos)))
    for t in tramos[:maxn]:
        print("     f %d-%d: %+d frames, %+.0f ms de audio (%d vidas)" % tuple(t))
    if salida:
        with open(salida + ".vidas.tsv", "w") as fh:
            fh.write("# %s\tf\trt_ms\tvoz\tficha\tdur_ms\tretraso_ms\tcorte\t%s\tf\trt_ms\tvoz\tdur_ms\tretraso_ms\tcorte\tdesf_f\tdesf_ms\tdif\n" % nom)
            for x, y, d, df, drt in filas:
                fh.write("\t%d\t%.0f\t%d\t%s\t%s\t%s\t%s\t\t%d\t%.0f\t%d\t%s\t%s\t%s\t%d\t%.0f\t%s\n" % (
                    x["ini"]["f"], x["ini"]["rt"] / 256.0, x["v"], ficha(x), dur(x), retraso(x), x["corte"],
                    y["ini"]["f"], y["ini"]["rt"] / 256.0, y["v"], dur(y), retraso(y), y["corte"], df, drt, ",".join(d) or "="))
            for lado, lst in ((nom[0], solo_a), (nom[1], solo_b)):
                for x in lst:
                    fh.write("solo-%s\t%d\t%.0f\t%d\t%s\t%s\t%s\t%s\n" % (lado, x["ini"]["f"], x["ini"]["rt"] / 256.0, x["v"], ficha(x), dur(x),
                                                                       retraso(x), x["corte"]))
    return not dif and not solo_a and not solo_b


CB_DA, CB_DS = 0x800CDFF8, 0x800CE208   # callbacks del DTK de la dirección (E2 01) y de «¿suena?» (E2 00): src/game/dtk.c


def unidad(e):
    """una orden terminada en la unidad: DF del port (a = orden del SDK 6-10) o DI de Dolphin (a = DICMDBUF0, b/c = DICMDBUF1/2)"""
    if e["ev"] == "DF":
        return {6: "E1-preparar", 7: "E1-cancelar", 8: "E1-parar", 9: "E2-suena", 10: "E2-dir"}.get(e["a"][0], "?%d" % e["a"][0])
    a = e["a"][0]
    if a >> 24 == 0xE1:
        if (a >> 16) & 0xFF == 1:
            return "E1-cancelar"
        return "E1-parar" if len(e["a"]) > 2 and e["a"][1] == 0 and e["a"][2] == 0 else "E1-preparar"
    if a >> 24 == 0xE2:
        return {0: "E2-suena", 1: "E2-dir"}.get((a >> 16) & 0xFF, "E2-?")
    return None   # lecturas del disco y demás: no son del DVD-stream


def ordenes(ev):
    """las órdenes del DVD-stream: emisión → fin (DC, primer callback de la cola con esa dirección).
    RKO (22/11/26 20:20) — T8.18 (B): la referencia de Dolphin no lleva DS ni DA (sitio en el T-DOL; AVISOS de A), así que en LOS DOS lados se
    reconstruyen igual: DA se emite en la interrupción del AI-stream (AI) si la siguiente orden que acaba es la de CB_DA, y DS dentro de ese
    callback (DC CB_DA), con CB_DS (src/game/dtk.c: fn_800CDFB0 y fn_800CDFF8, sus únicos llamadores). En el port son las mismas horas."""
    cola = []
    out, ais, vols, unid = [], [], [], []
    sig_dc, nx = [None] * len(ev), None
    for i in range(len(ev) - 1, -1, -1):
        sig_dc[i] = nx
        if ev[i]["ev"] == "DC":
            nx = ev[i]
    for i, e in enumerate(ev):
        t = e["ev"]
        if t in ("DS", "DA"):
            continue   # se reconstruyen (arriba)
        if t == "AI":
            ais.append(e)
            if sig_dc[i] is not None and sig_dc[i]["a"][0] == CB_DA:
                o = {"ev": "DA", "ini": e, "cb": CB_DA, "fin": None, "res": None, "arg": ()}
                out.append(o)
                cola.append(o)
            continue
        if t in CMD:
            cb = e["a"][3] if t == "DP" else e["a"][1]
            o = {"ev": t, "ini": e, "cb": cb, "fin": None, "res": None,
                 "arg": (e["a"][1], e["a"][2]) if t == "DP" else ()}
            out.append(o)
            if cb:
                cola.append(o)
        elif t == "DC":
            for o in cola:
                if o["cb"] == e["a"][0]:
                    o["fin"], o["res"] = e, e["a"][1] - (1 << 32) if e["a"][1] & 0x80000000 else e["a"][1]
                    cola.remove(o)
                    break
            if e["a"][0] == CB_DA:
                o = {"ev": "DS", "ini": e, "cb": CB_DS, "fin": None, "res": None, "arg": ()}
                out.append(o)
                cola.append(o)
        elif t in ("AV", "AR", "AP", "MV", "MM"):
            vols.append(e)
        elif t in ("DI", "DF"):
            u = unidad(e)
            if u:
                unid.append((u, e))
    return out, ais, vols, unid


def ficha_o(o):
    s = CMD[o["ev"]]
    if o["ev"] == "DP":
        s += "(%x,%x)" % o["arg"]
    if o["res"] is not None and o["ev"] in ("DS", "DP"):   # la dirección (DA) avanza con el tiempo: se compara aparte
        s += "=%d" % o["res"]
    return s


def lat(o):
    return None if o["fin"] is None else o["fin"]["tb"] - o["ini"]["tb"]


def lat_txt(lst, clave, nombre_de):
    por = defaultdict(list)
    for o in lst:
        v = clave(o)
        if v is not None:
            por[o["ev"] if isinstance(o, dict) else o[0]].append(v)
    txt = []
    for k, v in sorted(por.items()):
        v.sort()
        txt.append("%s n=%d min %d med %d máx %d ticks (%.1f-%.1f µs)" % (nombre_de(k), len(v), v[0], v[len(v) // 2], v[-1],
                                                                      v[0] * 1e6 / TB_HZ, v[-1] * 1e6 / TB_HZ))
    return "; ".join(txt) or "-"


def comparar_dtk(A, B, nom, maxn, salida):
    oa, aia, vla, ua = ordenes(A)
    ob, aib, vlb, ub = ordenes(B)
    fa, fb = [ficha_o(o) for o in oa], [ficha_o(o) for o in ob]
    sm = difflib.SequenceMatcher(None, fa, fb, autojunk=False)
    ok = True
    print("== DTK: órdenes %s %d, %s %d; AI-stream %d/%d; volúmenes y estado %d/%d; fin en la unidad (DF del port / DI de Dolphin) %d/%d" %
          (nom[0], len(oa), nom[1], len(ob), len(aia), len(aib), len(vla), len(vlb), len(ua), len(ub)))
    parejas = []
    nd = 0
    ops = sm.get_opcodes()
    for k, (op, i1, i2, j1, j2) in enumerate(ops):
        if op == "equal":
            parejas += list(zip(oa[i1:i2], ob[j1:j2]))
        elif k == len(ops) - 1 and (i1 == i2 or j1 == j2):
            print("   cola fuera de la ventana común (un lado acaba antes): %s %d, %s %d órdenes" % (nom[0], i2 - i1, nom[1], j2 - j1))
        else:
            ok = False
            nd += 1
            if nd <= maxn:
                print("   %s: %s %s | %s %s" % (op, nom[0], [(fa[i], oa[i]["ini"]["f"]) for i in range(i1, min(i2, i1 + maxn))],
                                             nom[1], [(fb[j], ob[j]["ini"]["f"]) for j in range(j1, min(j2, j1 + maxn))]))
    print("   casadas: %d de %d/%d (bloques distintos: %d)" % (len(parejas), len(oa), len(ob), nd))
    for lado, lst in ((nom[0], oa), (nom[1], ob)):
        print("   latencia emisión→callback en %s: %s" % (lado, lat_txt(lst, lat, lambda k: CMD[k])))
    # el fin en la unidad: secuencia de órdenes de la unidad (DF/DI) y latencia desde la emisión (cola FIFO por tipo de orden del SDK)
    for lado, ul in ((nom[0], ua), (nom[1], ub)):
        if ul:
            print("   órdenes de la unidad en %s: %s" % (lado, dict(Counter(u for u, _ in ul))))
    if ua and ub:
        sa, sb = [u for u, _ in ua], [u for u, _ in ub]
        if sa != sb:
            ok = False
            m = difflib.SequenceMatcher(None, sa, sb, autojunk=False)
            k = 0
            for op, i1, i2, j1, j2 in m.get_opcodes():
                if op != "equal" and k < maxn:
                    k += 1
                    print("   unidad %s: %s %s | %s %s" % (op, nom[0], [(sa[i], ua[i][1]["f"]) for i in range(i1, min(i2, i1 + 4))],
                                                       nom[1], [(sb[j], ub[j][1]["f"]) for j in range(j1, min(j2, j1 + 4))]))
    # desfase de frame entre los dos lados en las órdenes casadas: histograma y tramos
    hist = Counter()
    dfin_h = Counter()
    for x, y in parejas:
        hist[y["ini"]["f"] - x["ini"]["f"]] += 1
        if x["fin"] is not None and y["fin"] is not None:
            dfin_h[(y["fin"]["f"] - y["ini"]["f"]) - (x["fin"]["f"] - x["ini"]["f"])] += 1
    print("   desfase de frame de la emisión (%s − %s): %s; frames emisión→fin (%s − %s): %s" %
          (nom[1], nom[0], dict(hist.most_common(8)), nom[1], nom[0], dict(dfin_h.most_common(6))))
    for lado, ais in ((nom[0], aia), (nom[1], aib)):
        if len(ais) > 1:
            d = Counter(ais[i]["tb"] - ais[i - 1]["tb"] for i in range(1, len(ais)))
            c = Counter(e["a"][0] for e in ais)
            print("   AI-stream en %s: %d interrupciones; intervalo (ticks) %s; cuenta %s" % (lado, len(ais), dict(d.most_common(4)),
                                                                                         dict(c.most_common(3))))
    # desde el primer sndVolume (MV) de cada lado: las llamadas a 0 del AIInit del SDK, antes, no salen en el log de Dolphin (ver informe)
    for nm, vl in (("a", vla), ("b", vlb)):
        i = next((k for k, e in enumerate(vl) if e["ev"] == "MV"), 0)
        del vl[:i]
    tipos = set(e["ev"] for e in vla) & set(e["ev"] for e in vlb)
    sva = [(e["ev"], tuple(e["a"])) for e in vla if e["ev"] in tipos]
    svb = [(e["ev"], tuple(e["a"])) for e in vlb if e["ev"] in tipos]
    print("   volúmenes/estado (tipos comunes %s): %s %d, %s %d: %s" % (",".join(sorted(tipos)), nom[0], len(sva), nom[1], len(svb),
                                                                       "IGUALES" if sva == svb else "DISTINTOS"))
    if sva != svb:
        ok = False
        m = difflib.SequenceMatcher(None, sva, svb, autojunk=False)
        k = 0
        va_ = [e for e in vla if e["ev"] in tipos]
        vb_ = [e for e in vlb if e["ev"] in tipos]
        for op, i1, i2, j1, j2 in m.get_opcodes():
            if op != "equal" and k < maxn:
                k += 1
                print("     %s: %s %s | %s %s" % (op, nom[0], ["%s=%s@%d" % (e["ev"], ",".join("%x" % q for q in e["a"]), e["f"]) for e in va_[i1:i1 + 4]],
                                                 nom[1], ["%s=%s@%d" % (e["ev"], ",".join("%x" % q for q in e["a"]), e["f"]) for e in vb_[j1:j1 + 4]]))
    if salida:
        with open(salida + ".dtk.tsv", "w") as fh:
            fh.write("# orden\t%s_f\t%s_lat\t%s_res\t%s_f\t%s_lat\t%s_res\tdesf_f\n" % (nom[0], nom[0], nom[0], nom[1], nom[1], nom[1]))
            for x, y in parejas:
                fh.write("%s\t%d\t%s\t%s\t%d\t%s\t%s\t%d\n" % (ficha_o(x), x["ini"]["f"], lat(x), x["res"], y["ini"]["f"], lat(y), y["res"],
                                                             y["ini"]["f"] - x["ini"]["f"]))
    return ok


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("a")
    ap.add_argument("b")
    ap.add_argument("--nombres", default="A,B")
    ap.add_argument("--salida")
    ap.add_argument("--max", type=int, default=8)
    ap.add_argument("--vidas", action="store_true")
    ap.add_argument("--dtk", action="store_true")
    o = ap.parse_args()
    nom = tuple(o.nombres.split(",", 1))
    try:
        A, B = leer(o.a), leer(o.b)
    except OSError as e:
        print("sontraza_cmp: %s" % e, file=sys.stderr)
        return 2
    if not A or not B:
        print("sontraza_cmp: traza vacía (%s: %d líneas SV1, %s: %d)" % (o.a, len(A), o.b, len(B)), file=sys.stderr)
        return 2
    todo = not o.vidas and not o.dtk
    ok = True
    if o.vidas or todo:
        ok &= comparar_vidas(A, B, nom, o.max, o.salida)
    if o.dtk or todo:
        ok &= comparar_dtk(A, B, nom, o.max, o.salida)
    print("RESULTADO: %s" % ("IGUALES" if ok else "DIFERENCIAS"))
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
