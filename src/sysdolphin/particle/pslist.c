/* RKO (03/10/26 18:09) — T5.52: sysdolphin/particle/pslist.c (G4NJDA; TU del mapa sin fuente hasta ahora, dtk enlazaba su asm extraído; sin parches de SCON4; decomp propio desde el asm de GNT4): listas de partículas y su orden (6 funciones). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_Alloc();
void HSD_Free();
void __assert();
void _restgpr_26();
void _savegpr_26();
extern u8 lbl_80218990[];
extern u8 lbl_802189D4[];
extern u8 lbl_8024AD70[];
extern u8 lbl_8024ADB0[];
extern u8 lbl_80277818[2];
extern u8 lbl_8027781E[2];
extern u8 lbl_802778A0[8];
void memset();
void _psLinkInit();
void _psListClear();
void _psListNew();
void _psListDelete();
void _psListGetFirst();
void particleSort();

asm void _psLinkInit() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8024AD70@ha
    stw r0, 0x14(r1)
    addi r4, r4, lbl_8024AD70@l
    li r0, 0x2
    stw r31, 0xc(r1)
    addi r5, r4, 0x0
    addi r6, r4, 0x40
    addi r4, r4, 0x80
    stw r30, 0x8(r1)
    mtctr r0
lbl_801A6E6C:
    li r0, 0x0
    stw r0, 0x0(r5)
    stw r0, 0x0(r6)
    stw r0, 0x0(r4)
    stw r0, 0x4(r5)
    stw r0, 0x4(r6)
    stw r0, 0x4(r4)
    stw r0, 0x8(r5)
    stw r0, 0x8(r6)
    stw r0, 0x8(r4)
    stw r0, 0xc(r5)
    stw r0, 0xc(r6)
    stw r0, 0xc(r4)
    stw r0, 0x10(r5)
    stw r0, 0x10(r6)
    stw r0, 0x10(r4)
    stw r0, 0x14(r5)
    stw r0, 0x14(r6)
    stw r0, 0x14(r4)
    stw r0, 0x18(r5)
    stw r0, 0x18(r6)
    stw r0, 0x18(r4)
    stw r0, 0x1c(r5)
    addi r5, r5, 0x20
    stw r0, 0x1c(r6)
    addi r6, r6, 0x20
    stw r0, 0x1c(r4)
    addi r4, r4, 0x20
    bdnz lbl_801A6E6C
    stw r0, lbl_802778A0(r13)
    subi r30, r3, 0x1
    b lbl_801A6F24
lbl_801A6EEC:
    li r3, 0x9c
    bl HSD_Alloc
    mr r31, r3
    li r4, 0x0
    li r5, 0x9c
    bl memset
    cmplwi r31, 0x0
    bne lbl_801A6F14
    li r3, -0x1
    b lbl_801A6F30
lbl_801A6F14:
    lwz r0, lbl_802778A0(r13)
    subi r30, r30, 0x1
    stw r0, 0x0(r31)
    stw r31, lbl_802778A0(r13)
lbl_801A6F24:
    cmpwi r30, 0x0
    bge lbl_801A6EEC
    mr r3, r30
lbl_801A6F30:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void _psListClear() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r11, r1, 0x20
    bl _savegpr_26
    lis r4, lbl_8024AD70@ha
    lwz r3, lbl_802778A0(r13)
    addi r30, r4, lbl_8024AD70@l
    b lbl_801A6F78
lbl_801A6F6C:
    lwz r27, 0x0(r3)
    bl HSD_Free
    mr r3, r27
lbl_801A6F78:
    cmplwi r3, 0x0
    bne lbl_801A6F6C
    li r31, 0x0
    addi r29, r30, 0x0
    stw r31, lbl_802778A0(r13)
    addi r28, r30, 0x40
    addi r30, r30, 0x80
    li r26, 0x0
lbl_801A6F98:
    lwz r3, 0x0(r29)
    b lbl_801A6FAC
lbl_801A6FA0:
    lwz r27, 0x0(r3)
    bl HSD_Free
    mr r3, r27
lbl_801A6FAC:
    cmplwi r3, 0x0
    bne lbl_801A6FA0
    addi r26, r26, 0x1
    stw r31, 0x0(r29)
    cmpwi r26, 0x10
    addi r29, r29, 0x4
    stw r31, 0x0(r28)
    addi r28, r28, 0x4
    stw r31, 0x0(r30)
    addi r30, r30, 0x4
    blt lbl_801A6F98
    addi r11, r1, 0x20
    bl _restgpr_26
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void _psListNew() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r0, lbl_802778A0(r13)
    cmplwi r0, 0x0
    bne lbl_801A7030
    li r3, 0x9c
    bl HSD_Alloc
    stw r3, lbl_802778A0(r13)
    li r4, 0x0
    li r5, 0x9c
    bl memset
lbl_801A7030:
    lwz r0, lbl_802778A0(r13)
    cmplwi r0, 0x0
    mr r3, r0
    bne lbl_801A7048
    li r3, 0x0
    b lbl_801A70B4
lbl_801A7048:
    lhz r4, lbl_8027781E(r13)
    lhz r0, lbl_80277818(r13)
    addi r4, r4, 0x1
    clrlwi r5, r4, 16
    sth r4, lbl_8027781E(r13)
    cmplw r5, r0
    ble lbl_801A7068
    sth r5, lbl_80277818(r13)
lbl_801A7068:
    lwz r0, 0x0(r3)
    cmplwi r30, 0x0
    stw r0, lbl_802778A0(r13)
    bne lbl_801A7094
    lis r4, lbl_8024AD70@ha
    slwi r5, r31, 2
    addi r4, r4, lbl_8024AD70@l
    lwzx r0, r4, r5
    stw r0, 0x0(r3)
    stwx r3, r4, r5
    b lbl_801A70A0
lbl_801A7094:
    lwz r0, 0x0(r30)
    stw r0, 0x0(r3)
    stw r3, 0x0(r30)
lbl_801A70A0:
    lis r4, lbl_8024ADB0@ha
    slwi r0, r31, 2
    addi r4, r4, lbl_8024ADB0@l
    li r5, 0x1
    stwx r5, r4, r0
lbl_801A70B4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void _psListDelete() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_80218990@ha
    stw r0, 0x14(r1)
    addi r5, r5, lbl_80218990@l
    stw r31, 0xc(r1)
    mr r31, r3
    stw r30, 0x8(r1)
    mr. r30, r4
    li r4, 0x1
    lbz r0, 0x1d(r3)
    lis r3, lbl_8024ADB0@ha
    addi r3, r3, lbl_8024ADB0@l
    slwi r0, r0, 2
    stwx r4, r3, r0
    bne lbl_801A7154
    lbz r0, 0x1d(r31)
    lis r3, lbl_8024AD70@ha
    addi r3, r3, lbl_8024AD70@l
    slwi r0, r0, 2
    lwzx r0, r3, r0
    cmplw r0, r31
    beq lbl_801A7138
    addi r3, r5, 0x0
    addi r5, r5, 0xc
    li r4, 0x88
    bl __assert
lbl_801A7138:
    lbz r0, 0x1d(r31)
    lis r3, lbl_8024AD70@ha
    lwz r4, 0x0(r31)
    addi r3, r3, lbl_8024AD70@l
    slwi r0, r0, 2
    stwx r4, r3, r0
    b lbl_801A7178
lbl_801A7154:
    lwz r0, 0x0(r30)
    cmplw r0, r31
    beq lbl_801A7170
    addi r3, r5, 0x0
    addi r5, r5, 0x30
    li r4, 0x8b
    bl __assert
lbl_801A7170:
    lwz r0, 0x0(r31)
    stw r0, 0x0(r30)
lbl_801A7178:
    lwz r0, lbl_802778A0(r13)
    stw r0, 0x0(r31)
    lhz r3, lbl_8027781E(r13)
    stw r31, lbl_802778A0(r13)
    subi r0, r3, 0x1
    sth r0, lbl_8027781E(r13)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void _psListGetFirst() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    li r0, 0x0
    stw r31, 0xc(r1)
    mr. r31, r3
    blt lbl_801A71D0
    cmpwi r31, 0x10
    bge lbl_801A71D0
    li r0, 0x1
lbl_801A71D0:
    cmpwi r0, 0x0
    bne lbl_801A71F0
    lis r3, lbl_80218990@ha
    lis r5, lbl_802189D4@ha
    addi r3, r3, lbl_80218990@l
    li r4, 0x98
    addi r5, r5, lbl_802189D4@l
    bl __assert
lbl_801A71F0:
    lis r3, lbl_8024AD70@ha
    slwi r0, r31, 2
    addi r3, r3, lbl_8024AD70@l
    lwzx r3, r3, r0
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void particleSort() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    addi r11, r1, 0xa0
    bl _savegpr_26
    lis r6, lbl_8024AD70@ha
    slwi r30, r3, 2
    addi r31, r6, lbl_8024AD70@l
    mr r26, r4
    addi r3, r31, 0x40
    mr r27, r5
    lwzx r0, r3, r30
    addi r29, r31, 0x0
    lwzx r28, r29, r30
    cmpwi r0, 0x0
    bne lbl_801A72A0
    cmplwi r28, 0x0
    bne lbl_801A7270
    li r0, 0x0
    li r3, 0x0
    stw r0, 0x0(r26)
    stw r0, 0x0(r27)
    b lbl_801A7534
lbl_801A7270:
    lwz r0, 0x4(r28)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_801A7284
    stw r28, 0x0(r26)
    b lbl_801A728C
lbl_801A7284:
    li r0, 0x0
    stw r0, 0x0(r26)
lbl_801A728C:
    addi r4, r31, 0x80
    mr r3, r28
    lwzx r0, r4, r30
    stw r0, 0x0(r27)
    b lbl_801A7534
lbl_801A72A0:
    li r0, 0x0
    cmplwi r28, 0x0
    stwx r0, r3, r30
    bne lbl_801A72C8
    addi r4, r31, 0x80
    li r3, 0x0
    stwx r0, r4, r30
    stw r0, 0x0(r26)
    stw r0, 0x0(r27)
    b lbl_801A7534
lbl_801A72C8:
    addi r3, r1, 0x8
    li r4, 0x0
    li r5, 0x80
    bl memset
    lwz r5, 0x4(r28)
    addi r4, r1, 0x8
    lis r3, 0xe00
    extrwi r0, r5, 1, 28
    extrwi r6, r5, 3, 4
    xori r0, r0, 0x1
    addi r5, r3, 0x8
    slwi r0, r0, 3
    add r7, r6, r0
    slwi r0, r7, 3
    stwx r28, r4, r0
    lwz r6, 0x0(r28)
    b lbl_801A7374
lbl_801A730C:
    lwz r3, 0x4(r28)
    lwz r0, 0x4(r6)
    xor r0, r3, r0
    and. r0, r0, r5
    beq lbl_801A736C
    slwi r3, r7, 3
    addi r4, r1, 0x8
    addi r0, r3, 0x4
    stwx r28, r4, r0
    lwz r3, 0x4(r6)
    extrwi r0, r3, 1, 28
    extrwi r3, r3, 3, 4
    xori r0, r0, 0x1
    slwi r0, r0, 3
    add r7, r3, r0
    slwi r0, r7, 3
    add r3, r4, r0
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    bne lbl_801A7364
    stw r6, 0x0(r3)
    b lbl_801A736C
lbl_801A7364:
    lwz r3, 0x4(r3)
    stw r6, 0x0(r3)
lbl_801A736C:
    mr r28, r6
    lwz r6, 0x0(r6)
lbl_801A7374:
    cmplwi r6, 0x0
    bne lbl_801A730C
    slwi r4, r7, 3
    addi r3, r1, 0xc
    li r0, 0x2
    stwx r28, r3, r4
    addi r3, r1, 0x8
    li r7, 0x0
    li r5, 0x0
    li r8, 0x0
    li r6, 0x0
    li r4, 0x0
    mtctr r0
lbl_801A73A8:
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    beq lbl_801A73CC
    cmplwi r5, 0x0
    bne lbl_801A73C4
    mr r5, r0
    b lbl_801A73C8
lbl_801A73C4:
    stw r0, 0x0(r7)
lbl_801A73C8:
    lwz r7, 0x4(r3)
lbl_801A73CC:
    lwz r0, 0x8(r3)
    cmplwi r0, 0x0
    beq lbl_801A73F0
    cmplwi r5, 0x0
    bne lbl_801A73E8
    mr r5, r0
    b lbl_801A73EC
lbl_801A73E8:
    stw r0, 0x0(r7)
lbl_801A73EC:
    lwz r7, 0xc(r3)
lbl_801A73F0:
    lwz r0, 0x10(r3)
    cmplwi r0, 0x0
    beq lbl_801A7414
    cmplwi r5, 0x0
    bne lbl_801A740C
    mr r5, r0
    b lbl_801A7410
lbl_801A740C:
    stw r0, 0x0(r7)
lbl_801A7410:
    lwz r7, 0x14(r3)
lbl_801A7414:
    lwz r0, 0x18(r3)
    cmplwi r0, 0x0
    beq lbl_801A7438
    cmplwi r5, 0x0
    bne lbl_801A7430
    mr r5, r0
    b lbl_801A7434
lbl_801A7430:
    stw r0, 0x0(r7)
lbl_801A7434:
    lwz r7, 0x1c(r3)
lbl_801A7438:
    addi r3, r3, 0x20
    addi r4, r4, 0x3
    bdnz lbl_801A73A8
    li r0, 0x2
    addi r3, r1, 0x48
    li r4, 0x8
    mtctr r0
lbl_801A7454:
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    beq lbl_801A7478
    cmplwi r6, 0x0
    bne lbl_801A7470
    mr r6, r0
    b lbl_801A7474
lbl_801A7470:
    stw r0, 0x0(r8)
lbl_801A7474:
    lwz r8, 0x4(r3)
lbl_801A7478:
    lwz r0, 0x8(r3)
    cmplwi r0, 0x0
    beq lbl_801A749C
    cmplwi r6, 0x0
    bne lbl_801A7494
    mr r6, r0
    b lbl_801A7498
lbl_801A7494:
    stw r0, 0x0(r8)
lbl_801A7498:
    lwz r8, 0xc(r3)
lbl_801A749C:
    lwz r0, 0x10(r3)
    cmplwi r0, 0x0
    beq lbl_801A74C0
    cmplwi r6, 0x0
    bne lbl_801A74B8
    mr r6, r0
    b lbl_801A74BC
lbl_801A74B8:
    stw r0, 0x0(r8)
lbl_801A74BC:
    lwz r8, 0x14(r3)
lbl_801A74C0:
    lwz r0, 0x18(r3)
    cmplwi r0, 0x0
    beq lbl_801A74E4
    cmplwi r6, 0x0
    bne lbl_801A74DC
    mr r6, r0
    b lbl_801A74E0
lbl_801A74DC:
    stw r0, 0x0(r8)
lbl_801A74E0:
    lwz r8, 0x1c(r3)
lbl_801A74E4:
    addi r3, r3, 0x20
    addi r4, r4, 0x3
    bdnz lbl_801A7454
    cmplwi r7, 0x0
    li r3, 0x0
    beq lbl_801A7504
    mr r3, r5
    stw r6, 0x0(r7)
lbl_801A7504:
    cmplwi r8, 0x0
    beq lbl_801A7520
    cmplwi r3, 0x0
    bne lbl_801A7518
    mr r3, r6
lbl_801A7518:
    li r0, 0x0
    stw r0, 0x0(r8)
lbl_801A7520:
    addi r4, r31, 0x80
    stwx r3, r29, r30
    stwx r6, r4, r30
    stw r5, 0x0(r26)
    stw r6, 0x0(r27)
lbl_801A7534:
    addi r11, r1, 0xa0
    bl _restgpr_26
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

#else
/* RKO (03/10/26 18:16) — T5.52: C del port de pslist.c, instrucción a instrucción desde el asm de GNT4.
 * 16 listas de partículas (PS_NUM_LINK, «linkNo» en +0x1D de cada partícula) en lbl_8024AD70: cabezas
 * (activeParticle[], +0x00), marcas de «hay que reordenar» (+0x40, que es lbl_8024ADB0) y el comienzo de la segunda
 * mitad tras ordenar (+0x80). Las partículas libres (0x9C B) forman una lista simple en lbl_802778A0;
 * lbl_8027781E = en uso, lbl_80277818 = pico. Los índices se suman en u32, como la consola (linkNo sin comprobar en
 * _psListNew/_psListDelete). Struct propio de la TU con solo los campos que toca el asm. */
