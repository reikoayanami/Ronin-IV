/* RKO (16/10/26 14:34) — T5.67: game/code_80013324.c (0x80013324-0x80013A4C, G4NJDA; el hueco entre slib_memory.c y pad0.c: pantalla de depuración; sin parches de SCON4; decomp propio desde el asm de GNT4). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GLIB_DPrintf();
extern u8 lbl_80222E70[];
extern const u8 lbl_80277DA8[5];
extern const u8 lbl_80277DB0[5];
extern const u8 lbl_80277DB8[3];
extern const u8 lbl_80277DBC[3];
void sound_queue_add();
void fn_80013324();
void fn_80013374();
void update_dbg_display_index();
void print_space_if_terminal();
void print_gt_if_terminal();
void fn_80013680();
void fn_800138D4();
void fn_8001397C();
void fn_80013A10();

asm void fn_80013324() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r4, 0x1
    stw r0, 0x14(r1)
    beq lbl_80013358
    bge lbl_80013364
    cmpwi r4, 0x0
    bge lbl_80013348
    b lbl_80013364
lbl_80013348:
    la r3, lbl_80277DA8(r2)
    crclr 6
    bl GLIB_DPrintf
    b lbl_80013364
lbl_80013358:
    la r3, lbl_80277DB0(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80013364:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80013374() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    extsh r0, r30
    stw r29, 0x14(r1)
    mr r29, r3
    lha r3, 0x0(r3)
    cmpw r3, r0
    bge lbl_800133AC
    sth r30, 0x0(r29)
lbl_800133AC:
    lha r3, 0x0(r29)
    extsh r0, r31
    cmpw r3, r0
    ble lbl_800133C0
    sth r31, 0x0(r29)
lbl_800133C0:
    lis r4, lbl_80222E70@ha
    lis r3, 0xfff4
    addi r4, r4, lbl_80222E70@l
    lwz r5, 0x24(r4)
    subi r0, r3, 0x4
    and. r0, r5, r0
    beq lbl_800133E4
    li r3, 0x0
    b lbl_800134AC
lbl_800133E4:
    rlwinm. r0, r6, 0, 24, 27
    beq lbl_800133F4
    mr r4, r5
    b lbl_800133F8
lbl_800133F4:
    lwz r4, 0x20(r4)
lbl_800133F8:
    lis r3, 0x8
    addi r0, r3, 0x2
    and. r0, r4, r0
    beq lbl_80013450
    clrlwi. r0, r6, 28
    beq lbl_80013428
    li r3, 0x300
    li r4, 0x2
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_80013428:
    lha r3, 0x0(r29)
    extsh r0, r31
    addi r3, r3, 0x1
    sth r3, 0x0(r29)
    lha r3, 0x0(r29)
    cmpw r3, r0
    ble lbl_80013448
    sth r30, 0x0(r29)
lbl_80013448:
    li r3, 0x1
    b lbl_800134AC
lbl_80013450:
    lis r3, 0x4
    addi r0, r3, 0x1
    and. r0, r4, r0
    beq lbl_800134A8
    clrlwi. r0, r6, 28
    beq lbl_80013480
    li r3, 0x300
    li r4, 0x2
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_80013480:
    lha r3, 0x0(r29)
    extsh r0, r30
    subi r3, r3, 0x1
    sth r3, 0x0(r29)
    lha r3, 0x0(r29)
    cmpw r3, r0
    bge lbl_800134A0
    sth r31, 0x0(r29)
lbl_800134A0:
    li r3, -0x1
    b lbl_800134AC
lbl_800134A8:
    li r3, 0x0
lbl_800134AC:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void update_dbg_display_index() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r28, r4
    extsh r0, r28
    mr r27, r3
    mr r29, r5
    mr r30, r6
    lha r31, 0x0(r3)
    cmpw r31, r0
    bge lbl_800134FC
    sth r28, 0x0(r27)
lbl_800134FC:
    lha r3, 0x0(r27)
    extsh r0, r29
    cmpw r3, r0
    ble lbl_80013510
    sth r29, 0x0(r27)
lbl_80013510:
    lis r4, lbl_80222E70@ha
    lis r3, 0xfff1
    addi r4, r4, lbl_80222E70@l
    lwz r5, 0x24(r4)
    subi r0, r3, 0x10
    and. r0, r5, r0
    beq lbl_80013534
    li r3, 0x0
    b lbl_800135FC
lbl_80013534:
    rlwinm. r0, r30, 0, 24, 27
    beq lbl_80013544
    mr r26, r5
    b lbl_80013548
lbl_80013544:
    lwz r26, 0x20(r4)
lbl_80013548:
    lis r3, 0x8
    addi r0, r3, 0x2
    and. r0, r26, r0
    beq lbl_80013598
    clrlwi. r0, r30, 28
    beq lbl_80013578
    li r3, 0x300
    li r4, 0x2
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_80013578:
    lha r3, 0x0(r27)
    extsh r0, r29
    addi r3, r3, 0x1
    sth r3, 0x0(r27)
    lha r3, 0x0(r27)
    cmpw r3, r0
    ble lbl_80013598
    sth r28, 0x0(r27)
lbl_80013598:
    lis r3, 0x4
    addi r0, r3, 0x1
    and. r0, r26, r0
    beq lbl_800135E8
    clrlwi. r0, r30, 28
    beq lbl_800135C8
    li r3, 0x300
    li r4, 0x2
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_800135C8:
    lha r3, 0x0(r27)
    extsh r0, r28
    subi r3, r3, 0x1
    sth r3, 0x0(r27)
    lha r3, 0x0(r27)
    cmpw r3, r0
    bge lbl_800135E8
    sth r29, 0x0(r27)
lbl_800135E8:
    lha r0, 0x0(r27)
    subf r3, r31, r0
    subf r0, r0, r31
    or r0, r3, r0
    srwi r3, r0, 31
lbl_800135FC:
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void print_space_if_terminal() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lbz r0, 0x4(r3)
    cmpwi r0, 0x0
    beq lbl_8001362C
    b lbl_80013638
lbl_8001362C:
    la r3, lbl_80277DB8(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80013638:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void print_gt_if_terminal() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lbz r0, 0x4(r3)
    cmpwi r0, 0x0
    beq lbl_80013664
    b lbl_80013670
lbl_80013664:
    la r3, lbl_80277DBC(r2)
    crclr 6
    bl GLIB_DPrintf
lbl_80013670:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80013680() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    lis r3, lbl_80222E70@ha
    lwz r4, 0x18(r30)
    addi r0, r3, lbl_80222E70@l
    mr r31, r0
    cmplwi r4, 0x0
    beq lbl_800136B4
    mr r31, r4
lbl_800136B4:
    lis r3, 0xfff1
    lwz r4, 0x24(r31)
    subi r0, r3, 0x10
    and. r0, r4, r0
    bne lbl_800138BC
    lbz r0, 0x5(r30)
    cmpwi r0, 0x1
    beq lbl_80013790
    bge lbl_800136E4
    cmpwi r0, 0x0
    bge lbl_800136F0
    b lbl_800138BC
lbl_800136E4:
    cmpwi r0, 0x3
    bge lbl_800138BC
    b lbl_80013820
lbl_800136F0:
    lis r3, 0x2
    lwz r4, 0x20(r31)
    addi r0, r3, 0x4
    and. r0, r4, r0
    beq lbl_80013740
    li r3, 0x300
    li r4, 0x2
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lbz r3, 0x7(r30)
    lbz r0, 0x6(r30)
    cmplw r3, r0
    blt lbl_80013738
    li r0, 0x1
    stb r0, 0x7(r30)
    b lbl_80013740
lbl_80013738:
    addi r0, r3, 0x1
    stb r0, 0x7(r30)
lbl_80013740:
    lis r3, 0x1
    lwz r4, 0x20(r31)
    addi r0, r3, 0x8
    and. r0, r4, r0
    beq lbl_800138BC
    li r3, 0x300
    li r4, 0x2
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lbz r3, 0x7(r30)
    cmplwi r3, 0x1
    bne lbl_80013784
    lbz r0, 0x6(r30)
    stb r0, 0x7(r30)
    b lbl_800138BC
lbl_80013784:
    subi r0, r3, 0x1
    stb r0, 0x7(r30)
    b lbl_800138BC
lbl_80013790:
    lwz r0, 0x20(r31)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_800137D8
    li r3, 0x300
    li r4, 0x2
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lbz r3, 0x7(r30)
    lbz r0, 0x6(r30)
    cmplw r3, r0
    blt lbl_800137D0
    li r0, 0x1
    stb r0, 0x7(r30)
    b lbl_800137D8
lbl_800137D0:
    addi r0, r3, 0x1
    stb r0, 0x7(r30)
lbl_800137D8:
    lwz r0, 0x20(r31)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_800138BC
    li r3, 0x300
    li r4, 0x2
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lbz r3, 0x7(r30)
    cmplwi r3, 0x1
    bne lbl_80013814
    lbz r0, 0x6(r30)
    stb r0, 0x7(r30)
    b lbl_800138BC
lbl_80013814:
    subi r0, r3, 0x1
    stb r0, 0x7(r30)
    b lbl_800138BC
lbl_80013820:
    lis r3, 0x8
    lwz r4, 0x20(r31)
    addi r0, r3, 0x2
    and. r0, r4, r0
    beq lbl_80013870
    li r3, 0x300
    li r4, 0x2
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lbz r3, 0x7(r30)
    lbz r0, 0x6(r30)
    cmplw r3, r0
    blt lbl_80013868
    li r0, 0x1
    stb r0, 0x7(r30)
    b lbl_80013870
lbl_80013868:
    addi r0, r3, 0x1
    stb r0, 0x7(r30)
lbl_80013870:
    lis r3, 0x4
    lwz r4, 0x20(r31)
    addi r0, r3, 0x1
    and. r0, r4, r0
    beq lbl_800138BC
    li r3, 0x300
    li r4, 0x2
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    lbz r3, 0x7(r30)
    cmplwi r3, 0x1
    bne lbl_800138B4
    lbz r0, 0x6(r30)
    stb r0, 0x7(r30)
    b lbl_800138BC
lbl_800138B4:
    subi r0, r3, 0x1
    stb r0, 0x7(r30)
lbl_800138BC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800138D4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, 0x100
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r12, 0x8(r3)
    lwz r3, 0x10(r3)
    mtctr r12
    bctrl
    li r31, 0x1
    b lbl_80013944
lbl_80013908:
    lbz r0, 0x7(r30)
    cmpw r31, r0
    bne lbl_80013920
    mr r3, r30
    bl print_gt_if_terminal
    b lbl_80013928
lbl_80013920:
    mr r3, r30
    bl print_space_if_terminal
lbl_80013928:
    lwz r12, 0x8(r30)
    addi r0, r31, 0x100
    clrlwi r4, r0, 16
    lwz r3, 0x10(r30)
    mtctr r12
    bctrl
    addi r31, r31, 0x1
lbl_80013944:
    lbz r0, 0x6(r30)
    cmpw r31, r0
    ble lbl_80013908
    lwz r12, 0x8(r30)
    li r4, 0x1ff
    lwz r3, 0x10(r30)
    mtctr r12
    bctrl
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8001397C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lbz r3, 0x2(r3)
    cmpwi r3, 0xf0
    beq lbl_800139FC
    bge lbl_800139B8
    cmpwi r3, 0x1
    beq lbl_800139CC
    bge lbl_800139FC
    cmpwi r3, 0x0
    bge lbl_800139C4
    b lbl_800139FC
lbl_800139B8:
    cmpwi r3, 0xf8
    beq lbl_800139FC
    b lbl_800139FC
lbl_800139C4:
    addi r0, r3, 0x1
    stb r0, 0x2(r31)
lbl_800139CC:
    lbz r0, 0x3(r31)
    cmplwi r0, 0x0
    bne lbl_800139F4
    mr r3, r31
    bl fn_80013680
    lwz r12, 0x8(r31)
    lwz r3, 0x10(r31)
    lbz r4, 0x7(r31)
    mtctr r12
    bctrl
lbl_800139F4:
    mr r3, r31
    bl fn_800138D4
lbl_800139FC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80013A10() {
    nofralloc
    li r6, 0x0
    li r0, 0x1
    sth r6, 0x0(r3)
    stb r6, 0x2(r3)
    stb r6, 0x3(r3)
    stb r6, 0x4(r3)
    stb r6, 0x5(r3)
    stw r4, 0x8(r3)
    stb r5, 0x6(r3)
    stb r0, 0x7(r3)
    stw r3, 0x10(r3)
    sth r6, 0x14(r3)
    sth r6, 0x16(r3)
    stw r6, 0x18(r3)
    blr
}

#else
/* RKO (16/10/26 15:16) — T5.67: C del port de code_80013324.c (la TU entera), escrito desde el asm: el selector de las
 * pantallas de depuración (los menús de code_80044b80.c lo usan; frontera del modo híbrido de T5.66 en la partida real).
 * Selector S (0x1C B): +0x0 s16, +0x2 estado (0 → 1 en el primer paso), +0x3 1 = solo dibujar, +0x4 ≠ 0 = sin texto,
 * +0x5 modo de los botones (0: 0x20004 sube y 0x10008 baja; 1: 0x20000 y 0x10000; 2: 0x80002 y 0x40001), +0x6 número de
 * opciones, +0x7 la elegida (1..n, en anillo), +0x8 callback (dirección de consola) que recibe (S+0x10, código: 0x100 =
 * empezar, 0x100 + i = opción i, 0x1FF = acabar, o la elegida), +0x10 su dato (S por defecto), +0x14/+0x16 s16, +0x18
 * mando (si es 0, el combinado lbl_80222E70: +0x20 pulsados, +0x24 mantenidos; con algún bit de 0xFFF0FFF0 en +0x24 no se
 * mueve nada). Cada movimiento suena (sound_queue_add(0x300, 2, 0x7F00, 0, 0)). */
