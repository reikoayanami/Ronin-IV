/* RKO (27/09/26 11:17) — T5.24: trozo de sysdolphin/baselib/jobj.c (0x801BAAA0-0x801BAE74, G4NJDA; decomp propio): recorrido del
 * árbol de JObj en preorden con un callback (jobj, arg, tipo: 0 raíz, 1 primer hijo, 2 los demás). MWCC mete la
 * recursión de HSD_JObjWalkTree0 dentro de sí misma: en el DOL, su asm original; en el port, C. */
#include "sysdolphin/jobj.h"

extern char lbl_8021A0EC[];          /* "jobj->parent" + textos */
extern char lbl_80276D20[7];         /* "jobj.c" */
void __assert(char* file, int line, char* cond);

typedef void (*JObjWalkFn)(HSD_JObj* jobj, void* arg, u32 type);

#if defined(__MWERKS__)
asm void HSD_JObjWalkTree0(HSD_JObj* jobj, JObjWalkFn cb, void* arg) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_24
    mr. r24, r3
    mr r30, r4
    mr r31, r5
    beq lbl_801BADCC
    lwz r0, 0xc(r24)
    cmplwi r0, 0x0
    bne lbl_801BAAE4
    lis r4, lbl_8021A0EC@ha
    la r3, lbl_80276D20(r13)
    addi r5, r4, lbl_8021A0EC@l
    li r4, 0xad
    bl __assert
lbl_801BAAE4:
    lwz r3, 0xc(r24)
    cmplwi r30, 0x0
    lwz r0, 0x10(r3)
    subf r3, r24, r0
    subf r0, r0, r24
    nor r0, r3, r0
    srawi r3, r0, 31
    addi r5, r3, 0x2
    beq lbl_801BAB1C
    mr r12, r30
    mr r3, r24
    mr r4, r31
    mtctr r12
    bctrl
lbl_801BAB1C:
    lwz r0, 0x14(r24)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BADCC
    lwz r25, 0x10(r24)
    b lbl_801BADC4
lbl_801BAB30:
    cmplwi r25, 0x0
    beq lbl_801BADC0
    lwz r0, 0xc(r25)
    cmplwi r0, 0x0
    bne lbl_801BAB58
    lis r4, lbl_8021A0EC@ha
    la r3, lbl_80276D20(r13)
    addi r5, r4, lbl_8021A0EC@l
    li r4, 0xad
    bl __assert
lbl_801BAB58:
    lwz r3, 0xc(r25)
    cmplwi r30, 0x0
    lwz r0, 0x10(r3)
    subf r3, r25, r0
    subf r0, r0, r25
    nor r0, r3, r0
    srawi r3, r0, 31
    addi r5, r3, 0x2
    beq lbl_801BAB90
    mr r12, r30
    mr r3, r25
    mr r4, r31
    mtctr r12
    bctrl
lbl_801BAB90:
    lwz r0, 0x14(r25)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BADC0
    lwz r29, 0x10(r25)
    b lbl_801BADB8
lbl_801BABA4:
    cmplwi r29, 0x0
    beq lbl_801BADB4
    lwz r0, 0xc(r29)
    cmplwi r0, 0x0
    bne lbl_801BABCC
    lis r4, lbl_8021A0EC@ha
    la r3, lbl_80276D20(r13)
    addi r5, r4, lbl_8021A0EC@l
    li r4, 0xad
    bl __assert
lbl_801BABCC:
    lwz r3, 0xc(r29)
    cmplwi r30, 0x0
    lwz r0, 0x10(r3)
    subf r3, r29, r0
    subf r0, r0, r29
    nor r0, r3, r0
    srawi r3, r0, 31
    addi r5, r3, 0x2
    beq lbl_801BAC04
    mr r12, r30
    mr r3, r29
    mr r4, r31
    mtctr r12
    bctrl
lbl_801BAC04:
    lwz r0, 0x14(r29)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BADB4
    lwz r28, 0x10(r29)
    b lbl_801BADAC
lbl_801BAC18:
    cmplwi r28, 0x0
    beq lbl_801BADA8
    lwz r0, 0xc(r28)
    cmplwi r0, 0x0
    bne lbl_801BAC40
    lis r4, lbl_8021A0EC@ha
    la r3, lbl_80276D20(r13)
    addi r5, r4, lbl_8021A0EC@l
    li r4, 0xad
    bl __assert
lbl_801BAC40:
    lwz r3, 0xc(r28)
    cmplwi r30, 0x0
    lwz r0, 0x10(r3)
    subf r3, r28, r0
    subf r0, r0, r28
    nor r0, r3, r0
    srawi r3, r0, 31
    addi r5, r3, 0x2
    beq lbl_801BAC78
    mr r12, r30
    mr r3, r28
    mr r4, r31
    mtctr r12
    bctrl
