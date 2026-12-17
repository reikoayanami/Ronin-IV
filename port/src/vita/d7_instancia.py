#!/usr/bin/env python3
# RKO (03/12/26 18:55) — T9.12b-3 (B): D7, la 2.ª instancia del juego para el banco d7 (opción SCON4_BANCO_D7; la receta de build/t912b2/a/d7 de
# T9.12b-2, A). (1) «ld -r --whole-archive» de las bibliotecas del juego → inst.o (todo el juego + HSD + el SO/GX/FIFO/MusyX del port + fntable +
# guestmem/guestfn/coro + gen/dolsyms.S); (2) «objcopy --redefine-syms» de TODOS los símbolos definidos (globales y locales) con el prefijo i2_ →
# inst2.o (mejor que --prefix-symbols, que renombraría también los indefinidos: la libc y las importaciones de la Vita, que así siguen yendo a la
# misma función y, en la Vita, por el mismo __wrap_X del trampolín). Comprueba: 0 símbolos ABS (el módulo de la Vita se reubica), 0 COMMON, 0
# definidos sin prefijo, y ningún indefinido de la RAM de consola (lbl_/fn_8… de gen/dolsyms) ni de las propias bibliotecas: la 2.ª instancia no
# puede tocar la RAM de la 1.ª por un símbolo sin prefijo. Escribe en DIR: inst2.o, d7_renombre.txt (la lista) y d7_indefinidos.txt (lo que queda
# compartido con la 1.ª, para el informe).
# Uso: d7_instancia.py LD NM OBJCOPY DIR LIB.a…
import os
import subprocess
import sys


def nm(herr, obj):
    return subprocess.run([herr, obj], check=True, capture_output=True, text=True).stdout.splitlines()


def main():
    ld, nmh, objcopy, d = sys.argv[1:5]
    libs = sys.argv[5:]
    inst, inst2 = os.path.join(d, "d7_inst.o"), os.path.join(d, "inst2.o")
    subprocess.run([ld, "-r", "-o", inst, "--whole-archive"] + libs + ["--no-whole-archive"], check=True)
    renombrar, malos = set(), []
    for l in nm(nmh, inst):
        c = l.split()
        if len(c) < 3:
            continue  # indefinidos («U nombre»)
        t, n = c[1], c[2]
        if n.startswith("$") or n.startswith(".L"):
            continue  # símbolos de mapeo de ARM ($a/$t/$d) y etiquetas locales
        if t in "aA":
            malos.append("ABS " + n)
        if t in "cC":
            malos.append("COMMON " + n)
        renombrar.add(n)
    lista = os.path.join(d, "d7_renombre.txt")
    with open(lista, "w") as f:
        for n in sorted(renombrar):
            f.write(f"{n} i2_{n}\n")
    tmp = inst2 + ".tmp"
    subprocess.run([objcopy, "--redefine-syms=" + lista, inst, tmp], check=True)
    indef = []
    for l in nm(nmh, tmp):
        c = l.split()
        if len(c) == 2 and c[0] in "Uw":
            indef.append(c[1])
            if c[1].startswith("lbl_") or c[1].startswith("fn_8") or c[1] in renombrar:
                malos.append("INDEFINIDO SIN PREFIJO " + c[1])
        elif len(c) >= 3 and not c[2].startswith("$") and not c[2].startswith(".L") and not c[2].startswith("i2_"):
            malos.append("DEFINIDO SIN PREFIJO " + c[2])
    with open(os.path.join(d, "d7_indefinidos.txt"), "w") as f:
        f.write("".join(n + "\n" for n in sorted(set(indef))))
    print(f"d7_instancia: {len(renombrar)} símbolos renombrados con i2_; {len(set(indef))} indefinidos compartidos con la 1.ª (d7_indefinidos.txt)")
    if malos:
        print("d7_instancia: MAL:\n  " + "\n  ".join(malos[:40]), file=sys.stderr)
        sys.exit(1)  # inst2.o no se escribe (queda inst2.o.tmp para mirarlo)
    os.replace(tmp, inst2)


main()
