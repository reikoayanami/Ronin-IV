/* RKO (03/10/26 18:09) — T5.52: sysdolphin/particle/psinterpret.c (G4NJDA; TU del mapa sin fuente hasta ahora, dtk enlazaba su asm extraído; sin parches de SCON4; decomp propio desde el asm de GNT4): intérprete por frame de los programas de partícula (psInterpretParticles, psInterpretParticle0 y auxiliares, 17 funciones). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_JObjAlloc();
void HSD_JObjSetMtxDirtySub();
void HSD_JObjSetupMatrixSub();
void HSD_JObjUnref();
void HSD_MtxGetRotation();
void HSD_MtxGetScale();
void HSD_MtxSRT();
void HSD_Randf();
void __assert();
void _psListDelete();
void _psListGetFirst();
void _restgpr_26();
void _restgpr_27();
void _savegpr_26();
void _savegpr_27();
void atan2();
void cos();
void cosf();
extern u8 jumptable_80218600[];
extern u8 lbl_80218800[];
extern u8 lbl_8021880C[];
extern u8 lbl_80218834[];
extern u8 lbl_8024A670[];
extern u8 lbl_8024A870[];
extern u8 lbl_8024AC70[];
extern u8 lbl_80276BA0[7];
extern u8 lbl_80276BA8[5];
extern u8 lbl_80276BB0[7];
extern u8 lbl_80277810[4];
extern u8 lbl_80277820[8];
extern const gf64 lbl_8027BD98;
extern const gf32 lbl_8027BDA0;
extern const gf32 lbl_8027BDA4;
extern const gf32 lbl_8027BDA8;
extern const gf64 lbl_8027BDB0;
extern const gf64 lbl_8027BDB8;
extern const gf64 lbl_8027BDC0;
extern const gf64 lbl_8027BDC8;
extern const gf32 lbl_8027BDD0;
extern const gf32 lbl_8027BDD4;
extern const gf32 lbl_8027BDD8;
extern const gf32 lbl_8027BDDC;
extern const gf32 lbl_8027BDE0;
extern const gf32 lbl_8027BDE4;
extern const gf64 lbl_8027BDE8;
extern const gf64 lbl_8027BDF0;
extern const gf64 lbl_8027BDF8;
void psAttachGeneratorAppSRT();
void psAttachParticleAppSRT();
void psChangeGeneratorAppSRT();
void psChangeParticleAppSRT();
void psCreateGeneratorID();
void psDeletePntJObjwithParticle();
void psGenerateParticleID0();
void psRemoveParticleAppSRT();
void psSetPointJObj();
void sin();
void sinf();
void sqrt();
void tanf();
void genPosUpdate();
void getFloat();
void getTime();
void modifyDirGenBase();
void modifyDir();
void setVelToJObj();
void applyForceJObj();
void psInterpretParticle0();
void HSD_JObjAddTz();
void HSD_JObjAddTy();
void HSD_JObjAddTx();
void fn_8019F930();
void U8ClampAdd();
void HSD_MTXSRT();
void setJObj();
void _psListGetNext();
void psInterpretParticles();

asm void genPosUpdate() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    stw r30, 0x8(r1)
    beq lbl_8019BF80
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 20, 20
    bne lbl_8019BF80
    lhz r0, 0x16(r31)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_8019BF80
    lwz r30, 0x10(r31)
    cmplwi r30, 0x0
    beq lbl_8019BF80
    beq lbl_8019BEAC
    bne lbl_8019BE80
    la r3, lbl_80276BA0(r13)
    li r4, 0x25d
    la r5, lbl_80276BA8(r13)
    bl __assert
lbl_8019BE80:
    lwz r4, 0x14(r30)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_8019BE9C
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_8019BE9C
    li r3, 0x1
lbl_8019BE9C:
    cmpwi r3, 0x0
    beq lbl_8019BEAC
    mr r3, r30
    bl HSD_JObjSetupMatrixSub
lbl_8019BEAC:
    lhz r0, 0x16(r31)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_8019BEDC
    lwz r3, 0x10(r31)
    lfs f0, 0x50(r3)
    stfs f0, 0x24(r31)
    lwz r3, 0x10(r31)
    lfs f0, 0x60(r3)
    stfs f0, 0x28(r31)
    lwz r3, 0x10(r31)
    lfs f0, 0x70(r3)
    stfs f0, 0x2c(r31)
lbl_8019BEDC:
    lhz r0, 0x16(r31)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_8019BF2C
    lwz r4, 0x54(r31)
    cmplwi r4, 0x0
    beq lbl_8019BF2C
    lwz r0, 0x4(r4)
    cmplw r0, r31
    bne lbl_8019BF2C
    lwz r3, 0x10(r31)
    lfs f0, 0x50(r3)
    stfs f0, 0x8(r4)
    lwz r4, 0x10(r31)
    lwz r3, 0x54(r31)
    lfs f0, 0x60(r4)
    stfs f0, 0xc(r3)
    lwz r4, 0x10(r31)
    lwz r3, 0x54(r31)
    lfs f0, 0x70(r4)
    stfs f0, 0x10(r3)
lbl_8019BF2C:
    lhz r0, 0x16(r31)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_8019BF60
    lwz r4, 0x54(r31)
    cmplwi r4, 0x0
    beq lbl_8019BF60
    lwz r0, 0x4(r4)
    cmplw r0, r31
    bne lbl_8019BF60
    lwz r3, 0x10(r31)
    addi r4, r4, 0x24
    addi r3, r3, 0x44
    bl HSD_MtxGetScale
lbl_8019BF60:
    lhz r0, 0x16(r31)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_8019BF80
    lwz r3, 0x10(r31)
    lwz r4, 0x54(r31)
    addi r3, r3, 0x44
    addi r4, r4, 0x14
    bl HSD_MtxGetRotation
lbl_8019BF80:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void getFloat() {
    nofralloc
    lbz r0, 0x0(r3)
    la r5, lbl_80277820(r13)
    addi r6, r3, 0x4
    stb r0, lbl_80277820(r13)
    lbz r0, 0x1(r3)
    stb r0, 0x1(r5)
    lbz r0, 0x2(r3)
    stb r0, 0x2(r5)
    lbz r0, 0x3(r3)
    mr r3, r6
    stb r0, 0x3(r5)
    lfs f0, lbl_80277820(r13)
    stfs f0, 0x0(r4)
    blr
}

asm void getTime() {
    nofralloc
    lbz r0, 0x0(r3)
    addi r3, r3, 0x1
    sth r0, 0x0(r4)
    lhz r5, 0x0(r4)
    rlwinm. r0, r5, 0, 24, 24
    beqlr
    lbz r0, 0x0(r3)
    rlwinm r5, r5, 8, 17, 23
    addi r3, r3, 0x1
    add r0, r5, r0
    sth r0, 0x0(r4)
    blr
}

asm void modifyDirGenBase() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stfd f31, 0x90(r1)
    psq_st f31, 0x98(r1), 0, 0
    stfd f30, 0x80(r1)
    psq_st f30, 0x88(r1), 0, 0
    stfd f29, 0x70(r1)
    psq_st f29, 0x78(r1), 0, 0
    stfd f28, 0x60(r1)
    psq_st f28, 0x68(r1), 0, 0
    stfd f27, 0x50(r1)
    psq_st f27, 0x58(r1), 0, 0
    stfd f26, 0x40(r1)
    psq_st f26, 0x48(r1), 0, 0
    stfd f25, 0x30(r1)
    psq_st f25, 0x38(r1), 0, 0
    stfd f24, 0x20(r1)
    psq_st f24, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    mr r31, r3
    lfd f0, lbl_8027BD98(r2)
    lwz r3, 0x8c(r3)
    fmr f26, f1
    lfs f1, 0x38(r3)
    lfs f5, 0x30(r3)
    fadds f28, f1, f4
    lfs f1, 0x34(r3)
    fadds f25, f5, f2
    fadds f27, f1, f3
    fabs f1, f28
    fcmpo cr0, f1, f0
    bge lbl_8019C0A4
    lfs f0, lbl_8027BDA0(r2)
    fcmpo cr0, f27, f0
    cror eq, gt, eq
    bne lbl_8019C09C
    lfs f24, lbl_8027BDA4(r2)
    b lbl_8019C0B8
lbl_8019C09C:
    lfs f24, lbl_8027BDA8(r2)
    b lbl_8019C0B8
lbl_8019C0A4:
    fmr f1, f27
    fmr f2, f28
    bl atan2
    frsp f0, f1
    fmr f24, f0
lbl_8019C0B8:
    fmr f1, f24
    bl sin
    frsp f30, f1
    fmr f1, f24
    bl cos
    frsp f29, f1
    lfd f0, lbl_8027BD98(r2)
    fmuls f1, f28, f29
    fmadds f2, f27, f30, f1
    fabs f1, f2
    fcmpo cr0, f1, f0
    bge lbl_8019C108
    lfs f0, lbl_8027BDA0(r2)
    fcmpo cr0, f25, f0
    cror eq, gt, eq
    bne lbl_8019C100
    lfs f24, lbl_8027BDA4(r2)
    b lbl_8019C118
lbl_8019C100:
    lfs f24, lbl_8027BDA8(r2)
    b lbl_8019C118
lbl_8019C108:
    fmr f1, f25
    bl atan2
    frsp f0, f1
    fmr f24, f0
lbl_8019C118:
    fmr f1, f24
    bl sin
    frsp f28, f1
    fmr f1, f24
    bl cos
    lfs f2, 0x2c(r31)
    frsp f27, f1
    lfs f0, 0x30(r31)
    fmuls f2, f2, f2
    lfs f3, 0x34(r31)
    fmuls f1, f0, f0
    lfs f0, lbl_8027BDA0(r2)
    fmuls f3, f3, f3
    fadds f1, f2, f1
    fadds f31, f3, f1
    fcmpo cr0, f31, f0
    ble lbl_8019C1A8
    frsqrte f1, f31
    lfd f3, lbl_8027BDB0(r2)
    lfd f2, lbl_8027BDB8(r2)
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f31, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f31, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f31, f0, f2
    fmul f0, f1, f0
    fmul f0, f31, f0
    frsp f0, f0
    stfs f0, 0x8(r1)
    lfs f31, 0x8(r1)
lbl_8019C1A8:
    bl HSD_Randf
    lfd f2, lbl_8027BDC8(r2)
    lfd f0, lbl_8027BDC0(r2)
    fmul f2, f2, f1
    fmr f1, f26
    fmul f25, f0, f2
    frsp f25, f25
    bl sin
    frsp f0, f1
    fmr f1, f25
    fmuls f24, f31, f0
    bl cos
    frsp f0, f1
    fmr f1, f25
    fmuls f25, f24, f0
    bl sin
    frsp f0, f1
    fmr f1, f26
    fmuls f26, f24, f0
    bl cos
    frsp f0, f1
    fneg f1, f25
    fmuls f2, f26, f29
    fmuls f6, f31, f0
    fmuls f3, f1, f30
    fmuls f1, f1, f29
    fmuls f5, f6, f28
    fmuls f0, f26, f30
    fmuls f4, f6, f30
    fmadds f3, f28, f3, f2
    fmadds f5, f25, f27, f5
    fmuls f2, f6, f29
    fmsubs f0, f28, f1, f0
    fmadds f1, f27, f4, f3
    stfs f5, 0x2c(r31)
    fmadds f0, f27, f2, f0
    stfs f1, 0x30(r31)
    stfs f0, 0x34(r31)
    psq_l f31, 0x98(r1), 0, 0
    lfd f31, 0x90(r1)
    psq_l f30, 0x88(r1), 0, 0
    lfd f30, 0x80(r1)
    psq_l f29, 0x78(r1), 0, 0
    lfd f29, 0x70(r1)
    psq_l f28, 0x68(r1), 0, 0
    lfd f28, 0x60(r1)
    psq_l f27, 0x58(r1), 0, 0
    lfd f27, 0x50(r1)
    psq_l f26, 0x48(r1), 0, 0
    lfd f26, 0x40(r1)
    psq_l f25, 0x38(r1), 0, 0
    lfd f25, 0x30(r1)
    psq_l f24, 0x28(r1), 0, 0
    lfd f24, 0x20(r1)
    lwz r0, 0xa4(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void modifyDir() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stfd f31, 0x90(r1)
    psq_st f31, 0x98(r1), 0, 0
    stfd f30, 0x80(r1)
    psq_st f30, 0x88(r1), 0, 0
    stfd f29, 0x70(r1)
    psq_st f29, 0x78(r1), 0, 0
    stfd f28, 0x60(r1)
    psq_st f28, 0x68(r1), 0, 0
    stfd f27, 0x50(r1)
    psq_st f27, 0x58(r1), 0, 0
    stfd f26, 0x40(r1)
    psq_st f26, 0x48(r1), 0, 0
    stfd f25, 0x30(r1)
    psq_st f25, 0x38(r1), 0, 0
    stfd f24, 0x20(r1)
    psq_st f24, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    mr r31, r3
    lfd f0, lbl_8027BD98(r2)
    lfs f26, 0x34(r3)
    fmr f25, f1
    lfs f27, 0x2c(r3)
    fabs f1, f26
    lfs f28, 0x30(r3)
    fcmpo cr0, f1, f0
    bge lbl_8019C328
    lfs f0, lbl_8027BDA0(r2)
    fcmpo cr0, f28, f0
    cror eq, gt, eq
    bne lbl_8019C320
    lfs f24, lbl_8027BDA4(r2)
    b lbl_8019C33C
lbl_8019C320:
    lfs f24, lbl_8027BDA8(r2)
    b lbl_8019C33C
lbl_8019C328:
    fmr f1, f28
    fmr f2, f26
    bl atan2
    frsp f0, f1
    fmr f24, f0
lbl_8019C33C:
    fmr f1, f24
    bl sin
    frsp f31, f1
    fmr f1, f24
    bl cos
    frsp f30, f1
    lfd f0, lbl_8027BD98(r2)
    fmuls f1, f26, f30
    fmadds f2, f28, f31, f1
    fabs f1, f2
    fcmpo cr0, f1, f0
    bge lbl_8019C38C
    lfs f0, lbl_8027BDA0(r2)
    fcmpo cr0, f27, f0
    cror eq, gt, eq
    bne lbl_8019C384
    lfs f24, lbl_8027BDA4(r2)
    b lbl_8019C39C
lbl_8019C384:
    lfs f24, lbl_8027BDA8(r2)
    b lbl_8019C39C
lbl_8019C38C:
    fmr f1, f27
    bl atan2
    frsp f0, f1
    fmr f24, f0
lbl_8019C39C:
    fmr f1, f24
    bl sin
    frsp f29, f1
    fmr f1, f24
    bl cos
    fmuls f2, f28, f28
    lfs f0, lbl_8027BDA0(r2)
    frsp f28, f1
    fmadds f1, f27, f27, f2
    fmadds f27, f26, f26, f1
    fcmpo cr0, f27, f0
    ble lbl_8019C418
    frsqrte f1, f27
    lfd f3, lbl_8027BDB0(r2)
    lfd f2, lbl_8027BDB8(r2)
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f27, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f27, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f27, f0, f2
    fmul f0, f1, f0
    fmul f0, f27, f0
    frsp f0, f0
    stfs f0, 0x8(r1)
    lfs f27, 0x8(r1)
lbl_8019C418:
    bl HSD_Randf
    lfd f2, lbl_8027BDC8(r2)
    lfd f0, lbl_8027BDC0(r2)
    fmul f2, f2, f1
    fmr f1, f25
    fmul f26, f0, f2
    frsp f26, f26
    bl sin
    frsp f0, f1
    fmr f1, f26
    fmuls f24, f27, f0
    bl cos
    frsp f0, f1
    fmr f1, f26
    fmuls f26, f24, f0
    bl sin
    frsp f0, f1
    fmr f1, f25
    fmuls f25, f24, f0
    bl cos
    frsp f0, f1
    fneg f1, f26
    fmuls f2, f25, f30
    fmuls f6, f27, f0
    fmuls f3, f1, f31
    fmuls f1, f1, f30
    fmuls f5, f6, f29
    fmuls f0, f25, f31
    fmuls f4, f6, f31
    fmadds f3, f29, f3, f2
    fmadds f5, f26, f28, f5
    fmuls f2, f6, f30
    fmsubs f0, f29, f1, f0
    fmadds f1, f28, f4, f3
    stfs f5, 0x2c(r31)
    fmadds f0, f28, f2, f0
    stfs f1, 0x30(r31)
    stfs f0, 0x34(r31)
    psq_l f31, 0x98(r1), 0, 0
    lfd f31, 0x90(r1)
    psq_l f30, 0x88(r1), 0, 0
    lfd f30, 0x80(r1)
    psq_l f29, 0x78(r1), 0, 0
    lfd f29, 0x70(r1)
    psq_l f28, 0x68(r1), 0, 0
    lfd f28, 0x60(r1)
    psq_l f27, 0x58(r1), 0, 0
    lfd f27, 0x50(r1)
    psq_l f26, 0x48(r1), 0, 0
    lfd f26, 0x40(r1)
    psq_l f25, 0x38(r1), 0, 0
    lfd f25, 0x30(r1)
    psq_l f24, 0x28(r1), 0, 0
    lfd f24, 0x20(r1)
    lwz r0, 0xa4(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void setVelToJObj() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr. r31, r4
    stw r30, 0x18(r1)
    mr r30, r3
    beq lbl_8019C694
    beq lbl_8019C568
    bne lbl_8019C53C
    la r3, lbl_80276BA0(r13)
    li r4, 0x25d
    la r5, lbl_80276BA8(r13)
    bl __assert
lbl_8019C53C:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_8019C558
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_8019C558
    li r3, 0x1
lbl_8019C558:
    cmpwi r3, 0x0
    beq lbl_8019C568
    mr r3, r31
    bl HSD_JObjSetupMatrixSub
lbl_8019C568:
    lfs f1, 0x2c(r30)
    lfs f0, 0x30(r30)
    fmuls f1, f1, f1
    lfs f2, 0x34(r30)
    fmuls f0, f0, f0
    lfs f4, 0x50(r31)
    lfs f3, 0x40(r30)
    fmuls f2, f2, f2
    fadds f0, f1, f0
    lfs f7, 0x60(r31)
    lfs f6, 0x44(r30)
    fsubs f1, f4, f3
    lfs f5, 0x70(r31)
    lfs f3, 0x48(r30)
    fadds f0, f2, f0
    lfs f4, lbl_8027BDA0(r2)
    fsubs f2, f7, f6
    fsubs f3, f5, f3
    fcmpo cr0, f0, f4
    ble lbl_8019C604
    frsqrte f5, f0
    lfd f7, lbl_8027BDB0(r2)
    lfd f6, lbl_8027BDB8(r2)
    fmul f4, f5, f5
    fmul f5, f7, f5
    fnmsub f4, f0, f4, f6
    fmul f5, f5, f4
    fmul f4, f5, f5
    fmul f5, f7, f5
    fnmsub f4, f0, f4, f6
    fmul f5, f5, f4
    fmul f4, f5, f5
    fmul f5, f7, f5
    fnmsub f4, f0, f4, f6
    fmul f4, f5, f4
    fmul f0, f0, f4
    frsp f0, f0
    stfs f0, 0xc(r1)
    lfs f0, 0xc(r1)
lbl_8019C604:
    fmuls f5, f2, f2
    lfs f4, lbl_8027BDA0(r2)
    fmadds f5, f1, f1, f5
    fmadds f8, f3, f3, f5
    fcmpu cr0, f4, f8
    beq lbl_8019C694
    fcmpo cr0, f8, f4
    ble lbl_8019C674
    frsqrte f5, f8
    lfd f7, lbl_8027BDB0(r2)
    lfd f6, lbl_8027BDB8(r2)
    fmul f4, f5, f5
    fmul f5, f7, f5
    fnmsub f4, f8, f4, f6
    fmul f5, f5, f4
    fmul f4, f5, f5
    fmul f5, f7, f5
    fnmsub f4, f8, f4, f6
    fmul f5, f5, f4
    fmul f4, f5, f5
    fmul f5, f7, f5
    fnmsub f4, f8, f4, f6
    fmul f4, f5, f4
    fmul f4, f8, f4
    frsp f4, f4
    stfs f4, 0x8(r1)
    lfs f4, 0x8(r1)
    b lbl_8019C678
lbl_8019C674:
    fmr f4, f8
lbl_8019C678:
    fdivs f0, f0, f4
    fmuls f4, f1, f0
    fmuls f1, f2, f0
    fmuls f0, f3, f0
    stfs f4, 0x2c(r30)
    stfs f1, 0x30(r30)
    stfs f0, 0x34(r30)
lbl_8019C694:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void applyForceJObj() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stfd f30, 0x10(r1)
    psq_st f30, 0x18(r1), 0, 0
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr. r31, r4
    fmr f30, f1
    fmr f31, f2
    mr r30, r3
    beq lbl_8019C6F0
    lfs f0, lbl_8027BDA0(r2)
    fcmpo cr0, f31, f0
    bge lbl_8019C6F8
lbl_8019C6F0:
    li r3, 0x0
    b lbl_8019C7C8
lbl_8019C6F8:
    cmplwi r31, 0x0
    beq lbl_8019C740
    bne lbl_8019C714
    la r3, lbl_80276BA0(r13)
    li r4, 0x25d
    la r5, lbl_80276BA8(r13)
    bl __assert
lbl_8019C714:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_8019C730
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_8019C730
    li r3, 0x1
lbl_8019C730:
    cmpwi r3, 0x0
    beq lbl_8019C740
    mr r3, r31
    bl HSD_JObjSetupMatrixSub
lbl_8019C740:
    lfs f2, 0x60(r31)
    fmuls f0, f31, f31
    lfs f1, 0x44(r30)
    lfs f4, 0x50(r31)
    fsubs f5, f2, f1
    lfs f1, 0x40(r30)
    lfs f3, 0x70(r31)
    fsubs f4, f4, f1
    lfs f2, 0x48(r30)
    fmuls f1, f5, f5
    fsubs f2, f3, f2
    fmadds f1, f4, f4, f1
    fmadds f1, f2, f2, f1
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_8019C788
    li r3, 0x1
    b lbl_8019C7C8
lbl_8019C788:
    lfs f0, lbl_8027BDA0(r2)
    fcmpu cr0, f0, f1
    bne lbl_8019C79C
    li r3, 0x0
    b lbl_8019C7C8
lbl_8019C79C:
    fdivs f1, f30, f1
    lfs f0, 0x2c(r30)
    li r3, 0x0
    fmadds f0, f1, f4, f0
    stfs f0, 0x2c(r30)
    lfs f0, 0x30(r30)
    fmadds f0, f1, f5, f0
    stfs f0, 0x30(r30)
    lfs f0, 0x34(r30)
    fmadds f0, f1, f2, f0
    stfs f0, 0x34(r30)
lbl_8019C7C8:
    psq_l f31, 0x28(r1), 0, 0
    lfd f31, 0x20(r1)
    psq_l f30, 0x18(r1), 0, 0
    lfd f30, 0x10(r1)
    lwz r31, 0xc(r1)
    lwz r0, 0x34(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void psInterpretParticle0() {
    nofralloc
    stwu r1, -0xc0(r1)
    mflr r0
    stw r0, 0xc4(r1)
    stfd f31, 0xb0(r1)
    psq_st f31, 0xb8(r1), 0, 0
    stfd f30, 0xa0(r1)
    psq_st f30, 0xa8(r1), 0, 0
    stfd f29, 0x90(r1)
    psq_st f29, 0x98(r1), 0, 0
    stfd f28, 0x80(r1)
    psq_st f28, 0x88(r1), 0, 0
    stfd f27, 0x70(r1)
    psq_st f27, 0x78(r1), 0, 0
    stfd f26, 0x60(r1)
    psq_st f26, 0x68(r1), 0, 0
    addi r11, r1, 0x60
    bl _savegpr_26
    lwz r0, 0x4(r3)
    mr r31, r3
    mr r28, r4
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_8019C850
    bl _psListGetNext
    b lbl_8019F6D8
lbl_8019C850:
    lhz r3, 0xc(r31)
    cmplwi r3, 0x0
    beq lbl_8019C898
    lis r0, 0x4330
    stw r3, 0x1c(r1)
    lfs f3, 0x4c(r31)
    stw r0, 0x18(r1)
    lfs f2, 0x60(r31)
    lfd f1, lbl_8027BDE8(r2)
    lfd f0, 0x18(r1)
    fsubs f2, f2, f3
    fsubs f0, f0, f1
    fdivs f0, f2, f0
    fadds f0, f3, f0
    stfs f0, 0x4c(r31)
    lhz r3, 0xc(r31)
    subi r0, r3, 0x1
    sth r0, 0xc(r31)
lbl_8019C898:
    lhz r0, 0xe(r31)
    cmplwi r0, 0x0
    beq lbl_8019C8E4
    lhz r3, 0x6c(r31)
    subi r0, r3, 0x1
    sth r0, 0x6c(r31)
    lhz r0, 0x6c(r31)
    cmplwi r0, 0x0
    bne lbl_8019C8E4
    li r0, 0x0
    sth r0, 0xe(r31)
    lbz r0, 0x70(r31)
    stb r0, 0x12(r31)
    lbz r0, 0x71(r31)
    stb r0, 0x13(r31)
    lbz r0, 0x72(r31)
    stb r0, 0x14(r31)
    lbz r0, 0x73(r31)
    stb r0, 0x15(r31)
lbl_8019C8E4:
    lhz r0, 0x10(r31)
    cmplwi r0, 0x0
    beq lbl_8019C930
    lhz r3, 0x6e(r31)
    subi r0, r3, 0x1
    sth r0, 0x6e(r31)
    lhz r0, 0x6e(r31)
    cmplwi r0, 0x0
    bne lbl_8019C930
    li r0, 0x0
    sth r0, 0x10(r31)
    lbz r0, 0x74(r31)
    stb r0, 0x16(r31)
    lbz r0, 0x75(r31)
    stb r0, 0x17(r31)
    lbz r0, 0x76(r31)
    stb r0, 0x18(r31)
    lbz r0, 0x77(r31)
    stb r0, 0x19(r31)
lbl_8019C930:
    lhz r0, 0x5a(r31)
    cmplwi r0, 0x0
    beq lbl_8019C96C
    lhz r3, 0x78(r31)
    subi r0, r3, 0x1
    sth r0, 0x78(r31)
    lhz r0, 0x78(r31)
    cmplwi r0, 0x0
    bne lbl_8019C96C
    li r0, 0x0
    sth r0, 0x5a(r31)
    lbz r0, 0x84(r31)
    stb r0, 0x80(r31)
    lbz r0, 0x85(r31)
    stb r0, 0x81(r31)
lbl_8019C96C:
    lhz r0, 0x5c(r31)
    cmplwi r0, 0x0
    beq lbl_8019C9A8
    lhz r3, 0x7a(r31)
    subi r0, r3, 0x1
    sth r0, 0x7a(r31)
    lhz r0, 0x7a(r31)
    cmplwi r0, 0x0
    bne lbl_8019C9A8
    li r0, 0x0
    sth r0, 0x5c(r31)
    lbz r0, 0x86(r31)
    stb r0, 0x82(r31)
    lbz r0, 0x87(r31)
    stb r0, 0x83(r31)
lbl_8019C9A8:
    lhz r0, 0x54(r31)
    cmplwi r0, 0x0
    beq lbl_8019C9E4
    lhz r3, 0x7c(r31)
    subi r0, r3, 0x1
    sth r0, 0x7c(r31)
    lhz r0, 0x7c(r31)
    cmplwi r0, 0x0
    bne lbl_8019C9E4
    li r0, 0x0
    sth r0, 0x54(r31)
    lbz r0, 0x7e(r31)
    stb r0, 0x57(r31)
    lbz r0, 0x7f(r31)
    stb r0, 0x58(r31)
lbl_8019C9E4:
    lhz r3, 0x5e(r31)
    cmplwi r3, 0x0
    beq lbl_8019CA9C
    lfs f0, 0x68(r31)
    lfs f2, lbl_8027BDA0(r2)
    fcmpu cr0, f0, f2
    beq lbl_8019CA60
    lfs f1, 0x50(r31)
    lfs f0, 0x64(r31)
    fadds f0, f1, f0
    stfs f0, 0x50(r31)
    lfs f1, 0x64(r31)
    fcmpo cr0, f1, f2
    cror eq, gt, eq
    bne lbl_8019CA30
    lfs f0, 0x68(r31)
    fadds f0, f1, f0
    stfs f0, 0x64(r31)
    b lbl_8019CA3C
lbl_8019CA30:
    lfs f0, 0x68(r31)
    fsubs f0, f1, f0
    stfs f0, 0x64(r31)
lbl_8019CA3C:
    lhz r3, 0x5e(r31)
    subi r3, r3, 0x1
    clrlwi. r0, r3, 16
    sth r3, 0x5e(r31)
    bne lbl_8019CA9C
    lfs f0, lbl_8027BDA0(r2)
    stfs f0, 0x68(r31)
    stfs f0, 0x64(r31)
    b lbl_8019CA9C
lbl_8019CA60:
    lis r0, 0x4330
    stw r3, 0x1c(r1)
    lfs f3, 0x50(r31)
    stw r0, 0x18(r1)
    lfs f2, 0x64(r31)
    lfd f1, lbl_8027BDE8(r2)
    lfd f0, 0x18(r1)
    fsubs f2, f2, f3
    fsubs f0, f0, f1
    fdivs f0, f2, f0
    fadds f0, f3, f0
    stfs f0, 0x50(r31)
    lhz r3, 0x5e(r31)
    subi r0, r3, 0x1
    sth r0, 0x5e(r31)
lbl_8019CA9C:
    lhz r3, 0x1a(r31)
    cmplwi r3, 0x0
    beq lbl_8019F3C0
    subi r3, r3, 0x1
    clrlwi. r0, r3, 16
    sth r3, 0x1a(r31)
    bne lbl_8019F3C0
    lwz r3, 0x20(r31)
    lhz r0, 0x24(r31)
    add r30, r3, r0
lbl_8019CAC4:
    lbz r26, 0x0(r30)
    addi r30, r30, 0x1
    cmplwi r26, 0x80
    bge lbl_8019CB78
    rlwinm. r0, r26, 0, 26, 26
    clrlwi r3, r26, 27
    mr r29, r3
    beq lbl_8019CAF8
    lbz r0, 0x0(r30)
    rlwinm r3, r3, 8, 8, 23
    addi r30, r30, 0x1
    add r0, r3, r0
    clrlwi r29, r0, 16
lbl_8019CAF8:
    rlwinm r0, r26, 0, 24, 25
    cmpwi r0, 0x40
    beq lbl_8019CB14
    bge lbl_8019F3A8
    cmpwi r0, 0x0
    beq lbl_8019F3A8
    b lbl_8019F3A8
lbl_8019CB14:
    lbz r0, 0x0(r30)
    lis r3, lbl_8024A870@ha
    addi r3, r3, lbl_8024A870@l
    addi r30, r30, 0x1
    stb r0, 0xa(r31)
    lbz r4, 0x8(r31)
    lbz r0, 0x9(r31)
    slwi r4, r4, 2
    lwzx r3, r3, r4
    slwi r0, r0, 2
    lwzx r4, r3, r0
    cmplwi r4, 0x0
    beq lbl_8019F3A8
    addic. r0, r4, 0x18
    beq lbl_8019F3A8
    lbz r0, 0xa(r31)
    slwi r3, r0, 2
    addi r0, r3, 0x18
    lwzx r0, r4, r0
    cmplwi r0, 0x0
    beq lbl_8019F3A8
    lwz r0, 0x4(r31)
    ori r0, r0, 0x400
    stw r0, 0x4(r31)
    b lbl_8019F3A8
lbl_8019CB78:
    rlwinm r0, r26, 0, 24, 28
    li r29, 0x0
    cmplwi r0, 0x98
    ble lbl_8019CBA0
    rlwinm r0, r26, 0, 24, 27
    cmplwi r0, 0xc0
    beq lbl_8019CBA0
    cmplwi r0, 0xd0
    beq lbl_8019CBA0
    mr r0, r26
lbl_8019CBA0:
    clrlwi r3, r0, 24
    subi r0, r3, 0x80
    cmplwi r0, 0x7f
    bgt lbl_8019F3A8
    lis r3, jumptable_80218600@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80218600@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    clrlwi. r0, r26, 31
    beq lbl_8019CBE0
    mr r3, r30
    addi r4, r31, 0x40
    bl getFloat
    mr r30, r3
lbl_8019CBE0:
    rlwinm. r0, r26, 0, 30, 30
    beq lbl_8019CBF8
    mr r3, r30
    addi r4, r31, 0x44
    bl getFloat
    mr r30, r3
lbl_8019CBF8:
    rlwinm. r0, r26, 0, 29, 29
    beq lbl_8019F3A8
    mr r3, r30
    addi r4, r31, 0x48
    bl getFloat
    mr r30, r3
    b lbl_8019F3A8
    clrlwi. r0, r26, 31
    beq lbl_8019CC3C
    mr r3, r30
    addi r4, r1, 0x14
    bl getFloat
    lfs f1, 0x40(r31)
    mr r30, r3
    lfs f0, 0x14(r1)
    fadds f0, f1, f0
    stfs f0, 0x40(r31)
lbl_8019CC3C:
    rlwinm. r0, r26, 0, 30, 30
    beq lbl_8019CC64
    mr r3, r30
    addi r4, r1, 0x14
    bl getFloat
    lfs f1, 0x44(r31)
    mr r30, r3
    lfs f0, 0x14(r1)
    fadds f0, f1, f0
    stfs f0, 0x44(r31)
lbl_8019CC64:
    rlwinm. r0, r26, 0, 29, 29
    beq lbl_8019F3A8
    mr r3, r30
    addi r4, r1, 0x14
    bl getFloat
    lfs f1, 0x48(r31)
    mr r30, r3
    lfs f0, 0x14(r1)
    fadds f0, f1, f0
    stfs f0, 0x48(r31)
    b lbl_8019F3A8
    clrlwi. r0, r26, 31
    beq lbl_8019CCA8
    mr r3, r30
    addi r4, r31, 0x2c
    bl getFloat
    mr r30, r3
lbl_8019CCA8:
    rlwinm. r0, r26, 0, 30, 30
    beq lbl_8019CCC0
    mr r3, r30
    addi r4, r31, 0x30
    bl getFloat
    mr r30, r3
lbl_8019CCC0:
    rlwinm. r0, r26, 0, 29, 29
    beq lbl_8019F3A8
    mr r3, r30
    addi r4, r31, 0x34
    bl getFloat
    mr r30, r3
    b lbl_8019F3A8
    clrlwi. r0, r26, 31
    beq lbl_8019CD04
    mr r3, r30
    addi r4, r1, 0x14
    bl getFloat
    lfs f1, 0x2c(r31)
    mr r30, r3
    lfs f0, 0x14(r1)
    fadds f0, f1, f0
    stfs f0, 0x2c(r31)
lbl_8019CD04:
    rlwinm. r0, r26, 0, 30, 30
    beq lbl_8019CD2C
    mr r3, r30
    addi r4, r1, 0x14
    bl getFloat
    lfs f1, 0x30(r31)
    mr r30, r3
    lfs f0, 0x14(r1)
    fadds f0, f1, f0
    stfs f0, 0x30(r31)
lbl_8019CD2C:
    rlwinm. r0, r26, 0, 29, 29
    beq lbl_8019F3A8
    mr r3, r30
    addi r4, r1, 0x14
    bl getFloat
    lfs f1, 0x34(r31)
    mr r30, r3
    lfs f0, 0x14(r1)
    fadds f0, f1, f0
    stfs f0, 0x34(r31)
    b lbl_8019F3A8
    mr r3, r30
    addi r4, r31, 0xc
    bl getTime
    addi r4, r31, 0x60
    bl getFloat
    lhz r0, 0xc(r31)
    mr r30, r3
    cmplwi r0, 0x0
    bne lbl_8019F3A8
    lfs f0, 0x60(r31)
    stfs f0, 0x4c(r31)
    b lbl_8019F3A8
    lwz r0, 0x4(r31)
    rlwinm r0, r0, 0, 22, 20
    stw r0, 0x4(r31)
    b lbl_8019F3A8
    mr r3, r30
    addi r4, r31, 0x38
    bl getFloat
    lfs f1, lbl_8027BDA0(r2)
    mr r30, r3
    lfs f0, 0x38(r31)
    fcmpu cr0, f1, f0
    bne lbl_8019CDC8
    lwz r0, 0x4(r31)
    clrrwi r0, r0, 1
    stw r0, 0x4(r31)
    b lbl_8019F3A8
lbl_8019CDC8:
    lwz r0, 0x4(r31)
    ori r0, r0, 0x1
    stw r0, 0x4(r31)
    b lbl_8019F3A8
    mr r3, r30
    addi r4, r31, 0x3c
    bl getFloat
    lfs f1, lbl_8027BDD0(r2)
    mr r30, r3
    lfs f0, 0x3c(r31)
    fcmpu cr0, f1, f0
    bne lbl_8019CE08
    lwz r0, 0x4(r31)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x4(r31)
    b lbl_8019F3A8
lbl_8019CE08:
    lwz r0, 0x4(r31)
    ori r0, r0, 0x2
    stw r0, 0x4(r31)
    b lbl_8019F3A8
    lbz r4, 0x0(r30)
    mr r3, r31
    lbz r0, 0x1(r30)
    li r7, 0x0
    rlwinm r6, r4, 8, 16, 23
    lbz r4, 0x1d(r31)
    lbz r5, 0x8(r31)
    add r6, r6, r0
    addi r30, r30, 0x2
    bl psGenerateParticleID0
    mr. r26, r3
    beq lbl_8019F3A8
    lhz r0, 0x1e(r31)
    sth r0, 0x1e(r26)
    lwz r0, 0x8c(r31)
    stw r0, 0x8c(r26)
    lwz r4, 0x8c(r31)
    cmplwi r4, 0x0
    beq lbl_8019CE70
    lwz r3, 0x50(r4)
    addi r0, r3, 0x1
    stw r0, 0x50(r4)
lbl_8019CE70:
    lwz r3, 0x8c(r31)
    cmplwi r3, 0x0
    beq lbl_8019CE98
    lhz r0, 0x16(r3)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_8019CE98
    lwz r4, 0x90(r31)
    mr r3, r26
    bl psChangeParticleAppSRT
    b lbl_8019CEA4
lbl_8019CE98:
    lwz r4, 0x90(r31)
    mr r3, r26
    bl psAttachParticleAppSRT
lbl_8019CEA4:
    lfs f0, 0x40(r31)
    mr r3, r26
    mr r4, r31
    stfs f0, 0x40(r26)
    lfs f0, 0x44(r31)
    stfs f0, 0x44(r26)
    lfs f0, 0x48(r31)
    stfs f0, 0x48(r26)
    bl psInterpretParticle0
    b lbl_8019F3A8
    lbz r5, 0x8(r31)
    lis r3, lbl_8024A670@ha
    lbz r6, 0x0(r30)
    addi r3, r3, lbl_8024A670@l
    rlwinm r0, r5, 2, 22, 29
    lbz r4, 0x1(r30)
    lwzx r3, r3, r0
    rlwinm r6, r6, 8, 16, 23
    add r6, r6, r4
    addi r30, r30, 0x2
    cmplwi r3, 0x0
    beq lbl_8019CF04
    slwi r0, r6, 2
    lwzx r6, r3, r0
lbl_8019CF04:
    lbz r4, 0x1d(r31)
    mr r3, r31
    li r7, 0x0
    bl psGenerateParticleID0
    mr. r26, r3
    beq lbl_8019F3A8
    lhz r0, 0x1e(r31)
    sth r0, 0x1e(r26)
    lwz r0, 0x8c(r31)
    stw r0, 0x8c(r26)
    lwz r4, 0x8c(r31)
    cmplwi r4, 0x0
    beq lbl_8019CF44
    lwz r3, 0x50(r4)
    addi r0, r3, 0x1
    stw r0, 0x50(r4)
lbl_8019CF44:
    lwz r3, 0x8c(r31)
    cmplwi r3, 0x0
    beq lbl_8019CF6C
    lhz r0, 0x16(r3)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_8019CF6C
    lwz r4, 0x90(r31)
    mr r3, r26
    bl psChangeParticleAppSRT
    b lbl_8019CF78
lbl_8019CF6C:
    lwz r4, 0x90(r31)
    mr r3, r26
    bl psAttachParticleAppSRT
lbl_8019CF78:
    lfs f0, 0x40(r31)
    mr r3, r26
    mr r4, r31
    stfs f0, 0x40(r26)
    lfs f0, 0x44(r31)
    stfs f0, 0x44(r26)
    lfs f0, 0x48(r31)
    stfs f0, 0x48(r26)
    bl psInterpretParticle0
    b lbl_8019F3A8
    lbz r3, 0x0(r30)
    lbz r0, 0x1(r30)
    addi r30, r30, 0x2
    rlwinm r5, r3, 8, 16, 23
    lbz r3, 0x1d(r31)
    lbz r4, 0x8(r31)
    add r5, r5, r0
    bl psCreateGeneratorID
    mr. r26, r3
    beq lbl_8019F3A8
    lhz r0, 0x1e(r31)
    sth r0, 0x1c(r26)
    lwz r4, 0x8c(r31)
    cmplwi r4, 0x0
    beq lbl_8019CFE4
    lwz r4, 0x10(r4)
    bl setJObj
lbl_8019CFE4:
    lwz r4, 0x90(r31)
    cmplwi r4, 0x0
    beq lbl_8019D01C
    lwz r3, 0x8c(r31)
    cmplwi r3, 0x0
    beq lbl_8019D014
    lhz r0, 0x16(r3)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_8019D014
    mr r3, r26
    bl psChangeGeneratorAppSRT
    b lbl_8019D01C
lbl_8019D014:
    mr r3, r26
    bl psAttachGeneratorAppSRT
lbl_8019D01C:
    lwz r0, 0x90(r31)
    cmplwi r0, 0x0
    beq lbl_8019D078
    lwz r0, 0x54(r26)
    cmplwi r0, 0x0
    beq lbl_8019D0D8
    lfs f0, 0x40(r31)
    stfs f0, 0x24(r26)
    lfs f0, 0x44(r31)
    stfs f0, 0x28(r26)
    lfs f0, 0x48(r31)
    stfs f0, 0x2c(r26)
    lwz r5, 0x54(r26)
    lwz r4, 0x90(r31)
    cmplw r5, r4
    beq lbl_8019D0D8
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    stw r3, 0x8(r5)
    stw r0, 0xc(r5)
    lwz r0, 0x10(r4)
    stw r0, 0x10(r5)
    b lbl_8019D0D8
lbl_8019D078:
    lwz r3, 0x54(r26)
    cmplwi r3, 0x0
    beq lbl_8019D0C0
    lfs f0, 0x40(r31)
    stfs f0, 0x8(r3)
    lfs f0, 0x44(r31)
    lwz r3, 0x54(r26)
    stfs f0, 0xc(r3)
    lfs f0, 0x48(r31)
    lwz r3, 0x54(r26)
    stfs f0, 0x10(r3)
    lfs f0, 0x40(r31)
    stfs f0, 0x24(r26)
    lfs f0, 0x44(r31)
    stfs f0, 0x28(r26)
    lfs f0, 0x48(r31)
    stfs f0, 0x2c(r26)
    b lbl_8019D0D8
lbl_8019D0C0:
    lfs f0, 0x40(r31)
    stfs f0, 0x24(r26)
    lfs f0, 0x44(r31)
    stfs f0, 0x28(r26)
    lfs f0, 0x48(r31)
    stfs f0, 0x2c(r26)
lbl_8019D0D8:
    lwz r0, 0x54(r26)
    lwz r3, 0x90(r31)
    cmplw r0, r3
    beq lbl_8019F3A8
    cmplwi r3, 0x0
    bne lbl_8019D140
    cmplwi r0, 0x0
    beq lbl_8019F3A8
    mr r3, r26
    bl genPosUpdate
    lwz r3, 0x54(r26)
    lfs f1, 0x24(r26)
    lfs f0, 0x8(r3)
    fsubs f0, f1, f0
    stfs f0, 0x24(r26)
    lwz r3, 0x54(r26)
    lfs f1, 0x28(r26)
    lfs f0, 0xc(r3)
    fsubs f0, f1, f0
    stfs f0, 0x28(r26)
    lwz r3, 0x54(r26)
    lfs f1, 0x2c(r26)
    lfs f0, 0x10(r3)
    fsubs f0, f1, f0
    stfs f0, 0x2c(r26)
    b lbl_8019F3A8
lbl_8019D140:
    lwz r3, 0x4(r3)
    bl genPosUpdate
    lwz r0, 0x54(r26)
    cmplwi r0, 0x0
    beq lbl_8019D1C0
    mr r3, r26
    bl genPosUpdate
    lwz r4, 0x90(r31)
    lwz r3, 0x54(r26)
    lfs f1, 0x8(r4)
    lfs f0, 0x8(r3)
    lfs f2, 0x24(r26)
    fsubs f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0x24(r26)
    lwz r4, 0x90(r31)
    lwz r3, 0x54(r26)
    lfs f1, 0xc(r4)
    lfs f0, 0xc(r3)
    lfs f2, 0x28(r26)
    fsubs f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0x28(r26)
    lwz r4, 0x90(r31)
    lwz r3, 0x54(r26)
    lfs f1, 0x10(r4)
    lfs f0, 0x10(r3)
    lfs f2, 0x2c(r26)
    fsubs f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0x2c(r26)
    b lbl_8019F3A8
lbl_8019D1C0:
    lwz r3, 0x90(r31)
    lfs f1, 0x24(r26)
    lfs f0, 0x8(r3)
    fadds f0, f1, f0
    stfs f0, 0x24(r26)
    lwz r3, 0x90(r31)
    lfs f1, 0x28(r26)
    lfs f0, 0xc(r3)
    fadds f0, f1, f0
    stfs f0, 0x28(r26)
    lwz r3, 0x90(r31)
    lfs f1, 0x2c(r26)
    lfs f0, 0x10(r3)
    fadds f0, f1, f0
    stfs f0, 0x2c(r26)
    b lbl_8019F3A8
    lbz r3, 0x0(r30)
    lbz r0, 0x1(r30)
    rlwinm r5, r3, 8, 16, 23
    lbz r27, 0x2(r30)
    lbz r3, 0x1d(r31)
    add r5, r5, r0
    lbz r4, 0x8(r31)
    addi r30, r30, 0x3
    bl psCreateGeneratorID
    mr. r26, r3
    beq lbl_8019F3A8
    lhz r0, 0x1e(r31)
    sth r0, 0x1c(r26)
    lwz r4, 0x8c(r31)
    cmplwi r4, 0x0
    beq lbl_8019D248
    lwz r4, 0x10(r4)
    bl setJObj
lbl_8019D248:
    lwz r4, 0x90(r31)
    cmplwi r4, 0x0
    beq lbl_8019D280
    lwz r3, 0x8c(r31)
    cmplwi r3, 0x0
    beq lbl_8019D278
    lhz r0, 0x16(r3)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_8019D278
    mr r3, r26
    bl psChangeGeneratorAppSRT
    b lbl_8019D280
lbl_8019D278:
    mr r3, r26
    bl psAttachGeneratorAppSRT
lbl_8019D280:
    lwz r3, 0x4(r26)
    rlwinm r0, r27, 25, 4, 6
    rlwinm r3, r3, 0, 7, 3
    stw r3, 0x4(r26)
    lwz r3, 0x4(r26)
    or r0, r3, r0
    stw r0, 0x4(r26)
    lwz r0, 0x90(r31)
    cmplwi r0, 0x0
    beq lbl_8019D2F8
    lwz r0, 0x54(r26)
    cmplwi r0, 0x0
    beq lbl_8019D358
    lfs f0, 0x40(r31)
    stfs f0, 0x24(r26)
    lfs f0, 0x44(r31)
    stfs f0, 0x28(r26)
    lfs f0, 0x48(r31)
    stfs f0, 0x2c(r26)
    lwz r5, 0x54(r26)
    lwz r4, 0x90(r31)
    cmplw r5, r4
    beq lbl_8019D358
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    stw r3, 0x8(r5)
    stw r0, 0xc(r5)
    lwz r0, 0x10(r4)
    stw r0, 0x10(r5)
    b lbl_8019D358
lbl_8019D2F8:
    lwz r3, 0x54(r26)
    cmplwi r3, 0x0
    beq lbl_8019D340
    lfs f0, 0x40(r31)
    stfs f0, 0x8(r3)
    lfs f0, 0x44(r31)
    lwz r3, 0x54(r26)
    stfs f0, 0xc(r3)
    lfs f0, 0x48(r31)
    lwz r3, 0x54(r26)
    stfs f0, 0x10(r3)
    lfs f0, 0x40(r31)
    stfs f0, 0x24(r26)
    lfs f0, 0x44(r31)
    stfs f0, 0x28(r26)
    lfs f0, 0x48(r31)
    stfs f0, 0x2c(r26)
    b lbl_8019D358
lbl_8019D340:
    lfs f0, 0x40(r31)
    stfs f0, 0x24(r26)
    lfs f0, 0x44(r31)
    stfs f0, 0x28(r26)
    lfs f0, 0x48(r31)
    stfs f0, 0x2c(r26)
lbl_8019D358:
    lwz r0, 0x54(r26)
    lwz r3, 0x90(r31)
    cmplw r0, r3
    beq lbl_8019F3A8
    cmplwi r3, 0x0
    bne lbl_8019D3C0
    cmplwi r0, 0x0
    beq lbl_8019F3A8
    mr r3, r26
    bl genPosUpdate
    lwz r3, 0x54(r26)
    lfs f1, 0x24(r26)
    lfs f0, 0x8(r3)
    fsubs f0, f1, f0
    stfs f0, 0x24(r26)
    lwz r3, 0x54(r26)
    lfs f1, 0x28(r26)
    lfs f0, 0xc(r3)
    fsubs f0, f1, f0
    stfs f0, 0x28(r26)
    lwz r3, 0x54(r26)
    lfs f1, 0x2c(r26)
    lfs f0, 0x10(r3)
    fsubs f0, f1, f0
    stfs f0, 0x2c(r26)
    b lbl_8019F3A8
lbl_8019D3C0:
    lwz r3, 0x4(r3)
    bl genPosUpdate
    lwz r0, 0x54(r26)
    cmplwi r0, 0x0
    beq lbl_8019D440
    mr r3, r26
    bl genPosUpdate
    lwz r4, 0x90(r31)
    lwz r3, 0x54(r26)
    lfs f1, 0x8(r4)
    lfs f0, 0x8(r3)
    lfs f2, 0x24(r26)
    fsubs f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0x24(r26)
    lwz r4, 0x90(r31)
    lwz r3, 0x54(r26)
    lfs f1, 0xc(r4)
    lfs f0, 0xc(r3)
    lfs f2, 0x28(r26)
    fsubs f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0x28(r26)
    lwz r4, 0x90(r31)
    lwz r3, 0x54(r26)
    lfs f1, 0x10(r4)
    lfs f0, 0x10(r3)
    lfs f2, 0x2c(r26)
    fsubs f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0x2c(r26)
    b lbl_8019F3A8
lbl_8019D440:
    lwz r3, 0x90(r31)
    lfs f1, 0x24(r26)
    lfs f0, 0x8(r3)
    fadds f0, f1, f0
    stfs f0, 0x24(r26)
    lwz r3, 0x90(r31)
    lfs f1, 0x28(r26)
    lfs f0, 0xc(r3)
    fadds f0, f1, f0
    stfs f0, 0x28(r26)
    lwz r3, 0x90(r31)
    lfs f1, 0x2c(r26)
    lfs f0, 0x10(r3)
    fadds f0, f1, f0
    stfs f0, 0x2c(r26)
    b lbl_8019F3A8
    lbz r4, 0x8(r31)
    lis r3, lbl_8024A670@ha
    lbz r5, 0x0(r30)
    addi r3, r3, lbl_8024A670@l
    rlwinm r0, r4, 2, 22, 29
    lbz r6, 0x1(r30)
    lwzx r3, r3, r0
    rlwinm r5, r5, 8, 16, 23
    lbz r27, 0x2(r30)
    add r5, r5, r6
    cmplwi r3, 0x0
    addi r30, r30, 0x3
    beq lbl_8019D4BC
    slwi r0, r5, 2
    lwzx r5, r3, r0
lbl_8019D4BC:
    lbz r3, 0x1d(r31)
    bl psCreateGeneratorID
    mr. r26, r3
    beq lbl_8019F3A8
    lhz r0, 0x1e(r31)
    sth r0, 0x1c(r26)
    lwz r4, 0x8c(r31)
    cmplwi r4, 0x0
    beq lbl_8019D4E8
    lwz r4, 0x10(r4)
    bl setJObj
lbl_8019D4E8:
    lwz r4, 0x90(r31)
    cmplwi r4, 0x0
    beq lbl_8019D520
    lwz r3, 0x8c(r31)
    cmplwi r3, 0x0
    beq lbl_8019D518
    lhz r0, 0x16(r3)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_8019D518
    mr r3, r26
    bl psChangeGeneratorAppSRT
    b lbl_8019D520
lbl_8019D518:
    mr r3, r26
    bl psAttachGeneratorAppSRT
lbl_8019D520:
    lwz r3, 0x4(r26)
    rlwinm r0, r27, 25, 4, 6
    rlwinm r3, r3, 0, 7, 3
    stw r3, 0x4(r26)
    lwz r3, 0x4(r26)
    or r0, r3, r0
    stw r0, 0x4(r26)
    lwz r0, 0x90(r31)
    cmplwi r0, 0x0
    beq lbl_8019D598
    lwz r0, 0x54(r26)
    cmplwi r0, 0x0
    beq lbl_8019D5F8
    lfs f0, 0x40(r31)
    stfs f0, 0x24(r26)
    lfs f0, 0x44(r31)
    stfs f0, 0x28(r26)
    lfs f0, 0x48(r31)
    stfs f0, 0x2c(r26)
    lwz r5, 0x54(r26)
    lwz r4, 0x90(r31)
    cmplw r5, r4
    beq lbl_8019D5F8
    lwz r3, 0x8(r4)
    lwz r0, 0xc(r4)
    stw r3, 0x8(r5)
    stw r0, 0xc(r5)
    lwz r0, 0x10(r4)
    stw r0, 0x10(r5)
    b lbl_8019D5F8
lbl_8019D598:
    lwz r3, 0x54(r26)
    cmplwi r3, 0x0
    beq lbl_8019D5E0
    lfs f0, 0x40(r31)
    stfs f0, 0x8(r3)
    lfs f0, 0x44(r31)
    lwz r3, 0x54(r26)
    stfs f0, 0xc(r3)
    lfs f0, 0x48(r31)
    lwz r3, 0x54(r26)
    stfs f0, 0x10(r3)
    lfs f0, 0x40(r31)
    stfs f0, 0x24(r26)
    lfs f0, 0x44(r31)
    stfs f0, 0x28(r26)
    lfs f0, 0x48(r31)
    stfs f0, 0x2c(r26)
    b lbl_8019D5F8
lbl_8019D5E0:
    lfs f0, 0x40(r31)
    stfs f0, 0x24(r26)
    lfs f0, 0x44(r31)
    stfs f0, 0x28(r26)
    lfs f0, 0x48(r31)
    stfs f0, 0x2c(r26)
lbl_8019D5F8:
    lwz r0, 0x54(r26)
    lwz r3, 0x90(r31)
    cmplw r0, r3
    beq lbl_8019F3A8
    cmplwi r3, 0x0
    bne lbl_8019D660
    cmplwi r0, 0x0
    beq lbl_8019F3A8
    mr r3, r26
    bl genPosUpdate
    lwz r3, 0x54(r26)
    lfs f1, 0x24(r26)
    lfs f0, 0x8(r3)
    fsubs f0, f1, f0
    stfs f0, 0x24(r26)
    lwz r3, 0x54(r26)
    lfs f1, 0x28(r26)
    lfs f0, 0xc(r3)
    fsubs f0, f1, f0
    stfs f0, 0x28(r26)
    lwz r3, 0x54(r26)
    lfs f1, 0x2c(r26)
    lfs f0, 0x10(r3)
    fsubs f0, f1, f0
    stfs f0, 0x2c(r26)
    b lbl_8019F3A8
lbl_8019D660:
    lwz r3, 0x4(r3)
    bl genPosUpdate
    lwz r0, 0x54(r26)
    cmplwi r0, 0x0
    beq lbl_8019D6E0
    mr r3, r26
    bl genPosUpdate
    lwz r4, 0x90(r31)
    lwz r3, 0x54(r26)
    lfs f1, 0x8(r4)
    lfs f0, 0x8(r3)
    lfs f2, 0x24(r26)
    fsubs f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0x24(r26)
    lwz r4, 0x90(r31)
    lwz r3, 0x54(r26)
    lfs f1, 0xc(r4)
    lfs f0, 0xc(r3)
    lfs f2, 0x28(r26)
    fsubs f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0x28(r26)
    lwz r4, 0x90(r31)
    lwz r3, 0x54(r26)
    lfs f1, 0x10(r4)
    lfs f0, 0x10(r3)
    lfs f2, 0x2c(r26)
    fsubs f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0x2c(r26)
    b lbl_8019F3A8
lbl_8019D6E0:
    lwz r3, 0x90(r31)
    lfs f1, 0x24(r26)
    lfs f0, 0x8(r3)
    fadds f0, f1, f0
    stfs f0, 0x24(r26)
    lwz r3, 0x90(r31)
    lfs f1, 0x28(r26)
    lfs f0, 0xc(r3)
    fadds f0, f1, f0
    stfs f0, 0x28(r26)
    lwz r3, 0x90(r31)
    lfs f1, 0x2c(r26)
    lfs f0, 0x10(r3)
    fadds f0, f1, f0
    stfs f0, 0x2c(r26)
    b lbl_8019F3A8
    lbz r0, 0x0(r30)
    lbz r3, 0x2(r30)
    rlwinm r26, r0, 8, 16, 23
    lbz r4, 0x1(r30)
    lbz r0, 0x3(r30)
    rlwinm r27, r3, 8, 16, 23
    add r26, r26, r4
    addi r30, r30, 0x4
    add r27, r27, r0
    bl HSD_Randf
    xoris r3, r27, 0x8000
    lis r0, 0x4330
    stw r3, 0x1c(r1)
    lfd f2, lbl_8027BDF0(r2)
    stw r0, 0x18(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f2
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r0, 0x24(r1)
    add r0, r26, r0
    sth r0, 0x2a(r31)
    b lbl_8019F3A8
    lbz r26, 0x0(r30)
    addi r30, r30, 0x1
    bl HSD_Randf
    lfs f0, lbl_8027BDD4(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r0, 0x24(r1)
    cmpw r26, r0
    blt lbl_8019F3A8
    li r0, 0x1
    sth r0, 0x2a(r31)
    b lbl_8019F3B0
    mr r3, r30
    addi r4, r1, 0x14
    bl getFloat
    lfs f28, 0x14(r1)
    mr r26, r3
    bl HSD_Randf
    lfs f2, lbl_8027BDD8(r2)
    mr r3, r26
    lfs f0, 0x40(r31)
    addi r4, r1, 0x14
    fmuls f2, f2, f28
    fmsubs f1, f2, f1, f28
    fadds f0, f0, f1
    stfs f0, 0x40(r31)
    bl getFloat
    lfs f28, 0x14(r1)
    mr r26, r3
    bl HSD_Randf
    lfs f2, lbl_8027BDD8(r2)
    mr r3, r26
    lfs f0, 0x44(r31)
    addi r4, r1, 0x14
    fmuls f2, f2, f28
    fmsubs f1, f2, f1, f28
    fadds f0, f0, f1
    stfs f0, 0x44(r31)
    bl getFloat
    lfs f28, 0x14(r1)
    mr r30, r3
    bl HSD_Randf
    lfs f2, lbl_8027BDD8(r2)
    lfs f0, 0x48(r31)
    fmuls f2, f2, f28
    fmsubs f1, f2, f1, f28
    fadds f0, f0, f1
    stfs f0, 0x48(r31)
    b lbl_8019F3A8
    mr r3, r30
    addi r4, r1, 0x14
    bl getFloat
    lfs f1, 0x14(r1)
    mr r30, r3
    mr r3, r31
    bl modifyDir
    b lbl_8019F3A8
    mr r3, r30
    addi r4, r1, 0x10
    bl getFloat
    addi r4, r1, 0xc
    bl getFloat
    addi r4, r1, 0x8
    bl getFloat
    addi r4, r1, 0x14
    bl getFloat
    lwz r0, 0x8c(r31)
    mr r30, r3
    cmplwi r0, 0x0
    beq lbl_8019F3A8
    lfs f1, 0x14(r1)
    mr r3, r31
    lfs f2, 0x10(r1)
    lfs f3, 0xc(r1)
    lfs f4, 0x8(r1)
    bl modifyDirGenBase
    b lbl_8019F3A8
    lwz r5, 0x8c(r31)
    cmplwi r5, 0x0
    beq lbl_8019F3A8
    lwz r0, 0x54(r5)
    cmplwi r0, 0x0
    beq lbl_8019F3A8
    lhz r4, 0x16(r5)
    li r0, 0x0
    ori r3, r4, 0x2000
    rlwinm. r4, r4, 0, 18, 18
    sth r3, 0x16(r5)
    lwz r3, 0x8c(r31)
    lwz r3, 0x54(r3)
    stb r0, 0x72(r3)
    bne lbl_8019F3A8
    lwz r3, 0x8c(r31)
    bl genPosUpdate
    b lbl_8019F3A8
    lwz r3, 0x8c(r31)
    cmplwi r3, 0x0
    beq lbl_8019F3A8
    lwz r0, 0x54(r3)
    cmplwi r0, 0x0
    beq lbl_8019F3A8
    lhz r0, 0x16(r3)
    rlwinm. r4, r0, 0, 19, 19
    ori r0, r0, 0x1000
    sth r0, 0x16(r3)
    bne lbl_8019F3A8
    lwz r3, 0x8c(r31)
    bl genPosUpdate
    b lbl_8019F3A8
    lwz r0, 0x4(r31)
    oris r0, r0, 0x1000
    stw r0, 0x4(r31)
    b lbl_8019F3A8
    lbz r0, 0x0(r30)
    lbz r3, 0x2(r30)
    rlwinm r26, r0, 8, 16, 23
    lbz r4, 0x1(r30)
    lbz r0, 0x3(r30)
    rlwinm r27, r3, 8, 16, 23
    add r26, r26, r4
    addi r30, r30, 0x4
    add r27, r27, r0
    bl HSD_Randf
    xoris r3, r27, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lis r3, lbl_8024A670@ha
    lbz r5, 0x8(r31)
    addi r3, r3, lbl_8024A670@l
    stw r0, 0x20(r1)
    lfd f2, lbl_8027BDF0(r2)
    rlwinm r0, r5, 2, 22, 29
    lfd f0, 0x20(r1)
    lwzx r3, r3, r0
    fsubs f0, f0, f2
    cmplwi r3, 0x0
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r0, 0x1c(r1)
    add r26, r26, r0
    beq lbl_8019D9C4
    slwi r0, r26, 2
    lwzx r26, r3, r0
lbl_8019D9C4:
    lbz r4, 0x1d(r31)
    mr r3, r31
    mr r6, r26
    li r7, 0x0
    bl psGenerateParticleID0
    mr. r26, r3
    beq lbl_8019F3A8
    lfs f0, 0x40(r31)
    stfs f0, 0x40(r26)
    lfs f0, 0x44(r31)
    stfs f0, 0x44(r26)
    lfs f0, 0x48(r31)
    stfs f0, 0x48(r26)
    lhz r0, 0x1e(r31)
    sth r0, 0x1e(r26)
    lwz r0, 0x8c(r31)
    stw r0, 0x8c(r26)
    lwz r4, 0x8c(r31)
    cmplwi r4, 0x0
    beq lbl_8019DA20
    lwz r3, 0x50(r4)
    addi r0, r3, 0x1
    stw r0, 0x50(r4)
lbl_8019DA20:
    lwz r4, 0x90(r31)
    cmplwi r4, 0x0
    beq lbl_8019DA58
    lwz r3, 0x8c(r31)
    cmplwi r3, 0x0
    beq lbl_8019DA50
    lhz r0, 0x16(r3)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_8019DA50
    mr r3, r26
    bl psChangeParticleAppSRT
    b lbl_8019DA58
lbl_8019DA50:
    mr r3, r26
    bl psAttachParticleAppSRT
lbl_8019DA58:
    mr r3, r26
    mr r4, r31
    bl psInterpretParticle0
    b lbl_8019F3A8
    mr r3, r30
    addi r4, r1, 0x14
    bl getFloat
    lfs f1, 0x2c(r31)
    mr r30, r3
    lfs f0, 0x14(r1)
    fmuls f0, f1, f0
    stfs f0, 0x2c(r31)
    lfs f1, 0x30(r31)
    lfs f0, 0x14(r1)
    fmuls f0, f1, f0
    stfs f0, 0x30(r31)
    lfs f1, 0x34(r31)
    lfs f0, 0x14(r1)
    fmuls f0, f1, f0
    stfs f0, 0x34(r31)
    b lbl_8019F3A8
    mr r3, r30
    addi r4, r31, 0xc
    bl getTime
    addi r4, r31, 0x60
    bl getFloat
    addi r4, r1, 0x14
    bl getFloat
    mr r30, r3
    bl HSD_Randf
    lfs f2, 0x14(r1)
    lfs f0, 0x60(r31)
    fmadds f0, f2, f1, f0
    stfs f0, 0x60(r31)
    lhz r0, 0xc(r31)
    cmplwi r0, 0x0
    bne lbl_8019F3A8
    lfs f0, 0x60(r31)
    stfs f0, 0x4c(r31)
    b lbl_8019F3A8
    lwz r0, 0x4(r31)
    ori r0, r0, 0x80
    stw r0, 0x4(r31)
    b lbl_8019F3A8
    lwz r0, 0x4(r31)
    rlwinm r0, r0, 0, 27, 24
    stw r0, 0x4(r31)
    b lbl_8019F3A8
    lwz r0, 0x4(r31)
    rlwinm r0, r0, 0, 26, 24
    stw r0, 0x4(r31)
    lwz r0, 0x4(r31)
    ori r0, r0, 0x20
    stw r0, 0x4(r31)
    b lbl_8019F3A8
    lwz r0, 0x4(r31)
    rlwinm r0, r0, 0, 27, 25
    stw r0, 0x4(r31)
    lwz r0, 0x4(r31)
    ori r0, r0, 0x40
    stw r0, 0x4(r31)
    b lbl_8019F3A8
    lwz r0, 0x4(r31)
    ori r0, r0, 0x60
    stw r0, 0x4(r31)
    b lbl_8019F3A8
    lwz r3, 0x90(r31)
    cmplwi r3, 0x0
    beq lbl_8019F3A8
    lbz r0, 0x72(r3)
    cmplwi r0, 0x0
    bne lbl_8019F3A8
    lwz r3, 0x4(r3)
    bl genPosUpdate
    lwz r6, 0x90(r31)
    li r7, 0x0
    addi r3, r6, 0x34
    addi r4, r6, 0x24
    addi r5, r6, 0x14
    addi r6, r6, 0x8
    bl HSD_MTXSRT
    lwz r4, 0x90(r31)
    mr r3, r31
    lfs f3, 0x44(r31)
    lfs f0, 0x38(r4)
    lfs f1, 0x48(r4)
    fmuls f0, f0, f3
    lfs f2, 0x58(r4)
    lfs f6, 0x40(r31)
    fmuls f4, f1, f3
    lfs f1, 0x34(r4)
    fmuls f2, f2, f3
    lfs f5, 0x44(r4)
    fmadds f0, f1, f6, f0
    lfs f3, 0x54(r4)
    lfs f7, 0x48(r31)
    fmadds f4, f5, f6, f4
    lfs f1, 0x3c(r4)
    fmadds f2, f3, f6, f2
    lfs f5, 0x4c(r4)
    lfs f3, 0x5c(r4)
    fmadds f0, f1, f7, f0
    lfs f1, 0x40(r4)
    fmadds f4, f5, f7, f4
    lfs f5, 0x50(r4)
    fmadds f2, f3, f7, f2
    lfs f3, 0x60(r4)
    fadds f0, f1, f0
    fadds f1, f5, f4
    fadds f2, f3, f2
    stfs f0, 0x40(r31)
    stfs f1, 0x44(r31)
    stfs f2, 0x48(r31)
    bl psRemoveParticleAppSRT
    b lbl_8019F3A8
    lhz r4, 0x54(r31)
    cmplwi r4, 0x0
    beq lbl_8019DC7C
    lhz r0, 0x7c(r31)
    lbz r5, 0x7e(r31)
    slwi r3, r0, 16
    lbz r0, 0x57(r31)
    divw r6, r3, r4
    subf r0, r5, r0
    slwi r3, r5, 16
    mullw r0, r6, r0
    add r0, r3, r0
    srawi r0, r0, 16
    stb r0, 0x57(r31)
    lbz r4, 0x7f(r31)
    lbz r0, 0x58(r31)
    slwi r3, r4, 16
    subf r0, r4, r0
    mullw r0, r6, r0
    add r0, r3, r0
    srawi r0, r0, 16
    stb r0, 0x58(r31)
lbl_8019DC7C:
    mr r3, r30
    addi r4, r31, 0x54
    bl getTime
    lbz r0, 0x0(r3)
    addi r30, r3, 0x3
    stb r0, 0x56(r31)
    lbz r0, 0x1(r3)
    stb r0, 0x7e(r31)
    lbz r0, 0x2(r3)
    stb r0, 0x7f(r31)
    lhz r0, 0x54(r31)
    cmplwi r0, 0x0
    bne lbl_8019DCD0
    lbz r3, 0x7e(r31)
    li r0, 0x0
    stb r3, 0x57(r31)
    lbz r3, 0x7f(r31)
    stb r3, 0x58(r31)
    sth r0, 0x7c(r31)
    sth r0, 0x54(r31)
    b lbl_8019F3A8
lbl_8019DCD0:
    sth r0, 0x7c(r31)
    b lbl_8019F3A8
    lwz r0, 0x4(r31)
    ori r0, r0, 0x200
    stw r0, 0x4(r31)
    b lbl_8019F3A8
    lwz r0, 0x4(r31)
    rlwinm r0, r0, 0, 23, 21
    stw r0, 0x4(r31)
    b lbl_8019F3A8
    mr r3, r30
    addi r4, r31, 0x5e
    bl getTime
    addi r4, r1, 0x14
    bl getFloat
    lfs f1, 0x64(r31)
    mr r30, r3
    lfs f0, 0x14(r1)
    fadds f0, f1, f0
    stfs f0, 0x64(r31)
    lhz r0, 0x5e(r31)
    cmplwi r0, 0x0
    bne lbl_8019F3A8
    lfs f0, 0x64(r31)
    stfs f0, 0x50(r31)
    b lbl_8019F3A8
    lbz r5, 0x0(r30)
    lis r3, lbl_8024AC70@ha
    lbz r0, 0x59(r31)
    addi r4, r3, lbl_8024AC70@l
    mr r3, r31
    addi r30, r30, 0x1
    add r0, r5, r0
    slwi r0, r0, 2
    lwzx r4, r4, r0
    bl setVelToJObj
    b lbl_8019F3A8
    lbz r5, 0x0(r30)
    addi r30, r30, 0x1
    lbz r0, 0x59(r31)
    mr r3, r30
    addi r4, r1, 0x14
    add r26, r5, r0
    bl getFloat
    addi r4, r1, 0x10
    bl getFloat
    lis r4, lbl_8024AC70@ha
    mr r30, r3
    slwi r0, r26, 2
    lfs f1, 0x14(r1)
    addi r4, r4, lbl_8024AC70@l
    lfs f2, 0x10(r1)
    lwzx r4, r4, r0
    mr r3, r31
    bl applyForceJObj
    cmpwi r3, 0x0
    beq lbl_8019F3A8
    li r0, 0x1
    sth r0, 0x2a(r31)
    b lbl_8019F3B0
    lbz r4, 0x0(r30)
    mr r3, r31
    lbz r0, 0x1(r30)
    li r7, 0x0
    rlwinm r6, r4, 8, 16, 23
    lbz r4, 0x1d(r31)
    lbz r5, 0x8(r31)
    add r6, r6, r0
    addi r30, r30, 0x2
    bl psGenerateParticleID0
    mr. r26, r3
    beq lbl_8019F3A8
    lfs f0, 0x40(r31)
    stfs f0, 0x40(r26)
    lfs f0, 0x44(r31)
    stfs f0, 0x44(r26)
    lfs f0, 0x48(r31)
    stfs f0, 0x48(r26)
    lfs f0, 0x2c(r31)
    stfs f0, 0x2c(r26)
    lfs f0, 0x30(r31)
    stfs f0, 0x30(r26)
    lfs f0, 0x34(r31)
    stfs f0, 0x34(r26)
    lhz r0, 0x1e(r31)
    sth r0, 0x1e(r26)
    lwz r0, 0x8c(r31)
    stw r0, 0x8c(r26)
    lwz r4, 0x8c(r31)
    cmplwi r4, 0x0
    beq lbl_8019DE48
    lwz r3, 0x50(r4)
    addi r0, r3, 0x1
    stw r0, 0x50(r4)
lbl_8019DE48:
    lwz r4, 0x90(r31)
    cmplwi r4, 0x0
    beq lbl_8019DE80
    lwz r3, 0x8c(r31)
    cmplwi r3, 0x0
    beq lbl_8019DE78
    lhz r0, 0x16(r3)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_8019DE78
    mr r3, r26
    bl psChangeParticleAppSRT
    b lbl_8019DE80
lbl_8019DE78:
    mr r3, r26
    bl psAttachParticleAppSRT
lbl_8019DE80:
    mr r3, r26
    mr r4, r31
    bl psInterpretParticle0
    b lbl_8019F3A8
    lbz r5, 0x8(r31)
    lis r3, lbl_8024A670@ha
    lbz r6, 0x0(r30)
    addi r3, r3, lbl_8024A670@l
    rlwinm r0, r5, 2, 22, 29
    lbz r4, 0x1(r30)
    lwzx r3, r3, r0
    rlwinm r6, r6, 8, 16, 23
    add r6, r6, r4
    addi r30, r30, 0x2
    cmplwi r3, 0x0
    beq lbl_8019DEC8
    slwi r0, r6, 2
    lwzx r6, r3, r0
lbl_8019DEC8:
    lbz r4, 0x1d(r31)
    mr r3, r31
    li r7, 0x0
    bl psGenerateParticleID0
    mr. r26, r3
    beq lbl_8019F3A8
    lfs f0, 0x40(r31)
    stfs f0, 0x40(r26)
    lfs f0, 0x44(r31)
    stfs f0, 0x44(r26)
    lfs f0, 0x48(r31)
    stfs f0, 0x48(r26)
    lfs f0, 0x2c(r31)
    stfs f0, 0x2c(r26)
    lfs f0, 0x30(r31)
    stfs f0, 0x30(r26)
    lfs f0, 0x34(r31)
    stfs f0, 0x34(r26)
    lhz r0, 0x1e(r31)
    sth r0, 0x1e(r26)
    lwz r0, 0x8c(r31)
    stw r0, 0x8c(r26)
    lwz r4, 0x8c(r31)
    cmplwi r4, 0x0
    beq lbl_8019DF38
    lwz r3, 0x50(r4)
    addi r0, r3, 0x1
    stw r0, 0x50(r4)
lbl_8019DF38:
    lwz r4, 0x90(r31)
    cmplwi r4, 0x0
    beq lbl_8019DF70
    lwz r3, 0x8c(r31)
    cmplwi r3, 0x0
    beq lbl_8019DF68
    lhz r0, 0x16(r3)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_8019DF68
    mr r3, r26
    bl psChangeParticleAppSRT
    b lbl_8019DF70
lbl_8019DF68:
    mr r3, r26
    bl psAttachParticleAppSRT
lbl_8019DF70:
    mr r3, r26
    mr r4, r31
    bl psInterpretParticle0
    b lbl_8019F3A8
    lhz r4, 0xe(r31)
    cmplwi r4, 0x0
    beq lbl_8019E018
    lhz r0, 0x6c(r31)
    lbz r5, 0x70(r31)
    slwi r0, r0, 16
    lbz r3, 0x12(r31)
    divw r0, r0, r4
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r3, r0, r3
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0x12(r31)
    lbz r5, 0x71(r31)
    lbz r3, 0x13(r31)
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r3, r0, r3
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0x13(r31)
    lbz r5, 0x72(r31)
    lbz r3, 0x14(r31)
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r3, r0, r3
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0x14(r31)
    lbz r5, 0x73(r31)
    lbz r3, 0x15(r31)
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r0, r0, r3
    add r0, r4, r0
    srawi r0, r0, 16
    stb r0, 0x15(r31)
lbl_8019E018:
    bl HSD_Randf
    lbz r3, 0x0(r30)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    extsb r0, r3
    lfd f2, lbl_8027BDF0(r2)
    slwi r0, r0, 1
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f2
    fmuls f1, f0, f1
    stfs f1, 0x14(r1)
    lbz r3, 0x70(r31)
    bl U8ClampAdd
    stb r3, 0x70(r31)
    bl HSD_Randf
    lbz r3, 0x1(r30)
    lis r0, 0x4330
    stw r0, 0x18(r1)
    extsb r0, r3
    lfd f2, lbl_8027BDF0(r2)
    slwi r0, r0, 1
    xoris r0, r0, 0x8000
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f2
    fmuls f1, f0, f1
    stfs f1, 0x14(r1)
    lbz r3, 0x71(r31)
    bl U8ClampAdd
    stb r3, 0x71(r31)
    bl HSD_Randf
    lbz r3, 0x2(r30)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    extsb r0, r3
    lfd f2, lbl_8027BDF0(r2)
    slwi r0, r0, 1
    xoris r0, r0, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f2
    fmuls f1, f0, f1
    stfs f1, 0x14(r1)
    lbz r3, 0x72(r31)
    bl U8ClampAdd
    stb r3, 0x72(r31)
    bl HSD_Randf
    lbz r3, 0x3(r30)
    lis r0, 0x4330
    stw r0, 0x30(r1)
    addi r30, r30, 0x4
    extsb r0, r3
    lfd f2, lbl_8027BDF0(r2)
    slwi r0, r0, 1
    xoris r0, r0, 0x8000
    stw r0, 0x34(r1)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f2
    fmuls f1, f0, f1
    stfs f1, 0x14(r1)
    lbz r3, 0x73(r31)
    bl U8ClampAdd
    stb r3, 0x73(r31)
    lhz r0, 0xe(r31)
    cmplwi r0, 0x0
    bne lbl_8019E134
    lwz r0, 0x70(r31)
    stw r0, 0x12(r31)
    b lbl_8019F3A8
lbl_8019E134:
    sth r0, 0x6c(r31)
    b lbl_8019F3A8
    lhz r4, 0x10(r31)
    cmplwi r4, 0x0
    beq lbl_8019E1D4
    lhz r0, 0x6e(r31)
    lbz r5, 0x74(r31)
    slwi r0, r0, 16
    lbz r3, 0x16(r31)
    divw r0, r0, r4
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r3, r0, r3
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0x16(r31)
    lbz r5, 0x75(r31)
    lbz r3, 0x17(r31)
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r3, r0, r3
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0x17(r31)
    lbz r5, 0x76(r31)
    lbz r3, 0x18(r31)
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r3, r0, r3
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0x18(r31)
    lbz r5, 0x77(r31)
    lbz r3, 0x19(r31)
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r0, r0, r3
    add r0, r4, r0
    srawi r0, r0, 16
    stb r0, 0x19(r31)
lbl_8019E1D4:
    bl HSD_Randf
    lbz r3, 0x0(r30)
    lis r0, 0x4330
    stw r0, 0x30(r1)
    extsb r0, r3
    lfd f2, lbl_8027BDF0(r2)
    slwi r0, r0, 1
    xoris r0, r0, 0x8000
    stw r0, 0x34(r1)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f2
    fmuls f1, f0, f1
    stfs f1, 0x14(r1)
    lbz r3, 0x74(r31)
    bl U8ClampAdd
    stb r3, 0x74(r31)
    bl HSD_Randf
    lbz r3, 0x1(r30)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    extsb r0, r3
    lfd f2, lbl_8027BDF0(r2)
    slwi r0, r0, 1
    xoris r0, r0, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f2
    fmuls f1, f0, f1
    stfs f1, 0x14(r1)
    lbz r3, 0x75(r31)
    bl U8ClampAdd
    stb r3, 0x75(r31)
    bl HSD_Randf
    lbz r3, 0x2(r30)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    extsb r0, r3
    lfd f2, lbl_8027BDF0(r2)
    slwi r0, r0, 1
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f2
    fmuls f1, f0, f1
    stfs f1, 0x14(r1)
    lbz r3, 0x76(r31)
    bl U8ClampAdd
    stb r3, 0x76(r31)
    bl HSD_Randf
    lbz r3, 0x3(r30)
    lis r0, 0x4330
    stw r0, 0x18(r1)
    addi r30, r30, 0x4
    extsb r0, r3
    lfd f2, lbl_8027BDF0(r2)
    slwi r0, r0, 1
    xoris r0, r0, 0x8000
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f2
    fmuls f1, f0, f1
    stfs f1, 0x14(r1)
    lbz r3, 0x77(r31)
    bl U8ClampAdd
    stb r3, 0x77(r31)
    lhz r0, 0x10(r31)
    cmplwi r0, 0x0
    bne lbl_8019E2F0
    lwz r0, 0x74(r31)
    stw r0, 0x16(r31)
    b lbl_8019F3A8
lbl_8019E2F0:
    sth r0, 0x6e(r31)
    b lbl_8019F3A8
    lbz r3, 0x0(r30)
    lis r0, 0x4330
    stw r0, 0x30(r1)
    lfd f1, lbl_8027BDE8(r2)
    stb r3, 0xa(r31)
    lbz r0, 0x1(r30)
    addi r30, r30, 0x2
    stw r0, 0x34(r1)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f1
    stfs f0, 0x14(r1)
    bl HSD_Randf
    lbz r4, 0xa(r31)
    lis r0, 0x4330
    lis r3, lbl_8024A870@ha
    stw r0, 0x28(r1)
    lfd f2, lbl_8027BDE8(r2)
    addi r3, r3, lbl_8024A870@l
    stw r4, 0x2c(r1)
    lfs f3, 0x14(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f2
    fmadds f0, f3, f1, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r0, 0x24(r1)
    stb r0, 0xa(r31)
    lbz r4, 0x8(r31)
    lbz r0, 0x9(r31)
    slwi r4, r4, 2
    lwzx r3, r3, r4
    slwi r0, r0, 2
    lwzx r4, r3, r0
    cmplwi r4, 0x0
    beq lbl_8019F3A8
    addic. r0, r4, 0x18
    beq lbl_8019F3A8
    lbz r0, 0xa(r31)
    slwi r3, r0, 2
    addi r0, r3, 0x18
    lwzx r0, r4, r0
    cmplwi r0, 0x0
    beq lbl_8019F3A8
    lwz r0, 0x4(r31)
    ori r0, r0, 0x400
    stw r0, 0x4(r31)
    b lbl_8019F3A8
    mr r3, r30
    addi r4, r1, 0x14
    bl getFloat
    addi r4, r1, 0x10
    bl getFloat
    mr r30, r3
    bl HSD_Randf
    lfs f2, 0x10(r1)
    lfs f0, 0x14(r1)
    fmadds f0, f2, f1, f0
    stfs f0, 0x14(r1)
    lfs f1, 0x2c(r31)
    lfs f0, 0x30(r31)
    lfs f2, 0x34(r31)
    fmuls f1, f1, f1
    fmuls f0, f0, f0
    fmuls f2, f2, f2
    fadds f0, f1, f0
    fadds f1, f2, f0
    bl sqrt
    frsp f2, f1
    lfs f0, lbl_8027BDDC(r2)
    stfs f1, 0x10(r1)
    fcmpo cr0, f2, f0
    ble lbl_8019F3A8
    lfs f0, 0x14(r1)
    fdivs f1, f0, f2
    stfs f1, 0x14(r1)
    lfs f0, 0x2c(r31)
    fmuls f0, f0, f1
    stfs f0, 0x2c(r31)
    lfs f1, 0x30(r31)
    lfs f0, 0x14(r1)
    fmuls f0, f1, f0
    stfs f0, 0x30(r31)
    lfs f1, 0x34(r31)
    lfs f0, 0x14(r1)
    fmuls f0, f1, f0
    stfs f0, 0x34(r31)
    b lbl_8019F3A8
    mr r3, r30
    addi r4, r1, 0x14
    bl getFloat
    lfs f1, 0x2c(r31)
    addi r4, r1, 0x14
    lfs f0, 0x14(r1)
    fmuls f0, f1, f0
    stfs f0, 0x2c(r31)
    bl getFloat
    lfs f1, 0x30(r31)
    addi r4, r1, 0x14
    lfs f0, 0x14(r1)
    fmuls f0, f1, f0
    stfs f0, 0x30(r31)
    bl getFloat
    lfs f1, 0x34(r31)
    mr r30, r3
    lfs f0, 0x14(r1)
    fmuls f0, f1, f0
    stfs f0, 0x34(r31)
    b lbl_8019F3A8
    lbz r4, 0x0(r30)
    addi r30, r30, 0x1
    lbz r0, 0x59(r31)
    lwz r3, 0x4(r31)
    add r0, r4, r0
    rlwinm r0, r0, 12, 17, 19
    ori r0, r0, 0x8000
    or r0, r3, r0
    stw r0, 0x4(r31)
    b lbl_8019F3A8
    lhz r4, 0xe(r31)
    cmplwi r4, 0x0
    beq lbl_8019E568
    lhz r0, 0x6c(r31)
    lbz r5, 0x70(r31)
    slwi r0, r0, 16
    lbz r3, 0x12(r31)
    divw r0, r0, r4
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r3, r0, r3
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0x12(r31)
    lbz r5, 0x71(r31)
    lbz r3, 0x13(r31)
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r3, r0, r3
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0x13(r31)
    lbz r5, 0x72(r31)
    lbz r3, 0x14(r31)
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r3, r0, r3
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0x14(r31)
    lbz r5, 0x73(r31)
    lbz r3, 0x15(r31)
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r0, r0, r3
    add r0, r4, r0
    srawi r0, r0, 16
    stb r0, 0x15(r31)
lbl_8019E568:
    mr r3, r30
    addi r4, r31, 0xe
    bl getTime
    lwz r4, 0x12(r31)
    clrlwi. r0, r26, 31
    mr r30, r3
    stw r4, 0x70(r31)
    beq lbl_8019E594
    lbz r0, 0x0(r30)
    addi r30, r30, 0x1
    stb r0, 0x70(r31)
lbl_8019E594:
    rlwinm. r0, r26, 0, 30, 30
    beq lbl_8019E5A8
    lbz r0, 0x0(r30)
    addi r30, r30, 0x1
    stb r0, 0x71(r31)
lbl_8019E5A8:
    rlwinm. r0, r26, 0, 29, 29
    beq lbl_8019E5BC
    lbz r0, 0x0(r30)
    addi r30, r30, 0x1
    stb r0, 0x72(r31)
lbl_8019E5BC:
    rlwinm. r0, r26, 0, 28, 28
    beq lbl_8019E5D0
    lbz r0, 0x0(r30)
    addi r30, r30, 0x1
    stb r0, 0x73(r31)
lbl_8019E5D0:
    lhz r0, 0xe(r31)
    cmplwi r0, 0x0
    bne lbl_8019E5F0
    lwz r3, 0x70(r31)
    li r0, 0x0
    stw r3, 0x12(r31)
    sth r0, 0x6c(r31)
    b lbl_8019F3A8
lbl_8019E5F0:
    sth r0, 0x6c(r31)
    b lbl_8019F3A8
    lhz r4, 0x10(r31)
    cmplwi r4, 0x0
    beq lbl_8019E690
    lhz r0, 0x6e(r31)
    lbz r5, 0x74(r31)
    slwi r0, r0, 16
    lbz r3, 0x16(r31)
    divw r0, r0, r4
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r3, r0, r3
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0x16(r31)
    lbz r5, 0x75(r31)
    lbz r3, 0x17(r31)
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r3, r0, r3
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0x17(r31)
    lbz r5, 0x76(r31)
    lbz r3, 0x18(r31)
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r3, r0, r3
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0x18(r31)
    lbz r5, 0x77(r31)
    lbz r3, 0x19(r31)
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r0, r0, r3
    add r0, r4, r0
    srawi r0, r0, 16
    stb r0, 0x19(r31)
lbl_8019E690:
    mr r3, r30
    addi r4, r31, 0x10
    bl getTime
    lwz r4, 0x16(r31)
    clrlwi. r0, r26, 31
    mr r30, r3
    stw r4, 0x74(r31)
    beq lbl_8019E6BC
    lbz r0, 0x0(r30)
    addi r30, r30, 0x1
    stb r0, 0x74(r31)
lbl_8019E6BC:
    rlwinm. r0, r26, 0, 30, 30
    beq lbl_8019E6D0
    lbz r0, 0x0(r30)
    addi r30, r30, 0x1
    stb r0, 0x75(r31)
lbl_8019E6D0:
    rlwinm. r0, r26, 0, 29, 29
    beq lbl_8019E6E4
    lbz r0, 0x0(r30)
    addi r30, r30, 0x1
    stb r0, 0x76(r31)
lbl_8019E6E4:
    rlwinm. r0, r26, 0, 28, 28
    beq lbl_8019E6F8
    lbz r0, 0x0(r30)
    addi r30, r30, 0x1
    stb r0, 0x77(r31)
lbl_8019E6F8:
    lhz r0, 0x10(r31)
    cmplwi r0, 0x0
    bne lbl_8019E718
    lwz r3, 0x74(r31)
    li r0, 0x0
    stw r3, 0x16(r31)
    sth r0, 0x6e(r31)
    b lbl_8019F3A8
lbl_8019E718:
    sth r0, 0x6e(r31)
    b lbl_8019F3A8
    lhz r4, 0xe(r31)
    cmplwi r4, 0x0
    beq lbl_8019E7B8
    lhz r0, 0x6c(r31)
    lbz r5, 0x70(r31)
    slwi r0, r0, 16
    lbz r3, 0x12(r31)
    divw r0, r0, r4
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r3, r0, r3
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0x12(r31)
    lbz r5, 0x71(r31)
    lbz r3, 0x13(r31)
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r3, r0, r3
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0x13(r31)
    lbz r5, 0x72(r31)
    lbz r3, 0x14(r31)
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r3, r0, r3
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0x14(r31)
    lbz r5, 0x73(r31)
    lbz r3, 0x15(r31)
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r0, r0, r3
    add r0, r4, r0
    srawi r0, r0, 16
    stb r0, 0x15(r31)
lbl_8019E7B8:
    lhz r4, 0x10(r31)
    cmplwi r4, 0x0
    beq lbl_8019E850
    lhz r0, 0x6e(r31)
    lbz r5, 0x74(r31)
    slwi r0, r0, 16
    lbz r3, 0x16(r31)
    divw r0, r0, r4
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r3, r0, r3
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0x16(r31)
    lbz r5, 0x75(r31)
    lbz r3, 0x17(r31)
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r3, r0, r3
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0x17(r31)
    lbz r5, 0x76(r31)
    lbz r3, 0x18(r31)
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r3, r0, r3
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0x18(r31)
    lbz r5, 0x77(r31)
    lbz r3, 0x19(r31)
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r0, r0, r3
    add r0, r4, r0
    srawi r0, r0, 16
    stb r0, 0x19(r31)
lbl_8019E850:
    bl HSD_Randf
    lbz r3, 0x0(r30)
    lis r0, 0x4330
    stw r0, 0x30(r1)
    extsb r0, r3
    lfd f2, lbl_8027BDF0(r2)
    slwi r0, r0, 1
    xoris r0, r0, 0x8000
    stw r0, 0x34(r1)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f2
    fmuls f1, f0, f1
    stfs f1, 0x14(r1)
    lbz r3, 0x70(r31)
    bl U8ClampAdd
    stb r3, 0x70(r31)
    lbz r3, 0x74(r31)
    lfs f1, 0x14(r1)
    bl U8ClampAdd
    stb r3, 0x74(r31)
    bl HSD_Randf
    lbz r3, 0x1(r30)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    extsb r0, r3
    lfd f2, lbl_8027BDF0(r2)
    slwi r0, r0, 1
    xoris r0, r0, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f2
    fmuls f1, f0, f1
    stfs f1, 0x14(r1)
    lbz r3, 0x71(r31)
    bl U8ClampAdd
    stb r3, 0x71(r31)
    lbz r3, 0x75(r31)
    lfs f1, 0x14(r1)
    bl U8ClampAdd
    stb r3, 0x75(r31)
    bl HSD_Randf
    lbz r3, 0x2(r30)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    extsb r0, r3
    lfd f2, lbl_8027BDF0(r2)
    slwi r0, r0, 1
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f2
    fmuls f1, f0, f1
    stfs f1, 0x14(r1)
    lbz r3, 0x72(r31)
    bl U8ClampAdd
    stb r3, 0x72(r31)
    lbz r3, 0x76(r31)
    lfs f1, 0x14(r1)
    bl U8ClampAdd
    stb r3, 0x76(r31)
    bl HSD_Randf
    lbz r3, 0x3(r30)
    lis r0, 0x4330
    stw r0, 0x18(r1)
    addi r30, r30, 0x4
    extsb r0, r3
    lfd f2, lbl_8027BDF0(r2)
    slwi r0, r0, 1
    xoris r0, r0, 0x8000
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f2
    fmuls f1, f0, f1
    stfs f1, 0x14(r1)
    lbz r3, 0x73(r31)
    bl U8ClampAdd
    stb r3, 0x73(r31)
    lbz r3, 0x77(r31)
    lfs f1, 0x14(r1)
    bl U8ClampAdd
    stb r3, 0x77(r31)
    lhz r0, 0xe(r31)
    cmplwi r0, 0x0
    bne lbl_8019E9A8
    lwz r0, 0x70(r31)
    stw r0, 0x12(r31)
lbl_8019E9A8:
    lhz r0, 0xe(r31)
    sth r0, 0x6c(r31)
    lhz r0, 0x10(r31)
    cmplwi r0, 0x0
    bne lbl_8019E9C4
    lwz r0, 0x74(r31)
    stw r0, 0x16(r31)
lbl_8019E9C4:
    lhz r0, 0x10(r31)
    sth r0, 0x6e(r31)
    b lbl_8019F3A8
    lhz r4, 0xe(r31)
    cmplwi r4, 0x0
    beq lbl_8019EA68
    lhz r0, 0x6c(r31)
    lbz r5, 0x70(r31)
    slwi r0, r0, 16
    lbz r3, 0x12(r31)
    divw r0, r0, r4
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r3, r0, r3
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0x12(r31)
    lbz r5, 0x71(r31)
    lbz r3, 0x13(r31)
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r3, r0, r3
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0x13(r31)
    lbz r5, 0x72(r31)
    lbz r3, 0x14(r31)
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r3, r0, r3
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0x14(r31)
    lbz r5, 0x73(r31)
    lbz r3, 0x15(r31)
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r0, r0, r3
    add r0, r4, r0
    srawi r0, r0, 16
    stb r0, 0x15(r31)
lbl_8019EA68:
    lhz r4, 0x10(r31)
    cmplwi r4, 0x0
    beq lbl_8019EB00
    lhz r0, 0x6e(r31)
    lbz r5, 0x74(r31)
    slwi r0, r0, 16
    lbz r3, 0x16(r31)
    divw r0, r0, r4
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r3, r0, r3
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0x16(r31)
    lbz r5, 0x75(r31)
    lbz r3, 0x17(r31)
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r3, r0, r3
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0x17(r31)
    lbz r5, 0x76(r31)
    lbz r3, 0x18(r31)
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r3, r0, r3
    add r3, r4, r3
    srawi r3, r3, 16
    stb r3, 0x18(r31)
    lbz r5, 0x77(r31)
    lbz r3, 0x19(r31)
    slwi r4, r5, 16
    subf r3, r5, r3
    mullw r0, r0, r3
    add r0, r4, r0
    srawi r0, r0, 16
    stb r0, 0x19(r31)
lbl_8019EB00:
    lbz r27, 0x1(r30)
    lbz r26, 0x0(r30)
    addi r30, r30, 0x2
    cmpwi r27, 0x0
    beq lbl_8019EB78
    bl HSD_Randf
    addi r0, r27, 0x1
    lis r3, 0x4330
    xoris r4, r0, 0x8000
    xoris r0, r27, 0x8000
    stw r4, 0x34(r1)
    lfd f2, lbl_8027BDF0(r2)
    stw r3, 0x30(r1)
    lfd f0, 0x30(r1)
    stw r3, 0x20(r1)
    fsubs f0, f0, f2
    stw r0, 0x1c(r1)
    fmuls f1, f0, f1
    stw r3, 0x18(r1)
    lfd f0, 0x18(r1)
    fctiwz f1, f1
    fsubs f0, f0, f2
    stfd f1, 0x28(r1)
    lwz r0, 0x2c(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fdivs f1, f1, f0
    b lbl_8019EB7C
lbl_8019EB78:
    bl HSD_Randf
lbl_8019EB7C:
    clrlwi. r0, r26, 31
    stfs f1, 0x14(r1)
    beq lbl_8019EBEC
    lbz r4, 0x0(r30)
    lis r3, 0x4330
    stw r3, 0x30(r1)
    frsp f1, f1
    extsb r3, r4
    lfd f2, lbl_8027BDF0(r2)
    slwi r3, r3, 1
    rlwinm. r0, r26, 0, 27, 27
    xoris r3, r3, 0x8000
    stw r3, 0x34(r1)
    addi r30, r30, 0x1
    lfd f0, 0x30(r1)
    fsubs f0, f0, f2
    fmuls f1, f1, f0
    stfs f1, 0x10(r1)
    beq lbl_8019EBD4
    lbz r3, 0x70(r31)
    bl U8ClampAdd
    stb r3, 0x70(r31)
lbl_8019EBD4:
    rlwinm. r0, r26, 0, 26, 26
    beq lbl_8019EBEC
    lbz r3, 0x74(r31)
    lfs f1, 0x10(r1)
    bl U8ClampAdd
    stb r3, 0x74(r31)
lbl_8019EBEC:
    rlwinm. r0, r26, 0, 30, 30
    beq lbl_8019EC58
    lbz r4, 0x0(r30)
    lis r3, 0x4330
    stw r3, 0x30(r1)
    rlwinm. r0, r26, 0, 27, 27
    extsb r3, r4
    lfd f1, lbl_8027BDF0(r2)
    slwi r3, r3, 1
    lfs f2, 0x14(r1)
    xoris r3, r3, 0x8000
    addi r30, r30, 0x1
    stw r3, 0x34(r1)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f1
    fmuls f1, f2, f0
    stfs f1, 0x10(r1)
    beq lbl_8019EC40
    lbz r3, 0x71(r31)
    bl U8ClampAdd
    stb r3, 0x71(r31)
lbl_8019EC40:
    rlwinm. r0, r26, 0, 26, 26
    beq lbl_8019EC58
    lbz r3, 0x75(r31)
    lfs f1, 0x10(r1)
    bl U8ClampAdd
    stb r3, 0x75(r31)
lbl_8019EC58:
    rlwinm. r0, r26, 0, 29, 29
    beq lbl_8019ECC4
    lbz r4, 0x0(r30)
    lis r3, 0x4330
    stw r3, 0x30(r1)
    rlwinm. r0, r26, 0, 27, 27
    extsb r3, r4
    lfd f1, lbl_8027BDF0(r2)
    slwi r3, r3, 1
    lfs f2, 0x14(r1)
    xoris r3, r3, 0x8000
    addi r30, r30, 0x1
    stw r3, 0x34(r1)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f1
    fmuls f1, f2, f0
    stfs f1, 0x10(r1)
    beq lbl_8019ECAC
    lbz r3, 0x72(r31)
    bl U8ClampAdd
    stb r3, 0x72(r31)
lbl_8019ECAC:
    rlwinm. r0, r26, 0, 26, 26
    beq lbl_8019ECC4
    lbz r3, 0x76(r31)
    lfs f1, 0x10(r1)
    bl U8ClampAdd
    stb r3, 0x76(r31)
lbl_8019ECC4:
    rlwinm. r0, r26, 0, 28, 28
    beq lbl_8019EDC8
    cmpwi r27, 0x0
    beq lbl_8019ED60
    bl HSD_Randf
    addi r0, r27, 0x1
    lis r4, 0x4330
    xoris r0, r0, 0x8000
    lbz r3, 0x0(r30)
    stw r0, 0x34(r1)
    xoris r0, r27, 0x8000
    extsb r3, r3
    lfd f3, lbl_8027BDF0(r2)
    stw r4, 0x30(r1)
    slwi r3, r3, 1
    xoris r3, r3, 0x8000
    addi r30, r30, 0x1
    lfd f0, 0x30(r1)
    stw r0, 0x3c(r1)
    fsubs f0, f0, f3
    stw r4, 0x20(r1)
    fmuls f1, f0, f1
    stw r3, 0x1c(r1)
    stw r4, 0x18(r1)
    fctiwz f2, f1
    lfd f0, 0x18(r1)
    stw r4, 0x38(r1)
    fsubs f1, f0, f3
    stfd f2, 0x28(r1)
    lfd f0, 0x38(r1)
    lwz r0, 0x2c(r1)
    fsubs f0, f0, f3
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    lfd f2, 0x20(r1)
    fsubs f2, f2, f3
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    b lbl_8019ED94
lbl_8019ED60:
    bl HSD_Randf
    lbz r3, 0x0(r30)
    lis r0, 0x4330
    stw r0, 0x40(r1)
    addi r30, r30, 0x1
    extsb r0, r3
    lfd f2, lbl_8027BDF0(r2)
    slwi r0, r0, 1
    xoris r0, r0, 0x8000
    stw r0, 0x44(r1)
    lfd f0, 0x40(r1)
    fsubs f0, f0, f2
    fmuls f0, f0, f1
lbl_8019ED94:
    rlwinm. r0, r26, 0, 27, 27
    stfs f0, 0x14(r1)
    beq lbl_8019EDB0
    frsp f1, f0
    lbz r3, 0x73(r31)
    bl U8ClampAdd
    stb r3, 0x73(r31)
lbl_8019EDB0:
    rlwinm. r0, r26, 0, 26, 26
    beq lbl_8019EDC8
    lbz r3, 0x77(r31)
    lfs f1, 0x14(r1)
    bl U8ClampAdd
    stb r3, 0x77(r31)
lbl_8019EDC8:
    lhz r0, 0xe(r31)
    cmplwi r0, 0x0
    bne lbl_8019EDDC
    lwz r0, 0x70(r31)
    stw r0, 0x12(r31)
lbl_8019EDDC:
    lhz r0, 0xe(r31)
    sth r0, 0x6c(r31)
    lhz r0, 0x10(r31)
    cmplwi r0, 0x0
    bne lbl_8019EDF8
    lwz r0, 0x74(r31)
    stw r0, 0x16(r31)
lbl_8019EDF8:
    lhz r0, 0x10(r31)
    sth r0, 0x6e(r31)
    b lbl_8019F3A8
    lbz r0, 0x0(r30)
    addi r30, r30, 0x1
    cmpwi r0, 0x0
    bne lbl_8019EE20
    li r0, 0x0
    stw r0, 0x98(r31)
    b lbl_8019F3A8
lbl_8019EE20:
    slwi r3, r0, 2
    lwz r4, lbl_80277810(r13)
    subi r0, r3, 0x4
    lwzx r0, r4, r0
    stw r0, 0x98(r31)
    b lbl_8019F3A8
    lbz r26, 0x0(r30)
    addi r30, r30, 0x1
    mr r3, r30
    addi r4, r1, 0x14
    bl getFloat
    lwz r4, 0x8c(r31)
    mr r30, r3
    lwz r3, 0x58(r4)
    cmplwi r3, 0x0
    beq lbl_8019EE84
    lwz r12, 0x8(r3)
    cmplwi r12, 0x0
    beq lbl_8019EE84
    mr r3, r31
    clrlwi r4, r26, 24
    lfs f1, 0x14(r1)
    mtctr r12
    bctrl
    b lbl_8019F3A8
lbl_8019EE84:
    lwz r3, 0x94(r31)
    cmplwi r3, 0x0
    beq lbl_8019F3A8
    lfs f0, 0x14(r1)
    slwi r0, r26, 2
    stfsx f0, r3, r0
    b lbl_8019F3A8
    lwz r0, 0x4(r31)
    ori r0, r0, 0x8
    stw r0, 0x4(r31)
    b lbl_8019F3A8
    lbz r0, 0x0(r30)
    addi r30, r30, 0x1
    stb r0, 0xb(r31)
    b lbl_8019F3A8
    lbz r0, 0x0(r30)
    addi r30, r30, 0x1
    clrlwi r0, r0, 30
    cmpwi r0, 0x2
    beq lbl_8019EF14
    bge lbl_8019EEE8
    cmpwi r0, 0x0
    beq lbl_8019EEF4
    bge lbl_8019EF04
    b lbl_8019F3A8
lbl_8019EEE8:
    cmpwi r0, 0x4
    bge lbl_8019F3A8
    b lbl_8019EF24
lbl_8019EEF4:
    lwz r0, 0x4(r31)
    rlwinm r0, r0, 0, 14, 12
    stw r0, 0x4(r31)
    b lbl_8019F3A8
lbl_8019EF04:
    lwz r0, 0x4(r31)
    oris r0, r0, 0x4
    stw r0, 0x4(r31)
    b lbl_8019F3A8
lbl_8019EF14:
    lwz r0, 0x4(r31)
    xoris r0, r0, 0x4
    stw r0, 0x4(r31)
    b lbl_8019F3A8
lbl_8019EF24:
    bl HSD_Randf
    lfs f0, lbl_8027BDE0(r2)
    fcmpo cr0, f1, f0
    bge lbl_8019EF44
    lwz r0, 0x4(r31)
    rlwinm r0, r0, 0, 14, 12
    stw r0, 0x4(r31)
    b lbl_8019F3A8
lbl_8019EF44:
    lwz r0, 0x4(r31)
    oris r0, r0, 0x4
    stw r0, 0x4(r31)
    b lbl_8019F3A8
    lbz r0, 0x0(r30)
    addi r30, r30, 0x1
    clrlwi r0, r0, 30
    cmpwi r0, 0x2
    beq lbl_8019EFA8
    bge lbl_8019EF7C
    cmpwi r0, 0x0
    beq lbl_8019EF88
    bge lbl_8019EF98
    b lbl_8019F3A8
lbl_8019EF7C:
    cmpwi r0, 0x4
    bge lbl_8019F3A8
    b lbl_8019EFB8
lbl_8019EF88:
    lwz r0, 0x4(r31)
    rlwinm r0, r0, 0, 13, 11
    stw r0, 0x4(r31)
    b lbl_8019F3A8
lbl_8019EF98:
    lwz r0, 0x4(r31)
    oris r0, r0, 0x8
    stw r0, 0x4(r31)
    b lbl_8019F3A8
lbl_8019EFA8:
    lwz r0, 0x4(r31)
    xoris r0, r0, 0x8
    stw r0, 0x4(r31)
    b lbl_8019F3A8
lbl_8019EFB8:
    bl HSD_Randf
    lfs f0, lbl_8027BDE0(r2)
    fcmpo cr0, f1, f0
    bge lbl_8019EFD8
    lwz r0, 0x4(r31)
    rlwinm r0, r0, 0, 13, 11
    stw r0, 0x4(r31)
    b lbl_8019F3A8
lbl_8019EFD8:
    lwz r0, 0x4(r31)
    oris r0, r0, 0x8
    stw r0, 0x4(r31)
    b lbl_8019F3A8
    lwz r0, 0x4(r31)
    oris r0, r0, 0x20
    stw r0, 0x4(r31)
    b lbl_8019F3A8
    lwz r0, 0x4(r31)
    rlwinm r0, r0, 0, 11, 9
    stw r0, 0x4(r31)
    b lbl_8019F3A8
    mr r3, r30
    addi r4, r1, 0x14
    bl getFloat
    lfs f1, 0x14(r1)
    mr r30, r3
    lfs f0, lbl_8027BDA0(r2)
    fcmpo cr0, f1, f0
    bge lbl_8019F038
    lwz r0, 0x4(r31)
    rlwinm r0, r0, 0, 12, 10
    stw r0, 0x4(r31)
    b lbl_8019F3A8
lbl_8019F038:
    lwz r0, 0x4(r31)
    oris r0, r0, 0x10
    stw r0, 0x4(r31)
    lfs f0, 0x14(r1)
    stfs f0, 0x88(r31)
    b lbl_8019F3A8
    lhz r4, 0x5a(r31)
    cmplwi r4, 0x0
    beq lbl_8019F0A8
    lhz r0, 0x78(r31)
    lbz r5, 0x84(r31)
    slwi r3, r0, 16
    lbz r0, 0x80(r31)
    divw r6, r3, r4
    subf r0, r5, r0
    slwi r3, r5, 16
    mullw r0, r6, r0
    add r0, r3, r0
    srawi r0, r0, 16
    stb r0, 0x80(r31)
    lbz r4, 0x85(r31)
    lbz r0, 0x81(r31)
    slwi r3, r4, 16
    subf r0, r4, r0
    mullw r0, r6, r0
    add r0, r3, r0
    srawi r0, r0, 16
    stb r0, 0x81(r31)
lbl_8019F0A8:
    mr r3, r30
    addi r4, r31, 0x5a
    bl getTime
    lbz r4, 0x0(r3)
    addi r30, r3, 0x1
    lbz r3, 0x80(r31)
    clrlwi. r0, r4, 31
    stb r3, 0x84(r31)
    beq lbl_8019F0D8
    lbz r0, 0x0(r30)
    addi r30, r30, 0x1
    stb r0, 0x84(r31)
lbl_8019F0D8:
    rlwinm. r0, r4, 0, 28, 28
    beq lbl_8019F0EC
    lbz r0, 0x0(r30)
    addi r30, r30, 0x1
    stb r0, 0x85(r31)
lbl_8019F0EC:
    lhz r0, 0x5a(r31)
    cmplwi r0, 0x0
    bne lbl_8019F10C
    lbz r3, 0x84(r31)
    li r0, 0x0
    stb r3, 0x80(r31)
    sth r0, 0x78(r31)
    b lbl_8019F3A8
lbl_8019F10C:
    sth r0, 0x78(r31)
    b lbl_8019F3A8
    lhz r4, 0x5c(r31)
    cmplwi r4, 0x0
    beq lbl_8019F16C
    lhz r0, 0x7a(r31)
    lbz r5, 0x86(r31)
    slwi r3, r0, 16
    lbz r0, 0x82(r31)
    divw r6, r3, r4
    subf r0, r5, r0
    slwi r3, r5, 16
    mullw r0, r6, r0
    add r0, r3, r0
    srawi r0, r0, 16
    stb r0, 0x82(r31)
    lbz r4, 0x87(r31)
    lbz r0, 0x83(r31)
    slwi r3, r4, 16
    subf r0, r4, r0
    mullw r0, r6, r0
    add r0, r3, r0
    srawi r0, r0, 16
    stb r0, 0x83(r31)
lbl_8019F16C:
    mr r3, r30
    addi r4, r31, 0x5c
    bl getTime
    lbz r4, 0x0(r3)
    addi r30, r3, 0x1
    lbz r3, 0x82(r31)
    clrlwi. r0, r4, 31
    stb r3, 0x86(r31)
    beq lbl_8019F19C
    lbz r0, 0x0(r30)
    addi r30, r30, 0x1
    stb r0, 0x86(r31)
lbl_8019F19C:
    rlwinm. r0, r4, 0, 28, 28
    beq lbl_8019F1B0
    lbz r0, 0x0(r30)
    addi r30, r30, 0x1
    stb r0, 0x87(r31)
lbl_8019F1B0:
    lhz r0, 0x5c(r31)
    cmplwi r0, 0x0
    bne lbl_8019F1D0
    lbz r3, 0x86(r31)
    li r0, 0x0
    stb r3, 0x82(r31)
    sth r0, 0x7a(r31)
    b lbl_8019F3A8
lbl_8019F1D0:
    sth r0, 0x7a(r31)
    b lbl_8019F3A8
    mr r3, r30
    addi r4, r1, 0x14
    bl getFloat
    addi r4, r1, 0x10
    bl getFloat
    lbz r26, 0x0(r3)
    addi r30, r3, 0x1
    cmpwi r26, 0x0
    beq lbl_8019F270
    bl HSD_Randf
    addi r0, r26, 0x1
    lis r3, 0x4330
    xoris r4, r0, 0x8000
    xoris r0, r26, 0x8000
    stw r4, 0x44(r1)
    lfd f4, lbl_8027BDF0(r2)
    stw r3, 0x40(r1)
    lfs f2, 0x10(r1)
    lfd f0, 0x40(r1)
    stw r3, 0x30(r1)
    fsubs f3, f0, f4
    lfs f0, 0x14(r1)
    stw r0, 0x2c(r1)
    fmuls f3, f3, f1
    stw r3, 0x28(r1)
    lfd f1, 0x28(r1)
    fctiwz f3, f3
    fsubs f1, f1, f4
    stfd f3, 0x38(r1)
    lwz r0, 0x3c(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x34(r1)
    lfd f3, 0x30(r1)
    fsubs f3, f3, f4
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f0, f0, f1
    b lbl_8019F280
lbl_8019F270:
    bl HSD_Randf
    lfs f2, 0x10(r1)
    lfs f0, 0x14(r1)
    fmadds f0, f2, f1, f0
lbl_8019F280:
    stfs f0, 0x14(r1)
    frsp f0, f0
    lfs f1, 0x64(r31)
    fadds f0, f1, f0
    stfs f0, 0x64(r31)
    lfs f1, 0x50(r31)
    lfs f0, 0x14(r1)
    fadds f0, f1, f0
    stfs f0, 0x50(r31)
    b lbl_8019F3A8
    lbz r26, 0x0(r30)
    addi r30, r30, 0x1
    mr r3, r30
    addi r4, r31, 0x64
    bl getFloat
    addi r4, r31, 0x68
    bl getFloat
    addi r4, r31, 0x5e
    bl getTime
    lhz r0, 0x5e(r31)
    mr r30, r3
    cmplwi r0, 0x0
    beq lbl_8019F32C
    cmpwi r26, 0x0
    bne lbl_8019F300
    lfs f2, 0x68(r31)
    lfd f1, lbl_8027BDB0(r2)
    lfs f0, 0x64(r31)
    fmadd f0, f2, f1, f0
    frsp f0, f0
    stfs f0, 0x64(r31)
    b lbl_8019F3A8
lbl_8019F300:
    lfs f2, 0x64(r31)
    lfs f0, lbl_8027BDE4(r2)
    lfd f1, lbl_8027BDB0(r2)
    fmuls f0, f2, f0
    stfs f0, 0x64(r31)
    lfs f2, 0x68(r31)
    lfs f0, 0x64(r31)
    fnmsub f0, f2, f1, f0
    frsp f0, f0
    stfs f0, 0x64(r31)
    b lbl_8019F3A8
lbl_8019F32C:
    lfs f0, lbl_8027BDA0(r2)
    stfs f0, 0x64(r31)
    stfs f0, 0x68(r31)
    b lbl_8019F3A8
    lbz r0, 0x0(r30)
    addi r30, r30, 0x1
    stb r0, 0x1c(r31)
    lwz r0, 0x20(r31)
    subf r0, r0, r30
    sth r0, 0x28(r31)
    b lbl_8019F3A8
    lbz r3, 0x1c(r31)
    subi r3, r3, 0x1
    clrlwi. r0, r3, 24
    stb r3, 0x1c(r31)
    beq lbl_8019F3A8
    lwz r3, 0x20(r31)
    lhz r0, 0x28(r31)
    add r30, r3, r0
    b lbl_8019F3A8
    lwz r0, 0x20(r31)
    subf r0, r0, r30
    sth r0, 0x26(r31)
    b lbl_8019F3A8
    lwz r3, 0x20(r31)
    lhz r0, 0x26(r31)
    add r30, r3, r0
    b lbl_8019F3A8
    li r0, 0x1
    sth r0, 0x2a(r31)
    b lbl_8019F3B0
lbl_8019F3A8:
    clrlwi. r0, r29, 16
    beq lbl_8019CAC4
lbl_8019F3B0:
    lwz r0, 0x20(r31)
    subf r0, r0, r30
    sth r0, 0x24(r31)
    sth r29, 0x1a(r31)
lbl_8019F3C0:
    lhz r3, 0x2a(r31)
    subi r3, r3, 0x1
    clrlwi. r0, r3, 16
    sth r3, 0x2a(r31)
    bne lbl_8019F484
lbl_8019F3D4:
    lwz r3, 0x8c(r31)
    cmplwi r3, 0x0
    beq lbl_8019F404
    lwz r3, 0x58(r3)
    cmplwi r3, 0x0
    beq lbl_8019F404
    lwz r12, 0x4(r3)
    cmplwi r12, 0x0
    beq lbl_8019F404
    mr r3, r31
    mtctr r12
    bctrl
lbl_8019F404:
    lwz r4, 0x8c(r31)
    cmplwi r4, 0x0
    beq lbl_8019F41C
    lwz r3, 0x50(r4)
    subi r0, r3, 0x1
    stw r0, 0x50(r4)
lbl_8019F41C:
    mr r3, r31
    bl _psListGetNext
    lwz r0, 0x90(r31)
    mr r26, r3
    cmplwi r0, 0x0
    beq lbl_8019F468
    mr r3, r31
    bl psRemoveParticleAppSRT
    cmpwi r3, 0x0
    bne lbl_8019F468
    cmplwi r28, 0x0
    bne lbl_8019F468
    lbz r3, 0x1d(r31)
    bl _psListGetFirst
    cmplw r3, r26
    beq lbl_8019F468
    lbz r3, 0x1d(r31)
    bl _psListGetFirst
    mr r26, r3
lbl_8019F468:
    mr r3, r31
    bl psDeletePntJObjwithParticle
    mr r3, r31
    mr r4, r28
    bl _psListDelete
    mr r3, r26
    b lbl_8019F6D8
lbl_8019F484:
    lwz r3, 0x4(r31)
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_8019F598
    lwz r26, 0x8c(r31)
    lfs f1, 0x38(r31)
    bl sinf
    fmr f28, f1
    lfs f1, 0x3c(r31)
    bl sinf
    fmr f29, f1
    lfs f1, 0x38(r31)
    bl cosf
    fmr f30, f1
    lfs f1, 0x3c(r31)
    bl cosf
    lfs f2, 0x34(r31)
    fmr f31, f1
    lfs f1, 0x60(r26)
    lfs f0, lbl_8027BDA0(r2)
    fadds f1, f2, f1
    stfs f1, 0x34(r31)
    lfs f27, 0x48(r26)
    fcmpo cr0, f27, f0
    bge lbl_8019F4E8
    fneg f27, f27
lbl_8019F4E8:
    lfs f1, 0x4c(r26)
    lfs f0, lbl_8027BDA0(r2)
    fcmpo cr0, f1, f0
    bge lbl_8019F4FC
    fneg f1, f1
lbl_8019F4FC:
    bl tanf
    lfs f2, 0x2c(r31)
    lfs f0, 0x3c(r26)
    lfs f3, 0x34(r31)
    fadds f0, f2, f0
    lfs f2, 0x30(r31)
    fmadds f27, f3, f1, f27
    stfs f0, 0x2c(r31)
    fmuls f27, f27, f2
    lfs f1, 0x2c(r31)
    bl cosf
    fmuls f26, f27, f1
    lfs f1, 0x2c(r31)
    bl sinf
    lfs f8, 0x34(r31)
    fmuls f7, f27, f1
    fneg f6, f26
    lfs f5, 0x24(r26)
    fmuls f2, f8, f29
    fmuls f0, f7, f30
    fmuls f1, f6, f28
    fmadds f4, f26, f31, f2
    fmuls f3, f8, f28
    fmadds f2, f29, f1, f0
    fadds f4, f5, f4
    fmuls f1, f6, f30
    fmuls f0, f7, f28
    stfs f4, 0x40(r31)
    fmadds f3, f31, f3, f2
    fmuls f2, f8, f30
    lfs f4, 0x28(r26)
    fmsubs f0, f29, f1, f0
    fadds f1, f4, f3
    fmadds f0, f31, f2, f0
    stfs f1, 0x44(r31)
    lfs f1, 0x2c(r26)
    fadds f0, f1, f0
    stfs f0, 0x48(r31)
    b lbl_8019F61C
lbl_8019F598:
    clrlwi. r0, r3, 31
    beq lbl_8019F5B0
    lfs f1, 0x30(r31)
    lfs f0, 0x38(r31)
    fsubs f0, f1, f0
    stfs f0, 0x30(r31)
lbl_8019F5B0:
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8019F5EC
    lfs f1, 0x2c(r31)
    lfs f0, 0x3c(r31)
    fmuls f0, f1, f0
    stfs f0, 0x2c(r31)
    lfs f1, 0x30(r31)
    lfs f0, 0x3c(r31)
    fmuls f0, f1, f0
    stfs f0, 0x30(r31)
    lfs f1, 0x34(r31)
    lfs f0, 0x3c(r31)
    fmuls f0, f1, f0
    stfs f0, 0x34(r31)
lbl_8019F5EC:
    lfs f1, 0x40(r31)
    lfs f0, 0x2c(r31)
    fadds f0, f1, f0
    stfs f0, 0x40(r31)
    lfs f1, 0x44(r31)
    lfs f0, 0x30(r31)
    fadds f0, f1, f0
    stfs f0, 0x44(r31)
    lfs f1, 0x48(r31)
    lfs f0, 0x34(r31)
    fadds f0, f1, f0
    stfs f0, 0x48(r31)
lbl_8019F61C:
    lwz r4, 0x4(r31)
    rlwinm. r0, r4, 0, 16, 16
    beq lbl_8019F6B0
    lis r3, lbl_8024AC70@ha
    rlwinm r27, r4, 22, 27, 29
    addi r26, r3, lbl_8024AC70@l
    extrwi r29, r4, 3, 17
    lwzx r0, r26, r27
    cmplwi r0, 0x0
    bne lbl_8019F664
    bl HSD_JObjAlloc
    mr. r30, r3
    beq lbl_8019F664
    mr r4, r30
    addi r3, r29, 0x1
    bl psSetPointJObj
    mr r3, r30
    bl HSD_JObjUnref
lbl_8019F664:
    lwzx r3, r26, r27
    cmplwi r3, 0x0
    beq lbl_8019F6B0
    bl fn_8019F930
    lwzx r3, r26, r27
    lfs f1, 0x40(r31)
    lfs f0, 0x50(r3)
    fsubs f1, f1, f0
    bl HSD_JObjAddTx
    lwzx r3, r26, r27
    lfs f1, 0x44(r31)
    lfs f0, 0x60(r3)
    fsubs f1, f1, f0
    bl HSD_JObjAddTy
    lwzx r3, r26, r27
    lfs f1, 0x48(r31)
    lfs f0, 0x70(r3)
    fsubs f1, f1, f0
    bl HSD_JObjAddTz
lbl_8019F6B0:
    lwz r12, 0x98(r31)
    cmplwi r12, 0x0
    beq lbl_8019F6D0
    mr r3, r31
    mtctr r12
    bctrl
    cmpwi r3, -0x1
    beq lbl_8019F3D4
lbl_8019F6D0:
    mr r3, r31
    bl _psListGetNext
lbl_8019F6D8:
    psq_l f31, 0xb8(r1), 0, 0
    lfd f31, 0xb0(r1)
    psq_l f30, 0xa8(r1), 0, 0
    lfd f30, 0xa0(r1)
    psq_l f29, 0x98(r1), 0, 0
    lfd f29, 0x90(r1)
    psq_l f28, 0x88(r1), 0, 0
    lfd f28, 0x80(r1)
    psq_l f27, 0x78(r1), 0, 0
    lfd f27, 0x70(r1)
    psq_l f26, 0x68(r1), 0, 0
    addi r11, r1, 0x60
    lfd f26, 0x60(r1)
    bl _restgpr_26
    lwz r0, 0xc4(r1)
    mtlr r0
    addi r1, r1, 0xc0
    blr
}

asm void HSD_JObjAddTz() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stfd f31, 0x10(r1)
    psq_st f31, 0x18(r1), 0, 0
    stw r31, 0xc(r1)
    mr. r31, r3
    fmr f31, f1
    bne lbl_8019F754
    la r3, lbl_80276BA0(r13)
    li r4, 0x46b
    la r5, lbl_80276BA8(r13)
    bl __assert
lbl_8019F754:
    lfs f0, 0x40(r31)
    fadds f0, f0, f31
    stfs f0, 0x40(r31)
    lwz r0, 0x14(r31)
    rlwinm. r0, r0, 0, 6, 6
    bne lbl_8019F7B4
    cmplwi r31, 0x0
    beq lbl_8019F7B4
    bne lbl_8019F788
    la r3, lbl_80276BA0(r13)
    li r4, 0x25d
    la r5, lbl_80276BA8(r13)
    bl __assert
lbl_8019F788:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_8019F7A4
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_8019F7A4
    li r3, 0x1
lbl_8019F7A4:
    cmpwi r3, 0x0
    bne lbl_8019F7B4
    mr r3, r31
    bl HSD_JObjSetMtxDirtySub
lbl_8019F7B4:
    psq_l f31, 0x18(r1), 0, 0
    lwz r0, 0x24(r1)
    lfd f31, 0x10(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_JObjAddTy() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stfd f31, 0x10(r1)
    psq_st f31, 0x18(r1), 0, 0
    stw r31, 0xc(r1)
    mr. r31, r3
    fmr f31, f1
    bne lbl_8019F804
    la r3, lbl_80276BA0(r13)
    li r4, 0x460
    la r5, lbl_80276BA8(r13)
    bl __assert
lbl_8019F804:
    lfs f0, 0x3c(r31)
    fadds f0, f0, f31
    stfs f0, 0x3c(r31)
    lwz r0, 0x14(r31)
    rlwinm. r0, r0, 0, 6, 6
    bne lbl_8019F864
    cmplwi r31, 0x0
    beq lbl_8019F864
    bne lbl_8019F838
    la r3, lbl_80276BA0(r13)
    li r4, 0x25d
    la r5, lbl_80276BA8(r13)
    bl __assert
lbl_8019F838:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_8019F854
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_8019F854
    li r3, 0x1
lbl_8019F854:
    cmpwi r3, 0x0
    bne lbl_8019F864
    mr r3, r31
    bl HSD_JObjSetMtxDirtySub
lbl_8019F864:
    psq_l f31, 0x18(r1), 0, 0
    lwz r0, 0x24(r1)
    lfd f31, 0x10(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_JObjAddTx() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stfd f31, 0x10(r1)
    psq_st f31, 0x18(r1), 0, 0
    stw r31, 0xc(r1)
    mr. r31, r3
    fmr f31, f1
    bne lbl_8019F8B4
    la r3, lbl_80276BA0(r13)
    li r4, 0x455
    la r5, lbl_80276BA8(r13)
    bl __assert
lbl_8019F8B4:
    lfs f0, 0x38(r31)
    fadds f0, f0, f31
    stfs f0, 0x38(r31)
    lwz r0, 0x14(r31)
    rlwinm. r0, r0, 0, 6, 6
    bne lbl_8019F914
    cmplwi r31, 0x0
    beq lbl_8019F914
    bne lbl_8019F8E8
    la r3, lbl_80276BA0(r13)
    li r4, 0x25d
    la r5, lbl_80276BA8(r13)
    bl __assert
lbl_8019F8E8:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_8019F904
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_8019F904
    li r3, 0x1
lbl_8019F904:
    cmpwi r3, 0x0
    bne lbl_8019F914
    mr r3, r31
    bl HSD_JObjSetMtxDirtySub
lbl_8019F914:
    psq_l f31, 0x18(r1), 0, 0
    lwz r0, 0x24(r1)
    lfd f31, 0x10(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8019F930() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    beq lbl_8019F98C
    bne lbl_8019F95C
    la r3, lbl_80276BA0(r13)
    li r4, 0x25d
    la r5, lbl_80276BA8(r13)
    bl __assert
lbl_8019F95C:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_8019F978
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_8019F978
    li r3, 0x1
lbl_8019F978:
    cmpwi r3, 0x0
    bne lbl_8019F984
    b lbl_8019F98C
lbl_8019F984:
    mr r3, r31
    bl HSD_JObjSetupMatrixSub
lbl_8019F98C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void U8ClampAdd() {
    nofralloc
    stwu r1, -0x20(r1)
    clrlwi r3, r3, 24
    lis r0, 0x4330
    lfd f3, lbl_8027BDE8(r2)
    stw r3, 0xc(r1)
    lfs f0, lbl_8027BDA0(r2)
    stw r0, 0x8(r1)
    lfd f2, 0x8(r1)
    fsubs f2, f2, f3
    fadds f1, f2, f1
    fcmpo cr0, f1, f0
    bge lbl_8019F9D4
    fmr f1, f0
lbl_8019F9D4:
    lfs f0, lbl_8027BDF8(r2)
    fcmpo cr0, f1, f0
    ble lbl_8019F9E4
    fmr f1, f0
lbl_8019F9E4:
    fctiwz f0, f1
    stfd f0, 0x10(r1)
    lwz r3, 0x14(r1)
    addi r1, r1, 0x20
    blr
}

asm void HSD_MTXSRT() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl HSD_MtxSRT
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void setJObj() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    beq lbl_8019FA6C
    cmplwi r4, 0x0
    stw r4, 0x10(r3)
    beq lbl_8019FA6C
    beq lbl_8019FA6C
    lhz r3, 0x4(r4)
    addi r0, r3, 0x1
    sth r0, 0x4(r4)
    lhz r0, 0x4(r4)
    cmplwi r0, 0xffff
    bne lbl_8019FA6C
    lis r3, lbl_80218800@ha
    lis r5, lbl_8021880C@ha
    addi r3, r3, lbl_80218800@l
    li r4, 0x5d
    addi r5, r5, lbl_8021880C@l
    bl __assert
lbl_8019FA6C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void _psListGetNext() {
    nofralloc
    lwz r3, 0x0(r3)
    blr
}

asm void psInterpretParticles() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r11, r1, 0x20
    bl _savegpr_27
    mr r27, r3
    li r28, 0x0
lbl_8019FAA0:
    rlwinm. r0, r27, 0, 15, 15
    bne lbl_8019FB34
    mr r3, r28
    li r29, 0x0
    bl _psListGetFirst
    mr r31, r3
    b lbl_8019FB2C
lbl_8019FABC:
    lwz r30, 0x0(r31)
    mr r3, r31
    mr r4, r29
    bl psInterpretParticle0
    cmplwi r30, 0x0
    beq lbl_8019FB28
    lwz r0, 0x0(r31)
    cmplw r0, r30
    bne lbl_8019FAE8
    mr r29, r31
    b lbl_8019FB28
lbl_8019FAE8:
    cmplw r3, r30
    beq lbl_8019FB28
    lis r4, lbl_80218834@ha
    mr r29, r3
    addi r31, r4, lbl_80218834@l
    b lbl_8019FB1C
lbl_8019FB00:
    cmplwi r29, 0x0
    bne lbl_8019FB18
    mr r3, r31
    li r4, 0x703
    la r5, lbl_80276BB0(r13)
    bl __assert
lbl_8019FB18:
    lwz r29, 0x0(r29)
lbl_8019FB1C:
    lwz r0, 0x0(r29)
    cmplw r0, r30
    bne lbl_8019FB00
lbl_8019FB28:
    mr r31, r30
lbl_8019FB2C:
    cmplwi r31, 0x0
    bne lbl_8019FABC
lbl_8019FB34:
    addi r28, r28, 0x1
    srwi r27, r27, 1
    cmpwi r28, 0x10
    blt lbl_8019FAA0
    addi r11, r1, 0x20
    bl _restgpr_27
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

#else
/* RKO (03/10/26 18:21) — T5.52: C del port de los auxiliares del intérprete de partículas, desde el asm de GNT4 (todo
 * salvo psInterpretParticle0, que va aparte): posición del generador desde su JObj, lectura de floats y tiempos del
 * programa, giro aleatorio de la dirección (modifyDir/modifyDirGenBase), velocidad y fuerza hacia un JObj, los inline de
 * JObj que MWCC emitió aquí (AddTx/Ty/Tz, SetupMatrix, Ref), U8ClampAdd y el bucle por frame psInterpretParticles.
 * Los structs son vistas parciales locales (solo los campos que tocan estas funciones; offsets sacados del asm). Si
 * include/sysdolphin/particle.h llega a definir los de verdad, se pueden sustituir. */
