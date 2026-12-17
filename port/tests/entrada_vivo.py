#!/usr/bin/env python3
# RKO (22/10/26 20:32) — T7.3: la fuente «vivo» en el juego, sin mandos físicos (ADR 006, punto 9; docs/f7/mando-uso.md):
#   A  vivo: un mando VIRTUAL de SDL reproduce por SDL la tabla de vscom.pad (SCON4_MANDO_VIRTUAL), la fuente «vivo» lo
#      lee con su perfil, el juego llega al combate y SCON4_PAD_RECORD lo graba;
#   B  lo grabado se reproduce con SCON4_PAD_REPLAY: los hashes de SCON4_PAD_LOG (col. 6 y 7) son los mismos en todos los
#      frames;
#   C  la tabla de vscom.pad reproducida y grabada: la grabación sale igual que la tabla (en los frames que se ejecutan).
# Lo grabado en A frente a la tabla: solo cambian los gatillos analógicos y, desde T7.4, los 3 primeros frames de cada START.
# Uso: entrada_vivo.py SCON4-CORE ISO TOOLS_PAD CARPETA [FRAMES]   (CARPETA dentro de build/)
import os
import shutil
import subprocess
import sys

core, iso, pad, carpeta = sys.argv[1:5]
frames = int(sys.argv[5]) if len(sys.argv) > 5 else 3600
os.makedirs(carpeta, exist_ok=True)
tabla = os.path.join(carpeta, "vscom.tsv")
with open(tabla, "w") as f:
    subprocess.run([sys.executable, os.path.join(pad, "padgen.py"), os.path.join(pad, "vscom.pad")], stdout=f, check=True)
ini = os.path.join(carpeta, "mandos.ini")
with open(ini, "w") as f:
    f.write("# RKO — mandos.ini de la prueba entrada_vivo: el mando virtual 1 en el puerto 1 con el perfil del virtual\n"
            "[perfil \"virtual\"]\ndispositivo = 5343:0001\ntipo = gamepad\n"
            "A = sur\nB = oeste\nX = este\nY = norte\nZ = rb\nSTART = start\nL = lt\nR = rt\n"
            "cruceta.arriba = cruceta.arriba\ncruceta.abajo = cruceta.abajo\n"
            "cruceta.izquierda = cruceta.izquierda\ncruceta.derecha = cruceta.derecha\n"
            "stick = izq\nc = der\nL.analogico = lt\nR.analogico = rt\n"
            "[jugador.1]\ndispositivo = 5343:0001\n")
base = {k: v for k, v in os.environ.items() if not k.startswith("SCON4_")}
base.update(SCON4_UNIMPL="tolerant", SCON4_UNIMPL_MAX_CALLS="100000000", SCON4_MAX_FRAMES=str(frames),
            SCON4_PAD_HEAP="60", SCON4_MANDOS=ini, SCON4_MANDO_RITMO="0")
pre = ["setarch", os.uname().machine, "-R"] if shutil.which("setarch") else []


def corre(nombre, **var):
    env = dict(base, SCON4_PAD_LOG=os.path.join(carpeta, nombre + ".frames"), **var)
    with open(os.path.join(carpeta, nombre + ".log"), "w") as log:
        r = subprocess.run(pre + [core, "boot", iso], env=env, stdout=log, stderr=subprocess.STDOUT, timeout=600)
    texto = open(os.path.join(carpeta, nombre + ".log")).read()
    print(f"{nombre}: salida {r.returncode}; " + "; ".join(l for l in texto.splitlines() if "mando" in l and "scon4" in l)[:600])
    return r.returncode, texto


def hashes(nombre):
    out = {}
    for ln in open(os.path.join(carpeta, nombre + ".frames")):
        if ln.startswith("#"):
            continue
        c = ln.split()
        out[int(c[0])] = (c[5], c[6])
    return out


def filas(ruta):
    return [ln for ln in open(ruta) if not ln.startswith("#") and ln.strip()]


