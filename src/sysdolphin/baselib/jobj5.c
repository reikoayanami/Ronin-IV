/* RKO (27/09/26 11:01) — T5.24: trozo de sysdolphin/baselib/jobj.c (0x801BDB64-0x801BE308, G4NJDA; decomp propio):
 * hermano anterior, DObj del JObj y flags (con matriz sucia si cambia la visibilidad de la jerarquía). Los *All llevan la
 * recursión metida dentro por MWCC: en el DOL, asm original; en el port, C. */
#include "sysdolphin/jobj.h"

extern char lbl_8021A36C[];          /* "prev" + textos */
extern char lbl_80276D10[7];         /* "jobj.h" */
extern char lbl_80276D18[5];         /* "jobj" */
extern char lbl_80276D20[7];         /* "jobj.c" */
void HSD_Panic(char* file, int line, char* msg);
void __assert(char* file, int line, char* cond);
void HSD_JObjSetMtxDirtySub(HSD_JObj* jobj);
void HSD_JObjSetMtxDirty(HSD_JObj* jobj);
int HSD_JObjMtxIsDirty(HSD_JObj* jobj);

HSD_JObj* HSD_JObjGetPrev(HSD_JObj* jobj) {
    HSD_JObj* parent;
    HSD_JObj* p;

    if (jobj == NULL || (parent = DP(HSD_JObj, jobj->parent)) == NULL) {
        return NULL;
    }
    if (jobj == DP(HSD_JObj, parent->child)) {
        return NULL;
    }
    for (p = DP(HSD_JObj, parent->child); p != NULL; p = DP(HSD_JObj, p->next)) {
        if (DP(HSD_JObj, p->next) == jobj) {
            return p;
        }
    }
    HSD_Panic(lbl_80276D20, 0x5EF, lbl_8021A36C);
    return NULL;
}

/* el JObj lleva DObj (ni spline ni partículas) */
static inline int jobj_has_dobj(HSD_JObj* jobj) {
    return (jobj->flags & (JOBJ_SPLINE | JOBJ_PTCL)) == 0 ? 1 : 0;
}

#if defined(__MWERKS__)
/* NONMATCHING en C: el inline «¿lleva DObj?» sale como booleano cntlzw en el original. */
asm HSD_DObj* HSD_JObjGetDObj(HSD_JObj* jobj) {
    nofralloc
    cmplwi r3, 0x0
    beq lbl_801BDC0C
    lwz r0, 0x14(r3)
    andi. r0, r0, 0x4020
    cntlzw r0, r0
    srwi. r0, r0, 5
    bne lbl_801BDC14
lbl_801BDC0C:
    li r3, 0x0
    blr
lbl_801BDC14:
    lwz r3, 0x18(r3)
    blr
}
#else
HSD_DObj* HSD_JObjGetDObj(HSD_JObj* jobj) {
    if (jobj != NULL && jobj_has_dobj(jobj)) {
        return DP(HSD_DObj, jobj->u);
    }
    return NULL;
}
#endif

#if !defined(__MWERKS__)
/* port: el inline de jobj.h que marca la matriz sucia cuando cambia el bit de visibilidad (0x8) */
static void jobj_flags_changed(HSD_JObj* jobj, u32 flags) {
    if ((jobj->flags ^ flags) & 8) {
        if (!(!(jobj->flags & 0x800000) && (jobj->flags & 0x40))) {
            HSD_JObjSetMtxDirtySub(jobj);
        }
    }
}

void HSD_JObjSetFlags(HSD_JObj* jobj, u32 flags) {
    if (jobj != NULL) {
        jobj_flags_changed(jobj, flags);
        jobj->flags |= flags;
    }
}

void HSD_JObjSetFlagsAll(HSD_JObj* jobj, u32 flags) {
    HSD_JObj* c;

    if (jobj == NULL) {
        return;
    }
    HSD_JObjSetFlags(jobj, flags);
    if (!(jobj->flags & JOBJ_INSTANCE)) {
        for (c = DP(HSD_JObj, jobj->child); c != NULL; c = DP(HSD_JObj, c->next)) {
            HSD_JObjSetFlagsAll(c, flags);
        }
    }
}

void HSD_JObjClearFlags(HSD_JObj* jobj, u32 flags) {
    if (jobj != NULL) {
        jobj_flags_changed(jobj, flags);
        jobj->flags &= ~flags;
    }
}

