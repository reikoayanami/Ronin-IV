/* RKO (27/09/26 15:29) — T5.38: trozo sin nombre (0x8000D7C8-0x8000E000, G4NJDA; entre m_boot.c y slib_res.c): líneas de depuración (lista en lbl_802229E0; fn_8000DEEC la dibuja con GX si hay entradas). En el DOL, su asm original; en el port, C. */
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
void HSD_CObjGetCurrent();
void HSD_CObjGetViewingMtx();
void HSD_ClearVtxDesc();
void HSD_SetupRenderMode();
void HSD_StateSetLineWidth();
void HSD_StateSetPointSize();
extern u8 jumptable_80205F8C[];
extern u8 lbl_80205CE0[];
extern u8 lbl_80205F6C[];
extern u8 lbl_802229E0[];
extern u8 lbl_80276FE0[4];
extern u8 lbl_80276FE4[4];
extern u8 lbl_80276FE8[4];
extern u8 lbl_80276FEC[4];
extern const gf64 lbl_80277CA0;
extern const gf64 lbl_80277CA8;
extern const gf64 lbl_80277CB0;
extern const gf64 lbl_80277CB8;
extern const gf64 lbl_80277CC0;
extern const gf32 lbl_80277CC8;
extern const gf64 lbl_80277CD0;
extern const gf32 lbl_80277CD8;
extern const gf32 lbl_80277CDC;
void fn_8000D7C8();
void fn_8000DA04();
void fn_8000DA64();
void fn_8000DE08();
void fn_8000DEC4();
void fn_8000DEEC();

asm void fn_8000D7C8() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stmw r25, 0x24(r1)
    mr. r27, r3
    mr r28, r4
    mr r29, r5
    bne lbl_8000D804
    lis r3, lbl_802229E0@ha
    addi r3, r3, lbl_802229E0@l
    lfs f0, 0x18(r3)
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r3, 0x14(r1)
    b lbl_8000D9F0
lbl_8000D804:
    lis r3, lbl_802229E0@ha
    li r30, 0x0
    addi r31, r3, lbl_802229E0@l
    b lbl_8000D9D4
lbl_8000D814:
    extsb r0, r3
    cmpwi r0, 0x23
    beq lbl_8000D83C
    bge lbl_8000D830
    cmpwi r0, 0xa
    beq lbl_8000D8C0
    b lbl_8000D998
lbl_8000D830:
    cmpwi r0, 0x5c
    beq lbl_8000D8DC
    b lbl_8000D998
lbl_8000D83C:
    addi r30, r30, 0x1
    lbzx r0, r27, r30
    extsb r0, r0
    cmpwi r0, 0x73
    beq lbl_8000D884
    bge lbl_8000D8A8
    cmpwi r0, 0x6c
    beq lbl_8000D860
    b lbl_8000D8A8
lbl_8000D860:
    lfs f3, lbl_80276FEC(r13)
    lfs f2, lbl_80276FE8(r13)
    lfs f1, lbl_80276FE4(r13)
    lfs f0, lbl_80276FE0(r13)
    stfs f3, 0x18(r31)
    stfs f2, 0x1c(r31)
    stfs f1, 0x20(r31)
    stfs f0, 0x24(r31)
    b lbl_8000D9D0
lbl_8000D884:
    lfs f3, 0x18(r31)
    lfs f2, 0x1c(r31)
    lfs f1, 0x20(r31)
    lfs f0, 0x24(r31)
    stfs f3, lbl_80276FEC(r13)
    stfs f2, lbl_80276FE8(r13)
    stfs f1, lbl_80276FE4(r13)
    stfs f0, lbl_80276FE0(r13)
    b lbl_8000D9D0
lbl_8000D8A8:
    lis r3, lbl_80205F6C@ha
    rlwinm r0, r0, 2, 27, 29
    addi r3, r3, lbl_80205F6C@l
    lwzx r0, r3, r0
    stw r0, 0x0(r28)
    b lbl_8000D9D0
lbl_8000D8C0:
    lfs f0, 0x20(r31)
    lfs f1, 0x1c(r31)
    stfs f0, 0x18(r31)
    lfs f0, 0x18(r29)
    fadds f0, f1, f0
    stfs f0, 0x1c(r31)
    b lbl_8000D9D0
lbl_8000D8DC:
    addi r30, r30, 0x1
    lbzx r0, r27, r30
    extsb r0, r0
    cmpwi r0, 0x63
    beq lbl_8000D90C
    bge lbl_8000D900
    cmpwi r0, 0x43
    beq lbl_8000D90C
    b lbl_8000D998
