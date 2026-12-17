/* RKO (27/09/26 15:29) — T5.38: trozo sin nombre (0x8007F5B0-0x8007F7E0, G4NJDA; entre vecutil.c y tex2d.c): pantalla de texto en curso (lbl_80277104): flags, reinicio y alta. En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void F_LoadMalloc();
void GObj_CreateProcWithCallback();
void SLIB_M_Free__FUlPv();
void fn_8007F7E0();
void fn_8007FDE8();
void fn_8007FE1C();
void fn_801D7D88();
void fn_801D7E68();
void fn_801D8520();
void fn_801D8F38();
extern u8 lbl_8020ADA4[];
extern u8 lbl_80222BA8[];
extern u8 lbl_80277100[4];
extern u8 lbl_80277104[4];
void fn_8007F5B0();
void fn_8007F5DC();
void fn_8007F608();
void fn_8007F648();
void fn_8007F694();
void fn_8007F6B4();
void set_DAT_80277100_to_0();
void fn_8007F6E0();
void fn_8007F7B0();

asm void fn_8007F5B0() {
    nofralloc
    lwz r4, lbl_80277104(r13)
    cmplwi r4, 0x0
    beq lbl_8007F5D4
    lwz r0, 0x0(r4)
    and r0, r0, r3
    stw r0, 0x0(r4)
    lwz r3, lbl_80277104(r13)
    lwz r3, 0x0(r3)
    blr
lbl_8007F5D4:
    li r3, 0x0
    blr
}

asm void fn_8007F5DC() {
    nofralloc
    lwz r4, lbl_80277104(r13)
    cmplwi r4, 0x0
    beq lbl_8007F600
    lwz r0, 0x0(r4)
    or r0, r0, r3
    stw r0, 0x0(r4)
    lwz r3, lbl_80277104(r13)
    lwz r3, 0x0(r3)
    blr
lbl_8007F600:
    li r3, 0x0
    blr
}

asm void fn_8007F608() {
    nofralloc
    lwz r3, lbl_80277104(r13)
    cmplwi r3, 0x0
    beqlr
    li r0, 0x0
    stw r0, 0x8(r3)
    lwz r3, lbl_80277104(r13)
    stw r0, 0x4(r3)
    lwz r3, lbl_80277104(r13)
    stw r0, 0x10(r3)
    lwz r3, lbl_80277104(r13)
    stw r0, 0xc(r3)
    lwz r3, lbl_80277104(r13)
    lwz r0, 0x0(r3)
    clrrwi r0, r0, 1
    stw r0, 0x0(r3)
    blr
}

asm void fn_8007F648() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8020ADA4@ha
    lis r5, lbl_80222BA8@ha
    stw r0, 0x14(r1)
    li r0, 0x0
    addi r6, r4, lbl_8020ADA4@l
    mr r4, r3
    stw r0, lbl_80277104(r13)
    addi r3, r5, lbl_80222BA8@l
    stw r0, 0x0(r6)
    stw r0, 0x4(r6)
    stw r0, 0x8(r6)
    stw r0, 0xc(r6)
    bl SLIB_M_Free__FUlPv
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8007F694() {
    nofralloc
    li r0, 0x0
    stw r0, 0x0(r3)
    stw r0, 0x8(r3)
    stw r0, 0x4(r3)
    stw r0, 0x10(r3)
    stw r0, 0xc(r3)
    stw r3, lbl_80277104(r13)
    blr
}

asm void fn_8007F6B4() {
    nofralloc
    li r0, 0x0
    lis r3, lbl_8020ADA4@ha
    stwu r0, lbl_8020ADA4@l(r3)
    stw r0, lbl_80277104(r13)
    stw r0, 0x4(r3)
    stw r0, 0x8(r3)
    stw r0, 0xc(r3)
    blr
}

asm void set_DAT_80277100_to_0() {
    nofralloc
    li r0, 0x0
    stw r0, lbl_80277100(r13)
    blr
}

asm void fn_8007F6E0() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r26, r3
    mr r27, r4
    mr r28, r5
    mr r29, r6
    lwz r0, lbl_80277100(r13)
    cmplwi r0, 0x0
    bne lbl_8007F79C
    lis r3, 0x1
    li r4, 0x28
    subi r3, r3, 0x5000
    li r5, 0xff
    bl fn_801D7D88
    mr. r30, r3
    beq lbl_8007F79C
    lis r3, lbl_80222BA8@ha
    li r4, 0x14
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    mr. r31, r3
    beq lbl_8007F794
    mr r4, r28
    mr r5, r29
    bl fn_8007FE1C
    lis r4, fn_8007FDE8@ha
    mr r3, r30
    addi r5, r4, fn_8007FDE8@l
    mr r6, r31
    li r4, 0xe0
    bl fn_801D8F38
    lis r4, fn_8007F7E0@ha
    mr r3, r30
    addi r4, r4, fn_8007F7E0@l
    mr r5, r26
    mr r6, r27
    bl fn_801D8520
    lis r4, fn_8007F7B0@ha
    mr r3, r30
    addi r4, r4, fn_8007F7B0@l
    li r5, 0x0
    bl GObj_CreateProcWithCallback
    b lbl_8007F79C
lbl_8007F794:
    mr r3, r30
    bl fn_801D7E68
lbl_8007F79C:
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8007F7B0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r4, 0x2c(r3)
    lwz r0, 0x4(r4)
    clrlwi. r0, r0, 31
    beq lbl_8007F7D0
    bl fn_801D7E68
lbl_8007F7D0:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (27/09/26 15:31) — T5.38: C del port. */
#include "game/game.h"
#include "game/gobj.h"
#include "game/slib.h"

