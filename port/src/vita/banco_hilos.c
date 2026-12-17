/* RKO (03/12/26 07:29) — T9.12 (B): autoprueba de HILOS del trampolín de las llamadas al sistema por hilo (ADR 008, T9.12; docs/f7/vita.md §3-§4):
 * el pase «H» del banco (banco_ext.h; no corre el juego). Escrita sin leer el trampolín nuevo de A: solo su API de plataforma.h
 * (plat_hilo_crear/esperar/registrar_zona/quitar/registrado/cambios/cambios_total/fallos/txt) y lo que dice el kernel.
 * Línea de escenarios.txt: «hilos G4NJDA 0 H [seg=N] [nucleo3=0|1] [monton=N] [bucle=N]» (la ISO no se usa):
 *   seg=N      segundos del apartado de concurrencia (4 por defecto);
 *   nucleo3=1  pide además un hilo en el 4.º núcleo (máscara bit 3; con CapUnlocker; si el kernel no lo da, se dice y se sigue con 3);
 *   monton=N   una de cada N ráfagas desde una pila del MONTÓN (2 por defecto; 0 = ninguna, tampoco las del hilo del juego: sin el riesgo de la
 *              comprobación asíncrona del kernel, el trampolín se prueba solo con los registros estrechos y la pila ajena dentro de la real);
 *   bucle=N    vueltas de crear/destruir 2 hilos (64 por defecto: más que los 16 registros de la tabla de A → se reutilizan).
 * Qué hace. Cada hilo «trabajador» (plat_hilo_crear, uno por núcleo 0-2 y el 3 si se pide) vuelve a registrarse con plat_hilo_registrar_zona
 * con un [lo, hi) MÁS ESTRECHO que su pila real: [fondo + S/2, techo); la zona del trampolín bajo fondo + S/4; entre medias, la «pila ajena»
 * [fondo + S/4 + 1 KiB, fondo + S/2). Durante seg segundos, A LA VEZ, salta con su PROPIO cambio de pila (bh_en_pila, asm de aquí: no
 * plat_llamar_en_pila de A) a la pila ajena (dentro de su pila real, fuera de su registro: el trampolín tiene que cambiar, y el kernel no ve
 * nada raro aunque lo expulsen) o, una de cada «monton», a una pila del montón (fuera de su pila real: sin trampolín POR HILO la Vita mataría
 * la app, C2-12828-1), y desde ahí hace una RÁFAGA de 15 importadas variadas contadas a mano:
 *   sceKernelGetProcessTimeWide (vuelve en r0:r1), sceKernelGetThreadId, sceKernelGetCpuId, sceClibSnprintf (VARIÁDICA de SceLibKernel con
 *   12 enteros: 11 palabras en la pila), sceIoOpen/Write/Pwrite (SceOff de 64 bits EN LA PILA)/Lseek (64 bits en r2:r3 y whence en la pila)/
 *   Read/Pread/Close sobre un fichero suyo en <dir>/tmp_hilos/, sceKernelNotifyCallback + sceKernelCheckCallback (la callback corre AQUÍ, en
 *   la pila que haya elegido el trampolín) y sceKernelDelayThread; y la de reloj otra vez (15 en total).
 * Qué comprueba (cada apartado OK/FALLO en pantalla y en el .log, con fflush: si la Vita muere, el .log dice dónde):
 *   resultados   lo escrito = lo leído (write/read y pwrite/pread), el texto de la variádica = el de snprintf de newlib, el id del hilo, el reloj;
 *   contadores   plat_hilo_cambios() del hilo sube EXACTAMENTE las importadas de la ráfaga (15) en cada ráfaga (y 0 en Linux), y
 *                plat_hilo_cambios_total() sube la suma de todos;
 *   zona propia  (1) PINTURA: antes de cada ráfaga, ya en la pila ajena, se pinta [fondo + 512, fondo + S/4) de SU pila real y, tras las
 *                llamadas, tiene que haber palabras tocadas ahí (nadie más escribe en ese trozo: si las llamadas fueran por la zona de otro
 *                hilo, como con el trampolín global, quedaría intacto). (2) SP EN LA CALLBACK: la callback lee su SP, que tiene que estar en
 *                la pila real del hilo que llama (sceKernelGetThreadInfo, del kernel, no del registro de A) y bajo su zona; si la callback no
 *                corre, «no comprobado»;
 *   a la vez     los intervalos de los hilos se solapan y el máximo de ráfagas en vuelo a la vez ≥ 3; los núcleos vistos (sceKernelGetCpuId);
 *   el juego     el hilo que corre el banco («scon4-juego», registrado por banco_main con plat_pila_hilo_init) hace a la vez: una CORRUTINA
 *                (coro_create_host: pila en la zona del host, dentro de su pila) con ráfagas que van DIRECTAS (sus cambios no suben) y
 *                ráfagas desde el montón (suben 15);
 *   sin registrar un hilo de sceKernelCreateThread a pelo (hueco de TLS a 0 desde que nace) y otro de plat_hilo_crear que se quita con
 *                plat_hilo_quitar: ráfagas desde su propia pila, directas (registrado = 0, cambios 0 y el total NO sube; con el trampolín
 *                global irían a la zona del hilo del juego: el total subiría y la Vita mataría la app);
 *   bucle        crear/destruir 2 hilos «bucle» veces (registros que se reutilizan), cada uno con 3 ráfagas y sus contadores; plat_hilo_fallos
 *                no sube.
 * En Linux (scon4-banco DIR -e N) corre igual con hilos POSIX y E/S POSIX: sin trampolín, los contadores tienen que quedarse a 0 y la
 * pintura y la callback no aplican. En la pila ajena no se usa la VFP/NEON (bucles con volatile y sin vectorizar): el cambio perezoso de la
 * VFP es una de las entradas asíncronas en las que el kernel mira el SP. */
#if !defined(__vita__) && !defined(_GNU_SOURCE)
#define _GNU_SOURCE 1 /* pread/pwrite/usleep y sched_getcpu en Linux */
#endif
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "banco_ext.h"
#include "coro.h"
#include "plataforma.h"

