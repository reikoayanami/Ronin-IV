#!/usr/bin/env python3
# RKO (11/11/26 20:10) — T7.21a (B): la capa de interfaz de la ventana del juego (port/src/gfx/sobre.h, interfaz.cpp) en el juego de verdad, sin
# mandos físicos y SIN VENTANA VISIBLE (SCON4_VENTANA_OCULTA=1; necesita la ISO y una GPU con Vulkan: por eso es opcional en ctest,
# SCON4_PRUEBA_INTERFAZ=1). Un mando VIRTUAL de SDL reproduce vscom.pad (fuente «vivo»: atajos, pausa y tarjetas) en dos ejecuciones:
#   A  sin nada más: la referencia;
#   B  con las tres capas, las tarjetas, las composiciones _sobre.png y la pausa con imagen forzada con la oculta
#      (SCON4_VENTANA_PAUSA_IMAGEN=1), y un guion de atajos (SCON4_MANDO_ATAJOS) que pausa, deja pasar vueltas de pausa, avanza
#      frames, cambia capas dentro y fuera de la pausa y sigue.
# Comprueba: (1) SCON4_PAD_LOG idéntico (la simulación no ve nada de esto); (2) las capturas canónicas de A y B, bit a bit iguales
# (ImGui no entra en el EFB; la copia guardada de cada frame y los frames de pausa no cambian las imágenes siguientes); (3) la copia
# que la pausa volvería a presentar (<base>_fNNN_pausa.png) es la captura canónica de esa imagen, bit a bit; (4) hay un _sobre.png
# por captura, del tamaño de ventana fingido, con la imagen en su sitio y la tarjeta de P1 pintada en la franja izquierda (y nada
# en la derecha: un solo mando); (5) el port lo cuenta (capas cambiadas, imágenes de pausa).
#   C  cerrar la ventana DURANTE la pausa (SCON4_VENTANA_PAUSA_CERRAR=3: un SDL_EVENT_QUIT en la tercera imagen de una pausa que
#      el guion no cierra nunca): (6) el port sale limpio con exit(0) desde el bucle de la pausa, con su informe y SCON4_PAD_LOG
#      hasta el frame anterior al de la pausa.
# Uso: interfaz.py SCON4-CORE ISO TOOLS_PAD CARPETA [FRAMES]   (CARPETA dentro de build/)
import hashlib
import os
import shutil
import struct
import subprocess
import sys
import zlib

core, iso, pad, carpeta = sys.argv[1:5]
frames = int(sys.argv[5]) if len(sys.argv) > 5 else 2700
os.makedirs(carpeta, exist_ok=True)
tabla = os.path.join(carpeta, "vscom.tsv")
with open(tabla, "w") as f:
    subprocess.run([sys.executable, os.path.join(pad, "padgen.py"), os.path.join(pad, "vscom.pad")], stdout=f, check=True)
ini = os.path.join(carpeta, "mandos.ini")
with open(ini, "w") as f:
    f.write("# RKO — mandos.ini de la prueba «interfaz»: el mando virtual 1 en el puerto 1, con un perfil con tilde y eñe\n"
            "[perfil \"Señor Ñandú (práctica)\"]\ndispositivo = 5343:0001\ntipo = gamepad\n"
            "A = sur\nB = oeste\nX = este\nY = norte\nZ = rb\nSTART = start\nL = lt\nR = rt\n"
            "cruceta.arriba = cruceta.arriba\ncruceta.abajo = cruceta.abajo\n"
            "cruceta.izquierda = cruceta.izquierda\ncruceta.derecha = cruceta.derecha\n"
            "stick = izq\nc = der\nL.analogico = lt\nR.analogico = rt\n"
            "[jugador.1]\ndispositivo = 5343:0001\n")
LOTE = "2300-2550/50,2400-2404"
PAUSA = 2400  # frame lógico en que se pausa (la imagen parada es la copia 2400)


def nadas(fr, n):
    return [f"{fr}:nada"] * n


atajos = ([f"{PAUSA}:pausa"] + nadas(PAUSA, 6) + [f"{PAUSA}:visor"] + nadas(PAUSA, 2) + [f"{PAUSA}:avance"] +
          nadas(PAUSA + 1, 3) + [f"{PAUSA + 1}:avance"] + nadas(PAUSA + 2, 2) + [f"{PAUSA + 2}:visor", f"{PAUSA + 2}:pausa"] +
          [f"{PAUSA + 100}:pausa", f"{PAUSA + 100}:datos", f"{PAUSA + 100}:nada", f"{PAUSA + 100}:datos", f"{PAUSA + 100}:pausa"])
