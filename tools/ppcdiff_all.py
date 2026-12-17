#!/usr/bin/env python3
# RKO (30/09/26 21:55) — T5.44b: tools/ppcdiff.py en paralelo sobre muchas funciones (por defecto, todos los grupos y
# comandos de la VM con C del port) y tabla de estado en markdown: casos iguales/distintos, cobertura y subopcodes que
# existen en el asm pero el port aún no tiene. Uso: tools/ppcdiff_all.py [FUNC…] [-j 6] [--out docs/scon4/vm_ppcdiff.md]
import argparse, concurrent.futures as cf, re, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
GEN = ROOT / 'build' / 'port-linux-gcc' / 'gen'


def vm_funcs():
    ported = set()
    for lib in ('libscon4_game.a',):
        out = subprocess.run(['nm', str(ROOT / 'build' / 'port-linux-gcc' / lib)], capture_output=True, text=True).stdout
        ported |= {l.split()[-1] for l in out.splitlines() if ' T ' in l}
    fs = []
    for line in open(GEN / 'names.tsv', encoding='utf-8'):
        p = line.rstrip('\n').split('\t')
        if len(p) >= 4 and p[3] == 'function' and (p[0].startswith('seq_opcode_group_') or p[0].startswith('SEQ_Cmd')):
            fs.append((int(p[2], 16), p[1], p[1] in ported))
    return sorted(fs)


def run(func):
    r = subprocess.run([sys.executable, str(ROOT / 'tools' / 'ppcdiff.py'), func, '--maxfail', '3'],
                       capture_output=True, text=True, timeout=1800)
    txt = r.stdout + r.stderr
    m = re.search(r'ppcdiff \S+: (\d+) casos · iguales (\d+) · fallan los dos (\d+) · ventana \(solo C / solo asm\) '
                  r'(\d+)/(\d+) · DISTINTOS (\d+) · no soportados (\d+) · cobertura (\d+)/(\d+)', txt)
    np = re.search(r'SIN PORTAR en el C \(existen en el asm\): (\d+) casos, subopcodes([ 0-9A-F]*)', txt)
    wide = re.search(r'el C falla > 4 GB[^:]*: (\d+) casos', txt)
    first = ''
    fm = re.search(r'^  caso \d+: (?!\(revisar\))(.*)$', txt, re.M)
    if fm:
        first = fm.group(1)[:140]
    if not m:
        err = txt.strip().splitlines()[-1] if txt.strip() else 'sin salida'
        return func, None, err[:160]
    d = dict(zip(('casos', 'iguales', 'ambos', 'solo_c', 'solo_asm', 'distintos', 'nosop', 'cov', 'tot'),
                 map(int, m.groups())))
    d['sin_portar'] = np.group(2).split() if np else []
    d['wide'] = int(wide.group(1)) if wide else 0
    d['primero'] = first if d['distintos'] else ''
    return func, d, ''


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('funcs', nargs='*')
    ap.add_argument('-j', type=int, default=6)
    ap.add_argument('--out')
    a = ap.parse_args()
    if a.funcs:
        todo = [(0, f, True) for f in a.funcs]
    else:
        todo = vm_funcs()
    sin_c = [f for _, f, p in todo if not p]
    jobs = [f for _, f, p in todo if p]
    res = {}
    with cf.ThreadPoolExecutor(a.j) as ex:
        for func, d, err in ex.map(run, jobs):
            res[func] = (d, err)
            s = err if d is None else (f"{d['distintos']} distintos, cobertura {d['cov']}/{d['tot']}"
                                       + (f", sin portar {' '.join(d['sin_portar'])}" if d['sin_portar'] else ''))
            print(f'{func}: {s}', flush=True)
    rows = ['<!-- RKO: generado por tools/ppcdiff_all.py -->', '# Validación diferencial de la VM (tools/ppcdiff.py)', '',
            f'{len(jobs)} funciones con C del port; {len(sin_c)} sin C (stubs UNIMPL). «Sin portar» = subopcodes que existen en '
            'el asm y el C aún resuelve con `SEQ_CASE_UNIMPL`.', '',
            '| Función | Casos | Iguales | Distintos | Cobertura | Sin portar | Nota |', '|---|---|---|---|---|---|---|']
    ntot = ndis = 0
    for _, f, p in todo:
        if not p:
            continue
        d, err = res[f]
        if d is None:
            rows.append(f'| `{f}` | — | — | — | — | — | error: {err} |')
            continue
        ntot += 1
        ndis += d['distintos'] > 0
        cov = f"{d['cov']}/{d['tot']} ({100 * d['cov'] // max(1, d['tot'])} %)"
        note = d['primero'] or (f"{d['wide']} casos C > 4 GB" if d['wide'] else '')
        rows.append(f"| `{f}` | {d['casos']} | {d['iguales']} | **{d['distintos']}** | {cov} | "
                    f"{' '.join(d['sin_portar']) or '—'} | {note} |")
    rows += ['', f'Resumen: {ntot} validadas, {ndis} con diferencias.', '']
    if sin_c:
        rows += ['Sin C del port: ' + ', '.join(f'`{f}`' for f in sin_c), '']
    txt = '\n'.join(rows) + '\n'
    if a.out:
        Path(a.out).write_text(txt, encoding='utf-8')
    else:
        print(txt)


if __name__ == '__main__':
    main()
