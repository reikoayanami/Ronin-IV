/* RKO (27/09/26 15:06) — RKO (27/09/26 15:06) — T5.36: 3.er trozo de HSD controller.c (0x801C31E0-0x801C4550, G4NJDA): recorte de sticks y gatillos, conversión del stick a direcciones, estado maestro desde la cola de lecturas (con repetición) y estado copia. Decomp propio a partir del asm de GNT4 (KAR solo como referencia: su sysdolphin deriva de doldecomp/kar). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_PadRumbleOffH();
void HSD_PadRumbleRemoveAll();
void OSDisableInterrupts();
void OSRestoreInterrupts();
void PADRecalibrate();
void _restgpr_24();
void _savegpr_24();
void atan2();
extern u8 lbl_80205970[];
extern u8 lbl_8024C7C0[];
extern u8 lbl_8024C7F4[];
extern const gf32 lbl_8027C0B8;
extern const gf64 lbl_8027C0C0;
extern const gf64 lbl_8027C0C8;
extern const gf32 lbl_8027C0D0;
extern const gf64 lbl_8027C0D8;
extern const gf32 lbl_8027C0E0;
extern const gf32 lbl_8027C0E4;
extern const gf32 lbl_8027C0E8;
extern const gf64 lbl_8027C0F0;
extern const gf64 lbl_8027C0F8;
extern const gf64 lbl_8027C100;
extern const gf64 lbl_8027C108;
extern const gf64 lbl_8027C110;
void HSD_PadClamp();
void HSD_PadADConvert();
void HSD_PadRenewMasterStatus();
void HSD_PadRenewCopyStatus();
void HSD_PadReset();

asm void HSD_PadClamp() {
    nofralloc
    lis r4, lbl_8024C7C0@ha
    stwu r1, -0x70(r1)
    addi r4, r4, lbl_8024C7C0@l
    lbz r0, 0x1c(r4)
    cmpwi r0, 0x0
    beq lbl_801C31FC
    b lbl_801C387C
lbl_801C31FC:
    lbz r0, 0x18(r3)
    lis r5, 0x4330
    lbz r7, 0x19(r3)
    extsb r0, r0
    stw r5, 0x18(r1)
    xoris r6, r0, 0x8000
    extsb r0, r7
    xoris r0, r0, 0x8000
    stw r6, 0x1c(r1)
    lfd f4, lbl_8027C0D8(r2)
    lfd f0, 0x18(r1)
    stw r6, 0x24(r1)
    fsubs f3, f0, f4
    lfs f1, lbl_8027C0B8(r2)
    stw r5, 0x20(r1)
    lbz r9, 0x1e(r4)
    lfd f0, 0x20(r1)
    stw r0, 0x2c(r1)
    fsubs f2, f0, f4
    lbz r8, 0x1f(r4)
    stw r5, 0x28(r1)
    lbz r7, 0x1d(r4)
    lfd f0, 0x28(r1)
    fmuls f3, f3, f2
    stw r0, 0x34(r1)
    fsubs f2, f0, f4
    stw r5, 0x30(r1)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f4
    fmuls f0, f2, f0
    fadds f0, f3, f0
    fcmpo cr0, f0, f1
    ble lbl_801C32CC
    frsqrte f2, f0
    lfd f4, lbl_8027C0C0(r2)
    lfd f3, lbl_8027C0C8(r2)
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f0, f1, f3
    fmul f2, f2, f1
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f0, f1, f3
    fmul f2, f2, f1
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f0, f1, f3
    fmul f1, f2, f1
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0x14(r1)
    lfs f0, 0x14(r1)
lbl_801C32CC:
    extsb r0, r8
    lis r6, 0x4330
    xoris r0, r0, 0x8000
    stw r6, 0x30(r1)
    lfd f5, lbl_8027C0D8(r2)
    stw r0, 0x34(r1)
    lfd f1, 0x30(r1)
    fsubs f1, f1, f5
    fcmpo cr0, f0, f1
    bge lbl_801C3304
    li r0, 0x0
    stb r0, 0x19(r3)
    stb r0, 0x18(r3)
    b lbl_801C353C
lbl_801C3304:
    extsb r0, r9
    stw r6, 0x30(r1)
    xoris r5, r0, 0x8000
    stw r5, 0x34(r1)
    lfd f1, 0x30(r1)
    fsubs f1, f1, f5
    fcmpo cr0, f0, f1
    ble lbl_801C3468
    lbz r0, 0x18(r3)
    stw r6, 0x30(r1)
    extsb r0, r0
    lfs f1, lbl_8027C0B8(r2)
    xoris r0, r0, 0x8000
    stw r5, 0x2c(r1)
    stw r0, 0x34(r1)
    stw r6, 0x28(r1)
    lfd f3, 0x30(r1)
    lfd f2, 0x28(r1)
    fsubs f3, f3, f5
    stw r6, 0x18(r1)
    fsubs f2, f2, f5
    stw r5, 0x3c(r1)
    fmuls f3, f3, f2
    stw r6, 0x38(r1)
    lfd f2, 0x38(r1)
    fdivs f3, f3, f0
    stw r6, 0x48(r1)
    stw r6, 0x50(r1)
    stw r6, 0x58(r1)
    stw r6, 0x60(r1)
    fctiwz f3, f3
    fsubs f2, f2, f5
    stfd f3, 0x20(r1)
    lwz r0, 0x24(r1)
    stb r0, 0x18(r3)
    lbz r0, 0x19(r3)
    extsb r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x1c(r1)
    lfd f3, 0x18(r1)
    fsubs f3, f3, f5
    fmuls f2, f3, f2
    fdivs f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x40(r1)
    lwz r0, 0x44(r1)
    stb r0, 0x19(r3)
    lbz r0, 0x18(r3)
    lbz r6, 0x19(r3)
    extsb r0, r0
    xoris r5, r0, 0x8000
    extsb r0, r6
    xoris r0, r0, 0x8000
    stw r5, 0x4c(r1)
    stw r5, 0x54(r1)
    lfd f2, 0x48(r1)
    stw r0, 0x5c(r1)
    lfd f0, 0x50(r1)
    fsubs f4, f2, f5
    stw r0, 0x64(r1)
    lfd f2, 0x58(r1)
    fsubs f3, f0, f5
    lfd f0, 0x60(r1)
    fsubs f2, f2, f5
    fsubs f0, f0, f5
    fmuls f3, f4, f3
    fmuls f0, f2, f0
    fadds f0, f3, f0
    fcmpo cr0, f0, f1
    ble lbl_801C3468
    frsqrte f2, f0
    lfd f4, lbl_8027C0C0(r2)
    lfd f3, lbl_8027C0C8(r2)
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f0, f1, f3
    fmul f2, f2, f1
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f0, f1, f3
    fmul f2, f2, f1
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f0, f1, f3
    fmul f1, f2, f1
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0x10(r1)
    lfs f0, 0x10(r1)
lbl_801C3468:
    cmplwi r7, 0x1
    bne lbl_801C353C
    lfs f1, lbl_8027C0D0(r2)
    fcmpo cr0, f0, f1
    ble lbl_801C353C
    lbz r6, 0x18(r3)
    lis r5, 0x4330
    extsb r0, r8
    stw r5, 0x58(r1)
    extsb r6, r6
    lfd f4, lbl_8027C0D8(r2)
    xoris r6, r6, 0x8000
    xoris r0, r0, 0x8000
    stw r6, 0x5c(r1)
    lfd f1, 0x58(r1)
    stw r0, 0x54(r1)
    fsubs f2, f1, f4
    stw r5, 0x50(r1)
    lfd f1, 0x50(r1)
    stw r6, 0x64(r1)
    fsubs f1, f1, f4
    stw r5, 0x60(r1)
    fmuls f1, f2, f1
    lfd f2, 0x60(r1)
    stw r5, 0x38(r1)
    fsubs f3, f2, f4
    fdivs f2, f1, f0
    stw r0, 0x34(r1)
    stw r5, 0x30(r1)
    lfd f1, 0x30(r1)
    stw r5, 0x40(r1)
    fsubs f2, f3, f2
    fsubs f1, f1, f4
    fctiwz f2, f2
    stfd f2, 0x48(r1)
    lwz r0, 0x4c(r1)
    stb r0, 0x18(r3)
    lbz r0, 0x19(r3)
    extsb r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x3c(r1)
    lfd f2, 0x38(r1)
    stw r0, 0x44(r1)
    fsubs f2, f2, f4
    lfd f3, 0x40(r1)
    fmuls f1, f2, f1
    fsubs f2, f3, f4
    fdivs f0, f1, f0
    fsubs f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r0, 0x2c(r1)
    stb r0, 0x19(r3)
lbl_801C353C:
    lbz r0, 0x1a(r3)
    lis r5, 0x4330
    lbz r7, 0x1b(r3)
    extsb r0, r0
    stw r5, 0x60(r1)
    xoris r6, r0, 0x8000
    extsb r0, r7
    xoris r0, r0, 0x8000
    stw r6, 0x64(r1)
    lfd f4, lbl_8027C0D8(r2)
    lfd f0, 0x60(r1)
    stw r6, 0x5c(r1)
    fsubs f3, f0, f4
    lfs f1, lbl_8027C0B8(r2)
    stw r5, 0x58(r1)
    lbz r9, 0x1e(r4)
    lfd f0, 0x58(r1)
    stw r0, 0x54(r1)
    fsubs f2, f0, f4
    lbz r8, 0x1f(r4)
    stw r5, 0x50(r1)
    lbz r7, 0x1d(r4)
    lfd f0, 0x50(r1)
    fmuls f3, f3, f2
    stw r0, 0x4c(r1)
    fsubs f2, f0, f4
    stw r5, 0x48(r1)
    lfd f0, 0x48(r1)
    fsubs f0, f0, f4
    fmuls f0, f2, f0
    fadds f0, f3, f0
    fcmpo cr0, f0, f1
    ble lbl_801C360C
    frsqrte f2, f0
    lfd f4, lbl_8027C0C0(r2)
    lfd f3, lbl_8027C0C8(r2)
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f0, f1, f3
    fmul f2, f2, f1
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f0, f1, f3
    fmul f2, f2, f1
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f0, f1, f3
    fmul f1, f2, f1
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0xc(r1)
    lfs f0, 0xc(r1)
lbl_801C360C:
    extsb r0, r8
    lis r6, 0x4330
    xoris r0, r0, 0x8000
    stw r6, 0x60(r1)
    lfd f5, lbl_8027C0D8(r2)
    stw r0, 0x64(r1)
    lfd f1, 0x60(r1)
    fsubs f1, f1, f5
    fcmpo cr0, f0, f1
    bge lbl_801C3644
    li r0, 0x0
    stb r0, 0x1b(r3)
    stb r0, 0x1a(r3)
    b lbl_801C387C
lbl_801C3644:
    extsb r0, r9
    stw r6, 0x60(r1)
    xoris r5, r0, 0x8000
    stw r5, 0x64(r1)
    lfd f1, 0x60(r1)
    fsubs f1, f1, f5
    fcmpo cr0, f0, f1
    ble lbl_801C37A8
    lbz r0, 0x1a(r3)
    stw r6, 0x60(r1)
    extsb r0, r0
    lfs f1, lbl_8027C0B8(r2)
    xoris r0, r0, 0x8000
    stw r5, 0x5c(r1)
    stw r0, 0x64(r1)
    stw r6, 0x58(r1)
    lfd f3, 0x60(r1)
    lfd f2, 0x58(r1)
    fsubs f3, f3, f5
    stw r6, 0x48(r1)
    fsubs f2, f2, f5
    stw r5, 0x44(r1)
    fmuls f3, f3, f2
    stw r6, 0x40(r1)
    lfd f2, 0x40(r1)
    fdivs f3, f3, f0
    stw r6, 0x30(r1)
    stw r6, 0x28(r1)
    stw r6, 0x20(r1)
    stw r6, 0x18(r1)
    fctiwz f3, f3
    fsubs f2, f2, f5
    stfd f3, 0x50(r1)
    lwz r0, 0x54(r1)
    stb r0, 0x1a(r3)
    lbz r0, 0x1b(r3)
    extsb r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x4c(r1)
    lfd f3, 0x48(r1)
    fsubs f3, f3, f5
    fmuls f2, f3, f2
    fdivs f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r0, 0x3c(r1)
    stb r0, 0x1b(r3)
    lbz r0, 0x1a(r3)
    lbz r6, 0x1b(r3)
    extsb r0, r0
    xoris r5, r0, 0x8000
    extsb r0, r6
    xoris r0, r0, 0x8000
    stw r5, 0x34(r1)
    stw r5, 0x2c(r1)
    lfd f2, 0x30(r1)
    stw r0, 0x24(r1)
    lfd f0, 0x28(r1)
    fsubs f4, f2, f5
    stw r0, 0x1c(r1)
    lfd f2, 0x20(r1)
    fsubs f3, f0, f5
    lfd f0, 0x18(r1)
    fsubs f2, f2, f5
    fsubs f0, f0, f5
    fmuls f3, f4, f3
    fmuls f0, f2, f0
    fadds f0, f3, f0
    fcmpo cr0, f0, f1
    ble lbl_801C37A8
    frsqrte f2, f0
    lfd f4, lbl_8027C0C0(r2)
    lfd f3, lbl_8027C0C8(r2)
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f0, f1, f3
    fmul f2, f2, f1
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f0, f1, f3
    fmul f2, f2, f1
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f0, f1, f3
    fmul f1, f2, f1
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0x8(r1)
    lfs f0, 0x8(r1)
lbl_801C37A8:
    cmplwi r7, 0x1
    bne lbl_801C387C
    lfs f1, lbl_8027C0D0(r2)
    fcmpo cr0, f0, f1
    ble lbl_801C387C
    lbz r6, 0x1a(r3)
    lis r5, 0x4330
    extsb r0, r8
    stw r5, 0x58(r1)
    extsb r6, r6
    lfd f4, lbl_8027C0D8(r2)
    xoris r6, r6, 0x8000
    xoris r0, r0, 0x8000
    stw r6, 0x5c(r1)
    lfd f1, 0x58(r1)
    stw r0, 0x54(r1)
    fsubs f2, f1, f4
    stw r5, 0x50(r1)
    lfd f1, 0x50(r1)
    stw r6, 0x64(r1)
    fsubs f1, f1, f4
    stw r5, 0x60(r1)
    fmuls f1, f2, f1
    lfd f2, 0x60(r1)
    stw r5, 0x38(r1)
    fsubs f3, f2, f4
    fdivs f2, f1, f0
    stw r0, 0x34(r1)
    stw r5, 0x30(r1)
    lfd f1, 0x30(r1)
    stw r5, 0x40(r1)
    fsubs f2, f3, f2
    fsubs f1, f1, f4
    fctiwz f2, f2
    stfd f2, 0x48(r1)
    lwz r0, 0x4c(r1)
    stb r0, 0x1a(r3)
    lbz r0, 0x1b(r3)
    extsb r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x3c(r1)
    lfd f2, 0x38(r1)
    stw r0, 0x44(r1)
    fsubs f2, f2, f4
    lfd f3, 0x40(r1)
    fmuls f1, f2, f1
    fsubs f2, f3, f4
    fdivs f0, f1, f0
    fsubs f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r0, 0x2c(r1)
    stb r0, 0x1b(r3)
lbl_801C387C:
    lbz r5, 0x22(r4)
    lbz r7, 0x1c(r3)
    lbz r6, 0x21(r4)
    cmplw r7, r5
    lbz r0, 0x20(r4)
    bge lbl_801C38A0
    li r0, 0x0
    stb r0, 0x1c(r3)
    b lbl_801C38C0
lbl_801C38A0:
    cmplw r7, r6
    ble lbl_801C38AC
    stb r6, 0x1c(r3)
lbl_801C38AC:
    cmplwi r0, 0x1
    bne lbl_801C38C0
    lbz r0, 0x1c(r3)
    subf r0, r5, r0
    stb r0, 0x1c(r3)
lbl_801C38C0:
    lbz r5, 0x22(r4)
    lbz r7, 0x1d(r3)
    lbz r6, 0x21(r4)
    cmplw r7, r5
    lbz r0, 0x20(r4)
    bge lbl_801C38E4
    li r0, 0x0
    stb r0, 0x1d(r3)
    b lbl_801C3904
lbl_801C38E4:
    cmplw r7, r6
    ble lbl_801C38F0
    stb r6, 0x1d(r3)
lbl_801C38F0:
    cmplwi r0, 0x1
    bne lbl_801C3904
    lbz r0, 0x1d(r3)
    subf r0, r5, r0
    stb r0, 0x1d(r3)
lbl_801C3904:
    lbz r5, 0x25(r4)
    lbz r7, 0x1e(r3)
    lbz r6, 0x24(r4)
    cmplw r7, r5
    lbz r0, 0x23(r4)
    bge lbl_801C3928
    li r0, 0x0
    stb r0, 0x1e(r3)
    b lbl_801C3948
lbl_801C3928:
    cmplw r7, r6
    ble lbl_801C3934
    stb r6, 0x1e(r3)
lbl_801C3934:
    cmplwi r0, 0x1
    bne lbl_801C3948
    lbz r0, 0x1e(r3)
    subf r0, r5, r0
    stb r0, 0x1e(r3)
lbl_801C3948:
    lbz r5, 0x25(r4)
    lbz r7, 0x1f(r3)
    lbz r6, 0x24(r4)
    cmplw r7, r5
    lbz r0, 0x23(r4)
    bge lbl_801C396C
    li r0, 0x0
    stb r0, 0x1f(r3)
    b lbl_801C398C
lbl_801C396C:
    cmplw r7, r6
    ble lbl_801C3978
    stb r6, 0x1f(r3)
lbl_801C3978:
    cmplwi r0, 0x1
    bne lbl_801C398C
    lbz r0, 0x1f(r3)
    subf r0, r5, r0
    stb r0, 0x1f(r3)
lbl_801C398C:
    addi r1, r1, 0x70
    blr
}

asm void HSD_PadADConvert() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    lis r4, lbl_8024C7C0@ha
    mr r30, r3
    addi r31, r4, lbl_8024C7C0@l
    lbz r0, 0x14(r31)
    cmpwi r0, 0x0
    beq lbl_801C39CC
    b lbl_801C3E7C
lbl_801C39CC:
    lbz r6, 0x19(r30)
    lis r3, 0x4330
    lbz r5, 0x18(r30)
    extsb r0, r6
    stw r3, 0x20(r1)
    xoris r0, r0, 0x8000
    extsb r4, r5
    stw r0, 0x24(r1)
    xoris r4, r4, 0x8000
    lfd f4, lbl_8027C0D8(r2)
    lfd f0, 0x20(r1)
    stw r0, 0x2c(r1)
    fsubs f2, f0, f4
    lfs f0, lbl_8027C0B8(r2)
    stw r3, 0x28(r1)
    lfd f1, 0x28(r1)
    stw r4, 0x14(r1)
    fsubs f1, f1, f4
    stw r3, 0x10(r1)
    lfd f3, 0x10(r1)
    fmuls f1, f2, f1
    stw r4, 0x1c(r1)
    fsubs f3, f3, f4
    stw r3, 0x18(r1)
    lfd f2, 0x18(r1)
    fsubs f2, f2, f4
    fmadds f31, f3, f2, f1
    fcmpo cr0, f31, f0
    ble lbl_801C3A8C
    frsqrte f1, f31
    lfd f3, lbl_8027C0C0(r2)
    lfd f2, lbl_8027C0C8(r2)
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
    stfs f0, 0xc(r1)
    lfs f31, 0xc(r1)
lbl_801C3A8C:
    extsb r0, r5
    lis r3, 0x4330
    xoris r4, r0, 0x8000
    stw r3, 0x28(r1)
    lfd f2, lbl_8027C0D8(r2)
    stw r4, 0x2c(r1)
    lfs f1, lbl_8027C0B8(r2)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f2
    fcmpu cr0, f1, f0
    bne lbl_801C3AEC
    extsb r0, r6
    stw r3, 0x28(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f2
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801C3AE4
    lfs f4, lbl_8027C0E0(r2)
    b lbl_801C3B1C
lbl_801C3AE4:
    lfs f4, lbl_8027C0E4(r2)
    b lbl_801C3B1C
lbl_801C3AEC:
    extsb r0, r6
    stw r3, 0x28(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    stw r4, 0x24(r1)
    fsub f1, f0, f2
    stw r3, 0x20(r1)
    lfd f0, 0x20(r1)
    fsub f2, f0, f2
    bl atan2
    frsp f4, f1
lbl_801C3B1C:
    lbz r3, 0x15(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    extsb r0, r3
    lfd f1, lbl_8027C0D8(r2)
    xoris r0, r0, 0x8000
    lfs f3, lbl_8027C0E8(r2)
    stw r0, 0x2c(r1)
    lfs f2, 0x18(r31)
    lfd f0, 0x28(r1)
    fmuls f2, f3, f2
    fsubs f0, f0, f1
    fcmpo cr0, f31, f0
    blt lbl_801C3C20
    lfd f0, lbl_8027C0F0(r2)
    fadd f0, f0, f2
    fcmpo cr0, f4, f0
    bge lbl_801C3B70
    lwz r0, 0x0(r30)
    oris r0, r0, 0x4
    stw r0, 0x0(r30)
lbl_801C3B70:
    lfd f0, lbl_8027C0F0(r2)
    fsub f0, f0, f2
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne lbl_801C3BA4
    lfd f0, lbl_8027C0F8(r2)
    fadd f0, f0, f2
    fcmpo cr0, f4, f0
    cror eq, lt, eq
    bne lbl_801C3BA4
    lwz r0, 0x0(r30)
    oris r0, r0, 0x2
    stw r0, 0x0(r30)
lbl_801C3BA4:
    lfd f0, lbl_8027C0F8(r2)
    fsub f0, f0, f2
    fcmpo cr0, f4, f0
    ble lbl_801C3BD0
    lfd f0, lbl_8027C100(r2)
    fadd f0, f0, f2
    fcmpo cr0, f4, f0
    bge lbl_801C3BD0
    lwz r0, 0x0(r30)
    oris r0, r0, 0x8
    stw r0, 0x0(r30)
lbl_801C3BD0:
    lfd f0, lbl_8027C100(r2)
    fsub f0, f0, f2
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne lbl_801C3C04
    lfd f0, lbl_8027C108(r2)
    fadd f0, f0, f2
    fcmpo cr0, f4, f0
    cror eq, lt, eq
    bne lbl_801C3C04
    lwz r0, 0x0(r30)
    oris r0, r0, 0x1
    stw r0, 0x0(r30)
lbl_801C3C04:
    lfd f0, lbl_8027C108(r2)
    fsub f0, f0, f2
    fcmpo cr0, f4, f0
    ble lbl_801C3C20
    lwz r0, 0x0(r30)
    oris r0, r0, 0x4
    stw r0, 0x0(r30)
lbl_801C3C20:
    lbz r7, 0x1b(r30)
    lis r3, 0x4330
    lbz r6, 0x1a(r30)
    lis r5, lbl_8024C7C0@ha
    extsb r0, r7
    stw r3, 0x18(r1)
    xoris r0, r0, 0x8000
    extsb r4, r6
    stw r0, 0x1c(r1)
    xoris r4, r4, 0x8000
    lfd f4, lbl_8027C0D8(r2)
    addi r31, r5, lbl_8024C7C0@l
    lfd f0, 0x18(r1)
    stw r0, 0x14(r1)
    fsubs f2, f0, f4
    lfs f0, lbl_8027C0B8(r2)
    stw r3, 0x10(r1)
    lfd f1, 0x10(r1)
    stw r4, 0x2c(r1)
    fsubs f1, f1, f4
    stw r3, 0x28(r1)
    lfd f3, 0x28(r1)
    fmuls f1, f2, f1
    stw r4, 0x24(r1)
    fsubs f3, f3, f4
    stw r3, 0x20(r1)
    lfd f2, 0x20(r1)
    fsubs f2, f2, f4
    fmadds f31, f3, f2, f1
    fcmpo cr0, f31, f0
    ble lbl_801C3CE8
    frsqrte f1, f31
    lfd f3, lbl_8027C0C0(r2)
    lfd f2, lbl_8027C0C8(r2)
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
lbl_801C3CE8:
    extsb r0, r6
    lis r3, 0x4330
    xoris r4, r0, 0x8000
    stw r3, 0x28(r1)
    lfd f2, lbl_8027C0D8(r2)
    stw r4, 0x2c(r1)
    lfs f1, lbl_8027C0B8(r2)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f2
    fcmpu cr0, f1, f0
    bne lbl_801C3D48
    extsb r0, r7
    stw r3, 0x28(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f2
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801C3D40
    lfs f4, lbl_8027C0E0(r2)
    b lbl_801C3D78
lbl_801C3D40:
    lfs f4, lbl_8027C0E4(r2)
    b lbl_801C3D78
lbl_801C3D48:
    extsb r0, r7
    stw r3, 0x28(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    stw r4, 0x24(r1)
    fsub f1, f0, f2
    stw r3, 0x20(r1)
    lfd f0, 0x20(r1)
    fsub f2, f0, f2
    bl atan2
    frsp f4, f1
lbl_801C3D78:
    lbz r3, 0x15(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    extsb r0, r3
    lfd f1, lbl_8027C0D8(r2)
    xoris r0, r0, 0x8000
    lfs f3, lbl_8027C0E8(r2)
    stw r0, 0x2c(r1)
    lfs f2, 0x18(r31)
    lfd f0, 0x28(r1)
    fmuls f2, f3, f2
    fsubs f0, f0, f1
    fcmpo cr0, f31, f0
    blt lbl_801C3E7C
    lfd f0, lbl_8027C0F0(r2)
    fadd f0, f0, f2
    fcmpo cr0, f4, f0
    bge lbl_801C3DCC
    lwz r0, 0x0(r30)
    oris r0, r0, 0x40
    stw r0, 0x0(r30)
lbl_801C3DCC:
    lfd f0, lbl_8027C0F0(r2)
    fsub f0, f0, f2
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne lbl_801C3E00
    lfd f0, lbl_8027C0F8(r2)
    fadd f0, f0, f2
    fcmpo cr0, f4, f0
    cror eq, lt, eq
    bne lbl_801C3E00
    lwz r0, 0x0(r30)
    oris r0, r0, 0x20
    stw r0, 0x0(r30)
lbl_801C3E00:
    lfd f0, lbl_8027C0F8(r2)
    fsub f0, f0, f2
    fcmpo cr0, f4, f0
    ble lbl_801C3E2C
    lfd f0, lbl_8027C100(r2)
    fadd f0, f0, f2
    fcmpo cr0, f4, f0
    bge lbl_801C3E2C
    lwz r0, 0x0(r30)
    oris r0, r0, 0x80
    stw r0, 0x0(r30)
lbl_801C3E2C:
    lfd f0, lbl_8027C100(r2)
    fsub f0, f0, f2
    fcmpo cr0, f4, f0
    cror eq, gt, eq
    bne lbl_801C3E60
    lfd f0, lbl_8027C108(r2)
    fadd f0, f0, f2
    fcmpo cr0, f4, f0
    cror eq, lt, eq
    bne lbl_801C3E60
    lwz r0, 0x0(r30)
    oris r0, r0, 0x10
    stw r0, 0x0(r30)
lbl_801C3E60:
    lfd f0, lbl_8027C108(r2)
    fsub f0, f0, f2
    fcmpo cr0, f4, f0
    ble lbl_801C3E7C
    lwz r0, 0x0(r30)
    oris r0, r0, 0x40
    stw r0, 0x0(r30)
lbl_801C3E7C:
    psq_l f31, 0x48(r1), 0, 0
    lwz r0, 0x54(r1)
    lfd f31, 0x40(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void HSD_PadRenewMasterStatus() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    addi r11, r1, 0xb0
    bl _savegpr_24
    lis r3, lbl_8024C7F4@ha
    lis r4, lbl_8024C7C0@ha
    addi r0, r3, lbl_8024C7F4@l
    mr r28, r0
    addi r30, r4, lbl_8024C7C0@l
    bl OSDisableInterrupts
    lis r4, lbl_8024C7C0@ha
    mr r24, r3
    addi r31, r4, lbl_8024C7C0@l
    lbz r0, 0x3(r31)
    cmplwi r0, 0x0
    beq lbl_801C42F8
    lbz r7, 0x1(r30)
    lis r3, lbl_80205970@ha
    lbz r5, 0x0(r30)
    addi r29, r3, lbl_80205970@l
    addi r6, r7, 0x1
    lbz r3, 0x3(r30)
    divw r4, r6, r5
    lwz r8, 0x8(r30)
    subi r0, r3, 0x1
    li r25, 0x0
    mulli r7, r7, 0x34
    add r27, r8, r7
    lwz r26, 0x30(r27)
    mullw r3, r4, r5
    stb r0, 0x3(r30)
    subf r0, r3, r6
    stb r0, 0x1(r30)
lbl_801C3F24:
    lwz r3, 0x0(r28)
    lwz r0, 0x0(r29)
    stw r3, 0x4(r28)
    and r3, r26, r0
    lbz r4, 0xa(r27)
    neg r0, r3
    or r0, r0, r3
    stb r4, 0x42(r28)
    srwi r0, r0, 31
    stb r0, 0x41(r28)
    lbz r3, 0x42(r28)
    extsb. r0, r3
    bne lbl_801C4204
    lhz r0, 0x0(r27)
    mr r3, r28
    stw r0, 0x0(r28)
    lbz r0, 0x2(r27)
    stb r0, 0x18(r28)
    lbz r0, 0x3(r27)
    stb r0, 0x19(r28)
    lbz r0, 0x4(r27)
    stb r0, 0x1a(r28)
    lbz r0, 0x5(r27)
    stb r0, 0x1b(r28)
    lbz r0, 0x6(r27)
    stb r0, 0x1c(r28)
    lbz r0, 0x7(r27)
    stb r0, 0x1d(r28)
    lbz r0, 0x8(r27)
    stb r0, 0x1e(r28)
    lbz r0, 0x9(r27)
    stb r0, 0x1f(r28)
    bl HSD_PadClamp
    mr r3, r28
    bl HSD_PadADConvert
    lbz r0, 0x18(r28)
    lis r5, 0x4330
    lbz r3, 0x26(r31)
    extsb r6, r0
    lbz r0, 0x27(r31)
    extsb r3, r3
    stw r5, 0x8(r1)
    xoris r4, r3, 0x8000
    xoris r3, r6, 0x8000
    stw r3, 0xc(r1)
    lfd f6, lbl_8027C0D8(r2)
    lfd f0, 0x8(r1)
    stw r4, 0x14(r1)
    fsubs f1, f0, f6
    lfd f3, lbl_8027C110(r2)
    stw r5, 0x10(r1)
    lfd f0, 0x10(r1)
    stw r5, 0x18(r1)
    fsubs f0, f0, f6
    stw r4, 0x24(r1)
    fdivs f1, f1, f0
    stw r5, 0x20(r1)
    lfd f0, 0x20(r1)
    stw r5, 0x28(r1)
    stw r4, 0x34(r1)
    stw r5, 0x30(r1)
    stfs f1, 0x20(r28)
    fsubs f2, f0, f6
    lfd f0, 0x30(r1)
    lbz r3, 0x19(r28)
    fsubs f4, f0, f6
    stw r5, 0x38(r1)
    extsb r3, r3
    xoris r3, r3, 0x8000
    stw r4, 0x44(r1)
    stw r3, 0x1c(r1)
    lfd f0, 0x18(r1)
    stw r5, 0x40(r1)
    fsubs f0, f0, f6
    lfd f1, 0x40(r1)
    stw r5, 0x48(r1)
    fdivs f2, f0, f2
    stw r0, 0x54(r1)
    stw r5, 0x50(r1)
    lfd f0, 0x50(r1)
    stw r5, 0x58(r1)
    stw r0, 0x64(r1)
    stfs f2, 0x24(r28)
    fsubs f2, f1, f6
    fsubs f1, f0, f3
    lbz r0, 0x1a(r28)
    stw r5, 0x60(r1)
    extsb r0, r0
    xoris r0, r0, 0x8000
    lfd f0, 0x60(r1)
    stw r0, 0x2c(r1)
    fsubs f0, f0, f3
    lfd f5, 0x28(r1)
    fsubs f5, f5, f6
    fdivs f4, f5, f4
    stfs f4, 0x28(r28)
    lbz r0, 0x1b(r28)
    extsb r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x3c(r1)
    lfd f4, 0x38(r1)
    fsubs f4, f4, f6
    fdivs f2, f4, f2
    stfs f2, 0x2c(r28)
    lbz r0, 0x1c(r28)
    stw r0, 0x4c(r1)
    lfd f2, 0x48(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    stfs f1, 0x30(r28)
    lbz r0, 0x1d(r28)
    stw r0, 0x5c(r1)
    lfd f1, 0x58(r1)
    fsubs f1, f1, f3
    fdivs f0, f1, f0
    stfs f0, 0x34(r28)
    lbz r3, 0x28(r31)
    lbz r4, 0x1e(r28)
    stw r5, 0x68(r1)
    lbz r0, 0x29(r31)
    stw r4, 0x6c(r1)
    cmpwi r0, 0x2
    lfd f0, 0x68(r1)
    stw r3, 0x74(r1)
    fsubs f1, f0, f3
    stw r5, 0x70(r1)
    lfd f0, 0x70(r1)
    stw r5, 0x78(r1)
    fsubs f0, f0, f3
    stw r3, 0x84(r1)
    fdivs f1, f1, f0
    stw r5, 0x80(r1)
    lfd f0, 0x80(r1)
    stfs f1, 0x38(r28)
    fsubs f0, f0, f3
    lbz r3, 0x1f(r28)
    stw r3, 0x7c(r1)
    lfd f1, 0x78(r1)
    fsubs f1, f1, f3
    fdivs f0, f1, f0
    stfs f0, 0x3c(r28)
    beq lbl_801C4194
    bge lbl_801C4170
    cmpwi r0, 0x0
    beq lbl_801C4268
    bge lbl_801C417C
    b lbl_801C4268
lbl_801C4170:
    cmpwi r0, 0x4
    bge lbl_801C4268
    b lbl_801C41AC
lbl_801C417C:
    lwz r3, 0x0(r28)
    rlwinm. r0, r3, 0, 28, 29
    beq lbl_801C4268
    clrrwi r0, r3, 2
    stw r0, 0x0(r28)
    b lbl_801C4268
lbl_801C4194:
    lwz r3, 0x0(r28)
    clrlwi. r0, r3, 30
    beq lbl_801C4268
    rlwinm r0, r3, 0, 30, 27
    stw r0, 0x0(r28)
    b lbl_801C4268
lbl_801C41AC:
    lwz r3, 0x0(r28)
    rlwinm. r0, r3, 0, 28, 29
    beq lbl_801C41F0
    clrlwi. r0, r3, 30
    beq lbl_801C41E4
    lbz r0, 0x40(r28)
    cmplwi r0, 0x1
    bne lbl_801C41D8
    clrrwi r0, r3, 2
    stw r0, 0x0(r28)
    b lbl_801C4268
lbl_801C41D8:
    rlwinm r0, r3, 0, 30, 27
    stw r0, 0x0(r28)
    b lbl_801C4268
lbl_801C41E4:
    li r0, 0x1
    stb r0, 0x40(r28)
    b lbl_801C4268
lbl_801C41F0:
    clrlwi. r0, r3, 30
    beq lbl_801C4268
    li r0, 0x2
    stb r0, 0x40(r28)
    b lbl_801C4268
lbl_801C4204:
    extsb r0, r3
    cmpwi r0, -0x3
    bne lbl_801C421C
    li r0, 0x0
    stb r0, 0x42(r28)
    b lbl_801C4268
lbl_801C421C:
    li r0, 0x0
    lfs f0, lbl_8027C0B8(r2)
    stw r0, 0x0(r28)
    stb r0, 0x1b(r28)
    stb r0, 0x1a(r28)
    stb r0, 0x19(r28)
    stb r0, 0x18(r28)
    stb r0, 0x1f(r28)
    stb r0, 0x1e(r28)
    stb r0, 0x1d(r28)
    stb r0, 0x1c(r28)
    stfs f0, 0x2c(r28)
    stfs f0, 0x28(r28)
    stfs f0, 0x24(r28)
    stfs f0, 0x20(r28)
    stfs f0, 0x3c(r28)
    stfs f0, 0x38(r28)
    stfs f0, 0x34(r28)
    stfs f0, 0x30(r28)
lbl_801C4268:
    lwz r3, 0x0(r28)
    lwz r0, 0x4(r28)
    xor r0, r0, r3
    and r0, r3, r0
    stw r0, 0x8(r28)
    lwz r3, 0x4(r28)
    lwz r0, 0x0(r28)
    xor r0, r3, r0
    and r0, r3, r0
    stw r0, 0x10(r28)
    lwz r3, 0x4(r28)
    lwz r0, 0x0(r28)
    xor. r0, r3, r0
    beq lbl_801C42B4
    lwz r3, 0x8(r28)
    lwz r0, 0xc(r30)
    stw r3, 0xc(r28)
    stw r0, 0x14(r28)
    b lbl_801C42E0
lbl_801C42B4:
    lwz r3, 0x14(r28)
    subic. r0, r3, 0x1
    stw r0, 0x14(r28)
    beq lbl_801C42D0
    li r0, 0x0
    stw r0, 0xc(r28)
    b lbl_801C42E0
lbl_801C42D0:
    lwz r3, 0x0(r28)
    lwz r0, 0x10(r30)
    stw r3, 0xc(r28)
    stw r0, 0x14(r28)
lbl_801C42E0:
    addi r25, r25, 0x1
    addi r28, r28, 0x44
    cmpwi r25, 0x4
    addi r27, r27, 0xc
    addi r29, r29, 0x4
    blt lbl_801C3F24
lbl_801C42F8:
    mr r3, r24
    bl OSRestoreInterrupts
    addi r11, r1, 0xb0
    bl _restgpr_24
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void HSD_PadRenewCopyStatus() {
    nofralloc
    lis r3, lbl_8024C7C0@ha
    li r0, 0x4
    addi r5, r3, lbl_8024C7C0@l
    addi r3, r5, 0x0
    addi r4, r5, 0x34
    addi r5, r5, 0x144
    mtctr r0
lbl_801C4334:
    lwz r0, 0x0(r5)
    lbz r6, 0x42(r4)
    stw r0, 0x4(r5)
    lbz r0, 0x41(r4)
    stb r6, 0x42(r5)
    stb r0, 0x41(r5)
    lbz r0, 0x42(r5)
    extsb. r0, r0
    bne lbl_801C43E4
    lwz r0, 0x0(r4)
    lbz r6, 0x18(r4)
    stw r0, 0x0(r5)
    lbz r0, 0x19(r4)
    stb r6, 0x18(r5)
    lbz r6, 0x1a(r4)
    stb r0, 0x19(r5)
    lbz r0, 0x1b(r4)
    stb r6, 0x1a(r5)
    lbz r6, 0x1c(r4)
    stb r0, 0x1b(r5)
    lbz r0, 0x1d(r4)
    stb r6, 0x1c(r5)
    lbz r6, 0x1e(r4)
    stb r0, 0x1d(r5)
    lbz r0, 0x1f(r4)
    stb r6, 0x1e(r5)
    lfs f1, 0x20(r4)
    stb r0, 0x1f(r5)
    lfs f0, 0x24(r4)
    stfs f1, 0x20(r5)
    lfs f1, 0x28(r4)
    stfs f0, 0x24(r5)
    lfs f0, 0x2c(r4)
    stfs f1, 0x28(r5)
    lfs f1, 0x30(r4)
    stfs f0, 0x2c(r5)
    lfs f0, 0x34(r4)
    stfs f1, 0x30(r5)
    lfs f1, 0x38(r4)
    stfs f0, 0x34(r5)
    lfs f0, 0x3c(r4)
    stfs f1, 0x38(r5)
    stfs f0, 0x3c(r5)
    b lbl_801C4430
lbl_801C43E4:
    li r0, 0x0
    lfs f0, lbl_8027C0B8(r2)
    stw r0, 0x0(r5)
    stb r0, 0x1b(r5)
    stb r0, 0x1a(r5)
    stb r0, 0x19(r5)
    stb r0, 0x18(r5)
    stb r0, 0x1f(r5)
    stb r0, 0x1e(r5)
    stb r0, 0x1d(r5)
    stb r0, 0x1c(r5)
    stfs f0, 0x2c(r5)
    stfs f0, 0x28(r5)
    stfs f0, 0x24(r5)
    stfs f0, 0x20(r5)
    stfs f0, 0x3c(r5)
    stfs f0, 0x38(r5)
    stfs f0, 0x34(r5)
    stfs f0, 0x30(r5)
lbl_801C4430:
    lwz r6, 0x0(r5)
    lwz r0, 0x4(r5)
    xor r0, r0, r6
    and r0, r6, r0
    stw r0, 0x8(r5)
    lwz r6, 0x4(r5)
    lwz r0, 0x0(r5)
    xor r0, r6, r0
    and r0, r6, r0
    stw r0, 0x10(r5)
    lwz r6, 0x4(r5)
    lwz r0, 0x0(r5)
    xor. r0, r6, r0
    beq lbl_801C447C
    lwz r6, 0x8(r5)
    lwz r0, 0xc(r3)
    stw r6, 0xc(r5)
    stw r0, 0x14(r5)
    b lbl_801C44A8
lbl_801C447C:
    lwz r6, 0x14(r5)
    subic. r0, r6, 0x1
    stw r0, 0x14(r5)
    beq lbl_801C4498
    li r0, 0x0
    stw r0, 0xc(r5)
    b lbl_801C44A8
lbl_801C4498:
    lwz r6, 0x0(r5)
    lwz r0, 0x10(r3)
    stw r6, 0xc(r5)
    stw r0, 0x14(r5)
lbl_801C44A8:
    addi r4, r4, 0x44
    addi r5, r5, 0x44
    bdnz lbl_801C4334
    blr
}

asm void HSD_PadReset() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8024C7C0@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r3, lbl_8024C7C0@l
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    bl OSDisableInterrupts
    mr r30, r3
    bl HSD_PadRumbleRemoveAll
    li r29, 0x0
lbl_801C44E8:
    clrlwi r3, r29, 24
    bl HSD_PadRumbleOffH
    addi r29, r29, 0x1
    cmpwi r29, 0x4
    blt lbl_801C44E8
    bl OSDisableInterrupts
    lis r4, lbl_8024C7C0@ha
    li r0, 0x0
    addi r5, r4, lbl_8024C7C0@l
    lbz r4, 0x2(r5)
    stb r0, 0x3(r5)
    stb r4, 0x1(r5)
    bl OSRestoreInterrupts
    lis r3, 0xf000
    bl PADRecalibrate
    li r0, 0x0
    mr r3, r30
    stb r0, 0x2b(r31)
    bl OSRestoreInterrupts
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

#else
#include <math.h>
#include "guest/ppcfp.h"
#include "guest/ppcint.h"
/* RKO (21/10/26 19:29) — T5.71 s2 (entrada): ppcdiff de las cuatro funciones con las opciones de hoy; los + - * / de C
 * plano con floats pasan a ppcfp.h con los operandos del asm, los (s32) de float a fctiwz (PPC_FCTIWZ) y el resto de la
 * cola a PPC_MODW (divw + mullw + subf: con qnum = 0 la consola no atrapa y el % de C daba SIGFPE) */

