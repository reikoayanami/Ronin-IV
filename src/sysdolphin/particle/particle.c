/* RKO (03/10/26 18:09) — T5.52: sysdolphin/particle/particle.c (G4NJDA; TU del mapa sin fuente hasta ahora, dtk enlazaba su asm extraído; sin parches de SCON4; decomp propio desde el asm de GNT4): banco de datos de partículas y vida de cada partícula (psInitDataBank, psInitDataBankLocate, psGenerateParticle…, 18 funciones). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_JObjUnref();
void OSPanic();
void __assert();
void _psLinkInit();
void _psListClear();
void _psListDelete();
void _psListGetFirst();
void _psListNew();
void _restgpr_22();
void _restgpr_25();
void _restgpr_27();
void _savegpr_22();
void _savegpr_25();
void _savegpr_27();
extern u8 lbl_80218568[];
extern u8 lbl_802185C8[];
extern u8 lbl_802185D4[];
extern u8 lbl_8024A670[];
extern u8 lbl_8024AC70[];
extern u8 lbl_80277810[4];
extern u8 lbl_80277818[2];
extern u8 lbl_8027781E[2];
extern u8 lbl_80277830[4];
extern const gf32 lbl_8027BD90;
extern const gf32 lbl_8027BD94;
void psAttachParticleAppSRT();
void psGetNewIDNum();
void psInterpretParticle0();
void psKillAllGenerator();
void psKillGeneratorID();
void psRemoveParticleAppSRT();
void psInitDataBankLocate();
void psInitDataBank();
void psInitParticle();
void psRemoveParticle();
void psGenerateParticle0();
void psGenerateParticleID0();
void psGenerateParticle();
void psGenerateParticleID();
void psKillParticle();
void psKillAllParticle();
void psSetPointJObj();
void psSetPointJObjNodup();
void psClearPointJObj();
void psDeletePntJObjwithParticle();
void psKillFamily();
void psKillGeneratorChild();
void psPauseFamily();
void psRestartFamily();

asm void psInitDataBankLocate() {
    nofralloc
    lhz r6, 0x0(r3)
    cmpwi r6, 0x40
    bge lbl_8019A9CC
    cmpwi r6, 0x0
    beq lbl_8019A9D8
    b lbl_8019AAFC
lbl_8019A9CC:
    cmpwi r6, 0x44
    bge lbl_8019AAFC
    b lbl_8019AAB0
lbl_8019A9D8:
    lwz r7, 0x4(r3)
    addi r8, r3, 0x8
    li r0, 0x0
    li r6, 0x0
    cmpwi r7, 0x0
    ble lbl_8019AAFC
    cmpwi r7, 0x8
    subi r10, r7, 0x8
    ble lbl_8019AA80
    addi r9, r10, 0x7
    mr r11, r3
    srwi r9, r9, 3
    mtctr r9
    cmpwi r10, 0x0
    ble lbl_8019AA80
lbl_8019AA14:
    lwz r9, 0x8(r11)
    addi r6, r6, 0x8
    add r9, r9, r3
    stw r9, 0x8(r11)
    lwz r9, 0xc(r11)
    add r9, r9, r3
    stw r9, 0xc(r11)
    lwz r9, 0x10(r11)
    add r9, r9, r3
    stw r9, 0x10(r11)
    lwz r9, 0x14(r11)
    add r9, r9, r3
    stw r9, 0x14(r11)
    lwz r9, 0x18(r11)
    add r9, r9, r3
    stw r9, 0x18(r11)
    lwz r9, 0x1c(r11)
    add r9, r9, r3
    stw r9, 0x1c(r11)
    lwz r9, 0x20(r11)
    add r9, r9, r3
    stw r9, 0x20(r11)
    lwz r9, 0x24(r11)
    add r9, r9, r3
    stw r9, 0x24(r11)
    addi r11, r11, 0x20
    bdnz lbl_8019AA14
lbl_8019AA80:
    slwi r10, r6, 2
    subf r9, r6, r7
    add r10, r3, r10
    mtctr r9
    cmpw r6, r7
    bge lbl_8019AAFC
lbl_8019AA98:
    lwz r6, 0x8(r10)
    add r6, r6, r3
    stw r6, 0x8(r10)
    addi r10, r10, 0x4
    bdnz lbl_8019AA98
    b lbl_8019AAFC
lbl_8019AAB0:
    lwz r0, 0x4(r3)
    addi r6, r3, 0xc
    lwz r7, 0x8(r3)
    mr r9, r3
    slwi r8, r0, 2
    li r10, 0x0
    add r7, r7, r0
    subf r8, r8, r6
    b lbl_8019AAF0
lbl_8019AAD4:
    lwz r6, 0xc(r9)
    cmpwi r6, 0x0
    beq lbl_8019AAE8
    add r6, r6, r3
    stw r6, 0xc(r9)
lbl_8019AAE8:
    addi r9, r9, 0x4
    addi r10, r10, 0x1
lbl_8019AAF0:
    lwz r6, 0x8(r3)
    cmpw r10, r6
    blt lbl_8019AAD4
lbl_8019AAFC:
    slwi r6, r0, 2
    subf r3, r0, r7
    add r6, r8, r6
    mtctr r3
    cmpw r0, r7
    bge lbl_8019AB44
lbl_8019AB14:
    lwz r3, 0x0(r6)
    cmplwi r3, 0x0
    beq lbl_8019AB3C
    lwz r0, 0x8(r3)
    rlwinm r0, r0, 0, 7, 3
    stw r0, 0x8(r3)
    lwz r3, 0x0(r6)
    lwz r0, 0x8(r3)
    oris r0, r0, 0x800
    stw r0, 0x8(r3)
lbl_8019AB3C:
    addi r6, r6, 0x4
    bdnz lbl_8019AB14
lbl_8019AB44:
    lwz r0, 0x0(r4)
    addi r7, r4, 0x4
    mr r6, r7
    mtctr r0
    cmpwi r0, 0x1
    blt lbl_8019AB78
lbl_8019AB5C:
    lwz r3, 0x0(r6)
    cmpwi r3, 0x0
    beq lbl_8019AB70
    add r3, r3, r4
    stw r3, 0x0(r6)
lbl_8019AB70:
    addi r6, r6, 0x4
    bdnz lbl_8019AB5C
lbl_8019AB78:
    mr r8, r7
    mtctr r0
    cmpwi r0, 0x0
    ble lbl_8019ACB8
lbl_8019AB88:
    lwz r3, 0x0(r8)
    cmplwi r3, 0x0
    beq lbl_8019ACB0
    li r10, 0x0
    li r6, 0x0
    b lbl_8019ABC0
lbl_8019ABA0:
    addi r9, r6, 0x18
    lwzx r3, r7, r9
    cmplwi r3, 0x0
    beq lbl_8019ABB8
    add r3, r3, r4
    stwx r3, r7, r9
lbl_8019ABB8:
    addi r6, r6, 0x4
    addi r10, r10, 0x1
lbl_8019ABC0:
    lwz r7, 0x0(r8)
    lwz r3, 0x0(r7)
    cmplw r10, r3
    blt lbl_8019ABA0
    lwz r3, 0x4(r7)
    cmplwi r3, 0x8
    beq lbl_8019ABEC
    cmplwi r3, 0x9
    beq lbl_8019ABEC
    cmplwi r3, 0xa
    bne lbl_8019ACB0
lbl_8019ABEC:
    lhz r3, 0x16(r7)
    clrlwi. r3, r3, 31
    beq lbl_8019AC1C
    lwz r3, 0x0(r7)
    slwi r3, r3, 2
    addi r6, r3, 0x18
    lwzx r3, r7, r6
    cmplwi r3, 0x0
    beq lbl_8019ACB0
    add r3, r3, r4
    stwx r3, r7, r6
    b lbl_8019ACB0
lbl_8019AC1C:
    lhz r3, 0x14(r7)
    cmplwi r3, 0x0
    beq lbl_8019AC70
    lwz r10, 0x0(r7)
    slwi r7, r10, 2
    b lbl_8019AC54
lbl_8019AC34:
    addi r6, r7, 0x18
    lwzx r3, r9, r6
    cmplwi r3, 0x0
    beq lbl_8019AC4C
    add r3, r3, r4
    stwx r3, r9, r6
lbl_8019AC4C:
    addi r7, r7, 0x4
    addi r10, r10, 0x1
lbl_8019AC54:
    lwz r9, 0x0(r8)
    lwz r6, 0x0(r9)
    lhz r3, 0x14(r9)
    add r3, r6, r3
    cmplw r10, r3
    blt lbl_8019AC34
    b lbl_8019ACB0
lbl_8019AC70:
    lwz r10, 0x0(r7)
    slwi r6, r10, 2
    b lbl_8019AC9C
lbl_8019AC7C:
    addi r9, r6, 0x18
    lwzx r3, r7, r9
    cmplwi r3, 0x0
    beq lbl_8019AC94
    add r3, r3, r4
    stwx r3, r7, r9
lbl_8019AC94:
    addi r6, r6, 0x4
    addi r10, r10, 0x1
lbl_8019AC9C:
    lwz r7, 0x0(r8)
    lwz r3, 0x0(r7)
    slwi r3, r3, 1
    cmplw r10, r3
    blt lbl_8019AC7C
lbl_8019ACB0:
    addi r8, r8, 0x4
    bdnz lbl_8019AB88
lbl_8019ACB8:
    cmplwi r5, 0x0
    beqlr
    addi r4, r5, 0x4
    mtctr r0
    cmpwi r0, 0x1
    bltlr
lbl_8019ACD0:
    lwz r0, 0x0(r4)
    cmpwi r0, 0x0
    beq lbl_8019AD1C
    add r0, r0, r5
    li r6, 0x0
    stw r0, 0x0(r4)
    lwz r7, 0x0(r4)
    mr r3, r7
    b lbl_8019AD10
lbl_8019ACF4:
    lwz r0, 0x4(r3)
    cmplwi r0, 0x0
    beq lbl_8019AD08
    add r0, r0, r5
    stw r0, 0x4(r3)
lbl_8019AD08:
    addi r3, r3, 0x4
    addi r6, r6, 0x1
lbl_8019AD10:
    lwz r0, 0x0(r7)
    cmplw r6, r0
    blt lbl_8019ACF4
lbl_8019AD1C:
    addi r4, r4, 0x4
    bdnz lbl_8019ACD0
    blr
}

asm void psInitDataBank() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_25
    mr r25, r3
    lis r8, lbl_80218568@ha
    cmpwi r25, 0x40
    lis r3, lbl_8024A670@ha
    mr r30, r4
    mr r26, r5
    mr r27, r6
    mr r28, r7
    addi r29, r8, lbl_80218568@l
    addi r31, r3, lbl_8024A670@l
    bge lbl_8019AE6C
    mr r3, r30
    mr r4, r26
    mr r5, r28
    bl psInitDataBankLocate
    cmplwi r28, 0x0
    beq lbl_8019ADA4
    lwz r3, 0x0(r28)
    lwz r0, 0x0(r26)
    cmpw r3, r0
    beq lbl_8019ADA4
    addi r3, r29, 0x0
    addi r5, r29, 0xc
    li r4, 0x5f
    crclr 6
    bl OSPanic
lbl_8019ADA4:
    slwi r8, r25, 2
    addi r3, r31, 0x0
    stwx r27, r3, r8
    cmplwi r28, 0x0
    addi r4, r31, 0x100
    addi r0, r26, 0x4
    lwz r5, 0x0(r26)
    addi r3, r31, 0x200
    stwx r5, r4, r8
    stwx r0, r3, r8
    beq lbl_8019ADE0
    addi r0, r28, 0x4
    addi r3, r31, 0x300
    stwx r0, r3, r8
    b lbl_8019ADEC
lbl_8019ADE0:
    addi r3, r31, 0x300
    li r0, 0x0
    stwx r0, r3, r8
lbl_8019ADEC:
    lhz r0, 0x0(r30)
    cmpwi r0, 0x40
    bge lbl_8019AE04
    cmpwi r0, 0x0
    beq lbl_8019AE10
    b lbl_8019AE58
lbl_8019AE04:
    cmpwi r0, 0x44
    bge lbl_8019AE58
    b lbl_8019AE2C
lbl_8019AE10:
    lwz r5, 0x4(r30)
    addi r4, r31, 0x400
    addi r0, r30, 0x8
    addi r3, r31, 0x500
    stwx r5, r4, r8
    stwx r0, r3, r8
    b lbl_8019AE6C
lbl_8019AE2C:
    lwz r7, 0x4(r30)
    addi r0, r30, 0xc
    lwz r6, 0x8(r30)
    addi r5, r31, 0x400
    slwi r4, r7, 2
    addi r3, r31, 0x500
    add r6, r6, r7
    subf r0, r4, r0
    stwx r6, r5, r8
    stwx r0, r3, r8
    b lbl_8019AE6C
lbl_8019AE58:
    addi r3, r29, 0x0
    addi r5, r29, 0x3c
    li r4, 0x7d
    crclr 6
    bl OSPanic
lbl_8019AE6C:
    addi r11, r1, 0x30
    bl _restgpr_25
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void psInitParticle() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8024A670@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r4, lbl_8024A670@l
    bl _psLinkInit
    li r3, 0x0
    li r0, 0x8
    sth r3, lbl_8027781E(r13)
    addi r4, r31, 0x400
    addi r5, r31, 0x100
    addi r6, r31, 0x500
    sth r3, lbl_80277818(r13)
    addi r3, r31, 0x200
    addi r7, r31, 0x300
    addi r8, r31, 0x0
    mtctr r0
lbl_8019AECC:
    li r0, 0x0
    stw r0, 0x0(r4)
    stw r0, 0x0(r5)
    stw r0, 0x0(r6)
    stw r0, 0x0(r3)
    stw r0, 0x0(r7)
    stw r0, 0x0(r8)
    stw r0, 0x4(r4)
    stw r0, 0x4(r5)
    stw r0, 0x4(r6)
    stw r0, 0x4(r3)
    stw r0, 0x4(r7)
    stw r0, 0x4(r8)
    stw r0, 0x8(r4)
    stw r0, 0x8(r5)
    stw r0, 0x8(r6)
    stw r0, 0x8(r3)
    stw r0, 0x8(r7)
    stw r0, 0x8(r8)
    stw r0, 0xc(r4)
    stw r0, 0xc(r5)
    stw r0, 0xc(r6)
    stw r0, 0xc(r3)
    stw r0, 0xc(r7)
    stw r0, 0xc(r8)
    stw r0, 0x10(r4)
    stw r0, 0x10(r5)
    stw r0, 0x10(r6)
    stw r0, 0x10(r3)
    stw r0, 0x10(r7)
    stw r0, 0x10(r8)
    stw r0, 0x14(r4)
    stw r0, 0x14(r5)
    stw r0, 0x14(r6)
    stw r0, 0x14(r3)
    stw r0, 0x14(r7)
    stw r0, 0x14(r8)
    stw r0, 0x18(r4)
    stw r0, 0x18(r5)
    stw r0, 0x18(r6)
    stw r0, 0x18(r3)
    stw r0, 0x18(r7)
    stw r0, 0x18(r8)
    stw r0, 0x1c(r4)
    addi r4, r4, 0x20
    stw r0, 0x1c(r5)
    addi r5, r5, 0x20
    stw r0, 0x1c(r6)
    addi r6, r6, 0x20
    stw r0, 0x1c(r3)
    addi r3, r3, 0x20
    stw r0, 0x1c(r7)
    addi r7, r7, 0x20
    stw r0, 0x1c(r8)
    addi r8, r8, 0x20
    bdnz lbl_8019AECC
    addi r3, r31, 0x600
    stw r0, lbl_80277810(r13)
    stw r0, 0x600(r31)
    stw r0, 0x4(r3)
    stw r0, 0x8(r3)
    stw r0, 0xc(r3)
    stw r0, 0x10(r3)
    stw r0, 0x14(r3)
    stw r0, 0x18(r3)
    stw r0, 0x1c(r3)
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void psRemoveParticle() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8024A670@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r3, lbl_8024A670@l
    bl psKillAllParticle
    bl psKillAllGenerator
    bl _psListClear
    li r0, 0x8
    addi r3, r31, 0x400
    addi r4, r31, 0x100
    addi r5, r31, 0x500
    addi r6, r31, 0x200
    addi r7, r31, 0x300
    addi r8, r31, 0x0
    mtctr r0
lbl_8019B02C:
    li r0, 0x0
    stw r0, 0x0(r3)
    stw r0, 0x0(r4)
    stw r0, 0x0(r5)
    stw r0, 0x0(r6)
    stw r0, 0x0(r7)
    stw r0, 0x0(r8)
    stw r0, 0x4(r3)
    stw r0, 0x4(r4)
    stw r0, 0x4(r5)
    stw r0, 0x4(r6)
    stw r0, 0x4(r7)
    stw r0, 0x4(r8)
    stw r0, 0x8(r3)
    stw r0, 0x8(r4)
    stw r0, 0x8(r5)
    stw r0, 0x8(r6)
    stw r0, 0x8(r7)
    stw r0, 0x8(r8)
    stw r0, 0xc(r3)
    stw r0, 0xc(r4)
    stw r0, 0xc(r5)
    stw r0, 0xc(r6)
    stw r0, 0xc(r7)
    stw r0, 0xc(r8)
    stw r0, 0x10(r3)
    stw r0, 0x10(r4)
    stw r0, 0x10(r5)
    stw r0, 0x10(r6)
    stw r0, 0x10(r7)
    stw r0, 0x10(r8)
    stw r0, 0x14(r3)
    stw r0, 0x14(r4)
    stw r0, 0x14(r5)
    stw r0, 0x14(r6)
    stw r0, 0x14(r7)
    stw r0, 0x14(r8)
    stw r0, 0x18(r3)
    stw r0, 0x18(r4)
    stw r0, 0x18(r5)
    stw r0, 0x18(r6)
    stw r0, 0x18(r7)
    stw r0, 0x18(r8)
    stw r0, 0x1c(r3)
    addi r3, r3, 0x20
    stw r0, 0x1c(r4)
    addi r4, r4, 0x20
    stw r0, 0x1c(r5)
    addi r5, r5, 0x20
    stw r0, 0x1c(r6)
    addi r6, r6, 0x20
    stw r0, 0x1c(r7)
    addi r7, r7, 0x20
    stw r0, 0x1c(r8)
    addi r8, r8, 0x20
    bdnz lbl_8019B02C
    bl psClearPointJObj
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void psGenerateParticle0() {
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
    stfd f25, 0x50(r1)
    psq_st f25, 0x58(r1), 0, 0
    stfd f24, 0x40(r1)
    psq_st f24, 0x48(r1), 0, 0
    stfd f23, 0x30(r1)
    psq_st f23, 0x38(r1), 0, 0
    addi r11, r1, 0x30
    bl _savegpr_22
    fmr f23, f1
    lwz r27, 0xc8(r1)
    fmr f24, f2
    lfs f31, 0xcc(r1)
    fmr f25, f3
    lwz r28, 0xd0(r1)
    fmr f26, f4
    lwz r29, 0xd4(r1)
    fmr f27, f5
    lwz r30, 0xd8(r1)
    fmr f28, f6
    mr r22, r4
    fmr f29, f7
    mr r23, r5
    fmr f30, f8
    mr r24, r8
    mr r25, r9
    mr r26, r10
    bl _psListNew
    mr. r31, r3
    bne lbl_8019B1DC
    li r3, 0x0
    b lbl_8019B3BC
lbl_8019B1DC:
    cmplwi r29, 0x0
    beq lbl_8019B1F0
    lhz r0, 0x1c(r29)
    sth r0, 0x1e(r31)
    b lbl_8019B1F8
lbl_8019B1F0:
    bl psGetNewIDNum
    sth r3, 0x1e(r31)
lbl_8019B1F8:
    li r0, 0x0
    cmplwi r29, 0x0
    stw r0, 0x90(r31)
    beq lbl_8019B21C
    lwz r4, 0x54(r29)
    cmplwi r4, 0x0
    beq lbl_8019B21C
    mr r3, r31
    bl psAttachParticleAppSRT
lbl_8019B21C:
    stb r23, 0x8(r31)
    addi r3, r27, 0x1
    li r0, 0x0
    cmpwi r28, 0x0
    stb r22, 0x1d(r31)
    stw r24, 0x4(r31)
    stb r25, 0x9(r31)
    stfs f23, 0x40(r31)
    stfs f24, 0x44(r31)
    stfs f25, 0x48(r31)
    stfs f26, 0x2c(r31)
    stfs f27, 0x30(r31)
    stfs f28, 0x34(r31)
    stfs f29, 0x4c(r31)
    stfs f30, 0x38(r31)
    stfs f31, 0x3c(r31)
    sth r3, 0x2a(r31)
    stw r26, 0x20(r31)
    sth r0, 0x26(r31)
    sth r0, 0x24(r31)
    beq lbl_8019B27C
    lwz r0, 0x4(r31)
    ori r0, r0, 0x10
    stw r0, 0x4(r31)
lbl_8019B27C:
    neg r0, r26
    li r4, 0x0
    or r0, r0, r26
    li r3, 0xff
    srwi r5, r0, 31
    li r0, 0x33
    sth r5, 0x1a(r31)
    stb r4, 0xa(r31)
    stb r3, 0xb(r31)
    stb r3, 0x15(r31)
    stb r3, 0x14(r31)
    stb r3, 0x13(r31)
    stb r3, 0x12(r31)
    stb r4, 0x19(r31)
    stb r4, 0x18(r31)
    stb r4, 0x17(r31)
    stb r4, 0x16(r31)
    sth r4, 0x10(r31)
    sth r4, 0xe(r31)
    sth r4, 0xc(r31)
    sth r4, 0x6e(r31)
    sth r4, 0x6c(r31)
    stb r0, 0x56(r31)
    lwz r0, 0x4(r31)
    extrwi r0, r0, 2, 8
    cmplwi r0, 0x2
    blt lbl_8019B2F0
    stb r4, 0x57(r31)
    b lbl_8019B2F8
lbl_8019B2F0:
    li r0, 0x1
    stb r0, 0x57(r31)
lbl_8019B2F8:
    li r3, 0xff
    li r0, 0x0
    stb r3, 0x58(r31)
    cmplwi r29, 0x0
    lfs f0, lbl_8027BD90(r2)
    sth r0, 0x7c(r31)
    sth r0, 0x54(r31)
    sth r0, 0x5e(r31)
    stfs f0, 0x68(r31)
    stfs f0, 0x64(r31)
    stfs f0, 0x50(r31)
    stw r29, 0x8c(r31)
    beq lbl_8019B338
    lwz r3, 0x50(r29)
    addi r0, r3, 0x1
    stw r0, 0x50(r29)
lbl_8019B338:
    li r3, 0x0
    li r0, 0xff
    stb r3, 0x59(r31)
    cmplwi r29, 0x0
    lfs f0, lbl_8027BD94(r2)
    sth r3, 0x78(r31)
    sth r3, 0x5a(r31)
    stb r0, 0x80(r31)
    stb r0, 0x81(r31)
    sth r3, 0x7a(r31)
    sth r3, 0x5c(r31)
    stb r0, 0x82(r31)
    stb r0, 0x83(r31)
    stfs f0, 0x88(r31)
    stw r3, 0x94(r31)
    beq lbl_8019B39C
    lwz r3, 0x58(r29)
    cmplwi r3, 0x0
    beq lbl_8019B39C
    lwz r12, 0x0(r3)
    cmplwi r12, 0x0
    beq lbl_8019B39C
    mr r3, r31
    mtctr r12
    bctrl
lbl_8019B39C:
    li r0, 0x0
    cmpwi r30, 0x0
    stw r0, 0x98(r31)
    beq lbl_8019B3B8
    mr r3, r31
    li r4, 0x0
    bl psInterpretParticle0
lbl_8019B3B8:
    mr r3, r31
lbl_8019B3BC:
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
    lfd f26, 0x60(r1)
    psq_l f25, 0x58(r1), 0, 0
    lfd f25, 0x50(r1)
    psq_l f24, 0x48(r1), 0, 0
    lfd f24, 0x40(r1)
    psq_l f23, 0x38(r1), 0, 0
    addi r11, r1, 0x30
    lfd f23, 0x30(r1)
    bl _restgpr_22
    lwz r0, 0xc4(r1)
    mtlr r0
    addi r1, r1, 0xc0
    blr
}

asm void psGenerateParticleID0() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmpwi r4, 0x8
    lis r8, lbl_8024A670@ha
    stw r0, 0x24(r1)
    addi r9, r8, lbl_8024A670@l
    blt lbl_8019B440
    li r3, 0x0
    b lbl_8019B504
lbl_8019B440:
    cmpwi r5, 0x40
    blt lbl_8019B450
    li r3, 0x0
    b lbl_8019B504
lbl_8019B450:
    slwi r10, r5, 2
    addi r8, r9, 0x400
    lwzx r0, r8, r10
    cmpw r6, r0
    blt lbl_8019B46C
    li r3, 0x0
    b lbl_8019B504
lbl_8019B46C:
    addi r8, r9, 0x500
    slwi r0, r6, 2
    lwzx r6, r8, r10
    lwzx r11, r6, r0
    cmplwi r11, 0x0
    bne lbl_8019B48C
    li r3, 0x0
    b lbl_8019B504
lbl_8019B48C:
    addi r6, r9, 0x200
    lhz r9, 0x2(r11)
    lwzx r8, r6, r10
    rlwinm r6, r9, 2, 14, 29
    lhz r0, 0x6(r11)
    lwzx r6, r8, r6
    stw r0, 0x8(r1)
    cmplwi r6, 0x0
    lfs f0, 0x10(r11)
    stfs f0, 0xc(r1)
    beq lbl_8019B4C0
    lhz r0, 0x16(r6)
    b lbl_8019B4C4
lbl_8019B4C0:
    li r0, 0x0
lbl_8019B4C4:
    stw r0, 0x10(r1)
    li r0, 0x0
    lfs f1, lbl_8027BD90(r2)
    addi r10, r11, 0x3c
    stw r0, 0x14(r1)
    fmr f2, f1
    stw r7, 0x18(r1)
    fmr f3, f1
    li r7, 0x0
    lwz r8, 0x8(r11)
    lfs f4, 0x14(r11)
    lfs f5, 0x18(r11)
    lfs f6, 0x1c(r11)
    lfs f7, 0x2c(r11)
    lfs f8, 0xc(r11)
    bl psGenerateParticle0
lbl_8019B504:
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void psGenerateParticle() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    mr r12, r4
    mr r11, r5
    stw r0, 0x24(r1)
    mr r4, r3
    lfs f0, 0x28(r1)
    li r0, 0x1
    stw r9, 0x8(r1)
    mr r9, r7
    lwz r7, 0x2c(r1)
    mr r5, r12
    stfs f0, 0xc(r1)
    li r3, 0x0
    stw r10, 0x10(r1)
    mr r10, r8
    mr r8, r6
    stw r7, 0x14(r1)
    mr r7, r11
    stw r0, 0x18(r1)
    bl psGenerateParticle0
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void psGenerateParticleID() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmpwi r3, 0x8
    lis r6, lbl_8024A670@ha
    stw r0, 0x24(r1)
    mr r8, r4
    addi r6, r6, lbl_8024A670@l
    blt lbl_8019B5A0
    li r3, 0x0
    b lbl_8019B674
lbl_8019B5A0:
    cmpwi r8, 0x40
    blt lbl_8019B5B0
    li r3, 0x0
    b lbl_8019B674
lbl_8019B5B0:
    slwi r7, r8, 2
    addi r4, r6, 0x400
    lwzx r0, r4, r7
    cmpw r5, r0
    blt lbl_8019B5CC
    li r3, 0x0
    b lbl_8019B674
lbl_8019B5CC:
    addi r4, r6, 0x500
    slwi r0, r5, 2
    lwzx r4, r4, r7
    lwzx r11, r4, r0
    cmplwi r11, 0x0
    bne lbl_8019B5EC
    li r3, 0x0
    b lbl_8019B674
lbl_8019B5EC:
    addi r4, r6, 0x200
    lhz r9, 0x2(r11)
    lwzx r5, r4, r7
    rlwinm r4, r9, 2, 14, 29
    lhz r0, 0x6(r11)
    lwzx r4, r5, r4
    stw r0, 0x8(r1)
    cmplwi r4, 0x0
    lfs f0, 0x10(r11)
    stfs f0, 0xc(r1)
    beq lbl_8019B620
    lhz r0, 0x16(r4)
    b lbl_8019B624
lbl_8019B620:
    li r0, 0x0
lbl_8019B624:
    stw r0, 0x10(r1)
    li r4, 0x0
    lfs f1, lbl_8027BD90(r2)
    li r0, 0x1
    stw r4, 0x14(r1)
    mr r4, r3
    fmr f2, f1
    mr r5, r8
    stw r0, 0x18(r1)
    fmr f3, f1
    addi r10, r11, 0x3c
    li r3, 0x0
    lwz r8, 0x8(r11)
    li r7, 0x0
    lfs f4, 0x14(r11)
    lfs f5, 0x18(r11)
    lfs f6, 0x1c(r11)
    lfs f7, 0x2c(r11)
    lfs f8, 0xc(r11)
    bl psGenerateParticle0
lbl_8019B674:
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void psKillParticle() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    li r31, 0x0
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    lbz r3, 0x1d(r3)
    bl _psListGetFirst
    mr r30, r3
    b lbl_8019B738
lbl_8019B6B4:
    cmplw r30, r29
    bne lbl_8019B730
    lwz r4, 0x8c(r29)
    cmplwi r4, 0x0
    beq lbl_8019B6D4
    lwz r3, 0x50(r4)
    subi r0, r3, 0x1
    stw r0, 0x50(r4)
lbl_8019B6D4:
    lwz r0, 0x90(r29)
    cmplwi r0, 0x0
    beq lbl_8019B6E8
    mr r3, r29
    bl psRemoveParticleAppSRT
lbl_8019B6E8:
    mr r3, r30
    bl psDeletePntJObjwithParticle
    mr r3, r30
    mr r4, r31
    bl _psListDelete
    lwz r3, 0x8c(r29)
    cmplwi r3, 0x0
    beq lbl_8019B740
    lwz r3, 0x58(r3)
    cmplwi r3, 0x0
    beq lbl_8019B740
    lwz r12, 0x4(r3)
    cmplwi r12, 0x0
    beq lbl_8019B740
    mr r3, r29
    mtctr r12
    bctrl
    b lbl_8019B740
lbl_8019B730:
    mr r31, r30
    lwz r30, 0x0(r30)
lbl_8019B738:
    cmplwi r30, 0x0
    bne lbl_8019B6B4
lbl_8019B740:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void psKillAllParticle() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r11, r1, 0x20
    bl _savegpr_27
    li r27, 0x0
lbl_8019B774:
    mr r3, r27
    bl _psListGetFirst
    mr r28, r3
    b lbl_8019B82C
lbl_8019B784:
    lwz r29, 0x0(r28)
    li r30, 0x0
    lbz r3, 0x1d(r28)
    bl _psListGetFirst
    mr r31, r3
    b lbl_8019B820
lbl_8019B79C:
    cmplw r31, r28
    bne lbl_8019B818
    lwz r4, 0x8c(r28)
    cmplwi r4, 0x0
    beq lbl_8019B7BC
    lwz r3, 0x50(r4)
    subi r0, r3, 0x1
    stw r0, 0x50(r4)
lbl_8019B7BC:
    lwz r0, 0x90(r28)
    cmplwi r0, 0x0
    beq lbl_8019B7D0
    mr r3, r28
    bl psRemoveParticleAppSRT
lbl_8019B7D0:
    mr r3, r31
    bl psDeletePntJObjwithParticle
    mr r3, r31
    mr r4, r30
    bl _psListDelete
    lwz r3, 0x8c(r28)
    cmplwi r3, 0x0
    beq lbl_8019B828
    lwz r3, 0x58(r3)
    cmplwi r3, 0x0
    beq lbl_8019B828
    lwz r12, 0x4(r3)
    cmplwi r12, 0x0
    beq lbl_8019B828
    mr r3, r28
    mtctr r12
    bctrl
    b lbl_8019B828
lbl_8019B818:
    mr r30, r31
    lwz r31, 0x0(r31)
lbl_8019B820:
    cmplwi r31, 0x0
    bne lbl_8019B79C
lbl_8019B828:
    mr r28, r29
lbl_8019B82C:
    cmplwi r28, 0x0
    bne lbl_8019B784
    addi r27, r27, 0x1
    cmpwi r27, 0x10
    blt lbl_8019B774
    addi r11, r1, 0x20
    bl _restgpr_27
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void psSetPointJObj() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmpwi r3, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    mr r28, r4
    blt lbl_8019B930
    cmpwi r3, 0x8
    ble lbl_8019B88C
    b lbl_8019B930
lbl_8019B88C:
    cmpwi r3, 0x0
    beq lbl_8019B8FC
    lis r4, lbl_8024AC70@ha
    slwi r0, r3, 2
    addi r3, r4, lbl_8024AC70@l
    add r30, r3, r0
    lwzu r3, -0x4(r30)
    cmplw r3, r28
    beq lbl_8019B930
    cmplwi r3, 0x0
    beq lbl_8019B8BC
    bl HSD_JObjUnref
lbl_8019B8BC:
    cmplwi r28, 0x0
    stw r28, 0x0(r30)
    beq lbl_8019B930
    lhz r3, 0x4(r28)
    addi r0, r3, 0x1
    sth r0, 0x4(r28)
    lhz r0, 0x4(r28)
    cmplwi r0, 0xffff
    bne lbl_8019B930
    lis r3, lbl_802185C8@ha
    lis r5, lbl_802185D4@ha
    addi r3, r3, lbl_802185C8@l
    li r4, 0x5d
    addi r5, r5, lbl_802185D4@l
    bl __assert
    b lbl_8019B930
lbl_8019B8FC:
    lis r3, lbl_8024AC70@ha
    li r29, 0x0
    addi r30, r3, lbl_8024AC70@l
    li r31, 0x0
lbl_8019B90C:
    lwz r3, 0x0(r30)
    cmplw r3, r28
    bne lbl_8019B920
    bl HSD_JObjUnref
    stw r31, 0x0(r30)
lbl_8019B920:
    addi r29, r29, 0x1
    addi r30, r30, 0x4
    cmpwi r29, 0x8
    blt lbl_8019B90C
lbl_8019B930:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void psSetPointJObjNodup() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r11, r1, 0x20
    bl _savegpr_27
    mr. r28, r4
    mr r27, r3
    blt lbl_8019BA14
    cmpwi r28, 0x8
    ble lbl_8019B97C
    b lbl_8019BA14
lbl_8019B97C:
    lis r3, lbl_8024AC70@ha
    li r29, 0x0
    addi r30, r3, lbl_8024AC70@l
    li r31, 0x0
lbl_8019B98C:
    lwz r3, 0x0(r30)
    cmplw r3, r27
    bne lbl_8019B9A0
    bl HSD_JObjUnref
    stw r31, 0x0(r30)
lbl_8019B9A0:
    addi r29, r29, 0x1
    addi r30, r30, 0x4
    cmpwi r29, 0x8
    blt lbl_8019B98C
    cmpwi r28, 0x0
    beq lbl_8019BA14
    lis r3, lbl_8024AC70@ha
    slwi r0, r28, 2
    addi r3, r3, lbl_8024AC70@l
    add r30, r3, r0
    lwzu r3, -0x4(r30)
    cmplwi r3, 0x0
    beq lbl_8019B9D8
    bl HSD_JObjUnref
lbl_8019B9D8:
    cmplwi r27, 0x0
    stw r27, 0x0(r30)
    beq lbl_8019BA14
    lhz r3, 0x4(r27)
    addi r0, r3, 0x1
    sth r0, 0x4(r27)
    lhz r0, 0x4(r27)
    cmplwi r0, 0xffff
    bne lbl_8019BA14
    lis r3, lbl_802185C8@ha
    lis r5, lbl_802185D4@ha
    addi r3, r3, lbl_802185C8@l
    li r4, 0x5d
    addi r5, r5, lbl_802185D4@l
    bl __assert
lbl_8019BA14:
    addi r11, r1, 0x20
    bl _restgpr_27
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void psClearPointJObj() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8024AC70@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    li r31, 0x0
    stw r30, 0x18(r1)
    addi r30, r3, lbl_8024AC70@l
    stw r29, 0x14(r1)
    li r29, 0x0
lbl_8019BA54:
    lwz r3, 0x0(r30)
    cmplwi r3, 0x0
    beq lbl_8019BA68
    bl HSD_JObjUnref
    stw r31, 0x0(r30)
lbl_8019BA68:
    addi r29, r29, 0x1
    addi r30, r30, 0x4
    cmpwi r29, 0x8
    blt lbl_8019BA54
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void psDeletePntJObjwithParticle() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    lwz r4, 0x4(r3)
    rlwinm. r0, r4, 0, 16, 16
    beq lbl_8019BAD8
    lis r3, lbl_8024AC70@ha
    rlwinm r30, r4, 22, 27, 29
    addi r31, r3, lbl_8024AC70@l
    lwzx r3, r31, r30
    cmplwi r3, 0x0
    beq lbl_8019BAD8
    bl HSD_JObjUnref
    li r0, 0x0
    stwx r0, r31, r30
lbl_8019BAD8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void psKillFamily() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_25
    mr r29, r3
    mr r3, r4
    li r31, 0x0
    bl _psListGetFirst
    clrlwi r26, r29, 16
    mr r30, r3
    b lbl_8019BBD4
lbl_8019BB20:
    lhz r0, 0x1e(r30)
    lwz r25, 0x0(r30)
    cmplw r0, r26
    bne lbl_8019BBCC
    lwz r4, 0x8c(r30)
    cmplwi r4, 0x0
    beq lbl_8019BB48
    lwz r3, 0x50(r4)
    subi r0, r3, 0x1
    stw r0, 0x50(r4)
lbl_8019BB48:
    lwz r0, 0x90(r30)
    cmplwi r0, 0x0
    beq lbl_8019BB5C
    mr r3, r30
    bl psRemoveParticleAppSRT
lbl_8019BB5C:
    lwz r4, 0x4(r30)
    rlwinm. r0, r4, 0, 16, 16
    beq lbl_8019BB8C
    lis r3, lbl_8024AC70@ha
    rlwinm r27, r4, 22, 27, 29
    addi r28, r3, lbl_8024AC70@l
    lwzx r3, r28, r27
    cmplwi r3, 0x0
    beq lbl_8019BB8C
    bl HSD_JObjUnref
    li r0, 0x0
    stwx r0, r28, r27
lbl_8019BB8C:
    mr r3, r30
    mr r4, r31
    bl _psListDelete
    lwz r3, 0x8c(r30)
    cmplwi r3, 0x0
    beq lbl_8019BBD0
    lwz r3, 0x58(r3)
    cmplwi r3, 0x0
    beq lbl_8019BBD0
    lwz r12, 0x4(r3)
    cmplwi r12, 0x0
    beq lbl_8019BBD0
    mr r3, r30
    mtctr r12
    bctrl
    b lbl_8019BBD0
lbl_8019BBCC:
    mr r31, r30
lbl_8019BBD0:
    mr r30, r25
lbl_8019BBD4:
    cmplwi r30, 0x0
    bne lbl_8019BB20
    mr r3, r29
    bl psKillGeneratorID
    addi r11, r1, 0x30
    bl _restgpr_25
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void psKillGeneratorChild() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_25
    mr r28, r3
    li r31, 0x0
    lhz r29, 0x1c(r3)
    lbz r3, 0x19(r3)
    bl _psListGetFirst
    mr r30, r3
    b lbl_8019BCF0
lbl_8019BC2C:
    lhz r0, 0x1e(r30)
    lwz r25, 0x0(r30)
    cmplw r0, r29
    bne lbl_8019BCE8
    lwz r4, 0x8c(r30)
    cmplwi r4, 0x0
    beq lbl_8019BCE8
    cmplw r4, r28
    bne lbl_8019BCE8
    cmplwi r4, 0x0
    beq lbl_8019BC64
    lwz r3, 0x50(r4)
    subi r0, r3, 0x1
    stw r0, 0x50(r4)
lbl_8019BC64:
    lwz r0, 0x90(r30)
    cmplwi r0, 0x0
    beq lbl_8019BC78
    mr r3, r30
    bl psRemoveParticleAppSRT
lbl_8019BC78:
    lwz r4, 0x4(r30)
    rlwinm. r0, r4, 0, 16, 16
    beq lbl_8019BCA8
    lis r3, lbl_8024AC70@ha
    rlwinm r26, r4, 22, 27, 29
    addi r27, r3, lbl_8024AC70@l
    lwzx r3, r27, r26
    cmplwi r3, 0x0
    beq lbl_8019BCA8
    bl HSD_JObjUnref
    li r0, 0x0
    stwx r0, r27, r26
lbl_8019BCA8:
    mr r3, r30
    mr r4, r31
    bl _psListDelete
    lwz r3, 0x8c(r30)
    cmplwi r3, 0x0
    beq lbl_8019BCEC
    lwz r3, 0x58(r3)
    cmplwi r3, 0x0
    beq lbl_8019BCEC
    lwz r12, 0x4(r3)
    cmplwi r12, 0x0
    beq lbl_8019BCEC
    mr r3, r30
    mtctr r12
    bctrl
    b lbl_8019BCEC
lbl_8019BCE8:
    mr r31, r30
lbl_8019BCEC:
    mr r30, r25
lbl_8019BCF0:
    cmplwi r30, 0x0
    bne lbl_8019BC2C
    addi r11, r1, 0x30
    bl _restgpr_25
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void psPauseFamily() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    mr r3, r4
    bl _psListGetFirst
    clrlwi r4, r31, 16
    b lbl_8019BD50
lbl_8019BD34:
    lhz r0, 0x1e(r3)
    cmplw r0, r4
    bne lbl_8019BD4C
    lwz r0, 0x4(r3)
    ori r0, r0, 0x800
    stw r0, 0x4(r3)
lbl_8019BD4C:
    lwz r3, 0x0(r3)
lbl_8019BD50:
    cmplwi r3, 0x0
    bne lbl_8019BD34
    lwz r4, lbl_80277830(r13)
    clrlwi r3, r31, 16
    b lbl_8019BD80
lbl_8019BD64:
    lhz r0, 0x1c(r4)
    cmplw r0, r3
    bne lbl_8019BD7C
    lwz r0, 0x4(r4)
    ori r0, r0, 0x800
    stw r0, 0x4(r4)
lbl_8019BD7C:
    lwz r4, 0x0(r4)
lbl_8019BD80:
    cmplwi r4, 0x0
    bne lbl_8019BD64
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void psRestartFamily() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    mr r3, r4
    bl _psListGetFirst
    clrlwi r4, r31, 16
    b lbl_8019BDDC
lbl_8019BDC0:
    lhz r0, 0x1e(r3)
    cmplw r0, r4
    bne lbl_8019BDD8
    lwz r0, 0x4(r3)
    rlwinm r0, r0, 0, 21, 19
    stw r0, 0x4(r3)
lbl_8019BDD8:
    lwz r3, 0x0(r3)
lbl_8019BDDC:
    cmplwi r3, 0x0
    bne lbl_8019BDC0
    lwz r4, lbl_80277830(r13)
    clrlwi r3, r31, 16
    b lbl_8019BE0C
lbl_8019BDF0:
    lhz r0, 0x1c(r4)
    cmplw r0, r3
    bne lbl_8019BE08
    lwz r0, 0x4(r4)
    rlwinm r0, r0, 0, 21, 19
    stw r0, 0x4(r4)
lbl_8019BE08:
    lwz r4, 0x0(r4)
lbl_8019BE0C:
    cmplwi r4, 0x0
    bne lbl_8019BDF0
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (03/10/26 18:23) — T5.52: C del port de particle.c, escrito desde el asm de G4NJDA (KAR solo como referencia de
 * nombres). Structs, tablas globales y firmas en sysdolphin/particle.h. Las direcciones que salen de índices o de
 * desplazamientos de los datos (banco, id, tablas del .ptl) se calculan en u32, como la consola, y después DP. */