#include "game/sdk.h"
#include "guest/ppcfp.h"
/* RKO (22/10/26 11:12) — T5.73: la libm de MSL (port/src/os/msl_math.c), no la del host */
f64 msl_sin(f64 x);
f64 msl_cos(f64 x);
f64 msl_tan(f64 x);
f64 msl_atan2(f64 y, f64 x);
#include "sysdolphin/jobj.h"

/* RKO (03/10/26 18:21) — T5.52: AppSRT (psappsrt.c): transformación que un generador comparte con sus partículas */
typedef struct DISC_STRUCT PsiAppSRT {
    DISC_PTR(struct PsiAppSRT) next;  /* 0x00 */
    gmem_u32 gen;                     /* 0x04 generador dueño (se compara con el que llama) */
    HSD_Vec3 translate;               /* 0x08 */
    f32 rotate[4];                    /* 0x14 (x, y, z: HSD_MtxGetRotation) */
    HSD_Vec3 scale;                   /* 0x24 */
    /* RKO (03/10/26 19:02) — T5.52: ampliado para psInterpretParticle0 (comandos 0xB2 y 0xF5) */
    u8 pad30[0x34 - 0x30];            /* 0x30 */
    f32 mtx[12];                      /* 0x34 HSD_MTXSRT(escala, giro, traslación) */
    u8 pad64[0x72 - 0x64];            /* 0x64 */
    u8 fixed;                         /* 0x72 0: el comando 0xB2 aplica la transformación; 0xF5 lo pone a 0 */
    u8 pad73;                         /* 0x73 */
} PsiAppSRT;
GMEM_ASSERT_SIZE(PsiAppSRT, 0x74);

