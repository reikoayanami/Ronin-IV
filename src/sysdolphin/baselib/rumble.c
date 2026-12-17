/* RKO (27/09/26 15:46) — T5.39: sysdolphin/baselib/rumble.c (0x801C47BC-0x801C4F18, G4NJDA; decomp propio desde el asm de GNT4 — KAR no se copia): vibración de los mandos de HSD (listas de órdenes por mando, intérprete de secuencias y motor). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void OSDisableInterrupts();
void OSRestoreInterrupts();
void PADControlMotor();
void _restgpr_25();
void _restgpr_27();
void _savegpr_25();
void _savegpr_27();
extern u8 lbl_8021A7A8[];
extern u8 lbl_8024C7C0[];
extern u8 lbl_8024CA18[];
void HSD_PadRumbleOffH();
void HSD_PadRumbleRemove();
void HSD_PadRumbleRemoveAll();
void HSD_PadRumbleAdd();
void HSD_PadRumbleSetMaxList();
void HSD_PadRumbleInterpret1();
void HSD_PadRumbleInterpret();
void HSD_PadRumbleInit();

asm void HSD_PadRumbleOffH() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl OSDisableInterrupts
    clrlwi r0, r31, 24
    lis r4, lbl_8024CA18@ha
    mulli r5, r0, 0xc
    li r6, 0x0
    addi r0, r4, lbl_8024CA18@l
    add r4, r0, r5
    stb r6, 0x2(r4)
    bl OSRestoreInterrupts
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_PadRumbleRemove() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    clrlwi r0, r3, 24
    mulli r4, r0, 0xc
    lis r3, lbl_8024CA18@ha
    stw r31, 0xc(r1)
    addi r0, r3, lbl_8024CA18@l
    add r31, r0, r4
    bl OSDisableInterrupts
    lis r4, lbl_8024C7C0@ha
    lwz r7, 0x8(r31)
    addi r5, r4, lbl_8024C7C0@l
    b lbl_801C487C
lbl_801C4840:
    lwz r6, 0x0(r7)
    addi r4, r31, 0x8
    b lbl_801C4850
lbl_801C484C:
    mr r4, r0
lbl_801C4850:
    lwz r0, 0x0(r4)
    cmplw r0, r7
    bne lbl_801C484C
    stw r6, 0x0(r4)
    lhz r4, 0x4(r31)
    lwz r0, 0x30(r5)
    subi r4, r4, 0x1
    sth r4, 0x4(r31)
    stw r0, 0x0(r7)
    stw r7, 0x30(r5)
    mr r7, r6
lbl_801C487C:
    cmplwi r7, 0x0
    bne lbl_801C4840
    bl OSRestoreInterrupts
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_PadRumbleRemoveAll() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_8024C7C0@ha
    lis r3, lbl_8024CA18@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r3, lbl_8024CA18@l
    stw r30, 0x18(r1)
    addi r30, r4, lbl_8024C7C0@l
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    li r28, 0x0
lbl_801C48CC:
    clrlwi r0, r28, 24
    mulli r0, r0, 0xc
    add r29, r31, r0
    bl OSDisableInterrupts
    lwz r5, 0x8(r29)
    b lbl_801C4920
lbl_801C48E4:
    lwz r6, 0x0(r5)
    addi r4, r29, 0x8
    b lbl_801C48F4
lbl_801C48F0:
    mr r4, r0
lbl_801C48F4:
    lwz r0, 0x0(r4)
    cmplw r0, r5
    bne lbl_801C48F0
    stw r6, 0x0(r4)
    lhz r4, 0x4(r29)
    lwz r0, 0x30(r30)
    subi r4, r4, 0x1
    sth r4, 0x4(r29)
    stw r0, 0x0(r5)
    stw r5, 0x30(r30)
    mr r5, r6
lbl_801C4920:
    cmplwi r5, 0x0
    bne lbl_801C48E4
    bl OSRestoreInterrupts
    addi r28, r28, 0x1
    cmpwi r28, 0x4
    blt lbl_801C48CC
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_PadRumbleAdd() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_25
    clrlwi r0, r3, 24
    lis r3, lbl_8024CA18@ha
    mulli r8, r0, 0xc
    lis r9, lbl_8024C7C0@ha
    addi r0, r3, lbl_8024CA18@l
    mr r25, r4
    mr r26, r5
    mr r27, r6
    mr r28, r7
    addi r31, r9, lbl_8024C7C0@l
    add r30, r0, r8
    li r29, 0x0
    bl OSDisableInterrupts
    lwz r7, 0x30(r31)
    cmplwi r7, 0x0
    beq lbl_801C4A30
    lhz r4, 0x4(r30)
    lhz r0, 0x2c(r31)
    cmplw r4, r0
    bge lbl_801C4A30
    lwz r4, 0x0(r7)
    li r0, 0x0
    addi r6, r30, 0x8
    stw r4, 0x30(r31)
    stw r25, 0x4(r7)
    stb r0, 0x8(r7)
    stb r27, 0x9(r7)
    stb r0, 0xa(r7)
    sth r0, 0xc(r7)
    sth r0, 0xe(r7)
    stw r26, 0x10(r7)
    stw r0, 0x14(r7)
    stw r28, 0x1c(r7)
    stw r28, 0x18(r7)
    b lbl_801C49FC
lbl_801C49F8:
    mr r6, r5
lbl_801C49FC:
    lwz r5, 0x0(r6)
    cmplwi r5, 0x0
    beq lbl_801C4A18
    lbz r4, 0x9(r5)
    lbz r0, 0x9(r7)
    cmplw r4, r0
    ble lbl_801C49F8
lbl_801C4A18:
    stw r5, 0x0(r7)
    li r29, 0x1
    stw r7, 0x0(r6)
    lhz r4, 0x4(r30)
    addi r0, r4, 0x1
    sth r0, 0x4(r30)
lbl_801C4A30:
    bl OSRestoreInterrupts
    mr r3, r29
    addi r11, r1, 0x30
    bl _restgpr_25
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void HSD_PadRumbleSetMaxList() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl OSDisableInterrupts
    lis r4, lbl_8024C7C0@ha
    addi r4, r4, lbl_8024C7C0@l
    sth r31, 0x2c(r4)
    bl OSRestoreInterrupts
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_PadRumbleInterpret1() {
    nofralloc
    lbz r0, 0x8(r3)
    cmplwi r0, 0x1
    bne lbl_801C4BCC
    li r3, 0x0
    blr
    b lbl_801C4BCC
lbl_801C4AA4:
    lwz r5, 0x18(r3)
    lbz r0, 0x0(r5)
    extrwi r0, r0, 3, 24
    cmpwi r0, 0x3
    beq lbl_801C4B54
    bge lbl_801C4AD4
    cmpwi r0, 0x1
    beq lbl_801C4B04
    bge lbl_801C4B2C
    cmpwi r0, 0x0
    bge lbl_801C4AE4
    b lbl_801C4BCC
lbl_801C4AD4:
    cmpwi r0, 0x5
    beq lbl_801C4BA0
    bge lbl_801C4BCC
    b lbl_801C4B7C
lbl_801C4AE4:
    lwz r0, 0x10(r3)
    cmpwi r0, -0x2
    bne lbl_801C4AF8
    li r3, 0x1
    blr
lbl_801C4AF8:
    lwz r0, 0x1c(r3)
    stw r0, 0x18(r3)
    b lbl_801C4BCC
lbl_801C4B04:
    li r0, 0x2
    stb r0, 0xa(r3)
    lwz r5, 0x18(r3)
    lhz r0, 0x0(r5)
    clrlwi r0, r0, 19
    sth r0, 0xe(r3)
    lwz r5, 0x18(r3)
    addi r0, r5, 0x2
    stw r0, 0x18(r3)
    b lbl_801C4BCC
lbl_801C4B2C:
    li r0, 0x1
    stb r0, 0xa(r3)
    lwz r5, 0x18(r3)
    lhz r0, 0x0(r5)
    clrlwi r0, r0, 19
    sth r0, 0xe(r3)
    lwz r5, 0x18(r3)
    addi r0, r5, 0x2
    stw r0, 0x18(r3)
    b lbl_801C4BCC
lbl_801C4B54:
    li r0, 0x0
    stb r0, 0xa(r3)
    lwz r5, 0x18(r3)
    lhz r0, 0x0(r5)
    clrlwi r0, r0, 19
    sth r0, 0xe(r3)
    lwz r5, 0x18(r3)
    addi r0, r5, 0x2
    stw r0, 0x18(r3)
    b lbl_801C4BCC
lbl_801C4B7C:
    lhz r0, 0x0(r5)
    clrlwi r0, r0, 19
    sth r0, 0xc(r3)
    lwz r5, 0x18(r3)
    addi r0, r5, 0x2
    stw r0, 0x18(r3)
    lwz r0, 0x18(r3)
    stw r0, 0x14(r3)
    b lbl_801C4BCC
lbl_801C4BA0:
    lhz r5, 0xc(r3)
    subi r5, r5, 0x1
    clrlwi. r0, r5, 16
    sth r5, 0xc(r3)
    beq lbl_801C4BC0
    lwz r0, 0x14(r3)
    stw r0, 0x18(r3)
    b lbl_801C4BCC
lbl_801C4BC0:
    lwz r5, 0x18(r3)
    addi r0, r5, 0x2
    stw r0, 0x18(r3)
lbl_801C4BCC:
    lhz r0, 0xe(r3)
    cmplwi r0, 0x0
    beq lbl_801C4AA4
    lbz r0, 0xa(r3)
    stb r0, 0x0(r4)
    lhz r4, 0xe(r3)
    subi r0, r4, 0x1
    sth r0, 0xe(r3)
    lwz r4, 0x10(r3)
    cmpwi r4, -0x1
    beq lbl_801C4C14
    cmpwi r4, -0x2
    beq lbl_801C4C14
    subic. r0, r4, 0x1
    stw r0, 0x10(r3)
    bne lbl_801C4C14
    li r3, 0x1
    blr
lbl_801C4C14:
    li r3, 0x0
    blr
}

asm void HSD_PadRumbleInterpret() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r11, r1, 0x20
    bl _savegpr_27
    lis r4, lbl_8024CA18@ha
    lis r3, lbl_8024C7C0@ha
    addi r0, r4, lbl_8024CA18@l
    li r27, 0x0
    mr r30, r0
    addi r31, r3, lbl_8024C7C0@l
lbl_801C4C48:
    lbz r0, 0x2(r30)
    stb r0, 0x1(r30)
    lwz r29, 0x8(r30)
    b lbl_801C4CAC
lbl_801C4C58:
    lwz r28, 0x0(r29)
    mr r3, r29
    addi r4, r30, 0x1
    bl HSD_PadRumbleInterpret1
    cmpwi r3, 0x0
    beq lbl_801C4CA8
    addi r3, r30, 0x8
    b lbl_801C4C7C
lbl_801C4C78:
    mr r3, r0
lbl_801C4C7C:
    lwz r0, 0x0(r3)
    cmplw r0, r29
    bne lbl_801C4C78
    lwz r0, 0x0(r29)
    stw r0, 0x0(r3)
    lhz r3, 0x4(r30)
    lwz r0, 0x30(r31)
    subi r3, r3, 0x1
    sth r3, 0x4(r30)
    stw r0, 0x0(r29)
    stw r29, 0x30(r31)
lbl_801C4CA8:
    mr r29, r28
lbl_801C4CAC:
    cmplwi r29, 0x0
    bne lbl_801C4C58
    lbz r3, 0x1(r30)
    lbz r0, 0x0(r30)
    cmplw r3, r0
    beq lbl_801C4D1C
    cmpwi r3, 0x1
    beq lbl_801C4CF8
    bge lbl_801C4CDC
    cmpwi r3, 0x0
    bge lbl_801C4CE8
    b lbl_801C4D14
lbl_801C4CDC:
    cmpwi r3, 0x3
    bge lbl_801C4D14
    b lbl_801C4D08
lbl_801C4CE8:
    mr r3, r27
    li r4, 0x2
    bl PADControlMotor
    b lbl_801C4D14
lbl_801C4CF8:
    mr r3, r27
    li r4, 0x0
    bl PADControlMotor
    b lbl_801C4D14
lbl_801C4D08:
    mr r3, r27
    li r4, 0x1
    bl PADControlMotor
lbl_801C4D14:
    lbz r0, 0x1(r30)
    stb r0, 0x0(r30)
lbl_801C4D1C:
    addi r27, r27, 0x1
    addi r30, r30, 0xc
    cmpwi r27, 0x4
    blt lbl_801C4C48
    addi r11, r1, 0x20
    bl _restgpr_27
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_PadRumbleInit() {
    nofralloc
    stwu r1, -0x30(r1)
    lis r5, lbl_8024C7C0@ha
    clrlwi. r6, r3, 16
    stw r31, 0x2c(r1)
    addi r5, r5, lbl_8024C7C0@l
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    stw r28, 0x20(r1)
    sth r3, 0x2c(r5)
    stw r4, 0x30(r5)
    beq lbl_801C4EAC
    subic. r0, r6, 0x1
    li r4, 0x0
    ble lbl_801C4E9C
    cmpwi r0, 0x8
    subi r7, r6, 0x9
    ble lbl_801C4E68
    addi r6, r7, 0x7
    li r3, 0x0
    srwi r6, r6, 3
    mtctr r6
    cmpwi r7, 0x0
    ble lbl_801C4E68
lbl_801C4DA0:
    addi r6, r4, 0x1
    lwz r8, 0x30(r5)
    slwi r7, r6, 5
    addi r11, r4, 0x3
    add r7, r8, r7
    addi r6, r4, 0x2
    stwx r7, r8, r3
    slwi r12, r6, 5
    addi r9, r4, 0x5
    addi r7, r4, 0x8
    lwz r29, 0x30(r5)
    addi r10, r4, 0x4
    slwi r11, r11, 5
    slwi r31, r9, 5
    add r28, r29, r12
    addi r12, r3, 0x20
    stwx r28, r29, r12
    slwi r29, r10, 5
    addi r28, r3, 0x40
    addi r30, r3, 0x60
    lwz r10, 0x30(r5)
    addi r12, r3, 0x80
    addi r8, r4, 0x6
    addi r6, r4, 0x7
    add r9, r10, r11
    slwi r7, r7, 5
    stwx r9, r10, r28
    slwi r11, r8, 5
    slwi r9, r6, 5
    addi r10, r3, 0xa0
    lwz r28, 0x30(r5)
    addi r8, r3, 0xc0
    addi r6, r3, 0xe0
    addi r3, r3, 0x100
    add r29, r28, r29
    addi r4, r4, 0x8
    stwx r29, r28, r30
    lwz r28, 0x30(r5)
    add r31, r28, r31
    stwx r31, r28, r12
    lwz r12, 0x30(r5)
    add r11, r12, r11
    stwx r11, r12, r10
    lwz r10, 0x30(r5)
    add r9, r10, r9
    stwx r9, r10, r8
    lwz r8, 0x30(r5)
    add r7, r8, r7
    stwx r7, r8, r6
    bdnz lbl_801C4DA0
lbl_801C4E68:
    subf r3, r4, r0
    slwi r6, r4, 5
    mtctr r3
    cmpw r4, r0
    bge lbl_801C4E9C
lbl_801C4E7C:
    addi r0, r4, 0x1
    lwz r3, 0x30(r5)
    slwi r0, r0, 5
    addi r4, r4, 0x1
    add r0, r3, r0
    stwx r0, r3, r6
    addi r6, r6, 0x20
    bdnz lbl_801C4E7C
lbl_801C4E9C:
    lwz r3, 0x30(r5)
    slwi r0, r4, 5
    li r4, 0x0
    stwx r4, r3, r0
lbl_801C4EAC:
    lis r4, lbl_8021A7A8@ha
    lis r3, lbl_8024CA18@ha
    addi r6, r4, lbl_8021A7A8@l
    lwz r5, 0x0(r6)
    lwz r4, 0x4(r6)
    stwu r5, lbl_8024CA18@l(r3)
    lwz r0, 0x8(r6)
    stw r4, 0x4(r3)
    stw r0, 0x8(r3)
    stw r5, 0xc(r3)
    stw r4, 0x10(r3)
    stw r0, 0x14(r3)
    stw r5, 0x18(r3)
    stw r4, 0x1c(r3)
    stw r0, 0x20(r3)
    stw r5, 0x24(r3)
    stw r4, 0x28(r3)
    stw r0, 0x2c(r3)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    stw r5, 0x8(r1)
    lwz r28, 0x20(r1)
    stw r4, 0xc(r1)
    stw r0, 0x10(r1)
    addi r1, r1, 0x30
    blr
}

#else
#include <string.h>
/* RKO (27/09/26 15:47) — T5.39: C del port de la vibración de HSD, escrito desde el asm de GNT4. */
/* por mando (0xC B en lbl_8024CA18): +0 motor aplicado, +1 motor de este frame, +2 motor fijo, +4 órdenes, +8 lista.
 * orden (0x20 B, de la reserva lbl_8024C7C0+0x30): +0 siguiente, +4 id, +8 pausada, +9 prioridad, +0xA motor,
 * +0xC vueltas, +0xE frames, +0x10 duración (-1/-2 sin fin), +0x14 inicio del bucle, +0x18 guion, +0x1C inicio */
