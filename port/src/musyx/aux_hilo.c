/* RKO (03/12/26 14:46) — T9.12b-2 (B): D4, los auxiliares de MusyX (salHandleAuxProcessing: la reverb HI y el eco) en el hilo «scon4-aux», detrás de
 * SCON4_MUSYX_AUX=hilo | hilo_estres. Qué se mueve, dónde se junta y por qué: musyx/mx_aux_hilo.h. Apagado (lo de siempre), de aquí solo se ejecuta
 * mx_aux_hilo_iniciar una vez (getenv) y las juntas son una comparación con 0 (mx_aux_hilo_pend).
 * Un productor (el hilo del juego: apuntar y juntar) y un consumidor (el hilo «scon4-aux»): cola de COLA trabajos con dos contadores atómicos que
 * solo crecen (metidos, hechos; seq_cst: lo que escribe el juego antes de meter lo ve el hilo, y lo que escribe el hilo —la RAM de consola— antes
 * de marcar «hecho» lo ve el juego al juntar). Esperas: primero activa (GIRO vueltas con pause/yield), luego dormida en un semáforo (RKO
 * (03/12/26 14:57): semáforos y no pthread, porque scon4-banco de la Vita no enlaza la pthread de newlib: sem_t de POSIX en Linux, SceKernelSema en la
 * Vita; mismo algoritmo en los dos); quien duerme lo marca (durmiendo/esperando) ANTES de volver a mirar el contador, y quien despierta mueve
 * el suyo y DESPUÉS se lleva la marca (atomic_exchange) y, si la había, da el semáforo (Dekker con seq_cst: uno de los dos ve al otro: no se
 * pierde ningún despertar; un despertar de más solo hace mirar otra vez). Con la junta de cada tic (salCtrlDsp, antes de la foto) nunca hay más de un
 * trabajo en la cola; si se llenara, apuntar junta antes. */
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "coro.h"            /* coro_ftz */
#include "guest/ppcfp.h"     /* gos_fp_ni, ppcfp_o4_modo / ppcfp_o4_iniciar */
#include "musyx/mx_aux_hilo.h"
#include "musyx/mx_o7.h"     /* mx_o7_on */
#include "musyx/mx_port.h"

extern gu8 salAuxFrame; /* hw_dspctrl.c / hardware.c: el trío de búferes auxiliares (0-2) del tic */

#if defined(__vita__)
#include <psp2/kernel/threadmgr.h>
/* port/src/vita/plataforma.c (scon4_vita_plat, la enlaza scon4-banco): el hilo con su registro del trampolín (docs/f9/trampolin.md). Débiles: sin
 * ella no hay hilo (los auxiliares siguen en el tic) */
int plat_hilo_crear(const char* nombre, int (*fn)(void*), void* arg, unsigned pila, unsigned nucleos, int prioridad) __attribute__((weak));
int plat_hilo_esperar(int h, int* estado, unsigned us) __attribute__((weak));
typedef SceUID Sem;
static int sem_crear(Sem* s, const char* nombre) { return (*s = sceKernelCreateSema(nombre, 0, 0, 1 << 20, NULL)) >= 0 ? 0 : -1; }
static void sem_esperar(Sem* s) { (void)sceKernelWaitSema(*s, 1, NULL); }
static void sem_dar(Sem* s) { (void)sceKernelSignalSema(*s, 1); }
#else
#include <errno.h>
#include <pthread.h>
#include <semaphore.h>
typedef sem_t Sem;
static int sem_crear(Sem* s, const char* nombre) { return (void)nombre, sem_init(s, 0, 0); }
static void sem_esperar(Sem* s) {
    while (sem_wait(s) != 0 && errno == EINTR) {
    }
}
static void sem_dar(Sem* s) { (void)sem_post(s); }
#endif

#define COLA      4u          /* trabajos (con la junta de cada tic, como mucho 1 a la vez) */
#define GIRO_HILO 4096u       /* vueltas de espera activa del hilo antes de dormir (tics seguidos: el siguiente llega en decenas de µs) */
#define GIRO_JUEGO 16384u     /* las de la junta antes de dormir */
#define PILA_HILO (128u << 10)

