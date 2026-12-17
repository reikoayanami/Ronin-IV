/* RKO (30/09/26 22:42) — T5.45: sysdolphin/particle/generator.c (0x8019FB5C-0x801A2418, G4NJDA; decomp propio desde el asm de GNT4 — KAR no se copia): generadores de partículas de HSD (alta y baja de generadores, psKillGenerator*, generateParticle, psExecGenerator, psCreateGeneratorID* y la cámara de los billboards). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_Alloc();
void HSD_CObjGetUpVector();
void HSD_Free();
void HSD_JObjSetupMatrixSub();
void HSD_JObjUnref();
void HSD_MtxGetRotation();
void HSD_MtxGetScale();
void HSD_Randf();
void HSD_SListAppend();
void HSD_SListRemove();
void PSMTXConcat();
void PSMTXCopy();
void PSMTXIdentity();
void PSMTXMultVec();
void PSVECCrossProduct();
void PSVECNormalize();
void __assert();
void _restgpr_26();
void _savegpr_26();
void atan2();
void cos();
extern u8 jumptable_80218860[];
extern u8 jumptable_80218880[];
extern u8 jumptable_802188D8[];
extern u8 lbl_80218848[];
extern u8 lbl_80218854[];
extern u8 lbl_802188A4[];
extern u8 lbl_802188B0[];
extern u8 lbl_8024A870[];
extern u8 lbl_8024AA70[];
extern u8 lbl_8024AB70[];
extern u8 lbl_80276BB8[2];
extern u8 lbl_80276BBC[7];
extern u8 lbl_80276BC4[5];
extern u8 lbl_80277816[2];
extern u8 lbl_8027781C[2];
extern u8 lbl_80277828[4];
extern u8 lbl_8027782C[4];
extern u8 lbl_80277830[4];
extern u8 lbl_80277834[4];
extern u8 lbl_80277838[4];
extern u8 lbl_8027783C[4];
extern u8 lbl_80277840[8];
extern const gf32 lbl_8027BE00;
extern const gf32 lbl_8027BE04;
extern const gf64 lbl_8027BE08;
extern const gf64 lbl_8027BE10;
extern const gf32 lbl_8027BE18;
extern const gf64 lbl_8027BE20;
extern const gf32 lbl_8027BE28;
extern const gf32 lbl_8027BE2C;
extern const gf64 lbl_8027BE30;
extern const gf64 lbl_8027BE38;
extern const gf64 lbl_8027BE40;
extern const gf64 lbl_8027BE48;
extern const gf32 lbl_8027BE50;
extern const gf64 lbl_8027BE58;
extern const gf32 lbl_8027BE60;
extern const gf32 lbl_8027BE64;
extern const gf64 lbl_8027BE68;
void memset();
void psAddGeneratorAppSRT();
void psGenerateParticle();
void psKillAllParticle();
void psKillGeneratorChild();
void psRemoveGeneratorAppSRT();
void sin();
void psGetNewIDNum();
void psInitGenerator();
void psRemoveGenerator();
void psKillGenerator();
void psKillGeneratorID();
void psKillAllGenerator();
void fixGeneratorJObj();
void generateParticle();
void psExecGenerator();
void psCreateGeneratorIDJObjD();
void psCreateGeneratorID();
void psCreateGeneratorIDJObjS();
void psSetBillboardCamera();

asm void psGetNewIDNum() {
    nofralloc
    lhz r3, lbl_80276BB8(r13)
    addi r3, r3, 0x1
    clrlwi r0, r3, 16
    sth r3, lbl_80276BB8(r13)
    cmplwi r0, 0x100
    bge lbl_8019FB7C
    li r0, 0x100
    sth r0, lbl_80276BB8(r13)
lbl_8019FB7C:
    lhz r3, lbl_80276BB8(r13)
    blr
}

asm void psInitGenerator() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    li r0, 0x0
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    subi r30, r3, 0x1
    stw r0, lbl_80277830(r13)
    stw r0, lbl_80277834(r13)
    b lbl_8019FBDC
lbl_8019FBAC:
    li r3, 0x94
    bl HSD_Alloc
    mr r31, r3
    li r4, 0x0
    li r5, 0x94
    bl memset
    cmplwi r31, 0x0
    beq lbl_8019FC04
    lwz r0, lbl_80277834(r13)
    subi r30, r30, 0x1
    stw r0, 0x0(r31)
    stw r31, lbl_80277834(r13)
lbl_8019FBDC:
    cmpwi r30, 0x0
    bge lbl_8019FBAC
    li r0, 0x0
    sth r0, lbl_8027781C(r13)
    sth r0, lbl_80277816(r13)
    stw r0, lbl_80277828(r13)
    stw r0, lbl_80277838(r13)
    stw r0, lbl_80277840(r13)
    stw r0, lbl_8027783C(r13)
    stw r0, lbl_8027782C(r13)
lbl_8019FC04:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void psRemoveGenerator() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    bl psKillAllParticle
    bl psKillAllGenerator
    lwz r3, lbl_80277834(r13)
    b lbl_8019FC48
lbl_8019FC3C:
    lwz r31, 0x0(r3)
    bl HSD_Free
    mr r3, r31
lbl_8019FC48:
    cmplwi r3, 0x0
    bne lbl_8019FC3C
    li r0, 0x0
    li r3, 0x0
    stw r0, lbl_80277834(r13)
    bl psSetBillboardCamera
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void psKillGenerator() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    li r0, 0x0
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r4, lbl_80277830(r13)
    stw r0, lbl_8027782C(r13)
    b lbl_8019FE10
lbl_8019FC9C:
    cmplw r4, r30
    bne lbl_8019FE08
    lwz r12, 0x5c(r30)
    lwz r31, lbl_8027782C(r13)
    cmplwi r12, 0x0
    beq lbl_8019FCC0
    mr r3, r30
    mtctr r12
    bctrl
lbl_8019FCC0:
    lhz r0, 0x16(r30)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_8019FCD4
    mr r3, r30
    bl psKillGeneratorChild
lbl_8019FCD4:
    lwz r0, 0x50(r30)
    cmplwi r0, 0x0
    beq lbl_8019FCF8
    lfs f0, lbl_8027BE00(r2)
    li r0, 0x1
    mr r31, r30
    stfs f0, 0x8(r30)
    sth r0, 0x14(r30)
    b lbl_8019FDB4
lbl_8019FCF8:
    lhz r3, 0x16(r30)
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_8019FD54
    lwz r0, 0x10(r30)
    cmplwi r0, 0x0
    beq lbl_8019FD54
    rlwinm. r0, r3, 0, 18, 20
    beq lbl_8019FD54
    lwz r3, 0x54(r30)
    cmplwi r3, 0x0
    beq lbl_8019FD54
    lwz r0, 0x4(r3)
    cmplw r0, r30
    bne lbl_8019FD54
    lhz r0, 0x32(r3)
    cmplwi r0, 0x1
    beq lbl_8019FD54
    lfs f0, lbl_8027BE00(r2)
    li r0, 0x1
    mr r31, r30
    stfs f0, 0x8(r30)
    sth r0, 0x14(r30)
    b lbl_8019FDB4
lbl_8019FD54:
    cmplwi r31, 0x0
    bne lbl_8019FD68
    lwz r0, 0x0(r30)
    stw r0, lbl_80277830(r13)
    b lbl_8019FD70
lbl_8019FD68:
    lwz r0, 0x0(r30)
    stw r0, 0x0(r31)
lbl_8019FD70:
    lwz r0, 0x54(r30)
    cmplwi r0, 0x0
    beq lbl_8019FD84
    mr r3, r30
    bl psRemoveGeneratorAppSRT
lbl_8019FD84:
    lwz r0, lbl_80277834(r13)
    stw r0, 0x0(r30)
    lhz r3, lbl_8027781C(r13)
    stw r30, lbl_80277834(r13)
    subi r0, r3, 0x1
    sth r0, lbl_8027781C(r13)
    lwz r3, 0x10(r30)
    cmplwi r3, 0x0
    beq lbl_8019FDB4
    bl HSD_JObjUnref
    li r0, 0x0
    stw r0, 0x10(r30)
lbl_8019FDB4:
    cmplwi r31, 0x0
    stw r31, lbl_8027782C(r13)
    beq lbl_8019FDDC
    b lbl_8019FDC8
lbl_8019FDC4:
    stw r0, lbl_8027782C(r13)
lbl_8019FDC8:
    lwz r3, lbl_8027782C(r13)
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    bne lbl_8019FDC4
    b lbl_8019FE18
lbl_8019FDDC:
    lwz r0, lbl_80277830(r13)
    cmplwi r0, 0x0
    beq lbl_8019FE18
    stw r0, lbl_8027782C(r13)
    b lbl_8019FDF4
lbl_8019FDF0:
    stw r0, lbl_8027782C(r13)
lbl_8019FDF4:
    lwz r3, lbl_8027782C(r13)
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    bne lbl_8019FDF0
    b lbl_8019FE18
lbl_8019FE08:
    stw r4, lbl_8027782C(r13)
    lwz r4, 0x0(r4)
lbl_8019FE10:
    cmplwi r4, 0x0
    bne lbl_8019FC9C
lbl_8019FE18:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void psKillGeneratorID() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    li r0, 0x0
    stw r31, 0x1c(r1)
    clrlwi r31, r3, 16
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    lwz r29, lbl_80277830(r13)
    stw r0, lbl_8027782C(r13)
    b lbl_8019FF90
lbl_8019FE60:
    lhz r0, 0x1c(r29)
    lwz r28, 0x0(r29)
    cmplw r0, r31
    bne lbl_8019FF88
    lwz r12, 0x5c(r29)
    lwz r30, lbl_8027782C(r13)
    cmplwi r12, 0x0
    beq lbl_8019FE8C
    mr r3, r29
    mtctr r12
    bctrl
lbl_8019FE8C:
    lhz r0, 0x16(r29)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_8019FEA0
    mr r3, r29
    bl psKillGeneratorChild
lbl_8019FEA0:
    lwz r0, 0x50(r29)
    cmplwi r0, 0x0
    beq lbl_8019FEC4
    lfs f0, lbl_8027BE00(r2)
    li r0, 0x1
    mr r30, r29
    stfs f0, 0x8(r29)
    sth r0, 0x14(r29)
    b lbl_8019FF80
lbl_8019FEC4:
    lhz r3, 0x16(r29)
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_8019FF20
    lwz r0, 0x10(r29)
    cmplwi r0, 0x0
    beq lbl_8019FF20
    rlwinm. r0, r3, 0, 18, 20
    beq lbl_8019FF20
    lwz r3, 0x54(r29)
    cmplwi r3, 0x0
    beq lbl_8019FF20
    lwz r0, 0x4(r3)
    cmplw r0, r29
    bne lbl_8019FF20
    lhz r0, 0x32(r3)
    cmplwi r0, 0x1
    beq lbl_8019FF20
    lfs f0, lbl_8027BE00(r2)
    li r0, 0x1
    mr r30, r29
    stfs f0, 0x8(r29)
    sth r0, 0x14(r29)
    b lbl_8019FF80
lbl_8019FF20:
    cmplwi r30, 0x0
    bne lbl_8019FF34
    lwz r0, 0x0(r29)
    stw r0, lbl_80277830(r13)
    b lbl_8019FF3C
lbl_8019FF34:
    lwz r0, 0x0(r29)
    stw r0, 0x0(r30)
lbl_8019FF3C:
    lwz r0, 0x54(r29)
    cmplwi r0, 0x0
    beq lbl_8019FF50
    mr r3, r29
    bl psRemoveGeneratorAppSRT
lbl_8019FF50:
    lwz r0, lbl_80277834(r13)
    stw r0, 0x0(r29)
    lhz r3, lbl_8027781C(r13)
    stw r29, lbl_80277834(r13)
    subi r0, r3, 0x1
    sth r0, lbl_8027781C(r13)
    lwz r3, 0x10(r29)
    cmplwi r3, 0x0
    beq lbl_8019FF80
    bl HSD_JObjUnref
    li r0, 0x0
    stw r0, 0x10(r29)
lbl_8019FF80:
    stw r30, lbl_8027782C(r13)
    b lbl_8019FF8C
lbl_8019FF88:
    stw r29, lbl_8027782C(r13)
lbl_8019FF8C:
    mr r29, r28
lbl_8019FF90:
    cmplwi r29, 0x0
    bne lbl_8019FE60
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void psKillAllGenerator() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    lwz r30, lbl_80277830(r13)
    b lbl_801A016C
lbl_8019FFD8:
    lwz r29, 0x0(r30)
    li r0, 0x0
    lwz r3, lbl_80277830(r13)
    stw r0, lbl_8027782C(r13)
    b lbl_801A0160
lbl_8019FFEC:
    cmplw r3, r30
    bne lbl_801A0158
    lwz r12, 0x5c(r30)
    lwz r31, lbl_8027782C(r13)
    cmplwi r12, 0x0
    beq lbl_801A0010
    mr r3, r30
    mtctr r12
    bctrl
lbl_801A0010:
    lhz r0, 0x16(r30)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_801A0024
    mr r3, r30
    bl psKillGeneratorChild
lbl_801A0024:
    lwz r0, 0x50(r30)
    cmplwi r0, 0x0
    beq lbl_801A0048
    lfs f0, lbl_8027BE00(r2)
    li r0, 0x1
    mr r31, r30
    stfs f0, 0x8(r30)
    sth r0, 0x14(r30)
    b lbl_801A0104
lbl_801A0048:
    lhz r3, 0x16(r30)
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_801A00A4
    lwz r0, 0x10(r30)
    cmplwi r0, 0x0
    beq lbl_801A00A4
    rlwinm. r0, r3, 0, 18, 20
    beq lbl_801A00A4
    lwz r3, 0x54(r30)
    cmplwi r3, 0x0
    beq lbl_801A00A4
    lwz r0, 0x4(r3)
    cmplw r0, r30
    bne lbl_801A00A4
    lhz r0, 0x32(r3)
    cmplwi r0, 0x1
    beq lbl_801A00A4
    lfs f0, lbl_8027BE00(r2)
    li r0, 0x1
    mr r31, r30
    stfs f0, 0x8(r30)
    sth r0, 0x14(r30)
    b lbl_801A0104
lbl_801A00A4:
    cmplwi r31, 0x0
    bne lbl_801A00B8
    lwz r0, 0x0(r30)
    stw r0, lbl_80277830(r13)
    b lbl_801A00C0
lbl_801A00B8:
    lwz r0, 0x0(r30)
    stw r0, 0x0(r31)
lbl_801A00C0:
    lwz r0, 0x54(r30)
    cmplwi r0, 0x0
    beq lbl_801A00D4
    mr r3, r30
    bl psRemoveGeneratorAppSRT
lbl_801A00D4:
    lwz r0, lbl_80277834(r13)
    stw r0, 0x0(r30)
    lhz r3, lbl_8027781C(r13)
    stw r30, lbl_80277834(r13)
    subi r0, r3, 0x1
    sth r0, lbl_8027781C(r13)
    lwz r3, 0x10(r30)
    cmplwi r3, 0x0
    beq lbl_801A0104
    bl HSD_JObjUnref
    li r0, 0x0
    stw r0, 0x10(r30)
lbl_801A0104:
    cmplwi r31, 0x0
    stw r31, lbl_8027782C(r13)
    beq lbl_801A012C
    b lbl_801A0118
lbl_801A0114:
    stw r0, lbl_8027782C(r13)
lbl_801A0118:
    lwz r3, lbl_8027782C(r13)
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    bne lbl_801A0114
    b lbl_801A0168
lbl_801A012C:
    lwz r0, lbl_80277830(r13)
    cmplwi r0, 0x0
    beq lbl_801A0168
    stw r0, lbl_8027782C(r13)
    b lbl_801A0144
lbl_801A0140:
    stw r0, lbl_8027782C(r13)
lbl_801A0144:
    lwz r3, lbl_8027782C(r13)
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    bne lbl_801A0140
    b lbl_801A0168
lbl_801A0158:
    stw r3, lbl_8027782C(r13)
    lwz r3, 0x0(r3)
lbl_801A0160:
    cmplwi r3, 0x0
    bne lbl_8019FFEC
lbl_801A0168:
    mr r30, r29
lbl_801A016C:
    cmplwi r30, 0x0
    bne lbl_8019FFD8
    b lbl_801A0180
lbl_801A0178:
    bl HSD_SListRemove
    stw r3, lbl_80277828(r13)
lbl_801A0180:
    lwz r3, lbl_80277828(r13)
    cmplwi r3, 0x0
    bne lbl_801A0178
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fixGeneratorJObj() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stfd f31, 0x70(r1)
    psq_st f31, 0x78(r1), 0, 0
    stfd f30, 0x60(r1)
    psq_st f30, 0x68(r1), 0, 0
    stfd f29, 0x50(r1)
    psq_st f29, 0x58(r1), 0, 0
    stfd f28, 0x40(r1)
    psq_st f28, 0x48(r1), 0, 0
    stfd f27, 0x30(r1)
    psq_st f27, 0x38(r1), 0, 0
    stfd f26, 0x20(r1)
    psq_st f26, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    lhz r0, 0x16(r3)
    mr r30, r3
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_801A043C
    lwz r31, 0x10(r30)
    cmplwi r31, 0x0
    beq lbl_801A043C
    beq lbl_801A024C
    bne lbl_801A0220
    la r3, lbl_80276BBC(r13)
    li r4, 0x25d
    la r5, lbl_80276BC4(r13)
    bl __assert
lbl_801A0220:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801A023C
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801A023C
    li r3, 0x1
lbl_801A023C:
    cmpwi r3, 0x0
    beq lbl_801A024C
    mr r3, r31
    bl HSD_JObjSetupMatrixSub
lbl_801A024C:
    lhz r0, 0x16(r30)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_801A027C
    lwz r3, 0x10(r30)
    lfs f0, 0x50(r3)
    stfs f0, 0x24(r30)
    lwz r3, 0x10(r30)
    lfs f0, 0x60(r3)
    stfs f0, 0x28(r30)
    lwz r3, 0x10(r30)
    lfs f0, 0x70(r3)
    stfs f0, 0x2c(r30)
lbl_801A027C:
    lhz r0, 0x16(r30)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_801A02CC
    lwz r4, 0x54(r30)
    cmplwi r4, 0x0
    beq lbl_801A02CC
    lwz r0, 0x4(r4)
    cmplw r0, r30
    bne lbl_801A02CC
    lwz r3, 0x10(r30)
    lfs f0, 0x50(r3)
    stfs f0, 0x8(r4)
    lwz r4, 0x10(r30)
    lwz r3, 0x54(r30)
    lfs f0, 0x60(r4)
    stfs f0, 0xc(r3)
    lwz r4, 0x10(r30)
    lwz r3, 0x54(r30)
    lfs f0, 0x70(r4)
    stfs f0, 0x10(r3)
lbl_801A02CC:
    lhz r0, 0x16(r30)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_801A0300
    lwz r4, 0x54(r30)
    cmplwi r4, 0x0
    beq lbl_801A0300
    lwz r0, 0x4(r4)
    cmplw r0, r30
    bne lbl_801A0300
    lwz r3, 0x10(r30)
    addi r4, r4, 0x24
    addi r3, r3, 0x44
    bl HSD_MtxGetScale
lbl_801A0300:
    lfs f0, 0x44(r31)
    addi r3, r1, 0x8
    mr r4, r3
    stfs f0, 0x8(r1)
    lfs f0, 0x54(r31)
    stfs f0, 0xc(r1)
    lfs f0, 0x64(r31)
    stfs f0, 0x10(r1)
    bl PSVECNormalize
    lfs f31, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, 0x48(r31)
    mr r4, r3
    lfs f30, 0xc(r1)
    stfs f0, 0x8(r1)
    lfs f29, 0x10(r1)
    lfs f0, 0x58(r31)
    stfs f0, 0xc(r1)
    lfs f0, 0x68(r31)
    stfs f0, 0x10(r1)
    bl PSVECNormalize
    lfs f28, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, 0x4c(r31)
    mr r4, r3
    lfs f27, 0xc(r1)
    stfs f0, 0x8(r1)
    lfs f26, 0x10(r1)
    lfs f0, 0x5c(r31)
    stfs f0, 0xc(r1)
    lfs f0, 0x6c(r31)
    stfs f0, 0x10(r1)
    bl PSVECNormalize
    lfs f0, 0x34(r30)
    lfs f6, 0x30(r30)
    fmuls f2, f28, f0
    lfs f7, 0x38(r30)
    fmuls f1, f27, f0
    lfs f3, 0x8(r1)
    fmuls f0, f26, f0
    lfs f4, 0xc(r1)
    fmadds f2, f31, f6, f2
    lfs f5, 0x10(r1)
    fmadds f1, f30, f6, f1
    fmadds f0, f29, f6, f0
    fmadds f2, f3, f7, f2
    fmadds f1, f4, f7, f1
    fmadds f0, f5, f7, f0
    stfs f2, 0x30(r30)
    stfs f1, 0x34(r30)
    stfs f0, 0x38(r30)
    lhz r0, 0x16(r30)
    clrlwi r0, r0, 28
    cmpwi r0, 0x1
    bne lbl_801A043C
    lfs f4, 0x64(r30)
    lfs f0, 0x48(r31)
    lfs f3, 0x60(r30)
    fmuls f0, f0, f4
    lfs f1, 0x44(r31)
    lfs f5, 0x68(r30)
    lfs f2, 0x4c(r31)
    fmadds f0, f1, f3, f0
    fmadds f0, f2, f5, f0
    stfs f0, 0x60(r30)
    lfs f0, 0x58(r31)
    lfs f1, 0x54(r31)
    fmuls f0, f0, f4
    lfs f2, 0x5c(r31)
    fmadds f0, f1, f3, f0
    fmadds f0, f2, f5, f0
    stfs f0, 0x64(r30)
    lfs f0, 0x68(r31)
    lfs f1, 0x64(r31)
    fmuls f0, f0, f4
    lfs f2, 0x6c(r31)
    fmadds f0, f1, f3, f0
    fmadds f0, f2, f5, f0
    stfs f0, 0x68(r30)
lbl_801A043C:
    psq_l f31, 0x78(r1), 0, 0
    lfd f31, 0x70(r1)
    psq_l f30, 0x68(r1), 0, 0
    lfd f30, 0x60(r1)
    psq_l f29, 0x58(r1), 0, 0
    lfd f29, 0x50(r1)
    psq_l f28, 0x48(r1), 0, 0
    lfd f28, 0x40(r1)
    psq_l f27, 0x38(r1), 0, 0
    lfd f27, 0x30(r1)
    psq_l f26, 0x28(r1), 0, 0
    lfd f26, 0x20(r1)
    lwz r31, 0x1c(r1)
    lwz r0, 0x84(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void generateParticle() {
    nofralloc
    stwu r1, -0x1d0(r1)
    mflr r0
    stw r0, 0x1d4(r1)
    stfd f31, 0x1c0(r1)
    psq_st f31, 0x1c8(r1), 0, 0
    stfd f30, 0x1b0(r1)
    psq_st f30, 0x1b8(r1), 0, 0
    stfd f29, 0x1a0(r1)
    psq_st f29, 0x1a8(r1), 0, 0
    stfd f28, 0x190(r1)
    psq_st f28, 0x198(r1), 0, 0
    stfd f27, 0x180(r1)
    psq_st f27, 0x188(r1), 0, 0
    stfd f26, 0x170(r1)
    psq_st f26, 0x178(r1), 0, 0
    stfd f25, 0x160(r1)
    psq_st f25, 0x168(r1), 0, 0
    stfd f24, 0x150(r1)
    psq_st f24, 0x158(r1), 0, 0
    stfd f23, 0x140(r1)
    psq_st f23, 0x148(r1), 0, 0
    stfd f22, 0x130(r1)
    psq_st f22, 0x138(r1), 0, 0
    stw r31, 0x12c(r1)
    mr r31, r3
    lfs f28, lbl_8027BE00(r2)
    lfs f1, 0xc(r3)
    lfs f0, lbl_8027BE04(r2)
    fmr f27, f28
    fcmpo cr0, f1, f0
    bge lbl_801A0504
    b lbl_801A1690
lbl_801A0504:
    lfs f0, 0x30(r31)
    stfs f0, 0x70(r1)
    fmuls f1, f0, f0
    lfs f0, 0x34(r31)
    stfs f0, 0x74(r1)
    fmuls f0, f0, f0
    lfs f2, 0x38(r31)
    fadds f0, f1, f0
    fmuls f1, f2, f2
    stfs f2, 0x78(r1)
    fadds f29, f1, f0
    fcmpo cr0, f29, f28
    ble lbl_801A0584
    frsqrte f1, f29
    lfd f3, lbl_8027BE08(r2)
    lfd f2, lbl_8027BE10(r2)
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f29, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f29, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f29, f0, f2
    fmul f0, f1, f0
    fmul f0, f29, f0
    frsp f0, f0
    stfs f0, 0x18(r1)
    lfs f29, 0x18(r1)
lbl_801A0584:
    addi r3, r1, 0xdc
    bl PSMTXIdentity
    lhz r3, 0x16(r31)
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_801A0688
    lwz r4, 0x10(r31)
    cmplwi r4, 0x0
    beq lbl_801A0688
    rlwinm. r0, r3, 0, 21, 21
    beq lbl_801A0688
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 14, 15
    bne lbl_801A0688
    addi r3, r4, 0x44
    addi r4, r1, 0xac
    bl PSMTXCopy
    lfs f2, 0xac(r1)
    addi r3, r1, 0x4c
    lfs f1, 0xbc(r1)
    mr r4, r3
    lfs f0, 0xcc(r1)
    stfs f2, 0x4c(r1)
    stfs f1, 0x50(r1)
    stfs f0, 0x54(r1)
    bl PSVECNormalize
    lfs f5, 0x4c(r1)
    addi r3, r1, 0x4c
    lfs f4, 0x50(r1)
    mr r4, r3
    lfs f3, 0x54(r1)
    lfs f2, 0xb0(r1)
    lfs f1, 0xc0(r1)
    lfs f0, 0xd0(r1)
    stfs f5, 0xdc(r1)
    stfs f4, 0xec(r1)
    stfs f3, 0xfc(r1)
    stfs f2, 0x4c(r1)
    stfs f1, 0x50(r1)
    stfs f0, 0x54(r1)
    bl PSVECNormalize
    lfs f5, 0x4c(r1)
    addi r3, r1, 0x4c
    lfs f4, 0x50(r1)
    mr r4, r3
    lfs f3, 0x54(r1)
    lfs f2, 0xb4(r1)
    lfs f1, 0xc4(r1)
    lfs f0, 0xd4(r1)
    stfs f5, 0xe0(r1)
    stfs f4, 0xf0(r1)
    stfs f3, 0x100(r1)
    stfs f2, 0x4c(r1)
    stfs f1, 0x50(r1)
    stfs f0, 0x54(r1)
    bl PSVECNormalize
    lfs f0, lbl_8027BE00(r2)
    lfs f3, 0x4c(r1)
    lfs f2, 0x50(r1)
    lfs f1, 0x54(r1)
    stfs f3, 0xe4(r1)
    stfs f2, 0xf4(r1)
    stfs f1, 0x104(r1)
    stfs f0, 0x108(r1)
    stfs f0, 0xf8(r1)
    stfs f0, 0xe8(r1)
lbl_801A0688:
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_801A077C
    lwz r0, lbl_80277838(r13)
    cmplwi r0, 0x0
    bne lbl_801A06B8
    lis r3, lbl_80218848@ha
    lis r5, lbl_80218854@ha
    addi r3, r3, lbl_80218848@l
    li r4, 0x21a
    addi r5, r5, lbl_80218854@l
    bl __assert
lbl_801A06B8:
    lwz r5, lbl_80277838(r13)
    addi r3, r1, 0x40
    lfs f0, 0x24(r31)
    mr r4, r3
    lwz r5, 0x24(r5)
    lfs f1, 0xc(r5)
    fsubs f0, f1, f0
    stfs f0, 0x40(r1)
    lfs f1, 0x10(r5)
    lfs f0, 0x28(r31)
    fsubs f0, f1, f0
    stfs f0, 0x44(r1)
    lfs f1, 0x14(r5)
    lfs f0, 0x2c(r31)
    fsubs f0, f1, f0
    stfs f0, 0x48(r1)
    bl PSVECNormalize
    lwz r3, lbl_80277838(r13)
    addi r4, r1, 0x34
    bl HSD_CObjGetUpVector
    addi r3, r1, 0x34
    mr r4, r3
    bl PSVECNormalize
    addi r3, r1, 0x34
    addi r4, r1, 0x40
    addi r5, r1, 0x28
    bl PSVECCrossProduct
    addi r3, r1, 0x40
    addi r4, r1, 0x28
    addi r5, r1, 0x34
    bl PSVECCrossProduct
    lfs f8, 0x28(r1)
    lfs f7, 0x2c(r1)
    lfs f6, 0x30(r1)
    lfs f5, 0x34(r1)
    lfs f4, 0x38(r1)
    lfs f3, 0x3c(r1)
    lfs f2, 0x40(r1)
    lfs f1, 0x44(r1)
    lfs f0, 0x48(r1)
    stfs f8, 0xdc(r1)
    stfs f7, 0xec(r1)
    stfs f6, 0xfc(r1)
    stfs f5, 0xe0(r1)
    stfs f4, 0xf0(r1)
    stfs f3, 0x100(r1)
    stfs f2, 0xe4(r1)
    stfs f1, 0xf4(r1)
    stfs f0, 0x104(r1)
lbl_801A077C:
    lhz r0, 0x16(r31)
    clrlwi r0, r0, 28
    cmpwi r0, 0x1
    beq lbl_801A08E4
    lfs f0, lbl_8027BE18(r2)
    fcmpo cr0, f29, f0
    ble lbl_801A08E4
    lfs f0, 0x30(r31)
    addi r3, r1, 0x1c
    mr r4, r3
    stfs f0, 0x1c(r1)
    lfs f0, 0x34(r31)
    stfs f0, 0x20(r1)
    lfs f0, 0x38(r31)
    stfs f0, 0x24(r1)
    bl PSVECNormalize
    lfs f2, 0x24(r1)
    lfd f0, lbl_8027BE20(r2)
    fabs f1, f2
    fcmpo cr0, f1, f0
    bge lbl_801A07F4
    lfs f1, 0x20(r1)
    lfs f0, lbl_8027BE00(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801A07EC
    lfs f24, lbl_8027BE28(r2)
    b lbl_801A0804
lbl_801A07EC:
    lfs f24, lbl_8027BE2C(r2)
    b lbl_801A0804
lbl_801A07F4:
    lfs f1, 0x20(r1)
    bl atan2
    frsp f0, f1
    fmr f24, f0
lbl_801A0804:
    fmr f1, f24
    bl sin
    frsp f23, f1
    fmr f1, f24
    bl cos
    frsp f25, f1
    lfs f1, 0x24(r1)
    lfs f2, 0x20(r1)
    lfd f0, lbl_8027BE20(r2)
    fmuls f1, f1, f25
    fmadds f2, f2, f23, f1
    fabs f1, f2
    fcmpo cr0, f1, f0
    bge lbl_801A0860
    lfs f1, 0x1c(r1)
    lfs f0, lbl_8027BE00(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801A0858
    lfs f26, lbl_8027BE28(r2)
    b lbl_801A0870
lbl_801A0858:
    lfs f26, lbl_8027BE2C(r2)
    b lbl_801A0870
lbl_801A0860:
    lfs f1, 0x1c(r1)
    bl atan2
    frsp f0, f1
    fmr f26, f0
lbl_801A0870:
    fmr f1, f26
    bl sin
    frsp f24, f1
    fmr f1, f26
    bl cos
    frsp f5, f1
    lfs f4, lbl_8027BE00(r2)
    fneg f6, f23
    addi r3, r1, 0xdc
    fneg f0, f25
    stfs f4, 0x80(r1)
    fmuls f3, f6, f24
    stfs f5, 0x7c(r1)
    fmuls f2, f23, f5
    mr r5, r3
    fmuls f1, f0, f24
    stfs f24, 0x84(r1)
    fmuls f0, f25, f5
    stfs f4, 0x88(r1)
    addi r4, r1, 0x7c
    stfs f3, 0x8c(r1)
    stfs f25, 0x90(r1)
    stfs f2, 0x94(r1)
    stfs f4, 0x98(r1)
    stfs f1, 0x9c(r1)
    stfs f6, 0xa0(r1)
    stfs f0, 0xa4(r1)
    stfs f4, 0xa8(r1)
    bl PSMTXConcat
lbl_801A08E4:
    lhz r0, 0x16(r31)
    clrlwi r0, r0, 28
    cmpwi r0, 0x2
    bne lbl_801A09A8
    lfs f2, 0x104(r1)
    lfd f0, lbl_8027BE20(r2)
    fabs f1, f2
    fcmpo cr0, f1, f0
    bge lbl_801A092C
    lfs f1, 0xf4(r1)
    lfs f0, lbl_8027BE00(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801A0924
    lfs f28, lbl_8027BE28(r2)
    b lbl_801A093C
lbl_801A0924:
    lfs f28, lbl_8027BE2C(r2)
    b lbl_801A093C
lbl_801A092C:
    lfs f1, 0xf4(r1)
    bl atan2
    frsp f0, f1
    fmr f28, f0
lbl_801A093C:
    fmr f1, f28
    bl cos
    frsp f23, f1
    fmr f1, f28
    bl sin
    lfs f0, 0x104(r1)
    frsp f3, f1
    lfs f2, 0xf4(r1)
    fmuls f1, f0, f23
    lfd f0, lbl_8027BE20(r2)
    fmadds f2, f2, f3, f1
    fabs f1, f2
    fcmpo cr0, f1, f0
    bge lbl_801A0998
    lfs f1, 0xe4(r1)
    lfs f0, lbl_8027BE00(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801A0990
    lfs f27, lbl_8027BE28(r2)
    b lbl_801A09A8
lbl_801A0990:
    lfs f27, lbl_8027BE2C(r2)
    b lbl_801A09A8
lbl_801A0998:
    lfs f1, 0xe4(r1)
    bl atan2
    frsp f0, f1
    fmr f27, f0
lbl_801A09A8:
    lfs f1, 0x4c(r31)
    lfs f0, lbl_8027BE00(r2)
    fcmpo cr0, f1, f0
    bge lbl_801A0AD8
    lhz r0, 0x16(r31)
    clrlwi r0, r0, 28
    cmpwi r0, 0x5
    beq lbl_801A0A88
    bge lbl_801A09E4
    cmpwi r0, 0x0
    beq lbl_801A09F0
    blt lbl_801A0A88
    cmpwi r0, 0x3
    bge lbl_801A09F0
    b lbl_801A0A88
lbl_801A09E4:
    cmpwi r0, 0x8
    bge lbl_801A0A88
    b lbl_801A0A3C
lbl_801A09F0:
    lfs f23, 0x60(r31)
    bl HSD_Randf
    lfs f0, 0xc(r31)
    lis r0, 0x4330
    lfs f3, 0x64(r31)
    fctiwz f0, f0
    stw r0, 0x118(r1)
    lfd f2, lbl_8027BE58(r2)
    fsubs f3, f3, f23
    stfd f0, 0x110(r1)
    lwz r0, 0x114(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x11c(r1)
    lfd f0, 0x118(r1)
    fsubs f0, f0, f2
    fdivs f0, f3, f0
    fmr f30, f0
    fmadds f31, f0, f1, f23
    b lbl_801A0AD8
lbl_801A0A3C:
    lfs f23, 0x60(r31)
    bl HSD_Randf
    lfs f0, 0xc(r31)
    lis r0, 0x4330
    lfs f3, 0x64(r31)
    fctiwz f0, f0
    stw r0, 0x110(r1)
    lfd f2, lbl_8027BE58(r2)
    fsubs f3, f3, f23
    stfd f0, 0x118(r1)
    lwz r0, 0x11c(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x114(r1)
    lfd f0, 0x110(r1)
    fsubs f0, f0, f2
    fdivs f0, f3, f0
    fmr f30, f0
    fmadds f31, f0, f1, f23
    b lbl_801A0AD8
lbl_801A0A88:
    bl HSD_Randf
    lfs f0, 0xc(r31)
    lis r0, 0x4330
    lfd f3, lbl_8027BE38(r2)
    fctiwz f0, f0
    stw r0, 0x110(r1)
    lfd f2, lbl_8027BE58(r2)
    fmul f4, f3, f1
    lfd f3, lbl_8027BE30(r2)
    stfd f0, 0x118(r1)
    lfd f1, lbl_8027BE40(r2)
    lwz r0, 0x11c(r1)
    fmul f31, f3, f4
    xoris r0, r0, 0x8000
    stw r0, 0x114(r1)
    frsp f31, f31
    lfd f0, 0x110(r1)
    fsub f0, f0, f2
    fdiv f30, f1, f0
    frsp f30, f30
lbl_801A0AD8:
    lfs f26, lbl_8027BE04(r2)
    b lbl_801A1680
lbl_801A0AE0:
    lhz r0, 0x16(r31)
    clrlwi r0, r0, 28
    cmplwi r0, 0x8
    bgt lbl_801A1658
    lis r3, jumptable_80218880@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80218880@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lfs f1, 0x48(r31)
    lfs f0, lbl_8027BE00(r2)
    fcmpo cr0, f1, f0
    bge lbl_801A0B24
    fneg f24, f1
    lfs f23, lbl_8027BE04(r2)
    b lbl_801A0BB0
lbl_801A0B24:
    bl HSD_Randf
    lhz r0, 0x16(r31)
    fmr f23, f1
    clrlwi r0, r0, 28
    cmpwi r0, 0x3
    beq lbl_801A0B44
    cmpwi r0, 0x4
    bne lbl_801A0BA8
lbl_801A0B44:
    lfs f0, lbl_8027BE00(r2)
    fcmpo cr0, f23, f0
    ble lbl_801A0BA0
    frsqrte f1, f23
    lfd f3, lbl_8027BE08(r2)
    lfd f2, lbl_8027BE10(r2)
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f23, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f23, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f23, f0, f2
    fmul f0, f1, f0
    fmul f0, f23, f0
    frsp f0, f0
    stfs f0, 0x14(r1)
    lfs f0, 0x14(r1)
    b lbl_801A0BA4
lbl_801A0BA0:
    fmr f0, f23
lbl_801A0BA4:
    fmr f23, f0
lbl_801A0BA8:
    lfs f0, 0x48(r31)
    fmuls f24, f23, f0
lbl_801A0BB0:
    lhz r0, 0x16(r31)
    clrlwi r0, r0, 28
    cmpwi r0, 0x7
    beq lbl_801A0CC0
    bge lbl_801A0D0C
    cmpwi r0, 0x6
    bge lbl_801A0BD0
    b lbl_801A0D0C
lbl_801A0BD0:
    lfs f2, 0x4c(r31)
    lfs f1, lbl_8027BE00(r2)
    fcmpo cr0, f2, f1
    bge lbl_801A0C44
    fabs f3, f24
    lfd f0, lbl_8027BE20(r2)
    fadds f31, f31, f30
    fcmpo cr0, f3, f0
    bge lbl_801A0C1C
    lfs f0, 0x68(r31)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801A0C0C
    fneg f25, f2
    b lbl_801A0D48
lbl_801A0C0C:
    lfd f0, lbl_8027BE38(r2)
    fsub f25, f0, f2
    frsp f25, f25
    b lbl_801A0D48
lbl_801A0C1C:
    fmr f2, f24
    lfs f1, 0x68(r31)
    bl atan2
    frsp f2, f1
    lfd f1, lbl_8027BE48(r2)
    lfs f0, 0x4c(r31)
    fsub f1, f1, f2
    fsub f25, f1, f0
    frsp f25, f25
    b lbl_801A0D48
lbl_801A0C44:
    lfs f25, 0x60(r31)
    bl HSD_Randf
    lfs f2, 0x64(r31)
    fabs f3, f24
    lfd f0, lbl_8027BE20(r2)
    fsubs f2, f2, f25
    fcmpo cr0, f3, f0
    fmadds f31, f2, f1, f25
    bge lbl_801A0C98
    lfs f1, 0x68(r31)
    lfs f0, lbl_8027BE00(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801A0C84
    lfs f25, 0x4c(r31)
    b lbl_801A0D48
lbl_801A0C84:
    lfd f1, lbl_8027BE38(r2)
    lfs f0, 0x4c(r31)
    fadd f25, f1, f0
    frsp f25, f25
    b lbl_801A0D48
lbl_801A0C98:
    fmr f2, f24
    lfs f1, 0x68(r31)
    bl atan2
    frsp f2, f1
    lfd f0, lbl_8027BE48(r2)
    lfs f1, 0x4c(r31)
    fsub f0, f0, f2
    fadd f25, f1, f0
    frsp f25, f25
    b lbl_801A0D48
lbl_801A0CC0:
    lfs f1, 0x4c(r31)
    lfs f0, lbl_8027BE00(r2)
    fcmpo cr0, f1, f0
    bge lbl_801A0CE4
    lfd f0, lbl_8027BE48(r2)
    fadds f31, f31, f30
    fsub f25, f0, f1
    frsp f25, f25
    b lbl_801A0D48
lbl_801A0CE4:
    lfs f31, 0x60(r31)
    bl HSD_Randf
    lfs f3, 0x64(r31)
    lfd f2, lbl_8027BE48(r2)
    lfs f0, 0x4c(r31)
    fsubs f3, f3, f31
    fadd f25, f2, f0
    fmadds f31, f3, f1, f31
    frsp f25, f25
    b lbl_801A0D48
lbl_801A0D0C:
    lfs f1, 0x4c(r31)
    lfs f0, lbl_8027BE00(r2)
    fcmpo cr0, f1, f0
    bge lbl_801A0D2C
    fneg f0, f1
    fadds f31, f31, f30
    fmuls f25, f23, f0
    b lbl_801A0D48
lbl_801A0D2C:
    lfs f31, 0x60(r31)
    bl HSD_Randf
    lfs f2, 0x64(r31)
    lfs f0, 0x4c(r31)
    fsubs f2, f2, f31
    fmuls f25, f23, f0
    fmadds f31, f2, f1, f31
lbl_801A0D48:
    fmr f1, f31
    bl cos
    frsp f0, f1
    fmr f1, f31
    fmuls f0, f24, f0
    stfs f0, 0x64(r1)
    bl sin
    frsp f0, f1
    fmuls f0, f24, f0
    stfs f0, 0x68(r1)
    lhz r0, 0x16(r31)
    clrlwi r0, r0, 28
    cmpwi r0, 0x6
    beq lbl_801A0D88
    cmpwi r0, 0x7
    bne lbl_801A0DD8
lbl_801A0D88:
    bl HSD_Randf
    stfs f1, 0x6c(r1)
    lhz r0, 0x16(r31)
    clrlwi r0, r0, 28
    cmpwi r0, 0x6
    bne lbl_801A0DC4
    frsp f1, f1
    lfs f2, lbl_8027BE04(r2)
    lfs f3, 0x64(r1)
    lfs f0, 0x68(r1)
    fsubs f2, f2, f1
    fmuls f1, f3, f2
    fmuls f0, f0, f2
    stfs f1, 0x64(r1)
    stfs f0, 0x68(r1)
lbl_801A0DC4:
    lfs f1, 0x6c(r1)
    lfs f0, 0x68(r31)
    fmuls f0, f1, f0
    stfs f0, 0x6c(r1)
    b lbl_801A0DE0
lbl_801A0DD8:
    lfs f0, lbl_8027BE00(r2)
    stfs f0, 0x6c(r1)
lbl_801A0DE0:
    fmr f1, f25
    bl sin
    frsp f0, f1
    fmr f1, f31
    fmuls f24, f29, f0
    bl cos
    frsp f0, f1
    fmr f1, f31
    fmuls f0, f24, f0
    stfs f0, 0x4c(r1)
    bl sin
    frsp f0, f1
    fmr f1, f25
    fmuls f0, f24, f0
    stfs f0, 0x50(r1)
    bl cos
    frsp f0, f1
    fmuls f0, f29, f0
    stfs f0, 0x54(r1)
    lhz r0, 0x16(r31)
    clrlwi r0, r0, 28
    cmpwi r0, 0x3
    bne lbl_801A0E5C
    lfs f2, 0x4c(r1)
    fmuls f0, f0, f23
    lfs f1, 0x50(r1)
    fmuls f2, f2, f23
    fmuls f1, f1, f23
    stfs f0, 0x54(r1)
    stfs f2, 0x4c(r1)
    stfs f1, 0x50(r1)
lbl_801A0E5C:
    addi r4, r1, 0x64
    addi r3, r1, 0xdc
    mr r5, r4
    bl PSMTXMultVec
    lfs f1, 0x64(r1)
    addi r4, r1, 0x4c
    lfs f0, 0x24(r31)
    mr r5, r4
    lfs f2, 0x68(r1)
    addi r3, r1, 0xdc
    fadds f0, f1, f0
    lfs f1, 0x6c(r1)
    stfs f0, 0x64(r1)
    lfs f0, 0x28(r31)
    fadds f0, f2, f0
    stfs f0, 0x68(r1)
    lfs f0, 0x2c(r31)
    fadds f0, f1, f0
    stfs f0, 0x6c(r1)
    bl PSMTXMultVec
    lfs f0, 0x40(r31)
    li r5, 0x0
    li r10, 0x0
    stfs f0, 0x8(r1)
    stw r31, 0xc(r1)
    lbz r3, 0x19(r31)
    lbz r4, 0x18(r31)
    lwz r6, 0x4(r31)
    lbz r7, 0x1a(r31)
    lwz r8, 0x20(r31)
    lhz r9, 0x1e(r31)
    lfs f1, 0x64(r1)
    lfs f2, 0x68(r1)
    lfs f3, 0x6c(r1)
    lfs f4, 0x4c(r1)
    lfs f5, 0x50(r1)
    lfs f6, 0x54(r1)
    lfs f7, 0x44(r31)
    lfs f8, 0x3c(r31)
    bl psGenerateParticle
    b lbl_801A1674
    bl HSD_Randf
    lfs f0, 0x60(r31)
    addi r4, r1, 0x64
    mr r5, r4
    addi r3, r1, 0xdc
    fmuls f0, f1, f0
    stfs f0, 0x64(r1)
    lfs f0, 0x64(r31)
    fmuls f0, f1, f0
    stfs f0, 0x68(r1)
    lfs f0, 0x68(r31)
    fmuls f0, f1, f0
    stfs f0, 0x6c(r1)
    bl PSMTXMultVec
    lfs f1, 0x64(r1)
    addi r3, r1, 0xdc
    lfs f0, 0x24(r31)
    addi r4, r1, 0x70
    lfs f2, 0x68(r1)
    addi r5, r1, 0x4c
    fadds f0, f1, f0
    lfs f1, 0x6c(r1)
    stfs f0, 0x64(r1)
    lfs f0, 0x28(r31)
    fadds f0, f2, f0
    stfs f0, 0x68(r1)
    lfs f0, 0x2c(r31)
    fadds f0, f1, f0
    stfs f0, 0x6c(r1)
    bl PSMTXMultVec
    lfs f0, 0x40(r31)
    li r5, 0x0
    li r10, 0x0
    stfs f0, 0x8(r1)
    stw r31, 0xc(r1)
    lbz r3, 0x19(r31)
    lbz r4, 0x18(r31)
    lwz r6, 0x4(r31)
    lbz r7, 0x1a(r31)
    lwz r8, 0x20(r31)
    lhz r9, 0x1e(r31)
    lfs f1, 0x64(r1)
    lfs f2, 0x68(r1)
    lfs f3, 0x6c(r1)
    lfs f4, 0x4c(r1)
    lfs f5, 0x50(r1)
    lfs f6, 0x54(r1)
    lfs f7, 0x44(r31)
    lfs f8, 0x3c(r31)
    bl psGenerateParticle
    b lbl_801A1674
    lfs f1, 0x48(r31)
    lfs f0, lbl_8027BE00(r2)
    fcmpo cr0, f1, f0
    bge lbl_801A0FE4
    lfs f1, lbl_8027BE04(r2)
    b lbl_801A0FE8
lbl_801A0FE4:
    bl HSD_Randf
lbl_801A0FE8:
    lfs f2, 0x4c(r31)
    fmr f23, f1
    lfs f0, lbl_8027BE00(r2)
    fcmpo cr0, f2, f0
    bge lbl_801A1004
    fadds f4, f31, f30
    b lbl_801A101C
lbl_801A1004:
    bl HSD_Randf
    lfd f2, lbl_8027BE38(r2)
    lfd f0, lbl_8027BE30(r2)
    fmul f1, f2, f1
    fmul f4, f0, f1
    frsp f4, f4
lbl_801A101C:
    stfs f29, 0x60(r31)
    fmr f31, f4
    lfs f1, lbl_8027BE00(r2)
    fmr f5, f23
    stfs f27, 0x8(r1)
    fmr f8, f28
    fmr f2, f1
    stw r31, 0xc(r1)
    fmr f3, f1
    fmr f6, f1
    li r5, 0x0
    lwz r0, 0x4(r31)
    lbz r3, 0x19(r31)
    li r10, 0x0
    lbz r4, 0x18(r31)
    lbz r7, 0x1a(r31)
    ori r6, r0, 0x4
    lwz r8, 0x20(r31)
    lhz r9, 0x1e(r31)
    lfs f7, 0x44(r31)
    bl psGenerateParticle
    b lbl_801A1674
    bl HSD_Randf
    stfs f1, 0x64(r1)
    bl HSD_Randf
    stfs f1, 0x68(r1)
    bl HSD_Randf
    stfs f1, 0x6c(r1)
    lhz r0, 0x90(r31)
    cmplwi r0, 0x7
    bgt lbl_801A12E8
    lis r3, jumptable_80218860@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80218860@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lfs f1, 0x64(r1)
    lfs f0, lbl_8027BE50(r2)
    fcmpo cr0, f1, f0
    ble lbl_801A10C8
    lfs f0, lbl_8027BE04(r2)
    b lbl_801A10CC
lbl_801A10C8:
    lfs f0, lbl_8027BE00(r2)
lbl_801A10CC:
    stfs f0, 0x64(r1)
    b lbl_801A12E8
    lfs f1, 0x68(r1)
    lfs f0, lbl_8027BE50(r2)
    fcmpo cr0, f1, f0
    ble lbl_801A10EC
    lfs f0, lbl_8027BE04(r2)
    b lbl_801A10F0
lbl_801A10EC:
    lfs f0, lbl_8027BE00(r2)
lbl_801A10F0:
    stfs f0, 0x68(r1)
    b lbl_801A12E8
    bl HSD_Randf
    lfs f2, 0x60(r31)
    lfs f0, 0x64(r31)
    fadds f0, f2, f0
    fdivs f0, f2, f0
    fcmpo cr0, f1, f0
    ble lbl_801A1138
    lfs f1, 0x68(r1)
    lfs f0, lbl_8027BE50(r2)
    fcmpo cr0, f1, f0
    ble lbl_801A112C
    lfs f0, lbl_8027BE04(r2)
    b lbl_801A1130
lbl_801A112C:
    lfs f0, lbl_8027BE00(r2)
lbl_801A1130:
    stfs f0, 0x68(r1)
    b lbl_801A12E8
lbl_801A1138:
    lfs f1, 0x64(r1)
    lfs f0, lbl_8027BE50(r2)
    fcmpo cr0, f1, f0
    ble lbl_801A1150
    lfs f0, lbl_8027BE04(r2)
    b lbl_801A1154
lbl_801A1150:
    lfs f0, lbl_8027BE00(r2)
lbl_801A1154:
    stfs f0, 0x64(r1)
    b lbl_801A12E8
    frsp f1, f1
    lfs f0, lbl_8027BE50(r2)
    fcmpo cr0, f1, f0
    ble lbl_801A1174
    lfs f0, lbl_8027BE04(r2)
    b lbl_801A1178
lbl_801A1174:
    lfs f0, lbl_8027BE00(r2)
lbl_801A1178:
    stfs f0, 0x6c(r1)
    b lbl_801A12E8
    bl HSD_Randf
    lfs f2, 0x60(r31)
    lfs f0, 0x68(r31)
    fadds f0, f2, f0
    fdivs f0, f2, f0
    fcmpo cr0, f1, f0
    ble lbl_801A11C0
    lfs f1, 0x6c(r1)
    lfs f0, lbl_8027BE50(r2)
    fcmpo cr0, f1, f0
    ble lbl_801A11B4
    lfs f0, lbl_8027BE04(r2)
    b lbl_801A11B8
lbl_801A11B4:
    lfs f0, lbl_8027BE00(r2)
lbl_801A11B8:
    stfs f0, 0x6c(r1)
    b lbl_801A12E8
lbl_801A11C0:
    lfs f1, 0x64(r1)
    lfs f0, lbl_8027BE50(r2)
    fcmpo cr0, f1, f0
    ble lbl_801A11D8
    lfs f0, lbl_8027BE04(r2)
    b lbl_801A11DC
lbl_801A11D8:
    lfs f0, lbl_8027BE00(r2)
lbl_801A11DC:
    stfs f0, 0x64(r1)
    b lbl_801A12E8
    bl HSD_Randf
    lfs f2, 0x64(r31)
    lfs f0, 0x68(r31)
    fadds f0, f2, f0
    fdivs f0, f2, f0
    fcmpo cr0, f1, f0
    ble lbl_801A1224
    lfs f1, 0x6c(r1)
    lfs f0, lbl_8027BE50(r2)
    fcmpo cr0, f1, f0
    ble lbl_801A1218
    lfs f0, lbl_8027BE04(r2)
    b lbl_801A121C
lbl_801A1218:
    lfs f0, lbl_8027BE00(r2)
lbl_801A121C:
    stfs f0, 0x6c(r1)
    b lbl_801A12E8
lbl_801A1224:
    lfs f1, 0x68(r1)
    lfs f0, lbl_8027BE50(r2)
    fcmpo cr0, f1, f0
    ble lbl_801A123C
    lfs f0, lbl_8027BE04(r2)
    b lbl_801A1240
lbl_801A123C:
    lfs f0, lbl_8027BE00(r2)
lbl_801A1240:
    stfs f0, 0x68(r1)
    b lbl_801A12E8
    bl HSD_Randf
    lfs f5, 0x68(r31)
    lfs f0, 0x64(r31)
    lfs f6, 0x60(r31)
    fadds f3, f0, f5
    lfs f4, lbl_8027BE04(r2)
    fmuls f2, f0, f5
    fmuls f0, f6, f0
    fmadds f2, f6, f3, f2
    fdivs f2, f4, f2
    fmuls f0, f2, f0
    fcmpo cr0, f1, f0
    bge lbl_801A129C
    lfs f1, 0x6c(r1)
    lfs f0, lbl_8027BE50(r2)
    fcmpo cr0, f1, f0
    ble lbl_801A1290
    b lbl_801A1294
lbl_801A1290:
    lfs f4, lbl_8027BE00(r2)
lbl_801A1294:
    stfs f4, 0x6c(r1)
    b lbl_801A12E8
lbl_801A129C:
    fmuls f0, f6, f5
    fnmsubs f0, f2, f0, f4
    fcmpo cr0, f1, f0
    ble lbl_801A12CC
    lfs f1, 0x68(r1)
    lfs f0, lbl_8027BE50(r2)
    fcmpo cr0, f1, f0
    ble lbl_801A12C0
    b lbl_801A12C4
lbl_801A12C0:
    lfs f4, lbl_8027BE00(r2)
lbl_801A12C4:
    stfs f4, 0x68(r1)
    b lbl_801A12E8
lbl_801A12CC:
    lfs f1, 0x64(r1)
    lfs f0, lbl_8027BE50(r2)
    fcmpo cr0, f1, f0
    ble lbl_801A12E0
    b lbl_801A12E4
lbl_801A12E0:
    lfs f4, lbl_8027BE00(r2)
lbl_801A12E4:
    stfs f4, 0x64(r1)
lbl_801A12E8:
    lfs f3, 0x64(r1)
    addi r3, r1, 0xdc
    lfs f2, lbl_8027BE50(r2)
    addi r4, r1, 0x58
    lfs f1, 0x68(r1)
    addi r5, r1, 0x64
    lfs f0, 0x6c(r1)
    fsubs f5, f3, f2
    fsubs f4, f1, f2
    fsubs f3, f0, f2
    stfs f5, 0x64(r1)
    stfs f4, 0x68(r1)
    stfs f3, 0x6c(r1)
    lfs f0, 0x78(r31)
    lfs f1, 0x6c(r31)
    fmuls f0, f0, f4
    lfs f2, 0x84(r31)
    fmadds f0, f1, f5, f0
    fmadds f0, f2, f3, f0
    stfs f0, 0x58(r1)
    lfs f0, 0x7c(r31)
    lfs f1, 0x70(r31)
    fmuls f0, f0, f4
    lfs f2, 0x88(r31)
    fmadds f0, f1, f5, f0
    fmadds f0, f2, f3, f0
    stfs f0, 0x5c(r1)
    lfs f0, 0x80(r31)
    lfs f1, 0x74(r31)
    fmuls f0, f0, f4
    lfs f2, 0x8c(r31)
    fmadds f0, f1, f5, f0
    fmadds f0, f2, f3, f0
    stfs f0, 0x60(r1)
    bl PSMTXMultVec
    lfs f1, 0x64(r1)
    lfs f0, 0x24(r31)
    lfs f3, 0x68(r1)
    fadds f1, f1, f0
    lfs f2, 0x6c(r1)
    lfs f0, lbl_8027BE00(r2)
    stfs f1, 0x64(r1)
    lfs f1, 0x28(r31)
    fadds f1, f3, f1
    stfs f1, 0x68(r1)
    lfs f1, 0x2c(r31)
    fadds f1, f2, f1
    stfs f1, 0x6c(r1)
    lfs f2, 0x84(r31)
    lfs f1, 0x88(r31)
    lfs f3, 0x8c(r31)
    fmuls f2, f2, f2
    fmuls f1, f1, f1
    fmuls f3, f3, f3
    fadds f1, f2, f1
    fadds f4, f3, f1
    fcmpo cr0, f4, f0
    ble lbl_801A141C
    frsqrte f1, f4
    lfd f3, lbl_8027BE08(r2)
    lfd f2, lbl_8027BE10(r2)
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f4, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f4, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f4, f0, f2
    fmul f0, f1, f0
    fmul f0, f4, f0
    frsp f0, f0
    stfs f0, 0x10(r1)
    lfs f4, 0x10(r1)
lbl_801A141C:
    fdivs f1, f29, f4
    lfs f0, 0x84(r31)
    addi r4, r1, 0x4c
    addi r3, r1, 0xdc
    mr r5, r4
    fmuls f0, f0, f1
    stfs f0, 0x4c(r1)
    lfs f0, 0x88(r31)
    fmuls f0, f0, f1
    stfs f0, 0x50(r1)
    lfs f0, 0x8c(r31)
    fmuls f0, f0, f1
    stfs f0, 0x54(r1)
    bl PSMTXMultVec
    lfs f0, 0x40(r31)
    li r5, 0x0
    li r10, 0x0
    stfs f0, 0x8(r1)
    stw r31, 0xc(r1)
    lbz r3, 0x19(r31)
    lbz r4, 0x18(r31)
    lwz r6, 0x4(r31)
    lbz r7, 0x1a(r31)
    lwz r8, 0x20(r31)
    lhz r9, 0x1e(r31)
    lfs f1, 0x64(r1)
    lfs f2, 0x68(r1)
    lfs f3, 0x6c(r1)
    lfs f4, 0x4c(r1)
    lfs f5, 0x50(r1)
    lfs f6, 0x54(r1)
    lfs f7, 0x44(r31)
    lfs f8, 0x3c(r31)
    bl psGenerateParticle
    b lbl_801A1674
    lfs f1, lbl_8027BE00(r2)
    lfs f0, 0x68(r31)
    fcmpu cr0, f1, f0
    bne lbl_801A14CC
    bl HSD_Randf
    lfd f0, lbl_8027BE38(r2)
    fmul f0, f0, f1
    frsp f0, f0
    b lbl_801A14D8
lbl_801A14CC:
    bl HSD_Randf
    lfs f0, 0x68(r31)
    fmuls f0, f0, f1
lbl_801A14D8:
    fmr f23, f0
    bl HSD_Randf
    lfd f0, lbl_8027BE38(r2)
    lfd f2, lbl_8027BE30(r2)
    fmul f1, f0, f1
    lfs f24, 0x48(r31)
    lfs f0, lbl_8027BE00(r2)
    fcmpo cr0, f24, f0
    fmul f22, f2, f1
    frsp f22, f22
    bge lbl_801A150C
    fneg f25, f24
    b lbl_801A1514
lbl_801A150C:
    bl HSD_Randf
    fmuls f25, f24, f1
lbl_801A1514:
    fmr f1, f22
    bl cos
    frsp f24, f1
    fmr f1, f23
    bl sin
    frsp f0, f1
    fmr f1, f22
    fmuls f0, f0, f24
    stfs f0, 0x4c(r1)
    bl sin
    frsp f24, f1
    fmr f1, f23
    bl sin
    frsp f0, f1
    fmr f1, f23
    fmuls f0, f0, f24
    stfs f0, 0x50(r1)
    bl cos
    frsp f0, f1
    addi r3, r1, 0xdc
    addi r4, r1, 0x4c
    addi r5, r1, 0x64
    stfs f0, 0x54(r1)
    bl PSMTXMultVec
    lfs f2, 0x64(r1)
    lfs f5, 0x60(r31)
    lfs f0, 0x68(r1)
    lfs f1, 0x6c(r1)
    fmuls f2, f2, f5
    fmuls f4, f0, f5
    lfs f0, lbl_8027BE00(r2)
    fmuls f3, f1, f5
    stfs f2, 0x4c(r1)
    stfs f4, 0x50(r1)
    stfs f3, 0x54(r1)
    lfs f1, 0x48(r31)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801A15D4
    fcmpo cr0, f5, f0
    bge lbl_801A15D4
    fdivs f0, f25, f1
    fmuls f2, f2, f0
    fmuls f1, f4, f0
    fmuls f0, f3, f0
    stfs f2, 0x4c(r1)
    stfs f1, 0x50(r1)
    stfs f0, 0x54(r1)
lbl_801A15D4:
    lfs f1, 0x64(r1)
    li r5, 0x0
    lfs f0, 0x24(r31)
    li r10, 0x0
    lfs f2, 0x68(r1)
    fmadds f0, f25, f1, f0
    lfs f1, 0x6c(r1)
    stfs f0, 0x64(r1)
    lfs f0, 0x28(r31)
    fmadds f0, f25, f2, f0
    stfs f0, 0x68(r1)
    lfs f0, 0x2c(r31)
    fmadds f0, f25, f1, f0
    stfs f0, 0x6c(r1)
    lfs f0, 0x40(r31)
    stfs f0, 0x8(r1)
    stw r31, 0xc(r1)
    lbz r3, 0x19(r31)
    lbz r4, 0x18(r31)
    lwz r6, 0x4(r31)
    lbz r7, 0x1a(r31)
    lwz r8, 0x20(r31)
    lhz r9, 0x1e(r31)
    lfs f1, 0x64(r1)
    lfs f2, 0x68(r1)
    lfs f3, 0x6c(r1)
    lfs f4, 0x4c(r1)
    lfs f5, 0x50(r1)
    lfs f6, 0x54(r1)
    lfs f7, 0x44(r31)
    lfs f8, 0x3c(r31)
    bl psGenerateParticle
    b lbl_801A1674
lbl_801A1658:
    lwz r12, lbl_80277840(r13)
    cmplwi r12, 0x0
    beq lbl_801A1674
    mr r3, r31
    addi r4, r1, 0xdc
    mtctr r12
    bctrl
lbl_801A1674:
    lfs f0, 0xc(r31)
    fsubs f0, f0, f26
    stfs f0, 0xc(r31)
lbl_801A1680:
    lfs f1, 0xc(r31)
    fcmpo cr0, f1, f26
    cror eq, gt, eq
    beq lbl_801A0AE0
lbl_801A1690:
    psq_l f31, 0x1c8(r1), 0, 0
    lfd f31, 0x1c0(r1)
    psq_l f30, 0x1b8(r1), 0, 0
    lfd f30, 0x1b0(r1)
    psq_l f29, 0x1a8(r1), 0, 0
    lfd f29, 0x1a0(r1)
    psq_l f28, 0x198(r1), 0, 0
    lfd f28, 0x190(r1)
    psq_l f27, 0x188(r1), 0, 0
    lfd f27, 0x180(r1)
    psq_l f26, 0x178(r1), 0, 0
    lfd f26, 0x170(r1)
    psq_l f25, 0x168(r1), 0, 0
    lfd f25, 0x160(r1)
    psq_l f24, 0x158(r1), 0, 0
    lfd f24, 0x150(r1)
    psq_l f23, 0x148(r1), 0, 0
    lfd f23, 0x140(r1)
    psq_l f22, 0x138(r1), 0, 0
    lfd f22, 0x130(r1)
    lwz r0, 0x1d4(r1)
    lwz r31, 0x12c(r1)
    mtlr r0
    addi r1, r1, 0x1d0
    blr
}

asm void psExecGenerator() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    mr r29, r3
    b lbl_801A1744
lbl_801A1718:
    lwz r31, 0x4(r3)
    mr r3, r31
    bl fixGeneratorJObj
    lwz r3, lbl_80277828(r13)
    bl HSD_SListRemove
    stw r3, lbl_80277828(r13)
    lwz r3, 0x10(r31)
    cmplwi r3, 0x0
    beq lbl_801A1744
    bl HSD_JObjUnref
    stw r30, 0x10(r31)
lbl_801A1744:
    lwz r3, lbl_80277828(r13)
    cmplwi r3, 0x0
    bne lbl_801A1718
    li r0, 0x0
    lwz r30, lbl_80277830(r13)
    stw r0, lbl_8027782C(r13)
    b lbl_801A1A70
lbl_801A1760:
    lbz r3, 0x19(r30)
    li r4, 0x1
    addi r0, r3, 0x10
    slw r0, r4, r0
    and. r0, r29, r0
    beq lbl_801A1784
    stw r30, lbl_8027782C(r13)
    lwz r30, 0x0(r30)
    b lbl_801A1A70
lbl_801A1784:
    lwz r0, 0x4(r30)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_801A179C
    stw r30, lbl_8027782C(r13)
    lwz r30, 0x0(r30)
    b lbl_801A1A70
lbl_801A179C:
    lhz r0, 0x16(r30)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_801A18CC
    lwz r31, 0x10(r30)
    cmplwi r31, 0x0
    beq lbl_801A18CC
    beq lbl_801A17F8
    bne lbl_801A17CC
    la r3, lbl_80276BBC(r13)
    li r4, 0x25d
    la r5, lbl_80276BC4(r13)
    bl __assert
lbl_801A17CC:
    lwz r4, 0x14(r31)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801A17E8
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801A17E8
    li r3, 0x1
lbl_801A17E8:
    cmpwi r3, 0x0
    beq lbl_801A17F8
    mr r3, r31
    bl HSD_JObjSetupMatrixSub
lbl_801A17F8:
    lhz r0, 0x16(r30)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_801A1828
    lwz r3, 0x10(r30)
    lfs f0, 0x50(r3)
    stfs f0, 0x24(r30)
    lwz r3, 0x10(r30)
    lfs f0, 0x60(r3)
    stfs f0, 0x28(r30)
    lwz r3, 0x10(r30)
    lfs f0, 0x70(r3)
    stfs f0, 0x2c(r30)
lbl_801A1828:
    lhz r0, 0x16(r30)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_801A1878
    lwz r4, 0x54(r30)
    cmplwi r4, 0x0
    beq lbl_801A1878
    lwz r0, 0x4(r4)
    cmplw r0, r30
    bne lbl_801A1878
    lwz r3, 0x10(r30)
    lfs f0, 0x50(r3)
    stfs f0, 0x8(r4)
    lwz r4, 0x10(r30)
    lwz r3, 0x54(r30)
    lfs f0, 0x60(r4)
    stfs f0, 0xc(r3)
    lwz r4, 0x10(r30)
    lwz r3, 0x54(r30)
    lfs f0, 0x70(r4)
    stfs f0, 0x10(r3)
lbl_801A1878:
    lhz r0, 0x16(r30)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_801A18AC
    lwz r4, 0x54(r30)
    cmplwi r4, 0x0
    beq lbl_801A18AC
    lwz r0, 0x4(r4)
    cmplw r0, r30
    bne lbl_801A18AC
    lwz r3, 0x10(r30)
    addi r4, r4, 0x24
    addi r3, r3, 0x44
    bl HSD_MtxGetScale
lbl_801A18AC:
    lhz r0, 0x16(r30)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_801A18CC
    lwz r3, 0x10(r30)
    lwz r4, 0x54(r30)
    addi r3, r3, 0x44
    addi r4, r4, 0x14
    bl HSD_MtxGetRotation
lbl_801A18CC:
    lfs f1, 0x8(r30)
    lfs f0, lbl_8027BE00(r2)
    fcmpo cr0, f1, f0
    bge lbl_801A18EC
    lfs f0, 0xc(r30)
    fsubs f0, f0, f1
    stfs f0, 0xc(r30)
    b lbl_801A1900
lbl_801A18EC:
    bl HSD_Randf
    lfs f2, 0x8(r30)
    lfs f0, 0xc(r30)
    fmadds f0, f2, f1, f0
    stfs f0, 0xc(r30)
lbl_801A1900:
    lfs f1, 0xc(r30)
    lfs f0, lbl_8027BE04(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801A1920
    mr r3, r30
    bl generateParticle
    stfs f1, 0xc(r30)
lbl_801A1920:
    lhz r3, 0x14(r30)
    cmplwi r3, 0x0
    beq lbl_801A1A68
    subi r3, r3, 0x1
    clrlwi. r0, r3, 16
    sth r3, 0x14(r30)
    bne lbl_801A1A68
    lwz r12, 0x5c(r30)
    lwz r31, lbl_8027782C(r13)
    cmplwi r12, 0x0
    beq lbl_801A1958
    mr r3, r30
    mtctr r12
    bctrl
lbl_801A1958:
    lhz r0, 0x16(r30)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_801A196C
    mr r3, r30
    bl psKillGeneratorChild
lbl_801A196C:
    lwz r0, 0x50(r30)
    cmplwi r0, 0x0
    beq lbl_801A1990
    lfs f0, lbl_8027BE00(r2)
    li r0, 0x1
    mr r31, r30
    stfs f0, 0x8(r30)
    sth r0, 0x14(r30)
    b lbl_801A1A4C
lbl_801A1990:
    lhz r3, 0x16(r30)
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_801A19EC
    lwz r0, 0x10(r30)
    cmplwi r0, 0x0
    beq lbl_801A19EC
    rlwinm. r0, r3, 0, 18, 20
    beq lbl_801A19EC
    lwz r3, 0x54(r30)
    cmplwi r3, 0x0
    beq lbl_801A19EC
    lwz r0, 0x4(r3)
    cmplw r0, r30
    bne lbl_801A19EC
    lhz r0, 0x32(r3)
    cmplwi r0, 0x1
    beq lbl_801A19EC
    lfs f0, lbl_8027BE00(r2)
    li r0, 0x1
    mr r31, r30
    stfs f0, 0x8(r30)
    sth r0, 0x14(r30)
    b lbl_801A1A4C
lbl_801A19EC:
    cmplwi r31, 0x0
    bne lbl_801A1A00
    lwz r0, 0x0(r30)
    stw r0, lbl_80277830(r13)
    b lbl_801A1A08
lbl_801A1A00:
    lwz r0, 0x0(r30)
    stw r0, 0x0(r31)
lbl_801A1A08:
    lwz r0, 0x54(r30)
    cmplwi r0, 0x0
    beq lbl_801A1A1C
    mr r3, r30
    bl psRemoveGeneratorAppSRT
lbl_801A1A1C:
    lwz r0, lbl_80277834(r13)
    stw r0, 0x0(r30)
    lhz r3, lbl_8027781C(r13)
    stw r30, lbl_80277834(r13)
    subi r0, r3, 0x1
    sth r0, lbl_8027781C(r13)
    lwz r3, 0x10(r30)
    cmplwi r3, 0x0
    beq lbl_801A1A4C
    bl HSD_JObjUnref
    li r0, 0x0
    stw r0, 0x10(r30)
lbl_801A1A4C:
    cmplwi r31, 0x0
    stw r31, lbl_8027782C(r13)
    beq lbl_801A1A60
    lwz r30, 0x0(r31)
    b lbl_801A1A70
lbl_801A1A60:
    lwz r30, lbl_80277830(r13)
    b lbl_801A1A70
lbl_801A1A68:
    stw r30, lbl_8027782C(r13)
    lwz r30, 0x0(r30)
lbl_801A1A70:
    cmplwi r30, 0x0
    bne lbl_801A1760
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void psCreateGeneratorIDJObjD() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r6
    bl psCreateGeneratorID
    mr. r31, r3
    bne lbl_801A1AC0
    li r3, 0x0
    b lbl_801A1B28
lbl_801A1AC0:
    beq lbl_801A1B04
    cmplwi r30, 0x0
    stw r30, 0x10(r31)
    beq lbl_801A1B04
    beq lbl_801A1B04
    lhz r3, 0x4(r30)
    addi r0, r3, 0x1
    sth r0, 0x4(r30)
    lhz r0, 0x4(r30)
    cmplwi r0, 0xffff
    bne lbl_801A1B04
    lis r3, lbl_802188A4@ha
    lis r5, lbl_802188B0@ha
    addi r3, r3, lbl_802188A4@l
    li r4, 0x5d
    addi r5, r5, lbl_802188B0@l
    bl __assert
lbl_801A1B04:
    lwz r0, 0x4(r31)
    li r4, 0x700
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_801A1B18
    li r4, 0x500
lbl_801A1B18:
    lhz r0, 0x16(r31)
    mr r3, r31
    or r0, r0, r4
    sth r0, 0x16(r31)
lbl_801A1B28:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void psCreateGeneratorID() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_26
    mr r27, r4
    mr r26, r3
    cmpwi r27, 0x40
    blt lbl_801A1B6C
    li r3, 0x0
    b lbl_801A2258
lbl_801A1B6C:
    cmpwi r26, 0x8
    blt lbl_801A1B7C
    li r3, 0x0
    b lbl_801A2258
lbl_801A1B7C:
    lis r3, lbl_8024AA70@ha
    slwi r30, r27, 2
    addi r3, r3, lbl_8024AA70@l
    lwzx r0, r3, r30
    cmpw r5, r0
    blt lbl_801A1B9C
    li r3, 0x0
    b lbl_801A2258
lbl_801A1B9C:
    lis r3, lbl_8024AB70@ha
    slwi r28, r5, 2
    addi r31, r3, lbl_8024AB70@l
    lwzx r3, r31, r30
    lwzx r0, r3, r28
    cmplwi r0, 0x0
    bne lbl_801A1BC0
    li r3, 0x0
    b lbl_801A2258
lbl_801A1BC0:
    lwz r0, lbl_80277834(r13)
    cmplwi r0, 0x0
    bne lbl_801A1BE4
    li r3, 0x94
    bl HSD_Alloc
    stw r3, lbl_80277834(r13)
    li r4, 0x0
    li r5, 0x94
    bl memset
lbl_801A1BE4:
    lwz r29, lbl_80277834(r13)
    cmplwi r29, 0x0
    bne lbl_801A1BF8
    li r29, 0x0
    b lbl_801A1CB0
lbl_801A1BF8:
    lhz r3, lbl_8027781C(r13)
    lhz r0, lbl_80277816(r13)
    addi r3, r3, 0x1
    clrlwi r4, r3, 16
    sth r3, lbl_8027781C(r13)
    cmplw r4, r0
    ble lbl_801A1C18
    sth r4, lbl_80277816(r13)
lbl_801A1C18:
    lwz r3, lbl_8027782C(r13)
    lwz r0, 0x0(r29)
    cmplwi r3, 0x0
    stw r0, lbl_80277834(r13)
    beq lbl_801A1C38
    lwz r3, 0x0(r3)
    cmplwi r3, 0x0
    bne lbl_801A1C68
lbl_801A1C38:
    lwz r3, lbl_80277830(r13)
    cmplwi r3, 0x0
    bne lbl_801A1C54
    li r0, 0x0
    stw r0, 0x0(r29)
    stw r29, lbl_80277830(r13)
    b lbl_801A1C7C
lbl_801A1C54:
    lwz r0, 0x0(r3)
    stw r0, 0x0(r29)
    lwz r3, lbl_80277830(r13)
    stw r29, 0x0(r3)
    b lbl_801A1C7C
lbl_801A1C68:
    lwz r0, 0x0(r3)
    stw r0, 0x0(r29)
    lwz r3, lbl_8027782C(r13)
    lwz r3, 0x0(r3)
    stw r29, 0x0(r3)
lbl_801A1C7C:
    lhz r3, lbl_80276BB8(r13)
    addi r3, r3, 0x1
    clrlwi r0, r3, 16
    sth r3, lbl_80276BB8(r13)
    cmplwi r0, 0x100
    bge lbl_801A1C9C
    li r0, 0x100
    sth r0, lbl_80276BB8(r13)
lbl_801A1C9C:
    lhz r3, lbl_80276BB8(r13)
    li r0, 0x0
    sth r3, 0x1c(r29)
    stw r0, 0x54(r29)
    stw r0, 0x58(r29)
lbl_801A1CB0:
    cmplwi r29, 0x0
    beq lbl_801A2254
    lwzx r3, r31, r30
    lfs f3, lbl_8027BE00(r2)
    lwzx r3, r3, r28
    lhz r0, 0x0(r3)
    sth r0, 0x16(r29)
    stb r27, 0x18(r29)
    stb r26, 0x19(r29)
    lwzx r3, r31, r30
    lwzx r3, r3, r28
    lwz r0, 0x8(r3)
    stw r0, 0x4(r29)
    lwzx r3, r31, r30
    lwzx r3, r3, r28
    lhz r0, 0x2(r3)
    stb r0, 0x1a(r29)
    lwzx r3, r31, r30
    lwzx r3, r3, r28
    lhz r0, 0x6(r3)
    sth r0, 0x1e(r29)
    lwzx r3, r31, r30
    lwzx r3, r3, r28
    lhz r0, 0x4(r3)
    sth r0, 0x14(r29)
    stfs f3, 0x2c(r29)
    stfs f3, 0x28(r29)
    stfs f3, 0x24(r29)
    lwzx r3, r31, r30
    lwzx r3, r3, r28
    lfs f0, 0x14(r3)
    stfs f0, 0x30(r29)
    lwzx r3, r31, r30
    lwzx r3, r3, r28
    lfs f0, 0x18(r3)
    stfs f0, 0x34(r29)
    lwzx r3, r31, r30
    lwzx r3, r3, r28
    lfs f0, 0x1c(r3)
    stfs f0, 0x38(r29)
    lwzx r3, r31, r30
    lwzx r3, r3, r28
    lfs f0, 0xc(r3)
    stfs f0, 0x3c(r29)
    lwzx r3, r31, r30
    lwzx r3, r3, r28
    lfs f0, 0x10(r3)
    stfs f0, 0x40(r29)
    lwzx r3, r31, r30
    lwzx r3, r3, r28
    lfs f0, 0x2c(r3)
    stfs f0, 0x44(r29)
    lwzx r3, r31, r30
    lwzx r3, r3, r28
    addi r0, r3, 0x3c
    stw r0, 0x20(r29)
    lwzx r3, r31, r30
    lwzx r3, r3, r28
    lfs f0, 0x20(r3)
    stfs f0, 0x48(r29)
    lwzx r3, r31, r30
    lwzx r3, r3, r28
    lfs f0, 0x24(r3)
    stfs f0, 0x4c(r29)
    lwzx r3, r31, r30
    lwzx r3, r3, r28
    lfs f0, 0x28(r3)
    stfs f0, 0x8(r29)
    lwz r0, 0x4(r29)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_801A1E08
    lfs f1, 0x8(r29)
    fcmpo cr0, f1, f3
    bge lbl_801A1DFC
    lfs f2, lbl_8027BE04(r2)
    lfs f0, lbl_8027BE18(r2)
    fadds f1, f2, f1
    fcmpo cr0, f1, f0
    ble lbl_801A1DF0
    b lbl_801A1DF4
lbl_801A1DF0:
    fmr f2, f3
lbl_801A1DF4:
    stfs f2, 0xc(r29)
    b lbl_801A1E24
lbl_801A1DFC:
    lfs f0, lbl_8027BE60(r2)
    stfs f0, 0xc(r29)
    b lbl_801A1E24
lbl_801A1E08:
    lfs f0, 0x8(r29)
    fcmpo cr0, f0, f3
    bge lbl_801A1E1C
    stfs f3, 0xc(r29)
    b lbl_801A1E24
lbl_801A1E1C:
    bl HSD_Randf
    stfs f1, 0xc(r29)
lbl_801A1E24:
    lis r3, lbl_8024A870@ha
    lbz r0, 0x1a(r29)
    addi r3, r3, lbl_8024A870@l
    lwzx r3, r3, r30
    slwi r0, r0, 2
    lwzx r3, r3, r0
    cmplwi r3, 0x0
    beq lbl_801A1E5C
    lhz r0, 0x16(r3)
    cmplwi r0, 0x0
    beq lbl_801A1E5C
    lwz r0, 0x4(r29)
    ori r0, r0, 0x10
    stw r0, 0x4(r29)
lbl_801A1E5C:
    li r4, 0x0
    stw r4, 0x10(r29)
    stw r4, 0x50(r29)
    lhz r0, 0x16(r29)
    clrlwi r0, r0, 28
    cmplwi r0, 0x8
    bgt lbl_801A21FC
    lis r3, jumptable_802188D8@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_802188D8@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwzx r3, r31, r30
    lfs f1, lbl_8027BE00(r2)
    lwzx r3, r3, r28
    lfs f2, 0x30(r3)
    fcmpu cr0, f1, f2
    bne lbl_801A1EC4
    lfs f0, 0x34(r3)
    fcmpu cr0, f1, f0
    bne lbl_801A1EC4
    stfs f1, 0x60(r29)
    lfs f0, lbl_8027BE64(r2)
    stfs f0, 0x64(r29)
    b lbl_801A2214
lbl_801A1EC4:
    stfs f2, 0x60(r29)
    lwzx r3, r31, r30
    lwzx r3, r3, r28
    lfs f0, 0x34(r3)
    stfs f0, 0x64(r29)
    b lbl_801A2214
    lwzx r3, r31, r30
    lwzx r3, r3, r28
    lfs f0, 0x30(r3)
    stfs f0, 0x60(r29)
    lwzx r3, r31, r30
    lwzx r3, r3, r28
    lfs f0, 0x34(r3)
    stfs f0, 0x64(r29)
    lwzx r3, r31, r30
    lwzx r3, r3, r28
    lfs f0, 0x38(r3)
    stfs f0, 0x68(r29)
    b lbl_801A2214
    lwzx r3, r31, r30
    lfs f1, lbl_8027BE00(r2)
    lwzx r3, r3, r28
    lfs f2, 0x30(r3)
    fcmpu cr0, f1, f2
    bne lbl_801A1F44
    lfs f0, 0x34(r3)
    fcmpu cr0, f1, f0
    bne lbl_801A1F44
    stfs f1, 0x60(r29)
    lfs f0, lbl_8027BE64(r2)
    stfs f0, 0x64(r29)
    b lbl_801A1F58
lbl_801A1F44:
    stfs f2, 0x60(r29)
    lwzx r3, r31, r30
    lwzx r3, r3, r28
    lfs f0, 0x34(r3)
    stfs f0, 0x64(r29)
lbl_801A1F58:
    lwzx r3, r31, r30
    lwzx r3, r3, r28
    lfs f0, 0x38(r3)
    stfs f0, 0x68(r29)
    b lbl_801A2214
    lwzx r3, r31, r30
    lfs f1, lbl_8027BE00(r2)
    lwzx r3, r3, r28
    lfs f0, 0x30(r3)
    stfs f0, 0x60(r29)
    stfs f0, 0x6c(r29)
    lwzx r3, r31, r30
    lwzx r3, r3, r28
    lfs f0, 0x34(r3)
    stfs f0, 0x64(r29)
    stfs f0, 0x7c(r29)
    lwzx r3, r31, r30
    lwzx r3, r3, r28
    lfs f0, 0x38(r3)
    stfs f0, 0x68(r29)
    stfs f0, 0x8c(r29)
    stfs f1, 0x88(r29)
    stfs f1, 0x84(r29)
    stfs f1, 0x80(r29)
    stfs f1, 0x78(r29)
    stfs f1, 0x74(r29)
    stfs f1, 0x70(r29)
    sth r4, 0x90(r29)
    lwzx r3, r31, r30
    lwzx r3, r3, r28
    lfs f0, 0x30(r3)
    fcmpo cr0, f0, f1
    bge lbl_801A1FE8
    lhz r0, 0x90(r29)
    ori r0, r0, 0x1
    sth r0, 0x90(r29)
lbl_801A1FE8:
    lwzx r3, r31, r30
    lfs f0, lbl_8027BE00(r2)
    lwzx r3, r3, r28
    lfs f1, 0x34(r3)
    fcmpo cr0, f1, f0
    bge lbl_801A200C
    lhz r0, 0x90(r29)
    ori r0, r0, 0x2
    sth r0, 0x90(r29)
lbl_801A200C:
    lwzx r3, r31, r30
    lfs f0, lbl_8027BE00(r2)
    lwzx r3, r3, r28
    lfs f1, 0x38(r3)
    fcmpo cr0, f1, f0
    bge lbl_801A2214
    lhz r0, 0x90(r29)
    ori r0, r0, 0x4
    sth r0, 0x90(r29)
    b lbl_801A2214
    lfs f1, 0x30(r29)
    lfs f0, 0x34(r29)
    fmuls f2, f1, f1
    lfs f3, 0x38(r29)
    fmuls f1, f0, f0
    lfs f0, lbl_8027BE00(r2)
    fmuls f3, f3, f3
    fadds f1, f2, f1
    fadds f4, f3, f1
    fcmpo cr0, f4, f0
    ble lbl_801A20AC
    frsqrte f1, f4
    lfd f3, lbl_8027BE08(r2)
    lfd f2, lbl_8027BE10(r2)
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f4, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f4, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f4, f0, f2
    fmul f0, f1, f0
    fmul f0, f4, f0
    frsp f0, f0
    stfs f0, 0xc(r1)
    lfs f4, 0xc(r1)
lbl_801A20AC:
    stfs f4, 0x60(r29)
    lfs f0, lbl_8027BE00(r2)
    lfs f2, 0x30(r29)
    lfs f1, 0x38(r29)
    fmuls f2, f2, f2
    fmuls f1, f1, f1
    fadds f2, f2, f1
    fcmpo cr0, f2, f0
    ble lbl_801A211C
    frsqrte f1, f2
    lfd f4, lbl_8027BE08(r2)
    lfd f3, lbl_8027BE10(r2)
    fmul f0, f1, f1
    fmul f1, f4, f1
    fnmsub f0, f2, f0, f3
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f4, f1
    fnmsub f0, f2, f0, f3
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f4, f1
    fnmsub f0, f2, f0, f3
    fmul f0, f1, f0
    fmul f0, f2, f0
    frsp f0, f0
    stfs f0, 0x8(r1)
    lfs f2, 0x8(r1)
lbl_801A211C:
    lfs f0, lbl_8027BE68(r2)
    fcmpo cr0, f2, f0
    bge lbl_801A2154
    lfs f1, 0x34(r29)
    lfs f0, lbl_8027BE00(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801A2148
    lfs f0, lbl_8027BE28(r2)
    stfs f0, 0x64(r29)
    b lbl_801A2164
lbl_801A2148:
    lfs f0, lbl_8027BE2C(r2)
    stfs f0, 0x64(r29)
    b lbl_801A2164
lbl_801A2154:
    lfs f1, 0x34(r29)
    bl atan2
    frsp f0, f1
    stfs f0, 0x64(r29)
lbl_801A2164:
    lfs f2, 0x30(r29)
    lfd f0, lbl_8027BE20(r2)
    fabs f1, f2
    fcmpo cr0, f1, f0
    bge lbl_801A21A4
    lfs f1, 0x38(r29)
    lfs f0, lbl_8027BE00(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801A2198
    lfs f0, lbl_8027BE28(r2)
    stfs f0, 0x6c(r29)
    b lbl_801A21B4
lbl_801A2198:
    lfs f0, lbl_8027BE2C(r2)
    stfs f0, 0x6c(r29)
    b lbl_801A21B4
lbl_801A21A4:
    lfs f1, 0x38(r29)
    bl atan2
    frsp f0, f1
    stfs f0, 0x6c(r29)
lbl_801A21B4:
    lwzx r3, r31, r30
    lfs f0, lbl_8027BE00(r2)
    lwzx r3, r3, r28
    lfs f1, 0x30(r3)
    stfs f1, 0x68(r29)
    lfs f1, 0x68(r29)
    fcmpo cr0, f1, f0
    bge lbl_801A21E8
    fneg f0, f1
    stfs f0, 0x68(r29)
    lfs f0, 0x60(r29)
    fneg f0, f0
    stfs f0, 0x60(r29)
lbl_801A21E8:
    lwzx r3, r31, r30
    lwzx r3, r3, r28
    lfs f0, 0x34(r3)
    stfs f0, 0x70(r29)
    b lbl_801A2214
lbl_801A21FC:
    lwz r12, lbl_8027783C(r13)
    cmplwi r12, 0x0
    beq lbl_801A2214
    mr r3, r29
    mtctr r12
    bctrl
lbl_801A2214:
    lwz r0, 0x4(r29)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_801A2254
    lhz r0, 0x16(r29)
    mr r3, r29
    li r4, 0x0
    ori r0, r0, 0x800
    sth r0, 0x16(r29)
    bl psAddGeneratorAppSRT
    lwz r3, 0x54(r29)
    cmplwi r3, 0x0
    beq lbl_801A2254
    li r0, 0x1
    stb r0, 0x72(r3)
    lwz r3, 0x54(r29)
    stw r29, 0x4(r3)
lbl_801A2254:
    mr r3, r29
lbl_801A2258:
    addi r11, r1, 0x30
    bl _restgpr_26
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void psCreateGeneratorIDJObjS() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r6
    bl psCreateGeneratorID
    mr. r31, r3
    bne lbl_801A229C
    li r3, 0x0
    b lbl_801A2314
lbl_801A229C:
    beq lbl_801A22E0
    cmplwi r30, 0x0
    stw r30, 0x10(r31)
    beq lbl_801A22E0
    beq lbl_801A22E0
    lhz r3, 0x4(r30)
    addi r0, r3, 0x1
    sth r0, 0x4(r30)
    lhz r0, 0x4(r30)
    cmplwi r0, 0xffff
    bne lbl_801A22E0
    lis r3, lbl_802188A4@ha
    lis r5, lbl_802188B0@ha
    addi r3, r3, lbl_802188A4@l
    li r4, 0x5d
    addi r5, r5, lbl_802188B0@l
    bl __assert
lbl_801A22E0:
    lwz r0, 0x4(r31)
    li r3, 0x700
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_801A22F4
    li r3, 0x500
lbl_801A22F4:
    lhz r0, 0x16(r31)
    mr r4, r31
    or r0, r0, r3
    sth r0, 0x16(r31)
    lwz r3, lbl_80277828(r13)
    bl HSD_SListAppend
    stw r3, lbl_80277828(r13)
    mr r3, r31
lbl_801A2314:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void psSetBillboardCamera() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    stw r30, 0x8(r1)
    lwz r30, lbl_80277838(r13)
    cmplwi r30, 0x0
    beq lbl_801A23C0
    beq lbl_801A23C0
    lis r3, 0x1
    lhz r4, 0x4(r30)
    subi r0, r3, 0x1
    clrlwi r0, r0, 16
    subf r0, r4, r0
    cntlzw r0, r0
    srwi. r0, r0, 5
    beq lbl_801A2378
    b lbl_801A2388
lbl_801A2378:
    subi r3, r4, 0x1
    cntlzw r0, r4
    sth r3, 0x4(r30)
    srwi r0, r0, 5
lbl_801A2388:
    cmpwi r0, 0x0
    beq lbl_801A23C0
    cmplwi r30, 0x0
    beq lbl_801A23C0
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
lbl_801A23C0:
    cmplwi r31, 0x0
    beq lbl_801A23FC
    beq lbl_801A23FC
    lhz r3, 0x4(r31)
    addi r0, r3, 0x1
    sth r0, 0x4(r31)
    lhz r0, 0x4(r31)
    cmplwi r0, 0xffff
    bne lbl_801A23FC
    lis r3, lbl_802188A4@ha
    lis r5, lbl_802188B0@ha
    addi r3, r3, lbl_802188A4@l
    li r4, 0x5d
    addi r5, r5, lbl_802188B0@l
    bl __assert
lbl_801A23FC:
    stw r31, lbl_80277838(r13)
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (30/09/26 23:02) — T5.45: C del port, escrito desde el asm. De momento solo la cámara de los billboards. */
#include "sysdolphin/class.h"