typedef struct DISC_STRUCT RumbleCmd {
    u32 next;
    s32 id;
    u8 paused;
    u8 prio;
    u8 motor;
    u8 padB;
    u16 loops;
    u16 frames;
    s32 duration;
    u32 loop_start;
    u32 script;
    u32 script_start;
} RumbleCmd;
GMEM_ASSERT_SIZE(RumbleCmd, 0x20);

typedef struct DISC_STRUCT RumblePad {
    u8 cur, next, fixed, pad3;
    u16 count;
    u16 pad6;
    u32 list;
} RumblePad;
GMEM_ASSERT_SIZE(RumblePad, 0xC);

extern RumblePad lbl_8024CA18[4];
extern u8 lbl_8024C7C0[];           /* HSD_PadLibData: +0x2C máximo por mando (u16), +0x30 reserva libre */
extern u8 lbl_8021A7A8[];           /* mando vacío */
void PADControlMotor(s32 chan, u32 cmd);
int OSDisableInterrupts(void);
int OSRestoreInterrupts(int level);
#define POOL() (((gu32*)(lbl_8024C7C0 + 0x30))->v)
#define MAXLIST() (((gu16*)(lbl_8024C7C0 + 0x2C))->v)
#define CMD(a) DP(RumbleCmd, (a))

