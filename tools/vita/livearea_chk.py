#!/usr/bin/env python3
# RKO (10/12/26 13:55) — T9.17 (B): comprueba la LiveArea y el paquete de la app SCON40000 (solo lee; sin Pillow).
#
# - Los PNG de sce_sys/ (o los de dentro del .vpk): firma, CRC de cada trozo, IHDR con el tamaño JUSTO (icon0 128×128, pic0 960×544, bg 840×500,
#   startup 280×158), 8 bits, tipo de color 3 (indexado), sin entrelazar, PLTE antes de IDAT con ≤ 256 colores, tRNS no más largo que la paleta,
#   solo trozos conocidos, el IDAT descomprimido del tamaño exacto, filtros 0-4, todos los índices dentro de la paleta e IEND al final. Es lo que
#   tiene la muestra pretty_livearea de VitaSDK (todos sus PNG son de 8 bits indexados): la Vita no enseña los de 24/32 bits.
# - template.xml: XML bien formado, raíz <livearea>, y cada imagen que nombra existe en livearea/contents/ y es un PNG indexado válido.
# - El .vpk (un zip): eboot.bin, sce_sys/param.sfo y los 5 ficheros de la LiveArea; el param.sfo leído campo a campo: TITLE_ID (defecto
#   SCON40000), ATTRIBUTE2 = 12 (entero; la memoria ampliada, +109 MiB), y lo demás que haya (TITLE, APP_VER…) se enseña. Con --sce-sys y --vpk
#   juntos, además, que los ficheros del .vpk sean idénticos byte a byte a los de sce_sys/.
# - --autoprueba: fabrica mutantes (PNG de 24 bits, de otro tamaño, entrelazado, CRC roto, índice fuera de la paleta, 16 bits, IDAT corto, trozo
#   desconocido; param.sfo sin ATTRIBUTE2, con ATTRIBUTE2=0, con otro TITLE_ID; .vpk sin eboot.bin) en DIR y comprueba que cada uno FALLA y que los
#   buenos pasan. El param.sfo bueno lo hace vita-mksfoex de VitaSDK si está (si no, uno escrito aquí).
# Uso: livearea_chk.py [--sce-sys DIR] [--vpk FICHERO.vpk] [--titleid SCON40000] [--attribute2 12] | --autoprueba DIR
# Sale con 0 si todo está bien y 1 si algo falla (cada fallo en una línea «MAL …»).
import argparse
import os
import shutil
import struct
import subprocess
import sys
import xml.etree.ElementTree as ET
import zipfile
import zlib

RAIZ = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SCE_SYS = os.path.join(RAIZ, 'port', 'src', 'vita', 'sce_sys')
TAMANYOS = {  # ruta dentro de sce_sys → (ancho, alto)
    'icon0.png': (128, 128),
    'pic0.png': (960, 544),
    'livearea/contents/bg.png': (840, 500),
    'livearea/contents/startup.png': (280, 158),
}
PLANTILLA = 'livearea/contents/template.xml'
CONOCIDOS = {b'IHDR', b'PLTE', b'tRNS', b'IDAT', b'IEND', b'tEXt', b'iTXt', b'zTXt', b'gAMA', b'cHRM', b'sRGB', b'pHYs', b'tIME'}
GRANDE = 1 << 20  # aviso (no fallo) por encima de 1 MiB: no conozco el límite de la Vita; los de la muestra van de 3 a 83 KB


