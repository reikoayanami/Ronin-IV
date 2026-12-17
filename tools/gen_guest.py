#!/usr/bin/env python3
# RKO (26/09/26 11:30) — T4.3: genera el enlace entre el port y el DOL a partir de config/<v>/symbols.txt.
#   dolvars.h   #define DV_ADDR_<n>/DV_SIZE_<n> de cada variable del DOL (dirección de consola y tamaño)
#   dolsyms.ld  PROVIDE(<n> = 0x8...) para que `extern T <n>;` en C resuelva a su dirección de consola (la RAM
#               de consola está en identidad, ver ADR 003); PROVIDE cede si una TU del port la define (check lo detecta)
#   fntable.c   un stub UNIMPL débil por función (lo reemplaza la versión portada al enlazar) + tabla ordenada
#               dirección de consola ↔ función del host (para punteros a función guardados en RAM de consola)
#   names.tsv   nombre original → nombre C → dirección → tipo (para depurar)
# Nombres: los inválidos en C (@62, nlVector3::Set…) pasan a gsym_<ADDR>; los static (scope:local) y los duplicados
# llevan sufijo _<ADDR>; los que chocan con libc/libm/libgcc, palabras clave, main o nombres reservados (__x, _X) llevan
# prefijo guest_ (el código portado usa la libc del host para memcpy, sin, sprintf…).
# Uso: gen_guest.py --version G4NJDA --out build/port/gen [--base-variable]
# RKO (07/11/26 12:28) — T7.12b (A): --base-variable (opción de CMake SCON4_GMEM_BASE; la Vita, ADR 005): dolsyms.ld con símbolos
# RELATIVOS a la RAM de consola del binario, PROVIDE(n = __gmem_ram + (dirección - 0x80000000)), en vez de absolutos: así el
# cargador (PIE, ELF reubicable de la Vita) los mueve con __gmem_ram. Sin la opción, la salida es la de siempre, byte a byte.
import argparse
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DATA_SECTIONS = {".data", ".bss", ".sdata", ".sbss", ".rodata", ".sdata2", ".sbss2", ".init", ".dtors", ".ctors"}
C_KEYWORDS = set("""auto break case char const continue default do double else enum extern float for goto if inline int
long register restrict return short signed sizeof static struct switch typedef union unsigned void volatile while _Bool
_Complex _Imaginary _Alignas _Alignof _Atomic _Generic _Noreturn _Static_assert _Thread_local asm typeof""".split())
RESERVED = {"main", "_start", "_init", "_fini", "start", "environ", "stdin", "stdout", "stderr", "errno"}
# RKO (11/12/26 20:00) — F10 (decisión de la sesión de Linux, buzón 20261211-1929): nombres del DOL que el C del JUEGO define y que alguna
# plataforma exporta (terminate: la UCRT de Windows sí, glibc no). Se renombran SIEMPRE a guest_…, en todas las plataformas, y gnames.h los
# traduce para el C del juego: el mismo names.tsv en Linux y en Windows. Si sale otro, va aquí (los de la libc estándar que el juego no
# define siguen saliendo de host_symbols*).
RESERVED_JUEGO = {"terminate"}
RESERVED |= RESERVED_JUEGO
# RKO (11/12/26 18:29) — T10.0: los ficheros generados siempre en UTF-8 y con LF (en Windows, Python escribe cp1252 y CRLF por defecto)
UTF8 = {"encoding": "utf-8", "newline": "\n"}


def escribir(ruta, texto):
    # RKO (12/12/26 15:11) — T10.11: Path.write_text(newline=) pide Python 3.10 y el Steam Runtime «sniper» (build de la Deck) trae el 3.9
    with open(ruta, "w", **UTF8) as f:
        f.write(texto)
HEADER = "/* RKO — generado por tools/gen_guest.py desde config/{v}/symbols.txt ({n} símbolos). NO EDITAR. */\n"


def host_symbols_mingw(cc):
    # RKO (11/12/26 18:27) — T10.0 (F10, ADR 009): Windows (MinGW-w64 UCRT64) no tiene libc.so.6: los nombres que choca el C del DOL son los
    # que definen las bibliotecas con las que enlaza gcc (la UCRT por su biblioteca de importación, mingwex/mingw32 con lo que MinGW añade,
    # libm, winpthread y libgcc). Se buscan con «cc -print-file-name» (las del propio compilador, no las de otro MinGW del PATH).
    names = set()
    for lib in ("libucrt.a", "libmingwex.a", "libmingw32.a", "libm.a", "libmoldname.a", "libwinpthread.a", "libgcc.a"):
        ruta = subprocess.run([cc, f"-print-file-name={lib}"], capture_output=True, text=True, check=True).stdout.strip()
        if not Path(ruta).is_file():
            sys.exit(f"gen_guest: {cc} no encuentra {lib} (dio «{ruta}»)")
        out = subprocess.run(["nm", "--defined-only", ruta], capture_output=True, text=True, check=True).stdout
        nuevos = set()
        for ln in out.splitlines():
            p = ln.split()
            if len(p) == 3 and p[1] != "?":  # «dirección tipo nombre»; las cabeceras «fichero.o:» no tienen 3 campos
                n = p[2]
                nuevos.add(n[len("__imp_"):] if n.startswith("__imp_") else n)
        if not nuevos:
            sys.exit(f"gen_guest: nm no da símbolos de {ruta}")
        names |= nuevos
    return names


