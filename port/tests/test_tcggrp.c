/* RKO (30/09/26 07:20) — T5.41: grupos 0x38, 0x39, 0x3A y 0x3C de la VM SEQ en el port (seq_cmdtcg.c), con el mismo andamiaje
 * que test_tcg37.c (celdas, variables y zona extra en RAM de consola con un patrón; se comprueban los campos escritos,
 * el pc devuelto y que NADA más cambie):
 *   - 0x38 movimientos: 0x00 lineal / 0x02 frenando (origen = posición, destino, frames, bits de unk1C), 0x80 punto 3D
 *     de la zona extra (origen = punto actual, destino, bit 0x80);
 *   - 0x3A color: 0x00 animación del color en curso a w, 0x01 color fijo, 0x08 color fijo en un rango;
 *   - 0x3C variables: 0x00 asignar, 0x01 sumar, 0x06 divw (también /0: semántica de Gekko, sin SIGFPE), 0x07 resto,
 *     0x08 var[b + c] = a, operando que es otro id de variable, 0x0D sumar con vuelta, subopcode inexistente (pc + 3);
 *   - 0x39 celdas: 0x0B (el del arranque 390B0000 1E 20: tipo especial + dato EC), 0x03 ángulo/giro, 0x17 escala fija,
 *     0x22 quitar texto y tipo especial, 0x80 (el asm avanza solo 2 palabras);
 *   - 0x34 (T5.42) sistema 2D: 0x0D flags del texto en curso (fijar / poner / quitar / nada, operandos por SEQ_RegCMD2),
 *     0x0C palabra cruda, 0x0B reinicio (sin efecto si ya está arrancado);
 *   - SEQ_CmdMEM (T5.43): memset/memcpy con n en la pila del hilo, que se saca; liberar 0 no hace nada;
 *   - 0x22 (T5.44, RKO 30/09/26 16:19) cámara: 0x0E mitades s16 con paso 0x10, 0x17 palabra, 0x19 copia de 3 floats, 0x10
 *     espera (NULL) mientras +0x50 tenga algún bit de p[0]. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boot.h"
#include "game/tcgseq.h"
#include "guestmem.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)
#define U32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define S32(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define F32(p, o) (((gf32*)((u8*)(p) + (o)))->v)

typedef seqw* (*Group)(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_38(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_39(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_3A(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_3C(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_34(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* SEQ_CmdMEM__FP6_SEQ_TP6SREG_TPUi(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_22(_SEQ_T* seq, SREG_T* r, seqw* pc);
extern gu32 lbl_80277108;   /* texto 2D en curso (tex2d.c) */
extern gs32 lbl_802770F4;   /* sistema 2D arrancado (gfx2d.c) */

/* RAM de consola libre tras el arranque */
#define CD_A    0x80900000u   /* _TCGCELLDATA */
#define SEQ_A   0x80900040u   /* _SEQ_T */
#define REG_A   0x80900100u   /* SREG_T[2]: hilo 0 (globales) y hilo 1 (el que ejecuta) */
#define VARS_A  0x80900200u   /* variables del script (CD()->tex) */
#define PROG_A  0x80910000u   /* palabras del script */
#define CELLS_A 0x80920000u
#define EXTRA_A 0x80930000u   /* 0x68 B por celda */
#define NCELL   0x20
#define NVAR    0x40
#define CSZ     ((int)sizeof(TcgCell))

static _SEQ_T* seq;
static SREG_T* glob;
static SREG_T* thr;
static _TCGCELLDATA* cd;
static TcgCell* cell;
static gs32* var;
static seqw* P;   /* primera palabra del programa en curso */

/* copia de antes de cada subopcode y palabras que pueden cambiar */
static u8 s_cell[NCELL * 0xF4], s_var[NVAR * 4], s_ex[NCELL * 0x68];
static u8 a_cell[NCELL * 0xF4 / 4], a_var[NVAR], a_ex[NCELL * 0x68 / 4];
#define EX(i) ((u8*)gmem_host(EXTRA_A) + (i) * 0x68)

static void snap(void) {
    memcpy(s_cell, gmem_host(CELLS_A), sizeof s_cell);
    memcpy(s_var, gmem_host(VARS_A), sizeof s_var);
    memcpy(s_ex, gmem_host(EXTRA_A), sizeof s_ex);
    memset(a_cell, 0, sizeof a_cell);
    memset(a_var, 0, sizeof a_var);
    memset(a_ex, 0, sizeof a_ex);
}

