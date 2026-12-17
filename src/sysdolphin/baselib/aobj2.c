/* RKO (30/09/26 22:35) — T5.45: trozo de sysdolphin/baselib/aobj.c (0x801AE490-0x801B0C84, G4NJDA; decomp propio desde el asm de GNT4 — KAR no se copia): AObj (callbacks, petición e intérprete de animación, carga, borrado, reserva/liberación), recorrido de animaciones por tipo (CObj/LObj/DObj/JObj, HSD_ForeachAnim) y fotogramas de rebobinado/fin. En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_FObjInterpretAnimAll();
void HSD_FObjLoadDesc();
void HSD_FObjRemoveAll();
void HSD_FObjReqAnimAll();
void HSD_FObjStopAnimAll();
void HSD_IDGetDataFromTable();
void HSD_JObjLoadJoint();
void HSD_JObjUnref();
void HSD_ObjAlloc();
void HSD_ObjFree();
void HSD_Panic();
void __assert();
void __va_arg();
void _restgpr_23();
void _restgpr_24();
void _restgpr_25();
void _restgpr_27();
void _savegpr_23();
void _savegpr_24();
void _savegpr_25();
void _savegpr_27();
void fmod();
extern u8 jumptable_80219534[];
extern u8 jumptable_80219564[];
extern u8 jumptable_80219594[];
extern u8 jumptable_802195C4[];
extern u8 jumptable_802195F4[];
extern u8 jumptable_80219624[];
extern u8 jumptable_80219654[];
extern u8 jumptable_80219684[];
extern u8 jumptable_802196B4[];
extern u8 jumptable_802196E4[];
extern u8 jumptable_80219714[];
extern u8 jumptable_80219744[];
extern u8 jumptable_80219774[];
extern u8 jumptable_802197A4[];
extern u8 jumptable_802197D4[];
extern u8 jumptable_80219804[];
extern u8 jumptable_80219870[];
extern u8 jumptable_802198A0[];
extern u8 jumptable_802198D0[];
extern u8 jumptable_80219900[];
extern u8 jumptable_80219930[];
extern u8 jumptable_80219960[];
extern u8 jumptable_80219990[];
extern u8 jumptable_802199C0[];
extern u8 jumptable_802199F0[];
extern u8 jumptable_80219A24[];
extern u8 lbl_80219500[];
extern u8 lbl_8021950C[];
extern u8 lbl_80219834[];
extern u8 lbl_80219854[];
extern u8 lbl_8024B0D0[];
extern u8 lbl_80276C80[7];
extern u8 lbl_80276C88[4];
extern u8 lbl_80276C8C[4];
extern u8 lbl_80277940[4];
extern u8 lbl_80277944[4];
extern u8 lbl_80277948[8];
extern const gf32 lbl_8027BF30;
extern const gf32 lbl_8027BF34;
void memset();
void HSD_AObjInvokeCallBacks();
void HSD_AObjReqAnim();
void HSD_AObjInterpretAnim();
void HSD_AObjLoadDesc();
void HSD_AObjRemove();
void HSD_AObjAlloc();
void HSD_AObjFree();
void CObjForeachAnim();
void LObjForeachAnim();
void DObjForeachAnim();
void JObjForeachAnim();
void HSD_ForeachAnim();
void HSD_AObjSetRewindFrame();
void HSD_AObjSetEndFrame();

asm void HSD_AObjInvokeCallBacks() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    lwz r0, lbl_80277948(r13)
    cmpwi r0, 0x0
    beq lbl_801AE4D8
    lwz r0, lbl_80277944(r13)
    cmpwi r0, 0x0
    bne lbl_801AE4D8
    lwz r31, lbl_80277940(r13)
    b lbl_801AE4D0
lbl_801AE4C0:
    lwz r12, 0x4(r31)
    mtctr r12
    bctrl
    lwz r31, 0x0(r31)
lbl_801AE4D0:
    cmplwi r31, 0x0
    bne lbl_801AE4C0
lbl_801AE4D8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_AObjReqAnim() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    beq lbl_801AE51C
    stfs f1, 0x4(r3)
    lwz r0, 0x0(r3)
    rlwinm r0, r0, 0, 2, 0
    oris r0, r0, 0x800
    stw r0, 0x0(r3)
    lwz r3, 0x14(r3)
    bl HSD_FObjReqAnimAll
lbl_801AE51C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_AObjInterpretAnim() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr. r31, r3
    stw r30, 0x18(r1)
    mr r30, r5
    stw r29, 0x14(r1)
    mr r29, r4
    beq lbl_801AE6C8
    lwz r3, 0x0(r31)
    rlwinm. r0, r3, 0, 1, 1
    beq lbl_801AE564
    b lbl_801AE6C8
lbl_801AE564:
    rlwinm. r0, r3, 0, 4, 4
    beq lbl_801AE57C
    rlwinm r0, r3, 0, 5, 3
    lfs f1, lbl_8027BF30(r2)
    stw r0, 0x0(r31)
    b lbl_801AE58C
lbl_801AE57C:
    lfs f1, 0x10(r31)
    lfs f0, 0x4(r31)
    fadds f0, f0, f1
    stfs f0, 0x4(r31)
lbl_801AE58C:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 2, 2
    beq lbl_801AE618
    lfs f2, 0xc(r31)
    lfs f0, 0x4(r31)
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_801AE618
    lfs f0, 0x8(r31)
    fcmpo cr0, f0, f2
    bge lbl_801AE600
    lwz r3, 0x14(r31)
    mr r4, r29
    mr r5, r30
    bl HSD_FObjStopAnimAll
    lfs f2, 0x8(r31)
    lfs f1, 0x4(r31)
    lfs f0, 0xc(r31)
    fsubs f1, f1, f2
    fsubs f2, f0, f2
    bl fmod
    lfs f0, 0x8(r31)
    fadd f0, f0, f1
    frsp f0, f0
    stfs f0, 0x4(r31)
    lwz r3, 0x14(r31)
    lfs f1, 0x4(r31)
    bl HSD_FObjReqAnimAll
    b lbl_801AE604
lbl_801AE600:
    stfs f2, 0x4(r31)
lbl_801AE604:
    lwz r0, 0x0(r31)
    lfs f1, lbl_8027BF30(r2)
    oris r0, r0, 0x400
    stw r0, 0x0(r31)
    b lbl_801AE624
lbl_801AE618:
    lwz r0, 0x0(r31)
    rlwinm r0, r0, 0, 6, 4
    stw r0, 0x0(r31)
lbl_801AE624:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 3, 3
    beq lbl_801AE644
    lwz r3, 0x14(r31)
    mr r4, r29
    li r5, 0x0
    bl HSD_FObjInterpretAnimAll
    b lbl_801AE654
lbl_801AE644:
    lwz r3, 0x14(r31)
    mr r4, r29
    mr r5, r30
    bl HSD_FObjInterpretAnimAll
lbl_801AE654:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 2, 2
    bne lbl_801AE69C
    lfs f1, 0xc(r31)
    lfs f0, 0x4(r31)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_801AE69C
    cmplwi r31, 0x0
    beq lbl_801AE69C
    lwz r3, 0x14(r31)
    mr r4, r29
    lfs f1, 0x10(r31)
    mr r5, r30
    bl HSD_FObjStopAnimAll
    lwz r0, 0x0(r31)
    oris r0, r0, 0x4000
    stw r0, 0x0(r31)
lbl_801AE69C:
    lwz r0, 0x0(r31)
    rlwinm. r4, r0, 0, 1, 1
    beq lbl_801AE6B4
    lwz r3, lbl_80277948(r13)
    addi r0, r3, 0x1
    stw r0, lbl_80277948(r13)
lbl_801AE6B4:
    cmplwi r4, 0x0
    bne lbl_801AE6C8
    lwz r3, lbl_80277944(r13)
    addi r0, r3, 0x1
    stw r0, lbl_80277944(r13)
lbl_801AE6C8:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_AObjLoadDesc() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr. r29, r3
    beq lbl_801AE7EC
    bl HSD_AObjAlloc
    mr. r31, r3
    lwz r0, 0x0(r29)
    beq lbl_801AE724
    lwz r3, 0x0(r31)
    rlwinm r0, r0, 0, 2, 3
    or r0, r3, r0
    stw r0, 0x0(r31)
lbl_801AE724:
    lfs f1, lbl_8027BF30(r2)
    mr r3, r31
    bl HSD_AObjSetRewindFrame
    lfs f1, 0x4(r29)
    mr r3, r31
    bl HSD_AObjSetEndFrame
    lwz r3, 0x8(r29)
    bl HSD_FObjLoadDesc
    cmplwi r31, 0x0
    mr r30, r3
    beq lbl_801AE764
    lwz r3, 0x14(r31)
    cmplwi r3, 0x0
    beq lbl_801AE760
    bl HSD_FObjRemoveAll
lbl_801AE760:
    stw r30, 0x14(r31)
lbl_801AE764:
    lwz r4, 0xc(r29)
    cmplwi r4, 0x0
    beq lbl_801AE7E4
    li r3, 0x0
    li r5, 0x0
    bl HSD_IDGetDataFromTable
    mr. r30, r3
    beq lbl_801AE7BC
    beq lbl_801AE7C8
    lhz r3, 0x4(r30)
    addi r0, r3, 0x1
    sth r0, 0x4(r30)
    lhz r0, 0x4(r30)
    cmplwi r0, 0xffff
    bne lbl_801AE7C8
    lis r3, lbl_80219500@ha
    lis r5, lbl_8021950C@ha
    addi r3, r3, lbl_80219500@l
    li r4, 0x5d
    addi r5, r5, lbl_8021950C@l
    bl __assert
    b lbl_801AE7C8
lbl_801AE7BC:
    lwz r3, 0xc(r29)
    bl HSD_JObjLoadJoint
    mr r30, r3
lbl_801AE7C8:
    cmplwi r31, 0x0
    beq lbl_801AE7E4
    lwz r3, 0x18(r31)
    cmplwi r3, 0x0
    beq lbl_801AE7E0
    bl HSD_JObjUnref
lbl_801AE7E0:
    stw r30, 0x18(r31)
lbl_801AE7E4:
    mr r3, r31
    b lbl_801AE7F0
lbl_801AE7EC:
    li r3, 0x0
lbl_801AE7F0:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_AObjRemove() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    beq lbl_801AE868
    beq lbl_801AE840
    lwz r3, 0x14(r31)
    cmplwi r3, 0x0
    beq lbl_801AE838
    bl HSD_FObjRemoveAll
lbl_801AE838:
    li r0, 0x0
    stw r0, 0x14(r31)
lbl_801AE840:
    cmplwi r31, 0x0
    beq lbl_801AE860
    lwz r3, 0x18(r31)
    cmplwi r3, 0x0
    beq lbl_801AE858
    bl HSD_JObjUnref
lbl_801AE858:
    li r0, 0x0
    stw r0, 0x18(r31)
lbl_801AE860:
    mr r3, r31
    bl HSD_AObjFree
lbl_801AE868:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_AObjAlloc() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8024B0D0@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_8024B0D0@l
    stw r31, 0xc(r1)
    bl HSD_ObjAlloc
    mr. r31, r3
    bne lbl_801AE8B0
    la r3, lbl_80276C80(r13)
    li r4, 0x1e9
    la r5, lbl_80276C88(r13)
    bl __assert
lbl_801AE8B0:
    mr r3, r31
    li r4, 0x0
    li r5, 0x1c
    bl memset
    lis r0, 0x4000
    lfs f0, lbl_8027BF34(r2)
    stw r0, 0x0(r31)
    mr r3, r31
    stfs f0, 0x10(r31)
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_AObjFree() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    beq lbl_801AE90C
    lis r5, lbl_8024B0D0@ha
    mr r4, r3
    addi r3, r5, lbl_8024B0D0@l
    bl HSD_ObjFree
lbl_801AE90C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void CObjForeachAnim() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_25
    mr. r27, r3
    mr r28, r4
    mr r29, r5
    mr r30, r6
    mr r31, r7
    beq lbl_801AEFE4
    rlwinm. r0, r28, 0, 30, 30
    beq lbl_801AEA8C
    lwz r3, 0x84(r27)
    cmplwi r3, 0x0
    beq lbl_801AEA8C
    cmplwi r30, 0xb
    bgt lbl_801AEA8C
    lis r4, jumptable_802195F4@ha
    slwi r0, r30, 2
    addi r4, r4, jumptable_802195F4@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    mr r12, r29
    mtctr r12
    bctrl
    b lbl_801AEA8C
    mr r12, r29
    lfs f1, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AEA8C
    mr r12, r29
    lwz r4, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AEA8C
    mr r12, r29
    lwz r4, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AEA8C
    mr r12, r29
    mr r4, r27
    mtctr r12
    bctrl
    b lbl_801AEA8C
    mr r12, r29
    mr r4, r27
    li r5, 0x2
    mtctr r12
    bctrl
    b lbl_801AEA8C
    mr r12, r29
    mr r4, r27
    lfs f1, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AEA8C
    mr r12, r29
    mr r4, r27
    lwz r5, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AEA8C
    mr r12, r29
    mr r4, r27
    lwz r5, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AEA8C
    mr r12, r29
    mr r4, r27
    lfs f1, 0x0(r31)
    li r5, 0x2
    mtctr r12
    bctrl
    b lbl_801AEA8C
    mr r12, r29
    mr r4, r27
    lwz r6, 0x0(r31)
    li r5, 0x2
    mtctr r12
    bctrl
    b lbl_801AEA8C
    mr r12, r29
    mr r4, r27
    lwz r6, 0x0(r31)
    li r5, 0x2
    mtctr r12
    bctrl
lbl_801AEA8C:
    lwz r26, 0x24(r27)
    cmplwi r26, 0x0
    beq lbl_801AED38
    rlwinm. r0, r28, 0, 20, 20
    beq lbl_801AEBDC
    lwz r3, 0x18(r26)
    cmplwi r3, 0x0
    beq lbl_801AEBDC
    cmplwi r30, 0xb
    bgt lbl_801AEBDC
    lis r4, jumptable_802195C4@ha
    slwi r0, r30, 2
    addi r4, r4, jumptable_802195C4@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    mr r12, r29
    mtctr r12
    bctrl
    b lbl_801AEBDC
    mr r12, r29
    lfs f1, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AEBDC
    mr r12, r29
    lwz r4, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AEBDC
    mr r12, r29
    lwz r4, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AEBDC
    mr r12, r29
    mr r4, r26
    mtctr r12
    bctrl
    b lbl_801AEBDC
    mr r12, r29
    mr r4, r26
    li r5, 0xc
    mtctr r12
    bctrl
    b lbl_801AEBDC
    mr r12, r29
    mr r4, r26
    lfs f1, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AEBDC
    mr r12, r29
    mr r4, r26
    lwz r5, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AEBDC
    mr r12, r29
    mr r4, r26
    lwz r5, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AEBDC
    mr r12, r29
    mr r4, r26
    lfs f1, 0x0(r31)
    li r5, 0xc
    mtctr r12
    bctrl
    b lbl_801AEBDC
    mr r12, r29
    mr r4, r26
    lwz r6, 0x0(r31)
    li r5, 0xc
    mtctr r12
    bctrl
    b lbl_801AEBDC
    mr r12, r29
    mr r4, r26
    lwz r6, 0x0(r31)
    li r5, 0xc
    mtctr r12
    bctrl
lbl_801AEBDC:
    lwz r26, 0x1c(r26)
    rlwinm r25, r28, 0, 22, 22
    b lbl_801AED30
lbl_801AEBE8:
    cmpwi r25, 0x0
    beq lbl_801AED2C
    lwz r3, 0x18(r26)
    cmplwi r3, 0x0
    beq lbl_801AED2C
    cmplwi r30, 0xb
    bgt lbl_801AED2C
    lis r4, jumptable_80219594@ha
    slwi r0, r30, 2
    addi r4, r4, jumptable_80219594@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    mr r12, r29
    mtctr r12
    bctrl
    b lbl_801AED2C
    mr r12, r29
    lfs f1, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AED2C
    mr r12, r29
    lwz r4, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AED2C
    mr r12, r29
    lwz r4, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AED2C
    mr r12, r29
    mr r4, r26
    mtctr r12
    bctrl
    b lbl_801AED2C
    mr r12, r29
    mr r4, r26
    li r5, 0xa
    mtctr r12
    bctrl
    b lbl_801AED2C
    mr r12, r29
    mr r4, r26
    lfs f1, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AED2C
    mr r12, r29
    mr r4, r26
    lwz r5, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AED2C
    mr r12, r29
    mr r4, r26
    lwz r5, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AED2C
    mr r12, r29
    mr r4, r26
    lfs f1, 0x0(r31)
    li r5, 0xa
    mtctr r12
    bctrl
    b lbl_801AED2C
    mr r12, r29
    mr r4, r26
    lwz r6, 0x0(r31)
    li r5, 0xa
    mtctr r12
    bctrl
    b lbl_801AED2C
    mr r12, r29
    mr r4, r26
    lwz r6, 0x0(r31)
    li r5, 0xa
    mtctr r12
    bctrl
lbl_801AED2C:
    lwz r26, 0x0(r26)
lbl_801AED30:
    cmplwi r26, 0x0
    bne lbl_801AEBE8
lbl_801AED38:
    lwz r26, 0x28(r27)
    cmplwi r26, 0x0
    beq lbl_801AEFE4
    rlwinm. r0, r28, 0, 20, 20
    beq lbl_801AEE88
    lwz r3, 0x18(r26)
    cmplwi r3, 0x0
    beq lbl_801AEE88
    cmplwi r30, 0xb
    bgt lbl_801AEE88
    lis r4, jumptable_80219564@ha
    slwi r0, r30, 2
    addi r4, r4, jumptable_80219564@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    mr r12, r29
    mtctr r12
    bctrl
    b lbl_801AEE88
    mr r12, r29
    lfs f1, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AEE88
    mr r12, r29
    lwz r4, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AEE88
    mr r12, r29
    lwz r4, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AEE88
    mr r12, r29
    mr r4, r26
    mtctr r12
    bctrl
    b lbl_801AEE88
    mr r12, r29
    mr r4, r26
    li r5, 0xc
    mtctr r12
    bctrl
    b lbl_801AEE88
    mr r12, r29
    mr r4, r26
    lfs f1, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AEE88
    mr r12, r29
    mr r4, r26
    lwz r5, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AEE88
    mr r12, r29
    mr r4, r26
    lwz r5, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AEE88
    mr r12, r29
    mr r4, r26
    lfs f1, 0x0(r31)
    li r5, 0xc
    mtctr r12
    bctrl
    b lbl_801AEE88
    mr r12, r29
    mr r4, r26
    lwz r6, 0x0(r31)
    li r5, 0xc
    mtctr r12
    bctrl
    b lbl_801AEE88
    mr r12, r29
    mr r4, r26
    lwz r6, 0x0(r31)
    li r5, 0xc
    mtctr r12
    bctrl
lbl_801AEE88:
    lwz r26, 0x1c(r26)
    rlwinm r25, r28, 0, 22, 22
    b lbl_801AEFDC
lbl_801AEE94:
    cmpwi r25, 0x0
    beq lbl_801AEFD8
    lwz r3, 0x18(r26)
    cmplwi r3, 0x0
    beq lbl_801AEFD8
    cmplwi r30, 0xb
    bgt lbl_801AEFD8
    lis r4, jumptable_80219534@ha
    slwi r0, r30, 2
    addi r4, r4, jumptable_80219534@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    mr r12, r29
    mtctr r12
    bctrl
    b lbl_801AEFD8
    mr r12, r29
    lfs f1, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AEFD8
    mr r12, r29
    lwz r4, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AEFD8
    mr r12, r29
    lwz r4, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AEFD8
    mr r12, r29
    mr r4, r26
    mtctr r12
    bctrl
    b lbl_801AEFD8
    mr r12, r29
    mr r4, r26
    li r5, 0xa
    mtctr r12
    bctrl
    b lbl_801AEFD8
    mr r12, r29
    mr r4, r26
    lfs f1, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AEFD8
    mr r12, r29
    mr r4, r26
    lwz r5, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AEFD8
    mr r12, r29
    mr r4, r26
    lwz r5, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AEFD8
    mr r12, r29
    mr r4, r26
    lfs f1, 0x0(r31)
    li r5, 0xa
    mtctr r12
    bctrl
    b lbl_801AEFD8
    mr r12, r29
    mr r4, r26
    lwz r6, 0x0(r31)
    li r5, 0xa
    mtctr r12
    bctrl
    b lbl_801AEFD8
    mr r12, r29
    mr r4, r26
    lwz r6, 0x0(r31)
    li r5, 0xa
    mtctr r12
    bctrl
lbl_801AEFD8:
    lwz r26, 0x0(r26)
lbl_801AEFDC:
    cmplwi r26, 0x0
    bne lbl_801AEE94
lbl_801AEFE4:
    addi r11, r1, 0x30
    bl _restgpr_25
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void LObjForeachAnim() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_24
    mr r25, r3
    mr r26, r5
    mr r27, r6
    mr r28, r7
    rlwinm r31, r4, 0, 25, 25
    rlwinm r30, r4, 0, 20, 20
    rlwinm r29, r4, 0, 22, 22
    b lbl_801AF6C8
lbl_801AF030:
    cmpwi r31, 0x0
    beq lbl_801AF174
    lwz r3, 0x48(r25)
    cmplwi r3, 0x0
    beq lbl_801AF174
    cmplwi r27, 0xb
    bgt lbl_801AF174
    lis r4, jumptable_802196E4@ha
    slwi r0, r27, 2
    addi r4, r4, jumptable_802196E4@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    mr r12, r26
    mtctr r12
    bctrl
    b lbl_801AF174
    mr r12, r26
    lfs f1, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF174
    mr r12, r26
    lwz r4, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF174
    mr r12, r26
    lwz r4, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF174
    mr r12, r26
    mr r4, r25
    mtctr r12
    bctrl
    b lbl_801AF174
    mr r12, r26
    mr r4, r25
    li r5, 0x7
    mtctr r12
    bctrl
    b lbl_801AF174
    mr r12, r26
    mr r4, r25
    lfs f1, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF174
    mr r12, r26
    mr r4, r25
    lwz r5, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF174
    mr r12, r26
    mr r4, r25
    lwz r5, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF174
    mr r12, r26
    mr r4, r25
    lfs f1, 0x0(r28)
    li r5, 0x7
    mtctr r12
    bctrl
    b lbl_801AF174
    mr r12, r26
    mr r4, r25
    lwz r6, 0x0(r28)
    li r5, 0x7
    mtctr r12
    bctrl
    b lbl_801AF174
    mr r12, r26
    mr r4, r25
    lwz r6, 0x0(r28)
    li r5, 0x7
    mtctr r12
    bctrl
lbl_801AF174:
    lwz r24, 0x18(r25)
    cmplwi r24, 0x0
    beq lbl_801AF41C
    cmpwi r30, 0x0
    beq lbl_801AF2C4
    lwz r3, 0x18(r24)
    cmplwi r3, 0x0
    beq lbl_801AF2C4
    cmplwi r27, 0xb
    bgt lbl_801AF2C4
    lis r4, jumptable_802196B4@ha
    slwi r0, r27, 2
    addi r4, r4, jumptable_802196B4@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    mr r12, r26
    mtctr r12
    bctrl
    b lbl_801AF2C4
    mr r12, r26
    lfs f1, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF2C4
    mr r12, r26
    lwz r4, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF2C4
    mr r12, r26
    lwz r4, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF2C4
    mr r12, r26
    mr r4, r24
    mtctr r12
    bctrl
    b lbl_801AF2C4
    mr r12, r26
    mr r4, r24
    li r5, 0xc
    mtctr r12
    bctrl
    b lbl_801AF2C4
    mr r12, r26
    mr r4, r24
    lfs f1, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF2C4
    mr r12, r26
    mr r4, r24
    lwz r5, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF2C4
    mr r12, r26
    mr r4, r24
    lwz r5, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF2C4
    mr r12, r26
    mr r4, r24
    lfs f1, 0x0(r28)
    li r5, 0xc
    mtctr r12
    bctrl
    b lbl_801AF2C4
    mr r12, r26
    mr r4, r24
    lwz r6, 0x0(r28)
    li r5, 0xc
    mtctr r12
    bctrl
    b lbl_801AF2C4
    mr r12, r26
    mr r4, r24
    lwz r6, 0x0(r28)
    li r5, 0xc
    mtctr r12
    bctrl
lbl_801AF2C4:
    lwz r24, 0x1c(r24)
    b lbl_801AF414
lbl_801AF2CC:
    cmpwi r29, 0x0
    beq lbl_801AF410
    lwz r3, 0x18(r24)
    cmplwi r3, 0x0
    beq lbl_801AF410
    cmplwi r27, 0xb
    bgt lbl_801AF410
    lis r4, jumptable_80219684@ha
    slwi r0, r27, 2
    addi r4, r4, jumptable_80219684@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    mr r12, r26
    mtctr r12
    bctrl
    b lbl_801AF410
    mr r12, r26
    lfs f1, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF410
    mr r12, r26
    lwz r4, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF410
    mr r12, r26
    lwz r4, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF410
    mr r12, r26
    mr r4, r24
    mtctr r12
    bctrl
    b lbl_801AF410
    mr r12, r26
    mr r4, r24
    li r5, 0xa
    mtctr r12
    bctrl
    b lbl_801AF410
    mr r12, r26
    mr r4, r24
    lfs f1, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF410
    mr r12, r26
    mr r4, r24
    lwz r5, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF410
    mr r12, r26
    mr r4, r24
    lwz r5, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF410
    mr r12, r26
    mr r4, r24
    lfs f1, 0x0(r28)
    li r5, 0xa
    mtctr r12
    bctrl
    b lbl_801AF410
    mr r12, r26
    mr r4, r24
    lwz r6, 0x0(r28)
    li r5, 0xa
    mtctr r12
    bctrl
    b lbl_801AF410
    mr r12, r26
    mr r4, r24
    lwz r6, 0x0(r28)
    li r5, 0xa
    mtctr r12
    bctrl
lbl_801AF410:
    lwz r24, 0x0(r24)
lbl_801AF414:
    cmplwi r24, 0x0
    bne lbl_801AF2CC
lbl_801AF41C:
    lwz r24, 0x1c(r25)
    cmplwi r24, 0x0
    beq lbl_801AF6C4
    cmpwi r30, 0x0
    beq lbl_801AF56C
    lwz r3, 0x18(r24)
    cmplwi r3, 0x0
    beq lbl_801AF56C
    cmplwi r27, 0xb
    bgt lbl_801AF56C
    lis r4, jumptable_80219654@ha
    slwi r0, r27, 2
    addi r4, r4, jumptable_80219654@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    mr r12, r26
    mtctr r12
    bctrl
    b lbl_801AF56C
    mr r12, r26
    lfs f1, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF56C
    mr r12, r26
    lwz r4, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF56C
    mr r12, r26
    lwz r4, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF56C
    mr r12, r26
    mr r4, r24
    mtctr r12
    bctrl
    b lbl_801AF56C
    mr r12, r26
    mr r4, r24
    li r5, 0xc
    mtctr r12
    bctrl
    b lbl_801AF56C
    mr r12, r26
    mr r4, r24
    lfs f1, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF56C
    mr r12, r26
    mr r4, r24
    lwz r5, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF56C
    mr r12, r26
    mr r4, r24
    lwz r5, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF56C
    mr r12, r26
    mr r4, r24
    lfs f1, 0x0(r28)
    li r5, 0xc
    mtctr r12
    bctrl
    b lbl_801AF56C
    mr r12, r26
    mr r4, r24
    lwz r6, 0x0(r28)
    li r5, 0xc
    mtctr r12
    bctrl
    b lbl_801AF56C
    mr r12, r26
    mr r4, r24
    lwz r6, 0x0(r28)
    li r5, 0xc
    mtctr r12
    bctrl
lbl_801AF56C:
    lwz r24, 0x1c(r24)
    b lbl_801AF6BC
lbl_801AF574:
    cmpwi r29, 0x0
    beq lbl_801AF6B8
    lwz r3, 0x18(r24)
    cmplwi r3, 0x0
    beq lbl_801AF6B8
    cmplwi r27, 0xb
    bgt lbl_801AF6B8
    lis r4, jumptable_80219624@ha
    slwi r0, r27, 2
    addi r4, r4, jumptable_80219624@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    mr r12, r26
    mtctr r12
    bctrl
    b lbl_801AF6B8
    mr r12, r26
    lfs f1, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF6B8
    mr r12, r26
    lwz r4, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF6B8
    mr r12, r26
    lwz r4, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF6B8
    mr r12, r26
    mr r4, r24
    mtctr r12
    bctrl
    b lbl_801AF6B8
    mr r12, r26
    mr r4, r24
    li r5, 0xa
    mtctr r12
    bctrl
    b lbl_801AF6B8
    mr r12, r26
    mr r4, r24
    lfs f1, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF6B8
    mr r12, r26
    mr r4, r24
    lwz r5, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF6B8
    mr r12, r26
    mr r4, r24
    lwz r5, 0x0(r28)
    mtctr r12
    bctrl
    b lbl_801AF6B8
    mr r12, r26
    mr r4, r24
    lfs f1, 0x0(r28)
    li r5, 0xa
    mtctr r12
    bctrl
    b lbl_801AF6B8
    mr r12, r26
    mr r4, r24
    lwz r6, 0x0(r28)
    li r5, 0xa
    mtctr r12
    bctrl
    b lbl_801AF6B8
    mr r12, r26
    mr r4, r24
    lwz r6, 0x0(r28)
    li r5, 0xa
    mtctr r12
    bctrl
lbl_801AF6B8:
    lwz r24, 0x0(r24)
lbl_801AF6BC:
    cmplwi r24, 0x0
    bne lbl_801AF574
lbl_801AF6C4:
    lwz r25, 0xc(r25)
lbl_801AF6C8:
    cmplwi r25, 0x0
    bne lbl_801AF030
    addi r11, r1, 0x30
    bl _restgpr_24
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void DObjForeachAnim() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_23
    mr r24, r3
    mr r25, r5
    mr r26, r6
    mr r27, r7
    rlwinm r31, r4, 0, 29, 29
    rlwinm r30, r4, 0, 24, 24
    rlwinm r29, r4, 0, 21, 21
    rlwinm r28, r4, 0, 23, 23
    b lbl_801AFC68
lbl_801AF720:
    cmpwi r31, 0x0
    beq lbl_801AF864
    lwz r3, 0x10(r24)
    cmplwi r3, 0x0
    beq lbl_801AF864
    cmplwi r26, 0xb
    bgt lbl_801AF864
    lis r4, jumptable_802197A4@ha
    slwi r0, r26, 2
    addi r4, r4, jumptable_802197A4@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    mr r12, r25
    mtctr r12
    bctrl
    b lbl_801AF864
    mr r12, r25
    lfs f1, 0x0(r27)
    mtctr r12
    bctrl
    b lbl_801AF864
    mr r12, r25
    lwz r4, 0x0(r27)
    mtctr r12
    bctrl
    b lbl_801AF864
    mr r12, r25
    lwz r4, 0x0(r27)
    mtctr r12
    bctrl
    b lbl_801AF864
    mr r12, r25
    mr r4, r24
    mtctr r12
    bctrl
    b lbl_801AF864
    mr r12, r25
    mr r4, r24
    li r5, 0x3
    mtctr r12
    bctrl
    b lbl_801AF864
    mr r12, r25
    mr r4, r24
    lfs f1, 0x0(r27)
    mtctr r12
    bctrl
    b lbl_801AF864
    mr r12, r25
    mr r4, r24
    lwz r5, 0x0(r27)
    mtctr r12
    bctrl
    b lbl_801AF864
    mr r12, r25
    mr r4, r24
    lwz r5, 0x0(r27)
    mtctr r12
    bctrl
    b lbl_801AF864
    mr r12, r25
    mr r4, r24
    lfs f1, 0x0(r27)
    li r5, 0x3
    mtctr r12
    bctrl
    b lbl_801AF864
    mr r12, r25
    mr r4, r24
    lwz r6, 0x0(r27)
    li r5, 0x3
    mtctr r12
    bctrl
    b lbl_801AF864
    mr r12, r25
    mr r4, r24
    lwz r6, 0x0(r27)
    li r5, 0x3
    mtctr r12
    bctrl
lbl_801AF864:
    lwz r23, 0x8(r24)
    cmplwi r23, 0x0
    beq lbl_801AFB0C
    cmpwi r30, 0x0
    beq lbl_801AF9B4
    lwz r3, 0x14(r23)
    cmplwi r3, 0x0
    beq lbl_801AF9B4
    cmplwi r26, 0xb
    bgt lbl_801AF9B4
    lis r4, jumptable_80219774@ha
    slwi r0, r26, 2
    addi r4, r4, jumptable_80219774@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    mr r12, r25
    mtctr r12
    bctrl
    b lbl_801AF9B4
    mr r12, r25
    lfs f1, 0x0(r27)
    mtctr r12
    bctrl
    b lbl_801AF9B4
    mr r12, r25
    lwz r4, 0x0(r27)
    mtctr r12
    bctrl
    b lbl_801AF9B4
    mr r12, r25
    lwz r4, 0x0(r27)
    mtctr r12
    bctrl
    b lbl_801AF9B4
    mr r12, r25
    mr r4, r23
    mtctr r12
    bctrl
    b lbl_801AF9B4
    mr r12, r25
    mr r4, r23
    li r5, 0x8
    mtctr r12
    bctrl
    b lbl_801AF9B4
    mr r12, r25
    mr r4, r23
    lfs f1, 0x0(r27)
    mtctr r12
    bctrl
    b lbl_801AF9B4
    mr r12, r25
    mr r4, r23
    lwz r5, 0x0(r27)
    mtctr r12
    bctrl
    b lbl_801AF9B4
    mr r12, r25
    mr r4, r23
    lwz r5, 0x0(r27)
    mtctr r12
    bctrl
    b lbl_801AF9B4
    mr r12, r25
    mr r4, r23
    lfs f1, 0x0(r27)
    li r5, 0x8
    mtctr r12
    bctrl
    b lbl_801AF9B4
    mr r12, r25
    mr r4, r23
    lwz r6, 0x0(r27)
    li r5, 0x8
    mtctr r12
    bctrl
    b lbl_801AF9B4
    mr r12, r25
    mr r4, r23
    lwz r6, 0x0(r27)
    li r5, 0x8
    mtctr r12
    bctrl
lbl_801AF9B4:
    lwz r23, 0x8(r23)
    b lbl_801AFB04
lbl_801AF9BC:
    cmpwi r29, 0x0
    beq lbl_801AFB00
    lwz r3, 0x64(r23)
    cmplwi r3, 0x0
    beq lbl_801AFB00
    cmplwi r26, 0xb
    bgt lbl_801AFB00
    lis r4, jumptable_80219744@ha
    slwi r0, r26, 2
    addi r4, r4, jumptable_80219744@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    mr r12, r25
    mtctr r12
    bctrl
    b lbl_801AFB00
    mr r12, r25
    lfs f1, 0x0(r27)
    mtctr r12
    bctrl
    b lbl_801AFB00
    mr r12, r25
    lwz r4, 0x0(r27)
    mtctr r12
    bctrl
    b lbl_801AFB00
    mr r12, r25
    lwz r4, 0x0(r27)
    mtctr r12
    bctrl
    b lbl_801AFB00
    mr r12, r25
    mr r4, r23
    mtctr r12
    bctrl
    b lbl_801AFB00
    mr r12, r25
    mr r4, r23
    li r5, 0xb
    mtctr r12
    bctrl
    b lbl_801AFB00
    mr r12, r25
    mr r4, r23
    lfs f1, 0x0(r27)
    mtctr r12
    bctrl
    b lbl_801AFB00
    mr r12, r25
    mr r4, r23
    lwz r5, 0x0(r27)
    mtctr r12
    bctrl
    b lbl_801AFB00
    mr r12, r25
    mr r4, r23
    lwz r5, 0x0(r27)
    mtctr r12
    bctrl
    b lbl_801AFB00
    mr r12, r25
    mr r4, r23
    lfs f1, 0x0(r27)
    li r5, 0xb
    mtctr r12
    bctrl
    b lbl_801AFB00
    mr r12, r25
    mr r4, r23
    lwz r6, 0x0(r27)
    li r5, 0xb
    mtctr r12
    bctrl
    b lbl_801AFB00
    mr r12, r25
    mr r4, r23
    lwz r6, 0x0(r27)
    li r5, 0xb
    mtctr r12
    bctrl
lbl_801AFB00:
    lwz r23, 0x8(r23)
lbl_801AFB04:
    cmplwi r23, 0x0
    bne lbl_801AF9BC
lbl_801AFB0C:
    lwz r23, 0xc(r24)
    b lbl_801AFC5C
lbl_801AFB14:
    cmpwi r28, 0x0
    beq lbl_801AFC58
    lwz r3, 0x18(r23)
    cmplwi r3, 0x0
    beq lbl_801AFC58
    cmplwi r26, 0xb
    bgt lbl_801AFC58
    lis r4, jumptable_80219714@ha
    slwi r0, r26, 2
    addi r4, r4, jumptable_80219714@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    mr r12, r25
    mtctr r12
    bctrl
    b lbl_801AFC58
    mr r12, r25
    lfs f1, 0x0(r27)
    mtctr r12
    bctrl
    b lbl_801AFC58
    mr r12, r25
    lwz r4, 0x0(r27)
    mtctr r12
    bctrl
    b lbl_801AFC58
    mr r12, r25
    lwz r4, 0x0(r27)
    mtctr r12
    bctrl
    b lbl_801AFC58
    mr r12, r25
    mr r4, r23
    mtctr r12
    bctrl
    b lbl_801AFC58
    mr r12, r25
    mr r4, r23
    li r5, 0x9
    mtctr r12
    bctrl
    b lbl_801AFC58
    mr r12, r25
    mr r4, r23
    lfs f1, 0x0(r27)
    mtctr r12
    bctrl
    b lbl_801AFC58
    mr r12, r25
    mr r4, r23
    lwz r5, 0x0(r27)
    mtctr r12
    bctrl
    b lbl_801AFC58
    mr r12, r25
    mr r4, r23
    lwz r5, 0x0(r27)
    mtctr r12
    bctrl
    b lbl_801AFC58
    mr r12, r25
    mr r4, r23
    lfs f1, 0x0(r27)
    li r5, 0x9
    mtctr r12
    bctrl
    b lbl_801AFC58
    mr r12, r25
    mr r4, r23
    lwz r6, 0x0(r27)
    li r5, 0x9
    mtctr r12
    bctrl
    b lbl_801AFC58
    mr r12, r25
    mr r4, r23
    lwz r6, 0x0(r27)
    li r5, 0x9
    mtctr r12
    bctrl
lbl_801AFC58:
    lwz r23, 0x4(r23)
lbl_801AFC5C:
    cmplwi r23, 0x0
    bne lbl_801AFB14
    lwz r24, 0x4(r24)
lbl_801AFC68:
    cmplwi r24, 0x0
    bne lbl_801AF720
    addi r11, r1, 0x30
    bl _restgpr_23
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void JObjForeachAnim() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_25
    mr. r27, r3
    mr r28, r4
    mr r29, r5
    mr r30, r6
    mr r31, r7
    bne lbl_801AFCC4
    la r3, lbl_80276C80(r13)
    li r4, 0x2cb
    la r5, lbl_80276C8C(r13)
    bl __assert
lbl_801AFCC4:
    rlwinm. r0, r28, 0, 26, 26
    beq lbl_801AFE08
    lwz r3, 0x7c(r27)
    cmplwi r3, 0x0
    beq lbl_801AFE08
    cmplwi r30, 0xb
    bgt lbl_801AFE08
    lis r4, jumptable_80219804@ha
    slwi r0, r30, 2
    addi r4, r4, jumptable_80219804@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    mr r12, r29
    mtctr r12
    bctrl
    b lbl_801AFE08
    mr r12, r29
    lfs f1, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AFE08
    mr r12, r29
    lwz r4, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AFE08
    mr r12, r29
    lwz r4, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AFE08
    mr r12, r29
    mr r4, r27
    mtctr r12
    bctrl
    b lbl_801AFE08
    mr r12, r29
    mr r4, r27
    li r5, 0x6
    mtctr r12
    bctrl
    b lbl_801AFE08
    mr r12, r29
    mr r4, r27
    lfs f1, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AFE08
    mr r12, r29
    mr r4, r27
    lwz r5, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AFE08
    mr r12, r29
    mr r4, r27
    lwz r5, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AFE08
    mr r12, r29
    mr r4, r27
    lfs f1, 0x0(r31)
    li r5, 0x6
    mtctr r12
    bctrl
    b lbl_801AFE08
    mr r12, r29
    mr r4, r27
    lwz r6, 0x0(r31)
    li r5, 0x6
    mtctr r12
    bctrl
    b lbl_801AFE08
    mr r12, r29
    mr r4, r27
    lwz r6, 0x0(r31)
    li r5, 0x6
    mtctr r12
    bctrl
lbl_801AFE08:
    lwz r0, 0x14(r27)
    andi. r0, r0, 0x4020
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801AFE34
    lwz r3, 0x18(r27)
    mr r4, r28
    mr r5, r29
    mr r6, r30
    mr r7, r31
    bl DObjForeachAnim
lbl_801AFE34:
    lwz r26, 0x80(r27)
    rlwinm r25, r28, 0, 22, 22
    b lbl_801AFF88
lbl_801AFE40:
    cmpwi r25, 0x0
    beq lbl_801AFF84
    lwz r3, 0x18(r26)
    cmplwi r3, 0x0
    beq lbl_801AFF84
    cmplwi r30, 0xb
    bgt lbl_801AFF84
    lis r4, jumptable_802197D4@ha
    slwi r0, r30, 2
    addi r4, r4, jumptable_802197D4@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    mr r12, r29
    mtctr r12
    bctrl
    b lbl_801AFF84
    mr r12, r29
    lfs f1, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AFF84
    mr r12, r29
    lwz r4, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AFF84
    mr r12, r29
    lwz r4, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AFF84
    mr r12, r29
    mr r4, r26
    mtctr r12
    bctrl
    b lbl_801AFF84
    mr r12, r29
    mr r4, r26
    li r5, 0xa
    mtctr r12
    bctrl
    b lbl_801AFF84
    mr r12, r29
    mr r4, r26
    lfs f1, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AFF84
    mr r12, r29
    mr r4, r26
    lwz r5, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AFF84
    mr r12, r29
    mr r4, r26
    lwz r5, 0x0(r31)
    mtctr r12
    bctrl
    b lbl_801AFF84
    mr r12, r29
    mr r4, r26
    lfs f1, 0x0(r31)
    li r5, 0xa
    mtctr r12
    bctrl
    b lbl_801AFF84
    mr r12, r29
    mr r4, r26
    lwz r6, 0x0(r31)
    li r5, 0xa
    mtctr r12
    bctrl
    b lbl_801AFF84
    mr r12, r29
    mr r4, r26
    lwz r6, 0x0(r31)
    li r5, 0xa
    mtctr r12
    bctrl
lbl_801AFF84:
    lwz r26, 0x0(r26)
lbl_801AFF88:
    cmplwi r26, 0x0
    bne lbl_801AFE40
    lwz r0, 0x14(r27)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_801AFFC8
    lwz r27, 0x10(r27)
    b lbl_801AFFC0
lbl_801AFFA4:
    mr r3, r27
    mr r4, r28
    mr r5, r29
    mr r6, r30
    mr r7, r31
    bl JObjForeachAnim
    lwz r27, 0x8(r27)
lbl_801AFFC0:
    cmplwi r27, 0x0
    bne lbl_801AFFA4
lbl_801AFFC8:
    addi r11, r1, 0x30
    bl _restgpr_25
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void HSD_ForeachAnim() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    addi r11, r1, 0x90
    bl _savegpr_27
    mr r27, r3
    mr r28, r4
    mr r29, r5
    mr r30, r6
    mr r31, r7
    bne cr1, lbl_801B002C
    stfd f1, 0x28(r1)
    stfd f2, 0x30(r1)
    stfd f3, 0x38(r1)
    stfd f4, 0x40(r1)
    stfd f5, 0x48(r1)
    stfd f6, 0x50(r1)
    stfd f7, 0x58(r1)
    stfd f8, 0x60(r1)
lbl_801B002C:
    cmplwi r27, 0x0
    stw r3, 0x8(r1)
    stw r4, 0xc(r1)
    stw r5, 0x10(r1)
    stw r6, 0x14(r1)
    stw r7, 0x18(r1)
    stw r8, 0x1c(r1)
    stw r9, 0x20(r1)
    stw r10, 0x24(r1)
    beq lbl_801B0C4C
    addi r3, r1, 0x98
    addi r0, r1, 0x8
    lis r4, 0x500
    cmplwi r31, 0xb
    stw r4, 0x6c(r1)
    stw r3, 0x70(r1)
    stw r0, 0x74(r1)
    bgt lbl_801B00D8
    lis r3, jumptable_80219A24@ha
    slwi r0, r31, 2
    addi r3, r3, jumptable_80219A24@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    addi r3, r1, 0x6c
    li r4, 0x3
    bl __va_arg
    lfd f0, 0x0(r3)
    frsp f0, f0
    stfs f0, 0x68(r1)
    b lbl_801B00EC
    addi r3, r1, 0x6c
    li r4, 0x1
    bl __va_arg
    lwz r0, 0x0(r3)
    stw r0, 0x68(r1)
    b lbl_801B00EC
    addi r3, r1, 0x6c
    li r4, 0x1
    bl __va_arg
    lwz r0, 0x0(r3)
    stw r0, 0x68(r1)
    b lbl_801B00EC
lbl_801B00D8:
    lis r4, lbl_80219834@ha
    la r3, lbl_80276C80(r13)
    addi r5, r4, lbl_80219834@l
    li r4, 0x33a
    bl HSD_Panic
lbl_801B00EC:
    cmplwi r28, 0xc
    bgt lbl_801B0C38
    lis r3, jumptable_802199F0@ha
    slwi r0, r28, 2
    addi r3, r3, jumptable_802199F0@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    mr r3, r27
    mr r4, r29
    mr r5, r30
    mr r6, r31
    addi r7, r1, 0x68
    bl JObjForeachAnim
    b lbl_801B0C4C
    mr r3, r27
    mr r4, r29
    mr r5, r30
    mr r6, r31
    addi r7, r1, 0x68
    bl DObjForeachAnim
    b lbl_801B0C4C
    cmplwi r27, 0x0
    beq lbl_801B0C4C
    rlwinm. r0, r29, 0, 24, 24
    beq lbl_801B0290
    lwz r3, 0x14(r27)
    cmplwi r3, 0x0
    beq lbl_801B0290
    cmplwi r31, 0xb
    bgt lbl_801B0290
    lis r4, jumptable_802199C0@ha
    slwi r0, r31, 2
    addi r4, r4, jumptable_802199C0@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    mr r12, r30
    mtctr r12
    bctrl
    b lbl_801B0290
    mr r12, r30
    lfs f1, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0290
    mr r12, r30
    lwz r4, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0290
    mr r12, r30
    lwz r4, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0290
    mr r12, r30
    mr r4, r27
    mtctr r12
    bctrl
    b lbl_801B0290
    mr r12, r30
    mr r4, r27
    li r5, 0x8
    mtctr r12
    bctrl
    b lbl_801B0290
    mr r12, r30
    mr r4, r27
    lfs f1, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0290
    mr r12, r30
    mr r4, r27
    lwz r5, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0290
    mr r12, r30
    mr r4, r27
    lwz r5, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0290
    mr r12, r30
    mr r4, r27
    lfs f1, 0x68(r1)
    li r5, 0x8
    mtctr r12
    bctrl
    b lbl_801B0290
    mr r12, r30
    mr r4, r27
    lwz r6, 0x68(r1)
    li r5, 0x8
    mtctr r12
    bctrl
    b lbl_801B0290
    mr r12, r30
    mr r4, r27
    lwz r6, 0x68(r1)
    li r5, 0x8
    mtctr r12
    bctrl
lbl_801B0290:
    lwz r27, 0x8(r27)
    rlwinm r28, r29, 0, 21, 21
    b lbl_801B03E4
lbl_801B029C:
    cmpwi r28, 0x0
    beq lbl_801B03E0
    lwz r3, 0x64(r27)
    cmplwi r3, 0x0
    beq lbl_801B03E0
    cmplwi r31, 0xb
    bgt lbl_801B03E0
    lis r4, jumptable_80219990@ha
    slwi r0, r31, 2
    addi r4, r4, jumptable_80219990@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    mr r12, r30
    mtctr r12
    bctrl
    b lbl_801B03E0
    mr r12, r30
    lfs f1, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B03E0
    mr r12, r30
    lwz r4, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B03E0
    mr r12, r30
    lwz r4, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B03E0
    mr r12, r30
    mr r4, r27
    mtctr r12
    bctrl
    b lbl_801B03E0
    mr r12, r30
    mr r4, r27
    li r5, 0xb
    mtctr r12
    bctrl
    b lbl_801B03E0
    mr r12, r30
    mr r4, r27
    lfs f1, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B03E0
    mr r12, r30
    mr r4, r27
    lwz r5, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B03E0
    mr r12, r30
    mr r4, r27
    lwz r5, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B03E0
    mr r12, r30
    mr r4, r27
    lfs f1, 0x68(r1)
    li r5, 0xb
    mtctr r12
    bctrl
    b lbl_801B03E0
    mr r12, r30
    mr r4, r27
    lwz r6, 0x68(r1)
    li r5, 0xb
    mtctr r12
    bctrl
    b lbl_801B03E0
    mr r12, r30
    mr r4, r27
    lwz r6, 0x68(r1)
    li r5, 0xb
    mtctr r12
    bctrl
lbl_801B03E0:
    lwz r27, 0x8(r27)
lbl_801B03E4:
    cmplwi r27, 0x0
    bne lbl_801B029C
    b lbl_801B0C4C
    rlwinm r28, r29, 0, 23, 23
    b lbl_801B0540
lbl_801B03F8:
    cmpwi r28, 0x0
    beq lbl_801B053C
    lwz r3, 0x18(r27)
    cmplwi r3, 0x0
    beq lbl_801B053C
    cmplwi r31, 0xb
    bgt lbl_801B053C
    lis r4, jumptable_80219960@ha
    slwi r0, r31, 2
    addi r4, r4, jumptable_80219960@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    mr r12, r30
    mtctr r12
    bctrl
    b lbl_801B053C
    mr r12, r30
    lfs f1, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B053C
    mr r12, r30
    lwz r4, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B053C
    mr r12, r30
    lwz r4, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B053C
    mr r12, r30
    mr r4, r27
    mtctr r12
    bctrl
    b lbl_801B053C
    mr r12, r30
    mr r4, r27
    li r5, 0x9
    mtctr r12
    bctrl
    b lbl_801B053C
    mr r12, r30
    mr r4, r27
    lfs f1, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B053C
    mr r12, r30
    mr r4, r27
    lwz r5, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B053C
    mr r12, r30
    mr r4, r27
    lwz r5, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B053C
    mr r12, r30
    mr r4, r27
    lfs f1, 0x68(r1)
    li r5, 0x9
    mtctr r12
    bctrl
    b lbl_801B053C
    mr r12, r30
    mr r4, r27
    lwz r6, 0x68(r1)
    li r5, 0x9
    mtctr r12
    bctrl
    b lbl_801B053C
    mr r12, r30
    mr r4, r27
    lwz r6, 0x68(r1)
    li r5, 0x9
    mtctr r12
    bctrl
lbl_801B053C:
    lwz r27, 0x4(r27)
lbl_801B0540:
    cmplwi r27, 0x0
    bne lbl_801B03F8
    b lbl_801B0C4C
    rlwinm r28, r29, 0, 21, 21
    b lbl_801B069C
lbl_801B0554:
    cmpwi r28, 0x0
    beq lbl_801B0698
    lwz r3, 0x64(r27)
    cmplwi r3, 0x0
    beq lbl_801B0698
    cmplwi r31, 0xb
    bgt lbl_801B0698
    lis r4, jumptable_80219930@ha
    slwi r0, r31, 2
    addi r4, r4, jumptable_80219930@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    mr r12, r30
    mtctr r12
    bctrl
    b lbl_801B0698
    mr r12, r30
    lfs f1, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0698
    mr r12, r30
    lwz r4, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0698
    mr r12, r30
    lwz r4, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0698
    mr r12, r30
    mr r4, r27
    mtctr r12
    bctrl
    b lbl_801B0698
    mr r12, r30
    mr r4, r27
    li r5, 0xb
    mtctr r12
    bctrl
    b lbl_801B0698
    mr r12, r30
    mr r4, r27
    lfs f1, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0698
    mr r12, r30
    mr r4, r27
    lwz r5, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0698
    mr r12, r30
    mr r4, r27
    lwz r5, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0698
    mr r12, r30
    mr r4, r27
    lfs f1, 0x68(r1)
    li r5, 0xb
    mtctr r12
    bctrl
    b lbl_801B0698
    mr r12, r30
    mr r4, r27
    lwz r6, 0x68(r1)
    li r5, 0xb
    mtctr r12
    bctrl
    b lbl_801B0698
    mr r12, r30
    mr r4, r27
    lwz r6, 0x68(r1)
    li r5, 0xb
    mtctr r12
    bctrl
lbl_801B0698:
    lwz r27, 0x8(r27)
lbl_801B069C:
    cmplwi r27, 0x0
    bne lbl_801B0554
    b lbl_801B0C4C
    mr r3, r27
    mr r4, r29
    mr r5, r30
    mr r6, r31
    addi r7, r1, 0x68
    bl LObjForeachAnim
    b lbl_801B0C4C
    mr r3, r27
    mr r4, r29
    mr r5, r30
    mr r6, r31
    addi r7, r1, 0x68
    bl CObjForeachAnim
    b lbl_801B0C4C
    rlwinm r28, r29, 0, 22, 22
    b lbl_801B0830
lbl_801B06E8:
    cmpwi r28, 0x0
    beq lbl_801B082C
    lwz r3, 0x18(r27)
    cmplwi r3, 0x0
    beq lbl_801B082C
    cmplwi r31, 0xb
    bgt lbl_801B082C
    lis r4, jumptable_80219900@ha
    slwi r0, r31, 2
    addi r4, r4, jumptable_80219900@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    mr r12, r30
    mtctr r12
    bctrl
    b lbl_801B082C
    mr r12, r30
    lfs f1, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B082C
    mr r12, r30
    lwz r4, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B082C
    mr r12, r30
    lwz r4, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B082C
    mr r12, r30
    mr r4, r27
    mtctr r12
    bctrl
    b lbl_801B082C
    mr r12, r30
    mr r4, r27
    li r5, 0xa
    mtctr r12
    bctrl
    b lbl_801B082C
    mr r12, r30
    mr r4, r27
    lfs f1, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B082C
    mr r12, r30
    mr r4, r27
    lwz r5, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B082C
    mr r12, r30
    mr r4, r27
    lwz r5, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B082C
    mr r12, r30
    mr r4, r27
    lfs f1, 0x68(r1)
    li r5, 0xa
    mtctr r12
    bctrl
    b lbl_801B082C
    mr r12, r30
    mr r4, r27
    lwz r6, 0x68(r1)
    li r5, 0xa
    mtctr r12
    bctrl
    b lbl_801B082C
    mr r12, r30
    mr r4, r27
    lwz r6, 0x68(r1)
    li r5, 0xa
    mtctr r12
    bctrl
lbl_801B082C:
    lwz r27, 0x0(r27)
lbl_801B0830:
    cmplwi r27, 0x0
    bne lbl_801B06E8
    b lbl_801B0C4C
    cmplwi r27, 0x0
    beq lbl_801B0C4C
    rlwinm. r0, r29, 0, 20, 20
    beq lbl_801B0988
    lwz r3, 0x18(r27)
    cmplwi r3, 0x0
    beq lbl_801B0988
    cmplwi r31, 0xb
    bgt lbl_801B0988
    lis r4, jumptable_802198D0@ha
    slwi r0, r31, 2
    addi r4, r4, jumptable_802198D0@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    mr r12, r30
    mtctr r12
    bctrl
    b lbl_801B0988
    mr r12, r30
    lfs f1, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0988
    mr r12, r30
    lwz r4, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0988
    mr r12, r30
    lwz r4, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0988
    mr r12, r30
    mr r4, r27
    mtctr r12
    bctrl
    b lbl_801B0988
    mr r12, r30
    mr r4, r27
    li r5, 0xc
    mtctr r12
    bctrl
    b lbl_801B0988
    mr r12, r30
    mr r4, r27
    lfs f1, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0988
    mr r12, r30
    mr r4, r27
    lwz r5, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0988
    mr r12, r30
    mr r4, r27
    lwz r5, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0988
    mr r12, r30
    mr r4, r27
    lfs f1, 0x68(r1)
    li r5, 0xc
    mtctr r12
    bctrl
    b lbl_801B0988
    mr r12, r30
    mr r4, r27
    lwz r6, 0x68(r1)
    li r5, 0xc
    mtctr r12
    bctrl
    b lbl_801B0988
    mr r12, r30
    mr r4, r27
    lwz r6, 0x68(r1)
    li r5, 0xc
    mtctr r12
    bctrl
lbl_801B0988:
    lwz r27, 0x1c(r27)
    rlwinm r28, r29, 0, 22, 22
    b lbl_801B0ADC
lbl_801B0994:
    cmpwi r28, 0x0
    beq lbl_801B0AD8
    lwz r3, 0x18(r27)
    cmplwi r3, 0x0
    beq lbl_801B0AD8
    cmplwi r31, 0xb
    bgt lbl_801B0AD8
    lis r4, jumptable_802198A0@ha
    slwi r0, r31, 2
    addi r4, r4, jumptable_802198A0@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    mr r12, r30
    mtctr r12
    bctrl
    b lbl_801B0AD8
    mr r12, r30
    lfs f1, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0AD8
    mr r12, r30
    lwz r4, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0AD8
    mr r12, r30
    lwz r4, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0AD8
    mr r12, r30
    mr r4, r27
    mtctr r12
    bctrl
    b lbl_801B0AD8
    mr r12, r30
    mr r4, r27
    li r5, 0xa
    mtctr r12
    bctrl
    b lbl_801B0AD8
    mr r12, r30
    mr r4, r27
    lfs f1, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0AD8
    mr r12, r30
    mr r4, r27
    lwz r5, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0AD8
    mr r12, r30
    mr r4, r27
    lwz r5, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0AD8
    mr r12, r30
    mr r4, r27
    lfs f1, 0x68(r1)
    li r5, 0xa
    mtctr r12
    bctrl
    b lbl_801B0AD8
    mr r12, r30
    mr r4, r27
    lwz r6, 0x68(r1)
    li r5, 0xa
    mtctr r12
    bctrl
    b lbl_801B0AD8
    mr r12, r30
    mr r4, r27
    lwz r6, 0x68(r1)
    li r5, 0xa
    mtctr r12
    bctrl
lbl_801B0AD8:
    lwz r27, 0x0(r27)
lbl_801B0ADC:
    cmplwi r27, 0x0
    bne lbl_801B0994
    b lbl_801B0C4C
    rlwinm. r0, r29, 0, 27, 27
    beq lbl_801B0C4C
    cmplwi r27, 0x0
    beq lbl_801B0C4C
    lwz r3, 0x1c(r27)
    cmplwi r3, 0x0
    beq lbl_801B0C4C
    cmplwi r31, 0xb
    bgt lbl_801B0C4C
    lis r4, jumptable_80219870@ha
    slwi r0, r31, 2
    addi r4, r4, jumptable_80219870@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    mr r12, r30
    mtctr r12
    bctrl
    b lbl_801B0C4C
    mr r12, r30
    lfs f1, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0C4C
    mr r12, r30
    lwz r4, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0C4C
    mr r12, r30
    lwz r4, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0C4C
    mr r12, r30
    mr r4, r27
    mtctr r12
    bctrl
    b lbl_801B0C4C
    mr r12, r30
    mr r4, r27
    li r5, 0x5
    mtctr r12
    bctrl
    b lbl_801B0C4C
    mr r12, r30
    mr r4, r27
    lfs f1, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0C4C
    mr r12, r30
    mr r4, r27
    lwz r5, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0C4C
    mr r12, r30
    mr r4, r27
    lwz r5, 0x68(r1)
    mtctr r12
    bctrl
    b lbl_801B0C4C
    mr r12, r30
    mr r4, r27
    lfs f1, 0x68(r1)
    li r5, 0x5
    mtctr r12
    bctrl
    b lbl_801B0C4C
    mr r12, r30
    mr r4, r27
    lwz r6, 0x68(r1)
    li r5, 0x5
    mtctr r12
    bctrl
    b lbl_801B0C4C
    mr r12, r30
    mr r4, r27
    lwz r6, 0x68(r1)
    li r5, 0x5
    mtctr r12
    bctrl
    b lbl_801B0C4C
lbl_801B0C38:
    lis r4, lbl_80219854@ha
    la r3, lbl_80276C80(r13)
    addi r5, r4, lbl_80219854@l
    li r4, 0x35e
    bl HSD_Panic
lbl_801B0C4C:
    addi r11, r1, 0x90
    bl _restgpr_27
    lwz r0, 0x94(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void HSD_AObjSetRewindFrame() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    stfs f1, 0x8(r3)
    blr
}

asm void HSD_AObjSetEndFrame() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    stfs f1, 0xc(r3)
    blr
}

#else
/* RKO (30/09/26 22:44) — T5.45: C del port del AObj: callbacks de fin, petición e intérprete de animación (bucle con
 * fmod, parada al llegar al fin), carga desde descriptor (FObj + JObj por ID con referencia), borrado, reserva y
 * liberación, fotogramas de rebobinado y fin. Sin portar: el recorrido por tipo (CObj/LObj/DObj/JObjForeachAnim,
 * HSD_ForeachAnim, con va_list). (T5.54: ya portado, al final.) */