/* RKO (03/10/26 18:21) — T5.52: generador (generator.c), vista parcial hasta +0x58 */
typedef struct DISC_STRUCT PsiGenerator {
    DISC_PTR(struct PsiGenerator) next; /* 0x00 */
    u32 kind;                           /* 0x04 bit 0x800: no sigue al JObj */
    u8 pad08[0x10 - 0x08];
    DISC_PTR(HSD_JObj) jobj;            /* 0x10 */
    u16 pad14;                          /* 0x14 */
    u16 flags;                          /* 0x16 0x100 sigue al JObj · 0x200 posición · 0x800/0x1000/0x2000 AppSRT
                                         * traslación/escala/rotación */
    u8 pad18[0x1C - 0x18];
    /* RKO (03/10/26 19:02) — T5.52: ampliado hasta +0x64 para psInterpretParticle0 (nombres como en generator.c) */
    u16 id;                             /* 0x1C familia */
    u8 pad1E[0x24 - 0x1E];
    HSD_Vec3 pos;                       /* 0x24 */
    HSD_Vec3 dir;                       /* 0x30 dirección base de las partículas */
    f32 grav;                           /* 0x3C (kind 0x4 de la partícula: se suma a su +0x2C) */
    u8 pad40[0x48 - 0x40];
    f32 radius;                         /* 0x48 */
    f32 angle;                          /* 0x4C */
    u32 nchild;                         /* 0x50 partículas hijas vivas */
    DISC_PTR(PsiAppSRT) appsrt;         /* 0x54 */
    gmem_u32 userfunc;                  /* 0x58 tabla: +0x4 al morir una partícula (p), +0x8 comando 0xEC (p, i, v) */
    u8 pad5C[0x60 - 0x5C];
    f32 aux0;                           /* 0x60 (kind 0x4 de la partícula: se suma a su +0x34) */
} PsiGenerator;
GMEM_ASSERT_SIZE(PsiGenerator, 0x64);

