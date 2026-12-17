#!/usr/bin/env python3
# RKO (03/12/26 18:58) — T9.12b-3 (B): D7, la tabla de pares 1.ª instancia ↔ 2.ª (i2_) del banco d7 ya enlazado (la de pares.py de build/t912b2/a/d7,
# A, T9.12b-2): objetos de .data/.bss (los estáticos del host que banco_d7.c copia a la 2.ª antes de cada dibujo, traduciendo punteros) y funciones
# (para traducir los punteros a función que haya en ellos). Locales emparejados por (FICHERO, nombre); globales por nombre. Direcciones DE ENLACE: en
# la Vita el módulo se reubica (dos segmentos, cada uno con su desplazamiento), así que banco_d7.c las corrige con la dirección de verdad de dos anclas:
# __gmem_ram (datos) y banco_d7_preparar (código). La tabla va en el .vpk (app0:d7_pares.txt) o, en Linux, junto al binario.
# Formato (texto): «A ram <dir>» y «A fn <dir>» (las anclas), «O <a1> <a2> <tam> <nombre>» y «F <f1> <f2>» (hex, sin 0x).
# Uso: d7_pares.py READELF ELF SALIDA
import re
import subprocess
import sys

readelf, exe, sal = sys.argv[1:4]
secs = set()
usadas = []
for l in subprocess.run([readelf, "-SW", exe], capture_output=True, text=True, check=True).stdout.splitlines():
    m = re.match(r"\s*\[\s*(\d+)\]\s+(\S+)", l)
    # .data y .bss (y sus .data.X/.bss.X si el enlazador no las juntó); .data.rel.ro es de solo lectura tras RELRO (Linux); .tdata/.tbss (TLS) no
    if m and re.fullmatch(r"\.(data|bss)(\.(?!rel\.ro).*)?", m.group(2)):
        secs.add(m.group(1))
        usadas.append(m.group(2))
out = subprocess.run([readelf, "-sW", exe], capture_output=True, text=True, check=True).stdout
fichero = None
loc, glob = {}, {}
tabla = None
for l in out.splitlines():
    if l.startswith("Symbol table '"):
        tabla = l.split("'")[1]
        fichero = None
        continue
    if tabla != ".symtab":
        continue
    c = l.split()
    if len(c) < 8 or not c[0].endswith(":") or c[1] == "Value":
        continue
    val = int(c[1], 16)
    tam = int(c[2], 16) if c[2].startswith("0x") else int(c[2])
    tipo, bind, ndx, nom = c[3], c[4], c[6], c[7]
    if tipo == "FILE":
        fichero = nom
        continue
    if ndx in ("UND", "ABS") or tipo not in ("OBJECT", "FUNC"):
        continue
    i2 = nom.startswith("i2_")
    base = nom[3:] if i2 else nom
    d, k = (loc, (fichero, base)) if bind == "LOCAL" else (glob, base)
    e = d.setdefault(k, [None, None])
    j = 1 if i2 else 0
    e[j] = "DUP" if e[j] is not None else (val, tam, tipo, ndx)
anclas = {}
for k in ("__gmem_ram", "banco_d7_preparar"):
    e = glob.get(k)
    if not e or e[0] in (None, "DUP"):
        sys.exit(f"d7_pares: falta el ancla {k} en {exe}")
    anclas[k] = e[0][0]
n = {"O": 0, "F": 0, "solo1": 0, "solo2": 0, "dup": 0}
with open(sal, "w") as f:
    f.write(f"A ram {anclas['__gmem_ram']:x}\nA fn {anclas['banco_d7_preparar']:x}\n")
    for d in (loc, glob):
        for k, (a, b) in d.items():
            nom = k[1] if isinstance(k, tuple) else k
            if a == "DUP" or b == "DUP":
                n["dup"] += 1
                continue
            if a is None:
                n["solo2"] += 1
                continue
            if b is None:
                n["solo1"] += 1
                continue
            if a[2] == "FUNC" and b[2] == "FUNC":
                f.write(f"F {a[0]:x} {b[0]:x}\n")
                n["F"] += 1
            elif a[2] == "OBJECT" and a[1] > 0 and a[1] == b[1] and a[3] in secs and b[3] in secs:
                f.write(f"O {a[0]:x} {b[0]:x} {a[1]:x} {nom}\n")
                n["O"] += 1
print(f"d7_pares: {n} (secciones {', '.join(usadas)})")
