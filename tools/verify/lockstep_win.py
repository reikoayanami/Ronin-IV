#!/usr/bin/env python3
# RKO (11/12/26 19:52) — T10.3 (F10, ADR 009): el lockstep L1 en Windows. Hace lo de tools/verify/lockstep.sh (que pide aislar.sh, setarch y
# flock, de Linux) con el mismo entorno por ejecución, y compara con el MISMO tools/verify/lockstep.py. Solo las variantes sin ventana (sin0 y
# sin); nulo y ven llegan con la ventana (W2).
# Uso: lockstep_win.py [-j N] [--variantes sin0,sin] [--entorno VAR=VALOR]… [--comparar] [--sal DIR] [--ref DIR] [--bin EXE] [--tope S]
#                      [--ctest DIR] [--sonido] [--sg4 | ESCENARIO …]
#   --sonido (RKO 17/12/26 07:14 — T10.12, W3) la pasada «con sonido», como lockstep.sh --sonido: cada ejecución lleva SCON4_SONIDO=1 y
#            SDL_AUDIO_DRIVER=dummy (antes de las --entorno, que mandan sobre ellas), se quitan del entorno de quien llama SCON4_AUDIO_SDL,
#            SCON4_AUDIO_WAV, SCON4_AUDIO_SIN_HUECO, SCON4_AUDIO_BUFER, SCON4_AUDIO_DIAG y SCON4_DTK_TRAZA, la referencia por defecto pasa a
#            ser build/ref_t918a/sonido y lockstep.py la llama por su nombre («sonido»). Sin --sonido, nada cambia. (--videos, no: aquí no
#            está build/ref_t918a/videos.)
#   --sg4    los 41 escenarios de SG4JDA de la lista (sg4_* y *_sg4)
#   sin escenarios: todos los de la lista (75), los largos primero
# Por defecto: REF = build/ref_t918a/rev, BIN = build/port-win-mingw/scon4-core.exe, SAL = build/lockstep/AAAAMMDD-HHMMSS.
# Salida: como lockstep.sh: SAL/esc/<n>/<variante>.{frames,fifo,log,unimpl.tsv,rc,tiempo}, SAL/ejecuciones.out, SAL/<variante>.out,
#   SAL/lockstep.txt y .tsv. El rc se guarda como lo daría Linux (bash + timeout): las excepciones de Windows pasan a 128 + la señal
#   (0xC0000005 → 139, el fastfail de abort 0xC0000409 → 134, 0xC000001D → 132) y el tope de tiempo a 124.
# Diferencias con lockstep.sh: sin el tope de memoria de aislar.sh (3G) ni setarch -R (en Windows el .exe va con base fija y la RAM de
# consola es un .bss: la memoria del juego no depende de ASLR); las ranuras son hilos de este proceso, no un semáforo compartible.
# Códigos: 0 todo IGUAL; 1 algo DISTINTO o falta una ejecución; 2 uso; 77 falta el binario, una ISO o la referencia.
import argparse
import concurrent.futures as cf
import datetime
import os
import re
import subprocess
import sys
import threading
import time

R = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
# las que lockstep.sh quita del entorno de quien llama (env -u …)
QUITAR = ('SCON4_VISOR SCON4_VISOR_CAPTURAS SCON4_FRAMEDATA SCON4_VENTANA SCON4_GXFIFO_DFF SCON4_GXFIFO SCON4_GXFIFO_LOG SCON4_GXFIFO_GXDEC '
          'SCON4_GXFIFO_LIMITE SCON4_PAD_FIFO SCON4_PAD_DUMP SCON4_PAD_LIVE SCON4_PAD_RECORD SCON4_SEED SCON4_AURORA_BACKEND '
          'SCON4_VENTANA_CAPTURAS SCON4_VENTANA_TSV SCON4_SONIDO SCON4_MUSYX SCON4_TARJETA SCON4_VIDEOS SCON4_PAD_VIDEO').split()
# T10.12: las del audio del host que, con --sonido, tampoco se cuelan (lockstep.sh: uenv)
QUITAR_SONIDO = 'SCON4_AUDIO_SDL SCON4_AUDIO_WAV SCON4_AUDIO_SIN_HUECO SCON4_AUDIO_BUFER SCON4_AUDIO_DIAG SCON4_DTK_TRAZA'.split()
SENALES = {0xC0000005: 139, 0xC00000FD: 139, 0xC0000409: 134, 0x40000015: 134, 0xC000001D: 132, 0xC0000096: 132, 0xC0000094: 136,
           0xC0000095: 136}


def rc_linux(rc):
    """El código de salida como en Linux: las excepciones (NTSTATUS ≥ 0xC0000000, que Python da negativas o grandes) a 128 + señal."""
    u = rc & 0xFFFFFFFF
    if u in SENALES:
        return SENALES[u]
    return 128 + 9 if u >= 0xC0000000 else rc