#include "game/sdk.h"
#include "sysdolphin/jobj.h"
#include "sysdolphin/particle.h"

extern const gf32 lbl_8027BD90; /* 0.0f */
extern const gf32 lbl_8027BD94; /* 1.0f */
extern char lbl_80218568[];     /* "particle.c"; +0xC y +0x3C: mensajes de OSPanic */
extern char lbl_802185C8[];     /* "object.h" */
extern char lbl_802185D4[];     /* "HSD_OBJ(o)->ref_count != HSD_OBJ_NOREF" */
void OSPanic(const char* file, int line, const char* msg, ...);
void __assert(char* file, int line, char* cond);
s32 _psLinkInit(s32 nfree);
void _psListClear(void);
HSD_Particle* _psListNew(HSD_Particle* after, s32 link);
HSD_Particle* _psListGetFirst(s32 link);
void _psListDelete(HSD_Particle* p, HSD_Particle* prev);
s32 psGetNewIDNum(void);
void psAttachParticleAppSRT(HSD_Particle* p, void* appsrt);
void psRemoveParticleAppSRT(HSD_Particle* p);
s32 psInterpretParticle0(HSD_Particle* p, HSD_Particle* prev);
void psKillGeneratorID(s32 id);
void psKillAllGenerator(void);

/* RKO (03/10/26 18:23) — T5.52: lo que particle.c lee de un generador (generator.c tiene el struct completo) y sus
 * funciones de usuario (+0x58: al crear y al borrar cada partícula hija). */
