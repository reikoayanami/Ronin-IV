/* RKO (03/12/26 18:56) — T9.12b-3 (A): D2, las __asan_*_noabort de la instrumentación de stores (contrato y opciones de gcc en d2_marca.h). Solo se
 * compila con SCON4_D2=ON (port/CMakeLists.txt), en scon4_guest y SIN instrumentar. Lo más barato posible: una resta, una comparación sin signo
 * y un strb (dos en los stores de 2-16 bytes, por si cruzan el borde de un bloque). Sin informes, sin sombra.
 * En el PC, además: la cuenta de llamadas (d2_llamadas) y la cobertura (SCON4_D2_COB, abajo). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "guest/gmem.h"
#include "d2_marca.h"

D2Estado d2_e; /* lim = 0 hasta d2_encender: nada se marca antes de saber dónde está la RAM */
uint64_t d2_llamadas;

#if defined(__vita__)
#define D2_CUENTA() ((void)0)
#else
#define D2_CUENTA() (d2_llamadas++)
#endif

#define D2_UNO(p)                                                                                                                            \
    do {                                                                                                                                     \
        uintptr_t o_ = (uintptr_t)(p) - d2_e.base;                                                                                           \
        D2_CUENTA();                                                                                                                         \
        if (o_ < d2_e.lim) d2_e.mapa[o_ >> D2_BLOQUE_LOG] = 1;                                                                               \
    } while (0)
#define D2_N(p, n)                                                                                                                           \
    do {                                                                                                                                     \
        uintptr_t o_ = (uintptr_t)(p) - d2_e.base;                                                                                           \
        D2_CUENTA();                                                                                                                         \
        if (o_ < d2_e.lim) {                                                                                                                 \
            d2_e.mapa[o_ >> D2_BLOQUE_LOG] = 1;                                                                                              \
            d2_e.mapa[(o_ + (n)-1) >> D2_BLOQUE_LOG] = 1;                                                                                    \
        }                                                                                                                                    \
    } while (0)

/* un rango cualquiera (storeN y las mem*): todos sus bloques dentro de MEM1 */
static void d2_rango(const void* p, size_t n) {
    uintptr_t o = (uintptr_t)p - d2_e.base, u;
    if (o >= d2_e.lim || n == 0) return;
    u = n > D2_MEM1 - o ? D2_MEM1 - 1 : o + n - 1;
    memset(&d2_e.mapa[o >> D2_BLOQUE_LOG], 1, (u >> D2_BLOQUE_LOG) - (o >> D2_BLOQUE_LOG) + 1);
}

void __asan_store1_noabort(void* p);
void __asan_store2_noabort(void* p);
void __asan_store4_noabort(void* p);
void __asan_store8_noabort(void* p);
void __asan_store16_noabort(void* p);
void __asan_storeN_noabort(void* p, size_t n);
void* __asan_memcpy(void* d, const void* s, size_t n);
void* __asan_memmove(void* d, const void* s, size_t n);
void* __asan_memset(void* d, int c, size_t n);
void __asan_handle_no_return(void);
void __asan_register_globals(void* g, size_t n);
void __asan_unregister_globals(void* g, size_t n);

void __asan_store1_noabort(void* p) { D2_UNO(p); }
void __asan_store2_noabort(void* p) { D2_N(p, 2); }
void __asan_store4_noabort(void* p) { D2_N(p, 4); }
void __asan_store8_noabort(void* p) { D2_N(p, 8); }
void __asan_store16_noabort(void* p) { D2_N(p, 16); }
void __asan_storeN_noabort(void* p, size_t n) {
    D2_CUENTA();
    d2_rango(p, n);
}
void* __asan_memcpy(void* d, const void* s, size_t n) {
    D2_CUENTA();
    d2_rango(d, n);
    return memcpy(d, s, n);
}
void* __asan_memmove(void* d, const void* s, size_t n) {
    D2_CUENTA();
    d2_rango(d, n);
    return memmove(d, s, n);
}
void* __asan_memset(void* d, int c, size_t n) {
    D2_CUENTA();
    d2_rango(d, n);
    return memset(d, c, n);
}

