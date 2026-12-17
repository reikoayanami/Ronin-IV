#!/usr/bin/env python3
# RKO (12/12/26 07:43) — T10.7 (F10, red local por retardo; ADR 009): la prueba de la red con dos scon4-core sin ventana en el mismo PC
# (127.0.0.1), en Windows. Hace lo mismo que tools/verify/red_dos.sh (de Linux, que pide setarch y el timeout de coreutils): mismo entorno
# por proceso, mismas comparaciones y mismos códigos. Los dos procesos reproducen la tabla de un escenario del lockstep
# (build/ref_t918a/rev): el que crea aporta su puerto 1 y el que se une, su puerto 2, así que la partida combinada es la de la tabla.
# RKO (12/12/26 09:50) — T10.8: como red_dos.sh de T10.8. En red el sonido va siempre encendido, así que la referencia es la «con sonido»
# (build/ref_t918a/sonido, con SDL_AUDIO_DRIVER=dummy), la caché de la huella de la ISO va a la salida (SCON4_RED_HUELLAS) y hay casos (-c):
#   normal    (por defecto) con retardo 0, los dos SCON4_PAD_LOG IGUALES a la referencia con sonido (salvo la columna 3: «N», fila de la red,
#             en vez de «R»); con D > 0, los dos iguales entre sí. Además, los dos logs dicen «mismo estado en el frame».
#   iso       el que crea con G4NJDA y el que se une con SG4JDA: los dos se niegan (código 2, «NO CASA la ISO»).
#   codigo    el que se une con otra huella del código (SCON4_RED_PRUEBA_CODIGO): los dos se niegan (2). Con --forzar (o FORZAR=1 en el
#             entorno, como en red_dos.sh), juegan: los dos iguales y el aviso de --red-forzar en los dos.
#   tarjeta   el que crea con una tarjeta (--tarjeta-gci CARPETA o TARJETA_GCI=CARPETA: una COPIA en la salida, que no tiene que cambiar;
#             sin ella, SCON4_TARJETA=ref) y el que se une sin nada: los dos con la misma clave (fnv=…).
#   desinc    el que se une altera su hash del primer frame (SCON4_RED_PRUEBA_DESINCRONIA=1): «DESINCRONÍA» y código 5 en al menos uno; el
#             otro, 5 o 3.
# Uso: red_dos_win.py [-d D] [-c CASO] [--perdida P] [--forzar] [--tarjeta-gci DIR] [--comprobar N] [--desinc-frame X] [--bin EXE] [--sal DIR] [--ref DIR]
#                     [--ref-sonido DIR] [--tope S] ESCENARIO…
#   (por defecto D = 0, CASO = normal, BIN = build/port-win-mingw/scon4-core.exe, SAL = build/red_dos/AAAAMMDD-HHMMSS; --perdida →
#    SCON4_RED_PERDIDA, también si ya está en el entorno, como en red_dos.sh)
# Diferencias con red_dos.sh: sin setarch -R (en Windows el .exe va con base fija y la RAM de consola es un .bss), el tope con subprocess
# (600 s, como timeout -k 5 600) y el rc como lo daría Linux (las excepciones de Windows a 128 + señal, el tope a 124; lockstep_win.py).
# Cada línea de resultado lleva además el hash del primer frame («estado …»), para compararlo con el de Linux.
# RKO (12/12/26 10:58) — T10.9 (el detector de desincronías), como red_dos.sh de T10.9: cada proceso con su carpeta de desincronías en la
# salida (SCON4_RED_DESINC = $d/desinc-crea y -une, vaciadas antes de cada pasada; nunca la del usuario); --comprobar N (o COMPROBAR=N) =
# SCON4_RED_COMPROBAR (sin él, el de scon4-core: 60). En los casos que juegan, «0 distintas» en el resumen y la carpeta vacía al salir.
#   desinc    (cambia) los dos paran en el mismo frame y vuelcan: código 5 en los dos y el volcado en las dos carpetas.
#   desinc-n  el que se une cambia DE VERDAD el estado del juego en el frame X (--desinc-frame X o DESINC_FRAME, 600 por defecto;
#             SCON4_RED_PRUEBA_DESINC_FRAME): los dos lo ven entre X y X+N (X+3N con pérdida), paran en el mismo frame (5 y 5) y vuelcan. Con
#             --tarjeta-gci, sobre una copia. El diagnóstico (tools/verify/red_desinc.sh) no se pasa aquí: va en EtrOS.
# Códigos: 0 todo bien; 1 algo distinto o un proceso que no acabó bien; 2 uso; 77 falta el binario, la ISO o la referencia.
import argparse
import datetime
import hashlib
import os
import random
import re
import shutil
import subprocess
import sys
import threading
import time

R = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from lockstep_win import rc_linux  # noqa: E402  (el mismo paso de NTSTATUS a señal que el lockstep)

CASOS = ('normal', 'iso', 'codigo', 'tarjeta', 'desinc', 'desinc-n')
# las que red_dos.sh quita del entorno de quien llama (env -u …)
QUITAR = ('SCON4_VISOR SCON4_FRAMEDATA SCON4_VENTANA SCON4_GXFIFO SCON4_GXFIFO_LOG SCON4_GXFIFO_GXDEC SCON4_PAD_FIFO SCON4_PAD_LIVE '
          'SCON4_PAD_RECORD SCON4_SEED SCON4_SONIDO SCON4_MUSYX SCON4_TARJETA SCON4_VIDEOS SCON4_PAD_VIDEO SCON4_RED_CREAR '
          'SCON4_RED_UNIRSE SCON4_RED_FORZAR SCON4_RED_PRUEBA_CODIGO SCON4_RED_PRUEBA_DESINCRONIA '
          'SCON4_RED_PRUEBA_DESINC_FRAME SCON4_RED_COMPROBAR SCON4_ESTADO_VOLCAR '
          'SCON4_AUDIO_SDL SCON4_AUDIO_WAV SCON4_AUDIO_SIN_HUECO SCON4_AUDIO_BUFER SCON4_AUDIO_DIAG SCON4_DTK_TRAZA').split()


def sin_col3(ruta, comentarios=True):
    """Las líneas del registro con la columna 3 cambiada por «x» (R → N); las de comentario, tal cual (o fuera)."""
    out = []
    with open(ruta, encoding='utf-8', errors='replace') as f:
        for l in f:
            if l.startswith('#'):
                if comentarios:
                    out.append(l.rstrip('\n'))
                continue
            c = l.split()
            if len(c) >= 3:
                c[2] = 'x'
            out.append(' '.join(c))
    return out


def huella_carpeta(d):
    """sha256 de los ficheros de la carpeta (ruta relativa y contenido), para ver que la copia de la GCI no cambia."""
    h = hashlib.sha256()
    for raiz, _, fs in sorted(os.walk(d)):
        for nm in sorted(fs):
            p = os.path.join(raiz, nm)
            h.update(os.path.relpath(p, d).replace('\\', '/').encode() + b'\0')
            with open(p, 'rb') as f:
                h.update(hashlib.sha256(f.read()).digest())
    return h.hexdigest()[:16]


def log_de(d, quien):
    try:
        with open(os.path.join(d, quien + '.log'), encoding='utf-8', errors='replace') as f:
            return f.read()
    except OSError:
        return ''


def carpeta_volcado(d, quien):
    """La carpeta AAAAMMDD-HHMMSS-quien con info.txt dentro de $d/desinc-quien (la primera), o None."""
    base = os.path.join(d, 'desinc-' + quien)
    try:
        for nm in sorted(os.listdir(base)):
            p = os.path.join(base, nm)
            if os.path.isfile(os.path.join(p, 'info.txt')) and os.path.getsize(os.path.join(p, 'info.txt')):
                return p
    except OSError:
        pass
    return None


def info(carpeta):
    """Las claves «k: v» de info.txt."""
    r = {}
    with open(os.path.join(carpeta, 'info.txt'), encoding='utf-8', errors='replace') as f:
        for l in f:
            if not l.startswith('#') and ': ' in l:
                k, v = l.rstrip('\r\n').split(': ', 1)
                r.setdefault(k, v)
    return r


