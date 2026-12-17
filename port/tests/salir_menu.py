#!/usr/bin/env python3
# RKO (20/11/26 07:03) — T8.17 (C): «Salir del port» del menú F10 (port/src/gfx/entreno_menu.cpp, em_salir_pedido; interfaz.cpp, oy_pausa) en el juego de
# verdad, SIN VENTANA VISIBLE (SCON4_VENTANA_OCULTA=1 con aurora nulo: no hace falta Vulkan) y sin mandos físicos: un mando VIRTUAL reproduce
# vscom.pad (fuente «vivo»: pausa y menú) y un guion de atajos pausa en el frame 2250, abre el menú, va a Interfaz, cambia el color (algo que
# guardar), baja a «Salir del port», A (arma) y A (sale). Con el sonido encendido y WAV, y con una tarjeta de PRUEBA (gci: en la carpeta de la
# prueba; nunca la del usuario). Comprueba: (1) sale con 0 desde la pausa y lo dice; (2) entreno.ini guardado (color = azul); (3) los atexit
# han corrido: la cabecera del WAV con sus tamaños (con SIGTERM saldría a 0), el informe de UNIMPL y el de la ventana; (4) SCON4_PAD_LOG acaba
# en el frame anterior a la pausa; (5) la tarjeta no se queda a medias (sin el aviso de tarjeta.c) y su carpeta no pierde lo que había; (6) lo
# que se pulsa en el menú no llega al juego (SCON4_PAD_LOG = el de una ejecución sin menú hasta la pausa).
# Uso: salir_menu.py SCON4-CORE ISO TOOLS_PAD CARPETA   (CARPETA dentro de la build). Sale con 77 sin la ISO.
import os
import shutil
import struct
import subprocess
import sys

core, iso, pad, carpeta = sys.argv[1:5]
if not os.path.exists(iso):
    print(f"salir_menu: sin ISO ({iso}): se omite")
    sys.exit(77)
carpeta = os.path.abspath(carpeta)
os.makedirs(carpeta, exist_ok=True)
tabla = os.path.join(carpeta, "vscom.tsv")
with open(tabla, "w") as f:
    subprocess.run([sys.executable, os.path.join(pad, "padgen.py"), os.path.join(pad, "vscom.pad")], stdout=f, check=True)
mandos = os.path.join(carpeta, "mandos.ini")
with open(mandos, "w") as f:
    f.write("# RKO — mandos.ini de la prueba «salir_menu»: el mando virtual 1 en el puerto 1\n"
            "[perfil \"prueba\"]\ndispositivo = 5343:0001\ntipo = gamepad\n"
            "A = sur\nB = oeste\nX = este\nY = norte\nZ = rb\nSTART = start\nL = lt\nR = rt\n"
            "cruceta.arriba = cruceta.arriba\ncruceta.abajo = cruceta.abajo\n"
            "cruceta.izquierda = cruceta.izquierda\ncruceta.derecha = cruceta.derecha\n"
            "stick = izq\nc = der\nL.analogico = lt\nR.analogico = rt\n"
            "[jugador.1]\ndispositivo = 5343:0001\n")
PAUSA = 2250
FRAMES = 2400
tarjeta = os.path.join(carpeta, "tarjeta")
os.makedirs(tarjeta, exist_ok=True)


def aparta(ruta):  # lo de una pasada anterior no puede dar por buena esta (no se borra: se aparta)
    if os.path.exists(ruta):
        os.replace(ruta, ruta + ".anterior")


base = {k: v for k, v in os.environ.items() if not k.startswith("SCON4_")}
base.update(SCON4_UNIMPL="tolerant", SCON4_UNIMPL_MAX_CALLS="100000000", SCON4_MAX_FRAMES=str(FRAMES), SCON4_PAD_HEAP="60",
            SCON4_MANDOS=mandos, SCON4_MANDO_RITMO="0", SCON4_MANDO_VIRTUAL=tabla, SCON4_VENTANA_OCULTA="1", SCON4_AURORA_BACKEND="nulo",
            SCON4_SONIDO="1", SDL_AUDIO_DRIVER="dummy", SCON4_TARJETA="gci:" + tarjeta, TMPDIR=carpeta,
            XDG_DATA_HOME=os.path.join(carpeta, "xdg"), HOME=os.path.join(carpeta, "casa"))
pre = ["setarch", os.uname().machine, "-R"] if shutil.which("setarch") else []
fallos = []


def corre(nombre, **var):
    d = os.path.join(carpeta, nombre)
    os.makedirs(d, exist_ok=True)
    for n in ("entreno.ini", "audio.wav", "pad.log", "log"):
        aparta(os.path.join(d, n))
    env = dict(base, SCON4_PAD_LOG=os.path.join(d, "pad.log"), SCON4_VENTANA_DIR=os.path.join(d, "datos"),
               SCON4_ENTRENO_INI=os.path.join(d, "entreno.ini"), SCON4_AUDIO_WAV=os.path.join(d, "audio.wav"), **var)
    with open(os.path.join(d, "log"), "w") as log:
        try:
            rc = subprocess.run(pre + [core, "boot", iso, "--ventana"], env=env, stdout=log, stderr=subprocess.STDOUT, timeout=600).returncode
        except subprocess.TimeoutExpired:
            rc = -1
    print(f"{nombre}: salida {rc}")
    return d, rc, open(os.path.join(d, "log"), errors="replace").read()


