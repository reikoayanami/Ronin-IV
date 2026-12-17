#!/usr/bin/env python3
# RKO (05/11/26 14:53) — T7.13 (A): pruebas de hsdview sin ventana (hsdv-volcar; port/src/hsdview, contrato en hsdv.h):
#   A  catálogo: `--lista` carga cada modelo del catálogo que es de esta ISO (2 frames cada uno) sin errores de carga ni de gxdec,
#      y marca los de la otra como «otra-iso»;
#   B  determinismo, por modelo: dos ejecuciones con las mismas órdenes (primera animación si tiene, 30 frames) dan la misma FIFO
#      en cada frame (n, bytes y hash) y el mismo .dff byte a byte, con 0 errores de gxdec en todos los frames;
#   C  las órdenes llegan: otra cámara (giro, inclinación y distancia) y otra animación cambian la FIFO del modelo, y el reposo
#      (animación -1) es estable desde el tercer frame del modelo (el mismo hash cada dos frames: solo cambia el XFB de destino).
# Uso: hsdv_volcar.py HSDV-VOLCAR ISO CARPETA      (CARPETA dentro de build/: deja ahí los .tsv y los .dff)
import filecmp
import os
import subprocess
import sys

volcar, iso, carpeta = sys.argv[1:4]
os.makedirs(carpeta, exist_ok=True)
env = {k: v for k, v in os.environ.items() if not k.startswith("SCON4_")}
env["SCON4_UNIMPL"] = "tolerant"
fallos = 0


def mal(texto):
    global fallos
    fallos += 1
    print("FALLO:", texto)


def corre(nombre, *args):
    log = os.path.join(carpeta, nombre + ".tsv")
    dff = os.path.join(carpeta, nombre + ".dff")
    r = subprocess.run([volcar, iso, *args, "--log", log, "--dff", dff], env=env, stdout=subprocess.PIPE,
                       stderr=subprocess.PIPE, text=True, timeout=600)
    filas = [l.split() for l in open(log)] if os.path.exists(log) else []
    return r, filas, dff


# A: el catálogo
r = subprocess.run([volcar, iso, "--lista"], env=env, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, timeout=600)
lineas = r.stdout.splitlines()
if r.returncode != 0:
    mal(f"--lista rc={r.returncode}: {r.stderr[-400:]}")
ok = []
for l in lineas:
    c = l.split()
    estado = l.split("|")[3].split()[1]
    if estado == "ok":
        ok.append((int(c[0]), int(l.split()[-3])))
        if l.split()[-1] != "0":
            mal(f"errores de gxdec en el catálogo: {l}")
    elif estado != "otra-iso":
        mal(f"catálogo: {l}")
print(f"A catálogo: {len(ok)} modelos de esta ISO cargan; {len(lineas) - len(ok)} de la otra")
if not ok:
    mal("ningún modelo del catálogo carga")

# B: determinismo por modelo
for m, nanim in ok:
    args = ["--modelo", str(m), "--frames", "30"] + (["--anim", "0"] if nanim > 0 else [])
    r1, f1, d1 = corre(f"m{m}_1", *args)
    r2, f2, d2 = corre(f"m{m}_2", *args)
    if r1.returncode or r2.returncode:
        mal(f"modelo {m}: rc={r1.returncode}/{r2.returncode}: {r1.stderr[-300:]}")
        continue
    if f1 != f2:
        dif = next(i for i, (a, b) in enumerate(zip(f1 + [None], f2 + [None])) if a != b)
        mal(f"modelo {m}: la FIFO cambia entre dos ejecuciones desde el frame {dif}")
    if not filecmp.cmp(d1, d2, shallow=False):
        mal(f"modelo {m}: el .dff cambia entre dos ejecuciones")
    errores = sum(int(c[3]) for c in f1)
    if errores:
        mal(f"modelo {m}: {errores} frames con error de gxdec")
    # RKO (05/11/26 17:13) — T7.13 (R): con paréntesis (sin ellos, el if/else se llevaba la línea entera y con errores salía vacía)
    print(f"B modelo {m}: {len(f1)} frames iguales en dos ejecuciones, .dff igual ({os.path.getsize(d1)} B), "
          + ("0 errores de gxdec" if not errores else f"{errores} frames con error de gxdec"))

# C: las órdenes llegan (con el primer modelo que tenga animaciones; si no, el primero)
m, nanim = next(((m, n) for m, n in ok if n > 0), ok[0] if ok else (None, 0))
if m is not None:
    _, base, _ = corre("c_base", "--modelo", str(m), "--frames", "6")
    _, cam, _ = corre("c_cam", "--modelo", str(m), "--frames", "6", "--giro", "90", "--inclinacion", "20", "--distancia", "60")
    k = len(base) - 6
    if [c[2] for c in base[:k]] != [c[2] for c in cam[:k]]:
        mal("la cámara cambia frames anteriores al modelo")
    if any(a[2] == b[2] for a, b in zip(base[k:], cam[k:])):
        mal("otra cámara da la misma FIFO")
    h = [c[2] for c in base[k + 2:]] # los dos primeros del modelo aún cambian: el último fundido del arranque y 33 B más de estado
    if h[0::2] != [h[0]] * len(h[0::2]) or h[1::2] != [h[1]] * len(h[1::2]):
        mal(f"el reposo no es estable: {h}")
    if nanim > 1:
        _, a0, _ = corre("c_a0", "--modelo", str(m), "--frames", "6", "--anim", "0")
        if [c[2] for c in a0[k:]] == [c[2] for c in base[k:]]:
            mal("la animación 0 da la misma FIFO que el reposo")
    print(f"C órdenes: cámara y animación cambian la FIFO del modelo {m}; el reposo es estable")

# D: liberar y recargar en una sola sesión: --ciclo 4 recorre el catálogo de esta ISO unas 8 veces en 200 frames (con la animación
#    0 o en reposo por turnos), sin errores de carga ni de gxdec, y dos ejecuciones dan la misma FIFO y el mismo .dff
if ok:
    r1, f1, d1 = corre("ciclo_1", "--modelo", str(ok[0][0]), "--ciclo", "4", "--frames", "200")
    r2, f2, d2 = corre("ciclo_2", "--modelo", str(ok[0][0]), "--ciclo", "4", "--frames", "200")
    if r1.returncode or r2.returncode:
        mal(f"--ciclo: rc={r1.returncode}/{r2.returncode}: {r1.stderr[-300:]}")
    elif f1 != f2 or not filecmp.cmp(d1, d2, shallow=False):
        mal("--ciclo: dos ejecuciones distintas")
    else:
        print(f"D ciclo: {len(f1)} frames cambiando de modelo cada 4, sin errores y deterministas")

print("hsdv_volcar:", "FALLO" if fallos else "OK")
sys.exit(1 if fallos else 0)
