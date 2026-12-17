#!/usr/bin/env python3
# RKO (07/11/26 08:11) — T7.19 (A): pruebas de tools/verify/lockstep.py SIN datos del juego: una referencia y una pasada sintéticas (SCON4_PAD_LOG,
# SCON4_GXFIFO_LOG, rc, PAD-ESCENA y UNIMPL inventados) en una carpeta fija que se sobrescribe en cada pasada (SCON4_TEST_LOCKSTEP_DIR;
# por defecto build/test_lockstep/ del repo; no se borra nada). Casos: todo igual (0); sin0 con un byte de más en la cabecera; una
# columna 6 distinta en «sin»; la 8.ª distinta en «ven»; una copia de la FIFO distinta en «nulo»; un error de gxdec; rc distinto; una
# variante que falta (1 en todos, con el primer frame distinto); una caída con la última fila a medias (0).
# Uso: test_lockstep.py   (sale con 0 si todo va bien; < 1 s)
import io
import os
import sys
import unittest
from contextlib import redirect_stdout

AQUI = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, AQUI)
import lockstep  # noqa: E402

DIR = os.environ.get('SCON4_TEST_LOCKSTEP_DIR', os.path.join(AQUI, '..', '..', 'build', 'test_lockstep'))
CAB7 = '# RKO — SCON4_PAD_LOG: frame qcount fila(R=reproducida) escena botones(palabra 0) hash(.data..bss) hash(montón; - = no calculado)\n'
CAB8 = CAB7[:-1] + ' fifo(FNV-1a 64 de los bytes de la FIFO de GX desde la fila anterior)\n'
NF = 50


def fila(f, c6=None, c8=None):
    return f'{f} 1 R 6 00000000 {c6 or "%08x" % (f * 2654435761 & 0xFFFFFFFF)} {"%08x" % (f * 40503)}' + \
        (f' {c8}' if c8 else '') + '\n'


def fifo8(f):
    return '%016x' % ((f * 0x9E3779B97F4A7C15) & (2**64 - 1))


def escribir(p, txt):
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, 'w') as f:
        f.write(txt)


def montar(caso, variantes=('sin0', 'sin', 'nulo', 'ven'), cambio=None):
    """REF y SAL del caso; cambio(variante, extensión, texto) → texto"""
    base = os.path.join(DIR, caso)
    ref, sal = os.path.join(base, 'ref'), os.path.join(base, 'sal')
    cambio = cambio or (lambda v, e, t: t)
    escribir(os.path.join(ref, 'lote.out'), 'esc1 real rc=4 11s stubs=1 últ=PAD-ESCENA f=40\n')
    r = os.path.join(ref, 'esc', 'esc1', 'real')
    escribir(r + '.frames', CAB7 + ''.join(fila(f) for f in range(1, NF + 1)))
    escribir(r + '.log', 'PAD-ESCENA f=1 escena=0\nPAD-ESCENA f=40 escena=6\n')
    escribir(r + '.unimpl.tsv', 'direccion\tnombre\tllamadas\n0x80001000\tfoo\t3\n')
    escribir(os.path.join(sal, 'lista.txt'), 'esc1 50\n')
    for v in variantes:
        b = os.path.join(sal, 'esc', 'esc1', v)
        if v == 'sin0':
            fr = CAB7 + ''.join(fila(f) for f in range(1, NF + 1))
        else:
            fr = CAB8 + ''.join(fila(f, c8=fifo8(f)) for f in range(1, NF + 1))
            fi = '# cabecera\n# inicio 100 0123456789abcdef\n' + ''.join(f'{k} 2000 {fifo8(k + 7)} {k + 2} 6 10 20 30 ok\n'
                                                                       for k in range(NF - 2))
            escribir(b + '.fifo', cambio(v, 'fifo', fi))
        escribir(b + '.frames', cambio(v, 'frames', fr))
        escribir(b + '.rc', cambio(v, 'rc', '4\n'))
        escribir(b + '.log', cambio(v, 'log', 'scon4: algo\nPAD-ESCENA f=1 escena=0\nPAD-ESCENA f=40 escena=6\n'))
        escribir(b + '.unimpl.tsv', cambio(v, 'unimpl', 'direccion\tnombre\tllamadas\n0x80001000\tfoo\t3\n'))
    return ref, sal


