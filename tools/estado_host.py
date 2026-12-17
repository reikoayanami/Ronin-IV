#!/usr/bin/env python3
# RKO (07/11/26 08:03) — T7.19 (C): el estado del host. Lista las variables con almacenamiento estático (static de fichero o de
# función, globales, TLS) que el port define en la memoria del HOST —no en la RAM de consola— dentro de los objetivos que acaban en
# el proceso del juego (scon4-core y sus bibliotecas), y las compara con la tabla versionada tools/estado_host.tsv, que dice de
# cada una su clase: «juego» (estado que la consola tendría en su RAM o en sus registros: en L3 tiene que ir a un estado
# serializable), «presentacion» (ventana, aurora, sonido, limitador, visor: puede vivir en el host, ADR 006) o «herramienta»
# (registros, volcados, diagnósticos, oráculos). La columna l3 dice qué hará el rollback con ella: «guardar» (va al estado
# serializable), «fijo» (se fija al arrancar o al abrir un fichero y no cambia en la partida: no se guarda, pero las dos
# instancias tienen que tenerlo igual) o «no» (no se guarda). juego → guardar|fijo; herramienta → no; presentacion → no, o
# guardar solo para el estado de la «GPU» (el registro de gxdec dentro de un GxTrad o GxDec: lo guarda y lo reemite la API de
# estado de GX, ADR 006 punto 5, imagen.md §3.6; el juego no lo lee, pero la imagen sí). Regla de F7 (docs/f7/imagen.md §3.6,
# verificacion.md §4.3): el estado nuevo del juego no puede esconderse en estáticos del host sin que se vea: «comprueba» FALLA si
# aparece una variable que la tabla no tiene, o una fila con clase o l3 desconocidas. NO mueve nada (eso es L3): solo inventario,
# regla y prueba.
#
# Fuente: objdump -t (binutils; OBJDUMP=… lo cambia) sobre los .o que build.ninja (o build.make, con el generador Makefile de
# tools/check.sh) dice que tiene la build, y de qué fuente. Se cuentan los símbolos de objeto (bandera O) en .bss*, .data*
# (salvo .data.rel.ro*, que es constante tras la reubicación), .tbss*/.tdata* (TLS) y *COM*; .rodata* y .data.rel.ro* son
# constantes y no cuentan. Un static de función de GCC sale como
# «nombre.N» con un N que cambia al editar el fichero: la tabla lo guarda como «nombre.%» y n = cuántos hay en ese fichero.
# El tamaño es el de x86-64 (en la Vita los punteros miden 4): «comprueba» solo AVISA si cambia; «actualiza» lo reescribe.
# Uso:
#   estado_host.py lista --build DIR [--build DIR…]            una fila por variable (TSV: fichero símbolo n bytes sección objetivo)
#   estado_host.py comprueba --build DIR… [--estricto]         la tabla frente a las builds; código 1 si hay algo sin clasificar
#                                                              (--estricto: también si una fila de la tabla no sale en ninguna build)
#   estado_host.py resumen --build DIR… [--md]                 variables y bytes por clase y por fichero
#   estado_host.py actualiza --build DIR…                      reescribe bytes y n desde las builds y añade las variables nuevas con
#                                                              clase «?» (que «comprueba» rechaza hasta que alguien las clasifique)
#   estado_host.py prueba --dir DIR                            la prueba sin datos del juego (C sintético compilado con cc en DIR)
# --tabla F cambia la tabla (por defecto tools/estado_host.tsv). Solo la biblioteca estándar.
import argparse
import os
import re
import shutil
import subprocess
import sys

RAIZ = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
TABLA = os.path.join(RAIZ, "tools", "estado_host.tsv")
COLUMNAS = ["fichero", "simbolo", "n", "bytes", "clase", "l3", "porque"]
CLASES = ("juego", "presentacion", "herramienta")
L3 = ("guardar", "fijo", "no")

# Objetivos de CMake cuyo código acaba en el proceso del juego (scon4-core). Todo objetivo de la build tiene que estar aquí o en
# IGNORADOS (o empezar por test_): uno nuevo hace fallar «comprueba» hasta que alguien decida si entra en el inventario.
INCLUIDOS = {"scon4-core", "scon4_game", "scon4_os", "scon4_gen", "scon4_guest", "scon4_gx", "scon4_entrada_sdl", "scon4_visor",
             "scon4_ventana", "scon4_red"}  # RKO (12/12/26 06:18) — T10.7: scon4_red (la red local) acaba en scon4-core