/* estado de un mando (0x44 B): +0 botones, +4 anteriores, +8 pulsados, +0xC repetidos, +0x10 soltados, +0x14 cuenta
 * de repetición, +0x18..0x1F sticks y gatillos crudos, +0x20..0x3C normalizados, +0x40 último eje de la cruceta,
 * +0x41 conectado (vibración), +0x42 error. Parámetros en lbl_8024C7C0 (ver cabecera de pad0.c) */
extern u8 lbl_8024C7C0[];
extern u8 lbl_8024C7F4[];           /* maestro */
extern u8 lbl_8024C904[];           /* copia */
extern gu32 lbl_80205970[4];        /* bit de canal de cada mando */
extern gf32 lbl_8027C0B8;           /* 0.0 */
extern gf64 lbl_8027C0C0, lbl_8027C0C8;   /* 0.5, 3.0 */
extern gf32 lbl_8027C0D0;           /* 1e-10 */
extern gf32 lbl_8027C0E0, lbl_8027C0E4, lbl_8027C0E8;   /* π/2, −π/2, 0.5 */
extern gf64 lbl_8027C0F0, lbl_8027C0F8, lbl_8027C100, lbl_8027C108;   /* −3π/4, −π/4, π/4, 3π/4 */
s32 OSDisableInterrupts(void);
void OSRestoreInterrupts(s32 level);
/* RKO (21/10/26 22:35) — T5.72 (herramientas): el atan2 de MSL del DOL, bit a bit (port/src/os/msl_math.c), en lugar del de la
 * libm del host (adc_stick; solo esta llamada) */