/* antes de cada llamada noreturn (abort, longjmp…): en ASan limpia la sombra de la pila; aquí no hay sombra */
void __asan_handle_no_return(void) {}
/* asan-globals=1 (sin él, gcc NO instrumenta los stores a una variable global con nombre: todas las del DOL, «lbl_X.v = …»): los constructores
 * registran los globales del host definidos en las unidades instrumentadas (con su zona roja de relleno); aquí no hay sombra que poner */
void __asan_register_globals(void* g, size_t n) { (void)g, (void)n; }
void __asan_unregister_globals(void* g, size_t n) { (void)g, (void)n; }

void d2_encender(int on) {
    d2_e.base = (uintptr_t)GMEM_HOST_BASE;
    d2_e.lim = on ? D2_MEM1 : 0;
}

uint32_t d2_barrer(void) {
    /* de 4 en 4 bytes (el mapa son ceros y unos: la suma de los 4 bytes = el byte alto del producto por 0x01010101) */
    uint32_t* w = (uint32_t*)(void*)d2_e.mapa;
    uint32_t n = 0;
    for (size_t i = 0; i < sizeof d2_e.mapa / 4; i++)
        if (w[i]) n += (w[i] * 0x01010101u) >> 24, w[i] = 0;
    return n;
}

__attribute__((constructor)) static void d2_arranque(void) { d2_encender(1); }

#if !defined(__vita__)
#include <stdarg.h>
#include <sys/types.h>
#include <unistd.h>
/* ------------------------------------------------------------------------------------------------------- la cobertura (solo PC) --
 * SCON4_D2_COB=<fichero.tsv>: una fila por frame lógico (en el gancho del mando) con lo que cambió en MEM1 desde el anterior:
 *   frame llamadas marcados cambiados sin_marca marcados_sin_cambio  y sin_marca por quién: ? memcpy memmove memset pread fread read
 * «?» = ningún envoltorio vio una escritura en ese bloque (asm, código sin instrumentar que escribe con stores propios o mem* en línea…).
 * Los envoltorios (-Wl,--wrap=…, port/CMakeLists.txt, solo en el PC con SCON4_D2) apuntan en d2_cat el último escritor de cada bloque; solo
 * miran (las mem* instrumentadas también pasan por ellos, pero esos bloques ya van marcados). Al salir, totales y los 40 bloques más veces
 * sin marca (dirección de consola, veces, quién) al final del fichero y en stderr. Solo lee la RAM de consola. */
enum { C_NADIE, C_MEMCPY, C_MEMMOVE, C_MEMSET, C_PREAD, C_FREAD, C_READ, C_STR, C_PRINTF, C_QSORT, C_N };
static const char* const c_nombre[C_N] = {"?", "memcpy", "memmove", "memset", "pread", "fread", "read", "str", "printf", "qsort"};
static struct {
    FILE* f;
    unsigned char* copia;  /* MEM1 del frame anterior */
    unsigned char* cat;    /* el último envoltorio que escribió en cada bloque desde el último frame (C_*) */
    uint32_t* sin;         /* veces que cada bloque salió cambiado sin marca */
    unsigned char* sincat; /* quién, la última vez */
    uint32_t* sin_f0;      /* la primera vez (frame) */
    uint32_t* msc;         /* veces que cada bloque salió marcado sin cambio (lo que copiaría V1 de más) */
    uint64_t frames, ll_ant, t_cambiados, t_sin, t_marcados, t_marc_sin_cambio, t_cat[C_N], t_llamadas, t_msc_cat[C_N];
    uint32_t frame;
    int lista;
} cob;

extern void (*gos_visor_frame)(void) __attribute__((weak)); /* os/pad.c (en scon4_os; las pruebas que no lo enlazan no tienen cobertura) */

static void cob_apuntar(const void* p, size_t n, int c) {
    uintptr_t o = (uintptr_t)p - (uintptr_t)GMEM_HOST_BASE, u;
    if (!cob.cat || o >= D2_MEM1 || n == 0) return;
    u = n > D2_MEM1 - o ? D2_MEM1 - 1 : o + n - 1;
    memset(&cob.cat[o >> D2_BLOQUE_LOG], c, (u >> D2_BLOQUE_LOG) - (o >> D2_BLOQUE_LOG) + 1);
}

