#!/usr/bin/env python3
# RKO (12/11/26 21:26) — T7.22 (B): guion ANCLADO de frame data (L2 de combate, docs/f7/verificacion.md §4.1) a partir de una plantilla
# fd_*.pad (tools/pad/fd_golpe.pad, fd_bloqueo.pad y sus _sg4) y un personaje. Contrato de las anclas: tools/pad/ANCLAS.md.
#   - El MENÚ de la plantilla (todo lo anterior a la primera marca absoluta de combate, @2100/@2300) se cambia por el camino con
#     márgenes para las cargas de Dolphin de tools/pad/ssim/ssim_g4_entreno_libres.pad (G4NJDA) y conf_pausa_sg4.pad (SG4JDA), con
#     anclas en el título, la selección y el combate, el anillo de tools/framedata/fd_pj.py para llegar al personaje, y el
#     escenario PARADO con el stick (la lista gira sola: con una A a ciegas, Dolphin y el port elegirían escenarios distintos).
#     El escenario tiene que ser el del original (GameCfg+0x226C en el ancla, leído con gdb en T7.22): en G4NJDA el stick lo para en
#     el 0x18, el mismo que los fd_*.pad de los tres personajes probados; en SG4JDA lo para en el 0x13 y los fd_*_sg4.pad caen en el
#     0x17, así que se baja 4 más (0x13 → 0x17, uno por paso). Con otro escenario solo cambian x y z (el retroceso contra la pared).
#   - Detrás va el ancla «luchadores libres» (mem=0x80243A20,1; T7.16: desfase 0 estable frente a Dolphin) y el COMBATE de la
#     plantilla sin tocar, salvo que cada marca absoluta «@T» pasa a «+N» relativa: la primera cuenta desde el ancla como si el
#     ancla fuera el frame --libres L del guion original, y las demás desde el final de la acción anterior. Así, desde el ancla,
#     el mando es el MISMO frame a frame que el del original desde su frame L (lo comprueba tools/verify/l2_combate.sh --original).
# Uso: l2_pad.py PLANTILLA.pad PJ --libres L [--version G4NJDA|SG4JDA] > tools/pad/l2/GUION.pad
#   L    frame del ancla «libres» en el port con el guion ORIGINAL (fd_pj.py/fd_sg4.py del mismo personaje): la primera fila con
#        libre = 1 del hueco 0 en su SCON4_FRAMEDATA MÁS 1 (medido en T7.22: con el guion anclado, «ANCLA 3 f=F» sale con F = esa
#        fila + 1, porque la fila F-1 se toma al empezar el frame F, en el mismo punto donde se evalúa el ancla; Ino en G4NJDA:
#        fila 1833 → L = 1834, el «libres desde el 1834» de fd_golpe.pad). tools/verify/l2_combate.sh --original lo calcula solo.
# La versión sale del nombre de la plantilla (_sg4 → SG4JDA) si no se da.
# --menu plantilla: deja el MENÚ de la plantilla tal cual (marcas @ absolutas, sin márgenes para Dolphin) y solo añade el ancla
#   «libres» delante del combate: en el port da el mismo ritmo que el original, frame a frame, también en el azar (HSD_Rand se
#   consume por frame en los menús). Es la prueba de que una divergencia entre el original y el anclado viene del azar.
#   PLANTILLA tiene que ser ya la del personaje (fd_pj.py), porque el menú no se toca.
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "framedata"))
import fd_pj  # noqa: E402  (ANILLOS y bloque(): el camino más corto en el anillo de selección)