typedef struct DISC_STRUCT ps_obj {
    DISC_PTR(HSD_ClassInfo) cls; /* 0x0 */
    u16 ref_count;               /* 0x4 0xFFFF = sin contar */
} ps_obj;

extern gu32 lbl_80277838;         /* CObj de los billboards (psBillboardCamera) */
extern char lbl_802188A4[];       /* "object.h" */
extern char lbl_802188B0[];       /* "HSD_OBJ(o)->ref_count != HSD_OBJ_NOREF" */
void __assert(char* file, int line, char* cond);
void psSetBillboardCamera(void* cobj);

/* RKO (30/09/26 23:02) — T5.45: CObj de los billboards: quita la referencia al anterior (si era la última o no se
 * contaba, release + destroy de su clase) y toma una del nuevo (NULL permitido). Firma de scene_draw.c */
void psSetBillboardCamera(void* cobj) {
    ps_obj* old = DP(ps_obj, lbl_80277838.v);
    ps_obj* o = (ps_obj*)cobj;

    if (old != NULL) {
        int dead;

        if (old->ref_count == 0xFFFF) {
            dead = 1;
        } else {
            dead = old->ref_count-- == 0;
        }
        if (dead) {
            GFNCALL(void (*)(void*), DPP(HSD_ClassInfo, old->cls)->release)((void*)old);
            GFNCALL(void (*)(void*), DPP(HSD_ClassInfo, old->cls)->destroy)((void*)old);
        }
    }
    if (o != NULL) {
        o->ref_count++;
        if (o->ref_count == 0xFFFF) {
            __assert(lbl_802188A4, 0x5D, lbl_802188B0);
        }
    }
    lbl_80277838.v = GADDR(o);
}