def uno(a, quien, tab, frames, d, puerto, entreno, iso, extra, sal, rcs):
    env = {k: v for k, v in os.environ.items() if k not in QUITAR}
    env.update(SDL_AUDIO_DRIVER='dummy', SCON4_RED_HUELLAS=os.path.join(sal, 'huellas_iso.tsv'),
               SCON4_PAD_REPLAY=tab, SCON4_PAD_LOG=os.path.join(d, quien + '.frames'), SCON4_PAD_HEAP='1', SCON4_UNIMPL='tolerant',
               SCON4_UNIMPL_MAX_CALLS='100000000', SCON4_MAX_FRAMES=str(frames),
               SCON4_UNIMPL_REPORT=os.path.join(d, quien + '.unimpl.tsv'), SCON4_ENTRENO_INI=entreno,
               SCON4_RED_RETARDO=str(a.d), SCON4_RED_RESUMEN='1', SCON4_RED_DESINC=os.path.join(d, 'desinc-' + quien))
    if quien == 'crea':
        env.update(SCON4_RED_CREAR=str(puerto), SCON4_RED_ORIGEN='1')
    else:
        env.update(SCON4_RED_UNIRSE=f'127.0.0.1:{puerto}', SCON4_RED_ORIGEN='2')
    if a.perdida is not None:
        env['SCON4_RED_PERDIDA'] = str(a.perdida)
    env.update(extra)
    with open(os.path.join(d, quien + '.log'), 'wb') as log:
        try:
            p = subprocess.run([a.bin, 'boot', os.path.join(R, 'orig', iso, iso + '.iso')], cwd=R, env=env, stdout=log,
                               stderr=subprocess.STDOUT, timeout=a.tope)
            rc = rc_linux(p.returncode)
        except subprocess.TimeoutExpired:
            rc = 124
    rcs[quien] = rc
    with open(os.path.join(d, quien + '.rc'), 'w') as f:
        f.write(f'{rc}\n')