#define DS_W(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define DS_H(p, o) (((gs16*)((u8*)(p) + (o)))->v)
#define DS_B(p, o) (((u8*)(p))[o])

extern u8 lbl_80222E70[];          /* mando combinado del frame */
extern const u8 lbl_80277DA8[];    /* "Off\n" */
extern const u8 lbl_80277DB0[];    /* "On \n" */
extern const u8 lbl_80277DB8[];    /* "  " */
extern const u8 lbl_80277DBC[];    /* "> " */
void GLIB_DPrintf(const char* fmt, ...);                                  /* code_8000e000.c */
s32 sound_queue_add(s32 id, s32 snd, s32 vol, s32 delay, s32 extra);      /* sound_q.c */
void fn_80013324(void* user, s32 v);
s32 fn_80013374(s16* v, s32 lo, s32 hi, u32 flags);
s32 update_dbg_display_index(s16* v, s32 lo, s32 hi, u32 flags);
void print_space_if_terminal(void* sp);
void print_gt_if_terminal(void* sp);
void fn_80013680(void* sp);
void fn_800138D4(void* sp);
void fn_8001397C(void* sp);
void fn_80013A10(void* sp, void* cb, s32 n);

typedef void (*DbgSelCb)(void* user, s32 code);

static void ds_snd(void) { sound_queue_add(0x300, 2, 0x7F00, 0, 0); }

