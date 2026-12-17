/* RKO (24/10/26 21:10) — T7.11 (V1): prueba de visor_leer (port/src/os/visor_data.c) con luchadores sintéticos en la RAM de consola
 * (gmem_init, sin ISO): todos los campos de un ChrP completo; cajas de golpe ocupadas y libres, con matriz y sin ella; esferas de tipo 4
 * con y sin el bit 0x800 (y con la matriz fuera de la RAM), de tipo 8 (cápsula, con matriz y sin ella), con el bit 0x10000 y
 * desactivadas; nodos no válidos (puntero fuera de la RAM, al borde, n ≤ 0 o > 0x40, tabla que se sale); ChrP fuera de la RAM, al borde
 * exacto (c + 0xA08 = fin de MEM1) y uno que no cabe; nombres cortos, truncados, con caracteres no imprimibles, vacíos, ilegibles y al
 * final de la RAM. Comprueba además que visor_leer no escribe en la RAM (hash de MEM1), que fuera de combate da n = 0 con frame y
 * escena, que los huecos l[n..11] quedan a cero y que el TSV de SCON4_FRAMEDATA (framedata.c sobre el VisorFrame) es el de T5.68: las
 * filas esperadas salen del framedata.c de HEAD (antes de T7.11) sobre esta misma RAM (build/t711/v1/fd_sintetico.c).
 * Uso: test_visor_data DIR (DIR = carpeta de la build, para el TSV). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game/sdk.h"
#include "guestmem.h"
#include "os/visor_data.h"

int gos_framedata_init(void);
void gos_framedata_frame(void);

#define VD_CHR(i)   (0x802283F8u + 4u * (u32)(i))
#define VD_NOMBRE(i) (0x80208800u + 4u * (u32)(i))
#define MTX         0x80332000u /* escala 2 y traslación (10, 20, 30) */
#define MTX2        0x80333000u /* filas cuyo resultado depende del orden de la suma (abajo) */

static void w32(u32 a, u32 v) { DP(gu32, a)->v = v; }
static void wf(u32 a, f32 v) { DP(gf32, a)->v = v; }
static void wvec(u32 a, f32 x, f32 y, f32 z) { wf(a, x), wf(a + 4, y), wf(a + 8, z); }
static void wbytes(u32 a, const char* s, size_t n) { memcpy(gmem_host(a), s, n); }

/* una entrada de 0x40 B de una tabla de cajas o esferas */
static void entrada(u32 e, u32 w, u32 m, s32 hueso, f32 radio, f32 x0, f32 y0, f32 z0, f32 x1, f32 y1, f32 z1) {
    w32(e, w), w32(e + 4, m), w32(e + 8, (u32)hueso), wf(e + 0x2C, radio);
    wvec(e + 0x20, x0, y0, z0), wvec(e + 0x30, x1, y1, z1);
}

static void nodo(u32 node, s32 n, u32 tab) { w32(node + 0x34, (u32)n), w32(node + 0x3C, tab); }

