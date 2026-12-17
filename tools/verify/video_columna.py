#!/usr/bin/env python3
# RKO (23/11/26 21:38) — T8.24 (A): la COLUMNA DEL VÍDEO del port (SCON4_PAD_VIDEO) frente a Dolphin, EVENTO A EVENTO (ADR 007, decisión 19).
# La columna del port da por fila (frame lógico) los fotogramas mostrados y los búferes de AI desde la fila anterior, con el FNV-1a 64 de sus
# bytes SEGUIDOS; el FNV no se puede partir ni juntar, y el reparto en filas depende del calendario (8ing sale un campo más tarde; la fase de
# la AI frente a la fila). Por eso se compara la SECUENCIA de eventos, cada uno con su FNV-1a 64 desde la base, en los dos lados:
#  - Dolphin: tools/oracle/video_columna.sh (gancho tools/tdol/video_hash.py: «VHF/VHA …» por OSReport);
#  - el port: tools/verify/video_columna_port.sh corre scon4-core bajo gdb con tools/verify/video_columna_gdb.py, que en cada llamada a
#    padr_video_hook (el gancho de la columna, port/src/os/pad.c) calcula el hash del evento LLAMANDO al propio padr_video_hook con el
#    acumulador a la base y después lo repone: la columna de esa ejecución sale byte a byte igual que sin gdb (se comprueba).
# Subórdenes:
#   video_columna.py dolphin OSREPORT.log DIR      cose el log (tools/oracle/sonido_log.py) → DIR/eventos.tsv (+ lock.txt); cuentas por stdout
#   video_columna.py port EVENTOS_GDB PAD_LOG DIR  eventos del port (gdb) + el SCON4_PAD_LOG de la misma ejecución → DIR/eventos.tsv; comprueba
#                                                  que las filas casan con los eventos (cuántos por fila y, con I = 1 o A = 1, el hash)
#   video_columna.py compara DOLPHIN/eventos.tsv PORT/eventos.tsv [--dolphin-a DOLPHIN_A/eventos.tsv] [--informe F]
#                                                  por vídeo: fotogramas (n.º y hash, en orden) y búferes de AI (en orden; dónde difieren)
# eventos.tsv: tipo (F fotograma | A búfer de AI) · seq (desde 1, por tipo) · n (F: lbl_80240358+0x44 tras sumar; - si no se sabe) · frame
# lógico · hash (16 cifras) · dir (dirección de consola) · bytes. Solo la biblioteca estándar. Prueba: tools/verify/test_video_columna.py.
# Receta de T8.24 (la del informe): los fotogramas de Dolphin de una ejecución con VC_SOLO=F y los búferes de otra con VC_SOLO=A
# VC_SIN_ALINEAR=1 (el gancho F cuesta ≈ 3,8 M instrucciones por fotograma y alarga el vídeo ×1,5 en tiempo emulado: los fotogramas no
# cambian, el número de búferes sí; con alinear.hooks la UART pierde ~20 líneas VHA), y el port con video_columna_port.sh.
import argparse
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "oracle"))
import sonido_log as sl   # noqa: E402

BASE = "cbf29ce484222325"
CEROS_AI = "c42a06f7e7a28e25"   # FNV-1a 64 de un búfer de AI de 0x3C0 B a cero (8ing, mudo, y la cola tras el final del audio)
H8 = re.compile(r"[0-9a-f]{8}")
CAB = "tipo\tseq\tn\tframe\thash\tdir\tbytes"


def valida(m):
    t = m.split()
    if t[0] == "VHF":
        return len(t) == 8 and t[1].isdigit() and t[2].isdigit() and all(H8.fullmatch(x) for x in t[3:])
    if t[0] == "VHA":
        return len(t) == 7 and t[1].isdigit() and all(H8.fullmatch(x) for x in t[2:])
    if t[0] == "LOCK":
        return len(t) == 8 and all(H8.fullmatch(x) for x in t[1:])
    if t[0] == "XFB":
        return len(t) == 4 and all(H8.fullmatch(x) for x in t[1:])
    return True