/* callback de interruptor: 0 → "Off\n", 1 → "On \n", otro valor nada (el dato no se mira) */
void fn_80013324(void* user, s32 v) {
    (void)user;
    switch (v) {
    case 0: GLIB_DPrintf((const char*)lbl_80277DA8); break;
    case 1: GLIB_DPrintf((const char*)lbl_80277DB0); break;
    default: break;
    }
}

/* valor s16 *v en [lo, hi] (se recorta antes), movido con el mando combinado (pulsados +0x20 o, con algún bit de 0xF0 en
 * flags, mantenidos +0x24; con algún bit de 0xFFF3FFFC mantenido, nada y 0): 0x80002 sube (de hi a lo) y devuelve 1;
 * si no, 0x40001 baja (de lo a hi) y devuelve -1; si no, 0. Con los bits 0xF de flags, suena. */
s32 fn_80013374(s16* v, s32 lo, s32 hi, u32 flags) {
    gs16* p = (gs16*)(void*)v;
    u8* pad = lbl_80222E70;
    u32 b;

    if (p->v < (s16)lo) p->v = (s16)lo;
    if (p->v > (s16)hi) p->v = (s16)hi;
    if (DS_W(pad, 0x24) & 0xFFF3FFFC) return 0;
    b = (flags & 0xF0) ? DS_W(pad, 0x24) : DS_W(pad, 0x20);
    if (b & 0x80002) {
        if (flags & 0xF) ds_snd();
        p->v = (s16)(p->v + 1);
        if (p->v > (s16)hi) p->v = (s16)lo;
        return 1;
    }
    if (b & 0x40001) {
        if (flags & 0xF) ds_snd();
        p->v = (s16)(p->v - 1);
        if (p->v < (s16)lo) p->v = (s16)hi;
        return -1;
    }
    return 0;
}