#include "game/sdk.h"   /* gnames.h: __assert → la del DOL, no la de glibc; memset */
#include "sysdolphin/memory.h"

typedef struct DISC_STRUCT PsListNode {
    gmem_u32 next;     /* +0x00 */
    u32 kind;          /* +0x04: bits 0x0E000000 = capa 0-7; bit 0x8 = va en la primera mitad */
    u8 pad08[0x15];
    u8 linkNo;         /* +0x1D */
    u8 pad1E[0x7E];
} PsListNode;
GMEM_ASSERT_SIZE(PsListNode, 0x9C);

extern gu32 lbl_8024AD70[];   /* [16] cabezas, [16] marcas, [16] segunda mitad */
extern gu32 lbl_802778A0;     /* lista libre */
extern gu16 lbl_80277818;     /* pico de partículas en uso */
extern gu16 lbl_8027781E;     /* partículas en uso */
extern char lbl_80218990[];   /* "pslist.c" (+0x00), "activeParticle[pp->linkNo] == pp" (+0x0C), "parent->next == pp" (+0x30) */
extern char lbl_802189D4[];   /* "linkNo >= 0 && linkNo < PS_NUM_LINK" */
void __assert(char* file, int line, char* cond);

#define PSL_HEAD(i)  DP(gu32, GADDR(lbl_8024AD70) + ((u32)(i) << 2))
#define PSL_DIRTY(i) DP(gu32, GADDR(lbl_8024AD70) + 0x40u + ((u32)(i) << 2))
#define PSL_TAIL(i)  DP(gu32, GADDR(lbl_8024AD70) + 0x80u + ((u32)(i) << 2))
#define PSL_NODE(a)  DP(PsListNode, a)

