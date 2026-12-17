/* RKO (02/10/26 14:13) — T5.47: game/code_801d5ed8.c (0x801D5ED8-0x801D7510, G4NJDA; trozo sin nombre en el hueco entre debug.c y gobjproc.c): primitivas de depuración (puntos y líneas con GXBegin, texto con sprintf, listas HSD_SList de elementos que se reservan y liberan), fn_801D5ED8…fn_801D7248 (12 funciones). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GXBegin();
void GXLoadPosMtxImm();
void GXSetCurrentMtx();
void GXSetVtxAttrFmt();
void GXSetVtxDesc();
void HSD_Alloc();
void HSD_CObjGetCurrent();
void HSD_CObjGetViewingMtx();
void HSD_ClearVtxDesc();
void HSD_Free();
void HSD_SListAppend();
void HSD_SListPrepend();
void HSD_SListRemove();
void HSD_SetupRenderMode();
void HSD_StateSetCullMode();
void HSD_StateSetLineWidth();
void HSD_StateSetPointSize();
void _restgpr_25();
void _restgpr_27();
void _savegpr_25();
void _savegpr_27();
extern u8 lbl_8021AB80[];
extern u8 lbl_8021B720[];
extern u8 lbl_8021B988[];
extern u8 lbl_8021B9E0[];
extern u8 lbl_8024D820[];
extern u8 lbl_80276F70[4];
extern u8 lbl_80276F74[4];
extern u8 lbl_80276F78[8];
extern u8 lbl_80276F80[8];
extern u8 lbl_80276F88[4];
extern u8 lbl_80276F8C[4];
extern u8 lbl_80276F90[4];
extern u8 lbl_80276F94[4];
extern u8 lbl_80276F98[4];
extern u8 lbl_80276F9C[4];
extern u8 lbl_80276FA0[4];
extern u8 lbl_80276FA4[4];
extern u8 lbl_80277A40[8];
extern u8 lbl_80277A48[4];
extern u8 lbl_80277A4C[4];
extern u8 lbl_80277A50[4];
extern u8 lbl_80277A54[4];
extern u8 lbl_80277A58[4];
extern u8 lbl_80277A5C[4];
extern u8 lbl_80277A60[4];
extern u8 lbl_80277A64[4];
extern u8 lbl_80277A68[4];
extern u8 lbl_80277A6C[4];
extern u8 lbl_80277A70[4];
extern u8 lbl_80277A74[4];
extern u8 lbl_80277A78[8];
extern const gf64 lbl_8027C2C8;
extern const gf64 lbl_8027C2D0;
extern const gf64 lbl_8027C2D8;
extern const gf32 lbl_8027C2E0;
extern const gf64 lbl_8027C2E8;
extern const gf64 lbl_8027C2F0;
extern const gf32 lbl_8027C2F8;
extern const gf64 lbl_8027C300;
extern const gf64 lbl_8027C308;
extern const gf32 lbl_8027C310;
extern const gf32 lbl_8027C314;
extern const gf32 lbl_8027C318;
extern const gf32 lbl_8027C31C;
extern const gf32 lbl_8027C320;
extern const gf32 lbl_8027C324;
extern const gf32 lbl_8027C328;
extern const gf32 lbl_8027C32C;
extern const gf64 lbl_8027C330;
extern const gf32 lbl_8027C338;
extern const gf32 lbl_8027C33C;
extern const gf32 lbl_8027C340;
extern const gf64 lbl_8027C348;
extern const gf32 lbl_8027C350;
extern const gf32 lbl_8027C354;
extern const gf32 lbl_8027C358;
extern const gf64 lbl_8027C360;
void sprintf();
void strlen();
void fn_801D5ED8();
void fn_801D600C();
void fn_801D63E4();
void fn_801D64A8();
void fn_801D67F8();
void fn_801D6948();
void fn_801D6C2C();
void fn_801D6CCC();
void fn_801D6D54();
void fn_801D7140();
void fn_801D7214();
void fn_801D7248();

asm void fn_801D5ED8() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stfd f30, 0x30(r1)
    psq_st f30, 0x38(r1), 0, 0
    stfd f29, 0x20(r1)
    psq_st f29, 0x28(r1), 0, 0
    stfd f28, 0x10(r1)
    psq_st f28, 0x18(r1), 0, 0
    stw r31, 0xc(r1)
    fmr f28, f1
    mr r31, r3
    fmr f29, f2
    li r3, 0x80
    fmr f30, f3
    li r4, 0x0
    fmr f31, f4
    li r5, 0x4
    bl GXBegin
    lis r6, 0xcc01
    fadds f0, f28, f30
    stfs f28, -0x8000(r6)
    fadds f1, f29, f31
    stfs f29, -0x8000(r6)
    lbz r5, 0x3(r31)
    lbz r4, 0x2(r31)
    lbz r3, 0x1(r31)
    lbz r0, 0x0(r31)
    stb r0, -0x8000(r6)
    stb r3, -0x8000(r6)
    stb r4, -0x8000(r6)
    stb r5, -0x8000(r6)
    stfs f0, -0x8000(r6)
    stfs f29, -0x8000(r6)
    lbz r5, 0x3(r31)
    lbz r4, 0x2(r31)
    lbz r3, 0x1(r31)
    lbz r0, 0x0(r31)
    stb r0, -0x8000(r6)
    stb r3, -0x8000(r6)
    stb r4, -0x8000(r6)
    stb r5, -0x8000(r6)
    stfs f0, -0x8000(r6)
    stfs f1, -0x8000(r6)
    lbz r5, 0x3(r31)
    lbz r4, 0x2(r31)
    lbz r3, 0x1(r31)
    lbz r0, 0x0(r31)
    stb r0, -0x8000(r6)
    stb r3, -0x8000(r6)
    stb r4, -0x8000(r6)
    stb r5, -0x8000(r6)
    stfs f28, -0x8000(r6)
    stfs f1, -0x8000(r6)
    lbz r5, 0x3(r31)
    lbz r4, 0x2(r31)
    lbz r3, 0x1(r31)
    lbz r0, 0x0(r31)
    stb r0, -0x8000(r6)
    stb r3, -0x8000(r6)
    stb r4, -0x8000(r6)
    stb r5, -0x8000(r6)
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    psq_l f30, 0x38(r1), 0, 0
    lfd f30, 0x30(r1)
    psq_l f29, 0x28(r1), 0, 0
    lfd f29, 0x20(r1)
    psq_l f28, 0x18(r1), 0, 0
    lfd f28, 0x10(r1)
    lwz r0, 0x54(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_801D600C() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    stfd f31, 0x80(r1)
    psq_st f31, 0x88(r1), 0, 0
    stfd f30, 0x70(r1)
    psq_st f30, 0x78(r1), 0, 0
    stfd f29, 0x60(r1)
    psq_st f29, 0x68(r1), 0, 0
    stfd f28, 0x50(r1)
    psq_st f28, 0x58(r1), 0, 0
    addi r11, r1, 0x50
    bl _savegpr_25
    fmr f28, f1
    cmpwi r3, 0x30
    fmr f29, f2
    mr r28, r4
    blt lbl_801D6064
    cmpwi r3, 0x39
    bgt lbl_801D6064
    subi r0, r3, 0x30
    b lbl_801D6274
lbl_801D6064:
    cmpwi r3, 0x41
    blt lbl_801D607C
    cmpwi r3, 0x5a
    bgt lbl_801D607C
    subi r0, r3, 0x37
    b lbl_801D6274
lbl_801D607C:
    cmpwi r3, 0x61
    blt lbl_801D6094
    cmpwi r3, 0x7a
    bgt lbl_801D6094
    subi r0, r3, 0x57
    b lbl_801D6274
lbl_801D6094:
    cmpwi r3, 0x2f
    beq lbl_801D6234
    bge lbl_801D60DC
    cmpwi r3, 0x2a
    beq lbl_801D626C
    bge lbl_801D60C4
    cmpwi r3, 0x28
    beq lbl_801D623C
    bge lbl_801D6244
    cmpwi r3, 0x24
    beq lbl_801D6264
    b lbl_801D626C
lbl_801D60C4:
    cmpwi r3, 0x2d
    beq lbl_801D6214
    bge lbl_801D6124
    cmpwi r3, 0x2c
    bge lbl_801D624C
    b lbl_801D625C
lbl_801D60DC:
    cmpwi r3, 0x3e
    beq lbl_801D622C
    bge lbl_801D610C
    cmpwi r3, 0x3b
    beq lbl_801D626C
    bge lbl_801D6100
    cmpwi r3, 0x3a
    bge lbl_801D6184
    b lbl_801D626C
lbl_801D6100:
    cmpwi r3, 0x3d
    bge lbl_801D626C
    b lbl_801D6254
lbl_801D610C:
    cmpwi r3, 0x7e
    beq lbl_801D6224
    bge lbl_801D626C
    cmpwi r3, 0x5f
    beq lbl_801D621C
    b lbl_801D626C
lbl_801D6124:
    li r3, 0xb8
    li r4, 0x0
    li r5, 0x1
    bl GXBegin
    lfs f1, lbl_80276F70(r13)
    lis r6, 0xcc01
    lfd f0, lbl_8027C2C8(r2)
    lfd f2, lbl_8027C2D0(r2)
    fmadd f0, f0, f1, f28
    frsp f0, f0
    stfs f0, -0x8000(r6)
    lfs f0, lbl_80276F74(r13)
    fmadd f0, f2, f0, f29
    frsp f0, f0
    stfs f0, -0x8000(r6)
    lbz r5, 0x3(r28)
    lbz r4, 0x2(r28)
    lbz r3, 0x1(r28)
    lbz r0, 0x0(r28)
    stb r0, -0x8000(r6)
    stb r3, -0x8000(r6)
    stb r4, -0x8000(r6)
    stb r5, -0x8000(r6)
    b lbl_801D63AC
lbl_801D6184:
    li r3, 0xb8
    li r4, 0x0
    li r5, 0x2
    bl GXBegin
    lfs f1, lbl_80276F70(r13)
    lis r6, 0xcc01
    lfd f2, lbl_8027C2C8(r2)
    lfd f0, lbl_8027C2D8(r2)
    fmadd f3, f2, f1, f28
    frsp f3, f3
    stfs f3, -0x8000(r6)
    lfs f4, lbl_80276F74(r13)
    fmadd f2, f2, f4, f29
    fmadd f0, f0, f4, f29
    frsp f2, f2
    frsp f0, f0
    stfs f2, -0x8000(r6)
    lbz r5, 0x3(r28)
    lbz r4, 0x2(r28)
    lbz r3, 0x1(r28)
    lbz r0, 0x0(r28)
    stb r0, -0x8000(r6)
    stb r3, -0x8000(r6)
    stb r4, -0x8000(r6)
    stb r5, -0x8000(r6)
    stfs f3, -0x8000(r6)
    stfs f0, -0x8000(r6)
    lbz r5, 0x3(r28)
    lbz r4, 0x2(r28)
    lbz r3, 0x1(r28)
    lbz r0, 0x0(r28)
    stb r0, -0x8000(r6)
    stb r3, -0x8000(r6)
    stb r4, -0x8000(r6)
    stb r5, -0x8000(r6)
    b lbl_801D63AC
lbl_801D6214:
    li r0, 0x24
    b lbl_801D6274
lbl_801D621C:
    li r0, 0x25
    b lbl_801D6274
lbl_801D6224:
    li r0, 0x26
    b lbl_801D6274
lbl_801D622C:
    li r0, 0x27
    b lbl_801D6274
lbl_801D6234:
    li r0, 0x28
    b lbl_801D6274
lbl_801D623C:
    li r0, 0x29
    b lbl_801D6274
lbl_801D6244:
    li r0, 0x2a
    b lbl_801D6274
lbl_801D624C:
    li r0, 0x2b
    b lbl_801D6274
lbl_801D6254:
    li r0, 0x2c
    b lbl_801D6274
lbl_801D625C:
    li r0, 0x2d
    b lbl_801D6274
lbl_801D6264:
    li r0, 0x2e
    b lbl_801D6274
lbl_801D626C:
    lfs f1, lbl_80276F70(r13)
    b lbl_801D63AC
lbl_801D6274:
    mulli r4, r0, 0xd
    lis r3, lbl_8021B720@ha
    lfs f30, lbl_8027C2E0(r2)
    li r29, 0x0
    addi r0, r3, lbl_8021B720@l
    lfd f31, lbl_8027C2E8(r2)
    add r27, r0, r4
    lis r30, 0x4330
    lis r31, 0xcc01
    b lbl_801D6394
lbl_801D629C:
    lbz r26, 0x0(r27)
    li r3, 0xa8
    lbz r25, 0x1(r27)
    li r4, 0x0
    li r5, 0x2
    addi r29, r29, 0x2
    addi r27, r27, 0x2
    bl GXBegin
    srawi r0, r26, 4
    clrlwi r3, r26, 28
    xoris r4, r0, 0x8000
    extrwi r0, r25, 4, 24
    stw r4, 0xc(r1)
    xoris r4, r3, 0x8000
    xoris r3, r0, 0x8000
    clrlwi r0, r25, 28
    stw r30, 0x8(r1)
    xoris r0, r0, 0x8000
    lfs f3, lbl_80276F70(r13)
    lfd f0, 0x8(r1)
    stw r4, 0x14(r1)
    fsubs f0, f0, f31
    stw r30, 0x10(r1)
    fmuls f1, f30, f0
    lfd f0, 0x10(r1)
    stw r3, 0x1c(r1)
    fsubs f0, f0, f31
    fmadds f2, f3, f1, f28
    stw r30, 0x18(r1)
    fmuls f1, f30, f0
    lfd f0, 0x18(r1)
    stfs f2, -0x8000(r31)
    fsubs f0, f0, f31
    lfs f4, lbl_80276F74(r13)
    stw r0, 0x24(r1)
    fmadds f2, f4, f1, f29
    stw r30, 0x20(r1)
    fmuls f1, f30, f0
    stfs f2, -0x8000(r31)
    lfd f0, 0x20(r1)
    fmadds f1, f3, f1, f28
    lbz r5, 0x3(r28)
    fsubs f0, f0, f31
    lbz r4, 0x2(r28)
    lbz r3, 0x1(r28)
    lbz r0, 0x0(r28)
    fmuls f0, f30, f0
    stb r0, -0x8000(r31)
    stb r3, -0x8000(r31)
    fmadds f0, f4, f0, f29
    stb r4, -0x8000(r31)
    stb r5, -0x8000(r31)
    stfs f1, -0x8000(r31)
    stfs f0, -0x8000(r31)
    lbz r5, 0x3(r28)
    lbz r4, 0x2(r28)
    lbz r3, 0x1(r28)
    lbz r0, 0x0(r28)
    stb r0, -0x8000(r31)
    stb r3, -0x8000(r31)
    stb r4, -0x8000(r31)
    stb r5, -0x8000(r31)
lbl_801D6394:
    cmpwi r29, 0x29
    bge lbl_801D63A8
    lbz r0, 0x0(r27)
    cmplwi r0, 0xff
    bne lbl_801D629C
lbl_801D63A8:
    lfs f1, lbl_80276F70(r13)
lbl_801D63AC:
    psq_l f31, 0x88(r1), 0, 0
    lfd f31, 0x80(r1)
    psq_l f30, 0x78(r1), 0, 0
    lfd f30, 0x70(r1)
    psq_l f29, 0x68(r1), 0, 0
    lfd f29, 0x60(r1)
    psq_l f28, 0x58(r1), 0, 0
    addi r11, r1, 0x50
    lfd f28, 0x50(r1)
    bl _restgpr_25
    lwz r0, 0x94(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void fn_801D63E4() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfs f1, lbl_80276F70(r13)
    stfs f2, lbl_80276F74(r13)
    stb r3, lbl_80276F78(r13)
    bl HSD_ClearVtxDesc
    li r3, 0x0
    bl GXSetCurrentMtx
    bl HSD_CObjGetCurrent
    addi r4, r1, 0x8
    bl HSD_CObjGetViewingMtx
    addi r3, r1, 0x8
    li r4, 0x0
    bl GXLoadPosMtxImm
    lbz r3, lbl_80276F78(r13)
    li r4, 0x5
    bl HSD_StateSetLineWidth
    lbz r0, lbl_80276F78(r13)
    li r4, 0x5
    rlwinm r3, r0, 1, 24, 30
    bl HSD_StateSetPointSize
    lis r3, 0x6800
    addi r3, r3, 0x2
    bl HSD_SetupRenderMode
    li r3, 0x0
    li r4, 0x9
    li r5, 0x0
    li r6, 0x4
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r3, 0x0
    li r4, 0xb
    li r5, 0x1
    li r6, 0x5
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xb
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0x0
    bl HSD_StateSetCullMode
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_801D64A8() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stfd f30, 0x30(r1)
    psq_st f30, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    mr. r29, r3
    fmr f30, f1
    fmr f31, f2
    mr r30, r4
    bne lbl_801D64F4
    fctiwz f0, f30
    stfd f0, 0x10(r1)
    lwz r3, 0x14(r1)
    b lbl_801D67CC
lbl_801D64F4:
    li r31, 0x0
    b lbl_801D67B4
lbl_801D64FC:
    extsb r0, r3
    cmpwi r0, 0x5c
    beq lbl_801D6530
    lwz r0, 0x0(r30)
    fmr f1, f30
    fmr f2, f31
    addi r4, r1, 0x8
    stw r0, 0x8(r1)
    lbzx r3, r29, r31
    extsb r3, r3
    bl fn_801D600C
    fadds f30, f30, f1
    b lbl_801D67B0
lbl_801D6530:
    addi r31, r31, 0x1
    lbzx r0, r29, r31
    extsb r0, r0
    cmpwi r0, 0x63
    beq lbl_801D6554
    bge lbl_801D67B0
    cmpwi r0, 0x43
    beq lbl_801D6554
    b lbl_801D67B0
lbl_801D6554:
    add r5, r29, r31
    lbz r3, 0x2(r5)
    cmpwi r3, 0x47
    bge lbl_801D6584
    cmpwi r3, 0xa
    bge lbl_801D6578
    cmpwi r3, 0x0
    bge lbl_801D6598
    b lbl_801D65B0
lbl_801D6578:
    cmpwi r3, 0x41
    bge lbl_801D65A8
    b lbl_801D65B0
lbl_801D6584:
    cmpwi r3, 0x67
    bge lbl_801D65B0
    cmpwi r3, 0x61
    bge lbl_801D65A0
    b lbl_801D65B0
lbl_801D6598:
    subi r4, r3, 0x30
    b lbl_801D65B4
lbl_801D65A0:
    subi r4, r3, 0x57
    b lbl_801D65B4
lbl_801D65A8:
    subi r4, r3, 0x37
    b lbl_801D65B4
lbl_801D65B0:
    li r4, 0x0
lbl_801D65B4:
    lbz r3, 0x1(r5)
    cmpwi r3, 0x47
    bge lbl_801D65E0
    cmpwi r3, 0xa
    bge lbl_801D65D4
    cmpwi r3, 0x0
    bge lbl_801D65F4
    b lbl_801D660C
lbl_801D65D4:
    cmpwi r3, 0x41
    bge lbl_801D6604
    b lbl_801D660C
lbl_801D65E0:
    cmpwi r3, 0x67
    bge lbl_801D660C
    cmpwi r3, 0x61
    bge lbl_801D65FC
    b lbl_801D660C
lbl_801D65F4:
    subi r0, r3, 0x30
    b lbl_801D6610
lbl_801D65FC:
    subi r0, r3, 0x57
    b lbl_801D6610
lbl_801D6604:
    subi r0, r3, 0x37
    b lbl_801D6610
lbl_801D660C:
    li r0, 0x0
lbl_801D6610:
    slwi r0, r0, 4
    add r0, r4, r0
    stb r0, 0x0(r30)
    lbz r3, 0x4(r5)
    cmpwi r3, 0x47
    bge lbl_801D6648
    cmpwi r3, 0xa
    bge lbl_801D663C
    cmpwi r3, 0x0
    bge lbl_801D665C
    b lbl_801D6674
lbl_801D663C:
    cmpwi r3, 0x41
    bge lbl_801D666C
    b lbl_801D6674
lbl_801D6648:
    cmpwi r3, 0x67
    bge lbl_801D6674
    cmpwi r3, 0x61
    bge lbl_801D6664
    b lbl_801D6674
lbl_801D665C:
    subi r4, r3, 0x30
    b lbl_801D6678
lbl_801D6664:
    subi r4, r3, 0x57
    b lbl_801D6678
lbl_801D666C:
    subi r4, r3, 0x37
    b lbl_801D6678
lbl_801D6674:
    li r4, 0x0
lbl_801D6678:
    lbz r3, 0x3(r5)
    cmpwi r3, 0x47
    bge lbl_801D66A4
    cmpwi r3, 0xa
    bge lbl_801D6698
    cmpwi r3, 0x0
    bge lbl_801D66B8
    b lbl_801D66D0
lbl_801D6698:
    cmpwi r3, 0x41
    bge lbl_801D66C8
    b lbl_801D66D0
lbl_801D66A4:
    cmpwi r3, 0x67
    bge lbl_801D66D0
    cmpwi r3, 0x61
    bge lbl_801D66C0
    b lbl_801D66D0
lbl_801D66B8:
    subi r0, r3, 0x30
    b lbl_801D66D4
lbl_801D66C0:
    subi r0, r3, 0x57
    b lbl_801D66D4
lbl_801D66C8:
    subi r0, r3, 0x37
    b lbl_801D66D4
lbl_801D66D0:
    li r0, 0x0
lbl_801D66D4:
    slwi r0, r0, 4
    add r0, r4, r0
    stb r0, 0x1(r30)
    lbz r3, 0x6(r5)
    cmpwi r3, 0x47
    bge lbl_801D670C
    cmpwi r3, 0xa
    bge lbl_801D6700
    cmpwi r3, 0x0
    bge lbl_801D6720
    b lbl_801D6738
lbl_801D6700:
    cmpwi r3, 0x41
    bge lbl_801D6730
    b lbl_801D6738
lbl_801D670C:
    cmpwi r3, 0x67
    bge lbl_801D6738
    cmpwi r3, 0x61
    bge lbl_801D6728
    b lbl_801D6738
lbl_801D6720:
    subi r4, r3, 0x30
    b lbl_801D673C
lbl_801D6728:
    subi r4, r3, 0x57
    b lbl_801D673C
lbl_801D6730:
    subi r4, r3, 0x37
    b lbl_801D673C
lbl_801D6738:
    li r4, 0x0
lbl_801D673C:
    lbz r3, 0x5(r5)
    cmpwi r3, 0x47
    bge lbl_801D6768
    cmpwi r3, 0xa
    bge lbl_801D675C
    cmpwi r3, 0x0
    bge lbl_801D677C
    b lbl_801D6794
lbl_801D675C:
    cmpwi r3, 0x41
    bge lbl_801D678C
    b lbl_801D6794
lbl_801D6768:
    cmpwi r3, 0x67
    bge lbl_801D6794
    cmpwi r3, 0x61
    bge lbl_801D6784
    b lbl_801D6794
lbl_801D677C:
    subi r0, r3, 0x30
    b lbl_801D6798
lbl_801D6784:
    subi r0, r3, 0x57
    b lbl_801D6798
lbl_801D678C:
    subi r0, r3, 0x37
    b lbl_801D6798
lbl_801D6794:
    li r0, 0x0
lbl_801D6798:
    slwi r3, r0, 4
    li r0, 0xff
    add r3, r4, r3
    addi r31, r31, 0x6
    stb r3, 0x2(r30)
    stb r0, 0x3(r30)
lbl_801D67B0:
    addi r31, r31, 0x1
lbl_801D67B4:
    lbzx r3, r29, r31
    extsb. r0, r3
    bne lbl_801D64FC
    fctiwz f0, f30
    stfd f0, 0x10(r1)
    lwz r3, 0x14(r1)
lbl_801D67CC:
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    psq_l f30, 0x38(r1), 0, 0
    lfd f30, 0x30(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r0, 0x54(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_801D67F8() {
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
    stw r30, 0x18(r1)
    mr. r30, r3
    fmr f24, f1
    fmr f25, f2
    beq lbl_801D68F0
    fmr f27, f24
    lfd f31, lbl_8027C2F0(r2)
    fmr f26, f25
    lis r31, 0xcc01
    fsubs f30, f3, f24
    fsubs f29, f4, f25
lbl_801D6874:
    lfs f28, 0x0(r30)
    lwz r0, 0x4(r30)
    addi r30, r30, 0x8
    fcmpo cr0, f28, f31
    stw r0, 0x8(r1)
    blt lbl_801D68F0
    li r3, 0xa8
    li r4, 0x0
    li r5, 0x2
    bl GXBegin
    stfs f27, -0x8000(r31)
    fmadd f0, f28, f30, f24
    lbz r5, 0x8(r1)
    stfs f26, -0x8000(r31)
    fmadd f1, f28, f29, f25
    lbz r4, 0x9(r1)
    stb r5, -0x8000(r31)
    lbz r3, 0xa(r1)
    frsp f27, f0
    stb r4, -0x8000(r31)
    lbz r0, 0xb(r1)
    frsp f26, f1
    stb r3, -0x8000(r31)
    stb r0, -0x8000(r31)
    stfs f27, -0x8000(r31)
    stfs f26, -0x8000(r31)
    stb r5, -0x8000(r31)
    stb r4, -0x8000(r31)
    stb r3, -0x8000(r31)
    stb r0, -0x8000(r31)
    b lbl_801D6874
lbl_801D68F0:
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
    lwz r31, 0x1c(r1)
    lwz r0, 0xa4(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_801D6948() {
    nofralloc
    stwu r1, -0xf0(r1)
    mflr r0
    stw r0, 0xf4(r1)
    stfd f31, 0xe0(r1)
    psq_st f31, 0xe8(r1), 0, 0
    stfd f30, 0xd0(r1)
    psq_st f30, 0xd8(r1), 0, 0
    stfd f29, 0xc0(r1)
    psq_st f29, 0xc8(r1), 0, 0
    stfd f28, 0xb0(r1)
    psq_st f28, 0xb8(r1), 0, 0
    stfd f27, 0xa0(r1)
    psq_st f27, 0xa8(r1), 0, 0
    stfd f26, 0x90(r1)
    psq_st f26, 0x98(r1), 0, 0
    stfd f25, 0x80(r1)
    psq_st f25, 0x88(r1), 0, 0
    stfd f24, 0x70(r1)
    psq_st f24, 0x78(r1), 0, 0
    stfd f23, 0x60(r1)
    psq_st f23, 0x68(r1), 0, 0
    stfd f22, 0x50(r1)
    psq_st f22, 0x58(r1), 0, 0
    stfd f21, 0x40(r1)
    psq_st f21, 0x48(r1), 0, 0
    stfd f20, 0x30(r1)
    psq_st f20, 0x38(r1), 0, 0
    addi r11, r1, 0x30
    bl _savegpr_27
    fmr f28, f2
    lfs f0, lbl_8027C2F8(r2)
    fmr f24, f4
    mr r29, r3
    fmr f29, f1
    fmr f23, f3
    fsubs f31, f24, f28
    fmr f25, f5
    fsubs f30, f23, f29
    fmuls f1, f31, f31
    fmadds f4, f30, f30, f1
    fcmpo cr0, f4, f0
    ble lbl_801D6A3C
    frsqrte f1, f4
    lfd f3, lbl_8027C300(r2)
    lfd f2, lbl_8027C308(r2)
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
    stfs f0, 0x8(r1)
    lfs f4, 0x8(r1)
lbl_801D6A3C:
    fneg f1, f31
    li r3, 0xa8
    fneg f0, f30
    li r4, 0x0
    li r5, 0x2
    fdivs f27, f1, f4
    fdivs f26, f0, f4
    bl GXBegin
    lis r31, 0xcc01
    lis r3, 0x6666
    stfs f29, -0x8000(r31)
    addi r27, r3, 0x6667
    fdivs f20, f30, f25
    lfs f1, lbl_8027C310(r2)
    stfs f28, -0x8000(r31)
    li r30, 0x0
    lfs f0, lbl_8027C314(r2)
    lis r28, 0x4330
    fdivs f21, f31, f25
    lbz r5, 0x3(r29)
    lbz r4, 0x2(r29)
    lbz r3, 0x1(r29)
    lbz r0, 0x0(r29)
    lfd f22, lbl_8027C2E8(r2)
    stb r0, -0x8000(r31)
    fmuls f30, f1, f26
    fmuls f31, f1, f27
    stb r3, -0x8000(r31)
    fmuls f26, f0, f26
    stb r4, -0x8000(r31)
    stb r5, -0x8000(r31)
    stfs f23, -0x8000(r31)
    fmuls f23, f0, f27
    stfs f24, -0x8000(r31)
    lbz r5, 0x3(r29)
    lbz r4, 0x2(r29)
    lbz r3, 0x1(r29)
    lbz r0, 0x0(r29)
    stb r0, -0x8000(r31)
    stb r3, -0x8000(r31)
    stb r4, -0x8000(r31)
    stb r5, -0x8000(r31)
    b lbl_801D6B94
lbl_801D6AE8:
    li r3, 0xa8
    li r4, 0x0
    li r5, 0x2
    bl GXBegin
    stfs f29, -0x8000(r31)
    mulhw r0, r27, r30
    stfs f28, -0x8000(r31)
    lbz r7, 0x3(r29)
    srawi r0, r0, 1
    lbz r6, 0x2(r29)
    srwi r3, r0, 31
    lbz r5, 0x1(r29)
    lbz r4, 0x0(r29)
    add r0, r0, r3
    mulli r0, r0, 0x5
    stb r4, -0x8000(r31)
    stb r5, -0x8000(r31)
    subf. r0, r0, r30
    stb r6, -0x8000(r31)
    stb r7, -0x8000(r31)
    bne lbl_801D6B54
    fadds f1, f29, f31
    lis r3, 0xcc01
    fadds f0, f28, f30
    stfs f1, -0x8000(r3)
    stfs f0, -0x8000(r3)
    b lbl_801D6B68
lbl_801D6B54:
    fadds f1, f29, f23
    lis r3, 0xcc01
    fadds f0, f28, f26
    stfs f1, -0x8000(r3)
    stfs f0, -0x8000(r3)
lbl_801D6B68:
    lbz r5, 0x3(r29)
    fadds f29, f29, f20
    lbz r4, 0x2(r29)
    fadds f28, f28, f21
    lbz r3, 0x1(r29)
    addi r30, r30, 0x1
    lbz r0, 0x0(r29)
    stb r0, -0x8000(r31)
    stb r3, -0x8000(r31)
    stb r4, -0x8000(r31)
    stb r5, -0x8000(r31)
lbl_801D6B94:
    xoris r0, r30, 0x8000
    stw r28, 0x10(r1)
    stw r0, 0x14(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f22
    fcmpo cr0, f0, f25
    cror eq, lt, eq
    beq lbl_801D6AE8
    psq_l f31, 0xe8(r1), 0, 0
    lfd f31, 0xe0(r1)
    psq_l f30, 0xd8(r1), 0, 0
    lfd f30, 0xd0(r1)
    psq_l f29, 0xc8(r1), 0, 0
    lfd f29, 0xc0(r1)
    psq_l f28, 0xb8(r1), 0, 0
    lfd f28, 0xb0(r1)
    psq_l f27, 0xa8(r1), 0, 0
    lfd f27, 0xa0(r1)
    psq_l f26, 0x98(r1), 0, 0
    lfd f26, 0x90(r1)
    psq_l f25, 0x88(r1), 0, 0
    lfd f25, 0x80(r1)
    psq_l f24, 0x78(r1), 0, 0
    lfd f24, 0x70(r1)
    psq_l f23, 0x68(r1), 0, 0
    lfd f23, 0x60(r1)
    psq_l f22, 0x58(r1), 0, 0
    lfd f22, 0x50(r1)
    psq_l f21, 0x48(r1), 0, 0
    lfd f21, 0x40(r1)
    psq_l f20, 0x38(r1), 0, 0
    addi r11, r1, 0x30
    lfd f20, 0x30(r1)
    bl _restgpr_27
    lwz r0, 0xf4(r1)
    mtlr r0
    addi r1, r1, 0xf0
    blr
}

asm void fn_801D6C2C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    li r31, 0x0
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r4, lbl_80277A40(r13)
    b lbl_801D6C74
lbl_801D6C50:
    lwz r3, 0x4(r4)
    lwz r0, 0x0(r3)
    cmplw r30, r0
    beq lbl_801D6CB4
    lwz r0, 0x4(r3)
    cmpwi r0, 0x80
    bgt lbl_801D6C70
    mr r31, r4
lbl_801D6C70:
    lwz r4, 0x0(r4)
lbl_801D6C74:
    cmplwi r4, 0x0
    bne lbl_801D6C50
    li r3, 0x8
    bl HSD_Alloc
    stw r30, 0x0(r3)
    li r0, 0x80
    cmplwi r31, 0x0
    mr r4, r3
    stw r0, 0x4(r3)
    beq lbl_801D6CA8
    mr r3, r31
    bl HSD_SListAppend
    b lbl_801D6CB4
lbl_801D6CA8:
    lwz r3, lbl_80277A40(r13)
    bl HSD_SListPrepend
    stw r3, lbl_80277A40(r13)
lbl_801D6CB4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801D6CCC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    li r30, 0x0
    lwz r31, lbl_80277A40(r13)
    b lbl_801D6D34
lbl_801D6CEC:
    lwz r4, 0x4(r31)
    lwz r0, 0x0(r4)
    cmplw r3, r0
    bne lbl_801D6D2C
    mr r3, r4
    bl HSD_Free
    cmplwi r30, 0x0
    beq lbl_801D6D1C
    mr r3, r31
    bl HSD_SListRemove
    stw r3, 0x0(r30)
    b lbl_801D6D3C
lbl_801D6D1C:
    mr r3, r31
    bl HSD_SListRemove
    stw r3, lbl_80277A40(r13)
    b lbl_801D6D3C
lbl_801D6D2C:
    mr r30, r31
    lwz r31, 0x0(r31)
lbl_801D6D34:
    cmplwi r31, 0x0
    bne lbl_801D6CEC
lbl_801D6D3C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801D6D54() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stfd f31, 0xa0(r1)
    psq_st f31, 0xa8(r1), 0, 0
    stfd f30, 0x90(r1)
    psq_st f30, 0x98(r1), 0, 0
    stfd f29, 0x80(r1)
    psq_st f29, 0x88(r1), 0, 0
    stfd f28, 0x70(r1)
    psq_st f28, 0x78(r1), 0, 0
    stfd f27, 0x60(r1)
    psq_st f27, 0x68(r1), 0, 0
    addi r11, r1, 0x60
    bl _savegpr_25
    lwz r0, lbl_8027C318(r2)
    li r29, 0x3c
    lfs f31, lbl_8027C31C(r2)
    li r28, 0x1
    stw r0, 0x20(r1)
    la r30, lbl_80276F80(r13)
    lwz r27, lbl_80277A40(r13)
    b lbl_801D70F8
lbl_801D6DB0:
    lwz r3, 0x4(r27)
    lwz r12, 0x0(r3)
    mtctr r12
    bctrl
    mr r26, r3
    b lbl_801D70EC
lbl_801D6DC8:
    cmpwi r28, 0x0
    beq lbl_801D6E10
    lbz r0, 0x3(r30)
    cmplwi r0, 0x0
    beq lbl_801D6E0C
    lfs f1, lbl_8027C320(r2)
    li r3, 0x6
    fmr f2, f1
    bl fn_801D63E4
    lwz r0, lbl_80276F80(r13)
    addi r3, r1, 0x1c
    lfs f1, lbl_8027C324(r2)
    stw r0, 0x1c(r1)
    lfs f2, lbl_8027C328(r2)
    lfs f3, lbl_8027C32C(r2)
    lfs f4, lbl_8027C320(r2)
    bl fn_801D5ED8
lbl_801D6E0C:
    li r28, 0x0
lbl_801D6E10:
    lwz r0, 0x4(r26)
    cmpwi r0, 0x1
    beq lbl_801D6FCC
    bge lbl_801D6E2C
    cmpwi r0, 0x0
    bge lbl_801D6E38
    b lbl_801D70E8
lbl_801D6E2C:
    cmpwi r0, 0x3
    bge lbl_801D70E8
    b lbl_801D6F50
lbl_801D6E38:
    addic. r0, r26, 0x8
    bne lbl_801D6E48
    li r31, 0x0
    b lbl_801D6EB0
lbl_801D6E48:
    addi r3, r26, 0x8
    li r31, 0x0
    bl strlen
    li r4, 0x0
    b lbl_801D6EA8
lbl_801D6E5C:
    addi r0, r4, 0x8
    lbzx r0, r26, r0
    extsb r0, r0
    cmpwi r0, 0x5c
    beq lbl_801D6E78
    addi r31, r31, 0x1
    b lbl_801D6EA4
lbl_801D6E78:
    addi r0, r4, 0x9
    addi r4, r4, 0x1
    lbzx r0, r26, r0
    extsb r0, r0
    cmpwi r0, 0x63
    beq lbl_801D6EA0
    bge lbl_801D6EA4
    cmpwi r0, 0x43
    beq lbl_801D6EA0
    b lbl_801D6EA4
lbl_801D6EA0:
    addi r4, r4, 0x6
lbl_801D6EA4:
    addi r4, r4, 0x1
lbl_801D6EA8:
    cmpw r4, r3
    blt lbl_801D6E5C
lbl_801D6EB0:
    add r0, r29, r31
    cmpwi r0, 0x3c
    ble lbl_801D6EF8
    lfs f0, lbl_8027C31C(r2)
    li r29, 0x0
    lbz r0, 0x3(r30)
    fsubs f31, f31, f0
    cmplwi r0, 0x0
    beq lbl_801D6EF8
    lfs f4, lbl_8027C320(r2)
    addi r3, r1, 0x18
    lfs f0, lbl_8027C328(r2)
    lwz r0, lbl_80276F80(r13)
    fmsubs f2, f4, f31, f0
    lfs f1, lbl_8027C324(r2)
    stw r0, 0x18(r1)
    lfs f3, lbl_8027C32C(r2)
    bl fn_801D5ED8
lbl_801D6EF8:
    lfs f1, lbl_8027C320(r2)
    li r3, 0x6
    fmr f2, f1
    bl fn_801D63E4
    mulli r5, r29, 0xa
    lis r0, 0x4330
    lfs f0, lbl_8027C320(r2)
    addi r3, r26, 0x8
    lwz r6, 0x20(r1)
    addi r4, r1, 0x14
    xoris r5, r5, 0x8000
    stw r0, 0x28(r1)
    lfd f1, lbl_8027C348(r2)
    fmuls f2, f0, f31
    stw r5, 0x2c(r1)
    lfd f0, 0x28(r1)
    stw r6, 0x14(r1)
    fsubs f1, f0, f1
    bl fn_801D64A8
    add r29, r31, r29
    addi r29, r29, 0x2
    b lbl_801D70E8
lbl_801D6F50:
    cmpwi r29, 0x0
    beq lbl_801D6F94
    lfd f0, lbl_8027C330(r2)
    lbz r0, 0x3(r30)
    fsub f31, f31, f0
    cmplwi r0, 0x0
    frsp f31, f31
    beq lbl_801D6F94
    lfs f4, lbl_8027C328(r2)
    addi r3, r1, 0x10
    lfs f0, lbl_8027C320(r2)
    lwz r0, lbl_80276F80(r13)
    fmsubs f2, f0, f31, f4
    lfs f1, lbl_8027C324(r2)
    stw r0, 0x10(r1)
    lfs f3, lbl_8027C32C(r2)
    bl fn_801D5ED8
lbl_801D6F94:
    lfs f1, lbl_8027C320(r2)
    li r3, 0x18
    fmr f2, f1
    bl fn_801D63E4
    lfs f2, lbl_8027C320(r2)
    addi r3, r26, 0x8
    lfs f0, lbl_8027C338(r2)
    lfs f1, lbl_8027C33C(r2)
    fmadds f2, f2, f31, f0
    lfs f3, lbl_8027C340(r2)
    fmr f4, f2
    bl fn_801D67F8
    li r29, 0x3c
    b lbl_801D70E8
lbl_801D6FCC:
    mr r3, r26
    li r31, 0x0
    b lbl_801D6FE0
lbl_801D6FD8:
    add r31, r31, r0
    addi r3, r3, 0x8
lbl_801D6FE0:
    lwz r0, 0x8(r3)
    cmpwi r0, 0x0
    bgt lbl_801D6FD8
    cmpwi r31, 0x0
    ble lbl_801D70E8
    cmpwi r29, 0x0
    beq lbl_801D7038
    lfd f0, lbl_8027C330(r2)
    lbz r0, 0x3(r30)
    fsub f31, f31, f0
    cmplwi r0, 0x0
    frsp f31, f31
    beq lbl_801D7038
    lfs f4, lbl_8027C328(r2)
    addi r3, r1, 0xc
    lfs f0, lbl_8027C320(r2)
    lwz r0, lbl_80276F80(r13)
    fmsubs f2, f0, f31, f4
    lfs f1, lbl_8027C324(r2)
    stw r0, 0xc(r1)
    lfs f3, lbl_8027C32C(r2)
    bl fn_801D5ED8
lbl_801D7038:
    lfs f1, lbl_8027C320(r2)
    li r3, 0xc
    fmr f2, f1
    bl fn_801D63E4
    lfs f1, lbl_8027C320(r2)
    mr r25, r26
    lfs f0, lbl_8027C338(r2)
    xoris r31, r31, 0x8000
    lfs f27, lbl_8027C33C(r2)
    lis r29, 0x4330
    fmadds f28, f1, f31, f0
    lfs f29, lbl_8027C340(r2)
    lfd f30, lbl_8027C348(r2)
    b lbl_801D70D8
lbl_801D7070:
    stw r31, 0x2c(r1)
    xoris r4, r0, 0x8000
    lwz r0, 0xc(r25)
    fmr f1, f27
    stw r29, 0x28(r1)
    fmr f2, f28
    fmr f4, f28
    addi r3, r1, 0x8
    lfd f0, 0x28(r1)
    stw r0, 0x8(r1)
    fsubs f0, f0, f30
    lwz r0, 0x8(r25)
    stw r4, 0x34(r1)
    fdivs f6, f29, f0
    xoris r0, r0, 0x8000
    stw r29, 0x30(r1)
    lfd f0, 0x30(r1)
    stw r0, 0x3c(r1)
    stw r29, 0x38(r1)
    fsubs f3, f0, f30
    lfd f0, 0x38(r1)
    fsubs f5, f0, f30
    fmadds f27, f6, f3, f27
    fmr f3, f27
    bl fn_801D6948
    addi r25, r25, 0x8
lbl_801D70D8:
    lwz r0, 0x8(r25)
    cmpwi r0, 0x0
    bgt lbl_801D7070
    li r29, 0x3c
lbl_801D70E8:
    lwz r26, 0x0(r26)
lbl_801D70EC:
    cmplwi r26, 0x0
    bne lbl_801D6DC8
    lwz r27, 0x0(r27)
lbl_801D70F8:
    cmplwi r27, 0x0
    bne lbl_801D6DB0
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    psq_l f30, 0x98(r1), 0, 0
    lfd f30, 0x90(r1)
    psq_l f29, 0x88(r1), 0, 0
    lfd f29, 0x80(r1)
    psq_l f28, 0x78(r1), 0, 0
    lfd f28, 0x70(r1)
    psq_l f27, 0x68(r1), 0, 0
    addi r11, r1, 0x60
    lfd f27, 0x60(r1)
    bl _restgpr_25
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_801D7140() {
    nofralloc
    lis r3, lbl_8021AB80@ha
    lfsu f3, lbl_8021AB80@l(r3)
    lfs f0, lbl_80277A54(r13)
    lfs f1, 0x4(r3)
    lfs f2, 0x8(r3)
    fcmpo cr0, f0, f3
    stfs f3, lbl_80277A48(r13)
    stfs f1, lbl_80277A4C(r13)
    stfs f2, lbl_80277A50(r13)
    blt lbl_801D717C
    lwz r3, lbl_80277A60(r13)
    subi r0, r3, 0x1
    cmpwi r3, 0x0
    stw r0, lbl_80277A60(r13)
    bge lbl_801D7188
lbl_801D717C:
    li r0, 0x3c
    stfs f3, lbl_80277A54(r13)
    stw r0, lbl_80277A60(r13)
lbl_801D7188:
    lfs f0, lbl_80277A58(r13)
    fcmpo cr0, f0, f1
    blt lbl_801D71A8
    lwz r3, lbl_80277A64(r13)
    subi r0, r3, 0x1
    cmpwi r3, 0x0
    stw r0, lbl_80277A64(r13)
    bge lbl_801D71B4
lbl_801D71A8:
    li r0, 0x3c
    stfs f1, lbl_80277A58(r13)
    stw r0, lbl_80277A64(r13)
lbl_801D71B4:
    lfs f0, lbl_80277A5C(r13)
    fcmpo cr0, f0, f2
    blt lbl_801D71D4
    lwz r3, lbl_80277A68(r13)
    subi r0, r3, 0x1
    cmpwi r3, 0x0
    stw r0, lbl_80277A68(r13)
    bge lbl_801D71E0
lbl_801D71D4:
    li r0, 0x3c
    stfs f2, lbl_80277A5C(r13)
    stw r0, lbl_80277A68(r13)
lbl_801D71E0:
    lfs f0, lbl_80277A6C(r13)
    fcmpo cr0, f0, f3
    bge lbl_801D71F0
    stfs f3, lbl_80277A6C(r13)
lbl_801D71F0:
    lfs f0, lbl_80277A70(r13)
    fcmpo cr0, f0, f1
    bge lbl_801D7200
    stfs f1, lbl_80277A70(r13)
lbl_801D7200:
    lfs f0, lbl_80277A74(r13)
    fcmpo cr0, f0, f2
    bgelr
    stfs f2, lbl_80277A74(r13)
    blr
}

asm void fn_801D7214() {
    nofralloc
    lwz r0, lbl_80277A78(r13)
    stw r3, lbl_80276F88(r13)
    cmpwi r0, 0x0
    stw r4, lbl_80276F8C(r13)
    bne lbl_801D7240
    cmpwi r5, 0x0
    beq lbl_801D7240
    lfs f0, lbl_8027C350(r2)
    stfs f0, lbl_80277A6C(r13)
    stfs f0, lbl_80277A70(r13)
    stfs f0, lbl_80277A74(r13)
lbl_801D7240:
    stw r5, lbl_80277A78(r13)
    blr
}

asm void fn_801D7248() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    li r31, 0x0
    stw r30, 0x48(r1)
    stw r29, 0x44(r1)
    lwz r5, lbl_80276F88(r13)
    cmpwi r5, 0x0
    beq lbl_801D7404
    lis r3, lbl_8024D820@ha
    lwz r0, lbl_80276F98(r13)
    addi r3, r3, lbl_8024D820@l
    li r4, 0x1
    addi r11, r3, 0x8
    cmpwi r5, 0x1
    addi r6, r3, 0xc
    stw r4, 0x4(r3)
    li r9, 0x1
    stw r4, 0x8(r3)
    stw r0, 0x8(r1)
    stw r0, 0xc(r3)
    ble lbl_801D72CC
    subi r0, r5, 0x1
    li r3, 0x3
    cmpwi r0, 0x3
    bgt lbl_801D72B8
    mr r3, r0
lbl_801D72B8:
    slwi r4, r9, 3
    lwz r0, lbl_80276FA4(r13)
    stwx r3, r11, r4
    li r9, 0x2
    stwx r0, r6, r4
lbl_801D72CC:
    cmpwi r5, 0x4
    ble lbl_801D72EC
    slwi r3, r9, 3
    subi r0, r5, 0x4
    stwx r0, r11, r3
    addi r9, r9, 0x1
    lwz r0, lbl_80276F94(r13)
    stwx r0, r6, r3
lbl_801D72EC:
    lfs f4, lbl_80277A50(r13)
    lis r7, 0x4330
    lfs f0, lbl_8027C354(r2)
    xoris r8, r5, 0x8000
    lis r3, lbl_8024D820@ha
    stw r8, 0x14(r1)
    fadds f0, f0, f4
    addi r10, r3, lbl_8024D820@l
    stw r7, 0x10(r1)
    slwi r4, r9, 3
    li r5, -0x1
    lfd f7, lbl_8027C360(r2)
    fctiwz f0, f0
    lfd f1, 0x10(r1)
    stw r7, 0x20(r1)
    addi r12, r10, 0x88
    fsubs f2, f1, f7
    lfs f3, lbl_80277A4C(r13)
    stfd f0, 0x18(r1)
    addi r30, r10, 0x110
    lfs f1, lbl_80277A48(r13)
    fdivs f6, f4, f2
    lwz r3, 0x1c(r1)
    addi r29, r10, 0x198
    stw r8, 0x2c(r1)
    addi r0, r10, 0x220
    xoris r3, r3, 0x8000
    stw r3, 0x24(r1)
    li r9, 0x2
    lwz r6, lbl_80276F9C(r13)
    li r31, 0x4
    stw r7, 0x28(r1)
    lfd f2, 0x20(r1)
    lfd f0, 0x28(r1)
    stwx r5, r11, r4
    fsubs f2, f2, f7
    lfs f4, lbl_8027C358(r2)
    fsubs f0, f0, f7
    lwz r5, lbl_80276FA0(r13)
    lwz r4, lbl_80276F90(r13)
    fdivs f5, f2, f0
    lwz r3, 0x8(r1)
    stw r8, 0x34(r1)
    stw r7, 0x30(r1)
    lfd f0, 0x30(r1)
    stw r8, 0x3c(r1)
    stw r7, 0x38(r1)
    fsubs f2, f0, f7
    lfd f0, 0x38(r1)
    fdivs f2, f3, f2
    stw r12, 0x0(r10)
    stw r9, 0x8c(r10)
    stfs f6, 0x90(r10)
    stw r6, 0x94(r10)
    stfs f5, 0x98(r10)
    fsubs f0, f0, f7
    stw r5, 0x9c(r10)
    stfs f4, 0xa0(r10)
    fdivs f0, f1, f0
    stw r30, 0x88(r10)
    stw r9, 0x114(r10)
    stfs f2, 0x118(r10)
    stw r4, 0x11c(r10)
    stfs f4, 0x120(r10)
    stw r29, 0x110(r10)
    stw r9, 0x19c(r10)
    stfs f0, 0x1a0(r10)
    stw r3, 0x1a4(r10)
    stfs f4, 0x1a8(r10)
    stw r0, 0x198(r10)
lbl_801D7404:
    lwz r0, lbl_80276F8C(r13)
    cmpwi r0, 0x0
    beq lbl_801D74CC
    lis r4, lbl_8024D820@ha
    li r0, 0x0
    addi r5, r4, lbl_8024D820@l
    lis r3, lbl_8021B988@ha
    mulli r6, r31, 0x88
    lfs f1, lbl_80277A48(r13)
    addi r30, r5, 0x4
    lfs f2, lbl_80277A4C(r13)
    lfs f3, lbl_80277A50(r13)
    addi r4, r3, lbl_8021B988@l
    add r29, r5, r6
    stwx r0, r30, r6
    lfs f4, lbl_80277A54(r13)
    addi r3, r29, 0x8
    lfs f5, lbl_80277A58(r13)
    lfs f6, lbl_80277A5C(r13)
    crset 6
    bl sprintf
    addi r3, r31, 0x1
    lwz r0, lbl_80277A78(r13)
    mulli r5, r3, 0x88
    addi r31, r31, 0x1
    lis r3, lbl_8024D820@ha
    cmpwi r0, 0x0
    addi r4, r3, lbl_8024D820@l
    add r0, r4, r5
    stw r0, 0x0(r29)
    beq lbl_801D74CC
    mulli r5, r31, 0x88
    li r0, 0x0
    lis r3, lbl_8021B9E0@ha
    lfs f1, lbl_80277A6C(r13)
    lfs f2, lbl_80277A70(r13)
    add r29, r4, r5
    addi r4, r3, lbl_8021B9E0@l
    stwx r0, r30, r5
    lfs f3, lbl_80277A74(r13)
    addi r3, r29, 0x8
    crset 6
    bl sprintf
    addi r0, r31, 0x1
    lis r3, lbl_8024D820@ha
    mulli r4, r0, 0x88
    addi r31, r31, 0x1
    addi r0, r3, lbl_8024D820@l
    add r0, r0, r4
    stw r0, 0x0(r29)
lbl_801D74CC:
    cmpwi r31, 0x0
    bne lbl_801D74DC
    li r3, 0x0
    b lbl_801D74F4
lbl_801D74DC:
    mulli r0, r31, 0x88
    lis r3, lbl_8024D820@ha
    li r5, 0x0
    addi r3, r3, lbl_8024D820@l
    add r4, r3, r0
    stw r5, -0x88(r4)
lbl_801D74F4:
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    lwz r29, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

#else
/* RKO (02/10/26 14:25) — T5.47: C del port de la lista de callbacks de depuración (HSD_SList en lbl_80277A40 de
 * elementos {función, prioridad 0x80} reservados con HSD_Alloc) y del estado de la consola de depuración
 * (fn_801D7214). Las primitivas que dibujan con GX quedan para F7. */