typedef struct DISC_STRUCT ps_userfunc {
    u32 on_create;             /* 0x0 (partícula) */
    u32 on_delete;             /* 0x4 (partícula) */
} ps_userfunc;
GMEM_ASSERT_SIZE(ps_userfunc, 0x8);

typedef struct DISC_STRUCT ps_genv {
    DISC_PTR(struct ps_genv) next; /* 0x00 lista lbl_80277830 */
    u32 kind;                  /* 0x04 PS_KIND_PAUSE */
    u8 u08[0x11];              /* 0x08 */
    u8 link;                   /* 0x19 lista de sus partículas */
    u8 u1A[2];                 /* 0x1A */
    u16 id;                    /* 0x1C familia */
    u8 u1E[0x32];              /* 0x1E */
    u32 nchild;                /* 0x50 partículas vivas que creó */
    DISC_PTR(void) appsrt;     /* 0x54 */
    DISC_PTR(ps_userfunc) user; /* 0x58 */
} ps_genv;
GMEM_ASSERT_SIZE(ps_genv, 0x5C);

/* RKO (03/10/26 19:50) — T5.52: palabra `tab` (PS_BANK_*) del banco b, con la aritmética de 32 bits de la consola
 * (b < 0 no se comprueba) */
#define PS_BANKW(tab, b) DP(gu32, GADDR(lbl_8024A670) + (u32)(tab) + (u32)(b) * 4u)