/* RKO (03/10/26 18:21) — T5.52: primera mitad de los generadores, desde el asm de GNT4 (KAR solo como referencia de
 * nombres): psGetNewIDNum, psInitGenerator, psRemoveGenerator, fixGeneratorJObj y generateParticle, más
 * psKillGenerator y psKillAllGenerator (las llama psRemoveGenerator: tienen que tener C para que ppcdiff valga) y
 * psKillGeneratorID, que comparte con ellas el cuerpo de la muerte (ps_kill_found).
 * El generador es un bloque de 0x94 B de la lista libre lbl_80277834; los vivos van en lbl_80277830 (enlace en +0x0),
 * lbl_8027782C es el último de la lista y lbl_8027781C cuántos hay. Struct propio de la TU (la cabecera común de
 * partículas es de otro trabajo): solo lo que tocan estas funciones. */
#include "guest/ppcfp.h"
/* RKO (22/10/26 11:12) — T5.73: la libm de MSL (port/src/os/msl_math.c), no la del host */
f64 msl_sin(f64 x);
f64 msl_cos(f64 x);
f64 msl_atan2(f64 y, f64 x);
#include "sysdolphin/jobj.h"

typedef struct DISC_STRUCT PsGen {
    gmem_u32 next;     /* 0x00 siguiente generador (vivos o lista libre) */
    u32 kind;          /* 0x04 flags que heredan las partículas; 0x10000 = mirar a psCamera, 0x30000 = sin giro del JObj */
    f32 random;        /* 0x08 */
    f32 count;         /* 0x0C partículas pendientes (se generan mientras sea >= 1) */
    gmem_u32 jobj;     /* 0x10 HSD_JObj al que sigue */
    u16 genlife;       /* 0x14 */
    u16 type;          /* 0x16 bits 0-3 forma; 0x80 hijos; 0x100 JObj; 0x200 su posición; 0x400 su giro;
                        *      0x800 / 0x1000 traslación / escala al AppSRT */
    u8 bank;           /* 0x18 */
    u8 link;           /* 0x19 */
    u8 texgrp;         /* 0x1A */
    u8 pad1B;          /* 0x1B */
    u16 id;            /* 0x1C */
    u16 life;          /* 0x1E */
    gmem_u32 cmdlist;  /* 0x20 programa de las partículas */
    f32 pos[3];        /* 0x24 */
    f32 vel[3];        /* 0x30 */
    f32 grav;          /* 0x3C */
    f32 fric;          /* 0x40 */
    f32 size;          /* 0x44 */
    f32 radius;        /* 0x48 (< 0: fijo, -radius) */
    f32 angle;         /* 0x4C (< 0: reparto regular en el círculo) */
    gmem_u32 nchild;   /* 0x50 partículas hijas aún vivas */
    gmem_u32 appsrt;   /* 0x54 */
    gmem_u32 userfunc; /* 0x58 */
    gmem_u32 callback; /* 0x5C void (*)(PsGen*), al matarlo */
    f32 aux[12];       /* 0x60 parámetros de la forma: 0x60-0x68 vector; rectángulo: base 3×3 en 0x6C-0x8C */
    u16 auxflag;       /* 0x90 rectángulo: caras que se fijan (0-7) */
    u16 pad92;         /* 0x92 */
} PsGen;
GMEM_ASSERT_SIZE(PsGen, 0x94);

