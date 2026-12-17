/* RKO (03/10/26 14:46) — T5.51: sysdolphin/baselib/bytecode.c (0x801CCE8C-0x801CE454, G4NJDA; decomp propio desde el asm de GNT4): HSD_ByteCodeEval, evaluador de expresiones en bytecode de HSD (pila HSD_SList de palabras float/entero; las RObj de expresión lo usan cada frame). En el DOL, su asm original; en el port, su C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_Panic();
void HSD_Randf();
void HSD_Randi();
void HSD_SListPrepend();
void HSD_SListRemove();
void OSReport();
void __assert();
void _restgpr_22();
void _savegpr_22();
void acos();
void asin();
void atan();
void atan2();
void cos();
void exp();
void fmod();
extern u8 lbl_8021B088[];
extern u8 lbl_80276F08[4];
extern u8 lbl_80276F0C[6];
extern const gf32 lbl_8027C280;
extern const gf64 lbl_8027C288;
extern const gf64 lbl_8027C290;
extern const gf64 lbl_8027C298;
extern const gf64 lbl_8027C2A0;
extern const gf32 lbl_8027C2A8;
extern const gf32 lbl_8027C2AC;
extern const gf64 lbl_8027C2B0;
void log();
void pow();
void sin();
void tan();
void HSD_ByteCodeEval();

asm void HSD_ByteCodeEval() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    addi r11, r1, 0x50
    bl _savegpr_22
    mr. r28, r3
    lis r3, lbl_8021B088@ha
    mr r26, r4
    mr r25, r5
    addi r31, r3, lbl_8021B088@l
    li r24, 0x0
    li r27, 0x0
    bne lbl_801CCEC8
    lfs f1, lbl_8027C280(r2)
    b lbl_801CE43C
lbl_801CCEC8:
    cmpwi r27, 0x0
    ble lbl_801CD064
    lbz r0, 0x0(r28)
    subic. r27, r27, 0x1
    slwi r3, r29, 8
    addi r28, r28, 0x1
    mr r29, r3
    rlwimi r29, r0, 0, 24, 31
    bne lbl_801CCEC8
    cmpwi r30, 0x6
    beq lbl_801CD02C
    bge lbl_801CCF1C
    cmpwi r30, 0x3
    beq lbl_801CCFEC
    bge lbl_801CCF10
    cmpwi r30, 0x2
    bge lbl_801CCF34
    b lbl_801CD050
lbl_801CCF10:
    cmpwi r30, 0x5
    bge lbl_801CCF64
    b lbl_801CD024
lbl_801CCF1C:
    cmpwi r30, 0xff
    beq lbl_801CD040
    bge lbl_801CD050
    cmpwi r30, 0x3c
    beq lbl_801CCF88
    b lbl_801CD050
lbl_801CCF34:
    cmplw r29, r25
    blt lbl_801CCF4C
    addi r3, r31, 0x0
    addi r5, r31, 0xc
    li r4, 0x119
    bl __assert
lbl_801CCF4C:
    slwi r0, r29, 2
    mr r3, r24
    lwzx r4, r26, r0
    bl HSD_SListPrepend
    mr r24, r3
    b lbl_801CCEC8
lbl_801CCF64:
    li r22, 0x0
    b lbl_801CCF7C
lbl_801CCF6C:
    mr r3, r24
    bl HSD_SListRemove
    mr r24, r3
    addi r22, r22, 0x1
lbl_801CCF7C:
    cmplw r22, r29
    blt lbl_801CCF6C
    b lbl_801CCEC8
lbl_801CCF88:
    mr r4, r24
    li r3, 0x0
    b lbl_801CCF9C
lbl_801CCF94:
    lwz r4, 0x0(r4)
    addi r3, r3, 0x1
lbl_801CCF9C:
    cmplwi r4, 0x0
    beq lbl_801CCFAC
    cmplw r3, r29
    blt lbl_801CCF94
lbl_801CCFAC:
    cmplwi r4, 0x0
    bne lbl_801CCFD8
    mr r4, r29
    addi r3, r31, 0x20
    crclr 6
    bl OSReport
    addi r3, r31, 0x0
    li r4, 0x12b
    la r5, lbl_80276F08(r13)
    bl HSD_Panic
    b lbl_801CCEC8
lbl_801CCFD8:
    lwz r4, 0x4(r4)
    mr r3, r24
    bl HSD_SListPrepend
    mr r24, r3
    b lbl_801CCEC8
lbl_801CCFEC:
    cmplwi r24, 0x0
    bne lbl_801CD004
    addi r3, r31, 0x0
    li r4, 0x133
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD004:
    lwz r0, 0x4(r24)
    cmpwi r0, 0x0
    beq lbl_801CD014
    add r28, r28, r29
lbl_801CD014:
    mr r3, r24
    bl HSD_SListRemove
    mr r24, r3
    b lbl_801CCEC8
lbl_801CD024:
    add r28, r28, r29
    b lbl_801CCEC8
lbl_801CD02C:
    mr r3, r24
    mr r4, r29
    bl HSD_SListPrepend
    mr r24, r3
    b lbl_801CCEC8
lbl_801CD040:
    addi r3, r31, 0x0
    addi r5, r31, 0x48
    li r4, 0x143
    bl HSD_Panic
lbl_801CD050:
    addi r3, r31, 0x0
    addi r5, r31, 0x60
    li r4, 0x146
    bl HSD_Panic
    b lbl_801CCEC8
lbl_801CD064:
    lbz r30, 0x0(r28)
    addi r28, r28, 0x1
    cmpwi r30, 0x20
    mr r4, r30
    beq lbl_801CD9F8
    bge lbl_801CD154
    cmpwi r30, 0x10
    beq lbl_801CD46C
    bge lbl_801CD0F0
    cmpwi r30, 0x8
    beq lbl_801CD2B8
    bge lbl_801CD0C4
    cmpwi r30, 0x5
    beq lbl_801CD264
    bge lbl_801CD0B8
    cmpwi r30, 0x1
    beq lbl_801CD224
    bge lbl_801CD270
    cmpwi r30, 0x0
    bge lbl_801CCEC8
    b lbl_801CE41C
lbl_801CD0B8:
    cmpwi r30, 0x7
    bge lbl_801CD288
    b lbl_801CD27C
lbl_801CD0C4:
    cmpwi r30, 0xc
    beq lbl_801CD380
    bge lbl_801CD0E0
    cmpwi r30, 0xa
    beq lbl_801CD330
    bge lbl_801CD358
    b lbl_801CD300
lbl_801CD0E0:
    cmpwi r30, 0xe
    beq lbl_801CD3EC
    bge lbl_801CD42C
    b lbl_801CD3AC
lbl_801CD0F0:
    cmpwi r30, 0x18
    beq lbl_801CD714
    bge lbl_801CD128
    cmpwi r30, 0x14
    beq lbl_801CD560
    bge lbl_801CD118
    cmpwi r30, 0x12
    beq lbl_801CD4EC
    bge lbl_801CD52C
    b lbl_801CD4AC
lbl_801CD118:
    cmpwi r30, 0x16
    beq lbl_801CD600
    bge lbl_801CD6B0
    b lbl_801CD594
lbl_801CD128:
    cmpwi r30, 0x1c
    beq lbl_801CD8A8
    bge lbl_801CD144
    cmpwi r30, 0x1a
    beq lbl_801CD7DC
    bge lbl_801CD840
    b lbl_801CD778
lbl_801CD144:
    cmpwi r30, 0x1e
    beq lbl_801CD950
    bge lbl_801CD9A4
    b lbl_801CD8FC
lbl_801CD154:
    cmpwi r30, 0x30
    beq lbl_801CE1E0
    bge lbl_801CD1C4
    cmpwi r30, 0x28
    beq lbl_801CD5D0
    bge lbl_801CD198
    cmpwi r30, 0x24
    beq lbl_801CDB84
    bge lbl_801CD188
    cmpwi r30, 0x22
    beq lbl_801CDABC
    bge lbl_801CDB20
    b lbl_801CDA54
lbl_801CD188:
    cmpwi r30, 0x26
    beq lbl_801CDC34
    bge lbl_801CE3BC
    b lbl_801CDBDC
lbl_801CD198:
    cmpwi r30, 0x2c
    beq lbl_801CE05C
    bge lbl_801CD1B4
    cmpwi r30, 0x2a
    beq lbl_801CDF98
    bge lbl_801CDFFC
    b lbl_801CDF34
lbl_801CD1B4:
    cmpwi r30, 0x2e
    beq lbl_801CE118
    bge lbl_801CE178
    b lbl_801CE0BC
lbl_801CD1C4:
    cmpwi r30, 0x38
    beq lbl_801CDECC
    bge lbl_801CD1FC
    cmpwi r30, 0x34
    beq lbl_801CDD34
    bge lbl_801CD1EC
    cmpwi r30, 0x32
    beq lbl_801CE248
    bge lbl_801CDCD0
    b lbl_801CD684
lbl_801CD1EC:
    cmpwi r30, 0x36
    beq lbl_801CDE00
    bge lbl_801CDE68
    b lbl_801CDD98
lbl_801CD1FC:
    cmpwi r30, 0x3c
    beq lbl_801CD264
    bge lbl_801CD218
    cmpwi r30, 0x3a
    beq lbl_801CE314
    bge lbl_801CE368
    b lbl_801CE2C0
lbl_801CD218:
    cmpwi r30, 0xff
    beq lbl_801CD264
    b lbl_801CE41C
lbl_801CD224:
    cmplwi r24, 0x0
    bne lbl_801CD23C
    addi r3, r31, 0x0
    li r4, 0x153
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD23C:
    lfs f0, 0x4(r24)
    stfs f0, 0xc(r1)
    b lbl_801CD254
lbl_801CD248:
    mr r3, r24
    bl HSD_SListRemove
    mr r24, r3
lbl_801CD254:
    cmplwi r24, 0x0
    bne lbl_801CD248
    lfs f1, 0xc(r1)
    b lbl_801CE43C
lbl_801CD264:
    li r27, 0x1
    li r29, 0x0
    b lbl_801CCEC8
lbl_801CD270:
    li r27, 0x2
    li r29, 0x0
    b lbl_801CCEC8
lbl_801CD27C:
    li r27, 0x4
    li r29, 0x0
    b lbl_801CCEC8
lbl_801CD288:
    cmplwi r24, 0x0
    bne lbl_801CD2A0
    addi r3, r31, 0x0
    li r4, 0x178
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD2A0:
    lfs f0, 0x4(r24)
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r0, 0x1c(r1)
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CD2B8:
    cmplwi r24, 0x0
    bne lbl_801CD2D0
    addi r3, r31, 0x0
    li r4, 0x17d
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD2D0:
    lwz r3, 0x4(r24)
    lis r0, 0x4330
    stw r0, 0x18(r1)
    xoris r0, r3, 0x8000
    lfd f1, lbl_8027C2B0(r2)
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f1
    stfs f0, 0x10(r1)
    lwz r0, 0x10(r1)
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CD300:
    cmplwi r24, 0x0
    bne lbl_801CD318
    addi r3, r31, 0x0
    li r4, 0x183
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD318:
    lfs f0, 0x4(r24)
    fneg f0, f0
    stfs f0, 0x10(r1)
    lwz r0, 0x10(r1)
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CD330:
    cmplwi r24, 0x0
    bne lbl_801CD348
    addi r3, r31, 0x0
    li r4, 0x189
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD348:
    lwz r0, 0x4(r24)
    neg r0, r0
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CD358:
    cmplwi r24, 0x0
    bne lbl_801CD370
    addi r3, r31, 0x0
    li r4, 0x18f
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD370:
    li r3, 0x2
    bl HSD_Randi
    stw r3, 0x4(r24)
    b lbl_801CCEC8
lbl_801CD380:
    cmplwi r24, 0x0
    bne lbl_801CD398
    addi r3, r31, 0x0
    li r4, 0x195
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD398:
    bl HSD_Randf
    stfs f1, 0x10(r1)
    lwz r0, 0x10(r1)
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CD3AC:
    cmplwi r24, 0x0
    bne lbl_801CD3C4
    addi r3, r31, 0x0
    li r4, 0x19b
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD3C4:
    lfd f1, lbl_8027C288(r2)
    lfs f0, 0x4(r24)
    fmul f1, f1, f0
    frsp f1, f1
    bl sin
    frsp f0, f1
    stfs f0, 0x10(r1)
    lwz r0, 0x10(r1)
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CD3EC:
    cmplwi r24, 0x0
    bne lbl_801CD404
    addi r3, r31, 0x0
    li r4, 0x1a1
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD404:
    lfd f1, lbl_8027C288(r2)
    lfs f0, 0x4(r24)
    fmul f1, f1, f0
    frsp f1, f1
    bl cos
    frsp f0, f1
    stfs f0, 0x10(r1)
    lwz r0, 0x10(r1)
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CD42C:
    cmplwi r24, 0x0
    bne lbl_801CD444
    addi r3, r31, 0x0
    li r4, 0x1a7
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD444:
    lfd f1, lbl_8027C288(r2)
    lfs f0, 0x4(r24)
    fmul f1, f1, f0
    frsp f1, f1
    bl tan
    frsp f0, f1
    stfs f0, 0x10(r1)
    lwz r0, 0x10(r1)
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CD46C:
    cmplwi r24, 0x0
    bne lbl_801CD484
    addi r3, r31, 0x0
    li r4, 0x1ad
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD484:
    lfs f1, 0x4(r24)
    bl asin
    frsp f1, f1
    lfd f0, lbl_8027C290(r2)
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0x10(r1)
    lwz r0, 0x10(r1)
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CD4AC:
    cmplwi r24, 0x0
    bne lbl_801CD4C4
    addi r3, r31, 0x0
    li r4, 0x1b3
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD4C4:
    lfs f1, 0x4(r24)
    bl acos
    frsp f1, f1
    lfd f0, lbl_8027C290(r2)
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0x10(r1)
    lwz r0, 0x10(r1)
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CD4EC:
    cmplwi r24, 0x0
    bne lbl_801CD504
    addi r3, r31, 0x0
    li r4, 0x1b9
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD504:
    lfs f1, 0x4(r24)
    bl atan
    frsp f1, f1
    lfd f0, lbl_8027C290(r2)
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0x10(r1)
    lwz r0, 0x10(r1)
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CD52C:
    cmplwi r24, 0x0
    bne lbl_801CD544
    addi r3, r31, 0x0
    li r4, 0x1bf
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD544:
    lfs f1, 0x4(r24)
    bl log
    frsp f0, f1
    stfs f0, 0x10(r1)
    lwz r0, 0x10(r1)
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CD560:
    cmplwi r24, 0x0
    bne lbl_801CD578
    addi r3, r31, 0x0
    li r4, 0x1c5
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD578:
    lfs f1, 0x4(r24)
    bl exp
    frsp f0, f1
    stfs f0, 0x10(r1)
    lwz r0, 0x10(r1)
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CD594:
    cmplwi r24, 0x0
    bne lbl_801CD5AC
    addi r3, r31, 0x0
    li r4, 0x1cb
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD5AC:
    lfs f1, 0x4(r24)
    lfs f0, lbl_8027C280(r2)
    fcmpo cr0, f1, f0
    bge lbl_801CCEC8
    fneg f0, f1
    stfs f0, 0x10(r1)
    lwz r0, 0x10(r1)
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CD5D0:
    cmplwi r24, 0x0
    bne lbl_801CD5E8
    addi r3, r31, 0x0
    li r4, 0x1d3
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD5E8:
    lwz r0, 0x4(r24)
    cmpwi r0, 0x0
    bge lbl_801CCEC8
    neg r0, r0
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CD600:
    cmplwi r24, 0x0
    bne lbl_801CD618
    addi r3, r31, 0x0
    li r4, 0x1da
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD618:
    lfs f4, 0x4(r24)
    lfs f0, lbl_8027C280(r2)
    fcmpo cr0, f4, f0
    ble lbl_801CD674
    frsqrte f1, f4
    lfd f3, lbl_8027C298(r2)
    lfd f2, lbl_8027C2A0(r2)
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
lbl_801CD674:
    stfs f4, 0x10(r1)
    lwz r0, 0x10(r1)
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CD684:
    cmplwi r24, 0x0
    bne lbl_801CD69C
    addi r3, r31, 0x0
    li r4, 0x1e0
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD69C:
    lwz r0, 0x4(r24)
    cntlzw r0, r0
    srwi r0, r0, 5
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CD6B0:
    cmplwi r24, 0x0
    bne lbl_801CD6C8
    addi r3, r31, 0x0
    li r4, 0x1f5
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD6C8:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CD6E4
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x1f5
    bl __assert
lbl_801CD6E4:
    lfs f0, 0x4(r24)
    mr r3, r24
    stfs f0, 0xc(r1)
    bl HSD_SListRemove
    lfs f0, 0xc(r1)
    mr r24, r3
    lfs f1, 0x4(r3)
    fadds f0, f1, f0
    stfs f0, 0x10(r1)
    lwz r0, 0x10(r1)
    stw r0, 0x4(r3)
    b lbl_801CCEC8
lbl_801CD714:
    cmplwi r24, 0x0
    bne lbl_801CD72C
    addi r3, r31, 0x0
    li r4, 0x1fb
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD72C:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CD748
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x1fb
    bl __assert
lbl_801CD748:
    lfs f0, 0x4(r24)
    mr r3, r24
    stfs f0, 0xc(r1)
    bl HSD_SListRemove
    lfs f0, 0xc(r1)
    mr r24, r3
    lfs f1, 0x4(r3)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    lwz r0, 0x10(r1)
    stw r0, 0x4(r3)
    b lbl_801CCEC8
lbl_801CD778:
    cmplwi r24, 0x0
    bne lbl_801CD790
    addi r3, r31, 0x0
    li r4, 0x201
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD790:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CD7AC
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x201
    bl __assert
lbl_801CD7AC:
    lfs f0, 0x4(r24)
    mr r3, r24
    stfs f0, 0xc(r1)
    bl HSD_SListRemove
    lfs f0, 0xc(r1)
    mr r24, r3
    lfs f1, 0x4(r3)
    fmuls f0, f1, f0
    stfs f0, 0x10(r1)
    lwz r0, 0x10(r1)
    stw r0, 0x4(r3)
    b lbl_801CCEC8
lbl_801CD7DC:
    cmplwi r24, 0x0
    bne lbl_801CD7F4
    addi r3, r31, 0x0
    li r4, 0x207
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD7F4:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CD810
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x207
    bl __assert
lbl_801CD810:
    lfs f0, 0x4(r24)
    mr r3, r24
    stfs f0, 0xc(r1)
    bl HSD_SListRemove
    lfs f0, 0xc(r1)
    mr r24, r3
    lfs f1, 0x4(r3)
    fdivs f0, f1, f0
    stfs f0, 0x10(r1)
    lwz r0, 0x10(r1)
    stw r0, 0x4(r3)
    b lbl_801CCEC8
lbl_801CD840:
    cmplwi r24, 0x0
    bne lbl_801CD858
    addi r3, r31, 0x0
    li r4, 0x20d
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD858:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CD874
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x20d
    bl __assert
lbl_801CD874:
    lfs f0, 0x4(r24)
    mr r3, r24
    stfs f0, 0xc(r1)
    bl HSD_SListRemove
    lfs f2, 0xc(r1)
    mr r24, r3
    lfs f1, 0x4(r3)
    bl fmod
    frsp f0, f1
    stfs f0, 0x10(r1)
    lwz r0, 0x10(r1)
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CD8A8:
    cmplwi r24, 0x0
    bne lbl_801CD8C0
    addi r3, r31, 0x0
    li r4, 0x213
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD8C0:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CD8DC
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x213
    bl __assert
lbl_801CD8DC:
    lwz r22, 0x4(r24)
    mr r3, r24
    bl HSD_SListRemove
    lwz r0, 0x4(r3)
    mr r24, r3
    add r0, r0, r22
    stw r0, 0x4(r3)
    b lbl_801CCEC8
lbl_801CD8FC:
    cmplwi r24, 0x0
    bne lbl_801CD914
    addi r3, r31, 0x0
    li r4, 0x218
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD914:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CD930
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x218
    bl __assert
lbl_801CD930:
    lwz r22, 0x4(r24)
    mr r3, r24
    bl HSD_SListRemove
    lwz r0, 0x4(r3)
    mr r24, r3
    subf r0, r22, r0
    stw r0, 0x4(r3)
    b lbl_801CCEC8
lbl_801CD950:
    cmplwi r24, 0x0
    bne lbl_801CD968
    addi r3, r31, 0x0
    li r4, 0x21d
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD968:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CD984
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x21d
    bl __assert
lbl_801CD984:
    lwz r22, 0x4(r24)
    mr r3, r24
    bl HSD_SListRemove
    lwz r0, 0x4(r3)
    mr r24, r3
    mullw r0, r0, r22
    stw r0, 0x4(r3)
    b lbl_801CCEC8
lbl_801CD9A4:
    cmplwi r24, 0x0
    bne lbl_801CD9BC
    addi r3, r31, 0x0
    li r4, 0x222
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CD9BC:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CD9D8
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x222
    bl __assert
lbl_801CD9D8:
    lwz r22, 0x4(r24)
    mr r3, r24
    bl HSD_SListRemove
    lwz r0, 0x4(r3)
    mr r24, r3
    divw r0, r0, r22
    stw r0, 0x4(r3)
    b lbl_801CCEC8
lbl_801CD9F8:
    cmplwi r24, 0x0
    bne lbl_801CDA10
    addi r3, r31, 0x0
    li r4, 0x227
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CDA10:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CDA2C
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x227
    bl __assert
lbl_801CDA2C:
    lwz r22, 0x4(r24)
    mr r3, r24
    bl HSD_SListRemove
    mr r24, r3
    lwz r3, 0x4(r3)
    divw r0, r3, r22
    mullw r0, r0, r22
    subf r0, r0, r3
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CDA54:
    cmplwi r24, 0x0
    bne lbl_801CDA6C
    addi r3, r31, 0x0
    li r4, 0x22c
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CDA6C:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CDA88
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x22c
    bl __assert
lbl_801CDA88:
    lfs f0, 0x4(r24)
    mr r3, r24
    stfs f0, 0xc(r1)
    bl HSD_SListRemove
    lfs f2, 0xc(r1)
    mr r24, r3
    lfs f1, 0x4(r3)
    bl pow
    frsp f0, f1
    stfs f0, 0x10(r1)
    lwz r0, 0x10(r1)
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CDABC:
    cmplwi r24, 0x0
    bne lbl_801CDAD4
    addi r3, r31, 0x0
    li r4, 0x232
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CDAD4:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CDAF0
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x232
    bl __assert
lbl_801CDAF0:
    lfs f0, 0x4(r24)
    mr r3, r24
    stfs f0, 0xc(r1)
    bl HSD_SListRemove
    lfs f0, 0xc(r1)
    mr r24, r3
    lfs f1, 0x4(r3)
    fcmpo cr0, f1, f0
    ble lbl_801CCEC8
    lwz r0, 0xc(r1)
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CDB20:
    cmplwi r24, 0x0
    bne lbl_801CDB38
    addi r3, r31, 0x0
    li r4, 0x239
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CDB38:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CDB54
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x239
    bl __assert
lbl_801CDB54:
    lfs f0, 0x4(r24)
    mr r3, r24
    stfs f0, 0xc(r1)
    bl HSD_SListRemove
    lfs f0, 0xc(r1)
    mr r24, r3
    lfs f1, 0x4(r3)
    fcmpo cr0, f1, f0
    bge lbl_801CCEC8
    lwz r0, 0xc(r1)
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CDB84:
    cmplwi r24, 0x0
    bne lbl_801CDB9C
    addi r3, r31, 0x0
    li r4, 0x240
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CDB9C:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CDBB8
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x240
    bl __assert
lbl_801CDBB8:
    lwz r22, 0x4(r24)
    mr r3, r24
    bl HSD_SListRemove
    lwz r0, 0x4(r3)
    mr r24, r3
    cmpw r0, r22
    ble lbl_801CCEC8
    stw r22, 0x4(r24)
    b lbl_801CCEC8
lbl_801CDBDC:
    cmplwi r24, 0x0
    bne lbl_801CDBF4
    addi r3, r31, 0x0
    li r4, 0x247
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CDBF4:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CDC10
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x247
    bl __assert
lbl_801CDC10:
    lwz r22, 0x4(r24)
    mr r3, r24
    bl HSD_SListRemove
    lwz r0, 0x4(r3)
    mr r24, r3
    cmpw r0, r22
    bge lbl_801CCEC8
    stw r22, 0x4(r24)
    b lbl_801CCEC8
lbl_801CDC34:
    cmplwi r24, 0x0
    bne lbl_801CDC4C
    addi r3, r31, 0x0
    li r4, 0x24e
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CDC4C:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CDC68
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x24e
    bl __assert
lbl_801CDC68:
    lfs f0, 0x4(r24)
    mr r3, r24
    stfs f0, 0xc(r1)
    bl HSD_SListRemove
    lfs f2, 0xc(r1)
    mr r24, r3
    lfs f0, lbl_8027C280(r2)
    lfs f1, 0x4(r3)
    fcmpu cr0, f0, f2
    bne lbl_801CDCAC
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801CDCA4
    lfs f1, lbl_8027C2A8(r2)
    b lbl_801CDCB4
lbl_801CDCA4:
    lfs f1, lbl_8027C2AC(r2)
    b lbl_801CDCB4
lbl_801CDCAC:
    bl atan2
    frsp f1, f1
lbl_801CDCB4:
    lfd f0, lbl_8027C290(r2)
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0x10(r1)
    lwz r0, 0x10(r1)
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CDCD0:
    cmplwi r24, 0x0
    bne lbl_801CDCE8
    addi r3, r31, 0x0
    li r4, 0x254
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CDCE8:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CDD04
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x254
    bl __assert
lbl_801CDD04:
    lfs f0, 0x4(r24)
    mr r3, r24
    stfs f0, 0xc(r1)
    bl HSD_SListRemove
    lfs f0, 0xc(r1)
    mr r24, r3
    lfs f1, 0x4(r3)
    fcmpo cr0, f1, f0
    mfcr r0
    srwi r0, r0, 31
    stw r0, 0x4(r3)
    b lbl_801CCEC8
lbl_801CDD34:
    cmplwi r24, 0x0
    bne lbl_801CDD4C
    addi r3, r31, 0x0
    li r4, 0x259
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CDD4C:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CDD68
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x259
    bl __assert
lbl_801CDD68:
    lfs f0, 0x4(r24)
    mr r3, r24
    stfs f0, 0xc(r1)
    bl HSD_SListRemove
    lfs f0, 0xc(r1)
    mr r24, r3
    lfs f1, 0x4(r3)
    fcmpo cr0, f1, f0
    mfcr r0
    extrwi r0, r0, 1, 1
    stw r0, 0x4(r3)
    b lbl_801CCEC8
lbl_801CDD98:
    cmplwi r24, 0x0
    bne lbl_801CDDB0
    addi r3, r31, 0x0
    li r4, 0x25e
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CDDB0:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CDDCC
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x25e
    bl __assert
lbl_801CDDCC:
    lfs f0, 0x4(r24)
    mr r3, r24
    stfs f0, 0xc(r1)
    bl HSD_SListRemove
    lfs f0, 0xc(r1)
    mr r24, r3
    lfs f1, 0x4(r3)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    mfcr r0
    extrwi r0, r0, 1, 2
    stw r0, 0x4(r3)
    b lbl_801CCEC8
lbl_801CDE00:
    cmplwi r24, 0x0
    bne lbl_801CDE18
    addi r3, r31, 0x0
    li r4, 0x263
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CDE18:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CDE34
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x263
    bl __assert
lbl_801CDE34:
    lfs f0, 0x4(r24)
    mr r3, r24
    stfs f0, 0xc(r1)
    bl HSD_SListRemove
    lfs f0, 0xc(r1)
    mr r24, r3
    lfs f1, 0x4(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    mfcr r0
    extrwi r0, r0, 1, 2
    stw r0, 0x4(r3)
    b lbl_801CCEC8
lbl_801CDE68:
    cmplwi r24, 0x0
    bne lbl_801CDE80
    addi r3, r31, 0x0
    li r4, 0x268
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CDE80:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CDE9C
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x268
    bl __assert
lbl_801CDE9C:
    lfs f0, 0x4(r24)
    mr r3, r24
    stfs f0, 0xc(r1)
    bl HSD_SListRemove
    lfs f0, 0xc(r1)
    mr r24, r3
    lfs f1, 0x4(r3)
    fcmpu cr0, f1, f0
    mfcr r0
    extrwi r0, r0, 1, 2
    stw r0, 0x4(r3)
    b lbl_801CCEC8
lbl_801CDECC:
    cmplwi r24, 0x0
    bne lbl_801CDEE4
    addi r3, r31, 0x0
    li r4, 0x26d
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CDEE4:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CDF00
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x26d
    bl __assert
lbl_801CDF00:
    lfs f0, 0x4(r24)
    mr r3, r24
    stfs f0, 0xc(r1)
    bl HSD_SListRemove
    lfs f0, 0xc(r1)
    mr r24, r3
    lfs f1, 0x4(r3)
    fcmpu cr0, f1, f0
    mfcr r0
    extrwi r0, r0, 1, 2
    xori r0, r0, 0x1
    stw r0, 0x4(r3)
    b lbl_801CCEC8
lbl_801CDF34:
    cmplwi r24, 0x0
    bne lbl_801CDF4C
    addi r3, r31, 0x0
    li r4, 0x272
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CDF4C:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CDF68
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x272
    bl __assert
lbl_801CDF68:
    lwz r22, 0x4(r24)
    mr r3, r24
    bl HSD_SListRemove
    lwz r0, 0x4(r3)
    mr r24, r3
    xor r0, r22, r0
    srawi r3, r0, 1
    and r0, r0, r22
    subf r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CDF98:
    cmplwi r24, 0x0
    bne lbl_801CDFB0
    addi r3, r31, 0x0
    li r4, 0x277
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CDFB0:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CDFCC
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x277
    bl __assert
lbl_801CDFCC:
    lwz r22, 0x4(r24)
    mr r3, r24
    bl HSD_SListRemove
    lwz r4, 0x4(r3)
    mr r24, r3
    xor r0, r4, r22
    srawi r3, r0, 1
    and r0, r0, r4
    subf r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CDFFC:
    cmplwi r24, 0x0
    bne lbl_801CE014
    addi r3, r31, 0x0
    li r4, 0x27c
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CE014:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CE030
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x27c
    bl __assert
lbl_801CE030:
    lwz r22, 0x4(r24)
    mr r3, r24
    bl HSD_SListRemove
    lwz r0, 0x4(r3)
    mr r24, r3
    srawi r4, r22, 31
    srwi r3, r0, 31
    subfc r0, r0, r22
    adde r0, r4, r3
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CE05C:
    cmplwi r24, 0x0
    bne lbl_801CE074
    addi r3, r31, 0x0
    li r4, 0x281
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CE074:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CE090
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x281
    bl __assert
lbl_801CE090:
    lwz r22, 0x4(r24)
    mr r3, r24
    bl HSD_SListRemove
    lwz r0, 0x4(r3)
    mr r24, r3
    srwi r4, r22, 31
    srawi r3, r0, 31
    subfc r0, r22, r0
    adde r0, r3, r4
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CE0BC:
    cmplwi r24, 0x0
    bne lbl_801CE0D4
    addi r3, r31, 0x0
    li r4, 0x286
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CE0D4:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CE0F0
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x286
    bl __assert
lbl_801CE0F0:
    lwz r22, 0x4(r24)
    mr r3, r24
    bl HSD_SListRemove
    lwz r0, 0x4(r3)
    mr r24, r3
    subf r0, r0, r22
    cntlzw r0, r0
    srwi r0, r0, 5
    stw r0, 0x4(r3)
    b lbl_801CCEC8
lbl_801CE118:
    cmplwi r24, 0x0
    bne lbl_801CE130
    addi r3, r31, 0x0
    li r4, 0x28b
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CE130:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CE14C
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x28b
    bl __assert
lbl_801CE14C:
    lwz r22, 0x4(r24)
    mr r3, r24
    bl HSD_SListRemove
    lwz r0, 0x4(r3)
    mr r24, r3
    subf r3, r0, r22
    subf r0, r22, r0
    or r0, r3, r0
    srwi r0, r0, 31
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CE178:
    cmplwi r24, 0x0
    bne lbl_801CE190
    addi r3, r31, 0x0
    li r4, 0x290
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CE190:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CE1AC
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x290
    bl __assert
lbl_801CE1AC:
    lwz r22, 0x4(r24)
    mr r3, r24
    bl HSD_SListRemove
    lwz r0, 0x4(r3)
    li r4, 0x0
    mr r24, r3
    cmpwi r0, 0x0
    beq lbl_801CE1D8
    cmpwi r22, 0x0
    beq lbl_801CE1D8
    li r4, 0x1
lbl_801CE1D8:
    stw r4, 0x4(r24)
    b lbl_801CCEC8
lbl_801CE1E0:
    cmplwi r24, 0x0
    bne lbl_801CE1F8
    addi r3, r31, 0x0
    li r4, 0x295
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CE1F8:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CE214
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x295
    bl __assert
lbl_801CE214:
    lwz r22, 0x4(r24)
    mr r3, r24
    bl HSD_SListRemove
    lwz r0, 0x4(r3)
    li r4, 0x0
    mr r24, r3
    cmpwi r0, 0x0
    bne lbl_801CE23C
    cmpwi r22, 0x0
    beq lbl_801CE240
lbl_801CE23C:
    li r4, 0x1
lbl_801CE240:
    stw r4, 0x4(r24)
    b lbl_801CCEC8
lbl_801CE248:
    cmplwi r24, 0x0
    bne lbl_801CE260
    addi r3, r31, 0x0
    li r4, 0x29a
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CE260:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CE27C
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x29a
    bl __assert
lbl_801CE27C:
    lwz r22, 0x4(r24)
    mr r3, r24
    bl HSD_SListRemove
    mr r24, r3
    lwz r3, 0x4(r3)
    li r0, 0x0
    cmpwi r3, 0x0
    bne lbl_801CE2A4
    cmpwi r22, 0x0
    bne lbl_801CE2B4
lbl_801CE2A4:
    cmpwi r3, 0x0
    beq lbl_801CE2B8
    cmpwi r22, 0x0
    bne lbl_801CE2B8
lbl_801CE2B4:
    li r0, 0x1
lbl_801CE2B8:
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CE2C0:
    cmplwi r24, 0x0
    bne lbl_801CE2D8
    addi r3, r31, 0x0
    li r4, 0x29f
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CE2D8:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CE2F4
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x29f
    bl __assert
lbl_801CE2F4:
    lwz r22, 0x4(r24)
    mr r3, r24
    bl HSD_SListRemove
    lwz r0, 0x4(r3)
    mr r24, r3
    and r0, r0, r22
    stw r0, 0x4(r3)
    b lbl_801CCEC8
lbl_801CE314:
    cmplwi r24, 0x0
    bne lbl_801CE32C
    addi r3, r31, 0x0
    li r4, 0x2a4
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CE32C:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CE348
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x2a4
    bl __assert
lbl_801CE348:
    lwz r22, 0x4(r24)
    mr r3, r24
    bl HSD_SListRemove
    lwz r0, 0x4(r3)
    mr r24, r3
    or r0, r0, r22
    stw r0, 0x4(r3)
    b lbl_801CCEC8
lbl_801CE368:
    cmplwi r24, 0x0
    bne lbl_801CE380
    addi r3, r31, 0x0
    li r4, 0x2a9
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CE380:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CE39C
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x2a9
    bl __assert
lbl_801CE39C:
    lwz r22, 0x4(r24)
    mr r3, r24
    bl HSD_SListRemove
    lwz r0, 0x4(r3)
    mr r24, r3
    xor r0, r0, r22
    stw r0, 0x4(r3)
    b lbl_801CCEC8
lbl_801CE3BC:
    cmplwi r24, 0x0
    bne lbl_801CE3D4
    addi r3, r31, 0x0
    li r4, 0x2af
    la r5, lbl_80276F0C(r13)
    bl __assert
lbl_801CE3D4:
    lwz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_801CE3F0
    addi r3, r31, 0x0
    addi r5, r31, 0x78
    li r4, 0x2af
    bl __assert
lbl_801CE3F0:
    lwz r22, 0x4(r24)
    mr r3, r24
    bl HSD_SListRemove
    lwz r23, 0x4(r3)
    mr r24, r3
    subf r3, r23, r22
    addi r3, r3, 0x1
    bl HSD_Randi
    add r0, r23, r3
    stw r0, 0x4(r24)
    b lbl_801CCEC8
lbl_801CE41C:
    addi r3, r31, 0x84
    crclr 6
    bl OSReport
    addi r3, r31, 0x0
    li r4, 0x2b5
    la r5, lbl_80276F08(r13)
    bl HSD_Panic
    b lbl_801CCEC8
lbl_801CE43C:
    addi r11, r1, 0x50
    bl _restgpr_22
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

#else
/* RKO (03/10/26 14:48) — T5.51: C del port de HSD_ByteCodeEval, escrito desde el asm de GNT4 (sin el C de melee/gnt4).
 * Máquina de pila: la pila es una HSD_SList (cabeza = cima) cuyo campo data guarda la palabra cruda, float o entero
 * según el opcode. Un opcode con operando (2-6, 0x3C, 0xFF) fija cuántos bytes leer (1, 2 o 4, big-endian) y el bucle
 * los lee antes de despacharlo. Se sigue el asm al pie de la letra:
 *  - los __assert/HSD_Panic no cortan (el asm sigue tras la llamada);
 *  - la cima se lee ANTES de HSD_SListRemove (que libera el nodo) y el resultado va al nodo siguiente;
 *  - coma flotante: deg↔rad en doble + frsp, funciones de MSL en doble + frsp, sqrtf en línea de MSL; los NaN con
 *    los bits de Gekko y los casos límite de MSL (pow, log, asin, acos, errno), porque un opcode entero puede leerlos;
 *  - fcmpo + ble/bge saltan con NaN: «a > b» y «a < b» en C, nunca !(a <= b);
 *  - punteros que el asm lee sin comprobar (args[operando], p->next) con GP_RAW y aritmética de 32 bits. */