/* RKO (03/10/26 18:23) — T5.52: relocaliza un banco recién cargado: desplazamientos → direcciones (sumando la base de
 * su tabla), y en cada programa kind &= ~0x0E000000, |= 0x08000000. Programas: versión 0 (n en +4, tabla en +8, suma
 * también los 0) o 0x40-0x43 (primer id en +4, n en +8, tabla en +0xC, salta los 0). Texturas: cada grupo con sus
 * imágenes y, si el formato es 8-10, sus paletas. Formas (si hay): tantas como grupos de texturas, cada una con su
 * tabla. Con otra versión, el asm marca los programas con r0/r7/r8 sin inicializar (los del llamador; en
 * psInitDataBank, LR, form y 0x80220000), y luego OSPanic: aquí no se marca ninguno (lo que da el arnés, con los
 * registros a 0). */
void psInitDataBankLocate(void* cmd, void* tex, void* form) {
    u32 cb = GA_RAW(cmd);
    u32 tb = GA_RAW(tex);
    u32 fb = GA_RAW(form);
    u32 lo = 0, hi = 0, tab = 0; /* r0, r7, r8 */
    u16 ver = DP(gu16, cb)->v;
    s32 m, i;
    u32 j;

    if (ver == 0) {
        s32 n = DP(gs32, cb + 4)->v;

        tab = cb + 8;
        hi = (u32)n;
        for (i = 0; i < n; i++) {
            gu32* w = DP(gu32, cb + 8 + (u32)i * 4u);

            w->v = w->v + cb;
        }
    } else if (ver >= 0x40 && ver < 0x44) {
        u32 a = DP(gu32, cb + 4)->v;
        u32 b = DP(gu32, cb + 8)->v;

        tab = cb + 0xC - a * 4u;
        hi = b + a;
        lo = a;
        for (i = 0; i < DP(gs32, cb + 8)->v; i++) {
            gu32* w = DP(gu32, cb + 0xC + (u32)i * 4u);

            if (w->v != 0) w->v = w->v + cb;
        }
    }
    if ((s32)lo < (s32)hi) {
        u32 cnt = hi - lo;
        u32 e = tab + lo * 4u;

        for (j = 0; j < cnt; j++, e += 4) {
            if (DP(gu32, e)->v != 0) {
                gu32* k = DP(gu32, DP(gu32, e)->v + 8);

                k->v &= ~0x0E000000u;
                k = DP(gu32, DP(gu32, e)->v + 8); /* el asm relee la entrada */
                k->v |= 0x08000000u;
            }
        }
    }

    m = DP(gs32, tb)->v; /* se lee una vez: también es la cuenta de las formas */
    for (i = 0; i < m; i++) {
        gu32* w = DP(gu32, tb + 4 + (u32)i * 4u);

        if (w->v != 0) w->v = w->v + tb;
    }
    for (i = 0; i < m; i++) {
        gu32* g = DP(gu32, tb + 4 + (u32)i * 4u);
        u32 td, fmt;

        if (g->v == 0) continue;
        /* imágenes: el asm relee g y td->num en cada vuelta */
        j = 0;
        for (;;) {
            gu32* w;

            td = g->v;
            if (!(j < DP(HSD_PSTexGroup, td)->num)) break;
            w = DP(gu32, td + 0x18 + j * 4u);
            if (w->v != 0) w->v = w->v + tb;
            j++;
        }
        fmt = DP(HSD_PSTexGroup, td)->fmt;
        if (fmt != 8 && fmt != 9 && fmt != 10) continue;
        if (DP(HSD_PSTexGroup, td)->palflag & 1) {
            /* una paleta tras las imágenes */
            gu32* w = DP(gu32, td + DP(HSD_PSTexGroup, td)->num * 4u + 0x18);

            if (w->v != 0) w->v = w->v + tb;
        } else if (DP(HSD_PSTexGroup, td)->n_tlut != 0) {
            /* n_tlut paletas: de num a num + n_tlut (los dos releídos de g en cada vuelta) */
            for (j = DP(HSD_PSTexGroup, td)->num;; j++) {
                HSD_PSTexGroup* t = DP(HSD_PSTexGroup, g->v);
                gu32* w;

                if (!(j < t->num + t->n_tlut)) break;
                w = DP(gu32, g->v + 0x18 + j * 4u);
                if (w->v != 0) w->v = w->v + tb;
            }
        } else {
            /* una paleta por imagen: de num a 2·num */
            for (j = DP(HSD_PSTexGroup, td)->num;; j++) {
                HSD_PSTexGroup* t = DP(HSD_PSTexGroup, g->v);
                gu32* w;

                if (!(j < (t->num << 1))) break;
                w = DP(gu32, g->v + 0x18 + j * 4u);
                if (w->v != 0) w->v = w->v + tb;
            }
        }
    }

    if (fb == 0) return;
    for (i = 0; i < m; i++) {
        gu32* f = DP(gu32, fb + 4 + (u32)i * 4u);
        u32 sub;

        if (f->v == 0) continue;
        f->v = f->v + fb;
        sub = f->v;
        for (j = 0; j < DP(gu32, sub)->v; j++) {
            gu32* w = DP(gu32, sub + 4 + j * 4u);

            if (w->v != 0) w->v = w->v + fb;
        }
    }
}

