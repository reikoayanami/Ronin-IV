#!/usr/bin/env python3
# RKO (24/11/26 19:28) — T8.27 (C): el icono del lanzador de la Deck (Steam y el menú del modo Escritorio), código propio y sin arte de nadie: el
# patrón seigaiha del marco de serie (port/src/gfx/marcos.cpp: filas de círculos con anillos, índigo casi negro) en un cuadrado de
# 256×256 con esquinas redondeadas y, encima, un «4» geométrico en oro apagado (el filo del marco). PNG escrito a mano (zlib), sin PIL.
# Uso: icono.py SALIDA.png [LADO]
import math
import struct
import sys
import zlib

FONDO = (15, 18, 26)
ALTERNO = (18, 21, 30)
LINEA = (44, 50, 66)
ORO = (150, 124, 78)


def seigaiha(x, y, r):
    """color del patrón en (x, y): filas separadas r/2, impares desplazadas r; cada círculo tapa la mitad de abajo del anterior"""
    fila = math.floor(y / (r / 2))
    for f in (fila + 2, fila + 1, fila):  # la fila de más abajo manda (va encima)
        cy = f * r / 2
        dx = r if f % 2 else 0
        cx = round((x - dx) / (2 * r)) * 2 * r + dx
        d = math.hypot(x - cx, y - cy)
        if d < r and y <= cy + 1e-9:
            anillo = d / r * 5
            k = int(anillo)
            borde = min(anillo - k, k + 1 - anillo) * r / 5
            if borde < 0.9:
                return LINEA
            return ALTERNO if k % 2 else FONDO
    return FONDO


def dentro_cuatro(x, y, n):
    """un «4» de trazos rectos: la diagonal, el palo vertical y la barra"""
    s = n / 256
    gr = 22 * s
    ax, ay, bx, by = 70 * s, 150 * s, 150 * s, 50 * s  # diagonal

    def seg(px, py, x0, y0, x1, y1):
        vx, vy = x1 - x0, y1 - y0
        t = max(0.0, min(1.0, ((px - x0) * vx + (py - y0) * vy) / (vx * vx + vy * vy)))
        return math.hypot(px - (x0 + t * vx), py - (y0 + t * vy))

    d = min(seg(x, y, ax, ay, bx, by), seg(x, y, 150 * s, 50 * s, 150 * s, 210 * s), seg(x, y, 70 * s, 150 * s, 190 * s, 150 * s))
    return d - gr / 2


def main():
    sal = sys.argv[1]
    n = int(sys.argv[2]) if len(sys.argv) > 2 else 256
    r = n / 5.5
    rad = n * 0.16
    filas = []
    for y in range(n):
        f = bytearray([0])
        for x in range(n):
            px, py = x + 0.5, y + 0.5
            c = seigaiha(px, py, r)
            # viñeta suave
            v = 1.0 - 0.35 * (math.hypot(px - n / 2, py - n / 2) / (n * 0.71)) ** 2
            c = tuple(int(max(0, min(255, ch * v))) for ch in c)
            d4 = dentro_cuatro(px, py, n)
            if d4 < 0.5:
                a = max(0.0, min(1.0, 0.5 - d4))
                c = tuple(int(c[i] * (1 - a) + ORO[i] * a) for i in range(3))
            # esquinas redondeadas (alfa)
            qx, qy = max(rad - px, 0, px - (n - rad)), max(rad - py, 0, py - (n - rad))
            al = max(0.0, min(1.0, rad - math.hypot(qx, qy) + 0.5)) if qx or qy else 1.0
            f += bytes((*c, int(255 * al)))
        filas.append(bytes(f))
    raw = zlib.compress(b''.join(filas), 9)

    def trozo(t, d):
        return struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d) & 0xFFFFFFFF)

    png = b'\x89PNG\r\n\x1a\n' + trozo(b'IHDR', struct.pack('>IIBBBBB', n, n, 8, 6, 0, 0, 0)) + trozo(b'IDAT', raw) + trozo(b'IEND', b'')
    with open(sal, 'wb') as fh:
        fh.write(png)


if __name__ == '__main__':
    main()