void HSD_JObjClearFlagsAll(HSD_JObj* jobj, u32 flags) {
    HSD_JObj* c;

    if (jobj == NULL) {
        return;
    }
    HSD_JObjClearFlags(jobj, flags);
    if (!(jobj->flags & JOBJ_INSTANCE)) {
        for (c = DP(HSD_JObj, jobj->child); c != NULL; c = DP(HSD_JObj, c->next)) {
            HSD_JObjClearFlagsAll(c, flags);
        }
    }
}
#else
/* NONMATCHING en C: inline de jobj.h y recursión metida dentro; el DOL usa el asm original. */
asm void HSD_JObjSetFlags(HSD_JObj* jobj, u32 flags) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr. r30, r3
    beq lbl_801BDCA0
    lwz r0, 0x14(r30)
    xor r0, r0, r31
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_801BDC94
    cmplwi r30, 0x0
    beq lbl_801BDC94
    bne lbl_801BDC68
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BDC68:
    lwz r4, 0x14(r30)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BDC84
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BDC84
    li r3, 0x1
lbl_801BDC84:
    cmpwi r3, 0x0
    bne lbl_801BDC94
    mr r3, r30
    bl HSD_JObjSetMtxDirtySub
lbl_801BDC94:
    lwz r0, 0x14(r30)
    or r0, r0, r31
    stw r0, 0x14(r30)
lbl_801BDCA0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_JObjSetFlagsAll(HSD_JObj* jobj, u32 flags) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_25
    mr. r25, r3
    mr r28, r4
    beq lbl_801BDF78
    beq lbl_801BDD40
    lwz r0, 0x14(r25)
    xor r0, r0, r28
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_801BDD34
    cmplwi r25, 0x0
    beq lbl_801BDD34
    bne lbl_801BDD08
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BDD08:
    lwz r4, 0x14(r25)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BDD24
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BDD24
    li r3, 0x1
lbl_801BDD24:
    cmpwi r3, 0x0
    bne lbl_801BDD34
    mr r3, r25
    bl HSD_JObjSetMtxDirtySub
lbl_801BDD34:
    lwz r0, 0x14(r25)
    or r0, r0, r28
    stw r0, 0x14(r25)
lbl_801BDD40:
    lwz r0, 0x14(r25)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BDF78
    lwz r29, 0x10(r25)
    b lbl_801BDF70
lbl_801BDD54:
    cmplwi r29, 0x0
    beq lbl_801BDF6C
    beq lbl_801BDDC4
    lwz r0, 0x14(r29)
    xor r0, r0, r28
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_801BDDB8
    cmplwi r29, 0x0
    beq lbl_801BDDB8
    bne lbl_801BDD8C
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BDD8C:
    lwz r4, 0x14(r29)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BDDA8
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BDDA8
    li r3, 0x1
lbl_801BDDA8:
    cmpwi r3, 0x0
    bne lbl_801BDDB8
    mr r3, r29
    bl HSD_JObjSetMtxDirtySub
lbl_801BDDB8:
    lwz r0, 0x14(r29)
    or r0, r0, r28
    stw r0, 0x14(r29)
lbl_801BDDC4:
    lwz r0, 0x14(r29)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BDF6C
    lwz r31, 0x10(r29)
    b lbl_801BDF64
lbl_801BDDD8:
    cmplwi r31, 0x0
    beq lbl_801BDF60
    beq lbl_801BDE48
    lwz r0, 0x14(r31)
    xor r0, r0, r28
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_801BDE3C
    cmplwi r31, 0x0
    beq lbl_801BDE3C
    bne lbl_801BDE10
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BDE10:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BDE2C
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BDE2C
    li r3, 0x1
lbl_801BDE2C:
    cmpwi r3, 0x0
    bne lbl_801BDE3C
    mr r3, r31
    bl HSD_JObjSetMtxDirtySub
lbl_801BDE3C:
    lwz r0, 0x14(r31)
    or r0, r0, r28
    stw r0, 0x14(r31)
lbl_801BDE48:
    lwz r0, 0x14(r31)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BDF60
    lwz r30, 0x10(r31)
    b lbl_801BDF58
lbl_801BDE5C:
    cmplwi r30, 0x0
    beq lbl_801BDF54
    beq lbl_801BDEA4
    lwz r0, 0x14(r30)
    xor r0, r0, r28
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_801BDE98
    cmplwi r30, 0x0
    beq lbl_801BDE98
    mr r3, r30
    bl HSD_JObjMtxIsDirty
    cmpwi r3, 0x0
    bne lbl_801BDE98
    mr r3, r30
    bl HSD_JObjSetMtxDirtySub