/* RKO (03/10/26 18:23) — T5.52: registra el banco `bank` (< 64; los negativos pasan, como en el asm): relocaliza sus
 * tablas y apunta en lbl_8024A670 ref, número y tabla de grupos de texturas, tabla de formas, número y tabla de
 * programas. Las formas tienen que ser tantas como los grupos de texturas (si no, OSPanic, y sigue). */
void psInitDataBank(s32 bank, void* cmd, void* tex, void* ref, void* form) {
    u32 cb = GA_RAW(cmd);
    u32 tb = GA_RAW(tex);
    u32 fb = GA_RAW(form);
    u16 ver;

    if (bank >= 0x40) return;
    psInitDataBankLocate(cmd, tex, form);
    if (fb != 0 && DP(gs32, fb)->v != DP(gs32, tb)->v) {
        OSPanic(lbl_80218568, 0x5F, lbl_80218568 + 0xC);
    }
    PS_BANKW(PS_BANK_REF, bank)->v = GA_RAW(ref);
    PS_BANKW(PS_BANK_NTEX, bank)->v = DP(gu32, tb)->v;
    PS_BANKW(PS_BANK_TEX, bank)->v = tb + 4;
    PS_BANKW(PS_BANK_FORM, bank)->v = fb != 0 ? fb + 4 : 0;
    ver = DP(gu16, cb)->v;
    if (ver == 0) {
        PS_BANKW(PS_BANK_NCMD, bank)->v = DP(gu32, cb + 4)->v;
        PS_BANKW(PS_BANK_CMD, bank)->v = cb + 8;
    } else if (ver >= 0x40 && ver < 0x44) {
        u32 a = DP(gu32, cb + 4)->v;
        u32 b = DP(gu32, cb + 8)->v;

        PS_BANKW(PS_BANK_NCMD, bank)->v = b + a;
        PS_BANKW(PS_BANK_CMD, bank)->v = cb + 0xC - a * 4u;
    } else {
        OSPanic(lbl_80218568, 0x7D, lbl_80218568 + 0x3C);
    }
}