#if defined(__vita__)
#include <psp2/io/fcntl.h>
#include <psp2/kernel/clib.h>
#include <psp2/kernel/cpu.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>
#define BH_TRAMPOLIN 1 /* hay trampolín: los contadores suben */
#else
#include <fcntl.h>
#include <pthread.h>
#include <sched.h>
#include <unistd.h>
#define BH_TRAMPOLIN 0
#endif

int banco_hilos(const BancoCtx* ctx);

#define BH_MAX 6
#define BH_PINTURA 0x5CA4B0DEu
#define BH_NOVEC __attribute__((noinline, optimize("no-tree-vectorize", "no-tree-loop-distribute-patterns")))

typedef struct {
    int k;
    char nombre[32];
    unsigned nucleos; /* plat_hilo_crear: bit k = núcleo k */
    unsigned pila;
    int monton_cada;
    uint64_t hasta_us;
    unsigned min_rafagas, max_rafagas;
    int estrecho; /* 1 = registrar_zona con [lo, hi) estrecho */
    int contar;   /* 1 = las ráfagas tienen que subir los cambios (las que salen de fuera del registro) */
    int fuera;    /* RKO (03/12/26 07:58) — T9.12 (R): la ráfaga en curso sale de fuera del registro (estrecho o montón): la callback, bajo la zona */
    /* lo que mide el hilo (Vita: de sceKernelGetThreadInfo) */
    int registrado, reg_rc, thid, cbid;
    uint32_t lo_real, hi_real, pinta_lo, pinta_hi, ajena_tope, reg_lo, zona_tope;
    char* monton;
    uint32_t monton_tope;
    char ruta[192];
    /* por ráfaga */
    unsigned v;
    uint32_t sp_rafaga;
    unsigned tocadas;
    uint32_t toc_min, toc_max;
    char txt[160];
    uint32_t a[128], b[64], ra[128], rb[64];
    /* totales */
    unsigned rafagas, rafagas_monton, llamadas, cambios_ini, cambios_fin;
    unsigned err_io, err_dato, err_snp, err_reloj, err_id, err_cuenta, err_zona, err_sp, err_cb;
    unsigned cb_veces, cpus;
    uint32_t cb_sp_min, cb_sp_max, toc_min_t, toc_max_t;
    uint64_t t_ini, t_fin;
    char msg[200];
} Trab;

static volatile int bh_en_vuelo, bh_en_vuelo_max;
static const BancoCtx* bh_ctx;

static void di(const char* fmt, ...) __attribute__((format(printf, 1, 2)));
static void di(const char* fmt, ...) {
    char b[600];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(b, sizeof b, fmt, ap);
    va_end(ap);
    bh_ctx->pant("%s\n", b);
    fprintf(stderr, "scon4-banco: hilos: %s\n", b);
    fflush(stderr);
}

static inline uint32_t leer_sp(void) {
    uintptr_t sp;
#if defined(__arm__)
    __asm__ volatile("mov %0, sp" : "=r"(sp));
#elif defined(__x86_64__)
    __asm__ volatile("mov %%rsp, %0" : "=r"(sp));
#elif defined(__i386__)
    __asm__ volatile("mov %%esp, %0" : "=r"(sp));
#else
    sp = (uintptr_t)__builtin_frame_address(0);
#endif
    return (uint32_t)sp;
}

/* fn(arg) con el SP en tope (8-alineado) y vuelta al SP de antes. Propio de esta prueba (independiente de plat_llamar_en_pila de A).
 * Modo ARM; desde Thumb se llega con blx (el enlazador lo hace solo: el símbolo es %function ARM); fn se llama con blx (Thumb o ARM). */
#if defined(__vita__)
__asm__("    .pushsection .text.bh_en_pila,\"ax\",%progbits\n"
        "    .arm\n"
        "    .align 2\n"
        "    .globl bh_en_pila\n"
        "    .type bh_en_pila, %function\n"
        "bh_en_pila:\n"
        "    push {r4, lr}\n"
        "    mov r4, sp\n"
        "    mov sp, r0\n"
        "    mov r0, r2\n"
        "    blx r1\n"
        "    mov sp, r4\n"
        "    pop {r4, pc}\n"
        "    .size bh_en_pila, .-bh_en_pila\n"
#if defined(__thumb__)
        "    .thumb\n"
#endif
        "    .popsection\n");
int bh_en_pila(uint32_t tope, int (*fn)(void*), void* arg);
#else
static int bh_en_pila(uint32_t tope, int (*fn)(void*), void* arg) {
    (void)tope;
    return fn(arg);
}
#endif

/* pintar y escanear la zona: con volatile y sin vectorizar (sin NEON ni memset en la pila ajena) */
BH_NOVEC static void pintar(uint32_t lo, uint32_t hi) {
    for (volatile uint32_t* p = (volatile uint32_t*)(uintptr_t)lo; (uint32_t)(uintptr_t)p < hi; p++) *p = BH_PINTURA;
}
BH_NOVEC static unsigned escanear(uint32_t lo, uint32_t hi, uint32_t* mn, uint32_t* mx) {
    unsigned n = 0;
    *mn = 0xFFFFFFFFu, *mx = 0;
    for (volatile uint32_t* p = (volatile uint32_t*)(uintptr_t)lo; (uint32_t)(uintptr_t)p < hi; p++)
        if (*p != BH_PINTURA) {
            uint32_t a = (uint32_t)(uintptr_t)p;
            n++;
            if (a < *mn) *mn = a;
            if (a > *mx) *mx = a;
        }
    return n;
}
BH_NOVEC static void llenar(uint32_t* d, unsigned n, uint32_t s) {
    volatile uint32_t* v = d;
    for (unsigned i = 0; i < n; i++) v[i] = s ^ (i * 0x9E3779B9u);
}
BH_NOVEC static int iguales(const uint32_t* a, const uint32_t* b, unsigned n) {
    const volatile uint32_t* x = a;
    const volatile uint32_t* y = b;
    for (unsigned i = 0; i < n; i++)
        if (x[i] != y[i]) return 0;
    return 1;
}
static void max_en_vuelo(void) {
    int n = __atomic_add_fetch(&bh_en_vuelo, 1, __ATOMIC_SEQ_CST), m = __atomic_load_n(&bh_en_vuelo_max, __ATOMIC_SEQ_CST);
    while (n > m && !__atomic_compare_exchange_n(&bh_en_vuelo_max, &m, n, 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST)) {
    }
}

