/* RKO (23/10/26 17:20) — T7.5: piezas comunes de las pruebas del traductor a aurora (test_gxtrad.c, en C, y
 * test_gxtrad_aurora.cpp, en el preset con ventana): escritor de FIFO BE, la RAM de prueba (64 KiB vista como MEM1 desde la
 * física 0), una FIFO «completa» con cada caso que gxtrad reescribe y un generador de FIFO al azar con semilla fija. Solo
 * funciones static: se incluye desde C99 y desde C++. */
#ifndef SCON4_TESTS_GXTRAD_PRUEBA_H
#define SCON4_TESTS_GXTRAD_PRUEBA_H

#include <stdint.h>
#include <string.h>

#include "gxdec.h"

#define PR_RAM_TAM 0x10000u

typedef struct PrFifo {
    uint8_t b[65536];
    uint32_t n;
} PrFifo;

static void pr8(PrFifo* f, uint32_t v) {
    if (f->n < sizeof f->b) f->b[f->n++] = (uint8_t)v;
}
static void pr16(PrFifo* f, uint32_t v) { pr8(f, v >> 8), pr8(f, v & 0xFF); }
static void pr32(PrFifo* f, uint32_t v) { pr16(f, v >> 16), pr16(f, v & 0xFFFF); }
static void pr64(PrFifo* f, uint64_t v) { pr32(f, (uint32_t)(v >> 32)), pr32(f, (uint32_t)v); }
static void pr_cp(PrFifo* f, uint32_t reg, uint32_t v) { pr8(f, 0x08), pr8(f, reg), pr32(f, v); }
static void pr_bp(PrFifo* f, uint32_t reg, uint32_t v) { pr8(f, 0x61), pr32(f, (reg << 24) | (v & 0xFFFFFFu)); }
static void pr_xf(PrFifo* f, uint32_t dir, uint32_t n, const uint32_t* w) {
    uint32_t i;
    pr8(f, 0x10), pr32(f, ((n - 1) << 16) | dir);
    for (i = 0; i < n; i++) pr32(f, w ? w[i] : 0x3F800000u + i);
}
static void pr_indx(PrFifo* f, uint32_t k, uint32_t idx, uint32_t n, uint32_t dir) {
    pr8(f, 0x20 + 8 * k), pr32(f, (idx << 16) | ((n - 1) << 12) | dir);
}
static void pr_calldl(PrFifo* f, uint32_t dir, uint32_t tam) { pr8(f, 0x40), pr32(f, dir), pr32(f, tam); }
static void pr_dib(PrFifo* f, uint32_t prim, uint32_t vat, uint32_t n) { pr8(f, prim | vat), pr16(f, n); }
static void pr_bytes(PrFifo* f, const uint8_t* p, uint32_t n) {
    uint32_t i;
    for (i = 0; i < n; i++) pr8(f, p[i]);
}

static void pr_ram32(uint8_t* ram, uint32_t dir, uint32_t v) {
    ram[dir] = (uint8_t)(v >> 24), ram[dir + 1] = (uint8_t)(v >> 16), ram[dir + 2] = (uint8_t)(v >> 8), ram[dir + 3] = (uint8_t)v;
}

/* RAM de prueba: un patrón que no se repite (contenido de arrays, texturas y TLUT) */
static void pr_ram_llenar(uint8_t* ram) {
    uint32_t i, x = 0x12345678u;
    for (i = 0; i < PR_RAM_TAM; i++) {
        x = x * 1103515245u + 12345u;
        ram[i] = (uint8_t)(x >> 16);
    }
}

/* Direcciones de la FIFO completa (físicas) */
#define PR_POS 0x1000u   /* POS s16 XYZ, paso 6 */
#define PR_CLR 0x2000u   /* CLR0 RGBA8, paso 4 */
#define PR_TEX 0x4000u   /* RGBA8 8×8 (256 bytes) */
#define PR_TEXC 0x5000u  /* C8 8×4 (32 bytes) */
#define PR_TLUT 0x6000u  /* TLUT de 256 entradas */
#define PR_COPIA 0x7000u /* destino de la copia a textura */
#define PR_DL 0x8000u    /* una display list */
#define PR_MTX 0x9000u   /* matrices para LOAD_INDX_A (paso 48) */

/* Una FIFO con cada caso de gxtrad (arrays, texturas, TLUT, copias, DL, XF que aurora no admite, VAT inválidos, máscara BP,
 * prims recortados y la copia de pantalla). Escribe la DL en la RAM. Todo lo que dibuja usa VAT 0 (POS idx16 s16 XYZ, CLR0
 * idx8 RGBA8, TEX0 directo f32 ST: 11 bytes) o VAT 1 (POS directo u8 XY: 2 bytes). */