#include "sysdolphin/mobj.h" /* HSD_SList */
#include "guest/ppcfp.h"

typedef struct DISC_STRUCT DbgCb {
    u32 fn;   /* 0x0 dirección de consola de la función (GFN) */
    s32 prio; /* 0x4 siempre 0x80 */
} DbgCb;
GMEM_ASSERT_SIZE(DbgCb, 0x8);

extern gu32 lbl_80277A40;                         /* HSD_SList de DbgCb */
extern gs32 lbl_80276F88, lbl_80276F8C;           /* parámetros de fn_801D7214 */
extern gs32 lbl_80277A78;                         /* activa */
extern gf32 lbl_80277A6C, lbl_80277A70, lbl_80277A74;
extern gf32 lbl_8027C350;                         /* 0.0 */
void* HSD_Alloc(u32 size);
void HSD_Free(void* p);
HSD_SList* HSD_SListAppend(HSD_SList* list, void* data);
HSD_SList* HSD_SListPrepend(HSD_SList* list, void* data);
void fn_801D6C2C(void* fn);
void fn_801D6CCC(void* fn);
void fn_801D7214(int a, int b, int c);

/* añadir fn (si no está) detrás del último elemento de prioridad <= 0x80; sin ninguno, al principio */
void fn_801D6C2C(void* fn) {
    HSD_SList* node;
    HSD_SList* after = NULL;
    DbgCb* e;

    for (node = DP(HSD_SList, lbl_80277A40.v); node != NULL; node = DP(HSD_SList, node->next)) {
        DbgCb* d = DP(DbgCb, node->data);

        if (GA_RAW(fn) == d->fn) return;
        if (d->prio <= 0x80) after = node;
    }
    e = (DbgCb*)HSD_Alloc(8);
    e->fn = GA_RAW(fn);
    e->prio = 0x80;
    if (after != NULL) {
        HSD_SListAppend(after, (void*)e);
    } else {
        DP_SET(lbl_80277A40.v, HSD_SListPrepend(DP(HSD_SList, lbl_80277A40.v), (void*)e));
    }
}

