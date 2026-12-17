/* RKO (04/12/26 13:49) — T9.13b-1 (B): gxcola (contrato y orden de memoria en gxcola.h). */
#if !defined(__vita__)
#define _GNU_SOURCE /* pthread_attr_setaffinity_np, sched_getaffinity */
#endif
#include <stdlib.h>
#include <string.h>

#include "gxcola.h"

#if defined(__vita__)
#include <psp2/kernel/threadmgr.h>
/* port/src/vita/plataforma.c (scon4_vita_plat): el hilo con su registro del trampolín (docs/f9/trampolin.md). Débiles: sin ella, sin hilo */
int plat_hilo_crear(const char* nombre, int (*fn)(void*), void* arg, unsigned pila, unsigned nucleos, int prioridad) __attribute__((weak));
int plat_hilo_esperar(int h, int* estado, unsigned us) __attribute__((weak));
typedef SceUID Sem;
static int sem_crear(Sem* s, const char* nombre) { return (*s = sceKernelCreateSema(nombre, 0, 0, 1 << 20, NULL)) >= 0 ? 0 : -1; }
static void sem_esperar(Sem* s) { (void)sceKernelWaitSema(*s, 1, NULL); }
static void sem_dar(Sem* s) { (void)sceKernelSignalSema(*s, 1); }
static void sem_borrar(Sem* s) { (void)sceKernelDeleteSema(*s); }
#else
#include <errno.h>
#include <pthread.h>
#include <sched.h>
#include <semaphore.h>
#include <unistd.h>
#if defined(_WIN32)
#include <windows.h> /* RKO (11/12/26 18:26) — T10.0: GetProcessAffinityMask/SetThreadAffinityMask */
#endif
typedef sem_t Sem;
static int sem_crear(Sem* s, const char* nombre) { return (void)nombre, sem_init(s, 0, 0); }
static void sem_esperar(Sem* s) {
    while (sem_wait(s) != 0 && errno == EINTR) {
    }
}
static void sem_dar(Sem* s) { (void)sem_post(s); }
static void sem_borrar(Sem* s) { (void)sem_destroy(s); }
#endif

typedef struct Priv {
    Sem s_trabajo, s_hecho; /* «hay trabajo» (duerme el trabajador) y «hecho» (duerme el productor en juntar) */
#if defined(__vita__)
    int hilo;
#else
    pthread_t hilo;
#endif
} Priv;

#define LD(x) __atomic_load_n(&(x), __ATOMIC_SEQ_CST)
#define ST(x, v) __atomic_store_n(&(x), (v), __ATOMIC_SEQ_CST)
#define XCHG(x, v) __atomic_exchange_n(&(x), (v), __ATOMIC_SEQ_CST)

/* ---- el entorno de coma flotante (como aux_hilo.c) ---- */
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
#endif
}
static void girar(void) {
#if defined(__x86_64__) || defined(__i386__)
    __builtin_ia32_pause();
#elif defined(__arm__) || defined(__aarch64__)
    __asm__ volatile("yield");
#endif
}

static uint64_t ahora(const GxCola* c) { return c->cfg.reloj ? c->cfg.reloj() : 0; }

