#!/usr/bin/env python3
# RKO (29/10/26 08:58) — T5.76 (A): «lo que ve MWCC» de un .c/.h: quita las ramas que MWCC no compila (#else de
# `#if defined(__MWERKS__)`, ramas de TARGET_PC/GMEM_TARGET_PC/__GNUC__/__clang__) y deja el resto tal cual (incluidas las líneas
# comunes fuera de cualquier #if). Condiciones desconocidas: se conservan las dos ramas y sus directivas. Basado en
# build/t575/rev/mwview.py (revisor de T5.75), con --diff para comprobar que un tramo que porta C del port NO ha tocado la parte
# que compila MWCC (la sección del DOL): si la vista MWCC es igual, el .o de MWCC no cambia (salvo __FILE__/__LINE__, que el
# código común no usa: gmem.h solo los usa en el port).
# Uso:
#   tools/mwview.py FICHERO                       imprime la vista MWCC (o - para stdin)
#   tools/mwview.py --diff [REV] [FICHERO…]        árbol de trabajo frente a REV (HEAD por defecto); sin ficheros, los .c/.cpp/.h
#                                                  de src/ e include/ que cambian frente a REV (y los nuevos sin versionar)
#   tools/mwview.py --de REV1 --a REV2 [FICHERO…]  dos revisiones (sin ficheros: los que cambian entre ellas en src/ e include/)
#   -q: solo el resumen por fichero, sin el diff;  --normalizar: sin comentarios, espacios ni líneas vacías (para ver si un
#   cambio de la vista MWCC es solo de comentarios; el resultado estricto es el de sin --normalizar)
# Salida: «igual» / «DISTINTA» / «nuevo» / «borrado» por fichero y el diff unificado; código 0 si todas son iguales, 1 si no.
import argparse, difflib, os, re, subprocess, sys
R = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))

DEF = {'__MWERKS__': True, 'TARGET_PC': False, 'GMEM_TARGET_PC': False, '__GNUC__': False, '__clang__': False}

def ev(cond):
    c = cond.strip()
    c = re.sub(r'/\*.*?\*/', '', c).strip()
    c = re.sub(r'//.*', '', c).strip()
    m = re.fullmatch(r'defined\s*\(?\s*(\w+)\s*\)?', c)
    if m and m.group(1) in DEF: return DEF[m.group(1)]
    m = re.fullmatch(r'!\s*defined\s*\(?\s*(\w+)\s*\)?', c)
    if m and m.group(1) in DEF: return not DEF[m.group(1)]
    return None  # desconocida

def view(lines):
    out = []
    stack = []  # (activo_padre, estado) estado: True=rama MWCC, False=rama no MWCC, None=desconocida; ya_tomada
    def active():
        return all(s[0] is not False for s in stack)
    for ln in lines:
        s = ln.strip()
        m = re.match(r'#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)', s)
        if m:
            d, rest = m.group(1), m.group(2)
            if d in ('if', 'ifdef', 'ifndef'):
                if d == 'ifdef': v = DEF.get(rest.strip().split()[0]) if rest.strip() else None
                elif d == 'ifndef':
                    v = DEF.get(rest.strip().split()[0]) if rest.strip() else None
                    v = None if v is None else (not v)
                else: v = ev(rest)
                stack.append([v, v is True])
                if v is None and active(): out.append(ln)
                continue
            if d == 'elif':
                top = stack[-1]
                if top[0] is None:
                    if active_outer(stack): out.append(ln)
                    continue
                v = ev(rest)
                if top[1]: top[0] = False
                else:
                    top[0] = v
                    if v: top[1] = True
                continue
            if d == 'else':
                top = stack[-1]
                if top[0] is None:
                    if active_outer(stack): out.append(ln)
                    continue
                top[0] = not top[1]
                top[1] = True
                continue
            if d == 'endif':
                top = stack.pop()
                if top[0] is None and active(): out.append(ln)
                continue
        if active(): out.append(ln)
    return out

def active_outer(stack):
    return all(s[0] is not False for s in stack[:-1])


def git(*args, check=True):
    p = subprocess.run(['git', '-C', R] + list(args), capture_output=True, text=True, errors='surrogateescape')
    if check and p.returncode: sys.exit(f"git {' '.join(args)}: {p.stderr.strip()}")
    return p


