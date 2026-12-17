/* RKO (02/10/26 14:12) — T5.47: game/pobj3.c (0x801B8178-0x801BA2B8, G4NJDA; decomp propio desde el asm de GNT4 — KAR no se copia): trozo de pobj.c: formas animadas (vértices, normales y NBT de las shape anims, intérprete de su display list, drawShapeAnim), matrices de modelo rígido, compartido y por envolventes, y HSD_PObjDisp. En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GXBegin();
void GXCallDisplayList();
void GXClearVtxDesc();
void GXLoadNrmMtxImm();
void GXLoadPosMtxImm();
void GXLoadTexMtxImm();
void GXSetArray();
void GXSetCurrentMtx();
void GXSetVtxAttrFmt();
void GXSetVtxDesc();
void HSD_Alloc();
void HSD_Index2PosNrmMtx();
void HSD_Index2TexMtx();
void HSD_JObjGetCurrent();
void HSD_JObjSetupMatrixSub();
void HSD_MtxScaledAdd();
void HSD_Panic();
void HSD_PerfCountEnvelopeBlending();
void HSD_StateSetCullMode();
void OSReport();
void PSMTXConcat();
void PSMTXCopy();
void PSMTXInvXpose();
void _HSD_TObjGetCurrentByType();
void _HSD_mkEnvelopeModelNodeMtx();
void __assert();
void _restgpr_19();
void _restgpr_22();
void _restgpr_24();
void _restgpr_26();
void _restgpr_27();
void _savegpr_19();
void _savegpr_22();
void _savegpr_24();
void _savegpr_26();
void _savegpr_27();
extern u8 jumptable_80219F34[];
extern u8 lbl_80219D58[];
extern u8 lbl_80219E48[];
extern u8 lbl_80219E78[];
extern u8 lbl_80219E94[];
extern u8 lbl_80219EC4[];
extern u8 lbl_80219F08[];
extern u8 lbl_8021A05C[];
extern u8 lbl_8021AC10[];
extern u8 lbl_8024B158[];
extern u8 lbl_80276CE8[7];
extern u8 lbl_80276CF8[7];
extern u8 lbl_80276D00[5];
extern u8 lbl_80276D08[8];
extern u8 lbl_8027797C[4];
extern u8 lbl_80277980[4];
extern u8 lbl_80277984[4];
extern u8 lbl_80277988[4];
extern u8 lbl_8027798C[4];
extern u8 lbl_80277990[8];
extern const gf32 lbl_8027BFF8;
extern const gf64 lbl_8027C000;
extern const gf64 lbl_8027C008;
extern const gf64 lbl_8027C010;
extern const gf64 lbl_8027C018;
extern const gf32 lbl_8027C020;
void memcpy();
void HSD_ClearVtxDesc();
void get_shape_vertex_xyz();
void get_shape_normal_xyz();
void get_shape_nbt_xyz();
void interpretShapeAnimDisplayList();
void drawShapeAnim();
void HSD_PObjClearMtxMark();
void SetupRigidModelMtx();
void SetupSharedVtxModelMtx();
void SetupEnvelopeModelMtx();
void HSD_PObjDisp();

asm void HSD_ClearVtxDesc() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl GXClearVtxDesc
    li r0, 0x0
    stw r0, lbl_8027798C(r13)
    stw r0, lbl_80277990(r13)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void get_shape_vertex_xyz() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    mr r31, r6
    stw r30, 0x48(r1)
    stw r29, 0x44(r1)
    mr r29, r3
    slwi r3, r4, 2
    lwz r7, 0x8(r29)
    lwz r4, 0xc(r29)
    lwz r0, 0x4(r7)
    lwzx r4, r4, r3
    cmpwi r0, 0x3
    bne lbl_801B81FC
    slwi r0, r5, 1
    add r3, r4, r0
    lbzx r4, r4, r0
    lbz r0, 0x1(r3)
    slwi r3, r4, 8
    add r30, r3, r0
    b lbl_801B8200
lbl_801B81FC:
    lbzx r30, r4, r5
lbl_801B8200:
    lwz r0, 0x8(r7)
    cmpwi r0, 0x1
    beq lbl_801B8220
    lis r4, lbl_80219E48@ha
    la r3, lbl_80276CE8(r13)
    addi r5, r4, lbl_80219E48@l
    li r4, 0x43a
    bl __assert
lbl_801B8220:
    lwz r5, 0x8(r29)
    lhz r0, 0x12(r5)
    lwz r6, 0xc(r5)
    mullw r0, r30, r0
    lwz r3, 0x14(r5)
    cmpwi r6, 0x4
    add r4, r3, r0
    bne lbl_801B8250
    mr r3, r31
    li r5, 0xc
    bl memcpy
    b lbl_801B8514
lbl_801B8250:
    cmpwi r6, 0x2
    lbz r0, 0x10(r5)
    li r3, 0x1
    slw r0, r3, r0
    beq lbl_801B83C8
    bge lbl_801B8278
    cmpwi r6, 0x0
    beq lbl_801B8284
    bge lbl_801B831C
    b lbl_801B8500
lbl_801B8278:
    cmpwi r6, 0x4
    bge lbl_801B8500
    b lbl_801B8460
lbl_801B8284:
    lbz r5, 0x0(r4)
    lis r3, 0x4330
    xoris r0, r0, 0x8000
    stw r3, 0x8(r1)
    lfd f3, lbl_8027C000(r2)
    stw r5, 0xc(r1)
    lfd f2, lbl_8027C008(r2)
    lfd f0, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f1, f0, f3
    stw r3, 0x10(r1)
    lfd f0, 0x10(r1)
    stw r3, 0x18(r1)
    fsubs f0, f0, f2
    stw r0, 0x24(r1)
    fdivs f1, f1, f0
    stw r3, 0x20(r1)
    lfd f0, 0x20(r1)
    stw r3, 0x28(r1)
    stw r0, 0x34(r1)
    stw r3, 0x30(r1)
    stfs f1, 0x0(r31)
    fsubs f1, f0, f2
    lfd f0, 0x30(r1)
    lbz r0, 0x1(r4)
    fsubs f0, f0, f2
    stw r0, 0x1c(r1)
    lfd f2, 0x18(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x4(r31)
    lbz r0, 0x2(r4)
    stw r0, 0x2c(r1)
    lfd f1, 0x28(r1)
    fsubs f1, f1, f3
    fdivs f0, f1, f0
    stfs f0, 0x8(r31)
    b lbl_801B8514
lbl_801B831C:
    lbz r5, 0x0(r4)
    lis r3, 0x4330
    xoris r0, r0, 0x8000
    stw r3, 0x30(r1)
    extsb r5, r5
    lfd f3, lbl_8027C008(r2)
    xoris r5, r5, 0x8000
    stw r0, 0x2c(r1)
    stw r5, 0x34(r1)
    stw r3, 0x28(r1)
    lfd f1, 0x30(r1)
    lfd f0, 0x28(r1)
    fsubs f1, f1, f3
    stw r3, 0x20(r1)
    fsubs f0, f0, f3
    stw r0, 0x1c(r1)
    fdivs f1, f1, f0
    stw r3, 0x18(r1)
    lfd f0, 0x18(r1)
    stw r3, 0x10(r1)
    stw r0, 0xc(r1)
    stw r3, 0x8(r1)
    stfs f1, 0x0(r31)
    fsubs f1, f0, f3
    lfd f0, 0x8(r1)
    lbz r0, 0x1(r4)
    fsubs f0, f0, f3
    extsb r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    lfd f2, 0x20(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x4(r31)
    lbz r0, 0x2(r4)
    extsb r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f3
    fdivs f0, f1, f0
    stfs f0, 0x8(r31)
    b lbl_801B8514
lbl_801B83C8:
    lhz r5, 0x0(r4)
    lis r3, 0x4330
    xoris r0, r0, 0x8000
    stw r3, 0x30(r1)
    lfd f3, lbl_8027C000(r2)
    stw r5, 0x34(r1)
    lfd f2, lbl_8027C008(r2)
    lfd f0, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f1, f0, f3
    stw r3, 0x28(r1)
    lfd f0, 0x28(r1)
    stw r3, 0x20(r1)
    fsubs f0, f0, f2
    stw r0, 0x1c(r1)
    fdivs f1, f1, f0
    stw r3, 0x18(r1)
    lfd f0, 0x18(r1)
    stw r3, 0x10(r1)
    stw r0, 0xc(r1)
    stw r3, 0x8(r1)
    stfs f1, 0x0(r31)
    fsubs f1, f0, f2
    lfd f0, 0x8(r1)
    lhz r0, 0x2(r4)
    fsubs f0, f0, f2
    stw r0, 0x24(r1)
    lfd f2, 0x20(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x4(r31)
    lhz r0, 0x4(r4)
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f3
    fdivs f0, f1, f0
    stfs f0, 0x8(r31)
    b lbl_801B8514
lbl_801B8460:
    lha r5, 0x0(r4)
    lis r3, 0x4330
    xoris r0, r0, 0x8000
    stw r3, 0x30(r1)
    xoris r5, r5, 0x8000
    lfd f3, lbl_8027C008(r2)
    stw r5, 0x34(r1)
    lfd f0, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f1, f0, f3
    stw r3, 0x28(r1)
    lfd f0, 0x28(r1)
    stw r3, 0x20(r1)
    fsubs f0, f0, f3
    stw r0, 0x1c(r1)
    fdivs f1, f1, f0
    stw r3, 0x18(r1)
    lfd f0, 0x18(r1)
    stw r3, 0x10(r1)
    stw r0, 0xc(r1)
    stw r3, 0x8(r1)
    stfs f1, 0x0(r31)
    fsubs f1, f0, f3
    lfd f0, 0x8(r1)
    lha r0, 0x2(r4)
    fsubs f0, f0, f3
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    lfd f2, 0x20(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x4(r31)
    lha r0, 0x4(r4)
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f3
    fdivs f0, f1, f0
    stfs f0, 0x8(r31)
    b lbl_801B8514
lbl_801B8500:
    lis r4, lbl_80219E78@ha
    la r3, lbl_80276CE8(r13)
    addi r5, r4, lbl_80219E78@l
    li r4, 0x465
    bl HSD_Panic
lbl_801B8514:
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    lwz r29, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void get_shape_normal_xyz() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    mr r31, r6
    stw r30, 0x48(r1)
    stw r29, 0x44(r1)
    mr r29, r3
    slwi r3, r4, 2
    lwz r7, 0x14(r29)
    lwz r4, 0x18(r29)
    lwz r0, 0x4(r7)
    lwzx r4, r4, r3
    cmpwi r0, 0x3
    bne lbl_801B8588
    slwi r0, r5, 1
    add r3, r4, r0
    lbzx r4, r4, r0
    lbz r0, 0x1(r3)
    slwi r3, r4, 8
    add r30, r3, r0
    b lbl_801B858C
lbl_801B8588:
    lbzx r30, r4, r5
lbl_801B858C:
    lwz r0, 0x8(r7)
    cmpwi r0, 0x0
    beq lbl_801B85AC
    lis r4, lbl_80219E94@ha
    la r3, lbl_80276CE8(r13)
    addi r5, r4, lbl_80219E94@l
    li r4, 0x479
    bl __assert
lbl_801B85AC:
    lwz r5, 0x14(r29)
    lhz r0, 0x12(r5)
    lwz r6, 0xc(r5)
    mullw r0, r30, r0
    lwz r3, 0x14(r5)
    cmpwi r6, 0x4
    add r4, r3, r0
    bne lbl_801B85DC
    mr r3, r31
    li r5, 0xc
    bl memcpy
    b lbl_801B88A0
lbl_801B85DC:
    cmpwi r6, 0x2
    lbz r0, 0x10(r5)
    li r3, 0x1
    slw r0, r3, r0
    beq lbl_801B8754
    bge lbl_801B8604
    cmpwi r6, 0x0
    beq lbl_801B8610
    bge lbl_801B86A8
    b lbl_801B888C
lbl_801B8604:
    cmpwi r6, 0x4
    bge lbl_801B888C
    b lbl_801B87EC
lbl_801B8610:
    lbz r5, 0x0(r4)
    lis r3, 0x4330
    xoris r0, r0, 0x8000
    stw r3, 0x8(r1)
    lfd f3, lbl_8027C000(r2)
    stw r5, 0xc(r1)
    lfd f2, lbl_8027C008(r2)
    lfd f0, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f1, f0, f3
    stw r3, 0x10(r1)
    lfd f0, 0x10(r1)
    stw r3, 0x18(r1)
    fsubs f0, f0, f2
    stw r0, 0x24(r1)
    fdivs f1, f1, f0
    stw r3, 0x20(r1)
    lfd f0, 0x20(r1)
    stw r3, 0x28(r1)
    stw r0, 0x34(r1)
    stw r3, 0x30(r1)
    stfs f1, 0x0(r31)
    fsubs f1, f0, f2
    lfd f0, 0x30(r1)
    lbz r0, 0x1(r4)
    fsubs f0, f0, f2
    stw r0, 0x1c(r1)
    lfd f2, 0x18(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x4(r31)
    lbz r0, 0x2(r4)
    stw r0, 0x2c(r1)
    lfd f1, 0x28(r1)
    fsubs f1, f1, f3
    fdivs f0, f1, f0
    stfs f0, 0x8(r31)
    b lbl_801B88A0
lbl_801B86A8:
    lbz r5, 0x0(r4)
    lis r3, 0x4330
    xoris r0, r0, 0x8000
    stw r3, 0x30(r1)
    extsb r5, r5
    lfd f3, lbl_8027C008(r2)
    xoris r5, r5, 0x8000
    stw r0, 0x2c(r1)
    stw r5, 0x34(r1)
    stw r3, 0x28(r1)
    lfd f1, 0x30(r1)
    lfd f0, 0x28(r1)
    fsubs f1, f1, f3
    stw r3, 0x20(r1)
    fsubs f0, f0, f3
    stw r0, 0x1c(r1)
    fdivs f1, f1, f0
    stw r3, 0x18(r1)
    lfd f0, 0x18(r1)
    stw r3, 0x10(r1)
    stw r0, 0xc(r1)
    stw r3, 0x8(r1)
    stfs f1, 0x0(r31)
    fsubs f1, f0, f3
    lfd f0, 0x8(r1)
    lbz r0, 0x1(r4)
    fsubs f0, f0, f3
    extsb r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    lfd f2, 0x20(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x4(r31)
    lbz r0, 0x2(r4)
    extsb r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f3
    fdivs f0, f1, f0
    stfs f0, 0x8(r31)
    b lbl_801B88A0
lbl_801B8754:
    lhz r5, 0x0(r4)
    lis r3, 0x4330
    xoris r0, r0, 0x8000
    stw r3, 0x30(r1)
    lfd f3, lbl_8027C000(r2)
    stw r5, 0x34(r1)
    lfd f2, lbl_8027C008(r2)
    lfd f0, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f1, f0, f3
    stw r3, 0x28(r1)
    lfd f0, 0x28(r1)
    stw r3, 0x20(r1)
    fsubs f0, f0, f2
    stw r0, 0x1c(r1)
    fdivs f1, f1, f0
    stw r3, 0x18(r1)
    lfd f0, 0x18(r1)
    stw r3, 0x10(r1)
    stw r0, 0xc(r1)
    stw r3, 0x8(r1)
    stfs f1, 0x0(r31)
    fsubs f1, f0, f2
    lfd f0, 0x8(r1)
    lhz r0, 0x2(r4)
    fsubs f0, f0, f2
    stw r0, 0x24(r1)
    lfd f2, 0x20(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x4(r31)
    lhz r0, 0x4(r4)
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f3
    fdivs f0, f1, f0
    stfs f0, 0x8(r31)
    b lbl_801B88A0
lbl_801B87EC:
    lha r5, 0x0(r4)
    lis r3, 0x4330
    xoris r0, r0, 0x8000
    stw r3, 0x30(r1)
    xoris r5, r5, 0x8000
    lfd f3, lbl_8027C008(r2)
    stw r5, 0x34(r1)
    lfd f0, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f1, f0, f3
    stw r3, 0x28(r1)
    lfd f0, 0x28(r1)
    stw r3, 0x20(r1)
    fsubs f0, f0, f3
    stw r0, 0x1c(r1)
    fdivs f1, f1, f0
    stw r3, 0x18(r1)
    lfd f0, 0x18(r1)
    stw r3, 0x10(r1)
    stw r0, 0xc(r1)
    stw r3, 0x8(r1)
    stfs f1, 0x0(r31)
    fsubs f1, f0, f3
    lfd f0, 0x8(r1)
    lha r0, 0x2(r4)
    fsubs f0, f0, f3
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    lfd f2, 0x20(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x4(r31)
    lha r0, 0x4(r4)
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f3
    fdivs f0, f1, f0
    stfs f0, 0x8(r31)
    b lbl_801B88A0
lbl_801B888C:
    lis r4, lbl_80219EC4@ha
    la r3, lbl_80276CE8(r13)
    addi r5, r4, lbl_80219EC4@l
    li r4, 0x4a4
    bl HSD_Panic
lbl_801B88A0:
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    lwz r29, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void get_shape_nbt_xyz() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    addi r11, r1, 0x50
    bl _savegpr_27
    mr r30, r3
    lis r8, lbl_80219D58@ha
    lwz r3, 0x14(r3)
    slwi r4, r4, 2
    lwz r7, 0x18(r30)
    mr r27, r5
    lwz r0, 0x0(r3)
    mr r31, r6
    lwzx r28, r7, r4
    addi r29, r8, lbl_80219D58@l
    cmpwi r0, 0x19
    beq lbl_801B8910
    addi r5, r29, 0x184
    la r3, lbl_80276CE8(r13)
    li r4, 0x4b1
    bl __assert
lbl_801B8910:
    lwz r4, 0x14(r30)
    lwz r0, 0x4(r4)
    cmpwi r0, 0x3
    bne lbl_801B893C
    slwi r0, r27, 1
    add r3, r28, r0
    lbzx r5, r28, r0
    lbz r0, 0x1(r3)
    slwi r3, r5, 8
    add r28, r3, r0
    b lbl_801B8940
lbl_801B893C:
    lbzx r28, r28, r27
lbl_801B8940:
    lwz r0, 0x8(r4)
    cmpwi r0, 0x0
    beq lbl_801B895C
    addi r5, r29, 0x13c
    la r3, lbl_80276CE8(r13)
    li r4, 0x4ba
    bl __assert
lbl_801B895C:
    lwz r5, 0x14(r30)
    lhz r0, 0x12(r5)
    lwz r6, 0xc(r5)
    mullw r0, r28, r0
    lwz r3, 0x14(r5)
    cmpwi r6, 0x4
    add r4, r3, r0
    bne lbl_801B898C
    mr r3, r31
    li r5, 0x24
    bl memcpy
    b lbl_801B8CAC
lbl_801B898C:
    cmpwi r6, 0x2
    lbz r0, 0x10(r5)
    li r3, 0x1
    slw r3, r3, r0
    beq lbl_801B8B34
    bge lbl_801B89B4
    cmpwi r6, 0x0
    beq lbl_801B89C0
    bge lbl_801B8A70
    b lbl_801B8C9C
lbl_801B89B4:
    cmpwi r6, 0x4
    bge lbl_801B8C9C
    b lbl_801B8BE4
lbl_801B89C0:
    li r0, 0x3
    mr r6, r31
    xoris r3, r3, 0x8000
    lfd f4, lbl_8027C000(r2)
    lfd f3, lbl_8027C008(r2)
    lis r5, 0x4330
    mtctr r0
lbl_801B89DC:
    lbz r0, 0x0(r4)
    stw r5, 0x8(r1)
    stw r0, 0xc(r1)
    lfd f0, 0x8(r1)
    stw r3, 0x14(r1)
    fsubs f1, f0, f4
    stw r5, 0x10(r1)
    lfd f0, 0x10(r1)
    stw r5, 0x18(r1)
    fsubs f0, f0, f3
    stw r3, 0x24(r1)
    fdivs f1, f1, f0
    stw r5, 0x20(r1)
    lfd f0, 0x20(r1)
    stw r5, 0x28(r1)
    stw r3, 0x34(r1)
    stw r5, 0x30(r1)
    stfs f1, 0x0(r6)
    fsubs f1, f0, f3
    lfd f0, 0x30(r1)
    lbz r0, 0x1(r4)
    fsubs f0, f0, f3
    stw r0, 0x1c(r1)
    lfd f2, 0x18(r1)
    fsubs f2, f2, f4
    fdivs f1, f2, f1
    stfs f1, 0x4(r6)
    lbz r0, 0x2(r4)
    addi r4, r4, 0x3
    stw r0, 0x2c(r1)
    lfd f1, 0x28(r1)
    fsubs f1, f1, f4
    fdivs f0, f1, f0
    stfs f0, 0x8(r6)
    addi r6, r6, 0xc
    bdnz lbl_801B89DC
    b lbl_801B8CAC
lbl_801B8A70:
    li r0, 0x3
    mr r6, r31
    xoris r3, r3, 0x8000
    lfd f3, lbl_8027C008(r2)
    lis r5, 0x4330
    mtctr r0
lbl_801B8A88:
    lbz r0, 0x0(r4)
    stw r5, 0x30(r1)
    extsb r0, r0
    xoris r0, r0, 0x8000
    stw r3, 0x2c(r1)
    stw r0, 0x34(r1)
    stw r5, 0x28(r1)
    lfd f1, 0x30(r1)
    lfd f0, 0x28(r1)
    fsubs f1, f1, f3
    stw r5, 0x20(r1)
    fsubs f0, f0, f3
    stw r3, 0x1c(r1)
    fdivs f1, f1, f0
    stw r5, 0x18(r1)
    lfd f0, 0x18(r1)
    stw r5, 0x10(r1)
    stw r3, 0xc(r1)
    stw r5, 0x8(r1)
    stfs f1, 0x0(r6)
    fsubs f1, f0, f3
    lfd f0, 0x8(r1)
    lbz r0, 0x1(r4)
    fsubs f0, f0, f3
    extsb r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    lfd f2, 0x20(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x4(r6)
    lbz r0, 0x2(r4)
    addi r4, r4, 0x3
    extsb r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f3
    fdivs f0, f1, f0
    stfs f0, 0x8(r6)
    addi r6, r6, 0xc
    bdnz lbl_801B8A88
    b lbl_801B8CAC
lbl_801B8B34:
    li r0, 0x3
    mr r6, r31
    xoris r3, r3, 0x8000
    lfd f4, lbl_8027C000(r2)
    lfd f3, lbl_8027C008(r2)
    lis r5, 0x4330
    mtctr r0
lbl_801B8B50:
    lhz r0, 0x0(r4)
    stw r5, 0x30(r1)
    stw r0, 0x34(r1)
    lfd f0, 0x30(r1)
    stw r3, 0x2c(r1)
    fsubs f1, f0, f4
    stw r5, 0x28(r1)
    lfd f0, 0x28(r1)
    stw r5, 0x20(r1)
    fsubs f0, f0, f3
    stw r3, 0x1c(r1)
    fdivs f1, f1, f0
    stw r5, 0x18(r1)
    lfd f0, 0x18(r1)
    stw r5, 0x10(r1)
    stw r3, 0xc(r1)
    stw r5, 0x8(r1)
    stfs f1, 0x0(r6)
    fsubs f1, f0, f3
    lfd f0, 0x8(r1)
    lhz r0, 0x2(r4)
    fsubs f0, f0, f3
    stw r0, 0x24(r1)
    lfd f2, 0x20(r1)
    fsubs f2, f2, f4
    fdivs f1, f2, f1
    stfs f1, 0x4(r6)
    lhz r0, 0x4(r4)
    addi r4, r4, 0x6
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f4
    fdivs f0, f1, f0
    stfs f0, 0x8(r6)
    addi r6, r6, 0xc
    bdnz lbl_801B8B50
    b lbl_801B8CAC
lbl_801B8BE4:
    li r0, 0x3
    mr r6, r31
    xoris r3, r3, 0x8000
    lfd f3, lbl_8027C008(r2)
    lis r5, 0x4330
    mtctr r0
lbl_801B8BFC:
    lha r0, 0x0(r4)
    stw r5, 0x30(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x34(r1)
    lfd f0, 0x30(r1)
    stw r3, 0x2c(r1)
    fsubs f1, f0, f3
    stw r5, 0x28(r1)
    lfd f0, 0x28(r1)
    stw r5, 0x20(r1)
    fsubs f0, f0, f3
    stw r3, 0x1c(r1)
    fdivs f1, f1, f0
    stw r5, 0x18(r1)
    lfd f0, 0x18(r1)
    stw r5, 0x10(r1)
    stw r3, 0xc(r1)
    stw r5, 0x8(r1)
    stfs f1, 0x0(r6)
    fsubs f1, f0, f3
    lfd f0, 0x8(r1)
    lha r0, 0x2(r4)
    fsubs f0, f0, f3
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    lfd f2, 0x20(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x4(r6)
    lha r0, 0x4(r4)
    addi r4, r4, 0x6
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f3
    fdivs f0, f1, f0
    stfs f0, 0x8(r6)
    addi r6, r6, 0xc
    bdnz lbl_801B8BFC
    b lbl_801B8CAC
lbl_801B8C9C:
    addi r5, r29, 0x16c
    la r3, lbl_80276CE8(r13)
    li r4, 0x4d9
    bl HSD_Panic
lbl_801B8CAC:
    addi r11, r1, 0x50
    bl _restgpr_27
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void interpretShapeAnimDisplayList() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_22
    mr r29, r3
    mr r30, r4
    lhz r0, 0xe(r3)
    mr r31, r5
    lwz r27, 0x10(r3)
    li r25, 0x0
    slwi r26, r0, 5
    b lbl_801B8FC4
lbl_801B8CF8:
    lbz r5, 0x0(r27)
    li r23, 0x3
    lbz r4, 0x1(r27)
    rlwinm. r3, r5, 0, 24, 28
    lbz r24, 0x2(r27)
    rlwimi r24, r4, 8, 16, 23
    beq lbl_801B8FD0
    clrlwi r4, r5, 29
    clrlwi r5, r24, 16
    bl GXBegin
    li r22, 0x0
    b lbl_801B8FB4
lbl_801B8D28:
    li r28, 0x0
lbl_801B8D2C:
    lwz r0, 0x8(r29)
    add r6, r0, r28
    lwz r4, 0x0(r6)
    cmpwi r4, 0xff
    beq lbl_801B8FB0
    cmplwi r4, 0x19
    lbzx r0, r27, r23
    addi r23, r23, 0x1
    bgt lbl_801B8F88
    lis r5, jumptable_80219F34@ha
    slwi r3, r4, 2
    addi r5, r5, jumptable_80219F34@l
    lwzx r3, r5, r3
    mtctr r3
    bctr
    lis r3, 0xcc01
    stb r0, -0x8000(r3)
    b lbl_801B8FA8
    lwz r3, 0x4(r6)
    cmpwi r3, 0x3
    bne lbl_801B8D90
    lbzx r3, r27, r23
    rlwimi r3, r0, 8, 8, 23
    addi r23, r23, 0x1
    clrlwi r0, r3, 16
lbl_801B8D90:
    clrlwi r0, r0, 16
    lis r3, 0xcc01
    mulli r0, r0, 0xc
    add r4, r30, r0
    lfs f2, 0x8(r4)
    lfs f1, 0x4(r4)
    lfs f0, 0x0(r4)
    stfs f0, -0x8000(r3)
    stfs f1, -0x8000(r3)
    stfs f2, -0x8000(r3)
    b lbl_801B8FA8
    lwz r3, 0x4(r6)
    cmpwi r3, 0x3
    bne lbl_801B8DD8
    lbzx r3, r27, r23
    rlwimi r3, r0, 8, 8, 23
    addi r23, r23, 0x1
    clrlwi r0, r3, 16
lbl_801B8DD8:
    clrlwi r0, r0, 16
    lis r3, 0xcc01
    mulli r0, r0, 0xc
    add r4, r31, r0
    lfs f2, 0x8(r4)
    lfs f1, 0x4(r4)
    lfs f0, 0x0(r4)
    stfs f0, -0x8000(r3)
    stfs f1, -0x8000(r3)
    stfs f2, -0x8000(r3)
    b lbl_801B8FA8
    lwz r3, 0x4(r6)
    cmpwi r3, 0x3
    bne lbl_801B8E20
    lbzx r3, r27, r23
    rlwimi r3, r0, 8, 8, 23
    addi r23, r23, 0x1
    clrlwi r0, r3, 16
lbl_801B8E20:
    mulli r0, r0, 0x3
    lis r3, 0xcc01
    clrlwi r0, r0, 16
    mulli r0, r0, 0xc
    add r4, r31, r0
    lfs f2, 0x8(r4)
    lfs f1, 0x4(r4)
    lfs f0, 0x0(r4)
    stfs f0, -0x8000(r3)
    stfs f1, -0x8000(r3)
    stfs f2, -0x8000(r3)
    lfs f2, 0x14(r4)
    lfs f1, 0x10(r4)
    lfs f0, 0xc(r4)
    stfs f0, -0x8000(r3)
    stfs f1, -0x8000(r3)
    stfs f2, -0x8000(r3)
    lfs f2, 0x20(r4)
    lfs f1, 0x1c(r4)
    lfs f0, 0x18(r4)
    stfs f0, -0x8000(r3)
    stfs f1, -0x8000(r3)
    stfs f2, -0x8000(r3)
    b lbl_801B8FA8
    lwz r3, 0x4(r6)
    cmpwi r3, 0x3
    bne lbl_801B8EA4
    lbzx r4, r27, r23
    lis r3, 0xcc01
    rlwimi r4, r0, 8, 8, 23
    addi r23, r23, 0x1
    sth r4, -0x8000(r3)
    b lbl_801B8FA8
lbl_801B8EA4:
    lis r3, 0xcc01
    stb r0, -0x8000(r3)
    b lbl_801B8FA8
    lwz r3, 0x4(r6)
    cmpwi r3, 0x3
    bne lbl_801B8ED4
    lbzx r4, r27, r23
    lis r3, 0xcc01
    rlwimi r4, r0, 8, 8, 23
    addi r23, r23, 0x1
    sth r4, -0x8000(r3)
    b lbl_801B8FA8
lbl_801B8ED4:
    cmpwi r3, 0x2
    bne lbl_801B8EE8
    lis r3, 0xcc01
    stb r0, -0x8000(r3)
    b lbl_801B8FA8
lbl_801B8EE8:
    lwz r3, 0xc(r6)
    cmpwi r3, 0x3
    beq lbl_801B8F20
    bge lbl_801B8F10
    cmpwi r3, 0x1
    beq lbl_801B8F38
    bge lbl_801B8F5C
    cmpwi r3, 0x0
    bge lbl_801B8F20
    b lbl_801B8FA8
lbl_801B8F10:
    cmpwi r3, 0x5
    beq lbl_801B8F5C
    bge lbl_801B8FA8
    b lbl_801B8F38
lbl_801B8F20:
    lbzx r4, r27, r23
    lis r3, 0xcc01
    rlwimi r4, r0, 8, 8, 23
    addi r23, r23, 0x1
    sth r4, -0x8000(r3)
    b lbl_801B8FA8
lbl_801B8F38:
    add r4, r27, r23
    lis r3, 0xcc01
    lbz r5, 0x1(r4)
    addi r23, r23, 0x2
    lbz r4, 0x0(r4)
    stb r0, -0x8000(r3)
    stb r4, -0x8000(r3)
    stb r5, -0x8000(r3)
    b lbl_801B8FA8
lbl_801B8F5C:
    add r4, r27, r23
    lis r3, 0xcc01
    lbz r6, 0x2(r4)
    addi r23, r23, 0x3
    lbz r5, 0x1(r4)
    lbz r4, 0x0(r4)
    stb r0, -0x8000(r3)
    stb r4, -0x8000(r3)
    stb r5, -0x8000(r3)
    stb r6, -0x8000(r3)
    b lbl_801B8FA8
lbl_801B8F88:
    lwz r0, 0x4(r6)
    cmpwi r0, 0x3
    bne lbl_801B8F98
    addi r23, r23, 0x1
lbl_801B8F98:
    lis r3, lbl_80219F08@ha
    addi r3, r3, lbl_80219F08@l
    crclr 6
    bl OSReport
lbl_801B8FA8:
    addi r28, r28, 0x18
    b lbl_801B8D2C
lbl_801B8FB0:
    addi r22, r22, 0x1
lbl_801B8FB4:
    cmpw r22, r24
    blt lbl_801B8D28
    add r25, r25, r23
    add r27, r27, r23
lbl_801B8FC4:
    addi r0, r25, 0x3
    cmpw r0, r26
    blt lbl_801B8CF8
lbl_801B8FD0:
    addi r11, r1, 0x30
    bl _restgpr_22
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void drawShapeAnim() {
    nofralloc
    stwu r1, -0x110(r1)
    mflr r0
    stw r0, 0x114(r1)
    stfd f31, 0x100(r1)
    psq_st f31, 0x108(r1), 0, 0
    stfd f30, 0xf0(r1)
    psq_st f30, 0xf8(r1), 0, 0
    addi r11, r1, 0xf0
    bl _savegpr_24
    lwz r0, lbl_80277984(r13)
    mr r27, r3
    lis r3, lbl_80219D58@ha
    lwz r28, 0x14(r27)
    cmplwi r0, 0x0
    addi r26, r3, lbl_80219D58@l
    bne lbl_801B903C
    li r0, 0x7d0
    li r3, 0x5dc0
    stw r0, lbl_80277984(r13)
    bl HSD_Alloc
    stw r3, lbl_8027797C(r13)
lbl_801B903C:
    lwz r3, lbl_80277984(r13)
    lwz r0, 0x4(r28)
    cmplw r3, r0
    bge lbl_801B905C
    addi r5, r26, 0x244
    la r3, lbl_80276CE8(r13)
    li r4, 0x56b
    bl __assert
lbl_801B905C:
    lwz r0, 0x14(r28)
    cmplwi r0, 0x0
    beq lbl_801B9088
    lwz r0, lbl_80277988(r13)
    cmplwi r0, 0x0
    bne lbl_801B9088
    li r0, 0x7d0
    li r3, 0x5dc0
    stw r0, lbl_80277988(r13)
    bl HSD_Alloc
    stw r3, lbl_80277980(r13)
lbl_801B9088:
    lwz r3, 0x14(r28)
    cmplwi r3, 0x0
    beq lbl_801B90F0
    lwz r0, 0x0(r3)
    cmpwi r0, 0xa
    bne lbl_801B90C8
    lwz r3, lbl_80277988(r13)
    lwz r0, 0x10(r28)
    cmplw r3, r0
    bge lbl_801B90C0
    addi r5, r26, 0x278
    la r3, lbl_80276CE8(r13)
    li r4, 0x574
    bl __assert
lbl_801B90C0:
    li r29, 0x0
    b lbl_801B90F0
lbl_801B90C8:
    lwz r0, 0x10(r28)
    lwz r3, lbl_80277988(r13)
    mulli r0, r0, 0x3
    cmplw r3, r0
    bge lbl_801B90EC
    addi r5, r26, 0x2ac
    la r3, lbl_80276CE8(r13)
    li r4, 0x577
    bl __assert
lbl_801B90EC:
    li r29, 0x1
lbl_801B90F0:
    lhz r0, 0x0(r28)
    clrlwi. r0, r0, 31
    beq lbl_801B93E8
    lfs f3, 0x1c(r28)
    li r5, 0x0
    lhz r3, 0x2(r28)
    srwi r4, r5, 31
    fctiwz f0, f3
    subi r30, r3, 0x1
    stfd f0, 0xc0(r1)
    lwz r6, 0xc4(r1)
    subfc r0, r5, r6
    srwi r3, r6, 31
    subfe r0, r3, r4
    andc r0, r6, r0
    cmpw r0, r30
    bge lbl_801B9140
    subfc r0, r5, r6
    subfe r0, r3, r4
    andc r30, r6, r0
lbl_801B9140:
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0xcc(r1)
    lfd f1, lbl_8027C008(r2)
    stw r0, 0xc8(r1)
    lfd f2, lbl_8027C010(r2)
    lfd f0, 0xc8(r1)
    fsubs f0, f0, f1
    fsubs f0, f3, f0
    fcmpo cr0, f2, f0
    ble lbl_801B9170
    b lbl_801B9174
lbl_801B9170:
    fmr f2, f0
lbl_801B9174:
    lfd f31, lbl_8027C018(r2)
    fcmpo cr0, f2, f31
    bge lbl_801B9194
    lfd f31, lbl_8027C010(r2)
    fcmpo cr0, f31, f0
    ble lbl_801B9190
    b lbl_801B9194
lbl_801B9190:
    fmr f31, f0
lbl_801B9194:
    frsp f31, f31
    addi r26, r30, 0x1
    li r25, 0x0
    li r31, 0x0
    b lbl_801B9238
lbl_801B91A8:
    mr r3, r28
    mr r4, r30
    mr r5, r25
    addi r6, r1, 0x44
    bl get_shape_vertex_xyz
    lhz r3, 0x2(r28)
    subi r4, r3, 0x1
    cmpw r26, r4
    bge lbl_801B91D0
    mr r4, r26
lbl_801B91D0:
    mr r3, r28
    mr r5, r25
    addi r6, r1, 0x38
    bl get_shape_vertex_xyz
    lfs f1, 0x44(r1)
    addi r3, r31, 0x4
    lfs f0, 0x38(r1)
    addi r0, r31, 0x8
    lwz r4, lbl_8027797C(r13)
    addi r25, r25, 0x1
    fsubs f0, f0, f1
    fmadds f0, f31, f0, f1
    stfsx f0, r4, r31
    addi r31, r31, 0xc
    lfs f1, 0x48(r1)
    lfs f0, 0x3c(r1)
    lwz r4, lbl_8027797C(r13)
    fsubs f0, f0, f1
    fmadds f0, f31, f0, f1
    stfsx f0, r4, r3
    lfs f1, 0x4c(r1)
    lfs f0, 0x40(r1)
    lwz r3, lbl_8027797C(r13)
    fsubs f0, f0, f1
    fmadds f0, f31, f0, f1
    stfsx f0, r3, r0
lbl_801B9238:
    lwz r0, 0x4(r28)
    cmpw r25, r0
    blt lbl_801B91A8
    lwz r0, 0x10(r28)
    cmpwi r0, 0x0
    beq lbl_801B96EC
    cmpwi r29, 0x0
    beq lbl_801B9338
    li r29, 0x0
    addi r31, r30, 0x1
    mr r26, r29
    b lbl_801B9328
lbl_801B9268:
    mr r3, r28
    mr r4, r30
    mr r5, r29
    addi r6, r1, 0x98
    bl get_shape_nbt_xyz
    lhz r3, 0x2(r28)
    subi r4, r3, 0x1
    cmpw r31, r4
    bge lbl_801B9290
    mr r4, r31
lbl_801B9290:
    mr r3, r28
    mr r5, r29
    addi r6, r1, 0x74
    bl get_shape_nbt_xyz
    li r0, 0x3
    addi r4, r1, 0x98
    addi r5, r1, 0x74
    li r6, 0x0
    mtctr r0
lbl_801B92B4:
    lfs f1, 0x0(r4)
    lfs f0, 0x0(r5)
    lwz r0, lbl_80277980(r13)
    fsubs f0, f0, f1
    add r0, r0, r6
    fmadds f0, f31, f0, f1
    stfsx f0, r26, r0
    lfs f1, 0x4(r4)
    lfs f0, 0x4(r5)
    lwz r0, lbl_80277980(r13)
    fsubs f0, f0, f1
    add r3, r0, r6
    addi r0, r3, 0x4
    fmadds f0, f31, f0, f1
    stfsx f0, r26, r0
    lfs f1, 0x8(r4)
    addi r4, r4, 0xc
    lfs f0, 0x8(r5)
    addi r5, r5, 0xc
    lwz r0, lbl_80277980(r13)
    fsubs f0, f0, f1
    add r3, r0, r6
    addi r6, r6, 0xc
    addi r0, r3, 0x8
    fmadds f0, f31, f0, f1
    stfsx f0, r26, r0
    bdnz lbl_801B92B4
    addi r26, r26, 0x24
    addi r29, r29, 0x1
lbl_801B9328:
    lwz r0, 0x10(r28)
    cmpw r29, r0
    blt lbl_801B9268
    b lbl_801B96EC
lbl_801B9338:
    li r25, 0x0
    addi r26, r30, 0x1
    mr r29, r25
    b lbl_801B93D8
lbl_801B9348:
    mr r3, r28
    mr r4, r30
    mr r5, r25
    addi r6, r1, 0x2c
    bl get_shape_normal_xyz
    lhz r3, 0x2(r28)
    subi r4, r3, 0x1
    cmpw r26, r4
    bge lbl_801B9370
    mr r4, r26
lbl_801B9370:
    mr r3, r28
    mr r5, r25
    addi r6, r1, 0x20
    bl get_shape_normal_xyz
    lfs f1, 0x2c(r1)
    addi r3, r29, 0x4
    lfs f0, 0x20(r1)
    addi r0, r29, 0x8
    lwz r4, lbl_80277980(r13)
    addi r25, r25, 0x1
    fsubs f0, f0, f1
    fmadds f0, f31, f0, f1
    stfsx f0, r4, r29
    addi r29, r29, 0xc
    lfs f1, 0x30(r1)
    lfs f0, 0x24(r1)
    lwz r4, lbl_80277980(r13)
    fsubs f0, f0, f1
    fmadds f0, f31, f0, f1
    stfsx f0, r4, r3
    lfs f1, 0x34(r1)
    lfs f0, 0x28(r1)
    lwz r3, lbl_80277980(r13)
    fsubs f0, f0, f1
    fmadds f0, f31, f0, f1
    stfsx f0, r3, r0
lbl_801B93D8:
    lwz r0, 0x10(r28)
    cmpw r25, r0
    blt lbl_801B9348
    b lbl_801B96EC
lbl_801B93E8:
    li r25, 0x0
    lwz r30, 0x1c(r28)
    lfd f31, lbl_8027C010(r2)
    mr r31, r25
    b lbl_801B94A8
lbl_801B93FC:
    lwz r0, lbl_8027797C(r13)
    mr r3, r28
    mr r5, r25
    li r4, 0x0
    add r6, r0, r31
    bl get_shape_vertex_xyz
    mr r26, r30
    li r24, 0x0
    b lbl_801B9494
lbl_801B9420:
    lfs f0, 0x0(r26)
    fcmpo cr0, f31, f0
    ble lbl_801B9430
    fmr f0, f31
lbl_801B9430:
    frsp f30, f0
    mr r3, r28
    mr r5, r25
    addi r4, r24, 0x1
    addi r6, r1, 0x14
    bl get_shape_vertex_xyz
    lwz r0, lbl_8027797C(r13)
    addi r26, r26, 0x4
    lfs f1, 0x14(r1)
    addi r24, r24, 0x1
    lfsx f0, r31, r0
    fmadds f0, f1, f30, f0
    stfsx f0, r31, r0
    lwz r3, lbl_8027797C(r13)
    lfs f1, 0x18(r1)
    addi r0, r3, 0x4
    lfsx f0, r31, r0
    fmadds f0, f1, f30, f0
    stfsx f0, r31, r0
    lwz r3, lbl_8027797C(r13)
    lfs f1, 0x1c(r1)
    addi r0, r3, 0x8
    lfsx f0, r31, r0
    fmadds f0, f1, f30, f0
    stfsx f0, r31, r0
lbl_801B9494:
    lhz r0, 0x2(r28)
    cmpw r24, r0
    blt lbl_801B9420
    addi r31, r31, 0xc
    addi r25, r25, 0x1
lbl_801B94A8:
    lwz r0, 0x4(r28)
    cmpw r25, r0
    blt lbl_801B93FC
    lwz r0, 0x10(r28)
    cmpwi r0, 0x0
    beq lbl_801B96EC
    cmpwi r29, 0x0
    beq lbl_801B9624
    lfd f31, lbl_8027C010(r2)
    li r31, 0x0
    li r29, 0x0
    b lbl_801B9614
lbl_801B94D8:
    lwz r0, lbl_80277980(r13)
    mr r3, r28
    mr r5, r31
    li r4, 0x0
    add r6, r0, r29
    bl get_shape_nbt_xyz
    mr r26, r30
    li r25, 0x0
    b lbl_801B9600
lbl_801B94FC:
    lfs f0, 0x0(r26)
    fcmpo cr0, f31, f0
    ble lbl_801B950C
    fmr f0, f31
lbl_801B950C:
    frsp f30, f0
    mr r3, r28
    mr r5, r31
    addi r4, r25, 0x1
    addi r6, r1, 0x50
    bl get_shape_nbt_xyz
    lwz r3, lbl_80277980(r13)
    addi r26, r26, 0x4
    lfs f1, 0x50(r1)
    addi r25, r25, 0x1
    lfsx f0, r29, r3
    fmadds f0, f30, f1, f0
    stfsx f0, r29, r3
    lwz r3, lbl_80277980(r13)
    lfs f1, 0x54(r1)
    addi r0, r3, 0x4
    lfsx f0, r29, r0
    fmadds f0, f30, f1, f0
    stfsx f0, r29, r0
    lwz r3, lbl_80277980(r13)
    lfs f1, 0x58(r1)
    addi r0, r3, 0x8
    lfsx f0, r29, r0
    fmadds f0, f30, f1, f0
    stfsx f0, r29, r0
    lwz r3, lbl_80277980(r13)
    lfs f1, 0x5c(r1)
    addi r0, r3, 0xc
    lfsx f0, r29, r0
    fmadds f0, f30, f1, f0
    stfsx f0, r29, r0
    lwz r3, lbl_80277980(r13)
    lfs f1, 0x60(r1)
    addi r0, r3, 0x10
    lfsx f0, r29, r0
    fmadds f0, f30, f1, f0
    stfsx f0, r29, r0
    lwz r3, lbl_80277980(r13)
    lfs f1, 0x64(r1)
    addi r0, r3, 0x14
    lfsx f0, r29, r0
    fmadds f0, f30, f1, f0
    stfsx f0, r29, r0
    lwz r3, lbl_80277980(r13)
    lfs f1, 0x68(r1)
    addi r0, r3, 0x18
    lfsx f0, r29, r0
    fmadds f0, f30, f1, f0
    stfsx f0, r29, r0
    lwz r3, lbl_80277980(r13)
    lfs f1, 0x6c(r1)
    addi r0, r3, 0x1c
    lfsx f0, r29, r0
    fmadds f0, f30, f1, f0
    stfsx f0, r29, r0
    lwz r3, lbl_80277980(r13)
    lfs f1, 0x70(r1)
    addi r0, r3, 0x20
    lfsx f0, r29, r0
    fmadds f0, f30, f1, f0
    stfsx f0, r29, r0
lbl_801B9600:
    lhz r0, 0x2(r28)
    cmpw r25, r0
    blt lbl_801B94FC
    addi r29, r29, 0x24
    addi r31, r31, 0x1
lbl_801B9614:
    lwz r0, 0x10(r28)
    cmpw r31, r0
    blt lbl_801B94D8
    b lbl_801B96EC
lbl_801B9624:
    li r31, 0x0
    lfd f31, lbl_8027C010(r2)
    mr r29, r31
    b lbl_801B96E0
lbl_801B9634:
    lwz r0, lbl_80277980(r13)
    mr r3, r28
    mr r5, r31
    li r4, 0x0
    add r6, r0, r29
    bl get_shape_normal_xyz
    mr r26, r30
    li r25, 0x0
    b lbl_801B96CC
lbl_801B9658:
    lfs f0, 0x0(r26)
    fcmpo cr0, f31, f0
    ble lbl_801B9668
    fmr f0, f31
lbl_801B9668:
    frsp f30, f0
    mr r3, r28
    mr r5, r31
    addi r4, r25, 0x1
    addi r6, r1, 0x8
    bl get_shape_normal_xyz
    lwz r0, lbl_80277980(r13)
    addi r26, r26, 0x4
    lfs f1, 0x8(r1)
    addi r25, r25, 0x1
    lfsx f0, r29, r0
    fmadds f0, f1, f30, f0
    stfsx f0, r29, r0
    lwz r3, lbl_80277980(r13)
    lfs f1, 0xc(r1)
    addi r0, r3, 0x4
    lfsx f0, r29, r0
    fmadds f0, f1, f30, f0
    stfsx f0, r29, r0
    lwz r3, lbl_80277980(r13)
    lfs f1, 0x10(r1)
    addi r0, r3, 0x8
    lfsx f0, r29, r0
    fmadds f0, f1, f30, f0
    stfsx f0, r29, r0
lbl_801B96CC:
    lhz r0, 0x2(r28)
    cmpw r25, r0
    blt lbl_801B9658
    addi r29, r29, 0xc
    addi r31, r31, 0x1
lbl_801B96E0:
    lwz r0, 0x10(r28)
    cmpw r31, r0
    blt lbl_801B9634
lbl_801B96EC:
    lwz r4, lbl_8027797C(r13)
    mr r3, r27
    lwz r5, lbl_80277980(r13)
    bl interpretShapeAnimDisplayList
    psq_l f31, 0x108(r1), 0, 0
    lfd f31, 0x100(r1)
    psq_l f30, 0xf8(r1), 0, 0
    addi r11, r1, 0xf0
    lfd f30, 0xf0(r1)
    bl _restgpr_24
    lwz r0, 0x114(r1)
    mtlr r0
    addi r1, r1, 0x110
    blr
}

asm void HSD_PObjClearMtxMark() {
    nofralloc
    lis r5, lbl_8024B158@ha
    stwu r3, lbl_8024B158@l(r5)
    stw r4, 0x4(r5)
    stw r3, 0x8(r5)
    stw r4, 0xc(r5)
    blr
}

asm void SetupRigidModelMtx() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    addi r11, r1, 0xb0
    bl _savegpr_26
    mr r27, r3
    mr r28, r4
    mr r29, r5
    li r30, 0x0
    bl HSD_JObjGetCurrent
    lis r4, lbl_8024B158@ha
    mr r31, r3
    addi r3, r4, lbl_8024B158@l
    lwz r0, 0x0(r3)
    lwz r3, 0x4(r3)
    cmplw r0, r31
    beq lbl_801B978C
    cmplwi r3, 0x1
    beq lbl_801B978C
    ori r30, r30, 0x1
lbl_801B978C:
    lis r3, lbl_8024B158@ha
    lwz r0, 0x14(r27)
    addi r4, r3, lbl_8024B158@l
    lwz r3, 0x8(r4)
    lwz r4, 0xc(r4)
    cmplw r3, r0
    beq lbl_801B97B4
    cmplwi r4, 0x1
    beq lbl_801B97B4
    ori r30, r30, 0x2
lbl_801B97B4:
    cmpwi r30, 0x0
    beq lbl_801B99A4
    lwz r0, 0x14(r31)
    li r26, 0x0
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_801B97D0
    ori r26, r26, 0x1
lbl_801B97D0:
    li r3, 0x0
    li r4, 0x1
    bl _HSD_TObjGetCurrentByType
    cmplwi r3, 0x0
    beq lbl_801B97E8
    ori r26, r26, 0x3
lbl_801B97E8:
    li r3, 0x0
    li r4, 0x2
    bl _HSD_TObjGetCurrentByType
    cmplwi r3, 0x0
    beq lbl_801B9800
    ori r26, r26, 0x5
lbl_801B9800:
    or r30, r30, r26
    ori r0, r30, 0x1
    cmpwi r0, 0x0
    beq lbl_801B98A8
    li r3, 0x0
    bl GXSetCurrentMtx
    mr r3, r29
    li r4, 0x0
    bl GXLoadPosMtxImm
    lis r3, lbl_8021AC10@ha
    clrlwi. r0, r30, 31
    addi r26, r3, lbl_8021AC10@l
    lwz r3, 0xc(r26)
    addi r0, r3, 0x1
    stw r0, 0xc(r26)
    beq lbl_801B98A8
    mr r3, r29
    addi r4, r1, 0x68
    bl PSMTXInvXpose
    cmplwi r3, 0x0
    bne lbl_801B9860
    mr r3, r29
    addi r4, r1, 0x68
    bl PSMTXCopy
lbl_801B9860:
    lwz r0, 0x14(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_801B9884
    addi r3, r1, 0x68
    li r4, 0x0
    bl GXLoadNrmMtxImm
    lwz r3, 0xc(r26)
    addi r0, r3, 0x1
    stw r0, 0xc(r26)
lbl_801B9884:
    rlwinm. r0, r30, 0, 29, 30
    beq lbl_801B98A8
    addi r3, r1, 0x68
    li r4, 0x1e
    li r5, 0x0
    bl GXLoadTexMtxImm
    lwz r3, 0xc(r26)
    addi r0, r3, 0x1
    stw r0, 0xc(r26)
lbl_801B98A8:
    ori r0, r30, 0x2
    cmpwi r0, 0x0
    beq lbl_801B99A4
    lwz r26, 0x14(r27)
    cmplwi r26, 0x0
    beq lbl_801B9900
    bne lbl_801B98D4
    la r3, lbl_80276CF8(r13)
    li r4, 0x25d
    la r5, lbl_80276D00(r13)
    bl __assert
lbl_801B98D4:
    lwz r4, 0x14(r26)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801B98F0
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801B98F0
    li r3, 0x1
lbl_801B98F0:
    cmpwi r3, 0x0
    beq lbl_801B9900
    mr r3, r26
    bl HSD_JObjSetupMatrixSub
lbl_801B9900:
    lwz r4, 0x14(r27)
    mr r3, r28
    addi r5, r1, 0x8
    addi r4, r4, 0x44
    bl PSMTXConcat
    addi r3, r1, 0x8
    li r4, 0x3
    bl GXLoadPosMtxImm
    lis r3, lbl_8021AC10@ha
    clrlwi. r0, r30, 31
    addi r27, r3, lbl_8021AC10@l
    lwz r3, 0xc(r27)
    addi r0, r3, 0x1
    stw r0, 0xc(r27)
    beq lbl_801B99A4
    addi r3, r1, 0x8
    addi r4, r1, 0x38
    bl PSMTXInvXpose
    cmplwi r3, 0x0
    bne lbl_801B995C
    addi r3, r1, 0x8
    addi r4, r1, 0x38
    bl PSMTXCopy
lbl_801B995C:
    lwz r0, 0x14(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_801B9980
    addi r3, r1, 0x38
    li r4, 0x3
    bl GXLoadNrmMtxImm
    lwz r3, 0xc(r27)
    addi r0, r3, 0x1
    stw r0, 0xc(r27)
lbl_801B9980:
    rlwinm. r0, r30, 0, 29, 30
    beq lbl_801B99A4
    addi r3, r1, 0x38
    li r4, 0x21
    li r5, 0x0
    bl GXLoadTexMtxImm
    lwz r3, 0xc(r27)
    addi r0, r3, 0x1
    stw r0, 0xc(r27)
lbl_801B99A4:
    addi r11, r1, 0xb0
    bl _restgpr_26
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void SetupSharedVtxModelMtx() {
    nofralloc
    stwu r1, -0xe0(r1)
    mflr r0
    stw r0, 0xe4(r1)
    stfd f31, 0xd0(r1)
    psq_st f31, 0xd8(r1), 0, 0
    addi r11, r1, 0xd0
    bl _savegpr_19
    lis r5, lbl_80219D58@ha
    mr r20, r3
    mr r31, r4
    addi r29, r5, lbl_80219D58@l
    bl HSD_JObjGetCurrent
    li r19, 0x0
    lis r4, lbl_8024B158@ha
    stwu r19, lbl_8024B158@l(r4)
    li r0, 0x2
    mr r25, r3
    stw r0, 0x4(r4)
    stw r19, 0x8(r4)
    stw r0, 0xc(r4)
    lwz r0, 0x14(r3)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_801B9A1C
    ori r19, r19, 0x1
lbl_801B9A1C:
    li r3, 0x0
    li r4, 0x1
    bl _HSD_TObjGetCurrentByType
    cmplwi r3, 0x0
    beq lbl_801B9A34
    ori r19, r19, 0x3
lbl_801B9A34:
    li r3, 0x0
    li r4, 0x2
    bl _HSD_TObjGetCurrentByType
    cmplwi r3, 0x0
    beq lbl_801B9A4C
    ori r19, r19, 0x5
lbl_801B9A4C:
    mr r3, r25
    addi r4, r1, 0x68
    bl _HSD_mkEnvelopeModelNodeMtx
    lis r4, lbl_8021AC10@ha
    lwz r24, 0x14(r20)
    lfs f31, lbl_8027C020(r2)
    mr r23, r3
    addi r30, r4, lbl_8021AC10@l
    clrlwi r28, r19, 31
    rlwinm r27, r19, 0, 29, 30
    li r26, 0x0
    b lbl_801B9D0C
lbl_801B9A7C:
    lwz r22, 0x4(r24)
    mr r3, r26
    bl HSD_Index2PosNrmMtx
    cmplwi r22, 0x0
    mr r21, r3
    li r20, 0x0
    bne lbl_801B9AA8
    addi r5, r29, 0x4c
    la r3, lbl_80276CE8(r13)
    li r4, 0x719
    bl __assert
lbl_801B9AA8:
    lfs f0, 0x8(r22)
    fcmpo cr0, f0, f31
    cror eq, gt, eq
    bne lbl_801B9B34
    lwz r19, 0x4(r22)
    cmplwi r19, 0x0
    beq lbl_801B9B04
    bne lbl_801B9AD8
    la r3, lbl_80276CF8(r13)
    li r4, 0x25d
    la r5, lbl_80276D00(r13)
    bl __assert
lbl_801B9AD8:
    lwz r4, 0x14(r19)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801B9AF4
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801B9AF4
    li r3, 0x1
lbl_801B9AF4:
    cmpwi r3, 0x0
    beq lbl_801B9B04
    mr r3, r19
    bl HSD_JObjSetupMatrixSub
lbl_801B9B04:
    cmplwi r23, 0x0
    beq lbl_801B9B28
    lwz r3, 0x4(r22)
    addi r5, r1, 0x38
    lwz r4, 0x78(r3)
    addi r3, r3, 0x44
    bl PSMTXConcat
    addi r19, r1, 0x38
    b lbl_801B9C40
lbl_801B9B28:
    lwz r3, 0x4(r22)
    addi r19, r3, 0x44
    b lbl_801B9C40
lbl_801B9B34:
    lfs f0, lbl_8027BFF8(r2)
    stfs f0, 0x64(r1)
    stfs f0, 0x60(r1)
    stfs f0, 0x5c(r1)
    stfs f0, 0x58(r1)
    stfs f0, 0x54(r1)
    stfs f0, 0x50(r1)
    stfs f0, 0x4c(r1)
    stfs f0, 0x48(r1)
    stfs f0, 0x44(r1)
    stfs f0, 0x40(r1)
    stfs f0, 0x3c(r1)
    stfs f0, 0x38(r1)
    b lbl_801B9C34
lbl_801B9B6C:
    lwz r0, 0x4(r22)
    cmplwi r0, 0x0
    bne lbl_801B9B88
    addi r5, r29, 0x2e4
    la r3, lbl_80276CE8(r13)
    li r4, 0x72d
    bl __assert
lbl_801B9B88:
    lwz r19, 0x4(r22)
    cmplwi r19, 0x0
    beq lbl_801B9BD4
    bne lbl_801B9BA8
    la r3, lbl_80276CF8(r13)
    li r4, 0x25d
    la r5, lbl_80276D00(r13)
    bl __assert
lbl_801B9BA8:
    lwz r4, 0x14(r19)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_801B9BC4
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_801B9BC4
    li r3, 0x1
lbl_801B9BC4:
    cmpwi r3, 0x0
    beq lbl_801B9BD4
    mr r3, r19
    bl HSD_JObjSetupMatrixSub
lbl_801B9BD4:
    addic. r0, r19, 0x44
    bne lbl_801B9BEC
    la r3, lbl_80276CE8(r13)
    li r4, 0x730
    la r5, lbl_80276D08(r13)
    bl __assert
lbl_801B9BEC:
    lwz r0, 0x78(r19)
    cmplwi r0, 0x0
    bne lbl_801B9C08
    addi r5, r29, 0x2f4
    la r3, lbl_80276CE8(r13)
    li r4, 0x731
    bl __assert
lbl_801B9C08:
    lwz r4, 0x78(r19)
    addi r3, r19, 0x44
    addi r5, r1, 0x8
    bl PSMTXConcat
    addi r4, r1, 0x38
    lfs f1, 0x8(r22)
    mr r5, r4
    addi r3, r1, 0x8
    bl HSD_MtxScaledAdd
    lwz r22, 0x0(r22)
    addi r20, r20, 0x1
lbl_801B9C34:
    cmplwi r22, 0x0
    bne lbl_801B9B6C
    addi r19, r1, 0x38
lbl_801B9C40:
    mr r3, r20
    bl HSD_PerfCountEnvelopeBlending
    cmplwi r23, 0x0
    beq lbl_801B9C60
    mr r3, r19
    mr r4, r23
    addi r5, r1, 0x38
    bl PSMTXConcat
lbl_801B9C60:
    mr r3, r31
    mr r4, r19
    addi r5, r1, 0x8
    bl PSMTXConcat
    mr r19, r21
    mr r4, r21
    addi r3, r1, 0x8
    bl GXLoadPosMtxImm
    lwz r3, 0xc(r30)
    cmpwi r28, 0x0
    addi r0, r3, 0x1
    stw r0, 0xc(r30)
    beq lbl_801B9D04
    addi r3, r1, 0x8
    addi r4, r1, 0x38
    bl PSMTXInvXpose
    cmplwi r3, 0x0
    bne lbl_801B9CB4
    addi r3, r1, 0x8
    addi r4, r1, 0x38
    bl PSMTXCopy
lbl_801B9CB4:
    lwz r0, 0x14(r25)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_801B9CD8
    mr r4, r19
    addi r3, r1, 0x38
    bl GXLoadNrmMtxImm
    lwz r3, 0xc(r30)
    addi r0, r3, 0x1
    stw r0, 0xc(r30)
lbl_801B9CD8:
    cmpwi r27, 0x0
    beq lbl_801B9D04
    mr r3, r26
    bl HSD_Index2TexMtx
    mr r4, r3
    addi r3, r1, 0x38
    li r5, 0x0
    bl GXLoadTexMtxImm
    lwz r3, 0xc(r30)
    addi r0, r3, 0x1
    stw r0, 0xc(r30)
lbl_801B9D04:
    lwz r24, 0x0(r24)
    addi r26, r26, 0x1
lbl_801B9D0C:
    cmpwi r26, 0xa
    bge lbl_801B9D1C
    cmplwi r24, 0x0
    bne lbl_801B9A7C
lbl_801B9D1C:
    psq_l f31, 0xd8(r1), 0, 0
    addi r11, r1, 0xd0
    lfd f31, 0xd0(r1)
    bl _restgpr_19
    lwz r0, 0xe4(r1)
    mtlr r0
    addi r1, r1, 0xe0
    blr
}

asm void SetupEnvelopeModelMtx() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stw r31, 0x7c(r1)
    mr r31, r5
    stw r30, 0x78(r1)
    stw r29, 0x74(r1)
    stw r28, 0x70(r1)
    lhz r0, 0xc(r3)
    rlwinm r0, r0, 0, 18, 19
    cmpwi r0, 0x1000
    beq lbl_801B9EA4
    bge lbl_801B9D7C
    cmpwi r0, 0x0
    beq lbl_801B9D88
    b lbl_801B9FB0
lbl_801B9D7C:
    cmpwi r0, 0x2000
    beq lbl_801B9FAC
    b lbl_801B9FB0
lbl_801B9D88:
    lwz r0, 0x14(r3)
    cmplwi r0, 0x0
    bne lbl_801B9E9C
    bl HSD_JObjGetCurrent
    lis r4, lbl_8024B158@ha
    mr r30, r3
    addi r3, r4, lbl_8024B158@l
    lwz r0, 0x0(r3)
    lwz r3, 0x4(r3)
    cmplw r0, r30
    bne lbl_801B9DBC
    cmplwi r3, 0x1
    beq lbl_801B9FB0
lbl_801B9DBC:
    li r3, 0x0
    bl GXSetCurrentMtx
    mr r3, r31
    li r4, 0x0
    bl GXLoadPosMtxImm
    lis r3, lbl_8021AC10@ha
    li r28, 0x0
    addi r29, r3, lbl_8021AC10@l
    lwz r3, 0xc(r29)
    addi r0, r3, 0x1
    stw r0, 0xc(r29)
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_801B9DF8
    ori r28, r28, 0x1
lbl_801B9DF8:
    li r3, 0x0
    li r4, 0x1
    bl _HSD_TObjGetCurrentByType
    cmplwi r3, 0x0
    beq lbl_801B9E10
    ori r28, r28, 0x3
lbl_801B9E10:
    li r3, 0x0
    li r4, 0x2
    bl _HSD_TObjGetCurrentByType
    cmplwi r3, 0x0
    beq lbl_801B9E28
    ori r28, r28, 0x5
lbl_801B9E28:
    clrlwi. r0, r28, 31
    beq lbl_801B9FB0
    mr r3, r31
    addi r4, r1, 0x38
    bl PSMTXInvXpose
    cmplwi r3, 0x0
    bne lbl_801B9E50
    mr r3, r31
    addi r4, r1, 0x38
    bl PSMTXCopy
lbl_801B9E50:
    lwz r0, 0x14(r30)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_801B9E74
    addi r3, r1, 0x38
    li r4, 0x0
    bl GXLoadNrmMtxImm
    lwz r3, 0xc(r29)
    addi r0, r3, 0x1
    stw r0, 0xc(r29)
lbl_801B9E74:
    rlwinm. r0, r28, 0, 29, 30
    beq lbl_801B9FB0
    addi r3, r1, 0x38
    li r4, 0x1e
    li r5, 0x0
    bl GXLoadTexMtxImm
    lwz r3, 0xc(r29)
    addi r0, r3, 0x1
    stw r0, 0xc(r29)
    b lbl_801B9FB0
lbl_801B9E9C:
    bl SetupRigidModelMtx
    b lbl_801B9FB0
lbl_801B9EA4:
    bl HSD_JObjGetCurrent
    lis r4, lbl_8024B158@ha
    mr r29, r3
    addi r3, r4, lbl_8024B158@l
    lwz r0, 0x0(r3)
    lwz r3, 0x4(r3)
    cmplw r0, r29
    bne lbl_801B9ECC
    cmplwi r3, 0x1
    beq lbl_801B9FB0
lbl_801B9ECC:
    li r3, 0x0
    bl GXSetCurrentMtx
    mr r3, r31
    li r4, 0x0
    bl GXLoadPosMtxImm
    lis r3, lbl_8021AC10@ha
    li r28, 0x0
    addi r30, r3, lbl_8021AC10@l
    lwz r3, 0xc(r30)
    addi r0, r3, 0x1
    stw r0, 0xc(r30)
    lwz r0, 0x14(r29)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_801B9F08
    ori r28, r28, 0x1
lbl_801B9F08:
    li r3, 0x0
    li r4, 0x1
    bl _HSD_TObjGetCurrentByType
    cmplwi r3, 0x0
    beq lbl_801B9F20
    ori r28, r28, 0x3
lbl_801B9F20:
    li r3, 0x0
    li r4, 0x2
    bl _HSD_TObjGetCurrentByType
    cmplwi r3, 0x0
    beq lbl_801B9F38
    ori r28, r28, 0x5
lbl_801B9F38:
    clrlwi. r0, r28, 31
    beq lbl_801B9FB0
    mr r3, r31
    addi r4, r1, 0x8
    bl PSMTXInvXpose
    cmplwi r3, 0x0
    bne lbl_801B9F60
    mr r3, r31
    addi r4, r1, 0x8
    bl PSMTXCopy
lbl_801B9F60:
    lwz r0, 0x14(r29)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_801B9F84
    addi r3, r1, 0x8
    li r4, 0x0
    bl GXLoadNrmMtxImm
    lwz r3, 0xc(r30)
    addi r0, r3, 0x1
    stw r0, 0xc(r30)
lbl_801B9F84:
    rlwinm. r0, r28, 0, 29, 30
    beq lbl_801B9FB0
    addi r3, r1, 0x8
    li r4, 0x1e
    li r5, 0x0
    bl GXLoadTexMtxImm
    lwz r3, 0xc(r30)
    addi r0, r3, 0x1
    stw r0, 0xc(r30)
    b lbl_801B9FB0
lbl_801B9FAC:
    bl SetupSharedVtxModelMtx
lbl_801B9FB0:
    lwz r0, 0x84(r1)
    lwz r31, 0x7c(r1)
    lwz r30, 0x78(r1)
    lwz r29, 0x74(r1)
    lwz r28, 0x70(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void HSD_PObjDisp() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    mr r30, r5
    stw r29, 0x14(r1)
    mr r29, r6
    stw r28, 0x10(r1)
    mr r28, r4
    lhz r4, 0xc(r3)
    rlwinm. r0, r4, 0, 20, 20
    bne lbl_801BA298
    lis r3, 0x1
    rlwinm r4, r4, 0, 16, 17
    addi r0, r3, -0x8000
    cmpw r4, r0
    beq lbl_801BA060
    bge lbl_801BA038
    cmpwi r4, 0x4000
    beq lbl_801BA054
    bge lbl_801BA070
    cmpwi r4, 0x0
    beq lbl_801BA048
    b lbl_801BA070
lbl_801BA038:
    subi r0, r3, 0x4000
    cmpw r4, r0
    beq lbl_801BA298
    b lbl_801BA070
lbl_801BA048:
    li r3, 0x0
    bl HSD_StateSetCullMode
    b lbl_801BA070
lbl_801BA054:
    li r3, 0x1
    bl HSD_StateSetCullMode
    b lbl_801BA070
lbl_801BA060:
    li r3, 0x2
    bl HSD_StateSetCullMode
    b lbl_801BA070
    b lbl_801BA298
lbl_801BA070:
    lwz r6, 0x0(r31)
    mr r3, r31
    mr r4, r28
    mr r5, r30
    lwz r12, 0x40(r6)
    mr r6, r29
    mtctr r12
    bctrl
    lhz r0, 0xc(r31)
    rlwinm r0, r0, 0, 18, 19
    cmpwi r0, 0x1000
    bne lbl_801BA1D0
    lwz r30, 0x8(r31)
    b lbl_801BA0E8
lbl_801BA0A8:
    lwz r0, 0x4(r30)
    cmpwi r0, 0x1
    beq lbl_801BA0E4
    cmpwi r3, 0x19
    beq lbl_801BA0E4
    bge lbl_801BA0D0
    cmpwi r3, 0xb
    bge lbl_801BA0D0
    cmpwi r3, 0x9
    bge lbl_801BA0E4
lbl_801BA0D0:
    lhz r0, 0x12(r30)
    lwz r3, 0x0(r30)
    lwz r4, 0x14(r30)
    clrlwi r5, r0, 24
    bl GXSetArray
lbl_801BA0E4:
    addi r30, r30, 0x18
lbl_801BA0E8:
    lwz r3, 0x0(r30)
    cmpwi r3, 0xff
    bne lbl_801BA0A8
    li r0, 0x0
    stw r0, lbl_8027798C(r13)
    bl GXClearVtxDesc
    lwz r30, 0x8(r31)
    b lbl_801BA190
lbl_801BA108:
    cmpwi r0, 0xb
    bge lbl_801BA124
    cmpwi r0, 0x9
    bge lbl_801BA130
    cmpwi r0, 0x0
    bge lbl_801BA158
    b lbl_801BA168
lbl_801BA124:
    cmpwi r0, 0x19
    beq lbl_801BA130
    b lbl_801BA168
lbl_801BA130:
    lwz r3, 0x0(r30)
    li r4, 0x1
    bl GXSetVtxDesc
    lwz r4, 0x0(r30)
    li r3, 0x0
    lwz r5, 0x8(r30)
    li r6, 0x4
    li r7, 0x0
    bl GXSetVtxAttrFmt
    b lbl_801BA18C
lbl_801BA158:
    lwz r3, 0x0(r30)
    lwz r4, 0x4(r30)
    bl GXSetVtxDesc
    b lbl_801BA18C
lbl_801BA168:
    lwz r3, 0x0(r30)
    lwz r4, 0x4(r30)
    bl GXSetVtxDesc
    lwz r4, 0x0(r30)
    li r3, 0x0
    lwz r5, 0x8(r30)
    lwz r6, 0xc(r30)
    lbz r7, 0x10(r30)
    bl GXSetVtxAttrFmt
lbl_801BA18C:
    addi r30, r30, 0x18
lbl_801BA190:
    lwz r0, 0x0(r30)
    cmpwi r0, 0xff
    bne lbl_801BA108
    li r0, 0x0
    stw r0, lbl_80277990(r13)
    lwz r0, 0x14(r31)
    cmplwi r0, 0x0
    bne lbl_801BA1C4
    lis r4, lbl_8021A05C@ha
    la r3, lbl_80276CE8(r13)
    addi r5, r4, lbl_8021A05C@l
    li r4, 0x77a
    bl __assert
lbl_801BA1C4:
    mr r3, r31
    bl drawShapeAnim
    b lbl_801BA298
lbl_801BA1D0:
    lwz r29, 0x8(r31)
    lwz r0, lbl_8027798C(r13)
    cmplw r0, r29
    beq lbl_801BA21C
    mr r30, r29
    b lbl_801BA20C
lbl_801BA1E8:
    lwz r0, 0x4(r30)
    cmpwi r0, 0x1
    beq lbl_801BA208
    lhz r0, 0x12(r30)
    lwz r3, 0x0(r30)
    lwz r4, 0x14(r30)
    clrlwi r5, r0, 24
    bl GXSetArray
lbl_801BA208:
    addi r30, r30, 0x18
lbl_801BA20C:
    lwz r0, 0x0(r30)
    cmpwi r0, 0xff
    bne lbl_801BA1E8
    stw r29, lbl_8027798C(r13)
lbl_801BA21C:
    lwz r3, lbl_80277990(r13)
    lwz r0, 0x8(r31)
    cmplw r3, r0
    beq lbl_801BA288
    bl GXClearVtxDesc
    lwz r29, 0x8(r31)
    b lbl_801BA274
lbl_801BA238:
    lwz r3, 0x0(r29)
    lwz r4, 0x4(r29)
    bl GXSetVtxDesc
    lwz r0, 0x0(r29)
    cmpwi r0, 0x9
    bge lbl_801BA258
    cmpwi r0, 0x0
    bge lbl_801BA270
lbl_801BA258:
    lwz r4, 0x0(r29)
    li r3, 0x0
    lwz r5, 0x8(r29)
    lwz r6, 0xc(r29)
    lbz r7, 0x10(r29)
    bl GXSetVtxAttrFmt
lbl_801BA270:
    addi r29, r29, 0x18
lbl_801BA274:
    lwz r0, 0x0(r29)
    cmpwi r0, 0xff
    bne lbl_801BA238
    lwz r0, 0x8(r31)
    stw r0, lbl_80277990(r13)
lbl_801BA288:
    lhz r0, 0xe(r31)
    lwz r3, 0x10(r31)
    slwi r4, r0, 5
    bl GXCallDisplayList
lbl_801BA298:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

#else
/* RKO (02/10/26 14:23) — T5.47: C del port de pobj3.c (polígonos de HSD): estado de los descriptores de vértice en
 * caché, marca de matriz, matrices de modelo (rígido, compartido por envolventes y por defecto) y HSD_PObjDisp. Las
 * llamadas GX/PSMTX son shims del port (GX sin efecto hasta F7); la lógica de caché, marcas y contadores es la del asm.
 * RKO (24/10/26 20:37) — T7.10 (R): desfasado: desde T7.8-T7.9 las funciones de GX del port (port/src/os/gx/, antes gx.c)
 * escriben su FIFO y __GXData como el SDK, y desde T7.10 esa FIFO llega a la imagen (volcado .dff y dffview). */