/* como fn_80013374 con la máscara 0xFFF0FFF0 y los dos sentidos en el mismo frame; devuelve 1 si *v cambió respecto al
 * valor de entrada (antes de recortarlo) y 0 si no */
s32 update_dbg_display_index(s16* v, s32 lo, s32 hi, u32 flags) {
    gs16* p = (gs16*)(void*)v;
    u8* pad = lbl_80222E70;
    s32 old = p->v;
    u32 b;

    if (p->v < (s16)lo) p->v = (s16)lo;
    if (p->v > (s16)hi) p->v = (s16)hi;
    if (DS_W(pad, 0x24) & 0xFFF0FFF0) return 0;
    b = (flags & 0xF0) ? DS_W(pad, 0x24) : DS_W(pad, 0x20);
    if (b & 0x80002) {
        if (flags & 0xF) ds_snd();
        p->v = (s16)(p->v + 1);
        if (p->v > (s16)hi) p->v = (s16)lo;
    }
    if (b & 0x40001) {
        if (flags & 0xF) ds_snd();
        p->v = (s16)(p->v - 1);
        if (p->v < (s16)lo) p->v = (s16)hi;
    }
    return (s32)(((u32)(p->v - old) | (u32)(old - p->v)) >> 31);
}

/* sangría de una opción sin elegir ("  ") y marca de la elegida ("> "), salvo con texto desactivado (+0x4) */
void print_space_if_terminal(void* sp) {
    if (DS_B(sp, 0x4) == 0) GLIB_DPrintf((const char*)lbl_80277DB8);
}