#if defined(__vita__)
/* la callback: corre en la pila que el trampolín haya dado a sceKernelCheckCallback */
static int bh_cb(int id, int cuenta, int arg, void* u) {
    Trab* t = u;
    uint32_t sp = leer_sp();
    (void)id, (void)cuenta, (void)arg;
    t->cb_veces++;
    if (sp < t->cb_sp_min) t->cb_sp_min = sp;
    if (sp > t->cb_sp_max) t->cb_sp_max = sp;
    if (sp < t->lo_real || sp >= t->hi_real) t->err_cb++;                          /* fuera de la pila real del hilo que llama */
    else if (t->contar && t->fuera && t->zona_tope && sp >= t->zona_tope) t->err_cb++; /* desde fuera del registro: tiene que ir bajo su zona */
    return 0;
}
#endif

/* RÁFAGA: corre en la pila que toque (ajena, montón, corrutina o la propia); devuelve cuántas importadas ha llamado */
#define BH_FMT "k%d v%u %d %d %d %d %d %d %d %d %d %x"
#define BH_ARGS(t) (t)->k, (t)->v, (int)(t)->v * 3, -(int)(t)->v, (t)->k * 1000 + 7, 11, 12, 13, 14, (int)((t)->v ^ 0x55), 16, (t)->v * 0x01000193u
static int rafaga(void* p) {
    Trab* t = p;
    int n = 0, fd;
    uint64_t t0, t1;

    t->sp_rafaga = leer_sp();
    max_en_vuelo();
    if (t->pinta_hi > t->pinta_lo) pintar(t->pinta_lo, t->pinta_hi);
    llenar(t->a, 128, 0xA0000000u ^ ((uint32_t)t->k << 20) ^ t->v);
    llenar(t->b, 64, 0xB0000000u ^ ((uint32_t)t->k << 20) ^ t->v);
#if defined(__vita__)
    t0 = (uint64_t)sceKernelGetProcessTimeWide(), n++;
    if (sceKernelGetThreadId() != t->thid) t->err_id++;
    n++;
    {
        int c = sceKernelGetCpuId();
        n++;
        if (c >= 0 && c < 8) t->cpus |= 1u << c;
    }
    sceClibSnprintf(t->txt, sizeof t->txt, BH_FMT, BH_ARGS(t)), n++;
    fd = sceIoOpen(t->ruta, SCE_O_RDWR | SCE_O_CREAT | SCE_O_TRUNC, 0666), n++;
    if (fd < 0) {
        t->err_io++;
    } else {
        /* SceOff de 64 bits: en sceIoPwrite/Pread va en la pila (8-alineado), en sceIoLseek en r2:r3 con whence en la pila */
        SceOff o = (SceOff)(4096 + (t->v & 7) * 256);
        if (sceIoWrite(fd, t->a, sizeof t->a) != (int)sizeof t->a) t->err_io++;
        n++;
        if (sceIoPwrite(fd, t->b, sizeof t->b, o) != (int)sizeof t->b) t->err_io++;
        n++;
        if (sceIoLseek(fd, 0, SCE_SEEK_SET) != 0) t->err_io++;
        n++;
        if (sceIoRead(fd, t->ra, sizeof t->ra) != (int)sizeof t->ra) t->err_io++;
        n++;
        if (sceIoPread(fd, t->rb, sizeof t->rb, o) != (int)sizeof t->rb) t->err_io++;
        n++;
        if (sceIoClose(fd) < 0) t->err_io++;
        n++;
        if (!iguales(t->a, t->ra, 128) || !iguales(t->b, t->rb, 64)) t->err_dato++;
    }
    if (t->cbid >= 0) {
        sceKernelNotifyCallback(t->cbid, (int)t->v + 1), n++;
        sceKernelCheckCallback(), n++;
    } else {
        sceKernelGetThreadId(), n++; /* sin callback: dos importadas cualesquiera, para que la cuenta sea la misma */
        sceKernelGetThreadId(), n++;
    }
    sceKernelDelayThread(100 + (unsigned)t->k * 37), n++;
    t1 = (uint64_t)sceKernelGetProcessTimeWide(), n++;
#else
    t0 = plat_us();
    n++;
    n++; /* id del hilo: no aplica */
    {
        int c = sched_getcpu();
        n++;
        if (c >= 0 && c < 32) t->cpus |= 1u << c;
    }
    snprintf(t->txt, sizeof t->txt, BH_FMT, BH_ARGS(t)), n++;
    fd = open(t->ruta, O_RDWR | O_CREAT | O_TRUNC, 0666), n++;
    if (fd < 0) {
        t->err_io++;
    } else {
        off_t o = (off_t)(4096 + (t->v & 7) * 256);
        if (write(fd, t->a, sizeof t->a) != (ssize_t)sizeof t->a) t->err_io++;
        n++;
        if (pwrite(fd, t->b, sizeof t->b, o) != (ssize_t)sizeof t->b) t->err_io++;
        n++;
        if (lseek(fd, 0, SEEK_SET) != 0) t->err_io++;
        n++;
        if (read(fd, t->ra, sizeof t->ra) != (ssize_t)sizeof t->ra) t->err_io++;
        n++;
        if (pread(fd, t->rb, sizeof t->rb, o) != (ssize_t)sizeof t->rb) t->err_io++;
        n++;
        if (close(fd) < 0) t->err_io++;
        n++;
        if (!iguales(t->a, t->ra, 128) || !iguales(t->b, t->rb, 64)) t->err_dato++;
    }
    n += 2;
    usleep(100 + (unsigned)t->k * 37), n++;
    t1 = plat_us();
    n++;
#endif
    if (t1 < t0) t->err_reloj++;
    if (t->pinta_hi > t->pinta_lo) t->tocadas = escanear(t->pinta_lo, t->pinta_hi, &t->toc_min, &t->toc_max);
    __atomic_sub_fetch(&bh_en_vuelo, 1, __ATOMIC_SEQ_CST);
    return n;
}