#include "sysdolphin/mobj.h"
#include "guest/ppcfp.h"
#include "guest/ppcint.h"

/* las matrices locales son gf32[12] (big-endian, como en la RAM de consola) y se pasan como void* a funciones que las
 * leen en big-endian: el aviso de orden de escalares no aplica */
#pragma GCC diagnostic ignored "-Wscalar-storage-order"

/* descriptor de atributo de vértice de los .dat (HSD_VtxDescList, 0x18 B; la lista termina en attr 0xFF) */
typedef struct DISC_STRUCT HSD_VtxDescList {
    s32 attr;                  /* 0x00 GXAttr */
    s32 attr_type;             /* 0x04 GXAttrType (1 = GX_DIRECT) */
    s32 comp_cnt;              /* 0x08 */
    s32 comp_type;             /* 0x0C */
    u8 frac;                   /* 0x10 */
    u8 pad11;
    u16 stride;                /* 0x12 */
    DISC_PTR(void) vertex;     /* 0x14 */
} HSD_VtxDescList;
GMEM_ASSERT_SIZE(HSD_VtxDescList, 0x18);

/* marca de la última matriz cargada (lbl_8024B158): {jobj, marca} para la posición y para la JObj del PObj */
typedef struct DISC_STRUCT HSD_PObjMtxMark {
    DISC_PTR(void) obj0;       /* 0x0 */
    u32 mark0;                 /* 0x4 */
    DISC_PTR(void) obj1;       /* 0x8 */
    u32 mark1;                 /* 0xC */
} HSD_PObjMtxMark;