/* RKO (03/10/26 19:02) — T5.52: partícula (particle.c), completa (0x9C B) para psInterpretParticle0. Los «_n» son
 * duraciones de una interpolación y los «_left», los frames que le quedan; los «_tgt», el valor final. */
typedef struct DISC_STRUCT PsiParticle {
    DISC_PTR(struct PsiParticle) next;  /* 0x00 lista de la que cuelga (_psListGetFirst/_psListGetNext) */
    u32 kind;                           /* 0x04 */
    u8 bank;                            /* 0x08 banco de datos */
    u8 tex_group;                       /* 0x09 grupo de texturas del banco */
    u8 pose;                            /* 0x0A imagen del grupo */
    u8 palette;                         /* 0x0B */
    u16 size_n;                         /* 0x0C */
    u16 prim_n;                         /* 0x0E */
    u16 env_n;                          /* 0x10 */
    u8 prim[4];                         /* 0x12 RGBA */
    u8 env[4];                          /* 0x16 RGBA */
    u16 cmd_wait;                       /* 0x1A frames hasta el siguiente comando (0: sin programa) */
    u8 loop_n;                          /* 0x1C vueltas que quedan del bucle 0xFA/0xFB */
    u8 link;                            /* 0x1D lista (0-15) */
    u16 id;                             /* 0x1E familia */
    gmem_u32 cmd_list;                  /* 0x20 programa */
    u16 cmd_ptr;                        /* 0x24 desplazamiento del siguiente comando */
    u16 cmd_mark;                       /* 0x26 marca de 0xFC/0xFD */
    u16 loop_ptr;                       /* 0x28 inicio del bucle 0xFA/0xFB */
    u16 life;                           /* 0x2A */
    HSD_Vec3 vel;                       /* 0x2C */
    f32 grav;                           /* 0x38 */
    f32 fric;                           /* 0x3C */
    HSD_Vec3 pos;                       /* 0x40 */
    f32 size;                           /* 0x4C */
    f32 rotate;                         /* 0x50 */
    u16 alpha_n;                        /* 0x54 */
    u8 u56;                             /* 0x56 */
    u8 alpha[2];                        /* 0x57 */
    u8 pnt_base;                        /* 0x59 base de los índices de JObj de anclaje */
    u16 u80_n;                          /* 0x5A interpolación de u80[0-1] */
    u16 u82_n;                          /* 0x5C interpolación de u80[2-3] */
    u16 rot_n;                          /* 0x5E */
    f32 size_tgt;                       /* 0x60 */
    f32 rot_vel;                        /* 0x64 */
    f32 rot_acc;                        /* 0x68 */
    u16 prim_left;                      /* 0x6C */
    u16 env_left;                       /* 0x6E */
    u8 prim_tgt[4];                     /* 0x70 */
    u8 env_tgt[4];                      /* 0x74 */
    u16 u80_left;                       /* 0x78 */
    u16 u82_left;                       /* 0x7A */
    u16 alpha_left;                     /* 0x7C */
    u8 alpha_tgt[2];                    /* 0x7E */
    u8 u80[4];                          /* 0x80 */
    u8 u84[4];                          /* 0x84 valores finales de u80 */
    f32 u88;                            /* 0x88 */
    DISC_PTR(PsiGenerator) gen;         /* 0x8C */
    DISC_PTR(PsiAppSRT) appsrt;         /* 0x90 */
    gmem_u32 user;                      /* 0x94 f32[] del comando 0xEC si el generador no tiene función */
    gmem_u32 callback;                  /* 0x98 s32 (*)(PsiParticle*) por frame; -1 = matarla */
} PsiParticle;
GMEM_ASSERT_SIZE(PsiParticle, 0x9C);