# Programas aparte (no son el proceso del juego): herramientas de volcado y visores, y el asistente de mando.
IGNORADOS = {"gxdec_volcar", "dff_info", "hsdv-volcar", "scon4-mando", "dffview", "hsdview", "scon4_hsdv"}
# RKO (07/11/26 12:46) — T7.12b (C): el banco de medida de la Vita (port/src/vita: scon4-banco y su plataforma scon4_vita_plat) es otro programa:
# arranca el mismo juego que scon4-core, pero sus estáticos (muestras de tiempo, pases) son de la herramienta y no del proceso del juego.
IGNORADOS |= {"scon4-banco", "scon4_vita_plat"}
# RKO (20/11/26 01:33) — T8.16 (A): mx_lista_volcar lee volcados de la cola de la DSP fuera del juego (herramienta, no acaba en scon4-core)
IGNORADOS |= {"mx_lista_volcar"}
# RKO (27/11/26 17:02) — T9.8 (B): gxtrad_flujo, la red del corte de T9.8 (pasa .dff por gxtrad fuera del juego; herramienta, no acaba en scon4-core)
IGNORADOS |= {"gxtrad_flujo"}
# RKO (27/11/26 23:30) — T9.9a (A): gxpaq_medir (A) y gxpaq_red (B) pasan .dff por gxpaq fuera del juego (herramientas, no acaban en scon4-core)
IGNORADOS |= {"gxpaq_medir", "gxpaq_red"}
# RKO (28/11/26 02:18) — T9.9b (A): gxtex_medir pasa .dff por gxtex fuera del juego (herramienta, no acaba en scon4-core)
IGNORADOS |= {"gxtex_medir"}
# RKO (28/11/26 02:31) — T9.9b (B): gxtex_red, la red de texturas (gxtex frente a la referencia de B sobre las .dff; herramienta, no acaba en scon4-core)
IGNORADOS |= {"gxtex_red"}
# RKO (28/11/26 21:18) — T9.10a (A): gxtev_medir pasa .dff por gxtev fuera del juego (herramienta, no acaba en scon4-core)
IGNORADOS |= {"gxtev_medir"}
# RKO (28/11/26 21:20) — T9.10a (B): gxtev_red, la red de la descripción y el TEV (gxtev frente a la referencia de B sobre las .dff; herramienta, no acaba en scon4-core)
IGNORADOS |= {"gxtev_red"}
# RKO (02/12/26 19:22) — T9.10b (A): gxsomb_medir pasa .dff por gxtev/gxsomb fuera del juego (herramienta, no acaba en scon4-core)
IGNORADOS |= {"gxsomb_medir"}
# RKO (02/12/26 19:23) — T9.10b (B): gxsomb_banco, el banco GLES2 sin ventana de los sombreadores frente a gxtev (herramienta de prueba, no acaba en scon4-core)
IGNORADOS |= {"gxsomb_banco"}
# RKO (02/12/26 22:06) — T9.10c (B): gxgl_red, el oráculo de la traducción de estado de gxgl y el censo (herramienta de prueba, no acaba en scon4-core)
IGNORADOS |= {"gxgl_red"}
# RKO (02/12/26 22:20) — T9.10c (A): gxgl_render, el render GLES2 sin ventana de las .dff con gxgl (herramienta de prueba, no acaba en scon4-core)
IGNORADOS |= {"gxgl_render"}
# RKO (03/12/26 01:35) — T9.11 (B): gxcopia_red, el oráculo de las copias del EFB y su censo (herramienta de prueba, no acaba en scon4-core)
IGNORADOS |= {"gxcopia_red", "gxcopia_gl"}
IGNORADOS |= {"gxgl_tam_gl"}  # RKO (08/12/26 16:05) — T9.16a (B): el tamaño del EFB en caliente (gxgl_cambiar_tam), prueba con EGL; no acaba en scon4-core
# RKO (04/12/26 14:27) — T9.13b-1 (A): gxcola_oraculo (B) y gxpaq_gancho_tex (A): oráculos de gxpaq/gxtex sobre .dff (herramientas, no acaban en scon4-core)
IGNORADOS |= {"gxcola_oraculo", "gxpaq_gancho_tex"}
IGNORADOS |= {"gxpaq_dec_propio"}  # RKO (04/12/26 14:51) — T9.13b-1 (A): la prueba del recorrido propio de gxpaq (herramienta)
# RKO (15/11/26 08:47) — T8.3 (A): la salida de sonido del host (port/src/audio: cola, render, WAV, SDL3) acaba en scon4-core: entra en el inventario.
INCLUIDOS |= {"scon4_audio"}
# RKO (15/11/26 12:25) — T8.3b (A): el idioma de la interfaz (textos.cpp; y el tema de B, tema.cpp): biblioteca propia que enlaza scon4_ventana
INCLUIDOS |= {"scon4_textos"}