#include "game/sdk.h"   /* gnames.h: __assert → la del DOL, no la de glibc */
#include "guest/ppcfp.h"
#include "guest/ppcint.h"
#include "sysdolphin/mobj.h"   /* HSD_SList (next +0x0, data +0x4) */
#include <math.h>
#include <string.h>

/* cadenas de .data: +0x00 "bytecode.c", +0x0C "operand < nb_args", +0x20 "specified stack doesn't exist (%d).\n",
 * +0x48 "not yet implemented.\n", +0x60 "unexpected byte code.\n", +0x78 "stack->next",
 * +0x84 "unexpected opcode 0x%x.\n" */
extern char lbl_8021B088[];
extern char lbl_80276F08[];   /* "" (mensaje de HSD_Panic) */
extern char lbl_80276F0C[];   /* "stack" */
extern gf32 lbl_8027C280;     /* 0.0f */
extern gf64 lbl_8027C288;     /* π/180 */
extern gf64 lbl_8027C290;     /* 180/π */
extern gf64 lbl_8027C298;     /* 0.5 */
extern gf64 lbl_8027C2A0;     /* 3.0 */
extern gf32 lbl_8027C2A8;     /* π/2 */
extern gf32 lbl_8027C2AC;     /* -π/2 */
/* RKO (22/10/26 11:20) — T5.73: la libm de MSL (port/src/os/msl_math.c) en vez de la del host con parches: msl_* ya da
 * los NaN de Gekko, __float_nan con |x| > 1 en asin/acos, los casos de pow (y = 0,5, (±1)^±inf…) y errno = EDOM en log
 * y pow, así que bc_dnan, bc_pow y el errno a mano de log sobran. */