static void pr_fifo_completa(PrFifo* f, uint8_t* ram) {
    static const uint32_t w4[4] = {0x3F800000u, 0x40000000u, 0x40400000u, 0x40800000u};
    PrFifo dl;
    uint32_t i;
    f->n = 0;
    /* formato de vértice */
    pr_cp(f, 0x50, (3u << 9) | (2u << 13)); /* POS idx16, CLR0 idx8 */
    pr_cp(f, 0x60, 1u);                     /* TEX0 directo */
    pr_cp(f, 0x70, 1u | (3u << 1) | (1u << 13) | (5u << 14) | (1u << 21) | (4u << 22));
    pr_cp(f, 0x71, 0u | (0u << 1) | (1u << 31) | (7u << 14)); /* VAT 1: POS XY u8; NBT3 sin NBT y color 7 (se normalizan) */
    pr_cp(f, 0xA0, 0x80000000u | PR_POS);
    pr_cp(f, 0xB0, 6);
    pr_cp(f, 0xA2, PR_CLR);
    pr_cp(f, 0xB2, 4);
    /* textura RGBA8 en el mapa 0 y C8 en el mapa 5 con su TLUT en la ranura 3 */
    pr_bp(f, 0x80, (4u << 5) | 0x10u);
    pr_bp(f, 0x84, 0);
    pr_bp(f, 0x88, 7u | (7u << 10) | (6u << 20));
    pr_bp(f, 0x94, PR_TEX >> 5);
    pr_bp(f, 0x64, PR_TLUT >> 5);
    pr_bp(f, 0x65, (0x200u + 16u * 3u) | (16u << 10));
    pr_bp(f, 0xA1, (6u << 5) | (32u << 9));
    pr_bp(f, 0xA5, 16u << 8); /* max_lod 1: dos niveles */
    pr_bp(f, 0xA9, 7u | (3u << 10) | (9u << 20));
    pr_bp(f, 0xB5, PR_TEXC >> 5);
    pr_bp(f, 0xB9, (0x200u + 16u * 3u) | (2u << 10));
    /* dibujo indexado */
    pr_dib(f, 0x90, 0, 3);
    for (i = 0; i < 3; i++) {
        pr16(f, i == 1 ? 5 : i), pr8(f, i == 2 ? 3 : 1);
        pr32(f, 0x3F000000u), pr32(f, 0x3E800000u);
    }
    /* máscara BP */
    pr_bp(f, 0x41, 0xABCDEFu);
    pr_bp(f, 0xFE, 0x0000FFu);
    pr_bp(f, 0x41, 0x123456u);
    /* XF que aurora no admite tal cual, y una con bits de más en la cabecera */
    pr_xf(f, 3, 4, w4);
    pr_xf(f, 0x6C, 16, NULL);
    pr_xf(f, 0x101C, 2, w4);
    pr8(f, 0x10), pr32(f, (0xABCu << 20) | (1u << 16) | 0x1008u), pr32(f, 1), pr32(f, 0);
    pr_xf(f, 0x604, 14, NULL); /* cruza de la luz 0 a la 1 */
    /* LOAD_INDX_A: uno que aurora admite (matriz entera) y otro que no */
    for (i = 0; i < 4 * 48; i += 4) pr_ram32(ram, PR_MTX + i, 0x3F800000u + i);
    pr_cp(f, 0xAC, PR_MTX);
    pr_cp(f, 0xBC, 48);
    pr_indx(f, 0, 2, 12, 0x0C);
    pr_indx(f, 0, 1, 4, 0x03);
    /* prims: QUADS2, recortes y quitados (VAT 1: 2 bytes por vértice) */
    pr_cp(f, 0x50, 1u << 9);
    pr_cp(f, 0x60, 0);
    pr_dib(f, 0x88, 1, 4), pr32(f, 0x01020304u), pr32(f, 0x05060708u);
    pr_dib(f, 0x80, 1, 5), pr32(f, 0x11121314u), pr32(f, 0x15161718u), pr16(f, 0x191A);
    pr_dib(f, 0xA0, 1, 2), pr32(f, 0x21222324u);
    pr_dib(f, 0xB0, 1, 1), pr16(f, 0x3132);
    pr_dib(f, 0x90, 1, 4), pr32(f, 0x41424344u), pr32(f, 0x45464748u);
    pr8(f, 0x44);
    pr8(f, 0x48);
    /* DL en la RAM: un BP y un dibujo */
    dl.n = 0;
    pr_bp(&dl, 0x42, 0x000123u);
    pr_dib(&dl, 0xB8, 1, 2), pr32(&dl, 0x51525354u);
    while (dl.n % 32u) pr8(&dl, 0);
    memcpy(ram + PR_DL, dl.b, dl.n);
    pr_calldl(f, 0x80000000u | PR_DL, dl.n);
    /* copia a textura (RGBA8 con mipmap y borrado) y copia de pantalla */
    pr_bp(f, 0x49, 16u | (8u << 10));
    pr_bp(f, 0x4A, 63u | (31u << 10));
    pr_bp(f, 0x4D, 8);
    pr_bp(f, 0x4B, PR_COPIA >> 5);
    pr_bp(f, 0x52, (6u << 4) | (2u << 15) | (1u << 9) | (1u << 11));
    pr_bp(f, 0x52, (1u << 14) | (1u << 11));
}

