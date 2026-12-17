#!/usr/bin/env python3
# RKO (04/10/26 09:21) — T5.53: pruebas de mutación automáticas para tools/ppcdiff.py (de t551_mut.py, T5.51 chrB).
# Aplica UNA sustitución a una copia de la TU (la N-ésima aparición fuera de comentarios, en la parte del port: tras el
# primer «#else» de nivel superior, o tras --after REGEX) y pasa ppcdiff sobre la función con la copia (--tu). Una
# mutación queda DETECTADA si salen más DISTINTOS que la base (por defecto 0; --base N, o --check-base para medirla con
# la TU sin mutar). La cobertura engaña con entradas estructuradas: una mutación de la rama principal que no se detecta
# pide un modo dirigido (--mode) o fijos (--poke/--arg).
#
# Uso:
#   tools/mut.py FUNC --tu src/game/x.c "viejo" "nuevo" [--n N] [--cases 500] [-- opciones de ppcdiff…]
#   tools/mut.py FUNC --tu src/game/x.c --batch muts.tsv [--cases 500] [-- opciones de ppcdiff…]
# En el lote, una mutación por línea: «viejo<TAB>nuevo[<TAB>N[<TAB>opciones de ppcdiff extra]]»; «#» comenta; en viejo y
# nuevo, «\n» y «\t» se escriben así. Las copias van a build/mut/FUNC/ (o --out). Sale con 1 si alguna no se detecta.
# RKO (10/10/26 16:46) — T5.60: --out relativo con PPCDIFF_ROOT distinto del directorio actual.
# RKO (24/10/26 17:39) — T7.9 (P3): la copia se pasa a ppcdiff con --tu-orig (la TU original): compilan las de port/src/os/gx
# («gx_interno.h», con -iquote de la carpeta original) y siguen sus callees de os/gx como la original.
import argparse, os, re, shlex, subprocess, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = Path(os.environ['PPCDIFF_ROOT']).resolve() if os.environ.get('PPCDIFF_ROOT') else HERE.parent


def port_start(src, after):
    """inicio de la parte del port: tras el primer «#else» de nivel superior (o tras la primera aparición de after que no
    esté en una línea «asm …»)"""
    if after:
        # RKO (14/10/26 19:52) — T5.64 (diagnostico): se salta las apariciones en las definiciones asm del bloque __MWERKS__
        # («asm void FUNC() {»). Con un ancla como «void FUNC\(.*\{$», re.search casaba primero con el asm y la mutación
        # caía en la primera aparición del #else, que podía ser de otra función (9 mutaciones mal colocadas en T5.63)
        for m in re.finditer(after, src, re.M):
            if re.match(r'[ \t]*asm\b', src[src.rfind('\n', 0, m.start()) + 1:]):
                continue
            return m.end()
        sys.exit(f'mut: --after «{after}» no aparece en la TU (fuera de las líneas asm)')
    depth = 0
    for m in re.finditer(r'^[ \t]*#[ \t]*(if|ifdef|ifndef|else|elif|endif)\b.*$', src, re.M):
        d = m.group(1)
        if d.startswith('if'):
            depth += 1
        elif d == 'endif':
            depth -= 1
        elif d == 'else' and depth == 1:
            return m.end()
    return 0   # sin #else: toda la TU


def mutate(src, old, new, n, after):
    st = port_start(src, after)
    port = src[st:]
    spans = [(m.start(), m.end()) for m in re.finditer(r'/\*.*?\*/|//[^\n]*', port, re.S)]

    def in_comment(i):
        return any(a <= i < b for a, b in spans)
    idx, k = -1, 0
    while k < n:
        idx = port.find(old, idx + 1)
        if idx < 0:
            return None, k
        if not in_comment(idx):
            k += 1
    return src[:st] + port[:idx] + new + port[idx + len(old):], k


def run_pd(func, tu, cases, extra, orig=None):
    # RKO (24/10/26 17:39) — T7.9 (P3): --tu-orig con la TU original: ppcdiff compila la copia con -iquote de la carpeta de la
    # original (las TU de port/src/os/gx incluyen «gx_interno.h») y, si es de os/gx, sigue los callees de los otros ficheros
    # como con la original
    cmd = [sys.executable, str(HERE / 'ppcdiff.py'), func, '--tu', str(tu), '--cases', str(cases)] + \
        (['--tu-orig', str(orig)] if orig else []) + extra
    r = subprocess.run(['nice', '-n', '10'] + cmd, capture_output=True, text=True, cwd=ROOT)
    out = r.stdout + r.stderr
    last = [l for l in out.splitlines() if l.startswith('ppcdiff ')]
    m = re.search(r'DISTINTOS (\d+)', last[-1]) if last else None
    # RKO (09/10/26 20:18) — T5.57: también las diferencias de la FIFO de GX (ppcdiff --fifo)
    # RKO (24/10/26 17:39) — T7.9 (P3): y las de los registros de hardware (ppcdiff --mmio registrar)
    first = next((l.strip() for l in out.splitlines()
                  if re.match(r'\s+caso \d+: (RETORNO|MEMORIA|LLAMADA|NÚMERO|FALLO|SALIDA|FIFO|MMIO)', l)), '')
    return (int(m.group(1)) if m else None), (last[-1] if last else out.strip()[-400:]), first


