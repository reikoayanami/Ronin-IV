#!/usr/bin/env python3
# RKO (30/09/26 21:09) — T5.44b: validación diferencial de una función del port contra su asm original.
# Compila la TU del port que define FUNC (con -aux-info para sacar los prototipos), sustituye por stubs deterministas
# todos los callees del DOL a los que llama directamente (envoltorios -Wl,--wrap en C; gancho del intérprete en el asm),
# enlaza con tools/ppcdiff/{harness.c,ppc_interp.c} y ejecuta N casos: mismo retorno, mismas llamadas con los mismos
# argumentos, mismos stubs UNIMPL y misma MEM1 escrita. Los grupos de la VM (seq_opcode_group_XX, SEQ_Cmd*) usan un
# caso de VM (seq, hilo, pc con operandos aleatorios) recorriendo todos los subopcodes.
# Uso: tools/ppcdiff.py FUNC [--tu src/game/x.c] [--cases N] [--seed S] [--sub N] [--follow a,b] [--stub a,b] [-v]
#                        [--mode M [--mode-args r0,r1,…] [--mode-opt K=V]] [--poke A:V[:M[:R]]|@F] [--arg I:V[:M[:R]]]
#                        [--retfix NOMBRE:V[:M[:R]]] [--strict-nan] [--hard-floats] [--logs]
#                        [--fifo] [--outstub NOMBRE:ARG:V[:M[:R]]] [--va T1,T2,…] [--first N] [--dump N]   (T5.57)
#                        [--vastub NOMBRE:T1,T2,…] [--outp I:V[:M[:R]]] [--cmp-fail] [--no-va-cmp]          (T5.73)
# RKO (02/10/26 16:02) — T5.47: --mode NOMBRE [--mode-args r0,r1,…]: modos dirigidos (chr, fobj, lobj, gobj) que montan
# estructuras coherentes en la zona de pruebas y pasan sus punteros a la función; sin --mode, nada cambia.
# RKO (03/10/26 17:03) — T5.51: modo dyn (estado de hueso de modeldyn) y --poke/--arg (memoria y argumentos fijos por
# caso; repetibles), de los arneses privados de T5.50. Aquí se resuelven los símbolos (NOMBRE[+OFF]), el nombre del
# parámetro y los floats escritos como número; el arnés recibe solo hexadecimal. Sin las opciones, nada cambia.
# RKO (04/10/26 09:01) — T5.53: fase de herramientas (tools/ppcdiff/pendiente/): PPCDIFF_ROOT, modos team, col, bytecode,
# vmchr (grupos de la VM), gen y ptcl con --mode-opt, --retfix NOMBRE:VAL[:MOD[:RES]], --strict-nan, --hard-floats,
# --logs, --poke @FICHERO, --stub de funciones sin prototipo en la TU, proto()/argnames() sin confundir prefijos
# (call_PSVECDistance ≠ PSVECDistance) y find_tu con definiciones de una línea. Sin opciones nuevas, nada cambia.
# RKO (09/10/26 20:18) — T5.57: fase de herramientas de los arneses privados de T5.54 y T5.55: --fifo (registro de la FIFO
# de GX: los shims *_fifo_* de la TU y GXPosition2f32/GXColor4u8 enganchados en una copia), __save_gpr/__restore_gpr (y
# __save_fpr/__restore_fpr) y __va_arg seguidos en el asm, los modos disp, dsub y anim, --va (argumentos variádicos),
# --outstub NOMBRE:ARG:VAL[:MOD[:RES]] (un stub escribe en su argumento de salida), --first N y --dump N. Sin opciones
# nuevas, nada cambia.
# RKO (10/10/26 16:14) — T5.60: gfn_host_of envuelto (--stub de funciones llamadas por GFNCALL: tablas de manejadores de
# una VM; arreglo de la copia privada de T5.59, eftvm). Solo cambia la salida de las funciones que llaman por GFNCALL a
# un callee sustituido, que antes daban DISTINTOS siempre; sin eso, nada cambia.
# RKO (21/10/26 22:57) — T5.72 (herramientas): --follow y --stub se acumulan al repetirse («--follow a --follow b» = «--follow
# a,b»; antes argparse se quedaba con la última, T5.71 s2) y los dos aceptan el nombre original; avisos de lo que no hace
# nada: un nombre que no está en names.tsv, un --follow de algo que la TU no llama directamente, un nombre en --follow y en
# --stub a la vez (gana --follow) y un --stub de una función definida en la propia TU (el C no la sustituye: --wrap solo
# envuelve referencias indefinidas), que se repite al final. Con una sola aparición de cada opción, nada cambia. --list ya no
# deja build/ppcdiff/FUNC/rPID.
# RKO (22/10/26 10:55) — T5.73 (sprintf): argumentos variádicos de los stubs y texto de sprintf/vsprintf. Un stub variádico cuyo último fijo es un
# char* (formato de printf: OSReport, GLIB_DPrintf, print_text_to_screen…) compara también sus variádicos, leídos con los
# tipos del formato (reglas de parse_format de MSL), y --vastub NOMBRE:TIPOS fija los de cualquier otro; sprintf/vsprintf
# (msl_* del port y los del host en el C; los del DOL, ejecutados aparte, en el asm) registran el texto que escriben y se
# compara. Lo desactiva --no-va-cmp (salida de antes). Sin variádicos ni sprintf, la salida no cambia; con ellos, una línea
# más al empezar (lo que se compara). Además: --outp IDX:VAL[:MOD[:RES]] (valor inicial de un T** de entrada, p. ej. los
# TcgCell** de tcg_type.c) y --cmp-fail (en los casos en que fallan los dos, compara las llamadas hechas hasta el fallo).
# RKO (23/10/26 20:03) — T7.7: --fifo con el escritor común del port (guest/gxfifo.h): el arnés pone gx_fifo en modo gancho
# con pd_fifo_put en vez de reescribir los shims en una copia de la TU (los shims ya escriben en gx_fifo; los nulos de antes
# de T7.7 se siguen enganchando), sin envoltorios de GXPosition2f32/GXColor4u8 (se prueba su C de os/gx.c); PPCDIFF_PORT
# (build del port con la que se enlaza). Sin --fifo, nada cambia.
# RKO (23/10/26 21:07) — T7.8: port/src/os/gx.c, partido en port/src/os/gx/gx_*.c (uno por fichero del SDK): find_tu
# busca también ahí (las funciones de GX ya no necesitan --tu) y, si la TU es uno de esos ficheros, sus callees de los
# OTROS ficheros de os/gx se siguen por defecto (su C de PORT y su asm), como cuando todo era la misma TU; un --stub
# explícito los sustituye. Con las demás TU, nada cambia.
# RKO (24/10/26 17:39) — T7.9 (P3): --mmio descartar|registrar (registros de hardware 0xCC000000-0xCC00FFFF fuera de la FIFO: los
# acepta el intérprete y, con «registrar», se comparan las escrituras de los dos lados). Sin --mmio, nada cambia.
# RKO (29/10/26 08:40) — T5.76 (A): primera línea de la salida = «# orden: cd CARPETA && [PPCDIFF_*=…] ppcdiff.py …» con la orden entera
# (para repetir una validación con las mismas opciones). El resto de la salida no cambia.
# RKO (29/10/26 11:12) — T5.77 (P4): --version SG4JDA. Compara el C del port contra el DOL de SCON4 2.1.0 (el de su ISO,
# orig/SG4JDA/SG4JDA.iso, o build/SG4JDA/main.dol encima del de G4NJDA si no está la ISO): dol_load_buf pone gmem_scon4 = 1 por el
# sha1, así que el C toma las ramas SCON4() y el asm es el de SCON4, con sus ganchos C2 (la cueva EXI2 se interpreta: --cave del
# arnés con los rangos «cueva» de docs/scon4/inventory.csv). Tamaños de config/SG4JDA/symbols.txt, constantes y tabla de salto del
# asm de build/SG4JDA y, en los informes, los nombres de la cueva (scon4_c2_*) de SG4JDA. Por defecto (G4NJDA), nada cambia.
# RKO (18/11/26 20:29) — T8.9 (A): find_tu busca también en port/src/musyx/*.c (el C de MusyX del port, un fichero por TU del DOL) y
# --mode musyx (harness.c, «modo musyx»): saca de la ISO unos bancos de sonido pequeños (.pro/.poo/.sdi/.sam de un .fpk, con el LZS de
# tools/fpk_ref.py) al directorio de la ejecución (se borra al acabar; nunca al repositorio) y se los pasa al arnés con
# --mode-opt mxdir=. --mode-opt bancos=RUTA[,RUTA…] (rutas de .fpk del disco) elige otros. Sin --mode musyx, nada cambia.
# RKO (23/11/26 06:48) — T8.20 (D): find_tu busca también en port/src/hvqm4/*.c (el decodificador HVQM4 del port, partido en varios ficheros
# aunque en el DOL es una sola TU) y, si la TU es uno de ellos, los callees definidos en los OTROS ficheros de port/src/hvqm4 se siguen
# por defecto (su C, compilado aquí desde el fuente de ahora, y su asm), como en os/gx; --stub los sustituye. --mode hvqm4 (harness.c,
# «modo hvqm4»): flujos reales de los .h4m de la ISO (por el FST, sin extraer nada) con el estado que prepara el asm del juego y la
# función parada en su entrada; aquí solo se añade --mode-opt ref=build/hvqm4_ref/fotogramas.tsv si no se da. Sin eso, nada cambia.
import argparse, os, re, struct, subprocess, sys
from pathlib import Path

# RKO (04/10/26 08:52) — T5.53: PPCDIFF_ROOT=RUTA sustituye a la raíz del repositorio (port, ISO, src/, names.tsv,
# callgraph). El arnés (harness.c, ppc_interp.c) se toma siempre junto a este script: así una copia privada de tools/ se
# prueba contra el repositorio y, copiada de vuelta a tools/, funciona igual sin la variable.
ROOT = Path(os.environ['PPCDIFF_ROOT']).resolve() if os.environ.get('PPCDIFF_ROOT') else Path(__file__).resolve().parent.parent
# RKO (23/10/26 20:00) — T7.7: PPCDIFF_PORT=RUTA, la build del port con la que se enlaza (libscon4_*.a y gen/; por defecto
# ROOT/build/port-linux-gcc). Los agentes de un workflow no tocan la build del orquestador: prueban con la suya
# (cmake --preset linux-gcc -B build/t7N/<agente>/gcc) sin copiar el árbol entero como con PPCDIFF_ROOT
PORT = Path(os.environ['PPCDIFF_PORT']).resolve() if os.environ.get('PPCDIFF_PORT') else ROOT / 'build' / 'port-linux-gcc'
GEN = PORT / 'gen'
PD = Path(__file__).resolve().parent / 'ppcdiff'
# RKO (23/10/26 21:07) — T7.8: los ficheros de os/gx (antes port/src/os/gx.c), una TU por fichero del SDK
GX_DIR = ROOT / 'port' / 'src' / 'os' / 'gx'
# RKO (18/11/26 20:29) — T8.9 (A): el C de MusyX del port (contrato port/include/musyx/mx_port.h)
MUSYX_DIR = ROOT / 'port' / 'src' / 'musyx'
HVQM4_DIR = ROOT / 'port' / 'src' / 'hvqm4'   # RKO (23/11/26 06:48) — T8.20 (D): el decodificador HVQM4 del port
# bancos de MusyX por defecto del modo musyx: los más pequeños de la ISO (stg 015 y 002, unite 009 y 008) y un personaje (dog, 15 muestras)
MX_BANCOS = ('fpack/stg/0150000.fpk', 'fpack/stg/0020000.fpk', 'fpack/unite/0090000.fpk', 'fpack/unite/0080000.fpk',
             'fpack/chr/dog3000.fpk')
ISO = ROOT / 'orig' / 'G4NJDA' / 'G4NJDA.iso'
CFLAGS = ['-std=gnu11', '-O2', '-g', '-DTARGET_PC', f'-I{ROOT}/include', f'-I{ROOT}/port/include', f'-I{GEN}',
          f'-I{PD}', '-ffp-contract=off', '-fwrapv', '-fno-strict-aliasing', '-fPIC']