/* después de cada ráfaga, en la pila propia: el texto de la variádica, los contadores y la pintura */
static void tras_rafaga(Trab* t, int n, unsigned c0, unsigned c1, int desde_fuera, int monton) {
    char esperado[160];
    snprintf(esperado, sizeof esperado, BH_FMT, BH_ARGS(t));
    if (strcmp(esperado, t->txt) != 0) t->err_snp++;
    if (c1 - c0 != (unsigned)(BH_TRAMPOLIN && desde_fuera && t->contar ? n : 0)) t->err_cuenta++;
    if (BH_TRAMPOLIN && desde_fuera && t->contar && t->pinta_hi > t->pinta_lo) {
        if (t->tocadas == 0) t->err_zona++;
        else {
            if (t->toc_min < t->toc_min_t) t->toc_min_t = t->toc_min;
            if (t->toc_max > t->toc_max_t) t->toc_max_t = t->toc_max;
        }
    }
    if (BH_TRAMPOLIN && desde_fuera) { /* de verdad se corrió fuera del registro: en la pila ajena o en el montón */
        uint32_t sp = t->sp_rafaga;
        int ok = monton ? (sp > t->monton_tope - 4096 && sp <= t->monton_tope) : (sp > t->ajena_tope - 4096 && sp <= t->ajena_tope);
        if (!ok) t->err_sp++;
    }
    t->rafagas++;
    t->rafagas_monton += monton;
    t->llamadas += (unsigned)(desde_fuera ? n : 0);
    t->v++;
}

static unsigned errores(const Trab* t) {
    return t->err_io + t->err_dato + t->err_snp + t->err_reloj + t->err_id + t->err_cuenta + t->err_zona + t->err_sp + t->err_cb;
}

static void trab_iniciar(Trab* t, int k, const char* nombre) {
    memset(t, 0, sizeof *t);
    t->k = k;
    snprintf(t->nombre, sizeof t->nombre, "%s", nombre);
    snprintf(t->ruta, sizeof t->ruta, "%s/tmp_hilos/%s.bin", plat_dir(), nombre);
    t->cbid = -1;
    t->cb_sp_min = 0xFFFFFFFFu;
    t->toc_min_t = 0xFFFFFFFFu;
    t->contar = 1;
}

/* los límites REALES de la pila del hilo que llama (del kernel) */
static int limites_reales(Trab* t) {
#if defined(__vita__)
    SceKernelThreadInfo info;
    memset(&info, 0, sizeof info);
    info.size = sizeof info;
    t->thid = sceKernelGetThreadId();
    if (sceKernelGetThreadInfo(t->thid, &info) < 0) return -1;
    t->lo_real = (uint32_t)(uintptr_t)info.stack;
    t->hi_real = t->lo_real + (uint32_t)info.stackSize;
#else
    t->lo_real = t->hi_real = 0;
#endif
    return 0;
}

static void preparar_callback(Trab* t) {
#if defined(__vita__)
    t->cbid = sceKernelCreateCallback("scon4-hilos-cb", 0, bh_cb, t);
#else
    (void)t;
#endif
}
static void quitar_callback(Trab* t) {
#if defined(__vita__)
    if (t->cbid >= 0) sceKernelDeleteCallback(t->cbid);
#endif
    t->cbid = -1;
}

/* TRABAJADOR (plat_hilo_crear): registro estrecho y ráfagas desde la pila ajena o desde el montón */
static int trabajador(void* p) {
    Trab* t = p;
    uint32_t sp = leer_sp(), s;

    t->registrado = plat_hilo_registrado();
    if (BH_TRAMPOLIN && t->registrado != 1) {
        snprintf(t->msg, sizeof t->msg, "plat_hilo_crear no lo registró (plat_hilo_registrado = %d)", t->registrado);
        return 2;
    }
    if (limites_reales(t) != 0) {
        snprintf(t->msg, sizeof t->msg, "sceKernelGetThreadInfo falló");
        return 2;
    }
#if defined(__vita__)
    s = t->hi_real - t->lo_real;
    t->zona_tope = (t->lo_real + s / 4) & ~7u;
    t->pinta_lo = t->lo_real + 512;
    t->pinta_hi = t->zona_tope;
    t->ajena_tope = (t->lo_real + s / 2 - 64) & ~7u;
    t->reg_lo = t->lo_real + s / 2;
    if (sp < t->reg_lo + 16384 || sp >= t->hi_real) {
        snprintf(t->msg, sizeof t->msg, "SP 0x%08X fuera de [0x%08X, 0x%08X) (pila 0x%08X-0x%08X)", (unsigned)sp, (unsigned)(t->reg_lo + 16384),
                 (unsigned)t->hi_real, (unsigned)t->lo_real, (unsigned)t->hi_real);
        return 2;
    }
    if (t->estrecho) {
        t->reg_rc = plat_hilo_registrar_zona(t->nombre, t->reg_lo, t->hi_real, t->zona_tope);
        if (t->reg_rc < 0) {
            snprintf(t->msg, sizeof t->msg, "plat_hilo_registrar_zona = %d", t->reg_rc);
            return 2;
        }
    }
#else
    (void)sp, (void)s;
    t->ajena_tope = 0;
#endif
    if (t->monton_cada) {
        t->monton = malloc(32768);
        if (!t->monton) {
            snprintf(t->msg, sizeof t->msg, "sin montón");
            return 2;
        }
        t->monton_tope = ((uint32_t)(uintptr_t)t->monton + 32768 - 64) & ~7u;
    }
    preparar_callback(t);
    t->cambios_ini = plat_hilo_cambios();
    t->t_ini = plat_us();
    while (t->rafagas < t->max_rafagas && (t->rafagas < t->min_rafagas || plat_us() < t->hasta_us)) {
        int monton = t->monton_cada && t->v % (unsigned)t->monton_cada == (unsigned)t->monton_cada - 1;
        unsigned c0 = plat_hilo_cambios(), c1;
        int n;
        /* RKO (03/12/26 07:58) — T9.12 (R): sin registro estrecho (el de plat_hilo_crear tal cual: [fondo, techo) y zona = pila/4 en el fondo) la pila
         * ajena queda DENTRO del registro: va directa (0 cambios) y solo el montón cambia, a la zona por defecto de plat_hilo_crear */
        t->fuera = t->estrecho || monton;
        n = bh_en_pila(monton ? t->monton_tope : t->ajena_tope, rafaga, t);
        c1 = plat_hilo_cambios();
        tras_rafaga(t, n, c0, c1, t->fuera, monton);
    }
    t->t_fin = plat_us();
    t->cambios_fin = plat_hilo_cambios();
    if (t->cambios_fin - t->cambios_ini != (BH_TRAMPOLIN ? t->llamadas : 0)) t->err_cuenta++;
    quitar_callback(t);
    free(t->monton);
    t->monton = NULL;
    return errores(t) ? 1 : 0;
}