/* AppSRT: solo los campos que tocan estas funciones */
typedef struct DISC_STRUCT PsGenSRT {
    gmem_u32 next;     /* 0x00 */
    gmem_u32 gp;       /* 0x04 generador dueño */
    f32 trans[3];      /* 0x08 */
    u8 pad14[0x10];    /* 0x14 */
    f32 scale[3];      /* 0x24 */
    u8 pad30[2];       /* 0x30 */
    u16 ref;           /* 0x32 */
} PsGenSRT;
GMEM_ASSERT_SIZE(PsGenSRT, 0x34);

/* matriz 3×4 en BE (los PSMTX del port la leen así), en la pila del host */
typedef struct DISC_STRUCT PsMtx {
    f32 m[3][4];
} PsMtx;

extern gu16 lbl_80276BB8;         /* último id de generador (desde 0x100) */
extern gu16 lbl_80277816;
extern gu16 lbl_8027781C;         /* generadores vivos */
extern gu32 lbl_80277828;         /* HSD_SList pendiente de liberar */
extern gu32 lbl_8027782C;         /* último generador de la lista de vivos */
extern gu32 lbl_80277830;         /* generadores vivos */
extern gu32 lbl_80277834;         /* lista libre */
extern gu32 lbl_8027783C;
extern gu32 lbl_80277840;         /* void (*)(PsGen*, Mtx) para las formas 9-15 */
extern char lbl_80218848[];       /* "generator.c" */
extern char lbl_80218854[];       /* "psCamera" */
extern const gf32 lbl_8027BE00;   /* 0.0f */
extern const gf32 lbl_8027BE04;   /* 1.0f */
extern const gf64 lbl_8027BE08;   /* 0.5 */
extern const gf64 lbl_8027BE10;   /* 3.0 */
extern const gf32 lbl_8027BE18;   /* FLT_EPSILON */
extern const gf64 lbl_8027BE20;   /* FLT_MIN (en doble) */
extern const gf32 lbl_8027BE28;   /* π/2 */
extern const gf32 lbl_8027BE2C;   /* -π/2 */
extern const gf64 lbl_8027BE30;   /* 2.0 */
extern const gf64 lbl_8027BE38;   /* π */
extern const gf64 lbl_8027BE40;   /* 2π */
extern const gf64 lbl_8027BE48;   /* π/2 */
extern const gf32 lbl_8027BE50;   /* 0.5f */