/* RKO (03/10/26 18:23) — T5.52: listas (reserva nfree partículas libres), contadores de vivas y tablas de bancos y de
 * JObj de anclaje a 0 */
void psInitParticle(s32 nfree) {
    s32 i;

    _psLinkInit(nfree);
    lbl_8027781E.v = 0;
    lbl_80277818.v = 0;
    for (i = 0; i < 6 * PS_BANKS; i++) lbl_8024A670[i].v = 0;
    lbl_80277810.v = 0;
    for (i = 0; i < PS_PNTJOBJS; i++) lbl_8024AC70[i].v = 0;
}

/* RKO (03/10/26 18:23) — T5.52: mata partículas y generadores, vacía las listas, olvida los bancos y suelta los JObj de
 * anclaje (sin tocar lbl_80277810 ni los contadores) */
void psRemoveParticle(void) {
    s32 i;

    psKillAllParticle();
    psKillAllGenerator();
    _psListClear();
    for (i = 0; i < 6 * PS_BANKS; i++) lbl_8024A670[i].v = 0;
    psClearPointJObj();
}

/* RKO (03/10/26 18:23) — T5.52: alta de una partícula en la lista `link` (detrás de `after`, o al principio). Su
 * familia es la del generador o un id nuevo; hereda el AppSRT del generador, cuenta como hija suya y llama a su
 * on_create. Con `interpret`, ejecuta ya su primer frame de programa. */
