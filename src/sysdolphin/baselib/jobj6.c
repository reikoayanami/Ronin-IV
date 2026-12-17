/* RKO (27/09/26 10:59) — T5.24: trozo de sysdolphin/baselib/jobj.c (0x801BE308-0x801BE4FC, G4NJDA; decomp propio):
 * reserva de JObj (clase por defecto o la fijada) y el JObj «actual» (con su referencia). */
#include "sysdolphin/jobj.h"

extern HSD_ObjInfo lbl_8021A098;           /* hsdJObj */
extern GPTR(HSD_ClassInfo) lbl_80277998;    /* clase por defecto fijada */
extern GPTR(HSD_JObj) lbl_802779AC;         /* JObj actual */
extern char lbl_80276D18[5];               /* "jobj" */
extern char lbl_80276D20[7];               /* "jobj.c" */
void __assert(char* file, int line, char* cond);

HSD_JObj* HSD_JObjAlloc(void) {
    HSD_JObj* jobj = (HSD_JObj*)hsdNew(GVP(HSD_ClassInfo, lbl_80277998) != NULL ? GVP(HSD_ClassInfo, lbl_80277998)
                                                                             : (HSD_ClassInfo*)&lbl_8021A098);

    if (jobj == NULL) {
        __assert(lbl_80276D20, 0x7D6, lbl_80276D18);
    }
    return jobj;
}

#if defined(__MWERKS__)
/* NONMATCHING en C: inline de referencias de object.h; el DOL usa el asm original. */
asm void HSD_JObjSetCurrent(HSD_JObj* jobj) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr. r29, r3
    lis r3, lbl_8021A098@ha
    addi r31, r3, lbl_8021A098@l
    beq lbl_801BE3B4
    lhz r3, 0x4(r29)
    addi r0, r3, 0x1
    sth r0, 0x4(r29)
    lhz r0, 0x4(r29)
    cmplwi r0, 0xffff
    bne lbl_801BE3B4
    addi r3, r31, 0x1e0
    addi r5, r31, 0x1ec
    li r4, 0x5d
    bl __assert
lbl_801BE3B4:
    lwz r30, lbl_802779AC(r13)
    cmplwi r30, 0x0
    beq lbl_801BE4D4
    lis r3, 0x1
    lhz r4, 0x4(r30)
    subi r0, r3, 0x1
    clrlwi r0, r0, 16
    subf r0, r4, r0
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801BE3E4
    b lbl_801BE3F4
lbl_801BE3E4:
    subi r3, r4, 0x1
    cntlzw r0, r4
    sth r3, 0x4(r30)
    srwi r0, r0, 5
lbl_801BE3F4:
    cmpwi r0, 0x0
    beq lbl_801BE4D4
    lhz r3, 0x6(r30)
    subic. r0, r3, 0x1
    bge lbl_801BE43C
    cmplwi r30, 0x0
    beq lbl_801BE4D4
    lwz r4, 0x0(r30)
    mr r3, r30
    lwz r12, 0x30(r4)
    mtctr r12
    bctrl
    lwz r4, 0x0(r30)
    mr r3, r30
    lwz r12, 0x34(r4)
    mtctr r12
    bctrl
    b lbl_801BE4D4
lbl_801BE43C:
    addi r0, r3, 0x1
    sth r0, 0x6(r30)
    lhz r0, 0x6(r30)
    cmplwi r0, 0x0
    bne lbl_801BE460
    addi r3, r31, 0x1e0
    addi r5, r31, 0x214
    li r4, 0x9e
    bl __assert
lbl_801BE460:
    lwz r4, 0x0(r30)
    mr r3, r30
    lwz r12, 0x4c(r4)
    mtctr r12
    bctrl
    lhz r3, 0x6(r30)
    cntlzw r0, r3
    srwi. r0, r0, 5
    beq lbl_801BE488
    b lbl_801BE49C
lbl_801BE488:
    subi r0, r3, 0x1
    sth r0, 0x6(r30)
    lhz r0, 0x6(r30)
    cntlzw r0, r0
    srwi r0, r0, 5
lbl_801BE49C:
    cmpwi r0, 0x0
    beq lbl_801BE4D4
    cmplwi r30, 0x0
    beq lbl_801BE4D4
    lwz r4, 0x0(r30)
    mr r3, r30
    lwz r12, 0x30(r4)
    mtctr r12
    bctrl
    lwz r4, 0x0(r30)
    mr r3, r30
    lwz r12, 0x34(r4)
    mtctr r12
    bctrl
lbl_801BE4D4:
    stw r29, lbl_802779AC(r13)
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
#else
void HSD_JObjSetCurrent(HSD_JObj* jobj) {
    if (jobj != NULL) {
        HSD_JObjRef(jobj);
    }
    HSD_JObjUnref(GVP(HSD_JObj, lbl_802779AC));
    DP_SET(GV(lbl_802779AC), jobj);
}
#endif

HSD_JObj* HSD_JObjGetCurrent(void) {
    return GVP(HSD_JObj, lbl_802779AC);
}