void* HSD_Alloc(u32 size);
void HSD_Free(void* p);
void HSD_JObjSetupMatrixSub(HSD_JObj* jobj);
void HSD_MtxGetScale(const f32* m, void* v);
f32 HSD_Randf(void);
void* HSD_SListRemove(void* list);
s32 HSD_CObjGetUpVector(void* cobj, void* v);
void PSMTXIdentity(f32* m);
void PSMTXCopy(const f32* src, f32* dst);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
void PSVECNormalize(const void* s, void* d);
void PSVECCrossProduct(const void* a, const void* b, void* d);
void psKillAllParticle(void);
void psKillGeneratorChild(PsGen* gp);
s32 psRemoveGeneratorAppSRT(PsGen* gp);
/* particle.c. Orden de la declaración = orden de la pila en x86-64: tiene que coincidir con su definición.
 * En el DOL: r3-r10 los enteros, f1-f8 los 8 primeros floats y en la pila del llamador fric (+0x8) y gp (+0xC). */
void* psGenerateParticle(s32 link, s32 bank, u32 unused, u32 kind, s32 texgrp, void* cmdlist, s32 life, s32 palflag,
                         f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz, f32 size, f32 grav, f32 fric, void* gp);
s32 psGetNewIDNum(void);
void psInitGenerator(s32 num);
void psRemoveGenerator(void);
void psKillGenerator(PsGen* gp);
void psKillGeneratorID(s32 id);
void psKillAllGenerator(void);
void fixGeneratorJObj(PsGen* gp);
f32 generateParticle(PsGen* gp);

