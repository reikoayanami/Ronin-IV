#!/usr/bin/env python3
# RKO (15/11/26 14:18) — T8.4 (B): la tarjeta de memoria de la GameCube desde el formato (ADR 007, decisiones 12-15; docs/f8/tarjeta.md).
# Genera la imagen de referencia («ref»: vacía, formateada como lo hace __CARDFormatRegionAsync del SDK, con flashID y hora de formateo
# fijos → serie fija), construye la imagen que el port monta con SCON4_TARJETA=gci:DIR (los .gci de una carpeta, en orden de nombre) y
# lista o comprueba una imagen .raw o una carpeta de .gci (cabecera, directorio, FAT, sumas y la suma propia de la partida de GNT4).
# Escrita desde el formato del SDK: zeldaret/tp include/dolphin/card.h y libs/dolphin/src/card/CARDFormat.c, CARDCheck.c, CARDBlock.c
# (CC0) y el inventario (docs/f8/tarjeta.md). Dolphin (Source/Core/Core/HW/GCMemcard/*.cpp, GPL-2.0-or-later) solo como oráculo de
# referencia: no se copia nada. Es la gemela independiente del C del port (port/src/os/tarjeta.c): la prueba compara las dos byte a byte.
#
# Uso:
#   tarjeta.py ref SALIDA [--bloques 2043|1019|251|59] [--ansi] [--flashid HEX24] [--hora TICKS]
#   tarjeta.py construir CARPETA SALIDA [las mismas opciones]   (la imagen de SCON4_TARJETA=gci:CARPETA)
#   tarjeta.py listar RUTA          (.raw o carpeta de .gci)
#   tarjeta.py comprobar RUTA       (sale con 0 si todo cuadra; 1 si hay errores; 2 uso o fichero ilegible)
# Nunca escribe fuera de SALIDA. No toca tarjetas del usuario: úsala solo con imágenes generadas (build/t84/…).
#
# RKO (17/11/26 14:38) — T8.7 (B): la gemela de `scon4-core tarjeta` (port/src/core/tarjeta_herr.c; las dos dan los mismos bytes) y las
# imágenes de prueba de T8.6 (antes build/t86/c/imagenes.py y build/t86/r/imagen_dep.py, iguales byte a byte):
#   tarjeta.py crear-ref SALIDA [opciones de ref]                  (= ref)
#   tarjeta.py exportar ORIGEN DESTINO [--fichero NOMBRE] [--hora S | --hora-original]
#        los ficheros de una .raw o de una carpeta GCI a la carpeta DESTINO, un .gci por fichero con el nombre de Dolphin; en el DEntry
#        (+0x28) la hora REAL del host (segundos desde el 01/01/2000 en hora local, como el RTC de la consola: decisión 14 de la ADR 007),
#        o la que se dé (--hora), o la que tenía (--hora-original). Lo único del host que entra en un .gci es esa hora, y solo aquí.
#   tarjeta.py importar DESTINO GCI…    a una .raw (como CARDCreate: primer hueco del directorio, bloques desde el último asignado, y la
#        copia no vigente del directorio y de la FAT con su checkCode + 1) o a una carpeta GCI (con el nombre de Dolphin)
#   tarjeta.py convertir GCI ISO_DESTINO SALIDA   una partida de GNT4 de G4NJDA a SCON4 o al revés (gamecode, nombre, comentario, banner
#        e icono de la versión de destino leídos de su ISO —el DOL y fpack/cmn0000.fpk—, y la suma propia recalculada; los datos, tal cual).
#        SALIDA, un .gci o una carpeta (nombre de Dolphin). Nada del juego queda en el repo.
#   tarjeta.py imagen TIPO SALIDA [--desde IMG] [--dol DOL|ISO]   las imágenes de error de los escenarios: ansi, rota, llena, g3, partida,
#        partida_mala y depuracion (las tres últimas parten de una imagen con la partida guardada por el juego, --desde; depuracion lee la
#        clave del DOL, --dol)
import argparse
import calendar
import os
import struct
import sys
import time

BLOQUE = 0x2000
SISTEMA = 5                       # bloques del sistema: 0 cabecera, 1-2 directorio, 3-4 FAT
MAX_FICHEROS = 127
BLOQUES_UTILES = {59: 4, 251: 16, 1019: 64, 2043: 128}   # bloques útiles → megabits (EXIGetID de la tarjeta)
SJIS, ANSI = 1, 0

# los valores fijos de la referencia (docs/f8/tarjeta.md §4, decisión 15): los mismos que usa port/src/os/tarjeta.c
REF_FLASHID = b'SCON4 REF 01'     # 12 B: el «flashID» de la tarjeta virtual (lo que el desbloqueo copia a la SRAM)
REF_HORA = 0                      # OSTime de formateo: el 01/01/2000 00:00:00 del reloj virtual del port
REF_BIAS = 0                      # SRAM counterBias (la del port está a cero)
REF_IDIOMA = 0                    # SRAM language
REF_DTV = 0x0002                  # registro DTV del VI (0xCC00206E): NTSC-J; lo copia el SDK en serial[28] (dvdstatus)

GAMECODES_GNT4 = {(b'G4NJ', b'DA'), (b'SG4J', b'DA')}


def s64(v):
    v &= (1 << 64) - 1
    return v - (1 << 64) if v >> 63 else v