void print_gt_if_terminal(void* sp) {
    if (DS_B(sp, 0x4) == 0) GLIB_DPrintf((const char*)lbl_80277DBC);
}

/* subir: la elegida + 1, o 1 si ya era ≥ n (cmplw); bajar: − 1, o n si era 1 */
static void ds_up(u8* s) {
    ds_snd();
    if (DS_B(s, 0x7) >= DS_B(s, 0x6)) {
        DS_B(s, 0x7) = 1;
    } else {
        DS_B(s, 0x7) = (u8)(DS_B(s, 0x7) + 1);
    }
}

static void ds_down(u8* s) {
    ds_snd();
    if (DS_B(s, 0x7) == 1) {
        DS_B(s, 0x7) = DS_B(s, 0x6);
    } else {
        DS_B(s, 0x7) = (u8)(DS_B(s, 0x7) - 1);
    }
}

/* mover la elegida con el mando (+0x18 o el combinado) según el modo +0x5 (0, 1, 2; otro, nada) */
void fn_80013680(void* sp) {
    u8* s = (u8*)sp;
    u32 pa = GADDR(lbl_80222E70);

    if (DS_W(s, 0x18) != 0) pa = DS_W(s, 0x18);
    if (DP(gu32, pa + 0x24)->v & 0xFFF0FFF0) return;
    switch (DS_B(s, 0x5)) {
    case 0:
        if (DP(gu32, pa + 0x20)->v & 0x20004) ds_up(s);
        if (DP(gu32, pa + 0x20)->v & 0x10008) ds_down(s);
        break;
    case 1:
        if (DP(gu32, pa + 0x20)->v & 0x20000) ds_up(s);
        if (DP(gu32, pa + 0x20)->v & 0x10000) ds_down(s);
        break;
    case 2:
        if (DP(gu32, pa + 0x20)->v & 0x80002) ds_up(s);
        if (DP(gu32, pa + 0x20)->v & 0x40001) ds_down(s);
        break;
    default:
        break;
    }
}