# RKO (27/11/26 07:26) — T9.5 (B): pendiente de T9.4 (docs/f9/o2o3.md): la TU bajo prueba, el arnés y el intérprete con la fma soft de ppcfp.h,
# la de por defecto en el port desde T9.4 (port/CMakeLists.txt, SCON4_FMA_SOFT=ON → PPCFP_FMA_SOFT=1; la única ppcfp_fma_soft extern está
# en libscon4_guest, que ya se enlaza). Antes probaba la fma() de glibc (mismos bits, pero no lo que corre). PPCDIFF_FMA_SOFT=0 la quita.
if os.environ.get('PPCDIFF_FMA_SOFT', '1') != '0':
    CFLAGS.append('-DPPCFP_FMA_SOFT=1')
# callees que se ejecutan de verdad en los dos lados (C del port / su asm) en vez de sustituirse: los decodificadores
# de operandos de la VM y lectores del bytecode
FOLLOW_DEFAULT = ('SEQ_RegCMD1', 'SEQ_RegCMD2', 'SEQ_RegGP', 'TCGRead', 'get_lpCTD')
# funciones del DOL que en el port son la libc del host: el intérprete entra en su asm (MSL)
LIBC = ('memcpy', 'memset', 'memmove', 'memcmp', 'strlen', 'strcpy', 'strncpy', 'strcmp', 'strncmp', 'strcat',
        'strchr', 'strrchr', 'strstr', 'sprintf', 'vsprintf', 'snprintf', 'abs', 'labs', 'toupper', 'tolower', 'atoi',
        # runtime de MWCC (el port lo resuelve en línea: ppcfp.h/ppcint.h o la aritmética de 64 bits de GCC)
        '__cvt_fp2unsigned', '__div2i', '__div2u', '__mod2i', '__mod2u', '__shl2i', '__shr2i', '__shr2u',
        '__cvt_sll_flt', '__cvt_ull_flt', '__cvt_sll_dbl', '__cvt_ull_dbl', '__cvt_dbl_ull', '__cvt_flt_ull',
        '__cvt_dbl_usll', '__cvt_flt_usll',
        # matemáticas de MSL (el port usa las del host o ppcfp.h: puede haber diferencias de último bit)
        'sqrt', 'sqrtf', 'sin', 'cos', 'tan', 'sinf', 'cosf', 'tanf', 'atan', 'atan2', 'acos', 'asin', 'fmod',
        'floor', 'ceil', 'pow', 'exp', 'log', 'fabs', 'frexp', 'ldexp', 'modf',
        # RKO (05/11/26 23:48) — T7.15 (R): srand de MSL (rand.c; en el port, port/src/os/msl.c con el nombre del host). En names.tsv es
        # guest_srand (nombre reservado), que nadie define: el gancho del asm lo tomaba por un stub UNIMPL (r3 = 0, sin escribir
        # 0x80276B78) y el C llamaba al de msl.c sin registrarlo → seed_random daba DISTINTOS 3 (también con el m_sys.c de
        # HEAD). Como las demás de MSL: el C usa el del port y el asm entra en el de MSL. Solo lo llama seed_random.
        'srand')
# RKO (09/10/26 20:18) — T5.57: rutinas del runtime de MWCC que guardan/restauran los no volátiles. _savegpr_14 y
# _restgpr_14 (_savefpr_14/_restfpr_14) son el inicio de __save_gpr/__restore_gpr (__save_fpr/__restore_fpr): el gancho
# las tomaba por stubs UNIMPL (salía UNIMPL solo en el asm y los registros quedaban sin guardar). Se ejecuta su asm,
# como las de LIBC; las entradas intermedias (_savegpr_25…) ya se seguían por no ser inicio de función. El C no las llama.
# __va_arg (MSL) lee la va_list de una función variádica: en el port es va_arg de GCC (arnés privado de T5.54, --va)
RUNTIME = ('__save_gpr', '__restore_gpr', '__save_fpr', '__restore_fpr', '__va_arg')
# RKO (09/10/26 20:18) — T5.57: --fifo. Shims de FIFO del port en la TU (static o débiles, «void X_fifo_T(T v) { (void)v; }»,
# también en varias líneas): en la copia que se compila, su cuerpo pasa a pd_fifo_put(v, tamaño) del arnés. Las
# funciones de os/gx.c que en el DOL son inline de la FIFO (GXPosition2f32, GXColor4u8) se envuelven con --wrap
# RKO (23/10/26 20:02) — T7.7: el escritor común del port (include/guest/gxfifo.h). Los shims ya no son nulos: escriben en
# gx_fifo (cuerpo «gxfifo_T(v);»), igual que GXPosition2f32/GXColor4u8 de os/gx.c y, desde T7.8, el resto de os/gx.c. Con
# --fifo, el arnés pone gx_fifo en modo gancho con pd_fifo_put (gxfifo_modo(GXFIFO_GANCHO, …)): la TU se compila tal cual
# (el mismo objeto que sin --fifo) y se registra TODO lo que el C escriba en la FIFO, también las escrituras directas
# (gxfifo_u8 en HSD_ShadowStartRender) y lo de los callees que se ejecutan de verdad. Ya no hay envoltorios de
# GXPosition2f32/GXColor4u8: se prueba su C de os/gx.c. Los shims nulos «(void)v;» (copias de TU de antes de T7.7) se
# siguen enganchando en una copia, como en T5.57; los «gxfifo_T(v);» solo se listan
FIFO_SHIM = re.compile(r'(?P<head>(?P<weak>__attribute__\s*\(\(\s*weak\s*\)\)\s+)?(?:static\s+(?:inline\s+)?)?void\s+'
                       r'(?P<name>\w*fifo_(?:u8|s8|u16|s16|u32|s32|f32))\s*\(\s*(?P<type>u8|s8|u16|s16|u32|s32|f32)\s+'
                       r'(?P<v>\w+)\s*\)\s*)\{(?P<s1>\s*)(?P<body>\(void\)\s*(?P=v)|gxfifo_(?:u8|s8|u16|s16|u32|s32|f32)\s*\(\s*'
                       r'(?P=v)\s*\))\s*;(?P<s2>\s*)\}')
FIFO_EXPR = {'u8': ('(unsigned)(unsigned char)({})', 1), 's8': ('(unsigned)(unsigned char)({})', 1),
             'u16': ('(unsigned)(unsigned short)({})', 2), 's16': ('(unsigned)(unsigned short)({})', 2),
             'u32': ('(unsigned)({})', 4), 's32': ('(unsigned)({})', 4), 'f32': ('pd_fifo_fbits({})', 4)}
FIFO_PROTO = ('void pd_fifo_put(unsigned v, unsigned n); '
              'static inline unsigned pd_fifo_fbits(float f) { unsigned b; __builtin_memcpy(&b, &f, 4); return b; } ')
# T7.7: los inline de la FIFO del SDK que en el port son funciones de os/gx.c (escriben en gx_fifo): solo para el aviso
FIFO_GX = ('GXPosition2f32', 'GXColor4u8')


def fifo_tu(src):
    """T5.57: la TU con los shims nulos de FIFO enganchados (mismas líneas: el prototipo va delante del primero, en su línea;
    un shim débil pasa a fuerte para ganar a la copia de libscon4_game.a). T7.7: los que ya escriben en gx_fifo
    («gxfifo_T(v);») no se tocan: los registra el gancho de gx_fifo → (texto, nombres, enganchados en la copia)"""
    names, hooked = [], []

    def sub(m):
        names.append(m.group('name'))
        if not m.group('body').startswith('('):   # «gxfifo_T(v);»: tal cual
            return m.group(0)
        expr, n = FIFO_EXPR[m.group('type')]
        head = m.group('head')
        if m.group('weak'):
            head = head[len(m.group('weak')):]
        hooked.append(m.group('name'))
        return (FIFO_PROTO if len(hooked) == 1 else '') + head + '{' + m.group('s1') + \
            f'pd_fifo_put({expr.format(m.group("v"))}, {n});' + m.group('s2') + '}'
    return FIFO_SHIM.sub(sub, src), names, hooked


# RKO (10/10/26 16:14) — T5.60: + gfn_host_of (arreglo de T5.59, eftvm): GFNCALL de la dirección de un callee sustituido
# llama a su envoltorio, como el gancho del intérprete en el asm (tablas de manejadores de una VM con --stub)
INTERNAL = {'gmem_fault', 'gunimpl_hit', 'seq_unimpl_case', 'gfn_guest_of', 'gfn_host_of'}

PD_MAXARGS = 24   # pd_rt.h
KIND = {'void': 'PK_VOID'}
for t in ('s32', 'int', 'signed', 'signed int', 'long', 'long int', 'signed long', 'BOOL', 'bool', 'int32_t',
          'ssize_t', 'ptrdiff_t'):
    KIND[t] = 'PK_I32'
for t in ('u32', 'unsigned', 'unsigned int', 'unsigned long', 'long unsigned int', 'seqw', 'size_t', 'uint32_t',
          'gmem_u32', 'uintptr_t'):
    KIND[t] = 'PK_U32'
for t in ('s16', 'short', 'short int', 'signed short', 'int16_t'):
    KIND[t] = 'PK_I16'
for t in ('u16', 'unsigned short', 'short unsigned int', 'uint16_t'):
    KIND[t] = 'PK_U16'
for t in ('s8', 'char', 'signed char', 'int8_t'):
    KIND[t] = 'PK_I8'
for t in ('u8', 'unsigned char', '_Bool', 'uint8_t'):
    KIND[t] = 'PK_U8'
for t in ('f32', 'float'):
    KIND[t] = 'PK_F32'
for t in ('f64', 'double'):
    KIND[t] = 'PK_F64'
CTYPE = {'PK_SBV4': 'uint32_t', 'PK_OUTP': 'void**', 'PK_VOID': 'void', 'PK_I32': 'int32_t', 'PK_U32': 'uint32_t', 'PK_I16': 'int16_t', 'PK_U16': 'uint16_t',
         'PK_I8': 'int8_t', 'PK_U8': 'uint8_t', 'PK_PTR': 'void*', 'PK_F32': 'float', 'PK_F64': 'double',
         'PK_I64': 'int64_t'}   # RKO (23/11/26 18:32) — T8.23 (B): PK_I64
QUAL = {'const', 'volatile', 'register', 'struct', 'union', 'restrict', '__restrict', 'extern', 'static', 'inline',
        '__inline'}
TYPEWORDS = {'int', 'char', 'short', 'long', 'unsigned', 'signed', 'float', 'double', 'void', '_Bool'}
warnings = []


# RKO (09/10/26 21:24) — T5.57: el directorio de la ejecución (build/ppcdiff/FUNC/rPID) también se borra al salir por un
# error (antes quedaba con aux.txt y tu.o); con --keep se conserva
run_dir = None


def die(msg):
    print(f'ppcdiff: {msg}', file=sys.stderr)
    if run_dir is not None:
        import shutil
        shutil.rmtree(run_dir, ignore_errors=True)
    sys.exit(2)


def load_names():
    by_c, by_orig = {}, {}
    for line in open(GEN / 'names.tsv', encoding='utf-8'):
        p = line.rstrip('\n').split('\t')
        if len(p) < 4 or not p[2].startswith('0x'):
            continue
        by_c[p[1]] = (p[0], int(p[2], 16), p[3])
        by_orig.setdefault(p[0], (p[1], int(p[2], 16), p[3]))
    return by_c, by_orig


def load_sizes(ver='G4NJDA'):
    sz = {}
    for line in open(ROOT / 'config' / ver / 'symbols.txt', encoding='utf-8'):   # T5.77 (P4): ver
        m = re.match(r'(\S+) = \.\w+:0x([0-9A-Fa-f]+); // type:function size:0x([0-9A-Fa-f]+)', line)
        if m:
            sz[int(m.group(2), 16)] = int(m.group(3), 16)
    return sz