f64 msl_atan2(f64 y, f64 x);
#define P(o) (lbl_8024C7C0[o])
#define ST_U32(m, o) (((gu32*)((m) + (o)))->v)
#define ST_S32(m, o) (((gs32*)((m) + (o)))->v)
#define ST_F32(m, o) (((gf32*)((m) + (o)))->v)

/* sqrtf en línea de MSL (frsqrte + 3 pasos de Newton en doble) */
static f32 pad_sqrtf(f32 x) {
    if (x > lbl_8027C0B8.v) {
        f64 r = PPC_FRSQRTE(x), t;
        int n;

        for (n = 0; n < 3; n++) {
            t = r * r;
            r = lbl_8027C0C0.v * r;
            t = -PPC_FMSUB(x, t, lbl_8027C0C8.v);
            r = r * t;
        }
        return PPC_FRSP(x * r);
    }
    return x;
}

/* recortar un stick: por debajo del mínimo, 0; por encima del máximo, al máximo; con shift, restar el mínimo */
static void clamp_stick(u8* m, int ox, int oy) {
    s8 min = (s8)P(0x1F), max = (s8)P(0x1E);
    f32 x = (f32)(s8)m[ox], y = (f32)(s8)m[oy];
    f32 r = pad_sqrtf(PPC_FADDS(PPC_FMULS(x, x), PPC_FMULS(y, y)));

    if (r < (f32)min) {
        m[oy] = 0;
        m[ox] = 0;
        return;
    }
    if (r > (f32)max) {
        m[ox] = (u8)PPC_FCTIWZ(PPC_FDIVS(PPC_FMULS((f32)(s8)m[ox], (f32)max), r));
        m[oy] = (u8)PPC_FCTIWZ(PPC_FDIVS(PPC_FMULS((f32)(s8)m[oy], (f32)max), r));
        x = (f32)(s8)m[ox];
        y = (f32)(s8)m[oy];
        r = pad_sqrtf(PPC_FADDS(PPC_FMULS(x, x), PPC_FMULS(y, y)));
    }
    if (P(0x1D) == 1 && r > lbl_8027C0D0.v) {
        x = (f32)(s8)m[ox];
        m[ox] = (u8)PPC_FCTIWZ(PPC_FSUBS(x, PPC_FDIVS(PPC_FMULS(x, (f32)min), r)));
        y = (f32)(s8)m[oy];
        m[oy] = (u8)PPC_FCTIWZ(PPC_FSUBS(y, PPC_FDIVS(PPC_FMULS(y, (f32)min), r)));
    }
}