/* quitar fn de la lista (libera el elemento y el nodo) */
void fn_801D6CCC(void* fn) {
    HSD_SList* prev = NULL;
    HSD_SList* node;

    for (node = DP(HSD_SList, lbl_80277A40.v); node != NULL; prev = node, node = DP(HSD_SList, node->next)) {
        DbgCb* d = DP(DbgCb, node->data);

        if (GA_RAW(fn) == d->fn) {
            HSD_Free((void*)d);
            if (prev != NULL) {
                DP_SET(prev->next, HSD_SListRemove(node));
            } else {
                DP_SET(lbl_80277A40.v, HSD_SListRemove(node));
            }
            return;
        }
    }
}

/* parámetros de la consola de depuración; al activarla (c pasa de 0 a != 0) se pone a 0 su desplazamiento */
void fn_801D7214(int a, int b, int c) {
    s32 old = lbl_80277A78.v;

    lbl_80276F88.v = a;
    lbl_80276F8C.v = b;
    if (old == 0 && c != 0) {
        f32 z = lbl_8027C350.v;

        lbl_80277A6C.v = z;
        lbl_80277A70.v = z;
        lbl_80277A74.v = z;
    }
    lbl_80277A78.v = c;
}

/* RKO (02/10/26 14:27) — T5.47: medidor de la consola de depuración: copia los tres valores actuales (lbl_8021AB80) y lleva por
 * cada uno un pico que se mantiene 0x3C llamadas (se rehace al superarlo o al agotarse su contador) y el máximo
 * absoluto. Comparaciones como el asm: fcmpo + blt/bge solo mira «menor», así que con NaN no se rehace nada. */