def correr(ref, sal, variantes='sin0,sin,nulo,ven', extra=()):
    sys.argv = ['lockstep.py', '--sal', sal, '--ref', ref, '--variantes', variantes, '--tsv', os.path.join(sal, 'lockstep.tsv'),
                *extra]
    o = io.StringIO()
    with redirect_stdout(o):
        rc = lockstep.main()
    return rc, o.getvalue(), open(os.path.join(sal, 'lockstep.tsv')).read()


def sustituir_linea(t, f, nueva):
    return ''.join(nueva if l.startswith(f'{f} ') else l for l in t.splitlines(True))


class Pruebas(unittest.TestCase):
    def test_igual(self):
        rc, out, tsv = correr(*montar('igual'))
        self.assertEqual(rc, 0, out)
        self.assertIn('1 IGUAL, 0 DISTINTO', out)
        self.assertIn('sin0 1/1', out)
        self.assertIn('\tIGUAL\t', tsv)

    def test_sin0_cabecera(self):
        rc, out, _ = correr(*montar('sin0', cambio=lambda v, e, t: t.replace('calculado)', 'calculado) fifo') if v == 'sin0' and e == 'frames' else t))
        self.assertEqual(rc, 1)
        self.assertIn('sin0: bytes≠ desde la cabecera', out)

    def test_columna6(self):
        rc, out, _ = correr(*montar('c6', cambio=lambda v, e, t: sustituir_linea(t, 17, fila(17, c6='deadbeef', c8=fifo8(17)))
                                   if v == 'sin' and e == 'frames' else t))
        self.assertEqual(rc, 1)
        self.assertIn('col. 6≠ desde f17', out)
        self.assertIn('f17 (sin: col. 1-7)', out)

    def test_columna8(self):
        rc, out, _ = correr(*montar('c8', cambio=lambda v, e, t: sustituir_linea(t, 23, fila(23, c8='0' * 16))
                                   if v == 'ven' and e == 'frames' else t))
        self.assertEqual(rc, 1)
        self.assertIn('ven≠sin desde f23', out)
        self.assertIn('f23 (col. 8 ven)', out)

    def test_fifo_copia(self):
        rc, out, _ = correr(*montar('copia', cambio=lambda v, e, t: t.replace(f'9 2000 {fifo8(16)}', '9 2004 ffffffffffffffff')
                                    if v == 'nulo' and e == 'fifo' else t))
        self.assertEqual(rc, 1)
        self.assertIn('nulo: 1 copias con otro hash desde la 9', out)
        self.assertIn('f11 (FIFO nulo copia 9)', out)

    def test_gxdec(self):
        rc, out, _ = correr(*montar('gxdec', cambio=lambda v, e, t: t.replace('5 2000', '5 2000 error=-1,opcode') if v == 'ven' and e == 'fifo' else t))
        self.assertEqual(rc, 1)
        self.assertIn('con error en ven', out)

    def test_unimpl_portadas(self):
        # RKO (14/11/26 10:23) — T8.1 (orq): un stub de la referencia que ya tiene C desaparece del informe de UNIMPL de la pasada: sin la
        # opción, DISTINTO («otro UNIMPL»); con --unimpl-portadas, IGUAL; y un stub que cambia de llamadas sigue contando
        sin_foo = lambda v, e, t: 'direccion\tnombre\tllamadas\n' if e == 'unimpl' else t
        rc, out, _ = correr(*montar('portadas', cambio=sin_foo))
        self.assertEqual(rc, 1)
        self.assertIn('otro UNIMPL', out)
        rc, out, _ = correr(*montar('portadas', cambio=sin_foo), extra=('--unimpl-portadas', 'bar,foo'))
        self.assertEqual(rc, 0, out)
        otro = lambda v, e, t: t.replace('foo\t3', 'foo\t4') if e == 'unimpl' else t
        rc, out, _ = correr(*montar('portadas2', cambio=otro), extra=('--unimpl-portadas', 'bar'))
        self.assertEqual(rc, 1)

    def test_rc(self):
        rc, out, _ = correr(*montar('rc', cambio=lambda v, e, t: '137\n' if v == 'nulo' and e == 'rc' else t))
        self.assertEqual(rc, 1)
        self.assertIn('rc 137/4', out)

    def test_caida(self):
        # el port cae (rc 139 en todas y en la referencia) con la última fila a medias, cortada en otro sitio en cada variante
        def c(v, e, t):
            if e == 'rc':
                return '139\n'
            if e == 'frames':
                return t + ('50' if v == 'sin0' else '51 1 R 6 0000')
            return t
        ref, sal = montar('caida', cambio=c)
        with open(os.path.join(ref, 'lote.out'), 'w') as f:
            f.write('esc1 real rc=139 11s\n')
        with open(os.path.join(ref, 'esc', 'esc1', 'real.frames'), 'a') as f:
            f.write('50')
        rc, out, _ = correr(ref, sal)
        self.assertEqual(rc, 0, out)

    def test_falta(self):
        rc, out, _ = correr(*montar('falta', variantes=('sin0', 'sin', 'nulo')))
        self.assertEqual(rc, 1)
        self.assertIn('FALTA', out)