def es_rev(s):
    return git('rev-parse', '--verify', '--quiet', s + '^{commit}', check=False).returncode == 0


def texto(rev, ruta):
    """Contenido del fichero en REV (None = árbol de trabajo); None si no existe."""
    if rev is None:
        p = os.path.join(R, ruta)
        return open(p, encoding='utf-8', errors='surrogateescape').read() if os.path.exists(p) else None
    g = git('show', f'{rev}:{ruta}', check=False)
    return g.stdout if g.returncode == 0 else None


def normalizar(lineas):
    t = re.sub(r'/\*.*?\*/', ' ', ''.join(lineas), flags=re.S)
    t = re.sub(r'//[^\n]*', '', t)
    return [' '.join(l.split()) + '\n' for l in t.splitlines() if l.strip()]


def cambiados(rev1, rev2):
    pat = ['--', 'src', 'include']
    if rev2 is None:
        fs = git('diff', '--name-only', rev1, *pat).stdout.split()
        fs += git('ls-files', '--others', '--exclude-standard', *pat[1:]).stdout.split()
    else:
        fs = git('diff', '--name-only', rev1, rev2, *pat).stdout.split()
    return sorted({f for f in fs if f.endswith(('.c', '.cpp', '.h'))})


def main():
    ap = argparse.ArgumentParser(description='Vista MWCC de un fuente y comparación entre versiones.')
    ap.add_argument('ficheros', nargs='*')
    ap.add_argument('--diff', nargs='?', const='HEAD', metavar='REV')
    ap.add_argument('--de', metavar='REV1')
    ap.add_argument('--a', metavar='REV2')
    ap.add_argument('-q', action='store_true')
    ap.add_argument('--normalizar', action='store_true')
    a = ap.parse_args()
    if a.diff is None and a.de is None:
        if len(a.ficheros) != 1: ap.error('sin --diff ni --de: un solo FICHERO')
        f = a.ficheros[0]
        txt = sys.stdin.read() if f == '-' else open(f, encoding='utf-8', errors='surrogateescape').read()
        sys.stdout.write(''.join(view(txt.splitlines(True))))
        return 0
    fich = list(a.ficheros)
    if a.de is not None:
        if a.diff is not None: ap.error('--diff y --de no van juntos')
        r1, r2 = a.de, a.a or 'HEAD'
    else:
        r1, r2 = a.diff, None
        if not es_rev(r1) and os.path.exists(r1):   # «--diff fichero.c»: el fichero no es una revisión
            fich.insert(0, r1); r1 = 'HEAD'
    for r in (r1, r2):
        if r is not None and not es_rev(r): sys.exit(f'no es una revisión: {r}')
    rel = []
    for f in fich:
        p = os.path.abspath(f)
        rel.append(os.path.relpath(p, R) if p.startswith(R + os.sep) else f)
    if not rel: rel = cambiados(r1, r2)
    n2 = r2 or 'árbol'
    ndist = 0
    for f in rel:
        x, y = texto(r1, f), texto(r2, f)
        if x is None and y is None: print(f'{f}: no existe en {r1} ni en {n2}'); ndist += 1; continue
        vx = view(x.splitlines(True)) if x is not None else []
        vy = view(y.splitlines(True)) if y is not None else []
        if a.normalizar: vx, vy = normalizar(vx), normalizar(vy)
        if vx == vy:
            print(f'{f}: igual (vista MWCC sin cambios)'); continue
        ndist += 1
        est = 'nuevo' if x is None else 'borrado' if y is None else 'DISTINTA'
        d = list(difflib.unified_diff(vx, vy, f'{r1}:{f} (MWCC)', f'{n2}:{f} (MWCC)'))
        print(f'{f}: {est} ({sum(1 for l in d if l[:1] in "+-" and l[:3] not in ("+++", "---"))} líneas)')
        if not a.q: sys.stdout.write(''.join(l if l.endswith('\n') else l + '\n' for l in d))
    print(f'# {len(rel)} ficheros, {ndist} con la vista MWCC distinta ({r1} → {n2}{", normalizada" if a.normalizar else ""})')
    return 1 if ndist else 0


if __name__ == '__main__':
    sys.exit(main())