def filas(ruta):
    return [ln for ln in open(ruta) if not ln.startswith("#")] if os.path.exists(ruta) else []


antes = sorted(os.listdir(tarjeta))
# RKO (24/11/26 19:38) — T8.27 (A): «Salir del port» es la fila fija de arriba y el menú abre con el foco en ella: Interfaz (RB), abajo ×2 (idioma, color),
# derecha (azul), abajo (de la última fila, a la de arriba), A (arma), A (sale). Antes (T8.17): la última fila de Interfaz.
atajos = ([f"{PAUSA}:pausa"] + [f"{PAUSA}:nada"] * 4 + [f"{PAUSA}:menu"] + [f"{PAUSA}:nada"] * 2 +
          [f"{PAUSA}:m.sig", f"{PAUSA}:m.abajo", f"{PAUSA}:m.abajo", f"{PAUSA}:m.der", f"{PAUSA}:m.abajo", f"{PAUSA}:nada", f"{PAUSA}:m.aceptar"] +
          [f"{PAUSA}:nada"] * 3 + [f"{PAUSA}:m.aceptar"] + [f"{PAUSA}:nada"] * 20)
d, rc, t = corre("salir", SCON4_MANDO_ATAJOS=",".join(atajos))
if rc != 0:
    fallos.append(f"salida {rc} (esperaba 0: exit(0) desde la pausa)")
if f"salir del port desde el menú (frame lógico {PAUSA})" not in t:
    fallos.append("no dice «salir del port desde el menú»")
ini = open(os.path.join(d, "entreno.ini")).read() if os.path.exists(os.path.join(d, "entreno.ini")) else ""
if "\ncolor = azul\n" not in ini:
    fallos.append("entreno.ini sin «color = azul» (el menú no guardó al salir)")
wav = os.path.join(d, "audio.wav")
if not os.path.exists(wav) or os.path.getsize(wav) <= 44:
    fallos.append("sin WAV")
else:
    cab = open(wav, "rb").read(44)
    riff, datos = struct.unpack("<I", cab[4:8])[0], struct.unpack("<I", cab[40:44])[0]
    if riff != os.path.getsize(wav) - 8 or datos != os.path.getsize(wav) - 44 or datos == 0:
        fallos.append(f"la cabecera del WAV no está cerrada (RIFF {riff}, data {datos}, fichero {os.path.getsize(wav)}): ¿no corrió el atexit?")
if "funciones sin portar alcanzadas" not in t.split("salir del port desde el menú")[-1]:
    fallos.append("sin el informe de UNIMPL al salir (atexit)")
fs = filas(os.path.join(d, "pad.log"))
if not fs or int(fs[-1].split()[0]) != PAUSA - 1:
    fallos.append(f"SCON4_PAD_LOG acaba en {fs[-1].split()[0] if fs else '-'} (esperaba {PAUSA - 1})")
if "a medias" in t:
    fallos.append("la tarjeta se quedó a medias")
if "tarjeta:" not in t:
    fallos.append("el registro no habla de la tarjeta de prueba (¿SCON4_TARJETA?)")
despues = sorted(os.listdir(tarjeta))
if any(n not in despues for n in antes):
    fallos.append(f"la carpeta de la tarjeta ha perdido ficheros: {antes} → {despues}")
# RKO (24/11/26 19:38) — T8.27 (A): (7) Back+Start mantenidos («salir», aquí el flanco del guion: los 2 s los prueba tests/test_menu_mando.cpp) jugando: pausa con la
# pregunta sola; A sale por el mismo camino (exit 0, atexit, pad.log hasta el frame anterior)
d3, rc3, t3 = corre("salir_mantenido", SCON4_MANDO_ATAJOS=",".join([f"{PAUSA}:salir"] + [f"{PAUSA}:nada"] * 3 + [f"{PAUSA}:m.aceptar"] + [f"{PAUSA}:nada"] * 20))
fs3 = filas(os.path.join(d3, "pad.log"))
if rc3 != 0 or f"salir del port desde el menú (frame lógico {PAUSA})" not in t3:
    fallos.append(f"Back+Start mantenidos: salida {rc3} (esperaba 0 y «salir del port desde el menú»)")
if not fs3 or fs3 != fs:
    fallos.append(f"Back+Start mantenidos: SCON4_PAD_LOG distinto del de «salir» ({len(fs3)} y {len(fs)} filas)")
if "funciones sin portar alcanzadas" not in t3.split("salir del port desde el menú")[-1]:
    fallos.append("Back+Start mantenidos: sin el informe de UNIMPL al salir (atexit)")
# (6) sin pausa ni menú, hasta el tope: las filas hasta la pausa, iguales (el menú no toca el juego)
d2, rc2, t2 = corre("sin_menu", SCON4_MANDO_ATAJOS=",".join([f"{PAUSA - 10}:nada"]))
f2 = filas(os.path.join(d2, "pad.log"))[:len(fs)]
if rc2 != 4 or not fs or f2 != fs:
    fallos.append(f"SCON4_PAD_LOG hasta la pausa distinto sin el menú (salida {rc2}; {len(f2)} y {len(fs)} filas)")
print(f"salir_menu: tarjeta de prueba {tarjeta}: {despues}")
for f in fallos:
    print("FALLO:", f)
print("salir_menu:", "FALLA" if fallos else "OK")
sys.exit(1 if fallos else 0)