/* vacía las 16 listas y reserva num partículas libres (a cero); devuelve -1 si falla una reserva */
s32 _psLinkInit(s32 num) {
    s32 i;
    PsListNode* p;

    for (i = 0; i < 16; i++) {
        PSL_HEAD(i)->v = 0;
        PSL_DIRTY(i)->v = 0;
        PSL_TAIL(i)->v = 0;
    }
    lbl_802778A0.v = 0;
    for (i = num - 1; i >= 0; i--) {
        p = (PsListNode*)HSD_Alloc(0x9C);
        memset(p, 0, 0x9C);   /* como el asm: antes de comprobar NULL */
        if (p == NULL) {
            return -1;
        }
        p->next = lbl_802778A0.v;
        lbl_802778A0.v = GADDR(p);
    }
    return i;
}

/* libera la lista libre y todas las partículas de las 16 listas */
void _psListClear(void) {
    u32 p, next;
    s32 i;

    p = lbl_802778A0.v;
    while (p != 0) {
        next = PSL_NODE(p)->next;
        HSD_Free(DP(void, p));
        p = next;
    }
    lbl_802778A0.v = 0;
    for (i = 0; i < 16; i++) {
        p = PSL_HEAD(i)->v;
        while (p != 0) {
            next = PSL_NODE(p)->next;
            HSD_Free(DP(void, p));
            p = next;
        }
        PSL_HEAD(i)->v = 0;
        PSL_DIRTY(i)->v = 0;
        PSL_TAIL(i)->v = 0;
    }
}