def lcg(semilla):
    """los 12 desplazamientos de la serie: el bucle de __CARDFormatRegionAsync / VerifyID (OSTime con signo, 64 bits)"""
    r, out = s64(semilla), []
    for _ in range(12):
        r = s64(r * 1103515245 + 12345) >> 16
        out.append(r & 0xFF)
        r = (s64(r * 1103515245 + 12345) >> 16) & 0x7FFF
    return out


def suma16(datos):
    """__CARDCheckSum: suma y suma de los complementos de las palabras de 16 bits big-endian; 0xFFFF pasa a 0"""
    n = len(datos) // 2
    pal = struct.unpack(f'>{n}H', bytes(datos[:n * 2]))
    s = sum(pal) & 0xFFFF
    i = sum((~p) & 0xFFFF for p in pal) & 0xFFFF
    return (0 if s == 0xFFFF else s), (0 if i == 0xFFFF else i)


def cabecera(megabits, encode, flashid, hora, bias=REF_BIAS, idioma=REF_IDIOMA, dtv=REF_DTV):
    """el bloque 0 que escribe __CARDFormatRegionAsync (8 KiB a 0xFF + el CARDID)"""
    b = bytearray(b'\xff' * BLOQUE)
    for i, d in enumerate(lcg(hora)):
        b[i] = (flashid[i] + d) & 0xFF
    struct.pack_into('>q', b, 12, hora)
    struct.pack_into('>III', b, 20, bias, idioma, dtv)
    struct.pack_into('>HHH', b, 0x20, 0, megabits, encode)
    struct.pack_into('>HH', b, 0x1FC, *suma16(b[:0x1FC]))
    return b


def flashid_de(cab):
    """el flashID con el que la serie de la cabecera es válida (el inverso de VerifyID): lo que da el desbloqueo de la tarjeta"""
    hora = struct.unpack_from('>q', cab, 12)[0]
    return bytes((cab[i] - d) & 0xFF for i, d in enumerate(lcg(hora)))


def dir_vacio(codigo):
    b = bytearray(b'\xff' * BLOQUE)
    poner_suma_dir(b, codigo)
    return b


def poner_suma_dir(b, codigo):
    struct.pack_into('>h', b, 0x1FFA, codigo)
    struct.pack_into('>HH', b, 0x1FFC, *suma16(b[:0x1FFC]))


def fat_vacia(codigo, bloques):
    b = bytearray(BLOQUE)
    struct.pack_into('>HHH', b, 4, codigo & 0xFFFF, bloques - SISTEMA, SISTEMA - 1)
    poner_suma_fat(b)
    return b


def poner_suma_fat(b):
    struct.pack_into('>HH', b, 0, *suma16(b[4:BLOQUE]))


def formatear(bloques_utiles=2043, encode=SJIS, flashid=REF_FLASHID, hora=REF_HORA):
    """una tarjeta recién formateada por el SDK: sistema como CARDFormat y los bloques de datos borrados (0xFF, flash borrada)"""
    if bloques_utiles not in BLOQUES_UTILES:
        raise ValueError(f'bloques: {bloques_utiles} (59, 251, 1019 o 2043)')
    mb = BLOQUES_UTILES[bloques_utiles]
    total = mb * 1024 * 1024 // 8 // BLOQUE
    img = bytearray(b'\xff' * (total * BLOQUE))
    img[0:BLOQUE] = cabecera(mb, encode, flashid, hora)
    for i in range(2):
        img[(1 + i) * BLOQUE:(2 + i) * BLOQUE] = dir_vacio(i)
        img[(3 + i) * BLOQUE:(4 + i) * BLOQUE] = fat_vacia(i, total)
    return img


def leer_gci(ruta):
    with open(ruta, 'rb') as f:
        d = f.read()
    if len(d) < 0x40 + BLOQUE:
        raise ValueError(f'{ruta}: demasiado corto ({len(d)} B)')
    n = struct.unpack_from('>H', d, 0x38)[0]
    if n == 0 or len(d) != 0x40 + n * BLOQUE:
        raise ValueError(f'{ruta}: {len(d)} B no casan con la longitud de la entrada ({n} bloques)')
    return d


def gci_de_carpeta(carpeta):
    """los .gci de la carpeta en orden de nombre (bytes del nombre del fichero del host), como port/src/os/tarjeta.c"""
    nombres = sorted((n for n in os.listdir(carpeta) if n.lower().endswith('.gci')), key=lambda s: s.encode())
    return [(n, leer_gci(os.path.join(carpeta, n))) for n in nombres]