def main():
    ap = argparse.ArgumentParser(description='La red con dos scon4-core en 127.0.0.1 (Windows)')
    ap.add_argument('-d', type=int, default=0, help='retardo D en frames (0 = la partida tiene que ser la referencia)')
    ap.add_argument('-c', dest='caso', default='normal', choices=CASOS)
    ap.add_argument('--perdida', type=int, default=(int(os.environ['SCON4_RED_PERDIDA']) if os.environ.get('SCON4_RED_PERDIDA') else None),
                    help='SCON4_RED_PERDIDA: tanto por ciento de paquetes que se tiran')
    ap.add_argument('--forzar', action='store_true', default=os.environ.get('FORZAR') == '1',
                    help='SCON4_RED_FORZAR=1 en los dos (FORZAR=1 en el entorno hace lo mismo)')
    ap.add_argument('--tarjeta-gci', default=os.environ.get('TARJETA_GCI') or None,
                    help='caso tarjeta: carpeta GCI de la que se hace una COPIA en la salida (TARJETA_GCI en el entorno); sin ella, ref')
    ap.add_argument('--comprobar', type=int, default=(int(os.environ['COMPROBAR']) if os.environ.get('COMPROBAR') else None),
                    help='SCON4_RED_COMPROBAR: el hash cada N frames (COMPROBAR en el entorno; sin él, el de scon4-core)')
    ap.add_argument('--desinc-frame', type=int, default=int(os.environ.get('DESINC_FRAME') or 600),
                    help='caso desinc-n: el frame X en el que el que se une cambia su estado (DESINC_FRAME en el entorno)')
    ap.add_argument('--bin', default=os.path.join(R, 'build', 'port-win-mingw', 'scon4-core.exe'))
    ap.add_argument('--ref', default=os.path.join(R, 'build', 'ref_t918a', 'rev'), help='las tablas (esc/N/real.tsv) y lote_real.txt')
    ap.add_argument('--ref-sonido', default=os.path.join(R, 'build', 'ref_t918a', 'sonido'), help='la referencia con sonido (esc/N/real.frames)')
    ap.add_argument('--sal')
    ap.add_argument('--tope', type=float, default=600.0, help='segundos por proceso')
    ap.add_argument('esc', nargs='*')
    a = ap.parse_args()
    if not a.esc:
        print(f'uso: {sys.argv[0]} [-d D] [-c {"|".join(CASOS)}] [--perdida P] [--forzar] [--tarjeta-gci DIR] [--bin EXE] [--sal DIR] ESCENARIO…',
              file=sys.stderr)
        return 2
    if not os.path.isfile(a.bin):
        print(f'red_dos: falta {a.bin}', file=sys.stderr)
        return 77
    lista = {}
    try:
        with open(os.path.join(a.ref, 'lote_real.txt'), encoding='utf-8') as f:
            for l in f:
                c = l.split()
                if len(c) >= 3:
                    lista[c[0]] = c[2]
    except OSError:
        pass
    sal = os.path.abspath(a.sal or os.path.join(R, 'build', 'red_dos', datetime.datetime.now().strftime('%Y%m%d-%H%M%S')))
    os.makedirs(sal, exist_ok=True)
    entreno = os.path.join(sal, 'entreno_vacio.ini')
    open(entreno, 'w').close()
    mal = 0
    for n in a.esc:
        iso = 'SG4JDA' if n.startswith('sg4_') or n.endswith('_sg4') else 'G4NJDA'
        tab = os.path.join(a.ref, 'esc', n, 'real.tsv')
        ref = os.path.join(a.ref_sonido, 'esc', n, 'real.frames')
        fr = lista.get(n)
        if not (os.path.getsize(tab) if os.path.exists(tab) else 0) or not os.path.exists(ref) or not fr \
                or not os.path.exists(os.path.join(R, 'orig', iso, iso + '.iso')):
            print(f'red_dos: {n}: falta la tabla, la referencia o la ISO', file=sys.stderr)
            return 77
        sufijo = (f'-p{a.perdida}' if a.perdida is not None else '') + ('-forzar' if a.forzar else '') \
            + (f'-n{a.comprobar}' if a.comprobar is not None else '')
        d = os.path.join(sal, f'{n}-{a.caso}-d{a.d}{sufijo}')
        os.makedirs(d, exist_ok=True)
        puerto = 20000 + random.randrange(20000)
        iso_crea = iso_une = iso
        extra_crea, extra_une = {}, {}
        if a.caso == 'iso':
            iso_crea, iso_une = 'G4NJDA', 'SG4JDA'
            if not os.path.exists(os.path.join(R, 'orig', 'G4NJDA', 'G4NJDA.iso')):
                print('red_dos: caso iso: falta orig/G4NJDA/G4NJDA.iso', file=sys.stderr)
                return 77
        if a.caso == 'codigo':
            extra_une['SCON4_RED_PRUEBA_CODIGO'] = 'prueba-otro-codigo'
        if a.caso == 'desinc':
            extra_une['SCON4_RED_PRUEBA_DESINCRONIA'] = '1'
        if a.caso == 'desinc-n':
            extra_une['SCON4_RED_PRUEBA_DESINC_FRAME'] = str(a.desinc_frame)
        if a.comprobar is not None:
            extra_crea['SCON4_RED_COMPROBAR'] = extra_une['SCON4_RED_COMPROBAR'] = str(a.comprobar)
        for q in ('crea', 'une'):  # de una pasada anterior en la misma salida (la carpeta es de esta prueba)
            shutil.rmtree(os.path.join(d, 'desinc-' + q), ignore_errors=True)
        if a.forzar:
            extra_crea['SCON4_RED_FORZAR'] = extra_une['SCON4_RED_FORZAR'] = '1'
        tj_antes = None
        if a.caso == 'tarjeta' or (a.caso == 'desinc-n' and a.tarjeta_gci):  # T10.9: desinc-n con la tarjeta del volcado
            if a.tarjeta_gci:
                copia = os.path.join(d, 'tarjeta')
                if not os.path.isdir(copia):
                    shutil.copytree(a.tarjeta_gci, copia)
                tj_antes = huella_carpeta(copia)
                extra_crea['SCON4_TARJETA'] = 'gci:' + copia
            else:
                extra_crea['SCON4_TARJETA'] = 'ref'
        rcs = {}
        t0 = time.monotonic()
        hc = threading.Thread(target=uno, args=(a, 'crea', tab, fr, d, puerto, entreno, iso_crea, extra_crea, sal, rcs))
        hc.start()
        time.sleep(0.3)
        hu = threading.Thread(target=uno, args=(a, 'une', tab, fr, d, puerto, entreno, iso_une, extra_une, sal, rcs))
        hu.start()
        hc.join()
        hu.join()
        t = time.monotonic() - t0
        rc_c, rc_u = rcs.get('crea'), rcs.get('une')
        lc, lu = log_de(d, 'crea'), log_de(d, 'une')
        res, bien = '', True
        juegan = not (a.caso == 'iso' or (a.caso == 'codigo' and not a.forzar))
        if a.caso in ('desinc', 'desinc-n'):
            # T10.9: los dos paran en el mismo frame y vuelcan (antes, 5 y 3)
            if rc_c == 5 and rc_u == 5:
                res = 'rc crea=5 une=5'
            else:
                res, bien = f'rc crea={rc_c} une={rc_u} (se esperaba 5 y 5)', False
            if 'DESINCRONÍA en el frame' in lc + lu:
                res += ', «DESINCRONÍA» avisada'
            else:
                res, bien = res + ', SIN el aviso de DESINCRONÍA', False
            ic, iu = carpeta_volcado(d, 'crea'), carpeta_volcado(d, 'une')
            if ic and iu:
                dc, du = info(ic), info(iu)
                fc_, fu_ = dc.get('frame'), du.get('frame')
                if fc_ == fu_:
                    res += f', los dos vuelcan el frame {fc_}'
                else:
                    res, bien = res + f', VUELCAN FRAMES DISTINTOS ({fc_} y {fu_})', False
                if not all(os.path.getsize(p) if os.path.exists(p) else 0 for p in (
                        os.path.join(ic, f'{fc_}.ram'), os.path.join(iu, f'{fu_}.ram'),
                        os.path.join(ic, 'partida.tsv'), os.path.join(iu, 'partida.tsv'))):
                    res, bien = res + ', FALTAN FICHEROS DEL VOLCADO', False
                if a.caso == 'desinc-n':
                    x, nn = a.desinc_frame, (a.comprobar if a.comprobar is not None else 60)
                    m = 3 if a.perdida else 1
                    try:
                        v = min(int(dc.get('desinc_frame', '-1')), int(du.get('desinc_frame', '-1')))
                    except ValueError:
                        v = -1
                    if x <= v <= x + m * nn:
                        res += f', vista en el frame {v} (alterada en el {x}, N={nn})'
                    else:
                        res, bien = res + f', VISTA EN EL FRAME {v} (alterada en el {x}; se esperaba de {x} a {x + m * nn})', False
                    if tj_antes is not None:
                        if os.path.exists(os.path.join(ic, 'tarjeta.raw')) and os.path.exists(os.path.join(iu, 'tarjeta.raw')):
                            res += ', tarjeta.raw en las dos carpetas'
                        else:
                            res, bien = res + ', FALTA tarjeta.raw', False
                        if huella_carpeta(os.path.join(d, 'tarjeta')) != tj_antes:
                            res, bien = res + ', LA CARPETA GCI HA CAMBIADO', False
            else:
                res, bien = res + ', FALTA info.txt en alguna carpeta de desincronía', False
        elif juegan:
            # rc 4 = SCON4_MAX_FRAMES (como en el lockstep)
            if not (rc_c == 4 and rc_u == 4):
                res, bien = f'rc crea={rc_c} une={rc_u}; ', False
            fc, fu = os.path.join(d, 'crea.frames'), os.path.join(d, 'une.frames')

            def leer(p):
                try:
                    with open(p, 'rb') as f:
                        return f.read()
                except OSError:
                    return None
            bc, bu = leer(fc), leer(fu)
            if bc is not None and bc == bu:
                res += 'los dos iguales'
            else:
                res, bien = res + 'LOS DOS DISTINTOS', False
            if a.d == 0 and a.caso == 'normal' and bc is not None:
                if sin_col3(ref) == sin_col3(fc):
                    res += ', IGUAL a la referencia con sonido'
                else:
                    rs, cs = sin_col3(ref, False), sin_col3(fc, False)
                    k = next((i for i in range(min(len(rs), len(cs))) if rs[i] != cs[i]), min(len(rs), len(cs)))
                    res += f', DISTINTO de la referencia con sonido (primera fila distinta: {k + 1}; filas ref {len(rs)}, red {len(cs)})'
                    bien = False
            if 'mismo estado en el frame' in lc and 'mismo estado en el frame' in lu:
                res += ', mismo estado al empezar'
            else:
                res, bien = res + ', SIN el «mismo estado» del primer frame', False
            # T10.9: comparado durante toda la partida, sin diferencias, y la carpeta de la partida borrada al salir
            m = re.findall(r'estado comparado [0-9]+ veces \([0-9]+ distintas', lc)
            if m and m[-1].endswith('(0 distintas'):
                res += ', ' + m[-1][len('estado '):] + ')'
            else:
                res, bien = res + f", COMPARACIÓN DEL ESTADO: «{m[-1] if m else 'sin resumen'}»", False
            if any(os.listdir(p) for p in (os.path.join(d, 'desinc-crea'), os.path.join(d, 'desinc-une')) if os.path.isdir(p)):
                res, bien = res + ', QUEDAN RESTOS EN LA CARPETA DE DESINCRONÍAS', False
            if a.forzar:
                if 'AVISO, se juega con --red-forzar' in lc and 'AVISO, se juega con --red-forzar' in lu:
                    res += ', aviso de --red-forzar en los dos'
                elif a.caso == 'codigo':
                    res, bien = res + ', FALTA el aviso de --red-forzar', False
            if a.caso == 'tarjeta':
                def clave(l):
                    m = re.findall(r'tarjeta: .*?(fnv=[0-9a-f]+)', l)
                    return m[-1] if m else ''
                kc, ku = clave(lc), clave(lu)
                if kc and kc == ku:
                    res += f', la misma tarjeta ({kc})'
                else:
                    res, bien = res + f', TARJETAS DISTINTAS (crea «{kc}», une «{ku}»)', False
                if tj_antes is not None:
                    if huella_carpeta(os.path.join(d, 'tarjeta')) == tj_antes:
                        res += ', la carpeta GCI sin cambios'
                    else:
                        res, bien = res + ', LA CARPETA GCI HA CAMBIADO', False
                m = re.findall(r'tarjeta enviada \([^)]*\)', lc)
                res += ', ' + (m[-1] if m else 'sin «tarjeta enviada»')
        else:
            if rc_c == 2 and rc_u == 2:
                res = 'los dos se niegan (rc 2)'
            else:
                res, bien = f'rc crea={rc_c} une={rc_u} (se esperaba 2 y 2)', False
            motivo = 'NO CASA la ISO' if a.caso == 'iso' else 'NO CASA el código'
            if motivo in lc and motivo in lu:
                res += f', «{motivo}» en los dos'
            else:
                res, bien = res + f', FALTA «{motivo}» en alguno', False
        filas = 0
        try:
            with open(os.path.join(d, 'crea.frames'), encoding='utf-8', errors='replace') as f:
                filas = sum(1 for l in f if not l.startswith('#'))
        except OSError:
            pass
        m = re.findall(r'scon4: red: ([0-9]+ frames.*)', lc)
        red = m[-1].strip() if m else '-'
        m = re.findall(r'mismo estado en el frame ([0-9]+) \(([0-9a-f]+)\)', lc)
        estado = f'frame {m[-1][0]} {m[-1][1]}' if m else '-'
        etiqueta = f'{n} {a.caso} d={a.d}' + (f' pérdida={a.perdida}%' if a.perdida is not None else '') + (' forzar' if a.forzar else '') \
            + (f' N={a.comprobar}' if a.comprobar is not None else '')
        print(f'{etiqueta}: {res}; {filas} filas; {t:.1f}s; estado {estado}; crea: {red}', flush=True)
        if not bien:
            mal = 1
    return mal


if __name__ == '__main__':
    sys.exit(main())
