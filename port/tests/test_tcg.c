/* RKO (29/09/26 21:45) — T5.40: celdas TCG de los menús en el port (game/tcg_upd.c: TCG_UpdateCellData y fn_80099110) con
 * las constantes de .sdata2 del DOL (arranque desde la ISO), una tabla de senos sintética (entrada k = k: se ve qué
 * entrada se lee) y las primitivas 2D portadas (tex2d.c: un objeto de 0x34 B por dibujo en su capa). Un frame = una
 * llamada (no hay retrollamadas diferidas: no hace falta avanzar el tiempo virtual):
 *   - color (unkA4): 1 = de A a B y se para, 2 ↔ 3 = ida y vuelta; mezcla por byte con división que trunca hacia 0;
 *     fuera de 1-3 no hace nada;
 *   - movimiento (unk1C): lineal, acelerando (los cuadrados se parten por 2 hasta ≤ 0x40000), frenando, velocidad con
 *     vuelta al borde (≤ el menor, > el mayor), acercamiento con paso de ±0.25 como mucho, Bézier y punto 3D de la zona
 *     extra; los bits con duración comparten el contador unk28 y se apagan al acabar;
 *   - escala y giro (unk20): lineal x+y / x / y, ida y vuelta (17 y 20), las formas raras de 18 y 19, giro por frame
 *     (con 0 ni suma ni normaliza), giros con duración normalizados a ±720; oscilaciones 8-10 con la entrada del seno
 *     ((182.04·fase + 2) & 0xFFFC: 45° → 2048, 90° → 4096, −90° → 12288);
 *   - unk0 bit 0 = ni anima ni dibuja, bit 1 = anima sin dibujar; la pausa solo para si el script tiene SG_FLAGS & 1
 *     (y se dibuja igual); filtros 0x10/4 del conjunto contra flags4 del menú; solo se recorren ncell celdas;
 *   - posición en pantalla con la del padre (+ su oscilación con 0x100), giro del padre (0x10000 de unk1C),
 *     oscilación a la posición / escala / giro y la escala arrastrada de la celda anterior con 0x100|0x200;
 *   - objeto 2D de la textura: capa |unk8| (negativa → 0x4000), tpl/tpl2/tpl3 por unk10, mezcla 0x300 → 0x26/0x46/0x36,
 *     0x400 → 0x8000, imagen/dato/unkC en +0x21..0x23, tamaño de la imagen con espejo, escala uniforme aparte o
 *     multiplicada, giro normalizado y color;
 *   - tipos especiales (0x20): 2 (rectángulo de fn_80099110, con el giro unk64 sumado dos veces como en el DOL),
 *     1 (rectángulo del vídeo 640×480 por la escala), 7 (oculto si la escena tiene 0x800000), 29 (nada);
 *     fn_80099110 directa: tamaño EC × F0 y giro sin normalizar. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boot.h"
#include "game/game.h"
#include "game/slib.h"
#include "game/tcgseq.h"
#include "guestmem.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)
#define U16(p, o) (((gu16*)((u8*)(p) + (o)))->v)
#define S16(p, o) (((gs16*)((u8*)(p) + (o)))->v)
#define U32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define S32(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define F32(p, o) (((gf32*)((u8*)(p) + (o)))->v)
#define IS5(a, b0, b1, b2, b3, b4) ((a)[0] == (b0) && (a)[1] == (b1) && (a)[2] == (b2) && (a)[3] == (b3) && (a)[4] == (b4))

void fn_80084FD4(void);
s32 load_texture(void* data, u16 id);
void fn_80099110(TcgCell* c, f32 sx, f32 sy, f32 rot);
extern u8 lbl_8022B140[], lbl_8022B168[];   /* búfer 2D del frame; registro de texturas + capas (head +0xC) */
extern gu32 lbl_802770FC;                   /* objeto 2D en curso */
extern gs32 lbl_802769B0, lbl_802769B4;     /* rectángulo del vídeo (fn_800CC4F4) */
extern GPTR(f32) lbl_8027703C;              /* tabla de senos (0x4000 entradas por vuelta) */
extern const gf32 lbl_802793A0, lbl_802793C8, lbl_802793CC;

