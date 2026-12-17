#!/usr/bin/env python3
# RKO (12/11/26 18:57) — T7.21b (B): el asistente de asignar botones en pantalla (port/src/gfx/entreno_asistente.cpp) en el juego de verdad, con
# la ventana OCULTA y un mando VIRTUAL de SDL que reproduce una tabla (fuente «vivo»; necesita la ISO y Vulkan: opcional en ctest, como
# «interfaz»). En la pausa del frame P un guion (SCON4_MANDO_ATAJOS) abre el menú en «Mandos» (F8), elige el mando 1, «Empezar», y el
# asistente lo pulsa él mismo (SCON4_ASISTENTE_VIRTUAL=1) con A = oeste y B = sur (SCON4_ASIGNAR_PULSA; lo demás, lo de su perfil).
#   A  la referencia: sin menú ni asistente.
#   D  el asistente entero en la pausa y «Descartar»: los 16 botones pulsados en la pausa NO llegan al juego → SCON4_PAD_LOG y
#      capturas canónicas IGUALES que A (de principio a fin).
#   B  el asistente entero y «Guardar» (con SCON4_PAD_RECORD y las composiciones de la pausa): (1) el mandos.ini sale IGUAL, byte a
#      byte, que el de `scon4-mando asignar --virtual --perfil «el suyo»` con las mismas pulsaciones sobre el mismo fichero; (2) hasta
#      el frame P−1, SCON4_PAD_LOG y capturas iguales que A; (3) lo que recibe el juego desde P es lo de A con A y B cambiados en el
#      puerto 1 (el perfil nuevo, recargado en caliente: el mando sigue en P1) y nada más: la fila de B = la de A con los bits A↔B.
#   C  la grabación de B reproducida como guion (SCON4_PAD_REPLAY, sin mando ni pausa): SCON4_PAD_LOG y capturas iguales que B
#      (el juego de B es el de esas entradas: el menú y el asistente no tocan la simulación).
# Uso: asistente_juego.py SCON4-CORE ISO TOOLS_PAD CARPETA SCON4-MANDO [TABLA FRAMES P]   (CARPETA dentro de build/; TABLA: .pad o .tsv)
import hashlib
import os
import shutil
import subprocess
import sys

core, iso, pad, carpeta, mando = sys.argv[1:6]
tabla_src = sys.argv[6] if len(sys.argv) > 6 else os.path.join(pad, "vscom.pad")
frames = int(sys.argv[7]) if len(sys.argv) > 7 else 2700
P = int(sys.argv[8]) if len(sys.argv) > 8 else 2400
os.makedirs(carpeta, exist_ok=True)
tabla = os.path.join(carpeta, "tabla.tsv")
if tabla_src.endswith(".pad"):
    with open(tabla, "w") as f:
        subprocess.run([sys.executable, os.path.join(pad, "padgen.py"), tabla_src], stdout=f, check=True)
else:
    shutil.copyfile(tabla_src, tabla)
PERFIL = "Señor Ñandú (práctica)"
INI0 = ("# RKO — mandos.ini de la prueba «asistente_juego»: el mando virtual 1 en el puerto 1; estas líneas no cambian\n"
        "[general]\nsocd = neutro   # comentario en línea\n\n"
        f"[perfil \"{PERFIL}\"]   # el asistente reescribe solo esta sección\ndispositivo = 5343:0001\ntipo = gamepad\n"
        "A = sur\nB = oeste\nX = este\nY = norte\nZ = rb\nSTART = start\nL = lt\nR = rt\n"
        "cruceta.arriba = cruceta.arriba\ncruceta.abajo = cruceta.abajo\n"
        "cruceta.izquierda = cruceta.izquierda\ncruceta.derecha = cruceta.derecha\n"
        "stick = izq\nc = der\nL.analogico = lt\nR.analogico = rt\n\n"
        "# --- los jugadores ---\n[jugador.1]\ndispositivo = 5343:0001\n")
PULSA = ("oeste,sur,este,norte,rb,lt,rt,start,izq.arriba,izq.abajo,izq.izquierda,izq.derecha,"
         "der.arriba,der.abajo,der.izquierda,der.derecha")
LOTE = f"{P - 100}-{P}/50,{P - 2}-{P},{P + 1}-{min(frames - 10, P + 250)}/50"
# el guion: pausa, «asignar» (F8: el menú en «Mandos»), elegir el mando 1 y «Empezar»; el «nada» espera a que acaben los 16 pasos
# (mientras el asistente captura, solo pasan las «m.*»); luego Guardar (B) o Descartar (D), volver a la lista, cerrar el menú y seguir
comun = [f"{P}:pausa", f"{P}:asignar", f"{P}:m.aceptar", f"{P}:m.aceptar", f"{P}:nada"]
guion = {"B": comun + [f"{P}:m.aceptar", f"{P}:nada", f"{P}:m.aceptar", f"{P}:menu", f"{P}:pausa"],
         "D": comun + [f"{P}:m.der", f"{P}:m.aceptar", f"{P}:nada", f"{P}:menu", f"{P}:pausa"]}