/* ---- el trabajador ---- */
static void bucle(GxCola* c) {
    Priv* p = (Priv*)c->priv;
    uint32_t h = LD(c->hechos), m, i;

    fp_poner(c->fp);
    for (;;) {
        m = LD(c->metidos);
        if (m == h) {
            for (i = 0; i < c->cfg.giro && m == h && !LD(c->parar); i++) girar(), m = LD(c->metidos);
            while (m == h) {
                if (LD(c->parar)) return;
                ST(c->durmiendo, 1);
                if ((m = LD(c->metidos)) == h && !LD(c->parar)) sem_esperar(&p->s_trabajo);
                ST(c->durmiendo, 0);
                m = LD(c->metidos);
            }
        }
        {
            uint64_t t0 = ahora(c), t1;
            int rc = c->cfg.trabajo(c->cfg.ud, &c->f);
            t1 = ahora(c);
            c->t_ini = t0;
            c->st.us_trabajo = (uint32_t)(t1 - t0);
            c->st.us_retraso = (uint32_t)(t0 - c->t_meter);
            ST(c->rc, rc);
        }
        ST(c->hechos, ++h);
        if (XCHG(c->esperando, 0)) sem_dar(&p->s_hecho);
    }
}
#if defined(__vita__)
static int hilo_fn(void* arg) {
    bucle((GxCola*)arg);
    return 0;
}
#else
static void* hilo_fn(void* arg) {
    bucle((GxCola*)arg);
    return NULL;
}
#if defined(_WIN32)
/* RKO (11/12/26 18:26) — T10.0: Windows no tiene cpu_set_t ni sched_getaffinity: la máscara del proceso (GetProcessAffinityMask, hasta 64 CPU:
 * un solo grupo de procesadores) y, tras crear el hilo, SetThreadAffinityMask con el HANDLE de winpthreads (pthread_gethandle). */
static int cpu_k(int k) {
    DWORD_PTR proc, sis;
    if (!GetProcessAffinityMask(GetCurrentProcess(), &proc, &sis)) return -1;
    for (int cc = 0, i = 0; cc < (int)(8 * sizeof proc); cc++)
        if (((proc >> cc) & 1u) && i++ == k) return cc;
    return -1;
}
#else
static int cpu_k(int k) { /* la K-ésima CPU permitida al proceso: -1 si no hay tantas */
    cpu_set_t s;
    /* RKO (04/12/26 14:01) — T9.13b-1 (B): la del PROCESO (el hilo inicial, tid = pid), no la del hilo que llama (el productor suele ir fijado a una) */
    if (sched_getaffinity(getpid(), sizeof s, &s) != 0) return -1;
    for (int cc = 0, i = 0; cc < CPU_SETSIZE; cc++)
        if (CPU_ISSET(cc, &s) && i++ == k) return cc;
    return -1;
}
#endif /* _WIN32 */
#endif

int gxcola_iniciar(GxCola* c, const GxColaCfg* cfg) {
    Priv* p;
    memset(c, 0, sizeof *c);
    c->cfg = *cfg;
    if (!c->cfg.giro) c->cfg.giro = 4096u;
    if (!c->cfg.pila) c->cfg.pila = 1u << 20;
    if (c->cfg.serie) return 0;
    p = (Priv*)calloc(1, sizeof *p);
    if (!p) return -1;
    c->priv = p;
    if (sem_crear(&p->s_trabajo, "scon4-gxcola-t") != 0) return gxcola_cerrar(c), -2;
    if (sem_crear(&p->s_hecho, "scon4-gxcola-h") != 0) {
        sem_borrar(&p->s_trabajo);
        return gxcola_cerrar(c), -2;
    }
    c->sems = 1;
    c->fp = fp_leer();
#if defined(__vita__)
    if (!plat_hilo_crear) return gxcola_cerrar(c), -3;
    p->hilo = plat_hilo_crear("scon4-gxcola", hilo_fn, c, c->cfg.pila, c->cfg.nucleo >= 0 ? 1u << c->cfg.nucleo : 0u, 0);
    if (p->hilo < 0) return gxcola_cerrar(c), -3;
#else
    {
        pthread_attr_t a;
        int r;
        pthread_attr_init(&a);
        pthread_attr_setstacksize(&a, c->cfg.pila);
#if defined(_WIN32)
        int k_win = -1; /* RKO (11/12/26 18:26) — T10.0: la afinidad se pone después de crear el hilo (SetThreadAffinityMask) */
        if (c->cfg.nucleo >= 0 && (k_win = cpu_k(c->cfg.nucleo)) < 0) {
            pthread_attr_destroy(&a);
            return gxcola_cerrar(c), -4;
        }
#else
        if (c->cfg.nucleo >= 0) {
            cpu_set_t s;
            int k = cpu_k(c->cfg.nucleo);
            if (k < 0) {
                pthread_attr_destroy(&a);
                return gxcola_cerrar(c), -4;
            }
            CPU_ZERO(&s);
            CPU_SET(k, &s);
            pthread_attr_setaffinity_np(&a, sizeof s, &s);
        }
#endif
        r = pthread_create(&p->hilo, &a, hilo_fn, c);
        pthread_attr_destroy(&a);
        if (r != 0) return gxcola_cerrar(c), -3;
#if defined(_WIN32)
        if (k_win >= 0) SetThreadAffinityMask(pthread_gethandle(p->hilo), (DWORD_PTR)1 << k_win);
#endif
    }
#endif
    c->vivo = 1;
    return 0;
}