HSD_Particle* psGenerateParticle0(HSD_Particle* after, s32 link, s32 bank, u32 unused3, u32 unused4, u32 kind,
                                  s32 tex_group, void* cmd_list, s32 life, f32 x, f32 y, f32 z, f32 vx, f32 vy,
                                  f32 vz, f32 size, f32 grav, f32 fric, s32 palflag, void* gen, s32 interpret) {
    ps_genv* g = (ps_genv*)gen;
    HSD_Particle* p;

    (void)unused3;
    (void)unused4;
    p = _psListNew(after, link);
    if (p == NULL) return NULL;
    if (g != NULL) {
        p->id = g->id;
    } else {
        p->id = (u16)psGetNewIDNum();
    }
    p->appsrt = 0;
    if (g != NULL && g->appsrt != 0) psAttachParticleAppSRT(p, GP_RAW(void, g->appsrt));
    p->bank = (u8)bank;
    p->link = (u8)link;
    p->kind = kind;
    p->tex_group = (u8)tex_group;
    p->pos[0] = x;
    p->pos[1] = y;
    p->pos[2] = z;
    p->vel[0] = vx;
    p->vel[1] = vy;
    p->vel[2] = vz;
    p->size = size;
    p->grav = grav;
    p->fric = fric;
    p->life = (u16)(life + 1);
    p->cmd_list = GA_RAW(cmd_list);
    p->cmd_mark = 0;
    p->cmd_ptr = 0;
    if (palflag != 0) p->kind |= PS_KIND_PALETTE;
    p->cmd_wait = GA_RAW(cmd_list) != 0;
    p->pose = 0;
    p->palette = 0xFF;
    p->prim_col[3] = 0xFF;
    p->prim_col[2] = 0xFF;
    p->prim_col[1] = 0xFF;
    p->prim_col[0] = 0xFF;
    p->env_col[3] = 0;
    p->env_col[2] = 0;
    p->env_col[1] = 0;
    p->env_col[0] = 0;
    p->u10 = 0;
    p->u0E = 0;
    p->u0C = 0;
    p->u6E = 0;
    p->u6C = 0;
    p->u56 = 0x33;
    p->u57 = PS_KIND_BLEND(p->kind) < 2 ? 1 : 0;
    p->u58 = 0xFF;
    p->u7C = 0;
    p->u54 = 0;
    p->u5E = 0;
    p->u68 = lbl_8027BD90.v;
    p->u64 = lbl_8027BD90.v;
    p->rotate = lbl_8027BD90.v;
    DP_SET(p->gen, g);
    if (g != NULL) g->nchild++;
    p->u59 = 0;
    p->u78 = 0;
    p->u5A = 0;
    p->u80[0] = 0xFF;
    p->u80[1] = 0xFF;
    p->u7A = 0;
    p->u5C = 0;
    p->u80[2] = 0xFF;
    p->u80[3] = 0xFF;
    p->u88 = lbl_8027BD94.v;
    p->user = 0;
    if (g != NULL) {
        ps_userfunc* uf = DP(ps_userfunc, g->user);

        if (uf != NULL && uf->on_create != 0) GFNCALL(void (*)(HSD_Particle*), uf->on_create)(p);
    }
    p->callback = 0;
    if (interpret != 0) psInterpretParticle0(p, NULL);
    return p;
}

/* RKO (03/10/26 18:23) — T5.52: partícula del programa `id` del banco `bank` en reposo en el origen, con los valores
 * de la cabecera del programa (vida, kind, velocidad, tamaño, gravedad, rozamiento) y la paleta de su grupo de
 * texturas; sin generador. NULL si link ≥ 8, bank ≥ 64, id fuera del banco o programa vacío. En r6 el asm deja el
 * grupo de texturas (psGenerateParticle0 no lo lee). */
HSD_Particle* psGenerateParticleID0(HSD_Particle* after, s32 link, s32 bank, s32 id, s32 interpret) {
    HSD_PSCmdList* c;
    HSD_PSTexGroup* t;

    if (link >= 8) return NULL;
    if (bank >= 0x40) return NULL;
    if (!(id < (s32)PS_BANKW(PS_BANK_NCMD, bank)->v)) return NULL;
    c = DP(HSD_PSCmdList, DP(gu32, PS_BANKW(PS_BANK_CMD, bank)->v + (u32)id * 4u)->v);
    if (c == NULL) return NULL;
    t = DP(HSD_PSTexGroup, DP(gu32, PS_BANKW(PS_BANK_TEX, bank)->v + (u32)c->tex_group * 4u)->v);
    return psGenerateParticle0(after, link, bank, GA_RAW(t), 0, c->kind, c->tex_group, (u8*)c + PS_CMDLIST_CODE,
                               c->life, lbl_8027BD90.v, lbl_8027BD90.v, lbl_8027BD90.v, c->vel[0], c->vel[1],
                               c->vel[2], c->size, c->grav, c->fric, t != NULL ? t->palflag : 0, NULL, interpret);
}

/* RKO (03/10/26 18:23) — T5.52: alta al principio de la lista, con primer frame de programa (lo que usan los
 * generadores). El asm pasa en r6 kind y en r7 el `unused` de r5; psGenerateParticle0 no los lee. */
HSD_Particle* psGenerateParticle(s32 link, s32 bank, u32 unused, u32 kind, s32 tex_group, void* cmd_list, s32 life,
                                 s32 palflag, f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz, f32 size, f32 grav,
                                 f32 fric, void* gen) {
    return psGenerateParticle0(NULL, link, bank, kind, unused, kind, tex_group, cmd_list, life, x, y, z, vx, vy, vz,
                               size, grav, fric, palflag, gen, 1);
}

/* RKO (03/10/26 18:23) — T5.52: psGenerateParticleID0 al principio de la lista y con primer frame de programa. En r6
 * el asm deja la base de las tablas de bancos (sin uso). */