# RKO (23/11/26 21:33) — T8.24 (B): la columna del vídeo (SCON4_PAD_VIDEO, la última; lockstep.sh --videos). Referencia sin0 con la columna (8 campos);
# sin/nulo/ven con la FIFO y la del vídeo (9). Igual → 0; la del vídeo distinta en «ven» → 1 con el frame; «sin» sin ella → 1; y una
# referencia SIN la columna sigue pidiendo 8 campos (lo de antes).
CABV = CAB7[:-1] + ' video(fotogramas mostrados/FNV-1a 64 de sus teselas/búferes de AI DMA del vídeo/FNV-1a 64 de sus bytes, desde la fila anterior)\n'
CAB8V = CAB8[:-1] + CABV[len(CAB7) - 1:]


def vcol(f):
    return f'{f % 3}/{(f * 0x9E3779B97F4A7C15) & (2**64 - 1):016x}/{f % 5}/{(f * 0xC2B2AE3D27D4EB4F) & (2**64 - 1):016x}'


def fila_v(f, c8=None, cv=None):
    return fila(f, c8=c8)[:-1] + ' ' + (cv or vcol(f)) + '\n'


def montar_v(caso, cambio=None):
    ref, sal = montar(caso)
    cambio = cambio or (lambda v, t: t)
    escribir(os.path.join(ref, 'esc', 'esc1', 'real.frames'), CABV + ''.join(fila_v(f) for f in range(1, NF + 1)))
    for v in ('sin0', 'sin', 'nulo', 'ven'):
        b = os.path.join(sal, 'esc', 'esc1', v + '.frames')
        fr = (CABV + ''.join(fila_v(f) for f in range(1, NF + 1))) if v == 'sin0' else \
            (CAB8V + ''.join(fila_v(f, c8=fifo8(f)) for f in range(1, NF + 1)))
        escribir(b, cambio(v, fr))
    return ref, sal


