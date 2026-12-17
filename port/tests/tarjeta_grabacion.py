#!/usr/bin/env python3
# RKO (17/11/26 14:50) — T8.7 (A): la clave de la tarjeta en el registro de arranque y en las grabaciones (os/tarjeta.h, gos_tarjeta_clave;
# input/entrada.c, entrada_tarjeta), con scon4-core de verdad (pocos frames, sin ventana ni sonido):
#   1. SCON4_TARJETA=ref + SCON4_PAD_RECORD: el registro dice «scon4-core: tarjeta: ref 2043 bloques fnv=…» y la grabación lleva
#      «# tarjeta: fnv=… (ref …)» en la cabecera; sin la variable, «# tarjeta: no» y ninguna línea de tarjeta en el registro;
#   2. reproducir esa grabación con la misma tarjeta (ref, o gci: de una carpeta vacía, que el juego ve igual): sin aviso;
#   3. con otra (ninguna, sin variable o gci: con un .gci): «scon4: AVISO: … se grabó con la tarjeta …»;
#   4. sin variable nada escribe en XDG_DATA_HOME ni en HOME (que apuntan a la carpeta de la prueba).
# Uso: tarjeta_grabacion.py SCON4-CORE ISO CARPETA   (CARPETA dentro de la build). Sale con 77 sin la ISO.
import os
import shutil
import subprocess
import sys

core, iso, carpeta = sys.argv[1:4]
if not os.path.exists(iso):
    print(f"tarjeta_grabacion: sin ISO ({iso}): se omite")
    sys.exit(77)
carpeta = os.path.abspath(carpeta)
os.makedirs(carpeta, exist_ok=True)
tabla = os.path.join(carpeta, "neutra.tsv")
with open(tabla, "w") as f:
    f.write("# RKO — tarjeta_grabacion: 40 frames sin pulsar nada\n")
    for fr in range(1, 41):
        f.write(f"{fr:08x} 00000000 00000000 00000000 00000000 00000000 0000ff00 00000000 00000000 0000ff00 00000000 00000000 "
                f"0000ff00 80000000\n")
base = {k: v for k, v in os.environ.items() if not k.startswith("SCON4_")}
casa = os.path.join(carpeta, "casa")
base.update(SCON4_UNIMPL="tolerant", SCON4_UNIMPL_MAX_CALLS="100000000", SCON4_MAX_FRAMES="40", SDL_AUDIO_DRIVER="dummy",
            XDG_DATA_HOME=os.path.join(casa, "xdg"), HOME=casa)
pre = ["setarch", os.uname().machine, "-R"] if shutil.which("setarch") else []
fallos = []


def corre(nombre, **var):
    env = dict(base, **var)
    log = os.path.join(carpeta, nombre + ".log")
    with open(log, "w") as f:
        r = subprocess.run(pre + [core, "boot", iso], env=env, stdout=f, stderr=subprocess.STDOUT, timeout=600, cwd=carpeta)
    texto = open(log, errors="replace").read()
    if r.returncode not in (0, 4):
        fallos.append(f"{nombre}: salida {r.returncode}")
    return texto


def cabecera(ruta):
    return [ln.rstrip("\n") for ln in open(ruta) if ln.startswith("#")]


def espera(cond, que):
    print(("ok   " if cond else "MAL  ") + que)
    if not cond:
        fallos.append(que)


vacia = os.path.join(carpeta, "gci_vacia")
os.makedirs(vacia, exist_ok=True)
for n in os.listdir(vacia):  # nada de una pasada anterior (no se borra: se aparta)
    if n.endswith(".gci"):
        os.replace(os.path.join(vacia, n), os.path.join(vacia, n + ".deleted"))
con_gci = os.path.join(carpeta, "gci_con_uno")
os.makedirs(con_gci, exist_ok=True)
with open(os.path.join(con_gci, "ZZ-ZZZZ-OTRO.gci"), "wb") as f:  # un .gci sintético de otro juego, 1 bloque
    ent = bytearray(b"\xff" * 0x40)
    ent[0:6] = b"ZZZZZZ"
    ent[8:40] = b"OTRO".ljust(32, b"\0")
    ent[0x38:0x3A] = (1).to_bytes(2, "big")
    f.write(bytes(ent) + bytes(0x2000))

rec_ref = os.path.join(carpeta, "ref.grabado.tsv")
t = corre("1_ref", SCON4_TARJETA="ref", SCON4_PAD_REPLAY=tabla, SCON4_PAD_RECORD=rec_ref)
lin = [ln for ln in t.splitlines() if ln.startswith("scon4-core: tarjeta: ")]
espera(len(lin) == 1 and lin[0].startswith("scon4-core: tarjeta: ref 2043 bloques fnv="), "registro: «tarjeta: ref 2043 bloques fnv=…»")
fnv = lin[0].split("fnv=")[1] if lin else "?"
cab = cabecera(rec_ref)
espera(any(c.startswith(f"# tarjeta: fnv={fnv} (ref 2043 bloques fnv={fnv})") for c in cab), f"grabación con «# tarjeta: fnv={fnv}»")

rec_no = os.path.join(carpeta, "no.grabado.tsv")
t = corre("1_no", SCON4_PAD_REPLAY=tabla, SCON4_PAD_RECORD=rec_no)
espera(not any(ln.startswith("scon4-core: tarjeta") for ln in t.splitlines()), "sin variable: ninguna línea de tarjeta en el registro")
espera("# tarjeta: no" in cabecera(rec_no), "sin variable: «# tarjeta: no» en la grabación")
espera(not os.path.exists(casa), "sin variable y sin ventana: nada en XDG_DATA_HOME ni en HOME")

t = corre("2_ref", SCON4_TARJETA="ref", SCON4_PAD_REPLAY=rec_ref)
espera("AVISO" not in t, "la misma tarjeta (ref): sin aviso")
t = corre("2_gci_vacia", SCON4_TARJETA="gci:" + vacia, SCON4_PAD_REPLAY=rec_ref)
espera("AVISO" not in t, "gci: vacía = ref para el juego: sin aviso")
espera(not any(n.endswith(".gci") for n in os.listdir(vacia)), "gci: vacía sin operaciones del juego: nada escrito")
for nombre, var in (("3_ninguna", {"SCON4_TARJETA": "ninguna"}), ("3_sin", {}), ("3_gci_otro", {"SCON4_TARJETA": "gci:" + con_gci})):
    t = corre(nombre, SCON4_PAD_REPLAY=rec_ref, **var)
    espera(f"scon4: AVISO: {rec_ref} se grabó con la tarjeta «fnv={fnv}»" in t, f"{nombre}: aviso de otra tarjeta")
t = corre("3_tabla_sin_linea", SCON4_TARJETA="ninguna", SCON4_PAD_REPLAY=tabla)
espera("AVISO" not in t, "una tabla sin «# tarjeta:» no se comprueba")

if fallos:
    print("tarjeta_grabacion: FALLA: " + "; ".join(fallos))
    sys.exit(1)
print("tarjeta_grabacion: OK")