/* SIN REGISTRAR: ráfagas desde su propia pila (directas: el total no sube). Vale para los dos: el crudo y el que se quita. */
static int sin_registrar(Trab* t) {
    limites_reales(t);
    t->registrado = plat_hilo_registrado();
    t->contar = 0;
    preparar_callback(t);
    t->cambios_ini = plat_hilo_cambios();
    while (t->rafagas < t->min_rafagas) {
        unsigned c0 = plat_hilo_cambios(), c1;
        int n = rafaga(t);
        c1 = plat_hilo_cambios();
        tras_rafaga(t, n, c0, c1, 0, 0);
    }
    t->cambios_fin = plat_hilo_cambios();
    if (t->cambios_fin != 0 || t->cambios_ini != 0) t->err_cuenta++;
    quitar_callback(t);
    return errores(t) || t->registrado == 1 ? 1 : 0;
}
static int quitado(void* p) {
    plat_hilo_quitar();
    return sin_registrar(p);
}
#if defined(__vita__)
static int crudo_entrada(SceSize n, void* p) {
    (void)n;
    return sin_registrar(*(Trab**)p);
}
#else
static void* crudo_entrada(void* p) { return (void*)(intptr_t)sin_registrar(p); }
#endif

/* la CORRUTINA del hilo del juego: ráfagas desde su pila (en la zona del host, dentro de la pila del hilo): directas */
static Coro bh_host, bh_co;
static volatile int bh_co_parar;
static Trab bh_tco;
static void corrutina(void* p) {
    Trab* t = p;
    while (!bh_co_parar) {
        unsigned c0 = plat_hilo_cambios(), c1;
        int n;
        if (BH_TRAMPOLIN && plat_sp_en_pila_hilo(leer_sp()) != 1) t->err_sp++;
        n = rafaga(t);
        c1 = plat_hilo_cambios();
        tras_rafaga(t, n, c0, c1, 0, 0);
        coro_switch_to(&bh_co, &bh_host);
    }
}

static const char* nucleos_txt(unsigned m, char* b, size_t n) {
    size_t k = 0;
    b[0] = 0;
    for (int i = 0; i < 32 && k + 4 < n; i++)
        if (m >> i & 1) k += (size_t)snprintf(b + k, n - k, "%s%d", k ? "," : "", i);
    if (!k) snprintf(b, n, "-");
    return b;
}

static int opcion(const char* arg, const char* nombre, int defecto) {
    size_t l = strlen(nombre);
    for (const char* a = arg; a && *a;) {
        while (*a == ' ' || *a == '\t') a++;
        if (!strncmp(a, nombre, l) && a[l] == '=') return atoi(a + l + 1);
        while (*a && *a != ' ' && *a != '\t') a++;
    }
    return defecto;
}

static void informe_trab(const Trab* t, const char* que) {
    char nb[40];
    di("  %s %s: %s; %u ráfagas (%u del montón), %u llamadas contadas, cambios %u→%u, núcleos vistos %s, registro %d/%d, "
       "pila real 0x%08X-0x%08X; zona pintada tocada 0x%08X-0x%08X; callback %u veces, SP 0x%08X-0x%08X; errores: E/S %u dato %u snprintf %u reloj %u "
       "id %u cuenta %u zona %u sp %u callback %u%s%s",
       que, t->nombre, errores(t) ? "FALLO" : "bien", t->rafagas, t->rafagas_monton, t->llamadas, t->cambios_ini, t->cambios_fin,
       nucleos_txt(t->cpus, nb, sizeof nb), t->registrado, t->reg_rc, (unsigned)t->lo_real, (unsigned)t->hi_real,
       t->toc_min_t == 0xFFFFFFFFu ? 0u : (unsigned)t->toc_min_t, (unsigned)t->toc_max_t, t->cb_veces,
       t->cb_veces ? (unsigned)t->cb_sp_min : 0u, (unsigned)t->cb_sp_max, t->err_io, t->err_dato, t->err_snp, t->err_reloj, t->err_id,
       t->err_cuenta, t->err_zona, t->err_sp, t->err_cb, t->msg[0] ? "; " : "", t->msg);
}

static Trab bh_t[BH_MAX], bh_juego, bh_sin[2], bh_bucle[2];