_LINEA = re.compile(r"^([0-9a-fA-F]+) (.{7}) (\S+)\s+([0-9a-fA-F]+) (.+)$")
_LOCAL_GCC = re.compile(r"^(.+)\.(\d+)$")


def es_estado(seccion):
    if seccion == "*COM*":
        return True
    if seccion.startswith(".data.rel.ro"):
        return False
    return seccion.startswith((".bss", ".data", ".tbss", ".tdata"))


_NINJA_OBJ = re.compile(r"^build ((?:\S*/)?CMakeFiles/([^/]+)\.dir/\S+\.o): \S+ (\S+)")


_MAKE_OBJ = re.compile(r"^((?:\S*/)?CMakeFiles/([^/]+)\.dir/\S+\.o): (/\S+\.(?:c|cc|cpp|cxx|S|s))$")


def objetos(build):
    """[(objetivo, .o, fuente)] de los objetos que la build tiene hoy, con su fuente: de build.ninja (los presets usan Ninja) o, si
    no hay, de los CMakeFiles/*.dir/build.make del generador Makefile (tools/check.sh configura build/port sin preset). Un .o
    viejo que siga en CMakeFiles, como el src/os/gx.c.o de antes de T7.8, no cuenta. Lo de _deps/ (aurora y lo demás de
    FetchContent) se salta: es código de terceros de presentación, por definición."""
    out = []
    ruta = os.path.join(build, "build.ninja")
    if os.path.exists(ruta):
        with open(ruta, encoding="utf-8", errors="replace") as fh:
            for ln in fh:
                m = _NINJA_OBJ.match(ln)
                if m:
                    obj, objetivo, fuente = m.groups()
                    if not obj.startswith("_deps/"):
                        out.append((objetivo, os.path.join(build, obj), fuente.replace("$ ", " ").replace("$:", ":")))
        return out
    vistos = set()
    for raiz, dirs, fichs in os.walk(build):
        dirs[:] = sorted(d for d in dirs if d != "_deps")
        if "build.make" in fichs and raiz.endswith(".dir"):
            with open(os.path.join(raiz, "build.make"), encoding="utf-8", errors="replace") as fh:
                for ln in fh:
                    m = _MAKE_OBJ.match(ln.rstrip("\n"))
                    if m:
                        obj, objetivo, fuente = m.groups()
                        obj = os.path.normpath(os.path.join(build, obj))
                        # solo el build.make del propio objetivo (no el de una build sintética que haya dentro de esta, como
                        # la de la prueba en prueba_estado_host/, cuyas rutas relativas apuntarían a los .o de verdad)
                        if obj.startswith(os.path.normpath(raiz) + os.sep) and obj not in vistos:
                            vistos.add(obj)
                            out.append((objetivo, obj, fuente))
    if not out:
        raise SystemExit(f"estado_host: {build} no tiene build.ninja ni build.make con objetos (¿sin configurar?)")
    return out


def fichero_fuente(fuente, build):
    """Ruta del fuente relativa al repo (port/src/os/gos.c, src/game/…); lo generado en la build, como <build>/gen/x.c."""
    fuente = os.path.normpath(fuente if os.path.isabs(fuente) else os.path.join(build, fuente))
    if fuente.startswith(RAIZ + os.sep) and not fuente.startswith(build + os.sep):
        return os.path.relpath(fuente, RAIZ)
    return os.path.join("<build>", os.path.relpath(fuente, build))


def simbolos(obj, objdump):
    r = subprocess.run([objdump, "-t", "-C", obj], capture_output=True, text=True)
    if r.returncode:
        raise SystemExit(f"estado_host: {objdump} -t {obj} falló: {r.stderr.strip()}")
    for ln in r.stdout.splitlines():
        m = _LINEA.match(ln)
        if not m:
            continue
        _, flags, sec, tam, nombre = m.groups()
        nombre = re.sub(r"^\.(hidden|protected|internal) ", "", nombre.strip())
        if sec in ("*UND*", "*ABS*") or not es_estado(sec):
            continue
        tls = sec.startswith((".tbss", ".tdata"))  # objdump no marca con O los símbolos TLS (su tipo es STT_TLS)
        if "O" not in flags[6:] and not (tls and flags[6] == " " and "d" not in flags and "F" not in flags):
            continue
        yield nombre.strip(), int(tam, 16), sec, ("g" if "g" in flags[:1] or "u" in flags[:1] else "l")