static void montar_ram(void) {
    u32 c, t;
    int i;

    w32(0x80223460u, 101); /* GameState+0x34: frame lógico 101 → VisorFrame.frame = 100 */
    w32(0x80223470u, 6);   /* combate */
    for (i = 0; i < 3; i++) {
        u32 r = MTX + 0x10u * (u32)i;

        wvec(r, i == 0 ? 2.0f : 0.0f, i == 1 ? 2.0f : 0.0f, i == 2 ? 2.0f : 0.0f);
        wf(r + 0xC, 10.0f * (f32)(i + 1));
    }
    /* RKO (24/10/26 21:25) — T7.11 (V1): los datos reales no ven el orden de la suma de vd_mtx: con otra asociación, los volcados de
     * fd_golpe y chr_vs_kak_nej salen iguales hasta con los floats en hexadecimal (%a). Con estas filas y p = (1, 0.1, 0.1) o
     * (2, 0.1, 0.1), ((a·p0 + b·p1) + c·p2) + d da (3000000, 3000000.25, 300000.1875) y (6000000, 3000000.25, 300000.3125), y cada una
     * de las otras 14 formas de sumar 4 términos en float (salvo conmutatividad) cambia al menos una cifra del TSV con %.2f
     * (búsqueda en build/t711/v1/orden/buscar.py). Así el ctest fija la expresión de vd_mtx, que los escenarios no fijan. */
    wvec(MTX2, 3000000.0f, 1.0f, 1.0f), wf(MTX2 + 0xC, 0.1f);
    wvec(MTX2 + 0x10, 0.0f, 1.0f, 1.0f), wf(MTX2 + 0x1C, 3000000.0f);
    wvec(MTX2 + 0x20, 0.1f, 1.0f, 3000000.0f), wf(MTX2 + 0x2C, 0.0f);
    wbytes(0x80400000u, "ino", 4);
    wbytes(0x80400010u, "ab\001c\343defghij", 13);
    wbytes(0x80400030u, "", 1);
    wbytes(0x817FFFFDu, "xyz", 3); /* los tres últimos bytes de MEM1, sin '\0' */
    w32(VD_NOMBRE(9), 0x80400000u), w32(VD_NOMBRE(10), 0x80400010u), w32(VD_NOMBRE(11), 0x817FFFFDu), w32(VD_NOMBRE(12), 0x80400030u);

    /* hueco 0: ChrP completo */
    c = 0x80300000u;
    w32(VD_CHR(0), c);
    w32(c, 0x01000000u), w32(c + 0x10, 0x11), w32(c + 0x1C, 9);
    w32(c + 0x27C, 300), w32(c + 0x260, 50), w32(c + 0x288, 11), w32(c + 0x294, 1000), w32(c + 0x298, 1200), w32(c + 0x28C, 0x3C00);
    w32(c + 0x23C, 161), w32(c + 0x240, 160), w32(c + 0x248, 1), w32(c + 0x250, 0), w32(c + 0x258, 0x180), w32(c + 0x238, 0x100);
    w32(c + 0x114, 0x80320000u), wf(0x80320000u + 0xC, 2.5f);
    wf(c + 0x19C, 1.25f), wf(c + 0x1A0, -2.5f), wf(c + 0x1A4, 3.75f), wf(c + 0x174, 0.5f), w32(c + 0x1B0, 0xFFFF8000u);
    w32(c + 0x3BC, 0xABCD1234u), w32(c + 0x3C0, 0x00560000u);
    w32(c + 0x128, 0x80000000u), w32(c + 0x12C, 0x12000003u), w32(c + 0x130, 0x130), w32(c + 0x138, 0x38), w32(c + 0x140, 0x140);
    w32(c + 0x148, 0x800), w32(c + 0x87C, 0x10);
    w32(c + 0x2B0, 0xFFFFFFFFu), w32(c + 0x2AC, 0x200), w32(c + 0x2B4, 0x80), w32(c + 0x15C, 0);
    w32(c + 0x8CC, 7), w32(c + 0x2BC, 11), w32(c + 0x2C8, 20), w32(c + 0x29C, 165), w32(c + 0x2C0, 45), w32(c + 0x2B8, 0xFFFFFFFFu);
    w32(c + 0x950, 0x23), w32(c + 0x8D8, 42), w32(c + 0x2E4, 20), w32(c + 0x2D8, 18), w32(c + 0x2DC, 5);
    w32(c + 0x168, 0x80330000u), nodo(0x80330000u, 5, t = 0x80331000u);
    entrada(t, 0, MTX, 3, 1.5f, 1, 2, 3, 4, 5, 6);                         /* ocupada, por la matriz */
    entrada(t + 0x40, 1, MTX, 4, 9.0f, 9, 9, 9, 9, 9, 9);                  /* libre */
    entrada(t + 0x80, 0x100, 0, 7, -1.0f, -1, -2, -3, 7.5f, 8.25f, -9.125f); /* ocupada, sin matriz: tal cual (distancia) */
    entrada(t + 0xC0, 2, MTX, 5, 9.0f, 9, 9, 9, 9, 9, 9);                  /* libre */
    entrada(t + 0x100, 0, MTX2, 6, 0.5f, 1, 0.1f, 0.1f, 2, 0.1f, 0.1f);    /* ocupada, por la matriz del orden de la suma */
    w32(c + 0x16C, 0x80340000u), nodo(0x80340000u, 9, t = 0x80341000u);
    entrada(t + 0x000, 0x804, MTX, 1, 2.0f, 100, 100, 100, 0, 0, 0);         /* tipo 4 + 0x800: traslación de la matriz */
    entrada(t + 0x040, 0x804, 0x817FFFD4u, 2, 2.5f, 0.5f, 1.5f, 2.5f, 0, 0, 0); /* matriz que se sale de la RAM: +0x20 tal cual */
    entrada(t + 0x080, 0x4, MTX, 3, 1.0f, 1, 1, 1, 0, 0, 0);                 /* tipo 4: +0x20 por la matriz */
    entrada(t + 0x0C0, 0x8, MTX, 4, 0.75f, 0, 1, 0, 0, 3, 0);                /* cápsula por la matriz */
    entrada(t + 0x100, 0x5, MTX, 5, 1.0f, 0, 0, 0, 0, 0, 0);                 /* desactivada */
    entrada(t + 0x140, 0x1080C, MTX, 6, 3.0f, 0, 0, 0, 0, 0, 0);             /* 4 + 8 + 0x800 + 0x10000: traslación, sin c1 */
    entrada(t + 0x180, 0x2, MTX, 7, 1.0f, 0, 0, 0, 0, 0, 0);                 /* desactivada */
    entrada(t + 0x1C0, 0x8, 0, 8, 0.25f, 1, 2, 3, 4, 5, 6);                  /* cápsula sin matriz: tal cual */
    entrada(t + 0x200, 0x4, MTX2, 9, 0.5f, 1, 0.1f, 0.1f, 0, 0, 0);          /* tipo 4 por la matriz del orden de la suma */

    /* hueco 1 vacío; 2: no cabe por 4 bytes; 3: fuera de la RAM; 9: por debajo de MEM1 */
    w32(VD_CHR(2), 0x817FF5FCu), w32(VD_CHR(3), 0x90000000u), w32(VD_CHR(9), 0x7FFFFFF0u);

    /* hueco 4: nodo de cajas fuera de la RAM, nodo de esferas con n = 0x41, pj fuera de la tabla, sin MotPlayer, sin golpes recibidos */
    c = 0x80350000u;
    w32(VD_CHR(4), c);
    w32(c + 0x1C, 50), w32(c + 0x114, 0x81800000u), w32(c + 0x15C, 0xFFFFFFFFu), w32(c + 0x258, 0x200), w32(c + 0x94C, 99);
    w32(c + 0x168, 0x90000000u), w32(c + 0x16C, 0x80360000u), nodo(0x80360000u, 0x41, 0x80361000u);

    /* hueco 5: ChrP al borde exacto de MEM1 (c + 0xA08 = 0x81800000), todo a cero salvo el pj (nombre vacío) */
    c = 0x817FF5F8u;
    w32(VD_CHR(5), c);
    w32(c + 0x1C, 12);

    /* hueco 6: cajas con todas libres; esferas con la tabla saliéndose de la RAM; nombre truncado con no imprimibles */
    c = 0x80370000u;
    w32(VD_CHR(6), c);
    w32(c + 0x1C, 10), w32(c + 0x258, 0x2C0), w32(c + 0x2B0, 0x40);
    w32(c + 0x168, 0x80380000u), nodo(0x80380000u, 2, t = 0x80381000u);
    entrada(t, 1, MTX, 0, 1, 0, 0, 0, 0, 0, 0), entrada(t + 0x40, 3, MTX, 0, 1, 0, 0, 0, 0, 0, 0);
    w32(c + 0x16C, 0x80390000u), nodo(0x80390000u, 2, 0x817FFFC0u);

    /* hueco 7: nodo de cajas al borde (no caben 0x40 B); esferas con la única desactivada; nombre al final de la RAM; n ≤ 0 abajo */
    c = 0x803A0000u;
    w32(VD_CHR(7), c);
    w32(c + 0x1C, 11);
    w32(c + 0x168, 0x817FFFF0u);
    w32(c + 0x16C, 0x803B0000u), nodo(0x803B0000u, 1, t = 0x803B1000u);
    entrada(t, 1, MTX, 0, 1, 0, 0, 0, 0, 0, 0);

    /* hueco 8: nodos con n = 0 y n = −1 */
    c = 0x803C0000u;
    w32(VD_CHR(8), c);
    w32(c + 0x1C, 9);
    w32(c + 0x168, 0x803D0000u), nodo(0x803D0000u, 0, 0x803D1000u);
    w32(c + 0x16C, 0x803E0000u), nodo(0x803E0000u, -1, 0x803E1000u);
}