def unesc(s):
    return s.replace('\\n', '\n').replace('\\t', '\t')


def main():
    argv = sys.argv[1:]
    extra = []
    if '--' in argv:
        i = argv.index('--')
        argv, extra = argv[:i], argv[i + 1:]
    ap = argparse.ArgumentParser(description='pruebas de mutación con tools/ppcdiff.py')
    ap.add_argument('func')
    ap.add_argument('old', nargs='?')
    ap.add_argument('new', nargs='?')
    ap.add_argument('--tu', required=True)
    ap.add_argument('--n', type=int, default=1, help='aparición que se cambia (fuera de comentarios)')
    ap.add_argument('--batch', help='fichero con una mutación por línea (viejo<TAB>nuevo[<TAB>N[<TAB>opciones]])')
    ap.add_argument('--cases', type=int, default=500)
    ap.add_argument('--base', type=int, default=0, help='DISTINTOS de la TU sin mutar (se detecta si salen más)')
    ap.add_argument('--check-base', action='store_true', help='mide la base con la TU sin mutar antes de las mutaciones')
    ap.add_argument('--after', help='regex: la parte mutable empieza tras su primera aparición fuera de las líneas asm '
                                    '(por defecto, tras el #else)')
    ap.add_argument('--out', help='directorio de las copias (por defecto build/mut/FUNC)')
    a = ap.parse_args(argv)
    tu = Path(a.tu)
    if not tu.is_absolute():
        tu = (ROOT / tu) if (ROOT / tu).exists() else tu.resolve()
    src = tu.read_text(encoding='utf-8')
    muts = []
    if a.batch:
        for ln in Path(a.batch).read_text(encoding='utf-8').splitlines():
            if not ln.strip() or ln.lstrip().startswith('#'):
                continue
            f = ln.split('\t')
            if len(f) < 2:
                sys.exit(f'mut: línea sin tabulador: {ln!r}')
            muts.append((unesc(f[0]), unesc(f[1]), int(f[2]) if len(f) > 2 and f[2].strip() else 1,
                         shlex.split(f[3]) if len(f) > 3 else []))
    elif a.old is not None and a.new is not None:
        muts.append((unesc(a.old), unesc(a.new), a.n, []))
    else:
        sys.exit('mut: hace falta «viejo» «nuevo» o --batch')
    # RKO (10/10/26 16:46) — T5.60: --out relativo se resuelve aquí: ppcdiff corre con cwd = PPCDIFF_ROOT y, con otra raíz
    # (un árbol privado), la copia mutada no se encontraba (todas «ERROR (ppcdiff no dio resumen)»)
    out = Path(a.out).resolve() if a.out else ROOT / 'build' / 'mut' / a.func
    out.mkdir(parents=True, exist_ok=True)
    base = a.base
    if a.check_base:
        b, s, _ = run_pd(a.func, tu, a.cases, extra)
        if b is None:
            sys.exit(f'mut: la TU sin mutar no pasa: {s}')
        base = b
        print(f'base: {s}')
    bad = 0
    for i, (old, new, n, ex) in enumerate(muts):
        m, k = mutate(src, old, new, n, a.after)
        label = f'[{i}] {old!r} → {new!r}' + (f' (n.º {n})' if n != 1 else '')
        if m is None:
            print(f'{label}: NO APLICADA (solo {k} apariciones fuera de comentarios)')
            bad += 1
            continue
        copy = out / f'm{i}_{tu.name}'
        copy.write_text(m, encoding='utf-8')
        d, s, first = run_pd(a.func, copy, a.cases, extra + ex, tu)
        ok = d is not None and d > base
        bad += not ok
        verdict = 'ERROR (ppcdiff no dio resumen)' if d is None else 'DETECTADA' if ok else 'NO DETECTADA'
        print(f'{label}: {verdict} :: {s}' + (f'\n      {first}' if ok and first else ''))
        sys.stdout.flush()
    print(f'mutaciones: {len(muts)} · detectadas {len(muts) - bad} · sin detectar o sin aplicar {bad}')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
