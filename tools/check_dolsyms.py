#!/usr/bin/env python3
# RKO (26/09/26 12:10) — T4.3: comprueba que en un ejecutable del port cada variable del DOL (dolsyms.ld) resuelve a
# su dirección de consola. Si una TU portada la DEFINE (p.ej. `s32 gFoo = 5;`), PROVIDE cede, la variable vive en
# memoria del host y el juego no la ve → error. Las variables del DOL solo se declaran `extern` en el port
# (sus valores iniciales ya vienen del DOL cargado).
# Uso: check_dolsyms.py EJECUTABLE build/port/gen/dolsyms.ld
import re
import subprocess
import sys

# RKO (07/11/26 16:33) — T7.12b (A): también la base variable (dolsyms.ld con «PROVIDE(n = __gmem_ram + 0xOFF)»; las variables las
# define gen/dolsyms.S): cada una tiene que valer __gmem_ram + OFF y NO ser absoluta (tipo «A» de nm): una absoluta no la
# reubica vita-elf-create y en la Vita real el juego lee otra dirección. NM=arm-vita-eabi-nm para el ELF de la Vita.
import os

exe, ld = sys.argv[1], sys.argv[2]
texto = open(ld).read()
want = dict(re.findall(r"PROVIDE\((\w+) = ABSOLUTE\((0x[0-9A-F]+)\)\);", texto))
rel = {k: int(v, 16) for k, v in re.findall(r"PROVIDE\((\w+) = __gmem_ram \+ (0x[0-9A-F]+)\);", texto)}
bad = 0
lines = subprocess.run([os.environ.get("NM", "nm"), exe], capture_output=True, text=True).stdout.splitlines()
base = next((int(l.split()[0], 16) for l in lines if l.split()[-1:] == ["__gmem_ram"] and len(l.split()) == 3), None)
if rel and base is None:
    print(f"{exe}: base variable sin __gmem_ram")
    bad += 1
vistos = 0
for line in lines:
    p = line.split()
    if len(p) == 3 and p[2] in want and (p[1] != "A" or int(p[0], 16) != int(want[p[2]], 16)):
        print(f"{exe}: {p[2]} definida en el port ({p[1]} 0x{p[0]}) en vez de en la consola ({want[p[2]]})")
        bad += 1
    elif len(p) == 3 and p[2] in rel and base is not None:
        vistos += 1
        if p[1] in "Aa" or int(p[0], 16) != base + rel[p[2]]:
            print(f"{exe}: {p[2]} ({p[1]} 0x{p[0]}) no es __gmem_ram + 0x{rel[p[2]]:X} relativa a su sección")
            bad += 1
if rel:
    print(f"check_dolsyms: base variable, {vistos} variables del DOL en el binario, todas relativas a __gmem_ram" if not bad else "")
print(f"check_dolsyms: {'OK' if not bad else f'{bad} variable(s) mal'} ({exe})")
sys.exit(1 if bad else 0)