extern HSD_PObjMtxMark lbl_8024B158;      /* marca de matriz */
extern u8 lbl_8021AC10[];                 /* estadísticas de render (+0xC: cargas de matriz) */
extern u8 lbl_80219D58[];                 /* hsdPObj (+0x4C, +0x2E4, +0x2F4: textos de asertos) */
extern char lbl_8021A05C[];               /* "pobj->u.shape_set" */
extern char lbl_80276CE8[7];              /* "pobj.c" */
extern char lbl_80276CF8[7];              /* "jobj.h" */
extern char lbl_80276D00[5];              /* "jobj" */
extern char lbl_80276D08[8];              /* "mtx" */
extern gu32 lbl_8027798C;                 /* última lista de arrays de vértice fijada */
extern gu32 lbl_80277990;                 /* última lista de descriptores de vértice fijada */
extern const gf32 lbl_8027BFF8;           /* 0 */
extern const gf32 lbl_8027C020;           /* 1 */

void __assert(char* file, int line, char* cond);
void GXClearVtxDesc(void);
void GXSetArray(s32 attr, void* base, u8 stride);
void GXCallDisplayList(void* list, u32 nbytes);
void GXLoadNrmMtxImm(void* mtx, u32 id);
void GXLoadTexMtxImm(void* mtx, u32 id, s32 type);
u32 PSMTXInvXpose(const void* src, void* inv);
void PSMTXCopy(const f32* src, f32* dst);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void HSD_StateSetCullMode(s32 mode);
void HSD_JObjSetupMatrixSub(HSD_JObj* jobj);
HSD_TObj* _HSD_TObjGetCurrentByType(HSD_TObj* from, u32 mapping);
u32 HSD_Index2PosNrmMtx(u32 i);
u32 HSD_Index2TexMtx(u32 idx);
void HSD_MtxScaledAdd(void* src, void* add, void* dst, f32 scale);
void* _HSD_mkEnvelopeModelNodeMtx(HSD_JObj* jobj, void* mtx);
void HSD_PerfCountEnvelopeBlending(s32 n);