void* __real_memcpy(void* d, const void* s, size_t n);
void* __real_memmove(void* d, const void* s, size_t n);
void* __real_memset(void* d, int c, size_t n);
ssize_t __real_pread(int fd, void* b, size_t n, off_t off);
size_t __real_fread(void* b, size_t t, size_t n, FILE* f);
ssize_t __real_read(int fd, void* b, size_t n);
void* __wrap_memcpy(void* d, const void* s, size_t n);
void* __wrap_memmove(void* d, const void* s, size_t n);
void* __wrap_memset(void* d, int c, size_t n);
ssize_t __wrap_pread(int fd, void* b, size_t n, off_t off);
size_t __wrap_fread(void* b, size_t t, size_t n, FILE* f);
ssize_t __wrap_read(int fd, void* b, size_t n);
void* __wrap_memcpy(void* d, const void* s, size_t n) { return cob_apuntar(d, n, C_MEMCPY), __real_memcpy(d, s, n); }
void* __wrap_memmove(void* d, const void* s, size_t n) { return cob_apuntar(d, n, C_MEMMOVE), __real_memmove(d, s, n); }
void* __wrap_memset(void* d, int c, size_t n) { return cob_apuntar(d, n, C_MEMSET), __real_memset(d, c, n); }
ssize_t __wrap_pread(int fd, void* b, size_t n, off_t off) { return cob_apuntar(b, n, C_PREAD), __real_pread(fd, b, n, off); }
size_t __wrap_fread(void* b, size_t t, size_t n, FILE* f) { return cob_apuntar(b, t * n, C_FREAD), __real_fread(b, t, n, f); }
ssize_t __wrap_read(int fd, void* b, size_t n) { return cob_apuntar(b, n, C_READ), __real_read(fd, b, n); }
/* las de cadenas (str = strcpy/strncpy/strcat/stpcpy; printf = snprintf/vsnprintf) y qsort (ordena en su sitio) */
char* __real_strcpy(char* d, const char* s);
char* __real_strncpy(char* d, const char* s, size_t n);
char* __real_strcat(char* d, const char* s);
char* __real_stpcpy(char* d, const char* s);
int __real_vsnprintf(char* d, size_t n, const char* fmt, va_list ap);
void __real_qsort(void* b, size_t n, size_t t, int (*c)(const void*, const void*));
char* __wrap_strcpy(char* d, const char* s);
char* __wrap_strncpy(char* d, const char* s, size_t n);
char* __wrap_strcat(char* d, const char* s);
char* __wrap_stpcpy(char* d, const char* s);
int __wrap_vsnprintf(char* d, size_t n, const char* fmt, va_list ap);
int __wrap_snprintf(char* d, size_t n, const char* fmt, ...);
void __wrap_qsort(void* b, size_t n, size_t t, int (*c)(const void*, const void*));
char* __wrap_strcpy(char* d, const char* s) { return cob_apuntar(d, strlen(s) + 1, C_STR), __real_strcpy(d, s); }
char* __wrap_strncpy(char* d, const char* s, size_t n) { return cob_apuntar(d, n, C_STR), __real_strncpy(d, s, n); }
char* __wrap_strcat(char* d, const char* s) { return cob_apuntar(d, strlen(d) + strlen(s) + 1, C_STR), __real_strcat(d, s); }
char* __wrap_stpcpy(char* d, const char* s) { return cob_apuntar(d, strlen(s) + 1, C_STR), __real_stpcpy(d, s); }
int __wrap_vsnprintf(char* d, size_t n, const char* fmt, va_list ap) { return cob_apuntar(d, n, C_PRINTF), __real_vsnprintf(d, n, fmt, ap); }
int __wrap_snprintf(char* d, size_t n, const char* fmt, ...) {
    va_list ap;
    int r;
    va_start(ap, fmt);
    r = __wrap_vsnprintf(d, n, fmt, ap);
    va_end(ap);
    return r;
}
void __wrap_qsort(void* b, size_t n, size_t t, int (*c)(const void*, const void*)) { cob_apuntar(b, n * t, C_QSORT), __real_qsort(b, n, t, c); }