#include "sysdolphin/aobj.h"
#include "sysdolphin/jobj.h"
#include "sysdolphin/objalloc.h"
#include "sysdolphin/fobj.h"
#include "guest/ppcfp.h"
#include <string.h>

extern HSD_ObjAllocData lbl_8024B0D0;      /* reserva de AObj */
extern gu32 lbl_80277940;                  /* lista de callbacks (HSD_AObjCallBack) */
extern gu32 lbl_80277944;                  /* AObj que siguen animando en este paso */
extern gu32 lbl_80277948;                  /* AObj que han terminado */
extern gf32 lbl_8027BF30;                  /* 0.0 */
extern gf32 lbl_8027BF34;                  /* 1.0 */
extern char lbl_80276C80[], lbl_80276C88[]; /* "aobj.c", "aobj" */
extern char lbl_80219500[], lbl_8021950C[]; /* "jobj.h", condición de la referencia */
void __assert(char* file, int line, char* cond);
f64 msl_fmod(f64 x, f64 y);   /* RKO (22/10/26 11:06) — T5.73: la libm de MSL (port/src/os/msl_math.c), no la del host */
/* FObj (fobj2.c, sysdolphin/fobj.h): el update pasa como HSD_ObjUpdateFunc con la dirección de consola dentro */
#define AOBJ_UPD(u) ((HSD_ObjUpdateFunc)GP_RAW(void, (u)))
#define AOBJ_FOBJ(a) DP(HSD_FObj, (a)->fobj)