void HSD_ClearVtxDesc(void);
void HSD_PObjClearMtxMark(void* obj, u32 mark);
void SetupRigidModelMtx(HSD_PObj* pobj, void* vmtx, void* mtx);
void SetupSharedVtxModelMtx(HSD_PObj* pobj, void* vmtx);
void SetupEnvelopeModelMtx(HSD_PObj* pobj, void* vmtx, void* mtx, u32 rendermode);
void HSD_PObjDisp(HSD_PObj* pobj, void* vmtx, void* mtx, u32 rendermode);

typedef void (*PObjSetupMtxFn)(HSD_PObj* pobj, void* vmtx, void* mtx, u32 rendermode);

#define MTX_LOADS() (((gu32*)(lbl_8021AC10 + 0xC))->v++)
#define JOBJ_LIGHTING 0x80u

/* RKO (02/10/26 14:34) — T5.47: lectura de un vértice / normal / NBT de una forma de la ShapeSet: índice (8 o 16 bits)
 * en la lista de la forma y valor del array (f32 tal cual con memcpy; u8/s8/u16/s16 divididos por 1 << frac, con las
 * conversiones a f32 del asm). Un tipo desconocido es pánico y deja la salida sin escribir. */
void* memcpy(void* d, const void* s, GSIZE n);
void HSD_Panic(char* file, int line, char* msg);
extern char lbl_80219E48[];               /* "shape_set->vertex_desc->comp_cnt == GX_POS_XYZ" */
extern char lbl_80219E78[];               /* "unexpected vertex type.\n" */
extern char lbl_80219E94[];               /* "shape_set->normal_desc->comp_cnt == GX_NRM_XYZ" */
extern char lbl_80219EC4[];               /* "unexpected normal type.\n" */