extern gf32 lbl_8021AB80[3];                      /* valores actuales */
extern gf32 lbl_80277A48, lbl_80277A4C, lbl_80277A50; /* copia */
extern gf32 lbl_80277A54, lbl_80277A58, lbl_80277A5C; /* picos */
extern gs32 lbl_80277A60, lbl_80277A64, lbl_80277A68; /* contadores de los picos */
void fn_801D7140(void);

static void dbg_peak(gf32* peak, gs32* timer, f32 v) {
    if (!(peak->v < v)) {
        s32 t = timer->v;

        timer->v = (s32)((u32)t - 1);
        if (t >= 0) return;
    }
    peak->v = v;
    timer->v = 0x3C;
}

void fn_801D7140(void) {
    f32 a = lbl_8021AB80[0].v, b = lbl_8021AB80[1].v, c = lbl_8021AB80[2].v;

    lbl_80277A48.v = a;
    lbl_80277A4C.v = b;
    lbl_80277A50.v = c;
    dbg_peak(&lbl_80277A54, &lbl_80277A60, a);
    dbg_peak(&lbl_80277A58, &lbl_80277A64, b);
    dbg_peak(&lbl_80277A5C, &lbl_80277A68, c);
    if (lbl_80277A6C.v < a) lbl_80277A6C.v = a;
    if (lbl_80277A70.v < b) lbl_80277A70.v = b;
    if (lbl_80277A74.v < c) lbl_80277A74.v = c;
}