def normaliza(nombre, alcance):
    m = _LOCAL_GCC.match(nombre)
    if alcance == "l" and m and " " not in nombre:
        return m.group(1) + ".%"
    return nombre


def escanea(builds, objdump):
    """{(fichero, símbolo): {n, bytes, secciones, objetivos}}, objetivos de CMake sin decidir. Con varias builds (presets), la
    unión: una variable que solo sale en una (Debug no quita lo que nadie lee; sin SDL no hay entrada_sdl.c) cuenta igual, y
    n y bytes son los mayores."""
    vars_, nuevos = {}, set()
    for build in builds:
        build = os.path.normpath(os.path.abspath(build))
        hay, esta = 0, {}
        for objetivo, obj, fuente in objetos(build):
            if objetivo.startswith("test_") or objetivo in IGNORADOS:
                continue
            if objetivo not in INCLUIDOS:
                nuevos.add(objetivo)
                continue
            if not os.path.exists(obj):
                raise SystemExit(f"estado_host: falta {obj} (compila la build antes)")
            hay += 1
            fichero = fichero_fuente(fuente, build)
            for nombre, tam, sec, alc in simbolos(obj, objdump):
                # RKO (07/11/26 16:42) — T7.12b (A): con base variable, gen/dolsyms.S define la RAM de consola (__gmem_ram) y, DENTRO de
                # ella, cada variable del DOL (alias .set): estas no son estado del host; cuenta solo __gmem_ram.
                if fichero == "<build>/gen/dolsyms.S" and nombre != "__gmem_ram":
                    continue
                k = (fichero, normaliza(nombre, alc))
                v = esta.setdefault(k, {"n": 0, "bytes": 0, "secciones": set(), "objetivos": set()})
                v["n"] += 1
                v["bytes"] += tam
                v["secciones"].add(sec.split(".")[1] if sec.startswith(".") else sec)
                v["objetivos"].add(objetivo)
        if not hay:
            raise SystemExit(f"estado_host: {build} no tiene objetos de {', '.join(sorted(INCLUIDOS))}")
        for k, v in esta.items():
            t = vars_.get(k)
            if t is None:
                vars_[k] = v
            else:
                t["n"], t["bytes"] = max(t["n"], v["n"]), max(t["bytes"], v["bytes"])
                t["secciones"] |= v["secciones"]
                t["objetivos"] |= v["objetivos"]
    return vars_, nuevos


def leer_tabla(ruta):
    filas, cab = [], None
    with open(ruta, encoding="utf-8") as fh:
        for i, ln in enumerate(fh, 1):
            ln = ln.rstrip("\n")
            if not ln.strip() or ln.startswith("#"):
                continue
            campos = ln.split("\t")
            if cab is None:
                cab = campos
                if cab != COLUMNAS:
                    raise SystemExit(f"estado_host: {ruta}: columnas {cab}, se esperaban {COLUMNAS}")
                continue
            if len(campos) != len(COLUMNAS):
                raise SystemExit(f"estado_host: {ruta}:{i}: {len(campos)} columnas, se esperaban {len(COLUMNAS)}")
            f = dict(zip(COLUMNAS, campos))
            f["linea"] = i
            filas.append(f)
    return filas


