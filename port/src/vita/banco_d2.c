/* RKO (03/12/26 18:59) — T9.12b-3 (A): D2 en el banco (ADR 008, T9.12b-3: la PUERTA del plan B, «si la instrumentación de stores cuesta > 1,5 ms por frame
 * (p50, 1v1), se aparca»). Solo se compila con SCON4_D2=ON (port/src/vita/CMakeLists.txt): el banco «SCON4 banco d2» (TITLEID SCON40004, el preset
 * vita con -DSCON4_D2=ON: -O3 Thumb como el o3t), con el juego y el SO del port instrumentados (port/CMakeLists.txt, port/src/d2_marca.{h,c}).
 * Los pases son los de siempre (P/PS con zonas: «sg4_vscom SG4JDA 2996 PS o1=1 o2=1 o4=1 o7=1»); la opción del pase
 *   d2=1  (por defecto) la marca encendida: cada store a MEM1 marca su bloque de 64 B (lo de producción)
 *   d2=0  la marca apagada EN CALIENTE: la llamada se hace igual y vuelve tras la comparación (d2_lim = 0); pase(d2=1) − pase(d2=0) = lo que
 *         cuesta marcar; pase(d2=0) − o3t = lo que cuesta la llamada
 * En el gancho de frame (fuera de la medida, como todo banco_frame): el barrido del mapa (cuenta los bloques marcados y lo deja a cero), que en
 * producción haría quien copia; se cronometra aparte. Salida: <base>.d2.tsv (frame, escena, bloques marcados, µs del barrido, llamadas) y una
 * sección «D2» en el resumen: bloques marcados por frame y µs del barrido (p50/p90/p99/máx por escena). Las llamadas por frame solo se cuentan en
 * el PC (en la Vita contarlas encarecería cada llamada: la cifra sale de scon4-core con SCON4_D2_COB, d2_marca.c). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../d2_marca.h"
#include "banco_ext.h"
#include "plataforma.h"

typedef struct {
    uint32_t frame, bloques, us;
    int32_t escena;
    uint32_t llamadas; /* solo PC */
} D2Fila;

static int activo, marca;
static D2Fila* filas;
static size_t nfilas, capfilas;
static uint64_t ll_ant;
static char ruta_tsv[600];

void d2_preparar(const char* arg, const char* base, void (*pant)(const char* fmt, ...)) {
    const char* s = arg ? strstr(arg, "d2=") : NULL;
    marca = s ? atoi(s + 3) != 0 : 1;
    d2_encender(marca);
    (void)d2_barrer(); /* lo que se marcó antes de este pase (autopruebas, arranque del banco) fuera */
    free(filas);
    filas = NULL, nfilas = capfilas = 0;
    ll_ant = d2_llamadas;
    snprintf(ruta_tsv, sizeof ruta_tsv, "%s.d2.tsv", base);
    remove(ruta_tsv); /* Vita3K no trunca con fopen(«w») */
    activo = 1;
    pant("D2: instrumentación de stores, marca %s (d2=%d; mapa de %u bloques de 64 B)\n", marca ? "ENCENDIDA" : "APAGADA (solo la llamada)", marca,
         (unsigned)D2_BLOQUES);
    fprintf(stderr, "scon4-banco: D2: marca %s (d2=%d), mapa en %p (%u bloques), MEM1 en %p\n", marca ? "encendida" : "apagada", marca,
            (void*)d2_e.mapa, (unsigned)D2_BLOQUES, (void*)d2_e.base);
}

void d2_frame(uint32_t frame, int32_t escena) {
    if (!activo) return;
    uint64_t t0 = plat_us();
    uint32_t b = d2_barrer();
    uint32_t us = (uint32_t)(plat_us() - t0);
    uint64_t ll = d2_llamadas;
    if (nfilas == capfilas) {
        size_t c = capfilas ? capfilas * 2 : 8192;
        D2Fila* x = realloc(filas, c * sizeof *x);
        if (!x) return;
        filas = x, capfilas = c;
    }
    filas[nfilas++] = (D2Fila){frame, b, us, escena, (uint32_t)(ll - ll_ant)};
    ll_ant = ll;
}