MENU = {
    # ssim_g4_entreno_libres.pad (T7.18, C), con el bloque de selección del personaje y sin las esperas de sus estados de imagen
    "G4NJDA": """ancla escena=3 tope=9000         # 0: título (en Dolphin, tras los vídeos)
+400 START 5                     # título → menú principal
+120 -                           # margen: el menú se carga
repeat 4
+40 SY- 4                        # 4 abajo: しゅぎょう (練習)
end
+60 -
+0 A 4                           # submenú
+80 SX- 4                        # izquierda 1: 1人でしゅぎょう (技や連弾, modo 6)
+80 A 4
ancla escena=5 tope=2000         # 1: selección
+300 -                           # margen: retratos y modelos
{SELECCION}+400 A 4                         # P1 confirma (en Dolphin cada paso del cursor carga el retrato)
+700 A 4                         # rival: el muñeco (8); en Dolphin su cursor sale ≈ 420 tras confirmar a P1
+700 SY- 4                       # escenario: la lista gira hasta tocar el stick; se para en 三竦み
+100 A 4
ancla escena=6 tope=2000         # 2: entrenamiento
""",
    # conf_pausa_sg4.pad (T7.15, C) y fd_golpe_sg4.pad: Practice (2 abajo desde Battle Mode) → la carta inicial (スリーマンセル, que
    # SCON4 convierte en el 1 contra 1 con la pausa normal)
    "SG4JDA": """ancla escena=3 tope=3000         # 0: título
+400 START 5                     # título → menú principal (cursor en Battle Mode)
+150 SY- 4                       # 2 abajo desde Battle Mode: Practice
+40 SY- 4
+80 A 4                          # submenú
+80 A 4                          # la carta inicial (スリーマンセル: SCON4 lo convierte en 1 contra 1 con la pausa normal)
ancla escena=5 tope=2000         # 1: selección
+300 -                           # margen: retratos y modelos
{SELECCION}+400 A 4                         # P1 confirma (en Dolphin cada paso del cursor carga el retrato)
+700 A 4                         # rival: el muñeco (8)
+700 SY- 4                       # escenario: parar la lista (se para siempre en el 0x13, GameCfg+0x226C)…
repeat 4
+60 SY- 4                        # …y 4 abajo: el 0x17, el de los originales fd_*_sg4.pad (que eligen a ciegas; T7.22)
end
+100 A 4
ancla escena=6 tope=2000         # 2: entrenamiento
""",
}
LIBRES = "ancla mem=0x80243A20,1 tope=3000 # {K}luchadores libres (T7.16: desfase 0 estable frente a Dolphin)\n"
MARCA = re.compile(r"^@(\d+)(\s+.*)$")


def corta(texto):
    """→ (cabecera de comentarios, líneas del combate): el combate empieza en la primera «@T» con T > 1000"""
    lineas = texto.split("\n")
    cab = []
    while lineas and lineas[0].startswith("#"):
        cab.append(lineas.pop(0))
    for i, ln in enumerate(lineas):
        m = MARCA.match(ln)
        if m and int(m.group(1)) > 1000:
            return cab, lineas[i:]
    sys.exit("l2_pad.py: la plantilla no tiene marcas de combate (@T con T > 1000)")


def despliega(lineas):
    """los repeat … end del combate, desplegados (con sus comentarios)"""
    out, pila = [], [[]]
    veces = []
    for raw in lineas:
        f = raw.split("#", 1)[0].split()
        if f and f[0] == "repeat":
            veces.append(int(f[1])); pila.append([]); continue
        if f and f[0] == "end":
            cuerpo = pila.pop(); pila[-1].extend(cuerpo * veces.pop()); continue
        pila[-1].append(raw)
    if len(pila) != 1:
        sys.exit("l2_pad.py: repeat sin end en el combate")
    return pila[0]