/* RAM de consola libre tras el arranque */
#define CD_A    0x80900000u   /* _TCGCELLDATA */
#define SEQ_A   0x80900040u   /* _SEQ_T */
#define REG_A   0x80900100u   /* SREG_T del hilo 0 (SG_FLAGS; script en SG_SEQ + 8 = 0) */
#define VARS_A  0x80900200u   /* variables del script (CD()->tex) */
#define SCENE_A 0x80900300u   /* GameCfg.sceneWork */
#define TEXR_A  0x80900400u   /* registro de texturas: datos[4] y (+0x10) ids[4] */
#define TEX_A   0x80900500u   /* textura 0x21: +4 + 4·imagen → cabecera de la imagen */
#define IMG_A   0x80900600u   /* imagen 1: ancho +0xC, alto +0x10 */
#define SIN_A   0x80910000u
#define CELLS_A 0x80920000u
#define EXTRA_A 0x80930000u   /* 0x68 B por celda: +4 punto 3D, +0x1C origen, +0x28 destino */
#define ARENA_A 0x80A00000u

#define TEX1 (0x21 << 24 | 1 << 16)   /* unk4: textura 0x21, imagen 1 (64 × 32) */
#define LAYER(l) U32(lbl_8022B168, 0xC + (l) * 4)
#define NOBJ() U32(lbl_8022B140, 0xC)
#define EX(i, o) F32((u8*)gmem_host(EXTRA_A) + (i) * 0x68, o)

static _SEQ_T* seq;
static SREG_T* reg;
static _TCGCELLDATA* cd;
static TcgCell* cell;

static void arena_reset(void) {
    U32(lbl_8022B140, 0) = ARENA_A;
    U32(lbl_8022B140, 4) = ARENA_A;
    U32(lbl_8022B140, 8) = 0;
    U32(lbl_8022B140, 0xC) = 0;
    fn_80084FD4();
}

/* primer objeto 2D de la capa l (NULL si no hay) */
static u8* obj(int l) { return LAYER(l) ? (u8*)gmem_host(LAYER(l)) : NULL; }

/* n celdas limpias: sin textura, sin padre, escala 100 %, blanco; capas vacías */
static void reset(u32 n) {
    memset(gmem_host(CELLS_A), 0, n * sizeof(TcgCell));
    memset(gmem_host(EXTRA_A), 0, n * 0x68);
    for (u32 i = 0; i < n; i++) {
        cell[i].unk4 = -1;
        cell[i].unk18 = -1;
        cell[i].unkC0 = -1;
        cell[i].unk98 = 100;
        cell[i].unk9C = 100;
    }
    cd->ncell = n;
    arena_reset();
}

