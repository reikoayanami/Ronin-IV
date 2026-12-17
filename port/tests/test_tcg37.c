/* RKO (29/09/26 22:31) — T5.40: grupo 0x37 de la VM SEQ en el port (seq_cmdtcg.c, asm 0x800952F4-0x800960B4) con los
 * datos del DOL (arranque desde la ISO). Cada subopcode se ejecuta sobre una _TCGCELLDATA en RAM de consola (0x20 celdas
 * de 0xF4 B, 0x40 variables, zona extra de 0x68 B por celda) con celdas rellenas de un patrón: se comprueban los campos
 * escritos, el pc devuelto y que NADA más cambie (celdas, variables del script y zona extra), según el asm:
 *   - operandos por TCGRead (0x7FFFFF00 + n = variable n), índices de variable por TCGRead2 (0x0D, 0x18);
 *   - 0x00 iniciar, 0x01-0x03/0x08/0x0C campos sueltos, 0x04-0x07 posición (int → float, desplazar), 0x09/0x0E vaciar
 *     (una celda / rango, con i > j sin efecto), 0x0A/0x0B id de textura + registro (SEQ_RegCMD1: registro del hilo,
 *     global e inmediato 0x3F; el byte alto da la vuelta), 0x0D 16 bits bajos de una variable, 0x0F no hace nada,
 *     0x10 padre + 0x10000, 0x11/0x12 color 0 / -1 en rangos (bucle desenrollado por 4: 6, 4, 5, 1 y 0 celdas),
 *     0x13 dato de la textura + unkC, 0x14 copia de celda, 0x15 imagen (el caso del arranque 37150000 1A 08, y sin
 *     máscara: lo que pasa de 8 bits va al id), 0x16 quitar bits de unk10, 0x17 unk0 = / |= / &= ~ según la mitad baja
 *     (3 y 0xFFFF no hacen nada), 0x18 variable = fctiwz(giro) (trunca y satura), 0x80/0x82 zona extra, 0x81 tipo 200;
 *   - subopcodes que no existen (0x19, 0x7F, 0x83, 0xFF): sin efecto (el asm devuelve el mismo pc; el port puede ceder);
 *   - un trozo de script encadenado (iniciar, imagen, posición, flags) avanza el pc hasta el final. */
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

seqw* seq_opcode_group_37(_SEQ_T* seq, SREG_T* r, seqw* pc);
extern const gf32 lbl_802793A4;   /* 0.0 (la celda vacía de 0x09/0x0E) */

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
static seqw* op(const u32* w, int n) {
    load(w, n);
    snap();
    return seq_opcode_group_37(seq, thr, P);
}
#define OP(...) op((const u32[]){__VA_ARGS__}, (int)(sizeof((const u32[]){__VA_ARGS__}) / 4))