int banco_hilos(const BancoCtx* ctx) {
    char ruta[600], txt[1200], nb[40], nb2[40];
    int fallos = 0, seg, nucleo3, monton, vueltas, nt = 0, h[BH_MAX], st, rc, fallos_hilo0, sin_cb = 1;
    unsigned tot0, tot1, suma = 0, nucleos_pedidos = 0, nucleos_vistos = 0;
    uint64_t t0, tmax_ini = 0, tmin_fin = ~0ull;

    bh_ctx = ctx;
    seg = opcion(ctx->arg, "seg", 4);
    nucleo3 = opcion(ctx->arg, "nucleo3", 0);
    monton = opcion(ctx->arg, "monton", 2);
    vueltas = opcion(ctx->arg, "bucle", 64);
    snprintf(ruta, sizeof ruta, "%s/tmp_hilos", ctx->dir);
    plat_mkdir(ruta);
    di("autoprueba de hilos del trampolín (T9.12, B): seg=%d nucleo3=%d monton=%d bucle=%d; trampolín %s; %s", seg, nucleo3, monton, vueltas,
       BH_TRAMPOLIN ? "por hilo (Vita)" : "no hay (Linux: contadores a 0)", plat_hilo_txt(txt, sizeof txt));
    fallos_hilo0 = plat_hilo_fallos();
    bh_en_vuelo = bh_en_vuelo_max = 0;

    /* 0. el hilo del juego solo: una ráfaga desde el montón (si muere aquí, el trampolín por hilo no va ni con un hilo); con monton=0, no.
     * Antes, que la zona de su registro (bajo tope) quede por debajo de los marcos vivos de ahora (si no, una llamada con cambio los pisaría). */
    trab_iniciar(&bh_juego, 9, "juego");
    limites_reales(&bh_juego);
    bh_juego.registrado = plat_hilo_registrado();
    bh_juego.monton = malloc(32768);
    if (!bh_juego.monton) {
        di("sin montón");
        return 2;
    }
    bh_juego.monton_tope = ((uint32_t)(uintptr_t)bh_juego.monton + 32768 - 64) & ~7u;
    preparar_callback(&bh_juego);
    {
        uint32_t lo = 0, hi = 0, tope = 0, sp = leer_sp();
        int r = plat_hilo_limites(&lo, &hi, &tope);
        int ok = !BH_TRAMPOLIN || (r == 0 && tope + 4096 < sp);
        di("0 hilo del juego: registro %d (0x%08X-0x%08X, zona bajo 0x%08X), SP de ahora 0x%08X: %s (%d KiB de margen)", r, (unsigned)lo, (unsigned)hi,
           (unsigned)tope, (unsigned)sp, ok ? "OK" : "FALLO", r == 0 && sp > tope ? (int)((sp - tope) >> 10) : -1);
        fallos += !ok;
    }
    if (!monton) {
        di("0 hilo del juego solo, ráfaga desde el montón: no hecha (monton=0)");
    } else {
        unsigned c0 = plat_hilo_cambios(), c1;
        int n = bh_en_pila(bh_juego.monton_tope, rafaga, &bh_juego);
        c1 = plat_hilo_cambios();
        tras_rafaga(&bh_juego, n, c0, c1, 1, 1);
        di("0 hilo del juego solo, una ráfaga desde el montón: %s (registrado %d, cambios %u→%u, %d llamadas, callback %u, SP de la callback 0x%08X en "
           "la pila 0x%08X-0x%08X)",
           errores(&bh_juego) ? "FALLO" : "OK", bh_juego.registrado, c0, c1, n, bh_juego.cb_veces, (unsigned)bh_juego.cb_sp_max,
           (unsigned)bh_juego.lo_real, (unsigned)bh_juego.hi_real);
        fallos += errores(&bh_juego) != 0;
    }

    /* 1. un trabajador solo (medio segundo) */
    trab_iniciar(&bh_t[0], 0, "h0-solo");
    bh_t[0].nucleos = 1u << 0, bh_t[0].pila = 256 * 1024, bh_t[0].monton_cada = monton, bh_t[0].estrecho = 1;
    bh_t[0].min_rafagas = 8, bh_t[0].max_rafagas = 1u << 30, bh_t[0].hasta_us = plat_us() + 500000;
    tot0 = plat_hilo_cambios_total();
    h[0] = plat_hilo_crear(bh_t[0].nombre, trabajador, &bh_t[0], bh_t[0].pila, bh_t[0].nucleos, 0);
    if (h[0] < 0) {
        di("1 un hilo solo: FALLO: plat_hilo_crear = %d", h[0]);
        return 2;
    }
    rc = plat_hilo_esperar(h[0], &st, 10u * 1000000u);
    tot1 = plat_hilo_cambios_total();
    informe_trab(&bh_t[0], "1");
    {
        int ok = rc == 0 && st == 0 && tot1 - tot0 == (BH_TRAMPOLIN ? bh_t[0].llamadas : 0);
        di("1 un hilo solo: %s (esperar %d, estado %d, total %u→%u = +%u, llamadas contadas %u)", ok ? "OK" : "FALLO", rc, st, tot0, tot1, tot1 - tot0,
           bh_t[0].llamadas);
        fallos += !ok;
        if (rc == 1) return 2; /* sigue vivo: no se puede seguir sin pisar su Trab */
        remove(bh_t[0].ruta);
    }

    /* 2. A LA VEZ: un trabajador por núcleo (0-2 y el 3 si se pide) + el hilo del juego con su corrutina y ráfagas desde el montón */
    bh_en_vuelo_max = 0;
    tot0 = plat_hilo_cambios_total();
    t0 = plat_us();
    for (int k = 0; k < (nucleo3 ? 4 : 3); k++) {
        char nm[32];
        snprintf(nm, sizeof nm, "h%d-nucleo%d", k, k);
        trab_iniciar(&bh_t[k], k, nm);
        bh_t[k].nucleos = 1u << k, bh_t[k].pila = 256 * 1024, bh_t[k].monton_cada = monton, bh_t[k].estrecho = 1;
        bh_t[k].min_rafagas = 16, bh_t[k].max_rafagas = 1u << 30, bh_t[k].hasta_us = t0 + (uint64_t)seg * 1000000u;
        h[nt] = plat_hilo_crear(nm, trabajador, &bh_t[k], bh_t[k].pila, bh_t[k].nucleos, 0);
        if (h[nt] < 0) {
            if (k == 3) di("2 núcleo 3: plat_hilo_crear = %d → el kernel no da el 4.º núcleo (¿sin CapUnlocker?); se sigue con 3 hilos", h[nt]);
            else {
                di("2 a la vez: FALLO: plat_hilo_crear(%s) = %d", nm, h[nt]);
                fallos++;
            }
            continue;
        }
        nucleos_pedidos |= 1u << k;
        nt++;
    }
    {
        /* el hilo del juego mientras tanto: corrutina (directa) y montón (cambia), alternando */
        unsigned c_juego0 = plat_hilo_cambios(), cuenta_juego = bh_juego.llamadas;
        trab_iniciar(&bh_tco, 8, "juego-corrutina");
        limites_reales(&bh_tco);
        bh_tco.contar = 0;
        preparar_callback(&bh_tco); /* la callback es del hilo que la crea: el del juego, el mismo de la corrutina */
        bh_co_parar = 0;
        coro_init_host(&bh_host);
        if (coro_create_host(&bh_co, corrutina, &bh_tco, &bh_host, 64 * 1024) != 0) {
            di("2 corrutina del juego: FALLO: coro_create_host");
            fallos++;
        } else {
            while (plat_us() < t0 + (uint64_t)seg * 1000000u || bh_tco.rafagas < 16) {
                unsigned c0, c1;
                int n;
                coro_switch_to(&bh_host, &bh_co);
                if (!monton) continue;
                c0 = plat_hilo_cambios();
                n = bh_en_pila(bh_juego.monton_tope, rafaga, &bh_juego);
                c1 = plat_hilo_cambios();
                tras_rafaga(&bh_juego, n, c0, c1, 1, 1);
            }
            bh_co_parar = 1;
            coro_switch_to(&bh_host, &bh_co); /* sale del bucle y termina: vuelve a bh_host */
            coro_destroy(&bh_co);
        }
        quitar_callback(&bh_tco);
        {
            unsigned dj = plat_hilo_cambios() - c_juego0, esp = BH_TRAMPOLIN ? bh_juego.llamadas - cuenta_juego : 0;
            int ok = !errores(&bh_juego) && !errores(&bh_tco) && dj == esp && bh_tco.rafagas >= 16;
            di("2 hilo del juego a la vez: %s — corrutina: %u ráfagas directas (errores %u, SP fuera de la pila del hilo %u); montón: %u ráfagas, "
               "cambios del hilo +%u (esperado +%u), callback %u veces, SP 0x%08X-0x%08X en 0x%08X-0x%08X",
               ok ? "OK" : "FALLO", bh_tco.rafagas, errores(&bh_tco), bh_tco.err_sp, bh_juego.rafagas, dj, esp, bh_juego.cb_veces,
               bh_juego.cb_veces ? (unsigned)bh_juego.cb_sp_min : 0u, (unsigned)bh_juego.cb_sp_max, (unsigned)bh_juego.lo_real,
               (unsigned)bh_juego.hi_real);
            if (!ok) informe_trab(&bh_tco, "2"), informe_trab(&bh_juego, "2");
            fallos += !ok;
            suma = esp;
        }
    }
    {
        int bien = 1, malos_cont = 0, malos_zona = 0, malos_res = 0, malos_cb = 0;
        unsigned raf = 0, ll = 0;
        for (int i = 0, k = 0; k < (nucleo3 ? 4 : 3); k++) {
            if (!(nucleos_pedidos >> k & 1)) continue;
            rc = plat_hilo_esperar(h[i++], &st, (unsigned)(seg + 20) * 1000000u);
            if (rc != 0 || st != 0) bien = 0;
            if (rc == 1) {
                di("2: %s sigue vivo tras %d s: el banco no puede seguir", bh_t[k].nombre, seg + 20);
                return 2;
            }
            informe_trab(&bh_t[k], "2");
            suma += BH_TRAMPOLIN ? bh_t[k].llamadas : 0;
            raf += bh_t[k].rafagas, ll += bh_t[k].llamadas;
            nucleos_vistos |= bh_t[k].cpus;
            malos_cont += bh_t[k].err_cuenta != 0;
            malos_zona += bh_t[k].err_zona + bh_t[k].err_sp != 0;
            malos_res += bh_t[k].err_io + bh_t[k].err_dato + bh_t[k].err_snp + bh_t[k].err_reloj + bh_t[k].err_id != 0;
            malos_cb += bh_t[k].err_cb != 0;
            if (bh_t[k].cb_veces) sin_cb = 0;
            if (bh_t[k].t_ini > tmax_ini) tmax_ini = bh_t[k].t_ini;
            if (bh_t[k].t_fin < tmin_fin) tmin_fin = bh_t[k].t_fin;
        }
        tot1 = plat_hilo_cambios_total();
        {
            int a_la_vez = nt >= 3 && tmax_ini < tmin_fin && bh_en_vuelo_max >= 3;
            di("2 a la vez: %s — %d hilos (núcleos pedidos %s, vistos %s) + el del juego, %.1f s solapados, máx. %d ráfagas en vuelo a la vez; %u ráfagas, "
               "%u llamadas contadas",
               a_la_vez && bien ? "OK" : "FALLO", nt, nucleos_txt(nucleos_pedidos, nb, sizeof nb), nucleos_txt(nucleos_vistos, nb2, sizeof nb2),
               tmin_fin > tmax_ini ? (double)(tmin_fin - tmax_ini) / 1e6 : 0.0, bh_en_vuelo_max, raf, ll);
            fallos += !(a_la_vez && bien);
        }
        di("2 resultados (E/S con pwrite/pread de 64 bits en la pila, variádica de 12 enteros, reloj, id): %s (%d hilos con errores)", malos_res ? "FALLO" : "OK",
           malos_res);
        di("2 contadores por hilo (cambios = sus llamadas, por ráfaga y en total): %s (%d hilos mal)", malos_cont ? "FALLO" : "OK", malos_cont);
        di("2 contador total: %s (%u→%u = +%u; suma de los hilos +%u)", tot1 - tot0 == suma ? "OK" : "FALLO", tot0, tot1, tot1 - tot0, suma);
        fallos += (malos_res != 0) + (malos_cont != 0) + (tot1 - tot0 != suma);
#if defined(__vita__)
        di("2 zona propia (pintura de su pila tocada en cada ráfaga y SP de la ráfaga en la pila ajena/montón): %s (%d hilos mal)", malos_zona ? "FALLO" : "OK",
           malos_zona);
        di("2 zona propia (SP en la callback, en su pila real y bajo su zona): %s (%d hilos mal)", sin_cb ? "NO COMPROBADO (la callback no corrió)"
                                                                                                    : malos_cb ? "FALLO" : "OK", malos_cb);
        fallos += (malos_zona != 0) + (malos_cb != 0);
#else
        (void)malos_zona, (void)malos_cb, (void)sin_cb;
        di("2 zona propia: no aplica (Linux)");
#endif
        di("2 núcleo 3: %s", !nucleo3 ? "no pedido (nucleo3=1 para probarlo)" : nucleos_pedidos >> 3 & 1 ? (nucleos_vistos >> 3 & 1 ? "sí, visto" : "creado, pero no visto en él")
                                                                                                       : "no (el kernel no lo da)");
    }

    /* 3. SIN REGISTRAR: el crudo (sceKernelCreateThread / pthread a pelo) y el que se quita */
    for (int q = 0; q < 2; q++) {
        Trab* t = &bh_sin[q];
        trab_iniciar(t, 20 + q, q ? "sin-reg-quitado" : "sin-reg-crudo");
        t->min_rafagas = 20;
        tot0 = plat_hilo_cambios_total();
        if (q == 0) {
#if defined(__vita__)
            Trab* pt = t;
            SceUInt espera = 10000000;
            SceUID th = sceKernelCreateThread(t->nombre, crudo_entrada, 0x10000100, 128 * 1024, 0, SCE_KERNEL_CPU_MASK_USER_1, NULL);
            st = -1;
            rc = th < 0 ? th : sceKernelStartThread(th, sizeof pt, &pt);
            if (rc >= 0) rc = sceKernelWaitThreadEnd(th, &st, &espera);
            if (th >= 0) sceKernelDeleteThread(th);
#else
            pthread_t th;
            void* r = (void*)(intptr_t)-1;
            rc = pthread_create(&th, NULL, crudo_entrada, t);
            if (rc == 0) rc = pthread_join(th, &r);
            st = (int)(intptr_t)r;
#endif
        } else {
            int hq = plat_hilo_crear(t->nombre, quitado, t, 128 * 1024, 1u << 2, 0);
            rc = hq < 0 ? hq : plat_hilo_esperar(hq, &st, 10000000u);
        }
        tot1 = plat_hilo_cambios_total();
        {
            int ok = rc >= 0 && st == 0 && tot1 == tot0 && t->registrado != 1;
            di("3 hilo sin registrar (%s): %s — registrado %d, cambios del hilo %u→%u, total %u→%u (tiene que quedarse), %u ráfagas directas "
               "(errores %u), esperar %d estado %d",
               q ? "plat_hilo_crear + plat_hilo_quitar" : "sceKernelCreateThread a pelo", ok ? "OK" : "FALLO", t->registrado, t->cambios_ini, t->cambios_fin,
               tot0, tot1, t->rafagas, errores(t), rc, st);
            if (!ok) informe_trab(t, "3");
            fallos += !ok;
        }
    }

    /* 4. crear y destruir en bucle (los registros se reutilizan) */
    {
        int malos = 0, primer_malo = -1;
        unsigned ll = 0;
        uint64_t tb = plat_us();
        tot0 = plat_hilo_cambios_total();
        for (int i = 0; i < vueltas; i++) {
            int hb[2];
            for (int j = 0; j < 2; j++) {
                char nm[32];
                snprintf(nm, sizeof nm, "bucle%d", j);
                trab_iniciar(&bh_bucle[j], 30 + j, nm);
                bh_bucle[j].nucleos = 1u << ((i + j) % 3), bh_bucle[j].pila = 128 * 1024, bh_bucle[j].monton_cada = monton ? 3 : 0,
                bh_bucle[j].estrecho = (i + j) & 1; /* RKO (03/12/26 07:58) — T9.12 (R): la mitad con el registro de plat_hilo_crear tal cual */
                bh_bucle[j].min_rafagas = bh_bucle[j].max_rafagas = 3;
                hb[j] = plat_hilo_crear(nm, trabajador, &bh_bucle[j], bh_bucle[j].pila, bh_bucle[j].nucleos, 0);
            }
            for (int j = 0; j < 2; j++) {
                int ok = hb[j] >= 0 && (rc = plat_hilo_esperar(hb[j], &st, 10000000u)) == 0 && st == 0;
                if (hb[j] >= 0 && rc == 1) {
                    di("4 bucle: vuelta %d, %s sigue vivo: el banco no puede seguir", i, bh_bucle[j].nombre);
                    return 2;
                }
                ll += BH_TRAMPOLIN ? bh_bucle[j].llamadas : 0;
                if (!ok) {
                    if (primer_malo < 0) {
                        primer_malo = i;
                        informe_trab(&bh_bucle[j], "4");
                    }
                    malos++;
                }
            }
            if ((i & 15) == 15) ctx->despierta();
        }
        tot1 = plat_hilo_cambios_total();
        {
            int ok = !malos && tot1 - tot0 == ll && plat_hilo_fallos() == fallos_hilo0;
            di("4 crear/destruir en bucle: %s — %d vueltas × 2 hilos (%.1f s), %d mal (la primera, vuelta %d), total +%u (esperado +%u), hilos sin registro "
               "%d→%d",
               ok ? "OK" : "FALLO", vueltas, (double)(plat_us() - tb) / 1e6, malos, primer_malo, tot1 - tot0, ll, fallos_hilo0, plat_hilo_fallos());
            fallos += !ok;
        }
    }
    quitar_callback(&bh_juego);
    free(bh_juego.monton);
    bh_juego.monton = NULL;
    for (int k = 0; k < BH_MAX; k++)
        if (bh_t[k].ruta[0]) remove(bh_t[k].ruta);
    for (int k = 0; k < 2; k++) remove(bh_sin[k].ruta), remove(bh_bucle[k].ruta);
    remove(bh_juego.ruta);
    remove(bh_tco.ruta);
    di("registros al acabar: %s", plat_hilo_txt(txt, sizeof txt));
    di("autoprueba de hilos: %s (%d apartados con FALLO)", fallos ? "FALLO" : "TODO OK", fallos);
    return fallos ? 1 : 0;
}