/* RKO (03/10/26 18:21) — T5.52: sqrtf en línea de MSL (frsqrte y 3 pasos de Newton en doble con fnmsub); solo si
 * x > 0 (con NaN o x <= 0 devuelve x) */
static f32 ps_sqrtf(f32 x) {
    if (x > lbl_8027BE00.v) {
        f64 half = lbl_8027BE08.v, three = lbl_8027BE10.v;
        f64 r = PPC_FRSQRTE(x), t;
        int k;

        for (k = 0; k < 3; k++) {
            t = r * r;
            r = half * r;
            t = PPC_FMSUB(x, t, three);
            t = isnan(t) ? t : -t;   /* fnmsub: el signo de un NaN no cambia */
            r = r * t;
        }
        return PPC_FRSP(x * r);
    }
    return x;
}

/* RKO (03/10/26 18:21) — T5.52: id nuevo (u16, sin signo en r3) para un generador; da la vuelta a 0x100, nunca por
 * debajo. s32 como lo declara particle.c, su llamador */
s32 psGetNewIDNum(void) {
    lbl_80276BB8.v = (u16)(lbl_80276BB8.v + 1);
    if (lbl_80276BB8.v < 0x100) {
        lbl_80276BB8.v = 0x100;
    }
    return lbl_80276BB8.v;
}

/* RKO (03/10/26 18:21) — T5.52: reserva num generadores en la lista libre y pone a cero el estado. Como el asm, el
 * memset va antes de mirar el NULL, y si falla una reserva sale sin borrar el resto del estado. */
void psInitGenerator(s32 num) {
    s32 i = num - 1;

    lbl_80277830.v = 0;
    lbl_80277834.v = 0;
    while (i >= 0) {
        PsGen* p = (PsGen*)HSD_Alloc(0x94);

        memset(p, 0, 0x94);
        if (p == NULL) {
            return;
        }
        i--;
        p->next = lbl_80277834.v;
        lbl_80277834.v = GADDR(p);
    }
    lbl_8027781C.v = 0;
    lbl_80277816.v = 0;
    lbl_80277828.v = 0;
    lbl_80277838.v = 0;
    lbl_80277840.v = 0;
    lbl_8027783C.v = 0;
    lbl_8027782C.v = 0;
}

/* RKO (03/10/26 18:21) — T5.52: mata todo y libera la lista libre */
void psRemoveGenerator(void) {
    u32 p;

    psKillAllParticle();
    psKillAllGenerator();
    p = lbl_80277834.v;
    while (p != 0) {
        u32 next = DP(PsGen, p)->next;

        HSD_Free(DP(void, p));
        p = next;
    }
    lbl_80277834.v = 0;
    psSetBillboardCamera(NULL);
}

/* RKO (03/10/26 19:00) — T5.52: muerte de gp, ya encontrado en la lista de vivos (lbl_8027782C = el anterior):
 * su callback, sus hijos y, si aún tiene partículas vivas o un AppSRT compartido, solo lo marca (random = 0,
 * genlife = 1, y pasa a ser el anterior); si no, lo saca de la lista, suelta su AppSRT, lo devuelve a la lista libre
 * y suelta su JObj. Devuelve el nuevo anterior (psKillGenerator, psKillAllGenerator y psKillGeneratorID lo llevan en
 * línea en el asm). */
static inline u32 ps_kill_found(PsGen* gp) {
    u32 g = GADDR(gp);
    u32 prev = lbl_8027782C.v;
    u32 cb = gp->callback;
    u16 t;
    PsGenSRT* a;

    if (cb != 0) {
        GFNCALL(void (*)(PsGen*), cb)(gp);
    }
    if (gp->type & 0x80) {
        psKillGeneratorChild(gp);
    }
    if (gp->nchild != 0) {
        gp->random = lbl_8027BE00.v;
        gp->genlife = 1;
        prev = g;
    } else if (t = gp->type, (t & 0x100) && gp->jobj != 0 && (t & 0x3800) &&
               (a = DP(PsGenSRT, gp->appsrt)) != NULL && a->gp == g && a->ref != 1) {
        gp->random = lbl_8027BE00.v;
        gp->genlife = 1;
        prev = g;
    } else {
        if (prev == 0) {
            lbl_80277830.v = gp->next;
        } else {
            DP(PsGen, prev)->next = gp->next;
        }
        if (gp->appsrt != 0) {
            psRemoveGeneratorAppSRT(gp);
        }
        gp->next = lbl_80277834.v;
        lbl_80277834.v = g;
        lbl_8027781C.v = (u16)(lbl_8027781C.v - 1);
        if (gp->jobj != 0) {
            HSD_JObjUnref(DP(HSD_JObj, gp->jobj));
            gp->jobj = 0;
        }
    }
    return prev;
}

/* RKO (03/10/26 18:21) — T5.52: cuerpo de psKillGenerator: busca gp en la lista de vivos, lo mata y deja
 * lbl_8027782C en el último de la lista */
static inline void ps_kill_generator(PsGen* gp) {
    u32 g = GADDR(gp);
    u32 p = lbl_80277830.v;

    lbl_8027782C.v = 0;
    while (p != 0) {
        if (p == g) {
            u32 prev = ps_kill_found(gp);

            lbl_8027782C.v = prev;
            if (prev == 0) {
                if (lbl_80277830.v == 0) {
                    return;
                }
                lbl_8027782C.v = lbl_80277830.v;
            }
            while (DP(PsGen, lbl_8027782C.v)->next != 0) {
                lbl_8027782C.v = DP(PsGen, lbl_8027782C.v)->next;
            }
            return;
        }
        lbl_8027782C.v = p;
        p = DP(PsGen, p)->next;
    }
}

/* RKO (03/10/26 18:21) — T5.52: mata un generador (ver ps_kill_generator) */
void psKillGenerator(PsGen* gp) {
    ps_kill_generator(gp);
}

/* RKO (03/10/26 19:00) — T5.52: mata todos los generadores vivos con ese id (el siguiente se lee antes); al final
 * lbl_8027782C queda en el último que sigue en la lista */
void psKillGeneratorID(s32 id) {
    u16 want = (u16)id;
    u32 p = lbl_80277830.v;

    lbl_8027782C.v = 0;
    while (p != 0) {
        PsGen* gp = DP(PsGen, p);
        u32 next = gp->next;

        if (gp->id == want) {
            lbl_8027782C.v = ps_kill_found(gp);
        } else {
            lbl_8027782C.v = p;
        }
        p = next;
    }
}

/* RKO (03/10/26 18:21) — T5.52: mata todos los generadores vivos (el siguiente se lee antes de matar cada uno) y
 * suelta la HSD_SList pendiente */
void psKillAllGenerator(void) {
    u32 g = lbl_80277830.v;

    while (g != 0) {
        u32 next = DP(PsGen, g)->next;

        ps_kill_generator(DP(PsGen, g));
        g = next;
    }
    while (lbl_80277828.v != 0) {
        lbl_80277828.v = GA_RAW(HSD_SListRemove(DP(void, lbl_80277828.v)));
    }
}

/* RKO (03/10/26 18:21) — T5.52: el generador sigue a su JObj: matriz al día, posición (0x200), traslación y escala
 * del AppSRT (0x800 / 0x1000), velocidad girada con las columnas normalizadas de la matriz y, en la forma 1, el
 * vector aux girado con la matriz tal cual */
void fixGeneratorJObj(PsGen* gp) {
    HSD_JObj* j;
    HSD_Vec3 v;
    f32 c0x, c0y, c0z, c1x, c1y, c1z;
    f32 vx, vy, vz;
    PsGenSRT* a;

    if (!(gp->type & 0x100)) {
        return;
    }
    j = DP(HSD_JObj, gp->jobj);
    if (j == NULL) {
        return;
    }
    /* HSD_JObjSetupMatrix en línea (su aserto de NULL no se alcanza) */
    if (!(j->flags & 0x00800000) && (j->flags & 0x40)) {
        HSD_JObjSetupMatrixSub(j);
    }
    if (gp->type & 0x200) {
        gp->pos[0] = DP(HSD_JObj, gp->jobj)->mtx[3];
        gp->pos[1] = DP(HSD_JObj, gp->jobj)->mtx[7];
        gp->pos[2] = DP(HSD_JObj, gp->jobj)->mtx[11];
    }
    if ((gp->type & 0x800) && (a = DP(PsGenSRT, gp->appsrt)) != NULL && a->gp == GADDR(gp)) {
        a->trans[0] = DP(HSD_JObj, gp->jobj)->mtx[3];
        DP(PsGenSRT, gp->appsrt)->trans[1] = DP(HSD_JObj, gp->jobj)->mtx[7];
        DP(PsGenSRT, gp->appsrt)->trans[2] = DP(HSD_JObj, gp->jobj)->mtx[11];
    }
    if ((gp->type & 0x1000) && (a = DP(PsGenSRT, gp->appsrt)) != NULL && a->gp == GADDR(gp)) {
        HSD_MtxGetScale((const f32*)((u8*)DP(HSD_JObj, gp->jobj) + 0x44), (u8*)a + 0x24);
    }
    /* columnas de la matriz del JObj leído al principio, normalizadas */
    v.x = j->mtx[0];
    v.y = j->mtx[4];
    v.z = j->mtx[8];
    PSVECNormalize((void*)&v, (void*)&v);
    c0x = v.x;
    v.x = j->mtx[1];
    c0y = v.y;
    v.y = j->mtx[5];
    c0z = v.z;
    v.z = j->mtx[9];
    PSVECNormalize((void*)&v, (void*)&v);
    c1x = v.x;
    v.x = j->mtx[2];
    c1y = v.y;
    v.y = j->mtx[6];
    c1z = v.z;
    v.z = j->mtx[10];
    PSVECNormalize((void*)&v, (void*)&v);
    vy = gp->vel[1];
    vx = gp->vel[0];
    vz = gp->vel[2];
    {
        f32 rx = PPC_FMADDS(v.x, vz, PPC_FMADDS(c0x, vx, c1x * vy));
        f32 ry = PPC_FMADDS(v.y, vz, PPC_FMADDS(c0y, vx, c1y * vy));
        f32 rz = PPC_FMADDS(v.z, vz, PPC_FMADDS(c0z, vx, c1z * vy));

        gp->vel[0] = rx;
        gp->vel[1] = ry;
        gp->vel[2] = rz;
    }
    if ((gp->type & 0xF) == 1) {
        f32 a1 = gp->aux[1], a0 = gp->aux[0], a2 = gp->aux[2];

        gp->aux[0] = PPC_FMADDS(j->mtx[2], a2, PPC_FMADDS(j->mtx[0], a0, j->mtx[1] * a1));
        gp->aux[1] = PPC_FMADDS(j->mtx[6], a2, PPC_FMADDS(j->mtx[4], a0, j->mtx[5] * a1));
        gp->aux[2] = PPC_FMADDS(j->mtx[10], a2, PPC_FMADDS(j->mtx[8], a0, j->mtx[9] * a1));
    }
}

/* RKO (03/10/26 18:25) — T5.52: |x| < FLT_MIN (el asm compara fabs en doble con la constante doble; NaN → no) */
static inline int ps_tiny(f32 x) {
    return fabs((f64)x) < lbl_8027BE20.v;
}

/* RKO (03/10/26 18:25) — T5.52: atan2 del asm con el caso |x| < FLT_MIN resuelto aparte (±π/2 según el signo de y,
 * NaN → -π/2) */