static void clamp_trigger(u8* m, int o, u8 shift, u8 max, u8 min) {
    if (m[o] < min) {
        m[o] = 0;
        return;
    }
    if (m[o] > max) m[o] = max;
    if (shift == 1) m[o] = m[o] - min;
}

void HSD_PadClamp(u8* m) {
    if (P(0x1C) == 0) {
        clamp_stick(m, 0x18, 0x19);
        clamp_stick(m, 0x1A, 0x1B);
    }
    clamp_trigger(m, 0x1C, P(0x20), P(0x21), P(0x22));
    clamp_trigger(m, 0x1D, P(0x20), P(0x21), P(0x22));
    clamp_trigger(m, 0x1E, P(0x23), P(0x24), P(0x25));
    clamp_trigger(m, 0x1F, P(0x23), P(0x24), P(0x25));
}

/* stick → direcciones (por sectores de ±anchura/2 alrededor de los 4 ejes) si pasa del umbral */
static void adc_stick(u8* m, s8 sx, s8 sy, u32 up, u32 down, u32 left, u32 right) {
    f32 x = (f32)sx, y = (f32)sy;
    f32 r = pad_sqrtf(PPC_FMADDS(x, x, PPC_FMULS(y, y)));
    f32 a;
    f64 w;

    if (lbl_8027C0B8.v == x) {
        a = y >= lbl_8027C0B8.v ? lbl_8027C0E0.v : lbl_8027C0E4.v;
    } else {
        a = (f32)msl_atan2((f64)sy, (f64)sx);   /* atan2 de MSL (T5.72: msl_math.c, ya no la libm del host) */
    }
    w = PPC_FMULS(lbl_8027C0E8.v, ST_F32(lbl_8024C7C0, 0x18));
    if (r < (f32)(s8)P(0x15)) return;
    if ((f64)a < lbl_8027C0F0.v + w) ST_U32(m, 0) |= left;
    if ((f64)a >= lbl_8027C0F0.v - w && (f64)a <= lbl_8027C0F8.v + w) ST_U32(m, 0) |= down;
    if ((f64)a > lbl_8027C0F8.v - w && (f64)a < lbl_8027C100.v + w) ST_U32(m, 0) |= right;
    if ((f64)a >= lbl_8027C100.v - w && (f64)a <= lbl_8027C108.v + w) ST_U32(m, 0) |= up;
    if ((f64)a > lbl_8027C108.v - w) ST_U32(m, 0) |= left;
}