class Video(unittest.TestCase):
    def test_igual(self):
        rc, out, _ = correr(*montar_v('v_igual'))
        self.assertEqual(rc, 0, out)
        self.assertIn('sin0 1/1, sin 1/1, nulo 1/1, ven 1/1', out)

    def test_columna_video(self):
        otra = '9/' + '0' * 16 + '/9/' + '1' * 16
        rc, out, _ = correr(*montar_v('v_col', cambio=lambda v, t: sustituir_linea(t, 30, fila_v(30, c8=fifo8(30), cv=otra))
                                      if v == 'ven' else t))
        self.assertEqual(rc, 1)
        self.assertIn('col. vídeo≠ desde f30', out)
        self.assertIn('f30 (ven: col. vídeo)', out)

    def test_sin_columna(self):
        rc, out, _ = correr(*montar_v('v_falta', cambio=lambda v, t: CAB8 + ''.join(fila(f, c8=fifo8(f)) for f in range(1, NF + 1))
                                      if v == 'sin' else t))
        self.assertEqual(rc, 1)
        self.assertIn('sin col. 8 o sin la del vídeo', out)

    def test_ref_sin_video(self):
        # la referencia de siempre (sin la columna) y una pasada que la trae: 9 campos = «sin col. 8», como antes
        ref, sal = montar_v('v_ref7')
        escribir(os.path.join(ref, 'esc', 'esc1', 'real.frames'), CAB7 + ''.join(fila(f) for f in range(1, NF + 1)))
        rc, out, _ = correr(ref, sal, variantes='sin')
        self.assertEqual(rc, 1)
        self.assertIn('sin col. 8', out)



# RKO (14/11/26 09:04) — T8.1 (B): --entorno VAR=VALOR de lockstep.sh (el guion, no lockstep.py): uso, y una ejecución --uno con un
# «scon4-core» falso que vuelca su entorno (pasa por tools/aislar.sh: se salta si no hay systemd-run)
import shutil  # noqa: E402
import subprocess  # noqa: E402

SH = os.path.join(AQUI, 'lockstep.sh')


class Entorno(unittest.TestCase):
    def test_uso(self):
        for mal in (['--entorno', 'malo'], ['--entorno', '=1'], ['--entorno']):
            p = subprocess.run(['bash', SH] + mal, capture_output=True, text=True)
            self.assertEqual(p.returncode, 2, mal)
            self.assertIn('--entorno pide VAR=VALOR', p.stderr)

    @unittest.skipUnless(shutil.which('systemd-run'), 'sin systemd-run (tools/aislar.sh)')
    def test_uno(self):
        base = os.path.join(DIR, 'entorno')
        ref, sal = os.path.join(base, 'ref'), os.path.join(base, 'sal')
        escribir(os.path.join(ref, 'esc', 'esc1', 'real.tsv'), 'tabla\n')
        os.makedirs(os.path.join(sal, 'slots'), exist_ok=True)
        falso = os.path.join(base, 'scon4-core-falso')
        escribir(falso, '#!/bin/sh\nenv | grep -E "^(SCON4_SONIDO|PRUEBA_X|SCON4_PAD_LOG)=" | sort\n')
        os.chmod(falso, 0o755)

        def uno(entorno, extra_env):
            env = dict(os.environ, SAL=sal, REF=ref, SLOTS=os.path.join(sal, 'slots'), BIN_SIN=falso, BIN_VEN=falso,
                       LOCKSTEP_ENTORNO=entorno, **extra_env)
            p = subprocess.run(['bash', SH, '--uno', 'esc1', 'sin0', '5'], env=env, capture_output=True, text=True)
            self.assertEqual(p.returncode, 0, p.stdout + p.stderr)
            with open(os.path.join(sal, 'esc', 'esc1', 'sin0.log')) as f:
                return f.read()

        # sin --entorno: el SCON4_SONIDO de quien llama no se cuela
        log = uno('', {'SCON4_SONIDO': '1'})
        self.assertNotIn('SCON4_SONIDO', log)
        self.assertIn('SCON4_PAD_LOG=', log)
        # con dos --entorno (0x1F entre ellas; el valor con espacios) y EXTRA_ENV: manda --entorno
        log = uno('SCON4_SONIDO=1\x1fPRUEBA_X=a b', {'EXTRA_ENV': 'PRUEBA_X=otra'})
        self.assertIn('SCON4_SONIDO=1\n', log)
        self.assertIn('PRUEBA_X=a b\n', log)
        self.assertNotIn('PRUEBA_X=otra', log)

if __name__ == '__main__':
    unittest.main(verbosity=1)
