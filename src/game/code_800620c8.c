/* RKO (02/10/26 21:27) — T5.50: game/code_800620c8.c (0x800620C8-0x8006324C, G4NJDA; trozo sin nombre en el hueco entre stage.c y chr_misc.c, sin parches de SCON4; decomp propio desde el asm de GNT4): funciones del escenario del grupo 0x23 de la VM (fn_800624B0, fn_800627C8, fn_80062928) y vecinas (9 funciones). En el DOL, su asm original; en el port, C de lo que se alcanza. fn_800627C8 era un stub: los modelos del escenario y sus GObj sobrevivían al combate, el script liberaba su .dat y en el combate siguiente la cámara dibujaba sus PObj sobre memoria ya reutilizada (title/0200.txg). */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_JObjClearFlags();
void HSD_JObjClearFlagsAll();
void HSD_JObjSetFlags();
void HSD_JObjSetFlagsAll();
void HSD_Rand();
void PSMTXIdentity();
void PSVECMag();
void TskFree();
void TskSendMsg();
void TskSetPrevMalloc();
void fn_80014934();
void fn_80060DB0();
void fn_80065CA4();
void fn_80067444();
void fn_80067A88();
void fn_80067AB8();
void fn_80067C50();
void fn_80067D14();
void fn_8006B5AC();
void fn_8006BFC4();
void fn_800706F0();
extern u8 jumptable_8020A248[];
extern u8 jumptable_8020A268[];
extern u8 lbl_80222FB0[];
extern u8 lbl_8022342C[];
extern u8 lbl_802261D8[];
extern u8 lbl_80228F28[];
extern const gf32 lbl_80278E2C;
extern const gf64 lbl_80278E78;
extern const gf32 lbl_80278E80;
extern const gf32 lbl_80278E84;
extern const gf32 lbl_80278E88;
extern const gf32 lbl_80278E8C;
extern const gf32 lbl_80278E90;
extern const gf32 lbl_80278E94;
extern const gf32 lbl_80278E98;
extern const gf32 lbl_80278E9C;
extern const gf32 lbl_80278EA0;
extern const gf64 lbl_80278EA8;
extern const gf64 lbl_80278EB0;
extern const gf32 lbl_80278EB8;
extern const gf32 lbl_80278EBC;
extern const gf32 lbl_80278EC0;
extern const gf32 lbl_80278EC4;
extern const gf64 lbl_80278EC8;
void sound_queue_add();
void fn_800620C8();
void fn_80062440();
void fn_80062478();
void fn_800624B0();
void fn_800627C8();
void fn_80062928();
void fn_800629E4();
void fn_80062E50();
void fn_800631A0();

asm void fn_800620C8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r31, r5
    mr r27, r4
    mr r26, r3
    li r29, 0x0
    lwz r0, 0x0(r4)
    lha r5, 0xc(r4)
    rlwinm. r0, r0, 0, 27, 27
    mr r28, r5
    bne lbl_80062100
    lwz r30, 0x18(r26)
lbl_80062100:
    cmplwi r0, 0x0
    beq lbl_8006210C
    lwz r30, 0x20(r26)
lbl_8006210C:
    lha r4, 0xa(r27)
    extsh. r0, r4
    bge lbl_80062124
    lha r28, 0x10(r27)
    li r29, 0x2
    b lbl_80062144
lbl_80062124:
    lha r3, 0x8(r27)
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r0, r0, 1
    cmpw r4, r0
    ble lbl_80062144
    li r29, 0x1
    lha r28, 0xe(r27)
lbl_80062144:
    extsh. r0, r5
    blt lbl_800621E8
    mulli r3, r5, 0xb4
    lwz r0, 0x3c(r30)
    lfs f0, lbl_80278E2C(r2)
    li r4, 0x10
    addi r3, r3, 0x4
    add r3, r0, r3
    stfs f0, 0x0(r3)
    stfs f0, 0x4(r3)
    stfs f0, 0x8(r3)
    lha r0, 0xc(r27)
    lwz r5, 0x3c(r30)
    mulli r3, r0, 0xb4
    lwzx r0, r5, r3
    ori r0, r0, 0x40
    stwx r0, r5, r3
    lha r0, 0xc(r27)
    lwz r5, 0x3c(r30)
    mulli r3, r0, 0xb4
    lwzx r0, r5, r3
    rlwinm r0, r0, 0, 31, 28
    stwx r0, r5, r3
    lha r0, 0xc(r27)
    lwz r6, 0x3c(r30)
    mulli r5, r0, 0xb4
    add r3, r6, r5
    lwzx r0, r6, r5
    lwz r3, 0xa8(r3)
    rlwinm r0, r0, 0, 16, 13
    stwx r0, r6, r5
    bl HSD_JObjSetFlagsAll
    lha r0, 0xc(r27)
    cmpw r28, r0
    beq lbl_800621E8
    mulli r0, r0, 0xb4
    lwz r3, 0x3c(r30)
    add r3, r3, r0
    lwz r3, 0xa8(r3)
    addi r0, r3, 0x44
    stw r0, 0x4(r31)
lbl_800621E8:
    lha r3, 0xe(r27)
    extsh. r0, r3
    blt lbl_80062290
    mulli r3, r3, 0xb4
    lwz r0, 0x3c(r30)
    lfs f0, lbl_80278E2C(r2)
    li r4, 0x10
    addi r3, r3, 0x4
    add r3, r0, r3
    stfs f0, 0x0(r3)
    stfs f0, 0x4(r3)
    stfs f0, 0x8(r3)
    lha r0, 0xe(r27)
    lwz r5, 0x3c(r30)
    mulli r3, r0, 0xb4
    lwzx r0, r5, r3
    ori r0, r0, 0x40
    stwx r0, r5, r3
    lha r0, 0xe(r27)
    lwz r5, 0x3c(r30)
    mulli r3, r0, 0xb4
    lwzx r0, r5, r3
    rlwinm r0, r0, 0, 31, 28
    stwx r0, r5, r3
    lha r0, 0xe(r27)
    lwz r6, 0x3c(r30)
    mulli r5, r0, 0xb4
    add r3, r6, r5
    lwzx r0, r6, r5
    lwz r3, 0xa8(r3)
    rlwinm r0, r0, 0, 16, 13
    stwx r0, r6, r5
    bl HSD_JObjSetFlagsAll
    lha r0, 0xe(r27)
    cmpw r28, r0
    beq lbl_80062290
    mulli r0, r0, 0xb4
    lwz r3, 0x3c(r30)
    add r3, r3, r0
    lwz r3, 0xa8(r3)
    addi r0, r3, 0x44
    stw r0, 0x4(r31)
lbl_80062290:
    lha r3, 0x10(r27)
    extsh. r0, r3
    blt lbl_800622C0
    mulli r5, r3, 0xb4
    lwz r6, 0x3c(r30)
    li r4, 0x10
    add r3, r6, r5
    lwzx r0, r6, r5
    lwz r3, 0xa8(r3)
    rlwinm r0, r0, 0, 16, 13
    stwx r0, r6, r5
    bl HSD_JObjSetFlagsAll
lbl_800622C0:
    lha r3, 0x1c(r27)
    extsh. r0, r3
    blt lbl_80062314
    mulli r0, r3, 0xb4
    lwz r3, 0x3c(r30)
    li r4, 0x10
    add r3, r3, r0
    lwz r31, 0xa8(r3)
    mr r3, r31
    bl HSD_JObjClearFlagsAll
    lwz r0, 0x0(r26)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80062300
    lwz r0, 0x0(r27)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80062308
lbl_80062300:
    cmpwi r29, 0x2
    bne lbl_80062314
lbl_80062308:
    mr r3, r31
    li r4, 0x10
    bl HSD_JObjSetFlagsAll
lbl_80062314:
    lha r3, 0x1e(r27)
    extsh. r0, r3
    blt lbl_80062350
    mulli r0, r3, 0xb4
    lwz r3, 0x3c(r30)
    li r4, 0x10
    add r3, r3, r0
    lwz r31, 0xa8(r3)
    mr r3, r31
    bl HSD_JObjClearFlagsAll
    cmpwi r29, 0x2
    bge lbl_80062350
    mr r3, r31
    li r4, 0x10
    bl HSD_JObjSetFlagsAll
lbl_80062350:
    cmpwi r28, 0x0
    blt lbl_8006242C
    mulli r31, r28, 0xb4
    lwz r5, 0x3c(r30)
    li r4, 0x10
    add r3, r5, r31
    lwzx r0, r5, r31
    lwz r3, 0xa8(r3)
    rlwinm r0, r0, 0, 16, 13
    stwx r0, r5, r31
    bl HSD_JObjClearFlagsAll
    lwz r0, 0x3c(r30)
    addi r3, r31, 0x4
    lfs f0, lbl_80278E2C(r2)
    cmpwi r29, 0x2
    add r3, r0, r3
    stfs f0, 0x0(r3)
    stfs f0, 0x4(r3)
    stfs f0, 0x8(r3)
    beq lbl_800623C4
    lfs f1, 0x2c(r27)
    fcmpo cr0, f1, f0
    bge lbl_800623C4
    lfd f0, lbl_80278E78(r2)
    lwz r0, 0x3c(r30)
    fmul f0, f0, f1
    add r3, r0, r31
    frsp f0, f0
    stfs f0, 0xc(r3)