def one_line_def(l, func):
    """T5.53: definición de una línea «tipo f(params) { cuerpo; }»: la llave abre justo tras los paréntesis de la propia
    función (una llamada dentro de un «if (x) { f(y); }» no cuenta) y la línea no empieza por una palabra de control"""
    if re.match(r'\s*(if|else|while|for|do|switch|return|case|default)\b', l):
        return False
    return re.search(r'\b' + re.escape(func) + r'\s*\((?:[^()]|\([^()]*\))*\)\s*\{.*\}\s*(?://.*|/\*.*\*/\s*)?$', l) is not None


def multiline_decl(lines, i):
    """RKO (23/10/26 21:08) — T7.8: la línea i acaba en «,» y los parámetros siguen en las de abajo: ¿es un
    prototipo (tras el «)» que cierra viene «;»)? Las TU del juego declaran así GXInitTexObjLOD, que salía en
    cuatro TU a la vez"""
    txt = ' '.join(lines[i:i + 12])
    j = txt.find('(')
    depth = 0
    for k in range(j, len(txt)):
        depth += {'(': 1, ')': -1}.get(txt[k], 0)
        if depth == 0:
            return txt[k + 1:].lstrip().startswith(';')
    return False


def find_tu(func, files=None):
    """T7.8: + port/src/os/gx/*.c; files = solo esos ficheros (los otros de os/gx, para seguir sus callees)"""
    # RKO (23/11/26 10:33) — T8.21 (D): un nombre «_Mayúscula» del DOL se llama guest__X en el port (gnames.h: #define _X guest__X) y el fuente lo
    # define como _X (p. ej. _MotionComp_00 en port/src/hvqm4/dec_mc.c): se busca también con ese nombre
    src_name = func[len('guest_'):] if re.match(r'guest__[A-Z]', func) else func
    pat = re.compile(r'^(?!asm )[A-Za-z_][^;=\n]*\b' + re.escape(src_name) + r'\s*\(')
    hits = []
    if files is None:
        files = sorted(list((ROOT / 'src' / 'game').glob('*.c')) + list((ROOT / 'src' / 'sysdolphin').rglob('*.c'))) + \
            sorted(GX_DIR.glob('*.c')) + sorted(MUSYX_DIR.glob('*.c')) + \
            sorted(HVQM4_DIR.glob('*.c'))   # T8.9 (A): + port/src/musyx; RKO (23/11/26 06:48) — T8.20 (D): + port/src/hvqm4
    for f in files:
        lines = f.read_text(encoding='utf-8', errors='replace').split('\n')
        for i, l in enumerate(lines):
            if pat.match(l) and not l.rstrip().endswith(';'):
                nxt = l.rstrip().endswith('{') or (i + 1 < len(lines) and lines[i + 1].lstrip().startswith('{')) \
                    or (l.rstrip().endswith(',') and not multiline_decl(lines, i)) \
                    or one_line_def(l, src_name)   # T5.53: «void f(...) { cuerpo; }» (T8.21: con el nombre del fuente)
                if nxt:
                    hits.append(f)
                    break
    return hits