/* RKO (02/10/26 14:44) — T5.47: callback de la consola de depuración (lo registra m_frame con fn_801D6C2C y lo llama
 * fn_801D6D54, que usa el puntero devuelto): rellena la lista de entradas de 0x88 B de lbl_8024D820 (siguiente, tipo y
 * datos). Con lbl_80276F88 = a != 0: una de tipo 1 (tramos {cuenta, color} hasta -1: 1 verde, min(a - 1, 3) amarillo,
 * a - 4 rojo) y tres de tipo 2 (barras valor/a + color hasta -1.0) con los valores del medidor; con lbl_80276F8C, una o
 * dos de tipo 0 con el texto (sprintf). Devuelve la primera entrada o NULL. En el DOL devuelve r3: en el port, void*
 * (m_frame.c lo declara void, solo para GFNP). */
extern u8 lbl_8024D820[];                         /* 6 entradas de 0x88 B */
extern gu32 lbl_80276F90, lbl_80276F94, lbl_80276F98, lbl_80276F9C, lbl_80276FA0, lbl_80276FA4; /* colores RGBA */
extern gf32 lbl_8027C354;                         /* 0.9999 */
extern gf32 lbl_8027C358;                         /* -1.0: fin de las barras */
extern char lbl_8021B988[], lbl_8021B9E0[];       /* formatos "%2.3f" con colores \\c */
/* RKO (22/10/26 11:00) — T5.73: el sprintf de MSL (port/src/os/osreport.c), no el del host (ADR 005) */
int msl_sprintf(char* s, const char* fmt, ...);
void* fn_801D7248(void);