void get_shape_vertex_xyz(HSD_ShapeSet* ss, s32 shape_id, s32 vtx_idx, void* dst);
void get_shape_normal_xyz(HSD_ShapeSet* ss, s32 shape_id, s32 vtx_idx, void* dst);
void get_shape_nbt_xyz(HSD_ShapeSet* ss, s32 shape_id, s32 vtx_idx, void* dst);

/* índice del vértice en la lista de la forma (GX_INDEX16 = 3: dos bytes big-endian) */
static u32 shape_index(u32 list, s32 attr_type, s32 vtx_idx) {
    if (attr_type == 3) {
        u32 p = list + ((u32)vtx_idx << 1);

        return ((u32)*DP(u8, p) << 8) + *DP(u8, p + 1);
    }
    return *DP(u8, list + (u32)vtx_idx);
}

/* n componentes del array src según comp_type; devuelve 0 si el tipo es desconocido */
static int shape_decode(gf32* out, u32 src, s32 comp_type, u8 frac, s32 n) {
    f32 scale = (f32)(s32)PPC_SLW(1, frac);
    s32 i;

    switch (comp_type) {
    case 0: for (i = 0; i < n; i++) out[i].v = (f32)*DP(u8, src + i) / scale; break;
    case 1: for (i = 0; i < n; i++) out[i].v = (f32)*DP(s8, src + i) / scale; break;
    case 2: for (i = 0; i < n; i++) out[i].v = (f32)DP(gu16, src + 2 * i)->v / scale; break;
    case 3: for (i = 0; i < n; i++) out[i].v = (f32)DP(gs16, src + 2 * i)->v / scale; break;
    default: return 0;
    }
    return 1;
}