static void run(int n) {
    while (n-- > 0) TCG_UpdateCellData(seq);
}

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    setenv("SCON4_UNIMPL", "tolerant", 1);   /* texto y tipos especiales (fn_800D8D50…) siguen sin portar */
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;
    u8* o;

    /* constantes del DOL que usa la TU */
    CHECK(lbl_802793A0.v == 100.0f && lbl_802793CC.v == 0.25f && lbl_802793C8.v > 182.04f && lbl_802793C8.v < 182.05f);

    memset(gmem_host(CD_A), 0, 0x800);
    seq = (_SEQ_T*)gmem_host(SEQ_A);
    reg = (SREG_T*)gmem_host(REG_A);
    cd = (_TCGCELLDATA*)gmem_host(CD_A);
    cell = (TcgCell*)gmem_host(CELLS_A);
    seq->reg = REG_A;
    cd->tex = VARS_A;
    cd->ntex = 8;
    cd->cells = CELLS_A;
    cd->extra = EXTRA_A;
    set_lpCTD(cd);
    gf32* sn = (gf32*)gmem_host(SIN_A);
    for (int k = 0; k < 0x4000; k++) sn[k].v = (f32)k;
    GV(lbl_8027703C) = SIN_A;
    U16(lbl_8022B168, 0) = 4;
    U16(lbl_8022B168, 2) = 0;
    U32(lbl_8022B168, 4) = TEXR_A;
    U32(lbl_8022B168, 8) = TEXR_A + 0x10;
    U32(gmem_host(TEX_A), 8) = IMG_A;
    S32(gmem_host(IMG_A), 0xC) = 64;
    S32(gmem_host(IMG_A), 0x10) = 32;
    CHECK(load_texture(gmem_host(TEX_A), 0x21) == 0);
    lbl_80222FB0.value = 0;
    lbl_802233A8.flags4 = 0;
    lbl_8022342C.padQueue = 0;
    lbl_802261D8.sceneWork = 0;

    /* ---- color (unkA4) ---- */
    reset(4);
    cell[0].unkA4 = 1; cell[0].unkAC = 4; cell[0].unkB4 = 256; cell[0].unkB8 = 0x10203040; cell[0].unkBC = 0x90A0B0C0;
    cell[1].unkA4 = 2; cell[1].unkAC = 2; cell[1].unkB4 = 256; cell[1].unkB8 = 0; cell[1].unkBC = 0x80808080;
    cell[2].unkA4 = 1; cell[2].unkAC = 3; cell[2].unkB4 = 255; cell[2].unkB8 = 0xFF00FF00; cell[2].unkBC = 0x00FF00FF;
    cell[3].unkA4 = 4; cell[3].unkAC = 5;
    run(1);
    CHECK(cell[0].unkA8 == 1 && (u32)cell[0].unkC0 == 0x30405060u);   /* ¼ del camino */
    CHECK((u32)cell[1].unkC0 == 0x40404040u);
    CHECK((u32)cell[2].unkC0 == 0xAB54AB54u);   /* mezcla 85: 255 − 84.67 → 171 (hacia 0; hacia −∞ daría 170) */
    CHECK(cell[3].unkA8 == 0 && cell[3].unkC0 == -1);
    run(3);
    CHECK(cell[0].unkA4 == 1 && (u32)cell[0].unkC0 == 0x90A0B0C0u);
    CHECK(cell[1].unkA4 == 3 && cell[1].unkA8 == 1 && (u32)cell[1].unkC0 == 0x40404040u);   /* vuelta: de B a A */
    run(1);
    CHECK(cell[0].unkA4 == 0 && cell[0].unkA8 == 4 && (u32)cell[0].unkC0 == 0x90A0B0C0u);
    CHECK(cell[1].unkA8 == 2 && cell[1].unkC0 == 0);
    run(1);
    CHECK(cell[1].unkA4 == 2 && cell[1].unkA8 == 0);

    /* ---- movimiento (unk1C) ---- */
    reset(9);
    cell[0].unk1C = 1 << 1; cell[0].unk2C = 4; cell[0].unk48 = 10; cell[0].unk4C = 100; cell[0].unk50 = 50;
    cell[1].unk1C = 1 << 2; cell[1].unk2C = 4; cell[1].unk4C = 100;
    cell[2].unk1C = 1 << 3; cell[2].unk2C = 4; cell[2].unk4C = 100;
    cell[3].unk1C = 1 << 4; cell[3].x = 80; cell[3].y = 20; cell[3].unk4C = 100; cell[3].unk50 = 100;
    cell[3].unk5C = 30; cell[3].unk60 = -40;
    cell[4].unk1C = 1 << 5; cell[4].y = 20; cell[4].unk4C = 10; cell[4].unk50 = 10; cell[4].unk30 = 0.5f;
    cell[5].unk1C = 1 << 6; cell[5].unk2C = 2; cell[5].unk54 = 100; cell[5].unk4C = 100; cell[5].unk50 = 100;
    cell[6].unk1C = 1 << 7; cell[6].unk2C = 4;
    cell[7].unk1C = 1 << 8; cell[7].unk2C = 4;
    for (int k = 0; k < 3; k++) {
        EX(6, 0x1C + 4 * k) = 10.0f * k;
        EX(6, 0x28 + 4 * k) = 100.0f + 10.0f * k;
        EX(7, 0x28 + 4 * k) = 16.0f * (k + 1);
    }
    cell[8].unk1C = (1 << 1) | (1 << 7); cell[8].unk2C = 4; cell[8].unk4C = 100;
    EX(8, 0x28) = 100;
    run(1);
    CHECK(cell[0].unk28 == 1 && cell[0].x == 25.0f && cell[0].y == 20.0f);
    CHECK(cell[1].x == 6.25f && cell[2].x == 43.75f);                   /* (1/4)² y 100 − (3/4)²·100 */
    CHECK(cell[3].x == 10.0f && cell[3].y == 80.0f);                    /* 110 > 100 → −100; −20 ≤ 0 → +100 */
    CHECK(cell[4].x == 5.25f && cell[4].y == 14.75f);                   /* 5 y 15, y un paso de 0.25 hacia 10 */
    CHECK(cell[5].x == 75.0f && cell[5].y == 25.0f);                    /* Bézier en t = 0.5 */
    CHECK(EX(6, 4) == 25.0f && EX(6, 8) == 35.0f && EX(6, 0xC) == 45.0f && cell[6].x == 0.0f);
    CHECK(EX(7, 4) == 1.0f && EX(7, 8) == 2.0f && EX(7, 0xC) == 3.0f);
    CHECK(cell[8].unk28 == 2 && cell[8].x == 25.0f && EX(8, 4) == 50.0f);   /* contador compartido: +1 por bit */
    run(1);
    CHECK(cell[0].x == 50.0f && cell[0].y == 30.0f && cell[1].x == 25.0f && cell[2].x == 75.0f);
    CHECK(cell[3].x == 40.0f && cell[3].y == 40.0f);
    CHECK(cell[5].x == 100.0f && cell[5].y == 100.0f && cell[5].unk1C == 0x40);
    CHECK(cell[8].unk28 == 4 && cell[8].x == 75.0f && EX(8, 4) == 100.0f);
    run(1);
    CHECK(cell[3].x == 70.0f && cell[3].y == 100.0f);   /* 0 ≤ 0: también vuelve */
    CHECK(cell[5].unk1C == 0 && cell[8].unk1C == 0);
    run(1);
    CHECK(cell[3].x == 100.0f && cell[3].y == 60.0f);   /* 100 no pasa de 100 */
    CHECK(cell[0].unk28 == 4 && cell[0].x == 100.0f && cell[0].y == 50.0f && cell[0].unk1C == 2);
    CHECK(cell[1].x == 100.0f && cell[2].x == 100.0f);
    CHECK(EX(6, 4) == 100.0f && EX(6, 0xC) == 120.0f && EX(7, 0xC) == 48.0f);
    run(1);
    CHECK(cell[0].unk1C == 0 && cell[1].unk1C == 0 && cell[2].unk1C == 0 && cell[6].unk1C == 0 && cell[7].unk1C == 0);
    CHECK(cell[0].unk28 == 4 && cell[0].x == 100.0f);
    CHECK(cell[3].unk1C == 0x10 && cell[4].unk1C == 0x20);   /* sin duración: siguen */

    /* acelerando con 1000 frames: 10⁶ se parte dos veces (250000) y t² con él */
    reset(1);
    cell[0].unk1C = 1 << 2; cell[0].unk2C = 1000; cell[0].unk4C = 100;
    run(1);
    CHECK(cell[0].unk28 == 1 && cell[0].x == 0.0f);   /* 1 >> 2 = 0 */
    run(499);
    CHECK(cell[0].x == 25.0f);                        /* 62500 / 250000 */
    run(500);
    CHECK(cell[0].unk28 == 1000 && cell[0].x == 100.0f && cell[0].unk1C == 4);

    /* ---- unk0, pausa, filtros y ncell ---- */
    reset(3);
    for (int i = 0; i < 3; i++) {
        cell[i].unk1C = 1 << 1; cell[i].unk2C = 4; cell[i].unk4C = 100;
        cell[i].unk4 = TEX1; cell[i].unk8 = i;
        cell[i].unk3C = -1.0f;
    }
    cell[0].unk0 = 1;
    cell[1].unk0 = 2;
    run(1);
    CHECK(cell[0].unk28 == 0 && cell[0].unk3C == -1.0f && obj(0) == NULL);
    CHECK(cell[1].unk28 == 1 && cell[1].x == 25.0f && cell[1].unk3C == -1.0f && obj(1) == NULL);
    CHECK(cell[2].unk28 == 1 && cell[2].unk3C == 25.0f && obj(2) != NULL && NOBJ() == 1);
    reg->r[SG_FLAGS] = 1;   /* el script se para con la pausa */
    lbl_80222FB0.value = 8;
    arena_reset();
    run(1);
    CHECK(cell[1].unk28 == 1 && cell[2].unk28 == 1 && NOBJ() == 1);   /* quietas, pero se dibuja */
    lbl_80222FB0.value = 0;
    run(1);
    CHECK(cell[2].unk28 == 2);
    reg->r[SG_FLAGS] = 0;
    lbl_80222FB0.value = 8;
    run(1);
    CHECK(cell[2].unk28 == 3);
    lbl_80222FB0.value = 0;

    reset(1);
    cell[0].unk4 = TEX1; cell[0].unk1C = 1 << 1; cell[0].unk2C = 4; cell[0].unk4C = 100;
    memset(gmem_host(CELLS_A + sizeof(TcgCell)), 0, sizeof(TcgCell));   /* celda 1: fuera de ncell */
    cell[1].unk4 = -1; cell[1].unk18 = -1; cell[1].unk1C = 1 << 1; cell[1].unk2C = 4; cell[1].unk4C = 100;
    cd->unk10 = 0x10;
    run(1);
    CHECK(NOBJ() == 0 && cell[0].unk28 == 1 && cell[1].unk28 == 0);   /* se anima, no se dibuja */
    lbl_802233A8.flags4 = 0x10;
    run(1);
    CHECK(NOBJ() == 1);
    cd->unk10 = 0x14;
    arena_reset();
    run(1);
    CHECK(NOBJ() == 0);
    lbl_802233A8.flags4 = 0x14;
    run(1);
    CHECK(NOBJ() == 1 && cell[1].unk28 == 0);
    cd->unk10 = 0;
    lbl_802233A8.flags4 = 0;

    /* ---- escala y giro (unk20): 5 frames ---- */
    reset(13);
    cell[0].unk20 = 1 << 1; cell[0].unk80 = 4; cell[0].unk88 = 100; cell[0].unk90 = 200;
    cell[1].unk20 = 1 << 2; cell[1].unk80 = 2; cell[1].unk88 = 100; cell[1].unk90 = 50;
    cell[2].unk20 = 1 << 3; cell[2].unk84 = 2; cell[2].unk8C = 100; cell[2].unk94 = 300;
    cell[3].unk20 = 1 << 4; cell[3].unk64 = 500; cell[3].unk68 = 300;
    cell[4].unk20 = 1 << 4; cell[4].unk64 = 1000;
    cell[5].unk20 = 1 << 12; cell[5].unk6C = 90; cell[5].unk74 = 3;
    cell[6].unk20 = 1 << 12; cell[6].unk68 = 700; cell[6].unk6C = 800; cell[6].unk74 = 1;
    cell[7].unk20 = 1 << 13; cell[7].unk6C = 90; cell[7].unk74 = 2;
    cell[8].unk20 = 1 << 14; cell[8].unk6C = 90; cell[8].unk74 = 2;
    for (int i = 9; i < 13; i++) {
        cell[i].unk20 = 1 << (i + 8);   /* 17, 18, 19, 20 */
        cell[i].unk80 = 4; cell[i].unk88 = 100; cell[i].unk90 = 200;
    }
    cell[12].unk84 = 6; cell[12].unk8C = 0; cell[12].unk94 = 30;
    s32 v98[13][5], v9C[13][5];
    f32 v64[13][5];
    for (int f = 0; f < 5; f++) {
        run(1);
        for (int i = 0; i < 13; i++) {
            v98[i][f] = cell[i].unk98;
            v9C[i][f] = cell[i].unk9C;
            v64[i][f] = cell[i].unk64;
        }
        if (f == 0) CHECK(cell[10].unk78 == 2 && cell[11].unk78 == 2);   /* 18 y 19: dos frames por frame */
    }
    CHECK(IS5(v98[0], 125, 150, 175, 200, 200) && IS5(v9C[0], 125, 150, 175, 200, 200) && cell[0].unk20 == 2);
    CHECK(IS5(v98[1], 75, 50, 50, 50, 50) && IS5(v9C[1], 100, 100, 100, 100, 100));
    CHECK(IS5(v98[2], 100, 100, 100, 100, 100) && IS5(v9C[2], 200, 300, 300, 300, 300));
    CHECK(IS5(v64[3], 80.0f, 380.0f, 680.0f, 260.0f, 560.0f));   /* +300 normalizado a ±720 */
    CHECK(IS5(v64[4], 1000.0f, 1000.0f, 1000.0f, 1000.0f, 1000.0f));   /* giro 0: ni suma ni normaliza */
    CHECK(IS5(v64[5], 30.0f, 60.0f, 90.0f, 90.0f, 90.0f) && cell[5].unk70 == 3 && cell[5].unk20 == 0x1000);
    CHECK(IS5(v64[6], 80.0f, 80.0f, 80.0f, 80.0f, 80.0f));       /* 800 → 80 */
    CHECK(IS5(v64[7], 22.5f, 90.0f, 90.0f, 90.0f, 90.0f));       /* acelerando */
    CHECK(IS5(v64[8], 67.5f, 90.0f, 90.0f, 90.0f, 90.0f));       /* frenando */
    CHECK(IS5(v98[9], 150, 200, 150, 100, 150) && IS5(v9C[9], 150, 200, 150, 100, 150));   /* 17: ida y vuelta */
    CHECK(cell[9].unk78 == 1 && cell[9].unk88 == 100 && cell[9].unk90 == 200);
    CHECK(IS5(v98[10], 125, 175, 200, 200, 200) && IS5(v9C[10], 125, 175, 200, 200, 200) && cell[10].unk20 == 0);
    CHECK(IS5(v98[11], 125, 200, 200, 200, 200) && IS5(v9C[11], 125, 200, 200, 200, 200) && cell[11].unk20 == 0);
    CHECK(IS5(v98[12], 150, 200, 150, 100, 150) && IS5(v9C[12], 10, 20, 30, 20, 10));   /* 20: x e y aparte */

    /* ---- oscilaciones (bits 8-10) y su efecto en el dibujo; una capa por celda ---- */
    reset(5);
    /* 0: posición (0x100): fase x 45° (amplitud 1/256, se reduce a la mitad), fase y 90° (1/128) */
    cell[0].unk20 = 1 << 8; cell[0].unk4 = TEX1; cell[0].unk8 = 0; cell[0].x = 100; cell[0].y = 50;
    cell[0].unkDC = 45; cell[0].unkCC = 1.0f / 256; cell[0].unkE4 = 0.5f;
    cell[0].unkE0 = 90; cell[0].unkD0 = 1.0f / 128; cell[0].unkE8 = 1.0f;
    /* 1: escala (0x200): x 90° → 50, y −90° → 3: 1.5 × 1.03, no uniforme (tamaño multiplicado, sin escala aparte) */
    cell[1].unk20 = 1 << 9; cell[1].unk4 = TEX1; cell[1].unk8 = 1;
    cell[1].unkDC = 90; cell[1].unkCC = 50.0f / 4096; cell[1].unkE4 = 1.0f;
    cell[1].unkE0 = -90; cell[1].unkD0 = 1.0f / 4096; cell[1].unkE8 = 1.0f;
    /* 2: giro (0x400, solo x): 700 + 50 → 30 */
    cell[2].unk20 = 1 << 10; cell[2].unk4 = TEX1; cell[2].unk8 = 2; cell[2].unk64 = 700;
    cell[2].unkDC = 90; cell[2].unkCC = 50.0f / 4096; cell[2].unkE4 = 2.0f;
    cell[2].unkE0 = 90; cell[2].unkD0 = 1.0f; cell[2].unkC8 = -1.0f;
    /* 3: escala uniforme 200 %; 4: 0x100|0x200 con oscilación nula → escala de la 3 arrastrada: (100 + 2) / 100 */
    cell[3].unk4 = TEX1; cell[3].unk8 = 3; cell[3].unk98 = 200; cell[3].unk9C = 200;
    cell[4].unk20 = (1 << 8) | (1 << 9); cell[4].unk4 = TEX1; cell[4].unk8 = 4;
    run(1);
    CHECK(cell[0].unkD4 == 45.0f && cell[0].unkC4 == 8.0f && cell[0].unkC8 == 32.0f && cell[0].unkCC == 1.0f / 512);
    CHECK(cell[0].unk3C == 108.0f && cell[0].unk40 == 82.0f);
    o = obj(0);
    CHECK(o && S16(o, 0xA) == 108 && S16(o, 0xC) == 82 && F32(o, 0x24) == 1.0f);
    CHECK(cell[1].unkC4 == 50.0f && cell[1].unkC8 == 3.0f);   /* −90° = entrada 12288 (¾ de la tabla) */
    o = obj(1);
    CHECK(o && S16(o, 0x12) == 96 && S16(o, 0x14) == 32 && F32(o, 0x24) == 1.0f);
    CHECK(cell[2].unkC4 == 50.0f && cell[2].unkCC == 100.0f / 4096 && cell[2].unkD8 == 0.0f && cell[2].unkC8 == -1.0f);
    o = obj(2);
    CHECK(o && F32(o, 0x30) == 30.0f && F32(o, 0x24) == 1.0f);
    o = obj(3);
    CHECK(o && F32(o, 0x24) == 2.0f && F32(o, 0x30) == 0.0f);
    o = obj(4);
    CHECK(o && F32(o, 0x24) == 102.0f / 100.0f);

    /* ---- padre: la hija suma la posición en pantalla del padre (+ su oscilación con 0x100) y su giro (0x10000) ---- */
    reset(3);
    cell[0].x = 100; cell[0].y = 50; cell[0].unk64 = 40;
    cell[0].unk20 = 1 << 8; cell[0].unkDC = 45; cell[0].unkCC = 1.0f / 256; cell[0].unkE4 = 1.0f;
    cell[0].unkE0 = 90; cell[0].unkD0 = 1.0f / 128; cell[0].unkE8 = 1.0f;
    cell[1].unk18 = 0; cell[1].x = 10; cell[1].y = 20; cell[1].unk1C = 0x10000; cell[1].unk64 = 5;
    cell[1].unk4 = TEX1; cell[1].unk8 = 1;
    cell[2].unk18 = 0; cell[2].unk64 = 5; cell[2].unk4 = TEX1; cell[2].unk8 = 2;
    run(1);
    CHECK(cell[0].unk3C == 100.0f && cell[0].unk40 == 50.0f);   /* sin textura ni texto: no se aplica la suya */
    CHECK(cell[1].unk3C == 118.0f && cell[1].unk40 == 102.0f && cell[1].unk64 == 40.0f);
    o = obj(1);
    CHECK(o && S16(o, 0xA) == 118 && S16(o, 0xC) == 102 && F32(o, 0x30) == 40.0f);
    CHECK(cell[2].unk3C == 108.0f && cell[2].unk40 == 82.0f && cell[2].unk64 == 5.0f);
    o = obj(2);
    CHECK(o && F32(o, 0x30) == 5.0f && NOBJ() == 2);

    /* ---- objeto 2D de la textura ---- */
    reset(3);
    cell[0].unk4 = TEX1 | 0x5A07; cell[0].unk8 = 3; cell[0].unkC = 0x142; cell[0].x = 100.7f; cell[0].y = 50.2f;
    cell[0].unk98 = 150; cell[0].unk9C = 150; cell[0].unk64 = 30; cell[0].unkC0 = 0x11223344;
    cell[1].unk4 = TEX1; cell[1].unk8 = -2; cell[1].unkC = 0x700; cell[1].unk10 = 8 | 1;
    cell[1].unk98 = 200; cell[1].unk9C = 50;
    cell[2].unk4 = TEX1; cell[2].unk8 = 4; cell[2].unkC = 0x200; cell[2].unk10 = 4 | 3; cell[2].unk64 = -1000;
    run(1);
    o = obj(3);   /* tpl2 (centrada), mezcla 0x100 → 0x26, escala uniforme 1.5 aparte */
    CHECK(o && U32(o, 0) == 0 && U32(o, 4) == (0x100 | 0x26 | 0x800) && S16(o, 0x10) == 0x21);
    CHECK(o && o[0x21] == 1 && o[0x22] == 0x07 && o[0x23] == 0x42 && S16(o, 0xA) == 100 && S16(o, 0xC) == 50);
    CHECK(o && S16(o, 0x12) == 64 && S16(o, 0x14) == 32 && F32(o, 0x24) == 1.5f && F32(o, 0x30) == 30.0f);
    CHECK(o && U32(o, 0x18) == 0x11223344u);
    o = obj(2);   /* capa −2: tpl3 (esquina), 0x4000, 0x8000, 0x36; 2 × 0.5 multiplicado y espejo en x */
    CHECK(o && U32(o, 4) == (0x10000 | 0x4000 | 0x8000 | 0x36 | 0x800) && o[0x23] == 0);
    CHECK(o && S16(o, 0x12) == -128 && S16(o, 0x14) == 16 && F32(o, 0x24) == 1.0f && U32(o, 0x18) == 0xFFFFFFFFu);
    o = obj(4);   /* tpl (sin flags), 0x46, espejo en los dos ejes, −1000 → −280 */
    CHECK(o && U32(o, 4) == (0x46 | 0x800) && S16(o, 0x12) == -64 && S16(o, 0x14) == -32 && F32(o, 0x30) == -280.0f);
    CHECK(NOBJ() == 3 && lbl_802770FC.v == 0);

    /* ---- tipos especiales (0x20 de unk20; tipo en unk14) ---- */
    reset(4);
    cell[0].unk20 = 0x20; cell[0].unk14 = 2; cell[0].unk8 = -5; cell[0].unkC = 0x200;
    cell[0].unkEC = 40; cell[0].unkF0 = 30; cell[0].x = 20; cell[0].y = 30; cell[0].unk64 = 10;
    cell[1].unk20 = 0x20; cell[1].unk14 = 7; cell[1].unk4 = TEX1; cell[1].unk8 = 6;
    cell[2].unk20 = 0x20; cell[2].unk14 = 29; cell[2].unk4 = TEX1; cell[2].unk8 = 7;
    cell[3].unk20 = 0x20; cell[3].unk14 = 1; cell[3].unk98 = 50; cell[3].unk9C = 50;
    lbl_802769B0.v = -1;
    lbl_802769B4.v = -1;
    run(1);
    o = obj(5);   /* tipo 2: rectángulo sin textura EC × F0 en la capa 5 */
    CHECK(o && U32(o, 0) == 0 && U32(o, 4) == (0x100 | 0x4000 | 0x46 | 0x800) && S16(o, 0x10) == 0);
    CHECK(o && S16(o, 0xA) == 20 && S16(o, 0xC) == 30 && S16(o, 0x12) == 40 && S16(o, 0x14) == 30);
    /* el giro sale 2·unk64: el llamador ya pasa unk64 + rot y fn_80099110 le vuelve a sumar unk64 (así en el DOL) */
    CHECK(o && F32(o, 0x24) == 1.0f && F32(o, 0x30) == 20.0f && U32(o, 0x18) == 0xFFFFFFFFu);
    CHECK(obj(6) != NULL && obj(7) == NULL && NOBJ() == 2);   /* 7 sin escena: textura; 29: nada */
    CHECK(lbl_802769B0.v == 320 && lbl_802769B4.v == 240);    /* tipo 1: 640 × 480 por la escala 0.5 */
    lbl_802261D8.sceneWork = SCENE_A;
    U32(gmem_host(SCENE_A), 0) = 0x00800000;
    arena_reset();
    run(1);
    CHECK(obj(6) == NULL && obj(5) != NULL);
    U32(gmem_host(SCENE_A), 0) = 0xFF7FFFFF;
    arena_reset();
    run(1);
    CHECK(obj(6) != NULL);
    lbl_802261D8.sceneWork = 0;

    /* ---- fn_80099110 directa: EC × F0 por la escala (no uniforme) y giro unk64 + rot sin normalizar ---- */
    reset(1);
    cell[0].unk8 = 1; cell[0].unkC = 0x100; cell[0].unkEC = 10; cell[0].unkF0 = 20;
    cell[0].unk3C = 5.9f; cell[0].unk40 = -3.9f; cell[0].unk64 = 700; cell[0].unkC0 = 0x01020304;
    fn_80099110(&cell[0], 2.0f, 0.5f, 100.0f);
    o = obj(1);
    CHECK(o && U32(o, 4) == (0x100 | 0x26 | 0x800) && S16(o, 0xA) == 5 && S16(o, 0xC) == -3);
    CHECK(o && S16(o, 0x12) == 20 && S16(o, 0x14) == 10 && F32(o, 0x24) == 1.0f && F32(o, 0x30) == 800.0f);
    CHECK(o && U32(o, 0x18) == 0x01020304u && lbl_802770FC.v == 0 && NOBJ() == 1);

    printf("test_tcg: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