void HSD_PadADConvert(u8* m) {
    if (P(0x14) != 0) return;
    adc_stick(m, (s8)m[0x18], (s8)m[0x19], 0x10000, 0x20000, 0x40000, 0x80000);
    adc_stick(m, (s8)m[0x1A], (s8)m[0x1B], 0x100000, 0x200000, 0x400000, 0x800000);
}

static void pad_zero(u8* m) {
    int k;

    ST_U32(m, 0) = 0;
    for (k = 0x18; k <= 0x1F; k++) m[k] = 0;
    for (k = 0x20; k <= 0x3C; k += 4) ST_F32(m, k) = lbl_8027C0B8.v;
}

static void pad_edges(u8* m) {
    ST_U32(m, 0x8) = ST_U32(m, 0) & (ST_U32(m, 4) ^ ST_U32(m, 0));
    ST_U32(m, 0x10) = ST_U32(m, 4) & (ST_U32(m, 4) ^ ST_U32(m, 0));
    if ((ST_U32(m, 4) ^ ST_U32(m, 0)) != 0) {
        ST_U32(m, 0xC) = ST_U32(m, 0x8);
        ST_S32(m, 0x14) = ST_S32(lbl_8024C7C0, 0xC);
    } else if (--ST_S32(m, 0x14) != 0) {
        ST_U32(m, 0xC) = 0;
    } else {
        ST_U32(m, 0xC) = ST_U32(m, 0);
        ST_S32(m, 0x14) = ST_S32(lbl_8024C7C0, 0x10);
    }
}

