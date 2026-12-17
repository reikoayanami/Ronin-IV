/* RKO (29/09/26 20:50) — T5.40: trozo sin nombre (0x80064098-0x80064424, G4NJDA; entre chr_misc.c y model_pos.c): dibujo de la escena por cámara (fn_80064120: callback GX de la cámara k) y utilidades de GObj de la escena. En el DOL, su asm original; en el port, C. */
/* RKO (30/09/26 22:44) — T5.45: el trozo va ahora de 0x80063D10 a 0x80065074 (antes 0x80064098-0x80064424): entran por delante fn_80063D10 … fn_80063F08 (get_distance_between_players entre ellas; el tramo anterior 0x80063284-0x80063D10, con ganchos C2 de SCON4, se queda fuera) y por detrás fn_80064424 … fn_80064F44 hasta model_pos.c (fn_80064BD8 y fn_80064C0C incluidas; sin parches de SCON4). */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_CObjEndCurrent();
void HSD_CObjGetCurrent();
void HSD_CObjGetFlags();
void HSD_CObjLoadDesc();
void HSD_CObjSetAspect();
void HSD_CObjSetCurrent();
void HSD_DObjClearFlags();
void HSD_DObjSetFlags();
void HSD_FogSet();
void HSD_ForeachAnim();
void HSD_JObjAddAnimAll();
void HSD_JObjClearFlagsAll();
void HSD_JObjDispAll();
void HSD_JObjGetDObj();
void HSD_JObjReqAnimAll();
void HSD_JObjSetFlagsAll();
void HSD_JObjWalkTree();
void HSD_LObjDeleteCurrentAll();
void HSD_SetZSortMode();
void HSD_SetupChannelAll();
void HSD_SetupPEMode();
void HSD_SetupTevStageAll();
void HSD_StateInitTev();
void HSD_StateInvalidate();
void HSD_StateSetNumTexGens();
void LoadObj();
void PSVECDistance();
void fn_80065074();
void fn_80066ECC();
void fn_8007C440();
void fn_800A1248();
void fn_800A16B0();
void fn_800A16EC();
void fn_800E5BC0();
void fn_801D7E68();
void fn_801D8E20();
void fn_801D8F38();
void fn_801D91A0();
void fn_801D91B4();
void fog_disable();
extern u8 lbl_8020A2B8[];
extern u8 lbl_802231A8[];
extern u8 lbl_802770B0[4];
extern u8 lbl_802770B4[4];
extern u8 lbl_802770B8[8];
extern const gf64 lbl_80278ED8;
extern const gf32 lbl_80278EE0;
extern const gf32 lbl_80278EE4;
extern const gf64 lbl_80278EE8;
void psSetBillboardCamera();
void fn_80063D10();
void get_distance_between_players();
void fn_80063DE4();
void fn_80063E0C();
void fn_80063EC0();
void fn_80063EE4();
void fn_80063F08();
void fn_80064098();
void fn_80064120();
void fn_800641A4();
void fn_80064210();
void fn_80064218();
void fn_8006428C();
void fn_800642FC();
void fn_800643A0();
void fn_80064424();
void fn_800644CC();
void fn_80064568();
void fn_80064BD8();
void fn_80064C08();
void fn_80064C0C();
void fn_80064E04();
void fn_80064F44();

asm void fn_80063D10() {
    nofralloc
    lfs f1, lbl_80278ED8(r2)
    blr
}

asm void get_distance_between_players() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    lwz r5, 0x110(r3)
    addi r3, r1, 0x20
    lfs f0, lbl_80278ED8(r2)
    lwz r5, 0x3c(r5)
    lwz r5, 0x4e0(r5)
    lfs f1, 0x50(r5)
    stfs f1, 0x20(r1)
    lfs f1, 0x60(r5)
    stfs f1, 0x24(r1)
    lfs f1, 0x70(r5)
    stfs f1, 0x28(r1)
    lwz r5, 0x110(r4)
    addi r4, r1, 0x14
    lwz r6, 0x3c(r5)
    lwz r5, 0x4e0(r6)
    lfs f1, 0x50(r5)
    stfs f1, 0x14(r1)
    lfs f1, 0x60(r5)
    stfs f1, 0x18(r1)
    lfs f1, 0x70(r5)
    stfs f1, 0x1c(r1)
    lwz r5, 0x2c4(r6)
    lfs f1, 0x50(r5)
    stfs f1, 0x8(r1)
    lfs f1, 0x60(r5)
    stfs f1, 0xc(r1)
    lfs f1, 0x70(r5)
    stfs f1, 0x10(r1)
    stfs f0, 0x24(r1)
    stfs f0, 0x18(r1)
    stfs f0, 0xc(r1)
    bl PSVECDistance
    fmr f31, f1
    addi r3, r1, 0x20
    addi r4, r1, 0x8
    bl PSVECDistance
    fcmpo cr0, f31, f1
    ble lbl_80063DC8
    b lbl_80063DCC
lbl_80063DC8:
    fmr f1, f31