def compara(vars_, filas):
    """errores, avisos, ausentes"""
    err, avi, aus = [], [], []
    por_clave = {}
    for f in filas:
        k = (f["fichero"], f["simbolo"])
        if k in por_clave:
            err.append(f"fila repetida (línea {f['linea']}): {k[0]} {k[1]}")
        por_clave[k] = f
        if f["clase"] not in CLASES:
            err.append(f"clase desconocida «{f['clase']}» (línea {f['linea']}): {k[0]} {k[1]} (una de {', '.join(CLASES)})")
        if f["l3"] not in L3:
            err.append(f"l3 desconocido «{f['l3']}» (línea {f['linea']}): {k[0]} {k[1]} (uno de {', '.join(L3)})")
        if f["clase"] == "juego" and f["l3"] == "no":
            err.append(f"estado del juego con l3=no (línea {f['linea']}): {k[0]} {k[1]} (guardar o fijo)")
        if f["clase"] == "herramienta" and f["l3"] != "no":
            err.append(f"l3={f['l3']} en una fila de herramienta (línea {f['linea']}): {k[0]} {k[1]} (no)")
        if f["clase"] == "presentacion" and f["l3"] == "fijo":
            err.append(f"l3=fijo en una fila de presentación (línea {f['linea']}): {k[0]} {k[1]} (no, o guardar si es estado de "
                       f"la GPU)")
        if not f["porque"].strip():
            err.append(f"sin «porque» (línea {f['linea']}): {k[0]} {k[1]}")
    for k, v in sorted(vars_.items()):
        f = por_clave.get(k)
        if f is None:
            err.append(f"SIN CLASIFICAR: {k[0]} {k[1]} ({v['bytes']} B, {'/'.join(sorted(v['secciones']))}, "
                       f"{'/'.join(sorted(v['objetivos']))})")
            continue
        if str(v["n"]) != f["n"]:
            err.append(f"cambia el número de instancias de {k[0]} {k[1]}: tabla {f['n']}, build {v['n']} (¿un static de función "
                       f"nuevo con el mismo nombre? clasifícalo y corrige n)")
        if str(v["bytes"]) != f["bytes"]:
            avi.append(f"tamaño de {k[0]} {k[1]}: tabla {f['bytes']}, build {v['bytes']} («actualiza» lo reescribe)")
    for k, f in por_clave.items():
        if k not in vars_:
            aus.append(f"no sale en estas builds (línea {f['linea']}): {k[0]} {k[1]}")
    return err, avi, aus


def escribe_tabla(ruta, filas, cabecera):
    filas = sorted(filas, key=lambda f: (f["fichero"], f["simbolo"]))
    with open(ruta, "w", encoding="utf-8") as fh:
        fh.writelines(cabecera)
        fh.write("\t".join(COLUMNAS) + "\n")
        for f in filas:
            fh.write("\t".join(str(f[c]) for c in COLUMNAS) + "\n")


def cabecera_de(ruta):
    out = []
    if os.path.exists(ruta):
        for ln in open(ruta, encoding="utf-8"):
            if ln.startswith("#"):
                out.append(ln)
            elif ln.strip():
                break
    return out


def resumen(vars_, filas, md):
    por_clave = {(f["fichero"], f["simbolo"]): f for f in filas}
    tot, por_fich = {}, {}
    for k, v in vars_.items():
        f = por_clave.get(k)
        c = (f["clase"], f["l3"]) if f else ("?", "?")
        t = tot.setdefault(c, [0, 0])
        t[0] += 1
        t[1] += v["bytes"]
        pf = por_fich.setdefault(k[0], {})
        t = pf.setdefault(c[0], [0, 0])
        t[0] += 1
        t[1] += v["bytes"]
    sep = " | " if md else "\t"
    pre, suf = ("| ", " |") if md else ("", "")
    print(pre + sep.join(["clase", "l3", "variables", "bytes"]) + suf)
    if md:
        print("|---|---|---:|---:|")
    for c in sorted(tot):
        print(pre + sep.join([c[0], c[1], str(tot[c][0]), str(tot[c][1])]) + suf)
    print()
    cols = list(CLASES) + (["?"] if any("?" in d for d in por_fich.values()) else [])
    print(pre + sep.join(["fichero"] + [f"{c} (var/B)" for c in cols]) + suf)
    if md:
        print("|---" + "|---:" * len(cols) + "|")
    for fich in sorted(por_fich):
        d = por_fich[fich]
        print(pre + sep.join([fich] + [(f"{d[c][0]} / {d[c][1]}" if c in d else "") for c in cols]) + suf)


def orden_lista(vars_):
    print("\t".join(["fichero", "simbolo", "n", "bytes", "seccion", "objetivo"]))
    for k, v in sorted(vars_.items()):
        print("\t".join([k[0], k[1], str(v["n"]), str(v["bytes"]), "/".join(sorted(v["secciones"])),
                         "/".join(sorted(v["objetivos"]))]))


def informa(err, avi, aus, estricto, n_vars, n_filas):
    for a in avi:
        print("AVISO", a)
    for a in aus:
        print("FALLO" if estricto else "nota", a)
    for e in err:
        print("FALLO", e)
    malo = bool(err) or (estricto and bool(aus))
    print(f"estado_host: {n_vars} variables en las builds, {n_filas} filas en la tabla: "
          f"{'FALLA' if malo else 'PASA'} ({len(err)} errores, {len(avi)} avisos, {len(aus)} ausentes)")
    return 1 if malo else 0


