/* RKO (27/09/26 12:45) — T5.27: game/modeldyn.c (0x80070F08-0x80077014, G4NJDA; nombre propio): animación procedural de las
 * articulaciones de los modelos. Cada modelo reserva en +0x104 un estado de 0xA4 B por hueco (flags, parámetros del
 * script, cuaternión y vectores, contadores y pesos); el grupo 0x27 de la VM los configura y el subsistema los aplica
 * a las matrices de los huecos (cuaterniones → matrices, tabla de senos con el ángulo en grados × 65536/360). En el
 * DOL, las 76 funciones con su asm original; en el port, C de las que el juego ya alcanza. */
/* RKO (30/09/26 22:45) — T5.45: el trozo empieza ahora en 0x80070624 (antes 0x80070F08; llega hasta seq_work.c) e incluye fn_80070624 … fn_80070EA0 (15 funciones más en asm; 91 en total). */
/* RKO (02/10/26 17:52) — T5.48: el trozo llega ahora hasta 0x8007A60C (antes 0x80077014; sigue vecutil.c) e incluye fn_80077014 (una sola función de 0x35F8 B, en asm; 92 en total). */
#include "game/model.h"
#include "game/slib.h"
#include "sysdolphin/jobj.h"

EXTERN_C_BEGIN
void fn_80072388(GameModel* m);
void fn_800722F0(GameModel* m);
void fn_800769B8(u8* e, int n, int x);
void fn_80076664(GameModel* m);
u32 fn_800765A0(HSD_JObj* jobj, u8* e);
void or_with_1(gu32* p);
void fn_80076B90(GameModel* m, int idx, u32 addr, u32 flags);
s32 fn_80076C4C(GameModel* m, int idx, u32 flags);
void fn_800766F4(GameModel* m, u8* desc, int idx, int flag);
void fn_800761C4(f32* out, f32* in);
void fn_80075F90(f32* q, f32* m);
s32 fn_80072408(GameModel* m, gu32* out, u8* desc, u32 flags, u32 arg4);
void* fn_800710B0(char* path, u32 flags);
void fn_80076AD8(GameModel* m, int idx, u32 bits);
void fn_80076AF0(GameModel* m, int idx, u32 bits);
void fn_80076B08(GameModel* m, int idx, u32 bits);
void fn_80076B24(GameModel* m, int idx, u32 bits);
s32 fn_80076B40(u32 bits);
void fn_80076B58(u32 bits);
void fn_80076B68(u32 bits);
void fn_80076B78(u32 bits);
EXTERN_C_END

#if defined(__MWERKS__)
void SEQ_ReqLoadPrev__FPcii();
void SLIB_M_Free__FUlPv();
void HSD_JObjSetupMatrixSub();
void HSD_RObjClearFlags();
void HSD_RObjGetFlags();
void HSD_RObjRemoveAll();
void HSD_RObjSetFlags();
void HSD_Rand();
void HSD_ShadowFree();
void MATH_atan2();
void PSMTXConcat();
void PSMTXCopy();
void PSMTXIdentity();
void PSMTXMultVec();
void PSVECMag();
void __assert();
extern u8 __float_huge[4];
extern u8 __float_nan[4];
void fn_8004F3F0();
void fn_80067444();
void fn_80067D14();
void fn_80067FBC();
void fn_80077014();
void fn_80087B40();
void fn_80087D6C();
void fn_80087F84();
void fn_800880D4();
void fn_80088100();
void fn_80088130();
void fn_800881A0();
void fn_800881E4();
void fn_80088248();
void fn_80088348();
void fn_80088364();
void fn_8008837C();
extern u8 jumptable_8020A91C[];
extern u8 lbl_8020A868[];
extern u8 lbl_8020A878[];
extern u8 lbl_8020A898[];
extern u8 lbl_80222BA8[];
extern u8 lbl_80222EB0[];
extern u8 lbl_8022342C[];
extern u8 lbl_80228F28[];
extern u8 lbl_80229020[];
extern u8 lbl_8027703C[4];
extern u8 lbl_802770E0[4];
extern u8 lbl_802770E4[4];
extern u8 lbl_802770E8[8];
extern const gf32 lbl_80279110;
extern const gf32 lbl_80279114;
extern const gf64 lbl_80279118;
extern const gf32 lbl_80279120;
extern const gf64 lbl_80279128;
extern const gf32 lbl_80279130;
extern const gf32 lbl_80279134;
extern const gf32 lbl_80279138;
extern const gf32 lbl_8027913C;
extern const gf32 lbl_80279140;
extern const gf32 lbl_80279144;
extern const gf32 lbl_80279148;
extern const gf32 lbl_8027914C;
extern const gf32 lbl_80279150;
extern const gf64 lbl_80279158;
extern const gf64 lbl_80279160;
extern const gf32 lbl_80279168;
extern const gf64 lbl_80279170;
extern const gf32 lbl_80279178;
extern const gf32 lbl_8027917C;
extern const gf32 lbl_80279180;
extern const gf32 lbl_80279184;
extern const gf32 lbl_80279188;
extern const gf32 lbl_8027918C;
extern const gf64 lbl_80279190;
extern const gf32 lbl_80279198;
extern const gf32 lbl_8027919C;
extern const gf32 lbl_802791A0;
extern const gf32 lbl_802791A4;
extern const gf32 lbl_802791A8;
extern const gf32 lbl_802791AC;
extern const gf32 lbl_802791C0;
extern const gf32 lbl_802791C4;
extern const gf32 lbl_802791C8;
extern const gf32 lbl_802791CC;
extern const gf64 lbl_802791D0;
extern const gf64 lbl_802791D8;
extern const gf64 lbl_802791E0;
extern const gf32 lbl_802791E8;
extern const gf32 lbl_802791EC;
extern const u8 lbl_802791F0[7];
extern const u8 lbl_802791F8[5];
void maybeLoadBonePosition();
void fn_80070F08();
void fn_80070F64();
void fn_800710E8();
void fn_8007112C();
void fn_800711BC();
void fn_80071258();
void fn_800716A4();
void fn_80071D10();
void fn_80072038();
void fn_80072258();
void fn_800722A4();
void fn_80072BD8();
void fn_80072C44();
void fn_80072D00();
void fn_80072DBC();
void fn_80072DF8();
void fn_80072E34();
void fn_80072E94();
void fn_80072F08();
void fn_80072F68();
void fn_80072FC8();
void fn_800730BC();
void fn_800733C0();
void fn_8007349C();
void fn_80073938();
void fn_8007393C();
void fn_80073F1C();
void fn_8007459C();
void fn_8007483C();
void fn_80074A14();
void fn_80074C60();
void fn_80074D64();
void fn_80074E68();
void fn_80075158();
void fn_80075364();
void fn_800754A8();
void fn_8007568C();
void fn_80075988();
void fn_80075C84();
void fn_80075CCC();
void fn_80075EE8();
void fn_80075F20();
void fn_80076254();
void fn_80076330();
void fn_80076450();
void fn_800764E8();
void fn_8007655C();
void fn_800768F8();
void fn_80076AAC();
void fn_80076D4C();
void fn_80076DA4();
void fn_80076DF0();
void fn_80076E40();
void fn_80076E78();
void fn_80076EEC();
void HSD_CObjGetEyeDistance();
void HSD_CObjGetEyePosition();
void HSD_CObjGetNear();
void HSD_CObjGetProjectionType();
void HSD_CObjGetUpVector();
void HSD_CObjSetAspect();
void HSD_CObjSetFar();
void HSD_CObjSetFov();
void HSD_CObjSetFrustum();
void HSD_CObjSetInterest();
void HSD_CObjSetNear();
void HSD_CObjSetOrtho();
void HSD_CObjSetProjectionType();
void HSD_EndRender();
void HSD_JObjWalkTree();
void HSD_MtxGetTranslate();
void HSD_ShadowAddObject();
void HSD_ShadowAlloc();
void HSD_ShadowCopyLightPos();
void HSD_ShadowEndRender();
void HSD_ShadowInit();
void HSD_ShadowSetActive();
void HSD_ShadowSetSize();
void HSD_ShadowStartRender();
void HSD_StartRender();
void HSD_ViewingRectInit();
void atan2();
void fn_800643A0();
void fn_800644CC();
extern u8 lbl_80201440[];
extern u8 lbl_8020144C[];
extern u8 lbl_80277A80[4];
extern u8 lbl_80277AA4[4];
extern const u8 lbl_802790C0[7];
extern const gf32 lbl_802790C8;
extern const gf32 lbl_802790CC;
extern const gf32 lbl_802790D0;
extern const gf32 lbl_802790D4;
extern const gf32 lbl_802790D8;
extern const gf32 lbl_802790DC;
extern const gf32 lbl_802790E0;
extern const gf32 lbl_802790E4;
extern const gf64 lbl_802790E8;
extern const gf32 lbl_802790F0;
extern const gf32 lbl_802790F4;
extern const u8 lbl_802790F8[2];
extern const gf32 lbl_802790FC;
extern const gf64 lbl_80279100;
void fn_80070624();
void fn_80070668();
void fn_800706AC();
void fn_800706F0();
void fn_80070734();
void fn_8007076C();
void fn_800707A4();
void fn_800707E8();
void fn_8007082C();
void fn_80070A18();
void fn_80070C14();
void fn_80070CE8();
void fn_80070D54();
void fn_80070DF8();
void fn_80070EA0();
/* RKO (02/10/26 17:51) — T5.48: declaraciones del asm de fn_80077014 */
void Set__9nlVector3Ffff();
void dJointSetCharacterNoMotionDirection();
void dVector4Set();
void fn_8001D71C();
void fn_80021C8C();
void fn_80062050();
void fn_8007A638();
void fn_8007A67C();
void fn_8007A6B0();
void fn_8007A6F4();
void fn_8007A6FC();
void fn_8007A788();
void fn_8007A7BC();
void fn_8007A7F4();
void fn_8007A81C();
void fn_80087B48();
void fn_80087BFC();
void fn_80087EEC();
void fn_800880E4();
void fn_8008832C();
void fn_800D0E68();
extern u8 lbl_802015E0[];
extern u8 lbl_8020A944[];
extern u8 lbl_802261D8[];
extern u8 lbl_80276958[8];
extern const gf32 lbl_80279108;
extern const u8 lbl_8027910C[2];
extern const gf32 lbl_802791B0;
extern const gf32 lbl_802791B4;
extern const gf32 lbl_802791B8;
extern const gf32 lbl_802791BC;
extern const gf32 lbl_80279200;
extern const gf64 lbl_80279208;
extern const gf32 lbl_80279210;
extern const gf32 lbl_80279214;
extern const gf32 lbl_80279218;
extern const gf32 lbl_8027921C;
extern const gf32 lbl_80279220;
extern const gf32 lbl_80279224;
extern const gf32 lbl_80279228;
extern const gf32 lbl_8027922C;
extern const gf32 lbl_80279230;
extern const gf32 lbl_80279234;
extern const gf32 lbl_80279238;
extern const gf32 lbl_8027923C;
extern const gf32 lbl_80279240;
extern const gf32 lbl_80279244;
extern const gf32 lbl_80279248;
extern const gf32 lbl_8027924C;
extern const gf32 lbl_80279250;
extern const gf32 lbl_80279254;
extern const gf32 lbl_80279258;
extern const gf32 lbl_8027925C;
extern const gf32 lbl_80279260;
extern const gf32 lbl_80279264;
extern const gf32 lbl_80279268;
extern const gf32 lbl_8027926C;
extern const gf32 lbl_80279270;
extern const gf64 lbl_80279278;
extern const gf32 lbl_80279280;
extern const gf32 lbl_80279284;
extern const gf64 lbl_80279288;

asm void fn_80070624() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    mulli r0, r4, 0xb4
    lwz r3, 0x3c(r3)
    add r3, r3, r0
    lwz r4, 0xb0(r3)
    b lbl_8007065C
lbl_80070640:
    lwz r3, 0x8(r4)
    cmplwi r3, 0x0
    beq lbl_80070658
    lwz r0, 0x4(r3)
    rlwinm r0, r0, 0, 6, 4
    stw r0, 0x4(r3)
lbl_80070658:
    lwz r4, 0x4(r4)
lbl_8007065C:
    cmplwi r4, 0x0
    bne lbl_80070640
    blr
}

asm void fn_80070668() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    mulli r0, r4, 0xb4
    lwz r3, 0x3c(r3)
    add r3, r3, r0
    lwz r4, 0xb0(r3)
    b lbl_800706A0
lbl_80070684:
    lwz r3, 0x8(r4)
    cmplwi r3, 0x0
    beq lbl_8007069C
    lwz r0, 0x4(r3)
    oris r0, r0, 0x400
    stw r0, 0x4(r3)
lbl_8007069C:
    lwz r4, 0x4(r4)
lbl_800706A0:
    cmplwi r4, 0x0
    bne lbl_80070684
    blr
}

asm void fn_800706AC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    beq lbl_800706E0
    mulli r0, r4, 0xb4
    lwz r4, 0x3c(r3)
    lis r3, fn_800707A4@ha
    li r5, 0x0
    add r6, r4, r0
    addi r4, r3, fn_800707A4@l
    lwz r3, 0xa8(r6)
    bl HSD_JObjWalkTree
lbl_800706E0:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800706F0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    beq lbl_80070724
    mulli r0, r4, 0xb4
    lwz r4, 0x3c(r3)
    lis r3, fn_800707E8@ha
    li r5, 0x0
    add r6, r4, r0
    addi r4, r3, fn_800707E8@l
    lwz r3, 0xa8(r6)
    bl HSD_JObjWalkTree
lbl_80070724:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80070734() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    beq lbl_8007075C
    lis r4, fn_800707A4@ha
    lwz r3, 0x34(r3)
    addi r4, r4, fn_800707A4@l
    li r5, 0x0
    bl HSD_JObjWalkTree
lbl_8007075C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8007076C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    beq lbl_80070794
    lis r4, fn_800707E8@ha
    lwz r3, 0x34(r3)
    addi r4, r4, fn_800707E8@l
    li r5, 0x0
    bl HSD_JObjWalkTree
lbl_80070794:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800707A4() {
    nofralloc
    lwz r0, 0x14(r3)
    andi. r0, r0, 0x4020
    cntlzw r0, r0
    srwi. r0, r0, 5
    beqlr
    lwz r4, 0x18(r3)
    b lbl_800707DC
lbl_800707C0:
    lwz r3, 0x8(r4)
    cmplwi r3, 0x0
    beq lbl_800707D8
    lwz r0, 0x4(r3)
    rlwinm r0, r0, 0, 6, 4
    stw r0, 0x4(r3)
lbl_800707D8:
    lwz r4, 0x4(r4)
lbl_800707DC:
    cmplwi r4, 0x0
    bne lbl_800707C0
    blr
}

asm void fn_800707E8() {
    nofralloc
    lwz r0, 0x14(r3)
    andi. r0, r0, 0x4020
    cntlzw r0, r0
    srwi. r0, r0, 5
    beqlr
    lwz r4, 0x18(r3)
    b lbl_80070820
lbl_80070804:
    lwz r3, 0x8(r4)
    cmplwi r3, 0x0
    beq lbl_8007081C
    lwz r0, 0x4(r3)
    oris r0, r0, 0x400
    stw r0, 0x4(r3)
lbl_8007081C:
    lwz r4, 0x4(r4)
lbl_80070820:
    cmplwi r4, 0x0
    bne lbl_80070804
    blr
}

asm void fn_8007082C() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stw r31, 0xac(r1)
    mr. r31, r3
    stw r30, 0xa8(r1)
    stw r29, 0xa4(r1)
    mr r29, r5
    stw r28, 0xa0(r1)
    mr r28, r4
    bne lbl_8007086C
    lis r3, lbl_80201440@ha
    li r4, 0x81
    addi r3, r3, lbl_80201440@l
    la r5, lbl_802790C0(r2)
    bl __assert
lbl_8007086C:
    lwz r30, 0x24(r31)
    lhz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_800709F8
    cmplwi r28, 0x0
    bne lbl_8007088C
    lwz r3, 0x0(r31)
    lwz r28, 0x4(r3)
lbl_8007088C:
    addi r3, r28, 0x44
    addi r4, r1, 0x20
    bl HSD_MtxGetTranslate
    lwz r3, 0x4(r31)
    addi r4, r1, 0x20
    bl HSD_CObjSetInterest
    lwz r3, 0x4(r31)
    addi r4, r1, 0x14
    bl HSD_CObjGetEyePosition
    lfs f1, lbl_802790C8(r2)
    mr r3, r31
    mr r4, r30
    bl HSD_ShadowCopyLightPos
    lwz r3, 0x4(r31)
    addi r4, r1, 0x8
    bl HSD_CObjGetUpVector
    lhz r0, 0x8(r30)
    addi r3, r1, 0x2c
    addi r4, r1, 0x14
    addi r5, r1, 0x20
    clrlwi r8, r0, 30
    addi r6, r1, 0x8
    subfic r7, r8, 0x1
    subi r0, r8, 0x1
    or r0, r7, r0
    srwi r7, r0, 31
    bl HSD_ViewingRectInit
    lfs f1, lbl_802790CC(r2)
    mr r3, r31
    lfs f2, lbl_802790D0(r2)
    lfs f3, lbl_802790D4(r2)
    lfs f4, lbl_802790D8(r2)
    bl fn_80070A18
    cmpwi r29, 0x0
    bge lbl_800709B4
    lbz r0, 0x11(r30)
    lis r4, 0x4330
    lbz r3, 0x10(r30)
    stw r0, 0x94(r1)
    lbz r0, 0x12(r30)
    stw r4, 0x90(r1)
    lfd f4, lbl_802790E8(r2)
    lfd f0, 0x90(r1)
    stw r3, 0x8c(r1)
    fsubs f0, f0, f4
    lfs f1, lbl_802790E4(r2)
    stw r4, 0x88(r1)
    lfs f3, lbl_802790E0(r2)
    lfd f2, 0x88(r1)
    fmuls f0, f1, f0
    stw r0, 0x84(r1)
    fsubs f1, f2, f4
    lfs f5, lbl_802790DC(r2)
    stw r4, 0x80(r1)
    lfd f2, 0x80(r1)
    fmadds f0, f3, f1, f0
    fsubs f1, f2, f4
    fmadds f0, f5, f1, f0
    fctiwz f0, f0
    stfd f0, 0x98(r1)
    lwz r30, 0x9c(r1)
    cmpwi r30, 0xff
    ble lbl_8007098C
    li r30, 0xff
lbl_8007098C:
    cmplwi r31, 0x0
    bne lbl_800709A8
    lis r3, lbl_80201440@ha
    li r4, 0x67
    addi r3, r3, lbl_80201440@l
    la r5, lbl_802790C0(r2)
    bl __assert
lbl_800709A8:
    subfic r0, r30, 0xff
    stb r0, 0x20(r31)
    b lbl_800709D4
lbl_800709B4:
    cmplwi r31, 0x0
    bne lbl_800709D0
    lis r3, lbl_80201440@ha
    li r4, 0x67
    addi r3, r3, lbl_80201440@l
    la r5, lbl_802790C0(r2)
    bl __assert
lbl_800709D0:
    stb r29, 0x20(r31)
lbl_800709D4:
    li r3, 0x3
    bl HSD_StartRender
    mr r3, r31
    bl HSD_ShadowInit
    mr r3, r31
    bl HSD_ShadowStartRender
    mr r3, r31
    bl HSD_ShadowEndRender
    bl HSD_EndRender
lbl_800709F8:
    lwz r0, 0xb4(r1)
    lwz r31, 0xac(r1)
    lwz r30, 0xa8(r1)
    lwz r29, 0xa4(r1)
    lwz r28, 0xa0(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_80070A18() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stfd f31, 0x60(r1)
    psq_st f31, 0x68(r1), 0, 0
    stfd f30, 0x50(r1)
    psq_st f30, 0x58(r1), 0, 0
    stfd f29, 0x40(r1)
    psq_st f29, 0x48(r1), 0, 0
    stfd f28, 0x30(r1)
    psq_st f28, 0x38(r1), 0, 0
    stfd f27, 0x20(r1)
    psq_st f27, 0x28(r1), 0, 0
    stfd f26, 0x10(r1)
    psq_st f26, 0x18(r1), 0, 0
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr. r30, r3
    fmr f26, f1
    lis r3, lbl_80201440@ha
    fmr f27, f2
    fmr f28, f3
    addi r31, r3, lbl_80201440@l
    fmr f29, f4
    bne lbl_80070A8C
    addi r3, r31, 0xc
    li r4, 0x13e
    la r5, lbl_802790C0(r2)
    bl __assert
lbl_80070A8C:
    lwz r30, 0x4(r30)
    mr r3, r30
    bl HSD_CObjGetEyeDistance
    fmr f31, f1
    lfs f0, lbl_802790F4(r2)
    fcmpo cr0, f31, f0
    mfcr r0
    extrwi. r0, r0, 1, 1
    bne lbl_80070AB4
    lfs f31, lbl_802790F0(r2)
lbl_80070AB4:
    lfs f0, lbl_802790F4(r2)
    fcmpo cr0, f31, f0
    bgt lbl_80070AD0
    addi r3, r31, 0xc
    addi r5, r31, 0x18
    li r4, 0x14f
    bl __assert
lbl_80070AD0:
    mr r3, r30
    bl HSD_CObjGetProjectionType
    cmpwi r3, 0x2
    beq lbl_80070B78
    bge lbl_80070AF0
    cmpwi r3, 0x1
    bge lbl_80070AFC
    b lbl_80070BBC
lbl_80070AF0:
    cmpwi r3, 0x4
    bge lbl_80070BBC
    b lbl_80070B5C
lbl_80070AFC:
    fabs f0, f27
    fabs f1, f26
    fcmpo cr0, f1, f0
    ble lbl_80070B14
    frsp f2, f1
    b lbl_80070B18
lbl_80070B14:
    frsp f2, f0
lbl_80070B18:
    fabs f0, f29
    fabs f1, f28
    fcmpo cr0, f1, f0
    ble lbl_80070B30
    frsp f30, f1
    b lbl_80070B34
lbl_80070B30:
    frsp f30, f0
lbl_80070B34:
    fdivs f1, f30, f2
    mr r3, r30
    bl HSD_CObjSetAspect
    fmr f1, f30
    fmr f2, f31
    bl atan2
    frsp f1, f1
    mr r3, r30
    bl HSD_CObjSetFov
    b lbl_80070BCC
lbl_80070B5C:
    fmr f1, f26
    mr r3, r30
    fmr f2, f27
    fmr f3, f28
    fmr f4, f29
    bl HSD_CObjSetOrtho
    b lbl_80070BCC
lbl_80070B78:
    mr r3, r30
    bl HSD_CObjGetNear
    fdivs f30, f1, f31
    lfs f0, lbl_802790F4(r2)
    fcmpo cr0, f30, f0
    bgt lbl_80070BA0
    addi r3, r31, 0xc
    addi r5, r31, 0x28
    li r4, 0x16c
    bl __assert
lbl_80070BA0:
    fmuls f1, f30, f26
    mr r3, r30
    fmuls f2, f30, f27
    fmuls f3, f30, f28
    fmuls f4, f30, f29
    bl HSD_CObjSetFrustum
    b lbl_80070BCC
lbl_80070BBC:
    addi r3, r31, 0xc
    li r4, 0x174
    la r5, lbl_802790F8(r2)
    bl __assert
lbl_80070BCC:
    psq_l f31, 0x68(r1), 0, 0
    lfd f31, 0x60(r1)
    psq_l f30, 0x58(r1), 0, 0
    lfd f30, 0x50(r1)
    psq_l f29, 0x48(r1), 0, 0
    lfd f29, 0x40(r1)
    psq_l f28, 0x38(r1), 0, 0
    lfd f28, 0x30(r1)
    psq_l f27, 0x28(r1), 0, 0
    lfd f27, 0x20(r1)
    psq_l f26, 0x18(r1), 0, 0
    lfd f26, 0x10(r1)
    lwz r31, 0xc(r1)
    lwz r0, 0x74(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void fn_80070C14() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    bl HSD_ShadowAlloc
    mr. r31, r3
    bne lbl_80070C4C
    lis r3, lbl_80201440@ha
    li r4, 0x76
    addi r3, r3, lbl_80201440@l
    la r5, lbl_802790C0(r2)
    bl __assert
lbl_80070C4C:
    stw r30, 0x24(r31)
    lhz r0, 0x8(r30)
    clrlwi r0, r0, 30
    cmpwi r0, 0x1
    beq lbl_80070C70
    blt lbl_80070C90
    cmpwi r0, 0x4
    bge lbl_80070C90
    b lbl_80070C80
lbl_80070C70:
    lwz r3, 0x4(r31)
    li r4, 0x3
    bl HSD_CObjSetProjectionType
    b lbl_80070CA4
lbl_80070C80:
    lwz r3, 0x4(r31)
    li r4, 0x2
    bl HSD_CObjSetProjectionType
    b lbl_80070CA4
lbl_80070C90:
    lis r3, lbl_8020144C@ha
    li r4, 0x12d
    addi r3, r3, lbl_8020144C@l
    la r5, lbl_802790F8(r2)
    bl __assert
lbl_80070CA4:
    mr r3, r31
    li r4, 0x100
    li r5, 0x100
    bl HSD_ShadowSetSize
    lwz r3, 0x4(r31)
    lfs f1, lbl_802790FC(r2)
    bl HSD_CObjSetNear
    lwz r3, 0x4(r31)
    lfs f1, lbl_80279100(r2)
    bl HSD_CObjSetFar
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80070CE8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r4
    beq lbl_80070D38
    li r30, 0x0
    mr r31, r3
lbl_80070D14:
    lwz r3, 0x114(r31)
    cmplwi r3, 0x0
    beq lbl_80070D28
    mr r4, r29
    bl HSD_ShadowSetActive
lbl_80070D28:
    addi r30, r30, 0x1
    addi r31, r31, 0x4
    cmpwi r30, 0x2
    blt lbl_80070D14
lbl_80070D38:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80070D54() {
    nofralloc
    lbz r4, lbl_80277A80(r13)
    li r7, -0x1
    lwz r5, lbl_80277AA4(r13)
    li r6, 0x0
    addi r0, r4, 0x1
    mtctr r0
    cmpwi r4, 0x0
    blt lbl_80070DF0
lbl_80070D74:
    rlwinm r0, r6, 2, 22, 29
    lwzx r9, r5, r0
    b lbl_80070DE0
lbl_80070D80:
    lhz r0, 0x0(r9)
    cmplwi r0, 0x6000
    bne lbl_80070DDC
    cmplwi r9, 0x0
    beq lbl_80070DE8
    lwz r8, 0x28(r9)
    b lbl_80070DD4
lbl_80070D9C:
    cmplwi r8, 0x0
    bne lbl_80070DAC
    li r4, 0x0
    b lbl_80070DB0
lbl_80070DAC:
    lwz r4, 0xc(r8)
lbl_80070DB0:
    lhz r0, 0x8(r8)
    clrlwi. r0, r0, 30
    beq lbl_80070DD0
    addi r7, r7, 0x1
    cmpw r7, r3
    bne lbl_80070DD0
    mr r3, r8
    blr
lbl_80070DD0:
    mr r8, r4
lbl_80070DD4:
    cmplwi r8, 0x0
    bne lbl_80070D9C
lbl_80070DDC:
    lwz r9, 0x8(r9)
lbl_80070DE0:
    cmplwi r9, 0x0
    bne lbl_80070D80
lbl_80070DE8:
    addi r6, r6, 0x1
    bdnz lbl_80070D74
lbl_80070DF0:
    li r3, 0x0
    blr
}

asm void fn_80070DF8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r4
    stw r28, 0x10(r1)
    mr. r28, r3
    beq lbl_80070E80
    lwz r0, 0x0(r28)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_80070E48
    lwz r4, 0x110(r28)
    li r5, 0x1
    bl fn_800644CC
    lwz r4, 0x110(r28)
    mr r3, r28
    li r5, 0x0
    bl fn_800643A0
lbl_80070E48:
    li r30, 0x0
    mr r31, r28
lbl_80070E50:
    lwz r3, 0x114(r31)
    cmplwi r3, 0x0
    beq lbl_80070E70
    lwz r4, 0x3c(r28)
    mr r6, r29
    lwz r5, 0x11c(r31)
    lwz r4, 0x2c4(r4)
    bl fn_8007082C
lbl_80070E70:
    addi r30, r30, 0x1
    addi r31, r31, 0x4
    cmpwi r30, 0x2
    blt lbl_80070E50
lbl_80070E80:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80070EA0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    stw r30, 0x8(r1)
    mr. r30, r3
    beq lbl_80070EF0
    mr r3, r4
    mr r4, r6
    bl fn_80070C14
    slwi r0, r31, 2
    add r31, r30, r0
    stw r3, 0x114(r31)
    lwz r3, 0x114(r31)
    lwz r4, 0x34(r30)
    bl HSD_ShadowAddObject
    lwz r3, 0x114(r31)
    li r4, 0x1
    bl HSD_ShadowSetActive
lbl_80070EF0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80070F08() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    beq lbl_80070F4C
    li r30, 0x0
    mr r31, r3
lbl_80070F2C:
    lwz r3, 0x114(r31)
    cmplwi r3, 0x0
    beq lbl_80070F3C
    bl HSD_ShadowFree
lbl_80070F3C:
    addi r30, r30, 0x1
    addi r31, r31, 0x4
    cmpwi r30, 0x2
    blt lbl_80070F2C
lbl_80070F4C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80070F64() {
    nofralloc
    li r5, 0x1
    addi r4, r3, 0x4
    b lbl_80070F84
lbl_80070F70:
    lwz r0, 0x0(r4)
    addi r5, r5, 0x1
    add r0, r0, r3
    stw r0, 0x0(r4)
    addi r4, r4, 0x4
lbl_80070F84:
    lwz r0, 0x0(r3)
    cmplw r5, r0
    ble lbl_80070F70
    mr r4, r3
    li r5, 0x0
    b lbl_800710A0
lbl_80070F9C:
    li r9, 0x0
    li r7, 0x0
    b lbl_80070FC0
lbl_80070FA8:
    addi r6, r7, 0x18
    addi r7, r7, 0x4
    lwzx r0, r8, r6
    addi r9, r9, 0x1
    add r0, r0, r3
    stwx r0, r8, r6
lbl_80070FC0:
    lwz r8, 0x4(r4)
    lwz r0, 0x0(r8)
    cmplw r9, r0
    blt lbl_80070FA8
    lwz r0, 0x4(r8)
    cmplwi r0, 0x8
    beq lbl_80070FEC
    cmplwi r0, 0x9
    beq lbl_80070FEC
    cmplwi r0, 0xa
    bne lbl_80071098
lbl_80070FEC:
    lhz r0, 0x16(r8)
    clrlwi. r0, r0, 31
    beq lbl_80071014
    lwz r0, 0x0(r8)
    slwi r6, r0, 2
    addi r6, r6, 0x18
    lwzx r0, r8, r6
    add r0, r0, r3
    stwx r0, r8, r6
    b lbl_80071098
lbl_80071014:
    lhz r0, 0x14(r8)
    cmplwi r0, 0x0
    beq lbl_80071060
    lwz r9, 0x0(r8)
    slwi r7, r9, 2
    b lbl_80071044
lbl_8007102C:
    addi r6, r7, 0x18
    addi r7, r7, 0x4
    lwzx r0, r8, r6
    addi r9, r9, 0x1
    add r0, r0, r3
    stwx r0, r8, r6
lbl_80071044:
    lwz r8, 0x4(r4)
    lwz r6, 0x0(r8)
    lhz r0, 0x14(r8)
    add r0, r6, r0
    cmplw r9, r0
    blt lbl_8007102C
    b lbl_80071098
lbl_80071060:
    lwz r9, 0x0(r8)
    slwi r7, r9, 2
    b lbl_80071084
lbl_8007106C:
    addi r6, r7, 0x18
    addi r7, r7, 0x4
    lwzx r0, r8, r6
    addi r9, r9, 0x1
    add r0, r0, r3
    stwx r0, r8, r6
lbl_80071084:
    lwz r8, 0x4(r4)
    lwz r0, 0x0(r8)
    slwi r0, r0, 1
    cmplw r9, r0
    blt lbl_8007106C
lbl_80071098:
    addi r4, r4, 0x4
    addi r5, r5, 0x1
lbl_800710A0:
    lwz r0, 0x0(r3)
    cmplw r5, r0
    blt lbl_80070F9C
    blr
}

asm void* fn_800710B0(char* path, u32 flags) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    ori r4, r4, 0x8
    stw r0, 0x14(r1)
    bl LoadObj
    cmplwi r3, 0x0
    bne lbl_800710D4
    li r3, 0x0
    b lbl_800710D8
lbl_800710D4:
    lwz r3, 0x38(r3)
lbl_800710D8:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800710E8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r3, 0x0
    stw r0, 0x14(r1)
    bgt lbl_80071104
    li r3, 0x0
    b lbl_8007111C
lbl_80071104:
    lis r6, lbl_8020A898@ha
    slwi r0, r3, 2
    addi r3, r6, lbl_8020A898@l
    add r3, r3, r0
    lwz r3, -0x4(r3)
    bl SEQ_ReqLoadPrev__FPcii
lbl_8007111C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8007112C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r26, r3
    lwz r28, 0x104(r3)
    lwz r29, 0x3c(r3)
    cmplwi r28, 0x0
    beq lbl_800711A8
    lfs f0, lbl_80279110(r2)
    li r31, 0x6e
    stfs f0, lbl_802770E4(r13)
    lwz r0, 0x38(r26)
    cmpwi r0, 0x6e
    bge lbl_8007116C
    mr r31, r0
lbl_8007116C:
    mr r30, r28
    li r27, 0x0
    b lbl_800711A0
lbl_80071178:
    lwz r0, 0x4(r30)
    clrlwi. r0, r0, 31
    beq lbl_80071198
    mr r3, r26
    mr r4, r28
    mr r5, r29
    mr r6, r27
    bl fn_80071258
lbl_80071198:
    addi r30, r30, 0xa4
    addi r27, r27, 0x1
lbl_800711A0:
    cmpw r27, r31
    blt lbl_80071178
lbl_800711A8:
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800711BC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r27, r3
    lwz r0, 0x104(r3)
    lwz r30, 0x3c(r3)
    cmplwi r0, 0x0
    beq lbl_80071244
    mr r29, r0
    beq lbl_80071244
    lfs f0, lbl_80279110(r2)
    li r4, 0x1
    stfs f0, lbl_802770E4(r13)
    bl fn_800733C0
    addi r31, r29, 0x4678
    li r28, 0x6e
    b lbl_8007122C
lbl_80071204:
    lwz r0, 0x4(r31)
    clrlwi. r0, r0, 31
    beq lbl_80071224
    mr r3, r27
    mr r4, r29
    mr r5, r30
    mr r6, r28
    bl fn_80071258
lbl_80071224:
    addi r31, r31, 0xa4
    addi r28, r28, 0x1
lbl_8007122C:
    lwz r0, 0x38(r27)
    cmpw r28, r0
    blt lbl_80071204
    mr r3, r27
    li r4, 0x0
    bl fn_800733C0
lbl_80071244:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80071258() {
    nofralloc
    stwu r1, -0xa50(r1)
    mflr r0
    stw r0, 0xa54(r1)
    stmw r25, 0xa34(r1)
    mr. r26, r4
    mr r25, r3
    mr r27, r5
    mr r28, r6
    beq lbl_80071690
    mulli r0, r28, 0xa4
    add r31, r26, r0
    lwz r0, 0x4(r31)
    mulli r3, r28, 0xb4
    lwz r30, 0xc(r31)
    rlwinm. r0, r0, 0, 18, 18
    add r29, r27, r3
    beq lbl_8007131C
    addi r3, r31, 0x14
    bl fn_80088348
    addi r3, r29, 0x24
    bl fn_80088348
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_800712D0
    lfs f1, lbl_80279114(r2)
    lfs f0, lbl_80279110(r2)
    stfs f1, 0x14(r29)
    stfs f1, 0x18(r29)
    stfs f1, 0x1c(r29)
    stfs f0, 0x20(r29)
lbl_800712D0:
    lwz r3, 0xa8(r29)
    bl fn_80087B40
    mr r4, r3
    mr r3, r31
    bl fn_80076AAC
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 6, 6
    beq lbl_80071310
    lwz r3, 0x8(r31)
    cmplwi r3, 0x0
    beq lbl_80071310
    lfd f1, lbl_80279118(r2)
    lfs f0, 0x4(r3)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x8(r29)
lbl_80071310:
    lwz r0, 0x4(r31)
    rlwinm r0, r0, 0, 19, 17
    stw r0, 0x4(r31)
lbl_8007131C:
    lwz r3, 0x4(r31)
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_800714C4
    rlwinm. r0, r3, 0, 29, 29
    bne lbl_8007149C
    lwz r0, 0x0(r29)
    clrlwi. r0, r0, 31
    beq lbl_8007147C
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_8007147C
    lis r3, lbl_8020A878@ha
    lfsu f0, lbl_8020A878@l(r3)
    lfs f5, 0x14(r31)
    lfs f9, lbl_80279120(r2)
    fsubs f3, f0, f5
    lfs f2, 0x4(r3)
    lfs f0, 0x18(r31)
    lfs f1, 0x8(r3)
    fsubs f2, f2, f0
    lfs f0, 0x1c(r31)
    fmuls f4, f3, f9
    stfs f3, 0x18(r1)
    fsubs f0, f1, f0
    fmuls f3, f2, f9
    fadds f1, f5, f4
    stfs f2, 0x1c(r1)
    fmuls f2, f0, f9
    stfs f0, 0x20(r1)
    lfd f0, lbl_80279128(r2)
    stfs f1, 0x14(r31)
    lfs f1, 0x18(r31)
    stfs f3, 0x1c(r1)
    fadds f1, f1, f3
    stfs f4, 0x18(r1)
    stfs f1, 0x18(r31)
    lfs f1, 0x1c(r31)
    stfs f2, 0x20(r1)
    fadds f1, f1, f2
    stfs f1, 0x1c(r31)
    lfs f1, 0x0(r3)
    lfs f8, 0x24(r29)
    lfs f3, 0x4(r3)
    fsubs f7, f1, f8
    lfs f1, 0x28(r29)
    lfs f2, 0x8(r3)
    fsubs f6, f3, f1
    lfs f1, 0x2c(r29)
    fmuls f4, f7, f9
    fsubs f5, f2, f1
    stfs f7, 0x18(r1)
    fmuls f3, f6, f9
    fadds f1, f8, f4
    stfs f6, 0x1c(r1)
    fmuls f2, f5, f9
    stfs f5, 0x20(r1)
    stfs f1, 0x24(r29)
    lfs f1, 0x28(r29)
    stfs f2, 0x20(r1)
    fadds f1, f1, f3
    stfs f4, 0x18(r1)
    stfs f1, 0x28(r29)
    lfs f1, 0x2c(r29)
    stfs f3, 0x1c(r1)
    fadds f1, f1, f2
    stfs f1, 0x2c(r29)
    lfs f2, 0x2c(r29)
    lfs f1, 0x28(r29)
    fabs f2, f2
    fabs f1, f1
    fadd f1, f1, f2
    fcmpo cr0, f1, f0
    bge lbl_800714B8
    lha r3, 0x6a(r31)
    extsh. r0, r3
    beq lbl_8007146C
    mulli r0, r3, 0xa4
    add r3, r26, r0
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_800714B8
    lwz r0, 0x4(r31)
    rlwinm r0, r0, 0, 20, 18
    stw r0, 0x4(r31)
    b lbl_800714B8
lbl_8007146C:
    lwz r0, 0x4(r31)
    rlwinm r0, r0, 0, 20, 18
    stw r0, 0x4(r31)
    b lbl_800714B8
lbl_8007147C:
    mr r3, r25
    mr r4, r26
    mr r5, r27
    mr r6, r28
    addi r7, r1, 0x28
    li r8, 0x0
    bl fn_80077014
    b lbl_800714B8
lbl_8007149C:
    mr r3, r25
    mr r4, r26
    mr r5, r27
    mr r6, r28
    addi r7, r1, 0x28
    li r8, 0x0
    bl fn_80077014
lbl_800714B8:
    lwz r0, 0x0(r29)
    ori r0, r0, 0x1c0
    stw r0, 0x0(r29)
lbl_800714C4:
    lwz r0, 0x0(r29)
    clrlwi. r0, r0, 31
    beq lbl_80071690
    lwz r3, 0x4(r31)
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_80071690
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_800715EC
    lis r3, lbl_8020A878@ha
    lfsu f0, lbl_8020A878@l(r3)
    lfs f5, 0x14(r31)
    lfs f9, lbl_80279120(r2)
    fsubs f3, f0, f5
    lfs f2, 0x4(r3)
    lfs f0, 0x18(r31)
    lfs f1, 0x8(r3)
    fsubs f2, f2, f0
    lfs f0, 0x1c(r31)
    fmuls f4, f3, f9
    stfs f3, 0x8(r1)
    fsubs f0, f1, f0
    fmuls f3, f2, f9
    fadds f1, f5, f4
    stfs f2, 0xc(r1)
    fmuls f2, f0, f9
    stfs f0, 0x10(r1)
    lfd f0, lbl_80279128(r2)
    stfs f1, 0x14(r31)
    lfs f1, 0x18(r31)
    stfs f3, 0xc(r1)
    fadds f1, f1, f3
    stfs f4, 0x8(r1)
    stfs f1, 0x18(r31)
    lfs f1, 0x1c(r31)
    stfs f2, 0x10(r1)
    fadds f1, f1, f2
    stfs f1, 0x1c(r31)
    lfs f1, 0x0(r3)
    lfs f8, 0x24(r29)
    lfs f3, 0x4(r3)
    fsubs f7, f1, f8
    lfs f1, 0x28(r29)
    lfs f2, 0x8(r3)
    fsubs f6, f3, f1
    lfs f1, 0x2c(r29)
    fmuls f4, f7, f9
    fsubs f5, f2, f1
    stfs f7, 0x8(r1)
    fmuls f3, f6, f9
    fadds f1, f8, f4
    stfs f6, 0xc(r1)
    fmuls f2, f5, f9
    stfs f5, 0x10(r1)
    stfs f1, 0x24(r29)
    lfs f1, 0x28(r29)
    stfs f2, 0x10(r1)
    fadds f1, f1, f3
    stfs f4, 0x8(r1)
    stfs f1, 0x28(r29)
    lfs f1, 0x2c(r29)
    stfs f3, 0xc(r1)
    fadds f1, f1, f2
    stfs f1, 0x2c(r29)
    lfs f2, 0x2c(r29)
    lfs f1, 0x28(r29)
    fabs f2, f2
    fabs f1, f1
    fadd f1, f1, f2
    fcmpo cr0, f1, f0
    bge lbl_80071690
    lwz r0, 0x4(r31)
    rlwinm r0, r0, 0, 20, 18
    stw r0, 0x4(r31)
    b lbl_80071690
lbl_800715EC:
    andi. r0, r3, 0x802
    beq lbl_80071658
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_80071634
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 6, 7
    beq lbl_80071610
    addi r3, r31, 0x34
    bl fn_80088348
lbl_80071610:
    addi r3, r31, 0x24
    bl fn_80088364
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_80071634
    lwz r3, 0xa8(r29)
    lwz r0, 0x14(r3)
    oris r0, r0, 0x380
    stw r0, 0x14(r3)
lbl_80071634:
    lwz r3, 0xa8(r29)
    bl fn_80087B40
    mr r4, r3
    mr r3, r31
    bl fn_80076AAC
    lwz r3, 0x4(r31)
    li r0, -0x803
    and r0, r3, r0
    stw r0, 0x4(r31)
lbl_80071658:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_8007167C
    mr r3, r25
    mr r4, r26
    mr r5, r27
    mr r6, r28
    bl fn_80073938
    b lbl_80071690
lbl_8007167C:
    mr r3, r25
    mr r4, r26
    mr r5, r27
    mr r6, r28
    bl fn_800716A4
lbl_80071690:
    lmw r25, 0xa34(r1)
    lwz r0, 0xa54(r1)
    mtlr r0
    addi r1, r1, 0xa50
    blr
}

asm void fn_800716A4() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stmw r24, 0x20(r1)
    mr r27, r6
    mr r24, r3
    mr r26, r5
    mulli r0, r27, 0xb4
    mr r25, r4
    mulli r3, r27, 0xa4
    add r28, r26, r0
    add r30, r25, r3
    lwz r0, 0x0(r28)
    lwz r29, 0xc(r30)
    ori r0, r0, 0x1c0
    stw r0, 0x0(r28)
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 6, 7
    beq lbl_800719DC
    lha r0, 0x20(r29)
    mr r3, r30
    mulli r0, r0, 0xb4
    add r4, r26, r0
    bl fn_80072038
    lis r3, lbl_8022342C@ha
    lis r4, lbl_8020A878@ha
    addi r6, r3, lbl_8022342C@l
    addi r5, r4, lbl_8020A878@l
    addi r3, r1, 0x8
    addi r4, r6, 0x990
    bl fn_80087F84
    lis r3, lbl_8022342C@ha
    lfs f3, 0xc(r29)
    addi r4, r3, lbl_8022342C@l
    lfs f2, 0x8(r1)
    addi r24, r4, 0xb60
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f5, f2, f3
    fmuls f4, f1, f3
    lfs f2, 0xb60(r4)
    fmuls f3, f0, f3
    lfs f1, 0xb64(r4)
    lfs f0, 0xb68(r4)
    fadds f2, f2, f5
    fadds f1, f1, f4
    stfs f5, 0x8(r1)
    fadds f0, f0, f3
    mr r3, r24
    stfs f4, 0xc(r1)
    mr r5, r24
    stfs f3, 0x10(r1)
    addi r4, r4, 0x9c0
    stfs f2, 0x0(r24)
    stfs f1, 0x4(r24)
    stfs f0, 0x8(r24)
    bl fn_80087F84
    mr r3, r24
    mr r4, r24
    li r5, 0x78
    bl fn_80087D6C
    mr r3, r24
    mr r5, r24
    li r4, 0x2
    bl fn_80088130
    lfs f0, 0x4(r28)
    lfs f1, lbl_80279130(r2)
    fmuls f0, f0, f1
    stfs f0, 0x4(r28)
    lfs f0, 0x8(r28)
    fmuls f0, f0, f1
    stfs f0, 0x8(r28)
    lfs f0, 0xc(r28)
    fmuls f0, f0, f1
    stfs f0, 0xc(r28)
    lfs f1, 0x0(r24)
    lfs f0, 0x34(r30)
    lfs f2, 0x4(r24)
    fsubs f4, f1, f0
    lfs f1, 0x8(r24)
    stfs f4, 0x0(r24)
    lfs f0, 0x38(r30)
    fsubs f3, f2, f0
    stfs f3, 0x4(r24)
    lfs f0, 0x3c(r30)
    fsubs f0, f1, f0
    stfs f0, 0x8(r24)
    lfs f5, 0x14(r29)
    fmuls f2, f4, f5
    fmuls f1, f3, f5
    fmuls f0, f0, f5
    stfs f2, 0x0(r24)
    stfs f1, 0x4(r24)
    stfs f0, 0x8(r24)
    lfs f0, 0x24(r30)
    fadds f0, f0, f2
    stfs f0, 0x24(r30)
    lfs f1, 0x28(r30)
    lfs f0, 0x4(r24)
    fadds f0, f1, f0
    stfs f0, 0x28(r30)
    lfs f1, 0x2c(r30)
    lfs f0, 0x8(r24)
    fadds f0, f1, f0
    stfs f0, 0x2c(r30)
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_80071874
    lfs f2, 0x10(r29)
    lfs f0, lbl_80279110(r2)
    fcmpu cr0, f2, f0
    beq lbl_80071874
    fneg f1, f2
    addi r3, r30, 0x24
    mr r4, r3
    bl fn_800881A0
lbl_80071874:
    lfs f0, 0x24(r30)
    lfs f1, lbl_80279134(r2)
    fmuls f0, f0, f1
    stfs f0, 0x24(r30)
    lfs f0, 0x28(r30)
    fmuls f0, f0, f1
    stfs f0, 0x28(r30)
    lfs f0, 0x2c(r30)
    fmuls f0, f0, f1
    stfs f0, 0x2c(r30)
    lfs f1, 0x34(r30)
    lfs f0, 0x24(r30)
    fadds f0, f1, f0
    stfs f0, 0x34(r30)
    lfs f1, 0x38(r30)
    lfs f0, 0x28(r30)
    fadds f0, f1, f0
    stfs f0, 0x38(r30)
    lfs f1, 0x3c(r30)
    lfs f0, 0x2c(r30)
    fadds f0, f1, f0
    stfs f0, 0x3c(r30)
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 6, 6
    beq lbl_80071904
    lfs f0, 0x3c(r30)
    lfs f1, 0x38(r30)
    fabs f2, f0
    lfs f0, 0x10(r29)
    fabs f1, f1
    fadd f1, f1, f2
    fcmpo cr0, f1, f0
    bge lbl_80071900
    li r31, 0x1
    b lbl_80071904
lbl_80071900:
    li r31, 0x0
lbl_80071904:
    lfs f1, lbl_80279110(r2)
    lfs f0, lbl_80279114(r2)
    stfs f1, 0x24(r30)
    stfs f0, 0x34(r30)
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 6, 6
    beq lbl_80071998
    cmpwi r31, 0x0
    beq lbl_8007196C
    lfd f4, lbl_80279118(r2)
    addi r3, r28, 0x4
    lfs f2, 0x38(r30)
    mr r4, r3
    lfs f0, 0x8(r28)
    lfs f1, lbl_80279138(r2)
    fmadd f0, f4, f2, f0
    lfs f2, lbl_8027913C(r2)
    frsp f0, f0
    stfs f0, 0x8(r28)
    lfs f3, 0x3c(r30)
    lfs f0, 0xc(r28)
    fmadd f0, f4, f3, f0
    frsp f0, f0
    stfs f0, 0xc(r28)
    bl fn_800881A0
    b lbl_80071CE8
lbl_8007196C:
    lfs f0, 0x24(r30)
    lfs f1, lbl_80279130(r2)
    fmuls f0, f0, f1
    stfs f0, 0x24(r30)
    lfs f0, 0x28(r30)
    fmuls f0, f0, f1
    stfs f0, 0x28(r30)
    lfs f0, 0x2c(r30)
    fmuls f0, f0, f1
    stfs f0, 0x2c(r30)
    b lbl_80071CE8
lbl_80071998:
    lfd f4, lbl_80279118(r2)
    addi r3, r28, 0x4
    lfs f2, 0x38(r30)
    mr r4, r3
    lfs f0, 0x8(r28)
    lfs f1, lbl_80279138(r2)
    fmadd f0, f4, f2, f0
    lfs f2, lbl_8027913C(r2)
    frsp f0, f0
    stfs f0, 0x8(r28)
    lfs f3, 0x3c(r30)
    lfs f0, 0xc(r28)
    fmadd f0, f4, f3, f0
    frsp f0, f0
    stfs f0, 0xc(r28)
    bl fn_800881A0
    b lbl_80071CE8
lbl_800719DC:
    mr r3, r30
    mr r4, r28
    bl fn_80072038
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_80071A10
    lis r3, lbl_8022342C@ha
    lfs f0, 0x4(r29)
    addi r3, r3, lbl_8022342C@l
    lfs f1, 0xb64(r3)
    fadds f0, f1, f0
    stfs f0, 0xb64(r3)
    b lbl_80071A28
lbl_80071A10:
    lis r3, lbl_8022342C@ha
    lfs f0, 0x4(r29)
    addi r3, r3, lbl_8022342C@l
    lfs f1, 0xb64(r3)
    fsubs f0, f1, f0
    stfs f0, 0xb64(r3)
lbl_80071A28:
    lis r4, lbl_8022342C@ha
    mr r3, r30
    addi r5, r4, lbl_8022342C@l
    mr r4, r28
    addi r31, r5, 0xb60
    mr r5, r27
    mr r6, r31
    bl fn_800754A8
    mr r3, r30
    mr r4, r26
    mr r5, r27
    bl fn_80075364
    mr r3, r24
    mr r4, r30
    mr r5, r26
    mr r6, r31
    li r7, 0x0
    bl fn_80074A14
    lis r3, lbl_8022342C@ha
    lis r4, lbl_8020A878@ha
    addi r6, r3, lbl_8022342C@l
    addi r5, r4, lbl_8020A878@l
    addi r3, r1, 0x8
    addi r4, r6, 0x990
    bl fn_80087F84
    lwz r0, 0x4(r30)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_80071AF4
    lfs f1, 0x0(r31)
    lis r3, lbl_8022342C@ha
    lfs f0, 0x8(r1)
    addi r4, r3, lbl_8022342C@l
    lfs f3, 0x4(r31)
    mr r3, r31
    lfs f2, 0xc(r1)
    fadds f4, f1, f0
    lfs f1, 0x8(r31)
    mr r5, r31
    lfs f0, 0x10(r1)
    fadds f2, f3, f2
    stfs f4, 0x0(r31)
    fadds f0, f1, f0
    addi r4, r4, 0x9c0
    stfs f2, 0x4(r31)
    stfs f0, 0x8(r31)
    bl fn_80087F84
    mr r3, r31
    mr r4, r31
    li r5, 0x78
    bl fn_80087D6C
    b lbl_80071B68
lbl_80071AF4:
    lfs f3, 0xc(r29)
    lis r3, lbl_8022342C@ha
    lfs f2, 0x8(r1)
    addi r4, r3, lbl_8022342C@l
    lfs f1, 0xc(r1)
    mr r3, r31
    lfs f0, 0x10(r1)
    fmuls f5, f2, f3
    fmuls f4, f1, f3
    lfs f2, 0x0(r31)
    fmuls f3, f0, f3
    lfs f1, 0x4(r31)
    lfs f0, 0x8(r31)
    fadds f2, f2, f5
    fadds f1, f1, f4
    stfs f5, 0x8(r1)
    fadds f0, f0, f3
    mr r5, r31
    stfs f4, 0xc(r1)
    addi r4, r4, 0x9c0
    stfs f3, 0x10(r1)
    stfs f2, 0x0(r31)
    stfs f1, 0x4(r31)
    stfs f0, 0x8(r31)
    bl fn_80087F84
    mr r3, r31
    mr r4, r31
    li r5, 0x78
    bl fn_80087D6C
lbl_80071B68:
    mr r3, r25
    mr r4, r26
    mr r5, r27
    mr r6, r31
    bl fn_80071D10
    mr r3, r30
    mr r4, r26
    mr r5, r27
    mr r6, r31
    li r7, 0x0
    bl fn_80073F1C
    lwz r3, 0xa8(r28)
    bl fn_80087B40
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    addi r24, r4, 0xa50
    mr r4, r24
    bl PSMTXCopy
    lwz r3, 0xa8(r28)
    bl fn_80087B40
    mr r4, r3
    addi r3, r30, 0x14
    bl fn_80075C84
    mr r3, r30
    mr r4, r28
    mr r5, r31
    bl fn_8007483C
    lwz r3, 0x4(r30)
    rlwinm. r0, r3, 0, 25, 25
    beq lbl_80071C58
    lfs f0, 0x0(r31)
    lfs f6, 0x24(r28)
    lfs f4, 0x4(r31)
    fsubs f0, f0, f6
    lfs f3, lbl_80279140(r2)
    lfs f5, 0x8(r31)
    stfs f0, 0x8(r1)
    fmuls f2, f0, f3
    lfs f1, 0x28(r28)
    fadds f0, f6, f2
    fsubs f1, f4, f1
    stfs f1, 0xc(r1)
    fmuls f1, f1, f3
    lfs f4, 0x2c(r28)
    fsubs f4, f5, f4
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    fmuls f1, f4, f3
    stfs f4, 0x10(r1)
    stfs f1, 0x10(r1)
    stfs f0, 0x24(r28)
    lfs f1, 0x28(r28)
    lfs f0, 0xc(r1)
    fadds f0, f1, f0
    stfs f0, 0x28(r28)
    lfs f1, 0x2c(r28)
    lfs f0, 0x10(r1)
    fadds f0, f1, f0
    stfs f0, 0x2c(r28)
    b lbl_80071CD4
lbl_80071C58:
    clrrwi. r0, r3, 31
    beq lbl_80071CD4
    lfs f0, 0x14(r30)
    lfs f5, 0x24(r28)
    lfs f3, lbl_80279140(r2)
    fsubs f0, f0, f5
    stfs f0, 0x8(r1)
    fmuls f2, f0, f3
    lfs f4, 0x18(r30)
    lfs f1, 0x28(r28)
    fadds f0, f5, f2
    fsubs f1, f4, f1
    stfs f1, 0xc(r1)
    fmuls f1, f1, f3
    lfs f5, 0x1c(r30)
    lfs f4, 0x2c(r28)
    fsubs f4, f5, f4
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    fmuls f1, f4, f3
    stfs f4, 0x10(r1)
    stfs f1, 0x10(r1)
    stfs f0, 0x24(r28)
    lfs f1, 0x28(r28)
    lfs f0, 0xc(r1)
    fadds f0, f1, f0
    stfs f0, 0x28(r28)
    lfs f1, 0x2c(r28)
    lfs f0, 0x10(r1)
    fadds f0, f1, f0
    stfs f0, 0x2c(r28)
lbl_80071CD4:
    lwz r3, 0xa8(r28)
    bl fn_80087B40
    mr r4, r3
    mr r3, r24
    bl PSMTXCopy
lbl_80071CE8:
    lwz r3, 0xa8(r28)
    bl fn_80087B40
    mr r4, r3
    mr r3, r30
    bl fn_80076AAC
    lmw r24, 0x20(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_80071D10() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    mulli r0, r5, 0xa4
    stmw r26, 0x18(r1)
    mr r29, r3
    add r31, r29, r0
    mr r26, r6
    mulli r3, r5, 0xb4
    addi r30, r26, 0x10
    add r27, r4, r3
    lwz r0, 0x4(r31)
    lwz r28, 0xc(r31)
    oris r0, r0, 0x8000
    stw r0, 0x4(r31)
    lwz r0, 0x0(r28)
    clrlwi r0, r0, 28
    cmplwi r0, 0x1
    bne lbl_80071D70
    addi r3, r31, 0x14
    addi r4, r31, 0x34
    bl fn_800761C4
    lfs f0, lbl_80279110(r2)
    stfs f0, 0x20(r31)
lbl_80071D70:
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_80071DB0
    lfs f1, 0x0(r26)
    lfs f0, 0x14(r31)
    fadds f0, f1, f0
    stfs f0, 0x14(r31)
    lfs f1, 0x4(r26)
    lfs f0, 0x18(r31)
    fadds f0, f1, f0
    stfs f0, 0x18(r31)
    lfs f1, 0x8(r26)
    lfs f0, 0x1c(r31)
    fadds f0, f1, f0
    stfs f0, 0x1c(r31)
    b lbl_80072024
lbl_80071DB0:
    lfs f2, 0x0(r26)
    lfs f0, 0x14(r31)
    lfs f1, lbl_80279140(r2)
    fadds f0, f2, f0
    stfs f0, 0x0(r30)
    lfs f2, 0x4(r26)
    lfs f0, 0x18(r31)
    fadds f0, f2, f0
    stfs f0, 0x4(r30)
    lfs f2, 0x8(r26)
    lfs f0, 0x1c(r31)
    fadds f0, f2, f0
    stfs f0, 0x8(r30)
    lfs f0, 0x0(r30)
    fmuls f0, f0, f1
    stfs f0, 0x0(r30)
    lfs f0, 0x4(r30)
    fmuls f0, f0, f1
    stfs f0, 0x4(r30)
    lfs f0, 0x8(r30)
    fmuls f0, f0, f1
    stfs f0, 0x8(r30)
    lfs f1, 0x0(r30)
    lfs f0, 0x14(r31)
    fsubs f0, f1, f0
    stfs f0, 0x0(r30)
    lfs f1, 0x4(r30)
    lfs f0, 0x18(r31)
    fsubs f0, f1, f0
    stfs f0, 0x4(r30)
    lfs f1, 0x8(r30)
    lfs f0, 0x1c(r31)
    fsubs f0, f1, f0
    stfs f0, 0x8(r30)
    lwz r0, 0x0(r28)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_80071F18
    lfs f1, 0x14(r28)
    lfs f0, 0x0(r30)
    fmuls f0, f0, f1
    stfs f0, 0x0(r30)
    lfs f0, 0x4(r30)
    fmuls f0, f0, f1
    stfs f0, 0x4(r30)
    lfs f0, 0x8(r30)
    fmuls f0, f0, f1
    stfs f0, 0x8(r30)
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_80071E8C
    lfs f1, lbl_80279144(r2)
    mr r3, r30
    lfs f2, lbl_80279148(r2)
    mr r4, r30
    bl fn_800881E4
lbl_80071E8C:
    lfs f2, 0x24(r31)
    lfs f0, 0x0(r30)
    lfs f1, lbl_80279134(r2)
    fadds f0, f2, f0
    stfs f0, 0x24(r31)
    lfs f2, 0x28(r31)
    lfs f0, 0x4(r30)
    fadds f0, f2, f0
    stfs f0, 0x28(r31)
    lfs f2, 0x2c(r31)
    lfs f0, 0x8(r30)
    fadds f0, f2, f0
    stfs f0, 0x2c(r31)
    lfs f0, 0x24(r31)
    fmuls f0, f0, f1
    stfs f0, 0x24(r31)
    lfs f0, 0x28(r31)
    fmuls f0, f0, f1
    stfs f0, 0x28(r31)
    lfs f0, 0x2c(r31)
    fmuls f0, f0, f1
    stfs f0, 0x2c(r31)
    lfs f1, 0x14(r31)
    lfs f0, 0x24(r31)
    fadds f0, f1, f0
    stfs f0, 0x14(r31)
    lfs f1, 0x18(r31)
    lfs f0, 0x28(r31)
    fadds f0, f1, f0
    stfs f0, 0x18(r31)
    lfs f1, 0x1c(r31)
    lfs f0, 0x2c(r31)
    fadds f0, f1, f0
    stfs f0, 0x1c(r31)
    b lbl_80072024
lbl_80071F18:
    lfs f0, 0x0(r30)
    lfs f1, lbl_8027914C(r2)
    fmuls f0, f0, f1
    stfs f0, 0x0(r30)
    lfs f0, 0x4(r30)
    fmuls f0, f0, f1
    stfs f0, 0x4(r30)
    lfs f0, 0x8(r30)
    fmuls f0, f0, f1
    stfs f0, 0x8(r30)
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_80071F60
    lfs f1, lbl_80279144(r2)
    mr r3, r30
    lfs f2, lbl_80279148(r2)
    mr r4, r30
    bl fn_800881E4
lbl_80071F60:
    lfs f1, 0x14(r31)
    lfs f0, 0x0(r30)
    fadds f0, f1, f0
    stfs f0, 0x14(r31)
    lfs f1, 0x18(r31)
    lfs f0, 0x4(r30)
    fadds f0, f1, f0
    stfs f0, 0x18(r31)
    lfs f1, 0x1c(r31)
    lfs f0, 0x8(r30)
    fadds f0, f1, f0
    stfs f0, 0x1c(r31)
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80072024
    lha r0, 0x60(r31)
    lfs f5, 0x24(r27)
    mulli r3, r0, 0xa4
    lfs f1, lbl_80279148(r2)
    lfs f4, 0x28(r27)
    lfs f3, 0x2c(r27)
    addi r4, r3, 0x14
    add r4, r29, r4
    addi r3, r3, 0x14
    lfs f2, 0x0(r4)
    add r3, r29, r3
    lfs f0, 0x4(r4)
    fsubs f6, f5, f2
    lfs f2, 0x8(r4)
    fsubs f5, f4, f0
    lfs f0, 0x0(r3)
    fsubs f4, f3, f2
    fmuls f3, f6, f1
    stfs f6, 0x8(r1)
    fmuls f2, f5, f1
    fmuls f1, f4, f1
    fadds f0, f0, f3
    stfs f5, 0xc(r1)
    stfs f4, 0x10(r1)
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r3)
    stfs f3, 0x8(r1)
    fadds f0, f0, f2
    stfs f2, 0xc(r1)
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r3)
    stfs f1, 0x10(r1)
    fadds f0, f0, f1
    stfs f0, 0x8(r3)
lbl_80072024:
    lmw r26, 0x18(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80072038() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stmw r27, 0x3c(r1)
    mr r30, r3
    mr r27, r4
    lwz r3, 0x50(r3)
    lwz r31, 0xc(r30)
    cmplwi r3, 0x0
    beq lbl_8007207C
    bl fn_80087B40
    lis r5, lbl_8022342C@ha
    addi r4, r27, 0x74
    addi r5, r5, lbl_8022342C@l
    addi r5, r5, 0x990
    bl PSMTXConcat
    b lbl_80072090
lbl_8007207C:
    lis r4, lbl_8022342C@ha
    addi r3, r27, 0x74
    addi r4, r4, lbl_8022342C@l
    addi r4, r4, 0x990
    bl PSMTXCopy
lbl_80072090:
    lis r4, lbl_8022342C@ha
    addi r3, r1, 0x8
    addi r5, r4, lbl_8022342C@l
    addi r29, r5, 0x990
    lfs f10, 0x994(r5)
    lfs f11, 0x990(r5)
    addi r28, r5, 0x9c0
    lfs f9, 0x998(r5)
    mr r4, r28
    lfs f8, 0x9a0(r5)
    lfs f7, 0x9a4(r5)
    lfs f6, 0x9a8(r5)
    lfs f5, 0x9b0(r5)
    lfs f4, 0x9b4(r5)
    lfs f3, 0x9b8(r5)
    lfs f2, 0x99c(r5)
    lfs f1, 0x9ac(r5)
    lfs f0, 0x9bc(r5)
    stfs f11, 0x8(r1)
    stfs f10, 0x18(r1)
    stfs f9, 0x28(r1)
    stfs f8, 0xc(r1)
    stfs f7, 0x1c(r1)
    stfs f6, 0x2c(r1)
    stfs f5, 0x10(r1)
    stfs f4, 0x20(r1)
    stfs f3, 0x30(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x34(r1)
    bl PSMTXCopy
    lis r4, lbl_8022342C@ha
    mr r3, r29
    addi r4, r4, lbl_8022342C@l
    addi r4, r4, 0x9f0
    bl PSMTXCopy
    mr r3, r29
    bl fn_80088100
    mr r3, r28
    bl fn_80088100
    lwz r3, 0xa8(r27)
    bl fn_80087B40
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    addi r28, r4, 0xbe0
    mr r4, r28
    bl maybeLoadBonePosition
    lfs f2, 0x44(r30)
    lis r3, lbl_8022342C@ha
    lfs f0, 0x0(r28)
    addi r3, r3, lbl_8022342C@l
    lfs f1, 0x4(r28)
    fsubs f3, f2, f0
    lfs f0, 0x8(r28)
    stfs f3, 0xbf0(r3)
    lfs f2, 0x48(r30)
    fsubs f5, f2, f1
    stfs f5, 0xbf4(r3)
    lfs f1, 0x4c(r30)
    fsubs f6, f1, f0
    stfs f6, 0xbf8(r3)
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_800721F4
    lfs f2, 0x24(r30)
    lfs f1, lbl_80279150(r2)
    fadds f0, f3, f2
    stfs f0, 0xb60(r3)
    fadds f3, f2, f0
    lfs f4, 0x28(r30)
    fmuls f0, f3, f1
    fadds f2, f5, f4
    stfs f2, 0xb64(r3)
    fadds f2, f4, f2
    lfs f5, 0x2c(r30)
    fadds f4, f6, f5
    stfs f3, 0xb70(r3)
    stfs f2, 0xb74(r3)
    fadds f2, f5, f4
    stfs f4, 0xb68(r3)
    stfs f2, 0xb78(r3)
    stfs f0, 0x24(r30)
    lfs f0, 0xb74(r3)
    fmuls f0, f0, f1
    stfs f0, 0x28(r30)
    lfs f0, 0xb78(r3)
    fmuls f0, f0, f1
    stfs f0, 0x2c(r30)
    b lbl_80072208
lbl_800721F4:
    lfs f0, 0xbfc(r3)
    stfs f3, 0xb60(r3)
    stfs f5, 0xb64(r3)
    stfs f6, 0xb68(r3)
    stfs f0, 0xb6c(r3)
lbl_80072208:
    lfd f1, lbl_80279158(r2)
    lis r3, lbl_8022342C@ha
    lfs f0, 0x8(r31)
    addi r3, r3, lbl_8022342C@l
    lfs f2, 0xb60(r3)
    fmul f3, f1, f0
    lfs f1, 0xb64(r3)
    lfs f0, 0xb68(r3)
    frsp f3, f3
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0xb60(r3)
    stfs f1, 0xb64(r3)
    stfs f0, 0xb68(r3)
    lmw r27, 0x3c(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_80072258() {
    nofralloc
    lwz r0, 0x104(r3)
    cmplwi r0, 0x0
    beqlr
    mr r4, r0
    li r6, 0x0
    b lbl_80072294
lbl_80072270:
    lwz r5, 0x4(r4)
    clrlwi. r0, r5, 31
    beq lbl_8007228C
    andi. r0, r5, 0x4004
    beq lbl_8007228C
    ori r0, r5, 0x2000
    stw r0, 0x4(r4)
lbl_8007228C:
    addi r4, r4, 0xa4
    addi r6, r6, 0x1
lbl_80072294:
    lwz r0, 0x38(r3)
    cmpw r6, r0
    blt lbl_80072270
    blr
}

asm void fn_800722A4() {
    nofralloc
    lwz r0, 0x104(r3)
    cmplwi r0, 0x0
    beqlr
    mr r4, r0
    li r6, 0x0
    b lbl_800722E0
lbl_800722BC:
    lwz r5, 0x4(r4)
    clrlwi. r0, r5, 31
    beq lbl_800722D8
    rlwinm. r0, r5, 0, 29, 29
    beq lbl_800722D8
    ori r0, r5, 0x2
    stw r0, 0x4(r4)
lbl_800722D8:
    addi r4, r4, 0xa4
    addi r6, r6, 0x1
lbl_800722E0:
    lwz r0, 0x38(r3)
    cmpw r6, r0
    blt lbl_800722BC
    blr
}

asm void fn_800722F0(GameModel* m) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    beq lbl_80072374
    lwz r0, 0x104(r31)
    cmplwi r0, 0x0
    beq lbl_80072374
    lwz r3, 0x108(r31)
    cmplwi r3, 0x0
    beq lbl_80072338
    lis r4, lbl_80228F28@ha
    addi r4, r4, lbl_80228F28@l
    addi r4, r4, 0xa8
    bl fn_80067D14
    li r0, 0x0
    stw r0, 0x108(r31)
lbl_80072338:
    lwz r3, 0x10c(r31)
    cmplwi r3, 0x0
    beq lbl_8007235C
    lis r4, lbl_80228F28@ha
    addi r4, r4, lbl_80228F28@l
    addi r4, r4, 0xa8
    bl fn_80067D14
    li r0, 0x0
    stw r0, 0x10c(r31)
lbl_8007235C:
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x104(r31)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stw r0, 0x104(r31)
lbl_80072374:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80072388(GameModel* m) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    beq lbl_800723F4
    lwz r0, 0x104(r31)
    cmplwi r0, 0x0
    bne lbl_800723E8
    lwz r0, 0x38(r31)
    cmpwi r0, 0x0
    beq lbl_800723E0
    mulli r4, r0, 0xa4
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    stw r3, 0x104(r31)
    li r5, 0x0
    lwz r3, 0x104(r31)
    lwz r4, 0x38(r31)
    bl fn_800769B8
    b lbl_800723E8
lbl_800723E0:
    li r0, 0x0
    stw r0, 0x104(r31)
lbl_800723E8:
    li r0, 0x0
    stw r0, 0x10c(r31)
    stw r0, 0x108(r31)
lbl_800723F4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm s32 fn_80072408(GameModel* m, gu32* out, u8* desc, u32 flags, u32 arg4) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stmw r23, 0xc(r1)
    lwz r27, 0x104(r3)
    mr r31, r4
    lwz r28, 0x3c(r3)
    mr r23, r5
    cmplwi r27, 0x0
    mr r26, r6
    mr r24, r7
    beq lbl_80072BB8
    lwz r0, 0x0(r31)
    cmplwi r0, 0x0
    bne lbl_80072BB8
    li r25, 0x0
    li r4, 0x0
lbl_80072454:
    slwi r0, r4, 4
    add r3, r23, r0
    lha r0, 0x4(r3)
    cmpwi r0, 0x0
    blt lbl_800724D8
    lwz r3, 0x0(r3)
    clrlwi r0, r3, 24
    cmpwi r0, 0x22
    beq lbl_800724C0
    bge lbl_80072494
    cmpwi r0, 0x12
    beq lbl_800724B8
    bge lbl_800724CC
    cmpwi r0, 0x2
    beq lbl_800724A0
    b lbl_800724CC
lbl_80072494:
    cmpwi r0, 0x40
    beq lbl_800724C8
    b lbl_800724CC
lbl_800724A0:
    rlwinm. r0, r3, 0, 23, 23
    addi r3, r4, 0x2
    beq lbl_800724B0
    addi r3, r4, 0x1
lbl_800724B0:
    mr r4, r3
    b lbl_800724CC
lbl_800724B8:
    addi r4, r4, 0x1
    b lbl_800724CC
lbl_800724C0:
    addi r4, r4, 0x2
    b lbl_800724CC
lbl_800724C8:
    addi r4, r4, 0x1
lbl_800724CC:
    addi r4, r4, 0x1
    addi r25, r25, 0x1
    b lbl_80072454
lbl_800724D8:
    cmpwi r25, 0x0
    beq lbl_80072BB8
    lis r4, lbl_80228F28@ha
    mr r3, r25
    addi r4, r4, lbl_80228F28@l
    addi r4, r4, 0xa8
    bl fn_80067FBC
    rlwinm. r0, r26, 0, 15, 15
    beq lbl_80072508
    lwz r0, 0x2c(r3)
    oris r0, r0, 0x4000
    stw r0, 0x2c(r3)
lbl_80072508:
    lwz r4, 0x30(r3)
    clrlwi r0, r26, 16
    lfd f31, lbl_80279118(r2)
    rlwinm r30, r26, 0, 12, 12
    or r0, r4, r0
    li r29, 0x0
    stw r0, 0x30(r3)
    stw r3, 0x0(r31)
    lwz r31, 0x3c(r3)
    b lbl_80072BA8
lbl_80072530:
    lha r3, 0x4(r23)
    lwz r0, 0x0(r23)
    mulli r3, r3, 0xa4
    rlwinm. r0, r0, 0, 15, 15
    add r26, r27, r3
    beq lbl_80072554
    lwz r0, 0x4(r26)
    oris r0, r0, 0x2000
    stw r0, 0x4(r26)
lbl_80072554:
    cmplwi r30, 0x0
    bne lbl_80072568
    lwz r0, 0x4(r26)
    oris r0, r0, 0x4000
    stw r0, 0x4(r26)
lbl_80072568:
    lfs f0, 0xc(r23)
    li r0, 0x5
    addi r3, r26, 0x6
    li r4, 0x3
    fmul f0, f31, f0
    frsp f0, f0
    stfs f0, 0x78(r26)
    mtctr r0
lbl_80072588:
    lha r0, 0x5c(r3)
    cmpwi r0, -0x1
    bne lbl_800725A4
    slwi r3, r4, 1
    addi r0, r3, 0x5c
    sthx r29, r26, r0
    b lbl_800725B0
lbl_800725A4:
    addi r3, r3, 0x2
    addi r4, r4, 0x1
    bdnz lbl_80072588
lbl_800725B0:
    cmpwi r4, 0x8
    bne lbl_800725C0
    li r0, 0x0
    stw r0, 0x1(r0)
lbl_800725C0:
    lha r0, 0x4(r23)
    stw r0, 0x8(r31)
    lha r0, 0x4(r23)
    mulli r3, r0, 0xb4
    addi r0, r3, 0xa8
    lwzx r3, r28, r0
    bl fn_80087B40
    mr r4, r3
    stw r4, 0x4(r31)
    lwz r0, 0x0(r23)
    clrlwi r0, r0, 24
    cmpwi r0, 0x12
    beq lbl_800729D0
    bge lbl_80072620
    cmpwi r0, 0x2
    beq lbl_80072710
    bge lbl_80072610
    cmpwi r0, 0x1
    bge lbl_80072850
    b lbl_80072640
lbl_80072610:
    cmpwi r0, 0x10
    beq lbl_80072938
    bge lbl_8007296C
    b lbl_80072640
lbl_80072620:
    cmpwi r0, 0x22
    beq lbl_80072A80
    bge lbl_80072638
    cmpwi r0, 0x21
    bge lbl_80072A2C
    b lbl_80072640
lbl_80072638:
    cmpwi r0, 0x40
    beq lbl_80072B18
lbl_80072640:
    lis r3, 0x1
    lfd f1, lbl_80279160(r2)
    addi r0, r3, 0x8
    lfs f3, lbl_80279110(r2)
    stw r0, 0x0(r31)
    lfs f0, 0x8(r23)
    fmul f0, f1, f0
    stfs f3, 0x20(r31)
    stfs f3, 0x24(r31)
    frsp f0, f0
    stfs f3, 0x28(r31)
    stfs f0, 0x2c(r31)
    lwz r3, 0x0(r23)
    rlwinm. r0, r3, 0, 22, 22
    beq lbl_800726A0
    lwz r0, 0x0(r31)
    mr r3, r4
    addi r4, r31, 0x30
    oris r0, r0, 0x1000
    stw r0, 0x0(r31)
    bl maybeLoadBonePosition
    lfs f0, lbl_80279114(r2)
    stfs f0, 0x3c(r31)
    b lbl_80072B9C
lbl_800726A0:
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_800726DC
    lha r0, 0x6(r23)
    mulli r3, r0, 0xb4
    addi r0, r3, 0xa8
    lwzx r3, r28, r0
    bl fn_80087B40
    stw r3, 0xc(r31)
    lfs f1, lbl_80279110(r2)
    lfs f0, lbl_80279114(r2)
    stfs f1, 0x30(r31)
    stfs f1, 0x34(r31)
    stfs f1, 0x38(r31)
    stfs f0, 0x3c(r31)
    b lbl_80072B9C
lbl_800726DC:
    lwz r0, 0x4(r31)
    lfd f2, lbl_80279118(r2)
    stw r0, 0xc(r31)
    lfs f0, lbl_80279114(r2)
    lfs f1, 0x78(r26)
    fmul f1, f2, f1
    frsp f1, f1
    stfs f1, 0x30(r31)
    stfs f3, 0x34(r31)
    stfs f3, 0x38(r31)
    stfs f0, 0x3c(r31)
    stfs f0, 0x3c(r31)
    b lbl_80072B9C
lbl_80072710:
    lis r3, 0x1
    addi r0, r3, 0x8
    stw r0, 0x0(r31)
    lha r0, 0x6(r23)
    mulli r3, r0, 0xb4
    addi r0, r3, 0xa8
    lwzx r3, r28, r0
    bl fn_80087B40
    stw r3, 0xc(r31)
    lwz r0, 0x0(r23)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_800727C8
    lfd f4, lbl_80279118(r2)
    lfs f0, 0x10(r23)
    lfs f2, 0x14(r23)
    fmul f1, f4, f0
    lfs f3, 0x18(r23)
    lfd f5, lbl_80279160(r2)
    fmul f6, f4, f2
    lfs f2, 0x8(r23)
    lfs f0, lbl_80279114(r2)
    fmul f3, f4, f3
    frsp f1, f1
    fmul f2, f5, f2
    frsp f6, f6
    stfs f1, 0x20(r31)
    frsp f3, f3
    frsp f2, f2
    stfs f6, 0x24(r31)
    stfs f3, 0x28(r31)
    stfs f2, 0x2c(r31)
    lfs f1, 0x10(r23)
    lfs f2, 0x14(r23)
    lfs f3, 0x18(r23)
    fmul f1, f4, f1
    addi r23, r23, 0x10
    fmul f2, f4, f2
    fmul f3, f4, f3
    frsp f1, f1
    frsp f2, f2
    frsp f3, f3
    stfs f1, 0x30(r31)
    stfs f2, 0x34(r31)
    stfs f3, 0x38(r31)
    stfs f0, 0x3c(r31)
    b lbl_80072B9C
lbl_800727C8:
    lfd f4, lbl_80279118(r2)
    lfs f0, 0x10(r23)
    lfs f2, 0x14(r23)
    fmul f1, f4, f0
    lfs f3, 0x18(r23)
    lfd f5, lbl_80279160(r2)
    fmul f6, f4, f2
    lfs f2, 0x8(r23)
    lfs f0, lbl_80279114(r2)
    fmul f3, f4, f3
    frsp f1, f1
    fmul f2, f5, f2
    frsp f6, f6
    stfs f1, 0x20(r31)
    frsp f3, f3
    frsp f2, f2
    stfs f6, 0x24(r31)
    stfs f3, 0x28(r31)
    stfs f2, 0x2c(r31)
    lfs f1, 0x20(r23)
    lfs f2, 0x24(r23)
    lfs f3, 0x28(r23)
    fmul f1, f4, f1
    addi r23, r23, 0x20
    fmul f2, f4, f2
    fmul f3, f4, f3
    frsp f1, f1
    frsp f2, f2
    frsp f3, f3
    stfs f1, 0x30(r31)
    stfs f2, 0x34(r31)
    stfs f3, 0x38(r31)
    stfs f0, 0x3c(r31)
    b lbl_80072B9C
lbl_80072850:
    lis r4, 0x1
    lfd f2, lbl_80279118(r2)
    addi r0, r4, 0x8
    lfd f4, lbl_80279160(r2)
    stw r0, 0x0(r31)
    lfs f1, lbl_80279110(r2)
    lfs f0, 0x78(r26)
    lfs f3, 0x8(r23)
    fmul f0, f2, f0
    fmul f2, f4, f3
    frsp f0, f0
    frsp f2, f2
    stfs f0, 0x20(r31)
    stfs f1, 0x24(r31)
    stfs f1, 0x28(r31)
    stfs f2, 0x2c(r31)
    lwz r4, 0x0(r23)
    rlwinm. r0, r4, 0, 22, 22
    beq lbl_800728BC
    lwz r0, 0x0(r31)
    addi r4, r31, 0x30
    oris r0, r0, 0x1000
    stw r0, 0x0(r31)
    bl maybeLoadBonePosition
    lfs f0, lbl_80279114(r2)
    stfs f0, 0x3c(r31)
    b lbl_80072B9C
lbl_800728BC:
    rlwinm. r0, r4, 0, 23, 23
    beq lbl_80072918
    lha r0, 0x6(r23)
    mulli r3, r0, 0xb4
    addi r0, r3, 0xa8
    lwzx r3, r28, r0
    bl fn_80087B40
    stw r3, 0xc(r31)
    lfd f3, lbl_80279118(r2)
    lha r0, 0x6(r23)
    lfs f1, lbl_80279110(r2)
    mulli r3, r0, 0xa4
    lfs f0, lbl_80279114(r2)
    addi r0, r3, 0x78
    lfsx f2, r27, r0
    fmul f2, f3, f2
    frsp f2, f2
    stfs f2, 0x30(r31)
    stfs f1, 0x34(r31)
    stfs f1, 0x38(r31)
    stfs f0, 0x3c(r31)
    stfs f0, 0x3c(r31)
    b lbl_80072B9C
lbl_80072918:
    lwz r0, 0x4(r31)
    lfs f0, lbl_80279114(r2)
    stw r0, 0xc(r31)
    stfs f1, 0x30(r31)
    stfs f1, 0x34(r31)
    stfs f1, 0x38(r31)
    stfs f0, 0x3c(r31)
    b lbl_80072B9C
lbl_80072938:
    lis r3, 0x1
    lfd f2, lbl_80279160(r2)
    addi r0, r3, 0x4
    lfs f0, lbl_80279110(r2)
    stw r0, 0x0(r31)
    lfs f1, 0x8(r23)
    fmul f1, f2, f1
    stfs f0, 0x20(r31)
    stfs f0, 0x24(r31)
    frsp f1, f1
    stfs f0, 0x28(r31)
    stfs f1, 0x2c(r31)
    b lbl_80072B9C
lbl_8007296C:
    lis r3, 0x1
    lfd f2, lbl_80279118(r2)
    addi r0, r3, 0x4
    lfd f4, lbl_80279160(r2)
    stw r0, 0x0(r31)
    cmplwi r24, 0x0
    lfs f1, lbl_80279110(r2)
    lfs f0, 0x78(r26)
    lfs f3, 0x8(r23)
    fmul f0, f2, f0
    fmul f3, f4, f3
    frsp f0, f0
    frsp f3, f3
    stfs f0, 0x20(r31)
    stfs f1, 0x24(r31)
    stfs f1, 0x28(r31)
    stfs f3, 0x2c(r31)
    bne lbl_80072B9C
    lfs f0, 0x78(r26)
    fmul f0, f2, f0
    frsp f0, f0
    stfs f0, 0x84(r26)
    stfs f1, 0x88(r26)
    stfs f1, 0x8c(r26)
    b lbl_80072B9C
lbl_800729D0:
    lis r3, 0x1
    lfd f3, lbl_80279118(r2)
    addi r0, r3, 0x4
    lfd f5, lbl_80279160(r2)
    stw r0, 0x0(r31)
    lfs f0, 0x10(r23)
    lfs f1, 0x14(r23)
    fmul f0, f3, f0
    lfs f2, 0x18(r23)
    lfs f4, 0x8(r23)
    addi r23, r23, 0x10
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    fmul f3, f5, f4
    frsp f1, f1
    stfs f0, 0x20(r31)
    frsp f2, f2
    frsp f3, f3
    stfs f1, 0x24(r31)
    stfs f2, 0x28(r31)
    stfs f3, 0x2c(r31)
    b lbl_80072B9C
lbl_80072A2C:
    lis r3, 0x3f
    lfd f2, lbl_80279160(r2)
    addi r0, r3, 0x10
    lfs f1, lbl_80279110(r2)
    stw r0, 0x0(r31)
    lfs f0, 0x8(r23)
    fmul f0, f2, f0
    fneg f0, f0
    frsp f0, f0
    stfs f0, 0x20(r31)
    stfs f0, 0x24(r31)
    stfs f0, 0x28(r31)
    stfs f1, 0x2c(r31)
    lfs f0, 0x8(r23)
    fmul f0, f2, f0
    frsp f0, f0
    stfs f0, 0x30(r31)
    stfs f0, 0x34(r31)
    stfs f0, 0x38(r31)
    stfs f1, 0x3c(r31)
    b lbl_80072B9C
lbl_80072A80:
    lis r3, 0x3f
    lfd f4, lbl_80279118(r2)
    addi r0, r3, 0x10
    stw r0, 0x0(r31)
    lfs f0, 0x10(r23)
    lfs f1, 0x14(r23)
    fmul f0, f4, f0
    lfs f2, 0x18(r23)
    lfs f3, 0x1c(r23)
    fmul f1, f4, f1
    fmul f2, f4, f2
    frsp f0, f0
    fmul f3, f4, f3
    frsp f1, f1
    stfs f0, 0x20(r31)
    frsp f2, f2
    frsp f3, f3
    stfs f1, 0x24(r31)
    stfs f2, 0x28(r31)
    stfs f3, 0x2c(r31)
    lfs f0, 0x20(r23)
    lfs f1, 0x24(r23)
    fmul f0, f4, f0
    lfs f2, 0x28(r23)
    lfs f3, 0x2c(r23)
    addi r23, r23, 0x20
    fmul f1, f4, f1
    fmul f2, f4, f2
    frsp f0, f0
    fmul f3, f4, f3
    frsp f1, f1
    stfs f0, 0x30(r31)
    frsp f2, f2
    frsp f3, f3
    stfs f1, 0x34(r31)
    stfs f2, 0x38(r31)
    stfs f3, 0x3c(r31)
    b lbl_80072B9C
lbl_80072B18:
    li r0, 0x200
    stw r0, 0x0(r31)
    lha r0, 0x6(r23)
    mulli r3, r0, 0xb4
    addi r0, r3, 0xa8
    lwzx r3, r28, r0
    bl fn_80087B40
    stw r3, 0xc(r31)
    lfd f3, lbl_80279118(r2)
    lfs f0, 0x10(r23)
    lfs f1, 0x14(r23)
    fmul f2, f3, f0
    lfs f0, 0x18(r23)
    lfs f4, 0x8(r23)
    addi r23, r23, 0x10
    fmul f6, f3, f1
    lfd f5, lbl_80279160(r2)
    fmul f3, f3, f0
    lfs f1, lbl_80279110(r2)
    lfs f0, lbl_80279114(r2)
    frsp f2, f2
    fmul f4, f5, f4
    frsp f6, f6
    stfs f2, 0x20(r31)
    frsp f3, f3
    frsp f4, f4
    stfs f6, 0x24(r31)
    stfs f3, 0x28(r31)
    stfs f4, 0x2c(r31)
    stfs f1, 0x30(r31)
    stfs f1, 0x34(r31)
    stfs f1, 0x38(r31)
    stfs f0, 0x3c(r31)
lbl_80072B9C:
    addi r23, r23, 0x10
    addi r31, r31, 0x40
    addi r29, r29, 0x1
lbl_80072BA8:
    cmpw r29, r25
    blt lbl_80072530
    mr r3, r25
    b lbl_80072BBC
lbl_80072BB8:
    li r3, 0x0
lbl_80072BBC:
    psq_l f31, 0x38(r1), 0, 0
    lfd f31, 0x30(r1)
    lmw r23, 0xc(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_80072BD8() {
    nofralloc
    lwz r4, 0x104(r3)
    lwz r5, 0x3c(r3)
    cmplwi r4, 0x0
    lwz r6, 0x38(r3)
    beqlr
    subi r0, r6, 0x6e
    addi r3, r5, 0x4d58
    addi r4, r4, 0x4678
    li r5, 0x6e
    mtctr r0
    cmpwi r6, 0x6e
    blelr
lbl_80072C08:
    lwz r0, 0x4(r4)
    cmpwi r5, 0x64
    oris r0, r0, 0x4000
    stw r0, 0x4(r4)
    beq lbl_80072C30
    cmpwi r5, 0x9c
    beq lbl_80072C30
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
lbl_80072C30:
    addi r3, r3, 0xb4
    addi r4, r4, 0xa4
    addi r5, r5, 0x1
    bdnz lbl_80072C08
    blr
}

asm void fn_80072C44() {
    nofralloc
    lwz r6, 0x104(r3)
    cmplwi r6, 0x0
    beqlr
    mulli r0, r4, 0xa4
    addi r3, r5, 0x1
    cmpw r4, r5
    subf r3, r4, r3
    add r4, r6, r0
    bgtlr
    srwi. r0, r3, 3
    mtctr r0
    beq lbl_80072CE4
lbl_80072C74:
    lwz r0, 0x4(r4)
    oris r0, r0, 0x4000
    stw r0, 0x4(r4)
    lwz r0, 0xa8(r4)
    oris r0, r0, 0x4000
    stw r0, 0xa8(r4)
    lwz r0, 0x14c(r4)
    oris r0, r0, 0x4000
    stw r0, 0x14c(r4)
    lwz r0, 0x1f0(r4)
    oris r0, r0, 0x4000
    stw r0, 0x1f0(r4)
    lwz r0, 0x294(r4)
    oris r0, r0, 0x4000
    stw r0, 0x294(r4)
    lwz r0, 0x338(r4)
    oris r0, r0, 0x4000
    stw r0, 0x338(r4)
    lwz r0, 0x3dc(r4)
    oris r0, r0, 0x4000
    stw r0, 0x3dc(r4)
    lwz r0, 0x480(r4)
    oris r0, r0, 0x4000
    stw r0, 0x480(r4)
    addi r4, r4, 0x520
    bdnz lbl_80072C74
    andi. r3, r3, 0x7
    beqlr
lbl_80072CE4:
    mtctr r3
lbl_80072CE8:
    lwz r0, 0x4(r4)
    oris r0, r0, 0x4000
    stw r0, 0x4(r4)
    addi r4, r4, 0xa4
    bdnz lbl_80072CE8
    blr
}

asm void fn_80072D00() {
    nofralloc
    lwz r6, 0x104(r3)
    cmplwi r6, 0x0
    beqlr
    mulli r0, r4, 0xa4
    addi r3, r5, 0x1
    cmpw r4, r5
    subf r3, r4, r3
    add r4, r6, r0
    bgtlr
    srwi. r0, r3, 3
    mtctr r0
    beq lbl_80072DA0
lbl_80072D30:
    lwz r0, 0x4(r4)
    rlwinm r0, r0, 0, 2, 0
    stw r0, 0x4(r4)
    lwz r0, 0xa8(r4)
    rlwinm r0, r0, 0, 2, 0
    stw r0, 0xa8(r4)
    lwz r0, 0x14c(r4)
    rlwinm r0, r0, 0, 2, 0
    stw r0, 0x14c(r4)
    lwz r0, 0x1f0(r4)
    rlwinm r0, r0, 0, 2, 0
    stw r0, 0x1f0(r4)
    lwz r0, 0x294(r4)
    rlwinm r0, r0, 0, 2, 0
    stw r0, 0x294(r4)
    lwz r0, 0x338(r4)
    rlwinm r0, r0, 0, 2, 0
    stw r0, 0x338(r4)
    lwz r0, 0x3dc(r4)
    rlwinm r0, r0, 0, 2, 0
    stw r0, 0x3dc(r4)
    lwz r0, 0x480(r4)
    rlwinm r0, r0, 0, 2, 0
    stw r0, 0x480(r4)
    addi r4, r4, 0x520
    bdnz lbl_80072D30
    andi. r3, r3, 0x7
    beqlr
lbl_80072DA0:
    mtctr r3
lbl_80072DA4:
    lwz r0, 0x4(r4)
    rlwinm r0, r0, 0, 2, 0
    stw r0, 0x4(r4)
    addi r4, r4, 0xa4
    bdnz lbl_80072DA4
    blr
}

asm void fn_80072DBC() {
    nofralloc
    lwz r4, 0x3c(r3)
    cmplwi r4, 0x0
    beqlr
    addi r4, r4, 0x4d58
    li r5, 0x6e
    b lbl_80072DE8
lbl_80072DD4:
    lwz r0, 0x0(r4)
    addi r5, r5, 0x1
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    addi r4, r4, 0xb4
lbl_80072DE8:
    lwz r0, 0x38(r3)
    cmpw r5, r0
    ble lbl_80072DD4
    blr
}

asm void fn_80072DF8() {
    nofralloc
    lwz r4, 0x3c(r3)
    cmplwi r4, 0x0
    beqlr
    addi r4, r4, 0x4d58
    li r5, 0x6e
    b lbl_80072E24
lbl_80072E10:
    lwz r0, 0x0(r4)
    addi r5, r5, 0x1
    clrrwi r0, r0, 1
    stw r0, 0x0(r4)
    addi r4, r4, 0xb4
lbl_80072E24:
    lwz r0, 0x38(r3)
    cmpw r5, r0
    ble lbl_80072E10
    blr
}

asm void fn_80072E34() {
    nofralloc
    mulli r6, r4, 0xb4
    b lbl_80072E88
lbl_80072E3C:
    lwz r7, 0x3c(r3)
    cmplwi r7, 0x0
    beq lbl_80072E84
    addi r0, r5, 0x1
    mr r8, r4
    subf r0, r4, r0
    add r7, r7, r6
    mtctr r0
    cmpw r4, r5
    bgt lbl_80072E84
lbl_80072E64:
    cmplwi r7, 0x0
    beq lbl_80072E78
    lwz r0, 0x0(r7)
    ori r0, r0, 0x1
    stw r0, 0x0(r7)
lbl_80072E78:
    addi r7, r7, 0xb4
    addi r8, r8, 0x1
    bdnz lbl_80072E64
lbl_80072E84:
    lwz r3, 0x124(r3)
lbl_80072E88:
    cmplwi r3, 0x0
    bne lbl_80072E3C
    blr
}

asm void fn_80072E94() {
    nofralloc
    mulli r6, r4, 0xb4
    lfs f1, lbl_80279114(r2)
    lfs f0, lbl_80279110(r2)
    b lbl_80072EFC
lbl_80072EA4:
    lwz r7, 0x3c(r3)
    cmplwi r7, 0x0
    beq lbl_80072EF8
    addi r0, r5, 0x1
    mr r8, r4
    subf r0, r4, r0
    add r7, r7, r6
    mtctr r0
    cmpw r4, r5
    bgt lbl_80072EF8
lbl_80072ECC:
    cmplwi r7, 0x0
    beq lbl_80072EEC
    lwz r0, 0x0(r7)
    clrrwi r0, r0, 1
    stw r0, 0x0(r7)
    stfs f1, 0x24(r7)
    stfs f0, 0x28(r7)
    stfs f0, 0x2c(r7)
lbl_80072EEC:
    addi r7, r7, 0xb4
    addi r8, r8, 0x1
    bdnz lbl_80072ECC
lbl_80072EF8:
    lwz r3, 0x124(r3)
lbl_80072EFC:
    cmplwi r3, 0x0
    bne lbl_80072EA4
    blr
}

asm void fn_80072F08() {
    nofralloc
    mulli r6, r4, 0xb4
    b lbl_80072F5C
lbl_80072F10:
    lwz r7, 0x3c(r3)
    cmplwi r7, 0x0
    beq lbl_80072F58
    addi r0, r5, 0x1
    mr r8, r4
    subf r0, r4, r0
    add r7, r7, r6
    mtctr r0
    cmpw r4, r5
    bgt lbl_80072F58
lbl_80072F38:
    cmplwi r7, 0x0
    beq lbl_80072F4C
    lwz r0, 0x0(r7)
    ori r0, r0, 0x1
    stw r0, 0x0(r7)
lbl_80072F4C:
    addi r7, r7, 0xb4
    addi r8, r8, 0x1
    bdnz lbl_80072F38
lbl_80072F58:
    lwz r3, 0x124(r3)
lbl_80072F5C:
    cmplwi r3, 0x0
    bne lbl_80072F10
    blr
}

asm void fn_80072F68() {
    nofralloc
    mulli r6, r4, 0xb4
    b lbl_80072FBC
lbl_80072F70:
    lwz r7, 0x3c(r3)
    cmplwi r7, 0x0
    beq lbl_80072FB8
    addi r0, r5, 0x1
    mr r8, r4
    subf r0, r4, r0
    add r7, r7, r6
    mtctr r0
    cmpw r4, r5
    bgt lbl_80072FB8
lbl_80072F98:
    cmplwi r7, 0x0
    beq lbl_80072FAC
    lwz r0, 0x0(r7)
    clrrwi r0, r0, 1
    stw r0, 0x0(r7)
lbl_80072FAC:
    addi r7, r7, 0xb4
    addi r8, r8, 0x1
    bdnz lbl_80072F98
lbl_80072FB8:
    lwz r3, 0x124(r3)
lbl_80072FBC:
    cmplwi r3, 0x0
    bne lbl_80072F70
    blr
}

asm void fn_80072FC8() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    mr. r26, r4
    mr r25, r3
    lwz r29, 0x3c(r3)
    lwz r28, 0x104(r3)
    beq lbl_800730A8
    cmplwi r28, 0x0
    beq lbl_800730A8
    cmplwi r26, 0x0
    stw r26, lbl_802770E0(r13)
    beq lbl_80073008
    lfs f0, 0x174(r26)
    b lbl_8007300C
lbl_80073008:
    lfs f0, lbl_80279110(r2)
lbl_8007300C:
    stfs f0, lbl_802770E4(r13)
    mr r3, r25
    li r4, 0x1
    bl fn_800733C0
    lwz r0, 0x38(r25)
    li r31, 0x6e
    cmpwi r0, 0x6e
    bge lbl_80073030
    mr r31, r0
lbl_80073030:
    mr r30, r28
    li r27, 0x0
    b lbl_80073094
lbl_8007303C:
    lwz r0, 0x4(r30)
    clrlwi. r0, r0, 31
    beq lbl_8007308C
    lwz r0, 0x0(r30)
    clrlwi. r0, r0, 31
    beq lbl_80073074
    bl HSD_Rand
    rlwinm r3, r3, 2, 14, 29
    lwz r0, 0x4(r26)
    srawi r3, r3, 16
    addze r3, r3
    slwi r0, r0, 2
    add r0, r0, r3
    sth r0, 0x58(r30)
lbl_80073074:
    mr r3, r25
    mr r4, r28
    mr r5, r29
    mr r6, r27
    mr r7, r26
    bl fn_8007349C
lbl_8007308C:
    addi r30, r30, 0xa4
    addi r27, r27, 0x1
lbl_80073094:
    cmpw r27, r31
    blt lbl_8007303C
    mr r3, r25
    li r4, 0x0
    bl fn_800733C0
lbl_800730A8:
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800730BC() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stfd f30, 0x30(r1)
    psq_st f30, 0x38(r1), 0, 0
    stmw r24, 0x10(r1)
    mr. r25, r4
    lwz r29, 0x3c(r3)
    lwz r28, 0x104(r3)
    mr r24, r3
    beq lbl_8007339C
    cmplwi r28, 0x0
    beq lbl_8007339C
    cmplwi r25, 0x0
    stw r25, lbl_802770E0(r13)
    beq lbl_8007310C
    lfs f0, 0x174(r25)
    b lbl_80073110
lbl_8007310C:
    lfs f0, lbl_80279110(r2)
lbl_80073110:
    stfs f0, lbl_802770E4(r13)
    bl HSD_Rand
    rlwinm r0, r3, 4, 12, 27
    srawi r0, r0, 16
    addze r26, r0
    cmpwi r26, 0x8
    bge lbl_8007330C
    lwz r6, 0x4(r25)
    lis r4, lbl_80229020@ha
    lis r3, lbl_8020A868@ha
    lfs f31, lbl_80279110(r2)
    slwi r5, r6, 6
    addi r0, r4, lbl_80229020@l
    slwi r27, r6, 2
    addi r31, r3, lbl_8020A868@l
    add r30, r0, r5
    b lbl_800732F8
lbl_80073154:
    lfs f30, 0x0(r31)
    fcmpo cr0, f30, f31
    ble lbl_8007319C
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    lis r3, lbl_8020A868@ha
    lfd f3, lbl_80279170(r2)
    stw r0, 0x8(r1)
    lfs f1, lbl_8020A868@l(r3)
    lfd f2, 0x8(r1)
    lfs f0, lbl_80279168(r2)
    fsubs f2, f2, f3
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    stfs f0, 0x0(r30)
    b lbl_800731E0
lbl_8007319C:
    bge lbl_800731DC
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    fneg f1, f30
    lfd f3, lbl_80279170(r2)
    stw r0, 0x8(r1)
    lfs f0, lbl_80279168(r2)
    lfd f2, 0x8(r1)
    fsubs f2, f2, f3
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    fadds f0, f30, f0
    stfs f0, 0x0(r30)
    b lbl_800731E0
lbl_800731DC:
    stfs f31, 0x0(r30)
lbl_800731E0:
    lfs f30, 0x4(r31)
    fcmpo cr0, f30, f31
    ble lbl_80073224
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    lfd f3, lbl_80279170(r2)
    stw r0, 0x8(r1)
    lfs f1, 0x4(r31)
    lfd f2, 0x8(r1)
    lfs f0, lbl_80279168(r2)
    fsubs f2, f2, f3
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    stfs f0, 0x4(r30)
    b lbl_80073268
lbl_80073224:
    bge lbl_80073264
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    fneg f1, f30
    lfd f3, lbl_80279170(r2)
    stw r0, 0x8(r1)
    lfs f0, lbl_80279168(r2)
    lfd f2, 0x8(r1)
    fsubs f2, f2, f3
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    fadds f0, f30, f0
    stfs f0, 0x4(r30)
    b lbl_80073268
lbl_80073264:
    stfs f31, 0x4(r30)
lbl_80073268:
    lfs f30, 0x8(r31)
    fcmpo cr0, f30, f31
    ble lbl_800732AC
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    lfd f3, lbl_80279170(r2)
    stw r0, 0x8(r1)
    lfs f1, 0x8(r31)
    lfd f2, 0x8(r1)
    lfs f0, lbl_80279168(r2)
    fsubs f2, f2, f3
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    stfs f0, 0x8(r30)
    b lbl_800732F0
lbl_800732AC:
    bge lbl_800732EC
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    fneg f1, f30
    lfd f3, lbl_80279170(r2)
    stw r0, 0x8(r1)
    lfs f0, lbl_80279168(r2)
    lfd f2, 0x8(r1)
    fsubs f2, f2, f3
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    fadds f0, f30, f0
    stfs f0, 0x8(r30)
    b lbl_800732F0
lbl_800732EC:
    stfs f31, 0x8(r30)
lbl_800732F0:
    addi r30, r30, 0x10
    addi r27, r27, 0x1
lbl_800732F8:
    lwz r3, 0x4(r25)
    addi r0, r3, 0x1
    slwi r0, r0, 2
    cmpw r27, r0
    blt lbl_80073154
lbl_8007330C:
    mr r3, r24
    li r4, 0x1
    bl fn_800733C0
    addi r27, r28, 0x4678
    li r30, 0x6e
    b lbl_80073384
lbl_80073324:
    lwz r0, 0x4(r27)
    clrlwi. r0, r0, 31
    beq lbl_8007337C
    cmpwi r26, 0x8
    bge lbl_80073364
    lwz r0, 0x0(r27)
    clrlwi. r0, r0, 31
    beq lbl_80073364
    bl HSD_Rand
    rlwinm r3, r3, 2, 14, 29
    lwz r0, 0x4(r25)
    srawi r3, r3, 16
    addze r3, r3
    slwi r0, r0, 2
    add r0, r0, r3
    sth r0, 0x58(r27)
lbl_80073364:
    mr r3, r24
    mr r4, r28
    mr r5, r29
    mr r6, r30
    mr r7, r25
    bl fn_8007349C
lbl_8007337C:
    addi r27, r27, 0xa4
    addi r30, r30, 0x1
lbl_80073384:
    lwz r0, 0x38(r24)
    cmpw r30, r0
    blt lbl_80073324
    mr r3, r24
    li r4, 0x0
    bl fn_800733C0
lbl_8007339C:
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    psq_l f30, 0x38(r1), 0, 0
    lfd f30, 0x30(r1)
    lmw r24, 0x10(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800733C0() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    lwz r5, 0x108(r3)
    cmplwi r5, 0x0
    beq lbl_80073430
    cmpwi r4, 0x0
    lwz r6, 0x3c(r5)
    li r7, 0x0
    beq lbl_80073424
    b lbl_800733FC
lbl_800733E8:
    lwz r0, 0x0(r6)
    addi r7, r7, 0x1
    clrrwi r0, r0, 2
    stw r0, 0x0(r6)
    addi r6, r6, 0x40
lbl_800733FC:
    lwz r0, 0x34(r5)
    cmpw r7, r0
    blt lbl_800733E8
    b lbl_80073430
    b lbl_80073424
lbl_80073410:
    lwz r0, 0x0(r6)
    addi r7, r7, 0x1
    ori r0, r0, 0x3
    stw r0, 0x0(r6)
    addi r6, r6, 0x40
lbl_80073424:
    lwz r0, 0x34(r5)
    cmpw r7, r0
    blt lbl_80073410
lbl_80073430:
    lwz r3, 0x10c(r3)
    cmplwi r3, 0x0
    beqlr
    cmpwi r4, 0x0
    lwz r4, 0x3c(r3)
    li r5, 0x0
    beq lbl_8007348C
    b lbl_80073464
lbl_80073450:
    lwz r0, 0x0(r4)
    addi r5, r5, 0x1
    clrrwi r0, r0, 2
    stw r0, 0x0(r4)
    addi r4, r4, 0x40
lbl_80073464:
    lwz r0, 0x34(r3)
    cmpw r5, r0
    blt lbl_80073450
    blr
    b lbl_8007348C
lbl_80073478:
    lwz r0, 0x0(r4)
    addi r5, r5, 0x1
    ori r0, r0, 0x3
    stw r0, 0x0(r4)
    addi r4, r4, 0x40
lbl_8007348C:
    lwz r0, 0x34(r3)
    cmpw r5, r0
    blt lbl_80073478
    blr
}

asm void fn_8007349C() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stmw r23, 0x2c(r1)
    mr. r25, r4
    mr r24, r3
    mr r26, r5
    mr r27, r6
    mr r28, r7
    beq lbl_80073924
    mulli r0, r27, 0xa4
    add r31, r25, r0
    lwz r0, 0x4(r31)
    mulli r3, r27, 0xb4
    lwz r30, 0xc(r31)
    rlwinm. r0, r0, 0, 18, 18
    add r29, r26, r3
    beq lbl_80073564
    addi r3, r31, 0x14
    bl fn_80088348
    addi r3, r29, 0x24
    bl fn_80088348
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 16, 16
    beq lbl_80073518
    lfs f1, lbl_80279114(r2)
    lfs f0, lbl_80279110(r2)
    stfs f1, 0x14(r29)
    stfs f1, 0x18(r29)
    stfs f1, 0x1c(r29)
    stfs f0, 0x20(r29)
lbl_80073518:
    lwz r3, 0xa8(r29)
    bl fn_80087B40
    mr r4, r3
    mr r3, r31
    bl fn_80076AAC
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 6, 6
    beq lbl_80073558
    lwz r3, 0x8(r31)
    cmplwi r3, 0x0
    beq lbl_80073558
    lfd f1, lbl_80279118(r2)
    lfs f0, 0x4(r3)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x8(r29)
lbl_80073558:
    lwz r0, 0x4(r31)
    rlwinm r0, r0, 0, 19, 17
    stw r0, 0x4(r31)
lbl_80073564:
    lwz r3, 0x4(r31)
    li r23, 0x0
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_80073714
    rlwinm. r0, r3, 0, 29, 29
    bne lbl_800736E8
    lwz r0, 0x0(r29)
    clrlwi. r0, r0, 31
    beq lbl_800736C8
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_800736C8
    lis r3, lbl_8020A878@ha
    lfsu f0, lbl_8020A878@l(r3)
    lfs f5, 0x14(r31)
    lfs f9, lbl_80279120(r2)
    fsubs f3, f0, f5
    lfs f2, 0x4(r3)
    lfs f0, 0x18(r31)
    lfs f1, 0x8(r3)
    fsubs f2, f2, f0
    lfs f0, 0x1c(r31)
    fmuls f4, f3, f9
    stfs f3, 0x18(r1)
    fsubs f0, f1, f0
    fmuls f3, f2, f9
    fadds f1, f5, f4
    stfs f2, 0x1c(r1)
    fmuls f2, f0, f9
    stfs f0, 0x20(r1)
    lfd f0, lbl_80279128(r2)
    stfs f1, 0x14(r31)
    lfs f1, 0x18(r31)
    stfs f3, 0x1c(r1)
    fadds f1, f1, f3
    stfs f4, 0x18(r1)
    stfs f1, 0x18(r31)
    lfs f1, 0x1c(r31)
    stfs f2, 0x20(r1)
    fadds f1, f1, f2
    stfs f1, 0x1c(r31)
    lfs f1, 0x0(r3)
    lfs f8, 0x24(r29)
    lfs f3, 0x4(r3)
    fsubs f7, f1, f8
    lfs f1, 0x28(r29)
    lfs f2, 0x8(r3)
    fsubs f6, f3, f1
    lfs f1, 0x2c(r29)
    fmuls f4, f7, f9
    fsubs f5, f2, f1
    stfs f7, 0x18(r1)
    fmuls f3, f6, f9
    fadds f1, f8, f4
    stfs f6, 0x1c(r1)
    fmuls f2, f5, f9
    stfs f5, 0x20(r1)
    stfs f1, 0x24(r29)
    lfs f1, 0x28(r29)
    stfs f2, 0x20(r1)
    fadds f1, f1, f3
    stfs f4, 0x18(r1)
    stfs f1, 0x28(r29)
    lfs f1, 0x2c(r29)
    stfs f3, 0x1c(r1)
    fadds f1, f1, f2
    stfs f1, 0x2c(r29)
    lfs f2, 0x2c(r29)
    lfs f1, 0x28(r29)
    fabs f2, f2
    fabs f1, f1
    fadd f1, f1, f2
    fcmpo cr0, f1, f0
    bge lbl_80073704
    lha r3, 0x6a(r31)
    extsh. r0, r3
    beq lbl_800736B8
    mulli r0, r3, 0xa4
    add r3, r25, r0
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_80073704
    lwz r0, 0x4(r31)
    rlwinm r0, r0, 0, 20, 18
    stw r0, 0x4(r31)
    b lbl_80073704
lbl_800736B8:
    lwz r0, 0x4(r31)
    rlwinm r0, r0, 0, 20, 18
    stw r0, 0x4(r31)
    b lbl_80073704
lbl_800736C8:
    mr r3, r24
    mr r4, r25
    mr r5, r26
    mr r6, r27
    mr r7, r28
    li r8, 0x1
    bl fn_80077014
    b lbl_80073704
lbl_800736E8:
    mr r3, r24
    mr r4, r25
    mr r5, r26
    mr r6, r27
    mr r7, r28
    li r8, 0x1
    bl fn_80077014
lbl_80073704:
    lwz r0, 0x0(r29)
    li r23, 0x1
    ori r0, r0, 0x1c0
    stw r0, 0x0(r29)
lbl_80073714:
    lwz r0, 0x0(r29)
    clrlwi. r0, r0, 31
    beq lbl_80073924
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80073924
    mr r3, r28
    bl fn_8004F3F0
    cmpwi r3, 0x0
    bne lbl_80073924
    cmpwi r23, 0x0
    beq lbl_80073768
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_80073768
    lfs f0, 0x24(r29)
    stfs f0, 0x14(r31)
    lfs f0, 0x28(r29)
    stfs f0, 0x18(r31)
    lfs f0, 0x2c(r29)
    stfs f0, 0x1c(r31)
lbl_80073768:
    lwz r3, 0x4(r31)
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_8007387C
    lis r3, lbl_8020A878@ha
    lfsu f0, lbl_8020A878@l(r3)
    lfs f5, 0x14(r31)
    lfs f9, lbl_80279120(r2)
    fsubs f3, f0, f5
    lfs f2, 0x4(r3)
    lfs f0, 0x18(r31)
    lfs f1, 0x8(r3)
    fsubs f2, f2, f0
    lfs f0, 0x1c(r31)
    fmuls f4, f3, f9
    stfs f3, 0x8(r1)
    fsubs f0, f1, f0
    fmuls f3, f2, f9
    fadds f1, f5, f4
    stfs f2, 0xc(r1)
    fmuls f2, f0, f9
    stfs f0, 0x10(r1)
    lfd f0, lbl_80279128(r2)
    stfs f1, 0x14(r31)
    lfs f1, 0x18(r31)
    stfs f3, 0xc(r1)
    fadds f1, f1, f3
    stfs f4, 0x8(r1)
    stfs f1, 0x18(r31)
    lfs f1, 0x1c(r31)
    stfs f2, 0x10(r1)
    fadds f1, f1, f2
    stfs f1, 0x1c(r31)
    lfs f1, 0x0(r3)
    lfs f8, 0x24(r29)
    lfs f3, 0x4(r3)
    fsubs f7, f1, f8
    lfs f1, 0x28(r29)
    lfs f2, 0x8(r3)
    fsubs f6, f3, f1
    lfs f1, 0x2c(r29)
    fmuls f4, f7, f9
    fsubs f5, f2, f1
    stfs f7, 0x8(r1)
    fmuls f3, f6, f9
    fadds f1, f8, f4
    stfs f6, 0xc(r1)
    fmuls f2, f5, f9
    stfs f5, 0x10(r1)
    stfs f1, 0x24(r29)
    lfs f1, 0x28(r29)
    stfs f2, 0x10(r1)
    fadds f1, f1, f3
    stfs f4, 0x8(r1)
    stfs f1, 0x28(r29)
    lfs f1, 0x2c(r29)
    stfs f3, 0xc(r1)
    fadds f1, f1, f2
    stfs f1, 0x2c(r29)
    lfs f2, 0x2c(r29)
    lfs f1, 0x28(r29)
    fabs f2, f2
    fabs f1, f1
    fadd f1, f1, f2
    fcmpo cr0, f1, f0
    bge lbl_80073924
    lwz r0, 0x4(r31)
    rlwinm r0, r0, 0, 20, 18
    stw r0, 0x4(r31)
    b lbl_80073924
lbl_8007387C:
    andi. r0, r3, 0x802
    beq lbl_800738E8
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_800738C4
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 6, 7
    beq lbl_800738A0
    addi r3, r31, 0x34
    bl fn_80088348
lbl_800738A0:
    addi r3, r31, 0x24
    bl fn_80088364
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_800738C4
    lwz r3, 0xa8(r29)
    lwz r0, 0x14(r3)
    oris r0, r0, 0x380
    stw r0, 0x14(r3)
lbl_800738C4:
    lwz r3, 0xa8(r29)
    bl fn_80087B40
    mr r4, r3
    mr r3, r31
    bl fn_80076AAC
    lwz r3, 0x4(r31)
    li r0, -0x803
    and r0, r3, r0
    stw r0, 0x4(r31)
lbl_800738E8:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_8007390C
    mr r3, r24
    mr r4, r25
    mr r5, r26
    mr r6, r27
    bl fn_80073938
    b lbl_80073924
lbl_8007390C:
    mr r3, r24
    mr r4, r25
    mr r5, r26
    mr r6, r27
    mr r7, r28
    bl fn_8007393C
lbl_80073924:
    lmw r23, 0x2c(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_80073938() {
    nofralloc
    blr
}

asm void fn_8007393C() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stmw r23, 0x1c(r1)
    mr r26, r6
    mr r23, r3
    mr r25, r5
    mulli r0, r26, 0xb4
    mr r24, r4
    mr r27, r7
    mulli r3, r26, 0xa4
    add r28, r25, r0
    add r30, r24, r3
    lwz r0, 0x0(r28)
    lwz r29, 0xc(r30)
    ori r0, r0, 0x1c0
    stw r0, 0x0(r28)
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 6, 7
    beq lbl_80073B4C
    lha r0, 0x20(r29)
    mr r3, r30
    mr r5, r27
    mulli r0, r0, 0xb4
    add r4, r25, r0
    bl fn_8007568C
    lis r4, lbl_8022342C@ha
    lis r3, lbl_8020A878@ha
    addi r6, r4, lbl_8022342C@l
    lfs f0, 0x4(r29)
    lfs f1, 0xb64(r6)
    addi r5, r3, lbl_8020A878@l
    addi r3, r1, 0x8
    addi r4, r6, 0x990
    fsubs f0, f1, f0
    stfs f0, 0xb64(r6)
    bl fn_80087F84
    lis r3, lbl_8022342C@ha
    lfs f3, 0xc(r29)
    addi r4, r3, lbl_8022342C@l
    lfs f2, 0x8(r1)
    addi r23, r4, 0xb60
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f5, f2, f3
    fmuls f4, f1, f3
    lfs f2, 0xb60(r4)
    fmuls f3, f0, f3
    lfs f1, 0xb64(r4)
    lfs f0, 0xb68(r4)
    fadds f2, f2, f5
    fadds f1, f1, f4
    stfs f5, 0x8(r1)
    fadds f0, f0, f3
    mr r3, r23
    stfs f4, 0xc(r1)
    mr r5, r23
    stfs f3, 0x10(r1)
    addi r4, r4, 0x9c0
    stfs f2, 0x0(r23)
    stfs f1, 0x4(r23)
    stfs f0, 0x8(r23)
    bl fn_80087F84
    mr r3, r23
    mr r4, r23
    li r5, 0x78
    bl fn_80087D6C
    mr r3, r23
    mr r5, r23
    li r4, 0x2
    bl fn_80088130
    lfs f1, 0x0(r23)
    lfs f0, lbl_80279110(r2)
    stfs f1, 0x34(r30)
    lfs f1, 0x4(r23)
    stfs f1, 0x38(r30)
    lfs f1, 0x8(r23)
    stfs f1, 0x3c(r30)
    lfs f2, 0x34(r30)
    fcmpo cr0, f2, f0
    bge lbl_80073A94
    lfs f1, 0x10(r29)
    lfs f0, 0x4(r28)
    fmadds f0, f2, f1, f0
    stfs f0, 0x4(r28)
    b lbl_80073AA4
lbl_80073A94:
    lfs f1, 0x14(r29)
    lfs f0, 0x4(r28)
    fmadds f0, f2, f1, f0
    stfs f0, 0x4(r28)
lbl_80073AA4:
    lfs f1, lbl_80279110(r2)
    lfs f0, lbl_80279178(r2)
    stfs f1, 0x8(r28)
    stfs f1, 0xc(r28)
    lfs f2, 0x4(r28)
    fcmpo cr0, f2, f0
    bge lbl_80073AC8
    stfs f0, 0x4(r28)
    b lbl_80073AD4
lbl_80073AC8:
    fcmpo cr0, f2, f1
    ble lbl_80073AD4
    stfs f1, 0x4(r28)
lbl_80073AD4:
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 3, 3
    beq lbl_80073B28
    lha r3, 0x20(r29)
    extsh. r0, r3
    ble lbl_80073B28
    mulli r3, r3, 0xb4
    addi r3, r3, 0x24
    add r3, r25, r3
    lfs f0, 0x0(r3)
    stfs f0, 0x14(r30)
    lfs f0, 0x4(r3)
    stfs f0, 0x18(r30)
    lfs f0, 0x8(r3)
    stfs f0, 0x1c(r30)
    lfs f0, 0x14(r30)
    stfs f0, 0x24(r28)
    lfs f0, 0x18(r30)
    stfs f0, 0x28(r28)
    lfs f0, 0x1c(r30)
    stfs f0, 0x2c(r28)
lbl_80073B28:
    lha r0, 0x20(r29)
    mulli r0, r0, 0xb4
    add r3, r25, r0
    lwz r3, 0xa8(r3)
    bl fn_80087B40
    mr r4, r3
    mr r3, r30
    bl fn_80076AAC
    b lbl_80073F08
lbl_80073B4C:
    mr r3, r30
    mr r4, r28
    mr r5, r27
    bl fn_80075988
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_80073B84
    lis r3, lbl_8022342C@ha
    lfs f0, 0x4(r29)
    addi r3, r3, lbl_8022342C@l
    lfs f1, 0xb64(r3)
    fadds f0, f1, f0
    stfs f0, 0xb64(r3)
    b lbl_80073B9C
lbl_80073B84:
    lis r3, lbl_8022342C@ha
    lfs f0, 0x4(r29)
    addi r3, r3, lbl_8022342C@l
    lfs f1, 0xb64(r3)
    fsubs f0, f1, f0
    stfs f0, 0xb64(r3)
lbl_80073B9C:
    lis r4, lbl_8022342C@ha
    mr r3, r30
    addi r5, r4, lbl_8022342C@l
    mr r4, r28
    addi r31, r5, 0xb60
    mr r5, r26
    mr r6, r31
    bl fn_800754A8
    mr r3, r30
    mr r4, r25
    mr r5, r26
    bl fn_80075364
    lwz r7, 0x4(r27)
    mr r3, r23
    mr r4, r30
    mr r5, r25
    mr r6, r31
    bl fn_80074A14
    lis r3, lbl_8022342C@ha
    lis r4, lbl_8020A878@ha
    addi r6, r3, lbl_8022342C@l
    addi r5, r4, lbl_8020A878@l
    addi r3, r1, 0x8
    addi r4, r6, 0x990
    bl fn_80087F84
    lwz r0, 0x4(r30)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_80073C68
    lfs f1, 0x0(r31)
    lis r3, lbl_8022342C@ha
    lfs f0, 0x8(r1)
    addi r4, r3, lbl_8022342C@l
    lfs f3, 0x4(r31)
    mr r3, r31
    lfs f2, 0xc(r1)
    fadds f4, f1, f0
    lfs f1, 0x8(r31)
    mr r5, r31
    lfs f0, 0x10(r1)
    fadds f2, f3, f2
    stfs f4, 0x0(r31)
    fadds f0, f1, f0
    addi r4, r4, 0x9c0
    stfs f2, 0x4(r31)
    stfs f0, 0x8(r31)
    bl fn_80087F84
    mr r3, r31
    mr r4, r31
    li r5, 0x78
    bl fn_80087D6C
    b lbl_80073DC4
lbl_80073C68:
    lwz r3, 0x128(r27)
    rlwinm. r0, r3, 0, 29, 30
    beq lbl_80073CBC
    andi. r0, r3, 0x408
    bne lbl_80073CBC
    lwz r0, 0x1c(r27)
    cmpwi r0, 0x9
    bne lbl_80073CF0
    lfs f1, lbl_8027917C(r2)
    lfs f0, 0xc(r29)
    lfs f2, 0x8(r1)
    fmuls f3, f1, f0
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80073CF0
lbl_80073CBC:
    lwz r0, 0x1c(r27)
    cmpwi r0, 0x9
    bne lbl_80073CF0
    lfs f3, 0xc(r29)
    lfs f2, 0x8(r1)
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
lbl_80073CF0:
    lfs f1, 0x0(r31)
    mr r3, r31
    lfs f0, 0x8(r1)
    lfs f3, 0x4(r31)
    lfs f2, 0xc(r1)
    fadds f4, f1, f0
    lfs f1, 0x8(r31)
    lfs f0, 0x10(r1)
    fadds f2, f3, f2
    stfs f4, 0x0(r31)
    fadds f0, f1, f0
    stfs f2, 0x4(r31)
    stfs f0, 0x8(r31)
    bl PSVECMag
    lfs f0, lbl_80279180(r2)
    fcmpo cr0, f1, f0
    ble lbl_80073D9C
    mr r3, r31
    bl PSVECMag
    lfs f0, lbl_80279110(r2)
    fcmpu cr0, f0, f1
    beq lbl_80073D74
    lfs f0, lbl_80279114(r2)
    lfs f2, 0x0(r31)
    fdivs f3, f0, f1
    lfs f1, 0x4(r31)
    lfs f0, 0x8(r31)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x0(r31)
    stfs f1, 0x4(r31)
    stfs f0, 0x8(r31)
lbl_80073D74:
    lfs f2, 0x0(r31)
    lfs f3, lbl_80279180(r2)
    lfs f1, 0x4(r31)
    lfs f0, 0x8(r31)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x0(r31)
    stfs f1, 0x4(r31)
    stfs f0, 0x8(r31)
lbl_80073D9C:
    lis r4, lbl_8022342C@ha
    mr r3, r31
    addi r4, r4, lbl_8022342C@l
    mr r5, r31
    addi r4, r4, 0x9c0
    bl fn_80087F84
    mr r3, r31
    mr r4, r31
    li r5, 0x78
    bl fn_80087D6C
lbl_80073DC4:
    mr r3, r24
    mr r4, r25
    mr r5, r26
    mr r6, r31
    mr r7, r27
    bl fn_8007459C
    lwz r7, 0x128(r27)
    mr r3, r30
    mr r4, r25
    mr r5, r26
    mr r6, r31
    bl fn_80073F1C
    lwz r3, 0xa8(r28)
    bl fn_80087B40
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    addi r23, r4, 0xa50
    mr r4, r23
    bl PSMTXCopy
    lwz r3, 0xa8(r28)
    bl fn_80087B40
    mr r4, r3
    addi r3, r30, 0x14
    bl fn_80075C84
    lwz r3, 0x4(r30)
    rlwinm. r0, r3, 0, 25, 25
    beq lbl_80073E64
    lfs f0, 0x0(r31)
    stfs f0, 0x14(r30)
    lfs f0, 0x4(r31)
    stfs f0, 0x18(r30)
    lfs f0, 0x8(r31)
    stfs f0, 0x1c(r30)
    lfs f0, 0x0(r31)
    stfs f0, 0x24(r28)
    lfs f0, 0x4(r31)
    stfs f0, 0x28(r28)
    lfs f0, 0x8(r31)
    stfs f0, 0x2c(r28)
    b lbl_80073EE0
lbl_80073E64:
    clrrwi. r0, r3, 31
    beq lbl_80073EE0
    lfs f0, 0x14(r30)
    lfs f5, 0x24(r28)
    lfs f3, lbl_80279140(r2)
    fsubs f0, f0, f5
    stfs f0, 0x8(r1)
    fmuls f2, f0, f3
    lfs f4, 0x18(r30)
    lfs f1, 0x28(r28)
    fadds f0, f5, f2
    fsubs f1, f4, f1
    stfs f1, 0xc(r1)
    fmuls f1, f1, f3
    lfs f5, 0x1c(r30)
    lfs f4, 0x2c(r28)
    fsubs f4, f5, f4
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    fmuls f1, f4, f3
    stfs f4, 0x10(r1)
    stfs f1, 0x10(r1)
    stfs f0, 0x24(r28)
    lfs f1, 0x28(r28)
    lfs f0, 0xc(r1)
    fadds f0, f1, f0
    stfs f0, 0x28(r28)
    lfs f1, 0x2c(r28)
    lfs f0, 0x10(r1)
    fadds f0, f1, f0
    stfs f0, 0x2c(r28)
lbl_80073EE0:
    lwz r3, 0xa8(r28)
    bl fn_80087B40
    mr r4, r3
    mr r3, r23
    bl PSMTXCopy
    lwz r3, 0xa8(r28)
    bl fn_80087B40
    mr r4, r3
    mr r3, r30
    bl fn_80076AAC
lbl_80073F08:
    lmw r23, 0x1c(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_80073F1C() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stmw r27, 0x3c(r1)
    mr r27, r3
    mr r28, r4
    addi r30, r6, 0x10
    addi r4, r27, 0x14
    lwz r31, 0xc(r3)
    mr r3, r30
    bl fn_80076330
    lwz r0, 0x0(r27)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_80074340
    lha r3, 0x5a(r27)
    li r29, 0x0
    rlwinm. r0, r3, 0, 22, 22
    beq lbl_80073FD8
    addi r3, r1, 0x18
    addi r4, r28, 0x45c
    bl fn_80076330
    addi r3, r1, 0x8
    addi r4, r28, 0x3a8
    bl fn_80076330
    lfs f2, 0x1c(r1)
    lfs f1, 0x54(r27)
    lfs f0, lbl_80279184(r2)
    fsubs f1, f2, f1
    fcmpo cr0, f1, f0
    bge lbl_80073FA0
    lfs f0, lbl_80279188(r2)
    fadds f1, f1, f0
    b lbl_80073FB4
lbl_80073FA0:
    lfs f0, lbl_8027918C(r2)
    fcmpo cr0, f1, f0
    ble lbl_80073FB4
    lfs f0, lbl_80279188(r2)
    fsubs f1, f1, f0
lbl_80073FB4:
    fabs f0, f1
    lfs f1, 0x18(r1)
    li r29, 0x1
    frsp f0, f0
    fmuls f0, f1, f0
    stfs f0, 0x0(r30)
    lfs f0, 0x18(r1)
    stfs f0, 0x4(r30)
    b lbl_80074344
lbl_80073FD8:
    rlwinm. r0, r3, 0, 26, 27
    beq lbl_80074344
    cmpwi r29, 0x1
    bne lbl_80074008
    lha r0, 0x22(r31)
    addi r3, r1, 0x18
    clrlwi r0, r0, 24
    mulli r4, r0, 0xb4
    addi r4, r4, 0x24
    add r4, r28, r4
    bl fn_80076330
    b lbl_80074180
lbl_80074008:
    rlwinm r4, r3, 0, 16, 18
    cmpwi r4, 0x4000
    beq lbl_800740E4
    bge lbl_80074024
    cmpwi r4, 0x2000
    beq lbl_80074064
    b lbl_80074164
lbl_80074024:
    lis r3, 0x1
    addi r0, r3, -0x8000
    cmpw r4, r0
    beq lbl_80074038
    b lbl_80074164
lbl_80074038:
    addi r3, r1, 0x18
    addi r4, r28, 0x45c
    bl fn_80076330
    addi r3, r1, 0x8
    addi r4, r28, 0xee8
    bl fn_80076330
    lfs f1, 0x18(r1)
    lfs f0, 0x8(r1)
    fadds f0, f1, f0
    stfs f0, 0x18(r1)
    b lbl_80074180
lbl_80074064:
    addi r3, r1, 0x18
    addi r4, r28, 0xab0
    bl fn_80076330
    addi r3, r1, 0x8
    addi r4, r28, 0xccc
    bl fn_80076330
    lfs f0, 0x1c(r1)
    lfs f1, lbl_80279110(r2)
    fcmpo cr0, f0, f1
    bge lbl_80074098
    lfs f0, 0xc(r1)
    fcmpo cr0, f0, f1
    bgt lbl_80074180
lbl_80074098:
    lfs f1, 0x8(r1)
    lfs f2, 0x18(r1)
    lfd f0, lbl_80279190(r2)
    fsubs f3, f1, f2
    fcmpo cr0, f3, f0
    blt lbl_80074180
    fcmpo cr0, f2, f1
    bge lbl_80074180
    lfs f0, lbl_80279140(r2)
    addi r3, r1, 0x18
    addi r4, r28, 0xccc
    fmuls f0, f3, f0
    stfs f0, 0x8(r1)
    bl fn_80076330
    lfs f1, 0x18(r1)
    lfs f0, 0x8(r1)
    fsubs f0, f1, f0
    stfs f0, 0x18(r1)
    b lbl_80074180
lbl_800740E4:
    addi r3, r1, 0x18
    addi r4, r28, 0xccc
    bl fn_80076330
    addi r3, r1, 0x8
    addi r4, r28, 0xab0
    bl fn_80076330
    lfs f0, 0xc(r1)
    lfs f1, lbl_80279110(r2)
    fcmpo cr0, f0, f1
    bge lbl_80074118
    lfs f0, 0x1c(r1)
    fcmpo cr0, f0, f1
    bgt lbl_80074180
lbl_80074118:
    lfs f1, 0x8(r1)
    lfs f2, 0x18(r1)
    lfd f0, lbl_80279190(r2)
    fsubs f3, f1, f2
    fcmpo cr0, f3, f0
    blt lbl_80074180
    fcmpo cr0, f2, f1
    bge lbl_80074180
    lfs f0, lbl_80279140(r2)
    addi r3, r1, 0x18
    addi r4, r28, 0xab0
    fmuls f0, f3, f0
    stfs f0, 0x8(r1)
    bl fn_80076330
    lfs f1, 0x18(r1)
    lfs f0, 0x8(r1)
    fsubs f0, f1, f0
    stfs f0, 0x18(r1)
    b lbl_80074180
lbl_80074164:
    lha r0, 0x22(r31)
    addi r3, r1, 0x18
    clrlwi r0, r0, 24
    mulli r4, r0, 0xb4
    addi r4, r4, 0x24
    add r4, r28, r4
    bl fn_80076330
lbl_80074180:
    lfs f2, 0x1c(r1)
    lfs f1, 0x54(r27)
    lfs f0, lbl_80279184(r2)
    fsubs f1, f2, f1
    fcmpo cr0, f1, f0
    bge lbl_800741A4
    lfs f0, lbl_80279188(r2)
    fadds f1, f1, f0
    b lbl_800741B8
lbl_800741A4:
    lfs f0, lbl_8027918C(r2)
    fcmpo cr0, f1, f0
    ble lbl_800741B8
    lfs f0, lbl_80279188(r2)
    fsubs f1, f1, f0
lbl_800741B8:
    fabs f1, f1
    lfs f0, lbl_80279198(r2)
    frsp f3, f1
    fcmpo cr0, f3, f0
    cror eq, lt, eq
    bne lbl_8007427C
    lha r3, 0x5a(r27)
    clrlwi r0, r3, 30
    cmpwi r0, 0x1
    beq lbl_800741E4
    b lbl_800741EC
lbl_800741E4:
    fdivs f0, f3, f0
    fmuls f3, f3, f0
lbl_800741EC:
    lfs f0, lbl_80279198(r2)
    rlwinm r0, r3, 0, 28, 29
    lfs f1, lbl_80279114(r2)
    cmpwi r0, 0x8
    fdivs f0, f3, f0
    fsubs f2, f1, f0
    beq lbl_80074238
    bge lbl_80074218
    cmpwi r0, 0x4
    beq lbl_80074224
    b lbl_80074260
lbl_80074218:
    cmpwi r0, 0xc
    beq lbl_8007424C
    b lbl_80074260
lbl_80074224:
    lfs f1, 0x18(r1)
    lfs f0, lbl_8027919C(r2)
    fmuls f0, f1, f0
    stfs f0, 0x18(r1)
    b lbl_80074270
lbl_80074238:
    lfs f1, 0x18(r1)
    lfs f0, lbl_802791A0(r2)
    fmuls f0, f1, f0
    stfs f0, 0x18(r1)
    b lbl_80074270
lbl_8007424C:
    lfs f1, 0x18(r1)
    lfs f0, lbl_802791A4(r2)
    fmuls f0, f1, f0
    stfs f0, 0x18(r1)
    b lbl_80074270
lbl_80074260:
    lfs f1, 0x18(r1)
    lfs f0, lbl_802791A8(r2)
    fmuls f0, f1, f0
    stfs f0, 0x18(r1)
lbl_80074270:
    lfs f0, 0x18(r1)
    li r29, 0x1
    fmuls f3, f0, f2
lbl_8007427C:
    cmpwi r29, 0x0
    beq lbl_80074344
    lfs f2, 0x0(r30)
    lfs f0, lbl_8027918C(r2)
    fsubs f1, f3, f2
    fadds f1, f2, f1
    stfs f1, 0x0(r30)
    lfs f1, 0x0(r30)
    fcmpo cr0, f1, f0
    ble lbl_800742AC
    stfs f0, 0x0(r30)
    b lbl_800742BC
lbl_800742AC:
    lfs f0, lbl_80279110(r2)
    fcmpo cr0, f1, f0
    bge lbl_800742BC
    stfs f0, 0x0(r30)
lbl_800742BC:
    lha r0, 0x5a(r27)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_800742D8
    lfs f1, 0x0(r30)
    lfs f0, lbl_80279130(r2)
    fmuls f0, f1, f0
    stfs f0, 0x0(r30)
lbl_800742D8:
    lha r3, 0x5a(r27)
    rlwinm. r0, r3, 0, 19, 20
    beq lbl_80074344
    rlwinm. r0, r3, 0, 20, 20
    beq lbl_800742F4
    lfs f3, 0x54(r27)
    b lbl_80074328
lbl_800742F4:
    lfs f2, lbl_8027918C(r2)
    lfs f1, 0x54(r27)
    lfs f0, lbl_80279184(r2)
    fadds f3, f2, f1
    fcmpo cr0, f3, f0
    bge lbl_80074318
    lfs f0, lbl_80279188(r2)
    fadds f3, f3, f0
    b lbl_80074328
lbl_80074318:
    fcmpo cr0, f3, f2
    ble lbl_80074328
    lfs f0, lbl_80279188(r2)
    fsubs f3, f3, f0
lbl_80074328:
    lfs f1, 0x4(r30)
    lfs f2, lbl_802791AC(r2)
    fsubs f0, f3, f1
    fmadds f0, f2, f0, f1
    stfs f0, 0x4(r30)
    b lbl_80074480
lbl_80074340:
    li r29, 0x0
lbl_80074344:
    lfs f1, 0x4(r30)
    lfs f2, 0x54(r27)
    lfs f0, lbl_80279184(r2)
    fsubs f3, f1, f2
    fcmpo cr0, f3, f0
    bge lbl_80074368
    lfs f0, lbl_80279188(r2)
    fadds f3, f3, f0
    b lbl_8007437C
lbl_80074368:
    lfs f0, lbl_8027918C(r2)
    fcmpo cr0, f3, f0
    ble lbl_8007437C
    lfs f0, lbl_80279188(r2)
    fsubs f3, f3, f0
lbl_8007437C:
    lha r0, 0x1e(r31)
    lis r5, 0x4330
    stw r5, 0x28(r1)
    xoris r6, r0, 0x8000
    lfd f1, lbl_80279170(r2)
    stw r6, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f1
    fcmpo cr0, f3, f0
    ble lbl_800743F4
    lwz r3, 0x4(r27)
    rlwinm. r0, r3, 0, 22, 22
    beq lbl_800743D0
    lha r0, 0x1c(r31)
    stw r5, 0x28(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f1
    fadds f3, f0, f2
    b lbl_800743EC
lbl_800743D0:
    stw r6, 0x2c(r1)
    ori r0, r3, 0x400
    stw r5, 0x28(r1)
    lfd f0, 0x28(r1)
    stw r0, 0x4(r27)
    fsubs f0, f0, f1
    fadds f3, f0, f2
lbl_800743EC:
    addi r29, r29, 0xa
    b lbl_80074468
lbl_800743F4:
    lha r0, 0x1c(r31)
    stw r5, 0x28(r1)
    xoris r4, r0, 0x8000
    stw r4, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f1
    fcmpo cr0, f3, f0
    bge lbl_8007445C
    lwz r3, 0x4(r27)
    rlwinm. r0, r3, 0, 21, 21
    beq lbl_80074438
    stw r6, 0x2c(r1)
    stw r5, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f1
    fadds f3, f0, f2
    b lbl_80074454
lbl_80074438:
    stw r4, 0x2c(r1)
    ori r0, r3, 0x200
    stw r5, 0x28(r1)
    lfd f0, 0x28(r1)
    stw r0, 0x4(r27)
    fsubs f0, f0, f1
    fadds f3, f0, f2
lbl_80074454:
    addi r29, r29, 0xa
    b lbl_80074468
lbl_8007445C:
    lwz r0, 0x4(r27)
    rlwinm r0, r0, 0, 23, 20
    stw r0, 0x4(r27)
lbl_80074468:
    lha r0, 0x5a(r27)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_80074480
    cmpwi r29, 0xa
    blt lbl_80074480
    stfs f3, 0x4(r30)
lbl_80074480:
    lha r0, 0x5a(r27)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_800744D0
    lha r3, 0x1a(r31)
    lis r0, 0x4330
    stw r0, 0x28(r1)
    xoris r3, r3, 0x8000
    lfd f1, lbl_80279170(r2)
    stw r3, 0x2c(r1)
    lfs f2, 0x0(r30)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f1
    fcmpo cr0, f2, f0
    ble lbl_800744D0
    stw r3, 0x2c(r1)
    addi r29, r29, 0x1
    stw r0, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f1
    stfs f0, 0x0(r30)
lbl_800744D0:
    cmpwi r29, 0x0
    beq lbl_80074588
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_80074570
    lfs f0, 0x14(r27)
    mr r4, r30
    addi r3, r27, 0x14
    stfs f0, 0x18(r1)
    lfs f0, 0x18(r27)
    stfs f0, 0x1c(r1)
    lfs f0, 0x1c(r27)
    stfs f0, 0x20(r1)
    lfs f0, 0x20(r27)
    stfs f0, 0x24(r1)
    bl fn_800761C4
    lfs f2, 0x14(r27)
    lfs f0, 0x18(r1)
    lfs f1, 0x1c(r1)
    fsubs f3, f2, f0
    lfs f0, 0x20(r1)
    stfs f3, 0x18(r1)
    lfs f2, 0x18(r27)
    fsubs f1, f2, f1
    stfs f1, 0x1c(r1)
    lfs f1, 0x1c(r27)
    fsubs f0, f1, f0
    stfs f0, 0x20(r1)
    lfs f0, 0x24(r27)
    fadds f0, f0, f3
    stfs f0, 0x24(r27)
    lfs f1, 0x28(r27)
    lfs f0, 0x1c(r1)
    fadds f0, f1, f0
    stfs f0, 0x28(r27)
    lfs f1, 0x2c(r27)
    lfs f0, 0x20(r1)
    fadds f0, f1, f0
    stfs f0, 0x2c(r27)
    b lbl_80074588
lbl_80074570:
    mr r4, r30
    addi r3, r27, 0x14
    bl fn_800761C4
    lwz r0, 0x4(r27)
    oris r0, r0, 0x8000
    stw r0, 0x4(r27)
lbl_80074588:
    lmw r27, 0x3c(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_8007459C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    mulli r0, r5, 0xa4
    stw r31, 0x1c(r1)
    add r31, r3, r0
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    mr r28, r6
    addi r29, r28, 0x10
    lwz r0, 0x4(r31)
    lwz r30, 0xc(r31)
    oris r0, r0, 0x8000
    stw r0, 0x4(r31)
    lwz r0, 0x0(r30)
    clrlwi r0, r0, 28
    cmplwi r0, 0x1
    bne lbl_800745FC
    addi r3, r31, 0x14
    addi r4, r31, 0x34
    bl fn_800761C4
    lfs f0, lbl_80279110(r2)
    stfs f0, 0x20(r31)
lbl_800745FC:
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_8007463C
    lfs f1, 0x0(r28)
    lfs f0, 0x14(r31)
    fadds f0, f1, f0
    stfs f0, 0x14(r31)
    lfs f1, 0x4(r28)
    lfs f0, 0x18(r31)
    fadds f0, f1, f0
    stfs f0, 0x18(r31)
    lfs f1, 0x8(r28)
    lfs f0, 0x1c(r31)
    fadds f0, f1, f0
    stfs f0, 0x1c(r31)
    b lbl_8007481C
lbl_8007463C:
    lfs f2, 0x0(r28)
    lfs f0, 0x14(r31)
    lfs f1, lbl_80279140(r2)
    fadds f0, f2, f0
    stfs f0, 0x0(r29)
    lfs f2, 0x4(r28)
    lfs f0, 0x18(r31)
    fadds f0, f2, f0
    stfs f0, 0x4(r29)
    lfs f2, 0x8(r28)
    lfs f0, 0x1c(r31)
    fadds f0, f2, f0
    stfs f0, 0x8(r29)
    lfs f0, 0x0(r29)
    fmuls f0, f0, f1
    stfs f0, 0x0(r29)
    lfs f0, 0x4(r29)
    fmuls f0, f0, f1
    stfs f0, 0x4(r29)
    lfs f0, 0x8(r29)
    fmuls f0, f0, f1
    stfs f0, 0x8(r29)
    lfs f1, 0x0(r29)
    lfs f0, 0x14(r31)
    fsubs f0, f1, f0
    stfs f0, 0x0(r29)
    lfs f1, 0x4(r29)
    lfs f0, 0x18(r31)
    fsubs f0, f1, f0
    stfs f0, 0x4(r29)
    lfs f1, 0x8(r29)
    lfs f0, 0x1c(r31)
    fsubs f0, f1, f0
    stfs f0, 0x8(r29)
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_800747A4
    lfs f1, 0x14(r30)
    lfs f0, 0x0(r29)
    fmuls f0, f0, f1
    stfs f0, 0x0(r29)
    lfs f0, 0x4(r29)
    fmuls f0, f0, f1
    stfs f0, 0x4(r29)
    lfs f0, 0x8(r29)
    fmuls f0, f0, f1
    stfs f0, 0x8(r29)
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_80074718
    lfs f1, lbl_80279144(r2)
    mr r3, r29
    lfs f2, lbl_80279148(r2)
    mr r4, r29
    bl fn_800881E4
lbl_80074718:
    lfs f2, 0x24(r31)
    lfs f0, 0x0(r29)
    lfs f1, lbl_80279134(r2)
    fadds f0, f2, f0
    stfs f0, 0x24(r31)
    lfs f2, 0x28(r31)
    lfs f0, 0x4(r29)
    fadds f0, f2, f0
    stfs f0, 0x28(r31)
    lfs f2, 0x2c(r31)
    lfs f0, 0x8(r29)
    fadds f0, f2, f0
    stfs f0, 0x2c(r31)
    lfs f0, 0x24(r31)
    fmuls f0, f0, f1
    stfs f0, 0x24(r31)
    lfs f0, 0x28(r31)
    fmuls f0, f0, f1
    stfs f0, 0x28(r31)
    lfs f0, 0x2c(r31)
    fmuls f0, f0, f1
    stfs f0, 0x2c(r31)
    lfs f1, 0x14(r31)
    lfs f0, 0x24(r31)
    fadds f0, f1, f0
    stfs f0, 0x14(r31)
    lfs f1, 0x18(r31)
    lfs f0, 0x28(r31)
    fadds f0, f1, f0
    stfs f0, 0x18(r31)
    lfs f1, 0x1c(r31)
    lfs f0, 0x2c(r31)
    fadds f0, f1, f0
    stfs f0, 0x1c(r31)
    b lbl_8007481C
lbl_800747A4:
    lfs f0, 0x0(r29)
    lfs f1, lbl_8027914C(r2)
    fmuls f0, f0, f1
    stfs f0, 0x0(r29)
    lfs f0, 0x4(r29)
    fmuls f0, f0, f1
    stfs f0, 0x4(r29)
    lfs f0, 0x8(r29)
    fmuls f0, f0, f1
    stfs f0, 0x8(r29)
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_800747EC
    lfs f1, lbl_80279144(r2)
    mr r3, r29
    lfs f2, lbl_80279148(r2)
    mr r4, r29
    bl fn_800881E4
lbl_800747EC:
    lfs f1, 0x14(r31)
    lfs f0, 0x0(r29)
    fadds f0, f1, f0
    stfs f0, 0x14(r31)
    lfs f1, 0x18(r31)
    lfs f0, 0x4(r29)
    fadds f0, f1, f0
    stfs f0, 0x18(r31)
    lfs f1, 0x1c(r31)
    lfs f0, 0x8(r29)
    fadds f0, f1, f0
    stfs f0, 0x1c(r31)
lbl_8007481C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8007483C() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    stfd f31, 0x80(r1)
    psq_st f31, 0x88(r1), 0, 0
    stfd f30, 0x70(r1)
    psq_st f30, 0x78(r1), 0, 0
    stw r31, 0x6c(r1)
    stw r30, 0x68(r1)
    stw r29, 0x64(r1)
    mr r31, r3
    lwz r3, 0xc(r3)
    mr r29, r5
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_800749DC
    lwz r3, 0xa8(r4)
    bl fn_80087B40
    mr r0, r3
    addi r3, r1, 0x28
    mr r30, r0
    bl PSMTXIdentity
    lfs f31, 0x84(r31)
    addi r3, r1, 0x28
    lfs f2, lbl_80279110(r2)
    fmr f1, f31
    fmr f3, f2
    bl fn_800880D4
    addi r4, r1, 0x28
    mr r3, r30
    mr r5, r4
    bl PSMTXConcat
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_800748D0
    lfs f30, lbl_80279110(r2)
    b lbl_800748D4
lbl_800748D0:
    lfs f30, lbl_80279110(r2)
lbl_800748D4:
    lfs f1, 0x44(r1)
    lfs f2, 0x34(r1)
    lfs f0, 0x54(r1)
    fcmpo cr0, f1, f30
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    blt lbl_80074900
    lfs f0, 0x1c(r30)
    fcmpo cr0, f0, f30
    bge lbl_800749C4
lbl_80074900:
    addi r3, r1, 0x28
    bl PSMTXIdentity
    lfs f2, lbl_80279110(r2)
    fmr f1, f31
    addi r3, r1, 0x28
    fmr f3, f2
    bl fn_800880D4
    lis r3, lbl_8022342C@ha
    addi r4, r1, 0x28
    addi r3, r3, lbl_8022342C@l
    addi r30, r3, 0xa50
    mr r5, r4
    mr r3, r30
    bl PSMTXConcat
    mr r3, r30
    addi r4, r1, 0x18
    bl maybeLoadBonePosition
    addi r3, r1, 0x28
    addi r4, r1, 0x8
    bl maybeLoadBonePosition
    frsp f2, f30
    addi r3, r1, 0x18
    lfs f1, 0x8(r1)
    mr r4, r3
    lfs f0, 0x18(r1)
    li r5, 0x78
    fsubs f3, f1, f0
    lfs f1, 0x10(r1)
    lfs f0, 0x20(r1)
    fsubs f2, f2, f2
    stfs f30, 0x1c(r1)
    fsubs f0, f1, f0
    stfs f30, 0xc(r1)
    stfs f3, 0x18(r1)
    stfs f2, 0x1c(r1)
    stfs f0, 0x20(r1)
    bl fn_80087D6C
    lis r4, lbl_8022342C@ha
    mr r3, r29
    addi r4, r4, lbl_8022342C@l
    addi r5, r1, 0x18
    addi r4, r4, 0x9c0
    bl fn_80087F84
    lwz r3, 0x4(r31)
    rlwinm. r0, r3, 0, 25, 25
    bne lbl_800749E8
    ori r0, r3, 0x40
    stw r0, 0x4(r31)
    b lbl_800749E8
lbl_800749C4:
    lwz r3, 0x4(r31)
    rlwinm. r0, r3, 0, 25, 25
    beq lbl_800749E8
    rlwinm r0, r3, 0, 26, 24
    stw r0, 0x4(r31)
    b lbl_800749E8
lbl_800749DC:
    lwz r0, 0x4(r31)
    rlwinm r0, r0, 0, 26, 24
    stw r0, 0x4(r31)
lbl_800749E8:
    psq_l f31, 0x88(r1), 0, 0
    lfd f31, 0x80(r1)
    psq_l f30, 0x78(r1), 0, 0
    lfd f30, 0x70(r1)
    lwz r31, 0x6c(r1)
    lwz r30, 0x68(r1)
    lwz r0, 0x94(r1)
    lwz r29, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void fn_80074A14() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stmw r25, 0x34(r1)
    mr r29, r3
    mr r30, r4
    lwz r0, 0x108(r3)
    mr r31, r6
    cmplwi r0, 0x0
    beq lbl_80074C44
    lwz r0, 0x4(r30)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_80074C44
    lwz r3, lbl_802770E0(r13)
    lwz r3, 0x128(r3)
    rlwinm. r0, r3, 0, 14, 15
    beq lbl_80074A68
    rlwinm. r0, r3, 0, 4, 4
    beq lbl_80074C44
lbl_80074A68:
    lis r3, lbl_80228F28@ha
    addi r28, r30, 0x6
    addi r3, r3, lbl_80228F28@l
    li r25, 0x0
    addi r27, r3, 0xa8
    li r26, 0x3
lbl_80074A80:
    lha r4, 0x5c(r28)
    extsh. r0, r4
    blt lbl_80074C30
    lwz r3, 0x108(r29)
    mr r7, r27
    lwz r8, 0x104(r29)
    addi r9, r1, 0x8
    li r5, 0x4000
    li r6, 0x0
    bl fn_80074C60
    cmplwi r3, 0x0
    beq lbl_80074C20
    mr r3, r27
    bl fn_80067444
    lis r4, lbl_8022342C@ha
    addi r3, r1, 0xc
    addi r4, r4, lbl_8022342C@l
    lfs f2, 0xae0(r4)
    lfs f1, 0xae4(r4)
    lfs f0, 0xae8(r4)
    stfs f2, 0xc(r1)
    stfs f1, 0x10(r1)
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_802791C0(r2)
    lis r3, lbl_8022342C@ha
    addi r4, r3, lbl_8022342C@l
    addi r3, r1, 0x1c
    fmuls f31, f0, f1
    addi r27, r4, 0x990
    mr r4, r27
    addi r5, r1, 0xc
    bl fn_80087F84
    addi r3, r1, 0x1c
    bl PSVECMag
    lfs f0, lbl_80279110(r2)
    fcmpu cr0, f0, f1
    beq lbl_80074B48
    lfs f0, lbl_80279114(r2)
    lfs f2, 0x1c(r1)
    fdivs f3, f0, f1
    lfs f1, 0x20(r1)
    lfs f0, 0x24(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x1c(r1)
    stfs f1, 0x20(r1)
    stfs f0, 0x24(r1)
    b lbl_80074B8C
lbl_80074B48:
    lfs f1, 0x1c(r1)
    addi r3, r1, 0x1c
    lfs f0, lbl_802791C4(r2)
    fadds f0, f1, f0
    stfs f0, 0x1c(r1)
    bl PSVECMag
    lfs f0, lbl_80279114(r2)
    lfs f2, 0x1c(r1)
    fdivs f3, f0, f1
    lfs f1, 0x20(r1)
    lfs f0, 0x24(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x1c(r1)
    stfs f1, 0x20(r1)
    stfs f0, 0x24(r1)
lbl_80074B8C:
    lwz r0, 0x4(r30)
    rlwinm. r0, r0, 0, 2, 2
    bne lbl_80074BB8
    addi r3, r1, 0x1c
    mr r4, r3
    bl fn_80076254
    lfs f0, 0x54(r30)
    addi r3, r1, 0xc
    addi r4, r1, 0x1c
    stfs f0, 0x20(r1)
    bl fn_800761C4
lbl_80074BB8:
    addi r3, r1, 0xc
    mr r4, r27
    mr r5, r3
    bl fn_80087F84
    lfs f2, 0xc(r1)
    li r25, 0x1
    lfs f1, 0x10(r1)
    lfs f0, 0x14(r1)
    fmuls f2, f2, f31
    fmuls f1, f1, f31
    fmuls f0, f0, f31
    stfs f2, 0xc(r1)
    stfs f1, 0x10(r1)
    stfs f0, 0x14(r1)
    lwz r0, 0x4(r30)
    ori r0, r0, 0x100
    stw r0, 0x4(r30)
    lfs f0, 0xc(r1)
    stfs f0, 0x0(r31)
    lfs f0, 0x10(r1)
    stfs f0, 0x4(r31)
    lfs f0, 0x14(r1)
    stfs f0, 0x8(r31)
    lfs f0, 0x18(r1)
    stfs f0, 0xc(r31)
    b lbl_80074C30
lbl_80074C20:
    addi r26, r26, 0x1
    addi r28, r28, 0x2
    cmpwi r26, 0x8
    blt lbl_80074A80
lbl_80074C30:
    cmpwi r25, 0x0
    bne lbl_80074C44
    lwz r0, 0x4(r30)
    rlwinm r0, r0, 0, 24, 22
    stw r0, 0x4(r30)
lbl_80074C44:
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    lmw r25, 0x34(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_80074C60() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    mr. r10, r3
    stw r0, 0x24(r1)
    li r0, 0x0
    stw r31, 0x1c(r1)
    mr r31, r7
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r9
    stw r0, 0x10(r7)
    stw r0, 0xc(r7)
    bne lbl_80074C9C
    li r3, 0x0
    b lbl_80074D48
lbl_80074C9C:
    lwz r0, 0x34(r10)
    cmpwi r0, 0x0
    beq lbl_80074CB0
    clrrwi. r0, r0, 31
    beq lbl_80074CB8
lbl_80074CB0:
    li r3, 0x0
    b lbl_80074D48
lbl_80074CB8:
    lwz r3, 0x3c(r10)
    slwi r0, r4, 6
    add r7, r3, r0
    lwz r0, 0x0(r7)
    clrlwi. r0, r0, 30
    beq lbl_80074CD8
    li r3, 0x0
    b lbl_80074D48
lbl_80074CD8:
    lwz r30, 0x124(r8)
    lwz r3, 0x30(r30)
    and. r0, r3, r6
    bne lbl_80074D44
    and. r0, r3, r5
    beq lbl_80074D44
    cmplw r30, r10
    bne lbl_80074D04
    lwz r0, 0x2c(r30)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_80074D44
lbl_80074D04:
    li r0, 0x0
    mr r3, r30
    stw r0, 0xc(r30)
    mr r4, r10
    mr r5, r7
    bl fn_80074D64
    stw r3, 0x0(r29)
    lwz r0, 0x0(r29)
    cmplwi r0, 0x0
    beq lbl_80074D44
    lwz r0, 0xc(r31)
    stw r0, 0xc(r30)
    stw r30, 0xc(r31)
    lwz r3, 0x10(r31)
    addi r0, r3, 0x1
    stw r0, 0x10(r31)
lbl_80074D44:
    lwz r3, 0xc(r31)
lbl_80074D48:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80074D64() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r5
    stw r28, 0x10(r1)
    mr r28, r3
    lwz r0, 0x34(r3)
    lwz r30, 0x3c(r3)
    cmpwi r0, 0x0
    beq lbl_80074DA0
    clrrwi. r0, r0, 31
    beq lbl_80074DA8
lbl_80074DA0:
    li r3, 0x0
    b lbl_80074E48
lbl_80074DA8:
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80074E44
    li r31, 0x0
    b lbl_80074E38
lbl_80074DBC:
    cmplw r29, r30
    lwz r3, 0x0(r30)
    beq lbl_80074E30
    clrlwi. r0, r3, 30
    bne lbl_80074E30
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_80074E00
    lfs f0, lbl_80279110(r2)
    mr r3, r29
    mr r4, r30
    addi r5, r30, 0x10
    stfs f0, 0x1c(r30)
    bl fn_80075158
    cmplwi r3, 0x0
    beq lbl_80074E30
    li r3, 0x1
    b lbl_80074E48
lbl_80074E00:
    rlwinm. r0, r3, 0, 22, 22
    beq lbl_80074E30
    lfs f0, lbl_80279110(r2)
    mr r3, r30
    mr r4, r29
    addi r5, r30, 0x10
    stfs f0, 0x1c(r30)
    bl fn_80074E68
    cmpwi r3, 0x0
    beq lbl_80074E30
    li r3, 0x1
    b lbl_80074E48
lbl_80074E30:
    addi r31, r31, 0x1
    addi r30, r30, 0x40
lbl_80074E38:
    lwz r0, 0x34(r28)
    cmpw r31, r0
    blt lbl_80074DBC
lbl_80074E44:
    li r3, 0x0
lbl_80074E48:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80074E68() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    lwz r6, 0x4(r3)
    mr r30, r4
    lwz r4, 0xc(r3)
    mr r31, r5
    lfs f8, 0xc(r6)
    lfs f5, 0xc(r4)
    lfs f7, 0x1c(r6)
    lfs f4, 0x1c(r4)
    fsubs f2, f5, f8
    lfs f6, 0x2c(r6)
    lfs f3, 0x2c(r4)
    fsubs f1, f4, f7
    lwz r0, 0x0(r30)
    fsubs f0, f3, f6
    stfs f8, 0x20(r1)
    rlwinm. r0, r0, 0, 20, 20
    lfs f31, 0x2c(r3)
    stfs f7, 0x24(r1)
    stfs f6, 0x28(r1)
    stfs f5, 0x8(r1)
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
    beq lbl_80074F0C
    lwz r3, 0x4(r30)
    lfs f0, 0xc(r3)
    stfs f0, 0x14(r1)
    lfs f0, 0x1c(r3)
    stfs f0, 0x18(r1)
    lfs f0, 0x2c(r3)
    stfs f0, 0x1c(r1)
    b lbl_80074F34
lbl_80074F0C:
    lfs f0, 0x20(r30)
    addi r4, r1, 0x14
    mr r5, r4
    stfs f0, 0x14(r1)
    lfs f0, 0x24(r30)
    stfs f0, 0x18(r1)
    lfs f0, 0x28(r30)
    stfs f0, 0x1c(r1)
    lwz r3, 0x4(r30)
    bl PSMTXMultVec
lbl_80074F34:
    lfs f8, 0x14(r1)
    lfs f9, 0x20(r1)
    lfs f10, 0x18(r1)
    lfs f11, 0x24(r1)
    fsubs f0, f8, f9
    lfs f6, 0x2c(r1)
    lfs f5, 0x30(r1)
    fsubs f1, f10, f11
    lfs f12, 0x1c(r1)
    fmuls f2, f6, f0
    lfs f13, 0x28(r1)
    fmuls f0, f5, f5
    fmuls f1, f5, f1
    fsubs f3, f12, f13
    lfs f7, 0x34(r1)
    fmadds f0, f6, f6, f0
    lfs f4, 0x2c(r30)
    fadds f2, f2, f1
    fmuls f3, f7, f3
    fmadds f1, f7, f7, f0
    lfs f0, lbl_802791C8(r2)
    fadds f31, f31, f4
    fadds f2, f3, f2
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    blt lbl_80074FA8
    lfs f0, lbl_802791CC(r2)
    fcmpo cr0, f1, f0
    ble lbl_80074FB0
lbl_80074FA8:
    li r3, 0x0
    b lbl_80075138
lbl_80074FB0:
    fmadds f0, f5, f1, f11
    lfd f3, lbl_802791D0(r2)
    fmadds f2, f6, f1, f9
    fmadds f1, f7, f1, f13
    fsubs f0, f0, f10
    fsubs f6, f2, f8
    fsubs f7, f1, f12
    fmuls f1, f0, f0
    fmadds f1, f6, f6, f1
    fmadds f5, f7, f7, f1
    fcmpo cr0, f5, f3
    ble lbl_80075034
    frsqrte f2, f5
    lfd f4, lbl_802791D8(r2)
    lfd f3, lbl_802791E0(r2)
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f5, f1, f3
    fmul f2, f2, f1
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f5, f1, f3
    fmul f2, f2, f1
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f5, f1, f3
    fmul f2, f2, f1
    fmul f1, f2, f2
    fmul f2, f4, f2
    fnmsub f1, f5, f1, f3
    fmul f1, f2, f1
    fmul f3, f5, f1
    b lbl_8007505C
lbl_80075034:
    fcmpu cr0, f3, f5
    bne lbl_80075040
    b lbl_8007505C
lbl_80075040:
    fcmpu cr0, f5, f3
    beq lbl_80075054
    lis r3, __float_nan@ha
    lfs f3, __float_nan@l(r3)
    b lbl_8007505C
lbl_80075054:
    lis r3, __float_huge@ha
    lfs f3, __float_huge@l(r3)
lbl_8007505C:
    frsp f1, f3
    fcmpo cr0, f1, f31
    ble lbl_80075070
    li r3, 0x0
    b lbl_80075138
lbl_80075070:
    stfs f6, 0x0(r31)
    fsubs f1, f31, f1
    mr r3, r31
    stfs f0, 0x4(r31)
    stfs f7, 0x8(r31)
    stfs f1, 0xc(r31)
    bl PSVECMag
    lfs f0, lbl_80279110(r2)
    fcmpu cr0, f0, f1
    beq lbl_800750C8
    lfs f2, lbl_80279114(r2)
    lfs f0, 0x0(r31)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x0(r31)
    lfs f0, 0x4(r31)
    fmuls f0, f0, f1
    stfs f0, 0x4(r31)
    lfs f0, 0x8(r31)
    fmuls f0, f0, f1
    stfs f0, 0x8(r31)
    b lbl_8007510C
lbl_800750C8:
    lfs f1, 0x0(r31)
    mr r3, r31
    lfs f0, lbl_802791C4(r2)
    fadds f0, f1, f0
    stfs f0, 0x0(r31)
    bl PSVECMag
    lfs f2, lbl_80279114(r2)
    lfs f0, 0x0(r31)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x0(r31)
    lfs f0, 0x4(r31)
    fmuls f0, f0, f1
    stfs f0, 0x4(r31)
    lfs f0, 0x8(r31)
    fmuls f0, f0, f1
    stfs f0, 0x8(r31)
lbl_8007510C:
    lfs f1, 0xc(r31)
    li r3, 0x1
    lfs f0, 0x0(r31)
    fmuls f0, f0, f1
    stfs f0, 0x0(r31)
    lfs f0, 0x4(r31)
    fmuls f0, f0, f1
    stfs f0, 0x4(r31)
    lfs f0, 0x8(r31)
    fmuls f0, f0, f1
    stfs f0, 0x8(r31)
lbl_80075138:
    psq_l f31, 0x48(r1), 0, 0
    lwz r0, 0x54(r1)
    lfd f31, 0x40(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_80075158() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    stw r29, 0x34(r1)
    lwz r0, 0x0(r3)
    mr r29, r3
    mr r30, r4
    mr r31, r5
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_800751B0
    lwz r3, 0x4(r29)
    lfs f0, 0xc(r3)
    stfs f0, 0x18(r1)
    lfs f0, 0x1c(r3)
    stfs f0, 0x1c(r1)
    lfs f0, 0x2c(r3)
    stfs f0, 0x20(r1)
    b lbl_800751D8
lbl_800751B0:
    lfs f0, 0x20(r29)
    addi r4, r1, 0x18
    mr r5, r4
    stfs f0, 0x18(r1)
    lfs f0, 0x24(r29)
    stfs f0, 0x1c(r1)
    lfs f0, 0x28(r29)
    stfs f0, 0x20(r1)
    lwz r3, 0x4(r29)
    bl PSMTXMultVec
lbl_800751D8:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_80075204
    lwz r3, 0x4(r30)
    lfs f0, 0xc(r3)
    stfs f0, 0x8(r1)
    lfs f0, 0x1c(r3)
    stfs f0, 0xc(r1)
    lfs f0, 0x2c(r3)
    stfs f0, 0x10(r1)
    b lbl_8007522C
lbl_80075204:
    lfs f0, 0x20(r30)
    addi r4, r1, 0x8
    mr r5, r4
    stfs f0, 0x8(r1)
    lfs f0, 0x24(r30)
    stfs f0, 0xc(r1)
    lfs f0, 0x28(r30)
    stfs f0, 0x10(r1)
    lwz r3, 0x4(r30)
    bl PSMTXMultVec
lbl_8007522C:
    lfs f1, 0x18(r1)
    mr r3, r31
    lfs f0, 0x8(r1)
    lfs f3, 0x2c(r29)
    lfs f2, 0x2c(r30)
    fsubs f0, f1, f0
    fadds f31, f3, f2
    stfs f0, 0x0(r31)
    lfs f1, 0x1c(r1)
    lfs f0, 0xc(r1)
    fsubs f0, f1, f0
    stfs f0, 0x4(r31)
    lfs f1, 0x20(r1)
    lfs f0, 0x10(r1)
    fsubs f0, f1, f0
    stfs f0, 0x8(r31)
    bl PSVECMag
    fcmpo cr0, f1, f31
    cror eq, gt, eq
    bne lbl_80075284
    li r3, 0x0
    b lbl_80075340
lbl_80075284:
    fsubs f0, f31, f1
    mr r3, r31
    stfs f0, 0xc(r31)
    bl PSVECMag
    lfs f0, lbl_80279110(r2)
    fcmpu cr0, f0, f1
    beq lbl_800752D0
    lfs f2, lbl_80279114(r2)
    lfs f0, 0x0(r31)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x0(r31)
    lfs f0, 0x4(r31)
    fmuls f0, f0, f1
    stfs f0, 0x4(r31)
    lfs f0, 0x8(r31)
    fmuls f0, f0, f1
    stfs f0, 0x8(r31)
    b lbl_80075314
lbl_800752D0:
    lfs f1, 0x0(r31)
    mr r3, r31
    lfs f0, lbl_802791C4(r2)
    fadds f0, f1, f0
    stfs f0, 0x0(r31)
    bl PSVECMag
    lfs f2, lbl_80279114(r2)
    lfs f0, 0x0(r31)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x0(r31)
    lfs f0, 0x4(r31)
    fmuls f0, f0, f1
    stfs f0, 0x4(r31)
    lfs f0, 0x8(r31)
    fmuls f0, f0, f1
    stfs f0, 0x8(r31)
lbl_80075314:
    lfs f1, 0xc(r31)
    li r3, 0x1
    lfs f0, 0x0(r31)
    fmuls f0, f0, f1
    stfs f0, 0x0(r31)
    lfs f0, 0x4(r31)
    fmuls f0, f0, f1
    stfs f0, 0x4(r31)
    lfs f0, 0x8(r31)
    fmuls f0, f0, f1
    stfs f0, 0x8(r31)
lbl_80075340:
    psq_l f31, 0x48(r1), 0, 0
    lwz r0, 0x54(r1)
    lfd f31, 0x40(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_80075364() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r3
    stw r30, 0x38(r1)
    mr r30, r5
    stw r29, 0x34(r1)
    mr r29, r4
    lwz r0, 0x4(r3)
    lwz r3, 0xc(r3)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_8007548C
    lha r3, 0x20(r3)
    extsh. r0, r3
    blt lbl_80075444
    mulli r0, r3, 0xb4
    add r3, r29, r0
    lwz r3, 0xa8(r3)
    bl fn_80087B40
    addi r4, r1, 0x18
    bl maybeLoadBonePosition
    mulli r0, r30, 0xb4
    add r3, r29, r0
    lwz r3, 0xa8(r3)
    bl fn_80087B40
    addi r4, r1, 0x8
    bl maybeLoadBonePosition
    lfs f1, 0x18(r1)
    addi r3, r1, 0x18
    lfs f0, 0x8(r1)
    mr r4, r3
    lfs f3, 0x1c(r1)
    li r5, 0x78
    lfs f2, 0xc(r1)
    fsubs f4, f1, f0
    lfs f1, 0x20(r1)
    lfs f0, 0x10(r1)
    fsubs f2, f3, f2
    stfs f4, 0x18(r1)
    fsubs f0, f1, f0
    stfs f2, 0x1c(r1)
    stfs f0, 0x20(r1)
    bl fn_80087D6C
    lis r4, lbl_8022342C@ha
    addi r3, r1, 0x18
    addi r4, r4, lbl_8022342C@l
    mr r5, r3
    addi r4, r4, 0x9c0
    bl fn_80087F84
    addi r3, r1, 0x18
    mr r4, r3
    bl fn_80076330
    lfs f0, 0x1c(r1)
    stfs f0, 0x54(r31)
    b lbl_80075480
lbl_80075444:
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x2c(r1)
    lfd f2, lbl_80279170(r2)
    stw r0, 0x28(r1)
    lfs f0, lbl_8027918C(r2)
    lfd f1, 0x28(r1)
    fsub f1, f1, f2
    fabs f1, f1
    frsp f1, f1
    fcmpo cr0, f1, f0
    ble lbl_8007547C
    lfs f0, lbl_80279188(r2)
    fsubs f1, f1, f0
lbl_8007547C:
    stfs f1, 0x54(r31)
lbl_80075480:
    lwz r0, 0x4(r31)
    rlwinm r0, r0, 0, 28, 26
    stw r0, 0x4(r31)
lbl_8007548C:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_800754A8() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stmw r27, 0x2c(r1)
    mr r28, r3
    mr r29, r4
    mr r27, r5
    mr r30, r6
    lwz r31, 0xc(r3)
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_800755F4
    lha r0, 0x22(r31)
    clrlwi r0, r0, 24
    mulli r0, r0, 0xb4
    add r3, r29, r0
    lwz r3, 0xa8(r3)
    bl fn_80087B40
    addi r4, r1, 0x14
    bl maybeLoadBonePosition
    lha r0, 0x22(r31)
    extrwi r0, r0, 8, 16
    mulli r0, r0, 0xb4
    add r3, r29, r0
    lwz r3, 0xa8(r3)
    bl fn_80087B40
    addi r4, r1, 0x8
    bl maybeLoadBonePosition
    lfs f3, 0x14(r1)
    mulli r0, r27, 0xb4
    lfs f0, 0x8(r1)
    lfs f2, 0x18(r1)
    lfs f1, 0xc(r1)
    fadds f5, f3, f0
    lfs f0, lbl_80279140(r2)
    add r3, r29, r0
    fadds f4, f2, f1
    lfs f3, 0x1c(r1)
    lfs f1, 0x10(r1)
    fmuls f2, f5, f0
    stfs f5, 0x14(r1)
    fadds f3, f3, f1
    fmuls f1, f4, f0
    stfs f4, 0x18(r1)
    fmuls f0, f3, f0
    stfs f3, 0x1c(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    lwz r3, 0xa8(r3)
    bl fn_80087B40
    addi r4, r1, 0x8
    bl maybeLoadBonePosition
    lfs f3, 0x8(r1)
    lfs f0, 0x14(r1)
    lfs f2, 0xc(r1)
    lfs f1, 0x18(r1)
    fsubs f5, f3, f0
    lfs f0, lbl_80279130(r2)
    fsubs f4, f2, f1
    lfs f3, 0x10(r1)
    lfs f1, 0x1c(r1)
    fmuls f2, f5, f0
    stfs f5, 0x14(r1)
    fsubs f3, f3, f1
    fmuls f1, f4, f0
    stfs f4, 0x18(r1)
    fmuls f0, f3, f0
    stfs f3, 0x1c(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    lfs f0, 0x0(r30)
    fadds f0, f0, f2
    stfs f0, 0x0(r30)
    lfs f1, 0x4(r30)
    lfs f0, 0x18(r1)
    fadds f0, f1, f0
    stfs f0, 0x4(r30)
    lfs f1, 0x8(r30)
    lfs f0, 0x1c(r1)
    fadds f0, f1, f0
    stfs f0, 0x8(r30)
lbl_800755F4:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_80075678
    lha r0, 0x22(r31)
    cmpwi r0, 0x0
    beq lbl_80075610
    b lbl_80075678
lbl_80075610:
    lwz r3, 0xa8(r29)
    bl fn_80087B40
    addi r5, r1, 0x14
    li r4, 0x79
    bl fn_80088248
    lfs f3, 0x6c(r28)
    lfs f2, 0x14(r1)
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    lfs f0, 0x0(r30)
    fadds f0, f0, f2
    stfs f0, 0x0(r30)
    lfs f1, 0x4(r30)
    lfs f0, 0x18(r1)
    fadds f0, f1, f0
    stfs f0, 0x4(r30)
    lfs f1, 0x8(r30)
    lfs f0, 0x1c(r1)
    fadds f0, f1, f0
    stfs f0, 0x8(r30)
lbl_80075678:
    lmw r27, 0x2c(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8007568C() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stmw r26, 0x38(r1)
    mr r30, r3
    mr r26, r4
    mr r27, r5
    lwz r3, 0x50(r3)
    lwz r31, 0xc(r30)
    cmplwi r3, 0x0
    beq lbl_800756D4
    bl fn_80087B40
    lis r5, lbl_8022342C@ha
    addi r4, r26, 0x74
    addi r5, r5, lbl_8022342C@l
    addi r5, r5, 0x990
    bl PSMTXConcat
    b lbl_800756E8
lbl_800756D4:
    lis r4, lbl_8022342C@ha
    addi r3, r26, 0x74
    addi r4, r4, lbl_8022342C@l
    addi r4, r4, 0x990
    bl PSMTXCopy
lbl_800756E8:
    lis r4, lbl_8022342C@ha
    addi r3, r1, 0x8
    addi r5, r4, lbl_8022342C@l
    addi r29, r5, 0x990
    lfs f10, 0x994(r5)
    lfs f11, 0x990(r5)
    addi r28, r5, 0x9c0
    lfs f9, 0x998(r5)
    mr r4, r28
    lfs f8, 0x9a0(r5)
    lfs f7, 0x9a4(r5)
    lfs f6, 0x9a8(r5)
    lfs f5, 0x9b0(r5)
    lfs f4, 0x9b4(r5)
    lfs f3, 0x9b8(r5)
    lfs f2, 0x99c(r5)
    lfs f1, 0x9ac(r5)
    lfs f0, 0x9bc(r5)
    stfs f11, 0x8(r1)
    stfs f10, 0x18(r1)
    stfs f9, 0x28(r1)
    stfs f8, 0xc(r1)
    stfs f7, 0x1c(r1)
    stfs f6, 0x2c(r1)
    stfs f5, 0x10(r1)
    stfs f4, 0x20(r1)
    stfs f3, 0x30(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x34(r1)
    bl PSMTXCopy
    lis r4, lbl_8022342C@ha
    mr r3, r29
    addi r4, r4, lbl_8022342C@l
    addi r4, r4, 0x9f0
    bl PSMTXCopy
    mr r3, r29
    bl fn_80088100
    mr r3, r28
    bl fn_80088100
    lwz r3, 0xa8(r26)
    bl fn_80087B40
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    addi r28, r4, 0xbe0
    mr r4, r28
    bl maybeLoadBonePosition
    cmplwi r27, 0x0
    beq lbl_800757B8
    lwz r0, 0x40(r27)
    cmplwi r0, 0x0
    beq lbl_800757F4
lbl_800757B8:
    lfs f2, 0x44(r30)
    lis r3, lbl_8022342C@ha
    lfs f0, 0x0(r28)
    addi r3, r3, lbl_8022342C@l
    lfs f1, 0x4(r28)
    fsubs f2, f2, f0
    lfs f0, 0x8(r28)
    stfs f2, 0xbf0(r3)
    lfs f2, 0x48(r30)
    fsubs f1, f2, f1
    stfs f1, 0xbf4(r3)
    lfs f1, 0x4c(r30)
    fsubs f0, f1, f0
    stfs f0, 0xbf8(r3)
    b lbl_8007588C
lbl_800757F4:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r4, 0x24(r3)
    rlwinm. r0, r4, 0, 25, 26
    bne lbl_80075824
    lwz r3, 0x64(r3)
    rlwinm. r0, r3, 0, 25, 26
    bne lbl_80075824
    rlwinm. r0, r4, 0, 8, 9
    bne lbl_80075824
    rlwinm. r0, r3, 0, 8, 9
    beq lbl_80075854
lbl_80075824:
    lfs f0, 0x44(r30)
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    fsubs f0, f0, f0
    stfs f0, 0xbf0(r3)
    lfs f0, 0x48(r30)
    fsubs f0, f0, f0
    stfs f0, 0xbf4(r3)
    lfs f0, 0x4c(r30)
    fsubs f0, f0, f0
    stfs f0, 0xbf8(r3)
    b lbl_8007588C
lbl_80075854:
    lfs f2, 0x44(r30)
    lis r3, lbl_8022342C@ha
    lfs f0, 0x0(r28)
    addi r3, r3, lbl_8022342C@l
    lfs f1, 0x4(r28)
    fsubs f2, f2, f0
    lfs f0, 0x8(r28)
    stfs f2, 0xbf0(r3)
    lfs f2, 0x48(r30)
    fsubs f1, f2, f1
    stfs f1, 0xbf4(r3)
    lfs f1, 0x4c(r30)
    fsubs f0, f1, f0
    stfs f0, 0xbf8(r3)
lbl_8007588C:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80075910
    lis r3, lbl_8022342C@ha
    lfs f3, 0x24(r30)
    addi r3, r3, lbl_8022342C@l
    lfs f1, lbl_80279150(r2)
    lfs f0, 0xbf0(r3)
    lfs f2, 0xbf4(r3)
    fadds f0, f0, f3
    lfs f4, 0xbf8(r3)
    stfs f0, 0xb60(r3)
    fadds f3, f3, f0
    lfs f5, 0x28(r30)
    fmuls f0, f3, f1
    fadds f2, f2, f5
    stfs f2, 0xb64(r3)
    fadds f2, f5, f2
    lfs f5, 0x2c(r30)
    fadds f4, f4, f5
    stfs f3, 0xb70(r3)
    stfs f2, 0xb74(r3)
    fadds f2, f5, f4
    stfs f4, 0xb68(r3)
    stfs f2, 0xb78(r3)
    stfs f0, 0x24(r30)
    lfs f0, 0xb74(r3)
    fmuls f0, f0, f1
    stfs f0, 0x28(r30)
    lfs f0, 0xb78(r3)
    fmuls f0, f0, f1
    stfs f0, 0x2c(r30)
    b lbl_80075938
lbl_80075910:
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lfs f3, 0xbf0(r3)
    lfs f2, 0xbf4(r3)
    lfs f1, 0xbf8(r3)
    lfs f0, 0xbfc(r3)
    stfs f3, 0xb60(r3)
    stfs f2, 0xb64(r3)
    stfs f1, 0xb68(r3)
    stfs f0, 0xb6c(r3)
lbl_80075938:
    lfd f1, lbl_80279158(r2)
    lis r3, lbl_8022342C@ha
    lfs f0, 0x8(r31)
    addi r3, r3, lbl_8022342C@l
    lfs f2, 0xb60(r3)
    fmul f3, f1, f0
    lfs f1, 0xb64(r3)
    lfs f0, 0xb68(r3)
    frsp f3, f3
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0xb60(r3)
    stfs f1, 0xb64(r3)
    stfs f0, 0xb68(r3)
    lmw r26, 0x38(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_80075988() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stmw r26, 0x38(r1)
    mr r30, r3
    mr r26, r4
    mr r27, r5
    lwz r3, 0x50(r3)
    lwz r31, 0xc(r30)
    cmplwi r3, 0x0
    beq lbl_800759D0
    bl fn_80087B40
    lis r5, lbl_8022342C@ha
    addi r4, r26, 0x74
    addi r5, r5, lbl_8022342C@l
    addi r5, r5, 0x990
    bl PSMTXConcat
    b lbl_800759E4
lbl_800759D0:
    lis r4, lbl_8022342C@ha
    addi r3, r26, 0x74
    addi r4, r4, lbl_8022342C@l
    addi r4, r4, 0x990
    bl PSMTXCopy
lbl_800759E4:
    lis r4, lbl_8022342C@ha
    addi r3, r1, 0x8
    addi r5, r4, lbl_8022342C@l
    addi r29, r5, 0x990
    lfs f10, 0x994(r5)
    lfs f11, 0x990(r5)
    addi r28, r5, 0x9c0
    lfs f9, 0x998(r5)
    mr r4, r28
    lfs f8, 0x9a0(r5)
    lfs f7, 0x9a4(r5)
    lfs f6, 0x9a8(r5)
    lfs f5, 0x9b0(r5)
    lfs f4, 0x9b4(r5)
    lfs f3, 0x9b8(r5)
    lfs f2, 0x99c(r5)
    lfs f1, 0x9ac(r5)
    lfs f0, 0x9bc(r5)
    stfs f11, 0x8(r1)
    stfs f10, 0x18(r1)
    stfs f9, 0x28(r1)
    stfs f8, 0xc(r1)
    stfs f7, 0x1c(r1)
    stfs f6, 0x2c(r1)
    stfs f5, 0x10(r1)
    stfs f4, 0x20(r1)
    stfs f3, 0x30(r1)
    stfs f2, 0x14(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x34(r1)
    bl PSMTXCopy
    lis r4, lbl_8022342C@ha
    mr r3, r29
    addi r4, r4, lbl_8022342C@l
    addi r4, r4, 0x9f0
    bl PSMTXCopy
    mr r3, r29
    bl fn_80088100
    mr r3, r28
    bl fn_80088100
    lwz r3, 0xa8(r26)
    bl fn_80087B40
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    addi r28, r4, 0xbe0
    mr r4, r28
    bl maybeLoadBonePosition
    cmplwi r27, 0x0
    beq lbl_80075AB4
    lwz r0, 0x40(r27)
    cmplwi r0, 0x0
    beq lbl_80075AF0
lbl_80075AB4:
    lfs f2, 0x44(r30)
    lis r3, lbl_8022342C@ha
    lfs f0, 0x0(r28)
    addi r3, r3, lbl_8022342C@l
    lfs f1, 0x4(r28)
    fsubs f2, f2, f0
    lfs f0, 0x8(r28)
    stfs f2, 0xbf0(r3)
    lfs f2, 0x48(r30)
    fsubs f1, f2, f1
    stfs f1, 0xbf4(r3)
    lfs f1, 0x4c(r30)
    fsubs f0, f1, f0
    stfs f0, 0xbf8(r3)
    b lbl_80075B88
lbl_80075AF0:
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r4, 0x24(r3)
    rlwinm. r0, r4, 0, 25, 26
    bne lbl_80075B20
    lwz r3, 0x64(r3)
    rlwinm. r0, r3, 0, 25, 26
    bne lbl_80075B20
    rlwinm. r0, r4, 0, 8, 9
    bne lbl_80075B20
    rlwinm. r0, r3, 0, 8, 9
    beq lbl_80075B50
lbl_80075B20:
    lfs f0, 0x44(r30)
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    fsubs f0, f0, f0
    stfs f0, 0xbf0(r3)
    lfs f0, 0x48(r30)
    fsubs f0, f0, f0
    stfs f0, 0xbf4(r3)
    lfs f0, 0x4c(r30)
    fsubs f0, f0, f0
    stfs f0, 0xbf8(r3)
    b lbl_80075B88
lbl_80075B50:
    lfs f2, 0x44(r30)
    lis r3, lbl_8022342C@ha
    lfs f0, 0x0(r28)
    addi r3, r3, lbl_8022342C@l
    lfs f1, 0x4(r28)
    fsubs f2, f2, f0
    lfs f0, 0x8(r28)
    stfs f2, 0xbf0(r3)
    lfs f2, 0x48(r30)
    fsubs f1, f2, f1
    stfs f1, 0xbf4(r3)
    lfs f1, 0x4c(r30)
    fsubs f0, f1, f0
    stfs f0, 0xbf8(r3)
lbl_80075B88:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_80075C0C
    lis r3, lbl_8022342C@ha
    lfs f3, 0x24(r30)
    addi r3, r3, lbl_8022342C@l
    lfs f1, lbl_80279150(r2)
    lfs f0, 0xbf0(r3)
    lfs f2, 0xbf4(r3)
    fadds f0, f0, f3
    lfs f4, 0xbf8(r3)
    stfs f0, 0xb60(r3)
    fadds f3, f3, f0
    lfs f5, 0x28(r30)
    fmuls f0, f3, f1
    fadds f2, f2, f5
    stfs f2, 0xb64(r3)
    fadds f2, f5, f2
    lfs f5, 0x2c(r30)
    fadds f4, f4, f5
    stfs f3, 0xb70(r3)
    stfs f2, 0xb74(r3)
    fadds f2, f5, f4
    stfs f4, 0xb68(r3)
    stfs f2, 0xb78(r3)
    stfs f0, 0x24(r30)
    lfs f0, 0xb74(r3)
    fmuls f0, f0, f1
    stfs f0, 0x28(r30)
    lfs f0, 0xb78(r3)
    fmuls f0, f0, f1
    stfs f0, 0x2c(r30)
    b lbl_80075C34
lbl_80075C0C:
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lfs f3, 0xbf0(r3)
    lfs f2, 0xbf4(r3)
    lfs f1, 0xbf8(r3)
    lfs f0, 0xbfc(r3)
    stfs f3, 0xb60(r3)
    stfs f2, 0xb64(r3)
    stfs f1, 0xb68(r3)
    stfs f0, 0xb6c(r3)
lbl_80075C34:
    lfd f1, lbl_80279158(r2)
    lis r3, lbl_8022342C@ha
    lfs f0, 0x8(r31)
    addi r3, r3, lbl_8022342C@l
    lfs f2, 0xb60(r3)
    fmul f3, f1, f0
    lfs f1, 0xb64(r3)
    lfs f0, 0xb68(r3)
    frsp f3, f3
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0xb60(r3)
    stfs f1, 0xb64(r3)
    stfs f0, 0xb68(r3)
    lmw r26, 0x38(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_80075C84() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r4
    addi r4, r1, 0x8
    bl fn_80075F90
    lis r3, lbl_8022342C@ha
    mr r5, r31
    addi r3, r3, lbl_8022342C@l
    addi r4, r1, 0x8
    addi r3, r3, 0x9f0
    bl PSMTXConcat
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_80075CCC() {
    nofralloc
    stwu r1, -0x90(r1)
    stfd f31, 0x80(r1)
    psq_st f31, 0x88(r1), 0, 0
    stfd f30, 0x70(r1)
    psq_st f30, 0x78(r1), 0, 0
    stfd f29, 0x60(r1)
    psq_st f29, 0x68(r1), 0, 0
    stfd f28, 0x50(r1)
    psq_st f28, 0x58(r1), 0, 0
    stfd f27, 0x40(r1)
    psq_st f27, 0x48(r1), 0, 0
    lfs f0, lbl_80279114(r2)
    lfs f3, 0x0(r4)
    fdivs f1, f0, f1
    lfs f0, 0x24(r3)
    lfs f6, 0x4(r4)
    lfs f2, 0x28(r3)
    lfs f5, 0x8(r4)
    lfs f4, 0x2c(r3)
    fsubs f8, f3, f0
    lfs f3, 0xc(r4)
    fsubs f7, f6, f2
    lfs f2, 0x30(r3)
    fsubs f6, f5, f4
    lfs f4, 0x10(r4)
    fsubs f5, f3, f2
    lfs f2, 0x4(r3)
    lfs f3, 0x14(r4)
    fmuls f12, f8, f1
    fsubs f4, f4, f2
    lfs f2, 0x8(r3)
    fsubs f30, f3, f2
    stfs f8, 0x28(r1)
    lfs f3, 0x18(r4)
    fmuls f11, f7, f1
    lfs f2, 0xc(r3)
    fmuls f10, f6, f1
    fsubs f13, f3, f2
    stfs f7, 0x2c(r1)
    lfs f3, 0x1c(r4)
    fmuls f9, f5, f1
    lfs f2, 0x10(r3)
    fmuls f8, f4, f1
    fsubs f27, f3, f2
    stfs f6, 0x30(r1)
    lfs f3, 0x20(r4)
    fmuls f7, f30, f1
    lfs f2, 0x14(r3)
    fmuls f6, f13, f1
    fsubs f28, f3, f2
    stfs f5, 0x34(r1)
    lfs f3, 0x24(r4)
    fmuls f5, f27, f1
    lfs f2, 0x18(r3)
    stfs f4, 0x18(r1)
    fsubs f29, f3, f2
    lfs f3, 0x28(r4)
    lfs f2, 0x1c(r3)
    fmuls f4, f28, f1
    stfs f30, 0x1c(r1)
    fsubs f30, f3, f2
    stfs f13, 0x20(r1)
    fmuls f3, f29, f1
    lfs f31, 0x2c(r4)
    lfs f13, 0x20(r3)
    fmuls f2, f30, f1
    stfs f27, 0x24(r1)
    fsubs f13, f31, f13
    stfs f28, 0x8(r1)
    stfs f29, 0xc(r1)
    stfs f30, 0x10(r1)
    stfs f13, 0x14(r1)
    stfs f12, 0x28(r1)
    stfs f11, 0x2c(r1)
    stfs f10, 0x30(r1)
    stfs f9, 0x34(r1)
    stfs f8, 0x18(r1)
    stfs f7, 0x1c(r1)
    stfs f6, 0x20(r1)
    stfs f5, 0x24(r1)
    stfs f4, 0x8(r1)
    stfs f3, 0xc(r1)
    stfs f2, 0x10(r1)
    fadds f0, f0, f12
    fmuls f1, f13, f1
    stfs f0, 0x24(r3)
    lfs f0, 0x28(r3)
    stfs f1, 0x14(r1)
    fadds f0, f0, f11
    stfs f0, 0x28(r3)
    lfs f0, 0x2c(r3)
    fadds f0, f0, f10
    stfs f0, 0x2c(r3)
    lfs f0, 0x30(r3)
    fadds f0, f0, f9
    stfs f0, 0x30(r3)
    lfs f0, 0x4(r3)
    fadds f0, f0, f8
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r3)
    fadds f0, f0, f7
    stfs f0, 0x8(r3)
    lfs f0, 0xc(r3)
    fadds f0, f0, f6
    stfs f0, 0xc(r3)
    lfs f0, 0x10(r3)
    fadds f0, f0, f5
    stfs f0, 0x10(r3)
    lfs f0, 0x14(r3)
    fadds f0, f0, f4
    stfs f0, 0x14(r3)
    lfs f0, 0x18(r3)
    fadds f0, f0, f3
    stfs f0, 0x18(r3)
    lfs f0, 0x1c(r3)
    fadds f0, f0, f2
    stfs f0, 0x1c(r3)
    lfs f0, 0x20(r3)
    fadds f0, f0, f1
    stfs f0, 0x20(r3)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1c0
    stw r0, 0x0(r3)
    psq_l f31, 0x88(r1), 0, 0
    lfd f31, 0x80(r1)
    psq_l f30, 0x78(r1), 0, 0
    lfd f30, 0x70(r1)
    psq_l f29, 0x68(r1), 0, 0
    lfd f29, 0x60(r1)
    psq_l f28, 0x58(r1), 0, 0
    lfd f28, 0x50(r1)
    psq_l f27, 0x48(r1), 0, 0
    lfd f27, 0x40(r1)
    addi r1, r1, 0x90
    blr
}

asm void fn_80075EE8() {
    nofralloc
    lfs f0, 0x0(r3)
    fadds f0, f0, f2
    stfs f0, 0x0(r3)
    lfs f0, 0x0(r3)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    beq lbl_80075F10
    lfs f0, lbl_80279110(r2)
    fcmpu cr0, f2, f0
    bne lbl_80075F18
lbl_80075F10:
    li r3, 0x1
    blr
lbl_80075F18:
    li r3, 0x0
    blr
}

asm void fn_80075F20() {
    nofralloc
    lfs f0, 0x0(r4)
    stfs f0, 0x24(r3)
    lfs f0, 0x4(r4)
    stfs f0, 0x28(r3)
    lfs f0, 0x8(r4)
    stfs f0, 0x2c(r3)
    lfs f0, 0xc(r4)
    stfs f0, 0x30(r3)
    lfs f0, 0x10(r4)
    stfs f0, 0x4(r3)
    lfs f0, 0x14(r4)
    stfs f0, 0x8(r3)
    lfs f0, 0x18(r4)
    stfs f0, 0xc(r3)
    lfs f0, 0x1c(r4)
    stfs f0, 0x10(r3)
    lfs f0, 0x20(r4)
    stfs f0, 0x14(r3)
    lfs f0, 0x24(r4)
    stfs f0, 0x18(r3)
    lfs f0, 0x28(r4)
    stfs f0, 0x1c(r3)
    lfs f0, 0x2c(r4)
    stfs f0, 0x20(r3)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1c0
    stw r0, 0x0(r3)
    blr
}

asm void fn_80075F90(f32* q, f32* m) {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    mr r31, r4
    lfs f1, 0x0(r3)
    lfs f0, 0x4(r3)
    fmuls f2, f1, f1
    lfs f3, 0x8(r3)
    fmuls f1, f0, f0
    lfs f0, lbl_80279110(r2)
    fmuls f3, f3, f3
    fadds f1, f2, f1
    fadds f4, f3, f1
    fcmpo cr0, f4, f0
    ble lbl_8007601C
    frsqrte f1, f4
    lfd f3, lbl_802791D8(r2)
    lfd f2, lbl_802791E0(r2)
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
lbl_8007601C:
    lfs f3, lbl_80279114(r2)
    lfs f0, 0x0(r3)
    fdivs f1, f3, f4
    lfs f2, lbl_80279110(r2)
    fmuls f0, f0, f1
    stfs f0, 0x0(r31)
    lfs f0, 0x4(r3)
    fmuls f0, f0, f1
    stfs f0, 0x10(r31)
    lfs f0, 0x8(r3)
    fmuls f0, f0, f1
    stfs f0, 0x20(r31)
    lfs f0, 0x10(r31)
    lfs f1, 0x20(r31)
    fmuls f5, f0, f0
    fmuls f6, f1, f1
    fadds f4, f5, f6
    fcmpu cr0, f2, f4
    beq lbl_8007614C
    lfs f1, 0x0(r31)
    fneg f0, f0
    fsubs f1, f3, f1
    stfs f0, 0x4(r31)
    fdivs f4, f1, f4
    lfs f0, 0x0(r31)
    fmadds f0, f6, f4, f0
    stfs f0, 0x14(r31)
    lfs f1, 0x20(r31)
    lfs f0, 0x10(r31)
    fneg f1, f1
    fmuls f0, f1, f0
    fmuls f0, f4, f0
    stfs f0, 0x24(r31)
    lfs f0, 0x20(r31)
    fneg f0, f0
    stfs f0, 0x8(r31)
    lfs f1, 0x20(r31)
    lfs f0, 0x10(r31)
    fneg f1, f1
    fmuls f0, f1, f0
    fmuls f0, f4, f0
    stfs f0, 0x18(r31)
    lfs f0, 0x0(r31)
    fmadds f0, f5, f4, f0
    stfs f0, 0x28(r31)
    lfs f1, 0xc(r3)
    fcmpu cr0, f2, f1
    beq lbl_800761A0
    lfs f0, lbl_802791E8(r2)
    mr r3, r31
    lwz r7, lbl_8027703C(r13)
    mr r5, r31
    fmuls f0, f0, f1
    addi r4, r1, 0xc
    fctiwz f0, f0
    stfd f0, 0x40(r1)
    lwz r6, 0x44(r1)
    addi r0, r6, 0x2
    srawi r6, r0, 2
    rlwinm r0, r6, 2, 16, 29
    lfsx f1, r7, r0
    addi r0, r6, 0x1000
    rlwinm r0, r0, 2, 16, 29
    fneg f0, f1
    lfsx f4, r7, r0
    stfs f3, 0xc(r1)
    stfs f2, 0x10(r1)
    stfs f2, 0x14(r1)
    stfs f2, 0x1c(r1)
    stfs f4, 0x20(r1)
    stfs f0, 0x24(r1)
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f4, 0x34(r1)
    bl PSMTXConcat
    b lbl_800761A0
lbl_8007614C:
    lfs f1, lbl_802791E8(r2)
    lfs f0, 0xc(r3)
    lwz r4, lbl_8027703C(r13)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x40(r1)
    lwz r3, 0x44(r1)
    addi r0, r3, 0x2
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    rlwinm r3, r3, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r4, r3
    lfsx f3, r4, r0
    fneg f0, f1
    stfs f2, 0x4(r31)
    stfs f2, 0x8(r31)
    stfs f3, 0x14(r31)
    stfs f0, 0x18(r31)
    stfs f1, 0x24(r31)
    stfs f3, 0x28(r31)
lbl_800761A0:
    lfs f0, lbl_80279110(r2)
    stfs f0, 0xc(r31)
    stfs f0, 0x1c(r31)
    stfs f0, 0x2c(r31)
    lwz r31, 0x4c(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800761C4(f32* out, f32* in) {
    nofralloc
    stwu r1, -0x20(r1)
    lfs f2, lbl_802791E8(r2)
    lfs f1, 0x0(r4)
    lfs f0, 0x4(r4)
    fmuls f1, f2, f1
    lwz r8, lbl_8027703C(r13)
    fmuls f0, f2, f0
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x8(r1)
    stfd f0, 0x10(r1)
    lwz r6, 0xc(r1)
    lwz r5, 0x14(r1)
    addi r0, r6, 0x2
    srawi r7, r0, 2
    addi r0, r5, 0x2
    srawi r5, r0, 2
    addi r6, r5, 0x1000
    addi r0, r7, 0x1000
    rlwinm r7, r7, 2, 16, 29
    rlwinm r5, r5, 2, 16, 29
    rlwinm r6, r6, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f0, r8, r7
    lfsx f1, r8, r6
    lfsx f3, r8, r5
    lfsx f2, r8, r0
    fmuls f1, f0, f1
    fmuls f0, f0, f3
    stfs f2, 0x0(r3)
    stfs f1, 0x4(r3)
    stfs f0, 0x8(r3)
    lfs f0, 0xc(r4)
    stfs f0, 0xc(r3)
    addi r1, r1, 0x20
    blr
}

asm void fn_80076254() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lfs f0, lbl_80279110(r2)
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r4
    stw r30, 0x18(r1)
    mr r30, r3
    lfs f1, 0x8(r4)
    lfs f2, 0x4(r4)
    fmuls f1, f1, f1
    fmadds f1, f2, f2, f1
    fcmpo cr0, f1, f0
    ble lbl_800762D8
    frsqrte f2, f1
    lfd f4, lbl_802791D8(r2)
    lfd f3, lbl_802791E0(r2)
    fmul f0, f2, f2
    fmul f2, f4, f2
    fnmsub f0, f1, f0, f3
    fmul f2, f2, f0
    fmul f0, f2, f2
    fmul f2, f4, f2
    fnmsub f0, f1, f0, f3
    fmul f2, f2, f0
    fmul f0, f2, f2
    fmul f2, f4, f2
    fnmsub f0, f1, f0, f3
    fmul f0, f2, f0
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x8(r1)
lbl_800762D8:
    lfs f2, 0x0(r31)
    bl MATH_atan2
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x14(r1)
    lfd f3, lbl_80279170(r2)
    stw r0, 0x10(r1)
    lfs f1, lbl_802791EC(r2)
    lfd f2, 0x10(r1)
    lfs f0, lbl_80279110(r2)
    fsubs f2, f2, f3
    fmuls f1, f1, f2
    stfs f1, 0x0(r30)
    stfs f0, 0x8(r30)
    lfs f0, 0xc(r31)
    stfs f0, 0xc(r30)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80076330() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r31, r4
    mr r30, r3
    lfs f31, 0x4(r4)
    lfs f1, 0x8(r4)
    fmr f2, f31
    bl MATH_atan2
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x14(r1)
    lfd f3, lbl_80279170(r2)
    stw r0, 0x10(r1)
    lfs f1, lbl_802791EC(r2)
    lfd f2, 0x10(r1)
    lfs f0, lbl_80279110(r2)
    fsubs f2, f2, f3
    fmuls f1, f1, f2
    stfs f1, 0x4(r30)
    lfs f1, 0x8(r31)
    fmuls f1, f1, f1
    fmadds f1, f31, f31, f1
    fcmpo cr0, f1, f0
    ble lbl_800763F0
    frsqrte f2, f1
    lfd f4, lbl_802791D8(r2)
    lfd f3, lbl_802791E0(r2)
    fmul f0, f2, f2
    fmul f2, f4, f2
    fnmsub f0, f1, f0, f3
    fmul f2, f2, f0
    fmul f0, f2, f2
    fmul f2, f4, f2
    fnmsub f0, f1, f0, f3
    fmul f2, f2, f0
    fmul f0, f2, f2
    fmul f2, f4, f2
    fnmsub f0, f1, f0, f3
    fmul f0, f2, f0
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x8(r1)
lbl_800763F0:
    lfs f2, 0x0(r31)
    bl MATH_atan2
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x14(r1)
    lfd f3, lbl_80279170(r2)
    stw r0, 0x10(r1)
    lfs f1, lbl_802791EC(r2)
    lfd f2, 0x10(r1)
    lfs f0, lbl_80279110(r2)
    fsubs f2, f2, f3
    fmuls f1, f1, f2
    stfs f1, 0x0(r30)
    stfs f0, 0x8(r30)
    lfs f0, 0xc(r31)
    stfs f0, 0xc(r30)
    psq_l f31, 0x28(r1), 0, 0
    lwz r0, 0x34(r1)
    lfd f31, 0x20(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80076450() {
    nofralloc
    stwu r1, -0x20(r1)
    lfs f0, 0x0(r4)
    lfs f8, 0x0(r3)
    lfs f3, 0x4(r4)
    fsubs f5, f0, f8
    lfs f0, 0x4(r3)
    lfs f2, 0x8(r4)
    fsubs f7, f3, f0
    lfs f0, 0x8(r3)
    fmuls f4, f5, f1
    fsubs f6, f2, f0
    stfs f5, 0x8(r1)
    lfs f5, 0xc(r4)
    lfs f2, 0xc(r3)
    fadds f0, f8, f4
    fmuls f3, f7, f1
    fsubs f5, f5, f2
    stfs f7, 0xc(r1)
    fmuls f2, f6, f1
    stfs f0, 0x0(r5)
    fmuls f1, f5, f1
    lfs f0, 0x4(r3)
    stfs f6, 0x10(r1)
    fadds f0, f0, f3
    stfs f5, 0x14(r1)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r3)
    stfs f4, 0x8(r1)
    fadds f0, f0, f2
    stfs f3, 0xc(r1)
    stfs f0, 0x8(r5)
    lfs f0, 0xc(r3)
    stfs f2, 0x10(r1)
    fadds f0, f0, f1
    stfs f1, 0x14(r1)
    stfs f0, 0xc(r5)
    addi r1, r1, 0x20
    blr
}

asm void fn_800764E8() {
    nofralloc
    stwu r1, -0x20(r1)
    lfs f0, 0x0(r4)
    lfs f7, 0x0(r3)
    lfs f3, 0x4(r4)
    fsubs f6, f0, f7
    lfs f0, 0x4(r3)
    lfs f2, 0x8(r4)
    fsubs f5, f3, f0
    lfs f0, 0x8(r3)
    fmuls f3, f6, f1
    fsubs f4, f2, f0
    stfs f6, 0x8(r1)
    fmuls f2, f5, f1
    fadds f0, f7, f3
    stfs f5, 0xc(r1)
    fmuls f1, f4, f1
    stfs f4, 0x10(r1)
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r3)
    stfs f3, 0x8(r1)
    fadds f0, f0, f2
    stfs f2, 0xc(r1)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r3)
    stfs f1, 0x10(r1)
    fadds f0, f0, f1
    stfs f0, 0x8(r5)
    addi r1, r1, 0x20
    blr
}

asm void fn_8007655C() {
    nofralloc
    lfs f2, 0x0(r3)
    lfs f0, lbl_80279110(r2)
    fsubs f1, f2, f1
    stfs f1, 0x0(r3)
    lfs f1, 0x0(r3)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_8007658C
    stfs f0, 0x0(r4)
    stfs f0, 0x0(r3)
    li r3, 0x1
    blr
lbl_8007658C:
    lfs f0, lbl_80279114(r2)
    li r3, 0x0
    fdivs f0, f0, f1
    stfs f0, 0x0(r4)
    blr
}

asm u32 fn_800765A0(HSD_JObj* jobj, u8* e) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr. r30, r3
    beq lbl_80076640
    bne lbl_800765D4
    la r3, lbl_802791F0(r2)
    li r4, 0x47c
    la r5, lbl_802791F8(r2)
    bl __assert
lbl_800765D4:
    cmplwi r30, 0x0
    beq lbl_8007661C
    bne lbl_800765F0
    la r3, lbl_802791F0(r2)
    li r4, 0x25d
    la r5, lbl_802791F8(r2)
    bl __assert
lbl_800765F0:
    lwz r4, 0x14(r30)
    li r3, 0x0
    rlwinm. r0, r4, 0, 8, 8
    bne lbl_8007660C
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_8007660C
    li r3, 0x1
lbl_8007660C:
    cmpwi r3, 0x0
    beq lbl_8007661C
    mr r3, r30
    bl HSD_JObjSetupMatrixSub
lbl_8007661C:
    cmplwi r30, 0x0
    bne lbl_8007662C
    li r3, 0x0
    b lbl_80076630
lbl_8007662C:
    lwz r3, 0xc(r30)
lbl_80076630:
    cmplwi r3, 0x0
    beq lbl_80076640
    stw r3, 0x50(r31)
    b lbl_8007664C
lbl_80076640:
    li r0, 0x0
    li r3, 0x0
    stw r0, 0x50(r31)
lbl_8007664C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80076664(GameModel* m) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    mr r28, r3
    lwz r3, 0x104(r3)
    lwz r0, 0x3c(r28)
    cmplwi r3, 0x0
    beq lbl_800766D4
    mr r31, r3
    mr r30, r0
    li r29, 0x0
    b lbl_800766BC
lbl_800766A4:
    lwz r3, 0xa8(r30)
    mr r4, r31
    bl fn_800765A0
    addi r31, r31, 0xa4
    addi r30, r30, 0xb4
    addi r29, r29, 0x1
lbl_800766BC:
    lwz r0, 0x38(r28)
    cmpw r29, r0
    blt lbl_800766A4
    li r0, 0x0
    stw r0, 0x10c(r28)
    stw r0, 0x108(r28)
lbl_800766D4:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800766F4(GameModel* m, u8* desc, int idx, int flag) {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stmw r27, 0x4c(r1)
    mr r27, r3
    mr r28, r4
    mr r29, r5
    mr r30, r6
    lwz r3, 0x104(r3)
    cmplwi r3, 0x0
    beq lbl_800768E4
    mulli r0, r29, 0xa4
    add r31, r3, r0
    lwz r0, 0x4(r31)
    addi r3, r31, 0x14
    ori r0, r0, 0x17
    stw r0, 0x4(r31)
    bl fn_80088348
    addi r3, r31, 0x24
    bl fn_80088364
    addi r3, r31, 0x44
    bl fn_8008837C
    li r0, 0x0
    lfs f0, lbl_80279110(r2)
    sth r0, 0x5a(r31)
    cmpwi r30, 0x0
    stfs f0, 0x54(r31)
    beq lbl_80076774
    mulli r0, r29, 0xb4
    lwz r3, 0x3c(r27)
    add r3, r3, r0
    bl or_with_1
lbl_80076774:
    stw r28, 0xc(r31)
    lfs f0, lbl_80279110(r2)
    lfs f1, 0x10(r28)
    fcmpu cr0, f1, f0
    beq lbl_80076794
    lwz r0, 0x0(r31)
    ori r0, r0, 0x1
    stw r0, 0x0(r31)
lbl_80076794:
    lwz r0, 0x0(r28)
    clrlwi r0, r0, 28
    cmpwi r0, 0x1
    beq lbl_800767CC
    bge lbl_800767B4
    cmpwi r0, 0x0
    bge lbl_800767C0
    b lbl_800768E4
lbl_800767B4:
    cmpwi r0, 0x3
    bge lbl_800768E4
    b lbl_800767EC
lbl_800767C0:
    addi r3, r31, 0x34
    bl fn_80088364
    b lbl_800768E4
lbl_800767CC:
    lfs f2, 0x28(r28)
    lfs f1, 0x24(r28)
    lfs f0, lbl_80279110(r2)
    stfs f0, 0x34(r31)
    stfs f0, 0x38(r31)
    stfs f1, 0x3c(r31)
    stfs f2, 0x40(r31)
    b lbl_800768E4
lbl_800767EC:
    lfs f0, 0x28(r28)
    lfs f3, lbl_80279110(r2)
    fcmpu cr0, f0, f3
    beq lbl_80076858
    fcmpo cr0, f0, f3
    bge lbl_8007683C
    fabs f1, f0
    lfs f0, lbl_8027918C(r2)
    frsp f2, f1
    fcmpo cr0, f2, f0
    ble lbl_80076820
    lfs f0, lbl_80279188(r2)
    fsubs f2, f2, f0
lbl_80076820:
    lfs f1, 0x24(r28)
    lfs f0, lbl_80279110(r2)
    stfs f1, 0x8(r1)
    stfs f2, 0xc(r1)
    stfs f0, 0x10(r1)
    stfs f0, 0x14(r1)
    b lbl_800768A8
lbl_8007683C:
    lfs f1, 0x54(r31)
    lfs f0, 0x24(r28)
    stfs f0, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f3, 0x14(r1)
    b lbl_800768A8
lbl_80076858:
    lfs f0, 0x24(r28)
    lfs f2, lbl_8027918C(r2)
    stfs f0, 0x8(r1)
    fcmpo cr0, f0, f2
    stfs f3, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f3, 0x14(r1)
    ble lbl_80076890
    fsubs f1, f0, f2
    fadds f0, f3, f2
    fsubs f1, f2, f1
    stfs f0, 0xc(r1)
    stfs f1, 0x8(r1)
    b lbl_800768A8
lbl_80076890:
    fcmpo cr0, f0, f3
    bge lbl_800768A8
    fneg f1, f0
    fadds f0, f3, f2
    stfs f1, 0x8(r1)
    stfs f0, 0xc(r1)
lbl_800768A8:
    addi r3, r1, 0x8
    mr r4, r3
    bl fn_800761C4
    addi r3, r1, 0x8
    addi r4, r1, 0x18
    bl fn_80075F90
    mulli r3, r29, 0xb4
    lwz r0, 0x3c(r27)
    addi r4, r1, 0x18
    addi r3, r3, 0x74
    add r3, r0, r3
    mr r5, r3
    bl PSMTXConcat
    addi r3, r31, 0x34
    bl fn_80088364
lbl_800768E4:
    lmw r27, 0x4c(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_800768F8() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stmw r27, 0x2c(r1)
    mr r31, r6
    mr r27, r3
    mr r28, r5
    mr r29, r7
    mr r30, r8
    li r6, 0x1
    bl fn_800766F4
    cmpwi r31, 0x0
    beq lbl_800769A4
    lwz r5, 0x104(r27)
    lwz r31, 0x3c(r27)
    cmplwi r5, 0x0
    beq lbl_800769A4
    mulli r4, r28, 0xa4
    extsh r0, r29
    lwzx r3, r5, r4
    mulli r0, r0, 0xb4
    ori r3, r3, 0x100
    stwx r3, r5, r4
    add r3, r31, r0
    lwz r3, 0xa8(r3)
    bl fn_80087B40
    extsh r0, r30
    lfs f2, 0xc(r3)
    mulli r0, r0, 0xb4
    lfs f1, 0x1c(r3)
    lfs f0, 0x2c(r3)
    stfs f2, 0x14(r1)
    add r3, r31, r0
    stfs f1, 0x18(r1)
    lwz r3, 0xa8(r3)
    stfs f0, 0x1c(r1)
    bl fn_80087B40
    lfs f2, 0xc(r3)
    lfs f1, 0x1c(r3)
    lfs f0, 0x2c(r3)
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
lbl_800769A4:
    lmw r27, 0x2c(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_800769B8(u8* e, int n, int x) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    lfs f31, lbl_80279110(r2)
    mr r29, r4
    li r30, 0x0
    mr r31, r3
    b lbl_80076A80
lbl_800769EC:
    li r0, 0x0
    addi r3, r31, 0x14
    stw r0, 0x0(r31)
    stw r0, 0x4(r31)
    stw r0, 0x8(r31)
    stw r0, 0xc(r31)
    stw r0, 0x10(r31)
    bl fn_80088348
    addi r3, r31, 0x24
    bl fn_80088364
    addi r3, r31, 0x34
    bl fn_80088364
    addi r3, r31, 0x44
    bl fn_8008837C
    addi r3, r31, 0x84
    bl fn_8008837C
    li r3, 0x0
    li r0, -0x1
    stw r3, 0x50(r31)
    addi r30, r30, 0x1
    stfs f31, 0x54(r31)
    sth r3, 0x5a(r31)
    sth r3, 0x58(r31)
    sth r3, 0x5c(r31)
    sth r3, 0x5e(r31)
    sth r3, 0x60(r31)
    sth r0, 0x62(r31)
    sth r0, 0x64(r31)
    sth r0, 0x66(r31)
    sth r0, 0x68(r31)
    sth r0, 0x6a(r31)
    stfs f31, 0x6c(r31)
    stfs f31, 0x70(r31)
    stfs f31, 0x74(r31)
    stfs f31, 0x78(r31)
    stw r3, 0x7c(r31)
    addi r31, r31, 0xa4
lbl_80076A80:
    cmpw r30, r29
    blt lbl_800769EC
    psq_l f31, 0x28(r1), 0, 0
    lwz r0, 0x34(r1)
    lfd f31, 0x20(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80076AAC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r5, r3
    mr r3, r4
    stw r0, 0x14(r1)
    addi r4, r5, 0x44
    bl maybeLoadBonePosition
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80076AD8(GameModel* m, int idx, u32 bits) {
    nofralloc
    mulli r4, r4, 0xa4
    lwz r6, 0x104(r3)
    lwzx r3, r6, r4
    andc r0, r3, r5
    stwx r0, r6, r4
    blr
}

asm void fn_80076AF0(GameModel* m, int idx, u32 bits) {
    nofralloc
    mulli r4, r4, 0xa4
    lwz r3, 0x104(r3)
    lwzx r0, r3, r4
    or r0, r0, r5
    stwx r0, r3, r4
    blr
}

asm void fn_80076B08(GameModel* m, int idx, u32 bits) {
    nofralloc
    mulli r4, r4, 0xa4
    lwz r3, 0x104(r3)
    add r4, r3, r4
    lwz r3, 0x4(r4)
    andc r0, r3, r5
    stw r0, 0x4(r4)
    blr
}

asm void fn_80076B24(GameModel* m, int idx, u32 bits) {
    nofralloc
    mulli r0, r4, 0xa4
    lwz r3, 0x104(r3)
    add r3, r3, r0
    lwz r0, 0x4(r3)
    or r0, r0, r5
    stw r0, 0x4(r3)
    blr
}

asm s32 fn_80076B40(u32 bits) {
    nofralloc
    lwz r0, lbl_802770E8(r13)
    and r3, r0, r3
    neg r0, r3
    or r0, r0, r3
    srwi r3, r0, 31
    blr
}

asm void fn_80076B58(u32 bits) {
    nofralloc
    lwz r0, lbl_802770E8(r13)
    andc r0, r0, r3
    stw r0, lbl_802770E8(r13)
    blr
}

asm void fn_80076B68(u32 bits) {
    nofralloc
    lwz r0, lbl_802770E8(r13)
    or r0, r0, r3
    stw r0, lbl_802770E8(r13)
    blr
}

asm void fn_80076B78(u32 bits) {
    nofralloc
    stw r3, lbl_802770E8(r13)
    blr
}

asm void or_with_1(gu32* p) {
    nofralloc
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
    blr
}

asm void fn_80076B90(GameModel* m, int idx, u32 addr, u32 flags) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r6
    lwz r7, 0x104(r3)
    cmplwi r7, 0x0
    beq lbl_80076C34
    mulli r6, r4, 0xa4
    clrlwi. r0, r30, 31
    add r31, r7, r6
    lwz r0, 0x4(r31)
    ori r0, r0, 0x9
    stw r0, 0x4(r31)
    stw r5, 0x8(r31)
    beq lbl_80076BE4
    mulli r0, r4, 0xb4
    lwz r3, 0x3c(r3)
    add r3, r3, r0
    bl or_with_1
lbl_80076BE4:
    rlwinm. r0, r30, 0, 30, 30
    beq lbl_80076BF8
    lwz r0, 0x4(r31)
    oris r0, r0, 0x200
    stw r0, 0x4(r31)
lbl_80076BF8:
    rlwinm. r0, r30, 0, 29, 29
    beq lbl_80076C0C
    lwz r0, 0x4(r31)
    ori r0, r0, 0x4000
    stw r0, 0x4(r31)
lbl_80076C0C:
    rlwinm. r0, r30, 0, 28, 28
    beq lbl_80076C20
    lwz r0, 0x4(r31)
    ori r0, r0, 0x8000
    stw r0, 0x4(r31)
lbl_80076C20:
    rlwinm. r0, r30, 0, 27, 27
    beq lbl_80076C34
    lwz r0, 0x4(r31)
    ori r0, r0, 0x20
    stw r0, 0x4(r31)
lbl_80076C34:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm s32 fn_80076C4C(GameModel* m, int idx, u32 flags) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r5
    lwz r0, 0x38(r3)
    cmpw r4, r0
    blt lbl_80076C7C
    li r3, 0x0
    b lbl_80076D30
lbl_80076C7C:
    mulli r4, r4, 0xb4
    lwz r3, 0x3c(r3)
    rlwinm. r0, r29, 0, 23, 23
    add r3, r3, r4
    lwz r30, 0xa8(r3)
    bne lbl_80076CA8
    cmplwi r30, 0x0
    bne lbl_80076CA4
    li r30, 0x0
    b lbl_80076CA8
lbl_80076CA4:
    lwz r30, 0xc(r30)
lbl_80076CA8:
    cmplwi r30, 0x0
    beq lbl_80076D2C
    bne lbl_80076CC4
    la r3, lbl_802791F0(r2)
    li r4, 0x1c7
    la r5, lbl_802791F8(r2)
    bl __assert
lbl_80076CC4:
    lwz r31, 0x80(r30)
    cmplwi r31, 0x0
    beq lbl_80076D2C
    mr r3, r31
    bl HSD_RObjGetFlags
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 1, 3
    bne lbl_80076D2C
    rlwinm. r0, r29, 0, 27, 27
    beq lbl_80076D14
    clrlwi. r0, r29, 31
    beq lbl_80076D04
    mr r3, r31
    lis r4, 0x8000
    bl HSD_RObjSetFlags
    b lbl_80076D24
lbl_80076D04:
    mr r3, r31
    lis r4, 0x8000
    bl HSD_RObjClearFlags
    b lbl_80076D24
lbl_80076D14:
    mr r3, r31
    bl HSD_RObjRemoveAll
    li r0, 0x0
    stw r0, 0x80(r30)
lbl_80076D24:
    li r3, 0x1
    b lbl_80076D30
lbl_80076D2C:
    li r3, 0x0
lbl_80076D30:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80076D4C() {
    nofralloc
    lfs f0, lbl_802791E8(r2)
    stwu r1, -0x10(r1)
    fmuls f1, f0, f1
    lfs f0, lbl_80279110(r2)
    lwz r5, lbl_8027703C(r13)
    fctiwz f1, f1
    stfd f1, 0x8(r1)
    lwz r4, 0xc(r1)
    addi r0, r4, 0x2
    srawi r6, r0, 2
    addi r0, r6, 0x1000
    rlwinm r4, r0, 2, 16, 29
    lfsx f1, r5, r4
    rlwinm r0, r6, 2, 16, 29
    stfs f1, 0x0(r3)
    lwz r4, lbl_8027703C(r13)
    lfsx f1, r4, r0
    stfs f1, 0x4(r3)
    stfs f0, 0xc(r3)
    stfs f0, 0x8(r3)
    addi r1, r1, 0x10
    blr
}

asm void fn_80076DA4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lfs f1, 0x4(r3)
    lfs f2, 0x0(r3)
    bl MATH_atan2
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    lfd f2, lbl_80279170(r2)
    stw r0, 0x8(r1)
    lfs f0, lbl_802791EC(r2)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f1, f0, f1
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80076DF0() {
    nofralloc
    lwz r3, 0x104(r3)
    cmplwi r3, 0x0
    beqlr
    mulli r0, r4, 0xa4
    cmpwi r5, 0x9
    add r3, r3, r0
    beq lbl_80076E38
    bge lbl_80076E18
    cmpwi r5, 0x8
    bge lbl_80076E30
lbl_80076E18:
    cmpwi r5, 0x8
    bgelr
    slwi r0, r5, 1
    add r3, r3, r0
    sth r6, 0x5c(r3)
    blr
lbl_80076E30:
    sth r6, 0x58(r3)
    blr
lbl_80076E38:
    sth r6, 0x5a(r3)
    blr
}

asm void fn_80076E40() {
    nofralloc
    lwz r3, 0x104(r3)
    cmplwi r3, 0x0
    beqlr
    mulli r0, r4, 0xa4
    cmpwi r5, 0x4
    add r3, r3, r0
    beq lbl_80076E70
    bgelr
    slwi r0, r5, 2
    add r3, r3, r0
    stfs f1, 0x6c(r3)
    blr
lbl_80076E70:
    stfs f1, 0x54(r3)
    blr
}

asm void fn_80076E78() {
    nofralloc
    lwz r3, 0x104(r3)
    cmplwi r3, 0x0
    beqlr
    mulli r0, r4, 0xa4
    cmpwi r5, 0x3
    add r3, r3, r0
    beq lbl_80076EDC
    bge lbl_80076EA8
    cmpwi r5, 0x1
    beq lbl_80076ECC
    bge lbl_80076ED4
    b lbl_80076EB4
lbl_80076EA8:
    cmpwi r5, 0x5
    bge lbl_80076EB4
    b lbl_80076EE4
lbl_80076EB4:
    cmpwi r5, 0x1
    bgelr
    slwi r0, r5, 2
    add r3, r3, r0
    stw r6, 0x7c(r3)
    blr
lbl_80076ECC:
    stw r6, 0x10(r3)
    blr
lbl_80076ED4:
    stw r6, 0x50(r3)
    blr
lbl_80076EDC:
    stw r6, 0x8(r3)
    blr
lbl_80076EE4:
    stw r6, 0xc(r3)
    blr
}

asm void fn_80076EEC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r6
    lwz r7, 0x104(r3)
    lwz r6, 0x3c(r3)
    cmplwi r7, 0x0
    beq lbl_80076FF8
    mulli r3, r4, 0xa4
    cmplwi r5, 0x9
    mulli r0, r4, 0xb4
    add r31, r7, r3
    add r30, r6, r0
    bgt lbl_80076FF8
    lis r3, jumptable_8020A91C@ha
    slwi r0, r5, 2
    addi r3, r3, jumptable_8020A91C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lfs f0, 0x0(r29)
    stfs f0, 0x34(r31)
    lfs f0, 0x4(r29)
    stfs f0, 0x38(r31)
    lfs f0, 0x8(r29)
    stfs f0, 0x3c(r31)
    lfs f0, 0xc(r29)
    stfs f0, 0x40(r31)
    b lbl_80076FF8
    lfs f0, 0x0(r29)
    stfs f0, 0x24(r31)
    lfs f0, 0x4(r29)
    stfs f0, 0x28(r31)
    lfs f0, 0x8(r29)
    stfs f0, 0x2c(r31)
    lfs f0, 0xc(r29)
    stfs f0, 0x30(r31)
    b lbl_80076FF8
    mr r4, r29
    addi r3, r31, 0x34
    bl fn_800761C4
    lfs f0, 0xc(r29)
    stfs f0, 0x40(r31)
    b lbl_80076FF8
    mr r4, r29
    addi r3, r31, 0x24
    bl fn_800761C4
    lfs f0, 0xc(r29)
    stfs f0, 0x30(r31)
    b lbl_80076FF8
    lfs f0, 0x0(r29)
    stfs f0, 0x24(r30)
    lfs f0, 0x4(r29)
    stfs f0, 0x28(r30)
    lfs f0, 0x8(r29)
    stfs f0, 0x2c(r30)
    lfs f0, 0xc(r29)
    stfs f0, 0x30(r30)
    b lbl_80076FF8
    mr r4, r29
    addi r3, r30, 0x24
    bl fn_800761C4
    lfs f0, 0xc(r29)
    stfs f0, 0x30(r30)
lbl_80076FF8:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80077014() {
    nofralloc
    stwu r1, -0x590(r1)
    mflr r0
    stw r0, 0x594(r1)
    stfd f31, 0x580(r1)
    psq_st f31, 0x588(r1), 0, 0
    stfd f30, 0x570(r1)
    psq_st f30, 0x578(r1), 0, 0
    stfd f29, 0x560(r1)
    psq_st f29, 0x568(r1), 0, 0
    stfd f28, 0x550(r1)
    psq_st f28, 0x558(r1), 0, 0
    stfd f27, 0x540(r1)
    psq_st f27, 0x548(r1), 0, 0
    stmw r14, 0x4f8(r1)
    lis r9, lbl_802015E0@ha
    mr r16, r5
    lwzu r5, lbl_802015E0@l(r9)
    lis r15, lbl_8020A868@ha
    stw r4, 0x8(r1)
    addi r30, r15, lbl_8020A868@l
    lwz r0, 0x4(r9)
    mulli r10, r6, 0xa4
    lis r4, lbl_8022342C@ha
    lhz r14, 0x8(r9)
    stw r0, 0x28c(r1)
    mr r15, r3
    mulli r9, r6, 0xb4
    lwz r0, 0x8(r1)
    addi r6, r4, lbl_8022342C@l
    stw r5, 0x288(r1)
    lis r5, lbl_802261D8@ha
    add r24, r0, r10
    addi r0, r6, 0x990
    lis r4, lbl_8020A944@ha
    stw r0, 0x4e4(r1)
    addi r0, r5, lbl_802261D8@l
    lwz r12, lbl_80279108(r2)
    mr r17, r7
    stw r0, 0x4e8(r1)
    addi r0, r16, 0x3a8
    lhz r11, lbl_8027910C(r2)
    add r22, r16, r9
    stw r0, 0x4e0(r1)
    addi r0, r16, 0x45c
    addi r20, r30, 0xa8
    addi r19, r1, 0x288
    stw r0, 0x4dc(r1)
    addi r0, r16, 0xee8
    stw r0, 0x4d8(r1)
    addi r0, r4, lbl_8020A944@l
    stw r0, 0x4ec(r1)
    li r0, 0x5a
    sth r0, 0x4ce(r1)
    li r0, 0xd
    sth r0, 0x4cc(r1)
    li r0, 0x0
    stw r0, 0x4d4(r1)
    li r0, -0x1
    sth r14, 0x290(r1)
    stw r12, 0x18(r1)
    sth r11, 0x1c(r1)
    stw r8, 0xc(r1)
    lwz r21, 0x8(r24)
    stw r0, 0x4d0(r1)
lbl_80077114:
    lha r3, 0x2(r21)
    lwz r0, 0x4d0(r1)
    cmpw r0, r3
    beq lbl_80077130
    li r0, 0x0
    stw r3, 0x4d0(r1)
    stw r0, 0x4d4(r1)
lbl_80077130:
    lbz r4, 0x0(r21)
    rlwinm r0, r4, 0, 24, 25
    cmpwi r0, 0x40
    bne lbl_800771D4
    lwz r0, 0x4d4(r1)
    clrlwi. r0, r0, 31
    bne lbl_800771D4
    mulli r0, r3, 0xb4
    lfs f0, lbl_80279110(r2)
    add r3, r16, r0
    lfs f1, 0x24(r3)
    fcmpo cr0, f1, f0
    bge lbl_800771BC
    lfs f2, 0x2c(r3)
    fcmpo cr0, f2, f0
    bge lbl_80077180
    lfs f1, lbl_80279200(r2)
    fsubs f0, f1, f2
    fadds f30, f1, f0
    b lbl_8007718C
lbl_80077180:
    lfs f1, lbl_80279114(r2)
    fsubs f0, f1, f2
    fadds f30, f1, f0
lbl_8007718C:
    lfs f2, 0x28(r3)
    lfs f0, lbl_80279110(r2)
    fcmpo cr0, f2, f0
    bge lbl_800771AC
    lfs f1, lbl_80279200(r2)
    fsubs f0, f1, f2
    fadds f31, f1, f0
    b lbl_800771C4
lbl_800771AC:
    lfs f1, lbl_80279114(r2)
    fsubs f0, f1, f2
    fadds f31, f1, f0
    b lbl_800771C4
lbl_800771BC:
    lfs f30, 0x2c(r3)
    lfs f31, 0x28(r3)
lbl_800771C4:
    lwz r0, 0x4d4(r1)
    ori r0, r0, 0x1
    stw r0, 0x4d4(r1)
    b lbl_80077208
lbl_800771D4:
    rlwinm. r0, r4, 0, 24, 24
    beq lbl_80077208
    lwz r0, 0x4d4(r1)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_80077208
    mulli r4, r3, 0xb4
    addi r3, r1, 0x278
    addi r4, r4, 0x24
    add r4, r16, r4
    bl fn_80076330
    lwz r0, 0x4d4(r1)
    ori r0, r0, 0x2
    stw r0, 0x4d4(r1)
lbl_80077208:
    lbz r0, 0x0(r21)
    rlwinm r0, r0, 0, 24, 25
    cmpwi r0, 0xc0
    bne lbl_80077298
    lwz r0, 0x4d4(r1)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_80077298
    lha r0, 0x2(r21)
    addi r3, r1, 0x268
    addi r5, r30, 0x20
    mulli r4, r0, 0xb4
    addi r4, r4, 0x24
    add r4, r16, r4
    bl fn_8007A81C
    addi r3, r1, 0x268
    lfs f1, lbl_80279140(r2)
    mr r4, r3
    bl fn_8007A7F4
    lwz r4, 0x4e4(r1)
    addi r3, r1, 0x268
    bl fn_80075F90
    lfs f2, lbl_80279110(r2)
    addi r3, r1, 0x268
    lfs f1, 0x278(r1)
    lfs f0, 0x4(r21)
    fmr f3, f2
    fmr f4, f2
    fmuls f1, f1, f0
    bl dVector4Set
    addi r3, r1, 0x268
    lwz r4, 0x4e4(r1)
    mr r5, r3
    bl fn_80087F84
    lwz r0, 0x4d4(r1)
    ori r0, r0, 0x4
    stw r0, 0x4d4(r1)
lbl_80077298:
    lbz r0, 0x0(r21)
    cmplwi r0, 0xc3
    bgt lbl_8007A5D0
    lwz r3, 0x4ec(r1)
    slwi r0, r0, 2
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lha r0, 0x2(r21)
    lfs f2, 0x4(r21)
    mulli r3, r0, 0xb4
    lfs f1, lbl_80279110(r2)
    addi r0, r3, 0x30
    lfsx f0, r16, r0
    fmuls f0, f2, f0
    stfs f0, 0x30(r22)
    lfs f0, 0x8(r21)
    fcmpu cr0, f0, f1
    bne lbl_800772F0
    lfs f0, 0xc(r21)
    fcmpu cr0, f0, f1
    beq lbl_8007A5C8
lbl_800772F0:
    lha r0, 0x2(r21)
    addi r3, r1, 0x258
    mulli r4, r0, 0xb4
    addi r4, r4, 0x24
    add r4, r16, r4
    bl fn_80076330
    lfs f1, 0x8(r21)
    addi r3, r22, 0x24
    lfs f0, 0xc(r21)
    addi r4, r1, 0x258
    lfs f2, lbl_80279140(r2)
    fadds f0, f1, f0
    lfs f1, 0x258(r1)
    fmuls f0, f2, f0
    fmuls f0, f1, f0
    stfs f0, 0x258(r1)
    lfs f0, 0x30(r22)
    stfs f0, 0x264(r1)
    bl fn_800761C4
    b lbl_8007A5C8
    lha r0, 0x2(r21)
    addi r3, r22, 0x24
    mulli r4, r0, 0xb4
    addi r4, r4, 0x24
    add r4, r16, r4
    bl fn_8007A7BC
    b lbl_8007A5C8
    lwz r0, 0xc(r1)
    cmpwi r0, 0x0
    beq lbl_8007A5C8
    lwz r0, 0x0(r22)
    clrlwi. r0, r0, 31
    beq lbl_8007A5C8
    lwz r3, 0x4e8(r1)
    lis r4, 0x8000
    addi r0, r4, 0xc
    lwz r14, 0x40(r17)
    lwz r3, 0x8(r3)
    and. r0, r3, r0
    beq lbl_800773A0
    bl fn_800D0E68
    cmpwi r3, 0x0
    beq lbl_800773A0
    li r14, 0x0
lbl_800773A0:
    cmplwi r14, 0x0
    bne lbl_800773F4
    lwz r3, 0xa8(r22)
    bl fn_80087B40
    addi r4, r1, 0x248
    bl maybeLoadBonePosition
    li r3, 0x0
    bl fn_80062050
    lfs f1, 0xc(r3)
    li r3, 0x0
    lfs f0, 0x24c(r1)
    stfs f1, 0x238(r1)
    stfs f0, 0x23c(r1)
    bl fn_80062050
    lfs f0, 0x2c(r3)
    addi r3, r1, 0x248
    mr r5, r3
    addi r4, r1, 0x238
    stfs f0, 0x240(r1)
    bl fn_8007A788
    b lbl_80077470
lbl_800773F4:
    lwz r0, lbl_802770E8(r13)
    clrlwi. r0, r0, 31
    bne lbl_80077440
    lwz r0, 0x10(r24)
    cmplwi r0, 0x0
    beq lbl_80077440
    lwz r3, 0xa8(r22)
    bl fn_80087B40
    addi r4, r1, 0x248
    bl maybeLoadBonePosition
    lwz r3, 0x10(r24)
    bl fn_80087B40
    addi r4, r1, 0x238
    bl maybeLoadBonePosition
    addi r3, r1, 0x248
    addi r4, r1, 0x238
    mr r5, r3
    bl fn_8007A788
    b lbl_80077470
lbl_80077440:
    lwz r3, 0xa8(r22)
    bl fn_80087B40
    addi r4, r1, 0x248
    bl maybeLoadBonePosition
    li r3, 0x0
    bl fn_8001D71C
    addi r4, r1, 0x238
    bl HSD_CObjGetEyePosition
    addi r3, r1, 0x248
    addi r4, r1, 0x238
    mr r5, r3
    bl fn_8007A788
lbl_80077470:
    addi r3, r1, 0x248
    li r5, 0x79
    mr r4, r3
    bl fn_80087D6C
    lha r3, 0x2(r21)
    extsh. r0, r3
    blt lbl_8007751C
    mulli r3, r3, 0xb4
    addi r0, r3, 0xa8
    lwzx r3, r16, r0
    bl fn_80087B40
    addi r4, r22, 0x74
    mr r14, r3
    addi r5, r1, 0x474
    bl PSMTXConcat
    addi r3, r1, 0x474
    mr r4, r3
    bl fn_8007A6FC
    addi r3, r1, 0x474
    bl fn_80088100
    addi r3, r1, 0x238
    bl fn_8008832C
    addi r3, r1, 0x238
    addi r4, r1, 0x474
    mr r5, r3
    bl fn_80087F84
    lfs f1, lbl_80279130(r2)
    addi r3, r1, 0x238
    lfs f0, 0x30(r22)
    addi r4, r1, 0x474
    fmuls f0, f1, f0
    stfs f0, 0x244(r1)
    bl fn_80075F90
    addi r4, r1, 0x474
    mr r3, r14
    mr r5, r4
    bl PSMTXConcat
    addi r3, r1, 0x474
    mr r4, r3
    bl fn_8007A6FC
    addi r3, r1, 0x474
    bl fn_80088100
    b lbl_8007756C
lbl_8007751C:
    lwz r3, 0xa8(r22)
    bl fn_80087B40
    addi r4, r22, 0x74
    addi r5, r1, 0x474
    bl PSMTXConcat
    addi r3, r1, 0x474
    mr r4, r3
    bl fn_8007A6FC
    addi r3, r1, 0x474
    bl fn_80088100
    addi r3, r1, 0x238
    bl fn_8008832C
    addi r3, r1, 0x238
    addi r4, r1, 0x474
    mr r5, r3
    bl fn_80087F84
    lfs f1, lbl_80279130(r2)
    lfs f0, 0x30(r22)
    fmuls f0, f1, f0
    stfs f0, 0x244(r1)
lbl_8007756C:
    addi r3, r1, 0x248
    addi r4, r1, 0x474
    mr r5, r3
    bl fn_80087F84
    addi r3, r1, 0x248
    mr r4, r3
    bl fn_80087BFC
    lha r0, 0x5c(r24)
    lfs f27, 0x24c(r1)
    cmpwi r0, 0x0
    bne lbl_800775FC
    lwz r3, lbl_802770E0(r13)
    lwz r0, 0x1bc(r3)
    srawi r3, r0, 31
    xor r0, r3, r0
    subf r0, r3, r0
    cmpwi r0, 0x1000
    bge lbl_800775FC
    fmr f1, f27
    bl fn_8007A6F4
    lfd f0, lbl_80279208(r2)
    fcmpo cr0, f1, f0
    ble lbl_800775FC
    lfs f0, lbl_80279110(r2)
    fcmpo cr0, f27, f0
    bge lbl_800775E8
    lfs f0, lbl_80279184(r2)
    lfs f1, lbl_80279120(r2)
    fsubs f0, f0, f27
    fmuls f27, f1, f0
    b lbl_80077620
lbl_800775E8:
    lfs f0, lbl_8027918C(r2)
    lfs f1, lbl_80279120(r2)
    fsubs f0, f0, f27
    fmuls f27, f1, f0
    b lbl_80077620
lbl_800775FC:
    lfs f0, lbl_80279210(r2)
    fcmpo cr0, f27, f0
    ble lbl_80077610
    fmr f27, f0
    b lbl_80077620
lbl_80077610:
    lfs f0, lbl_80279214(r2)
    fcmpo cr0, f27, f0
    bge lbl_80077620
    fmr f27, f0
lbl_80077620:
    lfs f2, 0x248(r1)
    addi r3, r1, 0x248
    lfs f1, lbl_802791B0(r2)
    mr r4, r3
    lfs f0, lbl_80279110(r2)
    fmuls f1, f2, f1
    stfs f0, 0x24c(r1)
    stfs f1, 0x248(r1)
    bl fn_80087B48
    addi r3, r1, 0x248
    addi r5, r1, 0x238
    mr r4, r3
    bl fn_8007A81C
    addi r3, r1, 0x248
    li r5, 0x78
    mr r4, r3
    bl fn_80087D6C
    stfs f27, 0x254(r1)
    addi r3, r1, 0x238
    addi r4, r1, 0x248
    bl fn_80076330
    lfs f0, 0x238(r1)
    lfs f1, 0x4(r21)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_8007768C
    stfs f1, 0x238(r1)
lbl_8007768C:
    addi r3, r1, 0x248
    addi r4, r1, 0x238
    bl fn_800761C4
    addi r3, r1, 0x248
    addi r5, r30, 0x10
    mr r4, r3
    bl fn_8007A6B0
    addi r3, r1, 0x248
    lfs f1, lbl_80279140(r2)
    mr r4, r3
    bl fn_8007A67C
    lwz r3, lbl_802770E0(r13)
    lwz r0, 0x12c(r3)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_800776D8
    addi r3, r22, 0x24
    addi r4, r1, 0x248
    bl fn_8007A7BC
    b lbl_8007A5C8
lbl_800776D8:
    addi r3, r1, 0x248
    addi r5, r22, 0x24
    mr r4, r3
    bl fn_8007A638
    addi r3, r1, 0x248
    lfs f1, lbl_80279120(r2)
    mr r4, r3
    bl fn_8007A67C
    addi r3, r22, 0x24
    addi r5, r1, 0x248
    mr r4, r3
    bl fn_8007A6B0
    b lbl_8007A5C8
    lwz r3, 0x50(r24)
    bl fn_80087B40
    addi r4, r22, 0x74
    addi r5, r1, 0x444
    bl PSMTXConcat
    addi r3, r1, 0x414
    bl PSMTXIdentity
    lfd f1, lbl_80279118(r2)
    lfs f0, 0x78(r24)
    fmul f27, f1, f0
    frsp f27, f27
    fcmpo cr0, f27, f1
    bge lbl_80077744
    lfs f27, lbl_80279218(r2)
lbl_80077744:
    lfs f2, lbl_80279110(r2)
    fmr f1, f27
    addi r3, r1, 0x414
    fmr f3, f2
    bl fn_800880D4
    addi r4, r1, 0x414
    addi r3, r1, 0x444
    mr r5, r4
    bl PSMTXConcat
    lfs f1, 0x430(r1)
    lfs f0, lbl_802770E4(r13)
    fcmpo cr0, f1, f0
    bge lbl_8007788C
    lwz r3, 0xa8(r22)
    bl fn_80087B40
    mr r0, r3
    addi r3, r1, 0x444
    mr r14, r0
    bl PSMTXIdentity
    lfs f2, lbl_80279110(r2)
    fmr f1, f27
    addi r3, r1, 0x444
    fmr f3, f2
    bl fn_800880D4
    addi r4, r1, 0x444
    mr r3, r14
    mr r5, r4
    bl PSMTXConcat
    lwz r3, 0x50(r24)
    bl fn_80087B40
    addi r4, r22, 0x74
    addi r5, r1, 0x414
    bl PSMTXConcat
    addi r3, r1, 0x414
    mr r4, r3
    bl fn_8007A6FC
    addi r3, r1, 0x414
    bl fn_80088100
    mr r3, r14
    addi r4, r1, 0x228
    bl maybeLoadBonePosition
    addi r3, r1, 0x444
    addi r4, r1, 0x218
    bl maybeLoadBonePosition
    lfs f0, lbl_802770E4(r13)
    addi r3, r1, 0x228
    mr r5, r3
    addi r4, r1, 0x218
    stfs f0, 0x21c(r1)
    stfs f0, 0x22c(r1)
    bl fn_8007A788
    addi r3, r1, 0x228
    li r5, 0x78
    mr r4, r3
    bl fn_80087D6C
    addi r3, r1, 0x228
    addi r4, r1, 0x414
    mr r5, r3
    bl fn_80087F84
    lfs f1, lbl_80279110(r2)
    lfs f0, 0x22c(r1)
    stfs f1, 0x230(r1)
    fcmpo cr0, f0, f1
    ble lbl_80077848
    stfs f1, 0x22c(r1)
lbl_80077848:
    addi r3, r22, 0x24
    addi r4, r1, 0x228
    bl dJointSetCharacterNoMotionDirection
    addi r3, r1, 0x228
    addi r4, r22, 0x24
    bl fn_80076330
    lfs f1, 0x228(r1)
    lfs f0, lbl_80279210(r2)
    fcmpo cr0, f1, f0
    ble lbl_80077874
    stfs f0, 0x228(r1)
lbl_80077874:
    lfs f0, lbl_80279110(r2)
    addi r3, r22, 0x24
    addi r4, r1, 0x228
    stfs f0, 0x234(r1)
    bl fn_800761C4
    b lbl_8007A5C8
lbl_8007788C:
    lfs f0, 0x28(r22)
    lfs f1, lbl_80279110(r2)
    fcmpu cr0, f0, f1
    bne lbl_800778A8
    lfs f0, 0x2c(r22)
    fcmpu cr0, f0, f1
    beq lbl_8007A5C8
lbl_800778A8:
    addi r3, r1, 0x228
    addi r4, r30, 0x10
    addi r5, r22, 0x24
    bl fn_8007A788
    addi r3, r1, 0x228
    lfs f1, lbl_8027921C(r2)
    mr r4, r3
    bl fn_8007A7F4
    addi r3, r22, 0x24
    addi r5, r1, 0x228
    mr r4, r3
    bl fn_8007A81C
    b lbl_8007A5C8
    lwz r0, 0x0(r22)
    clrlwi. r0, r0, 31
    beq lbl_80077A94
    lwz r0, 0x4(r24)
    rlwinm. r0, r0, 0, 15, 15
    bne lbl_80077A94
    lfs f0, 0xc(r21)
    fctiwz f0, f0
    stfd f0, 0x4a8(r1)
    lwz r0, 0x4ac(r1)
    mulli r3, r0, 0xa4
    addi r0, r3, 0x4
    lwz r3, 0x8(r1)
    lwzx r0, r3, r0
    andis. r0, r0, 0x9
    bne lbl_80077A94
    lwz r0, lbl_802770E8(r13)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_80077A94
    lwz r0, 0x0(r24)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_80077A24
    lha r0, 0x5a(r24)
    cmpwi r0, 0x1
    beq lbl_800779D4
    bge lbl_80077A0C
    cmpwi r0, 0x0
    bge lbl_80077950
    b lbl_80077A0C
lbl_80077950:
    lha r3, 0x5c(r24)
    cmpwi r3, 0x0
    beq lbl_80077968
    subi r0, r3, 0x1
    sth r0, 0x5c(r24)
    b lbl_80077A14
lbl_80077968:
    lha r3, 0x5e(r24)
    lis r0, 0x4330
    stw r0, 0x4a8(r1)
    xoris r0, r3, 0x8000
    lfs f3, 0x6c(r24)
    stw r0, 0x4ac(r1)
    lfs f2, 0x70(r24)
    lfd f1, lbl_80279170(r2)
    lfd f0, 0x4a8(r1)
    fsubs f2, f2, f3
    fsubs f0, f0, f1
    fdivs f0, f2, f0
    fadds f0, f3, f0
    stfs f0, 0x6c(r24)
    lha r3, 0x5e(r24)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x5e(r24)
    bne lbl_80077A14
    lfs f0, 0x70(r24)
    stfs f0, 0x6c(r24)
    lha r0, 0x60(r24)
    sth r0, 0x5c(r24)
    lha r3, 0x5a(r24)
    addi r0, r3, 0x1
    sth r0, 0x5a(r24)
    b lbl_80077A14
lbl_800779D4:
    lha r3, 0x5c(r24)
    cmpwi r3, 0x0
    beq lbl_800779EC
    subi r0, r3, 0x1
    sth r0, 0x5c(r24)
    b lbl_80077A14
lbl_800779EC:
    lha r3, 0x62(r24)
    li r0, 0x0
    sth r3, 0x5c(r24)
    sth r0, 0x5a(r24)
    lwz r0, 0x0(r24)
    rlwinm r0, r0, 0, 22, 20
    stw r0, 0x0(r24)
    b lbl_80077A14
lbl_80077A0C:
    lfs f0, lbl_80279110(r2)
    stfs f0, 0x6c(r24)
lbl_80077A14:
    lfs f1, 0x6c(r24)
    addi r3, r22, 0x24
    bl fn_80076D4C
    b lbl_8007A5C8
lbl_80077A24:
    lwz r4, 0xb4(r3)
    cmplwi r4, 0x0
    beq lbl_80077A70
    addi r3, r1, 0x208
    addi r4, r4, 0x90
    addi r5, r22, 0x24
    bl fn_8007A638
    addi r3, r1, 0x208
    lfs f1, 0x8(r21)
    mr r4, r3
    bl fn_8007A67C
    addi r3, r22, 0x24
    addi r5, r1, 0x208
    mr r4, r3
    bl fn_8007A6B0
    addi r3, r22, 0x24
    bl fn_80076DA4
    stfs f1, 0x6c(r24)
    b lbl_8007A5C8
lbl_80077A70:
    lfs f2, 0x6c(r24)
    addi r3, r22, 0x24
    lfs f0, 0x8(r21)
    fneg f1, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x6c(r24)
    lfs f1, 0x6c(r24)
    bl fn_80076D4C
    b lbl_8007A5C8
lbl_80077A94:
    lha r0, 0x5a(r24)
    cmpwi r0, 0x0
    beq lbl_80077AA8
    li r0, 0x0
    sth r0, 0x5a(r24)
lbl_80077AA8:
    addi r3, r22, 0x24
    bl fn_80076DA4
    stfs f1, 0x6c(r24)
    b lbl_8007A5C8
    lwz r0, 0x0(r22)
    clrlwi. r0, r0, 31
    beq lbl_8007A5C8
    lha r3, 0x2(r21)
    extsh. r0, r3
    blt lbl_8007A5C8
    mulli r4, r3, 0xb4
    addi r3, r1, 0x1f8
    addi r4, r4, 0x24
    add r4, r16, r4
    bl fn_8007A7BC
    lfs f1, lbl_80279110(r2)
    lfs f0, 0x4(r21)
    fcmpu cr0, f1, f0
    bne lbl_80077B1C
    lfs f0, 0x8(r21)
    fcmpu cr0, f1, f0
    bne lbl_80077B1C
    lfs f0, 0xc(r21)
    fcmpu cr0, f1, f0
    bne lbl_80077B1C
    addi r3, r22, 0x24
    addi r4, r1, 0x1f8
    bl fn_8007A7BC
    b lbl_8007A5C8
lbl_80077B1C:
    addi r3, r22, 0x74
    addi r4, r1, 0x3e4
    bl PSMTXCopy
    addi r3, r1, 0x3e4
    bl fn_80088100
    lfs f1, 0x4(r21)
    addi r3, r1, 0x1e8
    lfs f2, 0x8(r21)
    lfs f3, 0xc(r21)
    bl Set__9nlVector3Ffff
    addi r3, r1, 0x1f8
    mr r4, r3
    bl fn_80021C8C
    addi r3, r1, 0x1e8
    addi r4, r1, 0x3e4
    mr r5, r3
    bl fn_80087F84
    addi r3, r1, 0x1f8
    addi r5, r1, 0x1e8
    mr r4, r3
    bl fn_8007A81C
    addi r3, r22, 0x24
    addi r4, r1, 0x1f8
    bl fn_8007A7BC
    b lbl_8007A5C8
    lwz r0, 0x0(r22)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_8007A5C8
    addi r3, r1, 0x1d8
    addi r4, r22, 0x24
    bl fn_8007A7BC
    lwz r0, 0x0(r24)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_80077BB0
    lfs f0, 0x4(r21)
    fneg f2, f0
    b lbl_80077BB4
lbl_80077BB0:
    lfs f2, 0x4(r21)
lbl_80077BB4:
    lfs f1, 0x1e0(r1)
    lfs f0, lbl_80279110(r2)
    fadds f2, f1, f2
    stfs f2, 0x1e0(r1)
    lfs f1, 0x8(r21)
    fcmpu cr0, f1, f0
    beq lbl_80077BD4
    b lbl_80077BE4
lbl_80077BD4:
    lfs f1, lbl_802791AC(r2)
    lfs f0, 0xc(r21)
    fadds f0, f1, f0
    fsubs f1, f0, f2
lbl_80077BE4:
    lfs f0, lbl_80279110(r2)
    stfs f1, 0x1d8(r1)
    lfs f1, 0x1e0(r1)
    stfs f0, 0x1dc(r1)
    stfs f0, 0x1e4(r1)
    lfs f0, 0xc(r21)
    fcmpo cr0, f1, f0
    ble lbl_80077C18
    stfs f0, 0x1e0(r1)
    lwz r0, 0x0(r24)
    ori r0, r0, 0x200
    stw r0, 0x0(r24)
    b lbl_80077C34
lbl_80077C18:
    fneg f0, f0
    fcmpo cr0, f1, f0
    bge lbl_80077C34
    stfs f0, 0x1e0(r1)
    lwz r0, 0x0(r24)
    rlwinm r0, r0, 0, 23, 21
    stw r0, 0x0(r24)
lbl_80077C34:
    addi r3, r22, 0x24
    addi r4, r1, 0x1d8
    bl fn_8007A7BC
    b lbl_8007A5C8
    lwz r0, 0x0(r22)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_8007A5C8
    addi r3, r1, 0x1c8
    addi r4, r22, 0x24
    bl fn_8007A7BC
    lwz r0, 0x0(r24)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_80077C74
    lfs f0, 0x4(r21)
    fneg f2, f0
    b lbl_80077C78
lbl_80077C74:
    lfs f2, 0x4(r21)
lbl_80077C78:
    lfs f1, 0x1d0(r1)
    lfs f0, lbl_80279110(r2)
    fadds f2, f1, f2
    stfs f2, 0x1d0(r1)
    lfs f1, 0x8(r21)
    fcmpu cr0, f1, f0
    beq lbl_80077C98
    b lbl_80077CA8
lbl_80077C98:
    lfs f1, lbl_802791AC(r2)
    lfs f0, 0xc(r21)
    fadds f0, f1, f0
    fsubs f1, f0, f2
lbl_80077CA8:
    lfs f0, lbl_80279110(r2)
    stfs f1, 0x1c8(r1)
    lfs f1, 0x1d0(r1)
    stfs f0, 0x1d4(r1)
    lfs f0, 0xc(r21)
    fcmpo cr0, f1, f0
    ble lbl_80077CD8
    stfs f0, 0x1d0(r1)
    lwz r0, 0x0(r24)
    ori r0, r0, 0x200
    stw r0, 0x0(r24)
    b lbl_80077CF4
lbl_80077CD8:
    fneg f0, f0
    fcmpo cr0, f1, f0
    bge lbl_80077CF4
    stfs f0, 0x1d0(r1)
    lwz r0, 0x0(r24)
    rlwinm r0, r0, 0, 23, 21
    stw r0, 0x0(r24)
lbl_80077CF4:
    lwz r4, 0x0(r24)
    rlwinm. r0, r4, 0, 18, 18
    beq lbl_80077D50
    lha r3, 0x2(r21)
    lis r0, 0x4330
    stw r0, 0x4a8(r1)
    xoris r0, r3, 0x8000
    lfd f1, lbl_80279170(r2)
    stw r0, 0x4ac(r1)
    lfs f2, lbl_80279220(r2)
    lfd f0, 0x4a8(r1)
    lfs f4, 0x4(r21)
    fsubs f3, f0, f1
    lfs f1, 0x1cc(r1)
    lfs f0, lbl_80279224(r2)
    fdivs f2, f3, f2
    fnmsubs f1, f4, f2, f1
    fcmpo cr0, f1, f0
    stfs f1, 0x1cc(r1)
    bge lbl_80077D9C
    rlwinm r0, r4, 0, 19, 17
    stw r0, 0x0(r24)
    b lbl_80077D9C
lbl_80077D50:
    lha r3, 0x2(r21)
    lis r0, 0x4330
    stw r0, 0x4a8(r1)
    xoris r0, r3, 0x8000
    lfd f1, lbl_80279170(r2)
    stw r0, 0x4ac(r1)
    lfs f2, lbl_80279220(r2)
    lfd f0, 0x4a8(r1)
    lfs f4, 0x4(r21)
    fsubs f3, f0, f1
    lfs f1, 0x1cc(r1)
    lfs f0, lbl_80279228(r2)
    fdivs f2, f3, f2
    fmadds f1, f4, f2, f1
    fcmpo cr0, f1, f0
    stfs f1, 0x1cc(r1)
    ble lbl_80077D9C
    ori r0, r4, 0x2000
    stw r0, 0x0(r24)
lbl_80077D9C:
    addi r3, r22, 0x24
    addi r4, r1, 0x1c8
    bl fn_8007A7BC
    b lbl_8007A5C8
    lha r3, 0x2(r21)
    extsh. r0, r3
    blt lbl_8007A5C8
    mulli r4, r3, 0xb4
    addi r3, r1, 0x1bc
    addi r4, r4, 0x24
    add r4, r16, r4
    bl dJointSetCharacterNoMotionDirection
    addi r3, r22, 0x24
    addi r4, r1, 0x1bc
    bl dJointSetCharacterNoMotionDirection
    b lbl_8007A5C8
    lha r3, 0x2(r21)
    extsh. r0, r3
    blt lbl_8007A5C8
    mulli r4, r3, 0xb4
    addi r3, r1, 0x1ac
    addi r4, r4, 0x24
    add r4, r16, r4
    bl dJointSetCharacterNoMotionDirection
    lbz r0, 0x1(r21)
    cmpwi r0, 0x1
    beq lbl_80077EA0
    bge lbl_80077E18
    cmpwi r0, 0x0
    bge lbl_80077E24
    b lbl_8007800C
lbl_80077E18:
    cmpwi r0, 0x3
    bge lbl_8007800C
    b lbl_80077F44
lbl_80077E24:
    lfs f3, 0x1b0(r1)
    lfs f2, lbl_80279110(r2)
    fcmpo cr0, f3, f2
    cror eq, gt, eq
    bne lbl_80077E78
    lfs f2, 0x1ac(r1)
    addi r3, r1, 0x1ac
    lfs f0, 0x4(r21)
    mr r4, r3
    lfs f1, 0x1b4(r1)
    li r5, 0x78
    fmuls f0, f2, f0
    stfs f0, 0x1ac(r1)
    lfs f0, 0x8(r21)
    fmuls f0, f3, f0
    stfs f0, 0x1b0(r1)
    lfs f0, 0xc(r21)
    fmuls f0, f1, f0
    stfs f0, 0x1b4(r1)
    bl fn_80087D6C
    b lbl_8007800C
lbl_80077E78:
    lfs f0, 0x4(r21)
    lfs f1, 0x1ac(r1)
    stfs f2, 0x1b0(r1)
    fmuls f0, f1, f0
    lfs f1, 0x1b4(r1)
    stfs f0, 0x1ac(r1)
    lfs f0, 0xc(r21)
    fmuls f0, f1, f0
    stfs f0, 0x1b4(r1)
    b lbl_8007800C
lbl_80077EA0:
    addi r3, r1, 0x1ac
    mr r4, r3
    bl fn_80076330
    lfs f2, 0x1ac(r1)
    lfs f0, 0x8(r21)
    lfs f1, lbl_80279110(r2)
    fmuls f0, f2, f0
    stfs f0, 0x1b0(r1)
    lfs f2, 0x4(r21)
    fcmpo cr0, f0, f2
    cror eq, gt, eq
    bne lbl_80077EDC
    fmr f1, f0
    stfs f2, 0x1b0(r1)
    b lbl_80077EF4
lbl_80077EDC:
    fneg f2, f2
    fcmpo cr0, f0, f2
    cror eq, lt, eq
    bne lbl_80077EF4
    fmr f1, f0
    stfs f2, 0x1b0(r1)
lbl_80077EF4:
    lfs f0, lbl_80279110(r2)
    fcmpu cr0, f0, f1
    beq lbl_80077F2C
    bl fn_8007A6F4
    frsp f2, f1
    lfs f0, 0x4(r21)
    lfs f1, 0xc(r21)
    fdivs f2, f0, f2
    fcmpo cr0, f2, f1
    bge lbl_80077F20
    fmr f2, f1
lbl_80077F20:
    lfs f0, 0x1ac(r1)
    fmuls f0, f0, f2
    stfs f0, 0x1ac(r1)
lbl_80077F2C:
    lfs f0, lbl_80279110(r2)
    addi r3, r1, 0x1ac
    mr r4, r3
    stfs f0, 0x1b4(r1)
    bl fn_800761C4
    b lbl_8007800C
lbl_80077F44:
    addi r3, r1, 0x1ac
    mr r4, r3
    bl fn_80076330
    lfs f1, 0x1ac(r1)
    bl fn_8007A6F4
    frsp f1, f1
    lfs f0, 0x4(r21)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_80077F90
    lfs f1, lbl_80279110(r2)
    addi r3, r1, 0x19c
    fmr f2, f1
    fmr f3, f1
    bl Set__9nlVector3Ffff
    addi r3, r22, 0x4
    addi r4, r1, 0x19c
    bl dJointSetCharacterNoMotionDirection
    b lbl_80077FBC
lbl_80077F90:
    fsubs f1, f1, f0
    lfs f0, lbl_8027922C(r2)
    lfs f2, lbl_80279110(r2)
    addi r3, r1, 0x19c
    fdivs f0, f1, f0
    fmr f3, f2
    fneg f1, f0
    bl Set__9nlVector3Ffff
    addi r3, r22, 0x4
    addi r4, r1, 0x19c
    bl dJointSetCharacterNoMotionDirection
lbl_80077FBC:
    lfs f1, 0x1b0(r1)
    bl fn_8007A6F4
    frsp f3, f1
    lfs f1, lbl_80279198(r2)
    lfs f2, lbl_80279114(r2)
    lfs f0, lbl_80279230(r2)
    fdivs f1, f3, f1
    fsubs f2, f2, f1
    fcmpo cr0, f2, f0
    bge lbl_80077FE8
    fmr f2, f0
lbl_80077FE8:
    lfs f1, 0x1ac(r1)
    addi r3, r1, 0x1ac
    lfs f0, lbl_80279110(r2)
    mr r4, r3
    fmuls f1, f1, f2
    stfs f0, 0x1b0(r1)
    stfs f1, 0x1ac(r1)
    stfs f0, 0x1b4(r1)
    bl fn_800761C4
lbl_8007800C:
    addi r3, r22, 0x24
    addi r4, r1, 0x1ac
    bl dJointSetCharacterNoMotionDirection
    b lbl_8007A5C8
    lha r3, 0x2(r21)
    extsh. r0, r3
    blt lbl_8007A5C8
    mulli r4, r3, 0xb4
    addi r3, r1, 0x18c
    addi r4, r4, 0x24
    add r4, r16, r4
    bl dJointSetCharacterNoMotionDirection
    lbz r0, 0x1(r21)
    cmpwi r0, 0x2
    beq lbl_800780F4
    bge lbl_8007805C
    cmpwi r0, 0x0
    beq lbl_80078068
    bge lbl_8007809C
    b lbl_8007822C
lbl_8007805C:
    cmpwi r0, 0x4
    bge lbl_8007822C
    b lbl_800781D8
lbl_80078068:
    lfs f1, 0x18c(r1)
    lfs f0, 0x4(r21)
    lfs f2, 0x190(r1)
    fmuls f0, f1, f0
    lfs f1, 0x194(r1)
    stfs f0, 0x18c(r1)
    lfs f0, 0x8(r21)
    fmuls f0, f2, f0
    stfs f0, 0x190(r1)
    lfs f0, 0xc(r21)
    fmuls f0, f1, f0
    stfs f0, 0x194(r1)
    b lbl_8007822C
lbl_8007809C:
    addi r3, r1, 0x18c
    mr r4, r3
    bl fn_80076330
    lfs f1, 0x190(r1)
    lfs f0, 0x4(r21)
    fdivs f1, f1, f0
    bl fn_8007A6F4
    frsp f1, f1
    lfs f0, lbl_80279114(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_800780D0
    fmr f1, f0
lbl_800780D0:
    lfs f0, 0x18c(r1)
    addi r3, r1, 0x18c
    mr r4, r3
    fmuls f0, f0, f1
    stfs f0, 0x18c(r1)
    lfs f0, 0xc(r21)
    stfs f0, 0x190(r1)
    bl fn_800761C4
    b lbl_8007822C
lbl_800780F4:
    addi r3, r1, 0x18c
    mr r4, r3
    bl fn_80076330
    lfs f1, 0x18c(r1)
    bl fn_8007A6F4
    frsp f1, f1
    lfs f0, 0x4(r21)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_80078134
    lfs f1, lbl_80279110(r2)
    addi r3, r22, 0x4
    fmr f2, f1
    fmr f3, f1
    bl Set__9nlVector3Ffff
    b lbl_80078154
lbl_80078134:
    fsubs f1, f1, f0
    lfs f0, lbl_80279234(r2)
    lfs f2, lbl_80279110(r2)
    addi r3, r22, 0x4
    fdivs f0, f1, f0
    fmr f3, f2
    fneg f1, f0
    bl Set__9nlVector3Ffff
lbl_80078154:
    lfs f1, 0x190(r1)
    lfs f0, 0x8(r21)
    fdivs f1, f1, f0
    bl fn_8007A6F4
    frsp f2, f1
    lfs f0, lbl_80279238(r2)
    fcmpo cr0, f2, f0
    ble lbl_80078178
    fmr f2, f0
lbl_80078178:
    lfs f0, lbl_8027923C(r2)
    fcmpo cr0, f2, f0
    bge lbl_80078188
    fmr f2, f0
lbl_80078188:
    lfs f0, 0x18c(r1)
    lfs f1, 0x190(r1)
    fmuls f0, f0, f2
    stfs f0, 0x18c(r1)
    bl fn_8007A6F4
    frsp f2, f1
    lfs f1, lbl_80279140(r2)
    lfs f0, lbl_80279240(r2)
    fmuls f2, f2, f1
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_800781BC
    fmr f2, f0
lbl_800781BC:
    lfs f0, 0xc(r21)
    addi r3, r1, 0x18c
    mr r4, r3
    fmuls f0, f2, f0
    stfs f0, 0x190(r1)
    bl fn_800761C4
    b lbl_8007822C
lbl_800781D8:
    addi r3, r1, 0x18c
    mr r4, r3
    bl fn_80076330
    lfs f1, 0x190(r1)
    lfs f0, 0x4(r21)
    fdivs f1, f1, f0
    bl fn_8007A6F4
    frsp f1, f1
    lfs f0, lbl_80279114(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_8007820C
    fmr f1, f0
lbl_8007820C:
    lfs f0, 0x18c(r1)
    addi r3, r1, 0x18c
    mr r4, r3
    fmuls f0, f0, f1
    stfs f0, 0x18c(r1)
    lfs f0, 0xc(r21)
    stfs f0, 0x190(r1)
    bl fn_800761C4
lbl_8007822C:
    addi r3, r22, 0x24
    addi r4, r1, 0x18c
    bl dJointSetCharacterNoMotionDirection
    b lbl_8007A5C8
    lha r0, 0x2(r21)
    cmpwi r0, 0x0
    blt lbl_8007A5C8
    lwz r4, 0x4e0(r1)
    addi r3, r1, 0x17c
    bl dJointSetCharacterNoMotionDirection
    addi r3, r1, 0x17c
    mr r4, r3
    bl fn_80076330
    lfs f2, lbl_802791A0(r2)
    lfs f0, 0x17c(r1)
    lfs f1, lbl_80279244(r2)
    fmuls f2, f2, f0
    lfs f0, lbl_8027919C(r2)
    fneg f3, f2
    frsp f2, f3
    stfs f3, 0x16c(r1)
    fdivs f2, f2, f1
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_80078294
    fmr f2, f0
lbl_80078294:
    lfs f0, lbl_80279248(r2)
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_800782A8
    fmr f2, f0
lbl_800782A8:
    lfs f1, lbl_802791C0(r2)
    lfs f0, lbl_80279110(r2)
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    bge lbl_800782C0
    fneg f1, f1
lbl_800782C0:
    lfs f3, lbl_80279110(r2)
    addi r3, r1, 0x16c
    bl Set__9nlVector3Ffff
    addi r3, r22, 0x4
    addi r4, r1, 0x16c
    bl dJointSetCharacterNoMotionDirection
    addi r3, r1, 0x17c
    mr r4, r3
    bl fn_800761C4
    b lbl_8007A5C8
    lwz r0, 0xc(r1)
    cmpwi r0, 0x0
    beq lbl_8007A5C8
    lwz r0, 0x0(r22)
    clrlwi. r0, r0, 31
    beq lbl_800787EC
    lbz r0, 0x1(r21)
    li r18, 0x1
    lwz r14, 0x40(r17)
    clrlwi. r0, r0, 31
    bne lbl_8007833C
    lwz r0, 0x854(r17)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_80078324
    li r18, 0x0
lbl_80078324:
    lfs f1, lbl_8027924C(r2)
    addi r3, r1, 0x110
    lfs f2, lbl_80279110(r2)
    lfs f3, lbl_80279250(r2)
    bl Set__9nlVector3Ffff
    b lbl_80078360
lbl_8007833C:
    lwz r0, 0x854(r17)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_8007834C
    li r18, 0x0
lbl_8007834C:
    lfs f1, lbl_8027924C(r2)
    addi r3, r1, 0x110
    lfs f2, lbl_80279110(r2)
    lfs f3, lbl_80279254(r2)
    bl Set__9nlVector3Ffff
lbl_80078360:
    cmplwi r18, 0x0
    beq lbl_80078760
    lwz r3, 0x4e8(r1)
    lis r4, 0x8000
    addi r0, r4, 0xc
    lwz r3, 0x8(r3)
    and. r0, r3, r0
    beq lbl_80078390
    bl fn_800D0E68
    cmpwi r3, 0x0
    beq lbl_80078390
    li r14, 0x0
lbl_80078390:
    cmplwi r14, 0x0
    bne lbl_8007840C
    lbz r0, 0x1(r21)
    clrlwi. r0, r0, 31
    bne lbl_800783C0
    lfs f1, lbl_80279258(r2)
    addi r3, r1, 0x14c
    lfs f2, lbl_802791C8(r2)
    lfs f3, lbl_8027925C(r2)
    lfs f4, lbl_80279110(r2)
    bl dVector4Set
    b lbl_800783D8
lbl_800783C0:
    lfs f1, lbl_80279258(r2)
    addi r3, r1, 0x14c
    lfs f2, lbl_802791C8(r2)
    lfs f3, lbl_80279134(r2)
    lfs f4, lbl_80279110(r2)
    bl dVector4Set
lbl_800783D8:
    addi r3, r1, 0x15c
    addi r4, r1, 0x14c
    addi r5, r22, 0x24
    bl fn_8007A638
    addi r3, r1, 0x15c
    lfs f1, lbl_80279260(r2)
    mr r4, r3
    bl fn_8007A67C
    addi r3, r22, 0x24
    addi r5, r1, 0x15c
    mr r4, r3
    bl fn_8007A6B0
    b lbl_8007A5C8
lbl_8007840C:
    lwz r0, lbl_802770E8(r13)
    clrlwi. r0, r0, 31
    bne lbl_80078458
    lwz r0, 0x10(r24)
    cmplwi r0, 0x0
    beq lbl_80078458
    lwz r3, 0xa8(r22)
    bl fn_80087B40
    addi r4, r1, 0x15c
    bl maybeLoadBonePosition
    lwz r3, 0x10(r24)
    bl fn_80087B40
    addi r4, r1, 0x14c
    bl maybeLoadBonePosition
    addi r3, r1, 0x15c
    addi r4, r1, 0x14c
    mr r5, r3
    bl fn_8007A788
    b lbl_80078488
lbl_80078458:
    lwz r3, 0xa8(r22)
    bl fn_80087B40
    addi r4, r1, 0x15c
    bl maybeLoadBonePosition
    li r3, 0x0
    bl fn_8001D71C
    addi r4, r1, 0x14c
    bl HSD_CObjGetEyePosition
    addi r3, r1, 0x15c
    addi r4, r1, 0x14c
    mr r5, r3
    bl fn_8007A788
lbl_80078488:
    addi r3, r1, 0x15c
    li r5, 0x79
    mr r4, r3
    bl fn_80087D6C
    lha r3, 0x2(r21)
    extsh. r0, r3
    blt lbl_80078534
    mulli r3, r3, 0xb4
    addi r0, r3, 0xa8
    lwzx r3, r16, r0
    bl fn_80087B40
    addi r4, r22, 0x74
    mr r14, r3
    addi r5, r1, 0x3b4
    bl PSMTXConcat
    addi r3, r1, 0x3b4
    mr r4, r3
    bl fn_8007A6FC
    addi r3, r1, 0x3b4
    bl fn_80088100
    addi r3, r1, 0x14c
    bl fn_8008832C
    addi r3, r1, 0x14c
    addi r4, r1, 0x3b4
    mr r5, r3
    bl fn_80087F84
    lfs f1, lbl_80279130(r2)
    addi r3, r1, 0x14c
    lfs f0, 0x30(r22)
    addi r4, r1, 0x3b4
    fmuls f0, f1, f0
    stfs f0, 0x158(r1)
    bl fn_80075F90
    addi r4, r1, 0x3b4
    mr r3, r14
    mr r5, r4
    bl PSMTXConcat
    addi r3, r1, 0x3b4
    mr r4, r3
    bl fn_8007A6FC
    addi r3, r1, 0x3b4
    bl fn_80088100
    b lbl_80078584
lbl_80078534:
    lwz r3, 0xa8(r22)
    bl fn_80087B40
    addi r4, r22, 0x74
    addi r5, r1, 0x3b4
    bl PSMTXConcat
    addi r3, r1, 0x3b4
    mr r4, r3
    bl fn_8007A6FC
    addi r3, r1, 0x3b4
    bl fn_80088100
    addi r3, r1, 0x14c
    bl fn_8008832C
    addi r3, r1, 0x14c
    addi r4, r1, 0x3b4
    mr r5, r3
    bl fn_80087F84
    lfs f1, lbl_80279130(r2)
    lfs f0, 0x30(r22)
    fmuls f0, f1, f0
    stfs f0, 0x158(r1)
lbl_80078584:
    addi r3, r1, 0x13c
    addi r4, r1, 0x15c
    bl dJointSetCharacterNoMotionDirection
    addi r3, r1, 0x15c
    addi r4, r1, 0x3b4
    mr r5, r3
    bl fn_80087F84
    addi r3, r1, 0x12c
    addi r4, r1, 0x15c
    bl dJointSetCharacterNoMotionDirection
    addi r3, r1, 0x11c
    addi r4, r1, 0x15c
    bl dJointSetCharacterNoMotionDirection
    addi r3, r1, 0x15c
    mr r4, r3
    bl fn_80087BFC
    lha r0, 0x5c(r24)
    lfs f27, 0x160(r1)
    cmpwi r0, 0x0
    bne lbl_80078638
    lwz r3, lbl_802770E0(r13)
    lwz r0, 0x1bc(r3)
    srawi r3, r0, 31
    xor r0, r3, r0
    subf r0, r3, r0
    cmpwi r0, 0x1000
    bge lbl_80078638
    fmr f1, f27
    bl fn_8007A6F4
    lfd f0, lbl_80279208(r2)
    fcmpo cr0, f1, f0
    ble lbl_80078638
    lfs f0, lbl_80279110(r2)
    fcmpo cr0, f27, f0
    bge lbl_80078624
    lfs f0, lbl_80279184(r2)
    lfs f1, lbl_80279120(r2)
    fsubs f0, f0, f27
    fmuls f27, f1, f0
    b lbl_8007865C
lbl_80078624:
    lfs f0, lbl_8027918C(r2)
    lfs f1, lbl_80279120(r2)
    fsubs f0, f0, f27
    fmuls f27, f1, f0
    b lbl_8007865C
lbl_80078638:
    lfs f0, lbl_80279210(r2)
    fcmpo cr0, f27, f0
    ble lbl_8007864C
    fmr f27, f0
    b lbl_8007865C
lbl_8007864C:
    lfs f0, lbl_80279214(r2)
    fcmpo cr0, f27, f0
    bge lbl_8007865C
    fmr f27, f0
lbl_8007865C:
    lfs f2, 0x15c(r1)
    addi r3, r1, 0x15c
    lfs f1, lbl_802791B0(r2)
    mr r4, r3
    lfs f0, lbl_80279110(r2)
    fmuls f1, f2, f1
    stfs f0, 0x160(r1)
    stfs f1, 0x15c(r1)
    bl fn_80087B48
    addi r3, r1, 0x15c
    addi r4, r1, 0x110
    mr r5, r3
    bl fn_8007A81C
    addi r3, r1, 0x15c
    addi r5, r1, 0x14c
    mr r4, r3
    bl fn_8007A81C
    addi r3, r1, 0x15c
    li r5, 0x78
    mr r4, r3
    bl fn_80087D6C
    lfs f0, lbl_802791A4(r2)
    addi r3, r1, 0x14c
    addi r4, r1, 0x15c
    fmuls f0, f0, f27
    stfs f0, 0x168(r1)
    bl fn_80076330
    lfs f0, 0x14c(r1)
    lfs f1, 0x4(r21)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_800786E0
    stfs f1, 0x14c(r1)
lbl_800786E0:
    addi r3, r1, 0x15c
    addi r4, r1, 0x14c
    bl fn_800761C4
    addi r3, r1, 0x15c
    addi r5, r30, 0x10
    mr r4, r3
    bl fn_8007A6B0
    addi r3, r1, 0x15c
    lfs f1, lbl_80279140(r2)
    mr r4, r3
    bl fn_8007A67C
    lwz r3, lbl_802770E0(r13)
    lwz r0, 0x12c(r3)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_8007872C
    addi r3, r22, 0x24
    addi r4, r1, 0x15c
    bl fn_8007A7BC
    b lbl_8007A5C8
lbl_8007872C:
    addi r3, r1, 0x15c
    addi r5, r22, 0x24
    mr r4, r3
    bl fn_8007A638
    addi r3, r1, 0x15c
    lfs f1, lbl_802791AC(r2)
    mr r4, r3
    bl fn_8007A67C
    addi r3, r22, 0x24
    addi r5, r1, 0x15c
    mr r4, r3
    bl fn_8007A6B0
    b lbl_8007A5C8
lbl_80078760:
    lfs f0, 0x8(r21)
    fctiwz f0, f0
    stfd f0, 0x4a8(r1)
    lwz r0, 0x4ac(r1)
    cmpwi r0, 0x0
    blt lbl_8007A5C8
    lbz r0, 0x1(r21)
    clrlwi. r0, r0, 31
    bne lbl_800787A0
    lfs f1, lbl_80279258(r2)
    addi r3, r1, 0x14c
    lfs f2, lbl_802791C8(r2)
    lfs f3, lbl_80279264(r2)
    lfs f4, lbl_80279110(r2)
    bl dVector4Set
    b lbl_800787B8
lbl_800787A0:
    lfs f1, lbl_80279258(r2)
    addi r3, r1, 0x14c
    lfs f2, lbl_802791C8(r2)
    lfs f3, lbl_80279268(r2)
    lfs f4, lbl_80279110(r2)
    bl dVector4Set
lbl_800787B8:
    addi r3, r1, 0x15c
    addi r4, r1, 0x14c
    addi r5, r22, 0x24
    bl fn_8007A638
    addi r3, r1, 0x15c
    lfs f1, lbl_80279260(r2)
    mr r4, r3
    bl fn_8007A67C
    addi r3, r22, 0x24
    addi r5, r1, 0x15c
    mr r4, r3
    bl fn_8007A6B0
    b lbl_8007A5C8
lbl_800787EC:
    lwz r0, 0x880(r17)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_8007A5C8
    lwz r4, 0x4dc(r1)
    addi r3, r22, 0x24
    bl fn_8007A7BC
    b lbl_8007A5C8
    lwz r0, 0x0(r22)
    clrlwi. r0, r0, 31
    beq lbl_800788DC
    lha r0, 0x2(r21)
    li r3, 0x1
    cmpwi r0, 0x0
    bne lbl_80078838
    lwz r0, 0x854(r17)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_80078848
    li r3, 0x0
    b lbl_80078848
lbl_80078838:
    lwz r0, 0x854(r17)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_80078848
    li r3, 0x0
lbl_80078848:
    cmpwi r3, 0x0
    beq lbl_8007886C
    lfs f1, 0x4(r21)
    addi r3, r1, 0x100
    lfs f2, 0x8(r21)
    lfs f3, 0xc(r21)
    lfs f4, lbl_80279110(r2)
    bl dVector4Set
    b lbl_800788A8
lbl_8007886C:
    lfs f0, 0xc(r21)
    lfs f4, lbl_80279110(r2)
    fcmpo cr0, f0, f4
    bge lbl_80078894
    lfs f1, lbl_8027926C(r2)
    addi r3, r1, 0x100
    lfs f2, lbl_802791A4(r2)
    lfs f3, lbl_80279270(r2)
    bl dVector4Set
    b lbl_800788A8
lbl_80078894:
    lfs f1, lbl_8027926C(r2)
    addi r3, r1, 0x100
    lfs f2, lbl_802791A4(r2)
    lfs f3, lbl_802791C0(r2)
    bl dVector4Set
lbl_800788A8:
    addi r3, r1, 0x100
    addi r5, r22, 0x24
    mr r4, r3
    bl fn_8007A638
    addi r3, r1, 0x100
    lfs f1, lbl_80279260(r2)
    mr r4, r3
    bl fn_8007A67C
    addi r3, r22, 0x24
    addi r5, r1, 0x100
    mr r4, r3
    bl fn_8007A6B0
    b lbl_8007A5C8
lbl_800788DC:
    lwz r0, 0x880(r17)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_8007A5C8
    lwz r4, 0x4d8(r1)
    addi r3, r22, 0x24
    bl fn_8007A7BC
    b lbl_8007A5C8
    lwz r0, 0x0(r22)
    clrlwi. r0, r0, 31
    beq lbl_8007A5C8
    lfs f1, 0x4(r21)
    addi r3, r1, 0xf0
    lfs f2, 0x8(r21)
    lfs f3, lbl_80279110(r2)
    lfs f4, 0xc(r21)
    bl dVector4Set
    addi r3, r1, 0xf0
    mr r4, r3
    bl fn_800761C4
    addi r3, r1, 0xf0
    addi r5, r22, 0x24
    mr r4, r3
    bl fn_8007A638
    addi r3, r1, 0xf0
    lfs f1, lbl_80279260(r2)
    mr r4, r3
    bl fn_8007A67C
    addi r3, r22, 0x24
    addi r5, r1, 0xf0
    mr r4, r3
    bl fn_8007A6B0
    b lbl_8007A5C8
    lwz r0, 0x4(r24)
    rlwinm. r0, r0, 0, 13, 13
    bne lbl_8007A5C8
    lha r5, 0x2(r21)
    li r3, 0x0
    lfs f29, lbl_80279120(r2)
    extsh. r0, r5
    bge lbl_80078A24
    srawi r4, r5, 31
    xor r0, r4, r5
    stw r0, 0x4c8(r1)
    subf r0, r4, r0
    mulli r4, r0, 0xa4
    stw r0, 0x4c8(r1)
    lwz r0, 0x8(r1)
    add r5, r0, r4
    lwz r0, 0x4(r5)
    rlwinm. r0, r0, 0, 13, 13
    bne lbl_80078A54
    lfs f1, 0x6c(r5)
    li r3, 0x1
    lfs f0, lbl_80279110(r2)
    fcmpu cr0, f1, f0
    beq lbl_800789DC
    lha r0, 0x5a(r24)
    cmpwi r0, 0x0
    beq lbl_800789D4
    lfs f0, 0x70(r5)
    fadds f29, f1, f0
    b lbl_800789DC
lbl_800789D4:
    lfs f0, 0x74(r5)
    fadds f29, f1, f0
lbl_800789DC:
    lha r4, 0x5e(r5)
    cmpwi r4, 0x0
    beq lbl_80078A08
    subi r0, r4, 0x1
    sth r0, 0x5e(r5)
    lha r0, 0x5e(r5)
    cmpwi r0, 0x0
    bne lbl_80078A08
    lwz r0, 0x0(r5)
    rlwinm r0, r0, 0, 20, 18
    stw r0, 0x0(r5)
lbl_80078A08:
    lfs f0, 0x78(r5)
    lfs f1, 0x14(r22)
    lfs f2, lbl_80279120(r2)
    fsubs f0, f0, f1
    fmadds f0, f2, f0, f1
    stfs f0, 0x14(r22)
    b lbl_80078A54
lbl_80078A24:
    lfs f1, 0x6c(r24)
    li r3, 0x1
    lfs f0, lbl_80279110(r2)
    fcmpu cr0, f1, f0
    beq lbl_80078A3C
    fmr f29, f1
lbl_80078A3C:
    lfs f0, 0x78(r24)
    lfs f1, 0x14(r22)
    lfs f2, lbl_80279120(r2)
    fsubs f0, f0, f1
    fmadds f0, f2, f0, f1
    stfs f0, 0x14(r22)
lbl_80078A54:
    cmpwi r3, 0x0
    beq lbl_8007A5C8
    lwz r0, 0x0(r24)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80078A6C
    addi r3, r3, 0x1
lbl_80078A6C:
    lha r4, 0x5e(r24)
    cmpwi r4, 0x0
    beq lbl_80078A98
    subi r0, r4, 0x1
    sth r0, 0x5e(r24)
    lha r0, 0x5e(r24)
    cmpwi r0, 0x0
    bne lbl_80078A98
    lwz r0, 0x0(r24)
    rlwinm r0, r0, 0, 20, 18
    stw r0, 0x0(r24)
lbl_80078A98:
    cmpwi r3, 0x1
    ble lbl_80078B9C
    lha r3, 0x5c(r24)
    cmpwi r3, 0x0
    bne lbl_80078B40
    lha r0, 0x2(r21)
    cmpwi r0, 0x0
    bge lbl_80078ADC
    lwz r0, 0x4c8(r1)
    mulli r3, r0, 0xa4
    lwz r0, 0x8(r1)
    add r4, r0, r3
    lha r3, 0x5c(r4)
    lha r0, 0x60(r4)
    add r0, r3, r0
    sth r0, 0x5c(r24)
    b lbl_80078B30
lbl_80078ADC:
    lfs f28, 0xc(r21)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r0, 0x4a8(r1)
    fadds f2, f28, f28
    lfd f4, lbl_80279170(r2)
    fneg f0, f28
    stw r3, 0x4ac(r1)
    lfs f1, lbl_80279168(r2)
    lfd f3, 0x4a8(r1)
    lha r0, 0x2(r21)
    fsubs f3, f3, f4
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x4b0(r1)
    lwz r3, 0x4b4(r1)
    add r0, r0, r3
    sth r0, 0x5c(r24)
lbl_80078B30:
    lha r0, 0x5a(r24)
    xori r0, r0, 0x1
    sth r0, 0x5a(r24)
    b lbl_80078B48
lbl_80078B40:
    subi r0, r3, 0x1
    sth r0, 0x5c(r24)
lbl_80078B48:
    lha r0, 0x5a(r24)
    cmpwi r0, 0x0
    beq lbl_80078B68
    addi r3, r1, 0xe0
    addi r4, r24, 0x24
    addi r5, r22, 0x24
    bl fn_8007A788
    b lbl_80078B78
lbl_80078B68:
    addi r3, r1, 0xe0
    addi r4, r24, 0x34
    addi r5, r22, 0x24
    bl fn_8007A788
lbl_80078B78:
    fmr f1, f29
    addi r3, r1, 0xe0
    mr r4, r3
    bl fn_8007A7F4
    addi r3, r22, 0x24
    addi r5, r1, 0xe0
    mr r4, r3
    bl fn_8007A81C
    b lbl_8007A5C8
lbl_80078B9C:
    lha r0, 0x5a(r24)
    cmpwi r0, 0x0
    beq lbl_80078BB0
    li r0, 0x0
    sth r0, 0x5a(r24)
lbl_80078BB0:
    lfs f1, 0x4(r21)
    addi r3, r1, 0xe0
    lfs f2, 0x8(r21)
    lfs f3, lbl_80279110(r2)
    lfs f4, 0xc(r21)
    bl dVector4Set
    addi r3, r1, 0xe0
    mr r4, r3
    bl fn_800761C4
    addi r3, r1, 0xe0
    addi r5, r22, 0x24
    mr r4, r3
    bl fn_8007A638
    addi r3, r1, 0xe0
    lfs f1, lbl_802791BC(r2)
    mr r4, r3
    bl fn_8007A67C
    addi r3, r22, 0x24
    addi r5, r1, 0xe0
    mr r4, r3
    bl fn_8007A6B0
    b lbl_8007A5C8
    lwz r0, 0x0(r22)
    clrlwi. r0, r0, 31
    beq lbl_8007A5C8
    addi r3, r1, 0xd0
    addi r4, r30, 0x10
    addi r5, r22, 0x24
    bl fn_8007A788
    addi r3, r1, 0xd0
    lfs f1, lbl_80279120(r2)
    mr r4, r3
    bl fn_8007A7F4
    addi r3, r22, 0x24
    addi r5, r1, 0xd0
    mr r4, r3
    bl fn_8007A81C
    lfs f0, 0x4(r21)
    lfd f2, lbl_80279118(r2)
    fneg f0, f0
    lfs f1, 0x8(r22)
    lfd f3, lbl_80279278(r2)
    fmsub f0, f2, f0, f1
    fmadd f0, f3, f0, f1
    frsp f0, f0
    stfs f0, 0x8(r22)
    b lbl_8007A5C8
    lfs f1, 0x4(r21)
    bl fn_8007A6F4
    frsp f29, f1
    addi r3, r1, 0xc0
    addi r4, r22, 0x24
    bl fn_80076330
    lha r0, 0x2(r21)
    addi r3, r1, 0xb0
    mulli r4, r0, 0xb4
    addi r4, r4, 0x24
    add r4, r16, r4
    bl fn_80076330
    lfs f1, 0x4(r21)
    lfs f0, lbl_80279110(r2)
    fcmpo cr0, f1, f0
    bge lbl_80078CEC
    lfs f2, lbl_8027918C(r2)
    lfs f1, 0x8(r21)
    lfs f0, lbl_80279184(r2)
    fadds f1, f2, f1
    fcmpo cr0, f1, f0
    bge lbl_80078CD0
    lfs f0, lbl_80279188(r2)
    fadds f1, f1, f0
    b lbl_80078CE0
lbl_80078CD0:
    fcmpo cr0, f1, f2
    ble lbl_80078CE0
    lfs f0, lbl_80279188(r2)
    fsubs f1, f1, f0
lbl_80078CE0:
    lfs f0, 0xb4(r1)
    fsubs f1, f0, f1
    b lbl_80078CF8
lbl_80078CEC:
    lfs f1, 0xb4(r1)
    lfs f0, 0x8(r21)
    fsubs f1, f1, f0
lbl_80078CF8:
    lfs f0, lbl_80279184(r2)
    fcmpo cr0, f1, f0
    bge lbl_80078D10
    lfs f0, lbl_80279188(r2)
    fadds f1, f1, f0
    b lbl_80078D24
lbl_80078D10:
    lfs f0, lbl_8027918C(r2)
    fcmpo cr0, f1, f0
    ble lbl_80078D24
    lfs f0, lbl_80279188(r2)
    fsubs f1, f1, f0
lbl_80078D24:
    bl fn_8007A6F4
    frsp f2, f1
    fcmpo cr0, f2, f29
    cror eq, lt, eq
    bne lbl_80078EF0
    lbz r0, 0x1(r21)
    clrlwi r0, r0, 30
    cmpwi r0, 0x2
    beq lbl_80078D64
    bge lbl_80078D58
    cmpwi r0, 0x1
    bge lbl_80078D88
    b lbl_80078D90
lbl_80078D58:
    cmpwi r0, 0x4
    bge lbl_80078D90
    b lbl_80078D78
lbl_80078D64:
    lfs f1, 0xb0(r1)
    lfs f0, lbl_802791B0(r2)
    fmuls f0, f1, f0
    stfs f0, 0xb0(r1)
    b lbl_80078D90
lbl_80078D78:
    lfs f1, 0xb0(r1)
    lfs f0, lbl_802791A0(r2)
    fmuls f0, f1, f0
    stfs f0, 0xb0(r1)
lbl_80078D88:
    fdivs f0, f2, f29
    fmuls f2, f2, f0
lbl_80078D90:
    lbz r0, 0x1(r21)
    rlwinm r0, r0, 0, 28, 29
    cmpwi r0, 0x8
    beq lbl_80078DD0
    bge lbl_80078DB0
    cmpwi r0, 0x4
    beq lbl_80078DBC
    b lbl_80078DF4
lbl_80078DB0:
    cmpwi r0, 0xc
    beq lbl_80078DE4
    b lbl_80078DF4
lbl_80078DBC:
    lfs f1, 0xb0(r1)
    lfs f0, lbl_802791B0(r2)
    fmuls f0, f1, f0
    stfs f0, 0xb0(r1)
    b lbl_80078DF4
lbl_80078DD0:
    lfs f1, 0xb0(r1)
    lfs f0, lbl_802791A0(r2)
    fmuls f0, f1, f0
    stfs f0, 0xb0(r1)
    b lbl_80078DF4
lbl_80078DE4:
    lfs f1, 0xb0(r1)
    lfs f0, lbl_802791A4(r2)
    fmuls f0, f1, f0
    stfs f0, 0xb0(r1)
lbl_80078DF4:
    fdivs f0, f2, f29
    lfs f1, lbl_80279114(r2)
    lbz r3, 0x1(r21)
    lfs f2, 0xb0(r1)
    rlwinm. r0, r3, 0, 27, 27
    fsubs f0, f1, f0
    fmuls f3, f2, f0
    beq lbl_80078E24
    lfs f0, lbl_80279198(r2)
    fcmpo cr0, f3, f0
    ble lbl_80078E24
    fmr f3, f0
lbl_80078E24:
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_80078E34
    lfs f0, lbl_80279140(r2)
    fmuls f3, f3, f0
lbl_80078E34:
    rlwinm. r0, r3, 0, 24, 24
    beq lbl_80078E40
    b lbl_80078E50
lbl_80078E40:
    lfs f1, 0xc0(r1)
    lfs f2, lbl_80279140(r2)
    fsubs f0, f3, f1
    fmadds f3, f2, f0, f1
lbl_80078E50:
    stfs f3, 0xc0(r1)
    lfs f0, lbl_80279110(r2)
    lfs f1, 0x4(r21)
    fcmpo cr0, f1, f0
    bge lbl_80078EA8
    lbz r0, 0x1(r21)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_80078EA8
    lfs f2, lbl_8027918C(r2)
    lfs f1, 0xc(r21)
    lfs f0, lbl_80279184(r2)
    fadds f3, f2, f1
    fcmpo cr0, f3, f0
    bge lbl_80078E94
    lfs f0, lbl_80279188(r2)
    fadds f3, f3, f0
    b lbl_80078EAC
lbl_80078E94:
    fcmpo cr0, f3, f2
    ble lbl_80078EAC
    lfs f0, lbl_80279188(r2)
    fsubs f3, f3, f0
    b lbl_80078EAC
lbl_80078EA8:
    lfs f3, 0xc(r21)
lbl_80078EAC:
    lbz r0, 0x1(r21)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_80078ECC
    stfs f3, 0xc4(r1)
    addi r3, r22, 0x24
    addi r4, r1, 0xc0
    bl fn_800761C4
    b lbl_8007A5C8
lbl_80078ECC:
    lfs f1, 0xc4(r1)
    addi r3, r22, 0x24
    lfs f2, lbl_80279120(r2)
    addi r4, r1, 0xc0
    fsubs f0, f3, f1
    fmadds f0, f2, f0, f1
    stfs f0, 0xc4(r1)
    bl fn_800761C4
    b lbl_8007A5C8
lbl_80078EF0:
    lbz r0, 0x1(r21)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_8007A5C8
    addi r3, r1, 0xc0
    addi r4, r30, 0x10
    addi r5, r22, 0x24
    bl fn_8007A788
    addi r3, r1, 0xc0
    lfs f1, lbl_80279140(r2)
    mr r4, r3
    bl fn_8007A7F4
    addi r3, r22, 0x24
    addi r5, r1, 0xc0
    mr r4, r3
    bl fn_8007A81C
    b lbl_8007A5C8
    lwz r0, 0x0(r22)
    clrlwi. r0, r0, 31
    beq lbl_80079098
    lha r4, 0x2(r21)
    lis r0, 0x4330
    stw r0, 0x4b0(r1)
    addi r3, r1, 0x90
    xoris r0, r4, 0x8000
    lfd f3, lbl_80279170(r2)
    stw r0, 0x4b4(r1)
    lfs f1, 0x4(r21)
    lfd f0, 0x4b0(r1)
    lfs f2, 0x8(r21)
    fsubs f4, f0, f3
    lfs f3, lbl_80279110(r2)
    bl dVector4Set
    lbz r0, 0x1(r21)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80078F8C
    addi r3, r1, 0x90
    mr r4, r3
    bl fn_800761C4
    b lbl_80078FAC
lbl_80078F8C:
    addi r3, r1, 0xa0
    addi r4, r22, 0x24
    bl fn_80076330
    lbz r0, 0x1(r21)
    clrlwi. r0, r0, 31
    beq lbl_80078FAC
    lfs f0, 0x8(r21)
    stfs f0, 0xa4(r1)
lbl_80078FAC:
    lbz r3, 0x1(r21)
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_80078FF0
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_80078FD8
    addi r3, r22, 0x24
    lfs f1, 0xc(r21)
    mr r5, r3
    addi r4, r1, 0x90
    bl fn_80076450
    b lbl_8007907C
lbl_80078FD8:
    addi r3, r1, 0xa0
    lfs f1, 0xc(r21)
    mr r5, r3
    addi r4, r1, 0x90
    bl fn_80076450
    b lbl_8007907C
lbl_80078FF0:
    lha r0, 0x5c(r24)
    cmpwi r0, 0x0
    beq lbl_8007900C
    lfs f0, 0xc(r21)
    li r0, 0x0
    stfs f0, 0x6c(r24)
    sth r0, 0x5c(r24)
lbl_8007900C:
    lfs f1, 0x6c(r24)
    lfs f0, lbl_80279110(r2)
    fcmpu cr0, f1, f0
    beq lbl_8007907C
    lfs f1, lbl_80279114(r2)
    addi r3, r24, 0x6c
    addi r4, r1, 0x14
    bl fn_8007655C
    cmpwi r3, 0x0
    beq lbl_80079044
    addi r3, r1, 0xa0
    addi r4, r1, 0x90
    bl fn_8007A7BC
    b lbl_8007907C
lbl_80079044:
    lbz r0, 0x1(r21)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80079068
    addi r3, r22, 0x24
    lfs f1, 0x14(r1)
    mr r5, r3
    addi r4, r1, 0x90
    bl fn_80076450
    b lbl_8007907C
lbl_80079068:
    addi r3, r1, 0xa0
    lfs f1, 0x14(r1)
    mr r5, r3
    addi r4, r1, 0x90
    bl fn_80076450
lbl_8007907C:
    lbz r0, 0x1(r21)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_8007A5C8
    addi r3, r22, 0x24
    addi r4, r1, 0xa0
    bl fn_800761C4
    b lbl_8007A5C8
lbl_80079098:
    lbz r3, 0x1(r21)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_8007A5C8
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_800790C4
    addi r3, r22, 0x24
    lfs f1, 0xc(r21)
    mr r5, r3
    addi r4, r30, 0x10
    bl fn_80076450
    b lbl_8007A5C8
lbl_800790C4:
    addi r3, r22, 0x24
    lfs f1, lbl_80279120(r2)
    mr r5, r3
    addi r4, r30, 0x10
    bl fn_80076450
    b lbl_8007A5C8
    lbz r3, 0x1(r21)
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_8007915C
    lwz r0, 0x0(r22)
    clrlwi. r0, r0, 31
    beq lbl_80079124
    lfs f1, 0x4(r21)
    addi r3, r1, 0x80
    lfs f2, 0x8(r21)
    lfs f3, 0xc(r21)
    lfs f4, lbl_80279110(r2)
    bl dVector4Set
    addi r3, r22, 0x14
    lfs f1, lbl_80279120(r2)
    mr r5, r3
    addi r4, r1, 0x80
    bl fn_800764E8
    b lbl_8007A5C8
lbl_80079124:
    clrlwi. r0, r3, 31
    beq lbl_8007A5C8
    lfs f1, lbl_80279114(r2)
    addi r3, r1, 0x80
    lfs f4, lbl_80279110(r2)
    fmr f2, f1
    fmr f3, f1
    bl dVector4Set
    addi r3, r22, 0x14
    lfs f1, lbl_80279120(r2)
    mr r5, r3
    addi r4, r1, 0x80
    bl fn_800764E8
    b lbl_8007A5C8
lbl_8007915C:
    lwz r0, 0x0(r22)
    clrlwi. r0, r0, 31
    beq lbl_800791CC
    lfs f0, 0x6c(r24)
    lfs f4, lbl_80279110(r2)
    fcmpu cr0, f0, f4
    beq lbl_8007A5C8
    lfs f1, 0x4(r21)
    addi r3, r1, 0x80
    lfs f2, 0x8(r21)
    lfs f3, 0xc(r21)
    bl dVector4Set
    lfs f1, lbl_80279114(r2)
    addi r3, r24, 0x6c
    addi r4, r1, 0x10
    bl fn_8007655C
    cmpwi r3, 0x0
    beq lbl_800791B4
    addi r3, r22, 0x14
    addi r4, r1, 0x80
    bl fn_8007A7BC
    b lbl_8007A5C8
lbl_800791B4:
    addi r3, r22, 0x14
    lfs f1, 0x10(r1)
    mr r5, r3
    addi r4, r1, 0x80
    bl fn_800764E8
    b lbl_8007A5C8
lbl_800791CC:
    lfs f0, 0x6c(r24)
    lfs f4, lbl_80279110(r2)
    fcmpu cr0, f0, f4
    beq lbl_8007A5C8
    lfs f1, lbl_80279114(r2)
    addi r3, r1, 0x80
    fmr f2, f1
    fmr f3, f1
    bl dVector4Set
    lfs f1, lbl_80279114(r2)
    addi r3, r24, 0x6c
    addi r4, r1, 0x10
    bl fn_8007655C
    cmpwi r3, 0x0
    beq lbl_80079218
    addi r3, r22, 0x14
    addi r4, r1, 0x80
    bl fn_8007A7BC
    b lbl_8007A5C8
lbl_80079218:
    addi r3, r22, 0x14
    lfs f1, 0x10(r1)
    mr r5, r3
    addi r4, r1, 0x80
    bl fn_800764E8
    b lbl_8007A5C8
    lha r3, 0x5c(r24)
    cmpwi r3, 0x0
    bne lbl_80079320
    lha r0, 0x2(r21)
    sth r0, 0x5c(r24)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x4b4(r1)
    lfd f1, lbl_80279170(r2)
    stw r0, 0x4b0(r1)
    lfs f4, lbl_802791A4(r2)
    lfd f0, 0x4b0(r1)
    lfs f3, lbl_80279168(r2)
    fsubs f5, f0, f1
    lfs f2, lbl_80279200(r2)
    lfs f1, 0x4(r21)
    lfs f0, 0x24(r24)
    fmuls f4, f4, f5
    fdivs f3, f4, f3
    fadds f2, f2, f3
    fmadds f0, f1, f2, f0
    stfs f0, 0x24(r24)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x4ac(r1)
    lfd f1, lbl_80279170(r2)
    stw r0, 0x4a8(r1)
    lfs f4, lbl_802791A4(r2)
    lfd f0, 0x4a8(r1)
    lfs f3, lbl_80279168(r2)
    fsubs f5, f0, f1
    lfs f2, lbl_80279200(r2)
    lfs f1, 0x8(r21)
    lfs f0, 0x28(r24)
    fmuls f4, f4, f5
    fdivs f3, f4, f3
    fadds f2, f2, f3
    fmadds f0, f1, f2, f0
    stfs f0, 0x28(r24)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x4bc(r1)
    lfd f1, lbl_80279170(r2)
    stw r0, 0x4b8(r1)
    lfs f4, lbl_802791A4(r2)
    lfd f0, 0x4b8(r1)
    lfs f3, lbl_80279168(r2)
    fsubs f5, f0, f1
    lfs f2, lbl_80279200(r2)
    lfs f1, 0xc(r21)
    lfs f0, 0x2c(r24)
    fmuls f4, f4, f5
    fdivs f3, f4, f3
    fadds f2, f2, f3
    fmadds f0, f1, f2, f0
    stfs f0, 0x2c(r24)
    b lbl_8007A5C8
lbl_80079320:
    subi r0, r3, 0x1
    sth r0, 0x5c(r24)
    b lbl_8007A5C8
    lha r0, 0x2(r21)
    cmpwi r0, 0x9
    beq lbl_80079408
    bge lbl_80079344
    cmpwi r0, 0x8
    bge lbl_800793B0
lbl_80079344:
    cmpwi r0, 0x8
    bge lbl_8007A5C8
    lfs f28, 0x4(r21)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x4bc(r1)
    lfs f0, 0x8(r21)
    stw r0, 0x4b8(r1)
    lfd f1, lbl_80279170(r2)
    fsubs f2, f0, f28
    lfd f0, 0x4b8(r1)
    lha r0, 0x2(r21)
    fsubs f3, f0, f1
    lfs f1, lbl_80279168(r2)
    slwi r3, r0, 1
    lfs f0, 0xc(r21)
    addi r0, r3, 0x5c
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f1, f28, f1
    fadds f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x4b0(r1)
    lwz r3, 0x4b4(r1)
    sthx r3, r24, r0
    b lbl_8007A5C8
lbl_800793B0:
    lfs f28, 0x4(r21)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x4bc(r1)
    lfs f0, 0x8(r21)
    stw r0, 0x4b8(r1)
    lfd f3, lbl_80279170(r2)
    fsubs f2, f0, f28
    lfd f0, 0x4b8(r1)
    lfs f1, lbl_80279168(r2)
    fsubs f3, f0, f3
    lfs f0, 0xc(r21)
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f1, f28, f1
    fadds f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x4b0(r1)
    lwz r0, 0x4b4(r1)
    sth r0, 0x58(r24)
    b lbl_8007A5C8
lbl_80079408:
    lfs f28, 0x4(r21)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x4bc(r1)
    lfs f0, 0x8(r21)
    stw r0, 0x4b8(r1)
    lfd f3, lbl_80279170(r2)
    fsubs f2, f0, f28
    lfd f0, 0x4b8(r1)
    lfs f1, lbl_80279168(r2)
    fsubs f3, f0, f3
    lfs f0, 0xc(r21)
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f1, f28, f1
    fadds f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x4b0(r1)
    lwz r0, 0x4b4(r1)
    sth r0, 0x5a(r24)
    b lbl_8007A5C8
    lha r0, 0x2(r21)
    cmpwi r0, 0x4
    beq lbl_800794C8
    bge lbl_8007A5C8
    lfs f28, 0x4(r21)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x4bc(r1)
    lfs f0, 0x8(r21)
    stw r0, 0x4b8(r1)
    lfd f1, lbl_80279170(r2)
    fsubs f2, f0, f28
    lfd f0, 0x4b8(r1)
    lha r0, 0x2(r21)
    fsubs f3, f0, f1
    lfs f1, lbl_80279168(r2)
    slwi r3, r0, 2
    lfs f0, 0xc(r21)
    addi r0, r3, 0x6c
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f1, f28, f1
    fadds f0, f0, f1
    stfsx f0, r24, r0
    b lbl_8007A5C8
lbl_800794C8:
    lfs f28, 0x4(r21)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x4bc(r1)
    lfs f0, 0x8(r21)
    stw r0, 0x4b8(r1)
    lfd f3, lbl_80279170(r2)
    fsubs f2, f0, f28
    lfd f0, 0x4b8(r1)
    lfs f1, lbl_80279168(r2)
    fsubs f3, f0, f3
    lfs f0, 0xc(r21)
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f1, f28, f1
    fadds f0, f0, f1
    stfs f0, 0x54(r24)
    b lbl_8007A5C8
    lha r3, 0x5c(r24)
    cmpwi r3, 0x0
    bne lbl_800795D8
    bl HSD_Rand
    clrlwi. r0, r3, 29
    bne lbl_80079544
    lfs f0, 0x4(r21)
    fctiwz f0, f0
    stfd f0, 0x4b8(r1)
    lwz r0, 0x4bc(r1)
    sth r0, 0x5c(r24)
    b lbl_80079590
lbl_80079544:
    lfs f28, 0x4(r21)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x4bc(r1)
    lfs f0, 0x8(r21)
    stw r0, 0x4b8(r1)
    lfd f3, lbl_80279170(r2)
    fsubs f1, f0, f28
    lfd f2, 0x4b8(r1)
    lfs f0, lbl_80279168(r2)
    fsubs f2, f2, f3
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    fadds f0, f28, f0
    fctiwz f0, f0
    stfd f0, 0x4b0(r1)
    lwz r0, 0x4b4(r1)
    sth r0, 0x5c(r24)
lbl_80079590:
    lfs f1, 0xc(r21)
    lfs f3, lbl_80279110(r2)
    fcmpo cr0, f1, f3
    bge lbl_800795B8
    fmr f4, f3
    lfs f2, lbl_8027918C(r2)
    fneg f1, f1
    addi r3, r1, 0x70
    bl dVector4Set
    b lbl_800795C8
lbl_800795B8:
    fmr f2, f3
    addi r3, r1, 0x70
    fmr f4, f3
    bl dVector4Set
lbl_800795C8:
    addi r3, r22, 0x24
    addi r4, r1, 0x70
    bl fn_800761C4
    b lbl_800795E0
lbl_800795D8:
    subi r0, r3, 0x1
    sth r0, 0x5c(r24)
lbl_800795E0:
    addi r3, r22, 0x24
    lfs f1, lbl_80279120(r2)
    mr r5, r3
    addi r4, r30, 0x10
    bl fn_800764E8
    b lbl_8007A5C8
    li r0, 0x7c
    addi r19, r1, 0x18
    sth r0, 0x4ce(r1)
    li r0, 0x3
    la r20, lbl_80276958(r13)
    sth r0, 0x4cc(r1)
    lwz r25, 0x10(r24)
    cmplwi r25, 0x0
    beq lbl_8007A5C8
    addi r26, r24, 0x34
    lfs f0, lbl_80279110(r2)
    lfs f1, 0x34(r24)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_8007A5C8
    lfs f1, 0x38(r24)
    mr r3, r26
    lfs f2, 0x3c(r24)
    bl fn_80075EE8
    cmpwi r3, 0x0
    beq lbl_800796D8
    lha r14, 0x4ce(r1)
    li r27, 0x0
    lha r18, 0x4cc(r1)
    li r23, 0x0
    mulli r28, r14, 0xb4
    b lbl_800796C4
lbl_80079664:
    lwz r0, 0x4(r24)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_80079684
    lhax r0, r20, r27
    cmpw r14, r0
    bne lbl_80079684
    addi r27, r27, 0x2
    b lbl_800796B8
lbl_80079684:
    lhax r0, r20, r27
    cmpw r14, r0
    bne lbl_800796B8
    lha r0, 0x66(r24)
    lwz r3, 0x3c(r15)
    mulli r4, r0, 0xd
    lhax r0, r19, r27
    add r3, r3, r28
    add r0, r4, r0
    mulli r0, r0, 0x30
    add r4, r25, r0
    bl fn_80075F20
    addi r27, r27, 0x2
lbl_800796B8:
    addi r14, r14, 0x1
    addi r28, r28, 0xb4
    addi r23, r23, 0x1
lbl_800796C4:
    cmpw r23, r18
    blt lbl_80079664
    lfs f0, lbl_80279200(r2)
    stfs f0, 0x0(r26)
    b lbl_8007A5C8
lbl_800796D8:
    lha r14, 0x4ce(r1)
    li r23, 0x0
    lfs f0, 0x0(r26)
    li r26, 0x0
    lfs f1, 0x38(r24)
    mulli r27, r14, 0xb4
    lha r18, 0x4cc(r1)
    fsubs f27, f1, f0
    b lbl_80079760
lbl_800796FC:
    lwz r0, 0x4(r24)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_8007971C
    lhax r0, r20, r26
    cmpw r14, r0
    bne lbl_8007971C
    addi r26, r26, 0x2
    b lbl_80079754
lbl_8007971C:
    lhax r0, r20, r26
    cmpw r14, r0
    bne lbl_80079754
    lha r0, 0x66(r24)
    fmr f1, f27
    lwz r3, 0x3c(r15)
    mulli r4, r0, 0xd
    lhax r0, r19, r26
    add r3, r3, r27
    add r0, r4, r0
    mulli r0, r0, 0x30
    add r4, r25, r0
    bl fn_80075CCC
    addi r26, r26, 0x2
lbl_80079754:
    addi r14, r14, 0x1
    addi r27, r27, 0xb4
    addi r23, r23, 0x1
lbl_80079760:
    cmpw r23, r18
    blt lbl_800796FC
    b lbl_8007A5C8
    li r0, 0x7c
    addi r19, r1, 0x18
    sth r0, 0x4ce(r1)
    li r0, 0x3
    la r20, lbl_80276958(r13)
    sth r0, 0x4cc(r1)
    lwz r4, 0x4(r24)
    lwz r0, 0x7c(r24)
    rlwinm. r3, r4, 0, 12, 12
    lwz r18, 0x10(r24)
    stw r0, 0x4c4(r1)
    beq lbl_8007A5C8
    rlwinm. r0, r4, 0, 9, 9
    beq lbl_800798F8
    cmplwi r18, 0x0
    beq lbl_8007A5C8
    lha r3, 0x60(r24)
    mr r23, r20
    lha r25, 0x4ce(r1)
    mr r26, r19
    mulli r27, r3, 0xd
    lha r28, 0x4cc(r1)
    li r29, 0x0
    mulli r14, r25, 0xb4
    b lbl_800798EC
lbl_800797D0:
    lha r0, 0x0(r23)
    cmpw r25, r0
    bne lbl_800798E0
    lha r4, 0x0(r26)
    addi r5, r14, 0x24
    lwz r0, 0x3c(r15)
    addi r3, r1, 0x60
    add r4, r27, r4
    mulli r4, r4, 0x30
    add r5, r0, r5
    add r4, r18, r4
    bl fn_8007A638
    addi r3, r1, 0x60
    lfs f1, lbl_80279120(r2)
    mr r4, r3
    bl fn_8007A67C
    lwz r0, 0x3c(r15)
    addi r3, r14, 0x24
    addi r5, r1, 0x60
    add r3, r0, r3
    mr r4, r3
    bl fn_8007A6B0
    lha r4, 0x0(r26)
    addi r5, r14, 0x14
    lwz r0, 0x3c(r15)
    addi r3, r1, 0x60
    add r4, r27, r4
    mulli r4, r4, 0x30
    add r5, r0, r5
    addi r4, r4, 0x20
    add r4, r18, r4
    bl fn_8007A788
    addi r3, r1, 0x60
    lfs f1, lbl_80279120(r2)
    mr r4, r3
    bl fn_8007A7F4
    lwz r0, 0x3c(r15)
    addi r3, r14, 0x14
    addi r5, r1, 0x60
    add r3, r0, r3
    mr r4, r3
    bl fn_8007A81C
    lha r4, 0x0(r26)
    addi r5, r14, 0x4
    lwz r0, 0x3c(r15)
    addi r3, r1, 0x60
    add r4, r27, r4
    mulli r4, r4, 0x30
    add r5, r0, r5
    addi r4, r4, 0x10
    add r4, r18, r4
    bl fn_8007A788
    addi r3, r1, 0x60
    lfs f1, lbl_80279120(r2)
    mr r4, r3
    bl fn_8007A7F4
    lwz r0, 0x3c(r15)
    addi r3, r14, 0x4
    addi r5, r1, 0x60
    add r3, r0, r3
    mr r4, r3
    bl fn_8007A81C
    lwz r3, 0x3c(r15)
    addi r23, r23, 0x2
    addi r26, r26, 0x2
    lwzx r0, r3, r14
    ori r0, r0, 0x1c0
    stwx r0, r3, r14
lbl_800798E0:
    addi r25, r25, 0x1
    addi r14, r14, 0xb4
    addi r29, r29, 0x1
lbl_800798EC:
    cmpw r29, r28
    blt lbl_800797D0
    b lbl_8007A5C8
lbl_800798F8:
    cmplwi r18, 0x0
    beq lbl_8007A5C8
    lwz r0, 0x4c4(r1)
    cmplwi r0, 0x0
    bne lbl_80079914
    rlwinm. r0, r4, 0, 3, 3
    beq lbl_8007A5C8
lbl_80079914:
    lha r3, 0x6a(r24)
    extsh. r0, r3
    beq lbl_8007A5C8
    lha r5, 0x5e(r24)
    cmpw r5, r3
    bge lbl_8007A5C8
    addi r0, r24, 0x24
    lfs f2, lbl_80279110(r2)
    mr r3, r0
    stw r0, 0x4c0(r1)
    lfs f0, 0x0(r3)
    fcmpo cr0, f0, f2
    cror eq, gt, eq
    bne lbl_8007A5C8
    lfs f1, 0x28(r24)
    lfs f3, 0x30(r24)
    fsubs f27, f1, f0
    fcmpo cr0, f3, f2
    bge lbl_80079968
    lha r14, 0x64(r24)
    b lbl_800799AC
lbl_80079968:
    fctiwz f0, f3
    rlwinm. r0, r4, 0, 3, 3
    stfd f0, 0x4b8(r1)
    lwz r14, 0x4bc(r1)
    bne lbl_800799A0
    rlwinm. r0, r4, 0, 7, 7
    beq lbl_800799A0
    lwz r3, 0x4c4(r1)
    slwi r0, r5, 4
    lfsx f0, r3, r0
    fcmpo cr0, f0, f2
    ble lbl_800799A0
    lha r0, 0x62(r24)
    add r14, r14, r0
lbl_800799A0:
    cmpwi r14, 0x10
    blt lbl_800799AC
    subi r14, r14, 0x10
lbl_800799AC:
    lfs f2, 0x2c(r24)
    lwz r3, 0x4c0(r1)
    bl fn_80075EE8
    cmpwi r3, 0x0
    beq lbl_80079B80
    lha r28, 0x4ce(r1)
    mulli r26, r14, 0xd
    lha r25, 0x4cc(r1)
    mr r29, r20
    mr r27, r19
    mulli r31, r28, 0xb4
    li r23, 0x0
    b lbl_80079A1C
lbl_800799E0:
    lha r0, 0x0(r29)
    cmpw r28, r0
    bne lbl_80079A10
    lha r0, 0x0(r27)
    lwz r3, 0x3c(r15)
    add r0, r26, r0
    mulli r0, r0, 0x30
    add r3, r3, r31
    add r4, r18, r0
    bl fn_80075F20
    addi r29, r29, 0x2
    addi r27, r27, 0x2
lbl_80079A10:
    addi r28, r28, 0x1
    addi r31, r31, 0xb4
    addi r23, r23, 0x1
lbl_80079A1C:
    cmpw r23, r25
    blt lbl_800799E0
    lha r3, 0x5e(r24)
    addi r0, r3, 0x1
    sth r0, 0x5e(r24)
    sth r14, 0x64(r24)
    lha r3, 0x5e(r24)
    lha r0, 0x6a(r24)
    cmpw r3, r0
    bge lbl_80079B48
    bl HSD_Rand
    clrlwi r0, r3, 30
    sth r0, 0x62(r24)
    lwz r0, 0x4(r24)
    rlwinm. r0, r0, 0, 3, 3
    bne lbl_80079A78
    lha r0, 0x5e(r24)
    addi r3, r24, 0x24
    slwi r4, r0, 4
    lwz r0, 0x4c4(r1)
    add r4, r0, r4
    bl fn_8007A7BC
    b lbl_80079B38
lbl_80079A78:
    lha r3, 0x5e(r24)
    lha r0, 0x6a(r24)
    subf r0, r3, r0
    cmpwi r0, 0x1
    bne lbl_80079A98
    lfs f0, lbl_80279110(r2)
    stfs f0, 0x30(r24)
    b lbl_80079B38
lbl_80079A98:
    lfs f1, lbl_80279110(r2)
    lfs f0, 0x30(r24)
    fcmpu cr0, f1, f0
    bne lbl_80079AD8
    bl HSD_Rand
    clrlwi r3, r3, 30
    lis r0, 0x4330
    addi r3, r3, 0xc
    stw r0, 0x4b8(r1)
    xoris r0, r3, 0x8000
    lfd f1, lbl_80279170(r2)
    stw r0, 0x4bc(r1)
    lfd f0, 0x4b8(r1)
    fsubs f0, f0, f1
    stfs f0, 0x30(r24)
    b lbl_80079B38
lbl_80079AD8:
    bl HSD_Rand
    lis r4, 0x6666
    lis r0, 0x4330
    addi r4, r4, 0x6667
    stw r0, 0x4b8(r1)
    mulhw r0, r4, r3
    lfd f2, lbl_80279170(r2)
    lfs f0, lbl_80279110(r2)
    srawi r0, r0, 1
    srwi r4, r0, 31
    add r0, r0, r4
    mulli r0, r0, 0x5
    subf r0, r0, r3
    xoris r0, r0, 0x8000
    stw r0, 0x4bc(r1)
    lfd f1, 0x4b8(r1)
    fsubs f1, f1, f2
    stfs f1, 0x30(r24)
    lfs f1, 0x30(r24)
    fcmpu cr0, f0, f1
    beq lbl_80079B38
    lfs f0, lbl_80279280(r2)
    fadds f0, f1, f0
    stfs f0, 0x30(r24)
lbl_80079B38:
    lfs f0, lbl_80279110(r2)
    lwz r3, 0x4c0(r1)
    stfs f0, 0x0(r3)
    b lbl_8007A5C8
lbl_80079B48:
    li r0, 0x0
    lfs f0, lbl_80279200(r2)
    sth r0, 0x6a(r24)
    lwz r3, 0x4c0(r1)
    stfs f0, 0x0(r3)
    lha r0, 0x68(r24)
    cmpwi r0, 0x0
    beq lbl_8007A5C8
    lis r3, 0xeff8
    lwz r4, 0x4(r24)
    subi r0, r3, 0x1
    and r0, r4, r0
    stw r0, 0x4(r24)
    b lbl_8007A5C8
lbl_80079B80:
    lha r25, 0x4ce(r1)
    mulli r26, r14, 0xd
    lha r27, 0x4cc(r1)
    mr r23, r20
    mr r14, r19
    mulli r29, r25, 0xb4
    li r28, 0x0
    b lbl_80079BE0
lbl_80079BA0:
    lha r0, 0x0(r23)
    cmpw r25, r0
    bne lbl_80079BD4
    lha r0, 0x0(r14)
    fmr f1, f27
    lwz r3, 0x3c(r15)
    add r0, r26, r0
    mulli r0, r0, 0x30
    add r3, r3, r29
    add r4, r18, r0
    bl fn_80075CCC
    addi r23, r23, 0x2
    addi r14, r14, 0x2
lbl_80079BD4:
    addi r25, r25, 0x1
    addi r29, r29, 0xb4
    addi r28, r28, 0x1
lbl_80079BE0:
    cmpw r28, r27
    blt lbl_80079BA0
    b lbl_8007A5C8
    lwz r18, 0x10(r24)
    cmplwi r18, 0x0
    beq lbl_8007A5C8
    addi r23, r24, 0x34
    lfs f0, lbl_80279110(r2)
    lfs f1, 0x34(r24)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_8007A5C8
    lfs f1, 0x38(r24)
    mr r3, r23
    lfs f2, 0x3c(r24)
    bl fn_80075EE8
    cmpwi r3, 0x0
    beq lbl_80079C78
    li r14, 0x0
    b lbl_80079C60
lbl_80079C30:
    lha r0, 0x68(r24)
    lha r3, 0x2(r21)
    mulli r0, r0, 0xd
    lwz r4, 0x3c(r15)
    add r3, r3, r14
    add r0, r14, r0
    mulli r3, r3, 0xb4
    mulli r0, r0, 0x30
    add r3, r4, r3
    add r4, r18, r0
    bl fn_80075F20
    addi r14, r14, 0x1
lbl_80079C60:
    lbz r0, 0x1(r21)
    cmpw r14, r0
    blt lbl_80079C30
    lfs f0, lbl_80279200(r2)
    stfs f0, 0x0(r23)
    b lbl_8007A5C8
lbl_80079C78:
    lfs f1, 0x38(r24)
    li r14, 0x0
    lfs f0, 0x0(r23)
    fsubs f27, f1, f0
    b lbl_80079CC0
lbl_80079C8C:
    lha r0, 0x68(r24)
    fmr f1, f27
    lha r3, 0x2(r21)
    mulli r0, r0, 0xd
    lwz r4, 0x3c(r15)
    add r3, r3, r14
    add r0, r14, r0
    mulli r3, r3, 0xb4
    mulli r0, r0, 0x30
    add r3, r4, r3
    add r4, r18, r0
    bl fn_80075CCC
    addi r14, r14, 0x1
lbl_80079CC0:
    lbz r0, 0x1(r21)
    cmpw r14, r0
    blt lbl_80079C8C
    b lbl_8007A5C8
    lwz r3, 0x50(r24)
    bl fn_80087B40
    addi r4, r22, 0x74
    addi r5, r1, 0x384
    bl PSMTXConcat
    addi r3, r1, 0x384
    bl fn_80088100
    addi r3, r1, 0x384
    addi r4, r1, 0x354
    bl fn_8007A6FC
    addi r3, r1, 0x50
    addi r4, r1, 0x384
    addi r5, r30, 0x10
    bl fn_80087F84
    addi r3, r1, 0x50
    lfs f1, 0xc(r21)
    mr r4, r3
    bl fn_8007A7F4
    lfs f1, 0x54(r1)
    addi r3, r1, 0x50
    lfs f0, 0x8(r21)
    mr r5, r3
    addi r4, r1, 0x354
    fadds f0, f1, f0
    stfs f0, 0x54(r1)
    bl fn_80087F84
    addi r3, r1, 0x50
    li r5, 0x78
    mr r4, r3
    bl fn_80087D6C
    lfs f1, 0x54(r1)
    lfs f0, lbl_80279114(r2)
    lfs f2, lbl_802791B4(r2)
    fsubs f0, f1, f0
    lfs f3, 0x4(r21)
    lfs f1, 0x8(r22)
    lfs f4, lbl_802791BC(r2)
    fmuls f0, f2, f0
    lfd f2, lbl_80279118(r2)
    fneg f0, f0
    fmsubs f0, f3, f0, f1
    fmuls f0, f4, f0
    fmadd f0, f2, f0, f1
    frsp f0, f0
    stfs f0, 0x8(r22)
    b lbl_8007A5C8
    lwz r3, 0x50(r24)
    bl fn_80087B40
    addi r4, r22, 0x74
    addi r5, r1, 0x324
    bl PSMTXConcat
    addi r3, r1, 0x324
    bl fn_80088100
    addi r3, r1, 0x324
    addi r4, r1, 0x2f4
    bl fn_8007A6FC
    addi r3, r1, 0x40
    addi r4, r1, 0x324
    addi r5, r30, 0x10
    bl fn_80087F84
    addi r3, r1, 0x40
    lfs f1, 0xc(r21)
    mr r4, r3
    bl fn_8007A7F4
    lfs f1, 0x44(r1)
    addi r3, r1, 0x40
    lfs f0, 0x8(r21)
    mr r5, r3
    addi r4, r1, 0x2f4
    fadds f0, f1, f0
    stfs f0, 0x44(r1)
    bl fn_80087F84
    addi r3, r1, 0x40
    li r5, 0x78
    mr r4, r3
    bl fn_80087D6C
    lfs f1, 0x44(r1)
    lfs f0, lbl_80279110(r2)
    fcmpo cr0, f1, f0
    bge lbl_80079E44
    lfs f0, lbl_802791B8(r2)
    lfs f2, 0x4(r21)
    fmuls f0, f0, f1
    lfs f1, 0x8(r22)
    lfs f3, lbl_802791BC(r2)
    lfd f4, lbl_80279118(r2)
    fneg f0, f0
    fmsubs f0, f2, f0, f1
    fmuls f0, f3, f0
    fmadd f0, f4, f0, f1
    frsp f0, f0
    stfs f0, 0x8(r22)
    b lbl_8007A5C8
lbl_80079E44:
    lfs f1, 0x8(r22)
    lfs f2, lbl_802791BC(r2)
    fneg f0, f1
    lfd f3, lbl_80279118(r2)
    fmuls f0, f2, f0
    fmadd f0, f3, f0, f1
    frsp f0, f0
    stfs f0, 0x8(r22)
    b lbl_8007A5C8
    lfs f3, lbl_80279198(r2)
    lha r0, 0x2(r21)
    fmuls f1, f3, f30
    lfs f0, 0x8(r21)
    mulli r3, r0, 0xb4
    lfs f2, 0x4(r21)
    fmuls f4, f3, f31
    lfs f3, 0xc(r21)
    addi r0, r3, 0x30
    fmuls f0, f1, f0
    lfsx f1, r16, r0
    lfd f5, lbl_80279160(r2)
    fmadds f0, f2, f1, f0
    fmadds f0, f4, f3, f0
    fmul f0, f5, f0
    frsp f0, f0
    stfs f0, 0x4(r22)
    b lbl_8007A5C8
    lfs f3, lbl_80279198(r2)
    lha r0, 0x2(r21)
    fmuls f1, f3, f30
    lfs f0, 0x8(r21)
    mulli r3, r0, 0xb4
    lfs f2, 0x4(r21)
    fmuls f4, f3, f31
    lfs f3, 0xc(r21)
    addi r0, r3, 0x30
    fmuls f0, f1, f0
    lfsx f1, r16, r0
    lfd f5, lbl_80279160(r2)
    fmadds f0, f2, f1, f0
    fmadds f0, f4, f3, f0
    fmul f0, f5, f0
    fneg f0, f0
    frsp f0, f0
    stfs f0, 0x8(r22)
    b lbl_8007A5C8
    lfs f3, lbl_80279198(r2)
    lha r0, 0x2(r21)
    fmuls f1, f3, f30
    lfs f0, 0x8(r21)
    mulli r3, r0, 0xb4
    lfs f2, 0x4(r21)
    fmuls f4, f3, f31
    lfs f3, 0xc(r21)
    addi r0, r3, 0x30
    fmuls f0, f1, f0
    lfsx f1, r16, r0
    lfd f5, lbl_80279160(r2)
    fmadds f0, f2, f1, f0
    fmadds f0, f4, f3, f0
    fmul f0, f5, f0
    fneg f0, f0
    frsp f0, f0
    stfs f0, 0xc(r22)
    b lbl_8007A5C8
    lfs f1, 0x278(r1)
    lfs f0, 0x4(r21)
    lfd f2, lbl_80279160(r2)
    fmuls f0, f1, f0
    fmul f0, f2, f0
    frsp f0, f0
    stfs f0, 0x4(r22)
    b lbl_8007A5C8
    lfs f1, 0x278(r1)
    lfs f0, 0x4(r21)
    lfd f2, lbl_80279160(r2)
    fmuls f0, f1, f0
    fmul f0, f2, f0
    fneg f0, f0
    frsp f0, f0
    stfs f0, 0x8(r22)
    b lbl_8007A5C8
    lfs f1, 0x278(r1)
    lfs f0, 0x4(r21)
    lfd f2, lbl_80279160(r2)
    fmuls f0, f1, f0
    fmul f0, f2, f0
    fneg f0, f0
    frsp f0, f0
    stfs f0, 0xc(r22)
    b lbl_8007A5C8
    lfs f1, 0x278(r1)
    lfs f0, 0x4(r21)
    lfd f2, lbl_80279160(r2)
    fmuls f1, f1, f0
    lfs f0, lbl_80279110(r2)
    fmul f1, f2, f1
    frsp f1, f1
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_80079FF4
    lfs f0, 0x8(r21)
    fmul f0, f2, f0
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_8007A00C
    frsp f1, f0
    b lbl_8007A00C
lbl_80079FF4:
    lfs f0, 0x8(r21)
    fmul f0, f2, f0
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_8007A00C
    frsp f1, f0
lbl_8007A00C:
    stfs f1, 0x4(r22)
    b lbl_8007A5C8
    lfs f1, 0x278(r1)
    lfs f0, 0x4(r21)
    lfd f2, lbl_80279160(r2)
    fmuls f1, f1, f0
    lfs f0, lbl_80279110(r2)
    fmul f1, f2, f1
    frsp f1, f1
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_8007A058
    lfs f0, 0x8(r21)
    fmul f0, f2, f0
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_8007A070
    frsp f1, f0
    b lbl_8007A070
lbl_8007A058:
    lfs f0, 0x8(r21)
    fmul f0, f2, f0
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_8007A070
    frsp f1, f0
lbl_8007A070:
    fneg f0, f1
    stfs f0, 0x8(r22)
    b lbl_8007A5C8
    lfs f1, 0x278(r1)
    lfs f0, 0x4(r21)
    lfd f2, lbl_80279160(r2)
    fmuls f1, f1, f0
    lfs f0, lbl_80279110(r2)
    fmul f1, f2, f1
    frsp f1, f1
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_8007A0C0
    lfs f0, 0x8(r21)
    fmul f0, f2, f0
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_8007A0D8
    frsp f1, f0
    b lbl_8007A0D8
lbl_8007A0C0:
    lfs f0, 0x8(r21)
    fmul f0, f2, f0
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_8007A0D8
    frsp f1, f0
lbl_8007A0D8:
    fneg f0, f1
    stfs f0, 0xc(r22)
    b lbl_8007A5C8
    lbz r0, 0x1(r21)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_8007A134
    lwz r0, 0x4(r24)
    rlwinm. r0, r0, 0, 10, 10
    bne lbl_8007A134
    addi r3, r1, 0x20
    addi r4, r22, 0x74
    addi r5, r30, 0x10
    bl fn_80087EEC
    addi r3, r1, 0x20
    mr r4, r3
    bl fn_80076330
    lfs f0, 0x20(r1)
    stfs f0, 0x3c(r24)
    lfs f0, 0x24(r1)
    stfs f0, 0x40(r24)
    lwz r0, 0x4(r24)
    oris r0, r0, 0x20
    stw r0, 0x4(r24)
lbl_8007A134:
    lbz r0, 0x1(r21)
    rlwinm r0, r0, 0, 28, 29
    cmpwi r0, 0x8
    beq lbl_8007A174
    bge lbl_8007A154
    cmpwi r0, 0x4
    beq lbl_8007A164
    b lbl_8007A15C
lbl_8007A154:
    cmpwi r0, 0xc
    beq lbl_8007A184
lbl_8007A15C:
    lfs f28, 0x278(r1)
    b lbl_8007A190
lbl_8007A164:
    lfs f1, lbl_802791B0(r2)
    lfs f0, 0x278(r1)
    fmuls f28, f1, f0
    b lbl_8007A190
lbl_8007A174:
    lfs f1, lbl_802791A0(r2)
    lfs f0, 0x278(r1)
    fmuls f28, f1, f0
    b lbl_8007A190
lbl_8007A184:
    lfs f1, lbl_802791A4(r2)
    lfs f0, 0x278(r1)
    fmuls f28, f1, f0
lbl_8007A190:
    addi r3, r1, 0x30
    addi r4, r22, 0x24
    bl fn_80076330
    lbz r0, 0x1(r21)
    rlwinm r0, r0, 0, 25, 27
    cmpwi r0, 0x10
    beq lbl_8007A244
    bge lbl_8007A1BC
    cmpwi r0, 0x0
    beq lbl_8007A1C8
    b lbl_8007A460
lbl_8007A1BC:
    cmpwi r0, 0x20
    beq lbl_8007A348
    b lbl_8007A460
lbl_8007A1C8:
    lfs f1, 0x27c(r1)
    lfs f0, lbl_80279110(r2)
    fcmpo cr0, f1, f0
    bge lbl_8007A204
    lfs f0, lbl_80279284(r2)
    fcmpo cr0, f1, f0
    bge lbl_8007A1F0
    lfs f0, lbl_8027918C(r2)
    fadds f2, f0, f1
    b lbl_8007A1F4
lbl_8007A1F0:
    fneg f2, f1
lbl_8007A1F4:
    lfs f0, 0x8(r21)
    fneg f0, f0
    stfs f0, 0x34(r1)
    b lbl_8007A228
lbl_8007A204:
    lfs f0, lbl_80279198(r2)
    fcmpo cr0, f1, f0
    ble lbl_8007A21C
    lfs f0, lbl_8027918C(r2)
    fsubs f2, f0, f1
    b lbl_8007A220
lbl_8007A21C:
    fmr f2, f1
lbl_8007A220:
    lfs f0, 0x8(r21)
    stfs f0, 0x34(r1)
lbl_8007A228:
    lfs f1, lbl_80279198(r2)
    lfs f0, 0x4(r21)
    fdivs f1, f2, f1
    fmuls f0, f28, f0
    fmuls f0, f1, f0
    stfs f0, 0x30(r1)
    b lbl_8007A460
lbl_8007A244:
    lha r0, 0x2(r21)
    mulli r3, r0, 0xb4
    addi r0, r3, 0x30
    lfsx f1, r16, r0
    bl fn_8007A6F4
    frsp f1, f1
    lfs f0, lbl_80279198(r2)
    fcmpo cr0, f1, f0
    ble lbl_8007A270
    lfs f0, lbl_8027918C(r2)
    fsubs f1, f0, f1
lbl_8007A270:
    lfs f0, lbl_80279198(r2)
    lfs f2, lbl_8027919C(r2)
    fdivs f0, f1, f0
    lfs f1, 0xc(r21)
    fsubs f29, f2, f0
    bl fn_8007A6F4
    frsp f1, f1
    lfs f0, lbl_8027918C(r2)
    fcmpo cr0, f1, f0
    ble lbl_8007A2A4
    lfs f0, lbl_80279288(r2)
    fadds f27, f0, f1
    b lbl_8007A2A8
lbl_8007A2A4:
    fmr f27, f1
lbl_8007A2A8:
    lfs f1, 0x27c(r1)
    bl fn_8007A6F4
    frsp f2, f1
    lfs f0, lbl_80279198(r2)
    fcmpo cr0, f2, f0
    ble lbl_8007A320
    lfs f1, 0xc(r21)
    lfs f0, lbl_80279110(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_8007A2EC
    lfs f0, lbl_8027918C(r2)
    fadds f27, f0, f27
    fcmpo cr0, f27, f0
    ble lbl_8007A2EC
    lfs f0, lbl_80279188(r2)
    fsubs f27, f27, f0
lbl_8007A2EC:
    lfs f0, lbl_8027918C(r2)
    stfs f27, 0x34(r1)
    fsubs f2, f0, f2
    lfs f1, lbl_80279198(r2)
    lfs f0, 0x8(r21)
    lfs f3, lbl_80279114(r2)
    fdivs f1, f2, f1
    fmuls f0, f28, f0
    fsubs f1, f3, f1
    fmuls f0, f29, f0
    fmuls f0, f1, f0
    stfs f0, 0x30(r1)
    b lbl_8007A460
lbl_8007A320:
    fdivs f1, f2, f0
    stfs f27, 0x34(r1)
    lfs f2, lbl_80279114(r2)
    lfs f0, 0x4(r21)
    fmuls f0, f28, f0
    fsubs f1, f2, f1
    fmuls f0, f29, f0
    fmuls f0, f1, f0
    stfs f0, 0x30(r1)
    b lbl_8007A460
lbl_8007A348:
    lha r0, 0x2(r21)
    mulli r3, r0, 0xb4
    addi r0, r3, 0x30
    lfsx f1, r16, r0
    bl fn_8007A6F4
    frsp f1, f1
    lfs f0, lbl_80279198(r2)
    fcmpo cr0, f1, f0
    ble lbl_8007A374
    lfs f0, lbl_8027918C(r2)
    fsubs f1, f0, f1
lbl_8007A374:
    lfs f0, lbl_80279198(r2)
    lfs f2, lbl_8027919C(r2)
    fdivs f0, f1, f0
    lfs f1, 0xc(r21)
    fsubs f29, f2, f0
    bl fn_8007A6F4
    frsp f27, f1
    lfs f0, lbl_8027918C(r2)
    fcmpo cr0, f27, f0
    ble lbl_8007A3A4
    lfs f0, lbl_80279288(r2)
    fadds f27, f0, f27
lbl_8007A3A4:
    lfs f1, 0x27c(r1)
    bl fn_8007A6F4
    frsp f3, f1
    lfs f2, lbl_80279198(r2)
    fcmpo cr0, f3, f2
    ble lbl_8007A43C
    lfs f1, 0x8(r21)
    lfs f0, lbl_80279110(r2)
    fcmpo cr0, f1, f0
    bge lbl_8007A3E8
    fsubs f27, f27, f2
    lfs f0, lbl_80279184(r2)
    fcmpo cr0, f27, f0
    bge lbl_8007A400
    lfs f0, lbl_80279188(r2)
    fadds f27, f27, f0
    b lbl_8007A400
lbl_8007A3E8:
    fadds f27, f2, f27
    lfs f0, lbl_8027918C(r2)
    fcmpo cr0, f27, f0
    ble lbl_8007A400
    lfs f0, lbl_80279188(r2)
    fsubs f27, f27, f0
lbl_8007A400:
    lfs f0, lbl_8027918C(r2)
    stfs f27, 0x34(r1)
    fsubs f2, f0, f3
    lfs f0, lbl_80279198(r2)
    lfs f3, lbl_80279114(r2)
    lfs f1, 0x8(r21)
    fdivs f0, f2, f0
    fsubs f27, f3, f0
    bl fn_8007A6F4
    fmul f0, f28, f1
    fmul f0, f29, f0
    fmul f0, f27, f0
    frsp f0, f0
    stfs f0, 0x30(r1)
    b lbl_8007A460
lbl_8007A43C:
    fdivs f1, f3, f2
    stfs f27, 0x34(r1)
    lfs f2, lbl_80279114(r2)
    lfs f0, 0x4(r21)
    fmuls f0, f28, f0
    fsubs f1, f2, f1
    fmuls f0, f29, f0
    fmuls f0, f1, f0
    stfs f0, 0x30(r1)
lbl_8007A460:
    lbz r0, 0x1(r21)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_8007A4E0
    addi r3, r1, 0x30
    mr r4, r3
    bl fn_800761C4
    addi r3, r1, 0x30
    addi r4, r1, 0x2c4
    bl fn_80075F90
    lfs f3, lbl_80279110(r2)
    addi r3, r1, 0x20
    lfs f1, 0x3c(r24)
    fmr f4, f3
    lfs f2, 0x40(r24)
    bl dVector4Set
    addi r3, r1, 0x20
    mr r4, r3
    bl fn_800761C4
    addi r3, r1, 0x20
    addi r4, r1, 0x294
    bl fn_80075F90
    addi r3, r22, 0x74
    addi r4, r1, 0x30
    bl maybeLoadBonePosition
    addi r3, r1, 0x294
    addi r4, r1, 0x2c4
    addi r5, r22, 0x74
    bl PSMTXConcat
    addi r3, r1, 0x30
    addi r4, r22, 0x74
    bl fn_800880E4
    b lbl_8007A5C8
lbl_8007A4E0:
    addi r3, r22, 0x24
    addi r4, r1, 0x30
    bl fn_800761C4
    b lbl_8007A5C8
    lfd f1, lbl_80279160(r2)
    lfs f0, 0x268(r1)
    fmul f0, f1, f0
    fneg f0, f0
    frsp f0, f0
    stfs f0, 0x4(r22)
    lfs f0, 0x26c(r1)
    fmul f0, f1, f0
    fneg f0, f0
    frsp f0, f0
    stfs f0, 0x8(r22)
    b lbl_8007A5C8
    lfd f1, lbl_80279160(r2)
    lfs f0, 0x26c(r1)
    fmul f0, f1, f0
    fneg f0, f0
    frsp f0, f0
    stfs f0, 0x8(r22)
    lfs f0, 0x270(r1)
    fmul f0, f1, f0
    fneg f0, f0
    frsp f0, f0
    stfs f0, 0xc(r22)
    b lbl_8007A5C8
    lfd f1, lbl_80279160(r2)
    lfs f0, 0x268(r1)
    fmul f0, f1, f0
    fneg f0, f0
    frsp f0, f0
    stfs f0, 0x4(r22)
    lfs f0, 0x270(r1)
    fmul f0, f1, f0
    fneg f0, f0
    frsp f0, f0
    stfs f0, 0xc(r22)
    b lbl_8007A5C8
    lfd f1, lbl_80279160(r2)
    lfs f0, 0x268(r1)
    fmul f0, f1, f0
    fneg f0, f0
    frsp f0, f0
    stfs f0, 0x4(r22)
    lfs f0, 0x26c(r1)
    fmul f0, f1, f0
    fneg f0, f0
    frsp f0, f0
    stfs f0, 0x8(r22)
    lfs f0, 0x270(r1)
    fmul f0, f1, f0
    fneg f0, f0
    frsp f0, f0
    stfs f0, 0xc(r22)
    b lbl_8007A5C8
    b lbl_8007A5D0
lbl_8007A5C8:
    addi r21, r21, 0x10
    b lbl_80077114
lbl_8007A5D0:
    psq_l f31, 0x588(r1), 0, 0
    lfd f31, 0x580(r1)
    psq_l f30, 0x578(r1), 0, 0
    lfd f30, 0x570(r1)
    psq_l f29, 0x568(r1), 0, 0
    lfd f29, 0x560(r1)
    psq_l f28, 0x558(r1), 0, 0
    lfd f28, 0x550(r1)
    psq_l f27, 0x548(r1), 0, 0
    lfd f27, 0x540(r1)
    lmw r14, 0x4f8(r1)
    lwz r0, 0x594(r1)
    mtlr r0
    addi r1, r1, 0x590
    blr
}

#else
#include <math.h>
#include "guest/ppcfp.h"
/* RKO (22/10/26 11:12) — T5.73: la libm de MSL (port/src/os/msl_math.c), no la del host */
f64 msl_atan2(f64 y, f64 x);
extern const gf32 lbl_80279110;  /* 0.0f */
extern const gf32 lbl_80279114;  /* 1.0f */
extern const gf32 lbl_80279188;  /* 360.0f */
extern const gf32 lbl_8027918C;  /* 180.0f */
extern const gf32 lbl_802791E8;  /* 65536/360 (grados → ángulo de 16 bits) */
extern const gf64 lbl_802791D8;  /* 0.5 */
extern const gf64 lbl_802791E0;  /* 3.0 */
extern GPTR(f32) lbl_8027703C;    /* tabla de senos (0x4000 entradas) */
extern u8 lbl_80228F28[];
void fn_80067D14(u8* node, void* list);
void fn_80088348(f32* q);
void fn_80088364(f32* v);
void fn_8008837C(f32* v);
void HSD_JObjSetupMatrixSub(HSD_JObj* jobj);
u32 HSD_RObjGetFlags(void* robj);
void HSD_RObjSetFlags(void* robj, u32 f);
void HSD_RObjClearFlags(void* robj, u32 f);
void HSD_RObjRemoveAll(void* robj);
void PSMTXConcat(f32* a, f32* b, f32* ab);

/* estado de 0xA4 B por hueco (acceso por desplazamiento; memoria de consola) */
#define DYN(m, i)   (DP(u8, (m)->unk104) + (i) * 0xA4)
#define DU32(e, o)  (((gu32*)((e) + (o)))->v)
#define DS16(e, o)  (((gs16*)((e) + (o)))->v)
#define DF32(e, o)  (((gf32*)((e) + (o)))->v)
#define F(p, i)     (((gf32*)(p))[i].v)
#define SIN16(i)    (((gf32*)GVP(f32, lbl_8027703C))[(i) & 0x3FFF].v)
/* RKO (04/11/26 18:07) — T5.80 (P3): grados → índice de la tabla de senos como el asm de fn_80075F90 (fmuls con frA = 0x10000/360,
 * fctiwz —2^31 o más da 0x7FFFFFFF—, +2 en u32 y srawi 2); antes, producto de C plano y (s32) de x86 */
#define DEG2IDX(d)  ((s32)((u32)PPC_FCTIWZ(PPC_FMULS(lbl_802791E8.v, (d))) + 2u) >> 2)

/* RKO (30/09/26 23:25) — T5.45: C del port de fn_80070624 … fn_80070EA0 (trozo añadido por delante), desde el asm.
 * Bit 0x04000000 del rendermode de los MObj de un hueco o de todo el árbol (sin los JObj de partículas/spline: 0x4020),
 * sombras del modelo (dos HSD_Shadow en +0x114/+0x118, con su alfa en +0x11C/+0x120; la LObj de la que salen, en la
 * sombra +0x24; su CObj, en +0x4) y la n-ésima LObj activa de los GObj de luces (clasificador 0x6000). Los desplazamientos
 * que vienen del script (hueco, índice de sombra) se suman en u32, como el asm. */
#include "game/gobj.h"

#define MU32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define MU16(p, o) (((gu16*)((u8*)(p) + (o)))->v)
#define MS32(p, o) (((gs32*)((u8*)(p) + (o)))->v)
/* hueco i de los huecos del modelo (mulli + add en 32 bits) */
#define MSLOT(m, i) DP(u8, MU32(m, 0x3C) + (u32)(i) * 0xB4u)
#define MOBJ_BIT 0x04000000u

extern char lbl_80201440[];      /* "shadow.h" */
extern char lbl_8020144C[];      /* fichero del segundo aserto */
extern char lbl_802790C0[];      /* "shadow" */
extern char lbl_802790F8[];      /* "0" */
extern const gf32 lbl_802790FC;  /* 0.1 (near) */
extern const gf32 lbl_80279100;  /* 1000 (far) */
void __assert(char* file, int line, char* cond);
void HSD_JObjWalkTree(HSD_JObj* jobj, void* cb, void* arg);
void* HSD_ShadowAlloc(void);
void HSD_ShadowSetActive(void* shadow, s32 active);
void HSD_ShadowAddObject(void* shadow, void* jobj);
void HSD_ShadowSetSize(void* shadow, s32 w, s32 h);
void HSD_CObjSetProjectionType(void* cobj, s32 t);
void HSD_CObjSetNear(void* cobj, f32 x);
void HSD_CObjSetFar(void* cobj, f32 x);
void fn_800644CC(void* m, s32 slot, s32 mode);
void fn_800643A0(void* m, s32 slot, s32 mode);
void fn_8007082C(void* shadow, HSD_JObj* jobj, s32 alpha);
void fn_800707A4(HSD_JObj* jobj, void* arg, u32 type);
void fn_800707E8(HSD_JObj* jobj, void* arg, u32 type);
void* fn_80070C14(void* lobj);

/* quitar (clear) o poner el bit en los MObj de una lista de DObj */
static void dobj_list_mobj_bit(u32 d, int set) {
    HSD_DObj* dobj;

    for (dobj = DP(HSD_DObj, d); dobj != NULL; dobj = DP(HSD_DObj, dobj->next)) {
        u8* mo = DP(u8, dobj->mobj);

        if (mo != NULL) {
            if (set) {
                MU32(mo, 0x4) |= MOBJ_BIT;
            } else {
                MU32(mo, 0x4) &= ~MOBJ_BIT;
            }
        }
    }
}

void fn_80070624(void* m, s32 slot) {
    if (m == NULL) return;
    dobj_list_mobj_bit(MU32(MSLOT(m, slot), 0xB0), 0);
}

void fn_80070668(void* m, s32 slot) {
    if (m == NULL) return;
    dobj_list_mobj_bit(MU32(MSLOT(m, slot), 0xB0), 1);
}

void fn_800706AC(void* m, s32 slot) {
    if (m == NULL) return;
    HSD_JObjWalkTree(DP(HSD_JObj, MU32(MSLOT(m, slot), 0xA8)), GFNP(fn_800707A4), NULL);
}

void fn_800706F0(void* m, s32 slot) {
    if (m == NULL) return;
    HSD_JObjWalkTree(DP(HSD_JObj, MU32(MSLOT(m, slot), 0xA8)), GFNP(fn_800707E8), NULL);
}

void fn_80070734(void* m) {
    if (m == NULL) return;
    HSD_JObjWalkTree(DP(HSD_JObj, MU32(m, 0x34)), GFNP(fn_800707A4), NULL);
}

void fn_8007076C(void* m) {
    if (m == NULL) return;
    HSD_JObjWalkTree(DP(HSD_JObj, MU32(m, 0x34)), GFNP(fn_800707E8), NULL);
}

/* callbacks de HSD_JObjWalkTree: los DObj de los JObj normales (ni partículas ni spline) */
void fn_800707A4(HSD_JObj* jobj, void* arg, u32 type) {
    (void)arg;
    (void)type;
    if (jobj->flags & 0x4020) return;
    dobj_list_mobj_bit(jobj->u, 0);
}

void fn_800707E8(HSD_JObj* jobj, void* arg, u32 type) {
    (void)arg;
    (void)type;
    if (jobj->flags & 0x4020) return;
    dobj_list_mobj_bit(jobj->u, 1);
}

/* sombra de la luz lobj: proyección según el tipo (1 infinita → ortográfica 3, 2/3 → perspectiva 2), 256×256,
 * near 0.1 y far 1000 */
void* fn_80070C14(void* lobj) {
    u8* s = (u8*)HSD_ShadowAlloc();

    if (s == NULL) __assert(lbl_80201440, 0x76, lbl_802790C0);
    MU32(s, 0x24) = GADDR(lobj);
    switch (MU16(lobj, 0x8) & 3) {
    case 1:
        HSD_CObjSetProjectionType(DP(void, MU32(s, 0x4)), 3);
        break;
    case 2:
    case 3:
        HSD_CObjSetProjectionType(DP(void, MU32(s, 0x4)), 2);
        break;
    default:
        __assert(lbl_8020144C, 0x12D, lbl_802790F8);
        break;
    }
    HSD_ShadowSetSize(s, 0x100, 0x100);
    HSD_CObjSetNear(DP(void, MU32(s, 0x4)), lbl_802790FC.v);
    HSD_CObjSetFar(DP(void, MU32(s, 0x4)), lbl_80279100.v);
    return s;
}

/* RKO (30/09/26 23:31) — T5.45: dibujo de la sombra (fn_8007082C) y su volumen de proyección (fn_80070A18), desde el asm */
#define MU8(p, o) (((gu8*)((u8*)(p) + (o)))->v)
extern const gf32 lbl_802790C8;  /* 100 (distancia de la luz) */
extern const gf32 lbl_802790CC;  /* 15 */
extern const gf32 lbl_802790D0;  /* -12 */
extern const gf32 lbl_802790D4;  /* -10 */
extern const gf32 lbl_802790D8;  /* 10 */
extern const gf32 lbl_802790DC;  /* 0.114 */
extern const gf32 lbl_802790E0;  /* 0.299 */
extern const gf32 lbl_802790E4;  /* 0.587 */
extern const gf32 lbl_802790F0;  /* 0.01 */
extern const gf32 lbl_802790F4;  /* 0.0 */
void HSD_MtxGetTranslate(void* mtx, void* v);
void HSD_CObjSetInterest(void* cobj, void* v);
void HSD_CObjGetEyePosition(void* cobj, void* v);
s32 HSD_CObjGetUpVector(void* cobj, void* v);
void HSD_ShadowCopyLightPos(void* shadow, void* lobj, f32 dist);
void HSD_ViewingRectInit(void* rect, void* eye, void* interest, void* up, s32 ortho);
void HSD_StartRender(u32 pass);
void HSD_EndRender(void);
void HSD_ShadowInit(void* shadow);
void HSD_ShadowStartRender(void* shadow);
void HSD_ShadowEndRender(void* shadow);
f32 HSD_CObjGetEyeDistance(void* cobj);
u8 HSD_CObjGetProjectionType(void* cobj);
void HSD_CObjSetAspect(void* cobj, f32 v);
void HSD_CObjSetFov(void* cobj, f32 v);
void HSD_CObjSetOrtho(void* cobj, f32 t, f32 b, f32 l, f32 r);
void HSD_CObjSetFrustum(void* cobj, f32 t, f32 b, f32 l, f32 r);
f32 HSD_CObjGetNear(void* cobj);
void fn_80070A18(void* shadow, f32 top, f32 bottom, f32 left, f32 right);

/* renderizar la sombra: cámara de la luz mirando a la traslación del JObj (o al primero de la sombra), volumen fijo
 * (15, -12, -10, 10) y alfa (si es negativo, 255 menos la luminancia del color de la luz, con tope) */
/* RKO (10/10/26 13:54) — T5.59: up y rect a 0 al entrar. En el asm, up (r1+0x8) solo lo escribe HSD_CObjGetUpVector,
 * que sale sin escribir si la cámara no tiene mirada (roll2upvec → cobj_look_dir: ojo = interés, o sin WObj), y el
 * rectángulo (r1+0x2C) entra sin iniciar (HSD_ViewingRectInit conserva sus flags salvo 0x40/0x80): en la consola, restos
 * de la pila. Ninguno de los dos se lee después (el rectángulo se tira), pero en el port esos restos eran punteros del
 * host en la pila de consola (0x81840dec, aviso de T5.58), y de ellos dependía cuántas veces se llama a
 * HSD_VecGetOrthogonal (de 1 a 4 entre dos builds en T5.58). Con 0 es determinista y lo observable no cambia. */
void fn_8007082C(void* shadow, HSD_JObj* jobj, s32 alpha) {
    gf32 up[3], eye[3], interest[3];
    gu32 rect[0x15];
    u8* lobj;

    memset(up, 0, sizeof(up));
    memset(rect, 0, sizeof(rect));
    if (shadow == NULL) __assert(lbl_80201440, 0x81, lbl_802790C0);
    lobj = DP(u8, MU32(shadow, 0x24));
    if (MU16(lobj, 0x8) & 0x20) return;
    if (jobj == NULL) jobj = DP(HSD_JObj, MU32(DP(u8, MU32(shadow, 0x0)), 0x4));
    HSD_MtxGetTranslate((u8*)jobj + 0x44, (void*)interest);
    HSD_CObjSetInterest(DP(void, MU32(shadow, 0x4)), (void*)interest);
    HSD_CObjGetEyePosition(DP(void, MU32(shadow, 0x4)), (void*)eye);
    HSD_ShadowCopyLightPos(shadow, lobj, lbl_802790C8.v);
    HSD_CObjGetUpVector(DP(void, MU32(shadow, 0x4)), (void*)up);
    HSD_ViewingRectInit((void*)rect, (void*)eye, (void*)interest, (void*)up, (MU16(lobj, 0x8) & 3) != 1);
    fn_80070A18(shadow, lbl_802790CC.v, lbl_802790D0.v, lbl_802790D4.v, lbl_802790D8.v);
    if (alpha < 0) {
        f32 y;
        s32 v;

        y = PPC_FMULS(lbl_802790E4.v, (f32)MU8(lobj, 0x11));
        y = PPC_FMADDS(lbl_802790E0.v, (f32)MU8(lobj, 0x10), y);
        y = PPC_FMADDS(lbl_802790DC.v, (f32)MU8(lobj, 0x12), y);
        v = PPC_FCTIWZ(y);
        if (v > 0xFF) v = 0xFF;
        if (shadow == NULL) __assert(lbl_80201440, 0x67, lbl_802790C0);
        MU8(shadow, 0x20) = (u8)(0xFF - v);
    } else {
        if (shadow == NULL) __assert(lbl_80201440, 0x67, lbl_802790C0);
        MU8(shadow, 0x20) = (u8)alpha;
    }
    HSD_StartRender(3);
    HSD_ShadowInit(shadow);
    HSD_ShadowStartRender(shadow);
    HSD_ShadowEndRender(shadow);
    HSD_EndRender();
}

/* volumen de la cámara de la sombra según su proyección (1 perspectiva: aspecto y fov desde la distancia al ojo;
 * 2 frustum escalado por near/distancia; 3 ortográfica tal cual) */
void fn_80070A18(void* shadow, f32 top, f32 bottom, f32 left, f32 right) {
    char* file = lbl_80201440;
    void* cobj;
    f32 dist;

    if (shadow == NULL) __assert(file + 0xC, 0x13E, lbl_802790C0);
    cobj = DP(void, MU32(shadow, 0x4));
    dist = HSD_CObjGetEyeDistance(cobj);
    if (!(dist > lbl_802790F4.v)) dist = lbl_802790F0.v;
    if (!(dist > lbl_802790F4.v)) __assert(file + 0xC, 0x14F, file + 0x18);
    switch (HSD_CObjGetProjectionType(cobj)) {
    case 1: {
        f32 fa = fabsf(top), fb = fabsf(bottom), fc = fabsf(left), fd = fabsf(right);
        f32 w = (fa <= fb) ? fb : fa;   /* ble: con NaN, el primero */
        f32 h = (fc <= fd) ? fd : fc;

        HSD_CObjSetAspect(cobj, h / w);
        HSD_CObjSetFov(cobj, (f32)msl_atan2(h, dist));
        break;
    }
    case 2: {
        f32 k = HSD_CObjGetNear(cobj) / dist;

        if (!(k > lbl_802790F4.v)) __assert(file + 0xC, 0x16C, file + 0x28);
        HSD_CObjSetFrustum(cobj, k * top, k * bottom, k * left, k * right);
        break;
    }
    case 3:
        HSD_CObjSetOrtho(cobj, top, bottom, left, right);
        break;
    default:
        __assert(file + 0xC, 0x174, lbl_802790F8);
        break;
    }
}

/* activar o desactivar las dos sombras del modelo */
void fn_80070CE8(void* m, s32 x) {
    s32 i;

    if (m == NULL) return;
    for (i = 0; i < 2; i++) {
        u32 s = MU32(m, 0x114 + 4 * i);

        if (s != 0) HSD_ShadowSetActive(DP(void, s), x);
    }
}

/* n-ésima LObj activa (tipo != ambiental) de las listas de los GObj de luces, recorriendo todos los p_link; b no se lee */
void* fn_80070D54(s32 n, s32 b) {
    u32 max = lbl_80277A80.p_link_max;
    s32 k = -1;
    u32 i;

    (void)b;
    for (i = 0; i <= max; i++) {
        HSD_GObj* g;

        for (g = DP(HSD_GObj, GARR(lbl_80277AA4, i & 0xFF)); g != NULL; g = DP(HSD_GObj, g->next)) {
            u8* l;

            if (g->classifier != 0x6000) continue;
            for (l = DP(u8, g->hsd_obj); l != NULL;) {
                u8* next = DP(u8, MU32(l, 0xC));

                if (MU16(l, 0x8) & 3) {
                    k++;
                    if (k == n) return l;
                }
                l = next;
            }
        }
    }
    return NULL;
}

/* dibujar las sombras del modelo desde el JObj de su hueco 3 (con 0x800 en los flags, antes se muestra el primer DObj del
 * hueco m+0x110 y se ocultan los demás); x no lo lee fn_8007082C */
void fn_80070DF8(void* m, s32 x) {
    s32 i;

    (void)x;
    if (m == NULL) return;
    if (MU32(m, 0x0) & 0x800) {
        fn_800644CC(m, MS32(m, 0x110), 1);
        fn_800643A0(m, MS32(m, 0x110), 0);
    }
    for (i = 0; i < 2; i++) {
        u32 s = MU32(m, 0x114 + 4 * i);

        if (s != 0) {
            fn_8007082C(DP(void, s), DP(HSD_JObj, MU32(DP(u8, MU32(m, 0x3C)), 0x2C4)), MS32(m, 0x11C + 4 * i));
        }
    }
}

/* crear la sombra slot del modelo desde la LObj b y engancharle el árbol del modelo; d no se lee */
void fn_80070EA0(void* m, s32 b, s32 slot, s32 d) {
    gu32* sp;
    u32 s;

    (void)d;
    if (m == NULL) return;
    s = GADDR(fn_80070C14(DP(void, (u32)b)));
    sp = DP(gu32, GADDR(m) + ((u32)slot << 2) + 0x114u);
    sp->v = s;
    HSD_ShadowAddObject(DP(void, sp->v), DP(void, MU32(m, 0x34)));
    HSD_ShadowSetActive(DP(void, sp->v), 1);
}

void fn_80072388(GameModel* m) {
    if (m == NULL) {
        return;
    }
    if (m->unk104 == 0) {
        if (m->nslots != 0) {
            m->unk104 = GADDR(F_LoadMalloc(lbl_80222BA8, m->nslots * 0xA4));
            fn_800769B8(DP(u8, m->unk104), m->nslots, 0);
        } else {
            m->unk104 = 0;
        }
    }
    m->unk10C = 0;
    m->unk108 = 0;
}

void fn_800722F0(GameModel* m) {
    if (m == NULL || m->unk104 == 0) {
        return;
    }
    if (m->unk108 != 0) {
        fn_80067D14(DP(u8, m->unk108), lbl_80228F28 + 0xA8);
        m->unk108 = 0;
    }
    if (m->unk10C != 0) {
        fn_80067D14(DP(u8, m->unk10C), lbl_80228F28 + 0xA8);
        m->unk10C = 0;
    }
    SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, m->unk104));
    m->unk104 = 0;
}

void fn_800769B8(u8* e, int n, int x) {
    int i;

    (void)x;
    for (i = 0; i < n; i++, e += 0xA4) {
        DU32(e, 0x0) = 0;
        DU32(e, 0x4) = 0;
        DU32(e, 0x8) = 0;
        DU32(e, 0xC) = 0;
        DU32(e, 0x10) = 0;
        fn_80088348((f32*)(e + 0x14));
        fn_80088364((f32*)(e + 0x24));
        fn_80088364((f32*)(e + 0x34));
        fn_8008837C((f32*)(e + 0x44));
        fn_8008837C((f32*)(e + 0x84));
        DU32(e, 0x50) = 0;
        DF32(e, 0x54) = lbl_80279110.v;
        DS16(e, 0x5A) = 0;
        DS16(e, 0x58) = 0;
        DS16(e, 0x5C) = 0;
        DS16(e, 0x5E) = 0;
        DS16(e, 0x60) = 0;
        DS16(e, 0x62) = -1;
        DS16(e, 0x64) = -1;
        DS16(e, 0x66) = -1;
        DS16(e, 0x68) = -1;
        DS16(e, 0x6A) = -1;
        DF32(e, 0x6C) = lbl_80279110.v;
        DF32(e, 0x70) = lbl_80279110.v;
        DF32(e, 0x74) = lbl_80279110.v;
        DF32(e, 0x78) = lbl_80279110.v;
        DU32(e, 0x7C) = 0;
    }
}

/* matriz del JObj al día y su padre como referencia del hueco */
u32 fn_800765A0(HSD_JObj* jobj, u8* e) {
    if (jobj != NULL) {
        HSD_JObj* parent;

        if (!(jobj->flags & 0x800000) && (jobj->flags & 0x40)) {
            HSD_JObjSetupMatrixSub(jobj);
        }
        parent = DP(HSD_JObj, jobj->parent);
        if (parent != NULL) {
            DU32(e, 0x50) = GADDR(parent);
            return GADDR(parent);
        }
    }
    DU32(e, 0x50) = 0;
    return 0;
}

void fn_80076664(GameModel* m) {
    int i;

    if (m->unk104 == 0) {
        return;
    }
    for (i = 0; i < m->nslots; i++) {
        fn_800765A0(DP(HSD_JObj, DP(ModelSlot, m->slots)[i].jobj), DYN(m, i));
    }
    m->unk10C = 0;
    m->unk108 = 0;
}

void or_with_1(gu32* p) {
    p->v |= 1;
}

void fn_80076B90(GameModel* m, int idx, u32 addr, u32 flags) {
    u8* e;

    if (m->unk104 == 0) {
        return;
    }
    e = DYN(m, idx);
    DU32(e, 0x4) |= 9;
    DU32(e, 0x8) = addr;
    if (flags & 1) {
        or_with_1((gu32*)&DP(ModelSlot, m->slots)[idx]);
    }
    if (flags & 2) {
        DU32(e, 0x4) |= 0x02000000;
    }
    if (flags & 4) {
        DU32(e, 0x4) |= 0x4000;
    }
    if (flags & 8) {
        DU32(e, 0x4) |= 0x8000;
    }
    if (flags & 0x10) {
        DU32(e, 0x4) |= 0x20;
    }
}

/* RKO (04/11/26 18:30) — T5.80 (P3): sin el bit 0x100 el asm sube al PADRE del JObj del hueco (lwz r30, 0xC(r30):
 * HSD_JObj.parent), no al hijo (+0x10) como leía el C desde T5.27: lo cazó el barrido de modeldyn.c con --hard-floats
 * (3 DISTINTOS de 350 en el retorno; build/t580/p3/barrido). El __assert del asm tras el NULL es inalcanzable (bne siempre). */
s32 fn_80076C4C(GameModel* m, int idx, u32 flags) {
    HSD_JObj* jobj;
    void* robj;

    if (idx >= m->nslots) {
        return 0;
    }
    jobj = DP(HSD_JObj, DP(ModelSlot, m->slots)[idx].jobj);
    if (!(flags & 0x100)) {
        jobj = jobj != NULL ? DP(HSD_JObj, jobj->parent) : NULL;
    }
    if (jobj == NULL || (robj = DP(void, jobj->robj)) == NULL) {
        return 0;
    }
    HSD_RObjGetFlags(robj);
    if (((gu32*)robj)[1].v & 0x70000000) {
        return 0;
    }
    if (flags & 0x10) {
        if (flags & 1) {
            HSD_RObjSetFlags(robj, 0x80000000);
        } else {
            HSD_RObjClearFlags(robj, 0x80000000);
        }
    } else {
        HSD_RObjRemoveAll(robj);
        jobj->robj = 0;
    }
    return 1;
}

/* (ángulo X, ángulo Y en grados) → eje unitario; el 4.º valor pasa tal cual
 * RKO (30/10/26 13:57) — T5.79 (R): con PPC_FMULS y PPC_FCTIWZ como el asm (fmuls con frA = 0x10000/360 y frC = el ángulo; fctiwz,
 * que con 2^31 o más da 0x7FFFFFFF y no el 0x80000000 del (s32) de x86; el +2 en u32, sin desbordamiento con signo; srawi)
 * y los dos productos por sen a (fmuls frA = sen a); el 4.º valor, la palabra (lfs/stfs). DEG2IDX sigue en fn_80075F90. */
void fn_800761C4(f32* out, f32* in) {
    s32 a = (s32)((u32)PPC_FCTIWZ(PPC_FMULS(lbl_802791E8.v, F(in, 0))) + 2u) >> 2;
    s32 b = (s32)((u32)PPC_FCTIWZ(PPC_FMULS(lbl_802791E8.v, F(in, 1))) + 2u) >> 2;
    f32 sa = SIN16(a);

    F(out, 0) = SIN16(a + 0x1000);
    F(out, 1) = PPC_FMULS(sa, SIN16(b + 0x1000));
    F(out, 2) = PPC_FMULS(sa, SIN16(b));
    ((gu32*)(void*)out)[3].v = ((const gu32*)(const void*)in)[3].v;
}

/* sqrtf en línea de MSL: frsqrte y 3 pasos de Newton en doble (fmul, fmul, fnmsub FUSIONADO —el NaN no cambia de signo—, fmul)
 * y el producto final redondeado a simple (frsp + stfs/lfs); x ≤ 0 o NaN, tal cual.
 * RKO (04/11/26 18:07) — T5.80 (P3): antes, el fnmsub como x·e² − 3 con dos redondeos */
static f32 dyn_sqrt(f32 x) {
    if (x > lbl_80279110.v) {
        f64 half = lbl_802791D8.v, three = lbl_802791E0.v;
        f64 e = PPC_FRSQRTE(x);
        f64 t;
        int k;

        for (k = 0; k < 3; k++) {
            t = e * e;
            e = half * e;
            t = PPC_FMSUB(x, t, three);
            t = isnan(t) ? t : -t;
            e = e * t;
        }
        return PPC_FRSP((f64)x * e);
    }
    return x;
}

/* eje (x, y, z) + giro (grados) → matriz 3×4: base que lleva X al eje y giro alrededor de X
 * RKO (04/11/26 18:07) — T5.80 (P3): con las operaciones de Gekko en el orden del asm (ppcfp.h; frA/frC/frB como en el asm):
 * la suma de cuadrados es z² + (x² + y²); m[5] y m[10] salen de un fmadds (un solo redondeo: el C de T5.26 redondeaba dos
 * veces y daba 1 ulp de diferencia en m[10], 3 DISTINTOS de 425 con --hard-floats en T5.79); fdivs/fsubs/fmuls con el NaN
 * de frA; la raíz, con el fnmsub fusionado (dyn_sqrt). Lecturas y escrituras de memoria en el orden del asm. La matriz de giro
 * de la pila deja sin escribir su columna de traslación en el asm (basura que PSMTXConcat solo lleva a m[3], m[7] y m[11],
 * que se ponen a 0 al final): aquí, 0. */
void fn_80075F90(f32* q, f32* m) {
    f32 x = F(q, 0), y = F(q, 1), z = F(q, 2);
    f32 inv = PPC_FDIVS(lbl_80279114.v,
                        dyn_sqrt(PPC_FADDS(PPC_FMULS(z, z), PPC_FADDS(PPC_FMULS(x, x), PPC_FMULS(y, y)))));
    f32 yy;
    f32 zz;
    f32 s;

    F(m, 0) = PPC_FMULS(F(q, 0), inv);
    F(m, 4) = PPC_FMULS(F(q, 1), inv);
    F(m, 8) = PPC_FMULS(F(q, 2), inv);
    yy = PPC_FMULS(F(m, 4), F(m, 4));
    zz = PPC_FMULS(F(m, 8), F(m, 8));
    s = PPC_FADDS(yy, zz);
    if (lbl_80279110.v != s) {
        f32 k;

        F(m, 1) = -F(m, 4);
        k = PPC_FDIVS(PPC_FSUBS(lbl_80279114.v, F(m, 0)), s);
        F(m, 5) = PPC_FMADDS(zz, k, F(m, 0));
        F(m, 9) = PPC_FMULS(k, PPC_FMULS(-F(m, 8), F(m, 4)));
        F(m, 2) = -F(m, 8);
        F(m, 6) = PPC_FMULS(k, PPC_FMULS(-F(m, 8), F(m, 4)));
        F(m, 10) = PPC_FMADDS(yy, k, F(m, 0));
        if (lbl_80279110.v != F(q, 3)) {
            s32 i = DEG2IDX(F(q, 3));
            f32 sn = SIN16(i);
            f32 cs = SIN16(i + 0x1000);
            typedef struct DISC_STRUCT { f32 v[12]; } BEM;
            BEM rx;

            rx.v[0] = lbl_80279114.v;
            rx.v[1] = lbl_80279110.v;
            rx.v[2] = lbl_80279110.v;
            rx.v[3] = lbl_80279110.v;
            rx.v[4] = lbl_80279110.v;
            rx.v[5] = cs;
            rx.v[6] = -sn;
            rx.v[7] = lbl_80279110.v;
            rx.v[8] = lbl_80279110.v;
            rx.v[9] = sn;
            rx.v[10] = cs;
            rx.v[11] = lbl_80279110.v;
            PSMTXConcat(m, (f32*)&rx, m);
        }
    } else {
        s32 i = DEG2IDX(F(q, 3));
        f32 sn = SIN16(i);
        f32 cs = SIN16(i + 0x1000);

        F(m, 1) = lbl_80279110.v;
        F(m, 2) = lbl_80279110.v;
        F(m, 5) = cs;
        F(m, 6) = -sn;
        F(m, 9) = sn;
        F(m, 10) = cs;
    }
    F(m, 3) = lbl_80279110.v;
    F(m, 7) = lbl_80279110.v;
    F(m, 11) = lbl_80279110.v;
}

void fn_800766F4(GameModel* m, u8* desc, int idx, int flag) {
    u8* e;

    if (m->unk104 == 0) {
        return;
    }
    e = DYN(m, idx);
    DU32(e, 0x4) |= 0x17;
    fn_80088348((f32*)(e + 0x14));
    fn_80088364((f32*)(e + 0x24));
    fn_8008837C((f32*)(e + 0x44));
    DS16(e, 0x5A) = 0;
    DF32(e, 0x54) = lbl_80279110.v;
    if (flag != 0) {
        or_with_1((gu32*)&DP(ModelSlot, m->slots)[idx]);
    }
    DU32(e, 0xC) = GADDR(desc);
    if (DF32(desc, 0x10) != lbl_80279110.v) {
        DU32(e, 0x0) |= 1;
    }
    switch (DU32(desc, 0x0) & 0xF) {
    case 0:
        fn_80088364((f32*)(e + 0x34));
        break;
    case 1:
        DF32(e, 0x34) = lbl_80279110.v;
        DF32(e, 0x38) = lbl_80279110.v;
        DF32(e, 0x3C) = DF32(desc, 0x24);
        DF32(e, 0x40) = DF32(desc, 0x28);
        break;
    case 2: {
        typedef struct DISC_STRUCT { f32 v[4]; } BEV;
        typedef struct DISC_STRUCT { f32 v[12]; } BEM;
        BEV q;
        BEM rot;
        f32 a = DF32(desc, 0x24);
        f32 b = DF32(desc, 0x28);

        if (b != lbl_80279110.v) {
            if (b < lbl_80279110.v) {
                f32 fb = (f32)fabs(b);

                if (fb > lbl_8027918C.v) {
                    fb -= lbl_80279188.v;
                }
                q.v[0] = a;
                q.v[1] = fb;
            } else {
                q.v[0] = a;
                q.v[1] = DF32(e, 0x54);
            }
            q.v[2] = lbl_80279110.v;
            q.v[3] = lbl_80279110.v;
        } else {
            q.v[0] = a;
            q.v[1] = lbl_80279110.v;
            q.v[2] = lbl_80279110.v;
            q.v[3] = lbl_80279110.v;
            if (a > lbl_8027918C.v) {
                q.v[1] = lbl_80279110.v + lbl_8027918C.v;
                q.v[0] = lbl_8027918C.v - (a - lbl_8027918C.v);
            } else if (a < lbl_80279110.v) {
                q.v[0] = -a;
                q.v[1] = lbl_80279110.v + lbl_8027918C.v;
            }
        }
        fn_800761C4((f32*)&q, (f32*)&q);
        fn_80075F90((f32*)&q, (f32*)&rot);
        PSMTXConcat((f32*)((u8*)&DP(ModelSlot, m->slots)[idx] + 0x74), (f32*)&rot,
                    (f32*)((u8*)&DP(ModelSlot, m->slots)[idx] + 0x74));
        fn_80088364((f32*)(e + 0x34));
        break;
    }
    }
}
/* RKO (27/09/26 13:04) — T5.28: huesos dinámicos. Recorre el descriptor del script (entradas de 0x10 B: tipo, hueco, hueco de
 * referencia, pesos; algunas ocupan 1-2 entradas más), crea el nodo de restricciones en el pool de modelos
 * (lbl_80228F28 + 0xA8) y rellena una restricción de 0x40 B por entrada; cada hueco apunta a sus restricciones. */
extern const gf64 lbl_80279118;  /* 0.1 */
extern const gf64 lbl_80279160;  /* 0.01 */
u8* fn_80067FBC(int n, void* list);
f32* fn_80087B40(HSD_JObj* jobj);
void maybeLoadBonePosition(f32* m, void* v);
#include <stdio.h>
#include <stdlib.h>

s32 fn_80072408(GameModel* m, gu32* out, u8* desc, u32 flags, u32 arg4) {
    u8* dyn = DP(u8, m->unk104);
    ModelSlot* slots = DP(ModelSlot, m->slots);
    u8* d;
    u8* node;
    u8* c;
    s32 n = 0;
    s32 i;
    s32 k;

#define D16(p, o) DS16(p, o)
#define SLOTMTX(idx) fn_80087B40(DP(HSD_JObj, slots[idx].jobj))
#define TENTH(x) ((f32)(lbl_80279118.v * (f64)(x)))
#define CENT(x) ((f32)(lbl_80279160.v * (f64)(x)))
    if (dyn == NULL || out->v != 0) {
        return 0;
    }
    for (i = 0; D16(desc + i * 0x10, 4) >= 0;) {
        u32 t = DU32(desc + i * 0x10, 0);

        switch ((u8)t) {
        case 0x02:
            i += (t & 0x100) ? 1 : 2;
            break;
        case 0x12:
        case 0x40:
            i += 1;
            break;
        case 0x22:
            i += 2;
            break;
        }
        i++;
        n++;
    }
    if (n == 0) {
        return 0;
    }
    node = fn_80067FBC(n, lbl_80228F28 + 0xA8);
    if (flags & 0x10000) {
        DU32(node, 0x2C) |= 0x40000000;
    }
    DU32(node, 0x30) |= flags & 0xFFFF;   /* RKO (02/10/26 21:28) — T5.50: clrlwi 16 del asm (0x27/09 pasa 0x84000) */
    out->v = GADDR(node);
    c = DP(u8, DU32(node, 0x3C));
    d = desc;
    for (k = 0; k < n; k++, d += 0x10, c += 0x40) {
        s32 idx = D16(d, 4);
        u8* e = dyn + idx * 0xA4;
        u32 t = DU32(d, 0);
        f32* mtx;
        s32 j;

        if (t & 0x10000) {
            DU32(e, 0x4) |= 0x20000000;
        }
        if (!(flags & 0x80000)) {
            DU32(e, 0x4) |= 0x40000000;
        }
        DF32(e, 0x78) = TENTH(DF32(d, 0xC));
        for (j = 3; j < 8; j++) {
            if (D16(e, 0x5C + j * 2) == -1) {
                D16(e, 0x5C + j * 2) = k;
                break;
            }
        }
        if (j == 8) {
            fprintf(stderr, "fn_80072408: el hueco %d ya tiene 5 restricciones (el original se cuelga)\n", idx);
            abort();
        }
        DU32(c, 0x8) = idx;
        mtx = SLOTMTX(idx);
        DU32(c, 0x4) = GA_RAW(mtx);   /* T5.50: sin comprobar, como el asm (un hueco sin JObj da 0x44) */
        switch ((u8)t) {
        default:
            DU32(c, 0x0) = 0x10008;
            DF32(c, 0x20) = lbl_80279110.v;
            DF32(c, 0x24) = lbl_80279110.v;
            DF32(c, 0x28) = lbl_80279110.v;
            DF32(c, 0x2C) = CENT(DF32(d, 0x8));
            if (t & 0x200) {
                DU32(c, 0x0) |= 0x10000000;
                maybeLoadBonePosition(mtx, c + 0x30);
                DF32(c, 0x3C) = lbl_80279114.v;
            } else if (t & 0x100) {
                DU32(c, 0xC) = GA_RAW(SLOTMTX(D16(d, 6)));
                DF32(c, 0x30) = lbl_80279110.v;
                DF32(c, 0x34) = lbl_80279110.v;
                DF32(c, 0x38) = lbl_80279110.v;
                DF32(c, 0x3C) = lbl_80279114.v;
            } else {
                DU32(c, 0xC) = DU32(c, 0x4);
                DF32(c, 0x30) = TENTH(DF32(e, 0x78));
                DF32(c, 0x34) = lbl_80279110.v;
                DF32(c, 0x38) = lbl_80279110.v;
                DF32(c, 0x3C) = lbl_80279114.v;
            }
            break;
        case 0x02:
            DU32(c, 0x0) = 0x10008;
            DU32(c, 0xC) = GA_RAW(SLOTMTX(D16(d, 6)));
            DF32(c, 0x20) = TENTH(DF32(d, 0x10));
            DF32(c, 0x24) = TENTH(DF32(d, 0x14));
            DF32(c, 0x28) = TENTH(DF32(d, 0x18));
            DF32(c, 0x2C) = CENT(DF32(d, 0x8));
            if (t & 0x100) {
                DF32(c, 0x30) = TENTH(DF32(d, 0x10));
                DF32(c, 0x34) = TENTH(DF32(d, 0x14));
                DF32(c, 0x38) = TENTH(DF32(d, 0x18));
                d += 0x10;
            } else {
                DF32(c, 0x30) = TENTH(DF32(d, 0x20));
                DF32(c, 0x34) = TENTH(DF32(d, 0x24));
                DF32(c, 0x38) = TENTH(DF32(d, 0x28));
                d += 0x20;
            }
            DF32(c, 0x3C) = lbl_80279114.v;
            break;
        case 0x01:
            DU32(c, 0x0) = 0x10008;
            DF32(c, 0x20) = TENTH(DF32(e, 0x78));
            DF32(c, 0x24) = lbl_80279110.v;
            DF32(c, 0x28) = lbl_80279110.v;
            DF32(c, 0x2C) = CENT(DF32(d, 0x8));
            if (t & 0x200) {
                DU32(c, 0x0) |= 0x10000000;
                maybeLoadBonePosition(mtx, c + 0x30);
                DF32(c, 0x3C) = lbl_80279114.v;
            } else if (t & 0x100) {
                DU32(c, 0xC) = GA_RAW(SLOTMTX(D16(d, 6)));
                DF32(c, 0x30) = TENTH(DF32(dyn + D16(d, 6) * 0xA4, 0x78));
                DF32(c, 0x34) = lbl_80279110.v;
                DF32(c, 0x38) = lbl_80279110.v;
                DF32(c, 0x3C) = lbl_80279114.v;
            } else {
                DU32(c, 0xC) = DU32(c, 0x4);
                DF32(c, 0x30) = lbl_80279110.v;
                DF32(c, 0x34) = lbl_80279110.v;
                DF32(c, 0x38) = lbl_80279110.v;
                DF32(c, 0x3C) = lbl_80279114.v;
            }
            break;
        case 0x10:
            DU32(c, 0x0) = 0x10004;
            DF32(c, 0x20) = lbl_80279110.v;
            DF32(c, 0x24) = lbl_80279110.v;
            DF32(c, 0x28) = lbl_80279110.v;
            DF32(c, 0x2C) = CENT(DF32(d, 0x8));
            break;
        case 0x11:
            DU32(c, 0x0) = 0x10004;
            DF32(c, 0x20) = TENTH(DF32(e, 0x78));
            DF32(c, 0x24) = lbl_80279110.v;
            DF32(c, 0x28) = lbl_80279110.v;
            DF32(c, 0x2C) = CENT(DF32(d, 0x8));
            if (arg4 == 0) {
                DF32(e, 0x84) = TENTH(DF32(e, 0x78));
                DF32(e, 0x88) = lbl_80279110.v;
                DF32(e, 0x8C) = lbl_80279110.v;
            }
            break;
        case 0x12:
            DU32(c, 0x0) = 0x10004;
            DF32(c, 0x20) = TENTH(DF32(d, 0x10));
            DF32(c, 0x24) = TENTH(DF32(d, 0x14));
            DF32(c, 0x28) = TENTH(DF32(d, 0x18));
            DF32(c, 0x2C) = CENT(DF32(d, 0x8));
            d += 0x10;
            break;
        case 0x21: {
            f32 w = CENT(DF32(d, 0x8));
            f32 nw = (f32)-(lbl_80279160.v * (f64)DF32(d, 0x8));

            DU32(c, 0x0) = 0x3F0010;
            DF32(c, 0x20) = nw;
            DF32(c, 0x24) = nw;
            DF32(c, 0x28) = nw;
            DF32(c, 0x2C) = lbl_80279110.v;
            DF32(c, 0x30) = w;
            DF32(c, 0x34) = w;
            DF32(c, 0x38) = w;
            DF32(c, 0x3C) = lbl_80279110.v;
            break;
        }
        case 0x22:
            DU32(c, 0x0) = 0x3F0010;
            DF32(c, 0x20) = TENTH(DF32(d, 0x10));
            DF32(c, 0x24) = TENTH(DF32(d, 0x14));
            DF32(c, 0x28) = TENTH(DF32(d, 0x18));
            DF32(c, 0x2C) = TENTH(DF32(d, 0x1C));
            DF32(c, 0x30) = TENTH(DF32(d, 0x20));
            DF32(c, 0x34) = TENTH(DF32(d, 0x24));
            DF32(c, 0x38) = TENTH(DF32(d, 0x28));
            DF32(c, 0x3C) = TENTH(DF32(d, 0x2C));
            d += 0x20;
            break;
        case 0x40:
            DU32(c, 0x0) = 0x200;
            DU32(c, 0xC) = GA_RAW(SLOTMTX(D16(d, 6)));
            DF32(c, 0x20) = TENTH(DF32(d, 0x10));
            DF32(c, 0x24) = TENTH(DF32(d, 0x14));
            DF32(c, 0x28) = TENTH(DF32(d, 0x18));
            DF32(c, 0x2C) = CENT(DF32(d, 0x8));
            d += 0x10;
            DF32(c, 0x30) = lbl_80279110.v;
            DF32(c, 0x34) = lbl_80279110.v;
            DF32(c, 0x38) = lbl_80279110.v;
            DF32(c, 0x3C) = lbl_80279114.v;
            break;
        }
    }
#undef D16
#undef SLOTMTX
#undef TENTH
#undef CENT
    return n;
}
/* RKO (27/09/26 13:12) — T5.29: objeto de texturas (+0x38) de un .dat cargado con LoadObj (tipos | 8) */
#include "game/obj.h"
/* T5.31: reubicar un .txg: tabla de n entradas → imágenes de cada entrada (una por frame, en +0x18) y, en los
 * formatos CI (8, 9, 10), la paleta detrás: una (bit 0 de +0x16), +0x14 más o tantas como imágenes */
void fn_80070F64(void* txg, int x) {
    gu32* h = (gu32*)txg;
    u32 base = GADDR(txg);
    u32 i;
    u32 j;

    (void)x;
    for (i = 1; i <= h[0].v; i++) {
        h[i].v += base;
    }
    for (i = 0; i < h[0].v; i++) {
        u8* e = DP(u8, h[i + 1].v);
        gu32* w = (gu32*)(e + 0x18);
        u32 n = ((gu32*)e)->v;
        u32 fmt = ((gu32*)(e + 4))->v;

        for (j = 0; j < n; j++) {
            w[j].v += base;
        }
        if (fmt == 8 || fmt == 9 || fmt == 0xA) {
            u16 f16 = ((gu16*)(e + 0x16))->v;
            u16 npal = ((gu16*)(e + 0x14))->v;

            if (f16 & 1) {
                w[n].v += base;
            } else if (npal != 0) {
                for (j = n; j < n + npal; j++) {
                    w[j].v += base;
                }
            } else {
                for (j = n; j < n * 2; j++) {
                    w[j].v += base;
                }
            }
        }
    }
}

void* fn_800710B0(char* path, u32 flags) {
    ObjEntry* e = LoadObj(path, flags | 8);

    if (e == NULL) {
        return NULL;
    }
    return DP(void, ((gu32*)e)[0x38 / 4].v);
}
/* RKO (27/09/26 13:13) — T5.29: bits del estado por hueco (+0 y +4) y máscara global lbl_802770E8 */
/* RKO (02/10/26 14:40) — T5.47: lbl_802770E8 vive en RAM de consola (big-endian; la lee el asm de la dinámica):
 * gu32, no u32 desnudo */
extern gu32 lbl_802770E8;
void fn_80076AD8(GameModel* m, int idx, u32 bits) { DU32(DYN(m, idx), 0x0) &= ~bits; }
void fn_80076AF0(GameModel* m, int idx, u32 bits) { DU32(DYN(m, idx), 0x0) |= bits; }
void fn_80076B08(GameModel* m, int idx, u32 bits) { DU32(DYN(m, idx), 0x4) &= ~bits; }
void fn_80076B24(GameModel* m, int idx, u32 bits) { DU32(DYN(m, idx), 0x4) |= bits; }
s32 fn_80076B40(u32 bits) { return (lbl_802770E8.v & bits) != 0; }
void fn_80076B58(u32 bits) { lbl_802770E8.v &= ~bits; }
void fn_80076B68(u32 bits) { lbl_802770E8.v |= bits; }
void fn_80076B78(u32 bits) { lbl_802770E8.v = bits; }

/* RKO (02/10/26 14:16) — T5.47: C del port de fn_80070F08, fn_800733C0, fn_80072FC8 y fn_800730BC, desde el asm.
 * Paso de la dinámica de huesos de un modelo (estado de 0xA4 B por hueco en +0x104, huecos de 0xB4 B en +0x3C, cuenta en
 * +0x38) para el personaje chr (dirección de consola; +0x4 jugador, +0x174 un float que se deja en lbl_802770E4):
 * fn_80072FC8 recorre los huecos 0..min(n, 0x6E) y fn_800730BC los de 0x6E en adelante, este además con 8/16 de
 * probabilidad de sortear los desplazamientos del jugador (lbl_80229020: 4 × {x, y, z, -} por jugador, de amplitud
 * lbl_8020A868) y la variante (+0x58 = jugador·4 + 0..3) de los huecos con el bit 0 de +0. Entre las dos llamadas a
 * fn_800733C0 los objetos de +0x108/+0x10C quedan marcados. Direcciones de consola en u32, como el asm. */
#define EU32(a, o) (((gu32*)DP(u8, (u32)(a) + (u32)(o)))->v)
#define EU16(a, o) (((gu16*)DP(u8, (u32)(a) + (u32)(o)))->v)
#define EF32(a, o) (((gf32*)DP(u8, (u32)(a) + (u32)(o)))->v)
extern gu32 lbl_802770E0;          /* chr de la dinámica en curso */
extern gf32 lbl_802770E4;          /* su +0x174 (0.0 sin chr) */
extern u8 lbl_80229020[];          /* desplazamientos sorteados: 0x40 B por jugador */
extern gf32 lbl_8020A868[4];       /* su amplitud (x, y, z) */
extern const gf32 lbl_80279168;    /* 65536.0 */
u32 HSD_Rand(void);
void HSD_ShadowFree(void* shadow);
void fn_8007349C(void* m, u8* dyn, u8* slots, s32 i, u32 chr);

/* liberar las dos HSD_Shadow del modelo (+0x114, +0x118) */
void fn_80070F08(void* m) {
    s32 i;

    if (m == NULL) return;
    for (i = 0; i < 2; i++) {
        u32 s = MU32(m, 0x114 + i * 4);

        if (s != 0) HSD_ShadowFree(DP(void, s));
    }
}

/* on != 0: quitar los 2 bits bajos de la 1.ª palabra de cada entrada (0x40 B, n en +0x34, tabla en +0x3C) de o;
 * on == 0: ponerlos. La cuenta se relee en cada vuelta */
static void dyn_mark(u32 o, s32 on) {
    u32 e = EU32(o, 0x3C);
    s32 i;

    for (i = 0; i < (s32)EU32(o, 0x34); i++, e += 0x40) {
        if (on) {
            EU32(e, 0) &= ~3u;
        } else {
            EU32(e, 0) |= 3;
        }
    }
}

void fn_800733C0(void* m, s32 on) {
    if (m == NULL) return;
    if (MU32(m, 0x108) != 0) dyn_mark(MU32(m, 0x108), on);
    if (MU32(m, 0x10C) != 0) dyn_mark(MU32(m, 0x10C), on);
}

/* chr y su +0x174 como parámetros de la dinámica en curso */
static void dyn_set_chr(u32 chr) {
    lbl_802770E0.v = chr;
    lbl_802770E4.v = chr != 0 ? EF32(chr, 0x174) : lbl_80279110.v;
}

/* variante sorteada del hueco: jugador·4 + 0..3 */
static void dyn_rand_variant(u32 e, u32 chr) {
    u32 r = HSD_Rand();

    EU16(e, 0x58) = (u16)((EU32(chr, 0x4) << 2) + ((r & 0xFFFF) >> 14));
}

/* RKO (10/10/26 13:36) — T5.59: fn_80072F08 y fn_80072F68, desde el asm (hojas; las llaman 0x27/2C y 0x27/2D de seq10.c).
 * Para cada modelo de la cadena p → +0x124 con tabla de huecos (+0x3C, 0xB4 B cada uno), el bit 0 de la 1.ª palabra de
 * los huecos first..last (cmpw: con signo; nada si first > last) se pone (F08) o se quita (F68). Las direcciones van en
 * 32 bits como el asm (mulli una vez al entrar; un hueco que dé dirección 0 se salta) y la cuenta es la del ctr,
 * last + 1 - first en u32. El +0x124 se lee después de escribir los huecos del modelo. */
static void mdl_slots_bit0(void* p, u32 first, u32 last, s32 set) {
    u32 off = first * 0xB4u;
    u32 m;

    for (m = GADDR(p); m != 0; m = EU32(m, 0x124)) {
        u32 s = EU32(m, 0x3C);
        u32 n;

        if (s == 0) continue;
        if ((s32)first > (s32)last) continue;
        s += off;
        n = last + 1u - first;
        do {
            if (s != 0) {
                if (set) {
                    EU32(s, 0) |= 1;
                } else {
                    EU32(s, 0) &= ~1u;
                }
            }
            s += 0xB4;
        } while (--n != 0);
    }
}

void fn_80072F08(void* p, u32 first, u32 last) {
    mdl_slots_bit0(p, first, last, 1);
}

void fn_80072F68(void* p, u32 first, u32 last) {
    mdl_slots_bit0(p, first, last, 0);
}

void fn_80072FC8(void* p, u32 x) {
    u32 slots = MU32(p, 0x3C);
    u32 dyn = MU32(p, 0x104);
    u32 e;
    s32 n, i;

    if (x == 0 || dyn == 0) return;
    dyn_set_chr(x);
    fn_800733C0(p, 1);
    n = MS32(p, 0x38);
    if (n >= 0x6E) n = 0x6E;
    for (i = 0, e = dyn; i < n; i++, e += 0xA4) {
        if (EU32(e, 0x4) & 1) {
            if (EU32(e, 0x0) & 1) dyn_rand_variant(e, x);
            fn_8007349C(p, DP(u8, dyn), DP(u8, slots), i, x);
        }
    }
    fn_800733C0(p, 0);
}

/* valor sorteado entre 0 y a (a > 0) o entre a y 0 (a < 0); 0 si a es 0 o NaN (ble/bge de fcmpo saltan con NaN) */
static f32 dyn_rand_amp(s32 c, f32 zero) {
    f32 a = lbl_8020A868[c].v;

    if (a > zero) {
        f32 r = (f32)(s32)HSD_Rand();

        return (lbl_8020A868[c].v * r) / lbl_80279168.v;
    }
    if (!(a < zero)) return zero;
    {
        f32 r = (f32)(s32)HSD_Rand();

        return a + (-a * r) / lbl_80279168.v;
    }
}

void fn_800730BC(void* p, u32 x) {
    u32 slots = MU32(p, 0x3C);
    u32 dyn = MU32(p, 0x104);
    u32 e;
    s32 r16, i;

    if (x == 0 || dyn == 0) return;
    dyn_set_chr(x);
    r16 = (s32)((HSD_Rand() & 0xFFFF) >> 12);
    if (r16 < 8) {
        f32 zero = lbl_80279110.v;
        u32 pl = EU32(x, 0x4);
        u32 t = GADDR(lbl_80229020) + (pl << 6);
        s32 k;

        for (k = (s32)(pl << 2); k < (s32)((EU32(x, 0x4) + 1u) << 2); k++, t += 0x10) {
            s32 c;

            for (c = 0; c < 3; c++) EF32(t, c * 4) = dyn_rand_amp(c, zero);
        }
    }
    fn_800733C0(p, 1);
    for (i = 0x6E, e = dyn + 0x4678u; i < MS32(p, 0x38); i++, e += 0xA4) {
        if (EU32(e, 0x4) & 1) {
            if (r16 < 8 && (EU32(e, 0x0) & 1)) dyn_rand_variant(e, x);
            fn_8007349C(p, DP(u8, dyn), DP(u8, slots), i, x);
        }
    }
    fn_800733C0(p, 0);
}

/* RKO (02/10/26 14:31) — T5.47: C del port de fn_8007349C (paso de un hueco de la dinámica), fn_80076AAC y
 * fn_80073938, desde el asm. Estado del hueco e (0xA4 B): +4 flags (0x2000 reiniciar, 0x8000 escala 1, 0x02000000
 * escala de +8, 8 activo, 4 simulado por fn_80077014, 0x1000 volver al reposo, 0x20 copiar la posición, 2/0x800
 * recargar la matriz), +0xC objeto con flags (0x100 = sin dinámica), +0x14 y +0x24/+0x34 vectores, +0x44 posición
 * del hueso, +0x6A hueco padre; s = hueco del modelo (0xB4 B; +0x24 posición, +0xA8 JObj). «Volver al reposo»
 * acerca un 25 % por paso las dos posiciones al punto lbl_8020A878 y lo da por hecho con |y| + |z| < 0.1. */
#define ES16(a, o) (((gs16*)DP(u8, (u32)(a) + (u32)(o)))->v)
extern gf32 lbl_8020A878[8];      /* punto de reposo (1, 0, 0) */
extern const gf32 lbl_80279120;   /* 0.25 */
extern const gf64 lbl_80279128;   /* 0.1f como double */
s32 fn_8004F3F0(u8* c);
void fn_80077014(void* m, u8* dyn, u8* slots, s32 i, u32 chr, s32 mode); /* T5.48: en esta TU */
void fn_8007393C(void* m, u8* dyn, u8* slots, s32 i, u32 chr);
void maybeLoadBonePosition(f32* m, void* v);

/* posición del hueso (+0x44 del estado) desde la matriz mtx */
void fn_80076AAC(u8* e, f32* mtx) {
    maybeLoadBonePosition(mtx, DP(void, GADDR(e) + 0x44u));
}

/* paso de los huecos sin dinámica (objeto con el flag 0x100): nada */
void fn_80073938(void* m, u8* dyn, u8* slots, s32 i) {
    (void)m;
    (void)dyn;
    (void)slots;
    (void)i;
}

/* acercar los 3 floats de a un k (fracción) al punto de reposo; las dos últimas se releen al escribir, como el asm */
static void dyn_approach(u32 a, f32 k) {
    f32 v0 = EF32(a, 0x0);
    f32 d0 = lbl_8020A878[0].v - v0;
    f32 d1 = lbl_8020A878[1].v - EF32(a, 0x4);
    f32 d2 = lbl_8020A878[2].v - EF32(a, 0x8);
    f32 s0 = d0 * k;
    f32 s1 = d1 * k;
    f32 s2 = d2 * k;

    EF32(a, 0x0) = v0 + s0;
    EF32(a, 0x4) = EF32(a, 0x4) + s1;
    EF32(a, 0x8) = EF32(a, 0x8) + s2;
}

/* ¿ha llegado al reposo? |y| + |z| < 0.1 con la suma en double (NaN: no; el bge de fcmpo salta si no es LT) */
static int dyn_at_rest(u32 s) {
    f32 z = EF32(s, 0x2C);
    f32 y = EF32(s, 0x28);
    f64 sum = (f64)fabsf(y) + (f64)fabsf(z);

    return sum < lbl_80279128.v;
}

void fn_8007349C(void* m, u8* dyn, u8* slots, s32 i, u32 chr) {
    u32 d = GADDR(dyn);
    u32 e, s, o, f;
    s32 moved = 0;

    if (d == 0) return;
    e = d + (u32)i * 0xA4u;
    o = EU32(e, 0xC);
    s = GADDR(slots) + (u32)i * 0xB4u;
    if (EU32(e, 0x4) & 0x2000) {
        fn_80088348(DP(f32, e + 0x14u));
        fn_80088348(DP(f32, s + 0x24u));
        if (EU32(e, 0x4) & 0x8000) {
            EF32(s, 0x14) = lbl_80279114.v;
            EF32(s, 0x18) = lbl_80279114.v;
            EF32(s, 0x1C) = lbl_80279114.v;
            EF32(s, 0x20) = lbl_80279110.v;
        }
        fn_80076AAC(DP(u8, e), fn_80087B40(DP(HSD_JObj, EU32(s, 0xA8))));
        if (EU32(e, 0x4) & 0x02000000) {
            u32 p = EU32(e, 0x8);

            if (p != 0) EF32(s, 0x8) = PPC_FRSP(lbl_80279118.v * (f64)EF32(p, 0x4));
        }
        EU32(e, 0x4) &= ~0x2000u;
    }
    f = EU32(e, 0x4);
    if (f & 0x8) {
        if (!(f & 0x4) && (EU32(s, 0x0) & 1) && (f & 0x1000)) {
            f32 k = lbl_80279120.v;

            dyn_approach(e + 0x14u, k);
            dyn_approach(s + 0x24u, k);
            if (dyn_at_rest(s)) {
                s16 j = ES16(e, 0x6A);

                if (j == 0 || !(EU32(d + (u32)(s32)j * 0xA4u, 0x4) & 0x1000)) EU32(e, 0x4) &= ~0x1000u;
            }
        } else {
            fn_80077014(m, dyn, slots, i, chr, 1);
        }
        EU32(s, 0x0) |= 0x1C0;
        moved = 1;
    }
    if (!(EU32(s, 0x0) & 1)) return;
    if (!(EU32(e, 0x4) & 0x4)) return;
    if (fn_8004F3F0(DP(u8, chr)) != 0) return;
    if (moved && (EU32(e, 0x4) & 0x20)) {
        EF32(e, 0x14) = EF32(s, 0x24);
        EF32(e, 0x18) = EF32(s, 0x28);
        EF32(e, 0x1C) = EF32(s, 0x2C);
    }
    f = EU32(e, 0x4);
    if (f & 0x1000) {
        f32 k = lbl_80279120.v;

        dyn_approach(e + 0x14u, k);
        dyn_approach(s + 0x24u, k);
        if (dyn_at_rest(s)) EU32(e, 0x4) &= ~0x1000u;
        return;
    }
    if (f & 0x802) {
        if (f & 0x2) {
            if (EU32(o, 0x0) & 0x03000000) fn_80088348(DP(f32, e + 0x34u));
            fn_80088364(DP(f32, e + 0x24u));
            if (EU32(o, 0x0) & 0x100) EU32(EU32(s, 0xA8), 0x14) |= 0x03800000;
        }
        fn_80076AAC(DP(u8, e), fn_80087B40(DP(HSD_JObj, EU32(s, 0xA8))));
        EU32(e, 0x4) &= ~0x802u;
    }
    if (EU32(o, 0x0) & 0x100) {
        fn_80073938(m, dyn, slots, i);
    } else {
        fn_8007393C(m, dyn, slots, i, chr);
    }
}

/* RKO (02/10/26 17:58) — T5.48: C del port de fn_8007393C (paso de un hueco con dinámica, objeto sin el flag 0x100),
 * desde el asm. e = estado del hueco (0xA4 B), s = hueco del modelo (0xB4 B), o = objeto de e+0xC (+0 flags, +4 empuje,
 * +0xC escala, +0x10/+0x14 factores, +0x20 hueco padre s16). El vector de trabajo es lbl_8022342C+0xB60 (matrices en
 * +0x990/+0x9C0, copia de la matriz del JObj en +0xA50). Con los flags 0x03000000 del objeto: péndulo del hueco padre
 * (fn_8007568C) y ángulo en s+4 acotado a [-0.6, 0]; si no, simulación completa (fn_80075988 … fn_80073F1C) con el
 * vector limitado a módulo 14. Direcciones de consola en u32, como el asm. */
extern u8 lbl_8022342C[];         /* estado del juego (+0x990/+0x9C0 matrices, +0xA50 matriz, +0xB60 vector) */
extern const gf32 lbl_80279140;   /* 0.5 */
extern const gf32 lbl_80279178;   /* -0.6 */
extern const gf32 lbl_8027917C;   /* 8.0 */
extern const gf32 lbl_80279180;   /* 14.0 */
void fn_8007568C(u8* e, u8* s, u32 chr);
void fn_80087F84(f32* dst, f32* mtx, f32* src);
s32 fn_80087D6C(f32* dst, f32* src, s32 n);
void fn_80088130(f32* src, s32 n, f32* dst);
void fn_80075988(u8* e, u8* s, u32 chr);
void fn_800754A8(u8* e, u8* s, s32 i, f32* v);
void fn_80075364(u8* e, u8* slots, s32 i);
void fn_80074A14(void* m, u8* e, u8* slots, f32* v, u32 x);
void fn_8007459C(u8* dyn, u8* slots, s32 i, f32* v, u32 chr);
void fn_80073F1C(u8* e, u8* slots, s32 i, f32* v, u32 flags);
void fn_80075C84(f32* v, f32* mtx);
f32 PSVECMag(const void* v);
void PSMTXCopy(const f32* src, f32* dst);

#define GSA(o) (GADDR(lbl_8022342C) + (u32)(o))

/* matriz del JObj del hueco s */
static f32* dyn_slot_mtx(u32 s) { return fn_80087B40(DP(HSD_JObj, EU32(s, 0xA8))); }

void fn_8007393C(void* m, u8* dyn, u8* slots, s32 i, u32 chr) {
    u32 d = GADDR(dyn), sl = GADDR(slots);
    u32 s = sl + (u32)i * 0xB4u;
    u32 e = d + (u32)i * 0xA4u;
    u32 o = EU32(e, 0xC);
    u32 v = GSA(0xB60);
    /* lo escribe entero fn_80087F84; a 0 por si es un stub (la pila del asm en ppcdiff también está a 0) */
    gf32 t[3] = {{0.0f}, {0.0f}, {0.0f}};

    EU32(s, 0x0) |= 0x1C0;
    if (EU32(o, 0x0) & 0x03000000) {
        f32 k, a0, a1, a2;
        s16 j;

        fn_8007568C(DP(u8, e), DP(u8, sl + (u32)(s32)ES16(o, 0x20) * 0xB4u), chr);
        EF32(GSA(0), 0xB64) = EF32(GSA(0), 0xB64) - EF32(o, 0x4);
        fn_80087F84((f32*)t, DP(f32, GSA(0x990)), DP(f32, GADDR(lbl_8020A878)));
        k = EF32(o, 0xC);
        t[0].v = t[0].v * k;
        t[1].v = t[1].v * k;
        t[2].v = t[2].v * k;
        a0 = EF32(v, 0x0) + t[0].v;
        a1 = EF32(v, 0x4) + t[1].v;
        a2 = EF32(v, 0x8) + t[2].v;
        EF32(v, 0x0) = a0;
        EF32(v, 0x4) = a1;
        EF32(v, 0x8) = a2;
        fn_80087F84(DP(f32, v), DP(f32, GSA(0x9C0)), DP(f32, v));
        fn_80087D6C(DP(f32, v), DP(f32, v), 0x78);
        fn_80088130(DP(f32, v), 2, DP(f32, v));
        EF32(e, 0x34) = EF32(v, 0x0);
        EF32(e, 0x38) = EF32(v, 0x4);
        EF32(e, 0x3C) = EF32(v, 0x8);
        {
            f32 x = EF32(e, 0x34);

            /* bge de fcmpo salta si no es LT: con NaN, la segunda rama */
            if (x < lbl_80279110.v) {
                EF32(s, 0x4) = PPC_FMADDS(x, EF32(o, 0x10), EF32(s, 0x4));
            } else {
                EF32(s, 0x4) = PPC_FMADDS(x, EF32(o, 0x14), EF32(s, 0x4));
            }
        }
        EF32(s, 0x8) = lbl_80279110.v;
        EF32(s, 0xC) = lbl_80279110.v;
        {
            f32 x = EF32(s, 0x4);

            if (x < lbl_80279178.v) {
                EF32(s, 0x4) = lbl_80279178.v;
            } else if (x > lbl_80279110.v) {
                EF32(s, 0x4) = lbl_80279110.v;
            }
        }
        if (EU32(o, 0x0) & 0x10000000) {
            j = ES16(o, 0x20);
            if (j > 0) {
                u32 p = sl + ((u32)(s32)j * 0xB4u + 0x24u);

                EF32(e, 0x14) = EF32(p, 0x0);
                EF32(e, 0x18) = EF32(p, 0x4);
                EF32(e, 0x1C) = EF32(p, 0x8);
                EF32(s, 0x24) = EF32(e, 0x14);
                EF32(s, 0x28) = EF32(e, 0x18);
                EF32(s, 0x2C) = EF32(e, 0x1C);
            }
        }
        fn_80076AAC(DP(u8, e), dyn_slot_mtx(sl + (u32)(s32)ES16(o, 0x20) * 0xB4u));
        return;
    }
    fn_80075988(DP(u8, e), DP(u8, s), chr);
    if (EU32(e, 0x0) & 2) {
        EF32(GSA(0), 0xB64) = EF32(GSA(0), 0xB64) + EF32(o, 0x4);
    } else {
        EF32(GSA(0), 0xB64) = EF32(GSA(0), 0xB64) - EF32(o, 0x4);
    }
    fn_800754A8(DP(u8, e), DP(u8, s), i, DP(f32, v));
    fn_80075364(DP(u8, e), slots, i);
    fn_80074A14(m, DP(u8, e), slots, DP(f32, v), EU32(chr, 0x4));
    fn_80087F84((f32*)t, DP(f32, GSA(0x990)), DP(f32, GADDR(lbl_8020A878)));
    if (EU32(e, 0x4) & 0x100) {
        f32 a0 = EF32(v, 0x0) + t[0].v;
        f32 a1 = EF32(v, 0x4) + t[1].v;
        f32 a2 = EF32(v, 0x8) + t[2].v;

        EF32(v, 0x0) = a0;
        EF32(v, 0x4) = a1;
        EF32(v, 0x8) = a2;
        fn_80087F84(DP(f32, v), DP(f32, GSA(0x9C0)), DP(f32, v));
        fn_80087D6C(DP(f32, v), DP(f32, v), 0x78);
    } else {
        u32 fl = EU32(chr, 0x128);
        f32 a0, a1, a2;

        if ((fl & 6) && !(fl & 0x408)) {
            if ((s32)EU32(chr, 0x1C) == 9) {
                f32 k = lbl_8027917C.v * EF32(o, 0xC);

                t[0].v = t[0].v * k;
                t[1].v = t[1].v * k;
                t[2].v = t[2].v * k;
            }
        } else if ((s32)EU32(chr, 0x1C) == 9) {
            f32 k = EF32(o, 0xC);

            t[0].v = t[0].v * k;
            t[1].v = t[1].v * k;
            t[2].v = t[2].v * k;
        }
        a0 = EF32(v, 0x0) + t[0].v;
        a1 = EF32(v, 0x4) + t[1].v;
        a2 = EF32(v, 0x8) + t[2].v;
        EF32(v, 0x0) = a0;
        EF32(v, 0x4) = a1;
        EF32(v, 0x8) = a2;
        /* ble de fcmpo salta si no es GT: con NaN no se entra */
        if (PSVECMag(DP(void, v)) > lbl_80279180.v) {
            f32 mag = PSVECMag(DP(void, v));

            if (lbl_80279110.v != mag) {
                f32 k = lbl_80279114.v / mag;

                a0 = EF32(v, 0x0) * k;
                a1 = EF32(v, 0x4) * k;
                a2 = EF32(v, 0x8) * k;
                EF32(v, 0x0) = a0;
                EF32(v, 0x4) = a1;
                EF32(v, 0x8) = a2;
            }
            a0 = EF32(v, 0x0) * lbl_80279180.v;
            a1 = EF32(v, 0x4) * lbl_80279180.v;
            a2 = EF32(v, 0x8) * lbl_80279180.v;
            EF32(v, 0x0) = a0;
            EF32(v, 0x4) = a1;
            EF32(v, 0x8) = a2;
        }
        fn_80087F84(DP(f32, v), DP(f32, GSA(0x9C0)), DP(f32, v));
        fn_80087D6C(DP(f32, v), DP(f32, v), 0x78);
    }
    fn_8007459C(dyn, slots, i, DP(f32, v), chr);
    fn_80073F1C(DP(u8, e), slots, i, DP(f32, v), EU32(chr, 0x128));
    PSMTXCopy(dyn_slot_mtx(s), DP(f32, GSA(0xA50)));
    fn_80075C84(DP(f32, e + 0x14u), dyn_slot_mtx(s));
    {
        u32 f = EU32(e, 0x4);

        if (f & 0x40) {
            EF32(e, 0x14) = EF32(v, 0x0);
            EF32(e, 0x18) = EF32(v, 0x4);
            EF32(e, 0x1C) = EF32(v, 0x8);
            EF32(s, 0x24) = EF32(v, 0x0);
            EF32(s, 0x28) = EF32(v, 0x4);
            EF32(s, 0x2C) = EF32(v, 0x8);
        } else if (f & 0x80000000u) {
            f32 h = lbl_80279140.v;
            f32 p0 = EF32(s, 0x24);
            f32 k0 = (EF32(e, 0x14) - p0) * h;
            f32 k1 = (EF32(e, 0x18) - EF32(s, 0x28)) * h;
            f32 k2 = (EF32(e, 0x1C) - EF32(s, 0x2C)) * h;

            EF32(s, 0x24) = p0 + k0;
            EF32(s, 0x28) = EF32(s, 0x28) + k1;
            EF32(s, 0x2C) = EF32(s, 0x2C) + k2;
        }
    }
    PSMTXCopy(DP(f32, GSA(0xA50)), dyn_slot_mtx(s));
    fn_80076AAC(DP(u8, e), dyn_slot_mtx(s));
}

/* RKO (02/10/26 18:07) — T5.48: C del port de fn_80077014 (restricciones procedurales de un hueco con dinámica), desde el
 * asm. Recorre la lista de registros de 0x10 B de e+8 (+0 código u8, +2 hueco de referencia s16, +4/+8/+C floats) hasta
 * un código sin caso (o > 0xC3). Antes del switch, por hueco de referencia (se recalcula al cambiar de hueco):
 * códigos 0x4x → f30/f31 (z/y del hueco reflejados si x < 0), códigos con 0x80 → ángulos del hueco en q278 (fn_80076330)
 * y códigos 0xCx → q268 (posición del hueco + lbl_8020A868+0x20 a la mitad, girada con la matriz de lbl_8022342C+0x990).
 * Los casos (todos los de la tabla lbl_8020A944) escriben el ángulo del hueco s (+4/+8/+C), su escala (+0x30), su
 * posición (+0x24) o el estado e. El marco del asm (0x590 B) se imita con un array: las locales se solapan entre casos y
 * persisten entre registros como allí (también f30/f31 y el estado de las tablas de 0x20/0x21). Comparaciones de fcmpo:
 * bge/ble saltan si no es LT/GT (también con NaN). */
#define EU8(a, o) (((gu8*)DP(u8, (u32)(a) + (u32)(o)))->v)
#define FR(o) (&fr[(o) / 4])                                    /* local del marco del asm en +o */
#define RSLOT(j, o) (sl + ((u32)(s32)(j) * 0xB4u + (u32)(o)))   /* hueco j del modelo + o (mulli/addi/add) */
extern const gf32 lbl_80279198;   /* 90 */
extern const gf32 lbl_8027919C;   /* 1.1 */
extern const gf32 lbl_802791A0;   /* 1.5 */
extern const gf32 lbl_802791AC;   /* 0.1 */
extern const gf32 lbl_802791C0;   /* 3 */
extern const gf32 lbl_80279200;   /* -1 */
extern const gf32 lbl_80279244;   /* 60 */
extern const gf32 lbl_80279248;   /* -1.1 */
extern const gf32 lbl_80279260;   /* 0.05 */
extern const gf64 lbl_80279278;   /* 0.25 */
void fn_80076330(f32* out, f32* in);
void fn_80021C8C(f32* d, f32* s);
void fn_80088100(f32* m);
void fn_800761C4(f32* out, f32* in);
void fn_80075F90(f32* q, f32* m);
void fn_8007A638(gf32* d, gf32* a, gf32* b);
void fn_8007A67C(gf32* d, gf32* a, f32 k);
void fn_8007A6B0(gf32* d, gf32* a, gf32* b);
void fn_8007A788(gf32* d, gf32* a, gf32* b);
void fn_8007A7BC(gf32* d, gf32* s);
void fn_8007A7F4(gf32* d, gf32* a, f32 k);
void fn_8007A81C(gf32* d, gf32* a, gf32* b);
void dVector4Set(gf32* v, f32 x, f32 y, f32 z, f32 w);
void Set__9nlVector3Ffff(gf32* v, f32 x, f32 y, f32 z);
void dJointSetCharacterNoMotionDirection(gf32* d, gf32* s);
s32 fn_80075EE8(f32* p, f32 a, f32 b);
void fn_8007A6FC(f32* m, gf32* s);
void fn_800764E8(f32* a, f32* b, f32* c, f32 k);
s32 fn_8007655C(f32* p, f32* out, f32 k);
void fn_80076450(f32* a, f32* b, f32* c, f32 k);
f64 fn_8007A6F4(f64 x);
void PSMTXIdentity(f32* m);
void fn_800880D4(f32* m, f32 a, f32 b, f32 c);
void fn_80076D4C(f32* v, f32 k);
f32 fn_80076DA4(f32* v);
extern const gf32 lbl_8027922C;   /* 20 */
extern const gf32 lbl_80279130;   /* 0.75 */
extern const gf64 lbl_80279208;   /* 110 */
extern const gf32 lbl_80279214;   /* -85 */
extern const gf32 lbl_80279280;   /* 11 */
extern const gf32 lbl_80279134;   /* 0.9 */
extern const gf32 lbl_80279284;   /* -90 */
extern const gf32 lbl_80279288;   /* -360 */
void fn_80087EEC(f32* d, f32* m, f32* v);
void fn_800880E4(f32* v, f32* m);
extern const gf32 lbl_802791C8;   /* -0.2 */
extern const gf32 lbl_8027924C;   /* -1.52 */
extern const gf32 lbl_80279250;   /* -0.3 */
extern const gf32 lbl_80279254;   /* 0.3 */
extern const gf32 lbl_80279258;   /* 1.44 */
extern const gf32 lbl_8027925C;   /* -0.9 */
extern const gf32 lbl_80279264;   /* -0.39 */
extern const gf32 lbl_80279268;   /* 0.39 */
extern u8 lbl_802261D8[];
s32 fn_800D0E68(void);
void* fn_80062050(void);
void* fn_8001D71C(s32 i);
void fn_8008832C(f32* v);
void fn_80087B48(f32* d, f32* s);
void fn_80087BFC(f32* d, f32* s);
extern const gf32 lbl_80279230;   /* 0.2 */
extern const gf32 lbl_80279234;   /* 15 */
extern const gf32 lbl_80279238;   /* 0.8 */
extern const gf32 lbl_8027923C;   /* 0.7 */
extern const gf32 lbl_80279240;   /* 45 */
extern const gf32 lbl_80279210;   /* 85 */
extern const gf32 lbl_80279218;   /* 1.3 */
extern const gf32 lbl_8027921C;   /* 0.375 */
extern const gf32 lbl_80279184;   /* -180 */
extern const gf32 lbl_802791B0;   /* 1.25 */
extern const u8 lbl_802015E0[];   /* tabla s16 por defecto de 0x20/0x21 (se copia al marco, +0x288) */
extern const gu32 lbl_80279108;   /* tabla s16 de 0x24/0x25 (se copia al marco, +0x18) */
extern const gu16 lbl_8027910C;
extern u8 lbl_80276958[];         /* tabla s16 de huecos de 0x24/0x25 */
extern const gf32 lbl_80279220;   /* 100 */
extern const gf32 lbl_80279224;   /* -0.24 */
extern const gf32 lbl_80279228;   /* 0.24 */
extern const gf32 lbl_802791A4;   /* 2 */
extern const gf32 lbl_8027926C;   /* 4.15 */
extern const gf32 lbl_80279270;   /* -3 */
void fn_80075F20(void* slot, void* x);
void fn_80075CCC(void* slot, void* x, f32 k);
extern const gf32 lbl_802791B4;   /* 0.575 */
extern const gf32 lbl_802791B8;   /* 1.15 */
extern const gf32 lbl_802791BC;   /* 0.125 */

/* 0x83-0x85: x = 0.01·(q·k) acotado por 0.01·lim (≤ por debajo si x ≤ 0; ≥ por arriba si no o NaN) */
static f32 dyn77_clamp_lim(f32 q, u32 rec) {
    f64 c = lbl_80279160.v;
    f32 x = PPC_FRSP(c * (f64)(q * EF32(rec, 0x4)));
    f64 lim;

    if (x <= lbl_80279110.v) {
        lim = c * (f64)EF32(rec, 0x8);
        if (x <= lim) x = PPC_FRSP(lim);
    } else {
        lim = c * (f64)EF32(rec, 0x8);
        if (x >= lim) x = PPC_FRSP(lim);
    }
    return x;
}

/* lo + (hi - lo)·r/65536 con r = HSD_Rand() como s32 (lo = +4 se lee antes de la llamada, hi = +8 después) */
static f32 dyn77_rand_range(u32 rec) {
    f32 lo = EF32(rec, 0x4);
    f32 r = (f32)(s32)HSD_Rand();
    f32 d = EF32(rec, 0x8) - lo;

    return lo + (d * r) / lbl_80279168.v;
}

/* ángulo en grados llevado a [-180, 180] con un solo ±360 (bge/ble de fcmpo: con NaN no se toca) */
static f32 dyn77_wrap180(f32 a) {
    if (a < lbl_80279184.v) return a + lbl_80279188.v;
    if (a > lbl_8027918C.v) return a - lbl_80279188.v;
    return a;
}

/* 0x40-0x42: 0.01·(90·f31·C + (A·escala del hueco j + 90·f30·B)) */
static f64 dyn77_4x(u32 rec, u32 sl, f32 f30, f32 f31) {
    f32 c90 = lbl_80279198.v;
    f32 a = (c90 * f30) * EF32(rec, 0x8);
    f32 b = PPC_FMADDS(EF32(rec, 0x4), EF32(sl, (u32)(s32)ES16(rec, 0x2) * 0xB4u + 0x30u), a);

    b = PPC_FMADDS(c90 * f31, EF32(rec, 0xC), b);
    return lbl_80279160.v * (f64)b;
}

void fn_80077014(void* m, u8* dyn, u8* slots, s32 i, u32 chr, s32 mode) {
    u32 sl = GADDR(slots);
    u32 e = GADDR(dyn) + (u32)i * 0xA4u;
    u32 s = sl + (u32)i * 0xB4u;
    u32 rec = EU32(e, 0x8);
    f32 zero = lbl_80279110.v;
    f32 f30 = 0.0f, f31 = 0.0f;   /* solo se leen tras calcularlos (códigos 0x4x) */
    s32 cur = -1;
    u32 done = 0;
    /* marco del asm (0x590 B; las locales se solapan entre casos como allí). A 0: en ppcdiff la pila del asm también
     * empieza a 0 y los callees stub no escriben sus salidas */
    gf32 fr[0x590 / 4];

    /* estado de 0x20/0x21 (r19/r20, +0x4CE y +0x4CC del marco): lo cambian 0x24/0x25 para el resto de la lista */
    u32 t19 = 0x288;                                    /* tabla s16 del marco */
    u32 t20 = GADDR(lbl_8020A868) + 0xA8u;              /* tabla s16 de huecos (consola) */
    s16 n4CE = 0x5A, n4CC = 0xD;

    memset(fr, 0, sizeof(fr));
    memcpy((u8*)fr + 0x288, DP(u8, GADDR(lbl_802015E0)), 8);
    ((gu16*)((u8*)fr + 0x290))->v = ((gu16*)DP(u8, GADDR(lbl_802015E0) + 8u))->v;
    ((gu32*)((u8*)fr + 0x18))->v = lbl_80279108.v;
    ((gu16*)((u8*)fr + 0x1C))->v = lbl_8027910C.v;
    for (;; rec += 0x10u) {
        s32 j = ES16(rec, 0x2);
        u32 op;

        if (cur != j) {
            cur = j;
            done = 0;
        }
        op = EU8(rec, 0x0);
        if ((op & 0xC0) == 0x40 && !(done & 1)) {
            u32 p = sl + (u32)j * 0xB4u;

            if (EF32(p, 0x24) < zero) {
                f32 z = EF32(p, 0x2C);

                if (z < zero) {
                    f30 = lbl_80279200.v + (lbl_80279200.v - z);
                } else {
                    f30 = lbl_80279114.v + (lbl_80279114.v - z);
                }
                z = EF32(p, 0x28);
                if (z < lbl_80279110.v) {
                    f31 = lbl_80279200.v + (lbl_80279200.v - z);
                } else {
                    f31 = lbl_80279114.v + (lbl_80279114.v - z);
                }
            } else {
                f30 = EF32(p, 0x2C);
                f31 = EF32(p, 0x28);
            }
            done |= 1;
        } else if ((op & 0x80) && !(done & 2)) {
            fn_80076330((f32*)FR(0x278), DP(f32, RSLOT(j, 0x24)));
            done |= 2;
        }
        if ((EU8(rec, 0x0) & 0xC0) == 0xC0 && !(done & 4)) {
            fn_8007A81C(FR(0x268), DP(gf32, RSLOT(ES16(rec, 0x2), 0x24)), DP(gf32, GADDR(lbl_8020A868) + 0x20u));
            fn_8007A7F4(FR(0x268), FR(0x268), lbl_80279140.v);
            fn_80075F90((f32*)FR(0x268), DP(f32, GSA(0x990)));
            dVector4Set(FR(0x268), FR(0x278)[0].v * EF32(rec, 0x4), zero, zero, zero);
            fn_80087F84((f32*)FR(0x268), DP(f32, GSA(0x990)), (f32*)FR(0x268));
            done |= 4;
        }
        op = EU8(rec, 0x0);
        if (op > 0xC3) return;
        switch (op) {
        case 0x09:
        case 0x23:
        case 0x2C:
            break;
        case 0x01:
            EF32(s, 0x30) = EF32(rec, 0x4) * EF32(sl, (u32)(s32)ES16(rec, 0x2) * 0xB4u + 0x30u);
            if (EF32(rec, 0x8) != zero || EF32(rec, 0xC) != zero) {
                f32 k;

                fn_80076330((f32*)FR(0x258), DP(f32, RSLOT(ES16(rec, 0x2), 0x24)));
                k = lbl_80279140.v * (EF32(rec, 0x8) + EF32(rec, 0xC));
                FR(0x258)[0].v = FR(0x258)[0].v * k;
                FR(0x258)[3].v = EF32(s, 0x30);
                fn_800761C4(DP(f32, s + 0x24u), (f32*)FR(0x258));
            }
            break;
        case 0x02:
            fn_8007A7BC(DP(gf32, s + 0x24u), DP(gf32, RSLOT(ES16(rec, 0x2), 0x24)));
            break;
        case 0x03: {
            /* mirar hacia un objetivo: el escenario (sin rival), el JObj de e+0x10 o el ojo de la cámara */
            gf32* qa = FR(0x248);
            gf32* qb = FR(0x238);
            gf32* mm = FR(0x474);
            u32 tgt;
            f32 a;
            s32 v, av;

            if (mode == 0) break;
            if (!(EU32(s, 0x0) & 1)) break;
            tgt = EU32(chr, 0x40);
            if ((EU32(GADDR(lbl_802261D8), 0x8) & 0x8000000Cu) && fn_800D0E68() != 0) tgt = 0;
            if (tgt == 0) {
                maybeLoadBonePosition(fn_80087B40(DP(HSD_JObj, EU32(s, 0xA8))), (void*)qa);
                qb[0].v = EF32(GADDR(fn_80062050()), 0xC);
                qb[1].v = qa[1].v;
                qb[2].v = EF32(GADDR(fn_80062050()), 0x2C);
                fn_8007A788(qa, qb, qa);
            } else if (!(lbl_802770E8.v & 1) && EU32(e, 0x10) != 0) {
                maybeLoadBonePosition(fn_80087B40(DP(HSD_JObj, EU32(s, 0xA8))), (void*)qa);
                maybeLoadBonePosition(fn_80087B40(DP(HSD_JObj, EU32(e, 0x10))), (void*)qb);
                fn_8007A788(qa, qb, qa);
            } else {
                maybeLoadBonePosition(fn_80087B40(DP(HSD_JObj, EU32(s, 0xA8))), (void*)qa);
                HSD_CObjGetEyePosition(fn_8001D71C(0), (void*)qb);
                fn_8007A788(qa, qb, qa);
            }
            fn_80087D6C((f32*)qa, (f32*)qa, 0x79);
            if (ES16(rec, 0x2) >= 0) {
                f32* jm = fn_80087B40(DP(HSD_JObj, EU32(sl, (u32)(s32)ES16(rec, 0x2) * 0xB4u + 0xA8u)));

                PSMTXConcat(jm, DP(f32, s + 0x74u), (f32*)mm);
                fn_8007A6FC((f32*)mm, mm);
                fn_80088100((f32*)mm);
                fn_8008832C((f32*)qb);
                fn_80087F84((f32*)qb, (f32*)mm, (f32*)qb);
                qb[3].v = lbl_80279130.v * EF32(s, 0x30);
                fn_80075F90((f32*)qb, (f32*)mm);
                PSMTXConcat(jm, (f32*)mm, (f32*)mm);
                fn_8007A6FC((f32*)mm, mm);
                fn_80088100((f32*)mm);
            } else {
                PSMTXConcat(fn_80087B40(DP(HSD_JObj, EU32(s, 0xA8))), DP(f32, s + 0x74u), (f32*)mm);
                fn_8007A6FC((f32*)mm, mm);
                fn_80088100((f32*)mm);
                fn_8008832C((f32*)qb);
                fn_80087F84((f32*)qb, (f32*)mm, (f32*)qb);
                qb[3].v = lbl_80279130.v * EF32(s, 0x30);
            }
            fn_80087F84((f32*)qa, (f32*)mm, (f32*)qa);
            fn_80087BFC((f32*)qa, (f32*)qa);
            a = qa[1].v;
            v = (s32)EU32(lbl_802770E0.v, 0x1BC);
            {
                u32 sg = (u32)(v >> 31);

                av = (s32)(((u32)v ^ sg) - sg);
            }
            if (ES16(e, 0x5C) == 0 && av < 0x1000 && fn_8007A6F4(a) > lbl_80279208.v) {
                if (a < zero) {
                    a = lbl_80279120.v * (lbl_80279184.v - a);
                } else {
                    a = lbl_80279120.v * (lbl_8027918C.v - a);
                }
            } else if (a > lbl_80279210.v) {
                a = lbl_80279210.v;
            } else if (a < lbl_80279214.v) {
                a = lbl_80279214.v;
            }
            {
                f32 x = qa[0].v * lbl_802791B0.v;

                qa[1].v = zero;
                qa[0].v = x;
            }
            fn_80087B48((f32*)qa, (f32*)qa);
            fn_8007A81C(qa, qa, qb);
            fn_80087D6C((f32*)qa, (f32*)qa, 0x78);
            qa[3].v = a;
            fn_80076330((f32*)qb, (f32*)qa);
            if (qb[0].v >= EF32(rec, 0x4)) qb[0].v = EF32(rec, 0x4);
            fn_800761C4((f32*)qa, (f32*)qb);
            fn_8007A6B0(qa, qa, DP(gf32, GADDR(lbl_8020A868) + 0x10u));
            fn_8007A67C(qa, qa, lbl_80279140.v);
            if (EU32(lbl_802770E0.v, 0x12C) & 0x40000000) {
                fn_8007A7BC(DP(gf32, s + 0x24u), qa);
            } else {
                fn_8007A638(qa, qa, DP(gf32, s + 0x24u));
                fn_8007A67C(qa, qa, lbl_80279120.v);
                fn_8007A6B0(DP(gf32, s + 0x24u), DP(gf32, s + 0x24u), qa);
            }
            break;
        }
        case 0x04: {
            /* el hueco mira hacia abajo respecto al JObj de e+0x50 cuando su +0x1C de la matriz baja de lbl_802770E4 */
            gf32* ma = FR(0x444);
            gf32* mb = FR(0x414);
            gf32* qa = FR(0x228);
            gf32* qb = FR(0x218);
            f32 k;

            PSMTXConcat(fn_80087B40(DP(HSD_JObj, EU32(e, 0x50))), DP(f32, s + 0x74u), (f32*)ma);
            PSMTXIdentity((f32*)mb);
            k = PPC_FRSP(lbl_80279118.v * (f64)EF32(e, 0x78));
            if ((f64)k < lbl_80279118.v) k = lbl_80279218.v;
            fn_800880D4((f32*)mb, k, zero, zero);
            PSMTXConcat((f32*)ma, (f32*)mb, (f32*)mb);
            if (mb[7].v < lbl_802770E4.v) {
                f32* jm = fn_80087B40(DP(HSD_JObj, EU32(s, 0xA8)));

                PSMTXIdentity((f32*)ma);
                fn_800880D4((f32*)ma, k, zero, zero);
                PSMTXConcat(jm, (f32*)ma, (f32*)ma);
                PSMTXConcat(fn_80087B40(DP(HSD_JObj, EU32(e, 0x50))), DP(f32, s + 0x74u), (f32*)mb);
                fn_8007A6FC((f32*)mb, mb);
                fn_80088100((f32*)mb);
                maybeLoadBonePosition(jm, (void*)qa);
                maybeLoadBonePosition((f32*)ma, (void*)qb);
                qb[1].v = lbl_802770E4.v;
                qa[1].v = lbl_802770E4.v;
                fn_8007A788(qa, qb, qa);
                fn_80087D6C((f32*)qa, (f32*)qa, 0x78);
                fn_80087F84((f32*)qa, (f32*)mb, (f32*)qa);
                qa[2].v = zero;
                if (qa[1].v > zero) qa[1].v = zero;
                dJointSetCharacterNoMotionDirection(DP(gf32, s + 0x24u), qa);
                fn_80076330((f32*)qa, DP(f32, s + 0x24u));
                if (qa[0].v > lbl_80279210.v) qa[0].v = lbl_80279210.v;
                qa[3].v = zero;
                fn_800761C4(DP(f32, s + 0x24u), (f32*)qa);
            } else if (EF32(s, 0x28) != zero || EF32(s, 0x2C) != zero) {
                fn_8007A788(qa, DP(gf32, GADDR(lbl_8020A868) + 0x10u), DP(gf32, s + 0x24u));
                fn_8007A7F4(qa, qa, lbl_8027921C.v);
                fn_8007A81C(DP(gf32, s + 0x24u), DP(gf32, s + 0x24u), qa);
            }
            break;
        }
        case 0x05: {
            u32 dd = GADDR(dyn);

            if ((EU32(s, 0x0) & 1) && !(EU32(e, 0x4) & 0x10000) &&
                !(EU32(dd, (u32)PPC_FCTIWZ(EF32(rec, 0xC)) * 0xA4u + 4u) & 0x90000) && !(lbl_802770E8.v & 2)) {
                if (EU32(e, 0x0) & 0x400) {
                    s16 st = ES16(e, 0x5A);
                    s16 c;

                    if (st == 1) {
                        c = ES16(e, 0x5C);
                        if (c != 0) {
                            ES16(e, 0x5C) = (s16)(c - 1);
                        } else {
                            ES16(e, 0x5C) = ES16(e, 0x62);
                            ES16(e, 0x5A) = 0;
                            EU32(e, 0x0) &= ~0x400u;
                        }
                    } else if (st == 0) {
                        c = ES16(e, 0x5C);
                        if (c != 0) {
                            ES16(e, 0x5C) = (s16)(c - 1);
                        } else {
                            f32 a = EF32(e, 0x6C);

                            EF32(e, 0x6C) = a + (EF32(e, 0x70) - a) / (f32)(s32)ES16(e, 0x5E);
                            c = (s16)(ES16(e, 0x5E) - 1);
                            ES16(e, 0x5E) = c;
                            if (c == 0) {
                                EF32(e, 0x6C) = EF32(e, 0x70);
                                ES16(e, 0x5C) = ES16(e, 0x60);
                                ES16(e, 0x5A) = (s16)(ES16(e, 0x5A) + 1);
                            }
                        }
                    } else {
                        EF32(e, 0x6C) = zero;
                    }
                    fn_80076D4C(DP(f32, s + 0x24u), EF32(e, 0x6C));
                } else {
                    u32 r = EU32(dd, 0xB4);

                    if (r != 0) {
                        fn_8007A638(FR(0x208), DP(gf32, r + 0x90u), DP(gf32, s + 0x24u));
                        fn_8007A67C(FR(0x208), FR(0x208), EF32(rec, 0x8));
                        fn_8007A6B0(DP(gf32, s + 0x24u), DP(gf32, s + 0x24u), FR(0x208));
                        EF32(e, 0x6C) = fn_80076DA4(DP(f32, s + 0x24u));
                    } else {
                        f32 a = EF32(e, 0x6C);

                        EF32(e, 0x6C) = PPC_FMADDS(-a, EF32(rec, 0x8), a);
                        fn_80076D4C(DP(f32, s + 0x24u), EF32(e, 0x6C));
                    }
                }
                break;
            }
            if (ES16(e, 0x5A) != 0) ES16(e, 0x5A) = 0;
            EF32(e, 0x6C) = fn_80076DA4(DP(f32, s + 0x24u));
            break;
        }
        case 0x06:
            if (!(EU32(s, 0x0) & 1)) break;
            if (ES16(rec, 0x2) < 0) break;
            fn_8007A7BC(FR(0x1F8), DP(gf32, RSLOT(ES16(rec, 0x2), 0x24)));
            if (zero == EF32(rec, 0x4) && zero == EF32(rec, 0x8) && zero == EF32(rec, 0xC)) {
                fn_8007A7BC(DP(gf32, s + 0x24u), FR(0x1F8));
                break;
            }
            PSMTXCopy(DP(f32, s + 0x74u), (f32*)FR(0x3E4));
            fn_80088100((f32*)FR(0x3E4));
            Set__9nlVector3Ffff(FR(0x1E8), EF32(rec, 0x4), EF32(rec, 0x8), EF32(rec, 0xC));
            fn_80021C8C((f32*)FR(0x1F8), (f32*)FR(0x1F8));
            fn_80087F84((f32*)FR(0x1E8), (f32*)FR(0x3E4), (f32*)FR(0x1E8));
            fn_8007A81C(FR(0x1F8), FR(0x1F8), FR(0x1E8));
            fn_8007A7BC(DP(gf32, s + 0x24u), FR(0x1F8));
            break;
        case 0x08: {
            /* resorte hacia +0x24/+0x34 del estado; con hueco < 0 se usa el estado del hueco |j| (|j| queda en +0x4C8) */
            u32 dd = GADDR(dyn);
            s32 cnt = 0;
            f32 k = lbl_80279120.v;
            s16 jj, c;

            if (EU32(e, 0x4) & 0x40000) break;
            jj = ES16(rec, 0x2);
            if (jj < 0) {
                s32 aj = jj < 0 ? -(s32)jj : jj;
                u32 o;

                ((gs32*)((u8*)fr + 0x4C8))->v = aj;
                o = dd + (u32)aj * 0xA4u;
                if (!(EU32(o, 0x4) & 0x40000)) {
                    f32 x = EF32(o, 0x6C);

                    cnt = 1;
                    if (x != zero) k = ES16(e, 0x5A) != 0 ? x + EF32(o, 0x70) : x + EF32(o, 0x74);
                    c = ES16(o, 0x5E);
                    if (c != 0) {
                        ES16(o, 0x5E) = (s16)(c - 1);
                        if (ES16(o, 0x5E) == 0) EU32(o, 0x0) &= ~0x1000u;
                    }
                    {
                        f32 y = EF32(s, 0x14);

                        EF32(s, 0x14) = PPC_FMADDS(lbl_80279120.v, EF32(o, 0x78) - y, y);
                    }
                }
            } else {
                f32 x = EF32(e, 0x6C);
                f32 y;

                cnt = 1;
                if (x != zero) k = x;
                y = EF32(s, 0x14);
                EF32(s, 0x14) = PPC_FMADDS(lbl_80279120.v, EF32(e, 0x78) - y, y);
            }
            if (cnt == 0) break;
            if (EU32(e, 0x0) & 0x1000) cnt++;
            c = ES16(e, 0x5E);
            if (c != 0) {
                ES16(e, 0x5E) = (s16)(c - 1);
                if (ES16(e, 0x5E) == 0) EU32(e, 0x0) &= ~0x1000u;
            }
            if (cnt > 1) {
                c = ES16(e, 0x5C);
                if (c == 0) {
                    if (ES16(rec, 0x2) >= 0) {
                        f32 a = EF32(rec, 0xC);
                        f32 r = (f32)(s32)HSD_Rand();
                        s32 x = PPC_FCTIWZ(-a + ((a + a) * r) / lbl_80279168.v);

                        ES16(e, 0x5C) = (s16)((s32)ES16(rec, 0x2) + x);
                    } else {
                        u32 o = dd + (u32)((gs32*)((u8*)fr + 0x4C8))->v * 0xA4u;

                        ES16(e, 0x5C) = (s16)(ES16(o, 0x5C) + ES16(o, 0x60));
                    }
                    ES16(e, 0x5A) = (s16)(ES16(e, 0x5A) ^ 1);
                } else {
                    ES16(e, 0x5C) = (s16)(c - 1);
                }
                fn_8007A788(FR(0xE0), DP(gf32, e + (ES16(e, 0x5A) != 0 ? 0x24u : 0x34u)), DP(gf32, s + 0x24u));
                fn_8007A7F4(FR(0xE0), FR(0xE0), k);
                fn_8007A81C(DP(gf32, s + 0x24u), DP(gf32, s + 0x24u), FR(0xE0));
            } else {
                if (ES16(e, 0x5A) != 0) ES16(e, 0x5A) = 0;
                dVector4Set(FR(0xE0), EF32(rec, 0x4), EF32(rec, 0x8), zero, EF32(rec, 0xC));
                fn_800761C4((f32*)FR(0xE0), (f32*)FR(0xE0));
                fn_8007A638(FR(0xE0), FR(0xE0), DP(gf32, s + 0x24u));
                fn_8007A67C(FR(0xE0), FR(0xE0), lbl_802791BC.v);
                fn_8007A6B0(DP(gf32, s + 0x24u), DP(gf32, s + 0x24u), FR(0xE0));
            }
            break;
        }
        case 0x0A:
            if (!(EU32(s, 0x0) & 1)) break;
            fn_8007A788(FR(0xD0), DP(gf32, GADDR(lbl_8020A868) + 0x10u), DP(gf32, s + 0x24u));
            fn_8007A7F4(FR(0xD0), FR(0xD0), lbl_80279120.v);
            fn_8007A81C(DP(gf32, s + 0x24u), DP(gf32, s + 0x24u), FR(0xD0));
            {
                f64 a = -(f64)EF32(rec, 0x4);
                f64 y = EF32(s, 0x8);
                f64 t = PPC_FMSUB(lbl_80279118.v, a, y);

                EF32(s, 0x8) = PPC_FRSP(PPC_FMADD(lbl_80279278.v, t, y));
            }
            break;
        case 0x14:
            if (!(EU32(s, 0x0) & 1)) break;
            dVector4Set(FR(0xF0), EF32(rec, 0x4), EF32(rec, 0x8), zero, EF32(rec, 0xC));
            fn_800761C4((f32*)FR(0xF0), (f32*)FR(0xF0));
            fn_8007A638(FR(0xF0), FR(0xF0), DP(gf32, s + 0x24u));
            fn_8007A67C(FR(0xF0), FR(0xF0), lbl_80279260.v);
            fn_8007A6B0(DP(gf32, s + 0x24u), DP(gf32, s + 0x24u), FR(0xF0));
            break;
        case 0x1C: {
            /* como 0x03 (mirar al objetivo) con desplazamiento lateral según el lado del jugador (chr+0x854 bit 2) */
            gf32* qa = FR(0x15C);
            gf32* qb = FR(0x14C);
            gf32* mm = FR(0x3B4);
            s32 on = 1;
            u32 tgt;
            f32 a;
            s32 v, av;

            if (mode == 0) break;
            if (!(EU32(s, 0x0) & 1)) {
                if (EU32(chr, 0x880) & 0x40) fn_8007A7BC(DP(gf32, s + 0x24u), DP(gf32, sl + 0x45Cu));
                break;
            }
            tgt = EU32(chr, 0x40);
            if (!(EU8(rec, 0x1) & 1)) {
                if (EU32(chr, 0x854) & 2) on = 0;
                Set__9nlVector3Ffff(FR(0x110), lbl_8027924C.v, zero, lbl_80279250.v);
            } else {
                if (!(EU32(chr, 0x854) & 2)) on = 0;
                Set__9nlVector3Ffff(FR(0x110), lbl_8027924C.v, zero, lbl_80279254.v);
            }
            if (!on) {
                if (PPC_FCTIWZ(EF32(rec, 0x8)) < 0) break;
                dVector4Set(qb, lbl_80279258.v, lbl_802791C8.v,
                            (EU8(rec, 0x1) & 1) ? lbl_80279268.v : lbl_80279264.v, zero);
                fn_8007A638(qa, qb, DP(gf32, s + 0x24u));
                fn_8007A67C(qa, qa, lbl_80279260.v);
                fn_8007A6B0(DP(gf32, s + 0x24u), DP(gf32, s + 0x24u), qa);
                break;
            }
            if ((EU32(GADDR(lbl_802261D8), 0x8) & 0x8000000Cu) && fn_800D0E68() != 0) tgt = 0;
            if (tgt == 0) {
                dVector4Set(qb, lbl_80279258.v, lbl_802791C8.v,
                            (EU8(rec, 0x1) & 1) ? lbl_80279134.v : lbl_8027925C.v, zero);
                fn_8007A638(qa, qb, DP(gf32, s + 0x24u));
                fn_8007A67C(qa, qa, lbl_80279260.v);
                fn_8007A6B0(DP(gf32, s + 0x24u), DP(gf32, s + 0x24u), qa);
                break;
            }
            if (!(lbl_802770E8.v & 1) && EU32(e, 0x10) != 0) {
                maybeLoadBonePosition(fn_80087B40(DP(HSD_JObj, EU32(s, 0xA8))), (void*)qa);
                maybeLoadBonePosition(fn_80087B40(DP(HSD_JObj, EU32(e, 0x10))), (void*)qb);
            } else {
                maybeLoadBonePosition(fn_80087B40(DP(HSD_JObj, EU32(s, 0xA8))), (void*)qa);
                HSD_CObjGetEyePosition(fn_8001D71C(0), (void*)qb);
            }
            fn_8007A788(qa, qb, qa);
            fn_80087D6C((f32*)qa, (f32*)qa, 0x79);
            if (ES16(rec, 0x2) >= 0) {
                f32* jm = fn_80087B40(DP(HSD_JObj, EU32(sl, (u32)(s32)ES16(rec, 0x2) * 0xB4u + 0xA8u)));

                PSMTXConcat(jm, DP(f32, s + 0x74u), (f32*)mm);
                fn_8007A6FC((f32*)mm, mm);
                fn_80088100((f32*)mm);
                fn_8008832C((f32*)qb);
                fn_80087F84((f32*)qb, (f32*)mm, (f32*)qb);
                qb[3].v = lbl_80279130.v * EF32(s, 0x30);
                fn_80075F90((f32*)qb, (f32*)mm);
                PSMTXConcat(jm, (f32*)mm, (f32*)mm);
                fn_8007A6FC((f32*)mm, mm);
                fn_80088100((f32*)mm);
            } else {
                PSMTXConcat(fn_80087B40(DP(HSD_JObj, EU32(s, 0xA8))), DP(f32, s + 0x74u), (f32*)mm);
                fn_8007A6FC((f32*)mm, mm);
                fn_80088100((f32*)mm);
                fn_8008832C((f32*)qb);
                fn_80087F84((f32*)qb, (f32*)mm, (f32*)qb);
                qb[3].v = lbl_80279130.v * EF32(s, 0x30);
            }
            dJointSetCharacterNoMotionDirection(FR(0x13C), qa);
            fn_80087F84((f32*)qa, (f32*)mm, (f32*)qa);
            dJointSetCharacterNoMotionDirection(FR(0x12C), qa);
            dJointSetCharacterNoMotionDirection(FR(0x11C), qa);
            fn_80087BFC((f32*)qa, (f32*)qa);
            a = qa[1].v;
            v = (s32)EU32(lbl_802770E0.v, 0x1BC);
            {
                u32 sg = (u32)(v >> 31);

                av = (s32)(((u32)v ^ sg) - sg);
            }
            if (ES16(e, 0x5C) == 0 && av < 0x1000 && fn_8007A6F4(a) > lbl_80279208.v) {
                if (a < zero) {
                    a = lbl_80279120.v * (lbl_80279184.v - a);
                } else {
                    a = lbl_80279120.v * (lbl_8027918C.v - a);
                }
            } else if (a > lbl_80279210.v) {
                a = lbl_80279210.v;
            } else if (a < lbl_80279214.v) {
                a = lbl_80279214.v;
            }
            {
                f32 x = qa[0].v * lbl_802791B0.v;

                qa[1].v = zero;
                qa[0].v = x;
            }
            fn_80087B48((f32*)qa, (f32*)qa);
            fn_8007A81C(qa, FR(0x110), qa);
            fn_8007A81C(qa, qa, qb);
            fn_80087D6C((f32*)qa, (f32*)qa, 0x78);
            qa[3].v = lbl_802791A4.v * a;
            fn_80076330((f32*)qb, (f32*)qa);
            if (qb[0].v >= EF32(rec, 0x4)) qb[0].v = EF32(rec, 0x4);
            fn_800761C4((f32*)qa, (f32*)qb);
            fn_8007A6B0(qa, qa, DP(gf32, GADDR(lbl_8020A868) + 0x10u));
            fn_8007A67C(qa, qa, lbl_80279140.v);
            if (EU32(lbl_802770E0.v, 0x12C) & 0x40000000) {
                fn_8007A7BC(DP(gf32, s + 0x24u), qa);
            } else {
                fn_8007A638(qa, qa, DP(gf32, s + 0x24u));
                fn_8007A67C(qa, qa, lbl_802791AC.v);
                fn_8007A6B0(DP(gf32, s + 0x24u), DP(gf32, s + 0x24u), qa);
            }
            break;
        }
        case 0x1D:
            if (!(EU32(s, 0x0) & 0x80000)) break;
            fn_8007A7BC(FR(0x1D8), DP(gf32, s + 0x24u));
            {
                f32 d = (EU32(e, 0x0) & 0x200) ? -EF32(rec, 0x4) : EF32(rec, 0x4);
                f32 x, lim;

                d = FR(0x1D8)[2].v + d;
                FR(0x1D8)[2].v = d;
                x = EF32(rec, 0x8);
                if (x == zero) x = (lbl_802791AC.v + EF32(rec, 0xC)) - d;
                FR(0x1D8)[0].v = x;
                x = FR(0x1D8)[2].v;
                FR(0x1D8)[1].v = zero;
                FR(0x1D8)[3].v = zero;
                lim = EF32(rec, 0xC);
                if (x > lim) {
                    FR(0x1D8)[2].v = lim;
                    EU32(e, 0x0) |= 0x200;
                } else if (x < -lim) {
                    FR(0x1D8)[2].v = -lim;
                    EU32(e, 0x0) &= ~0x200u;
                }
            }
            fn_8007A7BC(DP(gf32, s + 0x24u), FR(0x1D8));
            break;
        case 0x1E:
            if (ES16(rec, 0x2) < 0) break;
            dJointSetCharacterNoMotionDirection(FR(0x1BC), DP(gf32, RSLOT(ES16(rec, 0x2), 0x24)));
            dJointSetCharacterNoMotionDirection(DP(gf32, s + 0x24u), FR(0x1BC));
            break;
        case 0x2A: {
            gf32* q = FR(0x1AC);
            u32 b;

            if (ES16(rec, 0x2) < 0) break;
            dJointSetCharacterNoMotionDirection(q, DP(gf32, RSLOT(ES16(rec, 0x2), 0x24)));
            b = EU8(rec, 0x1);
            if (b == 0) {
                f32 y = q[1].v;

                if (y >= zero) {
                    f32 z = q[2].v;

                    q[0].v = q[0].v * EF32(rec, 0x4);
                    q[1].v = y * EF32(rec, 0x8);
                    q[2].v = z * EF32(rec, 0xC);
                    fn_80087D6C((f32*)q, (f32*)q, 0x78);
                } else {
                    f32 a = EF32(rec, 0x4);
                    f32 x = q[0].v;

                    q[1].v = zero;
                    q[0].v = x * a;
                    q[2].v = q[2].v * EF32(rec, 0xC);
                }
            } else if (b == 1) {
                f32 y, lim, w = zero;

                fn_80076330((f32*)q, (f32*)q);
                y = q[0].v * EF32(rec, 0x8);
                q[1].v = y;
                lim = EF32(rec, 0x4);
                if (y >= lim) {
                    w = y;
                    q[1].v = lim;
                } else if (y <= -lim) {
                    w = y;
                    q[1].v = -lim;
                }
                if (zero != w) {
                    f32 k = EF32(rec, 0x4) / PPC_FRSP(fn_8007A6F4(w));

                    if (k < EF32(rec, 0xC)) k = EF32(rec, 0xC);
                    q[0].v = q[0].v * k;
                }
                q[2].v = zero;
                fn_800761C4((f32*)q, (f32*)q);
            } else if (b == 2) {
                f32 a, k;

                fn_80076330((f32*)q, (f32*)q);
                a = PPC_FRSP(fn_8007A6F4(q[0].v));
                if (a <= EF32(rec, 0x4)) {
                    Set__9nlVector3Ffff(FR(0x19C), zero, zero, zero);
                } else {
                    Set__9nlVector3Ffff(FR(0x19C), -((a - EF32(rec, 0x4)) / lbl_8027922C.v), zero, zero);
                }
                dJointSetCharacterNoMotionDirection(DP(gf32, s + 0x4u), FR(0x19C));
                k = lbl_80279114.v - PPC_FRSP(fn_8007A6F4(q[1].v)) / lbl_80279198.v;
                if (k < lbl_80279230.v) k = lbl_80279230.v;
                {
                    f32 x = q[0].v * k;

                    q[1].v = zero;
                    q[0].v = x;
                    q[2].v = zero;
                }
                fn_800761C4((f32*)q, (f32*)q);
            }
            dJointSetCharacterNoMotionDirection(DP(gf32, s + 0x24u), q);
            break;
        }
        case 0x2B: {
            gf32* q = FR(0x18C);
            u32 b;

            if (ES16(rec, 0x2) < 0) break;
            dJointSetCharacterNoMotionDirection(q, DP(gf32, RSLOT(ES16(rec, 0x2), 0x24)));
            b = EU8(rec, 0x1);
            if (b == 0) {
                f32 y = q[1].v;
                f32 z = q[2].v;

                q[0].v = q[0].v * EF32(rec, 0x4);
                q[1].v = y * EF32(rec, 0x8);
                q[2].v = z * EF32(rec, 0xC);
            } else if (b == 1 || b == 3) {
                f32 k;

                fn_80076330((f32*)q, (f32*)q);
                k = PPC_FRSP(fn_8007A6F4(q[1].v / EF32(rec, 0x4)));
                if (k >= lbl_80279114.v) k = lbl_80279114.v;
                q[0].v = q[0].v * k;
                q[1].v = EF32(rec, 0xC);
                fn_800761C4((f32*)q, (f32*)q);
            } else if (b == 2) {
                f32 a, k, y;

                fn_80076330((f32*)q, (f32*)q);
                a = PPC_FRSP(fn_8007A6F4(q[0].v));
                if (a <= EF32(rec, 0x4)) {
                    Set__9nlVector3Ffff(DP(gf32, s + 0x4u), zero, zero, zero);
                } else {
                    Set__9nlVector3Ffff(DP(gf32, s + 0x4u), -((a - EF32(rec, 0x4)) / lbl_80279234.v), zero, zero);
                }
                k = PPC_FRSP(fn_8007A6F4(q[1].v / EF32(rec, 0x8)));
                if (k > lbl_80279238.v) k = lbl_80279238.v;
                if (k < lbl_8027923C.v) k = lbl_8027923C.v;
                y = q[1].v;
                q[0].v = q[0].v * k;
                k = PPC_FRSP(fn_8007A6F4(y)) * lbl_80279140.v;
                if (k >= lbl_80279240.v) k = lbl_80279240.v;
                q[1].v = k * EF32(rec, 0xC);
                fn_800761C4((f32*)q, (f32*)q);
            }
            dJointSetCharacterNoMotionDirection(DP(gf32, s + 0x24u), q);
            break;
        }
        case 0x2D:
            if (ES16(rec, 0x2) < 0) break;
            dJointSetCharacterNoMotionDirection(FR(0x17C), DP(gf32, sl + 0x3A8u));
            fn_80076330((f32*)FR(0x17C), (f32*)FR(0x17C));
            {
                f32 a = -(lbl_802791A0.v * FR(0x17C)[0].v);
                f32 b, c;

                FR(0x16C)[0].v = a;
                b = a / lbl_80279244.v;
                if (b >= lbl_8027919C.v) b = lbl_8027919C.v;
                if (b <= lbl_80279248.v) b = lbl_80279248.v;
                c = b / lbl_802791C0.v;
                if (c < zero) c = -c;
                Set__9nlVector3Ffff(FR(0x16C), c, b, zero);
            }
            dJointSetCharacterNoMotionDirection(DP(gf32, s + 0x4u), FR(0x16C));
            fn_800761C4((f32*)FR(0x17C), (f32*)FR(0x17C));
            break;
        case 0x0D: {
            /* seguir el ángulo (+4 = umbral; signo < 0: girado 180) del hueco de referencia con el ángulo del hueco */
            gf32* qc = FR(0xC0);
            gf32* qb = FR(0xB0);
            f32 lim = PPC_FRSP(fn_8007A6F4(EF32(rec, 0x4)));
            f32 a, d;
            u32 b;

            fn_80076330((f32*)qc, DP(f32, s + 0x24u));
            fn_80076330((f32*)qb, DP(f32, RSLOT(ES16(rec, 0x2), 0x24)));
            if (EF32(rec, 0x4) < zero) {
                a = qb[1].v - dyn77_wrap180(lbl_8027918C.v + EF32(rec, 0x8));
            } else {
                a = qb[1].v - EF32(rec, 0x8);
            }
            d = PPC_FRSP(fn_8007A6F4(dyn77_wrap180(a)));
            if (!(d <= lim)) {
                if (!(EU8(rec, 0x1) & 0x80)) break;
                fn_8007A788(qc, DP(gf32, GADDR(lbl_8020A868) + 0x10u), DP(gf32, s + 0x24u));
                fn_8007A7F4(qc, qc, lbl_80279140.v);
                fn_8007A81C(DP(gf32, s + 0x24u), DP(gf32, s + 0x24u), qc);
                break;
            }
            b = EU8(rec, 0x1) & 3;
            if (b == 2) {
                qb[0].v = qb[0].v * lbl_802791B0.v;
            } else if (b == 3 || b == 1) {
                if (b == 3) qb[0].v = qb[0].v * lbl_802791A0.v;
                d = d * (d / lim);
            }
            switch (EU8(rec, 0x1) & 0xC) {
            case 0x4: qb[0].v = qb[0].v * lbl_802791B0.v; break;
            case 0x8: qb[0].v = qb[0].v * lbl_802791A0.v; break;
            case 0xC: qb[0].v = qb[0].v * lbl_802791A4.v; break;
            }
            {
                f32 x = qb[0].v * (lbl_80279114.v - d / lim);

                b = EU8(rec, 0x1);
                if ((b & 0x10) && x > lbl_80279198.v) x = lbl_80279198.v;
                if (b & 0x20) x = x * lbl_80279140.v;
                if (!(b & 0x80)) {
                    f32 c0 = qc[0].v;

                    x = PPC_FMADDS(lbl_80279140.v, x - c0, c0);
                }
                qc[0].v = x;
                if (EF32(rec, 0x4) < zero && (EU8(rec, 0x1) & 0x40)) {
                    x = dyn77_wrap180(lbl_8027918C.v + EF32(rec, 0xC));
                } else {
                    x = EF32(rec, 0xC);
                }
                if (EU8(rec, 0x1) & 0x80) {
                    qc[1].v = x;
                } else {
                    f32 c1 = qc[1].v;

                    qc[1].v = PPC_FMADDS(lbl_80279120.v, x - c1, c1);
                }
                fn_800761C4(DP(f32, s + 0x24u), (f32*)qc);
            }
            break;
        }
        case 0x11:
            if (EU32(s, 0x0) & 1) {
                s32 on = 1;

                if (ES16(rec, 0x2) == 0) {
                    if (EU32(chr, 0x854) & 2) on = 0;
                } else {
                    if (!(EU32(chr, 0x854) & 2)) on = 0;
                }
                if (on) {
                    dVector4Set(FR(0x100), EF32(rec, 0x4), EF32(rec, 0x8), EF32(rec, 0xC), zero);
                } else if (EF32(rec, 0xC) < zero) {
                    dVector4Set(FR(0x100), lbl_8027926C.v, lbl_802791A4.v, lbl_80279270.v, zero);
                } else {
                    dVector4Set(FR(0x100), lbl_8027926C.v, lbl_802791A4.v, lbl_802791C0.v, zero);
                }
                fn_8007A638(FR(0x100), FR(0x100), DP(gf32, s + 0x24u));
                fn_8007A67C(FR(0x100), FR(0x100), lbl_80279260.v);
                fn_8007A6B0(DP(gf32, s + 0x24u), DP(gf32, s + 0x24u), FR(0x100));
            } else if (EU32(chr, 0x880) & 0x40) {
                fn_8007A7BC(DP(gf32, s + 0x24u), DP(gf32, sl + 0xEE8u));
            }
            break;
        case 0x16:
            if (EU32(s, 0x0) & 1) {
                dVector4Set(FR(0x90), EF32(rec, 0x4), EF32(rec, 0x8), zero, (f32)(s32)ES16(rec, 0x2));
                if (EU8(rec, 0x1) & 8) {
                    fn_800761C4((f32*)FR(0x90), (f32*)FR(0x90));
                } else {
                    fn_80076330((f32*)FR(0xA0), DP(f32, s + 0x24u));
                    if (EU8(rec, 0x1) & 1) FR(0xA0)[1].v = EF32(rec, 0x8);
                }
                if (EU8(rec, 0x1) & 4) {
                    if (EU8(rec, 0x1) & 8) {
                        fn_80076450(DP(f32, s + 0x24u), (f32*)FR(0x90), DP(f32, s + 0x24u), EF32(rec, 0xC));
                    } else {
                        fn_80076450((f32*)FR(0xA0), (f32*)FR(0x90), (f32*)FR(0xA0), EF32(rec, 0xC));
                    }
                } else {
                    if (ES16(e, 0x5C) != 0) {
                        EF32(e, 0x6C) = EF32(rec, 0xC);
                        ES16(e, 0x5C) = 0;
                    }
                    if (EF32(e, 0x6C) != zero) {
                        if (fn_8007655C(DP(f32, e + 0x6Cu), (f32*)FR(0x14), lbl_80279114.v) != 0) {
                            fn_8007A7BC(FR(0xA0), FR(0x90));
                        } else if (EU8(rec, 0x1) & 8) {
                            fn_80076450(DP(f32, s + 0x24u), (f32*)FR(0x90), DP(f32, s + 0x24u), FR(0x14)[0].v);
                        } else {
                            fn_80076450((f32*)FR(0xA0), (f32*)FR(0x90), (f32*)FR(0xA0), FR(0x14)[0].v);
                        }
                    }
                }
                if (!(EU8(rec, 0x1) & 8)) fn_800761C4(DP(f32, s + 0x24u), (f32*)FR(0xA0));
            } else {
                u32 b1 = EU8(rec, 0x1);

                if (!(b1 & 2)) break;
                fn_80076450(DP(f32, s + 0x24u), DP(f32, GADDR(lbl_8020A868) + 0x10u), DP(f32, s + 0x24u),
                            (b1 & 4) ? EF32(rec, 0xC) : lbl_80279120.v);
            }
            break;
        case 0x24:
            t19 = 0x18;
            n4CE = 0x7C;
            t20 = GADDR(lbl_80276958);
            n4CC = 3;
            /* fall through - sigue en 0x20 (RKO 04/11/26 20:43 — T5.80 (R): forma que reconoce -Wimplicit-fallthrough) */
        case 0x20: {
            u32 tbl = EU32(e, 0x10);
            s32 n, k, cnt;
            u32 off = 0, so;
            int hit;

            if (tbl == 0) break;
            if (!(EF32(e, 0x34) >= zero)) break;
            hit = fn_80075EE8(DP(f32, e + 0x34u), EF32(e, 0x38), EF32(e, 0x3C)) != 0;
            n = n4CE;
            cnt = n4CC;
            so = (u32)n * 0xB4u;
            {
                f32 d = hit ? 0.0f : EF32(e, 0x38) - EF32(e, 0x34);

                for (k = 0; k < cnt; k++, n++, so += 0xB4u) {
                    if ((EU32(e, 0x4) & 0x80000) && n == ES16(t20, off)) {
                        off += 2;
                        continue;
                    }
                    if (n == ES16(t20, off)) {
                        u32 x = tbl + ((u32)(s32)ES16(e, 0x66) * 0xDu + (u32)(s32)((gs16*)((u8*)fr + t19 + off))->v) * 0x30u;

                        if (hit) {
                            fn_80075F20(DP(void, MU32(m, 0x3C) + so), DP(void, x));
                        } else {
                            fn_80075CCC(DP(void, MU32(m, 0x3C) + so), DP(void, x), d);
                        }
                        off += 2;
                    }
                }
            }
            if (hit) EF32(e, 0x34) = lbl_80279200.v;
            break;
        }
        case 0x17: {
            u32 b1 = EU8(rec, 0x1);
            s32 own = (EU32(s, 0x0) & 1) != 0;

            if (!(b1 & 0x10)) {
                if (own) {
                    dVector4Set(FR(0x80), EF32(rec, 0x4), EF32(rec, 0x8), EF32(rec, 0xC), zero);
                } else if (b1 & 1) {
                    dVector4Set(FR(0x80), lbl_80279114.v, lbl_80279114.v, lbl_80279114.v, zero);
                } else {
                    break;
                }
                fn_800764E8(DP(f32, s + 0x14u), (f32*)FR(0x80), DP(f32, s + 0x14u), lbl_80279120.v);
                break;
            }
            if (EF32(e, 0x6C) == zero) break;
            if (own) {
                dVector4Set(FR(0x80), EF32(rec, 0x4), EF32(rec, 0x8), EF32(rec, 0xC), zero);
            } else {
                dVector4Set(FR(0x80), lbl_80279114.v, lbl_80279114.v, lbl_80279114.v, zero);
            }
            if (fn_8007655C(DP(f32, e + 0x6Cu), (f32*)FR(0x10), lbl_80279114.v) != 0) {
                fn_8007A7BC(DP(gf32, s + 0x14u), FR(0x80));
            } else {
                fn_800764E8(DP(f32, s + 0x14u), (f32*)FR(0x80), DP(f32, s + 0x14u), FR(0x10)[0].v);
            }
            break;
        }
        case 0x1F: {
            gf32* q = FR(0x1C8);
            f32 d, x, lim;
            u32 f;

            if (!(EU32(s, 0x0) & 0x80000)) break;
            fn_8007A7BC(q, DP(gf32, s + 0x24u));
            d = (EU32(e, 0x0) & 0x200) ? -EF32(rec, 0x4) : EF32(rec, 0x4);
            d = q[2].v + d;
            q[2].v = d;
            x = EF32(rec, 0x8);
            if (x == zero) x = (lbl_802791AC.v + EF32(rec, 0xC)) - d;
            q[0].v = x;
            x = q[2].v;
            q[3].v = zero;
            lim = EF32(rec, 0xC);
            if (x > lim) {
                q[2].v = lim;
                EU32(e, 0x0) |= 0x200;
            } else if (x < -lim) {
                q[2].v = -lim;
                EU32(e, 0x0) &= ~0x200u;
            }
            f = EU32(e, 0x0);
            {
                f32 k = (f32)(s32)ES16(rec, 0x2) / lbl_80279220.v;

                if (f & 0x2000) {
                    x = PPC_FNMSUBS(EF32(rec, 0x4), k, q[1].v);
                    q[1].v = x;
                    if (x < lbl_80279224.v) EU32(e, 0x0) = f & ~0x2000u;
                } else {
                    x = PPC_FMADDS(EF32(rec, 0x4), k, q[1].v);
                    q[1].v = x;
                    if (x > lbl_80279228.v) EU32(e, 0x0) = f | 0x2000u;
                }
            }
            fn_8007A7BC(DP(gf32, s + 0x24u), q);
            break;
        }
        case 0x18: {
            s16 n = ES16(e, 0x5C);

            if (n == 0) {
                u32 c;

                ES16(e, 0x5C) = ES16(rec, 0x2);
                for (c = 0; c < 3; c++) {
                    f32 r = (f32)(s32)HSD_Rand();
                    f32 k = lbl_80279200.v + (lbl_802791A4.v * r) / lbl_80279168.v;

                    EF32(e, 0x24 + c * 4) = PPC_FMADDS(EF32(rec, 0x4 + c * 4), k, EF32(e, 0x24 + c * 4));
                }
            } else {
                ES16(e, 0x5C) = (s16)(n - 1);
            }
            break;
        }
        case 0x19: {
            s16 j = ES16(rec, 0x2);
            u32 off;
            f32 x;

            if (j == 9) {
                off = 0x5A;
            } else if (j > 9) {
                break;
            } else if (j == 8) {
                off = 0x58;
            } else {
                off = 0;
            }
            x = dyn77_rand_range(rec);
            if (off == 0) off = ((u32)(s32)ES16(rec, 0x2) << 1) + 0x5Cu;
            x = EF32(rec, 0xC) + x;
            ES16(e, off) = (s16)PPC_FCTIWZ(x);
            break;
        }
        case 0x1A: {
            s16 j = ES16(rec, 0x2);
            f32 x;

            if (j > 4) break;
            x = dyn77_rand_range(rec);
            if (j == 4) {
                EF32(e, 0x54) = EF32(rec, 0xC) + x;
            } else {
                u32 off = ((u32)(s32)ES16(rec, 0x2) << 2) + 0x6Cu;

                EF32(e, off) = EF32(rec, 0xC) + x;
            }
            break;
        }
        case 0x1B: {
            s16 n = ES16(e, 0x5C);

            if (n == 0) {
                f32 c;

                if ((HSD_Rand() & 7) == 0) {
                    ES16(e, 0x5C) = (s16)PPC_FCTIWZ(EF32(rec, 0x4));
                } else {
                    ES16(e, 0x5C) = (s16)PPC_FCTIWZ(dyn77_rand_range(rec));
                }
                c = EF32(rec, 0xC);
                if (c < zero) {
                    dVector4Set(FR(0x70), -c, lbl_8027918C.v, zero, zero);
                } else {
                    dVector4Set(FR(0x70), c, zero, zero, zero);
                }
                fn_800761C4(DP(f32, s + 0x24u), (f32*)FR(0x70));
            } else {
                ES16(e, 0x5C) = (s16)(n - 1);
            }
            fn_800764E8(DP(f32, s + 0x24u), DP(f32, GADDR(lbl_8020A868) + 0x10u), DP(f32, s + 0x24u), lbl_80279120.v);
            break;
        }
        case 0x25:
            t19 = 0x18;
            n4CE = 0x7C;
            t20 = GADDR(lbl_80276958);
            n4CC = 3;
            /* fall through - sigue en 0x21 (RKO 04/11/26 20:43 — T5.80 (R): forma que reconoce -Wimplicit-fallthrough) */
        case 0x21: {
            u32 f4 = EU32(e, 0x4);
            u32 p7C = EU32(e, 0x7C);
            u32 tbl = EU32(e, 0x10);
            u32 off = 0, so;
            s32 n, k, cnt;

            ((gu32*)((u8*)fr + 0x4C4))->v = p7C;
            if (!(f4 & 0x80000)) break;
            if (tbl == 0) break;
            n = n4CE;
            cnt = n4CC;
            so = (u32)n * 0xB4u;
            if (f4 & 0x400000) {
                u32 base = (u32)(s32)ES16(e, 0x60) * 0xDu;

                for (k = 0; k < cnt; k++, n++, so += 0xB4u) {
                    if (n != ES16(t20, off)) continue;
                    fn_8007A638(FR(0x60), DP(gf32, tbl + (base + (u32)(s32)((gs16*)((u8*)fr + t19 + off))->v) * 0x30u),
                                DP(gf32, MU32(m, 0x3C) + so + 0x24u));
                    fn_8007A67C(FR(0x60), FR(0x60), lbl_80279120.v);
                    fn_8007A6B0(DP(gf32, MU32(m, 0x3C) + so + 0x24u), DP(gf32, MU32(m, 0x3C) + so + 0x24u), FR(0x60));
                    fn_8007A788(FR(0x60), DP(gf32, tbl + (base + (u32)(s32)((gs16*)((u8*)fr + t19 + off))->v) * 0x30u + 0x20u),
                                DP(gf32, MU32(m, 0x3C) + so + 0x14u));
                    fn_8007A7F4(FR(0x60), FR(0x60), lbl_80279120.v);
                    fn_8007A81C(DP(gf32, MU32(m, 0x3C) + so + 0x14u), DP(gf32, MU32(m, 0x3C) + so + 0x14u), FR(0x60));
                    fn_8007A788(FR(0x60), DP(gf32, tbl + (base + (u32)(s32)((gs16*)((u8*)fr + t19 + off))->v) * 0x30u + 0x10u),
                                DP(gf32, MU32(m, 0x3C) + so + 0x4u));
                    fn_8007A7F4(FR(0x60), FR(0x60), lbl_80279120.v);
                    fn_8007A81C(DP(gf32, MU32(m, 0x3C) + so + 0x4u), DP(gf32, MU32(m, 0x3C) + so + 0x4u), FR(0x60));
                    off += 2;
                    EU32(MU32(m, 0x3C), so) |= 0x1C0;
                }
                break;
            }
            if (p7C == 0 && !(f4 & 0x10000000)) break;
            {
                s16 tot = ES16(e, 0x6A);
                s16 cur5E = ES16(e, 0x5E);
                s32 v;
                f32 d;
                int hit;

                if (tot == 0) break;
                if (cur5E >= tot) break;
                ((gu32*)((u8*)fr + 0x4C0))->v = e + 0x24u;
                if (!(EF32(e, 0x24) >= zero)) break;
                d = EF32(e, 0x28) - EF32(e, 0x24);
                if (EF32(e, 0x30) < zero) {
                    v = ES16(e, 0x64);
                } else {
                    v = PPC_FCTIWZ(EF32(e, 0x30));
                    if (!(f4 & 0x10000000) && (f4 & 0x01000000) && EF32(p7C, (u32)(s32)cur5E << 4) > zero) {
                        v += ES16(e, 0x62);
                    }
                    if (v >= 0x10) v -= 0x10;
                }
                hit = fn_80075EE8(DP(f32, e + 0x24u), EF32(e, 0x28), EF32(e, 0x2C)) != 0;
                {
                    u32 base = (u32)v * 0xDu;

                    for (k = 0; k < cnt; k++, n++, so += 0xB4u) {
                        u32 x;

                        if (n != ES16(t20, off)) continue;
                        x = tbl + (base + (u32)(s32)((gs16*)((u8*)fr + t19 + off))->v) * 0x30u;
                        if (hit) {
                            fn_80075F20(DP(void, MU32(m, 0x3C) + so), DP(void, x));
                        } else {
                            fn_80075CCC(DP(void, MU32(m, 0x3C) + so), DP(void, x), d);
                        }
                        off += 2;
                    }
                }
                if (!hit) break;
                ES16(e, 0x5E) = (s16)(ES16(e, 0x5E) + 1);
                ES16(e, 0x64) = (s16)v;
                if (ES16(e, 0x5E) < ES16(e, 0x6A)) {
                    ES16(e, 0x62) = (s16)(HSD_Rand() & 3);
                    if (!(EU32(e, 0x4) & 0x10000000)) {
                        fn_8007A7BC(DP(gf32, e + 0x24u),
                                    DP(gf32, ((gu32*)((u8*)fr + 0x4C4))->v + ((u32)(s32)ES16(e, 0x5E) << 4)));
                    } else if ((s32)ES16(e, 0x6A) - (s32)ES16(e, 0x5E) == 1) {
                        EF32(e, 0x30) = zero;
                    } else if (zero == EF32(e, 0x30)) {
                        EF32(e, 0x30) = (f32)(s32)((HSD_Rand() & 3) + 0xC);
                    } else {
                        EF32(e, 0x30) = (f32)((s32)HSD_Rand() % 5);
                        if (zero != EF32(e, 0x30)) EF32(e, 0x30) = EF32(e, 0x30) + lbl_80279280.v;
                    }
                    EF32(((gu32*)((u8*)fr + 0x4C0))->v, 0x0) = zero;
                } else {
                    ES16(e, 0x6A) = 0;
                    EF32(((gu32*)((u8*)fr + 0x4C0))->v, 0x0) = lbl_80279200.v;
                    if (ES16(e, 0x68) != 0) EU32(e, 0x4) &= 0xEFF7FFFFu;
                }
            }
            break;
        }
        case 0x22: {
            u32 tbl = EU32(e, 0x10);
            u32 k;

            if (tbl == 0) break;
            if (!(EF32(e, 0x34) >= zero)) break;
            if (fn_80075EE8(DP(f32, e + 0x34u), EF32(e, 0x38), EF32(e, 0x3C)) != 0) {
                for (k = 0; (s32)k < (s32)EU8(rec, 0x1); k++) {
                    fn_80075F20(DP(void, MU32(m, 0x3C) + ((u32)(s32)ES16(rec, 0x2) + k) * 0xB4u),
                                DP(void, tbl + (k + (u32)(s32)ES16(e, 0x68) * 0xDu) * 0x30u));
                }
                EF32(e, 0x34) = lbl_80279200.v;
            } else {
                f32 d = EF32(e, 0x38) - EF32(e, 0x34);

                for (k = 0; (s32)k < (s32)EU8(rec, 0x1); k++) {
                    fn_80075CCC(DP(void, MU32(m, 0x3C) + ((u32)(s32)ES16(rec, 0x2) + k) * 0xB4u),
                                DP(void, tbl + (k + (u32)(s32)ES16(e, 0x68) * 0xDu) * 0x30u), d);
                }
            }
            break;
        }
        case 0x30:
        case 0x31: {
            /* 0x30: matrices en +0x384/+0x354 y vector en +0x50; 0x31: +0x324/+0x2F4 y +0x40. fn_8007A6FC traspone en la
             * primera la segunda, que el asm no escribe antes (se lee lo que haya en el marco) */
            gf32* ma = op == 0x30 ? FR(0x384) : FR(0x324);
            gf32* mb = op == 0x30 ? FR(0x354) : FR(0x2F4);
            gf32* q = op == 0x30 ? FR(0x50) : FR(0x40);
            f32 y;

            PSMTXConcat(fn_80087B40(DP(HSD_JObj, EU32(e, 0x50))), DP(f32, s + 0x74u), (f32*)ma);
            fn_80088100((f32*)ma);
            fn_8007A6FC((f32*)ma, mb);
            fn_80087F84((f32*)q, (f32*)ma, DP(f32, GADDR(lbl_8020A868) + 0x10u));
            fn_8007A7F4(q, q, EF32(rec, 0xC));
            q[1].v = q[1].v + EF32(rec, 0x8);
            fn_80087F84((f32*)q, (f32*)mb, (f32*)q);
            fn_80087D6C((f32*)q, (f32*)q, 0x78);
            y = EF32(s, 0x8);
            if (op == 0x30) {
                f32 a = lbl_802791B4.v * (q[1].v - lbl_80279114.v);
                f32 b = PPC_FMSUBS(EF32(rec, 0x4), -a, y);

                EF32(s, 0x8) = PPC_FRSP(PPC_FMADD(lbl_80279118.v, lbl_802791BC.v * b, y));
            } else if (q[1].v < zero) {
                f32 a = lbl_802791B8.v * q[1].v;
                f32 b = PPC_FMSUBS(EF32(rec, 0x4), -a, y);

                EF32(s, 0x8) = PPC_FRSP(PPC_FMADD(lbl_80279118.v, lbl_802791BC.v * b, y));
            } else {
                EF32(s, 0x8) = PPC_FRSP(PPC_FMADD(lbl_80279118.v, lbl_802791BC.v * -y, y));
            }
            break;
        }
        case 0x40:
            EF32(s, 0x4) = PPC_FRSP(dyn77_4x(rec, sl, f30, f31));
            break;
        case 0x41:
            EF32(s, 0x8) = PPC_FRSP(-dyn77_4x(rec, sl, f30, f31));
            break;
        case 0x42:
            EF32(s, 0xC) = PPC_FRSP(-dyn77_4x(rec, sl, f30, f31));
            break;
        case 0x80:
            EF32(s, 0x4) = PPC_FRSP(lbl_80279160.v * (f64)(FR(0x278)[0].v * EF32(rec, 0x4)));
            break;
        case 0x81:
            EF32(s, 0x8) = PPC_FRSP(-(lbl_80279160.v * (f64)(FR(0x278)[0].v * EF32(rec, 0x4))));
            break;
        case 0x82:
            EF32(s, 0xC) = PPC_FRSP(-(lbl_80279160.v * (f64)(FR(0x278)[0].v * EF32(rec, 0x4))));
            break;
        case 0x83:
            EF32(s, 0x4) = dyn77_clamp_lim(FR(0x278)[0].v, rec);
            break;
        case 0x84:
            EF32(s, 0x8) = -dyn77_clamp_lim(FR(0x278)[0].v, rec);
            break;
        case 0x85:
            EF32(s, 0xC) = -dyn77_clamp_lim(FR(0x278)[0].v, rec);
            break;
        case 0x90: {
            /* giro del hueco a partir de los ángulos del hueco de referencia (q278); con el bit 0x80, compuesto con la
             * orientación de reposo guardada en e+0x3C/+0x40 sobre la matriz del hueco (+0x74) */
            gf32* q30 = FR(0x30);
            gf32* q20 = FR(0x20);
            f32 k28, k29, k27, x, y;

            if ((EU8(rec, 0x1) & 0x80) && !(EU32(e, 0x4) & 0x00200000)) {
                fn_80087EEC((f32*)q20, DP(f32, s + 0x74u), DP(f32, GADDR(lbl_8020A868) + 0x10u));
                fn_80076330((f32*)q20, (f32*)q20);
                EF32(e, 0x3C) = q20[0].v;
                EF32(e, 0x40) = q20[1].v;
                EU32(e, 0x4) |= 0x00200000;
            }
            switch (EU8(rec, 0x1) & 0xC) {
            case 0x4: k28 = lbl_802791B0.v * FR(0x278)[0].v; break;
            case 0x8: k28 = lbl_802791A0.v * FR(0x278)[0].v; break;
            case 0xC: k28 = lbl_802791A4.v * FR(0x278)[0].v; break;
            default: k28 = FR(0x278)[0].v; break;
            }
            fn_80076330((f32*)q30, DP(f32, s + 0x24u));
            switch (EU8(rec, 0x1) & 0x70) {
            case 0x00:
                x = FR(0x278)[1].v;
                if (x < zero) {
                    y = x < lbl_80279284.v ? lbl_8027918C.v + x : -x;
                    q30[1].v = -EF32(rec, 0x8);
                } else {
                    y = x > lbl_80279198.v ? lbl_8027918C.v - x : x;
                    q30[1].v = EF32(rec, 0x8);
                }
                q30[0].v = (y / lbl_80279198.v) * (k28 * EF32(rec, 0x4));
                break;
            case 0x10:
                x = PPC_FRSP(fn_8007A6F4(EF32(sl, (u32)(s32)ES16(rec, 0x2) * 0xB4u + 0x30u)));
                if (x > lbl_80279198.v) x = lbl_8027918C.v - x;
                k29 = lbl_8027919C.v - x / lbl_80279198.v;
                x = PPC_FRSP(fn_8007A6F4(EF32(rec, 0xC)));
                k27 = x > lbl_8027918C.v ? lbl_80279288.v + x : x;
                y = PPC_FRSP(fn_8007A6F4(FR(0x278)[1].v));
                if (y > lbl_80279198.v) {
                    if (EF32(rec, 0xC) >= zero) {
                        k27 = lbl_8027918C.v + k27;
                        if (k27 > lbl_8027918C.v) k27 = k27 - lbl_80279188.v;
                    }
                    q30[1].v = k27;
                    x = (lbl_8027918C.v - y) / lbl_80279198.v;
                    q30[0].v = (lbl_80279114.v - x) * (k29 * (k28 * EF32(rec, 0x8)));
                } else {
                    x = y / lbl_80279198.v;
                    q30[1].v = k27;
                    q30[0].v = (lbl_80279114.v - x) * (k29 * (k28 * EF32(rec, 0x4)));
                }
                break;
            case 0x20:
                x = PPC_FRSP(fn_8007A6F4(EF32(sl, (u32)(s32)ES16(rec, 0x2) * 0xB4u + 0x30u)));
                if (x > lbl_80279198.v) x = lbl_8027918C.v - x;
                k29 = lbl_8027919C.v - x / lbl_80279198.v;
                k27 = PPC_FRSP(fn_8007A6F4(EF32(rec, 0xC)));
                if (k27 > lbl_8027918C.v) k27 = lbl_80279288.v + k27;
                y = PPC_FRSP(fn_8007A6F4(FR(0x278)[1].v));
                if (y > lbl_80279198.v) {
                    f64 r;

                    if (EF32(rec, 0x8) < zero) {
                        k27 = k27 - lbl_80279198.v;
                        if (k27 < lbl_80279184.v) k27 = k27 + lbl_80279188.v;
                    } else {
                        k27 = lbl_80279198.v + k27;
                        if (k27 > lbl_8027918C.v) k27 = k27 - lbl_80279188.v;
                    }
                    q30[1].v = k27;
                    k27 = lbl_80279114.v - (lbl_8027918C.v - y) / lbl_80279198.v;
                    r = fn_8007A6F4(EF32(rec, 0x8));
                    q30[0].v = PPC_FRSP((f64)k27 * ((f64)k29 * ((f64)k28 * r)));
                } else {
                    x = y / lbl_80279198.v;
                    q30[1].v = k27;
                    q30[0].v = (lbl_80279114.v - x) * (k29 * (k28 * EF32(rec, 0x4)));
                }
                break;
            }
            if (EU8(rec, 0x1) & 0x80) {
                fn_800761C4((f32*)q30, (f32*)q30);
                fn_80075F90((f32*)q30, (f32*)FR(0x2C4));
                dVector4Set(q20, EF32(e, 0x3C), EF32(e, 0x40), zero, zero);
                fn_800761C4((f32*)q20, (f32*)q20);
                fn_80075F90((f32*)q20, (f32*)FR(0x294));
                maybeLoadBonePosition(DP(f32, s + 0x74u), (void*)q30);
                PSMTXConcat((f32*)FR(0x294), (f32*)FR(0x2C4), DP(f32, s + 0x74u));
                fn_800880E4((f32*)q30, DP(f32, s + 0x74u));
            } else {
                fn_800761C4(DP(f32, s + 0x24u), (f32*)q30);
            }
            break;
        }
        case 0xC0:
            EF32(s, 0x4) = PPC_FRSP(-(lbl_80279160.v * (f64)FR(0x268)[0].v));
            EF32(s, 0x8) = PPC_FRSP(-(lbl_80279160.v * (f64)FR(0x268)[1].v));
            break;
        case 0xC1:
            EF32(s, 0x8) = PPC_FRSP(-(lbl_80279160.v * (f64)FR(0x268)[1].v));
            EF32(s, 0xC) = PPC_FRSP(-(lbl_80279160.v * (f64)FR(0x268)[2].v));
            break;
        case 0xC2:
            EF32(s, 0x4) = PPC_FRSP(-(lbl_80279160.v * (f64)FR(0x268)[0].v));
            EF32(s, 0xC) = PPC_FRSP(-(lbl_80279160.v * (f64)FR(0x268)[2].v));
            break;
        case 0xC3:
            EF32(s, 0x4) = PPC_FRSP(-(lbl_80279160.v * (f64)FR(0x268)[0].v));
            EF32(s, 0x8) = PPC_FRSP(-(lbl_80279160.v * (f64)FR(0x268)[1].v));
            EF32(s, 0xC) = PPC_FRSP(-(lbl_80279160.v * (f64)FR(0x268)[2].v));
            break;
        default:
            return;
        }
    }
}

/* RKO (02/10/26 18:44) — T5.48: C del port de los callees hoja de fn_8007393C/fn_80077014 en esta TU, desde el asm:
 * fn_80075EE8 (avanzar un contador float y decir si ha llegado), fn_80075F20 (copiar una pose de 0x30 B al hueco),
 * fn_8007655C (restar k y devolver 1/x o 1 si se acaba), fn_800764E8 (interpolar c = a + (b − a)·k),
 * fn_80076D4C (ángulo en grados → (cos, sin, 0, 0) con la tabla de senos) y fn_80075C84 (matriz del vector por la de
 * lbl_8022342C+0x9F0). */
s32 fn_80075EE8(f32* p, f32 a, f32 b) {
    F(p, 0) = F(p, 0) + b;
    if (F(p, 0) >= a) return 1;
    return b == lbl_80279110.v ? 1 : 0;
}

void fn_80075F20(void* slot, void* x) {
    u32 d = GADDR(slot), s = GADDR(x);

    EF32(d, 0x24) = EF32(s, 0x0);
    EF32(d, 0x28) = EF32(s, 0x4);
    EF32(d, 0x2C) = EF32(s, 0x8);
    EF32(d, 0x30) = EF32(s, 0xC);
    EF32(d, 0x4) = EF32(s, 0x10);
    EF32(d, 0x8) = EF32(s, 0x14);
    EF32(d, 0xC) = EF32(s, 0x18);
    EF32(d, 0x10) = EF32(s, 0x1C);
    EF32(d, 0x14) = EF32(s, 0x20);
    EF32(d, 0x18) = EF32(s, 0x24);
    EF32(d, 0x1C) = EF32(s, 0x28);
    EF32(d, 0x20) = EF32(s, 0x2C);
    EU32(d, 0x0) |= 0x1C0;
}

s32 fn_8007655C(f32* p, f32* out, f32 k) {
    f32 x;

    F(p, 0) = F(p, 0) - k;
    x = F(p, 0);
    if (x <= lbl_80279110.v) {
        F(out, 0) = lbl_80279110.v;
        F(p, 0) = lbl_80279110.v;
        return 1;
    }
    F(out, 0) = lbl_80279114.v / x;
    return 0;
}

void fn_800764E8(f32* a, f32* b, f32* c, f32 k) {
    f32 a0 = F(a, 0);
    f32 d0 = F(b, 0) - a0;
    f32 d1 = F(b, 1) - F(a, 1);
    f32 d2 = F(b, 2) - F(a, 2);
    f32 k1 = d1 * k;
    f32 k2 = d2 * k;

    F(c, 0) = a0 + d0 * k;
    F(c, 1) = F(a, 1) + k1;
    F(c, 2) = F(a, 2) + k2;
}

void fn_80076D4C(f32* v, f32 k) {
    s32 i = (s32)((u32)PPC_FCTIWZ(lbl_802791E8.v * k) + 2u) >> 2;   /* addi en 32 bits (fctiwz satura) + srawi */

    F(v, 0) = SIN16(i + 0x1000);
    F(v, 1) = SIN16(i);
    F(v, 3) = lbl_80279110.v;
    F(v, 2) = lbl_80279110.v;
}

void fn_80075C84(f32* v, f32* mtx) {
    gf32 m[12] = {{0}};   /* lo escribe entero fn_80075F90 */

    fn_80075F90(v, (f32*)m);
    PSMTXConcat(DP(f32, GSA(0x9F0)), (f32*)m, mtx);
}

/* RKO (02/10/26 18:51) — T5.48: fn_80076450 (como fn_800764E8 con 4 componentes: c = a + (b − a)·k; las cuatro
 * diferencias se leen antes de escribir c, y a se relee para cada componente), desde el asm */
void fn_80076450(f32* a, f32* b, f32* c, f32 k) {
    f32 a0 = F(a, 0);
    f32 d0 = F(b, 0) - a0;
    f32 d1 = F(b, 1) - F(a, 1);
    f32 d2 = F(b, 2) - F(a, 2);
    f32 k0 = d0 * k;
    f32 d3 = F(b, 3) - F(a, 3);
    f32 k1 = d1 * k;
    f32 k2 = d2 * k;
    f32 k3 = d3 * k;

    F(c, 0) = a0 + k0;
    F(c, 1) = F(a, 1) + k1;
    F(c, 2) = F(a, 2) + k2;
    F(c, 3) = F(a, 3) + k3;
}

/* RKO (02/10/26 21:35) — T5.50: C del port de fn_80076330, fn_80075364, fn_800754A8 y fn_80073F1C (ángulos de la
 * dinámica de un hueco con dinámica, de fn_8007393C), desde el asm. fn_80076330 pasa un eje (x, y, z, giro) a grados con
 * MATH_atan2 (ángulo de 16 bits × 360/65536): out[1] = atan2(z, y), out[0] = atan2(√(y² + z²), x), out[2] = 0 y el giro
 * tal cual; puede llamarse con out == in y con locales del marco de fn_80077014 (memoria del host): nada de GADDR en
 * sus punteros. Los vectores de trabajo que el asm tiene en la pila (sp+0x8, sp+0x18) van en arrays a 0, como la pila
 * del intérprete de ppcdiff, porque los rellenan callees que pueden ser stubs. Comparaciones de fcmpo: bge/ble saltan
 * si no es LT/GT (también con NaN). */
extern const gf64 lbl_80279190;   /* 15.0 */
extern const gf32 lbl_802791A8;   /* 1.05 */
extern const gf32 lbl_802791EC;   /* 360/65536 (ángulo de 16 bits → grados) */
s32 MATH_atan2(f32 y, f32 x);
void fn_80088248(f32* mtx, s32 axis, f32* out);

/* resultado de MATH_atan2 (s32) en grados: el s32 pasa a float con fsubs (un redondeo) y fmuls */
static f32 dynA_deg(s32 a) { return lbl_802791EC.v * (f32)a; }

/* sqrtf en línea de MSL: frsqrte y 3 pasos de Newton en doble con fnmsub (fusionado; el NaN no cambia de signo) */
static f32 dynA_sqrt(f32 x) {
    if (x > lbl_80279110.v) {
        f64 half = lbl_802791D8.v, three = lbl_802791E0.v;
        f64 r = PPC_FRSQRTE(x);
        f64 t;
        int k;

        for (k = 0; k < 3; k++) {
            t = r * r;
            r = half * r;
            t = PPC_FMSUB(x, t, three);
            t = isnan(t) ? t : -t;
            r = r * t;
        }
        return PPC_FRSP((f64)x * r);
    }
    return x;
}

/* eje (x, y, z, giro) → (elevación, acimut, 0, giro) en grados; in[2] e in[0] se leen después de escribir out[1] */
void fn_80076330(f32* out, f32* in) {
    f32 y = F(in, 1);
    f32 r;

    F(out, 1) = dynA_deg(MATH_atan2(F(in, 2), y));
    r = F(in, 2);
    r = PPC_FMADDS(y, y, r * r);
    r = dynA_sqrt(r);
    F(out, 0) = dynA_deg(MATH_atan2(r, F(in, 0)));
    F(out, 2) = lbl_80279110.v;
    F(out, 3) = F(in, 3);
}

/* bit 0x10 del estado e: ángulo de referencia en e+0x54. Hueco +0x20 del objeto j ≥ 0: acimut (en el marco de la
 * matriz lbl_8022342C+0x9C0) de la dirección del hueco i al hueco j; j < 0: |j| grados (−360 si pasa de 180) */
void fn_80075364(u8* e, u8* slots, s32 i) {
    u32 ea = GADDR(e), sl = GADDR(slots);
    u32 f = EU32(ea, 0x4);
    u32 o = EU32(ea, 0xC);
    s16 j;

    if (!(f & 0x10)) return;
    j = ES16(o, 0x20);
    if (j < 0) {
        f32 a = PPC_FRSP(fabs((f64)j));

        if (a > lbl_8027918C.v) a = a - lbl_80279188.v;
        EF32(ea, 0x54) = a;
    } else {
        gf32 p[4] = {{0.0f}, {0.0f}, {0.0f}, {0.0f}}; /* sp+0x18 (fn_80076330 lee y escribe los 4) */
        gf32 q[3] = {{0.0f}, {0.0f}, {0.0f}};         /* sp+0x8 */
        f32 d0, d1, d2;

        maybeLoadBonePosition(dyn_slot_mtx(sl + (u32)(s32)j * 0xB4u), (void*)p);
        maybeLoadBonePosition(dyn_slot_mtx(sl + (u32)i * 0xB4u), (void*)q);
        d0 = p[0].v - q[0].v;
        d1 = p[1].v - q[1].v;
        d2 = p[2].v - q[2].v;
        p[0].v = d0;
        p[1].v = d1;
        p[2].v = d2;
        fn_80087D6C((f32*)p, (f32*)p, 0x78);
        fn_80087F84((f32*)p, DP(f32, GSA(0x9C0)), (f32*)p);
        fn_80076330((f32*)p, (f32*)p);
        EF32(ea, 0x54) = p[1].v;
    }
    EU32(ea, 0x4) &= ~0x10u;
}

/* empuje de los huecos de referencia sobre v (lbl_8022342C+0xB60). Objeto con 0x200: punto medio de los huecos de
 * los bytes bajo y alto de +0x22, y v += 0.75·(hueco i − punto medio). Con 0x2000 y +0x22 == 0: v += e+0x6C · eje Y
 * (0x79) de la matriz del hueco. s es la base de los índices (fn_8007393C pasa el hueco i ya sumado: el asm le vuelve
 * a sumar i·0xB4) */
void fn_800754A8(u8* e, u8* s, s32 i, f32* v) {
    u32 ea = GADDR(e), sa = GADDR(s), va = GADDR(v);
    u32 o = EU32(ea, 0xC);
    gf32 a[3] = {{0.0f}, {0.0f}, {0.0f}}; /* sp+0x14 (lo usan los dos bloques) */
    gf32 b[3] = {{0.0f}, {0.0f}, {0.0f}}; /* sp+0x8 */
    f32 x0, x1, x2;

    if (EU32(o, 0x0) & 0x200) {
        f32 h = lbl_80279140.v;
        f32 k;

        maybeLoadBonePosition(dyn_slot_mtx(sa + (u32)(ES16(o, 0x22) & 0xFF) * 0xB4u), (void*)a);
        maybeLoadBonePosition(dyn_slot_mtx(sa + (u32)((ES16(o, 0x22) >> 8) & 0xFF) * 0xB4u), (void*)b);
        x0 = (a[0].v + b[0].v) * h;
        x1 = (a[1].v + b[1].v) * h;
        x2 = (a[2].v + b[2].v) * h;
        a[0].v = x0;
        a[1].v = x1;
        a[2].v = x2;
        maybeLoadBonePosition(dyn_slot_mtx(sa + (u32)i * 0xB4u), (void*)b);
        k = lbl_80279130.v;
        x0 = (b[0].v - a[0].v) * k;
        x1 = (b[1].v - a[1].v) * k;
        x2 = (b[2].v - a[2].v) * k;
        a[0].v = x0;
        a[1].v = x1;
        a[2].v = x2;
        EF32(va, 0x0) = EF32(va, 0x0) + x0;
        EF32(va, 0x4) = EF32(va, 0x4) + a[1].v;
        EF32(va, 0x8) = EF32(va, 0x8) + a[2].v;
    }
    if (!(EU32(o, 0x0) & 0x2000)) return;
    if (ES16(o, 0x22) != 0) return;
    fn_80088248(dyn_slot_mtx(sa), 0x79, (f32*)a);
    {
        f32 k = EF32(ea, 0x6C);

        x0 = a[0].v * k;
        x1 = a[1].v * k;
        x2 = a[2].v * k;
        a[0].v = x0;
        a[1].v = x1;
        a[2].v = x2;
        EF32(va, 0x0) = EF32(va, 0x0) + x0;
        EF32(va, 0x4) = EF32(va, 0x4) + a[1].v;
        EF32(va, 0x8) = EF32(va, 0x8) + a[2].v;
    }
}

/* casos 0x2000/0x4000: si b[0] − a[0] ≥ 15 y a[0] < b[0], a = ángulos de pb y a[0] −= la mitad de la diferencia */
static void dynA_split(gf32* a, gf32* b, u32 pb) {
    f32 d = b[0].v - a[0].v;

    if ((f64)d < lbl_80279190.v) return;
    if (!(a[0].v < b[0].v)) return;
    b[0].v = d * lbl_80279140.v;
    fn_80076330((f32*)a, DP(f32, pb));
    a[0].v = a[0].v - b[0].v;
}

/* ángulos q = v+0x10 (elevación, acimut) del vector e+0x14 con los límites del objeto o = e+0xC (+0x1A elevación
 * máxima, +0x1C/+0x1E acimut mínimo/máximo respecto de e+0x54, s16). Con el bit 0x40 de e, e+0x5A elige el ajuste:
 * 0x200 = del hueco fijo +0x45C (q[0] = su elevación · |su acimut − e+0x54|, q[1] = su elevación; el de +0x3A8 se
 * calcula y no se usa); 0x30 = elevación de otro hueco (0xE000: 0x8000 suma, 0x2000/0x4000 reparto, si no el hueco del
 * byte bajo de o+0x22) escalada si el acimut queda a ≤ 90°; 0x1800 acerca el acimut un 10 % a e+0x54 (0x800) o a su
 * opuesto. Si algo cambia (n ≠ 0), e+0x14 = eje de q (fn_800761C4) y además: con el 0x20 de o, e+0x24 += lo que movió
 * e+0x14; sin él, e+4 |= 0x80000000. Si nada cambia, no toca e+0x14 ni e+4 (salvo los bits 0x200/0x400 del acimut).
 * e+4: 0x200/0x400 = acimut pegado al mínimo/máximo. i y flags no se usan (el asm no los lee) */
void fn_80073F1C(u8* e, u8* slots, s32 i, f32* v, u32 flags) {
    u32 ea = GADDR(e), sl = GADDR(slots);
    u32 qa = GADDR(v) + 0x10u;
    u32 o = EU32(ea, 0xC);
    gf32 a[4] = {{0.0f}, {0.0f}, {0.0f}, {0.0f}}; /* sp+0x18 */
    gf32 b[4] = {{0.0f}, {0.0f}, {0.0f}, {0.0f}}; /* sp+0x8 */
    s32 n = 0;                                    /* r29: 1 = elevación tocada, +10 = acimut acotado */
    s16 h;
    f32 d, f3;

    (void)i;
    (void)flags;
    fn_80076330(DP(f32, qa), DP(f32, ea + 0x14u));
    if (!(EU32(ea, 0x0) & 0x40)) goto azimuth;
    h = ES16(ea, 0x5A);
    if (h & 0x200) {
        fn_80076330((f32*)a, DP(f32, sl + 0x45Cu));
        fn_80076330((f32*)b, DP(f32, sl + 0x3A8u));
        d = dyn77_wrap180(a[1].v - EF32(ea, 0x54));
        n = 1;
        EF32(qa, 0x0) = a[0].v * fabsf(d);
        EF32(qa, 0x4) = a[0].v;
        goto azimuth;
    }
    if (!(h & 0x30)) goto azimuth;
    /* el asm conserva aquí una rama con n == 1 (hueco del byte bajo de o+0x22) a la que no se llega: n vale 0 */
    switch ((s32)h & 0xE000) {
    case 0x8000:
        fn_80076330((f32*)a, DP(f32, sl + 0x45Cu));
        fn_80076330((f32*)b, DP(f32, sl + 0xEE8u));
        a[0].v = a[0].v + b[0].v;
        break;
    case 0x2000:
        fn_80076330((f32*)a, DP(f32, sl + 0xAB0u));
        fn_80076330((f32*)b, DP(f32, sl + 0xCCCu));
        if (!(a[1].v < lbl_80279110.v && b[1].v > lbl_80279110.v)) dynA_split(a, b, sl + 0xCCCu);
        break;
    case 0x4000:
        fn_80076330((f32*)a, DP(f32, sl + 0xCCCu));
        fn_80076330((f32*)b, DP(f32, sl + 0xAB0u));
        if (!(b[1].v < lbl_80279110.v && a[1].v > lbl_80279110.v)) dynA_split(a, b, sl + 0xAB0u);
        break;
    default:
        fn_80076330((f32*)a, DP(f32, sl + ((u32)(ES16(o, 0x22) & 0xFF) * 0xB4u + 0x24u)));
        break;
    }
    d = dyn77_wrap180(a[1].v - EF32(ea, 0x54));
    f3 = fabsf(d);
    if (!(f3 <= lbl_80279198.v)) goto azimuth; /* cror eq, lt, eq: con NaN tampoco entra (n sigue a 0) */
    {
        s16 h2 = ES16(ea, 0x5A);
        f32 k;

        if ((h2 & 3) == 1) {
            f32 t = f3 / lbl_80279198.v;

            f3 = f3 * t;
        }
        k = lbl_80279114.v - f3 / lbl_80279198.v;
        switch (h2 & 0xC) {
        case 4:
            a[0].v = a[0].v * lbl_8027919C.v;
            break;
        case 8:
            a[0].v = a[0].v * lbl_802791A0.v;
            break;
        case 0xC:
            a[0].v = a[0].v * lbl_802791A4.v;
            break;
        default:
            a[0].v = a[0].v * lbl_802791A8.v;
            break;
        }
        n = 1;
        f3 = a[0].v * k;
    }
    {
        f32 q0 = EF32(qa, 0x0);
        f32 t = f3 - q0;
        f32 x;

        EF32(qa, 0x0) = q0 + t;
        x = EF32(qa, 0x0);
        if (x > lbl_8027918C.v) {
            EF32(qa, 0x0) = lbl_8027918C.v;
        } else if (x < lbl_80279110.v) {
            EF32(qa, 0x0) = lbl_80279110.v;
        }
    }
    if (ES16(ea, 0x5A) & 0x100) EF32(qa, 0x0) = EF32(qa, 0x0) * lbl_80279130.v;
    h = ES16(ea, 0x5A);
    if (!(h & 0x1800)) goto azimuth;
    if (h & 0x800) {
        f3 = EF32(ea, 0x54);
    } else {
        f3 = dyn77_wrap180(lbl_8027918C.v + EF32(ea, 0x54));
    }
    {
        f32 q1 = EF32(qa, 0x4);

        EF32(qa, 0x4) = PPC_FMADDS(lbl_802791AC.v, f3 - q1, q1);
    }
    goto elevation;

azimuth: /* .L_80074344: acimut q[1] relativo a e+0x54 dentro de [o+0x1C, o+0x1E] */
    {
        f32 p = EF32(ea, 0x54);
        f32 hi, lo;

        d = dyn77_wrap180(EF32(qa, 0x4) - p);
        hi = (f32)ES16(o, 0x1E);
        if (d > hi) {
            u32 f = EU32(ea, 0x4);

            if (f & 0x200) {
                d = (f32)ES16(o, 0x1C) + p;
            } else {
                EU32(ea, 0x4) = f | 0x400;
                d = hi + p;
            }
            n += 10;
        } else {
            lo = (f32)ES16(o, 0x1C);
            if (d < lo) {
                u32 f = EU32(ea, 0x4);

                if (f & 0x400) {
                    d = hi + p;
                } else {
                    EU32(ea, 0x4) = f | 0x200;
                    d = lo + p;
                }
                n += 10;
            } else {
                EU32(ea, 0x4) &= ~0x600u;
            }
        }
        if (!(ES16(ea, 0x5A) & 0x200) && n >= 10) EF32(qa, 0x4) = d;
    }

elevation: /* .L_80074480: elevación q[0] ≤ o+0x1A */
    if (!(ES16(ea, 0x5A) & 0x200)) {
        f32 lim = (f32)ES16(o, 0x1A);

        if (EF32(qa, 0x0) > lim) {
            n += 1;
            EF32(qa, 0x0) = lim;
        }
    }
    if (n == 0) return;
    if (EU32(o, 0x0) & 0x20) {
        f32 x0;

        a[0].v = EF32(ea, 0x14);
        a[1].v = EF32(ea, 0x18);
        a[2].v = EF32(ea, 0x1C);
        a[3].v = EF32(ea, 0x20);
        fn_800761C4(DP(f32, ea + 0x14u), DP(f32, qa));
        x0 = EF32(ea, 0x14) - a[0].v;
        a[0].v = x0;
        a[1].v = EF32(ea, 0x18) - a[1].v;
        a[2].v = EF32(ea, 0x1C) - a[2].v;
        EF32(ea, 0x24) = EF32(ea, 0x24) + x0;
        EF32(ea, 0x28) = EF32(ea, 0x28) + a[1].v;
        EF32(ea, 0x2C) = EF32(ea, 0x2C) + a[2].v;
    } else {
        fn_800761C4(DP(f32, ea + 0x14u), DP(f32, qa));
        EU32(ea, 0x4) |= 0x80000000u;
    }
}

/* RKO (02/10/26 21:36) — T5.50: C del port de fn_80075988, fn_80074A14 y fn_8007459C (pasos de la simulación de un hueco
 * con dinámica que llama fn_8007393C), desde el asm. e = estado del hueco (0xA4 B), s = hueco del modelo (0xB4 B),
 * o = objeto de e+0xC. Trabajan sobre el estado lbl_8022342C: matriz del padre en +0x990, su inversa de giro en +0x9C0,
 * copia en +0x9F0, vector de trabajo en +0xB60 (+0xB70 en fn_8007459C), posición del hueso en +0xBE0 y posición
 * relativa en +0xBF0. Direcciones de consola en u32 y lecturas/escrituras en el orden del asm (puede haber alias). */
extern u8 lbl_80222EB0[];         /* mandos (0x40 B cada uno; +0x24 botones del frame) */
extern const gf32 lbl_80279144;   /* -0.0625 */
extern const gf32 lbl_80279148;   /* 0.0625 */
extern const gf32 lbl_8027914C;   /* 0.175 */
extern const gf32 lbl_80279150;   /* 0.4 */
extern const gf64 lbl_80279158;   /* 10.0 */
extern const gf32 lbl_802791C4;   /* 1e-5 */
void fn_800881E4(f32* v, f32* out, f32 lo, f32 hi);
void fn_80076254(f32* out, f32* in);
u32 fn_80074C60(u32 m2, s32 idx, u32 mask, u32 excl, void* pool, u32 dyn, gu32* out);
/* RKO (03/10/26 14:45) — T5.51: un solo argumento (el original solo lee r3; seq7.c le pasaba además lbl_80228F28, que es
 * el r4 que deja el lis del cálculo de la dirección, no un argumento). Definida en model1.c. */
f32 fn_80067444(void* l);

/* posición relativa: lbl_8022342C+0xBF0 = e+0x44 − p (p = posición del hueso) */
static void dyn_rel_pos(u32 e, u32 p) {
    f32 a = EF32(e, 0x44);
    f32 p0 = EF32(p, 0x0);
    f32 p1 = EF32(p, 0x4);
    f32 p2 = EF32(p, 0x8);

    EF32(GSA(0), 0xBF0) = a - p0;
    EF32(GSA(0), 0xBF4) = EF32(e, 0x48) - p1;
    EF32(GSA(0), 0xBF8) = EF32(e, 0x4C) - p2;
}

/* RKO (03/10/26 14:45) — T5.51: el cuerpo pasa a dyn_parent_step, que comparten fn_80075988 y fn_8007568C (las dos
 * copias del DOL tienen el mismo asm, instrucción a instrucción; ver más abajo). */
static void dyn_parent_step(u8* e, u8* s, u32 chr) {
    u32 ea = GADDR(e), sa = GADDR(s);
    u32 j = EU32(ea, 0x50);
    u32 o = EU32(ea, 0xC);
    u32 g = GSA(0x990);
    u32 p = GSA(0xBE0);
    gf32 t[12];
    int r, c;

    /* matriz del padre: la del JObj de e+0x50 por la local del hueco (s+0x74), o solo la local */
    if (j != 0) {
        PSMTXConcat(fn_80087B40(DP(HSD_JObj, j)), DP(f32, sa + 0x74u), DP(f32, g));
    } else {
        PSMTXCopy(DP(f32, sa + 0x74u), DP(f32, g));
    }
    /* +0x9C0 = traspuesta del giro (la traslación se copia tal cual); +0x9F0 = copia; las dos sin traslación */
    for (r = 0; r < 3; r++) {
        for (c = 0; c < 3; c++) {
            t[r * 4 + c].v = EF32(g, (u32)(c * 4 + r) * 4u);
        }
    }
    t[3].v = EF32(g, 0xC);
    t[7].v = EF32(g, 0x1C);
    t[11].v = EF32(g, 0x2C);
    PSMTXCopy((f32*)t, DP(f32, GSA(0x9C0)));
    PSMTXCopy(DP(f32, g), DP(f32, GSA(0x9F0)));
    fn_80088100(DP(f32, g));
    fn_80088100(DP(f32, GSA(0x9C0)));
    maybeLoadBonePosition(dyn_slot_mtx(sa), DP(void, p));
    if (chr == 0 || EU32(chr, 0x40) != 0) {
        dyn_rel_pos(ea, p);
    } else {
        u32 b0 = DU32(lbl_80222EB0, 0x24);
        u32 b1;

        /* con los botones 0x60 o 0x00C00000 de los mandos 1-2 (bits del frame): posición relativa x − x (0, o NaN) */
        if ((b0 & 0x60) || ((b1 = DU32(lbl_80222EB0, 0x64)) & 0x60) || (b0 & 0x00C00000) || (b1 & 0x00C00000)) {
            f32 x;

            x = EF32(ea, 0x44);
            EF32(GSA(0), 0xBF0) = x - x;
            x = EF32(ea, 0x48);
            EF32(GSA(0), 0xBF4) = x - x;
            x = EF32(ea, 0x4C);
            EF32(GSA(0), 0xBF8) = x - x;
        } else {
            dyn_rel_pos(ea, p);
        }
    }
    if (EU32(o, 0x0) & 0x10) {
        /* +0xB60 = rel + e+0x24, +0xB70 = e+0x24 + (rel + e+0x24); e+0x24 = +0xB70 · 0.4 */
        f32 k = lbl_80279150.v;
        f32 a3 = EF32(ea, 0x24);
        f32 x0 = EF32(GSA(0), 0xBF0);
        f32 x1 = EF32(GSA(0), 0xBF4);
        f32 x2, a5, r0, y2;

        x0 = x0 + a3;
        x2 = EF32(GSA(0), 0xBF8);
        EF32(GSA(0), 0xB60) = x0;
        a3 = a3 + x0;
        a5 = EF32(ea, 0x28);
        r0 = a3 * k;
        x1 = x1 + a5;
        EF32(GSA(0), 0xB64) = x1;
        x1 = a5 + x1;
        a5 = EF32(ea, 0x2C);
        x2 = x2 + a5;
        EF32(GSA(0), 0xB70) = a3;
        EF32(GSA(0), 0xB74) = x1;
        y2 = a5 + x2;
        EF32(GSA(0), 0xB68) = x2;
        EF32(GSA(0), 0xB78) = y2;
        EF32(ea, 0x24) = r0;
        EF32(ea, 0x28) = EF32(GSA(0), 0xB74) * k;
        EF32(ea, 0x2C) = EF32(GSA(0), 0xB78) * k;
    } else {
        f32 x0 = EF32(GSA(0), 0xBF0);
        f32 x1 = EF32(GSA(0), 0xBF4);
        f32 x2 = EF32(GSA(0), 0xBF8);
        f32 x3 = EF32(GSA(0), 0xBFC);

        EF32(GSA(0), 0xB60) = x0;
        EF32(GSA(0), 0xB64) = x1;
        EF32(GSA(0), 0xB68) = x2;
        EF32(GSA(0), 0xB6C) = x3;
    }
    {
        /* escala o+0x8 · 10 (fmul en doble + frsp) */
        f32 k = PPC_FRSP(lbl_80279158.v * (f64)EF32(o, 0x8));
        f32 x0 = EF32(GSA(0), 0xB60);
        f32 x1 = EF32(GSA(0), 0xB64);
        f32 x2 = EF32(GSA(0), 0xB68);

        EF32(GSA(0), 0xB60) = x0 * k;
        EF32(GSA(0), 0xB64) = x1 * k;
        EF32(GSA(0), 0xB68) = x2 * k;
    }
}

/* RKO (03/10/26 14:45) — T5.51: fn_8007568C (0x8007568C, 0x2FC B) y fn_80075988 son dos copias idénticas del mismo
 * código (diff del asm sin direcciones ni etiquetas: solo cambia el nombre). fn_8007393C llama a la primera para el
 * péndulo del hueco padre y a la segunda en la simulación completa. */
void fn_80075988(u8* e, u8* s, u32 chr) {
    dyn_parent_step(e, s, chr);
}
void fn_8007568C(u8* e, u8* s, u32 chr) {
    dyn_parent_step(e, s, chr);
}

/* Restricción de colisión: si el modelo tiene otro enlazado (m+0x108) y el hueco el flag 0x40000000 (salvo con el chr de
 * la dinámica en 0x30000 sin 0x08000000), prueba los huecos de e+0x62 (hasta 5 s16, fin en negativo) con fn_80074C60.
 * Con el primero que choca: v = dirección del empuje (la de +0xAE0 llevada al padre, o la que salga del ángulo e+0x54
 * si el hueco no tiene 0x20000000) con módulo 3·|+0xAE0|, y e+0x4 |= 0x100; si no choca ninguno, e+0x4 &= ~0x100.
 * slots y x no se leen. */
void fn_80074A14(void* m, u8* e, u8* slots, f32* v, u32 x) {
    u32 ma = GADDR(m), ea = GADDR(e);
    u32 pool = GADDR(lbl_80228F28) + 0xA8u;
    s32 hit = 0;
    s32 k;
    /* marco del asm: +0x8 salida de fn_80074C60, +0xC vector a, +0x1C vector b (4 floats cada uno). El 4.º float de
     * cada vector no lo escribe esta función: el asm deja lo que hubiera en su pila (0 en ppcdiff); aquí, 0 */
    gf32 fr[9] = {{0}};
    gf32* a = &fr[1];
    gf32* b = &fr[5];

    (void)slots;
    (void)x;
    if (EU32(ma, 0x108) == 0) return;
    if (!(EU32(ea, 0x4) & 0x40000000)) return;
    {
        u32 fl = EU32(lbl_802770E0.v, 0x128);

        if ((fl & 0x00030000) && !(fl & 0x08000000)) return;
    }
    for (k = 0; k < 5; k++) {
        s16 idx = ES16(ea, 0x62u + (u32)k * 2u);
        f32 k3, mag;

        if (idx < 0) break;
        if (fn_80074C60(EU32(ma, 0x108), idx, 0x4000, 0, DP(void, pool), EU32(ma, 0x104), (gu32*)&fr[0]) == 0) {
            continue;
        }
        fn_80067444(DP(void, pool));
        {
            f32 x0 = EF32(GSA(0), 0xAE0);
            f32 x1 = EF32(GSA(0), 0xAE4);
            f32 x2 = EF32(GSA(0), 0xAE8);

            a[0].v = x0;
            a[1].v = x1;
            a[2].v = x2;
        }
        k3 = lbl_802791C0.v * PSVECMag((void*)a);
        fn_80087F84((f32*)b, DP(f32, GSA(0x990)), (f32*)a);
        mag = PSVECMag((void*)b);
        /* fcmpu + beq: con NaN se normaliza directamente */
        if (lbl_80279110.v == mag) {
            b[0].v = b[0].v + lbl_802791C4.v;
            mag = PSVECMag((void*)b);
        }
        {
            f32 rr = lbl_80279114.v / mag;
            f32 y0 = b[0].v, y1 = b[1].v, y2 = b[2].v;

            b[0].v = y0 * rr;
            b[1].v = y1 * rr;
            b[2].v = y2 * rr;
        }
        if (!(EU32(ea, 0x4) & 0x20000000)) {
            fn_80076254((f32*)b, (f32*)b);
            b[1].v = EF32(ea, 0x54);
            fn_800761C4((f32*)a, (f32*)b);
        }
        fn_80087F84((f32*)a, DP(f32, GSA(0x990)), (f32*)a);
        {
            f32 y0 = a[0].v * k3, y1 = a[1].v * k3, y2 = a[2].v * k3;

            a[0].v = y0;
            a[1].v = y1;
            a[2].v = y2;
        }
        EU32(ea, 0x4) |= 0x100;
        F(v, 0) = a[0].v;
        F(v, 1) = a[1].v;
        F(v, 2) = a[2].v;
        F(v, 3) = a[3].v;
        hit = 1;
        break;
    }
    if (!hit) EU32(ea, 0x4) &= ~0x100u;
}

/* Integra el vector v en la posición del hueco (e+0x14) y marca e+0x4 con 0x80000000. Con e+0x4 & 0x100 (empuje de
 * fn_80074A14), suma v tal cual. Si no, w (= v+0x10) = (v + pos)·0.5 − pos, escalado por o+0x14 (o & 0x20: con
 * velocidad e+0x24 amortiguada a 0.9) o por 0.175; con e & 0x20, w se acota a ±0.0625 (fn_800881E4). Con el tipo 1
 * del objeto, antes, e+0x14 = eje del ángulo de e+0x34 (fn_800761C4) y e+0x20 = 0. slots y chr no se leen. */
void fn_8007459C(u8* dyn, u8* slots, s32 i, f32* v, u32 chr) {
    u32 e = GADDR(dyn) + (u32)i * 0xA4u;
    u32 va = GADDR(v);
    u32 w = va + 0x10u;
    u32 o;

    (void)slots;
    (void)chr;
    {
        u32 f = EU32(e, 0x4);

        o = EU32(e, 0xC);
        EU32(e, 0x4) = f | 0x80000000u;
    }
    if ((EU32(o, 0x0) & 0xF) == 1) {
        fn_800761C4(DP(f32, e + 0x14u), DP(f32, e + 0x34u));
        EF32(e, 0x20) = lbl_80279110.v;
    }
    if (EU32(e, 0x4) & 0x100) {
        EF32(e, 0x14) = EF32(va, 0x0) + EF32(e, 0x14);
        EF32(e, 0x18) = EF32(va, 0x4) + EF32(e, 0x18);
        EF32(e, 0x1C) = EF32(va, 0x8) + EF32(e, 0x1C);
        return;
    }
    {
        f32 h = lbl_80279140.v;

        EF32(w, 0x0) = EF32(va, 0x0) + EF32(e, 0x14);
        EF32(w, 0x4) = EF32(va, 0x4) + EF32(e, 0x18);
        EF32(w, 0x8) = EF32(va, 0x8) + EF32(e, 0x1C);
        EF32(w, 0x0) = EF32(w, 0x0) * h;
        EF32(w, 0x4) = EF32(w, 0x4) * h;
        EF32(w, 0x8) = EF32(w, 0x8) * h;
        EF32(w, 0x0) = EF32(w, 0x0) - EF32(e, 0x14);
        EF32(w, 0x4) = EF32(w, 0x4) - EF32(e, 0x18);
        EF32(w, 0x8) = EF32(w, 0x8) - EF32(e, 0x1C);
    }
    if (EU32(o, 0x0) & 0x20) {
        f32 k = EF32(o, 0x14);
        f32 c;

        EF32(w, 0x0) = EF32(w, 0x0) * k;
        EF32(w, 0x4) = EF32(w, 0x4) * k;
        EF32(w, 0x8) = EF32(w, 0x8) * k;
        if (EU32(e, 0x0) & 0x20) {
            fn_800881E4(DP(f32, w), DP(f32, w), lbl_80279144.v, lbl_80279148.v);
        }
        c = lbl_80279134.v;
        EF32(e, 0x24) = EF32(e, 0x24) + EF32(w, 0x0);
        EF32(e, 0x28) = EF32(e, 0x28) + EF32(w, 0x4);
        EF32(e, 0x2C) = EF32(e, 0x2C) + EF32(w, 0x8);
        EF32(e, 0x24) = EF32(e, 0x24) * c;
        EF32(e, 0x28) = EF32(e, 0x28) * c;
        EF32(e, 0x2C) = EF32(e, 0x2C) * c;
        EF32(e, 0x14) = EF32(e, 0x14) + EF32(e, 0x24);
        EF32(e, 0x18) = EF32(e, 0x18) + EF32(e, 0x28);
        EF32(e, 0x1C) = EF32(e, 0x1C) + EF32(e, 0x2C);
    } else {
        f32 c = lbl_8027914C.v;

        EF32(w, 0x0) = EF32(w, 0x0) * c;
        EF32(w, 0x4) = EF32(w, 0x4) * c;
        EF32(w, 0x8) = EF32(w, 0x8) * c;
        if (EU32(e, 0x0) & 0x20) {
            fn_800881E4(DP(f32, w), DP(f32, w), lbl_80279144.v, lbl_80279148.v);
        }
        EF32(e, 0x14) = EF32(e, 0x14) + EF32(w, 0x0);
        EF32(e, 0x18) = EF32(e, 0x18) + EF32(w, 0x4);
        EF32(e, 0x1C) = EF32(e, 0x1C) + EF32(w, 0x8);
    }
}

/* RKO (03/10/26 14:47) — T5.51: C del port de fn_80074C60 y fn_80074D64 (prueba de colisión de un hueco con los nodos de
 * huesos dinámicos), desde el asm. Nodo (0x40 B, model1.c): +0xC enlace en la cadena de los que chocan, +0x2C/+0x30
 * flags, +0x34 nº de restricciones (s32), +0x3C sus restricciones (0x40 B cada una: +0x0 flags, +0x10 vector de empuje,
 * +0x1C módulo). pool = una DynList de lbl_80228F28: +0xC cadena de nodos que chocan (por +0xC), +0x10 cuántos.
 * Direcciones de consola en u32, como el asm. */
u32 fn_80075158(u8* r, u8* q, f32* v);
s32 fn_80074E68(u8* q, u8* r, f32* v);
s32 fn_80074D64(u8* node, u8* m2, u8* r);

/* restricción idx de m2 contra el nodo de dyn+0x124: vacía la cadena del pool y, si choca, mete en ella ese nodo (por
 * delante) y suma uno a la cuenta; *out = resultado de fn_80074D64. Devuelve la cabeza de la cadena (0 si no choca). */
u32 fn_80074C60(u32 m2, s32 idx, u32 mask, u32 excl, void* pool, u32 dyn, gu32* out) {
    u32 pa = GADDR(pool);
    u32 r, c, f;

    EU32(pa, 0x10) = 0;
    EU32(pa, 0xC) = 0;
    if (m2 == 0) return 0;
    if ((s32)EU32(m2, 0x34) <= 0) return 0;
    r = EU32(m2, 0x3C) + ((u32)idx << 6);
    if (EU32(r, 0x0) & 3) return 0;
    c = EU32(dyn, 0x124);
    f = EU32(c, 0x30);
    if (!(f & excl) && (f & mask) && (c != m2 || (EU32(c, 0x2C) & 0x40000000))) {
        EU32(c, 0xC) = 0;
        out->v = (u32)fn_80074D64(DP(u8, c), DP(u8, m2), DP(u8, r));
        /* el asm vuelve a leer *out */
        if (out->v != 0) {
            EU32(c, 0xC) = EU32(pa, 0xC);
            EU32(pa, 0xC) = c;
            EU32(pa, 0x10) = EU32(pa, 0x10) + 1;
        }
    }
    return EU32(pa, 0xC);
}

/* ¿choca la restricción r con alguna restricción activa del nodo (salvo ella misma)? r necesita el bit 4; las del nodo
 * con 0x4 van por fn_80075158 (r, q) y las con 0x200 por fn_80074E68 (q, r), con su módulo q+0x1C puesto a 0 antes.
 * La cuenta del nodo se relee en cada vuelta. m2 no se lee. */
s32 fn_80074D64(u8* node, u8* m2, u8* r) {
    u32 na = GADDR(node), ra = GADDR(r);
    u32 q = EU32(na, 0x3C);
    s32 i;

    (void)m2;
    if ((s32)EU32(na, 0x34) <= 0) return 0;
    if (!(EU32(ra, 0x0) & 4)) return 0;
    for (i = 0; i < (s32)EU32(na, 0x34); i++, q += 0x40u) {
        u32 f = EU32(q, 0x0);

        if (ra == q || (f & 3)) continue;
        if (f & 4) {
            EF32(q, 0x1C) = lbl_80279110.v;
            if (fn_80075158(DP(u8, ra), DP(u8, q), DP(f32, q + 0x10u)) != 0) return 1;
        } else if (f & 0x200) {
            EF32(q, 0x1C) = lbl_80279110.v;
            if (fn_80074E68(DP(u8, q), DP(u8, ra), DP(f32, q + 0x10u)) != 0) return 1;
        }
    }
    return 0;
}

/* RKO (03/10/26 14:47) — T5.51: C del port de fn_80076254, desde el asm. Eje (x, y, z, giro) → ángulo en grados de
 * atan2(|(y, z)|, x) en out[0], 0 en out[2] y el giro en out[3]; out[1] no se toca. Como fn_80076330: fmadds para
 * y² + z², sqrtf en línea (frsqrte + Newton) solo si es > 0 (con NaN, tal cual), y in[3] se lee tras escribir out[0] y
 * out[2] (out puede ser in). */
void fn_80076254(f32* out, f32* in) {
    f32 z = F(in, 2);
    f32 r = PPC_FMADDS(F(in, 1), F(in, 1), z * z);

    r = dynA_sqrt(r);
    F(out, 0) = dynA_deg(MATH_atan2(r, F(in, 0)));
    F(out, 2) = lbl_80279110.v;
    F(out, 3) = F(in, 3);
}

/* RKO (03/10/26 15:24) — T5.51: C del port de fn_80075158 (esfera contra esfera) y fn_80074E68 (cápsula contra esfera), las pruebas
 * de colisión entre restricciones que llama fn_80074D64, desde el asm. Restricción (0x40 B): +0x0 flags (0x800: el centro es
 * la traslación de la matriz de +0x4; si no, +0x20 por esa matriz), +0x2C radio; la cápsula va de la traslación de la matriz
 * de +0x4 (A) a la de +0xC (B). Si chocan, v = dirección del empuje (normalizada, por 1e-5 en x si es nula) por la
 * penetración, que queda en v[3], y devuelven 1. Lecturas y escrituras en el orden del asm. */
extern const gf32 lbl_802791CC;   /* 1.2 */
extern const gf64 lbl_802791D0;   /* 0.0 */
extern gf32 guest___float_nan;    /* 0x7FFFFFFF */
void PSMTXMultVec(const f32* m, const void* src, void* dst);

/* centro de la restricción q (marco del asm: 3 floats en la pila) */
static void dyn_col_center(u32 q, gf32* p) {
    if (EU32(q, 0x0) & 0x800) {
        u32 m = EU32(q, 0x4);

        p[0].v = EF32(m, 0xC);
        p[1].v = EF32(m, 0x1C);
        p[2].v = EF32(m, 0x2C);
    } else {
        p[0].v = EF32(q, 0x20);
        p[1].v = EF32(q, 0x24);
        p[2].v = EF32(q, 0x28);
        PSMTXMultVec(DP(f32, EU32(q, 0x4)), (void*)p, (void*)p);
    }
}

/* final común: v[0..2] normalizado (fdivs + fmuls; si la norma es 0, antes v[0] += 1e-5) y escalado por v[3] → 1 */
static s32 dyn_col_push(u32 va) {
    f32 mag = PSVECMag(DP(void, va));
    f32 k, w;

    /* fcmpu + beq: con NaN se normaliza directamente */
    if (lbl_80279110.v == mag) {
        EF32(va, 0x0) = EF32(va, 0x0) + lbl_802791C4.v;
        mag = PSVECMag(DP(void, va));
    }
    k = lbl_80279114.v / mag;
    EF32(va, 0x0) = EF32(va, 0x0) * k;
    EF32(va, 0x4) = EF32(va, 0x4) * k;
    EF32(va, 0x8) = EF32(va, 0x8) * k;
    w = EF32(va, 0xC);
    EF32(va, 0x0) = EF32(va, 0x0) * w;
    EF32(va, 0x4) = EF32(va, 0x4) * w;
    EF32(va, 0x8) = EF32(va, 0x8) * w;
    return 1;
}

/* esferas r y q: v = centro de r − centro de q; chocan si |v| < radio de r + radio de q (fcmpo + cror: con NaN, sí) */
u32 fn_80075158(u8* r, u8* q, f32* v) {
    u32 ra = GADDR(r), qa = GADDR(q), va = GADDR(v);
    gf32 pa[3], pb[3]; /* sp+0x18 y sp+0x8 */
    f32 rs, d;

    dyn_col_center(ra, pa);
    dyn_col_center(qa, pb);
    {
        f32 a0 = pa[0].v, b0 = pb[0].v;
        f32 r1 = EF32(ra, 0x2C), r2 = EF32(qa, 0x2C);

        rs = r1 + r2;
        EF32(va, 0x0) = a0 - b0;
    }
    EF32(va, 0x4) = pa[1].v - pb[1].v;
    EF32(va, 0x8) = pa[2].v - pb[2].v;
    d = PSVECMag(DP(void, va));
    if (d >= rs) return 0;
    EF32(va, 0xC) = rs - d;
    return (u32)dyn_col_push(va);
}

/* sqrt (doble) en línea de MSL: frsqrte y 4 pasos de Newton (fnmsub fusionado); 0 → 0; negativo o NaN → __float_nan */
static f64 dyn_col_dsqrt(f64 x) {
    if (x > lbl_802791D0.v) {
        f64 half = lbl_802791D8.v, three = lbl_802791E0.v;
        f64 r = PPC_FRSQRTE(x), u;
        int k;

        for (k = 0; k < 4; k++) {
            u = r * r;
            r = half * r;
            u = PPC_FMSUB(x, u, three);
            u = isnan(u) ? u : -u;
            r = r * u;
        }
        return x * r;
    }
    if (lbl_802791D0.v == x) return lbl_802791D0.v;
    return guest___float_nan.v;
}

/* cápsula q (segmento A → B, radio q+0x2C) contra la esfera r (centro C, radio r+0x2C): t = (D·(C − A)) / |D|² con
 * D = B − A; fuera de [−0.2, 1.2] no hay choque (con NaN, sí se sigue). E = A + D·t − C (fmadds); chocan si |E| no pasa
 * de la suma de radios (fcmpo + ble: con NaN, sí). v = E con la penetración en v[3]. */
s32 fn_80074E68(u8* q, u8* r, f32* v) {
    u32 qa = GADDR(q), ra = GADDR(r), va = GADDR(v);
    u32 ma = EU32(qa, 0x4), mb = EU32(qa, 0xC);
    gf32 c[3]; /* sp+0x14 */
    f32 ax, ay, az, bx, by, bz, dx, dy, dz, rs, t, ex, ey, ez, e2, d;

    ax = EF32(ma, 0xC);
    bx = EF32(mb, 0xC);
    ay = EF32(ma, 0x1C);
    by = EF32(mb, 0x1C);
    dx = bx - ax;
    az = EF32(ma, 0x2C);
    bz = EF32(mb, 0x2C);
    dy = by - ay;
    dz = bz - az;
    rs = EF32(qa, 0x2C);
    dyn_col_center(ra, c);
    {
        f32 cx = c[0].v, cy = c[1].v, cz = c[2].v;
        f32 dd, dot;

        dd = PPC_FMADDS(dx, dx, dy * dy);
        dd = PPC_FMADDS(dz, dz, dd);
        dot = dx * (cx - ax) + dy * (cy - ay);
        dot = dz * (cz - az) + dot;
        rs = rs + EF32(ra, 0x2C);
        t = dot / dd;
        /* fcmpo + blt / ble: fuera solo si t < −0.2 o t > 1.2 */
        if (t < lbl_802791C8.v) return 0;
        if (t > lbl_802791CC.v) return 0;
        ey = PPC_FMADDS(dy, t, ay) - cy;
        ex = PPC_FMADDS(dx, t, ax) - cx;
        ez = PPC_FMADDS(dz, t, az) - cz;
    }
    e2 = PPC_FMADDS(ex, ex, ey * ey);
    e2 = PPC_FMADDS(ez, ez, e2);
    d = PPC_FRSP(dyn_col_dsqrt(e2));
    if (d > rs) return 0;
    EF32(va, 0x0) = ex;
    EF32(va, 0x4) = ey;
    EF32(va, 0x8) = ez;
    EF32(va, 0xC) = rs - d;
    return dyn_col_push(va);
}

/* RKO (04/10/26 09:07) — T5.53: C del port de fn_80075CCC, desde el asm. Acerca los 12 parámetros del hueco a los de x en
 * 1/k: x[0..3] van al eje-giro (+0x24..+0x30) y x[4..11] a la traslación y la escala (+0x4..+0x20). Como el asm, lee x y
 * el hueco y calcula todas las diferencias (fsubs) y sus productos por 1/k (fmuls) antes de escribir; luego cada parámetro
 * += su producto (fadds), en el orden del asm, y marca el hueco sucio (0x1C0). */
extern const gf32 lbl_80279114;   /* 1.0f */
void fn_80075CCC(void* slot, void* x, f32 k) {
    static const u8 so[12] = { 0x24, 0x28, 0x2C, 0x30, 0x4, 0x8, 0xC, 0x10, 0x14, 0x18, 0x1C, 0x20 };
    u8* sl = (u8*)slot;
    gf32* v = (gf32*)x;
    f32 inv = lbl_80279114.v / k;
    f32 d[12];
    int i;

    for (i = 0; i < 12; i++) d[i] = (v[i].v - ((gf32*)(sl + so[i]))->v) * inv;
    for (i = 0; i < 12; i++) ((gf32*)(sl + so[i]))->v = ((gf32*)(sl + so[i]))->v + d[i];
    ((gu32*)sl)->v |= 0x1C0;
}

/* RKO (09/10/26 20:02) — T5.57: C del port de fn_80076DA4, desde el asm. Inversa de fn_80076D4C: el vector (cos, sin)
 * vuelve a grados con MATH_atan2(v[1], v[0]) (ángulo de 16 bits) × 360/65536; el s32 pasa a float con la resta mágica
 * 0x4330… (fsubs, un redondeo) como en dynA_deg. */
f32 fn_80076DA4(f32* v) {
    return dynA_deg(MATH_atan2(F(v, 1), F(v, 0)));
}

/* RKO (15/10/26 21:08) — T5.66: dos recorridos del estado por hueco (+0x104, 0xA4 B por hueco; huecos en +0x38) que
 * alcanza la partida con mando, desde el asm. Direcciones en u32 como el asm. */

/* a los huecos con los bits 0x1 y 0x4 en su +0x4, el bit 0x2 (cuenta releída en cada vuelta); nada sin estado */
void fn_800722A4(void* p) {
    u32 d = MU32(p, 0x104);
    s32 i;

    if (d == 0) return;
    for (i = 0; i < MS32(p, 0x38); i++) {
        u8* e = DP(u8, d + (u32)i * 0xA4u);
        u32 f = MU32(e, 0x4);

        if ((f & 1) && (f & 4)) MU32(e, 0x4) = f | 2;
    }
}

/* desde el hueco 0x6E hasta el último (cuenta leída una vez): bit 0x40000000 en el +0x4 de su estado y, salvo en los
 * huecos 0x64 y 0x9C, bit 0x1 en la palabra +0x0 del hueco del modelo (+0x3C, 0xB4 B por hueco); nada sin estado */
void fn_80072BD8(void* p) {
    u32 d = MU32(p, 0x104);
    u32 sl = MU32(p, 0x3C);
    s32 n = MS32(p, 0x38);
    s32 k;

    if (d == 0) return;
    for (k = 0x6E; k < n; k++) {
        u8* e = DP(u8, d + (u32)k * 0xA4u);

        MU32(e, 0x4) |= 0x40000000u;
        if (k != 0x64 && k != 0x9C) MU32(DP(u8, sl + (u32)k * 0xB4u), 0x0) |= 1;
    }
}
/* RKO (21/10/26 19:30) — T5.71 s2: fn_8007112C, fn_800711BC y fn_80071258, desde el asm: el paso de la dinámica de huesos de
 * un modelo sin personaje (las llaman 0x27/xx de seq10.c y la VM de efectos de code_800e657c.c; fn_8007112C, 418 llamadas
 * como stub en chr_vs_sik_cho). Como fn_80072FC8/fn_800730BC y fn_8007349C, pero sin chr: lbl_802770E4 = 0.0
 * (lbl_802770E0 no se toca), sin sorteo de variantes, sin la comprobación de fn_8004F3F0 ni la copia del flag 0x20, y con
 * fn_800716A4 en lugar de fn_8007393C. fn_8007112C recorre los huecos 0..min(n, 0x6E) (n = +0x38, leído una vez) sin
 * marcar los objetos de +0x108/+0x10C; fn_800711BC, los de 0x6E en adelante (n releído en cada vuelta) entre
 * fn_800733C0(m, 1) y fn_800733C0(m, 0). fn_80077014 recibe como «personaje» un bloque de la pila del propio asm
 * (sp+0x28, 0xA0C B) sin iniciar, del que con el modo 0 solo lee +0x854 y +0x880 en el código 0x11: aquí va a 0 (valor
 * determinista; en la consola, restos de la pila). En ppcdiff el C corre en la pila del host y ese GADDR sale por
 * «ventana (solo C)». Las aproximaciones al reposo, con las operaciones de Gekko (ppcfp.h). */
void fn_8007112C(void* p);
void fn_800711BC(void* p);
void fn_80071258(void* m, u8* dyn, u8* slots, s32 i);
void fn_800716A4(void* m, u8* dyn, u8* slots, s32 i);

/* acercar los 3 floats de a un k al punto de reposo (fsubs/fmuls/fadds; los dos últimos se releen al escribir) */
static void dyn_approach_ppc(u32 a, f32 k) {
    f32 v0 = EF32(a, 0x0);
    f32 d0 = PPC_FSUBS(lbl_8020A878[0].v, v0);
    f32 d1 = PPC_FSUBS(lbl_8020A878[1].v, EF32(a, 0x4));
    f32 d2 = PPC_FSUBS(lbl_8020A878[2].v, EF32(a, 0x8));
    f32 s0 = PPC_FMULS(d0, k);
    f32 s1 = PPC_FMULS(d1, k);
    f32 s2 = PPC_FMULS(d2, k);

    EF32(a, 0x0) = PPC_FADDS(v0, s0);
    EF32(a, 0x4) = PPC_FADDS(EF32(a, 0x4), s1);
    EF32(a, 0x8) = PPC_FADDS(EF32(a, 0x8), s2);
}

void fn_8007112C(void* p) {
    u32 dyn = MU32(p, 0x104);
    u32 slots = MU32(p, 0x3C);
    u32 e;
    s32 n, i;

    if (dyn == 0) return;
    lbl_802770E4.v = lbl_80279110.v;
    n = MS32(p, 0x38);
    if (n >= 0x6E) n = 0x6E;
    for (i = 0, e = dyn; i < n; i++, e += 0xA4) {
        if (EU32(e, 0x4) & 1) fn_80071258(p, DP(u8, dyn), DP(u8, slots), i);
    }
}

void fn_800711BC(void* p) {
    u32 dyn = MU32(p, 0x104);
    u32 slots = MU32(p, 0x3C);
    u32 e;
    s32 i;

    if (dyn == 0) return;
    lbl_802770E4.v = lbl_80279110.v;
    fn_800733C0(p, 1);
    for (i = 0x6E, e = dyn + 0x4678u; i < MS32(p, 0x38); i++, e += 0xA4) {
        if (EU32(e, 0x4) & 1) fn_80071258(p, DP(u8, dyn), DP(u8, slots), i);
    }
    fn_800733C0(p, 0);
}

void fn_80071258(void* m, u8* dyn, u8* slots, s32 i) {
    u32 d = GADDR(dyn);
    u32 e, s, o, f;

    if (d == 0) return;
    e = d + (u32)i * 0xA4u;
    o = EU32(e, 0xC);
    s = GADDR(slots) + (u32)i * 0xB4u;
    if (EU32(e, 0x4) & 0x2000) {
        fn_80088348(DP(f32, e + 0x14u));
        fn_80088348(DP(f32, s + 0x24u));
        if (EU32(e, 0x4) & 0x8000) {
            EF32(s, 0x14) = lbl_80279114.v;
            EF32(s, 0x18) = lbl_80279114.v;
            EF32(s, 0x1C) = lbl_80279114.v;
            EF32(s, 0x20) = lbl_80279110.v;
        }
        fn_80076AAC(DP(u8, e), fn_80087B40(DP(HSD_JObj, EU32(s, 0xA8))));
        if (EU32(e, 0x4) & 0x02000000) {
            u32 p = EU32(e, 0x8);

            if (p != 0) EF32(s, 0x8) = PPC_FRSP(lbl_80279118.v * (f64)EF32(p, 0x4));
        }
        EU32(e, 0x4) &= ~0x2000u;
    }
    f = EU32(e, 0x4);
    if (f & 0x8) {
        if (!(f & 0x4) && (EU32(s, 0x0) & 1) && (f & 0x1000)) {
            f32 k = lbl_80279120.v;

            dyn_approach_ppc(e + 0x14u, k);
            dyn_approach_ppc(s + 0x24u, k);
            if (dyn_at_rest(s)) {
                s16 j = ES16(e, 0x6A);

                if (j == 0 || !(EU32(d + (u32)(s32)j * 0xA4u, 0x4) & 0x1000)) EU32(e, 0x4) &= ~0x1000u;
            }
        } else {
            gu32 fake[0xA0C / 4] = {{0}};   /* sp+0x28: el «personaje» de pila (ver arriba) */

            fn_80077014(m, dyn, slots, i, GADDR((void*)fake), 0);
        }
        EU32(s, 0x0) |= 0x1C0;
    }
    if (!(EU32(s, 0x0) & 1)) return;
    f = EU32(e, 0x4);
    if (!(f & 0x4)) return;
    if (f & 0x1000) {
        f32 k = lbl_80279120.v;

        dyn_approach_ppc(e + 0x14u, k);
        dyn_approach_ppc(s + 0x24u, k);
        if (dyn_at_rest(s)) EU32(e, 0x4) &= ~0x1000u;
        return;
    }
    if (f & 0x802) {
        if (f & 0x2) {
            if (EU32(o, 0x0) & 0x03000000) fn_80088348(DP(f32, e + 0x34u));
            fn_80088364(DP(f32, e + 0x24u));
            if (EU32(o, 0x0) & 0x100) EU32(EU32(s, 0xA8), 0x14) |= 0x03800000;
        }
        fn_80076AAC(DP(u8, e), fn_80087B40(DP(HSD_JObj, EU32(s, 0xA8))));
        EU32(e, 0x4) &= ~0x802u;
    }
    if (EU32(o, 0x0) & 0x100) {
        fn_80073938(m, dyn, slots, i);
    } else {
        fn_800716A4(m, dyn, slots, i);
    }
}
/* RKO (28/10/26 18:48) — T5.75 (P4): fn_800716A4 y sus tres callees que seguían en stub (fn_80072038, fn_80071D10 y fn_8007483C), desde el
 * asm. fn_800716A4 es el paso de un hueco con dinámica de un modelo sin personaje (la llama fn_80071258, la dinámica de los modelos
 * que mueve la VM: 0x27/xx de seq10.c y la VM de efectos; con Sarutobi (30, SCON4) sus técnicas de chakra la alcanzaban 3370 veces
 * como stub en el barrido de T7.12). Es fn_8007393C sin personaje, con fn_80072038 en lugar de fn_8007568C/fn_80075988,
 * fn_80071D10 en lugar de fn_8007459C y, al final, fn_8007483C. e = estado del hueco (0xA4 B), s = hueco del modelo (0xB4 B),
 * o = objeto de e+0xC (+0 flags, +4 empuje, +8 escala del vector, +0xC escala, +0x10 umbral/tope, +0x14 factor, +0x20 hueco
 * padre s16). El vector de trabajo es lbl_8022342C+0xB60 (matrices en +0x990/+0x9C0/+0x9F0, copia de la matriz del JObj en
 * +0xA50, posición del hueso en +0xBE0 y relativa en +0xBF0). Direcciones de consola en u32 y floats con las operaciones de
 * Gekko (ppcfp.h, frA/frC/frB en el orden del asm); lecturas y escrituras en el orden del asm (puede haber alias). */
void fn_80072038(u8* e, u8* s);
void fn_80071D10(u8* dyn, u8* slots, s32 i, f32* v);
void fn_8007483C(u8* e, u8* s, f32* v);
void fn_800881A0(f32* v, f32* out, f32 lo, f32 hi);   /* code_80088130.c: acota y, z */
extern const gf32 lbl_80279138;   /* -0.03 */
extern const gf32 lbl_8027913C;   /* 0.03 */

/* matriz del padre (la del JObj de e+0x50 por la local del hueco s+0x74, o solo la local) en +0x990, su giro traspuesto en
 * +0x9C0 y copia en +0x9F0 (las dos sin traslación), posición del hueso en +0xBE0 y relativa (e+0x44 - pos) en +0xBF0; con
 * el bit 0x10 de o, +0xB60 = rel + e+0x24, +0xB70 = e+0x24 + (rel + e+0x24) y e+0x24 = +0xB70·0.4; si no, +0xB60 = rel con
 * +0xBFC; y +0xB60 · (o+8 · 10, fmul en doble + frsp). Es el dyn_parent_step de fn_80075988 con chr = 0, con fadds/fmuls. */
void fn_80072038(u8* e, u8* s) {
    u32 ea = GADDR(e), sa = GADDR(s);
    u32 j = EU32(ea, 0x50);
    u32 o = EU32(ea, 0xC);
    u32 g = GSA(0x990);
    u32 p = GSA(0xBE0);
    gf32 t[12];
    f32 r0, r1, r2, k;
    int r, c;

    if (j != 0) {
        PSMTXConcat(fn_80087B40(DP(HSD_JObj, j)), DP(f32, sa + 0x74u), DP(f32, g));
    } else {
        PSMTXCopy(DP(f32, sa + 0x74u), DP(f32, g));
    }
    for (r = 0; r < 3; r++) {
        for (c = 0; c < 3; c++) {
            t[r * 4 + c].v = EF32(g, (u32)(c * 4 + r) * 4u);
        }
    }
    t[3].v = EF32(g, 0xC);
    t[7].v = EF32(g, 0x1C);
    t[11].v = EF32(g, 0x2C);
    PSMTXCopy((f32*)t, DP(f32, GSA(0x9C0)));
    PSMTXCopy(DP(f32, g), DP(f32, GSA(0x9F0)));
    fn_80088100(DP(f32, g));
    fn_80088100(DP(f32, GSA(0x9C0)));
    maybeLoadBonePosition(dyn_slot_mtx(sa), DP(void, p));
    {
        f32 a = EF32(ea, 0x44);
        f32 p0 = EF32(p, 0x0);
        f32 p1 = EF32(p, 0x4);

        r0 = PPC_FSUBS(a, p0);
        {
            f32 p2 = EF32(p, 0x8);

            EF32(GSA(0), 0xBF0) = r0;
            r1 = PPC_FSUBS(EF32(ea, 0x48), p1);
            EF32(GSA(0), 0xBF4) = r1;
            r2 = PPC_FSUBS(EF32(ea, 0x4C), p2);
            EF32(GSA(0), 0xBF8) = r2;
        }
    }
    if (EU32(o, 0x0) & 0x10) {
        f32 a4 = EF32(ea, 0x24);
        f32 x0 = PPC_FADDS(r0, a4);
        f32 y0, z0, a5, x1, y1, a6, x2, y2;

        EF32(GSA(0), 0xB60) = x0;
        y0 = PPC_FADDS(a4, x0);
        a5 = EF32(ea, 0x28);
        z0 = PPC_FMULS(y0, lbl_80279150.v);
        x1 = PPC_FADDS(r1, a5);
        EF32(GSA(0), 0xB64) = x1;
        y1 = PPC_FADDS(a5, x1);
        a6 = EF32(ea, 0x2C);
        x2 = PPC_FADDS(r2, a6);
        EF32(GSA(0), 0xB70) = y0;
        EF32(GSA(0), 0xB74) = y1;
        y2 = PPC_FADDS(a6, x2);
        EF32(GSA(0), 0xB68) = x2;
        EF32(GSA(0), 0xB78) = y2;
        EF32(ea, 0x24) = z0;
        EF32(ea, 0x28) = PPC_FMULS(EF32(GSA(0), 0xB74), lbl_80279150.v);
        EF32(ea, 0x2C) = PPC_FMULS(EF32(GSA(0), 0xB78), lbl_80279150.v);
    } else {
        f32 w = EF32(GSA(0), 0xBFC);

        EF32(GSA(0), 0xB60) = r0;
        EF32(GSA(0), 0xB64) = r1;
        EF32(GSA(0), 0xB68) = r2;
        EF32(GSA(0), 0xB6C) = w;
    }
    k = PPC_FRSP(lbl_80279158.v * (f64)EF32(o, 0x8));
    {
        f32 x0 = EF32(GSA(0), 0xB60);
        f32 x1 = EF32(GSA(0), 0xB64);
        f32 x2 = EF32(GSA(0), 0xB68);

        EF32(GSA(0), 0xB60) = PPC_FMULS(x0, k);
        EF32(GSA(0), 0xB64) = PPC_FMULS(x1, k);
        EF32(GSA(0), 0xB68) = PPC_FMULS(x2, k);
    }
}

/* posición del hueco i: e+0x4 |= 0x80000000; con (o+0 & 0xF) = 1, el eje de e+0x34 a ángulos en e+0x14 (fn_800761C4) y
 * e+0x20 = 0. Con el bit 0x100 de e+4, e+0x14 += v[0..2] y nada más. Si no, w = v+0x10 = ((v + e+0x14)·0.5 - e+0x14) (el
 * punto medio menos la posición); con el bit 0x20 de o, w·o+0x14 (acotado a ±0.0625 con el 0x20 de e+0), e+0x24 = (e+0x24 +
 * w)·0.9 y e+0x14 += e+0x24; sin él, w·0.175 (acotado igual), e+0x14 += w y, con el 0x10 de e+0, el estado del hueco
 * (s16) e+0x60 se acerca un 1/16 a s+0x24 (en su +0x14). */
void fn_80071D10(u8* dyn, u8* slots, s32 i, f32* v) {
    u32 d = GADDR(dyn);
    u32 e = d + (u32)i * 0xA4u;
    u32 sa = GADDR(slots) + (u32)i * 0xB4u;
    u32 va = GADDR(v);
    u32 w = va + 0x10u;
    u32 o;

    o = EU32(e, 0xC);
    EU32(e, 0x4) |= 0x80000000u;
    if ((EU32(o, 0x0) & 0xF) == 1) {
        fn_800761C4(DP(f32, e + 0x14u), DP(f32, e + 0x34u));
        EF32(e, 0x20) = lbl_80279110.v;
    }
    if (EU32(e, 0x4) & 0x100) {
        EF32(e, 0x14) = PPC_FADDS(EF32(va, 0x0), EF32(e, 0x14));
        EF32(e, 0x18) = PPC_FADDS(EF32(va, 0x4), EF32(e, 0x18));
        EF32(e, 0x1C) = PPC_FADDS(EF32(va, 0x8), EF32(e, 0x1C));
        return;
    }
    EF32(w, 0x0) = PPC_FADDS(EF32(va, 0x0), EF32(e, 0x14));
    EF32(w, 0x4) = PPC_FADDS(EF32(va, 0x4), EF32(e, 0x18));
    EF32(w, 0x8) = PPC_FADDS(EF32(va, 0x8), EF32(e, 0x1C));
    EF32(w, 0x0) = PPC_FMULS(EF32(w, 0x0), lbl_80279140.v);
    EF32(w, 0x4) = PPC_FMULS(EF32(w, 0x4), lbl_80279140.v);
    EF32(w, 0x8) = PPC_FMULS(EF32(w, 0x8), lbl_80279140.v);
    EF32(w, 0x0) = PPC_FSUBS(EF32(w, 0x0), EF32(e, 0x14));
    EF32(w, 0x4) = PPC_FSUBS(EF32(w, 0x4), EF32(e, 0x18));
    EF32(w, 0x8) = PPC_FSUBS(EF32(w, 0x8), EF32(e, 0x1C));
    if (EU32(o, 0x0) & 0x20) {
        f32 k = EF32(o, 0x14);

        EF32(w, 0x0) = PPC_FMULS(EF32(w, 0x0), k);
        EF32(w, 0x4) = PPC_FMULS(EF32(w, 0x4), k);
        EF32(w, 0x8) = PPC_FMULS(EF32(w, 0x8), k);
        if (EU32(e, 0x0) & 0x20) fn_800881E4(DP(f32, w), DP(f32, w), lbl_80279144.v, lbl_80279148.v);
        EF32(e, 0x24) = PPC_FADDS(EF32(e, 0x24), EF32(w, 0x0));
        EF32(e, 0x28) = PPC_FADDS(EF32(e, 0x28), EF32(w, 0x4));
        EF32(e, 0x2C) = PPC_FADDS(EF32(e, 0x2C), EF32(w, 0x8));
        EF32(e, 0x24) = PPC_FMULS(EF32(e, 0x24), lbl_80279134.v);
        EF32(e, 0x28) = PPC_FMULS(EF32(e, 0x28), lbl_80279134.v);
        EF32(e, 0x2C) = PPC_FMULS(EF32(e, 0x2C), lbl_80279134.v);
        EF32(e, 0x14) = PPC_FADDS(EF32(e, 0x14), EF32(e, 0x24));
        EF32(e, 0x18) = PPC_FADDS(EF32(e, 0x18), EF32(e, 0x28));
        EF32(e, 0x1C) = PPC_FADDS(EF32(e, 0x1C), EF32(e, 0x2C));
        return;
    }
    EF32(w, 0x0) = PPC_FMULS(EF32(w, 0x0), lbl_8027914C.v);
    EF32(w, 0x4) = PPC_FMULS(EF32(w, 0x4), lbl_8027914C.v);
    EF32(w, 0x8) = PPC_FMULS(EF32(w, 0x8), lbl_8027914C.v);
    if (EU32(e, 0x0) & 0x20) fn_800881E4(DP(f32, w), DP(f32, w), lbl_80279144.v, lbl_80279148.v);
    EF32(e, 0x14) = PPC_FADDS(EF32(e, 0x14), EF32(w, 0x0));
    EF32(e, 0x18) = PPC_FADDS(EF32(e, 0x18), EF32(w, 0x4));
    EF32(e, 0x1C) = PPC_FADDS(EF32(e, 0x1C), EF32(w, 0x8));
    if (EU32(e, 0x0) & 0x10) {
        u32 q = d + ((u32)(s32)ES16(e, 0x60) * 0xA4u + 0x14u);
        f32 s0 = EF32(sa, 0x24), s1 = EF32(sa, 0x28), s2 = EF32(sa, 0x2C);
        f32 q0 = EF32(q, 0x0), q1 = EF32(q, 0x4);
        f32 d0 = PPC_FSUBS(s0, q0), d1, d2, q2;

        q2 = EF32(q, 0x8);
        d1 = PPC_FSUBS(s1, q1);
        q0 = EF32(q, 0x0);
        d2 = PPC_FSUBS(s2, q2);
        d0 = PPC_FMULS(d0, lbl_80279148.v);
        d1 = PPC_FMULS(d1, lbl_80279148.v);
        d2 = PPC_FMULS(d2, lbl_80279148.v);
        EF32(q, 0x0) = PPC_FADDS(q0, d0);
        EF32(q, 0x4) = PPC_FADDS(EF32(q, 0x4), d1);
        EF32(q, 0x8) = PPC_FADDS(EF32(q, 0x8), d2);
    }
}

/* con el bit 0x80 de o: J = matriz del JObj del hueco, M = J · traslación (e+0x84, 0, 0); si la y de la traslación de M o
 * la +0x1C de J son negativas (fcmpo + blt/bge: con NaN, no), con la copia de +0xA50 en lugar de J: u = pos(M) - pos(+0xA50)
 * con la y a 0, normalizado (fn_80087D6C, eje 0x78) y girado por +0x9C0 en v (fn_80087F84), y el bit 0x40 de e+4 puesto; si
 * no, ese bit quitado (solo se escribe si cambia). Sin el bit 0x80, el bit 0x40 quitado siempre. */
void fn_8007483C(u8* e, u8* s, f32* v) {
    u32 ea = GADDR(e);
    u32 o = EU32(ea, 0xC);
    gf32 M[12];
    gf32 t[3];
    gf32 u[3] = {{0.0f}, {0.0f}, {0.0f}};   /* lo escribe maybeLoadBonePosition; a 0 por si es stub (ppcdiff) */
    f32* J;
    f32 a, z;

    if (!(EU32(o, 0x0) & 0x80)) {
        EU32(ea, 0x4) &= ~0x40u;
        return;
    }
    J = dyn_slot_mtx(GADDR(s));
    PSMTXIdentity((f32*)M);
    a = EF32(ea, 0x84);
    fn_800880D4((f32*)M, a, lbl_80279110.v, lbl_80279110.v);
    PSMTXConcat(J, (f32*)M, (f32*)M);
    z = lbl_80279110.v;   /* el asm carga el mismo 0.0 con el bit 0x40 de e+4 y sin él */
    /* sp+8 = traslación de M (la pisa maybeLoadBonePosition en la rama de abajo; así también con ella en stub) */
    t[0].v = M[3].v;
    t[1].v = M[7].v;
    t[2].v = M[11].v;
    if (M[7].v < z || ((gf32*)J)[7].v < z) {
        u32 P = GSA(0xA50);
        f32 d0, d2, d1;

        PSMTXIdentity((f32*)M);
        fn_800880D4((f32*)M, a, lbl_80279110.v, lbl_80279110.v);
        PSMTXConcat(DP(f32, P), (f32*)M, (f32*)M);
        maybeLoadBonePosition(DP(f32, P), (void*)u);
        maybeLoadBonePosition((f32*)M, (void*)t);
        d0 = PPC_FSUBS(t[0].v, u[0].v);
        d2 = PPC_FSUBS(t[2].v, u[2].v);
        d1 = PPC_FSUBS(z, z);
        u[1].v = z;
        t[1].v = z;
        u[0].v = d0;
        u[1].v = d1;
        u[2].v = d2;
        fn_80087D6C((f32*)u, (f32*)u, 0x78);
        fn_80087F84(v, DP(f32, GSA(0x9C0)), (f32*)u);
        if (!(EU32(ea, 0x4) & 0x40)) EU32(ea, 0x4) |= 0x40;
    } else if (EU32(ea, 0x4) & 0x40) {
        EU32(ea, 0x4) &= ~0x40u;
    }
}

/* el paso del hueco i (ver arriba) */
void fn_800716A4(void* m, u8* dyn, u8* slots, s32 i) {
    u32 d = GADDR(dyn), sl = GADDR(slots);
    u32 s = sl + (u32)i * 0xB4u;
    u32 e = d + (u32)i * 0xA4u;
    u32 o = EU32(e, 0xC);
    u32 v = GSA(0xB60);
    /* lo escribe entero fn_80087F84; a 0 por si es un stub (la pila del asm en ppcdiff también está a 0) */
    gf32 t[3] = {{0.0f}, {0.0f}, {0.0f}};

    EU32(s, 0x0) |= 0x1C0;
    if (EU32(o, 0x0) & 0x03000000) {
        f32 k, a0, a1, a2, x0, x1, x2, r;
        s32 lt = 0;   /* r31: solo se pone con el bit 0x02000000 de o, que es cuando se lee */

        fn_80072038(DP(u8, e), DP(u8, sl + (u32)(s32)ES16(o, 0x20) * 0xB4u));
        fn_80087F84((f32*)t, DP(f32, GSA(0x990)), DP(f32, GADDR(lbl_8020A878)));
        k = EF32(o, 0xC);
        x0 = PPC_FMULS(t[0].v, k);
        x1 = PPC_FMULS(t[1].v, k);
        x2 = PPC_FMULS(t[2].v, k);
        a0 = PPC_FADDS(EF32(v, 0x0), x0);
        a1 = PPC_FADDS(EF32(v, 0x4), x1);
        a2 = PPC_FADDS(EF32(v, 0x8), x2);
        t[0].v = x0;
        t[1].v = x1;
        t[2].v = x2;
        EF32(v, 0x0) = a0;
        EF32(v, 0x4) = a1;
        EF32(v, 0x8) = a2;
        fn_80087F84(DP(f32, v), DP(f32, GSA(0x9C0)), DP(f32, v));
        fn_80087D6C(DP(f32, v), DP(f32, v), 0x78);
        fn_80088130(DP(f32, v), 2, DP(f32, v));
        EF32(s, 0x4) = PPC_FMULS(EF32(s, 0x4), lbl_80279130.v);
        EF32(s, 0x8) = PPC_FMULS(EF32(s, 0x8), lbl_80279130.v);
        EF32(s, 0xC) = PPC_FMULS(EF32(s, 0xC), lbl_80279130.v);
        {
            f32 v0 = EF32(v, 0x0), v1, v2, b0, b1, b2;

            b0 = PPC_FSUBS(v0, EF32(e, 0x34));
            v1 = EF32(v, 0x4);
            v2 = EF32(v, 0x8);
            EF32(v, 0x0) = b0;
            b1 = PPC_FSUBS(v1, EF32(e, 0x38));
            EF32(v, 0x4) = b1;
            b2 = PPC_FSUBS(v2, EF32(e, 0x3C));
            EF32(v, 0x8) = b2;
            r = EF32(o, 0x14);
            b0 = PPC_FMULS(b0, r);
            EF32(v, 0x0) = b0;
            EF32(v, 0x4) = PPC_FMULS(b1, r);
            EF32(v, 0x8) = PPC_FMULS(b2, r);
            EF32(e, 0x24) = PPC_FADDS(EF32(e, 0x24), b0);
        }
        EF32(e, 0x28) = PPC_FADDS(EF32(e, 0x28), EF32(v, 0x4));
        EF32(e, 0x2C) = PPC_FADDS(EF32(e, 0x2C), EF32(v, 0x8));
        if (EU32(o, 0x0) & 0x01000000) {
            f32 x = EF32(o, 0x10);

            /* fcmpu + beq: con NaN se llama */
            if (x != lbl_80279110.v) fn_800881A0(DP(f32, e + 0x24u), DP(f32, e + 0x24u), -x, x);
        }
        EF32(e, 0x24) = PPC_FMULS(EF32(e, 0x24), lbl_80279134.v);
        EF32(e, 0x28) = PPC_FMULS(EF32(e, 0x28), lbl_80279134.v);
        EF32(e, 0x2C) = PPC_FMULS(EF32(e, 0x2C), lbl_80279134.v);
        EF32(e, 0x34) = PPC_FADDS(EF32(e, 0x34), EF32(e, 0x24));
        EF32(e, 0x38) = PPC_FADDS(EF32(e, 0x38), EF32(e, 0x28));
        EF32(e, 0x3C) = PPC_FADDS(EF32(e, 0x3C), EF32(e, 0x2C));
        if (EU32(o, 0x0) & 0x02000000) {
            f32 az = EF32(e, 0x3C), ay = EF32(e, 0x38);

            /* fadd en doble de los dos valores absolutos; fcmpo + bge: con NaN, lt = 0 */
            lt = ((f64)fabsf(ay) + (f64)fabsf(az) < (f64)EF32(o, 0x10)) ? 1 : 0;
        }
        EF32(e, 0x24) = lbl_80279110.v;
        EF32(e, 0x34) = lbl_80279114.v;
        if ((EU32(o, 0x0) & 0x02000000) && !lt) {
            EF32(e, 0x24) = PPC_FMULS(EF32(e, 0x24), lbl_80279130.v);
            EF32(e, 0x28) = PPC_FMULS(EF32(e, 0x28), lbl_80279130.v);
            EF32(e, 0x2C) = PPC_FMULS(EF32(e, 0x2C), lbl_80279130.v);
        } else {
            /* fmadd en doble (0.1 de lbl_80279118) + frsp */
            EF32(s, 0x8) = PPC_FRSP(PPC_FMADD(lbl_80279118.v, (f64)EF32(e, 0x38), (f64)EF32(s, 0x8)));
            EF32(s, 0xC) = PPC_FRSP(PPC_FMADD(lbl_80279118.v, (f64)EF32(e, 0x3C), (f64)EF32(s, 0xC)));
            fn_800881A0(DP(f32, s + 0x4u), DP(f32, s + 0x4u), lbl_80279138.v, lbl_8027913C.v);
        }
        fn_80076AAC(DP(u8, e), dyn_slot_mtx(s));
        return;
    }
    fn_80072038(DP(u8, e), DP(u8, s));
    if (EU32(e, 0x0) & 2) {
        EF32(GSA(0), 0xB64) = PPC_FADDS(EF32(GSA(0), 0xB64), EF32(o, 0x4));
    } else {
        EF32(GSA(0), 0xB64) = PPC_FSUBS(EF32(GSA(0), 0xB64), EF32(o, 0x4));
    }
    fn_800754A8(DP(u8, e), DP(u8, s), i, DP(f32, v));
    fn_80075364(DP(u8, e), slots, i);
    fn_80074A14(m, DP(u8, e), slots, DP(f32, v), 0);
    fn_80087F84((f32*)t, DP(f32, GSA(0x990)), DP(f32, GADDR(lbl_8020A878)));
    if (EU32(e, 0x4) & 0x100) {
        f32 a0 = PPC_FADDS(EF32(v, 0x0), t[0].v);
        f32 a1 = PPC_FADDS(EF32(v, 0x4), t[1].v);
        f32 a2 = PPC_FADDS(EF32(v, 0x8), t[2].v);

        EF32(v, 0x0) = a0;
        EF32(v, 0x4) = a1;
        EF32(v, 0x8) = a2;
    } else {
        f32 k = EF32(o, 0xC);
        f32 x0 = PPC_FMULS(t[0].v, k);
        f32 x1 = PPC_FMULS(t[1].v, k);
        f32 x2 = PPC_FMULS(t[2].v, k);
        f32 a0 = PPC_FADDS(EF32(v, 0x0), x0);
        f32 a1 = PPC_FADDS(EF32(v, 0x4), x1);
        f32 a2 = PPC_FADDS(EF32(v, 0x8), x2);

        t[0].v = x0;
        t[1].v = x1;
        t[2].v = x2;
        EF32(v, 0x0) = a0;
        EF32(v, 0x4) = a1;
        EF32(v, 0x8) = a2;
    }
    fn_80087F84(DP(f32, v), DP(f32, GSA(0x9C0)), DP(f32, v));
    fn_80087D6C(DP(f32, v), DP(f32, v), 0x78);
    fn_80071D10(dyn, slots, i, DP(f32, v));
    fn_80073F1C(DP(u8, e), slots, i, DP(f32, v), 0);
    PSMTXCopy(dyn_slot_mtx(s), DP(f32, GSA(0xA50)));
    fn_80075C84(DP(f32, e + 0x14u), dyn_slot_mtx(s));
    fn_8007483C(DP(u8, e), DP(u8, s), DP(f32, v));
    {
        u32 f = EU32(e, 0x4);
        u32 q = 0;

        /* con el 0x40, el hueco s+0x24 se acerca a la mitad hacia el vector; si no, con el bit 31, hacia e+0x14 */
        if (f & 0x40) q = v;
        else if (f & 0x80000000u) q = e + 0x14u;
        if (q != 0) {
            f32 c0 = EF32(s, 0x24);
            f32 dd0 = PPC_FSUBS(EF32(q, 0x0), c0);
            f32 h0 = PPC_FMULS(dd0, lbl_80279140.v);
            f32 n0 = PPC_FADDS(c0, h0);
            f32 dd1 = PPC_FSUBS(EF32(q, 0x4), EF32(s, 0x28));
            f32 h1 = PPC_FMULS(dd1, lbl_80279140.v);
            f32 dd2 = PPC_FSUBS(EF32(q, 0x8), EF32(s, 0x2C));
            f32 h2 = PPC_FMULS(dd2, lbl_80279140.v);

            EF32(s, 0x24) = n0;
            EF32(s, 0x28) = PPC_FADDS(EF32(s, 0x28), h1);
            EF32(s, 0x2C) = PPC_FADDS(EF32(s, 0x2C), h2);
        }
    }
    PSMTXCopy(DP(f32, GSA(0xA50)), dyn_slot_mtx(s));
    fn_80076AAC(DP(u8, e), dyn_slot_mtx(s));
}

/* RKO (29/10/26 11:08) — T5.77 (P2): fn_80072D00(p, a, b) (0x27/07 de seq10.c; serie de スコアアタック), desde el asm de GNT4
 * (SCON4 no la parchea; cmpver: igual en las dos versiones): sin estado de huesos (+0x104) o con a > b (con signo),
 * nada; si no, quita el bit 0x40000000 del +0x4 del estado de los huecos a..b (0xA4 B por hueco, índice con signo; el
 * asm desenrolla de 8 en 8 con la cuenta b - a + 1 en 32 bits). */
void fn_80072D00(void* p, u32 a, u32 b);

void fn_80072D00(void* p, u32 a, u32 b) {
    u32 d = MU32(p, 0x104);
    u32 e;
    u32 n;

    if (d == 0) return;
    if ((s32)a > (s32)b) return;
    n = b + 1u - a;
    e = d + a * 0xA4u;
    do {
        MU32(DP(u8, e), 0x4) &= ~0x40000000u;
        e += 0xA4u;
    } while (--n != 0);
}
/* RKO (30/10/26 08:36) — T5.79 (P3): los manejadores del grupo 0x27 (seq10.c) que quedaban sin C del port, desde el asm; ningún guion
 * los alcanza. Estado de huesos del modelo p en +0x104 (0xA4 B por hueco; cuántos en +0x38) y huecos del modelo en +0x3C
 * (0xB4 B); direcciones en u32 (mulli/add de 32 bits), como el asm. Las firmas son las que declara seq10.c. */
struct _SEQ_TSK* SEQ_ReqLoadPrev__FPcii(char* path, int prio, int arg);   /* seq_main.c */
extern gu32 lbl_8020A898[33];     /* rutas de los guiones que carga 0x27/2E ("furu/eh_sas"…) */
void fn_800710E8(void* p, u32 a, int b);
void fn_80072258(void* p);
void fn_80072C44(void* p, u32 a, u32 b);
void fn_80072DBC(void* p);
void fn_80072DF8(void* p);
void fn_80072E34(void* p, u32 a, u32 b);
void fn_80072E94(void* p, u32 a, u32 b);
void fn_800768F8(void* p, u32 addr, u32 x, int y, s16 a, s16 b);
void fn_80076DF0(void* p, s16 a, u8 b, s16 c);
void fn_80076E40(void* p, u32 a, u8 b, f32 c);
void fn_80076E78(void* p, u32 a, u8 b, u32 addr);
void fn_80076EEC(void* p, u32 a, u8 b, u32 addr);

/* 0x27/2E: pide el guion i (1..) de la tabla lbl_8020A898 con SEQ_ReqLoadPrev(ruta, a, b); con i <= 0 (con signo),
 * nada. El asm toma el primer argumento como un número (cmpwi + slwi), no como un puntero: aquí se lee crudo (GA_RAW).
 * El asm devuelve lo que da SEQ_ReqLoadPrev (o 0), pero su único llamador no lo lee. */
void fn_800710E8(void* p, u32 a, int b) {
    s32 i = (s32)GA_RAW(p);

    if (i <= 0) return;
    SEQ_ReqLoadPrev__FPcii(DP(char, EU32(GADDR(lbl_8020A898) + (u32)i * 4u, (u32)-4)), (int)a, b);
}

/* 0x27/16 con el byte alto de la palabra siguiente != 0 (el gemelo de fn_800722A4): a los huecos con el bit 0x1 y alguno
 * de 0x4004 en su +0x4, el bit 0x2000 (cuenta releída en cada vuelta); nada sin estado */
void fn_80072258(void* p) {
    u32 d = MU32(p, 0x104);
    s32 i;

    if (d == 0) return;
    for (i = 0; i < MS32(p, 0x38); i++) {
        u32 e = d + (u32)i * 0xA4u;
        u32 f = EU32(e, 0x4);

        if ((f & 1) && (f & 0x4004)) EU32(e, 0x4) = f | 0x2000;
    }
}

/* 0x27/06: el gemelo de fn_80072D00 (0x27/07): pone el bit 0x40000000 del +0x4 del estado de los huecos a..b (con signo;
 * nada si a > b o sin estado; la cuenta, b - a + 1 en 32 bits, como el ctr del asm, que desenrolla de 8 en 8) */
void fn_80072C44(void* p, u32 a, u32 b) {
    u32 d = MU32(p, 0x104);
    u32 e;
    u32 n;

    if (d == 0) return;
    if ((s32)a > (s32)b) return;
    n = b + 1u - a;
    e = d + a * 0xA4u;
    do {
        EU32(e, 0x4) |= 0x40000000u;
        e += 0xA4u;
    } while (--n != 0);
}

/* 0x27/30 y 0x27/2F: bit 0 de la palabra +0x0 de los huecos del modelo desde el 0x6E hasta el +0x38 incluido (con signo,
 * cuenta releída en cada vuelta): lo pone (DBC) o lo quita (DF8); nada sin tabla de huecos */
void fn_80072DBC(void* p) {
    u32 s = MU32(p, 0x3C);
    s32 k;

    if (s == 0) return;
    for (s += 0x6E * 0xB4, k = 0x6E; k <= MS32(p, 0x38); k++, s += 0xB4) EU32(s, 0x0) |= 1;
}

void fn_80072DF8(void* p) {
    u32 s = MU32(p, 0x3C);
    s32 k;

    if (s == 0) return;
    for (s += 0x6E * 0xB4, k = 0x6E; k <= MS32(p, 0x38); k++, s += 0xB4) EU32(s, 0x0) &= ~1u;
}

/* 0x27/31: el mismo código que fn_80072F08 (0x27/2C) instrucción a instrucción: bit 0 de los huecos a..b de cada modelo
 * de la cadena p → +0x124 */
void fn_80072E34(void* p, u32 a, u32 b) {
    mdl_slots_bit0(p, a, b, 1);
}

/* 0x27/32: como fn_80072F68 (quita el bit 0 de los huecos a..b de cada modelo de la cadena p → +0x124), pero además pone
 * la escala del hueco (+0x24, +0x28, +0x2C) a (1, 0, 0); las constantes se leen una vez al entrar */
void fn_80072E94(void* p, u32 a, u32 b) {
    u32 off = a * 0xB4u;
    f32 one = lbl_80279114.v, zero = lbl_80279110.v;
    u32 m;

    for (m = GADDR(p); m != 0; m = EU32(m, 0x124)) {
        u32 s = EU32(m, 0x3C);
        u32 n;

        if (s == 0) continue;
        if ((s32)a > (s32)b) continue;
        s += off;
        n = b + 1u - a;
        do {
            if (s != 0) {
                EU32(s, 0x0) &= ~1u;
                EF32(s, 0x24) = one;
                EF32(s, 0x28) = zero;
                EF32(s, 0x2C) = zero;
            }
            s += 0xB4;
        } while (--n != 0);
    }
}

/* 0x27/05: fn_800766F4(p, descriptor, hueco x, 1) y, con y != 0 y estado, el bit 0x100 en la palabra +0x0 del estado del
 * hueco x. El asm lee después la traslación de la matriz de los JObj de los huecos a y b (fn_80087B40: +0xC/+0x1C/+0x2C)
 * a dos vectores de su pila que nadie usa: aquí se leen igual (volatile) para fallar donde falla la consola. */
void fn_800768F8(void* p, u32 addr, u32 x, int y, s16 a, s16 b) {
    volatile u32 sink;
    u32 d, sl, q;

    fn_800766F4((GameModel*)p, DP(u8, addr), (int)x, 1);
    if (y == 0) return;
    d = MU32(p, 0x104);
    sl = MU32(p, 0x3C);
    if (d == 0) return;
    EU32(d, x * 0xA4u) |= 0x100;
    q = GADDR(fn_80087B40(DP(HSD_JObj, EU32(sl, (u32)(s32)a * 0xB4u + 0xA8u))));
    sink = EU32(q, 0xC);
    sink = EU32(q, 0x1C);
    sink = EU32(q, 0x2C);
    q = GADDR(fn_80087B40(DP(HSD_JObj, EU32(sl, (u32)(s32)b * 0xB4u + 0xA8u))));
    sink = EU32(q, 0xC);
    sink = EU32(q, 0x1C);
    sink = EU32(q, 0x2C);
    (void)sink;
}

/* 0x27/2A: un s16 del estado del hueco a según b: 0-7 → +0x5C + 2·b, 8 → +0x58, 9 → +0x5A; otro b, nada */
void fn_80076DF0(void* p, s16 a, u8 b, s16 c) {
    u32 d = MU32(p, 0x104);
    u32 e;

    if (d == 0) return;
    e = d + (u32)(s32)a * 0xA4u;
    if (b == 9)
        EU16(e, 0x5A) = (u16)c;
    else if (b == 8)
        EU16(e, 0x58) = (u16)c;
    else if (b < 8)
        EU16(e, 0x5C + 2u * b) = (u16)c;
}

/* 0x27/28: un float del estado del hueco a según b: 0-3 → +0x6C + 4·b, 4 → +0x54; otro b, nada */
void fn_80076E40(void* p, u32 a, u8 b, f32 c) {
    u32 d = MU32(p, 0x104);
    u32 e;

    if (d == 0) return;
    e = d + a * 0xA4u;
    if (b == 4)
        EF32(e, 0x54) = c;
    else if (b < 4)
        EF32(e, 0x6C + 4u * b) = c;
}

/* 0x27/2B: una dirección del guion en el estado del hueco a según b: 0 → +0x7C, 1 → +0x10, 2 → +0x50, 3 → +0x8,
 * 4 → +0xC; otro b, nada */
void fn_80076E78(void* p, u32 a, u8 b, u32 addr) {
    u32 d = MU32(p, 0x104);
    u32 e;

    if (d == 0) return;
    e = d + a * 0xA4u;
    switch (b) {
    case 0: EU32(e, 0x7C) = addr; break;
    case 1: EU32(e, 0x10) = addr; break;
    case 2: EU32(e, 0x50) = addr; break;
    case 3: EU32(e, 0x8) = addr; break;
    case 4: EU32(e, 0xC) = addr; break;
    default: break;
    }
}

/* 0x27/29: el vector de 4 floats del guion (addr) en el estado (e) o en el hueco (s) a según b (tabla de salto de 10,
 * cmplwi: sin signo): 0 → e+0x34, 1 → e+0x24, 8 → s+0x24, tal cual; 2 → e+0x34, 3 → e+0x24, 9 → s+0x24, con
 * fn_800761C4 (grados → cuaternión) de los tres primeros y el 4.º tal cual; 4-7, nada. Los huecos (+0x3C) se leen antes
 * de mirar si hay estado. */
static void dyn_cp4(u32 dst, u32 v) {
    EF32(dst, 0x0) = EF32(v, 0x0);
    EF32(dst, 0x4) = EF32(v, 0x4);
    EF32(dst, 0x8) = EF32(v, 0x8);
    EF32(dst, 0xC) = EF32(v, 0xC);
}

void fn_80076EEC(void* p, u32 a, u8 b, u32 addr) {
    u32 d = MU32(p, 0x104);
    u32 sl = MU32(p, 0x3C);
    u32 e, s;

    if (d == 0) return;
    e = d + a * 0xA4u;
    s = sl + a * 0xB4u;
    switch (b) {
    case 0: dyn_cp4(e + 0x34, addr); break;
    case 1: dyn_cp4(e + 0x24, addr); break;
    case 2:
        fn_800761C4(DP(f32, e + 0x34), DP(f32, addr));
        EF32(e, 0x40) = EF32(addr, 0xC);
        break;
    case 3:
        fn_800761C4(DP(f32, e + 0x24), DP(f32, addr));
        EF32(e, 0x30) = EF32(addr, 0xC);
        break;
    case 8: dyn_cp4(s + 0x24, addr); break;
    case 9:
        fn_800761C4(DP(f32, s + 0x24), DP(f32, addr));
        EF32(s, 0x30) = EF32(addr, 0xC);
        break;
    default: break;
    }
}
#endif