typedef struct {
    u32 n;
    MxAuxEjecutarFn ejecutar; /* RKO (03/12/26 15:17) — T9.12b-2 (B): salAuxEjecutar, como puntero (mx_aux_hilo.h: sin arrastrar hw_dspctrl.o) */
    MxAuxLlamada l[MX_AUX_LLAMADAS_MAX];
} Trabajo;

int mx_aux_hilo_modo = -1;
int mx_aux_hilo_pend;

static Trabajo cola[COLA];
static atomic_uint metidos, hechos;
static atomic_int durmiendo, esperando, parar, estres;
static atomic_uint n_callbacks; /* 32 bits: sin atómicas de 64 bits en i686/ARMv7 */
static Sem s_trabajo, s_hecho; /* «hay trabajo» (duerme el hilo) y «trabajo hecho» (duerme la junta) */
/* solo el hilo del juego */
static u32 metidos_j;
static int vivo, fallo, atexit_puesto, sems;
static unsigned nucleos;
#if defined(__vita__)
static int prioridad_vita; /* RKO (11/12/26 11:51) — T9.19 (C): la de plat_hilo_crear (0 = la de serie); solo la Vita (mx_aux_hilo_prioridad) */
static int hilo_vita = -1;
#else
static pthread_t hilo_px;
#endif
static MxAuxHiloCuentas cu;

/* RKO (03/12/26 14:52) — T9.12b-2 (B): el entorno de coma flotante del hilo del juego (MXCSR / FPCR / FPSCR entero: el «flush to zero» del modo NI, DN = 0 en
 * ARM y lo que le haya puesto quien arranca, como el fp_preparar del banco), leído en el hilo del juego al crear el hilo y puesto en el hilo al
 * empezar: los callbacks corren con el mismo entorno que en el tic */
static unsigned long long fp_juego;
static unsigned long long fp_leer(void) {
#if defined(__x86_64__) || defined(__i386__)
    return __builtin_ia32_stmxcsr();
#elif defined(__aarch64__)
    unsigned long long v;
    __asm__ volatile("mrs %0, fpcr" : "=r"(v));
    return v;
#elif defined(__arm__) && defined(__VFP_FP__) && !defined(__SOFTFP__)
    unsigned v;
    __asm__ volatile("vmrs %0, fpscr" : "=r"(v));
    return v;
#else
    return 0;
#endif
}
static void fp_poner(unsigned long long v) {
#if defined(__x86_64__) || defined(__i386__)
    __builtin_ia32_ldmxcsr((unsigned)v);
#elif defined(__aarch64__)
    __asm__ volatile("msr fpcr, %0" : : "r"(v));
#elif defined(__arm__) && defined(__VFP_FP__) && !defined(__SOFTFP__)
    __asm__ volatile("vmsr fpscr, %0" : : "r"((unsigned)v));
#else
    (void)v;
    coro_ftz(gos_fp_ni);
#endif
}

static inline void girar(void) {
#if defined(__x86_64__) || defined(__i386__)
    __builtin_ia32_pause();
#elif defined(__arm__) || defined(__aarch64__)
    __asm__ volatile("yield");
#endif
}

/* hilo_estres: 0-2 ms al azar antes de cada trabajo (generador propio del hilo: no toca el rand() del juego) */
static void retraso_estres(u32* x) {
    u32 us;

    *x ^= *x << 13, *x ^= *x >> 17, *x ^= *x << 5;
    us = *x % 2001u;
    if (us < 200u) return; /* uno de cada diez, sin retraso */
#if defined(__vita__)
    sceKernelDelayThread(us);
#else
    {
        struct timespec ts;
        ts.tv_sec = 0, ts.tv_nsec = (long)us * 1000L;
        nanosleep(&ts, NULL);
    }
#endif
}

static void bucle(void) {
    u32 h = atomic_load(&hechos), m, i, x = 0x9E3779B9u;

    fp_poner(fp_juego); /* el entorno de coma flotante del hilo del juego (FZ del modo NI; en ARM, DN = 0: la Vita nace con DN = 1) */
    for (;;) {
        m = atomic_load(&metidos);
        if (m == h) {
            u32 giro = atomic_load(&estres) ? 0u : GIRO_HILO;
            for (i = 0; i < giro && m == h && !atomic_load_explicit(&parar, memory_order_relaxed); i++) girar(), m = atomic_load(&metidos);
            while (m == h) {
                if (atomic_load(&parar)) return; /* parar (la cola ya está vacía: parar junta antes) */
                atomic_store(&durmiendo, 1);
                if ((m = atomic_load(&metidos)) == h && !atomic_load(&parar)) sem_esperar(&s_trabajo);
                atomic_store(&durmiendo, 0);
                m = atomic_load(&metidos);
            }
        }
        if (atomic_load_explicit(&estres, memory_order_relaxed)) retraso_estres(&x);
        {
            const Trabajo* t = &cola[h % COLA];
            t->ejecutar(t->l, t->n);
            atomic_fetch_add_explicit(&n_callbacks, t->n, memory_order_relaxed);
        }
        atomic_store(&hechos, ++h);
        if (atomic_exchange(&esperando, 0)) sem_dar(&s_hecho);
    }
}