extern const gf64 lbl_8027BD98; /* FLT_MIN en doble: umbral del divisor de atan2 */
extern const gf32 lbl_8027BDA0; /* 0.0f */
extern const gf32 lbl_8027BDA4; /* π/2 */
extern const gf32 lbl_8027BDA8; /* -π/2 */
extern const gf64 lbl_8027BDB0; /* 0.5 (sqrtf en línea) */
extern const gf64 lbl_8027BDB8; /* 3.0 (sqrtf en línea) */
extern const gf64 lbl_8027BDC0; /* 2.0 */
extern const gf64 lbl_8027BDC8; /* π */
extern const gf32 lbl_8027BDF8; /* 255.0f */
extern u8 lbl_80277820[8];      /* .sbss: hueco alineado de getFloat */
extern char lbl_80276BA0[7];    /* "jobj.h" */
extern char lbl_80276BA8[5];    /* "jobj" */
extern char lbl_80276BB0[7];    /* "lastPP" */
extern char lbl_80218800[9];    /* "object.h" */
extern char lbl_8021880C[];     /* "HSD_OBJ(o)->ref_count != HSD_OBJ_NOREF" */
extern char lbl_80218834[14];   /* "psinterpret.c" */

void __assert(char* file, int line, char* cond);
f32 HSD_Randf(void);
void HSD_JObjSetupMatrixSub(HSD_JObj* jobj);
void HSD_JObjSetMtxDirtySub(HSD_JObj* jobj);
void HSD_MtxGetRotation(const f32* m, void* rot);
void HSD_MtxGetScale(const f32* m, void* scale);
void HSD_MtxSRT(f32* m, HSD_Vec3* vs, HSD_Vec3* vr, HSD_Vec3* vt, HSD_Vec3* sv);
PsiParticle* _psListGetFirst(s32 idx);
PsiParticle* psInterpretParticle0(PsiParticle* p, PsiParticle* prev);

