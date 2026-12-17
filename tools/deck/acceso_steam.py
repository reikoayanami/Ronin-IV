#!/usr/bin/env python3
# RKO (17/12/26 19:16) — el acceso de Steam («juego que no es de Steam») del port en la Deck: lo lee de shortcuts.vdf (VDF binario) y, con
# --aplicar, lo pasa a Rōnin IV (nombre, ejecutable, carpeta de inicio e icono), conservando su appid (horas jugadas, colecciones e
# imágenes de la biblioteca). Steam tiene que estar CERRADO: si no, al salir reescribe el fichero con lo que tiene en memoria.
# Sin dependencias (python3 de SteamOS). Antes de escribir deja una copia: shortcuts.vdf.antes-ronin-AAAAMMDD-HHMMSS.
# Uso: acceso_steam.py [--vdf RUTA] [--buscar TEXTO]… [--aplicar --nombre N --exe RUTA --inicio DIR --icono PNG]
import argparse
import glob
import os
import shutil
import struct
import sys
import time


def leer(b, i=0):
    """un mapa del VDF binario desde b[i] (tras su cabecera); devuelve (dict ordenado, posición tras el 0x08)"""
    d = {}
    while True:
        t = b[i]
        i += 1
        if t == 0x08:
            return d, i
        f = b.index(0, i)
        k = b[i:f].decode("utf-8", "surrogateescape")
        i = f + 1
        if t == 0x00:
            d[k], i = leer(b, i)
        elif t == 0x01:
            f = b.index(0, i)
            d[k] = b[i:f].decode("utf-8", "surrogateescape")
            i = f + 1
        elif t == 0x02:
            d[k] = ("i32", struct.unpack_from("<I", b, i)[0])
            i += 4
        elif t == 0x07:
            d[k] = ("u64", struct.unpack_from("<Q", b, i)[0])
            i += 8
        else:
            raise ValueError(f"tipo VDF 0x{t:02x} desconocido en {i - 1}")


def escribir(d):
    o = bytearray()
    for k, v in d.items():
        kb = k.encode("utf-8", "surrogateescape") + b"\0"
        if isinstance(v, dict):
            o += b"\x00" + kb + escribir(v)
        elif isinstance(v, str):
            o += b"\x01" + kb + v.encode("utf-8", "surrogateescape") + b"\0"
        elif v[0] == "i32":
            o += b"\x02" + kb + struct.pack("<I", v[1])
        else:
            o += b"\x07" + kb + struct.pack("<Q", v[1])
    return bytes(o + b"\x08")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--vdf", help="por defecto, el único ~/.local/share/Steam/userdata/*/config/shortcuts.vdf")
    ap.add_argument("--buscar", action="append", default=None, help="texto en AppName o Exe (sin mayúsculas); por defecto scon4 y rko")
    ap.add_argument("--aplicar", action="store_true")
    ap.add_argument("--nombre")
    ap.add_argument("--exe")
    ap.add_argument("--inicio")
    ap.add_argument("--icono")
    a = ap.parse_args()
    vdf = a.vdf
    if not vdf:
        c = glob.glob(os.path.expanduser("~/.local/share/Steam/userdata/*/config/shortcuts.vdf"))
        if len(c) != 1:
            sys.exit(f"acceso_steam.py: {len(c)} shortcuts.vdf; di cuál con --vdf: {c}")
        vdf = c[0]
    b = open(vdf, "rb").read()
    if b[0] != 0x00:
        sys.exit("acceso_steam.py: no empieza por un mapa")
    f = b.index(0, 1)
    raiz_nombre = b[1:f].decode()
    raiz, fin = leer(b, f + 1)
    if fin != len(b) - 1 or b[-1] != 0x08 or escribir({raiz_nombre: raiz}) != b:
        sys.exit("acceso_steam.py: el fichero no se relee igual; no lo toco")
    buscar = [t.lower() for t in (a.buscar or ["scon4", "rko"])]
    hits = []
    for n, s in raiz.items():
        txt = (s.get("AppName", s.get("appname", "")) + " " + s.get("Exe", s.get("exe", ""))).lower()
        if any(t in txt for t in buscar):
            hits.append(n)
        print(f"[{n}] {s.get('AppName', s.get('appname'))!r}  exe={s.get('Exe', s.get('exe'))!r}  inicio={s.get('StartDir')!r}  "
              f"icono={s.get('icon')!r}  opciones={s.get('LaunchOptions')!r}  appid={s.get('appid')}{'  ← ' if n in hits else ''}")
    if not a.aplicar:
        return
    if len(hits) != 1:
        sys.exit(f"acceso_steam.py: {len(hits)} accesos coinciden con {buscar}; afina con --buscar")
    if os.system("pgrep -x steam > /dev/null 2>&1") == 0:
        sys.exit("acceso_steam.py: Steam está abierto; ciérralo antes (si no, reescribe el fichero al salir)")
    s = raiz[hits[0]]
    clave = {k.lower(): k for k in s}
    for campo, v in (("appname", a.nombre), ("exe", a.exe and f'"{a.exe}"'), ("startdir", a.inicio and f'"{a.inicio}"'), ("icon", a.icono)):
        if v is not None:
            s[clave.get(campo, {"appname": "AppName", "exe": "Exe", "startdir": "StartDir", "icon": "icon"}[campo])] = v
    copia = f"{vdf}.antes-ronin-{time.strftime('%Y%m%d-%H%M%S')}"
    shutil.copy2(vdf, copia)
    tmp = vdf + ".tmp"
    with open(tmp, "wb") as fh:
        fh.write(escribir({raiz_nombre: raiz}))  # con el 0x08 final del fichero (el del mapa raíz y el del documento)
    nb = open(tmp, "rb").read()
    r, f2 = leer(nb, nb.index(0, 1) + 1)
    if f2 != len(nb) - 1 or escribir({raiz_nombre: r}) != nb:
        sys.exit(f"acceso_steam.py: lo escrito no se relee igual; el original sigue intacto ({tmp} para mirarlo)")
    os.replace(tmp, vdf)
    print(f"acceso_steam.py: [{hits[0]}] cambiado; copia en {copia}")


if __name__ == "__main__":
    main()