#if defined(__vita__)
static int hilo_vita_fn(void* arg) {
    (void)arg;
    bucle();
    return 0;
}
#else
static void* hilo_px_fn(void* arg) {
    (void)arg;
    bucle();
    return NULL;
}
#endif

static void resumen(void) {
    MxAuxHiloCuentas c;

    mx_aux_hilo_cuentas(&c);
    fprintf(stderr, "SCON4_MUSYX_AUX: %llu tics apuntados, %llu callbacks en el hilo, %llu juntas (%llu esperando al hilo, %llu dormidas), como mucho %u pendiente(s)%s\n",
            (unsigned long long)c.apuntadas, (unsigned long long)c.callbacks, (unsigned long long)c.juntas, (unsigned long long)c.esperas,
            (unsigned long long)c.dormidas, (unsigned)c.max_pend, fallo ? "; SIN HILO (no se pudo crear: en el tic, como siempre)" : "");
}

/* la primera llamada apuntada (hilo del juego): SCON4_O7 y SCON4_O4 se leen aquí si nadie lo ha hecho (el hilo solo los mira) y se crea el hilo */
static void arrancar(void) {
    (void)mx_o7_on();
    if (ppcfp_o4_modo < 0) (void)ppcfp_o4_iniciar();
    fp_juego = fp_leer();
    atomic_store(&hechos, metidos_j);
    atomic_store(&parar, 0);
    if (!sems) sems = sem_crear(&s_trabajo, "scon4-aux-trabajo") == 0 && sem_crear(&s_hecho, "scon4-aux-hecho") == 0;
    vivo = 0;
    if (sems) {
#if defined(__vita__)
        if (plat_hilo_crear) hilo_vita = plat_hilo_crear("scon4-aux", hilo_vita_fn, NULL, PILA_HILO, nucleos, prioridad_vita); /* T9.19 (C): + prioridad */
        vivo = hilo_vita >= 0;
#else
        vivo = pthread_create(&hilo_px, NULL, hilo_px_fn, NULL) == 0;
#endif
    }
    if (!vivo) {
        fallo = 1;
        fprintf(stderr, "SCON4_MUSYX_AUX: no se pudo crear el hilo «scon4-aux»: los auxiliares siguen en el tic\n");
    }
    if (!atexit_puesto) atexit_puesto = 1, atexit(mx_aux_hilo_parar);
}

int mx_aux_hilo_iniciar(void) {
    const char* v = getenv("SCON4_MUSYX_AUX");
    int m = 0;

#if defined(__vita__)
    /* RKO (03/12/26 20:19) — T9.12b-3 (orq): decisión del usuario: en la Vita, ENCENDIDO por defecto (−1,45 ms por frame en combate medido en el
     * aparato; lockstep LS igual), en cualquier núcleo. Sin la variable (o vacía) = «hilo»; «0» lo apaga. En Linux sigue apagado por defecto. */
    if (!v || !*v) v = "hilo";
#endif
    if (v && strcmp(v, "hilo") == 0) m = 1;
    else if (v && strcmp(v, "hilo_estres") == 0) m = 2;
    else if (v && *v && strcmp(v, "0") != 0) fprintf(stderr, "SCON4_MUSYX_AUX=«%s» no es «hilo» ni «hilo_estres»: apagado\n", v);
    mx_aux_hilo_modo = m;
    atomic_store(&estres, m == 2);
    if (m) {
        const char* td = getenv("SCON4_TIC_DIAG");
        fprintf(stderr, "SCON4_MUSYX_AUX: %s (T9.12b-2: los auxiliares de MusyX en el hilo «scon4-aux»)\n", m == 2 ? "hilo_estres" : "hilo");
        if (td && *td && strcmp(td, "0") != 0)
            fprintf(stderr, "SCON4_MUSYX_AUX: con SCON4_TIC_DIAG=%s, el diagnóstico ya no ve salHandleAuxProcessing (el tic no la llama)\n", td);
    }
    return m;
}