def una(a, n, var, frames, ranuras, tope, entorno, sal):
    d = os.path.join(sal, 'esc', n)
    os.makedirs(d, exist_ok=True)
    o = os.path.join(d, var)
    iso = 'SG4JDA' if n.startswith('sg4_') or n.endswith('_sg4') else 'G4NJDA'
    tab = os.path.join(a.ref, 'esc', n, 'real.tsv')
    if not (os.path.exists(tab) and os.path.getsize(tab) > 0):
        return f'{n} {var} FALTA la tabla {tab}'
    env = {k: v for k, v in os.environ.items() if k not in QUITAR and not (a.sonido and k in QUITAR_SONIDO)}
    if var != 'sin0':
        env.update(SCON4_GXFIFO='bufer', SCON4_GXFIFO_LOG=o + '.fifo', SCON4_GXFIFO_GXDEC='1', SCON4_PAD_FIFO='1')
    env.update(SCON4_PAD_REPLAY=tab, SCON4_PAD_LOG=o + '.frames', SCON4_PAD_HEAP='1', SCON4_UNIMPL='tolerant',
               SCON4_UNIMPL_MAX_CALLS='100000000', SCON4_MAX_FRAMES=str(frames), SCON4_UNIMPL_REPORT=o + '.unimpl.tsv',
               SCON4_ENTRENO_INI=os.path.join(sal, 'entreno_vacio.ini'))
    env.update(entorno)
    with ranuras['sem']:
        with ranuras['lock']:
            i = ranuras['libres'].pop()
        env['SCON4_VENTANA_DIR'] = os.path.join(sal, 'datos', f'{var}-s{i}')
        t0 = time.monotonic()
        with open(o + '.log', 'wb') as log:
            try:
                p = subprocess.run([a.bin, 'boot', os.path.join(R, 'orig', iso, iso + '.iso')], cwd=R, env=env, stdout=log,
                                   stderr=subprocess.STDOUT, timeout=tope)
                rc = rc_linux(p.returncode)
            except subprocess.TimeoutExpired:
                rc = 124
        t = time.monotonic() - t0
        with ranuras['lock']:
            ranuras['libres'].append(i)
    with open(o + '.rc', 'w', newline='\n') as f:
        f.write(f'{rc}\n')
    with open(o + '.tiempo', 'w', newline='\n') as f:
        f.write(f'{t:.1f}\n')
    ult = ''
    with open(o + '.log', encoding='utf-8', errors='replace') as f:
        for l in f:
            if 'PAD-ESCENA' in l:
                ult = l.rstrip('\r\n')[:100]
    return f'{n} {var} rc={rc} {t:.1f}s ranura={i} últ={ult}'


