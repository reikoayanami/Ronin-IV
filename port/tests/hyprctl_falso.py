#!/usr/bin/env python3
# RKO (11/11/26 14:18) — T7.20 (B): hyprctl FALSO para las pruebas del modo del monitor (port/src/gfx/monitor.c; ctest monitor_hyprctl,
# port/tests/test_monitor.c). Nunca habla con Hyprland: lee y escribe solo en $SCON4_HYPRCTL_FALSO_DIR:
#   monitors.json  lo que contesta `monitors -j` (y lo que cambia `keyword monitor`: resolución, refresco, posición, escala, transformación)
#   clients.json   lo que contesta `clients -j` (si no está: []); «__PID_PADRE__» se cambia por el pid de quien llama
#   falso.conf     opciones, una por línea: falla_keyword (contesta un error y no cambia nada), ignora_keyword (contesta «ok» y no
#                  cambia nada), lento_ms=N (espera N ms antes de contestar a `monitors`)
#   ordenes.log    una línea por llamada: los argumentos separados por tabuladores
# Uso real: SCON4_HYPRCTL=port/tests/hyprctl_falso.py SCON4_HYPRCTL_FALSO_DIR=DIR scon4-core … (el port lo llama en vez de hyprctl).
import json, os, sys, time

d = os.environ.get('SCON4_HYPRCTL_FALSO_DIR')
if not d:
    print('hyprctl falso: falta SCON4_HYPRCTL_FALSO_DIR', file=sys.stderr)
    sys.exit(2)
args = sys.argv[1:]
with open(os.path.join(d, 'ordenes.log'), 'a') as f:
    f.write('\t'.join(args) + '\n')
conf = {}
try:
    for l in open(os.path.join(d, 'falso.conf')):
        l = l.strip()
        if l:
            k, _, v = l.partition('=')
            conf[k] = v
except FileNotFoundError:
    pass

def leer(nom, defecto):
    try:
        return open(os.path.join(d, nom)).read()
    except FileNotFoundError:
        return defecto

if args[:2] == ['monitors', '-j']:
    if 'lento_ms' in conf:
        time.sleep(int(conf['lento_ms']) / 1000)
    sys.stdout.write(leer('monitors.json', '[]'))
elif args[:2] == ['clients', '-j']:  # «__PID_PADRE__» = el pid de quien llama (el port): su ventana
    sys.stdout.write(leer('clients.json', '[]').replace('__PID_PADRE__', str(os.getppid())))
elif args[:1] == ['version']:
    print('Hyprland falso (port/tests/hyprctl_falso.py)')
elif args[:2] == ['keyword', 'monitor'] and len(args) == 3:
    if 'falla_keyword' in conf:
        print('error: keyword falla a propósito (falso.conf)')
        sys.exit(0)  # como hyprctl: el error va en el texto
    p = args[2].split(',')
    mons = json.loads(leer('monitors.json', '[]'))
    m = next((x for x in mons if x['name'] == p[0]), None)
    if m is None or len(p) < 4 or '@' not in p[1] or 'x' not in p[2]:
        print('error: regla de monitor no válida')
        sys.exit(0)
    if 'ignora_keyword' not in conf:
        res, hz = p[1].split('@')
        m['width'], m['height'] = (int(v) for v in res.split('x'))
        m['refreshRate'] = float(hz)
        m['x'], m['y'] = (int(v) for v in p[2].split('x'))
        m['scale'] = json.loads(p[3])  # «1» sigue siendo 1, como lo escribe Hyprland
        extra = dict(zip(p[4::2], p[5::2]))
        m['transform'] = int(extra.get('transform', 0))
        nuevo = os.path.join(d, 'monitors.json.nuevo')
        with open(nuevo, 'w') as f:
            json.dump(mons, f, indent=4)
        os.replace(nuevo, os.path.join(d, 'monitors.json'))
    print('ok')
else:
    print('hyprctl falso: orden no prevista: ' + ' '.join(args), file=sys.stderr)
    sys.exit(1)
