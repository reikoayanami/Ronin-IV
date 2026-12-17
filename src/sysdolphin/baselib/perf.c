/* RKO (02/10/26 19:59) — T5.49: sysdolphin/baselib/perf.c (0x801CAEA4-0x801CAF00, G4NJDA; decomp propio desde el asm de GNT4): HSD_PerfCountEnvelopeBlending (contador de mezclas de envelope de la estadística de rendimiento). En el DOL, su asm original; en el port, su C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void __assert();
extern u8 lbl_8021AC10[];
extern u8 lbl_80276EA0[7];
extern u8 lbl_80276EA8[7];
void HSD_PerfCountEnvelopeBlending();

asm void HSD_PerfCountEnvelopeBlending() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    cmpwi r31, 0x20
    blt lbl_801CAED0
    la r3, lbl_80276EA0(r13)
    li r4, 0xa4
    la r5, lbl_80276EA8(r13)
    bl __assert
lbl_801CAED0:
    lis r3, lbl_8021AC10@ha
    slwi r0, r31, 2
    addi r3, r3, lbl_8021AC10@l
    add r4, r3, r0
    lwz r3, 0x10(r4)
    addi r0, r3, 0x1
    stw r0, 0x10(r4)
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
#include "game/sdk.h"   /* gnames.h: __assert → la del DOL, no la de glibc */

/* estadística de rendimiento de HSD (0x90 B): +0x10 contadores de mezclas de envelope por número de pesos (0..31) */
extern gu32 lbl_8021AC10[];
extern char lbl_80276EA0[];   /* "perf.c" */
extern char lbl_80276EA8[];   /* condición del aserto */
void __assert(char* file, int line, char* cond);

void HSD_PerfCountEnvelopeBlending(s32 n) {
    if (n >= 32) __assert(lbl_80276EA0, 0xA4, lbl_80276EA8);
    lbl_8021AC10[4 + n].v++;
}
#endif
