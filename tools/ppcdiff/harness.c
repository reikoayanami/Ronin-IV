/* RKO (30/09/26 21:09) — T5.44b: arnés de validación diferencial asm ↔ C del port (tools/ppcdiff). Por cada caso:
 * memoria de consola = DOL cargado + .bss y zona de pruebas rellenas con palabras «punteriles» deterministas; se
 * ejecuta el asm ORIGINAL de la función con el intérprete Gekko (ppc_interp.c) y, sobre la misma memoria inicial, su
 * C del port; se comparan el retorno, la secuencia de llamadas a los callees sustituidos (stubs deterministas en los
 * dos lados: envoltorios --wrap en C, gancho del intérprete en el asm), los stubs UNIMPL alcanzados y TODA la MEM1
 * escrita (salvo la pila del intérprete). Uso: lo compila y lanza tools/ppcdiff.py.
 * RKO (02/10/26 16:02) — T5.47: modos dirigidos (--mode chr|fobj|lobj|gobj, sección «modos dirigidos»): estructuras
 * coherentes en la zona de pruebas, sus punteros en los argumentos y callbacks sintéticos que se registran en los dos
 * lados. Sin --mode, los casos son los mismos que antes (misma semilla → mismos casos).
 * RKO (03/10/26 17:03) — T5.51: modo dyn (estado de hueso de modeldyn) y --poke/--arg (memoria y argumentos fijos por
 * caso), de los arneses privados de T5.50. Tampoco cambian los casos sin las opciones. */
/* RKO (04/10/26 08:54) — T5.53: fase de herramientas aplazada de T5.52 (tools/ppcdiff/pendiente/): más de 8 argumentos
 * float o enteros (pila del llamador en orden de parámetros, f32 en 4 B), MAXFIX 512, --retfix (retorno fijo de un
 * stub), el «zero» de e_log a 0 tras fill_bss, --strict-nan, --hard-floats (floats de mantisa completa), --logs y los
 * modos team, col, bytecode, vmchr (grupos de la VM), gen y ptcl. Sin opciones nuevas, los casos no cambian. */
/* RKO (09/10/26 20:13) — T5.57: fase de herramientas de los arneses privados de T5.54 y T5.55: --fifo (registro de la FIFO
 * de GX en los dos lados), --outstub (un stub escribe una palabra en su argumento de salida), los modos disp, dsub y anim
 * (con el callback cb4), CR6 en las llamadas variádicas con floats (--va de ppcdiff.py), --first, --dump y --logs en
 * todo caso DISTINTO. __save_gpr/__restore_gpr y __va_arg se siguen en el asm (ppcdiff.py). Sin opciones nuevas, nada
 * cambia. */
/* RKO (10/10/26 16:14) — T5.60: __wrap_gfn_host_of (--stub de funciones llamadas por GFNCALL; arreglo de T5.59, eftvm). */
/* RKO (22/10/26 10:51) — T5.73: argumentos variádicos de los stubs (con formato de printf: los tipos salen del formato con las reglas de
 * parse_format de MSL; o con --vastub) y texto de sprintf/vsprintf (el asm los ejecuta aparte con un ppc_run anidado y el
 * C pasa por los envoltorios de msl_sprintf/msl_vsprintf y de los del host): sección «argumentos variádicos y texto».
 * Con --no-va-cmp (pd_vacmp = 0), nada cambia. */
#define _GNU_SOURCE
/* structs de los modos dirigidos (T5.47); game/sdk.h declara strchr…: antes que <string.h>, que la hace macro */
#include "game/chr.h"
#include "game/gobj.h"
#include "game/model.h"
#include "sysdolphin/fobj.h"
#include "sysdolphin/lobj.h"
#include "sysdolphin/mobj.h"
#include <math.h>
#include <setjmp.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include <errno.h>
#include <sys/stat.h>
#include <fcntl.h>   /* RKO (23/11/26 06:47) — T8.20 (D): modo hvqm4 (open de la ISO) */

#include "boot.h"
#include "game/seq.h"
#include "guest/gxfifo.h"   /* RKO (23/10/26 20:03) — T7.7: --fifo pone la FIFO del port (gx_fifo) en modo gancho */
#include "guestfn.h"
#include "guestmem.h"
#include "pd_rt.h"
#include "ppc_interp.h"
void sha1_hex(const void* data, size_t len, char out[41]);   /* RKO (23/11/26 06:47) — T8.20 (D): port/src/sha1.c (libscon4_guest) */

/* ---- mapa de memoria de las pruebas (libre tras boot_from_iso: la arena empieza en 0x8028C580) ---- */
#define MEM_LO  0x80000000u
#define MEM_SZ  0x01800000u
#define SCR_LO  0x80A00000u   /* bloques de datos de prueba */
#define SCR_HI  0x80E00000u
#define STK_LO  0x80E00000u   /* pila del intérprete (no se compara) */
#define STK_HI  0x80F00000u
#define RET_LO  0x80F00000u   /* bloques que devuelven los stubs de puntero */
#define RET_HI  0x81000000u
#define VM_SEQ  0x80A00000u   /* fijo de la VM: _SEQ_T, registros, pila y script */
#define VM_REG  0x80A00100u   /* 3 SREG_T: global, hilo 1 (el que ejecuta), hilo 2 */
#define VM_STK  0x80A01000u   /* pila del hilo: ST_SP apunta a la mitad */
#define VM_PC   0x80A02000u   /* palabras del script */
#define VM_SCR  0x80A10000u   /* base del script (r[SG_SEQ + 8] del hilo 0) */
#define OUT_A   0x80E00100u   /* palabras de salida de los argumentos T** en el asm (en la pila: no se comparan) */
#define SBV_A   0x80E00200u   /* copias de los structs por valor (GXColor) que el asm recibe por puntero */

/* ---- opciones ---- */
static int opt_cases = 300, opt_maxfail = 3, opt_verbose = 0, opt_vm = 0, opt_maxsub = -1, opt_bss = 1, opt_sub = -1;
static uint64_t opt_seed = 1;
static uint32_t opt_size = 0;
static const char* opt_names = NULL;
/* RKO (29/10/26 11:08) — T5.77 (P4): --version SG4JDA (ppcdiff.py --version SG4JDA). El DOL de SCON4 lo carga boot_from_iso
 * desde su ISO (o --dol, encima del de G4NJDA), y dol_load_buf pone gmem_scon4 = 1 por el sha1: así el asm es el de SG4JDA y el
 * C del port toma las ramas SCON4(). --version solo comprueba que es así y lo dice al empezar. --cave LO:HI[,LO:HI…]: rangos de
 * la cueva EXI2 de SCON4 (docs/scon4/inventory.csv, clase «cueva»), donde la tabla de funciones del port (generada de G4NJDA)
 * tiene funciones que en SG4JDA ya no existen (EXI2_Init, Hu_IsStub, DBWrite…): un salto a esos rangos se interpreta siempre
 * (los `b` de los ganchos C2 y sus ramas locales), en vez de tomarse por un stub UNIMPL que devuelve 0. Sin las opciones, nada
 * cambia. */
static int opt_sg4 = 0;
static const char* opt_dol = NULL;
#define MAXCAVE 8
static uint32_t cave_lo[MAXCAVE], cave_hi[MAXCAVE];
static int ncave = 0;
/* --cave-ret ADDR: un bloque C2 de la cueva probado como función (ppcdiff.py scon4_c2_… --version SG4JDA) acaba con un `b` a
 * la función enganchada (main+0x10C…); ese salto vuelve al arnés como un blr. */
static uint32_t cave_ret = 0;
static int in_cave(uint32_t a) {
    for (int i = 0; i < ncave; i++)
        if (a >= cave_lo[i] && a < cave_hi[i]) return 1;
    return 0;
}
/* constantes con las que compara el asm de la función (cmpwi/cmplwi, bits de rlwinm.): semillas de las entradas */
static uint32_t consts[256];
static int nconsts;

/* ---- aleatorio determinista ---- */
static uint64_t rng_s;
static uint64_t rnd(void) {
    uint64_t z = (rng_s += 0x9E3779B97F4A7C15ull);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    return z ^ (z >> 31);
}
static uint32_t rd32(uint32_t a) { return __builtin_bswap32(*(uint32_t*)gmem_host(a)); }
static void wr32(uint32_t a, uint32_t v) { *(uint32_t*)gmem_host(a) = __builtin_bswap32(v); }
static uint32_t fbits(float f) { return (uint32_t)pd_f2bits(f); }

/* RKO (04/10/26 08:54) — T5.53: --hard-floats. Los floats de las entradas son triviales (0, 1, 0.5, 2…): no distinguen
 * fmadds de fmuls+fadds, frsp de más o de menos, ni el número de pasos de Newton. Con la opción, la mitad de los floats
 * que se generan (palabras «punteriles», argumentos, retornos de stubs y floats de los modos) llevan la mantisa completa
 * (23 bits aleatorios, exponente de 2^-8 a 2^8, signo aleatorio). Sin la opción no se consume azar extra. Los bits salen
 * de una palabra aleatoria ya tirada (r) o de una tirada extra solo con la opción. */
static int opt_hard = 0;
static float hard_f(uint64_t r) {
    uint32_t man = (uint32_t)(r >> 11) & 0x7FFFFFu, ex = 119u + (uint32_t)((r >> 34) % 17u), sg = (uint32_t)(r >> 51) & 1u;
    return pd_bits2f(sg << 31 | ex << 23 | man | 1u);   /* | 1: nunca una potencia de 2 exacta */
}

static uint32_t pconst(void) {
    uint64_t r = rnd();
    uint32_t c = consts[r % nconsts];
    switch ((r >> 16) % 4) {
    case 0: return c + 1;
    case 1: return c - 1;
    default: return c;
    }
}
/* palabra «punteril»: enteros pequeños, punteros a la zona de pruebas, floats sencillos, algo de ruido */
static uint32_t pword(void) {
    static const float F[] = {0.0f, 1.0f, 0.5f, 2.0f, -1.0f, 100.0f, 0.1f, 3.0f};
    uint64_t r = rnd();
    if (nconsts && r % 16 == 0) return pconst();
    switch (r % 32) {
    case 0: case 1: case 2: case 3: case 4: case 5: return (uint32_t)(r >> 8) % 8;
    case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18:
    case 19: return SCR_LO + (((uint32_t)(r >> 8) % (SCR_HI - SCR_LO - 0x400)) & ~7u);
    case 20: case 21: case 22: case 23:
        if (opt_hard && (r >> 60 & 1)) return fbits(hard_f(r));   /* T5.53: --hard-floats */
        return fbits(F[(r >> 8) % 8]);
    case 24: return 0xFFFFFFFFu;
    case 25: case 26: return (uint32_t)(r >> 8) & 0xFFFF;
    case 27: return (uint32_t)(r >> 32);
    default: return 0;
    }
}
static void fill_words(uint32_t lo, uint32_t hi) {
    for (uint32_t a = lo; a < hi; a += 4) wr32(a, pword());
}

/* ---- registro de sucesos ---- */
/* RKO (22/10/26 10:51) — T5.73: EV_TEXT = sprintf/vsprintf ejecutado (idx 0/1, v[0] = lo que devolvió, y su texto); y en un EV_STUB variádico,
 * los variádicos (xk = XK_VA: valores en Log.va y el texto con el sprintf de MSL del port en Log.tx; XK_UNTRUSTED: el
 * formato no es un literal del DOL ni del port, y no se leen) */
enum { EV_STUB = 1, EV_UNIMPL, EV_SEQUNIMPL, EV_CB, EV_TEXT };
enum { XK_NONE = 0, XK_VA, XK_UNTRUSTED, XK_TEXT };
enum { VK_I32 = 1, VK_I64, VK_F64, VK_PTR, VK_STR, VK_STRP };   /* VK_STR: v = FNV de la cadena; VK_STRP: ilegible, puntero */
typedef struct VaVal {
    uint8_t k;
    uint64_t v;
} VaVal;
typedef struct Ev {
    int kind, idx, n;
    uint32_t addr;
    uint64_t v[PD_MAXARGS];
    uint8_t xk;            /* T5.73 */
    int va0, nva;          /* variádicos en Log.va */
    int tx0, ntx;          /* texto que se enseña (los TX_SHOW primeros bytes) en Log.tx */
    uint32_t txlen;        /* longitud del texto entero */
    uint64_t txh, fmth;    /* FNV-1a del texto entero y del formato */
} Ev;
#define MAXEV 4096
#define VA_MAX 16384
#define TX_MAX (1 << 20)
#define TX_SHOW 400
typedef struct Log {
    Ev ev[MAXEV];
    int n, overflow;
    VaVal va[VA_MAX];      /* T5.73 */
    int nva;
    char tx[TX_MAX];
    int ntx;
} Log;
static Log logA, logC, *cur;
static int callno;
static uint32_t ret_next;
static uint64_t case_seed;

static Ev* ev_add(int kind, int idx, uint32_t addr, int n, const uint64_t* v) {
    if (cur->n >= MAXEV) {
        cur->overflow = 1;
        return NULL;
    }
    Ev* e = &cur->ev[cur->n++];
    e->kind = kind;
    e->idx = idx;
    e->addr = addr;
    e->n = n;
    for (int i = 0; i < n; i++) e->v[i] = v[i];
    e->xk = XK_NONE;   /* T5.73 */
    e->va0 = e->nva = e->tx0 = e->ntx = 0;
    e->txlen = 0;
    e->txh = e->fmth = 0;
    return e;
}

/* ---- RKO (09/10/26 20:13) — T5.57: --fifo, registro de la FIFO de GX (de la copia privada de psdisp de T5.55) ----
 * Sin la opción, las escrituras del asm en 0xCC008000 se descartan (T5.48) y el C del port escribe en shims nulos. Con
 * ella, cada lado guarda sus escrituras por orden (valor en los bits bajos y tamaño 1, 2 o 4; las de 8 B del asm, dos de
 * 4 B): el asm por el gancho del intérprete (ppc_fifo_hook) y el C por pd_fifo_put, al que ppcdiff.py engancha los
 * shims de FIFO de la TU (*_fifo_u8/u16/u32/s8/s16/s32/f32 con cuerpo «(void)v;») y GXPosition2f32/GXColor4u8. Después
 * se comparan: mismo número, mismo tamaño y mismo valor (en 4 B, dos NaN casan como en la memoria, --strict-nan
 * incluido). Va aparte de la memoria (la copia privada lo escribía en MEM1, 0x81780000)
 * RKO (23/10/26 20:03) — T7.7: el C del port escribe en el escritor común (guest/gxfifo.h): shims «gxfifo_T(v);», escrituras
 * directas y GXPosition2f32/GXColor4u8 de os/gx.c (desde T7.8, todo os/gx.c). Con --fifo, main pone gx_fifo en modo gancho
 * con pd_fifo_put, así que el C llega aquí sin reescribir nada; sin --fifo, gx_fifo sigue en GXFIFO_DESCARTAR (solo cuenta)
 * y nada cambia. pd_fifo_put solo registra dentro de run_asm/run_c (fifo_cur): lo que el C escriba fuera, al montar el caso
 * o en los modos dirigidos, no cuenta.
 * RKO (23/10/26 20:09) — T7.7: gxfifo_modo, débil: el arnés enlaza también con una build del port de antes de T7.7 (sin
 * port/src/os/gxfifo.c; p. ej. el humo de check.sh [7] mientras no se recompila build/port-linux-gcc). Entonces nadie escribe
 * en gx_fifo y el gancho sobra. Con una build de T7.7, los shims de libscon4_game.a (--whole-archive) piden gx_fifo, eso trae
 * gxfifo.c.o (donde están gx_fifo y gxfifo_modo) y la referencia se resuelve */
extern void gxfifo_modo(int modo, GxFifoGancho gancho) __attribute__((weak));
static int opt_fifo = 0;
#define FIFO_MAX 0x40000
typedef struct FifoLog {
    uint32_t v[FIFO_MAX];
    uint8_t n[FIFO_MAX];
    int cnt;
} FifoLog;
static FifoLog fifoA, fifoC, *fifo_cur;
/* RKO (24/10/26 17:39) — T7.9 (P3): --mmio descartar|registrar, los registros de hardware 0xCC000000-0xCC00FFFF fuera de la FIFO.
 * Sin la opción, nada cambia (el intérprete da PPC_FAULT ahí, como siempre). Con cualquiera de los dos modos, el intérprete
 * acepta esas lecturas y escrituras (ppc_mmio_modo = 1; lo escrito se relee de ppc_mmio_mem, que se pone a 0 en cada caso).
 * Con «registrar», además, cada escritura del asm (ppc_mmio_hook) y del C se anota por orden (dirección, n y valor) y se
 * comparan como la FIFO. El C del port escribe en MMIO por gxi_mmio_w16/w32 (port/src/os/gx/gx_interno.h; desde T7.9): el
 * gancho gxi_mmio_gancho y la copia gxi_mmio de los registros son débiles aquí, para enlazar con TU que no las usan o con
 * builds de antes de T7.9 (entonces el C no anota nada). Si el C no anota nada y el asm sí, no es DISTINTO: el resumen dice
 * «solo el asm escribe MMIO: N».
 * RKO (24/10/26 18:41) — T7.9 (R): eso, solo sin modelo de MMIO en el C (gxi_mmio_gancho sin enlazar); con él, es DISTINTO. */
extern void (*gxi_mmio_gancho)(uint32_t dir, uint32_t v, uint32_t n) __attribute__((weak));
extern uint8_t gxi_mmio[] __attribute__((weak));
static int opt_mmio = 0;   /* 0 sin la opción, 1 descartar, 2 registrar */
#define MMIO_MAX 0x10000
typedef struct MmioLog {
    int cnt;
    uint32_t a[MMIO_MAX], v[MMIO_MAX];
    uint8_t n[MMIO_MAX];
} MmioLog;
static MmioLog mmioA, mmioC, *mmio_cur;
static int mmio_solo_asm_casos, mmio_solo_asm_escr, mmio_iguales_casos;
static uint32_t mmio_solo_asm_dir[8];
static int mmio_solo_asm_ndir;
static void pd_mmio_put(uint32_t a, uint32_t v, uint32_t n) {
    if (opt_mmio != 2 || !mmio_cur) return;
    if (mmio_cur->cnt < MMIO_MAX) {
        mmio_cur->a[mmio_cur->cnt] = a;
        mmio_cur->v[mmio_cur->cnt] = n == 4 ? v : v & (n == 1 ? 0xFFu : 0xFFFFu);
        mmio_cur->n[mmio_cur->cnt] = (uint8_t)n;
    }
    mmio_cur->cnt++;
}
void pd_fifo_put(uint32_t v, uint32_t n) {
    if (!opt_fifo || !fifo_cur) return;
    if (fifo_cur->cnt < FIFO_MAX) {
        fifo_cur->v[fifo_cur->cnt] = n == 4 ? v : v & (n == 1 ? 0xFFu : 0xFFFFu);
        fifo_cur->n[fifo_cur->cnt] = (uint8_t)n;
    }
    fifo_cur->cnt++;
}

/* normalización de un argumento a su valor «de consola» según su clase */
static uint64_t norm(int k, uint64_t v) {
    switch (k) {
    case PK_I32: case PK_U32: return (uint32_t)v;
    case PK_I16: return (uint32_t)(int32_t)(int16_t)v;
    case PK_U16: return (uint16_t)v;
    case PK_I8: return (uint32_t)(int32_t)(int8_t)v;
    case PK_U8: return (uint8_t)v;
    case PK_PTR: case PK_OUTP: {
        uint32_t p = (uint32_t)v;
        if (p >= STK_LO && p < STK_HI) return PD_HOSTPTR;
        return p;
    }
    case PK_F32: case PK_SBV4: return (uint32_t)v;
    default: return v;
    }
}
static int is_nan32(uint32_t b) { return (b & 0x7F800000u) == 0x7F800000u && (b & 0x7FFFFFu); }
static int is_nan64(uint64_t b) { return (b & 0x7FF0000000000000ull) == 0x7FF0000000000000ull && (b & 0xFFFFFFFFFFFFFull); }
/* RKO (14/10/26 19:47) — T5.64 (diagnostico): con --strict-nan, los floats de los argumentos de los stubs y callbacks y el
 * retorno float casan con la misma regla que la memoria (nan_same): dos NaN solo si difieren como mucho en el signo y en
 * el bit de NaN silencioso (0x80400000; en doble, 0x8008000000000000). Antes cualquier NaN casaba con cualquier otro y
 * se escapaba el NaN de frA (operandos conmutados en fadds/fmadds) de lo que se pasaba a un stub. Sin la opción, igual */
static int opt_strict_nan;   /* --strict-nan: se define con las opciones de la comparación */
static int same_val(int k, uint64_t a, uint64_t b) {
    if (a == b) return 1;
    if ((k == PK_PTR || k == PK_OUTP) && (a == PD_HOSTDATA || b == PD_HOSTDATA)) return 1;
    if (k == PK_F32) {
        if (!is_nan32((uint32_t)a) || !is_nan32((uint32_t)b)) return 0;
        return !opt_strict_nan || (((uint32_t)a ^ (uint32_t)b) & ~0x80400000u) == 0;
    }
    if (k == PK_F64) {
        if (!is_nan64(a) || !is_nan64(b)) return 0;
        return !opt_strict_nan || ((a ^ b) & ~0x8008000000000000ull) == 0;
    }
    return 0;
}

/* retorno determinista de la llamada n.º callno a un stub */
static uint64_t ret_value(int kind) {
    uint64_t save = rng_s;
    rng_s = case_seed ^ (0xA24BAED4963EE407ull * (uint64_t)(callno + 1));
    uint64_t v = 0, r = rnd();
    static const int I[] = {0, 1, 2, 3, -1, 0x10, 0, 1};
    static const float F[] = {0.0f, 1.0f, 0.5f, -1.0f, 2.0f, 100.0f, 0.25f, 10.0f};
    switch (kind) {
    case PK_PTR:
        if (r % 8 == 0) {
            v = 0;
        } else if (ret_next + 0x200 <= RET_HI) {
            v = ret_next;
            fill_words(ret_next, ret_next + 0x200);
            ret_next += 0x200;
        }
        break;
    case PK_F32: v = pd_f2bits(opt_hard && (r >> 60 & 1) ? hard_f(r) : F[r % 8]); break;   /* T5.53: --hard-floats */
    case PK_F64: v = pd_d2bits((double)(opt_hard && (r >> 60 & 1) ? hard_f(r) : F[r % 8])); break;
    case PK_VOID: v = 0; break;
    default: v = norm(kind, (r % 16 < 12) ? (uint64_t)(uint32_t)I[r % 8] : (r >> 16)); break;
    }
    rng_s = save;
    callno++;
    return v;
}

/* ==== RKO (04/10/26 08:54) — T5.53: --retfix NOMBRE:VAL[:MOD[:RES]] (PD_RETFIX del arnés privado de T5.52, cam) ====
 * Fija el retorno de un stub en los dos lados: entero/puntero tal cual (recortado a su tipo), float como bits (f32 o, en
 * un retorno double, f64). MOD/RES como en --poke (por número de caso). ppcdiff.py traduce NOMBRE al índice del stub. Se
 * aplica después de ret_value, que sigue tirando su azar privado y contando la llamada: el resto del caso no cambia. */
typedef struct RetFix {
    int idx;
    uint64_t val;
    uint32_t mod;
    int res;
} RetFix;
#define MAXRETFIX 64
static RetFix retfix[MAXRETFIX];
static int nretfix, cur_cs;
static int fixmod_on(uint32_t mod, int res, int cs) {
    if (!mod) return 1;
    return res < 0 ? cs % (int)mod != 0 : cs % (int)mod == res;
}

/* ---- T5.53: modo bytecode (t551_bytecode_harness.diff): HSD_SListPrepend/Remove hacen de pila de verdad (nodo de 8 B:
 * next, data) en los dos lados, para que HSD_ByteCodeEval se pueda seguir con su pila coherente ---- */
static int bc_on;                 /* --mode bytecode */
static int bc_idx_prepend = -2, bc_idx_remove = -2;
static uint32_t bc_node_lo, bc_node_next;
static int bc_stack_ret(int idx, uint32_t a0, uint32_t a1, uint64_t* out) {
    if (!bc_on) return 0;
    if (bc_idx_prepend == -2) {
        bc_idx_prepend = bc_idx_remove = -1;
        for (int i = 0; i < pd_ncallees; i++) {
            if (!strcmp(pd_callees[i].name, "HSD_SListPrepend")) bc_idx_prepend = i;
            if (!strcmp(pd_callees[i].name, "HSD_SListRemove")) bc_idx_remove = i;
        }
    }
    if (idx == bc_idx_prepend) {
        uint32_t node = bc_node_next;
        bc_node_next += 8;
        wr32(node, a0);
        wr32(node + 4, a1);
        *out = node;
        return 1;
    }
    if (idx == bc_idx_remove) {
        *out = (a0 && GMEM_IN_WINDOW(a0)) ? rd32(a0) : 0;
        return 1;
    }
    return 0;
}

/* RKO (16/11/26 14:49) — T8.5 (A): modo card (resultados guionizados de los stubs CARD* y su salida; ver «modo card» más abajo) */
static int card_on;
static uint64_t card_ret(int idx, uint64_t r);
static void card_out(int idx, uint64_t r, const uint32_t* p, int np, void* const* raw);
void* pd_card_raw[8];   /* T8.5: los punteros tal cual del envoltorio del stub (ppcdiff.py solo con --mode card): salida a la pila del host */
/* RKO (18/11/26 20:31) — T8.9 (A): modo musyx (stubs con resultado real: sndBSearch, hwTransAddr; ver «modo musyx» más abajo) */
static int mx_on;
static uint64_t mx_stub(int idx, uint64_t r, const uint32_t* a, int n, void* const* raw);
static void mx_reset(void);
static int mx_idx_vol = -1, mx_kvol;   /* salCalcVolume y sus llamadas en este lado */
static int mx_idx_arq = -1;   /* ARQPostRequest: el callback se llama en los dos lados (C: aquí; asm: ppc_run anidado en el gancho) */

/* retorno de la llamada a un stub: el modo bytecode, el determinista, el guion del modo card (T8.5) y los fijos de --retfix */
static uint64_t stub_ret(int idx, uint32_t a0, uint32_t a1, int* bc) {
    uint64_t r;
    *bc = bc_stack_ret(idx, a0, a1, &r);
    if (*bc) return r;
    r = ret_value(pd_callees[idx].ret);
    if (card_on) r = card_ret(idx, r);   /* T8.5: no consume azar (ret_value ya contó la llamada) */
    for (int k = 0; k < nretfix; k++)
        if (retfix[k].idx == idx && fixmod_on(retfix[k].mod, retfix[k].res, cur_cs)) r = norm(pd_callees[idx].ret, retfix[k].val);
    return r;
}

/* ==== RKO (09/10/26 20:13) — T5.57: --outstub NOMBRE:ARG:VAL[:MOD[:RES]] (PDX_OUTSTUB del arnés privado de vm26, T5.54) ====
 * Tras la llamada a un stub, la palabra VAL se escribe en *ARG (el argumento ARG del stub, un puntero de salida: un T* que
 * el callee rellenaría; no un T**, que en el port guarda un puntero del host de 8 B), igual en los dos lados. Sin esto el T* de salida conserva lo que hubiera (en C, a menudo un 0
 * local) y no se cubren las ramas que dependen de él (fn_8010CA24 y su «out» en fn_800BC8A8). MOD/RES como en --poke;
 * si varias valen en un caso, gana la última; si ninguna, no se escribe. Solo se escribe en la pila (del host en C, del
 * intérprete en el asm) o en la ventana de la consola: un puntero basura no se toca en ninguno de los dos lados.
 * ppcdiff.py traduce NOMBRE al índice del stub, comprueba que ARG es un puntero y genera la llamada a pd_c_outstub en su
 * envoltorio. No consume azar. */
typedef struct OutFix {
    int idx, arg, gpr;   /* stub, argumento (posición) y su registro de enteros (r3 + gpr) en el asm */
    uint32_t val, mod;
    int res;
    uint32_t off;        /* RKO (23/11/26 13:48) — T8.22 (D): ARG+OFF, la palabra va en *ARG + off (0 = lo de antes) */
} OutFix;
#define MAXOUTFIX 64
static OutFix outfix[MAXOUTFIX];
static int noutfix;
static int outfix_val(int idx, int arg, uint32_t* v) {
    int hit = 0;
    for (int k = 0; k < noutfix; k++)
        if (outfix[k].idx == idx && outfix[k].arg == arg && !outfix[k].off && fixmod_on(outfix[k].mod, outfix[k].res, cur_cs)) {
            *v = outfix[k].val;   /* T8.22 (D): solo las de desplazamiento 0 (las otras, en asm_outstub/pd_c_outstub) */
            hit = 1;
        }
    return hit;
}
void pd_c_outstub(int idx, int arg, void* p) {
    /* RKO (23/11/26 13:48) — T8.22 (D): cada entrada con su desplazamiento, en orden (si varias valen con el mismo, gana la última, como
     * antes con outfix_val) */
    if (!p) return;
    for (int k = 0; k < noutfix; k++) {
        uintptr_t a = (uintptr_t)p + outfix[k].off;   /* > 4 GB: la pila del host (un 1 basura no es la marca PD_HOSTPTR) */
        uint32_t v;
        if (outfix[k].idx != idx || outfix[k].arg != arg || !fixmod_on(outfix[k].mod, outfix[k].res, cur_cs)) continue;
        if (!(a >> 32) && !(GMEM_IN_WINDOW((uint32_t)a) && GMEM_IN_WINDOW((uint32_t)a + 3))) continue;
        v = __builtin_bswap32(outfix[k].val);
        memcpy((void*)a, &v, 4);
    }
}
/* RKO (15/11/26 14:36) — T8.4 (A; revisado por R): un argumento puntero a función de la función bajo prueba: si es la dirección de una
 * función del DOL, el C recibe la función del host (la del port o el envoltorio de un callee sustituido); si no, el valor tal cual */
void* pd_c_fnarg(uint32_t v) {
    if (v && gfn_by_guest(v)) {
        void* h = gfn_host_of(v);
        if (h) return h;
    }
    return (void*)(uintptr_t)v;
}
/* RKO (15/11/26 14:32) — T8.4 (A; revisado por R): un T** de salida: en el C, el puntero del host de la palabra VAL (DP; 0 = NULL) */
void pd_c_outstub_p(int idx, int arg, void* p) {
    uint32_t v;
    if (!p || !outfix_val(idx, arg, &v)) return;
    *(void**)p = v ? gmem_host(v) : NULL;
}
static void asm_outstub(const PpcCpu* c, int idx) {
    for (int k = 0; k < noutfix; k++) {
        uint32_t v, p;
        if (outfix[k].off) {   /* RKO (23/11/26 13:48) — T8.22 (D): ARG+OFF, la entrada con su valor (en orden, como en el C) */
            if (outfix[k].idx != idx || !fixmod_on(outfix[k].mod, outfix[k].res, cur_cs)) continue;
            p = c->r[3 + outfix[k].gpr];
            if (p && GMEM_IN_WINDOW(p) && GMEM_IN_WINDOW(p + outfix[k].off + 3)) wr32(p + outfix[k].off, outfix[k].val);
            continue;
        }
        if (outfix[k].idx != idx || !outfix_val(idx, outfix[k].arg, &v)) continue;
        p = c->r[3 + outfix[k].gpr];
        if (p && GMEM_IN_WINDOW(p) && GMEM_IN_WINDOW(p + 3)) wr32(p, v);
    }
}

/* ---- lado C ---- */
static sigjmp_buf c_jb;
static volatile int in_c;
static volatile int c_sig;
static void* volatile c_faddr;

uint32_t pd_outp_c[PD_MAXARGS];
extern char __executable_start[], _end[];
uint32_t pd_c_ptr(const void* p) {
    uintptr_t a = (uintptr_t)p;
    if (a == 0) return 0;
    if (GMEM_IN_WINDOW(a)) return (uint32_t)a;
    if (a >> 32) return PD_HOSTPTR;                                      /* pila / mmap del host */
    /* T5.53 (modo bytecode): la pila de HSD_ByteCodeEval pasa palabras crudas como «puntero» (0x00400000…) */
    if (bc_on) return (uint32_t)a;
    /* RKO (15/11/26 14:30) — T8.4 (A; revisado por R): un puntero a una función del DOL (la del port, o el envoltorio de un callee sustituido)
     * se compara por su dirección del DOL, como la pasa el asm (antes, HOSTDATA o el número crudo: «distintos solo por la
     * representación del puntero a función», aram.c en T8.1). Lo que no es función del DOL sigue igual. */
    if (a >= (uintptr_t)__executable_start && a < (uintptr_t)_end) {
        for (int i = 0; i < pd_ncallees; i++)
            if (pd_wrap_ptr[i] == p) return pd_callees[i].addr;
        const GuestFn* f = gfn_by_host(p);
        if (f) return f->addr;
    }
    if (a >= (uintptr_t)__executable_start && a < (uintptr_t)sbrk(0)) return PD_HOSTDATA;   /* imagen + heap */
    return (uint32_t)a;   /* dirección de consola fuera de la ventana (operando basura): igual que el asm */
}

static Ev* c_last_ev;   /* T5.73: el suceso del último stub del C */
uint64_t pd_c_stub(int idx, const uint64_t* iv, const double* fv) {
    const PdCallee* c = &pd_callees[idx];
    uint64_t v[PD_MAXARGS];
    int ii = 0, fi = 0;
    for (int i = 0; i < c->nargs; i++) {
        int k = c->kind[i];
        if (k == PK_F32) v[i] = pd_f2bits((float)fv[fi++]);
        else if (k == PK_F64) v[i] = pd_d2bits(fv[fi++]);
        else v[i] = norm(k, iv[ii++]);
    }
    c_last_ev = ev_add(EV_STUB, idx, c->addr, c->nargs, v);   /* T5.73: pd_c_stub_va le añade los variádicos */
    int bc;   /* T5.53: --retfix y modo bytecode */
    uint64_t r = stub_ret(idx, ii > 0 ? (uint32_t)iv[0] : 0, ii > 1 ? (uint32_t)iv[1] : 0, &bc);
    if (card_on) {   /* RKO (16/11/26 14:49) — T8.5 (A): modo card: la salida del stub (punteros de consola; la pila del host es PD_HOSTPTR) */
        uint32_t pa[8] = {0};
        for (int k = 0; k < ii && k < 8; k++) pa[k] = (uint32_t)iv[k];
        card_out(idx, r, pa, ii < 8 ? ii : 8, pd_card_raw);
    }
    if (mx_on) {   /* RKO (18/11/26 20:31) — T8.9 (A): modo musyx */
        uint32_t pa[8] = {0};
        for (int k = 0; k < ii && k < 8; k++) pa[k] = (uint32_t)iv[k];
        r = mx_stub(idx, r, pa, ii < 8 ? ii : 8, pd_card_raw);
        if (idx == mx_idx_arq && ii >= 8 && pa[7] && gfn_by_guest(pa[7])) {   /* el callback del ARQ, como el ARQ síncrono del port */
            void (*cb)(uint32_t) = (void (*)(uint32_t))gfn_host_of(pa[7]);
            if (cb) cb(pa[0]);
        }
    }
    return r;
}

/* ---- RKO (02/10/26 16:02) — T5.47: callbacks sintéticos de los modos dirigidos ----
 * Funciones del arnés con dirección de consola sintética (gfn_guest_of → 0xFFF0xxxx) que los modos guardan en las
 * estructuras (métodos de clase, render_cb, on_invoke…) o pasan como argumento (obj_update). En C las llama el port con
 * GFNCALL; en el asm las atrapa el gancho antes de saltar. Las dos versiones registran la llamada (EV_CB): cb1 el 1.er
 * argumento, cb2 los dos primeros y cb3 (obj, type, *val), con la palabra a la que apunta val (el valor que entrega
 * HSD_ObjUpdateFunc, en la pila de cada lado). Devuelven 0 (en el asm, r3 = 0 y volátiles machacados). Solo se
 * registran con --mode: sin modo, cb_addr queda a 0 y el gancho no cambia. */
/* RKO (09/10/26 20:13) — T5.57: cb4, el callback de los *ForeachAnim (modo anim; arnés privado de T5.54) */
/* RKO (19/11/26 10:19) — T8.13 (B): cb5, el callback auxiliar de MusyX (reason, SND_AUX_INFO*, user: se registran reason & 0xFF, los
 * tres punteros left/right/surround leídos de info —info está en la pila de cada lado— y user), y cb6, el de mensajes de la DSP (mesg,
 * user; devuelve mesg ^ user en los dos lados). Solo con --mode musyx (después de los demás). */
/* RKO (19/11/26 13:24) — T8.14 (B): cb7, el updateFunction de un stream de MusyX (buffer1, len1, buffer2, len2, user; devuelve
 * mx_b14_cb7 y, con el bit 0x400000 de user, cambia el estado del stream (user >> 24) & 63 a 3/0/1/5 según los bits 20-21, como un
 * sndStreamFree o un rearranque desde el callback), y
 * cb8, el callback de las muestras virtuales (reason, SND_VIRTUALSAMPLE_INFO*: se registran reason & 0xFF y las 7 palabras de info;
 * devuelve mx_b14_cb8). Solo con --mode musyx (después de cb5/cb6); cb_kind pasa a 8 columnas por cb8. */
/* RKO (19/11/26 13:47) — T8.14 (C): cb9, el callback de oclusión del sonido 3D (em, &li->pos, &li->heading, &li->up, &em->pos, &em->dir,
 * float* volOcclusion, float* frqOcclusion): se registran los 6 punteros y escribe en las dos salidas (en la pila de cada lado) valores
 * que dependen solo de em y de la semilla del caso (mx_c14_occ). Solo con --mode musyx (después de cb7/cb8). */
enum { CB_1, CB_2, CB_3, CB_4, CB_5, CB_6, CB_7, CB_8, CB_9, CB_N };
static const char* const cb_name[CB_N] = {"cb1", "cb2", "cb3", "cb4", "cb5", "cb6", "cb7", "cb8", "cb9"};
static const int cb_nargs[CB_N] = {1, 2, 3, 5, 5, 2, 5, 8, 8};
static const uint8_t cb_kind[CB_N][8] = {{PK_PTR}, {PK_PTR, PK_PTR}, {PK_PTR, PK_U32, PK_F32},
                                         {PK_U32, PK_U32, PK_U32, PK_U32, PK_F32},
                                         {PK_U32, PK_U32, PK_U32, PK_U32, PK_U32}, {PK_U32, PK_U32},
                                         {PK_PTR, PK_U32, PK_PTR, PK_U32, PK_U32},
                                         {PK_U32, PK_U32, PK_U32, PK_U32, PK_U32, PK_U32, PK_U32, PK_U32},
                                         {PK_PTR, PK_PTR, PK_PTR, PK_PTR, PK_PTR, PK_PTR, PK_U32, PK_U32}};
static uint32_t cb_addr[CB_N];
#define CB_NOVAL 0xDEADDEADu   /* cb3 con val ilegible; cb4: argumento que no cuenta en su cb_type */

/* RKO (09/10/26 20:13) — T5.57: cb4 = callback de CObj/LObj/DObj/JObjForeachAnim y HSD_ForeachAnim (modo anim): recibe
 * (r3, r4, r5, r6, f1) / (rdi, rsi, rdx, rcx, xmm0) y solo se comparan los que cuentan según el cb_type del caso
 * (anim_cbt, el argumento «cb_type» o el del papel acbt): r3 siempre; r4 en 2-11; r5 en 6-11; r6 en 10-11; f1 en 1, 5 y
 * 9. Los demás son basura distinta en cada lado y se registran como CB_NOVAL. Todo son palabras de consola (AObj,
 * objeto, palabra, tipo): van en crudo (PK_U32), porque 1 y 3 serían marcas de PK_PTR. Solo se registra con --mode anim */
static uint32_t anim_cbt = 0xFFFFFFFFu;
static int anim_cbt_arg = -1;
static uint32_t cb4_mask(void) {
    uint32_t t = anim_cbt, m = 1;
    if (t >= 2 && t <= 11) m |= 2;
    if (t >= 6 && t <= 11) m |= 4;
    if (t >= 10 && t <= 11) m |= 8;
    if (t == 1 || t == 5 || t == 9) m |= 16;
    return m;
}
static uint64_t cb4_w(void* x) { return (uint32_t)(uintptr_t)x; }
static uint32_t pd_cb4(void* o, void* a, void* b, void* c, float f) {
    uint32_t m = cb4_mask();
    uint64_t v[5] = {cb4_w(o), m & 2 ? cb4_w(a) : CB_NOVAL, m & 4 ? cb4_w(b) : CB_NOVAL, m & 8 ? cb4_w(c) : CB_NOVAL,
                     m & 16 ? pd_f2bits(f) : CB_NOVAL};
    ev_add(EV_CB, CB_4, cb_addr[CB_4], 5, v);
    return 0;
}

static uint32_t pd_cb1(void* o) {
    uint64_t v[1] = {pd_c_ptr(o)};
    ev_add(EV_CB, CB_1, cb_addr[CB_1], 1, v);
    return 0;
}
static uint32_t pd_cb2(void* o, void* x) {
    uint64_t v[2] = {pd_c_ptr(o), pd_c_ptr(x)};
    ev_add(EV_CB, CB_2, cb_addr[CB_2], 2, v);
    return 0;
}
static uint32_t pd_cb3(void* o, uint32_t type, void* val) {
    uint32_t p = pd_c_ptr(val), w = CB_NOVAL;
    if (val != NULL && (p == PD_HOSTPTR || p == PD_HOSTDATA || GMEM_IN_WINDOW(p))) w = __builtin_bswap32(*(uint32_t*)val);
    uint64_t v[3] = {pd_c_ptr(o), type, w};
    ev_add(EV_CB, CB_3, cb_addr[CB_3], 3, v);
    return 0;
}
/* RKO (19/11/26 10:19) — T8.13 (B): cb5 y cb6 (ver arriba) */
static uint32_t pd_cb5(uint32_t reason, void* info, uint32_t user) {
    uint64_t v[5] = {reason & 0xFF, CB_NOVAL, CB_NOVAL, CB_NOVAL, user};
    uint32_t p = pd_c_ptr(info);
    if (info != NULL && (p == PD_HOSTPTR || p == PD_HOSTDATA || GMEM_IN_WINDOW(p)))
        for (int k = 0; k < 3; k++) v[1 + k] = __builtin_bswap32(((uint32_t*)info)[k]);
    ev_add(EV_CB, CB_5, cb_addr[CB_5], 5, v);
    return 0;
}
static uint32_t pd_cb6(uint32_t mesg, uint32_t user) {
    uint64_t v[2] = {mesg, user};
    ev_add(EV_CB, CB_6, cb_addr[CB_6], 2, v);
    return mesg ^ user;
}
/* RKO (19/11/26 13:24) — T8.14 (B): cb7 y cb8 (ver arriba); lo que devuelven depende solo de lo que reciben (iguales en los dos lados) */
#define MX_B14_STRINFO 0x8025D538u   /* streamInfo (64 × 0x68; +0xC state) */
static uint32_t mx_b14_cb7(uint32_t l1, uint32_t l2, uint32_t user) {
    uint32_t r;
    switch ((user >> 8) & 3) {
    case 0: r = 0; break;
    case 1: r = l1; break;
    case 2: r = l1 + l2; break;
    default: r = (user >> 12) & 0x3F; break;
    }
    if (user & 0x400000u) {   /* T8.14 (B, 13:48): el nuevo estado, 3 (inactivo), 0, 1 u otro (tres mutantes «!= INACTIVE» lo pedían) */
        static const uint8_t est[4] = {3, 0, 1, 5};
        *(uint8_t*)gmem_host(MX_B14_STRINFO + ((user >> 24) & 63) * 0x68u + 0xC) = est[(user >> 20) & 3];
    }
    return r;
}
static uint32_t mx_b14_cb8(uint32_t reason, const uint64_t* w) {   /* w: las 7 palabras de info (o CB_NOVAL) */
    uint32_t h = (uint32_t)w[1] ^ (uint32_t)w[0];
    switch (reason & 0xFF) {
    case 0: return (h & 3) ? 0 : 1 + (h >> 8 & 0xFF);   /* INIT: 0 (aceptada) 3/4 */
    case 1:   /* UPDATE: 0, len1, len1 + len2 o poco */
        switch (h & 3) {
        case 0: return 0;
        case 1: return (uint32_t)w[4];
        case 2: return (uint32_t)w[4] + (uint32_t)w[6];
        default: return 1 + (h >> 4 & 0x1F);
        }
    default: return h;
    }
}
static uint32_t pd_cb7(void* b1, uint32_t l1, void* b2, uint32_t l2, uint32_t user) {
    uint64_t v[5] = {pd_c_ptr(b1), l1, pd_c_ptr(b2), l2, user};
    ev_add(EV_CB, CB_7, cb_addr[CB_7], 5, v);
    return mx_b14_cb7(l1, l2, user);
}
static uint32_t pd_cb8(uint32_t reason, void* info) {
    uint64_t v[8] = {reason & 0xFF, CB_NOVAL, CB_NOVAL, CB_NOVAL, CB_NOVAL, CB_NOVAL, CB_NOVAL, CB_NOVAL};
    uint32_t p = pd_c_ptr(info);
    if (info != NULL && (p == PD_HOSTPTR || p == PD_HOSTDATA || GMEM_IN_WINDOW(p)))
        for (int k = 0; k < 7; k++) v[1 + k] = __builtin_bswap32(((uint32_t*)info)[k]);
    ev_add(EV_CB, CB_8, cb_addr[CB_8], 8, v);
    return mx_b14_cb8(reason, v + 1);
}
/* RKO (19/11/26 13:47) — T8.14 (C): cb9 (ver arriba). Las salidas: vol en {0, 0,25, 0,5, 1, 1,5, NaN} y frq en {0, 0,3, 1, −0,5, 2, NaN}
 * según em y la semilla; las dos el mismo valor en los dos lados (dirección de consola de em) */
static void mx_c14_occ(uint32_t em, uint32_t* vb, uint32_t* fb) {
    static const uint32_t V[6] = {0x00000000u, 0x3E800000u, 0x3F000000u, 0x3F800000u, 0x3FC00000u, 0x7FC00001u};
    static const uint32_t F[6] = {0x00000000u, 0x3E99999Au, 0x3F800000u, 0xBF000000u, 0x40000000u, 0x7FC00002u};
    uint64_t h = (case_seed ^ 0xC14C14ull) * 0x9E3779B97F4A7C15ull + em;
    h ^= h >> 29;
    h *= 0xBF58476D1CE4E5B9ull;
    h ^= h >> 32;
    *vb = V[h % 6];
    *fb = F[(h >> 8) % 6];
}
static uint32_t pd_cb9(void* em, void* lp, void* lh, void* lu, void* ep, void* ed, void* vo, void* fo) {
    uint64_t v[8] = {pd_c_ptr(em), pd_c_ptr(lp), pd_c_ptr(lh), pd_c_ptr(lu), pd_c_ptr(ep), pd_c_ptr(ed), CB_NOVAL, CB_NOVAL};
    uint32_t vb, fb;
    ev_add(EV_CB, CB_9, cb_addr[CB_9], 8, v);
    mx_c14_occ(pd_c_ptr(em), &vb, &fb);
    if (vo) *(uint32_t*)vo = __builtin_bswap32(vb);
    if (fo) *(uint32_t*)fo = __builtin_bswap32(fb);
    return 0;
}

uint32_t __real_gfn_guest_of(void* host);
uint32_t __wrap_gfn_guest_of(void* host) {
    for (int i = 0; i < pd_ncallees; i++)
        if (pd_wrap_ptr[i] == host) return pd_callees[i].addr;
    return __real_gfn_guest_of(host);
}
/* RKO (10/10/26 16:14) — T5.60: (arreglo de la copia privada de T5.59, eftvm) un GFNCALL a la dirección del DOL de un
 * callee sustituido (--stub; p. ej. los manejadores de la tabla de una VM, que el C solo alcanza por gfn_host_of) llama
 * a su envoltorio, como el gancho del intérprete en el asm, que intercepta cualquier salto a esa dirección (bl o bctrl).
 * Antes el C llamaba a la función del port (o a su stub UNIMPL) y el asm al stub: DISTINTOS siempre. Es el inverso de
 * __wrap_gfn_guest_of: GFN(f) de un callee envuelto da su dirección y GFNCALL de esa dirección vuelve al envoltorio.
 * Solo cambia la salida de las funciones que llaman por GFNCALL a un callee sustituido (antes, DISTINTOS sin remedio). */
void* __real_gfn_host_of(uint32_t guest);
void* __wrap_gfn_host_of(uint32_t guest) {
    if (guest != 0)
        for (int i = 0; i < pd_ncallees; i++)
            if (pd_callees[i].addr == guest) return pd_wrap_ptr[i];
    return __real_gfn_host_of(guest);
}
unsigned long long __real_gunimpl_hit(uint32_t addr, const char* name, void* caller);
unsigned long long __wrap_gunimpl_hit(uint32_t addr, const char* name, void* caller) {
    (void)name;
    (void)caller;
    ev_add(EV_UNIMPL, -1, addr, 0, NULL);
    return 0;
}
void* __wrap_seq_unimpl_case(const char* fn, const void* pc) {
    (void)fn;
    uint64_t v = pd_c_ptr(pc);
    ev_add(EV_SEQUNIMPL, -1, 0, 1, &v);
    return NULL;
}
void __real_gmem_fault(uint64_t addr, const char* file, int line);
void __wrap_gmem_fault(uint64_t addr, const char* file, int line) {
    if (in_c) {
        c_sig = 100;
        siglongjmp(c_jb, 1);
    }
    __real_gmem_fault(addr, file, line);
    abort();
}
/* T7.1: el modo NI del SO del port (port/src/os/gos.c), para reponer el FTZ tras un siglongjmp (ver run_c) */
extern int gos_fp_ni;
void PPC_SET_NI(int on);

static void on_sig(int s, siginfo_t* si, void* uc) {
    (void)uc;
    if (in_c) {
        c_sig = s;
        c_faddr = si ? si->si_addr : NULL;
        siglongjmp(c_jb, 1);
    }
    signal(s, SIG_DFL);
    raise(s);
}

/* ==== RKO (22/10/26 10:51) — T5.73: argumentos variádicos y texto ====
 * Hasta T5.72, un stub variádico (OSReport, GLIB_DPrintf, print_text_to_screen…) solo registraba sus argumentos fijos, y el
 * texto de un sprintf a la pila no se comparaba (la pila no entra en la memoria): un tope como el 9999 de print_wins, que
 * solo llega a print_text_to_screen como variádico, se veía solo en contexto. Ahora:
 * - Stub variádico con formato (fmtarg: el último fijo es un char*): se lee el formato en cada lado (asm: RAM de consola;
 *   C: el puntero del port, literal del host o del DOL) y, si es «fiable» (en una sección de datos del DOL o un literal
 *   del port), se recorre con las reglas de parse_format/__pformatter de MSL leyendo cada argumento con su tipo: en el asm,
 *   de r3-r10/f1-f8 y de la pila del llamador, tras los fijos (como el gancho); en el C, de su va_list. Se comparan el
 *   formato (FNV) y los valores: enteros de 32 bits recortados al tamaño (hh, h), de 64 (ll), dobles (NaN como los
 *   argumentos float, con --strict-nan), punteros (%p, %n: como PK_PTR) y cadenas (%s, %ls: el contenido, hasta 512 B, o el
 *   puntero si no se puede leer). Un formato erróneo para la lectura como en MSL. El texto que formatean (el sprintf de
 *   MSL del port, conversión a conversión) se guarda solo para enseñarlo: lo deciden los valores.
 * - Stub variádico con --vastub NOMBRE:TIPOS (u32, s32, ptr, f64, str): esos variádicos, en orden.
 * - sprintf/vsprintf ejecutados: en el asm, el gancho los ejecuta con un ppc_run anidado (su asm de MSL, como antes al
 *   seguirlos; un fallo dentro termina el caso igual, con PPC_CALL_ABORT) y registra EV_TEXT con lo que devuelve y el texto
 *   escrito en s; en el C, los envoltorios de msl_sprintf/msl_vsprintf y de sprintf/vsprintf del host (gen.c) hacen lo
 *   mismo. Se comparan la longitud, el FNV del texto entero y el retorno. */
static uint32_t dol_dlo[11], dol_dhi[11];   /* secciones de datos del DOL (formatos «fiables»); main las rellena */
#define FNV0 0xCBF29CE484222325ull
static uint64_t fnv(const void* p, size_t n, uint64_t h) {
    const uint8_t* b = p;
    for (size_t i = 0; i < n; i++) {
        h ^= b[i];
        h *= 0x100000001B3ull;
    }
    return h;
}
static int in_dol_data(uint32_t a) {
    for (int i = 0; i < 11; i++)
        if (dol_dhi[i] > dol_dlo[i] && a >= dol_dlo[i] && a < dol_dhi[i]) return 1;
    return 0;
}
/* memoria del host legible (páginas mapeadas; el C puede pasar punteros de su pila o de sus literales); la última página
 * buena se recuerda (mincore por página, no por byte) */
static int host_page_ok(uintptr_t a) {
    static uintptr_t okp = 1;
    unsigned char v;
    uintptr_t pg = a & ~(uintptr_t)4095;
    if (pg == okp) return 1;
    if (mincore((void*)pg, 4096, &v) != 0) return 0;
    okp = pg;
    return 1;
}
/* lector de bytes de un lado: asm = RAM de consola (solo la ventana); C = la ventana o la memoria del host */
static int va_byte(int asm_side, uint64_t a, uint8_t* out) {
    if (!(a >> 32) && GMEM_IN_WINDOW((uint32_t)a)) {
        *out = *(const uint8_t*)gmem_host((uint32_t)a);
        return 1;
    }
    if (asm_side || a < 0x10000 || !host_page_ok((uintptr_t)a)) return 0;
    *out = *(const uint8_t*)(uintptr_t)a;
    return 1;
}
/* cadena C (hasta NUL o max bytes): 1 si se lee entera; n = bytes sin el NUL */
static int va_cstr(int asm_side, uint64_t a, char* out, int max, int* n) {
    int i = 0;
    for (; i < max; i++) {
        uint8_t b;
        if (!va_byte(asm_side, a + (uint64_t)i, &b)) return 0;
        if (!b) break;
        out[i] = (char)b;
    }
    out[i] = 0;
    *n = i;
    return 1;
}

typedef struct VaRd {
    int asm_side;
    PpcCpu* c;         /* asm: registros y pila del llamador, como el gancho */
    int ii, fi;
    uint32_t so;
    va_list* ap;       /* C */
    Log* log;
    Ev* e;
} VaRd;
static uint32_t va_rd_w(VaRd* r) {
    if (!r->asm_side) return va_arg(*r->ap, uint32_t);
    if (r->ii < 8) return r->c->r[3 + r->ii++];
    r->ii++;
    uint32_t w = rd32(r->c->r[1] + 8 + r->so);
    r->so += 4;
    return w;
}
static uint64_t va_rd_ll(VaRd* r) {
    if (!r->asm_side) return va_arg(*r->ap, unsigned long long);
    if (r->ii & 1) r->ii++;   /* SVR4: par de registros (r3:r4, r5:r6…) */
    if (r->ii < 7) {
        uint64_t v = (uint64_t)r->c->r[3 + r->ii] << 32 | r->c->r[4 + r->ii];
        r->ii += 2;
        return v;
    }
    r->ii = 8;
    r->so = (r->so + 7) & ~7u;
    uint64_t v = (uint64_t)rd32(r->c->r[1] + 8 + r->so) << 32 | rd32(r->c->r[1] + 12 + r->so);
    r->so += 8;
    return v;
}
static uint64_t va_rd_d(VaRd* r) {   /* bits del double */
    if (!r->asm_side) return pd_d2bits(va_arg(*r->ap, double));
    if (r->fi < 8) return r->c->f[1 + r->fi++].u;
    r->fi++;
    r->so = (r->so + 7) & ~7u;
    uint64_t v = (uint64_t)rd32(r->c->r[1] + 8 + r->so) << 32 | rd32(r->c->r[1] + 12 + r->so);
    r->so += 8;
    return v;
}
static uint64_t va_rd_p(VaRd* r) {   /* puntero crudo (asm: palabra; C: puntero del host) */
    if (!r->asm_side) return (uint64_t)(uintptr_t)va_arg(*r->ap, void*);
    return va_rd_w(r);
}
static uint64_t va_pnorm(VaRd* r, uint64_t raw) {
    return r->asm_side ? norm(PK_PTR, (uint32_t)raw) : pd_c_ptr((const void*)(uintptr_t)raw);
}
static void va_put(VaRd* r, int k, uint64_t v) {
    Log* l = r->log;
    if (l->nva >= VA_MAX) {
        l->overflow = 1;
        return;
    }
    l->va[l->nva].k = (uint8_t)k;
    l->va[l->nva].v = v;
    l->nva++;
    r->e->nva++;
}

/* texto para enseñar: se acumula aquí y al final va al suceso (FNV del entero, los TX_SHOW primeros bytes en Log.tx) */
typedef struct VaTx {
    char b[8192];
    uint32_t n;      /* longitud total (aunque no quepa) */
    uint64_t h;
} VaTx;
static void tx_add(VaTx* t, const char* s, uint32_t n) {
    t->h = fnv(s, n, t->h);
    for (uint32_t i = 0; i < n && t->n + i < sizeof t->b - 1; i++) t->b[t->n + i] = s[i];
    t->n += n;
}
static void tx_store(Log* l, Ev* e, const char* s, uint32_t shown, uint32_t len, uint64_t h) {
    e->txlen = len;
    e->txh = h;
    if (shown > TX_SHOW) shown = TX_SHOW;
    if (l->ntx + (int)shown > TX_MAX) shown = 0;
    memcpy(l->tx + l->ntx, s, shown);
    e->tx0 = l->ntx;
    e->ntx = (int)shown;
    l->ntx += (int)shown;
}

/* una conversión con el sprintf de MSL del port (pd_msl_sprintf, sin envolver), con sus «*» delante; NULL = no hay */
enum { RV_INT, RV_LL, RV_DBL, RV_PTR };
static int va_render(char* out, const char* spec, int nst, const int32_t* st, int rk, uint64_t v, const void* pv) {
    if (!pd_msl_sprintf) return -1;
#define VR(...) (nst == 0 ? pd_msl_sprintf(out, spec, __VA_ARGS__) : nst == 1 ? pd_msl_sprintf(out, spec, st[0], __VA_ARGS__) \
                 : pd_msl_sprintf(out, spec, st[0], st[1], __VA_ARGS__))
    switch (rk) {
    case RV_INT: return VR((int)(uint32_t)v);
    case RV_LL: return VR((long long)v);
    case RV_DBL: return VR(pd_bits2d(v));
    default: return VR(pv);
    }
#undef VR
}

/* recorre el formato fmt (copia en el host) como __pformatter + parse_format de MSL (port/src/os/osreport.c): mismas
 * banderas, anchura/precisión con «*» (negativa = izquierda / sin precisión), anchura > 0x1FD = formato erróneo, tamaños
 * h hh l ll L y conversiones válidas por tamaño. Lee cada argumento con r, lo anota (va_put) y escribe el texto en t */
static void va_walk(VaRd* r, const char* fmt, VaTx* t) {
    const char* p = fmt;
    int nconv = 0;
    while (*p && nconv < 64) {
        const char* pct = strchr(p, '%');
        if (!pct) {
            tx_add(t, p, (uint32_t)strlen(p));
            return;
        }
        tx_add(t, p, (uint32_t)(pct - p));
        nconv++;
        const char* q = pct + 1;
        int c = (signed char)*q;
        int just = 1, alt = 0, precset = 0, size = 0, conv, hostp = 0, nst = 0;
        int32_t width = 0, prec = 0, st[2] = {0, 0};
        if (c == '%') {
            conv = '%';
        } else {
            for (;;) {
                int more = 1;
                switch (c) {
                case '-': just = 0; break;
                case '+': break;
                case ' ': break;
                case '#': alt = 1; break;
                case '0': if (just != 0) just = 2; break;
                default: more = 0; break;
                }
                if (!more) break;
                c = (signed char)*++q;
            }
            if (c == '*') {
                int32_t w = (int32_t)va_rd_w(r);
                va_put(r, VK_I32, (uint32_t)w);
                st[nst++] = w;
                width = w;
                if (w < 0) {
                    just = 0;
                    width = (int32_t)(0u - (uint32_t)w);
                }
                c = (signed char)*++q;
            } else {
                while (c >= '0' && c <= '9') {
                    width = (int32_t)((uint32_t)c + (uint32_t)width * 10u - 0x30u);
                    c = (signed char)*++q;
                }
            }
            if (width > 0x1FD) {
                conv = -1;
                goto parsed;
            }
            if (c == '.') {
                precset = 1;
                c = (signed char)*++q;
                if (c == '*') {
                    int32_t pr = (int32_t)va_rd_w(r);
                    va_put(r, VK_I32, (uint32_t)pr);
                    st[nst++] = pr;
                    prec = pr;
                    if (pr < 0) precset = 0;
                    c = (signed char)*++q;
                } else {
                    while (c >= '0' && c <= '9') {
                        prec = (int32_t)((uint32_t)c + (uint32_t)prec * 10u - 0x30u);
                        c = (signed char)*++q;
                    }
                }
            }
            {
                int more = 1;
                switch (c) {
                case 'h':
                    size = 2;
                    if (q[1] == 'h') {
                        size = 1;
                        q++;
                    }
                    break;
                case 'l':
                    size = 3;
                    if (q[1] == 'l') {
                        size = 4;
                        q++;
                    }
                    break;
                case 'L': size = 5; break;
                default: more = 0; break;
                }
                if (more) c = (signed char)*++q;
            }
            conv = c;
            switch (c) {
            case 'd': case 'i': case 'o': case 'u': case 'x': case 'X':
                if (size == 5) conv = -1;
                break;
            case 'f': case 'F':
                if (size == 2 || size == 4) conv = -1;
                break;
            case 'a': case 'A': case 'g': case 'G': case 'e': case 'E':
                if (size == 2 || size == 4 || size == 1) conv = -1;
                break;
            case 'p':
                conv = 'x';
                alt = 1;
                size = 3;
                hostp = 1;
                break;
            case 'c':
                if (size == 3) size = 6;
                else if (precset || size) conv = -1;
                break;
            case 's':
                if (size == 3) size = 6;
                else if (size != 0) conv = -1;
                break;
            case 'n':
                if (size == 5) conv = -1;
                break;
            default: conv = -1; break;
            }
        }
    parsed:;
        if (conv == -1) {   /* formato erróneo: MSL escribe el resto desde el '%' y para */
            tx_add(t, pct, (uint32_t)strlen(pct));
            return;
        }
        p = q + 1;
        char spec[96], out[2200];
        size_t sl = (size_t)(p - pct);
        if (sl >= sizeof spec) sl = sizeof spec - 1;
        memcpy(spec, pct, sl);
        spec[sl] = 0;
        int n = -1;
        switch (conv) {
        case '%':
            tx_add(t, "%", 1);
            continue;
        case 'd': case 'i': case 'o': case 'u': case 'x': case 'X':
            if (hostp) {   /* %p: puntero (en el C, uno del host: marca como PK_PTR) */
                uint64_t raw = va_rd_p(r), v = va_pnorm(r, raw);
                va_put(r, VK_PTR, v);
                n = va_render(out, spec, nst, st, RV_PTR, 0, (const void*)(uintptr_t)(uint32_t)v);
            } else if (size == 4) {
                uint64_t v = va_rd_ll(r);
                va_put(r, VK_I64, v);
                n = va_render(out, spec, nst, st, RV_LL, v, NULL);
            } else {
                uint32_t v = va_rd_w(r);
                int sg = conv == 'd' || conv == 'i';
                if (size == 2) v = sg ? (uint32_t)(int32_t)(int16_t)v : v & 0xFFFFu;
                if (size == 1) v = sg ? (uint32_t)(int32_t)(int8_t)v : v & 0xFFu;
                va_put(r, VK_I32, v);
                n = va_render(out, spec, nst, st, RV_INT, v, NULL);
            }
            break;
        case 'e': case 'E': case 'f': case 'F': case 'g': case 'G': case 'a': case 'A': {
            uint64_t v = va_rd_d(r);
            va_put(r, VK_F64, v);
            n = va_render(out, spec, nst, st, RV_DBL, v, NULL);
            break;
        }
        case 'c': {
            uint32_t v = va_rd_w(r) & 0xFFu;   /* MSL: (char)va_arg(int) */
            va_put(r, VK_I32, v);
            n = va_render(out, spec, nst, st, RV_INT, v, NULL);
            break;
        }
        case 'n': {   /* el stub no escribe: solo el puntero */
            uint64_t raw = va_rd_p(r);
            va_put(r, VK_PTR, va_pnorm(r, raw));
            continue;
        }
        case 's': {
            uint64_t raw = va_rd_p(r);
            char sb[1100];
            int len = 0, ok = 1;
            if (size == 6) {   /* %ls: wchar_t de consola (u16 big-endian) hasta 0, como mucho 256 */
                if (raw) {
                    for (len = 0; len < 512; len += 2) {
                        uint8_t b0, b1;
                        if (!va_byte(r->asm_side, raw + (uint64_t)len, &b0) || !va_byte(r->asm_side, raw + (uint64_t)len + 1, &b1)) {
                            ok = 0;
                            break;
                        }
                        sb[len] = (char)b0;
                        sb[len + 1] = (char)b1;
                        if (!b0 && !b1) break;
                    }
                }
            } else if (!raw) {
                len = 0;   /* MSL: "" (el host pondría «(null)») */
            } else if (alt) {   /* cadena de Pascal: longitud en el primer byte */
                uint8_t b;
                ok = va_byte(r->asm_side, raw, &b);
                if (ok) {
                    int m = b;
                    if (precset && m > prec) m = prec;
                    for (len = 0; len < m && ok; len++) ok = va_byte(r->asm_side, raw + 1 + (uint64_t)len, (uint8_t*)&sb[len]);
                }
            } else {
                int max = precset && prec >= 0 && prec < 512 ? prec : 512;
                for (len = 0; len < max; len++) {
                    uint8_t b;
                    if (!va_byte(r->asm_side, raw + (uint64_t)len, &b)) {
                        ok = 0;
                        break;
                    }
                    if (!b) break;
                    sb[len] = (char)b;
                }
            }
            if (!ok) {
                uint64_t v = va_pnorm(r, raw);
                va_put(r, VK_STRP, v);
                char ph[40];
                int k = snprintf(ph, sizeof ph, "<%%s 0x%08X>", (uint32_t)v);
                tx_add(t, ph, (uint32_t)k);
                continue;
            }
            va_put(r, VK_STR, fnv(sb, (size_t)len, FNV0 ^ (uint64_t)len));
            if (size == 6 || alt) {   /* se enseñan los bytes tal cual */
                tx_add(t, sb, (uint32_t)(size == 6 ? len : len));
                continue;
            }
            sb[len] = 0;
            n = va_render(out, spec, nst, st, RV_PTR, 0, sb);
            break;
        }
        default: break;
        }
        if (n < 0 && !pd_msl_sprintf) {   /* sin el sprintf de MSL en el port: solo la especificación */
            tx_add(t, spec, (uint32_t)strlen(spec));
            continue;
        }
        /* conversión que no cabe (precisión enorme): MSL escribe el resto desde el '%' y para; un número nunca sale
         * igual que su especificación */
        if (n < 0 || (conv != 's' && conv != 'c' && (size_t)n == strlen(spec) && !memcmp(out, spec, (size_t)n))) {
            tx_add(t, pct, (uint32_t)strlen(pct));
            return;
        }
        tx_add(t, out, (uint32_t)(n < (int)sizeof out ? n : (int)sizeof out - 1));
    }
}

/* añade a e (un EV_STUB de un stub variádico) sus variádicos: con formato (fmtraw = el puntero del formato tal cual) o con
 * --vastub */
static void va_attach(VaRd* r, const PdCallee* ce, uint64_t fmtraw) {
    Ev* e = r->e;
    if (!e) return;
    e->va0 = r->log->nva;
    e->nva = 0;
    if (ce->vafix) {
        VaTx t = {.n = 0, .h = FNV0};
        for (const char* k = ce->vafix; *k; k++) {
            char b[64];
            int n;
            if (*k == 'f') {
                uint64_t v = va_rd_d(r);
                va_put(r, VK_F64, v);
                n = snprintf(b, sizeof b, "%s%g", k == ce->vafix ? "" : ", ", pd_bits2d(v));
            } else if (*k == 'p' || *k == 't') {
                uint64_t raw = va_rd_p(r);
                char sb[520];
                int len;
                if (*k == 't' && (raw == 0 || va_cstr(r->asm_side, raw, sb, 512, &len))) {
                    if (!raw) len = 0, sb[0] = 0;
                    va_put(r, VK_STR, fnv(sb, (size_t)len, FNV0 ^ (uint64_t)len));
                    n = snprintf(b, sizeof b, "%s\"%.40s\"", k == ce->vafix ? "" : ", ", sb);
                } else {
                    uint64_t v = va_pnorm(r, raw);
                    va_put(r, *k == 't' ? VK_STRP : VK_PTR, v);
                    n = snprintf(b, sizeof b, "%s0x%08X", k == ce->vafix ? "" : ", ", (uint32_t)v);
                }
            } else {
                uint32_t v = va_rd_w(r);
                va_put(r, VK_I32, v);
                n = snprintf(b, sizeof b, "%s0x%X", k == ce->vafix ? "" : ", ", v);
            }
            tx_add(&t, b, (uint32_t)n);
        }
        e->xk = XK_VA;
        tx_store(r->log, e, t.b, t.n < sizeof t.b ? t.n : sizeof t.b - 1, t.n, t.h);
        return;
    }
    /* formato fiable: en una sección de datos del DOL (los dos lados) o un literal del port (C) */
    int trusted;
    if (r->asm_side) trusted = !(fmtraw >> 32) && GMEM_IN_WINDOW((uint32_t)fmtraw) && in_dol_data((uint32_t)fmtraw);
    else {
        uint32_t g = pd_c_ptr((const void*)(uintptr_t)fmtraw);
        trusted = g == PD_HOSTDATA || (GMEM_IN_WINDOW(g) && g == fmtraw && in_dol_data(g));
    }
    static char fb[2050];
    int fl;
    if (!trusted || !fmtraw || !va_cstr(r->asm_side, fmtraw, fb, 2048, &fl) || fl >= 2048) {
        e->xk = XK_UNTRUSTED;
        return;
    }
    e->fmth = fnv(fb, (size_t)fl, FNV0);
    static VaTx t;
    t.n = 0;
    t.h = FNV0;
    va_walk(r, fb, &t);
    e->xk = XK_VA;
    tx_store(r->log, e, t.b, t.n < sizeof t.b ? t.n : sizeof t.b - 1, t.n, t.h);
}

/* lado C: lo llama el envoltorio generado de un stub variádico, tras pd_c_stub */
void pd_c_stub_va(int idx, const void* fmt, va_list* ap) {
    if (!pd_vacmp || !c_last_ev || cur != &logC) return;
    VaRd r = {.asm_side = 0, .ap = ap, .log = cur, .e = c_last_ev};
    va_attach(&r, &pd_callees[idx], (uint64_t)(uintptr_t)fmt);
}

/* texto de un sprintf/vsprintf ejecutado (n = lo que devolvió; -1 = error de escritura: sin texto) */
static void text_attach(Ev* e, int asm_side, uint64_t s, int32_t n) {
    static char b[1 << 16];
    uint64_t h = FNV0;
    uint32_t len = n > 0 ? (uint32_t)n : 0, shown = 0;
    if (len > (1u << 20)) len = 1u << 20;
    for (uint32_t i = 0; i < len; i++) {
        uint8_t c;
        if (!va_byte(asm_side, s + i, &c)) {   /* no pasa: acaba de escribirlo */
            len = i;
            break;
        }
        h = fnv(&c, 1, h);
        if (i < sizeof b) b[shown++] = (char)c;
    }
    e->xk = XK_TEXT;
    tx_store(cur, e, b, shown, len, h);
}
void pd_c_text(int which, const char* s, int n) {
    if (!pd_vacmp || !in_c || cur != &logC || !pd_textfn[which & 1]) return;
    uint64_t v = (uint32_t)n;
    Ev* e = ev_add(EV_TEXT, which & 1, pd_textfn[0], 1, &v);   /* como en el asm: sprintf y vsprintf casan entre sí */
    if (e) text_attach(e, 0, (uint64_t)(uintptr_t)s, n);
}

/* ---- lado asm ---- */
static uint32_t sda_r2, sda_r13;

static int find_callee(uint32_t a) {
    int lo = 0, hi = pd_ncallees - 1;
    while (lo <= hi) {
        int m = (lo + hi) / 2;
        if (pd_callees[m].addr == a) return m;
        if (pd_callees[m].addr < a) lo = m + 1;
        else hi = m - 1;
    }
    return -1;
}
static void poison(PpcCpu* c, int keep_r3, int keep_f1) {
    c->r[0] = 0x0BADF00Du;
    if (!keep_r3) c->r[3] = 0x0BADF00Du;
    for (int i = 4; i <= 12; i++) c->r[i] = 0x0BADF00Du;
    c->f[0].u = 0x7FF8DEAD0BADF00Dull;
    if (!keep_f1) c->f[1].u = 0x7FF8DEAD0BADF00Dull;
    for (int i = 2; i <= 13; i++) c->f[i].u = 0x7FF8DEAD0BADF00Dull;
}
static int asm_unsupported_call;
static int libc_depth;   /* > 0: dentro de una función de libc seguida (su asm de MSL entero, como la libc del host) */
/* RKO (22/10/26 10:51) — T5.73: sprintf/vsprintf del DOL, ejecutados aparte (su asm de MSL entero, como al seguirlos:
 * libc_depth) con un ppc_run anidado que vuelve a PPC_RET_MAGIC; después se copian los registros (salvo LR, depth y la
 * cobertura) y se registra EV_TEXT con r3 y el texto de s. Un fallo dentro termina el caso con el mismo resultado que si
 * se hubiera seguido (PPC_CALL_ABORT; el límite de pasos es el que quedaba). Vale para bl y para saltos de cola */
/* RKO (23/11/26 06:46) — T8.20 (D): el límite de pasos del asm es una variable (el modo hvqm4 decodifica un fotograma entero: lo sube) */
static uint64_t asm_max_steps = 20000000ull;
#define ASM_MAX_STEPS asm_max_steps
static int hook(PpcCpu* c, uint32_t t, int tail, void* user);
static int text_call(PpcCpu* c, uint32_t t, int which) {
    PpcCpu c2 = *c;
    uint32_t s = c->r[3];
    c2.pc = t;
    c2.lr = PPC_RET_MAGIC;
    c2.depth = c->depth + 1;
    c2.cov = NULL;
    libc_depth = c2.depth;
    uint64_t left = c->steps < ASM_MAX_STEPS ? ASM_MAX_STEPS - c->steps : 1;
    PpcResult r = ppc_run(&c2, hook, NULL, left);
    libc_depth = 0;
    if (r.st != PPC_OK) {
        if (r.st == PPC_STEPLIMIT)
            snprintf(r.msg, sizeof r.msg, "max_steps (%llu) agotado en 0x%08X", (unsigned long long)ASM_MAX_STEPS, r.pc);
        c->steps = c2.steps;
        ppc_call_abort_res = r;
        return PPC_CALL_ABORT;
    }
    uint32_t lr = c->lr, lo = c->cov_lo, hi = c->cov_hi;
    int depth = c->depth;
    uint8_t* cv = c->cov;
    *c = c2;
    c->lr = lr;
    c->depth = depth;
    c->cov = cv;
    c->cov_lo = lo;
    c->cov_hi = hi;
    uint64_t v = c->r[3];
    Ev* e = ev_add(EV_TEXT, which, pd_textfn[0], 1, &v);   /* sprintf y vsprintf casan entre sí: cuenta el texto */
    if (e) text_attach(e, 1, s, (int32_t)c->r[3]);
    return PPC_CALL_HANDLED;
}
static int hook(PpcCpu* c, uint32_t t, int tail, void* user) {
    (void)user;
    if (libc_depth && c->depth < libc_depth) libc_depth = 0;
    if (libc_depth) return PPC_CALL_FOLLOW;
    /* T5.77 (P4): --cave-ret, el `b` del final de un bloque C2 probado solo (vuelta a la función enganchada) = su blr */
    if (cave_ret && tail && t == cave_ret) return PPC_CALL_HANDLED;
    for (int i = 0; i < CB_N; i++)
        if (cb_addr[i] && t == cb_addr[i]) {   /* T5.47: callback sintético de un modo */
            if (i == CB_4) {   /* T5.57: cb4 (modo anim) */
                uint32_t m = cb4_mask();
                uint64_t w[5] = {c->r[3], m & 2 ? c->r[4] : CB_NOVAL, m & 4 ? c->r[5] : CB_NOVAL, m & 8 ? c->r[6] : CB_NOVAL,
                                 m & 16 ? pd_f2bits((float)c->f[1].d) : CB_NOVAL};
                ev_add(EV_CB, i, t, 5, w);
            } else if (i == CB_5) {   /* RKO (19/11/26 10:19) — T8.13 (B): cb5, info en la pila del intérprete */
                uint64_t w[5] = {c->r[3] & 0xFF, CB_NOVAL, CB_NOVAL, CB_NOVAL, (uint32_t)c->r[5]};
                if (GMEM_IN_WINDOW(c->r[4]))
                    for (int k = 0; k < 3; k++) w[1 + k] = rd32((uint32_t)c->r[4] + 4u * (uint32_t)k);
                ev_add(EV_CB, i, t, 5, w);
            } else if (i == CB_6) {   /* RKO (19/11/26 10:19) — T8.13 (B): cb6 devuelve mesg ^ user */
                uint64_t w[2] = {(uint32_t)c->r[3], (uint32_t)c->r[4]};
                uint32_t rv = (uint32_t)(c->r[3] ^ c->r[4]);
                ev_add(EV_CB, i, t, 2, w);
                poison(c, 0, 0);
                c->r[3] = rv;
                return PPC_CALL_HANDLED;
            } else if (i == CB_7 || i == CB_8) {   /* RKO (19/11/26 13:24) — T8.14 (B): cb7 (stream) y cb8 (muestras virtuales) */
                uint64_t w[8] = {CB_NOVAL, CB_NOVAL, CB_NOVAL, CB_NOVAL, CB_NOVAL, CB_NOVAL, CB_NOVAL, CB_NOVAL};
                uint32_t rv;
                if (i == CB_7) {
                    w[0] = norm(PK_PTR, c->r[3]), w[1] = (uint32_t)c->r[4], w[2] = norm(PK_PTR, c->r[5]);
                    w[3] = (uint32_t)c->r[6], w[4] = (uint32_t)c->r[7];
                    rv = mx_b14_cb7((uint32_t)c->r[4], (uint32_t)c->r[6], (uint32_t)c->r[7]);
                } else {
                    w[0] = c->r[3] & 0xFF;
                    if (GMEM_IN_WINDOW(c->r[4]))
                        for (int k = 0; k < 7; k++) w[1 + k] = rd32((uint32_t)c->r[4] + 4u * (uint32_t)k);
                    rv = mx_b14_cb8((uint32_t)c->r[3], w + 1);
                }
                ev_add(EV_CB, i, t, cb_nargs[i], w);
                poison(c, 0, 0);
                c->r[3] = rv;
                return PPC_CALL_HANDLED;
            } else if (i == CB_9) {   /* RKO (19/11/26 13:47) — T8.14 (C): cb9, las dos salidas en la pila del intérprete */
                uint64_t w[8] = {norm(PK_PTR, c->r[3]), norm(PK_PTR, c->r[4]), norm(PK_PTR, c->r[5]), norm(PK_PTR, c->r[6]),
                                 norm(PK_PTR, c->r[7]), norm(PK_PTR, c->r[8]), CB_NOVAL, CB_NOVAL};
                uint32_t vb, fb;
                ev_add(EV_CB, i, t, 8, w);
                mx_c14_occ((uint32_t)c->r[3], &vb, &fb);
                if (GMEM_IN_WINDOW(c->r[9])) wr32((uint32_t)c->r[9], vb);
                if (GMEM_IN_WINDOW(c->r[10])) wr32((uint32_t)c->r[10], fb);
            } else {
                uint64_t v[3] = {norm(PK_PTR, c->r[3]), norm(i == CB_2 ? PK_PTR : PK_U32, c->r[4]), CB_NOVAL};
                if (i == CB_3 && GMEM_IN_WINDOW(c->r[5])) v[2] = rd32(c->r[5]);
                ev_add(EV_CB, i, t, cb_nargs[i], v);
            }
            poison(c, 0, 0);
            c->r[3] = 0;
            return PPC_CALL_HANDLED;
        }
    int idx = find_callee(t);
    if (idx >= 0) {
        const PdCallee* ce = &pd_callees[idx];
        uint64_t v[PD_MAXARGS];
        /* RKO (04/10/26 08:54) — T5.53: los argumentos que no caben en r3-r10/f1-f8 van a la pila del llamador (r1+8) en
         * orden de parámetros, con un desplazamiento común a enteros y floats; un f32 ocupa 4 B (MWCC, visto en los
         * llamadores de psGenerateParticle: stfs f0, 0x8(r1) y stw r31, 0xC(r1)). Un f64 desbordado: 8 B alineados */
        int ii = 0, fi = 0;
        uint32_t so = 0, fmtraw = 0;   /* T5.73: el formato tal cual (fmtarg) */
        for (int i = 0; i < ce->nargs; i++) {
            int k = ce->kind[i];
            if (k == PK_F32 || k == PK_F64) {
                if (fi >= 8) {
                    if (k == PK_F32) v[i] = rd32(c->r[1] + 8 + so), so += 4;
                    else {
                        so = (so + 7) & ~7u;
                        v[i] = (uint64_t)rd32(c->r[1] + 8 + so) << 32 | rd32(c->r[1] + 12 + so);
                        so += 8;
                    }
                    fi++;
                    continue;
                }
                double d = c->f[1 + fi++].d;
                v[i] = (k == PK_F32) ? pd_f2bits((float)d) : pd_d2bits(d);
            } else if (k == PK_I64) {   /* RKO (23/11/26 18:32) — T8.23 (B): par de registros alineado (r3:r4, r5:r6…), alto primero */
                if (ii & 1) ii++;
                if (ii + 1 < 8) v[i] = (uint64_t)(uint32_t)c->r[3 + ii] << 32 | (uint32_t)c->r[4 + ii];
                else {
                    so = (so + 7) & ~7u;
                    v[i] = (uint64_t)rd32(c->r[1] + 8 + so) << 32 | rd32(c->r[1] + 12 + so);
                    so += 8;
                }
                ii += 2;
            } else {
                uint32_t w;
                if (ii < 8) w = c->r[3 + ii];
                else w = rd32(c->r[1] + 8 + so), so += 4;
                ii++;
                if (i == ce->fmtarg) fmtraw = w;
                if (k == PK_SBV4) w = GMEM_IN_WINDOW(w) ? rd32(w) : 0;   /* MWCC: puntero a la copia */
                v[i] = norm(k, w);
            }
        }
        Ev* ev = ev_add(EV_STUB, idx, t, ce->nargs, v);
        if (pd_vacmp && ev && ce->variadic && (ce->fmtarg >= 0 || ce->vafix)) {   /* T5.73: los variádicos, tras los fijos */
            VaRd vr = {.asm_side = 1, .c = c, .ii = ii, .fi = fi, .so = so, .log = cur, .e = ev};
            va_attach(&vr, ce, fmtraw);
        }
        int bc;   /* T5.53: --retfix y modo bytecode (pila de nodos) */
        uint64_t r = stub_ret(idx, c->r[3], c->r[4], &bc);
        if (noutfix) asm_outstub(c, idx);   /* T5.57: --outstub, antes de machacar los volátiles */
        if (card_on) {   /* RKO (16/11/26 14:49) — T8.5 (A): modo card: la salida del stub (sin la pila del intérprete, como en el C) */
            uint32_t pa[8];
            for (int k = 0; k < 8; k++) pa[k] = c->r[3 + k];
            card_out(idx, r, pa, ii < 8 ? ii : 8, NULL);
        }
        if (mx_on) {   /* RKO (18/11/26 20:31) — T8.9 (A): modo musyx */
            uint32_t pa[8];
            for (int k = 0; k < 8; k++) pa[k] = c->r[3 + k];
            r = mx_stub(idx, r, pa, ii < 8 ? ii : 8, NULL);
            if (idx == mx_idx_arq && ii >= 8 && pa[7]) {   /* el callback del ARQ (interpretado), con r3 = la petición */
                PpcCpu c2 = *c;
                c2.pc = pa[7];
                c2.lr = PPC_RET_MAGIC;
                c2.r[3] = pa[0];
                c2.depth = c->depth + 1;
                uint64_t left = c->steps < ASM_MAX_STEPS ? ASM_MAX_STEPS - c->steps : 1;
                PpcResult rr = ppc_run(&c2, hook, NULL, left);
                if (rr.st != PPC_OK) {
                    c->steps = c2.steps;
                    ppc_call_abort_res = rr;
                    return PPC_CALL_ABORT;
                }
                c->steps = c2.steps;
            }
        }
        if (bc) {
            poison(c, 1, 0);
            c->r[3] = (uint32_t)r;
            return PPC_CALL_HANDLED;
        }
        int ki = ce->ret != PK_VOID && ce->ret != PK_F32 && ce->ret != PK_F64;
        int kf = ce->ret == PK_F32 || ce->ret == PK_F64;
        poison(c, ki, kf);
        if (ki) c->r[3] = (uint32_t)r;
        /* RKO (15/11/26 14:43) — T8.4 (A; revisado por R): OSGetTime devuelve un OSTime (64 bits, r3:r4); el C del arnés lo ve como un
         * entero de 32 bits que x86-64 extiende con ceros (OSTime es un tipo desconocido): en el asm, el mismo valor (r3 = 0, r4 = r) */
        if (ki && !strcmp(ce->name, "OSGetTime")) c->r[4] = (uint32_t)r, c->r[3] = 0;
        if (ce->ret == PK_F32) c->f[1].d = (double)pd_bits2f(r);
        if (ce->ret == PK_F64) c->f[1].d = pd_bits2d(r);
        return PPC_CALL_HANDLED;
    }
    if (t == pd_target.addr) return PPC_CALL_FOLLOW;
    if (pd_vacmp && pd_textfn[0] && (t == pd_textfn[0] || t == pd_textfn[1])) return text_call(c, t, t == pd_textfn[1]);   /* T5.73 */
    for (int i = 0; i < pd_nfollow; i++)
        if (pd_follow[i] == t) {
            if (!tail) libc_depth = c->depth + 1;
            return PPC_CALL_FOLLOW;
        }
    if (ncave && in_cave(t)) return PPC_CALL_FOLLOW;   /* T5.77 (P4): cueva de SCON4 (--cave): se interpreta su asm */
    const GuestFn* g = gfn_by_guest(t);
    if (!g) return PPC_CALL_FOLLOW;   /* no es el inicio de una función: rama local */
    if (gfn_is_unimpl(g)) {
        ev_add(EV_UNIMPL, -1, t, 0, NULL);
        poison(c, 1, 0);
        c->r[3] = 0;
        return PPC_CALL_HANDLED;
    }
    (void)tail;
    return PPC_CALL_FOLLOW;           /* función con C del port: se interpreta su asm */
}

/* ---- memoria ---- */
static uint8_t *base, *snap, *memA;
static uint8_t* mem(void) { return (uint8_t*)gmem_host(MEM_LO); }
static int excluded(uint32_t a) { return a >= STK_LO && a < STK_HI; }

/* ---- símbolos de datos (names.tsv) para los informes ---- */
typedef struct Sym { uint32_t a; char* n; } Sym;
static Sym* syms;
static int nsyms;
static int sym_cmp(const void* x, const void* y) {
    uint32_t a = ((const Sym*)x)->a, b = ((const Sym*)y)->a;
    return a < b ? -1 : a > b;
}
static void load_names(const char* path) {
    FILE* f = path ? fopen(path, "r") : NULL;
    if (!f) return;
    char line[512];
    int cap = 0;
    while (fgets(line, sizeof line, f)) {
        char *orig = strtok(line, "\t"), *c = strtok(NULL, "\t"), *ad = strtok(NULL, "\t");
        if (!orig || !c || !ad || strncmp(ad, "0x", 2)) continue;
        if (nsyms == cap) syms = realloc(syms, (cap = cap ? cap * 2 : 4096) * sizeof(Sym));
        syms[nsyms].a = (uint32_t)strtoul(ad, NULL, 16);
        syms[nsyms++].n = strdup(orig);
    }
    fclose(f);
    qsort(syms, nsyms, sizeof(Sym), sym_cmp);
}
static const char* symname(uint32_t a, char* buf, int n) {
    if (a >= SCR_LO && a < SCR_HI) { snprintf(buf, n, "prueba+0x%X", a - SCR_LO); return buf; }
    if (a >= RET_LO && a < RET_HI) { snprintf(buf, n, "ret+0x%X", a - RET_LO); return buf; }
    int lo = 0, hi = nsyms - 1, best = -1;
    while (lo <= hi) {
        int m = (lo + hi) / 2;
        if (syms[m].a <= a) { best = m; lo = m + 1; } else hi = m - 1;
    }
    if (best >= 0 && a - syms[best].a < 0x10000) snprintf(buf, n, "%s+0x%X", syms[best].n, a - syms[best].a);
    else snprintf(buf, n, "0x%08X", a);
    return buf;
}

/* ---- casos ---- */
typedef struct Input {
    uint64_t iv[PD_MAXARGS];
    double fv[PD_MAXARGS];
    int ni, nf;
    uint32_t vm_pc, vm_op;
} Input;

static void fill_bss(const BootState* bs) {
    uint32_t lo = bs->dol.bss_addr, hi = bs->dol.bss_addr + bs->dol.bss_size;
    for (uint32_t a = lo; a < hi; a += 4) {
        int in_data = 0;
        for (int i = 0; i < 11; i++) {
            const DolSection* s = &bs->dol.data[i];
            if (s->size && a >= s->addr && a < s->addr + s->size) { in_data = 1; break; }
        }
        if (!in_data) wr32(a, pword());
    }
}

static uint32_t vm_desc(void) {
    uint64_t r = rnd() % 20;
    if (r < 14) return (uint32_t)(rnd() % 0x16);          /* registro del hilo (no ST_PC/ST_SP) */
    if (r < 16) return 0x18 + (uint32_t)(rnd() % 0x17);   /* global */
    if (r < 18) return 0x40 | (uint32_t)(rnd() % 0x16);   /* [reg + imm32] */
    static const uint8_t SP[] = {0x30, 0x32, 0x33, 0x34, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F};
    return SP[rnd() % sizeof SP];   /* especiales de RegGP (0x31 y 0x35-0x38 no existen: dejan *a sin escribir) */
}

static int vm_group;
static void make_vm(Input* in, int cs) {
    _SEQ_T* s = (_SEQ_T*)gmem_host(VM_SEQ);
    SREG_T* rg = (SREG_T*)gmem_host(VM_REG);
    s->size = 0x400;
    s->nthreads = 3;
    s->nglob = 0x20;
    s->nstack = 0x40;
    s->reg = VM_REG;
    s->glob = SCR_LO + 0x8000;
    s->stack = VM_STK;
    s->script = VM_SCR;
    for (int t = 0; t < 3; t++)
        for (int i = 0; i < 0x18; i++) rg[t].r[i] = (s32)pword();
    rg[0].r[SG_SEQ + 0] = 0x400;
    rg[0].r[SG_SEQ + 1] = 3;
    rg[0].r[SG_SEQ + 2] = 0x20;
    rg[0].r[SG_SEQ + 3] = 0x40;
    rg[0].r[SG_SEQ + 4] = VM_REG;
    rg[0].r[SG_SEQ + 5] = SCR_LO + 0x8000;
    rg[0].r[SG_SEQ + 6] = VM_STK;
    rg[0].r[SG_SEQ + 8] = VM_SCR;
    rg[1].r[ST_PC] = VM_PC;
    rg[1].r[ST_SP] = VM_STK + 0x800;
    int nsub = opt_maxsub >= 0 ? opt_maxsub + 2 : 0x100;
    uint32_t sub = opt_sub >= 0 ? (uint32_t)opt_sub : (uint32_t)(cs % nsub);
    uint32_t op = (uint32_t)vm_group << 24 | (sub & 0xFF) << 16 | vm_desc() << 8 | vm_desc();
    if (rnd() % 4 == 0) op = (op & 0xFFFF00FFu) | (uint32_t)(rnd() % 8) << 8;   /* cuentas pequeñas en el byte 1 */
    wr32(VM_PC, op);
    for (int i = 1; i < 32; i++) {
        uint32_t w = pword();
        if (rnd() % 3 == 0) w = (uint32_t)(rnd() % 0x40) * 4;   /* desplazamientos/ids pequeños */
        wr32(VM_PC + 4 * i, w);
    }
    in->ni = 3;
    in->nf = 0;
    in->iv[0] = VM_SEQ;
    in->iv[1] = VM_REG + sizeof(SREG_T);
    in->iv[2] = VM_PC;
    in->vm_pc = VM_PC;
    in->vm_op = op;
}

/* RKO (02/10/26 19:57) — T5.49: --alias. Los punteros aleatorios casi nunca coinciden, así que las ramas «si dest es la
 * misma que src» (HSD_MtxInverseConcat, PSMTXConcat…) se quedaban sin cubrir. Con --alias, cada puntero a partir del
 * segundo repite uno anterior con probabilidad 1/3. Sin la opción no se consume azar extra: los casos no cambian. */
static int opt_alias = 0;

static void make_generic(Input* in) {
    static const float F[] = {0.0f, 1.0f, -1.0f, 0.5f, 2.0f, 100.0f, 0.25f, -3.5f};
    static const int I[] = {0, 1, 2, 3, 4, -1, 0x10, 5};
    int ptrs[16], np = 0;
    in->ni = in->nf = 0;
    for (int i = 0; i < pd_target.nargs; i++) {
        int k = pd_target.kind[i];
        uint64_t r = rnd();
        if (k == PK_F32 || k == PK_F64) {
            in->fv[in->nf++] = (r % 4 == 0) ? (double)(int)(r >> 40) / 256.0
                               : (opt_hard && (r >> 60 & 1)) ? (double)hard_f(r)   /* T5.53: --hard-floats */
                               : (double)F[r % 8];
        } else if (k == PK_OUTP) {
            in->iv[in->ni++] = OUT_A + 4 * (uint32_t)i;
        } else if (k == PK_SBV4) {
            in->iv[in->ni++] = (uint32_t)(r >> 16);   /* los 4 bytes del struct, como palabra big-endian */
        } else if (k == PK_PTR) {
            in->iv[in->ni++] = (r % 16 == 0) ? 0 : SCR_LO + (((uint32_t)(r >> 8) % (SCR_HI - SCR_LO - 0x2000)) & ~7u);
            if (opt_alias && np > 0) {
                uint64_t q = rnd();
                if (q % 3 == 0) in->iv[in->ni - 1] = in->iv[ptrs[(q >> 8) % (uint64_t)np]];
            }
            if (np < 16) ptrs[np++] = in->ni - 1;
        } else {
            uint64_t v = (nconsts && r % 3 == 0) ? pconst()
                         : (r % 8 < 6) ? (uint64_t)(uint32_t)I[(r >> 8) % 8] : (r % 8 == 6 ? (r >> 16) & 0xFF : pword());
            in->iv[in->ni++] = norm(k, v);
        }
    }
}

/* ==== RKO (02/10/26 16:02) — T5.47: modos dirigidos (--mode NOMBRE) ====
 * Las entradas aleatorias casi nunca forman estructuras coherentes (un personaje con su modelo y sus huecos, un flujo de
 * claves de FObj, una lista de luces), así que las ramas que las necesitan se quedaban sin cubrir. Un modo, en cada
 * caso y después de make_generic (sin --mode no se llama: los casos aleatorios no cambian), monta el «mundo» de su
 * tipo con los structs de include/ en MODE_LO..MODE_HI (zona de pruebas; lo no rellenado queda con las palabras
 * aleatorias) y en los globales que lo enlazan (GameCfg.chr, lista de luces actuales, tablas de GObj), y da un valor a
 * cada papel (rol): un puntero o, en los papeles float, un número. Después pone esos valores en los argumentos:
 *   1. --mode-args r0,r1,… por posición (ROL; «_» o «-» = dejarlo aleatorio; vacío = automático);
 *   2. automático por el nombre del parámetro en la definición (gcc -aux-info), con la tabla de alias de abajo (solo
 *      argumentos puntero; los papeles float solo en floats; cb también en enteros: HSD_ObjUpdateFunc se clasifica como
 *      entero);
 *   3. el primer argumento puntero que siga libre recibe el papel principal del modo (chr, fobj, lobj, gobj).
 * El resto de argumentos sigue aleatorio. La asignación se imprime al empezar («modo …:»). */
/* RKO (03/10/26 17:03) — T5.51: modo «dyn» (estado de hueso de modeldyn: e con su objeto o, huecos de 0xB4 B y vector
 * v), el arnés privado de los revisores de T5.50 (tools/ppcdiff/pendiente/t550_dyn_mode.py). Con él salieron 12
 * mutaciones de fn_80073F1C, fn_800754A8 y fn_80075364 que el modo aleatorio no veía. Los mismos casos que aquel arnés
 * con la misma semilla. --mode-args acepta también los nombres automáticos del modo (e, slots, i, v…). */
#define MODE_LO 0x80D00000u   /* objetos de los modos (asignación lineal por caso) */
#define MODE_HI 0x80E00000u

/* RKO (04/10/26 08:58) — T5.53: team, col, bytecode, vmchr (solo grupos de la VM), gen y ptcl */
/* RKO (09/10/26 20:13) — T5.57: disp y dsub (psdisp, T5.55) y anim (*ForeachAnim, T5.54) */
/* RKO (16/11/26 14:49) — T8.5 (A): card (la tarjeta del juego: memory_card.c, code_80088390.c, code_8008eba0.c) */
/* RKO (18/11/26 20:26) — T8.9 (A): musyx (los datos y los grupos de MusyX: synthdata.c, s_data.c; ver «modo musyx» más abajo) */
/* RKO (23/11/26 06:46) — T8.20 (D): hvqm4 (el decodificador de vídeo de Hudson con flujos reales de los .h4m; ver «modo hvqm4» más abajo) */
enum { M_CHR, M_FOBJ, M_LOBJ, M_GOBJ, M_DYN, M_TEAM, M_COL, M_BC, M_VMCHR, M_GEN, M_PTCL, M_DISP, M_DSUB, M_ANIM, M_CARD, M_MUSYX, M_HVQM4, M_N };
static const char* const mode_name[M_N] = {"chr", "fobj", "lobj", "gobj", "dyn", "team", "col", "bytecode", "vmchr", "gen",
                                           "ptcl", "disp", "dsub", "anim", "card", "musyx", "hvqm4"};
#define MODE_LIST "chr, fobj, lobj, gobj, dyn, team, col, bytecode, vmchr, gen, ptcl, disp, dsub, anim, card, musyx, hvqm4"
static int opt_mode = -1;
static const char* opt_mode_args = NULL;
/* RKO (04/10/26 08:58) — T5.53: --mode-opt CLAVE[=VALOR] (repetible): ajustes de un modo (bytecode: prog, un, bin, dump;
 * team: t0or, t128_N; ptcl: prog, kind, life; T5.57: dsub: kind). Sustituyen a las variables PD_* de los arneses
 * privados */
#define MAXMOPT 16
static const char* mopt_k[MAXMOPT];
static const char* mopt_v[MAXMOPT];
static int nmopt;
static const char* mopt(const char* k) {
    for (int i = nmopt - 1; i >= 0; i--)
        if (!strcmp(mopt_k[i], k)) return mopt_v[i];
    return NULL;
}

enum {
    R_MTX, R_VEC, R_CB, R_CB1, R_CB2,
    R_CHR, R_CHR2, R_MODEL, R_TWIN, R_SLOT, R_JOBJ, R_CAM, R_COBJ, R_VMTX, R_PLAYER,
    R_FOBJ, R_FOBJDESC, R_RATE,
    R_LOBJ, R_COLOR, R_LDESC, R_LANIM, R_LINFO,
    R_GOBJ, R_PROC,
    R_DYNE, R_DYNO, R_DYNS, R_DYNV, R_DYNI,
    /* T5.53 */
    R_TCHR, R_TCHR2, R_TNODE, R_TNODE2,
    R_COLN, R_COLM2, R_COLI, R_COLMASK, R_COLEXCL, R_COLPOOL, R_COLDYN, R_COLR, R_COLM, R_COLE, R_COLQ, R_COLV,
    R_BCPROG, R_BCARGS, R_BCN,
    R_GEN, R_GSRT, R_GJOBJ,
    R_PTCL, R_PPREV, R_PGEN, R_PSRT,
    /* T5.57 */
    R_DSP, R_DSHAPE, R_DMASK, R_DMODE,
    R_ACB, R_AOBJ, R_AJOBJ, R_ADOBJ, R_ACOBJ, R_ALOBJ, R_AARG, R_ACBT, R_AMASK, R_ATYPE,
    /* T8.5 */
    R_CCHAN, R_COP, R_CHDR, R_CSTAT, R_CFI, R_CBUF, R_CTPL, R_CDESC,
    /* T8.9 */
    R_XID, R_XGID, R_XDATA, R_XNUM, R_XPRJ, R_XSDIR, R_XPOOL, R_XSAM, R_XFX, R_XARAM, R_XSMP, R_XOUT, R_XTYPE, R_XREM,
    R_XBASE, R_XLEN, R_XENT, R_XVOZ,
    /* T8.10 (A): las voces del sintetizador (mx_voces) */
    R_XSV, R_XVI, R_XVID, R_XPRIO, R_XMAXV, R_XALLOC, R_XFXF, R_XMAST, R_XREF,
    /* T8.11 (A): el mundo de macros (mx_macros) */
    R_XSTEP, R_XMST,
    /* T8.12 (C): el mundo MIDI (mx_entradas; solo con las inp*: R_XCTRL..R_XBOOL contiguos) */
    R_XCTRL, R_XCHAN, R_XSET, R_XVAL, R_XSV2, R_XCDEST, R_XSCALE, R_XCOMB, R_XSTUDIO, R_XINDEX, R_XBOOL,
    /* T8.12 (B): las envolventes ADSR y la API (mx_adsr; sin alias: solo con --mode-args y solo con las 15 de B, mx_b12) */
    R_XADSR, R_XRT, R_XTC, R_XOUT2, R_XNPARA, R_XAUX, R_XMIDI, R_XOMODE, R_XAST, R_XAUX2, R_XMIDI2,
    /* T8.13 (A): el mundo de la DSP (mx_dsp) */
    R_XNSD, R_XSTP, R_XDSPV,
    /* T8.13 (B): SortVoices (mx_b13) */
    R_XVOX, R_XVL, R_XVR,
    /* T8.13 (C): salCalcVolume y sndBSearch (mx_c13; sin alias: solo con --mode-args y solo con esas dos) */
    R_XVINF, R_XVTAB, R_XFVOL, R_XPAN, R_XSPAN, R_XFAUX, R_XFAUX2, R_XITD, R_XDPL2, R_XBKEY, R_XBBASE, R_XBNUM, R_XBLEN, R_XBCMP,
    /* T8.14 (B): streams, muestras virtuales, secuencias y tono (mx_b14; sin alias: solo con --mode-args y solo con las 18 de B) */
    R_XB14A, R_XB14B,
    /* T8.14 (C): snd3d, reverb HI y eco (mx_c14; sin alias: solo con --mode-args y solo con las 18 de C; el valor depende de la función) */
    R_XC14A, R_XC14B, R_XC14C, R_XC14D, R_XC14E, R_XC14F, R_XC14G, R_XC14F1, R_XC14F2, R_XC14F3, R_XC14F4, R_XC14F5, R_XC14F6,
    /* T8.14 (A): el secuenciador (mx_seq; sin alias: solo con --mode-args y solo con las 17 de seq.c, mx_a14) */
    R_XSQID, R_XSQI, R_XSQTR, R_XSQSEC, R_XSQDT, R_XSQEV, R_XSQLF, R_XSQCI, R_XSQOUT, R_XSQB, R_XSQPG, R_XSQPG2, R_XSQMS, R_XSQARR,
    R_XSQPP, R_XSQST, R_XSQGID, R_XSQMODE, R_XSQSPD,
    R_N
};
#define MB(m) (1u << (m))
#define M_ALL ((1u << M_N) - 1)
typedef struct RoleDef {
    const char* name;
    uint32_t modes;   /* modos que lo montan */
    int is_float;
} RoleDef;
static const RoleDef roles[R_N] = {
    [R_MTX] = {"mtx", M_ALL, 0},      /* matriz 3×4 (0x30 B) de floats sensatos */
    [R_VEC] = {"vec", M_ALL, 0},      /* HSD_Vec3 */
    [R_CB] = {"cb", M_ALL, 0},        /* callback sintético cb3 (obj, type, *val): HSD_ObjUpdateFunc */
    [R_CB1] = {"cb1", M_ALL, 0},
    [R_CB2] = {"cb2", M_ALL, 0},
    [R_CHR] = {"chr", MB(M_CHR), 0},
    [R_CHR2] = {"chr2", MB(M_CHR), 0},
    [R_MODEL] = {"model", MB(M_CHR), 0},
    [R_TWIN] = {"twin", MB(M_CHR), 0},
    [R_SLOT] = {"slot", MB(M_CHR), 0},
    [R_JOBJ] = {"jobj", MB(M_CHR), 0},
    [R_CAM] = {"cam", MB(M_CHR), 0},
    [R_COBJ] = {"cobj", MB(M_CHR) | MB(M_LOBJ) | MB(M_GOBJ), 0},   /* T5.51: dyn no lo monta (antes, M_ALL sin fobj) */
    [R_VMTX] = {"vmtx", MB(M_CHR) | MB(M_LOBJ) | MB(M_GOBJ), 0},
    [R_PLAYER] = {"player", MB(M_CHR), 0},
    [R_FOBJ] = {"fobj", MB(M_FOBJ), 0},
    [R_FOBJDESC] = {"fobjdesc", MB(M_FOBJ), 0},
    [R_RATE] = {"rate", MB(M_FOBJ), 1},
    [R_LOBJ] = {"lobj", MB(M_LOBJ) | MB(M_GOBJ), 0},
    [R_COLOR] = {"color", MB(M_LOBJ) | MB(M_GOBJ), 0},
    [R_LDESC] = {"ldesc", MB(M_LOBJ) | MB(M_GOBJ), 0},
    [R_LANIM] = {"lanim", MB(M_LOBJ) | MB(M_GOBJ), 0},
    [R_LINFO] = {"linfo", MB(M_LOBJ) | MB(M_GOBJ), 0},
    [R_GOBJ] = {"gobj", MB(M_GOBJ), 0},
    [R_PROC] = {"proc", MB(M_GOBJ), 0},
    [R_DYNE] = {"dyne", MB(M_DYN), 0},   /* estado de hueso (0xA4 B) */
    [R_DYNO] = {"dyno", MB(M_DYN), 0},   /* su objeto (e+0xC) */
    [R_DYNS] = {"dyns", MB(M_DYN), 0},   /* tabla de 0x110 huecos de 0xB4 B */
    [R_DYNV] = {"dynv", MB(M_DYN), 0},   /* vector de 8 floats */
    [R_DYNI] = {"dyni", MB(M_DYN), 0},   /* índice de hueco 0-5 (argumento entero) */
    /* T5.53: team (t551_chrB_harness.diff) */
    [R_TCHR] = {"tchr", MB(M_TEAM), 0},     /* personaje de una lista de equipo */
    [R_TCHR2] = {"tchr2", MB(M_TEAM), 0},   /* otro (puede repetir) */
    [R_TNODE] = {"tnode", MB(M_TEAM), 0},   /* nodo de lista (0x14 B) */
    [R_TNODE2] = {"tnode2", MB(M_TEAM), 0},
    /* T5.53: col (t551_md_harness.diff) */
    [R_COLN] = {"coln", MB(M_COL), 0},         /* nodo de huesos dinámicos (0x40 B + n restricciones) */
    [R_COLM2] = {"colm2", MB(M_COL), 0},       /* el primer nodo (NULL 1/16) */
    [R_COLI] = {"coli", MB(M_COL), 0},         /* índice de restricción (entero) */
    [R_COLMASK] = {"colmask", MB(M_COL), 0},   /* máscara (entero) */
    [R_COLEXCL] = {"colexcl", MB(M_COL), 0},   /* exclusión (entero) */
    [R_COLPOOL] = {"colpool", MB(M_COL), 0},   /* DynList del pool (cadena por +0xC) */
    [R_COLDYN] = {"coldyn", MB(M_COL), 0},     /* objeto con el nodo en +0x124 */
    [R_COLR] = {"colr", MB(M_COL), 0},         /* restricción de c o de m2 */
    [R_COLM] = {"colm", MB(M_COL), 0},         /* modelo: +0x104 dyn, +0x108 m2 */
    [R_COLE] = {"cole", MB(M_COL), 0},         /* estado de hueso con los huecos de +0x62 */
    [R_COLQ] = {"colq", MB(M_COL), 0},         /* otra restricción */
    [R_COLV] = {"colv", MB(M_COL), 0},         /* vector de 8 coordenadas */
    /* T5.53: bytecode (t551_bytecode_harness.diff) */
    [R_BCPROG] = {"bcprog", MB(M_BC), 0},   /* programa (NULL 1/64) */
    [R_BCARGS] = {"bcargs", MB(M_BC), 0},   /* args[16] */
    [R_BCN] = {"bcn", MB(M_BC), 0},         /* nº de args 1-8 (entero) */
    /* T5.53: gen (t552_gen_world.py, t552_gen_part.py) */
    [R_GEN] = {"gen", MB(M_GEN), 0},     /* generador de la lista de vivos */
    [R_GSRT] = {"gsrt", MB(M_GEN), 0},   /* su AppSRT */
    [R_GJOBJ] = {"gjobj", MB(M_GEN), 0}, /* su JObj */
    /* T5.53: ptcl (t552_psi_run.py) */
    [R_PTCL] = {"ptcl", MB(M_PTCL), 0},   /* partícula con programa */
    [R_PPREV] = {"pprev", MB(M_PTCL), 0}, /* anterior de la lista (+0x0 = ptcl) o NULL */
    [R_PGEN] = {"pgen", MB(M_PTCL), 0},   /* su generador */
    [R_PSRT] = {"psrt", MB(M_PTCL), 0},   /* AppSRT */
    /* T5.57: dsub y disp (copia privada de psdisp de T5.55) */
    [R_DSP] = {"dsp", MB(M_DSUB), 0},       /* partícula de dibujo */
    [R_DSHAPE] = {"dshape", MB(M_DSUB), 0}, /* tabla de forma o 0 (también en enteros) */
    [R_DMASK] = {"dmask", MB(M_DISP), 0},   /* máscara de listas de psDispParticles (entero) */
    [R_DMODE] = {"dmode", MB(M_DISP), 0},   /* modo 1-2 (a veces 0, 3 o -1; entero) */
    /* T5.57: anim (arnés privado de T5.54, *ForeachAnim) */
    [R_ACB] = {"acb", MB(M_ANIM), 0},       /* el callback cb4 */
    [R_AOBJ] = {"aobj_t", MB(M_ANIM), 0},   /* el objeto del tipo del caso (atype) */
    [R_AJOBJ] = {"ajobj", MB(M_ANIM), 0},   /* árbol de JObj */
    [R_ADOBJ] = {"adobj", MB(M_ANIM), 0},   /* lista de DObj */
    [R_ACOBJ] = {"acobj", MB(M_ANIM), 0},   /* CObj con sus WObj */
    [R_ALOBJ] = {"alobj", MB(M_ANIM), 0},   /* lista de LObj */
    [R_AARG] = {"aarg", MB(M_ANIM), 0},     /* el argumento (4 B: float o puntero) */
    [R_ACBT] = {"acbt", MB(M_ANIM), 0},     /* cb_type 0-13 (entero) */
    [R_AMASK] = {"amask", MB(M_ANIM), 0},   /* máscara de tipos (entero) */
    [R_ATYPE] = {"atype", MB(M_ANIM), 0},   /* tipo de objeto de HSD_ForeachAnim (entero) */
    /* RKO (16/11/26 14:49) — T8.5 (A): card */
    [R_CCHAN] = {"cchan", MB(M_CARD), 0},   /* canal 0/1 (entero) */
    [R_COP] = {"cop", MB(M_CARD), 0},       /* estado de la operación (lbl_8020CD78) */
    [R_CHDR] = {"chdr", MB(M_CARD), 0},     /* cabecera del fichero (lbl_8020BE90 o una copia en la zona) */
    [R_CSTAT] = {"cstat", MB(M_CARD), 0},   /* CARDStat (0x6C B) */
    [R_CFI] = {"cfi", MB(M_CARD), 0},       /* CARDFileInfo (0x14 B) */
    [R_CBUF] = {"cbuf", MB(M_CARD), 0},     /* búfer de 0x4000 B (2 bloques) con la suma propia en +0x3FFC (la mitad, buena) */
    [R_CTPL] = {"ctpl", MB(M_CARD), 0},     /* TPL ya reubicado (banner/icono) */
    [R_CDESC] = {"cdesc", MB(M_CARD), 0},   /* descripción de iconos (como lbl_8020C004) */
    /* RKO (18/11/26 20:26) — T8.9 (A): musyx (enteros salvo los punteros marcados) */
    [R_XID] = {"mxid", MB(M_MUSYX), 0},       /* id de la tabla de la función (keymap, capa, curva, macro, muestra o efecto) */
    [R_XGID] = {"mxgid", MB(M_MUSYX), 0},     /* id de grupo (los de los bancos, a veces otro) */
    [R_XDATA] = {"mxdata", MB(M_MUSYX), 0},   /* puntero: datos de un macro/curva/mapa/capa (en un .poo o en la zona; NULL 1/8) */
    [R_XNUM] = {"mxnum", MB(M_MUSYX), 0},     /* tamaño de una capa / número de efectos (el real 3/4) */
    [R_XPRJ] = {"mxprj", MB(M_MUSYX), 0},     /* puntero: .pro de un banco (cadena de GROUP_DATA) */
    [R_XSDIR] = {"mxsdir", MB(M_MUSYX), 0},   /* puntero: .sdi del mismo banco (SDIR_DATA hasta id 0xFFFF) */
    [R_XPOOL] = {"mxpool", MB(M_MUSYX), 0},   /* puntero: .poo del mismo banco (POOL_DATA; NULL 1/8 en InsertData) */
    [R_XSAM] = {"mxsam", MB(M_MUSYX), 0},     /* puntero: .sam del mismo banco */
    [R_XFX] = {"mxfx", MB(M_MUSYX), 0},       /* puntero: FX_TAB del grupo de efectos */
    [R_XARAM] = {"mxaram", MB(M_MUSYX), 0},   /* puntero: ARAMInfo (el de gsCurrent 3/4) */
    [R_XSMP] = {"mxsmp", MB(M_MUSYX), 0},     /* puntero: SAMPLE_INFO de salida */
    [R_XOUT] = {"mxout", MB(M_MUSYX), 0},     /* puntero: u16 de salida */
    [R_XTYPE] = {"mxtype", MB(M_MUSYX), 0},   /* tipo de dato de InsertData: 0-4 (otro 1/16) */
    [R_XREM] = {"mxrem", MB(M_MUSYX), 0},     /* 0 insertar / 1 quitar */
    [R_XBASE] = {"mxbase", MB(M_MUSYX), 0},   /* base de ARAM (0x4000 3/4) */
    [R_XLEN] = {"mxlen", MB(M_MUSYX), 0},     /* tamaño de ARAM (0x600000 3/4) */
    [R_XENT] = {"mxent", MB(M_MUSYX), 0},     /* puntero: una entrada de las tablas (p1/p2 de los *cmp) */
    [R_XVOZ] = {"mxvoz", MB(M_MUSYX), 0},     /* índice de voz de dspVoice (< 64; otro 1/16) */
    /* RKO (18/11/26 23:43) — T8.10 (A): las voces del sintetizador (mx_voces, al final de world_musyx) */
    [R_XSV] = {"mxsv", MB(M_MUSYX), 0},       /* puntero: una SYNTH_VOICE de synthVoice (viva 3/4, libre 1/8, bloqueada 1/8) */
    [R_XVI] = {"mxvi", MB(M_MUSYX), 0},       /* índice de voz < voiceNum (0xFFFFFFFF 1/16) */
    [R_XVID] = {"mxvid", MB(M_MUSYX), 0},     /* id de voz: un vid de vidRoot 1/2, un id interno vivo 1/4, -1 1/8, otro 1/8 */
    [R_XPRIO] = {"mxprio", MB(M_MUSYX), 0},   /* prioridad: una presente 1/2, vecina 1/4, otra 1/4 */
    [R_XMAXV] = {"mxmaxv", MB(M_MUSYX), 0},   /* maxVoices: < 8 1/2, <= voiceNum 1/4, 0xFF 1/4 */
    [R_XALLOC] = {"mxalloc", MB(M_MUSYX), 0}, /* allocId: uno de los de las voces 3/4 */
    [R_XFXF] = {"mxfxf", MB(M_MUSYX), 0},     /* fxFlag: 0/1 (otro 1/8) */
    [R_XMAST] = {"mxmast", MB(M_MUSYX), 0},   /* isMaster: 0/1 (otro 1/8) */
    [R_XREF] = {"mxref", MB(M_MUSYX), 0},     /* puntero: lista de id de macro/muestra (sueltos y rangos 0x8000|a, b; fin 0xFFFF) */
    /* RKO (19/11/26 02:21) — T8.11 (A): el mundo de macros (mx_macros, tras mx_trabajos y mxvol) */
    [R_XSTEP] = {"mxstep", MB(M_MUSYX), 0},   /* puntero: un MSTEP (el cstep estático de macHandleActive 3/4, un paso de un programa 1/4) */
    [R_XMST] = {"mxmst", MB(M_MUSYX), 0},     /* MAC_STATE: 0-2 (otro 1/8) */
    /* RKO (19/11/26 07:26) — T8.12 (C): el mundo MIDI (mx_entradas, tras mx_macros); solo cuando la función bajo prueba es inp* o
     * _GetInputValue (mode_setup), para no cambiar los casos de las demás */
    [R_XCTRL] = {"mxctrl", MB(M_MUSYX), 0},   /* número de controlador «interesante» (o cualquiera) */
    [R_XCHAN] = {"mxchan", MB(M_MUSYX), 0},   /* canal MIDI: el de una voz 1/2 (también 0xFF), < 16, 0xFF u otro */
    [R_XSET] = {"mxset", MB(M_MUSYX), 0},     /* juego MIDI: el de esa voz 1/2, < 8, 0xFF u otro */
    [R_XVAL] = {"mxval", MB(M_MUSYX), 0},     /* valor: 7 bits, 14 bits, bordes u otro */
    [R_XSV2] = {"mxsv2", MB(M_MUSYX), 0},     /* puntero: otra SYNTH_VOICE de synthVoice (dvoice) */
    [R_XCDEST] = {"mxcdest", MB(M_MUSYX), 0}, /* puntero: una CTRL_DEST (de la voz del papel 1/2, de inpAuxA/B 1/4, suelta 1/4) */
    [R_XSCALE] = {"mxscale", MB(M_MUSYX), 0}, /* escala de una fuente: 0x10000, negativas, topes */
    [R_XCOMB] = {"mxcomb", MB(M_MUSYX), 0},   /* combine: 0-3 (otro 1/4) */
    [R_XSTUDIO] = {"mxstudio", MB(M_MUSYX), 0}, /* estudio < 8 (otro 1/8) */
    [R_XINDEX] = {"mxindex", MB(M_MUSYX), 0}, /* índice de auxiliar < 4 (otro 1/8) */
    [R_XBOOL] = {"mxbool", MB(M_MUSYX), 0},   /* 0/1 (otro 1/8): isVar, coldReset */
    /* RKO (19/11/26 07:28) — T8.12 (B): mx_adsr (al final de world_musyx, solo con las 15 de B) */
    [R_XADSR] = {"mxadsr", MB(M_MUSYX), 0},   /* puntero: ADSR_VARS en cada modo y estado (lineal, DLS, otro) */
    [R_XRT] = {"mxrt", MB(M_MUSYX), 0},       /* rtime: 0 1/4, pequeño, de 16 bits, cualquiera */
    [R_XTC] = {"mxtc", MB(M_MUSYX), 0},       /* tiempo en cents: 0, ±8 octavas, cualquiera, topes */
    [R_XOUT2] = {"mxout2", MB(M_MUSYX), 0},   /* puntero: otro u16 de salida (adsr_delta) */
    [R_XNPARA] = {"mxnpara", MB(M_MUSYX), 0}, /* numPara de sndFXStartPara: 0-3 (con --va de 3 pares) */
    [R_XAUX] = {"mxaux", MB(M_MUSYX), 0},     /* callback o usuario auxiliar: 0 1/4, una palabra */
    [R_XMIDI] = {"mxmidi", MB(M_MUSYX), 0},   /* MIDI auxiliar: 0xFF 1/2, otro */
    [R_XOMODE] = {"mxomode", MB(M_MUSYX), 0}, /* modo de salida: 0-3 (cualquiera 1/8) */
    [R_XAST] = {"mxast", MB(M_MUSYX), 0},     /* estudio de la API: < 8 (otro 1/4) */
    [R_XAUX2] = {"mxaux2", MB(M_MUSYX), 0},   /* como mxaux, independiente (el auxiliar B) */
    [R_XMIDI2] = {"mxmidi2", MB(M_MUSYX), 0}, /* como mxmidi, independiente (el auxiliar B) */
    /* RKO (19/11/26 10:08) — T8.13 (A): mx_dsp (al final de world_musyx, solo con mx_dsp_on) */
    [R_XNSD] = {"mxnsd", MB(M_MUSYX), 0},     /* nsDelay de salBuildCommandList: < 200 1/4, hasta ~5000 (el tope de ciclos), cualquiera 1/16 */
    [R_XSTP] = {"mxstp", MB(M_MUSYX), 0},     /* puntero: un DSPstudioinfo de dspStudio (activo 3/4) */
    [R_XDSPV] = {"mxdspv", MB(M_MUSYX), 0},   /* puntero: una DSPvoice de dspVoice (de la lista de su estudio 3/4) */
    /* RKO (19/11/26 10:20) — T8.13 (B): SortVoices (sin alias, solo por --mode-args; mx_b13) */
    [R_XVOX] = {"mxvox", MB(M_MUSYX), 0},     /* puntero: voices$341 con 64 DSPvoice* de dspVoice (repetidas a veces, prio con empates) */
    [R_XVL] = {"mxvl", MB(M_MUSYX), 0},       /* l: 0-63 (a veces > r) */
    [R_XVR] = {"mxvr", MB(M_MUSYX), 0},       /* r: 0-63 */
    /* RKO (19/11/26 10:21) — T8.13 (C): mx_c13 (al final de world_musyx, solo con salCalcVolume y sndBSearch: mx_c13_on) */
    [R_XVINF] = {"mxvinf", MB(M_MUSYX), 0},   /* puntero: SAL_VOLINFO de salida (0x24 B, con basura) */
    [R_XVTAB] = {"mxvtab", MB(M_MUSYX), 0},   /* voltab_index: 0 1/2, 1 3/8, otro u8 1/8 */
    [R_XFVOL] = {"mxfvol", MB(M_MUSYX), 1},   /* volumen: k/127, [0, 1], 0, 1, algo > 1, negativo, NaN, inf */
    [R_XPAN] = {"mxpan", MB(M_MUSYX), 0},     /* pan: 0..0x7F0000, 0x800000, bordes de 0x10000, múltiplos de 0x10000, grandes */
    [R_XSPAN] = {"mxspan", MB(M_MUSYX), 0},   /* span: como mxpan (independiente; igual a pan 1/8) */
    [R_XFAUX] = {"mxfaux", MB(M_MUSYX), 1},   /* auxa: como mxfvol (independiente) */
    [R_XFAUX2] = {"mxfaux2", MB(M_MUSYX), 1}, /* auxb: como mxfvol (independiente) */
    [R_XITD] = {"mxitd", MB(M_MUSYX), 0},     /* itd: 0 1/2, 1 3/8, otro 1/8 */
    [R_XDPL2] = {"mxdpl2", MB(M_MUSYX), 0},   /* dpl2: 0 1/2, 1 3/8, otro 1/8 */
    [R_XBKEY] = {"mxbkey", MB(M_MUSYX), 0},   /* sndBSearch: clave (id de la tabla 1/2, por debajo, por encima, cualquiera; una entrada 1/16) */
    [R_XBBASE] = {"mxbbase", MB(M_MUSYX), 0}, /* sndBSearch: tabla ordenada por el id u16 del comparador (repetidos a veces) */
    [R_XBNUM] = {"mxbnum", MB(M_MUSYX), 0},   /* sndBSearch: número de entradas: 0, negativo, 1, 2, hasta 300 */
    [R_XBLEN] = {"mxblen", MB(M_MUSYX), 0},   /* sndBSearch: tamaño de la entrada (el de la tabla del comparador; otro 1/8) */
    [R_XBCMP] = {"mxbcmp", MB(M_MUSYX), 0},   /* sndBSearch: comparador de consola (maccmp, smpcmp, curvecmp, layercmp, fxcmp) */
    /* RKO (19/11/26 13:24) — T8.14 (B): mx_b14 (al final de world_musyx, solo con las 18 de B); el valor depende de la función */
    [R_XB14A] = {"mxb14a", MB(M_MUSYX), 0},   /* voz de un stream (streamKill), voiceID/pubID de un búfer virtual, VS_BUFFER*, vid de una nota, tecla */
    [R_XB14B] = {"mxb14b", MB(M_MUSYX), 0},   /* cpos frente a sb->last (vsUpdateBuffer), sInfo (sndGetPitch: -1 1/4) */
    /* RKO (19/11/26 13:48) — T8.14 (C): mx_c14 (al final de world_musyx, solo con las 18 de C); qué es cada uno, en mx_c14() */
    [R_XC14A] = {"mxc14a", MB(M_MUSYX), 0},   /* emisor, SND_AUX_REVERBHI/DELAY, búfer de 160, reason, FX_TAB… */
    [R_XC14B] = {"mxc14b", MB(M_MUSYX), 0},
    [R_XC14C] = {"mxc14c", MB(M_MUSYX), 0},
    [R_XC14D] = {"mxc14d", MB(M_MUSYX), 0},
    [R_XC14E] = {"mxc14e", MB(M_MUSYX), 0},
    [R_XC14F] = {"mxc14f", MB(M_MUSYX), 0},
    [R_XC14G] = {"mxc14g", MB(M_MUSYX), 0},
    [R_XC14F1] = {"mxc14f1", MB(M_MUSYX), 1}, /* floats: parámetros de la reverb, volumen y panoramas de un emisor, inicio/fin… */
    [R_XC14F2] = {"mxc14f2", MB(M_MUSYX), 1},
    [R_XC14F3] = {"mxc14f3", MB(M_MUSYX), 1},
    [R_XC14F4] = {"mxc14f4", MB(M_MUSYX), 1},
    [R_XC14F5] = {"mxc14f5", MB(M_MUSYX), 1},
    [R_XC14F6] = {"mxc14f6", MB(M_MUSYX), 1},
    /* RKO (19/11/26 13:37) — T8.14 (A): mx_seq (al final de world_musyx, antes de mx_b14, solo con las 17 de seq.c: mx_a14) */
    [R_XSQID] = {"mxsqid", MB(M_MUSYX), 0},     /* seqId: publicId de una activa/en pausa (bit de fundido 1/4), de una libre, -1 u otro */
    [R_XSQI] = {"mxsqi", MB(M_MUSYX), 0},       /* puntero: una SEQ_INSTANCE (de la lista activa 3/4) */
    [R_XSQTR] = {"mxsqtr", MB(M_MUSYX), 0},     /* trackId < 64 (otro u8 1/16) */
    [R_XSQSEC] = {"mxsqsec", MB(M_MUSYX), 0},   /* secIndex < 4 casi siempre, < 16, otro u8 1/16 */
    [R_XSQDT] = {"mxsqdt", MB(M_MUSYX), 0},     /* deltaTime: 256 7/8, 0, de 16 bits o cualquiera */
    [R_XSQEV] = {"mxsqev", MB(M_MUSYX), 0},     /* puntero: un SEQ_EVENT de cseq (de los 5 tipos) */
    [R_XSQLF] = {"mxsqlf", MB(M_MUSYX), 0},     /* puntero: el loopFlag (u32: 0/1 3/4) */
    [R_XSQCI] = {"mxsqci", MB(M_MUSYX), 0},     /* puntero: SND_CROSSFADE suelto 3/4 o el syncCrossInfo de cseq; flags al azar */
    [R_XSQOUT] = {"mxsqout", MB(M_MUSYX), 0},   /* puntero: u32 de salida (new_seqId; NULL 1/8) */
    [R_XSQB] = {"mxsqb", MB(M_MUSYX), 0},       /* irq_call: 0/1 (otro u8 1/8) */
    [R_XSQPG] = {"mxsqpg", MB(M_MUSYX), 0},     /* puntero: tabla PAGE hasta el índice 0xFF (norm) */
    [R_XSQPG2] = {"mxsqpg2", MB(M_MUSYX), 0},   /* puntero: otra tabla PAGE (drum) */
    [R_XSQMS] = {"mxsqms", MB(M_MUSYX), 0},     /* puntero: MIDISETUP (NULL 1/4) */
    [R_XSQARR] = {"mxsqarr", MB(M_MUSYX), 0},   /* puntero: una de las dos canciones (ARR) */
    [R_XSQPP] = {"mxsqpp", MB(M_MUSYX), 0},     /* puntero: SND_PLAYPARA con seqVolDef y faded (NULL 1/4) */
    [R_XSQST] = {"mxsqst", MB(M_MUSYX), 0},     /* estudio < 8 (otro u8 1/8) */
    [R_XSQGID] = {"mxsqgid", MB(M_MUSYX), 0},   /* sgid: el groupID de alguna instancia 3/4, otro u16 */
    [R_XSQMODE] = {"mxsqmode", MB(M_MUSYX), 0}, /* modo de seqVolume: 0-3 (otro u8 1/8) */
    [R_XSQSPD] = {"mxsqspd", MB(M_MUSYX), 0},   /* speed: 256 3/4, otro u16 */
};
static const int mode_primary[M_N] = {R_CHR, R_FOBJ, R_LOBJ, R_GOBJ, R_DYNE, R_TCHR, R_COLPOOL, R_BCPROG, -1, R_GEN, R_PTCL,
                                      -1, R_DSP, -1, -1, -1, -1};
/* nombre de parámetro → papel (se usa el primero que monte el modo); ints = 1: también en argumentos enteros */
typedef struct Alias {
    const char* arg;
    int role, ints;
} Alias;
static const Alias aliases[] = {
    {"mtx", R_MTX, 0}, {"mat", R_MTX, 0}, {"matrix", R_MTX, 0},
    {"vec", R_VEC, 0}, {"pos", R_VEC, 0}, {"at", R_VEC, 0}, {"dir", R_VEC, 0}, {"axis", R_VEC, 0},
    {"cb", R_CB, 1}, {"callback", R_CB, 1}, {"obj_update", R_CB, 1}, {"update", R_CB, 1},
    {"chr", R_CHR, 0}, {"chrp", R_CHR, 0}, {"chr_p", R_CHR, 0}, {"ch", R_CHR, 0}, {"c1", R_CHR, 0},
    {"chr2", R_CHR2, 0}, {"c2", R_CHR2, 0}, {"rival", R_CHR2, 0}, {"other", R_CHR2, 0},
    {"model", R_MODEL, 0}, {"mdl", R_MODEL, 0}, {"gm", R_MODEL, 0}, {"m", R_MODEL, 0}, {"m1", R_MODEL, 0},
    {"twin", R_TWIN, 0}, {"m2", R_TWIN, 0},
    {"slot", R_SLOT, 0}, {"ms", R_SLOT, 0},
    {"jobj", R_JOBJ, 0}, {"joint", R_JOBJ, 0},
    {"cam", R_CAM, 0}, {"camera", R_CAM, 0},
    {"cobj", R_COBJ, 0},
    {"vmtx", R_VMTX, 0}, {"view", R_VMTX, 0},
    {"player", R_PLAYER, 0}, {"pl", R_PLAYER, 0},
    {"fobj", R_FOBJ, 0},
    {"desc", R_FOBJDESC, 0}, {"fobjdesc", R_FOBJDESC, 0},
    {"rate", R_RATE, 0}, {"frame", R_RATE, 0}, {"startframe", R_RATE, 0},
    {"lobj", R_LOBJ, 0}, {"light", R_LOBJ, 0},
    {"color", R_COLOR, 0}, {"col", R_COLOR, 0},
    {"desc", R_LDESC, 0}, {"ldesc", R_LDESC, 0},
    {"anim", R_LANIM, 0}, {"lanim", R_LANIM, 0},
    {"info", R_LINFO, 0}, {"linfo", R_LINFO, 0},
    {"gobj", R_GOBJ, 0},
    {"proc", R_PROC, 0},
    {"e", R_DYNE, 0}, {"o", R_DYNO, 0}, {"slots", R_DYNS, 0}, {"s", R_DYNS, 0}, {"v", R_DYNV, 0}, {"i", R_DYNI, 1},
    /* T5.53 (un mismo nombre vale en varios modos: se usa el primero cuyo papel monte el modo) */
    {"cp", R_TCHR, 0}, {"self", R_TCHR, 0}, {"ap", R_TCHR, 0}, {"bp", R_TCHR2, 0},
    {"np", R_TNODE, 0}, {"nap", R_TNODE, 0}, {"nbp", R_TNODE2, 0},
    {"node", R_COLN, 0}, {"m2", R_COLM2, 1}, {"idx", R_COLI, 1}, {"mask", R_COLMASK, 1}, {"excl", R_COLEXCL, 1},
    {"pool", R_COLPOOL, 0}, {"dyn", R_COLDYN, 1}, {"r", R_COLR, 0}, {"q", R_COLQ, 0}, {"m", R_COLM, 0},
    {"e", R_COLE, 0}, {"v", R_COLV, 0},
    {"code", R_BCPROG, 0}, {"args", R_BCARGS, 0}, {"nb_args", R_BCN, 1},
    {"gp", R_GEN, 0}, {"gen", R_GEN, 0}, {"g", R_GEN, 0},
    {"p", R_PTCL, 0}, {"prev", R_PPREV, 0},
    /* T5.57 */
    {"p", R_DSP, 0}, {"shape", R_DSHAPE, 1}, {"mask", R_DMASK, 1}, {"mode", R_DMODE, 1},
    {"func", R_ACB, 1}, {"obj", R_AOBJ, 0}, {"jobj", R_AJOBJ, 0}, {"dobj", R_ADOBJ, 0}, {"cobj", R_ACOBJ, 0},
    {"lobj", R_ALOBJ, 0}, {"arg", R_AARG, 0}, {"cb_type", R_ACBT, 1}, {"mask", R_AMASK, 1}, {"type", R_ATYPE, 1},
    /* T8.5 (card) */
    {"chan", R_CCHAN, 1}, {"channel", R_CCHAN, 1}, {"op", R_COP, 0}, {"hdr", R_CHDR, 0}, {"header", R_CHDR, 0},
    {"stat", R_CSTAT, 0}, {"fi", R_CFI, 0}, {"finfo", R_CFI, 0}, {"fileInfo", R_CFI, 0}, {"buf", R_CBUF, 0},
    {"data", R_CBUF, 0}, {"tpl", R_CTPL, 0}, {"desc", R_CDESC, 0},
    /* RKO (18/11/26 20:26) — T8.9 (musyx; los nombres de libs/musyx): en este modo también valen en argumentos u16/s16/u8 */
    {"cid", R_XID, 1}, {"sid", R_XID, 1}, {"mid", R_XID, 1}, {"fid", R_XID, 1}, {"id", R_XID, 1}, {"gid", R_XGID, 1}, {"sgid", R_XGID, 1},
    {"irq_call", R_XREM, 1},
    {"keymapdata", R_XDATA, 1}, {"layerdata", R_XDATA, 1}, {"curvedata", R_XDATA, 1}, {"macroaddr", R_XDATA, 1},
    {"size", R_XNUM, 1}, {"fxNum", R_XNUM, 1}, {"prj_data", R_XPRJ, 0}, {"sdir", R_XSDIR, 0}, {"pool", R_XPOOL, 0},
    {"data", R_XPOOL, 0}, {"samples", R_XSAM, 1}, {"smp_data", R_XSAM, 1}, {"fx", R_XFX, 0}, {"aramInfo", R_XARAM, 0},
    {"newsmp", R_XSMP, 0}, {"n", R_XOUT, 0}, {"dataType", R_XTYPE, 1}, {"remove", R_XREM, 1}, {"smpBase", R_XBASE, 1},
    {"aramBase", R_XBASE, 1}, {"smpLength", R_XLEN, 1}, {"aramSize", R_XLEN, 1}, {"p1", R_XENT, 0}, {"p2", R_XENT, 0},
    {"v", R_XVOZ, 1},
    /* T8.10 (A): las voces (synthvoice.c, synth.c) */
    {"svoice", R_XSV, 0}, {"vi", R_XVI, 1}, {"voice", R_XVI, 1}, {"vid", R_XVID, 1}, {"voiceID", R_XVID, 1}, {"voiceid", R_XVID, 1},
    {"prio", R_XPRIO, 1}, {"priority", R_XPRIO, 1}, {"maxVoices", R_XMAXV, 1}, {"allocId", R_XALLOC, 1}, {"fxFlag", R_XFXF, 1},
    {"isMaster", R_XMAST, 1}, {"ref", R_XREF, 0}, {"currentAllocId", R_XOUT, 0},
    /* T8.11 (A): las macros (synthmacros.c) */
    {"cstep", R_XSTEP, 0}, {"newState", R_XMST, 1},
    /* T8.12 (C): los controladores MIDI (snd_midictrl.c; solo con las inp*, ver mode_setup) */
    {"ctrl", R_XCTRL, 1}, {"channel", R_XCHAN, 1}, {"chan", R_XCHAN, 1}, {"ch", R_XCHAN, 1}, {"midi", R_XCHAN, 1},
    {"set", R_XSET, 1}, {"midiSet", R_XSET, 1}, {"value", R_XVAL, 1}, {"dvoice", R_XSV2, 0}, {"dest", R_XCDEST, 0},
    {"inp", R_XCDEST, 0}, {"scale", R_XSCALE, 1}, {"comb", R_XCOMB, 1}, {"studio", R_XSTUDIO, 1}, {"index", R_XINDEX, 1},
    {"isVar", R_XBOOL, 1}, {"coldReset", R_XBOOL, 1},
    /* T8.13 (A): el control de la DSP (hw_dspctrl.c) */
    {"nsDelay", R_XNSD, 1}, {"stp", R_XSTP, 0}, {"dsp_vptr", R_XDSPV, 0},
};

static int arg_role[PD_MAXARGS];   /* papel de cada argumento (-1: aleatorio) */
static int arg_slot[PD_MAXARGS];   /* índice en iv[] o fv[] */
static uint32_t role_val[R_N];     /* valores del caso actual */
static double role_fval[R_N];

static int role_by_name(const char* s, int n) {
    for (int r = 0; r < R_N; r++)
        if ((int)strlen(roles[r].name) == n && !strncmp(roles[r].name, s, (size_t)n)) return r;
    /* RKO (03/10/26 17:03) — T5.51: también un nombre automático del modo («e», «slots», «v»…; el primero que monte) */
    for (size_t a = 0; a < sizeof aliases / sizeof aliases[0]; a++)
        if ((int)strlen(aliases[a].arg) == n && !strncmp(aliases[a].arg, s, (size_t)n) &&
            (roles[aliases[a].role].modes & MB(opt_mode)))
            return aliases[a].role;
    return -1;
}

static void mode_setup(void) {
    int ii = 0, fi = 0, used[R_N] = {0};
    if (opt_mode == M_HVQM4) {   /* RKO (23/11/26 06:47) — T8.20 (D): hvqm4 (hv_setup): los argumentos, de la parada en el asm */
        for (int i = 0; i < pd_target.nargs; i++) arg_role[i] = -1;
        return;
    }
    if (opt_vm) {   /* T5.53: vmchr monta el mundo; los argumentos son los del caso de VM */
        for (int i = 0; i < pd_target.nargs; i++) arg_role[i] = -1;
        printf("  modo %s: mundo del personaje en VM_REG+0x38 (los argumentos son los del caso de VM)\n", mode_name[opt_mode]);
        return;
    }
    for (int i = 0; i < pd_target.nargs; i++) {
        int k = pd_target.kind[i];
        arg_slot[i] = (k == PK_F32 || k == PK_F64) ? fi++ : ii++;
        arg_role[i] = -2;   /* automático */
    }
    if (opt_mode_args) {
        const char* p = opt_mode_args;
        for (int i = 0; *p || i == 0; i++) {
            const char* e = strchr(p, ',');
            int n = e ? (int)(e - p) : (int)strlen(p);
            if (i >= pd_target.nargs) {
                if (n) {
                    fprintf(stderr, "ppcdiff: --mode-args tiene más papeles (%d) que argumentos (%d)\n", i + 1, pd_target.nargs);
                    exit(2);
                }
            } else if (n == 1 && (*p == '_' || *p == '-')) {
                arg_role[i] = -3;   /* aleatorio a propósito: tampoco recibe el papel principal */
            } else if (n) {
                int r = role_by_name(p, n);
                int k = pd_target.kind[i];
                int kf = k == PK_F32 || k == PK_F64;
                if (r < 0 || !(roles[r].modes & MB(opt_mode)) || k == PK_OUTP || k == PK_SBV4 || roles[r].is_float != kf) {
                    fprintf(stderr, "ppcdiff: papel «%.*s» no válido para el argumento %d en el modo %s; papeles:", n, p, i,
                            mode_name[opt_mode]);
                    for (int q = 0; q < R_N; q++)
                        if (roles[q].modes & MB(opt_mode)) fprintf(stderr, " %s%s", roles[q].name, roles[q].is_float ? "(float)" : "");
                    fprintf(stderr, "\n");
                    exit(2);
                }
                arg_role[i] = r;
                used[r] = 1;
            }
            if (!e) break;
            p = e + 1;
        }
    }
    for (int i = 0; i < pd_target.nargs; i++) {
        int k = pd_target.kind[i];
        const char* nm = pd_target_argnames[i];
        if (arg_role[i] != -2) continue;
        arg_role[i] = -1;
        if (!nm || !*nm) continue;
        for (size_t a = 0; a < sizeof aliases / sizeof aliases[0]; a++) {
            int r = aliases[a].role;
            if (strcmp(aliases[a].arg, nm) || !(roles[r].modes & MB(opt_mode))) continue;
            /* RKO (19/11/26 07:26) — T8.12 (C): los papeles del mundo MIDI, solo para las funciones de snd_midictrl.c */
            if (r >= R_XCTRL && r <= R_XBOOL &&
                !(pd_target.name && (!strncmp(pd_target.name, "inp", 3) || strstr(pd_target.name, "_GetInputValue"))))
                continue;
            /* T8.9 (A): en el modo musyx, también los enteros de 16 y 8 bits (los id de MusyX son u16); los demás modos, igual */
            if (roles[r].is_float ? (k == PK_F32 || k == PK_F64)
                                  : (k == PK_PTR || (aliases[a].ints && (k == PK_I32 || k == PK_U32 ||
                                     (opt_mode == M_MUSYX && (k == PK_U16 || k == PK_I16 || k == PK_U8 || k == PK_I8)))))) {
                arg_role[i] = r;
                used[r] = 1;
            }
            break;
        }
    }
    int pr = mode_primary[opt_mode];
    for (int i = 0; pr >= 0 && i < pd_target.nargs && !used[pr]; i++)
        if (arg_role[i] == -1 && pd_target.kind[i] == PK_PTR) {
            arg_role[i] = pr;
            used[pr] = 1;
        }
    for (int i = 0; i < pd_target.nargs; i++)
        if (arg_role[i] == -3) arg_role[i] = -1;
    printf("  modo %s:", mode_name[opt_mode]);
    int any = 0;
    for (int i = 0; i < pd_target.nargs; i++) {
        if (arg_role[i] < 0) continue;
        const char* nm = pd_target_argnames[i];
        printf("%s arg%d%s%s%s ← %s", any ? "," : "", i, nm && *nm ? " (" : "", nm && *nm ? nm : "", nm && *nm ? ")" : "",
               roles[arg_role[i]].name);
        any = 1;
    }
    printf("%s (el resto, aleatorio)\n", any ? "" : " ningún argumento recibe papel");
}

/* ---- ayudantes de los mundos ---- */
static uint32_t m_next;
static uint32_t m_alloc(uint32_t sz) {
    uint32_t a = m_next;
    m_next += (sz + 15u) & ~15u;
    if (m_next > MODE_HI) {
        fprintf(stderr, "ppcdiff: el modo %s se queda sin zona (0x%08X)\n", mode_name[opt_mode], m_next);
        exit(2);
    }
    return a;
}
#define HP(T, a) ((T*)gmem_host(a))
static uint32_t rn(uint32_t n) { return (uint32_t)(rnd() % n); }
/* cada bit de mask con probabilidad 1/density */
static uint32_t rbits(uint32_t mask, uint32_t density) {
    uint32_t r = 0;
    for (int i = 0; i < 32; i++)
        if ((mask >> i & 1) && rn(density) == 0) r |= 1u << i;
    return r;
}
static void wr16(uint32_t a, uint32_t v) { *(uint16_t*)gmem_host(a) = __builtin_bswap16((uint16_t)v); }
static void wr8(uint32_t a, uint32_t v) { *(uint8_t*)gmem_host(a) = (uint8_t)v; }
static void zero(uint32_t a, uint32_t n) { memset(gmem_host(a), 0, n); }
/* floats variados; nan = 1: un NaN de vez en cuando (las comparaciones con NaN destapan fcmpo/bge mal portados) */
static float m_float(int nan) {
    static const float F[] = {0.0f, 1.0f, 0.5f, 2.0f, -1.0f, 100.0f, 0.1f, 3.0f, -0.25f, 7.5f, 1e-3f, 30.0f, 50.0f, 0.75f};
    uint32_t r = rn(16);
    if (r == 0 && nan) return pd_bits2f(0x7FC00000u);
    if (opt_hard && r >= 4 && r < 10) return hard_f(rnd());   /* T5.53: --hard-floats (tirada extra solo con la opción) */
    if (r <= 3) return (float)((int)rn(4000) - 1000) / 16.0f;
    return F[rn(14)];
}
/* coordenada: ±15.6 en pasos de 1/64, a veces 0 */
static float m_coord(void) {
    if (opt_hard) {   /* T5.53: --hard-floats: la mitad, ±16 con la mantisa completa */
        uint64_t r = rnd();
        if (r & 1)   /* signo, exponente de 2^-4 a 2^3, mantisa de 23 bits */
            return pd_bits2f((uint32_t)(r >> 63) << 31 | (123u + (uint32_t)((r >> 56) % 8)) << 23 |
                             ((uint32_t)(r >> 11) & 0x7FFFFFu) | 1u);
    }
    return rn(6) == 0 ? 0.0f : (float)((int)rn(2001) - 1000) / 64.0f;
}
static void m_coords(uint32_t a, int n) {
    for (int k = 0; k < n; k++) wr32(a + 4 * (uint32_t)k, fbits(m_coord()));
}

/* ---- comunes: matriz, vector, callbacks ---- */
static void world_common(void) {
    role_val[R_MTX] = m_alloc(0x30);
    m_coords(role_val[R_MTX], 12);
    role_val[R_VEC] = m_alloc(0x10);
    m_coords(role_val[R_VEC], 3);
    role_val[R_CB] = cb_addr[CB_3];
    role_val[R_CB1] = cb_addr[CB_1];
    role_val[R_CB2] = cb_addr[CB_2];
}

/* CObj: matriz de vista (12 floats con NaN raro; a veces sin traslación) en +0x54, que leen HSD_LObjSetupInit y
 * HSD_LObjSetupSpecularInit */
static uint32_t mk_cobj(void) {
    uint32_t a = m_alloc(0x100);
    for (uint32_t o = 0x54; o < 0x84; o += 4) wr32(a + o, fbits(m_float(1)));
    if (rn(6) == 0)   /* traslación nula: la cámara en el origen */
        for (uint32_t o = 0x60; o < 0x84; o += 0x10) wr32(a + o, 0);
    return a;
}

/* ---- chr: personaje con modelo, huecos y JObj (include/game/chr.h, model.h; sysdolphin/jobj.h) ---- */
static uint32_t mk_jobj(void) {
    uint32_t a = m_alloc(sizeof(HSD_JObj));
    HSD_JObj* j = HP(HSD_JObj, a);
    j->next = 0;
    j->parent = 0;
    j->child = 0;
    j->flags = rbits(0x0FFFFFFFu, 8);
    for (uint32_t o = 0x1C; o < 0x74; o += 4) wr32(a + o, fbits(m_coord()));   /* rotate, scale, translate, mtx */
    return a;
}
/* tabla .jcv: s16 cuenta + n índices */
static uint32_t mk_jcv(int cnt, int n) {
    uint32_t t = m_alloc(2 * (uint32_t)(n + 1));
    wr16(t, (uint32_t)cnt);
    for (int k = 0; k < n; k++) wr16(t + 2 + 2 * (uint32_t)k, rn(4) == 0 ? rn((uint32_t)n + 2) : (uint32_t)k);
    return t;
}
static uint32_t mk_model(int twin) {
    uint32_t a = m_alloc(sizeof(GameModel));
    GameModel* m = HP(GameModel, a);
    int n = 1 + (int)rn(6);
    int cnt = rn(12) == 0 ? 0 : n;   /* tabla con cuenta 0 de vez en cuando */
    /* n huecos y uno más delante: el asm calcula la dirección del hueco -1 (lee su +0xA8) aunque no la use */
    uint32_t sl = m_alloc((uint32_t)sizeof(ModelSlot) * (uint32_t)(n + 1)) + (uint32_t)sizeof(ModelSlot);
    m->unk0 = (s32)rbits(0xFFFu, 4);
    m->animA = rn(10) == 0 ? 0 : mk_jcv(cnt, n);
    m->animB = rn(4) == 0 ? 0 : mk_jcv(cnt, n);
    m->nslots = n;
    m->slots = sl;
    for (int i = -1; i < n; i++) {
        uint32_t sa = sl + (uint32_t)i * (uint32_t)sizeof(ModelSlot);
        ModelSlot* s = HP(ModelSlot, sa);
        s->flags = rbits(0x1E8u, 3);
        for (uint32_t o = 0x04; o < 0xA4; o += 4) wr32(sa + o, fbits(m_coord()));   /* params, mtx, rest */
        s->model = a;
        s->jobj = mk_jobj();
        s->saved_desc = 0;
        s->dobj = rn(2) ? 0 : m_alloc(0x40);
    }
    m->jobj = HP(ModelSlot, sl)->jobj;
    m_coords(a + 0x40, 48);
    m->twin = twin && rn(8) ? mk_model(0) : 0;
    return a;
}
static uint32_t mk_chr(int depth) {
    uint32_t a = m_alloc(sizeof(ChrP));
    ChrP* c = HP(ChrP, a);
    uint32_t fw = m_alloc(0x100);   /* palabra de flags (+0x0: bit 4 = espejo; +0xC0: la del gemelo) */
    uint32_t pl = m_alloc(0x40);
    c->flags = (s32)(rbits(0x81000000u, 3) | rbits(0x15u, 4));
    c->slot = (s32)rn(12);
    c->unk110 = (s32)mk_model(1);
    wr32(fw, rbits(0xFu, 2));
    wr32(fw + 0xC0, rbits(0xFu, 2));
    c->unk114 = (s32)fw;
    c->unk124 = (s32)rbits(0x60u, 2);
    c->flags154 = (s32)rbits(0x04F00040u, 3);
    HP(PlayerCfg, pl)->slot = (s16)c->slot;
    HP(PlayerCfg, pl)->chr = (s16)rn(40);
    HP(PlayerCfg, pl)->chrp = a;
    c->player = pl;
    c->unk40 = depth == 0 && rn(10) ? (s32)mk_chr(1) : 0;
    c->unk954 = depth == 0 && rn(2) ? (s32)mk_chr(1) : 0;
    lbl_802261D8.chr[c->slot] = a;
    return a;
}
static void world_chr(void) {
    for (int i = 0; i < 12; i++) lbl_802261D8.chr[i] = 0;
    uint32_t c = mk_chr(0);
    ChrP* cp = HP(ChrP, c);
    uint32_t m = (uint32_t)cp->unk110;
    GameModel* gm = HP(GameModel, m);
    uint32_t s = gm->slots + rn((uint32_t)gm->nslots) * (uint32_t)sizeof(ModelSlot);
    uint32_t cam = m_alloc(0x680), cobj = mk_cobj();
    /* cámara del juego: +0x50 flags (0x2000: el 2.º personaje es chr+0x954; 0x4000: fn_80053484; 0x08000000: y = 0),
     * +0x670 su CObj */
    wr32(cam + 0x50, rbits(0x08002100u, 3) | rbits(0x4000u, 12));
    wr32(cam + 0x670, cobj);
    role_val[R_CHR] = rn(12) == 0 ? 0 : c;
    role_val[R_CHR2] = (uint32_t)cp->unk40;
    role_val[R_MODEL] = m;
    role_val[R_TWIN] = gm->twin;
    role_val[R_SLOT] = s;
    role_val[R_JOBJ] = HP(ModelSlot, s)->jobj;
    role_val[R_CAM] = cam;
    role_val[R_COBJ] = cobj;
    role_val[R_VMTX] = cobj + 0x54;
    role_val[R_PLAYER] = cp->player;
}

/* ---- fobj: FObj con flujos de claves válidos y cadenas (include/sysdolphin/fobj.h) ---- */
static uint32_t f_op(void) { return 1 + rn(6); }   /* HSD_A_OP_CON..KEY */
/* frac: 0 (float LE) o tipo (0x20 s16, 0x40 u16, 0x60 s8, 0x80 u8, 0xA0 desconocido) + escala */
static uint32_t f_frac(void) {
    static const uint8_t T[] = {0x00, 0x20, 0x40, 0x60, 0x80, 0xA0, 0x00, 0x20};
    uint32_t f = T[rn(8)];
    if (f) f |= rn(4) == 0 ? rn(32) : rn(8);
    else if (rn(8) == 0) f = rn(32);
    return f;
}
static float f_float(void) {
    static const float F[] = {0.0f, 1.0f, 0.5f, 2.0f, -1.0f, 100.0f, 0.1f, 3.0f, -0.25f, 7.5f, 1e-3f, 30.0f};
    if (rn(4) == 0) return (float)((int)rn(4000) - 1000) / 16.0f;
    return F[rn(12)];
}
/* paquetes: byte op (bits 0-3) + nº de claves (bits 4-6, varint con el 7), floats LE, varints de duración y bytes
 * sueltos. Un op no válido (0, 7-15) solo de vez en cuando (1/24) */
static void f_stream(uint32_t s, uint32_t len) {
    uint32_t a = s;
    while (a < s + len) {
        uint32_t r = rn(8);
        if (r < 3) {
            uint32_t op = rn(24) == 0 ? (rn(2) ? 0 : 7 + rn(9)) : f_op();
            wr8(a++, op | rn(8) << 4 | (rn(5) == 0 ? 0x80 : 0));
        } else if (r < 5) {
            uint32_t fb = fbits(f_float());
            for (int k = 0; k < 4; k++) wr8(a++, fb >> (8 * k));
        } else if (r < 7) {
            uint32_t v = rn(4) == 0 ? rn(0x4000) : rn(30);
            do {
                uint32_t b = v & 0x7F;
                v >>= 7;
                wr8(a++, b | (v ? 0x80 : 0));
            } while (v);
        } else {
            wr8(a++, (uint32_t)rnd());
        }
    }
}
static void mk_fobj(uint32_t a) {
    HSD_FObj* f = HP(HSD_FObj, a);
    uint32_t s = m_alloc(0x400) + rn(0x100);
    uint32_t len = rn(4) == 0 ? rn(8) : 16 + rn(0xE0);
    f_stream(s, 0x300);
    f->ad = s + (rn(3) == 0 ? rn(len + 4) : 0);
    f->ad_head = s;
    f->length = rn(8) == 0 ? 0xFFFFFFFFu : len;
    /* estado 0-6 (7-15 hace girar HSD_FObjInterpretAnim sin fin en los dos lados) y los bits altos */
    f->flags = (u8)(rn(16) << 4 | rn(7));
    f->op = (u8)f_op();
    f->op_intrp = (u8)f_op();
    f->obj_type = (u8)rn(256);
    f->frac_value = (u8)f_frac();
    f->frac_slope = (u8)f_frac();
    f->nb_pack = (u16)(rn(2) ? 0 : rn(4) == 0 ? 0xFFFF : rn(5));
    f->startframe = (s16)((int)rn(200) - 100);
    f->fterm = (u16)(rn(4) == 0 ? 0 : rn(4) == 0 ? rn(0x10000) : rn(40));
    f->time = rn(3) == 0 ? (float)rn(60) : f_float();
    f->p0 = f_float();
    f->p1 = f_float();
    f->d0 = f_float();
    f->d1 = f_float();
}
static uint32_t mk_fobj_chain(void) {
    uint32_t n = rn(4) == 0 ? rn(14) : rn(4);   /* FObj detrás de la primera; cadenas largas 1/4 */
    uint32_t head = m_alloc(sizeof(HSD_FObj)), f = head;
    for (uint32_t k = 0;; k++) {
        mk_fobj(f);
        if (k >= n) {
            HP(HSD_FObj, f)->next = 0;
            break;
        }
        uint32_t g = m_alloc(sizeof(HSD_FObj));
        HP(HSD_FObj, f)->next = g;
        f = g;
    }
    return head;
}
static uint32_t mk_fobjdesc_chain(void) {
    uint32_t n = rn(4) == 0 ? rn(14) : rn(4), head = 0, prev = 0;   /* HSD_FObjLoadDesc desenrolla 8 niveles */
    for (uint32_t k = 0; k <= n; k++) {
        uint32_t a = m_alloc(sizeof(HSD_FObjDesc)), s = m_alloc(0x400) + rn(0x100);
        HSD_FObjDesc* d = HP(HSD_FObjDesc, a);
        uint32_t len = rn(4) == 0 ? rn(8) : 16 + rn(0xE0);
        f_stream(s, 0x300);
        d->next = 0;
        d->length = len;
        d->startframe = rn(3) == 0 ? (float)rn(60) : f_float();
        d->type = (u8)(rn(4) == 0 ? rn(256) : f_op() | rn(16) << 4);
        d->frac_value = (u8)f_frac();
        d->frac_slope = (u8)f_frac();
        d->ad = s;
        if (prev) HP(HSD_FObjDesc, prev)->next = a;
        else head = a;
        prev = a;
    }
    return head;
}
static void world_fobj(void) {
    static const double R[] = {0.0, 1.0, 0.5, 2.0, 5.0, 10.0, 60.0, -1.0, 100.0, 0.25};
    role_val[R_FOBJ] = rn(16) == 0 ? 0 : mk_fobj_chain();
    role_val[R_FOBJDESC] = rn(16) == 0 ? 0 : mk_fobjdesc_chain();
    role_fval[R_RATE] = R[rn(10)];
}

/* ---- lobj: cadena de LObj, clase, lista actual y activas (include/sysdolphin/lobj.h) ---- */
extern HSD_LObjInfo lbl_80219A58;   /* hsdLObj */
extern gu32 lbl_80277950;           /* clase por defecto */
extern gu32 lbl_80277954;           /* HSD_SList de luces actuales */
extern gs32 lbl_80277958;           /* nº de luces activas numeradas */
extern gu32 lbl_8024B100[9];        /* luces activas (8 = la ambiental) */
#define L_MAX 10
static uint32_t L_obj[L_MAX];
static int L_n;
static float l_float(void) { return m_float(1); }
static uint32_t mk_ldesc(void) {
    uint32_t n = rn(3), head = 0, prev = 0;
    for (uint32_t k = 0; k <= n; k++) {
        uint32_t a = m_alloc(sizeof(HSD_LightDesc)), u = m_alloc(0x18);
        HSD_LightDesc* d = HP(HSD_LightDesc, a);
        d->class_name = 0;
        d->next = 0;
        d->flags = (u16)(rn(4) | rbits(0x1FCu, 3));
        d->attnflags = (u16)rn(2);
        wr32(a + 0x0C, (uint32_t)rnd());
        d->position = rn(3) ? m_alloc(0x40) : 0;
        d->interest = rn(3) ? m_alloc(0x40) : 0;
        for (uint32_t o = 0; o < 0x18; o += 4) wr32(u + o, fbits(l_float()));
        if (rn(2)) wr32(u + 0x8, rn(5));   /* dist_func (puntual) */
        if (rn(2)) wr32(u + 0x4, rn(8));   /* spot_func (foco) */
        d->u = rn(8) ? u : 0;
        if (prev) HP(HSD_LightDesc, prev)->next = a;
        else head = a;
        prev = a;
    }
    return head;
}
static uint32_t mk_lanim(void) {
    uint32_t n = rn(3), head = 0, prev = 0;
    for (uint32_t k = 0; k <= n; k++) {
        uint32_t a = m_alloc(sizeof(HSD_LightAnim));
        HSD_LightAnim* an = HP(HSD_LightAnim, a);
        an->next = 0;
        an->aobjdesc = rn(3) ? m_alloc(0x40) : 0;
        an->position_anim = rn(3) ? m_alloc(0x40) : 0;
        an->interest_anim = rn(3) ? m_alloc(0x40) : 0;
        if (prev) HP(HSD_LightAnim, prev)->next = a;
        else head = a;
        prev = a;
    }
    return head;
}
static void world_lobj(void) {
    /* clase sintética: métodos = callbacks registradores (release/destroy/amnesia/init: cb1; load: cb2; update: cb3) y
     * padre de hsdLObj (lbl_80219A58 +0x14, que en el DOL cargado está a 0 hasta LObjInfoInit) */
    uint32_t ci = m_alloc(sizeof(HSD_LObjInfo));
    HSD_LObjInfo* I = HP(HSD_LObjInfo, ci);
    zero(ci, sizeof(HSD_LObjInfo));
    I->parent.info_init = cb_addr[CB_1];
    I->parent.flags = 1;
    I->parent.init = cb_addr[CB_1];
    I->parent.release = cb_addr[CB_1];
    I->parent.destroy = cb_addr[CB_1];
    I->parent.amnesia = cb_addr[CB_1];
    I->load = cb_addr[CB_2];
    I->update = cb_addr[CB_3];
    lbl_80219A58.parent.parent = ci;
    L_n = 1 + (int)rn(L_MAX);
    for (int k = 0; k < L_n; k++) L_obj[k] = m_alloc(sizeof(HSD_LObj));
    for (int k = 0; k < L_n; k++) {
        uint32_t a = L_obj[k];
        HSD_LObj* l = HP(HSD_LObj, a);
        l->object.class_info = ci;
        l->object.ref_count = (u16)(rn(4) == 0 ? 0xFFFF : rn(3));
        l->object.ref_count_individual = (u16)rn(3);
        l->flags = (u16)(rn(4) | (rn(2) ? 4 : 0) | (rn(2) ? 8 : 0) | (rn(3) ? 0 : 0x10) | (rn(6) ? 0 : 0x20) |
                         (rn(2) ? 0x40 : 0) | (rn(3) ? 0 : 0x80) | (rn(3) ? 0 : 0x100));
        l->priority = (u16)(rn(4) == 0 ? rn(0x10000) : rn(4));
        l->next = (k + 1 < L_n && rn(8)) ? L_obj[k + 1] : 0;
        wr32(a + 0x10, (uint32_t)rnd());
        wr32(a + 0x14, rn(2) ? rd32(a + 0x10) : (uint32_t)rnd());
        l->position = rn(3) ? m_alloc(0x40) : 0;
        l->interest = rn(3) ? m_alloc(0x40) : 0;
        for (uint32_t o = 0x20; o < 0x38; o += 4) wr32(a + o, fbits(l_float()));
        if (rn(2)) l->u.spot.spot_func = rn(8);
        if (rn(2)) l->u.spot.dist_func = rn(5);
        l->shininess = rn(3) ? 50.0f : l_float();
        for (int i = 0; i < 3; i++) l->lvec[i] = l_float();
        l->aobj = rn(3) ? m_alloc(0x40) : 0;
        l->id = rn(8) == 0 ? 0 : 1u << rn(9);
        l->spec_id = rn(2) ? 0 : 1u << rn(9);
    }
    /* lista actual (HSD_SList ordenada por prioridad; aquí en cualquier orden, con repetidas y algún dato NULL) */
    uint32_t m = rn((uint32_t)L_n + 4), node[14];
    if (m > 14) m = 14;
    for (uint32_t k = 0; k < m; k++) node[k] = m_alloc(sizeof(HSD_SList));
    for (uint32_t k = 0; k < m; k++) {
        HP(HSD_SList, node[k])->next = k + 1 < m ? node[k + 1] : 0;
        HP(HSD_SList, node[k])->data = rn(10) == 0 ? 0 : L_obj[rn((uint32_t)L_n)];
    }
    lbl_80277954.v = m ? node[0] : 0;
    uint32_t nb = rn(10);
    for (uint32_t k = 0; k < 9; k++) lbl_8024B100[k].v = (k < nb || rn(3) == 0) ? L_obj[rn((uint32_t)L_n)] : 0;
    lbl_80277958.v = (s32)(nb > 8 ? 8 : nb);
    lbl_80277950.v = rn(3) == 0 ? 0 : rn(2) ? 0x80219A58u : ci;
    uint32_t lo = rn(10) == 0 ? 0 : L_obj[rn((uint32_t)L_n)];
    uint32_t r = rn(3);
    role_val[R_LOBJ] = lo;
    role_val[R_COLOR] = (lo ? lo : L_obj[0]) + (rn(2) ? 0x10 : 0x14);
    role_val[R_LINFO] = r == 0 ? 0x80219A58u : r == 1 ? lbl_80277950.v : ci;
    role_val[R_LDESC] = rn(16) == 0 ? 0 : mk_ldesc();
    role_val[R_LANIM] = rn(16) == 0 ? 0 : mk_lanim();
    role_val[R_COBJ] = mk_cobj();
    role_val[R_VMTX] = role_val[R_COBJ] + 0x54;
}

/* ---- gobj: listas de GObj por p_link y gx_link con su objeto (include/game/gobj.h); clasificador 0x6000 = luces,
 * con una cadena de LObj del mundo lobj. Procesos: 0-2 por GObj (cadena child) en las listas globales por s_link
 * (lbl_80277AB8 primero, lbl_80277ABC último de cada par s_link/p_link), ordenadas por el p_link de su GObj ---- */
#define G_MAX 12
static uint32_t G_proc[2 * G_MAX];
static int G_nproc;
static uint32_t mk_procs(uint32_t g, uint32_t smax) {
    uint32_t n = rn(3), head = 0, prev = 0;
    for (uint32_t k = 0; k < n; k++) {
        uint32_t a = m_alloc(sizeof(HSD_GObjProc));
        HSD_GObjProc* p = HP(HSD_GObjProc, a);
        p->child = 0;
        p->next = 0;
        p->prev = 0;
        p->s_link = (u8)rn(smax + 1);
        wr8(a + 0xD, rbits(0xF0u, 3));
        p->gobj = g;
        p->on_invoke = cb_addr[CB_1];
        if (prev) HP(HSD_GObjProc, prev)->child = a;
        else head = a;
        prev = a;
        G_proc[G_nproc++] = a;
    }
    return head;
}
static void world_gobj(void) {
    world_lobj();
    uint32_t np = 1 + rn(8), ngx = 1 + rn(8), ng = 1 + rn(G_MAX), G[G_MAX], nl = 0, light[G_MAX];
    G_nproc = 0;
    lbl_80277A80.p_link_max = (u8)(np - 1);
    lbl_80277A80.gx_link_max = (u8)(ngx - 1);
    lbl_80277A80.gproc_pri_max = (u8)rn(8);
    uint32_t pf = m_alloc(4 * np), pl = m_alloc(4 * np), gf = m_alloc(4 * ngx), gl = m_alloc(4 * ngx);
    zero(pf, 4 * np);
    zero(pl, 4 * np);
    zero(gf, 4 * ngx);
    zero(gl, 4 * ngx);
    lbl_80277AA4.v = pf;
    lbl_80277AA0.v = pl;
    lbl_80277A9C.v = gf;
    lbl_80277A98.v = gl;
    for (uint32_t k = 0; k < ng; k++) {
        uint32_t a = G[k] = m_alloc(sizeof(HSD_GObj)), r = rn(12);
        HSD_GObj* g = HP(HSD_GObj, a);
        g->classifier = (u16)(r < 4 ? 0x6000 : r < 6 && nconsts ? pconst() : r < 9 ? rn(0x10) : rn(0x10000));
        g->p_link = (u8)rn(np);
        g->gx_link = (u8)(rn(3) == 0 ? 0xFF : rn(ngx));
        g->p_priority = (u8)rn(4);
        g->render_priority = (u8)rn(4);
        g->obj_kind = (u8)(rn(4) == 0 ? 0xFF : rn(4));
        g->user_data_kind = (u8)(rn(4) == 0 ? 0xFF : rn(4));
        g->next = g->prev = g->next_gx = g->prev_gx = 0;
        g->proc = mk_procs(a, lbl_80277A80.gproc_pri_max);
        g->render_cb = rn(8) ? cb_addr[CB_2] : 0;
        g->gxlink_prios = rnd();
        if (g->classifier == 0x6000) {
            g->hsd_obj = rn(8) ? L_obj[rn((uint32_t)L_n)] : 0;
            light[nl++] = a;
        } else {
            g->hsd_obj = rn(3) ? mk_jobj() : 0;
        }
        g->user_data = rn(3) ? m_alloc(0x40) : 0;
        g->user_data_remove = (g->user_data_kind == 0xFF ? rn(2) : rn(8)) ? cb_addr[CB_1] : 0;
    }
    /* enlazar: cada p_link ordenado por p_priority; cada gx_link por render_priority */
    for (int gx = 0; gx < 2; gx++) {
        uint32_t nlist = gx ? ngx : np, first = gx ? gf : pf, last = gx ? gl : pl;
        for (uint32_t li = 0; li < nlist; li++) {
            uint32_t prev = 0;
            for (uint32_t pri = 0; pri < 4; pri++)
                for (uint32_t k = 0; k < ng; k++) {
                    HSD_GObj* g = HP(HSD_GObj, G[k]);
                    if ((gx ? g->gx_link : g->p_link) != li || (gx ? g->render_priority : g->p_priority) != pri) continue;
                    if (gx) {
                        g->prev_gx = prev;
                        if (prev) HP(HSD_GObj, prev)->next_gx = G[k];
                    } else {
                        g->prev = prev;
                        if (prev) HP(HSD_GObj, prev)->next = G[k];
                    }
                    if (!prev) wr32(first + 4 * li, G[k]);
                    wr32(last + 4 * li, G[k]);
                    prev = G[k];
                }
        }
    }
    /* procesos: listas globales por s_link */
    uint32_t ns = lbl_80277A80.gproc_pri_max + 1u, sf = m_alloc(4 * ns), sl = m_alloc(4 * ns * np);
    zero(sf, 4 * ns);
    zero(sl, 4 * ns * np);
    lbl_80277AB8.v = sf;
    lbl_80277ABC.v = sl;
    for (uint32_t si = 0; si < ns; si++) {
        uint32_t prev = 0;
        for (uint32_t li = 0; li < np; li++)
            for (int k = 0; k < G_nproc; k++) {
                HSD_GObjProc* p = HP(HSD_GObjProc, G_proc[k]);
                if (p->s_link != si || HP(HSD_GObj, p->gobj)->p_link != li) continue;
                p->prev = prev;
                if (prev) HP(HSD_GObjProc, prev)->next = G_proc[k];
                else wr32(sf + 4 * si, G_proc[k]);
                wr32(sl + 4 * (li + si * np), G_proc[k]);
                prev = G_proc[k];
            }
    }
    /* funciones de liberación por obj_kind (0-3): cb1; estado de ejecución: casi siempre parado */
    uint32_t kt = m_alloc(4 * 4);
    for (uint32_t k = 0; k < 4; k++) wr32(kt + 4 * k, cb_addr[CB_1]);
    lbl_80277A88.v = kt;
    wr32(0x8024DBA8u, rn(4) == 0 ? rbits(0xF0000000u, 2) : 0);   /* lbl_8024DBA8: running/destroy/remove_proc/move */
    lbl_80277A94.v = rn(4) == 0 ? G[rn(ng)] : 0;
    lbl_80277AB0.v = G_nproc && rn(4) == 0 ? G_proc[rn((uint32_t)G_nproc)] : 0;
    lbl_80277AA8.v = G_nproc && rn(4) == 0 ? G_proc[rn((uint32_t)G_nproc)] : 0;
    uint32_t g = (nl && rn(2)) ? light[rn(nl)] : G[rn(ng)];
    role_val[R_GOBJ] = rn(16) == 0 ? 0 : g;
    role_val[R_PROC] = HP(HSD_GObj, g)->proc;
    if (HP(HSD_GObj, g)->classifier == 0x6000 && HP(HSD_GObj, g)->hsd_obj) role_val[R_LOBJ] = HP(HSD_GObj, g)->hsd_obj;
}

/* ---- RKO (03/10/26 17:03) — T5.51: dyn, estado de hueso de modeldyn (fn_8007393C y sus callees: fn_80073F1C,
 * fn_800754A8, fn_80075364…), del arnés privado de los revisores de T5.50. Un estado e de 0xA4 B con su objeto o en
 * e+0xC, la tabla de 0x110 huecos de 0xB4 B (eje de giro en +0x24 y JObj en +0xA8, que dyn_slot_mtx pasa a
 * fn_80087B40) y el vector v (eje en +0x0, ángulos en +0x10). Mismas tiradas, en el mismo orden, que aquel arnés: la
 * misma semilla da los mismos casos. ---- */
/* ángulo en grados ±lim en cuartos; 0 1/10 y NaN 1/10 (T5.50 lo multiplicaba por (rn(4) == 0), pero NaN·0 sigue siendo
 * NaN: siempre NaN; la tirada se conserva) */
static float d_ang(int lim) {
    uint32_t r = rn(10);
    if (r == 0) return 0.0f;
    if (r == 1) {
        (void)rn(4);
        return pd_bits2f(0x7FC00000u);
    }
    return (float)((int)rn((uint32_t)(2 * lim * 4 + 1)) - lim * 4) / 4.0f;
}
static void world_dyn(void) {
    uint32_t ns = 0x110, sl = m_alloc(ns * 0xB4 + 0x100), e = m_alloc(0xA4), o = m_alloc(0x40), v = m_alloc(0x40);
    uint32_t pool = m_alloc(0x400);   /* JObj de los huecos: 0x30 posibles, solapados cada 0x10 B */
    for (uint32_t k = 0; k < ns; k++) {
        uint32_t s = sl + k * 0xB4;
        for (uint32_t off = 0; off < 0xB4; off += 4) wr32(s + off, fbits(m_coord()));
        /* eje (x, y, z, giro) que fn_80076330 pasa a ángulos: coordenadas ×8 o ángulos ±200 con 0 y NaN */
        for (uint32_t off = 0x24; off < 0x34; off += 4) wr32(s + off, fbits(rn(3) ? m_coord() * 8.0f : d_ang(200)));
        wr32(s + 0xA8, pool + 0x10 * rn(0x30));
    }
    m_coords(pool, 0x100);
    for (uint32_t off = 0; off < 0xA4; off += 4) wr32(e + off, fbits(m_coord()));
    {   /* e+0x0: el bit 0x40 (ajuste por e+0x5A) 3/4; el resto de bits 1/4. e+0x4: 0x80000000, 0x400, 0x200, 0x100 y 0x10 1/2 */
        uint32_t f = rbits(0xFFFFFFFFu, 4);
        wr32(e + 0x0, f | (rn(4) ? 0x40u : 0u));
    }
    wr32(e + 0x4, rbits(0x80000710u, 2));
    wr32(e + 0xC, o);
    wr32(e + 0x54, fbits(d_ang(rn(4) == 0 ? 420 : 180)));   /* ángulo de referencia (a veces > 360) */
    {   /* e+0x5A: 0xE000 elige el caso (0x8000, 0x2000, 0x4000 u otro), 0x200, 0x30, 0x1800, 0xC y 3 */
        static const uint16_t top[] = {0x0000, 0x2000, 0x4000, 0x6000, 0x8000, 0xA000, 0xC000, 0xE000};
        uint32_t h = top[rn(8)];
        h |= rbits(0x1F3Fu, 2);
        if (rn(3) == 0) h &= ~0x200u;
        if (rn(2) == 0) h |= 0x30u & (rn(3) + 1) << 4;
        wr16(e + 0x5A, h);
    }
    wr32(e + 0x6C, fbits(m_float(1)));
    /* objeto: flags +0x0 (0x200, 0x2000, 0x20…), +0x1A elevación máxima, +0x1C/+0x1E acimut mínimo/máximo, +0x20 hueco
     * de referencia (< 0: grados), +0x22 huecos de los bytes bajo y alto */
    for (uint32_t off = 0; off < 0x40; off += 4) wr32(o + off, fbits(m_coord()));
    wr32(o + 0x0, rbits(0x13002220u, 2));
    wr16(o + 0x1A, rn(200));
    wr16(o + 0x1C, (uint32_t)(-(int)rn(200)));
    wr16(o + 0x1E, rn(200));
    wr16(o + 0x20, rn(4) == 0 ? (uint32_t)(-(int)rn(400)) : rn(8));
    {
        uint32_t w = 0;
        if (rn(3) != 0) {
            w = rn(8);
            if (rn(2)) w |= rn(8) << 8;
        }
        wr16(o + 0x22, w);
    }
    m_coords(v, 4);
    wr32(v + 0x10, fbits(d_ang(200)));
    wr32(v + 0x14, fbits(d_ang(200)));
    wr32(v + 0x18, fbits(m_coord()));
    wr32(v + 0x1C, fbits(m_coord()));
    role_val[R_DYNE] = e;
    role_val[R_DYNO] = o;
    role_val[R_DYNS] = sl;
    role_val[R_DYNV] = v;
    role_val[R_DYNI] = rn(6);
}

/* ==== RKO (04/10/26 08:58) — T5.53: modos de los arneses privados de T5.51/T5.52 (tools/ppcdiff/pendiente/) ==== */

/* ---- team (t551_chrB_harness.diff, chrB y su revisión): las 4 listas de equipo de lbl_802261C8 (centinela → +0xC primer
 * nodo; nodo 0x14 B: +0 personaje, +4/+8 compañeros, +0xC siguiente, +0x10 anterior) con personajes coherentes (modelo,
 * nodos de colisión de +0x168/+0x16C/+0x170 con tabla de 8 entradas de 0x40 B, +0x974 su nodo, +0x970 su centinela,
 * flags de +0x0/+0x128…+0x154/+0x854 con los bits que mira code_800376b0.c), GameCfg.chr[] y GameCfg.sceneWork (+0x3C).
 * --mode-opt t0or=MÁSCARA (PD_T0_OR: cada bit en +0x0 con prob. 1/2) y t128_N=VALOR (PD_T128_N: +0x128 del equipo N) ---- */
static uint32_t t_chrs[16];
static uint32_t t_sent[4];
static uint32_t mk_tnode_coll(void) {   /* nodo de colisión: +0x34 cuenta, +0x3C tabla de 8 entradas */
    uint32_t n = m_alloc(0x80), tab = m_alloc(8 * 0x40);
    wr32(n + 0x34, rn(8) == 0 ? 0 : 1 + rn(5));
    wr32(n + 0x3C, tab);
    for (uint32_t k = 0; k < 8; k++) wr32(tab + k * 0x40, rbits(0x3u, 3) | rbits(0xF0u, 2));
    return n;
}
static uint32_t mk_tchr(int team) {
    uint32_t a = m_alloc(0xA10);
    wr32(a + 0x0, rbits(0x01818011u, 2));
    if (mopt("t0or")) wr32(a + 0x0, rd32(a + 0x0) | rbits((uint32_t)strtoul(mopt("t0or"), NULL, 0), 2));
    wr32(a + 0x4, rn(5));
    wr32(a + 0x40, 0);
    wr32(a + 0x110, mk_model(1));
    wr32(a + 0x128, rbits(0x5C9F8811u, 3));
    {
        char nm[16];
        snprintf(nm, sizeof nm, "t128_%d", team);
        if (mopt(nm)) wr32(a + 0x128, (uint32_t)strtoul(mopt(nm), NULL, 0));
    }
    wr32(a + 0x12C, rbits(0x6780A0A2u, 3) | rbits(0x20000000u, 2));
    wr32(a + 0x130, rbits(0x00300002u, 4));
    wr32(a + 0x134, rbits(0x808u, 4));
    wr32(a + 0x140, rbits(0x80000001u, 2));
    wr32(a + 0x148, rbits(0xFu, 2));
    wr32(a + 0x14C, rbits(0x10000u, 4));
    wr32(a + 0x150, rbits(0x4u, 5));
    wr32(a + 0x854, rbits(0x200u, 5));
    wr32(a + 0x858, rn(4) == 0 ? 0 : rn(200));
    wr32(a + 0x868, rn(5) == 0 ? rn(3) : 0);
    wr32(a + 0x2BC, rn(6) == 0 ? (uint32_t)-(int)rn(300) : rn(300));
    wr32(a + 0x1B0, rn(0x10000) - 0x8000);
    wr32(a + 0x2B8, rn(0x10000) - 0x8000);
    wr32(a + 0x2C0, rn(0x10000) - 0x8000);
    wr32(a + 0x2C8, rn(400));
    wr32(a + 0x19C, fbits(m_coord()));
    wr32(a + 0x1A0, fbits(m_coord()));
    wr32(a + 0x1A4, fbits(m_coord()));
    wr16(a + 0x164, rn(50));
    wr16(a + 0x166, rn(50));
    wr32(a + 0x170, mk_tnode_coll());
    wr32(a + 0x16C, mk_tnode_coll());
    wr32(a + 0x168, mk_tnode_coll());
    wr32(a + 0x970, t_sent[team]);
    wr32(a + 0x954, 0);
    wr32(a + 0x958, 0);
    return a;
}
static void world_team(void) {
    for (int i = 0; i < 12; i++) lbl_802261D8.chr[i] = 0;
    for (int tm = 0; tm < 4; tm++) {
        t_sent[tm] = m_alloc(0x20);
        wr32(t_sent[tm] + 0x0, 1);
        wr32(t_sent[tm] + 0xC, 0);
        wr32(0x802261C8u + 4u * (uint32_t)tm, t_sent[tm]);
    }
    uint32_t nodes[16];
    int nn = 0;
    for (int tm = 0; tm < 4; tm++) {
        int cnt = tm < 2 ? (int)rn(3) + (rn(4) != 0) : (int)rn(3);   /* equipos 0/1 casi siempre con alguien */
        uint32_t prev = t_sent[tm];
        for (int k = 0; k < cnt && nn < 12; k++) {
            uint32_t n = m_alloc(0x20), c = mk_tchr(tm);
            wr32(n + 0x0, c);
            wr32(n + 0x4, 0);
            wr32(n + 0x8, 0);
            wr32(n + 0xC, 0);
            wr32(n + 0x10, prev);
            wr32(prev + 0xC, n);
            wr32(c + 0x974, n);
            prev = n;
            nodes[nn] = n;
            t_chrs[nn++] = c;
        }
    }
    for (int i = 0; i < nn && i < 12; i++) lbl_802261D8.chr[i] = t_chrs[i];   /* GameCfg.chr[] (fn_8003779C) */
    for (int i = 0; i < nn; i++) {   /* compañeros, rivales y enlaces de +0x954/+0x958 */
        uint32_t c = t_chrs[i];
        if (rn(3) == 0 && nn > 1) wr32(nodes[i] + 0x4, nodes[rn((uint32_t)nn)]);
        if (rn(3) == 0 && nn > 1) wr32(nodes[i] + 0x8, nodes[rn((uint32_t)nn)]);
        if (rn(3) == 0 && nn > 1) {   /* agarre: a veces cruzado (c+0x954 = d y d+0x958 = c) */
            uint32_t d = t_chrs[rn((uint32_t)nn)];
            wr32(c + 0x954, d);
            if (rn(2)) wr32(d + 0x958, c);
        }
        if (rn(3) == 0 && nn > 1) {
            uint32_t d = t_chrs[rn((uint32_t)nn)];
            wr32(c + 0x958, d);
            if (rn(2)) wr32(d + 0x954, c);
        }
        wr32(c + 0x40, nn > 1 ? t_chrs[rn((uint32_t)nn)] : 0);
        if (rn(8) == 0) wr32(c + 0x970, rn(2) ? 0 : t_sent[rn(4)]);
    }
    {
        uint32_t sw = m_alloc(0x170);
        wr32(sw + 0x3C, rn(4) ? m_alloc(0x80) : 0);
        lbl_802261D8.sceneWork = sw;
    }
    role_val[R_TCHR] = nn ? t_chrs[rn((uint32_t)nn)] : 0;
    role_val[R_TCHR2] = nn ? t_chrs[rn((uint32_t)nn)] : 0;
    role_val[R_TNODE] = nn ? nodes[rn((uint32_t)nn)] : 0;
    role_val[R_TNODE2] = nn ? nodes[rn((uint32_t)nn)] : 0;
}

/* ---- col (t551_md_harness.diff, con la ampliación «T5.51 (2)»): colisiones de huesos de modeldyn. De 1 a 4 nodos de
 * 0x40 B (+0xC siguiente, +0x2C/+0x30 flags, +0x34 cuenta, a veces negativa, +0x3C sus restricciones) con 0-5
 * restricciones de 0x40 B (flags, matrices de +0x4/+0xC con la traslación como centro o extremos de la cápsula, módulo en
 * +0x1C, radio en +0x2C, bit 0x800); la DynList del pool con la cadena por +0xC; el objeto dyn con el nodo en +0x124; el
 * modelo (+0x104 dyn, +0x108 m2) y el estado de hueso e con los huecos de +0x62 (fn_80074A14) ---- */
static uint32_t c_qflags(void) {
    uint32_t f = rbits(0x40000207u, 3);
    if (rn(4) == 0) f |= rbits(0x0000F0F0u, 4);
    return f;
}
static float c_mod(void) {
    uint32_t r = rn(10);
    if (r == 0) return 0.0f;
    if (r == 1) return -(float)(1 + rn(64)) / 8.0f;
    if (r == 2) return pd_bits2f(0x7FC00000u);
    return (float)(1 + rn(400)) / 16.0f;
}
static uint32_t c_n[4];
static uint32_t c_node(int k) {
    uint32_t n = rn(6), a = m_alloc(0x40 + 0x40 * (n ? n : 1));
    for (uint32_t off = 0; off < 0x40; off += 4) wr32(a + off, fbits(m_coord()));
    wr32(a + 0xC, 0);
    wr32(a + 0x2C, rbits(0x40000000u, 2) | rbits(0x0000FF00u, 6));
    wr32(a + 0x30, rbits(0x00004003u, 2) | rbits(0x0F000000u, 6));
    wr32(a + 0x34, rn(12) == 0 ? (uint32_t)(-(int)(1 + rn(3))) : n);
    wr32(a + 0x3C, a + 0x40);
    for (uint32_t i = 0; i < n; i++) {
        uint32_t q = a + 0x40 + 0x40 * i;
        for (uint32_t off = 0; off < 0x40; off += 4) wr32(q + off, fbits(m_coord()));
        wr32(q, c_qflags());
        if (rn(4) == 0) {
            wr32(q + 0x10, 0);
            wr32(q + 0x14, 0);
            wr32(q + 0x18, 0);
        }
        wr32(q + 0x1C, fbits(c_mod()));
        {   /* matrices de +0x4 y +0xC (traslación = centro / extremos de la cápsula), radio en +0x2C, bit 0x800 */
            uint32_t m1 = m_alloc(0x30), m2 = m_alloc(0x30);
            m_coords(m1, 12);
            m_coords(m2, 12);
            if (rn(3) == 0) {
                wr32(m2 + 0xC, rd32(m1 + 0xC));
                wr32(m2 + 0x1C, rd32(m1 + 0x1C));
                wr32(m2 + 0x2C, rd32(m1 + 0x2C));
            }
            wr32(q + 0x4, m1);
            wr32(q + 0xC, m2);
            wr32(q + 0x2C, fbits(rn(10) == 0 ? c_mod() : (float)(1 + rn(96)) / 8.0f));
            if (rn(2)) wr32(q, rd32(q) | 0x800u);
        }
    }
    c_n[k] = n;
    return a;
}
static void world_col(void) {
    uint32_t nn = 1 + rn(4), nd[4], head = 0, pool, dyn, m2, c, ci, idx, r;
    for (uint32_t k = 0; k < nn; k++) nd[k] = c_node((int)k);
    if (rn(8)) {
        for (int k = (int)nn - 1; k >= 0; k--)
            if (rn(4)) {
                wr32(nd[k] + 0xC, head);
                head = nd[k];
            }
    }
    pool = m_alloc(0x18);
    wr32(pool + 0x0, 1);
    wr32(pool + 0x4, pool);
    wr32(pool + 0x8, pool);
    wr32(pool + 0xC, head);
    wr32(pool + 0x10, rn(5));
    wr32(pool + 0x14, rn(5));
    m2 = nd[0];
    ci = rn(3) == 0 ? 0 : rn(nn);
    c = nd[ci];
    dyn = m_alloc(0x130);
    for (uint32_t off = 0; off < 0x130; off += 4) wr32(dyn + off, fbits(m_coord()));
    wr32(dyn + 0x124, c);
    idx = c_n[0] ? rn(c_n[0]) : 0;
    if (rn(10) == 0) idx = rn(8);
    /* restricción r de fn_80074D64: una del propio nodo c (1/3, cubre r == q) o de m2; casi siempre con el bit 4 */
    if (c_n[ci] && rn(3) == 0) r = c + 0x40 + 0x40 * rn(c_n[ci]);
    else r = m2 + 0x40 + 0x40 * idx;
    if (rn(4)) wr32(r, (c_qflags() | 4u) & ~(rn(2) ? 3u : 0u));
    role_val[R_COLN] = c;
    role_val[R_COLM2] = rn(16) == 0 ? 0 : m2;
    role_val[R_COLI] = idx;
    {
        static const uint32_t mk[] = {0x4000, 0x4000, 0x4000, 0x4001, 0x1, 0xFFFFFFFFu, 0};
        static const uint32_t ex[] = {0, 0, 0, 0x1, 0x4000, 0x2};
        role_val[R_COLMASK] = mk[rn(7)];
        role_val[R_COLEXCL] = ex[rn(6)];
    }
    role_val[R_COLPOOL] = pool;
    role_val[R_COLDYN] = dyn;
    role_val[R_COLR] = r;
    {   /* otra restricción (de cualquier nodo con alguna) */
        uint32_t k = rn(nn);
        role_val[R_COLQ] = c_n[k] ? nd[k] + 0x40 + 0x40 * rn(c_n[k]) : r;
    }
    {   /* modelo con +0x104 = dyn y +0x108 = m2, y estado de hueso e (0xA4) con los huecos de +0x62 (fn_80074A14) */
        uint32_t m = m_alloc(0x110), e = m_alloc(0xA4);
        for (uint32_t off = 0; off < 0x110; off += 4) wr32(m + off, fbits(m_coord()));
        wr32(m + 0x104, dyn);
        wr32(m + 0x108, rn(10) == 0 ? 0 : m2);
        for (uint32_t off = 0; off < 0xA4; off += 4) wr32(e + off, fbits(m_coord()));
        wr32(e + 0x4, rbits(0xA0000110u, 2) | (rn(6) ? 0x40000000u : 0));
        wr32(e + 0x54, fbits(rn(8) == 0 ? pd_bits2f(0x7FC00000u) : (float)((int)rn(1441) - 720) / 4.0f));
        for (uint32_t k = 0; k < 5; k++) {
            uint32_t v = rn(5) == 0 ? 0xFFFFu : (c_n[0] ? rn(c_n[0]) : 0);
            wr16(e + 0x62 + 2 * k, v);
        }
        role_val[R_COLM] = m;
        role_val[R_COLE] = e;
    }
    role_val[R_COLV] = m_alloc(0x20);   /* T5.53: vector (fn_80075158, fn_80074E68) */
    m_coords(role_val[R_COLV], 8);
}

/* ---- bytecode (t551_bytecode_harness.diff): programa de HSD_ByteCodeEval coherente. La pila tiene la profundidad que
 * necesita cada op, los saltos van sobre regiones neutras, hay opcodes inválidos y 0xFF de vez en cuando, y acaba en
 * 0x01; args[16] con valores difíciles (±0, ±inf, NaN, señalizadores, desnormales, enteros). HSD_SListPrepend/Remove
 * hacen de pila de verdad (bc_stack_ret). --mode-opt un=07,08 / bin=1B,21: solo esos unarios / binarios (hex);
 * prog="06 3F800000 21 01|…": programas fijos (8 cifras = palabra), uno por caso, en ciclo; dump: los imprime ---- */
static uint32_t bc_pc, bc_nargs;
static void bc_emit(uint32_t b) { wr8(bc_pc++, b); }
static uint32_t bc_val(void) {
    static const uint32_t W[] = {
        0x00000000, 0x80000000, 0x3F800000, 0xBF800000, 0x3F000000, 0x40000000, 0x42C80000, 0x42B40000, 0xC2340000,
        0x43340000, 0x40490FDB, 0x7F800000, 0xFF800000, 0x7FC00000, 0xFFC00000, 0x7F800001, 0x00000001, 0x00400000,
        0x00800000, 0x7F7FFFFF, 0xFF7FFFFF, 0x3E800000, 0x41200000, 0x3DCCCCCD, 0xBF000000, 0x501502F9, 0x3F7FFFFF,
        1, 2, 3, 0xFFFFFFFF, 0x7FFFFFFF, 0x80000001, 5, 100, 0x10, 7, 0xFFFFFFFE, 0x12345678, 0x43B40000, 0xC3340000,
    };
    uint64_t r = rnd();
    if (r % 11 == 0) return (r >> 8) & 1 ? 0x80000000u : 0u;   /* ±0 a menudo (mínimos, |x|, atan2) */
    switch (r % 5) {
    case 0: case 1: return W[(r >> 8) % (sizeof W / sizeof W[0])];
    case 2: case 3: {
        float f = (float)((int64_t)((r >> 8) % 200001) - 100000) / (float)(1u << ((r >> 30) % 16));
        return fbits(f);
    }
    default: return (uint32_t)(r >> 20);
    }
}
static const uint8_t bc_un[] = {0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14,
                                0x15, 0x16, 0x28, 0x31};
static uint8_t bc_bin[0x40], bc_un2[32];
static int bc_nbin, bc_nun2;
static int bc_push(int d) {   /* empuja algo; devuelve cuánto crece la pila (0 si es un 0x3C que no encuentra el elemento) */
    uint32_t r = rn(10);
    if (r < 4 || (r >= 7 && d == 0)) {
        uint32_t w = bc_val();
        bc_emit(0x06);
        bc_emit(w >> 24); bc_emit(w >> 16); bc_emit(w >> 8); bc_emit(w);
        return 1;
    }
    if (r < 7) {
        uint32_t i = rn(10) == 0 ? rn(16) : rn(bc_nargs);
        bc_emit(0x02);
        bc_emit(i >> 8); bc_emit(i);
        return 1;
    }
    uint32_t n = rn(12) == 0 ? (uint32_t)d + rn(2) : rn((uint32_t)d);
    bc_emit(0x3C);
    bc_emit(n);
    return n < (uint32_t)d;
}
static void bc_region(int d) {   /* región neutra para la profundidad d */
    uint32_t len = rn(6);
    for (uint32_t i = 0; i < len; i++) bc_emit(d >= 1 ? bc_un[rn(sizeof bc_un)] : 0x00);
}
static void bc_hexlist(const char* s, uint8_t* out, int* n, int max) {
    for (const char* q = s; q && *q && *n < max;) {
        char* e;
        out[(*n)++] = (uint8_t)strtoul(q, &e, 16);
        if (e == q) break;
        q = *e ? e + 1 : e;
    }
}
static void bc_setup(void) {
    bc_on = 1;
    if (mopt("bin")) bc_hexlist(mopt("bin"), bc_bin, &bc_nbin, (int)sizeof bc_bin);
    else
        for (int o = 0x17; o <= 0x3B; o++)
            if (o != 0x28 && o != 0x31) bc_bin[bc_nbin++] = (uint8_t)o;
    if (mopt("un")) bc_hexlist(mopt("un"), bc_un2, &bc_nun2, (int)sizeof bc_un2);
}
static void world_bc(void) {
    uint32_t prog = m_alloc(0x2000), args = m_alloc(0x40);
    bc_node_lo = m_alloc(0x4000);   /* nodos de la pila: los dos lados empiezan aquí (run_asm/run_c) */
    bc_pc = prog;
    bc_nargs = 1 + rn(8);
    for (int i = 0; i < 16; i++) wr32(args + 4 * (uint32_t)i, bc_val());
    int d = 0, nops = 1 + (int)rn(40);
    for (int k = 0; k < nops; k++) {
        uint32_t r = rn(100);
        if (r < 25 || d == 0) d += bc_push(d);
        else if (r < 45) bc_emit(bc_nun2 ? bc_un2[rn((uint32_t)bc_nun2)] : bc_un[rn(sizeof bc_un)]);
        else if (r < 75) {
            if (d < 2) d += bc_push(d);
            else {
                bc_emit(bc_bin[rn((uint32_t)bc_nbin)]);
                d--;
            }
        } else if (r < 80) {
            uint32_t n = rn((uint32_t)d);
            bc_emit(0x05);
            bc_emit(n);
            d -= (int)n;
        } else if (r < 86) {   /* saltar si la cima no es cero (la saca) sobre una región neutra */
            d--;
            bc_emit(0x03);
            uint32_t at = bc_pc;
            bc_emit(0); bc_emit(0);
            bc_region(d);
            uint32_t len = bc_pc - (at + 2);
            wr8(at, len >> 8);
            wr8(at + 1, len);
        } else if (r < 89) {   /* saltar sobre basura */
            uint32_t len = rn(8);
            bc_emit(0x04);
            bc_emit(len >> 8); bc_emit(len);
            for (uint32_t i = 0; i < len; i++) bc_emit(rn(256));
        } else if (r < 93) bc_emit(0x00);
        else if (r < 97) bc_emit(0x3D + rn(0xFF - 0x3D));
        else {
            bc_emit(0xFF);
            bc_emit(rn(256));
        }
    }
    while (d < 1) d += bc_push(d);
    bc_emit(0x01);
    if (mopt("prog")) {   /* programa fijo: bytes hex «06 3F800000 21 01» (8 cifras = palabra); «|» separa programas */
        static char buf[16384];
        snprintf(buf, sizeof buf, "%s", mopt("prog"));
        char* pg = buf;
        int np = 1;
        for (char* q = buf; *q; q++) np += *q == '|';
        for (int k = cur_cs % np; k > 0; k--) pg = strchr(pg, '|') + 1;
        if (strchr(pg, '|')) *strchr(pg, '|') = 0;
        bc_pc = prog;
        for (char* tk = strtok(pg, " "); tk; tk = strtok(NULL, " ")) {
            uint32_t v = (uint32_t)strtoul(tk, NULL, 16);
            if (strlen(tk) == 8) {
                bc_emit(v >> 24); bc_emit(v >> 16); bc_emit(v >> 8); bc_emit(v);
            } else bc_emit(v);
        }
    }
    if (mopt("dump")) {
        fprintf(stderr, "BC caso %d prog (nargs %u):", cur_cs, bc_nargs);
        for (uint32_t x = prog; x < bc_pc; x++) fprintf(stderr, " %02X", *(uint8_t*)gmem_host(x));
        fprintf(stderr, "\nBC args:");
        for (int i = 0; i < 16; i++) fprintf(stderr, " %08X", rd32(args + 4 * (uint32_t)i));
        fprintf(stderr, "\n");
    }
    role_val[R_BCPROG] = rn(64) == 0 ? 0 : prog;
    role_val[R_BCARGS] = args;
    role_val[R_BCN] = bc_nargs;
}

/* ---- vmchr (t551_vm26_world.sh): grupos de la VM que trabajan con el personaje del script (0x26, 0x5B…). El personaje
 * va en VM_REG+0x38 (registro global 0xE), con su rival en +0x40, su nodo de equipo en +0x974 (+0x4 compañero, +0x8 otro
 * 4/5) que apuntan al compañero, el nodo del rival (+0x4 el mismo compañero, +0x8 otro 3/4) y el PlayerCfg de +0x34 (5/6:
 * +0xC0 el compañero 2/3, +0xC4 el rival 3/4). El resto de cada bloque, palabras aleatorias. Solo en grupos de la VM ---- */
static void world_vmchr(void) {
    uint32_t chr = m_alloc(0xA10), rival = m_alloc(0xA10), comp = m_alloc(0xA10);
    uint32_t node = m_alloc(0x20), cnode = m_alloc(0x20), node2 = m_alloc(0x20), rnode = m_alloc(0x20), rnode2 = m_alloc(0x20);
    uint32_t pcfg = m_alloc(0x100);
    wr32(VM_REG + 0x38, chr);
    wr32(chr + 0x40, rival);
    wr32(chr + 0x974, node);
    wr32(node + 0x4, cnode);
    wr32(cnode + 0x0, comp);
    if (rn(5)) wr32(node + 0x8, node2);
    wr32(node2 + 0x0, comp);
    wr32(rival + 0x974, rnode);
    if (rn(4)) wr32(rnode + 0x8, rnode2);
    wr32(rnode2 + 0x0, comp);
    wr32(rnode + 0x4, cnode);
    if (rn(6)) wr32(chr + 0x34, pcfg);
    if (rn(3)) wr32(pcfg + 0xC0, comp);
    if (rn(4)) wr32(pcfg + 0xC4, rival);
}

/* ---- gen (t552_gen_world.py, t552_gen_part.py): generadores de partículas. Lista de vivos lbl_80277830 de 1-4 PsGen
 * (cabeza 0 1/7 o el segundo 1/7; corte tras el tercero 1/5), cada uno con callback (cb1 1/11), nchild (0 2/3), AppSRT
 * (NULL 1/5; dueño = el generador 6/7, ref 2 o 1), genlife|type (forma 0-8 o 12 y bits 0x80-0x2000), JObj (NULL 1/7),
 * count (1-4, 0.5 o NaN), radius y angle (negativos a veces), auxflag 0-7, velocidad (0, solo z, solo x o aleatoria), kind
 * (0x10000 | bits, 0x20000, 0x30000 o 0) y aux[2]; psCamera (lbl_80277838) con su WObj y el vector de +0x2C; el
 * callback global lbl_80277840 (cb2 1/2) y la SList pendiente lbl_80277828 (vacía 8/9) ---- */
static void world_gen(void) {
    static const uint32_t shape[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 12};
    static const float cnt[] = {1.0f, 2.0f, 3.0f, 1.5f, 0.5f, 4.0f};
    uint32_t n = 1 + rn(4), G[4], A[4], J[4];
    for (uint32_t i = 0; i < n; i++) {
        G[i] = m_alloc(0x100);
        A[i] = m_alloc(0x80);
        J[i] = mk_jobj();
    }
    for (uint32_t i = 0; i < n; i++) {
        uint32_t g = G[i], a = A[i], r;
        /* floats de posición, velocidad, gravedad, fricción, tamaño, radio, ángulo (0x24-0x4C) y aux (0x60-0x8C):
         * coordenadas (de mantisa completa con --hard-floats); los campos de abajo pisan algunos */
        for (uint32_t off = 0x24; off < 0x50; off += 4) wr32(g + off, fbits(m_coord()));
        for (uint32_t off = 0x60; off < 0x90; off += 4) wr32(g + off, fbits(m_coord()));
        wr32(g + 0x0, i + 1 < n ? G[i + 1] : 0);
        if (i == 2 && rn(5) == 0) wr32(g + 0x0, 0);
        wr32(g + 0x5C, rn(11) == 0 ? cb_addr[CB_1] : 0);
        if (rn(3)) wr32(g + 0x50, 0);
        wr32(g + 0x54, rn(5) == 0 ? 0 : a);
        wr32(a + 0x4, rn(7) ? g : rd32(a + 0x4));
        if (rn(3)) wr32(a + 0x30, i + 1 == n ? 1 : 2);
        wr16(g + 0x14, rn(4) ? 1 : rn(4));
        wr16(g + 0x16, shape[rn(10)] | rbits(0x3F80u, 3) | (rn(2) ? 0x100u : 0));
        wr32(g + 0x10, rn(7) == 0 ? 0 : J[i]);
        r = rn(7);
        wr32(g + 0x0C, r < 6 ? fbits(cnt[r]) : 0x7FC00000u);   /* NaN: pasa el primer filtro pero no genera */
        r = rn(3);
        if (r < 2) wr32(g + 0x48, fbits(r ? -1.5f : 2.0f));
        r = rn(11);
        if (r < 4) {
            static const float an[] = {-0.5f, -2.0f, 0.25f, 1.0f};
            wr32(g + 0x4C, fbits(an[r]));
        }
        wr16(g + 0x90, rn(13) < 8 ? rn(8) : rd32(g + 0x90) >> 16);
        r = rn(17);
        for (uint32_t k = 0; k < 3 && r < 3; k++)
            wr32(g + 0x30 + 4 * k, r == 0 ? 0 : fbits(r == 1 ? (k == 2 ? 1.0f : 0.0f) : (k == 0 ? 1.0f : 0.0f)));
        r = rn(19);
        wr32(g + 0x04, r < 4 ? 0x00010000u | r << 2 : r == 4 ? 0x00020000u : r == 5 ? 0x00030000u : r == 6 ? 0 : rd32(g + 0x04));
        if (rn(23) < 8) wr32(g + 0x68, 0);
    }
    {
        uint32_t r = rn(7);
        wr32(0x80277830u, r == 1 ? 0 : r == 2 && n > 1 ? G[1] : G[0]);
    }
    {   /* psCamera: CObj con +0x8 = 1, +0x24 su WObj, +0x2C up (0, 1, 0) 1/5 */
        uint32_t c = m_alloc(0x100), w = m_alloc(0x40);
        wr32(0x80277838u, c);
        wr32(c + 0x08, 1);
        wr32(c + 0x24, w);
        if (rn(5) == 0) {
            wr32(c + 0x2C, 0);
            wr32(c + 0x30, fbits(1.0f));
            wr32(c + 0x34, 0);
        }
        if (rn(29) == 0) wr32(w + 0x0C, 0);
    }
    wr32(0x80277840u, rn(2) ? cb_addr[CB_2] : 0);
    if (rn(9)) wr32(0x80277828u, 0);
    uint32_t k = rn(n);
    role_val[R_GEN] = G[k];
    role_val[R_GSRT] = A[k];
    role_val[R_GJOBJ] = J[k];
}

/* ---- ptcl (t552_psi_run.py): una partícula de psInterpretParticle0 con su programa, su generador, AppSRT, tablas de
 * bancos, JObj de anclaje (lbl_8024AC70) y la tabla de callbacks (lbl_80277810, 1/4). El programa es memoria aleatoria
 * (fuzz) salvo --mode-opt prog="C5 05 11 …|…" (uno por caso, en ciclo); kind=1,3 (hex, en ciclo por caso) y life=N
 * (0x10 por defecto). El generador lleva la tabla de +0x58 con _psListGetNext y HSD_JObjAddTx ---- */
#define F_PSNEXT 0x8019FA7Cu   /* _psListGetNext */
#define F_ADDTX 0x8019F880u    /* HSD_JObjAddTx */
static uint32_t pt_kind[16];
static int pt_nkind = -1;
static void world_ptcl(void) {
    uint32_t P = m_alloc(0x100), PV = m_alloc(0x100), PROG = m_alloc(0x400), G = m_alloc(0x100), A = m_alloc(0x80),
             A2 = m_alloc(0x80), U = m_alloc(0x100), J = mk_jobj(), T = m_alloc(0x20), BK = m_alloc(0x400);
    uint32_t life = mopt("life") ? (uint32_t)strtoul(mopt("life"), NULL, 0) : 0x10, r;
    if (pt_nkind < 0) {
        pt_nkind = 0;
        if (mopt("kind"))
            for (const char* q = mopt("kind"); *q && pt_nkind < 16;) {
                char* e;
                pt_kind[pt_nkind++] = (uint32_t)strtoul(q, &e, 16);
                if (e == q) break;
                q = *e ? e + 1 : e;
            }
    }
    /* partícula */
    wr32(P + 0x4, pt_nkind ? pt_kind[cur_cs % pt_nkind] : 0);
    wr32(P + 0x18, 0x5A3C0001u);
    wr32(P + 0x20, PROG);
    wr32(P + 0x24, 0x10);
    wr32(P + 0x28, 0x00040000u | (life & 0xFFFF));
    wr32(P + 0x94, U);
    wr32(P + 0x98, 0);
    wr32(P + 0x8C, rn(5) ? G : 0);
    r = rn(3);
    wr32(P + 0x90, r == 0 ? 0 : r == 1 ? A : A2);
    /* generador */
    wr32(G + 0x4, 0);
    wr32(G + 0x10, J);
    r = rn(3);
    wr32(G + 0x14, r == 0 ? 0x00002000u : r == 1 ? 0x00001000u : 0x00003F00u);
    r = rn(4);
    wr32(G + 0x54, r == 1 ? A2 : r == 2 ? 0 : A);
    wr32(G + 0x58, rn(3) ? T : 0);
    wr32(T + 0x4, F_PSNEXT);
    wr32(T + 0x8, rn(4) == 1 ? 0 : F_ADDTX);
    /* AppSRT */
    wr32(A + 0x4, G);
    wr32(A + 0x70, rn(3) == 2 ? 0x100 : 0);
    wr32(A2 + 0x4, G);
    wr32(A2 + 0x70, 0);
    /* JObj de anclaje */
    for (uint32_t i = 0; i < 4; i++) wr32(0x8024AC70u + 4 * i, rn(2) ? J : 0);
    /* bancos: P+8 = banco 5, grupo de texturas 1 o 3; lbl_8024A670[5] (remapeo, NULL 1/3) y lbl_8024A870[5] (grupos) */
    wr32(P + 0x8, rn(3) == 1 ? 0x05020300u : 0x05020100u);
    wr32(0x8024A670u + 5 * 4, rn(3) == 0 ? 0 : BK);
    wr32(0x8024A870u + 5 * 4, BK + 0x100);
    wr32(BK + 0x108, BK + 0x200);
    wr32(BK + 0x200 + 0x1C, BK + 0x300);
    wr32(BK + 0x200 + 0x24, 0);
    /* tabla de callbacks (0xE1), 1/4 */
    if (rn(4) == 0) {
        uint32_t e1 = m_alloc(0x10);
        wr32(0x80277810u, e1);
        wr32(e1 + 0x0, F_PSNEXT);
        wr32(e1 + 0x4, F_PSNEXT);
        wr32(e1 + 0x8, 0);
        if (rn(3) == 0) wr32(P + 0x0, 0xFFFFFFFFu);
    }
    /* cuentas atrás que acaban este frame; aceleración de giro 0 a veces */
    if (rn(2)) {
        wr32(P + 0x6C, 0x00010001u);
        wr32(P + 0x7C, 0x0001ABCDu);
    } else {
        wr32(P + 0x78, 0x00010001u);
    }
    if (rn(3) == 0) wr32(P + 0x68, 0);
    /* programa fijo */
    if (mopt("prog")) {
        static char buf[16384];
        snprintf(buf, sizeof buf, "%s", mopt("prog"));
        char* pg = buf;
        int np = 1;
        for (char* q = buf; *q; q++) np += *q == '|';
        for (int k = cur_cs % np; k > 0; k--) pg = strchr(pg, '|') + 1;
        if (strchr(pg, '|')) *strchr(pg, '|') = 0;
        uint32_t pc = PROG;
        for (char* tk = strtok(pg, " "); tk; tk = strtok(NULL, " ")) {
            uint32_t v = (uint32_t)strtoul(tk, NULL, 16);
            if (strlen(tk) == 8) {
                wr8(pc++, v >> 24); wr8(pc++, v >> 16); wr8(pc++, v >> 8); wr8(pc++, v);
            } else wr8(pc++, v);
        }
        while (pc & 3) wr8(pc++, 0x01);
    }
    wr32(PV + 0x0, P);
    role_val[R_PTCL] = P;
    role_val[R_PPREV] = rn(2) ? 0 : PV;
    role_val[R_PGEN] = G;
    role_val[R_PSRT] = A;
}

/* ---- RKO (09/10/26 20:13) — T5.57: modo dsub (copia privada de psdisp de T5.55, build/t555/psdisp). Una partícula de
 * dibujo para psDispSub y psDispSubAppSRT (y lo que llaman de la TU: psDispSubMakePolygon). Principal: dsp.
 *   - Globales: matrices de lbl_8024AC90 (vista, proyección con proj[0] = 0 la mitad, clip con la fila y a 0 1/8 —giro
 *     de pantalla ±π/2—, inversa), rotación lbl_8024AD3C, ejes lbl_8027786C-80, matriz en curso lbl_8027784C (0 o 3) y
 *     frame lbl_80276BD0.
 *   - Partícula: kind con los bits que miran (densidad 1/2), colores e interpolación de la estela, floats de vel, grav,
 *     fric, pos, size y rotate (0 1/4; |giro| ≤ 0.01, sin rotar, 1/4), +0x88, generador (NULL 1/4; floats en
 *     +0x24-+0x60) y AppSRT (NULL 1/8; floats +0x08-+0x2C, estado 0-2, frame igual al global 1/2, matriz +0x34, +0x72
 *     0/1; transparente 1/4: identidad sin recalcular, para que las divisiones por cero de abajo valgan también con
 *     AppSRT).
 *   - Forma (dshape, también en enteros): 0 (1/3) o una tabla de 0-3 primitivas de 0-4 vértices.
 *   - Divisiones por cero de la perspectiva: d1 = 0 (1/8: fila z de la vista a 0) y, sin el bit 4, d0 = 0 con d1 ≠ 0
 *     (1/6), y d1 = 0 con d0 ≠ 0 (1/8).
 *   - --mode-opt kind=K1,K2,… (hexadecimal, en ciclo por caso): kind fijo, con sus 4 bits bajos aleatorios ---- */
static void ds_shape_tbl(uint32_t S);
static uint32_t ds_kind[32];
static int ds_nkind = -1;
static float ds_unit(void) { return rn(4) == 0 ? m_coord() : (float)rn(9) / 8.0f; }
static void world_dsub(void) {
    uint32_t P = m_alloc(0xA0), G = m_alloc(0x80), A = m_alloc(0x80), S = m_alloc(0x100), M = 0x8024AC90u, r;
    if (ds_nkind < 0) {
        ds_nkind = 0;
        if (mopt("kind"))
            for (const char* q = mopt("kind"); *q && ds_nkind < 32;) {
                char* e;
                ds_kind[ds_nkind++] = (uint32_t)strtoul(q, &e, 16);
                if (e == q) break;
                q = *e ? e + 1 : e;
            }
    }
    m_coords(M, 12);
    r = rn(4);
    wr32(M + 0x30, r < 2 ? 0 : r == 2 ? fbits(1.0f) : fbits(m_coord()));
    m_coords(M + 0x34, 6);
    m_coords(M + 0x4C, 8);
    if (rn(8) == 0) zero(M + 0x5C, 0x10);   /* fila y de clip a 0: giro de pantalla ±π/2 */
    m_coords(M + 0x7C, 12);
    m_coords(0x8024AD3Cu, 12);
    m_coords(0x8027786Cu, 6);
    wr32(0x8027784Cu, rn(2) ? 0 : 3);
    wr8(0x80276BD0u, rn(256));
    /* partícula */
    zero(P, 0xA0);
    wr32(P + 0x4, ds_nkind ? ds_kind[cur_cs % ds_nkind] | rbits(0x0000000Fu, 2)
                           : rbits(0x80300000u | 0x000C0000u | 0x400u | 0x80u | 0x4u, 2) | rbits(0x7F030B7Bu, 4));
    wr32(P + 0x8, rn(0x10000) << 16 | rn(0x10000));
    wr16(P + 0x0E, rn(3) ? 0 : 1 + rn(0x40));
    wr16(P + 0x6C, rn(0x41));
    wr32(P + 0x70, rn(0x10000) << 16 | rn(0x10000));
    wr32(P + 0x12, rn(0x10000) << 16 | rn(0x10000));
    m_coords(P + 0x2C, 10);
    r = rn(8);   /* giro: 0, ±pequeño (|giro| ≤ 0.01: sin rotar) o cualquiera */
    if (r < 2) wr32(P + 0x50, 0);
    else if (r == 2) wr32(P + 0x50, fbits(0.005f));
    else if (r == 3) wr32(P + 0x50, fbits(-0.0099f));
    wr32(P + 0x88, fbits(ds_unit()));
    wr32(P + 0x8C, rn(4) ? G : 0);
    wr32(P + 0x90, rn(8) ? A : 0);
    /* generador: centro (+0x24), giro (+0x3C), radio (+0x48), ángulo (+0x4C), +0x60 */
    m_coords(G + 0x24, 0x10);
    /* AppSRT */
    m_coords(A + 0x8, 9);
    wr8(A + 0x30, rn(3));
    wr8(A + 0x31, rn(2) ? *(uint8_t*)gmem_host(0x80276BD0u) : rn(256));
    m_coords(A + 0x34, 12);
    wr8(A + 0x72, rn(2));
    if (rn(4) == 0) {   /* AppSRT transparente: matriz +0x34 identidad sin recalcular (frame igual) y sin +0x72 */
        zero(A + 0x34, 0x30);
        zero(A + 0x8, 0xC);   /* sin traslación: la velocidad pasa tal cual */
        wr32(A + 0x34, fbits(1.0f));
        wr32(A + 0x48, fbits(1.0f));
        wr32(A + 0x5C, fbits(1.0f));
        wr8(A + 0x31, *(uint8_t*)gmem_host(0x80276BD0u));
        wr8(A + 0x72, 0);
    }
    ds_shape_tbl(S);   /* forma */
    /* divisiones por cero de la perspectiva */
    r = rn(48);
    if (r < 6) {
        zero(M + 0x20, 0x10);
    } else if (r < 14 && !(rd32(P + 0x4) & 4)) {
        float pz, vz, qz;
        uint32_t b;
        b = rd32(P + 0x48); memcpy(&pz, &b, 4);
        b = rd32(P + 0x34); memcpy(&vz, &b, 4);
        qz = pz - vz;
        wr32(M + 0x20, 0);
        wr32(M + 0x24, 0);
        wr32(M + 0x28, fbits(1.0f));
        wr32(M + 0x2C, fbits(-qz));
    } else if (r < 20) {   /* d1 = 0 con d0 ≠ 0 (fila z = (0, 0, 1, -pz)) */
        float pz;
        uint32_t b = rd32(P + 0x48);
        memcpy(&pz, &b, 4);
        wr32(M + 0x20, 0);
        wr32(M + 0x24, 0);
        wr32(M + 0x28, fbits(1.0f));
        wr32(M + 0x2C, fbits(-pz));
    }
    role_val[R_DSP] = P;
    role_val[R_DSHAPE] = rn(3) == 0 ? 0 : S;
}

/* ---- RKO (09/10/26 20:13) — T5.57: modo disp (copia privada de psdisp de T5.55; el de T5.54 dejaba la mayoría de los
 * casos cayendo en los dos lados). Mundo de psDispParticles(mask, mode) con partículas que las subrutinas de la TU
 * (psDispSub, psDispSubAppSRT, estelas, puntos, setupChanReg/setupTevReg) recorren de verdad sin fallar. Sin principal:
 *   - globales: vista, proyección (proj[0] = 0 la mitad) e inversa de lbl_8024AC90 (las escriben stubs que no escriben),
 *     rotación lbl_8024AD3C, frame lbl_80276BD0 (0xFF 1/3), fog lbl_80277848 (NULL 1/4);
 *   - 3 tablas de forma; bancos 0-3: formas (lbl_8024A970, NULL 1/4; entrada 0, -4 o tabla de pose con forma o 0) y grupos
 *     de texturas (lbl_8024A870; grupo NULL 1/5, 1-3 imágenes, formato de la lista, paletas e imágenes NULL 1/4);
 *   - las 16 listas (lbl_8024AD70; vacía 1/4 o 1-5 partículas), marca de reordenar 1/2 y segunda mitad (+0x80);
 *   - cada partícula con su generador (NULL 1/4) y AppSRT (1/3), kind con los bits que mira la TU (densidad 1/2),
 *     tamaños variados (negativo, 0, < épsilon, épsilon, NaN, 42.5, > 42.5), test de alfa (1/8 igual al estado
 *     inicial: 0, 0, 0xFF) e interpolaciones de color;
 *   - papeles (enteros): dmask (0xFFFF 3/4) y dmode (1 y 2; 0, 3 y -1 a veces) ---- */
static uint32_t ds_rnd32(void) { return rn(0x10000) << 16 | rn(0x10000); }
static void ds_shape_tbl(uint32_t S) {
    static const uint32_t prims[] = {0x80, 0x90, 0x98, 0xA0, 0xA8, 0xB0, 0xB8};
    uint32_t n = rn(8) == 0 ? 0 : 1 + rn(3), q = S + 4;
    wr32(S, n);
    for (uint32_t k = 0; k < n; k++) {
        uint32_t nv = rn(5);
        wr8(q, prims[rn(7)]);
        wr8(q + 1, nv);
        wr16(q + 2, rn(0x10000));
        q += 4;
        for (uint32_t v = 0; v < nv; v++, q += 8) {
            wr32(q, fbits(ds_unit()));
            wr32(q + 4, fbits(ds_unit()));
        }
    }
}
static void ds_ptcl(uint32_t P, uint32_t G, uint32_t A, uint32_t kind) {
    static const float sizes[] = {-1.0f, 0.0f, 1e-8f, 1.1920929e-07f, 0.5f, 2.0f, 50.0f, 42.5f, 7.0f};
    uint32_t r;
    zero(P, 0xA0);
    wr32(P + 0x4, kind);
    wr32(P + 0x8, rn(4) << 24 | rn(2) << 16 | rn(2) << 8 | (rn(3) ? 0xFFu : rn(2)));
    wr16(P + 0x0C, rn(0x10000));
    wr16(P + 0x0E, rn(3) ? 0 : 1 + rn(0x40));
    wr16(P + 0x10, rn(3) ? 0 : 1 + rn(0x40));
    wr32(P + 0x12, ds_rnd32());
    wr32(P + 0x16, ds_rnd32());
    m_coords(P + 0x2C, 10);
    r = rn(12);
    if (r < 9) wr32(P + 0x4C, fbits(sizes[r]));
    else if (r == 9) wr32(P + 0x4C, 0x7FC00000u);
    r = rn(8);
    if (r < 2) wr32(P + 0x50, 0);
    else if (r == 2) wr32(P + 0x50, fbits(0.005f));
    wr16(P + 0x54, rn(2) ? 0 : rn(0x10000));
    wr8(P + 0x56, rn(2) ? 0x33 : rn(256));
    wr8(P + 0x57, rn(2) ? 1 : rn(256));
    wr8(P + 0x58, rn(2) ? 0xFF : rn(256));
    wr16(P + 0x5A, rn(2) ? 0 : 1 + rn(0x40));
    wr16(P + 0x5C, rn(2) ? 0 : 1 + rn(0x40));
    wr16(P + 0x6C, rn(0x41));
    wr16(P + 0x6E, rn(0x41));
    wr32(P + 0x70, ds_rnd32());
    wr32(P + 0x74, ds_rnd32());
    wr16(P + 0x78, rn(0x41));
    wr16(P + 0x7A, rn(0x41));
    wr16(P + 0x7C, rn(0x10000));
    wr16(P + 0x7E, rn(0x10000));
    if (rn(8) == 0) {   /* test de alfa igual al estado inicial de psDispParticles (0, 0, 0xFF) */
        wr16(P + 0x54, 0);
        wr8(P + 0x56, 0);
        wr8(P + 0x57, 0);
        wr8(P + 0x58, 0xFF);
    }
    wr32(P + 0x80, ds_rnd32());
    wr32(P + 0x84, ds_rnd32());
    wr32(P + 0x88, fbits(ds_unit()));
    wr32(P + 0x8C, rn(4) ? G : 0);
    wr32(P + 0x90, rn(3) ? 0 : A);
    m_coords(G + 0x24, 0x10);
    m_coords(A + 0x8, 9);
    wr8(A + 0x30, rn(3));
    wr8(A + 0x31, rn(2) ? *(uint8_t*)gmem_host(0x80276BD0u) : rn(256));
    m_coords(A + 0x34, 12);
    wr8(A + 0x72, rn(2));
}
static void world_disp(void) {
    static const uint32_t fmts[] = {0, 1, 4, 6, 7, 8, 8, 9, 9, 0xA, 0xE, 0xFFFFFFFFu, 3, 5};
    static const int modes[] = {1, 1, 1, 2, 2, 2, 0, 3, -1};
    uint32_t M = 0x8024AC90u, S[3], r;
    m_coords(M, 12);
    r = rn(4);
    wr32(M + 0x30, r < 2 ? 0 : r == 2 ? fbits(1.0f) : fbits(m_coord()));
    m_coords(M + 0x34, 6);
    m_coords(M + 0x7C, 12);
    m_coords(0x8024AD3Cu, 12);
    wr8(0x80276BD0u, rn(3) ? rn(256) : 0xFF);
    for (int k = 0; k < 3; k++) {
        S[k] = m_alloc(0x100);
        ds_shape_tbl(S[k]);
    }
    for (uint32_t b = 0; b < 4; b++) {
        uint32_t F = m_alloc(0x10), T = m_alloc(0x10);
        for (uint32_t g = 0; g < 2; g++) {
            r = rn(10);
            if (r < 2) wr32(F + 4 * g, 0);
            else if (r == 2) wr32(F + 4 * g, 0xFFFFFFFCu);
            else {
                uint32_t E = m_alloc(0x10);
                wr32(F + 4 * g, E);
                wr32(E + 4, rn(4) ? S[rn(3)] : 0);
                wr32(E + 8, rn(4) ? S[rn(3)] : 0);
            }
            if (rn(5) == 0) wr32(T + 4 * g, 0);
            else {
                uint32_t TG = m_alloc(0x40), n = 1 + rn(3);
                wr32(T + 4 * g, TG);
                wr32(TG + 0x0, n);
                wr32(TG + 0x4, fmts[rn(14)]);
                wr32(TG + 0x8, rn(3));
                wr32(TG + 0xC, rn(0x400));
                wr32(TG + 0x10, rn(0x400));
                for (uint32_t k = 0; k < n + 2; k++) wr32(TG + 0x18 + 4 * k, rn(4) ? 0x80DA0000u + rn(0x1000) * 4 : 0);
            }
        }
        wr32(0x8024A970u + 4 * b, rn(4) ? F : 0);
        wr32(0x8024A870u + 4 * b, T);
    }
    for (uint32_t i = 0; i < 16; i++) {
        uint32_t n = rn(4) ? 1 + rn(5) : 0, P[5], half = 0;
        for (uint32_t k = 0; k < n; k++) P[k] = m_alloc(0xA0);
        for (uint32_t k = 0; k < n; k++) {
            uint32_t G = m_alloc(0x80), A = m_alloc(0x80);
            uint32_t kd = rbits(0xDFFC06FCu, 2);
            /* luces (0x80000000) con 0x80: setupChanReg deja el alfa del material con lo que haya en la pila del asm
             * (sp+0x1B; el C pone 0) y sale en GXSetChanMatColor y lbl_80277860: aquí no se combinan */
            if (kd & 0x80000000u) kd &= ~0x80u;
            ds_ptcl(P[k], G, A, kd);
            wr32(P[k] + 0x0, k + 1 < n ? P[k + 1] : 0);
            if (!half && !(rd32(P[k] + 0x4) & 8)) half = P[k];
        }
        wr32(0x8024AD70u + 4 * i, n ? P[0] : 0);
        wr32(0x8024ADB0u + 4 * i, rn(2));
        wr32(0x8024ADF0u + 4 * i, rn(4) ? half : n ? P[rn(n)] : 0);
    }
    wr32(0x80277848u, rn(4) ? m_alloc(0x40) : 0);
    role_val[R_DMASK] = rn(4) ? 0xFFFFu : rn(0x10000) | (rn(8) == 0 ? 0xFFFF0000u : 0);
    role_val[R_DMODE] = (uint32_t)modes[rn(9)];
}

/* ---- RKO (09/10/26 20:13) — T5.57: modo anim (arnés privado de T5.54, build/t554/hsd): CObj/LObj/DObj/JObjForeachAnim y
 * HSD_ForeachAnim. Sin principal.
 *   - Árbol de JObj (hasta 3 niveles) con DObj → MObj → TObj y PObj, RObj, WObj, CObj y LObj, cada uno con su AObj (NULL
 *     1/3; si no, un bloque de 0x20 B). Flags del JObj con 0x4000 y 0x20 (1/4 cada uno) y 0x1000 (1/5).
 *   - Papeles: el objeto de cada tipo (ajobj, adobj, acobj, alobj; NULL 1/20), el del tipo del caso (aobj_t, según
 *     atype: 2, 3, 5-12 casi siempre, a veces 0, 1, 4 o 13), el argumento aarg (4 B: float o puntero), acbt 0-13, amask
 *     (cada bit de 0xFFF con 2/3 y alguno alto, o 0xFFFF 1/4) y acb, el callback cb4 ---- */
static uint32_t a_aobj(void) { return rn(3) == 0 ? 0 : m_alloc(0x20); }
static uint32_t a_robjs(int n) {
    uint32_t head = 0, prev = 0;
    for (int i = 0; i < n; i++) {
        uint32_t r = m_alloc(0x20);
        wr32(r + 0x0, 0);
        wr32(r + 0x18, a_aobj());
        if (prev) wr32(prev + 0x0, r); else head = r;
        prev = r;
    }
    return head;
}
static uint32_t a_wobj(void) {
    if (rn(5) == 0) return 0;
    uint32_t w = m_alloc(0x40);
    wr32(w + 0x18, a_aobj());
    wr32(w + 0x1C, a_robjs((int)rn(4)));
    return w;
}
static uint32_t a_tobjs(int n) {
    uint32_t head = 0, prev = 0;
    for (int i = 0; i < n; i++) {
        uint32_t t = m_alloc(0x70);
        wr32(t + 0x8, 0);
        wr32(t + 0x64, a_aobj());
        if (prev) wr32(prev + 0x8, t); else head = t;
        prev = t;
    }
    return head;
}
static uint32_t a_mobj(void) {
    uint32_t m = m_alloc(0x40);
    wr32(m + 0x14, a_aobj());
    wr32(m + 0x8, a_tobjs((int)rn(4)));
    return m;
}
static uint32_t a_pobjs(int n) {
    uint32_t head = 0, prev = 0;
    for (int i = 0; i < n; i++) {
        uint32_t q = m_alloc(0x20);
        wr32(q + 0x4, 0);
        wr32(q + 0x18, a_aobj());
        if (prev) wr32(prev + 0x4, q); else head = q;
        prev = q;
    }
    return head;
}
static uint32_t a_dobjs(int n) {
    uint32_t head = 0, prev = 0;
    for (int i = 0; i < n; i++) {
        uint32_t d = m_alloc(0x20);
        wr32(d + 0x4, 0);
        wr32(d + 0x8, rn(4) == 0 ? 0 : a_mobj());
        wr32(d + 0xC, a_pobjs((int)rn(4)));
        wr32(d + 0x10, a_aobj());
        if (prev) wr32(prev + 0x4, d); else head = d;
        prev = d;
    }
    return head;
}
static uint32_t a_jobj(int depth) {
    uint32_t j = m_alloc(0x88);
    uint32_t fl = rd32(j + 0x14) & ~0x5020u;
    if (rn(4) == 0) fl |= 0x4000;
    if (rn(4) == 0) fl |= 0x20;
    if (rn(5) == 0) fl |= 0x1000;
    wr32(j + 0x14, fl);
    wr32(j + 0x8, 0);
    wr32(j + 0x18, rn(4) == 0 ? 0 : a_dobjs(1 + (int)rn(3)));
    wr32(j + 0x7C, a_aobj());
    wr32(j + 0x80, a_robjs((int)rn(3)));
    uint32_t head = 0, prev = 0;
    int nc = depth < 2 ? (int)rn(4) : 0;
    for (int i = 0; i < nc; i++) {
        uint32_t c = a_jobj(depth + 1);
        if (prev) wr32(prev + 0x8, c); else head = c;
        prev = c;
    }
    wr32(j + 0x10, head);
    return j;
}
static void world_anim(void) {
    role_val[R_ACB] = cb_addr[CB_4];
    role_val[R_AJOBJ] = rn(20) == 0 ? 0 : a_jobj(0);
    role_val[R_ADOBJ] = rn(20) == 0 ? 0 : a_dobjs(1 + (int)rn(3));
    uint32_t c = m_alloc(0x90);
    wr32(c + 0x84, a_aobj());
    wr32(c + 0x24, a_wobj());
    wr32(c + 0x28, a_wobj());
    role_val[R_ACOBJ] = rn(20) == 0 ? 0 : c;
    uint32_t lh = 0, lp = 0;
    for (int i = 0, n = 1 + (int)rn(3); i < n; i++) {
        uint32_t l = m_alloc(0x60);
        wr32(l + 0xC, 0);
        wr32(l + 0x48, a_aobj());
        wr32(l + 0x18, a_wobj());
        wr32(l + 0x1C, a_wobj());
        if (lp) wr32(lp + 0xC, l); else lh = l;
        lp = l;
    }
    role_val[R_ALOBJ] = rn(20) == 0 ? 0 : lh;
    static const uint32_t types[] = {2, 3, 5, 6, 7, 8, 9, 10, 11, 12, 2, 3, 5, 6, 7, 8, 9, 10, 11, 12, 0, 1, 4, 13};
    uint32_t ty = types[rn(24)];
    uint32_t o = 0;
    switch (ty) {
    case 2: o = c; break;
    case 3: o = role_val[R_ADOBJ]; break;
    case 5: o = m_alloc(0x20); wr32(o + 0x1C, a_aobj()); break;
    case 6: o = role_val[R_AJOBJ]; break;
    case 7: o = lh; break;
    case 8: o = a_mobj(); break;
    case 9: o = a_pobjs(1 + (int)rn(3)); break;
    case 10: o = a_robjs(1 + (int)rn(3)); break;
    case 11: o = a_tobjs(1 + (int)rn(3)); break;
    case 12: o = a_wobj(); break;
    default: o = m_alloc(0x20); break;
    }
    role_val[R_AOBJ] = rn(20) == 0 ? 0 : o;
    role_val[R_ATYPE] = ty;
    uint32_t a = m_alloc(0x10);
    wr32(a, rn(2) ? fbits(m_float(1)) : (rn(4) ? m_alloc(0x10) : rd32(a)));
    role_val[R_AARG] = a;
    role_val[R_ACBT] = rn(14);
    role_val[R_AMASK] = rn(4) == 0 ? 0xFFFFu : (~rbits(0xFFFu, 3) & 0xFFFu) | (rbits(0xFFFFF000u, 8));
}

/* ==== RKO (16/11/26 14:51) — T8.5 (A): modo card — la capa baja de la tarjeta del juego (memory_card.c, code_80088390.c, code_8008eba0.c) ====
 * Mundo por caso (todo con la zona y el azar del caso; los campos que no se nombran conservan las palabras aleatorias):
 *   - lbl_8020CD78 (estado de la operación): +0 banderas, +0x20 nombre del fichero («NARUTO4_DATA_sys» o, con --version SG4JDA,
 *     «SNARUTO4_DATA_sys»; 1/8 otro) y +0x41 su longitud, +0x43 canal, +0x44 banderas, +0x90 = lbl_80224B58, +0x98 búfer de cabecera de
 *     0x2000 (NULL 1/8), +0x9C 0x2000 (3/4), +0xA0 0x166C, +0xA4 bloque de 0x6C (NULL 1/4), +0xB0 2, +0xB4 n (0-2) con sus búferes +0xC0
 *     (n B), +0xC4 (n × 0x6C) y +0xCC (n × +0xC8 = 0x4000, cada uno con la suma propia buena en +0x3FFC la mitad de las veces), +0xB8/+0xBC,
 *     +0xD0 1-2.
 *   - lbl_8022C1E8: 2 CARDStat coherentes (nombre, gameName G4NJ/SG4J/G3NJ/otro, company DA 3/4, formatos, iconAddr, offsets);
 *     lbl_8022C1C0: 2 CARDFileInfo (canal, fileNo 0-126, offset, length 0x4000, iBlock).
 *   - las .sbss por canal de memory_card.c: lbl_80277160 estado 0-0x18, 168 transferidos, 170 fileNo (-1 1/4), 178 codificación,
 *     17C área de trabajo = 0x8022C2C0 + canal·0xA000 (0 1/8), 184 tamaño de sector 0x2000 (7/8), 18C tamaño de la tarjeta,
 *     190 banderas (0x1 0x2 0x4 0x8 0x10, cada una 1/2), 198 sin tocar.
 *   - ranuras de TPL lbl_8020C448 (TPL ya reubicado 3/4, con 1-4 entradas de textura/paleta) y sus banderas lbl_8020C438 (bit 0 1/2).
 *   - cabecera lbl_8020BE90: +0x140 iconos 0-9 (-1 1/16), +0x144 velocidades y el 0x10000 (0 1/4), +0x148/+0x14C banner y paleta,
 *     +0x150 los 8 iconos y +0x170 su paleta (cada uno NULL a veces), todos dentro de un bloque de 0x2400 B. lbl_8020C004: el del DOL
 *     (1 icono) 3/4; si no, otra cuenta 0-9.
 *   - El área de trabajo (0x8022C2C0) y la partida (lbl_80224B58) se quedan con el relleno aleatorio de .bss: las funciones de este
 *     tramo solo pasan su dirección a los stubs.
 * Papeles: cchan (0/1), cop, chdr (lbl_8020BE90 la mitad, si no otra en la zona), cstat, cfi, cbuf (alineado a 32 salvo 1/8), ctpl,
 * cdesc. Resultados (card_ret): cada stub CARD* devuelve en cada llamada el siguiente valor del guion de su función en el caso (agotado,
 * repite el último). Guion por defecto (de la semilla del caso y del stub, sin gastar azar): CARDGetResultCode = BUSY ×0-3 + final; los
 * demás CARD* que devuelven un código = BUSY ×1-2 (1/4) + final; final = READY 1/3 o uno de WRONGDEVICE … FATAL_ERROR, o 1; CARDProbe =
 * 1 (3/4) o 0 («ready=K»: READY 1/K en vez de 1/3). CARDGetXferredBytes y CARDInit, como siempre. --mode-opt 'res.NOMBRE=v,v*N,…|…' fija el guion de NOMBRE (alternativas
 * por caso, cs % n; valores con nombre o número), «nores» quita los guiones y «noout» la salida. Salida (card_out, con READY, igual en
 * los dos lados y solo fuera de la pila): CARDGetStatus (CARDStat), CARDOpen/CARDCreateAsync (CARDFileInfo), CARDGetSectorSize,
 * CARDGetSize, CARDGetWorkArea (codificación), CARDGetSerialNo y CARDFreeBlocks. */
#define CARD_OP 0x8020CD78u
#define CARD_STAT 0x8022C1E8u
#define CARD_FI 0x8022C1C0u
#define CARD_HDR 0x8020BE90u
#define CARD_DESC 0x8020C004u
static const struct {
    const char* n;
    int32_t v;
} card_codes[] = {{"READY", 0}, {"BUSY", -1}, {"WRONGDEVICE", -2}, {"NOCARD", -3}, {"NOFILE", -4}, {"IOERROR", -5}, {"BROKEN", -6},
                  {"EXIST", -7}, {"NOENT", -8}, {"INSSPACE", -9}, {"NOPERM", -10}, {"LIMIT", -11}, {"NAMETOOLONG", -12},
                  {"ENCODING", -13}, {"CANCELED", -14}, {"FATAL_ERROR", -128}, {"FATAL", -128}};
static const int32_t card_fin[] = {-2, -3, -4, -5, -6, -7, -8, -9, -10, -11, -12, -13, -14, -128, 1};
static int card_nores, card_noout, card_ready = 3;   /* ready=K: el final es READY 1/K */
static int* card_kind;    /* por stub: 0 nada, 1 código, 2 CARDGetResultCode, 3 CARDProbe */
static int* card_k;       /* llamadas de cada stub en este lado del caso */
static int*** card_alt;   /* guion explícito: card_alt[idx][a] = valores (el [0] es la longitud) */
static int* card_nalt;
static uint64_t card_h(uint64_t a, uint64_t b) {
    uint64_t x = a ^ (b * 0x9E3779B97F4A7C15ull);
    x ^= x >> 31;
    x *= 0xBF58476D1CE4E5B9ull;
    x ^= x >> 29;
    x *= 0x94D049BB133111EBull;
    x ^= x >> 32;
    return x;
}
static int32_t card_code(const char* t, int n) {
    for (size_t i = 0; i < sizeof card_codes / sizeof card_codes[0]; i++)
        if ((int)strlen(card_codes[i].n) == n && !strncmp(card_codes[i].n, t, (size_t)n)) return card_codes[i].v;
    char b[32], *e;
    if (n <= 0 || n >= (int)sizeof b) goto mal;
    memcpy(b, t, (size_t)n);
    b[n] = 0;
    long v = strtol(b, &e, 0);
    if (*e) goto mal;
    return (int32_t)v;
mal:
    fprintf(stderr, "ppcdiff: modo card: valor «%.*s» no válido (READY, BUSY, NOCARD… o un número)\n", n, t);
    exit(2);
}
/* res.NOMBRE=GUION[|GUION…]: GUION = v[*N],v[*N],… */
static void card_parse(int idx, const char* g) {
    int na = 1;
    for (const char* q = g; *q; q++) na += *q == '|';
    card_nalt[idx] = na;
    card_alt[idx] = calloc((size_t)na, sizeof(int*));
    const char* q = g;
    for (int a = 0; a < na; a++) {
        const char* e = strchr(q, '|');
        int n = e ? (int)(e - q) : (int)strlen(q);
        int cap = 8, len = 0;
        int* v = malloc(sizeof(int) * (size_t)(cap + 1));
        for (int i = 0; i < n;) {
            int j = i;
            while (j < n && q[j] != ',' && q[j] != '*') j++;
            int32_t x = card_code(q + i, j - i);
            long rep = 1;
            if (j < n && q[j] == '*') {
                char b[16];
                int k = j + 1, m = 0;
                while (k < n && q[k] != ',' && m < 15) b[m++] = q[k++];
                b[m] = 0;
                rep = strtol(b, NULL, 10);
                if (rep < 1 || rep > 100000) {
                    fprintf(stderr, "ppcdiff: modo card: repetición «*%s» no válida\n", b);
                    exit(2);
                }
                j = k;
            }
            for (long r = 0; r < rep; r++) {
                if (len >= cap) v = realloc(v, sizeof(int) * (size_t)((cap *= 2) + 1));
                v[1 + len++] = x;
            }
            i = j < n ? j + 1 : j;
        }
        if (!len) {
            fprintf(stderr, "ppcdiff: modo card: guion vacío en «%s»\n", g);
            exit(2);
        }
        v[0] = len;
        card_alt[idx][a] = v;
        q = e ? e + 1 : q + n;
    }
}
static void card_setup(void) {
    card_kind = calloc((size_t)pd_ncallees + 1, sizeof(int));
    card_k = calloc((size_t)pd_ncallees + 1, sizeof(int));
    card_alt = calloc((size_t)pd_ncallees + 1, sizeof(int**));
    card_nalt = calloc((size_t)pd_ncallees + 1, sizeof(int));
    card_nores = mopt("nores") != NULL;
    card_noout = mopt("noout") != NULL;
    if (mopt("ready")) {
        card_ready = atoi(mopt("ready"));
        if (card_ready < 1 || card_ready > 1000) {
            fprintf(stderr, "ppcdiff: modo card: ready=%s no válido (1-1000: READY 1/K)\n", mopt("ready"));
            exit(2);
        }
    }
    for (int i = 0; i < pd_ncallees; i++) {
        const char* n = pd_callees[i].name;
        int ki = pd_callees[i].ret != PK_VOID && pd_callees[i].ret != PK_F32 && pd_callees[i].ret != PK_F64;
        if (!strcmp(n, "CARDGetResultCode")) card_kind[i] = 2;
        else if (!strcmp(n, "CARDProbe")) card_kind[i] = 3;
        else if (!strncmp(n, "CARD", 4) && ki && strcmp(n, "CARDGetXferredBytes")) card_kind[i] = 1;
    }
    for (int m = 0; m < nmopt; m++) {
        if (strncmp(mopt_k[m], "res.", 4)) {
            if (strcmp(mopt_k[m], "nores") && strcmp(mopt_k[m], "noout") && strcmp(mopt_k[m], "ready")) {
                fprintf(stderr, "ppcdiff: modo card: --mode-opt «%s» desconocida (res.NOMBRE=…, ready=K, nores, noout)\n", mopt_k[m]);
                exit(2);
            }
            continue;
        }
        int idx = -1;
        for (int i = 0; i < pd_ncallees; i++)
            if (!strcmp(pd_callees[i].name, mopt_k[m] + 4)) idx = i;
        if (idx < 0) {
            fprintf(stderr, "ppcdiff: modo card: «%s» no es un stub de esta función (¿falta --stub %s?)\n", mopt_k[m] + 4, mopt_k[m] + 4);
            exit(2);
        }
        card_parse(idx, mopt_v[m]);
    }
    printf("  modo card: guiones de resultados en");
    int any = 0;
    for (int i = 0; i < pd_ncallees; i++)
        if ((card_kind[i] || card_alt[i]) && !card_nores) printf("%s %s%s", any++ ? "," : "", pd_callees[i].name, card_alt[i] ? " (fijo)" : "");
    printf("%s%s\n", any ? "" : " ningún stub", card_noout ? "; sin salida de los stubs (noout)" : "");
    card_on = 1;
}
static void card_reset(void) {
    if (card_on) memset(card_k, 0, sizeof(int) * (size_t)pd_ncallees);
}
static uint64_t card_ret(int idx, uint64_t r) {
    int k = card_k[idx]++;
    int32_t v;
    if (card_nores) return r;
    if (card_alt[idx]) {
        const int* g = card_alt[idx][(uint32_t)cur_cs % (uint32_t)card_nalt[idx]];
        v = g[1 + (k < g[0] ? k : g[0] - 1)];
    } else if (card_kind[idx]) {
        uint64_t h = card_h(case_seed, 2u * (uint64_t)idx + 1);
        uint64_t x = h >> 8;
        int32_t fin = (x % (uint64_t)card_ready == 0) ? 0 : card_fin[(x / (uint64_t)card_ready) % (sizeof card_fin / sizeof card_fin[0])];
        int nb = card_kind[idx] == 2 ? (int)(h % 4) : ((h >> 2) % 4 == 0 ? 1 + (int)((h >> 4) % 2) : 0);
        if (card_kind[idx] == 3) v = (h >> 3) % 4 != 0;
        else v = k < nb ? -1 : fin;
    } else {
        return r;
    }
    return norm(pd_callees[idx].ret, (uint64_t)(uint32_t)v);
}
static uint64_t card_rs;
static uint32_t card_r(uint32_t n) {
    card_rs = card_h(card_rs, 0x51);
    return n ? (uint32_t)(card_rs % n) : (uint32_t)card_rs;
}
static void cw32(uint8_t* h, uint32_t v) { v = __builtin_bswap32(v); memcpy(h, &v, 4); }
static void cw16(uint8_t* h, uint32_t v) { uint16_t x = __builtin_bswap16((uint16_t)v); memcpy(h, &x, 2); }
/* destino de la salida del argumento i del stub (n bytes): en el asm, la dirección de consola (también la pila del intérprete); en el C,
 * la de consola si está en la ventana o, si es la pila del host (PD_HOSTPTR), el puntero tal cual del envoltorio. NULL: no se escribe */
static uint8_t* card_dst(const uint32_t* p, int np, void* const* raw, int i, uint32_t n) {
    if (i >= np) return NULL;
    uint32_t a = p[i];
    if (raw && a == PD_HOSTPTR) return raw[i];
    if (!a || a == PD_HOSTPTR || a == PD_HOSTDATA || !GMEM_IN_WINDOW(a) || !GMEM_IN_WINDOW(a + n - 1)) return NULL;
    if (raw && a >= STK_LO && a < STK_HI) return NULL;
    return (uint8_t*)gmem_host(a);
}
static const char* const card_names[] = {"NARUTO4_DATA_sys", "SNARUTO4_DATA_sys", "NARUTO4_DATA_", "G3_DATA"};
static const char* const card_games[] = {"G4NJ", "SG4J", "G3NJ", "GZLE"};
/* CARDStat de 0x6C B con el azar r (rn del caso o card_r de la salida) */
static void card_mk_stat(uint8_t* h, uint32_t (*r)(uint32_t)) {
    for (uint32_t o = 0; o < 0x6C; o += 4) cw32(h + o, r(0));
    uint32_t k = r(4);
    memset(h, 0, 0x20);
    if (k == 3) {
        uint32_t n = 1 + r(31);
        for (uint32_t i = 0; i < n; i++) h[i] = (uint8_t)('A' + r(26));
    } else {
        const char* nm = card_names[k == 2 ? 3 : (opt_sg4 ? 1 : k)];
        memcpy(h, nm, strlen(nm));
    }
    cw32(h + 0x20, r(2) ? 0x4000 : 0x2000 * r(8));
    memcpy(h + 0x28, card_games[r(4)], 4);
    if (r(4)) memcpy(h + 0x2C, "DA", 2);
    h[0x2E] = (uint8_t)r(8);
    cw32(h + 0x30, r(4) ? 0x1C0 : r(0x4000));
    cw16(h + 0x34, r(0x10000));
    cw16(h + 0x36, r(0x10000));
    cw32(h + 0x38, r(4) ? 0 : r(0x40));
}
static void card_mk_fi(uint8_t* h, uint32_t (*r)(uint32_t)) {
    cw32(h, r(2));
    cw32(h + 4, r(8) ? r(127) : 0xFFFFFFFFu);
    cw32(h + 8, r(4) ? 0 : 0x2000 * r(2));
    cw32(h + 0xC, r(4) ? 0x4000 : 0x2000 * r(8));
    cw16(h + 0x10, 5 + r(2043));
    cw16(h + 0x12, 0);
}
static uint32_t card_sum(uint32_t a, uint32_t n) {
    uint32_t s = 0;
    for (uint32_t i = 0; i < n; i++) s += *(uint8_t*)gmem_host(a + i);
    return s;
}
/* búfer de 2 bloques con la suma propia (de los bytes 0..0x3FFB en +0x3FFC) buena la mitad de las veces */
static void card_mk_save(uint32_t a) {
    if (rn(2)) wr32(a + 0x3FFC, card_sum(a, 0x3FFC));
}
static uint32_t card_blob;
static uint32_t card_bptr(void) { return card_blob + 4 * rn(0x100); }
static uint32_t card_mk_tpl(void) {
    uint32_t a = m_alloc(0x20), n = 1 + rn(4), t = m_alloc(8 * n);
    wr32(a, 0x0020AF30u);
    wr32(a + 4, n);
    wr32(a + 8, rn(16) ? t : 0);
    for (uint32_t i = 0; i < n; i++) {
        uint32_t tx = m_alloc(0x40), pl = m_alloc(0x20);
        wr32(tx + 8, card_bptr());
        wr32(pl + 8, card_bptr());
        wr32(t + 8 * i, rn(16) ? tx : 0);
        wr32(t + 8 * i + 4, rn(3) ? pl : 0);
    }
    return a;
}
static void card_mk_hdr(uint32_t a) {
    wr32(a + 0x140, rn(16) ? rn(10) : 0xFFFFFFFFu);
    wr32(a + 0x144, rn(4) ? (rbits(0xFFFFu, 2) | (rn(2) ? 0x10000u : 0)) : 0);
    wr32(a + 0x148, rn(4) ? card_bptr() : 0);
    wr32(a + 0x14C, rn(3) ? card_bptr() : 0);
    for (uint32_t o = 0x150; o < 0x170; o += 4) wr32(a + o, card_bptr());
    wr32(a + 0x170, rn(3) ? card_bptr() : 0);
}
static void card_mk_desc(uint32_t a) {
    wr16(a, rn(2));
    wr8(a + 3, rn(4) ? 1 + rn(8) : rn(10));
    for (uint32_t i = 4; i < 12; i++) wr8(a + i, rn(256));
}
static uint32_t card_rn(uint32_t n) { return n ? rn(n) : (uint32_t)rnd(); }
static void world_card(void) {
    card_blob = m_alloc(0x2400);
    /* estado de la operación */
    uint32_t op = CARD_OP, n = rn(3);
    wr32(op, rbits(0xFFFFFFFFu, 4));
    zero(op + 0x20, 0x21);
    {
        const char* nm = opt_sg4 ? "SNARUTO4_DATA_sys" : "NARUTO4_DATA_sys";
        uint32_t len = (uint32_t)strlen(nm);
        if (rn(8) == 0) {
            len = 1 + rn(31);
            for (uint32_t i = 0; i < len; i++) wr8(op + 0x20 + i, 'a' + rn(26));
        } else {
            memcpy(gmem_host(op + 0x20), nm, len);
        }
        wr8(op + 0x41, len);
    }
    wr8(op + 0x43, rn(2));
    wr8(op + 0x44, rbits(0xFFu, 2));
    wr32(op + 0x90, 0x80224B58u);
    wr32(op + 0x98, rn(8) ? m_alloc(0x2000) : 0);
    wr32(op + 0x9C, rn(4) ? 0x2000 : rn(0x4000));
    wr32(op + 0xA0, 0x166C);
    wr32(op + 0xA4, rn(4) ? m_alloc(0x6C) : 0);
    wr16(op + 0xB0, 2);
    wr8(op + 0xB4, n);
    wr32(op + 0xB8, rn(4) ? 0x2000 : rn(0x4000));
    wr32(op + 0xC8, 0x4000);
    if (n) {
        uint32_t b = m_alloc(n * 0x4000 + 0x20);
        b = (b + 0x1F) & ~0x1Fu;
        wr32(op + 0xC0, m_alloc(n));
        wr32(op + 0xC4, m_alloc(n * 0x6C));
        wr32(op + 0xCC, b);
        for (uint32_t i = 0; i < n; i++) card_mk_save(b + i * 0x4000);
    } else {
        wr32(op + 0xC0, 0);
        wr32(op + 0xC4, 0);
        wr32(op + 0xCC, 0);
    }
    wr16(op + 0xD0, 1 + rn(2));
    /* por canal */
    for (uint32_t ch = 0; ch < 2; ch++) {
        card_mk_stat(HP(uint8_t, CARD_STAT + ch * 0x6C), card_rn);
        card_mk_fi(HP(uint8_t, CARD_FI + ch * 0x14), card_rn);
        wr32(0x80277160u + 4 * ch, rn(0x19));
        wr32(0x80277168u + 4 * ch, rn(4) ? 0x2000 * rn(4) : (uint32_t)rnd());
        wr32(0x80277170u + 4 * ch, rn(4) ? rn(127) : 0xFFFFFFFFu);
        wr16(0x80277178u + 2 * ch, rn(4) ? rn(2) : 0xFFFF);
        wr32(0x8027717Cu + 4 * ch, rn(8) ? 0x8022C2C0u + ch * 0xA000 : 0);
        wr32(0x80277184u + 4 * ch, rn(8) ? 0x2000 : 0x4000);
        wr16(0x8027718Cu + 2 * ch, 4u << rn(6));
        wr32(0x80277190u + 4 * ch, rbits(0x1Fu, 2));
    }
    /* ranuras de TPL y cabecera */
    for (uint32_t i = 0; i < 4; i++) {
        wr32(0x8020C448u + 4 * i, rn(4) ? card_mk_tpl() : 0);
        wr32(0x8020C438u + 4 * i, rn(2) | rbits(0xFFFFFFFEu, 16));
    }
    card_mk_hdr(CARD_HDR);
    if (rn(4) == 0) card_mk_desc(CARD_DESC);
    /* papeles */
    role_val[R_CCHAN] = rn(2);
    role_val[R_COP] = op;
    if (rn(2)) {
        role_val[R_CHDR] = CARD_HDR;
    } else {
        uint32_t h = m_alloc(0x180);
        card_mk_hdr(h);
        role_val[R_CHDR] = h;
    }
    role_val[R_CSTAT] = m_alloc(0x6C);
    card_mk_stat(HP(uint8_t, role_val[R_CSTAT]), card_rn);
    role_val[R_CFI] = m_alloc(0x14);
    card_mk_fi(HP(uint8_t, role_val[R_CFI]), card_rn);
    {
        uint32_t b = (m_alloc(0x4040) + 0x1F) & ~0x1Fu;
        card_mk_save(b);
        role_val[R_CBUF] = rn(8) ? b : b + 4 * (1 + rn(7));
    }
    role_val[R_CTPL] = card_mk_tpl();
    role_val[R_CDESC] = m_alloc(0x10);
    card_mk_desc(role_val[R_CDESC]);
}
/* salida de un stub CARD* con READY (igual en los dos lados: el azar sale de la semilla del caso, del stub y de su llamada; también en
 * la pila: la del intérprete en el asm y la del host en el C, con el puntero tal cual del envoltorio) */
static void card_out(int idx, uint64_t r, const uint32_t* p, int np, void* const* raw) {
    const char* n = pd_callees[idx].name;
    uint8_t* d;
    if (card_noout || (int32_t)(uint32_t)r != 0 || strncmp(n, "CARD", 4)) return;
    card_rs = card_h(case_seed ^ 0xCA4Dull, 1000u * (uint64_t)idx + (uint64_t)(card_k[idx] - 1));
    if (!strcmp(n, "CARDGetStatus")) {
        if ((d = card_dst(p, np, raw, 2, 0x6C))) card_mk_stat(d, card_r);
    } else if (!strcmp(n, "CARDOpen") || !strcmp(n, "CARDCreateAsync")) {
        if ((d = card_dst(p, np, raw, !strcmp(n, "CARDOpen") ? 2 : 3, 0x14))) card_mk_fi(d, card_r);
    } else if (!strcmp(n, "CARDGetSectorSize")) {
        if ((d = card_dst(p, np, raw, 1, 4))) cw32(d, card_r(8) ? 0x2000 : 0x4000);
    } else if (!strcmp(n, "CARDGetSize")) {
        if ((d = card_dst(p, np, raw, 1, 2))) cw16(d, 4u << card_r(6));
    } else if (!strcmp(n, "CARDGetWorkArea")) {
        if ((d = card_dst(p, np, raw, 1, 2))) cw16(d, card_r(4) ? 1 : 0);
    } else if (!strcmp(n, "CARDGetSerialNo")) {
        if ((d = card_dst(p, np, raw, 1, 8))) {
            cw32(d, card_r(0));
            cw32(d + 4, card_r(0));
        }
    } else if (!strcmp(n, "CARDFreeBlocks")) {
        uint32_t b = 0x2000 * card_r(2044), f = card_r(128);
        if ((d = card_dst(p, np, raw, 1, 4))) cw32(d, b);
        if ((d = card_dst(p, np, raw, 2, 4))) cw32(d, f);
    }
}

/* ==== RKO (18/11/26 20:31) — T8.9 (A): modo musyx — los datos y los grupos de MusyX (synthdata.c, s_data.c del DOL) ====
 * El mundo de cada caso (sobre las palabras aleatorias de make_generic):
 *   - BANCOS REALES de la ISO (tools/ppcdiff.py los saca del .fpk al directorio de la ejecución, --mode-opt mxdir=, nunca en el
 *     repositorio): por banco, su .pro (cadena de GROUP_DATA), .poo (POOL_DATA y MEM_DATA), .sdi (SDIR_DATA hasta 0xFFFF) y .sam
 *     (hasta 16 KB: nadie lo lee aquí), copiados a la zona de los modos en cada caso (las funciones los escriben: ref_cnt, addr,
 *     vGroup). La mitad de los casos, además, un CLON de un banco (otro .sdi con los mismos id de muestra: referencias compartidas).
 *   - GRUPOS CARGADOS: cada grupo de cada banco se apila con prob. 1/2 (a veces dos veces), en orden aleatorio, con la semántica
 *     de sndPushGroup de libs/musyx 2.0.3 escrita aquí (InsertData, dataInsert*, dataInsertSDir, dataAddSampleReference sin subir
 *     muestras): así quedan coherentes dataSmpSDirs/Num/Current, dataCurveTab, dataKeymapTab, dataLayerTab, dataMacMainTab/
 *     dataMacSubTabmem/dataMacTotal, dataFXGroups (con vGroup = 31) y la pila de grupos (gsDefault: sp y gs[]; aramInfo).
 *   - RUIDO: con prob. 1/K por tabla (--mode-opt lleno=K, 4 por defecto) la tabla se llena hasta su tope o uno menos (256, 2048,
 *     2048 macros, 128 directorios, 128 grupos de efectos, pila de 128) con id aleatorios únicos y ordenados; algunas cuentas de
 *     referencias a 2-3; 1/8 de los casos con gsCurrent en otra GSTACK_INST de la zona; sndActive = 0 en 1/8.
 * Papeles (por el nombre del parámetro, los de libs/musyx): mxid (cid, sid, mid, fid, id: un id de la tabla que toca la función,
 * por su nombre; en InsertData, de la del tipo), mxgid (gid), mxdata, mxnum (size, fxNum), mxprj/mxsdir/mxpool/mxsam (prj_data,
 * sdir, pool o data, samples o smp_data: los cuatro del MISMO banco), mxfx, mxaram, mxsmp (newsmp), mxout (n), mxtype (dataType),
 * mxrem (remove), mxbase/mxlen (smpBase/aramBase, smpLength/aramSize), mxent (p1, p2).
 * Stubs (igual en los dos lados, sin gastar azar): sndBSearch hace la búsqueda binaria de snd_service.c con la clave del
 * comparador que recibe (maccmp/curvecmp/layercmp: el u16 de +4; smpcmp/fxcmp: el de +0; otro: el retorno de siempre);
 * hwTransAddr devuelve su argumento. --mode-opt nobsearch / notrans los apagan. El modo fija además gos_sonido_fijar(1) y
 * gos_musyx_fijar(1) (os/sonido.h): las entradas de la API (sndPushGroup…) toman el C del port y no su shim. */
#define MX_KEYMAP 0x8025EF38u    /* DATA_TAB[256] */
#define MX_LAYER 0x8025F738u     /* LAYER_TAB[256] */
#define MX_CURVE 0x80260338u     /* DATA_TAB[2048] */
#define MX_SDIRS 0x80264338u     /* SDIR_TAB[128] */
#define MX_FXG 0x80264938u       /* FX_GROUP[128] */
#define MX_MACMAIN 0x80264F38u   /* MAC_MAINTAB[512] */
#define MX_MACSUB 0x80265738u    /* MAC_SUBTAB[2048] */
#define MX_FXGNUM 0x80277B78u
#define MX_MACTOTAL 0x80277B7Au
#define MX_LAYERNUM 0x80277B7Cu
#define MX_KEYMAPNUM 0x80277B7Eu
#define MX_CURVENUM 0x80277B80u
#define MX_SDIRCUR 0x80277B84u
#define MX_SDIRNUM 0x80277B88u
#define MX_GSDEF 0x8026B2A0u     /* GSTACK_INST (0x618): +0 next, +4 id, +8 sp, +0xC gs[128] (0xC), +0x60C aramInfo */
#define MX_GSNEXT 0x80277BC8u
#define MX_GSCUR 0x80277BCCu
#define MX_GSROOT 0x80277BD0u
#define MX_ACTIVE 0x80277AE8u
#define MX_DSPVOICE 0x80277C10u  /* DSPvoice* dspVoice (hw_dspctrl.c): 64 voces de 0xF8 B */
#define MX_ARAMQLO 0x80273FA8u   /* aramQueueLo/Hi (hw_aramdma.c, 0x284 B): +0x281 valid */
#define MX_ARAMQHI 0x8027422Cu
#define MX_CMP_MAC 0x801E9820u
#define MX_CMP_SMP 0x801E98BCu
#define MX_CMP_CURVE 0x801E99FCu
#define MX_CMP_LAYER 0x801E9AC4u
#define MX_CMP_FX 0x801E9B50u
#define MX_MAXB 8
static int mx_lleno = 4, mx_nobs, mx_notrans;
static int mx_vol;   /* T8.10 (R): --mode-opt mxvol */
static int mx_idx_bs = -1, mx_idx_trans = -1;
static int mx_idx_mac = -1, mx_idx_chdef = -1;   /* T8.11 (A): dataGetMacro, inpGetChannelDefaults */
static uint32_t mx_chdef;   /* T8.11 (A): 64 CHANNEL_DEFAULTS empaquetadas (9 B) del caso */
/* RKO (19/11/26 07:25) — T8.12 (A): las 24 órdenes de T8.12 (bloque A de synthmacros.c): su mundo (mx_macros12) y sus stubs con resultado
 * real, SOLO con ellas como función bajo prueba (mx_a12): no mueve el azar ni los stubs de las demás */
static int mx_a12;
static int mx_b12;   /* RKO (19/11/26 07:28) — T8.12 (B): la función bajo prueba es una de las 15 de B (mx_adsr) */
static int mx_idx_exc = -1, mx_idx_vgi = -1, mx_idx_gmc = -1;   /* inpGetExCtrl, vidGetInternalId, inpGetMidiCtrl */
static uint32_t mx_a12_n;   /* voiceNum del caso */
/* RKO (19/11/26 10:08) — T8.13 (A): el mundo de la DSP (mx_dsp) se monta con las funciones de hw_dspctrl.c (mx_dsp_on); los stubs con
 * resultado real de salBuildCommandList (salCheckVolErrorAndResetDelta y sal_setup_dspvol simulados, adsrHandle/adsrSetup), solo con
 * ella (mx_a13): no mueven el azar ni los stubs de las demás */
static int mx_dsp_on, mx_a13;
static int mx_b13;   /* RKO (19/11/26 10:20) — T8.13 (B): 1 SortVoices, 2 salHandleAuxProcessing, 3 salSynthSendMessage (mx_b13_mundo) */
/* RKO (19/11/26 13:25) — T8.14 (B): la función bajo prueba es una de las 18 de B (seq_api, stream, synth_vsamples, synth_ac): mx_b14 =
 * 1 + su índice en mx_b14_fn; stubs con resultado real solo con ellas: hwGetPos(v) = mx_b14_pos[v & 63], hwGetVirtualSampleState(v) y
 * hwGetVirtualSampleID(v) de sus tablas, vidGetPublicId(id) = -1 1/4 (si no, id ^ 0x5A000000) */
static int mx_b14;
static int mx_idx_gpos = -1, mx_idx_vss = -1, mx_idx_vsid = -1, mx_idx_vpub = -1;
static uint32_t mx_b14_pos[64], mx_b14_vss[64], mx_b14_vsid[64];
/* RKO (19/11/26 13:49) — T8.14 (C): la función bajo prueba es una de las 18 de C (snd3d, reverb, reverb_fx, delay_fx): mx_c14 = 1 + su índice
 * en mx_c14_fn; stubs con resultado real solo con ellas: salMalloc (bloques seguidos de una arena del caso, contados en cada lado desde
 * mx_reset; 0 si no cabe o en la reserva mx_c14_fallo), synthFXStart (-1 1/4; si no, un vid del caso), sndFXCheck (el mismo vid 3/4,
 * si no -1) y synthCheckFXRealloc (0 o 1), por los argumentos y un contador (iguales en los dos lados) */
static int mx_c14;
static int mx_c14_imal = -1, mx_c14_ifx = -1, mx_c14_ichk = -1, mx_c14_irea = -1;
static uint32_t mx_c14_arena, mx_c14_asz, mx_c14_off, mx_c14_k, mx_c14_fallo, mx_c14_kfx;
/* RKO (19/11/26 13:37) — T8.14 (A): la función bajo prueba es una de las 17 de seq.c: mx_a14 = 1 + su índice en mx_a14_fn (mx_seq; sin stubs nuevos) */
static int mx_a14;
/* RKO (19/11/26 10:40) — T8.13 (B): 4 salInitDspCtrl: salMalloc/salMallocPhysical con resultado real (mx_stub): bloques seguidos de una
 * arena con basura (mx_b13_mundo), contados en cada lado desde mx_reset; la reserva n.º mx_b13_fallo devuelve 0 */
static int mx_idx_mal = -1, mx_idx_malp = -1;
static uint32_t mx_b13_arena, mx_b13_off, mx_b13_k, mx_b13_fallo;
#define MX_B13_ARENA 0x40000u   /* si no cabe (muchas voces), la reserva devuelve 0: la rama de fallo */
static int mx_idx_cve = -1, mx_idx_sdv = -1, mx_idx_ahd = -1, mx_idx_ast = -1, mx_idx_ssm = -1;
static uint32_t mx_kadsr;
typedef struct MxBank { uint8_t* f[4]; uint32_t n[4]; } MxBank;   /* pro, poo, sdi, sam */
static MxBank mx_bank[MX_MAXB];
static int mx_nbank;
typedef struct MxCopy { uint32_t a[4]; int src; } MxCopy;   /* direcciones de consola de la copia del caso */
static MxCopy mx_cp[MX_MAXB + 1];
static int mx_ncp;
static int mx_kind;   /* tabla de la función bajo prueba: 0 macro, 1 muestra, 2 keymap, 3 capa, 4 curva, 5 efecto, 6 canción, -1 otra */
static uint32_t mx_song_gid, mx_song_ids[8], mx_nsong;   /* el grupo de canción del banco sintético (RKO 18/11/26 20:50) */
static uint32_t rd16(uint32_t a) { return __builtin_bswap16(*(uint16_t*)gmem_host(a)); }
static uint32_t rd8(uint32_t a) { return *(uint8_t*)gmem_host(a); }
static uint32_t rd16be(const uint8_t* h) { return (uint32_t)h[0] << 8 | h[1]; }
static void wr16be(uint8_t* h, uint32_t v) { h[0] = (uint8_t)(v >> 8), h[1] = (uint8_t)v; }
static void wr32be(uint8_t* h, uint32_t v) { h[0] = (uint8_t)(v >> 24), h[1] = (uint8_t)(v >> 16), h[2] = (uint8_t)(v >> 8), h[3] = (uint8_t)v; }

void gos_sonido_fijar(int encendido);   /* port/src/os/sonido.c */
void gos_musyx_fijar(int c);
static uint8_t* mx_read(const char* path, uint32_t* n) {
    FILE* f = fopen(path, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t* b = malloc(sz > 0 ? (size_t)sz : 1);
    if (sz > 0 && fread(b, 1, (size_t)sz, f) != (size_t)sz) sz = 0;
    fclose(f);
    *n = (uint32_t)(sz > 0 ? sz : 0);
    return b;
}
static void mx_setup(void) {
    static const char* const ext[4] = {"pro", "poo", "sdi", "sam"};
    const char* d = mopt("mxdir");
    for (int m = 0; m < nmopt; m++) {
        const char* k = mopt_k[m];
        if (strcmp(k, "mxdir") && strcmp(k, "lleno") && strcmp(k, "nobsearch") && strcmp(k, "notrans") && strcmp(k, "mxvol")) {
            fprintf(stderr, "ppcdiff: modo musyx: --mode-opt «%s» desconocida (mxdir=, lleno=K, nobsearch, notrans)\n", k);
            exit(2);
        }
    }
    if (mopt("lleno")) {
        mx_lleno = atoi(mopt("lleno"));
        if (mx_lleno < 1 || mx_lleno > 1000) {
            fprintf(stderr, "ppcdiff: modo musyx: lleno=%s no válido (1-1000)\n", mopt("lleno"));
            exit(2);
        }
    }
    mx_nobs = mopt("nobsearch") != NULL;
    mx_vol = mopt("mxvol") != NULL;   /* T8.10 (R) */
    gos_sonido_fijar(1);   /* el C de MusyX del port (el sonido encendido, SCON4_SONIDO=1; os/sonido.h): solo en este modo */
    gos_musyx_fijar(1);
    mx_notrans = mopt("notrans") != NULL;
    for (int b = 0; d && b < MX_MAXB; b++) {
        char p[4096];
        int ok = 1;
        for (int e = 0; e < 4 && ok; e++) {
            snprintf(p, sizeof p, "%s/b%d.%s", d, b, ext[e]);
            mx_bank[b].f[e] = mx_read(p, &mx_bank[b].n[e]);
            ok = mx_bank[b].f[e] != NULL;
        }
        if (!ok) break;
        if (mx_bank[b].n[3] > 0x4000) mx_bank[b].n[3] = 0x4000;
        mx_nbank = b + 1;
    }
    for (int i = 0; i < pd_ncallees; i++) {
        if (!strcmp(pd_callees[i].name, "sndBSearch")) mx_idx_bs = i;
        if (!strcmp(pd_callees[i].name, "hwTransAddr")) mx_idx_trans = i;
        if (!strcmp(pd_callees[i].name, "salCalcVolume")) mx_idx_vol = i;
        if (!strcmp(pd_callees[i].name, "ARQPostRequest")) mx_idx_arq = i;
        if (!strcmp(pd_callees[i].name, "dataGetMacro")) mx_idx_mac = i;   /* T8.11 (A) */
        if (!strcmp(pd_callees[i].name, "inpGetChannelDefaults")) mx_idx_chdef = i;
        if (!strcmp(pd_callees[i].name, "inpGetExCtrl")) mx_idx_exc = i;   /* T8.12 (A) */
        if (!strcmp(pd_callees[i].name, "vidGetInternalId")) mx_idx_vgi = i;
        if (!strcmp(pd_callees[i].name, "inpGetMidiCtrl")) mx_idx_gmc = i;
    }
    {   /* T8.12 (A): mcmd*Select y las 8 de nombre fijo */
        static const char* const a12[] = {"mcmdPortamento", "varGet", "mcmdVarCalculation", "mcmdIfVarCompare", "mcmdSendMessage",
                                          "mcmdGetVID", "mcmdSetKeyGroup"};
        const char* t = pd_target.name;
        size_t lt = t ? strlen(t) : 0;
        if (t && !strncmp(t, "mcmd", 4) && lt > 10 && !strcmp(t + lt - 6, "Select")) mx_a12 = 1;
        for (size_t k = 0; t && k < sizeof a12 / sizeof a12[0]; k++)
            if (!strcmp(t, a12[k])) mx_a12 = 1;
    }
    {   /* RKO (19/11/26 07:28) — T8.12 (B): synth_adsr.c y snd_synthapi.c (mx_adsr, solo con ellas) */
        static const char* const b12[] = {"adsrConvertTimeCents", "salChangeADSRState", "adsrSetup", "adsrStartRelease", "adsrRelease",
                                          "adsrHandle", "adsrHandleLowPrecision", "sndFXCtrl", "sndFXKeyOff", "sndFXStartPara",
                                          "sndFXCheck", "sndVolume", "sndMasterVolume", "sndOutputMode", "sndSetAuxProcessingCallbacks"};
        for (size_t k = 0; pd_target.name && k < sizeof b12 / sizeof b12[0]; k++)
            if (!strcmp(pd_target.name, b12[k])) mx_b12 = 1;
    }
    {   /* RKO (19/11/26 10:08) — T8.13 (A): hw_dspctrl.c (mx_dsp; los stubs de mx_a13 solo con salBuildCommandList). Los nombres de
         * las locales del DOL llegan con o sin el sufijo de su dirección (gnames): se comparan por prefijo */
        static const char* const d13[] = {"salBuildCommandList", "salInitDspCtrl", "salInitHRTFBuffer", "salActivateStudio",
                                          "salCheckVolErrorAndResetDelta", "sal_setup_dspvol", "sal_update_hostplayinfo", "DoDepopFade",
                                          "HandleDepopVoice", "SortVoices", "salSynthSendMessage", "salActivateVoice",
                                          "salDeactivateVoice", "salHandleAuxProcessing"};
        for (size_t k = 0; pd_target.name && k < sizeof d13 / sizeof d13[0]; k++)
            if (!strncmp(pd_target.name, d13[k], strlen(d13[k]))) mx_dsp_on = 1;
        mx_a13 = pd_target.name && !strcmp(pd_target.name, "salBuildCommandList");
        if (pd_target.name) {   /* RKO (19/11/26 10:20) — T8.13 (B) */
            if (!strncmp(pd_target.name, "SortVoices", 10)) mx_b13 = 1;
            if (!strcmp(pd_target.name, "salHandleAuxProcessing")) mx_b13 = 2;
            if (!strcmp(pd_target.name, "salSynthSendMessage")) mx_b13 = 3;
            if (!strcmp(pd_target.name, "salInitDspCtrl")) mx_b13 = 4;   /* RKO (19/11/26 10:40) — T8.13 (B) */
            for (int i = 0; mx_b13 == 4 && i < pd_ncallees; i++) {
                if (!strcmp(pd_callees[i].name, "salMalloc")) mx_idx_mal = i;
                if (!strcmp(pd_callees[i].name, "salMallocPhysical")) mx_idx_malp = i;
            }
        }
        for (int i = 0; mx_a13 && i < pd_ncallees; i++) {
            const char* c = pd_callees[i].name;
            if (!strncmp(c, "salCheckVolErrorAndResetDelta", 29)) mx_idx_cve = i;
            if (!strncmp(c, "sal_setup_dspvol", 16)) mx_idx_sdv = i;
            if (!strcmp(c, "adsrHandle")) mx_idx_ahd = i;
            if (!strcmp(c, "adsrSetup")) mx_idx_ast = i;
            if (!strcmp(c, "salSynthSendMessage")) mx_idx_ssm = i;
        }
    }
    {   /* RKO (19/11/26 13:25) — T8.14 (B): seq_api.c, stream.c, synth_vsamples.c y synth_ac.c (mx_b14, solo con ellas) */
        static const char* const b14[] = {"sndSeqSpeed", "sndSeqContinue", "sndSeqMute", "sndSeqVolume", "seqGetMIDIPriority",
                                          "seqGetInstanceForVoice", "streamInit", "streamHandle", "streamCorrectLoops", "streamKill",
                                          "streamOutputModeChanged", "vsInit", "vsSampleStartNotify", "vsSampleEndNotify",
                                          "vsUpdateBuffer", "vsSampleUpdates", "sndPitchUpOne", "sndGetPitch"};
        for (size_t k = 0; pd_target.name && k < sizeof b14 / sizeof b14[0]; k++)
            if (!strcmp(pd_target.name, b14[k])) mx_b14 = 1 + (int)k;
        for (int i = 0; mx_b14 && i < pd_ncallees; i++) {
            const char* c = pd_callees[i].name;
            if (!strcmp(c, "hwGetPos")) mx_idx_gpos = i;
            if (!strcmp(c, "hwGetVirtualSampleState")) mx_idx_vss = i;
            if (!strcmp(c, "hwGetVirtualSampleID")) mx_idx_vsid = i;
            if (!strcmp(c, "vidGetPublicId")) mx_idx_vpub = i;
        }
    }
    {   /* RKO (19/11/26 13:49) — T8.14 (C): snd3d.c, reverb.c, reverb_fx.c y delay_fx.c (mx_c14, solo con ellas; CalcEmitter con o sin sufijo) */
        static const char* const c14[] = {"CalcEmitter", "s3dKillEmitterByFXID", "AddStartingEmitter", "StartContinousEmitters", "s3dHandle",
                                          "s3dInit", "ReverbHICreate", "ReverbHIModify", "DoCrossTalk", "HandleReverb", "ReverbHICallback",
                                          "sndAuxCallbackReverbHI", "sndAuxCallbackUpdateSettingsReverbHI", "sndAuxCallbackPrepareReverbHI",
                                          "sndAuxCallbackDelay", "sndAuxCallbackUpdateSettingsDelay", "sndAuxCallbackPrepareDelay",
                                          "sndAuxCallbackShutdownDelay"};
        for (size_t k = 0; pd_target.name && k < sizeof c14 / sizeof c14[0]; k++)
            if (!strcmp(pd_target.name, c14[k]) || (k == 0 && !strncmp(pd_target.name, "CalcEmitter", 11))) mx_c14 = 1 + (int)k;
        for (int i = 0; mx_c14 && i < pd_ncallees; i++) {
            const char* c = pd_callees[i].name;
            if (!strcmp(c, "salMalloc")) mx_c14_imal = i;
            if (!strcmp(c, "synthFXStart")) mx_c14_ifx = i;
            if (!strcmp(c, "sndFXCheck")) mx_c14_ichk = i;
            if (!strcmp(c, "synthCheckFXRealloc")) mx_c14_irea = i;
        }
    }
    {   /* RKO (19/11/26 13:37) — T8.14 (A): seq.c (mx_seq, solo con ellas; el orden importa: mx_seq mira mx_a14 == 2 y 14) */
        static const char* const a14[] = {"seqGetPrivateId", "seqStartPlay", "StartPause", "seqPause", "seqStop",
                                          "seqKillInstancesByGroupID", "seqSpeed", "seqContinue", "seqMute", "seqVolume", "seqCrossFade",
                                          "GenerateNextTrackEvent", "HandleEvent", "InitTrackEvents", "HandleTrackEvents", "seqHandle",
                                          "seqInit"};
        for (size_t k = 0; pd_target.name && k < sizeof a14 / sizeof a14[0]; k++)
            if (!strcmp(pd_target.name, a14[k])) mx_a14 = 1 + (int)k;
    }
    const char* t = pd_target.name;
    mx_kind = strstr(t, "Keymap") ? 2 : strstr(t, "Layer") ? 3 : strstr(t, "Curve") ? 4 : strstr(t, "Macro") ? 0
            : (strstr(t, "Sample") || strstr(t, "SDir")) ? 1 : strstr(t, "FX") ? 5 : (strstr(t, "Song") || strstr(t, "Seq")) ? 6 : -1;
    printf("  modo musyx: %d bancos de %s; tablas llenas 1/%d; stubs:%s%s%s%s%s\n", mx_nbank, d ? d : "(ninguno)", mx_lleno,
           mx_idx_bs >= 0 && !mx_nobs ? " sndBSearch (búsqueda real)" : "", mx_idx_trans >= 0 && !mx_notrans ? " hwTransAddr (identidad)" : "",
           mx_idx_vol >= 0 ? " salCalcVolume (escribe SAL_VOLINFO)" : "", mx_idx_arq >= 0 ? " ARQPostRequest (llama a su callback)" : "",
           (mx_idx_bs >= 0 && !mx_nobs) || (mx_idx_trans >= 0 && !mx_notrans) || mx_idx_vol >= 0 || mx_idx_arq >= 0 ? "" : " ninguno especial");
    mx_on = 1;
}
/* stubs con resultado real (los dos lados; a = argumentos enteros/punteros como direcciones de consola) */
static void mx_reset(void) {
    mx_kvol = 0, mx_kadsr = 0, mx_b13_off = 0, mx_b13_k = 0;   /* T8.13 (B): + arena de salInitDspCtrl */
    mx_c14_off = 0, mx_c14_k = 0, mx_c14_kfx = 0;               /* RKO (19/11/26 13:50) — T8.14 (C): arena y contador de mx_c14 */
}
static uint32_t mx_prog_de(uint32_t id);   /* T8.11 (A) */
static uint64_t mx_stub(int idx, uint64_t r, const uint32_t* a, int n, void* const* raw) {
    if (idx == mx_idx_mac && n >= 1) return mx_prog_de(a[0] & 0xFFFF);   /* T8.11 (A): dataGetMacro → un programa o NULL */
    if (mx_b14 && n >= 1) {   /* RKO (19/11/26 13:25) — T8.14 (B) */
        if (idx == mx_idx_gpos) return mx_b14_pos[a[0] & 63];
        if (idx == mx_idx_vss) return mx_b14_vss[a[0] & 63];
        if (idx == mx_idx_vsid) return mx_b14_vsid[a[0] & 63];
        if (idx == mx_idx_vpub) return ((a[0] >> 9) & 3) == 0 ? 0xFFFFFFFFu : a[0] ^ 0x5A000000u;
    }
    if (mx_c14 && n >= 1) {   /* RKO (19/11/26 13:50) — T8.14 (C) */
        if (idx == mx_c14_imal) {   /* salMalloc: la arena del caso (alineada a 32) */
            uint32_t sz = (a[0] + 31u) & ~31u, p = mx_c14_arena + mx_c14_off;
            if (!mx_c14_arena || mx_c14_k++ == mx_c14_fallo || a[0] > mx_c14_asz || sz > mx_c14_asz - mx_c14_off) return 0;
            mx_c14_off += sz;
            return p;
        }
        if (idx == mx_c14_ifx || idx == mx_c14_ichk || idx == mx_c14_irea) {
            uint64_t h = card_h(case_seed ^ 0xC14F5ull, (uint64_t)a[0] << 16 ^ (uint64_t)mx_c14_kfx++ ^ (uint64_t)idx << 48);
            if (idx == mx_c14_irea) return h & 1;
            if (h % 4 == 0) return 0xFFFFFFFFu;
            return idx == mx_c14_ichk ? a[0] : (uint32_t)(h >> 8) & 0x7FFFFFFFu;
        }
    }
    if (mx_b13 == 4 && (idx == mx_idx_mal || idx == mx_idx_malp) && n >= 1 && mx_b13_arena) {   /* RKO (19/11/26 10:40) — T8.13 (B) */
        uint32_t sz = (a[0] + 31u) & ~31u, p = mx_b13_arena + mx_b13_off;
        if (mx_b13_k++ == mx_b13_fallo || sz > MX_B13_ARENA - mx_b13_off) return 0;
        mx_b13_off += sz;
        return p;
    }
    if (mx_a13) {   /* RKO (19/11/26 10:08) — T8.13 (A): los de salBuildCommandList, iguales en los dos lados (también en la pila) */
        if (idx == mx_idx_cve && n >= 6) {   /* salCheckVolErrorAndResetDelta: el de libs/musyx (hw_dspctrl.c) sobre los punteros */
            uint8_t *vo = card_dst(a, n, raw, 0, 2), *de = card_dst(a, n, raw, 1, 2), *la = card_dst(a, n, raw, 2, 2);
            uint8_t* rf = card_dst(a, n, raw, 4, 10);
            uint32_t tv = a[3] & 0xFFFF, m = a[5] & 0xFFFF, lv;
            if (!de || !la) return r;
            lv = rd16be(la);
            if (tv != lv) {
                int32_t d = (int16_t)(uint16_t)((int32_t)(int16_t)tv - (int32_t)(int16_t)lv), x;
                if (d >= 32 && d < 160) {
                    x = d >> 5;
                    if (rf && x < 5) wr16be(rf + 2 * x, rd16be(rf + 2 * x) | m);
                    wr16be(de, 1);
                    wr16be(la, lv + ((uint32_t)x << 5));
                    return 1;
                }
                if (-32 >= d && -160 < d) {
                    x = -d >> 5;
                    if (rf && x < 5) wr16be(rf + 2 * x, rd16be(rf + 2 * x) | m);
                    wr16be(de, 0xFFFF);
                    wr16be(la, lv - ((uint32_t)x << 5));
                    return 1;
                }
                if (tv == 0 && d > -32) {
                    wr16be(la, 0);
                    if (vo) wr16be(vo, 0);
                }
            }
            wr16be(de, 0);
            return 0;
        }
        if (idx == mx_idx_sdv && n >= 3) {   /* sal_setup_dspvol: delta = (vol - last) / 160, last += delta * 160 (s16) */
            uint8_t *de = card_dst(a, n, raw, 0, 2), *la = card_dst(a, n, raw, 1, 2);
            int32_t dd;
            if (!de || !la) return r;
            dd = ((int32_t)(int16_t)(a[2] & 0xFFFF) - (int32_t)(int16_t)rd16be(la)) / 160;
            wr16be(de, (uint32_t)dd);
            wr16be(la, rd16be(la) + (uint32_t)((int32_t)(int16_t)(uint16_t)dd * 160));
            return r;
        }
        if (idx == mx_idx_ahd && n >= 3) {   /* adsrHandle(adsr, &start, &delta): las dos salidas (delta repetido a menudo) y fin 1/8 */
            static const uint32_t D[] = {0, 0, 1, 0xFFFF, 0x10, 0x8000};
            uint8_t *st = card_dst(a, n, raw, 1, 2), *de = card_dst(a, n, raw, 2, 2);
            card_rs = card_h(case_seed ^ 0xAD5ull, (uint64_t)mx_kadsr++);
            if (st) cw16(st, card_r(4) ? card_r(0x10000) : 0);
            if (de) cw16(de, D[card_r(6)]);
            return card_r(8) == 0;
        }
        if (idx == mx_idx_ssm && n >= 2 && (a[1] & 0xFFFFFFFFu) == 2) {   /* salSynthSendMessage(voz, VIRTUAL_SAMPLE_START): como el
                                                                          * callback de GNT4 (hwSetVirtualSampleLoopBuffer), loopBufferLength 3/4 */
            uint8_t* d = card_dst(a, n, raw, 0, 0xF8);
            card_rs = card_h(case_seed ^ 0xAD7ull, (uint64_t)mx_kadsr++);
            if (d && card_r(4)) cw32(d + 0x98, 1 + card_r(0x1000));
            return card_r(0);
        }
        if (idx == mx_idx_ast && n >= 1) {   /* adsrSetup: falla 1/8 */
            card_rs = card_h(case_seed ^ 0xAD6ull, (uint64_t)mx_kadsr++);
            return card_r(8) == 0;
        }
    }
    if (mx_a12) {   /* T8.12 (A): por los argumentos y la semilla del caso (igual en los dos lados y en cada llamada) */
        if (idx == mx_idx_exc && n >= 2) {   /* inpGetExCtrl(svoice, ctrl): los bordes de s16/u16 1/2 */
            static const uint32_t X[] = {0, 1, 0x7FFF, 0x8000, 0xFFFF, 0x7FFE, 0x8001, 0x100};
            uint64_t h = card_h(case_seed ^ 0x657863ull, (uint64_t)a[0] << 8 | (a[1] & 0xFF));
            return h % 2 ? X[(h >> 1) % 8] : (h >> 8) & 0xFFFF;
        }
        if (idx == mx_idx_vgi && n >= 1) {   /* vidGetInternalId(vid): -1 1/4, una voz < voiceNum (con basura arriba), otra 1/16 */
            uint64_t h = card_h(case_seed ^ 0x766769ull, a[0]);
            if (h % 4 == 0) return 0xFFFFFFFFu;
            if (h % 16 == 1 || !mx_a12_n) return (uint32_t)(h >> 8) & 0xFFFFFF;
            return (uint32_t)((h >> 8) % mx_a12_n) | ((uint32_t)(h >> 40) & 0xFFFF) << 8;
        }
        if (idx == mx_idx_gmc && n >= 3) {   /* inpGetMidiCtrl(0x41, midi, midiSet): alrededor del 0x1F80 de mcmdPortamento 1/2 */
            static const uint32_t X[] = {0x1F80, 0x1F81, 0x1F7F, 0, 0x3FFF, 0x2000};
            uint64_t h = card_h(case_seed ^ 0x676D63ull, (uint64_t)a[1] << 8 | (a[2] & 0xFF));
            return h % 2 ? X[(h >> 1) % 6] : (h >> 8) & 0x3FFF;
        }
    }
    if (idx == mx_idx_chdef && n >= 2 && mx_chdef) return mx_chdef + 9 * (((a[0] & 0xFF) * 7 + (a[1] & 0xFF)) % 64);   /* (midi, midiSet) */
    if (idx == mx_idx_trans && !mx_notrans && n >= 1) return a[0];
    if (idx == mx_idx_vol && n >= 2) {   /* salCalcVolume: los 9 floats de SAL_VOLINFO (arg 1), igual en los dos lados */
        uint8_t* d = card_dst(a, n, raw, 1, 0x24);
        card_rs = card_h(case_seed ^ 0x5A1ull, (uint64_t)mx_kvol++);
        for (int k = 0; d && k < 9; k++) {
            static const float F[] = {0.0f, 1.0f, 0.5f, 0.25f, 0.75f, 0.125f, 0.9f, 0.001f};
            uint32_t x = card_r(16);
            cw32(d + 4 * k, fbits(x < 8 ? F[x] : (float)card_r(0x10000) / 65536.0f));
        }
        return r;
    }
    if (idx == mx_idx_bs && !mx_nobs && n >= 5) {
        uint32_t key = a[0], base = a[1], cmp = a[4], ko;
        int32_t num = (int32_t)a[2], len = (int32_t)a[3], l, rr, m;
        if (cmp == MX_CMP_MAC || cmp == MX_CMP_CURVE || cmp == MX_CMP_LAYER) ko = 4;
        else if (cmp == MX_CMP_SMP || cmp == MX_CMP_FX) ko = 0;
        else return r;
        if (num == 0) return 0;
        if (!GMEM_IN_WINDOW(key + ko)) return r;
        int32_t kv = (int32_t)rd16(key + ko);
        l = 1;
        rr = num;
        do {
            uint32_t p = base + (uint32_t)(len * ((m = (int32_t)((uint32_t)(l + rr) >> 1)) - 1));
            int32_t c;
            if (!GMEM_IN_WINDOW(p + ko) || !GMEM_IN_WINDOW(p + ko + 1)) return r;
            c = kv - (int32_t)rd16(p + ko);
            if (c == 0) return p;
            if (c < 0) rr = m - 1;
            else l = m + 1;
        } while (l <= rr);
        return 0;
    }
    return r;
}

/* ---- simulación de libs/musyx 2.0.3 (sndPushGroup y lo que llama) sobre la RAM de consola ---- */
/* tabla ordenada de entradas {data +0, id +4, …, ref +rofs}; devuelve 1 si la inserta */
static int mx_ins_tab(uint32_t tab, uint32_t numa, uint32_t cap, uint32_t esz, uint32_t rofs, uint32_t id, uint32_t data, uint32_t num) {
    uint32_t n = rd16(numa), i, j;
    for (i = 0; i < n && rd16(tab + i * esz + 4) < id; i++)
        ;
    if (i < n && rd16(tab + i * esz + 4) == id) {
        wr16(tab + i * esz + rofs, rd16(tab + i * esz + rofs) + 1);
        return 0;
    }
    if (n >= cap) return 0;
    for (j = n; j > i; j--) memcpy(gmem_host(tab + j * esz), gmem_host(tab + (j - 1) * esz), esz);
    wr16(numa, n + 1);
    wr32(tab + i * esz, data);
    wr16(tab + i * esz + 4, id);
    if (esz == 0xC) wr16(tab + i * esz + 6, num);
    wr16(tab + i * esz + rofs, 1);
    return 1;
}
static void mx_ins_macro(uint32_t mid, uint32_t data) {
    uint32_t main = mid >> 6, nm = rd16(MX_MACMAIN + main * 4), tot = rd16(MX_MACTOTAL), base, pos, i;
    if (nm == 0) {
        if (tot >= 2048) return;
        pos = base = tot;
        wr16(MX_MACMAIN + main * 4 + 2, tot);
    } else {
        base = rd16(MX_MACMAIN + main * 4 + 2);
        for (i = 0; i < nm && rd16(MX_MACSUB + (base + i) * 8 + 4) < mid; i++)
            ;
        pos = base + i;
        if (i < nm && rd16(MX_MACSUB + pos * 8 + 4) == mid) {
            wr16(MX_MACSUB + pos * 8 + 6, rd16(MX_MACSUB + pos * 8 + 6) + 1);
            return;
        }
        if (tot >= 2048) return;
    }
    for (i = 0; i < 512; i++)
        if (rd16(MX_MACMAIN + i * 4 + 2) > base) wr16(MX_MACMAIN + i * 4 + 2, rd16(MX_MACMAIN + i * 4 + 2) + 1);
    for (i = tot; i > pos; i--) memcpy(gmem_host(MX_MACSUB + i * 8), gmem_host(MX_MACSUB + (i - 1) * 8), 8);
    wr32(MX_MACSUB + pos * 8, data);
    wr16(MX_MACSUB + pos * 8 + 4, mid);
    wr16(MX_MACSUB + pos * 8 + 6, 1);
    wr16(MX_MACMAIN + main * 4, rd16(MX_MACMAIN + main * 4) + 1);
    wr16(MX_MACTOTAL, tot + 1);
}
static uint32_t mx_pool_addr(uint32_t id, uint32_t m) {   /* GetPoolAddr */
    for (int g = 0; g < 4096 && rd32(m) != 0xFFFFFFFFu; g++) {
        if (rd16(m + 4) == id) return m;
        m += rd32(m);
    }
    return 0;
}
static void mx_add_smpref(uint32_t sid) {
    uint32_t n = rd16(MX_SDIRNUM), cur = rd32(MX_SDIRCUR), sd = 0, tb = 0;
    for (uint32_t i = 0; i < n; i++) {
        uint32_t d = rd32(MX_SDIRS + i * 0xC);
        for (int g = 0; g < 4096 && rd16(d) != 0xFFFF; g++, d += 0x20)
            if (rd16(d) == sid) {
                if (rd16(d + 2) != 0) {
                    wr16(d + 2, rd16(d + 2) + 1);
                    return;
                }
                if (cur == rd32(MX_SDIRS + i * 0xC)) sd = d, tb = MX_SDIRS + i * 0xC;
                break;
            }
    }
    if (!sd) return;   /* en la consola, una escritura en NULL+8: aquí no se apila esa muestra */
    wr32(sd + 8, rd32(sd + 4) + rd32(tb + 4));
    wr16(sd + 2, 1);
}
static void mx_insert_data(uint32_t id, uint32_t pool, int type) {
    uint32_t m;
    switch (type) {
    case 0: m = pool ? mx_pool_addr(id, pool + rd32(pool)) : 0; mx_ins_macro(id, m ? m + 8 : 0); break;
    case 2: id |= 0x4000; m = pool ? mx_pool_addr(id, pool + rd32(pool + 8)) : 0;
        mx_ins_tab(MX_KEYMAP, MX_KEYMAPNUM, 256, 8, 6, id, m ? m + 8 : 0, 0); break;
    case 3: id |= 0x8000; m = pool ? mx_pool_addr(id, pool + rd32(pool + 0xC)) : 0;
        mx_ins_tab(MX_LAYER, MX_LAYERNUM, 256, 0xC, 8, id, m ? m + 0xC : 0, m ? rd32(m + 8) & 0xFFFF : 0); break;
    case 4: m = pool ? mx_pool_addr(id, pool + rd32(pool + 4)) : 0;
        mx_ins_tab(MX_CURVE, MX_CURVENUM, 2048, 8, 6, id, m ? m + 8 : 0, 0); break;
    case 1: mx_add_smpref(id); break;
    }
}
static void mx_scan(uint32_t ref, uint32_t pool, int type) {   /* ScanIDList (sin rangos que den la vuelta) */
    for (int g = 0; g < 4096 && rd16(ref) != 0xFFFF; g++) {
        uint32_t r0 = rd16(ref);
        if (r0 & 0x8000) {
            for (uint32_t id = r0 & 0x3FFF; id <= rd16(ref + 2) && id < 0x10000; id++) mx_insert_data(id, pool, type);
            ref += 4;
        } else {
            mx_insert_data(r0, pool, type);
            ref += 2;
        }
    }
}
static int mx_push(const MxCopy* c, uint32_t gid) {
    uint32_t prj = c->a[0], g = prj, sp, gsc = rd32(MX_GSCUR);
    if (!rd8(MX_ACTIVE) || (int16_t)rd16(gsc + 8) >= 128) return 0;
    sp = rd16(gsc + 8);
    for (int k = 0; k < 64 && rd32(g) != 0xFFFFFFFFu; k++) {
        if (rd16(g + 4) == gid) {
            uint32_t e = gsc + 0xC + sp * 0xC, sd = c->a[2], n = 0, i;
            wr32(e, g);
            wr32(e + 4, sd);
            wr32(e + 8, prj);
            /* dataInsertSDir */
            for (i = 0; i < rd16(MX_SDIRNUM) && rd32(MX_SDIRS + i * 0xC) != sd; i++)
                ;
            wr32(MX_SDIRCUR, sd);
            if (i == rd16(MX_SDIRNUM) && i < 128) {
                for (uint32_t s = sd; rd16(s) != 0xFFFF && n < 4096; s += 0x20) n++;
                for (uint32_t j = 0; j < n; j++) wr16(sd + j * 0x20 + 2, 0);
                wr32(MX_SDIRS + i * 0xC, sd);
                wr32(MX_SDIRS + i * 0xC + 4, c->a[3]);
                wr16(MX_SDIRS + i * 0xC + 8, n);
                wr16(MX_SDIRNUM, i + 1);
                mx_scan(prj + rd32(g + 0xC), sd, 1);
            } else if (i < rd16(MX_SDIRNUM)) {
                mx_scan(prj + rd32(g + 0xC), sd, 1);
            }
            mx_scan(prj + rd32(g + 8), c->a[1], 0);
            mx_scan(prj + rd32(g + 0x10), c->a[1], 4);
            mx_scan(prj + rd32(g + 0x14), c->a[1], 2);
            mx_scan(prj + rd32(g + 0x18), c->a[1], 3);
            if (rd16(g + 6) == 1) {   /* dataInsertFX */
                uint32_t fd = prj + rd32(g + 0x1C), nf = rd16(fd), fn = rd16(MX_FXGNUM);
                for (i = 0; i < fn && rd16(MX_FXG + i * 0xC) != gid; i++)
                    ;
                if (i == fn && fn < 128) {
                    wr16(MX_FXG + fn * 0xC, gid);
                    wr16(MX_FXG + fn * 0xC + 2, nf);
                    wr16(MX_FXG + fn * 0xC + 4, 1);
                    wr32(MX_FXG + fn * 0xC + 8, fd + 4);
                    for (uint32_t j = 0; j < nf; j++) wr8(fd + 4 + j * 0xA + 9, 31);   /* FX_TAB de 0xA B, vGroup en +9 */
                    wr16(MX_FXGNUM, fn + 1);
                } else if (i < fn) {
                    wr16(MX_FXG + i * 0xC + 4, rd16(MX_FXG + i * 0xC + 4) + 1);
                }
            }
            wr16(gsc + 8, sp + 1);
            return 1;
        }
        g = prj + rd32(g);
    }
    return 0;
}
/* llena una tabla ordenada hasta «obj» entradas con id aleatorios únicos (los existentes se conservan) */
static int mx_cmpu32(const void* x, const void* y) {
    uint32_t a = *(const uint32_t*)x, b = *(const uint32_t*)y;
    return a < b ? -1 : a > b;
}
static void mx_fill_tab(uint32_t tab, uint32_t numa, uint32_t esz, uint32_t rofs, uint32_t obj, uint32_t idmask, uint32_t idor) {
    static uint8_t buf[2048][12];
    static uint32_t key[2048];
    uint32_t n = rd16(numa), tries = 0;
    for (uint32_t i = 0; i < n; i++) memcpy(buf[i], gmem_host(tab + i * esz), esz);
    while (n < obj && tries++ < 20000) {
        uint32_t id = ((uint32_t)rnd() & idmask) | idor, k;
        for (k = 0; k < n; k++)
            if (rd16be(buf[k] + 4) == id) break;
        if (k < n) continue;
        wr32be(buf[n], m_alloc(0) + 4 * rn(0x40));
        wr16be(buf[n] + 4, id);
        if (esz == 0xC) wr16be(buf[n] + 6, rn(8)), wr16be(buf[n] + 10, 0);
        wr16be(buf[n] + rofs, 1 + (rn(4) == 0) * rn(3));
        n++;
    }
    for (uint32_t i = 0; i < n; i++) key[i] = rd16be(buf[i] + 4) << 16 | i;
    qsort(key, n, sizeof key[0], mx_cmpu32);
    for (uint32_t i = 0; i < n; i++) memcpy(gmem_host(tab + i * esz), buf[key[i] & 0xFFFF], esz);
    wr16(numa, n);
}
static void mx_fill_macros(uint32_t obj) {
    static uint32_t ent[2048][2];   /* id, data */
    static uint16_t ref[2048];
    uint32_t n = 0, tot = rd16(MX_MACTOTAL), tries = 0;
    for (uint32_t m = 0; m < 512; m++) {
        uint32_t nm = rd16(MX_MACMAIN + m * 4), b = rd16(MX_MACMAIN + m * 4 + 2);
        for (uint32_t i = 0; i < nm && b + i < 2048 && n < 2048; i++, n++) {
            ent[n][0] = rd16(MX_MACSUB + (b + i) * 8 + 4);
            ent[n][1] = rd32(MX_MACSUB + (b + i) * 8);
            ref[n] = (uint16_t)rd16(MX_MACSUB + (b + i) * 8 + 6);
        }
    }
    (void)tot;
    while (n < obj && tries++ < 20000) {
        uint32_t id = (uint32_t)rnd() & 0x3FFF, k;
        for (k = 0; k < n; k++)
            if (ent[k][0] == id) break;
        if (k < n) continue;
        ent[n][0] = id;
        ent[n][1] = m_alloc(0) + 4 * rn(0x40);
        ref[n] = (uint16_t)(1 + (rn(4) == 0) * rn(3));
        n++;
    }
    /* reconstrucción: segmentos por macro principal en orden de principal, cada uno ordenado por id */
    static uint32_t key[2048];
    for (uint32_t i = 0; i < n; i++) key[i] = ent[i][0] << 16 | i;
    qsort(key, n, sizeof key[0], mx_cmpu32);
    for (uint32_t m = 0; m < 512; m++) wr16(MX_MACMAIN + m * 4, 0), wr16(MX_MACMAIN + m * 4 + 2, rn(4) ? 0 : rn(n + 1));
    for (uint32_t i = 0; i < n; i++) {
        uint32_t e = key[i] & 0xFFFF, id = ent[e][0], m = id >> 6;
        if (rd16(MX_MACMAIN + m * 4) == 0) wr16(MX_MACMAIN + m * 4 + 2, i);
        wr16(MX_MACMAIN + m * 4, rd16(MX_MACMAIN + m * 4) + 1);
        wr32(MX_MACSUB + i * 8, ent[e][1]);
        wr16(MX_MACSUB + i * 8 + 4, id);
        wr16(MX_MACSUB + i * 8 + 6, ref[e]);
    }
    wr16(MX_MACTOTAL, n);
}
/* id «interesante» para la tabla de tipo k (0 macro, 1 muestra, 2 keymap, 3 capa, 4 curva, 5 efecto) */
static uint32_t mx_pick_id(int k) {
    uint32_t r = rn(16), tab = 0, n = 0, esz = 8, o = 4;
    switch (k) {
    case 0: {   /* una macro de un MainTab con entradas */
        uint32_t tot = rd16(MX_MACTOTAL);
        if (tot && r < 10) {
            uint32_t nt = tot > 2048 ? 2048 : tot, q = rn(8), i = q < 2 ? nt - 1 : q == 2 ? 0 : rn(nt), id = rd16(MX_MACSUB + i * 8 + 4);
            return r < 8 ? id : (id + (r & 1 ? 1 : 0xFFFF)) & 0xFFFF;
        }
        return r < 14 ? rn(0x400) : (uint32_t)rnd() & 0xFFFF;
    }
    case 1: n = rd16(MX_SDIRNUM); if (n > 128) n = 128;
        if (n && r < 12) {
            uint32_t d = rd32(MX_SDIRS + rn(n) * 0xC), c = 0;
            if (GMEM_IN_WINDOW(d)) {
                while (c < 4096 && GMEM_IN_WINDOW(d + c * 0x20) && rd16(d + c * 0x20) != 0xFFFF) c++;
                if (c) {
                    uint32_t id = rd16(d + rn(c) * 0x20);
                    return r < 10 ? id : (id + 1) & 0xFFFF;
                }
            }
        }
        return r < 14 ? rn(0x100) : (uint32_t)rnd() & 0xFFFF;
    case 2: tab = MX_KEYMAP, n = rd16(MX_KEYMAPNUM); if (n > 256) n = 256; break;
    case 3: tab = MX_LAYER, n = rd16(MX_LAYERNUM), esz = 0xC; if (n > 256) n = 256; break;
    case 4: tab = MX_CURVE, n = rd16(MX_CURVENUM); if (n > 2048) n = 2048; break;
    case 5: n = rd16(MX_FXGNUM); if (n > 128) n = 128;
        if (n && r < 12) {
            uint32_t g = MX_FXG + rn(n) * 0xC, nf = rd16(g + 2), t = rd32(g + 8);
            if (nf && GMEM_IN_WINDOW(t)) {
                uint32_t id = rd16(t + rn(nf > 512 ? 512 : nf) * 0xA);
                return r < 10 ? id : (id + 1) & 0xFFFF;
            }
        }
        return r < 14 ? rn(0x400) : (uint32_t)rnd() & 0xFFFF;
    case 6: return mx_nsong && r < 13 ? mx_song_ids[rn(mx_nsong)] : rn(0x40);
    default: return (uint32_t)rnd() & 0xFFFF;
    }
    if (n && r < 11) {   /* la última entrada 1/4 y la primera 1/8 (las ramas de los extremos de la tabla) */
        uint32_t q = rn(8), id = rd16(tab + (q < 2 ? n - 1 : q == 2 ? 0 : rn(n)) * esz + o);
        return r < 9 ? id : (id + (r & 1 ? 1 : 0xFFFF)) & 0xFFFF;
    }
    if (r < 14) return (k == 2 ? 0x4000 : k == 3 ? 0x8000 : 0) | rn(0x100);
    return (uint32_t)rnd() & 0xFFFF;
}
/* RKO (18/11/26 20:50) — T8.9 (A): BANCO SINTÉTICO. Ningún banco de GNT4 tiene curvas, mapas ni capas, ni grupos de canción (los 98
 * son de efectos con muestras y macros), así que, para recorrer esas ramas de InsertData/sndPushGroup/sndPopGroup/seqPlaySong, cada caso
 * añade un proyecto hecho aquí con el formato de MusyX: un grupo de efectos (id 0x60-0x67) cuyas listas tienen id sueltos y rangos de
 * macros, curvas, mapas (bit 0x4000 en el .poo) y capas (0x8000), con algunos id que faltan en el .poo (datos NULL), y un grupo de canción
 * (tipo 0, id 0x68-0x6F) con 1-4 MIDISETUP de 0x54 B; su .poo, su .sdi (con sus id de muestra) y su .sam. */
static void mx_lista(uint32_t* p, const uint32_t* ids, int n, int rango) {   /* lista de id (rango: los dos primeros como rango) */
    int i = 0;
    if (rango && n >= 2) {
        wr16(*p, 0x8000 | ids[0]), wr16(*p + 2, ids[1]);
        *p += 4;
        i = 2;
    }
    for (; i < n; i++, *p += 2) wr16(*p, ids[i]);
    wr16(*p, 0xFFFF);
    *p += 2;
}
static uint32_t mx_cadena(uint32_t* p, const uint32_t* ids, int n, uint32_t bits, int capa) {   /* cadena de MEM_DATA en *p */
    uint32_t a = *p;
    for (int i = 0; i < n; i++) {
        uint32_t len = capa ? 0x0C + 0xC * (1 + rn(3)) : 0x10 + 4 * rn(4);
        wr16(*p + 4, ids[i] | bits);
        wr16(*p + 6, 0);
        for (uint32_t o = 8; o < len; o += 4) wr32(*p + o, (uint32_t)rnd());
        if (capa) wr32(*p + 8, (len - 0xC) / 0xC);
        wr32(*p, len);
        *p += len;
    }
    wr32(*p, 0xFFFFFFFFu);
    *p += 8;
    return a;
}
static void mx_banco_sintetico(void) {
    uint32_t pro = m_alloc(0x400), poo = m_alloc(0x800), sdi = m_alloc(0x200), sam = m_alloc(0x100), p, q;
    uint32_t ids[5][8], nids[5], base[5] = {0x100, 0, 0x40, 0x80, 0xC0};   /* muestra, macro, curva, mapa, capa */
    for (int t = 0; t < 5; t++) {
        uint32_t b = base[t] + rn(0x10) + (t == 1 ? (rn(2) ? 0x2200 : 0x200) : 0);   /* macros a veces ≥ 0x2000 (máscara 0x3FFF) */
        nids[t] = 2 + rn(4);
        ids[t][0] = b, ids[t][1] = b + 1 + rn(3);   /* el rango */
        for (uint32_t i = 2; i < nids[t]; i++) ids[t][i] = ids[t][i - 1] + 1 + rn(4);
    }
    /* grupo de efectos */
    uint32_t g0 = pro, g1 = pro + 0x28, fin = pro + 0x50;
    p = pro + 0x60;
    static const uint32_t lofs[5] = {0xC, 8, 0x10, 0x14, 0x18};   /* sampleOff, macroOff, curveOff, keymapOff, layerOff */
    for (int t = 0; t < 5; t++) {
        uint32_t all[8], n = 0;   /* la lista: el rango entero y los sueltos */
        wr32(g0 + lofs[t], p - pro);
        all[n++] = ids[t][0], all[n++] = ids[t][1];
        for (uint32_t i = 2; i < nids[t]; i++) all[n++] = ids[t][i];
        mx_lista(&p, all, (int)n, 1);
    }
    wr32(g0, 0x28);
    wr16(g0 + 4, 0x60 + rn(8));
    wr16(g0 + 6, rn(8) ? 1 : 2 + rn(2));   /* de efectos; 1/8 un tipo que no es ni canción ni efectos */
    {   /* tabla de efectos */
        uint32_t nf = 1 + rn(4);
        wr32(g0 + 0x1C, p - pro);
        wr16(p, nf), wr16(p + 2, 0);
        for (uint32_t i = 0; i < nf; i++) {
            for (uint32_t o = 0; o < 0xA; o += 2) wr16(p + 4 + i * 0xA + o, (uint32_t)rnd());
            wr16(p + 4 + i * 0xA, 0x900 + 2 * i);
        }
        p += 4 + 0xA * nf;
        p = (p + 3) & ~3u;
    }
    /* grupo de canción */
    wr32(g1, 0x50);   /* → el final (0x50) */
    mx_song_gid = 0x68 + rn(8);
    wr16(g1 + 4, mx_song_gid);
    wr16(g1 + 6, 0);
    for (int t = 0; t < 5; t++) {
        wr32(g1 + lofs[t], p - pro);
        if (t == 1) {   /* una macro suelta */
            wr16(p, ids[1][nids[1] - 1]), wr16(p + 2, 0xFFFF);
            p += 4;
        } else {
            wr16(p, 0xFFFF);
            p += 2;
        }
    }
    p = (p + 3) & ~3u;
    wr32(g1 + 0x1C, p - pro), p += 0x20;   /* normpage */
    wr32(g1 + 0x20, p - pro), p += 0x20;   /* drumpage */
    wr32(g1 + 0x24, p - pro);
    mx_nsong = 1 + rn(4);
    for (uint32_t i = 0; i < mx_nsong; i++) {
        mx_song_ids[i] = rn(0x10) + 0x10 * i;
        for (uint32_t o = 0; o < 0x54; o += 4) wr32(p + o, (uint32_t)rnd());
        wr16(p, mx_song_ids[i]);
        p += 0x54;
    }
    wr16(p, 0xFFFF);
    wr32(fin, 0xFFFFFFFFu);
    /* .poo: la mitad de cada lista (los id que faltan dan datos NULL) */
    wr32(poo, 0), wr32(poo + 4, 0), wr32(poo + 8, 0), wr32(poo + 0xC, 0);
    q = poo + 0x10;
    static const uint32_t pofs[5] = {0, 0, 4, 8, 0xC}, bits[5] = {0, 0, 0, 0x4000, 0x8000};
    for (int t = 1; t < 5; t++) {
        uint32_t sel[8], n = 0;
        for (uint32_t id = ids[t][0]; id <= ids[t][1]; id++) if (rn(4)) sel[n++] = id;
        for (uint32_t i = 2; i < nids[t] && n < 8; i++) if (rn(4)) sel[n++] = ids[t][i];
        wr32(poo + pofs[t], mx_cadena(&q, sel, (int)n, bits[t], t == 4) - poo);
    }
    /* .sdi con las muestras del grupo (el rango y las sueltas) */
    {
        uint32_t n = 0;
        for (uint32_t id = ids[0][0]; id <= ids[0][1]; id++, n++) {
            for (uint32_t o = 0; o < 0x20; o += 4) wr32(sdi + n * 0x20 + o, (uint32_t)rnd() & 0x00FFFFFFu);
            wr16(sdi + n * 0x20, id);
            wr32(sdi + n * 0x20 + 0x1C, rn(4) ? 0 : 0x20 * rn(4));
        }
        for (uint32_t i = 2; i < nids[0]; i++, n++) {
            for (uint32_t o = 0; o < 0x20; o += 4) wr32(sdi + n * 0x20 + o, (uint32_t)rnd() & 0x00FFFFFFu);
            wr16(sdi + n * 0x20, ids[0][i]);
            wr32(sdi + n * 0x20 + 0x1C, 0);
        }
        wr16(sdi + n * 0x20, 0xFFFF);
    }
    mx_cp[mx_ncp].a[0] = pro, mx_cp[mx_ncp].a[1] = poo, mx_cp[mx_ncp].a[2] = sdi, mx_cp[mx_ncp].a[3] = sam;
    mx_cp[mx_ncp++].src = -1;
}
/* ==== RKO (18/11/26 23:43) — T8.10 (A): modo musyx, las voces del sintetizador (synthvoice.c; vale también para synth.c) ====
 * synthInfo.voiceNum N (64 en 7/8; si no, 1-64), maxMusic/maxSFX (<= N 3/4), synthVoice = N SYNTH_VOICE (0x458 B) en la zona. Cada
 * voz es LIBRE (1/3: en voiceList, user 1, en orden aleatorio; id -1 15/16, addr 0 7/8), VIVA (7/12) o BLOQUEADA (1/12: block 1, id
 * i|0xFFFFFF00, addr 0, fxFlag 1, como voiceBlock). Las vivas: id i|(n<<8), addr (0 1/8), prio de una reserva de 4, allocId de 3, age
 * (empates 1/4), cFlags (bit 1 1/4), fxFlag, midi (0xFF 1/4), midiSet (0xFF 1/2), macroId/sampleId de una reserva de 8; en cadenas de
 * 1-3 (child/parent), cada una con su VID_LIST (root = su id; vidMasterList = la misma 1/2, otra 1/4, NULL 1/4; en las hijas, NULL o
 * la misma) en vidRoot, ordenada por vid (a veces cerca de 0xFFFFFFFF), más entradas sueltas (las 128 ocupadas 1/8: vidFree NULL);
 * vidCurrentId = un vid presente 1/4, -1 1/8, uno menos 1/8. Vivas y bloqueadas en las listas de prioridad (7/8) con
 * voicePrioSortRootList ordenada; voiceMusic/FxRunning = las cuentas (otra 1/8); synth_last_* = 0xFF, otra voz o la propia;
 * synthIdleWaitActive 1/8. Papeles: mxsv, mxvi, mxvid, mxprio, mxmaxv, mxalloc, mxfxf, mxmast, mxref (lista de id con rangos). */
#define MX_SINFO 0x8025C190u     /* SynthInfo: +0x210 voiceNum, +0x211 maxMusic, +0x212 maxSFX */
#define MX_SVOICE 0x80277B18u    /* SYNTH_VOICE* synthVoice */
#define MX_IDLE 0x80277B20u      /* synthIdleWaitActive */
#define MX_VIDLIST 0x80269790u   /* VID_LIST[128] (next, prev, vid, root) */
#define MX_PSV 0x80269F90u       /* voicePrioSortVoices[64] (prev, next u8; user u16) */
#define MX_PSVR 0x8026A090u      /* voicePrioSortVoicesRoot[256] */
#define MX_PSRL 0x8026A190u      /* voicePrioSortRootList[256] (next, prev u16) */
#define MX_VLIST 0x8026A590u     /* voiceList[64] */
#define MX_LASTFX 0x8026A690u    /* synth_last_fxstarted[64] */
#define MX_LAST 0x8026A6D0u      /* synth_last_started[8][16] */
#define MX_VIDFREE 0x80277BB0u
#define MX_VIDROOT 0x80277BB4u
#define MX_VIDCUR 0x80277BB8u
#define MX_PSRLROOT 0x80277BBCu
#define MX_MUSRUN 0x80277BBEu
#define MX_FXRUN 0x80277BBFu
#define MX_VLINS 0x80277BC0u
#define MX_VLROOT 0x80277BC1u
#define MX_SVZ 0x458u
static void mx_barajar(uint32_t* a, uint32_t n) {
    for (uint32_t i = n; i > 1; i--) {
        uint32_t j = rn(i), t = a[i - 1];
        a[i - 1] = a[j], a[j] = t;
    }
}
static uint32_t mx_voz_de(const uint32_t* kind, uint32_t n, uint32_t k) {   /* una voz de la clase k (o cualquiera) */
    for (int t = 0; t < 16; t++) {
        uint32_t i = rn(n);
        if (kind[i] == k) return i;
    }
    return rn(n);
}
static void mx_voces(void) {
    uint32_t N = rn(8) ? 64 : 1 + rn(64), sv, kind[64], pp[4], ap[3], ip[8], music = 0, fx = 0;
    uint32_t fl[64], nf = 0, ord[64], no = 0, viv[64], nv = 0, perm[128], pi = 0, used[128], nu = 0;
    uint8_t pres[256] = {0};
    /* RKO (19/11/26 00:06) — T8.10 (A), tras las mutaciones: voces y prioridades con pocos miembros (voces solas en su prioridad),
     * topes = voiceNum 1/8, maxVoices = un tope 1/8, vids que dan la vuelta (0xFFFFFFFE presente) 1/8, rangos que acaban en la reserva */
    uint32_t npp = 1 + rn(4);
    if (rn(4) == 0) N = 1 + rn(8);
    for (int k = 0; k < 4; k++) pp[k] = rn(4) ? rn(0x80) : rn(0x100);
    for (int k = 0; k < 3; k++) ap[k] = rn(4) ? rn(0x10) : (uint32_t)rnd();
    for (int k = 0; k < 8; k++) ip[k] = rn(0x40);
    wr8(MX_SINFO + 0x210, N);
    wr8(MX_SINFO + 0x211, rn(8) == 0 ? N : rn(4) ? rn(N + 1) : rn(0x100));
    wr8(MX_SINFO + 0x212, rn(8) == 0 ? N : rn(4) ? rn(N + 1) : rn(0x100));
    sv = m_alloc(N * MX_SVZ);
    wr32(MX_SVOICE, sv);
    wr8(MX_IDLE, rn(8) == 0);
    /* las voces */
    for (uint32_t i = 0; i < N; i++) {
        uint32_t v = sv + i * MX_SVZ, r = rn(12);
        kind[i] = r < 4 ? 0 : r < 11 ? 1 : 2;
        wr32(v + 0xEC, 0xFFFFFFFFu), wr32(v + 0xF0, 0xFFFFFFFFu), wr32(v + 0xF8, 0), wr32(v + 0xFC, 0);
        wr32(v + 0x100, rn(4) ? ap[rn(3)] : (uint32_t)rnd());
        wr16(v + 0x104, rn(8) ? ip[rn(8)] : rn(0x10000));
        wr16(v + 0x12C, rn(8) ? ip[rn(8)] : rn(0x10000));
        wr32(v + 0x110, rn(4) ? (uint32_t)rnd() : rn(4));
        wr32(v + 0x114, (uint32_t)rnd());
        wr32(v + 0x118, rn(4) ? ((uint32_t)rnd() & ~2u) : ((uint32_t)rnd() | 2u));
        wr8(v + 0x11D, rn(8) ? rn(2) : rn(0x100));
        wr8(v + 0x121, rn(4) ? rn(16) : 0xFF);
        wr8(v + 0x122, rn(2) ? 0xFF : rn(32) ? rn(8) : rn(0x100));
        wr8(v + 0x10C, pp[rn(npp)]);
        wr8(v + 0x11C, 0);
        if (kind[i] == 0) {
            wr32(v + 0xF4, rn(16) ? 0xFFFFFFFFu : (i | rn(0x100) << 8));
            wr32(v + 0x34, rn(8) ? 0 : m_alloc(8));
            wr8(v + 0x10C, rn(8) ? 0 : pp[rn(npp)]);
            fl[nf++] = i;
        } else if (kind[i] == 1) {
            wr32(v + 0xF4, i | (rn(4) ? rn(0x100) : (uint32_t)rnd() & 0xFFFFFF) << 8);
            wr32(v + 0x34, rn(8) ? m_alloc(8) : 0);
            if (rd8(v + 0x11D)) fx++;
            else music++;
            viv[nv++] = i;
        } else {
            wr32(v + 0xF4, i | 0xFFFFFF00u);
            wr32(v + 0x34, 0);
            wr8(v + 0x11C, 1);
            wr8(v + 0x11D, 1);
            fx++;
        }
    }
    wr8(MX_MUSRUN, rn(8) ? music : rn(0x100));
    wr8(MX_FXRUN, rn(8) ? fx : rn(0x100));
    /* la lista libre (voiceList) */
    mx_barajar(fl, nf);
    for (uint32_t i = 0; i < N; i++) wr8(MX_VLIST + i * 4, rn(0x100)), wr8(MX_VLIST + i * 4 + 1, rn(0x100)), wr16(MX_VLIST + i * 4 + 2, 0);
    for (uint32_t k = 0; k < nf; k++) {
        wr8(MX_VLIST + fl[k] * 4, k ? fl[k - 1] : 0xFF);
        wr8(MX_VLIST + fl[k] * 4 + 1, k + 1 < nf ? fl[k + 1] : 0xFF);
        wr16(MX_VLIST + fl[k] * 4 + 2, 1);
    }
    wr8(MX_VLROOT, nf ? fl[0] : 0xFF);
    wr8(MX_VLINS, nf ? fl[nf - 1] : rn(N));
    /* las listas de prioridad */
    for (uint32_t p = 0; p < 256; p++) wr8(MX_PSVR + p, 0xFF);
    for (uint32_t i = 0; i < N; i++) {
        wr8(MX_PSV + i * 4, rn(0x100)), wr8(MX_PSV + i * 4 + 1, rn(0x100)), wr16(MX_PSV + i * 4 + 2, rn(16) ? 0 : 2 + rn(4));
        if (kind[i] != 0 ? rn(8) != 0 : rn(16) == 0) ord[no++] = i;   /* una libre en su prioridad 1/16: ruido (voiceAllocate) */
    }
    mx_barajar(ord, no);
    for (uint32_t k = 0; k < no; k++) {
        uint32_t i = ord[k], p = rd8(sv + i * MX_SVZ + 0x10C), h = rd8(MX_PSVR + p);
        wr8(MX_PSV + i * 4, 0xFF), wr8(MX_PSV + i * 4 + 1, h), wr16(MX_PSV + i * 4 + 2, 1);
        if (h != 0xFF) wr8(MX_PSV + h * 4, i);
        wr8(MX_PSVR + p, i);
        pres[p] = 1;
    }
    {
        uint32_t last = 0xFFFF;
        wr16(MX_PSRLROOT, 0xFFFF);
        for (uint32_t p = 0; p < 256; p++) {
            if (!pres[p]) continue;
            wr16(MX_PSRL + p * 4 + 2, last);
            if (last == 0xFFFF) wr16(MX_PSRLROOT, p);
            else wr16(MX_PSRL + last * 4, p);
            last = p;
        }
        if (last != 0xFFFF) wr16(MX_PSRL + last * 4, 0xFFFF);
    }
    /* los ids de voz: cadenas de vivas con su VID_LIST, entradas sueltas, vids ordenados */
    for (uint32_t k = 0; k < 128; k++) perm[k] = k;
    mx_barajar(perm, 128);
    mx_barajar(viv, nv);
    for (uint32_t k = 0; k < nv;) {
        uint32_t len = 1 + rn(3);
        if (k + len > nv) len = nv - k;
        for (uint32_t j = 0; j < len; j++) {
            uint32_t i = viv[k + j], v = sv + i * MX_SVZ, id = rd32(v + 0xF4), e = MX_VIDLIST + perm[pi++] * 16, r = rn(4);
            wr32(v + 0xF0, j ? rd32(sv + viv[k + j - 1] * MX_SVZ + 0xF4) : 0xFFFFFFFFu);
            wr32(v + 0xEC, j + 1 < len ? rd32(sv + viv[k + j + 1] * MX_SVZ + 0xF4) : 0xFFFFFFFFu);
            wr32(e + 0xC, id);
            used[nu++] = e;
            wr32(v + 0xF8, e);
            if (j) {
                wr32(v + 0xFC, r < 2 ? 0 : e);
            } else if (r < 2 || pi >= 128) {   /* la raíz de una cadena: vidMasterList nunca NULL (vidRemoveVoiceReferences la escribe) */
                wr32(v + 0xFC, e);
            } else {
                uint32_t e2 = MX_VIDLIST + perm[pi++] * 16;
                wr32(e2 + 0xC, id);
                used[nu++] = e2;
                wr32(v + 0xFC, e2);
            }
        }
        k += len;
    }
    {
        uint32_t extra = rn(8) == 0 ? 128 - pi : rn((128 - pi < 8 ? 128 - pi : 8) + 1);
        for (uint32_t k = 0; k < extra; k++) {
            uint32_t e = MX_VIDLIST + perm[pi++] * 16;
            wr32(e + 0xC, rn(2) && nv ? rd32(sv + viv[rn(nv)] * MX_SVZ + 0xF4) : (uint32_t)rnd());
            used[nu++] = e;
        }
    }
    {
        uint32_t base = rn(4) ? rn(0x100) : rn(2) ? 0xFFFFFFF0u - 4 * nu - rn(8) : (uint32_t)rnd(), vid, cur;
        if (base > 0xFFFFFFF0u - 4 * nu) base = 0xFFFFFFF0u - 4 * nu;
        vid = base;
        mx_barajar(used, nu);
        for (uint32_t k = 0; k < nu; k++) {
            uint32_t e = used[k];
            vid += 1 + (rn(4) ? 0 : rn(3));
            wr32(e + 8, vid);
            wr32(e + 4, k ? used[k - 1] : 0);
            wr32(e, k + 1 < nu ? used[k + 1] : 0);
        }
        wr32(MX_VIDROOT, nu ? used[0] : 0);
        for (uint32_t k = pi; k < 128; k++) {
            uint32_t e = MX_VIDLIST + perm[k] * 16;
            wr32(e + 8, (uint32_t)rnd()), wr32(e + 0xC, (uint32_t)rnd());
            wr32(e + 4, k > pi ? MX_VIDLIST + perm[k - 1] * 16 : 0);
            wr32(e, k + 1 < 128 ? MX_VIDLIST + perm[k + 1] * 16 : 0);
        }
        wr32(MX_VIDFREE, pi < 128 ? MX_VIDLIST + perm[pi] * 16 : 0);
        {
            uint32_t r = rn(8), pv = nu ? rd32(used[rn(nu)] + 8) : base;
            cur = r < 2 ? pv : r == 2 ? 0xFFFFFFFFu : r == 3 ? pv - 1 : base + rn(4 * nu + 2);
        }
        if (nu && rn(8) == 0) {   /* la vuelta: el último vid es 0xFFFFFFFE y el siguiente libre choca con él (vidMakeNew: retry) */
            wr32(used[nu - 1] + 8, 0xFFFFFFFEu);
            cur = rn(2) ? 0xFFFFFFFEu : 0xFFFFFFFFu;
        }
        wr32(MX_VIDCUR, cur);
    }
    /* las últimas arrancadas */
    for (uint32_t b = 0; b < 0x80; b++) wr8(MX_LAST + b, rn(4) ? 0xFF : rn(N));
    for (uint32_t b = 0; b < 0x40; b++) wr8(MX_LASTFX + b, rn(4) ? 0xFF : rn(N));
    for (uint32_t k = 0; k < nv; k++) {
        uint32_t i = viv[k], v = sv + i * MX_SVZ, m = rd8(v + 0x121), s = rd8(v + 0x122);
        if (m == 0xFF || rn(2)) continue;
        if (s == 0xFF) wr8(MX_LASTFX + i, i);
        else if (s < 8 && m < 16) wr8(MX_LAST + s * 16 + m, i);
    }
    /* papeles */
    role_val[R_XSV] = sv + mx_voz_de(kind, N, rn(8) < 6 ? 1 : rn(2) ? 0 : 2) * MX_SVZ;
    if (pd_target.name && strstr(pd_target.name, "vidMakeRoot")) role_val[R_XSV] = sv + mx_voz_de(kind, N, 1) * MX_SVZ;   /* solo con voces vivas */
    role_val[R_XVI] = rn(16) ? rn(N) : 0xFFFFFFFFu;
    {
        uint32_t r = rn(8);
        role_val[R_XVID] = r < 4 && nu ? rd32(used[rn(nu)] + 8) : r < 6 ? rd32(sv + mx_voz_de(kind, N, 1) * MX_SVZ + 0xF4)
                         : r == 6 ? 0xFFFFFFFFu : (uint32_t)rnd();
    }
    {
        uint32_t r = rn(4);
        role_val[R_XPRIO] = r < 2 ? pp[rn(npp)] : r == 2 ? (pp[rn(npp)] + (rn(2) ? 1 : 0xFF)) & 0xFF : rn(0x100);
        r = rn(4);
        role_val[R_XMAXV] = r < 2 ? rn(8) : r == 2 ? rn(N + 1) : 0xFF;
        if (rn(8) == 0) role_val[R_XMAXV] = rd8(MX_SINFO + 0x211 + rn(2));   /* = maxMusic o maxSFX */
    }
    role_val[R_XALLOC] = rn(4) ? ap[rn(3)] : (uint32_t)rnd();
    role_val[R_XFXF] = rn(8) ? rn(2) : rn(0x100);
    role_val[R_XMAST] = rn(8) ? rn(2) : rn(0x100);
    {
        uint32_t a = m_alloc(0x40), o = 0, n = rn(6);
        for (uint32_t k = 0; k < n; k++) {
            if (rn(3) == 0) {
                uint32_t s = rn(4) ? ip[rn(8)] : rn(0x40), e = rn(8) ? s + rn(4) : rn(2) ? ip[rn(8)] : rn(0x40);
                wr16(a + o, 0x8000 | (rn(8) ? 0 : 0x4000) | s), wr16(a + o + 2, e);
                o += 4;
            } else {
                wr16(a + o, rn(8) ? ip[rn(8)] : rn(0x8000));
                o += 2;
            }
        }
        wr16(a + o, 0xFFFF);
        role_val[R_XREF] = a;
    }
}
/* ==== RKO (18/11/26 23:53) — T8.10 (C): modo musyx, las colas de trabajos del sintetizador (synth.c: synthAddJob, synthHandle) ====
 * Tras mx_voces: synthJobTable (32 ranuras × lowPrecision +0 / event +4 / zeroOffset +8) con listas doblemente enlazadas de los
 * SYNTH_QUEUE de las voces (lowPrecisionJob +0, zeroOffsetJob +0xC, eventJob +0x18: next, prev, voice, jobTabIndex). Cada nodo lleva su
 * voz y está en una ranura al azar (5/8) o fuera (jobTabIndex 0xFF, next/prev basura); en la ranura, al principio de su lista (prev 0
 * en la cabeza). synthJobTableIndex: una ranura (otro byte 1/32). */
#define MX_JOBTAB 0x8025C9E4u    /* SYNTH_JOBTAB synthJobTable[32] (0xC B) */
#define MX_JOBIDX 0x80277AE9u    /* u8 synthJobTableIndex */
static void mx_trabajos(void) {
    static const uint32_t raiz[3] = {0, 8, 4};   /* nodo low → lowPrecision, zero → zeroOffset, event → event */
    uint32_t sv = rd32(MX_SVOICE), N = rd8(MX_SINFO + 0x210);
    for (uint32_t s = 0; s < 32 * 3; s++) wr32(MX_JOBTAB + s * 4, 0);
    for (uint32_t i = 0; i < N; i++) {
        for (uint32_t q = 0; q < 3; q++) {
            uint32_t nodo = sv + i * MX_SVZ + q * 0xC;
            wr8(nodo + 8, i);
            if (rn(8) < 5) {
                uint32_t s = rn(32), r = MX_JOBTAB + s * 0xC + raiz[q], h = rd32(r);
                wr8(nodo + 9, s);
                wr32(nodo, h), wr32(nodo + 4, 0);
                if (h) wr32(h + 4, nodo);
                wr32(r, nodo);
            } else {
                wr8(nodo + 9, 0xFF);
                wr32(nodo, (uint32_t)rnd()), wr32(nodo + 4, (uint32_t)rnd());
            }
        }
    }
    wr8(MX_JOBIDX, rn(32) ? rn(32) : rn(0x100));
}
/* ==== RKO (19/11/26 01:10) — T8.10 (R): --mode-opt mxvol (modo musyx): volúmenes de verdad para ZeroOffsetHandler (y synthHandle) ====
 * El relleno «punteril» deja faders y lastVolFaderScale como floats diminutos o negativos: postVol ~ 0 y los auxiliares, el redondeo
 * de curOutputVolume, volUpdate y las igualdades de la envolvente no se ven (8 de las 39 mutaciones de C). Con la opción, tras
 * mx_trabajos: faders volume/pauseVol en [0, 1], synthTrackVolume 0-127, synthFlags (mono, surround), synthRealTime y por voz:
 * volume <= 0x7F0000, lastVolFaderScale = el vol que calculará el manejador (1/2), track 0xFF (1/4), revVolScale/Offset, trémolo (0 1/2),
 * envolvente (bit 0x8000 1/2; envTarget = el envCurrent que saldrá 1/4), cFlags 0x1000/0x2000 de la palabra alta, midiDirtyFlags
 * (un bit suelto 1/2), lpf, edad, lastZeroCallTime = synthRealTime - (0-7)*256. Sin la opción, nada cambia (no consume azar). */
static float mx_f01(void) { return rn(4) ? (float)rn(1001) / 1000.0f : (float)rn(2); }
static void mx_volumenes(void) {
    const uint32_t FAD = 0x8025C3A4u, TRK = 0x8025C9A4u, FLG = 0x80277B14u, RT = 0x80277B28u;
    uint32_t sv = rd32(MX_SVOICE), N = rd8(MX_SINFO + 0x210), rt = (uint32_t)rnd();
    union { float f; uint32_t u; } x;
    for (uint32_t k = 0; k < 32; k++) {
        x.f = mx_f01(), wr32(FAD + k * 0x30, x.u);
        x.f = mx_f01(), wr32(FAD + k * 0x30 + 0x14, x.u);
    }
    for (uint32_t k = 0; k < 64; k++) wr8(TRK + k, rn(8) ? rn(0x80) : 0x7F);
    wr32(FLG, rn(4));
    wr32(RT, 0), wr32(RT + 4, rt);
    for (uint32_t i = 0; i < N; i++) {
        uint32_t v = sv + i * MX_SVZ, dt = rn(8) << 8 | (rn(4) ? 0 : rn(0x100)), hi, lo, cur, del, vg, tr;
        float f, vol;
        wr32(v + 0x2C, 0), wr32(v + 0x30, rt - dt);
        wr32(v + 0x158, rn(8) ? rn(0x7F0001) : 0x7F0000);
        vg = rn(8) ? rn(32) : rd8(v + 0x11E);
        wr8(v + 0x11E, vg);
        tr = rn(4) ? rn(64) : 0xFF;
        wr8(v + 0x120, tr);
        wr8(v + 0x194, rn(0x100)), wr8(v + 0x195, rn(0x100)), wr8(v + 0x196, rn(0x100));
        if (rn(2)) wr16(v + 0x170, 0), wr16(v + 0x172, 0);
        else wr16(v + 0x170, rn(0x1001)), wr16(v + 0x172, rn(4) ? rn(0x1001) : 0);
        x.f = mx_f01(), wr32(v + 0x16C, x.u);
        cur = rn(0x7F0001), del = rn(2) ? rn(0x10000) : (uint32_t) - (int32_t)rn(0x10000);
        wr32(v + 0x1A0, cur), wr32(v + 0x198, del);
        wr32(v + 0x19C, rn(4) ? cur + del * (dt >> 8) : rn(0x7F0001));
        hi = rd32(v + 0x114) & ~0x3000u, lo = rd32(v + 0x118) & ~0x8000u;
        hi |= rn(2) ? 0x1000u : 0, hi |= rn(2) ? 0x2000u : 0, lo |= rn(2) ? 0x8000u : 0;
        wr32(v + 0x114, hi), wr32(v + 0x118, lo);
        wr16(v + 0x220, rn(2) ? 1u << rn(16) : rn(4) ? 0 : rn(0x10000));
        wr32(v + 0x1E0, rn(0x2000)), wr32(v + 0x1E4, rn(0x4000));
        wr32(v + 0x110, rn(4) ? rn(0x1000000) : 0), wr16(v + 0x10E, rn(0x100));
        /* el vol del manejador (fmuls en orden: (pauseVol * volume) * fader 21/22; con pista, 1/127 * (f * pista)) */
        x.u = rd32(FAD + vg * 0x30 + 0x14), f = x.f;
        x.u = rd32(FAD + vg * 0x30), f = f * x.f;
        x.u = rd32(FAD + (rd8(v + 0x11D) ? 22 : 21) * 0x30), f = f * x.f;
        vol = tr != 0xFF ? 0x1.020408p-7f * (f * (float)rd8(TRK + tr)) : f;
        x.f = rn(2) ? vol : mx_f01(), wr32(v + 0x160, x.u);
    }
}
/* ==== RKO (19/11/26 02:22) — T8.11 (A): modo musyx, el mundo de macros (synthmacros.c: macHandleActive, macHandle, la cola de tiempo) ====
 * Al final de world_musyx (tras mx_voces, mx_trabajos y mxvol: no mueve el azar de lo anterior). MX_NPROG programas sintéticos de
 * MX_PLEN pasos (MSTEP: para[0] = orden | b1 << 8 | b2 << 16 | b3 << 24, para[1]) con todas las órdenes del switch (y las que no tiene,
 * y el bit 7 puesto 1/8); las que acaban el bucle (fin, stop, esperas, gosub, teclas, barridos) son raras para que se lleguen a los 32
 * pasos. Los saltos (id de macro en para[0] >> 16, paso en para[1] & 0xFFFF < 32) van a un id; el stub de dataGetMacro devuelve, por el
 * id y la semilla del caso (igual en los dos lados), uno de los programas o NULL 1/8. Por voz viva: addr/curAddr en un programa (paso
 * < 32: los 32 pasos caben siempre), pila de llamadas (4 entradas válidas, callStackEntryNum 0-4, callStackIndex 0-3), trampas
 * (trapEventAddr/CurAddr válidas o NULL, trapEventAny), cola de mensajes, sInfo -1 1/4, curNote/orgNote de teclas. macState: viva →
 * RUNNABLE (en macActiveMacroRoot, orden al azar), YIELDED (wait 0, -1 o un tiempo cerca de macRealTime, a veces igual o con otra
 * palabra alta: en macTimeQueueRoot ordenada por wait, con empates) o STOPPED; libre → STOPPED y addr NULL. cFlags bits 0-1 (el
 * arranque de macHandleActive) 1/4. TimeQueueAdd: la voz del papel, fuera de la cola y con un wait. Las órdenes SendKeyOff apuntan a
 * veces a una voz viva (b1 = su nota - orgNote). Papeles: mxstep (el cstep estático 3/4) y mxmst (newState). */
#define MX_CSTEP 0x80277B90u    /* MSTEP cstep (estático de macHandleActive) */
#define MX_MACRT 0x80277B98u    /* u64 macRealTime */
#define MX_TQROOT 0x80277BA0u   /* SYNTH_VOICE* macTimeQueueRoot */
#define MX_ACTROOT 0x80277BA4u  /* SYNTH_VOICE* macActiveMacroRoot */
#define MX_DBGSTEPS 0x80277BA8u /* u8 DebugMacroSteps */
#define MX_NPROG 6
#define MX_PLEN 64
static uint32_t mx_prog[MX_NPROG], mx_nprog;
static uint32_t mx_paso(uint32_t sv, uint32_t N, uint32_t tgt) {   /* para[0] de un paso */
    static const uint8_t fin[] = {0x00, 0x01, 0x04, 0x07, 0x18, 0x19, 0x1A, 0x1D, 0x1E, 0x25};
    static const uint8_t sigue[] = {0x02, 0x03, 0x05, 0x06, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14,
        0x15, 0x16, 0x17, 0x1B, 0x1C, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x30, 0x31, 0x32, 0x33, 0x34,
        0x35, 0x36, 0x37, 0x38, 0x39, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x50,
        0x58, 0x59, 0x5A, 0x5E, 0x5F, 0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x70, 0x71};
    static const uint8_t nada[] = {0x26, 0x27, 0x2D, 0x2E, 0x2F, 0x3A, 0x3F, 0x4F, 0x51, 0x57, 0x5B, 0x5D, 0x66, 0x6F, 0x72, 0x7F};
    uint32_t r = rn(32), op = r == 0 ? fin[rn(sizeof fin)] : r == 1 ? nada[rn(sizeof nada)] : sigue[rn(sizeof sigue)];
    uint32_t b1 = rn(0x100), b2 = rn(0x100), b3 = rn(4) ? rn(4) : rn(0x100);
    switch (op) {
    case 0x02: case 0x03: case 0x0A: b1 = rn(0x80); break;                 /* comparaciones con nota, velocidad, modulación */
    case 0x28: case 0x29: b1 = rn(8) ? rn(3) : rn(0x100); break;          /* tipo de trampa */
    case 0x32: b1 = rn(8) ? rn(16) : rn(0x100); break;                     /* SendFlag: synthGlobalVariable[b1] */
    case 0x50: b2 = rn(8) ? rn(2) : rn(4); break;                          /* SetupLFO: lfo[b2] */
    case 0x65: if (rn(2)) b1 = 0; break;                                   /* SetVarImmediate: variable (b1 = 0) o controlador */
    case 0x1A:                                                             /* LastKey: lastNote + (s8)b1 en los bordes del tope */
        if (rn(2)) {
            static const int bd[4] = {-1, 0, 127, 128};
            b1 = (uint32_t)(bd[rn(4)] - (int)rd8(tgt + 0x132)) & 0xFF;
        }
        break;
    case 0x09:                                                             /* SendKeyOff: a veces a una voz viva */
        if (rn(4)) {
            uint32_t j = rn(N), id = rd32(sv + j * MX_SVZ + 0xF4), m = id >> 8 & 0xFF, on = rd8(tgt + 0x131);
            if (id != 0xFFFFFFFFu && m >= on) b1 = m - on, b2 = id >> 16 & 0xFF, b3 = id >> 24;
        }
        break;
    }
    if (op == 0x02 || op == 0x03 || op == 0x06 || op == 0x0A || op == 0x13 || op == 0x28 || op == 0x08 || op == 0x25)
        if (rn(4)) b2 = rn(8) ? rn(16) : rn(0x100), b3 = 0;                /* id de macro pequeño (el stub de dataGetMacro lo resuelve) */
    if (rn(8) == 0) op |= 0x80;
    return op | b1 << 8 | b2 << 16 | b3 << 24;
}
static uint32_t mx_en_prog(void) { return mx_prog[rn(mx_nprog)] + 8 * rn(32); }
/* ==== RKO (19/11/26 07:25) — T8.12 (A): el mundo de las órdenes de T8.12 (al final de mx_macros, solo con ellas: mx_a12) ====
 * synthGlobalVariable y las locales de cada voz (pequeñas, en los bordes de s16, más allá de s16 —extsh—, iguales entre sí 1/8),
 * keyGroup pequeños (SetKeyGroup), mesgWrite (sin tope 1/8), lastVID, synthMessageCallback (el cb2 del arnés 3/4) y el MSTEP del papel
 * con los bytes de cada orden: *Select (escala 0 o negativa pequeña 1/8, isVar 0 1/2; las *AuxFX con i = para[1] >> 24 < 4 3/4 y studio
 * < 8 3/4), Portamento (modo 0-2 3/4), VarCalculation/IfVarCompare (variable o controlador 1/2 en cada operando; misma variable en los
 * dos lados de la comparación 1/4), SendMessage (byte 1 = 0 1/2; macro 0xFFFF 1/4 o la de una voz 1/2), GetVID y SetKeyGroup (grupo de
 * una voz 3/4, 0 1/8). op y cmp, con --arg (op:0:5:0 … op:4:5:4; cmp:0:2:0, cmp:1:2:1). */
#define MX_GVAR 0x8025CBF4u     /* s32 synthGlobalVariable[16] */
#define MX_MSGCB 0x80277B1Cu    /* SYNTH_MESSAGE_CALLBACK synthMessageCallback */
static uint32_t mx_var_val(void) {
    static const uint32_t X[] = {0, 1, 0xFFFFFFFFu, 0x7FFF, 0xFFFF8000u, 0x8000, 0xFFFF7FFFu, 0x7FFE, 0xFFFF8001u, 0x10000, 0x12345, 0xFFFF};
    uint32_t r = rn(4);
    return r == 0 ? X[rn(12)] : r == 1 ? rn(0x200) - 0x100 : r == 2 ? (uint32_t)(int32_t)(int16_t)rnd() : (uint32_t)rnd();
}
static void mx_macros12(uint32_t sv, uint32_t N, uint32_t tgt) {
    const char* t = pd_target.name;
    uint32_t st = role_val[R_XSTEP], p0 = (uint32_t)rnd(), p1 = (uint32_t)rnd();
    size_t lt = strlen(t);
    mx_a12_n = N;
    for (uint32_t k = 0; k < 16; k++) wr32(MX_GVAR + 4 * k, mx_var_val());
    for (uint32_t i = 0; i < N; i++) {
        uint32_t v = sv + i * MX_SVZ;
        for (uint32_t k = 0; k < 16; k++) wr32(v + 0xAC + 4 * k, rn(8) ? mx_var_val() : rd32(MX_GVAR + 4 * rn(16)));
        wr8(v + 0x106, rn(4) ? rn(4) : rn(0x100));
        wr8(v + 0x442, rn(8) ? rn(4) : rn(0x100));
        wr32(v + 0x108, (uint32_t)rnd());
    }
    wr32(MX_MSGCB, rn(4) ? cb_addr[CB_2] : 0);
    if (!st) return;
    if (lt > 10 && !strcmp(t + lt - 6, "Select")) {
        if (rn(8) == 0) p0 = (p0 & 0xFFFF) | (rn(2) ? 0 : 0xFFFF0000u);
        if (rn(2)) p1 &= 0xFFFF00FFu;
        else if (rn(4) == 0) p1 = (p1 & 0xFFFF00FFu) | 0x8000u;   /* RKO (19/11/26 07:56) — T8.12 (A): isVar = 0x80 (el byte entero) */
        if (strstr(t, "FXSelect")) {
            p1 = (p1 & 0x00FFFFFFu) | (rn(4) ? rn(4) : rn(0x100)) << 24;
            if (tgt) wr8(tgt + 0x11F, rn(4) ? rn(8) : rn(0x100));
        }
    } else if (!strcmp(t, "mcmdPortamento")) {
        p0 = (p0 & 0xFFFF00FFu) | (rn(4) ? rn(3) : rn(0x100)) << 8;
    } else if (!strcmp(t, "mcmdVarCalculation")) {
        if (rn(2)) p0 &= 0x00FFFFFFu;   /* operando 1: variable */
        if (rn(2)) p0 &= 0xFFFF00FFu;   /* destino: variable */
        if (rn(2)) p1 &= 0xFFFF00FFu;   /* operando 2: variable (con op 4, parte del inmediato) */
    } else if (!strcmp(t, "mcmdIfVarCompare")) {
        if (rn(2)) p0 &= 0xFFFF00FFu;   /* a: variable */
        if (rn(2)) p0 &= 0x00FFFFFFu;   /* b: variable */
        if (rn(4) == 0) p1 = (p1 & ~0xFFu) | (p0 >> 16 & 0xFF), p0 = (p0 & 0x00FFFFFFu) | (p0 & 0xFF00u) << 16;   /* la misma: igualdad */
        if (rn(2)) p1 &= 0xFFFF00FFu;   /* sin invertir */
    } else if (!strcmp(t, "mcmdSendMessage")) {
        uint32_t r = rn(4);
        if (rn(2)) p0 &= 0xFFFF00FFu;
        if (r == 0) p0 |= 0xFFFF0000u;
        else if (r < 3 && N) p0 = (p0 & 0xFFFF) | rd16(sv + rn(N) * MX_SVZ + 0x104) << 16;
    } else if (!strcmp(t, "mcmdGetVID")) {
        if (rn(2)) p0 &= 0xFF00FFFFu;
    } else if (!strcmp(t, "mcmdSetKeyGroup")) {
        uint32_t kg = rn(8) == 0 ? 0 : rn(4) && N ? rd8(sv + rn(N) * MX_SVZ + 0x106) : rn(0x100);
        p0 = (p0 & 0xFFFF00FFu) | kg << 8;
        if (rn(2)) p0 &= 0xFF00FFFFu;
    }
    wr32(st, p0), wr32(st + 4, p1);
}
static void mx_macros(void) {
    uint32_t sv = rd32(MX_SVOICE), N = rd8(MX_SINFO + 0x210), tgt = role_val[R_XSV];
    uint32_t act[64], na = 0, tq[64], nt = 0, rth = rn(4) ? rn(4) : (uint32_t)rnd(), rtl = (uint32_t)rnd();
    uint64_t rt = (uint64_t)rth << 32 | rtl, w[64];
    int tqa = pd_target.name && strstr(pd_target.name, "TimeQueueAdd") != NULL;
    wr32(MX_MACRT, rth), wr32(MX_MACRT + 4, rtl);
    wr8(MX_DBGSTEPS, rn(0x100));
    /* las notas de la voz del papel antes de los programas (SendKeyOff) */
    for (uint32_t i = 0; i < N; i++) {
        uint32_t v = sv + i * MX_SVZ;
        wr8(v + 0x131, rn(8) ? rn(0x80) : rn(0x100));
        wr16(v + 0x12E, rn(8) ? rn(0x80) : rn(0x10000));
    }
    mx_nprog = MX_NPROG;
    for (uint32_t k = 0; k < MX_NPROG; k++) {
        uint32_t a = m_alloc(MX_PLEN * 8);
        mx_prog[k] = a;
        for (uint32_t j = 0; j < MX_PLEN; j++) {
            wr32(a + j * 8, mx_paso(sv, N, tgt));
            wr32(a + j * 8 + 4, rn(4) ? rn(32) | (rn(2) ? 0 : rn(0x10000)) << 16 : (uint32_t)rnd());
            if ((rd32(a + j * 8) & 0x7F) == 0x65 && rn(2)) wr32(a + j * 8 + 4, (uint32_t)rnd());   /* para[1] s16 con signo */
        }
    }
    for (uint32_t i = 0; i < N; i++) {
        uint32_t v = sv + i * MX_SVZ, viva = rd32(v + 0xF4) != 0xFFFFFFFFu && (rd32(v + 0xF4) & 0xFFFFFF00u) != 0xFFFFFF00u;
        uint32_t st, r = rn(8);
        uint64_t wt = 0;
        if (rn(8) == 0) viva = !viva;
        wr32(v + 0x34, viva || rn(8) == 0 ? mx_prog[rn(mx_nprog)] : 0);
        wr32(v + 0x38, mx_en_prog());
        for (uint32_t c = 0; c < 4; c++) wr32(v + 0x6C + c * 8, mx_prog[rn(mx_nprog)]), wr32(v + 0x70 + c * 8, mx_en_prog());
        wr8(v + 0x8C, rn(8) ? rn(5) : rn(0x100));
        wr8(v + 0x8D, rn(4));
        for (uint32_t t = 0; t < 3; t++) {
            wr32(v + 0x50 + t * 4, rn(2) ? mx_prog[rn(mx_nprog)] : 0);
            wr32(v + 0x5C + t * 4, mx_en_prog());
        }
        wr8(v + 0x68, rn(4) ? rn(2) : rn(0x100));
        wr8(v + 0x440, rn(8) ? rn(5) : rn(0x100)), wr8(v + 0x441, rn(4));
        if (rn(4) == 0) wr32(v + 0x124, 0xFFFFFFFFu);
        if (rn(4)) wr32(v + 0x118, rd32(v + 0x118) & ~3u);
        if (rn(2)) wr32(v + 0x158, rn(0x7F0001));
        st = !viva ? (rn(8) ? 2 : rn(3)) : r < 3 ? 0 : r < 6 ? 1 : 2;
        if (tqa && v == tgt) st = 1;
        wr32(v + 0x4C, rn(16) ? st : (uint32_t)rnd());
        if (st == 1) {
            uint32_t q = rn(4);
            if (q == 0 && !(tqa && v == tgt)) wt = 0;
            else if (q == 1 && !(tqa && v == tgt)) wt = ~0ull;
            else {
                uint32_t d = rn(4);
                wt = d == 0 ? rt : d == 1 ? rt + 1 + rn(0x1000) : d == 2 ? rt - 1 - rn(0x1000) : rt + ((uint64_t)(rn(3)) << 32) - ((uint64_t)rn(3) << 32) + rn(0x100);
                if (nt && rn(8) == 0) wt = w[rn(nt)];   /* empate */
                if (!(tqa && v == tgt)) w[nt] = wt, tq[nt++] = v;
            }
        } else if (rn(16) == 0) {
            wt = rn(2) ? ~0ull : (uint64_t)rnd() << 32 | (uint32_t)rnd();   /* ruido: wait fuera de la cola */
        }
        wr32(v + 0x98, (uint32_t)(wt >> 32)), wr32(v + 0x9C, (uint32_t)wt);
        if (st == 0) act[na++] = v;
        wr32(v + 0x3C, (uint32_t)rnd()), wr32(v + 0x40, (uint32_t)rnd());   /* fuera de las listas: basura */
        wr32(v + 0x44, (uint32_t)rnd()), wr32(v + 0x48, (uint32_t)rnd());
    }
    /* macActiveMacroRoot (orden al azar) y macTimeQueueRoot (ordenada por wait, estable) */
    mx_barajar(act, na);
    for (uint32_t k = 0; k < na; k++) wr32(act[k] + 0x40, k ? act[k - 1] : 0), wr32(act[k] + 0x3C, k + 1 < na ? act[k + 1] : 0);
    wr32(MX_ACTROOT, na ? act[0] : 0);
    for (uint32_t k = 1; k < nt; k++)
        for (uint32_t j = k; j > 0 && w[j - 1] > w[j]; j--) {
            uint64_t t = w[j]; w[j] = w[j - 1], w[j - 1] = t;
            uint32_t u = tq[j]; tq[j] = tq[j - 1], tq[j - 1] = u;
        }
    for (uint32_t k = 0; k < nt; k++) wr32(tq[k] + 0x48, k ? tq[k - 1] : 0), wr32(tq[k] + 0x44, k + 1 < nt ? tq[k + 1] : 0);
    wr32(MX_TQROOT, nt ? tq[0] : 0);
    /* el cstep estático y los papeles */
    wr32(MX_CSTEP, mx_paso(sv, N, tgt)), wr32(MX_CSTEP + 4, rn(4) ? rn(32) | rn(0x10000) << 16 : (uint32_t)rnd());
    role_val[R_XSTEP] = rn(4) ? MX_CSTEP : mx_en_prog();
    role_val[R_XMST] = rn(8) ? rn(3) : (uint32_t)rnd();
    /* RKO (19/11/26 02:29) — T8.11 (C): solo con DoSetPitch (no gasta azar en las demás): sInfo y playFrq de la voz del papel coherentes
     * (24 bits bajos: frecuencia de la muestra < 2^20 y la de reproducción igual 1/8, octavas exactas 1/8 —el bucle de kf lee antes de
     * la tabla—, si no una razón de 2^-12 a 2^11 sin dar la vuelta en << 12); el byte alto de sInfo, la nota base. Al azar, el bucle sin
     * tope de kf recorrería la memoria. */
    if (pd_target.name && strcmp(pd_target.name, "DoSetPitch") == 0 && tgt) {
        static const uint32_t fq[] = {32000, 22050, 16000, 44100, 11025, 48000};
        uint32_t of = rn(4) ? fq[rn(6)] : 1 + rn(0xFFFFF), r = rn(8), f;
        if (r == 0) f = of;
        else if (r == 1) {
            uint32_t k = 1 + rn(3);
            f = rn(2) ? of << k : of >> k;
            if (f == 0 || f > 0xFFFFF) f = of;
        } else {
            uint32_t e = rn(23);
            f = (uint32_t)(((uint64_t)of * ((1ull << e) + rn(1u << e))) >> 12);
            if (f == 0) f = 1;
            if (f > 0xFFFFF) f = 0xFFFFF;
        }
        if (rn(8) == 0) {   /* la mayor ≥ 2^20 (hasta 24 bits): << 12 da la vuelta, con la menor ≤ sus 20 bits bajos (la razón sigue ≥ 1) */
            uint32_t big = (0x100000 + rn(0xF00000)) | 1, lo = 1 + rn(big & 0xFFFFF);
            uint32_t q = rn(4);
            if (q == 0) of = f = big;   /* iguales con el bit 23 (la máscara de 24 bits) */
            else if (q & 1) of = big, f = lo; else f = big, of = lo;
        }
        wr32(tgt + 0x124, (rn(2) ? rn(0x30) : rn(0x100)) << 24 | of);   /* nota base pequeña 1/2: key == oKey en la rama de abajo */
        wr32(tgt + 0x128, rn(0x100) << 24 | f);
    }
    /* RKO (19/11/26 02:31) — T8.11 (C): solo con las órdenes que leen una curva (no gasta azar en las demás): el id de curva del cstep del
     * papel es uno «interesante» de dataCurveTab (mx_pick_id) 3/4; en las de volumen, 0xFFFF (sin curva) 1/8. SetADSR/SetPitchADSR:
     * (para[0] >> 8) & 0xFFFF; ScaleVolume/Envelope/FadeIn: byte alto de para[0] | byte bajo de para[1] << 8. */
    if (pd_target.name && role_val[R_XSTEP]) {
        const char* t = pd_target.name;
        uint32_t st = role_val[R_XSTEP], p0 = rd32(st), p1 = rd32(st + 4);
        if (!strcmp(t, "mcmdSetADSR") || !strcmp(t, "mcmdSetPitchADSR")) {
            if (rn(4)) wr32(st, (p0 & 0xFF0000FFu) | (mx_pick_id(4) & 0xFFFF) << 8);
            if (!strcmp(t, "mcmdSetPitchADSR"))   /* rango (s8, 0 1/4) y centésimas (s8) de para[1] */
                wr32(st + 4, (p1 & 0xFFFF0000u) | rn(0x100) << 8 | (rn(4) ? rn(0x100) : 0));
            /* la curva DLS (20 B little-endian) del id: ascale/dscale = 0x80000000 («sin escala», lo normal en un banco) 1/2 cada una */
            uint32_t id = rd32(st) >> 8 & 0xFFFF, n = rd16(MX_CURVENUM);
            for (uint32_t i = 0; i < n && i < 2048; i++) {
                uint32_t d = rd32(MX_CURVE + i * 8);
                if (rd16(MX_CURVE + i * 8 + 4) != id || !GMEM_IN_WINDOW(d) || !GMEM_IN_WINDOW(d + 19)) continue;
                for (uint32_t k = 12; k <= 16; k += 4)
                    if (rn(2)) wr8(d + k, 0), wr8(d + k + 1, 0), wr8(d + k + 2, 0), wr8(d + k + 3, 0x80);
                break;
            }
        } else if (!strcmp(t, "mcmdScaleVolume") || !strcmp(t, "mcmdEnvelope") || !strcmp(t, "mcmdFadeIn")) {
            uint32_t r = rn(8), id = r == 0 ? 0xFFFF : r < 7 ? mx_pick_id(4) & 0xFFFF : p0 >> 24 | (p1 & 0xFF) << 8;
            wr32(st, (p0 & 0x00FFFFFFu) | (id & 0xFF) << 24), wr32(st + 4, (p1 & 0xFFFFFF00u) | id >> 8);
            /* el byte 1 de para[1] (volumen original / ms): 0x80 1/8; y en ScaleVolume, 1/8 a ras del tope (escala 127, volumen
             * 0x7F0000 - byte 2 << 16 + 0..2: la suma da 0x7F0000-0x7F0002; o 0x7E0000-0x7EFFFF) */
            p1 = rd32(st + 4);
            if (rn(8) == 0) wr32(st + 4, (p1 & 0xFFFF00FFu) | 0x8000);
            if (!strcmp(t, "mcmdScaleVolume") && rn(8) == 0 && tgt) {
                p0 = rd32(st), p1 = rd32(st + 4);
                wr32(st, (p0 & 0xFFFF00FFu) | 0x7F00), wr32(st + 4, p1 & 0xFFFF00FFu);
                wr32(tgt + 0x158, (rn(2) ? 0x7F0000u + rn(3) : 0x7E0000u + rn(0x10000)) - (p0 & 0xFF0000u));   /* o en el tramo 0x7E de la curva */
            }
        }
    }
    /* T8.11 (A): las CHANNEL_DEFAULTS que devuelve el stub de inpGetChannelDefaults (pbRange y los lpf* desalineados) */
    mx_chdef = m_alloc(64 * 9);
    for (uint32_t k = 0; k < 64 * 9; k++) wr8(mx_chdef + k, rn(0x100));
    if (mx_a12) mx_macros12(sv, N, tgt);   /* T8.12 (A): solo con las órdenes de T8.12 */
}
/* ==== RKO (19/11/26 07:27) — T8.12 (C): modo musyx, el mundo MIDI (snd_midictrl.c: los controladores inp*) ====
 * Al final de world_musyx (tras mx_macros: no mueve el azar de lo anterior). Los arrays del .bss de snd_midictrl con valores de verdad:
 * midi_ctrl[8][16][134] y fx_ctrl[64][134] (7 bits; 8 bits 1/16; las RPN de cada canal en 100/101: 0, 0x7F7D, 0x7F7E u otra), los
 * valores por defecto de canal (pbRange 0-24 y bordes; lpf* de 14 bits con bordes 0/0x3FFF), las banderas sucias globales (bit 31 y
 * los 8 de los auxiliares), las últimas notas y los lpf por defecto. En cada voz (sin tocar lo de mx_voces/mx_macros: midi y midiSet
 * siguen siendo los de mx_voces, válidos o 0xFF), las 15 entradas CTRL_DEST (0x224 + 0x24·k) con 0-4 fuentes (a veces más), combine
 * 0-3 (0 en la primera 3/4; el bit 0x10 de variable y 4-15 a veces), controladores «interesantes» (con signo 1/10/128/131/160/161,
 * nota/volumen/tiempo 162-164, 0x40-0x45, 0x60-0x65, 14 bits 0x80/0x81/0x84/0x85) y escalas (0x10000, negativas, topes); LFO, volumen
 * original, macStartTime cerca de synthRealTime y midiDirtyFlags (estas dos solo sin mxvol, que ya las pone). inpAuxA/inpAuxB igual.
 * Papeles (SOLO cuando la función bajo prueba es inp* o _GetInputValue; mode_setup): mxctrl, mxchan y mxset (el par canal/juego de una
 * voz viva 1/2), mxval, mxsv2 (otra voz), mxcdest (una entrada de la voz del papel 1/2, de inpAuxA/B 1/4, suelta 1/4), mxscale,
 * mxcomb, mxstudio, mxindex y mxbool (isVar, coldReset). */
#define MX_GDIRTY 0x8026D198u   /* u32 inpGlobalMIDIDirtyFlags[8][16] */
#define MX_MCTRL 0x8026D398u    /* u8 midi_ctrl[8][16][134] */
#define MX_CHDEFS 0x80271698u   /* CHANNEL_DEFAULTS inpChannelDefaults[8][16] (9 B) */
#define MX_FCTRL 0x80271B18u    /* u8 fx_ctrl[64][134] */
#define MX_FXCHDEF 0x80273C98u  /* CHANNEL_DEFAULTS inpFXChannelDefaults[64] */
#define MX_MLAST 0x80273ED8u    /* u8 midi_lastNote[8][16] */
#define MX_FLAST 0x80273F58u    /* u8 fx_lastNote[64] */
#define MX_LPFHI 0x80277C38u
#define MX_LPFLO 0x80277C3Cu
#define MX_AUXB 0x8025CC34u     /* CTRL_DEST inpAuxB[8][4] (0x24 B) */
#define MX_AUXA 0x8025D0B4u
#define MX_SRT 0x80277B28u      /* u64 synthRealTime */
static int mx_es_inp(void) {
    const char* t = pd_target.name;
    return t && (!strncmp(t, "inp", 3) || strstr(t, "_GetInputValue"));   /* (gnames.h: guest__GetInputValue_801F9178) */
}
static uint32_t mx_ctrl_int(void) {   /* un controlador «interesante» */
    static const uint8_t k[] = {1, 10, 128, 131, 160, 161, 162, 163, 164, 7, 11, 64, 65, 0x45, 0x46, 0x3F, 0x5F, 0x60, 0x65, 0x66,
                                129, 130, 132, 133, 134, 0x9F, 0xA2, 0xA4, 0xA5, 6, 38, 96, 97, 100, 101, 91, 93, 0x4F, 0x1F};
    uint32_t r = rn(8);
    return r < 4 ? k[rn(sizeof k)] : r < 6 ? rn(0x86) : r == 6 ? 0x80 + rn(9) : rn(0x100);
}
static uint32_t mx_escala(void) {
    uint32_t r = rn(8);
    return r < 3 ? 0x10000u : r == 3 ? rn(0x20000) : r == 4 ? (uint32_t)-(int32_t)rn(0x20000) : r == 5 ? (rn(2) ? 0x7FFFFFFFu : 0x80000000u)
         : r == 6 ? rn(0x100) : (uint32_t)rnd();
}
static void mx_cdest(uint32_t d) {   /* una CTRL_DEST (0x24 B: 4 fuentes de 8 B, oldValue +0x20, numSource +0x22) */
    uint32_t r = rn(8), n = r < 6 ? 1 + rn(4) : r == 6 ? 0 : 5 + rn(4);
    for (uint32_t k = 0; k < 4; k++) {
        uint32_t c = rn(4) ? rn(4) : rn(0x20);
        if (k == 0 && rn(4)) c = rn(8) ? 0 : 0x10;
        wr8(d + k * 8, mx_ctrl_int());
        wr8(d + k * 8 + 1, rn(8) ? c : rn(0x100));
        wr16(d + k * 8 + 2, 0);
        wr32(d + k * 8 + 4, mx_escala());
    }
    wr16(d + 0x20, rn(4) ? rn(0x4000) : rn(0x10000));
    wr8(d + 0x22, n);
}
static void mx_chdefs(uint32_t a) {   /* una CHANNEL_DEFAULTS (9 B, lpf desalineados) */
    static const uint32_t pb[] = {0, 1, 23, 24, 25, 0xFF};
    static const uint32_t lb[] = {0, 1, 0x1FF, 0x200, 0x3FFE, 0x3FFF, 0x4000, 0xFFFFFFFFu};
    wr8(a, rn(4) ? rn(25) : pb[rn(sizeof pb / sizeof pb[0])]);
    for (uint32_t k = 0; k < 2; k++) {
        uint32_t v = rn(4) ? rn(0x4000) : rn(2) ? lb[rn(sizeof lb / sizeof lb[0])] : (uint32_t)rnd();
        wr8(a + 1 + 4 * k, v >> 24), wr8(a + 2 + 4 * k, v >> 16), wr8(a + 3 + 4 * k, v >> 8), wr8(a + 4 + 4 * k, v);
    }
}
static void mx_ctrls(uint32_t c) {   /* los 134 controladores de un canal */
    static const uint32_t rp[][2] = {{0, 0}, {0x7D, 0x7F}, {0x7E, 0x7F}, {0x7F, 0x7F}, {0x7C, 0x7F}};
    for (uint32_t k = 0; k < 134; k++) wr8(c + k, rn(16) ? rn(0x80) : rn(0x100));
    if (rn(8)) {
        uint32_t r = rn(5);
        wr8(c + 100, rp[r][0]), wr8(c + 101, rp[r][1]);
    }
    if (rn(4) == 0) wr8(c + 0x40 + rn(6), rn(2) ? 0x3F : 0x40);
}
static void mx_entradas(void) {
    uint32_t sv = rd32(MX_SVOICE), N = rd8(MX_SINFO + 0x210), rth, rtl;
    for (uint32_t k = 0; k < 8 * 16; k++) {
        mx_ctrls(MX_MCTRL + k * 134);
        mx_chdefs(MX_CHDEFS + k * 9);
        wr32(MX_GDIRTY + k * 4, rn(4) ? rn(0x100) : rn(2) ? 0x80000000u | rn(0x100) : (uint32_t)rnd());
        wr8(MX_MLAST + k, rn(4) ? rn(0x80) : rn(2) ? 0xFF : rn(0x100));
    }
    for (uint32_t k = 0; k < 64; k++) {
        mx_ctrls(MX_FCTRL + k * 134);
        mx_chdefs(MX_FXCHDEF + k * 9);
        wr8(MX_FLAST + k, rn(4) ? rn(0x80) : rn(2) ? 0xFF : rn(0x100));
    }
    wr32(MX_LPFLO, rn(4) ? 80 : (uint32_t)rnd());
    wr32(MX_LPFHI, rn(4) ? 16000 : (uint32_t)rnd());
    for (uint32_t k = 0; k < 32; k++) mx_cdest(MX_AUXA + k * 0x24), mx_cdest(MX_AUXB + k * 0x24);
    if (!mx_vol) wr32(MX_SRT, rn(4) ? rn(4) : (uint32_t)rnd()), wr32(MX_SRT + 4, (uint32_t)rnd());
    rth = rd32(MX_SRT), rtl = rd32(MX_SRT + 4);
    for (uint32_t i = 0; i < N; i++) {
        uint32_t v = sv + i * MX_SVZ, r = rn(8);
        uint64_t rt = (uint64_t)rth << 32 | rtl, st;
        for (uint32_t k = 0; k < 15; k++) mx_cdest(v + 0x224 + k * 0x24);
        wr16(v + 0x1C8, (uint32_t)rnd()), wr16(v + 0x1D4, (uint32_t)rnd());
        wr8(v + 0x1D8, rn(2)), wr8(v + 0x1D9, rn(2)), wr8(v + 0xA8, rn(2));
        wr32(v + 0x15C, rn(2) ? rn(0x7F0001) : (uint32_t)rnd());
        /* macStartTime: (synthRealTime - macStartTime) >> 8 por debajo de 0x3FFF 1/2, por encima 1/4, en el futuro 1/8, al azar 1/8 */
        st = r < 4 ? rt - rn(0x400000) : r < 6 ? rt - 0x3FFF00 - 1 - rn(0x10000000) : r == 6 ? rt + 1 + rn(0x10000) : rnd();
        wr32(v + 0x90, (uint32_t)(st >> 32)), wr32(v + 0x94, (uint32_t)st);
        if (!mx_vol) wr32(v + 0x220, rn(4) ? (uint32_t)rnd() : rn(2) ? 0x7FFF : 0);
    }
    if (!mx_es_inp()) return;   /* los papeles, solo para mis funciones (no gastan azar en las demás) */
    if (!strcmp(pd_target.name, "inpInit") && rn(2)) role_val[R_XSV] = 0;   /* inpInit(NULL): los auxiliares y las banderas globales */
    if (strstr(pd_target.name, "_GetInputValue") && rn(4) == 0) role_val[R_XSV] = 0;   /* sin voz (los auxiliares de inpGetAuxA/B) */
    /* las RPN de midi_ctrl[0xFF][canal] (fuera del array, en dram_image de hw_dolphin): las leen las RPN de inpSetMidiCtrl con juego 0xFF */
    for (uint32_t ch = 0; ch < 16; ch++)
        if (rn(2)) wr8(MX_MCTRL + 0xFF * 0x860 + ch * 134 + 100, rn(2) ? 0x7D : 0x7E), wr8(MX_MCTRL + 0xFF * 0x860 + ch * 134 + 101, 0x7F);
    {
        uint32_t r = rn(4), j = rn(N ? N : 1), v = sv + j * MX_SVZ;
        uint32_t m = rd8(v + 0x121), s = rd8(v + 0x122);
        if (r < 2 && N) role_val[R_XCHAN] = m, role_val[R_XSET] = s;   /* el par de una voz (también 0xFF) */
        else {
            role_val[R_XCHAN] = rn(8) ? rn(16) : rn(8) ? 0xFF : rn(0x100);
            role_val[R_XSET] = rn(4) ? rn(8) : rn(4) ? 0xFF : rn(0x100);
        }
    }
    role_val[R_XCTRL] = mx_ctrl_int();
    {
        static const uint32_t bv[] = {0, 1, 24, 25, 0x7F, 0x80, 0xFF, 0x3FFF, 0x4000, 0x7FFF, 0x8000, 0xFFFF};
        uint32_t r = rn(8);
        role_val[R_XVAL] = r < 3 ? rn(0x80) : r < 5 ? rn(0x4000) : r == 5 ? bv[rn(sizeof bv / sizeof bv[0])] : r == 6 ? rn(0x100) : (uint32_t)rnd();
    }
    role_val[R_XSV2] = N ? sv + rn(N) * MX_SVZ : role_val[R_XSV];
    {
        uint32_t r = rn(4), tgt = role_val[R_XSV];
        if (r < 2 && tgt) role_val[R_XCDEST] = tgt + 0x224 + rn(15) * 0x24;
        else if (r == 2) role_val[R_XCDEST] = (rn(2) ? MX_AUXA : MX_AUXB) + rn(32) * 0x24;
        else role_val[R_XCDEST] = m_alloc(0x24), mx_cdest(role_val[R_XCDEST]);
    }
    role_val[R_XSCALE] = mx_escala();
    role_val[R_XCOMB] = rn(4) ? rn(4) : rn(0x100);
    role_val[R_XSTUDIO] = rn(8) ? rn(8) : rn(0x100);
    role_val[R_XINDEX] = rn(8) ? rn(4) : rn(0x100);
    role_val[R_XBOOL] = rn(8) ? rn(2) : (uint32_t)rnd();
}
static uint32_t mx_prog_de(uint32_t id) {   /* por el id y la semilla del caso: igual en los dos lados y en cada llamada */
    uint64_t h = card_h(case_seed ^ 0x6D6163ull, id);
    if (!mx_nprog || h % 8 == 0) return 0;
    return mx_prog[(h >> 3) % mx_nprog];
}
/* ==== RKO (19/11/26 07:28) — T8.12 (B): el mundo de las envolventes ADSR y de la API (al final de world_musyx, solo con mx_b12) ====
 * Un ADSR_VARS (0x28 B) con modo lineal 6/16, DLS 9/16, otro 1/16; estado 0-4 (otro 1/16); cnt 1 a menudo (adsrHandle llega a
 * salChangeADSRState); volumen, índice y paso en su rango, en los topes, 0, negativos y 0x80000000 (las vueltas de neg/srawi); tiempos 0
 * 1/4; sLevel 0, 0xC1, < 0xC1, > 0xC1 (subfic negativo) y 0xFFFF; aMode 0/1/otro. Los argumentos de la API: estudio, MIDI, callbacks,
 * modo de salida y numPara (con --va de 3 pares). */
static uint32_t mx_adsr_t(void) {   /* aTime/dTime/rTime */
    uint32_t r = rn(4);
    return r == 0 ? 0 : r == 1 ? 1 + rn(0x100) : r == 2 ? rn(0x10000) : (uint32_t)rnd();
}
static void mx_adsr(void) {
    uint32_t a = m_alloc(0x28), r;
    r = rn(16);
    wr8(a + 0x0, r < 6 ? 0 : r < 15 ? 1 : 2 + rn(254));
    wr8(a + 0x1, rn(16) ? rn(5) : 5 + rn(251));
    r = rn(8);
    wr32(a + 0x4, r < 3 ? 1 : r < 5 ? 2 + rn(16) : r < 7 ? rn(0x10000) : (uint32_t)rnd());
    r = rn(8);
    wr32(a + 0x8, r < 4 ? rn(0x7FFF0001u) : r == 4 ? 0 : r == 5 ? 0x7FFF0000u : r == 6 ? (rn(2) ? 0x80000000u : 0xFFFF0000u) : (uint32_t)rnd());
    r = rn(8);
    wr32(a + 0xC, r < 4 ? rn(0xC10001u) : r == 4 ? 0 : r == 5 ? 0xC10000u
                   : r == 6 ? (rn(2) ? 0u - rn(0x1000000) : rn(0xC2) << 16 | 0x8000) : (uint32_t)rnd());   /* mitad baja 0x8000: el redondeo */
    r = rn(8);
    wr32(a + 0x10, r < 3 ? rn(0x10000000) : r < 6 ? 0u - rn(0x10000000) : r == 6 ? 0 : (rn(2) ? 0x80000000u : (uint32_t)rnd()));
    wr32(a + 0x14, mx_adsr_t());
    wr32(a + 0x18, mx_adsr_t());
    r = rn(8);
    wr16(a + 0x1C, r < 2 ? 0 : r == 2 ? 0xC1 : r == 3 ? 1 + rn(2) : r == 4 ? rn(0xC2) :   /* 1-2: sLevel != 0 frente a > 1 (mutación) */ r == 5 ? 0xC2 + rn(0x100) : r == 6 ? 0xFFFF : rn(0x10000));
    wr32(a + 0x20, mx_adsr_t());
    wr16(a + 0x24, rn(0x10000));
    wr8(a + 0x26, rn(2) ? 0 : rn(4) ? 1 : rn(0x100));
    role_val[R_XADSR] = a;
    role_val[R_XRT] = mx_adsr_t();
    r = rn(8);
    role_val[R_XTC] = r == 0 ? 0 : r < 5 ? (uint32_t)((int32_t)rn(2 * 8 * 1200 * 65536u) - 8 * 1200 * 65536) : r < 7 ? (uint32_t)rnd()
                    : (rn(2) ? 0x7FFFFFFFu : 0x80000000u);
    role_val[R_XOUT] = m_alloc(4);
    role_val[R_XOUT2] = m_alloc(4);
    role_val[R_XNPARA] = rn(4);
    role_val[R_XAUX] = rn(4) ? (rn(2) ? m_alloc(0x10) : (uint32_t)rnd()) : 0;
    role_val[R_XMIDI] = rn(2) ? 0xFF : rn(0x100);
    role_val[R_XOMODE] = rn(8) ? rn(4) : (uint32_t)rnd();
    role_val[R_XAST] = rn(4) ? rn(8) : rn(0x100);
    role_val[R_XAUX2] = rn(4) ? (rn(2) ? m_alloc(0x10) : (uint32_t)rnd()) : 0;
    role_val[R_XMIDI2] = rn(2) ? 0xFF : rn(0x100);
}

/* RKO (19/11/26 10:08) — T8.13 (A): el mundo de la DSP de hw_dspctrl.c (al final de world_musyx, solo con mx_dsp_on: no mueve el azar de
 * lo anterior). dspVoice (las 64 de T8.9 o nuevas) con cada voz coherente: _PB propio, patchData de 0x80, itdBuffer, la muestra de cada
 * tipo (0-6, otro 1/16) con su SNDADPCMinfo/DSPADPCMplusInfo en extraData, bucle o no, posición frente a la longitud, changed[0..4] con
 * los bits que lee salBuildCommandList, volúmenes con ceros e iguales, estados 0/1/2 (otro 1/16), postBreak/startupBreak, singleOffset
 * 0 o 1-4, virtualSampleID -1 1/2. dspStudio[salMaxStudioNum] (1-8): activos 3/4, tipo STD/DPL2 (otro 1/8), maestro, entradas 0-7 (a
 * veces más, para la orden MORE), auxiliares A/B con o sin callback, spb, búferes main/auxA/auxB, listas voiceRoot (next/prev) y
 * alienVoiceRoot (nextAlien) sin ciclos ni voces repetidas. La lista de órdenes (dspCmdList, 0x3000 B), salFrame/salAuxFrame (a veces
 * fuera de rango), HRTF, compresor, dspSurround, el búfer cero de la ARAM y __OSBusClock (0x800000F8; 162 MHz 7/8). */
#define MX_DSPSTUDIO 0x8026B8B8u   /* DSPstudioinfo[8], 0xBC B */
#define MX_DSPZERO 0x80277BD8u     /* dspARAMZeroBuffer */
#define MX_DSPCMDLL 0x80277BDCu    /* dspCmdLastLoad, LastBase +4, LastSize +8 (u16), CurBase +0xC, MaxPtr +0x10, Ptr +0x14, FirstSize +0x18 */
#define MX_DSPCMDLIST 0x80277BF8u
#define MX_DSPCOMP 0x80277BFCu
#define MX_DSPHRTF 0x80277C00u
#define MX_DSPSURR 0x80277C08u
#define MX_SALMAXST 0x80277C41u
#define MX_SALNV 0x80277C42u
#define MX_SALAUX 0x80277C43u
#define MX_SALFRAME 0x80277C44u
static uint32_t mx_dsp_vol(void) {   /* u16 de volumen: 0 1/3, pequeño, grande, cualquiera */
    uint32_t r = rn(8);
    return r < 3 ? 0 : r < 5 ? rn(0x200) : r < 7 ? 0x7000 + rn(0x1000) : rn(0x10000);
}
static void mx_dsp(void) {
    uint32_t dv = rd32(MX_DSPVOICE), nst, perm[64], np = 0, pi = 0;
    if (!dv) dv = m_alloc(0xF8 * 64), wr32(MX_DSPVOICE, dv);
    wr8(MX_SALNV, 64);
    for (uint32_t i = 0; i < 64; i++) perm[i] = i;
    for (uint32_t i = 64; i > 1; i--) {
        uint32_t j = rn(i), t = perm[i - 1];
        perm[i - 1] = perm[j], perm[j] = t;
    }
    /* las voces */
    for (uint32_t i = 0; i < 64; i++) {
        uint32_t v = dv + i * 0xF8, pb = m_alloc(0xC4), ct, r, ext;
        for (uint32_t o = 0; o < 0xC4; o += 2) wr16(pb + o, rn(4) ? rn(0x10000) : 0);
        wr16(pb + 0x8, rn(16) ? rn(3) : rn(0x10000));                         /* srcSelect (índice de dspSRCCycles) */
        wr16(pb + 0xC, rbits(0x7FFF, 2));                                      /* mixerCtrl */
        wr16(pb + 0xA6, rn(4) ? rn(3) : rn(0x10000));                         /* src.ratioHi: 0, 1, otro */
        wr16(pb + 0xBA, rn(4) ? rn(2) : rn(0x10000));                         /* lpf.flag */
        wr16(pb + 0xC2, rn(2) ? 0 : rn(0x10000));                             /* streamLoopCnt */
        for (uint32_t o = 0x12; o < 0x36; o += 2) wr16(pb + o, mx_dsp_vol()); /* mix */
        wr32(v + 0x0, pb);
        wr32(v + 0x4, m_alloc(0x80));                                          /* patchData */
        wr32(v + 0x8, m_alloc(0x40));                                          /* itdBuffer */
        wr32(v + 0xC, 0), wr32(v + 0x10, 0), wr32(v + 0x14, 0);
        wr32(v + 0x18, (uint32_t)rnd());                                       /* mesgCallBackUserValue */
        wr32(v + 0x1C, rn(0x100));                                             /* prio */
        wr32(v + 0x20, (uint32_t)rnd());
        for (uint32_t s = 0; s < 5; s++) {                                     /* changed[s]: cada bit 1/3; pitch[s] */
            static const uint32_t B[] = {1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800};
            uint32_t c = 0;
            for (int b = 0; b < 12; b++)
                if (rn(3) == 0) c |= B[b];
            if (rn(4) == 0) c = 0;
            if (rn(16) == 0) c |= (uint32_t)rnd() & 0xFFFFF000u;
            wr32(v + 0x24 + 4 * s, c);
            wr32(v + 0x38 + 4 * s, rn(4) ? rn(0x40000) : (uint32_t)rnd());
        }
        for (uint32_t k = 0; k < 9; k++) {                                     /* vol* y lastVol* (iguales 1/4) */
            uint32_t x = mx_dsp_vol(), y = rn(4) == 0 ? x : rn(2) ? (x + rn(0x140) - 0xA0) & 0xFFFF : mx_dsp_vol();
            wr16(v + 0x4C + 2 * k, x);
            wr16(v + 0x5E + 2 * k, y);
        }
        wr16(v + 0x70, rn(0x10000));                                           /* smp_id */
        /* la muestra */
        r = rn(16);
        ct = r < 15 ? rn(7) : rn(0x100);
        wr32(v + 0x74, (uint32_t)rnd());
        wr32(v + 0x78, rn(8) ? rn(0x1000000) : (uint32_t)rnd());              /* addr (ARAM) */
        ext = m_alloc(0x28 + 6 * 64);
        for (uint32_t o = 0; o < 0x28 + 6 * 64; o += 2) wr16(ext + o, rn(0x10000));
        wr32(v + 0x7C, ext);                                                   /* extraData */
        wr32(v + 0x80, rn(4) ? rn(14 * 60) : rn(8) ? rn(0x10000) : 0);         /* offset (ADPCM+: bloque < 61) */
        if (ct == 1 && rd32(v + 0x80) >= 14 * 60) wr32(v + 0x80, rn(14 * 60));
        r = rn(8);
        wr32(v + 0x84, r < 5 ? 1 + rn(0x10000) : r < 7 ? rn(0x100) : (uint32_t)rnd());   /* length */
        r = rn(3);
        wr32(v + 0x8C, r == 0 ? 0 : r == 1 ? 1 + rn(0x8000) : (uint32_t)rnd());           /* loopLength (0: sin bucle) */
        wr32(v + 0x88, rn(4) ? rn(rd32(v + 0x84) + 1) : (uint32_t)rnd());                 /* loop */
        wr8(v + 0x90, ct);
        wr32(v + 0x94, rn(8) ? rn(0x1000000) : (uint32_t)rnd());              /* vSampleInfo.loopBufferAddr */
        wr32(v + 0x98, rn(4) ? 0 : rn(2) ? 1 + rn(0x1000) : (uint32_t)rnd()); /* loopBufferLength */
        wr8(v + 0x9C, rn(2) ? 0 : rn(4) ? 1 : rn(0x100));                     /* inLoopBuffer */
        wr8(v + 0xA0, rn(0x100));                                              /* streamLoopPS */
        for (uint32_t o = 0xA4; o < 0xCC; o += 4) wr32(v + o, (uint32_t)rnd());   /* adsr (stub) */
        wr32(v + 0xB4, rn(2) ? 0 : (uint32_t)rnd());                          /* adsr.currentDelta */
        wr16(v + 0xCC, rn(8) ? rn(3) : rn(0x10000));                          /* srcTypeSelect */
        wr16(v + 0xCE, rn(8) ? rn(3) : rn(0x10000));                          /* srcCoefSelect */
        wr16(v + 0xD0, rn(0x10000)), wr16(v + 0xD2, rn(0x10000));             /* itdShiftL/R */
        wr8(v + 0xD4, rn(2) ? 0 : rn(4) ? 1 : rn(0x100));                     /* filter.on */
        wr16(v + 0xD6, rn(0x10000)), wr16(v + 0xD8, rn(0x10000));             /* coefA/B */
        r = rn(16);
        wr8(v + 0xDA, r < 10 ? 0 : r < 15 ? 1 + rn(4) : rn(8));               /* singleOffset (mix_start) */
        r = rn(4);                                                             /* playInfo.posHi frente a length */
        wr32(v + 0xDC, r == 0 ? rd32(v + 0x84) : r == 1 ? rd32(v + 0x84) - 1 : r == 2 ? rn(rd32(v + 0x84) + 1) : (uint32_t)rnd());
        wr32(v + 0xE0, (uint32_t)rnd()), wr32(v + 0xE4, (uint32_t)rnd());
        wr32(v + 0xE8, (uint32_t)rnd());                                       /* lastUpdate */
        wr32(v + 0xEC, rn(2) ? 0xFFFFFFFFu : rn(4) ? rn(0x100) : (uint32_t)rnd());   /* virtualSampleID */
        r = rn(16);
        wr8(v + 0xF0, r < 4 ? 0 : r < 9 ? 1 : r < 15 ? 2 : rn(0x100));        /* state */
        wr8(v + 0xF1, rn(4) ? 0 : rn(4) ? 1 : rn(0x100));                     /* postBreak */
        wr8(v + 0xF2, rn(2) ? 0 : rn(4) ? 1 : rn(0x100));                     /* startupBreak */
        wr8(v + 0xF3, rn(8));                                                  /* studio */
        wr32(v + 0xF4, rn(4) ? rn(0x100) : 0x80000000u | (uint32_t)rnd());     /* flags (bit 31: ITD) */
    }
    /* los estudios */
    nst = rn(8) ? 1 + rn(8) : 1 + rn(2);
    wr8(MX_SALMAXST, nst);
    for (uint32_t s = 0; s < 8; s++) {
        uint32_t st = MX_DSPSTUDIO + s * 0xBC, spb = m_alloc(0x36), r, nin, nv;
        for (uint32_t o = 0; o < 0x36; o += 2) wr16(spb + o, rn(0x10000));
        for (uint32_t o = 0; o < 0xBC; o += 4) wr32(st + o, (uint32_t)rnd());
        wr32(st + 0x0, spb);
        for (uint32_t o = 0x28; o < 0x48; o += 4) wr32(st + o, 0x80400000u + 0x20 * rn(0x10000));   /* main[2], auxA[3], auxB[3] */
        r = rn(8);
        wr8(st + 0x50, r < 6 ? 1 : r == 6 ? 0 : rn(0x100));                    /* state (1 = activo) */
        wr8(st + 0x51, rn(2) ? 0 : rn(4) ? 1 : rn(0x100));                    /* isMaster */
        r = rn(16);
        nin = r < 4 ? 0 : r < 13 ? 1 + rn(3) : r < 15 ? rn(8) : 8 + rn(8);
        wr8(st + 0x52, nin);                                                   /* numInputs */
        r = rn(8);
        wr32(st + 0x54, r < 4 ? 0 : r < 7 ? 1 : rn(4) ? 2 + rn(2) : (uint32_t)rnd());   /* type: STD, DPL2, otro */
        for (uint32_t k = 0; k < 7; k++) {
            uint32_t in = st + 0x58 + k * 0xC;
            wr8(in, rn(16) ? rn(8) : rn(0x100));                               /* in[k].studio */
            wr16(in + 2, rn(0x10000)), wr16(in + 4, rn(0x10000)), wr16(in + 6, rn(0x10000));
        }
        wr32(st + 0xAC, rn(2) ? 0 : 0x80100000u + 4 * rn(0x1000));            /* auxAHandler */
        wr32(st + 0xB0, rn(2) ? 0 : 0x80100000u + 4 * rn(0x1000));            /* auxBHandler */
        /* voiceRoot: voces distintas de la permutación (a veces muchas, a veces ninguna) */
        r = rn(8);
        nv = r < 2 ? 0 : r < 6 ? 1 + rn(6) : 1 + rn(32);
        if (nv > 64 - pi) nv = 64 - pi;
        {
            uint32_t prev = 0;
            wr32(st + 0x48, 0);
            for (uint32_t k = 0; k < nv; k++) {
                uint32_t v = dv + perm[pi++] * 0xF8;
                if (!prev) wr32(st + 0x48, v);
                else wr32(prev + 0xC, v);
                wr32(v + 0x10, prev);
                wr8(v + 0xF3, s);
                prev = v;
            }
        }
        /* alienVoiceRoot: por nextAlien, cualquiera de las 64 sin repetir dentro de la lista */
        wr32(st + 0x4C, 0);
        if (rn(4) == 0) {
            uint32_t na = 1 + rn(4), prev = 0, used[8] = {0}, nu = 0;
            for (uint32_t k = 0; k < na; k++) {
                uint32_t vi = rn(64), dup = 0, v;
                for (uint32_t q = 0; q < nu; q++) dup |= used[q] == vi;
                if (dup) continue;
                used[nu++] = vi;
                v = dv + vi * 0xF8;
                wr32(v + 0x14, 0);
                if (!prev) wr32(st + 0x4C, v);
                else wr32(prev + 0x14, v);
                prev = v;
            }
        }
        np += nv;
    }
    /* el resto del estado global */
    {
        uint32_t cl = (m_alloc(0x3020) + 0x1F) & ~0x1Fu;
        wr32(MX_DSPCMDLIST, cl);
        for (uint32_t o = 0; o < 0x1C; o += 4) wr32(MX_DSPCMDLL + o, (uint32_t)rnd());
        wr8(MX_SALFRAME, rn(16) ? rn(2) : rn(0x100) & 3);
        wr8(MX_SALAUX, rn(16) ? rn(3) : 3);
        wr32(MX_DSPHRTF, rn(2) ? 0 : rn(4) ? 1 : (uint32_t)rnd());
        wr32(MX_DSPCOMP, rn(2) ? 0 : rn(4) ? 1 : (uint32_t)rnd());
        wr32(MX_DSPSURR, 0x80400000u + 0x20 * rn(0x10000));
        wr32(MX_DSPZERO, rn(8) ? rn(0x1000000) : (uint32_t)rnd());
        wr32(0x800000F8u, rn(8) ? 162000000u : rn(4) ? 162000000u / 2 + rn(162000000u) : rn(0x10000));   /* __OSBusClock */
        uint32_t r = rn(16);
        role_val[R_XNSD] = r < 4 ? rn(200) : r < 13 ? 200 + rn(np > 12 ? 2000 : 6000) : r < 15 ? 200 + rn(0x10000) : (uint32_t)rnd();
        role_val[R_XSTP] = MX_DSPSTUDIO + 0xBC * (rn(8) ? rn(nst) : rn(8));
        role_val[R_XDSPV] = dv + 0xF8 * (np && rn(4) ? perm[rn(np)] : rn(64));
    }
    /* RKO (19/11/26 10:33) — T8.13 (A): solo con salBuildCommandList, después de todo: una «lista larga» 1/4 (los 8 estudios activos con 7
     * entradas cada uno: tres trozos MORE, el segundo apunta su tamaño en el primero) */
    if (mx_a13 && rn(4) == 0) {
        wr8(MX_SALMAXST, 8);
        for (uint32_t s = 0; s < 8; s++) wr8(MX_DSPSTUDIO + s * 0xBC + 0x50, 1), wr8(MX_DSPSTUDIO + s * 0xBC + 0x52, 4 + rn(4));   /* 4-7: el segundo MORE cae en cualquier orden */
        if (rn(2)) wr32(0x800000F8u, 4 * 162000000u);   /* sin el tope de ciclos (8 estudios con entradas lo pasan): llegan a PB_ADDR/PROCESS */
    }
}

/* RKO (19/11/26 10:20) — T8.13 (B): lo que mx_dsp no monta para tres funciones de B (después de mx_dsp, solo con mx_b13: el azar de A no
 * cambia). SortVoices: voices$341 con 64 DSPvoice* de dspVoice (repetidas 1/8), prio con empates, pequeñas y con el bit 31 (la
 * comparación es sin signo), y l/r en 0-63. salHandleAuxProcessing: los callbacks auxiliares no nulos de mx_dsp pasan a cb5.
 * salSynthSendMessage: salMessageCallback = cb6 3/4 (0 si no). */
#define MX_VOICES341 0x8026BE98u
#define MX_SALMSGCB 0x80277C14u
static void mx_b13_mundo(void) {
    uint32_t dv = rd32(MX_DSPVOICE);
    if (mx_b13 == 1) {
        uint32_t pm = rn(4);
        for (uint32_t i = 0; i < 64; i++) {
            uint32_t r = rn(8), v = dv + 0xF8 * rn(64);
            wr32(MX_VOICES341 + 4 * i, rn(8) ? dv + 0xF8 * i : v);
            wr32(dv + 0xF8 * i + 0x1C, pm == 0 ? rn(4) : r < 4 ? rn(0x100) : r < 6 ? rn(8) : r < 7 ? 0x80000000u + rn(8) : (uint32_t)rnd());
        }
        for (uint32_t i = 64; i > 1; i--) {   /* barajadas */
            uint32_t j = rn(i), t = rd32(MX_VOICES341 + 4 * (i - 1));
            wr32(MX_VOICES341 + 4 * (i - 1), rd32(MX_VOICES341 + 4 * j)), wr32(MX_VOICES341 + 4 * j, t);
        }
        uint32_t l = rn(4) ? 0 : rn(64), r = rn(8) ? 63 : rn(64);
        if (rn(4) == 0) r = l + rn(64 - l);
        role_val[R_XVOX] = MX_VOICES341, role_val[R_XVL] = l, role_val[R_XVR] = r;
    } else if (mx_b13 == 2) {
        for (uint32_t s = 0; s < 8; s++)
            for (uint32_t o = 0xAC; o <= 0xB0; o += 4)
                if (rd32(MX_DSPSTUDIO + s * 0xBC + o)) wr32(MX_DSPSTUDIO + s * 0xBC + o, cb_addr[CB_5]);
    } else if (mx_b13 == 3) {
        wr32(MX_SALMSGCB, rn(4) ? cb_addr[CB_6] : 0);
    } else if (mx_b13 == 4) {   /* RKO (19/11/26 10:40) — T8.13 (B): la arena de salMalloc*, con basura (ningún bloque llega a cero) */
        mx_b13_arena = (m_alloc(MX_B13_ARENA + 0x20) + 0x1F) & ~0x1Fu;
        for (uint32_t o = 0; o < MX_B13_ARENA; o += 4) wr32(mx_b13_arena + o, (uint32_t)rnd() | 1u);
        mx_b13_fallo = rn(4) ? 0xFFFFFFFFu : rn(rn(2) ? 8 : 128);
    }
}

/* RKO (19/11/26 10:22) — T8.13 (C): los argumentos de salCalcVolume (hw_volconv.c) y de sndBSearch (snd_service.c), al final de
 * world_musyx y SOLO con esas dos como función bajo prueba (no gasta azar con las demás). Los papeles van por --mode-args (sin alias:
 * «vi» ya es el índice de voz de T8.10). salCalcVolume: volúmenes en pasos de 1/127, de mantisa completa, en los bordes (0, -0, 1,
 * algo > 1, negativos, NaN con carga, inf) y pan/span en 0..0x7F0000 con 0x800000, los bordes de 0x10000 y los grandes (hasta ~1040
 * en p: la tabla se lee lejos, dentro de la RAM). sndBSearch: una tabla nueva ordenada por el id u16 de uno de los 5 comparadores
 * (desplazamiento 4 en maccmp/curvecmp/layercmp, 0 en smpcmp/fxcmp), con repetidos a veces, y una clave que está, cae entre dos, por
 * debajo, por encima o es una entrada de la propia tabla. */
static float mx_c13_bits(uint32_t b) {
    float f;
    memcpy(&f, &b, 4);
    return f;
}
static double mx_c13_vol(void) {
    uint32_t r = rn(32);
    if (r < 12) return (float)rn(128) / 127.0f;
    if (r < 20) return mx_c13_bits(0x3F800000u - rn(0x3F800000u));   /* (0, 1] por bits: también diminutos */
    if (r < 22) return r == 20 ? 0.0 : -0.0;
    if (r < 25) return 1.0;
    if (r < 27) return 1.0f + (float)rn(1000) / 10000.0f;             /* > 1: lee tras las 129 entradas */
    if (r == 27) return -(float)rn(1000) / 100000.0f;
    if (r == 28) return mx_c13_bits((rn(2) ? 0xFF800000u : 0x7F800000u) | (rn(2) ? 0x400000u : 0) | (1 + rn(0x3FFFFF)));   /* NaN */
    if (r == 29) return rn(2) ? INFINITY : -INFINITY;
    if (r == 30) {   /* ±2 ulp de k/127 */
        float k = (float)rn(128) / 127.0f;
        uint32_t b;
        memcpy(&b, &k, 4);
        return mx_c13_bits(b + rn(5) - 2);
    }
    return mx_c13_bits(0x40000000u - rn(0x40000000u));                 /* [0, 2) por bits */
}
static uint32_t mx_c13_pan(void) {
    uint32_t r = rn(16);
    switch (r) {
    case 7: return 0x800000;
    case 8: return 0x10000 + rn(3) - 1;
    case 9: return 0;
    case 10: return 0x7F0000;
    case 11: return 0x10000 * rn(0x81);
    case 12: return 0x10000 * (1 + rn(0x7F)) + rn(3) - 1;
    case 13: return rn(0x1000000);
    case 14: return (uint32_t)rnd();
    case 15: return 0x400000 + rn(0x40) - 0x20;
    default: return rn(0x7F0001);
    }
}
static uint32_t mx_c13_bool(void) {
    uint32_t r = rn(8);
    return r < 4 ? 0 : r < 7 ? 1 : rn(2) ? 0x80000000u : 2 + rn(0x100);
}
static void mx_c13(void) {
    const char* t = pd_target.name;
    if (!t) return;
    if (!strcmp(t, "salCalcVolume")) {
        uint32_t vi = m_alloc(0x24), r = rn(8);
        for (uint32_t k = 0; k < 0x24; k += 4) wr32(vi + k, (uint32_t)rnd());
        role_val[R_XVINF] = vi;
        role_val[R_XVTAB] = r < 4 ? 0 : r < 7 ? 1 : rn(0x100);
        role_fval[R_XFVOL] = mx_c13_vol();
        role_val[R_XPAN] = mx_c13_pan();
        role_val[R_XSPAN] = rn(8) ? mx_c13_pan() : role_val[R_XPAN];
        role_fval[R_XFAUX] = mx_c13_vol();
        role_fval[R_XFAUX2] = mx_c13_vol();
        role_val[R_XITD] = mx_c13_bool();
        role_val[R_XDPL2] = mx_c13_bool();
    } else if (!strcmp(t, "sndBSearch")) {
        static const uint32_t cmp[5] = {0x801E9820u, 0x801E98BCu, 0x801E99FCu, 0x801E9AC4u, 0x801E9B50u};   /* mac, smp, curve, layer, fx */
        static const uint32_t off[5] = {4, 0, 4, 4, 0}, len0[5] = {8, 0x20, 8, 8, 0xA};
        uint32_t c = rn(5), len = rn(8) ? len0[c] : off[c] + 2 + rn(0x3E), r = rn(16), n, id, k, ids[302], base, key;
        int32_t num;
        n = r < 4 ? 1 + rn(8) : 1 + rn(300);
        num = r == 0 ? 0 : r == 1 ? -(int32_t)(1 + rn(3)) : r == 2 ? 1 : r == 3 ? 2 : (int32_t)n;
        if (num > 0) n = (uint32_t)num;
        base = m_alloc(len * (n + 4)) + 2 * len;   /* con margen delante: un num negativo lee base − 2·len */
        id = rn(4) ? rn(0x100) : rn(0x10000 - 4 * n);
        for (k = 0; k < n; k++) {
            ids[k] = id;
            wr16(base + k * len + off[c], id);
            id += rn(8) ? 1 + rn(4) : 0;   /* repetidos 1/8 */
            if (id > 0xFFFF) id = 0xFFFF;
        }
        key = m_alloc(len + 8);
        r = rn(16);
        id = r < 8 ? ids[rn(n)] : r < 10 ? ids[rn(n)] + 1 : r < 12 ? (ids[0] ? ids[0] - 1 : 0) : r < 14 ? (ids[n - 1] + 1) & 0xFFFF : rn(0x10000);
        wr16(key + off[c], id);
        if (r == 15) key = base + rn(n) * len;   /* una entrada de la tabla */
        role_val[R_XBKEY] = key;
        role_val[R_XBBASE] = base;
        role_val[R_XBNUM] = (uint32_t)num;
        role_val[R_XBLEN] = len;
        role_val[R_XBCMP] = cmp[c];
    }
}

/* RKO (19/11/26 13:26) — T8.14 (B): el mundo de las 18 de B (al final de world_musyx, solo con ellas: mx_b14). Los 64 streamInfo en cada
 * estado (libre, arrancando, sonando, inactivo, otro), PCM16/ADPCM/otro, con y sin SND_STREAM_MANUALARAMUPD, tamaño 0 a veces, last y la
 * posición de su voz (hwGetPos) igual, 0, por delante o por detrás, updateFunction = cb7 (user con el índice del stream arriba) y un
 * búfer de verdad; streamCallCnt 0 3/4. vs: numBuffers 0, 1-64 o más allá (1/16), bufferLength 0 a veces, los 64 VS_BUFFER en cada
 * estado y tipo (5/6/otro), voces repetidas, instID cercanos a nextInstID (que da la vuelta 1/8) para que vsNewInstanceID repita,
 * vs.voices coherente 3/4, callback cb8 3/4, hwGetVirtualSampleState 0 1/4 e hwGetVirtualSampleID igual al del búfer 3/4. Una lista
 * de 0-4 SEQ_INSTANCE (seqActiveRoot) con notas en noteUsed[0/1] y noteKeyOff de ids repetidos. Y los argumentos (mxb14a/mxb14b). */
#define MX_B14_VS 0x8026A750u
#define MX_B14_SEQROOT 0x80277AE4u
static void mx_b14_mundo(void) {
    static const uint32_t frqs[4] = {22050, 32000, 48000, 44100};
    uint32_t N = rd8(MX_SINFO + 0x210), nv = N ? N : 1, nb, bl, base, ids[8], root = 0, prev = 0, ns;
    wr8(0x80277B3Du, rn(4) ? 0 : rn(4));   /* streamCallCnt */
    if (mx_b14 == 11) wr32(0x80277B14u, rn(8) ? rn(4) : (uint32_t)rnd());   /* synthFlags (streamOutputModeChanged) */
    for (uint32_t i = 0; i < 64; i++) {
        uint32_t a = MX_B14_STRINFO + i * 0x68u, k = rn(16), st, type, size, last, v, user, buf, bytes, p;
        st = k < 4 ? 0 : k < 8 ? 1 : k < 14 ? 2 : k < 15 ? 3 : 4 + rn(252);
        type = rn(8) ? rn(2) : 2 + rn(254);
        size = rn(16) ? (rn(2) ? 14 * (1 + rn(64)) : 1 + rn(2000)) : 0;
        last = (rn(8) == 0 || size == 0) ? 0 : rn(size);
        if (type == 1 && rn(2)) last -= last % 14;
        v = rn(16) ? rn(nv) : rn(64);
        user = (i << 24) | ((uint32_t)rnd() & 0x3FFFFFu) | (rn(8) ? 0 : 0x400000u);
        buf = m_alloc(0x40);
        for (uint32_t o = 0; o < 0x40; o += 4) wr32(buf + o, (uint32_t)rnd());
        bytes = rn(8) ? (type == 1 ? (size + 13) / 14 * 8 : size * 2) : (uint32_t)rnd() & 0xFFFF;
        wr32(a + 0x0, (uint32_t)rnd());
        wr32(a + 0x4, (uint32_t)rnd());
        wr32(a + 0x8, (rn(4) ? 0 : 0x20000u) | (rn(4) ? 0 : (uint32_t)rnd() & ~0x20000u));
        wr8(a + 0xC, st);
        wr8(a + 0xD, type);
        wr8(a + 0xE, rnd());
        wr8(a + 0xF, rnd());
        wr32(a + 0x10, cb_addr[CB_7]);
        wr32(a + 0x14, buf);
        wr32(a + 0x18, size);
        wr32(a + 0x1C, bytes);
        wr32(a + 0x20, last);
        for (uint32_t o = 0x24; o < 0x4C; o += 4) wr32(a + o, (uint32_t)rnd());
        wr32(a + 0x4C, v);
        wr32(a + 0x50, user);
        wr32(a + 0x54, rn(4) ? frqs[rn(4)] : (uint32_t)rnd());
        for (uint32_t o = 0x58; o < 0x61; o++) wr8(a + o, rnd());
        wr8(a + 0x61, rn(2) ? 0 : 1 + rn(255));
        wr16(a + 0x62, rnd());
        wr16(a + 0x64, rnd());
        switch (rn(6)) {
        case 0: p = last; break;
        case 1: p = 0; break;
        case 2: p = last + 1 + rn(size > last ? size - last : 1); break;
        case 3: p = last ? rn(last) : 0; break;
        case 4: p = (uint32_t)rnd(); break;
        default: p = last + 14 * (1 + rn(8)); break;
        }
        mx_b14_pos[v & 63] = p;
    }
    /* las muestras virtuales */
    nb = rn(16) == 0 ? 0 : rn(16) == 0 ? 65 + rn(16) : 1 + rn(64);
    bl = rn(16) == 0 ? 0 : 14 * (1 + rn(200));
    base = rn(8) == 0 ? 0xFFFC + rn(4) : (uint32_t)rnd() & 0xFFFF;
    wr8(MX_B14_VS, nb);
    wr32(MX_B14_VS + 4, bl);
    for (uint32_t v = 0; v < 64; v++) wr8(MX_B14_VS + 0xB08 + v, 0xFF);
    for (uint32_t i = 0; i < 64; i++) {
        uint32_t b = MX_B14_VS + 8 + i * 0x2Cu, st, voice, last;
        st = rn(4) == 0 ? 0 : rn(8) == 0 ? 4 + rn(252) : 1 + rn(3);
        voice = rn(4) ? rn(64) : rn(4);
        last = bl && rn(8) ? rn(bl) : (uint32_t)rnd();
        if (rn(2)) last -= last % 14;
        wr8(b, st);
        wr8(b + 1, rnd());
        wr8(b + 2, rn(8) ? 5 + rn(2) : rnd());
        wr8(b + 3, voice);
        wr32(b + 4, last);
        wr32(b + 8, rn(2) ? rn(4000) : (uint32_t)rnd());
        wr32(b + 0xC, bl && rn(8) ? rn(bl) : (uint32_t)rnd());
        wr16(b + 0x10, rnd());
        wr16(b + 0x12, (base + rn(12)) & 0xFFFF);
        for (uint32_t o = 0x14; o < 0x2C; o += 4) wr32(b + o, (uint32_t)rnd());
        if (st != 0 && rn(4)) wr8(MX_B14_VS + 0xB08 + voice, i);
    }
    if (rn(4) == 0)
        for (int k = 0; k < 4; k++) wr8(MX_B14_VS + 0xB08 + rn(64), rn(80));
    wr16(MX_B14_VS + 0xB48, base);
    wr32(MX_B14_VS + 0xB4C, (rn(4) || mx_b14 == 15) ? cb_addr[CB_8] : 0);   /* T8.14 (B, 13:37): vsUpdateBuffer llama siempre al callback */
    for (uint32_t v = 0; v < 64; v++) {
        uint32_t s = rd8(MX_B14_VS + 0xB08 + v), b = MX_B14_VS + 8 + s * 0x2Cu;
        mx_b14_vss[v] = rn(4) ? 1 + rn(0xFFFF) : 0;
        mx_b14_vsid[v] = s < 64 && rn(4) ? (rd16(b + 0x12) << 8 | rd8(b + 3)) : (uint32_t)rnd();
        if (mx_b14 >= 12 && mx_b14 <= 16 && s < 64) {   /* la posición de la voz frente a su búfer virtual */
            uint32_t last = rd32(b + 4), fl = rd32(b + 0xC);
            switch (rn(7)) {
            case 0: mx_b14_pos[v] = last; break;
            case 1: mx_b14_pos[v] = 0; break;
            case 2: mx_b14_pos[v] = last + 1 + rn(bl > last ? bl - last : 16); break;
            case 3: mx_b14_pos[v] = last ? rn(last) : 0; break;
            case 4: mx_b14_pos[v] = fl + rn(64); break;
            case 5: mx_b14_pos[v] = fl ? fl - 1 - rn(fl < 64 ? fl : 64) : 0; break;
            default: mx_b14_pos[v] = (uint32_t)rnd(); break;
            }
        }
    }
    if (mx_b14 == 16)   /* T8.14 (B, 14:05): finalGoodSamples que tras la resta queda en nextSamples ± 1 (un mutante «>=» lo pedía) */
        for (uint32_t v = 0; v < 64; v++) {
            uint32_t s = rd8(MX_B14_VS + 0xB08 + v), b = MX_B14_VS + 8 + s * 0x2Cu, sv = rd32(MX_SVOICE), real, fl, ns;
            if (s >= 64 || !sv || rn(2)) continue;
            real = mx_b14_pos[v], fl = rd32(b + 0xC);
            ns = (rd16(sv + rd8(b + 3) * 0x458u + 0x212) * 160 + 0xFFF) / 4096;
            wr32(b + 8, ns + (real >= fl ? real - fl : bl - (fl - real)) + rn(3) - 1);
        }
    /* las secuencias activas (seqGetInstanceForVoice) */
    for (int k = 0; k < 8; k++) ids[k] = (uint32_t)rnd();
    ns = rn(5);
    for (uint32_t s = 0; s < ns; s++) {
        static const uint32_t lst[3] = {0xE64, 0xE68, 0xE6C};   /* noteUsed[0], noteUsed[1], noteKeyOff */
        uint32_t q = m_alloc(0xE70);
        zero(q, 0xE70);
        wr32(q + 0xC, (uint32_t)rnd());
        for (int l = 0; l < 3; l++) {
            uint32_t head = 0, cnt = rn(4);
            for (uint32_t c = 0; c < cnt; c++) {
                uint32_t nn = m_alloc(0x14);
                zero(nn, 0x14);
                wr32(nn + 8, rn(2) ? ids[rn(8)] : (uint32_t)rnd());
                wr32(nn, head);
                head = nn;
            }
            wr32(q + lst[l], head);
        }
        if (prev) wr32(prev, q);
        else root = q;
        prev = q;
    }
    wr32(MX_B14_SEQROOT, root);
    /* los argumentos */
    switch (mx_b14) {
    case 6: role_val[R_XB14A] = rn(2) ? ids[rn(8)] : (uint32_t)rnd(); break;
    case 10:   /* T8.14 (B, 13:52): y 1/8 la voz de un stream con basura encima (un mutante «voice & 0xFF» lo pedía) */
        role_val[R_XB14A] = rn(4) ? rd32(MX_B14_STRINFO + rn(64) * 0x68u + 0x4C) : rn(64);
        if (rn(8) == 0) role_val[R_XB14A] += 0x100u * (1 + rn(0xFFFF));
        break;
    case 13:
        role_val[R_XB14A] = ((uint32_t)rnd() & 0xFFFFFF00u) | (rn(16) == 0 ? rnd() & 0xFF : rn(4) ? rd8(MX_B14_VS + 8 + rn(64) * 0x2Cu + 3) : rn(64));
        break;
    case 14: {
        uint32_t b = MX_B14_VS + 8 + rn(64) * 0x2Cu, k = rn(8);
        role_val[R_XB14A] = k == 0 ? 0xFFFFFFFFu : k < 6 ? (((uint32_t)rnd() & (rn(4) ? 0 : 0xFF000000u)) | rd16(b + 0x12) << 8 | rd8(b + 3))
                                                         : (uint32_t)rnd();
        if (k == 7)   /* T8.14 (B, 13:59): una voz sin búfer (0xFF) con el instID que leería el «búfer 255» (un mutante lo pedía) */
            for (uint32_t v = 0; v < 64; v++)
                if (rd8(MX_B14_VS + 0xB08 + v) == 0xFF) {
                    role_val[R_XB14A] = rd16(MX_B14_VS + 8 + 0xFFu * 0x2Cu + 0x12) << 8 | v;
                    break;
                }
        break;
    }
    case 15: {
        uint32_t b = MX_B14_VS + 8 + rn(64) * 0x2Cu, last = rd32(b + 4), c;
        switch (rn(6)) {
        case 0: c = last; break;
        case 1: c = 0; break;
        case 2: c = last + 1 + rn(bl > last ? bl - last : 16); break;
        case 3: c = last ? rn(last) : 0; break;
        case 4: c = (uint32_t)rnd(); break;
        default: c = last + 14 * (1 + rn(8)); break;
        }
        role_val[R_XB14A] = b;
        role_val[R_XB14B] = c;
        break;
    }
    case 18: {
        uint32_t ok = (uint32_t)rnd() & 0xFF, si = rn(4) == 0 ? 0xFFFFFFFFu : (ok << 24) | ((uint32_t)rnd() & 0xFFFFFF), eo;
        eo = si == 0xFFFFFFFFu ? 0x40 : ok;
        role_val[R_XB14A] = rn(4) == 0 ? eo : rn(2) ? (eo + rn(25) - 12) & 0xFF : (uint32_t)rnd() & 0xFF;
        role_val[R_XB14B] = si;
        break;
    }
    }
}

/* ==== RKO (19/11/26 13:52) — T8.14 (C): el mundo de las 18 de C (al final de world_musyx, solo con ellas: mx_c14) ====
 * - 3D (CalcEmitter, s3dKillEmitterByFXID, AddStartingEmitter, StartContinousEmitters, s3dHandle): 0-3 oyentes y 0-7 emisores enlazados
 *   (posiciones, velocidades, matrices, distancias de surround, velocidad del sonido —también cerca de la relativa—, banderas de cada bit
 *   1/3, volúmenes, volPush ±, vid -1 1/4, grupos con y sin 0x80000000, fxid de un conjunto pequeño, parámetros con ctrl < 0x40, 0x80,
 *   0x84, 0x8000, 0x1xx…), los startGroup con sus listas de arranque (volumen de más a menos) y de voces (de menos a más), las cuentas
 *   (también 64), legacy y maxVoices 0/1, s3dCallCnt, el callback de oclusión cb9 1/2 y sndActive 0 1/8.
 * - Reverb HI: un SND_AUX_REVERBHI entero con las 18 líneas (cortas al azar, o las de verdad de lbl_802229C0 1/4) con muestras, puntos de
 *   entrada/salida (también en el último hueco), coeficientes, retardo previo 0 o 1-64 con su búfer y su puntero (también a punto de dar la
 *   vuelta), diafonía 0 1/3 y los parámetros del juego; los 6 parámetros de Create/Modify en rango, en los bordes, fuera y NaN.
 * - Eco: SND_AUX_DELAY con tamaños 0, 1 y pocos bloques, posiciones dentro, en la última y fuera, retroalimentación/salida 0-128 (o
 *   cualquiera) y sus búferes; delay en ms (también < 5: da la vuelta), feedback/output en %.
 * - Búferes de 160 s32 (a 0 1/8; si no, de 16 bits, de 24, extremos, impares cerca de 2^24…), SND_AUX_INFO (a veces dos canales en el
 *   mismo búfer) y reason 0 3/4. NaN/inf en las muestras float solo en 1/8 de los casos (si no, lo tapan todo). salMalloc en una arena. */
static int mx_c14_nan;
static float mx_c14_bits(uint32_t b) { float f; memcpy(&f, &b, 4); return f; }
static float c14_unit(void) {   /* [0, 1] con bordes (y fuera / NaN rara vez) */
    uint32_t r = rn(32);
    if (r < 20) return (float)rn(1001) / 1000.0f;
    if (r < 23) return r == 20 ? 0.0f : r == 21 ? 1.0f : -0.0f;
    if (r < 26) return mx_c14_bits(0x3F800000u - rn(0x3F800000u));
    if (r == 26) return 1.0f + (float)rn(100) / 1000.0f;
    if (r == 27) return -(float)rn(100) / 1000.0f;
    if (r == 28 && mx_c14_nan) return mx_c14_bits(0x7FC00000u | rn(0x400000));
    return (float)rn(101) / 100.0f;
}
static float c14_sig(void) {   /* una muestra float */
    uint32_t r = rn(32);
    if (r < 18) return (float)((int32_t)rn(65537) - 32768);
    if (r < 22) return (float)((int32_t)rn(65537) - 32768) / 7.0f;
    if (r == 22) return 0.0f;
    if (r == 23) return -0.0f;
    if (r == 24) return 1e-30f * (float)(1 + rn(100));
    if (r == 25) return 1e9f * (float)((int32_t)rn(201) - 100);
    if (r == 26 && mx_c14_nan) return mx_c14_bits((rn(2) ? 0xFFC00000u : 0x7FC00000u) | rn(0x400000));
    if (r == 27 && mx_c14_nan) return rn(2) ? INFINITY : -INFINITY;
    return (float)rn(2001) / 1000.0f - 1.0f;
}
static float c14_pos(void) { return rn(8) ? (float)((int32_t)rn(2001) - 1000) / 10.0f : rn(2) ? 0.0f : c14_sig(); }
static float c14_rp(float lo, float hi) {   /* un parámetro de Create/Modify */
    uint32_t r = rn(16);
    if (r < 11) return lo + (hi - lo) * (float)rn(1001) / 1000.0f;
    if (r == 11) return lo;
    if (r == 12) return hi;
    if (r == 13) return lo - (float)(1 + rn(100)) / 1000.0f;
    if (r == 14) return hi + (float)(1 + rn(100)) / 1000.0f;
    return mx_c14_bits(0x7FC00000u | rn(0x400000));
}
static uint32_t c14_s32(void) {
    uint32_t r = rn(16);
    if (r < 8) return (uint32_t)((int32_t)rn(0x10000) - 0x8000);
    if (r < 11) return (uint32_t)((int32_t)rn(0x1000000) - 0x800000);
    if (r == 11) return 0;
    if (r == 12) return (uint32_t)rnd();
    if (r == 13) { static const uint32_t X[4] = {0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFFu, 1}; return X[rn(4)]; }
    if (r == 14) return (uint32_t)(((1 << 24) + 1 + 2 * (int32_t)rn(64)) * (rn(2) ? 1 : -1));
    return (uint32_t)((int32_t)rn(256) - 128);
}
static uint32_t c14_buf(uint32_t n) {   /* n s32 (a 0 1/8) */
    uint32_t b = m_alloc(n * 4 + 16), z = rn(8) == 0;
    for (uint32_t i = 0; i < n; i++) wr32(b + 4 * i, z ? 0 : c14_s32());
    return b;
}
static uint32_t c14_info(void) {   /* SND_AUX_INFO: left, right, surround (a veces repetidos) */
    uint32_t in = m_alloc(16), l = c14_buf(160), r = rn(16) ? c14_buf(160) : l, s = rn(16) ? c14_buf(160) : r;
    wr32(in, l), wr32(in + 4, r), wr32(in + 8, s);
    return in;
}
static uint32_t c14_reason(void) { uint32_t r = rn(8); return r < 6 ? 0 : r == 6 ? 1 : rn(256); }
static void c14_arena(uint32_t sz) {
    mx_c14_asz = sz;
    mx_c14_arena = (m_alloc(sz + 32) + 31u) & ~31u;
    for (uint32_t o = 0; o < 0x100; o += 4) wr32(mx_c14_arena + o, (uint32_t)rnd());   /* basura al principio (lo que pone a 0 el C) */
    mx_c14_fallo = rn(16) == 0 ? rn(24) : 0xFFFFFFFFu;
}
static uint32_t c14_rev(void) {
    static const uint8_t tapj[9] = {3, 4, 5, 3, 4, 6, 3, 4, 7};   /* AP[3c + j]: tabla[3 + j] y tabla[5 + c] */
    uint32_t rv = m_alloc(0x1F0), real = rn(4) == 0, pdt, r;
    for (uint32_t o = 0; o < 0x1E0; o += 4) wr32(rv + o, (uint32_t)rnd());
    for (uint32_t l = 0; l < 18; l++) {   /* AP[0..8] en +0, C[0..8] en +0xB4 */
        uint32_t d = rv + l * 0x14, n = real ? rd32(0x802229C0u + 4u * (l < 9 ? tapj[l] : (l - 9) % 3)) : 1 + rn(48);
        uint32_t size = (n + 2) * 4, buf = m_alloc(size + 16);
        for (uint32_t i = 0; i < n + 2; i++) wr32(buf + 4 * i, fbits(c14_sig()));
        wr32(d + 0x0, rn(8) == 0 ? size - 4 : 4 * rn(n + 2));
        wr32(d + 0x4, rn(8) == 0 ? size - 4 : 4 * rn(n + 2));
        wr32(d + 0x8, size);
        wr32(d + 0xC, buf);
        wr32(d + 0x10, fbits(c14_sig()));
    }
    wr32(rv + 0x168, fbits(c14_unit()));
    for (uint32_t i = 0; i < 9; i++) wr32(rv + 0x16C + 4 * i, fbits(rn(8) ? 0.5f + (float)rn(500) / 1000.0f : c14_unit()));
    for (uint32_t i = 0; i < 3; i++) wr32(rv + 0x190 + 4 * i, fbits(c14_sig()));
    wr32(rv + 0x19C, fbits(c14_unit()));
    wr32(rv + 0x1A0, fbits(c14_unit()));
    r = rn(16);
    pdt = r < 6 ? 0 : r == 6 ? 1 : r == 7 ? 2 : 1 + rn(64);
    wr32(rv + 0x1A4, pdt);
    wr32(rv + 0x1A8, fbits(rn(3) == 0 ? 0.0f : c14_unit()));
    for (uint32_t k = 0; k < 3; k++) {
        if (pdt) {
            uint32_t line = m_alloc(pdt * 4 + 0x290);   /* con margen: un puntero que no da la vuelta sigue escribiendo */
            for (uint32_t i = 0; i < pdt; i++) wr32(line + 4 * i, fbits(c14_sig()));
            wr32(rv + 0x1AC + 4 * k, line);
            wr32(rv + 0x1B8 + 4 * k, line + 4 * (pdt >= 2 ? (rn(8) == 0 ? pdt - 2 : rn(pdt - 1)) : 0));
        } else if (rn(2)) {
            wr32(rv + 0x1AC + 4 * k, 0), wr32(rv + 0x1B8 + 4 * k, 0);
        }
    }
    wr8(rv + 0x1C4, rn(4) == 0);
    wr32(rv + 0x1C8, fbits(c14_rp(0.0f, 1.0f)));
    wr32(rv + 0x1CC, fbits(c14_rp(0.0f, 1.0f)));
    wr32(rv + 0x1D0, fbits(c14_rp(0.01f, 10.0f)));
    wr32(rv + 0x1D4, fbits(c14_rp(0.0f, 1.0f)));
    wr32(rv + 0x1D8, fbits(c14_rp(0.0f, 0.1f)));
    wr32(rv + 0x1DC, fbits(c14_rp(0.0f, 1.0f)));
    return rv;
}
static uint32_t c14_dly(void) {
    uint32_t d = m_alloc(0x70);
    for (uint32_t c = 0; c < 3; c++) {
        uint32_t size = rn(16) == 0 ? 0 : rn(8) == 0 ? 1 : 1 + rn(6), r = rn(8), pos, blk, buf;
        pos = r < 6 ? (size ? rn(size) : 0) : r == 6 ? (size ? size - 1 : 0) : size + rn(3);
        blk = (size > pos + 1 ? size : pos + 1);
        buf = c14_buf(blk * 160);
        wr32(d + 4 * c, size);
        wr32(d + 0xC + 4 * c, pos);
        wr32(d + 0x18 + 4 * c, rn(16) ? rn(129) : (uint32_t)rnd());
        wr32(d + 0x24 + 4 * c, rn(16) ? rn(129) : (uint32_t)rnd());
        wr32(d + 0x30 + 4 * c, buf);
        r = rn(16);
        wr32(d + 0x3C + 4 * c, r == 0 ? rn(5) : r == 1 ? 5 : 5 + rn(250));
        wr32(d + 0x48 + 4 * c, rn(16) ? rn(101) : (uint32_t)rnd());
        wr32(d + 0x54 + 4 * c, rn(16) ? rn(101) : (uint32_t)rnd());
    }
    return d;
}
static void c14_vec(uint32_t a, float s) { for (int i = 0; i < 3; i++) wr32(a + 4 * i, fbits(c14_pos() * s)); }
static uint32_t c14_ems[80], c14_nem;
static uint32_t c14_emisor(void) {   /* un SND_EMITTER (0x50) suelto */
    static const uint32_t B[14] = {1, 2, 4, 8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x10000, 0x20000, 0x40000, 0x80000, 0x100000};
    static const uint32_t G[5] = {1, 2, 3, 0x80000001u, 0x80000002u};
    uint32_t e = m_alloc(0x60), f = 0;
    for (uint32_t o = 0; o < 0x50; o += 4) wr32(e + o, (uint32_t)rnd());
    for (int i = 0; i < 14; i++)
        if (rn(3) == 0) f |= B[i];
    if (rn(8) == 0) f |= (uint32_t)rnd() & 0xFFE0FE00u;
    wr32(e + 0xC, f);
    if (rn(2)) {   /* paraInfo */
        uint32_t pi = m_alloc(8), np = rn(9), pa = m_alloc(4 * np + 4);
        static const uint32_t C[8] = {0x8000, 0x80, 0x84, 0x7, 0x3F, 0x40, 0x100, 0x5B};
        for (uint32_t i = 0; i < np; i++) {
            uint32_t r = rn(10);
            wr16(pa + 4 * i, r < 8 ? C[r] : r == 8 ? rn(0x40) : (uint32_t)rnd() & 0xFFFF);
            wr16(pa + 4 * i + 2, (uint32_t)rnd() & 0xFFFF);
        }
        wr8(pi, np), wr32(pi + 4, pa);
        wr32(e + 0x8, pi);
    } else {
        wr32(e + 0x8, 0);
    }
    c14_vec(e + 0x10, 1.0f);
    if (rn(4)) c14_vec(e + 0x1C, 0.1f);
    else wr32(e + 0x1C, 0), wr32(e + 0x20, 0), wr32(e + 0x24, 0);
    wr32(e + 0x28, fbits(rn(16) ? 1.0f + (float)rn(2000) / 10.0f : rn(2) ? 0.0f : c14_sig()));
    wr32(e + 0x2C, fbits(c14_unit()));
    wr32(e + 0x30, fbits(c14_unit()));
    wr32(e + 0x34, fbits(rn(8) ? (float)((int32_t)rn(2001) - 1000) / 1000.0f : rn(2) ? 0.0f : c14_unit()));
    wr32(e + 0x38, rn(4) == 0 ? 0xFFFFFFFFu : (uint32_t)rnd());
    wr32(e + 0x3C, rn(8) ? G[rn(5)] : (uint32_t)rnd());
    wr16(e + 0x40, rn(4) ? rn(8) : (uint32_t)rnd() & 0xFFFF);
    wr8(e + 0x42, rn(8));
    wr8(e + 0x43, rn(6));
    wr16(e + 0x44, rn(4) == 0 ? 19 : rn(4) == 0 ? (uint32_t)rnd() & 0xFFFF : rn(25));
    wr32(e + 0x48, fbits(rn(8) ? (float)rn(1201) / 1000.0f : c14_unit()));
    if (rn(16) == 0) wr32(e + 0x48, fbits(0.7f));   /* RKO (19/11/26 14:27) — T8.14 (C): fade + 0,3 = 1 exacto */
    return e;
}
static void c14_s3d(void) {
    uint32_t nl = rn(8) == 0 ? 0 : 1 + rn(3), prev = 0, slc = 0, rlc = 0, gn, r;
    wr32(0x80277C28u, 0);
    for (uint32_t i = 0; i < nl; i++) {   /* oyentes (0x90) */
        uint32_t l = m_alloc(0x90);
        for (uint32_t o = 0; o < 0x90; o += 4) wr32(l + o, (uint32_t)rnd());
        wr32(l + 0x0, 0), wr32(l + 0x4, prev);
        if (prev) wr32(prev, l);
        else wr32(0x80277C28u, l);
        prev = l;
        wr32(l + 0x8, rn(2) | (rn(8) == 0 ? (uint32_t)rnd() & ~1u : 0));
        c14_vec(l + 0xC, 1.0f);
        wr32(l + 0x18, fbits(rn(4) ? (float)rn(50) / 10.0f : 0.0f));
        if (rn(4)) c14_vec(l + 0x1C, 0.1f);
        else wr32(l + 0x1C, 0), wr32(l + 0x20, 0), wr32(l + 0x24, 0);
        for (uint32_t o = 0x28; o < 0x4C; o += 4) wr32(l + o, fbits((float)((int32_t)rn(2001) - 1000) / 1000.0f));   /* heading, right, up */
        for (uint32_t o = 0x4C; o < 0x70; o += 4) wr32(l + o, fbits(rn(8) ? (float)((int32_t)rn(2001) - 1000) / 1000.0f : 0.0f));   /* mat.m */
        c14_vec(l + 0x70, 0.1f);   /* mat.t */
        r = rn(16);
        wr32(l + 0x7C, fbits(r < 13 ? 1.0f + (float)rn(500) / 10.0f : r == 13 ? 0.0f : r == 14 ? -5.0f : c14_sig()));
        r = rn(16);
        wr32(l + 0x80, fbits(r < 13 ? 1.0f + (float)rn(500) / 10.0f : r == 13 ? 0.0f : r == 14 ? -5.0f : c14_sig()));
        r = rn(8);
        wr32(l + 0x84, fbits(r < 4 ? 343.0f : r == 4 ? (float)rn(30) / 10.0f : r == 5 ? 0.0f : 1.0f + (float)rn(1000)));
        wr32(l + 0x88, fbits(c14_unit()));
        if (rn(8) == 0) for (uint32_t o = 0x4C; o < 0x58; o += 4) wr32(l + o, 0);   /* RKO (19/11/26 13:51) — T8.14 (C): fila 0 nula (p.x = 0) */
        if (rn(8) == 0) wr32(l + 0x70, 0);
        if (rn(8) == 0) {   /* RKO (19/11/26 14:16) — T8.14 (C): filas 1 y 2 nulas (p.y = 0 / p.z = 0 exactos) */
            uint32_t f = 1 + rn(2);
            for (uint32_t o = 0; o < 12; o += 4) wr32(l + 0x4C + 12 * f + o, 0);
            wr32(l + 0x70 + 4 * f, 0);
        }
    }
    /* RKO (19/11/26 13:51) — T8.14 (C): 66 emisores «por arrancar» 1/32 en s3dHandle (la lista de arranque se llena: AddStartingEmitter da 0) */
    c14_nem = mx_c14 == 5 && rn(32) == 0 ? 66 : rn(8);
    prev = 0;
    wr32(0x80277C2Cu, 0);
    r = mx_c14 == 5 && rn(8) == 0;   /* RKO (19/11/26 14:27) — T8.14 (C): todos del grupo 1 y continuos (volúmenes iguales en la lista de voces) */
    for (uint32_t i = 0; i < c14_nem; i++) {   /* emisores enlazados */
        uint32_t e = c14_emisor();
        c14_ems[i] = e;
        if (c14_nem > 8) wr32(e + 0xC, (rd32(e + 0xC) | 0x20001u) & ~0xC0044u);
        if (r) wr32(e + 0x3C, 1), wr32(e + 0xC, rd32(e + 0xC) | 1);
        if (nl && rn(16) == 0) {   /* RKO (19/11/26 13:51) — T8.14 (C): en la posición del primer oyente (distancia 0) */
            uint32_t l0 = rd32(0x80277C28u);
            wr32(l0 + 0x18, 0);
            for (uint32_t o = 0; o < 12; o += 4) wr32(e + 0x10 + o, rd32(l0 + 0xC + o));
        }
        wr32(e + 0x0, 0), wr32(e + 0x4, prev);
        if (prev) wr32(prev, e);
        else wr32(0x80277C2Cu, e);
        prev = e;
    }
    if (!c14_nem) c14_ems[0] = c14_emisor();   /* sin lista: uno suelto para los papeles */
    /* startGroup: las 64 vacías y gn con listas */
    for (uint32_t g = 0; g < 64; g++) {
        uint32_t a = 0x8026BF98u + g * 0x10;
        wr32(a, (uint32_t)rnd()), wr32(a + 4, 0), wr32(a + 8, 0), wr16(a + 0xC, rn(4)), wr16(a + 0xE, (uint32_t)rnd() & 0xFFFF);
    }
    r = rn(16);
    gn = r == 0 ? 0 : r == 1 ? 64 : 1 + rn(5);
    for (uint32_t g = 0; g < gn && g < 6; g++) {
        static const uint32_t G[5] = {1, 2, 3, 0x80000001u, 0x80000002u};
        uint32_t a = 0x8026BF98u + g * 0x10, k = rn(5), q = rn(4), last = 0, cnt = 0;
        float v = 1.0f;
        wr32(a, rn(4) ? G[(g + rn(2)) % 5] : rd32(c14_ems[rn(c14_nem ? c14_nem : 1)] + 0x3C));
        for (uint32_t j = 0; j < k && slc < 64; j++, slc++) {   /* lista de arranque, de más a menos volumen */
            uint32_t s = 0x8026C998u + slc * 0x20;
            v -= (float)rn(300) / 1000.0f;
            wr32(s + 0x0, 0);
            wr32(s + 0x4, fbits(rn(16) ? v : c14_unit()));
            wr32(s + 0x8, fbits(c14_unit() * 2.0f - 1.0f)), wr32(s + 0xC, fbits(c14_unit() * 2.0f - 1.0f));
            wr32(s + 0x10, fbits(c14_unit() * 2.0f - 1.0f));
            wr32(s + 0x14, fbits(rn(8) ? 0.5f + (float)rn(1500) / 1000.0f : c14_unit() * 3.0f));
            wr32(s + 0x18, fbits(rn(4) ? c14_unit() : 0.0f));
            wr32(s + 0x1C, c14_ems[rn(c14_nem ? c14_nem : 1)]);
            if (last) wr32(last, s);
            else wr32(a + 4, s);
            last = s;
        }
        last = 0;
        v = 0.0f;
        for (uint32_t j = 0; j < q && rlc < 128; j++, rlc++, cnt++) {   /* voces que suenan, de menos a más volumen */
            uint32_t s = 0x8026C398u + rlc * 0xC;
            v += (float)rn(300) / 1000.0f;
            wr32(s + 0x0, 0);
            wr32(s + 0x4, fbits(rn(16) ? v : c14_unit()));
            wr32(s + 0x8, c14_ems[rn(c14_nem ? c14_nem : 1)]);
            if (last) wr32(last, s);
            else wr32(a + 8, s);
            last = s;
        }
        wr16(a + 0xC, rn(4) ? cnt : rn(8));
    }
    if (rn(8) == 0) {   /* RKO (19/11/26 14:37) — T8.14 (C): la primera voz a 0 y las entradas a 0,08 o 0,15 (dv exacto en los topes) */
        for (uint32_t g = 0; g < gn && g < 6; g++) {
            uint32_t a = 0x8026BF98u + g * 0x10;
            if (rd32(a + 8)) wr32(rd32(a + 8) + 4, 0);
            for (uint32_t s = rd32(a + 4), k = 0; s && k < 64; s = rd32(s), k++) wr32(s + 4, rd32(rn(2) ? 0x8027C4C0u : 0x8027C4C4u));
        }
    }
    wr8(0x80277C1Du, rn(8) == 0 ? 64 : rn(8) == 0 ? (slc + rn(3) > 64 ? 64 : slc + rn(3)) : slc);   /* startListNumnum */
    wr8(0x80277C1Cu, rn(16) == 0 ? 127 : rlc);                                                       /* runListNum */
    wr8(0x80277C1Eu, gn);
    wr8(0x80277C1Fu, rn(2));                                                                         /* s3dUseLegacyLogic */
    wr8(0x80277C20u, rn(2));                                                                         /* s3dUseMaxVoices */
    wr8(0x80277C30u, mx_c14 == 5 && rn(4) == 0 ? 1 + rn(3) : 0);                                     /* s3dCallCnt */
    wr32(0x80277C18u, rn(2) ? cb_addr[CB_9] : 0);                                                    /* s3dOcclusionCallback */
    wr8(MX_ACTIVE, rn(8) ? 1 : 0);
}
static void mx_c14_mundo(void) {
    uint32_t r;
    mx_c14_nan = rn(8) == 0;
    mx_c14_arena = 0;
    switch (mx_c14) {
    case 1: case 2: case 3: case 4: case 5: {   /* 3D */
        c14_s3d();
        role_val[R_XC14A] = c14_ems[rn(c14_nem ? c14_nem : 1)];
        if (mx_c14 == 1 && rd32(0x80277C28u) && rn(8) == 0) {   /* RKO (19/11/26 14:16) — T8.14 (C): soundSpeed − relspeed en (0, 1e-5), 0 o < 0 */
            static const uint32_t S[4] = {0x3F800010u, 0x3F800020u, 0x3F800000u, 0x3F7FFFF0u};   /* 1 + 16 ulp, 1 + 32 ulp, 1, 1 − 16 ulp */
            uint32_t l0 = rd32(0x80277C28u), e = role_val[R_XC14A];
            wr32(e + 0xC, rd32(e + 0xC) | 8);
            for (uint32_t o = 0; o < 12; o += 4) wr32(e + 0x1C + o, 0), wr32(l0 + 0x1C + o, 0);
            wr32(l0 + 0x1C, 0x3F800000u);
            wr32(l0 + 0x84, S[rn(4)]);
        }
        if (mx_c14 == 1) {   /* las 6 salidas de CalcEmitter (a veces dos la misma) */
            uint32_t o[6];
            for (int i = 0; i < 6; i++) o[i] = m_alloc(16), wr32(o[i], (uint32_t)rnd());
            if (rn(16) == 0) o[5] = o[rn(5)];
            role_val[R_XC14B] = o[0], role_val[R_XC14C] = o[1], role_val[R_XC14D] = o[2];
            role_val[R_XC14E] = o[3], role_val[R_XC14F] = o[4], role_val[R_XC14G] = o[5];
        } else if (mx_c14 == 2) {   /* FX_TAB (0xA B) con los fxid de los emisores */
            uint32_t n = rn(16) == 0 ? 0 : 1 + rn(5), t = m_alloc(10 * n + 16);
            for (uint32_t i = 0; i < n; i++) {
                for (uint32_t o = 0; o < 10; o += 2) wr16(t + 10 * i + o, (uint32_t)rnd() & 0xFFFF);
                wr16(t + 10 * i, rn(2) && c14_nem ? rd16(c14_ems[rn(c14_nem)] + 0x40) : rn(8));
            }
            role_val[R_XC14A] = t, role_val[R_XC14B] = n;
        } else if (mx_c14 == 3) {   /* vol y lo demás de la lista de arranque */
            role_fval[R_XC14F1] = c14_unit();
            if (rn(4) == 0 && rd8(0x80277C1Du) && rd8(0x80277C1Du) <= 64)   /* RKO (19/11/26 14:37) — T8.14 (C): igual que una entrada */
                role_fval[R_XC14F1] = mx_c14_bits(rd32(0x8026C998u + rn(rd8(0x80277C1Du)) * 0x20 + 4));
            role_fval[R_XC14F2] = c14_unit() * 2.0f - 1.0f, role_fval[R_XC14F3] = c14_unit() * 2.0f - 1.0f;
            role_fval[R_XC14F4] = c14_unit() * 2.0f - 1.0f, role_fval[R_XC14F5] = c14_sig(), role_fval[R_XC14F6] = c14_unit();
        }
        break;
    }
    case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: {   /* reverb HI */
        uint32_t rv = c14_rev();
        if (mx_c14 == 7 || mx_c14 == 8) c14_arena(0x30000);
        role_val[R_XC14A] = rv;
        role_fval[R_XC14F1] = c14_rp(0.0f, 1.0f), role_fval[R_XC14F2] = c14_rp(0.01f, 10.0f);
        role_fval[R_XC14F3] = c14_rp(0.0f, 1.0f), role_fval[R_XC14F4] = c14_rp(0.0f, 1.0f);
        role_fval[R_XC14F5] = c14_rp(0.0f, 0.1f), role_fval[R_XC14F6] = c14_rp(0.0f, 1.0f);
        if (mx_c14 == 9) {   /* DoCrossTalk(a, b, inicio, fin) */
            float s = c14_unit() * 0.5f;
            role_val[R_XC14A] = c14_buf(160);
            role_val[R_XC14B] = rn(16) ? c14_buf(160) : role_val[R_XC14A];
            role_fval[R_XC14F1] = rn(8) ? s : c14_sig();
            role_fval[R_XC14F2] = rn(8) ? 1.0f - s : c14_sig();
        } else if (mx_c14 == 10) {   /* HandleReverb(sptr, rv, k) */
            role_val[R_XC14A] = c14_buf(160), role_val[R_XC14B] = rv, role_val[R_XC14C] = rn(3);
        } else if (mx_c14 == 11) {   /* ReverbHICallback(l, r, s, rev) */
            role_val[R_XC14A] = c14_buf(160);
            role_val[R_XC14B] = rn(16) ? c14_buf(160) : role_val[R_XC14A];
            role_val[R_XC14C] = c14_buf(160), role_val[R_XC14D] = rv;
        } else if (mx_c14 == 12) {   /* sndAuxCallbackReverbHI(reason, info, user) */
            role_val[R_XC14A] = c14_reason(), role_val[R_XC14B] = c14_info(), role_val[R_XC14C] = rv;
        }
        break;
    }
    case 15: case 16: case 17: case 18: {   /* eco */
        uint32_t d = c14_dly();
        if (mx_c14 == 16 || mx_c14 == 17) c14_arena(0x20000);
        if (mx_c14 == 18 && rn(4) == 0) wr32(d + 0x30, 0);
        r = c14_reason();
        role_val[R_XC14A] = mx_c14 == 15 ? r : d;
        role_val[R_XC14B] = c14_info();
        role_val[R_XC14C] = d;
        break;
    }
    default: break;
    }
}

/* ==== RKO (19/11/26 13:38) — T8.14 (A): el mundo del secuenciador (mx_seq; al final de world_musyx, antes de mx_b14, SOLO con las 17 de
 * seq.c: mx_a14 = 1 + su índice en la lista de mx_setup; no mueve el azar ni los stubs de las demás). Las 8 SEQ_INSTANCE (0x1888 B)
 * repartidas en las listas activa / en pausa / libre con publicId distintos y seq_next_id cerca de ellos (también 0x7FFFFFFF); dos
 * canciones sintéticas (ARR con tTab/pTab/tmTab/mTrack/info/loopPoint/tsTab; pistas de TENTRY con prgChange, velocity, transpose y fin
 * 0xFFFF o bucle 0xFFFE; patrones de NOTE_DATA con notas, controles de 4 B —0x68/0x69/0x6A/0x79/0x7B, programa, 0x82 y otros— y huecos;
 * flujos de pitch bend y modulación de 1 y 2 bytes); por instancia PAGE de normtab/drumtab con su traducción (coherente 3/4), trackMute,
 * pistas y patrones vivos a medio leer, prgState, syncCrossInfo, eventos de los 5 tipos (otro 1/16) en la lista de su sección (por
 * tiempo, coherente con trackSectionTab: ningún evento en dos listas), secciones con su pista maestra, tiempo, timeIndex, speed y
 * loopDisable; las notas de seqNote en noteUsed[2] (por endTime con signo), noteKeyOff y la libre (vacía 1/8); cseq, curSeqId y
 * curFadeOutState. Los loopPoint quedan por debajo del primer TENTRY (1000): el bucle de HandleTrackEvents siempre acaba. Papeles sin
 * alias (solo por --mode-args): mxsqid, mxsqi, mxsqtr, mxsqsec, mxsqdt, mxsqev, mxsqlf, mxsqci, mxsqout, mxsqb, mxsqpg, mxsqpg2, mxsqms,
 * mxsqarr, mxsqpp, mxsqst, mxsqgid, mxsqmode, mxsqspd. ==== */
#define SQ_INST 0x8024FA10u
#define SQ_ISZ 0x1888u
#define SQ_NOTE 0x8024E610u
#define SQ_NEXTID 0x80277AC8u
#define SQ_FADE 0x80277ACCu
#define SQ_CURID 0x80277AD0u
#define SQ_NFREE 0x80277AD4u
#define SQ_CSEQ 0x80277AD8u
#define SQ_FREE 0x80277ADCu
#define SQ_PAUSED 0x80277AE0u
#define SQ_ACTIVE 0x80277AE4u
typedef struct SqSong {
    uint32_t arr, tl[64], nt[64], npat, pat[8], ne[8], ent[8][16], tstab, mtr, nmtr, info;
} SqSong;
static SqSong sq_song[2];
static uint32_t sq_page[2];
/* un flujo de pitch bend o modulación: Δtiempo y Δdato de 1 o 2 bytes, fin 0x80 0x00 */
static uint32_t sq_flujo(void) {
    uint32_t n = rn(7), a = m_alloc(4 * n + 2), p = a;   /* n = 0: el fin de entrada */
    for (uint32_t j = 0; j < n; j++) {
        if (rn(3)) wr8(p++, rn(0x80));
        else wr8(p++, 0x80 | rn(0x80)), wr8(p++, rn(0x100));
        if (rn(2)) wr8(p++, rn(0x80));
        else wr8(p++, 0x80 | rn(0x80)), wr8(p++, rn(0x100));
    }
    wr8(p, 0x80), wr8(p + 1, 0);
    return a;
}
/* una tabla PAGE (macro, prio, maxVoices, index, reserved) hasta el índice 0xFF */
static uint32_t sq_pagina(void) {
    uint32_t n = rn(8) ? 1 + rn(24) : 0, a = m_alloc(6 * n + 6);
    for (uint32_t j = 0; j < n; j++) {
        wr16(a + 6 * j, rn(0x400)), wr8(a + 6 * j + 2, rn(0x100)), wr8(a + 6 * j + 3, rn(0x100));
        wr8(a + 6 * j + 4, rn(16) ? rn(0x80) : rn(0xFF)), wr8(a + 6 * j + 5, rn(0x100));
    }
    wr8(a + 6 * n + 4, 0xFF);
    return a;
}
static void sq_cancion(SqSong* g) {
    uint32_t A = m_alloc(0x58), tt = m_alloc(0x100), tm = m_alloc(0x40), ts = m_alloc(0x40), pt;
    g->arr = A;
    g->npat = 2 + rn(7);
    pt = m_alloc(4 * g->npat);
    for (uint32_t k = 0; k < g->npat; k++) {   /* SEQ_PATTERN: headerLen, pitchBend, modulation y las notas desde +0xC */
        uint32_t n = 1 + rn(14), P = m_alloc(12 + 6 * n + 6), q = P + 12;
        wr32(P, 12);
        wr32(P + 4, rn(3) ? sq_flujo() - A : 0);
        wr32(P + 8, rn(3) ? sq_flujo() - A : 0);
        g->pat[k] = P, g->ne[k] = 0;
        for (uint32_t j = 0; j < n; j++) {
            uint32_t r = rn(16);
            g->ent[k][g->ne[k]++] = q;
            wr16(q, rn(4) ? rn(48) : rn(0x10000) & 0x3FF);
            if (r < 11) {   /* nota: tecla, velocidad, duración */
                wr8(q + 2, rn(0x80)), wr8(q + 3, rn(0x80)), wr16(q + 4, rn(4) ? 1 + rn(96) : rn(0x10000));
                q += 6;
            } else if (r < 15) {   /* control (4 B): programa, 0x82, o 0x80|orden */
                static const uint8_t ord[] = {0x68, 0x69, 0x6A, 0x79, 0x7B, 0x07, 0x0A, 0x40};
                uint32_t v = rn(6) >= 4 ? 2 : rn(4);   /* las órdenes 0x80|x, 1/2 */
                wr8(q + 2, rn(8) ? 0x80 | rn(0x80) : 0xFF);   /* tecla 0xFF con velocidad != 0xFF: no es el fin */
                wr8(q + 3, v == 0 ? 0 : v == 1 ? 1 : v == 2 ? 0x80u | ord[rn(8)] : rn(0x100));
                q += 4;
            } else {   /* hueco (0, 0) de 4 B */
                wr8(q + 2, 0), wr8(q + 3, 0);
                q += 4;
            }
        }
        wr16(q, rn(48)), wr8(q + 2, 0xFF), wr8(q + 3, 0xFF);
        wr32(pt + 4 * k, P - A);
    }
    for (uint32_t t = 0; t < 64; t++) {   /* pistas: TENTRY (time, prgChange, velocity, res, pattern, transpose, velocityAdd) */
        g->tl[t] = 0, g->nt[t] = 0;
        if (rn(3) && t >= 8) {
            wr32(tt + 4 * t, 0);
            continue;
        }
        uint32_t n = 1 + rn(6), L = m_alloc(12 * n + 12), tim = 1000 + rn(200);
        for (uint32_t j = 0; j < n; j++, tim += rn(400)) {
            wr32(L + 12 * j, tim), wr8(L + 12 * j + 4, rn(4) ? 0xFF : rn(0x100)), wr8(L + 12 * j + 5, rn(4) ? 0xFF : rn(0x80));
            wr16(L + 12 * j + 6, rn(0x10000)), wr16(L + 12 * j + 8, rn(g->npat)), wr8(L + 12 * j + 10, rn(25) - 12);
            wr8(L + 12 * j + 11, rn(41) - 20);
        }
        wr32(L + 12 * n, tim), wr32(L + 12 * n + 4, (uint32_t)rnd()), wr16(L + 12 * n + 8, rn(2) ? 0xFFFF : 0xFFFE);
        wr16(L + 12 * n + 10, rn(n));
        g->tl[t] = L, g->nt[t] = n;
        wr32(tt + 4 * t, L - A);
    }
    for (uint32_t t = 0; t < 64; t++) wr8(tm + t, rn(8) ? rn(16) : 9), wr8(ts + t, rn(4) ? rn(4) : rn(32) ? rn(16) : rn(0x100));
    g->tstab = ts;
    g->nmtr = rn(4) ? rn(5) : 0;   /* pista maestra (time, bpm) hasta time 0xFFFFFFFF */
    g->mtr = m_alloc(8 * g->nmtr + 8);
    for (uint32_t j = 0, tim = rn(1500); j < g->nmtr; j++, tim += rn(600)) wr32(g->mtr + 8 * j, tim), wr32(g->mtr + 8 * j + 4, 60 + rn(180));
    wr32(g->mtr + 8 * g->nmtr, 0xFFFFFFFFu);
    g->info = (uint32_t)rn(2) << 31 | (uint32_t)rn(2) << 30 | (rn(16) ? 0 : rbits(0x30000000u, 2));
    g->info |= g->info & 0x40000000u ? (60 + rn(180)) << 10 | rn(0x400) : 60 + rn(180);
    wr32(A, tt - A), wr32(A + 4, pt - A), wr32(A + 8, tm - A), wr32(A + 12, g->nmtr || rn(2) ? g->mtr - A : 0), wr32(A + 16, g->info);
    for (uint32_t s = 0; s < 16; s++) wr32(A + 20 + 4 * s, rn(16) ? rn(1000) : rn(0x10000));
    wr32(A + 0x54, ts - A);
}
/* un id de secuencia: el publicId de una instancia activa o en pausa (con el bit de fundido 1/4), de una libre, error u otro */
static uint32_t sq_ids[8], sq_nids, sq_libres[8], sq_nlib, sq_keep[8];   /* sq_keep: pistas vivas de cada instancia (1-2 en 1/4) */
static uint32_t sq_seqid(void) {
    uint32_t r = rn(16);
    if (r < 9 && sq_nids) return sq_ids[rn(sq_nids)] | (rn(4) ? 0 : 0x80000000u);
    if (r < 12 && sq_nlib) return rd32(sq_libres[rn(sq_nlib)] + 0xC);
    if (r == 12) return 0xFFFFFFFFu;
    if (r == 13) return 0x80000000u | rn(16);
    return r == 14 ? rn(32) : (uint32_t)rnd();
}
static void mx_seq(void) {
    uint32_t ord[8], lista[8], i, base;
    sq_nids = 0, sq_nlib = 0;
    sq_cancion(&sq_song[0]);
    sq_cancion(&sq_song[1]);
    sq_page[0] = sq_pagina(), sq_page[1] = sq_pagina();
    for (i = 0; i < 8; i++) ord[i] = i;   /* las listas de instancias (orden al azar) y sus publicId distintos */
    for (i = 8; i > 1; i--) {
        uint32_t j = rn(i), t = ord[i - 1];
        ord[i - 1] = ord[j], ord[j] = t;
    }
    {
        uint32_t pub0 = rn(8), last[3] = {0, 0, 0}, root[3] = {SQ_ACTIVE, SQ_PAUSED, SQ_FREE}, nofree = mx_a14 == 2 && rn(8) == 0;
        for (i = 0; i < 3; i++) wr32(root[i], 0);
        for (i = 0; i < 8; i++) {
            uint32_t r = rn(8), l = r < 4 ? 0 : r < 6 ? 1 : 2, s = SQ_INST + ord[i] * SQ_ISZ;
            if (nofree && l == 2) l = rn(2);
            lista[ord[i]] = l;
            wr32(s, 0), wr32(s + 4, last[l]);
            if (last[l]) wr32(last[l], s);
            else wr32(root[l], s);
            last[l] = s;
            wr8(s + 8, rn(16) ? (l == 0 ? 1 : l == 1 ? 2 : 0) : rn(0x100));
            wr8(s + 9, rn(16) ? ord[i] : rn(0x100));
            wr16(s + 0xA, 0x40 + rn(3));
            wr32(s + 0xC, l < 2 ? pub0 + 2 * i + rn(2) : (rn(2) ? pub0 + rn(20) : (uint32_t)rnd()));
            if (l < 2) sq_ids[sq_nids++] = rd32(s + 0xC);
            else sq_libres[sq_nlib++] = s;
        }
        wr32(SQ_NEXTID, rn(4) ? pub0 + rn(12) : rn(2) ? 0x7FFFFFFFu : (uint32_t)rnd());
    }
    (void)lista;
    for (i = 0; i < 8; i++) {   /* el estado de cada instancia */
        SqSong* g = &sq_song[rn(2)];
        uint32_t s = SQ_INST + i * SQ_ISZ, tst = g->info >> 31 ? (rn(8) ? g->tstab : 0) : (rn(8) ? 0 : g->tstab), evr[16];
        sq_keep[i] = rn(4) ? 64 : 1 + rn(2);
        for (uint32_t k = 0; k < 2; k++) {   /* normtab/drumtab y su traducción (coherente 3/4) */
            uint32_t pg = rn(4) ? sq_page[rn(2)] : sq_pagina(), tr = s + (k ? 0x98 : 0x14);
            wr32(s + (k ? 0x94 : 0x10), pg);
            for (uint32_t j = 0; j < 128; j++) wr8(tr + j, rn(4) ? 0xFF : rn(0x100));
            if (rn(4))
                for (uint32_t j = 0; j < 128 && rd8(pg + 6 * j + 4) != 0xFF; j++) wr8(tr + rd8(pg + 6 * j + 4), j);
        }
        wr32(s + 0x118, g->arr);
        wr32(s + 0x11C, rn(2) ? 0xFFFFFFFFu : (uint32_t)rnd()), wr32(s + 0x120, rn(2) ? 0xFFFFFFFFu : (uint32_t)rnd());
        wr8(s + 0xED0, rn(8) ? 23 + i : rn(0x100));
        for (uint32_t t = 0; t < 64; t++) {   /* pistas, patrones y eventos */
            uint32_t tr = s + 0x124 + 8 * t, pa = s + 0x364 + 0x2C * t, ev = s + 0xF04 + 0x18 * t, k = rn(g->npat), e, ty;
            wr32(tr, g->tl[t]);
            wr32(tr + 4, t < sq_keep[i] && g->tl[t] && rn(16) ? g->tl[t] + 12 * rn(g->nt[t] + 1) : 0);
            wr8(s + 0x324 + t, rn(4) ? rd8(s + 0xED0) : rn(64));
            e = g->ent[k][rn(g->ne[k])];
            wr32(pa, rn(2000)), wr32(pa + 4, 1000 + rn(500)), wr32(pa + 8, rn(2) ? e : 0);
            wr32(pa + 0xC, g->tl[t] ? g->tl[t] + 12 * rn(g->nt[t]) : g->tl[rn(8)]);
            for (uint32_t f = 0; f < 2; f++) {
                uint32_t st = pa + 0x10 + 0xC * f;
                wr32(st, rn(3) ? sq_flujo() : 0), wr16(st + 4, rn(0x4000)), wr16(st + 6, rn(0x10000));
                wr32(st + 8, rn(8) == 0 && rd32(pa + 8) ? rd32(pa) + rd16(rd32(pa + 8)) : rn(4) ? rd32(pa) + rn(300) : 0x7FFFFFFFu);   /* = el tiempo de la nota 1/8 */
            }
            wr8(pa + 0x28, rn(8) ? rn(16) : 9);
            ty = rn(16) ? rn(5) : rn(0x100);
            wr32(ev, 0), wr32(ev + 4, 0), wr32(ev + 8, 900 + rn(1400));
            wr32(ev + 0xC, ty == 4 ? (g->tl[t] ? g->tl[t] + 12 * rn(g->nt[t]) : g->tl[rn(8)]) : e);
            wr32(ev + 0x10, pa);
            wr8(ev + 0x14, ty), wr8(ev + 0x15, t);
        }
        for (uint32_t k = 0; k < 16; k++) {   /* prgState */
            uint32_t p = s + 0xE70 + 6 * k;
            wr16(p, rn(4) ? rn(0x200) : 0xFFFF), wr8(p + 2, rn(0x100)), wr8(p + 3, rn(0x100)), wr8(p + 4, rn(0x100));
        }
        for (uint32_t o = 0; o < 0x28; o += 4) wr32(s + 0xED4 + o, (uint32_t)rnd());
        wr32(s + 0xED4, sq_seqid()), wr32(s + 0xED4 + 8, sq_seqid()), wr16(s + 0xED4 + 4, rn(12)), wr32(s + 0xED4 + 0x10, sq_song[rn(2)].arr);
        wr32(s + 0xEFC, rn(4) ? m_alloc(4) : 0);
        wr8(s + 0xF00, rn(2)), wr8(s + 0xF01, rn(8) ? rn(8) : rn(0x100)), wr8(s + 0xF02, rn(8) ? rn(5) : rn(0x100));
        wr32(s + 0x1504, tst);
        for (uint32_t k = 0; k < 16; k++) {   /* secciones */
            uint32_t sc = s + 0x1508 + 0x38 * k, h = 900 + rn(1300);
            wr32(sc, rn(4) ? g->mtr : 0), wr32(sc + 4, g->mtr + 8 * rn(g->nmtr + 1));
            wr32(sc + 8, g->info & 0x40000000u ? (60 + rn(180)) << 10 : (60 + rn(180)) << 10 | rn(0x400));
            for (uint32_t o = 0xC; o < 0x1C; o += 4) wr32(sc + o, rn(0x10000));
            wr32(sc + 0x1C, 0);
            wr32(sc + 0x20, rn(0x10000)), wr32(sc + 0x24, rn(32) ? h : 0xFFFFFFFFu), wr32(sc + 0x28, rn(0x10000)), wr32(sc + 0x2C, h + rn(200) - 100);
            wr8(sc + 0x30, rn(32) ? rn(2) : rn(0x100));
            wr16(sc + 0x32, rn(4) ? 256 : rn(0x10000)), wr16(sc + 0x34, rn(0x10000)), wr8(sc + 0x36, rn(4) == 0);
            evr[k] = 0;
        }
        if (mx_a14 != 14 || rn(8) == 0)   /* InitTrackEvents parte de listas vacías (como en seqStartPlay) */
            for (uint32_t t = 0; t < 64; t++) {   /* cada evento vivo, en la lista de su sección (por tiempo, estable) */
                uint32_t ev = s + 0xF04 + 0x18 * t, sec = tst ? rd8(tst + t) : 0, tim = rd32(ev + 8), el, prev = 0;
                if (!g->tl[t] || rn(4) == 0 || sec >= 16 || t >= sq_keep[i]) continue;
                if (mx_a14 == 14 && rd32(s + 0x124 + 8 * t + 4)) continue;   /* InitTrackEvents: solo pistas acabadas (sin doble inserción) */
                for (el = evr[sec]; el && rd32(el + 8) <= tim; prev = el, el = rd32(el)) {
                }
                wr32(ev, el), wr32(ev + 4, prev);
                if (prev) wr32(prev, ev);
                else evr[sec] = ev;
                if (el) wr32(el + 4, ev);
            }
        for (uint32_t k = 0; k < 16; k++) wr32(s + 0x1508 + 0x38 * k + 0x1C, evr[k]);
    }
    {   /* las notas: noteUsed[0/1] (por endTime con signo), noteKeyOff y la libre */
        uint32_t nn[256], libre = 0, lastf = 0, k = 0;
        for (i = 0; i < 256; i++) nn[i] = i;
        for (i = 256; i > 1; i--) {
            uint32_t j = rn(i), t = nn[i - 1];
            nn[i - 1] = nn[j], nn[j] = t;
        }
        for (i = 0; i < 256; i++) {
            uint32_t n = SQ_NOTE + 0x14 * nn[i];
            wr32(n + 8, rn(8) ? (uint32_t)rnd() : 0xFFFFFFFFu), wr32(n + 0xC, 900 + rn(1400) - (rn(16) ? 0 : 0x80000000u));
            wr8(n + 0x10, rn(16) ? rn(4) : rn(0x100)), wr8(n + 0x11, rn(16) ? rn(2) : rn(0x100));
        }
        for (uint32_t s8 = 0; s8 < 8; s8++) {
            uint32_t s = SQ_INST + s8 * SQ_ISZ;
            for (uint32_t l = 0; l < 3; l++) {
                uint32_t m = rn(4) ? rn(5) : 0, root = 0, last = 0;
                if (sq_keep[s8] < 64 && (l == 0 || rn(2))) m = 0;   /* instancias cortas: a veces solo noteUsed[1] o keyoff */
                for (uint32_t j = 0; j < m && k < 200; j++) {   /* inserción por endTime con signo (noteUsed), al final (keyoff) */
                    uint32_t n = SQ_NOTE + 0x14 * nn[k++], el = root, prev = 0;
                    if (l < 2)
                        for (; el && (int32_t)rd32(el + 0xC) <= (int32_t)rd32(n + 0xC); prev = el, el = rd32(el)) {
                        }
                    else
                        el = 0, prev = last;
                    wr32(n, el), wr32(n + 4, prev);
                    if (prev) wr32(prev, n);
                    else root = n;
                    if (el) wr32(el + 4, n);
                    if (!el) last = n;
                }
                wr32(s + 0xE64 + 4 * l, root);
            }
        }
        for (; k < 256; k++) {
            uint32_t n = SQ_NOTE + 0x14 * nn[k];
            wr32(n, 0), wr32(n + 4, lastf);
            if (lastf) wr32(lastf, n);
            else libre = n;
            lastf = n;
        }
        wr32(SQ_NFREE, rn(8) ? libre : 0);
    }
    {   /* cseq (una activa 7/8), curSeqId y curFadeOutState */
        uint32_t c = rn(8) ? rd32(SQ_ACTIVE) : 0, k;
        if (c)
            for (k = rn(8); k && rd32(c); k--) c = rd32(c);
        if (!c) c = SQ_INST + rn(8) * SQ_ISZ;
        wr32(SQ_CSEQ, c);
        wr32(SQ_CURID, rn(8) ? rd8(c + 9) : rn(0x100));
        wr8(SQ_FADE, rn(2));
        base = c;
        for (k = 0; k < 64; k++) {   /* notas de cseq que acabarían empatadas con una de noteUsed (endTime = time + length) */
            uint32_t ev = c + 0xF04 + 0x18 * k, n = rd32(c + 0xE64 + 4 * rn(2));
            if (rd8(ev + 0x14) != 0 || !n || rn(4)) continue;
            for (uint32_t j = rn(3); j && rd32(n); j--) n = rd32(n);
            wr32(ev + 8, rd32(n + 0xC) - rd16(rd32(ev + 0xC) + 4));
        }
    }
    /* papeles */
    role_val[R_XSQID] = sq_seqid();
    {
        uint32_t a = rd32(SQ_ACTIVE), p = rd32(SQ_PAUSED);
        role_val[R_XSQI] = rn(4) && a ? a : rn(2) && p ? p : SQ_INST + rn(8) * SQ_ISZ;
        if (rn(4) == 0 && rd32(role_val[R_XSQI])) role_val[R_XSQI] = rd32(role_val[R_XSQI]);
    }
    role_val[R_XSQTR] = rn(16) ? rn(64) : rn(0x100);
    role_val[R_XSQSEC] = rn(16) ? rn(4) + (rn(4) ? 0 : rn(12)) : rn(0x100);
    role_val[R_XSQDT] = rn(8) ? 256 : rn(4) == 0 ? 0 : rn(2) ? rn(0x10000) : (uint32_t)rnd();
    role_val[R_XSQEV] = base + 0xF04 + 0x18 * rn(64);
    role_val[R_XSQLF] = m_alloc(4);
    wr32(role_val[R_XSQLF], rn(4) ? rn(2) : (uint32_t)rnd());
    {   /* SND_CROSSFADE: suelto 3/4 o el syncCrossInfo de cseq */
        uint32_t ci = rn(4) ? m_alloc(0x28) : base + 0xED4;
        if (ci != base + 0xED4) {
            for (uint32_t o = 0; o < 0x28; o += 4) wr32(ci + o, (uint32_t)rnd());
            wr32(ci, sq_seqid()), wr16(ci + 4, rn(4) ? rn(12) : rn(0x10000)), wr32(ci + 8, sq_seqid());
            wr32(ci + 0x10, sq_song[rn(2)].arr);
        }
        wr8(ci + 0x26, rn(0x100));
        if (rn(4)) {   /* la canción del banco sintético (seqPlaySong la encuentra si el grupo está apilado) */
            wr16(ci + 0x14, mx_song_gid);
            if (mx_nsong) wr16(ci + 0x16, mx_song_ids[rn(mx_nsong)]);
        }
        role_val[R_XSQCI] = ci;
    }
    role_val[R_XSQOUT] = rn(8) ? m_alloc(4) : 0;
    role_val[R_XSQB] = rn(8) ? rn(2) : rn(0x100);
    role_val[R_XSQPG] = rn(4) ? sq_page[rn(2)] : sq_pagina();
    role_val[R_XSQPG2] = rn(4) ? sq_page[rn(2)] : sq_pagina();
    if (rn(4)) {   /* MIDISETUP (songId, reserved, 16 × programa/volumen/panorama/reverb/chorus) */
        uint32_t m = m_alloc(0x54);
        for (uint32_t o = 0; o < 0x54; o++) wr8(m + o, rn(0x100));
        for (uint32_t k = 0; k < 16; k++) wr8(m + 4 + 5 * k, rn(4) ? rn(0x80) : rn(0x100));
        role_val[R_XSQMS] = m;
    } else {
        role_val[R_XSQMS] = 0;
    }
    role_val[R_XSQARR] = sq_song[rn(2)].arr;
    if (rn(4)) {   /* SND_PLAYPARA */
        uint32_t p = m_alloc(0x20), nv = rn(5), nf = rn(4), v = m_alloc(2 * nv + 2), f = m_alloc(nf + 1);
        wr32(p, rn(8) ? rn(0x20) : (uint32_t)rnd());
        wr32(p + 4, (uint32_t)rnd()), wr32(p + 8, (uint32_t)rnd()), wr16(p + 0xC, rn(4) ? 256 : rn(0x10000));
        wr16(p + 0xE, rn(0x10000)), wr8(p + 0x10, rn(0x100)), wr8(p + 0x12, nv), wr32(p + 0x14, v), wr8(p + 0x18, nf), wr32(p + 0x1C, f);
        for (uint32_t k = 0; k < nv; k++) wr8(v + 2 * k, rn(16) ? rn(64) : rn(0x100)), wr8(v + 2 * k + 1, rn(0x100));
        for (uint32_t k = 0; k < nf; k++) wr8(f + k, rn(0x100));
        role_val[R_XSQPP] = p;
    } else {
        role_val[R_XSQPP] = 0;
    }
    role_val[R_XSQST] = rn(8) ? rn(8) : rn(0x100);
    role_val[R_XSQGID] = rn(4) ? 0x40 + rn(3) : rn(0x10000);
    role_val[R_XSQMODE] = rn(8) ? rn(4) : rn(0x100);
    role_val[R_XSQSPD] = rn(4) ? 256 : rn(0x10000);
}

static void world_musyx(void) {
    uint32_t gsc = MX_GSDEF;
    /* copias de los bancos (y un clon a veces) */
    mx_ncp = 0;
    for (int b = 0; b <= mx_nbank && mx_nbank; b++) {
        int src = b < mx_nbank ? b : (int)rn((uint32_t)mx_nbank);
        if (b == mx_nbank && rn(2)) break;
        for (int e = 0; e < 4; e++) {
            uint32_t a = (m_alloc(mx_bank[src].n[e] + 0x20) + 0x1F) & ~0x1Fu;
            memcpy(gmem_host(a), mx_bank[src].f[e], mx_bank[src].n[e]);
            mx_cp[mx_ncp].a[e] = a;
        }
        mx_cp[mx_ncp++].src = src;
    }
    mx_banco_sintetico();
    /* tablas vacías, pila de grupos por defecto (dataInit + dataInitStack) */
    wr16(MX_SDIRNUM, 0), wr16(MX_CURVENUM, 0), wr16(MX_KEYMAPNUM, 0), wr16(MX_LAYERNUM, 0), wr16(MX_FXGNUM, 0), wr16(MX_MACTOTAL, 0);
    for (uint32_t i = 0; i < 512; i++) wr32(MX_MACMAIN + i * 4, 0);
    wr32(MX_SDIRCUR, rn(4) ? 0 : (uint32_t)rnd());
    wr32(MX_GSROOT, gsc);
    wr32(gsc, 0);
    wr32(gsc + 4, 0xFFFFFFFEu);
    wr16(gsc + 8, 0);
    wr32(gsc + 0x60C, 0x4000);
    wr32(gsc + 0x610, 0x604000);
    wr32(gsc + 0x614, 0x4000);
    wr32(MX_GSNEXT, rn(4));
    wr32(MX_GSCUR, gsc);
    wr8(MX_ACTIVE, 1);
    if (rn(8) == 0) {   /* otra pila (sndStackAdd) */
        uint32_t o = m_alloc(0x618);
        wr32(o, gsc);
        wr32(o + 4, rn(4));
        wr16(o + 8, 0);
        wr32(o + 0x60C, 0x100000);
        wr32(o + 0x610, 0x200000);
        wr32(o + 0x614, 0x100000 + 0x20 * rn(0x100));
        wr32(MX_GSROOT, o);
        wr32(MX_GSCUR, o);
        gsc = o;
    }
    /* grupos apilados (orden aleatorio, a veces el mismo dos veces) */
    {
        uint32_t lst[256][2], nl = 0;
        for (int c = 0; c < mx_ncp; c++)
            for (uint32_t g = mx_cp[c].a[0], k = 0; k < 64 && rd32(g) != 0xFFFFFFFFu; k++, g = mx_cp[c].a[0] + rd32(g))
                if (nl < 254 && rn(2)) {
                    lst[nl][0] = (uint32_t)c, lst[nl++][1] = rd16(g + 4);
                    if (rn(8) == 0) lst[nl][0] = (uint32_t)c, lst[nl++][1] = rd16(g + 4);
                }
        for (uint32_t i = nl; i > 1; i--) {
            uint32_t j = rn(i), t0 = lst[i - 1][0], t1 = lst[i - 1][1];
            lst[i - 1][0] = lst[j][0], lst[i - 1][1] = lst[j][1], lst[j][0] = t0, lst[j][1] = t1;
        }
        for (uint32_t i = 0; i < nl; i++) mx_push(&mx_cp[lst[i][0]], lst[i][1]);
    }
    /* ruido: tablas llenas */
    if (rn((uint32_t)mx_lleno) == 0) mx_fill_tab(MX_KEYMAP, MX_KEYMAPNUM, 8, 6, 255 + rn(2), 0x3FFF, 0x4000);
    if (rn((uint32_t)mx_lleno) == 0) mx_fill_tab(MX_LAYER, MX_LAYERNUM, 0xC, 8, 255 + rn(2), 0x3FFF, 0x8000);
    if (rn((uint32_t)mx_lleno) == 0) mx_fill_tab(MX_CURVE, MX_CURVENUM, 8, 6, 2047 + rn(2), 0x3FFF, 0);
    if (rn((uint32_t)mx_lleno) == 0) mx_fill_macros(2047 + rn(2));
    if (rn((uint32_t)mx_lleno) == 0) {   /* directorios de muestras hasta 127-128 */
        uint32_t n = rd16(MX_SDIRNUM), obj = 127 + rn(2);
        while (n < obj) {
            uint32_t k = 1 + rn(3), d = m_alloc(0x20 * (k + 1)), id0 = 0x200 + rn(0x100);
            for (uint32_t j = 0; j < k; j++) {
                for (uint32_t o = 0; o < 0x20; o += 4) wr32(d + j * 0x20 + o, (uint32_t)rnd());
                wr16(d + j * 0x20, id0 + j);
                wr16(d + j * 0x20 + 2, rn(3));
                wr32(d + j * 0x20 + 0x1C, rn(4) ? 0 : 0x20 * rn(8));
            }
            wr16(d + k * 0x20, 0xFFFF);
            wr32(MX_SDIRS + n * 0xC, d);
            wr32(MX_SDIRS + n * 0xC + 4, m_alloc(0) + 0x20 * rn(0x20));
            wr16(MX_SDIRS + n * 0xC + 8, k);
            n++;
        }
        wr16(MX_SDIRNUM, n);
    }
    if (rn((uint32_t)mx_lleno) == 0) {   /* grupos de efectos hasta 127-128 */
        uint32_t n = rd16(MX_FXGNUM), obj = 127 + rn(2);
        while (n < obj) {
            uint32_t k = 1 + rn(3), t = m_alloc(0xA * k), id0 = 0x800 + rn(0x100);
            for (uint32_t j = 0; j < k; j++) wr32(t + j * 0xA + 2, (uint32_t)rnd()), wr32(t + j * 0xA + 6, (uint32_t)rnd()), wr16(t + j * 0xA, id0 + j);
            wr16(MX_FXG + n * 0xC, 0x100 + n);
            wr16(MX_FXG + n * 0xC + 2, k);
            wr16(MX_FXG + n * 0xC + 4, 1 + rn(2));
            wr32(MX_FXG + n * 0xC + 8, t);
            n++;
        }
        wr16(MX_FXGNUM, n);
    }
    if (rn((uint32_t)mx_lleno) == 0 && rd16(gsc + 8) > 0) {   /* pila de grupos llena (repite los apilados) */
        uint32_t sp = rd16(gsc + 8), obj = 127 + rn(2);
        for (uint32_t i = sp; i < obj; i++) memcpy(gmem_host(gsc + 0xC + i * 0xC), gmem_host(gsc + 0xC + rn(sp) * 0xC), 0xC);
        wr16(gsc + 8, obj);
    }
    if (rn(8) == 0) {   /* algunas cuentas de referencias de más */
        uint32_t n = rd16(MX_KEYMAPNUM);
        for (uint32_t i = 0; i < n && i < 256; i++)
            if (rn(4) == 0) wr16(MX_KEYMAP + i * 8 + 6, 2 + rn(2));
        n = rd16(MX_CURVENUM);
        for (uint32_t i = 0; i < n && i < 2048; i++)
            if (rn(4) == 0) wr16(MX_CURVE + i * 8 + 6, 2 + rn(2));
    }
    wr32(gsc + 0x614, 0x4000 + 0x20 * rn(0x30000));
    if (rn(8) == 0) wr8(MX_ACTIVE, 0);
    /* RKO (18/11/26 21:04) — T8.9 (A, para B): las voces de la DSP (dspVoice) y las colas de subida a la ARAM */
    {
        uint32_t nv = 64, dv = m_alloc(0xF8 * nv);
        wr32(MX_DSPVOICE, rn(16) ? dv : 0);
        for (uint32_t i = 0; i < nv; i++) {
            uint32_t v = dv + i * 0xF8;
            for (uint32_t o = 0; o < 0xF8; o += 4) wr32(v + o, (uint32_t)rnd() & (rn(2) ? 0xFFFFu : 0x7FFFFFFFu));
            wr32(v + 0x0, rn(16) ? m_alloc(0xC4) : 0);   /* pb */
            wr32(v + 0x4, rn(4) ? m_alloc(0x40) : 0);    /* patchData */
            wr32(v + 0x8, rn(4) ? m_alloc(0x40) : 0);    /* itdBuffer */
            for (uint32_t o = 0xC; o <= 0x14; o += 4) wr32(v + o, rn(3) ? 0 : dv + rn(nv) * 0xF8);   /* next, prev, nextAlien */
            wr8(v + 0x90, rn(8) ? rn(8) : rn(0x100));    /* smp_info.compType */
            wr8(v + 0xF0, rn(8) ? rn(3) : rn(0x100));    /* state */
            wr8(v + 0xF1, rn(2));                        /* postBreak */
            wr8(v + 0xF2, rn(2));                        /* startupBreak */
            wr8(v + 0xF3, rn(8) ? rn(8) : rn(0x100));    /* studio */
        }
        wr8(MX_ARAMQLO + 0x281, rn(8) ? rn(16) : 16);
        wr8(MX_ARAMQHI + 0x281, rn(8) ? rn(16) : 16);
        role_val[R_XVOZ] = rn(16) ? rn(nv) : rn(0x100);
    }
    /* papeles */
    {
        int c = mx_ncp ? (int)rn((uint32_t)mx_ncp) : -1;
        uint32_t gids[64], ng = 0;
        if (c >= 0)
            for (uint32_t g = mx_cp[c].a[0], k = 0; k < 64 && rd32(g) != 0xFFFFFFFFu; k++, g = mx_cp[c].a[0] + rd32(g)) gids[ng++] = rd16(g + 4);
        uint32_t r = rn(8);
        role_val[R_XGID] = ng && r < 6 ? gids[rn(ng)] : r < 7 ? rn(0x80) : (uint32_t)rnd() & 0xFFFF;
        if (mx_kind == 6 && rn(4)) role_val[R_XGID] = rn(8) ? mx_song_gid : gids[0];   /* canciones: el grupo de canción */
        role_val[R_XPRJ] = c >= 0 ? mx_cp[c].a[0] : m_alloc(0x40);
        role_val[R_XPOOL] = c >= 0 && rn(8) ? mx_cp[c].a[1] : 0;
        role_val[R_XSDIR] = c >= 0 ? mx_cp[c].a[2] : m_alloc(0x40);
        role_val[R_XSAM] = c >= 0 ? mx_cp[c].a[3] : m_alloc(0x40);
        if (c >= 0 && rn(4) == 0) {   /* el directorio, sin referencias (dataRemoveSDir puede quitarlo) */
            for (uint32_t s = mx_cp[c].a[2], k = 0; k < 4096 && rd16(s) != 0xFFFF; k++, s += 0x20) wr16(s + 2, 0);
        }
        role_val[R_XTYPE] = rn(16) ? rn(5) : rn(0x100);
        role_val[R_XREM] = rn(2);
        {
            int k = mx_kind;
            if (k < 0) k = role_val[R_XTYPE] < 5 ? (int)role_val[R_XTYPE] : 0;   /* InsertData: la tabla del tipo */
            role_val[R_XID] = mx_pick_id(k);
            if (mx_kind < 0 && (k == 2 || k == 3) && rn(8)) role_val[R_XID] &= 0x3FFF;   /* InsertData pone el bit él */
        }
        role_val[R_XDATA] = rn(8) ? m_alloc(0x20) : 0;
        /* efectos: el FX_TAB y su número de un grupo de efectos del banco */
        role_val[R_XFX] = m_alloc(0x40);
        role_val[R_XNUM] = rn(8);
        if (c >= 0)
            for (uint32_t g = mx_cp[c].a[0], k = 0; k < 64 && rd32(g) != 0xFFFFFFFFu; k++, g = mx_cp[c].a[0] + rd32(g))
                if (rd16(g + 6) == 1 && rd16(g + 4) == role_val[R_XGID]) {
                    uint32_t fd = mx_cp[c].a[0] + rd32(g + 0x1C);
                    role_val[R_XFX] = fd + 4;
                    role_val[R_XNUM] = rn(4) ? rd16(fd) : rn(8);
                }
        if (mx_kind == 3 && rn(4)) role_val[R_XNUM] = rn(0x20);
        role_val[R_XARAM] = rn(4) ? rd32(MX_GSCUR) + 0x60C : m_alloc(0xC);
        role_val[R_XSMP] = m_alloc(0x20);
        role_val[R_XOUT] = m_alloc(0x4);
        role_val[R_XBASE] = rn(4) ? 0x4000 : 0x20 * rn(0x8000);
        role_val[R_XLEN] = rn(4) ? 0x600000 : 0x20 * rn(0x8000);
        /* una entrada de las tablas (p1/p2 de los comparadores) */
        {
            static const uint32_t tb[4] = {MX_KEYMAP, MX_CURVE, MX_MACSUB, MX_SDIRS};
            role_val[R_XENT] = tb[rn(4)] + 4 * rn(0x40);
        }
    }
    mx_voces();   /* T8.10 (A): al final, para no mover el azar de lo de T8.9 */
    mx_trabajos();   /* RKO (18/11/26 23:53) — T8.10 (C): las colas de trabajos, tras las voces */
    if (mx_vol) mx_volumenes();   /* T8.10 (R) */
    mx_macros();   /* T8.11 (A): al final, para no mover el azar de lo anterior */
    mx_entradas();   /* RKO (19/11/26 07:27) — T8.12 (C): el mundo MIDI, tras las macros */
    if (mx_b12) mx_adsr();   /* RKO (19/11/26 07:28) — T8.12 (B): al final y solo con las 15 de B */
    if (mx_dsp_on) mx_dsp();   /* RKO (19/11/26 10:08) — T8.13 (A): al final y solo con las de hw_dspctrl.c */
    if (mx_b13) mx_b13_mundo();   /* RKO (19/11/26 10:20) — T8.13 (B): después, solo con 3 funciones de B */
    mx_c13();   /* RKO (19/11/26 10:22) — T8.13 (C): al final; solo hace algo con salCalcVolume y sndBSearch */
    if (mx_a14) mx_seq();   /* RKO (19/11/26 13:39) — T8.14 (A): al final (antes de mx_b14) y solo con las 17 de seq.c */
    if (mx_b14) mx_b14_mundo();   /* RKO (19/11/26 13:26) — T8.14 (B): al final y solo con las 18 de B */
    if (mx_c14) mx_c14_mundo();   /* RKO (19/11/26 13:53) — T8.14 (C): al final y solo con las 18 de C */
}

/* ==== RKO (23/11/26 06:47) — T8.20 (D): modo hvqm4 — el decodificador de vídeo de Hudson (hvqm4dec.c del DOL) con flujos reales ====
 * Los .h4m se leen de la ISO por el FST (pread: nada se extrae a disco). Para cada fotograma I elegido, el ASM DEL JUEGO prepara el
 * estado como el reproductor (fn_800CAC08 → fn_800CB8CC): HVQM4InitDecoder(), HVQM4InitSeqObj(seq, &info), HVQM4BuffSize(seq),
 * HVQM4SetBuffer(seq, workbuff) y HVQM4DecodeIpic(seq, fotograma + 4, present), en el intérprete y con todos los callees seguidos.
 * La función bajo prueba se para en su ENTRADA (bl o salto de cola hacia ella; para las de la API, la propia llamada del guion):
 * una primera pasada cuenta las entradas (N) y la segunda guarda K instantáneas (paradas=K; la 1.ª, la última y el resto repartidas
 * con la semilla) con los registros de argumento y la memoria del decodificador. Cada caso toma una instantánea (en ciclo) y la pone
 * encima del caso aleatorio: el .bss del decodificador (lbl_8024DBB8..lbl_8024E5FC), SeqObj, VideoInfo, workbuff, el fotograma,
 * present y la pila del guion (sus marcos, p. ej. el StackState de IpicPlaneDec, quedan en la zona de pruebas y SÍ se comparan; la
 * pila del intérprete del caso es otra). Los argumentos son los registros de la parada. El resto de la memoria sigue aleatorio.
 * Mapa (zona de pruebas): SeqObj 0x80A00000, VideoInfo 0x80A00040, workbuff 0x80A00100, fotograma 0x80A20000 (relleno de 0x00 tras
 * él: getBit/getByte leen hasta 3 B de más), present 0x80A40000 (Y 640×480, U y V 320×240 seguidos, como el SDK 1.5), pila del
 * guion 0x80AB8000-0x80AC0000.
 * --mode-opt (lo pone tools/ppcdiff.py salvo ref):
 *   fich=Tomy,opening,ending,8ing   ficheros (índice de h4m_play); por defecto los cuatro
 *   i=K[,K…] | i=mitad | i=primero | i=ultimo | i=todos   qué fotogramas I de cada fichero (ordinal entre sus I, base 0; se
 *                                   pueden mezclar: i=0,mitad,ultimo); por defecto «mitad». «todos» = los 190 con los cuatro ficheros:
 *                                   útil para las que entran una vez por fotograma (MakeNest, IpicDcvDec…), con paradas bajas
 *   paradas=K                       instantáneas por fotograma (24 por defecto; las de la API tienen 1 entrada por fotograma)
 *   ref=RUTA                        build/hvqm4_ref/fotogramas.tsv: cada fotograma preparado se compara con ella (sha1 Y/U/V)
 *   todos                           en vez de casos: el asm decodifica TODOS los I de los ficheros elegidos (cada uno desde un
 *                                   SetBuffer limpio) y los compara con ref; sale con 1 si alguno no casa (la comprobación --asm)
 *   volcar=DIR                      con «todos» o en la preparación: escribe present de cada I en DIR/<fichero>_<idx>.yuv (para
 *                                   buscar el primer bloque distinto frente a `scon4-core video comprobar --volcar`; solo build/)
 * ---- RKO (23/11/26 10:23) — T8.21 (D): fotogramas P (y B, si hubiera) ----
 * Para un fotograma P, el asm del juego decodifica desde el I ANTERIOR hasta el P pedido, en orden, con las tres imágenes del
 * reproductor y su intercambio (fn_800CB8CC: pasada +0x3F4, presente +0x3F8, futura +0x3FC; antes de un I o un P, pasada ↔ futura;
 * I → HVQM4DecodeIpic(seq, f + 4, presente); P → HVQM4DecodePpic(seq, f + 4, presente, pasada); B → HVQM4DecodeBpic(seq, f + 4,
 * presente, pasada, futura); tras un I o un P, presente ↔ futura). Al empezar: pasada = img1, presente = img0 (= present de T8.20),
 * futura = img2, todas a 0. Las entradas de la función solo se cuentan en el guion de la API (InitDecoder…SetBuffer) y en el
 * fotograma pedido, no en los intermedios; la 2.ª pasada sigue desde una copia de la memoria tomada antes del fotograma pedido (no
 * decodifica dos veces la cadena). El fotograma pedido se compara con la referencia (también los P) y se puede volcar.
 * Mapa añadido: img1 0x80AC0000, img2 0x80B40000 (0x78000 cada una; la zona entera hasta 0x80BB8000 va en las instantáneas de los P;
 * en las de los I, img1/img2 quedan aleatorias como en T8.20).
 *   p=K[,K…] | p=primero | p=mitad | p=ultimo | p=todos | p=azar:N   fotogramas P de cada fichero (ordinal entre sus P, base 0)
 *   idx=K[,K…]                      fotogramas por su índice de decodificación (el de fotogramas.tsv), de cualquier tipo
 *                                   sin i=, p= ni idx=: i=mitad,p=mitad (un I y un P por fichero; los que no entran en uno, se saltan)
 *   todos=seguido [hasta=N]         en vez de casos: el asm decodifica TODOS los fotogramas (I y P) de cada fichero elegido EN ORDEN
 *                                   desde un único SetBuffer, como el reproductor (los N primeros con hasta=), y los compara con ref;
 *                                   con volcar=, cada uno a DIR/<fichero>_<idx>.yuv (el oráculo de `scon4-core video comprobar
 *                                   --asm-volcado`). «todos» a secas sigue siendo el de T8.20 (cada I desde un SetBuffer limpio) */
#define HV_SEQ 0x80A00000u
#define HV_INFO 0x80A00040u
#define HV_WB 0x80A00100u
#define HV_WB_MAX (0x80A20000u - HV_WB)
#define HV_FRAME 0x80A20000u
#define HV_FRAME_MAX 0x20000u
#define HV_OUT 0x80A40000u
#define HV_PILA_LO 0x80AB8000u
#define HV_PILA_HI 0x80AC0000u
#define HV_IMG1 0x80AC0000u   /* T8.21 (D): las otras dos imágenes del reproductor */
#define HV_IMG2 0x80B40000u
#define HV_IMG_FIN 0x80BB8000u
#define HV_IMG_MAX 0x78000u
#define HV_G_LO 0x8024DBB8u   /* .bss de hvqm4dec.c: lbl_8024DBB8 (0x200), lbl_8024DDB8 (0x40), lbl_8024DDF8 (0x800), lbl_8024E5F8/FC */
#define HV_G_HI 0x8024E600u
#define HV_NA (HV_FRAME - HV_SEQ)     /* SeqObj + VideoInfo + workbuff */
#define HV_NB (HV_PILA_HI - HV_OUT)   /* present (img0) + pila del guion */
#define HV_NC (HV_IMG_FIN - HV_IMG1)  /* img1 + img2 (T8.21) */
#define HV_NG (HV_G_HI - HV_G_LO)
/* las funciones de la API en el DOL (config/G4NJDA/symbols.txt) */
#define HV_F_INITDEC 0x801DDCA8u
#define HV_F_INITSEQ 0x801DDECCu
#define HV_F_BUFFSIZE 0x801DDEF0u
#define HV_F_SETBUF 0x801DDF58u
#define HV_F_DECI 0x801DE61Cu
#define HV_F_DECP 0x801DEA70u   /* T8.21 (D) */
#define HV_F_DECB 0x801DEA94u
static const char* const hv_nombres[4] = {"Tomy", "opening", "ending", "8ing"};   /* lbl_80210578 (índice de h4m_play) */
typedef struct HvFich {
    int n;                 /* índice de h4m_play */
    uint32_t off, tam;     /* en la ISO */
    uint8_t cab[0x44];
    int nv;                /* T8.21 (D): todos los fotogramas de vídeo, en orden de decodificación (índice = el de fotogramas.tsv) */
    uint32_t *v_off, *v_tam;   /* desplazamiento (en el fichero) de la carga (tras id1/id2/tamaño) y tamaño */
    uint8_t* v_tipo;       /* id2: 0x10 I, 0x20 P, 0x30 B */
    int ni, np;            /* fotogramas I y P */
    uint32_t *i_v, *p_v;   /* índice de cada I / cada P */
} HvFich;
typedef struct HvSnap {
    uint32_t r[8], r1;
    double f[8];
    int fot;               /* qué fotograma preparado (hv_fot) */
    uint64_t ocur;         /* número de entrada (1…N) */
    uint8_t *a, *b, *c, *g;    /* HV_NA, HV_NB, HV_NC (NULL en los I: img1/img2 quedan aleatorias), HV_NG bytes */
} HvSnap;
typedef struct HvFot {
    int fich;              /* fichero (hv_fi) */
    uint32_t v;            /* índice de decodificación del fotograma pedido */
    uint64_t n;            /* entradas de la función (API + fotograma pedido) */
    uint8_t* frame;        /* HV_FRAME_MAX bytes tal como quedan en la zona */
} HvFot;
/* T8.21 (D): la copia de la memoria antes del fotograma pedido (para la 2.ª pasada) */
typedef struct HvCk {
    uint8_t* mem;
    uint64_t c0;           /* entradas contadas hasta ahí (las del guion de la API) */
    uint32_t b[3];         /* pasada, presente, futura */
} HvCk;
static HvFich hv_fi[4];
static int hv_nfi;
static HvFot* hv_fot;
static int hv_nfot, hv_capfot;
static HvSnap* hv_snap;
static int hv_nsnap, hv_cap;
static const char* hv_iso;
static int hv_isofd = -1;
/* estado de la preparación (gancho) */
static uint64_t hv_cuenta;
static const uint64_t* hv_quiero;
static int hv_nquiero, hv_sig, hv_fot_act, hv_guardar, hv_contar = 1, hv_conc;
static uint32_t hv_be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }
static void hv_pread(uint64_t off, void* dst, size_t n) {
    size_t h = 0;
    while (h < n) {
        ssize_t r = pread(hv_isofd, (uint8_t*)dst + h, n - h, (off_t)(off + h));
        if (r <= 0) {
            fprintf(stderr, "ppcdiff: modo hvqm4: lectura de la ISO fallida en 0x%llx\n", (unsigned long long)(off + h));
            exit(2);
        }
        h += (size_t)r;
    }
}
/* movie/<nombre>.h4m en el FST de la ISO → off/tam; 0 si no está */
static int hv_fst(const char* nombre, uint32_t* off, uint32_t* tam) {
    uint8_t c[8];
    hv_pread(0x424, c, 8);
    uint32_t fo = hv_be32(c), fs = hv_be32(c + 4);
    uint8_t* f = malloc(fs);
    hv_pread(fo, f, fs);
    uint32_t n = hv_be32(f + 8), fin_movie = 0;
    const char* strs = (const char*)f + 12 * n;
    char quiero[64];
    snprintf(quiero, sizeof quiero, "%s.h4m", nombre);
    int ok = 0;
    for (uint32_t i = 1; i < n && !ok; i++) {
        const uint8_t* e = f + 12 * i;
        const char* nm = strs + (hv_be32(e) & 0xFFFFFF);
        if (e[0] == 1) {
            if (!strcmp(nm, "movie")) fin_movie = hv_be32(e + 8);
            continue;
        }
        if (i < fin_movie && !strcmp(nm, quiero)) *off = hv_be32(e + 4), *tam = hv_be32(e + 8), ok = 1;
    }
    free(f);
    return ok;
}
/* recorre los bloques del .h4m (cabecera 0x44; bloques de 0x14 + tramas de 8 B + carga) y apunta todos los fotogramas de vídeo
 * (T8.21 (D): también los P y los B; antes, solo los I) */
static void hv_indexa(HvFich* h) {
    hv_pread(h->off, h->cab, 0x44);
    if (memcmp(h->cab, "HVQM4 1.5", 9)) {
        fprintf(stderr, "ppcdiff: modo hvqm4: %s.h4m no es HVQM4 1.5\n", hv_nombres[h->n]);
        exit(2);
    }
    uint32_t bloques = hv_be32(h->cab + 0x18), pos = 0x44, cap = 0;
    h->nv = h->ni = h->np = 0;
    for (uint32_t b = 0; b < bloques; b++) {
        uint8_t bh[0x14];
        hv_pread(h->off + pos, bh, 0x14);
        uint32_t tb = hv_be32(bh + 4), p = pos + 0x14, fin = p + tb;
        while (p < fin) {
            uint8_t t[8];
            hv_pread(h->off + p, t, 8);
            uint32_t id1 = (uint32_t)t[0] << 8 | t[1], id2 = (uint32_t)t[2] << 8 | t[3], ft = hv_be32(t + 4);
            if (id1 == 1) {
                if (h->nv == (int)cap) {
                    cap = cap ? 2 * cap : 256;
                    h->v_off = realloc(h->v_off, cap * 4), h->v_tam = realloc(h->v_tam, cap * 4), h->v_tipo = realloc(h->v_tipo, cap);
                    h->i_v = realloc(h->i_v, cap * 4), h->p_v = realloc(h->p_v, cap * 4);
                }
                if (ft > HV_FRAME_MAX - 16) {
                    fprintf(stderr, "ppcdiff: modo hvqm4: fotograma de 0x%x B (máx. 0x%x)\n", ft, HV_FRAME_MAX - 16);
                    exit(2);
                }
                if (id2 != 0x10 && id2 != 0x20 && id2 != 0x30) {
                    fprintf(stderr, "ppcdiff: modo hvqm4: %s: fotograma %d de tipo 0x%x\n", hv_nombres[h->n], h->nv, id2);
                    exit(2);
                }
                if (id2 == 0x10) h->i_v[h->ni++] = (uint32_t)h->nv;
                if (id2 == 0x20) h->p_v[h->np++] = (uint32_t)h->nv;
                h->v_off[h->nv] = p + 8, h->v_tam[h->nv] = ft, h->v_tipo[h->nv] = (uint8_t)id2, h->nv++;
            }
            p += 8 + ft;
        }
        pos = fin;
    }
    if (h->nv && h->v_tipo[0] != 0x10) {
        fprintf(stderr, "ppcdiff: modo hvqm4: %s no empieza por un I\n", hv_nombres[h->n]);
        exit(2);
    }
}
/* una llamada del guion de preparación en el intérprete (pila del guion en la zona); si fn es la función bajo prueba, la
 * propia llamada cuenta como entrada */
static void hv_parada(PpcCpu* c);
static int hv_gancho(PpcCpu* c, uint32_t t, int tail, void* user) {
    (void)tail, (void)user;
    if (t == pd_target.addr) hv_parada(c);
    return PPC_CALL_FOLLOW;
}
static uint32_t hv_llama(uint32_t fn, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    PpcCpu c;
    memset(&c, 0, sizeof c);
    c.r[1] = HV_PILA_HI - 0x40;
    wr32(c.r[1], 0);
    c.r[2] = sda_r2;
    c.r[13] = sda_r13;
    c.r[3] = a0, c.r[4] = a1, c.r[5] = a2, c.r[6] = a3, c.r[7] = a4;
    c.lr = PPC_RET_MAGIC;
    c.pc = fn;
    if (fn == pd_target.addr) hv_parada(&c);
    PpcResult r = ppc_run(&c, hv_gancho, NULL, 4000000000ull);
    if (r.st != PPC_OK) {
        char d[80];
        fprintf(stderr, "ppcdiff: modo hvqm4: el asm de la preparación falla en 0x%08X (%s) addr=0x%08X: %s\n", r.pc,
                ppc_disasm(r.insn, r.pc, d, sizeof d), r.addr, r.msg);
        exit(2);
    }
    return c.r[3];
}
static void hv_parada(PpcCpu* c) {
    if (!hv_contar) return;   /* T8.21 (D): los fotogramas intermedios de la cadena no cuentan */
    hv_cuenta++;
    if (!hv_guardar || hv_sig >= hv_nquiero || hv_quiero[hv_sig] != hv_cuenta) return;
    hv_sig++;
    if (hv_nsnap == hv_cap) hv_cap = hv_cap ? 2 * hv_cap : 32, hv_snap = realloc(hv_snap, (size_t)hv_cap * sizeof *hv_snap);
    if ((uint64_t)(hv_nsnap + 1) * (HV_NA + HV_NB + HV_NG) + (uint64_t)(hv_conc + 1) * HV_NC > (3ull << 30)) {   /* 0,6-1,6 MB cada una */
        fprintf(stderr, "ppcdiff: modo hvqm4: más de 3 GB de instantáneas (%d): baja paradas= o el número de fotogramas (i=, p=)\n", hv_nsnap + 1);
        exit(2);
    }
    HvSnap* s = &hv_snap[hv_nsnap++];
    for (int i = 0; i < 8; i++) s->r[i] = c->r[3 + i], s->f[i] = c->f[1 + i].d;
    s->r1 = c->r[1];
    s->fot = hv_fot_act;
    s->ocur = hv_cuenta;
    int conc = hv_fi[hv_fot[hv_fot_act].fich].v_tipo[hv_fot[hv_fot_act].v] != 0x10;   /* P o B: también img1/img2 */
    s->a = malloc(HV_NA), s->b = malloc(HV_NB), s->g = malloc(HV_NG), s->c = conc ? malloc(HV_NC) : NULL;
    if (!s->a || !s->b || !s->g || (conc && !s->c)) {
        fprintf(stderr, "ppcdiff: modo hvqm4: sin memoria para las instantáneas (baja paradas=)\n");
        exit(2);
    }
    hv_conc += conc;
    memcpy(s->a, gmem_host(HV_SEQ), HV_NA);
    memcpy(s->b, gmem_host(HV_OUT), HV_NB);
    memcpy(s->g, gmem_host(HV_G_LO), HV_NG);
    if (conc) memcpy(s->c, gmem_host(HV_IMG1), HV_NC);
}
static uint32_t hv_tam_img(const HvFich* f) {   /* Y + U + V */
    uint32_t w = (uint32_t)f->cab[0x34] << 8 | f->cab[0x35], h = (uint32_t)f->cab[0x36] << 8 | f->cab[0x37];
    return w * h + 2 * (w / f->cab[0x38]) * (h / f->cab[0x39]);
}
/* el guion de la API del reproductor (fn_800CB120): memoria de la zona a 0, InitDecoder, InitSeqObj, BuffSize, SetBuffer */
static void hv_api(const HvFich* f) {
    memset(gmem_host(HV_SEQ), 0, HV_PILA_HI - HV_SEQ);
    memset(gmem_host(HV_IMG1), 0, HV_NC);   /* T8.21 (D) */
    memcpy(gmem_host(HV_INFO), f->cab + 0x34, 6);   /* VideoInfo: ancho, alto (be16), h_samp, v_samp: lo que el reproductor copia a +0x38 */
    hv_llama(HV_F_INITDEC, 0, 0, 0, 0, 0);
    hv_llama(HV_F_INITSEQ, HV_SEQ, HV_INFO, 0, 0, 0);
    uint32_t bs = hv_llama(HV_F_BUFFSIZE, HV_SEQ, 0, 0, 0, 0);
    if (bs > HV_WB_MAX) {
        fprintf(stderr, "ppcdiff: modo hvqm4: HVQM4BuffSize = 0x%x (máx. 0x%x)\n", bs, HV_WB_MAX);
        exit(2);
    }
    hv_llama(HV_F_SETBUF, HV_SEQ, HV_WB, 0, 0, 0);
    if (hv_tam_img(f) > HV_IMG_MAX) {
        fprintf(stderr, "ppcdiff: modo hvqm4: %s: la imagen no cabe en 0x%x B\n", hv_nombres[f->n], HV_IMG_MAX);
        exit(2);
    }
}
/* el fotograma v en la zona, con relleno de 0 detrás */
static void hv_carga(const HvFich* f, uint32_t v) {
    memset(gmem_host(HV_FRAME), 0, HV_FRAME_MAX);
    hv_pread((uint64_t)f->off + f->v_off[v], gmem_host(HV_FRAME), f->v_tam[v]);
}
/* fn_800CB8CC con el fotograma ya en la zona: b = {pasada (+0x3F4), presente (+0x3F8), futura (+0x3FC)}; devuelve dónde se decodificó.
 * (La validez de cada imagen, +0 de cada una en el reproductor, no se modela: desde un I siempre hay pasada.) */
static uint32_t hv_decodifica(const HvFich* f, uint32_t v, uint32_t b[3]) {
    int t = f->v_tipo[v];
    uint32_t x, dst;
    if (t != 0x30) x = b[0], b[0] = b[2], b[2] = x;
    dst = b[1];
    if (t == 0x10) hv_llama(HV_F_DECI, HV_SEQ, HV_FRAME + 4, b[1], 0, 0);
    else if (t == 0x20) hv_llama(HV_F_DECP, HV_SEQ, HV_FRAME + 4, b[1], b[0], 0);
    else hv_llama(HV_F_DECB, HV_SEQ, HV_FRAME + 4, b[1], b[0], b[2]);
    if (t != 0x30) x = b[1], b[1] = b[2], b[2] = x;
    return dst;
}
/* el guion del reproductor para el fotograma t de f: la API y la cadena desde el I anterior; devuelve dónde quedó t. Con ck,
 * guarda la memoria justo antes de decodificar t (para seguir desde ahí en la 2.ª pasada) */
static uint32_t hv_prepara(const HvFich* f, uint32_t t, HvCk* ck) {
    hv_contar = 1;
    hv_api(f);
    uint32_t i0 = t, b[3] = {HV_IMG1, HV_OUT, HV_IMG2}, dst = 0;
    while (i0 > 0 && f->v_tipo[i0] != 0x10) i0--;
    for (uint32_t v = i0; v <= t; v++) {
        hv_carga(f, v);
        hv_contar = v == t;
        if (v == t && ck) {
            ck->c0 = hv_cuenta;
            memcpy(ck->b, b, sizeof ck->b);
            memcpy(ck->mem, mem(), MEM_SZ);
        }
        dst = hv_decodifica(f, v, b);
    }
    hv_contar = 1;
    return dst;
}
static uint32_t hv_reanuda(const HvFich* f, uint32_t t, const HvCk* ck) {
    uint32_t b[3];
    memcpy(mem(), ck->mem, MEM_SZ);
    memcpy(b, ck->b, sizeof b);
    hv_cuenta = ck->c0;
    hv_contar = 1;
    return hv_decodifica(f, t, b);
}
/* sha1 de Y/U/V de la imagen en img frente a la fila (fichero, idx) de ref; 1 = casa, 0 = no, -1 = sin fila */
static char* hv_ref_txt;
static int hv_ref_casa(const HvFich* f, uint32_t idx, uint32_t img, char res[128]) {
    uint32_t w = (uint32_t)f->cab[0x34] << 8 | f->cab[0x35], h = (uint32_t)f->cab[0x36] << 8 | f->cab[0x37];
    uint32_t ny = w * h, nc = (w / f->cab[0x38]) * (h / f->cab[0x39]);
    char y[41], u[41], v[41];
    sha1_hex(gmem_host(img), ny, y);
    sha1_hex(gmem_host(img + ny), nc, u);
    sha1_hex(gmem_host(img + ny + nc), nc, v);
    snprintf(res, 128, "Y %.8s U %.8s V %.8s", y, u, v);
    if (!hv_ref_txt) return -1;
    char clave[64];
    int nk = snprintf(clave, sizeof clave, "\n%s\t%u\t", hv_nombres[f->n], idx);
    const char* p = strstr(hv_ref_txt, clave);
    if (!p) return -1;
    p += nk;   /* tipo disp sha1Y sha1U sha1V … */
    const char* c[5];
    for (int k = 0; k < 5; k++) {
        c[k] = p;
        p = strchr(p, '\t');
        if (!p) return -1;
        p++;
    }
    return !strncmp(c[2], y, 40) && !strncmp(c[3], u, 40) && !strncmp(c[4], v, 40);
}
static void hv_volcar(const char* dir, const HvFich* f, uint32_t idx, uint32_t n, uint32_t img) {
    char r[1024];
    snprintf(r, sizeof r, "%s/%s_%u.yuv", dir, hv_nombres[f->n], idx);
    FILE* o = fopen(r, "wb");
    if (!o || fwrite(gmem_host(img), 1, n, o) != n) {
        fprintf(stderr, "ppcdiff: modo hvqm4: no se puede escribir %s\n", r);
        exit(2);
    }
    fclose(o);
}
static const char* hv_tipo_txt(int t) { return t == 0x10 ? "I" : t == 0x20 ? "P" : "B"; }
static void hv_fot_add(int fi, uint32_t v) {
    if (hv_nfot == hv_capfot) hv_capfot = hv_capfot ? 2 * hv_capfot : 64, hv_fot = realloc(hv_fot, (size_t)hv_capfot * sizeof *hv_fot);
    memset(&hv_fot[hv_nfot], 0, sizeof *hv_fot);
    hv_fot[hv_nfot].fich = fi, hv_fot[hv_nfot].v = v, hv_nfot++;
}
/* i= o p=: ordinales entre los I (lista l, n) o los P de cada fichero */
static void hv_elige(int fi, const char* spec, const uint32_t* l, int n, const char* q) {
    char t2[256];
    snprintf(t2, sizeof t2, "%s", spec);
    for (char* t = strtok(t2, ","); t; t = strtok(NULL, ",")) {
        if (!strcmp(t, "todos")) {
            for (int k = 0; k < n; k++) hv_fot_add(fi, l[k]);
            continue;
        }
        if (!strncmp(t, "azar:", 5)) {   /* N ordinales al azar (con la semilla), sin repetir */
            int N = atoi(t + 5);
            rng_s = opt_seed * 0x9E3779B97F4A7C15ull + 0x5851F42Du * (uint64_t)(fi + 1);
            for (int j = 0; j < N && j < n; j++) {
                int k, dup;
                do {
                    k = (int)(rnd() % (uint64_t)n), dup = 0;
                    for (int z = 0; z < hv_nfot; z++) dup |= hv_fot[z].fich == fi && hv_fot[z].v == l[k];
                } while (dup);
                hv_fot_add(fi, l[k]);
            }
            continue;
        }
        int k = !strcmp(t, "mitad") ? n / 2 : !strcmp(t, "primero") ? 0 : !strcmp(t, "ultimo") ? n - 1 : atoi(t);
        if (k < 0 || k >= n) {
            fprintf(stderr, "ppcdiff: modo hvqm4: %s=%s no vale para %s (%d fotogramas)\n", q, t, hv_nombres[hv_fi[fi].n], n);
            exit(2);
        }
        hv_fot_add(fi, l[k]);
    }
}
/* ==== RKO (23/11/26 10:35) — T8.21 (E): modo hvqm4 con --mode-opt audio — el audio del vídeo (hvqm4/decsnd/ del DOL) con tramas reales ====
 * Con «audio», el modo hvqm4 recorre las tramas de AUDIO (id1 = 0) de los .h4m en vez de los fotogramas. Para cada trama pedida, el ASM
 * DEL JUEGO prepara el estado como el reproductor (fn_800CB6E0 → fn_800CB644): el estado de HVQM4DecSoundCreate (0x24 B en HV_WB: las
 * 8 B de cabecera + 0x3C y +0x20 = el byte de formato; el reservador fn_800CA154 es del reproductor y no se ejecuta),
 * HVQM4DecSoundMaxDecodeSize(estado, cabecera + 0x30, 2) y, desde la trama de tipo 1 de su GOP hasta la pedida, en orden,
 * HVQM4DecSoundDecode(estado, cabecera de 8 B de la trama, u32 de muestras de la carga, carga + 4, 0 (player+0x70), salida). Las
 * globales del TU (lbl_8024E600/604/608) empiezan a 0, como tras el arranque. Solo cuentan las entradas de MaxDecodeSize y de la trama
 * pedida; la función se para en su ENTRADA (la llamada del guion o un bl: HVQM4DecodeAdpcmCh2). Cada trama pedida se compara con
 * build/hvqm4_ref/audio.tsv (sha1 del búfer en orden de memoria con cada s16 volteado a little-endian: ch0 = +0, ch1 = +2).
 * Mapa: cabecera de la trama HV_INFO (0x80A00040), estado HV_WB (0x80A00100), trama HV_FRAME (relleno 0), salida HV_OUT, pila del guion
 * HV_PILA; las instantáneas llevan HV_SEQ..+0x200, la trama (0x2000), la salida (0x8000), la pila del guion y .bss 0x8024E600..0x8024E610.
 *   audio                          activa esto (sin él, el modo hvqm4 no cambia)
 *   fich=…                         como siempre (8ing no tiene audio)
 *   a=K[,K…] | a=primero | a=mitad | a=ultimo | a=todos | a=azar:N   tramas de audio de cada fichero (ordinal base 0; por defecto
 *                                  primero,mitad: la de tipo 1 del principio y una de tipo 2)
 *   paradas=K                      instantáneas por trama (24 por defecto)
 *   ref=RUTA                       la referencia (tools/ppcdiff.py pone build/hvqm4_ref/audio.tsv con «audio»)
 *   todos                          en vez de casos: el asm decodifica TODAS las tramas de cada fichero en orden, con un solo estado
 *                                  (el oráculo de `scon4-core video audio`), y las compara con ref; sale con 1 si alguna no casa */
#define HVA_CAB HV_INFO
#define HVA_EST HV_WB
#define HVA_TRAMA HV_FRAME
#define HVA_TRAMA_N 0x2000u
#define HVA_OUT HV_OUT
#define HVA_OUT_N 0x8000u
#define HVA_ZA_N 0x200u
#define HVA_PILA_N (HV_PILA_HI - HV_PILA_LO)
#define HVA_G_LO 0x8024E600u   /* lbl_8024E600, lbl_8024E604, lbl_8024E608 (0x8) */
#define HVA_G_N 0x10u
#define HVA_F_DECODE 0x801DF6CCu
#define HVA_F_MAXDEC 0x801DF820u
typedef struct HvaFich {
    int n;
    uint32_t off, tam;
    uint8_t cab[0x44];
    int na;                 /* tramas de audio */
    uint32_t *a_off, *a_tam;   /* carga (tras la cabecera de 8 B) y su tamaño */
    uint16_t* a_tipo;       /* id2: 1 = con cabecera ADPCM, 2 = sigue */
} HvaFich;
typedef struct HvaSnap {
    uint32_t r[8], r1;
    double f[8];
    int q;                  /* qué trama pedida */
    uint8_t *za, *tr, *out, *pila, *g;
} HvaSnap;
typedef struct HvaPed { int fich, a; uint64_t n; } HvaPed;
static int hva_on;
static HvaFich hva_fi[4];
static int hva_nfi;
static HvaPed* hva_ped;
static int hva_nped, hva_capped;
static HvaSnap* hva_snap;
static int hva_nsnap, hva_capsnap;
static char* hva_ref_txt;
static uint64_t hva_cuenta;
static const uint64_t* hva_quiero;
static int hva_nquiero, hva_sig, hva_q, hva_guardar, hva_contar;
static void hva_indexa(HvaFich* h) {
    hv_pread(h->off, h->cab, 0x44);
    if (memcmp(h->cab, "HVQM4 1.5", 9)) {
        fprintf(stderr, "ppcdiff: modo hvqm4 (audio): %s.h4m no es HVQM4 1.5\n", hv_nombres[h->n]);
        exit(2);
    }
    uint32_t bloques = hv_be32(h->cab + 0x18), pos = 0x44, cap = 0;
    for (uint32_t b = 0; b < bloques; b++) {
        uint8_t bh[0x14];
        hv_pread(h->off + pos, bh, 0x14);
        uint32_t p = pos + 0x14, fin = p + hv_be32(bh + 4);
        while (p < fin) {
            uint8_t t[8];
            hv_pread(h->off + p, t, 8);
            uint32_t id1 = (uint32_t)t[0] << 8 | t[1], id2 = (uint32_t)t[2] << 8 | t[3], ft = hv_be32(t + 4);
            if (id1 == 0) {
                if (h->na == (int)cap) {
                    cap = cap ? 2 * cap : 256;
                    h->a_off = realloc(h->a_off, cap * 4), h->a_tam = realloc(h->a_tam, cap * 4), h->a_tipo = realloc(h->a_tipo, cap * 2);
                }
                if (ft < 4 || ft > HVA_TRAMA_N - 16) {
                    fprintf(stderr, "ppcdiff: modo hvqm4 (audio): trama de audio de 0x%x B\n", ft);
                    exit(2);
                }
                h->a_off[h->na] = p + 8, h->a_tam[h->na] = ft, h->a_tipo[h->na] = (uint16_t)id2, h->na++;
            }
            p += 8 + ft;
        }
        pos = fin;
    }
}
static void hva_parada(PpcCpu* c) {
    if (!hva_contar) return;
    hva_cuenta++;
    if (!hva_guardar || hva_sig >= hva_nquiero || hva_quiero[hva_sig] != hva_cuenta) return;
    hva_sig++;
    if (hva_nsnap == hva_capsnap) hva_capsnap = hva_capsnap ? 2 * hva_capsnap : 32, hva_snap = realloc(hva_snap, (size_t)hva_capsnap * sizeof *hva_snap);
    HvaSnap* s = &hva_snap[hva_nsnap++];
    for (int i = 0; i < 8; i++) s->r[i] = c->r[3 + i], s->f[i] = c->f[1 + i].d;
    s->r1 = c->r[1];
    s->q = hva_q;
    s->za = malloc(HVA_ZA_N), s->tr = malloc(HVA_TRAMA_N), s->out = malloc(HVA_OUT_N), s->pila = malloc(HVA_PILA_N), s->g = malloc(HVA_G_N);
    if (!s->za || !s->tr || !s->out || !s->pila || !s->g) {
        fprintf(stderr, "ppcdiff: modo hvqm4 (audio): sin memoria para las instantáneas\n");
        exit(2);
    }
    memcpy(s->za, gmem_host(HV_SEQ), HVA_ZA_N);
    memcpy(s->tr, gmem_host(HVA_TRAMA), HVA_TRAMA_N);
    memcpy(s->out, gmem_host(HVA_OUT), HVA_OUT_N);
    memcpy(s->pila, gmem_host(HV_PILA_LO), HVA_PILA_N);
    memcpy(s->g, gmem_host(HVA_G_LO), HVA_G_N);
}
static int hva_gancho(PpcCpu* c, uint32_t t, int tail, void* user) {
    (void)tail, (void)user;
    if (t == pd_target.addr) hva_parada(c);
    return PPC_CALL_FOLLOW;
}
/* una llamada del guion con 6 argumentos (r3-r8) */
static uint32_t hva_llama(uint32_t fn, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    PpcCpu c;
    memset(&c, 0, sizeof c);
    c.r[1] = HV_PILA_HI - 0x40;
    wr32(c.r[1], 0);
    c.r[2] = sda_r2;
    c.r[13] = sda_r13;
    c.r[3] = a0, c.r[4] = a1, c.r[5] = a2, c.r[6] = a3, c.r[7] = a4, c.r[8] = a5;
    c.lr = PPC_RET_MAGIC;
    c.pc = fn;
    if (fn == pd_target.addr) hva_parada(&c);
    PpcResult r = ppc_run(&c, hva_gancho, NULL, 4000000000ull);
    if (r.st != PPC_OK) {
        char d[80];
        fprintf(stderr, "ppcdiff: modo hvqm4 (audio): el asm de la preparación falla en 0x%08X (%s) addr=0x%08X: %s\n", r.pc,
                ppc_disasm(r.insn, r.pc, d, sizeof d), r.addr, r.msg);
        exit(2);
    }
    return c.r[3];
}
/* el estado como lo deja HVQM4DecSoundCreate y la llamada de fn_800CB6E0 a MaxDecodeSize (el divisor del reproductor es
 * fn_800CA918() + 1; aquí 2) */
static void hva_inicio(const HvaFich* f) {
    memset(gmem_host(HV_SEQ), 0, HV_PILA_HI - HV_SEQ);
    memset(gmem_host(HVA_G_LO), 0, 0xC);
    memcpy(gmem_host(HVA_EST), f->cab + 0x3C, 8);
    wr32(HVA_EST + 0x20, rd8(HVA_EST + 2));
    hva_llama(HVA_F_MAXDEC, HVA_EST, hv_be32(f->cab + 0x30), 2, 0, 0, 0);
}
/* una trama: cabecera, carga (con relleno 0) y HVQM4DecSoundDecode; devuelve el número de muestras */
static uint32_t hva_trama(const HvaFich* f, int a) {
    uint8_t t[8] = {0, 0, (uint8_t)(f->a_tipo[a] >> 8), (uint8_t)f->a_tipo[a], (uint8_t)(f->a_tam[a] >> 24), (uint8_t)(f->a_tam[a] >> 16),
                    (uint8_t)(f->a_tam[a] >> 8), (uint8_t)f->a_tam[a]};
    memcpy(gmem_host(HVA_CAB), t, 8);
    memset(gmem_host(HVA_TRAMA), 0, HVA_TRAMA_N);
    hv_pread((uint64_t)f->off + f->a_off[a], gmem_host(HVA_TRAMA), f->a_tam[a]);
    uint32_t n = rd32(HVA_TRAMA);
    if ((uint64_t)n * 4 > HV_PILA_LO - HVA_OUT) {
        fprintf(stderr, "ppcdiff: modo hvqm4 (audio): %s trama %d de %u muestras\n", hv_nombres[f->n], a, n);
        exit(2);
    }
    hva_llama(HVA_F_DECODE, HVA_EST, HVA_CAB, n, HVA_TRAMA + 4, 0, HVA_OUT);
    return n;
}
/* sha1 de la salida (ch0 = +0, ch1 = +2, little-endian) frente a la fila (fichero, trama); 1 = casa, 0 = no, -1 = sin fila */
static int hva_ref_casa(const HvaFich* f, int a, uint32_t n, char res[48]) {
    uint8_t* le = malloc((size_t)n * 4 + 1);
    const uint8_t* o = gmem_host(HVA_OUT);
    for (uint32_t i = 0; i < 2 * n; i++) le[2 * i] = o[2 * i + 1], le[2 * i + 1] = o[2 * i];
    char s[41];
    sha1_hex(le, (size_t)n * 4, s);
    free(le);
    snprintf(res, 48, "%.8s", s);
    if (!hva_ref_txt) return -1;
    char clave[64];
    int nk = snprintf(clave, sizeof clave, "\n%s\t%d\t", hv_nombres[f->n], a);
    const char* p = strstr(hva_ref_txt, clave);
    if (!p) return -1;
    p += nk;   /* gop tipo muestras sha1 … */
    for (int k = 0; k < 3 && p; k++) p = strchr(p, '\t'), p = p ? p + 1 : NULL;
    return p && !strncmp(p, s, 40);
}
/* la trama pedida a de f, desde la de tipo 1 de su GOP; solo cuentan MaxDecodeSize y la pedida */
static uint32_t hva_prepara(const HvaFich* f, int a) {
    int g = a;
    while (g > 0 && f->a_tipo[g] != 1) g--;
    hva_contar = 1;
    hva_inicio(f);
    hva_contar = 0;
    for (int j = g; j < a; j++) hva_trama(f, j);
    hva_contar = 1;
    uint32_t n = hva_trama(f, a);
    hva_contar = 0;
    return n;
}
static void hva_pide(int fi, int a) {
    for (int i = 0; i < hva_nped; i++)
        if (hva_ped[i].fich == fi && hva_ped[i].a == a) return;
    if (hva_nped == hva_capped) hva_capped = hva_capped ? 2 * hva_capped : 32, hva_ped = realloc(hva_ped, (size_t)hva_capped * sizeof *hva_ped);
    hva_ped[hva_nped].fich = fi, hva_ped[hva_nped].a = a, hva_ped[hva_nped].n = 0, hva_nped++;
}
static void hva_setup(void) {
    const char* known[] = {"audio", "fich", "a", "paradas", "ref", "todos"};
    for (int m = 0; m < nmopt; m++) {
        int ok = 0;
        for (size_t k = 0; k < sizeof known / sizeof known[0]; k++) ok |= !strcmp(mopt_k[m], known[k]);
        if (!ok) {
            fprintf(stderr, "ppcdiff: modo hvqm4 (audio): --mode-opt «%s» desconocida (audio, fich=, a=, paradas=, ref=, todos)\n", mopt_k[m]);
            exit(2);
        }
    }
    hva_on = 1;
    hv_isofd = open(hv_iso, O_RDONLY);
    if (hv_isofd < 0) {
        perror(hv_iso);
        exit(2);
    }
    const char* fs = mopt("fich") ? mopt("fich") : "Tomy,opening,ending";
    char tmp[256];
    snprintf(tmp, sizeof tmp, "%s", fs);
    for (char* t = strtok(tmp, ","); t; t = strtok(NULL, ",")) {
        int n = -1;
        for (int k = 0; k < 4; k++)
            if (!strcmp(t, hv_nombres[k])) n = k;
        if (n < 0 || hva_nfi >= 4) {
            fprintf(stderr, "ppcdiff: modo hvqm4 (audio): fich=%s no vale (Tomy, opening, ending, 8ing)\n", t);
            exit(2);
        }
        HvaFich* h = &hva_fi[hva_nfi++];
        memset(h, 0, sizeof *h);
        h->n = n;
        if (!hv_fst(hv_nombres[n], &h->off, &h->tam)) {
            fprintf(stderr, "ppcdiff: modo hvqm4 (audio): movie/%s.h4m no está en el FST de %s\n", hv_nombres[n], hv_iso);
            exit(2);
        }
        hva_indexa(h);
    }
    if (mopt("ref")) {
        FILE* r = fopen(mopt("ref"), "rb");
        if (r) {
            fseek(r, 0, SEEK_END);
            long n = ftell(r);
            fseek(r, 0, SEEK_SET);
            hva_ref_txt = malloc((size_t)n + 2);
            hva_ref_txt[0] = '\n';
            if (fread(hva_ref_txt + 1, 1, (size_t)n, r) != (size_t)n) n = 0;
            hva_ref_txt[n + 1] = 0;
            fclose(r);
        } else
            printf("  modo hvqm4 (audio): aviso: sin la referencia %s (no se comprueba la preparación)\n", mopt("ref"));
    }
    uint8_t* guarda = malloc(MEM_SZ);   /* la preparación ensucia la memoria: se deja como estaba */
    memcpy(guarda, mem(), MEM_SZ);
    if (mopt("todos")) {
        int tot = 0, bien = 0, sin = 0;
        for (int fi = 0; fi < hva_nfi; fi++) {
            const HvaFich* f = &hva_fi[fi];
            int bf = 0;
            memcpy(mem(), guarda, MEM_SZ);
            hva_contar = 0;
            hva_inicio(f);
            for (int a = 0; a < f->na; a++) {
                uint32_t n = hva_trama(f, a);
                char res[48];
                int c = hva_ref_casa(f, a, n, res);
                tot++, bien += c == 1, bf += c == 1, sin += c < 0;
                if (c != 1) printf("  modo hvqm4 (audio): asm %s trama %d (tipo %u, %u muestras): %s %s\n", hv_nombres[f->n], a, f->a_tipo[a], n,
                                   res, c < 0 ? "SIN FILA EN LA REFERENCIA" : "DISTINTA DE LA REFERENCIA");
            }
            printf("  modo hvqm4 (audio): asm %s: %d/%d tramas de audio (seguidas) iguales a la referencia\n", hv_nombres[f->n], bf, f->na);
            fflush(stdout);
        }
        printf("modo hvqm4 (audio, todos): el asm del juego, %d/%d tramas de audio iguales a la referencia%s\n", bien, tot,
               sin ? " (algunas sin fila)" : "");
        exit(bien == tot ? 0 : 1);
    }
    int K = mopt("paradas") ? atoi(mopt("paradas")) : 24;
    if (K < 1) K = 1;
    const char* sel = mopt("a") ? mopt("a") : "primero,mitad";
    for (int fi = 0; fi < hva_nfi; fi++) {
        const HvaFich* f = &hva_fi[fi];
        if (!f->na) {
            printf("  modo hvqm4 (audio): %s no tiene audio\n", hv_nombres[f->n]);
            continue;
        }
        char t2[256];
        snprintf(t2, sizeof t2, "%s", sel);
        for (char* t = strtok(t2, ","); t; t = strtok(NULL, ",")) {
            if (!strcmp(t, "primero")) hva_pide(fi, 0);
            else if (!strcmp(t, "mitad")) hva_pide(fi, f->na / 2);
            else if (!strcmp(t, "ultimo")) hva_pide(fi, f->na - 1);
            else if (!strcmp(t, "todos")) for (int a = 0; a < f->na; a++) hva_pide(fi, a);
            else if (!strncmp(t, "azar:", 5)) {
                rng_s = opt_seed * 0x9E3779B97F4A7C15ull + 0xA0D10u + (uint64_t)fi;
                for (int k = atoi(t + 5); k > 0; k--) hva_pide(fi, (int)(rnd() % (uint64_t)f->na));
            } else {
                long v = atol(t);
                if (v < 0 || v >= f->na) {
                    fprintf(stderr, "ppcdiff: modo hvqm4 (audio): a=%s no vale para %s (%d tramas)\n", t, hv_nombres[f->n], f->na);
                    exit(2);
                }
                hva_pide(fi, (int)v);
            }
        }
    }
    printf("  modo hvqm4 (audio): %s; preparación con el asm del juego (estado de DecSoundCreate, MaxDecodeSize y las tramas desde la "
           "de tipo 1 de su GOP) y parada en la entrada de %s\n", fs, pd_target.name);
    uint64_t total = 0;
    for (int q = 0; q < hva_nped; q++) {
        HvaPed* pe = &hva_ped[q];
        const HvaFich* f = &hva_fi[pe->fich];
        memcpy(mem(), guarda, MEM_SZ);
        hva_cuenta = 0, hva_guardar = 0;
        uint32_t n = hva_prepara(f, pe->a);
        pe->n = hva_cuenta;
        char res[48];
        int c = hva_ref_casa(f, pe->a, n, res);
        if (c == 0) {
            fprintf(stderr, "ppcdiff: modo hvqm4 (audio): el asm de %s trama %d NO da la referencia (%s): la preparación está mal\n",
                    hv_nombres[f->n], pe->a, res);
            exit(2);
        }
        if (!pe->n) {
            printf("  modo hvqm4 (audio): %s trama %d: %s no se alcanza; sin paradas\n", hv_nombres[f->n], pe->a, pd_target.name);
            continue;
        }
        total += pe->n;
        uint64_t* qq = malloc((size_t)K * sizeof *qq);
        int nq = 0;
        uint64_t N = pe->n;
        if ((uint64_t)K >= N) {
            for (uint64_t j = 1; j <= N; j++) qq[nq++] = j;
        } else {
            qq[nq++] = 1;
            rng_s = opt_seed * 0x9E3779B97F4A7C15ull + (uint64_t)q;
            for (int j = 1; j < K - 1; j++) {
                uint64_t lo = 1 + (N - 1) * (uint64_t)j / (uint64_t)(K - 1), hi = 1 + (N - 1) * (uint64_t)(j + 1) / (uint64_t)(K - 1);
                uint64_t v = lo + (hi > lo ? rnd() % (hi - lo) : 0);
                if (v > qq[nq - 1] && v < N) qq[nq++] = v;
            }
            qq[nq++] = N;
        }
        hva_guardar = 1, hva_quiero = qq, hva_nquiero = nq, hva_sig = 0, hva_q = q;
        memcpy(mem(), guarda, MEM_SZ);
        hva_cuenta = 0;
        hva_prepara(f, pe->a);
        hva_guardar = 0;
        free(qq);
        printf("  modo hvqm4 (audio): %s trama %d (tipo %u, %u muestras, %u B): %llu entradas, %d paradas; asm %s%s\n", hv_nombres[f->n],
               pe->a, f->a_tipo[pe->a], n, f->a_tam[pe->a], (unsigned long long)pe->n, nq, res, c == 1 ? " = referencia" : " (sin referencia)");
        fflush(stdout);
    }
    if (!total) {
        fprintf(stderr, "ppcdiff: modo hvqm4 (audio): %s no se alcanza en ninguna de las tramas elegidas (a=)\n", pd_target.name);
        exit(2);
    }
    memcpy(mem(), guarda, MEM_SZ);
    free(guarda);
    printf("  modo hvqm4 (audio): %d instantáneas; caso c → instantánea c %% %d; los argumentos, los registros de la parada\n", hva_nsnap, hva_nsnap);
}
static void hva_mundo(Input* in) {
    const HvaSnap* s = &hva_snap[(unsigned)cur_cs % (unsigned)hva_nsnap];
    memcpy(gmem_host(HV_SEQ), s->za, HVA_ZA_N);
    memcpy(gmem_host(HVA_TRAMA), s->tr, HVA_TRAMA_N);
    memcpy(gmem_host(HVA_OUT), s->out, HVA_OUT_N);
    memcpy(gmem_host(HV_PILA_LO), s->pila, HVA_PILA_N);
    memcpy(gmem_host(HVA_G_LO), s->g, HVA_G_N);
    int ii = 0, fi = 0;
    uint32_t so = 0;
    for (int i = 0; i < pd_target.nargs; i++) {
        int k = pd_target.kind[i];
        if (k == PK_F32 || k == PK_F64) {
            in->fv[fi] = fi < 8 ? s->f[fi] : 0.0;
            fi++;
        } else {
            in->iv[ii] = ii < 8 ? s->r[ii] : rd32(s->r1 + 8 + so), so += ii < 8 ? 0 : 4;
            ii++;
        }
    }
}
static void hv_setup(void) {
    if (mopt("audio")) { hva_setup(); return; }   /* RKO (23/11/26 10:35) — T8.21 (E): el audio del vídeo (bloque «modo hvqm4 con --mode-opt audio») */
    const char* known[] = {"fich", "i", "p", "idx", "paradas", "ref", "todos", "hasta", "volcar"};
    for (int m = 0; m < nmopt; m++) {
        int ok = 0;
        for (size_t k = 0; k < sizeof known / sizeof known[0]; k++) ok |= !strcmp(mopt_k[m], known[k]);
        if (!ok) {
            fprintf(stderr, "ppcdiff: modo hvqm4: --mode-opt «%s» desconocida (fich=, i=, p=, idx=, paradas=, ref=, todos[=seguido], "
                            "hasta=, volcar=)\n", mopt_k[m]);
            exit(2);
        }
    }
    hv_isofd = open(hv_iso, O_RDONLY);
    if (hv_isofd < 0) {
        perror(hv_iso);
        exit(2);
    }
    const char* fs = mopt("fich") ? mopt("fich") : "Tomy,opening,ending,8ing";
    char tmp[256];
    snprintf(tmp, sizeof tmp, "%s", fs);
    for (char* t = strtok(tmp, ","); t; t = strtok(NULL, ",")) {
        int n = -1;
        for (int k = 0; k < 4; k++)
            if (!strcmp(t, hv_nombres[k])) n = k;
        if (n < 0 || hv_nfi >= 4) {
            fprintf(stderr, "ppcdiff: modo hvqm4: fich=%s no vale (Tomy, opening, ending, 8ing)\n", t);
            exit(2);
        }
        HvFich* h = &hv_fi[hv_nfi++];
        memset(h, 0, sizeof *h);
        h->n = n;
        if (!hv_fst(hv_nombres[n], &h->off, &h->tam)) {
            fprintf(stderr, "ppcdiff: modo hvqm4: movie/%s.h4m no está en el FST de %s\n", hv_nombres[n], hv_iso);
            exit(2);
        }
        hv_indexa(h);
    }
    if (mopt("ref")) {   /* la referencia de T8.19 (no se versiona) */
        FILE* r = fopen(mopt("ref"), "rb");
        if (r) {
            fseek(r, 0, SEEK_END);
            long n = ftell(r);
            fseek(r, 0, SEEK_SET);
            hv_ref_txt = malloc((size_t)n + 2);
            hv_ref_txt[0] = '\n';
            if (fread(hv_ref_txt + 1, 1, (size_t)n, r) != (size_t)n) n = 0;
            hv_ref_txt[n + 1] = 0;
            fclose(r);
        } else
            printf("  modo hvqm4: aviso: sin la referencia %s (no se comprueba la preparación)\n", mopt("ref"));
    }
    const char* volc = mopt("volcar");
    if (volc) {   /* datos del juego: solo bajo una carpeta build/ (se crea si falta) */
        char rp[4096], madre[4096];
        const char* b = strrchr(volc, '/');
        snprintf(madre, sizeof madre, "%.*s", b ? (int)(b - volc) : 1, b ? volc : ".");
        int ok = realpath(madre, rp) != NULL;
        if (ok) snprintf(rp + strlen(rp), sizeof rp - strlen(rp), "/%s", b ? b + 1 : volc);   /* comprobado ANTES de crear nada */
        if (!ok || !strstr(rp, "/build/") || (mkdir(rp, 0755) != 0 && errno != EEXIST)) {
            fprintf(stderr, "ppcdiff: modo hvqm4: volcar=%s tiene que estar bajo una carpeta build/ (los datos del juego no se versionan)\n", volc);
            exit(2);
        }
    }
    uint8_t* guarda = malloc(MEM_SZ);   /* la preparación ensucia la memoria: se deja como estaba (base se toma después) */
    memcpy(guarda, mem(), MEM_SZ);
    asm_max_steps = 4000000000ull;   /* el caso de HVQM4DecodeIpic decodifica un fotograma entero en el intérprete */
    if (mopt("todos") && !strcmp(mopt("todos"), "seguido")) {   /* T8.21 (D): todos los fotogramas en orden, como el reproductor */
        int tot = 0, bien = 0, sin = 0;
        long hasta = mopt("hasta") ? atol(mopt("hasta")) : -1;
        for (int fi = 0; fi < hv_nfi; fi++) {
            const HvFich* f = &hv_fi[fi];
            int bf = 0, nf = 0;
            memcpy(mem(), guarda, MEM_SZ);
            hv_cuenta = 0, hv_guardar = 0;
            hv_api(f);
            uint32_t b[3] = {HV_IMG1, HV_OUT, HV_IMG2};
            for (int v = 0; v < f->nv && (hasta < 0 || v < hasta); v++) {
                hv_carga(f, (uint32_t)v);
                uint32_t dst = hv_decodifica(f, (uint32_t)v, b);
                char res[128];
                int c = hv_ref_casa(f, (uint32_t)v, dst, res);
                tot++, nf++, bien += c == 1, bf += c == 1, sin += c < 0;
                if (c != 1) printf("  modo hvqm4: asm %s idx %d (%s): %s %s\n", hv_nombres[f->n], v, hv_tipo_txt(f->v_tipo[v]), res,
                                   c < 0 ? "SIN FILA EN LA REFERENCIA" : "DISTINTO DE LA REFERENCIA");
                if (volc) hv_volcar(volc, f, (uint32_t)v, hv_tam_img(f), dst);
                if (v % 100 == 99) printf("  modo hvqm4: asm %s: %d fotogramas, %d iguales\n", hv_nombres[f->n], nf, bf), fflush(stdout);
            }
            printf("  modo hvqm4: asm %s: %d/%d fotogramas (I y P, seguidos) iguales a la referencia\n", hv_nombres[f->n], bf, nf);
            fflush(stdout);
        }
        printf("modo hvqm4 (todos=seguido): el asm del juego, %d/%d fotogramas iguales a la referencia%s\n", bien, tot,
               sin ? " (algunos sin fila)" : "");
        exit(bien == tot ? 0 : 1);
    }
    if (mopt("todos")) {   /* la comprobación --asm de T8.20: todos los I de los ficheros elegidos, cada uno desde un SetBuffer limpio */
        int tot = 0, bien = 0, sin = 0;
        for (int fi = 0; fi < hv_nfi; fi++) {
            const HvFich* f = &hv_fi[fi];
            int bf = 0;
            for (int k = 0; k < f->ni; k++) {
                memcpy(mem(), guarda, MEM_SZ);
                hv_cuenta = 0, hv_guardar = 0;
                uint32_t dst = hv_prepara(f, f->i_v[k], NULL);
                char res[128];
                int c = hv_ref_casa(f, f->i_v[k], dst, res);
                tot++, bien += c == 1, bf += c == 1, sin += c < 0;
                if (c != 1) printf("  modo hvqm4: asm %s idx %u (I %d): %s %s\n", hv_nombres[f->n], f->i_v[k], k, res,
                                   c < 0 ? "SIN FILA EN LA REFERENCIA" : "DISTINTO DE LA REFERENCIA");
                if (volc) hv_volcar(volc, f, f->i_v[k], hv_tam_img(f), dst);
            }
            printf("  modo hvqm4: asm %s: %d/%d fotogramas I iguales a la referencia\n", hv_nombres[f->n], bf, f->ni);
            fflush(stdout);
        }
        printf("modo hvqm4 (todos): el asm del juego, %d/%d fotogramas I iguales a la referencia%s\n", bien, tot,
               sin ? " (algunos sin fila)" : "");
        exit(bien == tot ? 0 : 1);
    }
    int K = mopt("paradas") ? atoi(mopt("paradas")) : 24;
    if (K < 1) K = 1;
    /* los fotogramas: i=, p=, idx= por fichero (sin ninguno: i=mitad,p=mitad) */
    int def = !mopt("i") && !mopt("p") && !mopt("idx");
    for (int fi = 0; fi < hv_nfi; fi++) {
        const HvFich* f = &hv_fi[fi];
        if (mopt("i") || def) hv_elige(fi, mopt("i") ? mopt("i") : "mitad", f->i_v, f->ni, "i");
        if (mopt("p") || def) hv_elige(fi, mopt("p") ? mopt("p") : "mitad", f->p_v, f->np, "p");
        if (mopt("idx")) {
            char t2[256];
            snprintf(t2, sizeof t2, "%s", mopt("idx"));
            for (char* t = strtok(t2, ","); t; t = strtok(NULL, ",")) {
                long v = atol(t);
                if (v < 0 || v >= f->nv) {
                    fprintf(stderr, "ppcdiff: modo hvqm4: idx=%s no vale para %s (%d fotogramas)\n", t, hv_nombres[f->n], f->nv);
                    exit(2);
                }
                hv_fot_add(fi, (uint32_t)v);
            }
        }
    }
    printf("  modo hvqm4: %s; preparación con el asm del juego (InitDecoder, InitSeqObj, BuffSize, SetBuffer y los fotogramas desde el "
           "I anterior, con las imágenes del reproductor) y parada en la entrada de %s\n", fs, pd_target.name);
    HvCk ck;
    ck.mem = malloc(MEM_SZ);
    uint64_t total = 0;
    for (int q = 0; q < hv_nfot; q++) {
        HvFot* fo = &hv_fot[q];
        const HvFich* f = &hv_fi[fo->fich];
        uint32_t i0 = fo->v;
        while (i0 > 0 && f->v_tipo[i0] != 0x10) i0--;
        /* 1.ª pasada: contar las entradas y guardar la memoria antes del fotograma pedido */
        memcpy(mem(), guarda, MEM_SZ);
        hv_cuenta = 0, hv_guardar = 0;
        uint32_t dst = hv_prepara(f, fo->v, &ck);
        fo->n = hv_cuenta;
        char res[128];
        int c = hv_ref_casa(f, fo->v, dst, res);
        if (volc) hv_volcar(volc, f, fo->v, hv_tam_img(f), dst);
        if (c == 0) {
            fprintf(stderr, "ppcdiff: modo hvqm4: el asm de %s idx %u (%s) NO da la referencia (%s): la preparación está mal\n",
                    hv_nombres[f->n], fo->v, hv_tipo_txt(f->v_tipo[fo->v]), res);
            exit(2);
        }
        if (!fo->n) {
            printf("  modo hvqm4: %s idx %u (%s, %u tras su I): %s no se alcanza; sin paradas\n", hv_nombres[f->n], fo->v,
                   hv_tipo_txt(f->v_tipo[fo->v]), fo->v - i0, pd_target.name);
            continue;
        }
        total += fo->n;
        /* las entradas que se guardan: la 1.ª, la última y K-2 repartidas (una al azar por tramo, con la semilla) */
        uint64_t* qq = malloc((size_t)K * sizeof *qq);
        int nq = 0;
        uint64_t N = fo->n;
        if ((uint64_t)K >= N) {
            for (uint64_t j = 1; j <= N; j++) qq[nq++] = j;
        } else {
            qq[nq++] = 1;
            rng_s = opt_seed * 0x9E3779B97F4A7C15ull + (uint64_t)q;
            for (int j = 1; j < K - 1; j++) {
                uint64_t lo = 1 + (N - 1) * (uint64_t)j / (uint64_t)(K - 1), hi = 1 + (N - 1) * (uint64_t)(j + 1) / (uint64_t)(K - 1);
                uint64_t v = lo + (hi > lo ? rnd() % (hi - lo) : 0);
                if (v > qq[nq - 1] && v < N) qq[nq++] = v;
            }
            qq[nq++] = N;
        }
        /* 2.ª pasada: guardar (desde la copia si todas las paradas son del fotograma pedido) */
        hv_guardar = 1, hv_quiero = qq, hv_nquiero = nq, hv_sig = 0, hv_fot_act = q;
        if (qq[0] > ck.c0) hv_reanuda(f, fo->v, &ck);
        else {
            memcpy(mem(), guarda, MEM_SZ);
            hv_cuenta = 0;
            hv_prepara(f, fo->v, NULL);
        }
        hv_guardar = 0;
        free(qq);
        fo->frame = malloc(HV_FRAME_MAX);
        memcpy(fo->frame, gmem_host(HV_FRAME), HV_FRAME_MAX);
        printf("  modo hvqm4: %s idx %u (%s, %u tras su I, %u B): %llu entradas, %d paradas; asm %s%s\n", hv_nombres[f->n], fo->v,
               hv_tipo_txt(f->v_tipo[fo->v]), fo->v - i0, f->v_tam[fo->v], (unsigned long long)fo->n, nq, res,
               c == 1 ? " = referencia" : " (sin referencia)");
        fflush(stdout);
    }
    free(ck.mem);
    if (!total) {
        fprintf(stderr, "ppcdiff: modo hvqm4: %s no se alcanza en ninguno de los fotogramas elegidos (i=, p=, idx=)\n", pd_target.name);
        exit(2);
    }
    memcpy(mem(), guarda, MEM_SZ);
    free(guarda);
    int ni = 0;
    for (int i = 0; i < pd_target.nargs; i++)
        if (pd_target.kind[i] != PK_F32 && pd_target.kind[i] != PK_F64) ni++;
    if (ni > 8) printf("  modo hvqm4: aviso: %d argumentos enteros; del 9.º en adelante se leen de la pila del guion\n", ni);
    printf("  modo hvqm4: %d instantáneas; caso c → instantánea c %% %d; los argumentos, los registros de la parada\n", hv_nsnap, hv_nsnap);
}
/* el mundo del caso: la instantánea encima del caso aleatorio, y los argumentos */
static void hv_mundo(Input* in) {
    if (hva_on) { hva_mundo(in); return; }   /* RKO (23/11/26 10:35) — T8.21 (E) */
    const HvSnap* s = &hv_snap[(unsigned)cur_cs % (unsigned)hv_nsnap];
    memcpy(gmem_host(HV_SEQ), s->a, HV_NA);
    memcpy(gmem_host(HV_FRAME), hv_fot[s->fot].frame, HV_FRAME_MAX);
    memcpy(gmem_host(HV_OUT), s->b, HV_NB);
    if (s->c) memcpy(gmem_host(HV_IMG1), s->c, HV_NC);   /* T8.21 (D): las imágenes pasada/futura de los P */
    memcpy(gmem_host(HV_G_LO), s->g, HV_NG);
    int ii = 0, fi = 0;
    uint32_t so = 0;
    for (int i = 0; i < pd_target.nargs; i++) {
        int k = pd_target.kind[i];
        if (k == PK_F32 || k == PK_F64) {
            in->fv[fi] = fi < 8 ? s->f[fi] : 0.0;
            fi++;
        } else {
            in->iv[ii] = ii < 8 ? s->r[ii] : rd32(s->r1 + 8 + so), so += ii < 8 ? 0 : 4;
            ii++;
        }
    }
}

/* el mundo del caso y los argumentos con papel */
static void mode_apply(Input* in) {
    memset(role_val, 0, sizeof role_val);
    memset(role_fval, 0, sizeof role_fval);
    m_next = MODE_LO;
    world_common();
    switch (opt_mode) {
    case M_CHR: world_chr(); break;
    case M_FOBJ: world_fobj(); break;
    case M_LOBJ: world_lobj(); break;
    case M_GOBJ: world_gobj(); break;
    case M_DYN: world_dyn(); break;
    case M_TEAM: world_team(); break;   /* T5.53 */
    case M_COL: world_col(); break;
    case M_BC: world_bc(); break;
    case M_VMCHR: world_vmchr(); break;
    case M_GEN: world_gen(); break;
    case M_PTCL: world_ptcl(); break;
    case M_DISP: world_disp(); break;   /* T5.57 */
    case M_DSUB: world_dsub(); break;
    case M_ANIM: world_anim(); break;
    case M_CARD: world_card(); break;   /* T8.5 */
    case M_MUSYX: world_musyx(); break;   /* T8.9 */
    case M_HVQM4: hv_mundo(in); return;   /* RKO (23/11/26 06:47) — T8.20 (D): los argumentos, de la parada */
    }
    if (opt_vm) return;   /* vmchr: los argumentos son los del caso de VM */
    for (int i = 0; i < pd_target.nargs; i++) {
        int r = arg_role[i];
        if (r < 0) continue;
        if (roles[r].is_float) in->fv[arg_slot[i]] = role_fval[r];
        else in->iv[arg_slot[i]] = role_val[r];
    }
}

/* ==== RKO (03/10/26 17:03) — T5.51: memoria y argumentos fijos por caso (--poke, --arg) ====
 * Los PD_POKE/PD_ARG de los arneses privados de T5.50 (tools/ppcdiff/pendiente/), ahora opciones. Dan un valor válido a
 * lo que las palabras aleatorias casi nunca aciertan: un callback en __GXData (GXLoadTlut), el tipo de una lista
 * (fn_80052EA4), un modo. Se aplican en cada caso después del caso aleatorio y del modo, y no consumen azar: sin las
 * opciones los casos no cambian, y con ellas el resto del caso es el mismo que sin ellas.
 *   --poke ADDR:VAL[:MOD[:RES]]   la palabra de 32 bits VAL en ADDR (los dos en hexadecimal);
 *   --arg  IDX:VAL[:MOD[:RES]]    el argumento IDX (posición en decimal, contando los float, como --mode-args) = VAL
 *                                 (hexadecimal; en un float, los bits de un f32: 3F800000 = 1.0);
 * sin MOD, en todos los casos; con MOD, en los casos con cs % MOD != 0 (uno de cada MOD sigue aleatorio); con RES, solo
 * en los de cs % MOD == RES. Repetibles y separables por comas; se aplican en orden (si dos tocan lo mismo, gana el
 * último). tools/ppcdiff.py resuelve además nombres de símbolo (NOMBRE[+OFF]) y el nombre del parámetro. */
typedef struct Fix {
    uint32_t at, val, mod;
    int res;   /* -1: sin RES */
} Fix;
#define MAXFIX 512   /* T5.53: 64 → 512 (programas y listas largas; t552_cam_harness.diff) */
static Fix fix_poke[MAXFIX], fix_arg[MAXFIX], fix_outp[MAXFIX];
static int nfix_poke, nfix_arg, nfix_outp;
/* RKO (22/10/26 11:10) — T5.73: --outp IDX:VAL[:MOD[:RES]], valor inicial de un argumento T** (por defecto PD_OUT_INIT): una dirección de consola,
 * que en el C es el mismo puntero (mapeo en identidad). Para las funciones que reciben un T** de entrada (TcgCell** de los
 * tipos especiales de tcg_type.c: leen *pc). La salida se compara igual que siempre */
uint32_t pd_outp_init[PD_MAXARGS];

static void fix_parse(const char* opt, const char* spec, Fix* t, int* n, int is_arg) {
    const char* s = spec;
    for (;;) {
        char* q;
        const char* why = NULL;
        Fix f = {0, 0, 0, -1};
        f.at = (uint32_t)strtoul(s, &q, is_arg ? 10 : 16);
        if (q == s || *q != ':') why = is_arg ? "falta IDX:VAL" : "falta ADDR:VAL";
        if (!why) {
            s = q + 1;
            f.val = (uint32_t)strtoul(s, &q, 16);
            if (q == s) why = "falta VAL";
        }
        if (!why && *q == ':') {
            s = q + 1;
            f.mod = (uint32_t)strtoul(s, &q, 10);
            if (q == s) why = "falta MOD";
            if (!why && *q == ':') {
                s = q + 1;
                f.res = (int)strtol(s, &q, 10);
                if (q == s || f.res < 0 || !f.mod || (uint32_t)f.res >= f.mod) why = "RES tiene que ir de 0 a MOD-1";
            } else if (!why && f.mod == 1) {
                why = "MOD 1 sin RES no se aplicaría nunca";
            }
        }
        if (!why && *q && *q != ',') why = "sobra texto";
        if (!why && *n >= MAXFIX) why = "demasiados";
        if (!why && !is_arg && (f.at < MEM_LO || f.at > MEM_LO + MEM_SZ - 4)) why = "ADDR fuera de MEM1";
        if (!why && is_arg && f.at >= (uint32_t)pd_target.nargs) why = "la función no tiene ese argumento";
        if (!why && is_arg == 1 && pd_target.kind[f.at] == PK_OUTP) why = "el argumento es una salida T** (usa --outp)";
        if (!why && is_arg == 2 && pd_target.kind[f.at] != PK_OUTP) why = "el argumento no es un T**";   /* T5.73 */
        if (why) {
            fprintf(stderr, "ppcdiff: %s «%s»: %s\n", opt, spec, why);
            exit(2);
        }
        t[(*n)++] = f;
        if (!*q) break;
        s = q + 1;
    }
}

static int fix_on(const Fix* f, int cs) { return fixmod_on(f->mod, f->res, cs); }

static void fix_apply(Input* in, int cs) {
    for (int i = 0; i < PD_MAXARGS; i++) pd_outp_init[i] = PD_OUT_INIT;   /* T5.73: --outp */
    for (int k = 0; k < nfix_outp; k++)
        if (fix_on(&fix_outp[k], cs)) pd_outp_init[fix_outp[k].at] = fix_outp[k].val;
    for (int k = 0; k < nfix_poke; k++)
        if (fix_on(&fix_poke[k], cs)) wr32(fix_poke[k].at, fix_poke[k].val);
    for (int k = 0; k < nfix_arg; k++) {
        const Fix* f = &fix_arg[k];
        if (!fix_on(f, cs)) continue;
        int ii = 0, fi = 0, kind = 0;
        for (uint32_t i = 0; i <= f->at; i++) {
            kind = pd_target.kind[i];
            if (i == f->at) break;
            if (kind == PK_F32 || kind == PK_F64) fi++;
            else ii++;
        }
        if (kind == PK_F32 || kind == PK_F64) in->fv[fi] = (double)pd_bits2f(f->val);
        else if (kind == PK_PTR || kind == PK_SBV4) in->iv[ii] = f->val;
        else in->iv[ii] = norm(kind, f->val);
    }
}

static void fix_print(void) {
    for (int k = 0; k < nfix_outp; k++) {   /* T5.73: --outp (línea aparte: sin la opción, nada cambia) */
        printf("%s arg%u (T**) ← 0x%08X", k ? "," : "  T** iniciales:", fix_outp[k].at, fix_outp[k].val);
        if (fix_outp[k].mod && fix_outp[k].res < 0) printf(" (casos %% %u != 0)", fix_outp[k].mod);
        else if (fix_outp[k].mod) printf(" (casos %% %u == %d)", fix_outp[k].mod, fix_outp[k].res);
        if (k == nfix_outp - 1) printf("\n");
    }
    if (!nfix_poke && !nfix_arg) return;
    printf("  fijos:");
    for (int k = 0; k < nfix_poke + nfix_arg; k++) {
        const Fix* f = k < nfix_poke ? &fix_poke[k] : &fix_arg[k - nfix_poke];
        if (k < nfix_poke) printf("%s [0x%08X] ← 0x%08X", k ? "," : "", f->at, f->val);
        else printf("%s arg%u ← 0x%08X", k ? "," : "", f->at, f->val);
        if (f->mod && f->res < 0) printf(" (casos %% %u != 0)", f->mod);
        else if (f->mod) printf(" (casos %% %u == %d)", f->mod, f->res);
    }
    printf("\n");
}

/* ---- una ejecución de cada lado ---- */
typedef struct Out {
    int fault;          /* asm: PpcStatus; C: señal (0 = bien) */
    uint64_t ret;
    uint32_t outp[PD_MAXARGS];
    uint32_t faddr;     /* asm: dirección del fallo de memoria */
    uint64_t cfaddr;    /* C: si_addr de la señal */
    char msg[200];
} Out;

static uint8_t* cov;

static void run_asm(const Input* in, Out* o) {
    PpcCpu c;
    memset(&c, 0, sizeof c);
    c.r[1] = STK_HI - 0x1000;
    wr32(c.r[1], 0);
    c.r[2] = sda_r2;
    c.r[13] = sda_r13;
    /* RKO (04/10/26 08:54) — T5.53 (t552_particle_args_harness.diff): lo que desborda r3-r10/f1-f8 va a la pila en orden
     * de parámetros con un desplazamiento común (f32 en 4 B; f64 en 8 B alineados), como en los stubs (hook) */
    int ii = 0, fi = 0;
    uint32_t so = 0;
    for (int i = 0; i < pd_target.nargs; i++) {
        int k = pd_target.kind[i];
        if ((k == PK_F32 || k == PK_F64) && fi >= 8) {
            if (k == PK_F32) wr32(c.r[1] + 8 + so, (uint32_t)pd_f2bits((float)in->fv[fi])), so += 4;
            else {
                uint64_t b = pd_d2bits(in->fv[fi]);
                so = (so + 7) & ~7u;
                wr32(c.r[1] + 8 + so, (uint32_t)(b >> 32));
                wr32(c.r[1] + 12 + so, (uint32_t)b);
                so += 8;
            }
            fi++;
        } else if (k == PK_F32) c.f[1 + fi].d = (double)(float)in->fv[fi], fi++;
        else if (k == PK_F64) c.f[1 + fi].d = in->fv[fi], fi++;
        else {
            uint32_t w = (uint32_t)in->iv[ii];
            if (k == PK_SBV4) {
                wr32(SBV_A + 4 * (uint32_t)i, w);
                w = SBV_A + 4 * (uint32_t)i;
            }
            if (ii < 8) c.r[3 + ii] = w;
            else wr32(c.r[1] + 8 + so, w), so += 4;
            ii++;
        }
    }
    for (int i = 0; i < pd_target.nargs; i++)
        if (pd_target.kind[i] == PK_OUTP) wr32(OUT_A + 4 * (uint32_t)i, pd_outp_init[i]);   /* T5.73: --outp */
    /* RKO (09/10/26 20:13) — T5.57: llamada variádica (--va) con algún float en f1-f8: crset 6, como los llamadores de
     * MWCC (el prólogo del callee solo guarda f1-f8 en la zona de va_list si está puesto; el PD_CR6 del arnés de T5.54) */
    if (pd_target.variadic)
        for (int i = 0; i < pd_target.nargs; i++)
            if (pd_target.kind[i] == PK_F32 || pd_target.kind[i] == PK_F64) c.cr |= 0x02000000u;
    c.lr = PPC_RET_MAGIC;
    c.pc = pd_target.addr;
    c.cov = cov;
    c.cov_lo = pd_target.addr;
    c.cov_hi = pd_target.addr + opt_size;
    cur = &logA;
    logA.n = logA.overflow = 0;
    logA.nva = logA.ntx = 0;   /* T5.73 */
    callno = 0;
    card_reset();   /* T8.5: modo card */
    mx_reset();   /* T8.9: modo musyx */
    ret_next = RET_LO;
    bc_node_next = bc_node_lo;   /* T5.53: modo bytecode */
    asm_unsupported_call = 0;
    libc_depth = 0;
    fifo_cur = &fifoA;   /* T5.57: --fifo */
    fifoA.cnt = 0;
    if (opt_mmio) memset(ppc_mmio_mem, 0, sizeof ppc_mmio_mem);   /* T7.9 (P3): --mmio */
    mmio_cur = &mmioA;
    mmioA.cnt = 0;
    PpcResult r = ppc_run(&c, hook, NULL, ASM_MAX_STEPS);   /* T5.73: el mismo límite, con nombre (text_call) */
    fifo_cur = NULL;
    mmio_cur = NULL;
    o->fault = r.st;
    o->faddr = r.addr;
    o->msg[0] = 0;
    if (r.st != PPC_OK) {
        char d[80];
        snprintf(o->msg, sizeof o->msg, "%s en 0x%08X (%s) addr=0x%08X: %s",
                 r.st == PPC_FAULT ? "fallo de memoria" : r.st == PPC_UNSUPPORTED ? "instrucción no soportada"
                 : r.st == PPC_STEPLIMIT ? "límite de pasos" : "trap",
                 r.pc, ppc_disasm(r.insn, r.pc, d, sizeof d), r.addr, r.msg);
    }
    for (int i = 0; i < pd_target.nargs; i++)
        if (pd_target.kind[i] == PK_OUTP) o->outp[i] = rd32(OUT_A + 4 * (uint32_t)i);
    int k = pd_target.ret;
    if (k == PK_F32) o->ret = pd_f2bits((float)c.f[1].d);
    else if (k == PK_F64) o->ret = c.f[1].u;
    else if (k == PK_VOID) o->ret = 0;
    else o->ret = norm(k, c.r[3]);
}

static void run_c(const Input* in, Out* o) {
    fifo_cur = &fifoC;   /* T5.57: --fifo */
    fifoC.cnt = 0;
    if (opt_mmio && gxi_mmio) memset(gxi_mmio, 0, 0x10000);   /* T7.9 (P3): --mmio, la copia de los registros del port */
    mmio_cur = &mmioC;
    mmioC.cnt = 0;
    cur = &logC;
    logC.n = logC.overflow = 0;
    logC.nva = logC.ntx = 0;   /* T5.73 */
    c_last_ev = NULL;
    callno = 0;
    card_reset();   /* T8.5: modo card */
    mx_reset();   /* T8.9: modo musyx */
    ret_next = RET_LO;
    bc_node_next = bc_node_lo;   /* T5.53: modo bytecode */
    o->msg[0] = 0;
    uint64_t r = 0;
    c_sig = 0;
    if (sigsetjmp(c_jb, 1) == 0) {
        in_c = 1;
        alarm(5);
        pd_call_target(in->iv, in->fv, &r);
        alarm(0);
        in_c = 0;
        o->fault = 0;
        int k = pd_target.ret;
        o->ret = (k == PK_F32 || k == PK_F64 || k == PK_VOID) ? r : norm(k, r);
    } else {
        alarm(0);
        in_c = 0;
        /* RKO (22/10/26 18:02) — T7.1 (integración, hallazgo de rev-ni): un manejador de señal arranca con el MXCSR por defecto y el
         * siglongjmp no lo restaura, así que tras un fallo del lado C el FTZ del host quedaba apagado con gos_fp_ni = 1 y los
         * casos siguientes se calculaban con otro modo. Se vuelve a aplicar el de la variable. */
        PPC_SET_NI(gos_fp_ni);
        o->fault = c_sig;
        o->cfaddr = (uint64_t)(uintptr_t)c_faddr;
        snprintf(o->msg, sizeof o->msg, "%s (dirección 0x%llX)", c_sig == 100 ? "DP/GADDR fuera de la ventana (gmem_fault)"
                 : c_sig == SIGALRM ? "tiempo agotado (5 s)" : strsignal(c_sig), (unsigned long long)o->cfaddr);
    }
    fifo_cur = NULL;
    mmio_cur = NULL;
}

/* ---- comparación ---- */
/* RKO (22/10/26 10:51) — T5.73: texto de un suceso (bytes no imprimibles como \xNN; Shift-JIS incluido) */
static void print_tx(const Log* l, const Ev* e) {
    fprintf(stderr, " «");
    for (int i = 0; i < e->ntx; i++) {
        unsigned char ch = (unsigned char)l->tx[e->tx0 + i];
        if (ch >= 0x20 && ch < 0x7F && ch != '\\') fputc(ch, stderr);
        else fprintf(stderr, "\\x%02X", ch);
    }
    fprintf(stderr, "»");
    if (e->txlen > (uint32_t)e->ntx) fprintf(stderr, "…(%u B)", e->txlen);
}
static void print_ev(const Log* l, const Ev* e, const char* side) {
    char b[96];
    const char* nm = e->kind == EV_STUB ? pd_callees[e->idx].name
                     : e->kind == EV_UNIMPL ? symname(e->addr, b, sizeof b)
                     : e->kind == EV_CB ? cb_name[e->idx]
                     : e->kind == EV_TEXT ? (e->idx ? "vsprintf" : "sprintf") : "SEQ_CASE_UNIMPL";
    if (e->kind == EV_TEXT) {   /* T5.73 */
        fprintf(stderr, "      %s: %s → %d", side, nm, (int32_t)(uint32_t)e->v[0]);
        print_tx(l, e);
        fprintf(stderr, "\n");
        return;
    }
    fprintf(stderr, "      %s: %s%s(", side, e->kind == EV_UNIMPL ? "UNIMPL " : "", nm);
    for (int i = 0; i < e->n; i++) {
        if (e->kind == EV_STUB && !(pd_callees[e->idx].used >> i & 1)) fprintf(stderr, "%s?", i ? ", " : "");
        else fprintf(stderr, "%s0x%llX", i ? ", " : "", (unsigned long long)e->v[i]);
    }
    if (e->xk == XK_VA) {   /* T5.73: variádicos y su texto */
        fprintf(stderr, ", ...) {va:");
        for (int i = 0; i < e->nva; i++) {
            const VaVal* x = &l->va[e->va0 + i];
            switch (x->k) {
            case VK_F64: fprintf(stderr, " %.9g", pd_bits2d(x->v)); break;
            case VK_I64: fprintf(stderr, " 0x%llX", (unsigned long long)x->v); break;
            case VK_STR: fprintf(stderr, " s#%04X", (unsigned)(x->v & 0xFFFF)); break;
            default: fprintf(stderr, " 0x%X", (uint32_t)x->v); break;
            }
        }
        fprintf(stderr, "}");
        print_tx(l, e);
        fprintf(stderr, "\n");
        return;
    }
    if (e->xk == XK_UNTRUSTED) {
        fprintf(stderr, ", ...) {va: formato no fiable, no se leen}\n");
        return;
    }
    fprintf(stderr, ")\n");
}
static int ev_same(const Log* la, const Ev* a, const Log* lb, const Ev* b) {
    if (a->kind != b->kind || a->addr != b->addr || a->n != b->n) return 0;
    for (int i = 0; i < a->n; i++) {
        if (a->kind == EV_STUB && !(pd_callees[a->idx].used >> i & 1)) continue;
        int k = a->kind == EV_STUB ? pd_callees[a->idx].kind[i] : a->kind == EV_CB ? cb_kind[a->idx][i] : PK_U32;
        if (!same_val(k, a->v[i], b->v[i])) return 0;
    }
    /* T5.73: variádicos (un formato no fiable en un lado no se compara) y texto de sprintf/vsprintf */
    if (a->xk == XK_UNTRUSTED || b->xk == XK_UNTRUSTED) return 1;
    if (a->xk != b->xk) return 0;
    if (a->xk == XK_TEXT) return a->txlen == b->txlen && a->txh == b->txh;
    if (a->xk == XK_VA) {
        if (a->fmth != b->fmth || a->nva != b->nva) return 0;
        for (int i = 0; i < a->nva; i++) {
            const VaVal *x = &la->va[a->va0 + i], *y = &lb->va[b->va0 + i];
            if (x->k != y->k) return 0;
            if (x->k == VK_F64 ? !same_val(PK_F64, x->v, y->v)
                : x->k == VK_PTR || x->k == VK_STRP ? !same_val(PK_PTR, x->v, y->v) : x->v != y->v)
                return 0;
        }
    }
    return 1;
}

typedef struct Stats { int ok, both_fault, conv_unimpl, fail, unsup, strict_dp, asm_oob, c_wide, not_ported, asm_steps, cmpfail; } Stats;
static int opt_cmpfail = 0;   /* T5.73: --cmp-fail */
static int not_ported_sub[256];
static int opt_strict_dp = 0;
/* RKO (04/10/26 08:54) — T5.53: --strict-nan. Por defecto dos palabras de memoria con patrón de NaN casan siempre (x86
 * deja 0xFFC00000 donde Gekko deja 0x7FC00000), y eso escondía -1 frente a -2 en campos enteros. Con la opción solo casan
 * si difieren como mucho en el signo y en el bit de NaN silencioso (0x80400000): mismo NaN con otro signo, o un NaN
 * señalizador ya silenciado. --logs: con «FALLO SOLO EN», imprime el registro de llamadas de los dos lados. */
static int opt_strict_nan = 0, opt_logs = 0;
static int nan_same(uint32_t va, uint32_t vc) {
    if (!is_nan32(va) || !is_nan32(vc)) return 0;
    return !opt_strict_nan || ((va ^ vc) & ~0x80400000u) == 0;
}
/* RKO (09/10/26 20:13) — T5.57: --dump N imprime las llamadas de los dos lados del caso N aunque casen (el PD_DUMP del
 * arnés de T5.54); --logs las imprime ahora en todo caso DISTINTO, no solo con «FALLO SOLO EN» (PD_DUMPCALLS de T5.55) */
static int opt_dump = -1;
static void print_logs(void) {
    fprintf(stderr, "      asm (%d llamadas), C (%d llamadas):\n", logA.n, logC.n);
    for (int i = 0; i < logA.n || i < logC.n; i++) {
        if (i < logA.n) print_ev(&logA, &logA.ev[i], "asm");
        if (i < logC.n) print_ev(&logC, &logC.ev[i], "C  ");
    }
}
static const char* fifo_sz(int n) { return n == 1 ? "u8" : n == 2 ? "u16" : "32 bits"; }

static int compare(int cs, const Input* in, const Out* A, const Out* C, Stats* st) {
    char b1[96];
    int bad = 0, logs_shown = 0;
    if (cs == opt_dump) {   /* T5.57: --dump N */
        fprintf(stderr, "  caso %d: --dump\n", cs);
        print_logs();
        logs_shown = 1;
    }
    /* subopcode inexistente: el asm devuelve el mismo pc; el port avisa (SEQ_CASE_UNIMPL) y devuelve NULL */
    int conv = opt_vm && C->fault == 0 && A->fault == PPC_OK && C->ret == 0 && A->ret == in->vm_pc && logC.n > 0 &&
               logC.ev[logC.n - 1].kind == EV_SEQUNIMPL;
    if (A->fault == PPC_UNSUPPORTED || asm_unsupported_call) {
        st->unsup++;
        if (st->unsup <= 3) fprintf(stderr, "  caso %d: asm no soportado: %s\n", cs, A->msg);
        return 0;
    }
    if (A->fault != PPC_OK && C->fault != 0) {
        /* RKO (22/10/26 11:47) — T5.73: --cmp-fail: también aquí se comparan las llamadas que llegaron a hacer los dos (el prefijo
         * común): para las funciones que revientan a propósito (la parada de depuración 0x00/03 de SEQ_CmdSEQ1 imprime y
         * escribe en la dirección 1) y cuyo texto, si no, no se compararía nunca */
        if (opt_cmpfail) {
            int n = logA.n < logC.n ? logA.n : logC.n;
            for (int i = 0; i < n; i++)
                if (!ev_same(&logA, &logA.ev[i], &logC, &logC.ev[i])) {
                    fprintf(stderr, "  caso %d: LLAMADA n.º %d distinta (antes de fallar los dos):\n", cs, i);
                    print_ev(&logA, &logA.ev[i], "asm");
                    print_ev(&logC, &logC.ev[i], "C  ");
                    st->fail++;
                    return 1;
                }
            st->cmpfail++;
        }
        st->both_fault++;
        if (opt_verbose) fprintf(stderr, "  caso %d: fallan los dos (asm: %s; C: %s)\n", cs, A->msg, C->msg);
        return 0;
    }
    if (conv) {
        st->conv_unimpl++;
        return 0;
    }
    /* el C comprueba la ventana al convertir (DP/GADDR) un valor que el asm solo pasa o desreferencia en otra rama:
     * es el port siendo más estricto, no un error de lógica (con --strict-dp cuenta como distinto) */
    if (!opt_strict_dp && A->fault == PPC_OK && C->fault == 100) {
        st->strict_dp++;
        if (opt_verbose) fprintf(stderr, "  caso %d: solo el C comprueba la ventana (DP/GADDR)\n", cs);
        return 0;
    }
    /* el C falla en una dirección > 4 GB: aritmética de punteros del host sin la vuelta de 32 bits de la consola con un
     * índice/desplazamiento basura (enorme). Con entradas reales no pasa, salvo desplazamientos negativos: se enseña
     * siempre el primero para revisarlo */
    if (!opt_strict_dp && A->fault == PPC_OK && C->fault == SIGSEGV && (C->cfaddr >> 32)) {
        if (!st->c_wide++)
            fprintf(stderr, "  caso %d: (revisar) el C falla en 0x%llX (> 4 GB, sin vuelta en 32 bits); el asm no falla%s\n", cs,
                    (unsigned long long)C->cfaddr, opt_vm ? "" : "");
        return 0;
    }
    /* el asm agota el límite de pasos (bucle legítimo muy largo con entradas aleatorias, o infinito) y el C termina:
     * se enseña el primero para revisarlo */
    if (!opt_strict_dp && A->fault == PPC_STEPLIMIT && C->fault == 0) {
        if (!st->asm_steps++) fprintf(stderr, "  caso %d: (revisar) el asm agota el límite de pasos y el C termina\n", cs);
        return 0;
    }
    /* subopcode que existe en el asm pero el port no tiene (SEQ_CASE_UNIMPL): grupo portado solo en parte */
    if (opt_vm && C->fault == 0 && A->fault == PPC_OK && C->ret == 0 && logC.n > 0 &&
        logC.ev[logC.n - 1].kind == EV_SEQUNIMPL) {
        st->not_ported++;
        not_ported_sub[(in->vm_op >> 16) & 0xFF] = 1;
        return 0;
    }
    /* el asm lee una dirección basura fuera de la ventana que en el proceso del port está mapeada (heap/imagen del
     * host, p. ej. 0x014031E0) y el C la lee sin DP: artefacto de las entradas aleatorias */
    if (!opt_strict_dp && A->fault == PPC_FAULT && !GMEM_IN_WINDOW(A->faddr) && C->fault == 0) {
        st->asm_oob++;
        if (opt_verbose) fprintf(stderr, "  caso %d: el asm lee fuera de la ventana (0x%08X); el C, sin DP, no falla\n", cs,
                                 A->faddr);
        return 0;
    }
    if ((A->fault != PPC_OK) != (C->fault != 0)) {
        fprintf(stderr, "  caso %d: FALLO SOLO EN %s: %s\n", cs, A->fault != PPC_OK ? "EL ASM" : "EL C",
                A->fault != PPC_OK ? A->msg : C->msg);
        bad = 1;
        if (opt_logs) {   /* T5.53: --logs (PD_LOGS de t551_bytecode_harness.diff) */
            print_logs();
            logs_shown = 1;
        }
    }
    for (int i = 0; i < pd_target.nargs && !bad; i++) {
        if (pd_target.kind[i] != PK_OUTP || A->fault != PPC_OK || C->fault) continue;
        uint32_t va = norm(PK_PTR, A->outp[i]), vc = pd_outp_c[i];
        if (!same_val(PK_OUTP, va, vc)) {
            fprintf(stderr, "  caso %d: SALIDA arg %d (T**) asm=0x%08X C=0x%08X\n", cs, i, va, vc);
            bad = 1;
        }
    }
    if (!bad && !same_val(pd_target.ret, A->ret, C->ret)) {
        fprintf(stderr, "  caso %d: RETORNO asm=0x%llX C=0x%llX\n", cs, (unsigned long long)A->ret,
                (unsigned long long)C->ret);
        bad = 1;
    }
    if (!bad) {
        int n = logA.n < logC.n ? logA.n : logC.n;
        for (int i = 0; i < n && !bad; i++) {
            if (!ev_same(&logA, &logA.ev[i], &logC, &logC.ev[i])) {
                fprintf(stderr, "  caso %d: LLAMADA n.º %d distinta:\n", cs, i);
                print_ev(&logA, &logA.ev[i], "asm");
                print_ev(&logC, &logC.ev[i], "C  ");
                bad = 1;
            }
        }
        if (!bad && logA.n != logC.n) {
            fprintf(stderr, "  caso %d: NÚMERO DE LLAMADAS asm=%d C=%d; la primera de más:\n", cs, logA.n, logC.n);
            print_ev(logA.n > logC.n ? &logA : &logC, logA.n > logC.n ? &logA.ev[n] : &logC.ev[n], logA.n > logC.n ? "asm" : "C  ");
            bad = 1;
        }
    }
    /* RKO (09/10/26 20:13) — T5.57: --fifo, las escrituras en la FIFO de GX por orden (tamaño y valor; en 32 bits, dos NaN
     * casan como en la memoria) y su número */
    if (!bad && opt_fifo) {
        int n = fifoA.cnt < fifoC.cnt ? fifoA.cnt : fifoC.cnt;
        if (n > FIFO_MAX) n = FIFO_MAX;
        for (int i = 0; i < n && !bad; i++) {
            uint32_t va = fifoA.v[i], vc = fifoC.v[i];
            if (fifoA.n[i] == fifoC.n[i] && (va == vc || (fifoA.n[i] == 4 && nan_same(va, vc)))) continue;
            fprintf(stderr, "  caso %d: FIFO distinta en la escritura n.º %d (de %d/%d): asm=0x%X (%s) C=0x%X (%s)\n", cs, i,
                    fifoA.cnt, fifoC.cnt, va, fifo_sz(fifoA.n[i]), vc, fifo_sz(fifoC.n[i]));
            bad = 1;
        }
        if (!bad && fifoA.cnt != fifoC.cnt) {
            const FifoLog* l = fifoA.cnt > fifoC.cnt ? &fifoA : &fifoC;
            fprintf(stderr, "  caso %d: FIFO con distinto número de escrituras asm=%d C=%d", cs, fifoA.cnt, fifoC.cnt);
            if (n < FIFO_MAX) fprintf(stderr, "; la primera de más (%s): 0x%X (%s)", l == &fifoA ? "asm" : "C", l->v[n],
                                      fifo_sz(l->n[n]));
            fprintf(stderr, "\n");
            bad = 1;
        }
    }
    /* RKO (24/10/26 17:39) — T7.9 (P3): --mmio registrar, las escrituras en registros de hardware por orden (dirección, tamaño y
     * valor) y su número. Si el C no ha anotado ninguna (sin modelo de MMIO en esa TU), solo se cuenta */
    if (!bad && opt_mmio == 2 && A->fault == PPC_OK && C->fault == 0) {
        /* RKO (24/10/26 18:41) — T7.9 (R): «solo el asm escribe MMIO» solo si el C no tiene modelo de MMIO (gxi_mmio_gancho sin
         * enlazar). Con el modelo, que el C no escriba ninguna es una diferencia: una función que pierde su única escritura
         * (GXClearGPMetric vacía, GXPokeAlphaUpdate sin su sth) salía como «iguales» (mut.py, control negativo de R) */
        if (mmioC.cnt == 0 && mmioA.cnt > 0 && !&gxi_mmio_gancho) {
            mmio_solo_asm_casos++;
            mmio_solo_asm_escr += mmioA.cnt;
            for (int i = 0; i < mmioA.cnt && i < MMIO_MAX && mmio_solo_asm_ndir < 8; i++) {
                int k;
                for (k = 0; k < mmio_solo_asm_ndir && mmio_solo_asm_dir[k] != mmioA.a[i]; k++) {}
                if (k == mmio_solo_asm_ndir) mmio_solo_asm_dir[mmio_solo_asm_ndir++] = mmioA.a[i];
            }
        } else {
            int n = mmioA.cnt < mmioC.cnt ? mmioA.cnt : mmioC.cnt;
            if (n > MMIO_MAX) n = MMIO_MAX;
            for (int i = 0; i < n && !bad; i++) {
                if (mmioA.a[i] == mmioC.a[i] && mmioA.n[i] == mmioC.n[i] && mmioA.v[i] == mmioC.v[i]) continue;
                fprintf(stderr, "  caso %d: MMIO distinta en la escritura n.º %d (de %d/%d): asm=0x%08X←0x%X (%s) "
                        "C=0x%08X←0x%X (%s)\n", cs, i, mmioA.cnt, mmioC.cnt, mmioA.a[i], mmioA.v[i], fifo_sz(mmioA.n[i]),
                        mmioC.a[i], mmioC.v[i], fifo_sz(mmioC.n[i]));
                bad = 1;
            }
            if (!bad && mmioA.cnt != mmioC.cnt) {
                const MmioLog* l = mmioA.cnt > mmioC.cnt ? &mmioA : &mmioC;
                fprintf(stderr, "  caso %d: MMIO con distinto número de escrituras asm=%d C=%d", cs, mmioA.cnt, mmioC.cnt);
                if (n < MMIO_MAX) fprintf(stderr, "; la primera de más (%s): 0x%08X←0x%X (%s)", l == &mmioA ? "asm" : "C",
                                          l->a[n], l->v[n], fifo_sz(l->n[n]));
                fprintf(stderr, "\n");
                bad = 1;
            }
            if (!bad && mmioA.cnt) mmio_iguales_casos++;
        }
    }
    if (!bad) {
        /* memoria: memA (final del asm) frente a la actual (final del C), con snap de referencia */
        uint8_t* m = mem();
        int shown = 0;
        for (uint32_t off = 0; off < MEM_SZ && shown < 8; off += 0x1000) {
            if (!memcmp(memA + off, m + off, 0x1000)) continue;
            for (uint32_t w = off; w < off + 0x1000 && shown < 8; w += 4) {
                uint32_t a = MEM_LO + w;
                if (excluded(a)) continue;
                uint32_t va = __builtin_bswap32(*(uint32_t*)(memA + w)), vc = __builtin_bswap32(*(uint32_t*)(m + w));
                if (va == vc || nan_same(va, vc)) continue;
                uint32_t v0 = __builtin_bswap32(*(uint32_t*)(snap + w));
                if (!shown) fprintf(stderr, "  caso %d: MEMORIA distinta:\n", cs);
                fprintf(stderr, "      0x%08X %-28s antes=0x%08X asm=0x%08X C=0x%08X\n", a, symname(a, b1, sizeof b1),
                        v0, va, vc);
                shown++;
                bad = 1;
            }
        }
    }
    if (bad && opt_logs && !logs_shown) print_logs();   /* T5.57: --logs en todo caso DISTINTO */
    if (bad) {
        st->fail++;
        if (opt_vm) fprintf(stderr, "      (op 0x%08X, subopcode 0x%02X)\n", in->vm_op, (in->vm_op >> 16) & 0xFF);
        else {
            fprintf(stderr, "      (args:");
            for (int i = 0; i < in->ni; i++) fprintf(stderr, " 0x%llX", (unsigned long long)in->iv[i]);
            for (int i = 0; i < in->nf; i++) fprintf(stderr, " %g", in->fv[i]);
            fprintf(stderr, ")\n");
        }
    } else {
        st->ok++;
    }
    return bad;
}

static void find_sda(void) {
    for (uint32_t a = 0x80003100; a < 0x80003600; a += 4) {
        uint32_t w = rd32(a), w2 = rd32(a + 4);
        if ((w >> 26) == 15 && ((w >> 16) & 31) == 0 && (w2 >> 26) == 24) {
            uint32_t rd = (w >> 21) & 31;
            if (((w2 >> 21) & 31) == rd && ((w2 >> 16) & 31) == rd) {
                uint32_t v = (w << 16) | (w2 & 0xFFFF);
                if (rd == 2) sda_r2 = v;
                if (rd == 13) sda_r13 = v;
            }
        }
    }
}

static int opt_textinfo = 0;   /* T5.73: la TU llama a sprintf/vsprintf (ppcdiff.py): se dice que su texto se compara */
int main(int argc, char** argv) {
    const char* iso = NULL;
    const char* fifo_names = NULL;   /* T5.57: --fifo (lo que ppcdiff.py ha enganchado en el C) */
    int opt_first = 0;               /* T5.57: --first N (el PD_FIRST de T5.55): empieza en el caso N, con los mismos casos */
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--cases") && i + 1 < argc) opt_cases = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--seed") && i + 1 < argc) opt_seed = strtoull(argv[++i], NULL, 0);
        else if (!strcmp(argv[i], "--maxfail") && i + 1 < argc) opt_maxfail = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--size") && i + 1 < argc) opt_size = (uint32_t)strtoul(argv[++i], NULL, 0);
        else if (!strcmp(argv[i], "--vm")) opt_vm = 1;
        else if (!strcmp(argv[i], "--maxsub") && i + 1 < argc) opt_maxsub = (int)strtol(argv[++i], NULL, 0);
        else if (!strcmp(argv[i], "--sub") && i + 1 < argc) opt_sub = (int)strtol(argv[++i], NULL, 0);
        else if (!strcmp(argv[i], "--no-bss")) opt_bss = 0;
        else if (!strcmp(argv[i], "--strict-dp")) opt_strict_dp = 1;
        else if (!strcmp(argv[i], "--alias")) opt_alias = 1;
        else if (!strcmp(argv[i], "--names") && i + 1 < argc) opt_names = argv[++i];
        else if (!strcmp(argv[i], "--consts") && i + 1 < argc) {
            for (char* t = strtok(argv[++i], ","); t && nconsts < 256; t = strtok(NULL, ","))
                consts[nconsts++] = (uint32_t)strtoul(t, NULL, 0);
        } else if (!strcmp(argv[i], "--mode") && i + 1 < argc) {
            const char* m = argv[++i];
            for (int k = 0; k < M_N; k++)
                if (!strcmp(m, mode_name[k])) opt_mode = k;
            if (opt_mode < 0) {
                fprintf(stderr, "ppcdiff: modo «%s» desconocido (" MODE_LIST ")\n", m);
                return 2;
            }
        } else if (!strcmp(argv[i], "--mode-args") && i + 1 < argc) opt_mode_args = argv[++i];
        else if (!strcmp(argv[i], "--mode-opt") && i + 1 < argc) {   /* T5.53: CLAVE[=VALOR] */
            char* kv = argv[++i];
            char* eq = strchr(kv, '=');
            if (nmopt >= MAXMOPT) {
                fprintf(stderr, "ppcdiff: demasiadas --mode-opt\n");
                return 2;
            }
            if (eq) *eq = 0;
            mopt_k[nmopt] = kv;
            mopt_v[nmopt++] = eq ? eq + 1 : "1";
        } else if (!strcmp(argv[i], "--retfix") && i + 1 < argc) {   /* T5.53: IDX:VAL16[:MOD[:RES]] (ppcdiff.py) */
            char* q = argv[++i];
            RetFix f = {0, 0, 0, -1};
            f.idx = (int)strtol(q, &q, 10);
            if (*q == ':') f.val = strtoull(q + 1, &q, 16);
            if (*q == ':') f.mod = (uint32_t)strtoul(q + 1, &q, 10);
            if (*q == ':') f.res = (int)strtol(q + 1, &q, 10);
            if (*q || f.idx < 0 || f.idx >= pd_ncallees || nretfix >= MAXRETFIX) {
                fprintf(stderr, "ppcdiff: --retfix «%s» no válido\n", argv[i]);
                return 2;
            }
            retfix[nretfix++] = f;
        } else if (!strcmp(argv[i], "--outstub") && i + 1 < argc) {   /* T5.57: IDX:ARG:VAL16[:MOD[:RES]] (ppcdiff.py) */
            char* q = argv[++i];
            OutFix f = {0, 0, 0, 0, 0, -1};
            f.idx = (int)strtol(q, &q, 10);
            if (*q == ':') f.arg = (int)strtol(q + 1, &q, 10);
            if (*q == '+') f.off = (uint32_t)strtoul(q + 1, &q, 16);   /* T8.22 (D): ARG+OFF16 */
            if (*q == ':') f.val = (uint32_t)strtoul(q + 1, &q, 16);
            if (*q == ':') f.mod = (uint32_t)strtoul(q + 1, &q, 10);
            if (*q == ':') f.res = (int)strtol(q + 1, &q, 10);
            int ok = !*q && f.idx >= 0 && f.idx < pd_ncallees && noutfix < MAXOUTFIX && f.arg >= 0 &&
                     f.arg < pd_callees[f.idx].nargs;
            if (ok) {   /* registro de enteros del argumento: los floats van en f1-f8 */
                int k = pd_callees[f.idx].kind[f.arg];
                for (int a = 0; a < f.arg; a++)
                    if (pd_callees[f.idx].kind[a] != PK_F32 && pd_callees[f.idx].kind[a] != PK_F64) f.gpr++;
                ok = (k == PK_PTR || k == PK_OUTP) && f.gpr < 8;   /* T8.4 (A; revisado por R): también T** (pd_c_outstub_p) */
            }
            if (!ok) {
                fprintf(stderr, "ppcdiff: --outstub «%s» no válido (stub, argumento puntero en r3-r10, valor)\n", argv[i]);
                return 2;
            }
            outfix[noutfix++] = f;
        } else if (!strcmp(argv[i], "--fifo") && i + 1 < argc) {   /* T5.57: los shims de FIFO del C enganchados */
            opt_fifo = 1;
            fifo_names = argv[++i];
        } else if (!strcmp(argv[i], "--mmio") && i + 1 < argc) {   /* T7.9 (P3) */
            const char* m = argv[++i];
            if (!strcmp(m, "descartar")) opt_mmio = 1;
            else if (!strcmp(m, "registrar")) opt_mmio = 2;
            else {
                fprintf(stderr, "ppcdiff: --mmio «%s» no vale (descartar | registrar)\n", m);
                return 2;
            }
        } else if (!strcmp(argv[i], "--first") && i + 1 < argc) opt_first = atoi(argv[++i]);   /* T5.57 */
        else if (!strcmp(argv[i], "--dump") && i + 1 < argc) opt_dump = atoi(argv[++i]);
        else if (!strcmp(argv[i], "--strict-nan")) opt_strict_nan = 1;
        else if (!strcmp(argv[i], "--hard-floats")) opt_hard = 1;
        else if (!strcmp(argv[i], "--logs")) opt_logs = 1;
        else if (!strcmp(argv[i], "--textinfo")) opt_textinfo = 1;   /* T5.73 */
        else if (!strcmp(argv[i], "--cmp-fail")) opt_cmpfail = 1;
        else if (!strcmp(argv[i], "--poke") && i + 1 < argc) {   /* T5.51 */
            fix_parse("--poke", argv[i + 1], fix_poke, &nfix_poke, 0);
            i++;
        } else if (!strcmp(argv[i], "--arg") && i + 1 < argc) {
            fix_parse("--arg", argv[i + 1], fix_arg, &nfix_arg, 1);
            i++;
        } else if (!strcmp(argv[i], "--outp") && i + 1 < argc) {   /* T5.73 */
            fix_parse("--outp", argv[i + 1], fix_outp, &nfix_outp, 2);
            i++;
        } else if (!strcmp(argv[i], "-v")) opt_verbose = 1;
        else if (!strcmp(argv[i], "--version") && i + 1 < argc) {   /* T5.77 (P4) */
            const char* v = argv[++i];
            if (!strcmp(v, "SG4JDA")) opt_sg4 = 1;
            else if (strcmp(v, "G4NJDA")) {
                fprintf(stderr, "ppcdiff: --version «%s» no vale (G4NJDA | SG4JDA)\n", v);
                return 2;
            }
        } else if (!strcmp(argv[i], "--dol") && i + 1 < argc) opt_dol = argv[++i];   /* T5.77 (P4) */
        else if (!strcmp(argv[i], "--cave-ret") && i + 1 < argc) cave_ret = (uint32_t)strtoul(argv[++i], NULL, 16);
        else if (!strcmp(argv[i], "--cave") && i + 1 < argc) {   /* T5.77 (P4): LO:HI[,LO:HI…] en hexadecimal */
            for (char* t = strtok(argv[++i], ","); t; t = strtok(NULL, ",")) {
                char* q;
                uint32_t lo = (uint32_t)strtoul(t, &q, 16), hi = 0;
                if (*q == ':') hi = (uint32_t)strtoul(q + 1, &q, 16);
                if (*q || hi <= lo || ncave >= MAXCAVE) {
                    fprintf(stderr, "ppcdiff: --cave «%s» no válido (LO:HI en hexadecimal)\n", t);
                    return 2;
                }
                cave_lo[ncave] = lo;
                cave_hi[ncave++] = hi;
            }
        } else iso = argv[i];
    }
    if (!iso) {
        fprintf(stderr, "uso: %s ISO [--cases N] [--seed S] [--vm --maxsub N] [--sub N] [--size B] [--no-bss] "
                        "[--mode M [--mode-args r0,r1,…] [--mode-opt K=V]] [--poke A:V[:M[:R]]] [--arg I:V[:M[:R]]] "
                        "[--retfix I:V[:M[:R]]] [--outstub I:A:V[:M[:R]]] [--fifo NOMBRES] [--alias] [--strict-nan] "
                        "[--hard-floats] [--logs] [--first N] [--dump N] [--outp I:V[:M[:R]]] [--cmp-fail] [--textinfo] "
                        "[--mmio descartar|registrar] [--version G4NJDA|SG4JDA] [--dol DOL] [--cave LO:HI,…] [-v]\n",
                argv[0]);
        return 2;
    }
    setenv("SCON4_UNIMPL", "tolerant", 1);
    if (gmem_init() != 0) return 2;
    BootState bs;
    if (boot_from_iso(iso, &bs) != 0) return 2;
    /* T5.77 (P4): --dol, otro DOL encima del de la ISO (port/src/dolload.c: bss a 0, secciones y gmem_scon4 por su sha1) */
    if (opt_dol && dol_load(opt_dol, &bs.dol, 1) != 0) {
        fprintf(stderr, "ppcdiff: no se puede cargar el DOL %s\n", opt_dol);
        return 2;
    }
    if (opt_sg4 && (!gmem_scon4 || bs.dol.variant != DOL_SG4JDA)) {   /* T5.77 (P4) */
        fprintf(stderr, "ppcdiff: --version SG4JDA y el DOL cargado es %s (sha1 %s): hace falta la ISO de SCON4 2.1.0 o --dol con "
                        "el main.dol de SG4JDA\n", dol_variant_name(bs.dol.variant), bs.dol.sha1);
        return 2;
    }
    if (!opt_sg4 && gmem_scon4) {   /* T5.77 (P4): sin --version, el DOL tiene que ser el de G4NJDA (lo de siempre) */
        fprintf(stderr, "ppcdiff: el DOL cargado es el de SG4JDA: pasa --version SG4JDA\n");
        return 2;
    }
    find_sda();
    load_names(opt_names);
    for (int i = 0; i < 11; i++) {   /* T5.73: formatos «fiables» de los stubs variádicos */
        dol_dlo[i] = bs.dol.data[i].addr;
        dol_dhi[i] = bs.dol.data[i].addr + bs.dol.data[i].size;
    }
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_sigaction = on_sig;
    sa.sa_flags = SA_SIGINFO | SA_NODEFER;
    int sigs[] = {SIGSEGV, SIGBUS, SIGFPE, SIGILL, SIGALRM};
    for (int i = 0; i < 5; i++) sigaction(sigs[i], &sa, NULL);
    if (opt_mode >= 0 && opt_vm && opt_mode != M_VMCHR) {
        fprintf(stderr, "ppcdiff: en los grupos de la VM solo vale --mode vmchr\n");
        return 2;
    }
    if (opt_mode == M_VMCHR && !opt_vm) {
        fprintf(stderr, "ppcdiff: --mode vmchr solo se aplica a los grupos de la VM\n");
        return 2;
    }
    if (nfix_arg && opt_vm) {
        fprintf(stderr, "ppcdiff: --arg no se aplica a los grupos de la VM (sus argumentos son el caso de VM)\n");
        return 2;
    }
    if (opt_mode >= 0) {
        cb_addr[CB_1] = gfn_guest_of((void*)pd_cb1);
        cb_addr[CB_2] = gfn_guest_of((void*)pd_cb2);
        cb_addr[CB_3] = gfn_guest_of((void*)pd_cb3);
        if (opt_mode == M_ANIM) cb_addr[CB_4] = gfn_guest_of((void*)pd_cb4);   /* T5.57 (después: los demás no cambian) */
        if (opt_mode == M_MUSYX)   /* RKO (19/11/26 10:19) — T8.13 (B): cb5/cb6, después de los demás */
            cb_addr[CB_5] = gfn_guest_of((void*)pd_cb5), cb_addr[CB_6] = gfn_guest_of((void*)pd_cb6);
        if (opt_mode == M_MUSYX)   /* RKO (19/11/26 13:24) — T8.14 (B): cb7/cb8, después de cb5/cb6 */
            cb_addr[CB_7] = gfn_guest_of((void*)pd_cb7), cb_addr[CB_8] = gfn_guest_of((void*)pd_cb8);
        if (opt_mode == M_MUSYX) cb_addr[CB_9] = gfn_guest_of((void*)pd_cb9);   /* RKO (19/11/26 13:47) — T8.14 (C): cb9, después */
        mode_setup();
        if (opt_mode == M_CARD) card_setup();   /* T8.5 */
        if (opt_mode == M_MUSYX) mx_setup();   /* T8.9 */
        if (opt_mode == M_HVQM4) hv_iso = iso, hv_setup();   /* RKO (23/11/26 06:47) — T8.20 (D) */
        if (opt_mode == M_BC) bc_setup();   /* T5.53 */
        if (opt_mode == M_ANIM)   /* T5.57: el argumento que da el cb_type del caso a cb4 */
            for (int i = 0; i < pd_target.nargs; i++)
                if (arg_role[i] == R_ACBT || (anim_cbt_arg < 0 && pd_target_argnames[i] && !strcmp(pd_target_argnames[i], "cb_type")))
                    anim_cbt_arg = i;
    }
    if (nmopt && opt_mode < 0) {
        fprintf(stderr, "ppcdiff: --mode-opt sin --mode\n");
        return 2;
    }
    fix_print();
    if (nretfix) {   /* T5.53 */
        printf("  retornos fijos:");
        for (int k = 0; k < nretfix; k++) {
            printf("%s %s ← 0x%llX", k ? "," : "", pd_callees[retfix[k].idx].name, (unsigned long long)retfix[k].val);
            if (retfix[k].mod && retfix[k].res < 0) printf(" (casos %% %u != 0)", retfix[k].mod);
            else if (retfix[k].mod) printf(" (casos %% %u == %d)", retfix[k].mod, retfix[k].res);
        }
        printf("\n");
    }
    if (opt_hard) printf("  floats de mantisa completa (--hard-floats)\n");
    if (noutfix) {   /* T5.57 */
        printf("  salidas fijas de stubs:");
        for (int k = 0; k < noutfix; k++) {
            printf("%s %s(arg%d", k ? "," : "", pd_callees[outfix[k].idx].name, outfix[k].arg);
            if (outfix[k].off) printf("+0x%X", outfix[k].off);   /* T8.22 (D) */
            printf(") ← 0x%08X", outfix[k].val);
            if (outfix[k].mod && outfix[k].res < 0) printf(" (casos %% %u != 0)", outfix[k].mod);
            else if (outfix[k].mod) printf(" (casos %% %u == %d)", outfix[k].mod, outfix[k].res);
        }
        printf("\n");
    }
    if (opt_fifo) {   /* T5.57 */
        ppc_fifo_hook = pd_fifo_put;
        if (gxfifo_modo) gxfifo_modo(GXFIFO_GANCHO, pd_fifo_put);   /* T7.7: la FIFO del port, al registro del lado C */
        printf("  FIFO de GX registrada (--fifo, gx_fifo en modo gancho); en el C: %s\n",
               fifo_names && *fifo_names && strcmp(fifo_names, "-") ? fifo_names
               : "nada de la TU (solo los callees que se ejecutan de verdad)");
    }
    if (opt_mmio) {   /* T7.9 (P3) */
        ppc_mmio_modo = 1;
        if (opt_mmio == 2) {
            ppc_mmio_hook = pd_mmio_put;
            if (&gxi_mmio_gancho) gxi_mmio_gancho = pd_mmio_put;
        }
        printf("  registros de hardware 0xCC000000-0xCC00FFFF (--mmio %s)%s\n", opt_mmio == 2 ? "registrar" : "descartar",
               opt_mmio == 2 ? (&gxi_mmio_gancho ? "; en el C: gxi_mmio_w16/w32 (os/gx)"
                                                 : "; el C no tiene modelo de MMIO (sin gxi_mmio_gancho)")
                             : "; se aceptan y no se comparan");
    }
    if (opt_sg4) {   /* T5.77 (P4): --version SG4JDA (sin la opción, ninguna línea) */
        printf("  versión SG4JDA: DOL de SCON4 2.1.0 (sha1 %.8s…%s%s), SCON4() = 1 en el C", bs.dol.sha1, opt_dol ? ", " : "",
               opt_dol ? opt_dol : "");
        for (int i = 0; i < ncave; i++) printf(i ? ", 0x%08X-0x%08X" : "; cueva interpretada: 0x%08X-0x%08X", cave_lo[i], cave_hi[i]);
        if (cave_ret) printf("; bloque C2 solo: el b a 0x%08X vuelve como un blr", cave_ret);
        printf("\n");
    }
    if (pd_target.variadic && opt_vm == 0) {   /* T5.57: --va */
        int nf = 0;
        for (int i = 0; i < pd_target.nargs; i++) nf += pd_target.kind[i] == PK_F32 || pd_target.kind[i] == PK_F64;
        printf("  llamada variádica (--va)%s\n", nf ? " con floats: crset 6" : "");
    }
    if (pd_vacmp) {   /* T5.73: qué variádicos de stubs y qué texto se comparan (sin nada de eso, ninguna línea) */
        int nv = 0;
        for (int i = 0; i < pd_ncallees; i++) {
            const PdCallee* ce = &pd_callees[i];
            if (!ce->variadic || (ce->fmtarg < 0 && !ce->vafix)) continue;
            printf(nv++ ? ", %s" : "  variádicos de stubs comparados: %s", ce->name);
            if (ce->vafix) printf(" (--vastub %s)", ce->vafix);
            else printf(" (formato en el arg %d)", ce->fmtarg);
        }
        if (nv) printf("\n");
        if (opt_textinfo && pd_textfn[0])
            printf("  texto de sprintf/vsprintf comparado%s\n", pd_msl_sprintf ? "" : " (sin msl_sprintf en el port)");
    }
    if (opt_vm) {
        for (int i = 0; i < 101; i++)
            if (lbl_802103A0[i].v == pd_target.addr) vm_group = i;
    }
    base = malloc(MEM_SZ);
    snap = malloc(MEM_SZ);
    memA = malloc(MEM_SZ);
    if (!opt_size) opt_size = 4;
    cov = calloc(opt_size / 4 + 1, 1);
    memcpy(base, mem(), MEM_SZ);
    Stats st = {0};
    int shown_fail = 0;
    for (int cs = opt_first; cs < opt_first + opt_cases; cs++) {   /* T5.57: --first */
        case_seed = opt_seed * 0x100000001B3ull + (uint64_t)cs;
        rng_s = case_seed;
        memcpy(mem(), base, MEM_SZ);
        if (opt_bss) {
            fill_bss(&bs);
            /* T5.53: el «zero» de e_log de MSL (lbl_802777C0, double de .sbss) vale 0.0 en el juego; fill_bss lo ensucia
             * y log() devolvía basura en los dos lados (PD_ZERO de t551_bytecode_harness.diff). Sin gastar azar */
            wr32(0x802777C0u, 0);
            wr32(0x802777C4u, 0);
        }
        cur_cs = cs;   /* T5.53: --retfix */
        fill_words(SCR_LO, SCR_HI);
        Input in;
        memset(&in, 0, sizeof in);
        if (opt_vm) make_vm(&in, cs);
        else make_generic(&in);
        if (opt_mode >= 0) mode_apply(&in);
        fix_apply(&in, cs);   /* T5.51: --poke/--arg (sin azar) */
        if (anim_cbt_arg >= 0) anim_cbt = (uint32_t)in.iv[arg_slot[anim_cbt_arg]];   /* T5.57: modo anim (cb4) */
        memcpy(snap, mem(), MEM_SZ);
        Out A, C;
        run_asm(&in, &A);
        memcpy(memA, mem(), MEM_SZ);
        memcpy(mem(), snap, MEM_SZ);
        run_c(&in, &C);
        if (compare(cs, &in, &A, &C, &st) && ++shown_fail >= opt_maxfail) {
            fprintf(stderr, "  (parado tras %d fallos)\n", shown_fail);
            break;
        }
    }
    int covered = 0, total = (int)(opt_size / 4);
    for (int i = 0; i < total; i++) covered += cov[i];
    printf("ppcdiff %s: %d casos · iguales %d · fallan los dos %d · ventana (solo C / solo asm) %d/%d · DISTINTOS %d · "
           "no soportados %d · cobertura %d/%d instrucciones (%.0f %%)\n",
           pd_target.name, st.ok + st.both_fault + st.conv_unimpl + st.fail + st.unsup + st.strict_dp + st.asm_oob + st.c_wide +
               st.not_ported + st.asm_steps, st.ok,
           st.both_fault, st.strict_dp, st.asm_oob, st.fail, st.unsup, covered, total,
           total ? 100.0 * covered / total : 0.0);
    if (opt_mmio == 2) {   /* T7.9 (P3) */
        printf("  MMIO (--mmio registrar): %d casos con las mismas escrituras", mmio_iguales_casos);
        if (mmio_solo_asm_casos) {
            printf("; solo el asm escribe MMIO: %d (en %d casos; direcciones", mmio_solo_asm_escr, mmio_solo_asm_casos);
            for (int k = 0; k < mmio_solo_asm_ndir; k++) printf(" 0x%08X", mmio_solo_asm_dir[k]);
            printf(")");
        }
        printf("\n");
    }
    if (opt_vm) printf("  subopcodes inexistentes (asm: mismo pc; C: SEQ_CASE_UNIMPL): %d casos\n", st.conv_unimpl);
    if (st.asm_steps) printf("  el asm agota el límite de pasos y el C termina (revisar el primero): %d casos\n", st.asm_steps);
    if (opt_cmpfail) printf("  fallan los dos con las mismas llamadas hasta el fallo (--cmp-fail): %d casos\n", st.cmpfail);
    if (st.c_wide) printf("  el C falla > 4 GB (índice basura sin vuelta en 32 bits; revisar el primero): %d casos\n", st.c_wide);
    if (st.not_ported) {
        printf("  SIN PORTAR en el C (existen en el asm): %d casos, subopcodes", st.not_ported);
        for (int i = 0; i < 256; i++)
            if (not_ported_sub[i]) printf(" %02X", i);
        printf("\n");
    }
    if (opt_verbose && total) {
        printf("  sin cubrir:");
        int run = -1;
        for (int i = 0; i <= total; i++) {
            int u = i < total && !cov[i];
            if (u && run < 0) run = i;
            if (!u && run >= 0) {
                printf(" %08X-%08X", pd_target.addr + 4 * run, pd_target.addr + 4 * i);
                run = -1;
            }
        }
        printf("\n");
    }
    gmem_shutdown();
    return st.fail ? 1 : 0;
}
