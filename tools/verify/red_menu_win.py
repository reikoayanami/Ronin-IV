#!/usr/bin/env python3
# RKO (12/12/26 14:02) — T10.10 (F10, red local; ADR 009): la partida en red arrancada desde el MENÚ, en Windows. Hace lo mismo que
# tools/verify/red_menu.sh (de Linux: mismo entorno por proceso, mismos casos y mismas comprobaciones), con dos scon4-core con la ventana
# OCULTA en 127.0.0.1 y sin manos:
#   SCON4_RED_MENU_PRUEBA=F:crear | F:unirse:127.0.0.1   en el frame lógico F, lo mismo que confirmar «Crear» / «Unirse» (relanza el port);
#   SCON4_RED_PRUEBA_CANCELAR=S / SCON4_RED_PRUEBA_ACEPTAR=S   el botón de la espera / del aviso, solo, a los S segundos.
# Casos (-c), los de red_menu.sh:
#   juegan    los dos se relanzan, conectan y juegan hasta SCON4_MAX_FRAMES: rc 4 y 4, los dos registros iguales, «0 distintas», sin restos.
#   cancelar  solo el que crea, nadie se une: «Cancelar» a los 2 s, otra vez SIN red y hasta el tope (rc 4).
#   huella    el que se une con otra huella del código: los dos se niegan, el aviso, «Aceptar» y otra vez sin red (rc 4 y 4).
#   se_va     el que crea sale en el frame SE_VA (400): el otro ve «el otro jugador ha cerrado la partida», el aviso y otra vez sin red.
# Y los de Windows (plat_relanzar en port/src/win32/relanzar_win32.c: el padre espera al hijo; el hijo va en un job KILL_ON_JOB_CLOSE):
#   matar     el que crea se relanza y espera; se mata al PADRE (como el tope de las pruebas o el Administrador de tareas): el hijo tiene
#             que morir con él (ningún scon4-core.exe colgado).
#   espera    el que crea, con la ventana VISIBLE, espera ESPERA s (20) a que alguien se una y cancela: durante la espera Windows no marca
#             la ventana como «No responde» (IsHungAppWindow, mirado cada 0,5 s), y se dice si la ventana del hijo salió delante.
# RKO (12/12/26 18:58) — T10.11b, los casos nuevos de red_menu.sh (buscar partidas en la LAN: SCON4_RED_MENU_PRUEBA=F:buscar, la primera que case):
#   buscar       como «juegan», pero el que se une no sabe la IP: la busca. Con «[red] nombre = Prueba Ñ» en el entreno.ini (los dos): la ve en la
#                lista con ese nombre, se relanza con «--red-nombre Prueba Ñ» (UTF-8 por plat_relanzar) y el que crea dice «conectados con «Prueba Ñ»».
#   buscar_otra  el que crea con otra huella del código: el que busca la ve «casa 1» y no se une; a los 3 s (SCON4_RED_PRUEBA_BUSCAR_S) lo dice
#                y sigue sin red hasta su tope (3000 frames); el que crea cancela a los 30 s (rc 4 y 4).
# Uso: red_menu_win.py [-c CASO] [--bin EXE] [--sal DIR] [-d D] [--forzar] [--tope S] ESCENARIO
#   (por defecto juegan, BIN = build/port-win-mingw-ventana/scon4-core.exe; FORZAR=1 en el entorno = --forzar)
# Códigos: 0 bien; 1 algo distinto; 2 uso; 77 falta el binario, la ISO o la tabla.
import argparse
import ctypes
import ctypes.wintypes as wt
import datetime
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
from lockstep_win import rc_linux  # noqa: E402
from red_dos_win import QUITAR  # noqa: E402  (las variables que red_dos.sh quita del entorno)

CASOS = ('juegan', 'cancelar', 'huella', 'se_va', 'buscar', 'buscar_otra', 'matar', 'espera')
QUITAR_MENU = set(QUITAR) | {'SCON4_RED_RETARDO', 'SCON4_RED_MENU_PRUEBA', 'SCON4_RED_PRUEBA_CANCELAR', 'SCON4_RED_PRUEBA_ACEPTAR',
                             'SCON4_VENTANA_OCULTA', 'SCON4_AURORA_BACKEND', 'SCON4_RED_NOMBRE', 'SCON4_RED_PRUEBA_BUSCAR_S'}