base = {k: v for k, v in os.environ.items() if not k.startswith("SCON4_")}
base.update(SCON4_UNIMPL="tolerant", SCON4_UNIMPL_MAX_CALLS="100000000", SCON4_MAX_FRAMES=str(frames), SCON4_PAD_HEAP="60",
            SCON4_MANDOS=ini, SCON4_MANDO_RITMO="0", SCON4_MANDO_VIRTUAL=tabla, SCON4_VENTANA_OCULTA="1", SCON4_VENTANA_LOTE=LOTE,
            # RKO (12/11/26 19:03) — T7.21b (A): un entreno.ini propio que no existe (valores de serie): nunca el del usuario (~/.config/scon4)
            SCON4_ENTRENO_INI=os.path.join(carpeta, "entreno_no_existe.ini"))
pre = ["setarch", os.uname().machine, "-R"] if shutil.which("setarch") else []
fallos = []


def corre(nombre, salida=4, **var):
    d = os.path.join(carpeta, nombre)
    os.makedirs(os.path.join(d, "cap"), exist_ok=True)
    for viejo in os.listdir(os.path.join(d, "cap")):  # una pasada anterior no puede dar por buena esta
        os.replace(os.path.join(d, "cap", viejo), os.path.join(d, "anterior_" + viejo))
    env = dict(base, SCON4_PAD_LOG=os.path.join(d, "pad.log"), SCON4_VENTANA_DIR=os.path.join(carpeta, "datos"),
               SCON4_VENTANA_CAPTURAS=os.path.join(d, "cap"), SCON4_UNIMPL_REPORT=os.path.join(d, "unimpl.tsv"), **var)
    with open(os.path.join(d, "log"), "w") as log:
        try:
            r = subprocess.run(pre + [core, "boot", iso, "--ventana"], env=env, stdout=log, stderr=subprocess.STDOUT, timeout=300)
            rc = r.returncode
        except subprocess.TimeoutExpired:
            rc = -1
    texto = open(os.path.join(d, "log"), errors="replace").read()
    print(f"{nombre}: salida {rc}")
    if salida == 4 and (rc != 4 or f"tope de {frames} frames" not in texto):
        fallos.append(f"{nombre}: no llegó al tope de frames (salida {rc})")
    elif rc != salida:
        fallos.append(f"{nombre}: salida {rc} (esperaba {salida})")
    return d, texto


def md5(ruta):
    return hashlib.md5(open(ruta, "rb").read()).hexdigest()


def png(ruta):
    """PNG RGB o RGBA de 8 bits sin entrelazar → (ancho, alto, canales, filas de bytes)"""
    d = open(ruta, "rb").read()
    assert d[:8] == b"\x89PNG\r\n\x1a\n", ruta
    p, idat, w, h, c = 8, b"", 0, 0, 0
    while p < len(d):
        n, tipo = struct.unpack(">I4s", d[p:p + 8])
        cuerpo = d[p + 8:p + 8 + n]
        if tipo == b"IHDR":
            w, h, prof, color, _, _, entrelazado = struct.unpack(">IIBBBBB", cuerpo)
            assert prof == 8 and color in (2, 6) and entrelazado == 0, (ruta, prof, color, entrelazado)
            c = 3 if color == 2 else 4
        elif tipo == b"IDAT":
            idat += cuerpo
        p += 12 + n
    crudo, filas, ant, q = zlib.decompress(idat), [], bytearray(w * c), 0
    for _ in range(h):
        filtro, fila = crudo[q], bytearray(crudo[q + 1:q + 1 + w * c])
        q += 1 + w * c
        for i in range(w * c):
            a = fila[i - c] if i >= c else 0
            b = ant[i]
            cc = ant[i - c] if i >= c else 0
            if filtro == 1:
                fila[i] = (fila[i] + a) & 255
            elif filtro == 2:
                fila[i] = (fila[i] + b) & 255
            elif filtro == 3:
                fila[i] = (fila[i] + ((a + b) >> 1)) & 255
            elif filtro == 4:
                pa, pb, pc = abs(b - cc), abs(a - cc), abs(a + b - 2 * cc)
                fila[i] = (fila[i] + (a if pa <= pb and pa <= pc else b if pb <= pc else cc)) & 255
        filas.append(fila)
        ant = fila
    return w, h, c, filas


def no_negros(im, x0, y0, x1, y1):
    w, h, c, filas = im
    return sum(1 for y in range(y0, y1) for x in range(x0, x1) if max(filas[y][x * c:x * c + 3]) > 24)


dA, tA = corre("A")
dB, tB = corre("B", SCON4_VENTANA_VISOR="todo", SCON4_VENTANA_SOBRE_CAPTURAS="1", SCON4_VENTANA_PAUSA_IMAGEN="1",
               SCON4_MANDO_ATAJOS=",".join(atajos))
