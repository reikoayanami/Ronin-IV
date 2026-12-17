#!/usr/bin/env python3
# RKO (20/11/26 01:29) — T8.16 (C): los efectos de MusyX en el WAV, con scon4-core de verdad (sonido encendido, sin ventana visible ni dispositivo de
# verdad: SDL «dummy»), en el guion tools/pad/vscom.pad hasta el frame 1500 (menús con sus efectos):
#   1. el WAV (SCON4_AUDIO_WAV) sale IGUAL byte a byte en dos ejecuciones, con el dispositivo de SDL abierto (driver dummy) y, en la build
#      con ventana (argumento «ventana»), con la ventana oculta;
#   2. lleva efectos: el WAV de solo efectos (SCON4_AUDIO_MUSICA=0) no está callado, y con SCON4_AUDIO_EFECTOS=0 el WAV es solo la música
#      (igual que el de solo música menos los efectos: distinto del completo);
#   3. el resumen de SCON4_AUDIO_DIAG: ninguna foto perdida, 0 huecos de numeración y «ARAM del host … IGUAL a la de la consola» al cerrar;
#   4. la simulación no cambia: SCON4_PAD_LOG igual con y sin WAV.
# Uso: efectos_wav.py SCON4-CORE ISO DIR_PAD CARPETA [ventana] [sinsdl]   (CARPETA dentro de la build). Sale con 77 sin la ISO o sin SDL3.
import os
import re
import shutil
import struct
import subprocess
import sys
# RKO (11/12/26 19:37) — T10.3 (F10): el Python hijo, en modo UTF-8 si este lo está (Windows: -X utf8; port/CMakeLists.txt, SCON4_PY)
UTF8 = ["-X", "utf8"] if sys.flags.utf8_mode else []

core, iso, pad, carpeta = sys.argv[1:5]
# RKO (24/11/26 13:08) — T8.26 (A): «sinsdl» (lo pone CMake sin SCON4_SDL, p. ej. linux-gcc-i686): la ejecución «b» pide el dispositivo de SDL3
# (SCON4_AUDIO_SDL=1) y ese scon4-core sale con 2; la prueba se salta con 77, como sin la ISO.
extra = sys.argv[5:]
ventana = "ventana" in extra
FRAMES = 1500
if not os.path.exists(iso):
    print(f"efectos_wav: sin ISO ({iso}): se omite")
    sys.exit(77)
if "sinsdl" in extra:
    print("efectos_wav: scon4-core sin SDL3 (-DSCON4_SDL=OFF): se omite")
    sys.exit(77)
carpeta = os.path.abspath(carpeta)
os.makedirs(carpeta, exist_ok=True)
tabla = os.path.join(carpeta, "vscom.tsv")
with open(tabla, "w") as f:
    subprocess.run([sys.executable, *UTF8, "-I", os.path.join(pad, "padgen.py"), os.path.join(pad, "vscom.pad"), "--anclada"], stdout=f, check=True)
pre = ["setarch", os.uname().machine, "-R"] if shutil.which("setarch") else []
fallos = 0


def mal(msg):
    global fallos
    fallos += 1
    print("FALLO", msg)


def corre(nombre, wav=True, args=(), **var):
    env = {k: v for k, v in os.environ.items() if not k.startswith("SCON4_")}
    env.update(SDL_AUDIO_DRIVER="dummy", SCON4_SONIDO="1", SCON4_PAD_REPLAY=tabla, SCON4_PAD_LOG=os.path.join(carpeta, nombre + ".frames"),
               SCON4_UNIMPL="tolerant", SCON4_UNIMPL_MAX_CALLS="100000000", SCON4_MAX_FRAMES=str(FRAMES), SCON4_AUDIO_DIAG="1",
               XDG_DATA_HOME=os.path.join(carpeta, "xdg"), HOME=os.path.join(carpeta, "home"), SCON4_VENTANA_DIR=os.path.join(carpeta, "vdir"),
               SCON4_ENTRENO_INI=os.path.join(carpeta, "entreno.ini"))
    if wav:
        env["SCON4_AUDIO_WAV"] = os.path.join(carpeta, nombre + ".wav")
    env.update(var)
    p = subprocess.run(pre + [core, "boot", iso] + list(args), env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=1200,
                       cwd=carpeta)
    log = p.stdout.decode("utf-8", "replace")
    with open(os.path.join(carpeta, nombre + ".log"), "w") as f:
        f.write(log)
    if p.returncode != 4:
        mal(f"{nombre}: código {p.returncode} (se esperaba 4, el tope de frames)")
    return log


def leer(nombre):
    with open(os.path.join(carpeta, nombre), "rb") as f:
        return f.read()


def pico(nombre):
    d = leer(nombre + ".wav")
    n = (len(d) - 44) // 2
    return max((abs(x) for x in struct.unpack("<%dh" % n, d[44:44 + 2 * n])), default=0), n // 2


a = corre("a")
b = corre("b", SCON4_AUDIO_SDL="1")
s = corre("sin_wav", wav=False)
fx = corre("solo_efectos", SCON4_AUDIO_MUSICA="0")
mu = corre("solo_musica", SCON4_AUDIO_EFECTOS="0")
for nombre, log in (("a", a), ("b", b), ("solo_efectos", fx)):
    m = re.search(r"efectos: (\d+) fotos de la DSP \((\d+) sintetizadas, \d+ antes de la música, \d+ recortadas, (\d+) perdidas\).*?"
                  r"(\d+) huecos de numeración; ARAM del host: (\d+) escrituras .*?, (IGUAL|DISTINTA)", log)
    if not m:
        mal(f"{nombre}: falta el resumen de los efectos")
        continue
    if int(m.group(1)) < 1000 or m.group(3) != "0" or m.group(4) != "0" or int(m.group(5)) < 10 or m.group(6) != "IGUAL":
        mal(f"{nombre}: resumen raro: {m.group(0)[:300]}")
if leer("a.wav") != leer("b.wav"):
    mal("el WAV cambia entre dos ejecuciones (la segunda con el dispositivo de SDL)")
for x in ("b", "sin_wav", "solo_efectos", "solo_musica"):
    if leer(x + ".frames") != leer("a.frames"):
        mal(f"SCON4_PAD_LOG de {x} distinto del de a: la salida de sonido cambia la simulación")
pf, n = pico("solo_efectos")
pm, _ = pico("solo_musica")
if pf < 1000:
    mal(f"el WAV de solo efectos está casi callado (pico {pf})")
if leer("solo_musica.wav") == leer("a.wav"):
    mal("SCON4_AUDIO_EFECTOS=0 no quita nada")
if ventana:
    v = corre("ventana", args=["--ventana"], SCON4_VENTANA_OCULTA="1", SCON4_AURORA_BACKEND="nulo")
    if leer("ventana.wav") != leer("a.wav"):
        mal("el WAV con la ventana oculta es distinto del de sin ventana")
    if leer("ventana.frames") != leer("a.frames"):
        mal("SCON4_PAD_LOG con la ventana oculta distinto")
print(f"efectos_wav: {n} muestras; pico de los efectos {pf}, de la música {pm}; " + ("FALLOS: %d" % fallos if fallos else "OK"))
sys.exit(1 if fallos else 0)