void HSD_AObjInvokeCallBacks(void) {
    HSD_AObjCallBack* cb;

    if (lbl_80277948.v == 0 || lbl_80277944.v != 0) return;
    for (cb = DP(HSD_AObjCallBack, lbl_80277940.v); cb != NULL; cb = DP(HSD_AObjCallBack, cb->next)) {
        GFNCALL(void (*)(void), cb->func)();
    }
}

void HSD_AObjReqAnim(HSD_AObj* aobj, f32 frame) {
    if (aobj == NULL) return;
    aobj->curr_frame = frame;
    aobj->flags = (aobj->flags & ~AOBJ_NO_ANIM) | AOBJ_FIRST_PLAY;
    HSD_FObjReqAnimAll(AOBJ_FOBJ(aobj), frame);
}

void HSD_AObjInterpretAnim(void* p, void* obj, gmem_u32 update) {
    HSD_AObj* aobj = (HSD_AObj*)p;
    f32 rate;

    if (aobj == NULL || (aobj->flags & AOBJ_NO_ANIM)) return;
    if (aobj->flags & AOBJ_FIRST_PLAY) {
        aobj->flags &= ~AOBJ_FIRST_PLAY;
        rate = lbl_8027BF30.v;
    } else {
        rate = aobj->framerate;
        aobj->curr_frame = aobj->curr_frame + rate;
    }
    if ((aobj->flags & AOBJ_LOOP) && aobj->end_frame <= aobj->curr_frame) {
        f32 end = aobj->end_frame;

        if (aobj->rewind_frame < end) {
            HSD_FObjStopAnimAll(AOBJ_FOBJ(aobj), obj, AOBJ_UPD(update), rate);
            aobj->curr_frame = PPC_FRSP((f64)aobj->rewind_frame +
                                        msl_fmod((f32)(aobj->curr_frame - aobj->rewind_frame),
                                             (f32)(aobj->end_frame - aobj->rewind_frame)));
            HSD_FObjReqAnimAll(AOBJ_FOBJ(aobj), aobj->curr_frame);
        } else {
            aobj->curr_frame = end;
        }
        aobj->flags |= AOBJ_REWINDED;
        rate = lbl_8027BF30.v;
    } else {
        aobj->flags &= ~AOBJ_REWINDED;
    }
    HSD_FObjInterpretAnimAll(AOBJ_FOBJ(aobj), obj, AOBJ_UPD((aobj->flags & AOBJ_NO_UPDATE) ? 0 : update), rate);
    if (!(aobj->flags & AOBJ_LOOP) && aobj->end_frame <= aobj->curr_frame) {
        HSD_FObjStopAnimAll(AOBJ_FOBJ(aobj), obj, AOBJ_UPD(update), aobj->framerate);
        aobj->flags |= AOBJ_NO_ANIM;
    }
    if (aobj->flags & AOBJ_NO_ANIM) {
        lbl_80277948.v++;
    } else {
        lbl_80277944.v++;
    }
}