/* RKO (03/10/26 19:03) — T5.52: lo que usa psInterpretParticle0 de otras TU y de .sdata2/.bss */
#include "guest/ppcint.h"
extern gu32 lbl_8024A670[];     /* por banco: +0x000 tabla de remapeo de ids (psInitDataBank) */
extern gu32 lbl_8024A870[];     /* = lbl_8024A670 + 0x200: tabla de grupos de texturas de cada banco */
extern gu32 lbl_8024AC70[];     /* JObj de anclaje [8] (psSetPointJObj) */
extern gu32 lbl_80277810;       /* tabla de callbacks de partícula (comando 0xE1, índice 1-n) */
extern const gf32 lbl_8027BDD0; /* 1.0f */
extern const gf32 lbl_8027BDD4; /* 100.0f */
extern const gf32 lbl_8027BDD8; /* 2.0f */
extern const gf32 lbl_8027BDDC; /* 1e-10f */
extern const gf32 lbl_8027BDE0; /* 0.5f */
extern const gf32 lbl_8027BDE4; /* -1.0f */
PsiParticle* psGenerateParticleID0(PsiParticle* after, s32 link, s32 bank, s32 id, s32 interpret);
PsiGenerator* psCreateGeneratorID(s32 link, s32 bank, s32 id);
void psAttachParticleAppSRT(PsiParticle* pp, PsiAppSRT* srt);
void psChangeParticleAppSRT(PsiParticle* pp, PsiAppSRT* srt);
void psAttachGeneratorAppSRT(PsiGenerator* gp, PsiAppSRT* srt);
void psChangeGeneratorAppSRT(PsiGenerator* gp, PsiAppSRT* srt);
s32 psRemoveParticleAppSRT(PsiParticle* pp);
void psDeletePntJObjwithParticle(PsiParticle* pp);
void _psListDelete(PsiParticle* pp, PsiParticle* prev);
void psSetPointJObj(s32 idx, HSD_JObj* jobj);

/* RKO (03/10/26 18:21) — T5.52: inline HSD_JObjSetupMatrix de jobj.h (el assert de la línea 0x25D es inalcanzable:
 * va detrás del test de NULL) */
static void psi_jobj_setup_matrix(HSD_JObj* jobj) {
    u32 f;

    if (jobj == NULL) return;
    f = jobj->flags;
    if (!(f & 0x800000) && (f & 0x40)) HSD_JObjSetupMatrixSub(jobj);
}

/* RKO (03/10/26 18:21) — T5.52: inline HSD_JObjSetMtxDirty de jobj.h: marca la matriz sucia salvo que ya lo esté */
static void psi_jobj_set_mtx_dirty(HSD_JObj* jobj) {
    u32 f;

    if (jobj == NULL) return;
    f = jobj->flags;
    if (!(!(f & 0x800000) && (f & 0x40))) HSD_JObjSetMtxDirtySub(jobj);
}

/* RKO (03/10/26 18:21) — T5.52: sqrtf en línea de MSL: frsqrte + 3 pasos de Newton en doble,
 * e = (0.5·e)·-(x·e² - 3) con fnmsub (un redondeo; el NaN no cambia de signo), y frsp(x·e). Con x ≤ 0 o NaN, x. */
static f32 psi_sqrtf(f32 x) {
    f64 e, t, h;
    int i;

    if (!(x > lbl_8027BDA0.v)) return x;
    e = PPC_FRSQRTE(x);
    for (i = 0; i < 3; i++) {
        t = e * e;
        h = lbl_8027BDB0.v * e;
        t = PPC_FMSUB(x, t, lbl_8027BDB8.v);
        if (!isnan(t)) t = -t;
        e = h * t;
    }
    return PPC_FRSP((f64)x * e);
}

/* RKO (03/10/26 18:21) — T5.52: atan2(y, x) redondeado a float; con |x| < FLT_MIN (en doble), ±π/2 según el signo de
 * y (y ≥ 0; NaN → -π/2). Un x NaN va a atan2. */
static f32 psi_atan2(f32 y, f32 x) {
    if (fabs((f64)x) < lbl_8027BD98.v) return y >= lbl_8027BDA0.v ? lbl_8027BDA4.v : lbl_8027BDA8.v;
    return PPC_FRSP(msl_atan2(y, x));
}

/* RKO (03/10/26 18:21) — T5.52: final común de modifyDir y modifyDirGenBase: un vector de longitud len que se abre
 * `angle` respecto del eje (cono) con un acimut aleatorio 2π·HSD_Randf(), girado a la base del eje (s1/c1: giro en X,
 * s2/c2: en Y). Llamadas en el orden del asm: HSD_Randf, sin(angle), cos(φ), sin(φ), cos(angle). */
static void psi_cone_dir(PsiParticle* p, f32 angle, f32 len, f32 s1, f32 c1, f32 s2, f32 c2) {
    f32 phi, r, a, b, h, na, y0, z0;

    phi = PPC_FRSP(lbl_8027BDC0.v * (lbl_8027BDC8.v * (f64)HSD_Randf()));
    r = len * PPC_FRSP(msl_sin(angle));
    a = r * PPC_FRSP(msl_cos(phi));
    b = r * PPC_FRSP(msl_sin(phi));
    h = len * PPC_FRSP(msl_cos(angle));
    na = -a;
    y0 = PPC_FMADDS(s2, na * s1, b * c1);
    z0 = PPC_FMSUBS(s2, na * c1, b * s1);
    p->vel.x = PPC_FMADDS(a, c2, h * s2);
    p->vel.y = PPC_FMADDS(c2, h * s1, y0);
    p->vel.z = PPC_FMADDS(c2, h * c1, z0);
}

/* RKO (03/10/26 18:21) — T5.52: el generador sigue a su JObj (flags 0x100, salvo kind 0x800): posición (0x200) y, si
 * su AppSRT es suya, traslación (0x800) y escala (0x1000) desde la matriz del JObj; la rotación (0x2000) se saca sin
 * comprobar el AppSRT (como el asm: con AppSRT NULL escribe en 0x14). gen->jobj, gen->appsrt y los flags se releen en
 * cada paso, como el asm. */
void genPosUpdate(PsiGenerator* gen) {
    PsiAppSRT* srt;
    HSD_JObj* jobj;

    if (gen == NULL || (gen->kind & 0x800) || !(gen->flags & 0x100)) return;
    jobj = DP(HSD_JObj, gen->jobj);
    if (jobj == NULL) return;
    psi_jobj_setup_matrix(jobj);
    if (gen->flags & 0x200) {
        gen->pos.x = DP(HSD_JObj, gen->jobj)->mtx[3];
        gen->pos.y = DP(HSD_JObj, gen->jobj)->mtx[7];
        gen->pos.z = DP(HSD_JObj, gen->jobj)->mtx[11];
    }
    if (gen->flags & 0x800) {
        srt = DP(PsiAppSRT, gen->appsrt);
        if (srt != NULL && srt->gen == GA_RAW(gen)) {
            srt->translate.x = DP(HSD_JObj, gen->jobj)->mtx[3];
            DP(PsiAppSRT, gen->appsrt)->translate.y = DP(HSD_JObj, gen->jobj)->mtx[7];
            DP(PsiAppSRT, gen->appsrt)->translate.z = DP(HSD_JObj, gen->jobj)->mtx[11];
        }
    }
    if (gen->flags & 0x1000) {
        srt = DP(PsiAppSRT, gen->appsrt);
        if (srt != NULL && srt->gen == GA_RAW(gen)) {
            HSD_MtxGetScale(GP_RAW(const f32, gen->jobj + 0x44), GP_RAW(void, GA_RAW(srt) + 0x24));
        }
    }
    if (gen->flags & 0x2000) {
        HSD_MtxGetRotation(GP_RAW(const f32, gen->jobj + 0x44), GP_RAW(void, gen->appsrt + 0x14));
    }
}

/* RKO (03/10/26 18:21) — T5.52: float big-endian del programa (sin alinear): se copia byte a byte al hueco de .sbss y
 * de ahí, tal cual (lfs/stfs no cambian los bits), a *out. Devuelve el puntero tras el float. */
u8* getFloat(u8* p, gf32* out) {
    lbl_80277820[0] = p[0];
    lbl_80277820[1] = p[1];
    lbl_80277820[2] = p[2];
    lbl_80277820[3] = p[3];
    ((gu32*)out)->v = ((gu32*)lbl_80277820)->v;
    return p + 4;
}

/* RKO (03/10/26 18:21) — T5.52: tiempo del programa: un byte; con el bit 0x80, 15 bits ((b & 0x7F) << 8 | siguiente).
 * Se escribe y se relee *out como el asm. Devuelve el puntero tras el tiempo. */
u8* getTime(u8* p, gu16* out) {
    u16 t;

    out->v = *p++;
    t = out->v;
    if (!(t & 0x80)) return p;
    out->v = (u16)(((t << 8) & 0x7F00) + *p);
    return p + 1;
}

/* RKO (03/10/26 18:21) — T5.52: dirección nueva en un cono de semiángulo `angle` alrededor de la dirección base del
 * generador desplazada (ox, oy, oz), con el módulo de la velocidad actual (x² + y² y luego + z², en fadds). */
void modifyDirGenBase(PsiParticle* p, f32 angle, f32 ox, f32 oy, f32 oz) {
    PsiGenerator* g = DP(PsiGenerator, p->gen);
    f32 z, x, y, t, s1, c1, s2, c2, vx, vy, vz, len;

    z = g->dir.z + oz;
    x = g->dir.x + ox;
    y = g->dir.y + oy;
    t = psi_atan2(y, z);
    s1 = PPC_FRSP(msl_sin(t));
    c1 = PPC_FRSP(msl_cos(t));
    t = psi_atan2(x, PPC_FMADDS(y, s1, z * c1));
    s2 = PPC_FRSP(msl_sin(t));
    c2 = PPC_FRSP(msl_cos(t));
    vx = p->vel.x;
    vy = p->vel.y;
    vz = p->vel.z;
    len = vz * vz + (vx * vx + vy * vy);
    len = psi_sqrtf(len);
    psi_cone_dir(p, angle, len, s1, c1, s2, c2);
}

/* RKO (03/10/26 18:21) — T5.52: como modifyDirGenBase, pero alrededor de la velocidad actual de la partícula (leída una
 * vez al principio) y con el módulo en fmadds (z·z + (x·x + y²)). */
void modifyDir(PsiParticle* p, f32 angle) {
    f32 z, x, y, t, s1, c1, s2, c2, len;

    z = p->vel.z;
    x = p->vel.x;
    y = p->vel.y;
    t = psi_atan2(y, z);
    s1 = PPC_FRSP(msl_sin(t));
    c1 = PPC_FRSP(msl_cos(t));
    t = psi_atan2(x, PPC_FMADDS(y, s1, z * c1));
    s2 = PPC_FRSP(msl_sin(t));
    c2 = PPC_FRSP(msl_cos(t));
    len = PPC_FMADDS(z, z, PPC_FMADDS(x, x, y * y));
    len = psi_sqrtf(len);
    psi_cone_dir(p, angle, len, s1, c1, s2, c2);
}