#define DBG_S32(e, o) (((gs32*)((e) + (o)))->v)
#define DBG_U32(e, o) (((gu32*)((e) + (o)))->v)
#define DBG_F32(e, o) (((gf32*)((e) + (o)))->v)

void* fn_801D7248(void) {
    u8* b = lbl_8024D820;
    s32 a = lbl_80276F88.v;
    s32 n = 0;
    u8* e;

    if (a != 0) {
        u32 green = lbl_80276F98.v;
        s32 k = 1, iv;
        f32 fa;

        DBG_S32(b, 0x4) = 1;
        DBG_S32(b, 0x8) = 1;
        DBG_U32(b, 0xC) = green;
        if (a > 1) {
            DBG_S32(b, 0x10) = a - 1 > 3 ? 3 : a - 1;
            DBG_U32(b, 0x14) = lbl_80276FA4.v;
            k = 2;
        }
        if (a > 4) {
            DBG_S32(b, 0x8 + 8 * k) = a - 4;
            DBG_U32(b, 0xC + 8 * k) = lbl_80276F94.v;
            k++;
        }
        DBG_S32(b, 0x8 + 8 * k) = -1;
        fa = (f32)a;
        iv = PPC_FCTIWZ((f32)(lbl_8027C354.v + lbl_80277A50.v));
        DBG_U32(b, 0x0) = GADDR(b + 0x88);
        DBG_S32(b, 0x8C) = 2;
        DBG_F32(b, 0x90) = lbl_80277A50.v / fa;
        DBG_U32(b, 0x94) = lbl_80276F9C.v;
        DBG_F32(b, 0x98) = (f32)iv / fa;
        DBG_U32(b, 0x9C) = lbl_80276FA0.v;
        DBG_F32(b, 0xA0) = lbl_8027C358.v;
        DBG_U32(b, 0x88) = GADDR(b + 0x110);
        DBG_S32(b, 0x114) = 2;
        DBG_F32(b, 0x118) = lbl_80277A4C.v / fa;
        DBG_U32(b, 0x11C) = lbl_80276F90.v;
        DBG_F32(b, 0x120) = lbl_8027C358.v;
        DBG_U32(b, 0x110) = GADDR(b + 0x198);
        DBG_S32(b, 0x19C) = 2;
        DBG_F32(b, 0x1A0) = lbl_80277A48.v / fa;
        DBG_U32(b, 0x1A4) = green;
        DBG_F32(b, 0x1A8) = lbl_8027C358.v;
        DBG_U32(b, 0x198) = GADDR(b + 0x220);
        n = 4;
    }
    if (lbl_80276F8C.v != 0) {
        e = b + (u32)n * 0x88u;
        DBG_S32(e, 0x4) = 0;
        msl_sprintf((char*)(e + 8), lbl_8021B988, (f64)lbl_80277A48.v, (f64)lbl_80277A4C.v, (f64)lbl_80277A50.v,
                (f64)lbl_80277A54.v, (f64)lbl_80277A58.v, (f64)lbl_80277A5C.v);
        n++;
        DBG_U32(e, 0x0) = GADDR(b + (u32)n * 0x88u);
        if (lbl_80277A78.v != 0) {
            e = b + (u32)n * 0x88u;
            DBG_S32(e, 0x4) = 0;
            msl_sprintf((char*)(e + 8), lbl_8021B9E0, (f64)lbl_80277A6C.v, (f64)lbl_80277A70.v, (f64)lbl_80277A74.v);
            n++;
            DBG_U32(e, 0x0) = GADDR(b + (u32)n * 0x88u);
        }
    }
    if (n == 0) return NULL;
    DBG_U32(b + (u32)(n - 1) * 0x88u, 0x0) = 0;
    return b;
}