#ifndef VISOR_DATA_SOLO_RAM
static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)
#define VEC(v, a, b, c) ((v)[0] == (a) && (v)[1] == (b) && (v)[2] == (c))

/* FNV-1a de MEM1 entera: visor_leer no debe escribir nada */
static u64 hash_mem1(void) {
    const unsigned char* p = (const unsigned char*)gmem_host(0x80000000u);
    u64 h = 0xcbf29ce484222325ull;
    size_t i;

    for (i = 0; i < GMEM_MEM1_SIZE; i += 8) {
        u64 w;

        memcpy(&w, p + i, 8);
        h = (h ^ w) * 0x100000001b3ull;
    }
    return h;
}

/* el TSV que escribía el framedata.c de HEAD (T5.68) sobre esta RAM, sin las dos líneas de cabecera */
static const char* const TSV[] = {
    "100\t6\t0\t9\tino\t17\t250\t300\t11\t1000\t1200\t15360\t161\t160\t1\t0\t1.50\t256\t150.00\t1.25\t-2.50\t3.75\t0.50\t-3"
    "2768\t1234\t56\t1000000\t80000000\t12000003\t130\t38\t140\t800\t10\t1\t-1\t2\t0.50\t1\t1\t7\t11\t20\t165\t45\t-1\t3\t4"
    "2\t20\t18\t5\t3\t1\t0:0:3:1.50:12.00,24.00,36.00:18.00,30.00,42.00|2:100:7:-1.00:-1.00,-2.00,-3.00:7.50,8.25,-9.12|4:0"
    ":6:0.50:3000000.00,3000000.25,300000.19:6000000.00,3000000.25,300000.31\t0:804:1:2.00:10.00,20.00,30.00|1:804:2:2.50:0"
    ".50,1.50,2.50|2:4:3:1.00:12.00,22.00,32.00|3:8:4:0.75:10.00,22.00,30.00:10.00,26.00,30.00|5:1080c:6:3.00*:10.00,20.00,"
    "30.00|7:8:8:0.25:1.00,2.00,3.00:4.00,5.00,6.00|8:4:9:0.50:3000000.00,3000000.25,300000.19/2\n",
    "100\t6\t4\t50\t?\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t2\t0\t0.00\t0.00\t0.00\t0.00\t0.00\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0"
    "\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t99\t0\t0\t0\t0\t0\t-\t-\n",
    "100\t6\t5\t12\t\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0.00\t0.00\t0.00\t0.00\t0.00\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0"
    "\t0\t0\t0\t0\t1\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t-\t-\n",
    "100\t6\t6\t10\tab?c?def\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t2.75\t0\t0.00\t0.00\t0.00\t0.00\t0.00\t0\t0\t0\t0\t0\t0\t0\t"
    "0\t0\t0\t0\t0\t0.25\t0\t0\t1\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t-\t-\n",
    "100\t6\t7\t11\txyz\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0.00\t0.00\t0.00\t0.00\t0.00\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0"
    "\t0\t0\t0\t0\t0\t1\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t-\t-/1\n",
    "100\t6\t8\t9\tino\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0.00\t0.00\t0.00\t0.00\t0.00\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t"
    "0\t0\t0\t0\t0\t1\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t0\t-\t-\n",
};