/* ---- FIFO al azar (semilla fija): órdenes válidas casi siempre, para el fuzz del traductor y del procesador de aurora ---- */
static uint32_t pr_azar(uint64_t* s) {
    *s = *s * UINT64_C(6364136223846793005) + UINT64_C(1442695040888963407);
    return (uint32_t)(*s >> 33);
}

static void pr_fifo_azar(PrFifo* f, uint64_t* s, uint32_t nordenes) {
    GxRegFile r;
    uint32_t k;
    memset(&r, 0, sizeof r);
    f->n = 0;
    for (k = 0; k < nordenes && f->n < sizeof f->b - 4096; k++) {
        uint32_t op = pr_azar(s) % 10, i;
        if (op == 0) { /* VCD: POS siempre; el resto al azar */
            uint32_t lo = (1u + pr_azar(s) % 3u) << 9 | (pr_azar(s) % 4u) << 11 | (pr_azar(s) % 4u) << 13 | (pr_azar(s) & 1u);
            uint32_t hi = pr_azar(s) & 0xFu;
            pr_cp(f, 0x50, lo), r.cp[0x50] = lo;
            pr_cp(f, 0x60, hi), r.cp[0x60] = hi;
        } else if (op == 1) { /* VAT al azar (formatos inválidos incluidos) */
            uint32_t v = pr_azar(s) & 7u, reg = 0x70u + 0x10u * (pr_azar(s) % 3u) + v, val = pr_azar(s) ^ (pr_azar(s) << 16);
            pr_cp(f, reg, val);
        } else if (op == 2) { /* base y paso de un array, dentro de la RAM */
            uint32_t a = pr_azar(s) % 16u;
            pr_cp(f, 0xA0 + a, (pr_azar(s) % 0x8000u) | (pr_azar(s) & 1u ? 0x80000000u : 0));
            pr_cp(f, 0xB0 + a, pr_azar(s) % 64u);
        } else if (op == 3) { /* XF al azar */
            uint32_t n = 1 + pr_azar(s) % 16u, zona = pr_azar(s) % 4u;
            uint32_t dir = zona == 0 ? pr_azar(s) % 0x100u : zona == 1 ? 0x400u + pr_azar(s) % 0x60u :
                           zona == 2 ? 0x500u + pr_azar(s) % 0x180u : 0x1000u + pr_azar(s) % 0x58u;
            pr8(f, 0x10), pr32(f, ((n - 1) << 16) | dir);
            for (i = 0; i < n; i++) pr32(f, pr_azar(s) & 1u ? 0x3F800000u : pr_azar(s));
        } else if (op == 4) { /* LOAD_INDX */
            pr_indx(f, pr_azar(s) % 4u, pr_azar(s) % 32u, 1 + pr_azar(s) % 16u, pr_azar(s) % 0x700u);
        } else if (op == 5) { /* BP al azar (texturas, TLUT, copias, pantalla y máscara incluidos) */
            static const uint8_t regs[] = {0x41, 0x42, 0x43, 0x49, 0x4A, 0x4B, 0x52, 0x64, 0x65, 0x80, 0x84,
                                           0x88, 0x94, 0x98, 0xA1, 0xA9, 0xB5, 0xB9, 0xFE, 0x00, 0x28, 0xC0};
            uint32_t reg = regs[pr_azar(s) % sizeof regs], v = pr_azar(s) & 0xFFFFFFu;
            if (reg == 0x94 || reg == 0xB5 || reg == 0x64 || reg == 0x4B) v = pr_azar(s) % (PR_RAM_TAM >> 5);
            if (reg == 0x65) v = (0x200u + 16u * (pr_azar(s) % 20u)) | ((1u + pr_azar(s) % 16u) << 10);
            if (reg == 0x43) v = (v & ~7u) | (pr_azar(s) % 6u); /* formato de píxel 6-7: no existe y aurora avisa */
            if (reg == 0x42 && ((v >> 9) & 3u) == 3u) v &= ~(1u << 10); /* subtipo 3 de cmode1: igual */
            pr_bp(f, reg, v);
        } else if (op == 6) {
            pr8(f, pr_azar(s) & 1u ? 0x00 : 0x48);
        } else { /* dibujo con el VCD/VAT actuales */
            uint32_t vat = pr_azar(s) % 8u, prim = 0x80u + 8u * (pr_azar(s) % 8u), n = pr_azar(s) % 9u, vsz;
            r.cp[0x70 + vat] = 0; /* el generador no sigue los VAT: se fijan aquí a algo conocido */
            pr_cp(f, 0x70 + vat, 0), pr_cp(f, 0x80 + vat, 0), pr_cp(f, 0x90 + vat, 0);
            GxVtxAttr at[GXDEC_NATTR];
            uint32_t v, a, j;
            vsz = gxdec_vtx(&r, vat, at);
            pr_dib(f, prim, vat, n);
            for (v = 0; v < n; v++)
                for (a = 0; a < GXDEC_NATTR; a++)
                    for (j = 0; j < at[a].tam; j++) /* índices pequeños (< 24, también los de 16 bits): caben en la RAM */
                        pr8(f, at[a].tipo == 3 && j % 2 == 0 ? 0 : pr_azar(s) % 24u);
            (void)vsz;
        }
    }
}

#endif