def lee_eventos(ruta):
    ev = []
    for ln in open(ruta):
        if ln.startswith("tipo") or not ln.strip():
            continue
        t, seq, n, fr, h, d, b = ln.rstrip("\n").split("\t")
        ev.append({"tipo": t, "seq": int(seq), "n": None if n == "-" else int(n), "frame": int(fr), "hash": h, "dir": d,
                   "bytes": int(b)})
    return ev


def escribe_eventos(ruta, ev):
    with open(ruta, "w") as o:
        o.write(CAB + "\n")
        for e in ev:
            o.write(f"{e['tipo']}\t{e['seq']}\t{'-' if e['n'] is None else e['n']}\t{e['frame']}\t{e['hash']}\t{e['dir']}\t{e['bytes']}\n")


def cmd_dolphin(a):
    sl.MARCAS = re.compile(r"(VHF |VHA |LOCK |XFB |ANCLA|SEED 0x)")
    lineas = [re.sub(r"^.*?N\[OSREPORT\]: ", "", ln.rstrip("\n").replace("\r", "")) for ln in open(a.log, errors="replace")]
    msgs, abiertos, cosidas = sl.reparar(lineas)
    malos = [m for m in msgs if sl.MARCAS.match(m) and not valida(m)]
    ev, lock = [], []
    for m in msgs:
        if not sl.MARCAS.match(m) or not valida(m):
            continue
        t = m.split()
        if t[0] == "VHF":
            ev.append({"tipo": "F", "seq": int(t[1]), "n": int(t[2]), "frame": int(t[3], 16), "hash": t[4] + t[5], "dir": t[6],
                       "bytes": int(t[7], 16)})
        elif t[0] == "VHA":
            ev.append({"tipo": "A", "seq": int(t[1]), "n": None, "frame": int(t[2], 16), "hash": t[3] + t[4], "dir": t[5], "bytes": 0x3C0})
        elif t[0] == "LOCK":
            lock.append(m)
    # en orden de seq por tipo (el orden de escritura entre tipos lo puede cambiar una interrupción); huecos = líneas perdidas
    out = []
    for tipo in "FA":
        xs = sorted((e for e in ev if e["tipo"] == tipo), key=lambda e: e["seq"])
        seqs = [e["seq"] for e in xs]
        rep = len(seqs) - len(set(seqs))
        huecos = [s for s in range(1, (seqs[-1] if seqs else 0) + 1) if s not in set(seqs)]
        print(f"{tipo}: {len(xs)} eventos, seq 1..{seqs[-1] if seqs else 0}, repetidos {rep}, huecos {len(huecos)}"
              + (f" (los primeros: {huecos[:10]})" if huecos else ""))
        out += xs
    out.sort(key=lambda e: (e["frame"], e["tipo"] == "F", e["seq"]))
    Path(a.dir).mkdir(parents=True, exist_ok=True)
    escribe_eventos(Path(a.dir) / "eventos.tsv", out)
    with open(Path(a.dir) / "lock.txt", "w") as o:
        o.write("".join(x + "\n" for x in lock))
    print(f"mensajes = {len(msgs)}; cosidos = {cosidas}; abiertos = {len(abiertos)}; no validan = {len(malos)}; LOCK = {len(lock)}")
    for m in malos[:10]:
        print("  no valida: " + m[:160])
    return 0


def lee_padlog(ruta):
    """filas de SCON4_PAD_LOG con la columna del vídeo (la última): [(frame, I, HI, A, HA)]"""
    filas = []
    for ln in open(ruta, errors="replace"):
        if ln.startswith("#") or not ln.strip():
            continue
        t = ln.split()
        v = t[-1].split("/")
        if len(v) != 4:
            raise SystemExit(f"{ruta}: la última columna no es la del vídeo (¿sin SCON4_PAD_VIDEO=1?): {t[-1]}")
        filas.append((int(t[0]), int(v[0]), v[1], int(v[2]), v[3]))
    return filas