f64 msl_sin(f64 x);
f64 msl_cos(f64 x);
f64 msl_tan(f64 x);
f64 msl_asin(f64 x);
f64 msl_acos(f64 x);
f64 msl_atan(f64 x);
f64 msl_atan2(f64 y, f64 x);
f64 msl_exp(f64 x);
f64 msl_log(f64 x);
f64 msl_pow(f64 x, f64 y);
f64 msl_fmod(f64 x, f64 y);

void __assert(char* file, int line, char* cond);
void HSD_Panic(char* file, int line, char* msg);
HSD_SList* HSD_SListPrepend(HSD_SList* list, void* data);
HSD_SList* HSD_SListRemove(HSD_SList* list);
s32 HSD_Randi(s32 n);
f32 HSD_Randf(void);

#define BC_FILE    lbl_8021B088
#define BC_NEXT(s) (((gu32*)(s))[0].v)   /* next en crudo */
#define BC_U(s)    (((gu32*)(s))[1].v)   /* data como palabra */
#define BC_S(s)    (((gs32*)(s))[1].v)   /* data como entero */
#define BC_F(s)    (((gf32*)(s))[1].v)   /* data como float */
/* RKO (07/11/26 12:30) — T7.12b (A): GP_RAW (la palabra vuelve igual por el DP_SET_RAW de HSD_SListPrepend, también con base variable) */
#define BC_PUSH(s, w) HSD_SListPrepend((s), GP_RAW(void, (u32)(w)))