HSD_Particle* psGenerateParticleID(s32 link, s32 bank, s32 id) {
    HSD_PSCmdList* c;
    HSD_PSTexGroup* t;

    if (link >= 8) return NULL;
    if (bank >= 0x40) return NULL;
    if (!(id < (s32)PS_BANKW(PS_BANK_NCMD, bank)->v)) return NULL;
    c = DP(HSD_PSCmdList, DP(gu32, PS_BANKW(PS_BANK_CMD, bank)->v + (u32)id * 4u)->v);
    if (c == NULL) return NULL;
    t = DP(HSD_PSTexGroup, DP(gu32, PS_BANKW(PS_BANK_TEX, bank)->v + (u32)c->tex_group * 4u)->v);
    return psGenerateParticle0(NULL, link, bank, GADDR(lbl_8024A670), 0, c->kind, c->tex_group,
                               (u8*)c + PS_CMDLIST_CODE, c->life, lbl_8027BD90.v, lbl_8027BD90.v, lbl_8027BD90.v,
                               c->vel[0], c->vel[1], c->vel[2], c->size, c->grav, c->fric,
                               t != NULL ? t->palflag : 0, NULL, 1);
}

/* RKO (03/10/26 18:23) — T5.52: baja de p (que va detrás de prev en su lista): una hija menos para su generador,
 * fuera su AppSRT y su JObj de anclaje, a la lista libre, y on_delete del generador (releído tras sacarla). Es el
 * cuerpo que el asm repite en psKillParticle, psKillAllParticle, psKillFamily y psKillGeneratorChild (en las dos
 * últimas con psDeletePntJObjwithParticle en línea; mismo efecto). */
static void ps_kill(HSD_Particle* p, HSD_Particle* prev) {
    ps_genv* g = DP(ps_genv, p->gen);

    if (g != NULL) g->nchild--;
    if (p->appsrt != 0) psRemoveParticleAppSRT(p);
    psDeletePntJObjwithParticle(p);
    _psListDelete(p, prev);
    g = DP(ps_genv, p->gen);
    if (g != NULL) {
        ps_userfunc* uf = DP(ps_userfunc, g->user);

        if (uf != NULL && uf->on_delete != 0) GFNCALL(void (*)(HSD_Particle*), uf->on_delete)(p);
    }
}

/* RKO (03/10/26 19:50) — T5.52: busca p en su lista (para tener el anterior) y la da de baja; si no está, nada */
static void ps_kill_find(HSD_Particle* p) {
    HSD_Particle* prev = NULL;
    HSD_Particle* q = _psListGetFirst(p->link);

    while (q != NULL) {
        if (q == p) {
            ps_kill(p, prev);
            return;
        }
        prev = q;
        q = DP(HSD_Particle, q->next);
    }
}

/* RKO (03/10/26 18:23) — T5.52: baja de una partícula */
void psKillParticle(HSD_Particle* p) {
    ps_kill_find(p);
}

/* RKO (03/10/26 18:23) — T5.52: baja de todas las partículas de las 16 listas (el siguiente se lee antes) */
void psKillAllParticle(void) {
    s32 i;

    for (i = 0; i < 0x10; i++) {
        HSD_Particle* p = _psListGetFirst(i);

        while (p != NULL) {
            u32 next = p->next;

            ps_kill_find(p);
            p = DP(HSD_Particle, next);
        }
    }
}

/* RKO (03/10/26 18:23) — T5.52: JObj de anclaje. idx 1-8: lo pone en el hueco idx-1 (suelta el anterior si es otro;
 * toma una referencia). idx 0: suelta y vacía los huecos que tengan ese JObj (con NULL, HSD_JObjUnref(NULL) en cada
 * hueco vacío, como el asm). Otros idx: nada. */
void psSetPointJObj(s32 idx, void* jobj) {
    HSD_JObj* j = (HSD_JObj*)jobj;
    s32 i;

    if (idx < 0) return;
    if (idx > 8) return;
    if (idx != 0) {
        gu32* slot = &lbl_8024AC70[idx - 1];
        u32 old = slot->v;

        if (old == GA_RAW(j)) return;
        if (old != 0) HSD_JObjUnref(DP(HSD_JObj, old));
        DP_SET(slot->v, j);
        if (j != NULL) {
            j->object.ref_count++;
            if (j->object.ref_count == HSD_OBJ_NOREF) __assert(lbl_802185C8, 0x5D, lbl_802185D4);
        }
        return;
    }
    for (i = 0; i < PS_PNTJOBJS; i++) {
        if (lbl_8024AC70[i].v == GA_RAW(j)) {
            HSD_JObjUnref(DP(HSD_JObj, lbl_8024AC70[i].v));
            lbl_8024AC70[i].v = 0;
        }
    }
}

/* RKO (03/10/26 18:23) — T5.52: como psSetPointJObj, pero el JObj queda en un solo hueco: primero lo quita de todos y,
 * con idx 1-8, lo pone en idx-1 (soltando el que hubiera) */
void psSetPointJObjNodup(void* jobj, s32 idx) {
    HSD_JObj* j = (HSD_JObj*)jobj;
    gu32* slot;
    s32 i;

    if (idx < 0) return;
    if (idx > 8) return;
    for (i = 0; i < PS_PNTJOBJS; i++) {
        if (lbl_8024AC70[i].v == GA_RAW(j)) {
            HSD_JObjUnref(DP(HSD_JObj, lbl_8024AC70[i].v));
            lbl_8024AC70[i].v = 0;
        }
    }
    if (idx == 0) return;
    slot = &lbl_8024AC70[idx - 1];
    if (slot->v != 0) HSD_JObjUnref(DP(HSD_JObj, slot->v));
    DP_SET(slot->v, j);
    if (j != NULL) {
        j->object.ref_count++;
        if (j->object.ref_count == HSD_OBJ_NOREF) __assert(lbl_802185C8, 0x5D, lbl_802185D4);
    }
}

/* RKO (03/10/26 18:23) — T5.52: suelta y vacía los 8 JObj de anclaje */
void psClearPointJObj(void) {
    s32 i;

    for (i = 0; i < PS_PNTJOBJS; i++) {
        if (lbl_8024AC70[i].v != 0) {
            HSD_JObjUnref(DP(HSD_JObj, lbl_8024AC70[i].v));
            lbl_8024AC70[i].v = 0;
        }
    }
}

/* RKO (03/10/26 18:23) — T5.52: si la partícula tiene JObj de anclaje (kind 0x8000), lo suelta y vacía su hueco
 * ((kind >> 12) & 7) */
void psDeletePntJObjwithParticle(HSD_Particle* p) {
    u32 k = p->kind;

    if (k & PS_KIND_PNTJOBJ) {
        gu32* slot = &lbl_8024AC70[PS_KIND_PNT_IDX(k)];

        if (slot->v != 0) {
            HSD_JObjUnref(DP(HSD_JObj, slot->v));
            slot->v = 0;
        }
    }
}

/* RKO (03/10/26 18:23) — T5.52: baja de las partículas de la familia `id` (u16) en la lista `link` y de sus
 * generadores (psKillGeneratorID con el id entero) */
void psKillFamily(s32 id, s32 link) {
    HSD_Particle* prev = NULL;
    HSD_Particle* p = _psListGetFirst(link);

    while (p != NULL) {
        u16 pid = p->id;
        u32 next = p->next;

        if (pid == (u16)id) {
            ps_kill(p, prev);
        } else {
            prev = p;
        }
        p = DP(HSD_Particle, next);
    }
    psKillGeneratorID(id);
}

/* RKO (03/10/26 18:23) — T5.52: baja de las partículas hijas de un generador (su familia y su +0x8C) */
void psKillGeneratorChild(void* gen) {
    ps_genv* g = (ps_genv*)gen;
    HSD_Particle* prev = NULL;
    u16 gid = g->id;
    HSD_Particle* p = _psListGetFirst(g->link);

    while (p != NULL) {
        u16 pid = p->id;
        u32 next = p->next;

        if (pid == gid && p->gen != 0 && p->gen == GA_RAW(g)) {
            ps_kill(p, prev);
        } else {
            prev = p;
        }
        p = DP(HSD_Particle, next);
    }
}

/* RKO (03/10/26 18:23) — T5.52: pausa (kind |= 0x800) las partículas de la familia `id` de la lista `link` y todos
 * los generadores de esa familia */
void psPauseFamily(s32 id, s32 link) {
    HSD_Particle* p = _psListGetFirst(link);
    ps_genv* g;

    for (; p != NULL; p = DP(HSD_Particle, p->next)) {
        if (p->id == (u16)id) p->kind |= PS_KIND_PAUSE;
    }
    for (g = DP(ps_genv, lbl_80277830.v); g != NULL; g = DP(ps_genv, g->next)) {
        if (g->id == (u16)id) g->kind |= PS_KIND_PAUSE;
    }
}

/* RKO (03/10/26 18:23) — T5.52: quita la pausa (kind &= ~0x800) de lo mismo que psPauseFamily */
void psRestartFamily(s32 id, s32 link) {
    HSD_Particle* p = _psListGetFirst(link);
    ps_genv* g;

    for (; p != NULL; p = DP(HSD_Particle, p->next)) {
        if (p->id == (u16)id) p->kind &= ~PS_KIND_PAUSE;
    }
    for (g = DP(ps_genv, lbl_80277830.v); g != NULL; g = DP(ps_genv, g->next)) {
        if (g->id == (u16)id) g->kind &= ~PS_KIND_PAUSE;
    }
}

#undef PS_BANKW
#endif