/* dibujar: callback 0x100, por opción i = 1..n la marca y el callback 0x100 + i (u16), y el callback 0x1FF */
void fn_800138D4(void* sp) {
    u8* s = (u8*)sp;
    s32 i;

    GFNCALL(DbgSelCb, DS_W(s, 0x8))(DP(void, DS_W(s, 0x10)), 0x100);
    for (i = 1; i <= DS_B(s, 0x6); i++) {
        if (i == DS_B(s, 0x7)) {
            print_gt_if_terminal(s);
        } else {
            print_space_if_terminal(s);
        }
        GFNCALL(DbgSelCb, DS_W(s, 0x8))(DP(void, DS_W(s, 0x10)), (u16)(i + 0x100));
    }
    GFNCALL(DbgSelCb, DS_W(s, 0x8))(DP(void, DS_W(s, 0x10)), 0x1FF);
}

/* paso por frame: estado 0 → 1 y sigue; en 1, sin +0x3, mover (fn_80013680) y callback con la elegida; después
 * dibujar. Otros estados (0xF0, 0xF8…), nada. */
void fn_8001397C(void* sp) {
    u8* s = (u8*)sp;

    switch (DS_B(s, 0x2)) {
    case 0:
        DS_B(s, 0x2) = (u8)(DS_B(s, 0x2) + 1);
        /* fallthrough */
    case 1:
        if (DS_B(s, 0x3) == 0) {
            fn_80013680(s);
            GFNCALL(DbgSelCb, DS_W(s, 0x8))(DP(void, DS_W(s, 0x10)), DS_B(s, 0x7));
        }
        fn_800138D4(s);
        break;
    default:
        break;
    }
}

/* iniciar el selector: todo a 0, callback cb, n opciones, la 1 elegida y S como dato */
void fn_80013A10(void* sp, void* cb, s32 n) {
    u8* s = (u8*)sp;

    DS_H(s, 0x0) = 0;
    DS_B(s, 0x2) = 0;
    DS_B(s, 0x3) = 0;
    DS_B(s, 0x4) = 0;
    DS_B(s, 0x5) = 0;
    DS_W(s, 0x8) = GA_RAW(cb);
    DS_B(s, 0x6) = (u8)n;
    DS_B(s, 0x7) = 1;
    DS_W(s, 0x10) = GADDR(s);
    DS_H(s, 0x14) = 0;
    DS_H(s, 0x16) = 0;
    DS_W(s, 0x18) = 0;
}
#undef DS_W
#undef DS_H
#undef DS_B
#endif