fallos = []
rec_a = os.path.join(carpeta, "A.grabado.tsv")
rc, log_a = corre("A", SCON4_MANDO_VIRTUAL=tabla, SCON4_PAD_RECORD=rec_a)
if rc != 4:
    fallos.append(f"A: salida {rc} (se esperaba 4, el tope de frames)")
if "escena=6" not in log_a:
    fallos.append("A: el mando virtual no ha llevado al juego al combate (PAD-ESCENA escena=6)")
rc, _ = corre("B", SCON4_PAD_REPLAY=rec_a)
if rc != 4:
    fallos.append(f"B: salida {rc}")
ha, hb = hashes("A"), hashes("B")
distintos = [f for f in ha if ha[f] != hb.get(f)]
print(f"A (vivo) frente a B (lo grabado, reproducido): {len(ha)} frames, {len(distintos)} distintos (col. 6 y 7)"
      f"; {sum(1 for f in ha if ha[f][1] != '-')} con hash del montón")
if distintos or len(ha) != len(hb) or len(ha) < frames - 10:
    fallos.append(f"A/B: {len(distintos)} frames distintos (primero {min(distintos) if distintos else '-'}), "
                  f"{len(ha)}/{len(hb)} frames")

rec_c = os.path.join(carpeta, "C.grabado.tsv")
rc, _ = corre("C", SCON4_PAD_REPLAY=tabla, SCON4_PAD_RECORD=rec_c)
fc, ft = filas(rec_c), filas(tabla)
ultimo = int(fc[-1].split()[0], 16) if fc else 0
ft_corta = [ln for ln in ft if int(ln.split()[0], 16) <= ultimo]
print(f"C: grabación de la tabla reproducida: {len(fc)} filas (hasta el frame {ultimo}); la tabla tiene "
      f"{len(ft_corta)} hasta ahí: {'iguales' if fc == ft_corta else 'DISTINTAS'}")
if rc != 4 or fc != ft_corta:
    fallos.append("C: la grabación de la tabla no sale igual que la tabla")

# informativo: lo que grabó el vivo frente a la tabla que movía el mando virtual (L/R digitales salen con 255, como Dolphin)
fa = {int(ln.split()[0], 16): ln.split()[1:] for ln in filas(rec_a)}
tt = {int(ln.split()[0], 16): ln.split()[1:] for ln in ft}
dif = [f for f in fa if f in tt and fa[f] != tt[f]]
solo_gat = [f for f in dif if all(a == b or i == 1 for i, (a, b) in enumerate(zip(fa[f], tt[f])))]
# RKO (23/10/26 16:21) — T7.4: un START nuevo espera ACORDE frames (3 por defecto) por si llega Back (Back+Start): en los
# primeros ACORDE frames de cada pulsación de START de la tabla, la grabación lo tiene sin START (bit 0x10000000 del puerto 1)
ACORDE, START = 3, 0x10000000


def start_retenido(f):
    a, t = int(fa[f][0], 16), int(tt[f][0], 16)
    if a ^ t != START or not t & START or any(x != y for x, y in zip(fa[f][1:], tt[f][1:])):
        return False
    inicio = f
    while inicio - 1 in tt and int(tt[inicio - 1][0], 16) & START:
        inicio -= 1
    return f - inicio < ACORDE


retenidos = [f for f in dif if f not in solo_gat and start_retenido(f)]
print(f"A frente a la tabla: {len(fa)} filas grabadas, {len(dif)} distintas, {len(solo_gat)} solo en los gatillos "
      f"analógicos del puerto 1 (L/R digitales → 255, como Dolphin) y {len(retenidos)} con el START retenido "
      f"(los {ACORDE} primeros frames de cada pulsación)")
if len(dif) != len(solo_gat) + len(retenidos):
    fallos.append(f"A: {len(dif) - len(solo_gat) - len(retenidos)} filas grabadas difieren de la tabla en algo más que "
                  "los gatillos y el START retenido")

if fallos:
    print("FALLOS:\n  " + "\n  ".join(fallos))
    sys.exit(1)
print("entrada_vivo: OK")