if not fallos:
    # (1) la simulación
    if open(os.path.join(dA, "pad.log"), "rb").read() != open(os.path.join(dB, "pad.log"), "rb").read():
        fallos.append("SCON4_PAD_LOG distinto con la interfaz y la pausa")
    # (2) las capturas canónicas
    canon = sorted(n for n in os.listdir(os.path.join(dA, "cap")) if n.endswith(".png"))
    if len(canon) != 10:
        fallos.append(f"A: {len(canon)} capturas (esperaba 10)")
    for n in canon:
        b = os.path.join(dB, "cap", n)
        if not os.path.exists(b) or md5(b) != md5(os.path.join(dA, "cap", n)):
            fallos.append(f"captura canónica distinta o perdida con la interfaz: {n}")
    # (3) lo que la pausa presenta = la canónica de esa imagen (la pausa del frame 2400 y los dos avances: copias 2400-2402)
    for k in (PAUSA, PAUSA + 1, PAUSA + 2):
        p, cnn = os.path.join(dB, "cap", f"scon4_f{k}_pausa.png"), os.path.join(dB, "cap", f"scon4_f{k}.png")
        if not os.path.exists(p) or not os.path.exists(cnn) or md5(p) != md5(cnn):
            fallos.append(f"la copia de la pausa de la imagen {k} no es su captura canónica")
        if not os.path.exists(os.path.join(dB, "cap", f"scon4_f{k}_pausa_sobre.png")):
            fallos.append(f"falta la composición de la pausa de la imagen {k}")
    # (4) las composiciones: 1280×720, la imagen en x 160-1120 y la tarjeta de P1 abajo a la izquierda, en la franja
    for n in canon:
        s = os.path.join(dB, "cap", n[:-4] + "_sobre.png")
        if not os.path.exists(s):
            fallos.append(f"falta {os.path.basename(s)}")
            continue
        im = png(s)
        if im[:2] != (1280, 720):
            fallos.append(f"{os.path.basename(s)}: {im[0]}×{im[1]} (esperaba 1280×720)")
            continue
        if no_negros(im, 400, 200, 880, 520) < 20000:
            fallos.append(f"{os.path.basename(s)}: la imagen del juego no está en el centro")
        if no_negros(im, 4, 640, 156, 716) < 150:
            fallos.append(f"{os.path.basename(s)}: no se ve la tarjeta de P1 en la franja izquierda")
        if no_negros(im, 1124, 640, 1276, 716) != 0:
            fallos.append(f"{os.path.basename(s)}: hay algo abajo en la franja derecha (no hay P2)")
    # (5) lo que cuenta el port
    for trozo in ("interfaz sobre la imagen: capas cajas, panel, historial", "capas sobre la imagen: panel, historial",
                  "capas sobre la imagen: cajas, historial", "Señor Ñandú (práctica)"):
        if trozo not in tB:
            fallos.append(f"B no dice «{trozo}»")
    if "imágenes de pausa" not in tB or " 0 imágenes de pausa" in tB.split("scon4: ventana: interfaz:")[-1]:
        fallos.append("B no presentó imágenes de pausa")
    if "interfaz sobre la imagen" not in tA or "pausa con imagen no" not in tA:
        fallos.append("A: con fuente «vivo» y la oculta, la capa va activa y la pausa sin imagen")

# (6) cerrar la ventana durante la pausa: la pausa del frame 2250 no se cierra (solo vueltas «nada»); el «cierre» llega en la 3.ª imagen
dC, tC = corre("C", salida=0, SCON4_VENTANA_PAUSA_IMAGEN="1", SCON4_VENTANA_PAUSA_CERRAR="3",
               SCON4_MANDO_ATAJOS=",".join(["2250:pausa"] + nadas(2250, 40)))
if "ventana cerrada por el usuario durante la pausa (frame lógico 2250)" not in tC:
    fallos.append("C: no dice que la ventana se cerró durante la pausa")
if "scon4: ventana: 22" not in tC or "errores de gxdec: 0" not in tC:
    fallos.append("C: al cerrar durante la pausa no salió el informe de la ventana")
filas_c = [ln for ln in open(os.path.join(dC, "pad.log")) if not ln.startswith("#")]
if not filas_c or int(filas_c[-1].split()[0]) != 2249:
    fallos.append(f"C: SCON4_PAD_LOG acaba en {filas_c[-1].split()[0] if filas_c else '-'} (esperaba 2249: el frame anterior a la pausa)")

for f in fallos:
    print("FALLO:", f)
print("interfaz:", "FALLA" if fallos else "OK")
sys.exit(1 if fallos else 0)