def cmd_port(a):
    """EVENTOS_GDB: «tipo dir bytes hash» por llamada a padr_video_hook, en orden (video_columna_gdb.py)"""
    crudos = []
    for ln in open(a.gdb):
        t = ln.split()
        if len(t) == 5 and t[0] == "VCEV":
            crudos.append((int(t[1]), int(t[2], 16), int(t[3]), t[4]))
    filas = lee_padlog(a.padlog)
    # reparto: los eventos de una fila son los que llegaron desde la fila anterior (en orden); la fila los cuenta por tipo
    ev, k, mal, uno_ok, uno_n, n_f = [], 0, 0, 0, 0, 0
    seq = {0: 0, 1: 0}
    for fr, ni, hi, na, ha in filas:
        cuenta = {0: 0, 1: 0}
        prim = {0: None, 1: None}
        while k < len(crudos) and cuenta[0] + cuenta[1] < ni + na:
            tipo, d, b, h = crudos[k]
            cuenta[tipo] += 1; seq[tipo] += 1
            if prim[tipo] is None: prim[tipo] = h
            if tipo == 0:
                n_f += 1
            ev.append({"tipo": "FA"[tipo], "seq": seq[tipo], "n": None, "frame": fr, "hash": h, "dir": f"{d:08x}", "bytes": b})
            k += 1
        if cuenta[0] != ni or cuenta[1] != na:
            mal += 1
            if mal <= 5: print(f"  fila {fr}: la columna dice I={ni} A={na}, gdb {cuenta[0]}/{cuenta[1]}")
        for tipo, nn, hh in ((0, ni, hi), (1, na, ha)):
            if nn == 1:
                uno_n += 1
                uno_ok += prim[tipo] == hh
            if nn == 0 and hh != BASE:
                mal += 1
    print(f"eventos gdb = {len(crudos)} (F {sum(1 for c in crudos if c[0] == 0)}, A {sum(1 for c in crudos if c[0] == 1)}); "
          f"repartidos = {k}; filas = {len(filas)}; filas que no casan = {mal}; filas con un solo evento: {uno_ok}/{uno_n} con el mismo hash")
    Path(a.dir).mkdir(parents=True, exist_ok=True)
    escribe_eventos(Path(a.dir) / "eventos.tsv", ev)
    return 0 if (mal == 0 and k == len(crudos) and uno_ok == uno_n) else 1


def videos(ev):
    """parte los fotogramas en vídeos (Dolphin: n vuelve a 1; port: hueco de frames) y asigna cada búfer de AI al vídeo de su tramo"""
    fs = [e for e in ev if e["tipo"] == "F"]
    tramos = []
    for e in fs:
        # (entre dos fotogramas de un vídeo hay 1-3 frames; entre vídeos, ≥ 15: Tomy → 8ing 18 en Dolphin)
        nuevo = not tramos or (e["n"] == 1 if e["n"] is not None else e["frame"] - tramos[-1][-1]["frame"] > 8)
        if nuevo: tramos.append([])
        tramos[-1].append(e)
    return tramos


def segmenta_ai(ev, nt):
    """búferes de AI en nt tramos por huecos de frames (> 20 frames sin búferes = otro vídeo)"""
    xs = [e for e in ev if e["tipo"] == "A"]
    seg = []
    for e in xs:
        if not seg or e["frame"] - seg[-1][-1]["frame"] > 20: seg.append([])
        seg[-1].append(e)
    return seg


def compara_listas(nombre, a, b, out, cola_ceros=False):
    """True si iguales; con cola_ceros, también si solo cambia el NÚMERO de búferes a cero del final (cuándo se para la AI tras el último
    audio: depende de en qué campo cae la parada frente al temporizador de la AI, es decir, del calendario ±1 campo)"""
    ha, hb = [e["hash"] for e in a], [e["hash"] for e in b]
    igual = ha == hb
    pref = next((i for i, (x, y) in enumerate(zip(ha, hb)) if x != y), min(len(ha), len(hb)))
    suf = 0
    while suf < min(len(ha), len(hb)) - pref and ha[-1 - suf] == hb[-1 - suf]: suf += 1
    linea = f"{nombre}: Dolphin {len(ha)} · port {len(hb)} · " + ("IGUALES en orden y valor" if igual else
            f"iguales los {pref} primeros y los {suf} últimos")
    out.append(linea)
    if not igual:
        # alineación: ¿la del port es la de Dolphin con eventos de más o de menos en un sitio? (prefijo + sufijo cubren todo)
        cubre = pref + suf >= min(len(ha), len(hb))
        da, db = a[pref:len(a) - suf], b[pref:len(b) - suf]
        out.append(f"  distintos: Dolphin {len(da)} (frames {da[0]['frame'] if da else '-'}…{da[-1]['frame'] if da else '-'}), "
                   f"port {len(db)} (frames {db[0]['frame'] if db else '-'}…{db[-1]['frame'] if db else '-'})"
                   + ("; el resto, idéntico (solo una diferencia de número en ese tramo)" if cubre else ""))
        if da and db:
            for x, y in list(zip(da, db))[:3]:
                out.append(f"    Dolphin seq {x['seq']} f {x['frame']} {x['hash']} · port seq {y['seq']} f {y['frame']} {y['hash']}")
        ceros = [e for e in da + db]
        out.append("  hashes del tramo distinto: " + ", ".join(sorted({e['hash'] for e in ceros})[:4]))
        if cola_ceros and cubre and suf == 0 and all(e["hash"] == CEROS_AI for e in ceros):
            out.append("  → DIFERENCIA CONOCIDA: solo el número de búferes a cero de la cola (la parada cae en otro campo frente al "
                       "temporizador de la AI: calendario); todo el audio, igual en orden y valor")
            return True
    return igual