def split_params(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch == '(':
            depth += 1
        elif ch == ')':
            depth -= 1
        if ch == ',' and depth == 0:
            out.append(cur.strip())
            cur = ''
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def classify(t, named, where):
    t = re.sub(r'__attribute__\s*\(\(.*?\)\)', '', t).strip()
    if re.search(r'\*\s*\*', t) and '(' not in t:
        return 'PK_OUTP'
    if '*' in t or '[' in t or '(' in t:
        return 'PK_PTR'
    toks = [x for x in t.split() if x not in QUAL]
    if named and len(toks) >= 2 and toks[-1] not in TYPEWORDS:
        toks = toks[:-1]
    if toks and toks[0] == 'enum':
        return 'PK_I32'
    base = ' '.join(toks)
    if base in ('long long', 'long long int', 'unsigned long long', 's64', 'u64', 'int64_t', 'uint64_t',
                'long long unsigned int', 'OSTime'):
        # RKO (23/11/26 18:32) — T8.23 (B): PK_I64, solo en los argumentos de un stub (OSSetAlarm(alarm, OSTime, handler)); en la función bajo
        # prueba y en los retornos, sin soporte (lo comprueba main al montar el objetivo y los stubs)
        return 'PK_I64'
    # RKO (15/11/26 14:38) — T8.4 (A; revisado por R): los tipos de puntero a función del SDK por su nombre (CARDCallback, EXICallback,
    # OSAlarmHandler…) son punteros (antes, «tipo desconocido → entero de 32 bits»)
    if re.fullmatch(r'[A-Z][A-Za-z0-9_]*(Callback|Handler)', base):
        return 'PK_PTR'
    if base in KIND:
        return KIND[base]
    if base in ('GXColor',):   # struct de 4 B por valor
        return 'PK_SBV4'
    warnings.append(f'{where}: tipo «{t}» desconocido → entero de 32 bits')
    return 'PK_I32'


def name_at(text, name):
    """posición de «name (» en una línea de aux-info sin confundir prefijos (call_PSVECDistance ≠ PSVECDistance; T5.53)"""
    m = re.search(r'(?<![A-Za-z0-9_])' + re.escape(name) + r' \(', text)
    return m.start() if m else -1


FNP = {}


def parse_decl(text, name, where):
    i = name_at(text, name)
    if i < 0:
        return None
    ret = text[:i].strip()
    for q in ('extern', 'static', 'inline', '__inline'):
        ret = re.sub(r'\b' + q + r'\b', '', ret)
    j = i + len(name) + 2
    depth, k = 1, j
    while k < len(text) and depth:
        depth += {'(': 1, ')': -1}.get(text[k], 0)
        k += 1
    params = split_params(text[j:k - 1])
    named = False
    variadic = False
    if params == ['void'] or params == []:
        params = []
    if params and params[-1] == '...':
        variadic = True
        params = params[:-1]
    # en las definiciones aux-info pone los nombres de los parámetros
    if params and all(re.search(r'[A-Za-z_]\w*\s*$', p) for p in params) and re.search(r'\*\s*\w+$|\s\w+\s*$', params[0]):
        named = True
    rk = classify(ret, False, where + ' (retorno)') if ret.strip() != 'void' else 'PK_VOID'
    ks = [classify(p, named, where) for p in params]
    # RKO (15/11/26 14:36) — T8.4 (A; revisado por R): qué parámetros son punteros a función del SDK (…Callback, …Handler)
    FNP[name] = [bool(re.match(r'\s*(const\s+)?[A-Z][A-Za-z0-9_]*(Callback|Handler)\b', x)) for x in params]
    return rk, ks, variadic


def asm_files():
    # los .s vigentes (build/G4NJDA/config.json); en asm/ quedan restos de splits antiguos con funciones repetidas
    sys.path.insert(0, str(ROOT / 'tools'))
    try:
        import callgraph as cg
        return [Path(f) for f in cg.unit_asm_files()]
    except Exception:
        return sorted((ROOT / 'build' / 'G4NJDA' / 'asm').rglob('*.s'))


def asm_files_ver(ver):
    """RKO (29/10/26 11:12) — T5.77 (P4): los .s vigentes de otra versión (build/VER/config.json, como
    callgraph.unit_asm_files, sin tocar callgraph.VER: su caché es la de G4NJDA)"""
    import json
    base = ROOT / 'build' / ver
    files = []
    try:
        for u in json.load(open(base / 'config.json', encoding='utf-8'))['units']:
            n = re.sub(r'\.(c|cpp|cp|C|o|s)$', '', u['name'])
            p = base / 'asm' / (n + '.s')
            if p.exists():
                files.append(p)
    except (OSError, ValueError, KeyError):
        pass
    return sorted(set(files)) or sorted((base / 'asm').rglob('*.s'))


def cave_ranges():
    """RKO (29/10/26 11:12) — T5.77 (P4): rangos «cueva» de docs/scon4/inventory.csv (la cueva EXI2 de SCON4, donde la tabla
    de funciones de G4NJDA ya no vale); si no está, el .text de scon4/exi2_cave.s en config/SG4JDA/splits.txt"""
    out = []
    try:
        for l in open(ROOT / 'docs' / 'scon4' / 'inventory.csv', encoding='utf-8'):
            p = l.split(',')
            if len(p) > 3 and p[3] == 'cueva':
                out.append((int(p[0], 16), int(p[1], 16)))
    except OSError:
        pass
    if not out:
        cur = None
        for l in open(ROOT / 'config' / 'SG4JDA' / 'splits.txt', encoding='utf-8'):
            if l and not l[0].isspace() and l.rstrip().endswith(':'):
                cur = l.strip()[:-1]
            m = re.search(r'\.text\s+start:0x([0-9A-Fa-f]+) end:0x([0-9A-Fa-f]+)', l)
            if m and cur and 'exi2_cave' in cur:
                out.append((int(m.group(1), 16), int(m.group(2), 16)))
    return out


def sg4_names(out, caves):
    """RKO (29/10/26 11:12) — T5.77 (P4): names.tsv para los informes del arnés con los nombres de SG4JDA en la cueva (los
    scon4_c2_* en vez de EXI2_Init, Hu_IsStub…); fuera de la cueva, el de siempre"""
    p = out / 'names_sg4.tsv'
    lines = []
    for line in open(GEN / 'names.tsv', encoding='utf-8'):
        f = line.rstrip('\n').split('\t')
        if len(f) >= 4 and f[2].startswith('0x') and any(lo <= int(f[2], 16) < hi for lo, hi in caves):
            continue
        lines.append(line.rstrip('\n'))
    for line in open(ROOT / 'config' / 'SG4JDA' / 'symbols.txt', encoding='utf-8'):
        m = re.match(r'(\S+) = \.\w+:0x([0-9A-Fa-f]+); // type:function', line)
        if m and any(lo <= int(m.group(2), 16) < hi for lo, hi in caves):
            lines.append(f'{m.group(1)}\t{m.group(1)}\t0x{int(m.group(2), 16):08X}\tfunction')
    p.write_text('\n'.join(lines) + '\n', encoding='utf-8')
    return p


def sg4_func_addrs():
    """RKO (29/10/26 11:31) — T5.77 (P4): nombre → dirección de las funciones de config/SG4JDA/symbols.txt"""
    d = {}
    for line in open(ROOT / 'config' / 'SG4JDA' / 'symbols.txt', encoding='utf-8'):
        m = re.match(r'(\S+) = \.\w+:0x([0-9A-Fa-f]+); // type:function', line)
        if m:
            d.setdefault(m.group(1), int(m.group(2), 16))
    return d


def cave_syms():
    """RKO (29/10/26 11:31) — T5.77 (P4): los bloques C2 de la cueva (scon4_c2_* de config/SG4JDA/symbols.txt) → (dirección,
    tamaño)"""
    d = {}
    for line in open(ROOT / 'config' / 'SG4JDA' / 'symbols.txt', encoding='utf-8'):
        m = re.match(r'(scon4_c2_\w+) = \.\w+:0x([0-9A-Fa-f]+); // type:function(?: size:0x([0-9A-Fa-f]+))?', line)
        if m:
            d[m.group(1)] = (int(m.group(2), 16), int(m.group(3) or '0', 16))
    return d


def asm_block(func_orig, ver='G4NJDA'):
    for f in (asm_files() if ver == 'G4NJDA' else asm_files_ver(ver)):   # T5.77 (P4): ver
        txt = f.read_text(encoding='utf-8', errors='replace')
        m = re.search(r'^\.fn ' + re.escape(func_orig) + r',.*?^\.endfn ' + re.escape(func_orig) + r'$', txt,
                      re.M | re.S)
        if m:
            return m.group(0)
    return ''


def read_aux(aux):
    """declaraciones de un fichero de gcc -aux-info: texto → [(fichero, línea, C|F)]"""
    decls = {}
    for line in open(aux, encoding='utf-8', errors='replace'):
        m = re.match(r'/\* (.+?):(\d+):[NO]([CF]) \*/ (.*)$', line.rstrip('\n'))
        if m:
            decls.setdefault(m.group(4), []).append((m.group(1), m.group(2), m.group(3)))
    return decls


def proto_in(decls, name):
    best = None
    for text, where in decls.items():
        if name_at(text, name) >= 0:
            d = parse_decl(text, name, f'{name} ({where[0][0]}:{where[0][1]})')
            if d and (best is None or where[0][2] == 'F'):
                best = d
    return best


def sym_value(tok, by_c, by_orig, spec):
    """hexadecimal (con o sin 0x) o NOMBRE[+OFF] / NOMBRE[-OFF] de names.tsv (nombre original o del port)"""
    tok = tok.strip()
    if re.fullmatch(r'(?:0[xX])?[0-9A-Fa-f]+', tok):
        return int(tok, 16) & 0xFFFFFFFF
    m = re.fullmatch(r'([A-Za-z_.$][\w.$@]*)\s*(?:([+-])\s*(0[xX][0-9A-Fa-f]+|\d+))?', tok)
    if not m:
        die(f'{spec}: «{tok}» no es hexadecimal ni NOMBRE[+OFF]')
    hit = by_orig.get(m.group(1)) or by_c.get(m.group(1))
    if hit is None:
        die(f'{spec}: símbolo «{m.group(1)}» desconocido (names.tsv)')
    off = int(m.group(3), 0) if m.group(3) else 0
    return (hit[1] + (off if m.group(2) != '-' else -off)) & 0xFFFFFFFF


def fix_specs(opt, vals, by_c, by_orig, argnames_=None, kinds=None):
    """--poke ADDR:VAL[:MOD[:RES]] / --arg IDX:VAL[:MOD[:RES]] → lista de especificaciones en hexadecimal para el arnés"""
    out = []
    exp = []
    for v in vals:   # T5.53: @FICHERO = especificaciones de un fichero (comas o saltos de línea; # comenta)
        if v.startswith('@'):
            try:
                txt = Path(v[1:]).read_text(encoding='utf-8')
            except OSError as e:
                die(f'{opt} {v}: {e}')
            exp.append(','.join(l.split('#')[0].strip() for l in txt.splitlines()))
        else:
            exp.append(v)
    for v in exp:
        for spec in (s for s in v.split(',') if s.strip()):
            f = spec.split(':')
            if len(f) < 2 or len(f) > 4 or not all(x.strip() for x in f):
                die(f'{opt} «{spec}»: se esperaba {"IDX" if kinds is not None else "ADDR"}:VAL[:MOD[:RES]]')
            if kinds is None:
                ad = sym_value(f[0], by_c, by_orig, f'{opt} «{spec}»')
                if not 0x80000000 <= ad <= 0x817FFFFC:
                    die(f'{opt} «{spec}»: 0x{ad:08X} fuera de MEM1 (0x80000000-0x817FFFFF)')
                at = f'{ad:08X}'
                val = sym_value(f[1], by_c, by_orig, f'{opt} «{spec}»')
            else:
                a0 = f[0].strip()
                if a0.isdigit():
                    idx = int(a0)
                elif a0 in (argnames_ or []):
                    idx = argnames_.index(a0)
                else:
                    die(f'--arg «{spec}»: «{a0}» no es una posición ni un parámetro ({", ".join(argnames_ or []) or "sin nombres"})')
                if idx >= len(kinds):
                    die(f'--arg «{spec}»: la función tiene {len(kinds)} argumentos')
                at = str(idx)
                tok = f[1].strip()
                if kinds[idx] in ('PK_F32', 'PK_F64') and re.fullmatch(r'[-+]?(\d+\.\d*|\.\d+|\d+(\.\d*)?[eE][-+]?\d+|nan|inf)', tok, re.I):
                    try:
                        val = struct.unpack('>I', struct.pack('>f', float(tok)))[0]   # float escrito como número
                    except OverflowError:
                        die(f'--arg «{spec}»: {tok} no cabe en un f32')
                else:
                    val = sym_value(tok, by_c, by_orig, f'{opt} «{spec}»')
            rest = [x.strip() for x in f[2:]]
            if not all(x.isdigit() for x in rest):
                die(f'{opt} «{spec}»: MOD y RES van en decimal')
            if len(rest) == 1 and int(rest[0]) == 1:
                die(f'{opt} «{spec}»: MOD 1 sin RES no se aplicaría nunca')
            if len(rest) == 2 and int(rest[1]) >= int(rest[0]):
                die(f'{opt} «{spec}»: RES tiene que ir de 0 a MOD-1')
            out.append(':'.join([at, f'{val:08X}'] + rest))
    return out


def main():
    ap = argparse.ArgumentParser(description='validación diferencial asm ↔ C del port')
    ap.add_argument('func')
    ap.add_argument('--tu')
    # RKO (24/10/26 17:39) — T7.9 (P3): la TU original cuando --tu es una copia (la pasa tools/mut.py)
    ap.add_argument('--tu-orig', metavar='RUTA',
                    help='TU original de la que --tu es una copia (tools/mut.py): sus includes con comillas se buscan en '
                         'la carpeta de la original (-iquote) y, si es un fichero de os/gx, los callees de los otros '
                         'ficheros de os/gx se siguen como con la original (T7.9)')
    ap.add_argument('--cases', type=int, default=0)
    ap.add_argument('--seed', default='1')
    ap.add_argument('--sub', help='solo este subopcode (grupos de la VM)')
    ap.add_argument('--maxfail', type=int, default=3)
    ap.add_argument('--follow', action='append', default=[],
                    help='callees directos que se ejecutan de verdad (C y asm); a,b o repetida (se acumulan, T5.72)')
    ap.add_argument('--stub', action='append', default=[],
                    help='callees extra que se sustituyen aunque no los llame la TU directamente; a,b o repetida '
                         '(se acumulan, T5.72)')
    ap.add_argument('--no-bss', action='store_true')
    ap.add_argument('--strict-dp', action='store_true', help='contar como distinto que solo el C falle por DP/GADDR')
    ap.add_argument('--alias', action='store_true',
                    help='a veces un puntero repite otro anterior (ramas de dest == src); sin modo dirigido')
    ap.add_argument('--vm', action='store_true', help='forzar el caso de VM')
    ap.add_argument('--list', action='store_true', help='solo lista los callees sustituidos')
    ap.add_argument('--keep', action='store_true', help='conservar el directorio de compilación (build/ppcdiff/FUNC/rPID)')
    ap.add_argument('--mode', help='modo dirigido: chr, fobj, lobj, gobj, dyn, team, col, bytecode, gen, ptcl, disp, dsub, '
                                   'anim o, en los grupos de la VM, vmchr (docs/ppcdiff.md, «Modos dirigidos»)')
    ap.add_argument('--mode-opt', action='append', default=[], metavar='CLAVE[=VALOR]',
                    help='ajuste del modo (repetible): bytecode prog=…|…, un=07,08, bin=1B, dump; team t0or=MÁSCARA, '
                         't128_N=VALOR; ptcl prog=…|…, kind=1,3, life=N; dsub kind=K1,K2 (T5.57)')
    ap.add_argument('--retfix', action='append', default=[], metavar='NOMBRE:VAL[:MOD[:RES]]',
                    help='retorno fijo de un stub en los dos lados (repetible); VAL hexadecimal, NOMBRE[+OFF] o, si devuelve '
                         'float, un número')
    ap.add_argument('--strict-nan', action='store_true',
                    help='en memoria, en los argumentos float de los stubs y en el retorno (T5.64), dos NaN solo casan '
                         'si difieren como mucho en signo y bit silencioso (-1 ≠ -2)')
    ap.add_argument('--hard-floats', action='store_true',
                    help='la mitad de los floats generados con la mantisa completa (fmadds, frsp, pasos de Newton)')
    ap.add_argument('--logs', action='store_true', help='con «FALLO SOLO EN», imprime las llamadas de los dos lados')
    ap.add_argument('--mode-args', default='',
                    help='papel de cada argumento en el modo, por posición: ROL, «_» = aleatorio, vacío = automático '
                         '(si empieza por «-», escríbelo --mode-args=…)')
    ap.add_argument('--poke', action='append', default=[], metavar='ADDR:VAL[:MOD[:RES]]',
                    help='palabra fija en memoria por caso (repetible); ADDR/VAL en hexadecimal o NOMBRE[+OFF]; con MOD, '
                         'en los casos cs %% MOD != 0; con RES, solo en los cs %% MOD == RES')
    ap.add_argument('--arg', action='append', default=[], metavar='IDX:VAL[:MOD[:RES]]',
                    help='argumento fijo por caso (repetible); IDX = posición o nombre del parámetro; VAL hexadecimal, '
                         'NOMBRE[+OFF] o, en un float, un número (1.5)')
    ap.add_argument('--fifo', action='store_true',
                    help='registra y compara las escrituras en la FIFO de GX (0xCC008000) de los dos lados (T5.57)')
    # RKO (24/10/26 17:39) — T7.9 (P3): registros de hardware fuera de la FIFO (docs/ppcdiff.md, «T7.9»)
    ap.add_argument('--mmio', choices=('descartar', 'registrar'), default=None,
                    help='acepta las lecturas y escrituras del asm en los registros de hardware 0xCC000000-0xCC00FFFF '
                         '(fuera de la FIFO; sin la opción fallan como «ventana solo asm»); con «registrar», además, '
                         'anota y compara por orden las escrituras de los dos lados (el C, por gxi_mmio_w16/w32 de os/gx; '
                         'si el C no tiene modelo de MMIO, el resumen dice «solo el asm escribe MMIO: N»; con el modelo, '
                         'que el C no escriba ninguna es DISTINTO) (T7.9)')
    ap.add_argument('--outstub', action='append', default=[], metavar='NOMBRE:ARG:VAL[:MOD[:RES]]',
                    help='tras llamar al stub NOMBRE, escribe la palabra VAL en *ARG (su argumento de salida ARG, por '
                         'posición) en los dos lados (repetible; MOD/RES como en --poke; T5.57)')
    ap.add_argument('--va', default='', metavar='T1,T2,…',
                    help='argumentos variádicos de la función bajo prueba tras los fijos: u32, s32, ptr o f64 (T5.57)')
    ap.add_argument('--first', type=int, default=0, metavar='N',
                    help='empieza en el caso N (los mismos casos que en la pasada entera; T5.57)')
    ap.add_argument('--dump', type=int, default=-1, metavar='N', help='imprime las llamadas de los dos lados del caso N')
    ap.add_argument('--vastub', action='append', default=[], metavar='NOMBRE:T1,T2,…',
                    help='tipos de los argumentos variádicos de un stub variádico sin formato de printf (u32, s32, ptr, '
                         'f64, str): se comparan en orden (repetible; T5.73)')
    ap.add_argument('--outp', action='append', default=[], metavar='IDX:VAL[:MOD[:RES]]',
                    help='valor inicial de un argumento T** (una dirección de consola; en el C, el mismo puntero): para '
                         'los T** de entrada, como los TcgCell** de tcg_type.c (repetible; T5.73)')
    ap.add_argument('--cmp-fail', action='store_true',
                    help='en los casos en que fallan los dos, compara también las llamadas que llegaron a hacer (para las '
                         'funciones que revientan a propósito; T5.73)')
    ap.add_argument('--no-va-cmp', action='store_true',
                    help='no comparar los variádicos de los stubs ni el texto de sprintf/vsprintf (la salida de antes de '
                         'T5.73)')
    # RKO (29/10/26 11:12) — T5.77 (P4)
    ap.add_argument('--version', choices=('G4NJDA', 'SG4JDA'), default='G4NJDA',
                    help='DOL contra el que se compara: G4NJDA (por defecto) o SG4JDA (SCON4 2.1.0: su ISO en orig/SG4JDA o '
                         'build/SG4JDA/main.dol; el C del port con SCON4() = 1 y la cueva de los ganchos C2 interpretada)')
    ap.add_argument('-v', action='store_true')
    a = ap.parse_args()
    # RKO (29/10/26 08:40) — T5.76 (A): la orden ENTERA en una línea de cabecera, antes de nada y de una vez (flush: el arnés escribe los
    # casos en el mismo stdout desde otro proceso), lista para copiar: carpeta, PPCDIFF_ROOT/PPCDIFF_PORT si están puestas y
    # todos los argumentos (también --follow, --stub, --strict-nan, --alias, --poke…), con comillas de shell. Motivo (T5.75):
    # sin --follow/--strict-nan/--stub/--alias el revisor no reproducía las cifras. Empieza por «# orden:»: mut.py y
    # ppcdiff_all.py solo leen las líneas «ppcdiff …» y «  caso N: …», y check.sh busca «DISTINTOS 0 ».
    import shlex
    _env = [f'{k}={shlex.quote(os.environ[k])}' for k in ('PPCDIFF_ROOT', 'PPCDIFF_PORT') if os.environ.get(k)]
    print('# orden: cd ' + shlex.quote(os.getcwd()) + ' && ' + ' '.join(_env + [shlex.join(sys.argv)]), flush=True)

    by_c, by_orig = load_names()
    sizes = load_sizes(a.version)   # T5.77 (P4): los de SG4JDA con --version SG4JDA
    func = a.func
    if func not in by_c and func in by_orig:
        func = by_orig[func][0]
    cave_ret = 0   # T5.77 (P4): un bloque C2 de la cueva como función (solo con --version SG4JDA)
    if func not in by_c and a.version == 'SG4JDA' and func in cave_syms():
        # RKO (29/10/26 11:31) — T5.77 (P4): los bloques C2 (scon4_c2_*) no están en names.tsv (es de G4NJDA): dirección y tamaño
        # de config/SG4JDA/symbols.txt, C en port/src/os/scon4_cave.c y, si el bloque acaba con «b FUNCIÓN+OFF» (la vuelta a la
        # función enganchada), ese salto vuelve al arnés como un blr (--cave-ret). Solo para los bloques que no leen registros
        # de la función enganchada (p. ej. «Unlock Everything v2»); los demás se prueban con la función enganchada.
        addr, size = cave_syms()[func]
        by_c[func] = (func, addr, 'function')
        last = [l for l in asm_block(func, 'SG4JDA').splitlines() if re.match(r'/\* [0-9A-F]{8} ', l)]
        m = re.search(r'\tb (\w+)\+0x([0-9A-Fa-f]+)$', last[-1]) if last else None
        if m:
            fs = sg4_func_addrs()
            if m.group(1) in fs:
                cave_ret = fs[m.group(1)] + int(m.group(2), 16)
        if not a.tu:
            a.tu = str(ROOT / 'port' / 'src' / 'os' / 'scon4_cave.c')
    if func not in by_c:
        die(f'{a.func}: no está en names.tsv')
    orig, addr, _ = by_c[func]
    size = sizes.get(addr, 0)
    if a.tu:
        tu = Path(a.tu).resolve()
    else:
        hits = find_tu(func) or find_tu(orig.split('__F')[0])
        if len(hits) != 1:
            die(f'{func}: TU no encontrada o ambigua ({[str(h) for h in hits]}); usa --tu')
        tu = hits[0]
    tu_rel = tu.relative_to(ROOT) if tu.is_relative_to(ROOT) else tu   # --tu puede estar fuera del repositorio
    # T7.9 (P3): --tu-orig, la TU de la que tu es una copia (mut.py); sin él, la propia TU
    tu_orig = Path(a.tu_orig).resolve() if a.tu_orig else tu
    # un directorio por ejecución: varias a la vez sobre la misma función no se pisan ('Text file busy')
    out = ROOT / 'build' / 'ppcdiff' / func / f'r{os.getpid()}'
    out.mkdir(parents=True, exist_ok=True)
    global run_dir
    if not a.keep:
        run_dir = out
    aux = out / 'aux.txt'
    tuo = out / 'tu.o'
    # T7.9 (P3): con --tu-orig, -iquote de la carpeta de la original (una copia de port/src/os/gx/gx_pixel.c no encontraba
    # «gx_interno.h»)
    tu_src, iq, fifo_names, fifo_hooked = tu, (['-iquote', str(tu_orig.parent)] if a.tu_orig else []), [], []
    if a.fifo:
        # T7.7: el arnés pone gx_fifo (port/src/os/gxfifo.c, en libscon4_os.a) en modo gancho; una build de antes de T7.7 no
        # lo tiene y el enlace fallaría con un «undefined reference» poco claro
        nm_os = subprocess.run(['nm', '--defined-only', str(PORT / 'libscon4_os.a')], capture_output=True, text=True).stdout
        if not re.search(r' [BDC] gx_fifo$', nm_os, re.M):
            die(f'--fifo: {PORT}/libscon4_os.a no tiene gx_fifo (port/src/os/gxfifo.c, T7.7): recompila el port '
                '(cmake --build) o apunta PPCDIFF_PORT a una build al día')
        # T5.57: copia con los shims NULOS enganchados (TU de antes de T7.7); #line y -iquote: mismos nombres, líneas e
        # includes. T7.7: si todos escriben ya en gx_fifo, no hay copia y se compila la TU tal cual
        txt, fifo_names, fifo_hooked = fifo_tu(tu.read_text(encoding='utf-8', errors='replace'))
        if fifo_hooked:
            tu_src = out / f'fifo_{tu.name}'
            tu_src.write_text(f'#line 1 "{tu}"\n' + txt, encoding='utf-8')
            iq = ['-iquote', str(tu_orig.parent)]   # T7.9 (P3): la carpeta de la original (con --tu-orig)
            warnings.append(f'--fifo: shims nulos de antes de T7.7 ({",".join(fifo_hooked)}) enganchados en una copia de la TU')
    r = subprocess.run(['gcc', '-x', 'c'] + CFLAGS + iq + ['-w', '-c', str(tu_src), '-o', str(tuo), '-aux-info', str(aux)],
                       capture_output=True, text=True)
    if r.returncode:
        die('no compila la TU:\n' + r.stderr[-3000:])
    decls = read_aux(aux)

    def proto(name):
        return proto_in(decls, name)

    def argnames(name):
        for text, where in decls.items():
            if name_at(text, name) >= 0 and where[0][2] == 'F':
                m = re.search(r'\);\s*/\*\s*\(([^)]*)\)', text)
                if m:
                    return [x.strip() for x in m.group(1).split(',') if x.strip()]
        return []

    und = subprocess.run(['nm', '-u', str(tuo)], capture_output=True, text=True).stdout.split()
    und = [u for u in und if u != 'U']
    # RKO (23/10/26 20:09) — T7.7: una TU que escribe en gx_fifo no enlaza con una build del port de antes de T7.7
    if 'gx_fifo' in und and not a.fifo:
        nm_os = subprocess.run(['nm', '--defined-only', str(PORT / 'libscon4_os.a')], capture_output=True, text=True).stdout
        if not re.search(r' [BDC] gx_fifo$', nm_os, re.M):
            die(f'la TU escribe en gx_fifo y {PORT}/libscon4_os.a no lo tiene (port/src/os/gxfifo.c, T7.7): recompila el '
                'port (cmake --build) o apunta PPCDIFF_PORT a una build al día')
    # RKO (21/10/26 22:57) — T5.72 (herramientas): --follow/--stub acumuladas (todas sus apariciones, con comas) y con el
    # nombre original (--stub ya lo admitía; en --follow, un nombre original distinto del del port no casaba con nada)
    def opt_names(opt, vals):
        names = []
        for v in vals:
            for x in (s.strip() for s in v.split(',')):
                if not x:
                    continue
                if x not in by_c and x in by_orig:
                    x = by_orig[x][0]
                elif x not in by_c:
                    warnings.append(f'{opt} {x}: no está en names.tsv → no hace nada')
                if x not in names:
                    names.append(x)
        return names
    follow = set(opt_names('--follow', a.follow))
    explicit = set(opt_names('--stub', a.stub))
    for x in sorted(follow):
        if x in by_c and x not in und and x not in explicit:
            warnings.append(f'--follow {x}: la TU no lo llama directamente → no hace nada (--follow solo decide sobre los '
                            'callees directos; los demás corren su C y su asm salvo que vayan en --stub)')
    for x in sorted(follow & explicit):
        warnings.append(f'{x}: en --follow y en --stub a la vez → se sigue (gana --follow)')
    # RKO (23/10/26 21:07) — T7.8: TU de os/gx (port/src/os/gx/*.c): los callees definidos en los otros ficheros de
    # os/gx se siguen (corren su C, el de PORT/libscon4_os.a, y su asm), como cuando gx.c era una sola TU y eran de la
    # propia TU. Un --stub explícito gana. Lo de fuera de os/gx (OSRegisterVersion, msl_cosf…) sigue en stub como
    # siempre
    if tu_orig.parent == GX_DIR.resolve():   # T7.9 (P3): o la original de la copia (--tu-orig)
        hermanos = [f for f in sorted(GX_DIR.glob('*.c')) if f.resolve() != tu_orig]
        gx_sig = [u for u in sorted(set(und)) if u in by_c and by_c[u][2] == 'function' and u not in follow
                  and u not in explicit and find_tu(u, hermanos)]
        follow |= set(gx_sig)
        if gx_sig:
            warnings.append(f'TU de os/gx: se siguen los callees de los otros ficheros de os/gx (su C de {PORT.name} '
                            f'y su asm, como cuando gx.c era una TU): {",".join(gx_sig)}; --stub los sustituye')
    # RKO (23/11/26 06:48) — T8.20 (D): TU de port/src/hvqm4: lo mismo con los otros ficheros del decodificador (en el DOL, una sola TU). Esos
    # ficheros se compilan aquí (su fuente de ahora, no el de la build del port) y se enlazan delante de las bibliotecas
    hv_objs = []
    if tu_orig.parent == HVQM4_DIR.resolve():
        hermanos = [f for f in sorted(HVQM4_DIR.glob('*.c')) if f.resolve() != tu_orig]
        hv_sig = [u for u in sorted(set(und)) if u in by_c and by_c[u][2] == 'function' and u not in follow
                  and u not in explicit and find_tu(u, hermanos)]
        follow |= set(hv_sig)
        for h in hermanos:
            ho = out / f'hv_{h.stem}.o'
            rr = subprocess.run(['gcc', '-x', 'c'] + CFLAGS + ['-w', '-c', str(h), '-o', str(ho)], capture_output=True, text=True)
            if rr.returncode:
                die(f'no compila {h.relative_to(ROOT) if h.is_relative_to(ROOT) else h} (port/src/hvqm4):\n' + rr.stderr[-3000:])
            hv_objs.append(str(ho))
        if hv_sig:
            warnings.append(f'TU de port/src/hvqm4: se siguen los callees de los otros ficheros del decodificador (su C, compilado '
                            f'desde el fuente, y su asm): {",".join(hv_sig)}; --stub los sustituye')
    # T5.72: funciones definidas en la propia TU: las de nm y las definiciones de aux-info (las static y las que GCC ha
    # metido en línea y ya no salen en nm, también las static inline de una cabecera que incluye)
    tu_defined = set(subprocess.run(['nm', '--defined-only', str(tuo)], capture_output=True, text=True).stdout.split())

    def defined_in_tu(u):
        if u in tu_defined:
            return True
        return any(name_at(text, u) >= 0 and any(k == 'F' for _, _, k in where) for text, where in decls.items())
    late = []   # avisos que se repiten al final (tras la salida del arnés)

    def ext_proto(u):
        """T5.53: prototipo de un --stub que la TU no declara: el de la TU que lo define (aux-info aparte) o, si no hay,
        uno sintético con callgraph argregs (enteros como punteros, floats f32, retorno u32/f32/void)"""
        for h in find_tu(u):
            if h.resolve() == tu:
                continue
            ax = out / f'aux_{u}.txt'
            rr = subprocess.run(['gcc', '-x', 'c'] + CFLAGS + ['-w', '-c', str(h), '-o', os.devnull, '-aux-info', str(ax)],
                                capture_output=True, text=True)
            if rr.returncode == 0:
                d = proto_in(read_aux(ax), u)
                if d:
                    warnings.append(f'{u}: sin prototipo en la TU → el de {h.relative_to(ROOT) if h.is_relative_to(ROOT) else h}')
                    return d
        try:
            sys.path.insert(0, str(ROOT / 'tools'))
            import callgraph as cg_
            db_ = cg_.load_db(quiet=True)
            ad_ = by_c[u][1]
            ar = cg_.argregs(db_, ad_)
            ni = max(ar.ints | ar.wints) - 2 if (ar.ints | ar.wints) else 0
            nf = max(ar.flts | ar.wflts) if (ar.flts | ar.wflts) else 0
            r3, f1 = cg_.returns(db_, ad_, 'r3'), cg_.returns(db_, ad_, 'f1')
            rk_ = 'PK_U32' if r3 == 'sí' else 'PK_F32' if f1 == 'sí' else 'PK_VOID'
            warnings.append(f'{u}: sin prototipo → sintético ({ni} punteros, {nf} f32, retorno {rk_[3:]}); mejor declararlo en la TU')
            return rk_, ['PK_PTR'] * ni + ['PK_F32'] * nf, False
        except Exception as e:
            warnings.append(f'{u}: sin prototipo y sin callgraph ({e}) → se sigue (no se sustituye)')
            return None

    def fmt_index(name):
        """T5.73: posición del formato de printf de un variádico (el último parámetro fijo, si es un char*), o -1"""
        for text in decls:
            i = name_at(text, name)
            if i < 0:
                continue
            j = i + len(name) + 2
            depth, k = 1, j
            while k < len(text) and depth:
                depth += {'(': 1, ')': -1}.get(text[k], 0)
                k += 1
            ps = split_params(text[j:k - 1])
            if not ps or ps[-1] != '...':
                continue
            last = ps[-2] if len(ps) >= 2 else ''
            if re.search(r'\bchar\b', last) and last.count('*') == 1 and '(' not in last:
                return len(ps) - 2
            return -1
        return -1

    stubs = []
    for u in sorted(set(und) | explicit):
        if u in INTERNAL or u not in by_c or by_c[u][2] != 'function':
            continue
        if u in follow or any(by_c[u][0].startswith(p) or u.startswith(p) for p in FOLLOW_DEFAULT):
            continue
        p = proto(u)
        if p is None and u in explicit:
            p = ext_proto(u)
            if p is None:
                continue
        elif p is None:
            warnings.append(f'{u}: sin prototipo en la TU → se sigue (no se sustituye)')
            continue
        if u in explicit and u not in und and defined_in_tu(u):
            # --wrap solo envuelve referencias indefinidas: una función definida en la propia TU no se sustituye
            w_ = (f'{u}: definida en la propia TU → --stub no la sustituye en el C (--wrap solo envuelve referencias '
                  'indefinidas): el asm llama al stub y el C a la función de verdad, así que los dos lados no hacen lo mismo')
            warnings.append(w_)
            late.append(w_)
        stubs.append((by_c[u][1], u, p))
    stubs.sort()
    # argumentos que cada callee lee de verdad (los demás no se comparan)
    sys.path.insert(0, str(ROOT / 'tools'))
    try:
        import callgraph as cg
        db = cg.load_db(quiet=True)
    except Exception as e:  # sin la base del asm se comparan todos
        warnings.append(f'callgraph no disponible ({e}): se comparan todos los argumentos')
        db = None
    used = {}
    for ad, u, (rk2, ks2, va2) in stubs:
        m = (1 << len(ks2)) - 1
        if db is not None and ad in db['funcs']:
            ar = cg.argregs(db, ad)
            gi, fi_, m = 3, 1, 0
            ints = ar.ints | ar.wints
            flts = ar.flts | ar.wflts
            for i, k in enumerate(ks2):
                if k in ('PK_F32', 'PK_F64'):
                    if fi_ in flts or fi_ > 8:
                        m |= 1 << i
                    fi_ += 1
                elif k == 'PK_I64':   # RKO (23/11/26 18:34) — T8.23 (B): par alineado (r3:r4, r5:r6…): usado si lee alguno de los dos
                    gi += (gi - 3) & 1
                    if (gi <= 9 and (gi in ints or gi + 1 in ints)) or (gi > 9 and ar.stack):
                        m |= 1 << i
                    gi += 2
                else:
                    if (gi <= 10 and gi in ints) or (gi > 10 and ar.stack):
                        m |= 1 << i
                    gi += 1
            if ar.indirect or ar.variadic:
                m = (1 << len(ks2)) - 1
        used[u] = m
    # RKO (22/10/26 10:55) — T5.73: variádicos de los stubs (formato o --vastub) y texto de sprintf/vsprintf
    vacmp = not a.no_va_cmp
    snames0 = [u for _, u, _ in stubs]
    fmtargs = [fmt_index(u) if vacmp and va2 else -1 for _, u, (rk2, ks2, va2) in stubs]
    vafix = [None] * len(stubs)
    VAT = {'u32': 'u', 's32': 's', 'ptr': 'p', 'f64': 'f', 'str': 't'}
    for v in a.vastub:
        nm_, _, tys = v.partition(':')
        nm_ = nm_.strip()
        nm = nm_ if nm_ in snames0 else by_orig.get(nm_, ('',))[0]
        if nm not in snames0:
            die(f'--vastub «{v}»: «{nm_}» no es un stub de esta pasada (--list los enseña)')
        k = snames0.index(nm)
        if not stubs[k][2][2]:
            die(f'--vastub «{v}»: {nm} no es variádica')
        codes = []
        for t in (x.strip() for x in tys.split(',') if x.strip()):
            if t not in VAT:
                die(f'--vastub «{v}»: tipo «{t}» desconocido (u32, s32, ptr, f64, str)')
            codes.append(VAT[t])
        if not codes:
            die(f'--vastub «{v}»: sin tipos')
        vafix[k] = ''.join(codes)
        fmtargs[k] = -1
    if not vacmp:
        vafix = [None] * len(stubs)
    TEXTN = ('sprintf', 'vsprintf', 'msl_sprintf', 'msl_vsprintf')
    tdef = [n for n in TEXTN if defined_in_tu(n)]
    lib_os = subprocess.run(['nm', '--defined-only', str(PORT / 'libscon4_os.a')], capture_output=True, text=True).stdout
    msl_lib = bool(re.search(r' T msl_vsprintf$', lib_os, re.M) and re.search(r' T msl_sprintf$', lib_os, re.M))
    textfn = vacmp and not tdef and 'sprintf' in by_orig and 'vsprintf' in by_orig
    if vacmp and tdef:
        warnings.append(f'la TU define {", ".join(tdef)}: el texto de sprintf/vsprintf no se compara (T5.73)')
    for n in ('__sprintf_chk', '__vsprintf_chk'):
        if textfn and n in und:
            warnings.append(f'la TU llama a {n} (_FORTIFY_SOURCE): ese texto no se registra en el C')
    text_info = textfn and any(n in und for n in TEXTN)
    tp = proto(func)
    if tp is None:
        die(f'{func}: sin prototipo en {tu}')
    # RKO (09/10/26 20:18) — T5.57: --va (arnés privado de T5.54): argumentos variádicos tras los fijos. En el asm van en
    # r3-r10/f1-f8 como los demás (con crset 6 si hay floats: lo pone el arnés); en C, por el prototipo con «...»
    nfixed = len(tp[1])
    if a.va:
        if not tp[2]:
            die('--va: la función no es variádica')
        vak = {'u32': 'PK_U32', 's32': 'PK_I32', 'ptr': 'PK_PTR', 'f64': 'PK_F64'}
        extra_k = []
        for t in (x.strip() for x in a.va.split(',') if x.strip()):
            if t == 'f32':
                die('--va: un float variádico se promueve a double; usa f64')
            if t not in vak:
                die(f'--va: tipo «{t}» desconocido (u32, s32, ptr, f64)')
            extra_k.append(vak[t])
        tp = (tp[0], tp[1] + extra_k, True)
        if len(tp[1]) > PD_MAXARGS:
            die(f'--va: más de {PD_MAXARGS} argumentos')
    is_vm = a.vm or orig.startswith('seq_opcode_group_') or orig.startswith('SEQ_Cmd')
    if a.mode and is_vm and a.mode != 'vmchr':
        die('en los grupos de la VM solo vale --mode vmchr (ya tienen su caso dirigido)')
    if a.mode == 'vmchr' and not is_vm:
        die('--mode vmchr solo se aplica a los grupos de la VM')
    if a.mode_opt and not a.mode:
        die('--mode-opt sin --mode')
    if a.arg and is_vm:
        die('--arg no se aplica a los grupos de la VM (sus argumentos son el caso de VM)')
    maxsub = -1
    if is_vm:
        blk = asm_block(orig, a.version)
        # tabla de salto: cmplwi rX, N + bgt + jumptable → N; árbol de comparaciones: el mayor inmediato comparado
        # con el registro del subopcode (mínimo 0x20: los de más solo cuentan como «inexistentes»)
        m = re.search(r'cmplwi (r\d+), (0x[0-9a-fA-F]+|\d+)\n[^\n]*\bbgt\b[^\n]*\n(?:[^\n]*\n){0,3}[^\n]*jumptable_', blk)
        if m and m.start() < 2500:
            maxsub = int(m.group(2), 0)
        else:
            e = re.search(r'(?:extrwi|rlwinm) (r\d+), r\d+, (?:8, 8|16, 24, 31)', blk)
            imms = []
            if e:
                imms = [int(x, 0) for x in re.findall(r'cmpl?wi (?:cr\d, )?' + e.group(1) + r', (0x[0-9a-fA-F]+|\d+)', blk)]
            maxsub = max([x for x in imms if 0 <= x <= 0xFF] + [0x20])
    follows = [by_orig[n][1] for n in LIBC + RUNTIME if n in by_orig]   # T5.57: + __save_gpr/__restore_gpr…
    # constantes de comparación del asm: semillas de las entradas (cubren ramas como «chr == 0xF»)
    consts = set()
    for m in re.finditer(r'\bcmpl?wi (?:cr\d, )?r\d+, (-?0x[0-9a-fA-F]+|-?\d+)', asm_block(orig, a.version)):
        consts.add(int(m.group(1), 0) & 0xFFFFFFFF)
    for m in re.finditer(r'\brlwinm\. r\d+, r\d+, 0, (\d+), (\d+)', asm_block(orig, a.version)):
        if m.group(1) == m.group(2):
            consts.add(1 << (31 - int(m.group(1))))
    consts = sorted(consts)[:200]

    if a.list:
        print(f'{func} @0x{addr:08X} ({tu_rel}), {size:#x} B; ' +
              ('VM, subopcodes 0..%#x' % maxsub if is_vm else 'genérica'))
        for j, (ad, u, (rk, ks, va)) in enumerate(stubs):
            print(f'  stub 0x{ad:08X} {u}({", ".join(k[3:] + ("" if used[u] >> i & 1 else "?") for i, k in enumerate(ks))}'
                  f'{", ..." if va else ""}) → {rk[3:]}'
                  + (f'  [variádicos: formato en el arg {fmtargs[j]}]' if fmtargs[j] >= 0 else '')
                  + (f'  [variádicos: --vastub {vafix[j]}]' if vafix[j] else ''))
        for w in warnings:
            print('  aviso:', w)
        if not a.keep:   # T5.72: --list tampoco deja build/ppcdiff/FUNC/rPID (aux.txt y tu.o)
            import shutil
            shutil.rmtree(out, ignore_errors=True)
        return 0

    g = ['/* generado por tools/ppcdiff.py — no editar */', '#include <stdint.h>', '#include "pd_rt.h"', '']
    g.append('const PdCallee pd_callees[] = {')
    for j, (ad, u, (rk, ks, va)) in enumerate(stubs):
        g.append(f'    {{"{u}", 0x{ad:08X}u, {len(ks)}, {{{", ".join(ks) or "0"}}}, {rk}, {int(va)}, 0x{used[u]:X}u, '
                 f'{fmtargs[j]}, {chr(34) + vafix[j] + chr(34) if vafix[j] else "0"}}},')
    if not stubs:
        g.append('    {"", 0xFFFFFFFFu, 0, {0}, 0, 0, 0, -1, 0},')
    g.append('};')
    g.append(f'const int pd_ncallees = {len(stubs)};')
    rk, ks, va = tp
    # RKO (23/11/26 18:32) — T8.23 (B): PK_I64 solo en los argumentos de los stubs
    if rk == 'PK_I64' or 'PK_I64' in ks:
        die(f'{func}: argumento o retorno de 64 bits sin soporte en la función bajo prueba')
    for _, u_, (rk_, ks_, va_) in stubs:
        if rk_ == 'PK_I64':
            die(f'{u_}: retorno de 64 bits sin soporte en un stub')
    g.append(f'const PdCallee pd_target = {{"{func}", 0x{addr:08X}u, {len(ks)}, {{{", ".join(ks) or "0"}}}, {rk}, '
             f'{int(bool(a.va))}, 0xFFFFFFFFu, -1, 0}};')   # T5.57: variádica solo con --va (CR6 en el asm)
    # T5.73: variádicos y texto de sprintf/vsprintf
    g.append(f'const int pd_vacmp = {int(vacmp)};')
    g.append('const uint32_t pd_textfn[2] = {' + (f'0x{by_orig["sprintf"][1]:08X}u, 0x{by_orig["vsprintf"][1]:08X}u'
                                                  if textfn else '0, 0') + '};')
    text_wraps = []
    if textfn:
        text_wraps = ['sprintf', 'vsprintf'] + (['msl_sprintf', 'msl_vsprintf'] if msl_lib else [])
        g.append('int __real_vsprintf(char* s, const char* f, va_list ap);')
        g.append('int __wrap_vsprintf(char* s, const char* f, va_list ap) { int r = __real_vsprintf(s, f, ap); '
                 'pd_c_text(1, s, r); return r; }')
        g.append('int __wrap_sprintf(char* s, const char* f, ...) { va_list ap; va_start(ap, f); '
                 'int r = __real_vsprintf(s, f, ap); va_end(ap); pd_c_text(0, s, r); return r; }')
        if msl_lib:
            g.append('int __real_msl_vsprintf(char* s, const char* f, va_list ap);')
            g.append('int __real_msl_sprintf(char* s, const char* f, ...);')
            g.append('int __wrap_msl_vsprintf(char* s, const char* f, va_list ap) { int r = __real_msl_vsprintf(s, f, ap); '
                     'pd_c_text(1, s, r); return r; }')
            g.append('int __wrap_msl_sprintf(char* s, const char* f, ...) { va_list ap; va_start(ap, f); '
                     'int r = __real_msl_vsprintf(s, f, ap); va_end(ap); pd_c_text(0, s, r); return r; }')
    if vacmp and textfn and msl_lib:
        g.append('int (*const pd_msl_sprintf)(char* s, const char* fmt, ...) = __real_msl_sprintf;')
    elif vacmp and (msl_lib or 'msl_sprintf' in tu_defined):
        g.append('int msl_sprintf(char* s, const char* fmt, ...);')
        g.append('int (*const pd_msl_sprintf)(char* s, const char* fmt, ...) = msl_sprintf;')
    else:
        g.append('int (*const pd_msl_sprintf)(char* s, const char* fmt, ...) = 0;')
    g.append(f'const char* pd_target_file = "{tu_rel}";')
    names = argnames(func)
    if a.va and len(names) == nfixed:   # T5.57: los variádicos se llaman va0, va1… (--arg va0:…)
        names = names + [f'va{i}' for i in range(len(tp[1]) - nfixed)]
    names = names if len(names) == len(tp[1]) else [''] * len(tp[1])
    pokes = fix_specs('--poke', a.poke, by_c, by_orig)
    retfix = []   # T5.53: --retfix NOMBRE:VAL[:MOD[:RES]] → IDX:VAL16[:MOD[:RES]] (índice en pd_callees)
    snames = [u for _, u, _ in stubs]
    for v in a.retfix:
        for spec in (s for s in v.split(',') if s.strip()):
            f = [x.strip() for x in spec.split(':')]
            if len(f) < 2 or len(f) > 4 or not all(f):
                die(f'--retfix «{spec}»: se esperaba NOMBRE:VAL[:MOD[:RES]]')
            nm = f[0] if f[0] in snames else by_orig.get(f[0], ('',))[0]
            if nm not in snames:
                die(f'--retfix «{spec}»: «{f[0]}» no es un stub de esta pasada (--list los enseña)')
            k = snames.index(nm)
            rk2 = stubs[k][2][0]
            if rk2 == 'PK_VOID':
                die(f'--retfix «{spec}»: {nm} no devuelve nada')
            if rk2 in ('PK_F32', 'PK_F64') and re.fullmatch(r'[-+]?(\d+\.\d*|\.\d+|\d+(\.\d*)?[eE][-+]?\d+|nan|inf)', f[1], re.I):
                val = struct.unpack('>I', struct.pack('>f', float(f[1])))[0] if rk2 == 'PK_F32' else \
                    struct.unpack('>Q', struct.pack('>d', float(f[1])))[0]
            else:
                val = sym_value(f[1], by_c, by_orig, f'--retfix «{spec}»')
            rest = f[2:]
            if not all(x.isdigit() for x in rest) or (len(rest) == 1 and int(rest[0]) == 1) or \
                    (len(rest) == 2 and int(rest[1]) >= int(rest[0])):
                die(f'--retfix «{spec}»: MOD/RES no válidos (decimal; RES de 0 a MOD-1)')
            retfix.append(':'.join([str(k), f'{val:X}'] + rest))
    # RKO (09/10/26 20:18) — T5.57: --outstub NOMBRE:ARG:VAL[:MOD[:RES]] → IDX:ARG:VAL16[:MOD[:RES]] (PDX_OUTSTUB de vm26)
    outstub, outargs = [], {}
    for v in a.outstub:
        for spec in (s for s in v.split(',') if s.strip()):
            f = [x.strip() for x in spec.split(':')]
            if len(f) < 3 or len(f) > 5 or not all(f):
                die(f'--outstub «{spec}»: se esperaba NOMBRE:ARG:VAL[:MOD[:RES]]')
            nm = f[0] if f[0] in snames else by_orig.get(f[0], ('',))[0]
            if nm not in snames:
                die(f'--outstub «{spec}»: «{f[0]}» no es un stub de esta pasada (--list los enseña)')
            k = snames.index(nm)
            ks2 = stubs[k][2][1]
            # RKO (23/11/26 13:48) — T8.22 (D): ARG+OFF (OFF en decimal o 0x…): la palabra va en *ARG + OFF (un campo del struct al que
            # apunta el argumento: el estado del anillo de DVD de movie_sub_HVQM.c en DVDGetCommandBlockStatus(fi)+0x64). Sin «+», lo de antes.
            f1, _, offs = f[1].partition('+')
            if not f1.isdigit() or int(f1) >= len(ks2):
                die(f'--outstub «{spec}»: ARG es la posición del argumento (0-{len(ks2) - 1})')
            ai = int(f1)
            try:
                off = int(offs, 0) if offs else 0
            except ValueError:
                die(f'--outstub «{spec}»: OFF no válido en ARG+OFF')
            if off < 0 or off > 0xFFFF or off % 4:
                die(f'--outstub «{spec}»: OFF de 0 a 0xFFFC, múltiplo de 4')
            # RKO (15/11/26 14:32) — T8.4 (A; revisado por R): un T** de salida también (el asm escribe la palabra; el C, DP de ella como
            # puntero del host): para __CARDGetControlBlock(chan, CARDControl** pcard) y __CARDSeek(…, pcard)
            if ks2[ai] not in ('PK_PTR', 'PK_OUTP'):
                die(f'--outstub «{spec}»: el argumento {ai} de {nm} no es un puntero ({ks2[ai][3:]})')
            if sum(1 for x in ks2[:ai] if x not in ('PK_F32', 'PK_F64')) >= 8:
                die(f'--outstub «{spec}»: el argumento {ai} de {nm} va en la pila, no en r3-r10')
            val = sym_value(f[2], by_c, by_orig, f'--outstub «{spec}»')
            rest = f[3:]
            if not all(x.isdigit() for x in rest) or (len(rest) == 1 and int(rest[0]) == 1) or \
                    (len(rest) == 2 and int(rest[1]) >= int(rest[0])):
                die(f'--outstub «{spec}»: MOD/RES no válidos (decimal; RES de 0 a MOD-1)')
            if off and ks2[ai] == 'PK_OUTP':
                die(f'--outstub «{spec}»: ARG+OFF solo con un T* (no con un T**)')
            outstub.append(':'.join([str(k), str(ai) + (f'+{off:X}' if off else ''), f'{val:X}'] + rest))
            outargs.setdefault(k, set()).add(ai)
    fargs = fix_specs('--arg', a.arg, by_c, by_orig, names, tp[1])
    foutp = fix_specs('--outp', a.outp, by_c, by_orig, names, tp[1])   # T5.73
    g.append('const char* const pd_target_argnames[] = {' + ', '.join(f'"{n}"' for n in names) + ('' if names else '""') + '};')
    g.append('const uint32_t pd_follow[] = {' + ', '.join(f'0x{x:08X}u' for x in follows) + (',' if not follows else '') + '};')
    g.append(f'const int pd_nfollow = {len(follows)};')
    g.append('')

    def args_decl(ks, va):
        s = ', '.join(f'{CTYPE[k]} a{i}' for i, k in enumerate(ks)) or ('void' if not va else '')
        return s + (', ...' if va and ks else ('...' if va else ''))

    if a.mode in ('card', 'musyx'):   # T8.5; RKO (18/11/26 21:04) — T8.9 (A): también musyx (la salida de salCalcVolume a la pila)
        g.append('extern void* pd_card_raw[8];')
    for idx, (ad, u, (rk2, ks2, va2)) in enumerate(stubs):
        g.append(f'{CTYPE[rk2]} __wrap_{u}({args_decl(ks2, va2)}) {{')
        g.append(f'    uint64_t iv[{max(1, len(ks2))}]; double fv[{max(1, len(ks2))}]; int ni = 0, nf = 0;')
        g.append('    (void)iv; (void)fv; (void)ni; (void)nf;')
        for i, k in enumerate(ks2):
            if k in ('PK_F32', 'PK_F64'):
                g.append(f'    fv[nf++] = (double)a{i};')
            elif k in ('PK_PTR', 'PK_OUTP'):
                if a.mode in ('card', 'musyx') and i < 8:   # T8.5: el puntero tal cual (salida a la pila del host de los modos card y musyx)
                    g.append(f'    pd_card_raw[ni] = (void*)a{i};')
                g.append(f'    iv[ni++] = pd_c_ptr(a{i});')
            elif k == 'PK_SBV4':
                g.append(f'    iv[ni++] = __builtin_bswap32(a{i});')
            else:
                g.append(f'    iv[ni++] = (uint64_t)(int64_t)a{i};')
        g.append(f'    uint64_t r = pd_c_stub({idx}, iv, fv);')
        if vacmp and va2 and ks2 and (fmtargs[idx] >= 0 or vafix[idx]):   # T5.73: variádicos, antes de --outstub
            fa = f'(const void*)a{fmtargs[idx]}' if fmtargs[idx] >= 0 else '0'
            g.append(f'    {{ va_list ap; va_start(ap, a{len(ks2) - 1}); pd_c_stub_va({idx}, {fa}, &ap); va_end(ap); }}')
        for ai in sorted(outargs.get(idx, ())):   # T5.57: --outstub
            g.append(f'    pd_c_outstub{"_p" if ks2[ai] == "PK_OUTP" else ""}({idx}, {ai}, (void*)a{ai});')
        if rk2 == 'PK_VOID':
            g.append('    (void)r;')
        elif rk2 == 'PK_PTR':
            g.append('    return (void*)(uintptr_t)(uint32_t)r;')
        elif rk2 == 'PK_F32':
            g.append('    return pd_bits2f(r);')
        elif rk2 == 'PK_F64':
            g.append('    return pd_bits2d(r);')
        else:
            g.append(f'    return ({CTYPE[rk2]})r;')
        g.append('}')
    g.append('void* const pd_wrap_ptr[] = {' + ', '.join(f'(void*){("__wrap_" + u)}' for _, u, _ in stubs) + ('0' if not stubs else '') + '};')
    if a.va:   # T5.57: prototipo variádico con los fijos
        g.append(f'extern {CTYPE[rk]} {func}({", ".join(CTYPE[k] for k in ks[:nfixed]) or "void"}{", ..." if nfixed else "..."});')
    else:
        g.append(f'extern {CTYPE[rk]} {func}({", ".join(CTYPE[k] for k in ks) or "void"});')
    g.append('void pd_call_target(const uint64_t* iv, const double* fv, uint64_t* ret) {')
    g.append('    (void)iv; (void)fv;')
    call_args, ii, fi = [], 0, 0
    for i, k in enumerate(ks):
        if k == 'PK_OUTP':   # T5.73: pd_outp_init (PD_OUT_INIT salvo --outp)
            g.append(f'    void* o{i} = (void*)(uintptr_t)pd_outp_init[{i}];')
        if k == 'PK_F32':
            call_args.append(f'(float)fv[{fi}]'); fi += 1
        elif k == 'PK_F64':
            call_args.append(f'fv[{fi}]'); fi += 1
        elif k == 'PK_OUTP':
            call_args.append(f'&o{i}'); ii += 1
        elif k == 'PK_PTR' and i < len(FNP.get(func, [])) and FNP[func][i]:   # T8.4 (A; revisado por R)
            call_args.append(f'pd_c_fnarg((uint32_t)iv[{ii}])'); ii += 1
        elif k == 'PK_PTR':
            call_args.append(f'(void*)(uintptr_t)(uint32_t)iv[{ii}]'); ii += 1
        elif k == 'PK_SBV4':
            call_args.append(f'__builtin_bswap32((uint32_t)iv[{ii}])'); ii += 1
        else:
            call_args.append(f'({CTYPE[k]})iv[{ii}]'); ii += 1
    call = f'{func}({", ".join(call_args)})'
    if rk == 'PK_VOID':
        g.append(f'    {call}; *ret = 0;')
    elif rk == 'PK_PTR':
        g.append(f'    *ret = pd_c_ptr({call});')
    elif rk == 'PK_F32':
        g.append(f'    *ret = pd_f2bits({call});')
    elif rk == 'PK_F64':
        g.append(f'    *ret = pd_d2bits({call});')
    else:
        g.append(f'    *ret = (uint64_t)(int64_t){call};')
    for i, k in enumerate(ks):
        if k == 'PK_OUTP':
            g.append(f'    pd_outp_c[{i}] = o{i} == (void*)(uintptr_t)PD_OUT_INIT ? PD_OUT_INIT : pd_c_ptr(o{i});')
    g.append('}')
    if a.fifo:
        # T7.7: lo que escribe en gx_fifo, para la línea del principio (solo informativo: el gancho registra todo). Las
        # escrituras directas (gxfifo_T fuera de un shim) se cuentan en el fuente; GXPosition2f32/GXColor4u8 corren su C de
        # os/gx.c (antes, T5.57, se envolvían con --wrap)
        src_ = tu.read_text(encoding='utf-8', errors='replace')
        ndirect = len(re.findall(r'\bgxfifo_(?:u8|s8|u16|s16|u32|s32|f32)\s*\(', src_)) - \
            sum(1 for m in FIFO_SHIM.finditer(src_) if not m.group('body').startswith('('))
        gxw = [f'{fn_} (os/gx)' for fn_ in FIFO_GX if fn_ in und and fn_ not in snames]   # T7.8: os/gx/gx_geometry.c
        fifo_names = fifo_names + (['gxfifo_* directas'] if ndirect > 0 and 'gx_fifo' in und else []) + gxw
        if 'gx_fifo' not in und and not fifo_hooked and not gxw:
            warnings.append('--fifo: la TU no escribe en gx_fifo (ni shims *_fifo_*, ni gxfifo_* directas, ni '
                            'GXPosition2f32/GXColor4u8): en el C solo escribirían en la FIFO los callees que se ejecutan de verdad')
    (out / 'gen.c').write_text('\n'.join(g) + '\n', encoding='utf-8')

    exe = out / 'ppcdiff'
    wraps = [f'-Wl,--wrap={u}' for _, u, _ in stubs] + [f'-Wl,--wrap={x}' for x in sorted(INTERNAL)] + \
        [f'-Wl,--wrap={x}' for x in text_wraps]   # T5.73: + sprintf/vsprintf; T7.7: sin envoltorios de la FIFO
    cmd = (['gcc'] + CFLAGS + ['-Wall', '-Wno-unused-parameter', str(PD / 'harness.c'), str(PD / 'ppc_interp.c'),
                                str(out / 'gen.c'), str(tuo)] + hv_objs + ['-o', str(exe), '-no-pie', str(GEN / 'dolsyms.ld'),
                                '-rdynamic'] + wraps +
           [f'-L{PORT}', '-Wl,--allow-multiple-definition', '-Wl,--whole-archive', '-lscon4_game', '-Wl,--no-whole-archive',
            '-lscon4_os', '-Wl,--whole-archive', '-lscon4_gen', '-Wl,--no-whole-archive',
            '-lscon4_guest', '-lm'])
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode:
        die('no enlaza:\n' + r.stderr[-4000:])
    for w in warnings:
        print('aviso:', w, file=sys.stderr)
    cases = a.cases or (min((maxsub + 2) * 40, 4000) if is_vm and maxsub >= 0 else 300)
    # RKO (29/10/26 11:12) — T5.77 (P4): --version SG4JDA → la ISO de SCON4 (o la de G4NJDA + --dol build/SG4JDA/main.dol), los
    # rangos de la cueva (--cave) y un names.tsv con sus nombres; el arnés comprueba que el DOL cargado es el de SG4JDA
    iso, names_tsv, ver_args = ISO, GEN / 'names.tsv', []
    if a.version == 'SG4JDA':
        caves = cave_ranges()
        # la ISO de SCON4 o, si no está, su main.dol (el de la ISO extraído en orig/SG4JDA/sys o el de ninja) encima de la
        # ISO de G4NJDA; el arnés comprueba el sha1
        iso_sg4 = ROOT / 'orig' / 'SG4JDA' / 'SG4JDA.iso'
        dols = [p for p in (ROOT / 'orig' / 'SG4JDA' / 'sys' / 'main.dol', ROOT / 'build' / 'SG4JDA' / 'main.dol') if p.exists()]
        if os.environ.get('PPCDIFF_SG4_DOL'):   # para probar el camino del DOL aunque esté la ISO
            dols, iso_sg4 = [Path(os.environ['PPCDIFF_SG4_DOL']).resolve()], Path('/nonexistent')
        if iso_sg4.exists():
            iso = iso_sg4
        elif dols:
            ver_args += ['--dol', str(dols[0])]
        else:
            die(f'--version SG4JDA: no está {iso_sg4} ni orig/SG4JDA/sys/main.dol ni build/SG4JDA/main.dol '
                '(ninja con configure.py --version SG4JDA)')
        names_tsv = sg4_names(out, caves)
        ver_args += ['--version', 'SG4JDA'] + (['--cave', ','.join(f'{lo:X}:{hi:X}' for lo, hi in caves)] if caves else [])
        if cave_ret:
            ver_args += ['--cave-ret', f'{cave_ret:X}']
    run = [str(exe), str(iso), '--cases', str(cases), '--seed', a.seed, '--size', hex(size), '--maxfail',
           str(a.maxfail), '--names', str(names_tsv)] + ver_args
    if is_vm:
        run += ['--vm', '--maxsub', str(maxsub)]
        if a.sub:
            run += ['--sub', str(int(a.sub, 16))]   # los subopcodes se escriben en hexadecimal (15 = 0x15)
    if consts:
        run += ['--consts', ','.join(hex(c) for c in consts)]
    if a.mode == 'musyx':   # RKO (18/11/26 20:29) — T8.9 (A): los bancos, de la ISO al directorio de la ejecución
        bancos = list(MX_BANCOS)
        for s in a.mode_opt:
            if s.startswith('bancos='):
                bancos = [x for x in s[7:].split(',') if x]
        a.mode_opt = [s for s in a.mode_opt if not s.startswith('bancos=')]
        if not any(s.startswith('mxdir=') for s in a.mode_opt):
            sys.path.insert(0, str(ROOT / 'tools'))
            import fpk_ref
            mxd = out / 'mx'
            mxd.mkdir(exist_ok=True)
            with open(iso, 'rb') as fi:
                fst = {p.lower(): (o, n) for p, o, n in fpk_ref.fst_files(fi)}
                nb = 0
                for bk in bancos:
                    if bk.lower() not in fst:
                        die(f'--mode musyx: «{bk}» no está en el disco ({iso})')
                    o, n = fst[bk.lower()]
                    fi.seek(o)
                    pk = fi.read(n)
                    cnt, tab = struct.unpack_from('>II', pk, 4)
                    got = {}
                    for k in range(cnt):
                        nm, fo, cs, sz = struct.unpack_from('>16s4xIII', pk, tab + k * 32)
                        ext = nm.split(b'\0')[0].decode('latin1').rsplit('.', 1)[-1].lower()
                        if ext in ('pro', 'poo', 'sdi', 'sam') and ext not in got:
                            if ext == 'sam':
                                got[ext] = pk[fo:fo + min(cs, 0x4000)] if cs == sz else b''
                            else:
                                got[ext] = pk[fo:fo + cs] if cs == sz else fpk_ref.lzs(pk[fo:fo + cs], sz)
                    if not all(e in got for e in ('pro', 'poo', 'sdi')):
                        die(f'--mode musyx: «{bk}» no tiene un banco de MusyX (.pro/.poo/.sdi)')
                    got.setdefault('sam', b'')
                    for e in ('pro', 'poo', 'sdi', 'sam'):
                        (mxd / f'b{nb}.{e}').write_bytes(got[e])
                    nb += 1
            a.mode_opt.append(f'mxdir={mxd}')
    if a.mode == 'hvqm4' and not any(s.startswith('ref=') for s in a.mode_opt):   # RKO (23/11/26 06:48) — T8.20 (D)
        # RKO (23/11/26 10:35) — T8.21 (E): con --mode-opt audio, la referencia del audio
        a.mode_opt.append(f"ref={ROOT / 'build' / 'hvqm4_ref' / ('audio.tsv' if any(s == 'audio' or s.startswith('audio=') for s in a.mode_opt) else 'fotogramas.tsv')}")
    if a.mode:
        run += ['--mode', a.mode]
        if a.mode_args:
            run += ['--mode-args', a.mode_args]
        for s in a.mode_opt:   # T5.53
            run += ['--mode-opt', s]
    for s in retfix:
        run += ['--retfix', s]
    for s in outstub:   # T5.57
        run += ['--outstub', s]
    if a.fifo:
        run += ['--fifo', ','.join(fifo_names) or '-']
    if a.mmio:   # T7.9 (P3)
        run += ['--mmio', a.mmio]
    if a.first:
        run += ['--first', str(a.first)]
    if a.dump >= 0:
        run += ['--dump', str(a.dump)]
    if a.strict_nan:
        run.append('--strict-nan')
    if a.hard_floats:
        run.append('--hard-floats')
    if a.logs:
        run.append('--logs')
    if text_info:   # T5.73: la TU llama a sprintf/vsprintf: se dice al empezar que su texto se compara
        run.append('--textinfo')
    if a.cmp_fail:   # T5.73
        run.append('--cmp-fail')
    for s in pokes:
        run += ['--poke', s]
    for s in fargs:
        run += ['--arg', s]
    for s in foutp:   # T5.73
        run += ['--outp', s]
    if a.no_bss:
        run.append('--no-bss')
    if a.strict_dp:
        run.append('--strict-dp')
    if a.alias:
        run.append('--alias')
    if a.v:
        run.append('-v')
    rc = subprocess.run(run).returncode
    for w in late:   # T5.72: lo que invalida la comparación, otra vez tras el resumen
        print('aviso (repetido):', w, file=sys.stderr)
    if not a.keep:
        import shutil
        shutil.rmtree(out, ignore_errors=True)
    return rc


if __name__ == '__main__':
    sys.exit(main())
