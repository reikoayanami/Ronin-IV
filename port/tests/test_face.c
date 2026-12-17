/* RKO (27/09/26 13:42) — T5.30: caras de los personajes (game/chr_face.c, casada en C) y flags del personaje (grupo 0x24/1A de
 * la VM, seq12.c) en el port, con estructuras sintéticas en RAM de consola:
 *   - fn_800A17B8: TObj N-ésimo del árbol (DObj → MObj → TObj, en orden), NULL si se pasa; JObj sin DObj (0x20) no cuenta;
 *   - fn_800A16B0 / fn_800A16EC: poner / leer la imagen del TObj (la 1.ª palabra del imagedesc);
 *   - 0x241A: or / comprobar / condición falsa / campo solo de acompañantes / destino = pareja. */
#include <stdio.h>
#include <string.h>

#include "boot.h"
#include "game/model.h"
#include "game/seq.h"
#include "guestmem.h"
#include "sysdolphin/jobj.h"
#include "sysdolphin/mobj.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

HSD_TObj* fn_800A17B8(HSD_JObj* jobj, s32 idx);
void fn_800A16B0(GameModel* m, u32 img, s32 idx);
u32 fn_800A16EC(GameModel* m);
seqw* seq_opcode_group_24(_SEQ_T* seq, SREG_T* r, seqw* pc);

#define W32(a, x) (((gu32*)gmem_host(a))->v = (x))
#define R32(a) (((gu32*)gmem_host(a))->v)

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;

    /* árbol: JObj → DObj1 (MObj1: T0 → T1) → DObj2 (MObj2: T2) */
    const u32 J = 0x80900000u, D1 = 0x80900100u, D2 = 0x80900140u, M1 = 0x80900200u, M2 = 0x80900240u;
    const u32 T0 = 0x80900300u, T1 = 0x80900400u, T2 = 0x80900500u, IMG = 0x80900600u, MOD = 0x80900700u;
    memset(gmem_host(J), 0, 0x1000);
    HSD_JObj* j = (HSD_JObj*)gmem_host(J);
    j->u = D1;
    ((HSD_DObj*)gmem_host(D1))->mobj = M1;
    ((HSD_DObj*)gmem_host(D1))->next = D2;
    ((HSD_DObj*)gmem_host(D2))->mobj = M2;
    ((HSD_MObj*)gmem_host(M1))->tobj = T0;
    ((HSD_MObj*)gmem_host(M2))->tobj = T2;
    ((HSD_TObj*)gmem_host(T0))->next = T1;
    for (int i = 0; i < 3; i++) ((HSD_TObj*)gmem_host(T0 + 0x100 * i))->imagedesc = IMG + 0x10 * i;
    CHECK(fn_800A17B8(j, 0) == (HSD_TObj*)gmem_host(T0));
    CHECK(fn_800A17B8(j, 1) == (HSD_TObj*)gmem_host(T1));
    CHECK(fn_800A17B8(j, 2) == (HSD_TObj*)gmem_host(T2));
    CHECK(fn_800A17B8(j, 3) == NULL);
    CHECK(fn_800A17B8(NULL, 0) == NULL);
    GameModel* m = (GameModel*)gmem_host(MOD);
    m->jobj = J;
    fn_800A16B0(m, 0xCAFE0002u, 2);
    fn_800A16B0(m, 0xCAFE0000u, 0);
    CHECK(R32(IMG + 0x20) == 0xCAFE0002u && R32(IMG + 0x10) == 0);
    CHECK(fn_800A16EC(m) == 0xCAFE0000u);
    j->flags = 0x20;                                    /* sin DObj: no se recorre */
    CHECK(fn_800A17B8(j, 0) == NULL);

    /* grupo 0x24/1A sobre el personaje del script (registro 0x0E del hilo global) */
    const u32 SEQ = 0x80910000u, REG = 0x80910100u, CHR = 0x80920000u, PAR = 0x80930000u, PC = 0x80910400u;
    memset(gmem_host(SEQ), 0, 0x1000);
    memset(gmem_host(CHR), 0, 0xA08);
    memset(gmem_host(PAR), 0, 0xA08);
    _SEQ_T* seq = (_SEQ_T*)gmem_host(SEQ);
    seq->reg = REG;
    SREG_T* g = (SREG_T*)gmem_host(REG);
    SREG_T* r = (SREG_T*)gmem_host(REG + 0x60);
    g->r[0x0E] = (s32)CHR;
    seqw* pc = (seqw*)gmem_host(PC);
#define RUN(op, w) (W32(PC, op), W32(PC + 4, w), seq_opcode_group_24(seq, r, pc))
    W32(CHR + 0x128, 1);
    CHECK(RUN(0x241A0300u, 0x10) == pc + 2);            /* or en +0x128 */
    CHECK(R32(CHR + 0x128) == 0x11 && r->r[0x13] == 1 && r->r[0x15] == 1);
    RUN(0x241A0500u, 0x20);                             /* comprobar: no está */
    CHECK(r->r[0x13] == 0 && R32(CHR + 0x128) == 0x11);
    W32(CHR + 0x24, 1);
    r->r[0x13] = 7;
    RUN(0x241A0001u, 0x55);                             /* condición 1 (+0x24 & 0xF == 0) falsa: nada */
    CHECK(R32(CHR + 0x128) == 0x11 && r->r[0x13] == 7);
    RUN(0x241A3C00u, 0x99);                             /* +0x150 solo en acompañantes */
    CHECK(R32(CHR + 0x150) == 0 && r->r[0x13] == 0);
    W32(CHR + 0x128, 0x8000);
    W32(CHR + 0x95C, PAR);
    RUN(0x241A0F10u, 0x40);                             /* destino = pareja (+0x95C por el bit 0x8000): or en +0x12C */
    CHECK(R32(PAR + 0x12C) == 0x40 && R32(CHR + 0x12C) == 0);

    printf("test_face: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