/* RKO (16/11/26 17:27) — T8.6 (B): las 7 primitivas de dibujo de la consola de depuración (decisión 7 de T8.0), desde el asm. Solo las
 * alcanza fn_80011A58 (m_frame.c) con la bandera 0x40 de lbl_802233A8+4, que puede venir de una partida cargada. Escriben en la FIFO de
 * GX (GXWGFifo en la consola, gx_fifo en el port) vértices de posición f32 x, y (formato 0: atributo 9 con 2 componentes) y color RGBA8
 * directo (atributo 0xB), con el estado de fn_801D63E4. Las cuentas en coma flotante, con ppcfp.h y en el orden de frA del asm. */
#include <math.h>
#include <string.h>
#include "guest/gxfifo.h"
void GXBegin(int type, int vtxfmt, u16 nverts);
void GXSetCurrentMtx(u32 id);
void GXLoadPosMtxImm(f32 mtx[3][4], u32 id);
void GXSetVtxAttrFmt(int vtxfmt, int attr, int cnt, int type, u8 frac);
void GXSetVtxDesc(int attr, int type);
void HSD_ClearVtxDesc(void);
void* HSD_CObjGetCurrent(void);
void HSD_CObjGetViewingMtx(void* cobj, f32 mtx[3][4]);
void HSD_StateSetLineWidth(u8 width, int unit);
void HSD_StateSetPointSize(u8 size, s32 fmt);
void HSD_SetupRenderMode(u32 mode);
void HSD_StateSetCullMode(s32 mode);

extern gf32 lbl_80276F70;                         /* ancho de un carácter (12.0) */
extern gf32 lbl_80276F74;                         /* alto de un carácter (12.0) */
extern gu8 lbl_80276F78;                          /* grosor de línea (u8) */
extern gu32 lbl_80276F80;                         /* color del fondo de las líneas (RGBA); con alfa 0, sin fondo */
extern u8 lbl_8021B720[];                         /* glifos: 13 B por carácter, segmentos de 2 B (x0y0, x1y1 en nibbles) hasta 0xFF */
extern const gf64 lbl_8027C2C8, lbl_8027C2D0, lbl_8027C2D8; /* 0.3, 0.9, 0.7 */
extern const gf32 lbl_8027C2E0;                   /* 0.11: un paso de la rejilla del glifo */
extern const gf64 lbl_8027C2F0;                   /* 0.0 */
extern const gf32 lbl_8027C2F8;                   /* 0.0 */
extern const gf64 lbl_8027C300, lbl_8027C308;     /* 0.5, 3.0 (la raíz en línea de MSL) */
extern const gf32 lbl_8027C310, lbl_8027C314;     /* 6.0, 4.0: marcas largas y cortas */
extern const gu32 lbl_8027C318;                   /* 0xFFFFFFFF: el color del texto al empezar cada línea */
extern const gf32 lbl_8027C31C, lbl_8027C320, lbl_8027C324, lbl_8027C328, lbl_8027C32C; /* 1, 10, -10, 5, 620 */
extern const gf64 lbl_8027C330;                   /* 0.5 */
extern const gf32 lbl_8027C338, lbl_8027C33C, lbl_8027C340; /* 2, 0, 600 */

void fn_801D5ED8(u8* color, f32 x, f32 y, f32 w, f32 h);
f32 fn_801D600C(s32 c, f32 x, f32 y, u8* color);
void fn_801D63E4(s32 width, f32 w, f32 h);
s32 fn_801D64A8(char* s, f32 x, f32 y, u8* color);
void fn_801D67F8(u8* bars, f32 x0, f32 y0, f32 x1, f32 y1);
void fn_801D6948(u8* color, f32 x0, f32 y0, f32 x1, f32 y1, f32 n);
void fn_801D6D54(void);

/* un vértice: posición y los 4 bytes del color (releídos en cada vértice, como el asm) */
static void dbx_vtx(f32 x, f32 y, const u8* color) {
    gxfifo_f32(x);
    gxfifo_f32(y);
    gxfifo_u8(color[0]);
    gxfifo_u8(color[1]);
    gxfifo_u8(color[2]);
    gxfifo_u8(color[3]);
}

/* rectángulo (GX_QUADS) de (x, y) a (x + w, y + h) */
void fn_801D5ED8(u8* color, f32 x, f32 y, f32 w, f32 h) {
    f32 x1, y1;

    GXBegin(0x80, 0, 4);
    x1 = PPC_FADDS(x, w);
    y1 = PPC_FADDS(y, h);
    dbx_vtx(x, y, color);
    dbx_vtx(x1, y, color);
    dbx_vtx(x1, y1, color);
    dbx_vtx(x, y1, color);
}

/* un carácter en (x, y) con el tamaño de fn_801D63E4; devuelve el ancho (lbl_80276F70). Dígitos y letras (sin distinguir mayúsculas)
 * son los glifos 0-35; - _ ~ > / ( ) , < + $ los 36-46; «.» es un punto y «:» dos; lo demás (también «*», «;», «=») no dibuja nada */
f32 fn_801D600C(s32 c, f32 x, f32 y, u8* color) {
    s32 g;

    if (c >= '0' && c <= '9') {
        g = c - 0x30;
    } else if (c >= 'A' && c <= 'Z') {
        g = c - 0x37;
    } else if (c >= 'a' && c <= 'z') {
        g = c - 0x57;
    } else {
        switch (c) {
        case '-': g = 0x24; break;
        case '_': g = 0x25; break;
        case '~': g = 0x26; break;
        case '>': g = 0x27; break;
        case '/': g = 0x28; break;
        case '(': g = 0x29; break;
        case ')': g = 0x2A; break;
        case ',': g = 0x2B; break;
        case '<': g = 0x2C; break;
        case '+': g = 0x2D; break;
        case '$': g = 0x2E; break;
        case '.': {
            f32 w = lbl_80276F70.v;

            GXBegin(0xB8, 0, 1);
            gxfifo_f32(PPC_FRSP(PPC_FMADD(lbl_8027C2C8.v, w, x)));
            gxfifo_f32(PPC_FRSP(PPC_FMADD(lbl_8027C2D0.v, lbl_80276F74.v, y)));
            gxfifo_u8(color[0]);
            gxfifo_u8(color[1]);
            gxfifo_u8(color[2]);
            gxfifo_u8(color[3]);
            return w;
        }
        case ':': {
            f32 w = lbl_80276F70.v;
            f32 h, px, py0, py1;

            GXBegin(0xB8, 0, 2);
            px = PPC_FRSP(PPC_FMADD(lbl_8027C2C8.v, w, x));
            h = lbl_80276F74.v;
            py0 = PPC_FRSP(PPC_FMADD(lbl_8027C2C8.v, h, y));
            py1 = PPC_FRSP(PPC_FMADD(lbl_8027C2D8.v, h, y));
            dbx_vtx(px, py0, color);
            dbx_vtx(px, py1, color);
            return w;
        }
        default:
            return lbl_80276F70.v;
        }
    }
    {
        const u8* p = lbl_8021B720 + g * 0xD;
        f32 paso = lbl_8027C2E0.v;
        s32 n = 0;

        while (n < 0x29 && p[0] != 0xFF) {  /* hasta 21 segmentos: puede seguir por los bytes del glifo siguiente, como el asm */
            u8 a = p[0], b = p[1];
            f32 w, h, x0, y0, x1, y1;

            n += 2;
            p += 2;
            GXBegin(0xA8, 0, 2);
            w = lbl_80276F70.v;
            x0 = PPC_FMADDS(w, PPC_FMULS(paso, (f32)(a >> 4)), x);
            h = lbl_80276F74.v;
            y0 = PPC_FMADDS(h, PPC_FMULS(paso, (f32)(a & 0xF)), y);
            x1 = PPC_FMADDS(w, PPC_FMULS(paso, (f32)(b >> 4)), x);
            y1 = PPC_FMADDS(h, PPC_FMULS(paso, (f32)(b & 0xF)), y);
            dbx_vtx(x0, y0, color);
            dbx_vtx(x1, y1, color);
        }
    }
    return lbl_80276F70.v;
}

/* estado de GX para el texto y las barras: tamaño de carácter (w, h), grosor (u8), matriz de vista de la cámara actual, modo de
 * render 0x68000002, formato 0 (posición f32 xy, color RGBA8) con los dos atributos directos y sin descarte de caras */
void fn_801D63E4(s32 width, f32 w, f32 h) {
    gf32 m[12];

    lbl_80276F70.v = w;
    lbl_80276F74.v = h;
    lbl_80276F78.v = (u8)width;
    HSD_ClearVtxDesc();
    GXSetCurrentMtx(0);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (f32 (*)[4])m);
    GXLoadPosMtxImm((f32 (*)[4])m, 0);
    HSD_StateSetLineWidth(lbl_80276F78.v, 5);
    HSD_StateSetPointSize((u8)(lbl_80276F78.v << 1), 5);
    HSD_SetupRenderMode(0x68000002);
    GXSetVtxAttrFmt(0, 9, 0, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    HSD_StateSetCullMode(0);
}

/* un dígito de «\cRRGGBB» como el asm: '0'-'9' dan 0 (el asm resta 0x30 solo a los bytes 0-9, que dan negativos), 'A'-'F' y 'a'-'f' su
 * valor, lo demás 0 */
static s32 dbx_hex(u8 c) {
    if (c < 0xA) return (s32)c - 0x30;
    if (c < 0x41) return 0;
    if (c < 0x47) return (s32)c - 0x37;
    if (c < 0x61) return 0;
    if (c < 0x67) return (s32)c - 0x57;
    return 0;
}

/* el texto s en (x, y) con el color color (u8[4], que «\cRRGGBB» cambia en el sitio, con alfa 0xFF; la barra seguida de otra cosa se
 * salta los dos caracteres); devuelve la x final truncada (fctiwz; con s NULL, la de entrada). Una barra al final hace que el asm lea el
 * byte siguiente al NUL: igual aquí */