base = {k: v for k, v in os.environ.items() if not k.startswith("SCON4_")}
base.update(SCON4_UNIMPL="tolerant", SCON4_UNIMPL_MAX_CALLS="100000000", SCON4_MAX_FRAMES=str(frames), SCON4_PAD_HEAP="60",
            SCON4_MANDO_RITMO="0", SCON4_VENTANA_OCULTA="1", SCON4_VENTANA_LOTE=LOTE,
            SCON4_ENTRENO_INI=os.path.join(carpeta, "entreno.ini"))
pre = ["setarch", os.uname().machine, "-R"] if shutil.which("setarch") else []
fallos = []


def corre(nombre, **var):
    d = os.path.join(carpeta, nombre)
    os.makedirs(os.path.join(d, "cap"), exist_ok=True)
    os.makedirs(os.path.join(d, "anterior"), exist_ok=True)
    for viejo in os.listdir(os.path.join(d, "cap")):  # una pasada anterior no puede dar por buena esta
        os.replace(os.path.join(d, "cap", viejo), os.path.join(d, "anterior", viejo))
    env = dict(base, SCON4_PAD_LOG=os.path.join(d, "pad.log"), SCON4_VENTANA_DIR=os.path.join(carpeta, "datos"),
               SCON4_VENTANA_CAPTURAS=os.path.join(d, "cap"), SCON4_UNIMPL_REPORT=os.path.join(d, "unimpl.tsv"), **var)
    with open(os.path.join(d, "log"), "w") as log:
        try:
            rc = subprocess.run(pre + [core, "boot", iso, "--ventana"], env=env, stdout=log, stderr=subprocess.STDOUT, timeout=600).returncode
        except subprocess.TimeoutExpired:
            rc = -1
    texto = open(os.path.join(d, "log"), errors="replace").read()
    print(f"{nombre}: salida {rc}")
    if rc != 4 or f"tope de {frames} frames" not in texto:
        fallos.append(f"{nombre}: no llegó al tope de frames (salida {rc})")
    return d, texto


def filas_log(d):
    """SCON4_PAD_LOG → {frame: línea}"""
    r = {}
    for ln in open(os.path.join(d, "pad.log")):
        if ln.startswith("#") or not ln.strip():
            continue
        r[int(ln.split()[0])] = ln
    return r


def filas_tabla(ruta):
    r = {}
    for ln in open(ruta):
        if ln.startswith("#") or not ln.strip():
            continue
        p = ln.split()
        r[int(p[0], 16)] = [int(x, 16) for x in p[1:]]
    return r


def md5(ruta):
    return hashlib.md5(open(ruta, "rb").read()).hexdigest()


def capturas(d):
    c = os.path.join(d, "cap")
    return {n: md5(os.path.join(c, n)) for n in os.listdir(c) if n.endswith(".png") and "_sobre" not in n and "_pausa" not in n}


def num(n):
    return int(n.split("_f")[1].split(".")[0].split("_")[0])


ini = {k: os.path.join(carpeta, f"mandos_{k}.ini") for k in "ABCD"}
for k in "ABD":
    with open(ini[k], "w") as f:
        f.write(INI0)
ini_t = os.path.join(carpeta, "mandos_terminal.ini")
with open(ini_t, "w") as f:
    f.write(INI0)

# la terminal, con las mismas pulsaciones
r = subprocess.run([mando, "asignar", "--virtual", "--fichero", ini_t, "--perfil", PERFIL, "--paso", "3"], capture_output=True, text=True,
                   env=dict(base, SCON4_MANDOS=ini_t, SCON4_ASIGNAR_PULSA=PULSA), stdin=subprocess.DEVNULL, timeout=120)
open(os.path.join(carpeta, "terminal.out"), "w").write(r.stdout + r.stderr)
if r.returncode != 0 or "Comprobado" not in r.stdout:
    fallos.append(f"scon4-mando asignar --virtual salió con {r.returncode}")

viv = dict(SCON4_MANDO_VIRTUAL=tabla)
dA, tA = corre("A", SCON4_MANDOS=ini["A"], **viv)
dD, tD = corre("D", SCON4_MANDOS=ini["D"], SCON4_ASISTENTE_VIRTUAL="1", SCON4_ASIGNAR_PULSA=PULSA,
               SCON4_MANDO_ATAJOS=",".join(guion["D"]), **viv)