HSD_AObj* HSD_AObjLoadDesc(HSD_AObjDesc* desc) {
    HSD_AObj* aobj;
    HSD_FObj* fobj;

    if (desc == NULL) return NULL;
    aobj = HSD_AObjAlloc();
    if (aobj != NULL) aobj->flags |= desc->flags & (AOBJ_NO_UPDATE | AOBJ_LOOP);
    HSD_AObjSetRewindFrame(aobj, lbl_8027BF30.v);
    HSD_AObjSetEndFrame(aobj, desc->end_frame);
    fobj = HSD_FObjLoadDesc(DP(HSD_FObjDesc, desc->fobjdesc));
    if (aobj != NULL) {
        if (aobj->fobj != 0) HSD_FObjRemoveAll(AOBJ_FOBJ(aobj));
        DP_SET(aobj->fobj, fobj);
    }
    if (desc->obj_id != 0) {
        HSD_JObj* jobj = (HSD_JObj*)HSD_IDGetDataFromTable(NULL, desc->obj_id, NULL);

        if (jobj != NULL) {
            /* HSD_JObjRef en línea */
            jobj->object.ref_count = (u16)(jobj->object.ref_count + 1);
            if (jobj->object.ref_count == HSD_OBJ_NOREF) __assert(lbl_80219500, 0x5D, lbl_8021950C);
        } else {
            /* sin entrada en la tabla: el ID es la dirección del descriptor */
            jobj = HSD_JObjLoadJoint(DP(HSD_Joint, desc->obj_id));
        }
        if (aobj != NULL) {
            if (aobj->hsd_obj != 0) HSD_JObjUnref(DP(HSD_JObj, aobj->hsd_obj));
            DP_SET(aobj->hsd_obj, jobj);
        }
    }
    return aobj;
}