def host_symbols():
    # RKO (24/11/26 19:41) — T8.27 (B): antes solo /usr/lib/<lib> (Arch). En Debian/Steam Runtime (la build portable, tools/deck/)
    # están en /lib/x86_64-linux-gnu: nm fallaba callado, no se renombraba nada y los stubs débiles memset/strcmp… del DOL tapaban
    # a los de la libc (recursión en gunimpl_hit al arrancar). Ahora se buscan en varias rutas y, si falta una, se para.
    names = set()
    for lib in ("libc.so.6", "libm.so.6", "libgcc_s.so.1"):
        rutas = [d + lib for d in ("/usr/lib/", "/usr/lib64/", "/lib/x86_64-linux-gnu/", "/usr/lib/x86_64-linux-gnu/", "/lib64/")]
        ruta = next((r for r in rutas if Path(r).is_file()), None)
        if ruta is None:
            sys.exit(f"gen_guest: no encuentro {lib} del host (buscado en {', '.join(rutas)})")
        out = subprocess.run(["nm", "-D", "--defined-only", ruta], capture_output=True, text=True, check=True).stdout
        nuevos = {ln.split()[-1].split("@")[0] for ln in out.splitlines() if ln.strip()}
        if not nuevos:
            sys.exit(f"gen_guest: nm no da símbolos de {ruta}")
        names |= nuevos
    return names


def parse(version):
    syms = []
    for ln in (ROOT / "config" / version / "symbols.txt").read_text(encoding="utf-8").splitlines():
        m = re.match(r"^(\S+) = (\.\w+):0x([0-9A-F]+);.*?type:(\w+)(.*)$", ln)
        if not m:
            continue
        name, sec, addr, typ, rest = m.groups()
        size = re.search(r"size:0x([0-9A-F]+)", rest)
        syms.append({"name": name, "sec": sec, "addr": int(addr, 16), "type": typ,
                     "size": int(size.group(1), 16) if size else 0, "local": "scope:local" in rest})
    return syms