static void probar_tsv(const char* dir) {
    char ruta[1024], linea[8192];
    FILE* f;
    size_t k = 0;

    snprintf(ruta, sizeof ruta, "%s/visor_data.fd.tsv", dir);
    setenv("SCON4_FRAMEDATA", ruta, 1);
    CHECK(gos_framedata_init() == 1);
    gos_framedata_frame();
    f = fopen(ruta, "r");
    CHECK(f != NULL);
    if (!f) return;
    CHECK(fgets(linea, sizeof linea, f) && linea[0] == '#');
    CHECK(fgets(linea, sizeof linea, f) && !strncmp(linea, "frame\tescena\thueco\tpj\tnombre\t", 29));
    while (fgets(linea, sizeof linea, f)) {
        if (k >= sizeof TSV / sizeof TSV[0]) {
            fprintf(stderr, "FALLO: fila de más en el TSV: %s", linea);
            fails++;
            break;
        }
        if (strcmp(linea, TSV[k])) {
            fprintf(stderr, "FALLO: fila %zu del TSV distinta\n  sale:     %s  esperada: %s", k, linea, TSV[k]);
            fails++;
        }
        k++;
    }
    CHECK(k == sizeof TSV / sizeof TSV[0]);
    fclose(f);
}

/* RKO (13/11/26 19:26) — T7.23 (A): visor_leer_extra con proyectiles sintéticos (las listas de lbl_80243578): uno del hueco 0 que golpea, con su
 * cápsula de barrido (+0x30 tal cual), la caja de choque (0x800: traslación) y una esfera con el radio escalado (0x10000), más una
 * desactivada; otro en la lista 4, de un dueño que no es luchador, con el golpe apagado (+0x18 = -1: la cápsula se queda en su punto).
 * Solo lectura (hash de MEM1); sin pedirlo o fuera de combate, nada. */