/* saca una partícula de la lista libre (reserva una si está vacía) y la mete tras prev, o a la cabeza de la lista
 * linkNo si prev es NULL; marca la lista para reordenar */
PsListNode* _psListNew(PsListNode* prev, s32 linkNo) {
    PsListNode* pp;
    gu32* head;
    u16 n;

    if (lbl_802778A0.v == 0) {
        void* p = HSD_Alloc(0x9C);
        lbl_802778A0.v = GADDR(p);
        memset(p, 0, 0x9C);   /* como el asm: sin comprobar NULL */
    }
    pp = PSL_NODE(lbl_802778A0.v);
    if (pp == NULL) {
        return NULL;
    }
    n = (u16)(lbl_8027781E.v + 1);
    lbl_8027781E.v = n;
    if (n > lbl_80277818.v) {
        lbl_80277818.v = n;
    }
    lbl_802778A0.v = pp->next;
    if (prev == NULL) {
        head = PSL_HEAD(linkNo);
        pp->next = head->v;
        head->v = GADDR(pp);
    } else {
        pp->next = prev->next;
        prev->next = GADDR(pp);
    }
    PSL_DIRTY(linkNo)->v = 1;
    return pp;
}

/* quita pp de su lista (parent = anterior, o NULL si es la cabeza) y la devuelve a la lista libre */
void _psListDelete(PsListNode* pp, PsListNode* parent) {
    u16 cnt;

    PSL_DIRTY(pp->linkNo)->v = 1;
    if (parent == NULL) {
        if (PSL_HEAD(pp->linkNo)->v != GADDR(pp)) {
            __assert(lbl_80218990, 0x88, lbl_80218990 + 0xC);
        }
        {
            gu32* head = PSL_HEAD(pp->linkNo);
            head->v = pp->next;
        }
    } else {
        if (parent->next != GADDR(pp)) {
            __assert(lbl_80218990, 0x8B, lbl_80218990 + 0x30);
        }
        parent->next = pp->next;
    }
    pp->next = lbl_802778A0.v;
    cnt = lbl_8027781E.v;
    lbl_802778A0.v = GADDR(pp);
    lbl_8027781E.v = (u16)(cnt - 1);
}