def c_names(syms, host):
    count = {}
    for s in syms:
        count[s["name"]] = count.get(s["name"], 0) + 1
    used = set()
    for s in syms:
        n = s["name"]
        if not re.match(r"^[A-Za-z_][A-Za-z0-9_]*$", n):
            c = f"gsym_{s['addr']:08X}"
        else:
            c = n
            if s["local"] or count[n] > 1:
                c = f"{n}_{s['addr']:08X}"
            if (c in host or c in C_KEYWORDS or c in RESERVED or c.startswith("__")
                    or re.match(r"^_[A-Z]", c)):
                c = "guest_" + c
        while c in used:  # último recurso: mismo nombre y dirección en dos secciones
            c += "_"
        used.add(c)
        s["c"] = c


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--version", default="G4NJDA")
    ap.add_argument("--out", type=Path, default=ROOT / "build/port/gen")
    ap.add_argument("--base-variable", action="store_true",
                    help="dolsyms.ld relativo a __gmem_ram (GMEM_BASE_VARIABLE) en vez de absoluto en 0x8xxxxxxx")
    # RKO (11/12/26 18:27) — T10.0: --coff (Windows, PE/COFF): los nombres del host salen de las bibliotecas de MinGW de --cc y dolsyms.S
    # sin las directivas solo-ELF (.type/.size). Sin la opción, la salida es la de siempre, byte a byte.
    ap.add_argument("--coff", action="store_true", help="destino PE/COFF (Windows, MinGW-w64)")
    ap.add_argument("--cc", default="gcc", help="con --coff: el gcc de MinGW cuyas bibliotecas dan los nombres del host")
    a = ap.parse_args()
    sys.stdout.reconfigure(encoding="utf-8")  # T10.0: el «→» del resumen (en Windows, stdout a una tubería es cp1252)
    a.out.mkdir(parents=True, exist_ok=True)
    syms = parse(a.version)
    c_names(syms, host_symbols_mingw(a.cc) if a.coff else host_symbols())
    hdr = HEADER.format(v=a.version, n=len(syms))
    funcs = sorted((s for s in syms if s["type"] == "function"), key=lambda s: s["addr"])
    data = sorted((s for s in syms if s["type"] == "object" and s["sec"] in DATA_SECTIONS), key=lambda s: s["addr"])

    # dolvars.h
    lines = [hdr, "#ifndef SCON4_GEN_DOLVARS_H", "#define SCON4_GEN_DOLVARS_H",
             "/* DV(T, n): la variable n del DOL vista como T (big-endian: T debe ser DISC_STRUCT o un escalar leído",
             " * con cuidado). Normalmente basta con `extern T n;` gracias a dolsyms.ld. */",
             "#define DV(T, n) (*GP_RAW(T, DV_ADDR_##n))  /* T7.12b (A): GP_RAW (gmem.h), también con base variable */"]
    for s in data:
        lines.append(f"#define DV_ADDR_{s['c']} 0x{s['addr']:08X}u")
        lines.append(f"#define DV_SIZE_{s['c']} 0x{s['size']:X}u")
    lines.append("#endif")
    escribir(a.out / "dolvars.h", "\n".join(lines) + "\n")

    # dolsyms.ld (script implícito: se pasa al enlazador como una entrada más)
    ld = [f"/* RKO — generado por tools/gen_guest.py ({a.version}). NO EDITAR. */"]
    if a.base_variable:  # T7.12b (A): relativo a la RAM de consola del binario (se reubica con ella)
        ld[0] = f"/* RKO — generado por tools/gen_guest.py ({a.version}, --base-variable). NO EDITAR. */"
        ld += [f"PROVIDE({s['c']} = __gmem_ram + 0x{s['addr'] - 0x80000000:07X});" for s in data]
    else:
        ld += [f"PROVIDE({s['c']} = ABSOLUTE(0x{s['addr']:08X}));" for s in data]  # ABSOLUTE: en PIE no se reubica
    # RKO (11/12/26 18:52) — T10.1 (F10, ADR 009): en PE/COFF no hay débiles como los de ELF: `.weak` (y __attribute__((weak))) son «weak
    # externals», y con ld 2.47 salían mal (el símbolo por defecto de un stub de fntable.c caía en .xdata y no en su sección; los resueltos a
    # su defecto, absolutos y sin reubicación de base; test_seq saltaba a mitad de una función). Con --coff, lo débil se hace con PROVIDE,
    # que tiene la misma regla (solo define lo que nadie define): las variables del DOL, con las líneas de arriba (dolsyms.S ya no las
    # trae), y cada función del DOL, «PROVIDE(n = gstub_n)», su stub UNIMPL fuerte de fntable.c. Los valores de PROVIDE son absolutos: el
    # .exe va con base fija (port/src/win32/CMakeLists.txt, --disable-dynamicbase).
    if a.coff:
        # (T10.3: fntable.o lo saca -Wl,--undefined=gfn_table, en port/src/win32/CMakeLists.txt, y este script va al final del enlace)
        ld += [f"PROVIDE({s['c']} = gstub_{s['c']});" for s in funcs]
    escribir(a.out / "dolsyms.ld", "\n".join(ld) + "\n")

    # RKO (07/11/26 16:33) — T7.12b (A): dolsyms.S, la RAM de consola y las variables del DOL de verdad RELATIVAS a su sección. Un PROVIDE
    # fuera de SECTIONS deja el símbolo SHN_ABS (aunque sea «__gmem_ram + off»): ld de x86-64 en PIE le suma la base, pero
    # vita-elf-create no reubica las referencias a símbolos absolutos y en la Vita real (que carga el módulo reubicado, 1 MiB
    # más arriba) el juego leía basura (gmem: puntero fuera de la ventana en initialize.c:221). Aquí __gmem_ram es .bss de este
    # fichero y cada variable `.weak` + `.set n, __gmem_ram + off`: GAS la deja en .bss con valor = off (relativa a la sección)
    # y .weak hace de PROVIDE frente a una definición fuerte en C (check_dolsyms.py lo caza). Solo se ensambla con
    # SCON4_GMEM_BASE (port/CMakeLists.txt); sin la opción el fichero queda vacío. dolsyms.ld se sigue generando (sus
    # PROVIDE no hacen nada si el símbolo ya está definido).
    sa = [f"/* RKO — generado por tools/gen_guest.py ({a.version}{', --base-variable' if a.base_variable else ''}). NO EDITAR. */"]
    if a.base_variable and a.coff:  # T10.0: PE/COFF no tiene .type/.size de ELF ni .note.GNU-stack
        # T10.1: solo la RAM de consola; las variables del DOL, por los PROVIDE de dolsyms.ld (en PE, `.weak` no hace de PROVIDE)
        sa += ["    .section .bss", "    .balign 4096", "    .globl __gmem_ram", "__gmem_ram:", "    .space 0x2000000"]
    elif a.base_variable:
        sa += ["#if defined(__linux__)", "    .section .note.GNU-stack,\"\",%progbits", "#endif",
               "    .section .bss", "    .balign 4096", "    .globl __gmem_ram", "    .type __gmem_ram, %object",
               "    .size __gmem_ram, 0x2000000", "__gmem_ram:", "    .space 0x2000000"]
        for s in data:
            sa += [f"    .weak {s['c']}", f"    .type {s['c']}, %object", f"    .size {s['c']}, {max(s['size'], 1)}",
                   f"    .set {s['c']}, __gmem_ram + 0x{s['addr'] - 0x80000000:07X}"]
    escribir(a.out / "dolsyms.S", "\n".join(sa) + "\n")

    # fntable.c
    fn = [hdr, '#include "guestfn.h"', "",
          "/* Stubs UNIMPL: débiles, así la función portada (fuerte) los sustituye al enlazar. Firma K&R `()`:",
          " * aceptan cualquier llamada; en modo tolerante devuelven 0 (en xmm0 queda basura si se esperaba float). */",
          "#pragma GCC diagnostic ignored \"-Wstrict-prototypes\"",
          "#pragma GCC diagnostic ignored \"-Wold-style-definition\""]
    if a.coff:
        # T10.1: stubs FUERTES gstub_n en .text$gunimpl_m, entre las marcas __start_/__stop_gunimpl_stubs (.text$gunimpl_a y _z: ld de PE junta
        # las .text$… ordenadas por el sufijo); el nombre n lo pone el PROVIDE de dolsyms.ld si nadie lo define. Aquí, n solo se declara.
        fn += ["__asm__(\".section .text$gunimpl_a,\\\"xr\\\"\\n.globl __start_gunimpl_stubs\\n__start_gunimpl_stubs:\\n\"",
               "        \".section .text$gunimpl_z,\\\"xr\\\"\\n.globl __stop_gunimpl_stubs\\n__stop_gunimpl_stubs:\\n.text\\n\");"]
        for s in funcs:
            fn.append(f"__attribute__((noinline, used, section(\".text$gunimpl_m\"))) unsigned long long gstub_{s['c']}() "
                      f"{{ return gunimpl_hit(0x{s['addr']:08X}u, \"{s['name']}\", __builtin_return_address(0)); }}")
            fn.append(f"unsigned long long {s['c']}();")
    for s in (funcs if not a.coff else []):
        fn.append(f"__attribute__((weak, noinline, section(\"gunimpl_stubs\"))) unsigned long long {s['c']}() "
                  f"{{ return gunimpl_hit(0x{s['addr']:08X}u, \"{s['name']}\", __builtin_return_address(0)); }}")
    fn += ["", "const GuestFn gfn_table[] = {"]
    fn += [f"    {{0x{s['addr']:08X}u, \"{s['name']}\", (void*){s['c']}}}," for s in funcs]
    fn += ["};", f"const unsigned gfn_count = {len(funcs)};", ""]
    escribir(a.out / "fntable.c", "\n".join(fn))

    # RKO (26/09/26 21:40) — T5.11: el C del juego usa los nombres originales; en el port, los reservados (_X…, __x…)
    # se renombran a guest_… (y alguno chocaría con la libc: __assert). gnames.h los mapea con #define para que las
    # llamadas lleguen a la función del DOL (portada o su stub) y las definiciones del juego sustituyan al stub.
    gn = ["/* Generado por tools/gen_guest.py: nombres reservados del DOL → nombre C del port. No editar. */",
          "#ifndef GNAMES_H", "#define GNAMES_H"]
    gn += [f"#define {s['name']} {s['c']}" for s in funcs
           if s["c"] != s["name"] and (s["name"].startswith("_") or s["name"] in RESERVED_JUEGO) and re.fullmatch(r"[A-Za-z_]\w*", s["name"])]
    gn += ["#endif", ""]
    escribir(a.out / "gnames.h", "\n".join(gn))

    escribir(a.out / "names.tsv", "original\tc\tdireccion\ttipo\tseccion\n" + "".join(
        f"{s['name']}\t{s['c']}\t0x{s['addr']:08X}\t{s['type']}\t{s['sec']}\n" for s in syms))
    renamed = sum(1 for s in funcs + data if s["c"] != s["name"])
    print(f"gen_guest {a.version}: {len(funcs)} funciones, {len(data)} variables, {renamed} renombradas → {a.out}")


if __name__ == "__main__":
    main()
