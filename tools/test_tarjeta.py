#!/usr/bin/env python3
# RKO (15/11/26 14:28) — T8.4 (B): pruebas de tools/tarjeta.py sin datos del juego ni tarjetas del usuario: solo imágenes y .gci sintéticos
# en una carpeta fija que se sobrescribe (argumento 2, o build/test_tarjeta/ del repo; no se borra nada).
#   - la serie (LCG del SDK) y su inverso, con horas negativas y grandes; la suma de 16 bits (0xFFFF → 0);
#   - la ref de 2043 bloques y las de 59/251/1019 y ANSI, sin errores; su flashID, libres y códigos;
#   - una carpeta GCI (una partida de G4NJDA con su suma propia, una «GNT3» y otra de otro juego) → imagen sin errores, en orden de
#     nombre, cadenas de la FAT; la suma propia mal, la cabecera, el directorio y la FAT dañados, bloques cruzados: todo detectado;
#     repetidos y «no cabe»: error;
#   - con el binario del port (argumento 1: test_tarjeta), su imagen ref y la de la carpeta GCI son IGUALES byte a byte a las de Python.
# Uso: test_tarjeta.py [--core SCON4_CORE] [TEST_TARJETA] [CARPETA]
# RKO (17/11/26 14:45) — T8.7 (B): con --core, `scon4-core tarjeta …` frente a tools/tarjeta.py BYTE A BYTE: crear-ref, listar (.raw y carpeta),
#   exportar (de una .raw y de una carpeta, con --hora fija, --hora-original y la del host), importar (a una .raw como el SDK, también dando la
#   vuelta al final de la FAT, y a una carpeta), los errores (repetido, no cabe, .gci corto) y la ida y vuelta .raw → .gci → .raw; y, con las
#   dos ISO en orig/, convertir G4NJDA ↔ SCON4 (C = Python; el bloque 0 = el de la versión de destino; una partida dañada o de la misma
#   versión, error). Las imágenes de error de los escenarios (`tarjeta.py imagen`) frente a las de T8.6, si están en build/t86.
import os
import struct
import subprocess
import sys
import unittest

AQUI = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, AQUI)
import tarjeta as T  # noqa: E402

BIN = None
DIR = os.path.join(AQUI, '..', 'build', 'test_tarjeta')


def gci(juego, compania, nombre, bloques, relleno, suma_juego=False):
    ent = bytearray(b'\xff' * 0x40)
    ent[0:4], ent[4:6], ent[7] = juego, compania, 1
    ent[8:40] = nombre.ljust(32, b'\0')
    struct.pack_into('>IIHHBBHH', ent, 0x28, 123456, 0, 0, 0, 4, 0, 0xFFFF, bloques)
    struct.pack_into('>I', ent, 0x3C, 0)
    datos = bytearray((relleno + i) & 0xFF for i in range(bloques * T.BLOQUE))
    if suma_juego:
        struct.pack_into('>I', datos, 0x3FFC, sum(datos[:0x3FFC]) & 0xFFFFFFFF)
    return bytes(ent) + bytes(datos)


def escribir(ruta, datos):
    os.makedirs(os.path.dirname(ruta), exist_ok=True)
    with open(ruta, 'wb') as f:
        f.write(datos)