/* unario: hace falta la cima */
#define BC_NEED1(line)                                 \
    do {                                               \
        if (stack == NULL) {                           \
            __assert(BC_FILE, (line), lbl_80276F0C);   \
        }                                              \
    } while (0)
/* binario: cima y siguiente */
#define BC_NEED2(line)                                    \
    do {                                                  \
        BC_NEED1(line);                                   \
        if (BC_NEXT(stack) == 0) {                        \
            __assert(BC_FILE, (line), BC_FILE + 0x78);    \
        }                                                 \
    } while (0)

/* RKO (03/10/26 14:54) — T5.51: NaN de Gekko. x86 genera el NaN por defecto con el signo puesto (0xFFC00000) y, con
 * dos NaN, GCC puede conmutar los operandos; Gekko da 0x7FC00000 o el primer NaN de (frA, frB) silenciado. Aquí los
 * bits importan: la pila mezcla floats y enteros, y un opcode entero posterior ve el NaN como palabra (ppcdiff lo vio
 * con 0/0 seguido de |x| entero: 0x7FC00000 en el asm, 0x00400000 en el C). */
static f32 bc_bits2f(u32 b) {
    f32 f;

    memcpy(&f, &b, 4);
    return f;
}
static f32 bc_nan(f32 r, f32 a, f32 b) {
    u32 w;

    if (!isnan(r)) return r;
    if (isnan(a)) {
        memcpy(&w, &a, 4);
        return bc_bits2f(w | 0x00400000u);
    }
    if (isnan(b)) {
        memcpy(&w, &b, 4);
        return bc_bits2f(w | 0x00400000u);
    }
    return bc_bits2f(0x7FC00000u);
}
/* raíz de MSL: frsqrte y n pasos de Newton en doble (0.5 y 3.0; fnmsub fusionado, un NaN no cambia de signo); devuelve
 * x · r en doble. El sqrtf en línea hace 3 pasos y frsp (la de pow con y = 0.5, 4 pasos y sin frsp, está en msl_pow). */