void mx_aux_hilo_fijar(int modo) {
    if (mx_aux_hilo_pend) mx_aux_hilo_juntar_lento();
    mx_aux_hilo_modo = modo == 1 || modo == 2 ? modo : 0;
    atomic_store(&estres, mx_aux_hilo_modo == 2);
}

void mx_aux_hilo_nucleos(unsigned mascara) { nucleos = mascara; }
/* RKO (11/12/26 11:51) — T9.19 (C): la prioridad del hilo en la Vita (0 = la de serie); en el PC no hace nada */
void mx_aux_hilo_prioridad(int prioridad) {
#if defined(__vita__)
    prioridad_vita = prioridad;
#else
    (void)prioridad;
#endif
}

void mx_aux_hilo_apuntar_con(MxAuxPlanFn plan, MxAuxEjecutarFn ejecutar) {
    Trabajo* t;
    u32 pend;

    cu.apuntadas++;
    if (!vivo && !fallo) arrancar();
    if (fallo) { /* sin hilo: en el tic, con el mismo plan */
        Trabajo s;
        s.n = plan(s.l, MX_AUX_LLAMADAS_MAX, salAuxFrame.v);
        ejecutar(s.l, s.n);
        atomic_fetch_add_explicit(&n_callbacks, s.n, memory_order_relaxed);
        return;
    }
    if (metidos_j - atomic_load(&hechos) >= COLA) mx_aux_hilo_juntar_lento(); /* llena (no pasa: la junta de cada tic) */
    t = &cola[metidos_j % COLA];
    t->n = plan(t->l, MX_AUX_LLAMADAS_MAX, salAuxFrame.v);
    t->ejecutar = ejecutar;
    if (t->n == 0) return; /* sin estudio activo con callback: nada que hacer */
    atomic_store(&metidos, ++metidos_j);
    mx_aux_hilo_pend = 1;
    pend = metidos_j - atomic_load(&hechos);
    if (pend > cu.max_pend) cu.max_pend = pend;
    if (atomic_exchange(&durmiendo, 0)) sem_dar(&s_trabajo);
}

void mx_aux_hilo_juntar_lento(void) {
    const u32 m = metidos_j;

    mx_aux_hilo_pend = 0;
    if (!vivo) return;
    cu.juntas++;
    if (atomic_load(&hechos) == m) return;
    cu.esperas++;
    {
        u32 i, giro = atomic_load_explicit(&estres, memory_order_relaxed) ? 0u : GIRO_JUEGO;
        for (i = 0; i < giro && atomic_load(&hechos) != m; i++) girar();
    }
    if (atomic_load(&hechos) == m) return;
    cu.dormidas++;
    while (atomic_load(&hechos) != m) {
        atomic_store(&esperando, 1);
        if (atomic_load(&hechos) != m) sem_esperar(&s_hecho);
        atomic_store(&esperando, 0);
    }
}

void mx_aux_hilo_parar(void) {
    if (mx_aux_hilo_pend) mx_aux_hilo_juntar_lento(); /* también con los mutantes */
    if (!vivo) {
        if (fallo && mx_aux_hilo_modo > 0) resumen();
        return;
    }
    atomic_store(&parar, 1);
    sem_dar(&s_trabajo); /* por si duerme (si no, un despertar de más: se mira otra vez) */
#if defined(__vita__)
    if (plat_hilo_esperar) (void)plat_hilo_esperar(hilo_vita, NULL, 0);
    hilo_vita = -1;
#else
    pthread_join(hilo_px, NULL);
#endif
    vivo = 0;
    resumen();
}

void mx_aux_hilo_cuentas(MxAuxHiloCuentas* c) {
    *c = cu;
    c->callbacks = atomic_load_explicit(&n_callbacks, memory_order_relaxed);
    c->hilo_vivo = (u32)vivo;
}

void mx_aux_hilo_cuentas_cero(void) {
    memset(&cu, 0, sizeof cu);
    atomic_store_explicit(&n_callbacks, 0, memory_order_relaxed);
}