def png_errores(datos, tam=None):
    """lista de errores de un PNG (vacía = bueno) y su descripción corta"""
    e = []
    if datos[:8] != b'\x89PNG\r\n\x1a\n':
        return ['no es un PNG (firma)'], ''
    p, trozos, ihdr, pal, trns, idat = 8, [], None, None, None, b''
    while p < len(datos):
        if p + 12 > len(datos):
            e.append('trozo cortado al final')
            break
        n, = struct.unpack('>I', datos[p:p + 4])
        t = datos[p + 4:p + 8]
        d = datos[p + 8:p + 8 + n]
        if len(d) != n or p + 12 + n > len(datos):
            e.append(f'trozo {t!r} cortado')
            break
        crc, = struct.unpack('>I', datos[p + 8 + n:p + 12 + n])
        if zlib.crc32(t + d) & 0xFFFFFFFF != crc:
            e.append(f'CRC mal en {t.decode("latin1")}')
        if t not in CONOCIDOS:
            e.append(f'trozo desconocido {t.decode("latin1")}')
        trozos.append(t)
        if t == b'IHDR':
            ihdr = struct.unpack('>IIBBBBB', d) if n == 13 else None
        elif t == b'PLTE':
            pal = d
            if b'IDAT' in trozos:
                e.append('PLTE después de IDAT')
        elif t == b'tRNS':
            trns = d
        elif t == b'IDAT':
            idat += d
        p += 12 + n
        if t == b'IEND':
            if p != len(datos):
                e.append(f'{len(datos) - p} B detrás de IEND')
            break
    if not trozos or trozos[0] != b'IHDR' or ihdr is None:
        return e + ['sin IHDR válido al principio'], ''
    if trozos[-1] != b'IEND':
        e.append('sin IEND al final')
    w, h, prof, tipo, comp, filt, entre = ihdr
    desc = f'{w}×{h} prof {prof} tipo {tipo}'
    if tam and (w, h) != tam:
        e.append(f'tamaño {w}×{h} (tiene que ser {tam[0]}×{tam[1]})')
    if prof != 8 or tipo != 3:
        e.append(f'no es de 8 bits indexado (profundidad {prof}, tipo de color {tipo}; tiene que ser 8 y 3)')
    if comp != 0 or filt != 0:
        e.append('compresión/filtro de IHDR no estándar')
    if entre != 0:
        e.append('entrelazado (Adam7)')
    if pal is None:
        e.append('sin PLTE')
        return e, desc
    if len(pal) % 3 or not 1 <= len(pal) // 3 <= 256:
        e.append(f'PLTE de {len(pal)} B')
        return e, desc
    ncol = len(pal) // 3
    desc += f', {ncol} colores' + (f', tRNS {len(trns)}' if trns is not None else '') + f', {len(datos)} B'
    if trns is not None and len(trns) > ncol:
        e.append('tRNS más largo que la paleta')
    if e or prof != 8 or tipo != 3:
        return e, desc
    try:
        raw = zlib.decompress(idat)
    except zlib.error as x:
        return e + [f'IDAT no se descomprime ({x})'], desc
    if len(raw) != h * (w + 1):
        return e + [f'IDAT de {len(raw)} B (tiene que ser {h * (w + 1)})'], desc
    previa = bytearray(w)
    maxidx = 0
    for y in range(h):
        f = raw[y * (w + 1)]
        fila = bytearray(raw[y * (w + 1) + 1:(y + 1) * (w + 1)])
        if f > 4:
            return e + [f'filtro {f} en la fila {y}'], desc
        for x in range(w):  # deshacer el filtro (1 byte por píxel)
            a = fila[x - 1] if x else 0
            b = previa[x]
            c = previa[x - 1] if x else 0
            if f == 1:
                fila[x] = (fila[x] + a) & 255
            elif f == 2:
                fila[x] = (fila[x] + b) & 255
            elif f == 3:
                fila[x] = (fila[x] + (a + b) // 2) & 255
            elif f == 4:
                pa, pb, pc = abs(b - c), abs(a - c), abs(a + b - 2 * c)
                fila[x] = (fila[x] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255
        if fila:
            maxidx = max(maxidx, max(fila))
        previa = fila
    if maxidx >= ncol:
        e.append(f'índice {maxidx} fuera de la paleta de {ncol}')
    return e, desc


def plantilla_errores(xml_bytes, buscar):
    """errores de template.xml; buscar(nombre) devuelve los bytes de livearea/contents/<nombre> o None"""
    try:
        raiz = ET.fromstring(xml_bytes)
    except ET.ParseError as x:
        return [f'template.xml mal formado: {x}'], []
    e = []
    if raiz.tag != 'livearea':
        e.append(f'raíz <{raiz.tag}> (tiene que ser <livearea>)')
    if raiz.find('livearea-background/image') is None:
        e.append('sin <livearea-background><image>')
    if raiz.find('gate/startup-image') is None:
        e.append('sin <gate><startup-image>')
    nombres = sorted({(n.text or '').strip() for n in raiz.iter() if n.tag in ('image', 'startup-image')})
    for nb in nombres:
        d = buscar(nb)
        if d is None:
            e.append(f'template.xml nombra {nb} y no está en livearea/contents/')
            continue
        ee, _ = png_errores(d, TAMANYOS.get('livearea/contents/' + nb))
        e += [f'{nb}: {x}' for x in ee]
    return e, nombres


def sfo_leer(d):
    """param.sfo → {clave: valor} (int para los de formato 0x0404, str para los de texto)"""
    if d[:4] != b'\x00PSF' or len(d) < 20:
        raise ValueError('no es un param.sfo (firma)')
    _, kst, dst, n = struct.unpack('<IIII', d[4:20])
    r = {}
    for i in range(n):
        ko, fmt, ln, lmax, do = struct.unpack('<HHIII', d[20 + 16 * i:36 + 16 * i])
        k = d[kst + ko:d.index(b'\x00', kst + ko)].decode('utf-8')
        v = d[dst + do:dst + do + ln]
        if fmt == 0x0404:
            r[k] = struct.unpack('<I', v[:4])[0] if ln >= 4 else None
        else:
            r[k] = v.rstrip(b'\x00').decode('utf-8', 'replace')
    return r


def sfo_errores(d, titleid, attr2):
    try:
        s = sfo_leer(d)
    except (ValueError, struct.error, IndexError) as x:
        return [f'param.sfo ilegible: {x}'], {}
    e = []
    if s.get('TITLE_ID') != titleid:
        e.append(f'TITLE_ID {s.get("TITLE_ID")!r} (tiene que ser {titleid})')
    if 'ATTRIBUTE2' not in s:
        e.append(f'sin ATTRIBUTE2 (tiene que ser {attr2}: memoria ampliada)')
    elif not isinstance(s['ATTRIBUTE2'], int) or s['ATTRIBUTE2'] != attr2:
        e.append(f'ATTRIBUTE2 = {s["ATTRIBUTE2"]!r} (tiene que ser {attr2}: memoria ampliada)')
    return e, s


def comprobar(sce_sys, vpk, titleid, attr2, decir=print):
    mal = 0

    def informe(que, errores, extra=''):
        nonlocal mal
        if errores:
            mal += len(errores)
            for x in errores:
                decir(f'MAL {que}: {x}')
        else:
            decir(f'bien {que}' + (f' ({extra})' if extra else ''))

    if sce_sys:
        for rel, tam in TAMANYOS.items():
            ruta = os.path.join(sce_sys, rel)
            if not os.path.isfile(ruta):
                informe(rel, ['no existe'])
                continue
            d = open(ruta, 'rb').read()
            ee, desc = png_errores(d, tam)
            if not ee and len(d) > GRANDE:
                decir(f'aviso {rel}: {len(d)} B (más de 1 MiB)')
            informe(rel, ee, desc)
        ruta = os.path.join(sce_sys, PLANTILLA)
        cont = os.path.join(sce_sys, 'livearea', 'contents')

        def buscar(nb):
            r = os.path.join(cont, nb)
            return open(r, 'rb').read() if os.path.isfile(r) else None
        if os.path.isfile(ruta):
            ee, nb = plantilla_errores(open(ruta, 'rb').read(), buscar)
            informe(PLANTILLA, ee, 'imágenes: ' + ', '.join(nb))
        else:
            informe(PLANTILLA, ['no existe'])
    if vpk:
        try:
            z = zipfile.ZipFile(vpk)
        except (OSError, zipfile.BadZipFile) as x:
            informe(vpk, [f'no se abre como zip: {x}'])
            return mal
        nombres = set(z.namelist())
        falta = [n for n in ['eboot.bin', 'sce_sys/param.sfo'] + ['sce_sys/' + r for r in list(TAMANYOS) + [PLANTILLA]] if n not in nombres]
        informe(f'{os.path.basename(vpk)}: ficheros', [f'falta {n}' for n in falta], f'{len(nombres)} ficheros')
        if 'sce_sys/param.sfo' in nombres:
            ee, s = sfo_errores(z.read('sce_sys/param.sfo'), titleid, attr2)
            informe(f'{os.path.basename(vpk)}: param.sfo', ee, ', '.join(f'{k}={v}' for k, v in sorted(s.items())))
        for rel, tam in TAMANYOS.items():
            n = 'sce_sys/' + rel
            if n in nombres:
                d = z.read(n)
                ee, desc = png_errores(d, tam)
                if sce_sys and os.path.isfile(os.path.join(sce_sys, rel)) and open(os.path.join(sce_sys, rel), 'rb').read() != d:
                    ee.append('distinto del de sce_sys/')
                informe(f'{os.path.basename(vpk)}: {n}', ee, desc)
        n = 'sce_sys/' + PLANTILLA
        if n in nombres:
            def buscar_z(nb):
                k = 'sce_sys/livearea/contents/' + nb
                return z.read(k) if k in nombres else None
            ee, _ = plantilla_errores(z.read(n), buscar_z)
            if sce_sys and os.path.isfile(os.path.join(sce_sys, PLANTILLA)) and open(os.path.join(sce_sys, PLANTILLA), 'rb').read() != z.read(n):
                ee.append('distinto del de sce_sys/')
            informe(f'{os.path.basename(vpk)}: {n}', ee)
    return mal


# ------------------------------------------------------------------------------------------------- la autoprueba ----
def _trozo(t, d):
    return struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d) & 0xFFFFFFFF)