void HSD_AObjRemove(void* p) {
    HSD_AObj* aobj = (HSD_AObj*)p;

    if (aobj == NULL) return;
    if (aobj->fobj != 0) HSD_FObjRemoveAll(AOBJ_FOBJ(aobj));
    aobj->fobj = 0;
    if (aobj->hsd_obj != 0) HSD_JObjUnref(DP(HSD_JObj, aobj->hsd_obj));
    aobj->hsd_obj = 0;
    HSD_AObjFree(aobj);
}

HSD_AObj* HSD_AObjAlloc(void) {
    HSD_AObj* aobj = (HSD_AObj*)HSD_ObjAlloc(&lbl_8024B0D0);

    if (aobj == NULL) __assert(lbl_80276C80, 0x1E9, lbl_80276C88);
    memset(aobj, 0, sizeof(HSD_AObj));
    aobj->flags = AOBJ_NO_ANIM;
    aobj->framerate = lbl_8027BF34.v;
    return aobj;
}

void HSD_AObjFree(HSD_AObj* aobj) {
    if (aobj == NULL) return;
    HSD_ObjFree(&lbl_8024B0D0, (void*)aobj);
}

/* RKO (08/10/26 14:04) — T5.54: recorrido de las animaciones por tipo de objeto (CObj/LObj/DObj/JObjForeachAnim y
 * HSD_ForeachAnim), desde el asm. Por cada objeto con su bit de anim_mask y un AObj, el callback func (dirección de
 * consola) recibe, según cb_type (0-11; con otro valor no se llama):
 *     0 (aobj)            1 (aobj, f32)            2/3 (aobj, palabra)
 *     4 (aobj, obj)       5 (aobj, obj, f32)       6/7 (aobj, obj, palabra)
 *     8 (aobj, obj, tipo) 9 (aobj, obj, tipo, f32) 10/11 (aobj, obj, tipo, palabra)
 * El argumento lo lee HSD_ForeachAnim de su va_list (double → f32 en 1/5/9; palabra en 2/3/6/7/10/11) y los recorridos
 * por tipo lo reciben por puntero (4 B big-endian). La palabra pasa como void* (en el port, los llamadores dan punteros
 * de consola: el u32 es la dirección, por el mapeo en identidad). Máscara y tipo de objeto (el «tipo» del callback):
 * 0x2 CObj (+0x84) 2, 0x4 DObj (+0x10) 3, 0x10 tipo 5 (+0x1C) 5, 0x20 JObj (+0x7C) 6, 0x40 LObj (+0x48) 7, 0x80 MObj
 * (+0x14) 8, 0x100 PObj (+0x18) 9, 0x200 RObj (+0x18) 0xA, 0x400 TObj (+0x64) 0xB, 0x800 WObj (+0x18) 0xC. Listas:
 * JObj hijos +0x10 / hermano +0x8 (sin hijos con JOBJ_INSTANCE; DObj si (flags & 0x4020) == 0), DObj +0x4, PObj +0x4,
 * TObj +0x8, RObj +0x0, LObj +0xC; DObj → MObj +0x8, PObj +0xC; MObj → TObj +0x8; JObj → RObj +0x80; WObj → RObj +0x1C;
 * CObj → WObj ojo +0x24 e interés +0x28; LObj → WObj posición +0x18 e interés +0x1C. La máscara se mira antes de leer
 * el AObj (como el asm). */