/* RKO (03/10/26 18:21) — T5.52: apunta la velocidad hacia la posición del JObj conservando su módulo. Sin hacer nada si
 * la distancia² es exactamente 0 (fcmpu: un NaN sigue). */
void setVelToJObj(PsiParticle* p, HSD_JObj* jobj) {
    f32 v2, dx, dy, dz, d2, speed, k;

    if (jobj == NULL) return;
    psi_jobj_setup_matrix(jobj);
    v2 = p->vel.z * p->vel.z + (p->vel.x * p->vel.x + p->vel.y * p->vel.y);
    dx = jobj->mtx[3] - p->pos.x;
    dy = jobj->mtx[7] - p->pos.y;
    dz = jobj->mtx[11] - p->pos.z;
    speed = psi_sqrtf(v2);
    d2 = PPC_FMADDS(dz, dz, PPC_FMADDS(dx, dx, dy * dy));
    if (lbl_8027BDA0.v == d2) return;
    k = speed / psi_sqrtf(d2);
    p->vel.x = dx * k;
    p->vel.y = dy * k;
    p->vel.z = dz * k;
}

/* RKO (03/10/26 18:21) — T5.52: atracción hacia el JObj: 0 sin JObj o con radio < 0 (un NaN sigue); 1 si ya está dentro
 * del radio (d² ≤ r²); si no, vel += (force / d²)·d (sin nada con d² exactamente 0) y 0. */
s32 applyForceJObj(PsiParticle* p, HSD_JObj* jobj, f32 force, f32 radius) {
    f32 r2, dx, dy, dz, d2, k;

    if (jobj == NULL || radius < lbl_8027BDA0.v) return 0;
    psi_jobj_setup_matrix(jobj);
    r2 = radius * radius;
    dy = jobj->mtx[7] - p->pos.y;
    dx = jobj->mtx[3] - p->pos.x;
    dz = jobj->mtx[11] - p->pos.z;
    d2 = PPC_FMADDS(dz, dz, PPC_FMADDS(dx, dx, dy * dy));
    if (d2 <= r2) return 1;
    if (lbl_8027BDA0.v == d2) return 0;
    k = force / d2;
    p->vel.x = PPC_FMADDS(k, dx, p->vel.x);
    p->vel.y = PPC_FMADDS(k, dy, p->vel.y);
    p->vel.z = PPC_FMADDS(k, dz, p->vel.z);
    return 0;
}

/* RKO (03/10/26 18:21) — T5.52: inline HSD_JObjAddTz/Ty/Tx de jobj.h (sí con su assert de jobj NULL, que es
 * alcanzable) y matriz sucia salvo con JOBJ_MTX_INDEP_SRT (0x02000000) */
void HSD_JObjAddTz(HSD_JObj* jobj, f32 z) {
    if (jobj == NULL) __assert(lbl_80276BA0, 0x46B, lbl_80276BA8);
    jobj->translate.z = jobj->translate.z + z;
    if (!(jobj->flags & 0x02000000)) psi_jobj_set_mtx_dirty(jobj);
}

void HSD_JObjAddTy(HSD_JObj* jobj, f32 y) {
    if (jobj == NULL) __assert(lbl_80276BA0, 0x460, lbl_80276BA8);
    jobj->translate.y = jobj->translate.y + y;
    if (!(jobj->flags & 0x02000000)) psi_jobj_set_mtx_dirty(jobj);
}

void HSD_JObjAddTx(HSD_JObj* jobj, f32 x) {
    if (jobj == NULL) __assert(lbl_80276BA0, 0x455, lbl_80276BA8);
    jobj->translate.x = jobj->translate.x + x;
    if (!(jobj->flags & 0x02000000)) psi_jobj_set_mtx_dirty(jobj);
}

/* RKO (03/10/26 18:21) — T5.52: HSD_JObjSetupMatrix fuera de línea */
void fn_8019F930(HSD_JObj* jobj) { psi_jobj_setup_matrix(jobj); }

/* RKO (03/10/26 18:21) — T5.52: canal de color u8 + delta en float, saturado a [0, 255] (un NaN pasa) y truncado */
s32 U8ClampAdd(u8 v, f32 add) {
    f32 r = (f32)v + add;

    if (r < lbl_8027BDA0.v) r = lbl_8027BDA0.v;
    if (r > lbl_8027BDF8.v) r = lbl_8027BDF8.v;
    return PPC_FCTIWZ(r);
}

void HSD_MTXSRT(f32* m, HSD_Vec3* vs, HSD_Vec3* vr, HSD_Vec3* vt, HSD_Vec3* sv) { HSD_MtxSRT(m, vs, vr, vt, sv); }

/* RKO (03/10/26 18:21) — T5.52: engancha el JObj al generador y le suma una referencia (inline HSD_JObjRef: assert
 * si el contador llega a HSD_OBJ_NOREF) */
void setJObj(PsiGenerator* gen, HSD_JObj* jobj) {
    if (gen == NULL) return;
    DP_SET(gen->jobj, jobj);
    if (jobj == NULL) return;
    jobj->object.ref_count++;
    if (jobj->object.ref_count == HSD_OBJ_NOREF) __assert(lbl_80218800, 0x5D, lbl_8021880C);
}

PsiParticle* _psListGetNext(PsiParticle* p) { return GP_RAW(PsiParticle, p->next); }

/* RKO (03/10/26 19:06) — T5.52: auxiliares de psInterpretParticle0 (código que el asm repite en varios comandos).
 * Campos por desplazamiento (PSI_F32/PSI_U16) donde el asm pasa su dirección a getFloat/getTime: en un DISC_STRUCT no
 * se puede tomar la dirección de un escalar. */
#define PSI_F32(p, off) GP_RAW(gf32, GA_RAW(p) + (off))
#define PSI_U16(p, off) GP_RAW(gu16, GA_RAW(p) + (off))

/* byte con signo del programa ×2, en float (extsb, slwi 1 y conversión exacta) */
static f32 psi_s8x2(u8 b) { return (f32)((s32)(s8)b * 2); }

/* paso de una interpolación de u8 en 16.16: k = (frames que quedan << 16) / duración (divw), y el valor actual es
 * tgt + k·(cur - tgt) con mullw/add en 32 bits y srawi 16 */
static s32 psi_lerp_k(u16 left, u16 n) { return PPC_DIVW((s32)((u32)left << 16), (s32)n); }

static u8 psi_lerp8(u8 cur, u8 tgt, s32 k) {
    s32 v = (s32)((u32)tgt << 16) + k * ((s32)cur - (s32)tgt);

    return (u8)(v >> 16);
}

/* los 4 canales de un color (cur = +0x12 o +0x16, tgt = +0x70 o +0x74) */
static void psi_lerp_col(PsiParticle* p, u32 cur, u32 tgt, s32 k) {
    u8* c = GP_RAW(u8, GA_RAW(p) + cur);
    u8* t = GP_RAW(u8, GA_RAW(p) + tgt);
    int i;

    for (i = 0; i < 4; i++) c[i] = psi_lerp8(c[i], t[i], k);
}