lbl_800623C4:
    lwz r3, 0x3c(r30)
    lwzx r0, r3, r31
    ori r0, r0, 0x40
    stwx r0, r3, r31
    lwz r3, 0x3c(r30)
    lwzx r0, r3, r31
    rlwinm r0, r0, 0, 31, 28
    stwx r0, r3, r31
    lwz r4, 0x0(r27)
    rlwinm. r0, r4, 0, 23, 23
    bne lbl_8006242C
    lwz r3, 0x0(r26)
    rlwinm. r0, r3, 0, 24, 24
    bne lbl_8006242C
    rlwinm. r0, r3, 0, 25, 25
    li r7, 0x0
    beq lbl_8006240C
    ori r7, r7, 0x1
lbl_8006240C:
    rlwinm. r0, r4, 0, 24, 24
    beq lbl_80062418
    ori r7, r7, 0x10
lbl_80062418:
    lwz r4, 0x1c(r26)
    mr r3, r30
    mr r5, r28
    li r6, 0x38e3
    bl fn_80060DB0
lbl_8006242C:
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80062440() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r4, r4, lbl_8022342C@l
    li r0, 0x6
    stw r3, 0x64(r4)
    li r3, 0x200
    stw r0, 0x60(r4)
    bl TskSendMsg
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80062478() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r4, r4, lbl_8022342C@l
    li r0, 0x7
    stw r3, 0x64(r4)
    li r3, 0x200
    stw r0, 0x60(r4)
    bl TskSendMsg
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800624B0() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r27, r3
    mr r28, r4
    lwz r0, 0x44(r3)
    cmplwi r0, 0x0
    beq lbl_800627B4
    lwz r0, 0x0(r27)
    cmpwi r28, 0x5
    clrrwi r0, r0, 2
    stw r0, 0x0(r27)
    beq lbl_80062534
    bge lbl_80062504
    cmpwi r28, 0x0
    beq lbl_80062514
    blt lbl_80062594
    cmpwi r28, 0x4
    bge lbl_80062524
    b lbl_80062594
lbl_80062504:
    cmpwi r28, 0x7
    beq lbl_80062588
    bge lbl_80062594
    b lbl_80062544
lbl_80062514:
    lwz r0, 0x0(r27)
    ori r0, r0, 0x3
    stw r0, 0x0(r27)
    b lbl_80062594
lbl_80062524:
    lwz r0, 0x0(r27)
    ori r0, r0, 0x43
    stw r0, 0x0(r27)
    b lbl_80062594
lbl_80062534:
    lwz r0, 0x0(r27)
    ori r0, r0, 0x83
    stw r0, 0x0(r27)
    b lbl_80062594
lbl_80062544:
    lwz r3, 0x48(r27)
    li r4, 0x0
    bl fn_80067C50
    li r5, 0x0
    li r4, 0x0
    b lbl_80062574
lbl_8006255C:
    lwz r3, 0x3c(r3)
    addi r5, r5, 0x1
    lwzx r0, r3, r4
    ori r0, r0, 0x3
    stwx r0, r3, r4
    addi r4, r4, 0x40
lbl_80062574:
    lwz r3, 0x48(r27)
    lwz r0, 0x34(r3)
    cmpw r5, r0
    blt lbl_8006255C
    b lbl_80062594
lbl_80062588:
    lwz r0, 0x0(r27)
    ori r0, r0, 0x1000
    stw r0, 0x0(r27)
lbl_80062594:
    lis r3, lbl_802261D8@ha
    addi r4, r3, lbl_802261D8@l
    lwz r0, 0x14(r4)
    cmplwi r0, 0x12
    bgt lbl_8006262C
    lis r3, jumptable_8020A268@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020A268@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r0, 0x8(r4)
    andi. r0, r0, 0x90
    beq lbl_8006262C
    li r0, 0x1000
    li r28, 0x1
    stw r0, 0x0(r27)
    b lbl_8006262C
    li r0, 0x1000
    li r28, 0x1
    stw r0, 0x0(r27)
    b lbl_8006262C
    li r0, 0x1000
    li r28, 0x1
    stw r0, 0x0(r27)
    b lbl_8006262C
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 11, 11
    beq lbl_80062620
    li r0, 0x3
    stw r0, 0x0(r27)
    b lbl_80062628
lbl_80062620:
    li r0, 0x2000
    stw r0, 0x0(r27)
lbl_80062628:
    li r28, 0x1
lbl_8006262C:
    li r30, 0x0
    mr r31, r30
    b lbl_800627A8
lbl_80062638:
    lwz r0, 0x44(r27)
    cmplwi r28, 0x7
    add r29, r0, r31
    bgt lbl_800626D4
    lis r3, jumptable_8020A248@ha
    slwi r0, r28, 2
    addi r3, r3, jumptable_8020A248@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r0, 0x0
    sth r0, 0xa(r29)
    b lbl_800626D4
    li r0, 0x0
    sth r0, 0xa(r29)
    b lbl_800626D4
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_800626D4
    lha r3, 0x8(r29)
    subi r0, r3, 0x1
    sth r0, 0xa(r29)
    b lbl_800626D4
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_800626D4
    li r3, -0x1
    li r0, 0x0
    sth r3, 0xa(r29)
    sth r0, 0x20(r29)
    b lbl_800626D4
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_800626D4
    li r0, -0x1
    sth r0, 0xa(r29)
    b lbl_800626D4
    li r0, 0x0
    sth r0, 0xa(r29)
lbl_800626D4:
    lwz r3, 0x0(r29)
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_8006274C
    rlwinm. r0, r3, 0, 26, 26
    lwz r26, 0x18(r27)
    beq lbl_8006274C
    lha r4, 0xc(r29)
    extsh. r0, r4
    blt lbl_8006270C
    mr r3, r26
    bl fn_800706F0
    lwz r3, 0x1c(r27)
    lha r4, 0xc(r29)
    bl fn_800706F0
lbl_8006270C:
    lha r4, 0xe(r29)
    extsh. r0, r4
    blt lbl_8006272C
    mr r3, r26
    bl fn_800706F0
    lwz r3, 0x1c(r27)
    lha r4, 0xe(r29)
    bl fn_800706F0
lbl_8006272C:
    lha r4, 0x10(r29)
    extsh. r0, r4
    blt lbl_8006274C
    mr r3, r26
    bl fn_800706F0
    lwz r3, 0x1c(r27)
    lha r4, 0x10(r29)
    bl fn_800706F0
lbl_8006274C:
    lwz r3, 0x0(r29)
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_800627A0
    rlwinm. r0, r3, 0, 26, 26
    lwz r26, 0x20(r27)
    beq lbl_800627A0
    lha r4, 0xc(r29)
    extsh. r0, r4
    blt lbl_80062778
    mr r3, r26
    bl fn_800706F0
lbl_80062778:
    lha r4, 0xe(r29)
    extsh. r0, r4
    blt lbl_8006278C
    mr r3, r26
    bl fn_800706F0
lbl_8006278C:
    lha r4, 0x10(r29)
    extsh. r0, r4
    blt lbl_800627A0
    mr r3, r26
    bl fn_800706F0
lbl_800627A0:
    addi r31, r31, 0x34
    addi r30, r30, 0x1
lbl_800627A8:
    lwz r0, 0x40(r27)
    cmpw r30, r0
    blt lbl_80062638
lbl_800627B4:
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800627C8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    lwz r3, 0x10(r3)
    cmplwi r3, 0x0
    beq lbl_800627F8
    bl fn_8006BFC4
lbl_800627F8:
    li r0, 0x0
    stw r0, 0x10(r31)
    lwz r3, 0x14(r31)
    cmplwi r3, 0x0
    beq lbl_80062810
    bl fn_8006BFC4
lbl_80062810:
    li r0, 0x0
    stw r0, 0x14(r31)
    lwz r3, 0x18(r31)
    cmplwi r3, 0x0
    beq lbl_80062828
    bl fn_8006BFC4
lbl_80062828:
    li r0, 0x0
    stw r0, 0x18(r31)
    lwz r3, 0x1c(r31)
    cmplwi r3, 0x0
    beq lbl_80062840
    bl fn_8006BFC4
lbl_80062840:
    li r0, 0x0
    stw r0, 0x1c(r31)
    lwz r3, 0x20(r31)
    cmplwi r3, 0x0
    beq lbl_80062858
    bl fn_8006BFC4
lbl_80062858:
    li r0, 0x0
    stw r0, 0x20(r31)
    lwz r3, 0x24(r31)
    cmplwi r3, 0x0
    beq lbl_80062870
    bl fn_8006BFC4
lbl_80062870:
    li r30, 0x0
    mr r29, r31
    stw r30, 0x24(r31)
    li r28, 0x0
lbl_80062880:
    lwz r3, 0x28(r29)
    bl fn_8006BFC4
    addi r28, r28, 0x1
    stw r30, 0x28(r29)
    cmpwi r28, 0x4
    addi r29, r29, 0x4
    blt lbl_80062880
    lwz r3, 0x48(r31)
    cmplwi r3, 0x0
    beq lbl_800628B8
    lis r4, lbl_80228F28@ha
    addi r4, r4, lbl_80228F28@l
    addi r4, r4, 0x18
    bl fn_80067D14
lbl_800628B8:
    li r0, 0x0
    stw r0, 0x48(r31)
    lwz r3, 0x4c(r31)
    cmplwi r3, 0x0
    beq lbl_800628DC
    lis r4, lbl_80228F28@ha
    addi r4, r4, lbl_80228F28@l
    addi r4, r4, 0x18
    bl fn_80067D14