/* cabeza de la lista linkNo (valor tal cual, sin comprobar: lo desreferencia quien llama) */
PsListNode* _psListGetFirst(s32 linkNo) {
    if (!(linkNo >= 0 && linkNo < 16)) {
        __assert(lbl_80218990, 0x98, lbl_802189D4);
    }
    return GP_RAW(PsListNode, PSL_HEAD(linkNo)->v);
}

/* RKO (03/10/26 18:16) — T5.52: particleSort. Si la lista linkNo está marcada, la reordena de forma estable en 16
 * grupos: primero los que tienen el bit 0x8 de +0x4 (grupos 0-7), después los que no (8-15); dentro de cada mitad, por
 * la capa (bits 0x0E000000). Los tramos seguidos del mismo grupo se mueven enteros (la cola de un grupo solo se apunta
 * al dejarlo). Devuelve en *first la primera mitad y en *second la segunda (que también queda en +0x80); sin marca,
 * *first = la cabeza si es de la primera mitad y *second = lo guardado en +0x80. El asm relee +0x4 en cada vuelta. */
#define PSL_GROUP(k) ((((k) >> 25) & 7) + (((((k) >> 3) & 1) ^ 1) << 3))

PsListNode* particleSort(s32 linkNo, gu32* first, gu32* second) {
    u32 buf[16][2];   /* (cabeza, cola) de cada grupo: en el asm, en la pila */
    gu32* dirty = PSL_DIRTY(linkNo);
    s32 marked = (s32)dirty->v;
    u32 pp = PSL_HEAD(linkNo)->v;
    u32 next, k, head0, tail0, head1, tail1, ret;
    s32 b;

    if (marked == 0) {
        if (pp == 0) {
            first->v = 0;
            second->v = 0;
            return NULL;
        }
        if (PSL_NODE(pp)->kind & 8) {
            first->v = pp;
        } else {
            first->v = 0;
        }
        second->v = PSL_TAIL(linkNo)->v;
        return GP_RAW(PsListNode, pp);
    }
    dirty->v = 0;
    if (pp == 0) {
        PSL_TAIL(linkNo)->v = 0;
        first->v = 0;
        second->v = 0;
        return NULL;
    }
    memset(buf, 0, sizeof(buf));
    k = PSL_NODE(pp)->kind;
    b = (s32)PSL_GROUP(k);
    buf[b][0] = pp;
    next = PSL_NODE(pp)->next;
    while (next != 0) {
        if (((PSL_NODE(pp)->kind ^ PSL_NODE(next)->kind) & 0x0E000008u) != 0) {
            buf[b][1] = pp;
            k = PSL_NODE(next)->kind;
            b = (s32)PSL_GROUP(k);
            if (buf[b][0] == 0) {
                buf[b][0] = next;
            } else {
                PSL_NODE(buf[b][1])->next = next;
            }
        }
        pp = next;
        next = PSL_NODE(next)->next;
    }
    buf[b][1] = pp;

    head0 = tail0 = head1 = tail1 = 0;
    for (b = 0; b < 8; b++) {
        if (buf[b][0] != 0) {
            if (head0 == 0) {
                head0 = buf[b][0];
            } else {
                PSL_NODE(tail0)->next = buf[b][0];
            }
            tail0 = buf[b][1];
        }
    }
    for (b = 8; b < 16; b++) {
        if (buf[b][0] != 0) {
            if (head1 == 0) {
                head1 = buf[b][0];
            } else {
                PSL_NODE(tail1)->next = buf[b][0];
            }
            tail1 = buf[b][1];
        }
    }
    ret = 0;
    if (tail0 != 0) {
        ret = head0;
        PSL_NODE(tail0)->next = head1;
    }
    if (tail1 != 0) {
        if (ret == 0) {
            ret = head1;
        }
        PSL_NODE(tail1)->next = 0;
    }
    PSL_HEAD(linkNo)->v = ret;
    PSL_TAIL(linkNo)->v = head1;
    first->v = head0;
    second->v = head1;
    return GP_RAW(PsListNode, ret);
}
#endif