/* celdas lo..hi: pueden cambiar los desplazamientos de offs (terminada en -1; NULL = la celda entera) */
static void allow_cells(int lo, int hi, const int* offs) {
    for (int i = lo; i <= hi; i++) {
        if (offs == NULL) {
            for (int w = 0; w < CSZ / 4; w++) a_cell[i * CSZ / 4 + w] = 1;
        } else {
            for (int k = 0; offs[k] >= 0; k++) a_cell[(i * CSZ + offs[k]) / 4] = 1;
        }
    }
}
static void allow_ex(int i, const int* offs) {
    for (int k = 0; offs[k] >= 0; k++) a_ex[(i * 0x68 + offs[k]) / 4] = 1;
}
#define ALLOW(i, ...) allow_cells(i, i, (const int[]){__VA_ARGS__, -1})
#define ALLOWR(lo, hi, ...) allow_cells(lo, hi, (const int[]){__VA_ARGS__, -1})
#define ALLOWX(i, ...) allow_ex(i, (const int[]){__VA_ARGS__, -1})

static int cmp_region(const char* name, const u8* now, const u8* was, const u8* allow, int nw, int stride) {
    int ok = 1;
    for (int w = 0; w < nw; w++) {
        if (!allow[w] && memcmp(now + w * 4, was + w * 4, 4) != 0) {
            fprintf(stderr, "  cambio inesperado: %s %d +0x%X\n", name, w * 4 / stride, w * 4 % stride);
            ok = 0;
        }
    }
    return ok;
}

/* ¿solo han cambiado las palabras permitidas? */
static int same(void) {
    int ok = cmp_region("celda", gmem_host(CELLS_A), s_cell, a_cell, NCELL * CSZ / 4, CSZ);
    ok &= cmp_region("variable", gmem_host(VARS_A), s_var, a_var, NVAR, 4);
    ok &= cmp_region("extra", gmem_host(EXTRA_A), s_ex, a_ex, NCELL * 0x68 / 4, 0x68);
    return ok;
}

static void load(const u32* w, int n) {
    gu32* p = (gu32*)gmem_host(PROG_A);
    for (int k = 0; k < n; k++) p[k].v = w[k];
    P = (seqw*)p;
}

/* un subopcode: programa en PROG_A, copia de antes y llamada */
static Group grp;
static seqw* op(const u32* w, int n) {
    load(w, n);
    snap();
    return grp(seq, thr, P);
}
#define OP(...) op((const u32[]){__VA_ARGS__}, (int)(sizeof((const u32[]){__VA_ARGS__}) / 4))