def _png(w, h, prof=8, tipo=3, entre=0, ncol=4, idx=None, crc_mal=False, corto=False, extra=b'', filtro=0):
    if tipo == 3:
        val = [(idx if idx is not None else (x % ncol)) for x in range(w)]
        if filtro == 1:  # Sub: cada byte, la diferencia con el de la izquierda
            val = [(v - (val[x - 1] if x else 0)) & 255 for x, v in enumerate(val)]
        fila = bytes([filtro]) + bytes(val)
    else:
        bpp = {2: 3, 6: 4}[tipo] * (prof // 8)
        fila = bytes([0]) + bytes(w * bpp)
    raw = fila * h
    if corto:
        raw = raw[:-5]
    ihdr = _trozo(b'IHDR', struct.pack('>IIBBBBB', w, h, prof, tipo, 0, 0, entre))
    if crc_mal:
        ihdr = ihdr[:-1] + bytes([ihdr[-1] ^ 1])
    pal = _trozo(b'PLTE', bytes(range(3 * ncol))) if tipo == 3 else b''
    return b'\x89PNG\r\n\x1a\n' + ihdr + pal + extra + _trozo(b'IDAT', zlib.compress(raw)) + _trozo(b'IEND', b'')


def _sfo(campos):
    """un param.sfo mínimo (campos: lista de (clave, valor); int = 0x0404)"""
    claves, datos, ent = b'', b'', []
    for k, v in campos:
        if isinstance(v, int):
            b = struct.pack('<I', v)
            fmt, ln, lmax = 0x0404, 4, 4
        else:
            b = v.encode() + b'\x00'
            fmt, ln = 0x0204, len(b)
            lmax = (ln + 3) & ~3
            b = b.ljust(lmax, b'\x00')
        ent.append((len(claves), fmt, ln, lmax, len(datos)))
        claves += k.encode() + b'\x00'
        datos += b
    claves = claves.ljust((len(claves) + 3) & ~3, b'\x00')
    kst = 20 + 16 * len(ent)
    dst = kst + len(claves)
    return (b'\x00PSF' + struct.pack('<IIII', 0x0101, kst, dst, len(ent)) + b''.join(struct.pack('<HHIII', *x) for x in ent) + claves + datos)


def autoprueba(dirp):
    os.makedirs(dirp, exist_ok=True)
    fallos = 0

    def espera(nombre, ok, n_mal):
        nonlocal fallos
        bien = (n_mal == 0) == ok
        print(f'{"ok " if bien else "FALLA"} {nombre}: {"pasa" if n_mal == 0 else f"{n_mal} errores"} (se esperaba {"pasar" if ok else "fallar"})')
        fallos += 0 if bien else 1

    # PNG sueltos
    casos = [('bueno', True, _png(128, 128)), ('bueno filtro Sub', True, _png(128, 128, filtro=1)),
             ('24 bits', False, _png(128, 128, tipo=2)), ('32 bits', False, _png(128, 128, tipo=6)),
             ('16 bits indexado', False, _png(128, 128, prof=16)), ('otro tamaño', False, _png(256, 256)),
             ('entrelazado', False, _png(128, 128, entre=1)), ('CRC roto', False, _png(128, 128, crc_mal=True)),
             ('índice fuera', False, _png(128, 128, ncol=4, idx=9)), ('IDAT corto', False, _png(128, 128, corto=True)),
             ('trozo desconocido', False, _png(128, 128, extra=_trozo(b'zzZz', b'x'))), ('no PNG', False, b'GIF89a' + bytes(50)),
             ('filtro 7', False, _png(128, 128, filtro=7))]
    for n, ok, d in casos:
        espera(f'png {n}', ok, len(png_errores(d, (128, 128))[0]))
    # una sce_sys entera buena (copia de la de verdad si está; si no, sintética) y el .vpk
    n = 1
    while os.path.exists(os.path.join(dirp, f'sce_sys_{n}')):  # una carpeta nueva en cada pasada (nada se borra)
        n += 1
    sce = os.path.join(dirp, f'sce_sys_{n}')
    if os.path.isfile(os.path.join(SCE_SYS, 'icon0.png')):
        shutil.copytree(SCE_SYS, sce)
    else:
        os.makedirs(os.path.join(sce, 'livearea', 'contents'))
        for rel, (w, h) in TAMANYOS.items():
            open(os.path.join(sce, rel), 'wb').write(_png(w, h))
        open(os.path.join(sce, PLANTILLA), 'w').write('<livearea style="psmobile" format-ver="01.00" content-rev="1"><livearea-background><image>bg.png</image>'
                                                      '</livearea-background><gate><startup-image>startup.png</startup-image></gate></livearea>')
    silencio = lambda s: None
    espera('sce_sys buena', True, comprobar(sce, None, 'SCON40000', 12, silencio))
    # param.sfo: el de vita-mksfoex si está
    mk = shutil.which('vita-mksfoex') or os.path.join(os.environ.get('VITASDK', os.path.expanduser('~/vitasdk')), 'bin', 'vita-mksfoex')
    sfos = {}
    if os.path.isfile(mk):
        for nombre, flags in (('bueno', ['-d', 'ATTRIBUTE2=12', '-s', 'TITLE_ID=SCON40000']), ('sin_attr2', ['-s', 'TITLE_ID=SCON40000']),
                              ('attr2_0', ['-d', 'ATTRIBUTE2=0', '-s', 'TITLE_ID=SCON40000']), ('otro_id', ['-d', 'ATTRIBUTE2=12', '-s', 'TITLE_ID=SCON40011'])):
            r = os.path.join(dirp, f'param_{nombre}.sfo')
            subprocess.run([mk, *flags, '-s', 'APP_VER=01.00', 'SCON4', r], check=True, stdout=subprocess.DEVNULL)
            sfos[nombre] = open(r, 'rb').read()
        print(f'(param.sfo de {mk})')
    else:
        base = [('APP_VER', '01.00'), ('TITLE', 'SCON4')]
        sfos = {'bueno': _sfo(base + [('ATTRIBUTE2', 12), ('TITLE_ID', 'SCON40000')]), 'sin_attr2': _sfo(base + [('TITLE_ID', 'SCON40000')]),
                'attr2_0': _sfo(base + [('ATTRIBUTE2', 0), ('TITLE_ID', 'SCON40000')]),
                'otro_id': _sfo(base + [('ATTRIBUTE2', 12), ('TITLE_ID', 'SCON40011')])}
        print('(param.sfo sintéticos: no hay vita-mksfoex)')
    for nombre, sfo in sfos.items():
        for sin_eboot in ((False, True) if nombre == 'bueno' else (False,)):
            v = os.path.join(dirp, f'{nombre}{"_sin_eboot" if sin_eboot else ""}.vpk')
            with zipfile.ZipFile(v, 'w') as z:
                if not sin_eboot:
                    z.writestr('eboot.bin', b'SCE\x00falso')
                z.writestr('sce_sys/param.sfo', sfo)
                for rel in list(TAMANYOS) + [PLANTILLA]:
                    z.write(os.path.join(sce, rel), 'sce_sys/' + rel)
            espera(f'vpk {os.path.basename(v)}', nombre == 'bueno' and not sin_eboot, comprobar(sce, v, 'SCON40000', 12, silencio))
    # un PNG de la sce_sys cambiado: el .vpk bueno ya no es idéntico, y una plantilla que nombra un PNG que no está
    open(os.path.join(sce, 'icon0.png'), 'wb').write(_png(128, 128, ncol=3))
    espera('vpk con icon0 distinto del de sce_sys', False, comprobar(sce, os.path.join(dirp, 'bueno.vpk'), 'SCON40000', 12, silencio))
    open(os.path.join(sce, PLANTILLA), 'a').write('')
    t = open(os.path.join(sce, PLANTILLA)).read().replace('bg.png', 'no_esta.png', 1)
    open(os.path.join(sce, PLANTILLA), 'w').write(t)
    espera('plantilla con una imagen que falta', False, comprobar(sce, None, 'SCON40000', 12, silencio))
    open(os.path.join(sce, PLANTILLA), 'w').write('<livearea><gate>')
    espera('plantilla mal formada', False, comprobar(sce, None, 'SCON40000', 12, silencio))
    print(f'autoprueba: {"BIEN" if fallos == 0 else f"{fallos} casos mal"}')
    return 1 if fallos else 0


def main():
    ap = argparse.ArgumentParser(description='comprueba la LiveArea (PNG de 8 bits indexados, template.xml) y el param.sfo del .vpk')
    ap.add_argument('--sce-sys', help=f'carpeta sce_sys (defecto, si no hay --vpk: {SCE_SYS})')
    ap.add_argument('--vpk')
    ap.add_argument('--titleid', default='SCON40000')
    ap.add_argument('--attribute2', type=int, default=12)
    ap.add_argument('--autoprueba', metavar='DIR')
    a = ap.parse_args()
    if a.autoprueba:
        sys.exit(autoprueba(a.autoprueba))
    sce = a.sce_sys or (None if a.vpk else SCE_SYS)
    mal = comprobar(sce, a.vpk, a.titleid, a.attribute2)
    print('livearea_chk: ' + ('BIEN' if mal == 0 else f'{mal} fallos'))
    sys.exit(1 if mal else 0)


if __name__ == '__main__':
    main()
