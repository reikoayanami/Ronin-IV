#!/usr/bin/env python3
# RKO (10/12/26 13:53) — T9.17 (B): la LiveArea y el icono de la app SCON40000 de la Vita (diseño propio, sin fuentes ni arte de nadie).
#
# QUÉ HACE: escribe los cuatro PNG que pide la Vita y la plantilla de la LiveArea, en la estructura de sce_sys/ del .vpk:
#     <salida>/icon0.png                       128×128  el icono de la burbuja (la Vita lo recorta en círculo: lo importante, dentro)
#     <salida>/pic0.png                        960×544  la imagen grande del fondo al elegir la burbuja
#     <salida>/livearea/contents/bg.png        840×500  el fondo de la LiveArea
#     <salida>/livearea/contents/startup.png   280×158  el botón «empezar» de la puerta de la LiveArea
#     <salida>/livearea/contents/template.xml           la plantilla (estilo psmobile, el de la muestra pretty_livearea de VitaSDK)
#   Todos en PNG de 8 bits INDEXADOS (tipo de color 3, paleta de ≤ 256, sin entrelazar, solo IHDR/PLTE/IDAT/IEND): la Vita no enseña
#   (o no instala) los de 24/32 bits. El PNG se escribe a mano (zlib), como tools/deck/icono.py.
#
# EL DISEÑO PROPIO (por defecto): el seigaiha del marco de serie (port/src/gfx/marcos.cpp, el mismo cálculo: filas de círculos de radio R
#   separadas R/2, MC_ANILLOS anillos, índigo casi negro, viñeta y tramado de Bayer 4×4) con un filo de oro apagado y «SCON4» en oro. Las
#   letras NO son de ninguna fuente: son trazos (segmentos y arcos) dibujados aquí como campos de distancia (GLIFOS, más abajo), con el
#   borde suavizado a un píxel y una sombra oscura debajo para que se lean sobre el dibujo. Se reparte sin problemas de copyright.
#
# IMÁGENES PROPIAS DEL USUARIO (cuando quieras cambiar alguna): un PNG o JPG cualquiera (24/32 bits, con o sin alfa, del tamaño que sea)
#   se convierte al tamaño justo y a 8 bits indexados (256 colores con tramado de Floyd-Steinberg; la transparencia se aplana sobre el
#   fondo índigo). Lo que no des sale del diseño propio. Ejemplos:
#     python3 -I tools/vita/livearea.py                                    # el diseño propio en port/src/vita/sce_sys/
#     python3 -I tools/vita/livearea.py --imagen icon0=mi_icono.png --imagen pic0=mi_fondo.jpg
#     python3 -I tools/vita/livearea.py --imagen bg=foto.png --ajuste encajar   # encajar = entera con bandas; cubrir (defecto) = recorta
#   Para hacer las tuyas, parte de los PNG de port/src/vita/sce_sys/ (tienen ya el tamaño justo). Después, recompila el .vpk
#   (build/…/construir.sh vita --target scon4.vpk-vpk) y comprueba con tools/vita/livearea_chk.py. La conversión usa Pillow (PIL); el
#   diseño propio solo numpy.
#
# Uso: livearea.py [--salida DIR] [--imagen NOMBRE=RUTA]… [--ajuste cubrir|encajar] [--plantilla texto|minima] [--solo NOMBRE]…
#   --plantilla minima = template.xml solo con el fondo y la puerta (por si la del texto da guerra en algún firmware).
import argparse
import math
import os
import struct
import sys
import zlib

import numpy as np

RAIZ = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SALIDA = os.path.join(RAIZ, 'port', 'src', 'vita', 'sce_sys')

# nombre → (ancho, alto, ruta dentro de sce_sys)
IMAGENES = {
    'icon0': (128, 128, 'icon0.png'),
    'pic0': (960, 544, 'pic0.png'),
    'bg': (840, 500, 'livearea/contents/bg.png'),
    'startup': (280, 158, 'livearea/contents/startup.png'),
}

# los colores del marco de serie (marcos.cpp) y el oro de su filo
SG_FONDO = np.array([15., 18., 26.])
SG_ALTERNO = np.array([18., 21., 30.])
SG_LINEA = np.array([44., 50., 66.])
ORO = np.array([150., 124., 78.])
ORO_CLARO = np.array([214., 182., 116.])
SOMBRA = np.array([4., 5., 8.])
MC_ANILLOS = 5
BAYER4 = np.array([0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5], dtype=np.float64).reshape(4, 4)