static void cob_frame(void) {
    const unsigned char* ram = GMEM_HOST_BASE;
    uint64_t ll = d2_llamadas - cob.ll_ant;
    uint32_t marcados = 0, cambiados = 0, sin = 0, marc_sc = 0, porcat[C_N] = {0};

    cob.ll_ant = d2_llamadas;
    if (!cob.frames++) { /* el primer gancho: solo la copia de partida (lo del arranque no cuenta) */
        __real_memcpy(cob.copia, ram, D2_MEM1);
        __real_memset(d2_e.mapa, 0, sizeof d2_e.mapa);
        __real_memset(cob.cat, 0, D2_BLOQUES);
        return;
    }
    for (uint32_t b = 0; b < D2_BLOQUES; b++) {
        const uint64_t* x = (const uint64_t*)(const void*)(ram + ((size_t)b << D2_BLOQUE_LOG));
        uint64_t* y = (uint64_t*)(void*)(cob.copia + ((size_t)b << D2_BLOQUE_LOG));
        uint64_t d = 0;
        for (int k = 0; k < 8; k++) d |= x[k] ^ y[k];
        int m = d2_e.mapa[b] != 0;
        marcados += (uint32_t)m;
        if (d) {
            cambiados++;
            if (!m) {
                int c = cob.cat[b];
                sin++, porcat[c]++;
                if (!cob.sin[b]++) cob.sin_f0[b] = cob.frame;
                cob.sincat[b] = (unsigned char)c;
            }
            for (int k = 0; k < 8; k++) y[k] = x[k];
        } else if (m) {
            marc_sc++;
            cob.t_msc_cat[cob.cat[b]]++;
            cob.msc[b]++; /* marcado sin cambio: por una mem* (su envoltorio lo vio) o por stores sueltos («?») */
        }
    }
    __real_memset(d2_e.mapa, 0, sizeof d2_e.mapa);
    __real_memset(cob.cat, 0, D2_BLOQUES);
    fprintf(cob.f, "%u\t%llu\t%u\t%u\t%u\t%u", cob.frame, (unsigned long long)ll, marcados, cambiados, sin, marc_sc);
    for (int c = 0; c < C_N; c++) fprintf(cob.f, "\t%u", porcat[c]), cob.t_cat[c] += porcat[c];
    fputc('\n', cob.f);
    cob.t_cambiados += cambiados, cob.t_sin += sin, cob.t_marcados += marcados, cob.t_marc_sin_cambio += marc_sc, cob.t_llamadas += ll;
    cob.frame++;
}

static int cmp_bloque(const void* a, const void* b) {
    uint32_t x = cob.sin[*(const uint32_t*)a], y = cob.sin[*(const uint32_t*)b];
    return x < y ? 1 : x > y ? -1 : (*(const uint32_t*)a > *(const uint32_t*)b) - (*(const uint32_t*)a < *(const uint32_t*)b);
}