static void shape_xyz(HSD_ShapeSet* ss, int nrm, s32 shape_id, s32 vtx_idx, gf32* dst) {
    HSD_VtxDescList* vd = DP(HSD_VtxDescList, nrm ? ss->normal_desc : ss->vertex_desc);
    u32 list = DP(gu32, (nrm ? ss->normal_idx_list : ss->vertex_idx_list) + ((u32)shape_id << 2))->v;
    u32 idx = shape_index(list, vd->attr_type, vtx_idx);
    u32 src;

    if (vd->comp_cnt != (nrm ? 0 : 1)) {
        __assert(lbl_80276CE8, nrm ? 0x479 : 0x43A, nrm ? lbl_80219E94 : lbl_80219E48);
    }
    vd = DP(HSD_VtxDescList, nrm ? ss->normal_desc : ss->vertex_desc);
    src = vd->vertex + idx * vd->stride;
    if (vd->comp_type == 4) {
        memcpy(dst, DP(void, src), 0xC);
        return;
    }
    if (!shape_decode(dst, src, vd->comp_type, vd->frac, 3)) {
        HSD_Panic(lbl_80276CE8, nrm ? 0x4A4 : 0x465, nrm ? lbl_80219EC4 : lbl_80219E78);
    }
}

void get_shape_vertex_xyz(HSD_ShapeSet* ss, s32 shape_id, s32 vtx_idx, void* dst) {
    shape_xyz(ss, 0, shape_id, vtx_idx, (gf32*)dst);
}