lbl_8000D900:
    cmpwi r0, 0x6e
    beq lbl_8000D980
    b lbl_8000D998
lbl_8000D90C:
    add r25, r27, r30
    lbz r3, 0x1(r25)
    bl fn_8000DA04
    lbz r0, 0x2(r25)
    slwi r26, r3, 4
    mr r3, r0
    bl fn_8000DA04
    add r0, r3, r26
    stb r0, 0x0(r28)
    lbz r3, 0x3(r25)
    bl fn_8000DA04
    lbz r0, 0x4(r25)
    slwi r26, r3, 4
    mr r3, r0
    bl fn_8000DA04
    add r0, r3, r26
    stb r0, 0x1(r28)
    lbz r3, 0x5(r25)
    bl fn_8000DA04
    lbz r0, 0x6(r25)
    slwi r26, r3, 4
    mr r3, r0
    bl fn_8000DA04
    add r3, r3, r26
    li r0, 0xff
    stb r3, 0x2(r28)
    addi r30, r30, 0x6
    stb r0, 0x3(r28)
    b lbl_8000D998
lbl_8000D980:
    lfs f0, 0x20(r31)
    lfs f1, 0x1c(r31)
    stfs f0, 0x18(r31)
    lfs f0, 0x18(r29)
    fadds f0, f1, f0
    stfs f0, 0x1c(r31)
lbl_8000D998:
    lwz r0, 0x0(r28)
    mr r5, r29
    lfs f1, 0x1c(r31)
    addi r4, r1, 0x8
    stw r0, 0x8(r1)
    lfs f0, 0x24(r31)
    lbzx r3, r27, r30
    fadds f2, f1, f0
    lfs f1, 0x18(r31)
    extsb r3, r3
    bl fn_8000DA64
    lfs f0, 0x18(r31)
    fadds f0, f0, f1
    stfs f0, 0x18(r31)
lbl_8000D9D0:
    addi r30, r30, 0x1
