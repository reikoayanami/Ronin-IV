/* RKO (04/12/26 14:03) — T9.13b-1 (B): prueba sintética de gxcola (port/src/gfx/gxcola.h), sin datos del juego (ctest «gxcola»). Un trabajo que
 * depende del ORDEN (estado que acumula), de la FIFO del frame y de una «RAM» que el productor solo cambia DESPUÉS de juntar: la salida por
 * frame con hilo tiene que ser la de serie, bit a bit. Además: la barrera (al volver de juntar el frame está hecho), el rc del trabajo, la
 * cola de UNO (meter sin juntar junta antes), cerrar con un frame pendiente, giro = 1 (fuerza las esperas dormidas: semáforos), núcleo -1 y
 * 0, el entorno de coma flotante del productor en el trabajador (x86: MXCSR con FTZ/DAZ) y estrés con retrasos al azar en los dos lados. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "gxcola.h"

#define NF 6000u
#define TAM 512u

typedef struct {
    uint8_t ram[TAM];
    uint64_t estado;
    uint64_t sal[NF];
    uint8_t hecho[NF];
    uint32_t retraso; /* vueltas de espera activa dentro del trabajo (al azar) */
    uint32_t sem;
    unsigned fp_mal;
    unsigned long long fp_quiero;
} Job;

static uint64_t fnv(uint64_t h, const uint8_t* p, uint32_t n) {
    for (uint32_t i = 0; i < n; i++) h = (h ^ p[i]) * 0x100000001b3ull;
    return h;
}
static uint32_t azar(uint32_t* s) {
    *s ^= *s << 13, *s ^= *s >> 17, *s ^= *s << 5;
    return *s;
}
static void girar_n(uint32_t n) { /* espera activa sin memoria compartida (TSan) */
    for (uint32_t i = 0; i < n; i++) __asm__ volatile("");
}
static unsigned long long fp_de_aqui(void) {
#if defined(__x86_64__) || defined(__i386__)
    return __builtin_ia32_stmxcsr();
#else
    return 0;
#endif
}

static int trabajo(void* ud, const GxColaFrame* f) {
    Job* j = (Job*)ud;
    girar_n(j->retraso ? azar(&j->sem) % j->retraso : 0);
    j->estado = fnv(j->estado * 31u + f->n, f->fifo, f->len);
    j->estado = fnv(j->estado, j->ram, TAM);
    if (f->n < NF) j->sal[f->n] = j->estado, j->hecho[f->n] = 1;
    if (fp_de_aqui() != j->fp_quiero) j->fp_mal++;
    return f->n % 7u == 3u ? 5 : 0;
}

static int fallos;
#define MAL(...) (fprintf(stderr, "test_gxcola: " __VA_ARGS__), fallos++)