u32 = ctypes.WinDLL('user32', use_last_error=True)
u32.EnumWindows.argtypes = [ctypes.WINFUNCTYPE(wt.BOOL, wt.HWND, wt.LPARAM), wt.LPARAM]
u32.GetWindowThreadProcessId.argtypes = [wt.HWND, ctypes.POINTER(wt.DWORD)]
u32.IsWindowVisible.argtypes = [wt.HWND]
u32.IsHungAppWindow.argtypes = [wt.HWND]
u32.GetForegroundWindow.restype = wt.HWND


def ventanas_de(pid):
    """Las ventanas visibles de nivel superior del proceso pid."""
    hs = []

    def cada(h, _):
        p = wt.DWORD()
        u32.GetWindowThreadProcessId(h, ctypes.byref(p))
        if p.value == pid and u32.IsWindowVisible(h):
            hs.append(h)
        return True
    u32.EnumWindows(ctypes.WINFUNCTYPE(wt.BOOL, wt.HWND, wt.LPARAM)(cada), 0)
    return hs


def hijos_de(pid):
    """Los PID de los procesos cuyo padre es pid (Win32_Process, por PowerShell)."""
    o = subprocess.run(['powershell', '-NoProfile', '-Command',
                        f'(Get-CimInstance Win32_Process -Filter "ParentProcessId={pid}").ProcessId'],
                       capture_output=True, text=True, errors='replace').stdout or ''
    return [int(x) for x in o.split() if x.isdigit()]


k32 = ctypes.WinDLL('kernel32', use_last_error=True)
k32.OpenProcess.restype = wt.HANDLE
k32.OpenProcess.argtypes = [wt.DWORD, wt.BOOL, wt.DWORD]
k32.GetExitCodeProcess.argtypes = [wt.HANDLE, ctypes.POINTER(wt.DWORD)]
k32.CloseHandle.argtypes = [wt.HANDLE]


def vivo(pid):
    """¿Sigue vivo el proceso pid? (OpenProcess + GetExitCodeProcess = STILL_ACTIVE)"""
    h = k32.OpenProcess(0x1000, False, pid)  # PROCESS_QUERY_LIMITED_INFORMATION
    if not h:
        return False
    c = wt.DWORD()
    ok = k32.GetExitCodeProcess(h, ctypes.byref(c))
    k32.CloseHandle(h)
    return bool(ok) and c.value == 259  # STILL_ACTIVE


