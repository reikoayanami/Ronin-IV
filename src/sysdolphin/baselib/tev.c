/* RKO (27/09/26 11:05) — T5.24: trozo inicial de sysdolphin/baselib/tev.c (0x801ABF0C-0x801ABF8C, G4NJDA; decomp
 * propio): reservas de pasos de render (0x1C B), registros TEV (0x14 B) y canales (0x30 B), seguidas en el .bss. */
#include "sysdolphin/objalloc.h"

extern HSD_ObjAllocData lbl_8024B048[3];
extern HSD_ObjAllocData lbl_8024B074;
extern HSD_ObjAllocData lbl_8024B0A0;

#if defined(__MWERKS__)
/* NONMATCHING en C: el original direcciona las tres reservas desde una base común (r31). */
asm void HSD_RenderInitAllocData(void) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8024B048@ha
    li r4, 0x1c
    stw r0, 0x14(r1)
    li r5, 0x4
    stw r31, 0xc(r1)
    addi r31, r3, lbl_8024B048@l
    addi r3, r31, 0x0
    bl HSD_ObjAllocInit
    addi r3, r31, 0x2c
    li r4, 0x14
    li r5, 0x4
    bl HSD_ObjAllocInit
    addi r3, r31, 0x58
    li r4, 0x30
    li r5, 0x4
    bl HSD_ObjAllocInit
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}
#else
void HSD_RenderInitAllocData(void) {
    HSD_ObjAllocData* d = lbl_8024B048;

    HSD_ObjAllocInit(&d[0], 0x1C, 4);
    HSD_ObjAllocInit(&d[1], 0x14, 4);
    HSD_ObjAllocInit(&d[2], 0x30, 4);
}
#endif

HSD_ObjAllocData* HSD_RenderGetAllocData(void) {
    return &lbl_8024B048[0];
}

HSD_ObjAllocData* HSD_TevRegGetAllocData(void) {
    return &lbl_8024B074;
}

HSD_ObjAllocData* HSD_ChanGetAllocData(void) {
    return &lbl_8024B0A0;
}