def construir(gcis, **fmt):
    """la imagen determinista de una carpeta GCI (decisión 13 de la ADR 007): sobre la tarjeta recién formateada (flashID y hora
    fijos), cada fichero en el primer hueco del directorio y sus bloques seguidos desde el último asignado (como __CARDAllocBlock en
    una tarjeta vacía); las dos copias del directorio y de la FAT iguales, con sus códigos de formateo (0 y 1) y sus sumas"""
    img = formatear(**fmt)
    total = len(img) // BLOQUE
    dirb = bytearray(img[BLOQUE:2 * BLOQUE])
    fat = bytearray(img[3 * BLOQUE:4 * BLOQUE])
    libres, ultimo = struct.unpack_from('>HH', fat, 6)
    vistos = set()
    for slot, (nombre, d) in enumerate(gcis):
        ent = bytearray(d[:0x40])
        clave = (bytes(ent[0:4]), bytes(ent[4:6]), bytes(ent[8:40]).split(b'\0')[0])
        if clave in vistos:
            raise ValueError(f'{nombre}: fichero repetido en la tarjeta ({clave})')
        vistos.add(clave)
        if slot >= MAX_FICHEROS:
            raise ValueError(f'{nombre}: no cabe (más de {MAX_FICHEROS} ficheros)')
        n = struct.unpack_from('>H', ent, 0x38)[0]
        if n > libres:
            raise ValueError(f'{nombre}: no cabe ({n} bloques; quedan {libres})')
        primero = ultimo + 1
        for k in range(n):
            b = primero + k
            struct.pack_into('>H', fat, b * 2, b + 1 if k + 1 < n else 0xFFFF)
            img[b * BLOQUE:(b + 1) * BLOQUE] = d[0x40 + k * BLOQUE:0x40 + (k + 1) * BLOQUE]
        ultimo = primero + n - 1
        libres -= n
        struct.pack_into('>H', ent, 0x36, primero)
        dirb[slot * 0x40:(slot + 1) * 0x40] = ent
    assert ultimo < total
    struct.pack_into('>HH', fat, 6, libres, ultimo)
    for i in range(2):
        d2 = bytearray(dirb)
        poner_suma_dir(d2, i)
        img[(1 + i) * BLOQUE:(2 + i) * BLOQUE] = d2
        f2 = bytearray(fat)
        struct.pack_into('>H', f2, 4, i)
        poner_suma_fat(f2)
        img[(3 + i) * BLOQUE:(4 + i) * BLOQUE] = f2
    return img


# ------------------------------------------------------------------------------------------------------------- análisis ----
def nombre_entrada(ent):
    return bytes(ent[8:40]).split(b'\0')[0].decode('latin-1')


def suma_juego(datos):
    """la suma propia de la partida de GNT4 (fn_8008D480): suma de los bytes 0..0x3FFB en el u32 de 0x3FFC"""
    if len(datos) < 0x4000:
        return None
    return (sum(datos[:0x3FFC]) & 0xFFFFFFFF) == struct.unpack_from('>I', datos, 0x3FFC)[0]


def analizar(img):
    """devuelve (info, errores) de una imagen .raw"""
    err, info = [], {}
    if len(img) % BLOQUE or len(img) // BLOQUE < 8:
        return info, [f'tamaño {len(img)} B: no es una imagen de tarjeta']
    total = len(img) // BLOQUE
    cab = img[:BLOQUE]
    dev, mb, enc = struct.unpack_from('>HHH', cab, 0x20)
    hora = struct.unpack_from('>q', cab, 12)[0]
    info.update(bloques=total - SISTEMA, megabits=mb, encode=enc, hora=hora, flashid=flashid_de(cab).hex(),
                bias=struct.unpack_from('>I', cab, 20)[0], idioma=struct.unpack_from('>I', cab, 24)[0],
                dtv=struct.unpack_from('>I', cab, 28)[0])
    if dev != 0:
        err.append(f'cabecera: deviceID {dev} ≠ 0 (BROKEN)')
    if mb * 1024 * 1024 // 8 != len(img):
        err.append(f'cabecera: tamaño {mb} Mbit no casa con la imagen ({len(img)} B) (BROKEN)')
    if struct.unpack_from('>HH', cab, 0x1FC) != suma16(cab[:0x1FC]):
        err.append('cabecera: suma mal (BROKEN)')
    if enc not in (ANSI, SJIS):
        err.append(f'cabecera: codificación {enc} desconocida')
    # directorio y FAT: las dos copias (VerifyDir / VerifyFAT); la vigente es la de checkCode mayor
    dirs, fats = [], []
    for i in range(2):
        d = img[(1 + i) * BLOQUE:(2 + i) * BLOQUE]
        ok = struct.unpack_from('>HH', d, 0x1FFC) == suma16(d[:0x1FFC])
        dirs.append((ok, struct.unpack_from('>h', d, 0x1FFA)[0], d))
        if not ok:
            err.append(f'directorio {i}: suma mal')
        f = img[(3 + i) * BLOQUE:(4 + i) * BLOQUE]
        ok = struct.unpack_from('>HH', f, 0) == suma16(f[4:BLOQUE])
        libres = sum(1 for b in range(SISTEMA, total) if struct.unpack_from('>H', f, b * 2)[0] == 0)
        if not ok:
            err.append(f'FAT {i}: suma mal')
        elif libres != struct.unpack_from('>H', f, 6)[0]:
            err.append(f'FAT {i}: dice {struct.unpack_from(">H", f, 6)[0]} libres y hay {libres}')
            ok = False
        fats.append((ok, struct.unpack_from('>h', f, 4)[0], f))
    buenos_d = [x for x in dirs if x[0]]
    buenos_f = [x for x in fats if x[0]]
    if not buenos_d or not buenos_f:
        err.append('sin directorio o FAT válidos (BROKEN)')
        return info, err
    d = max(buenos_d, key=lambda x: x[1])[2]
    f = max(buenos_f, key=lambda x: x[1])[2]
    info['codigos'] = (dirs[0][1], dirs[1][1], fats[0][1], fats[1][1])
    info['libres'] = struct.unpack_from('>H', f, 6)[0]
    info['ultimo'] = struct.unpack_from('>H', f, 8)[0]
    usados, ficheros = {}, []
    for slot in range(MAX_FICHEROS):
        ent = d[slot * 0x40:(slot + 1) * 0x40]
        if ent[0] == 0xFF:
            continue
        ini, n = struct.unpack_from('>HH', ent, 0x36)
        nom = nombre_entrada(ent)
        cadena, b = [], ini
        while SISTEMA <= b < total and len(cadena) <= n:
            if b in usados:
                err.append(f'{nom}: el bloque {b} ya es de {usados[b]}')
                break
            usados[b] = nom
            cadena.append(b)
            b = struct.unpack_from('>H', f, b * 2)[0]
            if b == 0xFFFF:
                break
        if len(cadena) != n or b != 0xFFFF:
            err.append(f'{nom}: la cadena de la FAT desde {ini} no tiene {n} bloques')
        datos = b''.join(img[x * BLOQUE:(x + 1) * BLOQUE] for x in cadena)
        juego = (bytes(ent[0:4]), bytes(ent[4:6]))
        sj = suma_juego(datos) if juego in GAMECODES_GNT4 and nom.endswith('_sys') else None
        if sj is False:
            err.append(f'{nom}: la suma propia de la partida no casa («セーブデータが壊れています»)')
        ficheros.append(dict(slot=slot, juego=juego[0].decode('latin-1') + juego[1].decode('latin-1'), nombre=nom, inicio=ini,
                             bloques=n, hora=struct.unpack_from('>I', ent, 0x28)[0], permiso=ent[0x34], suma_juego=sj))
    ocupados = sum(1 for b in range(SISTEMA, total) if struct.unpack_from('>H', f, b * 2)[0] != 0)
    if ocupados != len(usados):
        err.append(f'FAT: {ocupados} bloques ocupados y los ficheros usan {len(usados)} (huérfanos)')
    info['ficheros'] = ficheros
    return info, err