lbl_800628DC:
    li r0, 0x0
    stw r0, 0x4c(r31)
    lwz r3, 0x50(r31)
    cmplwi r3, 0x0
    beq lbl_80062900
    lis r4, lbl_80228F28@ha
    addi r4, r4, lbl_80228F28@l
    addi r4, r4, 0x18
    bl fn_80067D14
lbl_80062900:
    li r0, 0x0
    stw r0, 0x50(r31)
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80062928() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r5, 0x0
    li r4, 0x2
    stw r0, 0x14(r1)
    li r0, -0x1
    lfs f0, lbl_80278E2C(r2)
    stw r31, 0xc(r1)
    mr r31, r3
    stw r5, 0x0(r3)
    stw r5, 0x4(r3)
    addi r3, r31, 0x7c
    stw r5, 0x8(r31)
    stw r5, 0x10(r31)
    stw r5, 0x14(r31)
    stw r5, 0x18(r31)
    stw r5, 0x1c(r31)
    stw r5, 0x20(r31)
    stw r5, 0x24(r31)
    stw r5, 0x38(r31)
    stw r5, 0x3c(r31)
    stw r5, 0x40(r31)
    stw r5, 0x44(r31)
    stw r5, 0x48(r31)
    stw r5, 0x4c(r31)
    stw r5, 0x50(r31)
    stw r4, 0x54(r31)
    stw r5, 0x58(r31)
    stw r5, 0x5c(r31)
    stw r5, 0x60(r31)
    stw r5, 0x64(r31)
    stfs f0, 0x68(r31)
    stw r5, 0x6c(r31)
    stw r0, 0x70(r31)
    stw r0, 0x74(r31)
    stw r0, 0x78(r31)
    bl PSMTXIdentity
    li r0, 0x0
    stw r0, 0x28(r31)
    stw r0, 0x2c(r31)
    stw r0, 0x30(r31)
    stw r0, 0x34(r31)
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800629E4() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x44(r1)
    stmw r19, 0xc(r1)
    mr r19, r3
    beq lbl_80062A5C
    clrlwi. r0, r4, 31
    beq lbl_80062A18
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x0(r19)
    b lbl_80062E3C
lbl_80062A18:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_80062A54
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    lwz r0, 0x58(r4)
    cmpwi r0, 0x3e9
    bne lbl_80062A54
    li r4, 0x0
    bl fn_800631A0
    lwz r3, 0x1c(r19)
    bl fn_80065CA4
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x0(r19)
    b lbl_80062E3C
lbl_80062A54:
    li r3, 0x0
    b lbl_80062E3C
lbl_80062A5C:
    lwz r3, 0x0(r19)
    cmpwi r3, 0xf0
    beq lbl_80062E08
    bge lbl_80062A84
    cmpwi r3, 0x1
    beq lbl_80062AA0
    bge lbl_80062E38
    cmpwi r3, 0x0
    bge lbl_80062A90
    b lbl_80062E38
lbl_80062A84:
    cmpwi r3, 0xf2
    bge lbl_80062E38
    b lbl_80062E30
lbl_80062A90:
    addi r3, r3, 0x1
    li r0, 0x0
    stw r3, 0x0(r19)
    stw r0, 0x14(r19)
lbl_80062AA0:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_80062DFC
    lwz r3, 0x10(r19)
    subi r0, r3, 0x1
    stw r0, 0x10(r19)
    lwz r0, 0x10(r19)
    cmpwi r0, 0x0
    bgt lbl_80062AF8
    mr r3, r19
    li r4, 0x1
    bl fn_800631A0
    lwz r3, 0x1c(r19)
    bl fn_80065CA4
    lwz r4, 0x18(r19)
    li r0, 0xf0
    lwz r3, 0x0(r4)
    ori r3, r3, 0x100
    stw r3, 0x0(r4)
    stw r0, 0x0(r19)
    b lbl_80062E38
lbl_80062AF8:
    lwz r3, 0x18(r19)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80062B28
    lis r3, lbl_8022342C@ha
    lfs f0, lbl_80278E80(r2)
    addi r4, r3, lbl_8022342C@l
    li r0, 0x9
    stw r0, 0x60(r4)
    li r3, 0x400
    stfs f0, 0x460(r4)
    bl TskSendMsg
lbl_80062B28:
    lis r4, lbl_80228F28@ha
    lis r3, lbl_8022342C@ha
    addi r31, r3, lbl_8022342C@l
    mr r29, r19
    addi r3, r4, lbl_80228F28@l
    mr r28, r19
    addi r27, r3, 0x18
    addi r26, r31, 0xae4
    addi r25, r31, 0xae8
    li r24, 0x0
    li r22, 0x0
    li r23, 0x1
    li r30, 0xb4
    b lbl_80062DA8
lbl_80062B60:
    lwz r3, 0x1c(r19)
    lwz r0, 0x3c(r3)
    add r21, r0, r30
    lwz r20, 0xa8(r21)
    cmplwi r20, 0x0
    beq lbl_80062DA0
    mr r3, r20
    li r4, 0x10
    bl HSD_JObjClearFlags
    lwz r3, 0x18(r19)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80062D10
    lwz r0, 0x14(r19)
    cmpwi r0, 0x1e
    ble lbl_80062C80
    mr r4, r22
    mr r7, r27
    addi r3, r19, 0x24
    li r5, 0x4
    li r6, 0x0
    bl fn_8006B5AC
    cmplwi r3, 0x0
    beq lbl_80062C78
    cmpwi r22, 0x0
    bne lbl_80062BE0
    li r3, 0x300
    li r4, 0x303
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_80062BE0:
    lwz r3, 0x868(r29)
    addi r0, r3, 0x1
    stw r0, 0x868(r29)
    lwz r0, 0x868(r29)
    cmpwi r0, 0x3
    bge lbl_80062BFC
    li r24, 0x1
lbl_80062BFC:
    mr r3, r27
    bl fn_80067444
    lfs f2, 0x4(r21)
    lfs f0, 0xae0(r31)
    lfs f1, lbl_80278E84(r2)
    fadds f0, f2, f0
    stfs f0, 0x4(r21)
    lfs f2, 0x8(r21)
    lfs f0, 0x0(r26)
    fadds f0, f2, f0
    stfs f0, 0x8(r21)
    lfs f2, 0xc(r21)
    lfs f0, 0x0(r25)
    fadds f0, f2, f0
    stfs f0, 0xc(r21)
    lfs f0, 0xbec(r28)
    fneg f0, f0
    fmuls f0, f1, f0
    stfs f0, 0xbec(r28)
    lfs f0, 0x968(r29)
    fneg f0, f0
    stfs f0, 0x968(r29)
    lfs f0, 0x9e8(r29)
    fneg f0, f0
    stfs f0, 0x9e8(r29)
    lwz r0, 0x10(r19)
    cmpwi r0, 0x3c
    ble lbl_80062C84
    li r0, 0x3c
    stw r0, 0x10(r19)
    b lbl_80062C84
lbl_80062C78:
    li r24, 0x1
    b lbl_80062C84
lbl_80062C80:
    li r24, 0x1
lbl_80062C84:
    lwz r0, 0x868(r29)
    cmpwi r0, 0x0
    beq lbl_80062CA8
    lwz r0, 0x14(r19)
    clrlwi. r0, r0, 31
    beq lbl_80062CA8
    mr r3, r20
    li r4, 0x10
    bl HSD_JObjSetFlags
lbl_80062CA8:
    lfs f2, lbl_80278E88(r2)
    lfs f1, 0x968(r29)
    lfs f0, 0x34(r21)
    fmadds f0, f2, f1, f0
    stfs f0, 0x34(r21)
    lfs f1, 0x9e8(r29)
    lfs f0, 0x3c(r21)
    fmadds f0, f2, f1, f0
    stfs f0, 0x3c(r21)
    lfs f1, 0xbec(r28)
    lfs f0, 0x8e8(r29)
    fadds f0, f1, f0
    stfs f0, 0xbec(r28)
    lfs f1, 0x4(r21)
    lfs f0, 0xbe8(r28)
    fadds f0, f1, f0
    stfs f0, 0x4(r21)
    lfs f1, 0x8(r21)
    lfs f0, 0xbec(r28)
    fadds f0, f1, f0
    stfs f0, 0x8(r21)
    lfs f1, 0xc(r21)
    lfs f0, 0xbf0(r28)
    fadds f0, f1, f0
    stfs f0, 0xc(r21)
    b lbl_80062D88
lbl_80062D10:
    lfs f0, 0x968(r29)
    li r24, 0x1
    lfs f2, lbl_80278E8C(r2)
    lfs f3, lbl_80278E88(r2)
    fmuls f1, f0, f2
    lfs f0, 0x34(r21)
    fmadds f0, f3, f1, f0
    stfs f0, 0x34(r21)
    lfs f1, 0x9e8(r29)
    lfs f0, 0x3c(r21)
    fmuls f1, f1, f2
    fmadds f0, f3, f1, f0
    stfs f0, 0x3c(r21)
    lfs f0, 0x34(r21)
    fabs f0, f0
    frsp f0, f0
    fcmpo cr0, f0, f3
    ble lbl_80062D64
    lfs f0, 0x968(r29)
    fneg f0, f0
    stfs f0, 0x968(r29)
lbl_80062D64:
    lfs f1, 0x3c(r21)
    lfs f0, lbl_80278E88(r2)
    fabs f1, f1
    frsp f1, f1
    fcmpo cr0, f1, f0
    ble lbl_80062D88
    lfs f0, 0x9e8(r29)
    fneg f0, f0
    stfs f0, 0x9e8(r29)