/* patrón: palabra = 0xC0000000 | celda << 16 | desplazamiento (no cae en 0x7FFFFF00-0x7FFFFFFF) */
static void fill(void) {
    for (int i = 0; i < NCELL; i++) {
        for (int o = 0; o < CSZ; o += 4) U32(&cell[i], o) = 0xC0000000u | (u32)i << 16 | (u32)o;
        for (int o = 0; o < 0x68; o += 4) U32(EX(i), o) = 0xE0000000u | (u32)i << 16 | (u32)o;
    }
    for (int k = 0; k < NVAR; k++) var[k].v = 0x5000 + k;
}

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    setenv("SCON4_UNIMPL", "tolerant", 1);
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;
    seqw* r;

    memset(gmem_host(CD_A), 0, 0x300);
    seq = (_SEQ_T*)gmem_host(SEQ_A);
    glob = (SREG_T*)gmem_host(REG_A);
    thr = glob + 1;
    cd = (_TCGCELLDATA*)gmem_host(CD_A);
    cell = (TcgCell*)gmem_host(CELLS_A);
    var = (gs32*)gmem_host(VARS_A);
    seq->reg = REG_A;
    seq->nthreads = 2;
    cd->tex = VARS_A;
    cd->ntex = NVAR;
    cd->cells = CELLS_A;
    cd->ncell = NCELL;
    cd->extra = EXTRA_A;
    set_lpCTD(cd);
    fill();

    /* ---- 0x38: movimientos ---- */
    grp = seq_opcode_group_38;
    cell[6].x = 10.0f;
    cell[6].y = 5.0f;
    r = OP(0x38000000, 6, 100, (u32)-20, 30);
    CHECK(r == P + 5);
    CHECK(F32(&cell[6], 0x44) == 10.0f && F32(&cell[6], 0x48) == 5.0f);
    CHECK(F32(&cell[6], 0x4C) == 100.0f && F32(&cell[6], 0x50) == -20.0f);
    CHECK(S32(&cell[6], 0x2C) == 30 && S32(&cell[6], 0x28) == 0 && cell[6].unk1C == 2);
    ALLOW(6, 0x44, 0x48, 0x4C, 0x50, 0x2C, 0x28, 0x1C);
    CHECK(same());
    r = OP(0x38020000, 6, 1, 2, 3);
    CHECK(r == P + 5 && cell[6].unk1C == 8 && F32(&cell[6], 0x4C) == 1.0f && S32(&cell[6], 0x2C) == 3);
    ALLOW(6, 0x44, 0x48, 0x4C, 0x50, 0x2C, 0x28, 0x1C);
    CHECK(same());
    F32(EX(9), 0x04) = 1.5f;
    F32(EX(9), 0x08) = -2.5f;
    F32(EX(9), 0x0C) = 3.0f;
    r = OP(0x38800000, 9, 7, 8, (u32)-9, 12);
    CHECK(r == P + 6);
    CHECK(F32(EX(9), 0x1C) == 1.5f && F32(EX(9), 0x20) == -2.5f && F32(EX(9), 0x24) == 3.0f);
    CHECK(F32(EX(9), 0x28) == 7.0f && F32(EX(9), 0x2C) == 8.0f && F32(EX(9), 0x30) == -9.0f);
    CHECK(S32(&cell[9], 0x2C) == 12 && S32(&cell[9], 0x28) == 0 && cell[9].unk1C == 0x80);
    ALLOW(9, 0x2C, 0x28, 0x1C);
    ALLOWX(9, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30);
    CHECK(same());

    /* ---- 0x3A: color ---- */
    grp = seq_opcode_group_3A;
    cell[7].unkC0 = 0x01020304;
    r = OP(0x3A000000, 7, 0, 0x100, 20, 0xAABBCCDD);
    CHECK(r == P + 6);
    CHECK(cell[7].unkA4 == 1 && S32(&cell[7], 0xB0) == 0 && S32(&cell[7], 0xB4) == 0x100 && S32(&cell[7], 0xAC) == 20);
    CHECK(S32(&cell[7], 0xA8) == 0 && U32(&cell[7], 0xBC) == 0xAABBCCDD && U32(&cell[7], 0xB8) == 0x01020304);
    ALLOW(7, 0xA4, 0xA8, 0xAC, 0xB0, 0xB4, 0xB8, 0xBC);
    CHECK(same());
    r = OP(0x3A010000, 7, 0x11223344);
    CHECK(r == P + 3 && cell[7].unkA4 == 0 && (u32)cell[7].unkC0 == 0x11223344);
    ALLOW(7, 0xA4, 0xC0);
    CHECK(same());
    r = OP(0x3A080000, 10, 12, 0x55667788);
    CHECK(r == P + 4);
    CHECK((u32)cell[10].unkC0 == 0x55667788 && (u32)cell[12].unkC0 == 0x55667788 && cell[11].unkA4 == 0);
    ALLOWR(10, 12, 0xA4, 0xC0);
    CHECK(same());

    /* ---- 0x3C: variables del script ---- */
    grp = seq_opcode_group_3C;
    r = OP(0x3C000000, 77, 5);
    CHECK(r == P + 3 && var[5].v == 77);
    a_var[5] = 1;
    CHECK(same());
    var[3].v = 11;
    r = OP(0x3C010000, 0x7FFFFF03, 5);   /* el valor es el id de la variable 3 → 11 */
    CHECK(r == P + 3 && var[5].v == 88);
    a_var[5] = 1;
    CHECK(same());
    r = OP(0x3C060000, 8, 5);
    CHECK(r == P + 3 && var[5].v == 11);
    a_var[5] = 1;
    CHECK(same());
    var[6].v = -7;
    r = OP(0x3C060000, 0, 6);             /* divw entre 0: -1 si el dividendo es negativo */
    CHECK(r == P + 3 && var[6].v == -1);
    a_var[6] = 1;
    CHECK(same());
    var[6].v = 23;
    r = OP(0x3C070000, 5, 6);
    CHECK(r == P + 3 && var[6].v == 3);
    a_var[6] = 1;
    CHECK(same());
    r = OP(0x3C080000, 42, 4, 3);         /* var[4 + 3] = 42 */
    CHECK(r == P + 4 && var[7].v == 42);
    a_var[7] = 1;
    CHECK(same());
    var[8].v = 8;
    r = OP(0x3C0D0000, 2, 8, 10, 1);      /* 8 + 2 = 10 ≥ 10 → 1 */
    CHECK(r == P + 5 && var[8].v == 1);
    a_var[8] = 1;
    CHECK(same());
    r = OP(0x3C0D0000, 2, 8, 10, 1);      /* 1 + 2 = 3 */
    CHECK(r == P + 5 && var[8].v == 3);
    a_var[8] = 1;
    CHECK(same());
    r = OP(0x3C7F0000, 1, 2);             /* no existe: pc + 3 sin efecto */
    CHECK(r == P + 3);
    CHECK(same());

    /* ---- 0x39 ---- */
    grp = seq_opcode_group_39;
    /* 0x0B: el del arranque (390B0000 1E 20 …): tipo especial a, dato EC = b, bit 0x20 de unk20 */
    cell[0x1E].unk20 = 0x100;
    r = OP(0x390B0000, 0x1E, 0x20, 5);
    CHECK(r == P + 4 && cell[0x1E].unk14 == 0x20 && cell[0x1E].unkEC == 5 && cell[0x1E].unk20 == 0x120);
    ALLOW(0x1E, 0x14, 0xEC, 0x20);
    CHECK(same());
    /* 0x03: ángulo y giro por frame (bit 0x10; quita 12-15) */
    cell[2].unk20 = 0xF00F;
    r = OP(0x39030000, 2, 90, (u32)-3);
    CHECK(r == P + 4 && cell[2].unk64 == 90.0f && F32(&cell[2], 0x68) == -3.0f && cell[2].unk20 == 0x001F);
    ALLOW(2, 0x64, 0x68, 0x20);
    CHECK(same());
    /* 0x17: escala fija (quita 1-3 y 17-20) */
    cell[3].unk20 = (s32)0xFFFFFFFF;
    r = OP(0x39170000, 3, 150, 50);
    CHECK(r == P + 4 && cell[3].unk98 == 150 && cell[3].unk9C == 50 && (u32)cell[3].unk20 == 0xFFE1FFF1u);
    ALLOW(3, 0x98, 0x9C, 0x20);
    CHECK(same());
    /* 0x22: quitar el texto y el tipo especial */
    cell[4].unk20 = (s32)0xFFFFFFFF;
    r = OP(0x39220000, 4);
    CHECK(r == P + 2 && U32(&cell[4], 0xA0) == 0 && (u32)cell[4].unk20 == ~0x8E0u);
    ALLOW(4, 0xA0, 0x20);
    CHECK(same());
    /* 0x80: como 0x04, pero el asm solo avanza 2 palabras */
    cell[5].unk20 = 0;
    r = OP(0x39800000, 5, 7);
    CHECK(r == P + 2 && cell[5].unk14 == 7 && cell[5].unk20 == 0x20);
    ALLOW(5, 0x14, 0x20);
    CHECK(same());


    /* ---- 0x34: sistema 2D desde el script (T5.42) ---- */
    grp = seq_opcode_group_34;
    {
        const u32 TXT_A = 0x80950000u;
        seqw *ea, *eb, *er;

        memset(gmem_host(TXT_A), 0, 0x40);
        lbl_80277108.v = TXT_A;
        thr->r[2] = 0x0C;
        thr->r[3] = 0;
        load((const u32[]){0x340D0203}, 1);   /* a = registro 2 del hilo, b = registro 3 */
        er = SEQ_RegCMD2(seq, thr, &ea, &eb, P);
        r = OP(0x340D0203);                   /* b = 0: fijar */
        CHECK(r == er && U32(gmem_host(TXT_A), 8) == 0x0C);
        thr->r[2] = 0x01;
        thr->r[3] = 2;
        r = OP(0x340D0203);                   /* b = 2: poner */
        CHECK(r == er && U32(gmem_host(TXT_A), 8) == 0x0D);
        thr->r[2] = 0x04;
        thr->r[3] = 1;
        r = OP(0x340D0203);                   /* b = 1: quitar */
        CHECK(r == er && U32(gmem_host(TXT_A), 8) == 0x09);
        thr->r[3] = 3;
        r = OP(0x340D0203);                   /* b = 3: nada */
        CHECK(r == er && U32(gmem_host(TXT_A), 8) == 0x09);
        lbl_80277108.v = 0;
        r = OP(0x340C0000, 0x1234);           /* palabra cruda a set_DAT_80277148 */
        CHECK(r == P + 2);
        lbl_802770F4.v = 1;                   /* ya arrancado: el reinicio no hace nada */
        r = OP(0x340B0000);
        CHECK(r == P + 1);
        CHECK(same());
    }

    /* ---- SEQ_CmdMEM (T5.43): memset/memcpy con n en la pila del hilo (se saca), liberar 0 no hace nada ---- */
    grp = SEQ_CmdMEM__FP6_SEQ_TP6SREG_TPUi;
    {
        const u32 BUF = 0x80960000u, SRC = 0x80960100u, STK = 0x80960200u;
        u8* buf = (u8*)gmem_host(BUF);
        u8* src = (u8*)gmem_host(SRC);

        memset(buf, 0x11, 0x40);
        for (int k = 0; k < 0x10; k++) src[k] = (u8)(0xA0 + k);
        thr->r[2] = BUF;
        thr->r[3] = 0x5A;
        thr->r[4] = SRC;
        ((gu32*)gmem_host(STK))->v = 8;           /* n */
        thr->r[ST_SP] = STK;
        load((const u32[]){0x0B060203}, 1);       /* memset(r2, r3, n) */
        seqw* er = SEQ_RegCMD2(seq, thr, &(seqw*){0}, &(seqw*){0}, P);
        thr->r[ST_SP] = STK;
        r = OP(0x0B060203);
        CHECK(r == er && (u32)thr->r[ST_SP] == STK + 4);
        CHECK(buf[0] == 0x5A && buf[7] == 0x5A && buf[8] == 0x11);
        ((gu32*)gmem_host(STK))->v = 4;
        thr->r[ST_SP] = STK;
        r = OP(0x0B050204);                       /* memcpy(r2, r4, n) */
        CHECK((u32)thr->r[ST_SP] == STK + 4 && buf[0] == 0xA0 && buf[3] == 0xA3 && buf[4] == 0x5A);
        thr->r[5] = 0;
        r = OP(0x0B040005);                       /* liberar 0: nada */
        CHECK(r != NULL);
        CHECK(same());
    }

    /* ---- 0x22 (T5.44) cámara de combate: a = r2 = estado de 0x674 B ---- */
    grp = seq_opcode_group_22;
    {
        const u32 CAM = 0x80970000u;
        u8* cam = (u8*)gmem_host(CAM);

        memset(cam, 0, 0x674);
        thr->r[2] = CAM;
        r = OP(0x220E0002, 0x00050006, 0xFFFF0007);   /* +0x5C/+0x6C/+0x7C/+0x8C = 5, 6, -1, 7 */
        CHECK(r == P + 3);
        CHECK(S32(cam, 0x5C) == 5 && S32(cam, 0x6C) == 6 && S32(cam, 0x7C) == -1 && S32(cam, 0x8C) == 7);
        CHECK(S32(cam, 0x60) == 0);
        r = OP(0x22170002, 0x12345678);               /* +0x2DC = p[0] */
        CHECK(r == P + 2 && U32(cam, 0x2DC) == 0x12345678u);
        F32(cam, 0xE4) = 1.5f;
        F32(cam, 0xE8) = -2.0f;
        F32(cam, 0xEC) = 3.25f;
        r = OP(0x22190002);                           /* +0x1B0 = +0xE4 */
        CHECK(r == P + 1 && F32(cam, 0x1B0) == 1.5f && F32(cam, 0x1B4) == -2.0f && F32(cam, 0x1B8) == 3.25f);
        U32(cam, 0x50) = 0x4;
        r = OP(0x22100002, 0x4);                      /* bit puesto: el hilo cede */
        CHECK(r == NULL);
        r = OP(0x22100002, 0x8);                      /* sin ese bit: sigue */
        CHECK(r == P + 2);
        CHECK(same());
    }

    printf("test_tcggrp: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