static f64 bc_newton(f32 x, int steps) {
    f64 r = PPC_FRSQRTE(x), t;
    int n;

    for (n = 0; n < steps; n++) {
        t = r * r;
        r = lbl_8027C298.v * r;
        t = PPC_FMSUB(x, t, lbl_8027C2A0.v);
        if (!isnan(t)) t = -t;
        r = r * t;
    }
    return (f64)x * r;
}
static f32 bc_sqrtf(f32 x) { return PPC_FRSP(bc_newton(x, 3)); }

/* deg → rad en doble, frsp, función de MSL, frsp */
static f32 bc_trig(f64 (*fn)(f64), f32 deg) {
    f32 rad = PPC_FRSP(lbl_8027C288.v * (f64)deg);

    return PPC_FRSP(fn(rad));
}

/* RKO (03/10/26 15:01) — T5.51: función inversa de MSL, frsp, rad → deg en doble, frsp. asin y acos de MSL devuelven
 * __float_nan (0x7FFFFFFF) con |x| > 1, ±inf o NaN; atan propaga el NaN (x + x). (T5.73: lo hacen msl_asin/msl_acos.) */
static f32 bc_inv(f64 (*fn)(f64), f32 x) {
    f32 rad;

    rad = PPC_FRSP(fn(x));
    return PPC_FRSP(lbl_8027C290.v * (f64)rad);
}