lbl_801BAC78:
    lwz r0, 0x14(r28)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BADA8
    lwz r27, 0x10(r28)
    b lbl_801BADA0
lbl_801BAC8C:
    cmplwi r27, 0x0
    beq lbl_801BAD9C
    lwz r0, 0xc(r27)
    cmplwi r0, 0x0
    bne lbl_801BACB4
    lis r4, lbl_8021A0EC@ha
    la r3, lbl_80276D20(r13)
    addi r5, r4, lbl_8021A0EC@l
    li r4, 0xad
    bl __assert
lbl_801BACB4:
    lwz r3, 0xc(r27)
    cmplwi r30, 0x0
    lwz r0, 0x10(r3)
    subf r3, r27, r0
    subf r0, r0, r27
    nor r0, r3, r0
    srawi r3, r0, 31
    addi r5, r3, 0x2
    beq lbl_801BACEC
    mr r12, r30
    mr r3, r27
    mr r4, r31
    mtctr r12
    bctrl
lbl_801BACEC:
    lwz r0, 0x14(r27)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BAD9C
    lwz r26, 0x10(r27)
    b lbl_801BAD94
lbl_801BAD00:
    cmplwi r26, 0x0
    beq lbl_801BAD90
    lwz r0, 0xc(r26)
    cmplwi r0, 0x0
    bne lbl_801BAD28
    lis r4, lbl_8021A0EC@ha
    la r3, lbl_80276D20(r13)
    addi r5, r4, lbl_8021A0EC@l
    li r4, 0xad
    bl __assert
lbl_801BAD28:
    lwz r3, 0xc(r26)
    cmplwi r30, 0x0
    lwz r0, 0x10(r3)
    subf r3, r26, r0
    subf r0, r0, r26
    nor r0, r3, r0
    srawi r3, r0, 31
    addi r5, r3, 0x2
    beq lbl_801BAD60
    mr r12, r30
    mr r3, r26
    mr r4, r31
    mtctr r12
    bctrl
lbl_801BAD60:
    lwz r0, 0x14(r26)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BAD90
    lwz r24, 0x10(r26)
    b lbl_801BAD88
lbl_801BAD74:
    mr r3, r24
    mr r4, r30
    mr r5, r31
    bl HSD_JObjWalkTree0
    lwz r24, 0x8(r24)
lbl_801BAD88:
    cmplwi r24, 0x0
    bne lbl_801BAD74
lbl_801BAD90:
    lwz r26, 0x8(r26)
lbl_801BAD94:
    cmplwi r26, 0x0
    bne lbl_801BAD00
lbl_801BAD9C:
    lwz r27, 0x8(r27)
lbl_801BADA0:
    cmplwi r27, 0x0
    bne lbl_801BAC8C
lbl_801BADA8:
    lwz r28, 0x8(r28)
lbl_801BADAC:
    cmplwi r28, 0x0
    bne lbl_801BAC18
lbl_801BADB4:
    lwz r29, 0x8(r29)
lbl_801BADB8:
    cmplwi r29, 0x0
    bne lbl_801BABA4
lbl_801BADC0:
    lwz r25, 0x8(r25)
lbl_801BADC4:
    cmplwi r25, 0x0
    bne lbl_801BAB30
lbl_801BADCC:
    addi r11, r1, 0x30
    bl _restgpr_24
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
#else
void HSD_JObjWalkTree0(HSD_JObj* jobj, JObjWalkFn cb, void* arg) {
    HSD_JObj* child;

    if (jobj == NULL) {
        return;
    }
    if (jobj->parent == 0) {
        __assert(lbl_80276D20, 0xAD, lbl_8021A0EC);
    }
    if (cb != NULL) {
        GFNCALL(JObjWalkFn, GA_RAW(cb))(jobj, arg, DP(HSD_JObj, DP(HSD_JObj, jobj->parent)->child) == jobj ? 1 : 2);
    }
    if (!(jobj->flags & JOBJ_INSTANCE)) {
        for (child = DP(HSD_JObj, jobj->child); child != NULL; child = DP(HSD_JObj, child->next)) {
            HSD_JObjWalkTree0(child, cb, arg);
        }
    }
}
#endif

void HSD_JObjWalkTree(HSD_JObj* jobj, JObjWalkFn cb, void* arg) {
    HSD_JObj* child;

    if (jobj == NULL) {
        return;
    }
    if (cb != NULL) {
        GFNCALL(JObjWalkFn, GA_RAW(cb))(jobj, arg, 0);
    }
    if (!(jobj->flags & JOBJ_INSTANCE)) {
        for (child = DP(HSD_JObj, jobj->child); child != NULL; child = DP(HSD_JObj, child->next)) {
            HSD_JObjWalkTree0(child, cb, arg);
        }
    }
}