#include <stdarg.h>
extern char lbl_80276C8C[];                 /* "obj" */
extern char lbl_80219834[], lbl_80219854[]; /* "unexpected argument format.\n", "unexpected type of object.\n" */
void HSD_Panic(char* file, int line, char* msg);
void CObjForeachAnim(void* cobj, u32 mask, void* func, u32 cb_type, void* arg);
void LObjForeachAnim(void* lobj, u32 mask, void* func, u32 cb_type, void* arg);
void DObjForeachAnim(void* dobj, u32 mask, void* func, u32 cb_type, void* arg);
void JObjForeachAnim(void* jobj, u32 mask, void* func, u32 cb_type, void* arg);
void HSD_ForeachAnim(void* obj, u32 type, u32 mask, void* func, u32 cb_type, ...);

#define FA_W(p, o) (((gu32*)((u8*)(p) + (o)))->v)
typedef void (*FaCb0)(void* aobj);
typedef void (*FaCbF)(void* aobj, f32 v);
typedef void (*FaCbW)(void* aobj, void* v);
typedef void (*FaCbO)(void* aobj, void* obj);
typedef void (*FaCbOF)(void* aobj, void* obj, f32 v);
typedef void (*FaCbOW)(void* aobj, void* obj, void* v);
typedef void (*FaCbOT)(void* aobj, void* obj, u32 type);
typedef void (*FaCbOTF)(void* aobj, void* obj, u32 type, f32 v);
typedef void (*FaCbOTW)(void* aobj, void* obj, u32 type, void* v);