def analizar_carpeta(carpeta):
    err, fich = [], []
    for n in sorted((n for n in os.listdir(carpeta) if n.lower().endswith('.gci')), key=lambda s: s.encode()):
        try:
            d = leer_gci(os.path.join(carpeta, n))
        except ValueError as e:
            err.append(str(e))
            continue
        ent = d[:0x40]
        nom = nombre_entrada(ent)
        juego = (bytes(ent[0:4]), bytes(ent[4:6]))
        sj = suma_juego(d[0x40:]) if juego in GAMECODES_GNT4 and nom.endswith('_sys') else None
        if sj is False:
            err.append(f'{n}: la suma propia de la partida no casa')
        fich.append(dict(fichero=n, juego=juego[0].decode('latin-1') + juego[1].decode('latin-1'), nombre=nom,
                         bloques=struct.unpack_from('>H', ent, 0x38)[0], hora=struct.unpack_from('>I', ent, 0x28)[0],
                         suma_juego=sj))
    if not err:
        try:
            construir(gci_de_carpeta(carpeta))
        except ValueError as e:
            err.append(str(e))
    return {'ficheros': fich}, err


def mostrar(info, err, ruta):
    print(f'# {ruta}')
    for k in ('bloques', 'megabits', 'encode', 'hora', 'flashid', 'bias', 'idioma', 'dtv', 'codigos', 'libres', 'ultimo'):
        if k in info:
            v = info[k]
            if k == 'encode':
                v = {SJIS: 'Shift-JIS', ANSI: 'ANSI'}.get(v, v)
            print(f'{k}\t{v}')
    for f in info.get('ficheros', []):
        print('fichero\t' + '\t'.join(f'{k}={v}' for k, v in f.items()))
    for e in err:
        print(f'ERROR\t{e}')


# ------------------------------------------------------------------------------------------------- T8.7: la herramienta ----
EPOCA_2000 = 946684800            # 01/01/2000 00:00:00 en segundos de Unix (el origen de OSTime y del DEntry)
NOMBRES_GNT4 = (b'NARUTO4_DATA_sys', b'SNARUTO4_DATA_sys')
ISO_MAGIA = 0xC2339F3D            # palabra de 0x1C del disco de GameCube
DOL_NOMBRE = 0x802017B0           # «NARUTO4_DATA_» / «SNARUTO4_DATA_» (+0x1C banner, +0x2C icono): fn_80089308, fn_80089374
DOL_CABECERA = 0x8020BE90         # los 0x140 B de la cabecera del fichero (el comentario en +0): fn_8008D950
DOL_CLAVE = 0x80276950            # puntero a la clave de depuración (16 B): fn_8001B5C8
FPK_CMN = 'fpack/cmn0000.fpk'


def hora_host(t=None):
    """los segundos desde el 01/01/2000 en hora LOCAL del host (lo que contaría el RTC de la consola): la hora de un .gci exportado"""
    t = int(time.time()) if t is None else int(t)
    return (calendar.timegm(time.localtime(t)) - EPOCA_2000) & 0xFFFFFFFF


def clave(ent):
    return bytes(ent[0:4]), bytes(ent[4:6]), bytes(ent[8:40]).split(b'\0')[0]


def nombre_gci(ent):
    """el nombre de Dolphin de un .gci: «COMPAÑÍA-JUEGO-fichero.gci» (DA-G4NJ-NARUTO4_DATA_sys.gci; GenerateDefaultGCIFilename +
    Common::EscapeFileName): «__» pasa a «__5f____5f__» y luego " * / : < > ? \\ | 0x7F y los < 0x20 salen como «__xx__»; los bytes
    ≥ 0x80 también (Dolphin los pasaría a UTF-8 desde Shift-JIS o CP1252). Lo mismo que tarjeta_nombre_gci del port (A)"""
    juego, comp, nom = clave(ent)
    crudo = comp + b'-' + juego + b'-' + nom
    crudo = crudo.replace(b'__', b'__5f____5f__')   # (el caso «solo puntos» de Dolphin no se da: siempre lleva los dos «-»)
    return ''.join(chr(c) if 0x20 <= c < 0x7F and chr(c) not in '"*/:<>?\\|' else f'__{c:02x}__' for c in crudo) + '.gci'