lbl_80062D88:
    lwz r0, 0x0(r21)
    addi r29, r29, 0x4
    addi r28, r28, 0xc
    addi r22, r22, 0x1
    ori r0, r0, 0x1c0
    stw r0, 0x0(r21)
lbl_80062DA0:
    addi r30, r30, 0xb4
    addi r23, r23, 0x1
lbl_80062DA8:
    lwz r0, 0xc(r19)
    cmpw r23, r0
    blt lbl_80062B60
    cmpwi r24, 0x0
    bne lbl_80062DE0
    lwz r5, 0x18(r19)
    mr r3, r19
    li r4, 0x1
    lwz r0, 0x0(r5)
    ori r0, r0, 0x100
    stw r0, 0x0(r5)
    bl fn_800631A0
    li r0, 0xf0
    stw r0, 0x0(r19)
lbl_80062DE0:
    lwz r3, 0x18(r19)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80062DFC
    lwz r3, 0x14(r19)
    addi r0, r3, 0x1
    stw r0, 0x14(r19)
lbl_80062DFC:
    lwz r3, 0x1c(r19)
    bl fn_80065CA4
    b lbl_80062E38
lbl_80062E08:
    lis r3, lbl_8022342C@ha
    lfs f0, lbl_80278E90(r2)
    addi r4, r3, lbl_8022342C@l
    li r0, 0x9
    stw r0, 0x60(r4)
    li r3, 0x400
    stfs f0, 0x460(r4)
    bl TskSendMsg
    li r0, 0xf1
    stw r0, 0x0(r19)
lbl_80062E30:
    mr r3, r19
    bl TskFree
lbl_80062E38:
    li r3, 0x0