f32 HSD_ByteCodeEval(void* code, void* args, u32 nb_args) {
    u8* pc = (u8*)code;
    HSD_SList* stack = NULL;
    s32 nbytes = 0;
    u32 operand = 0;
    s32 op = 0;
    u32 i;
    u32 bu;
    f32 bf, af, res;
    s32 bi, ai;

    if (pc == NULL) {
        return lbl_8027C280.v;
    }
    for (;;) {
        if (nbytes > 0) {
            /* operando big-endian del opcode anterior */
            do {
                operand = (operand << 8) | *pc++;
            } while (--nbytes != 0);
            switch (op) {
            case 0x02: /* empujar args[operando] */
                if (!(operand < nb_args)) {
                    __assert(BC_FILE, 0x119, BC_FILE + 0xC);
                }
                stack = BC_PUSH(stack, GP_RAW(gu32, GA_RAW(args) + (operand << 2))->v);
                break;
            case 0x06: /* empujar la palabra inmediata */
                stack = BC_PUSH(stack, operand);
                break;
            case 0x03: /* sacar y saltar si no es cero */
                BC_NEED1(0x133);
                if (BC_U(stack) != 0) {
                    pc = GP_RAW(u8, GA_RAW(pc) + operand);
                }
                stack = HSD_SListRemove(stack);
                break;
            case 0x04: /* saltar */
                pc = GP_RAW(u8, GA_RAW(pc) + operand);
                break;
            case 0x05: /* sacar n */
                for (i = 0; i < operand; i++) {
                    stack = HSD_SListRemove(stack);
                }
                break;
            case 0x3C: { /* empujar una copia del elemento n (0 = cima) */
                HSD_SList* p = stack;

                for (i = 0; p != NULL && i < operand; i++) {
                    p = GP_RAW(HSD_SList, BC_NEXT(p));
                }
                if (p == NULL) {
                    OSReport(BC_FILE + 0x20, operand);
                    HSD_Panic(BC_FILE, 0x12B, lbl_80276F08);
                } else {
                    stack = BC_PUSH(stack, BC_U(p));
                }
                break;
            }
            case 0xFF:
                HSD_Panic(BC_FILE, 0x143, BC_FILE + 0x48);
                /* FALLTHROUGH - sigue en el default, como el asm */
            default:
                HSD_Panic(BC_FILE, 0x146, BC_FILE + 0x60);
                break;
            }
            continue;
        }

        op = *pc++;
        switch (op) {
        case 0x00: /* nada */
            break;
        case 0x01: /* fin: devuelve la cima y vacía la pila */
            BC_NEED1(0x153);
            res = BC_F(stack);
            while (stack != NULL) {
                stack = HSD_SListRemove(stack);
            }
            return res;
        case 0x05: case 0x3C: case 0xFF: /* operando de 1 byte */
            nbytes = 1;
            operand = 0;
            break;
        case 0x02: case 0x03: case 0x04: /* operando de 2 bytes */
            nbytes = 2;
            operand = 0;
            break;
        case 0x06: /* operando de 4 bytes */
            nbytes = 4;
            operand = 0;
            break;

        /* ---- unarios sobre la cima ---- */
        case 0x07: /* float → entero (fctiwz) */
            BC_NEED1(0x178);
            BC_S(stack) = PPC_FCTIWZ(BC_F(stack));
            break;
        case 0x08: /* entero → float */
            BC_NEED1(0x17D);
            BC_F(stack) = (f32)BC_S(stack);
            break;
        case 0x09: /* -x (float) */
            BC_NEED1(0x183);
            BC_F(stack) = -BC_F(stack);
            break;
        case 0x0A: /* -x (entero) */
            BC_NEED1(0x189);
            BC_U(stack) = 0u - BC_U(stack);
            break;
        case 0x0B: /* 0 o 1 al azar */
            BC_NEED1(0x18F);
            BC_S(stack) = HSD_Randi(2);
            break;
        case 0x0C: /* [0, 1) al azar */
            BC_NEED1(0x195);
            BC_F(stack) = HSD_Randf();
            break;
        case 0x0D: /* sin(grados) */
            BC_NEED1(0x19B);
            BC_F(stack) = bc_trig(msl_sin, BC_F(stack));
            break;
        case 0x0E: /* cos(grados) */
            BC_NEED1(0x1A1);
            BC_F(stack) = bc_trig(msl_cos, BC_F(stack));
            break;
        case 0x0F: /* tan(grados) */
            BC_NEED1(0x1A7);
            BC_F(stack) = bc_trig(msl_tan, BC_F(stack));
            break;
        case 0x10: /* asin en grados */
            BC_NEED1(0x1AD);
            BC_F(stack) = bc_inv(msl_asin, BC_F(stack));
            break;
        case 0x11: /* acos en grados */
            BC_NEED1(0x1B3);
            BC_F(stack) = bc_inv(msl_acos, BC_F(stack));
            break;
        case 0x12: /* atan en grados */
            BC_NEED1(0x1B9);
            BC_F(stack) = bc_inv(msl_atan, BC_F(stack));
            break;
        case 0x13: /* log */
            BC_NEED1(0x1BF);
            af = BC_F(stack);
            BC_F(stack) = PPC_FRSP(msl_log(af));   /* EDOM con negativo, -inf o -NaN (log(-0) = -inf sin errno) */
            break;
        case 0x14: /* exp */
            BC_NEED1(0x1C5);
            af = BC_F(stack);
            BC_F(stack) = PPC_FRSP(msl_exp(af));
            break;
        case 0x15: /* |x| (float): fcmpo + bge, solo si x < 0 */
            BC_NEED1(0x1CB);
            af = BC_F(stack);
            if (af < lbl_8027C280.v) {
                BC_F(stack) = -af;
            }
            break;
        case 0x16: /* sqrtf en línea: fcmpo + ble, solo si x > 0 */
            BC_NEED1(0x1DA);
            af = BC_F(stack);
            if (af > lbl_8027C280.v) {
                BC_F(stack) = bc_sqrtf(af);
            }
            break;
        case 0x28: /* |x| (entero) */
            BC_NEED1(0x1D3);
            if (BC_S(stack) < 0) {
                BC_U(stack) = 0u - BC_U(stack);
            }
            break;
        case 0x31: /* !x */
            BC_NEED1(0x1E0);
            BC_U(stack) = BC_U(stack) == 0;
            break;

        /* ---- binarios float: b = cima, a = siguiente; el resultado sustituye a «a» ---- */
        case 0x17: case 0x18: case 0x19: case 0x1A: case 0x1B: case 0x21: case 0x22: case 0x23: case 0x26:
        case 0x33: case 0x34: case 0x35: case 0x36: case 0x37: case 0x38: {
            static const u16 line[0x39 - 0x17] = {
                [0x17 - 0x17] = 0x1F5, [0x18 - 0x17] = 0x1FB, [0x19 - 0x17] = 0x201, [0x1A - 0x17] = 0x207,
                [0x1B - 0x17] = 0x20D, [0x21 - 0x17] = 0x22C, [0x22 - 0x17] = 0x232, [0x23 - 0x17] = 0x239,
                [0x26 - 0x17] = 0x24E, [0x33 - 0x17] = 0x254, [0x34 - 0x17] = 0x259, [0x35 - 0x17] = 0x25E,
                [0x36 - 0x17] = 0x263, [0x37 - 0x17] = 0x268, [0x38 - 0x17] = 0x26D,
            };
            BC_NEED2(line[op - 0x17]);
            bu = BC_U(stack);
            bf = BC_F(stack);
            stack = HSD_SListRemove(stack);
            af = BC_F(stack);
            switch (op) {
            case 0x17: BC_F(stack) = bc_nan(af + bf, af, bf); break;
            case 0x18: BC_F(stack) = bc_nan(af - bf, af, bf); break;
            case 0x19: BC_F(stack) = bc_nan(af * bf, af, bf); break;
            case 0x1A: BC_F(stack) = bc_nan(af / bf, af, bf); break;
            case 0x1B: BC_F(stack) = PPC_FRSP(msl_fmod(af, bf)); break;
            case 0x21: BC_F(stack) = PPC_FRSP(msl_pow(af, bf)); break;
            case 0x22: /* mínimo: fcmpo + ble → solo si a > b se pone b */
                if (af > bf) BC_U(stack) = bu;
                break;
            case 0x23: /* máximo: fcmpo + bge → solo si a < b se pone b */
                if (af < bf) BC_U(stack) = bu;
                break;
            case 0x26: /* atan2(a, b) en grados; con b == 0 (fcmpu), ±90 según a >= 0 */
                if (lbl_8027C280.v != bf) {
                    res = PPC_FRSP(msl_atan2(af, bf));
                } else if (af >= lbl_8027C280.v) {
                    res = lbl_8027C2A8.v;
                } else {
                    res = lbl_8027C2AC.v;
                }
                BC_F(stack) = PPC_FRSP(lbl_8027C290.v * (f64)res);
                break;
            case 0x33: BC_U(stack) = af < bf; break;
            case 0x34: BC_U(stack) = af > bf; break;
            case 0x35: BC_U(stack) = af <= bf; break;   /* cror lt|eq: NaN → 0 */
            case 0x36: BC_U(stack) = af >= bf; break;   /* cror gt|eq: NaN → 0 */
            case 0x37: BC_U(stack) = af == bf; break;
            case 0x38: BC_U(stack) = af != bf; break;   /* eq ^ 1: NaN → 1 */
            }
            break;
        }

        /* ---- binarios enteros: b = cima, a = siguiente ---- */
        case 0x1C: case 0x1D: case 0x1E: case 0x1F: case 0x20: case 0x24: case 0x25: case 0x27: case 0x29:
        case 0x2A: case 0x2B: case 0x2C: case 0x2D: case 0x2E: case 0x2F: case 0x30: case 0x32: case 0x39:
        case 0x3A: case 0x3B: {
            static const u16 line[0x3C - 0x1C] = {
                [0x1C - 0x1C] = 0x213, [0x1D - 0x1C] = 0x218, [0x1E - 0x1C] = 0x21D, [0x1F - 0x1C] = 0x222,
                [0x20 - 0x1C] = 0x227, [0x24 - 0x1C] = 0x240, [0x25 - 0x1C] = 0x247, [0x27 - 0x1C] = 0x2AF,
                [0x29 - 0x1C] = 0x272, [0x2A - 0x1C] = 0x277, [0x2B - 0x1C] = 0x27C, [0x2C - 0x1C] = 0x281,
                [0x2D - 0x1C] = 0x286, [0x2E - 0x1C] = 0x28B, [0x2F - 0x1C] = 0x290, [0x30 - 0x1C] = 0x295,
                [0x32 - 0x1C] = 0x29A, [0x39 - 0x1C] = 0x29F, [0x3A - 0x1C] = 0x2A4, [0x3B - 0x1C] = 0x2A9,
            };
            BC_NEED2(line[op - 0x1C]);
            bi = BC_S(stack);
            stack = HSD_SListRemove(stack);
            ai = BC_S(stack);
            switch (op) {
            case 0x1C: BC_U(stack) = (u32)ai + (u32)bi; break;
            case 0x1D: BC_U(stack) = (u32)ai - (u32)bi; break;
            case 0x1E: BC_U(stack) = (u32)ai * (u32)bi; break;
            case 0x1F: BC_S(stack) = PPC_DIVW(ai, bi); break;
            case 0x20: BC_S(stack) = PPC_MODW(ai, bi); break;
            case 0x24: /* mínimo: cmpw + ble */
                if (ai > bi) BC_S(stack) = bi;
                break;
            case 0x25: /* máximo: cmpw + bge */
                if (ai < bi) BC_S(stack) = bi;
                break;
            case 0x27: /* entero al azar en [a, b] */
                BC_U(stack) = (u32)ai + (u32)HSD_Randi((s32)((u32)bi - (u32)ai + 1u));
                break;
            case 0x29: BC_U(stack) = ai < bi; break;
            case 0x2A: BC_U(stack) = ai > bi; break;
            case 0x2B: BC_U(stack) = ai <= bi; break;
            case 0x2C: BC_U(stack) = ai >= bi; break;
            case 0x2D: BC_U(stack) = ai == bi; break;
            case 0x2E: BC_U(stack) = ai != bi; break;
            case 0x2F: BC_U(stack) = ai != 0 && bi != 0; break;
            case 0x30: BC_U(stack) = ai != 0 || bi != 0; break;
            case 0x32: BC_U(stack) = (ai == 0 && bi != 0) || (ai != 0 && bi == 0); break;
            case 0x39: BC_U(stack) = (u32)ai & (u32)bi; break;
            case 0x3A: BC_U(stack) = (u32)ai | (u32)bi; break;
            case 0x3B: BC_U(stack) = (u32)ai ^ (u32)bi; break;
            }
            break;
        }

        default: /* 0x3D-0xFE */
            OSReport(BC_FILE + 0x84, op);
            HSD_Panic(BC_FILE, 0x2B5, lbl_80276F08);
            break;
        }
    }
}
#endif