# ------------------------------------------------------------------------------------------------------------------------------
# Prueba sin datos del juego: un «proyecto» sintético con la forma de una build de CMake (CMakeCache.txt y CMakeFiles/x.dir/…o),
# compilado con el cc del sistema, y una tabla sintética. Comprueba lo que la regla promete.
_C_SINT = r"""
static int cuenta;                     /* .bss, local */
static int con_valor = 7;              /* .data, local */
int global_juego;                      /* .bss, global */
static const int constante[4] = {1, 2, 3, 4};    /* .rodata: no cuenta */
static const char *const nombres[] = {"a", "b"}; /* .data.rel.ro con -fPIC: no cuenta */
static __thread int hilo;              /* .tbss */
int f1(void) { static int vez; return ++vez + cuenta + con_valor + constante[1] + (nombres[0][0]) + hilo; }
int f2(void) { static int vez; return ++vez; }
"""
_C_NUEVO = r"""
static char escondido[64];
int f3(int i) { escondido[i & 63]++; return escondido[0]; }
"""


def prueba(dirp, objdump):
    cc = os.environ.get("CC") or shutil.which("cc") or shutil.which("gcc")
    if not cc:
        print("prueba: SALTA (77): no hay compilador de C")
        return 77
    os.makedirs(dirp, exist_ok=True)
    b = os.path.join(dirp, "build")
    o = os.path.join(b, "CMakeFiles", "scon4_os.dir", "src", "os")
    os.makedirs(o, exist_ok=True)
    fuente = os.path.join(dirp, "sint.c")
    with open(fuente, "w") as fh:
        fh.write(_C_SINT)
    fallos = []

    def ninja(*lineas):
        # build.ninja sintético: el .o se atribuye a un fuente de port/ que existe (gos.c, vi.c), como en la build real
        with open(os.path.join(b, "build.ninja"), "w") as fh:
            for obj, fuente_real in lineas:
                fh.write(f"build {obj}: C_COMPILER__x_unscanned_RelWithDebInfo {fuente_real} || cmake_object_order\n")

    def compila(src, dst):
        r = subprocess.run([cc, "-c", "-O0", "-fPIC", "-fno-common", src, "-o", dst], capture_output=True, text=True)
        if r.returncode:
            raise SystemExit(f"prueba: {cc} falló: {r.stderr}")

    def ok(cond, que):
        print(("  ok    " if cond else "  FALLO ") + que)
        if not cond:
            fallos.append(que)

    gos = ("CMakeFiles/scon4_os.dir/src/os/gos.c.o", os.path.join(RAIZ, "port", "src", "os", "gos.c"))
    vi = ("CMakeFiles/scon4_os.dir/src/os/vi.c.o", os.path.join(RAIZ, "port", "src", "os", "vi.c"))
    viejo = ("CMakeFiles/test_algo.dir/x.c.o", os.path.join(dirp, "no_existe.c"))  # test_*: se ignora (aunque no exista)
    deps = ("_deps/aurora-build/CMakeFiles/aurora_core.dir/x.cpp.o", os.path.join(dirp, "x.cpp"))  # terceros: se salta
    compila(fuente, os.path.join(o, "gos.c.o"))
    ninja(gos, viejo, deps)
    vars_, nuevos = escanea([b], objdump)
    claves = {k[1]: v for k, v in vars_.items()}
    ok(set(k[0] for k in vars_) == {"port/src/os/gos.c"}, f"fichero del .o = port/src/os/gos.c ({sorted(set(k[0] for k in vars_))})")
    ok(set(claves) == {"cuenta", "con_valor", "global_juego", "hilo", "vez.%"},
       f"variables: cuenta con_valor global_juego hilo vez.% (sale {sorted(claves)})")
    ok(claves.get("vez.%", {}).get("n") == 2, "los dos «static int vez» de función: una fila, n=2")
    ok(claves.get("cuenta", {}).get("bytes") == 4 and claves.get("vez.%", {}).get("bytes") == 8, "bytes de cuenta (4) y vez.% (4+4)")
    ok("constante" not in claves and "nombres" not in claves, ".rodata y .data.rel.ro no cuentan")
    ok(claves.get("hilo", {}).get("secciones") == {"tbss"}, "TLS (.tbss) cuenta")
    ok(not nuevos, "test_* y _deps/ se ignoran")

    filas = [dict(fichero="port/src/os/gos.c", simbolo=s, n=str(claves[s]["n"]), bytes=str(claves[s]["bytes"]), clase=c, l3=l,
                  porque="prueba", linea=i)
             for i, (s, c, l) in enumerate([("cuenta", "juego", "guardar"), ("con_valor", "juego", "fijo"),
                                            ("global_juego", "juego", "guardar"), ("hilo", "herramienta", "no"),
                                            ("vez.%", "presentacion", "no")], 2)
             if s in claves]
    err, avi, aus = compara(vars_, filas)
    ok(len(filas) == 5 and not err and not avi and not aus, f"tabla completa: PASA ({err + avi + aus})")

    # 1) una variable nueva sin fila → FALLA; un .o que sigue en CMakeFiles pero no está en build.ninja → no cuenta
    with open(os.path.join(dirp, "nuevo.c"), "w") as fh:
        fh.write(_C_NUEVO)
    compila(os.path.join(dirp, "nuevo.c"), os.path.join(o, "vi.c.o"))
    ninja(gos, vi)
    v2, _ = escanea([b], objdump)
    err, _, _ = compara(v2, filas)
    ok(any("SIN CLASIFICAR" in e and "escondido" in e and "port/src/os/vi.c" in e for e in err), "static nuevo sin fila: FALLA")
    ninja(gos)
    v2, _ = escanea([b], objdump)
    ok(v2 == vars_, "un .o viejo que build.ninja ya no tiene no cuenta")
    # otra build (otro preset) con solo vi.c: la unión tiene las dos
    b2 = os.path.join(dirp, "build2")
    os.makedirs(os.path.join(b2, "CMakeFiles", "scon4_os.dir", "src", "os"), exist_ok=True)
    compila(os.path.join(dirp, "nuevo.c"), os.path.join(b2, vi[0]))
    with open(os.path.join(b2, "build.ninja"), "w") as fh:
        fh.write(f"build {vi[0]}: C_COMPILER__x {vi[1]}\n")
    v2, _ = escanea([b, b2], objdump)
    ok(set(v2) == set(vars_) | {("port/src/os/vi.c", "escondido")}, "varias builds: la unión de sus variables")
    # generador Makefile (tools/check.sh): los objetos salen de CMakeFiles/<objetivo>.dir/build.make
    b3 = os.path.join(b, "prueba_sintetica")  # dentro de b, como la carpeta de esta prueba en la build real de check.sh
    d3 = os.path.join(b3, "CMakeFiles", "scon4_os.dir")
    os.makedirs(os.path.join(d3, "src", "os"), exist_ok=True)
    compila(fuente, os.path.join(b3, gos[0]))
    with open(os.path.join(d3, "build.make"), "w") as fh:
        for dep in ("CMakeFiles/scon4_os.dir/flags.make", gos[1], "CMakeFiles/scon4_os.dir/compiler_depend.ts"):
            fh.write(f"{gos[0]}: {dep}\n")
    v3, _ = escanea([b3], objdump)
    ok(v3 == vars_, "generador Makefile (build.make): las mismas variables que con build.ninja")
    # una build Makefile que lleva dentro otra (b3 dentro de b4): sin contar dos veces los objetos de la de fuera
    b4 = os.path.join(dirp, "build4")
    os.makedirs(os.path.join(b4, "CMakeFiles", "scon4_os.dir", "src", "os"), exist_ok=True)
    shutil.copyfile(os.path.join(b3, gos[0]), os.path.join(b4, gos[0]))
    shutil.copyfile(os.path.join(d3, "build.make"), os.path.join(b4, "CMakeFiles", "scon4_os.dir", "build.make"))
    os.makedirs(os.path.join(b4, "prueba"), exist_ok=True)
    if not os.path.exists(os.path.join(b4, "prueba", "build3")):
        shutil.copytree(b3, os.path.join(b4, "prueba", "build3"))
    v4, _ = escanea([b4], objdump)
    ok(v4 == vars_, "build.make de una build sintética anidada: no cuenta (ni duplica los .o de fuera)")

    # 2) clase desconocida, l3 desconocido, juego con l3=no, sin porque, fila repetida → FALLA
    for cambio, que in [(dict(clase="estado"), "clase desconocida"), (dict(l3="quizá"), "l3 desconocido"),
                        (dict(l3="no"), "juego con l3=no"), (dict(clase="herramienta"), "herramienta con l3=guardar"),
                        (dict(porque=" "), "sin porque")]:
        f2 = [dict(f) for f in filas]
        f2[0].update(cambio)
        err, _, _ = compara(vars_, f2)
        ok(bool(err), f"{que}: FALLA")
    err, _, _ = compara(vars_, filas + [dict(filas[0])])
    ok(any("repetida" in e for e in err), "fila repetida: FALLA")

    # 3) un tercer «static vez» de función → FALLA por n; tamaño distinto → solo AVISO
    f2 = [dict(f) for f in filas]
    f2[4]["n"] = "1"
    err, _, _ = compara(vars_, f2)
    ok(any("instancias" in e for e in err), "n distinto (static de función nuevo con el mismo nombre): FALLA")
    f2 = [dict(f) for f in filas]
    f2[0]["bytes"] = "999"
    err, avi, _ = compara(vars_, f2)
    ok(not err and len(avi) == 1, "solo cambia el tamaño: AVISO, no falla")

    # 4) fila que ya no sale → nota (FALLA solo con --estricto)
    f2 = filas + [dict(filas[0], simbolo="ya_no_esta", linea=99)]
    err, _, aus = compara(vars_, f2)
    ok(not err and len(aus) == 1, "fila ausente: nota (y FALLO con --estricto)")

    # 5) objetivo nuevo de CMake → se nombra
    ninja(gos, ("CMakeFiles/scon4_nuevo.dir/y.c.o", os.path.join(dirp, "y.c")))
    _, nuevos = escanea([b], objdump)
    ok(nuevos == {"scon4_nuevo"}, f"objetivo de CMake desconocido: se nombra ({sorted(nuevos)})")

    # 6) la tabla real se lee y es coherente consigo misma (columnas, clases, l3, sin repetidas)
    filas_reales = leer_tabla(TABLA)
    err = [e for e in compara({}, filas_reales)[0]]
    ok(not err and filas_reales, f"tools/estado_host.tsv: {len(filas_reales)} filas bien formadas ({err[:3]})")
    print(f"prueba: {'FALLA' if fallos else 'PASA'} ({len(fallos)} fallos)")
    return 1 if fallos else 0