def sistema(img):
    """(total, directorio vigente, FAT vigente, índice de cada uno) de una imagen; ValueError si no tiene sistema válido"""
    info, err = analizar(bytes(img))
    if 'codigos' not in info:
        raise ValueError('la imagen no tiene directorio y FAT válidos: ' + '; '.join(err))
    total = len(img) // BLOQUE
    dirs = [(struct.unpack_from('>h', img, (1 + i) * BLOQUE + 0x1FFA)[0], i) for i in range(2)
            if struct.unpack_from('>HH', img, (1 + i) * BLOQUE + 0x1FFC) == suma16(img[(1 + i) * BLOQUE:(1 + i) * BLOQUE + 0x1FFC])]
    fats = [(struct.unpack_from('>h', img, (3 + i) * BLOQUE + 4)[0], i) for i in range(2)
            if struct.unpack_from('>HH', img, (3 + i) * BLOQUE) == suma16(img[(3 + i) * BLOQUE + 4:(4 + i) * BLOQUE])]
    idir, ifat = max(dirs, key=lambda x: x[0])[1], max(fats, key=lambda x: x[0])[1]   # empate: la copia 0, como VerifyDir/VerifyFAT
    return (total, bytearray(img[(1 + idir) * BLOQUE:(2 + idir) * BLOQUE]), bytearray(img[(3 + ifat) * BLOQUE:(4 + ifat) * BLOQUE]),
            idir, ifat)


def ficheros_imagen(img):
    """[(entrada de 0x40 B, datos)] de los ficheros de una imagen, en el orden del directorio, siguiendo la FAT vigente"""
    total, dirb, fat, _, _ = sistema(img)
    out = []
    for slot in range(MAX_FICHEROS):
        ent = bytes(dirb[slot * 0x40:(slot + 1) * 0x40])
        if ent[0] == 0xFF:
            continue
        ini, n = struct.unpack_from('>HH', ent, 0x36)
        cadena_b, b = [], ini
        while SISTEMA <= b < total and len(cadena_b) < n:
            cadena_b.append(b)
            b = struct.unpack_from('>H', fat, b * 2)[0]
        if len(cadena_b) != n or b != 0xFFFF:
            raise ValueError(f'{nombre_entrada(ent)}: la cadena de la FAT desde {ini} no tiene {n} bloques')
        out.append((ent, b''.join(img[x * BLOQUE:(x + 1) * BLOQUE] for x in cadena_b)))
    return out


def con_hora(ent, hora):
    e = bytearray(ent)
    if hora is not None:
        struct.pack_into('>I', e, 0x28, hora & 0xFFFFFFFF)
    return bytes(e)


def exportar(origen, fichero=None, hora=None):
    """[(nombre de Dolphin, bytes del .gci)] de una .raw o una carpeta GCI; hora=None deja la del DEntry"""
    if os.path.isdir(origen):
        fich = [(d[:0x40], d[0x40:]) for _, d in gci_de_carpeta(origen)]
    else:
        with open(origen, 'rb') as f:
            fich = ficheros_imagen(f.read())
    out = []
    for ent, datos in fich:
        if fichero is not None and nombre_entrada(ent) != fichero and nombre_gci(ent) != fichero:
            continue
        out.append((nombre_gci(ent), con_hora(ent, hora) + datos))
    if fichero is not None and not out:
        raise ValueError(f'{origen}: no hay ningún fichero «{fichero}»')
    return out


def comprobar_gci(gci):
    n = struct.unpack_from('>H', gci, 0x38)[0] if len(gci) >= 0x40 else 0
    if n == 0 or len(gci) != 0x40 + n * BLOQUE:
        raise ValueError(f'{len(gci)} B no casan con la longitud de la entrada ({n} bloques)')
    if gci[0] == 0xFF:
        raise ValueError('la entrada del .gci está vacía (juego 0xFF)')
    return n


def importar(img, gci):
    """el .gci en la imagen como lo haría CARDCreate + CARDWrite: el primer hueco del directorio, los bloques desde el último asignado
    (__CARDAllocBlock, dando la vuelta al llegar al final) y la copia NO vigente del directorio y de la FAT con su checkCode + 1
    (__CARDUpdateFatBlock, __CARDUpdateDir); la vigente se queda como estaba"""
    img = bytearray(img)
    total, dirb, fat, idir, ifat = sistema(img)
    ent = bytearray(gci[:0x40])
    n = comprobar_gci(gci)
    libre = None
    for slot in range(MAX_FICHEROS):
        e = dirb[slot * 0x40:(slot + 1) * 0x40]
        if e[0] == 0xFF:
            libre = slot if libre is None else libre
        elif clave(e) == clave(ent):
            raise ValueError(f'«{nombre_entrada(ent)}» ya está en la tarjeta (EXIST)')
    if libre is None:
        raise ValueError(f'no cabe: el directorio tiene ya {MAX_FICHEROS} ficheros (NOENT)')
    libres, b = struct.unpack_from('>HH', fat, 6)
    if n > libres:
        raise ValueError(f'no cabe: {n} bloques y quedan {libres} (INSSPACE)')
    inicio = previo = None
    falta, cuenta = n, 0
    while falta:
        cuenta += 1
        if cuenta > total - SISTEMA:
            raise ValueError('la FAT dice que hay sitio y no lo hay (BROKEN)')
        b += 1
        if not SISTEMA <= b < total:
            b = SISTEMA
        if struct.unpack_from('>H', fat, b * 2)[0] == 0:
            if inicio is None:
                inicio = b
            else:
                struct.pack_into('>H', fat, previo * 2, b)
            previo = b
            struct.pack_into('>H', fat, b * 2, 0xFFFF)
            k = n - falta
            img[b * BLOQUE:(b + 1) * BLOQUE] = gci[0x40 + k * BLOQUE:0x40 + (k + 1) * BLOQUE]
            falta -= 1
    struct.pack_into('>HH', fat, 6, libres - n, b)
    struct.pack_into('>H', fat, 4, (struct.unpack_from('>H', fat, 4)[0] + 1) & 0xFFFF)
    poner_suma_fat(fat)
    img[(3 + (ifat ^ 1)) * BLOQUE:(4 + (ifat ^ 1)) * BLOQUE] = fat
    struct.pack_into('>H', ent, 0x36, inicio)
    dirb[libre * 0x40:(libre + 1) * 0x40] = ent
    poner_suma_dir(dirb, (struct.unpack_from('>H', dirb, 0x1FFA)[0] + 1) & 0xFFFF)
    img[(1 + (idir ^ 1)) * BLOQUE:(2 + (idir ^ 1)) * BLOQUE] = dirb
    return img