lbl_801BDE98:
    lwz r0, 0x14(r30)
    or r0, r0, r28
    stw r0, 0x14(r30)
lbl_801BDEA4:
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BDF54
    lwz r27, 0x10(r30)
    b lbl_801BDF4C
lbl_801BDEB8:
    cmplwi r27, 0x0
    beq lbl_801BDF48
    beq lbl_801BDEE8
    lwz r0, 0x14(r27)
    xor r0, r0, r28
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_801BDEDC
    mr r3, r27
    bl HSD_JObjSetMtxDirty
lbl_801BDEDC:
    lwz r0, 0x14(r27)
    or r0, r0, r28
    stw r0, 0x14(r27)
lbl_801BDEE8:
    lwz r0, 0x14(r27)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BDF48
    lwz r26, 0x10(r27)
    b lbl_801BDF40
lbl_801BDEFC:
    cmplwi r26, 0x0
    beq lbl_801BDF3C
    mr r3, r26
    mr r4, r28
    bl HSD_JObjSetFlags
    lwz r0, 0x14(r26)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BDF3C
    lwz r25, 0x10(r26)
    b lbl_801BDF34
lbl_801BDF24:
    mr r3, r25
    mr r4, r28
    bl HSD_JObjSetFlagsAll
    lwz r25, 0x8(r25)
lbl_801BDF34:
    cmplwi r25, 0x0
    bne lbl_801BDF24
lbl_801BDF3C:
    lwz r26, 0x8(r26)
lbl_801BDF40:
    cmplwi r26, 0x0
    bne lbl_801BDEFC
lbl_801BDF48:
    lwz r27, 0x8(r27)
lbl_801BDF4C:
    cmplwi r27, 0x0
    bne lbl_801BDEB8
lbl_801BDF54:
    lwz r30, 0x8(r30)
lbl_801BDF58:
    cmplwi r30, 0x0
    bne lbl_801BDE5C
lbl_801BDF60:
    lwz r31, 0x8(r31)
lbl_801BDF64:
    cmplwi r31, 0x0
    bne lbl_801BDDD8
lbl_801BDF6C:
    lwz r29, 0x8(r29)
lbl_801BDF70:
    cmplwi r29, 0x0
    bne lbl_801BDD54
lbl_801BDF78:
    addi r11, r1, 0x30
    bl _restgpr_25
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void HSD_JObjClearFlags(HSD_JObj* jobj, u32 flags) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr. r30, r3
    beq lbl_801BE014
    lwz r0, 0x14(r30)
    xor r0, r0, r31
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_801BE008
    cmplwi r30, 0x0
    beq lbl_801BE008
    bne lbl_801BDFDC
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BDFDC:
    lwz r4, 0x14(r30)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BDFF8
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BDFF8
    li r3, 0x1
lbl_801BDFF8:
    cmpwi r3, 0x0
    bne lbl_801BE008
    mr r3, r30
    bl HSD_JObjSetMtxDirtySub
lbl_801BE008:
    lwz r0, 0x14(r30)
    andc r0, r0, r31
    stw r0, 0x14(r30)
lbl_801BE014:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_JObjClearFlagsAll(HSD_JObj* jobj, u32 flags) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_24
    mr. r24, r3
    mr r27, r4
    beq lbl_801BE2F0
    beq lbl_801BE0B4
    lwz r0, 0x14(r24)
    xor r0, r0, r27
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_801BE0A8
    cmplwi r24, 0x0
    beq lbl_801BE0A8
    bne lbl_801BE07C
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BE07C:
    lwz r4, 0x14(r24)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BE098
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BE098
    li r3, 0x1
lbl_801BE098:
    cmpwi r3, 0x0
    bne lbl_801BE0A8
    mr r3, r24
    bl HSD_JObjSetMtxDirtySub
lbl_801BE0A8:
    lwz r0, 0x14(r24)
    andc r0, r0, r27
    stw r0, 0x14(r24)
lbl_801BE0B4:
    lwz r0, 0x14(r24)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BE2F0
    lwz r28, 0x10(r24)
    nor r29, r27, r27
    b lbl_801BE2E8
lbl_801BE0CC:
    cmplwi r28, 0x0
    beq lbl_801BE2E4
    beq lbl_801BE13C
    lwz r0, 0x14(r28)
    xor r0, r0, r27
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_801BE130
    cmplwi r28, 0x0
    beq lbl_801BE130
    bne lbl_801BE104
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BE104:
    lwz r4, 0x14(r28)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BE120
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BE120
    li r3, 0x1