static void probar_proyectiles(VisorFrame* f) {
    static VisorExtra x;
    const u32 P = 0x80500000u, Q = 0x80501000u, S = 0x80502000u, N = 0x80503000u, T = 0x80503100u, N2 = 0x80504000u, T2 = 0x80504100u;
    const VisorProy* p;
    u64 h;
    int i;

    for (i = 0; i < 5; i++) w32(0x80243578u + 0xCu * (u32)i + 8u, S);
    w32(S, 1);
    w32(0x80243578u + 8u, P + 0xA8u), w32(P + 0xA8u, P), w32(P + 0xB0u, S);
    w32(0x80243578u + 4u * 0xCu + 8u, Q + 0xA8u), w32(Q + 0xA8u, Q), w32(Q + 0xB0u, S);
    w32(P + 0x60, 0x80300000u), w32(P + 0x10, 0x561), w32(P + 0x18, 1), w32(P + 0x20, 7), w32(P + 0x28, 7), w32(P + 0x2C, 8);
    w32(P + 0xC4, 0xFFFE0000u), w32(P + 0xD0, 5), w32(P + 0xB8, 10), w32(P + 0x9C, 0x20000), wvec(P + 0x100, 1, 2, 3);
    w32(P + 0x58, N), nodo(N, 4, T);
    entrada(T, 0x30001008u, MTX, -1, 0.1f, 1, 1, 1, 5, 6, 7);
    entrada(T + 0x40, 0x1804u, MTX, -1, 3.0f, 9, 9, 9, 0, 0, 0);
    entrada(T + 0x80, 0x10004u, MTX, -1, 2.0f, 0, 0, 0, 0, 0, 0);
    entrada(T + 0xC0, 0x2u, MTX, -1, 1.0f, 0, 0, 0, 0, 0, 0);
    w32(Q + 0x60, 0x80999990u), w32(Q + 0x10, 0x20), w32(Q + 0x18, 0xFFFFFFFFu), w32(Q + 0x28, 5);
    w32(Q + 0x58, N2), nodo(N2, 1, T2);
    entrada(T2, 0x30001008u, MTX, -1, 0.1f, 1, 1, 1, 50, 60, 70);
    visor_leer(f);
    h = hash_mem1();
    CHECK(visor_leer_extra(&x, f, VISOR_EXTRA_PROY) == 2 && x.n_proy == 2 && x.proy_fuera == 0 && x.frame == f->frame && hash_mem1() == h);
    p = &x.proy[0];
    CHECK(p->obj == P && p->lista == 0 && p->dueno == 0x80300000u && p->dueno_hueco == 0 && p->tipo == -2 && p->serie == 5 && p->estado == 10);
    CHECK(p->f10 == 0x561 && p->f9c == 0x20000 && p->interruptor == 1 && p->dano == 7 && p->aturd == 7 && p->num == 8);
    CHECK(p->golpea == 1 && p->touch == 1 && VEC(p->pos, 1, 2, 3) && p->cajas_nodo == 1 && p->n_cajas == 3 && p->cajas_fuera == 0);
    CHECK(p->cajas[0].i == 0 && p->cajas[0].capsula && !p->cajas[0].choque && p->cajas[0].radio == 0.1f);
    CHECK(VEC(p->cajas[0].p0, 12, 22, 32) && VEC(p->cajas[0].p1, 5, 6, 7));
    CHECK(p->cajas[1].i == 1 && p->cajas[1].choque && !p->cajas[1].capsula && p->cajas[1].radio == 3.0f);
    CHECK(VEC(p->cajas[1].p0, 10, 20, 30) && VEC(p->cajas[1].p1, 10, 20, 30));
    CHECK(p->cajas[2].i == 2 && !p->cajas[2].choque && p->cajas[2].radio > 3.9999f && p->cajas[2].radio < 4.0001f && VEC(p->cajas[2].p0, 10, 20, 30));
    p = &x.proy[1];
    CHECK(p->obj == Q && p->lista == 4 && p->dueno_hueco == -1 && p->golpea == 0 && p->touch == 0 && p->n_cajas == 1);
    CHECK(VEC(p->cajas[0].p0, 12, 22, 32) && VEC(p->cajas[0].p1, 12, 22, 32)); /* golpe apagado: sin la raya al +0x30 viejo */
    w32(Q + 0x10, 0x8020), w32(Q + 0x18, 1); /* ya no golpea a personajes (0x8000) pero la TOUCH aún lo pinta */
    visor_leer_extra(&x, f, VISOR_EXTRA_PROY);
    CHECK(x.proy[1].golpea == 0 && x.proy[1].touch == 1 && VEC(x.proy[1].cajas[0].p1, 50, 60, 70));
    CHECK(visor_leer_extra(&x, f, 0) == 0 && x.n_proy == 0 && x.que == 0);
    w32(0x80223470u, 5);
    CHECK(visor_leer_extra(&x, f, VISOR_EXTRA_PROY) == 0 && x.n_proy == 0);
    w32(0x80223470u, 6);
    w32(S + 8, S + 0xA8u - 0xA8u), w32(S, 0x80505000u); /* lista rota en bucle (el centinela apunta a sí mismo con un objeto): no cuelga */
    w32(0x80505000u + 0x60, 0);
    CHECK(visor_leer_extra(&x, f, VISOR_EXTRA_PROY) == VISOR_MAX_PROY && x.proy_fuera > 0);
}

/* RKO (13/11/26 19:31) — T7.23 (B): visor_leer_extra con los agarres (vd_agarres) sobre dos luchadores sintéticos (A agarra; B, el rival, sin
 * tabla): huesos 6 y 3 en los JObj del modelo, tabla +0x54C con 5Y (de frente), 4Y (de espaldas) y j.Y, k = 0,1 en lbl_80278E08. Casos:
 * a tiro (conecta, 5Y, rango 11,2), lejos, de lado (ángulo), rival en el aire (tipo), rival atacando antes de apagar su golpe (no
 * agarrable), A atacando (no puede), rival de espaldas (4Y), y sin pedirlo nada. Solo lectura (hash de MEM1). Reescribe GameCfg.chr[]. */
