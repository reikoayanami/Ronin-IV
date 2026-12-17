#!/usr/bin/env python3
# RKO (11/12/26 21:10) — F10 (adelanto de Linux, buzón 20261211-2010): vigila los símbolos débiles del código común.
# En ELF un débil cede ante uno fuerte esté donde esté; en PE/COFF (Windows, MinGW) son «weak externals» y salen distinto (T10.1: los
# stubs UNIMPL débiles ganaban a las funciones portadas). Por eso cada débil del código común está en tools/weak_permitidos.tsv con el
# motivo por el que es seguro (o lo que hay que comprobar) en Windows. La prueba falla si aparece uno que no está en la lista, o si la
# lista tiene uno que ya no existe (así se mantiene al día). Fuera de la vigilancia: port/src/vita y port/src/win32 (de una sola
# plataforma) y tools/ (herramientas de Linux; gen_guest.py ya trata PE aparte con --coff).
# Uso: check_weak.py [raíz del repo]   (sale 0 si todo cuadra, 1 si no)
import re
import sys
from pathlib import Path

RAIZ = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).resolve().parent.parent
DIRS = ["port/src", "port/include", "src", "include"]
FUERA = ("port/src/vita/", "port/src/win32/")
EXT = {".c", ".h", ".cpp", ".hpp", ".S", ".s"}
LISTA = RAIZ / "tools/weak_permitidos.tsv"

RE_ATTR = re.compile(r"__attribute__\s*\(\((?:[^()]|\([^()]*\))*\bweak\b")
RE_PRAGMA = re.compile(r"^\s*#\s*pragma\s+weak\s+(\w+)")
RE_ASM = re.compile(r"^\s*\.weak\s+(\w+)")
NO_SIMBOLO = {"__attribute__", "weak", "noinline", "section", "used", "extern", "void", "int", "unsigned", "const", "static"}


def simbolo(linea):
    sin_attr = re.sub(r"__attribute__\s*\(\((?:[^()]|\([^()]*\))*\)\)", "", linea)
    m = re.search(r"\(", sin_attr)  # puntero a función solo si el PRIMER paréntesis es (*nombre): void (*nombre)(…)
    if m:
        p = re.match(r"\(\s*\*\s*(\w+)\s*\)", sin_attr[m.start():])
        if p:
            return p.group(1)
    linea = sin_attr
    for m in re.finditer(r"(\w+)\s*[\(\[]", linea):
        if m.group(1) not in NO_SIMBOLO:
            return m.group(1)
    return "?"


def buscar():
    hallados = {}
    for d in DIRS:
        base = RAIZ / d
        if not base.is_dir():
            continue
        for f in sorted(base.rglob("*")):
            rel = f.relative_to(RAIZ).as_posix()
            if f.suffix not in EXT or not f.is_file() or rel.startswith(FUERA):
                continue
            for n, ln in enumerate(f.read_text(encoding="utf-8", errors="replace").splitlines(), 1):
                codigo = ln.split("//")[0]
                if RE_ATTR.search(codigo):
                    s, tipo = simbolo(codigo), ("def" if "{" in codigo else "decl")
                else:
                    m = RE_PRAGMA.match(codigo) or (RE_ASM.match(codigo) if f.suffix in (".S", ".s") else None)
                    if not m:
                        continue
                    s, tipo = m.group(1), "decl"
                hallados[(rel, s)] = (tipo, n)
    return hallados


def leer_lista():
    lista = {}
    for ln in LISTA.read_text(encoding="utf-8").splitlines():
        if not ln.strip() or ln.startswith("#"):
            continue
        c = ln.split("\t")
        if len(c) < 4:
            sys.exit(f"check_weak: fila mal formada en {LISTA.name}: {ln!r} (fichero, símbolo, tipo, motivo)")
        lista[(c[0], c[1])] = (c[2], c[3])
    return lista


def main():
    hallados, lista = buscar(), leer_lista()
    mal = 0
    for k, (tipo, n) in sorted(hallados.items()):
        if k not in lista:
            print(f"check_weak: NUEVO débil {k[1]} ({tipo}) en {k[0]}:{n}: en PE (Windows) no se comporta como en ELF; "
                  f"añádelo a tools/weak_permitidos.tsv con el motivo de que sea seguro, o quítalo")
            mal += 1
        elif lista[k][0] != tipo:
            print(f"check_weak: {k[1]} en {k[0]}:{n} es «{tipo}» y la lista dice «{lista[k][0]}»")
            mal += 1
    for k in sorted(set(lista) - set(hallados)):
        print(f"check_weak: {k[1]} de {k[0]} está en la lista pero ya no es débil: quítalo de tools/weak_permitidos.tsv")
        mal += 1
    print(f"check_weak: {len(hallados)} débiles en el código común, {len(lista)} en la lista, {mal} problemas")
    return 1 if mal else 0


if __name__ == "__main__":
    sys.exit(main())