int gxcola_pendiente(const GxCola* c) { return c->metidos_p != __atomic_load_n(&c->hechos, __ATOMIC_SEQ_CST); }

/* RKO (06/12/26 10:52) — T9.13c (A): contrato (1), la barrera de reserva (gxcola.h): junta solo si hay un frame metido sin juntar */
int gxcola_reserva(GxCola* c) {
    /* RKO (06/12/26 12:23) — T9.13c (R): «pendiente» es «el trabajador no ha acabado», no «sin juntar»: si ya acabó, juntar vuelve en el acto con SU rc
     * (un −100 de un frame sin dibujo no se pierde); la barrera es la misma (la carga seq_cst de «hechos» de gxcola_juntar) */
    if (gxcola_pendiente(c)) c->st.reservas++;
    return gxcola_juntar(c);
}

int gxcola_juntar(GxCola* c) {
    Priv* p = (Priv*)c->priv;
    uint64_t t0;
    uint32_t i;
    if (c->cfg.serie || !c->vivo) return c->st.us_espera = 0, c->rc;
    if (LD(c->hechos) == c->metidos_p) return c->st.us_espera = 0, LD(c->rc);
    t0 = ahora(c);
    c->st.esperas++;
    for (i = 0; i < c->cfg.giro && LD(c->hechos) != c->metidos_p; i++) girar();
    while (LD(c->hechos) != c->metidos_p) {
        ST(c->esperando, 1);
        if (LD(c->hechos) != c->metidos_p) {
            c->st.dormidas++;
            sem_esperar(&p->s_hecho);
        }
        ST(c->esperando, 0);
    }
    c->st.us_espera = (uint32_t)(ahora(c) - t0);
    return LD(c->rc);
}

int gxcola_meter(GxCola* c, const GxColaFrame* f) {
    Priv* p = (Priv*)c->priv;
    uint64_t t0 = ahora(c);
    c->st.frames++;
    if (c->cfg.serie || !c->vivo) { /* serie: el trabajo en el acto, el mismo camino */
        uint64_t t1;
        c->f = *f;
        c->rc = c->cfg.trabajo(c->cfg.ud, &c->f);
        t1 = ahora(c);
        c->st.us_trabajo = (uint32_t)(t1 - t0), c->st.us_retraso = 0, c->st.us_meter = (uint32_t)(t1 - t0);
        return 0;
    }
    if (gxcola_pendiente(c)) c->st.juntas_implicitas++, (void)gxcola_juntar(c); /* cola de UNO */
    c->f = *f;
    c->t_meter = ahora(c);
    ST(c->metidos, ++c->metidos_p);
    if (XCHG(c->durmiendo, 0)) c->st.despertares++, sem_dar(&p->s_trabajo);
    c->st.us_meter = (uint32_t)(ahora(c) - t0);
    return 0;
}

void gxcola_cerrar(GxCola* c) {
    Priv* p = (Priv*)c->priv;
    if (c->vivo) {
        (void)gxcola_juntar(c);
        ST(c->parar, 1);
        sem_dar(&p->s_trabajo); /* por si duerme */
#if defined(__vita__)
        if (plat_hilo_esperar) (void)plat_hilo_esperar(p->hilo, NULL, 0);
#else
        pthread_join(p->hilo, NULL);
#endif
        c->vivo = 0;
    }
    if (p && c->sems) sem_borrar(&p->s_trabajo), sem_borrar(&p->s_hecho), c->sems = 0;
    free(p);
    c->priv = NULL;
}