/* una pasada: nf frames; serie o hilo; giro; retrasos; devuelve la salida en j->sal */
static void pasada(Job* j, uint32_t nf, int serie, int nucleo, uint32_t giro, uint32_t ret_prod, uint32_t ret_trab, uint32_t semilla, int sin_juntar) {
    GxCola c;
    GxColaCfg cfg;
    uint8_t fifo[2][256];
    uint32_t s = semilla, sp = semilla ^ 0x9E3779B9u;
    memset(j->ram, 0, TAM), memset(j->sal, 0, sizeof j->sal), memset(j->hecho, 0, sizeof j->hecho);
    j->estado = 1, j->retraso = ret_trab, j->sem = semilla * 7u + 1u, j->fp_mal = 0, j->fp_quiero = fp_de_aqui();
    memset(&cfg, 0, sizeof cfg);
    cfg.trabajo = trabajo, cfg.ud = j, cfg.nucleo = nucleo, cfg.giro = giro, cfg.serie = serie, cfg.pila = 1u << 16;
    if (gxcola_iniciar(&c, &cfg) != 0) {
        MAL("gxcola_iniciar (serie %d, núcleo %d)\n", serie, nucleo);
        return;
    }
    for (uint32_t f = 0; f < nf; f++) {
        GxColaFrame fr;
        uint8_t* q = fifo[f & 1]; /* doble búfer: la del frame anterior puede seguir en el trabajador si no se junta */
        uint32_t len = 1 + azar(&s) % 256u;
        int rc;
        for (uint32_t i = 0; i < len; i++) q[i] = (uint8_t)azar(&s);
        fr.n = f, fr.fifo = q, fr.len = len, fr.extra = NULL;
        gxcola_meter(&c, &fr);
        if (sin_juntar) continue; /* la cola de UNO: el siguiente meter junta (la RAM no cambia en esta prueba) */
        girar_n(ret_prod ? azar(&sp) % ret_prod : 0);
        rc = gxcola_juntar(&c);
        if (!j->hecho[f]) MAL("frame %u: juntar volvió sin el trabajo hecho\n", f);
        if (rc != (f % 7u == 3u ? 5 : 0)) MAL("frame %u: rc %d\n", f, rc);
        if (gxcola_pendiente(&c)) MAL("frame %u: pendiente tras juntar\n", f);
        /* tras la barrera, el productor ya puede escribir la RAM que lee el trabajo */
        for (uint32_t i = 0; i < 8; i++) j->ram[azar(&s) % TAM] = (uint8_t)azar(&s);
    }
    /* las implícitas solo cuentan si el trabajador no había acabado: ≤ nf - 1 (el orden y la salida los mira main) */
    if (sin_juntar && !serie && c.st.juntas_implicitas > nf - 1) MAL("cola de uno: %llu juntas implícitas (máximo %u)\n",
                                                                    (unsigned long long)c.st.juntas_implicitas, nf - 1);
    gxcola_cerrar(&c); /* con el último pendiente si sin_juntar */
    if (j->fp_mal) MAL("%u frames con el entorno de coma flotante distinto en el trabajador\n", j->fp_mal);
    for (uint32_t f = 0; f < nf; f++)
        if (!j->hecho[f]) {
            MAL("frame %u sin hacer tras cerrar\n", f);
            break;
        }
}

int main(void) {
    static Job ref, j;
    static uint64_t sal_ref[NF];
    struct {
        int nucleo;
        uint32_t giro, rp, rt, nf;
        int sin_juntar;
    } C[] = {{-1, 0, 0, 0, NF, 0},     {0, 0, 0, 0, NF, 0},     {-1, 1, 0, 0, NF, 0},    {-1, 1, 3000, 0, 2000, 0},
             {-1, 1, 0, 3000, 2000, 0}, {-1, 64, 2000, 2000, 2000, 0}, {-1, 0, 0, 0, NF, 1}, {-1, 1, 0, 500, 2000, 1}};
#if defined(__x86_64__) || defined(__i386__)
    unsigned mx = __builtin_ia32_stmxcsr();
    __builtin_ia32_ldmxcsr(mx | 0x8040u); /* FTZ + DAZ: el trabajador tiene que heredarlo */
#endif
    for (unsigned k = 0; k < sizeof C / sizeof C[0]; k++) {
        uint32_t semilla = 12345u + k;
        pasada(&ref, C[k].nf, 1, -1, 0, 0, 0, semilla, C[k].sin_juntar);
        memcpy(sal_ref, ref.sal, sizeof sal_ref);
        pasada(&j, C[k].nf, 0, C[k].nucleo, C[k].giro, C[k].rp, C[k].rt, semilla, C[k].sin_juntar);
        for (uint32_t f = 0; f < C[k].nf; f++)
            if (j.sal[f] != sal_ref[f]) {
                MAL("caso %u: frame %u DISTINTO de serie\n", k, f);
                break;
            }
    }
    { /* cerrar sin haber metido nada, e iniciar/cerrar seguidos */
        GxCola c;
        GxColaCfg cfg;
        memset(&cfg, 0, sizeof cfg);
        cfg.trabajo = trabajo, cfg.ud = &j, cfg.nucleo = -1;
        for (int i = 0; i < 50; i++) {
            if (gxcola_iniciar(&c, &cfg) != 0) { MAL("iniciar %d\n", i); break; }
            if (gxcola_juntar(&c) != 0) MAL("juntar sin nada\n");
            gxcola_cerrar(&c);
        }
    }
    if (fallos) {
        fprintf(stderr, "test_gxcola: %d FALLOS\n", fallos);
        return 1;
    }
    printf("test_gxcola: OK (%u casos, cola = serie frame a frame)\n", (unsigned)(sizeof C / sizeof C[0]));
    return 0;
}