static void cob_salida(void) {
    FILE* o[2] = {cob.f, stderr};
    uint64_t n = cob.frames > 1 ? cob.frames - 1 : 1;
    uint32_t* idx = malloc(sizeof(uint32_t) * D2_BLOQUES);
    uint32_t nb = 0;
    if (idx)
        for (uint32_t b = 0; b < D2_BLOQUES; b++)
            if (cob.sin[b]) idx[nb++] = b;
    if (idx) qsort(idx, nb, sizeof *idx, cmp_bloque);
    for (int k = 0; k < 2; k++) {
        FILE* f = o[k];
        fprintf(f, "# D2 cobertura: %llu frames comparados; por frame (media): llamadas %.0f, marcados %.1f, cambiados %.1f, cambiados SIN marca %.2f "
                   "(%.3f %%), marcados sin cambio %.1f\n", (unsigned long long)(cob.frames ? cob.frames - 1 : 0), (double)cob.t_llamadas / (double)n,
                (double)cob.t_marcados / (double)n, (double)cob.t_cambiados / (double)n, (double)cob.t_sin / (double)n,
                cob.t_cambiados ? 100.0 * (double)cob.t_sin / (double)cob.t_cambiados : 0.0, (double)cob.t_marc_sin_cambio / (double)n);
        fprintf(f, "# D2 sin marca por quién (bloques·frame en total):");
        for (int c = 0; c < C_N; c++) fprintf(f, " %s %llu", c_nombre[c], (unsigned long long)cob.t_cat[c]);
        fprintf(f, "\n# D2 marcados SIN cambio por quién (bloques·frame; «?» = stores sueltos, el resto = __asan_mem* de esa función):");
        for (int c = 0; c < C_N; c++) fprintf(f, " %s %llu", c_nombre[c], (unsigned long long)cob.t_msc_cat[c]);
        fprintf(f, "\n# D2 bloques distintos alguna vez sin marca: %u; los 40 que más (dirección de consola, veces, quién la última vez, primer frame):\n", nb);
        for (uint32_t i = 0; i < nb && i < 40; i++)
            fprintf(f, "#   0x%08x\t%u\t%s\t%u\n", 0x80000000u + (idx[i] << D2_BLOQUE_LOG), cob.sin[idx[i]], c_nombre[cob.sincat[idx[i]]],
                    cob.sin_f0[idx[i]]);
        fprintf(f, "# D2 los «?» (sin marca y sin envoltorio la última vez; hasta 40):\n");
        for (uint32_t i = 0, k2 = 0; i < nb && k2 < 40; i++)
            if (cob.sincat[idx[i]] == C_NADIE)
                k2++, fprintf(f, "#   0x%08x\t%u\t?\t%u\n", 0x80000000u + (idx[i] << D2_BLOQUE_LOG), cob.sin[idx[i]], cob.sin_f0[idx[i]]);
        /* los marcados sin cambio por zona de 64 KiB (las 24 que más): dónde se reescribe lo mismo cada frame */
        {
            uint64_t z[D2_MEM1 >> 16] = {0};
            for (uint32_t b = 0; b < D2_BLOQUES; b++) z[b >> 10] += cob.msc[b];
            fprintf(f, "# D2 marcados sin cambio por zona de 64 KiB (las 24 que más; dirección, bloques·frame, por frame):\n");
            for (int r = 0; r < 24; r++) {
                uint32_t mj = 0;
                for (uint32_t i = 1; i < (D2_MEM1 >> 16); i++)
                    if (z[i] > z[mj]) mj = i;
                if (!z[mj]) break;
                fprintf(f, "#   0x%08x\t%llu\t%.1f\n", 0x80000000u + (mj << 16), (unsigned long long)z[mj], (double)z[mj] / (double)n);
                z[mj] = 0;
            }
        }
    }
    free(idx);
    fclose(cob.f);
}

__attribute__((constructor)) static void d2_cob_arranque(void) {
    const char* r = getenv("SCON4_D2_COB");
    if (!r || !*r) return;
    if (!&gos_visor_frame) {
        fprintf(stderr, "scon4: SCON4_D2_COB: este programa no tiene el gancho del mando (os/pad.c)\n");
        exit(2);
    }
    if (gos_visor_frame) {
        fprintf(stderr, "scon4: SCON4_D2_COB: el gancho del mando ya está tomado\n");
        exit(2);
    }
    cob.f = fopen(r, "w");
    cob.copia = malloc(D2_MEM1);
    cob.cat = calloc(D2_BLOQUES, 1);
    cob.sincat = calloc(D2_BLOQUES, 1);
    cob.sin = calloc(D2_BLOQUES, sizeof *cob.sin);
    cob.sin_f0 = calloc(D2_BLOQUES, sizeof *cob.sin_f0);
    cob.msc = calloc(D2_BLOQUES, sizeof *cob.msc);
    if (!cob.f || !cob.copia || !cob.cat || !cob.sincat || !cob.sin || !cob.sin_f0 || !cob.msc) {
        fprintf(stderr, "scon4: SCON4_D2_COB: no se puede abrir %s o sin memoria\n", r);
        exit(2);
    }
    fprintf(cob.f, "# RKO — SCON4_D2_COB (T9.12b-3, A): MEM1 frente al mapa de D2, por frame lógico\nframe\tllamadas\tmarcados\tcambiados\tsin_marca"
                   "\tmarcados_sin_cambio");
    for (int c = 0; c < C_N; c++) fprintf(cob.f, "\tsin_%s", c_nombre[c]);
    fputc('\n', cob.f);
    gos_visor_frame = cob_frame;
    atexit(cob_salida);
}
#endif