class Formato(unittest.TestCase):
    def test_serie(self):
        for hora in (0, 1, -1, 0x7FFFFFFFFFFFFFFF, -0x8000000000000000, 40500000 * 86400 * 365 * 26):
            for fid in (bytes(12), T.REF_FLASHID, bytes(range(200, 212))):
                cab = T.cabecera(128, T.SJIS, fid, hora)
                self.assertEqual(T.flashid_de(cab), fid)
                self.assertEqual(struct.unpack_from('>q', cab, 12)[0], hora)

    def test_suma(self):
        self.assertEqual(T.suma16(b'\x00\x00'), (0, 0))       # ~0 = 0xFFFF → 0
        self.assertEqual(T.suma16(b'\xff\xff'), (0, 0))       # 0xFFFF → 0
        self.assertEqual(T.suma16(b'\x00\x01\x00\x02'), (3, 0xFFFE + 0xFFFD - 0x10000))

    def test_ref(self):
        img = T.formatear()
        self.assertEqual(len(img), 16 * 1024 * 1024)
        info, err = T.analizar(img)
        self.assertEqual(err, [])
        self.assertEqual((info['bloques'], info['megabits'], info['encode'], info['libres'], info['ultimo']), (2043, 128, 1, 2043, 4))
        self.assertEqual(bytes.fromhex(info['flashid']), T.REF_FLASHID)
        self.assertEqual(info['dtv'], 2)
        self.assertEqual(info['codigos'], (0, 1, 0, 1))
        self.assertEqual(info['ficheros'], [])
        self.assertEqual(set(img[5 * T.BLOQUE:]), {0xFF})
        self.assertEqual(set(img[0x200:T.BLOQUE]), {0xFF})
        for b in (59, 251, 1019):
            i, e = T.analizar(T.formatear(b, encode=T.ANSI))
            self.assertEqual(e, [])
            self.assertEqual((i['bloques'], i['encode'], i['libres']), (b, T.ANSI, b))

    def test_danos(self):
        img = T.formatear(251)
        for off, que in ((0x30, 'cabecera: suma'), (T.BLOQUE + 5, 'directorio 0'), (4 * T.BLOQUE + 0x40, 'FAT 1')):
            m = bytearray(img)
            m[off] ^= 1
            _, err = T.analizar(m)
            self.assertTrue(any(que in e for e in err), (que, err))
        m = bytearray(img)
        struct.pack_into('>H', m, 0x22, 64)
        struct.pack_into('>HH', m, 0x1FC, *T.suma16(m[:0x1FC]))
        self.assertTrue(any('tamaño' in e for e in T.analizar(m)[1]))