def cmd_compara(a):
    d, p = lee_eventos(a.dolphin), lee_eventos(a.port)
    if a.dolphin_a:   # los búferes de AI de otra ejecución (VC_SOLO=A: el gancho F alarga el vídeo ×1,5 en tiempo emulado)
        d = [e for e in d if e["tipo"] == "F"] + [e for e in lee_eventos(a.dolphin_a) if e["tipo"] == "A"]
    out = []
    td, tp = videos(d), videos(p)
    nombres = ["Tomy", "8ing", "apertura", "4.º", "5.º"]
    out.append(f"fotogramas: Dolphin {sum(map(len, td))} en {len(td)} vídeos {[len(t) for t in td]} · port {sum(map(len, tp))} en {len(tp)} "
               f"{[len(t) for t in tp]}")
    ok = len(td) == len(tp)
    for i, (x, y) in enumerate(zip(td, tp)):
        ok &= compara_listas(f"  fotogramas {nombres[i]}", x, y, out)
    out.append("  fotogramas, todos en orden: " + ("IGUALES" if [e["hash"] for t in td for e in t] == [e["hash"] for t in tp for e in t]
                                                  else "DISTINTOS"))
    sd, sp = segmenta_ai(d, len(td)), segmenta_ai(p, len(tp))
    out.append(f"búferes de AI: Dolphin {sum(map(len, sd))} en {len(sd)} tramos {[len(s) for s in sd]} · port {sum(map(len, sp))} en "
               f"{len(sp)} {[len(s) for s in sp]}")
    oka = len(sd) == len(sp)
    nai = ["Tomy y 8ing (mudo: ceros)", "apertura"] if len(sd) == 2 else nombres
    for i, (x, y) in enumerate(zip(sd, sp)):
        oka &= compara_listas(f"  AI {nai[i]}", x, y, out, cola_ceros=True)
    out.append("RESULTADO: " + ("IGUAL (fotogramas y búferes en orden y valor" + (", con diferencia conocida" if any("CONOCIDA" in x for x in out)
               else "") + ")" if ok and oka else "DISTINTO"))
    txt = "\n".join(out)
    print(txt)
    if a.informe:
        Path(a.informe).write_text(txt + "\n")
    return 0 if ok and oka else 1


def main():
    ap = argparse.ArgumentParser(description="la columna del vídeo frente a Dolphin, evento a evento")
    sp = ap.add_subparsers(dest="cmd", required=True)
    p = sp.add_parser("dolphin"); p.add_argument("log"); p.add_argument("dir")
    p = sp.add_parser("port"); p.add_argument("gdb"); p.add_argument("padlog"); p.add_argument("dir")
    p = sp.add_parser("compara"); p.add_argument("dolphin"); p.add_argument("port"); p.add_argument("--informe")
    p.add_argument("--dolphin-a", help="eventos.tsv de Dolphin de donde tomar los búferes de AI (los fotogramas, de DOLPHIN)")
    a = ap.parse_args()
    return {"dolphin": cmd_dolphin, "port": cmd_port, "compara": cmd_compara}[a.cmd](a)


if __name__ == "__main__":
    sys.exit(main())