void HSD_PadRumbleOffH(u8 chan) {
    int e = OSDisableInterrupts();

    lbl_8024CA18[chan].fixed = 0;
    OSRestoreInterrupts(e);
}

/* quitar la orden c de la lista del mando y devolverla a la reserva */
static void rumble_unlink(RumblePad* p, RumbleCmd* c) {
    gu32* link = (gu32*)((u8*)p + 8);

    while (link->v != GADDR(c)) link = (gu32*)DP(u8, link->v);
    link->v = c->next;
    p->count--;
    c->next = POOL();
    POOL() = GADDR(c);
}

void HSD_PadRumbleRemove(u8 chan) {
    RumblePad* p = &lbl_8024CA18[chan];
    int e = OSDisableInterrupts();
    u32 a = p->list;

    while (a != 0) {
        u32 next = CMD(a)->next;

        rumble_unlink(p, CMD(a));
        a = next;
    }
    OSRestoreInterrupts(e);
}

void HSD_PadRumbleRemoveAll(void) {
    u8 i;

    for (i = 0; i < 4; i++) HSD_PadRumbleRemove(i);
}

/* nueva orden en el mando chan, ordenada por prioridad (las iguales, detrás); 0 si no quedan o la lista está llena */
s32 HSD_PadRumbleAdd(u8 chan, s32 id, s32 duration, u8 prio, u32 script) {
    RumblePad* p = &lbl_8024CA18[chan];
    s32 ok = 0;
    int e = OSDisableInterrupts();
    RumbleCmd* c = CMD(POOL());

    if (c != NULL && p->count < MAXLIST()) {
        gu32* link = (gu32*)((u8*)p + 8);

        POOL() = c->next;
        c->id = id;
        c->paused = 0;
        c->prio = prio;
        c->motor = 0;
        c->loops = 0;
        c->frames = 0;
        c->duration = duration;
        c->loop_start = 0;
        c->script_start = script;
        c->script = script;
        while (link->v != 0 && CMD(link->v)->prio <= c->prio) link = (gu32*)DP(u8, link->v);
        c->next = link->v;
        ok = 1;
        link->v = GADDR(c);
        p->count++;
    }
    OSRestoreInterrupts(e);
    return ok;
}