/* celda vacía de 0x09/0x0E (0x800956F0) */
static const int CLR[] = {0x0, 0x4, 0x8, 0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x64, 0x98, 0x9C, 0xA4, 0xC0, -1};
static int cleared(int i) {
    TcgCell* c = &cell[i];
    return c->unk0 == 0 && c->unk4 == -1 && c->unk8 == 0 && c->unkC == 0 && c->unk10 == 0 && c->unk14 == 0 &&
           c->unk18 == -1 && c->unk1C == 0 && c->unk20 == 0 && U32(c, 0x64) == 0 && c->unk98 == 100 &&
           c->unk9C == 100 && c->unkA4 == 0 && c->unkC0 == -1;
}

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

    CHECK(lbl_802793A4.v == 0.0f);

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
    var[1].v = 7;
    var[2].v = 3;
    var[6].v = 9;
    var[7].v = 8;

    /* 0x00 (0x800953E4): iniciar la celda i = var[2] = 3 (TCGRead, no TCGRead2), unk8 = var[1] = 7 */
    r = OP(0x37000000, 0x7FFFFF02, 0x21010002, 5, 0x7FFFFF01);
    CHECK(r == P + 5);
    CHECK(cell[3].unk4 == 0x21010002 && cell[3].unkC == 5 && cell[3].unk8 == 7);
    CHECK(cell[3].unkA4 == 0 && cell[3].unk0 == 0 && cell[3].unk10 == 0 && cell[3].unkC0 == -1);
    ALLOW(3, 0x0, 0x4, 0x8, 0xC, 0x10, 0xA4, 0xC0);
    CHECK(same());

    /* 0x01-0x03: unk4, unkC, unk8 */
    r = OP(0x37010000, 4, 0x33020001);
    CHECK(r == P + 3 && cell[4].unk4 == 0x33020001);
    ALLOW(4, 0x4);
    CHECK(same());
    r = OP(0x37020000, 4, (u32)-2);
    CHECK(r == P + 3 && cell[4].unkC == -2);
    ALLOW(4, 0xC);
    CHECK(same());
    r = OP(0x37030000, 4, 0x7FFFFF01);
    CHECK(r == P + 3 && cell[4].unk8 == 7);
    ALLOW(4, 0x8);
    CHECK(same());

    /* 0x04-0x06: posición (int → float con redondeo a simple: 16777217 → 16777216, −2³¹+1 → −2³¹) */
    r = OP(0x37040000, 5, (u32)-7, 0x1000001);
    CHECK(r == P + 4 && cell[5].x == -7.0f && cell[5].y == 16777216.0f);
    ALLOW(5, 0x34, 0x38);
    CHECK(same());
    r = OP(0x37050000, 5, 0x80000001);
    CHECK(r == P + 3 && cell[5].x == -2147483648.0f && cell[5].y == 16777216.0f);
    ALLOW(5, 0x34);
    CHECK(same());
    r = OP(0x37060000, 5, 300);
    CHECK(r == P + 3 && cell[5].y == 300.0f && cell[5].x == -2147483648.0f);
    ALLOW(5, 0x38);
    CHECK(same());

    /* 0x07: desplazar */
    cell[6].x = 1.5f;
    cell[6].y = -2.25f;
    r = OP(0x37070000, 6, 10, (u32)-3);
    CHECK(r == P + 4 && cell[6].x == 11.5f && cell[6].y == -5.25f);
    ALLOW(6, 0x34, 0x38);
    CHECK(same());

    /* 0x08: padre */
    r = OP(0x37080000, 6, 2);
    CHECK(r == P + 3 && cell[6].unk18 == 2);
    ALLOW(6, 0x18);
    CHECK(same());

    /* 0x09 (0x800956F0): vaciar una celda */
    r = OP(0x37090000, 7);
    CHECK(r == P + 2 && cleared(7));
    allow_cells(7, 7, CLR);
    CHECK(same());

    /* 0x0A (0x800957F0): unk4 con id + registro del hilo (descriptor 3), unkC, unk8 */
    thr->r[3] = 3;
    r = OP(0x370A0003, 8, 0x21340056, 0x44, (u32)-5);
    CHECK(r == P + 5 && cell[8].unk4 == 0x24340056 && cell[8].unkC == 0x44 && cell[8].unk8 == -5);
    ALLOW(8, 0x4, 0x8, 0xC);
    CHECK(same());
    /* inmediato 0x3F (una palabra más) y vuelta del byte alto: 0xFF + 2 → 0x01 */
    r = OP(0x370A003F, 2, 9, 0xFF120034, 1, 2);
    CHECK(r == P + 6 && cell[9].unk4 == 0x01120034 && cell[9].unkC == 1 && cell[9].unk8 == 2);
    ALLOW(9, 0x4, 0x8, 0xC);
    CHECK(same());

    /* 0x0B (0x80095880): solo unk4, con registro del hilo, global (0x18 + 2) e inmediato */
    thr->r[5] = 0x10;
    r = OP(0x370B0005, 10, 0x05AB0102);
    CHECK(r == P + 3 && cell[10].unk4 == 0x15AB0102);
    ALLOW(10, 0x4);
    CHECK(same());
    glob->r[2] = 1;
    r = OP(0x370B001A, 11, 0x05AB0102);
    CHECK(r == P + 3 && cell[11].unk4 == 0x06AB0102);
    ALLOW(11, 0x4);
    CHECK(same());
    r = OP(0x370B003F, (u32)-1, 10, 0x05AB0102);
    CHECK(r == P + 4 && cell[10].unk4 == 0x04AB0102);
    ALLOW(10, 0x4);
    CHECK(same());

    /* 0x0C: unk10 */
    r = OP(0x370C0000, 11, 0x300);
    CHECK(r == P + 3 && cell[11].unk10 == 0x300);
    ALLOW(11, 0x10);
    CHECK(same());

    /* 0x0D (0x80095908): 16 bits bajos de var[k] = a; k por TCGRead2 (0x7FFFFF06 → 6, no var[6] = 9) */
    var[4].v = 0x12345678;
    r = OP(0x370D0000, 0xABCDEF01, 4);
    CHECK(r == P + 3 && var[4].v == 0x1234EF01);
    a_var[4] = 1;
    CHECK(same());
    r = OP(0x370D0000, 0x00017777, 0x7FFFFF06);
    CHECK(r == P + 3 && var[6].v == 0x7777);
    a_var[6] = 1;
    CHECK(same());
    var[6].v = 9;

    /* 0x0E (0x8009593C): vaciar las celdas i..j; i > j no hace nada */
    r = OP(0x370E0000, 12, 15);
    CHECK(r == P + 3 && cleared(12) && cleared(13) && cleared(14) && cleared(15));
    allow_cells(12, 15, CLR);
    CHECK(same());
    r = OP(0x370E0000, 17, 16);
    CHECK(r == P + 3 && same());
    r = OP(0x370E0000, 17, 17);
    CHECK(r == P + 3 && cleared(17));
    allow_cells(17, 17, CLR);
    CHECK(same());

    /* 0x0F (0x80095A64): lee dos operandos y nada más */
    r = OP(0x370F0000, 0x7FFFFF01, 3);
    CHECK(r == P + 3 && same());

    /* 0x10 (0x80095B28): padre y girar con él */
    cell[18].unk1C = 5;
    r = OP(0x37100000, 18, 5);
    CHECK(r == P + 3 && cell[18].unk18 == 5 && cell[18].unk1C == 0x10005);
    ALLOW(18, 0x18, 0x1C);
    CHECK(same());

    /* 0x11 (0x80095B70): celdas i..j con color 0 y sin animación de color (6 = 4 + 2, 4 = 4 + 0, vacío) */
    r = OP(0x37110000, 20, 25);
    CHECK(r == P + 3);
    for (int i = 20; i <= 25; i++) CHECK(cell[i].unkA4 == 0 && cell[i].unkC0 == 0);
    ALLOWR(20, 25, 0xA4, 0xC0);
    CHECK(same());
    r = OP(0x37110000, 0, 3);
    CHECK(r == P + 3);
    for (int i = 0; i <= 3; i++) CHECK(cell[i].unkA4 == 0 && cell[i].unkC0 == 0);
    ALLOWR(0, 3, 0xA4, 0xC0);
    CHECK(same());
    r = OP(0x37110000, 3, 2);
    CHECK(r == P + 3 && same());

    /* 0x12 (0x80095C6C): igual con color -1 (5 = 4 + 1, 1 = 0 + 1, vacío) */
    r = OP(0x37120000, 26, 30);
    CHECK(r == P + 3);
    for (int i = 26; i <= 30; i++) CHECK(cell[i].unkA4 == 0 && cell[i].unkC0 == -1);
    ALLOWR(26, 30, 0xA4, 0xC0);
    CHECK(same());
    r = OP(0x37120000, 31, 31);
    CHECK(r == P + 3 && cell[31].unkA4 == 0 && cell[31].unkC0 == -1);
    ALLOW(31, 0xA4, 0xC0);
    CHECK(same());
    r = OP(0x37120000, 1, 0);
    CHECK(r == P + 3 && same());

    /* 0x13 (0x80095D6C): 16 bits bajos de unk4 = a y unkC = a */
    cell[4].unk4 = 0x21340056;
    r = OP(0x37130000, 4, 0x00098765);
    CHECK(r == P + 3 && cell[4].unk4 == 0x21348765 && cell[4].unkC == 0x98765);
    ALLOW(4, 0x4, 0xC);
    CHECK(same());

    /* 0x14 (0x80095DB4): copiar la celda j (5) sobre la i (13): 0xF4 B */
    r = OP(0x37140000, 13, 5);
    CHECK(r == P + 3 && memcmp((void*)&cell[13], s_cell + 5 * 0xF4, 0xF4) == 0);
    allow_cells(13, 13, NULL);
    CHECK(same());

    /* 0x15 (0x80095DF0): imagen de la textura; el caso del arranque (37150000 0000001A 00000008) */
    cell[0x1A].unk4 = 0x21FF1234;
    r = OP(0x37150000, 0x1A, 8);
    CHECK(r == P + 3 && cell[0x1A].unk4 == 0x21081234);
    ALLOW(0x1A, 0x4);
    CHECK(same());
    /* sin máscara: 0x1AB << 16 va con OR al id (clrrwi/or/rlwimi) */
    cell[0x1B].unk4 = 0x20FF1234;
    r = OP(0x37150000, 0x1B, 0x1AB);
    CHECK(r == P + 3 && cell[0x1B].unk4 == 0x21AB1234);
    ALLOW(0x1B, 0x4);
    CHECK(same());

    /* 0x16 (0x80095E34): quitar bits de unk10 */
    cell[9].unk10 = 0xF0F0;
    r = OP(0x37160000, 9, 0x3030);
    CHECK(r == P + 3 && cell[9].unk10 == 0xC0C0);
    ALLOW(9, 0x10);
    CHECK(same());

    /* 0x17 (0x80095E6C): unk0 según la mitad baja: 0 =, 1 |=, 2 &= ~; 3 y 0xFFFF nada (pc + 3 siempre) */
    cell[10].unk0 = 0x11;
    r = OP(0x37170000, 10, 6);
    CHECK(r == P + 3 && cell[10].unk0 == 6);
    ALLOW(10, 0x0);
    CHECK(same());
    r = OP(0x37170001, 10, 0x21);
    CHECK(r == P + 3 && cell[10].unk0 == 0x27);
    ALLOW(10, 0x0);
    CHECK(same());
    r = OP(0x37170002, 10, 3);
    CHECK(r == P + 3 && cell[10].unk0 == 0x24);
    ALLOW(10, 0x0);
    CHECK(same());
    r = OP(0x37170003, 10, 0xFF);
    CHECK(r == P + 3 && same());
    r = OP(0x3717FFFF, 10, 0xFF);
    CHECK(r == P + 3 && same());

    /* 0x18 (0x80095F00): var[k] = fctiwz(unk64): trunca hacia 0 y satura; k por TCGRead2 (0x7FFFFF07 → 7) */
    cell[11].unk64 = -37.75f;
    r = OP(0x37180000, 11, 0x7FFFFF07);
    CHECK(r == P + 3 && var[7].v == -37);
    a_var[7] = 1;
    CHECK(same());
    cell[11].unk64 = 123.9f;
    r = OP(0x37180000, 11, 3);
    CHECK(r == P + 3 && var[3].v == 123);
    a_var[3] = 1;
    CHECK(same());
    cell[11].unk64 = 3.0e9f;
    r = OP(0x37180000, 11, 3);
    CHECK(r == P + 3 && var[3].v == 0x7FFFFFFF);
    a_var[3] = 1;
    CHECK(same());
    cell[11].unk64 = -3.0e9f;
    r = OP(0x37180000, 11, 3);
    CHECK(r == P + 3 && (u32)var[3].v == 0x80000000u);
    a_var[3] = 1;
    CHECK(same());

    /* 0x80 (0x80095A7C): punto 3D de la zona extra de la celda i (+4/+8/+0xC en float) */
    r = OP(0x37800000, 3, (u32)-1, 2, 0x7FFFFF01);
    CHECK(r == P + 5 && F32(EX(3), 0x4) == -1.0f && F32(EX(3), 0x8) == 2.0f && F32(EX(3), 0xC) == 7.0f);
    ALLOWX(3, 0x4, 0x8, 0xC);
    CHECK(same());

    /* 0x81 (0x80095F48): como 0x00 sin tocar el resto, con tipo especial 200 y bit 0x20 */
    cell[14].unk20 = 0x101;
    r = OP(0x37810000, 14, 0x40000000, 6, (u32)-9);
    CHECK(r == P + 5 && cell[14].unk4 == 0x40000000 && cell[14].unkC == 6 && cell[14].unk8 == -9);
    CHECK(cell[14].unk14 == 200 && cell[14].unk20 == 0x121);
    ALLOW(14, 0x4, 0x8, 0xC, 0x14, 0x20);
    CHECK(same());

    /* 0x82 (0x80095FDC): zona extra: +0x4C/+0x50/+0x54 en float y +0 = flags */
    r = OP(0x37820000, 4, 10, (u32)-20, 30, 0x55);
    CHECK(r == P + 6 && F32(EX(4), 0x4C) == 10.0f && F32(EX(4), 0x50) == -20.0f && F32(EX(4), 0x54) == 30.0f);
    CHECK(S32(EX(4), 0) == 0x55);
    ALLOWX(4, 0x0, 0x4C, 0x50, 0x54);
    CHECK(same());

    /* subopcodes que no existen: sin efecto; el asm devuelve el mismo pc y el port puede ceder (NULL) */
    {
        static const u32 none[] = {0x19, 0x7F, 0x83, 0xFF};
        for (int k = 0; k < 4; k++) {
            r = OP(0x37000000u | none[k] << 16, 1, 2, 3, 4, 5);
            CHECK((r == NULL || r == P) && same());
        }
    }

    /* script encadenado: iniciar la celda 0x1A, imagen 8, posición y flags |= 2 */
    {
        static const u32 w[] = {0x37000000, 0x1A, 0x21000000, 0, 3,
                                0x37150000, 0x1A, 8,
                                0x37040000, 0x1A, 320, 240,
                                0x37170001, 0x1A, 2};
        seqw* p;

        load(w, 15);
        p = P;
        for (int k = 0; k < 4 && p != NULL; k++) p = seq_opcode_group_37(seq, thr, p);
        CHECK(p == P + 15);
        CHECK(cell[0x1A].unk4 == 0x21080000 && cell[0x1A].unk8 == 3 && cell[0x1A].unkC == 0);
        CHECK(cell[0x1A].x == 320.0f && cell[0x1A].y == 240.0f && cell[0x1A].unk0 == 2 && cell[0x1A].unkC0 == -1);
    }

    printf("test_tcg37: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