static void wjobj(u32 modelo, u32 n, u32 j, f32 x, f32 y, f32 z) {
    w32(DP(gu32, modelo + 0x3C)->v + n * 0xB4u + 0xA8u, j);
    wf(j + 0x50, x), wf(j + 0x60, y), wf(j + 0x70, z);
}
static void wluchador(u32 c, u32 m, u32 tab, u32 equipo, f32 x, f32 z, s32 orient) {
    w32(c + 0x110, m), w32(m + 0x3C, tab), w32(c + 0x970, equipo);
    wf(c + 0x19C, x), wf(c + 0x1A0, 0), wf(c + 0x1A4, z), w32(c + 0x1B0, (u32)orient);
    w32(c + 0x128, 1), w32(c + 0x12C, 0x4000), w32(c + 0x800, 0xFFFF0000u);
    wjobj(m, 6, m + 0x1000, x, 5, z), wjobj(m, 3, m + 0x1100, x, 3, z + 0.5f);
}
static void probar_agarres(VisorFrame* f) {
    static VisorExtra x;
    const u32 A = 0x80600000u, B = 0x80610000u, E = 0x80620000u;
    const VisorAgarre* g;
    u64 h;
    int i;

    for (i = 0; i < VISOR_NSLOT; i++) w32(VD_CHR(i), 0);
    w32(VD_CHR(0), A), w32(VD_CHR(1), B);
    DP(gf64, 0x80278E08u)->v = 0.1;
    wluchador(A, 0x80630000u, 0x80632000u, 0x80640000u, 0, 0, 0);
    wluchador(B, 0x80650000u, 0x80652000u, 0x80660000u, 0, 10, 0x8000);
    w32(A + 0x40, B), w32(B + 0x40, A), w32(A + 0x54C, E), w32(A + 0x7FC, 0);
    w32(E, 0x205680u), w32(E + 4, (240u << 16) | 4u), wf(E + 0xC, 112.0f);
    w32(E + 0x14, 0x206680u), w32(E + 0x18, (241u << 16) | 4u), wf(E + 0x20, 112.0f);
    w32(E + 0x28, 0x7900u), w32(E + 0x2C, (242u << 16) | 4u), wf(E + 0x34, 150.0f);
    w32(E + 0x3C, 0);
    visor_leer(f);
    h = hash_mem1();
    CHECK(visor_leer_extra(&x, f, VISOR_EXTRA_AGARRE) == 2 && x.n_agarre == 2 && x.n_proy == 0 && hash_mem1() == h);
    g = &x.agarre[0];
    CHECK(g->hueco == 0 && g->chr == A && g->rival_hueco == 1 && g->n_entradas == 3 && g->elegida == 0 && g->e[0].accion == 400);
    CHECK(g->e[1].accion == 401 && g->e[2].accion == 402 && g->e[2].rango > 14.99f && g->e[2].rango < 15.01f);
    CHECK(g->rango > 11.19f && g->rango < 11.21f && g->rango_suelo == g->rango && g->rango_aire == g->e[2].rango);
    CHECK(g->dist > 9.99f && g->dist < 10.01f && g->ang == 0 && g->conecta == 1 && g->motivo == VISOR_AG_CONECTA && g->en_rango);
    CHECK(VEC(g->centro, 0, 5, 0) && g->rival_p6[2] == 10.0f && g->rival_p3[2] == 10.5f && g->agarrable && !g->pedido);
    g = &x.agarre[1];
    CHECK(g->hueco == 1 && g->rival_hueco == 0 && g->elegida == -1 && g->motivo == VISOR_AG_SIN_ENTRADA && g->conecta == 0);
    /* lejos (los huesos de B a 12 y 12,5) */
    wjobj(0x80650000u, 6, 0x80651000u, 0, 5, 12), wjobj(0x80650000u, 3, 0x80651100u, 0, 3, 12.5f), wf(B + 0x1A4, 12);
    visor_leer_extra(&x, f, VISOR_EXTRA_AGARRE);
    CHECK(x.agarre[0].conecta == -1 && x.agarre[0].motivo == VISOR_AG_LEJOS && !x.agarre[0].en_rango);
    /* de lado: B en (10, 0): −90° */
    wjobj(0x80650000u, 6, 0x80651000u, 10, 5, 0), wjobj(0x80650000u, 3, 0x80651100u, 10, 3, 0.5f), wf(B + 0x19C, 10), wf(B + 0x1A4, 0);
    visor_leer_extra(&x, f, VISOR_EXTRA_AGARRE);
    CHECK(x.agarre[0].motivo == VISOR_AG_ANGULO && x.agarre[0].conecta == -1 && x.agarre[0].ang == -0x4000);
    /* otra vez delante; B en el aire: 5Y pide un rival de pie */
    wjobj(0x80650000u, 6, 0x80651000u, 0, 5, 10), wjobj(0x80650000u, 3, 0x80651100u, 0, 3, 10.5f), wf(B + 0x19C, 0), wf(B + 0x1A4, 10);
    w32(B + 0x12C, 0x44000u);
    visor_leer_extra(&x, f, VISOR_EXTRA_AGARRE);
    CHECK(x.agarre[0].motivo == VISOR_AG_TIPO && x.agarre[0].conecta == -1 && x.agarre[1].agarrable);
    /* B atacando con el golpe aún sin apagar (+0x2B4 ≤ 0): no se le puede agarrar */
    w32(B + 0x12C, 0x4000), w32(B + 0x128, 0x80000001u), w32(B + 0x2B4, 0);
    visor_leer_extra(&x, f, VISOR_EXTRA_AGARRE);
    CHECK(x.agarre[0].motivo == VISOR_AG_NO_AGARRABLE && x.agarre[0].conecta == -1 && !x.agarre[1].agarrable);
    /* ya apagado (+0x2B4 > 0): sí */
    w32(B + 0x2B4, 0x100);
    visor_leer_extra(&x, f, VISOR_EXTRA_AGARRE);
    CHECK(x.agarre[0].conecta == 1 && x.agarre[1].agarrable);
    /* A atacando: no lo intenta */
    w32(B + 0x128, 1), w32(A + 0x128, 0x80000001u);
    visor_leer_extra(&x, f, VISOR_EXTRA_AGARRE);
    CHECK(x.agarre[0].conecta == 0 && x.agarre[0].motivo == VISOR_AG_NO_PUEDE);
    /* B de espaldas (+0x12C 0x400000): sale la 4Y (401), y conecta; con el agarre pedido, «pedido» */
    w32(A + 0x128, 1), w32(B + 0x12C, 0x404000u), w32(A + 0x7FC, 0x206680u), w32(A + 0x800, (241u << 16) | 4u), wf(A + 0x804, 11.2f);
    visor_leer_extra(&x, f, VISOR_EXTRA_AGARRE);
    CHECK(x.agarre[0].elegida == 1 && x.agarre[0].conecta == 1 && x.agarre[0].pedido && x.agarre[0].pedido_accion == 401);
    CHECK(hash_mem1() != h); /* control: las escrituras de la prueba sí se ven */
    h = hash_mem1();
    CHECK(visor_leer_extra(&x, f, VISOR_EXTRA_PROY) >= 0 && x.n_agarre == 0 && hash_mem1() == h); /* sin pedirlo, nada */
}