def relativo(lineas, libres):
    """el combate con todos los tiempos en «+N» relativos: el ancla = el frame «libres» del original. Se lleva el reloj del
    original (orig: final de la acción anterior en el original) y el del guion nuevo (nuevo: final de la última acción escrita);
    cada acción va en el MISMO frame absoluto que en el original. Una «@T -» (esperar) que cae antes del final de la acción
    anterior (fd_bloqueo_sg4.pad: «@2500 -» con la pausa abierta hasta el 2544) no hace nada en el original salvo mover su
    reloj: se comenta y la acción siguiente lleva su +N corregido. Los repeat se despliegan."""
    out, orig, nuevo = [], libres, libres
    for raw in despliega(lineas):
        f = raw.split("#", 1)[0].split()
        if not f or f[0] in ("tail", "ports"):
            out.append(raw); continue
        if f[0][0] not in "@+":
            sys.exit(f"l2_pad.py: línea no entendida: {raw}")
        start = int(f[0][1:]) if f[0][0] == "@" else orig + int(f[0][1:])
        dur = int(f[2]) if len(f) > 2 else 4
        orig = start + dur
        resto = raw.strip()[len(f[0]):]
        if start < nuevo:
            if f[1] != "-":
                sys.exit(f"l2_pad.py: «{raw.strip()}» empieza en {start}, antes del final de la acción anterior ({nuevo})")
            out.append(f"# (sin efecto: {raw.strip()} cae en {start}, con la acción anterior hasta el {nuevo}; solo movía el reloj)")
            continue
        n = start - nuevo
        nota = "" if f[0] == f"+{n}" else f"  # ({f[0]} del original)"
        out.append(f"+{n}{resto}{nota}")
        nuevo = start + dur
    return out


def main():
    a = sys.argv[1:]
    version = None
    if "--version" in a:
        k = a.index("--version"); version = a[k + 1]; del a[k:k + 2]
    menu = "dolphin"
    if "--menu" in a:
        k = a.index("--menu"); menu = a[k + 1]; del a[k:k + 2]
        if menu not in ("dolphin", "plantilla"): sys.exit("l2_pad.py: --menu dolphin|plantilla")
    if "--libres" not in a:
        sys.exit(__doc__ or "uso: l2_pad.py PLANTILLA.pad PJ --libres L [--version G4NJDA|SG4JDA]")
    k = a.index("--libres"); libres = int(a[k + 1]); del a[k:k + 2]
    if len(a) != 2:
        sys.exit("uso: l2_pad.py PLANTILLA.pad PJ --libres L [--version G4NJDA|SG4JDA]")
    plantilla, pj = a[0], int(a[1])
    version = version or ("SG4JDA" if "_sg4" in os.path.basename(plantilla) else "G4NJDA")
    anillo = fd_pj.ANILLOS["sg4" if version == "SG4JDA" else "g4"]
    if pj not in anillo:
        sys.exit(f"l2_pad.py: el personaje {pj} no está en el anillo de {version}")
    n, k = len(anillo), anillo.index(pj)
    pasos = k if k <= n // 2 else k - n
    texto = open(plantilla, encoding="utf-8").read()
    cab, combate = corta(texto)
    hora = subprocess.check_output(["date", "+%d/%m/%y %H:%M"]).decode().strip()
    # RKO (12/11/26 22:33) — T7.22 (R): la ruta de la plantilla, relativa a la raíz del repo (no a la carpeta actual: ctest corre en la build)
    raiz = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..")
    print(f"# RKO ({hora}) — T7.22 (B): generado por tools/pad/l2/l2_pad.py {os.path.relpath(plantilla, raiz)} {pj} --libres {libres}"
          f" (versión {version}).\n# Personaje {pj} ({pasos:+d} pasos en el anillo) contra el muñeco (8); menú con márgenes y anclas para"
          f" Dolphin, ancla «libres» y\n# el combate de la plantilla con sus marcas @T relativas al ancla (el ancla = frame {libres} del"
          f" original). Cabecera de la plantilla:")
    for ln in cab:
        print("#  " + ln.lstrip("#"))
    if menu == "plantilla":
        print("# --menu plantilla: el menú de la plantilla sin tocar (mismo ritmo y mismo azar que el original en el port; NO vale para"
              " Dolphin).")
        resto = texto.split("\n")[len(cab):]
        sys.stdout.write("\n".join(resto[:len(resto) - len(combate)]) + "\n")
    else:
        sel = fd_pj.bloque(pasos, pj)
        sys.stdout.write(MENU[version].replace("{SELECCION}", sel))
    sys.stdout.write(LIBRES.replace("{K}", "3: " if menu == "dolphin" else ""))
    sys.stdout.write("\n".join(relativo(combate, libres)))


if __name__ == "__main__":
    main()