/* copia de los 4 bytes de un color (el asm, con lwz/stw o byte a byte) */
static void psi_copy4(PsiParticle* p, u32 dst, u32 src) {
    u8* d = GP_RAW(u8, GA_RAW(p) + dst);
    u8* s = GP_RAW(u8, GA_RAW(p) + src);

    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

/* color final aleatorio (0xBA/0xBB): tgt[i] = U8ClampAdd(tgt[i], 2·(s8)cp[i]·HSD_Randf()) */
static void psi_rand_col(PsiParticle* p, u8* cp, u32 tgt) {
    u8* t = GP_RAW(u8, GA_RAW(p) + tgt);
    int i;
    f32 r;

    for (i = 0; i < 4; i++) {
        r = HSD_Randf();
        t[i] = (u8)U8ClampAdd(t[i], psi_s8x2(cp[i]) * r);
    }
}

/* la imagen `pose` del grupo de texturas existe → kind |= 0x400. Como el asm: sin comprobar la tabla del banco, y el
 * grupo se descarta si es 0 o 0xFFFFFFE8 (addic. de +0x18) */
static void psi_tex_check(PsiParticle* p) {
    u32 grp = DP(gu32, lbl_8024A870[p->bank].v + (u32)p->tex_group * 4)->v;

    if (grp == 0 || (u32)(grp + 0x18) == 0) return;
    if (DP(gu32, grp + 0x18 + (u32)p->pose * 4)->v == 0) return;
    p->kind |= 0x400;
}

/* id de programa a través de la tabla de remapeo del banco (si la hay) */
static u32 psi_remap(PsiParticle* p, u32 id) {
    u32 tbl = lbl_8024A670[p->bank].v;

    if (tbl != 0) id = DP(gu32, tbl + id * 4)->v;
    return id;
}

static void psi_copy_pos(PsiParticle* d, PsiParticle* s) {
    d->pos.x = s->pos.x;
    d->pos.y = s->pos.y;
    d->pos.z = s->pos.z;
}

/* hija recién creada: familia, generador (que cuenta una hija más) y AppSRT de la madre (Change si el generador
 * tiene el 0x2000; si no, Attach). Con always, también sin AppSRT en la madre (0xA4/0xF1). */
static void psi_child(PsiParticle* p, PsiParticle* ch, int always) {
    PsiGenerator* g;

    ch->id = p->id;
    ch->gen = p->gen;
    g = DP(PsiGenerator, p->gen);
    if (g != NULL) g->nchild = g->nchild + 1;
    if (!always && p->appsrt == 0) return;
    g = DP(PsiGenerator, p->gen);
    if (g != NULL && (g->flags & 0x2000)) {
        psChangeParticleAppSRT(ch, GP_RAW(PsiAppSRT, p->appsrt));
    } else {
        psAttachParticleAppSRT(ch, GP_RAW(PsiAppSRT, p->appsrt));
    }
}

/* generador recién creado (0xA5/0xEF/0xF0): familia, JObj del generador de la partícula y su AppSRT */
static void psi_gen_attach(PsiParticle* p, PsiGenerator* g) {
    PsiGenerator* pg;

    g->id = p->id;
    pg = DP(PsiGenerator, p->gen);
    if (pg != NULL) setJObj(g, GP_RAW(HSD_JObj, pg->jobj));
    if (p->appsrt == 0) return;
    pg = DP(PsiGenerator, p->gen);
    if (pg != NULL && (pg->flags & 0x2000)) {
        psChangeGeneratorAppSRT(g, GP_RAW(PsiAppSRT, p->appsrt));
    } else {
        psAttachGeneratorAppSRT(g, GP_RAW(PsiAppSRT, p->appsrt));
    }
}

/* posición del generador nuevo: la de la partícula, pasada al espacio de su AppSRT. Si el generador ya tiene la
 * misma AppSRT, nada más; si la suya es otra, se le copia la traslación de la de la partícula (palabras, lwz/stw); si
 * la partícula no tiene, la traslación del generador es su posición. Después, si las dos AppSRT difieren, se pasa de
 * una a otra (genPosUpdate de los dueños; cada campo se relee como el asm). */
static void psi_gen_place(PsiParticle* p, PsiGenerator* g) {
    u32 gs, ps, w0, w1;

    if (p->appsrt != 0) {
        if (g->appsrt != 0) {
            g->pos.x = p->pos.x;
            g->pos.y = p->pos.y;
            g->pos.z = p->pos.z;
            gs = g->appsrt;
            ps = p->appsrt;
            if (gs != ps) {
                w0 = DP(gu32, ps + 0x8)->v;
                w1 = DP(gu32, ps + 0xC)->v;
                DP(gu32, gs + 0x8)->v = w0;
                DP(gu32, gs + 0xC)->v = w1;
                DP(gu32, gs + 0x10)->v = DP(gu32, ps + 0x10)->v;
            }
        }
    } else if (g->appsrt != 0) {
        DP(PsiAppSRT, g->appsrt)->translate.x = p->pos.x;
        DP(PsiAppSRT, g->appsrt)->translate.y = p->pos.y;
        DP(PsiAppSRT, g->appsrt)->translate.z = p->pos.z;
        g->pos.x = p->pos.x;
        g->pos.y = p->pos.y;
        g->pos.z = p->pos.z;
    } else {
        g->pos.x = p->pos.x;
        g->pos.y = p->pos.y;
        g->pos.z = p->pos.z;
    }
    if (g->appsrt == p->appsrt) return;
    if (p->appsrt == 0) {
        if (g->appsrt == 0) return;
        genPosUpdate(g);
        g->pos.x = g->pos.x - DP(PsiAppSRT, g->appsrt)->translate.x;
        g->pos.y = g->pos.y - DP(PsiAppSRT, g->appsrt)->translate.y;
        g->pos.z = g->pos.z - DP(PsiAppSRT, g->appsrt)->translate.z;
        return;
    }
    genPosUpdate(DP(PsiGenerator, DP(PsiAppSRT, p->appsrt)->gen));
    if (g->appsrt != 0) {
        genPosUpdate(g);
        g->pos.x = g->pos.x + (DP(PsiAppSRT, p->appsrt)->translate.x - DP(PsiAppSRT, g->appsrt)->translate.x);
        g->pos.y = g->pos.y + (DP(PsiAppSRT, p->appsrt)->translate.y - DP(PsiAppSRT, g->appsrt)->translate.y);
        g->pos.z = g->pos.z + (DP(PsiAppSRT, p->appsrt)->translate.z - DP(PsiAppSRT, g->appsrt)->translate.z);
    } else {
        g->pos.x = g->pos.x + DP(PsiAppSRT, p->appsrt)->translate.x;
        g->pos.y = g->pos.y + DP(PsiAppSRT, p->appsrt)->translate.y;
        g->pos.z = g->pos.z + DP(PsiAppSRT, p->appsrt)->translate.z;
    }
}

/* RKO (03/10/26 19:06) — T5.52: psInterpretParticle0, un frame de una partícula, desde el asm de GNT4.
 * 1) Pausada (kind 0x800): solo devuelve la siguiente.
 * 2) Interpolaciones en curso: tamaño (+0x0C → +0x60), colores (+0x0E/+0x10: al acabar, el final), +0x80 (dos
 *    mitades), alfa (+0x54) y giro (+0x5E: con aceleración +0x68, velocidad que crece hacia su signo; sin ella, hacia
 *    +0x64).
 * 3) Programa: si cmd_wait llega a 0, se ejecutan comandos desde cmd_list + cmd_ptr hasta uno que espere.
 *    - c < 0x80: espera c & 0x1F frames (con 0x20, 13 bits con el byte siguiente); con 0x40, imagen = byte siguiente.
 *    - c ≥ 0x80: un comando (0x80-0x9F por grupos de 8 con bits x/y/z; 0xC0/0xD0 por grupos de 16 con bits RGBA). Los
 *      floats van sin alinear (getFloat) y los tiempos en 1 o 2 bytes (getTime). Los que crean partículas hijas las
 *      interpretan en el acto (recursión con prev = la madre). 0xA7, 0xB8 y 0xFE/0xFF la matan (vida 1 y sin
 *      esperar).
 * 4) Vida - 1; a 0 se mata: función +0x4 de la tabla del generador, una hija menos en él, fuera su AppSRT (si era la
 *    primera de la lista y la AppSRT no sigue, la siguiente se relee de la lista), su JObj de anclaje y de la lista.
 *    Devuelve la siguiente.
 * 5) Movimiento: kind 0x4, órbita alrededor del generador (ángulos en +0x38/+0x3C; sinf/cosf/tanf de MSL =
 *    frsp(sin/cos/tan en doble)); si no, gravedad (0x1), rozamiento (0x2) y pos += vel.
 * 6) kind 0x8000: lleva el JObj de anclaje (lo crea si falta) a su posición. 7) callback +0x98: -1 = matarla.
 * Lecturas y escrituras en el orden del asm; los punteros que el asm desreferencia sin comprobar van con DP. */
PsiParticle* psInterpretParticle0(PsiParticle* p, PsiParticle* prev) {
    PsiParticle* ch;
    PsiParticle* next;
    PsiGenerator* g;
    PsiAppSRT* srt;
    HSD_JObj* j;
    u8* cp;
    u32 c, wait, id, idx, kind, tbl, fn, b2;
    u16 n;
    s32 k;
    int i;
    f32 r, v, rr, d, f0, f1, f2, sg, sf, cg, cf, rad, ang, a26, a6, a7, vz, x, y, z;
    gf32 t, t2, t3, t4;

    if (p->kind & 0x800) return _psListGetNext(p);

    if (p->size_n != 0) {
        f0 = p->size;
        p->size = f0 + (p->size_tgt - f0) / (f32)p->size_n;
        p->size_n = (u16)(p->size_n - 1);
    }
    if (p->prim_n != 0) {
        p->prim_left = (u16)(p->prim_left - 1);
        if (p->prim_left == 0) {
            p->prim_n = 0;
            psi_copy4(p, 0x12, 0x70);
        }
    }
    if (p->env_n != 0) {
        p->env_left = (u16)(p->env_left - 1);
        if (p->env_left == 0) {
            p->env_n = 0;
            psi_copy4(p, 0x16, 0x74);
        }
    }
    if (p->u80_n != 0) {
        p->u80_left = (u16)(p->u80_left - 1);
        if (p->u80_left == 0) {
            p->u80_n = 0;
            p->u80[0] = p->u84[0];
            p->u80[1] = p->u84[1];
        }
    }
    if (p->u82_n != 0) {
        p->u82_left = (u16)(p->u82_left - 1);
        if (p->u82_left == 0) {
            p->u82_n = 0;
            p->u80[2] = p->u84[2];
            p->u80[3] = p->u84[3];
        }
    }
    if (p->alpha_n != 0) {
        p->alpha_left = (u16)(p->alpha_left - 1);
        if (p->alpha_left == 0) {
            p->alpha_n = 0;
            p->alpha[0] = p->alpha_tgt[0];
            p->alpha[1] = p->alpha_tgt[1];
        }
    }
    if (p->rot_n != 0) {
        if (p->rot_acc != lbl_8027BDA0.v) { /* fcmpu: un NaN sigue por aquí */
            p->rotate = p->rotate + p->rot_vel;
            v = p->rot_vel;
            if (v >= lbl_8027BDA0.v) { /* cror gt|eq: un NaN resta */
                p->rot_vel = v + p->rot_acc;
            } else {
                p->rot_vel = v - p->rot_acc;
            }
            n = (u16)(p->rot_n - 1);
            p->rot_n = n;
            if (n == 0) {
                p->rot_acc = lbl_8027BDA0.v;
                p->rot_vel = lbl_8027BDA0.v;
            }
        } else {
            f0 = p->rotate;
            p->rotate = f0 + (p->rot_vel - f0) / (f32)p->rot_n;
            p->rot_n = (u16)(p->rot_n - 1);
        }
    }

    if (p->cmd_wait != 0) {
        n = (u16)(p->cmd_wait - 1);
        p->cmd_wait = n;
        if (n == 0) {
            cp = DP(u8, p->cmd_list + p->cmd_ptr);
            for (;;) {
                c = *cp++;
                if (c < 0x80) {
                    wait = c & 0x1F;
                    if (c & 0x20) wait = (u16)(((c & 0x1F) << 8) + *cp++);
                    if ((c & 0xC0) == 0x40) {
                        p->pose = *cp++;
                        psi_tex_check(p);
                    }
                } else {
                    wait = 0;
                    switch (c) {
                    case 0x80 ... 0x87: /* posición */
                        if (c & 1) cp = getFloat(cp, PSI_F32(p, 0x40));
                        if (c & 2) cp = getFloat(cp, PSI_F32(p, 0x44));
                        if (c & 4) cp = getFloat(cp, PSI_F32(p, 0x48));
                        break;
                    case 0x88 ... 0x8F: /* posición += */
                        if (c & 1) {
                            cp = getFloat(cp, &t);
                            p->pos.x = p->pos.x + t.v;
                        }
                        if (c & 2) {
                            cp = getFloat(cp, &t);
                            p->pos.y = p->pos.y + t.v;
                        }
                        if (c & 4) {
                            cp = getFloat(cp, &t);
                            p->pos.z = p->pos.z + t.v;
                        }
                        break;
                    case 0x90 ... 0x97: /* velocidad */
                        if (c & 1) cp = getFloat(cp, PSI_F32(p, 0x2C));
                        if (c & 2) cp = getFloat(cp, PSI_F32(p, 0x30));
                        if (c & 4) cp = getFloat(cp, PSI_F32(p, 0x34));
                        break;
                    case 0x98 ... 0x9F: /* velocidad += */
                        if (c & 1) {
                            cp = getFloat(cp, &t);
                            p->vel.x = p->vel.x + t.v;
                        }
                        if (c & 2) {
                            cp = getFloat(cp, &t);
                            p->vel.y = p->vel.y + t.v;
                        }
                        if (c & 4) {
                            cp = getFloat(cp, &t);
                            p->vel.z = p->vel.z + t.v;
                        }
                        break;
                    case 0xA0: /* tamaño en N frames */
                        cp = getTime(cp, PSI_U16(p, 0x0C));
                        cp = getFloat(cp, PSI_F32(p, 0x60));
                        if (p->size_n == 0) p->size = p->size_tgt;
                        break;
                    case 0xA1:
                        p->kind &= ~0x400u;
                        break;
                    case 0xA2: /* gravedad (0 la quita) */
                        cp = getFloat(cp, PSI_F32(p, 0x38));
                        if (lbl_8027BDA0.v == p->grav) {
                            p->kind &= ~1u;
                        } else {
                            p->kind |= 1;
                        }
                        break;
                    case 0xA3: /* rozamiento (1 lo quita) */
                        cp = getFloat(cp, PSI_F32(p, 0x3C));
                        if (lbl_8027BDD0.v == p->fric) {
                            p->kind &= ~2u;
                        } else {
                            p->kind |= 2;
                        }
                        break;
                    case 0xA4: /* hija con el programa id (0xF1: id remapeado) */
                    case 0xF1:
                        id = ((u32)cp[0] << 8) + cp[1];
                        cp += 2;
                        if (c == 0xF1) id = psi_remap(p, id);
                        ch = psGenerateParticleID0(p, p->link, p->bank, (s32)id, 0);
                        if (ch != NULL) {
                            psi_child(p, ch, 1);
                            psi_copy_pos(ch, p);
                            psInterpretParticle0(ch, p);
                        }
                        break;
                    case 0xA5: /* generador id (0xEF: + 3 bits de kind; 0xF0: además id remapeado) */
                    case 0xEF:
                    case 0xF0:
                        id = ((u32)cp[0] << 8) + cp[1];
                        b2 = 0;
                        if (c != 0xA5) {
                            b2 = cp[2];
                            cp += 3;
                        } else {
                            cp += 2;
                        }
                        if (c == 0xF0) id = psi_remap(p, id);
                        g = psCreateGeneratorID(p->link, p->bank, (s32)id);
                        if (g != NULL) {
                            psi_gen_attach(p, g);
                            if (c != 0xA5) {
                                g->kind = g->kind & ~0x0E000000u;
                                g->kind = g->kind | ((b2 & 7) << 25);
                            }
                            psi_gen_place(p, g);
                        }
                        break;
                    case 0xA6: /* vida = base + rango·HSD_Randf() */
                        id = ((u32)cp[0] << 8) + cp[1];
                        idx = ((u32)cp[2] << 8) + cp[3];
                        cp += 4;
                        r = HSD_Randf();
                        p->life = (u16)(id + (u32)PPC_FCTIWZ((f32)(s32)idx * r));
                        break;
                    case 0xA7: /* muere si n ≥ (s32)(100·HSD_Randf()) */
                        idx = *cp++;
                        r = HSD_Randf();
                        if ((s32)idx < PPC_FCTIWZ(lbl_8027BDD4.v * r)) break;
                        p->life = 1;
                        goto save;
                    case 0xA8: /* posición += a·(2·HSD_Randf() - 1) por eje */
                        cp = getFloat(cp, &t);
                        v = t.v;
                        r = HSD_Randf();
                        p->pos.x = p->pos.x + PPC_FMSUBS(lbl_8027BDD8.v * v, r, v);
                        cp = getFloat(cp, &t);
                        v = t.v;
                        r = HSD_Randf();
                        p->pos.y = p->pos.y + PPC_FMSUBS(lbl_8027BDD8.v * v, r, v);
                        cp = getFloat(cp, &t);
                        v = t.v;
                        r = HSD_Randf();
                        p->pos.z = p->pos.z + PPC_FMSUBS(lbl_8027BDD8.v * v, r, v);
                        break;
                    case 0xA9:
                        cp = getFloat(cp, &t);
                        modifyDir(p, t.v);
                        break;
                    case 0xF4: /* dirección en un cono alrededor de la del generador (+ ox, oy, oz) */
                        cp = getFloat(cp, &t);
                        cp = getFloat(cp, &t2);
                        cp = getFloat(cp, &t3);
                        cp = getFloat(cp, &t4);
                        if (p->gen != 0) modifyDirGenBase(p, t4.v, t.v, t2.v, t3.v);
                        break;
                    case 0xF5: /* el generador aplica la rotación de su AppSRT */
                        g = DP(PsiGenerator, p->gen);
                        if (g == NULL || g->appsrt == 0) break;
                        n = g->flags;
                        g->flags = (u16)(n | 0x2000);
                        DP(PsiAppSRT, DP(PsiGenerator, p->gen)->appsrt)->fixed = 0;
                        if (!(n & 0x2000)) genPosUpdate(DP(PsiGenerator, p->gen));
                        break;
                    case 0xF6: /* y la escala */
                        g = DP(PsiGenerator, p->gen);
                        if (g == NULL || g->appsrt == 0) break;
                        n = g->flags;
                        g->flags = (u16)(n | 0x1000);
                        if (!(n & 0x1000)) genPosUpdate(DP(PsiGenerator, p->gen));
                        break;
                    case 0xF7:
                        p->kind |= 0x10000000;
                        break;
                    case 0xAA: /* hija con id = base + rango·HSD_Randf(), remapeado */
                        id = ((u32)cp[0] << 8) + cp[1];
                        idx = ((u32)cp[2] << 8) + cp[3];
                        cp += 4;
                        r = HSD_Randf();
                        id = psi_remap(p, id + (u32)PPC_FCTIWZ((f32)(s32)idx * r));
                        ch = psGenerateParticleID0(p, p->link, p->bank, (s32)id, 0);
                        if (ch != NULL) {
                            psi_copy_pos(ch, p);
                            psi_child(p, ch, 0);
                            psInterpretParticle0(ch, p);
                        }
                        break;
                    case 0xAB: /* velocidad ·= */
                        cp = getFloat(cp, &t);
                        p->vel.x = p->vel.x * t.v;
                        p->vel.y = p->vel.y * t.v;
                        p->vel.z = p->vel.z * t.v;
                        break;
                    case 0xAC: /* tamaño en N frames, + rango·HSD_Randf() */
                        cp = getTime(cp, PSI_U16(p, 0x0C));
                        cp = getFloat(cp, PSI_F32(p, 0x60));
                        cp = getFloat(cp, &t);
                        r = HSD_Randf();
                        p->size_tgt = PPC_FMADDS(t.v, r, p->size_tgt);
                        if (p->size_n == 0) p->size = p->size_tgt;
                        break;
                    case 0xAD:
                        p->kind |= 0x80;
                        break;
                    case 0xAE:
                        p->kind &= ~0x60u;
                        break;
                    case 0xAF:
                        p->kind &= ~0x40u;
                        p->kind |= 0x20;
                        break;
                    case 0xB0:
                        p->kind &= ~0x20u;
                        p->kind |= 0x40;
                        break;
                    case 0xB1:
                        p->kind |= 0x60;
                        break;
                    case 0xB2: /* aplica la AppSRT a la posición y la suelta */
                        srt = DP(PsiAppSRT, p->appsrt);
                        if (srt == NULL || srt->fixed != 0) break;
                        genPosUpdate(DP(PsiGenerator, srt->gen));
                        tbl = p->appsrt;
                        HSD_MTXSRT(GP_RAW(f32, tbl + 0x34), GP_RAW(HSD_Vec3, tbl + 0x24), GP_RAW(HSD_Vec3, tbl + 0x14),
                                   GP_RAW(HSD_Vec3, tbl + 0x8), NULL);
                        srt = DP(PsiAppSRT, p->appsrt);
                        y = p->pos.y;
                        x = p->pos.x;
                        z = p->pos.z;
                        f0 = srt->mtx[3] + PPC_FMADDS(srt->mtx[2], z, PPC_FMADDS(srt->mtx[0], x, srt->mtx[1] * y));
                        f1 = srt->mtx[7] + PPC_FMADDS(srt->mtx[6], z, PPC_FMADDS(srt->mtx[4], x, srt->mtx[5] * y));
                        f2 = srt->mtx[11] + PPC_FMADDS(srt->mtx[10], z, PPC_FMADDS(srt->mtx[8], x, srt->mtx[9] * y));
                        p->pos.x = f0;
                        p->pos.y = f1;
                        p->pos.z = f2;
                        psRemoveParticleAppSRT(p);
                        break;
                    case 0xB3: /* alfa: +0x56 y dos finales en N frames */
                        if (p->alpha_n != 0) {
                            k = psi_lerp_k(p->alpha_left, p->alpha_n);
                            p->alpha[0] = psi_lerp8(p->alpha[0], p->alpha_tgt[0], k);
                            p->alpha[1] = psi_lerp8(p->alpha[1], p->alpha_tgt[1], k);
                        }
                        cp = getTime(cp, PSI_U16(p, 0x54));
                        p->u56 = cp[0];
                        p->alpha_tgt[0] = cp[1];
                        p->alpha_tgt[1] = cp[2];
                        cp += 3;
                        if (p->alpha_n == 0) {
                            p->alpha[0] = p->alpha_tgt[0];
                            p->alpha[1] = p->alpha_tgt[1];
                            p->alpha_left = 0;
                            p->alpha_n = 0;
                        } else {
                            p->alpha_left = p->alpha_n;
                        }
                        break;
                    case 0xB4:
                        p->kind |= 0x200;
                        break;
                    case 0xB5:
                        p->kind &= ~0x200u;
                        break;
                    case 0xB6: /* giro en N frames */
                        cp = getTime(cp, PSI_U16(p, 0x5E));
                        cp = getFloat(cp, &t);
                        p->rot_vel = p->rot_vel + t.v;
                        if (p->rot_n == 0) p->rotate = p->rot_vel;
                        break;
                    case 0xB7: /* velocidad hacia un JObj de anclaje (índice sin acotar, como el asm) */
                        idx = (u32)cp[0] + p->pnt_base;
                        cp++;
                        setVelToJObj(p, DP(HSD_JObj, lbl_8024AC70[idx].v));
                        break;
                    case 0xB8: /* atracción hacia un JObj de anclaje: dentro del radio, muere. GP_RAW: con radio < 0,
                                * applyForceJObj no toca el JObj */
                        idx = (u32)cp[0] + p->pnt_base;
                        cp++;
                        cp = getFloat(cp, &t);
                        cp = getFloat(cp, &t2);
                        if (applyForceJObj(p, GP_RAW(HSD_JObj, lbl_8024AC70[idx].v), t.v, t2.v) == 0) break;
                        p->life = 1;
                        goto save;
                    case 0xB9: /* hija con posición y velocidad (0xF2: id remapeado) */
                    case 0xF2:
                        id = ((u32)cp[0] << 8) + cp[1];
                        cp += 2;
                        if (c == 0xF2) id = psi_remap(p, id);
                        ch = psGenerateParticleID0(p, p->link, p->bank, (s32)id, 0);
                        if (ch != NULL) {
                            psi_copy_pos(ch, p);
                            ch->vel.x = p->vel.x;
                            ch->vel.y = p->vel.y;
                            ch->vel.z = p->vel.z;
                            psi_child(p, ch, 0);
                            psInterpretParticle0(ch, p);
                        }
                        break;
                    case 0xBA: /* color primario final + 2·(s8)·HSD_Randf() */
                        if (p->prim_n != 0) psi_lerp_col(p, 0x12, 0x70, psi_lerp_k(p->prim_left, p->prim_n));
                        psi_rand_col(p, cp, 0x70);
                        cp += 4;
                        if (p->prim_n == 0) {
                            psi_copy4(p, 0x12, 0x70);
                        } else {
                            p->prim_left = p->prim_n;
                        }
                        break;
                    case 0xBB: /* color de entorno, igual */
                        if (p->env_n != 0) psi_lerp_col(p, 0x16, 0x74, psi_lerp_k(p->env_left, p->env_n));
                        psi_rand_col(p, cp, 0x74);
                        cp += 4;
                        if (p->env_n == 0) {
                            psi_copy4(p, 0x16, 0x74);
                        } else {
                            p->env_left = p->env_n;
                        }
                        break;
                    case 0xBC: /* imagen = base + rango·HSD_Randf() */
                        p->pose = cp[0];
                        v = (f32)cp[1];
                        cp += 2;
                        r = HSD_Randf();
                        p->pose = (u8)PPC_FCTIWZ(PPC_FMADDS(v, r, (f32)p->pose));
                        psi_tex_check(p);
                        break;
                    case 0xBD: /* módulo de la velocidad = a + b·HSD_Randf() (si no es casi 0) */
                        cp = getFloat(cp, &t);
                        cp = getFloat(cp, &t2);
                        r = HSD_Randf();
                        v = PPC_FMADDS(t2.v, r, t.v);
                        f0 = p->vel.x * p->vel.x;
                        f1 = p->vel.y * p->vel.y;
                        f2 = p->vel.z * p->vel.z;
                        f0 = psi_sqrtf(f2 + (f0 + f1)); /* sqrt de MSL = sqrtf en línea */
                        if (f0 > lbl_8027BDDC.v) { /* ble: un NaN no entra */
                            v = v / f0;
                            p->vel.x = p->vel.x * v;
                            p->vel.y = p->vel.y * v;
                            p->vel.z = p->vel.z * v;
                        }
                        break;
                    case 0xBE: /* velocidad ·= por eje */
                        cp = getFloat(cp, &t);
                        p->vel.x = p->vel.x * t.v;
                        cp = getFloat(cp, &t);
                        p->vel.y = p->vel.y * t.v;
                        cp = getFloat(cp, &t);
                        p->vel.z = p->vel.z * t.v;
                        break;
                    case 0xBF: /* JObj de anclaje (base + n) & 7 */
                        idx = *cp++;
                        p->kind = p->kind | ((((idx + p->pnt_base) & 7) << 12) | 0x8000);
                        break;
                    case 0xC0 ... 0xCF: /* color primario en N frames, canales con bits RGBA */
                        if (p->prim_n != 0) psi_lerp_col(p, 0x12, 0x70, psi_lerp_k(p->prim_left, p->prim_n));
                        cp = getTime(cp, PSI_U16(p, 0x0E));
                        psi_copy4(p, 0x70, 0x12);
                        if (c & 1) p->prim_tgt[0] = *cp++;
                        if (c & 2) p->prim_tgt[1] = *cp++;
                        if (c & 4) p->prim_tgt[2] = *cp++;
                        if (c & 8) p->prim_tgt[3] = *cp++;
                        if (p->prim_n == 0) {
                            psi_copy4(p, 0x12, 0x70);
                            p->prim_left = 0;
                        } else {
                            p->prim_left = p->prim_n;
                        }
                        break;
                    case 0xD0 ... 0xDF: /* color de entorno, igual */
                        if (p->env_n != 0) psi_lerp_col(p, 0x16, 0x74, psi_lerp_k(p->env_left, p->env_n));
                        cp = getTime(cp, PSI_U16(p, 0x10));
                        psi_copy4(p, 0x74, 0x16);
                        if (c & 1) p->env_tgt[0] = *cp++;
                        if (c & 2) p->env_tgt[1] = *cp++;
                        if (c & 4) p->env_tgt[2] = *cp++;
                        if (c & 8) p->env_tgt[3] = *cp++;
                        if (p->env_n == 0) {
                            psi_copy4(p, 0x16, 0x74);
                            p->env_left = 0;
                        } else {
                            p->env_left = p->env_n;
                        }
                        break;
                    case 0xE0: /* los dos colores finales + el mismo 2·(s8)·HSD_Randf() por canal */
                        if (p->prim_n != 0) psi_lerp_col(p, 0x12, 0x70, psi_lerp_k(p->prim_left, p->prim_n));
                        if (p->env_n != 0) psi_lerp_col(p, 0x16, 0x74, psi_lerp_k(p->env_left, p->env_n));
                        for (i = 0; i < 4; i++) {
                            r = HSD_Randf();
                            v = psi_s8x2(cp[i]) * r;
                            p->prim_tgt[i] = (u8)U8ClampAdd(p->prim_tgt[i], v);
                            p->env_tgt[i] = (u8)U8ClampAdd(p->env_tgt[i], v);
                        }
                        cp += 4;
                        if (p->prim_n == 0) psi_copy4(p, 0x12, 0x70);
                        p->prim_left = p->prim_n;
                        if (p->env_n == 0) psi_copy4(p, 0x16, 0x74);
                        p->env_left = p->env_n;
                        break;
                    case 0xE9: /* como 0xE0 con canales elegidos (bits 1-8), destino (0x10 primario, 0x20 entorno) y
                                * aleatorio cuantizado a n pasos (n = 0: continuo); el canal 4 saca el suyo */
                        if (p->prim_n != 0) psi_lerp_col(p, 0x12, 0x70, psi_lerp_k(p->prim_left, p->prim_n));
                        if (p->env_n != 0) psi_lerp_col(p, 0x16, 0x74, psi_lerp_k(p->env_left, p->env_n));
                        idx = cp[1];
                        b2 = cp[0];
                        cp += 2;
                        if (idx != 0) {
                            r = HSD_Randf();
                            rr = (f32)PPC_FCTIWZ((f32)(s32)(idx + 1) * r) / (f32)(s32)idx;
                        } else {
                            rr = HSD_Randf();
                        }
                        for (i = 0; i < 3; i++) {
                            if (!(b2 & (1u << i))) continue;
                            d = rr * psi_s8x2(*cp++);
                            if (b2 & 0x10) p->prim_tgt[i] = (u8)U8ClampAdd(p->prim_tgt[i], d);
                            if (b2 & 0x20) p->env_tgt[i] = (u8)U8ClampAdd(p->env_tgt[i], d);
                        }
                        if (b2 & 8) {
                            if (idx != 0) {
                                r = HSD_Randf();
                                d = psi_s8x2(*cp++);
                                d = (d * (f32)PPC_FCTIWZ((f32)(s32)(idx + 1) * r)) / (f32)(s32)idx;
                            } else {
                                r = HSD_Randf();
                                d = psi_s8x2(*cp++) * r;
                            }
                            if (b2 & 0x10) p->prim_tgt[3] = (u8)U8ClampAdd(p->prim_tgt[3], d);
                            if (b2 & 0x20) p->env_tgt[3] = (u8)U8ClampAdd(p->env_tgt[3], d);
                        }
                        if (p->prim_n == 0) psi_copy4(p, 0x12, 0x70);
                        p->prim_left = p->prim_n;
                        if (p->env_n == 0) psi_copy4(p, 0x16, 0x74);
                        p->env_left = p->env_n;
                        break;
                    case 0xE1: /* callback por frame: 0 lo quita; n, el n-ésimo de la tabla lbl_80277810 */
                        idx = *cp++;
                        if (idx == 0) {
                            p->callback = 0;
                        } else {
                            p->callback = DP(gu32, lbl_80277810.v + idx * 4 - 4)->v;
                        }
                        break;
                    case 0xE2:
                        p->kind |= 8;
                        break;
                    case 0xE3: /* paleta */
                        p->palette = *cp++;
                        break;
                    case 0xE4: /* bit 0x40000 (0xE4) u 0x80000 (0xE5): 0 quita, 1 pone, 2 invierte, 3 al azar */
                    case 0xE5:
                        tbl = c == 0xE4 ? 0x40000u : 0x80000u;
                        switch (*cp++ & 3) {
                        case 0:
                            p->kind &= ~tbl;
                            break;
                        case 1:
                            p->kind |= tbl;
                            break;
                        case 2:
                            p->kind ^= tbl;
                            break;
                        default:
                            r = HSD_Randf();
                            if (r < lbl_8027BDE0.v) { /* bge: un NaN lo pone */
                                p->kind &= ~tbl;
                            } else {
                                p->kind |= tbl;
                            }
                            break;
                        }
                        break;
                    case 0xE6:
                        p->kind |= 0x200000;
                        break;
                    case 0xE7:
                        p->kind &= ~0x200000u;
                        break;
                    case 0xE8: /* < 0 quita el 0x100000; si no, lo pone con el valor en +0x88 */
                        cp = getFloat(cp, &t);
                        if (t.v < lbl_8027BDA0.v) {
                            p->kind &= ~0x100000u;
                        } else {
                            p->kind |= 0x100000;
                            p->u88 = t.v;
                        }
                        break;
                    case 0xEA: /* u80[0-1] en N frames (bits 1 y 8 del byte de canales) */
                        if (p->u80_n != 0) {
                            k = psi_lerp_k(p->u80_left, p->u80_n);
                            p->u80[0] = psi_lerp8(p->u80[0], p->u84[0], k);
                            p->u80[1] = psi_lerp8(p->u80[1], p->u84[1], k);
                        }
                        cp = getTime(cp, PSI_U16(p, 0x5A));
                        idx = *cp++;
                        p->u84[0] = p->u80[0];
                        if (idx & 1) p->u84[0] = *cp++;
                        if (idx & 8) p->u84[1] = *cp++;
                        if (p->u80_n == 0) {
                            p->u80[0] = p->u84[0];
                            p->u80_left = 0;
                        } else {
                            p->u80_left = p->u80_n;
                        }
                        break;
                    case 0xEB: /* u80[2-3], igual */
                        if (p->u82_n != 0) {
                            k = psi_lerp_k(p->u82_left, p->u82_n);
                            p->u80[2] = psi_lerp8(p->u80[2], p->u84[2], k);
                            p->u80[3] = psi_lerp8(p->u80[3], p->u84[3], k);
                        }
                        cp = getTime(cp, PSI_U16(p, 0x5C));
                        idx = *cp++;
                        p->u84[2] = p->u80[2];
                        if (idx & 1) p->u84[2] = *cp++;
                        if (idx & 8) p->u84[3] = *cp++;
                        if (p->u82_n == 0) {
                            p->u80[2] = p->u84[2];
                            p->u82_left = 0;
                        } else {
                            p->u82_left = p->u82_n;
                        }
                        break;
                    case 0xEC: /* parámetro i = v: función +0x8 de la tabla del generador o, sin ella, user[i]. El asm
                                * no comprueba el generador. */
                        idx = *cp++;
                        cp = getFloat(cp, &t);
                        tbl = DP(PsiGenerator, p->gen)->userfunc;
                        fn = tbl != 0 ? DP(gu32, tbl + 8)->v : 0;
                        if (fn != 0) {
                            GFNCALL(void (*)(PsiParticle*, u32, f32), fn)(p, idx & 0xFF, t.v);
                        } else if (p->user != 0) {
                            DP(gf32, p->user + idx * 4)->v = t.v;
                        }
                        break;
                    case 0xED: /* giro += a + b·HSD_Randf() (cuantizado a n pasos), también en la velocidad */
                        cp = getFloat(cp, &t);
                        cp = getFloat(cp, &t2);
                        idx = *cp++;
                        if (idx != 0) {
                            r = HSD_Randf();
                            v = t.v + (t2.v * (f32)PPC_FCTIWZ((f32)(s32)(idx + 1) * r)) / (f32)(s32)idx;
                        } else {
                            r = HSD_Randf();
                            v = PPC_FMADDS(t2.v, r, t.v);
                        }
                        p->rot_vel = p->rot_vel + v;
                        p->rotate = p->rotate + v;
                        break;
                    case 0xF3: /* velocidad y aceleración del giro en N frames; modo 0: v0 = v + a/2; si no,
                                * v0 = -v - a/2 (fmadd/fnmsub en doble y frsp) */
                        idx = *cp++;
                        cp = getFloat(cp, PSI_F32(p, 0x64));
                        cp = getFloat(cp, PSI_F32(p, 0x68));
                        cp = getTime(cp, PSI_U16(p, 0x5E));
                        if (p->rot_n != 0) {
                            if (idx == 0) {
                                p->rot_vel = PPC_FRSP(PPC_FMADD(p->rot_acc, lbl_8027BDB0.v, p->rot_vel));
                            } else {
                                f64 dd;

                                p->rot_vel = p->rot_vel * lbl_8027BDE4.v;
                                dd = PPC_FMSUB(p->rot_acc, lbl_8027BDB0.v, p->rot_vel);
                                if (!isnan(dd)) dd = -dd;
                                p->rot_vel = PPC_FRSP(dd);
                            }
                        } else {
                            p->rot_vel = lbl_8027BDA0.v;
                            p->rot_acc = lbl_8027BDA0.v;
                        }
                        break;
                    case 0xFA: /* bucle: n vueltas desde aquí */
                        p->loop_n = *cp++;
                        p->loop_ptr = (u16)(GA_RAW(cp) - p->cmd_list);
                        break;
                    case 0xFB:
                        p->loop_n = (u8)(p->loop_n - 1);
                        if (p->loop_n != 0) cp = DP(u8, p->cmd_list + p->loop_ptr);
                        break;
                    case 0xFC: /* marca */
                        p->cmd_mark = (u16)(GA_RAW(cp) - p->cmd_list);
                        break;
                    case 0xFD: /* salto a la marca */
                        cp = DP(u8, p->cmd_list + p->cmd_mark);
                        break;
                    case 0xFE: /* fin: muere */
                    case 0xFF:
                        p->life = 1;
                        goto save;
                    default: /* 0xEE, 0xF8, 0xF9: nada */
                        break;
                    }
                }
                if ((u16)wait != 0) break;
            }
        save:
            p->cmd_ptr = (u16)(GA_RAW(cp) - p->cmd_list);
            p->cmd_wait = (u16)wait;
        }
    }

    n = (u16)(p->life - 1);
    p->life = n;
    if (n == 0) goto kill;

    kind = p->kind;
    if (kind & 4) {
        /* el asm no comprueba el generador */
        g = DP(PsiGenerator, p->gen);
        sg = PPC_FRSP(msl_sin(p->grav));
        sf = PPC_FRSP(msl_sin(p->fric));
        cg = PPC_FRSP(msl_cos(p->grav));
        cf = PPC_FRSP(msl_cos(p->fric));
        p->vel.z = p->vel.z + g->aux0;
        rad = g->radius;
        if (rad < lbl_8027BDA0.v) rad = -rad; /* bge: un NaN no cambia */
        ang = g->angle;
        if (ang < lbl_8027BDA0.v) ang = -ang;
        ang = PPC_FRSP(msl_tan(ang));
        f0 = p->vel.x + g->grav;
        rad = PPC_FMADDS(p->vel.z, ang, rad);
        p->vel.x = f0;
        rad = rad * p->vel.y;
        a26 = rad * PPC_FRSP(msl_cos(p->vel.x));
        a7 = rad * PPC_FRSP(msl_sin(p->vel.x));
        vz = p->vel.z;
        a6 = -a26;
        p->pos.x = g->pos.x + PPC_FMADDS(a26, cf, vz * sf);
        f2 = PPC_FMADDS(sf, a6 * sg, a7 * cg);
        p->pos.y = g->pos.y + PPC_FMADDS(cf, vz * sg, f2);
        f0 = PPC_FMSUBS(sf, a6 * cg, a7 * sg);
        p->pos.z = g->pos.z + PPC_FMADDS(cf, vz * cg, f0);
    } else {
        if (kind & 1) p->vel.y = p->vel.y - p->grav;
        if (p->kind & 2) {
            p->vel.x = p->vel.x * p->fric;
            p->vel.y = p->vel.y * p->fric;
            p->vel.z = p->vel.z * p->fric;
        }
        p->pos.x = p->pos.x + p->vel.x;
        p->pos.y = p->pos.y + p->vel.y;
        p->pos.z = p->pos.z + p->vel.z;
    }

    kind = p->kind;
    if (kind & 0x8000) {
        idx = (kind >> 12) & 7;
        if (lbl_8024AC70[idx].v == 0) {
            j = HSD_JObjAlloc();
            if (j != NULL) {
                psSetPointJObj((s32)idx + 1, j);
                HSD_JObjUnref(j);
            }
        }
        if (lbl_8024AC70[idx].v != 0) {
            fn_8019F930(DP(HSD_JObj, lbl_8024AC70[idx].v));
            j = DP(HSD_JObj, lbl_8024AC70[idx].v);
            HSD_JObjAddTx(j, p->pos.x - j->mtx[3]);
            j = DP(HSD_JObj, lbl_8024AC70[idx].v);
            HSD_JObjAddTy(j, p->pos.y - j->mtx[7]);
            j = DP(HSD_JObj, lbl_8024AC70[idx].v);
            HSD_JObjAddTz(j, p->pos.z - j->mtx[11]);
        }
    }

    fn = p->callback;
    if (fn != 0 && GFNCALL(s32 (*)(PsiParticle*), fn)(p) == -1) goto kill;
    return _psListGetNext(p);

kill:
    g = DP(PsiGenerator, p->gen);
    if (g != NULL && g->userfunc != 0) {
        fn = DP(gu32, g->userfunc + 4)->v;
        if (fn != 0) GFNCALL(void (*)(PsiParticle*), fn)(p);
    }
    g = DP(PsiGenerator, p->gen);
    if (g != NULL) g->nchild = g->nchild - 1;
    next = _psListGetNext(p);
    if (p->appsrt != 0 && psRemoveParticleAppSRT(p) == 0 && prev == NULL) {
        if (GA_RAW(_psListGetFirst(p->link)) != GA_RAW(next)) next = _psListGetFirst(p->link);
    }
    psDeletePntJObjwithParticle(p);
    _psListDelete(p, prev);
    return next;
}

/* RKO (03/10/26 18:21) — T5.52: un frame de las 16 listas de partículas (salvo las que tengan su bit 16+i en mask).
 * psInterpretParticle0(p, prev) puede borrar p o más partículas: si p sigue enlazada con la misma siguiente, prev = p;
 * si no, prev se busca desde lo que devuelve hasta el nodo cuyo next es la siguiente (assert «lastPP» si se acaba;
 * como en el asm, se comprueba después de leer prev->next). Las direcciones van en u32 crudo, como en el asm. */
void psInterpretParticles(u32 mask) {
    s32 i;
    u32 pa, next, prev, r;

    for (i = 0; i < 16; i++, mask >>= 1) {
        if (mask & 0x10000) continue;
        prev = 0;
        pa = GA_RAW(_psListGetFirst(i));
        while (pa != 0) {
            next = DP(PsiParticle, pa)->next;
            r = GA_RAW(psInterpretParticle0(DP(PsiParticle, pa), GP_RAW(PsiParticle, prev)));
            if (next != 0) {
                if (DP(PsiParticle, pa)->next == next) {
                    prev = pa;
                } else if (r != next) {
                    for (prev = r; DP(PsiParticle, prev)->next != next; prev = DP(PsiParticle, prev)->next) {
                        if (prev == 0) __assert(lbl_80218834, 0x703, lbl_80276BB0);
                    }
                }
            }
            pa = next;
        }
    }
}
#endif