/* una llamada al callback con el AObj aobj (palabra de consola, no NULL) del objeto obj de tipo type */
static void fa_call(void* func, u32 cb_type, u32 aobj, void* obj, u32 type, void* arg) {
    void* a = DP(void, aobj);
    u32 fn = GA_RAW(func);

    switch (cb_type) {
    case 0: GFNCALL(FaCb0, fn)(a); break;
    case 1: GFNCALL(FaCbF, fn)(a, ((gf32*)arg)->v); break;
    case 2:
    case 3: GFNCALL(FaCbW, fn)(a, GP_RAW(void, ((gu32*)arg)->v)); break;
    case 4: GFNCALL(FaCbO, fn)(a, obj); break;
    case 5: GFNCALL(FaCbOF, fn)(a, obj, ((gf32*)arg)->v); break;
    case 6:
    case 7: GFNCALL(FaCbOW, fn)(a, obj, GP_RAW(void, ((gu32*)arg)->v)); break;
    case 8: GFNCALL(FaCbOT, fn)(a, obj, type); break;
    case 9: GFNCALL(FaCbOTF, fn)(a, obj, type, ((gf32*)arg)->v); break;
    case 10:
    case 11: GFNCALL(FaCbOTW, fn)(a, obj, type, GP_RAW(void, ((gu32*)arg)->v)); break;
    default: break;
    }
}