lbl_80063DCC:
    psq_l f31, 0x38(r1), 0, 0
    lwz r0, 0x44(r1)
    lfd f31, 0x30(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_80063DE4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, 0x34(r3)
    bl HSD_JObjReqAnimAll
    lwz r0, 0x14(r1)
    li r3, 0x0
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80063E0C() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lfs f1, lbl_80278EE0(r2)
    lis r6, fn_80063EC0@ha
    stw r0, 0x34(r1)
    lfs f0, lbl_80278EE4(r2)
    stmw r27, 0x1c(r1)
    mr r27, r4
    mr r28, r5
    addi r31, r6, fn_80063EC0@l
    lis r30, 0x1
    stfs f1, 0x8(r1)
    stfs f0, 0xc(r1)
    lwz r29, 0x34(r3)
    b lbl_80063E6C
lbl_80063E48:
    mr r3, r29
    mr r6, r31
    subi r5, r30, 0x1
    addi r8, r1, 0x8
    li r4, 0x6
    li r7, 0x2
    crclr 6
    bl HSD_ForeachAnim
    lwz r29, 0x8(r29)
lbl_80063E6C:
    cmplwi r29, 0x0
    bne lbl_80063E48
    lfs f1, 0xc(r1)
    lfs f0, lbl_80278EE0(r2)
    fcmpo cr0, f1, f0
    bge lbl_80063E98
    stfs f0, 0x0(r27)
    li r3, -0x1
    lfs f0, lbl_80278EE4(r2)
    stfs f0, 0x0(r28)
    b lbl_80063EAC
lbl_80063E98:
    lfs f0, 0x8(r1)
    li r3, 0x0
    stfs f0, 0x0(r27)
    lfs f0, 0xc(r1)
    stfs f0, 0x0(r28)
lbl_80063EAC:
    lmw r27, 0x1c(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80063EC0() {
    nofralloc
    lfs f1, 0xc(r3)
    lfs f0, 0x4(r4)
    fcmpo cr0, f1, f0
    blelr
    lfs f0, 0x4(r3)
    stfs f0, 0x0(r4)
    lfs f0, 0xc(r3)
    stfs f0, 0x4(r4)
    blr
}

asm void fn_80063EE4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, 0x34(r3)
    bl HSD_JObjReqAnimAll
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80063F08() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    li r31, 0x0
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r8, 0x24(r3)
    lwz r7, 0x4(r8)
    cmplwi r7, 0x0
    beq lbl_80063FAC
    mr r3, r7
    li r5, 0x0
    b lbl_80063F48
lbl_80063F40:
    addi r3, r3, 0x4
    addi r5, r5, 0x1
lbl_80063F48:
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    bne lbl_80063F40
    cmpw r5, r4
    ble lbl_80064068
    lwz r3, 0xc(r8)
    li r31, 0x1
    cmplwi r3, 0x0
    beq lbl_80063F78
    slwi r0, r4, 2
    lwzx r6, r3, r0
    b lbl_80063F7C
lbl_80063F78:
    li r6, 0x0
lbl_80063F7C:
    lwz r3, 0x8(r8)
    cmplwi r3, 0x0
    beq lbl_80063F94
    slwi r0, r4, 2
    lwzx r5, r3, r0
    b lbl_80063F98
lbl_80063F94:
    li r5, 0x0
lbl_80063F98:
    slwi r0, r4, 2
    lwz r3, 0x34(r30)
    lwzx r4, r7, r0
    bl HSD_JObjAddAnimAll
    b lbl_80064068
lbl_80063FAC:
    lwz r5, 0x8(r8)
    cmplwi r5, 0x0
    beq lbl_80064018
    mr r3, r5
    li r6, 0x0
    b lbl_80063FCC
lbl_80063FC4:
    addi r3, r3, 0x4
    addi r6, r6, 0x1
lbl_80063FCC:
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    bne lbl_80063FC4
    cmpw r6, r4
    ble lbl_80064068
    lwz r3, 0xc(r8)
    li r31, 0x1
    cmplwi r3, 0x0
    beq lbl_80063FFC
    slwi r0, r4, 2
    lwzx r6, r3, r0
    b lbl_80064000
lbl_80063FFC:
    li r6, 0x0
lbl_80064000:
    slwi r0, r4, 2
    lwz r3, 0x34(r30)
    lwzx r5, r5, r0
    li r4, 0x0
    bl HSD_JObjAddAnimAll
    b lbl_80064068
lbl_80064018:
    lwz r5, 0xc(r8)
    cmplwi r5, 0x0
    beq lbl_80064068
    mr r3, r5
    li r6, 0x0
    b lbl_80064038
lbl_80064030:
    addi r3, r3, 0x4
    addi r6, r6, 0x1
lbl_80064038:
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    bne lbl_80064030
    cmpw r6, r4
    ble lbl_80064068
    slwi r0, r4, 2
    lwz r3, 0x34(r30)
    lwzx r6, r5, r0
    li r31, 0x1
    li r4, 0x0
    li r5, 0x0
    bl HSD_JObjAddAnimAll
lbl_80064068:
    cmpwi r31, 0x0
    beq lbl_8006407C
    lwz r3, 0x34(r30)
    lfs f1, lbl_80278EE0(r2)
    bl HSD_JObjReqAnimAll
lbl_8006407C:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80064098() {
    nofralloc
    lwz r5, 0x24(r3)
    lwz r4, 0x4(r5)
    cmplwi r4, 0x0
    beq lbl_800640C8
    li r3, 0x0
    b lbl_800640B8
lbl_800640B0:
    addi r4, r4, 0x4
    addi r3, r3, 0x1
lbl_800640B8:
    lwz r0, 0x0(r4)
    cmplwi r0, 0x0
    bne lbl_800640B0
    blr
lbl_800640C8:
    lwz r4, 0x8(r5)
    cmplwi r4, 0x0
    beq lbl_800640F4
    li r3, 0x0
    b lbl_800640E4
lbl_800640DC:
    addi r4, r4, 0x4
    addi r3, r3, 0x1
lbl_800640E4:
    lwz r0, 0x0(r4)
    cmplwi r0, 0x0
    bne lbl_800640DC
    blr
lbl_800640F4:
    lwz r4, 0xc(r5)
    cmplwi r4, 0x0
    beqlr
    li r3, 0x0
    b lbl_80064110
lbl_80064108:
    addi r4, r4, 0x4
    addi r3, r3, 0x1
lbl_80064110:
    lwz r0, 0x0(r4)
    cmplwi r0, 0x0
    bne lbl_80064108
    blr
}

asm void fn_80064120() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    li r3, -0x1
    bl HSD_StateInvalidate
    lwz r3, 0x28(r31)
    bl HSD_CObjSetCurrent
    cmpwi r3, 0x0
    beq lbl_80064190
    mr r3, r31
    li r4, 0x7
    bl fn_801D91B4
    lis r3, lbl_802231A8@ha
    addi r4, r3, lbl_802231A8@l
    lwz r3, 0x34(r4)
    lwz r4, 0x38(r4)
    bl HSD_SetZSortMode
    bl HSD_CObjEndCurrent
    mr r3, r31
    bl fn_800E5BC0
    mr r3, r31
    bl fn_8007C440
    li r3, 0x0
    bl HSD_LObjDeleteCurrentAll
    li r3, 0x0
    bl HSD_FogSet
lbl_80064190:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800641A4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    li r31, 0xff
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
lbl_800641C4:
    li r3, 0x0
    bl fn_801D8E20
    mr. r29, r3
    beq lbl_800641F0
    li r3, 0x0
    bl psSetBillboardCamera
    stb r31, 0x6(r29)
    mr r3, r29
    bl fn_801D7E68
    addi r30, r30, 0x1
    b lbl_800641C4
lbl_800641F0:
    lwz r0, 0x24(r1)
    mr r3, r30
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80064210() {
    nofralloc
    li r3, 0x0
    blr
}

asm void fn_80064218() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    ori r4, r4, 0x1
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    bl LoadObj
    cmplwi r3, 0x0
    bne lbl_80064240
    li r3, 0x0
    b lbl_80064278
lbl_80064240:
    lwz r3, 0x28(r3)
    lwz r3, 0x4(r3)
    cmplwi r3, 0x0
    bne lbl_80064258
    li r3, 0x0
    b lbl_80064278
lbl_80064258:
    lwz r3, 0x0(r3)
    bl HSD_CObjLoadDesc
    lfs f1, lbl_80278EE8(r2)
    mr r31, r3
    bl HSD_CObjSetAspect
    mr r3, r31
    bl psSetBillboardCamera
    mr r3, r31
lbl_80064278:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8006428C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    lwz r3, 0x20(r3)
    cmplwi r3, 0x0
    bne lbl_800642B0
    li r3, 0x0
    b lbl_800642E8
lbl_800642B0:
    lwz r3, 0x28(r3)
    lwz r3, 0x4(r3)
    cmplwi r3, 0x0
    bne lbl_800642C8
    li r3, 0x0
    b lbl_800642E8
lbl_800642C8:
    lwz r3, 0x0(r3)
    bl HSD_CObjLoadDesc
    lfs f1, lbl_80278EE8(r2)
    mr r31, r3
    bl HSD_CObjSetAspect
    mr r3, r31
    bl psSetBillboardCamera
    mr r3, r31
lbl_800642E8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800642FC() {
    nofralloc
    lwz r6, 0x28(r3)
    cmplwi r6, 0x0
    bne lbl_80064310
    li r4, -0x1
    b lbl_80064330
lbl_80064310:
    lha r6, 0x0(r6)
    extsh. r0, r6
    bgt lbl_80064324
    li r4, -0x1
    b lbl_80064330
lbl_80064324:
    cmpw r4, r6
    blt lbl_80064330
    li r4, -0x1
lbl_80064330:
    cmpwi r4, -0x1
    beqlr
    mulli r0, r4, 0xb4
    lwz r3, 0x3c(r3)
    add r3, r3, r0
    lwz r3, 0xb0(r3)
    b lbl_80064394
lbl_8006434C:
    cmpwi r5, 0x1
    beq lbl_80064374
    bge lbl_80064380
    cmpwi r5, 0x0
    bge lbl_80064364
    b lbl_80064380
lbl_80064364:
    lwz r0, 0x14(r3)
    ori r0, r0, 0x1
    stw r0, 0x14(r3)
    b lbl_80064380
lbl_80064374:
    lwz r0, 0x14(r3)
    clrrwi r0, r0, 1
    stw r0, 0x14(r3)
lbl_80064380:
    cmplwi r3, 0x0
    beq lbl_80064390
    lwz r3, 0x4(r3)
    b lbl_80064394
lbl_80064390:
    li r3, 0x0
lbl_80064394:
    cmplwi r3, 0x0
    bne lbl_8006434C
    blr
}

asm void fn_800643A0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r6, 0x28(r3)
    cmplwi r6, 0x0
    bne lbl_800643C0
    li r4, -0x1
    b lbl_800643E0
lbl_800643C0:
    lha r6, 0x0(r6)
    extsh. r0, r6
    bgt lbl_800643D4
    li r4, -0x1
    b lbl_800643E0
lbl_800643D4:
    cmpw r4, r6
    blt lbl_800643E0
    li r4, -0x1
lbl_800643E0:
    cmpwi r4, -0x1
    beq lbl_80064414
    mulli r0, r4, 0xb4
    lwz r6, 0x3c(r3)
    lis r4, fn_80064424@ha
    add r6, r6, r0
    addi r4, r4, fn_80064424@l
    lwz r0, 0xb0(r6)
    stw r5, lbl_802770B0(r13)
    li r5, 0x0
    stw r0, lbl_802770B4(r13)
    lwz r3, 0x34(r3)
    bl HSD_JObjWalkTree
lbl_80064414:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80064424() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    bl HSD_JObjGetDObj
    mr r31, r3
    b lbl_800644B0
lbl_80064440:
    lwz r0, lbl_802770B4(r13)
    cmplw r31, r0
    bne lbl_80064464
    cmplwi r31, 0x0
    beq lbl_8006445C
    lwz r31, 0x4(r31)
    b lbl_800644B0
lbl_8006445C:
    li r31, 0x0
    b lbl_800644B0
lbl_80064464:
    lwz r0, lbl_802770B0(r13)
    cmpwi r0, 0x1
    beq lbl_80064490
    bge lbl_8006449C
    cmpwi r0, 0x0
    bge lbl_80064480
    b lbl_8006449C
lbl_80064480:
    mr r3, r31
    li r4, 0x1
    bl HSD_DObjSetFlags
    b lbl_8006449C
lbl_80064490:
    mr r3, r31
    li r4, 0x1
    bl HSD_DObjClearFlags
lbl_8006449C:
    cmplwi r31, 0x0
    beq lbl_800644AC
    lwz r31, 0x4(r31)
    b lbl_800644B0
lbl_800644AC:
    li r31, 0x0
lbl_800644B0:
    cmplwi r31, 0x0
    bne lbl_80064440
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800644CC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r6, 0x28(r3)
    cmplwi r6, 0x0
    bne lbl_800644EC
    li r4, -0x1
    b lbl_8006450C
lbl_800644EC:
    lha r6, 0x0(r6)
    extsh. r0, r6
    bgt lbl_80064500
    li r4, -0x1
    b lbl_8006450C
lbl_80064500:
    cmpw r4, r6
    blt lbl_8006450C
    li r4, -0x1
lbl_8006450C:
    cmpwi r4, -0x1
    beq lbl_80064558
    mulli r0, r4, 0xb4
    lwz r3, 0x3c(r3)
    add r3, r3, r0
    lwz r3, 0xb0(r3)
    cmplwi r3, 0x0
    beq lbl_80064558
    cmpwi r5, 0x1
    beq lbl_80064550
    bge lbl_80064558
    cmpwi r5, 0x0
    bge lbl_80064544
    b lbl_80064558
lbl_80064544:
    li r4, 0x1
    bl HSD_DObjSetFlags
    b lbl_80064558
lbl_80064550:
    li r4, 0x1
    bl HSD_DObjClearFlags
lbl_80064558:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80064568() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    lis r5, 0x4
    stw r30, 0x18(r1)
    addi r0, r5, 0x800
    mr r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r6, 0x0(r31)
    and. r0, r6, r0
    beq lbl_80064B6C
    mr r3, r31
    li r4, 0x0
    li r5, 0x0
    bl fn_800642FC
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_80064864
    mr r3, r31
    li r4, 0x2
    li r5, 0x1
    bl fn_800642FC
    mr r3, r31
    li r4, 0x3
    li r5, 0x0
    bl fn_800642FC
    lwz r3, 0x4(r31)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_80064614
    rlwinm. r0, r3, 0, 18, 18
    beq lbl_80064604
    mr r3, r31
    li r4, 0xc
    li r5, 0x0
    bl fn_800644CC
    b lbl_80064614
lbl_80064604:
    mr r3, r31
    li r4, 0xc
    li r5, 0x1
    bl fn_800644CC
lbl_80064614:
    lwz r3, 0x4(r31)
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_8006464C
    rlwinm. r0, r3, 0, 17, 17
    beq lbl_8006463C
    mr r3, r31
    li r4, 0x10
    li r5, 0x0
    bl fn_800644CC
    b lbl_8006464C
lbl_8006463C:
    mr r3, r31
    li r4, 0x10
    li r5, 0x1
    bl fn_800644CC
lbl_8006464C:
    lwz r3, 0x4(r31)
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_80064684
    rlwinm. r0, r3, 0, 16, 16
    beq lbl_80064674
    mr r3, r31
    li r4, 0x16
    li r5, 0x0
    bl fn_800644CC
    b lbl_80064684
lbl_80064674:
    mr r3, r31
    li r4, 0x16
    li r5, 0x1
    bl fn_800644CC
lbl_80064684:
    lwz r3, 0x4(r31)
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_800646BC
    rlwinm. r0, r3, 0, 15, 15
    beq lbl_800646AC
    mr r3, r31
    li r4, 0x19
    li r5, 0x0
    bl fn_800644CC
    b lbl_800646BC
lbl_800646AC:
    mr r3, r31
    li r4, 0x19
    li r5, 0x1
    bl fn_800644CC
lbl_800646BC:
    lwz r3, 0x4(r31)
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_800646F4
    rlwinm. r0, r3, 0, 14, 14
    beq lbl_800646E4
    mr r3, r31
    li r4, 0x1b
    li r5, 0x0
    bl fn_800644CC
    b lbl_800646F4
lbl_800646E4:
    mr r3, r31
    li r4, 0x1b
    li r5, 0x1
    bl fn_800644CC
lbl_800646F4:
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_80064740
    mr r3, r31
    li r4, 0x1e
    li r5, 0x0
    bl fn_800644CC
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_80064730
    mr r3, r31
    li r4, 0x20
    li r5, 0x0
    bl fn_800644CC
    b lbl_80064740
lbl_80064730:
    mr r3, r31
    li r4, 0x20
    li r5, 0x1
    bl fn_800644CC
lbl_80064740:
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_8006478C
    mr r3, r31
    li r4, 0x28
    li r5, 0x0
    bl fn_800644CC
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 10, 10
    beq lbl_8006477C
    mr r3, r31
    li r4, 0x2a
    li r5, 0x0
    bl fn_800644CC
    b lbl_8006478C
lbl_8006477C:
    mr r3, r31
    li r4, 0x2a
    li r5, 0x1
    bl fn_800644CC
lbl_8006478C:
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_800647E8
    mr r3, r31
    li r4, 0x1e
    li r5, 0x0
    bl fn_800644CC
    mr r3, r31
    li r4, 0x1f
    li r5, 0x0
    bl fn_800644CC
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_800647D8
    mr r3, r31
    li r4, 0x20
    li r5, 0x0
    bl fn_800644CC
    b lbl_800647E8
lbl_800647D8:
    mr r3, r31
    li r4, 0x20
    li r5, 0x1
    bl fn_800644CC
lbl_800647E8:
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_80064844
    mr r3, r31
    li r4, 0x21
    li r5, 0x0
    bl fn_800644CC
    mr r3, r31
    li r4, 0x22
    li r5, 0x0
    bl fn_800644CC
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 9, 9
    beq lbl_80064834
    mr r3, r31
    li r4, 0x23
    li r5, 0x0
    bl fn_800644CC
    b lbl_80064844
lbl_80064834:
    mr r3, r31
    li r4, 0x23
    li r5, 0x1
    bl fn_800644CC
lbl_80064844:
    la r6, lbl_802770B8(r13)
    lwz r3, 0x34(r31)
    lbz r4, lbl_802770B8(r13)
    li r7, 0xff
    lbz r5, 0x1(r6)
    li r8, 0x0
    lbz r6, 0x2(r6)
    bl fn_80064F44
lbl_80064864:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_80064884
    lwz r4, 0x110(r31)
    mr r3, r31
    li r5, 0x1
    bl fn_800643A0
    b lbl_80064894
lbl_80064884:
    mr r3, r31
    li r4, 0x0
    li r5, 0x1
    bl fn_800642FC
lbl_80064894:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_800648C0
    mr r3, r31
    li r4, 0x2
    li r5, 0x0
    bl fn_800642FC
    mr r3, r31
    li r4, 0x3
    li r5, 0x1
    bl fn_800642FC
lbl_800648C0:
    lwz r3, 0x4(r31)
    clrlwi. r0, r3, 31
    beq lbl_800648E4
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_800648E4
    mr r3, r31
    li r4, 0xa
    li r5, 0x0
    bl fn_800644CC
lbl_800648E4:
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8006491C
    mr r3, r31
    li r4, 0xc
    li r5, 0x0
    bl fn_800644CC
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_8006491C
    mr r3, r31
    li r4, 0xa
    li r5, 0x0
    bl fn_800644CC
lbl_8006491C:
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80064954
    mr r3, r31
    li r4, 0x10
    li r5, 0x0
    bl fn_800644CC
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 17, 17
    beq lbl_80064954
    mr r3, r31
    li r4, 0xf
    li r5, 0x0
    bl fn_800644CC
lbl_80064954:
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_8006498C
    mr r3, r31
    li r4, 0x16
    li r5, 0x0
    bl fn_800644CC
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_8006498C
    mr r3, r31
    li r4, 0x14
    li r5, 0x0
    bl fn_800644CC
lbl_8006498C:
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_800649C4
    mr r3, r31
    li r4, 0x19
    li r5, 0x0
    bl fn_800644CC
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_800649C4
    mr r3, r31
    li r4, 0x18
    li r5, 0x0
    bl fn_800644CC
lbl_800649C4:
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_800649FC
    mr r3, r31
    li r4, 0x1b
    li r5, 0x0
    bl fn_800644CC
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_800649FC
    mr r3, r31
    li r4, 0x1a
    li r5, 0x0
    bl fn_800644CC
lbl_800649FC:
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_80064A48
    mr r3, r31
    li r4, 0x20
    li r5, 0x0
    bl fn_800644CC
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_80064A38
    mr r3, r31
    li r4, 0x1e
    li r5, 0x0
    bl fn_800644CC
    b lbl_80064A48
lbl_80064A38:
    mr r3, r31
    li r4, 0x1e
    li r5, 0x1
    bl fn_800644CC
lbl_80064A48:
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_80064A94
    mr r3, r31
    li r4, 0x2a
    li r5, 0x0
    bl fn_800644CC
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 10, 10
    beq lbl_80064A84
    mr r3, r31
    li r4, 0x28
    li r5, 0x0
    bl fn_800644CC
    b lbl_80064A94
lbl_80064A84:
    mr r3, r31
    li r4, 0x28
    li r5, 0x1
    bl fn_800644CC
lbl_80064A94:
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_80064B00
    mr r3, r31
    li r4, 0x20
    li r5, 0x0
    bl fn_800644CC
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_80064AE0
    mr r3, r31
    li r4, 0x1e
    li r5, 0x0
    bl fn_800644CC
    mr r3, r31
    li r4, 0x1f
    li r5, 0x0
    bl fn_800644CC
    b lbl_80064B00
lbl_80064AE0:
    mr r3, r31
    li r4, 0x1e
    li r5, 0x1
    bl fn_800644CC
    mr r3, r31
    li r4, 0x1f
    li r5, 0x1
    bl fn_800644CC
lbl_80064B00:
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_80064B6C
    mr r3, r31
    li r4, 0x23
    li r5, 0x0
    bl fn_800644CC
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 9, 9
    beq lbl_80064B4C
    mr r3, r31
    li r4, 0x21
    li r5, 0x0
    bl fn_800644CC
    mr r3, r31
    li r4, 0x22
    li r5, 0x0
    bl fn_800644CC
    b lbl_80064B6C
lbl_80064B4C:
    mr r3, r31
    li r4, 0x21
    li r5, 0x1
    bl fn_800644CC
    mr r3, r31
    li r4, 0x22
    li r5, 0x1
    bl fn_800644CC
lbl_80064B6C:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80064BA0
    cmplwi r30, 0x2
    bne lbl_80064BBC
    mr r3, r29
    li r4, 0x80
    li r5, 0x80
    li r6, 0x80
    li r7, 0x80
    li r8, 0x120
    bl fn_80065074
    b lbl_80064BBC
lbl_80064BA0:
    mr r3, r30
    bl fn_801D91A0
    mr r5, r3
    lwz r3, 0x34(r31)
    li r4, 0x0
    li r6, 0x0
    bl HSD_JObjDispAll
lbl_80064BBC:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80064BD8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, fn_80064C08@ha
    mr r6, r4
    stw r0, 0x14(r1)
    addi r5, r5, fn_80064C08@l
    li r4, 0x1
    bl fn_801D8F38
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80064C08() {
    nofralloc
    blr
}

asm void fn_80064C0C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r28, r3
    mr r29, r4
    lwz r31, 0x2c(r3)
    cmplwi r31, 0x0
    lwz r30, 0x128(r31)
    beq lbl_80064C80
    lwz r3, 0x0(r31)
    clrlwi. r0, r3, 30
    bne lbl_80064DF0
    rlwinm. r0, r3, 0, 24, 24
    beq lbl_80064C50
    bl fog_disable
    b lbl_80064C54
lbl_80064C50:
    bl fn_80066ECC
lbl_80064C54:
    lis r3, lbl_802231A8@ha
    addi r3, r3, lbl_802231A8@l
    lwz r3, 0x34(r3)
    cmpwi r3, 0x0
    bne lbl_80064C78
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_80064C78
    li r3, 0x1
lbl_80064C78:
    li r4, 0x0
    bl HSD_SetZSortMode
lbl_80064C80:
    lwz r3, 0x0(r31)
    rlwinm. r0, r3, 0, 18, 18
    beq lbl_80064CA0
    mr r3, r31
    mr r4, r28
    mr r5, r29
    bl fn_80064E04
    b lbl_80064DF0
lbl_80064CA0:
    rlwinm. r0, r3, 0, 16, 16
    beq lbl_80064D1C
    bl HSD_CObjGetCurrent
    bl HSD_CObjGetFlags
    rlwinm. r0, r3, 0, 7, 7
    beq lbl_80064D08
    li r27, 0x0
    li r30, 0x0
    b lbl_80064CE8
lbl_80064CC4:
    lwz r3, 0x3c(r31)
    addi r0, r30, 0xa8
    lwzx r3, r3, r0
    cmplwi r3, 0x0
    beq lbl_80064CE0
    li r4, 0x10
    bl HSD_JObjClearFlagsAll
lbl_80064CE0:
    addi r30, r30, 0xb4
    addi r27, r27, 0x1
lbl_80064CE8:
    lwz r0, 0x38(r31)
    cmpw r27, r0
    blt lbl_80064CC4
    mr r3, r28
    mr r4, r29
    mr r5, r31
    bl fn_80064568
    b lbl_80064DF0
lbl_80064D08:
    mr r3, r28
    mr r4, r29
    mr r5, r31
    bl fn_80064568
    b lbl_80064DF0
lbl_80064D1C:
    cmplwi r30, 0x0
    bne lbl_80064D38
    mr r3, r28
    mr r4, r29
    mr r5, r31
    bl fn_80064568
    b lbl_80064DF0
lbl_80064D38:
    rlwinm. r0, r3, 0, 12, 12
    beq lbl_80064DD0
    bl HSD_CObjGetCurrent
    bl HSD_CObjGetFlags
    lwz r4, 0x0(r31)
    rlwinm. r0, r3, 0, 7, 7
    ori r0, r4, 0x80
    stw r0, 0x0(r31)
    beq lbl_80064DA4
    mr r3, r31
    li r4, 0x0
    bl fn_800A16EC
    mr r0, r3
    mr r3, r31
    mr r30, r0
    bl fn_800A1248
    cmpwi r3, 0x0
    beq lbl_80064DF0
    mr r3, r28
    mr r4, r29
    mr r5, r31
    bl fn_80064568
    mr r3, r31
    mr r4, r30
    li r5, 0x0
    bl fn_800A16B0
    b lbl_80064DF0
lbl_80064DA4:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 9, 9
    beq lbl_80064DF0
    lwz r0, 0x134(r30)
    rlwinm. r0, r0, 0, 21, 21
    bne lbl_80064DF0
    mr r3, r28
    mr r4, r29
    mr r5, r31
    bl fn_80064568
    b lbl_80064DF0
lbl_80064DD0:
    bl HSD_CObjGetCurrent
    bl HSD_CObjGetFlags
    rlwinm. r0, r3, 0, 7, 7
    bne lbl_80064DF0
    mr r3, r28
    mr r4, r29
    mr r5, r31
    bl fn_80064568
lbl_80064DF0:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80064E04() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r4
    stw r28, 0x10(r1)
    mr r28, r3
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80064E5C
    cmplwi r5, 0x2
    bne lbl_80064F24
    mr r3, r29
    li r4, 0x80
    li r5, 0x80
    li r6, 0x80
    li r7, 0x80
    li r8, 0x120
    bl fn_80065074
    b lbl_80064F24
lbl_80064E5C:
    cmplwi r5, 0x2
    bne lbl_80064F04
    lwz r31, 0x28(r29)
    mr r3, r5
    bl fn_801D91A0
    mr r5, r3
    mr r3, r31
    li r4, 0x0
    li r6, 0x0
    bl HSD_JObjDispAll
    li r30, 0x0
    li r31, 0x0
    b lbl_80064ED8
lbl_80064E90:
    lwz r0, 0x3c(r28)
    add r3, r0, r31
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_80064EB0
    lwz r3, 0xa8(r3)
    li r4, 0x10
    bl HSD_JObjClearFlagsAll
lbl_80064EB0:
    lwz r0, 0x3c(r28)
    add r3, r0, r31
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_80064ED0
    lwz r3, 0xa8(r3)
    li r4, 0x10
    bl HSD_JObjSetFlagsAll
lbl_80064ED0:
    addi r31, r31, 0xb4
    addi r30, r30, 0x1
lbl_80064ED8:
    lwz r0, 0x38(r28)
    cmpw r30, r0
    blt lbl_80064E90
    mr r3, r29
    li r4, 0x80
    li r5, 0x80
    li r6, 0x80
    li r7, 0x20
    li r8, 0x10
    bl fn_80065074
    b lbl_80064F24
lbl_80064F04:
    lwz r31, 0x28(r29)
    mr r3, r5
    bl fn_801D91A0
    mr r5, r3
    mr r3, r31
    li r4, 0x0
    li r6, 0x0
    bl HSD_JObjDispAll
lbl_80064F24:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80064F44() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r9, lbl_8020A2B8@ha
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    mr r25, r3
    mr r26, r4
    mr r27, r5
    mr r28, r6
    mr r29, r7
    mr r30, r8
    addi r31, r9, lbl_8020A2B8@l
    bl HSD_StateInitTev
    addi r3, r31, 0x60
    bl HSD_SetupTevStageAll
    bl HSD_StateSetNumTexGens
    rlwinm r0, r30, 0, 24, 27
    cmpwi r0, 0x20
    beq lbl_80064FD8
    bge lbl_80064FAC
    cmpwi r0, 0x10
    beq lbl_80064FC8
    bge lbl_80064FE8
    cmpwi r0, 0x0
    beq lbl_80064FB8
    b lbl_80064FE8
lbl_80064FAC:
    cmpwi r0, 0x30
    beq lbl_80064FE8
    b lbl_80064FE8
lbl_80064FB8:
    addi r4, r31, 0xd4
    li r3, 0x0
    bl HSD_SetupPEMode
    b lbl_80064FF4
lbl_80064FC8:
    addi r4, r31, 0xe0
    li r3, 0x0
    bl HSD_SetupPEMode
    b lbl_80064FF4
lbl_80064FD8:
    addi r4, r31, 0xec
    li r3, 0x0
    bl HSD_SetupPEMode
    b lbl_80064FF4
lbl_80064FE8:
    addi r4, r31, 0xf8
    li r3, 0x0
    bl HSD_SetupPEMode
lbl_80064FF4:
    rlwinm r0, r30, 0, 20, 23
    cmpwi r0, 0x100
    beq lbl_8006502C
    bge lbl_8006502C
    cmpwi r0, 0x0
    beq lbl_80065010
    b lbl_8006502C
lbl_80065010:
    addi r3, r31, 0x0
    stb r26, 0x10(r3)
    stb r27, 0x11(r3)
    stb r28, 0x12(r3)
    stb r29, 0x13(r3)
    bl HSD_SetupChannelAll
    b lbl_8006504C
lbl_8006502C:
    addi r3, r31, 0x30
    li r0, 0x1
    stw r0, 0x20(r3)
    stb r26, 0x10(r3)
    stb r27, 0x11(r3)
    stb r28, 0x12(r3)
    stb r29, 0x13(r3)
    bl HSD_SetupChannelAll
lbl_8006504C:
    mr r3, r25
    li r4, 0x0
    li r5, 0x5
    lis r6, 0x400
    bl HSD_JObjDispAll
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

#else
/* RKO (29/09/26 20:57) — T5.40: C del port, escrito desde el asm. Los modelos son los de model_pos.c: +0x24 juego
 * de animaciones, +0x28 descriptor (s16 número de huecos en +0), +0x34 JObj raíz, +0x3C huecos de 0xB4 B (DObj en +0xB0).
 * El dibujo con GX (fn_801D91B4, orden Z, fn_8007C440, luces y niebla) sigue en stubs hasta F7.
 * RKO (24/10/26 20:38) — T7.10 (R): desfasado en parte: fn_801D91B4 (gobj.c) y fn_8007C440 (code_8007a850.c) ya tienen C del
 * port, y las funciones de GX escriben su FIFO desde T7.8-T7.9 (desde T7.10 llega a la imagen por el volcado .dff y dffview). */
#include "game/gobj.h"
#include "game/obj.h"

#define CU32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define CS32(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define SLOT(m, i) (DP(u8, CU32(m, 0x3C)) + (i) * 0xB4)
#define DOBJ_NEXT(d) CU32(d, 0x4)
#define DOBJ_FLAGS(d) CU32(d, 0x14)        /* bit 0: oculto */

extern u8 lbl_802231A8[];           /* estado de m_sys: modo del orden Z en +0x34/+0x38 */
extern gs32 lbl_802770B0;           /* fn_80064424: 0 ocultar, 1 mostrar */
extern gu32 lbl_802770B4;           /* fn_80064424: DObj que no se toca */
extern gf32 lbl_80278EE8;           /* 1.27 (aspecto de las cámaras de escena) */
void HSD_StateInvalidate(int what);
s32 HSD_CObjSetCurrent(void* cobj);
void HSD_CObjEndCurrent(void);
void* HSD_CObjLoadDesc(void* desc);
void HSD_CObjSetAspect(void* cobj, f32 v);
void HSD_LObjDeleteCurrentAll(void* lobj);
void HSD_FogSet(void* fog);
void HSD_JObjWalkTree(void* jobj, void* cb, void* arg);
void fn_801D91B4(HSD_GObj* camera, u32 pass_mask);
HSD_GObj* fn_801D8E20(u16 classifier);
void psSetBillboardCamera(void* cobj);
void fn_800E5BC0(void* gobj);
void fn_8007C440(void* gobj);
void fn_80064424(void* jobj, void* arg, u32 type);

/* RKO (30/09/26 22:54) — T5.45: C del port del resto del trozo ampliado (0x80063D10-0x80065074), desde el asm.
 * El juego de animaciones de m+0x24 lleva tres listas terminadas en 0 (+4 articulaciones, +8 materiales, +0xC formas);
 * un índice se suma en u32 (el asm no lo acota por debajo). El GObj de un modelo lleva el GameModel como datos de usuario
 * (fn_80064BD8) y fn_80064C0C es su callback de dibujo. */
#include "sysdolphin/jobj.h"
#include "game/model.h"

#define CF32(p, o) (((gf32*)((u8*)(p) + (o)))->v)
/* palabra i de una lista de consola (índice con la vuelta de 32 bits, como slwi + lwzx) */
#define LIST_AT(list, i) (DP(gu32, (u32)(list) + ((u32)(i) << 2))->v)
/* hueco i de los huecos del modelo (mulli + add en 32 bits) */
#define SLOT_ADDR(m, i) (CU32(m, 0x3C) + (u32)(i) * 0xB4u)

extern const gf32 lbl_80278ED8;     /* 0.0 */
extern const gf32 lbl_80278EE0;     /* 0.0 (fotograma inicial) */
extern const gf32 lbl_80278EE4;     /* -1.0 */
extern u8 lbl_8020A2B8[];           /* fn_80064F44: canales (+0, +0x30), etapa TEV (+0x60) y modos PE (+0xD4…+0xF8) */
struct HSD_AnimJoint;
struct HSD_SubAnimJoint;
f32 PSVECDistance(const void* a, const void* b);
void HSD_JObjAddAnimAll(HSD_JObj* jobj, struct HSD_AnimJoint* an, struct HSD_SubAnimJoint* mat,
                        struct HSD_SubAnimJoint* sh);
void HSD_JObjReqAnimAll(HSD_JObj* jobj, f32 frame);
void HSD_ForeachAnim(void* obj, u32 type, u32 mask, void* func, u32 cb_type, ...);
HSD_DObj* HSD_JObjGetDObj(HSD_JObj* jobj);
void HSD_DObjSetFlags(HSD_DObj* dobj, u32 flags);
void HSD_DObjClearFlags(HSD_DObj* dobj, u32 flags);
void HSD_JObjSetFlagsAll(HSD_JObj* jobj, u32 flags);
void HSD_JObjClearFlagsAll(HSD_JObj* jobj, u32 flags);
void HSD_JObjDispAll(HSD_JObj* jobj, void* vmtx, u32 flags, u32 rendermode);
u32 HSD_CObjGetFlags(void* cobj);
void fn_801D8F38(HSD_GObj* gobj, u8 kind, void* remove, void* data);
u32 fn_801D91A0(int kind);
void fog_disable(void);
void fn_80066ECC(void);
u32 fn_800A16EC(GameModel* m);
s32 fn_800A1248(GameModel* m);
void fn_800A16B0(GameModel* m, u32 img, s32 idx);
void fn_80065074(void* gobj, u32 r, u32 g, u32 b, u32 a, u32 flags);
void HSD_StateInitTev(void);
void HSD_SetupTevStageAll(void* tev);
void HSD_StateSetNumTexGens(void);
void HSD_SetupPEMode(u32 mode, void* pe);
void HSD_SetupChannelAll(void* ch);
void fn_80063EC0(void* aobj, void* range);
void fn_80064568(void* gobj, int pass, GameModel* m);
void fn_80064E04(GameModel* m, void* gobj, u32 pass);
void fn_80064C08(void* data);
void fn_800644CC(void* m, s32 slot, s32 mode);
void fn_80064F44(void* jobj, u32 r, u32 g, u32 b, u32 a, u32 flags);

f32 fn_80063D10(void) { return lbl_80278ED8.v; }

/* distancia en el plano XZ del hueco 6 del modelo de a al hueco 6 del de b o a su hueco 3, la menor
 * (a y b llevan su GameModel en +0x110; la posición es la traslación de la matriz del JObj de cada hueco) */
f32 get_distance_between_players(void* a, void* b) {
    gf32 pa[3], pb[3], pc[3];
    f32 zero = lbl_80278ED8.v;
    u8* ja = DP(u8, CU32(DP(u8, CU32(DP(u8, CU32(a, 0x110)), 0x3C)), 0x4E0));
    u8* sb = DP(u8, CU32(DP(u8, CU32(b, 0x110)), 0x3C));
    u8* jb = DP(u8, CU32(sb, 0x4E0));
    u8* jc;
    f32 d1, d2;

    pa[0].v = CF32(ja, 0x50);
    pa[1].v = CF32(ja, 0x60);
    pa[2].v = CF32(ja, 0x70);
    pb[0].v = CF32(jb, 0x50);
    pb[1].v = CF32(jb, 0x60);
    pb[2].v = CF32(jb, 0x70);
    jc = DP(u8, CU32(sb, 0x2C4));
    pc[0].v = CF32(jc, 0x50);
    pc[1].v = CF32(jc, 0x60);
    pc[2].v = CF32(jc, 0x70);
    pa[1].v = zero;
    pb[1].v = zero;
    pc[1].v = zero;
    d1 = PSVECDistance((void*)pa, (void*)pb);
    d2 = PSVECDistance((void*)pa, (void*)pc);
    /* ble: con NaN gana d2 */
    return (d1 <= d2) ? d1 : d2;
}

s32 fn_80063DE4(void* m, f32 frame) {
    HSD_JObjReqAnimAll(DP(HSD_JObj, CU32(m, 0x34)), frame);
    return 0;
}

/* rango de fotogramas de las animaciones del árbol del modelo (el AObj de fin más tardío): -1 si no hay ninguna */
s32 fn_80063E0C(void* m, gf32* start, gf32* end) {
    gf32 range[2];
    u8* j;

    range[0].v = lbl_80278EE0.v;
    range[1].v = lbl_80278EE4.v;
    for (j = DP(u8, CU32(m, 0x34)); j != NULL; j = DP(u8, CU32(j, 0x8))) {
        HSD_ForeachAnim(j, 6, 0xFFFF, GFNP(fn_80063EC0), 2, GADDR(range)); /* T7.12b (A): la palabra que lee va_arg(u32), no el puntero del host */
    }
    if (!(range[1].v >= lbl_80278EE0.v)) {
        start->v = lbl_80278EE0.v;
        end->v = lbl_80278EE4.v;
        return -1;
    }
    start->v = range[0].v;
    end->v = range[1].v;
    return 0;
}

/* callback de HSD_ForeachAnim: quedarse con el AObj (fotograma actual +4, fin +0xC) de fin más tardío */
void fn_80063EC0(void* aobj, void* range) {
    if (!(CF32(aobj, 0xC) > CF32(range, 0x4))) return;
    CF32(range, 0x0) = CF32(aobj, 0x4);
    CF32(range, 0x4) = CF32(aobj, 0xC);
}

void fn_80063EE4(void* m, f32 frame) {
    HSD_JObjReqAnimAll(DP(HSD_JObj, CU32(m, 0x34)), frame);
}

static s32 anim_count(u32 list) {
    gu32* p = DP(gu32, list);
    s32 n = 0;

    while (p->v != 0) {
        p++;
        n++;
    }
    return n;
}

/* poner la animación anim del juego de m+0x24 al árbol del modelo y pedirla desde el fotograma 0: 1 si existe.
 * Manda la primera lista que haya (articulaciones, materiales, formas); las siguientes acompañan si existen. x no se lee. */
s32 fn_80063F08(void* model, s32 anim, s32 x) {
    u8* set = DP(u8, CU32(model, 0x24));
    u32 ja = CU32(set, 0x4);
    u32 ma, sa;
    s32 ok = 0;

    (void)x;
    if (ja != 0) {
        if (anim_count(ja) > anim) {
            u32 sh, mat;

            ok = 1;
            sa = CU32(set, 0xC);
            sh = sa != 0 ? LIST_AT(sa, anim) : 0;
            ma = CU32(set, 0x8);
            mat = ma != 0 ? LIST_AT(ma, anim) : 0;
            HSD_JObjAddAnimAll(DP(HSD_JObj, CU32(model, 0x34)), DP(struct HSD_AnimJoint, LIST_AT(ja, anim)),
                               DP(struct HSD_SubAnimJoint, mat), DP(struct HSD_SubAnimJoint, sh));
        }
    } else if ((ma = CU32(set, 0x8)) != 0) {
        if (anim_count(ma) > anim) {
            u32 sh;

            ok = 1;
            sa = CU32(set, 0xC);
            sh = sa != 0 ? LIST_AT(sa, anim) : 0;
            HSD_JObjAddAnimAll(DP(HSD_JObj, CU32(model, 0x34)), NULL, DP(struct HSD_SubAnimJoint, LIST_AT(ma, anim)),
                               DP(struct HSD_SubAnimJoint, sh));
        }
    } else if ((sa = CU32(set, 0xC)) != 0) {
        if (anim_count(sa) > anim) {
            u32 sh = LIST_AT(sa, anim);

            ok = 1;
            HSD_JObjAddAnimAll(DP(HSD_JObj, CU32(model, 0x34)), NULL, NULL, DP(struct HSD_SubAnimJoint, sh));
        }
    }
    if (ok) {
        HSD_JObjReqAnimAll(DP(HSD_JObj, CU32(model, 0x34)), lbl_80278EE0.v);
    }
    return ok;
}

/* número de animaciones del modelo: la primera lista (terminada en 0) de m+0x24 que exista */
s32 fn_80064098(void* m) {
    u8* set = DP(u8, CU32(m, 0x24));
    gu32* p;
    s32 n;

    if ((p = DP(gu32, CU32(set, 0x4))) != NULL) {
        for (n = 0; p->v != 0; p++) n++;
        return n;
    }
    if ((p = DP(gu32, CU32(set, 0x8))) != NULL) {
        for (n = 0; p->v != 0; p++) n++;
        return n;
    }
    if ((p = DP(gu32, CU32(set, 0xC))) != NULL) {
        for (n = 0; p->v != 0; p++) n++;
        return n;
    }
    /* el original sale sin return (beqlr): r3 sigue siendo el argumento */
    return (s32)GADDR(m);
}

/* callback GX de la cámara de escena (el pase no se usa): GObj de sus gx_link, orden Z, 2D, luces y niebla */
void fn_80064120(void* gobj, int pass) {
    HSD_GObj* g = (HSD_GObj*)gobj;

    (void)pass;
    HSD_StateInvalidate(-1);
    if (HSD_CObjSetCurrent(DP(void, g->hsd_obj)) != 0) {
        fn_801D91B4(g, 7);
        HSD_SetZSortMode(CS32(lbl_802231A8, 0x34), CS32(lbl_802231A8, 0x38));
        HSD_CObjEndCurrent();
        fn_800E5BC0(gobj);
        fn_8007C440(gobj);
        HSD_LObjDeleteCurrentAll(NULL);
        HSD_FogSet(NULL);
    }
}

/* destruir los GObj de cámara (clasificador 0) sin liberar su CObj (tipo 0xFF); devuelve cuántos */
s32 fn_800641A4(void) {
    HSD_GObj* g;
    s32 n = 0;

    while ((g = fn_801D8E20(0)) != NULL) {
        psSetBillboardCamera(NULL);
        g->obj_kind = 0xFF;
        fn_801D7E68(g);
        n++;
    }
    return n;
}

s32 fn_80064210(void) { return 0; }

/* CObj de la primera cámara de la escena de un objeto cargado, con aspecto 1.27 y como cámara de los billboards */
static void* scene_cobj(ObjEntry* e) {
    gu32* cams;
    void* c;

    if (e == NULL) return NULL;
    cams = DP(gu32, CU32(DP(u8, e->scene), 0x4));
    if (cams == NULL) return NULL;
    c = HSD_CObjLoadDesc(DP(void, cams[0].v));
    HSD_CObjSetAspect(c, lbl_80278EE8.v);
    psSetBillboardCamera(c);
    return c;
}

/* cargar un .dat (siempre con OBJ_DAT) y sacar su cámara */
void* fn_80064218(char* path, u32 types) { return scene_cobj(LoadObj(path, types | OBJ_DAT)); }

/* lo mismo con el objeto ya cargado en p+0x20 */
void* fn_8006428C(void* p) { return scene_cobj(DP(ObjEntry, CU32(p, 0x20))); }

/* hueco válido del modelo o -1 (sin descriptor, sin huecos o fuera de rango; un negativo pasa, como en el original) */
static s32 model_slot(void* m, s32 slot) {
    u8* desc = DP(u8, CU32(m, 0x28));
    s16 n;

    if (desc == NULL) return -1;
    n = ((gs16*)desc)->v;
    if (n <= 0) return -1;
    if (slot >= n) return -1;
    return slot;
}

/* ocultar (mode 0) o mostrar (mode 1) los DObj del hueco slot */
void fn_800642FC(void* m, s32 slot, s32 mode) {
    u8* d;

    slot = model_slot(m, slot);
    if (slot == -1) return;
    d = DP(u8, CU32(SLOT(m, slot), 0xB0));
    while (d != NULL) {
        switch (mode) {
        case 0:
            DOBJ_FLAGS(d) |= 1;
            break;
        case 1:
            DOBJ_FLAGS(d) &= ~1u;
            break;
        }
        d = d != NULL ? DP(u8, DOBJ_NEXT(d)) : NULL;
    }
}

/* ocultar (mode 0) o mostrar (mode 1) todos los DObj del árbol salvo el primero del hueco slot (fn_80064424) */
void fn_800643A0(void* m, s32 slot, s32 mode) {
    u8* s;

    slot = model_slot(m, slot);
    if (slot == -1) return;
    s = SLOT(m, slot);
    lbl_802770B0.v = mode;
    lbl_802770B4.v = CU32(s, 0xB0);
    HSD_JObjWalkTree(DP(void, CU32(m, 0x34)), GFNP(fn_80064424), NULL);
}

/* RKO (30/09/26 22:54) — T5.45: callbacks y dibujo de los modelos (fn_80064424 … fn_80064F44), desde el asm. */
extern u8 lbl_802770B8[8];          /* color (r, g, b) del contorno de fn_80064568 */

/* callback de HSD_JObjWalkTree de fn_800643A0: ocultar (0) o mostrar (1) los DObj salvo el de lbl_802770B4 */
void fn_80064424(void* jobj, void* arg, u32 type) {
    HSD_DObj* d;

    (void)arg;
    (void)type;
    for (d = HSD_JObjGetDObj((HSD_JObj*)jobj); d != NULL; d = DP(HSD_DObj, d->next)) {
        if (GADDR(d) == lbl_802770B4.v) continue;
        switch (lbl_802770B0.v) {
        case 0:
            HSD_DObjSetFlags(d, 1);
            break;
        case 1:
            HSD_DObjClearFlags(d, 1);
            break;
        }
    }
}

/* ocultar (mode 0) o mostrar (mode 1) solo el primer DObj del hueco slot */
void fn_800644CC(void* m, s32 slot, s32 mode) {
    HSD_DObj* d;

    slot = model_slot(m, slot);
    if (slot == -1) return;
    d = DP(HSD_DObj, CU32(DP(u8, SLOT_ADDR(m, slot)), 0xB0));
    if (d == NULL) return;
    switch (mode) {
    case 0:
        HSD_DObjSetFlags(d, 1);
        break;
    case 1:
        HSD_DObjClearFlags(d, 1);
        break;
    }
}

/* ocultar un hueco con 0 y mostrarlo con 1 según el bit on de m+4: con él, (slot, 0); sin él, (slot, 1) */
#define SHOW_BY(m, bit, slot) fn_800644CC((void*)(m), slot, (CU32(m, 0x4) & (bit)) ? 0 : 1)

/* dibujo del modelo: con 0x40800 en los flags, pase de contorno (0x40000: huecos 2/3 y los pares de m+4, árbol con el
 * color de lbl_802770B8) y visibilidad normal; después el árbol (0x1000: fn_80065074 solo en el pase 2) */
void fn_80064568(void* gobj, int pass, GameModel* m) {
    void* mv = (void*)m;
    u32 f;

    if ((u32)m->unk0 & 0x40800) {
        fn_800642FC(mv, 0, 0);
        if ((u32)m->unk0 & 0x40000) {
            fn_800642FC(mv, 2, 1);
            fn_800642FC(mv, 3, 0);
            if ((f = (u32)m->unk4) & 0x2) fn_800644CC(mv, 0xC, (f & 0x2000) ? 0 : 1);
            if ((f = (u32)m->unk4) & 0x4) fn_800644CC(mv, 0x10, (f & 0x4000) ? 0 : 1);
            if ((f = (u32)m->unk4) & 0x8) fn_800644CC(mv, 0x16, (f & 0x8000) ? 0 : 1);
            if ((f = (u32)m->unk4) & 0x10) fn_800644CC(mv, 0x19, (f & 0x10000) ? 0 : 1);
            if ((f = (u32)m->unk4) & 0x20) fn_800644CC(mv, 0x1B, (f & 0x20000) ? 0 : 1);
            if ((u32)m->unk4 & 0x40) {
                fn_800644CC(mv, 0x1E, 0);
                SHOW_BY(m, 0x40000, 0x20);
            }
            if ((u32)m->unk4 & 0x200) {
                fn_800644CC(mv, 0x28, 0);
                SHOW_BY(m, 0x200000, 0x2A);
            }
            if ((u32)m->unk4 & 0x80) {
                fn_800644CC(mv, 0x1E, 0);
                fn_800644CC(mv, 0x1F, 0);
                SHOW_BY(m, 0x80000, 0x20);
            }
            if ((u32)m->unk4 & 0x400) {
                fn_800644CC(mv, 0x21, 0);
                fn_800644CC(mv, 0x22, 0);
                SHOW_BY(m, 0x400000, 0x23);
            }
            fn_80064F44(DP(void, m->jobj), lbl_802770B8[0], lbl_802770B8[1], lbl_802770B8[2], 0xFF, 0);
        }
        if ((u32)m->unk0 & 0x800) {
            fn_800643A0(mv, m->unk110, 1);
        } else {
            fn_800642FC(mv, 0, 1);
        }
        if ((u32)m->unk0 & 0x40000) {
            fn_800642FC(mv, 2, 0);
            fn_800642FC(mv, 3, 1);
        }
        f = (u32)m->unk4;
        if ((f & 0x1) && (f & 0x1000)) fn_800644CC(mv, 0xA, 0);
        if ((u32)m->unk4 & 0x2) {
            fn_800644CC(mv, 0xC, 0);
            if ((u32)m->unk4 & 0x2000) fn_800644CC(mv, 0xA, 0);
        }
        if ((u32)m->unk4 & 0x4) {
            fn_800644CC(mv, 0x10, 0);
            if ((u32)m->unk4 & 0x4000) fn_800644CC(mv, 0xF, 0);
        }
        if ((u32)m->unk4 & 0x8) {
            fn_800644CC(mv, 0x16, 0);
            if ((u32)m->unk4 & 0x8000) fn_800644CC(mv, 0x14, 0);
        }
        if ((u32)m->unk4 & 0x10) {
            fn_800644CC(mv, 0x19, 0);
            if ((u32)m->unk4 & 0x10000) fn_800644CC(mv, 0x18, 0);
        }
        if ((u32)m->unk4 & 0x20) {
            fn_800644CC(mv, 0x1B, 0);
            if ((u32)m->unk4 & 0x20000) fn_800644CC(mv, 0x1A, 0);
        }
        if ((u32)m->unk4 & 0x40) {
            fn_800644CC(mv, 0x20, 0);
            SHOW_BY(m, 0x40000, 0x1E);
        }
        if ((u32)m->unk4 & 0x200) {
            fn_800644CC(mv, 0x2A, 0);
            SHOW_BY(m, 0x200000, 0x28);
        }
        if ((u32)m->unk4 & 0x80) {
            fn_800644CC(mv, 0x20, 0);
            if ((u32)m->unk4 & 0x80000) {
                fn_800644CC(mv, 0x1E, 0);
                fn_800644CC(mv, 0x1F, 0);
            } else {
                fn_800644CC(mv, 0x1E, 1);
                fn_800644CC(mv, 0x1F, 1);
            }
        }
        if ((u32)m->unk4 & 0x400) {
            fn_800644CC(mv, 0x23, 0);
            if ((u32)m->unk4 & 0x400000) {
                fn_800644CC(mv, 0x21, 0);
                fn_800644CC(mv, 0x22, 0);
            } else {
                fn_800644CC(mv, 0x21, 1);
                fn_800644CC(mv, 0x22, 1);
            }
        }
    }
    if ((u32)m->unk0 & 0x1000) {
        if ((u32)pass == 2) fn_80065074(gobj, 0x80, 0x80, 0x80, 0x80, 0x120);
    } else {
        u32 rm = fn_801D91A0(pass);

        HSD_JObjDispAll(DP(HSD_JObj, m->jobj), NULL, rm, 0);
    }
}

/* enlazar el modelo (su dirección de consola) como datos de usuario de su GObj, sin función de liberación útil */
void fn_80064BD8(void* model, u32 x) {
    fn_801D8F38((HSD_GObj*)model, 1, GFNP(fn_80064C08), DP(void, x));
}

void fn_80064C08(void* data) { (void)data; }

/* callback de dibujo del GObj de un modelo: niebla y orden Z según los flags, y dibujo con fn_80064568 (o fn_80064E04)
 * según la cámara actual (bit 0x01000000 de sus flags) y el dueño del modelo (m+0x128). seq7.c/seq12.c lo declaran
 * void (void): solo toman su dirección. */
void fn_80064C0C(void* gobj, int pass) {
    GameModel* m = DP(GameModel, ((HSD_GObj*)gobj)->user_data);
    u8* c;
    u32 f;

    c = DP(u8, m->unk128);    /* el asm lo lee antes de comprobar m (con m NULL fallan los dos) */
    if (m != NULL) {
        s32 zmode;

        if ((u32)m->unk0 & 0x3) return;
        if ((u32)m->unk0 & 0x80) {
            fog_disable();
        } else {
            fn_80066ECC();
        }
        zmode = CS32(lbl_802231A8, 0x34);
        if (zmode == 0 && ((u32)m->unk0 & 0x100)) zmode = 1;
        HSD_SetZSortMode(zmode, 0);
    }
    f = (u32)m->unk0;
    if (f & 0x2000) {
        fn_80064E04(m, gobj, pass);
        return;
    }
    if (f & 0x8000) {
        if (HSD_CObjGetFlags(HSD_CObjGetCurrent()) & 0x01000000) {
            s32 i;

            for (i = 0; i < m->nslots; i++) {
                u32 j = CU32(DP(u8, SLOT_ADDR(m, i)), 0xA8);

                if (j != 0) HSD_JObjClearFlagsAll(DP(HSD_JObj, j), 0x10);
            }
        }
        fn_80064568(gobj, pass, m);
        return;
    }
    if (c == NULL) {
        fn_80064568(gobj, pass, m);
        return;
    }
    if (f & 0x80000) {
        u32 cf = HSD_CObjGetFlags(HSD_CObjGetCurrent());

        m->unk0 = (s32)((u32)m->unk0 | 0x80);
        if (cf & 0x01000000) {
            u32 img = fn_800A16EC(m);    /* el asm pasa r4 = 0; el C del port usa el índice 0 */

            if (fn_800A1248(m) != 0) {
                fn_80064568(gobj, pass, m);
                fn_800A16B0(m, img, 0);
            }
        } else if ((CU32(c, 0x0) & 0x00400000) && !(CU32(c, 0x134) & 0x400)) {
            fn_80064568(gobj, pass, m);
        }
        return;
    }
    if (!(HSD_CObjGetFlags(HSD_CObjGetCurrent()) & 0x01000000)) {
        fn_80064568(gobj, pass, m);
    }
}

/* dibujo alternativo (flag 0x2000): con 0x1000 solo fn_80065074 en el pase 2; si no, el árbol del GObj y, en el pase 2,
 * los huecos con 0x10000/0x20000 (quitar/poner el bit 0x10 de su árbol) y fn_80065074 con otros parámetros */
void fn_80064E04(GameModel* m, void* gobj, u32 pass) {
    HSD_GObj* g = (HSD_GObj*)gobj;

    if ((u32)m->unk0 & 0x1000) {
        if (pass == 2) fn_80065074(gobj, 0x80, 0x80, 0x80, 0x80, 0x120);
        return;
    }
    if (pass == 2) {
        u32 j = g->hsd_obj;
        s32 i;
        u32 off;

        HSD_JObjDispAll(DP(HSD_JObj, j), NULL, fn_801D91A0(pass), 0);
        for (i = 0, off = 0; i < m->nslots; i++, off += 0xB4) {
            u8* s = DP(u8, CU32(m, 0x3C) + off);

            if (CU32(s, 0x0) & 0x10000) HSD_JObjClearFlagsAll(DP(HSD_JObj, CU32(s, 0xA8)), 0x10);
            s = DP(u8, CU32(m, 0x3C) + off);
            if (CU32(s, 0x0) & 0x20000) HSD_JObjSetFlagsAll(DP(HSD_JObj, CU32(s, 0xA8)), 0x10);
        }
        fn_80065074(gobj, 0x80, 0x80, 0x80, 0x20, 0x10);
    } else {
        u32 j = g->hsd_obj;

        HSD_JObjDispAll(DP(HSD_JObj, j), NULL, fn_801D91A0(pass), 0);
    }
}

/* dibujar el árbol jobj de un color plano (r, g, b, a): TEV de lbl_8020A2B8+0x60, modo PE según flags & 0xF0 y canal
 * según flags & 0xF00 (0: +0x00; si no, +0x30 con su palabra +0x20 a 1) */
void fn_80064F44(void* jobj, u32 r, u32 g, u32 b, u32 a, u32 flags) {
    u8* d = lbl_8020A2B8;
    u8* ch;

    HSD_StateInitTev();
    HSD_SetupTevStageAll(d + 0x60);
    HSD_StateSetNumTexGens();
    switch (flags & 0xF0) {
    case 0x00:
        HSD_SetupPEMode(0, d + 0xD4);
        break;
    case 0x10:
        HSD_SetupPEMode(0, d + 0xE0);
        break;
    case 0x20:
        HSD_SetupPEMode(0, d + 0xEC);
        break;
    default:
        HSD_SetupPEMode(0, d + 0xF8);
        break;
    }
    if ((flags & 0xF00) == 0) {
        ch = d;
    } else {
        ch = d + 0x30;
        CU32(ch, 0x20) = 1;
    }
    ch[0x10] = (u8)r;
    ch[0x11] = (u8)g;
    ch[0x12] = (u8)b;
    ch[0x13] = (u8)a;
    HSD_SetupChannelAll(ch);
    HSD_JObjDispAll((HSD_JObj*)jobj, NULL, 5, 0x04000000);
}
#endif