/* pantalla de texto en curso (0x14 B): +0 flags (1 = tiene texto), +4/+8/+0xC/+0x10 cursor y tamaño */
extern gu32 lbl_80277104;
extern gu32 lbl_80277100;
extern u8 lbl_8020ADA4[];
/* RKO (10/10/26 08:16) — T5.58: fn_8007FE1C inicia los datos d recién reservados (r3 en el asm de fn_8007F6E0, que
 * pasa a y b en r4/r5); el port pasaba (a, b) y escribía en la dirección a (tools/protoxtu.py) */
void fn_8007FE1C(void* p, s32 a, s32 b);
void fn_8007FDE8(void* p);
void fn_8007F7E0(HSD_GObj* g, int pass);
void fn_801D8F38(HSD_GObj* gobj, u8 kind, void* remove, void* data);
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
void fn_8007F7B0(HSD_GObj* g);
#define TS(o) (((gu32*)(DP(u8, lbl_80277104.v) + (o)))->v)

static void ada4_clear(void) {
    s32 k;

    for (k = 0; k < 0x10; k += 4) ((gu32*)(lbl_8020ADA4 + k))->v = 0;
}

s32 fn_8007F5B0(s32 mask) {
    if (lbl_80277104.v == 0) return 0;
    TS(0) &= mask;
    return TS(0);
}

s32 fn_8007F5DC(s32 f) {
    if (lbl_80277104.v == 0) return 0;
    TS(0) |= f;
    return TS(0);
}

/* reiniciar la pantalla en curso (cada escena) */
void fn_8007F608(void) {
    if (lbl_80277104.v == 0) return;
    TS(8) = 0;
    TS(4) = 0;
    TS(0x10) = 0;
    TS(0xC) = 0;
    TS(0) &= ~1u;
}

void fn_8007F648(void* p) {
    lbl_80277104.v = 0;
    ada4_clear();
    SLIB_M_Free(GADDR(lbl_80222BA8), p);
}

void fn_8007F694(u8* p) {
    ((gu32*)p)[0].v = 0;
    ((gu32*)p)[2].v = 0;
    ((gu32*)p)[1].v = 0;
    ((gu32*)p)[4].v = 0;
    ((gu32*)p)[3].v = 0;
    DP_SET(lbl_80277104.v, p);
}

void fn_8007F6B4(void) {
    ((gu32*)lbl_8020ADA4)->v = 0;
    lbl_80277104.v = 0;
    ((gu32*)(lbl_8020ADA4 + 4))->v = 0;
    ((gu32*)(lbl_8020ADA4 + 8))->v = 0;
    ((gu32*)(lbl_8020ADA4 + 0xC))->v = 0;
}

void set_DAT_80277100_to_0(void) { lbl_80277100.v = 0; }

/* GObj de texto (clase 0xB000) con sus datos de 0x14 B, dibujo fn_8007F7E0 y proceso que lo borra al acabar */
void fn_8007F6E0(s32 gx_link, s32 prio, s32 a, s32 b) {
    HSD_GObj* g;
    void* d;

    if (lbl_80277100.v != 0) return;
    g = fn_801D7D88(0xB000, 0x28, 0xFF);
    if (g == NULL) return;
    d = F_LoadMalloc(lbl_80222BA8, 0x14);
    if (d == NULL) {
        fn_801D7E68(g);
        return;
    }
    fn_8007FE1C(d, a, b);
    fn_801D8F38(g, 0xE0, GFNP(fn_8007FDE8), d);
    fn_801D8520(g, GFNP(fn_8007F7E0), (u8)gx_link, (u8)prio);
    GObj_CreateProcWithCallback(g, GFNP(fn_8007F7B0), 0);
}

void fn_8007F7B0(HSD_GObj* g) {
    if (((gu32*)(DP(u8, g->user_data) + 4))->v & 1) fn_801D7E68(g);
}
#endif