static inline f32 ps_atan2(f32 y, f32 x) {
    if (ps_tiny(x)) {
        return (y >= lbl_8027BE00.v) ? lbl_8027BE28.v : lbl_8027BE2C.v;
    }
    return PPC_FRSP(msl_atan2(y, x));
}

/* RKO (03/10/26 18:25) — T5.52: (v > 0.5) ? 1 : 0 de las caras del rectángulo (NaN → 0) */
static inline f32 ps_face(f32 v) {
    return (v > lbl_8027BE50.v) ? lbl_8027BE04.v : lbl_8027BE00.v;
}

/* RKO (03/10/26 18:25) — T5.52: crea las partículas pendientes del generador (mientras count >= 1, restando 1 por
 * partícula). Matriz base: identidad, o las columnas normalizadas del JObj (0x100 + 0x400, sin 0x30000), o mirando a
 * psCamera (kind 0x10000); salvo en la forma 1, se gira además hacia la velocidad. Formas (type & 0xF): 0/3/4/6/7
 * círculo, disco, cono y cilindro (ángulo regular si angle < 0, o aleatorio en [aux0, aux1)), 1 caja, 2 tornado (la
 * partícula lleva el ángulo y el radio en la velocidad), 5 rectángulo con caras (auxflag), 8 esfera; 9-15 el callback
 * lbl_80277840(gp, Mtx). En el asm, ang/step (f31/f30) solo se inicializan con angle < 0 y solo se leen entonces; aquí
 * empiezan a 0. Las llamadas a sin/cos/atan2/HSD_Randf van en el orden del asm.
 * RKO (03/10/26 18:50) — T5.52: devuelve en f1 el último count leído (el que corta el bucle o el filtro inicial):
 * psExecGenerator lo guarda en gp+0xC tras la llamada (protocheck). */
f32 generateParticle(PsGen* gp) {
    PsMtx m, jm, rot;
    HSD_Vec3 dir, c, up, look, v, rv, p, vel;
    f32 zero = lbl_8027BE00.v;
    f32 one;
    f32 g28 = zero, g27 = zero;   /* forma 2: ángulos de la matriz (f28/f27) */
    f32 speed;                    /* |vel| (f29) */
    f32 ang = 0.0f, step = 0.0f;  /* f31/f30 */
    f32 f23 = 0.0f, f24 = 0.0f, f25 = 0.0f;
    u16 t;

    {
        f32 cnt = gp->count;

        if (cnt < lbl_8027BE04.v) {
            return cnt;
        }
    }
    {
        f32 x = gp->vel[0], y, z, xx, yy;

        vel.x = x;
        xx = x * x;
        y = gp->vel[1];
        vel.y = y;
        yy = y * y;
        z = gp->vel[2];
        vel.z = z;
        speed = z * z + (xx + yy);
    }
    speed = ps_sqrtf(speed);
    PSMTXIdentity((f32*)&m);

    t = gp->type;
    if ((t & 0x100) && gp->jobj != 0 && (t & 0x400) && !(gp->kind & 0x30000)) {
        PSMTXCopy((const f32*)((u8*)DP(HSD_JObj, gp->jobj) + 0x44), (f32*)&jm);
        v.x = jm.m[0][0];
        v.y = jm.m[1][0];
        v.z = jm.m[2][0];
        PSVECNormalize((void*)&v, (void*)&v);
        m.m[0][0] = v.x;
        m.m[1][0] = v.y;
        m.m[2][0] = v.z;
        v.x = jm.m[0][1];
        v.y = jm.m[1][1];
        v.z = jm.m[2][1];
        PSVECNormalize((void*)&v, (void*)&v);
        m.m[0][1] = v.x;
        m.m[1][1] = v.y;
        m.m[2][1] = v.z;
        v.x = jm.m[0][2];
        v.y = jm.m[1][2];
        v.z = jm.m[2][2];
        PSVECNormalize((void*)&v, (void*)&v);
        m.m[0][2] = v.x;
        m.m[1][2] = v.y;
        m.m[2][2] = v.z;
        m.m[2][3] = zero;
        m.m[1][3] = zero;
        m.m[0][3] = zero;
    }

    /* billboard: ejes hacia el ojo de psCamera */
    if (gp->kind & 0x10000) {
        u32 eye;

        if (lbl_80277838.v == 0) {
            __assert(lbl_80218848, 0x21A, lbl_80218854);
        }
        eye = DP(gu32, lbl_80277838.v + 0x24)->v;
        look.x = DP(gf32, eye + 0xC)->v - gp->pos[0];
        look.y = DP(gf32, eye + 0x10)->v - gp->pos[1];
        look.z = DP(gf32, eye + 0x14)->v - gp->pos[2];
        PSVECNormalize((void*)&look, (void*)&look);
        HSD_CObjGetUpVector(DP(void, lbl_80277838.v), (void*)&up);
        PSVECNormalize((void*)&up, (void*)&up);
        PSVECCrossProduct((void*)&up, (void*)&look, (void*)&c);
        PSVECCrossProduct((void*)&look, (void*)&c, (void*)&up);
        m.m[0][0] = c.x;
        m.m[1][0] = c.y;
        m.m[2][0] = c.z;
        m.m[0][1] = up.x;
        m.m[1][1] = up.y;
        m.m[2][1] = up.z;
        m.m[0][2] = look.x;
        m.m[1][2] = look.y;
        m.m[2][2] = look.z;
    }

    /* giro hacia la velocidad (salvo la caja) */
    if ((gp->type & 0xF) != 1 && speed > lbl_8027BE18.v) {
        f32 a, sa, ca, b, sb, cb;

        dir.x = gp->vel[0];
        dir.y = gp->vel[1];
        dir.z = gp->vel[2];
        PSVECNormalize((void*)&dir, (void*)&dir);
        a = ps_atan2(dir.y, dir.z);
        sa = PPC_FRSP(msl_sin(a));
        ca = PPC_FRSP(msl_cos(a));
        b = ps_atan2(dir.x, PPC_FMADDS(dir.y, sa, dir.z * ca));
        sb = PPC_FRSP(msl_sin(b));
        cb = PPC_FRSP(msl_cos(b));
        rot.m[0][0] = cb;
        rot.m[0][1] = zero;
        rot.m[0][2] = sb;
        rot.m[0][3] = zero;
        rot.m[1][0] = (-sa) * sb;
        rot.m[1][1] = ca;
        rot.m[1][2] = sa * cb;
        rot.m[1][3] = zero;
        rot.m[2][0] = (-ca) * sb;
        rot.m[2][1] = -sa;
        rot.m[2][2] = ca * cb;
        rot.m[2][3] = zero;
        PSMTXConcat((const f32*)&m, (const f32*)&rot, (f32*)&m);
    }

    /* tornado: ángulos de la matriz final */
    if ((gp->type & 0xF) == 2) {
        f32 cs, sn;

        g28 = ps_atan2(m.m[1][2], m.m[2][2]);
        cs = PPC_FRSP(msl_cos(g28));
        sn = PPC_FRSP(msl_sin(g28));
        g27 = ps_atan2(m.m[0][2], PPC_FMADDS(m.m[1][2], sn, m.m[2][2] * cs));
    }

    /* reparto regular: ángulo inicial y paso */
    if (gp->angle < zero) {
        switch (gp->type & 0xF) {
        case 0:
        case 3:
        case 4:
        case 6:
        case 7: {
            f32 a0 = gp->aux[0];
            f32 r = HSD_Randf();
            f32 cnt = gp->count;
            f32 a1 = gp->aux[1];
            s32 n = PPC_FCTIWZ(cnt);

            step = (a1 - a0) / (f32)n;
            ang = PPC_FMADDS(step, r, a0);
            break;
        }
        default: {
            f32 r = HSD_Randf();
            s32 n = PPC_FCTIWZ(gp->count);

            ang = PPC_FRSP(lbl_8027BE30.v * (lbl_8027BE38.v * r));
            step = PPC_FRSP(lbl_8027BE40.v / (f64)n);
            break;
        }
        }
    }

    one = lbl_8027BE04.v;
    for (;;) {
        f32 cnt = gp->count;

        if (!(cnt >= one)) {
            return cnt;
        }
        switch (gp->type & 0xF) {
        case 0:
        case 3:
        case 4:
        case 6:
        case 7: {
            u16 k;
            f32 rad = gp->radius;

            if (rad < zero) {
                f24 = -rad;
                f23 = lbl_8027BE04.v;
            } else {
                f23 = HSD_Randf();
                k = gp->type & 0xF;
                if (k == 3 || k == 4) {
                    f23 = ps_sqrtf(f23);
                }
                f24 = f23 * gp->radius;
            }
            k = gp->type & 0xF;
            if (k == 7) {
                f32 an = gp->angle;

                if (an < zero) {
                    ang = ang + step;
                    f25 = PPC_FRSP(lbl_8027BE48.v - an);
                } else {
                    f32 a0 = gp->aux[0];
                    f32 r = HSD_Randf();
                    f32 a1 = gp->aux[1];

                    f25 = PPC_FRSP(lbl_8027BE48.v + gp->angle);
                    ang = PPC_FMADDS(a1 - a0, r, a0);
                }
            } else if (k == 6) {
                f32 an = gp->angle;

                if (an < zero) {
                    ang = ang + step;
                    if (ps_tiny(f24)) {
                        if (gp->aux[2] >= zero) {
                            f25 = -an;
                        } else {
                            f25 = PPC_FRSP(lbl_8027BE38.v - an);
                        }
                    } else {
                        f32 at = PPC_FRSP(msl_atan2(gp->aux[2], f24));

                        f25 = PPC_FRSP((lbl_8027BE48.v - at) - gp->angle);
                    }
                } else {
                    f32 a0 = gp->aux[0];
                    f32 r = HSD_Randf();
                    f32 a1 = gp->aux[1];

                    ang = PPC_FMADDS(a1 - a0, r, a0);
                    if (ps_tiny(f24)) {
                        if (gp->aux[2] >= zero) {
                            f25 = gp->angle;
                        } else {
                            f25 = PPC_FRSP(lbl_8027BE38.v + gp->angle);
                        }
                    } else {
                        f32 at = PPC_FRSP(msl_atan2(gp->aux[2], f24));

                        f25 = PPC_FRSP(gp->angle + (lbl_8027BE48.v - at));
                    }
                }
            } else {
                f32 an = gp->angle;

                if (an < zero) {
                    ang = ang + step;
                    f25 = f23 * -an;
                } else {
                    f32 a0 = gp->aux[0];
                    f32 r = HSD_Randf();
                    f32 a1 = gp->aux[1];

                    f25 = f23 * gp->angle;
                    ang = PPC_FMADDS(a1 - a0, r, a0);
                }
            }
            p.x = f24 * PPC_FRSP(msl_cos(ang));
            p.y = f24 * PPC_FRSP(msl_sin(ang));
            k = gp->type & 0xF;
            if (k == 6 || k == 7) {
                f32 r = HSD_Randf();

                p.z = r;
                if ((gp->type & 0xF) == 6) {
                    f32 w = lbl_8027BE04.v - r;
                    f32 px = p.x * w, py = p.y * w;

                    p.x = px;
                    p.y = py;
                }
                p.z = p.z * gp->aux[2];
            } else {
                p.z = zero;
            }
            {
                f32 h = speed * PPC_FRSP(msl_sin(f25));

                v.x = h * PPC_FRSP(msl_cos(ang));
                v.y = h * PPC_FRSP(msl_sin(ang));
                v.z = speed * PPC_FRSP(msl_cos(f25));
            }
            if ((gp->type & 0xF) == 3) {
                f32 vz = v.z * f23, vx = v.x * f23, vy = v.y * f23;

                v.z = vz;
                v.x = vx;
                v.y = vy;
            }
            PSMTXMultVec((const f32*)&m, (void*)&p, (void*)&p);
            p.x = p.x + gp->pos[0];
            p.y = p.y + gp->pos[1];
            p.z = p.z + gp->pos[2];
            PSMTXMultVec((const f32*)&m, (void*)&v, (void*)&v);
            psGenerateParticle(gp->link, gp->bank, 0, gp->kind, gp->texgrp, GP_RAW(void, gp->cmdlist), gp->life, 0,
                               p.x, p.y, p.z, v.x, v.y, v.z, gp->size, gp->grav, gp->fric, (void*)gp);
            break;
        }
        case 1: {
            f32 r = HSD_Randf();

            p.x = r * gp->aux[0];
            p.y = r * gp->aux[1];
            p.z = r * gp->aux[2];
            PSMTXMultVec((const f32*)&m, (void*)&p, (void*)&p);
            p.x = p.x + gp->pos[0];
            p.y = p.y + gp->pos[1];
            p.z = p.z + gp->pos[2];
            PSMTXMultVec((const f32*)&m, (void*)&vel, (void*)&v);
            psGenerateParticle(gp->link, gp->bank, 0, gp->kind, gp->texgrp, GP_RAW(void, gp->cmdlist), gp->life, 0,
                               p.x, p.y, p.z, v.x, v.y, v.z, gp->size, gp->grav, gp->fric, (void*)gp);
            break;
        }
        case 2: {
            f32 an;

            if (gp->radius < zero) {
                f23 = lbl_8027BE04.v;
            } else {
                f23 = HSD_Randf();
            }
            if (gp->angle < zero) {
                an = ang + step;
            } else {
                f32 r = HSD_Randf();

                an = PPC_FRSP(lbl_8027BE30.v * (lbl_8027BE38.v * r));
            }
            gp->aux[0] = speed;
            ang = an;
            psGenerateParticle(gp->link, gp->bank, 0, gp->kind | 4, gp->texgrp, GP_RAW(void, gp->cmdlist), gp->life,
                               0, zero, zero, zero, an, f23, zero, gp->size, g28, g27, (void*)gp);
            break;
        }
        case 5: {
            f32 rz, hx, hy, hz;

            p.x = HSD_Randf();
            p.y = HSD_Randf();
            rz = HSD_Randf();
            p.z = rz;
            switch (gp->auxflag) {
            case 0:
                break;
            case 1:
                p.x = ps_face(p.x);
                break;
            case 2:
                p.y = ps_face(p.y);
                break;
            case 3: {
                f32 q = HSD_Randf();
                f32 a0 = gp->aux[0];

                if (q > a0 / (a0 + gp->aux[1])) {
                    p.y = ps_face(p.y);
                } else {
                    p.x = ps_face(p.x);
                }
                break;
            }
            case 4:
                p.z = ps_face(rz);
                break;
            case 5: {
                f32 q = HSD_Randf();
                f32 a0 = gp->aux[0];

                if (q > a0 / (a0 + gp->aux[2])) {
                    p.z = ps_face(p.z);
                } else {
                    p.x = ps_face(p.x);
                }
                break;
            }
            case 6: {
                f32 q = HSD_Randf();
                f32 a1 = gp->aux[1];

                if (q > a1 / (a1 + gp->aux[2])) {
                    p.z = ps_face(p.z);
                } else {
                    p.y = ps_face(p.y);
                }
                break;
            }
            case 7: {
                f32 q = HSD_Randf();
                f32 a2 = gp->aux[2], a1 = gp->aux[1], a0 = gp->aux[0];
                f32 inv = lbl_8027BE04.v / PPC_FMADDS(a0, a1 + a2, a1 * a2);

                if (q < inv * (a0 * a1)) {
                    p.z = ps_face(p.z);
                } else if (q > PPC_FNMSUBS(inv, a0 * a2, lbl_8027BE04.v)) {
                    p.y = ps_face(p.y);
                } else {
                    p.x = ps_face(p.x);
                }
                break;
            }
            default:
                break;
            }
            hx = p.x - lbl_8027BE50.v;
            hy = p.y - lbl_8027BE50.v;
            hz = p.z - lbl_8027BE50.v;
            p.x = hx;
            p.y = hy;
            p.z = hz;
            rv.x = PPC_FMADDS(gp->aux[9], hz, PPC_FMADDS(gp->aux[3], hx, gp->aux[6] * hy));
            rv.y = PPC_FMADDS(gp->aux[10], hz, PPC_FMADDS(gp->aux[4], hx, gp->aux[7] * hy));
            rv.z = PPC_FMADDS(gp->aux[11], hz, PPC_FMADDS(gp->aux[5], hx, gp->aux[8] * hy));
            PSMTXMultVec((const f32*)&m, (void*)&rv, (void*)&p);
            p.x = p.x + gp->pos[0];
            p.y = p.y + gp->pos[1];
            p.z = p.z + gp->pos[2];
            {
                f32 bx = gp->aux[9], by = gp->aux[10], bz = gp->aux[11];
                f32 l = ps_sqrtf(bz * bz + (bx * bx + by * by));
                f32 k = speed / l;

                v.x = gp->aux[9] * k;
                v.y = gp->aux[10] * k;
                v.z = gp->aux[11] * k;
            }
            PSMTXMultVec((const f32*)&m, (void*)&v, (void*)&v);
            psGenerateParticle(gp->link, gp->bank, 0, gp->kind, gp->texgrp, GP_RAW(void, gp->cmdlist), gp->life, 0,
                               p.x, p.y, p.z, v.x, v.y, v.z, gp->size, gp->grav, gp->fric, (void*)gp);
            break;
        }
        case 8: {
            f32 th, ph, rr, a0;

            if (zero == gp->aux[2]) {
                f32 r = HSD_Randf();

                th = PPC_FRSP(lbl_8027BE38.v * r);
            } else {
                f32 r = HSD_Randf();

                th = gp->aux[2] * r;
            }
            {
                f32 r = HSD_Randf();
                f32 rad = gp->radius;

                ph = PPC_FRSP(lbl_8027BE30.v * (lbl_8027BE38.v * r));
                if (rad < zero) {
                    rr = -rad;
                } else {
                    rr = rad * HSD_Randf();
                }
            }
            {
                f32 k = PPC_FRSP(msl_cos(ph));

                v.x = PPC_FRSP(msl_sin(th)) * k;
                k = PPC_FRSP(msl_sin(ph));
                v.y = PPC_FRSP(msl_sin(th)) * k;
                v.z = PPC_FRSP(msl_cos(th));
            }
            PSMTXMultVec((const f32*)&m, (void*)&v, (void*)&p);
            a0 = gp->aux[0];
            {
                f32 sx = p.x * a0, sy = p.y * a0, sz = p.z * a0;

                v.x = sx;
                v.y = sy;
                v.z = sz;
                if (gp->radius >= zero && a0 < zero) {
                    f32 k = rr / gp->radius;

                    v.x = sx * k;
                    v.y = sy * k;
                    v.z = sz * k;
                }
            }
            p.x = PPC_FMADDS(rr, p.x, gp->pos[0]);
            p.y = PPC_FMADDS(rr, p.y, gp->pos[1]);
            p.z = PPC_FMADDS(rr, p.z, gp->pos[2]);
            psGenerateParticle(gp->link, gp->bank, 0, gp->kind, gp->texgrp, GP_RAW(void, gp->cmdlist), gp->life, 0,
                               p.x, p.y, p.z, v.x, v.y, v.z, gp->size, gp->grav, gp->fric, (void*)gp);
            break;
        }
        default: {
            u32 cb = lbl_80277840.v;

            if (cb != 0) {
                GFNCALL(void (*)(PsGen*, f32*), cb)(gp, (f32*)&m);
            }
            break;
        }
        }
        gp->count = gp->count - one;
    }
}

