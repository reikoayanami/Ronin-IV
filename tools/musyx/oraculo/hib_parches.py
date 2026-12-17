#!/usr/bin/env python3
# RKO (18/11/26 23:32) — T8.10 (A): pasado de build/t89/c/ a tools/musyx/oraculo/ sin cambios (lo usa hibconstruir.sh).
# RKO (18/11/26 20:39) — T8.9 (C), SOLO ÁRBOL PRIVADO: aplica hibrido.patch y hibrido_scon4.diff fichero a fichero sobre la copia recién sincronizada
# (los ficheros que crea el parche se crean desde un fichero vacío cada vez; el hunk de port/CMakeLists.txt ya no aplica: lo hace hib_prep.py).
# Uso: hib_parches.py ARBOL PARCHE…
import os, re, subprocess, sys
arbol = sys.argv[1]
creados = set()
for parche in sys.argv[2:]:
    trozos, cur = [], None
    for l in open(parche, encoding='utf-8'):
        if l.startswith('diff ') or l.startswith('--- '):
            if l.startswith('--- ') and cur is not None and cur[-1].startswith('diff '):
                cur.append(l); continue
            cur = [l]; trozos.append(cur)
        elif cur is not None:
            cur.append(l)
    for t in trozos:
        mas = next(x for x in t if x.startswith('+++ '))
        menos = next(x for x in t if x.startswith('--- '))
        ruta = re.sub(r'^b/', '', mas[4:].split('\t')[0].strip())
        if ruta == 'port/CMakeLists.txt':
            print('saltado', ruta); continue
        nuevo = '1970-01-01' in menos
        dst = os.path.join(arbol, ruta)
        ent = dst
        if nuevo:
            ent = os.path.join(os.environ.get('TMPDIR', arbol), 'hib_vacio')
            open(ent, 'w').close()
        if nuevo: creados.add(ruta)
        tmp = dst + '.hibtmp'
        r = subprocess.run(['patch', '-s', '-p1', '--no-backup-if-mismatch', '-r', '-', '-o', tmp, ent], input=''.join(t), text=True, capture_output=True)
        if r.returncode != 0:
            print('FALLA', ruta, r.stdout, r.stderr); sys.exit(1)
        os.replace(tmp, dst)
        print('ok', ruta, '(nuevo)' if nuevo else '')