grab = os.path.join(carpeta, "B", "grabacion.tsv")
os.makedirs(os.path.dirname(grab), exist_ok=True)
dB, tB = corre("B", SCON4_MANDOS=ini["B"], SCON4_ASISTENTE_VIRTUAL="1", SCON4_ASIGNAR_PULSA=PULSA,
               SCON4_MANDO_ATAJOS=",".join(guion["B"]), SCON4_PAD_RECORD=grab, SCON4_VENTANA_SOBRE_CAPTURAS="1",
               SCON4_VENTANA_PAUSA_IMAGEN="1", SCON4_VENTANA_VISOR="todo", **viv)
dC, tC = corre("C", SCON4_PAD_REPLAY=grab)

lA, lB, lC, lD = (filas_log(d) for d in (dA, dB, dC, dD))
cA, cB, cC, cD = (capturas(d) for d in (dA, dB, dC, dD))
# D = A entero
if lD != lA:
    pr = min((k for k in lA if lA.get(k) != lD.get(k)), default=None)
    fallos.append(f"D (asistente y Descartar): SCON4_PAD_LOG distinto de A (primer frame distinto: {pr})")
if cD != cA or not cA:
    fallos.append(f"D: capturas canónicas distintas de A ({sorted(n for n in cA if cA[n] != cD.get(n))})")
if "descartado" not in tD:
    fallos.append("D no dice «descartado»")
if open(ini["D"]).read() != INI0:
    fallos.append("D: el mandos.ini ha cambiado (se descartó)")
# B: el fichero, igual que el de la terminal
if open(ini["B"]).read() != open(ini_t).read():
    fallos.append(f"B: el mandos.ini no es el de la terminal (diff {ini['B']} {ini_t})")
for trozo in (f"perfil «{PERFIL}» escrito en", "mandos.ini releído", f"jugador 1: «scon4 mando virtual 1» → perfil «{PERFIL}»"):
    if trozo not in tB:
        fallos.append(f"B no dice «{trozo}»")
# B hasta P−1 = A; desde P, lo de A con A↔B en el puerto 1
pre_dist = [k for k in lA if k < P and lA.get(k) != lB.get(k)]
if pre_dist:
    fallos.append(f"B: SCON4_PAD_LOG distinto de A antes del frame {P} (desde {min(pre_dist)})")
for n in cA:
    if num(n) <= P and cA[n] != cB.get(n):
        fallos.append(f"B: captura {n} (antes de seguir) distinta de A")
# lo que recibe el juego en B (su grabación), botón a botón en el puerto 1: la tabla tal cual antes de P (lo que reproduce el virtual con
# su perfil) y, desde P, la tabla con A↔B (el perfil nuevo)
gB, tab = filas_tabla(grab), filas_tabla(tabla)
cambiados = 0
for fr in sorted(gB):
    if fr not in tab:
        continue
    t = list(tab[fr])
    if fr >= P:
        b0 = t[0]
        a, b = (b0 >> 24) & 1, (b0 >> 25) & 1
        t[0] = (b0 & ~(3 << 24)) | (b << 24) | (a << 25)
        cambiados += a != b
    if gB[fr][0] >> 16 != t[0] >> 16:
        fallos.append(f"B: frame {fr}: botones del puerto 1 {gB[fr][0] >> 16:04x}, esperaba {t[0] >> 16:04x}")
        if sum(1 for f in fallos if f.startswith("B: frame")) > 8:
            break
print(f"B: {len(gB)} filas grabadas; desde el frame {P}, {cambiados} con A o B (sin los dos) que el perfil nuevo cambia")
if cambiados == 0:
    fallos.append(f"B: la tabla no pulsa A ni B desde el frame {P}: no demuestra nada (elige otro P)")
# C = B entero (salvo la columna del origen de la fila: «V» vivo en B, «R» reproducida en C)
def sin_origen(l):
    return {k: " ".join(v.split()[:2] + v.split()[3:]) for k, v in l.items()}


if sin_origen(lC) != sin_origen(lB):
    pr = min((k for k in lB if sin_origen(lB).get(k) != sin_origen(lC).get(k)), default=None)
    fallos.append(f"C (la grabación de B como guion): SCON4_PAD_LOG distinto de B (primer frame distinto: {pr})")
if cC != cB:
    fallos.append(f"C: capturas canónicas distintas de B ({sorted(n for n in cB if cB[n] != cC.get(n))})")
sobre = sorted(n for n in os.listdir(os.path.join(dB, "cap")) if "_pausa" in n and n.endswith("_sobre.png"))
print(f"B: {len(sobre)} composiciones de la pausa: {' '.join(sobre[:4])} …")
if len(sobre) < 18:
    fallos.append(f"B: solo {len(sobre)} composiciones de la pausa (esperaba una por paso: ≥ 18)")

for f in fallos:
    print("FALLO:", f)
print("asistente_juego:", "FALLA" if fallos else "OK")
sys.exit(1 if fallos else 0)