s32 fn_801D64A8(char* s, f32 x, f32 y, u8* color) {
    s32 i;

    if (s == NULL) return PPC_FCTIWZ(x);
    for (i = 0; (s8)s[i] != 0; i++) {
        s8 c = (s8)s[i];

        if (c != '\\') {
            gu32 cc;

            cc.v = ((gu32*)color)->v;
            x = PPC_FADDS(x, fn_801D600C((s8)s[i], x, y, (u8*)&cc));
        } else {
            s8 d;

            i++;
            d = (s8)s[i];
            if (d == 'c' || d == 'C') {
                const u8* p = (const u8*)s + i;
                s32 lo;

                lo = dbx_hex(p[2]);
                color[0] = (u8)(lo + dbx_hex(p[1]) * 16);
                lo = dbx_hex(p[4]);
                color[1] = (u8)(lo + dbx_hex(p[3]) * 16);
                lo = dbx_hex(p[6]);
                color[2] = (u8)(lo + dbx_hex(p[5]) * 16);
                color[3] = 0xFF;
                i += 6;
            }
        }
    }
    return PPC_FCTIWZ(x);
}

/* barras de {f32 fracción, u32 color} hasta una fracción < 0 (con NaN sigue): cada una, un segmento desde el final de la anterior hasta
 * (x0, y0) + fracción·(x1 - x0, y1 - y0) */
void fn_801D67F8(u8* bars, f32 x0, f32 y0, f32 x1, f32 y1) {
    f32 cx, cy, dx, dy;
    u8* p = bars;

    if (p == NULL) return;
    cx = x0;
    cy = y0;
    dx = PPC_FSUBS(x1, x0);
    dy = PPC_FSUBS(y1, y0);
    for (;;) {
        f32 v = ((gf32*)p)->v;
        gu32 col;

        col.v = ((gu32*)(p + 4))->v;
        p += 8;
        if ((f64)v < lbl_8027C2F0.v) break;
        GXBegin(0xA8, 0, 2);
        dbx_vtx(cx, cy, (const u8*)&col);
        cx = PPC_FRSP(PPC_FMADD(v, dx, x0));
        cy = PPC_FRSP(PPC_FMADD(v, dy, y0));
        dbx_vtx(cx, cy, (const u8*)&col);
    }
}

/* una regla de (x0, y0) a (x1, y1) y n + 1 marcas perpendiculares (largas cada 5, de 6; cortas de 4) cada 1/n del recorrido; la
 * longitud, con la raíz en línea de MSL (frsqrte y 3 pasos de Newton en doble; con longitud² ≤ 0 o NaN, sin raíz) */
void fn_801D6948(u8* color, f32 x0, f32 y0, f32 x1, f32 y1, f32 n) {
    f32 dy = PPC_FSUBS(y1, y0);
    f32 dx = PPC_FSUBS(x1, x0);
    f32 len = PPC_FMADDS(dx, dx, PPC_FMULS(dy, dy));
    f32 nx, ny, lx, ly, cx, cy, sx, sy, x, y;
    s32 i;

    if (len > lbl_8027C2F8.v) {
        f64 half = lbl_8027C300.v, three = lbl_8027C308.v;
        f64 r = PPC_FRSQRTE(len), t;
        int k;

        for (k = 0; k < 3; k++) {
            t = r * r;
            r = half * r;
            t = PPC_FMSUB(len, t, three);
            t = isnan(t) ? t : -t;  /* fnmsub no cambia el signo de un NaN */
            r = r * t;
        }
        len = PPC_FRSP((f64)len * r);
    }
    ny = PPC_FDIVS(-dy, len);
    nx = PPC_FDIVS(-dx, len);
    GXBegin(0xA8, 0, 2);
    x = x0;
    y = y0;
    sx = PPC_FDIVS(dx, n);
    sy = PPC_FDIVS(dy, n);
    lx = PPC_FMULS(lbl_8027C310.v, ny);
    ly = PPC_FMULS(lbl_8027C310.v, nx);
    cy = PPC_FMULS(lbl_8027C314.v, nx);
    cx = PPC_FMULS(lbl_8027C314.v, ny);
    dbx_vtx(x0, y0, color);
    dbx_vtx(x1, y1, color);
    for (i = 0; (f32)i <= n; i++) {     /* fcmpo + cror: con NaN no entra */
        GXBegin(0xA8, 0, 2);
        dbx_vtx(x, y, color);
        if (i % 5 == 0) {
            gxfifo_f32(PPC_FADDS(x, lx));
            gxfifo_f32(PPC_FADDS(y, ly));
        } else {
            gxfifo_f32(PPC_FADDS(x, cx));
            gxfifo_f32(PPC_FADDS(y, cy));
        }
        x = PPC_FADDS(x, sx);
        y = PPC_FADDS(y, sy);
        gxfifo_u8(color[0]);
        gxfifo_u8(color[1]);
        gxfifo_u8(color[2]);
        gxfifo_u8(color[3]);
    }
}

/* la consola de depuración: para cada callback de la lista lbl_80277A40 (fn_801D6C2C), sus entradas (siguiente +0, tipo +4, datos +8):
 * 0 = una línea de texto (salta de línea si no cabe en 60 columnas), 1 = una regla por tramos {cuenta, color} hasta cuenta ≤ 0 (600
 * unidades repartidas por la cuenta total), 2 = barras {fracción, color} (fn_801D67F8). Con alfa ≠ 0 en lbl_80276F80, una banda de fondo
 * de 620 al principio y en cada línea nueva (alto 10 con texto, 5 con barras). La y baja de 1 en 1 (texto) o de 0,5 en 0,5 (barras) en
 * unidades de 10. El callback recibe en el asm r3 = su elemento de la lista; los del juego (fn_80011EEC, fn_801D7248) no lo leen */
void fn_801D6D54(void) {
    s32 col = 0x3C;                     /* columna del texto (r29) */
    f32 fila = lbl_8027C31C.v;          /* 1.0 */
    s32 primera = 1;
    gu32 blanco;
    u8* fondo = (u8*)&lbl_80276F80;
    HSD_SList* node;

    blanco.v = lbl_8027C318.v;
    for (node = DP(HSD_SList, lbl_80277A40.v); node != NULL; node = DP(HSD_SList, node->next)) {
        DbgCb* d = DP(DbgCb, node->data);
        u8* e = (u8*)GFNCALL(void* (*)(void), d->fn)();

        for (; e != NULL; e = DP(u8, DBG_U32(e, 0x0))) {
            if (primera) {
                if (fondo[3] != 0) {
                    gu32 c;

                    fn_801D63E4(6, lbl_8027C320.v, lbl_8027C320.v);
                    c.v = lbl_80276F80.v;
                    fn_801D5ED8((u8*)&c, lbl_8027C324.v, lbl_8027C328.v, lbl_8027C32C.v, lbl_8027C320.v);
                }
                primera = 0;
            }
            switch (DBG_S32(e, 0x4)) {
            case 0: {
                s32 vis = 0;
                gu32 c;

                if (GADDR(e) + 8 != 0) {
                    s32 len = (s32)strlen((char*)e + 8);
                    s32 j;

                    for (j = 0; j < len; j++) {
                        if ((s8)e[8 + j] != '\\') {
                            vis++;
                        } else {
                            s8 k;

                            j++;
                            k = (s8)e[8 + j];
                            if (k == 'c' || k == 'C') j += 6;
                        }
                    }
                }
                if (col + vis > 0x3C) {
                    col = 0;
                    fila = PPC_FSUBS(fila, lbl_8027C31C.v);
                    if (fondo[3] != 0) {
                        c.v = lbl_80276F80.v;
                        fn_801D5ED8((u8*)&c, lbl_8027C324.v, PPC_FMSUBS(lbl_8027C320.v, fila, lbl_8027C328.v), lbl_8027C32C.v,
                                    lbl_8027C320.v);
                    }
                }
                fn_801D63E4(6, lbl_8027C320.v, lbl_8027C320.v);
                c.v = blanco.v;
                fn_801D64A8((char*)e + 8, (f32)(col * 0xA), PPC_FMULS(lbl_8027C320.v, fila), (u8*)&c);
                col = vis + col + 2;
                break;
            }
            case 1: {
                s32 total = 0;
                u8* p;
                gu32 c;

                for (p = e; DBG_S32(p, 0x8) > 0; p += 8) total += DBG_S32(p, 0x8);
                if (total <= 0) break;
                if (col != 0) {
                    fila = PPC_FRSP((f64)fila - lbl_8027C330.v);
                    if (fondo[3] != 0) {
                        c.v = lbl_80276F80.v;
                        fn_801D5ED8((u8*)&c, lbl_8027C324.v, PPC_FMSUBS(lbl_8027C320.v, fila, lbl_8027C328.v), lbl_8027C32C.v,
                                    lbl_8027C328.v);
                    }
                }
                fn_801D63E4(0xC, lbl_8027C320.v, lbl_8027C320.v);
                {
                    f32 x = lbl_8027C33C.v;
                    f32 y = PPC_FMADDS(lbl_8027C320.v, fila, lbl_8027C338.v);

                    for (p = e; DBG_S32(p, 0x8) > 0; p += 8) {
                        f32 xa = x;
                        f32 k = PPC_FDIVS(lbl_8027C340.v, (f32)total);
                        f32 cnt = (f32)DBG_S32(p, 0x8);

                        c.v = DBG_U32(p, 0xC);
                        x = PPC_FMADDS(k, cnt, x);
                        fn_801D6948((u8*)&c, xa, y, x, y, cnt);
                    }
                }
                col = 0x3C;
                break;
            }
            case 2: {
                gu32 c;
                f32 y;

                if (col != 0) {
                    fila = PPC_FRSP((f64)fila - lbl_8027C330.v);
                    if (fondo[3] != 0) {
                        c.v = lbl_80276F80.v;
                        fn_801D5ED8((u8*)&c, lbl_8027C324.v, PPC_FMSUBS(lbl_8027C320.v, fila, lbl_8027C328.v), lbl_8027C32C.v,
                                    lbl_8027C328.v);
                    }
                }
                fn_801D63E4(0x18, lbl_8027C320.v, lbl_8027C320.v);
                y = PPC_FMADDS(lbl_8027C320.v, fila, lbl_8027C338.v);
                fn_801D67F8(e + 8, lbl_8027C33C.v, y, lbl_8027C340.v, y);
                col = 0x3C;
                break;
            }
            default:
                break;
            }
        }
    }
}
#endif
