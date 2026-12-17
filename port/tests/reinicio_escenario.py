#!/usr/bin/env python3
# RKO (17/11/26 14:54) — T8.7 (C): el reinicio en caliente en el juego de verdad (OSResetSystem → vuelta al arranque; port/src/core/reinicio.c), con el
# guion tools/pad/tarjeta_g4_reinicio_partida.pad (G4NJDA, SCON4_TARJETA=ref, nada va al disco): guardar en la tarjeta en memoria, B+X+START
# más de 30 frames → OSResetSystem(0, 0, 0) → el juego arranca otra vez y LEE la partida de la tarjeta conservada → título. Comprueba:
#   1  un solo «REINICIO 1 f=F … OSResetSystem(0, 0x0, 0) codigo=0x80000000» y el proceso acaba en el tope (código 4), sin ANCLA-FALLO;
#   2  el ancla de la partida leída (5) y la del título (6) llegan después del reinicio, y el arranque tras él tarda hasta el título lo mismo
#      que el arranque en frío (ancla 6 − F = ancla 0);
#   3  SCON4_PAD_LOG: frames continuos (sin saltos ni repetidos) con la línea «# REINICIO tras el frame F» en su sitio, y la columna 3 = R
#      (la tabla sigue inyectándose tras el reinicio);
#   4  con «ventana» (build con ventana): lo mismo con --ventana y SCON4_VENTANA_OCULTA=1 (nunca visible) y las columnas 1-7 iguales a sin ventana.
# Sin la ISO, SALTA (77). Uso: reinicio_escenario.py SCON4-CORE ISO_G4NJDA TOOLS_PAD CARPETA [ventana]   (CARPETA dentro de build/)
import os
import re
import subprocess
import sys
# RKO (11/12/26 19:37) — T10.3 (F10): el Python hijo, en modo UTF-8 si este lo está (Windows: -X utf8; port/CMakeLists.txt, SCON4_PY)
UTF8 = ["-X", "utf8"] if sys.flags.utf8_mode else []

core, iso, pad, carpeta = sys.argv[1:5]
ventana = len(sys.argv) > 5 and sys.argv[5] == "ventana"
if not os.path.isfile(iso):
    print(f"reinicio_escenario: SALTA (77): falta {iso}")
    sys.exit(77)
os.makedirs(carpeta, exist_ok=True)
fallos = 0
FRAMES = 1960


def mal(msg):
    global fallos
    fallos += 1
    print("FALLO", msg)


tabla = os.path.join(carpeta, "tabla.txt")
with open(tabla, "w") as f:
    subprocess.run([sys.executable, *UTF8, "-I", os.path.join(pad, "padgen.py"), os.path.join(pad, "tarjeta_g4_reinicio_partida.pad"), "--anclada"],
                   stdout=f, check=True)


def correr(nombre, extra_env, extra_args):
    env = dict(os.environ)
    for k in list(env):
        if k.startswith("SCON4_"):
            del env[k]
    env.update(SDL_AUDIO_DRIVER="dummy", SCON4_TARJETA="ref", SCON4_PAD_REPLAY=tabla, SCON4_PAD_LOG=os.path.join(carpeta, nombre + ".frames"),
               SCON4_PAD_HEAP="60", SCON4_UNIMPL="tolerant", SCON4_MAX_FRAMES=str(FRAMES), XDG_DATA_HOME=os.path.join(carpeta, "xdg"),
               HOME=os.path.join(carpeta, "home"))
    env.update(extra_env)
    p = subprocess.run([core, "boot", iso] + extra_args, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=1200)
    log = p.stdout.decode("utf-8", "replace")
    with open(os.path.join(carpeta, nombre + ".log"), "w") as f:
        f.write(log)
    return p.returncode, log


def comprobar(nombre, rc, log):
    if rc != 4:
        mal(f"{nombre}: código {rc} (se esperaba 4, el tope)")
    rein = re.findall(r"^REINICIO (\d+) f=(\d+) retrace=\d+ OSResetSystem\((-?\d+), (0x[0-9A-F]+), (\d+)\) codigo=(0x[0-9A-F]+)", log, re.M)
    if len(rein) != 1 or rein[0][0] != "1" or rein[0][2:] != ("0", "0x0", "0", "0x80000000"):
        mal(f"{nombre}: REINICIO {rein}")
        return None
    f_rein = int(rein[0][1])
    anc = {int(k): int(v) for k, v in re.findall(r"^ANCLA (\d+) f=(\d+)", log, re.M)}
    if "ANCLA-FALLO" in log:
        mal(f"{nombre}: ANCLA-FALLO")
    if not (5 in anc and 6 in anc and anc[5] > f_rein and anc[6] > anc[5]):
        mal(f"{nombre}: anclas {anc} con el reinicio en {f_rein}")
    elif anc[6] - f_rein != anc[0]:
        mal(f"{nombre}: del reinicio al título {anc[6] - f_rein} frames; en frío {anc[0]}")
    filas, prev, vista = [], None, False
    for l in open(os.path.join(carpeta, nombre + ".frames")):
        if l.startswith("# REINICIO"):
            vista = True
            if prev != f_rein or f"tras el frame {f_rein}:" not in l:
                mal(f"{nombre}: «{l.strip()}» tras la fila {prev}")
            continue
        if l.startswith("#"):
            continue
        c = l.split()
        fr = int(c[0])
        if prev is not None and fr != prev + 1:
            mal(f"{nombre}: el frame salta de {prev} a {fr}")
            break
        if f_rein < fr <= anc.get(6, 0) and c[2] != "R":
            mal(f"{nombre}: frame {fr} sin fila de la tabla ({c[2]})")
            break
        prev = fr
        filas.append(c[:7])
    if not vista:
        mal(f"{nombre}: falta «# REINICIO» en SCON4_PAD_LOG")
    print(f"{nombre}: reinicio en el frame {f_rein}, partida leída en el {anc.get(5)}, título en el {anc.get(6)} (en frío: {anc.get(0)}); "
          f"{len(filas)} filas")
    return filas


rc, log = correr("sin", {}, [])
a = comprobar("sin", rc, log)
if ventana:
    rc, log = correr("ventana", {"SCON4_VENTANA_OCULTA": "1", "SCON4_VENTANA_DIR": os.path.join(carpeta, "ventana")}, ["--ventana"])
    b = comprobar("ventana", rc, log)
    if a is not None and b is not None and a != b:
        k = next((i for i in range(min(len(a), len(b))) if a[i] != b[i]), min(len(a), len(b)))
        mal(f"con ventana: la fila {k} cambia: {a[k] if k < len(a) else None} frente a {b[k] if k < len(b) else None}")
print("reinicio_escenario:", "FALLO" if fallos else "OK")
sys.exit(1 if fallos else 0)
