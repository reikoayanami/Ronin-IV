/* RKO (07/11/26 12:29) — T7.12b (C): capa de plataforma de la Vita (contrato en plataforma.h). */
#if !defined(__vita__) && !defined(_GNU_SOURCE)
#define _GNU_SOURCE /* RKO (03/12/26 07:25) — T9.12 (A): pthread_timedjoin_np y la afinidad de plat_hilo_crear en Linux */
#endif
#include "plataforma.h"

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#if defined(__vita__)
#include <psp2/appmgr.h>
#include <psp2/kernel/processmgr.h>
#include <psp2/kernel/threadmgr.h>
#include <psp2/power.h>
#else
#include <pthread.h> /* RKO (03/12/26 07:25) — T9.12 (A): plat_hilo_crear en Linux */
#include <sched.h>
#include <time.h>
#endif

#if defined(__vita__)
static char dir[256] = "ux0:data/scon4";
#else
static char dir[1024] = ".";
#endif

const char* plat_dir(void) { return dir; }

void plat_set_dir(const char* d) {
    size_t n;

    snprintf(dir, sizeof dir, "%s", d && *d ? d : ".");
    n = strlen(dir);
    while (n > 1 && dir[n - 1] == '/') dir[--n] = 0;
}

static char* recorta(char* s) {
    char* e;

    while (*s && isspace((unsigned char)*s)) s++;
    e = s + strlen(s);
    while (e > s && isspace((unsigned char)e[-1])) *--e = 0;
    return s;
}

int plat_entorno_cargar(const char* fichero, int* malas) {
    FILE* f = fopen(fichero, "r");
    char linea[1024];
    int n = 0, m = 0;

    if (malas) *malas = 0;
    if (!f) return -1;
    while (fgets(linea, sizeof linea, f)) {
        char *s = recorta(linea), *igual, *var, *val;

        if (!*s || *s == '#') continue;
        igual = strchr(s, '=');
        if (!igual) {
            m++;
            continue;
        }
        *igual = 0;
        var = recorta(s);
        val = recorta(igual + 1);
        if (!*var || strchr(var, ' ')) {
            m++;
            continue;
        }
        if (*val) setenv(var, val, 1);
        else unsetenv(var);
        n++;
    }
    fclose(f);
    if (malas) *malas = m;
    return n;
}

uint64_t plat_us(void) {
#if defined(__vita__)
    return sceKernelGetProcessTimeWide();
#else
    struct timespec t;

    clock_gettime(CLOCK_MONOTONIC, &t);
    return (uint64_t)t.tv_sec * 1000000u + (uint64_t)t.tv_nsec / 1000u;
#endif
}

int plat_mkdir(const char* ruta) {
    int r = mkdir(ruta, 0777);

    return r == 0 || errno == EEXIST ? 0 : -1;
}

int plat_cpu_mhz(int mhz) {
#if defined(__vita__)
    if (mhz > 0) scePowerSetArmClockFrequency(mhz);
    return scePowerGetArmClockFrequency();
#else
    (void)mhz;
    return 0;
#endif
}

/* RKO (25/11/26 21:04) — T9.1 (A): ver plataforma.h; una sola vez aunque se llegue por dos caminos */
void (*plat_al_salir)(void);
static void al_salir(void) {
    void (*f)(void) = plat_al_salir;
    plat_al_salir = NULL;
    if (f) f();
}

int plat_relanzar(char* const argv[]) {
#if defined(__vita__)
    al_salir(); /* T9.1 (A) */
    plat_pila_hilo_apagar(); /* T7.12b (orq., 07/11/26 18:06): ver plat_salir */
    return sceAppMgrLoadExec("app0:eboot.bin", argv, NULL);
#else
    (void)argv;
    return -1;
#endif
}

