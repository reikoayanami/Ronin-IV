#!/usr/bin/env python3
# RKO (13/11/26 19:32) — T7.23 (B): copia de build/t723/b/herr/validar.py como herramienta del repo.
# RKO (13/11/26 19:18) — T7.23 (B): ¿predice el visor si el agarre conecta? Para cada Y nueva del hueco H (ent_nueva & 0x200 en la
# fila F de SCON4_FRAMEDATA), la fila «agar» de SCON4_FRAMEDATA_EXTRA del frame F − 1 (el estado que verá la lógica del frame F) frente
# a lo que hizo el juego en F: conectó = el atacante pasa a agarrar (+0x128 & 0x40000000) y el rival a una acción ≥ 0x1000.
# Con los dos pidiendo el agarre en el mismo frame y la misma predicción (ka == kb ≠ 0), throw_logic los anula: «choque».
# Uso: fd_agarre.py SALIDA.fd.tsv SALIDA.x.tsv [HUECO]
import sys
fd, ex = sys.argv[1], sys.argv[2]; H = int(sys.argv[3]) if len(sys.argv) > 3 else 0
filas = {}; hd = None
for ln in open(fd):
    if ln.startswith('#'): continue
    c = ln.rstrip('\n').split('\t')
    if hd is None: hd = {k: i for i, k in enumerate(c)}; continue
    filas[(int(c[0]), int(c[2]))] = c
ag = {}; ha = None
for ln in open(ex):
    if ln.startswith('# agar'): ha = {k: i for i, k in enumerate(ln.rstrip('\n')[2:].split('\t'))}; continue
    if not ln.startswith('agar'): continue
    c = ln.rstrip('\n').split('\t')
    ag[(int(c[1]), int(c[2]))] = c
MOT = ['conecta','sin_rival','sin_entrada','no_puede','lejos','angulo','no_agarrable','tipo']
def g(c, k, h=hd): return c[h[k]]
ok = mal = 0
print('frame\tdist\tang\trango\tpred\tmotivo\ten_rango\tjuego\taccion\trival_acc\tok')
for (fr, h), c in sorted(filas.items()):
    if h != H or not (int(g(c, 'ent_nueva'), 16) & 0x200): continue
    p = ag.get((fr - 1, H))
    if p is None: print(fr, 'sin fila agar'); continue
    riv = int(g(p, 'rival', ha)); rc = filas.get((fr, riv))
    # RKO (13/11/26 20:31) — T7.23 (orq): una Y pulsada MIENTRAS ya agarra (sesión del usuario, frame 15087) no es un agarre nuevo:
    # conecta solo si en F − 1 aún no agarraba
    cp = filas.get((fr - 1, H))
    ya = cp is not None and (int(g(cp, 'f128'), 16) & 0x40000000) != 0
    conecto = not ya and (int(g(c, 'f128'), 16) & 0x40000000) != 0 and rc is not None and int(g(rc, 'curso')) >= 0x1000
    pred = int(g(p, 'conecta', ha)) == 1
    # throw_logic: si el rival también pide su agarre en F y los dos dan lo mismo (ka == kb ≠ 0), se anulan los dos
    pr = ag.get((fr - 1, riv)); choque = False
    if rc is not None and (int(g(rc, 'ent_nueva'), 16) & 0x200) and pr is not None and int(g(pr, 'rival', ha)) == H:
        if int(g(pr, 'conecta', ha)) == int(g(p, 'conecta', ha)) != 0: pred = False; choque = True
    bien = pred == conecto; ok += bien; mal += not bien
    print(f"{fr}\t{g(p,'dist',ha)}\t{g(p,'ang',ha)}\t{g(p,'rango',ha)}\t{g(p,'conecta',ha)}\t{MOT[int(g(p,'motivo',ha))] + (' (choque: se anulan)' if choque else '')}\t{g(p,'en_rango',ha)}\t"
          f"{'conecta' if conecto else 'falla'}\t{g(c,'curso')}\t{g(rc,'curso') if rc else '-'}\t{'OK' if bien else 'MAL'}")
print(f'# {ok} aciertos, {mal} fallos')
