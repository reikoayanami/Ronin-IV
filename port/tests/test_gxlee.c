/* RKO (04/12/26 14:40) — T9.13b-1 (B): prueba sintética de gxlee y GxComprobar (port/src/gfx/gxlee.h), sin datos del juego (ctest «gxlee»): una FIFO
 * a mano con un dibujo de POS indexada (índices 3, 7, 5), un CALL_DL, un LOAD_INDX de XF, una carga de TLUT y una textura I8 8×8 en la etapa
 * 0; los rangos que salen tienen que ser exactamente esos, y la comparación tiene que ver un byte cambiado DENTRO y no ver uno FUERA (justo
 * al lado). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gxlee.h"

#define MEM 0x10000u
static uint8_t ram[MEM];
static uint8_t fifo[512];
static uint32_t nf;
static int fallos;
#define MAL(...) (fprintf(stderr, "test_gxlee: " __VA_ARGS__), fallos++)

static void b8(uint32_t v) { fifo[nf++] = (uint8_t)v; }
static void b16(uint32_t v) { b8(v >> 8), b8(v); }
static void b32(uint32_t v) { b16(v >> 16), b16(v); }
static void cp(uint32_t reg, uint32_t v) { b8(0x08), b8(reg), b32(v); }
static void bp(uint32_t reg, uint32_t v) { b8(0x61), b32((reg << 24) | (v & 0xFFFFFFu)); }

typedef struct {
    uint32_t f, t;
    unsigned tipo;
} R;
static R vistos[64];
static unsigned nv;
static void cb(void* ud, uint32_t fis, uint32_t tam, unsigned tipo) {
    (void)ud;
    if (nv < 64) vistos[nv].f = fis, vistos[nv].t = tam, vistos[nv].tipo = tipo, nv++;
}
static void espera(uint32_t f, uint32_t t, unsigned tipo) {
    for (unsigned i = 0; i < nv; i++)
        if (vistos[i].f == f && vistos[i].t == t && vistos[i].tipo == tipo) return;
    MAL("falta el rango 0x%x+%u (tipo %u)\n", (unsigned)f, (unsigned)t, tipo);
}

int main(void) {
    GxMemView mem;
    GxRegFile r;
    GxComprobar c;
    GxComprobarRes res;
    int rc;
    mem.base = ram, mem.size = MEM;
    memset(&r, 0, sizeof r);
    cp(0x50, 2u << 9);         /* VCD: POS con índice de 8 bits */
    cp(0x60, 0);
    cp(0x70, 1u | (4u << 1)); /* VAT 0: POS XYZ f32 (12 bytes) */
    cp(0xA0, 0x1000), cp(0xB0, 12);
    cp(0xAC, 0x3000), cp(0xBC, 16);
    bp(0x00, 0);                                     /* genmode: 1 etapa TEV, sin indirectas */
    bp(0x28, 0x40);                                  /* etapa 0: textura del mapa 0 */
    bp(0x80, 0), bp(0x84, 0), bp(0x88, (1u << 20) | (7u << 10) | 7u), bp(0x8C, 0), bp(0x94, 0x5000u >> 5); /* mapa 0: I8 8×8 en 0x5000 */
    bp(0x64, 0x4000u >> 5), bp(0x65, 2u << 10);     /* TLUT: 2 × 32 bytes desde 0x4000 */
    b8(0x20), b32((2u << 16) | (3u << 12) | 0x0);  /* LOAD_INDX A: índice 2, 4 palabras */
    b8(0x40), b32(0x2000), b32(0x20);              /* CALL_DL 0x2000, 32 bytes (NOP) */
    b8(0x90), b16(3), b8(3), b8(7), b8(5);          /* triángulo: índices 3, 7, 5 */
    rc = gxlee_frame(&r, fifo, nf, &mem, cb, NULL);
    if (rc != 0) MAL("gxlee_frame rc %d\n", rc);
    espera(0x1000u + 3u * 12u, 4u * 12u + 12u, GXLEE_VTX);
    espera(0x2000, 32, GXLEE_DL);
    espera(0x3000u + 2u * 16u, 16, GXLEE_XF);
    espera(0x4000, 64, GXLEE_TLUT);
    espera(0x5000, 64, GXLEE_TEX);
    if (nv != 5) MAL("%u rangos (esperaba 5)\n", nv);

    memset(&r, 0, sizeof r);
    gxcomprobar_iniciar(&c, &mem, &r);
    if (gxcomprobar_foto(&c, fifo, nf) != 0) MAL("foto\n");
    if (c.n != 5 || c.n_bytes != 60u + 32u + 16u + 64u + 64u) MAL("foto: %u rangos, %u bytes\n", c.n, c.n_bytes);
    if (gxcomprobar_ver(&c, NULL) != 0) MAL("sin cambios y ver da cambios\n");
    { /* fuera: justo antes y justo después de cada rango */
        static const uint32_t fuera[] = {0x1000u + 35u, 0x1000u + 96u, 0x1FFF, 0x2020, 0x3000u + 31u, 0x3000u + 48u, 0x3FFF, 0x4040, 0x4FFF, 0x5040};
        for (unsigned i = 0; i < sizeof fuera / sizeof fuera[0]; i++) {
            ram[fuera[i]] ^= 0xA5;
            if (gxcomprobar_ver(&c, NULL) != 0) MAL("ve un cambio FUERA en 0x%x\n", (unsigned)fuera[i]);
            ram[fuera[i]] ^= 0xA5;
        }
    }
    { /* dentro: primero y último byte de cada rango */
        static const struct { uint32_t d; unsigned tipo; } dentro[] = {{0x1000u + 36u, GXLEE_VTX}, {0x1000u + 95u, GXLEE_VTX}, {0x2000, GXLEE_DL}, {0x201F, GXLEE_DL},
                                                                     {0x3020, GXLEE_XF}, {0x302F, GXLEE_XF}, {0x4000, GXLEE_TLUT}, {0x403F, GXLEE_TLUT},
                                                                     {0x5000, GXLEE_TEX}, {0x503F, GXLEE_TEX}};
        for (unsigned i = 0; i < sizeof dentro / sizeof dentro[0]; i++) {
            ram[dentro[i].d] ^= 0xA5;
            if (gxcomprobar_ver(&c, &res) != 1 || res.primero != dentro[i].d || res.tipos != dentro[i].tipo || res.rangos != 1)
                MAL("no ve bien el cambio DENTRO en 0x%x (bytes %u, primero 0x%x, tipos %u)\n", (unsigned)dentro[i].d, res.bytes, (unsigned)res.primero, res.tipos);
            ram[dentro[i].d] ^= 0xA5;
        }
    }
    /* el registro avanza: el mismo frame otra vez da lo mismo (el estado ya está puesto) */
    if (gxcomprobar_foto(&c, fifo, nf) != 0 || c.n != 5) MAL("2.ª foto: %u rangos\n", c.n);
    gxcomprobar_cerrar(&c);
    if (fallos) return fprintf(stderr, "test_gxlee: %d FALLOS\n", fallos), 1;
    printf("test_gxlee: OK (5 tipos de rango; dentro/fuera en los bordes)\n");
    return 0;
}