/* RKO (03/10/26 19:11) — T5.52: segunda mitad de los generadores, desde el asm de GNT4 (KAR solo como referencia de
 * nombres): psCreateGeneratorID (alta desde la tabla de programas del banco), psCreateGeneratorIDJObjD/S (con JObj
 * dinámico, o estático: este solo se lee una vez en psExecGenerator) y psExecGenerator (por frame).
 * El descriptor del generador es la cabecera del programa (la HSD_PSCmdList de particle.h, aquí con los nombres que le
 * da el generador; el programa empieza en +0x3C). Tablas por banco (.bss, ver particle.h): lbl_8024A870 grupos de
 * texturas, lbl_8024AA70 número de programas y lbl_8024AB70 tabla de programas. Se indexan en u32, como el asm, porque
 * el banco y el id solo se comprueban por arriba (con signo). */
#include "guest/ppcint.h"

typedef struct DISC_STRUCT PsGenDesc {
    u16 type;      /* 0x00 -> gp+0x16 */
    u16 texgrp;    /* 0x02 -> gp+0x1A (u8) */
    u16 genlife;   /* 0x04 -> gp+0x14 */
    u16 life;      /* 0x06 -> gp+0x1E */
    u32 kind;      /* 0x08 -> gp+0x04 */
    f32 grav;      /* 0x0C */
    f32 fric;      /* 0x10 */
    f32 vel[3];    /* 0x14 */
    f32 radius;    /* 0x20 */
    f32 angle;     /* 0x24 */
    f32 random;    /* 0x28 */
    f32 size;      /* 0x2C */
    f32 aux[3];    /* 0x30 parámetros de la forma */
} PsGenDesc;
GMEM_ASSERT_SIZE(PsGenDesc, 0x3C);

extern gu32 lbl_8024A870[];       /* por banco: tabla de grupos de texturas */
extern gs32 lbl_8024AA70[];       /* por banco: número de programas */
extern gu32 lbl_8024AB70[];       /* por banco: tabla de programas (descriptores) */
extern const gf32 lbl_8027BE60;   /* 0.9999999f */
extern const gf32 lbl_8027BE64;   /* 2π (f32) */
/* RKO (03/10/26 19:11) — T5.52: el asm lo lee con lfs (FLT_MIN en f32 + relleno), aunque el bloque MWERKS lo declare
 * como doble */
extern const gf32 lbl_8027BE68;

void* HSD_SListAppend(void* list, void* data);
void HSD_MtxGetRotation(const f32* m, void* rot);
void* psAddGeneratorAppSRT(PsGen* gp, s32 billboard);
void psExecGenerator(u32 mask);
PsGen* psCreateGeneratorID(s32 link, s32 bank, s32 id);
PsGen* psCreateGeneratorIDJObjD(s32 link, s32 bank, s32 id, HSD_JObj* jobj);
PsGen* psCreateGeneratorIDJObjS(s32 link, s32 bank, s32 id, HSD_JObj* jobj);

/* RKO (03/10/26 19:11) — T5.52: palabra bank (u32, con la vuelta de 32 bits del slwi) de una tabla por banco */
static inline u32 ps_bank_word(u32 tab, s32 bank) {
    return DP(gu32, tab + ((u32)bank << 2))->v;
}

/* RKO (03/10/26 19:11) — T5.52: descriptor id del banco; el asm lo vuelve a leer de la tabla en cada campo */
static inline PsGenDesc* ps_gen_desc(s32 bank, s32 id) {
    return DP(PsGenDesc, DP(gu32, ps_bank_word(GADDR(lbl_8024AB70), bank) + ((u32)id << 2))->v);
}

/* RKO (03/10/26 19:11) — T5.52: generador nuevo del programa id del banco, en la lista link (0-7). Devuelve NULL si
 * el banco, la lista o el id se salen, si el programa no existe o si no queda memoria.
 * - El bloque sale de la lista libre (si está vacía, se reserva uno; el memset va antes de mirar el NULL, como en el
 *   asm). Se enlaza detrás del siguiente de lbl_8027782C (el anterior al que ejecuta psExecGenerator) o, si no hay
 *   tal, detrás de la cabeza (o como cabeza). Cuenta de vivos y máximo (lbl_8027781C / lbl_80277816), id nuevo.
 * - Copia el descriptor; count: con kind 0x100, 1 si 1 + random > FLT_EPSILON (si random < 0) o 0.9999999; sin él, 0
 *   si random < 0 o HSD_Randf(). Bit 0x10 de kind si su grupo de texturas tiene paleta.
 * - Parámetros de la forma (aux): 0/3/4 (y 6/7, más aux2) ángulos [a0, a1), [0, 2π) si los dos son 0; 1 caja;
 *   5 rectángulo: medidas, diagonal de la base 3×3 y caras negativas en auxflag; 8 esfera: |vel|, elevación y acimut
 *   de vel, radio con signo; 9-15 el callback lbl_8027783C(gp).
 * - kind 0x20000: AppSRT propio (type 0x800, psAddGeneratorAppSRT; su +0x72 = 1 y su dueño = gp). */
PsGen* psCreateGeneratorID(s32 link, s32 bank, s32 id) {
    PsGen* gp;
    f32 zero;

    if (bank >= 0x40) {
        return NULL;
    }
    if (link >= 8) {
        return NULL;
    }
    if (id >= (s32)ps_bank_word(GADDR(lbl_8024AA70), bank)) {
        return NULL;
    }
    if (DP(gu32, ps_bank_word(GADDR(lbl_8024AB70), bank) + ((u32)id << 2))->v == 0) {
        return NULL;
    }

    if (lbl_80277834.v == 0) {
        void* p = HSD_Alloc(0x94);

        lbl_80277834.v = GADDR(p);
        memset(p, 0, 0x94);
    }
    gp = DP(PsGen, lbl_80277834.v);
    if (gp != NULL) {
        u16 n = (u16)(lbl_8027781C.v + 1);
        u16 top = lbl_80277816.v;
        u32 last;

        lbl_8027781C.v = n;
        if (n > top) {
            lbl_80277816.v = n;
        }
        last = lbl_8027782C.v;
        lbl_80277834.v = gp->next;
        if (last != 0 && (last = DP(PsGen, last)->next) != 0) {
            /* detrás del siguiente del anterior (el generador en curso) */
            gp->next = DP(PsGen, last)->next;
            DP(PsGen, DP(PsGen, lbl_8027782C.v)->next)->next = GADDR(gp);
        } else if (lbl_80277830.v == 0) {
            gp->next = 0;
            lbl_80277830.v = GADDR(gp);
        } else {
            gp->next = DP(PsGen, lbl_80277830.v)->next;
            DP(PsGen, lbl_80277830.v)->next = GADDR(gp);
        }
        gp->id = (u16)psGetNewIDNum();
        gp->appsrt = 0;
        gp->userfunc = 0;
    }
    if (gp == NULL) {
        return NULL;
    }

    zero = lbl_8027BE00.v;
    gp->type = ps_gen_desc(bank, id)->type;
    gp->bank = (u8)bank;
    gp->link = (u8)link;
    gp->kind = ps_gen_desc(bank, id)->kind;
    gp->texgrp = (u8)ps_gen_desc(bank, id)->texgrp;
    gp->life = ps_gen_desc(bank, id)->life;
    gp->genlife = ps_gen_desc(bank, id)->genlife;
    gp->pos[2] = zero;
    gp->pos[1] = zero;
    gp->pos[0] = zero;
    gp->vel[0] = ps_gen_desc(bank, id)->vel[0];
    gp->vel[1] = ps_gen_desc(bank, id)->vel[1];
    gp->vel[2] = ps_gen_desc(bank, id)->vel[2];
    gp->grav = ps_gen_desc(bank, id)->grav;
    gp->fric = ps_gen_desc(bank, id)->fric;
    gp->size = ps_gen_desc(bank, id)->size;
    gp->cmdlist = GADDR(ps_gen_desc(bank, id)) + 0x3C;
    gp->radius = ps_gen_desc(bank, id)->radius;
    gp->angle = ps_gen_desc(bank, id)->angle;
    gp->random = ps_gen_desc(bank, id)->random;

    /* partículas pendientes del primer frame */
    if (gp->kind & 0x100) {
        f32 r = gp->random;

        if (r < zero) {
            gp->count = (lbl_8027BE04.v + r > lbl_8027BE18.v) ? lbl_8027BE04.v : zero;
        } else {
            gp->count = lbl_8027BE60.v;
        }
    } else if (gp->random < zero) {
        gp->count = zero;
    } else {
        gp->count = HSD_Randf();
    }

    /* grupo de texturas con paleta */
    {
        u32 tg = DP(gu32, ps_bank_word(GADDR(lbl_8024A870), bank) + ((u32)gp->texgrp << 2))->v;

        if (tg != 0 && DP(gu16, tg + 0x16)->v != 0) {
            gp->kind |= 0x10;
        }
    }

    gp->jobj = 0;
    gp->nchild = 0;
    switch (gp->type & 0xF) {
    case 0:
    case 3:
    case 4: {
        f32 z = lbl_8027BE00.v;
        f32 a0 = ps_gen_desc(bank, id)->aux[0];

        if (z == a0 && z == ps_gen_desc(bank, id)->aux[1]) {
            gp->aux[0] = z;
            gp->aux[1] = lbl_8027BE64.v;
        } else {
            gp->aux[0] = a0;
            gp->aux[1] = ps_gen_desc(bank, id)->aux[1];
        }
        break;
    }
    case 1:
        gp->aux[0] = ps_gen_desc(bank, id)->aux[0];
        gp->aux[1] = ps_gen_desc(bank, id)->aux[1];
        gp->aux[2] = ps_gen_desc(bank, id)->aux[2];
        break;
    case 2:
        break;
    case 6:
    case 7: {
        f32 z = lbl_8027BE00.v;
        f32 a0 = ps_gen_desc(bank, id)->aux[0];

        if (z == a0 && z == ps_gen_desc(bank, id)->aux[1]) {
            gp->aux[0] = z;
            gp->aux[1] = lbl_8027BE64.v;
        } else {
            gp->aux[0] = a0;
            gp->aux[1] = ps_gen_desc(bank, id)->aux[1];
        }
        gp->aux[2] = ps_gen_desc(bank, id)->aux[2];
        break;
    }
    case 5: {
        f32 z = lbl_8027BE00.v;
        f32 v;

        v = ps_gen_desc(bank, id)->aux[0];
        gp->aux[0] = v;
        gp->aux[3] = v;
        v = ps_gen_desc(bank, id)->aux[1];
        gp->aux[1] = v;
        gp->aux[7] = v;
        v = ps_gen_desc(bank, id)->aux[2];
        gp->aux[2] = v;
        gp->aux[11] = v;
        gp->aux[10] = z;
        gp->aux[9] = z;
        gp->aux[8] = z;
        gp->aux[6] = z;
        gp->aux[5] = z;
        gp->aux[4] = z;
        gp->auxflag = 0;
        if (ps_gen_desc(bank, id)->aux[0] < z) {
            gp->auxflag |= 1;
        }
        if (ps_gen_desc(bank, id)->aux[1] < lbl_8027BE00.v) {
            gp->auxflag |= 2;
        }
        if (ps_gen_desc(bank, id)->aux[2] < lbl_8027BE00.v) {
            gp->auxflag |= 4;
        }
        break;
    }
    case 8: {
        f32 vx = gp->vel[0], vy = gp->vel[1], vz = gp->vel[2];
        f32 h;

        gp->aux[0] = ps_sqrtf(vz * vz + (vx * vx + vy * vy));
        vx = gp->vel[0];
        vz = gp->vel[2];
        h = ps_sqrtf(vx * vx + vz * vz);
        if (h < lbl_8027BE68.v) {
            gp->aux[1] = (gp->vel[1] >= lbl_8027BE00.v) ? lbl_8027BE28.v : lbl_8027BE2C.v;
        } else {
            gp->aux[1] = PPC_FRSP(msl_atan2(gp->vel[1], h));
        }
        gp->aux[3] = ps_atan2(gp->vel[2], gp->vel[0]);
        gp->aux[2] = ps_gen_desc(bank, id)->aux[0];
        if (gp->aux[2] < lbl_8027BE00.v) {
            gp->aux[2] = -gp->aux[2];
            gp->aux[0] = -gp->aux[0];
        }
        gp->aux[4] = ps_gen_desc(bank, id)->aux[1];
        break;
    }
    default: {
        u32 cb = lbl_8027783C.v;

        if (cb != 0) {
            GFNCALL(void (*)(PsGen*), cb)(gp);
        }
        break;
    }
    }

    if (gp->kind & 0x20000) {
        gp->type |= 0x800;
        psAddGeneratorAppSRT(gp, 0);
        if (gp->appsrt != 0) {
            DP(u8, gp->appsrt + 0x72)[0] = 1;
            DP(PsGenSRT, gp->appsrt)->gp = GADDR(gp);
        }
    }
    return gp;
}

/* RKO (03/10/26 19:11) — T5.52: el generador sigue al JObj (que se guarda aunque sea NULL; HSD_JObjRef en línea) con
 * type 0x100 + 0x200 (posición) + 0x400 (giro), o sin el giro si kind tiene 0x20000 (el AppSRT lo lleva) */
static inline PsGen* ps_create_jobj(s32 link, s32 bank, s32 id, HSD_JObj* jobj) {
    PsGen* gp = psCreateGeneratorID(link, bank, id);
    u16 f;

    if (gp == NULL) {
        return NULL;
    }
    gp->jobj = GADDR(jobj);
    if (jobj != NULL) {
        ps_obj* o = (ps_obj*)jobj;

        o->ref_count++;
        if (o->ref_count == 0xFFFF) {
            __assert(lbl_802188A4, 0x5D, lbl_802188B0);
        }
    }
    f = (gp->kind & 0x20000) ? 0x500 : 0x700;
    gp->type |= f;
    return gp;
}

/* RKO (03/10/26 19:11) — T5.52: generador que sigue a su JObj en cada frame */
PsGen* psCreateGeneratorIDJObjD(s32 link, s32 bank, s32 id, HSD_JObj* jobj) {
    return ps_create_jobj(link, bank, id, jobj);
}

/* RKO (03/10/26 19:11) — T5.52: generador que toma la posición del JObj solo una vez: va a la lista pendiente
 * lbl_80277828, y el siguiente psExecGenerator lo coloca y suelta el JObj */
PsGen* psCreateGeneratorIDJObjS(s32 link, s32 bank, s32 id, HSD_JObj* jobj) {
    PsGen* gp = ps_create_jobj(link, bank, id, jobj);

    if (gp == NULL) {
        return NULL;
    }
    lbl_80277828.v = GA_RAW(HSD_SListAppend(DP(void, lbl_80277828.v), (void*)gp));
    return gp;
}

/* RKO (03/10/26 19:11) — T5.52: un frame de los generadores. Primero los pendientes de JObjS (fixGeneratorJObj y se
 * suelta el JObj). Después, cada vivo salvo los de las listas enmascaradas (bit 16 + link de mask) o en pausa (kind
 * 0x800): sigue a su JObj (0x100; matriz al día y 0x200 posición, 0x800/0x1000 traslación/escala del AppSRT propio,
 * 0x2000 giro del AppSRT sin comprobarlo), acumula count (count - random si random < 0; si no, + random * Randf), genera
 * si count >= 1 (generateParticle devuelve el count que queda) y, al agotar genlife, lo mata (ps_kill_found). Durante
 * el recorrido lbl_8027782C es el anterior al que se ejecuta (psCreateGeneratorID enlaza detrás). */
void psExecGenerator(u32 mask) {
    u32 g;

    while (lbl_80277828.v != 0) {
        PsGen* gp = DP(PsGen, DP(gu32, lbl_80277828.v + 4)->v);

        fixGeneratorJObj(gp);
        lbl_80277828.v = GA_RAW(HSD_SListRemove(DP(void, lbl_80277828.v)));
        if (gp->jobj != 0) {
            HSD_JObjUnref(DP(HSD_JObj, gp->jobj));
            gp->jobj = 0;
        }
    }

    g = lbl_80277830.v;
    lbl_8027782C.v = 0;
    while (g != 0) {
        PsGen* gp = DP(PsGen, g);

        if ((mask & PPC_SLW(1, gp->link + 0x10)) != 0 || (gp->kind & 0x800)) {
            lbl_8027782C.v = g;
            g = gp->next;
            continue;
        }
        if ((gp->type & 0x100) && gp->jobj != 0) {
            HSD_JObj* j = DP(HSD_JObj, gp->jobj);
            PsGenSRT* a;

            /* HSD_JObjSetupMatrix en línea (su aserto de NULL no se alcanza) */
            {
                u32 fl = j->flags;

                if (!(fl & 0x00800000) && (fl & 0x40)) {
                    HSD_JObjSetupMatrixSub(j);
                }
            }
            if (gp->type & 0x200) {
                gp->pos[0] = DP(HSD_JObj, gp->jobj)->mtx[3];
                gp->pos[1] = DP(HSD_JObj, gp->jobj)->mtx[7];
                gp->pos[2] = DP(HSD_JObj, gp->jobj)->mtx[11];
            }
            if ((gp->type & 0x800) && (a = DP(PsGenSRT, gp->appsrt)) != NULL && a->gp == g) {
                a->trans[0] = DP(HSD_JObj, gp->jobj)->mtx[3];
                DP(PsGenSRT, gp->appsrt)->trans[1] = DP(HSD_JObj, gp->jobj)->mtx[7];
                DP(PsGenSRT, gp->appsrt)->trans[2] = DP(HSD_JObj, gp->jobj)->mtx[11];
            }
            if ((gp->type & 0x1000) && (a = DP(PsGenSRT, gp->appsrt)) != NULL && a->gp == g) {
                HSD_MtxGetScale(DP(const f32, gp->jobj + 0x44), (u8*)a + 0x24);
            }
            if (gp->type & 0x2000) {
                HSD_MtxGetRotation(DP(const f32, gp->jobj + 0x44), DP(void, gp->appsrt + 0x14));
            }
        }

        {
            f32 r = gp->random;

            if (r < lbl_8027BE00.v) {
                gp->count = gp->count - r;
            } else {
                f32 q = HSD_Randf();

                gp->count = PPC_FMADDS(gp->random, q, gp->count);
            }
        }
        if (gp->count >= lbl_8027BE04.v) {
            gp->count = generateParticle(gp);
        }
        {
            u16 gl = gp->genlife;

            if (gl != 0) {
                gl = (u16)(gl - 1);
                gp->genlife = gl;
                if (gl == 0) {
                    u32 prev = ps_kill_found(gp);

                    lbl_8027782C.v = prev;
                    g = (prev != 0) ? DP(PsGen, prev)->next : lbl_80277830.v;
                    continue;
                }
            }
        }
        lbl_8027782C.v = g;
        g = gp->next;
    }
}
#endif
