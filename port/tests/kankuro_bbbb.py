#!/usr/bin/env python3
# RKO (10/12/26 16:23) — T9.18a (C): el fallo de Kankurou B>B>B>B (build/bugs/kankuro_bbbb): con 5B > 5B > 5B > B, el 4.º B encadena el j.B (acción 224)
# y el port lo dejaba en el suelo (y = 0) y congelado en 224 para siempre; en Dolphin salta, aterriza (29) y vuelve al reposo. Causa:
# fn_80017B20 (src/game/chr_act.c) quitaba el bit 0x40 de ChrP+0x12C (acción encadenada) justo después de ponerlo (faltaba el «else» del asm).
# Juego de verdad SIN VENTANA (scon4-core, SG4JDA) con el guion anclado tools/pad/kankuro_bbbb_sg4.pad y SCON4_FRAMEDATA. Comprueba, en el
# hueco 0 (Kankurou, pj 14): (1) la cadena 160 → 304 → 314 → 224; (2) desde el 1.er frame de 304, +0x12C lleva 0x40 (como Dolphin: 0x20040);
# (3) en el 1.er frame de 224, y > 1 (Dolphin: 8,38); (4) 224 acaba en ≤ 60 frames en 29 (aterrizaje) y luego vuelve a 1 (reposo).
# Uso: kankuro_bbbb.py SCON4-CORE ISO TOOLS_PAD CARPETA   (CARPETA dentro de la build). Sale con 77 sin la ISO de SCON4.
import os
import subprocess
import sys
# RKO (11/12/26 19:37) — T10.3 (F10): el Python hijo, en modo UTF-8 si este lo está (Windows: -X utf8; port/CMakeLists.txt, SCON4_PY)
UTF8 = ["-X", "utf8"] if sys.flags.utf8_mode else []

core, iso, pad, carpeta = sys.argv[1:5]
if not os.path.exists(iso):
    print(f"kankuro_bbbb: sin ISO ({iso}): se omite")
    sys.exit(77)
carpeta = os.path.abspath(carpeta)
os.makedirs(carpeta, exist_ok=True)
tabla = os.path.join(carpeta, "kankuro_bbbb.anc.txt")
with open(tabla, "w") as f:
    subprocess.run([sys.executable, *UTF8, "-I", os.path.join(pad, "padgen.py"), os.path.join(pad, "kankuro_bbbb_sg4.pad"), "--anclada"],
                   stdout=f, check=True)
fd = os.path.join(carpeta, "fd.tsv")
entreno = os.path.join(carpeta, "entreno_vacio.ini")
open(entreno, "w").close()
env = {k: v for k, v in os.environ.items() if not k.startswith("SCON4_")}
env.update(SCON4_PAD_REPLAY=tabla, SCON4_FRAMEDATA=fd, SCON4_UNIMPL="tolerant", SCON4_UNIMPL_MAX_CALLS="100000000",
           SCON4_MAX_FRAMES="5800", SCON4_ENTRENO_INI=entreno)
with open(os.path.join(carpeta, "err.txt"), "w") as err:
    rc = subprocess.run([core, "boot", iso], env=env, stdout=err, stderr=subprocess.STDOUT, timeout=600).returncode
if rc != 4:   # 4 = tope de frames
    print(f"kankuro_bbbb: scon4-core salió con {rc} (se esperaba 4, el tope de frames): {carpeta}/err.txt")
    sys.exit(1)

filas = []   # (frame, curso, fa, y, f12c) del hueco 0
with open(fd) as f:
    for linea in f:
        c = linea.rstrip("\n").split("\t")
        if linea.startswith("#") or c[0] == "frame" or c[2] != "0":
            continue
        if c[3] != "14":
            print(f"kankuro_bbbb: el hueco 0 no es Kankurou (pj {c[3]})")
            sys.exit(1)
        filas.append((int(c[0]), int(c[13]), int(c[16]), float(c[20]), int(c[28], 16)))
fallos = []
tramos = []   # (acción, índice de su 1.ª fila)
for i, r in enumerate(filas):
    if not tramos or tramos[-1][0] != r[1]:
        tramos.append((r[1], i))
cad = [a for a, _ in tramos]
k = next((j for j in range(len(cad) - 3) if cad[j:j + 4] == [160, 304, 314, 224]), None)
if k is None:
    print(f"kankuro_bbbb: no sale la cadena 160 → 304 → 314 → 224 (acciones: {cad})")
    sys.exit(1)
i304, i224 = tramos[k + 1][1], tramos[k + 3][1]
if not filas[i304][4] & 0x40:
    fallos.append(f"+0x12C sin 0x40 en el 1.er frame de 304 (frame {filas[i304][0]}: {filas[i304][4]:#x}; Dolphin 0x20040)")
if filas[i224][3] <= 1.0:
    fallos.append(f"j.B (224) sin salto: y = {filas[i224][3]:.2f} en su 1.er frame (frame {filas[i224][0]}; Dolphin 8.38)")
sig = cad[k + 4:k + 6]
dur = (tramos[k + 4][1] - i224) if len(tramos) > k + 4 else len(filas) - i224
if sig[:2] != [29, 1] or dur > 60:
    fallos.append(f"224 no acaba bien: dura {dur} frames y sigue con {sig} (se espera ≤ 60 y [29, 1]: aterrizaje y reposo)")
for m in fallos:
    print("kankuro_bbbb: FALLA:", m)
if fallos:
    sys.exit(1)
print(f"kankuro_bbbb: bien: 160 → 304 → 314 → 224 (frame {filas[i224][0]}, y = {filas[i224][3]:.2f}) → 29 → 1 en {dur} frames de 224")