def rejilla(w, h):
    y, x = np.mgrid[0:h, 0:w].astype(np.float64)
    return x + 0.5, y + 0.5


def cobertura(d, mg):
    """cobertura de una línea de medio grosor mg para un píxel cuyo centro está a d de su eje (filtro de caja de 1 px)"""
    return np.clip(mg + 0.5 - d, 0.0, 1.0)


def seigaiha(w, h, filas, mg=0.6):
    """el seigaiha de marcos.cpp (R = alto/filas) en RGB float, sin viñeta ni tramado"""
    px, py = rejilla(w, h)
    R = h / filas
    hr = R / 2
    paso = R / MC_ANILLOS
    jmax = np.floor((py + R) / hr)
    d = np.full(px.shape, -1.0)
    delante = np.full(px.shape, 1e9)
    for k in range(0, 6):  # de la fila de más abajo (va delante) hacia arriba: con R/2 de separación bastan 5
        j = jmax - k
        off = np.where(j % 2 == 1, R, 0.0)
        i = np.round((px - off) / (2 * R))
        cx = i * 2 * R + off
        cy = j * hr
        dd = np.hypot(px - cx, py - cy)
        nuevo = (d < 0) & (dd < R)
        sigue = (d < 0) & ~nuevo
        d = np.where(nuevo, dd, d)
        delante = np.where(sigue, np.minimum(delante, dd - R), delante)
    d = np.where(d < 0, 0.0, d)
    t = d / paso
    banda = np.minimum(MC_ANILLOS - 1, t.astype(int))
    k = np.maximum(1, np.round(t))
    dist = np.abs(d - k * paso)
    a = np.maximum(cobertura(dist, mg), cobertura(delante, mg))[..., None]
    base = np.where((banda % 2 == 1)[..., None], SG_ALTERNO, SG_FONDO)
    return base + (SG_LINEA - base) * a


def vineta(w, h, fuerza=0.30):
    px, py = rejilla(w, h)
    nx = (px - 0.5 * w) / (0.5 * w)
    ny = (py - 0.5 * h) / (0.5 * h)
    return (1.0 - fuerza * np.clip(0.55 * nx * nx + 0.45 * ny * ny, 0, 1))[..., None]


def mezclar(img, color, a):
    """pinta color con alfa a (h×w) sobre img"""
    a = a[..., None]
    return img * (1 - a) + np.asarray(color, dtype=np.float64) * a


# ------------------------------------------------------------------------------------------- las letras (trazos propios) ----
# Cada glifo en una caja de alto 1 (y hacia abajo), su eje de trazo entre YT y YB; trazos = segmentos ('s', x0, y0, x1, y1) y arcos
# ('a', cx, cy, r, desde, hasta) con los ángulos en grados con y hacia abajo (0 = derecha, 90 = abajo, 180 = izquierda, 270 = arriba),
# recorridos en sentido creciente. GROSOR = el del trazo en unidades del alto. Estilo geométrico: el «4» es el del icono de la Deck.
GROSOR = 0.17
YT, YB = GROSOR / 2, 1 - GROSOR / 2
_H = YB - YT
_RS = _H / 4                     # los dos círculos de la S
_RO = 0.24                       # las medias lunas de la O y la C (ancho 0,48 de eje)
_X0, _X1 = GROSOR / 2, GROSOR / 2 + 2 * _RO
_XC = (_X0 + _X1) / 2
GLIFOS = {
    'S': (0.60, [('a', _XC, YT + _RS, _RS, 90, 335), ('a', _XC, YB - _RS, _RS, 270, 515)]),
    'C': (0.62, [('a', _XC, YT + _RO, _RO, 180, 335), ('s', _X0, YT + _RO, _X0, YB - _RO), ('a', _XC, YB - _RO, _RO, 25, 180)]),
    'O': (0.66, [('a', _XC, YT + _RO, _RO, 180, 360), ('a', _XC, YB - _RO, _RO, 0, 180),
                 ('s', _X0, YT + _RO, _X0, YB - _RO), ('s', _X1, YT + _RO, _X1, YB - _RO)]),
    'N': (0.66, [('s', _X0, YB, _X0, YT), ('s', _X0, YT, _X1, YB), ('s', _X1, YB, _X1, YT)]),
    '4': (0.70, [('s', 0.43, YT, _X0, 0.66), ('s', _X0, 0.66, 0.62, 0.66), ('s', 0.43, YT, 0.43, YB)]),
}
ESPACIO = 0.13