/* RKO (03/12/26 07:25) — T9.12 (A): el trampolín POR HILO (contrato en plataforma.h; trampolin.S). Cada hilo registrado tiene un Reg en regs[]
 * (.bss: sobrevive al hilo, los totales y el apagado global lo ven todos) y un puntero a él en el hueco PLAT_TLS_HUECO de SU TLS; trampolin.S
 * lo lee con TPIDRURO (TPIDRURO − 0x800 + 4·hueco: el TLS del kernel va 0x800 bytes por debajo del puntero; Vita3K, kernel/src/thread.cpp y
 * kernel.cpp, «números del código descompilado»; reg_poner lo comprueba contra sceKernelGetTLSAddr y no registra si no cuadra). Un hilo
 * nuevo nace con los huecos a 0 (newlib cuenta con ello para el suyo, 0x89: lib_a-threading.o): sin registrar = directo.
 * usado: 0 libre, 1 rellenándose (nadie lo reclama), 2 vivo. Un Reg de un hilo ya borrado sin plat_hilo_quitar (sceKernelExitDeleteThread…)
 * se reclama cuando la tabla se llena (reg_barrer: sceKernelGetThreadInfo de su uid falla): su TLS murió con él, nadie lo lee. */
#if defined(__vita__)
typedef struct Reg {
    uint32_t lo, hi, tope, cambios; /* trampolin.S los lee por desplazamiento (0, 4, 8, 12): no cambiar el orden */
    int32_t uid;
    volatile uint32_t usado;
    char nombre[32];
} Reg;
/* global (trampolin.S solo da por bueno un puntero del hueco que caiga dentro de esta tabla: TABLA_BYTES = 16 × 56) */
Reg scon4_hilos_reg[PLAT_HILOS_MAX];
#define regs scon4_hilos_reg
_Static_assert(sizeof(Reg) == 56 && PLAT_HILOS_MAX == 16, "trampolin.S: TABLA_BYTES = 16 * 56");
static volatile int apagado;
static volatile uint32_t cambios_quitados;
static volatile int fallos;
static char reg_msg[160]; /* el último registro que falló (para plat_hilo_txt) */