def main():
    ap = argparse.ArgumentParser(description='La partida en red desde el menú, con dos scon4-core en 127.0.0.1 (Windows)')
    ap.add_argument('-c', dest='caso', default='juegan', choices=CASOS)
    ap.add_argument('-d', type=int, default=2, help='retardo (sección [red] del entreno.ini)')
    ap.add_argument('--bin', default=os.path.join(R, 'build', 'port-win-mingw-ventana', 'scon4-core.exe'))
    ap.add_argument('--ref', default=os.environ.get('REF') or os.path.join(R, 'build', 'ref_t918a', 'rev'))
    ap.add_argument('--sal')
    ap.add_argument('--forzar', action='store_true', default=os.environ.get('FORZAR') == '1')
    ap.add_argument('--tope', type=float, default=300.0, help='segundos por proceso (como timeout -k 5 300)')
    ap.add_argument('esc')
    a = ap.parse_args()
    n = a.esc
    if not os.path.isfile(a.bin):
        print(f'red_menu_win: falta {a.bin}', file=sys.stderr)
        return 77
    iso = 'SG4JDA' if n.startswith('sg4_') or n.endswith('_sg4') else 'G4NJDA'
    tab = os.path.join(a.ref, 'esc', n, 'real.tsv')
    isop = os.path.join(R, 'orig', iso, iso + '.iso')
    if not (os.path.isfile(tab) and os.path.getsize(tab) and os.path.isfile(isop)):
        print(f'red_menu_win: {n}: falta la tabla o la ISO', file=sys.stderr)
        return 77
    sal = a.sal or os.path.join(R, 'build', 'red_menu', datetime.datetime.now().strftime('%Y%m%d-%H%M%S'))
    d = os.path.abspath(os.path.join(sal, f'{n}-{a.caso}-d{a.d}'))
    os.makedirs(d, exist_ok=True)
    for q in ('crea', 'une'):
        for nm in (q + '.log', q + '.rc', q + '.frames'):
            try:
                os.remove(os.path.join(d, nm))
            except OSError:
                pass
        shutil.rmtree(os.path.join(d, 'desinc-' + q), ignore_errors=True)
    puerto = 20000 + random.randrange(20000)
    entreno = os.path.join(d, 'entreno.ini')
    with open(entreno, 'w', encoding='utf-8', newline='\n') as f:
        f.write(f'[red]\npuerto = {puerto}\nretardo = {a.d}\n')
        if a.caso.startswith('buscar'):
            f.write('nombre = Prueba Ñ\n')  # T10.11b
    tope = int(os.environ.get('TOPE') or 900)
    se_va = int(os.environ.get('SE_VA') or 400)
    espera = int(os.environ.get('ESPERA') or 20)
    forzar = a.forzar and a.caso not in ('huella', 'buscar_otra')
    rcs, procs = {}, {}

    def entorno(quien, extra, oculta=True):
        env = {k: v for k, v in os.environ.items() if k not in QUITAR_MENU}
        env.update(SDL_AUDIO_DRIVER='dummy', SCON4_RED_HUELLAS=os.path.join(d, 'huellas_iso.tsv'),
                   SCON4_RED_DESINC=os.path.join(d, 'desinc-' + quien), SCON4_PAD_REPLAY=tab,
                   SCON4_PAD_LOG=os.path.join(d, quien + '.frames'), SCON4_PAD_HEAP='1', SCON4_UNIMPL='tolerant',
                   SCON4_UNIMPL_MAX_CALLS='100000000', SCON4_ENTRENO_INI=entreno, SCON4_RED_RESUMEN='1')
        if oculta:
            env.update(SCON4_VENTANA_OCULTA='1', SCON4_AURORA_BACKEND='nulo')
        if forzar:
            env['SCON4_RED_FORZAR'] = '1'
        env.update(extra)
        return env

    def uno(quien, extra, oculta=True, esperar=True):
        log = open(os.path.join(d, quien + '.log'), 'wb')
        p = subprocess.Popen([a.bin, 'boot', isop, '--ventana'], cwd=R, env=entorno(quien, extra, oculta), stdout=log,
                             stderr=subprocess.STDOUT)
        procs[quien] = (p, log)
        if esperar:
            fin(quien)
        return p

    def fin(quien):
        p, log = procs[quien]
        try:
            rc = rc_linux(p.wait(timeout=a.tope))
        except subprocess.TimeoutExpired:
            p.kill()  # TerminateProcess del padre: el job se lleva al hijo
            p.wait()
            rc = 124
        log.close()
        rcs[quien] = rc
        with open(os.path.join(d, quien + '.rc'), 'w') as f:
            f.write(f'{rc}\n')

    def dos(extra_crea, extra_une):
        t = threading.Thread(target=uno, args=('crea', extra_crea))
        t.start()
        time.sleep(0.3)
        uno('une', extra_une)
        t.join()

    notas = []
    t0 = time.time()
    if a.caso == 'juegan':
        dos(dict(SCON4_RED_MENU_PRUEBA='60:crear', SCON4_RED_ORIGEN='1', SCON4_MAX_FRAMES=str(tope)),
            dict(SCON4_RED_MENU_PRUEBA='90:unirse:127.0.0.1', SCON4_RED_ORIGEN='2', SCON4_MAX_FRAMES=str(tope)))
    elif a.caso == 'cancelar':
        uno('crea', dict(SCON4_RED_MENU_PRUEBA='60:crear', SCON4_RED_PRUEBA_CANCELAR='2', SCON4_MAX_FRAMES=str(tope)))
    elif a.caso == 'huella':
        dos(dict(SCON4_RED_MENU_PRUEBA='60:crear', SCON4_RED_PRUEBA_ACEPTAR='1', SCON4_MAX_FRAMES=str(tope)),
            dict(SCON4_RED_MENU_PRUEBA='90:unirse:127.0.0.1', SCON4_RED_PRUEBA_ACEPTAR='1',
                 SCON4_RED_PRUEBA_CODIGO='prueba-otro-codigo', SCON4_MAX_FRAMES=str(tope)))
    elif a.caso == 'se_va':
        dos(dict(SCON4_RED_MENU_PRUEBA='60:crear', SCON4_RED_ORIGEN='1', SCON4_MAX_FRAMES=str(se_va)),
            dict(SCON4_RED_MENU_PRUEBA='90:unirse:127.0.0.1', SCON4_RED_ORIGEN='2', SCON4_RED_PRUEBA_ACEPTAR='1',
                 SCON4_MAX_FRAMES=str(tope)))
    elif a.caso == 'buscar':  # T10.11b
        dos(dict(SCON4_RED_MENU_PRUEBA='60:crear', SCON4_RED_ORIGEN='1', SCON4_MAX_FRAMES=str(tope)),
            dict(SCON4_RED_MENU_PRUEBA='90:buscar', SCON4_RED_ORIGEN='2', SCON4_MAX_FRAMES=str(tope)))
    elif a.caso == 'buscar_otra':
        dos(dict(SCON4_RED_MENU_PRUEBA='60:crear', SCON4_RED_PRUEBA_CODIGO='prueba-otro-codigo', SCON4_RED_PRUEBA_CANCELAR='30',
                 SCON4_MAX_FRAMES=str(tope)),
            dict(SCON4_RED_MENU_PRUEBA='90:buscar', SCON4_RED_PRUEBA_BUSCAR_S='3', SCON4_MAX_FRAMES='3000'))
    elif a.caso == 'matar':
        p = uno('crea', dict(SCON4_RED_MENU_PRUEBA='60:crear', SCON4_RED_PRUEBA_CANCELAR='120', SCON4_MAX_FRAMES=str(tope)),
                esperar=False)
        hijos = []
        for _ in range(120):  # hasta que se relance (el hijo existe)
            time.sleep(0.5)
            hijos = [h for h in hijos_de(p.pid)]
            if hijos or p.poll() is not None:
                break
        time.sleep(2)  # el hijo ya en la espera
        notas.append(f'padre {p.pid}, hijo {hijos[0] if hijos else "?"}')
        p.kill()
        p.wait()
        procs['crea'][1].close()
        rcs['crea'] = 137
        time.sleep(2)
        colgados = [h for h in hijos if vivo(h)]
        notas.append('hijo muerto con el padre' if hijos and not colgados else
                     ('SIN HIJO' if not hijos else f'HIJO COLGADO {colgados}'))
    elif a.caso == 'espera':
        p = uno('crea', dict(SCON4_RED_MENU_PRUEBA='60:crear', SCON4_RED_PRUEBA_CANCELAR=str(espera), SCON4_MAX_FRAMES='300'),
                oculta=False, esperar=False)
        hijo, colgada, vistas, delante = None, 0, 0, False
        while p.poll() is None and time.time() - t0 < a.tope:
            time.sleep(0.5)
            if hijo is None:
                hs = hijos_de(p.pid)
                hijo = hs[0] if hs else None
                continue
            log = open(os.path.join(d, 'crea.log'), encoding='utf-8', errors='replace').read()
            if 'cancelado por el usuario' in log:
                break
            for h in ventanas_de(hijo):
                vistas += 1
                colgada += 1 if u32.IsHungAppWindow(h) else 0
                delante |= u32.GetForegroundWindow() == h
        fin('crea')
        notas.append(f'ventana del hijo mirada {vistas} veces, «No responde» {colgada}' + ('' if colgada == 0 else ' MAL'))
        notas.append('la ventana del hijo salió delante' if delante else 'la ventana del hijo NO salió delante (informativo)')
    t = time.time() - t0

    res, bien = [], True

    def mira(c, si, no):
        nonlocal bien
        res.append(si if c else no)
        bien &= bool(c)

    def log(q):
        try:
            return open(os.path.join(d, q + '.log'), encoding='utf-8', errors='replace').read()
        except OSError:
            return ''

    def relanza_red(q, m):
        return re.search(rf'relanzando el port: .* --red-menu --red-{m} ', log(q)) is not None

    def relanza_sin(q):
        ls = [l for l in log(q).splitlines() if 'relanzando el port: ' in l]
        return bool(ls) and '--red-' not in ls[-1]

    quienes = ['crea'] if a.caso in ('cancelar', 'matar', 'espera', 'buscar_otra') else ['crea', 'une']
    for q in quienes:
        m = 'crear' if q == 'crea' else 'unirse'
        mira(relanza_red(q, m), f'{q} se relanza en red', f'{q} NO SE RELANZA EN RED')
        mira(log(q).count('SCON4_RED_MENU_PRUEBA: frame') == 1, 'una sola vez', f'{q} REPITE LA PRUEBA')
    rc = lambda q: rcs.get(q, '?')  # noqa: E731
    if a.caso == 'buscar':  # T10.11b: lo de «juegan» (abajo) y, antes, la lista y el nombre
        mira(re.search(rf'SCON4_RED_MENU_PRUEBA: vista «Prueba Ñ» en [0-9.]*:{puerto} \(retardo {a.d}, casa 0\)', log('une')),
             'une ve «Prueba Ñ» en la lista', 'une NO VE LA PARTIDA EN LA LISTA')
        mira(re.search(rf'relanzando el port: .* --red-unirse [0-9.]*:{puerto} .*--red-nombre Prueba Ñ', log('une')),
             'se une a lo visto, con el nombre', 'une NO SE UNE A LO VISTO')
        mira('conectados con «Prueba Ñ»' in log('crea'), 'crea: «conectados con «Prueba Ñ»»', 'crea SIN EL NOMBRE DEL OTRO')
    if a.caso in ('juegan', 'buscar'):
        mira(rc('crea') == 4 and rc('une') == 4, 'rc 4 y 4', f'rc crea={rc("crea")} une={rc("une")} (se esperaba 4 y 4)')
        try:
            igual = open(os.path.join(d, 'crea.frames'), 'rb').read() == open(os.path.join(d, 'une.frames'), 'rb').read()
        except OSError:
            igual = False
        mira(igual, 'los dos registros iguales', 'LOS DOS REGISTROS DISTINTOS')
        c = re.findall(r'estado comparado [0-9]* veces \([0-9]* distintas', log('crea'))
        c = c[-1] if c else ''
        mira('(0 distintas' in c, c.replace('estado ', '') + ')', f'COMPARACIÓN: «{c or "sin resumen"}»')
        restos = any(os.listdir(os.path.join(d, 'desinc-' + q)) for q in ('crea', 'une') if os.path.isdir(os.path.join(d, 'desinc-' + q)))
        mira(not restos, 'sin restos', 'RESTOS EN LAS CARPETAS DE DESINCRONÍAS')
    elif a.caso in ('cancelar', 'espera'):
        mira('cancelado por el usuario' in log('crea'), 'cancelado', 'SIN CANCELAR')
        mira(relanza_sin('crea'), 'otra vez sin red', 'NO SE RELANZA SIN RED')
        mira(rc('crea') == 4, 'rc 4', f'rc {rc("crea")} (se esperaba 4)')
    elif a.caso == 'huella':
        for q in ('crea', 'une'):
            mira('NO CASA el código' in log(q), f'{q}: «NO CASA el código»', f'{q} SIN «NO CASA»')
            mira('«Aceptar» en el aviso' in log(q), f'{q}: aviso aceptado', f'{q} SIN AVISO')
            mira(relanza_sin(q), f'{q} otra vez sin red', f'{q} NO SE RELANZA SIN RED')
        mira(rc('crea') == 4 and rc('une') == 4, 'rc 4 y 4', f'rc crea={rc("crea")} une={rc("une")} (se esperaba 4 y 4)')
    elif a.caso == 'se_va':
        mira('el otro jugador ha cerrado la partida' in log('une'), 'une: «el otro jugador ha cerrado la partida»', 'une NO VE QUE SE HA IDO')
        mira('«Aceptar» en el aviso' in log('une'), 'aviso aceptado', 'SIN AVISO')
        mira(relanza_sin('une'), 'une otra vez sin red', 'une NO SE RELANZA SIN RED')
        mira(log('crea').count('relanzando el port') == 1, 'crea no se relanza al salir', 'CREA SE RELANZA AL SALIR')
        mira(rc('crea') == 4 and rc('une') == 4, 'rc 4 y 4', f'rc crea={rc("crea")} une={rc("une")} (se esperaba 4 y 4)')
    elif a.caso == 'buscar_otra':  # T10.11b
        mira(re.search(rf'SCON4_RED_MENU_PRUEBA: vista «Prueba Ñ» en [0-9.]*:{puerto} \(retardo {a.d}, casa 1\)', log('une')),
             'une la ve «casa 1»', 'une NO LA VE COMO OTRA VERSIÓN')
        mira('ninguna partida que case en el plazo' in log('une'), 'no se une', 'une SIN «NINGUNA PARTIDA»')
        mira('relanzando el port' not in log('une'), 'une no se relanza', 'UNE SE RELANZA')
        mira('cancelado por el usuario' in log('crea'), 'crea cancela', 'crea SIN CANCELAR')
        mira(rc('crea') == 4 and rc('une') == 4, 'rc 4 y 4', f'rc crea={rc("crea")} une={rc("une")} (se esperaba 4 y 4)')
    elif a.caso == 'matar':
        mira(notas[-1] == 'hijo muerto con el padre', notas[-1], notas[-1])
        notas.pop()
    if a.caso == 'espera':
        mira(' MAL' not in notas[0] and 'mirada 0 veces' not in notas[0], notas[0], notas[0].replace(' MAL', '') + ' — MAL')
        notas.pop(0)
    print(f'{n} {a.caso} d={a.d}: {", ".join(res + notas)}; {t:.1f}s')
    return 0 if bien else 1


if __name__ == '__main__':
    sys.exit(main())