void get_shape_normal_xyz(HSD_ShapeSet* ss, s32 shape_id, s32 vtx_idx, void* dst) {
    shape_xyz(ss, 1, shape_id, vtx_idx, (gf32*)dst);
}

/* NBT: la normal, la binormal y la tangente (9 componentes seguidas) */
void get_shape_nbt_xyz(HSD_ShapeSet* ss, s32 shape_id, s32 vtx_idx, void* dst) {
    u32 list = DP(gu32, ss->normal_idx_list + ((u32)shape_id << 2))->v;
    HSD_VtxDescList* vd;
    u32 idx, src;

    if (DP(HSD_VtxDescList, ss->normal_desc)->attr != 0x19) {
        __assert(lbl_80276CE8, 0x4B1, (char*)lbl_80219D58 + 0x184);
    }
    vd = DP(HSD_VtxDescList, ss->normal_desc);
    idx = shape_index(list, vd->attr_type, vtx_idx);
    if (vd->comp_cnt != 0) __assert(lbl_80276CE8, 0x4BA, (char*)lbl_80219D58 + 0x13C);
    vd = DP(HSD_VtxDescList, ss->normal_desc);
    src = vd->vertex + idx * vd->stride;
    if (vd->comp_type == 4) {
        memcpy(dst, DP(void, src), 0x24);
        return;
    }
    if (!shape_decode((gf32*)dst, src, vd->comp_type, vd->frac, 9)) {
        HSD_Panic(lbl_80276CE8, 0x4D9, (char*)lbl_80219D58 + 0x16C);
    }
}

/* RKO (02/10/26 14:38) — T5.47: intérprete de la display list de una forma animada: por primitiva, GXBegin y, por
 * vértice, cada atributo de la lista de descriptores: índices de matriz y colores/texturas tal cual a la FIFO, y
 * posición/normal/NBT desde los buffers ya mezclados (índice de 8 o 16 bits). En el port la FIFO de GX (0xCC008000)
 * no existe: las escrituras van a shape_fifo_* (desde T7.7, al escritor de guest/gxfifo.h), con los mismos datos que el
 * asm. */
extern char lbl_80219F08[];               /* "attr(%d) is not supported by sysdolphin\n" */
void GXBegin(int type, int vtxfmt, u16 nverts);
void interpretShapeAnimDisplayList(HSD_PObj* pobj, void* vtx_buf, void* nrm_buf);

/* RKO (23/10/26 19:30) — T7.7: escrituras en la FIFO de GX (en el DOL, 0xCC008000) → escritor común del port
 * (guest/gxfifo.h: descartar, búfer o gancho); ppcdiff --fifo sigue enganchando estos shims */
#include "guest/gxfifo.h"
static void shape_fifo_u8(u8 v) { gxfifo_u8(v); }
static void shape_fifo_u16(u16 v) { gxfifo_u16(v); }
static void shape_fifo_f32(f32 v) { gxfifo_f32(v); }

/* RKO (23/10/26 19:30) — T7.7: n f32 seguidos de buf + idx·12, por shape_fifo_f32 (así ppcdiff --fifo
 * los ve) y en el orden del asm de interpretShapeAnimDisplayList: lfs +0/+4/+8 → stfs x, y, z; NBT, los tres vectores
 * de +0, +0xC y +0x18 */
static void shape_fifo_vec(u32 buf, u32 idx, s32 n) {
    gf32* p = DP(gf32, buf + idx * 0xC);
    s32 i;

    for (i = 0; i < n; i++) shape_fifo_f32(p[i].v);
}

void interpretShapeAnimDisplayList(HSD_PObj* pobj, void* vtx_buf, void* nrm_buf) {
    u32 dl = pobj->display;
    s32 size = (s32)((u32)pobj->n_display << 5);
    s32 pos = 0;
    u32 vb = GADDR(vtx_buf);
    u32 nb = GADDR(nrm_buf);

#define DL(o) (*DP(u8, dl + (u32)(o)))
    while (pos + 3 < size) {
        u8 cmd = DL(0);
        s32 nverts = ((s32)DL(1) << 8) | DL(2);
        s32 off = 3;
        s32 i;

        if ((cmd & 0xF8) == 0) return;
        GXBegin(cmd & 0xF8, cmd & 7, (u16)nverts);
        for (i = 0; i < nverts; i++) {
            u32 voff;

            for (voff = 0;; voff += 0x18) {
                HSD_VtxDescList* v = DP(HSD_VtxDescList, pobj->verts + voff);
                u32 attr = (u32)v->attr;
                u8 b;

                if ((s32)attr == 0xFF) break;
                b = DL(off);
                off++;
                if (attr <= 8) { /* PNMTXIDX, TEXnMTXIDX */
                    shape_fifo_u8(b);
                } else if (attr == 9 || attr == 10 || attr == 0x19) { /* POS, NRM, NBT */
                    u32 idx = b;

                    if (v->attr_type == 3) {
                        idx = (((u32)b << 8) | DL(off)) & 0xFFFF;
                        off++;
                    }
                    if (attr == 9) {
                        shape_fifo_vec(vb, idx & 0xFFFF, 3);
                    } else if (attr == 10) {
                        shape_fifo_vec(nb, idx & 0xFFFF, 3);
                    } else {
                        shape_fifo_vec(nb, (idx * 3) & 0xFFFF, 9);
                    }
                } else if (attr == 0xB || attr == 0xC) { /* CLR0, CLR1 */
                    if (v->attr_type == 3) {
                        shape_fifo_u16((u16)(((u32)b << 8) | DL(off)));
                        off++;
                    } else if (v->attr_type == 2) {
                        shape_fifo_u8(b);
                    } else {
                        switch (v->comp_type) {
                        case 0: /* RGB565 */
                        case 3: /* RGBA4 */
                            shape_fifo_u16((u16)(((u32)b << 8) | DL(off)));
                            off++;
                            break;
                        case 1: /* RGB8 */
                        case 4: /* RGBA6 */
                            shape_fifo_u8(b);
                            shape_fifo_u8(DL(off));
                            shape_fifo_u8(DL(off + 1));
                            off += 2;
                            break;
                        case 2: /* RGBX8 */
                        case 5: /* RGBA8 */
                            shape_fifo_u8(b);
                            shape_fifo_u8(DL(off));
                            shape_fifo_u8(DL(off + 1));
                            shape_fifo_u8(DL(off + 2));
                            off += 3;
                            break;
                        }
                    }
                } else if (attr >= 0xD && attr <= 0x14) { /* TEX0..7 */
                    if (v->attr_type == 3) {
                        shape_fifo_u16((u16)(((u32)b << 8) | DL(off)));
                        off++;
                    } else {
                        shape_fifo_u8(b);
                    }
                } else {
                    if (v->attr_type == 3) off++;
                    OSReport(lbl_80219F08, attr);
                }
            }
        }
        pos += off;
        dl += (u32)off;
    }
#undef DL
}

/* RKO (02/10/26 14:38) — T5.47: forma animada: mezcla los vértices (y normales o NBT) de las formas de la ShapeSet en
 * los buffers compartidos (2000 entradas, reservados la primera vez): con flags & 1, interpolación lineal entre las dos
 * formas que rodean blend (con el peso recortado a [0, 1]); si no, la forma 0 más la suma de las demás por su peso
 * (los negativos cuentan 0). Después el intérprete de la display list. */
extern gu32 lbl_8027797C;                 /* buffer de vértices mezclados */
extern gu32 lbl_80277980;                 /* buffer de normales mezcladas */
extern gu32 lbl_80277984;                 /* su capacidad (vértices) */
extern gu32 lbl_80277988;                 /* su capacidad (normales) */
extern const gf64 lbl_8027C008;           /* 2^52 + 2^31 (conversión int → float) */
extern const gf64 lbl_8027C010;           /* 0 */
extern const gf64 lbl_8027C018;           /* 1 */
void* HSD_Alloc(u32 size);

/* buf[k] = w·(b[k] − a[k]) + a[k], k < n; buf = base_var 0: vértices, 1: normales (se relee el global, como el asm) */
static void shape_lerp(u32 base_var, u32 off, const gf32* a, const gf32* b, f32 w, s32 n) {
    s32 k;

    for (k = 0; k < n; k++) {
        u32 buf = base_var == 0 ? lbl_8027797C.v : lbl_80277980.v;

        DP(gf32, buf + off + 4 * (u32)k)->v = PPC_FMADDS(w, b[k].v - a[k].v, a[k].v);
    }
}

void drawShapeAnim(HSD_PObj* pobj) {
    HSD_ShapeSet* ss = DP(HSD_ShapeSet, pobj->u);
    s32 nbt = 0;

    if (lbl_80277984.v == 0) {
        lbl_80277984.v = 2000;
        DP_SET(lbl_8027797C.v, HSD_Alloc(0x5DC0));
    }
    if (lbl_80277984.v < ss->nb_vertex_index) __assert(lbl_80276CE8, 0x56B, (char*)lbl_80219D58 + 0x244);
    if (ss->normal_desc != 0 && lbl_80277988.v == 0) {
        lbl_80277988.v = 2000;
        DP_SET(lbl_80277980.v, HSD_Alloc(0x5DC0));
    }
    if (ss->normal_desc != 0) {
        if (DP(HSD_VtxDescList, ss->normal_desc)->attr == 0xA) {
            if (lbl_80277988.v < ss->nb_normal_index) __assert(lbl_80276CE8, 0x574, (char*)lbl_80219D58 + 0x278);
            nbt = 0;
        } else {
            if (lbl_80277988.v < ss->nb_normal_index * 3) {
                __assert(lbl_80276CE8, 0x577, (char*)lbl_80219D58 + 0x2AC);
            }
            nbt = 1;
        }
    }

    if (ss->flags & 1) {
        f32 blend = ((gf32*)((u8*)ss + 0x1C))->v; /* blend como f32 */
        s32 i = PPC_FCTIWZ(blend);
        s32 s0 = (s32)ss->nb_shape - 1;
        f32 frac;
        f64 lo, w;
        f32 wf;
        s32 v;

        if (i < 0) i = 0;
        if (i < s0) s0 = i;
        frac = blend - (f32)s0;
        lo = (lbl_8027C010.v > frac) ? lbl_8027C010.v : frac;
        if (!(lo < lbl_8027C018.v)) {
            w = lbl_8027C018.v;
        } else {
            w = (lbl_8027C010.v > frac) ? lbl_8027C010.v : frac;
        }
        wf = PPC_FRSP(w);
        for (v = 0; v < (s32)ss->nb_vertex_index; v++) {
            gf32 a[3], b[3];
            s32 s1 = (s32)ss->nb_shape - 1;

            get_shape_vertex_xyz(ss, s0, v, a);
            if (s0 + 1 < s1) s1 = s0 + 1;
            get_shape_vertex_xyz(ss, s1, v, b);
            shape_lerp(0, (u32)v * 0xC, a, b, wf, 3);
        }
        if (ss->nb_normal_index != 0) {
            for (v = 0; v < (s32)ss->nb_normal_index; v++) {
                gf32 a[9], b[9];
                s32 s1 = (s32)ss->nb_shape - 1;

                if (nbt) {
                    get_shape_nbt_xyz(ss, s0, v, a);
                    if (s0 + 1 < s1) s1 = s0 + 1;
                    get_shape_nbt_xyz(ss, s1, v, b);
                    shape_lerp(1, (u32)v * 0x24, a, b, wf, 9);
                } else {
                    get_shape_normal_xyz(ss, s0, v, a);
                    if (s0 + 1 < s1) s1 = s0 + 1;
                    get_shape_normal_xyz(ss, s1, v, b);
                    shape_lerp(1, (u32)v * 0xC, a, b, wf, 3);
                }
            }
        }
    } else {
        u32 weights = ss->blend;
        s32 v, sh, k;

        for (v = 0; v < (s32)ss->nb_vertex_index; v++) {
            get_shape_vertex_xyz(ss, 0, v, DP(void, lbl_8027797C.v + (u32)v * 0xC));
            for (sh = 0; sh < (s32)ss->nb_shape; sh++) {
                f32 bw = DP(gf32, weights + 4 * (u32)sh)->v;
                f32 w = PPC_FRSP(lbl_8027C010.v > bw ? lbl_8027C010.v : bw);
                gf32 t[3];

                get_shape_vertex_xyz(ss, sh + 1, v, t);
                for (k = 0; k < 3; k++) {
                    gf32* d = DP(gf32, lbl_8027797C.v + (u32)v * 0xC + 4 * (u32)k);

                    d->v = PPC_FMADDS(t[k].v, w, d->v);
                }
            }
        }
        if (ss->nb_normal_index != 0) {
            s32 n = nbt ? 9 : 3;

            for (v = 0; v < (s32)ss->nb_normal_index; v++) {
                u32 off = (u32)v * (u32)(4 * n);

                if (nbt) {
                    get_shape_nbt_xyz(ss, 0, v, DP(void, lbl_80277980.v + off));
                } else {
                    get_shape_normal_xyz(ss, 0, v, DP(void, lbl_80277980.v + off));
                }
                for (sh = 0; sh < (s32)ss->nb_shape; sh++) {
                    f32 bw = DP(gf32, weights + 4 * (u32)sh)->v;
                    f32 w = PPC_FRSP(lbl_8027C010.v > bw ? lbl_8027C010.v : bw);
                    gf32 t[9];

                    if (nbt) {
                        get_shape_nbt_xyz(ss, sh + 1, v, t);
                    } else {
                        get_shape_normal_xyz(ss, sh + 1, v, t);
                    }
                    for (k = 0; k < n; k++) {
                        gf32* d = DP(gf32, lbl_80277980.v + off + 4 * (u32)k);

                        d->v = nbt ? PPC_FMADDS(w, t[k].v, d->v) : PPC_FMADDS(t[k].v, w, d->v);
                    }
                }
            }
        }
    }
    interpretShapeAnimDisplayList(pobj, DP(void, lbl_8027797C.v), DP(void, lbl_80277980.v));
}

void HSD_ClearVtxDesc(void) {
    GXClearVtxDesc();
    lbl_8027798C.v = 0;
    lbl_80277990.v = 0;
}