def main():
    ap = argparse.ArgumentParser(description="Inventario y regla del estado del host (T7.19)")
    ap.add_argument("orden", choices=["lista", "comprueba", "resumen", "actualiza", "prueba"])
    ap.add_argument("--build", action="append", default=[], help="build de CMake del port (se puede repetir)")
    ap.add_argument("--tabla", default=TABLA)
    ap.add_argument("--estricto", action="store_true", help="comprueba: falla también si una fila no sale en ninguna build")
    ap.add_argument("--md", action="store_true", help="resumen en tablas Markdown")
    ap.add_argument("--dir", help="prueba: carpeta de trabajo (en la build)")
    a = ap.parse_args()
    objdump = os.environ.get("OBJDUMP") or "objdump"
    if a.orden == "prueba":
        if not a.dir:
            ap.error("prueba necesita --dir")
        return prueba(a.dir, objdump)
    if not a.build:
        ap.error("falta --build")
    vars_, nuevos = escanea([os.path.abspath(b) for b in a.build], objdump)
    if a.orden == "lista":
        orden_lista(vars_)
        return 0
    filas = leer_tabla(a.tabla) if os.path.exists(a.tabla) else []
    if a.orden == "resumen":
        resumen(vars_, filas, a.md)
        return 0
    if a.orden == "actualiza":
        por_clave = {(f["fichero"], f["simbolo"]): f for f in filas}
        for k, v in vars_.items():
            f = por_clave.get(k)
            if f is None:
                por_clave[k] = dict(fichero=k[0], simbolo=k[1], n=v["n"], bytes=v["bytes"], clase="?", l3="?", porque="")
            else:
                f["n"], f["bytes"] = v["n"], v["bytes"]
        escribe_tabla(a.tabla, list(por_clave.values()), cabecera_de(a.tabla))
        print(f"estado_host: {a.tabla}: {len(por_clave)} filas ({len(por_clave) - len(filas)} nuevas con clase «?»)")
        return 0
    err, avi, aus = compara(vars_, filas)
    for o in sorted(nuevos):
        err.append(f"objetivo de CMake «{o}» sin decidir: añádelo a INCLUIDOS (acaba en scon4-core) o a IGNORADOS en tools/estado_host.py")
    return informa(err, avi, aus, a.estricto, len(vars_), len(filas))


if __name__ == "__main__":
    sys.exit(main())