def _dist_seg(px, py, x0, y0, x1, y1):
    vx, vy = x1 - x0, y1 - y0
    l2 = vx * vx + vy * vy
    t = np.clip(((px - x0) * vx + (py - y0) * vy) / l2, 0, 1) if l2 > 0 else 0.0
    return np.hypot(px - (x0 + t * vx), py - (y0 + t * vy))


def _dist_arco(px, py, cx, cy, r, a0, a1):
    ang = np.degrees(np.arctan2(py - cy, px - cx)) % 360
    dentro = ((ang - a0) % 360) <= (a1 - a0)
    d_arco = np.abs(np.hypot(px - cx, py - cy) - r)
    e0 = (cx + r * math.cos(math.radians(a0)), cy + r * math.sin(math.radians(a0)))
    e1 = (cx + r * math.cos(math.radians(a1)), cy + r * math.sin(math.radians(a1)))
    d_fin = np.minimum(np.hypot(px - e0[0], py - e0[1]), np.hypot(px - e1[0], py - e1[1]))
    return np.where(dentro, d_arco, d_fin)


def ancho_texto(texto):
    return sum(GLIFOS[c][0] for c in texto) + ESPACIO * (len(texto) - 1)


def dist_texto(px, py, texto, x0, y0, alto):
    """distancia (en píxeles) de cada píxel al eje de trazo más cercano del texto, con la esquina de arriba a la izquierda en (x0, y0)"""
    d = np.full(px.shape, 1e9)
    x = 0.0
    for c in texto:
        av, trazos = GLIFOS[c]
        u = (px - x0) / alto - x
        v = (py - y0) / alto
        # solo la caja del glifo (más un margen) para no calcular de más
        for t in trazos:
            dd = _dist_seg(u, v, *t[1:]) if t[0] == 's' else _dist_arco(u, v, *t[1:])
            d = np.minimum(d, dd * alto)
        x += av + ESPACIO
    return d


def pintar_texto(img, texto, cx, cy, alto, color=None, sombra=True, alfa=1.0):
    """«texto» centrado en (cx, cy), de alto `alto` px, en oro con un degradado vertical suave y una sombra oscura debajo"""
    h, w = img.shape[:2]
    px, py = rejilla(w, h)
    x0 = cx - ancho_texto(texto) * alto / 2
    y0 = cy - alto / 2
    mg = GROSOR * alto / 2
    if sombra:
        ds = dist_texto(px, py, texto, x0 + alto * 0.035, y0 + alto * 0.05, alto)
        img = mezclar(img, SOMBRA, cobertura(ds, mg + max(1.0, alto * 0.03)) * 0.85 * alfa)
    d = dist_texto(px, py, texto, x0, y0, alto)
    a = cobertura(d, mg) * alfa
    if color is None:
        t = np.clip((py - y0) / alto, 0, 1)[..., None]
        color = ORO_CLARO * (1 - t) + ORO * t
    return mezclar(img, color, a) if np.ndim(color) == 1 else img * (1 - a[..., None]) + color * a[..., None]


def filo(img, margen, grosor=1.0, color=ORO, alfa=0.75):
    """un rectángulo de oro apagado a `margen` px del borde (el filo del marco de serie), con una línea oscura por dentro"""
    h, w = img.shape[:2]
    px, py = rejilla(w, h)
    def caja(m):
        qx = np.abs(px - w / 2) - (w / 2 - m)
        qy = np.abs(py - h / 2) - (h / 2 - m)
        return np.abs(np.hypot(np.maximum(qx, 0), np.maximum(qy, 0)) + np.minimum(np.maximum(qx, qy), 0))
    img = mezclar(img, SOMBRA, cobertura(caja(margen + grosor + 0.5), grosor / 2) * 0.8)
    return mezclar(img, color, cobertura(caja(margen), grosor / 2) * alfa)