void HSD_PadRumbleSetMaxList(s16 n) {
    int e = OSDisableInterrupts();

    MAXLIST() = (u16)n;
    OSRestoreInterrupts(e);
}

/* un frame de una orden: escribe su motor en *motor; 1 si ha terminado. Guion de u16: bits 13-15 código
 * (0 fin/repetir, 1 motor 2, 2 motor 1, 3 motor 0 durante n frames, 4 bucle de n vueltas, 5 fin de bucle) */
s32 HSD_PadRumbleInterpret1(RumbleCmd* c, u8* motor) {
    if (c->paused == 1) return 0;
    while (c->frames == 0) {
        u8* s = DP(u8, c->script);

        switch ((s[0] >> 5) & 7) {
        case 0:
            if (c->duration == -2) return 1;
            c->script = c->script_start;
            break;
        case 1:
        case 2:
        case 3:
            c->motor = (u8)(3 - ((s[0] >> 5) & 7));
            c->frames = ((gu16*)s)->v & 0x1FFF;
            c->script += 2;
            break;
        case 4:
            c->loops = ((gu16*)s)->v & 0x1FFF;
            c->script += 2;
            c->loop_start = c->script;
            break;
        case 5:
            if (--c->loops != 0) {
                c->script = c->loop_start;
            } else {
                c->script += 2;
            }
            break;
        default:
            break;
        }
    }
    *motor = c->motor;
    c->frames--;
    if (c->duration != -1 && c->duration != -2) {
        if (--c->duration == 0) return 1;
    }
    return 0;
}