int main(int argc, char** argv) {
    static VisorFrame f;
    const VisorLuchador* l;
    u64 h0;
    int n, i;

    if (argc < 2) {
        fprintf(stderr, "uso: test_visor_data DIR\n");
        return 2;
    }
    if (gmem_init() != 0) return 1;
    montar_ram();
    h0 = hash_mem1();
    memset(&f, 0xAA, sizeof f);
    n = visor_leer(&f);
    CHECK(hash_mem1() == h0);
    CHECK(n == 6 && f.n == 6 && f.frame == 100 && f.escena == 6);
    CHECK(f.l[0].hueco == 0 && f.l[1].hueco == 4 && f.l[2].hueco == 5 && f.l[3].hueco == 6 && f.l[4].hueco == 7 &&
          f.l[5].hueco == 8);
    for (i = n; i < VISOR_NSLOT; i++) {
        const unsigned char* p = (const unsigned char*)&f.l[i];
        size_t k;

        for (k = 0; k < sizeof f.l[i] && p[k] == 0; k++) {}
        CHECK(k == sizeof f.l[i]);
    }

    /* hueco 0: todos los campos */
    l = &f.l[0];
    CHECK(l->chr == 0x80300000u && l->pj == 9 && !strcmp(l->nombre, "ino") && l->cpu == 0x11);
    CHECK(l->vida == 250 && l->vmax == 300 && l->ult_dano == 11 && l->guardia == 1000 && l->gmax == 1200 && l->chakra == 0x3C00);
    CHECK(l->pedida == 161 && l->curso == 160 && l->defecto == 1 && l->mov == 0 && l->fa == 0x180 && l->vel == 0x100);
    CHECK(l->anim == 150.0f && l->x == 1.25f && l->y == -2.5f && l->z == 3.75f && l->suelo == 0.5f && l->ang == -32768);
    CHECK(l->ent == 0x1234 && l->ent_nueva == 0x56);
    CHECK(l->f0 == 0x01000000u && l->f128 == 0x80000000u && l->f12c == 0x12000003u && l->f130 == 0x130 && l->f138 == 0x38 &&
          l->f140 == 0x140 && l->f148 == 0x800 && l->f87c == 0x10);
    CHECK(l->libre == 1 && l->g_espera == -1 && l->g_dur == 0x200 && l->g_fin == 0x80 && l->g_activo == 1 && l->g_nuevo == 1);
    CHECK(l->g_num == 7 && l->g_dano == 11 && l->g_aturd == 20 && l->g_guardia == 165 && l->g_ang == 45 && l->g_dir == -1);
    CHECK(l->n_recib == 3 && l->golpe_recib == 42 && l->hitstun == 20 && l->blockstun == 18 && l->suelo_espera == 5);
    CHECK(l->guard12c == 3 && l->guard87c == 1);
    CHECK(l->cajas_nodo == 1 && l->n_cajas == 3);
    CHECK(l->cajas[0].i == 0 && l->cajas[0].flags == 0 && l->cajas[0].hueso == 3 && l->cajas[0].radio == 1.5f);
    CHECK(VEC(l->cajas[0].p0, 12, 24, 36) && VEC(l->cajas[0].p1, 18, 30, 42));
    CHECK(l->cajas[1].i == 2 && l->cajas[1].flags == 0x100 && l->cajas[1].hueso == 7 && l->cajas[1].radio == -1.0f);
    CHECK(VEC(l->cajas[1].p0, -1, -2, -3) && VEC(l->cajas[1].p1, 7.5f, 8.25f, -9.125f));
    CHECK(l->cajas[2].i == 4 && VEC(l->cajas[2].p0, 3000000.0f, 3000000.25f, 300000.1875f)); /* orden de la suma */
    CHECK(VEC(l->cajas[2].p1, 6000000.0f, 3000000.25f, 300000.3125f));
    CHECK(l->esferas_nodo == 1 && l->n_esferas == 7 && l->esferas_off == 2);
    CHECK(l->esferas[0].i == 0 && l->esferas[0].flags == 0x804 && l->esferas[0].hueso == 1 && l->esferas[0].radio == 2.0f);
    CHECK(VEC(l->esferas[0].c0, 10, 20, 30) && !l->esferas[0].capsula);
    CHECK(l->esferas[1].i == 1 && VEC(l->esferas[1].c0, 0.5f, 1.5f, 2.5f) && !l->esferas[1].capsula);
    CHECK(l->esferas[2].i == 2 && VEC(l->esferas[2].c0, 12, 22, 32) && !l->esferas[2].capsula);
    CHECK(l->esferas[3].i == 3 && l->esferas[3].capsula && VEC(l->esferas[3].c0, 10, 22, 30) && VEC(l->esferas[3].c1, 10, 26, 30));
    CHECK(l->esferas[4].i == 5 && l->esferas[4].flags == 0x1080C && l->esferas[4].radio == 3.0f && !l->esferas[4].capsula);
    CHECK(VEC(l->esferas[4].c0, 10, 20, 30) && VEC(l->esferas[4].c1, 0, 0, 0));
    CHECK(l->esferas[5].i == 7 && l->esferas[5].capsula && VEC(l->esferas[5].c0, 1, 2, 3) && VEC(l->esferas[5].c1, 4, 5, 6));
    CHECK(l->esferas[6].i == 8 && VEC(l->esferas[6].c0, 3000000.0f, 3000000.25f, 300000.1875f) && !l->esferas[6].capsula);

    /* hueco 4: nodos no válidos y valores de «nada» */
    l = &f.l[1];
    CHECK(l->chr == 0x80350000u && l->pj == 50 && !strcmp(l->nombre, "?") && l->anim == 0.0f && l->g_activo == 0);
    CHECK(l->fa == 0x200 && l->n_recib == 0 && l->golpe_recib == 99); /* anillo: (0 − 1) & 0x1F = 31 → +0x94C */
    CHECK(l->cajas_nodo == 0 && l->n_cajas == 0 && l->esferas_nodo == 0 && l->n_esferas == 0 && l->esferas_off == 0);

    /* hueco 5: al borde de la RAM, todo a cero, nombre vacío */
    l = &f.l[2];
    CHECK(l->chr == 0x817FF5F8u && l->pj == 12 && l->nombre[0] == '\0' && l->vida == 0 && l->g_activo == 1);
    CHECK(l->cajas_nodo == 0 && l->esferas_nodo == 0);

    /* hueco 6 */
    l = &f.l[3];
    CHECK(!strcmp(l->nombre, "ab?c?def") && l->fa == 0x2C0 && l->g_espera == 0x40);
    CHECK(l->cajas_nodo == 1 && l->n_cajas == 0 && l->esferas_nodo == 0 && l->n_esferas == 0);

    /* hueco 7 */
    l = &f.l[4];
    CHECK(!strcmp(l->nombre, "xyz") && l->cajas_nodo == 0);
    CHECK(l->esferas_nodo == 1 && l->n_esferas == 0 && l->esferas_off == 1);

    /* hueco 8 */
    l = &f.l[5];
    CHECK(l->cajas_nodo == 0 && l->esferas_nodo == 0);

    /* misión (escena 7): lo mismo */
    w32(0x80223470u, 7);
    CHECK(visor_leer(&f) == 6 && f.escena == 7);
    /* fuera de combate: n = 0, frame y escena rellenos, l[] a cero */
    w32(0x80223470u, 5);
    memset(&f, 0xAA, sizeof f);
    CHECK(visor_leer(&f) == 0 && f.n == 0 && f.frame == 100 && f.escena == 5);
    {
        const unsigned char* p = (const unsigned char*)f.l;
        size_t k;

        for (k = 0; k < sizeof f.l && p[k] == 0; k++) {}
        CHECK(k == sizeof f.l);
    }
    /* sin ningún luchador válido: 0 */
    w32(0x80223470u, 6);
    for (i = 0; i < VISOR_NSLOT; i++) w32(VD_CHR(i), 0);
    CHECK(visor_leer(&f) == 0 && f.n == 0 && f.escena == 6);
    CHECK(hash_mem1() != h0); /* control: el hash sí ve una escritura */

    /* el TSV de framedata.c sobre la misma RAM */
    montar_ram();
    CHECK(hash_mem1() == h0);
    probar_tsv(argv[1]);
    probar_proyectiles(&f); /* T7.23 (A) */
    probar_agarres(&f);     /* T7.23 (B) */

    printf("test_visor_data: VisorFrame = %zu B (VisorLuchador = %zu B): %s\n", sizeof(VisorFrame), sizeof(VisorLuchador),
           fails ? "FALLOS" : "OK");
    return fails ? 1 : 0;
}
#endif