def escribir_atomico(ruta, datos):
    """temporal en la misma carpeta + os.replace (como la persistencia del port)"""
    tmp = f'{ruta}.tmp{os.getpid()}'
    with open(tmp, 'wb') as f:
        f.write(datos)
        f.flush()
        os.fsync(f.fileno())
    os.replace(tmp, ruta)


def importar_carpeta(carpeta, gci):
    ent = gci[:0x40]
    comprobar_gci(gci)
    for nom, d in gci_de_carpeta(carpeta):
        if clave(d[:0x40]) == clave(ent):
            raise ValueError(f'«{nombre_entrada(ent)}» ya está en la carpeta ({nom})')
    ruta = os.path.join(carpeta, nombre_gci(ent))
    escribir_atomico(ruta, gci)
    return ruta


def dol_de(ruta):
    """lector por dirección del DOL (main.dol, o el de una ISO de GameCube)"""
    with open(ruta, 'rb') as f:
        cab = f.read(0x440)
        base = 0
        if len(cab) == 0x440 and struct.unpack_from('>I', cab, 0x1C)[0] == ISO_MAGIA:
            base = struct.unpack_from('>I', cab, 0x420)[0]
        f.seek(base)
        h = f.read(0x100)
        if len(h) != 0x100:
            raise ValueError(f'{ruta}: no es un DOL ni una ISO')
        offs, addrs, sizes = struct.unpack_from('>18I', h, 0), struct.unpack_from('>18I', h, 72), struct.unpack_from('>18I', h, 144)
        f.seek(base)
        d = f.read(max(o + s for o, s in zip(offs, sizes)))

    def rd(a, n):
        for o, ad, s in zip(offs, addrs, sizes):
            if s and ad <= a and a + n <= ad + s and o + a - ad + n <= len(d):
                return d[o + a - ad:o + a - ad + n]
        raise ValueError(f'{ruta}: 0x{a:08X} no está en el DOL')
    return rd


def cadena(b):
    return bytes(b).split(b'\0')[0]


def fichero_fpk(iso, ruta_fpk, nombre):
    """un fichero (descomprimido) de un .fpk de la ISO, con tools/fpk_ref.py (la referencia independiente del formato FPK/LZS)"""
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import fpk_ref
    with open(iso, 'rb') as f:
        hay = [(o, n) for p, o, n in fpk_ref.fst_files(f) if p.lower() == ruta_fpk.lower()]
        if not hay:
            raise ValueError(f'{iso}: no tiene {ruta_fpk}')
        f.seek(hay[0][0])
        pk = f.read(hay[0][1])
    count, tabla = struct.unpack_from('>II', pk, 4)
    for k in range(count):
        nm, o, cs, sz = struct.unpack_from('>16s4xIII', pk, tabla + k * 32)
        if o and cadena(nm) == nombre:
            return pk[o:o + cs] if cs == sz else fpk_ref.lzs(pk[o:o + cs], sz)
    raise ValueError(f'{iso}: {ruta_fpk} no tiene {nombre.decode("latin-1")}')


def tpl_ci8(d, ancho, alto, que):
    """(téxeles, paleta) de un TPL de una imagen CI8 con paleta de 256 colores RGB5A3: lo que copia fn_8008D950"""
    magia, n, tabla = struct.unpack_from('>III', d, 0)
    if magia != 0x0020AF30 or n < 1:
        raise ValueError(f'{que}: no es un TPL')
    th, ph = struct.unpack_from('>II', d, tabla)
    h, w, fmt, dt = struct.unpack_from('>HHII', d, th)
    pn, _, pf, dp = struct.unpack_from('>HBxII', d, ph) if ph else (0, 0, 0, 0)
    if (w, h, fmt, pn, pf) != (ancho, alto, 9, 256, 2) or dt + w * h > len(d) or dp + 0x200 > len(d):
        raise ValueError(f'{que}: {w}×{h} formato {fmt}, paleta {pn}/{pf}: se esperaba CI8 {ancho}×{alto} con 256 RGB5A3')
    return d[dt:dt + w * h], d[dp:dp + 0x200]