/* RKO (15/10/26 19:58) — T5.66: gancho del port para reproducir el mando (port/src/os/pad.c, SCON4_PAD_REPLAY/SCON4_PAD_LOG).
 * NULL sin esas variables de entorno: el port no cambia. Con ellas, sustituye la entrada de la cola que va a consumir este
 * frame lógico, en el mismo punto que @pad_replay del T-DOL (entrada de la función). Llamada por puntero: ppcdiff no la ve
 * como callee y en su arnés vale NULL. */
extern void (*gos_pad_replay_hook)(void);

/* estado maestro desde la siguiente lectura de la cola (PADStatus de 0xC B × 4 + máscara de conectados) */
void HSD_PadRenewMasterStatus(void) {
    s32 lvl;

    if (gos_pad_replay_hook) gos_pad_replay_hook();
    lvl = OSDisableInterrupts();

    if (P(0x3) != 0) {
        u8 n = P(0x0);
        u8* q = DP(u8, ST_U32(lbl_8024C7C0, 0x8)) + P(0x1) * 0x34;
        u32 conn = ST_U32(q, 0x30);
        s32 i;

        P(0x3) = P(0x3) - 1;
        P(0x1) = (u8)PPC_MODW(P(0x1) + 1, n);
        for (i = 0; i < 4; i++, q += 0xC) {
            u8* m = lbl_8024C7F4 + i * 0x44;

            ST_U32(m, 4) = ST_U32(m, 0);
            m[0x42] = q[0xA];
            m[0x41] = (conn & lbl_80205970[i].v) != 0;
            if ((s8)m[0x42] == 0) {
                ST_U32(m, 0) = ((gu16*)q)->v;
                memcpy(m + 0x18, q + 2, 8);
                HSD_PadClamp(m);
                HSD_PadADConvert(m);
                ST_F32(m, 0x20) = PPC_FDIVS((f32)(s8)m[0x18], (f32)(s8)P(0x26));
                ST_F32(m, 0x24) = PPC_FDIVS((f32)(s8)m[0x19], (f32)(s8)P(0x26));
                ST_F32(m, 0x28) = PPC_FDIVS((f32)(s8)m[0x1A], (f32)(s8)P(0x26));
                ST_F32(m, 0x2C) = PPC_FDIVS((f32)(s8)m[0x1B], (f32)(s8)P(0x26));
                ST_F32(m, 0x30) = PPC_FDIVS((f32)m[0x1C], (f32)P(0x27));
                ST_F32(m, 0x34) = PPC_FDIVS((f32)m[0x1D], (f32)P(0x27));
                ST_F32(m, 0x38) = PPC_FDIVS((f32)m[0x1E], (f32)P(0x28));
                ST_F32(m, 0x3C) = PPC_FDIVS((f32)m[0x1F], (f32)P(0x28));
                switch (P(0x29)) { /* cruceta: no dejar dos ejes a la vez */
                case 1:
                    if (ST_U32(m, 0) & 0xC) ST_U32(m, 0) &= ~3;
                    break;
                case 2:
                    if (ST_U32(m, 0) & 3) ST_U32(m, 0) &= ~0xC;
                    break;
                case 3:
                    if (ST_U32(m, 0) & 0xC) {
                        if (ST_U32(m, 0) & 3) {
                            if (m[0x40] == 1) ST_U32(m, 0) &= ~3;
                            else ST_U32(m, 0) &= ~0xC;
                        } else {
                            m[0x40] = 1;
                        }
                    } else if (ST_U32(m, 0) & 3) {
                        m[0x40] = 2;
                    }
                    break;
                }
            } else if ((s8)m[0x42] == -3) {
                m[0x42] = 0;
            } else {
                pad_zero(m);
            }
            pad_edges(m);
        }
    }
    OSRestoreInterrupts(lvl);
}

