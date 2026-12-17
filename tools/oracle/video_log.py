#!/usr/bin/env python3
# RKO (22/11/26 23:42) — T8.19 (D): repara el log OSREPORT de un T-DOL de vídeo (tools/oracle/video_dolphin.sh) con el método de
# tools/oracle/sonido_log.py (una interrupción puede escribir EN MEDIO de una línea del hilo principal) y valida cada mensaje.
#   video_log.py osreport.log SALIDA_DIR → vid.txt (VID y HVQ en orden de escritura), lock.txt, xfb.txt; por stdout, las cuentas
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import sonido_log as sl   # noqa: E402

sl.MARCAS = re.compile(r"(VID [A-Z0-9]{2,3} |HVQ |LOCK |XFB |ANCLA|SEED 0x)")
NHEX = {"H4M": 6, "RD": 7, "CB": 4, "AI": 3, "VI": 6, "SH": 4, "DI": 3, "DP": 4}
H8 = re.compile(r"[0-9a-f]{8}")


def valida(m):
    t = m.split()
    if t[0] == "VID":
        return len(t) >= 2 and t[1] in NHEX and len(t) == 2 + NHEX[t[1]] and all(H8.fullmatch(x) for x in t[2:])
    if t[0] == "HVQ":
        return (len(t) == 8 and t[1].isdigit() and H8.fullmatch(t[2]) and re.fullmatch(r"[0-9a-f]+", t[3])
                and all(H8.fullmatch(x) for x in t[4:]))
    if t[0] == "LOCK":
        return len(t) == 8 and all(H8.fullmatch(x) for x in t[1:])
    if t[0] == "XFB":
        return len(t) == 4 and all(H8.fullmatch(x) for x in t[1:])
    return True


def main(log, out):
    lineas = []
    for ln in open(log, errors="replace"):
        ln = ln.rstrip("\n").replace("\r", "")
        lineas.append(re.sub(r"^.*?N\[OSREPORT\]: ", "", ln))
    msgs, abiertos, cosidas = sl.reparar(lineas)
    malos = [m for m in msgs if sl.MARCAS.match(m) and not valida(m)]
    n = {}
    with open(f"{out}/vid.txt", "w") as v, open(f"{out}/lock.txt", "w") as lk, open(f"{out}/xfb.txt", "w") as x:
        for m in msgs:
            if not sl.MARCAS.match(m) or not valida(m):
                continue
            k = " ".join(m.split()[:2]) if m.startswith("VID") else m.split()[0]
            n[k] = n.get(k, 0) + 1
            if m.startswith(("VID", "HVQ")): v.write(m + "\n")
            elif m.startswith("LOCK"): lk.write(m + "\n")
            elif m.startswith("XFB"): x.write(m + "\n")
    print(f"mensajes = {len(msgs)}; cosidos = {cosidas}; abiertos = {len(abiertos)}; no validan = {len(malos)}")
    print("cuentas = " + " ".join(f"{k}:{c}" for k, c in sorted(n.items())))
    for m in malos[:10]:
        print("  no valida: " + m[:160])


if __name__ == "__main__":
    main(*sys.argv[1:3])