static int cmp_u32(const void* a, const void* b) {
    uint32_t x = *(const uint32_t*)a, y = *(const uint32_t*)b;
    return (x > y) - (x < y);
}
static uint32_t pct(const uint32_t* v, size_t n, double p) {
    size_t i = (size_t)(p * (double)(n - 1) + 0.5);
    return n ? v[i < n ? i : n - 1] : 0;
}

/* una fila del resumen: escena (-999 = todas), n, y p50/p90/p99/máx de la columna k (0 bloques, 1 µs, 2 llamadas) */
static void fila(FILE* f, void (*pant)(const char* fmt, ...), int32_t escena, int k, uint32_t* v) {
    size_t n = 0;
    uint64_t s = 0;
    for (size_t i = 0; i < nfilas; i++) {
        if (escena != -999 && filas[i].escena != escena) continue;
        if (nfilas > 1 && i == 0) continue; /* la 1.ª fila trae lo del arranque del juego */
        uint32_t x = k == 0 ? filas[i].bloques : k == 1 ? filas[i].us : filas[i].llamadas;
        v[n++] = x, s += x;
    }
    if (!n) return;
    qsort(v, n, sizeof *v, cmp_u32);
    char txt[200];
    snprintf(txt, sizeof txt, "%6d %6lu %10.1f %9lu %9lu %9lu %9lu\n", (int)escena, (unsigned long)n, (double)s / (double)n,
             (unsigned long)pct(v, n, .50), (unsigned long)pct(v, n, .90), (unsigned long)pct(v, n, .99), (unsigned long)v[n - 1]);
    if (f) fputs(txt, f);
    pant("%s", txt);
}

void d2_resumen(FILE* f, void (*pant)(const char* fmt, ...)) {
    if (!activo) return;
    activo = 0;
    FILE* t = fopen(ruta_tsv, "w");
    if (t) {
        fprintf(t, "# RKO — scon4-banco (T9.12b-3, A) D2 por frame lógico: marca %s (d2=%d)\nframe\tescena\tbloques\tbarrido_us\tllamadas\n",
                marca ? "encendida" : "apagada", marca);
        for (size_t i = 0; i < nfilas; i++)
            fprintf(t, "%lu\t%d\t%lu\t%lu\t%lu\n", (unsigned long)filas[i].frame, (int)filas[i].escena, (unsigned long)filas[i].bloques,
                    (unsigned long)filas[i].us, (unsigned long)filas[i].llamadas);
        fclose(t);
    }
    uint32_t* v = malloc((nfilas + 1) * sizeof *v);
    if (!v) return;
    int32_t vistas[64];
    int nv = 0;
    for (size_t i = 0; i < nfilas; i++) {
        int k;
        for (k = 0; k < nv && vistas[k] != filas[i].escena; k++) {}
        if (k == nv && nv < 64) vistas[nv++] = filas[i].escena;
    }
    static const char* const tit[3] = {"bloques de 64 B marcados por frame lógico (lo que copiaría V1)",
                                       "µs del barrido del mapa por frame (fuera de la medida; en producción, quien copia)",
                                       "llamadas a __asan_* por frame (solo en el PC)"};
    char txt[300];
    snprintf(txt, sizeof txt, "D2 (instrumentación de stores, T9.12b-3): marca %s (d2=%d); %lu frames; lo que cuesta = el tiempo de arriba frente "
             "al mismo pase en o3t (SCON40001) y en d2=0\n", marca ? "ENCENDIDA" : "APAGADA", marca, (unsigned long)nfilas);
    if (f) fputs(txt, f);
    pant("%s", txt);
    for (int k = 0; k < 3; k++) {
        if (k == 2 && d2_llamadas == 0) {
            const char* m = "llamadas por frame: no se cuentan en la Vita (encarecería cada llamada; la cifra, del PC)\n";
            if (f) fputs(m, f);
            pant("%s", m);
            break;
        }
        snprintf(txt, sizeof txt, "%s\nescena      n      media       p50       p90       p99       máx\n", tit[k]);
        if (f) fputs(txt, f);
        pant("%s", txt);
        for (int e = 0; e < nv; e++) fila(f, pant, vistas[e], k, v);
        fila(f, pant, -999, k, v);
    }
    free(v);
}