def tramar(img):
    """el tramado ordenado de 4×4 de marcos.cpp (que los degradados oscuros no hagan escalones) y a 0-255"""
    h, w = img.shape[:2]
    dz = (np.tile(BAYER4, (h // 4 + 1, w // 4 + 1))[:h, :w] + 0.5) / 16 - 0.5
    return np.clip(np.round(img + dz[..., None]), 0, 255).astype(np.uint8)


# ------------------------------------------------------------------------------------------------------- los diseños ----
def disenyo(nombre):
    w, h, _ = IMAGENES[nombre]
    if nombre == 'pic0':  # la grande: seigaiha a la escala del marco (alto/13,5), filo doble y «SCON4» en grande
        img = seigaiha(w, h, 9.0, 0.7) * vineta(w, h, 0.38)
        img = filo(img, 18, 1.6)
        img = filo(img, 24, 1.0, alfa=0.45)
        img = pintar_texto(img, 'SCON4', w / 2, h / 2 - 6, 150)
        px, py = rejilla(w, h)
        raya = cobertura(_dist_seg(px, py, w / 2 - 230, h / 2 + 108, w / 2 + 230, h / 2 + 108), 1.0)
        img = mezclar(img, ORO, raya * 0.7)
    elif nombre == 'bg':  # el fondo de la LiveArea: solo el dibujo, más oscuro (encima van los textos de la plantilla). SIN «SCON4»: en la PSTV
        # (T9.17 e2) los 3 botones del sistema tapan la franja de arriba (hasta y≈110) y abajo van los textos; el nombre ya está en startup.png
        img = seigaiha(w, h, 8.0, 0.7) * vineta(w, h, 0.45) * 0.85
    elif nombre == 'startup':  # el botón de la puerta: «SCON4» centrado y un filo
        img = seigaiha(w, h, 4.5, 0.6) * vineta(w, h, 0.35)
        img = filo(img, 6, 1.2)
        img = pintar_texto(img, 'SCON4', w / 2, 62, 54)  # subido: el sistema pone «Iniciar» encima de la parte de abajo (PSTV, T9.17 e2)
    elif nombre == 'icon0':  # la burbuja: «SCON» pequeño arriba y el «4» grande de la Deck; un aro de oro dentro del círculo
        img = seigaiha(w, h, 3.6, 0.6) * vineta(w, h, 0.25)
        px, py = rejilla(w, h)
        aro = np.abs(np.hypot(px - w / 2, py - h / 2) - 58.5)
        img = mezclar(img, ORO, cobertura(aro, 0.8) * 0.7)
        img = pintar_texto(img, 'SCON', w / 2, 38, 19)
        img = pintar_texto(img, '4', w / 2 + 2, 76, 56)
    else:
        raise ValueError(nombre)
    return tramar(img)


# ------------------------------------------------------------------------------------ paleta (corte por la mediana) ----
def cuantizar(rgb, n=256):
    """rgb (h×w×3 uint8) → (paleta k×3 uint8, índices h×w uint8). Exacto si hay ≤ n colores; si no, corte por la mediana con pesos"""
    h, w = rgb.shape[:2]
    planos = rgb.reshape(-1, 3)
    unicos, inv, cuenta = np.unique(planos, axis=0, return_inverse=True, return_counts=True)
    inv = inv.reshape(-1)
    if len(unicos) <= n:
        return unicos.astype(np.uint8), inv.reshape(h, w).astype(np.uint8)
    cajas = [np.arange(len(unicos))]
    while len(cajas) < n:
        mejor, mejor_v = -1, 0.0
        for i, c in enumerate(cajas):
            if len(c) < 2:
                continue
            rango = unicos[c].max(axis=0).astype(np.int64) - unicos[c].min(axis=0)
            v = float(rango.max()) * math.sqrt(float(cuenta[c].sum()))
            if v > mejor_v:
                mejor, mejor_v = i, v
        if mejor < 0:
            break
        c = cajas.pop(mejor)
        col = unicos[c]
        canal = int(np.argmax(col.max(axis=0).astype(np.int64) - col.min(axis=0)))
        orden = c[np.argsort(col[:, canal], kind='stable')]
        acum = np.cumsum(cuenta[orden])
        corte = int(np.searchsorted(acum, acum[-1] / 2))
        corte = min(max(corte, 1), len(orden) - 1)
        cajas += [orden[:corte], orden[corte:]]
    paleta = np.array([np.round((unicos[c] * cuenta[c][:, None]).sum(axis=0) / cuenta[c].sum()) for c in cajas])
    # cada color único al de la paleta más cercano (no solo al de su caja)
    cerca = np.empty(len(unicos), dtype=np.int64)
    pal = paleta.astype(np.float64)
    for i in range(0, len(unicos), 4096):
        u = unicos[i:i + 4096].astype(np.float64)
        cerca[i:i + 4096] = np.argmin(((u[:, None, :] - pal[None, :, :]) ** 2).sum(axis=2), axis=1)
    return paleta.astype(np.uint8), cerca[inv].reshape(h, w).astype(np.uint8)


# -------------------------------------------------------------------------------------------- el PNG indexado a mano ----
def png_indexado(paleta, indices):
    h, w = indices.shape
    if len(paleta) > 256 or indices.max() >= len(paleta):
        raise ValueError('paleta')
    filas = np.zeros((h, w + 1), dtype=np.uint8)  # filtro 0 (ninguno) en cada fila: con índices es lo que mejor comprime
    filas[:, 1:] = indices
    raw = zlib.compress(filas.tobytes(), 9)

    def trozo(t, d):
        return struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d) & 0xFFFFFFFF)

    return (b'\x89PNG\r\n\x1a\n' + trozo(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 3, 0, 0, 0))
            + trozo(b'PLTE', paleta.astype(np.uint8).tobytes()) + trozo(b'IDAT', raw) + trozo(b'IEND', b''))