lbl_80062E3C:
    lmw r19, 0xc(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_80062E50() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    lis r6, fn_800629E4@ha
    stw r0, 0x54(r1)
    stmw r24, 0x30(r1)
    mr r28, r3
    addi r3, r6, fn_800629E4@l
    mr r26, r4
    mr r24, r5
    bl fn_80014934
    cmplwi r3, 0x0
    beq lbl_80062EA0
    lwz r5, 0x18(r3)
    li r0, 0x1e0
    lwz r4, 0x0(r5)
    rlwinm r4, r4, 0, 24, 22
    stw r4, 0x0(r5)
    stw r0, 0x10(r3)
    li r3, -0x1
    b lbl_8006318C
lbl_80062EA0:
    lis r4, fn_800629E4@ha
    li r3, 0x6
    addi r4, r4, fn_800629E4@l
    li r5, 0xd68
    bl TskSetPrevMalloc
    mr. r27, r3
    bne lbl_80062EC4
    li r3, 0x0
    b lbl_8006318C
lbl_80062EC4:
    li r5, 0x0
    lis r3, lbl_80228F28@ha
    stw r5, 0x0(r27)
    li r4, 0x1
    addi r3, r3, lbl_80228F28@l
    li r0, 0x1e0
    stw r4, 0x4(r27)
    addi r25, r3, 0x18
    mr r4, r25
    addi r3, r27, 0x24
    stw r5, 0x14(r27)
    stw r0, 0x10(r27)
    stw r28, 0x18(r27)
    stw r26, 0x1c(r27)
    lwz r0, 0x0(r26)
    ori r0, r0, 0x20
    stw r0, 0x0(r26)
    lwz r5, 0x1c(r27)
    lwz r0, 0x38(r5)
    stw r0, 0xc(r27)
    bl fn_80067AB8
    mr r4, r25
    addi r3, r27, 0x24
    bl fn_80067A88
    li r0, 0x2004
    li r5, 0x20
    stw r0, 0x54(r27)
    addi r0, r27, 0x64
    addi r3, r27, 0x24
    li r4, 0x2
    stw r5, 0x58(r27)
    stw r0, 0x60(r27)
    bl fn_80067C50
    mr r3, r27
    li r4, 0x0
    bl fn_800631A0
    lwz r3, 0x1c(r27)
    bl fn_80065CA4
    mr r30, r27
    mr r28, r27
    li r26, 0x1
    li r31, 0xb4
    li r29, 0x0
    b lbl_80063174
lbl_80062F74:
    lwz r3, 0x1c(r27)
    lwz r0, 0x3c(r3)
    add r25, r0, r31
    lwz r6, 0xa8(r25)
    cmplwi r6, 0x0
    beq lbl_8006316C
    lwz r5, 0x0(r25)
    li r4, 0x0
    li r3, 0x4
    addic. r0, r6, 0x44
    ori r0, r5, 0x4
    stw r0, 0x0(r25)
    stw r4, 0x868(r30)
    lwz r0, 0x60(r27)
    add r4, r0, r29
    stw r3, 0x0(r4)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x800
    stw r0, 0x0(r4)
    beq lbl_80062FCC
    addi r0, r6, 0x44
    stw r0, 0x4(r4)
lbl_80062FCC:
    lfs f4, lbl_80278E94(r2)
    addi r3, r1, 0x8
    lfs f0, lbl_80278E98(r2)
    stfs f4, 0x20(r4)
    stfs f4, 0x24(r4)
    stfs f4, 0x28(r4)
    stfs f0, 0x2c(r4)
    lfs f3, 0x50(r6)
    stfs f3, 0x8(r1)
    lfs f2, 0x60(r6)
    stfs f2, 0xc(r1)
    lfs f1, 0x70(r6)
    stfs f1, 0x10(r1)
    lfs f0, 0x0(r24)
    fsubs f0, f3, f0
    stfs f0, 0x8(r1)
    lfs f0, 0x4(r24)
    fsubs f0, f2, f0
    stfs f0, 0xc(r1)
    lfs f0, 0x8(r24)
    fsubs f0, f1, f0
    stfs f4, 0xc(r1)
    stfs f0, 0x10(r1)
    bl PSVECMag
    lfs f3, 0x8(r1)
    lfs f5, lbl_80278E9C(r2)
    lfs f2, 0x10(r1)
    fmuls f4, f3, f5
    lfs f0, 0xc(r1)
    fmuls f2, f2, f5
    fmuls f3, f0, f5
    lfd f0, lbl_80278EA8(r2)
    stfs f4, 0x8(r1)
    fcmpo cr0, f1, f0
    stfs f3, 0xc(r1)
    stfs f2, 0x10(r1)
    stfs f4, 0xbe8(r28)
    lfs f0, 0xc(r1)
    stfs f0, 0xbec(r28)
    lfs f0, 0x10(r1)
    stfs f0, 0xbf0(r28)
    ble lbl_80063078
    lfs f1, lbl_80278EA0(r2)
lbl_80063078:
    lfd f0, lbl_80278EB0(r2)
    lfs f2, lbl_80278EB8(r2)
    fmul f1, f0, f1
    lfs f0, lbl_80278E94(r2)
    frsp f1, f1
    stfs f1, 0xbec(r28)
    stfs f2, 0x8e8(r30)
    stfs f0, 0x4(r25)
    stfs f0, 0x8(r25)
    stfs f0, 0xc(r25)
    stfs f0, 0x34(r25)
    stfs f0, 0x38(r25)
    stfs f0, 0x3c(r25)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x1c(r1)
    lfd f3, lbl_80278EC8(r2)
    stw r0, 0x18(r1)
    lfs f2, lbl_80278EC0(r2)
    lfd f0, 0x18(r1)
    lfs f1, lbl_80278EC4(r2)
    fsubs f3, f0, f3
    lfs f0, lbl_80278EBC(r2)
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f0, f0, f1
    stfs f0, 0x968(r30)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f3, lbl_80278EC8(r2)
    stw r0, 0x20(r1)
    lfs f2, lbl_80278EC0(r2)
    lfd f0, 0x20(r1)
    lfs f1, lbl_80278EC4(r2)
    fsubs f3, f0, f3
    lfs f0, lbl_80278EBC(r2)
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f0, f0, f1
    stfs f0, 0x9e8(r30)
    bl HSD_Rand
    clrlwi. r0, r3, 31
    beq lbl_8006313C
    lfs f0, 0x968(r30)
    fneg f0, f0
    stfs f0, 0x968(r30)
lbl_8006313C:
    bl HSD_Rand
    clrlwi. r0, r3, 31
    beq lbl_80063154
    lfs f0, 0x9e8(r30)
    fneg f0, f0
    stfs f0, 0x9e8(r30)
lbl_80063154:
    lwz r0, 0x0(r25)
    addi r30, r30, 0x4
    addi r29, r29, 0x40
    addi r28, r28, 0xc
    ori r0, r0, 0x1c0
    stw r0, 0x0(r25)
lbl_8006316C:
    addi r31, r31, 0xb4
    addi r26, r26, 0x1
lbl_80063174:
    lwz r0, 0xc(r27)
    cmpw r26, r0
    blt lbl_80062F74
    lwz r3, 0x1c(r27)
    bl fn_80065CA4
    li r3, 0x0
lbl_8006318C:
    lmw r24, 0x30(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800631A0() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r27, r3
    mr r28, r4
    li r30, 0x1
    li r31, 0xb4
    b lbl_80063228
lbl_800631C4:
    lwz r3, 0x1c(r27)
    lwz r0, 0x3c(r3)
    add r29, r0, r31
    lwz r3, 0xa8(r29)
    cmplwi r3, 0x0
    beq lbl_80063220
    cmpwi r28, 0x0
    beq lbl_800631F0
    li r4, 0x10
    bl HSD_JObjSetFlags
    b lbl_800631F8
lbl_800631F0:
    li r4, 0x10
    bl HSD_JObjClearFlags
lbl_800631F8:
    lfs f0, lbl_80278E94(r2)
    stfs f0, 0x4(r29)
    stfs f0, 0x8(r29)
    stfs f0, 0xc(r29)
    stfs f0, 0x34(r29)
    stfs f0, 0x38(r29)
    stfs f0, 0x3c(r29)
    lwz r0, 0x0(r29)
    ori r0, r0, 0x1c0
    stw r0, 0x0(r29)
lbl_80063220:
    addi r31, r31, 0xb4
    addi r30, r30, 0x1
lbl_80063228:
    lwz r0, 0xc(r27)
    cmpw r30, r0
    blt lbl_800631C4
    lmw r27, 0xc(r1)
    li r3, 0x0
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

#else
EXTERN_C_BEGIN
extern u8 lbl_80228F28[0xC0];           /* gestor de 8 listas de nodos dinámicos (model1.c) */
void fn_8006BFC4(void* m);              /* model1.c: borrar un modelo y sus copias (NULL: nada) */
void fn_80067D14(u8* node, void* list); /* model1.c: devolver un nodo a su lista */
EXTERN_C_END

/* RKO (02/10/26 21:08) — T5.50: borrar los modelos del escenario (s = struct de escenario, la que inicializa
 * fn_80062928; grupo 0x23 de la VM).
 * RKO (02/10/26 21:24) — T5.50, revisión: es del mismo tipo que la de GameCfg+0x221C (matriz en +0x7C), pero no tiene
 * por qué ser esa: la del fallo (0x80373f40, al salir del combate 1) vive en la memoria del script, y en ese momento
 * GameCfg+0x221C vale 0x802c91c0.
 * +0x10…+0x24: seis modelos sueltos (los nulos se saltan); +0x28…+0x34: cuatro más, que se pasan a fn_8006BFC4
 * aunque sean nulos (ella ya lo comprueba); +0x48…+0x50: tres nodos dinámicos que vuelven a la lista de +0x18 de
 * lbl_80228F28. Cada campo se lee justo antes de su borrado y se pone a 0 después, como el asm. */
void fn_800627C8(void* stage) {
    gu32* s = (gu32*)stage;
    int i;
    u32 p;

    for (i = 0x10 / 4; i <= 0x24 / 4; i++) {
        p = s[i].v;
        if (p != 0) {
            fn_8006BFC4(DP(void, p));
        }
        s[i].v = 0;
    }
    for (i = 0x28 / 4; i < 0x38 / 4; i++) {
        fn_8006BFC4(DP(void, s[i].v));
        s[i].v = 0;
    }
    for (i = 0x48 / 4; i <= 0x50 / 4; i++) {
        p = s[i].v;
        if (p != 0) {
            fn_80067D14(DP(u8, p), lbl_80228F28 + 0x18);
        }
        s[i].v = 0;
    }
}

/* RKO (03/10/26 15:01) — T5.51: resto del grupo 0x23 de la VM, escrito desde el asm: fn_80062928 (inicializar la struct
 * de escenario) y fn_800624B0 (modo de visibilidad/animación de sus piezas). Struct de escenario: +0 flags, +0x10…+0x34
 * modelos (los borra fn_800627C8), +0x18/+0x1C/+0x20 modelos con huecos que se tocan por pieza, +0x40 nº de piezas,
 * +0x44 tabla de piezas (0x34 B), +0x48 nodo dinámico (tabla de 0x40 B en +0x3C y su número en +0x34), +0x54 = 2,
 * +0x68 float, +0x70…+0x78 = -1 y matriz en +0x7C. Pieza: +0 flags (0x8, 0x10 y 0x20, ver fn_800624B0), +8/+0xA s16,
 * +0xC/+0xE/+0x10 huecos de modelo (s16; < 0 = ninguno), +0x20 s16. */
extern u8 lbl_802261D8[];               /* GameCfg: +8 flags, +0x14 modo de juego, +0x221C struct de escenario */
extern const gf32 lbl_80278E2C;         /* 0.0f */
void fn_80067C50(u8* node, int mode);   /* model1.c */
void fn_800706F0(void* m, s32 slot);    /* modeldyn.c */
void PSMTXIdentity(f32* m);
void fn_80062928(void* stage, s32 unused);
void fn_800624B0(void* stage, s32 mode);

#define STG32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define STG16(p, o) (((gs16*)((u8*)(p) + (o)))->v)

/* RKO (03/10/26 15:01) — T5.51: struct de escenario a su estado inicial, en el orden de los stw del asm (+0xC no se toca;
 * +0x28…+0x34 se ponen a 0 después de la matriz identidad de +0x7C). El segundo argumento (lo pasa la VM) no se lee. */
void fn_80062928(void* stage, s32 unused) {
    u8* s = (u8*)stage;
    f32 f = lbl_80278E2C.v;

    (void)unused;
    STG32(s, 0x0) = 0;
    STG32(s, 0x4) = 0;
    STG32(s, 0x8) = 0;
    STG32(s, 0x10) = 0;
    STG32(s, 0x14) = 0;
    STG32(s, 0x18) = 0;
    STG32(s, 0x1C) = 0;
    STG32(s, 0x20) = 0;
    STG32(s, 0x24) = 0;
    STG32(s, 0x38) = 0;
    STG32(s, 0x3C) = 0;
    STG32(s, 0x40) = 0;
    STG32(s, 0x44) = 0;
    STG32(s, 0x48) = 0;
    STG32(s, 0x4C) = 0;
    STG32(s, 0x50) = 0;
    STG32(s, 0x54) = 2;
    STG32(s, 0x58) = 0;
    STG32(s, 0x5C) = 0;
    STG32(s, 0x60) = 0;
    STG32(s, 0x64) = 0;
    ((gf32*)(s + 0x68))->v = f;
    STG32(s, 0x6C) = 0;
    STG32(s, 0x70) = 0xFFFFFFFFu;
    STG32(s, 0x74) = 0xFFFFFFFFu;
    STG32(s, 0x78) = 0xFFFFFFFFu;
    PSMTXIdentity((f32*)(s + 0x7C));
    STG32(s, 0x28) = 0;
    STG32(s, 0x2C) = 0;
    STG32(s, 0x30) = 0;
    STG32(s, 0x34) = 0;
}

/* RKO (03/10/26 15:01) — T5.51: huecos +0xC/+0xE/+0x10 de la pieza e (los ≥ 0) a fn_800706F0 sobre el modelo m y, con
 * m2, también sobre el modelo +0x1C de s (releído en cada llamada, con el hueco releído de la pieza) */
static void stage_part_slots(u8* s, u8* e, u32 m, int m2) {
    static const u8 off[3] = {0xC, 0xE, 0x10};
    int k;

    for (k = 0; k < 3; k++) {
        s16 v = STG16(e, off[k]);

        if (v < 0) continue;
        fn_800706F0(DP(void, m), v);
        if (m2) fn_800706F0(DP(void, STG32(s, 0x1C)), STG16(e, off[k]));
    }
}

/* RKO (03/10/26 15:01) — T5.51: modo mode de las piezas del escenario (nada sin tabla de piezas en +0x44). Quita los bits
 * 0-1 de los flags y, según mode: 0 → |= 3, 4 → |= 0x43, 5 → |= 0x83, 7 → |= 0x1000, 6 → fn_80067C50(nodo +0x48, 0)
 * y |= 3 en la palabra 0 de cada entrada (0x40 B) de su tabla (+0x3C; cuenta en +0x34, releídas cada vuelta). Después,
 * según el modo de juego (GameCfg+0x14): 1, 6, 7 y 0x12 (este con GameCfg+8 & 0x90) → flags = 0x1000; 12 y 13 →
 * flags = 3 o 0x2000 según el bit 0x100000 de la struct de escenario de GameCfg+0x221C; en todos ellos mode pasa a 1.
 * Por pieza (tabla y número releídos cada vuelta): +0xA según mode (0, 1, 4, 5 y 7 → 0; sin el flag 8: 2 → +8 - 1,
 * 3 → -1 y +0x20 = 0, 6 → -1) y, con el flag 0x20, sus huecos a fn_800706F0 (sin 0x10: modelos +0x18 y +0x1C; con
 * 0x10: +0x20). */
void fn_800624B0(void* stage, s32 mode) {
    u8* s = (u8*)stage;
    s32 i;
    u32 off, f;

    if (STG32(s, 0x44) == 0) return;
    STG32(s, 0) &= ~3u;
    switch (mode) {
    case 0:
        STG32(s, 0) |= 3;
        break;
    case 4:
        STG32(s, 0) |= 0x43;
        break;
    case 5:
        STG32(s, 0) |= 0x83;
        break;
    case 6:
        fn_80067C50(DP(u8, STG32(s, 0x48)), 0);
        for (i = 0, off = 0;; i++, off += 0x40) {
            u8* node = DP(u8, STG32(s, 0x48));

            if (i >= (s32)STG32(node, 0x34)) break;
            STG32(DP(u8, STG32(node, 0x3C) + off), 0) |= 3;
        }
        break;
    case 7:
        STG32(s, 0) |= 0x1000;
        break;
    default:
        break;
    }
    switch (STG32(lbl_802261D8, 0x14)) {
    case 0x12:
        if (STG32(lbl_802261D8, 8) & 0x90) {
            STG32(s, 0) = 0x1000;
            mode = 1;
        }
        break;
    case 1:
    case 6:
    case 7:
        STG32(s, 0) = 0x1000;
        mode = 1;
        break;
    case 12:
    case 13:
        STG32(s, 0) = (STG32(DP(u8, STG32(lbl_802261D8, 0x221C)), 0) & 0x100000) ? 3 : 0x2000;
        mode = 1;
        break;
    default:
        break;
    }
    for (i = 0, off = 0; i < (s32)STG32(s, 0x40); i++, off += 0x34) {
        u8* e = DP(u8, STG32(s, 0x44) + off);

        switch ((u32)mode) {
        case 0:
        case 1:
        case 4:
        case 5:
        case 7:
            STG16(e, 0xA) = 0;
            break;
        case 2:
            if (!(STG32(e, 0) & 8)) STG16(e, 0xA) = (s16)(STG16(e, 8) - 1);
            break;
        case 3:
            if (!(STG32(e, 0) & 8)) {
                STG16(e, 0xA) = -1;
                STG16(e, 0x20) = 0;
            }
            break;
        case 6:
            if (!(STG32(e, 0) & 8)) STG16(e, 0xA) = -1;
            break;
        default:
            break;
        }
        f = STG32(e, 0);
        if (!(f & 0x10) && (f & 0x20)) stage_part_slots(s, e, STG32(s, 0x18), 1);
        f = STG32(e, 0);
        if ((f & 0x10) && (f & 0x20)) stage_part_slots(s, e, STG32(s, 0x20), 0);
    }
}

/* RKO (08/10/26 13:34) — T5.54: pieza animada del escenario (la llama fn_80061A10 por cada pieza de la tabla +0x44 en
 * cada frame) y tarea de «escenario que se rompe» (fn_80062E50; fn_80061A10 la crea con el contador +0x5C del
 * escenario ≥ 2000). Escritas desde el asm. Los modelos del escenario guardan sus huecos de 0xB4 B en +0x3C (+0 flags,
 * +4…+0xC posición, +0x34…+0x3C giro, +0xA8 JObj). */
#include "guest/ppcfp.h"
extern const gf64 lbl_80278E78;         /* 1.5 */
extern const gf32 lbl_80278E94;         /* 0.0f */
extern const gf32 lbl_80278E98;         /* 2.0f */
extern const gf32 lbl_80278E9C;         /* 0.01f */
extern const gf32 lbl_80278EA0;         /* 40.0f */
extern const gf64 lbl_80278EA8;         /* 40.0 */
extern const gf64 lbl_80278EB0;         /* 0.0125 */
extern const gf32 lbl_80278EB8;         /* -0.1f */
extern const gf32 lbl_80278EBC;         /* 0.1f */
extern const gf32 lbl_80278EC0;         /* 1.9f */
extern const gf32 lbl_80278EC4;         /* 65536.0f */
void HSD_JObjSetFlags(void* jobj, u32 flags);
void HSD_JObjClearFlags(void* jobj, u32 flags);
void HSD_JObjSetFlagsAll(void* jobj, u32 flags);
void HSD_JObjClearFlagsAll(void* jobj, u32 flags);
void fn_80060DB0(void* m, void* m2, s32 slot, s32 mask, u32 flags); /* code_8005d4c8.c */
void* fn_80014934(void* fn);            /* tsk.c: datos de la primera tarea con esa función */
void* TskSetPrevMalloc(int prio, void* fn, u32 size);
void fn_80067AB8(u8* node, void* list); /* model1.c: iniciar un nodo dinámico (lo engancha a la lista) */
void fn_80067A88(u8* node, void* list); /* model1.c: desengancharlo */
void fn_80065CA4(u8* m);                /* model_pos.c */
f32 PSVECMag(const void* v);
u32 HSD_Rand(void);
s32 fn_800629E4(void* task, u32 msg);   /* proceso de la tarea */
s32 fn_800631A0(void* task, s32 on);

#define STGF(p, o) (((gf32*)((u8*)(p) + (o)))->v)
/* hueco idx del modelo m (dirección de consola), con la tabla +0x3C releída en cada uso, como el asm */
#define STG_SLOT(m, idx) DP(u8, STG32(DP(u8, (m)), 0x3C) + (u32)(idx) * 0xB4)

/* RKO (08/10/26 13:34) — T5.54: huecos 1… (el 0 no) del modelo de la tarea (+0x1C; cuenta en +0xC, releídos en cada
 * vuelta): con JObj, flag 0x10 del JObj puesto (on) o quitado, posición y giro a 0 y flags del hueco |= 0x1C0.
 * RKO (08/10/26 14:50) — T5.54, revisión: el 0x10 es JOBJ_HIDDEN (jobj3.c): on != 0 OCULTA los trozos (fin de la
 * tarea) y on = 0 los muestra (al crearla, fn_80062E50). */
s32 fn_800631A0(void* task, s32 on) {
    u8* t = (u8*)task;
    s32 i;
    u32 off;

    for (i = 1, off = 0xB4; i < (s32)STG32(t, 0xC); i++, off += 0xB4) {
        u8* sl = DP(u8, STG32(DP(u8, STG32(t, 0x1C)), 0x3C) + off);
        u32 j = STG32(sl, 0xA8);
        f32 z;

        if (j == 0) continue;
        if (on != 0) {
            HSD_JObjSetFlags(DP(void, j), 0x10);
        } else {
            HSD_JObjClearFlags(DP(void, j), 0x10);
        }
        z = lbl_80278E94.v;
        STGF(sl, 0x4) = z;
        STGF(sl, 0x8) = z;
        STGF(sl, 0xC) = z;
        STGF(sl, 0x34) = z;
        STGF(sl, 0x38) = z;
        STGF(sl, 0x3C) = z;
        STG32(sl, 0) |= 0x1C0;
    }
    return 0;
}

/* RKO (08/10/26 13:34) — T5.54: preparar el hueco de la pieza que está en +off (+0xC o +0xE; idx = su valor, leído
 * antes por el llamador): posición a 0, flags |= 0x40 y &= ~6, quitar 0x30000, JObj y sus hijos con el flag 0x10 y,
 * si no es el hueco actual cur, su matriz (JObj+0x44) al nodo n (+4). La pieza y la tabla de huecos se releen en cada
 * paso, como el asm.
 * RKO (08/10/26 14:50) — T5.54, revisión: el 0x10 es JOBJ_HIDDEN (jobj3.c), así que el hueco queda OCULTO; el actual
 * se vuelve a mostrar al final de fn_800620C8 (ClearFlagsAll). Antes decía «encender», que era al revés. */
static void stage_part_on(u8* e, u32 m, u8* n, s32 cur, u32 off, s32 idx) {
    u8* sl = DP(u8, STG32(DP(u8, m), 0x3C) + ((u32)idx * 0xB4 + 4));
    f32 z = lbl_80278E2C.v;
    u32 f, j;

    STGF(sl, 0) = z;
    STGF(sl, 4) = z;
    STGF(sl, 8) = z;
    STG32(STG_SLOT(m, STG16(e, off)), 0) |= 0x40;
    STG32(STG_SLOT(m, STG16(e, off)), 0) &= ~6u;
    sl = STG_SLOT(m, STG16(e, off));
    f = STG32(sl, 0);
    j = STG32(sl, 0xA8);
    STG32(sl, 0) = f & ~0x30000u;
    HSD_JObjSetFlagsAll(DP(void, j), 0x10);
    idx = STG16(e, off);
    if (cur != idx) STG32(n, 4) = STG32(STG_SLOT(m, idx), 0xA8) + 0x44;
}

/* RKO (08/10/26 13:34) — T5.54: actualizar la pieza e (0x34 B) del escenario s con su nodo n (entrada de 0x40 B de la
 * tabla del nodo dinámico +0x4C). Modelo: +0x20 con el flag 0x10 de la pieza, si no +0x18. La pieza tiene tres huecos
 * (+0xC normal, +0xE pasada la mitad del contador, +0x10 con el contador +0xA < 0): el contador +0xA frente a la mitad
 * de +8 elige el actual cur y el estado st (0, 1 o 2). Se ocultan los huecos +0xC y +0xE (≥ 0; ver stage_part_on) y
 * el +0x10 (sin 0x30000); los extras +0x1C (se muestran y se ocultan con st 2, o con el 0x10 del escenario sin el de la
 * pieza) y +0x1E (se muestran y se ocultan con st < 2). Al hueco actual: sin 0x30000 y visible, posición a 0 y, sin
 * st 2 y con +0x2C < 0, su z = 1,5·(+0x2C); después lo pasa a fn_80060DB0 salvo con el flag 0x100 de la pieza o el 0x80
 * del escenario (máscara 1 con el 0x40 del escenario y 0x10 con el 0x80 de la pieza).
 * RKO (08/10/26 14:50) — T5.54, revisión: el nodo sale de (s+0x4C)+0x3C (fn_80061A10: lwz r4, 0x4c(r28); lwz r0,
 * 0x3c(r4)), no de +0x48; y el 0x10 de los JObj es JOBJ_HIDDEN, así que solo queda visible el hueco actual. */
void fn_800620C8(void* stage, void* part, void* node) {
    u8* s = (u8*)stage;
    u8* e = (u8*)part;
    u8* n = (u8*)node;
    s32 st = 0;
    s32 h0 = STG16(e, 0xC);
    s32 cur = h0;
    s32 a, idx;
    u32 m, j;

    m = (STG32(e, 0) & 0x10) ? STG32(s, 0x20) : STG32(s, 0x18);
    a = STG16(e, 0xA);
    if (a < 0) {
        cur = STG16(e, 0x10);
        st = 2;
    } else if (a > STG16(e, 8) / 2) {
        st = 1;
        cur = STG16(e, 0xE);
    }
    if (h0 >= 0) stage_part_on(e, m, n, cur, 0xC, h0);
    idx = STG16(e, 0xE);
    if (idx >= 0) stage_part_on(e, m, n, cur, 0xE, idx);
    idx = STG16(e, 0x10);
    if (idx >= 0) {
        u8* sl = STG_SLOT(m, idx);
        u32 f = STG32(sl, 0);

        j = STG32(sl, 0xA8);
        STG32(sl, 0) = f & ~0x30000u;
        HSD_JObjSetFlagsAll(DP(void, j), 0x10);
    }
    idx = STG16(e, 0x1C);
    if (idx >= 0) {
        j = STG32(STG_SLOT(m, idx), 0xA8);
        HSD_JObjClearFlagsAll(DP(void, j), 0x10);
        if (((STG32(s, 0) & 0x10) && !(STG32(e, 0) & 0x10)) || st == 2) HSD_JObjSetFlagsAll(DP(void, j), 0x10);
    }
    idx = STG16(e, 0x1E);
    if (idx >= 0) {
        j = STG32(STG_SLOT(m, idx), 0xA8);
        HSD_JObjClearFlagsAll(DP(void, j), 0x10);
        if (st < 2) HSD_JObjSetFlagsAll(DP(void, j), 0x10);
    }
    if (cur >= 0) {
        u32 o = (u32)cur * 0xB4;
        u8* sl = DP(u8, STG32(DP(u8, m), 0x3C) + o);
        u32 f = STG32(sl, 0), ef, sf;
        f32 z;

        j = STG32(sl, 0xA8);
        STG32(sl, 0) = f & ~0x30000u;
        HSD_JObjClearFlagsAll(DP(void, j), 0x10);
        sl = DP(u8, STG32(DP(u8, m), 0x3C) + (o + 4));
        z = lbl_80278E2C.v;
        STGF(sl, 0) = z;
        STGF(sl, 4) = z;
        STGF(sl, 8) = z;
        if (st != 2) {
            f32 k = STGF(e, 0x2C);

            /* fcmpo + bge: con NaN no entra */
            if (k < z) STGF(DP(u8, STG32(DP(u8, m), 0x3C) + o), 0xC) = PPC_FRSP(lbl_80278E78.v * (f64)k);
        }
        sl = DP(u8, STG32(DP(u8, m), 0x3C) + o);
        STG32(sl, 0) |= 0x40;
        sl = DP(u8, STG32(DP(u8, m), 0x3C) + o);
        STG32(sl, 0) &= ~6u;
        ef = STG32(e, 0);
        if (ef & 0x100) return;
        sf = STG32(s, 0);
        if (sf & 0x80) return;
        f = 0;
        if (sf & 0x40) f |= 1;
        if (ef & 0x80) f |= 0x10;
        fn_80060DB0(DP(void, m), DP(void, STG32(s, 0x1C)), cur, 0x38E3, f);
    }
}

/* RKO (08/10/26 13:50) — T5.54: proceso de la tarea de fn_80062E50, escrito desde el asm */
#include "game/tsk.h"
extern u8 lbl_8022342C[];               /* +0x58 escena siguiente, +0x60/+0x460 parámetros del mensaje 0x400,
                                         * +0xAE0…+0xAE8 vector que se suma a un trozo al rebotar */
extern u8 lbl_80222FB0[];               /* +0: pausa (s16) */
extern const gf32 lbl_80278E80;         /* 1.5f */
extern const gf32 lbl_80278E84;         /* 0.6f */
extern const gf32 lbl_80278E88;         /* π/180 */
extern const gf32 lbl_80278E8C;         /* 0.25f */
extern const gf32 lbl_80278E90;         /* 1.0f */
u32 fn_8006B5AC(void* node, s32 idx, u32 mask, u32 excl, void* out); /* model1.c: choque del nodo con la lista */
f32 fn_80067444(void* list);            /* model1.c */
s32 sound_queue_add(s32 id, s32 snd, s32 vol, s32 delay, s32 extra);

/* RKO (08/10/26 13:50) — T5.54: un frame de los trozos (fase 1 sin pausa y sin acabar el tiempo). Con el flag 0x10 del
 * escenario, mensaje 0x400 (9, 1,5) y cada trozo con JObj cae: giros +0x968/+0x9E8 (grados por frame), gravedad +0x8E8
 * a la velocidad y de +0xBE8 y velocidad a la posición; pasado el frame 0x1E del contador +0x14, si fn_8006B5AC da
 * choque: sonido en el primero, un rebote más (+0x868; con 3 o más ya no cuenta como vivo), fn_80067444, el vector de
 * GameCfg2+0xAE0 a la posición, velocidad y por -0,6, giros al revés y como mucho 0x3C frames más; con rebotes, el JObj
 * parpadea en los frames impares. Sin el flag, los trozos solo se balancean (¼ del giro, que cambia de sentido al
 * pasar de ±1°) y siguen vivos. Sin trozos vivos: flag 0x100 del escenario, huecos a su sitio y fase 0xF0. */
static void stage_break_frame(u8* t) {
    u8* g = lbl_8022342C;
    u8* list = lbl_80228F28 + 0x18;
    s32 i, k = 0, alive = 0;
    u32 off, k4 = 0, k12 = 0;

    if (STG32(DP(u8, STG32(t, 0x18)), 0) & 0x10) {
        STG32(g, 0x60) = 9;
        STGF(g, 0x460) = lbl_80278E80.v;
        TskSendMsg(0x400);
    }
    for (i = 1, off = 0xB4; i < (s32)STG32(t, 0xC); i++, off += 0xB4) {
        u8* sl = DP(u8, STG32(DP(u8, STG32(t, 0x1C)), 0x3C) + off);
        u32 j = STG32(sl, 0xA8);

        if (j == 0) continue;
        HSD_JObjClearFlags(DP(void, j), 0x10);
        if (STG32(DP(u8, STG32(t, 0x18)), 0) & 0x10) {
            if ((s32)STG32(t, 0x14) > 0x1E && fn_8006B5AC(t + 0x24, k, 4, 0, list) != 0) {
                if (k == 0) sound_queue_add(0x300, 0x303, 0x7F00, 0, 0);
                STG32(t, 0x868 + k4) += 1;
                if ((s32)STG32(t, 0x868 + k4) < 3) alive = 1;
                fn_80067444(list);
                STGF(sl, 0x4) = STGF(sl, 0x4) + STGF(g, 0xAE0);
                STGF(sl, 0x8) = STGF(sl, 0x8) + STGF(g, 0xAE4);
                STGF(sl, 0xC) = STGF(sl, 0xC) + STGF(g, 0xAE8);
                STGF(t, 0xBEC + k12) = PPC_FMULS(lbl_80278E84.v, -STGF(t, 0xBEC + k12));
                STGF(t, 0x968 + k4) = -STGF(t, 0x968 + k4);
                STGF(t, 0x9E8 + k4) = -STGF(t, 0x9E8 + k4);
                if ((s32)STG32(t, 0x10) > 0x3C) STG32(t, 0x10) = 0x3C;
            } else {
                alive = 1;
            }
            if (STG32(t, 0x868 + k4) != 0 && (STG32(t, 0x14) & 1)) HSD_JObjSetFlags(DP(void, j), 0x10);
            STGF(sl, 0x34) = PPC_FMADDS(lbl_80278E88.v, STGF(t, 0x968 + k4), STGF(sl, 0x34));
            STGF(sl, 0x3C) = PPC_FMADDS(lbl_80278E88.v, STGF(t, 0x9E8 + k4), STGF(sl, 0x3C));
            STGF(t, 0xBEC + k12) = STGF(t, 0xBEC + k12) + STGF(t, 0x8E8 + k4);
            STGF(sl, 0x4) = STGF(sl, 0x4) + STGF(t, 0xBE8 + k12);
            STGF(sl, 0x8) = STGF(sl, 0x8) + STGF(t, 0xBEC + k12);
            STGF(sl, 0xC) = STGF(sl, 0xC) + STGF(t, 0xBF0 + k12);
        } else {
            alive = 1;
            STGF(sl, 0x34) =
                PPC_FMADDS(lbl_80278E88.v, PPC_FMULS(STGF(t, 0x968 + k4), lbl_80278E8C.v), STGF(sl, 0x34));
            STGF(sl, 0x3C) =
                PPC_FMADDS(lbl_80278E88.v, PPC_FMULS(STGF(t, 0x9E8 + k4), lbl_80278E8C.v), STGF(sl, 0x3C));
            /* fabs + fcmpo + ble: con NaN no cambia de sentido */
            if (fabsf(STGF(sl, 0x34)) > lbl_80278E88.v) STGF(t, 0x968 + k4) = -STGF(t, 0x968 + k4);
            if (fabsf(STGF(sl, 0x3C)) > lbl_80278E88.v) STGF(t, 0x9E8 + k4) = -STGF(t, 0x9E8 + k4);
        }
        STG32(sl, 0) |= 0x1C0;
        k4 += 4;
        k12 += 0xC;
        k++;
    }
    if (alive == 0) {
        STG32(DP(u8, STG32(t, 0x18)), 0) |= 0x100;
        fn_800631A0(t, 1);
        STG32(t, 0) = 0xF0;
    }
    if (STG32(DP(u8, STG32(t, 0x18)), 0) & 0x10) STG32(t, 0x14) += 1;
}

/* RKO (08/10/26 13:50) — T5.54: proceso de la tarea (datos t, mensaje msg). Con mensaje: bit 0 → fase 0xF0 y 1; 0x800
 * con la escena siguiente 0x3E9 (GameCfg2+0x58) → huecos a su sitio, fn_80065CA4, fase 0xF0 y 1; si no, 0. Sin mensaje,
 * por fases (+0): 0 → 1 con el contador +0x14 a 0; 1 → sin pausa, un frame menos en +0x10 (al llegar a 0: huecos a su
 * sitio, fn_80065CA4, flag 0x100 del escenario y fase 0xF0) y stage_break_frame, y después fn_80065CA4; 0xF0 → mensaje
 * 0x400 (9, 1,0), fase 0xF1 y TskFree; 0xF1 → TskFree; las demás, nada. Sin mensaje devuelve 0. */
s32 fn_800629E4(void* task, u32 msg) {
    u8* t = (u8*)task;
    u8* g = lbl_8022342C;

    if (msg != 0) {
        if (msg & 1) {
            STG32(t, 0) = 0xF0;
            return 1;
        }
        if ((msg & 0x800) && (s32)STG32(g, 0x58) == 0x3E9) {
            fn_800631A0(t, 0);
            fn_80065CA4(DP(u8, STG32(t, 0x1C)));
            STG32(t, 0) = 0xF0;
            return 1;
        }
        return 0;
    }
    switch ((s32)STG32(t, 0)) {
    case 0:
        STG32(t, 0) = 1;
        STG32(t, 0x14) = 0;
        /* sigue */
    case 1:
        if (STG16(lbl_80222FB0, 0) == 0) {
            STG32(t, 0x10) -= 1;
            if ((s32)STG32(t, 0x10) <= 0) {
                fn_800631A0(t, 1);
                fn_80065CA4(DP(u8, STG32(t, 0x1C)));
                STG32(DP(u8, STG32(t, 0x18)), 0) |= 0x100;
                STG32(t, 0) = 0xF0;
                break;
            }
            stage_break_frame(t);
        }
        fn_80065CA4(DP(u8, STG32(t, 0x1C)));
        break;
    case 0xF0:
        STG32(g, 0x60) = 9;
        STGF(g, 0x460) = lbl_80278E90.v;
        TskSendMsg(0x400);
        STG32(t, 0) = 0xF1;
        /* sigue */
    case 0xF1:
        TskFree(t);
        break;
    default:
        break;
    }
    return 0;
}

/* RKO (08/10/26 13:34) — T5.54: crear la tarea de «escenario que se rompe» (fn_800629E4, 0xD68 B, prioridad 6) para el
 * escenario s y su modelo m, con el centro pos (vector de consola). Si ya existe: quita el 0x100 de su escenario, le
 * da 0x1E0 frames más y devuelve -1. Tarea: +0 fase, +4 = 1, +0xC nº de huecos del modelo (m+0x38), +0x10 frames,
 * +0x14 contador, +0x18 s, +0x1C m, +0x24 nodo dinámico (sin enganchar) con sus entradas de 0x40 B en +0x64 (+0x60);
 * por cada hueco k con JObj (desde el 1): +0x868 rebotes, +0x8E8 gravedad (-0,1), +0x968/+0x9E8 giros aleatorios
 * (±(0,1 + 1,9·r/65536)) y +0xBE8 velocidad (x, z: 1/100 de la distancia a pos; y: 0,0125·min(distancia, 40), con NaN
 * la distancia). Devuelve 0 (también sin memoria). El modelo llega como dirección de consola (u32), igual que lo declara
 * y lo pasa su llamador (fn_80061A10 en code_8005d4c8.c: CU32(s, 0x14)); con void* los 32 bits altos serían basura. */
s32 fn_80062E50(void* stage, u32 model, void* pos) {
    u8* t;
    const gf32* p = (const gf32*)pos;
    s32 i;
    u32 off, k4, k12, k40;

    t = (u8*)fn_80014934(GFNP(fn_800629E4));
    if (t != NULL) {
        STG32(DP(u8, STG32(t, 0x18)), 0) &= ~0x100u;
        STG32(t, 0x10) = 0x1E0;
        return -1;
    }
    t = (u8*)TskSetPrevMalloc(6, GFNP(fn_800629E4), 0xD68);
    if (t == NULL) return 0;
    STG32(t, 0x0) = 0;
    STG32(t, 0x4) = 1;
    STG32(t, 0x14) = 0;
    STG32(t, 0x10) = 0x1E0;
    STG32(t, 0x18) = GADDR(stage);
    STG32(t, 0x1C) = model;
    STG32(DP(u8, model), 0) |= 0x20;
    STG32(t, 0xC) = STG32(DP(u8, STG32(t, 0x1C)), 0x38);
    fn_80067AB8(t + 0x24, lbl_80228F28 + 0x18);
    fn_80067A88(t + 0x24, lbl_80228F28 + 0x18);
    STG32(t, 0x54) = 0x2004;
    STG32(t, 0x58) = 0x20;
    STG32(t, 0x60) = GADDR(t + 0x64);
    fn_80067C50(t + 0x24, 2);
    fn_800631A0(t, 0);
    fn_80065CA4(DP(u8, STG32(t, 0x1C)));
    k4 = 0;
    k12 = 0;
    k40 = 0;
    for (i = 1, off = 0xB4; i < (s32)STG32(t, 0xC); i++, off += 0xB4) {
        u8* sl = DP(u8, STG32(DP(u8, STG32(t, 0x1C)), 0x3C) + off);
        u32 j = STG32(sl, 0xA8);
        u8* jo;
        u8* en;
        gf32 v[3];
        f32 mag, x, y, z, k;

        if (j == 0) continue;
        STG32(sl, 0) |= 4;
        STG32(t, 0x868 + k4) = 0;
        en = DP(u8, STG32(t, 0x60) + k40);
        STG32(en, 0) = 4;
        STG32(en, 0) |= 0x800;
        if (j + 0x44 != 0) STG32(en, 4) = j + 0x44;
        k = lbl_80278E94.v;
        STGF(en, 0x20) = k;
        STGF(en, 0x24) = k;
        STGF(en, 0x28) = k;
        STGF(en, 0x2C) = lbl_80278E98.v;
        /* distancia horizontal a pos (el asm calcula también la de y, pero la pisa con 0 antes de PSVECMag) */
        jo = DP(u8, j);
        v[0].v = STGF(jo, 0x50) - p[0].v;
        v[1].v = k;
        v[2].v = STGF(jo, 0x70) - p[2].v;
        mag = PSVECMag((void*)v);
        x = PPC_FMULS(v[0].v, lbl_80278E9C.v);
        z = PPC_FMULS(v[2].v, lbl_80278E9C.v);
        y = PPC_FMULS(v[1].v, lbl_80278E9C.v);
        STGF(t, 0xBE8 + k12) = x;
        STGF(t, 0xBEC + k12) = y;
        STGF(t, 0xBF0 + k12) = z;
        /* fcmpo + ble: con NaN se queda la distancia */
        if ((f64)mag > lbl_80278EA8.v) mag = lbl_80278EA0.v;
        STGF(t, 0xBEC + k12) = PPC_FRSP(lbl_80278EB0.v * (f64)mag);
        STGF(t, 0x8E8 + k4) = lbl_80278EB8.v;
        k = lbl_80278E94.v;
        STGF(sl, 0x4) = k;
        STGF(sl, 0x8) = k;
        STGF(sl, 0xC) = k;
        STGF(sl, 0x34) = k;
        STGF(sl, 0x38) = k;
        STGF(sl, 0x3C) = k;
        STGF(t, 0x968 + k4) = lbl_80278EBC.v + PPC_FMULS(lbl_80278EC0.v, (f32)(s32)HSD_Rand()) / lbl_80278EC4.v;
        STGF(t, 0x9E8 + k4) = lbl_80278EBC.v + PPC_FMULS(lbl_80278EC0.v, (f32)(s32)HSD_Rand()) / lbl_80278EC4.v;
        /* fneg: solo cambia el signo */
        if (HSD_Rand() & 1) STGF(t, 0x968 + k4) = -STGF(t, 0x968 + k4);
        if (HSD_Rand() & 1) STGF(t, 0x9E8 + k4) = -STGF(t, 0x9E8 + k4);
        STG32(sl, 0) |= 0x1C0;
        k4 += 4;
        k40 += 0x40;
        k12 += 0xC;
    }
    fn_80065CA4(DP(u8, STG32(t, 0x1C)));
    return 0;
}

/* RKO (14/10/26 19:24) — T5.64 (diagnostico): fn_80062440 y fn_80062478, desde el asm: GameState +0x64 = x, +0x60 = 6
 * (fn_80062440) o 7 (fn_80062478) y mensaje 0x200 a las tareas (temblor/vibración del grupo 0x26/0x18 de seq12.c, con el
 * +0x858 del personaje). Los llamadores ponen r4 = -1, que no se lee; el r3 de TskSendMsg queda como retorno en el asm,
 * pero ningún llamador lo usa. fn_80062440 tenía 16 llamadas como stub en la ejecución larga */
void fn_80062440(s32 x, s32 y);
void fn_80062478(s32 x);

void fn_80062440(s32 x, s32 y) {
    (void)y;
    STG32(lbl_8022342C, 0x64) = (u32)x;
    STG32(lbl_8022342C, 0x60) = 6;
    TskSendMsg(0x200);
}

void fn_80062478(s32 x) {
    STG32(lbl_8022342C, 0x64) = (u32)x;
    STG32(lbl_8022342C, 0x60) = 7;
    TskSendMsg(0x200);
}
#endif