lbl_8000D9D4:
    lbzx r3, r27, r30
    extsb. r0, r3
    bne lbl_8000D814
    lfs f0, 0x18(r31)
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r3, 0x14(r1)
lbl_8000D9F0:
    lmw r25, 0x24(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8000DA04() {
    nofralloc
    clrlwi r3, r3, 24
    cmpwi r3, 0x47
    bge lbl_8000DA30
    cmpwi r3, 0xa
    bge lbl_8000DA24
    cmpwi r3, 0x0
    bge lbl_8000DA44
    b lbl_8000DA5C
lbl_8000DA24:
    cmpwi r3, 0x41
    bge lbl_8000DA54
    b lbl_8000DA5C
lbl_8000DA30:
    cmpwi r3, 0x67
    bge lbl_8000DA5C
    cmpwi r3, 0x61
    bge lbl_8000DA4C
    b lbl_8000DA5C
lbl_8000DA44:
    subi r3, r3, 0x30
    blr
lbl_8000DA4C:
    subi r3, r3, 0x57
    blr
lbl_8000DA54:
    subi r3, r3, 0x37
    blr
lbl_8000DA5C:
    li r3, 0x0
    blr
}

asm void fn_8000DA64() {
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
    stmw r24, 0x30(r1)
    fmr f28, f1
    cmpwi r3, 0x30
    fmr f29, f2
    mr r29, r4
    mr r30, r5
    blt lbl_8000DABC
    cmpwi r3, 0x39
    bgt lbl_8000DABC
    subi r0, r3, 0x30
    b lbl_8000DC94
lbl_8000DABC:
    cmpwi r3, 0x41
    blt lbl_8000DAD4
    cmpwi r3, 0x5a
    bgt lbl_8000DAD4
    subi r0, r3, 0x37
    b lbl_8000DC94
lbl_8000DAD4:
    cmpwi r3, 0x61
    blt lbl_8000DAEC
    cmpwi r3, 0x7a
    bgt lbl_8000DAEC
    subi r0, r3, 0x57
    b lbl_8000DC94
lbl_8000DAEC:
    subi r0, r3, 0x24
    cmplwi r0, 0x5a
    bgt lbl_8000DC8C
    lis r3, jumptable_80205F8C@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80205F8C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0xb8
    li r4, 0x0
    li r5, 0x1
    bl GXBegin
    lfd f1, lbl_80277CA8(r2)
    lis r3, 0xcc01
    lfs f0, 0x14(r30)
    lfd f2, lbl_80277CA0(r2)
    fmadd f0, f1, f0, f28
    lfs f1, 0x18(r30)
    fmadd f1, f2, f1, f29
    frsp f0, f0
    frsp f1, f1
    stfs f0, -0x8000(r3)
    stfs f1, -0x8000(r3)
    lbz r6, 0x3(r29)
    lbz r5, 0x2(r29)
    lbz r4, 0x1(r29)
    lbz r0, 0x0(r29)
    stb r0, -0x8000(r3)
    stb r4, -0x8000(r3)
    stb r5, -0x8000(r3)
    stb r6, -0x8000(r3)
    lfs f1, 0x14(r30)
    b lbl_8000DDD4
    li r3, 0xb8
    li r4, 0x0
    li r5, 0x2
    bl GXBegin
    lfd f3, lbl_80277CB8(r2)
    lis r3, 0xcc01
    lfs f0, 0x14(r30)
    lfd f4, lbl_80277CB0(r2)
    fmadd f0, f3, f0, f28
    lfs f1, 0x18(r30)
    lfd f2, lbl_80277CC0(r2)
    fmadd f1, f4, f1, f29
    frsp f0, f0
    frsp f1, f1
    stfs f0, -0x8000(r3)
    stfs f1, -0x8000(r3)
    lbz r6, 0x3(r29)
    lbz r5, 0x2(r29)
    lbz r4, 0x1(r29)
    lbz r0, 0x0(r29)
    stb r0, -0x8000(r3)
    stb r4, -0x8000(r3)
    stb r5, -0x8000(r3)
    stb r6, -0x8000(r3)
    lfs f0, 0x14(r30)
    lfs f1, 0x18(r30)
    fmadd f0, f3, f0, f28
    fmadd f1, f2, f1, f29
    frsp f0, f0
    frsp f1, f1
    stfs f0, -0x8000(r3)
    stfs f1, -0x8000(r3)
    lbz r6, 0x3(r29)
    lbz r5, 0x2(r29)
    lbz r4, 0x1(r29)
    lbz r0, 0x0(r29)
    stb r0, -0x8000(r3)
    stb r4, -0x8000(r3)
    stb r5, -0x8000(r3)
    stb r6, -0x8000(r3)
    lfs f1, 0x14(r30)
    b lbl_8000DDD4
    li r0, 0x24
    b lbl_8000DC94
    li r0, 0x25
    b lbl_8000DC94
    li r0, 0x26
    b lbl_8000DC94
    li r0, 0x27
    b lbl_8000DC94
    li r0, 0x28
    b lbl_8000DC94
    li r0, 0x29
    b lbl_8000DC94
    li r0, 0x2a
    b lbl_8000DC94
    li r0, 0x2b
    b lbl_8000DC94
    li r0, 0x2c
    b lbl_8000DC94
    li r0, 0x2d
    b lbl_8000DC94
    li r0, 0x2e
    b lbl_8000DC94
    li r0, 0x2f
    b lbl_8000DC94
    li r0, 0x30
    b lbl_8000DC94
    li r0, 0x31
    b lbl_8000DC94
lbl_8000DC8C:
    lfs f1, 0x14(r30)
    b lbl_8000DDD4
lbl_8000DC94:
    mulli r4, r0, 0xd
    lis r3, lbl_80205CE0@ha
    lfs f30, lbl_80277CC8(r2)
    li r31, 0x0
    addi r0, r3, lbl_80205CE0@l
    lfd f31, lbl_80277CD0(r2)
    add r28, r0, r4
    lis r26, 0x4330
    lis r27, 0xcc01
    b lbl_8000DDBC
lbl_8000DCBC:
    lbz r25, 0x0(r28)
    li r3, 0xa8
    lbz r24, 0x1(r28)
    li r4, 0x0
    li r5, 0x2
    addi r31, r31, 0x2
    addi r28, r28, 0x2
    bl GXBegin
    srawi r0, r25, 4
    clrlwi r4, r25, 28
    xoris r3, r0, 0x8000
    extrwi r0, r24, 4, 24
    stw r3, 0x14(r1)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    clrlwi r3, r24, 28
    stw r26, 0x10(r1)
    xoris r3, r3, 0x8000
    lfs f1, 0x14(r30)
    lfd f0, 0x10(r1)
    stw r4, 0xc(r1)
    fsubs f0, f0, f31
    lfs f3, 0x18(r30)
    stw r26, 0x8(r1)
    lfd f2, 0x8(r1)
    fmuls f0, f30, f0
    stw r0, 0x24(r1)
    fsubs f2, f2, f31
    fmadds f1, f1, f0, f28
    stw r26, 0x20(r1)
    fmuls f2, f30, f2
    lfd f0, 0x20(r1)
    stfs f1, -0x8000(r27)
    fsubs f0, f0, f31
    fmadds f1, f3, f2, f29
    stw r3, 0x1c(r1)
    stw r26, 0x18(r1)
    fmuls f0, f30, f0
    stfs f1, -0x8000(r27)
    lfd f1, 0x18(r1)
    lbz r5, 0x3(r29)
    lbz r4, 0x2(r29)
    fsubs f1, f1, f31
    lbz r3, 0x1(r29)
    lbz r0, 0x0(r29)
    fmuls f2, f30, f1
    stb r0, -0x8000(r27)
    stb r3, -0x8000(r27)
    stb r4, -0x8000(r27)
    stb r5, -0x8000(r27)
    lfs f1, 0x14(r30)
    lfs f3, 0x18(r30)
    fmadds f0, f1, f0, f28
    fmadds f1, f3, f2, f29
    stfs f0, -0x8000(r27)
    stfs f1, -0x8000(r27)
    lbz r5, 0x3(r29)
    lbz r4, 0x2(r29)
    lbz r3, 0x1(r29)
    lbz r0, 0x0(r29)
    stb r0, -0x8000(r27)
    stb r3, -0x8000(r27)
    stb r4, -0x8000(r27)
    stb r5, -0x8000(r27)
lbl_8000DDBC:
    cmpwi r31, 0x29
    bge lbl_8000DDD0
    lbz r0, 0x0(r28)
    cmplwi r0, 0xff
    bne lbl_8000DCBC
lbl_8000DDD0:
    lfs f1, 0x14(r30)
lbl_8000DDD4:
    psq_l f31, 0x88(r1), 0, 0
    lfd f31, 0x80(r1)
    psq_l f30, 0x78(r1), 0, 0
    lfd f30, 0x70(r1)
    psq_l f29, 0x68(r1), 0, 0
    lfd f29, 0x60(r1)
    psq_l f28, 0x58(r1), 0, 0
    lfd f28, 0x50(r1)
    lmw r24, 0x30(r1)
    lwz r0, 0x94(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void fn_8000DE08() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    bl HSD_ClearVtxDesc
    li r3, 0x0
    bl GXSetCurrentMtx
    bl HSD_CObjGetCurrent
    addi r4, r1, 0x8
    bl HSD_CObjGetViewingMtx
    addi r3, r1, 0x8
    li r4, 0x0
    bl GXLoadPosMtxImm
    lis r3, lbl_802229E0@ha
    li r4, 0x5
    addi r31, r3, lbl_802229E0@l
    lbz r3, 0x30(r31)
    bl HSD_StateSetLineWidth
    lbz r3, 0x30(r31)
    li r4, 0x5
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
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8000DEC4() {
    nofralloc
    lis r3, lbl_802229E0@ha
    lfs f0, lbl_80277CD8(r2)
    addi r4, r3, lbl_802229E0@l
    li r0, 0x0
    lwz r3, 0x10(r4)
    stw r0, 0x8(r4)
    stw r3, 0x14(r4)
    stfs f0, 0x18(r4)
    stfs f0, 0x1c(r4)
    blr
}

asm void fn_8000DEEC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_802229E0@ha
    lfs f0, lbl_80277CDC(r2)
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r3, lbl_802229E0@l
    stw r30, 0x18(r1)
    lwz r0, 0x8(r31)
    stfs f0, 0x20(r31)
    cmpwi r0, 0x0
    stfs f0, 0x18(r31)
    stfs f0, 0x1c(r31)
    beq lbl_8000DFE8
    lwz r30, 0x10(r31)
    b lbl_8000DFE0
lbl_8000DF2C:
    lwz r0, 0x4(r30)
    cmpwi r0, 0x0
    beq lbl_8000DF3C
    b lbl_8000DFDC
lbl_8000DF3C:
    lwz r3, 0x8(r30)
    lis r0, 0x4330
    stw r0, 0x10(r1)
    xoris r3, r3, 0x8000
    lfd f1, lbl_80277CD0(r2)
    stw r3, 0x14(r1)
    lfs f2, lbl_80277CD8(r2)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f1
    fcmpu cr0, f2, f0
    beq lbl_8000DF80
    stw r3, 0x14(r1)
    stw r0, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f1
    stfs f0, 0x20(r31)
    stfs f0, 0x18(r31)
lbl_8000DF80:
    lwz r3, 0xc(r30)
    lis r0, 0x4330
    stw r0, 0x10(r1)
    xoris r3, r3, 0x8000
    lfd f1, lbl_80277CD0(r2)
    stw r3, 0x14(r1)
    lfs f2, lbl_80277CD8(r2)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f1
    fcmpu cr0, f2, f0
    beq lbl_8000DFC0
    stw r3, 0x14(r1)
    stw r0, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f1
    stfs f0, 0x1c(r31)
lbl_8000DFC0:
    bl fn_8000DE08
    lwz r0, 0x10(r30)
    mr r5, r30
    addi r3, r30, 0x1c
    addi r4, r1, 0x8
    stw r0, 0x8(r1)
    bl fn_8000D7C8
lbl_8000DFDC:
    lwz r30, 0x0(r30)
lbl_8000DFE0:
    cmplwi r30, 0x0
    bne lbl_8000DF2C
lbl_8000DFE8:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

#else
/* RKO (27/09/26 15:31) — T5.38: C del port (lista de líneas; el dibujo, fn_8000DE08/fn_8000D7C8, es GX y queda para F7). */
/* RKO (21/10/26 22:56) — T5.72: corregido el T5.38. lbl_802229E0 no es una lista de líneas: es el gestor de los textos de
 * GLIB_DPrintf (code_8000e000.c, ver allí sus campos) y fn_8000DEEC los dibuja. En el dibujo, +0x18/+0x1C son el cursor
 * (x, y; GLIB_DPrintf los usa como posición pedida, 10000.0 = sin fijar), +0x20 la x de principio de línea, +0x24 el
 * desplazamiento vertical de los glifos y +0x30 el grosor de línea y punto de GX. Cada entrada: +0x0 siguiente, +0x4
 * oculta, +0x8/+0xC posición (10000 = seguir donde iba el cursor), +0x10 color RGBA, +0x14/+0x18 ancho y alto de la
 * celda, +0x1C el texto. fn_8000DE08 prepara GX, fn_8000D7C8 recorre el texto con sus códigos y fn_8000DA64 pinta cada
 * carácter con segmentos (GX_LINES) de una rejilla de 16×16 (lbl_80205CE0, 13 B por glifo, 0xFF termina). La FIFO de
 * GX no tiene efecto en el port hasta F7 (dbg_fifo_*: los engancha ppcdiff --fifo), pero el cursor sí es estado: lo
 * que avanza cada carácter y lo que hacen los códigos queda en lbl_802229E0 y en lbl_80276FE0…FEC (.sbss).
 * RKO (24/10/26 20:37) — T7.10 (R): desfasado: desde T7.7 los dbg_fifo_* llaman a gxfifo_* y escriben la FIFO del port
 * (include/guest/gxfifo.h), que leen gxdec, el volcado .dff (SCON4_GXFIFO_DFF) y dffview; ya no van «sin efecto». Y las
 * llamadas a GX también (T7.8-T7.9). */
#include "game/game.h"
#include "game/sdk.h"
#include "guest/ppcfp.h"

extern u8 lbl_802229E0[];
extern const gf32 lbl_80277CD8;     /* 10000.0: posición sin fijar */
extern const gf32 lbl_80277CDC;     /* 0.0 */
extern const gf64 lbl_80277CA0;     /* 0.7 */
extern const gf64 lbl_80277CA8;     /* 0.3 */
extern const gf64 lbl_80277CB0;     /* 0.2 */
extern const gf64 lbl_80277CB8;     /* 0.45 */
extern const gf64 lbl_80277CC0;     /* 0.6 */
extern const gf32 lbl_80277CC8;     /* 0.11: paso de la rejilla de los glifos (en celdas) */
extern gf32 lbl_80276FE0;           /* «#s»/«#l»: +0x24 guardado */
extern gf32 lbl_80276FE4;           /* +0x20 */
extern gf32 lbl_80276FE8;           /* +0x1C */
extern gf32 lbl_80276FEC;           /* +0x18 */
extern u8 lbl_80205CE0[];           /* glifos: 50 × 13 B, cada byte un extremo (x << 4 | y) */
extern u8 lbl_80205F6C[];           /* «#0»…«#7»: 8 colores RGBA */
void fn_8000DE08(void);
s32 fn_8000D7C8(char* s, u8* col, u8* e);
s32 fn_8000DA04(u8 c);
f32 fn_8000DA64(s32 c, u8* col, u8* e, f32 x, f32 y);
#define DL_U32(o) (((gu32*)(lbl_802229E0 + (o)))->v)
#define DL_F32(o) (((gf32*)(lbl_802229E0 + (o)))->v)
#define DE_F32(e, o) (((gf32*)((u8*)(e) + (o)))->v)

/* RKO (23/10/26 19:30) — T7.7: escrituras en la FIFO de GX (en el DOL, 0xCC008000) → escritor común del port
 * (guest/gxfifo.h: descartar, búfer o gancho); ppcdiff --fifo sigue enganchando estos shims */
#include "guest/gxfifo.h"
static void dbg_fifo_f32(f32 v) { gxfifo_f32(v); }
static void dbg_fifo_u8(u8 v) { gxfifo_u8(v); }

/* RKO (21/10/26 22:56) — T5.72: fn_8000DA04, desde el asm: valor de una cifra hexadecimal de los códigos «\cRRGGBB». El
 * switch del asm va por rangos: 'A'-'F' y 'a'-'f' dan 10-15, pero '0'-'9' (0x30-0x39) caen en [10, 'A') y dan 0; solo
 * los bytes 0-9 dan c - 0x30 (negativo). Así «\c00ff00» da (0, 0xFF, 0) y «\c12ab34» (0, 0xAB, 0), como en la consola. */
s32 fn_8000DA04(u8 c) {
    s32 v = c;

    if (v >= 0x47) {
        if (v >= 0x67) return 0;
        if (v >= 0x61) return v - 0x57;
        return 0;
    }
    if (v >= 0xA) {
        if (v >= 0x41) return v - 0x37;
        return 0;
    }
    return v - 0x30;
}

/* RKO (21/10/26 22:56) — T5.72: fn_8000DA64(c, col, e, x, y), desde el asm: pinta el carácter c en (x, y) con el color
 * col[0..3] y la celda de la entrada e (+0x14 ancho, +0x18 alto); devuelve el ancho (lo que avanza el cursor), también
 * con los caracteres que no tienen glifo. Cifras, mayúsculas y minúsculas (las dos en los mismos glifos 10-35) y 14
 * signos (- _ ~ > / ( ) , < + $ * [ ] → glifos 36-49) van con segmentos de lbl_80205CE0: cada uno, GXBegin(GX_LINES, 0, 2)
 * con dos vértices (x + ancho·0,11·cx, y + alto·0,11·cy; fmuls y fmadds) y el color tras cada vértice; como mucho 20
 * segmentos (el asm para con 0x29 B o con 0xFF). «.» y «:» son puntos (GX_POINTS) en (0,3; 0,7) y en (0,45; 0,2) y
 * (0,45; 0,6) de la celda, con fmadd en doble y frsp. */
f32 fn_8000DA64(s32 c, u8* col, u8* e, f32 x, f32 y) {
    s32 g, k;
    const u8* p;

    if (c >= 0x30 && c <= 0x39) {
        g = c - 0x30;
    } else if (c >= 0x41 && c <= 0x5A) {
        g = c - 0x37;
    } else if (c >= 0x61 && c <= 0x7A) {
        g = c - 0x57;
    } else {
        if ((u32)(c - 0x24) > 0x5A) return DE_F32(e, 0x14);
        switch (c) {
        case '.':
            GXBegin(0xB8, 0, 1);
            dbg_fifo_f32(PPC_FRSP(PPC_FMADD(lbl_80277CA8.v, DE_F32(e, 0x14), x)));
            dbg_fifo_f32(PPC_FRSP(PPC_FMADD(lbl_80277CA0.v, DE_F32(e, 0x18), y)));
            dbg_fifo_u8(col[0]);
            dbg_fifo_u8(col[1]);
            dbg_fifo_u8(col[2]);
            dbg_fifo_u8(col[3]);
            return DE_F32(e, 0x14);
        case ':':
            GXBegin(0xB8, 0, 2);
            dbg_fifo_f32(PPC_FRSP(PPC_FMADD(lbl_80277CB8.v, DE_F32(e, 0x14), x)));
            dbg_fifo_f32(PPC_FRSP(PPC_FMADD(lbl_80277CB0.v, DE_F32(e, 0x18), y)));
            dbg_fifo_u8(col[0]);
            dbg_fifo_u8(col[1]);
            dbg_fifo_u8(col[2]);
            dbg_fifo_u8(col[3]);
            dbg_fifo_f32(PPC_FRSP(PPC_FMADD(lbl_80277CB8.v, DE_F32(e, 0x14), x)));
            dbg_fifo_f32(PPC_FRSP(PPC_FMADD(lbl_80277CC0.v, DE_F32(e, 0x18), y)));
            dbg_fifo_u8(col[0]);
            dbg_fifo_u8(col[1]);
            dbg_fifo_u8(col[2]);
            dbg_fifo_u8(col[3]);
            return DE_F32(e, 0x14);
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
        case '*': g = 0x2F; break;
        case '[': g = 0x30; break;
        case ']': g = 0x31; break;
        default: return DE_F32(e, 0x14);
        }
    }
    p = lbl_80205CE0 + g * 13;
    for (k = 0; k < 0x29 && p[0] != 0xFF;) {
        u8 b0 = p[0], b1 = p[1];

        k += 2;
        p += 2;
        GXBegin(GX_LINES, GX_VTXFMT0, 2);
        dbg_fifo_f32(PPC_FMADDS(DE_F32(e, 0x14), PPC_FMULS(lbl_80277CC8.v, (f32)(s32)(b0 >> 4)), x));
        dbg_fifo_f32(PPC_FMADDS(DE_F32(e, 0x18), PPC_FMULS(lbl_80277CC8.v, (f32)(s32)(b0 & 0xF)), y));
        dbg_fifo_u8(col[0]);
        dbg_fifo_u8(col[1]);
        dbg_fifo_u8(col[2]);
        dbg_fifo_u8(col[3]);
        dbg_fifo_f32(PPC_FMADDS(DE_F32(e, 0x14), PPC_FMULS(lbl_80277CC8.v, (f32)(s32)((b1 >> 4) & 0xF)), x));
        dbg_fifo_f32(PPC_FMADDS(DE_F32(e, 0x18), PPC_FMULS(lbl_80277CC8.v, (f32)(s32)(b1 & 0xF)), y));
        dbg_fifo_u8(col[0]);
        dbg_fifo_u8(col[1]);
        dbg_fifo_u8(col[2]);
        dbg_fifo_u8(col[3]);
    }
    return DE_F32(e, 0x14);
}

/* RKO (21/10/26 22:56) — T5.72: fn_8000D7C8(s, col, e), desde el asm: dibuja el texto s de la entrada e desde el cursor
 * (+0x18, +0x1C + 0x24) y devuelve la x final con fctiwz (con s NULL, la de ahora). col (una copia del color de la
 * entrada, en la pila del llamador) cambia con los códigos. No es solo dibujo: el cursor queda en lbl_802229E0.
 *   - '\n' o «\n» (barra y n): salto de línea, +0x18 = +0x20 y +0x1C += alto de la entrada (fadds); con «\n» el asm
 *     pinta además la 'n'.
 *   - «#s» guarda +0x18…+0x24 en lbl_80276FEC/FE8/FE4/FE0; «#l» los recupera; «#k» con otra k: color k & 7 de
 *     lbl_80205F6C (también con k = 0 al final de la cadena, y entonces sigue leyendo detrás del NUL, como el asm).
 *   - «\c»/«\C» + 6 cifras hex: color (fn_8000DA04 por cifra, alfa 0xFF); el asm pinta después la sexta cifra.
 *   - Cualquier otro carácter (o el que sigue a una «\» desconocida): fn_8000DA64 en (x, y + desplazamiento) con una
 *     copia de col, y el cursor avanza lo que devuelve (fadds). */
s32 fn_8000D7C8(char* s, u8* col, u8* e) {
    s32 i = 0;

    if (s == NULL) return PPC_FCTIWZ(DL_F32(0x18));
    while ((s8)s[i] != 0) {
        s32 c = (s8)s[i];

        if (c == '#') {
            s32 c2;

            i++;
            c2 = (s8)s[i];
            if (c2 == 's') {
                lbl_80276FEC.v = DL_F32(0x18);
                lbl_80276FE8.v = DL_F32(0x1C);
                lbl_80276FE4.v = DL_F32(0x20);
                lbl_80276FE0.v = DL_F32(0x24);
            } else if (c2 == 'l') {
                DL_F32(0x18) = lbl_80276FEC.v;
                DL_F32(0x1C) = lbl_80276FE8.v;
                DL_F32(0x20) = lbl_80276FE4.v;
                DL_F32(0x24) = lbl_80276FE0.v;
            } else {
                ((gu32*)col)->v = ((gu32*)lbl_80205F6C)[c2 & 7].v;
            }
            i++;
            continue;
        }
        if (c == '\n') {
            DL_F32(0x18) = DL_F32(0x20);
            DL_F32(0x1C) = PPC_FADDS(DL_F32(0x1C), DE_F32(e, 0x18));
            i++;
            continue;
        }
        if (c == '\\') {
            s32 c2;

            i++;
            c2 = (s8)s[i];
            if (c2 == 'c' || c2 == 'C') {
                const u8* h = (const u8*)s + i;
                s32 hi;

                hi = fn_8000DA04(h[1]) << 4;
                col[0] = (u8)(fn_8000DA04(h[2]) + hi);
                hi = fn_8000DA04(h[3]) << 4;
                col[1] = (u8)(fn_8000DA04(h[4]) + hi);
                hi = fn_8000DA04(h[5]) << 4;
                col[2] = (u8)(fn_8000DA04(h[6]) + hi);
                i += 6;
                col[3] = 0xFF;
            } else if (c2 == 'n') {
                DL_F32(0x18) = DL_F32(0x20);
                DL_F32(0x1C) = PPC_FADDS(DL_F32(0x1C), DE_F32(e, 0x18));
            }
        }
        {
            gu32 cc;
            f32 y, w;

            cc.v = ((gu32*)col)->v;
            y = PPC_FADDS(DL_F32(0x1C), DL_F32(0x24));
            w = fn_8000DA64((s8)s[i], (u8*)&cc, e, DL_F32(0x18), y);
            DL_F32(0x18) = PPC_FADDS(DL_F32(0x18), w);
        }
        i++;
    }
    return PPC_FCTIWZ(DL_F32(0x18));
}

/* RKO (21/10/26 22:56) — T5.72: fn_8000DE08, desde el asm: estado de GX del texto de depuración (matriz de la cámara
 * actual, grosor de línea y punto +0x30 de lbl_802229E0, modo de render 0x68000002, posición XY en f32 y color RGBA8
 * directos). Lo mismo que el visor del montón fn_80012E20 (slib_memory.c), con el grosor del gestor. */
void fn_8000DE08(void) {
    Mtx m;

    HSD_ClearVtxDesc();
    GXSetCurrentMtx(0);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), m);
    GXLoadPosMtxImm(m, 0);
    HSD_StateSetLineWidth(lbl_802229E0[0x30], 5);
    HSD_StateSetPointSize(lbl_802229E0[0x30], 5);
    HSD_SetupRenderMode(0x68000002);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XY, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
}

/* vaciar la lista (cada frame): ninguna entrada, la siguiente libre al principio del bloque y la posición sin fijar */
void fn_8000DEC4(void) {
    DL_U32(0x8) = 0;
    DL_U32(0x14) = DL_U32(0x10);
    DL_F32(0x18) = lbl_80277CD8.v;
    DL_F32(0x1C) = lbl_80277CD8.v;
}

/* dibujar las entradas visibles (+0x4 == 0): el cursor empieza en (0, 0); una posición +0x8/+0xC distinta de 10000 lo
 * coloca (la x también como principio de línea); después fn_8000DE08 y fn_8000D7C8 con una copia del color +0x10 */
void fn_8000DEEC(void) {
    u8* e;

    DL_F32(0x20) = lbl_80277CDC.v;
    DL_F32(0x18) = lbl_80277CDC.v;
    DL_F32(0x1C) = lbl_80277CDC.v;
    if (((gs32*)(lbl_802229E0 + 0x8))->v == 0) return;
    for (e = DP(u8, DL_U32(0x10)); e != NULL; e = DP(u8, ((gu32*)e)->v)) {
        s32 a, b;
        gu32 n;

        if (((gs32*)(e + 4))->v != 0) continue;
        a = ((gs32*)(e + 8))->v;
        if (lbl_80277CD8.v != (f32)a) {
            DL_F32(0x20) = (f32)a;
            DL_F32(0x18) = (f32)a;
        }
        b = ((gs32*)(e + 0xC))->v;
        if (lbl_80277CD8.v != (f32)b) DL_F32(0x1C) = (f32)b;
        fn_8000DE08();
        n.v = ((gu32*)(e + 0x10))->v;
        fn_8000D7C8((char*)(e + 0x1C), (u8*)&n, e);
    }
}
#endif
