#!/usr/bin/env python3
# RKO (22/10/26 20:32) — T7.3: el asistente (scon4-mando) con un mando virtual de SDL que pulsa solo, sin abrir los
# mandos reales: `asignar --virtual` sobre un mandos.ini con comentarios y otras secciones (que tienen que quedar igual),
# después `lista --virtual` (le toca el perfil nuevo) y `probar --virtual` (el puerto 1 es el virtual).
# Uso: mando_asignar.py SCON4-MANDO CARPETA   (CARPETA dentro de build/)
import os
import subprocess
import sys

mando, carpeta = sys.argv[1], sys.argv[2]
os.makedirs(carpeta, exist_ok=True)
ini = os.path.join(carpeta, "mandos.ini")
previo = ("# RKO — mandos.ini de la prueba mando_asignar: estas líneas tienen que quedar igual\n"
          "[general]\nsocd = neutro   # comentario en línea\n\n"
          "[perfil \"otro\"]\ndispositivo = 1234:5678\nA = sur\n\n# --- jugadores ---\n")
with open(ini, "w") as f:
    f.write(previo)
env = dict(os.environ, SCON4_MANDOS=ini)
fallos = []


def corre(*args, timeout=120):
    r = subprocess.run([mando, *args], capture_output=True, text=True, timeout=timeout, env=env, stdin=subprocess.DEVNULL)
    print(f"$ scon4-mando {' '.join(args)}  → {r.returncode}")
    print(r.stdout)
    if r.stderr.strip():
        print(r.stderr)
    return r


r = corre("asignar", "--virtual", "--fichero", ini, "--perfil", "virtual (asistente)", "--jugador", "1", "--paso", "3")
if r.returncode != 0:
    fallos.append(f"asignar salió con {r.returncode}")
texto = open(ini).read()
if not texto.startswith(previo):
    fallos.append("asignar no ha conservado el principio del fichero")
esperado = ["[perfil \"virtual (asistente)\"]", "dispositivo = 5343:0001", "tipo = gamepad", "A = sur", "B = oeste",
            "X = este", "Y = norte", "Z = rb", "L = lt", "R = rt", "START = start",
            "stick.arriba = cruceta.arriba", "stick.derecha = cruceta.derecha", "stick = izq", "c = der",
            "L.analogico = lt", "R.analogico = rt", "[jugador.1]", "dispositivo = 5343:0001"]
for e in esperado:
    if e + "\n" not in texto:
        fallos.append(f"falta «{e}» en el mandos.ini escrito")
if "Comprobado" not in r.stdout:
    fallos.append("asignar no ha comprobado el fichero")

r = corre("lista", "--virtual", "--fichero", ini, "--segundos", "0.2")
if r.returncode != 0 or "perfil: «virtual (asistente)»" not in r.stdout:
    fallos.append("lista no da el perfil nuevo al mando virtual")

r = corre("probar", "--virtual", "--fichero", ini, "1")
if r.returncode != 0 or "P1 «scon4 mando virtual 1»" not in r.stdout:
    fallos.append("probar no pone el mando virtual en el puerto 1")

if fallos:
    print("FALLOS:\n  " + "\n  ".join(fallos))
    sys.exit(1)
print("mando_asignar: OK")