class Carpeta(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.dir = os.path.join(DIR, 'gci')
        cls.fich = {
            'DA-G4NJ-NARUTO4_DATA_sys.gci': gci(b'G4NJ', b'DA', b'NARUTO4_DATA_sys', 2, 3, suma_juego=True),
            'DA-G3NJ-sintetica.gci': gci(b'G3NJ', b'DA', b'NARUTO3_DATA_sys', 1, 9),
            'ZZ-GXXE-otro.gci': gci(b'GXXE', b'01', b'otro juego', 3, 77),
        }
        for n, d in cls.fich.items():
            escribir(os.path.join(cls.dir, n), d)
        escribir(os.path.join(cls.dir, 'leeme.txt'), b'no es un gci\n')

    def test_construir(self):
        img = T.construir(T.gci_de_carpeta(self.dir))
        info, err = T.analizar(img)
        self.assertEqual(err, [])
        nombres = [f['nombre'] for f in info['ficheros']]
        self.assertEqual(nombres, ['NARUTO3_DATA_sys', 'NARUTO4_DATA_sys', 'otro juego'])   # orden de los nombres de fichero
        self.assertEqual([(f['inicio'], f['bloques']) for f in info['ficheros']], [(5, 1), (6, 2), (8, 3)])
        self.assertEqual((info['libres'], info['ultimo']), (2043 - 6, 10))
        self.assertEqual([f['suma_juego'] for f in info['ficheros']], [None, True, None])
        d = self.fich['DA-G4NJ-NARUTO4_DATA_sys.gci']
        self.assertEqual(img[6 * T.BLOQUE:8 * T.BLOQUE], d[0x40:])
        _, err = T.analizar_carpeta(self.dir)
        self.assertEqual(err, [])

    def test_errores(self):
        img = bytearray(T.construir(T.gci_de_carpeta(self.dir)))
        m = bytearray(img)
        m[6 * T.BLOQUE + 100] ^= 0xFF                      # la partida, sin tocar su suma
        self.assertTrue(any('suma propia' in e for e in T.analizar(m)[1]))
        m = bytearray(img)                                 # dos ficheros en el mismo bloque (en las dos copias del directorio)
        for i in range(2):
            b = (1 + i) * T.BLOQUE
            struct.pack_into('>H', m, b + 0x40 * 2 + 0x36, 6)
            struct.pack_into('>HH', m, b + 0x1FFC, *T.suma16(m[b:b + 0x1FFC]))
        self.assertTrue(any('ya es de' in e for e in T.analizar(m)[1]))
        dup = [('a.gci', self.fich['ZZ-GXXE-otro.gci']), ('b.gci', self.fich['ZZ-GXXE-otro.gci'])]
        self.assertRaises(ValueError, T.construir, dup)
        grande = [('g.gci', gci(b'GXXE', b'01', b'grande', 60, 0))]
        self.assertRaises(ValueError, T.construir, grande, bloques_utiles=59)
        mal = os.path.join(DIR, 'gci_mal')
        escribir(os.path.join(mal, 'corto.gci'), self.fich['ZZ-GXXE-otro.gci'][:-1])
        _, err = T.analizar_carpeta(mal)
        self.assertTrue(err)

    def test_cli(self):
        r = os.path.join(DIR, 'ref.raw')
        self.assertEqual(T.main(['ref', r, '--bloques', '59']), 0)
        self.assertEqual(os.path.getsize(r), 512 * 1024)
        with open(os.devnull, 'w') as nul:
            sys.stdout, viejo = nul, sys.stdout
            try:
                self.assertEqual(T.main(['comprobar', r]), 0)
                with open(r, 'r+b') as f:
                    f.seek(0x40)
                    f.write(b'\0')
                self.assertEqual(T.main(['comprobar', r]), 1)
                self.assertEqual(T.main(['comprobar', self.dir]), 0)
                self.assertEqual(T.main(['comprobar', os.path.join(DIR, 'no_existe.raw')]), 2)
            finally:
                sys.stdout = viejo


@unittest.skipUnless(BIN or (len(sys.argv) > 1), 'sin el binario test_tarjeta del port')
class Port(unittest.TestCase):
    def volcar(self, *args):
        out = os.path.join(DIR, 'port_' + args[0] + '.raw')
        subprocess.run([BIN, '--volcar', *args, out], check=True)
        with open(out, 'rb') as f:
            return f.read()

    def test_ref_igual(self):
        self.assertEqual(self.volcar('ref'), bytes(T.formatear()))

    def test_gci_igual(self):
        Carpeta.setUpClass()
        self.assertEqual(self.volcar('gci', Carpeta.dir), bytes(T.construir(T.gci_de_carpeta(Carpeta.dir))))


# ------------------------------------------------------------------------------------------------ T8.7 (B): la herramienta ----
CORE = None
REPO = os.path.normpath(os.path.join(AQUI, '..'))
ISOS = {v: os.path.join(REPO, 'orig', v, v + '.iso') for v in ('G4NJDA', 'SG4JDA')}


def core(*args, rc=0):
    r = subprocess.run([CORE, 'tarjeta', *args], capture_output=True)
    if rc is not None and r.returncode != rc:
        raise AssertionError(f'scon4-core tarjeta {" ".join(args)}: rc={r.returncode} (esperado {rc})\n{r.stderr.decode(errors="replace")}')
    return r


def leer(ruta):
    with open(ruta, 'rb') as f:
        return f.read()


def py_listar(ruta):
    import io
    sys.stdout, viejo = io.StringIO(), sys.stdout
    try:
        T.main(['listar', ruta])
        return sys.stdout.getvalue()
    finally:
        sys.stdout = viejo


def partida(juego=b'G4NJ', nombre=b'NARUTO4_DATA_sys', relleno=11):
    return gci(juego, b'DA', nombre, 2, relleno, suma_juego=True)


class Herramienta(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        if not CORE:
            raise unittest.SkipTest('sin --core (scon4-core)')
        cls.d = os.path.join(DIR, 'herr')
        cls.fich = {
            'DA-G4NJ-NARUTO4_DATA_sys.gci': partida(),
            'DA-G3NJ-NARUTO3_DATA_sys.gci': gci(b'G3NJ', b'DA', b'NARUTO3_DATA_sys', 1, 9),
            '01-GXXE-otro__juego.gci': gci(b'GXXE', b'01', b'otro__juego', 3, 77),
        }
        cls.carpeta = os.path.join(cls.d, 'carpeta')
        for n, d in cls.fich.items():
            escribir(os.path.join(cls.carpeta, n), d)
        cls.raw = os.path.join(cls.d, 'con_ficheros.raw')
        escribir(cls.raw, bytes(T.construir(T.gci_de_carpeta(cls.carpeta), bloques_utiles=251)))

    def ruta(self, *p):
        r = os.path.join(self.d, *p)
        os.makedirs(os.path.dirname(r), exist_ok=True)
        return r

    def test_crear_ref(self):
        for extra, fmt in (([], {}), (['--bloques', '59'], dict(bloques_utiles=59)), (['--bloques', '251', '--ansi'], dict(bloques_utiles=251, encode=T.ANSI))):
            r = self.ruta('ref_c.raw')
            core('crear-ref', r, *extra)
            self.assertEqual(leer(r), bytes(T.formatear(**fmt)), extra)
        core('crear-ref', self.ruta('x.raw'), '--bloques', '60', rc=2)

    def test_listar(self):
        r = self.ruta('ref59.raw')
        escribir(r, bytes(T.formatear(59)))
        for ruta in (r, self.raw, self.carpeta):
            self.assertEqual(core('listar', ruta).stdout.decode(), py_listar(ruta), ruta)
        m = bytearray(leer(self.raw))
        m[0x30] ^= 1
        escribir(self.ruta('rota.raw'), m)
        self.assertIn('ERROR', core('listar', self.ruta('rota.raw'), rc=1).stdout.decode())

    def test_nombres(self):
        self.assertEqual(T.nombre_gci(partida()[:0x40]), 'DA-G4NJ-NARUTO4_DATA_sys.gci')
        self.assertEqual(T.nombre_gci(gci(b'GXXE', b'01', b'a/b:c__d\x81', 1, 0)[:0x40]), '01-GXXE-a__2f__b__3a__c__5f____5f__d__81__.gci')
        out = core('exportar', self.raw, self.ruta('nombres'), '--hora-original').stdout.decode().split()
        self.assertEqual(out, [n for n, _ in T.exportar(self.raw, hora=None)])
        self.assertIn('01-GXXE-otro__5f____5f__juego.gci', out)

    def test_exportar(self):
        for origen in (self.raw, self.carpeta):
            for opc, hora in ((['--hora', '123456789'], 123456789), (['--hora-original'], None)):
                dest = self.ruta('exp', os.path.basename(origen) + str(hora))
                core('exportar', origen, dest, *opc)
                py = T.exportar(origen, hora=hora)
                self.assertEqual(sorted(os.listdir(dest)), sorted(n for n, _ in py))
                for n, d in py:
                    self.assertEqual(leer(os.path.join(dest, n)), d, (origen, opc, n))
        dest = self.ruta('exp', 'uno')
        self.assertEqual(core('exportar', self.raw, dest, '--fichero', 'NARUTO4_DATA_sys').stdout.decode().split(), ['DA-G4NJ-NARUTO4_DATA_sys.gci'])
        core('exportar', self.raw, dest, '--fichero', 'no_existe', rc=1)
        # la hora del host (decisión 14): la local, en segundos desde 2000; solo en el DEntry (+0x28); lo demás, igual
        antes = T.hora_host()
        core('exportar', self.raw, dest, '--fichero', 'NARUTO4_DATA_sys')
        despues = T.hora_host()
        d = leer(os.path.join(dest, 'DA-G4NJ-NARUTO4_DATA_sys.gci'))
        self.assertTrue(antes <= struct.unpack_from('>I', d, 0x28)[0] <= despues)
        orig = dict(T.exportar(self.raw, hora=None))['DA-G4NJ-NARUTO4_DATA_sys.gci']
        self.assertEqual(d[:0x28] + d[0x2C:], orig[:0x28] + orig[0x2C:])

    def test_importar_raw(self):
        r = self.ruta('imp.raw')
        base = bytes(T.formatear(251))
        escribir(r, base)
        nombres = sorted(self.fich)
        rutas = [os.path.join(self.carpeta, n) for n in nombres]
        core('importar', r, *rutas)
        py = base
        for n in nombres:
            py = T.importar(py, self.fich[n])
        self.assertEqual(leer(r), bytes(py))
        info, err = T.analizar(leer(r))
        self.assertEqual(err, [])
        self.assertEqual(info['codigos'], (4, 3, 4, 3))     # cada alta, en la copia no vigente con el checkCode de la vigente + 1: (0,1) → (2,1) → (2,3) → (4,3)
        core('importar', r, rutas[0], rc=1)                  # repetido (EXIST)
        self.assertEqual(leer(r), bytes(py))                 # y la imagen no cambia
        grande = self.ruta('grande.gci')
        escribir(grande, gci(b'GXXE', b'01', b'grande', 300, 1))
        core('importar', r, grande, rc=1)                    # INSSPACE
        corto = self.ruta('corto.gci')
        escribir(corto, partida()[:-1])
        core('importar', r, corto, rc=1)

    def test_importar_vuelta(self):
        """__CARDAllocBlock da la vuelta al final de la FAT: lastSlot cerca del final de una de 59 bloques"""
        img = bytearray(T.formatear(59))
        total = len(img) // T.BLOQUE
        for i in range(2):
            f = (3 + i) * T.BLOQUE
            struct.pack_into('>H', img, f + 8, total - 2)
            T.poner_suma_fat(memoryview(img)[f:f + T.BLOQUE])
        r = self.ruta('vuelta.raw')
        escribir(r, bytes(img))
        g = self.ruta('tres.gci')
        escribir(g, gci(b'GXXE', b'01', b'tres', 3, 5))
        core('importar', r, g)
        py = T.importar(bytes(img), leer(g))
        self.assertEqual(leer(r), bytes(py))
        info, err = T.analizar(bytes(py))
        self.assertEqual(err, [])
        self.assertEqual((info['ficheros'][0]['inicio'], info['ultimo']), (total - 1, 6))

    def test_importar_carpeta(self):
        dest = self.ruta('impc', 'x')
        os.makedirs(dest, exist_ok=True)
        dpy = self.ruta('impc', 'py')
        os.makedirs(dpy, exist_ok=True)
        for d in (dest, dpy):     # lo de una pasada anterior se aparta (se sobrescribe un único «descarte»; no se borra nada a mano)
            for n in os.listdir(d):
                os.replace(os.path.join(d, n), self.ruta('impc', 'descarte'))
        for n in sorted(self.fich):
            core('importar', dest, os.path.join(self.carpeta, n))
            T.importar_carpeta(dpy, self.fich[n])
        self.assertEqual(sorted(os.listdir(dest)), sorted(os.listdir(dpy)))
        for n in os.listdir(dpy):
            self.assertEqual(leer(os.path.join(dest, n)), leer(os.path.join(dpy, n)))
        core('importar', dest, os.path.join(self.carpeta, sorted(self.fich)[0]), rc=1)

    def test_ida_y_vuelta(self):
        """.raw → .gci (exportar) → .raw (importar en la ref): los mismos ficheros, con sus bytes"""
        dest = self.ruta('vuelta_gci')
        core('exportar', self.raw, dest, '--hora-original')
        r = self.ruta('vuelta2.raw')
        escribir(r, bytes(T.formatear(251)))
        core('importar', r, *[os.path.join(dest, n) for n, _ in T.exportar(self.raw)])
        a = [(e[:0x36] + e[0x38:], d) for e, d in T.ficheros_imagen(leer(self.raw))]
        b = [(e[:0x36] + e[0x38:], d) for e, d in T.ficheros_imagen(leer(r))]
        self.assertEqual(a, b)

    @unittest.skipUnless(all(os.path.exists(p) for p in ISOS.values()), 'sin las dos ISO en orig/')
    def test_convertir(self):
        g4 = self.ruta('conv', 'DA-G4NJ-NARUTO4_DATA_sys.gci')
        escribir(g4, partida())
        sal = self.ruta('conv', 'sg4')
        os.makedirs(sal, exist_ok=True)
        core('convertir', g4, ISOS['SG4JDA'], sal)
        c = leer(os.path.join(sal, 'DA-SG4J-SNARUTO4_DATA_sys.gci'))
        py = T.convertir(partida(), ISOS['SG4JDA'])
        self.assertEqual(c, py)
        self.assertEqual(c[:0x40][8:8 + 18], b'SNARUTO4_DATA_sys\0')
        self.assertEqual(c[0x40:0x40 + T.BLOQUE], T.version_de_iso(ISOS['SG4JDA'])[3])
        self.assertEqual(c[0x40 + T.BLOQUE:-4], partida()[0x40 + T.BLOQUE:-4])   # los datos, tal cual
        self.assertTrue(T.suma_juego(c[0x40:]))
        de_vuelta = self.ruta('conv', 'vuelta.gci')
        core('convertir', os.path.join(sal, 'DA-SG4J-SNARUTO4_DATA_sys.gci'), ISOS['G4NJDA'], de_vuelta)
        self.assertEqual(leer(de_vuelta), T.convertir(py, ISOS['G4NJDA']))
        self.assertEqual(leer(de_vuelta)[0x40 + T.BLOQUE:-4], partida()[0x40 + T.BLOQUE:-4])
        core('convertir', g4, ISOS['G4NJDA'], self.ruta('conv', 'igual.gci'), rc=1)     # ya es de esa versión
        mala = bytearray(partida())
        mala[0x3000] ^= 1
        escribir(self.ruta('conv', 'mala.gci'), mala)
        core('convertir', self.ruta('conv', 'mala.gci'), ISOS['SG4JDA'], self.ruta('conv', 'm.gci'), rc=1)
        core('convertir', os.path.join(self.carpeta, '01-GXXE-otro__juego.gci'), ISOS['SG4JDA'], self.ruta('conv', 'o.gci'), rc=1)
        # el bloque 0 frente al que escribió el juego en T8.6 (si está esa imagen)
        for v, iso in (('g4', 'G4NJDA'), ('sg4', 'SG4JDA')):
            img = os.path.join(REPO, 'build', 't86', 'c', 'ref', f'tarjeta_{v}_guardar_cargar.img')
            if os.path.exists(img):
                (ent, d), = [x for x in T.ficheros_imagen(leer(img)) if x[0][:4] in (b'G4NJ', b'SG4J')]
                self.assertEqual(d[:T.BLOQUE], T.version_de_iso(ISOS[iso])[3], v)


class Imagenes(unittest.TestCase):
    """las imágenes de error de los escenarios, iguales byte a byte a las de T8.6 (si están: build/t86/c/img y build/t86/r/img)"""
    def test_iguales_a_t86(self):
        c, r = os.path.join(REPO, 'build', 't86', 'c'), os.path.join(REPO, 'build', 't86', 'r', 'img')
        if not os.path.isdir(os.path.join(c, 'img')):
            self.skipTest('sin build/t86/c/img')
        for t in ('ansi', 'rota', 'llena', 'g3'):
            self.assertEqual(bytes(T.imagen(t)), leer(os.path.join(c, 'img', t + '.raw')), t)
        for v, iso in (('g4', 'G4NJDA'), ('sg4', 'SG4JDA')):
            desde = os.path.join(c, 'ref', f'tarjeta_{v}_guardar_cargar.img')
            if not os.path.exists(desde):
                continue
            for t in ('partida', 'partida_mala'):
                self.assertEqual(bytes(T.imagen(t, desde)), leer(os.path.join(c, 'img', f'{t}_{v}.raw')), (t, v))
            if os.path.exists(ISOS[iso]) and os.path.exists(os.path.join(r, f'depuracion_{v}.raw')):
                self.assertEqual(bytes(T.imagen('depuracion', desde, ISOS[iso])), leer(os.path.join(r, f'depuracion_{v}.raw')), v)


if __name__ == '__main__':
    if len(sys.argv) > 2 and sys.argv[1] == '--core':
        CORE = sys.argv.pop(2)
        sys.argv.pop(1)
    if len(sys.argv) > 1:
        BIN = sys.argv.pop(1)
    if len(sys.argv) > 1:
        DIR = sys.argv.pop(1)
    unittest.main(verbosity=1)