lbl_801BE120:
    cmpwi r3, 0x0
    bne lbl_801BE130
    mr r3, r28
    bl HSD_JObjSetMtxDirtySub
lbl_801BE130:
    lwz r0, 0x14(r28)
    and r0, r0, r29
    stw r0, 0x14(r28)
lbl_801BE13C:
    lwz r0, 0x14(r28)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BE2E4
    lwz r31, 0x10(r28)
    b lbl_801BE2DC
lbl_801BE150:
    cmplwi r31, 0x0
    beq lbl_801BE2D8
    beq lbl_801BE1C0
    lwz r0, 0x14(r31)
    xor r0, r0, r27
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_801BE1B4
    cmplwi r31, 0x0
    beq lbl_801BE1B4
    bne lbl_801BE188
    la r3, lbl_80276D10(r13)
    li r4, 0x25d
    la r5, lbl_80276D18(r13)
    bl __assert
lbl_801BE188:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801BE1A4
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801BE1A4
    li r3, 0x1
lbl_801BE1A4:
    cmpwi r3, 0x0
    bne lbl_801BE1B4
    mr r3, r31
    bl HSD_JObjSetMtxDirtySub
lbl_801BE1B4:
    lwz r0, 0x14(r31)
    and r0, r0, r29
    stw r0, 0x14(r31)
lbl_801BE1C0:
    lwz r0, 0x14(r31)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BE2D8
    lwz r30, 0x10(r31)
    b lbl_801BE2D0
lbl_801BE1D4:
    cmplwi r30, 0x0
    beq lbl_801BE2CC
    beq lbl_801BE21C
    lwz r0, 0x14(r30)
    xor r0, r0, r27
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_801BE210
    cmplwi r30, 0x0
    beq lbl_801BE210
    mr r3, r30
    bl HSD_JObjMtxIsDirty
    cmpwi r3, 0x0
    bne lbl_801BE210
    mr r3, r30
    bl HSD_JObjSetMtxDirtySub
lbl_801BE210:
    lwz r0, 0x14(r30)
    and r0, r0, r29
    stw r0, 0x14(r30)
lbl_801BE21C:
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BE2CC
    lwz r26, 0x10(r30)
    b lbl_801BE2C4
lbl_801BE230:
    cmplwi r26, 0x0
    beq lbl_801BE2C0
    beq lbl_801BE260
    lwz r0, 0x14(r26)
    xor r0, r0, r27
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_801BE254
    mr r3, r26
    bl HSD_JObjSetMtxDirty
lbl_801BE254:
    lwz r0, 0x14(r26)
    and r0, r0, r29
    stw r0, 0x14(r26)
lbl_801BE260:
    lwz r0, 0x14(r26)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BE2C0
    lwz r25, 0x10(r26)
    b lbl_801BE2B8
lbl_801BE274:
    cmplwi r25, 0x0
    beq lbl_801BE2B4
    mr r3, r25
    mr r4, r27
    bl HSD_JObjClearFlags
    lwz r0, 0x14(r25)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801BE2B4
    lwz r24, 0x10(r25)
    b lbl_801BE2AC
lbl_801BE29C:
    mr r3, r24
    mr r4, r27
    bl HSD_JObjClearFlagsAll
    lwz r24, 0x8(r24)
lbl_801BE2AC:
    cmplwi r24, 0x0
    bne lbl_801BE29C
lbl_801BE2B4:
    lwz r25, 0x8(r25)
lbl_801BE2B8:
    cmplwi r25, 0x0
    bne lbl_801BE274
lbl_801BE2C0:
    lwz r26, 0x8(r26)
lbl_801BE2C4:
    cmplwi r26, 0x0
    bne lbl_801BE230
lbl_801BE2CC:
    lwz r30, 0x8(r30)
lbl_801BE2D0:
    cmplwi r30, 0x0
    bne lbl_801BE1D4
lbl_801BE2D8:
    lwz r31, 0x8(r31)
lbl_801BE2DC:
    cmplwi r31, 0x0
    bne lbl_801BE150
lbl_801BE2E4:
    lwz r28, 0x8(r28)
lbl_801BE2E8:
    cmplwi r28, 0x0
    bne lbl_801BE0CC
lbl_801BE2F0:
    addi r11, r1, 0x30
    bl _restgpr_24
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
#endif