def version_de_iso(iso):
    """(juego, compañía, nombre del fichero, bloque 0 del fichero) de la versión de GNT4 de una ISO: lo que escribe su juego
    (fn_8008D950: los 0x140 B de la cabecera del DOL, a cero hasta 0x1C0, banner CI8 + paleta, icono CI8 + paleta, a cero hasta 0x2000)"""
    with open(iso, 'rb') as f:
        cab = f.read(0x20)
    juego, comp = cab[0:4], cab[4:6]
    if len(cab) < 0x20 or (juego, comp) not in GAMECODES_GNT4 or struct.unpack_from('>I', cab, 0x1C)[0] != ISO_MAGIA:
        raise ValueError(f'{iso}: no es una ISO de G4NJDA ni de SG4JDA')
    rd = dol_de(iso)
    base = rd(DOL_NOMBRE, 0x3C)
    nombre = cadena(base[0:0x10]) + b'sys'
    if nombre not in NOMBRES_GNT4:
        raise ValueError(f'{iso}: el DOL da el nombre {nombre!r}')
    banner = tpl_ci8(fichero_fpk(iso, FPK_CMN, cadena(base[0x1C:0x2C])), 96, 32, 'banner')
    icono = tpl_ci8(fichero_fpk(iso, FPK_CMN, cadena(base[0x2C:0x3C])), 32, 32, 'icono')
    b0 = bytearray(BLOQUE)
    b0[0:0x140] = rd(DOL_CABECERA, 0x140)
    b0[0x1C0:0x15C0] = banner[0] + banner[1] + icono[0] + icono[1]
    return juego, comp, nombre, bytes(b0)


def convertir(gci, iso):
    """la partida de GNT4 de un .gci para la versión de la ISO de destino (tarjeta.md §1.2); el DEntry, salvo juego y nombre, tal cual"""
    ent = bytearray(gci[:0x40])
    if len(gci) < 0x40 or (bytes(ent[0:4]), bytes(ent[4:6])) not in GAMECODES_GNT4 or clave(ent)[2] not in NOMBRES_GNT4:
        raise ValueError('no es una partida de GNT4 (DA-G4NJ-NARUTO4_DATA_sys o DA-SG4J-SNARUTO4_DATA_sys)')
    if struct.unpack_from('>H', ent, 0x38)[0] != 2 or len(gci) != 0x40 + 2 * BLOQUE:
        raise ValueError('la partida de GNT4 tiene 2 bloques')
    if not suma_juego(gci[0x40:]):
        raise ValueError('la suma propia de la partida no casa (partida dañada): no la convierto')
    juego, comp, nombre, b0 = version_de_iso(iso)
    if (bytes(ent[0:4]), bytes(ent[4:6])) == (juego, comp):
        raise ValueError(f'la partida ya es de {(juego + comp).decode()}')
    ent[0:4], ent[4:6] = juego, comp
    ent[8:40] = nombre.ljust(32, b'\0')
    datos = bytearray(b0 + gci[0x40 + BLOQUE:])
    struct.pack_into('>I', datos, 0x3FFC, sum(datos[:0x3FFC]) & 0xFFFFFFFF)
    return bytes(ent) + bytes(datos)


# ---- las imágenes de error de los escenarios (antes build/t86/c/imagenes.py y build/t86/r/imagen_dep.py: los mismos bytes) ----
IMAGENES = ('ansi', 'rota', 'llena', 'g3', 'partida', 'partida_mala', 'depuracion')


def gci_sintetico(codigo, empresa, nombre, bloques):
    """un .gci de relleno (bloques a cero): sin datos de ningún juego"""
    e = bytearray(b'\xff' * 0x40)
    e[0:4] = codigo
    e[4:6] = empresa
    e[6] = 0xFF
    e[7] = 0
    e[8:40] = nombre.ljust(32, b'\0')
    struct.pack_into('>IIHHBBHHHI', e, 0x28, 0, 0xFFFFFFFF, 0, 0, 4, 0, 0, bloques, 0xFFFF, 0)
    return bytes(e) + bytes(bloques * BLOQUE)


def partida_en(img):
    """el bloque de inicio de la partida de GNT4 de la imagen (la primera del directorio): dos bloques seguidos y su suma propia buena"""
    for ent, d in ficheros_imagen(img):
        if (ent[0:4], ent[4:6]) in GAMECODES_GNT4 and clave(ent)[2] in NOMBRES_GNT4:
            ini, n = struct.unpack_from('>HH', ent, 0x36)
            if n != 2 or d != bytes(img[ini * BLOQUE:(ini + 2) * BLOQUE]):
                raise ValueError('la partida de la imagen no está en dos bloques seguidos')
            if not suma_juego(d):
                raise ValueError('la partida de la imagen tiene la suma propia mal')
            return ini
    raise ValueError('la imagen no tiene ninguna partida de GNT4')