static inline uint32_t tpidruro(void) {
    uint32_t v;
    __asm__ volatile("mrc p15, 0, %0, c13, c0, 3" : "=r"(v));
    return v;
}
static Reg** hueco(void) { return (Reg**)(uintptr_t)(tpidruro() - 0x800u + 4u * PLAT_TLS_HUECO); }
static int es_reg(const Reg* r) { return r >= regs && r < regs + PLAT_HILOS_MAX; }
static Reg* reg_propio(void) {
    Reg* r = *hueco();
    return es_reg(r) ? r : NULL;
}
static int info_hilo_uid(SceUID uid, SceKernelThreadInfo* info) {
    memset(info, 0, sizeof *info);
    info->size = sizeof *info;
    return sceKernelGetThreadInfo(uid, info);
}
static int info_hilo(SceKernelThreadInfo* info) { return info_hilo_uid(sceKernelGetThreadId(), info); }
static void reg_barrer(void) {
    for (unsigned i = 0; i < PLAT_HILOS_MAX; i++) {
        SceKernelThreadInfo info;
        uint32_t dos = 2, c;
        if (__atomic_load_n(&regs[i].usado, __ATOMIC_ACQUIRE) != 2) continue;
        if (info_hilo_uid(regs[i].uid, &info) >= 0) continue;
        c = regs[i].cambios;
        if (__atomic_compare_exchange_n(&regs[i].usado, &dos, 1, 0, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) {
            __atomic_add_fetch(&cambios_quitados, c, __ATOMIC_RELAXED);
            __atomic_store_n(&regs[i].usado, 0, __ATOMIC_RELEASE);
        }
    }
}
static Reg* reg_libre(void) {
    for (int pasada = 0; pasada < 2; pasada++) {
        for (unsigned i = 0; i < PLAT_HILOS_MAX; i++) {
            uint32_t cero = 0;
            if (__atomic_compare_exchange_n(&regs[i].usado, &cero, 1, 0, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) return &regs[i];
        }
        if (pasada == 0) reg_barrer();
    }
    return NULL;
}
/* el registro del hilo que llama (las importadas, antes de tocar nada: van por el trampolín con el registro de antes, si lo hay) */
static int reg_poner(const char* nombre, uint32_t lo, uint32_t hi, uint32_t tope) {
    Reg** h = hueco();
    void* oficial = sceKernelGetTLSAddr(PLAT_TLS_HUECO);
    SceUID uid = sceKernelGetThreadId();
    Reg* r;

    if (apagado) return -6;
    if ((void*)h != oficial) {
        snprintf(reg_msg, sizeof reg_msg, "hueco 0x%X: TPIDRURO 0x%08X - 0x800 + 0x%X = 0x%08X, pero sceKernelGetTLSAddr da 0x%08X: no se registra",
                 PLAT_TLS_HUECO, (unsigned)tpidruro(), 4 * PLAT_TLS_HUECO, (unsigned)(uintptr_t)h, (unsigned)(uintptr_t)oficial);
        return -5;
    }
    r = *h;
    if (r && !es_reg(r)) {
        snprintf(reg_msg, sizeof reg_msg, "hueco 0x%X de TLS ocupado por otro (0x%08X) en el hilo 0x%X: no se registra", PLAT_TLS_HUECO,
                 (unsigned)(uintptr_t)r, (unsigned)uid);
        return -5;
    }
    /* RKO (03/12/26 07:56) — T9.12 (R): un puntero de la tabla que no es de ESTE hilo (registro libre o de otro uid: un TLS que no naciera a 0,
     * o el de un hilo que murió sin quitarse y cuya memoria se reutilizó) no se toma: ese registro puede ser de un hilo vivo. Uno nuevo. */
    if (r && (__atomic_load_n(&r->usado, __ATOMIC_ACQUIRE) != 2 || r->uid != uid)) r = NULL;
    if (!r) {
        r = reg_libre();
        if (!r) {
            snprintf(reg_msg, sizeof reg_msg, "tabla de hilos llena (%d): no se registra el hilo 0x%X", PLAT_HILOS_MAX, (unsigned)uid);
            return -4;
        }
        r->cambios = 0;
    }
    snprintf(r->nombre, sizeof r->nombre, "%s", nombre ? nombre : "?");
    r->uid = uid;
    r->tope = tope & ~7u;
    r->hi = hi;
    r->lo = lo;
    __atomic_store_n(&r->usado, 2, __ATOMIC_RELEASE);
    *h = r;
    if (apagado) r->hi = 0xFFFFFFFFu, r->lo = 0; /* plat_trampolin_apagar a la vez desde otro hilo: que no se escape */
    return 0;
}

int plat_hilo_registrar(const char* nombre, unsigned margen) {
    SceKernelThreadInfo info;
    uint32_t sp, lo, hi;

    if (info_hilo(&info) < 0) return -1;
    __asm__ volatile("mov %0, sp" : "=r"(sp));
    lo = (uint32_t)(uintptr_t)info.stack;
    hi = lo + (uint32_t)info.stackSize;
    if (sp < lo || sp >= hi) return -2;
    if (!margen) margen = 64 * 1024;
    if (sp - lo < margen + 16 * 1024) return -3; /* menos de 16 KiB para las llamadas al sistema */
    return reg_poner(nombre ? nombre : info.name, lo, hi, sp - margen);
}

int plat_hilo_registrar_zona(const char* nombre, uint32_t lo, uint32_t hi, uint32_t tope) {
    SceKernelThreadInfo info;
    uint32_t rlo, rhi;

    if (info_hilo(&info) < 0) return -1;
    rlo = (uint32_t)(uintptr_t)info.stack;
    rhi = rlo + (uint32_t)info.stackSize;
    tope &= ~7u;
    if (lo >= hi || tope < rlo + 16 * 1024 || tope > rhi) return -3;
    return reg_poner(nombre ? nombre : info.name, lo, hi, tope);
}

void plat_hilo_quitar(void) {
    Reg** h = hueco();
    Reg* r = *h;

    if (!es_reg(r)) return;
    *h = NULL; /* desde aquí, directo */
    /* RKO (03/12/26 07:56) — T9.12 (R): solo se libera si es de este hilo (ver reg_poner): el de otro sigue siendo suyo */
    if (__atomic_load_n(&r->usado, __ATOMIC_ACQUIRE) != 2 || r->uid != sceKernelGetThreadId()) return;
    __atomic_add_fetch(&cambios_quitados, r->cambios, __ATOMIC_RELAXED);
    r->cambios = 0;
    __atomic_store_n(&r->usado, 0, __ATOMIC_RELEASE);
}

int plat_hilo_registrado(void) { return reg_propio() != NULL; }

int plat_hilo_limites(uint32_t* lo, uint32_t* hi, uint32_t* tope) {
    Reg* r = reg_propio();
    if (!r) return -1;
    if (lo) *lo = r->lo;
    if (hi) *hi = r->hi;
    if (tope) *tope = r->tope;
    return 0;
}

int plat_hilo_fallos(void) { return fallos; }

unsigned plat_hilo_cambios(void) {
    Reg* r = reg_propio();
    return r ? r->cambios : 0;
}

unsigned plat_hilo_cambios_total(void) {
    uint32_t t = __atomic_load_n(&cambios_quitados, __ATOMIC_RELAXED);
    for (unsigned i = 0; i < PLAT_HILOS_MAX; i++)
        if (__atomic_load_n(&regs[i].usado, __ATOMIC_ACQUIRE) == 2) t += regs[i].cambios;
    return t;
}

const char* plat_hilo_txt(char* buf, unsigned n) {
    unsigned k = 0, vivos = 0;
    Reg** h = hueco();

    for (unsigned i = 0; i < PLAT_HILOS_MAX; i++) vivos += __atomic_load_n(&regs[i].usado, __ATOMIC_ACQUIRE) == 2;
    k += snprintf(buf + k, n - k, "trampolín por hilo (hueco 0x%X de TLS%s): %u registrados, %u cambios de pila en total (%u de hilos ya quitados), "
                  "%d hilos sin registrar por fallo; este hilo: TPIDRURO 0x%08X, hueco en 0x%08X, %s",
                  PLAT_TLS_HUECO, apagado ? ", APAGADO" : "", vivos, plat_hilo_cambios_total(), (unsigned)cambios_quitados, fallos,
                  (unsigned)tpidruro(), (unsigned)(uintptr_t)h, reg_propio() ? "registrado" : "sin registrar");
    for (unsigned i = 0; i < PLAT_HILOS_MAX && k < n; i++) {
        Reg* r = &regs[i];
        if (__atomic_load_n(&r->usado, __ATOMIC_ACQUIRE) != 2) continue;
        k += snprintf(buf + k, n - k, "\n  «%s» hilo 0x%X: [0x%08X, 0x%08X), zona bajo 0x%08X, %u cambios", r->nombre, (unsigned)r->uid,
                      (unsigned)r->lo, (unsigned)r->hi, (unsigned)r->tope, (unsigned)r->cambios);
    }
    if (reg_msg[0] && k < n) snprintf(buf + k, n - k, "\n  último fallo: %s", reg_msg);
    return buf;
}

void plat_trampolin_apagar(void) {
    apagado = 1;
    for (unsigned i = 0; i < PLAT_HILOS_MAX; i++)
        if (__atomic_load_n(&regs[i].usado, __ATOMIC_ACQUIRE)) regs[i].hi = 0xFFFFFFFFu, regs[i].lo = 0; /* todo SP «dentro»: directo */
}

/* hilos con registro: el arranque viaja en la pila del hilo nuevo (sceKernelStartThread la copia) */
struct arranque {
    int (*fn)(void*);
    void* arg;
    char nombre[32];
};
static int hilo_entrada(SceSize n, void* p) {
    struct arranque a;
    SceKernelThreadInfo info;
    int r = -1;

    (void)n;
    memcpy(&a, p, sizeof a);
    if (info_hilo(&info) >= 0) {
        uint32_t lo = (uint32_t)(uintptr_t)info.stack, zona = (uint32_t)info.stackSize / 4;
        if (zona < 16 * 1024) zona = 16 * 1024;
        if (zona > 64 * 1024) zona = 64 * 1024;
        r = reg_poner(a.nombre, lo, lo + (uint32_t)info.stackSize, lo + zona); /* zona en el FONDO de la pila; los marcos, encima */
    }
    if (r != 0) __atomic_add_fetch(&fallos, 1, __ATOMIC_RELAXED);
    r = a.fn(a.arg);
    plat_hilo_quitar();
    return r;
}
int plat_hilo_crear(const char* nombre, int (*fn)(void*), void* arg, unsigned pila, unsigned nucleos, int prioridad) {
    struct arranque a;
    int mascara = 0, r;
    SceUID th;

    for (int k = 0; k < 4; k++)
        if (nucleos & (1u << k)) mascara |= 0x10000 << k; /* SCE_KERNEL_CPU_MASK_USER_k (el 3: 0x80000, 4.º núcleo) */
    memset(&a, 0, sizeof a);
    a.fn = fn;
    a.arg = arg;
    snprintf(a.nombre, sizeof a.nombre, "%s", nombre ? nombre : "scon4-hilo");
    th = sceKernelCreateThread(a.nombre, hilo_entrada, prioridad ? prioridad : 0x10000100, pila, 0, mascara, NULL);
    if (th < 0) return th;
    if ((r = sceKernelStartThread(th, sizeof a, &a)) < 0) {
        sceKernelDeleteThread(th);
        return r;
    }
    return th;
}
int plat_hilo_esperar(int h, int* estado, unsigned us) {
    SceUInt to = us;
    int st = 0, r = sceKernelWaitThreadEnd(h, &st, us ? &to : NULL);

    if (r == (int)0x80028005) return 1; /* SCE_KERNEL_ERROR_WAIT_TIMEOUT */
    if (r < 0) return r;
    sceKernelDeleteThread(h);
    if (estado) *estado = st;
    return 0;
}

/* fn(arg) con el SP en tope (Thumb o ARM: el compilador elige el modo; las instrucciones valen en los dos) */
__attribute__((naked, noinline)) int plat_llamar_en_pila(__attribute__((unused)) void* tope, __attribute__((unused)) int (*fn)(void*),
                                                         __attribute__((unused)) void* arg) {
    __asm__ volatile("push {r4, lr}\n\t"
                     "mov r4, sp\n\t"
                     "bic r0, r0, #7\n\t"
                     "mov sp, r0\n\t"
                     "mov r0, r2\n\t"
                     "blx r1\n\t"
                     "mov sp, r4\n\t"
                     "pop {r4, pc}\n\t");
}

/* lo de T7.12b, sobre lo de arriba */
int plat_pila_hilo_init(void) { return plat_hilo_registrar(NULL, 0); }
const char* plat_pila_hilo_txt(char* buf, unsigned n) {
    Reg* r = reg_propio();
    if (r)
        snprintf(buf, n, "pila del hilo 0x%08X-0x%08X, zona del trampolín bajo 0x%08X, %u llamadas al sistema cambiadas de pila (todos los hilos: %u)",
                 (unsigned)r->lo, (unsigned)r->hi, (unsigned)r->tope, (unsigned)r->cambios, plat_hilo_cambios_total());
    else
        snprintf(buf, n, "hilo sin registrar en el trampolín (todos los hilos: %u cambios de pila)%s%s", plat_hilo_cambios_total(),
                 reg_msg[0] ? "; " : "", reg_msg);
    return buf;
}
unsigned plat_pila_hilo_cambios(void) { return plat_hilo_cambios_total(); }
#else
/* Linux: sin trampolín; los hilos de plat_hilo_crear, con pthread (el banco del PC y la autoprueba de hilos de B) */
int plat_pila_hilo_init(void) { return 0; }
const char* plat_pila_hilo_txt(char* buf, unsigned n) {
    snprintf(buf, n, "sin trampolín (no es la Vita)");
    return buf;
}
unsigned plat_pila_hilo_cambios(void) { return 0; }
int plat_hilo_registrar(const char* nombre, unsigned margen) {
    (void)nombre, (void)margen;
    return 0;
}
int plat_hilo_registrar_zona(const char* nombre, uint32_t lo, uint32_t hi, uint32_t tope) {
    (void)nombre, (void)lo, (void)hi, (void)tope;
    return 0;
}
void plat_hilo_quitar(void) {}
int plat_hilo_registrado(void) { return -1; }
int plat_hilo_limites(uint32_t* lo, uint32_t* hi, uint32_t* tope) {
    (void)lo, (void)hi, (void)tope;
    return -1;
}
int plat_hilo_fallos(void) { return 0; }
unsigned plat_hilo_cambios(void) { return 0; }
unsigned plat_hilo_cambios_total(void) { return 0; }
const char* plat_hilo_txt(char* buf, unsigned n) { return plat_pila_hilo_txt(buf, n); }
void plat_trampolin_apagar(void) {}
int plat_llamar_en_pila(void* tope, int (*fn)(void*), void* arg) {
    (void)tope;
    return fn(arg);
}

static struct {
    pthread_t t;
    int usado;
} hilos_px[PLAT_HILOS_MAX];
struct arranque_px {
    int (*fn)(void*);
    void* arg;
};
static void* entrada_px(void* p) {
    struct arranque_px a = *(struct arranque_px*)p;
    free(p);
    return (void*)(intptr_t)a.fn(a.arg);
}
int plat_hilo_crear(const char* nombre, int (*fn)(void*), void* arg, unsigned pila, unsigned nucleos, int prioridad) {
    pthread_attr_t at;
    struct arranque_px* a;
    int h = -1, r;

    (void)nombre, (void)prioridad;
    for (int i = 0; i < PLAT_HILOS_MAX && h < 0; i++) {
        int cero = 0;
        if (__atomic_compare_exchange_n(&hilos_px[i].usado, &cero, 1, 0, __ATOMIC_ACQ_REL, __ATOMIC_RELAXED)) h = i;
    }
    if (h < 0) return -1;
    pthread_attr_init(&at);
    if (pila >= 65536) pthread_attr_setstacksize(&at, pila);
    if (nucleos) { /* bit k = la k-ésima CPU permitida al proceso (aislar.sh lo limita a un conjunto), como bv_cpu de banco_video.c */
        cpu_set_t perm, s;
        int hay = 0;
        CPU_ZERO(&s);
        if (sched_getaffinity(0, sizeof perm, &perm) == 0)
            for (int c = 0, k = 0; c < CPU_SETSIZE && k < 32; c++)
                if (CPU_ISSET(c, &perm)) {
                    if (nucleos & (1u << k)) CPU_SET(c, &s), hay = 1;
                    k++;
                }
        if (!hay) {
            pthread_attr_destroy(&at);
            __atomic_store_n(&hilos_px[h].usado, 0, __ATOMIC_RELEASE);
            return -1;
        }
        pthread_attr_setaffinity_np(&at, sizeof s, &s);
    }
    a = malloc(sizeof *a);
    r = -1;
    if (a) {
        a->fn = fn, a->arg = arg;
        r = pthread_create(&hilos_px[h].t, &at, entrada_px, a);
        if (r != 0) free(a);
    }
    pthread_attr_destroy(&at);
    if (r != 0) {
        __atomic_store_n(&hilos_px[h].usado, 0, __ATOMIC_RELEASE);
        return -1;
    }
    return h;
}
int plat_hilo_esperar(int h, int* estado, unsigned us) {
    void* rv = NULL;
    int r;

    if (h < 0 || h >= PLAT_HILOS_MAX || !__atomic_load_n(&hilos_px[h].usado, __ATOMIC_ACQUIRE)) return -1;
    if (us) {
        struct timespec t;
        clock_gettime(CLOCK_REALTIME, &t);
        t.tv_sec += us / 1000000u;
        t.tv_nsec += (long)(us % 1000000u) * 1000;
        if (t.tv_nsec >= 1000000000L) t.tv_sec++, t.tv_nsec -= 1000000000L;
        r = pthread_timedjoin_np(hilos_px[h].t, &rv, &t);
        if (r == ETIMEDOUT) return 1;
    } else {
        r = pthread_join(hilos_px[h].t, &rv);
    }
    if (r != 0) return -1;
    __atomic_store_n(&hilos_px[h].usado, 0, __ATOMIC_RELEASE);
    if (estado) *estado = (int)(intptr_t)rv;
    return 0;
}
#endif

/* RKO (07/11/26 17:19) — T7.12b (A): pilas de las corrutinas DENTRO de la pila real del hilo del juego. El kernel de la Vita comprueba el SP contra
 * la pila registrada del hilo también en entradas asíncronas (expulsión, cambio perezoso de VFP; stop reason 0x10006 con el PC en
 * padr_hook, crash3 del orquestador), no solo en llamadas al sistema (eso lo cubre trampolin.S). Así que la ventana de pilas de consola
 * (gmem.h: gmem_pilas) sale de la parte baja de la pila de un hilo creado con 9-12 MiB; arriba quedan los marcos del host y la zona
 * del trampolín (el tope del registro del hilo; T9.12: por hilo). */
#define PILAS_BYTES  0x00800000u
#define PILAS_GUARDA 0x00010000u /* entre el fondo de la pila y el bloque, y entre el bloque y la zona del trampolín */
/* RKO (08/12/26 11:27) — T9.15 (A): 256 KiB → 1 MiB + 320 KiB: la pila del host de gos_host_call (GOS_HOST_PILA = 1 MiB + 4 KiB de guarda pintada,
 * reservada al arrancar: gos_host_preparar) y lo de antes (las de 64 KiB de prueba_coro.c y banco_hilos.c). Con la pila del hilo de 12 MiB caben
 * (8 MiB + 2 guardas + esto + 320 KiB del trampolín ≈ 9,7 MiB); con la de 9 MiB, plat_pilas_juego dice «sin sitio». */
#define ZONA_HOST    0x00150000u /* encima del bloque (con guarda): las pilas de coro_create_host */
#if defined(__vita__)
struct hilo_juego_args {
    int (*fn)(int, char**);
    int argc;
    char** argv;
};
/* RKO (07/11/26 17:23) — T7.12b (A): carrera con trampolin.S: scon4_pila_hilo es global y, en cuanto el hilo del juego lo activa
 * (plat_pila_hilo_init), una llamada envuelta del hilo PRINCIPAL desde fuera de esa pila saltaría a la zona del trampolín del otro
 * hilo. Por eso el principal levanta principal_espera justo antes de bloquearse en sceKernelWaitThreadEnd (su comprobación de
 * pila pasa con el trampolín apagado) y el hilo del juego espera a verlo y 100 ms más antes de arrancar el banco; al terminar, el
 * hilo del juego apaga el trampolín y vuelve, y el principal sale (exit en el hilo secundario hacía caer a Vita3K al final). */
/* RKO (03/12/26 07:25) — T9.12 (A): con el trampolín POR HILO esa carrera ya no existe: el registro de «scon4-juego» (plat_pila_hilo_init, en
 * banco_main) cuelga del TLS de ESE hilo y el principal no se registra nunca (hueco a 0: directo, también en sceKernelWaitThreadEnd y en los
 * finalizadores de la libc). Fuera principal_espera y los 100 ms; al volver fn, el hilo quita su registro (el Reg vive en .bss: nada queda
 * apuntando a la pila borrada) y el principal sale con llamadas directas, como antes. */
static int hilo_juego_entrada(SceSize n, void* p) {
    struct hilo_juego_args a;
    int r;
    (void)n;
    memcpy(&a, p, sizeof a);
    r = a.fn(a.argc, a.argv);
    plat_hilo_quitar();
    return r;
}
int plat_hilo_juego(int (*fn)(int, char**), int argc, char** argv, unsigned* pila_bytes) {
    static const unsigned tam[] = {12u << 20, 11u << 20, 10u << 20, 9u << 20};
    struct hilo_juego_args a = {fn, argc, argv};
    SceUID th = -1;
    int st = -1;
    unsigned i;

    for (i = 0; i < sizeof tam / sizeof tam[0] && th < 0; i++) {
        th = sceKernelCreateThread("scon4-juego", hilo_juego_entrada, 0x10000100, tam[i], 0, 0, NULL);
        if (th >= 0 && pila_bytes) *pila_bytes = tam[i];
    }
    if (th < 0) return th;
    if (sceKernelStartThread(th, sizeof a, &a) < 0) return -1;
    sceKernelWaitThreadEnd(th, &st, NULL);
    sceKernelDeleteThread(th);
    return st;
}
int plat_pilas_juego(void** pilas, void** zona_host, unsigned* zona_host_n, char* msg, unsigned len) {
    SceKernelThreadInfo info;
    uint32_t sp, lo, hi, p, techo;

    memset(&info, 0, sizeof info);
    info.size = sizeof info;
    *pilas = NULL;
    *zona_host = NULL;
    *zona_host_n = 0;
    if (sceKernelGetThreadInfo(sceKernelGetThreadId(), &info) < 0) {
        snprintf(msg, len, "pilas: sceKernelGetThreadInfo falló");
        return -1;
    }
    __asm__ volatile("mov %0, sp" : "=r"(sp));
    lo = (uint32_t)(uintptr_t)info.stack;
    hi = lo + (uint32_t)info.stackSize;
    p = (lo + PILAS_GUARDA + 0xFFFu) & ~0xFFFu;
    /* trampolin.S usa la zona bajo el tope del registro de este hilo (sp - 64 KiB al llamar a plat_pila_hilo_init; T9.12: por hilo) */
    techo = sp - 0x10000u - 0x40000u;  /* 256 KiB para el trampolín y lo que crezca el host por debajo de aquí */
    snprintf(msg, len, "pilas de corrutina 0x%08X-0x%08X y del host 0x%08X-0x%08X en la pila del hilo 0x%08X-0x%08X (SP 0x%08X)",
             (unsigned)p, (unsigned)(p + PILAS_BYTES), (unsigned)(p + PILAS_BYTES + PILAS_GUARDA),
             (unsigned)(p + PILAS_BYTES + PILAS_GUARDA + ZONA_HOST), (unsigned)lo, (unsigned)hi, (unsigned)sp);
    if (sp < lo || sp >= hi || p + PILAS_BYTES + PILAS_GUARDA + ZONA_HOST + PILAS_GUARDA > techo) return -1;
    *pilas = (void*)(uintptr_t)p;
    *zona_host = (void*)(uintptr_t)(p + PILAS_BYTES + PILAS_GUARDA);
    *zona_host_n = ZONA_HOST;
    return 0;
}
/* RKO (07/11/26 18:06) — T7.12b (orquestador): en la Vita real el banco caía al salir con START (data abort en scon4_trampolin): el hilo del juego
 * llamaba a sceKernelExitProcess sin apagar el trampolín, y los finalizadores de la libc (psvDebugScreenFinish) corrían en el hilo
 * PRINCIPAL, cuyo SP está fuera de la pila del hilo del juego: el trampolín saltaba a la zona de una pila ya liberada. Toda salida
 * del proceso pasa por aquí: trampolín apagado (llamadas directas) y después sceKernelExitProcess. */
void plat_pila_hilo_apagar(void) { plat_trampolin_apagar(); } /* RKO (03/12/26 07:25) — T9.12 (A): el apagado global de todos los registros */
void plat_salir(int codigo) {
    al_salir(); /* T9.1 (A): antes de apagar el trampolín (son llamadas al sistema) */
    plat_pila_hilo_apagar();
    sceKernelExitProcess(codigo);
}
int plat_sp_en_pila_hilo(uint32_t sp) {
    SceKernelThreadInfo info;
    uint32_t lo;

    memset(&info, 0, sizeof info);
    info.size = sizeof info;
    if (sceKernelGetThreadInfo(sceKernelGetThreadId(), &info) < 0) return 0;
    lo = (uint32_t)(uintptr_t)info.stack;
    return sp >= lo && sp < lo + (uint32_t)info.stackSize;
}
#else
int plat_hilo_juego(int (*fn)(int, char**), int argc, char** argv, unsigned* pila_bytes) {
    if (pila_bytes) *pila_bytes = 0;
    return fn(argc, argv);
}
int plat_pilas_juego(void** pilas, void** zona_host, unsigned* zona_host_n, char* msg, unsigned len) {
    *pilas = NULL;
    *zona_host = NULL;
    *zona_host_n = 0;
    snprintf(msg, len, "pilas de corrutina en el montón (Linux)");
    return 0;
}
void plat_pila_hilo_apagar(void) {}
void plat_salir(int codigo) {
    al_salir(); /* T9.1 (A) */
    exit(codigo);
}
int plat_sp_en_pila_hilo(uint32_t sp) {
    (void)sp;
    return -1;
}
#endif
