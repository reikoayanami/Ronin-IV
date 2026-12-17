#!/usr/bin/env python3
# RKO (22/11/26 20:35) — T8.18 (A): REPARA el log OSREPORT de un T-DOL con ganchos de sonido. Los ganchos de tools/tdol/sonido.hooks corren en
# interrupciones (DVD, AI, el tic de MusyX) y su OSReport puede caer EN MEDIO de una línea que el hilo principal está escribiendo (LOCK,
# XFB, ANCLA): la línea interrumpida queda partida en dos y la de la interrupción, pegada detrás de su primera mitad (medido: 10-30 por
# ejecución, p. ej. «LOCK 00001ec8 … f8c18bb8 SV1 SP 7880 …» y en la línea siguiente « 55175520»). Una interrupción se escribe entera
# (puede a su vez cortarla otra, anidada: también se trata). Reconstrucción: cada línea física acaba donde acaba el mensaje más interior;
# un trozo sin marca al principio de línea continúa el último mensaje abierto. Después se comprueba el número de campos de cada mensaje.
#   sonido_log.py osreport.log SALIDA_DIR   → SALIDA_DIR/sv1.txt (SV1 en orden de escritura), lock.txt, xfb.txt, anclas.txt,
#                                              anclas.tsv, frames_map.tsv y
#                                              log_reparado.txt (cuántas líneas se reconstruyeron y las que no validan)
import re
import sys

MARCAS = re.compile(r"(SV1 [A-Z]{2} |LOCK |XFB |ANCLA|SEED 0x)")
# campos hexadecimales tras «SV1 EV f» (tools/tdol/sonido.hooks)
NHEX = {"VS": 4, "VE": 4, "VB": 3, "VK": 3, "SP": 4, "FX": 6, "FK": 3, "MV": 5, "MM": 6, "DP": 6, "DX": 4, "DE": 4, "DS": 4, "DA": 4,
        "DC": 4, "AI": 3, "DI": 6, "AV": 3, "AR": 3, "AP": 3, "RV": 6}


def valida(m):
    t = m.split()
    if t[0] == "SV1":
        return len(t) >= 3 and t[1] in NHEX and t[2].isdigit() and len(t) == 3 + NHEX[t[1]] and             all(re.fullmatch(r"[0-9a-f]{8}", x) for x in t[3:])
    if t[0] == "LOCK":
        return len(t) == 8 and all(re.fullmatch(r"[0-9a-f]{8}", x) for x in t[1:])
    if t[0] == "XFB":
        return len(t) == 4 and all(re.fullmatch(r"[0-9a-f]{8}", x) for x in t[1:])
    return True


def reparar(lineas):
    pila, salida, cosidas = [], [], 0
    for ln in lineas:
        cortes = [m.start() for m in MARCAS.finditer(ln)]
        if not cortes:
            if pila:
                salida.append(pila.pop() + ln); cosidas += 1
            else:
                salida.append(ln)
            continue
        lider, trozos = ln[:cortes[0]], [ln[a:b] for a, b in zip(cortes, cortes[1:] + [len(ln)])]
        if lider:
            if pila:
                pila[-1] += lider; cosidas += 1
            else:
                salida.append(lider)   # texto suelto del juego sin marca
        for tz in trozos[:-1]:
            pila.append(tz)            # interrumpido: sigue en una línea posterior
        salida.append(trozos[-1])
    return salida, pila, cosidas


def main(log, out):
    lineas = []
    for ln in open(log, errors="replace"):
        ln = ln.rstrip("\n").replace("\r", "")
        ln = re.sub(r"^.*?N\[OSREPORT\]: ", "", ln)
        lineas.append(ln)
    msgs, abiertos, cosidas = reparar(lineas)
    malos = [m for m in msgs if MARCAS.match(m) and not valida(m)]
    def esc(nombre, pref):
        with open(f"{out}/{nombre}", "w") as f:
            for m in msgs:
                if m.startswith(pref) and valida(m):
                    f.write(m + "\n")
    esc("sv1.txt", "SV1 "); esc("lock.txt", "LOCK "); esc("xfb.txt", "XFB ")
    with open(f"{out}/anclas.txt", "w") as f:
        for m in msgs:
            mm = re.match(r"(SEED 0x[0-9A-Fa-f]+|ANCLA(-SALTADA|-FALLO)? [0-9]+( f=[0-9]+ escena=-?[0-9]+ modo=-?[0-9]+)?)$", m)
            if mm: f.write(m + "\n")
    # anclas.tsv y frames_map.tsv como tdol_anclado.sh y dolphin_nogui.sh, pero con los mensajes reparados (el analizador de
    # tdol_anclado.sh se cae con una línea XFB partida: «int('SV1')»)
    xfb = [[int(x, 16) for x in m.split()[1:]] for m in msgs if m.startswith("XFB ") and valida(m)]
    lock = {}
    for m in msgs:
        if m.startswith("LOCK ") and valida(m):
            v = [int(x, 16) for x in m.split()[1:]]
            lock[v[0]] = v
    with open(f"{out}/frames_map.tsv", "w") as f:
        f.write("imagen\tframe_logico\tretrace\txfb\n")
        for i, v in enumerate(xfb):
            f.write(f"{i + 1}\t{v[0]}\t{v[1]}\t{v[2]:08x}\n")
    with open(f"{out}/anclas.tsv", "w") as f:
        f.write("ancla\tframe\tescena\tmodo\timagen\thsd_rand\tget_random\n")
        for m in msgs:
            mm = re.match(r"ANCLA (\d+) f=(\d+) escena=(-?\d+) modo=(-?\d+)$", m)
            if not mm: continue
            k, fr, e, mo = (int(x) for x in mm.groups())
            img = next((i + 1 for i, v in enumerate(xfb) if v[0] >= fr), 0)
            L = lock.get(fr)
            f.write(f"{k}\t{fr}\t{e}\t{mo}\t{img}\t" + (f"{L[5]:08x}\t{L[6]:08x}" if L else "-\t-") + "\n")
    with open(f"{out}/log_reparado.txt", "w") as f:
        f.write(f"líneas {len(lineas)}; mensajes {len(msgs)}; trozos cosidos {cosidas}; abiertos al final {len(abiertos)}; "
                f"sin validar {len(malos)}\n")
        for m in malos + [f"(abierto) {a}" for a in abiertos]:
            f.write(m + "\n")
    print(open(f"{out}/log_reparado.txt").readline().strip())


if __name__ == "__main__":
    if len(sys.argv) != 3:
        sys.exit("uso: sonido_log.py osreport.log SALIDA_DIR")
    main(sys.argv[1], sys.argv[2])
