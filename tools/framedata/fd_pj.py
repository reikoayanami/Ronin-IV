#!/usr/bin/env python3
# RKO (17/10/26 08:09) — T5.69: guion de frame data para cualquier personaje a partir de una plantilla fd_*.pad (la de Ino).
# La pantalla de selección de G4NJDA es un anillo vertical de 20 personajes que empieza en el 8 (el cursor de P1 sale ahí);
# las plantillas bajan 10 veces hasta el 9 (ino). Este script cambia ese bloque por el camino más corto hasta el personaje
# pedido (abajo con SY-, arriba con SY+, como mucho 10 pasos), así que el combate nunca empieza más tarde que en la
# plantilla y las marcas absolutas (@2100 de la pausa, @2300 de los ataques) siguen valiendo. El rival es siempre el muñeco
# (8). Uso: fd_pj.py PLANTILLA.pad PJ [--anillo g4|sg4] > guion.pad
# RKO (17/10/26 08:33) — T5.70: --anillo sg4 (el anillo de SCON4, distinto) y --pos=K (K pasos: > 0 abajo, < 0 arriba; para
# sondear qué personaje hay en cada casilla sin conocer el anillo).
import re
import sys

# SCON4 (sondeado en T5.70 con --pos=-22…22 y la ISO SG4JDA): 39 casillas; la última (un paso hacia arriba desde el 8)
# hace caer el port en seq_init con chr = 28077 al empezar el combate (la caída de «1人から4人»); va como None.
ANILLOS = {"g4": [8, 1, 7, 3, 11, 4, 25, 13, 10, 24, 9, 27, 16, 12, 18, 14, 26, 23, 32, 33],
           "sg4": [8, 38, 1, 37, 7, 3, 11, 4, 25, 13, 10, 24, 9, 27, 16, 12, 17, 18, 26, 14, 15, 2, 6, 5, 21, 22, 30,
                   23, 29, 19, 39, 32, 33, 34, 35, 31, 28, 36, None]}
BLOQUE = re.compile(r"^repeat 10\n\+30 SY- 4[^\n]*\nend\n", re.M)


def bloque(pasos, que):
    if pasos == 0:
        return ""
    if pasos > 0:
        return f"repeat {pasos}\n+30 SY- 4               # P1: {pasos} abajo en el anillo → {que}\nend\n"
    return f"repeat {-pasos}\n+30 SY+ 4               # P1: {-pasos} arriba en el anillo → {que}\nend\n"


def main():
    args = sys.argv[1:]
    anillo = "g4"
    if "--anillo" in args:
        i = args.index("--anillo")
        anillo = args[i + 1]
        del args[i:i + 2]
    if len(args) != 2:
        sys.exit("uso: fd_pj.py PLANTILLA.pad PJ [--anillo g4|sg4]   |   fd_pj.py PLANTILLA.pad --pos=K")
    plantilla = args[0]
    texto = open(plantilla, encoding="utf-8").read()
    if len(BLOQUE.findall(texto)) != 1:
        sys.exit(f"fd_pj.py: {plantilla} no tiene exactamente un bloque «repeat 10 / +30 SY- 4 / end» de selección")
    if args[1].startswith("--pos="):
        pasos = int(args[1][6:])
        nuevo, que, origen = bloque(pasos, f"casilla {pasos}"), f"casilla {pasos}", f"{pasos} pasos"
    else:
        pj = int(args[1])
        ring = ANILLOS[anillo]
        if pj not in ring:
            sys.exit(f"fd_pj.py: el personaje {pj} no está en el anillo {anillo}: {ring}")
        k, n = ring.index(pj), len(ring)
        pasos = k if k <= n // 2 else k - n
        nuevo, origen = bloque(pasos, pj), f"posición {k} del anillo {anillo}"
        que = pj
    print(f"# Generado por tools/framedata/fd_pj.py desde {plantilla} para {que if isinstance(que, str) else 'el personaje ' + str(que)} ({origen}).")
    sys.stdout.write(BLOQUE.sub(nuevo, texto))


if __name__ == "__main__":
    main()