def imagen(tipo, desde=None, dol=None):
    if tipo == 'ansi':
        return formatear(encode=ANSI)
    if tipo == 'rota':
        img = bytearray(formatear())
        img[0x30] ^= 0xFF          # dentro de la cabecera (0..0x1FB), sin recalcular su suma: BROKEN
        return img
    if tipo == 'llena':           # 59 bloques ocupados por un fichero de otro juego: INSSPACE
        return construir([('llena.gci', gci_sintetico(b'ZZZZ', b'99', b'LLENA', 59))], bloques_utiles=59)
    if tipo == 'g3':              # una partida «G3NJDA» sintética (sin datos del 3): la bonificación de fn_8008EF94
        return construir([('g3.gci', gci_sintetico(b'G3NJ', b'DA', b'NARUTO3_DATA_sys', 2))])
    if tipo not in IMAGENES:
        raise ValueError(f'imagen: «{tipo}» no existe ({", ".join(IMAGENES)})')
    if desde is None:
        raise ValueError(f'{tipo}: hace falta --desde (una imagen con la partida guardada por el juego)')
    with open(desde, 'rb') as f:
        img = bytearray(f.read())
    base = partida_en(img) * BLOQUE
    if tipo == 'partida_mala':   # un byte de los datos: la suma propia no casa («セーブデータが壊れています»)
        img[base + BLOQUE + 0x100] ^= 0x01
    elif tipo == 'depuracion':   # los 16 primeros bytes de los datos = la clave negada: nivel de depuración 1 (fn_8001B5C8)
        if dol is None:
            raise ValueError('depuracion: hace falta --dol (main.dol o la ISO: la clave se lee de ahí)')
        rd = dol_de(dol)
        k = rd(struct.unpack('>I', rd(DOL_CLAVE, 4))[0], 16)
        img[base + BLOQUE:base + BLOQUE + 16] = bytes((~b) & 0xFF for b in k)
        struct.pack_into('>I', img, base + 0x3FFC, sum(img[base:base + 0x3FFC]) & 0xFFFFFFFF)
    return img


def opciones_formato(a):
    fid = bytes.fromhex(a.flashid) if a.flashid else REF_FLASHID
    if len(fid) != 12:
        raise SystemExit('tarjeta.py: --flashid son 12 bytes (24 cifras hexadecimales)')
    return dict(bloques_utiles=a.bloques, encode=ANSI if a.ansi else SJIS, flashid=fid, hora=a.hora)


def main(argv=None):
    ap = argparse.ArgumentParser(description='tarjeta de memoria de la GameCube: imagen de referencia, carpeta GCI, listar y comprobar')
    sub = ap.add_subparsers(dest='orden', required=True)
    for nom in ('ref', 'crear-ref', 'construir'):
        p = sub.add_parser(nom)
        if nom == 'construir':
            p.add_argument('carpeta')
        p.add_argument('salida')
        p.add_argument('--bloques', type=int, default=2043, choices=sorted(BLOQUES_UTILES))
        p.add_argument('--ansi', action='store_true', help='codificación ANSI (el juego japonés la ve como ENCODING)')
        p.add_argument('--flashid', help='12 bytes en hexadecimal (por defecto «SCON4 REF 01»)')
        p.add_argument('--hora', type=int, default=REF_HORA, help='OSTime de formateo (ticks de 40,5 MHz desde el 01/01/2000)')
    for nom in ('listar', 'comprobar'):
        sub.add_parser(nom).add_argument('ruta')
    # RKO (17/11/26 14:38) — T8.7 (B): exportar, importar, convertir e imagen
    p = sub.add_parser('exportar')
    p.add_argument('origen')
    p.add_argument('destino')
    p.add_argument('--fichero')
    g = p.add_mutually_exclusive_group()
    g.add_argument('--hora', type=int, help='segundos desde el 01/01/2000 para el DEntry (por defecto, la hora local del host)')
    g.add_argument('--hora-original', action='store_true')
    p = sub.add_parser('importar')
    p.add_argument('destino')
    p.add_argument('gci', nargs='+')
    p = sub.add_parser('convertir')
    p.add_argument('gci')
    p.add_argument('iso')
    p.add_argument('salida')
    p = sub.add_parser('imagen')
    p.add_argument('tipo', choices=IMAGENES)
    p.add_argument('salida')
    p.add_argument('--desde')
    p.add_argument('--dol')
    a = ap.parse_args(argv)
    try:
        if a.orden in ('ref', 'crear-ref', 'construir'):
            fmt = opciones_formato(a)
            img = formatear(**fmt) if a.orden != 'construir' else construir(gci_de_carpeta(a.carpeta), **fmt)
            with open(a.salida, 'wb') as f:
                f.write(img)
            return 0
        if a.orden == 'exportar':
            hora = None if a.hora_original else (a.hora if a.hora is not None else hora_host())
            fich = exportar(a.origen, a.fichero, hora)
            os.makedirs(a.destino, exist_ok=True)
            for nom, d in fich:
                escribir_atomico(os.path.join(a.destino, nom), d)
                print(nom)
            return 0
        if a.orden == 'importar':
            gcis = []
            for g in a.gci:
                with open(g, 'rb') as f:
                    gcis.append(f.read())
            if os.path.isdir(a.destino):
                for d in gcis:
                    print(importar_carpeta(a.destino, d))
                return 0
            with open(a.destino, 'rb') as f:
                img = f.read()
            for d in gcis:
                img = importar(img, d)
            escribir_atomico(a.destino, bytes(img))
            return 0
        if a.orden == 'convertir':
            with open(a.gci, 'rb') as f:
                d = convertir(f.read(), a.iso)
            sal = os.path.join(a.salida, nombre_gci(d[:0x40])) if os.path.isdir(a.salida) else a.salida
            escribir_atomico(sal, d)
            print(sal)
            return 0
        if a.orden == 'imagen':
            img = imagen(a.tipo, a.desde, a.dol)
            with open(a.salida, 'wb') as f:
                f.write(img)
            return 0
        if os.path.isdir(a.ruta):
            info, err = analizar_carpeta(a.ruta)
        else:
            with open(a.ruta, 'rb') as f:
                info, err = analizar(f.read())
    except (OSError, ValueError) as e:
        print(f'tarjeta.py: {e}', file=sys.stderr)
        return 2
    mostrar(info, err, a.ruta)
    return 1 if (a.orden == 'comprobar' and err) else 0


if __name__ == '__main__':
    sys.exit(main())