def main():
    ap = argparse.ArgumentParser(description='lockstep L1 en Windows (como tools/verify/lockstep.sh)')
    ap.add_argument('-j', type=int, default=3)
    ap.add_argument('--variantes', default='sin0,sin')
    ap.add_argument('--entorno', action='append', default=[])
    ap.add_argument('--comparar', action='store_true')
    ap.add_argument('--sal')
    ap.add_argument('--ref', help='por defecto build/ref_t918a/rev (con --sonido, build/ref_t918a/sonido)')
    ap.add_argument('--bin', default=os.path.join(R, 'build', 'port-win-mingw', 'scon4-core.exe'))
    ap.add_argument('--tope', type=float, default=2400)
    ap.add_argument('--sg4', action='store_true')
    ap.add_argument('--sonido', action='store_true', help='la pasada «con sonido» (W3), como lockstep.sh --sonido')
    ap.add_argument('--ctest', metavar='DIR', help='la prueba «lockstep» de ctest: SALTA (77) sin SCON4_PRUEBA_LOCKSTEP=1; los escenarios, '
                    'de SCON4_PRUEBA_LOCKSTEP_ESC (por defecto los 3 de lockstep.sh); SAL = DIR/AAAAMMDD-HHMMSS')
    ap.add_argument('escenarios', nargs='*')
    a = ap.parse_args()
    if a.ctest:   # como la orden bash de la prueba «lockstep» en port/CMakeLists.txt
        if os.environ.get('SCON4_PRUEBA_LOCKSTEP', '0') != '1':
            print('lockstep: SALTA (77): SCON4_PRUEBA_LOCKSTEP=1 para pasarla (≈ 1 min)')
            return 77
        a.escenarios = os.environ.get('SCON4_PRUEBA_LOCKSTEP_ESC', 'chr_vs_kak_nej fd_golpe_sg4 vscom').split()
        a.sal = os.path.join(a.ctest, datetime.datetime.now().strftime('%Y%m%d-%H%M%S'))
    a.ref = os.path.abspath(a.ref or os.path.join(R, 'build', 'ref_t918a', 'sonido' if a.sonido else 'rev'))
    variantes = a.variantes.split(',')
    for v in variantes:
        if v not in ('sin0', 'sin'):
            print(f'lockstep_win: variante {v} no vale aquí (sin0 | sin; nulo y ven llegan con la ventana)', file=sys.stderr)
            return 2
    entorno = {}
    for e in a.entorno:
        m = re.fullmatch(r'([A-Za-z_][A-Za-z0-9_]*)=(.*)', e, re.S)
        if not m:
            print(f'lockstep_win: --entorno pide VAR=VALOR (no «{e}»)', file=sys.stderr)
            return 2
        entorno[m.group(1)] = m.group(2)
    if a.sonido:   # T10.12: delante de las --entorno (en lockstep.sh manda la última)
        entorno = {'SCON4_SONIDO': '1', 'SDL_AUDIO_DRIVER': 'dummy', **entorno}
    lista = os.path.join(a.ref, 'lote_real.txt')
    if not os.path.isfile(lista) or not os.path.isdir(os.path.join(a.ref, 'esc')):
        print(f'lockstep_win: SALTA (77): falta la referencia {a.ref}')
        return 77
    todos = []
    for l in open(lista, encoding='utf-8'):
        c = l.split()
        if c and not c[0].startswith('#'):
            todos.append((c[0], int(c[2])))
    todos.sort(key=lambda x: -x[1])
    nombres = [n for n, _ in todos]
    if a.sg4:
        sel = [x for x in todos if x[0].startswith('sg4_') or x[0].endswith('_sg4')]
    elif a.escenarios:
        for n in a.escenarios:
            if n not in nombres:
                print(f'lockstep_win: {n} no está en {lista}', file=sys.stderr)
                return 2
        sel = [x for x in todos if x[0] in a.escenarios]
    else:
        sel = todos
    sal = os.path.abspath(a.sal or os.path.join(R, 'build', 'lockstep', datetime.datetime.now().strftime('%Y%m%d-%H%M%S')))
    os.makedirs(sal, exist_ok=True)
    ini = os.path.join(sal, 'entreno_vacio.ini')
    if not os.path.exists(ini):
        open(ini, 'w').close()
    with open(os.path.join(sal, 'lista.txt'), 'w', encoding='utf-8', newline='\n') as f:
        for n, fr in sel:
            f.write(f'{n} {fr}\n')
    if not a.comparar:
        if not os.path.isfile(a.bin):
            print(f'lockstep_win: SALTA (77): falta {a.bin}')
            return 77
        for iso in ('G4NJDA', 'SG4JDA'):
            if not os.path.isfile(os.path.join(R, 'orig', iso, iso + '.iso')):
                print(f'lockstep_win: SALTA (77): falta orig/{iso}/{iso}.iso')
                return 77
        ranuras = {'sem': threading.Semaphore(a.j), 'lock': threading.Lock(), 'libres': list(range(a.j, 0, -1))}
        t0 = time.monotonic()
        print(f'{datetime.datetime.now():%d/%m/%y %H:%M:%S} lockstep_win variantes={a.variantes} escenarios={len(sel)} -j {a.j} '
              f'BIN={a.bin} entorno={" ".join(a.entorno) or "-"}' + (f' sonido=1 REF={a.ref}' if a.sonido else ''), flush=True)
        trabajos = [(n, v, fr) for n, fr in sel for v in variantes]
        with open(os.path.join(sal, 'ejecuciones.out'), 'a', encoding='utf-8', newline='\n') as out, \
                cf.ThreadPoolExecutor(max_workers=a.j) as ex:
            for r in ex.map(lambda t: una(a, t[0], t[1], t[2], ranuras, a.tope, entorno, sal), trabajos):
                print(r, flush=True)
                out.write(r + '\n')
                out.flush()
        lineas = open(os.path.join(sal, 'ejecuciones.out'), encoding='utf-8').read().splitlines()
        for v in variantes:
            with open(os.path.join(sal, f'{v}.out'), 'w', encoding='utf-8', newline='\n') as f:
                f.writelines(l + '\n' for l in lineas if f' {v} rc=' in l)
        with open(os.path.join(sal, 'tiempo.txt'), 'a', encoding='utf-8', newline='\n') as f:
            m = f'{datetime.datetime.now():%d/%m/%y %H:%M:%S} ejecuciones: {time.monotonic() - t0:.0f} s de reloj'
            print(m)
            f.write(m + '\n')
    p = subprocess.run([sys.executable, *(['-X', 'utf8'] if sys.flags.utf8_mode else []), '-I', os.path.join(R, 'tools', 'verify', 'lockstep.py'),
                        '--sal', sal, '--ref', a.ref, '--lista', os.path.join(sal, 'lista.txt'), '--variantes', a.variantes,
                        '--tsv', os.path.join(sal, 'lockstep.tsv'),
                        *(['--nombre-ref', os.path.basename(a.ref)] if a.sonido else [])], capture_output=True, text=True, encoding='utf-8', errors='replace')
    sys.stdout.write(p.stdout)
    sys.stderr.write(p.stderr)
    with open(os.path.join(sal, 'lockstep.txt'), 'w', encoding='utf-8', newline='\n') as f:
        f.write(p.stdout)
    return p.returncode


if __name__ == '__main__':
    sys.exit(main())