/* copia del estado maestro (lo que lee el juego cada frame) */
void HSD_PadRenewCopyStatus(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        u8* src = lbl_8024C7F4 + i * 0x44;
        u8* m = lbl_8024C904 + i * 0x44;

        ST_U32(m, 4) = ST_U32(m, 0);
        m[0x42] = src[0x42];
        m[0x41] = src[0x41];
        if ((s8)m[0x42] == 0) {
            ST_U32(m, 0) = ST_U32(src, 0);
            memcpy(m + 0x18, src + 0x18, 8);
            memcpy(m + 0x20, src + 0x20, 0x20);
        } else {
            pad_zero(m);
        }
        pad_edges(m);
    }
}

/* RKO (04/11/26 18:11) — T5.80 (P4): HSD_PadReset desde el asm: con las interrupciones cortadas, quita todas las vibraciones
 * (HSD_PadRumbleRemoveAll y HSD_PadRumbleOffH de los 4 canales), vacía la cola como HSD_PadFlushQueue(1), en línea y
 * con su propio OSDisableInterrupts/OSRestoreInterrupts (cuenta = 0, lectura = escritura), recalibra los 4 mandos
 * (PADRecalibrate(0xF0000000)) y pone a 0 el byte +0x2B de los parámetros (lbl_8024C7C0). */
void HSD_PadRumbleRemoveAll(void);
void HSD_PadRumbleOffH(u8 chan);
BOOL PADRecalibrate(u32 mask);

void HSD_PadReset(void) {
    s32 lvl = OSDisableInterrupts();
    s32 lvl2;
    int i;

    HSD_PadRumbleRemoveAll();
    for (i = 0; i < 4; i++) {
        HSD_PadRumbleOffH((u8)i);
    }
    lvl2 = OSDisableInterrupts();
    P(3) = 0;      /* cuenta */
    P(1) = P(2);   /* lectura = escritura */
    OSRestoreInterrupts(lvl2);
    PADRecalibrate(0xF0000000u);
    P(0x2B) = 0;
    OSRestoreInterrupts(lvl);
}
#endif