/* el AObj de +off de obj, si el bit de la máscara está y lo hay */
#define FA_ONE(obj, bit, off, type)                                                     \
    do {                                                                                \
        if ((mask & (bit)) && FA_W(obj, off) != 0)                                      \
            fa_call(func, cb_type, FA_W(obj, off), (obj), (type), arg);                 \
    } while (0)

/* WObj (no NULL): el suyo (0x800) y su lista de RObj (0x200) */
static void fa_wobj(u8* w, u32 mask, void* func, u32 cb_type, void* arg) {
    u8* r;

    FA_ONE(w, 0x800, 0x18, 0xC);
    for (r = DP(u8, FA_W(w, 0x1C)); r != NULL; r = DP(u8, FA_W(r, 0x0))) FA_ONE(r, 0x200, 0x18, 0xA);
}

/* MObj (no NULL): el suyo (0x80) y su lista de TObj (0x400) */
static void fa_mobj(u8* m, u32 mask, void* func, u32 cb_type, void* arg) {
    u8* t;

    FA_ONE(m, 0x80, 0x14, 0x8);
    for (t = DP(u8, FA_W(m, 0x8)); t != NULL; t = DP(u8, FA_W(t, 0x8))) FA_ONE(t, 0x400, 0x64, 0xB);
}

void CObjForeachAnim(void* cobj, u32 mask, void* func, u32 cb_type, void* arg) {
    u8* c = (u8*)cobj;
    u8* w;

    if (c == NULL) return;
    FA_ONE(c, 0x2, 0x84, 0x2);
    if ((w = DP(u8, FA_W(c, 0x24))) != NULL) fa_wobj(w, mask, func, cb_type, arg);
    if ((w = DP(u8, FA_W(c, 0x28))) != NULL) fa_wobj(w, mask, func, cb_type, arg);
}

void LObjForeachAnim(void* lobj, u32 mask, void* func, u32 cb_type, void* arg) {
    u8* l;
    u8* w;

    for (l = (u8*)lobj; l != NULL; l = DP(u8, FA_W(l, 0xC))) {
        FA_ONE(l, 0x40, 0x48, 0x7);
        if ((w = DP(u8, FA_W(l, 0x18))) != NULL) fa_wobj(w, mask, func, cb_type, arg);
        if ((w = DP(u8, FA_W(l, 0x1C))) != NULL) fa_wobj(w, mask, func, cb_type, arg);
    }
}

void DObjForeachAnim(void* dobj, u32 mask, void* func, u32 cb_type, void* arg) {
    u8* d;
    u8* m;
    u8* p;

    for (d = (u8*)dobj; d != NULL; d = DP(u8, FA_W(d, 0x4))) {
        FA_ONE(d, 0x4, 0x10, 0x3);
        if ((m = DP(u8, FA_W(d, 0x8))) != NULL) fa_mobj(m, mask, func, cb_type, arg);
        for (p = DP(u8, FA_W(d, 0xC)); p != NULL; p = DP(u8, FA_W(p, 0x4))) FA_ONE(p, 0x100, 0x18, 0x9);
    }
}

/* JObj y su árbol: el suyo (0x20), sus DObj, sus RObj y, sin JOBJ_INSTANCE, los hijos (las flags se releen) */
void JObjForeachAnim(void* jobj, u32 mask, void* func, u32 cb_type, void* arg) {
    u8* j = (u8*)jobj;
    u8* r;
    u8* c;

    if (j == NULL) __assert(lbl_80276C80, 0x2CB, lbl_80276C8C);
    FA_ONE(j, 0x20, 0x7C, 0x6);
    if ((FA_W(j, 0x14) & 0x4020) == 0) DObjForeachAnim(DP(void, FA_W(j, 0x18)), mask, func, cb_type, arg);
    for (r = DP(u8, FA_W(j, 0x80)); r != NULL; r = DP(u8, FA_W(r, 0x0))) FA_ONE(r, 0x200, 0x18, 0xA);
    if (FA_W(j, 0x14) & JOBJ_INSTANCE) return;
    for (c = DP(u8, FA_W(j, 0x10)); c != NULL; c = DP(u8, FA_W(c, 0x8))) JObjForeachAnim(c, mask, func, cb_type, arg);
}

/* obj NULL: nada. Un cb_type de más de 11 o un tipo que no es 2, 3 ni 5-12 llaman a HSD_Panic y siguen (como el asm;
 * con cb_type malo el argumento queda sin leer, pero tampoco se usa). Tipos de lista sueltos: 8 MObj, 9 PObj, 10 RObj,
 * 11 TObj, 12 WObj; el 5 solo mira su +0x1C. */
void HSD_ForeachAnim(void* obj, u32 type, u32 mask, void* func, u32 cb_type, ...) {
    u8* o = (u8*)obj;
    u8* p;
    gu32 a;   /* el argumento (f32 o palabra), big-endian como el 0x68(r1) del asm */
    void* arg = (void*)&a;
    va_list ap;

    if (o == NULL) return;
    va_start(ap, cb_type);
    switch (cb_type) {
    case 1:
    case 5:
    case 9: ((gf32*)arg)->v = PPC_FRSP(va_arg(ap, double)); break;
    case 2:
    case 3:
    case 6:
    case 7:
    case 10:
    case 11: a.v = va_arg(ap, u32); break;
    case 0:
    case 4:
    case 8: break;
    default: HSD_Panic(lbl_80276C80, 0x33A, lbl_80219834); break;
    }
    va_end(ap);
    switch (type) {
    case 2: CObjForeachAnim(o, mask, func, cb_type, arg); break;
    case 3: DObjForeachAnim(o, mask, func, cb_type, arg); break;
    case 5: FA_ONE(o, 0x10, 0x1C, 0x5); break;
    case 6: JObjForeachAnim(o, mask, func, cb_type, arg); break;
    case 7: LObjForeachAnim(o, mask, func, cb_type, arg); break;
    case 8: fa_mobj(o, mask, func, cb_type, arg); break;
    case 9:
        for (p = o; p != NULL; p = DP(u8, FA_W(p, 0x4))) FA_ONE(p, 0x100, 0x18, 0x9);
        break;
    case 10:
        for (p = o; p != NULL; p = DP(u8, FA_W(p, 0x0))) FA_ONE(p, 0x200, 0x18, 0xA);
        break;
    case 11:
        for (p = o; p != NULL; p = DP(u8, FA_W(p, 0x8))) FA_ONE(p, 0x400, 0x64, 0xB);
        break;
    case 12: fa_wobj(o, mask, func, cb_type, arg); break;
    default: HSD_Panic(lbl_80276C80, 0x35E, lbl_80219854); break;
    }
}

void HSD_AObjSetRewindFrame(HSD_AObj* aobj, f32 frame) {
    if (aobj == NULL) return;
    aobj->rewind_frame = frame;
}

void HSD_AObjSetEndFrame(HSD_AObj* aobj, f32 frame) {
    if (aobj == NULL) return;
    aobj->end_frame = frame;
}
#endif