# ---------------------------------------------------------------------------------- un PNG/JPG del usuario → indexado ----
def desde_imagen(ruta, w, h, ajuste):
    try:
        from PIL import Image
    except ImportError:
        sys.exit('livearea: para convertir una imagen propia hace falta Pillow (python-pillow)')
    im = Image.open(ruta)
    im.load()
    im = im.convert('RGBA')
    fondo = Image.new('RGBA', im.size, tuple(int(c) for c in SG_FONDO) + (255,))
    im = Image.alpha_composite(fondo, im).convert('RGB')  # la transparencia, aplanada sobre el índigo
    sw, sh = im.size
    if ajuste == 'cubrir':  # llena el cuadro y recorta lo que sobra (centrado)
        k = max(w / sw, h / sh)
        nw, nh = max(w, round(sw * k)), max(h, round(sh * k))
        im = im.resize((nw, nh), Image.LANCZOS)
        x, y = (nw - w) // 2, (nh - h) // 2
        im = im.crop((x, y, x + w, y + h))
    else:  # encajar: entera, con bandas índigo
        k = min(w / sw, h / sh)
        nw, nh = max(1, round(sw * k)), max(1, round(sh * k))
        lienzo = Image.new('RGB', (w, h), tuple(int(c) for c in SG_FONDO))
        lienzo.paste(im.resize((nw, nh), Image.LANCZOS), ((w - nw) // 2, (h - nh) // 2))
        im = lienzo
    # la paleta por corte de la mediana y, con ella, el tramado de Floyd-Steinberg (Pillow solo trama cuando se le da la paleta)
    paleta = im.quantize(colors=256, method=Image.Quantize.MEDIANCUT)
    q = im.quantize(palette=paleta, dither=Image.Dither.FLOYDSTEINBERG)
    pal = np.array(q.getpalette()[:3 * 256], dtype=np.uint8).reshape(-1, 3)
    idx = np.array(q, dtype=np.uint8)
    pal = pal[:int(idx.max()) + 1]
    return pal, idx


# --------------------------------------------------------------------------------------------------- la plantilla ----
# El esquema es el de la muestra pretty_livearea de VitaSDK (estilo psmobile, format-ver 01.00): el fondo, la puerta y, en frame2, el
# texto de qué necesita la app, en español para «es» y en inglés para el resto de idiomas de la Vita (un liveitem por idioma, como la
# muestra; sin <lang> no está claro qué hace el sistema).
IDIOMAS_VITA = ['ja', 'en', 'fr', 'es', 'de', 'it', 'nl', 'pt', 'ru', 'ko', 'zh-t', 'zh-s', 'fi', 'sv', 'da', 'no', 'pl', 'pt-br', 'en-gb', 'tr']
TEXTO = {
    'es': ('SCON4 2.1.0, port nativo.', 'Pon tu ISO (SG4JDA) en ux0:data/scon4/iso/'),
    'en': ('SCON4 2.1.0, native port.', 'Put your ISO (SG4JDA) in ux0:data/scon4/iso/'),
}


def _xml(s):
    return s.replace('&', '&amp;').replace('<', '&lt;').replace('>', '&gt;')


def plantilla(tipo):
    r = ['<?xml version="1.0" encoding="utf-8"?>', '',
         '<livearea style="psmobile" format-ver="01.00" content-rev="1">', '',
         '\t<livearea-background>', '\t\t<image>bg.png</image>', '\t</livearea-background>', '',
         '\t<gate>', '\t\t<startup-image>startup.png</startup-image>', '\t</gate>']
    if tipo == 'texto':
        for marco, cual, tam in (('frame2', 0, 24), ('frame4', 1, 18)):
            r += ['', f'\t<frame id="{marco}">']
            for lang in IDIOMAS_VITA:
                t = TEXTO['es' if lang == 'es' else 'en'][cual]
                if cual == 0:
                    caja = '<text valign="top" align="left" text-align="left" text-valign="top" line-space="1" ellipsis="on">'
                    s = f'<str size="{tam}" bold="on" shadow="on">{_xml(t)}</str>'
                else:
                    caja = '<text align="right" text-align="right" word-wrap="off" ellipsis="on">'
                    s = f'<str size="{tam}" color="#d6b674" bold="on" shadow="on">{_xml(t)}</str>'
                r += [f'\t\t<liveitem> <lang>{lang}</lang>', f'\t\t\t{caja}', f'\t\t\t\t{s}', '\t\t\t</text>', '\t\t</liveitem>']
            r += ['\t</frame>']
    r += ['', '</livearea>', '']
    return '\n'.join(r)


def main():
    ap = argparse.ArgumentParser(description='LiveArea e icono de la app SCON40000 (PNG de 8 bits indexados + template.xml)')
    ap.add_argument('--salida', default=SALIDA, help='la carpeta sce_sys de salida (defecto: port/src/vita/sce_sys)')
    ap.add_argument('--imagen', action='append', default=[], metavar='NOMBRE=RUTA',
                    help='una imagen propia (PNG/JPG cualquiera) para icon0, pic0, bg o startup; se convierte')
    ap.add_argument('--ajuste', choices=('cubrir', 'encajar'), default='cubrir')
    ap.add_argument('--plantilla', choices=('texto', 'minima'), default='texto')
    ap.add_argument('--solo', action='append', choices=sorted(IMAGENES), help='solo estas imágenes (y no la plantilla)')
    a = ap.parse_args()
    propias = {}
    for e in a.imagen:
        n, _, ruta = e.partition('=')
        if n not in IMAGENES or not ruta:
            sys.exit(f'livearea: --imagen {e}: NOMBRE tiene que ser uno de {", ".join(IMAGENES)} y llevar =RUTA')
        propias[n] = ruta
    for n in (a.solo or IMAGENES):
        w, h, rel = IMAGENES[n]
        if n in propias:
            pal, idx = desde_imagen(propias[n], w, h, a.ajuste)
            de = propias[n]
        else:
            pal, idx = cuantizar(disenyo(n))
            de = 'diseño propio'
        sal = os.path.join(a.salida, rel)
        os.makedirs(os.path.dirname(sal), exist_ok=True)
        datos = png_indexado(pal, idx)
        with open(sal, 'wb') as fh:
            fh.write(datos)
        print(f'{rel}: {w}×{h}, {len(pal)} colores, {len(datos)} B ({de})')
    if not a.solo:
        sal = os.path.join(a.salida, 'livearea', 'contents', 'template.xml')
        with open(sal, 'w', encoding='utf-8') as fh:
            fh.write(plantilla(a.plantilla))
        print(f'livearea/contents/template.xml ({a.plantilla})')


if __name__ == '__main__':
    main()
