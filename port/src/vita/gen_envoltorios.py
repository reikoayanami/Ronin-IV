#!/usr/bin/env python3
# RKO (07/11/26 16:10) — T7.12b (C): genera los envoltorios de las funciones importadas de la Vita (ver trampolin.S): lee la tabla de símbolos del
# ELF enlazado SIN envolver (objdump -t) y, por cada función de una sección .vitalink.fstubs.* (los stubs de las importaciones: de
# nuestro código y de la libc/newlib), escribe en SALIDA.S un __wrap_X («ip = __real_X; b scon4_trampolin») y en SALIDA.rsp la opción
# del enlazador --wrap=X. Así la lista sale del binario y no se escribe a mano.
# Uso: gen_envoltorios.py OBJDUMP ELF SALIDA   (escribe SALIDA.S y SALIDA.rsp)
import subprocess
import sys

# Fuera del envoltorio: las rutinas de memoria de la Clib de SceLibKernel (memcpy, memmove y memset de newlib van a ellas). Son código
# en modo usuario que nunca entra en el kernel, así que no hay comprobación del SP que esquivar, y son las más llamadas (cientos por
# frame): con trampolín costarían en cada memcpy del juego. Todo lo demás (E/S, mutex, TLS, reloj…) puede entrar en el kernel: envuelto.
SIN_ENVOLVER = {"sceClibMemcpy", "sceClibMemmove", "sceClibMemset", "sceClibMemcmp", "sceClibMemchr"}


def main():
    objdump, elf, salida = sys.argv[1:4]
    t = subprocess.run([objdump, "-t", elf], check=True, capture_output=True, text=True).stdout
    nombres = set()
    for linea in t.splitlines():
        c = linea.split()
        # «813c34d0 g     F .vitalink.fstubs.SceIofilemgr	00000010 sceIoClose» (las de sección son «l d»)
        if len(c) >= 5 and any(x.startswith(".vitalink.fstubs.") for x in c) and " d " not in linea[8:18]:
            nombre = c[-1]
            if not nombre.startswith(".vitalink") and nombre not in SIN_ENVOLVER:
                nombres.add(nombre)
    if not nombres:
        sys.exit(f"gen_envoltorios: no hay funciones importadas en {elf}")
    nombres = sorted(nombres)
    s = ["/* RKO — generado por port/src/vita/gen_envoltorios.py desde el ELF sin envolver. NO EDITAR. */",
         "    .syntax unified", "    .arch armv7-a", "    .arm", "    .text"]
    for n in nombres:
        s += [f"    .globl __wrap_{n}", f"    .type __wrap_{n}, %function", "    .align 2", f"__wrap_{n}:",
              f"    movw ip, #:lower16:__real_{n}", f"    movt ip, #:upper16:__real_{n}", "    b scon4_trampolin",
              f"    .size __wrap_{n}, .-__wrap_{n}"]
    s.append('    .section .note.GNU-stack,"",%progbits')
    open(salida + ".S", "w").write("\n".join(s) + "\n")
    open(salida + ".rsp", "w").write("".join(f"--wrap={n}\n" for n in nombres))
    print(f"gen_envoltorios: {len(nombres)} funciones importadas envueltas")


if __name__ == "__main__":
    main()