/* cada frame: motor fijo, luego cada orden (las terminadas vuelven a la reserva); si cambia, PADControlMotor */
void HSD_PadRumbleInterpret(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        RumblePad* p = &lbl_8024CA18[i];
        u32 a;

        p->next = p->fixed;
        a = p->list;
        while (a != 0) {
            u32 next = CMD(a)->next;

            if (HSD_PadRumbleInterpret1(CMD(a), (u8*)p + 1)) rumble_unlink(p, CMD(a));
            a = next;
        }
        if (p->next != p->cur) {
            switch (p->next) {
            case 0: PADControlMotor(i, 2); break;
            case 1: PADControlMotor(i, 0); break;
            case 2: PADControlMotor(i, 1); break;
            }
            p->cur = p->next;
        }
    }
}

/* reserva de n órdenes en buf y los 4 mandos vacíos */
void HSD_PadRumbleInit(u16 n, void* buf) {
    s32 i;

    MAXLIST() = n;
    POOL() = GADDR(buf);
    if (n != 0) {
        u8* b = (u8*)buf;

        for (i = 0; i < n - 1; i++) ((gu32*)(b + i * 0x20))->v = GADDR(b + (i + 1) * 0x20);
        ((gu32*)(b + i * 0x20))->v = 0;
    }
    for (i = 0; i < 4; i++) memcpy(&lbl_8024CA18[i], lbl_8021A7A8, 0xC);
}
#endif