void HSD_PObjClearMtxMark(void* obj, u32 mark) {
    DP_SET(lbl_8024B158.obj0, obj);
    lbl_8024B158.mark0 = mark;
    DP_SET(lbl_8024B158.obj1, obj);
    lbl_8024B158.mark1 = mark;
}

/* bits de qué matrices derivadas hacen falta: 1 = normal (iluminación o TObj de reflejo/brillo), 2/4 = de textura */
static u32 pobj_mtx_needs(HSD_JObj* jobj) {
    u32 r = 0;

    if (jobj->flags & JOBJ_LIGHTING) r |= 1;
    if (_HSD_TObjGetCurrentByType(NULL, 1) != NULL) r |= 3;
    if (_HSD_TObjGetCurrentByType(NULL, 2) != NULL) r |= 5;
    return r;
}

/* el inline de jobj.h (HSD_JObjSetupMatrix): recalcula la matriz si está sucia y no es de usuario */
static void pobj_jobj_setup_matrix(HSD_JObj* jobj) {
    if (jobj == NULL) return;
    if (!(jobj->flags & 0x00800000u) && (jobj->flags & 0x40u)) HSD_JObjSetupMatrixSub(jobj);
}

/* RKO (26/11/26 13:05) — T9.3 (A): O1 (ADR 008). Las matrices que solo van a GX ya no se calculan aquí: estas funciones
 * hacen lo que es ESTADO (marcas de lbl_8024B158, HSD_PerfCountEnvelopeBlending, pobj_jobj_setup_matrix →
 * HSD_JObjSetupMatrixSub, MTX_LOADS, los asertos, HSD_JObjGetCurrent / _HSD_TObjGetCurrentByType / HSD_Index2PosNrmMtx /
 * HSD_Index2TexMtx) y EMITEN órdenes (port/src/gfx/gxmtx.h) con COPIAS de las matrices tomadas en el mismo punto en que
 * antes se leían; la cuenta (PSMTXConcat, PSMTXInvXpose y su copia, HSD_MtxScaledAdd, el nodo) y las GXLoad*MtxImm las
 * hace el ejecutor, en el mismo orden. MTX_LOADS se cuenta aquí al decidir cada carga (es RAM de consola; la FIFO no la
 * ve). La lista razonada, en build/t93/orq/informe_a.md. */
#include "../../port/src/gfx/gxmtx.h"
void* memset(void* d, int c, GSIZE n);
int _HSD_mkEnvelopeModelNodeMtx_orden(HSD_JObj* jobj, GxmtxOrden* o);

static void pobj_orden(GxmtxOrden* o, u32 tipo) {
    /* RKO (26/11/26 14:21) — T9.3 (R): solo la cabecera (24 bytes, no los 168): de las matrices, el ejecutor lee (y diferido empaqueta,
     * gxmtx_matrices) solo las que cada orden copia entera; la excepción, MEZCLA_INI, pone a cero su m[0] */
    memset(o, 0, GXMTX_CAB_TAM); /* sin bytes indeterminados en lo que va a la FIFO en diferido */
    o->tipo = (u8)tipo;
}

/* lo que decidía pobj_load_nrm_tex (antes: inversa traspuesta o copia si no es invertible, y las cargas de normal y de
 * textura): qué se carga, leyendo la iluminación de la JObj en el mismo punto, y MTX_LOADS por carga; tex_idx >= 0: la
 * matriz de textura es HSD_Index2TexMtx(tex_idx), pedida solo cuando hace falta (como el asm); si no, tex_id. Sin
 * ninguna carga, la inversa no tenía efecto (solo escribía una temporal): no se pide (sin B_INV). */
static void pobj_orden_nrm_tex(GxmtxOrden* o, HSD_JObj* jobj, u32 needs, u32 nrm_id, u32 tex_id, s32 tex_idx) {
    if (jobj->flags & JOBJ_LIGHTING) {
        o->bits |= GXMTX_B_NRM;
        o->nrm_id = nrm_id;
        MTX_LOADS();
    }
    if (needs & 6) {
        if (tex_idx >= 0) tex_id = HSD_Index2TexMtx((u32)tex_idx);
        o->bits |= GXMTX_B_TEX;
        o->tex_id = tex_id;
        MTX_LOADS();
    }
    if (o->bits & (GXMTX_B_NRM | GXMTX_B_TEX)) o->bits |= GXMTX_B_INV;
}

void SetupRigidModelMtx(HSD_PObj* pobj, void* vmtx, void* mtx) {
    HSD_JObj* cur;
    u32 needs = 0;
    GxmtxOrden o;
    HSD_JObj* jobj;

    cur = HSD_JObjGetCurrent();
    if (lbl_8024B158.obj0 != GADDR(cur) && lbl_8024B158.mark0 != 1) needs |= 1;
    if (lbl_8024B158.obj1 != pobj->u && lbl_8024B158.mark1 != 1) needs |= 2;
    if (needs == 0) return;
    needs |= pobj_mtx_needs(cur);

    /* (needs | 1) != 0: siempre */
    GXSetCurrentMtx(0);
    pobj_orden(&o, GXMTX_CARGA);
    o.bits = GXMTX_B_POS;
    o.pos_id = 0;
    gxmtx_copiar(o.m[0], mtx);
    MTX_LOADS();
    if (needs & 1) pobj_orden_nrm_tex(&o, cur, needs, 0, 0x1E, -1);
    gxmtx_emitir(&o);

    /* (needs | 2) != 0: siempre */
    jobj = DP(HSD_JObj, pobj->u);
    pobj_jobj_setup_matrix(jobj);
    pobj_orden(&o, GXMTX_CARGA);
    o.bits = GXMTX_B_POS | GXMTX_B_CONCAT; /* vmtx · matriz de la JObj */
    o.pos_id = 3;
    gxmtx_copiar(o.m[0], vmtx);
    gxmtx_copiar(o.m[1], DP(void, pobj->u + 0x44));
    MTX_LOADS();
    if (needs & 1) pobj_orden_nrm_tex(&o, cur, needs, 3, 0x21, -1);
    gxmtx_emitir(&o);
}

void SetupSharedVtxModelMtx(HSD_PObj* pobj, void* vmtx) {
    HSD_JObj* cur;
    u32 needs = 0;
    GxmtxOrden o, s;
    s32 nodo;
    HSD_SList* list;
    s32 i;

    cur = HSD_JObjGetCurrent();
    lbl_8024B158.obj0 = 0;
    lbl_8024B158.mark0 = 2;
    lbl_8024B158.obj1 = 0;
    lbl_8024B158.mark1 = 2;
    needs = pobj_mtx_needs(cur);
    pobj_orden(&o, GXMTX_NODO);
    nodo = _HSD_mkEnvelopeModelNodeMtx_orden(cur, &o); /* antes: node_mtx = _HSD_mkEnvelopeModelNodeMtx(cur, tmp68) */
    if (nodo) gxmtx_emitir(&o);
    list = DP(HSD_SList, pobj->u);
    for (i = 0; i < 10 && list != NULL; list = DP(HSD_SList, list->next), i++) {
        HSD_Envelope* env = DP(HSD_Envelope, list->data);
        u32 pnmtx = HSD_Index2PosNrmMtx((u32)i);
        s32 n = 0;

        if (env == NULL) __assert(lbl_80276CE8, 0x719, (char*)lbl_80219D58 + 0x4C);
        pobj_orden(&o, GXMTX_PIEL);
        o.pos_id = pnmtx;
        if (env->weight >= lbl_8027C020.v) {
            pobj_jobj_setup_matrix(DP(HSD_JObj, env->jobj));
            if (nodo) {
                HSD_JObj* j = DP(HSD_JObj, env->jobj);

                o.bits |= GXMTX_B_ENV; /* matriz de la JObj · envelopemtx */
                gxmtx_copiar(o.m[0], DP(void, env->jobj + 0x44));
                gxmtx_copiar(o.m[1], DP(void, j->envelopemtx));
            } else {
                gxmtx_copiar(o.m[0], DP(void, env->jobj + 0x44));
            }
        } else {
            pobj_orden(&s, GXMTX_MEZCLA_INI);
            memset(s.m[0], 0, sizeof s.m[0]); /* T9.3 (R): diferido lleva m[0] entera */
            memcpy(&s.m[0][0], &lbl_8027BFF8, 4);
            gxmtx_emitir(&s);
            for (; env != NULL; env = DP(HSD_Envelope, env->next), n++) {
                HSD_JObj* j;

                if (env->jobj == 0) __assert(lbl_80276CE8, 0x72D, (char*)lbl_80219D58 + 0x2E4);
                j = DP(HSD_JObj, env->jobj);
                pobj_jobj_setup_matrix(j);
                if (GADDR(j) + 0x44 == 0) __assert(lbl_80276CE8, 0x730, lbl_80276D08);
                if (j->envelopemtx == 0) __assert(lbl_80276CE8, 0x731, (char*)lbl_80219D58 + 0x2F4);
                pobj_orden(&s, GXMTX_MEZCLA_SUMA);
                gxmtx_copiar(s.m[0], DP(void, GADDR(j) + 0x44));
                gxmtx_copiar(s.m[1], DP(void, j->envelopemtx));
                s.w = env->weight;
                gxmtx_emitir(&s);
            }
            o.bits |= GXMTX_B_ACUM;
        }
        HSD_PerfCountEnvelopeBlending(n);
        if (nodo) o.bits |= GXMTX_B_NODO;
        gxmtx_copiar(o.m[2], vmtx);
        MTX_LOADS();
        if (needs & 1) pobj_orden_nrm_tex(&o, cur, needs, pnmtx, 0, i);
        gxmtx_emitir(&o);
    }
}

void SetupEnvelopeModelMtx(HSD_PObj* pobj, void* vmtx, void* mtx, u32 rendermode) {
    HSD_JObj* cur;
    u32 needs;
    GxmtxOrden o;

    (void)rendermode;
    switch (pobj->flags & POBJ_TYPE_MASK) {
    case POBJ_SKIN:
        if (pobj->u != 0) {
            SetupRigidModelMtx(pobj, vmtx, mtx);
            return;
        }
        /* fall through: sin JObj, como una forma animada */
    case POBJ_SHAPEANIM:
        cur = HSD_JObjGetCurrent();
        if (lbl_8024B158.obj0 == GADDR(cur) && lbl_8024B158.mark0 == 1) return;
        GXSetCurrentMtx(0);
        /* una sola orden con la carga de posición y, si hacen falta, las de normal / textura: pobj_mtx_needs no toca
         * la FIFO, así que la FIFO sale igual que con la carga de posición antes de mirar needs */
        pobj_orden(&o, GXMTX_CARGA);
        o.bits = GXMTX_B_POS;
        o.pos_id = 0;
        gxmtx_copiar(o.m[0], mtx);
        MTX_LOADS();
        needs = pobj_mtx_needs(cur);
        if (needs & 1) pobj_orden_nrm_tex(&o, cur, needs, 0, 0x1E, -1);
        gxmtx_emitir(&o);
        break;
    case POBJ_ENVELOPE:
        SetupSharedVtxModelMtx(pobj, vmtx);
        break;
    }
}

/* dibujo del PObj (método +0x3C de hsdPObj): cara oculta, matriz con el método +0x40, arrays y descriptores de vértice
 * (cacheados en lbl_8027798C/lbl_80277990) y la display list; las formas animadas van por drawShapeAnim */
void HSD_PObjDisp(HSD_PObj* pobj, void* vmtx, void* mtx, u32 rendermode) {
    u32 flags = pobj->flags;
    HSD_VtxDescList* v;

    if (flags & 0x800) return;
    switch (flags & 0xC000) {
    case 0x0000: HSD_StateSetCullMode(0); break;
    case 0x4000: HSD_StateSetCullMode(1); break;
    case 0x8000: HSD_StateSetCullMode(2); break;
    case 0xC000: return;
    }
    GFNCALL(PObjSetupMtxFn, HSD_OBJ_INFO(pobj)->m40)(pobj, vmtx, mtx, rendermode);

    if ((pobj->flags & POBJ_TYPE_MASK) == POBJ_SHAPEANIM) {
        for (v = DP(HSD_VtxDescList, pobj->verts); v->attr != 0xFF; v++) {
            s32 attr = v->attr;

            if (v->attr_type == 1) continue;
            if (attr == 0x19 || (attr >= 9 && attr < 0xB)) continue; /* NBT, POS, NRM: los da drawShapeAnim */
            GXSetArray(attr, DP(void, v->vertex), (u8)v->stride);
        }
        lbl_8027798C.v = 0;
        GXClearVtxDesc();
        for (v = DP(HSD_VtxDescList, pobj->verts); v->attr != 0xFF; v++) {
            s32 attr = v->attr;

            if (attr == 0x19 || (attr >= 9 && attr < 0xB)) {
                GXSetVtxDesc(attr, 1);
                GXSetVtxAttrFmt(0, attr, v->comp_cnt, 4, 0);
            } else if (attr >= 0 && attr < 9) {
                GXSetVtxDesc(attr, v->attr_type);
            } else {
                GXSetVtxDesc(attr, v->attr_type);
                GXSetVtxAttrFmt(0, attr, v->comp_cnt, v->comp_type, v->frac);
            }
        }
        lbl_80277990.v = 0;
        if (pobj->u == 0) __assert(lbl_80276CE8, 0x77A, lbl_8021A05C);
        drawShapeAnim(pobj);
        return;
    }

    if (lbl_8027798C.v != pobj->verts) {
        u32 verts = pobj->verts;

        for (v = DP(HSD_VtxDescList, verts); v->attr != 0xFF; v++) {
            if (v->attr_type != 1) GXSetArray(v->attr, DP(void, v->vertex), (u8)v->stride);
        }
        lbl_8027798C.v = verts;
    }
    if (lbl_80277990.v != pobj->verts) {
        GXClearVtxDesc();
        for (v = DP(HSD_VtxDescList, pobj->verts); v->attr != 0xFF; v++) {
            GXSetVtxDesc(v->attr, v->attr_type);
            if (!(v->attr >= 0 && v->attr < 9)) GXSetVtxAttrFmt(0, v->attr, v->comp_cnt, v->comp_type, v->frac);
        }
        lbl_80277990.v = pobj->verts;
    }
    GXCallDisplayList(DP(void, pobj->display), (u32)pobj->n_display << 5);
}
#endif
