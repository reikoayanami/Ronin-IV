/* RKO (12/10/26 14:28) — T5.61: game/code_80129894.c (0x80129894-0x80133AFC, G4NJDA; cuarto tramo del hueco entre code_80114b74.c y code_80148418.c, hasta las entradas del personaje 6; sin parches de SCON4; decomp propio desde el asm de GNT4): efectos por personaje (entradas de lbl_802135C8/lbl_80213670 de los personajes 0xA, 0x1B, 0x1A, 0x19, 0x1D y 6) y manejadores de eventos de escena de lbl_80212868 (fn_8013373C y vecinas). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GXBegin();
void GXClearVtxDesc();
void GXLoadPosMtxImm();
void GXLoadTexMtxImm();
void GXSetAlphaCompare();
void GXSetAlphaUpdate();
void GXSetArray();
void GXSetBlendMode();
void GXSetChanAmbColor();
void GXSetChanCtrl();
void GXSetChanMatColor();
void GXSetColorUpdate();
void GXSetCullMode();
void GXSetCurrentMtx();
void GXSetNumChans();
void GXSetNumTevStages();
void GXSetNumTexGens();
void GXSetTevAlphaIn();
void GXSetTevAlphaOp();
void GXSetTevColorIn();
void GXSetTevColorOp();
void GXSetTevOrder();
void GXSetTexCoordGen2();
void GXSetVtxAttrFmt();
void GXSetVtxDesc();
void GXSetZCompLoc();
void GXSetZMode();
void HSD_CObjGetCurrent();
void HSD_CObjGetViewingMtx();
void HSD_Rand();
void HSD_StateInvalidate();
void M_Alloc_Full();
void PSMTXConcat();
void PSMTXCopy();
void PSMTXIdentity();
void PSMTXMultVec();
void PSMTXRotTrig();
void PSMTXScale();
void PSMTXTrans();
void PSVECMag();
void SLIB_M_Free__FUlPv();
void TskFree();
void TskReciveMsg();
void TskSendMsgTOT();
void __cvt_fp2unsigned();
void cos();
void dJointSetCharacterNoMotionDirection();
void fn_80014F24();
void fn_80014FBC();
void fn_80015004();
void fn_8001D71C();
void fn_80042254();
void fn_8004F234();
void fn_80062090();
void fn_800710B0();
void fn_8007A788();
void fn_8007A7F4();
void fn_8007A81C();
void fn_800E36AC();
void fn_800E3888();
void fn_800E38A4();
void fn_800E3D88();
void fn_800E3E58();
void fn_800E3ED4();
void fn_800E3F50();
void fn_800E413C();
void fn_800E592C();
void fn_800EEBEC();
void fn_800EEC18();
void fn_800EED0C();
void fn_800F3410();
void fn_80114B0C();
void fn_80128E34();
void fn_80128E78();
void fn_801D7D88();
void fn_801D7E68();
void fn_801D8520();
void fn_801D8F38();
void fog_disable();
extern u8 jumptable_80213BD4[];
extern u8 jumptable_80213BFC[];
extern u8 jumptable_80213C24[];
extern u8 lbl_80203404[];
extern u8 lbl_80204E60[];
extern u8 lbl_80204F18[];
extern u8 lbl_80204F38[];
extern u8 lbl_80204FD0[];
extern u8 lbl_8020501C[];
extern u8 lbl_80205058[];
extern u8 lbl_80205078[];
extern u8 lbl_80213A48[];
extern u8 lbl_80213AF0[];
extern u8 lbl_80222BA8[];
extern u8 lbl_80222FB0[];
extern u8 lbl_802233A8[];
extern u8 lbl_8022342C[];
extern u8 lbl_802261C8[];
extern u8 lbl_8027703C[4];
extern u8 lbl_80277408[4];
extern u8 lbl_8027740C[4];
extern const gf32 lbl_8027AA84;
extern const gf32 lbl_8027AA88;
extern const gf32 lbl_8027AA8C;
extern const gf32 lbl_8027AA90;
extern const gf32 lbl_8027AA94;
extern const gf32 lbl_8027AA98;
extern const gf64 lbl_8027AAA0;
extern const gf64 lbl_8027AAA8;
extern const gf64 lbl_8027AAB0;
extern const gf64 lbl_8027AAB8;
extern const gf64 lbl_8027AAC0;
extern const gf64 lbl_8027AAC8;
extern const gf32 lbl_8027AAD0;
extern const gf64 lbl_8027AAD8;
extern const gf32 lbl_8027AAE0;
extern const gf32 lbl_8027AAE4;
extern const gf32 lbl_8027AAE8;
extern const gf32 lbl_8027AAEC;
extern const gf32 lbl_8027AAF0;
extern const gf64 lbl_8027AAF8;
extern const gf64 lbl_8027AB00;
extern const gf64 lbl_8027AB08;
extern const gf32 lbl_8027AB10;
extern const gf32 lbl_8027AB14;
extern const gf64 lbl_8027AB18;
extern const gf32 lbl_8027AB20;
extern const gf32 lbl_8027AB24;
extern const gf64 lbl_8027AB28;
extern const gf32 lbl_8027AB30;
extern const gf64 lbl_8027AB38;
extern const gf64 lbl_8027AB40;
extern const gf32 lbl_8027AB48;
extern const gf32 lbl_8027AB4C;
extern const gf64 lbl_8027AB50;
extern const gf64 lbl_8027AB58;
extern const gf64 lbl_8027AB60;
extern const gf64 lbl_8027AB68;
extern const gf64 lbl_8027AB70;
extern const gf64 lbl_8027AB78;
extern const gf64 lbl_8027AB80;
extern const gf64 lbl_8027AB88;
extern const gf64 lbl_8027AB90;
extern const gf64 lbl_8027AB98;
extern const gf64 lbl_8027ABA0;
extern const gf32 lbl_8027ABA8;
extern const gf32 lbl_8027ABAC;
extern const gf64 lbl_8027ABB0;
extern const gf64 lbl_8027ABB8;
extern const gf32 lbl_8027ABC0;
extern const gf32 lbl_8027ABC4;
extern const gf64 lbl_8027ABC8;
extern const gf32 lbl_8027ABD0;
extern const gf64 lbl_8027ABD8;
extern const gf64 lbl_8027ABE0;
extern const gf64 lbl_8027ABE8;
extern const gf64 lbl_8027ABF0;
extern const gf64 lbl_8027ABF8;
extern const gf64 lbl_8027AC00;
extern const gf64 lbl_8027AC08;
extern const gf32 lbl_8027AC10;
extern const gf32 lbl_8027AC14;
extern const gf32 lbl_8027AC18;
extern const gf64 lbl_8027AC20;
extern const gf64 lbl_8027AC28;
extern const gf64 lbl_8027AC30;
extern const gf32 lbl_8027AC38;
extern const gf64 lbl_8027AC40;
extern const gf64 lbl_8027AC48;
extern const gf64 lbl_8027AC50;
extern const gf64 lbl_8027AC58;
extern const gf64 lbl_8027AC60;
extern const gf32 lbl_8027AC68;
extern const gf32 lbl_8027AC6C;
extern const gf64 lbl_8027AC70;
extern const gf32 lbl_8027AC78;
extern const gf32 lbl_8027AC7C;
extern const gf64 lbl_8027AC80;
extern const gf32 lbl_8027AC88;
extern const gf64 lbl_8027AC90;
extern const gf64 lbl_8027AC98;
extern const gf64 lbl_8027ACA0;
extern const gf32 lbl_8027ACA8;
extern const gf32 lbl_8027ACAC;
extern const gf64 lbl_8027ACB0;
extern const gf64 lbl_8027ACB8;
extern const gf32 lbl_8027ACC0;
extern const gf32 lbl_8027ACC4;
extern const gf64 lbl_8027ACC8;
extern const gf32 lbl_8027ACD0;
extern const gf32 lbl_8027ACD4;
extern const gf64 lbl_8027ACD8;
void memset();
void sin();
void fn_80129894();
void fn_801298D4();
void fn_8012A754();
void fn_8012A98C();
void fn_8012AAB4();
void fn_8012BB20();
void fn_8012BB74();
void fn_8012CA84();
void fn_8012CAD4();
void fn_8012CC1C();
void fn_8012CEEC();
void fn_8012D190();
void fn_8012D1D4();
void fn_8012D214();
void call_zz_8012d190_();
void call_zz_8012d1d4_();
void fn_8012D2E0();
void fn_8012D320();
void fn_8012D5A0();
void fn_8012D7A0();
void fn_8012D8B4();
void fn_8012D9FC();
void fn_8012DC28();
void fn_8012DCE4();
void fn_8012DD5C();
void fn_8012FA8C();
void fn_80130C20();
void fn_80131A78();
void fn_80131D18();
void fn_80132098();
void fn_80132154();
void fn_80132208();
void fn_801322F8();
void fn_801322FC();
void fn_80132300();
void fn_801323D8();
void fn_80132574();
void fn_801326DC();
void fn_80132740();
void fn_80132790();
void fn_801328CC();
void fn_801328D0();
void fn_801328D4();
void fn_80132A20();
void fn_80132B74();
void call_zz_80128e34_2();
void call_zz_80128e78_2();
void fn_80132D00();
void fn_80132E9C();
void fn_80133038();
void fn_80133184();
void fn_801332D0();
void fn_8013341C();
void fn_8013351C();
void tsunade_confusion_logic();
void fn_801336D4();
void fn_8013373C();
void fn_801337B0();
void fn_801337B4();
void fn_801337B8();
void fn_80133840();
void fn_801338C4();
void fn_80133914();
void fn_80133AF4();
void fn_80133AF8();

asm void fn_80129894() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x2c(r31)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    mr r3, r31
    bl TskFree
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801298D4() {
    nofralloc
    stwu r1, -0x130(r1)
    mflr r0
    stw r0, 0x134(r1)
    stfd f31, 0x120(r1)
    psq_st f31, 0x128(r1), 0, 0
    stfd f30, 0x110(r1)
    psq_st f30, 0x118(r1), 0, 0
    stfd f29, 0x100(r1)
    psq_st f29, 0x108(r1), 0, 0
    stfd f28, 0xf0(r1)
    psq_st f28, 0xf8(r1), 0, 0
    stfd f27, 0xe0(r1)
    psq_st f27, 0xe8(r1), 0, 0
    stfd f26, 0xd0(r1)
    psq_st f26, 0xd8(r1), 0, 0
    stfd f25, 0xc0(r1)
    psq_st f25, 0xc8(r1), 0, 0
    stmw r25, 0xa4(r1)
    lfs f1, lbl_8027AA8C(r2)
    mr r25, r4
    lfs f0, lbl_8027AA90(r2)
    addi r3, r1, 0x14
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    stfs f1, 0x1c(r1)
    bl PSVECMag
    lfs f0, lbl_8027AA8C(r2)
    fcmpu cr0, f0, f1
    beq lbl_80129978
    lfs f0, lbl_8027AA94(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x44(r1)
    stfs f1, 0x48(r1)
    stfs f0, 0x4c(r1)
    b lbl_801299BC
lbl_80129978:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027AA98(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027AA94(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x44(r1)
    stfs f1, 0x48(r1)
    stfs f0, 0x4c(r1)
lbl_801299BC:
    lwz r27, 0x44(r25)
    b lbl_8012A6FC
lbl_801299C4:
    lwz r0, 0x24(r28)
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8012A6F8
    lbz r4, 0x124(r28)
    lis r0, 0x4330
    stw r0, 0x80(r1)
    lis r30, 0xcc01
    lfd f2, lbl_8027AAD8(r2)
    li r3, 0x0
    stw r4, 0x84(r1)
    li r4, 0x0
    lfs f0, 0x12c(r28)
    li r5, 0x2
    lfd f1, 0x80(r1)
    li r6, 0x4
    lfs f31, lbl_8027AA8C(r2)
    fsubs f1, f1, f2
    lfs f29, 0x44(r1)
    lfs f27, 0x4c(r1)
    lfs f28, 0x48(r1)
    fmuls f26, f1, f0
    lfs f25, lbl_8027AAD0(r2)
    fctiwz f30, f26
    bl GXSetTevOrder
    li r0, 0x1
    lwz r5, 0x58(r28)
    mulli r26, r0, 0xc
    addi r3, r1, 0x14
    lfs f0, 0x0(r5)
    add r4, r5, r26
    lfs f1, 0x0(r4)
    fsubs f0, f1, f0
    stfs f0, 0x14(r1)
    lfs f1, 0x4(r4)
    lfs f0, 0x4(r5)
    fsubs f0, f1, f0
    stfs f0, 0x18(r1)
    lfs f1, 0x8(r4)
    lfs f0, 0x8(r5)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl PSVECMag
    fcmpu cr0, f31, f1
    beq lbl_80129AA4
    lfs f0, lbl_8027AA94(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_80129AE8
lbl_80129AA4:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027AA98(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027AA94(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
lbl_80129AE8:
    lfs f4, 0x1c(r1)
    addi r3, r1, 0x8
    lfs f3, 0x14(r1)
    lfs f5, 0x18(r1)
    fmuls f0, f4, f28
    fmuls f2, f3, f27
    fmuls f1, f5, f29
    fmsubs f0, f5, f27, f0
    fmsubs f2, f4, f29, f2
    fmsubs f1, f3, f28, f1
    stfs f0, 0x8(r1)
    stfs f2, 0xc(r1)
    stfs f1, 0x10(r1)
    bl PSVECMag
    fcmpu cr0, f31, f1
    beq lbl_80129B58
    lfs f0, lbl_8027AA94(r2)
    lfs f2, 0x8(r1)
    fdivs f3, f0, f1
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
    b lbl_80129B9C
lbl_80129B58:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_8027AA98(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_8027AA94(r2)
    lfs f2, 0x8(r1)
    fdivs f3, f0, f1
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
lbl_80129B9C:
    lfs f2, 0xd0(r28)
    lfs f4, 0x38(r1)
    fneg f5, f2
    lfs f1, 0x3c(r1)
    lfs f0, 0x40(r1)
    fmuls f3, f4, f2
    lwz r0, 0x58(r28)
    fmuls f10, f1, f2
    lwz r5, 0xc(r25)
    fmuls f9, f0, f2
    add r4, r0, r26
    fmuls f7, f1, f5
    fmuls f6, f0, f5
    lwz r3, 0x114(r5)
    fmuls f8, f4, f5
    lfs f2, 0x0(r4)
    lfs f1, 0x4(r4)
    fadds f5, f2, f3
    lwz r0, 0x0(r3)
    fadds f4, f1, f10
    lfs f0, 0x8(r4)
    stfs f3, 0x2c(r1)
    fadds f2, f2, f8
    fadds f3, f0, f9
    stfs f9, 0x34(r1)
    fadds f1, f1, f7
    rlwinm. r0, r0, 0, 29, 29
    fadds f0, f0, f6
    stfs f10, 0x30(r1)
    lfs f9, 0x164(r28)
    stfs f8, 0x20(r1)
    stfs f7, 0x24(r1)
    stfs f6, 0x28(r1)
    stfs f5, 0x5c(r1)
    stfs f4, 0x60(r1)
    stfs f3, 0x64(r1)
    stfs f2, 0x68(r1)
    stfs f1, 0x6c(r1)
    stfs f0, 0x70(r1)
    bne lbl_80129D08
    lfd f0, lbl_8027AAA0(r2)
    fcmpo cr0, f9, f0
    cror eq, gt, eq
    beq lbl_80129C68
    lfd f0, lbl_8027AAA8(r2)
    fcmpo cr0, f9, f0
    cror eq, gt, eq
    bne lbl_80129CB8
    lfd f0, lbl_8027AAB0(r2)
    fcmpo cr0, f9, f0
    bge lbl_80129CB8
lbl_80129C68:
    lwz r3, 0xc(r25)
    lwz r4, 0x110(r5)
    lwz r3, 0x110(r3)
    lwz r4, 0x3c(r4)
    lwz r3, 0x3c(r3)
    lwz r4, 0x2484(r4)
    lwz r3, 0x204c(r3)
    lfs f5, 0x50(r4)
    lfs f4, 0x60(r4)
    lfs f3, 0x70(r4)
    lfs f2, 0x50(r3)
    lfs f1, 0x60(r3)
    lfs f0, 0x70(r3)
    stfs f5, 0x50(r1)
    stfs f4, 0x54(r1)
    stfs f3, 0x58(r1)
    stfs f2, 0x74(r1)
    stfs f1, 0x78(r1)
    stfs f0, 0x7c(r1)
    b lbl_80129DD0
lbl_80129CB8:
    lwz r3, 0xc(r25)
    lwz r4, 0x110(r5)
    lwz r3, 0x110(r3)
    lwz r4, 0x3c(r4)
    lwz r3, 0x3c(r3)
    lwz r4, 0x204c(r4)
    lwz r3, 0x2484(r3)
    lfs f5, 0x50(r4)
    lfs f4, 0x60(r4)
    lfs f3, 0x70(r4)
    lfs f2, 0x50(r3)
    lfs f1, 0x60(r3)
    lfs f0, 0x70(r3)
    stfs f5, 0x50(r1)
    stfs f4, 0x54(r1)
    stfs f3, 0x58(r1)
    stfs f2, 0x74(r1)
    stfs f1, 0x78(r1)
    stfs f0, 0x7c(r1)
    b lbl_80129DD0
lbl_80129D08:
    lfd f0, lbl_8027AAB8(r2)
    fcmpo cr0, f9, f0
    cror eq, gt, eq
    beq lbl_80129D34
    lfd f0, lbl_8027AAC0(r2)
    fcmpo cr0, f9, f0
    cror eq, gt, eq
    bne lbl_80129D84
    lfd f0, lbl_8027AAC8(r2)
    fcmpo cr0, f9, f0
    bge lbl_80129D84
lbl_80129D34:
    lwz r3, 0xc(r25)
    lwz r4, 0x110(r5)
    lwz r3, 0x110(r3)
    lwz r4, 0x3c(r4)
    lwz r3, 0x3c(r3)
    lwz r4, 0x2484(r4)
    lwz r3, 0x204c(r3)
    lfs f5, 0x50(r4)
    lfs f4, 0x60(r4)
    lfs f3, 0x70(r4)
    lfs f2, 0x50(r3)
    lfs f1, 0x60(r3)
    lfs f0, 0x70(r3)
    stfs f5, 0x50(r1)
    stfs f4, 0x54(r1)
    stfs f3, 0x58(r1)
    stfs f2, 0x74(r1)
    stfs f1, 0x78(r1)
    stfs f0, 0x7c(r1)
    b lbl_80129DD0
lbl_80129D84:
    lwz r3, 0xc(r25)
    lwz r4, 0x110(r5)
    lwz r3, 0x110(r3)
    lwz r4, 0x3c(r4)
    lwz r3, 0x3c(r3)
    lwz r4, 0x204c(r4)
    lwz r3, 0x2484(r3)
    lfs f5, 0x50(r4)
    lfs f4, 0x60(r4)
    lfs f3, 0x70(r4)
    lfs f2, 0x50(r3)
    lfs f1, 0x60(r3)
    lfs f0, 0x70(r3)
    stfs f5, 0x50(r1)
    stfs f4, 0x54(r1)
    stfs f3, 0x58(r1)
    stfs f2, 0x74(r1)
    stfs f1, 0x78(r1)
    stfs f0, 0x7c(r1)
lbl_80129DD0:
    li r3, 0x0
    bl fn_80062090
    fadds f0, f25, f1
    li r3, 0x80
    li r4, 0x0
    li r5, 0x4
    stfs f0, 0x78(r1)
    stfs f0, 0x54(r1)
    bl GXBegin
    lfs f0, 0x50(r1)
    li r26, 0x1
    stfd f30, 0x80(r1)
    li r5, 0x0
    lfs f1, 0x54(r1)
    li r3, 0x1
    stfs f0, -0x8000(r30)
    li r4, 0x2
    lfs f0, 0x58(r1)
    mulli r29, r26, 0xc
    stfs f1, -0x8000(r30)
    fctiwz f25, f26
    lfs f8, 0x5c(r1)
    li r0, 0x3
    stfs f0, -0x8000(r30)
    lfs f7, 0x60(r1)
    lis r31, 0xcc01
    lbz r9, 0x123(r28)
    lbz r8, 0x122(r28)
    lbz r7, 0x121(r28)
    lfs f6, 0x64(r1)
    stb r7, -0x8000(r30)
    lwz r6, 0x84(r1)
    stb r8, -0x8000(r30)
    lfs f5, 0x68(r1)
    stb r9, -0x8000(r30)
    lfs f2, 0x74(r1)
    stb r6, -0x8000(r30)
    lfs f4, 0x6c(r1)
    stb r5, -0x8000(r30)
    lfs f1, 0x78(r1)
    stfs f8, -0x8000(r30)
    lfs f3, 0x70(r1)
    stfs f7, -0x8000(r30)
    lfs f0, 0x7c(r1)
    stfs f6, -0x8000(r30)
    lfs f31, lbl_8027AA8C(r2)
    lbz r8, 0x123(r28)
    stfd f30, 0x88(r1)
    lbz r7, 0x122(r28)
    lbz r6, 0x121(r28)
    lwz r5, 0x8c(r1)
    stb r6, -0x8000(r30)
    lfs f27, 0x44(r1)
    stb r7, -0x8000(r30)
    lfs f29, 0x4c(r1)
    stb r8, -0x8000(r30)
    lfs f28, 0x48(r1)
    stb r5, -0x8000(r30)
    stb r3, -0x8000(r30)
    stfs f5, -0x8000(r30)
    stfs f4, -0x8000(r30)
    stfs f3, -0x8000(r30)
    stfd f30, 0x90(r1)
    lbz r7, 0x123(r28)
    lbz r6, 0x122(r28)
    lbz r3, 0x121(r28)
    lwz r5, 0x94(r1)
    stb r3, -0x8000(r30)
    stb r6, -0x8000(r30)
    stb r7, -0x8000(r30)
    stb r5, -0x8000(r30)
    stb r4, -0x8000(r30)
    stfs f2, -0x8000(r30)
    stfs f1, -0x8000(r30)
    stfs f0, -0x8000(r30)
    stfd f30, 0x98(r1)
    lbz r6, 0x123(r28)
    lbz r5, 0x122(r28)
    lbz r4, 0x121(r28)
    lwz r3, 0x9c(r1)
    stb r4, -0x8000(r30)
    stb r5, -0x8000(r30)
    stb r6, -0x8000(r30)
    stb r3, -0x8000(r30)
    stfs f8, 0x50(r1)
    stb r0, -0x8000(r30)
    stfs f7, 0x54(r1)
    stfs f6, 0x58(r1)
    stfs f5, 0x74(r1)
    stfs f4, 0x78(r1)
    stfs f3, 0x7c(r1)
    b lbl_8012A298
lbl_80129F40:
    li r3, 0x0
    li r4, 0x0
    li r5, 0x1
    li r6, 0x4
    bl GXSetTevOrder
    addi r0, r26, 0x1
    lwz r4, 0x58(r28)
    mulli r30, r0, 0xc
    addi r3, r1, 0x14
    add r5, r4, r29
    lfs f0, 0x0(r5)
    add r4, r4, r30
    lfs f1, 0x0(r4)
    fsubs f0, f1, f0
    stfs f0, 0x14(r1)
    lfs f1, 0x4(r4)
    lfs f0, 0x4(r5)
    fsubs f0, f1, f0
    stfs f0, 0x18(r1)
    lfs f1, 0x8(r4)
    lfs f0, 0x8(r5)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl PSVECMag
    fcmpu cr0, f31, f1
    beq lbl_80129FD8
    lfs f0, lbl_8027AA94(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_8012A01C
lbl_80129FD8:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027AA98(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027AA94(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
lbl_8012A01C:
    lfs f4, 0x1c(r1)
    addi r3, r1, 0x8
    lfs f3, 0x14(r1)
    lfs f5, 0x18(r1)
    fmuls f0, f4, f28
    fmuls f2, f3, f29
    fmuls f1, f5, f27
    fmsubs f0, f5, f29, f0
    fmsubs f2, f4, f27, f2
    fmsubs f1, f3, f28, f1
    stfs f0, 0x8(r1)
    stfs f2, 0xc(r1)
    stfs f1, 0x10(r1)
    bl PSVECMag
    fcmpu cr0, f31, f1
    beq lbl_8012A08C
    lfs f0, lbl_8027AA94(r2)
    lfs f2, 0x8(r1)
    fdivs f3, f0, f1
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
    b lbl_8012A0D0
lbl_8012A08C:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_8027AA98(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_8027AA94(r2)
    lfs f2, 0x8(r1)
    fdivs f3, f0, f1
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
lbl_8012A0D0:
    lfs f4, 0xd0(r28)
    li r3, 0x80
    lfs f2, 0x38(r1)
    li r4, 0x0
    fneg f5, f4
    lfs f1, 0x3c(r1)
    lfs f0, 0x40(r1)
    fmuls f3, f2, f4
    lwz r0, 0x58(r28)
    fmuls f10, f1, f4
    add r5, r0, r30
    fmuls f9, f0, f4
    fmuls f8, f2, f5
    lfs f2, 0x0(r5)
    fmuls f7, f1, f5
    lfs f1, 0x4(r5)
    fmuls f6, f0, f5
    lfs f0, 0x8(r5)
    fadds f5, f2, f3
    stfs f3, 0x2c(r1)
    fadds f4, f1, f10
    li r5, 0x4
    fadds f3, f0, f9
    stfs f10, 0x30(r1)
    fadds f2, f2, f8
    stfs f9, 0x34(r1)
    fadds f1, f1, f7
    fadds f0, f0, f6
    stfs f8, 0x20(r1)
    stfs f7, 0x24(r1)
    stfs f6, 0x28(r1)
    stfs f5, 0x5c(r1)
    stfs f4, 0x60(r1)
    stfs f3, 0x64(r1)
    stfs f2, 0x68(r1)
    stfs f1, 0x6c(r1)
    stfs f0, 0x70(r1)
    bl GXBegin
    lfs f0, 0x50(r1)
    li r5, 0x0
    stfd f25, 0x98(r1)
    li r3, 0x1
    lfs f1, 0x54(r1)
    li r4, 0x2
    stfs f0, -0x8000(r31)
    li r0, 0x3
    lfs f0, 0x58(r1)
    addi r29, r29, 0xc
    stfs f1, -0x8000(r31)
    addi r26, r26, 0x1
    lfs f8, 0x5c(r1)
    stfs f0, -0x8000(r31)
    lfs f7, 0x60(r1)
    lbz r9, 0x123(r28)
    lbz r8, 0x122(r28)
    lbz r7, 0x121(r28)
    lfs f6, 0x64(r1)
    stb r7, -0x8000(r31)
    lwz r6, 0x9c(r1)
    stb r8, -0x8000(r31)
    lfs f5, 0x68(r1)
    stb r9, -0x8000(r31)
    lfs f2, 0x74(r1)
    stb r6, -0x8000(r31)
    lfs f4, 0x6c(r1)
    stb r5, -0x8000(r31)
    lfs f1, 0x78(r1)
    stfs f8, -0x8000(r31)
    lfs f3, 0x70(r1)
    stfs f7, -0x8000(r31)
    lfs f0, 0x7c(r1)
    stfs f6, -0x8000(r31)
    lbz r8, 0x123(r28)
    stfd f25, 0x90(r1)
    lbz r7, 0x122(r28)
    lbz r6, 0x121(r28)
    lwz r5, 0x94(r1)
    stb r6, -0x8000(r31)
    stb r7, -0x8000(r31)
    stb r8, -0x8000(r31)
    stb r5, -0x8000(r31)
    stb r3, -0x8000(r31)
    stfs f5, -0x8000(r31)
    stfs f4, -0x8000(r31)
    stfs f3, -0x8000(r31)
    stfd f25, 0x88(r1)
    lbz r7, 0x123(r28)
    lbz r6, 0x122(r28)
    lbz r3, 0x121(r28)
    lwz r5, 0x8c(r1)
    stb r3, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r7, -0x8000(r31)
    stb r5, -0x8000(r31)
    stb r4, -0x8000(r31)
    stfs f2, -0x8000(r31)
    stfs f1, -0x8000(r31)
    stfs f0, -0x8000(r31)
    stfd f25, 0x80(r1)
    lbz r6, 0x123(r28)
    lbz r5, 0x122(r28)
    lbz r4, 0x121(r28)
    lwz r3, 0x84(r1)
    stb r4, -0x8000(r31)
    stb r5, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r3, -0x8000(r31)
    stfs f8, 0x50(r1)
    stb r0, -0x8000(r31)
    stfs f7, 0x54(r1)
    stfs f6, 0x58(r1)
    stfs f5, 0x74(r1)
    stfs f4, 0x78(r1)
    stfs f3, 0x7c(r1)
lbl_8012A298:
    lwz r3, 0x28(r25)
    subi r0, r3, 0x2
    cmpw r26, r0
    blt lbl_80129F40
    mulli r29, r26, 0xc
    fctiwz f26, f26
    lis r31, 0xcc01
    b lbl_8012A6E8
lbl_8012A2B8:
    lwz r0, 0x2c(r28)
    cmpwi r0, 0x2
    beq lbl_8012A2C8
    b lbl_8012A37C
lbl_8012A2C8:
    li r3, 0x0
    li r4, 0x0
    li r5, 0x2
    li r6, 0x4
    bl GXSetTevOrder
    lwz r3, 0xc(r25)
    lfs f5, 0x50(r1)
    lwz r4, 0x954(r3)
    lfs f4, 0x54(r1)
    lfs f3, 0x58(r1)
    cmplwi r4, 0x0
    lfs f2, 0x74(r1)
    lfs f1, 0x78(r1)
    lfs f0, 0x7c(r1)
    stfs f5, 0x5c(r1)
    stfs f4, 0x60(r1)
    stfs f3, 0x64(r1)
    stfs f2, 0x68(r1)
    stfs f1, 0x6c(r1)
    stfs f0, 0x70(r1)
    bne lbl_8012A320
    lwz r4, 0x40(r3)
lbl_8012A320:
    lwz r4, 0x110(r4)
    li r3, 0x0
    lwz r4, 0x3c(r4)
    lwz r5, 0x2484(r4)
    lwz r4, 0x204c(r4)
    lfs f5, 0x50(r5)
    lfs f4, 0x60(r5)
    lfs f3, 0x70(r5)
    lfs f2, 0x50(r4)
    lfs f1, 0x60(r4)
    lfs f0, 0x70(r4)
    stfs f5, 0x74(r1)
    stfs f4, 0x78(r1)
    stfs f3, 0x7c(r1)
    stfs f2, 0x50(r1)
    stfs f1, 0x54(r1)
    stfs f0, 0x58(r1)
    bl fn_80062090
    lfs f0, lbl_8027AAD0(r2)
    fadds f0, f0, f1
    stfs f0, 0x78(r1)
    stfs f0, 0x54(r1)
    b lbl_8012A5A8
lbl_8012A37C:
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    bl GXSetTevOrder
    addi r0, r26, 0x1
    lwz r4, 0x58(r28)
    mulli r30, r0, 0xc
    addi r3, r1, 0x14
    add r5, r4, r29
    lfs f0, 0x0(r5)
    add r4, r4, r30
    lfs f1, 0x0(r4)
    fsubs f0, f1, f0
    stfs f0, 0x14(r1)
    lfs f1, 0x4(r4)
    lfs f0, 0x4(r5)
    fsubs f0, f1, f0
    stfs f0, 0x18(r1)
    lfs f1, 0x8(r4)
    lfs f0, 0x8(r5)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl PSVECMag
    lfs f0, lbl_8027AA8C(r2)
    fcmpu cr0, f0, f1
    beq lbl_8012A418
    lfs f0, lbl_8027AA94(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_8012A45C
lbl_8012A418:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027AA98(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027AA94(r2)
    lfs f2, 0x14(r1)
    fdivs f3, f0, f1
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
lbl_8012A45C:
    lfs f6, 0x1c(r1)
    addi r3, r1, 0x8
    lfs f5, 0x48(r1)
    lfs f3, 0x44(r1)
    lfs f7, 0x18(r1)
    fmuls f0, f6, f5
    lfs f2, 0x4c(r1)
    lfs f4, 0x14(r1)
    fmuls f1, f7, f3
    fmsubs f0, f7, f2, f0
    fmuls f2, f4, f2
    fmsubs f1, f4, f5, f1
    stfs f0, 0x8(r1)
    fmsubs f0, f6, f3, f2
    stfs f1, 0x10(r1)
    stfs f0, 0xc(r1)
    bl PSVECMag
    lfs f0, lbl_8027AA8C(r2)
    fcmpu cr0, f0, f1
    beq lbl_8012A4DC
    lfs f0, lbl_8027AA94(r2)
    lfs f2, 0x8(r1)
    fdivs f3, f0, f1
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
    b lbl_8012A520
lbl_8012A4DC:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_8027AA98(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_8027AA94(r2)
    lfs f2, 0x8(r1)
    fdivs f3, f0, f1
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
lbl_8012A520:
    lfs f4, 0xd0(r28)
    lfs f2, 0x38(r1)
    fneg f5, f4
    lfs f1, 0x3c(r1)
    lfs f0, 0x40(r1)
    fmuls f3, f2, f4
    lwz r0, 0x58(r28)
    fmuls f10, f1, f4
    add r3, r0, r30
    fmuls f9, f0, f4
    fmuls f8, f2, f5
    lfs f2, 0x0(r3)
    fmuls f7, f1, f5
    lfs f1, 0x4(r3)
    fmuls f6, f0, f5
    lfs f0, 0x8(r3)
    fadds f5, f2, f3
    stfs f3, 0x2c(r1)
    fadds f4, f1, f10
    fadds f3, f0, f9
    stfs f10, 0x30(r1)
    fadds f2, f2, f8
    fadds f1, f1, f7
    stfs f9, 0x34(r1)
    fadds f0, f0, f6
    stfs f8, 0x20(r1)
    stfs f7, 0x24(r1)
    stfs f6, 0x28(r1)
    stfs f5, 0x5c(r1)
    stfs f4, 0x60(r1)
    stfs f3, 0x64(r1)
    stfs f2, 0x68(r1)
    stfs f1, 0x6c(r1)
    stfs f0, 0x70(r1)
lbl_8012A5A8:
    li r3, 0x80
    li r4, 0x0
    li r5, 0x4
    bl GXBegin
    lfs f0, 0x50(r1)
    li r5, 0x0
    stfd f26, 0x98(r1)
    li r3, 0x1
    lfs f1, 0x54(r1)
    li r4, 0x2
    stfs f0, -0x8000(r31)
    li r0, 0x3
    lfs f0, 0x58(r1)
    addi r29, r29, 0xc
    stfs f1, -0x8000(r31)
    addi r26, r26, 0x1
    lfs f8, 0x5c(r1)
    stfs f0, -0x8000(r31)
    lfs f7, 0x60(r1)
    lbz r9, 0x123(r28)
    lbz r8, 0x122(r28)
    lbz r7, 0x121(r28)
    lfs f6, 0x64(r1)
    stb r7, -0x8000(r31)
    lwz r6, 0x9c(r1)
    stb r8, -0x8000(r31)
    lfs f5, 0x68(r1)
    stb r9, -0x8000(r31)
    lfs f2, 0x74(r1)
    stb r6, -0x8000(r31)
    lfs f4, 0x6c(r1)
    stb r5, -0x8000(r31)
    lfs f1, 0x78(r1)
    stfs f8, -0x8000(r31)
    lfs f3, 0x70(r1)
    stfs f7, -0x8000(r31)
    lfs f0, 0x7c(r1)
    stfs f6, -0x8000(r31)
    lbz r8, 0x123(r28)
    stfd f26, 0x90(r1)
    lbz r7, 0x122(r28)
    lbz r6, 0x121(r28)
    lwz r5, 0x94(r1)
    stb r6, -0x8000(r31)
    stb r7, -0x8000(r31)
    stb r8, -0x8000(r31)
    stb r5, -0x8000(r31)
    stb r3, -0x8000(r31)
    stfs f5, -0x8000(r31)
    stfs f4, -0x8000(r31)
    stfs f3, -0x8000(r31)
    stfd f26, 0x88(r1)
    lbz r7, 0x123(r28)
    lbz r6, 0x122(r28)
    lbz r3, 0x121(r28)
    lwz r5, 0x8c(r1)
    stb r3, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r7, -0x8000(r31)
    stb r5, -0x8000(r31)
    stb r4, -0x8000(r31)
    stfs f2, -0x8000(r31)
    stfs f1, -0x8000(r31)
    stfs f0, -0x8000(r31)
    stfd f26, 0x80(r1)
    lbz r6, 0x123(r28)
    lbz r5, 0x122(r28)
    lbz r4, 0x121(r28)
    lwz r3, 0x84(r1)
    stb r4, -0x8000(r31)
    stb r5, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r3, -0x8000(r31)
    stfs f8, 0x50(r1)
    stb r0, -0x8000(r31)
    stfs f7, 0x54(r1)
    stfs f6, 0x58(r1)
    stfs f5, 0x74(r1)
    stfs f4, 0x78(r1)
    stfs f3, 0x7c(r1)
lbl_8012A6E8:
    lwz r3, 0x28(r25)
    subi r0, r3, 0x1
    cmpw r26, r0
    blt lbl_8012A2B8
lbl_8012A6F8:
    lwz r27, 0x8(r27)
lbl_8012A6FC:
    lwz r28, 0x0(r27)
    cmplwi r28, 0x1
    bne lbl_801299C4
    psq_l f31, 0x128(r1), 0, 0
    lfd f31, 0x120(r1)
    psq_l f30, 0x118(r1), 0, 0
    lfd f30, 0x110(r1)
    psq_l f29, 0x108(r1), 0, 0
    lfd f29, 0x100(r1)
    psq_l f28, 0xf8(r1), 0, 0
    lfd f28, 0xf0(r1)
    psq_l f27, 0xe8(r1), 0, 0
    lfd f27, 0xe0(r1)
    psq_l f26, 0xd8(r1), 0, 0
    lfd f26, 0xd0(r1)
    psq_l f25, 0xc8(r1), 0, 0
    lfd f25, 0xc0(r1)
    lmw r25, 0xa4(r1)
    lwz r0, 0x134(r1)
    mtlr r0
    addi r1, r1, 0x130
    blr
}

asm void fn_8012A754() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    mr r31, r4
    stw r30, 0x48(r1)
    mr r30, r3
    li r3, 0x1
    bl GXSetNumChans
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x1
    li r7, 0x0
    li r8, 0x2
    li r9, 0x2
    bl GXSetChanCtrl
    li r3, 0x2
    li r4, 0x0
    li r5, 0x0
    li r6, 0x1
    li r7, 0x0
    li r8, 0x2
    li r9, 0x2
    bl GXSetChanCtrl
    lwz r0, lbl_8027AA84(r2)
    addi r4, r1, 0xc
    li r3, 0x4
    stw r0, 0xc(r1)
    bl GXSetChanAmbColor
    lwz r0, lbl_8027AA88(r2)
    addi r4, r1, 0x8
    li r3, 0x4
    stw r0, 0x8(r1)
    bl GXSetChanMatColor
    li r3, 0x1
    li r4, 0x1
    li r5, 0x0
    bl GXSetZMode
    li r3, 0x1
    li r4, 0x4
    li r5, 0x5
    li r6, 0x0
    bl GXSetBlendMode
    lwz r3, 0x14(r31)
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    lwz r3, 0x4(r3)
    li r7, 0x0
    bl fn_800E592C
    lwz r3, 0x14(r31)
    li r4, 0x1
    li r5, 0x0
    li r6, 0x1
    lwz r3, 0x4(r3)
    li r7, 0x0
    bl fn_800E592C
    lwz r3, 0x14(r31)
    li r4, 0x2
    li r5, 0x0
    li r6, 0x2
    lwz r3, 0x4(r3)
    li r7, 0x0
    bl fn_800E592C
    li r3, 0x1
    bl GXSetNumTexGens
    li r3, 0x0
    li r4, 0x1
    li r5, 0x4
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x7d
    bl GXSetTexCoordGen2
    li r3, 0x1
    bl GXSetNumTevStages
    li r3, 0x0
    li r4, 0xff
    li r5, 0x1
    li r6, 0x4
    bl GXSetTevOrder
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevColorOp
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevAlphaOp
    li r3, 0x0
    li r4, 0xf
    li r5, 0x8
    li r6, 0xa
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x0
    li r4, 0x7
    li r5, 0x4
    li r6, 0x5
    li r7, 0x7
    bl GXSetTevAlphaIn
    li r3, 0x1
    bl GXSetZCompLoc
    li r3, 0x7
    li r4, 0x0
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    bl GXSetAlphaCompare
    li r3, 0x1
    bl GXSetColorUpdate
    li r3, 0x0
    bl GXSetAlphaUpdate
    addi r3, r1, 0x10
    bl PSMTXIdentity
    addi r3, r1, 0x10
    li r4, 0x1e
    li r5, 0x1
    bl GXLoadTexMtxImm
    mr r3, r30
    addi r4, r1, 0x10
    bl HSD_CObjGetViewingMtx
    addi r3, r1, 0x10
    li r4, 0x0
    bl GXLoadPosMtxImm
    li r3, 0x0
    bl GXSetCurrentMtx
    li r3, 0x0
    bl GXSetCullMode
    bl fog_disable
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_8012A98C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r4
    lwz r31, 0x2c(r3)
    bl HSD_CObjGetCurrent
    cmplwi r30, 0x2
    mr r30, r3
    bne lbl_8012AA9C
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    blt lbl_8012AA9C
    cmpwi r0, 0xf8
    blt lbl_8012A9D0
    b lbl_8012AA9C
lbl_8012A9D0:
    lwz r5, 0xc(r31)
    lwz r0, 0x868(r5)
    cmpwi r0, 0x0
    bgt lbl_8012AA9C
    lis r4, 0x8
    lwz r5, 0x130(r5)
    addi r0, r4, 0x2
    and. r0, r5, r0
    bne lbl_8012AA9C
    mr r4, r31
    bl fn_8012A754
    lis r4, lbl_80204F18@ha
    li r3, 0xd
    addi r4, r4, lbl_80204F18@l
    li r5, 0x8
    bl GXSetArray
    bl GXClearVtxDesc
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xb
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xd
    li r4, 0x2
    bl GXSetVtxDesc
    li r3, 0x0
    li r4, 0x9
    li r5, 0x1
    li r6, 0x4
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r3, 0x0
    li r4, 0xb
    li r5, 0x1
    li r6, 0x5
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r3, 0x0
    li r4, 0xd
    li r5, 0x1
    li r6, 0x4
    li r7, 0x0
    bl GXSetVtxAttrFmt
    mr r3, r30
    mr r4, r31
    bl fn_801298D4
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_8012AA9C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8012AAB4() {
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
    stmw r25, 0x74(r1)
    mr r26, r3
    li r28, 0x0
    lwz r27, 0xc(r3)
    lwz r30, 0x44(r3)
    b lbl_8012BACC
lbl_8012AB08:
    lwz r0, 0x2c(r31)
    mr r29, r31
    cmpwi r0, 0x1
    beq lbl_8012B258
    bge lbl_8012AB28
    cmpwi r0, 0x0
    bge lbl_8012AB34
    b lbl_8012BAC8
lbl_8012AB28:
    cmpwi r0, 0x3
    bge lbl_8012BAC8
    b lbl_8012B768
lbl_8012AB34:
    lwz r3, 0xd4(r31)
    addi r4, r31, 0x3c
    addi r5, r1, 0x14
    addi r0, r3, 0x1
    stw r0, 0xd4(r31)
    lwz r3, 0x34(r31)
    bl PSMTXMultVec
    lwz r3, 0x38(r31)
    addi r4, r31, 0x48
    addi r5, r1, 0x8
    bl PSMTXMultVec
    li r3, 0x0
    bl fn_80062090
    lfs f0, lbl_8027AAD0(r2)
    fadds f0, f0, f1
    stfs f0, 0xbc(r31)
    stfs f0, 0xb0(r31)
    stfs f0, 0xc(r1)
    stfs f0, 0x18(r1)
    lwz r0, 0x28(r31)
    cmpwi r0, 0x2
    beq lbl_8012ABAC
    bge lbl_8012ABA0
    cmpwi r0, 0x0
    beq lbl_8012ABAC
    bge lbl_8012ACA4
    b lbl_8012ADE4
lbl_8012ABA0:
    cmpwi r0, 0x4
    bge lbl_8012ADE4
    b lbl_8012ACA4
lbl_8012ABAC:
    lwz r4, 0xd4(r29)
    lis r3, 0x4330
    lwz r0, 0xd8(r29)
    xoris r4, r4, 0x8000
    stw r3, 0x60(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_8027AAF8(r2)
    stw r4, 0x64(r1)
    lfs f9, lbl_8027AA94(r2)
    lfd f0, 0x60(r1)
    stw r0, 0x6c(r1)
    fsubs f1, f0, f2
    lfs f5, lbl_8027AAE0(r2)
    stw r3, 0x68(r1)
    lfs f10, 0x14(r1)
    lfd f0, 0x68(r1)
    lfs f6, 0xac(r29)
    fsubs f0, f0, f2
    lfs f8, 0x18(r1)
    lfs f4, 0xb0(r29)
    lfs f2, 0x8(r1)
    fdivs f13, f1, f0
    lfs f7, 0x1c(r1)
    lfs f3, 0xb4(r29)
    lfs f0, 0xc(r1)
    lfs f1, 0x10(r1)
    fsubs f9, f9, f13
    fmuls f29, f13, f13
    fmuls f12, f9, f9
    fmuls f5, f5, f9
    fmuls f2, f2, f29
    fmuls f11, f10, f12
    fmuls f13, f5, f13
    fmuls f10, f8, f12
    stfs f2, 0x2c(r1)
    fmuls f9, f7, f12
    fmuls f5, f6, f13
    stfs f11, 0x44(r1)
    fmuls f8, f4, f13
    fmuls f7, f3, f13
    stfs f10, 0x48(r1)
    fadds f4, f11, f5
    fmuls f6, f0, f29
    stfs f9, 0x4c(r1)
    fadds f3, f10, f8
    fadds f0, f4, f2
    stfs f5, 0x38(r1)
    fmuls f5, f1, f29
    fadds f2, f9, f7
    stfs f8, 0x3c(r1)
    fadds f1, f3, f6
    stfs f0, 0x98(r29)
    fadds f0, f2, f5
    stfs f1, 0x9c(r29)
    stfs f7, 0x40(r1)
    stfs f6, 0x30(r1)
    stfs f5, 0x34(r1)
    stfs f4, 0x44(r1)
    stfs f3, 0x48(r1)
    stfs f2, 0x4c(r1)
    stfs f0, 0xa0(r29)
    b lbl_8012ADE4
lbl_8012ACA4:
    lwz r4, 0xd4(r29)
    lis r3, 0x4330
    lwz r0, 0xd8(r29)
    xoris r4, r4, 0x8000
    stw r3, 0x68(r1)
    xoris r0, r0, 0x8000
    lfd f3, lbl_8027AAF8(r2)
    stw r4, 0x6c(r1)
    lfs f0, lbl_8027AA94(r2)
    lfd f1, 0x68(r1)
    stw r0, 0x64(r1)
    fsubs f2, f1, f3
    lfs f10, lbl_8027AAE4(r2)
    stw r3, 0x60(r1)
    lfs f29, 0x14(r1)
    lfd f1, 0x60(r1)
    lfs f11, 0xac(r29)
    fsubs f1, f1, f3
    lfs f7, 0xb8(r29)
    lfs f3, 0x8(r1)
    lfs f12, 0x18(r1)
    fdivs f26, f2, f1
    lfs f9, 0xb0(r29)
    lfs f4, 0xbc(r29)
    lfs f2, 0xc(r1)
    lfs f13, 0x1c(r1)
    lfs f8, 0xb4(r29)
    fsubs f30, f0, f26
    lfs f5, 0xc0(r29)
    fmuls f27, f26, f26
    lfs f1, 0x10(r1)
    fmuls f28, f30, f30
    fmuls f0, f26, f27
    fmuls f6, f10, f30
    fmuls f31, f30, f28
    fmuls f10, f10, f28
    fmuls f27, f6, f27
    fmuls f30, f29, f31
    fmuls f28, f26, f10
    fmuls f6, f7, f27
    fmuls f10, f3, f0
    stfs f30, 0x44(r1)
    fmuls f7, f11, f28
    fmuls f29, f12, f31
    stfs f6, 0x2c(r1)
    fmuls f12, f9, f28
    fmuls f3, f4, f27
    stfs f7, 0x38(r1)
    fmuls f9, f2, f0
    fadds f7, f30, f7
    stfs f29, 0x48(r1)
    fadds f4, f6, f10
    fmuls f13, f13, f31
    stfs f3, 0x30(r1)
    fmuls f11, f8, f28
    fmuls f2, f5, f27
    stfs f12, 0x3c(r1)
    fmuls f8, f1, f0
    fadds f6, f29, f12
    stfs f13, 0x4c(r1)
    fadds f3, f3, f9
    fadds f0, f7, f4
    stfs f2, 0x34(r1)
    fadds f5, f13, f11
    fadds f2, f2, f8
    stfs f11, 0x40(r1)
    fadds f1, f6, f3
    stfs f0, 0x98(r29)
    fadds f0, f5, f2
    stfs f1, 0x9c(r29)
    stfs f10, 0x20(r1)
    stfs f9, 0x24(r1)
    stfs f8, 0x28(r1)
    stfs f7, 0x44(r1)
    stfs f6, 0x48(r1)
    stfs f5, 0x4c(r1)
    stfs f4, 0x2c(r1)
    stfs f3, 0x30(r1)
    stfs f2, 0x34(r1)
    stfs f0, 0xa0(r29)
lbl_8012ADE4:
    lwz r3, 0x24(r26)
    subic. r9, r3, 0x1
    mulli r7, r9, 0xc
    mr r3, r9
    ble lbl_8012AF10
    srwi. r0, r9, 2
    mtctr r0
    beq lbl_8012AED4
lbl_8012AE04:
    subi r4, r9, 0x1
    lwz r8, 0x54(r29)
    mulli r0, r4, 0xc
    add r5, r8, r7
    subi r4, r9, 0x2
    add r6, r8, r0
    subi r7, r7, 0xc
    lfs f0, 0x0(r6)
    mulli r0, r4, 0xc
    subi r4, r9, 0x3
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x8(r5)
    lwz r8, 0x54(r29)
    add r6, r8, r0
    add r5, r8, r7
    lfs f0, 0x0(r6)
    mulli r0, r4, 0xc
    subi r4, r9, 0x4
    stfs f0, 0x0(r5)
    subi r7, r7, 0xc
    subi r9, r9, 0x4
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x8(r5)
    lwz r8, 0x54(r29)
    add r6, r8, r0
    add r5, r8, r7
    lfs f0, 0x0(r6)
    mulli r0, r4, 0xc
    subi r7, r7, 0xc
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x8(r5)
    lwz r8, 0x54(r29)
    add r6, r8, r0
    add r5, r8, r7
    lfs f0, 0x0(r6)
    subi r7, r7, 0xc
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x8(r5)
    bdnz lbl_8012AE04
    andi. r3, r3, 0x3
    beq lbl_8012AF10
lbl_8012AED4:
    mtctr r3
lbl_8012AED8:
    subi r4, r9, 0x1
    lwz r8, 0x54(r29)
    mulli r0, r4, 0xc
    subi r9, r9, 0x1
    add r5, r8, r7
    subi r7, r7, 0xc
    add r6, r8, r0
    lfs f0, 0x0(r6)
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x8(r5)
    bdnz lbl_8012AED8
lbl_8012AF10:
    mulli r4, r9, 0xc
    lwz r5, 0x54(r29)
    lis r0, 0x4330
    lfs f0, 0x98(r29)
    lis r3, 0x2aab
    stw r0, 0x68(r1)
    add r4, r5, r4
    lfd f2, lbl_8027AAF8(r2)
    stfs f0, 0x0(r4)
    subi r3, r3, 0x5555
    lfs f3, lbl_8027AA94(r2)
    lfs f1, 0x9c(r29)
    lfs f0, lbl_8027AA8C(r2)
    stfs f1, 0x4(r4)
    lfs f1, 0xa0(r29)
    stfs f1, 0x8(r4)
    lwz r4, 0x28(r26)
    lwz r0, 0xd4(r29)
    subi r4, r4, 0x1
    xoris r4, r4, 0x8000
    stw r4, 0x6c(r1)
    mulhw r3, r3, r0
    lfd f1, 0x68(r1)
    fsubs f1, f1, f2
    srwi r0, r3, 31
    add. r0, r3, r0
    fdivs f1, f3, f1
    bgt lbl_8012AF88
    li r0, 0x0
    b lbl_8012AF98
lbl_8012AF88:
    lwz r3, 0x24(r26)
    cmpw r0, r3
    blt lbl_8012AF98
    subi r0, r3, 0x1
lbl_8012AF98:
    mulli r31, r0, 0xc
    li r5, 0x0
    lfs f29, lbl_8027AA94(r2)
    lfs f13, lbl_8027AAE0(r2)
    mr r4, r5
    b lbl_8012B07C
lbl_8012AFB0:
    fsubs f5, f29, f0
    lwz r3, 0x54(r29)
    lfs f6, 0x14(r1)
    fmuls f30, f0, f0
    lfs f2, 0x9c(r29)
    add r3, r3, r31
    fmuls f4, f13, f5
    lfs f3, 0x98(r29)
    fmuls f27, f5, f5
    lfs f5, 0x0(r3)
    fmuls f8, f2, f30
    lfs f2, 0x8(r3)
    fmuls f28, f4, f0
    lfs f4, 0x4(r3)
    fmuls f10, f6, f27
    lfs f6, 0x18(r1)
    fmuls f9, f3, f30
    lwz r0, 0x58(r29)
    fmuls f12, f5, f28
    lfs f5, 0x1c(r1)
    fmuls f7, f6, f27
    stfs f10, 0x44(r1)
    fmuls f11, f4, f28
    lfs f3, 0xa0(r29)
    fadds f6, f10, f12
    stfs f7, 0x48(r1)
    fmuls f4, f5, f27
    add r3, r0, r4
    fmuls f10, f2, f28
    stfs f12, 0x38(r1)
    fadds f5, f7, f11
    stfs f4, 0x4c(r1)
    fmuls f7, f3, f30
    addi r4, r4, 0xc
    fadds f2, f6, f9
    stfs f11, 0x3c(r1)
    fadds f4, f4, f10
    stfs f10, 0x40(r1)
    fadds f3, f5, f8
    addi r5, r5, 0x1
    stfs f2, 0x0(r3)
    fadds f0, f0, f1
    fadds f2, f4, f7
    stfs f3, 0x4(r3)
    stfs f9, 0x2c(r1)
    stfs f8, 0x30(r1)
    stfs f7, 0x34(r1)
    stfs f6, 0x44(r1)
    stfs f5, 0x48(r1)
    stfs f4, 0x4c(r1)
    stfs f2, 0x8(r3)
lbl_8012B07C:
    lwz r3, 0x28(r26)
    subi r0, r3, 0x1
    cmpw r5, r0
    blt lbl_8012AFB0
    mulli r0, r0, 0xc
    lwz r4, 0x58(r29)
    lfs f0, 0x98(r29)
    addi r3, r1, 0x50
    add r4, r4, r0
    stfs f0, 0x0(r4)
    lfs f0, 0x9c(r29)
    stfs f0, 0x4(r4)
    lfs f0, 0xa0(r29)
    stfs f0, 0x8(r4)
    lfs f1, 0x14(r1)
    lfs f0, 0x8(r1)
    lfs f3, 0x18(r1)
    lfs f2, 0xc(r1)
    fsubs f4, f1, f0
    lfs f1, 0x1c(r1)
    lfs f0, 0x10(r1)
    fsubs f2, f3, f2
    stfs f4, 0x50(r1)
    fsubs f0, f1, f0
    stfs f2, 0x54(r1)
    stfs f0, 0x58(r1)
    bl fn_80042254
    lwz r0, 0x1b0(r27)
    lis r5, 0x4330
    stw r5, 0x68(r1)
    subf r0, r0, r3
    lfd f3, lbl_8027AAF8(r2)
    xoris r0, r0, 0x8000
    lfs f1, lbl_8027AAE8(r2)
    stw r0, 0x6c(r1)
    lfd f0, 0x68(r1)
    fsubs f0, f0, f3
    stfs f0, 0x164(r29)
    lfs f0, 0x164(r29)
    fmuls f0, f1, f0
    stfs f0, 0x164(r29)
    lwz r3, 0xd4(r29)
    lwz r0, 0xd8(r29)
    cmpw r3, r0
    blt lbl_8012B250
    lwz r3, 0x24(r26)
    li r7, 0x0
    lwz r4, 0x54(r29)
    mr r6, r7
    subi r0, r3, 0x1
    stw r5, 0x68(r1)
    xoris r0, r0, 0x8000
    add r3, r4, r31
    stw r0, 0x6c(r1)
    lfs f5, 0x0(r3)
    lfd f0, 0x68(r1)
    lfs f8, 0x4(r3)
    frsp f2, f5
    fsubs f0, f0, f3
    lfs f7, 0x8(r3)
    lfs f3, lbl_8027AA94(r2)
    frsp f1, f8
    lfs f9, 0x8(r1)
    fdivs f13, f3, f0
    lfs f4, 0x14(r1)
    lfs f10, 0xc(r1)
    lfs f3, 0x18(r1)
    lfs f11, 0x10(r1)
    lfs f0, 0x1c(r1)
    fsubs f4, f4, f9
    lfs f6, lbl_8027AAEC(r2)
    fsubs f3, f3, f10
    stfs f5, 0x44(r1)
    fsubs f0, f0, f11
    lfs f12, lbl_8027AA8C(r2)
    fmadds f5, f6, f4, f9
    stfs f8, 0x48(r1)
    fmadds f3, f6, f3, f10
    fmadds f4, f6, f0, f11
    stfs f7, 0x4c(r1)
    frsp f6, f5
    frsp f8, f3
    stfs f5, 0x38(r1)
    frsp f9, f4
    frsp f0, f7
    stfs f3, 0x3c(r1)
    fsubs f5, f2, f6
    fsubs f3, f1, f8
    stfs f4, 0x40(r1)
    fsubs f1, f0, f9
    b lbl_8012B214
lbl_8012B1E8:
    lwz r0, 0x54(r29)
    fmadds f4, f12, f5, f6
    fmadds f2, f12, f3, f8
    addi r7, r7, 0x1
    add r3, r0, r6
    fmadds f0, f12, f1, f9
    stfs f4, 0x0(r3)
    fadds f12, f12, f13
    stfs f2, 0x4(r3)
    addi r6, r6, 0xc
    stfs f0, 0x8(r3)
lbl_8012B214:
    lwz r3, 0x24(r26)
    subi r0, r3, 0x1
    cmpw r7, r0
    blt lbl_8012B1E8
    mulli r3, r0, 0xc
    lwz r4, 0x54(r29)
    lfs f0, 0x44(r1)
    li r0, 0x2
    lfs f1, 0x48(r1)
    add r3, r4, r3
    stfs f0, 0x0(r3)
    lfs f0, 0x4c(r1)
    stfs f1, 0x4(r3)
    stfs f0, 0x8(r3)
    stw r0, 0x2c(r29)
lbl_8012B250:
    addi r28, r28, 0x1
    b lbl_8012BAC8
lbl_8012B258:
    lwz r0, 0x28(r31)
    cmpwi r0, 0x9
    beq lbl_8012B268
    b lbl_8012B488
lbl_8012B268:
    lbz r5, 0x138(r31)
    mtctr r5
    cmpwi r5, 0x0
    ble lbl_8012B394
lbl_8012B278:
    lwz r7, 0x140(r31)
    lwz r6, 0x4(r27)
    lwz r4, 0x4(r7)
    cmpw r4, r6
    beq lbl_8012B358
    lwz r3, 0x0(r7)
    clrlwi. r0, r3, 31
    beq lbl_8012B358
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_8012B358
    lwz r0, 0x24(r29)
    andi. r0, r0, 0x9
    bne lbl_8012B338
    lbz r0, 0x139(r29)
    cmpw r0, r4
    bne lbl_8012B358
    lwz r0, 0x14c(r7)
    rlwinm. r0, r0, 0, 18, 18
    bne lbl_8012B2CC
    stw r7, 0x10(r26)
    b lbl_8012B394
lbl_8012B2CC:
    mr r3, r29
    mtctr r5
    cmpwi r5, 0x0
    ble lbl_8012B394
lbl_8012B2DC:
    lwz r4, 0x140(r3)
    cmplwi r4, 0x0
    beq lbl_8012B32C
    lwz r0, 0x4(r4)
    cmpw r0, r6
    beq lbl_8012B32C
    lwz r5, 0x0(r4)
    rlwinm. r0, r5, 0, 7, 7
    bne lbl_8012B32C
    clrlwi. r0, r5, 31
    beq lbl_8012B32C
    rlwinm. r0, r5, 0, 27, 27
    bne lbl_8012B32C
    lwz r0, 0x14c(r4)
    rlwinm. r0, r0, 0, 18, 18
    bne lbl_8012B32C
    lwz r31, 0x110(r4)
    lwz r25, 0x114(r4)
    stw r4, 0x10(r26)
    b lbl_8012B364
lbl_8012B32C:
    addi r3, r3, 0x4
    bdnz lbl_8012B2DC
    b lbl_8012B394
lbl_8012B338:
    lwz r3, 0x13c(r29)
    lwz r0, 0x4(r3)
    cmpw r4, r0
    bne lbl_8012B358
    lwz r31, 0x110(r3)
    lwz r25, 0x114(r3)
    stw r3, 0x10(r26)
    b lbl_8012B364
lbl_8012B358:
    addi r31, r31, 0x4
    bdnz lbl_8012B278
    b lbl_8012B394
lbl_8012B364:
    lwz r3, 0x114(r27)
    li r5, 0x0
    lwz r4, 0x110(r27)
    li r6, -0x1
    bl fn_80114B0C
    stw r3, 0x34(r29)
    mr r3, r25
    mr r4, r31
    li r5, 0x0
    li r6, -0x1
    bl fn_80114B0C
    stw r3, 0x38(r29)
lbl_8012B394:
    lwz r4, 0x34(r29)
    addi r3, r1, 0x50
    lfs f2, 0xc(r4)
    stfs f2, 0x14(r1)
    lfs f1, 0x1c(r4)
    stfs f1, 0x18(r1)
    lfs f4, 0x2c(r4)
    stfs f4, 0x1c(r1)
    lwz r4, 0x38(r29)
    lfs f0, 0xc(r4)
    stfs f0, 0x8(r1)
    fsubs f2, f2, f0
    lfs f0, 0x1c(r4)
    stfs f0, 0xc(r1)
    fsubs f1, f1, f0
    lfs f3, 0x2c(r4)
    fsubs f0, f4, f3
    stfs f3, 0x10(r1)
    stfs f2, 0x50(r1)
    stfs f1, 0x54(r1)
    stfs f0, 0x58(r1)
    bl fn_80042254
    lwz r4, 0x1b0(r27)
    lis r0, 0x4330
    neg r31, r3
    stw r0, 0x68(r1)
    subf r0, r4, r3
    lfd f2, lbl_8027AAF8(r2)
    xoris r0, r0, 0x8000
    lfs f1, lbl_8027AAE8(r2)
    stw r0, 0x6c(r1)
    mr r4, r31
    addi r3, r1, 0x14
    addi r5, r29, 0x3c
    lfd f0, 0x68(r1)
    fsubs f0, f0, f2
    stfs f0, 0x164(r29)
    lfs f0, 0x164(r29)
    fmuls f0, f1, f0
    stfs f0, 0x164(r29)
    lwz r6, 0x168(r29)
    stw r31, 0xf0(r6)
    bl fn_800E3ED4
    mr r4, r31
    addi r3, r1, 0x8
    addi r5, r29, 0x48
    bl fn_800E3ED4
    li r3, 0x0
    bl fn_80062090
    lfs f4, lbl_8027AAD0(r2)
    addi r3, r29, 0x98
    lfs f2, lbl_8027AA94(r2)
    addi r4, r1, 0x8
    fadds f0, f4, f1
    lfs f3, lbl_8027AAF0(r2)
    fmr f1, f4
    stfs f0, 0xbc(r29)
    stfs f0, 0xb0(r29)
    stfs f0, 0xc(r1)
    stfs f0, 0x18(r1)
    bl fn_800E3F50
lbl_8012B488:
    lwz r3, 0x24(r26)
    subic. r9, r3, 0x1
    mulli r7, r9, 0xc
    mr r3, r9
    ble lbl_8012B5B4
    srwi. r0, r9, 2
    mtctr r0
    beq lbl_8012B578
lbl_8012B4A8:
    subi r4, r9, 0x1
    lwz r8, 0x54(r29)
    mulli r0, r4, 0xc
    add r5, r8, r7
    subi r4, r9, 0x2
    add r6, r8, r0
    subi r7, r7, 0xc
    lfs f0, 0x0(r6)
    mulli r0, r4, 0xc
    subi r4, r9, 0x3
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x8(r5)
    lwz r8, 0x54(r29)
    add r6, r8, r0
    add r5, r8, r7
    lfs f0, 0x0(r6)
    mulli r0, r4, 0xc
    subi r4, r9, 0x4
    stfs f0, 0x0(r5)
    subi r7, r7, 0xc
    subi r9, r9, 0x4
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x8(r5)
    lwz r8, 0x54(r29)
    add r6, r8, r0
    add r5, r8, r7
    lfs f0, 0x0(r6)
    mulli r0, r4, 0xc
    subi r7, r7, 0xc
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x8(r5)
    lwz r8, 0x54(r29)
    add r6, r8, r0
    add r5, r8, r7
    lfs f0, 0x0(r6)
    subi r7, r7, 0xc
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x8(r5)
    bdnz lbl_8012B4A8
    andi. r3, r3, 0x3
    beq lbl_8012B5B4
lbl_8012B578:
    mtctr r3
lbl_8012B57C:
    subi r4, r9, 0x1
    lwz r8, 0x54(r29)
    mulli r0, r4, 0xc
    subi r9, r9, 0x1
    add r5, r8, r7
    subi r7, r7, 0xc
    add r6, r8, r0
    lfs f0, 0x0(r6)
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x8(r5)
    bdnz lbl_8012B57C
lbl_8012B5B4:
    mulli r4, r9, 0xc
    lwz r5, 0x54(r29)
    lis r0, 0x4330
    lfs f0, 0x98(r29)
    lis r3, 0x2aab
    stw r0, 0x68(r1)
    add r4, r5, r4
    lfd f2, lbl_8027AAF8(r2)
    stfs f0, 0x0(r4)
    subi r3, r3, 0x5555
    lfs f3, lbl_8027AA94(r2)
    lfs f1, 0x9c(r29)
    lfs f0, lbl_8027AA8C(r2)
    stfs f1, 0x4(r4)
    lfs f1, 0xa0(r29)
    stfs f1, 0x8(r4)
    lwz r4, 0x28(r26)
    lwz r0, 0xd4(r29)
    subi r4, r4, 0x1
    xoris r4, r4, 0x8000
    stw r4, 0x6c(r1)
    mulhw r3, r3, r0
    lfd f1, 0x68(r1)
    fsubs f1, f1, f2
    srwi r0, r3, 31
    add. r0, r3, r0
    fdivs f1, f3, f1
    bgt lbl_8012B62C
    li r0, 0x0
    b lbl_8012B63C
lbl_8012B62C:
    lwz r3, 0x24(r26)
    cmpw r0, r3
    blt lbl_8012B63C
    subi r0, r3, 0x1
lbl_8012B63C:
    mulli r5, r0, 0xc
    li r6, 0x0
    lfs f29, lbl_8027AA94(r2)
    lfs f13, lbl_8027AAE0(r2)
    mr r4, r6
    b lbl_8012B720
lbl_8012B654:
    fsubs f5, f29, f0
    lwz r3, 0x54(r29)
    lfs f6, 0x14(r1)
    fmuls f30, f0, f0
    lfs f2, 0x9c(r29)
    add r3, r3, r5
    fmuls f4, f13, f5
    lfs f3, 0x98(r29)
    fmuls f27, f5, f5
    lfs f5, 0x0(r3)
    fmuls f8, f2, f30
    lfs f2, 0x8(r3)
    fmuls f28, f4, f0
    lfs f4, 0x4(r3)
    fmuls f10, f6, f27
    lfs f6, 0x18(r1)
    fmuls f9, f3, f30
    lwz r0, 0x58(r29)
    fmuls f12, f5, f28
    lfs f5, 0x1c(r1)
    fmuls f7, f6, f27
    stfs f10, 0x44(r1)
    fmuls f11, f4, f28
    lfs f3, 0xa0(r29)
    fadds f6, f10, f12
    stfs f7, 0x48(r1)
    fmuls f4, f5, f27
    add r3, r0, r4
    fmuls f10, f2, f28
    stfs f12, 0x38(r1)
    fadds f5, f7, f11
    stfs f4, 0x4c(r1)
    fmuls f7, f3, f30
    addi r4, r4, 0xc
    fadds f2, f6, f9
    stfs f11, 0x3c(r1)
    fadds f4, f4, f10
    stfs f10, 0x40(r1)
    fadds f3, f5, f8
    addi r6, r6, 0x1
    stfs f2, 0x0(r3)
    fadds f0, f0, f1
    fadds f2, f4, f7
    stfs f3, 0x4(r3)
    stfs f9, 0x2c(r1)
    stfs f8, 0x30(r1)
    stfs f7, 0x34(r1)
    stfs f6, 0x44(r1)
    stfs f5, 0x48(r1)
    stfs f4, 0x4c(r1)
    stfs f2, 0x8(r3)
lbl_8012B720:
    lwz r3, 0x28(r26)
    subi r0, r3, 0x1
    cmpw r6, r0
    blt lbl_8012B654
    mulli r0, r0, 0xc
    lwz r3, 0x58(r29)
    lfs f0, 0x98(r29)
    addi r28, r28, 0x1
    add r3, r3, r0
    stfs f0, 0x0(r3)
    lfs f0, 0x9c(r29)
    stfs f0, 0x4(r3)
    lfs f0, 0xa0(r29)
    stfs f0, 0x8(r3)
    lwz r3, 0xd4(r29)
    addi r0, r3, 0x1
    stw r0, 0xd4(r29)
    b lbl_8012BAC8
lbl_8012B768:
    lwz r3, 0x24(r26)
    subic. r9, r3, 0x1
    mulli r7, r9, 0xc
    mr r3, r9
    ble lbl_8012B894
    srwi. r0, r9, 2
    mtctr r0
    beq lbl_8012B858
lbl_8012B788:
    subi r4, r9, 0x1
    lwz r8, 0x54(r29)
    mulli r0, r4, 0xc
    add r5, r8, r7
    subi r4, r9, 0x2
    add r6, r8, r0
    subi r7, r7, 0xc
    lfs f0, 0x0(r6)
    mulli r0, r4, 0xc
    subi r4, r9, 0x3
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x8(r5)
    lwz r8, 0x54(r29)
    add r6, r8, r0
    add r5, r8, r7
    lfs f0, 0x0(r6)
    mulli r0, r4, 0xc
    subi r4, r9, 0x4
    stfs f0, 0x0(r5)
    subi r7, r7, 0xc
    subi r9, r9, 0x4
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x8(r5)
    lwz r8, 0x54(r29)
    add r6, r8, r0
    add r5, r8, r7
    lfs f0, 0x0(r6)
    mulli r0, r4, 0xc
    subi r7, r7, 0xc
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x8(r5)
    lwz r8, 0x54(r29)
    add r6, r8, r0
    add r5, r8, r7
    lfs f0, 0x0(r6)
    subi r7, r7, 0xc
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x8(r5)
    bdnz lbl_8012B788
    andi. r3, r3, 0x3
    beq lbl_8012B894
lbl_8012B858:
    mtctr r3
lbl_8012B85C:
    subi r4, r9, 0x1
    lwz r8, 0x54(r29)
    mulli r0, r4, 0xc
    subi r9, r9, 0x1
    add r5, r8, r7
    subi r7, r7, 0xc
    add r6, r8, r0
    lfs f0, 0x0(r6)
    stfs f0, 0x0(r5)
    lfs f0, 0x4(r6)
    stfs f0, 0x4(r5)
    lfs f0, 0x8(r6)
    stfs f0, 0x8(r5)
    bdnz lbl_8012B85C
lbl_8012B894:
    lwz r3, 0x34(r29)
    addi r4, r29, 0x3c
    addi r5, r1, 0x14
    bl PSMTXMultVec
    lwz r3, 0x38(r29)
    addi r4, r29, 0x48
    addi r5, r1, 0x8
    bl PSMTXMultVec
    lfs f2, 0x8(r1)
    li r3, 0x0
    lfs f0, 0x14(r1)
    lfs f1, lbl_8027AAEC(r2)
    fsubs f0, f0, f2
    lwz r4, 0x54(r29)
    fmadds f0, f1, f0, f2
    stfs f0, 0x0(r4)
    lfs f2, 0xc(r1)
    lfs f0, 0x18(r1)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x4(r4)
    lfs f2, 0x10(r1)
    lfs f0, 0x1c(r1)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x8(r4)
    bl fn_80062090
    lfs f0, lbl_8027AAD0(r2)
    addi r3, r1, 0x50
    lwz r4, 0x54(r29)
    fadds f5, f0, f1
    stfs f5, 0x4(r4)
    fsubs f2, f5, f5
    lfs f4, 0x14(r1)
    lfs f3, 0x8(r1)
    lfs f1, 0x1c(r1)
    lfs f0, 0x10(r1)
    fsubs f3, f4, f3
    stfs f5, 0xc(r1)
    fsubs f0, f1, f0
    stfs f5, 0x18(r1)
    stfs f3, 0x50(r1)
    stfs f2, 0x54(r1)
    stfs f0, 0x58(r1)
    bl fn_80042254
    lwz r4, 0x1b0(r27)
    lis r0, 0x4330
    li r6, 0x0
    stw r0, 0x68(r1)
    subf r3, r4, r3
    lfd f3, lbl_8027AAF8(r2)
    xoris r3, r3, 0x8000
    lfs f2, lbl_8027AAE8(r2)
    stw r3, 0x6c(r1)
    mr r5, r6
    lfs f29, lbl_8027AA94(r2)
    lfd f0, 0x68(r1)
    stw r0, 0x60(r1)
    fsubs f1, f0, f3
    lfs f0, lbl_8027AA8C(r2)
    lfs f13, lbl_8027AAE0(r2)
    stfs f1, 0x164(r29)
    lfs f1, 0x164(r29)
    fmuls f1, f2, f1
    stfs f1, 0x164(r29)
    lwz r3, 0x28(r26)
    subi r0, r3, 0x1
    xoris r0, r0, 0x8000
    stw r0, 0x64(r1)
    lfd f1, 0x60(r1)
    fsubs f1, f1, f3
    fdivs f1, f29, f1
    b lbl_8012BA90
lbl_8012B9B8:
    fsubs f4, f29, f0
    lwz r3, 0x24(r26)
    fmuls f27, f0, f0
    lfs f2, 0x8(r1)
    subi r3, r3, 0x1
    lwz r4, 0x54(r29)
    fmuls f3, f13, f4
    mulli r3, r3, 0xc
    fmuls f5, f4, f4
    lfs f4, 0x14(r1)
    fmuls f9, f2, f27
    lwz r0, 0x58(r29)
    add r3, r4, r3
    fmuls f8, f3, f0
    fmuls f7, f4, f5
    lfs f2, 0x0(r3)
    lfs f3, 0x18(r1)
    add r4, r0, r5
    fmuls f12, f2, f8
    fmuls f30, f3, f5
    lfs f2, 0x4(r3)
    fadds f0, f0, f1
    lfs f4, 0x1c(r1)
    fadds f6, f7, f12
    fmuls f11, f2, f8
    fmuls f31, f4, f5
    lfs f3, 0x8(r3)
    stfs f7, 0x44(r1)
    addi r5, r5, 0xc
    fmuls f10, f3, f8
    lfs f2, 0xc(r1)
    lfs f3, 0x10(r1)
    fadds f5, f30, f11
    fmuls f8, f2, f27
    stfs f30, 0x48(r1)
    fmuls f7, f3, f27
    addi r6, r6, 0x1
    fadds f2, f6, f9
    fadds f4, f31, f10
    stfs f31, 0x4c(r1)
    fadds f3, f5, f8
    stfs f2, 0x0(r4)
    fadds f2, f4, f7
    stfs f3, 0x4(r4)
    stfs f12, 0x38(r1)
    stfs f11, 0x3c(r1)
    stfs f10, 0x40(r1)
    stfs f9, 0x2c(r1)
    stfs f8, 0x30(r1)
    stfs f7, 0x34(r1)
    stfs f6, 0x44(r1)
    stfs f5, 0x48(r1)
    stfs f4, 0x4c(r1)
    stfs f2, 0x8(r4)
lbl_8012BA90:
    lwz r3, 0x28(r26)
    subi r0, r3, 0x1
    cmpw r6, r0
    blt lbl_8012B9B8
    mulli r0, r0, 0xc
    lwz r3, 0x58(r29)
    lfs f0, 0x8(r1)
    addi r28, r28, 0x1
    add r3, r3, r0
    stfs f0, 0x0(r3)
    lfs f0, 0xc(r1)
    stfs f0, 0x4(r3)
    lfs f0, 0x10(r1)
    stfs f0, 0x8(r3)
lbl_8012BAC8:
    lwz r30, 0x8(r30)
lbl_8012BACC:
    lwz r31, 0x0(r30)
    cmplwi r31, 0x1
    bne lbl_8012AB08
    mr r3, r28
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
    lmw r25, 0x74(r1)
    lwz r0, 0xf4(r1)
    mtlr r0
    addi r1, r1, 0xf0
    blr
}

asm void fn_8012BB20() {
    nofralloc
    lis r5, lbl_8022342C@ha
    lwz r7, 0x44(r3)
    addi r3, r5, lbl_8022342C@l
    b lbl_8012BB64
lbl_8012BB30:
    lwz r6, 0x30(r5)
    cmpwi r6, 0x0
    blt lbl_8012BB48
    lwz r0, 0x68(r3)
    cmpw r6, r0
    bne lbl_8012BB60
lbl_8012BB48:
    lwz r0, 0x0(r4)
    stw r0, 0x134(r5)
    stw r0, 0x130(r5)
    lwz r0, 0x24(r5)
    ori r0, r0, 0x2
    stw r0, 0x24(r5)
lbl_8012BB60:
    lwz r7, 0x8(r7)
lbl_8012BB64:
    lwz r5, 0x0(r7)
    cmplwi r5, 0x1
    bne lbl_8012BB30
    blr
}

asm void fn_8012BB74() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stmw r20, 0x50(r1)
    mr r21, r3
    mr r22, r4
    lwz r27, 0xc(r3)
    li r3, 0x0
    bl fn_8001D71C
    lwz r5, 0x28(r3)
    lwz r4, 0x24(r3)
    addi r3, r1, 0x38
    lfs f0, 0xc(r5)
    lfs f1, 0xc(r4)
    fsubs f0, f1, f0
    stfs f0, 0x38(r1)
    lfs f1, 0x10(r4)
    lfs f0, 0x10(r5)
    fsubs f0, f1, f0
    stfs f0, 0x3c(r1)
    lfs f1, 0x14(r4)
    lfs f0, 0x14(r5)
    fsubs f0, f1, f0
    stfs f0, 0x40(r1)
    bl PSVECMag
    lfs f0, lbl_8027AA8C(r2)
    fcmpu cr0, f0, f1
    beq lbl_8012BC14
    lfs f0, lbl_8027AA94(r2)
    lfs f2, 0x38(r1)
    fdivs f3, f0, f1
    lfs f1, 0x3c(r1)
    lfs f0, 0x40(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    b lbl_8012BC58
lbl_8012BC14:
    lfs f1, 0x38(r1)
    addi r3, r1, 0x38
    lfs f0, lbl_8027AA98(r2)
    fadds f0, f1, f0
    stfs f0, 0x38(r1)
    bl PSVECMag
    lfs f0, lbl_8027AA94(r2)
    lfs f2, 0x38(r1)
    fdivs f3, f0, f1
    lfs f1, 0x3c(r1)
    lfs f0, 0x40(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
lbl_8012BC58:
    lwz r0, 0x878(r27)
    cmpwi r0, 0x0
    beq lbl_8012BC9C
    lwz r3, 0x114(r27)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_8012BCD0
    lfs f2, 0x20(r1)
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fneg f2, f2
    fneg f1, f1
    fneg f0, f0
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    b lbl_8012BCD0
lbl_8012BC9C:
    lwz r3, 0x114(r27)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8012BCD0
    lfs f2, 0x20(r1)
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fneg f2, f2
    fneg f1, f1
    fneg f0, f0
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
lbl_8012BCD0:
    lis r3, lbl_8022342C@ha
    lwz r29, 0x50(r21)
    mr r30, r22
    li r24, 0x0
    addi r31, r3, lbl_8022342C@l
    b lbl_8012CA60
lbl_8012BCE8:
    lwz r0, 0x24(r3)
    mr r28, r3
    rlwinm. r0, r0, 0, 26, 26
    bne lbl_8012CA5C
    lwz r0, 0x4(r30)
    cmpwi r0, 0x4
    bge lbl_8012BD18
    cmpwi r0, 0x2
    bge lbl_8012BD64
    cmpwi r0, 0x0
    bge lbl_8012BD24
    b lbl_8012BD80
lbl_8012BD18:
    cmpwi r0, 0x9
    beq lbl_8012BD44
    b lbl_8012BD80
lbl_8012BD24:
    lwz r0, 0x40(r27)
    cmplwi r0, 0x0
    stw r0, 0x10(r21)
    beq lbl_8012CA48
    lwz r3, 0x10(r21)
    lwz r26, 0x110(r3)
    lwz r25, 0x114(r3)
    b lbl_8012BD80
lbl_8012BD44:
    lwz r0, 0x40(r27)
    cmplwi r0, 0x0
    stw r0, 0x10(r21)
    beq lbl_8012CA48
    lwz r3, 0x10(r21)
    lwz r26, 0x110(r3)
    lwz r25, 0x114(r3)
    b lbl_8012BD80
lbl_8012BD64:
    lwz r0, 0x954(r27)
    cmplwi r0, 0x0
    stw r0, 0x10(r21)
    beq lbl_8012CA48
    lwz r3, 0x10(r21)
    lwz r26, 0x110(r3)
    lwz r25, 0x114(r3)
lbl_8012BD80:
    lwz r0, 0x4(r30)
    cmpwi r0, 0x3
    beq lbl_8012C1A0
    bge lbl_8012BDA8
    cmpwi r0, 0x1
    beq lbl_8012C1A0
    bge lbl_8012BDB4
    cmpwi r0, 0x0
    bge lbl_8012BDB4
    b lbl_8012CA48
lbl_8012BDA8:
    cmpwi r0, 0x9
    beq lbl_8012C66C
    b lbl_8012CA48
lbl_8012BDB4:
    li r4, 0x0
    lfd f2, lbl_8027AB00(r2)
    stw r4, 0x2c(r28)
    li r0, -0x1
    lfd f0, lbl_8027AB08(r2)
    li r6, -0x1
    lwz r3, 0x4(r30)
    stw r3, 0x28(r28)
    lwz r3, 0x8(r30)
    stw r3, 0x24(r28)
    stw r4, 0xd4(r28)
    lwz r3, 0xc(r30)
    stw r3, 0xd8(r28)
    lfs f1, 0x10(r30)
    fmul f1, f2, f1
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xd0(r28)
    lbz r3, 0x14(r30)
    stb r3, 0x121(r28)
    lbz r3, 0x15(r30)
    stb r3, 0x122(r28)
    lbz r3, 0x16(r30)
    stb r3, 0x123(r28)
    lbz r3, 0x17(r30)
    stb r3, 0x124(r28)
    stw r0, 0x128(r28)
    lwz r3, 0x114(r27)
    lwz r4, 0x110(r27)
    lwz r5, 0x18(r30)
    bl fn_80114B0C
    stw r3, 0x34(r28)
    mr r3, r25
    mr r4, r26
    li r6, -0x1
    lwz r5, 0x1c(r30)
    bl fn_80114B0C
    stw r3, 0x38(r28)
    li r0, -0x1
    lfd f3, lbl_8027AB00(r2)
    addi r4, r28, 0x3c
    lfs f0, 0x20(r30)
    addi r5, r1, 0x14
    lfs f1, lbl_8027AA8C(r2)
    fmul f2, f3, f0
    lfs f0, lbl_8027AA94(r2)
    frsp f2, f2
    stfs f2, 0xa4(r28)
    lfs f2, 0x24(r30)
    fmul f2, f3, f2
    frsp f2, f2
    stfs f2, 0xa8(r28)
    stfs f1, 0x164(r28)
    stfs f0, 0x12c(r28)
    stw r0, 0x30(r28)
    stfs f1, 0x3c(r28)
    stfs f1, 0x40(r28)
    stfs f1, 0x44(r28)
    stfs f1, 0x48(r28)
    stfs f1, 0x4c(r28)
    stfs f1, 0x50(r28)
    lwz r3, 0x34(r28)
    bl PSMTXMultVec
    lwz r3, 0x38(r28)
    addi r4, r28, 0x48
    addi r5, r1, 0x8
    bl PSMTXMultVec
    li r5, 0x0
    li r4, 0x0
    b lbl_8012BEF4
lbl_8012BECC:
    lwz r0, 0x54(r28)
    addi r5, r5, 0x1
    lfs f0, 0x14(r1)
    add r3, r0, r4
    addi r4, r4, 0xc
    stfs f0, 0x0(r3)
    lfs f0, 0x18(r1)
    stfs f0, 0x4(r3)
    lfs f0, 0x1c(r1)
    stfs f0, 0x8(r3)
lbl_8012BEF4:
    lwz r0, 0x24(r21)
    cmpw r5, r0
    blt lbl_8012BECC
    lfs f1, 0x8(r1)
    addi r3, r1, 0x38
    lfs f0, 0x14(r1)
    lfs f3, 0xc(r1)
    lfs f2, 0x18(r1)
    fsubs f4, f1, f0
    lfs f1, 0x10(r1)
    lfs f0, 0x1c(r1)
    fsubs f2, f3, f2
    stfs f4, 0x38(r1)
    fsubs f0, f1, f0
    stfs f2, 0x3c(r1)
    stfs f0, 0x40(r1)
    bl PSVECMag
    lfs f0, lbl_8027AA8C(r2)
    fcmpu cr0, f0, f1
    beq lbl_8012BF74
    lfs f0, lbl_8027AA94(r2)
    lfs f2, 0x38(r1)
    fdivs f3, f0, f1
    lfs f1, 0x3c(r1)
    lfs f0, 0x40(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
    b lbl_8012BFB8
lbl_8012BF74:
    lfs f1, 0x38(r1)
    addi r3, r1, 0x38
    lfs f0, lbl_8027AA98(r2)
    fadds f0, f1, f0
    stfs f0, 0x38(r1)
    bl PSVECMag
    lfs f0, lbl_8027AA94(r2)
    lfs f2, 0x38(r1)
    fdivs f3, f0, f1
    lfs f1, 0x3c(r1)
    lfs f0, 0x40(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
lbl_8012BFB8:
    lfs f6, 0x40(r1)
    addi r3, r1, 0x2c
    lfs f5, 0x24(r1)
    lfs f3, 0x20(r1)
    lfs f7, 0x3c(r1)
    fmuls f0, f6, f5
    lfs f2, 0x28(r1)
    lfs f4, 0x38(r1)
    fmuls f1, f7, f3
    fmsubs f0, f7, f2, f0
    fmuls f2, f4, f2
    fmsubs f1, f4, f5, f1
    stfs f0, 0x2c(r1)
    fmsubs f0, f6, f3, f2
    stfs f1, 0x34(r1)
    stfs f0, 0x30(r1)
    bl PSVECMag
    lfs f0, lbl_8027AA8C(r2)
    fcmpu cr0, f0, f1
    beq lbl_8012C038
    lfs f0, lbl_8027AA94(r2)
    lfs f2, 0x2c(r1)
    fdivs f3, f0, f1
    lfs f1, 0x30(r1)
    lfs f0, 0x34(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
    b lbl_8012C07C
lbl_8012C038:
    lfs f1, 0x2c(r1)
    addi r3, r1, 0x2c
    lfs f0, lbl_8027AA98(r2)
    fadds f0, f1, f0
    stfs f0, 0x2c(r1)
    bl PSVECMag
    lfs f0, lbl_8027AA94(r2)
    lfs f2, 0x2c(r1)
    fdivs f3, f0, f1
    lfs f1, 0x30(r1)
    lfs f0, 0x34(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
lbl_8012C07C:
    lfs f5, 0x8(r1)
    addi r4, r28, 0xc
    lfs f0, 0x14(r1)
    addi r0, r21, 0x3c
    lfs f4, lbl_8027AAEC(r2)
    fsubs f3, f0, f5
    lfs f2, 0x20(r1)
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmadds f3, f4, f3, f5
    stfs f3, 0xac(r28)
    lfs f5, 0xc(r1)
    lfs f3, 0x18(r1)
    fsubs f3, f3, f5
    fmadds f3, f4, f3, f5
    stfs f3, 0xb0(r28)
    lfs f5, 0x10(r1)
    lfs f3, 0x1c(r1)
    fsubs f3, f3, f5
    fmadds f3, f4, f3, f5
    stfs f3, 0xb4(r28)
    lfs f3, 0xa4(r28)
    lfs f5, 0x2c(r1)
    fneg f6, f3
    lfs f4, 0x30(r1)
    lfs f3, 0x34(r1)
    fmuls f5, f5, f6
    fmuls f4, f4, f6
    fmuls f3, f3, f6
    stfs f5, 0x38(r1)
    stfs f4, 0x3c(r1)
    stfs f3, 0x40(r1)
    lfs f3, 0xac(r28)
    fadds f3, f3, f5
    stfs f3, 0xac(r28)
    lfs f4, 0xb0(r28)
    lfs f3, 0x3c(r1)
    fadds f3, f4, f3
    stfs f3, 0xb0(r28)
    lfs f4, 0xb4(r28)
    lfs f3, 0x40(r1)
    fadds f3, f4, f3
    stfs f3, 0xb4(r28)
    lfs f3, 0xa8(r28)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
    lfs f0, 0xac(r28)
    fadds f0, f0, f2
    stfs f0, 0xac(r28)
    lfs f1, 0xb0(r28)
    lfs f0, 0x3c(r1)
    fadds f0, f1, f0
    stfs f0, 0xb0(r28)
    lfs f1, 0xb4(r28)
    lfs f0, 0x40(r1)
    fadds f0, f1, f0
    stfs f0, 0xb4(r28)
    lwz r5, 0x1c(r28)
    lwz r3, 0x20(r28)
    stw r3, 0x8(r5)
    stw r5, 0x4(r3)
    lwz r3, 0x44(r21)
    stw r4, 0x4(r3)
    stw r28, 0xc(r28)
    stw r0, 0x10(r28)
    lwz r0, 0x44(r21)
    stw r0, 0x14(r28)
    stw r4, 0x44(r21)
    b lbl_8012CA48
lbl_8012C1A0:
    li r4, 0x0
    lfd f2, lbl_8027AB00(r2)
    stw r4, 0x2c(r28)
    li r0, -0x1
    lfd f0, lbl_8027AB08(r2)
    li r6, -0x1
    lwz r3, 0x4(r30)
    stw r3, 0x28(r28)
    lwz r3, 0x8(r30)
    stw r3, 0x24(r28)
    stw r4, 0xd4(r28)
    lwz r3, 0xc(r30)
    stw r3, 0xd8(r28)
    lfs f1, 0x10(r30)
    fmul f1, f2, f1
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xd0(r28)
    lbz r3, 0x14(r30)
    stb r3, 0x121(r28)
    lbz r3, 0x15(r30)
    stb r3, 0x122(r28)
    lbz r3, 0x16(r30)
    stb r3, 0x123(r28)
    lbz r3, 0x17(r30)
    stb r3, 0x124(r28)
    stw r0, 0x128(r28)
    lwz r3, 0x114(r27)
    lwz r4, 0x110(r27)
    lwz r5, 0x18(r30)
    bl fn_80114B0C
    stw r3, 0x34(r28)
    mr r3, r25
    mr r4, r26
    li r6, -0x1
    lwz r5, 0x1c(r30)
    bl fn_80114B0C
    stw r3, 0x38(r28)
    li r0, -0x1
    lfd f3, lbl_8027AB00(r2)
    addi r4, r28, 0x3c
    lfs f0, 0x20(r30)
    addi r5, r1, 0x14
    lfs f1, lbl_8027AA8C(r2)
    fmul f2, f3, f0
    lfs f0, lbl_8027AA94(r2)
    frsp f2, f2
    stfs f2, 0xa4(r28)
    lfs f2, 0x24(r30)
    fmul f2, f3, f2
    frsp f2, f2
    stfs f2, 0xa8(r28)
    stfs f1, 0x164(r28)
    stfs f0, 0x12c(r28)
    stw r0, 0x30(r28)
    stfs f1, 0x3c(r28)
    stfs f1, 0x40(r28)
    stfs f1, 0x44(r28)
    stfs f1, 0x48(r28)
    stfs f1, 0x4c(r28)
    stfs f1, 0x50(r28)
    lwz r3, 0x34(r28)
    bl PSMTXMultVec
    lwz r3, 0x38(r28)
    addi r4, r28, 0x48
    addi r5, r1, 0x8
    bl PSMTXMultVec
    li r5, 0x0
    mr r4, r5
    b lbl_8012C2E0
lbl_8012C2B8:
    lwz r0, 0x54(r28)
    addi r5, r5, 0x1
    lfs f0, 0x14(r1)
    add r3, r0, r4
    addi r4, r4, 0xc
    stfs f0, 0x0(r3)
    lfs f0, 0x18(r1)
    stfs f0, 0x4(r3)
    lfs f0, 0x1c(r1)
    stfs f0, 0x8(r3)
lbl_8012C2E0:
    lwz r0, 0x24(r21)
    cmpw r5, r0
    blt lbl_8012C2B8
    lfs f1, 0x8(r1)
    addi r3, r1, 0x38
    lfs f0, 0x14(r1)
    lfs f3, 0xc(r1)
    lfs f2, 0x18(r1)
    fsubs f4, f1, f0
    lfs f1, 0x10(r1)
    lfs f0, 0x1c(r1)
    fsubs f2, f3, f2
    stfs f4, 0x38(r1)
    fsubs f0, f1, f0
    stfs f2, 0x3c(r1)
    stfs f0, 0x40(r1)
    bl PSVECMag
    lfs f0, lbl_8027AA8C(r2)
    fcmpu cr0, f0, f1
    beq lbl_8012C360
    lfs f0, lbl_8027AA94(r2)
    lfs f2, 0x38(r1)
    fdivs f3, f0, f1
    lfs f1, 0x3c(r1)
    lfs f0, 0x40(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
    b lbl_8012C3A4
lbl_8012C360:
    lfs f1, 0x38(r1)
    addi r3, r1, 0x38
    lfs f0, lbl_8027AA98(r2)
    fadds f0, f1, f0
    stfs f0, 0x38(r1)
    bl PSVECMag
    lfs f0, lbl_8027AA94(r2)
    lfs f2, 0x38(r1)
    fdivs f3, f0, f1
    lfs f1, 0x3c(r1)
    lfs f0, 0x40(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
lbl_8012C3A4:
    lfs f6, 0x40(r1)
    addi r3, r1, 0x2c
    lfs f5, 0x24(r1)
    lfs f3, 0x20(r1)
    lfs f7, 0x3c(r1)
    fmuls f0, f6, f5
    lfs f2, 0x28(r1)
    lfs f4, 0x38(r1)
    fmuls f1, f7, f3
    fmsubs f0, f7, f2, f0
    fmuls f2, f4, f2
    fmsubs f1, f4, f5, f1
    stfs f0, 0x2c(r1)
    fmsubs f0, f6, f3, f2
    stfs f1, 0x34(r1)
    stfs f0, 0x30(r1)
    bl PSVECMag
    lfs f0, lbl_8027AA8C(r2)
    fcmpu cr0, f0, f1
    beq lbl_8012C424
    lfs f0, lbl_8027AA94(r2)
    lfs f2, 0x2c(r1)
    fdivs f3, f0, f1
    lfs f1, 0x30(r1)
    lfs f0, 0x34(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
    b lbl_8012C468
lbl_8012C424:
    lfs f1, 0x2c(r1)
    addi r3, r1, 0x2c
    lfs f0, lbl_8027AA98(r2)
    fadds f0, f1, f0
    stfs f0, 0x2c(r1)
    bl PSVECMag
    lfs f0, lbl_8027AA94(r2)
    lfs f2, 0x2c(r1)
    fdivs f3, f0, f1
    lfs f1, 0x30(r1)
    lfs f0, 0x34(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
lbl_8012C468:
    lfs f4, 0x8(r1)
    lfs f0, 0x14(r1)
    lfs f5, lbl_8027AB10(r2)
    fsubs f3, f0, f4
    lfs f2, 0x20(r1)
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmadds f3, f5, f3, f4
    lfs f4, lbl_8027AB14(r2)
    stfs f3, 0xac(r28)
    lfs f6, 0xc(r1)
    lfs f3, 0x18(r1)
    fsubs f3, f3, f6
    fmadds f3, f5, f3, f6
    stfs f3, 0xb0(r28)
    lfs f6, 0x10(r1)
    lfs f3, 0x1c(r1)
    fsubs f3, f3, f6
    fmadds f3, f5, f3, f6
    stfs f3, 0xb4(r28)
    lfs f3, 0xa4(r28)
    lfs f6, 0x2c(r1)
    fneg f7, f3
    lfs f5, 0x30(r1)
    lfs f3, 0x34(r1)
    fmuls f6, f6, f7
    fmuls f5, f5, f7
    fmuls f3, f3, f7
    stfs f6, 0x38(r1)
    stfs f5, 0x3c(r1)
    stfs f3, 0x40(r1)
    lfs f3, 0xac(r28)
    fadds f3, f3, f6
    stfs f3, 0xac(r28)
    lfs f5, 0xb0(r28)
    lfs f3, 0x3c(r1)
    fadds f3, f5, f3
    stfs f3, 0xb0(r28)
    lfs f5, 0xb4(r28)
    lfs f3, 0x40(r1)
    fadds f3, f5, f3
    stfs f3, 0xb4(r28)
    lfs f3, 0xa8(r28)
    fmuls f6, f2, f3
    fmuls f5, f1, f3
    fmuls f3, f0, f3
    stfs f6, 0x38(r1)
    stfs f5, 0x3c(r1)
    stfs f3, 0x40(r1)
    lfs f3, 0xac(r28)
    fadds f3, f3, f6
    stfs f3, 0xac(r28)
    lfs f5, 0xb0(r28)
    lfs f3, 0x3c(r1)
    fadds f3, f5, f3
    stfs f3, 0xb0(r28)
    lfs f5, 0xb4(r28)
    lfs f3, 0x40(r1)
    fadds f3, f5, f3
    stfs f3, 0xb4(r28)
    lfs f5, 0x8(r1)
    lfs f3, 0x14(r1)
    fsubs f3, f3, f5
    fmadds f3, f4, f3, f5
    stfs f3, 0xb8(r28)
    lfs f5, 0xc(r1)
    lfs f3, 0x18(r1)
    fsubs f3, f3, f5
    fmadds f3, f4, f3, f5
    stfs f3, 0xbc(r28)
    lfs f5, 0x10(r1)
    lfs f3, 0x1c(r1)
    fsubs f3, f3, f5
    fmadds f3, f4, f3, f5
    stfs f3, 0xc0(r28)
    lfs f6, 0xa4(r28)
    lfs f5, 0x2c(r1)
    lfs f4, 0x30(r1)
    lfs f3, 0x34(r1)
    fmuls f5, f5, f6
    fmuls f4, f4, f6
    fmuls f3, f3, f6
    stfs f5, 0x38(r1)
    stfs f4, 0x3c(r1)
    stfs f3, 0x40(r1)
    lfs f3, 0xb8(r28)
    fadds f3, f3, f5
    stfs f3, 0xb8(r28)
    lfs f4, 0xbc(r28)
    lfs f3, 0x3c(r1)
    fadds f3, f4, f3
    stfs f3, 0xbc(r28)
    lfs f4, 0xc0(r28)
    addi r4, r28, 0xc
    lfs f3, 0x40(r1)
    addi r0, r21, 0x3c
    fadds f3, f4, f3
    stfs f3, 0xc0(r28)
    lfs f3, 0xa8(r28)
    fneg f3, f3
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
    lfs f0, 0xb8(r28)
    fadds f0, f0, f2
    stfs f0, 0xb8(r28)
    lfs f1, 0xbc(r28)
    lfs f0, 0x3c(r1)
    fadds f0, f1, f0
    stfs f0, 0xbc(r28)
    lfs f1, 0xc0(r28)
    lfs f0, 0x40(r1)
    fadds f0, f1, f0
    stfs f0, 0xc0(r28)
    lwz r5, 0x1c(r28)
    lwz r3, 0x20(r28)
    stw r3, 0x8(r5)
    stw r5, 0x4(r3)
    lwz r3, 0x44(r21)
    stw r4, 0x4(r3)
    stw r28, 0xc(r28)
    stw r0, 0x10(r28)
    lwz r0, 0x44(r21)
    stw r0, 0x14(r28)
    stw r4, 0x44(r21)
    b lbl_8012CA48
lbl_8012C66C:
    li r0, 0x1
    lis r3, lbl_802261C8@ha
    stw r0, 0x2c(r28)
    li r7, 0x0
    lfs f4, lbl_8027AA8C(r2)
    li r5, -0x1
    lwz r4, 0x4(r30)
    li r0, 0x2
    lfd f3, lbl_8027AB00(r2)
    addi r3, r3, lbl_802261C8@l
    stw r4, 0x28(r28)
    li r4, 0x0
    lfd f1, lbl_8027AB08(r2)
    lwz r6, 0x8(r30)
    lfs f0, lbl_8027AA94(r2)
    stw r6, 0x24(r28)
    stw r7, 0xd4(r28)
    stfs f4, 0xdc(r28)
    lfs f2, 0xc(r30)
    stfs f2, 0xe0(r28)
    lfs f2, 0x10(r30)
    fmul f2, f3, f2
    fmul f1, f2, f1
    frsp f1, f1
    stfs f1, 0xd0(r28)
    lbz r6, 0x14(r30)
    stb r6, 0x121(r28)
    lbz r6, 0x15(r30)
    stb r6, 0x122(r28)
    lbz r6, 0x16(r30)
    stb r6, 0x123(r28)
    lbz r6, 0x17(r30)
    stb r6, 0x124(r28)
    stw r5, 0x128(r28)
    lfs f1, 0x20(r30)
    fmul f1, f3, f1
    frsp f1, f1
    stfs f1, 0xa4(r28)
    lfs f1, 0x24(r30)
    fmul f1, f3, f1
    frsp f1, f1
    stfs f1, 0xa8(r28)
    stfs f0, 0x12c(r28)
    stfs f4, 0x164(r28)
    stb r7, 0x138(r28)
    lwz r5, 0x860(r31)
    stw r5, 0x168(r28)
    stw r28, 0x860(r31)
    lwz r5, 0x68(r31)
    stw r5, 0x30(r28)
    lwz r5, 0x6c(r31)
    stb r5, 0x139(r28)
    stfs f4, 0x3c(r28)
    stfs f4, 0x40(r28)
    stfs f4, 0x44(r28)
    stfs f4, 0x48(r28)
    stfs f4, 0x4c(r28)
    stfs f4, 0x50(r28)
    mtctr r0
lbl_8012C758:
    lwz r5, 0x0(r3)
    lwz r7, 0xc(r5)
    b lbl_8012C7B8
lbl_8012C764:
    lwz r6, 0x0(r7)
    cmplwi r6, 0x0
    beq lbl_8012C7B4
    lwz r5, 0x0(r6)
    rlwinm. r0, r5, 0, 7, 7
    bne lbl_8012C7B4
    clrlwi. r0, r5, 31
    beq lbl_8012C7B4
    rlwinm. r0, r5, 0, 27, 27
    bne lbl_8012C7B4
    lbz r0, 0x138(r28)
    slwi r5, r0, 2
    addi r0, r5, 0x140
    stwx r6, r28, r0
    lbz r5, 0x138(r28)
    addi r0, r5, 0x1
    stb r0, 0x138(r28)
    lbz r0, 0x138(r28)
    cmplwi r0, 0x9
    bge lbl_8012C834
lbl_8012C7B4:
    lwz r7, 0xc(r7)
lbl_8012C7B8:
    cmplwi r7, 0x0
    bne lbl_8012C764
    lwzu r5, 0x4(r3)
    lwz r7, 0xc(r5)
    b lbl_8012C820
lbl_8012C7CC:
    lwz r6, 0x0(r7)
    cmplwi r6, 0x0
    beq lbl_8012C81C
    lwz r5, 0x0(r6)
    rlwinm. r0, r5, 0, 7, 7
    bne lbl_8012C81C
    clrlwi. r0, r5, 31
    beq lbl_8012C81C
    rlwinm. r0, r5, 0, 27, 27
    bne lbl_8012C81C
    lbz r0, 0x138(r28)
    slwi r5, r0, 2
    addi r0, r5, 0x140
    stwx r6, r28, r0
    lbz r5, 0x138(r28)
    addi r0, r5, 0x1
    stb r0, 0x138(r28)
    lbz r0, 0x138(r28)
    cmplwi r0, 0x9
    bge lbl_8012C834
lbl_8012C81C:
    lwz r7, 0xc(r7)
lbl_8012C820:
    cmplwi r7, 0x0
    bne lbl_8012C7CC
    addi r3, r3, 0x4
    addi r4, r4, 0x1
    bdnz lbl_8012C758
lbl_8012C834:
    lbz r0, 0x138(r28)
    mr r4, r28
    mtctr r0
    cmpwi r0, 0x0
    ble lbl_8012C880
lbl_8012C848:
    lwz r5, 0x140(r4)
    lbz r0, 0x139(r28)
    lwz r3, 0x4(r5)
    cmpw r3, r0
    bne lbl_8012C878
    lwz r26, 0x110(r5)
    li r23, 0x1
    lwz r25, 0x114(r5)
    stw r5, 0x10(r21)
    lwz r0, 0x4(r5)
    stb r0, 0x139(r28)
    b lbl_8012C880
lbl_8012C878:
    addi r4, r4, 0x4
    bdnz lbl_8012C848
lbl_8012C880:
    cmpwi r23, 0x0
    bne lbl_8012C890
    li r3, 0x0
    b lbl_8012CA70
lbl_8012C890:
    lwz r3, 0x114(r27)
    li r6, -0x1
    lwz r4, 0x110(r27)
    lwz r5, 0x18(r30)
    bl fn_80114B0C
    stw r3, 0x34(r28)
    mr r3, r25
    mr r4, r26
    li r6, -0x1
    lwz r5, 0x1c(r30)
    bl fn_80114B0C
    stw r3, 0x38(r28)
    addi r3, r1, 0x44
    lwz r4, 0x34(r28)
    lfs f2, 0xc(r4)
    stfs f2, 0x14(r1)
    lfs f1, 0x1c(r4)
    stfs f1, 0x18(r1)
    lfs f4, 0x2c(r4)
    stfs f4, 0x1c(r1)
    lwz r4, 0x38(r28)
    lfs f0, 0xc(r4)
    stfs f0, 0x8(r1)
    fsubs f2, f2, f0
    lfs f0, 0x1c(r4)
    stfs f0, 0xc(r1)
    fsubs f1, f1, f0
    lfs f3, 0x2c(r4)
    fsubs f0, f4, f3
    stfs f3, 0x10(r1)
    stfs f2, 0x44(r1)
    stfs f1, 0x48(r1)
    stfs f0, 0x4c(r1)
    bl fn_80042254
    mr r0, r3
    addi r3, r1, 0x14
    neg r20, r0
    addi r5, r28, 0x3c
    mr r4, r20
    bl fn_800E3ED4
    mr r4, r20
    addi r3, r1, 0x8
    addi r5, r28, 0x48
    bl fn_800E3ED4
    li r5, 0x0
    mr r4, r5
    b lbl_8012C974
lbl_8012C94C:
    lwz r0, 0x54(r28)
    addi r5, r5, 0x1
    lfs f0, 0x14(r1)
    add r3, r0, r4
    addi r4, r4, 0xc
    stfs f0, 0x0(r3)
    lfs f0, 0x18(r1)
    stfs f0, 0x4(r3)
    lfs f0, 0x1c(r1)
    stfs f0, 0x8(r3)
lbl_8012C974:
    lwz r0, 0x24(r21)
    cmpw r5, r0
    blt lbl_8012C94C
    li r0, 0x0
    addi r3, r1, 0x44
    stb r0, 0x120(r28)
    lfs f1, 0x14(r1)
    lfs f0, 0x8(r1)
    lfs f3, 0x18(r1)
    lfs f2, 0xc(r1)
    fsubs f4, f1, f0
    lfs f1, 0x1c(r1)
    lfs f0, 0x10(r1)
    fsubs f2, f3, f2
    stfs f4, 0x44(r1)
    fsubs f0, f1, f0
    stfs f2, 0x48(r1)
    stfs f0, 0x4c(r1)
    bl fn_80042254
    lwz r7, 0x38(r28)
    neg r5, r3
    addi r4, r1, 0x8
    addi r6, r28, 0x48
    lfs f0, 0xc(r7)
    stfs f0, 0x8(r1)
    lfs f0, 0x1c(r7)
    stfs f0, 0xc(r1)
    lfs f0, 0x2c(r7)
    stfs f0, 0x10(r1)
    lbz r0, 0x120(r28)
    mulli r3, r0, 0xc
    addi r3, r3, 0xe4
    add r3, r28, r3
    bl fn_800E3E58
    lfs f0, 0x14(r1)
    addi r4, r28, 0xc
    addi r0, r21, 0x3c
    stfs f0, 0x98(r28)
    lfs f0, 0x18(r1)
    stfs f0, 0x9c(r28)
    lfs f0, 0x1c(r1)
    stfs f0, 0xa0(r28)
    lwz r5, 0x1c(r28)
    lwz r3, 0x20(r28)
    stw r3, 0x8(r5)
    stw r5, 0x4(r3)
    lwz r3, 0x44(r21)
    stw r4, 0x4(r3)
    stw r28, 0xc(r28)
    stw r0, 0x10(r28)
    lwz r0, 0x44(r21)
    stw r0, 0x14(r28)
    stw r4, 0x44(r21)
lbl_8012CA48:
    lwz r0, 0x0(r22)
    addi r24, r24, 0x1
    addi r30, r30, 0x24
    cmpw r24, r0
    bge lbl_8012CA6C
lbl_8012CA5C:
    lwz r29, 0x8(r29)
lbl_8012CA60:
    lwz r3, 0x0(r29)
    cmplwi r3, 0x1
    bne lbl_8012BCE8
lbl_8012CA6C:
    li r3, 0x1
lbl_8012CA70:
    lmw r20, 0x50(r1)
    lwz r0, 0x84(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_8012CA84() {
    nofralloc
    lwz r9, 0x44(r3)
    addi r4, r3, 0x48
    b lbl_8012CAC4
lbl_8012CA90:
    lwz r7, 0x10(r8)
    addi r6, r8, 0x18
    lwz r5, 0x14(r8)
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x50(r3)
    stw r6, 0x4(r5)
    stw r8, 0x18(r8)
    stw r4, 0x1c(r8)
    lwz r0, 0x50(r3)
    stw r0, 0x20(r8)
    stw r6, 0x50(r3)
    lwz r9, 0x8(r9)
lbl_8012CAC4:
    lwz r8, 0x0(r9)
    cmplwi r8, 0x1
    bne lbl_8012CA90
    blr
}

asm void fn_8012CAD4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r3
    lwz r31, 0x44(r3)
    b lbl_8012CBF8
lbl_8012CAF4:
    lwz r3, 0x24(r6)
    clrlwi. r0, r3, 30
    beq lbl_8012CBF4
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_8012CB98
    lwz r4, 0x130(r6)
    lis r3, 0x4330
    lwz r0, 0x134(r6)
    xoris r4, r4, 0x8000
    stw r3, 0x8(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_8027AAF8(r2)
    stw r4, 0xc(r1)
    lfd f0, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f1, f0, f2
    stw r3, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    stfs f0, 0x12c(r6)
    lwz r3, 0x130(r6)
    subic. r0, r3, 0x1
    stw r0, 0x130(r6)
    bgt lbl_8012CB98
    lwz r3, 0x24(r6)
    addi r4, r6, 0x18
    addi r0, r30, 0x48
    rlwinm r3, r3, 0, 31, 29
    stw r3, 0x24(r6)
    lwz r5, 0x10(r6)
    lwz r3, 0x14(r6)
    stw r3, 0x8(r5)
    stw r5, 0x4(r3)
    lwz r3, 0x50(r30)
    stw r4, 0x4(r3)
    stw r6, 0x18(r6)
    stw r0, 0x1c(r6)
    lwz r0, 0x50(r30)
    stw r0, 0x20(r6)
    stw r4, 0x50(r30)
lbl_8012CB98:
    lwz r0, 0x24(r6)
    clrlwi. r0, r0, 31
    beq lbl_8012CBF4
    lwz r4, 0xc(r30)
    lwz r0, 0x154(r4)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_8012CBC0
    lwz r0, 0x12c(r4)
    rlwinm. r0, r0, 0, 2, 2
    bne lbl_8012CBD4
lbl_8012CBC0:
    lis r3, 0x11
    lwz r4, 0x128(r4)
    addi r0, r3, -0x8000
    and. r0, r4, r0
    beq lbl_8012CBF4
lbl_8012CBD4:
    lwz r0, 0x4(r30)
    cmpwi r0, 0x1
    beq lbl_8012CBE4
    b lbl_8012CBF4
lbl_8012CBE4:
    mr r3, r30
    bl fn_8012CA84
    li r0, 0xf8
    stw r0, 0x4(r30)
lbl_8012CBF4:
    lwz r31, 0x8(r31)
lbl_8012CBF8:
    lwz r6, 0x0(r31)
    cmplwi r6, 0x1
    bne lbl_8012CAF4
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8012CC1C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    li r31, 0x0
    stw r30, 0x8(r1)
    mr r30, r3
    beq lbl_8012CD24
    clrlwi. r0, r4, 31
    beq lbl_8012CC58
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r30)
    b lbl_8012CED4
lbl_8012CC58:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_8012CD1C
    lis r4, lbl_8022342C@ha
    addi r5, r4, lbl_8022342C@l
    lwz r6, 0x58(r5)
    cmpwi r6, 0x3e9
    bne lbl_8012CCA4
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_8012CC94
    bl fn_8012CA84
    li r0, 0xf8
    li r3, 0x0
    stw r0, 0x4(r30)
    b lbl_8012CED4
lbl_8012CC94:
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r30)
    b lbl_8012CED4
lbl_8012CCA4:
    lwz r4, 0x54(r5)
    lwz r0, 0x1c(r30)
    cmpw r4, r0
    bne lbl_8012CD1C
    lwz r0, 0x18(r30)
    cmpw r6, r0
    bne lbl_8012CD1C
    lwz r0, 0x64(r5)
    cmpwi r0, 0x3
    beq lbl_8012CD08
    bge lbl_8012CD14
    cmpwi r0, 0x0
    beq lbl_8012CCDC
    b lbl_8012CD14
lbl_8012CCDC:
    lwz r4, 0x864(r5)
    bl fn_8012BB74
    cmpwi r3, 0x0
    beq lbl_8012CCF8
    li r0, 0x1
    stw r0, 0x4(r30)
    b lbl_8012CD00
lbl_8012CCF8:
    li r0, 0xf0
    stw r0, 0x4(r30)
lbl_8012CD00:
    bl TskReciveMsg
    b lbl_8012CD14
lbl_8012CD08:
    lwz r4, 0x864(r5)
    bl fn_8012BB20
    bl TskReciveMsg
lbl_8012CD14:
    li r3, 0x0
    b lbl_8012CED4
lbl_8012CD1C:
    li r3, 0x0
    b lbl_8012CED4
lbl_8012CD24:
    lwz r0, 0x4(r30)
    cmpwi r0, 0xf2
    bge lbl_8012CD38
    cmpwi r0, 0xf0
    bge lbl_8012CE4C
lbl_8012CD38:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    beq lbl_8012CD50
    li r3, 0x0
    b lbl_8012CED4
lbl_8012CD50:
    lwz r3, 0xc(r30)
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    ble lbl_8012CD68
    li r3, 0x0
    b lbl_8012CED4
lbl_8012CD68:
    lwz r0, 0x86c(r3)
    cmpwi r0, 0x0
    ble lbl_8012CD7C
    li r3, 0x0
    b lbl_8012CED4
lbl_8012CD7C:
    mr r3, r30
    bl fn_8012CAD4
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_8012CE10
    lwz r3, 0xc(r30)
    lwz r0, 0x140(r3)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_8012CDC8
    lwz r0, 0x12c(r3)
    rlwinm. r0, r0, 0, 5, 5
    bne lbl_8012CDBC
    lwz r0, 0x14c(r3)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_8012CDC8
lbl_8012CDBC:
    mr r3, r30
    bl fn_8012CA84
    b lbl_8012CE4C
lbl_8012CDC8:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 21, 21
    bne lbl_8012CE4C
    lwz r5, 0x44(r30)
    b lbl_8012CDF4
lbl_8012CDDC:
    lwz r3, 0x24(r4)
    rlwinm. r0, r3, 0, 27, 27
    bne lbl_8012CDF0
    ori r0, r3, 0x20
    stw r0, 0x24(r4)
lbl_8012CDF0:
    lwz r5, 0x8(r5)
lbl_8012CDF4:
    lwz r4, 0x0(r5)
    cmplwi r4, 0x1
    bne lbl_8012CDDC
    lwz r0, 0x0(r30)
    ori r0, r0, 0x400
    stw r0, 0x0(r30)
    b lbl_8012CE4C
lbl_8012CE10:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_8012CE4C
    lwz r4, 0x44(r30)
    b lbl_8012CE34
lbl_8012CE24:
    lwz r0, 0x24(r3)
    rlwinm r0, r0, 0, 27, 25
    stw r0, 0x24(r3)
    lwz r4, 0x8(r4)
lbl_8012CE34:
    lwz r3, 0x0(r4)
    cmplwi r3, 0x1
    bne lbl_8012CE24
    lwz r0, 0x0(r30)
    rlwinm r0, r0, 0, 22, 20
    stw r0, 0x0(r30)
lbl_8012CE4C:
    lwz r0, 0x4(r30)
    cmpwi r0, 0xf0
    beq lbl_8012CEB4
    bge lbl_8012CE74
    cmpwi r0, 0x1
    beq lbl_8012CE98
    bge lbl_8012CED0
    cmpwi r0, 0x0
    bge lbl_8012CE8C
    b lbl_8012CED0
lbl_8012CE74:
    cmpwi r0, 0xf8
    beq lbl_8012CED0
    bge lbl_8012CED0
    cmpwi r0, 0xf2
    bge lbl_8012CED0
    b lbl_8012CEBC
lbl_8012CE8C:
    li r0, 0xf8
    stw r0, 0x4(r30)
    b lbl_8012CED0
lbl_8012CE98:
    mr r3, r30
    bl fn_8012AAB4
    cmpwi r3, 0x0
    bne lbl_8012CED0
    li r0, 0xf8
    stw r0, 0x4(r30)
    b lbl_8012CED0
lbl_8012CEB4:
    li r0, 0xf1
    stw r0, 0x4(r30)
lbl_8012CEBC:
    lwz r3, 0x8(r30)
    bl fn_801D7E68
    li r0, -0x1
    li r31, 0x1
    stw r0, 0x4(r30)
lbl_8012CED0:
    mr r3, r31
lbl_8012CED4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8012CEEC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_802233A8@ha
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r28, r3
    addi r3, r5, lbl_802233A8@l
    mr r29, r4
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_8012CF20
    li r3, 0x0
    b lbl_8012D17C
lbl_8012CF20:
    cmplwi r28, 0x0
    bne lbl_8012CF30
    li r3, 0x0
    b lbl_8012D17C
lbl_8012CF30:
    lwz r0, 0x1c(r28)
    cmpwi r0, 0xa
    beq lbl_8012CF68
    bge lbl_8012CF84
    cmpwi r0, 0x3
    beq lbl_8012CF4C
    b lbl_8012CF84
lbl_8012CF4C:
    lis r3, lbl_80213A48@ha
    li r4, 0x808
    addi r3, r3, lbl_80213A48@l
    lwz r3, 0x4(r3)
    bl fn_800710B0
    mr r30, r3
    b lbl_8012CF9C
lbl_8012CF68:
    lis r3, lbl_80213A48@ha
    li r4, 0x808
    addi r3, r3, lbl_80213A48@l
    lwz r3, 0x8(r3)
    bl fn_800710B0
    mr r30, r3
    b lbl_8012CF9C
lbl_8012CF84:
    lis r3, lbl_80213A48@ha
    li r4, 0x808
    addi r3, r3, lbl_80213A48@l
    lwz r3, 0x0(r3)
    bl fn_800710B0
    mr r30, r3
lbl_8012CF9C:
    cmplwi r30, 0x0
    bne lbl_8012CFAC
    li r3, 0x0
    b lbl_8012D17C
lbl_8012CFAC:
    lis r3, fn_8012CC1C@ha
    lwz r5, lbl_8027740C(r13)
    addi r4, r3, fn_8012CC1C@l
    li r3, 0x10
    bl fn_80014F24
    mr. r31, r3
    bne lbl_8012CFD0
    li r3, 0x0
    b lbl_8012D17C
lbl_8012CFD0:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_8012A98C@ha
    li r5, 0x19
    addi r4, r4, fn_8012A98C@l
    mr r27, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, fn_80129894@ha
    mr r3, r27
    addi r5, r4, fn_80129894@l
    mr r6, r31
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r31
    li r4, 0x0
    li r5, 0x54
    bl memset
    li r7, 0x1
    addi r6, r31, 0x30
    stw r7, 0x30(r31)
    addi r5, r31, 0x3c
    addi r4, r31, 0x48
    li r3, 0x47f
    stw r6, 0x34(r31)
    li r0, 0x0
    stw r6, 0x38(r31)
    stw r7, 0x3c(r31)
    stw r5, 0x40(r31)
    stw r5, 0x44(r31)
    stw r7, 0x48(r31)
    stw r4, 0x4c(r31)
    stw r4, 0x50(r31)
    lwz r4, 0x0(r29)
    stw r4, 0x0(r31)
    stw r3, 0x18(r31)
    stw r0, 0x4(r31)
    stw r28, 0xc(r31)
    lwz r3, 0x4(r28)
    addi r0, r3, 0x1
    stw r0, 0x1c(r31)
    stw r27, 0x8(r31)
    stw r30, 0x14(r31)
    lwz r0, 0x4(r29)
    stw r0, 0x20(r31)
    lwz r0, 0x8(r29)
    stw r0, 0x24(r31)
    lwz r0, 0xc(r29)
    stw r0, 0x28(r31)
    lwz r0, 0x28(r31)
    cmpwi r0, 0x4
    bge lbl_8012D0B4
    li r0, 0x4
    stw r0, 0x28(r31)
lbl_8012D0B4:
    lwz r4, 0x24(r31)
    lis r3, lbl_80222BA8@ha
    lwz r0, 0x28(r31)
    addi r3, r3, lbl_80222BA8@l
    mulli r4, r4, 0xc
    lwz r5, 0x20(r31)
    mulli r0, r0, 0xc
    add r4, r4, r0
    addi r0, r4, 0x16c
    mullw r27, r5, r0
    mr r4, r27
    bl M_Alloc_Full
    mr r5, r27
    mr r28, r3
    li r4, 0x0
    bl memset
    stw r28, 0x2c(r31)
    addi r6, r31, 0x30
    addi r4, r31, 0x48
    li r8, 0x0
    b lbl_8012D16C
lbl_8012D108:
    lwz r3, 0x38(r31)
    addi r5, r28, 0x18
    addi r7, r28, 0x16c
    addi r8, r8, 0x1
    stw r28, 0x4(r3)
    stw r28, 0x0(r28)
    stw r6, 0x4(r28)
    lwz r0, 0x38(r31)
    stw r0, 0x8(r28)
    stw r28, 0x38(r31)
    lwz r3, 0x50(r31)
    stw r5, 0x4(r3)
    stw r28, 0x18(r28)
    stw r4, 0x1c(r28)
    lwz r0, 0x50(r31)
    stw r0, 0x20(r28)
    stw r5, 0x50(r31)
    lwz r0, 0x24(r31)
    stw r7, 0x54(r28)
    mulli r3, r0, 0xc
    lwz r0, 0x28(r31)
    add r3, r7, r3
    mulli r0, r0, 0xc
    stw r3, 0x58(r28)
    add r28, r3, r0
lbl_8012D16C:
    lwz r0, 0x20(r31)
    cmpw r8, r0
    blt lbl_8012D108
    mr r3, r31
lbl_8012D17C:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8012D190() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, lbl_80277408(r13)
    cmpwi r0, 0x1
    bne lbl_8012D1C4
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_8027740C(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stw r0, lbl_8027740C(r13)
    stw r0, lbl_80277408(r13)
lbl_8012D1C4:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8012D1D4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, lbl_80277408(r13)
    cmpwi r0, 0x0
    bne lbl_8012D204
    li r3, 0x2
    li r4, 0x54
    bl fn_80014FBC
    li r0, 0x1
    stw r3, lbl_8027740C(r13)
    stw r0, lbl_80277408(r13)
lbl_8012D204:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8012D214() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r7, 0x954(r4)
    cmplwi r7, 0x0
    bne lbl_8012D238
    lwz r7, 0x40(r4)
lbl_8012D238:
    lwz r0, 0x1c(r7)
    lis r5, lbl_80204E60@ha
    lis r3, lbl_8022342C@ha
    lfd f0, lbl_8027AB18(r2)
    slwi r0, r0, 2
    addi r5, r5, lbl_80204E60@l
    lfsx f1, r5, r0
    addi r6, r3, lbl_8022342C@l
    li r0, 0x0
    stw r4, 0x860(r6)
    fsub f0, f1, f0
    li r3, 0x10
    stfs f1, 0x464(r6)
    li r4, 0x800
    li r5, 0x1
    frsp f0, f0
    stw r7, 0x864(r6)
    stfs f0, 0x468(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_8012d190_() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8012D190
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_8012d1d4_() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8012D1D4
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8012D2E0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x1c(r31)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    mr r3, r31
    bl TskFree
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8012D320() {
    nofralloc
    stwu r1, -0xf0(r1)
    mflr r0
    stw r0, 0xf4(r1)
    stfd f31, 0xe0(r1)
    psq_st f31, 0xe8(r1), 0, 0
    stmw r24, 0xc0(r1)
    lwz r30, 0x28(r4)
    mr r27, r3
    b lbl_8012D578
lbl_8012D344:
    lwz r0, 0x30(r31)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_8012D574
    lfs f1, 0xe8(r31)
    addi r3, r1, 0x44
    fmr f2, f1
    bl fn_800E3D88
    lwz r29, 0x20(r31)
    lis r25, 0x4330
    lfd f31, lbl_8027AB28(r2)
    lis r26, 0xcc01
    b lbl_8012D568
lbl_8012D374:
    lfs f1, 0xcc(r24)
    mr r3, r27
    lfs f0, 0xf4(r24)
    addi r4, r1, 0x44
    lfs f2, 0xd0(r24)
    addi r5, r1, 0x14
    fmuls f1, f1, f0
    stw r25, 0xb0(r1)
    fctiwz f0, f2
    addi r6, r1, 0x8
    stfs f1, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f1, 0x10(r1)
    lwz r0, 0xf8(r24)
    stfd f0, 0xa8(r1)
    xoris r0, r0, 0x8000
    stw r0, 0xb4(r1)
    lwz r28, 0xac(r1)
    lfd f0, 0xb0(r1)
    fsubs f1, f0, f31
    bl fn_800E38A4
    lfs f6, 0x80(r24)
    li r3, 0x80
    lfs f0, 0x14(r1)
    li r4, 0x0
    lfs f2, 0x20(r1)
    li r5, 0x4
    lfs f1, 0x2c(r1)
    fadds f13, f6, f0
    lfs f0, 0x38(r1)
    fadds f8, f6, f2
    fadds f5, f6, f1
    lfs f12, 0x84(r24)
    lfs f4, 0x18(r1)
    lfs f3, 0x24(r1)
    fadds f2, f6, f0
    lfs f0, 0x30(r1)
    lfs f1, 0x3c(r1)
    fadds f11, f12, f4
    fadds f7, f12, f3
    lfs f10, 0x88(r24)
    lfs f9, 0x1c(r1)
    fadds f4, f12, f0
    lfs f6, 0x28(r1)
    lfs f3, 0x34(r1)
    lfs f0, 0x40(r1)
    fadds f9, f10, f9
    fadds f6, f10, f6
    stfs f13, 0x74(r1)
    fadds f3, f10, f3
    fadds f1, f12, f1
    stfs f11, 0x78(r1)
    fadds f0, f10, f0
    stfs f9, 0x7c(r1)
    stfs f8, 0x80(r1)
    stfs f7, 0x84(r1)
    stfs f6, 0x88(r1)
    stfs f5, 0x8c(r1)
    stfs f4, 0x90(r1)
    stfs f3, 0x94(r1)
    stfs f2, 0x98(r1)
    stfs f1, 0x9c(r1)
    stfs f0, 0xa0(r1)
    bl GXBegin
    lfs f1, 0x74(r1)
    li r5, 0x0
    lfs f0, 0x78(r1)
    li r4, 0x1
    stfs f1, -0x8000(r26)
    li r3, 0x2
    lfs f1, 0x7c(r1)
    li r0, 0x3
    stfs f0, -0x8000(r26)
    lfs f0, 0x80(r1)
    stfs f1, -0x8000(r26)
    lfs f7, 0x84(r1)
    lbz r8, 0xe6(r31)
    lbz r7, 0xe5(r31)
    lbz r6, 0xe4(r31)
    lfs f6, 0x88(r1)
    stb r6, -0x8000(r26)
    lfs f5, 0x8c(r1)
    stb r7, -0x8000(r26)
    lfs f4, 0x90(r1)
    stb r8, -0x8000(r26)
    lfs f3, 0x94(r1)
    stb r28, -0x8000(r26)
    lfs f2, 0x98(r1)
    stb r5, -0x8000(r26)
    lfs f1, 0x9c(r1)
    stfs f0, -0x8000(r26)
    lfs f0, 0xa0(r1)
    stfs f7, -0x8000(r26)
    stfs f6, -0x8000(r26)
    lbz r7, 0xe6(r31)
    lbz r6, 0xe5(r31)
    lbz r5, 0xe4(r31)
    stb r5, -0x8000(r26)
    stb r6, -0x8000(r26)
    stb r7, -0x8000(r26)
    stb r28, -0x8000(r26)
    stb r4, -0x8000(r26)
    stfs f5, -0x8000(r26)
    stfs f4, -0x8000(r26)
    stfs f3, -0x8000(r26)
    lbz r6, 0xe6(r31)
    lbz r5, 0xe5(r31)
    lbz r4, 0xe4(r31)
    stb r4, -0x8000(r26)
    stb r5, -0x8000(r26)
    stb r6, -0x8000(r26)
    stb r28, -0x8000(r26)
    stb r3, -0x8000(r26)
    stfs f2, -0x8000(r26)
    stfs f1, -0x8000(r26)
    stfs f0, -0x8000(r26)
    lbz r5, 0xe6(r31)
    lbz r4, 0xe5(r31)
    lbz r3, 0xe4(r31)
    stb r3, -0x8000(r26)
    stb r4, -0x8000(r26)
    stb r5, -0x8000(r26)
    stb r28, -0x8000(r26)
    stb r0, -0x8000(r26)
    lwz r29, 0x8(r29)
lbl_8012D568:
    lwz r24, 0x0(r29)
    cmplwi r24, 0x1
    bne lbl_8012D374
lbl_8012D574:
    lwz r30, 0x8(r30)
lbl_8012D578:
    lwz r31, 0x0(r30)
    cmplwi r31, 0x1
    bne lbl_8012D344
    psq_l f31, 0xe8(r1), 0, 0
    lfd f31, 0xe0(r1)
    lmw r24, 0xc0(r1)
    lwz r0, 0xf4(r1)
    mtlr r0
    addi r1, r1, 0xf0
    blr
}

asm void fn_8012D5A0() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    mr r31, r4
    stw r30, 0x48(r1)
    mr r30, r3
    li r3, 0x1
    bl GXSetNumChans
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x1
    li r7, 0x0
    li r8, 0x2
    li r9, 0x2
    bl GXSetChanCtrl
    li r3, 0x2
    li r4, 0x0
    li r5, 0x0
    li r6, 0x1
    li r7, 0x0
    li r8, 0x2
    li r9, 0x2
    bl GXSetChanCtrl
    lwz r0, lbl_8027AB20(r2)
    addi r4, r1, 0xc
    li r3, 0x4
    stw r0, 0xc(r1)
    bl GXSetChanAmbColor
    lwz r0, lbl_8027AB24(r2)
    addi r4, r1, 0x8
    li r3, 0x4
    stw r0, 0x8(r1)
    bl GXSetChanMatColor
    li r3, 0x1
    li r4, 0x1
    li r5, 0x0
    bl GXSetZMode
    li r3, 0x1
    li r4, 0x4
    li r5, 0x5
    li r6, 0x0
    bl GXSetBlendMode
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    bl GXSetTevOrder
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevColorOp
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevAlphaOp
    li r3, 0x0
    li r4, 0xf
    li r5, 0x8
    li r6, 0xa
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x0
    li r4, 0x7
    li r5, 0x4
    li r6, 0x5
    li r7, 0x7
    bl GXSetTevAlphaIn
    li r3, 0x1
    bl GXSetNumTevStages
    lwz r3, 0x10(r31)
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    lwz r3, 0x4(r3)
    li r7, 0x0
    bl fn_800E592C
    li r3, 0x1
    bl GXSetNumTexGens
    li r3, 0x0
    li r4, 0x1
    li r5, 0x4
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x7d
    bl GXSetTexCoordGen2
    li r3, 0x1
    bl GXSetZCompLoc
    li r3, 0x7
    li r4, 0x0
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    bl GXSetAlphaCompare
    li r3, 0x1
    bl GXSetColorUpdate
    li r3, 0x0
    bl GXSetAlphaUpdate
    addi r3, r1, 0x10
    bl PSMTXIdentity
    addi r3, r1, 0x10
    li r4, 0x1e
    li r5, 0x1
    bl GXLoadTexMtxImm
    mr r3, r30
    addi r4, r1, 0x10
    bl HSD_CObjGetViewingMtx
    addi r3, r1, 0x10
    li r4, 0x0
    bl GXLoadPosMtxImm
    li r3, 0x0
    bl GXSetCurrentMtx
    li r3, 0x0
    bl GXSetCullMode
    bl fog_disable
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_8012D7A0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r4
    lwz r31, 0x2c(r3)
    bl HSD_CObjGetCurrent
    cmplwi r30, 0x2
    mr r30, r3
    bne lbl_8012D89C
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    blt lbl_8012D89C
    cmpwi r0, 0xf8
    blt lbl_8012D7E4
    b lbl_8012D89C
lbl_8012D7E4:
    lwz r4, 0xc(r31)
    lwz r0, 0x868(r4)
    cmpwi r0, 0x0
    bgt lbl_8012D89C
    mr r4, r31
    bl fn_8012D5A0
    lis r4, lbl_80205058@ha
    li r3, 0xd
    addi r4, r4, lbl_80205058@l
    li r5, 0x8
    bl GXSetArray
    bl GXClearVtxDesc
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xb
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xd
    li r4, 0x2
    bl GXSetVtxDesc
    li r3, 0x0
    li r4, 0x9
    li r5, 0x1
    li r6, 0x4
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r3, 0x0
    li r4, 0xb
    li r5, 0x1
    li r6, 0x5
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r3, 0x0
    li r4, 0xd
    li r5, 0x1
    li r6, 0x4
    li r7, 0x0
    bl GXSetVtxAttrFmt
    mr r3, r30
    mr r4, r31
    bl fn_8012D320
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_8012D89C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8012D8B4() {
    nofralloc
    cmplwi r4, 0x0
    bne lbl_8012D968
    lwz r9, 0x40(r3)
    addi r4, r3, 0x44
    b lbl_8012D90C
lbl_8012D8C8:
    lwz r7, 0x4(r8)
    addi r6, r8, 0xc
    lwz r5, 0x8(r8)
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r7, 0x1c(r8)
    lwz r5, 0x20(r8)
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x4c(r3)
    stw r6, 0x4(r5)
    stw r8, 0xc(r8)
    stw r4, 0x10(r8)
    lwz r0, 0x4c(r3)
    stw r0, 0x14(r8)
    stw r6, 0x4c(r3)
    lwz r9, 0x8(r9)
lbl_8012D90C:
    lwz r8, 0x0(r9)
    cmplwi r8, 0x1
    bne lbl_8012D8C8
    lwz r9, 0x28(r3)
    addi r4, r3, 0x2c
    b lbl_8012D958
lbl_8012D924:
    lwz r7, 0x4(r8)
    addi r6, r8, 0xc
    lwz r5, 0x8(r8)
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x34(r3)
    stw r6, 0x4(r5)
    stw r8, 0xc(r8)
    stw r4, 0x10(r8)
    lwz r0, 0x34(r3)
    stw r0, 0x14(r8)
    stw r6, 0x34(r3)
    lwz r9, 0x8(r9)
lbl_8012D958:
    lwz r8, 0x0(r9)
    cmplwi r8, 0x1
    bne lbl_8012D924
    blr
lbl_8012D968:
    lwz r10, 0x20(r4)
    addi r5, r3, 0x44
    b lbl_8012D9B8
lbl_8012D974:
    lwz r8, 0x1c(r9)
    addi r7, r9, 0xc
    lwz r6, 0x20(r9)
    stw r6, 0x8(r8)
    stw r8, 0x4(r6)
    lwz r8, 0x4(r9)
    lwz r6, 0x8(r9)
    stw r6, 0x8(r8)
    stw r8, 0x4(r6)
    lwz r6, 0x4c(r3)
    stw r7, 0x4(r6)
    stw r9, 0xc(r9)
    stw r5, 0x10(r9)
    lwz r0, 0x4c(r3)
    stw r0, 0x14(r9)
    stw r7, 0x4c(r3)
    lwz r10, 0x8(r10)
lbl_8012D9B8:
    lwz r9, 0x0(r10)
    cmplwi r9, 0x1
    bne lbl_8012D974
    lwz r7, 0x4(r4)
    addi r6, r4, 0xc
    lwz r5, 0x8(r4)
    addi r0, r3, 0x2c
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x34(r3)
    stw r6, 0x4(r5)
    stw r4, 0xc(r4)
    stw r0, 0x10(r4)
    lwz r0, 0x34(r3)
    stw r0, 0x14(r4)
    stw r6, 0x34(r3)
    blr
}

asm void fn_8012D9FC() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    lis r3, lbl_8020501C@ha
    stw r0, 0x74(r1)
    stmw r25, 0x54(r1)
    addi r31, r3, lbl_8020501C@l
    mr r29, r4
    lbz r3, 0xf2(r4)
    lwz r30, 0x0(r31)
    lwz r25, 0x4(r31)
    addi r0, r3, 0x1
    lwz r26, 0x8(r31)
    lwz r27, 0xc(r31)
    lwz r28, 0x10(r31)
    lwz r12, 0x14(r31)
    lwz r11, 0x18(r31)
    lwz r10, 0x1c(r31)
    lwz r9, 0x20(r31)
    lwz r8, 0x24(r31)
    lwz r7, 0x28(r31)
    lwz r6, 0x2c(r31)
    lwz r5, 0x30(r31)
    lwz r4, 0x34(r31)
    lwz r3, 0x38(r31)
    stw r30, 0x8(r1)
    stb r0, 0xf2(r29)
    lbz r30, 0xf2(r29)
    lbz r31, 0xf1(r29)
    stw r25, 0xc(r1)
    cmplw r30, r31
    stw r26, 0x10(r1)
    stw r27, 0x14(r1)
    stw r28, 0x18(r1)
    stw r12, 0x1c(r1)
    stw r11, 0x20(r1)
    stw r10, 0x24(r1)
    stw r9, 0x28(r1)
    stw r8, 0x2c(r1)
    stw r7, 0x30(r1)
    stw r6, 0x34(r1)
    stw r5, 0x38(r1)
    stw r4, 0x3c(r1)
    stw r3, 0x40(r1)
    blt lbl_8012DB34
    li r0, 0x0
    stb r0, 0xf2(r29)
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x28
    srawi r0, r0, 16
    addze r3, r0
    addi r0, r3, 0x50
    stb r0, 0xf1(r29)
    bl HSD_Rand
    clrlwi r3, r3, 16
    li r0, 0x2
    mulli r4, r3, 0x3
    addi r3, r1, 0x8
    srawi r4, r4, 16
    addze r4, r4
    stb r4, 0xf0(r29)
    stw r0, 0xf8(r29)
    lbz r0, 0xf0(r29)
    mulli r25, r0, 0xc
    lfsx f1, r3, r25
    bl __cvt_fp2unsigned
    addi r4, r1, 0x10
    addi r5, r1, 0xc
    lfsx f0, r4, r25
    mr r4, r3
    lfs f1, 0xf4(r29)
    addi r3, r29, 0xfc
    fctiwz f0, f0
    lfsx f2, r5, r25
    stfd f0, 0x48(r1)
    lwz r5, 0x4c(r1)
    bl fn_800E3888
    b lbl_8012DC14
lbl_8012DB34:
    bge lbl_8012DC14
    extrwi r0, r31, 6, 24
    subf r0, r0, r31
    cmpw r30, r0
    bge lbl_8012DBC4
    lwz r0, 0xfc(r29)
    clrlwi. r0, r0, 31
    beq lbl_8012DBB4
    lbz r3, 0xf0(r29)
    addi r0, r3, 0x1
    stb r0, 0xf0(r29)
    lbz r0, 0xf0(r29)
    cmplwi r0, 0x4
    blt lbl_8012DB74
    li r0, 0x0
    stb r0, 0xf0(r29)
lbl_8012DB74:
    lbz r0, 0xf0(r29)
    addi r3, r1, 0x8
    mulli r25, r0, 0xc
    lfsx f1, r3, r25
    bl __cvt_fp2unsigned
    addi r4, r1, 0x10
    addi r5, r1, 0xc
    lfsx f0, r4, r25
    mr r4, r3
    lfs f1, 0xf4(r29)
    addi r3, r29, 0xfc
    fctiwz f0, f0
    lfsx f2, r5, r25
    stfd f0, 0x48(r1)
    lwz r5, 0x4c(r1)
    bl fn_800E3888
lbl_8012DBB4:
    addi r3, r29, 0xf4
    addi r4, r29, 0xfc
    bl fn_800E36AC
    b lbl_8012DBF4
lbl_8012DBC4:
    bne lbl_8012DBE8
    lfs f1, 0x38(r1)
    bl __cvt_fp2unsigned
    lfs f1, 0xf4(r29)
    mr r4, r3
    lfs f2, 0x3c(r1)
    addi r3, r29, 0xfc
    subf r5, r30, r31
    bl fn_800E3888
lbl_8012DBE8:
    addi r3, r29, 0xf4
    addi r4, r29, 0xfc
    bl fn_800E36AC
lbl_8012DBF4:
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x34(r3)
    clrlwi. r0, r0, 30
    bne lbl_8012DC14
    lwz r0, 0xf8(r29)
    mulli r0, r0, -0x1
    stw r0, 0xf8(r29)
lbl_8012DC14:
    lmw r25, 0x54(r1)
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void fn_8012DC28() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    li r0, 0x0
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    stb r0, 0x28(r4)
    lfs f0, 0xec(r3)
    stfs f0, 0xcc(r4)
    lhz r31, 0x3a(r3)
    bl HSD_Rand
    lhz r4, 0x3c(r29)
    lis r0, 0x4330
    clrlwi r5, r3, 16
    stw r0, 0x8(r1)
    subf r4, r31, r4
    li r3, 0x0
    mullw r0, r4, r5
    lfd f2, lbl_8027AB38(r2)
    lfs f0, lbl_8027AB30(r2)
    srawi r0, r0, 16
    addze r0, r0
    add r0, r31, r0
    sth r0, 0xc8(r30)
    sth r3, 0xca(r30)
    lbz r0, 0xe7(r29)
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    stfs f1, 0xd0(r30)
    stb r3, 0xf0(r30)
    stw r3, 0xf8(r30)
    stb r3, 0xf2(r30)
    stb r3, 0xf1(r30)
    stfs f0, 0xe0(r30)
    stfs f0, 0xe4(r30)
    stfs f0, 0xe8(r30)
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8012DCE4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, 0x0
    li r5, 0xc
    stw r0, 0x14(r1)
    li r0, 0x0
    stw r31, 0xc(r1)
    mr r31, r3
    sth r0, 0x3e(r3)
    addi r3, r31, 0x44
    bl memset
    lis r4, lbl_8022342C@ha
    addi r3, r31, 0x70
    addi r5, r4, lbl_8022342C@l
    addi r0, r31, 0x30
    lwz r4, 0x864(r5)
    stw r4, 0x28(r31)
    lfs f0, 0x64(r31)
    stfs f0, 0x70(r31)
    lfs f0, 0x68(r31)
    stfs f0, 0x74(r31)
    lfs f0, 0x6c(r31)
    stfs f0, 0x78(r31)
    stw r3, 0x860(r5)
    stw r0, 0x864(r5)
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8012DD5C() {
    nofralloc
    stwu r1, -0x160(r1)
    mflr r0
    stw r0, 0x164(r1)
    stfd f31, 0x150(r1)
    psq_st f31, 0x158(r1), 0, 0
    stfd f30, 0x140(r1)
    psq_st f30, 0x148(r1), 0, 0
    stmw r14, 0xf8(r1)
    mr r24, r3
    lis r5, lbl_80204F38@ha
    lwz r0, 0x28(r24)
    lis r4, lbl_80204FD0@ha
    lis r3, lbl_8022342C@ha
    addi r23, r1, 0x74
    stw r0, 0xe4(r1)
    addi r0, r5, lbl_80204F38@l
    addi r14, r1, 0x80
    addi r22, r1, 0x8c
    stw r0, 0xe8(r1)
    addi r0, r4, lbl_80204FD0@l
    addi r21, r1, 0x98
    addi r20, r1, 0x44
    stw r0, 0xec(r1)
    addi r0, r3, lbl_8022342C@l
    addi r19, r1, 0x50
    addi r18, r1, 0x14
    stw r0, 0xf0(r1)
    li r0, 0x0
    addi r17, r1, 0x20
    stw r0, 0xe0(r1)
    b lbl_8012FA54
lbl_8012DDD8:
    lwz r0, 0x30(r15)
    mr r30, r15
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_8012DDF4
    li r0, 0x1
    stw r0, 0xe0(r1)
    b lbl_8012FA48
lbl_8012DDF4:
    lbz r0, 0x34(r15)
    li r28, 0x0
    li r25, 0x0
    cmplwi r0, 0x9
    bgt lbl_8012FA18
    lis r3, jumptable_80213BD4@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80213BD4@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r15, 0x20(r15)
    b lbl_8012DE38
lbl_8012DE28:
    mr r29, r4
    mr r3, r30
    bl fn_8012D9FC
    lwz r15, 0x8(r15)
lbl_8012DE38:
    lwz r4, 0x0(r15)
    cmplwi r4, 0x1
    bne lbl_8012DE28
    li r28, 0x1
    b lbl_8012FA18
    lwz r3, 0xe8(r1)
    li r27, 0x0
    lwz r4, 0xc(r24)
    li r26, 0x0
    lwz r5, 0x0(r3)
    lwz r3, 0x114(r4)
    lwz r4, 0x110(r4)
    mr r6, r5
    bl fn_80114B0C
    mr r4, r3
    addi r3, r1, 0x68
    bl fn_800EEBEC
    lwz r3, 0xec(r1)
    lfs f0, 0x0(r3)
    stfs f0, 0xc4(r15)
    lwz r31, 0x20(r15)
    b lbl_8012E2D0
lbl_8012DE90:
    lbz r0, 0x28(r15)
    mr r29, r15
    cmpwi r0, 0x1
    beq lbl_8012E1D4
    bge lbl_8012E298
    cmpwi r0, 0x0
    bge lbl_8012DEB0
    b lbl_8012E298
lbl_8012DEB0:
    lha r3, 0xc8(r15)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0xc8(r15)
    bge lbl_8012E0EC
    lfs f2, 0xe4(r15)
    lfs f1, 0xec(r15)
    lfd f0, lbl_8027AB40(r2)
    fadds f1, f2, f1
    stfs f1, 0xe4(r15)
    lfs f1, 0xe4(r15)
    fcmpo cr0, f1, f0
    ble lbl_8012DEEC
    lfs f0, lbl_8027AB48(r2)
    stfs f0, 0xe4(r15)
lbl_8012DEEC:
    addi r3, r29, 0x80
    addi r5, r29, 0xe0
    mr r4, r3
    bl fn_8007A788
    li r3, 0x0
    bl fn_80062090
    lfs f0, 0x84(r29)
    fcmpo cr0, f0, f1
    bge lbl_8012E298
    lwz r3, 0x44(r30)
    lis r0, 0x4330
    stw r0, 0xa8(r1)
    addi r0, r3, 0x1
    lfd f1, lbl_8027AB28(r2)
    stw r0, 0x44(r30)
    lfs f2, lbl_8027AB4C(r2)
    lwz r3, 0x44(r30)
    lwz r16, lbl_8027703C(r13)
    slwi r0, r3, 28
    srwi r3, r3, 31
    subf r0, r3, r0
    rotlwi r0, r0, 4
    add r0, r0, r3
    slwi r0, r0, 12
    srawi r0, r0, 4
    addze r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xac(r1)
    lfd f0, 0xa8(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0xb0(r1)
    lwz r15, 0xb4(r1)
    bl HSD_Rand
    lis r4, 0x4330
    xoris r0, r3, 0x8000
    stw r0, 0xbc(r1)
    addi r0, r15, 0x2
    lfd f1, lbl_8027AB58(r2)
    srawi r15, r0, 2
    stw r4, 0xb8(r1)
    rlwinm r0, r15, 2, 16, 29
    lfs f0, 0x118(r30)
    addis r3, r16, 0x1
    lfd f7, lbl_8027AB50(r2)
    lfd f8, lbl_8027AB28(r2)
    lfd f2, 0xb8(r1)
    fmsub f0, f1, f0, f7
    lfd f5, lbl_8027AB60(r2)
    fsub f2, f2, f8
    lfsx f4, r16, r0
    lfs f1, -0xfa4(r3)
    stw r4, 0xc8(r1)
    fmul f6, f0, f2
    lfd f2, lbl_8027AB38(r2)
    stw r4, 0xc0(r1)
    lfd f3, lbl_8027AB70(r2)
    lfd f0, lbl_8027AB68(r2)
    fdiv f5, f6, f5
    fadd f5, f7, f5
    frsp f5, f5
    fmuls f4, f4, f5
    fmuls f1, f1, f4
    stfs f1, 0xe0(r29)
    lhz r3, 0x3e(r30)
    lwz r0, 0x44(r30)
    stw r3, 0xcc(r1)
    subf r0, r0, r3
    xoris r0, r0, 0x8000
    lfd f1, 0xc8(r1)
    stw r0, 0xc4(r1)
    fsubs f1, f1, f2
    lfd f2, 0xc0(r1)
    fsubs f2, f2, f8
    fdivs f1, f2, f1
    fmadd f0, f3, f1, f0
    frsp f0, f0
    stfs f0, 0xe4(r29)
    lwz r16, lbl_8027703C(r13)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lis r3, 0x4330
    stw r0, 0xd4(r1)
    addi r0, r15, 0x1000
    lfd f1, lbl_8027AB58(r2)
    rlwinm r0, r0, 2, 16, 29
    stw r3, 0xd0(r1)
    addis r3, r16, 0x1
    lfs f0, 0x118(r30)
    lfd f4, lbl_8027AB50(r2)
    lfd f6, lbl_8027AB28(r2)
    fmsub f3, f1, f0, f4
    lfd f5, 0xd0(r1)
    lfd f2, lbl_8027AB60(r2)
    fsub f5, f5, f6
    lfsx f1, r16, r0
    lfs f0, -0xfa4(r3)
    fmul f3, f3, f5
    fdiv f2, f3, f2
    fadd f2, f4, f2
    frsp f2, f2
    fmuls f1, f1, f2
    fmuls f0, f0, f1
    stfs f0, 0xe8(r29)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xdc(r1)
    li r3, 0x0
    lfd f3, lbl_8027AB28(r2)
    stw r0, 0xd8(r1)
    lfd f2, lbl_8027AB78(r2)
    lfd f1, 0xd8(r1)
    lfd f0, lbl_8027AB60(r2)
    fsub f1, f1, f3
    fmul f1, f2, f1
    fdiv f0, f1, f0
    fadd f0, f2, f0
    frsp f0, f0
    fneg f0, f0
    stfs f0, 0xec(r29)
    bl fn_80062090
    stfs f1, 0x84(r29)
    lbz r3, 0x28(r29)
    addi r0, r3, 0x1
    stb r0, 0x28(r29)
    b lbl_8012E298
lbl_8012E0EC:
    lis r3, lbl_80204FD0@ha
    slwi r0, r27, 2
    addi r4, r3, lbl_80204FD0@l
    mr r3, r23
    lfsx f1, r4, r0
    addi r4, r15, 0x8c
    bl fn_8007A7F4
    mr r5, r23
    addi r3, r15, 0x80
    addi r4, r1, 0x68
    bl fn_8007A81C
    lwz r6, 0xc(r24)
    lis r4, lbl_80213AF0@ha
    mulli r5, r27, 0xc
    addi r3, r15, 0x80
    lwz r6, 0x1b0(r6)
    addi r0, r4, lbl_80213AF0@l
    neg r4, r6
    add r5, r0, r5
    bl fn_800E3ED4
    lwz r5, 0x50(r30)
    addi r3, r30, 0x64
    li r4, 0x3
    bl fn_800F3410
    lwz r4, 0xc(r24)
    addi r3, r30, 0x64
    addi r5, r30, 0x88
    lwz r0, 0x1b0(r4)
    neg r4, r0
    bl fn_800E3ED4
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x68(r30)
    addi r3, r30, 0x70
    addi r4, r30, 0x64
    bl dJointSetCharacterNoMotionDirection
    lhz r0, 0x38(r30)
    addi r26, r26, 0x1
    cmpw r26, r0
    blt lbl_8012E298
    addi r27, r27, 0x1
    cmpwi r27, 0x12
    blt lbl_8012E19C
    li r27, 0x0
lbl_8012E19C:
    lis r3, lbl_80204F38@ha
    lwz r6, 0xc(r24)
    addi r4, r3, lbl_80204F38@l
    slwi r0, r27, 3
    lwzx r5, r4, r0
    lwz r3, 0x114(r6)
    lwz r4, 0x110(r6)
    mr r6, r5
    bl fn_80114B0C
    mr r4, r3
    addi r3, r1, 0x68
    bl fn_800EEBEC
    li r26, 0x0
    b lbl_8012E298
lbl_8012E1D4:
    lfs f2, 0xe4(r15)
    lfs f1, 0xec(r15)
    lfd f0, lbl_8027AB40(r2)
    fadds f1, f2, f1
    stfs f1, 0xe4(r15)
    lfs f1, 0xe4(r15)
    fcmpo cr0, f1, f0
    ble lbl_8012E1FC
    lfs f0, lbl_8027AB48(r2)
    stfs f0, 0xe4(r15)
lbl_8012E1FC:
    lfs f1, 0x84(r29)
    li r3, 0x0
    lfs f0, 0xe4(r29)
    fadds f0, f1, f0
    stfs f0, 0x84(r29)
    bl fn_80062090
    lfs f0, 0x84(r29)
    fcmpo cr0, f0, f1
    bge lbl_8012E254
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x84(r29)
    addi r25, r25, 0x1
    lhz r0, 0x3e(r30)
    cmpw r0, r25
    bne lbl_8012E298
    lwz r3, 0x30(r30)
    li r0, 0x2
    ori r3, r3, 0x2
    stw r3, 0x30(r30)
    stb r0, 0x34(r30)
    b lbl_8012E298
lbl_8012E254:
    lfs f2, 0x80(r29)
    lfs f0, 0xe0(r29)
    lfd f1, lbl_8027AB80(r2)
    fadds f0, f2, f0
    stfs f0, 0x80(r29)
    lfs f2, 0x88(r29)
    lfs f0, 0xe8(r29)
    fadds f0, f2, f0
    stfs f0, 0x88(r29)
    lfs f0, 0xe0(r29)
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0xe0(r29)
    lfs f0, 0xe8(r29)
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0xe8(r29)
lbl_8012E298:
    lfs f1, 0xcc(r29)
    lfs f0, 0xf4(r30)
    fadds f0, f1, f0
    stfs f0, 0xcc(r29)
    lfs f1, 0xcc(r29)
    lfs f2, 0xec(r30)
    lfs f3, 0xf0(r30)
    bl fn_800E413C
    stfs f1, 0xcc(r29)
    mr r3, r30
    mr r4, r29
    bl fn_8012D9FC
    lwz r31, 0x8(r31)
    addi r28, r28, 0x1
lbl_8012E2D0:
    lwz r15, 0x0(r31)
    cmplwi r15, 0x1
    bne lbl_8012DE90
    b lbl_8012FA18
    lwz r26, 0x20(r15)
    b lbl_8012E72C
lbl_8012E2E8:
    lbz r0, 0x28(r4)
    mr r29, r4
    cmpwi r0, 0x1
    beq lbl_8012E630
    bge lbl_8012E718
    cmpwi r0, 0x0
    bge lbl_8012E308
    b lbl_8012E718
lbl_8012E308:
    lha r3, 0xc8(r4)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0xc8(r4)
    bge lbl_8012E5C4
    lfs f2, 0xe4(r4)
    lfs f1, 0xec(r4)
    lfd f0, lbl_8027AB40(r2)
    fadds f1, f2, f1
    stfs f1, 0xe4(r4)
    lfs f1, 0xe4(r4)
    fcmpo cr0, f1, f0
    ble lbl_8012E344
    lfs f0, lbl_8027AB48(r2)
    stfs f0, 0xe4(r4)
lbl_8012E344:
    addi r3, r29, 0x80
    addi r5, r29, 0xe0
    mr r4, r3
    bl fn_8007A788
    lfs f1, 0xe4(r29)
    lfd f0, lbl_8027AB88(r2)
    fabs f1, f1
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xcc(r29)
    lfs f1, 0xcc(r29)
    lfs f2, 0xec(r30)
    lfs f3, 0xf0(r30)
    bl fn_800E413C
    cmpwi r28, 0x0
    stfs f1, 0xcc(r29)
    bne lbl_8012E3C4
    addi r3, r30, 0x64
    addi r5, r29, 0xe0
    mr r4, r3
    bl fn_8007A788
    li r3, 0x0
    bl fn_80062090
    lfs f0, 0x68(r30)
    fcmpo cr0, f0, f1
    bge lbl_8012E3B8
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x68(r30)
lbl_8012E3B8:
    addi r3, r30, 0x70
    addi r4, r30, 0x64
    bl dJointSetCharacterNoMotionDirection
lbl_8012E3C4:
    li r3, 0x0
    bl fn_80062090
    lfs f0, 0x84(r29)
    fcmpo cr0, f0, f1
    bge lbl_8012E718
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x84(r29)
    lis r0, 0x4330
    lfd f1, lbl_8027AB28(r2)
    lwz r3, 0x44(r30)
    stw r0, 0xd8(r1)
    addi r0, r3, 0x1
    lfs f2, lbl_8027AB4C(r2)
    stw r0, 0x44(r30)
    lwz r3, 0x44(r30)
    lwz r15, lbl_8027703C(r13)
    slwi r0, r3, 28
    srwi r3, r3, 31
    subf r0, r3, r0
    rotlwi r0, r0, 4
    add r0, r0, r3
    slwi r0, r0, 12
    srawi r0, r0, 4
    addze r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xdc(r1)
    lfd f0, 0xd8(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0xd0(r1)
    lwz r16, 0xd4(r1)
    bl HSD_Rand
    lis r4, 0x4330
    xoris r0, r3, 0x8000
    stw r0, 0xcc(r1)
    addi r0, r16, 0x2
    lfd f1, lbl_8027AB90(r2)
    srawi r16, r0, 2
    stw r4, 0xc8(r1)
    rlwinm r0, r16, 2, 16, 29
    lfs f0, 0x118(r30)
    addis r3, r15, 0x1
    lfd f7, lbl_8027AB50(r2)
    lfd f8, lbl_8027AB28(r2)
    lfd f2, 0xc8(r1)
    fmsub f0, f1, f0, f7
    lfd f5, lbl_8027AB60(r2)
    fsub f2, f2, f8
    lfsx f4, r15, r0
    lfs f1, -0xfa4(r3)
    stw r4, 0xb8(r1)
    fmul f6, f0, f2
    lfd f2, lbl_8027AB38(r2)
    stw r4, 0xc0(r1)
    lfd f3, lbl_8027AB98(r2)
    lfd f0, lbl_8027AB68(r2)
    fdiv f5, f6, f5
    fadd f5, f7, f5
    frsp f5, f5
    fmuls f4, f4, f5
    fmuls f1, f1, f4
    stfs f1, 0xe0(r29)
    lhz r3, 0x3e(r30)
    lwz r0, 0x44(r30)
    stw r3, 0xbc(r1)
    subf r0, r0, r3
    xoris r0, r0, 0x8000
    lfd f1, 0xb8(r1)
    stw r0, 0xc4(r1)
    fsubs f1, f1, f2
    lfd f2, 0xc0(r1)
    fsubs f2, f2, f8
    fdivs f1, f2, f1
    fmadd f0, f3, f1, f0
    frsp f0, f0
    stfs f0, 0xe4(r29)
    lwz r15, lbl_8027703C(r13)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lis r3, 0x4330
    stw r0, 0xb4(r1)
    addi r0, r16, 0x1000
    lfd f1, lbl_8027AB90(r2)
    rlwinm r0, r0, 2, 16, 29
    stw r3, 0xb0(r1)
    addi r3, r29, 0xe0
    lfs f0, 0x118(r30)
    addis r5, r15, 0x1
    lfd f4, lbl_8027AB50(r2)
    mr r4, r3
    lfd f6, lbl_8027AB28(r2)
    fmsub f3, f1, f0, f4
    lfd f5, 0xb0(r1)
    lfd f2, lbl_8027AB60(r2)
    fsub f5, f5, f6
    lfsx f1, r15, r0
    lfs f0, -0xfa4(r5)
    fmul f3, f3, f5
    fdiv f2, f3, f2
    fadd f2, f4, f2
    frsp f2, f2
    fmuls f1, f1, f2
    fmuls f0, f0, f1
    stfs f0, 0xe8(r29)
    lfs f1, 0x118(r30)
    bl fn_8007A7F4
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xac(r1)
    lfd f3, lbl_8027AB28(r2)
    stw r0, 0xa8(r1)
    lfd f2, lbl_8027AB78(r2)
    lfd f1, 0xa8(r1)
    lfd f0, lbl_8027AB60(r2)
    fsub f1, f1, f3
    fmul f1, f2, f1
    fdiv f0, f1, f0
    fadd f0, f2, f0
    frsp f0, f0
    fneg f0, f0
    stfs f0, 0xec(r29)
    lbz r3, 0x28(r29)
    addi r0, r3, 0x1
    stb r0, 0x28(r29)
    b lbl_8012E718
lbl_8012E5C4:
    cmpwi r28, 0x0
    bne lbl_8012E600
    lwz r5, 0x50(r30)
    addi r3, r30, 0x64
    li r4, 0x3
    bl fn_800F3410
    lwz r4, 0xc(r24)
    addi r3, r30, 0x64
    addi r5, r30, 0x88
    lwz r0, 0x1b0(r4)
    neg r4, r0
    bl fn_800E3ED4
    addi r3, r30, 0x70
    addi r4, r30, 0x64
    bl dJointSetCharacterNoMotionDirection
lbl_8012E600:
    lfs f1, 0xc4(r30)
    mr r3, r23
    addi r4, r29, 0x8c
    bl fn_8007A7F4
    lwz r5, 0xc(r24)
    mr r6, r23
    addi r3, r29, 0x80
    addi r4, r30, 0x64
    lwz r0, 0x1b0(r5)
    neg r5, r0
    bl fn_800E3E58
    b lbl_8012E718
lbl_8012E630:
    lfs f2, 0xe4(r4)
    lfs f1, 0xec(r4)
    lfd f0, lbl_8027AB40(r2)
    fadds f1, f2, f1
    stfs f1, 0xe4(r4)
    lfs f1, 0xe4(r4)
    fcmpo cr0, f1, f0
    ble lbl_8012E658
    lfs f0, lbl_8027AB48(r2)
    stfs f0, 0xe4(r4)
lbl_8012E658:
    lfs f1, 0x84(r29)
    li r3, 0x0
    lfs f0, 0xe4(r29)
    fadds f0, f1, f0
    stfs f0, 0x84(r29)
    bl fn_80062090
    lfs f0, 0x84(r29)
    fcmpo cr0, f0, f1
    bge lbl_8012E6B0
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x84(r29)
    addi r25, r25, 0x1
    lhz r0, 0x3e(r30)
    cmpw r0, r25
    bne lbl_8012E6F4
    lwz r3, 0x30(r30)
    li r0, 0x2
    ori r3, r3, 0x2
    stw r3, 0x30(r30)
    stb r0, 0x34(r30)
    b lbl_8012E6F4
lbl_8012E6B0:
    lfs f2, 0x80(r29)
    lfs f0, 0xe0(r29)
    lfd f1, lbl_8027AB80(r2)
    fadds f0, f2, f0
    stfs f0, 0x80(r29)
    lfs f2, 0x88(r29)
    lfs f0, 0xe8(r29)
    fadds f0, f2, f0
    stfs f0, 0x88(r29)
    lfs f0, 0xe0(r29)
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0xe0(r29)
    lfs f0, 0xe8(r29)
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0xe8(r29)
lbl_8012E6F4:
    lfs f1, 0xcc(r29)
    lfs f0, 0xf4(r30)
    fadds f0, f1, f0
    stfs f0, 0xcc(r29)
    lfs f1, 0xcc(r29)
    lfs f2, 0xec(r30)
    lfs f3, 0xf0(r30)
    bl fn_800E413C
    stfs f1, 0xcc(r29)
lbl_8012E718:
    mr r3, r30
    mr r4, r29
    bl fn_8012D9FC
    lwz r26, 0x8(r26)
    addi r28, r28, 0x1
lbl_8012E72C:
    lwz r4, 0x0(r26)
    cmplwi r4, 0x1
    bne lbl_8012E2E8
    b lbl_8012FA18
    lwz r15, 0x20(r15)
    b lbl_8012EC14
lbl_8012E744:
    lbz r5, 0x28(r3)
    mr r29, r3
    cmpwi r5, 0x1
    beq lbl_8012E8B0
    bge lbl_8012E764
    cmpwi r5, 0x0
    bge lbl_8012E770
    b lbl_8012EBDC
lbl_8012E764:
    cmpwi r5, 0x3
    bge lbl_8012EBDC
    b lbl_8012EB24
lbl_8012E770:
    lha r4, 0xca(r3)
    lha r0, 0xc8(r3)
    cmpw r4, r0
    bge lbl_8012E894
    addi r0, r4, 0x1
    lis r4, 0x4330
    sth r0, 0xca(r3)
    lfd f4, lbl_8027AB28(r2)
    lha r6, 0xc8(r3)
    lha r5, 0xca(r3)
    mullw r0, r6, r6
    stw r4, 0xd8(r1)
    subf r5, r5, r6
    lfs f2, 0x38(r3)
    lfs f0, 0x2c(r3)
    xoris r5, r5, 0x8000
    stw r5, 0xdc(r1)
    xoris r0, r0, 0x8000
    fsubs f0, f0, f2
    lfd f3, lbl_8027AB38(r2)
    lfd f1, 0xd8(r1)
    stw r0, 0xd4(r1)
    fsubs f1, f1, f4
    stw r4, 0xd0(r1)
    fmuls f5, f1, f1
    lfd f1, 0xd0(r1)
    stw r4, 0xb8(r1)
    fsubs f6, f1, f4
    fmuls f0, f5, f0
    stw r4, 0xc0(r1)
    stw r4, 0xb0(r1)
    fdivs f0, f0, f6
    stw r4, 0xc8(r1)
    fadds f0, f2, f0
    stfs f0, 0x80(r3)
    lfs f1, 0x3c(r3)
    lfs f0, 0x30(r3)
    fsubs f0, f0, f1
    fmuls f0, f5, f0
    fdivs f0, f0, f6
    fadds f0, f1, f0
    stfs f0, 0x84(r3)
    lfs f1, 0x40(r3)
    lfs f0, 0x34(r3)
    fsubs f0, f0, f1
    fmuls f0, f5, f0
    fdivs f0, f0, f6
    fadds f0, f1, f0
    stfs f0, 0x88(r3)
    lbz r5, 0xe7(r30)
    lha r0, 0xca(r3)
    stw r5, 0xbc(r1)
    xoris r4, r0, 0x8000
    lha r0, 0xc8(r3)
    lfd f0, 0xb8(r1)
    stw r4, 0xc4(r1)
    xoris r0, r0, 0x8000
    fsubs f0, f0, f3
    lfs f1, 0xd4(r3)
    lfd f2, 0xc0(r1)
    stw r0, 0xb4(r1)
    fsubs f2, f2, f4
    fsubs f1, f1, f0
    lfd f0, 0xb0(r1)
    stw r5, 0xcc(r1)
    fsubs f0, f0, f4
    fmuls f1, f2, f1
    lfd f2, 0xc8(r1)
    fsubs f2, f2, f3
    fdivs f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0xd0(r3)
    b lbl_8012EBDC
lbl_8012E894:
    addi r0, r5, 0x1
    li r4, 0x0
    stb r0, 0x28(r3)
    li r0, 0x6
    sth r4, 0xca(r3)
    sth r0, 0xc8(r3)
    b lbl_8012EBDC
lbl_8012E8B0:
    lha r4, 0xca(r3)
    addi r0, r4, 0x1
    sth r0, 0xca(r3)
    lha r4, 0xca(r3)
    lha r0, 0xc8(r3)
    cmpw r4, r0
    bgt lbl_8012E8D8
    lwz r0, 0x30(r30)
    clrlwi. r0, r0, 31
    beq lbl_8012EBDC
lbl_8012E8D8:
    lfs f2, 0xe4(r29)
    lfs f1, 0xec(r29)
    lfd f0, lbl_8027AB40(r2)
    fadds f1, f2, f1
    stfs f1, 0xe4(r29)
    lfs f1, 0xe4(r29)
    fcmpo cr0, f1, f0
    ble lbl_8012E900
    lfs f0, lbl_8027AB48(r2)
    stfs f0, 0xe4(r29)
lbl_8012E900:
    addi r3, r29, 0x80
    addi r5, r29, 0xe0
    mr r4, r3
    bl fn_8007A788
    cmpwi r28, 0x0
    bne lbl_8012E948
    addi r3, r30, 0x70
    addi r5, r29, 0xe0
    mr r4, r3
    bl fn_8007A788
    li r3, 0x0
    bl fn_80062090
    lfs f0, 0x74(r30)
    fcmpo cr0, f0, f1
    bge lbl_8012E948
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x74(r30)
lbl_8012E948:
    li r3, 0x0
    bl fn_80062090
    lfs f0, 0x84(r29)
    fcmpo cr0, f0, f1
    bge lbl_8012EBDC
    lwz r3, 0x44(r30)
    lis r0, 0x4330
    stw r0, 0xd8(r1)
    addi r0, r3, 0x1
    lfd f1, lbl_8027AB28(r2)
    stw r0, 0x44(r30)
    lfs f2, lbl_8027AB4C(r2)
    lwz r3, 0x44(r30)
    lwz r16, lbl_8027703C(r13)
    slwi r0, r3, 28
    srwi r3, r3, 31
    subf r0, r3, r0
    rotlwi r0, r0, 4
    add r0, r0, r3
    slwi r0, r0, 12
    srawi r0, r0, 4
    addze r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xdc(r1)
    lfd f0, 0xd8(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0xd0(r1)
    lwz r26, 0xd4(r1)
    bl HSD_Rand
    lis r4, 0x4330
    xoris r0, r3, 0x8000
    stw r0, 0xcc(r1)
    addi r0, r26, 0x2
    srawi r26, r0, 2
    lfd f6, lbl_8027AB28(r2)
    stw r4, 0xc8(r1)
    rlwinm r0, r26, 2, 16, 29
    lfd f0, lbl_8027ABA0(r2)
    addis r3, r16, 0x1
    lfd f1, 0xc8(r1)
    lfd f2, lbl_8027AB60(r2)
    fsub f1, f1, f6
    lfd f4, lbl_8027AB50(r2)
    lfsx f3, r16, r0
    stw r4, 0xb8(r1)
    fmul f5, f0, f1
    lfs f0, -0xfa4(r3)
    stw r4, 0xc0(r1)
    lfd f1, lbl_8027AB38(r2)
    fdiv f5, f5, f2
    lfd f2, lbl_8027AB98(r2)
    fadd f4, f4, f5
    frsp f4, f4
    fmuls f3, f3, f4
    fmuls f0, f0, f3
    stfs f0, 0xe0(r29)
    lhz r3, 0x3e(r30)
    lwz r0, 0x44(r30)
    stw r3, 0xbc(r1)
    subf r0, r0, r3
    xoris r0, r0, 0x8000
    lfd f0, 0xb8(r1)
    stw r0, 0xc4(r1)
    fsubs f0, f0, f1
    lfd f1, 0xc0(r1)
    fsubs f1, f1, f6
    fdivs f0, f1, f0
    fmadd f0, f2, f0, f2
    frsp f0, f0
    stfs f0, 0xe4(r29)
    lwz r16, lbl_8027703C(r13)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lis r4, 0x4330
    stw r0, 0xb4(r1)
    addi r0, r26, 0x1000
    lfd f2, lbl_8027AB28(r2)
    rlwinm r0, r0, 2, 16, 29
    stw r4, 0xb0(r1)
    addis r3, r16, 0x1
    lfd f0, lbl_8027ABA0(r2)
    lfd f1, 0xb0(r1)
    lfd f3, lbl_8027AB60(r2)
    fsub f4, f1, f2
    lfd f2, lbl_8027AB50(r2)
    lfsx f1, r16, r0
    fmul f4, f0, f4
    lfs f0, -0xfa4(r3)
    fdiv f3, f4, f3
    fadd f2, f2, f3
    frsp f2, f2
    fmuls f1, f1, f2
    fmuls f0, f0, f1
    stfs f0, 0xe8(r29)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xac(r1)
    li r3, 0x0
    lfd f3, lbl_8027AB28(r2)
    stw r0, 0xa8(r1)
    lfd f2, lbl_8027AB78(r2)
    lfd f1, 0xa8(r1)
    lfd f0, lbl_8027AB60(r2)
    fsub f1, f1, f3
    fmul f1, f2, f1
    fdiv f0, f1, f0
    fadd f0, f2, f0
    frsp f0, f0
    fneg f0, f0
    stfs f0, 0xec(r29)
    bl fn_80062090
    stfs f1, 0x84(r29)
    lbz r3, 0x28(r29)
    addi r0, r3, 0x1
    stb r0, 0x28(r29)
    b lbl_8012EBDC
lbl_8012EB24:
    lfs f2, 0xe4(r3)
    lfs f1, 0xec(r3)
    lfd f0, lbl_8027AB40(r2)
    fadds f1, f2, f1
    stfs f1, 0xe4(r3)
    lfs f1, 0xe4(r3)
    fcmpo cr0, f1, f0
    ble lbl_8012EB4C
    lfs f0, lbl_8027AB48(r2)
    stfs f0, 0xe4(r3)
lbl_8012EB4C:
    lfs f1, 0x84(r29)
    li r3, 0x0
    lfs f0, 0xe4(r29)
    fadds f0, f1, f0
    stfs f0, 0x84(r29)
    bl fn_80062090
    lfs f0, 0x84(r29)
    fcmpo cr0, f0, f1
    bge lbl_8012EB98
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x84(r29)
    addi r25, r25, 0x1
    lhz r0, 0x3e(r30)
    cmpw r0, r25
    bne lbl_8012EBDC
    li r0, 0x2
    stb r0, 0x34(r30)
    b lbl_8012EBDC
lbl_8012EB98:
    lfs f2, 0x80(r29)
    lfs f0, 0xe0(r29)
    lfd f1, lbl_8027AB80(r2)
    fadds f0, f2, f0
    stfs f0, 0x80(r29)
    lfs f2, 0x88(r29)
    lfs f0, 0xe8(r29)
    fadds f0, f2, f0
    stfs f0, 0x88(r29)
    lfs f0, 0xe0(r29)
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0xe0(r29)
    lfs f0, 0xe8(r29)
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0xe8(r29)
lbl_8012EBDC:
    lfs f1, 0xcc(r29)
    lfs f0, 0xf4(r30)
    fadds f0, f1, f0
    stfs f0, 0xcc(r29)
    lfs f1, 0xcc(r29)
    lfs f2, 0xec(r30)
    lfs f3, 0xf0(r30)
    bl fn_800E413C
    stfs f1, 0xcc(r29)
    mr r3, r30
    mr r4, r29
    bl fn_8012D9FC
    lwz r15, 0x8(r15)
    addi r28, r28, 0x1
lbl_8012EC14:
    lwz r3, 0x0(r15)
    cmplwi r3, 0x1
    bne lbl_8012E744
    b lbl_8012FA18
    lwz r15, 0x20(r15)
    b lbl_8012EDC0
lbl_8012EC2C:
    lbz r0, 0x28(r3)
    mr r29, r3
    cmpwi r0, 0x0
    beq lbl_8012EC40
    b lbl_8012ED88
lbl_8012EC40:
    lha r4, 0xca(r3)
    lha r0, 0xc8(r3)
    cmpw r4, r0
    bge lbl_8012ED64
    addi r0, r4, 0x1
    lis r4, 0x4330
    sth r0, 0xca(r3)
    lfd f4, lbl_8027AB28(r2)
    lha r6, 0xc8(r3)
    lha r5, 0xca(r3)
    mullw r0, r6, r6
    stw r4, 0xd8(r1)
    subf r5, r5, r6
    lfs f2, 0x38(r3)
    lfs f0, 0x2c(r3)
    xoris r5, r5, 0x8000
    stw r5, 0xdc(r1)
    xoris r0, r0, 0x8000
    fsubs f0, f0, f2
    lfd f3, lbl_8027AB38(r2)
    lfd f1, 0xd8(r1)
    stw r0, 0xd4(r1)
    fsubs f1, f1, f4
    stw r4, 0xd0(r1)
    fmuls f5, f1, f1
    lfd f1, 0xd0(r1)
    stw r4, 0xb8(r1)
    fsubs f6, f1, f4
    fmuls f0, f5, f0
    stw r4, 0xc0(r1)
    stw r4, 0xb0(r1)
    fdivs f0, f0, f6
    stw r4, 0xc8(r1)
    fadds f0, f2, f0
    stfs f0, 0x80(r3)
    lfs f1, 0x3c(r3)
    lfs f0, 0x30(r3)
    fsubs f0, f0, f1
    fmuls f0, f5, f0
    fdivs f0, f0, f6
    fadds f0, f1, f0
    stfs f0, 0x84(r3)
    lfs f1, 0x40(r3)
    lfs f0, 0x34(r3)
    fsubs f0, f0, f1
    fmuls f0, f5, f0
    fdivs f0, f0, f6
    fadds f0, f1, f0
    stfs f0, 0x88(r3)
    lbz r5, 0xe7(r30)
    lha r0, 0xca(r3)
    stw r5, 0xbc(r1)
    xoris r4, r0, 0x8000
    lha r0, 0xc8(r3)
    lfd f0, 0xb8(r1)
    stw r4, 0xc4(r1)
    xoris r0, r0, 0x8000
    fsubs f0, f0, f3
    lfs f1, 0xd4(r3)
    lfd f2, 0xc0(r1)
    stw r0, 0xb4(r1)
    fsubs f2, f2, f4
    fsubs f1, f1, f0
    lfd f0, 0xb0(r1)
    stw r5, 0xcc(r1)
    fsubs f0, f0, f4
    fmuls f1, f2, f1
    lfd f2, 0xc8(r1)
    fsubs f2, f2, f3
    fdivs f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0xd0(r3)
    b lbl_8012ED88
lbl_8012ED64:
    lhz r0, 0x3e(r30)
    addi r25, r25, 0x1
    cmpw r0, r25
    bne lbl_8012ED88
    lwz r3, 0x30(r30)
    li r0, 0x2
    ori r3, r3, 0x2
    stw r3, 0x30(r30)
    stb r0, 0x34(r30)
lbl_8012ED88:
    lfs f1, 0xcc(r29)
    lfs f0, 0xf4(r30)
    fadds f0, f1, f0
    stfs f0, 0xcc(r29)
    lfs f1, 0xcc(r29)
    lfs f2, 0xec(r30)
    lfs f3, 0xf0(r30)
    bl fn_800E413C
    stfs f1, 0xcc(r29)
    mr r3, r30
    mr r4, r29
    bl fn_8012D9FC
    lwz r15, 0x8(r15)
    addi r28, r28, 0x1
lbl_8012EDC0:
    lwz r3, 0x0(r15)
    cmplwi r3, 0x1
    bne lbl_8012EC2C
    b lbl_8012FA18
    lwz r3, 0xe8(r1)
    li r25, 0x0
    lwz r4, 0xc(r24)
    mr r26, r25
    lwz r5, 0x0(r3)
    lwz r3, 0x114(r4)
    lwz r4, 0x110(r4)
    mr r6, r5
    bl fn_80114B0C
    mr r4, r3
    addi r3, r1, 0x68
    bl fn_800EEBEC
    lwz r3, 0xec(r1)
    lfs f0, 0x0(r3)
    stfs f0, 0xc4(r15)
    lwz r16, 0x20(r15)
    b lbl_8012EF88
lbl_8012EE14:
    lbz r0, 0x28(r15)
    mr r29, r15
    cmpwi r0, 0x0
    beq lbl_8012EE28
    b lbl_8012EF50
lbl_8012EE28:
    lha r3, 0xc8(r15)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0xc8(r15)
    bge lbl_8012EE60
    addi r3, r15, 0x80
    addi r5, r15, 0xe0
    mr r4, r3
    bl fn_8007A81C
    addi r3, r15, 0xe0
    lfs f1, lbl_8027ABA8(r2)
    mr r4, r3
    bl fn_8007A7F4
    b lbl_8012EF50
lbl_8012EE60:
    lis r3, lbl_80204FD0@ha
    slwi r0, r25, 2
    addi r4, r3, lbl_80204FD0@l
    mr r3, r23
    lfsx f1, r4, r0
    addi r4, r15, 0x8c
    bl fn_8007A7F4
    lwz r5, 0xc(r24)
    mr r6, r23
    addi r3, r15, 0x80
    addi r4, r1, 0x68
    lwz r0, 0x1b0(r5)
    neg r5, r0
    bl fn_800E3E58
    lwz r6, 0xc(r24)
    lis r4, lbl_80213AF0@ha
    mulli r5, r25, 0xc
    addi r3, r15, 0x80
    lwz r6, 0x1b0(r6)
    addi r0, r4, lbl_80213AF0@l
    neg r4, r6
    add r5, r0, r5
    bl fn_800E3ED4
    lwz r5, 0x50(r30)
    addi r3, r30, 0x64
    li r4, 0x3
    bl fn_800F3410
    lwz r4, 0xc(r24)
    addi r3, r30, 0x64
    addi r5, r30, 0x88
    lwz r0, 0x1b0(r4)
    neg r4, r0
    bl fn_800E3ED4
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x68(r30)
    addi r3, r30, 0x70
    addi r4, r30, 0x64
    bl dJointSetCharacterNoMotionDirection
    lhz r0, 0x38(r30)
    addi r26, r26, 0x1
    cmpw r26, r0
    blt lbl_8012EF50
    addi r25, r25, 0x1
    cmpwi r25, 0x12
    blt lbl_8012EF1C
    li r25, 0x0
lbl_8012EF1C:
    lis r3, lbl_80204F38@ha
    lwz r6, 0xc(r24)
    addi r4, r3, lbl_80204F38@l
    slwi r0, r25, 3
    lwzx r5, r4, r0
    lwz r3, 0x114(r6)
    lwz r4, 0x110(r6)
    mr r6, r5
    bl fn_80114B0C
    mr r4, r3
    addi r3, r1, 0x68
    bl fn_800EEBEC
    li r26, 0x0
lbl_8012EF50:
    lfs f1, 0xcc(r29)
    lfs f0, 0xf4(r30)
    fadds f0, f1, f0
    stfs f0, 0xcc(r29)
    lfs f1, 0xcc(r29)
    lfs f2, 0xec(r30)
    lfs f3, 0xf0(r30)
    bl fn_800E413C
    stfs f1, 0xcc(r29)
    mr r3, r30
    mr r4, r29
    bl fn_8012D9FC
    lwz r16, 0x8(r16)
    addi r28, r28, 0x1
lbl_8012EF88:
    lwz r15, 0x0(r16)
    cmplwi r15, 0x1
    bne lbl_8012EE14
    b lbl_8012FA18
    lfs f1, 0x110(r15)
    addi r3, r15, 0x64
    lfs f0, 0x108(r15)
    mr r4, r3
    addi r5, r15, 0x10c
    fsubs f0, f1, f0
    stfs f0, 0x110(r15)
    bl fn_8007A81C
    addi r3, r15, 0x70
    addi r4, r15, 0x64
    bl dJointSetCharacterNoMotionDirection
    lwz r27, 0x20(r15)
    b lbl_8012F2D0
lbl_8012EFCC:
    lbz r0, 0x28(r15)
    mr r29, r15
    cmpwi r0, 0x1
    beq lbl_8012F214
    bge lbl_8012F2CC
    cmpwi r0, 0x0
    bge lbl_8012EFEC
    b lbl_8012F2CC
lbl_8012EFEC:
    lha r3, 0xc8(r15)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0xc8(r15)
    bge lbl_8012F2CC
    addi r3, r15, 0x80
    addi r5, r15, 0xe0
    mr r4, r3
    bl fn_8007A81C
    addi r3, r15, 0xe0
    lfs f1, lbl_8027ABAC(r2)
    mr r4, r3
    bl fn_8007A7F4
    li r3, 0x0
    bl fn_80062090
    lfs f0, 0x84(r15)
    fcmpo cr0, f0, f1
    bge lbl_8012F2CC
    lfs f1, 0xe4(r15)
    lfs f0, lbl_8027AB30(r2)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_8012F2CC
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x84(r15)
    lis r0, 0x4330
    lfd f1, lbl_8027AB28(r2)
    lwz r3, 0x44(r30)
    stw r0, 0xd8(r1)
    addi r0, r3, 0x1
    lfs f2, lbl_8027AB4C(r2)
    stw r0, 0x44(r30)
    lwz r3, 0x44(r30)
    lwz r16, lbl_8027703C(r13)
    slwi r0, r3, 28
    srwi r3, r3, 31
    subf r0, r3, r0
    rotlwi r0, r0, 4
    add r0, r0, r3
    slwi r0, r0, 12
    srawi r0, r0, 4
    addze r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0xdc(r1)
    lfd f0, 0xd8(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0xd0(r1)
    lwz r26, 0xd4(r1)
    bl HSD_Rand
    lis r4, 0x4330
    xoris r0, r3, 0x8000
    stw r0, 0xcc(r1)
    addi r0, r26, 0x2
    srawi r26, r0, 2
    lfd f7, lbl_8027AB28(r2)
    stw r4, 0xc8(r1)
    rlwinm r0, r26, 2, 16, 29
    lfd f1, lbl_8027ABB8(r2)
    addis r3, r16, 0x1
    lfd f0, 0xc8(r1)
    lfd f5, lbl_8027ABB0(r2)
    fsub f2, f0, f7
    lfd f0, lbl_8027AB60(r2)
    lfsx f4, r16, r0
    stw r4, 0xb8(r1)
    fmul f3, f1, f2
    lfs f1, -0xfa4(r3)
    stw r4, 0xc0(r1)
    lfd f2, lbl_8027AB38(r2)
    fdiv f6, f3, f0
    lfd f3, lbl_8027AB98(r2)
    lfd f0, lbl_8027AB68(r2)
    fadd f5, f5, f6
    frsp f5, f5
    fmuls f4, f4, f5
    fmuls f1, f1, f4
    stfs f1, 0xe0(r15)
    lhz r3, 0x3e(r30)
    lwz r0, 0x44(r30)
    stw r3, 0xbc(r1)
    subf r0, r0, r3
    xoris r0, r0, 0x8000
    lfd f1, 0xb8(r1)
    stw r0, 0xc4(r1)
    fsubs f1, f1, f2
    lfd f2, 0xc0(r1)
    fsubs f2, f2, f7
    fdivs f1, f2, f1
    fmadd f0, f3, f1, f0
    frsp f0, f0
    stfs f0, 0xe4(r15)
    lwz r16, lbl_8027703C(r13)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lis r4, 0x4330
    stw r0, 0xb4(r1)
    addi r0, r26, 0x1000
    lfd f2, lbl_8027AB28(r2)
    rlwinm r0, r0, 2, 16, 29
    stw r4, 0xb0(r1)
    addis r3, r16, 0x1
    lfd f0, lbl_8027ABB8(r2)
    lfd f1, 0xb0(r1)
    lfd f3, lbl_8027AB60(r2)
    fsub f4, f1, f2
    lfd f2, lbl_8027ABB0(r2)
    lfsx f1, r16, r0
    fmul f4, f0, f4
    lfs f0, -0xfa4(r3)
    fdiv f3, f4, f3
    fadd f2, f2, f3
    frsp f2, f2
    fmuls f1, f1, f2
    fmuls f0, f0, f1
    stfs f0, 0xe8(r15)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xac(r1)
    lfd f3, lbl_8027AB28(r2)
    stw r0, 0xa8(r1)
    lfd f2, lbl_8027AB78(r2)
    lfd f1, 0xa8(r1)
    lfd f0, lbl_8027AB60(r2)
    fsub f1, f1, f3
    fmul f1, f2, f1
    fdiv f0, f1, f0
    fadd f0, f2, f0
    frsp f0, f0
    fneg f0, f0
    stfs f0, 0xec(r15)
    lbz r3, 0x28(r15)
    addi r0, r3, 0x1
    stb r0, 0x28(r15)
    b lbl_8012F2CC
lbl_8012F214:
    lfs f2, 0xe4(r15)
    lfs f1, 0xec(r15)
    lfd f0, lbl_8027AB40(r2)
    fadds f1, f2, f1
    stfs f1, 0xe4(r15)
    lfs f1, 0xe4(r15)
    fcmpo cr0, f1, f0
    ble lbl_8012F23C
    lfs f0, lbl_8027AB48(r2)
    stfs f0, 0xe4(r15)
lbl_8012F23C:
    lfs f1, 0x84(r29)
    li r3, 0x0
    lfs f0, 0xe4(r29)
    fadds f0, f1, f0
    stfs f0, 0x84(r29)
    bl fn_80062090
    lfs f0, 0x84(r29)
    fcmpo cr0, f0, f1
    bge lbl_8012F288
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x84(r29)
    addi r25, r25, 0x1
    lhz r0, 0x3e(r30)
    cmpw r0, r25
    bne lbl_8012F2CC
    li r0, 0x2
    stb r0, 0x34(r30)
    b lbl_8012F2CC
lbl_8012F288:
    lfs f2, 0x80(r29)
    lfs f0, 0xe0(r29)
    lfd f1, lbl_8027AB80(r2)
    fadds f0, f2, f0
    stfs f0, 0x80(r29)
    lfs f2, 0x88(r29)
    lfs f0, 0xe8(r29)
    fadds f0, f2, f0
    stfs f0, 0x88(r29)
    lfs f0, 0xe0(r29)
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0xe0(r29)
    lfs f0, 0xe8(r29)
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0xe8(r29)
lbl_8012F2CC:
    lwz r27, 0x8(r27)
lbl_8012F2D0:
    lwz r15, 0x0(r27)
    cmplwi r15, 0x1
    bne lbl_8012EFCC
    lfs f1, 0xcc(r29)
    lfs f0, 0xf4(r30)
    fadds f0, f1, f0
    stfs f0, 0xcc(r29)
    lfs f1, 0xcc(r29)
    lfs f2, 0xec(r30)
    lfs f3, 0xf0(r30)
    bl fn_800E413C
    stfs f1, 0xcc(r29)
    mr r3, r30
    mr r4, r29
    bl fn_8012D9FC
    li r28, 0x1
    b lbl_8012FA18
    lwz r3, 0xf0(r1)
    lwz r0, 0x34(r3)
    clrlwi. r0, r0, 29
    bne lbl_8012F358
    lwz r5, 0x54(r15)
    addi r3, r15, 0x7c
    li r4, 0x3
    bl fn_800F3410
    lwz r4, 0xc(r24)
    addi r3, r15, 0x7c
    addi r5, r15, 0x94
    lwz r0, 0x1b0(r4)
    neg r4, r0
    bl fn_800E3ED4
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x80(r15)
lbl_8012F358:
    lfs f1, 0xd8(r30)
    addi r3, r30, 0x64
    lfs f2, 0xdc(r30)
    addi r4, r30, 0x7c
    lfs f3, 0xe0(r30)
    bl fn_800E3F50
    addi r3, r30, 0x70
    addi r4, r30, 0x64
    bl dJointSetCharacterNoMotionDirection
    lwz r16, 0x20(r30)
    b lbl_8012F418
lbl_8012F384:
    lha r5, 0xca(r15)
    mr r29, r15
    addi r3, r15, 0x80
    addi r4, r30, 0x64
    addi r0, r5, 0x1
    addi r5, r15, 0x44
    sth r0, 0xca(r15)
    bl fn_8007A81C
    lha r3, 0xca(r15)
    lha r0, 0xc8(r15)
    cmpw r3, r0
    ble lbl_8012F3E0
    li r0, 0x3
    lfs f0, lbl_8027ABC0(r2)
    stb r0, 0x34(r30)
    stfs f0, 0xd8(r30)
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0xa
    srawi r0, r0, 16
    addze r3, r0
    addi r0, r3, 0xf
    sth r0, 0xc8(r15)
lbl_8012F3E0:
    lfs f1, 0xcc(r29)
    lfs f0, 0xf4(r30)
    fadds f0, f1, f0
    stfs f0, 0xcc(r29)
    lfs f1, 0xcc(r29)
    lfs f2, 0xec(r30)
    lfs f3, 0xf0(r30)
    bl fn_800E413C
    stfs f1, 0xcc(r29)
    mr r3, r30
    mr r4, r29
    bl fn_8012D9FC
    lwz r16, 0x8(r16)
    addi r28, r28, 0x1
lbl_8012F418:
    lwz r15, 0x0(r16)
    cmplwi r15, 0x1
    bne lbl_8012F384
    b lbl_8012FA18
    lwz r16, 0x20(r15)
    lfs f31, lbl_8027AB30(r2)
    b lbl_8012F4A8
lbl_8012F434:
    lha r3, 0xca(r15)
    mr r29, r15
    addi r0, r3, 0x1
    sth r0, 0xca(r15)
    lfs f1, 0xd0(r15)
    lfs f0, 0xd4(r15)
    fsubs f0, f1, f0
    stfs f0, 0xd0(r15)
    lfs f1, 0x84(r15)
    lfs f0, 0xd8(r30)
    fadds f0, f1, f0
    stfs f0, 0x84(r15)
    lfs f0, 0xd0(r15)
    fcmpo cr0, f0, f31
    cror eq, lt, eq
    bne lbl_8012F494
    addi r3, r15, 0x18
    bl fn_800EEC18
    mr r3, r15
    bl fn_800EEC18
    mr r3, r15
    addi r4, r15, 0xc
    addi r5, r24, 0x44
    bl fn_800EED0C
lbl_8012F494:
    mr r3, r30
    mr r4, r29
    bl fn_8012D9FC
    lwz r16, 0x8(r16)
    addi r28, r28, 0x1
lbl_8012F4A8:
    lwz r15, 0x0(r16)
    cmplwi r15, 0x1
    bne lbl_8012F434
    b lbl_8012FA18
    lwz r5, 0x54(r15)
    mr r3, r23
    li r4, 0x3
    bl fn_800F3410
    lwz r4, 0xc(r24)
    mr r3, r23
    addi r5, r15, 0x94
    lwz r0, 0x1b0(r4)
    neg r4, r0
    bl fn_800E3ED4
    lwz r5, 0x58(r15)
    mr r3, r14
    li r4, 0x3
    bl fn_800F3410
    lwz r4, 0xc(r24)
    mr r3, r14
    addi r5, r15, 0xa0
    lwz r0, 0x1b0(r4)
    neg r4, r0
    bl fn_800E3ED4
    lwz r5, 0x5c(r15)
    mr r3, r22
    li r4, 0x3
    bl fn_800F3410
    lwz r4, 0xc(r24)
    mr r3, r22
    addi r5, r15, 0xac
    lwz r0, 0x1b0(r4)
    neg r4, r0
    bl fn_800E3ED4
    lwz r5, 0x60(r15)
    mr r3, r21
    li r4, 0x3
    bl fn_800F3410
    lwz r4, 0xc(r24)
    mr r3, r21
    addi r5, r15, 0xb8
    lwz r0, 0x1b0(r4)
    neg r4, r0
    bl fn_800E3ED4
    lwz r16, 0x20(r15)
    b lbl_8012FA0C
lbl_8012F560:
    lha r3, 0xca(r15)
    mr r29, r15
    addi r0, r3, 0x1
    sth r0, 0xca(r15)
    lbz r0, 0x28(r15)
    cmpwi r0, 0x2
    beq lbl_8012F6A4
    bge lbl_8012F590
    cmpwi r0, 0x0
    beq lbl_8012F9AC
    bge lbl_8012F5A0
    b lbl_8012F9AC
lbl_8012F590:
    cmpwi r0, 0x4
    beq lbl_8012F8AC
    bge lbl_8012F9AC
    b lbl_8012F7A8
lbl_8012F5A0:
    lwz r5, 0xc(r24)
    addi r3, r1, 0x38
    addi r4, r30, 0x64
    addi r6, r15, 0x44
    lwz r0, 0x1b0(r5)
    neg r5, r0
    bl fn_800E3E58
    lwz r5, 0xc(r24)
    mr r3, r20
    mr r4, r23
    addi r6, r15, 0x50
    lwz r0, 0x1b0(r5)
    neg r5, r0
    bl fn_800E3E58
    lwz r5, 0xc(r24)
    mr r3, r19
    mr r4, r14
    addi r6, r15, 0x5c
    lwz r0, 0x1b0(r5)
    neg r5, r0
    bl fn_800E3E58
    lha r4, 0xca(r15)
    lis r3, 0x4330
    lha r0, 0xc8(r15)
    xoris r4, r4, 0x8000
    stw r3, 0xd8(r1)
    xoris r0, r0, 0x8000
    lfd f3, lbl_8027AB28(r2)
    stw r4, 0xdc(r1)
    lfd f0, lbl_8027ABC8(r2)
    lfd f1, 0xd8(r1)
    stw r0, 0xd4(r1)
    fsubs f2, f1, f3
    stw r3, 0xd0(r1)
    lfd f1, 0xd0(r1)
    fsubs f1, f1, f3
    fdivs f30, f2, f1
    fcmpo cr0, f0, f30
    bge lbl_8012F640
    lfs f30, lbl_8027ABC4(r2)
lbl_8012F640:
    lfs f0, lbl_8027ABC4(r2)
    addi r3, r1, 0x8
    addi r4, r1, 0x38
    fsubs f31, f0, f30
    fmuls f1, f31, f31
    bl fn_8007A7F4
    lfs f0, lbl_8027ABD0(r2)
    mr r3, r18
    mr r4, r20
    fmuls f0, f0, f31
    fmuls f1, f0, f30
    bl fn_8007A7F4
    fmuls f1, f30, f30
    mr r3, r17
    mr r4, r19
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r18
    mr r4, r3
    bl fn_8007A81C
    mr r5, r17
    addi r3, r29, 0x80
    addi r4, r1, 0x8
    bl fn_8007A81C
    b lbl_8012F9AC
lbl_8012F6A4:
    lwz r5, 0xc(r24)
    addi r3, r1, 0x38
    addi r4, r30, 0x64
    addi r6, r15, 0x44
    lwz r0, 0x1b0(r5)
    neg r5, r0
    bl fn_800E3E58
    lwz r5, 0xc(r24)
    mr r3, r20
    mr r4, r22
    addi r6, r15, 0x68
    lwz r0, 0x1b0(r5)
    neg r5, r0
    bl fn_800E3E58
    lwz r5, 0xc(r24)
    mr r3, r19
    mr r4, r21
    addi r6, r15, 0x74
    lwz r0, 0x1b0(r5)
    neg r5, r0
    bl fn_800E3E58
    lha r4, 0xca(r15)
    lis r3, 0x4330
    lha r0, 0xc8(r15)
    xoris r4, r4, 0x8000
    stw r3, 0xd8(r1)
    xoris r0, r0, 0x8000
    lfd f3, lbl_8027AB28(r2)
    stw r4, 0xdc(r1)
    lfd f0, lbl_8027ABC8(r2)
    lfd f1, 0xd8(r1)
    stw r0, 0xd4(r1)
    fsubs f2, f1, f3
    stw r3, 0xd0(r1)
    lfd f1, 0xd0(r1)
    fsubs f1, f1, f3
    fdivs f30, f2, f1
    fcmpo cr0, f0, f30
    bge lbl_8012F744
    lfs f30, lbl_8027ABC4(r2)
lbl_8012F744:
    lfs f0, lbl_8027ABC4(r2)
    addi r3, r1, 0x8
    addi r4, r1, 0x38
    fsubs f31, f0, f30
    fmuls f1, f31, f31
    bl fn_8007A7F4
    lfs f0, lbl_8027ABD0(r2)
    mr r3, r18
    mr r4, r20
    fmuls f0, f0, f31
    fmuls f1, f0, f30
    bl fn_8007A7F4
    fmuls f1, f30, f30
    mr r3, r17
    mr r4, r19
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r18
    mr r4, r3
    bl fn_8007A81C
    mr r5, r17
    addi r3, r29, 0x80
    addi r4, r1, 0x8
    bl fn_8007A81C
    b lbl_8012F9AC
lbl_8012F7A8:
    lwz r5, 0xc(r24)
    addi r3, r1, 0x38
    addi r4, r30, 0x64
    addi r6, r15, 0x44
    lwz r0, 0x1b0(r5)
    neg r5, r0
    bl fn_800E3E58
    lwz r5, 0xc(r24)
    mr r3, r20
    mr r4, r23
    addi r6, r15, 0x50
    lwz r0, 0x1b0(r5)
    neg r5, r0
    bl fn_800E3E58
    lwz r5, 0xc(r24)
    mr r3, r19
    mr r4, r14
    addi r6, r15, 0x5c
    lwz r0, 0x1b0(r5)
    neg r5, r0
    bl fn_800E3E58
    lha r4, 0xca(r15)
    lis r3, 0x4330
    lha r0, 0xc8(r15)
    xoris r4, r4, 0x8000
    stw r3, 0xd8(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_8027AB28(r2)
    stw r4, 0xdc(r1)
    lfs f3, 0xec(r15)
    lfd f0, 0xd8(r1)
    stw r0, 0xd4(r1)
    fsubs f1, f0, f2
    stw r3, 0xd0(r1)
    lfd f0, 0xd0(r1)
    fsubs f0, f0, f2
    fdivs f30, f1, f0
    fcmpo cr0, f30, f3
    ble lbl_8012F848
    fmr f30, f3
lbl_8012F848:
    lfs f0, lbl_8027ABC4(r2)
    addi r3, r1, 0x8
    addi r4, r1, 0x38
    fsubs f31, f0, f30
    fmuls f1, f31, f31
    bl fn_8007A7F4
    lfs f0, lbl_8027ABD0(r2)
    mr r3, r18
    mr r4, r20
    fmuls f0, f0, f31
    fmuls f1, f0, f30
    bl fn_8007A7F4
    fmuls f1, f30, f30
    mr r3, r17
    mr r4, r19
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r18
    mr r4, r3
    bl fn_8007A81C
    mr r5, r17
    addi r3, r29, 0x80
    addi r4, r1, 0x8
    bl fn_8007A81C
    b lbl_8012F9AC
lbl_8012F8AC:
    lwz r5, 0xc(r24)
    addi r3, r1, 0x38
    addi r4, r30, 0x64
    addi r6, r15, 0x44
    lwz r0, 0x1b0(r5)
    neg r5, r0
    bl fn_800E3E58
    lwz r5, 0xc(r24)
    mr r3, r20
    mr r4, r22
    addi r6, r15, 0x68
    lwz r0, 0x1b0(r5)
    neg r5, r0
    bl fn_800E3E58
    lwz r5, 0xc(r24)
    mr r3, r19
    mr r4, r21
    addi r6, r15, 0x74
    lwz r0, 0x1b0(r5)
    neg r5, r0
    bl fn_800E3E58
    lha r4, 0xca(r15)
    lis r3, 0x4330
    lha r0, 0xc8(r15)
    xoris r4, r4, 0x8000
    stw r3, 0xd8(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_8027AB28(r2)
    stw r4, 0xdc(r1)
    lfs f3, 0xec(r15)
    lfd f0, 0xd8(r1)
    stw r0, 0xd4(r1)
    fsubs f1, f0, f2
    stw r3, 0xd0(r1)
    lfd f0, 0xd0(r1)
    fsubs f0, f0, f2
    fdivs f30, f1, f0
    fcmpo cr0, f30, f3
    ble lbl_8012F94C
    fmr f30, f3
lbl_8012F94C:
    lfs f0, lbl_8027ABC4(r2)
    addi r3, r1, 0x8
    addi r4, r1, 0x38
    fsubs f31, f0, f30
    fmuls f1, f31, f31
    bl fn_8007A7F4
    lfs f0, lbl_8027ABD0(r2)
    mr r3, r18
    mr r4, r20
    fmuls f0, f0, f31
    fmuls f1, f0, f30
    bl fn_8007A7F4
    fmuls f1, f30, f30
    mr r3, r17
    mr r4, r19
    bl fn_8007A7F4
    addi r3, r1, 0x8
    mr r5, r18
    mr r4, r3
    bl fn_8007A81C
    mr r5, r17
    addi r3, r29, 0x80
    addi r4, r1, 0x8
    bl fn_8007A81C
lbl_8012F9AC:
    lha r3, 0xca(r29)
    lha r0, 0xc8(r29)
    cmpw r3, r0
    blt lbl_8012F9D4
    lhz r0, 0x3e(r30)
    addi r25, r25, 0x1
    cmpw r25, r0
    blt lbl_8012F9D4
    li r0, 0x2
    stb r0, 0x34(r30)
lbl_8012F9D4:
    lfs f1, 0xcc(r29)
    lfs f0, 0xf4(r30)
    fadds f0, f1, f0
    stfs f0, 0xcc(r29)
    lfs f1, 0xcc(r29)
    lfs f2, 0xec(r30)
    lfs f3, 0xf0(r30)
    bl fn_800E413C
    stfs f1, 0xcc(r29)
    mr r3, r30
    mr r4, r29
    bl fn_8012D9FC
    lwz r16, 0x8(r16)
    addi r28, r28, 0x1
lbl_8012FA0C:
    lwz r15, 0x0(r16)
    cmplwi r15, 0x1
    bne lbl_8012F560
lbl_8012FA18:
    cmpwi r28, 0x0
    bne lbl_8012FA3C
    mr r3, r30
    bl fn_800EEC18
    mr r3, r30
    addi r4, r30, 0xc
    addi r5, r24, 0x2c
    bl fn_800EED0C
    b lbl_8012FA48
lbl_8012FA3C:
    lwz r3, 0xe0(r1)
    addi r3, r3, 0x1
    stw r3, 0xe0(r1)
lbl_8012FA48:
    lwz r3, 0xe4(r1)
    lwz r3, 0x8(r3)
    stw r3, 0xe4(r1)
lbl_8012FA54:
    lwz r3, 0xe4(r1)
    lwz r15, 0x0(r3)
    cmplwi r15, 0x1
    bne lbl_8012DDD8
    lwz r3, 0xe0(r1)
    psq_l f31, 0x158(r1), 0, 0
    lfd f31, 0x150(r1)
    psq_l f30, 0x148(r1), 0, 0
    lfd f30, 0x140(r1)
    lmw r14, 0xf8(r1)
    lwz r0, 0x164(r1)
    mtlr r0
    addi r1, r1, 0x160
    blr
}

asm void fn_8012FA8C() {
    nofralloc
    stwu r1, -0x1e0(r1)
    mflr r0
    stw r0, 0x1e4(r1)
    stfd f31, 0x1d0(r1)
    psq_st f31, 0x1d8(r1), 0, 0
    stfd f30, 0x1c0(r1)
    psq_st f30, 0x1c8(r1), 0, 0
    stfd f29, 0x1b0(r1)
    psq_st f29, 0x1b8(r1), 0, 0
    stfd f28, 0x1a0(r1)
    psq_st f28, 0x1a8(r1), 0, 0
    stfd f27, 0x190(r1)
    psq_st f27, 0x198(r1), 0, 0
    stfd f26, 0x180(r1)
    psq_st f26, 0x188(r1), 0, 0
    stfd f25, 0x170(r1)
    psq_st f25, 0x178(r1), 0, 0
    stfd f24, 0x160(r1)
    psq_st f24, 0x168(r1), 0, 0
    stfd f23, 0x150(r1)
    psq_st f23, 0x158(r1), 0, 0
    stfd f22, 0x140(r1)
    psq_st f22, 0x148(r1), 0, 0
    stfd f21, 0x130(r1)
    psq_st f21, 0x138(r1), 0, 0
    stfd f20, 0x120(r1)
    psq_st f20, 0x128(r1), 0, 0
    stfd f19, 0x110(r1)
    psq_st f19, 0x118(r1), 0, 0
    stmw r17, 0xd4(r1)
    lwz r30, 0x28(r3)
    mr r27, r3
    addi r31, r1, 0x20
    b lbl_80130B98
lbl_8012FB14:
    lwz r0, 0x30(r20)
    mr r29, r20
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_80130B94
    lhz r0, 0x36(r20)
    cmplwi r0, 0x0
    beq lbl_80130B94
    lbz r0, 0x34(r20)
    li r28, 0x0
    cmplwi r0, 0x9
    bgt lbl_80130B88
    lis r3, jumptable_80213BFC@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80213BFC@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r18, 0x4c(r27)
    addi r24, r27, 0x38
    lfd f21, lbl_8027AB28(r2)
    addi r19, r20, 0x18
    lfd f20, lbl_8027AB78(r2)
    lis r17, 0x4330
    lfd f19, lbl_8027AB60(r2)
    b lbl_8012FC20
lbl_8012FB78:
    lwz r7, 0x10(r20)
    addi r6, r20, 0x18
    lwz r5, 0x14(r20)
    mr r3, r29
    mr r4, r20
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x40(r27)
    stw r20, 0x4(r5)
    stw r20, 0x0(r20)
    stw r24, 0x4(r20)
    lwz r0, 0x40(r27)
    stw r0, 0x8(r20)
    stw r20, 0x40(r27)
    lwz r5, 0x20(r29)
    stw r6, 0x4(r5)
    stw r20, 0x18(r20)
    stw r19, 0x1c(r20)
    lwz r0, 0x20(r29)
    stw r0, 0x20(r20)
    stw r6, 0x20(r29)
    lhz r5, 0x3e(r29)
    addi r0, r5, 0x1
    sth r0, 0x3e(r29)
    bl fn_8012DC28
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r17, 0x90(r1)
    addi r28, r28, 0x1
    stw r0, 0x94(r1)
    lfd f0, 0x90(r1)
    fsub f0, f0, f21
    fmul f0, f20, f0
    fdiv f0, f0, f19
    fadd f0, f20, f0
    frsp f0, f0
    stfs f0, 0xec(r20)
    lhz r0, 0x38(r29)
    mulli r0, r0, 0x12
    cmpw r28, r0
    bge lbl_80130B88
    lwz r18, 0x8(r18)
lbl_8012FC20:
    lwz r20, 0x0(r18)
    cmplwi r20, 0x1
    bne lbl_8012FB78
    b lbl_80130B88
    lwz r18, 0x4c(r27)
    addi r24, r27, 0x38
    lfd f22, lbl_8027AB28(r2)
    addi r19, r20, 0x18
    lfd f21, lbl_8027ABE0(r2)
    lis r17, 0x4330
    lfd f20, lbl_8027AB60(r2)
    lfd f19, lbl_8027ABD8(r2)
    b lbl_8012FCF8
lbl_8012FC54:
    lwz r7, 0x10(r20)
    addi r6, r20, 0x18
    lwz r5, 0x14(r20)
    mr r3, r29
    mr r4, r20
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x40(r27)
    stw r20, 0x4(r5)
    stw r20, 0x0(r20)
    stw r24, 0x4(r20)
    lwz r0, 0x40(r27)
    stw r0, 0x8(r20)
    stw r20, 0x40(r27)
    lwz r5, 0x20(r29)
    stw r6, 0x4(r5)
    stw r20, 0x18(r20)
    stw r19, 0x1c(r20)
    lwz r0, 0x20(r29)
    stw r0, 0x20(r20)
    stw r6, 0x20(r29)
    lhz r5, 0x3e(r29)
    addi r0, r5, 0x1
    sth r0, 0x3e(r29)
    bl fn_8012DC28
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r17, 0x90(r1)
    addi r28, r28, 0x1
    stw r0, 0x94(r1)
    lfd f0, 0x90(r1)
    fsub f0, f0, f22
    fmul f0, f21, f0
    fdiv f0, f0, f20
    fadd f0, f19, f0
    frsp f0, f0
    stfs f0, 0xec(r20)
    lhz r0, 0x38(r29)
    cmpw r28, r0
    bge lbl_80130B88
    lwz r18, 0x8(r18)
lbl_8012FCF8:
    lwz r20, 0x0(r18)
    cmplwi r20, 0x1
    bne lbl_8012FC54
    b lbl_80130B88
    lfs f20, lbl_8027AB30(r2)
    addi r26, r27, 0x38
    lwz r18, 0x4c(r27)
    addi r25, r20, 0x18
    fmr f21, f20
    lfd f22, lbl_8027AB38(r2)
    lfd f23, lbl_8027AB28(r2)
    li r17, 0x0
    lfd f24, lbl_8027ABF0(r2)
    lis r24, 0x4330
    lfd f25, lbl_8027AB60(r2)
    lfd f26, lbl_8027ABE8(r2)
    lfd f31, lbl_8027AC00(r2)
    lfd f30, lbl_8027ABF8(r2)
    lfd f29, lbl_8027AC08(r2)
    lfd f28, lbl_8027AB78(r2)
    lfd f27, lbl_8027ABC8(r2)
    b lbl_8012FF64
lbl_8012FD50:
    lwz r7, 0x10(r20)
    addi r6, r20, 0x18
    lwz r5, 0x14(r20)
    mr r3, r29
    mr r4, r20
    addi r17, r17, 0x1
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x40(r27)
    stw r20, 0x4(r5)
    stw r20, 0x0(r20)
    stw r26, 0x4(r20)
    lwz r0, 0x40(r27)
    stw r0, 0x8(r20)
    stw r20, 0x40(r27)
    lwz r5, 0x20(r29)
    stw r6, 0x4(r5)
    stw r20, 0x18(r20)
    stw r25, 0x1c(r20)
    lwz r0, 0x20(r29)
    stw r0, 0x20(r20)
    stw r6, 0x20(r29)
    lhz r5, 0x3e(r29)
    addi r0, r5, 0x1
    sth r0, 0x3e(r29)
    bl fn_8012DC28
    stfs f21, 0xd0(r20)
    lbz r0, 0xe7(r29)
    stw r24, 0x90(r1)
    stw r0, 0x94(r1)
    lfd f0, 0x90(r1)
    fsubs f0, f0, f22
    stfs f0, 0xd4(r20)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r24, 0x98(r1)
    stw r0, 0x9c(r1)
    lfd f0, 0x98(r1)
    fsub f0, f0, f23
    fmul f0, f24, f0
    fdiv f0, f0, f25
    fadd f0, f26, f0
    frsp f0, f0
    stfs f0, 0xec(r20)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    xoris r0, r17, 0x8000
    stw r3, 0xa4(r1)
    stw r24, 0xa0(r1)
    lfd f0, 0xa0(r1)
    stw r0, 0xac(r1)
    fsub f0, f0, f23
    stw r24, 0xa8(r1)
    fmul f2, f31, f0
    lfd f0, 0xa8(r1)
    fsub f1, f0, f23
    fdiv f0, f2, f25
    fadd f0, f30, f0
    frsp f0, f0
    stfs f0, 0x8(r1)
    bl sin
    xoris r0, r17, 0x8000
    stw r24, 0xb0(r1)
    fmul f19, f20, f1
    stw r0, 0xb4(r1)
    lfd f0, 0xb0(r1)
    fsub f1, f0, f23
    bl cos
    fmsub f0, f20, f1, f19
    xoris r0, r17, 0x8000
    stw r0, 0xbc(r1)
    stw r24, 0xb8(r1)
    fmul f2, f29, f0
    lfd f0, 0xb8(r1)
    fsub f1, f0, f23
    frsp f0, f2
    stfs f0, 0xc(r1)
    bl cos
    xoris r0, r17, 0x8000
    stw r24, 0xc0(r1)
    fmul f19, f20, f1
    stw r0, 0xc4(r1)
    lfd f0, 0xc0(r1)
    fsub f1, f0, f23
    bl sin
    fmadd f0, f20, f1, f19
    fadd f20, f20, f28
    frsp f0, f0
    frsp f20, f20
    stfs f0, 0x10(r1)
    fcmpo cr0, f20, f27
    cror eq, gt, eq
    bne lbl_8012FEC8
    lfs f20, lbl_8027AB30(r2)
lbl_8012FEC8:
    lfs f3, 0xc4(r29)
    addi r3, r20, 0x2c
    lfs f2, 0x8(r1)
    addi r4, r29, 0x64
    lfs f1, 0xc(r1)
    addi r6, r1, 0x14
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    lwz r5, 0xc(r27)
    lwz r0, 0x1b0(r5)
    neg r5, r0
    bl fn_800E3E58
    lfs f3, 0xc8(r29)
    mr r6, r31
    lfs f2, 0x8(r1)
    addi r3, r20, 0x38
    lfs f1, 0xc(r1)
    addi r4, r29, 0x64
    lfs f0, 0x10(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x0(r31)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    lwz r5, 0xc(r27)
    lwz r0, 0x1b0(r5)
    neg r5, r0
    bl fn_800E3E58
    lhz r0, 0x38(r29)
    addi r28, r28, 0x1
    cmpw r28, r0
    bge lbl_80130B88
    lwz r18, 0x8(r18)
lbl_8012FF64:
    lwz r20, 0x0(r18)
    cmplwi r20, 0x1
    bne lbl_8012FD50
    b lbl_80130B88
    bl HSD_Rand
    lis r26, 0x4330
    xoris r0, r3, 0x8000
    stw r0, 0xc4(r1)
    addi r25, r27, 0x38
    lhz r0, 0x38(r20)
    addi r24, r20, 0x18
    stw r26, 0xc0(r1)
    lfd f31, lbl_8027AB28(r2)
    lfd f0, 0xc0(r1)
    stw r0, 0xbc(r1)
    fsubs f2, f0, f31
    lfs f1, lbl_8027AC10(r2)
    stw r26, 0xb8(r1)
    lfd f30, lbl_8027AB38(r2)
    lfd f0, 0xb8(r1)
    fmuls f3, f1, f2
    lfs f2, lbl_8027AC14(r2)
    fsubs f0, f0, f30
    lfs f1, lbl_8027AC18(r2)
    fdivs f20, f3, f2
    lwz r18, 0x4c(r27)
    lfs f29, lbl_8027AB30(r2)
    lfd f28, lbl_8027AB60(r2)
    lfd f27, lbl_8027AC20(r2)
    fdivs f21, f1, f0
    b lbl_801301A4
lbl_8012FFE0:
    lwz r7, 0x10(r19)
    addi r6, r19, 0x18
    lwz r5, 0x14(r19)
    mr r3, r29
    mr r4, r19
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x40(r27)
    stw r19, 0x4(r5)
    stw r19, 0x0(r19)
    stw r25, 0x4(r19)
    lwz r0, 0x40(r27)
    stw r0, 0x8(r19)
    stw r19, 0x40(r27)
    lwz r5, 0x20(r29)
    stw r6, 0x4(r5)
    stw r19, 0x18(r19)
    stw r24, 0x1c(r19)
    lwz r0, 0x20(r29)
    stw r0, 0x20(r19)
    stw r6, 0x20(r29)
    lhz r5, 0x3e(r29)
    addi r0, r5, 0x1
    sth r0, 0x3e(r29)
    bl fn_8012DC28
    stfs f29, 0xd0(r19)
    fmr f1, f20
    lbz r0, 0xe7(r29)
    stw r26, 0xc0(r1)
    stw r0, 0xc4(r1)
    lfd f0, 0xc0(r1)
    fsubs f0, f0, f30
    stfs f0, 0xd4(r19)
    bl sin
    fmr f22, f1
    fmr f1, f20
    bl cos
    fsub f0, f1, f22
    frsp f0, f0
    stfs f0, 0x8(r1)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r26, 0xb8(r1)
    fmr f1, f20
    stw r0, 0xbc(r1)
    lfd f0, 0xb8(r1)
    fsub f0, f0, f31
    fdiv f0, f0, f28
    fadd f0, f27, f0
    frsp f0, f0
    stfs f0, 0xc(r1)
    bl cos
    fmr f22, f1
    fmr f1, f20
    bl sin
    fadd f0, f1, f22
    lfs f24, 0x8(r1)
    fadds f20, f20, f21
    lfs f23, 0xc(r1)
    mr r23, r29
    mr r21, r29
    frsp f0, f0
    addi r22, r1, 0x50
    addi r20, r1, 0x14
    li r17, 0x0
    frsp f22, f0
    stfs f0, 0x10(r1)
lbl_801300EC:
    lwz r4, 0x50(r23)
    li r3, 0x0
    lfs f0, 0xc(r4)
    stfs f0, 0x0(r22)
    lfs f0, 0x1c(r4)
    stfs f0, 0x4(r22)
    lfs f0, 0x2c(r4)
    stfs f0, 0x8(r22)
    bl fn_80062090
    stfs f1, 0x4(r22)
    mr r3, r22
    addi r5, r21, 0x88
    lwz r4, 0xc(r27)
    lwz r0, 0x1b0(r4)
    neg r4, r0
    bl fn_800E3ED4
    lfs f0, 0xc4(r23)
    li r3, 0x0
    fmuls f2, f24, f0
    fmuls f1, f23, f0
    fmuls f0, f22, f0
    stfs f2, 0x0(r20)
    stfs f1, 0x4(r20)
    stfs f0, 0x8(r20)
    bl fn_80062090
    stfs f1, 0x4(r20)
    mr r4, r22
    mr r6, r20
    addi r3, r19, 0x2c
    lwz r5, 0xc(r27)
    lwz r0, 0x1b0(r5)
    neg r5, r0
    bl fn_800E3E58
    addi r17, r17, 0x1
    addi r22, r22, 0xc
    cmpwi r17, 0x2
    addi r21, r21, 0xc
    addi r20, r20, 0xc
    addi r19, r19, 0xc
    addi r23, r23, 0x4
    blt lbl_801300EC
    lhz r0, 0x38(r29)
    addi r28, r28, 0x1
    cmpw r28, r0
    bge lbl_80130B88
    lwz r18, 0x8(r18)
lbl_801301A4:
    lwz r19, 0x0(r18)
    cmplwi r19, 0x1
    bne lbl_8012FFE0
    b lbl_80130B88
    lwz r21, 0x4c(r27)
    addi r26, r27, 0x38
    lfd f29, lbl_8027AB28(r2)
    addi r25, r20, 0x18
    lfd f28, lbl_8027AB78(r2)
    lis r24, 0x4330
    lfd f27, lbl_8027AB60(r2)
    b lbl_80130444
lbl_801301D4:
    lwz r7, 0x10(r19)
    addi r6, r19, 0x18
    lwz r5, 0x14(r19)
    mr r3, r29
    mr r4, r19
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x40(r27)
    stw r19, 0x4(r5)
    stw r19, 0x0(r19)
    stw r26, 0x4(r19)
    lwz r0, 0x40(r27)
    stw r0, 0x8(r19)
    stw r19, 0x40(r27)
    lwz r5, 0x20(r29)
    stw r6, 0x4(r5)
    stw r19, 0x18(r19)
    stw r25, 0x1c(r19)
    lwz r0, 0x20(r29)
    stw r0, 0x20(r19)
    stw r6, 0x20(r29)
    lhz r5, 0x3e(r29)
    addi r0, r5, 0x1
    sth r0, 0x3e(r29)
    bl fn_8012DC28
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r24, 0xc0(r1)
    stw r0, 0xc4(r1)
    lfd f0, 0xc0(r1)
    fsub f0, f0, f29
    fmul f0, f28, f0
    fdiv f0, f0, f27
    fadd f0, f28, f0
    frsp f0, f0
    stfs f0, 0xec(r19)
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    beq lbl_801302BC
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xbc(r1)
    lfd f3, lbl_8027AB28(r2)
    stw r0, 0xb8(r1)
    lfd f2, lbl_8027AC30(r2)
    lfd f0, 0xb8(r1)
    lfd f1, lbl_8027AB60(r2)
    fsub f3, f0, f3
    lfd f0, lbl_8027AC28(r2)
    fmul f2, f2, f3
    fdiv f1, f2, f1
    fadd f0, f0, f1
    frsp f0, f0
    fneg f0, f0
    b lbl_801302F8
lbl_801302BC:
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xb4(r1)
    lfd f3, lbl_8027AB28(r2)
    stw r0, 0xb0(r1)
    lfd f2, lbl_8027AC30(r2)
    lfd f0, 0xb0(r1)
    lfd f1, lbl_8027AB60(r2)
    fsub f3, f0, f3
    lfd f0, lbl_8027AC28(r2)
    fmul f2, f2, f3
    fdiv f1, f2, f1
    fadd f0, f0, f1
    frsp f0, f0
lbl_801302F8:
    stfs f0, 0xe0(r19)
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    beq lbl_80130354
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xac(r1)
    lfd f3, lbl_8027AB28(r2)
    stw r0, 0xa8(r1)
    lfd f2, lbl_8027AC30(r2)
    lfd f0, 0xa8(r1)
    lfd f1, lbl_8027AB60(r2)
    fsub f3, f0, f3
    lfd f0, lbl_8027AC28(r2)
    fmul f2, f2, f3
    fdiv f1, f2, f1
    fadd f0, f0, f1
    frsp f0, f0
    fneg f0, f0
    b lbl_80130390
lbl_80130354:
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xa4(r1)
    lfd f3, lbl_8027AB28(r2)
    stw r0, 0xa0(r1)
    lfd f2, lbl_8027AC30(r2)
    lfd f0, 0xa0(r1)
    lfd f1, lbl_8027AB60(r2)
    fsub f3, f0, f3
    lfd f0, lbl_8027AC28(r2)
    fmul f2, f2, f3
    fdiv f1, f2, f1
    fadd f0, f0, f1
    frsp f0, f0
lbl_80130390:
    stfs f0, 0xe4(r19)
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    beq lbl_801303EC
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x9c(r1)
    lfd f3, lbl_8027AB28(r2)
    stw r0, 0x98(r1)
    lfd f2, lbl_8027AC30(r2)
    lfd f0, 0x98(r1)
    lfd f1, lbl_8027AB60(r2)
    fsub f3, f0, f3
    lfd f0, lbl_8027AC28(r2)
    fmul f2, f2, f3
    fdiv f1, f2, f1
    fadd f0, f0, f1
    frsp f0, f0
    fneg f0, f0
    b lbl_80130428
lbl_801303EC:
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x94(r1)
    lfd f3, lbl_8027AB28(r2)
    stw r0, 0x90(r1)
    lfd f2, lbl_8027AC30(r2)
    lfd f0, 0x90(r1)
    lfd f1, lbl_8027AB60(r2)
    fsub f3, f0, f3
    lfd f0, lbl_8027AC28(r2)
    fmul f2, f2, f3
    fdiv f1, f2, f1
    fadd f0, f0, f1
    frsp f0, f0
lbl_80130428:
    stfs f0, 0xe8(r19)
    addi r28, r28, 0x1
    lhz r0, 0x38(r29)
    mulli r0, r0, 0x12
    cmpw r28, r0
    bge lbl_80130B88
    lwz r21, 0x8(r21)
lbl_80130444:
    lwz r19, 0x0(r21)
    cmplwi r19, 0x1
    bne lbl_801301D4
    b lbl_80130B88
    lwz r4, 0xfc(r20)
    addi r25, r20, 0x18
    lwz r3, 0x104(r20)
    addi r24, r27, 0x38
    addi r4, r4, 0x2
    lwz r5, lbl_8027703C(r13)
    addi r0, r3, 0x2
    lfd f27, lbl_8027AC00(r2)
    rlwinm r3, r4, 0, 16, 29
    lfs f0, lbl_8027AC38(r2)
    rlwinm r0, r0, 0, 16, 29
    lfsx f2, r5, r3
    lfsx f1, r5, r0
    lis r26, 0x4330
    lfd f28, lbl_8027AB28(r2)
    fmuls f1, f2, f1
    lfd f29, lbl_8027AB70(r2)
    lfd f30, lbl_8027AB38(r2)
    lfd f31, lbl_8027AB68(r2)
    fmul f1, f27, f1
    lfd f22, lbl_8027AC48(r2)
    lfd f21, lbl_8027AB60(r2)
    lfd f20, lbl_8027AC40(r2)
    frsp f1, f1
    stfs f1, 0x10c(r20)
    lwz r3, 0x104(r20)
    lwz r4, lbl_8027703C(r13)
    addi r0, r3, 0x2
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r4, r0
    fneg f1, f1
    fmul f1, f27, f1
    frsp f1, f1
    stfs f1, 0x110(r20)
    lwz r4, 0xfc(r20)
    lwz r3, 0x104(r20)
    addi r4, r4, 0x2
    lwz r5, lbl_8027703C(r13)
    addi r0, r3, 0x2
    srawi r3, r4, 2
    addi r3, r3, 0x1000
    rlwinm r0, r0, 0, 16, 29
    rlwinm r3, r3, 2, 16, 29
    lfsx f1, r5, r0
    lfsx f2, r5, r3
    fmuls f1, f2, f1
    fmul f1, f27, f1
    frsp f1, f1
    stfs f1, 0x114(r20)
    lfs f1, 0xc4(r20)
    lfs f2, 0x68(r20)
    fdivs f0, f1, f0
    fadds f0, f2, f0
    stfs f0, 0x68(r20)
    lwz r20, 0x4c(r27)
    b lbl_80130734
lbl_8013053C:
    lwz r7, 0x10(r19)
    addi r6, r19, 0x18
    lwz r5, 0x14(r19)
    mr r3, r29
    mr r4, r19
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x40(r27)
    stw r19, 0x4(r5)
    stw r19, 0x0(r19)
    stw r24, 0x4(r19)
    lwz r0, 0x40(r27)
    stw r0, 0x8(r19)
    stw r19, 0x40(r27)
    lwz r5, 0x20(r29)
    stw r6, 0x4(r5)
    stw r19, 0x18(r19)
    stw r25, 0x1c(r19)
    lwz r0, 0x20(r29)
    stw r0, 0x20(r19)
    stw r6, 0x20(r29)
    lhz r5, 0x3e(r29)
    addi r0, r5, 0x1
    sth r0, 0x3e(r29)
    bl fn_8012DC28
    addi r3, r28, 0x1
    lhz r0, 0x38(r29)
    xoris r3, r3, 0x8000
    stw r26, 0xb8(r1)
    lha r4, 0xc8(r19)
    stw r3, 0xbc(r1)
    xoris r3, r4, 0x8000
    lfd f0, 0xb8(r1)
    stw r0, 0xb4(r1)
    fsubs f1, f0, f28
    stw r26, 0xb0(r1)
    lfd f0, 0xb0(r1)
    stw r3, 0xc4(r1)
    fsubs f0, f0, f30
    stw r26, 0xc0(r1)
    fdivs f1, f1, f0
    lfd f2, 0xc0(r1)
    stw r3, 0xac(r1)
    stw r26, 0xa8(r1)
    lfd f0, 0xa8(r1)
    fmadd f1, f29, f1, f31
    fsubs f2, f2, f28
    fsubs f0, f0, f28
    frsp f1, f1
    fnmsubs f0, f2, f1, f0
    fctiwz f0, f0
    stfd f0, 0xa0(r1)
    lwz r0, 0xa4(r1)
    sth r0, 0xc8(r19)
    lwz r4, 0xfc(r29)
    lwz r3, 0x104(r29)
    addi r4, r4, 0x2
    lwz r5, lbl_8027703C(r13)
    addi r0, r3, 0x2
    rlwinm r3, r4, 0, 16, 29
    rlwinm r0, r0, 0, 16, 29
    lfsx f1, r5, r3
    lfsx f0, r5, r0
    fmuls f0, f1, f0
    fmul f0, f27, f0
    frsp f0, f0
    stfs f0, 0xe0(r19)
    lwz r3, 0x104(r29)
    lwz r4, lbl_8027703C(r13)
    addi r0, r3, 0x2
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfsx f0, r4, r0
    fneg f0, f0
    fmul f0, f27, f0
    frsp f0, f0
    stfs f0, 0xe4(r19)
    lwz r4, 0xfc(r29)
    lwz r3, 0x104(r29)
    addi r4, r4, 0x2
    lwz r5, lbl_8027703C(r13)
    addi r0, r3, 0x2
    srawi r3, r4, 2
    addi r3, r3, 0x1000
    rlwinm r0, r0, 0, 16, 29
    rlwinm r3, r3, 2, 16, 29
    lfsx f0, r5, r0
    lfsx f1, r5, r3
    fmuls f0, f1, f0
    fmul f0, f27, f0
    frsp f0, f0
    stfs f0, 0xe8(r19)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r26, 0x98(r1)
    addi r3, r19, 0x80
    addi r4, r29, 0x64
    stw r0, 0x9c(r1)
    addi r6, r1, 0x50
    lfd f0, 0x98(r1)
    fsub f0, f0, f28
    fmul f0, f22, f0
    fdiv f0, f0, f21
    fadd f0, f20, f0
    frsp f0, f0
    stfs f0, 0xec(r19)
    lfs f1, 0xc4(r29)
    lfs f0, 0x8c(r19)
    fmuls f0, f0, f1
    stfs f0, 0x50(r1)
    lfs f0, 0x90(r19)
    fmuls f0, f0, f1
    stfs f0, 0x54(r1)
    lfs f0, 0x94(r19)
    fmuls f0, f0, f1
    stfs f0, 0x58(r1)
    lwz r5, 0xc(r27)
    lwz r0, 0x1b0(r5)
    neg r5, r0
    bl fn_800E3E58
    lhz r0, 0x38(r29)
    addi r28, r28, 0x1
    cmpw r28, r0
    bge lbl_80130B88
    lwz r20, 0x8(r20)
lbl_80130734:
    lwz r19, 0x0(r20)
    cmplwi r19, 0x1
    bne lbl_8013053C
    b lbl_80130B88
    lwz r19, 0x20(r20)
    b lbl_801307B4
lbl_8013074C:
    lhz r18, 0x3a(r29)
    bl HSD_Rand
    lhz r4, 0x3c(r29)
    clrlwi r5, r3, 16
    li r0, 0x0
    subf r3, r18, r4
    mullw r3, r3, r5
    srawi r3, r3, 16
    addze r3, r3
    add r3, r18, r3
    sth r3, 0xc8(r17)
    sth r0, 0xca(r17)
    stb r0, 0x28(r17)
    lfs f1, 0x80(r17)
    lfs f0, 0x64(r29)
    fsubs f0, f1, f0
    stfs f0, 0x44(r17)
    lfs f1, 0x84(r17)
    lfs f0, 0x68(r20)
    fsubs f0, f1, f0
    stfs f0, 0x48(r17)
    lfs f1, 0x88(r17)
    lfs f0, 0x6c(r20)
    fsubs f0, f1, f0
    stfs f0, 0x4c(r17)
    lwz r19, 0x8(r19)
lbl_801307B4:
    lwz r17, 0x0(r19)
    cmplwi r17, 0x1
    bne lbl_8013074C
    b lbl_80130B88
    lwz r20, 0x20(r20)
    lis r17, 0x4330
    lfd f21, lbl_8027ABC8(r2)
    lfd f20, lbl_8027AB28(r2)
    b lbl_80130838
lbl_801307D8:
    lhz r18, 0x3a(r29)
    bl HSD_Rand
    lhz r4, 0x3c(r29)
    clrlwi r5, r3, 16
    li r0, 0x0
    stw r17, 0xc0(r1)
    subf r3, r18, r4
    mullw r3, r3, r5
    srawi r3, r3, 16
    addze r3, r3
    add r3, r18, r3
    sth r3, 0xc8(r19)
    sth r0, 0xca(r19)
    lha r0, 0xc8(r19)
    lfs f1, 0xd0(r19)
    xoris r0, r0, 0x8000
    stw r0, 0xc4(r1)
    lfd f0, 0xc0(r1)
    fsub f0, f0, f20
    fdiv f0, f21, f0
    frsp f0, f0
    fmuls f0, f1, f0
    stfs f0, 0xd4(r19)
    lwz r20, 0x8(r20)
lbl_80130838:
    lwz r19, 0x0(r20)
    cmplwi r19, 0x1
    bne lbl_801307D8
    b lbl_80130B88
    lhz r3, 0x3e(r20)
    lis r0, 0x4330
    stw r0, 0xc0(r1)
    lfd f3, lbl_8027AB38(r2)
    stw r3, 0xc4(r1)
    lfs f1, 0x40(r20)
    lfd f2, 0xc0(r1)
    lfd f0, lbl_8027AC50(r2)
    fsubs f2, f2, f3
    lwz r22, 0x20(r20)
    fmuls f1, f2, f1
    fdiv f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0xb8(r1)
    lwz r18, 0xbc(r1)
    b lbl_80130B7C
lbl_80130888:
    lhz r21, 0x3a(r29)
    bl HSD_Rand
    lhz r4, 0x3c(r29)
    clrlwi r5, r3, 16
    li r0, 0x0
    cmpw r18, r28
    subf r3, r21, r4
    mullw r3, r3, r5
    srawi r3, r3, 16
    addze r3, r3
    add r3, r21, r3
    sth r3, 0xc8(r19)
    sth r0, 0xca(r19)
    lfs f1, 0x80(r19)
    lfs f0, 0x64(r29)
    fsubs f0, f1, f0
    stfs f0, 0x44(r19)
    lfs f1, 0x84(r19)
    lfs f0, 0x68(r20)
    fsubs f0, f1, f0
    stfs f0, 0x48(r19)
    lfs f1, 0x88(r19)
    lfs f0, 0x6c(r20)
    fsubs f0, f1, f0
    stfs f0, 0x4c(r19)
    ble lbl_801309C8
    clrlwi. r0, r28, 31
    beq lbl_80130960
    li r0, 0x1
    lfs f0, lbl_8027AB30(r2)
    stb r0, 0x28(r19)
    lfs f2, 0xc8(r29)
    lfs f1, 0x98(r19)
    fmuls f1, f1, f2
    stfs f1, 0x50(r19)
    lfs f1, 0x9c(r19)
    fmuls f1, f1, f2
    stfs f1, 0x54(r19)
    lfs f1, 0xa0(r19)
    fmuls f1, f1, f2
    stfs f1, 0x58(r19)
    lfs f2, 0xcc(r29)
    lfs f1, 0xa4(r19)
    fmuls f1, f1, f2
    stfs f1, 0x5c(r19)
    lfs f1, 0xa8(r19)
    fmuls f1, f1, f2
    stfs f1, 0x60(r19)
    lfs f1, 0xac(r19)
    fmuls f1, f1, f2
    stfs f1, 0x64(r19)
    stfs f0, 0x60(r19)
    stfs f0, 0x54(r19)
    b lbl_80130B74
lbl_80130960:
    li r0, 0x2
    lfs f0, lbl_8027AB30(r2)
    stb r0, 0x28(r19)
    lfs f2, 0xd0(r29)
    lfs f1, 0xb0(r19)
    fmuls f1, f1, f2
    stfs f1, 0x68(r19)
    lfs f1, 0xb4(r19)
    fmuls f1, f1, f2
    stfs f1, 0x6c(r19)
    lfs f1, 0xb8(r19)
    fmuls f1, f1, f2
    stfs f1, 0x70(r19)
    lfs f2, 0xd4(r29)
    lfs f1, 0xbc(r19)
    fmuls f1, f1, f2
    stfs f1, 0x74(r19)
    lfs f1, 0xc0(r19)
    fmuls f1, f1, f2
    stfs f1, 0x78(r19)
    lfs f1, 0xc4(r19)
    fmuls f1, f1, f2
    stfs f1, 0x7c(r19)
    stfs f0, 0x78(r19)
    stfs f0, 0x6c(r19)
    b lbl_80130B74
lbl_801309C8:
    clrlwi. r0, r28, 31
    beq lbl_80130AA4
    li r0, 0x3
    lfs f0, lbl_8027AB30(r2)
    stb r0, 0x28(r19)
    lfs f2, 0xc8(r29)
    lfs f1, 0x98(r19)
    fmuls f1, f1, f2
    stfs f1, 0x50(r19)
    lfs f1, 0x9c(r19)
    fmuls f1, f1, f2
    stfs f1, 0x54(r19)
    lfs f1, 0xa0(r19)
    fmuls f1, f1, f2
    stfs f1, 0x58(r19)
    lfs f2, 0xcc(r29)
    lfs f1, 0xa4(r19)
    fmuls f1, f1, f2
    stfs f1, 0x5c(r19)
    lfs f1, 0xa8(r19)
    fmuls f1, f1, f2
    stfs f1, 0x60(r19)
    lfs f1, 0xac(r19)
    fmuls f1, f1, f2
    stfs f1, 0x64(r19)
    lfs f1, 0x54(r19)
    fcmpo cr0, f1, f0
    bge lbl_80130A44
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x54(r19)
lbl_80130A44:
    lfs f1, 0x60(r19)
    lfs f0, lbl_8027AB30(r2)
    fcmpo cr0, f1, f0
    bge lbl_80130A60
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x60(r19)
lbl_80130A60:
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc4(r1)
    lfd f3, lbl_8027AB28(r2)
    stw r0, 0xc0(r1)
    lfd f2, lbl_8027AC60(r2)
    lfd f0, 0xc0(r1)
    lfd f1, lbl_8027AB60(r2)
    fsub f3, f0, f3
    lfd f0, lbl_8027AC58(r2)
    fmul f2, f2, f3
    fdiv f1, f2, f1
    fadd f0, f0, f1
    frsp f0, f0
    stfs f0, 0xec(r19)
    b lbl_80130B74
lbl_80130AA4:
    li r0, 0x4
    lfs f0, lbl_8027AB30(r2)
    stb r0, 0x28(r19)
    lfs f2, 0xd0(r29)
    lfs f1, 0xb0(r19)
    fmuls f1, f1, f2
    stfs f1, 0x68(r19)
    lfs f1, 0xb4(r19)
    fmuls f1, f1, f2
    stfs f1, 0x6c(r19)
    lfs f1, 0xb8(r19)
    fmuls f1, f1, f2
    stfs f1, 0x70(r19)
    lfs f2, 0xd4(r29)
    lfs f1, 0xbc(r19)
    fmuls f1, f1, f2
    stfs f1, 0x74(r19)
    lfs f1, 0xc0(r19)
    fmuls f1, f1, f2
    stfs f1, 0x78(r19)
    lfs f1, 0xc4(r19)
    fmuls f1, f1, f2
    stfs f1, 0x7c(r19)
    lfs f1, 0x6c(r19)
    fcmpo cr0, f1, f0
    bge lbl_80130B18
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x6c(r19)
lbl_80130B18:
    lfs f1, 0x78(r19)
    lfs f0, lbl_8027AB30(r2)
    fcmpo cr0, f1, f0
    bge lbl_80130B34
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x78(r19)
lbl_80130B34:
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc4(r1)
    lfd f3, lbl_8027AB28(r2)
    stw r0, 0xc0(r1)
    lfd f2, lbl_8027AC60(r2)
    lfd f0, 0xc0(r1)
    lfd f1, lbl_8027AB60(r2)
    fsub f3, f0, f3
    lfd f0, lbl_8027AC58(r2)
    fmul f2, f2, f3
    fdiv f1, f2, f1
    fadd f0, f0, f1
    frsp f0, f0
    stfs f0, 0xec(r19)
lbl_80130B74:
    lwz r22, 0x8(r22)
    addi r28, r28, 0x1
lbl_80130B7C:
    lwz r19, 0x0(r22)
    cmplwi r19, 0x1
    bne lbl_80130888
lbl_80130B88:
    lhz r3, 0x36(r29)
    subi r0, r3, 0x1
    sth r0, 0x36(r29)
lbl_80130B94:
    lwz r30, 0x8(r30)
lbl_80130B98:
    lwz r20, 0x0(r30)
    cmplwi r20, 0x1
    bne lbl_8012FB14
    psq_l f31, 0x1d8(r1), 0, 0
    lfd f31, 0x1d0(r1)
    psq_l f30, 0x1c8(r1), 0, 0
    lfd f30, 0x1c0(r1)
    psq_l f29, 0x1b8(r1), 0, 0
    lfd f29, 0x1b0(r1)
    psq_l f28, 0x1a8(r1), 0, 0
    lfd f28, 0x1a0(r1)
    psq_l f27, 0x198(r1), 0, 0
    lfd f27, 0x190(r1)
    psq_l f26, 0x188(r1), 0, 0
    lfd f26, 0x180(r1)
    psq_l f25, 0x178(r1), 0, 0
    lfd f25, 0x170(r1)
    psq_l f24, 0x168(r1), 0, 0
    lfd f24, 0x160(r1)
    psq_l f23, 0x158(r1), 0, 0
    lfd f23, 0x150(r1)
    psq_l f22, 0x148(r1), 0, 0
    lfd f22, 0x140(r1)
    psq_l f21, 0x138(r1), 0, 0
    lfd f21, 0x130(r1)
    psq_l f20, 0x128(r1), 0, 0
    lfd f20, 0x120(r1)
    psq_l f19, 0x118(r1), 0, 0
    lfd f19, 0x110(r1)
    lmw r17, 0xd4(r1)
    lwz r0, 0x1e4(r1)
    mtlr r0
    addi r1, r1, 0x1e0
    blr
}

asm void fn_80130C20() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stmw r23, 0xc(r1)
    mr r28, r3
    mr r29, r4
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_80130C84
    lwz r3, 0xc(r28)
    bl fn_8004F234
    cmpwi r3, 0x0
    bne lbl_80130C78
    lwz r3, 0xc(r28)
    lwz r30, 0x954(r3)
    cmplwi r30, 0x0
    bne lbl_80130C8C
    lwz r30, 0x40(r3)
    b lbl_80130C8C
lbl_80130C78:
    lwz r3, 0xc(r28)
    lwz r30, 0x40(r3)
    b lbl_80130C8C
lbl_80130C84:
    lwz r3, 0xc(r28)
    lwz r30, 0x40(r3)
lbl_80130C8C:
    lwz r0, 0x0(r29)
    cmplwi r0, 0x9
    bgt lbl_80131A5C
    lis r3, jumptable_80213C24@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80213C24@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lis r3, lbl_8022342C@ha
    lwz r6, 0x28(r28)
    addi r4, r3, lbl_8022342C@l
    b lbl_80130CDC
lbl_80130CC0:
    lwz r3, 0x2c(r5)
    lwz r0, 0x64(r4)
    cmpw r3, r0
    bne lbl_80130CD8
    lwz r0, 0x0(r29)
    stb r0, 0x34(r5)
lbl_80130CD8:
    lwz r6, 0x8(r6)
lbl_80130CDC:
    lwz r5, 0x0(r6)
    cmplwi r5, 0x1
    bne lbl_80130CC0
    b lbl_80131A5C
    lwz r3, 0x34(r28)
    b lbl_80130E98
lbl_80130CF4:
    lwz r5, 0x10(r31)
    lis r3, lbl_8022342C@ha
    lwz r4, 0x14(r31)
    addi r0, r28, 0x20
    addi r3, r3, lbl_8022342C@l
    lfd f2, lbl_8027AC28(r2)
    stw r4, 0x8(r5)
    lfd f0, lbl_8027AB88(r2)
    stw r5, 0x4(r4)
    lwz r4, 0x28(r28)
    stw r31, 0x4(r4)
    stw r31, 0x0(r31)
    stw r0, 0x4(r31)
    lwz r0, 0x28(r28)
    stw r0, 0x8(r31)
    stw r31, 0x28(r28)
    lwz r0, 0x64(r3)
    stw r0, 0x2c(r31)
    lwz r0, 0x0(r29)
    stb r0, 0x34(r31)
    lwz r0, 0x4(r29)
    stw r0, 0x30(r31)
    lwz r0, 0x8(r29)
    sth r0, 0x36(r31)
    lwz r0, 0xc(r29)
    sth r0, 0x38(r31)
    lfs f1, 0x10(r29)
    fmul f1, f2, f1
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xe8(r31)
    lwz r0, 0x14(r29)
    stw r0, 0xe4(r31)
    lwz r0, 0x18(r29)
    sth r0, 0x3a(r31)
    lwz r0, 0x1c(r29)
    sth r0, 0x3c(r31)
    lfs f0, 0x20(r29)
    stfs f0, 0xec(r31)
    lfs f0, 0x24(r29)
    stfs f0, 0xf0(r31)
    lfs f0, 0x28(r29)
    stfs f0, 0xf4(r31)
    lwz r4, 0xc(r28)
    lwz r5, 0x2c(r29)
    lwz r3, 0x114(r4)
    lwz r4, 0x110(r4)
    lwz r6, 0x30(r29)
    bl fn_80114B0C
    stw r3, 0x50(r31)
    lwz r3, 0xc(r28)
    lwz r3, 0x114(r3)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_80130E08
    lfd f3, lbl_8027AC28(r2)
    lfs f0, 0x34(r29)
    lfs f1, 0x38(r29)
    fmul f0, f3, f0
    lfs f2, 0x3c(r29)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x88(r31)
    stfs f1, 0x8c(r31)
    stfs f2, 0x90(r31)
    b lbl_80130E3C
lbl_80130E08:
    lfd f3, lbl_8027AC28(r2)
    lfs f0, 0x40(r29)
    lfs f1, 0x44(r29)
    fmul f0, f3, f0
    lfs f2, 0x48(r29)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x88(r31)
    stfs f1, 0x8c(r31)
    stfs f2, 0x90(r31)
lbl_80130E3C:
    lfs f0, 0x4c(r29)
    addi r3, r31, 0x64
    addi r5, r31, 0x88
    stfs f0, 0x118(r31)
    lwz r4, 0x50(r31)
    lfs f0, 0xc(r4)
    stfs f0, 0x64(r31)
    lfs f0, 0x1c(r4)
    stfs f0, 0x68(r31)
    lfs f0, 0x2c(r4)
    stfs f0, 0x6c(r31)
    lwz r4, 0xc(r28)
    lwz r0, 0x1b0(r4)
    neg r4, r0
    bl fn_800E3ED4
    li r3, 0x0
    bl fn_80062090
    lfs f0, 0x8c(r31)
    mr r3, r31
    fadds f0, f0, f1
    stfs f0, 0x68(r31)
    bl fn_8012DCE4
    b lbl_80131A5C
lbl_80130E98:
    lwz r31, 0x0(r3)
    cmplwi r31, 0x1
    bne lbl_80130CF4
    b lbl_80131A5C
    lwz r3, 0x34(r28)
    b lbl_80131068
lbl_80130EB0:
    lwz r5, 0x10(r31)
    lis r3, lbl_8022342C@ha
    lwz r4, 0x14(r31)
    addi r0, r28, 0x20
    addi r3, r3, lbl_8022342C@l
    lfd f2, lbl_8027AC28(r2)
    stw r4, 0x8(r5)
    lfd f0, lbl_8027AB88(r2)
    stw r5, 0x4(r4)
    lwz r4, 0x28(r28)
    stw r31, 0x4(r4)
    stw r31, 0x0(r31)
    stw r0, 0x4(r31)
    lwz r0, 0x28(r28)
    stw r0, 0x8(r31)
    stw r31, 0x28(r28)
    lwz r0, 0x64(r3)
    stw r0, 0x2c(r31)
    lwz r0, 0x0(r29)
    stb r0, 0x34(r31)
    lwz r0, 0x4(r29)
    stw r0, 0x30(r31)
    lwz r0, 0x8(r29)
    sth r0, 0x36(r31)
    lwz r0, 0xc(r29)
    sth r0, 0x38(r31)
    lfs f1, 0x10(r29)
    fmul f1, f2, f1
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xe8(r31)
    lwz r0, 0x14(r29)
    stw r0, 0xe4(r31)
    lwz r0, 0x18(r29)
    sth r0, 0x3a(r31)
    lwz r0, 0x1c(r29)
    sth r0, 0x3c(r31)
    lfs f0, 0x20(r29)
    stfs f0, 0xec(r31)
    lfs f0, 0x24(r29)
    stfs f0, 0xf0(r31)
    lfs f0, 0x28(r29)
    stfs f0, 0xf4(r31)
    lwz r4, 0xc(r28)
    lwz r5, 0x2c(r29)
    lwz r3, 0x114(r4)
    lwz r4, 0x110(r4)
    lwz r6, 0x30(r29)
    bl fn_80114B0C
    stw r3, 0x50(r31)
    lwz r3, 0xc(r28)
    lwz r3, 0x114(r3)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_80130FC4
    lfd f3, lbl_8027AC28(r2)
    lfs f0, 0x34(r29)
    lfs f1, 0x38(r29)
    fmul f0, f3, f0
    lfs f2, 0x3c(r29)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x88(r31)
    stfs f1, 0x8c(r31)
    stfs f2, 0x90(r31)
    b lbl_80130FF8
lbl_80130FC4:
    lfd f3, lbl_8027AC28(r2)
    lfs f0, 0x40(r29)
    lfs f1, 0x44(r29)
    fmul f0, f3, f0
    lfs f2, 0x48(r29)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x88(r31)
    stfs f1, 0x8c(r31)
    stfs f2, 0x90(r31)
lbl_80130FF8:
    lfd f1, lbl_8027AC28(r2)
    addi r3, r31, 0x64
    lfs f0, 0x4c(r29)
    addi r5, r31, 0x88
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xc4(r31)
    lfs f0, 0x50(r29)
    stfs f0, 0x118(r31)
    lwz r4, 0x50(r31)
    lfs f0, 0xc(r4)
    stfs f0, 0x64(r31)
    lfs f0, 0x1c(r4)
    stfs f0, 0x68(r31)
    lfs f0, 0x2c(r4)
    stfs f0, 0x6c(r31)
    lwz r4, 0xc(r28)
    lwz r0, 0x1b0(r4)
    neg r4, r0
    bl fn_800E3ED4
    li r3, 0x0
    bl fn_80062090
    lfs f0, 0x8c(r31)
    mr r3, r31
    fadds f0, f0, f1
    stfs f0, 0x68(r31)
    bl fn_8012DCE4
    b lbl_80131A5C
lbl_80131068:
    lwz r31, 0x0(r3)
    cmplwi r31, 0x1
    bne lbl_80130EB0
    b lbl_80131A5C
    lwz r3, 0x34(r28)
    b lbl_80131238
lbl_80131080:
    lwz r5, 0x10(r31)
    lis r3, lbl_8022342C@ha
    lwz r4, 0x14(r31)
    addi r0, r28, 0x20
    addi r3, r3, lbl_8022342C@l
    lfd f2, lbl_8027AC28(r2)
    stw r4, 0x8(r5)
    lfd f0, lbl_8027AB88(r2)
    stw r5, 0x4(r4)
    lwz r4, 0x28(r28)
    stw r31, 0x4(r4)
    stw r31, 0x0(r31)
    stw r0, 0x4(r31)
    lwz r0, 0x28(r28)
    stw r0, 0x8(r31)
    stw r31, 0x28(r28)
    lwz r0, 0x64(r3)
    stw r0, 0x2c(r31)
    lwz r0, 0x0(r29)
    stb r0, 0x34(r31)
    lwz r0, 0x4(r29)
    stw r0, 0x30(r31)
    lwz r0, 0x8(r29)
    sth r0, 0x36(r31)
    lwz r0, 0xc(r29)
    sth r0, 0x38(r31)
    lfs f1, 0x10(r29)
    fmul f1, f2, f1
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xe8(r31)
    lwz r0, 0x14(r29)
    stw r0, 0xe4(r31)
    lwz r0, 0x18(r29)
    sth r0, 0x3a(r31)
    lwz r0, 0x1c(r29)
    sth r0, 0x3c(r31)
    lfs f0, 0x20(r29)
    stfs f0, 0xec(r31)
    lfs f0, 0x24(r29)
    stfs f0, 0xf0(r31)
    lfs f0, 0x28(r29)
    stfs f0, 0xf4(r31)
    lwz r3, 0x114(r30)
    lwz r4, 0x110(r30)
    lwz r5, 0x2c(r29)
    lwz r6, 0x30(r29)
    bl fn_80114B0C
    stw r3, 0x50(r31)
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_8013118C
    lfd f3, lbl_8027AC28(r2)
    lfs f0, 0x34(r29)
    lfs f1, 0x38(r29)
    fmul f0, f3, f0
    lfs f2, 0x3c(r29)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x88(r31)
    stfs f1, 0x8c(r31)
    stfs f2, 0x90(r31)
    b lbl_801311C0
lbl_8013118C:
    lfd f3, lbl_8027AC28(r2)
    lfs f0, 0x40(r29)
    lfs f1, 0x44(r29)
    fmul f0, f3, f0
    lfs f2, 0x48(r29)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x88(r31)
    stfs f1, 0x8c(r31)
    stfs f2, 0x90(r31)
lbl_801311C0:
    lfd f1, lbl_8027AC28(r2)
    addi r3, r31, 0x64
    lfs f0, 0x4c(r29)
    addi r5, r31, 0x88
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xc4(r31)
    lfs f0, 0x50(r29)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xc8(r31)
    lwz r4, 0x50(r31)
    lfs f0, 0xc(r4)
    stfs f0, 0x64(r31)
    lfs f0, 0x1c(r4)
    stfs f0, 0x68(r31)
    lfs f0, 0x2c(r4)
    stfs f0, 0x6c(r31)
    lwz r4, 0xc(r28)
    lwz r0, 0x1b0(r4)
    neg r4, r0
    bl fn_800E3ED4
    li r3, 0x0
    bl fn_80062090
    lfs f0, 0x8c(r31)
    mr r3, r31
    fadds f0, f0, f1
    stfs f0, 0x68(r31)
    bl fn_8012DCE4
    b lbl_80131A5C
lbl_80131238:
    lwz r31, 0x0(r3)
    cmplwi r31, 0x1
    bne lbl_80131080
    b lbl_80131A5C
    lwz r3, 0x34(r28)
    b lbl_80131414
lbl_80131250:
    lwz r5, 0x10(r31)
    lis r3, lbl_8022342C@ha
    lwz r4, 0x14(r31)
    addi r0, r28, 0x20
    addi r3, r3, lbl_8022342C@l
    lfd f2, lbl_8027AC28(r2)
    stw r4, 0x8(r5)
    lfd f0, lbl_8027AB88(r2)
    stw r5, 0x4(r4)
    lwz r4, 0x28(r28)
    stw r31, 0x4(r4)
    stw r31, 0x0(r31)
    stw r0, 0x4(r31)
    lwz r0, 0x28(r28)
    stw r0, 0x8(r31)
    stw r31, 0x28(r28)
    lwz r0, 0x64(r3)
    stw r0, 0x2c(r31)
    lwz r0, 0x0(r29)
    stb r0, 0x34(r31)
    lwz r0, 0x4(r29)
    stw r0, 0x30(r31)
    lwz r0, 0x8(r29)
    sth r0, 0x36(r31)
    lwz r0, 0xc(r29)
    sth r0, 0x38(r31)
    lfs f1, 0x10(r29)
    fmul f1, f2, f1
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xe8(r31)
    lwz r0, 0x14(r29)
    stw r0, 0xe4(r31)
    lwz r0, 0x18(r29)
    sth r0, 0x3a(r31)
    lwz r0, 0x1c(r29)
    sth r0, 0x3c(r31)
    lfs f0, 0x20(r29)
    stfs f0, 0xec(r31)
    lfs f0, 0x24(r29)
    stfs f0, 0xf0(r31)
    lfs f0, 0x28(r29)
    stfs f0, 0xf4(r31)
    lwz r0, 0x868(r3)
    cmplwi r0, 0x0
    beq lbl_8013130C
    mr r30, r0
lbl_8013130C:
    lfd f31, lbl_8027AC28(r2)
    li r28, 0x0
    mr r27, r31
    mr r26, r31
    li r23, 0x0
lbl_80131320:
    add r25, r29, r28
    lwz r3, 0x114(r30)
    lwz r4, 0x110(r30)
    lwz r5, 0x2c(r25)
    lwz r6, 0x30(r25)
    bl fn_80114B0C
    stw r3, 0x50(r27)
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_80131384
    lfd f3, lbl_8027AC28(r2)
    lfs f0, 0x34(r25)
    lfs f1, 0x38(r25)
    fmul f0, f3, f0
    lfs f2, 0x3c(r25)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x88(r26)
    stfs f1, 0x8c(r26)
    stfs f2, 0x90(r26)
    b lbl_801313B8
lbl_80131384:
    lfd f3, lbl_8027AC28(r2)
    lfs f0, 0x40(r25)
    lfs f1, 0x44(r25)
    fmul f0, f3, f0
    lfs f2, 0x48(r25)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x88(r26)
    stfs f1, 0x8c(r26)
    stfs f2, 0x90(r26)
lbl_801313B8:
    lfs f0, 0x4c(r25)
    addi r23, r23, 0x1
    cmpwi r23, 0x2
    addi r26, r26, 0xc
    fmul f0, f31, f0
    addi r28, r28, 0x24
    frsp f0, f0
    stfs f0, 0xc4(r27)
    addi r27, r27, 0x4
    blt lbl_80131320
    lwz r4, 0x50(r31)
    li r3, 0x0
    lfs f0, 0xc(r4)
    stfs f0, 0x64(r31)
    lfs f0, 0x1c(r4)
    stfs f0, 0x68(r31)
    lfs f0, 0x2c(r4)
    stfs f0, 0x6c(r31)
    bl fn_80062090
    stfs f1, 0x68(r31)
    mr r3, r31
    bl fn_8012DCE4
    b lbl_80131A5C
lbl_80131414:
    lwz r31, 0x0(r3)
    cmplwi r31, 0x1
    bne lbl_80131250
    b lbl_80131A5C
    lwz r3, 0x34(r28)
    b lbl_801315C8
lbl_8013142C:
    lwz r5, 0x10(r31)
    lis r3, lbl_8022342C@ha
    lwz r4, 0x14(r31)
    addi r0, r28, 0x20
    addi r3, r3, lbl_8022342C@l
    lfd f2, lbl_8027AC28(r2)
    stw r4, 0x8(r5)
    lfd f0, lbl_8027AB88(r2)
    stw r5, 0x4(r4)
    lwz r4, 0x28(r28)
    stw r31, 0x4(r4)
    stw r31, 0x0(r31)
    stw r0, 0x4(r31)
    lwz r0, 0x28(r28)
    stw r0, 0x8(r31)
    stw r31, 0x28(r28)
    lwz r0, 0x64(r3)
    stw r0, 0x2c(r31)
    lwz r0, 0x0(r29)
    stb r0, 0x34(r31)
    lwz r0, 0x4(r29)
    stw r0, 0x30(r31)
    lwz r0, 0x8(r29)
    sth r0, 0x36(r31)
    lwz r0, 0xc(r29)
    sth r0, 0x38(r31)
    lfs f1, 0x10(r29)
    fmul f1, f2, f1
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xe8(r31)
    lwz r0, 0x14(r29)
    stw r0, 0xe4(r31)
    lwz r0, 0x18(r29)
    sth r0, 0x3a(r31)
    lwz r0, 0x1c(r29)
    sth r0, 0x3c(r31)
    lfs f0, 0x20(r29)
    stfs f0, 0xec(r31)
    lfs f0, 0x24(r29)
    stfs f0, 0xf0(r31)
    lfs f0, 0x28(r29)
    stfs f0, 0xf4(r31)
    lwz r4, 0xc(r28)
    lwz r5, 0x2c(r29)
    lwz r3, 0x114(r4)
    lwz r4, 0x110(r4)
    lwz r6, 0x30(r29)
    bl fn_80114B0C
    stw r3, 0x50(r31)
    lwz r3, 0xc(r28)
    lwz r3, 0x114(r3)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_80131540
    lfd f3, lbl_8027AC28(r2)
    lfs f0, 0x34(r29)
    lfs f1, 0x38(r29)
    fmul f0, f3, f0
    lfs f2, 0x3c(r29)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x88(r31)
    stfs f1, 0x8c(r31)
    stfs f2, 0x90(r31)
    b lbl_80131574
lbl_80131540:
    lfd f3, lbl_8027AC28(r2)
    lfs f0, 0x40(r29)
    lfs f1, 0x44(r29)
    fmul f0, f3, f0
    lfs f2, 0x48(r29)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x88(r31)
    stfs f1, 0x8c(r31)
    stfs f2, 0x90(r31)
lbl_80131574:
    lwz r4, 0x50(r31)
    addi r3, r31, 0x64
    addi r5, r31, 0x88
    lfs f0, 0xc(r4)
    stfs f0, 0x64(r31)
    lfs f0, 0x1c(r4)
    stfs f0, 0x68(r31)
    lfs f0, 0x2c(r4)
    stfs f0, 0x6c(r31)
    lwz r4, 0xc(r28)
    lwz r0, 0x1b0(r4)
    neg r4, r0
    bl fn_800E3ED4
    li r3, 0x0
    bl fn_80062090
    lfs f0, 0x8c(r31)
    mr r3, r31
    fadds f0, f0, f1
    stfs f0, 0x68(r31)
    bl fn_8012DCE4
    b lbl_80131A5C
lbl_801315C8:
    lwz r31, 0x0(r3)
    cmplwi r31, 0x1
    bne lbl_8013142C
    b lbl_80131A5C
    lwz r3, 0x34(r28)
    b lbl_801317B0
lbl_801315E0:
    lwz r5, 0x10(r31)
    lis r3, lbl_8022342C@ha
    lwz r4, 0x14(r31)
    addi r0, r28, 0x20
    addi r3, r3, lbl_8022342C@l
    lfd f2, lbl_8027AC28(r2)
    stw r4, 0x8(r5)
    lfd f0, lbl_8027AB88(r2)
    stw r5, 0x4(r4)
    lwz r4, 0x28(r28)
    stw r31, 0x4(r4)
    stw r31, 0x0(r31)
    stw r0, 0x4(r31)
    lwz r0, 0x28(r28)
    stw r0, 0x8(r31)
    stw r31, 0x28(r28)
    lwz r0, 0x64(r3)
    stw r0, 0x2c(r31)
    lwz r0, 0x0(r29)
    stb r0, 0x34(r31)
    lwz r0, 0x4(r29)
    stw r0, 0x30(r31)
    lwz r0, 0x8(r29)
    sth r0, 0x36(r31)
    lwz r0, 0xc(r29)
    sth r0, 0x38(r31)
    lfs f1, 0x10(r29)
    fmul f1, f2, f1
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xe8(r31)
    lwz r0, 0x14(r29)
    stw r0, 0xe4(r31)
    lwz r0, 0x18(r29)
    sth r0, 0x3a(r31)
    lwz r0, 0x1c(r29)
    sth r0, 0x3c(r31)
    lfs f0, 0x20(r29)
    stfs f0, 0xec(r31)
    lfs f0, 0x24(r29)
    stfs f0, 0xf0(r31)
    lfs f0, 0x28(r29)
    stfs f0, 0xf4(r31)
    lwz r3, 0x114(r30)
    lwz r4, 0x110(r30)
    lwz r5, 0x2c(r29)
    lwz r6, 0x30(r29)
    bl fn_80114B0C
    stw r3, 0x50(r31)
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_801316EC
    lfd f3, lbl_8027AC28(r2)
    lfs f0, 0x34(r29)
    lfs f1, 0x38(r29)
    fmul f0, f3, f0
    lfs f2, 0x3c(r29)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x88(r31)
    stfs f1, 0x8c(r31)
    stfs f2, 0x90(r31)
    b lbl_80131720
lbl_801316EC:
    lfd f3, lbl_8027AC28(r2)
    lfs f0, 0x40(r29)
    lfs f1, 0x44(r29)
    fmul f0, f3, f0
    lfs f2, 0x48(r29)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x88(r31)
    stfs f1, 0x8c(r31)
    stfs f2, 0x90(r31)
lbl_80131720:
    lfd f1, lbl_8027AC28(r2)
    lis r3, 0x1
    lfs f0, 0x4c(r29)
    addi r6, r3, -0x8000
    li r0, 0x7000
    addi r3, r31, 0x64
    fmul f0, f1, f0
    addi r5, r31, 0x88
    frsp f0, f0
    stfs f0, 0xc4(r31)
    lwz r4, 0x1b0(r30)
    subf r4, r4, r6
    stw r4, 0xf8(r31)
    lwz r4, 0x1b0(r30)
    subf r4, r4, r6
    stw r4, 0xfc(r31)
    stw r0, 0x104(r31)
    lwz r4, 0x50(r31)
    lfs f0, 0xc(r4)
    stfs f0, 0x64(r31)
    lfs f0, 0x1c(r4)
    stfs f0, 0x68(r31)
    lfs f0, 0x2c(r4)
    stfs f0, 0x6c(r31)
    lwz r4, 0xc(r28)
    lwz r0, 0x1b0(r4)
    neg r4, r0
    bl fn_800E3ED4
    li r3, 0x0
    bl fn_80062090
    lfs f0, 0x8c(r31)
    mr r3, r31
    fadds f0, f0, f1
    stfs f0, 0x68(r31)
    bl fn_8012DCE4
    b lbl_80131A5C
lbl_801317B0:
    lwz r31, 0x0(r3)
    cmplwi r31, 0x1
    bne lbl_801315E0
    b lbl_80131A5C
    lis r3, lbl_8022342C@ha
    lwz r24, 0x28(r28)
    addi r31, r3, lbl_8022342C@l
    b lbl_801318B0
lbl_801317D0:
    lwz r3, 0x2c(r25)
    lwz r0, 0x64(r31)
    cmpw r3, r0
    bne lbl_801318AC
    lwz r3, 0x0(r29)
    li r0, 0x1
    stb r3, 0x34(r25)
    lwz r3, 0x4(r29)
    stw r3, 0x30(r25)
    sth r0, 0x36(r25)
    lwz r0, 0x8(r29)
    sth r0, 0x3a(r25)
    lwz r0, 0xc(r29)
    sth r0, 0x3c(r25)
    lwz r3, 0x114(r30)
    lwz r4, 0x110(r30)
    lwz r5, 0x10(r29)
    lwz r6, 0x14(r29)
    bl fn_80114B0C
    stw r3, 0x54(r25)
    addi r3, r25, 0x64
    lfd f3, lbl_8027AC28(r2)
    addi r5, r25, 0x94
    lfs f0, 0x18(r29)
    lfs f1, 0x1c(r29)
    fmul f0, f3, f0
    lfs f2, 0x20(r29)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x94(r25)
    stfs f1, 0x98(r25)
    stfs f2, 0x9c(r25)
    lfs f0, 0x24(r29)
    stfs f0, 0xd8(r25)
    lfs f0, 0x28(r29)
    stfs f0, 0xdc(r25)
    lfs f0, 0x2c(r29)
    stfs f0, 0xe0(r25)
    lwz r4, 0x54(r25)
    lfs f0, 0xc(r4)
    stfs f0, 0x7c(r25)
    lfs f0, 0x1c(r4)
    stfs f0, 0x80(r25)
    lfs f0, 0x2c(r4)
    stfs f0, 0x84(r25)
    lwz r4, 0xc(r28)
    lwz r0, 0x1b0(r4)
    neg r4, r0
    bl fn_800E3ED4
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x80(r25)
lbl_801318AC:
    lwz r24, 0x8(r24)
lbl_801318B0:
    lwz r25, 0x0(r24)
    cmplwi r25, 0x1
    bne lbl_801317D0
    b lbl_80131A5C
    lis r3, lbl_8022342C@ha
    lwz r7, 0x28(r28)
    addi r5, r3, lbl_8022342C@l
    li r3, 0x1
    b lbl_80131914
lbl_801318D4:
    lwz r4, 0x2c(r6)
    lwz r0, 0x64(r5)
    cmpw r4, r0
    bne lbl_80131910
    lwz r0, 0x0(r29)
    stb r0, 0x34(r6)
    lwz r0, 0x4(r29)
    stw r0, 0x30(r6)
    sth r3, 0x36(r6)
    lwz r0, 0x8(r29)
    sth r0, 0x3a(r6)
    lwz r0, 0xc(r29)
    sth r0, 0x3c(r6)
    lfs f0, 0x10(r29)
    stfs f0, 0xd8(r6)
lbl_80131910:
    lwz r7, 0x8(r7)
lbl_80131914:
    lwz r6, 0x0(r7)
    cmplwi r6, 0x1
    bne lbl_801318D4
    b lbl_80131A5C
    lis r3, lbl_8022342C@ha
    lwz r31, 0x28(r28)
    addi r30, r3, lbl_8022342C@l
    b lbl_80131A50
lbl_80131934:
    lwz r3, 0x2c(r4)
    lwz r0, 0x64(r30)
    cmpw r3, r0
    bne lbl_80131A4C
    lwz r0, 0x0(r29)
    li r23, 0x1
    lfd f31, lbl_8027AC28(r2)
    addi r26, r4, 0x4
    stb r0, 0x34(r4)
    addi r27, r4, 0xc
    li r28, 0x0
    lwz r0, 0x4(r29)
    stw r0, 0x30(r4)
    sth r23, 0x36(r4)
    lwz r0, 0x8(r29)
    sth r0, 0x3a(r4)
    lwz r0, 0xc(r29)
    sth r0, 0x3c(r4)
    lfs f0, 0x10(r29)
    stfs f0, 0x40(r4)
    lwz r3, 0x28(r4)
    lwz r24, 0x68(r3)
lbl_8013198C:
    add r25, r29, r28
    lwz r3, 0x114(r24)
    lwz r4, 0x110(r24)
    lwz r5, 0x14(r25)
    lwz r6, 0x18(r25)
    bl fn_80114B0C
    stw r3, 0x50(r26)
    lwz r3, 0x114(r24)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_801319F0
    lfd f3, lbl_8027AC28(r2)
    lfs f0, 0x1c(r25)
    lfs f1, 0x20(r25)
    fmul f0, f3, f0
    lfs f2, 0x24(r25)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x88(r27)
    stfs f1, 0x8c(r27)
    stfs f2, 0x90(r27)
    b lbl_80131A24
lbl_801319F0:
    lfd f3, lbl_8027AC28(r2)
    lfs f0, 0x28(r25)
    lfs f1, 0x2c(r25)
    fmul f0, f3, f0
    lfs f2, 0x30(r25)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x88(r27)
    stfs f1, 0x8c(r27)
    stfs f2, 0x90(r27)
lbl_80131A24:
    lfs f0, 0x34(r25)
    addi r23, r23, 0x1
    cmpwi r23, 0x5
    addi r27, r27, 0xc
    fmul f0, f31, f0
    addi r28, r28, 0x24
    frsp f0, f0
    stfs f0, 0xc4(r26)
    addi r26, r26, 0x4
    blt lbl_8013198C
lbl_80131A4C:
    lwz r31, 0x8(r31)
lbl_80131A50:
    lwz r4, 0x0(r31)
    cmplwi r4, 0x1
    bne lbl_80131934
lbl_80131A5C:
    psq_l f31, 0x38(r1), 0, 0
    lfd f31, 0x30(r1)
    lmw r23, 0xc(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_80131A78() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    li r31, 0x0
    stw r30, 0x8(r1)
    mr r30, r3
    beq lbl_80131B54
    clrlwi. r0, r4, 31
    beq lbl_80131AB4
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r30)
    b lbl_80131D00
lbl_80131AB4:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_80131B4C
    lis r4, lbl_8022342C@ha
    addi r5, r4, lbl_8022342C@l
    lwz r6, 0x58(r5)
    cmpwi r6, 0x3e9
    bne lbl_80131B04
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_80131AF4
    li r4, 0x0
    bl fn_8012D8B4
    li r0, 0xf8
    li r3, 0x0
    stw r0, 0x4(r30)
    b lbl_80131D00
lbl_80131AF4:
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r30)
    b lbl_80131D00
lbl_80131B04:
    lwz r4, 0x54(r5)
    lbz r0, 0x16(r30)
    cmpw r4, r0
    bne lbl_80131B4C
    lhz r0, 0x14(r30)
    cmpw r6, r0
    bne lbl_80131B4C
    lwz r0, 0x60(r5)
    cmpwi r0, 0x1
    beq lbl_80131B30
    b lbl_80131B44
lbl_80131B30:
    lwz r4, 0x860(r5)
    bl fn_80130C20
    li r0, 0x1
    stw r0, 0x4(r30)
    bl TskReciveMsg
lbl_80131B44:
    li r3, 0x0
    b lbl_80131D00
lbl_80131B4C:
    li r3, 0x0
    b lbl_80131D00
lbl_80131B54:
    lwz r0, 0x4(r30)
    cmpwi r0, 0xf0
    bge lbl_80131B6C
    cmpwi r0, 0x0
    beq lbl_80131C70
    b lbl_80131B78
lbl_80131B6C:
    cmpwi r0, 0xf2
    bge lbl_80131B78
    b lbl_80131C70
lbl_80131B78:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    beq lbl_80131B90
    li r3, 0x0
    b lbl_80131D00
lbl_80131B90:
    lwz r3, 0xc(r30)
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    ble lbl_80131BA8
    li r3, 0x0
    b lbl_80131D00
lbl_80131BA8:
    lwz r0, 0x86c(r3)
    cmpwi r0, 0x0
    ble lbl_80131BBC
    li r3, 0x0
    b lbl_80131D00
lbl_80131BBC:
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_80131C34
    lwz r3, 0xc(r30)
    lwz r0, 0x148(r3)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_80131BEC
    mr r3, r30
    li r4, 0x0
    bl fn_8012D8B4
    b lbl_80131C70
lbl_80131BEC:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 21, 21
    bne lbl_80131C70
    lwz r5, 0x28(r30)
    b lbl_80131C18
lbl_80131C00:
    lwz r3, 0x30(r4)
    rlwinm. r0, r3, 0, 29, 29
    bne lbl_80131C14
    ori r0, r3, 0x8
    stw r0, 0x30(r4)
lbl_80131C14:
    lwz r5, 0x8(r5)
lbl_80131C18:
    lwz r4, 0x0(r5)
    cmplwi r4, 0x1
    bne lbl_80131C00
    lwz r0, 0x0(r30)
    ori r0, r0, 0x400
    stw r0, 0x0(r30)
    b lbl_80131C70
lbl_80131C34:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_80131C70
    lwz r4, 0x28(r30)
    b lbl_80131C58
lbl_80131C48:
    lwz r0, 0x30(r3)
    rlwinm r0, r0, 0, 29, 27
    stw r0, 0x30(r3)
    lwz r4, 0x8(r4)
lbl_80131C58:
    lwz r3, 0x0(r4)
    cmplwi r3, 0x1
    bne lbl_80131C48
    lwz r0, 0x0(r30)
    rlwinm r0, r0, 0, 22, 20
    stw r0, 0x0(r30)
lbl_80131C70:
    lwz r0, 0x4(r30)
    cmpwi r0, 0xf0
    beq lbl_80131CE0
    bge lbl_80131C98
    cmpwi r0, 0x1
    beq lbl_80131CBC
    bge lbl_80131CFC
    cmpwi r0, 0x0
    bge lbl_80131CB0
    b lbl_80131CFC
lbl_80131C98:
    cmpwi r0, 0xf8
    beq lbl_80131CFC
    bge lbl_80131CFC
    cmpwi r0, 0xf2
    bge lbl_80131CFC
    b lbl_80131CE8
lbl_80131CB0:
    li r0, 0xf8
    stw r0, 0x4(r30)
    b lbl_80131CFC
lbl_80131CBC:
    mr r3, r30
    bl fn_8012FA8C
    mr r3, r30
    bl fn_8012DD5C
    cmpwi r3, 0x0
    bne lbl_80131CFC
    li r0, 0xf8
    stw r0, 0x4(r30)
    b lbl_80131CFC
lbl_80131CE0:
    li r0, 0xf1
    stw r0, 0x4(r30)
lbl_80131CE8:
    lwz r3, 0x8(r30)
    bl fn_801D7E68
    li r0, -0x1
    li r31, 0x1
    stw r0, 0x4(r30)
lbl_80131CFC:
    mr r3, r31
lbl_80131D00:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80131D18() {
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
    stmw r24, 0x20(r1)
    lis r5, lbl_802233A8@ha
    mr r27, r3
    addi r3, r5, lbl_802233A8@l
    mr r28, r4
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_80131D7C
    li r3, 0x0
    b lbl_80132054
lbl_80131D7C:
    cmplwi r27, 0x0
    bne lbl_80131D8C
    li r3, 0x0
    b lbl_80132054
lbl_80131D8C:
    lis r3, lbl_80205078@ha
    li r4, 0x808
    addi r3, r3, lbl_80205078@l
    bl fn_800710B0
    mr. r31, r3
    bne lbl_80131DAC
    li r3, 0x0
    b lbl_80132054
lbl_80131DAC:
    lis r4, fn_80131A78@ha
    li r3, 0x10
    addi r4, r4, fn_80131A78@l
    li r5, 0x50
    bl fn_80015004
    mr. r29, r3
    bne lbl_80131DD0
    li r3, 0x0
    b lbl_80132054
lbl_80131DD0:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_8012D7A0@ha
    li r5, 0x19
    addi r4, r4, fn_8012D7A0@l
    mr r30, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, fn_8012D2E0@ha
    mr r3, r30
    addi r5, r4, fn_8012D2E0@l
    mr r6, r29
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r29
    li r4, 0x0
    li r5, 0x50
    bl memset
    li r8, 0x1
    lis r3, lbl_80222BA8@ha
    stw r8, 0x20(r29)
    addi r7, r29, 0x20
    addi r6, r29, 0x2c
    addi r5, r29, 0x38
    stw r7, 0x24(r29)
    addi r4, r29, 0x44
    li r0, 0x0
    addi r3, r3, lbl_80222BA8@l
    stw r7, 0x28(r29)
    stw r8, 0x2c(r29)
    stw r6, 0x30(r29)
    stw r6, 0x34(r29)
    stw r8, 0x38(r29)
    stw r5, 0x3c(r29)
    stw r5, 0x40(r29)
    stw r8, 0x44(r29)
    stw r4, 0x48(r29)
    stw r4, 0x4c(r29)
    lwz r4, 0x0(r28)
    stw r4, 0x0(r29)
    lwz r4, 0x4(r28)
    sth r4, 0x14(r29)
    stw r0, 0x4(r29)
    stw r27, 0xc(r29)
    lwz r4, 0x4(r27)
    addi r0, r4, 0x1
    stb r0, 0x16(r29)
    stw r30, 0x8(r29)
    stw r31, 0x10(r29)
    lwz r0, 0x8(r28)
    sth r0, 0x18(r29)
    lwz r0, 0xc(r28)
    sth r0, 0x1a(r29)
    lhz r4, 0x1a(r29)
    lhz r0, 0x18(r29)
    mulli r4, r4, 0x11c
    mulli r0, r0, 0x10c
    add r25, r4, r0
    mr r4, r25
    bl M_Alloc_Full
    mr r5, r25
    mr r30, r3
    li r4, 0x0
    bl memset
    stw r30, 0x1c(r29)
    addi r3, r29, 0x2c
    li r7, 0x0
    li r6, 0x1
    b lbl_80131F2C
lbl_80131EF0:
    stw r6, 0x18(r30)
    addi r0, r30, 0x18
    addi r5, r30, 0xc
    addi r7, r7, 0x1
    stw r0, 0x1c(r30)
    stw r0, 0x20(r30)
    lwz r4, 0x34(r29)
    stw r5, 0x4(r4)
    stw r30, 0xc(r30)
    stw r3, 0x10(r30)
    lwz r0, 0x34(r29)
    stw r0, 0x14(r30)
    stw r5, 0x34(r29)
    stw r29, 0x24(r30)
    addi r30, r30, 0x11c
lbl_80131F2C:
    lhz r0, 0x1a(r29)
    cmpw r7, r0
    blt lbl_80131EF0
    lfd f28, lbl_8027AB28(r2)
    addi r28, r29, 0x44
    lfs f29, lbl_8027ABD0(r2)
    li r25, 0x0
    lfs f30, lbl_8027AC14(r2)
    lis r27, 0x4330
    lfs f31, lbl_8027AC68(r2)
    lfs f26, lbl_8027AC70(r2)
    lfs f27, lbl_8027AC6C(r2)
    b lbl_80132044
lbl_80131F60:
    lwz r3, 0x4c(r29)
    addi r4, r30, 0xc
    mr r31, r30
    mr r26, r30
    stw r4, 0x4(r3)
    li r24, 0x0
    stw r30, 0xc(r30)
    stw r28, 0x10(r30)
    lwz r0, 0x4c(r29)
    stw r0, 0x14(r30)
    addi r30, r30, 0x10c
    stw r4, 0x4c(r29)
lbl_80131F90:
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r27, 0x8(r1)
    stw r0, 0xc(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f28
    fmuls f0, f29, f0
    fdivs f0, f0, f30
    fadds f0, f31, f0
    stfs f0, 0x8c(r26)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r27, 0x10(r1)
    stw r0, 0x14(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f28
    fmuls f0, f29, f0
    fdivs f0, f0, f30
    fadds f0, f31, f0
    stfs f0, 0x90(r26)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    addi r24, r24, 0x1
    stw r0, 0x1c(r1)
    cmpwi r24, 0x5
    stw r27, 0x18(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f28
    fmuls f0, f29, f0
    fdivs f0, f0, f30
    fadds f0, f31, f0
    stfs f0, 0x94(r26)
    addi r26, r26, 0xc
    blt lbl_80131F90
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r27, 0x18(r1)
    addi r25, r25, 0x1
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f28
    fmuls f0, f26, f0
    fdivs f0, f0, f30
    fadds f0, f27, f0
    stfs f0, 0xec(r31)
lbl_80132044:
    lhz r0, 0x18(r29)
    cmpw r25, r0
    blt lbl_80131F60
    mr r3, r29
lbl_80132054:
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
    lmw r24, 0x20(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_80132098() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r6, 0x954(r4)
    cmplwi r6, 0x0
    bne lbl_801320BC
    lwz r6, 0x40(r4)
lbl_801320BC:
    lis r3, lbl_8022342C@ha
    li r0, 0x2
    addi r7, r3, lbl_8022342C@l
    li r3, 0x10
    stw r4, 0x860(r7)
    li r4, 0x800
    li r5, 0x1
    stw r6, 0x864(r7)
    lwz r6, 0x0(r31)
    stw r6, 0x60(r7)
    lwz r6, 0x4(r31)
    slwi r6, r6, 4
    stw r6, 0x64(r7)
    lwz r6, 0x8(r31)
    slwi r6, r6, 4
    stw r6, 0x68(r7)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r7)
    lwz r6, 0x10(r31)
    stw r6, 0x6c(r7)
    lwz r6, 0x14(r31)
    stw r6, 0x70(r7)
    lwz r6, 0x18(r31)
    stw r6, 0x74(r7)
    lfs f2, 0x24(r31)
    lfs f1, 0x20(r31)
    lfs f0, 0x1c(r31)
    stfs f0, 0xae0(r7)
    stfs f1, 0xae4(r7)
    stfs f2, 0xae8(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x28
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80132154() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r6, 0x954(r4)
    cmplwi r6, 0x0
    bne lbl_80132178
    lwz r6, 0x40(r4)
lbl_80132178:
    lis r3, lbl_8022342C@ha
    li r0, 0x1
    addi r7, r3, lbl_8022342C@l
    li r3, 0x10
    stw r4, 0x860(r7)
    li r4, 0x800
    li r5, 0x1
    stw r6, 0x864(r7)
    lwz r6, 0x0(r31)
    stw r6, 0x60(r7)
    lwz r6, 0x4(r31)
    stw r6, 0x64(r7)
    lwz r6, 0x8(r31)
    stw r6, 0x68(r7)
    lwz r6, 0xc(r31)
    stw r6, 0x6c(r7)
    lfs f0, 0x10(r31)
    stfs f0, 0x460(r7)
    lwz r6, 0x14(r31)
    stw r6, 0x70(r7)
    lwz r6, 0x18(r31)
    stw r6, 0x74(r7)
    lfs f2, 0x24(r31)
    lfs f1, 0x20(r31)
    lfs f0, 0x1c(r31)
    stfs f0, 0xae0(r7)
    stfs f1, 0xae4(r7)
    stfs f2, 0xae8(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x28
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80132208() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stmw r24, 0x10(r1)
    mr r29, r4
    mr r30, r5
    lwz r31, 0x954(r4)
    cmplwi r31, 0x0
    bne lbl_80132238
    lwz r31, 0x40(r29)
lbl_80132238:
    lis r3, lbl_8022342C@ha
    lis r5, lbl_80204F38@ha
    addi r28, r3, lbl_8022342C@l
    lis r4, lbl_80213AF0@ha
    lfs f31, lbl_8027ABC4(r2)
    addi r27, r5, lbl_80204F38@l
    addi r26, r4, lbl_80213AF0@l
    addi r25, r28, 0xae4
    addi r24, r28, 0xae8
lbl_8013225C:
    lwz r8, 0x0(r27)
    cmpwi r8, -0x1
    beq lbl_801322D8
    lwz r7, 0x4(r27)
    li r6, 0x0
    lfs f2, 0x0(r26)
    li r0, 0x400
    lfs f1, 0x4(r26)
    li r3, 0x10
    lfs f0, 0x8(r26)
    li r4, 0x800
    stw r29, 0x860(r28)
    li r5, 0x1
    stw r31, 0x864(r28)
    stw r7, 0x60(r28)
    stw r8, 0x64(r28)
    stw r6, 0x68(r28)
    stw r0, 0x6c(r28)
    stfs f31, 0x460(r28)
    stfs f2, 0xae0(r28)
    stfs f1, 0x0(r25)
    stfs f0, 0x0(r24)
    lwz r0, 0x0(r30)
    stw r0, 0x70(r28)
    lwz r0, 0x4(r30)
    stw r0, 0x74(r28)
    stw r6, 0x58(r28)
    bl TskSendMsgTOT
    addi r27, r27, 0x8
    addi r26, r26, 0xc
    b lbl_8013225C
lbl_801322D8:
    addi r3, r30, 0x8
    psq_l f31, 0x38(r1), 0, 0
    lfd f31, 0x30(r1)
    lmw r24, 0x10(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_801322F8() {
    nofralloc
    blr
}

asm void fn_801322FC() {
    nofralloc
    blr
}

asm void fn_80132300() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r8, lbl_8022342C@ha
    stw r0, 0x24(r1)
    addi r8, r8, lbl_8022342C@l
    stw r4, 0x860(r8)
    stw r5, 0x864(r8)
    stw r3, 0x868(r8)
    lwz r3, 0x114(r4)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80132340
    lwz r0, 0x1b0(r4)
    add r0, r0, r6
    neg r3, r0
    b lbl_80132348
lbl_80132340:
    lwz r0, 0x1b0(r4)
    subf r3, r0, r6
lbl_80132348:
    subfic r0, r7, 0x4000
    lis r8, 0x4330
    xoris r0, r0, 0x8000
    xoris r6, r3, 0x8000
    stw r0, 0xc(r1)
    lis r3, lbl_8022342C@ha
    addi r7, r3, lbl_8022342C@l
    lfs f0, lbl_8027AC7C(r2)
    stw r8, 0x8(r1)
    li r0, 0x5
    lfd f4, lbl_8027AC80(r2)
    li r3, 0x10
    lfd f2, 0x8(r1)
    li r5, 0x1
    stw r6, 0x14(r1)
    fsubs f3, f2, f4
    lfs f5, lbl_8027AC78(r2)
    stw r8, 0x10(r1)
    lfd f2, 0x10(r1)
    fmuls f3, f5, f3
    stfs f0, 0xae8(r7)
    fsubs f0, f2, f4
    stfs f3, 0xae0(r7)
    fmuls f0, f5, f0
    stfs f1, 0x460(r7)
    stfs f0, 0xae4(r7)
    lwz r6, 0x4(r4)
    li r4, 0x800
    addi r6, r6, 0x1
    stw r0, 0x58(r7)
    stw r6, 0x54(r7)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801323D8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    li r6, -0x1
    stw r0, 0x24(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r30, 0x860(r3)
    lwz r3, 0x114(r4)
    lwz r5, 0x0(r5)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lfs f0, 0xc(r3)
    addi r6, r4, lbl_8022342C@l
    stfs f0, 0xae0(r6)
    lfs f0, 0x1c(r3)
    stfs f0, 0xae4(r6)
    lfs f0, 0x2c(r3)
    stfs f0, 0xae8(r6)
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8013245C
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r8, r0
    b lbl_8013246C
lbl_8013245C:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    subf r8, r3, r0
lbl_8013246C:
    lwz r0, 0x8(r31)
    lis r5, 0x4330
    lis r4, lbl_8022342C@ha
    xoris r3, r8, 0x8000
    slwi r7, r0, 4
    stw r3, 0x14(r1)
    subi r7, r7, 0x4000
    addi r10, r4, lbl_8022342C@l
    xoris r4, r7, 0x8000
    lfs f0, lbl_8027AC7C(r2)
    stw r4, 0xc(r1)
    addi r0, r8, 0x2
    srawi r7, r0, 2
    lfd f3, lbl_8027AC80(r2)
    stw r5, 0x8(r1)
    addi r0, r7, 0x1000
    rlwinm r8, r0, 2, 16, 29
    lfs f4, lbl_8027AC78(r2)
    lfd f1, 0x8(r1)
    rlwinm r7, r7, 2, 16, 29
    stw r5, 0x10(r1)
    li r0, 0x4
    fsubs f2, f1, f3
    lwz r11, lbl_8027703C(r13)
    lfd f1, 0x10(r1)
    li r3, 0x10
    stfs f0, 0xaf8(r10)
    li r4, 0x800
    fsubs f0, f1, f3
    lfs f8, 0xae0(r6)
    fmuls f2, f4, f2
    lfs f3, 0xae4(r10)
    li r5, 0x1
    fmuls f0, f4, f0
    stfs f2, 0xaf0(r10)
    lfs f2, 0xae8(r10)
    stfs f0, 0xaf4(r10)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r10)
    lwz r9, 0x10(r31)
    stw r9, 0x60(r10)
    lfsx f0, r11, r7
    lfs f5, 0x1c(r31)
    lfsx f6, r11, r8
    fneg f1, f0
    fmuls f4, f5, f0
    lfs f7, 0x14(r31)
    fmuls f0, f5, f6
    fmadds f4, f7, f6, f4
    fmadds f0, f7, f1, f0
    fadds f1, f8, f4
    fadds f0, f2, f0
    stfs f1, 0xae0(r6)
    lfs f1, 0x18(r31)
    fadds f1, f3, f1
    stfs f0, 0xae8(r10)
    stw r0, 0x58(r10)
    stfs f1, 0xae4(r10)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x20
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80132574() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    lis r3, lbl_8022342C@ha
    mr r31, r5
    addi r3, r3, lbl_8022342C@l
    stw r4, 0x860(r3)
    lwz r30, 0x954(r4)
    cmplwi r30, 0x0
    bne lbl_801325B0
    lwz r30, 0x40(r4)
lbl_801325B0:
    lwz r5, 0x0(r31)
    cmpwi r5, 0x0
    bge lbl_801325E0
    bl HSD_Rand
    clrlwi r0, r3, 16
    lis r3, lbl_80203404@ha
    mulli r0, r0, 0xf
    addi r3, r3, lbl_80203404@l
    srawi r0, r0, 16
    addze r0, r0
    slwi r0, r0, 1
    lhax r5, r3, r0
lbl_801325E0:
    lwz r3, 0x114(r30)
    li r6, -0x1
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x864(r4)
    lfs f31, 0xc(r31)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    lis r3, lbl_8022342C@ha
    lfs f0, 0x10(r31)
    addi r3, r3, lbl_8022342C@l
    stw r0, 0x8(r1)
    lfd f3, lbl_8027AC80(r2)
    fsubs f1, f0, f31
    lfd f2, 0x8(r1)
    lfs f0, lbl_8027AC88(r2)
    fsubs f2, f2, f3
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    fadds f0, f31, f0
    stfs f0, 0xaf0(r3)
    stfs f0, 0xaf4(r3)
    stfs f0, 0xaf8(r3)
    lwz r30, 0x4(r31)
    cmpwi r30, 0x0
    bge lbl_80132668
    bl HSD_Rand
    rlwinm r0, r3, 12, 4, 19
    srawi r0, r0, 16
    addze r30, r0
lbl_80132668:
    lwz r0, 0x8(r31)
    cmpwi r0, 0x0
    bge lbl_80132684
    bl HSD_Rand
    rlwinm r0, r3, 11, 5, 20
    srawi r0, r0, 16
    addze r0, r0
lbl_80132684:
    slwi r3, r0, 4
    lis r4, lbl_8022342C@ha
    slwi r5, r30, 4
    li r0, 0x3
    addi r7, r4, lbl_8022342C@l
    neg r6, r3
    stw r5, 0x64(r7)
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    stw r6, 0x68(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    addi r3, r31, 0x14
    psq_l f31, 0x28(r1), 0, 0
    lwz r0, 0x34(r1)
    lfd f31, 0x20(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_801326DC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r7, 0x954(r4)
    cmplwi r7, 0x0
    bne lbl_80132700
    lwz r7, 0x40(r4)
lbl_80132700:
    lis r3, lbl_8022342C@ha
    li r0, 0x2
    addi r6, r3, lbl_8022342C@l
    li r3, 0x10
    stw r4, 0x860(r6)
    li r4, 0x800
    li r5, 0x1
    stw r7, 0x864(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80132740() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r6, r3, lbl_8022342C@l
    li r0, 0x1
    li r3, 0x10
    stw r31, 0xc(r1)
    mr r31, r5
    li r5, 0x1
    stw r4, 0x860(r6)
    li r4, 0x800
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80132790() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r7, lbl_8022342C@ha
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r3
    addi r3, r7, lbl_8022342C@l
    stw r31, 0x860(r3)
    lfs f0, 0x0(r4)
    stfs f0, 0xae0(r3)
    lfs f0, 0x4(r4)
    stfs f0, 0xae4(r3)
    lfs f0, 0x8(r4)
    stfs f0, 0xae8(r3)
    lwz r3, 0x114(r31)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_801327E8
    lwz r0, 0x1b0(r31)
    add r0, r0, r5
    neg r5, r0
    b lbl_801327F0
lbl_801327E8:
    lwz r0, 0x1b0(r31)
    subf r5, r0, r5
lbl_801327F0:
    subfic r0, r6, 0x4000
    lis r4, 0x4330
    xoris r3, r0, 0x8000
    xoris r0, r5, 0x8000
    stw r3, 0xc(r1)
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lfs f0, lbl_8027AC7C(r2)
    stw r4, 0x8(r1)
    lfd f4, lbl_8027AC80(r2)
    lfd f2, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f3, f2, f4
    lfs f5, lbl_8027AC78(r2)
    stw r4, 0x10(r1)
    lfd f2, 0x10(r1)
    fmuls f3, f5, f3
    stfs f0, 0xaf8(r3)
    fsubs f0, f2, f4
    stfs f3, 0xaf0(r3)
    fmuls f0, f5, f0
    stfs f1, 0x460(r3)
    stfs f0, 0xaf4(r3)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x1c(r1)
    lis r3, lbl_8022342C@ha
    lfd f3, lbl_8027AC80(r2)
    addi r7, r3, lbl_8022342C@l
    stw r0, 0x18(r1)
    li r0, 0x0
    lfd f2, lbl_8027AC98(r2)
    li r3, 0x10
    lfd f0, 0x18(r1)
    li r4, 0x800
    lfd f1, lbl_8027ACA0(r2)
    li r5, 0x1
    fsub f3, f0, f3
    lfd f0, lbl_8027AC90(r2)
    fmul f2, f2, f3
    fdiv f1, f2, f1
    fadd f0, f0, f1
    frsp f0, f0
    stfs f0, 0x464(r7)
    lwz r6, 0x4(r31)
    addi r6, r6, 0x1
    stw r0, 0x58(r7)
    stw r6, 0x54(r7)
    bl TskSendMsgTOT
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_801328CC() {
    nofralloc
    blr
}

asm void fn_801328D0() {
    nofralloc
    blr
}

asm void fn_801328D4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x24(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r4, 0x860(r3)
    lwz r0, 0x0(r5)
    stw r0, 0x60(r3)
    lwz r3, 0x114(r4)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80132924
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r4)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r7, r0
    b lbl_80132934
lbl_80132924:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r4)
    slwi r0, r0, 4
    subf r7, r3, r0
lbl_80132934:
    lwz r0, 0x8(r31)
    lis r5, 0x4330
    xoris r3, r7, 0x8000
    lis r4, lbl_8022342C@ha
    slwi r6, r0, 4
    stw r3, 0x14(r1)
    subi r6, r6, 0x4000
    addi r9, r4, lbl_8022342C@l
    xoris r6, r6, 0x8000
    stw r5, 0x10(r1)
    addi r0, r7, 0x2
    lfd f3, lbl_8027ACB0(r2)
    stw r5, 0x8(r1)
    srawi r7, r0, 2
    lfd f1, 0x10(r1)
    addi r0, r7, 0x1000
    stw r6, 0xc(r1)
    rlwinm r6, r7, 2, 16, 29
    rlwinm r7, r0, 2, 16, 29
    lfs f4, lbl_8027ACA8(r2)
    lfd f0, 0x8(r1)
    li r0, 0x2
    lwz r10, lbl_8027703C(r13)
    li r3, 0x10
    fsubs f2, f0, f3
    lfs f0, lbl_8027ACAC(r2)
    li r4, 0x800
    li r5, 0x1
    stfs f0, 0xaf8(r9)
    fsubs f0, f1, f3
    fmuls f2, f4, f2
    fmuls f0, f4, f0
    stfs f2, 0xaf0(r9)
    stfs f0, 0xaf4(r9)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r9)
    lwz r8, 0x10(r31)
    stw r8, 0x64(r9)
    lfsx f0, r10, r6
    lfs f3, 0x1c(r31)
    lfsx f4, r10, r7
    fneg f1, f0
    fmuls f2, f3, f0
    lfs f5, 0x14(r31)
    fmuls f0, f3, f4
    fmadds f2, f5, f4, f2
    fmadds f0, f5, f1, f0
    stfs f2, 0xae0(r9)
    lfs f1, 0x18(r31)
    stfs f1, 0xae4(r9)
    stfs f0, 0xae8(r9)
    stw r0, 0x58(r9)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x20
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80132A20() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x24(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r4, 0x860(r3)
    lwz r0, 0x0(r5)
    stw r0, 0x60(r3)
    lwz r3, 0x114(r4)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80132A70
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r4)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r7, r0
    b lbl_80132A80
lbl_80132A70:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r4)
    slwi r0, r0, 4
    subf r7, r3, r0
lbl_80132A80:
    lwz r0, 0x8(r31)
    lis r5, 0x4330
    xoris r3, r7, 0x8000
    lis r4, lbl_8022342C@ha
    slwi r6, r0, 4
    stw r3, 0x14(r1)
    subi r6, r6, 0x4000
    addi r9, r4, lbl_8022342C@l
    xoris r6, r6, 0x8000
    stw r5, 0x10(r1)
    addi r0, r7, 0x2
    lfd f3, lbl_8027ACB0(r2)
    stw r5, 0x8(r1)
    srawi r7, r0, 2
    lfd f1, 0x10(r1)
    addi r0, r7, 0x1000
    stw r6, 0xc(r1)
    rlwinm r6, r7, 2, 16, 29
    rlwinm r7, r0, 2, 16, 29
    lfs f4, lbl_8027ACB8(r2)
    lfd f0, 0x8(r1)
    li r0, 0x1
    lwz r10, lbl_8027703C(r13)
    li r3, 0x10
    fsubs f2, f0, f3
    lfs f0, lbl_8027ACAC(r2)
    li r4, 0x800
    li r5, 0x1
    stfs f0, 0xaf8(r9)
    fsubs f0, f1, f3
    fmuls f2, f4, f2
    fmuls f0, f4, f0
    stfs f2, 0xaf0(r9)
    stfs f0, 0xaf4(r9)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r9)
    lfs f0, 0x10(r31)
    stfs f0, 0x464(r9)
    lwz r8, 0x14(r31)
    stw r8, 0x64(r9)
    lfsx f0, r10, r6
    lfs f3, 0x20(r31)
    lfsx f4, r10, r7
    fneg f1, f0
    fmuls f2, f3, f0
    lfs f5, 0x18(r31)
    fmuls f0, f3, f4
    fmadds f2, f5, f4, f2
    fmadds f0, f5, f1, f0
    stfs f2, 0xae0(r9)
    lfs f1, 0x1c(r31)
    stfs f1, 0xae4(r9)
    stfs f0, 0xae8(r9)
    stw r0, 0x58(r9)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x24
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80132B74() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x24(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r4, 0x860(r3)
    lwz r0, 0x0(r5)
    stw r0, 0x60(r3)
    lwz r3, 0x114(r4)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80132BC4
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r4)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r7, r0
    b lbl_80132BD4
lbl_80132BC4:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r4)
    slwi r0, r0, 4
    subf r7, r3, r0
lbl_80132BD4:
    lwz r0, 0x8(r31)
    lis r5, 0x4330
    xoris r3, r7, 0x8000
    lis r4, lbl_8022342C@ha
    slwi r6, r0, 4
    stw r3, 0x14(r1)
    subi r6, r6, 0x4000
    addi r9, r4, lbl_8022342C@l
    xoris r6, r6, 0x8000
    stw r5, 0x10(r1)
    addi r0, r7, 0x2
    lfd f3, lbl_8027ACB0(r2)
    stw r5, 0x8(r1)
    srawi r7, r0, 2
    lfd f1, 0x10(r1)
    addi r0, r7, 0x1000
    stw r6, 0xc(r1)
    rlwinm r6, r7, 2, 16, 29
    rlwinm r7, r0, 2, 16, 29
    lfs f4, lbl_8027ACB8(r2)
    lfd f0, 0x8(r1)
    li r0, 0x0
    lwz r10, lbl_8027703C(r13)
    li r3, 0x10
    fsubs f2, f0, f3
    lfs f0, lbl_8027ACAC(r2)
    li r4, 0x800
    li r5, 0x1
    stfs f0, 0xaf8(r9)
    fsubs f0, f1, f3
    fmuls f2, f4, f2
    fmuls f0, f4, f0
    stfs f2, 0xaf0(r9)
    stfs f0, 0xaf4(r9)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r9)
    lwz r8, 0x10(r31)
    stw r8, 0x64(r9)
    lfsx f0, r10, r6
    lfs f3, 0x1c(r31)
    lfsx f4, r10, r7
    fneg f1, f0
    fmuls f2, f3, f0
    lfs f5, 0x14(r31)
    fmuls f0, f3, f4
    fmadds f2, f5, f4, f2
    fmadds f0, f5, f1, f0
    stfs f2, 0xae0(r9)
    lfs f1, 0x18(r31)
    stfs f1, 0xae4(r9)
    stfs f0, 0xae8(r9)
    stw r0, 0x58(r9)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x20
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void call_zz_80128e34_2() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_80128E34
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_80128e78_2() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_80128E78
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80132D00() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    li r6, -0x1
    stw r0, 0x24(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r30, 0x860(r3)
    lwz r3, 0x114(r4)
    lwz r5, 0x0(r5)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lfs f0, 0xc(r3)
    addi r6, r4, lbl_8022342C@l
    stfs f0, 0xae0(r6)
    lfs f0, 0x1c(r3)
    stfs f0, 0xae4(r6)
    lfs f0, 0x2c(r3)
    stfs f0, 0xae8(r6)
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80132D84
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r8, r0
    b lbl_80132D94
lbl_80132D84:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    subf r8, r3, r0
lbl_80132D94:
    lwz r0, 0x8(r31)
    lis r5, 0x4330
    lis r4, lbl_8022342C@ha
    xoris r3, r8, 0x8000
    slwi r7, r0, 4
    stw r3, 0x14(r1)
    subi r7, r7, 0x4000
    addi r10, r4, lbl_8022342C@l
    xoris r4, r7, 0x8000
    lfs f0, lbl_8027ACC4(r2)
    stw r4, 0xc(r1)
    addi r0, r8, 0x2
    srawi r7, r0, 2
    lfd f3, lbl_8027ACC8(r2)
    stw r5, 0x8(r1)
    addi r0, r7, 0x1000
    rlwinm r8, r0, 2, 16, 29
    lfs f4, lbl_8027ACC0(r2)
    lfd f1, 0x8(r1)
    rlwinm r7, r7, 2, 16, 29
    stw r5, 0x10(r1)
    li r0, 0xa
    fsubs f2, f1, f3
    lwz r11, lbl_8027703C(r13)
    lfd f1, 0x10(r1)
    li r3, 0x10
    stfs f0, 0xaf8(r10)
    li r4, 0x800
    fsubs f0, f1, f3
    lfs f8, 0xae0(r6)
    fmuls f2, f4, f2
    lfs f3, 0xae4(r10)
    li r5, 0x1
    fmuls f0, f4, f0
    stfs f2, 0xaf0(r10)
    lfs f2, 0xae8(r10)
    stfs f0, 0xaf4(r10)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r10)
    lwz r9, 0x10(r31)
    stw r9, 0x60(r10)
    lfsx f0, r11, r7
    lfs f5, 0x1c(r31)
    lfsx f6, r11, r8
    fneg f1, f0
    fmuls f4, f5, f0
    lfs f7, 0x14(r31)
    fmuls f0, f5, f6
    fmadds f4, f7, f6, f4
    fmadds f0, f7, f1, f0
    fadds f1, f8, f4
    fadds f0, f2, f0
    stfs f1, 0xae0(r6)
    lfs f1, 0x18(r31)
    fadds f1, f3, f1
    stfs f0, 0xae8(r10)
    stw r0, 0x58(r10)
    stfs f1, 0xae4(r10)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x20
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80132E9C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    li r6, -0x1
    stw r0, 0x24(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r30, 0x860(r3)
    lwz r3, 0x114(r4)
    lwz r5, 0x0(r5)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lfs f0, 0xc(r3)
    addi r6, r4, lbl_8022342C@l
    stfs f0, 0xae0(r6)
    lfs f0, 0x1c(r3)
    stfs f0, 0xae4(r6)
    lfs f0, 0x2c(r3)
    stfs f0, 0xae8(r6)
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80132F20
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r8, r0
    b lbl_80132F30
lbl_80132F20:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    subf r8, r3, r0
lbl_80132F30:
    lwz r0, 0x8(r31)
    lis r5, 0x4330
    lis r4, lbl_8022342C@ha
    xoris r3, r8, 0x8000
    slwi r7, r0, 4
    stw r3, 0x14(r1)
    subi r7, r7, 0x4000
    addi r10, r4, lbl_8022342C@l
    xoris r4, r7, 0x8000
    lfs f0, lbl_8027ACC4(r2)
    stw r4, 0xc(r1)
    addi r0, r8, 0x2
    srawi r7, r0, 2
    lfd f3, lbl_8027ACC8(r2)
    stw r5, 0x8(r1)
    addi r0, r7, 0x1000
    rlwinm r8, r0, 2, 16, 29
    lfs f4, lbl_8027ACD0(r2)
    lfd f1, 0x8(r1)
    rlwinm r7, r7, 2, 16, 29
    stw r5, 0x10(r1)
    li r0, 0x9
    fsubs f2, f1, f3
    lwz r11, lbl_8027703C(r13)
    lfd f1, 0x10(r1)
    li r3, 0x10
    stfs f0, 0xaf8(r10)
    li r4, 0x800
    fsubs f0, f1, f3
    lfs f8, 0xae0(r6)
    fmuls f2, f4, f2
    lfs f3, 0xae4(r10)
    li r5, 0x1
    fmuls f0, f4, f0
    stfs f2, 0xaf0(r10)
    lfs f2, 0xae8(r10)
    stfs f0, 0xaf4(r10)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r10)
    lwz r9, 0x10(r31)
    stw r9, 0x60(r10)
    lfsx f0, r11, r7
    lfs f5, 0x1c(r31)
    lfsx f6, r11, r8
    fneg f1, f0
    fmuls f4, f5, f0
    lfs f7, 0x14(r31)
    fmuls f0, f5, f6
    fmadds f4, f7, f6, f4
    fmadds f0, f7, f1, f0
    fadds f1, f8, f4
    fadds f0, f2, f0
    stfs f1, 0xae0(r6)
    lfs f1, 0x18(r31)
    fadds f1, f3, f1
    stfs f0, 0xae8(r10)
    stw r0, 0x58(r10)
    stfs f1, 0xae4(r10)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x20
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80133038() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    li r6, -0x1
    stw r0, 0x24(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r30, 0x860(r3)
    lwz r3, 0x114(r4)
    lwz r5, 0x0(r5)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lfs f0, 0xc(r3)
    addi r4, r4, lbl_8022342C@l
    stfs f0, 0xae0(r4)
    lfs f0, 0x1c(r3)
    stfs f0, 0xae4(r4)
    lfs f0, 0x2c(r3)
    li r3, 0x0
    stfs f0, 0xae8(r4)
    bl fn_80062090
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    stfs f1, 0xae4(r3)
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_801330D0
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r0, r0
    b lbl_801330E0
lbl_801330D0:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    subf r0, r3, r0
lbl_801330E0:
    lwz r5, 0x8(r31)
    lis r4, 0x4330
    xoris r0, r0, 0x8000
    lis r3, lbl_8022342C@ha
    slwi r5, r5, 4
    stw r4, 0x8(r1)
    subi r5, r5, 0x4000
    lfd f3, lbl_8027ACC8(r2)
    xoris r5, r5, 0x8000
    stw r0, 0x14(r1)
    lfs f4, lbl_8027ACD0(r2)
    addi r7, r3, lbl_8022342C@l
    stw r5, 0xc(r1)
    li r0, 0x8
    lfs f0, lbl_8027ACC4(r2)
    li r3, 0x10
    stw r4, 0x10(r1)
    li r4, 0x800
    lfd f2, 0x8(r1)
    li r5, 0x1
    lfd f1, 0x10(r1)
    fsubs f2, f2, f3
    stfs f0, 0xaf8(r7)
    fsubs f0, f1, f3
    fmuls f1, f4, f2
    fmuls f0, f4, f0
    stfs f1, 0xaf0(r7)
    stfs f0, 0xaf4(r7)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r7)
    lwz r6, 0x10(r31)
    stw r6, 0x60(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x14
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80133184() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    li r6, -0x1
    stw r0, 0x24(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r30, 0x860(r3)
    lwz r3, 0x114(r4)
    lwz r5, 0x0(r5)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lfs f0, 0xc(r3)
    addi r4, r4, lbl_8022342C@l
    stfs f0, 0xae0(r4)
    lfs f0, 0x1c(r3)
    stfs f0, 0xae4(r4)
    lfs f0, 0x2c(r3)
    li r3, 0x0
    stfs f0, 0xae8(r4)
    bl fn_80062090
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    stfs f1, 0xae4(r3)
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8013321C
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r0, r0
    b lbl_8013322C
lbl_8013321C:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    subf r0, r3, r0
lbl_8013322C:
    lwz r5, 0x8(r31)
    lis r4, 0x4330
    xoris r0, r0, 0x8000
    lis r3, lbl_8022342C@ha
    slwi r5, r5, 4
    stw r4, 0x8(r1)
    subi r5, r5, 0x4000
    lfd f3, lbl_8027ACC8(r2)
    xoris r5, r5, 0x8000
    stw r0, 0x14(r1)
    lfs f4, lbl_8027ACD0(r2)
    addi r7, r3, lbl_8022342C@l
    stw r5, 0xc(r1)
    li r0, 0x7
    lfs f0, lbl_8027ACC4(r2)
    li r3, 0x10
    stw r4, 0x10(r1)
    li r4, 0x800
    lfd f2, 0x8(r1)
    li r5, 0x1
    lfd f1, 0x10(r1)
    fsubs f2, f2, f3
    stfs f0, 0xaf8(r7)
    fsubs f0, f1, f3
    fmuls f1, f4, f2
    fmuls f0, f4, f0
    stfs f1, 0xaf0(r7)
    stfs f0, 0xaf4(r7)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r7)
    lwz r6, 0x10(r31)
    stw r6, 0x60(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x14
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801332D0() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    li r6, -0x1
    stw r0, 0x24(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r30, 0x860(r3)
    lwz r3, 0x114(r4)
    lwz r5, 0x0(r5)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lfs f0, 0xc(r3)
    addi r4, r4, lbl_8022342C@l
    stfs f0, 0xae0(r4)
    lfs f0, 0x1c(r3)
    stfs f0, 0xae4(r4)
    lfs f0, 0x2c(r3)
    li r3, 0x0
    stfs f0, 0xae8(r4)
    bl fn_80062090
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    stfs f1, 0xae4(r3)
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80133368
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r0, r0
    b lbl_80133378
lbl_80133368:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    subf r0, r3, r0
lbl_80133378:
    lwz r5, 0x8(r31)
    lis r4, 0x4330
    xoris r0, r0, 0x8000
    lis r3, lbl_8022342C@ha
    slwi r5, r5, 4
    stw r4, 0x8(r1)
    subi r5, r5, 0x4000
    lfd f3, lbl_8027ACC8(r2)
    xoris r5, r5, 0x8000
    stw r0, 0x14(r1)
    lfs f4, lbl_8027ACD0(r2)
    addi r7, r3, lbl_8022342C@l
    stw r5, 0xc(r1)
    li r0, 0x6
    lfs f0, lbl_8027ACC4(r2)
    li r3, 0x10
    stw r4, 0x10(r1)
    li r4, 0x800
    lfd f2, 0x8(r1)
    li r5, 0x1
    lfd f1, 0x10(r1)
    fsubs f2, f2, f3
    stfs f0, 0xaf8(r7)
    fsubs f0, f1, f3
    fmuls f1, f4, f2
    fmuls f0, f4, f0
    stfs f1, 0xaf0(r7)
    stfs f0, 0xaf4(r7)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r7)
    lwz r6, 0x10(r31)
    stw r6, 0x60(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x14
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8013341C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x24(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r4, 0x860(r3)
    lwz r0, 0x0(r5)
    stw r0, 0x60(r3)
    lwz r3, 0x114(r4)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8013346C
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r4)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r0, r0
    b lbl_8013347C
lbl_8013346C:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r4)
    slwi r0, r0, 4
    subf r0, r3, r0
lbl_8013347C:
    lwz r5, 0x8(r31)
    lis r4, 0x4330
    xoris r0, r0, 0x8000
    lis r3, lbl_8022342C@ha
    slwi r5, r5, 4
    stw r4, 0x8(r1)
    subi r5, r5, 0x4000
    lfd f3, lbl_8027ACC8(r2)
    xoris r5, r5, 0x8000
    stw r0, 0x14(r1)
    lfs f4, lbl_8027ACC0(r2)
    addi r7, r3, lbl_8022342C@l
    stw r5, 0xc(r1)
    li r0, 0x5
    lfs f0, lbl_8027ACC4(r2)
    li r3, 0x10
    stw r4, 0x10(r1)
    li r4, 0x800
    lfd f2, 0x8(r1)
    li r5, 0x1
    lfd f1, 0x10(r1)
    fsubs f2, f2, f3
    stfs f0, 0xae8(r7)
    fsubs f0, f1, f3
    fmuls f1, f4, f2
    fmuls f0, f4, f0
    stfs f1, 0xae0(r7)
    stfs f0, 0xae4(r7)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r7)
    lwz r6, 0x10(r31)
    stw r6, 0x64(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x14
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8013351C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    li r6, -0x1
    stw r0, 0x24(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r30, 0x860(r3)
    lwz r3, 0x114(r4)
    lwz r5, 0x0(r5)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lfs f0, 0xc(r3)
    addi r4, r4, lbl_8022342C@l
    stfs f0, 0xae0(r4)
    lfs f0, 0x1c(r3)
    stfs f0, 0xae4(r4)
    lfs f0, 0x2c(r3)
    stfs f0, 0xae8(r4)
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_801335A0
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r0, r0
    b lbl_801335B0
lbl_801335A0:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    subf r0, r3, r0
lbl_801335B0:
    lwz r5, 0x8(r31)
    lis r4, 0x4330
    xoris r0, r0, 0x8000
    lis r3, lbl_8022342C@ha
    slwi r5, r5, 4
    stw r4, 0x8(r1)
    subi r5, r5, 0x4000
    lfd f3, lbl_8027ACC8(r2)
    xoris r5, r5, 0x8000
    stw r0, 0x14(r1)
    lfs f4, lbl_8027ACC0(r2)
    addi r6, r3, lbl_8022342C@l
    stw r5, 0xc(r1)
    li r0, 0x4
    lfs f0, lbl_8027ACC4(r2)
    li r3, 0x10
    stw r4, 0x10(r1)
    li r4, 0x800
    lfd f2, 0x8(r1)
    li r5, 0x1
    lfd f1, 0x10(r1)
    fsubs f2, f2, f3
    stfs f0, 0xaf8(r6)
    fsubs f0, f1, f3
    fmuls f1, f4, f2
    fmuls f0, f4, f0
    stfs f1, 0xaf0(r6)
    stfs f0, 0xaf4(r6)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x10
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void tsunade_confusion_logic() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, 0x2a4(r4)
    cmpwi r0, 0x0
    bne lbl_801336C4
    lis r7, lbl_8022342C@ha
    lfs f1, lbl_8027ACD4(r2)
    addi r9, r7, lbl_8022342C@l
    lfs f0, lbl_8027ACC4(r2)
    li r8, 0x0
    li r7, 0x400
    stw r4, 0x860(r9)
    li r0, 0x2
    li r4, 0x800
    stw r5, 0x60(r9)
    li r5, 0x1
    stw r8, 0x64(r9)
    stw r7, 0x68(r9)
    stfs f1, 0x460(r9)
    stw r6, 0x6c(r9)
    stfs f0, 0xae0(r9)
    stfs f0, 0xae4(r9)
    stfs f0, 0xae8(r9)
    lwz r6, 0x4(r3)
    li r3, 0x10
    addi r6, r6, 0x1
    stw r0, 0x58(r9)
    stw r6, 0x54(r9)
    bl TskSendMsgTOT
lbl_801336C4:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801336D4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    lfs f0, lbl_8027ACD4(r2)
    stw r0, 0x14(r1)
    addi r7, r3, lbl_8022342C@l
    li r0, 0x1
    li r3, 0x10
    stw r31, 0xc(r1)
    mr r31, r5
    li r5, 0x1
    stw r4, 0x860(r7)
    li r4, 0x800
    stfs f0, 0x460(r7)
    lwz r6, 0x0(r31)
    stw r6, 0x60(r7)
    lwz r6, 0x4(r31)
    stw r6, 0x64(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x8
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8013373C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r6, -0x1
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    stw r30, 0x8(r1)
    mr r30, r4
    lwz r3, 0x114(r4)
    lwz r5, 0x0(r5)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    li r0, 0x0
    addi r6, r4, lbl_8022342C@l
    li r4, 0x800
    stw r3, 0x864(r6)
    li r3, 0x10
    li r5, 0x1
    stw r30, 0x860(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x4
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801337B0() {
    nofralloc
    blr
}

asm void fn_801337B4() {
    nofralloc
    blr
}

asm void fn_801337B8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    mr r5, r4
    li r6, -0x1
    stw r0, 0x24(r1)
    stfd f31, 0x18(r1)
    fmr f31, f1
    stw r31, 0x14(r1)
    mr r31, r3
    lwz r3, 0x114(r3)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    li r0, 0x2
    addi r7, r4, lbl_8022342C@l
    li r4, 0x800
    stw r3, 0x864(r7)
    li r3, 0x10
    li r5, 0x1
    stfs f31, 0xaf0(r7)
    stfs f31, 0xaf4(r7)
    stfs f31, 0xaf8(r7)
    stw r31, 0x860(r7)
    lwz r6, 0x4(r31)
    addi r6, r6, 0x1
    stw r0, 0x58(r7)
    stw r6, 0x54(r7)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    lfd f31, 0x18(r1)
    lwz r31, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80133840() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r6, -0x1
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    stw r30, 0x8(r1)
    mr r30, r4
    lwz r3, 0x114(r4)
    lwz r5, 0x0(r5)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    li r0, 0x2
    addi r6, r4, lbl_8022342C@l
    li r4, 0x800
    stw r3, 0x864(r6)
    li r3, 0x10
    li r5, 0x1
    lfs f0, 0x4(r31)
    stfs f0, 0xaf0(r6)
    stfs f0, 0xaf4(r6)
    stfs f0, 0xaf8(r6)
    stw r30, 0x860(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x8
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801338C4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r6, r3, lbl_8022342C@l
    li r0, 0x1
    li r3, 0x10
    stw r31, 0xc(r1)
    mr r31, r5
    li r5, 0x1
    stw r4, 0x860(r6)
    li r4, 0x800
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80133914() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stmw r27, 0x8c(r1)
    mr r29, r4
    mr r30, r5
    lwz r31, 0x954(r4)
    cmplwi r31, 0x0
    bne lbl_8013393C
    lwz r31, 0x40(r29)
lbl_8013393C:
    addi r3, r1, 0x44
    bl PSMTXIdentity
    lfs f1, 0x10(r30)
    addi r3, r1, 0x14
    fmr f2, f1
    stfs f1, 0x8(r1)
    fmr f3, f1
    stfs f1, 0xc(r1)
    stfs f1, 0x10(r1)
    bl PSMTXScale
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lfs f1, lbl_8027ACD8(r2)
    addi r3, r1, 0x14
    lfs f0, 0xc(r30)
    li r4, 0x5a
    lwz r5, 0x4(r30)
    fmuls f0, f1, f0
    lwz r0, 0x8(r30)
    slwi r28, r5, 4
    lwz r6, lbl_8027703C(r13)
    slwi r0, r0, 4
    fctiwz f0, f0
    subfic r27, r0, 0x4000
    stfd f0, 0x78(r1)
    lwz r5, 0x7c(r1)
    addi r0, r5, 0x2
    srawi r5, r0, 2
    addi r0, r5, 0x1000
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    addi r0, r27, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x58
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    addi r0, r28, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r5, r0, 2
    addi r3, r1, 0x14
    addi r0, r5, 0x1000
    li r4, 0x59
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lwz r3, 0x114(r31)
    li r6, -0x1
    lwz r5, 0x0(r30)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lfs f1, 0xc(r3)
    lfs f2, 0x1c(r3)
    lfs f3, 0x2c(r3)
    addi r3, r1, 0x14
    stfs f1, 0x8(r1)
    stfs f2, 0xc(r1)
    stfs f3, 0x10(r1)
    bl PSMTXTrans
    addi r4, r1, 0x44
    addi r3, r1, 0x14
    mr r5, r4
    bl PSMTXConcat
    lis r4, lbl_8022342C@ha
    addi r3, r1, 0x44
    addi r4, r4, lbl_8022342C@l
    addi r28, r4, 0x960
    mr r4, r28
    bl PSMTXCopy
    lis r3, lbl_8022342C@ha
    li r0, 0x0
    addi r6, r3, lbl_8022342C@l
    li r3, 0x10
    stw r28, 0x868(r6)
    li r4, 0x800
    li r5, 0x1
    stw r29, 0x860(r6)
    stw r31, 0x864(r6)
    stw r0, 0x58(r6)
    bl TskSendMsgTOT
    addi r3, r30, 0x14
    lmw r27, 0x8c(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_80133AF4() {
    nofralloc
    blr
}

asm void fn_80133AF8() {
    nofralloc
    blr
}

#else
/* RKO (12/10/26 14:44) — T5.61: C del port de code_80129894.c, escrito desde el asm. De momento:
 *  - entradas de carga (lbl_802135C8) y liberación (lbl_80213670) por personaje: las de 0xA (call_zz_8012d1d4_/
 *    call_zz_8012d190_) crean y liberan el pool lbl_8027740C de 2 × 0x54 B (fn_8012D1D4/fn_8012D190); las de 0x19
 *    (call_zz_80128e78_2/call_zz_80128e34_2), el pool lbl_80277404 de code_80124ec4.c; las de 0x1B, 0x1A, 0x1D y 6 son
 *    vacías (blr);
 *  - fn_80132790: evento de escena 0 con posición, ángulos y un giro al azar (lo llama 6 veces el proyectil de
 *    fn_801430E8, code_80133afc.c);
 *  - fn_8013373C, manejador de lbl_80212868 (eventos de escena del 0x2A/00): matriz del hueco pc[0] y evento 0.
 * GameState (lbl_8022342C): +0x54 contador, +0x58 id del evento, +0x460/+0x464 parámetros, +0x860 personaje, +0x864
 * matriz, +0xAE0-+0xAE8 posición, +0xAF0-+0xAF8 ángulos. */
#include "game/slib.h"
#include "guest/ppcfp.h"

struct _SEQ_T;
extern u8 lbl_8022342C[];        /* GameState */
extern gs32 lbl_80277408;        /* 1 = el pool lbl_8027740C está creado */
extern gu32 lbl_8027740C;        /* pool de 2 × 0x54 B (fn_8012D1D4) */
extern const gf32 lbl_8027AC78;  /* 360/65536 */
extern const gf32 lbl_8027AC7C;  /* 0.0 */
extern const gf64 lbl_8027AC90;  /* -40.0 */
extern const gf64 lbl_8027AC98;  /* 10.0 */
extern const gf64 lbl_8027ACA0;  /* 65536.0 */

void* fn_80014FBC(int count, u32 size); /* tsk.c */
int TskSendMsgTOT(int prio, int msg, int cnt);
u32 HSD_Rand(void);
void* fn_80114B0C(void* ap, void* mp, s32 i, s32 alt); /* code_8010a6ac.c: matriz del hueco i */
void fn_80128E34(void);     /* code_80124ec4.c */
void fn_80128E78(void);     /* code_80124ec4.c */

void fn_8012D190(void);
void fn_8012D1D4(void);
void call_zz_8012d190_(void);
void call_zz_8012d1d4_(void);
void fn_801322F8(void);
void fn_801322FC(void);
void fn_80132790(void* b, const void* pos, s32 a, s32 c, f32 f);
void fn_801328CC(void);
void fn_801328D0(void);
void call_zz_80128e34_2(void);
void call_zz_80128e78_2(void);
unsigned int* fn_8013373C(struct _SEQ_T* seq, void* b, unsigned int* pc);
void fn_801337B0(void);
void fn_801337B4(void);
void fn_80133AF4(void);
void fn_80133AF8(void);

#define W32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define S32(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define F32(p, o) (((gf32*)((u8*)(p) + (o)))->v)
#define PC(i)     (((gu32*)pc)[i].v)

/* pool de 2 × 0x54 B en lbl_8027740C: liberarlo si está (marca 1) / crearlo si no (marca 0); cmpwi con signo */
void fn_8012D190(void) {
    if (lbl_80277408.v == 1) {
        SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, lbl_8027740C.v));
        lbl_8027740C.v = 0;
        lbl_80277408.v = 0;
    }
}

void fn_8012D1D4(void) {
    if (lbl_80277408.v == 0) {
        lbl_8027740C.v = GADDR(fn_80014FBC(2, 0x54));
        lbl_80277408.v = 1;
    }
}

/* 0xA */
void call_zz_8012d190_(void) {
    fn_8012D190();
}

void call_zz_8012d1d4_(void) {
    fn_8012D1D4();
}

/* 0x1B: entradas vacías (blr) */
void fn_801322F8(void) {
}

void fn_801322FC(void) {
}

/* evento de escena 0 del personaje b: b en GameState +0x860, pos[0..2] en +0xAE0-+0xAE8 (copiada como float), ángulos
 * K·(0x4000 - c) en +0xAF0 y K·r en +0xAF4 (r = -(+0x1B0 de b + a) con el bit 0x4 del +0x0 del +0x114 de b y a - +0x1B0
 * sin él; enteros → float con signo, K = 360/65536), +0xAF8 = 0, f en +0x460, en +0x464 un giro al azar -40 + 10·rand
 * /65536 (en doble, con el entero con signo; frsp al final), evento 0 en +0x58 y el +0x4 de b + 1 en +0x54; mensaje
 * 0x800 a las tareas de prioridad 0x10, una vez */
void fn_80132790(void* b, const void* pos, s32 a, s32 c, f32 f) {
    u8* g = lbl_8022342C;
    s32 r;

    W32(g, 0x860) = GADDR(b);
    F32(g, 0xAE0) = F32(pos, 0x0);
    F32(g, 0xAE4) = F32(pos, 0x4);
    F32(g, 0xAE8) = F32(pos, 0x8);
    if (W32(DP(u8, W32(b, 0x114)), 0x0) & 4) {
        r = (s32)(0u - ((u32)S32(b, 0x1B0) + (u32)a));
    } else {
        r = (s32)((u32)a - (u32)S32(b, 0x1B0));
    }
    F32(g, 0xAF8) = lbl_8027AC7C.v;
    F32(g, 0xAF0) = PPC_FMULS(lbl_8027AC78.v, (f32)(s32)(0x4000u - (u32)c));
    F32(g, 0x460) = f;
    F32(g, 0xAF4) = PPC_FMULS(lbl_8027AC78.v, (f32)r);
    F32(g, 0x464) = PPC_FRSP(lbl_8027AC90.v + (lbl_8027AC98.v * (f64)(s32)HSD_Rand()) / lbl_8027ACA0.v);
    S32(g, 0x58) = 0;
    W32(g, 0x54) = W32(b, 0x4) + 1;
    TskSendMsgTOT(0x10, 0x800, 1);
}

/* 0x1A */
void fn_801328CC(void) {
}

void fn_801328D0(void) {
}

/* 0x19: liberar / crear el pool lbl_80277404 */
void call_zz_80128e34_2(void) {
    fn_80128E34();
}

void call_zz_80128e78_2(void) {
    fn_80128E78();
}

/* manejador de lbl_80212868: matriz del hueco pc[0] del personaje b (fn_80114B0C con su +0x114 y el +0x3C de este, sin
 * alternativa; en crudo) en GameState +0x864, b en +0x860 y evento 0 en +0x58; mensaje 0x800 a las tareas de
 * prioridad 0x10, una vez. Sigue en pc + 1. */
unsigned int* fn_8013373C(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* a = DP(u8, W32(b, 0x114));
    u32 m;

    (void)seq;
    m = GA_RAW(fn_80114B0C(a, DP(void, W32(a, 0x3C)), (s32)PC(0), -1));
    W32(lbl_8022342C, 0x864) = m;
    W32(lbl_8022342C, 0x860) = GADDR(b);
    S32(lbl_8022342C, 0x58) = 0;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 1;
}

/* 0x1D: entradas vacías (blr) */
void fn_801337B0(void) {
}

void fn_801337B4(void) {
}

/* 6 */
void fn_80133AF4(void) {
}

void fn_80133AF8(void) {
}
#undef W32
#undef S32
#undef F32
#undef PC
/* RKO (12/10/26 15:05) — T5.61: manejadores de lbl_80212868 (eventos de escena del 0x2A/00, despachados por fn_800E9518 con
 * (seq, b, pc); devuelven el pc) de esta TU con las dos formas más comunes, desde el asm: sin operandos (b en GameState
 * +0x860, el evento en +0x58 y mensaje 0x800 a las tareas de prioridad 0x10, una vez; devuelven el mismo pc) y con la
 * matriz del hueco pc[0] del personaje b (fn_80114B0C con su +0x114 y el +0x3C de este, sin alternativa; en crudo) en
 * +0x864, antes de lo mismo; siguen en pc + 1. Aún no los alcanza la ejecución larga: así no repiten el evento cada
 * pasada cuando lleguen (T5.56). */
struct _SEQ_T;
int TskSendMsgTOT(int prio, int msg, int cnt);
void* fn_80114B0C(void* ap, void* mp, s32 i, s32 alt); /* code_8010a6ac.c: matriz del hueco i */

static unsigned int* scene_ev0_80129894(void* b, unsigned int* pc, s32 k) {
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    ((gs32*)(lbl_8022342C + 0x58))->v = k;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc;
}

unsigned int* fn_80132740(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80132740(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_ev0_80129894(b, pc, 1);
}

unsigned int* fn_801338C4(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_801338C4(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_ev0_80129894(b, pc, 1);
}

/* RKO (25/10/26 08:44) — T7.12: fn_801326DC, desde el asm (era stub; la encontró el usuario jugando: con Temari, la técnica final 403 que
 * sigue a 5X cuando no conecta se quedaba para siempre en este manejador, porque el stub devuelve NULL y la VM repite la
 * instrucción; ningún escenario la alcanzaba). Como fn_80132740, pero con el evento 2 y, en GameState +0x864, el +0x954 del
 * personaje o, si vale 0, su +0x40 (en crudo); mensaje 0x800 a las tareas de prioridad 0x10, una vez; devuelve pc tal cual. */
unsigned int* fn_801326DC(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_801326DC(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 v = ((gu32*)((u8*)b + 0x954))->v;

    (void)seq;
    if (v == 0) v = ((gu32*)((u8*)b + 0x40))->v;
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    ((gu32*)(lbl_8022342C + 0x864))->v = v;
    ((gs32*)(lbl_8022342C + 0x58))->v = 2;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc;
}

/* RKO (12/10/26 15:14) — T5.61: manejadores de lbl_80212868 de la tercera forma, desde el asm: matriz del hueco pc[0] (como
 * arriba) en GameState +0x864, el float pc[1] (copiado con lfs/stfs) en los tres ángulos +0xAF0/+0xAF4/+0xAF8, b en
 * +0x860 y el evento en +0x58; mensaje 0x800 a las tareas de prioridad 0x10, una vez. Siguen en pc + 2. */
struct _SEQ_T;
int TskSendMsgTOT(int prio, int msg, int cnt);
void* fn_80114B0C(void* ap, void* mp, s32 i, s32 alt); /* code_8010a6ac.c: matriz del hueco i */

static unsigned int* scene_evm2_80129894(void* b, unsigned int* pc, s32 k) {
    u8* a = DP(u8, ((gu32*)((u8*)b + 0x114))->v);
    u32 m;
    f32 f;

    m = GA_RAW(fn_80114B0C(a, DP(void, ((gu32*)(a + 0x3C))->v), (s32)((gu32*)pc)[0].v, -1));
    ((gu32*)(lbl_8022342C + 0x864))->v = m;
    f = ((gf32*)pc)[1].v;
    ((gf32*)(lbl_8022342C + 0xAF0))->v = f;
    ((gf32*)(lbl_8022342C + 0xAF4))->v = f;
    ((gf32*)(lbl_8022342C + 0xAF8))->v = f;
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    ((gs32*)(lbl_8022342C + 0x58))->v = k;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 2;
}

unsigned int* fn_80133840(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80133840(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_evm2_80129894(b, pc, 2);
}

/* RKO (12/10/26 22:05) — T5.63: fn_80133914 (757 llamadas como stub), desde el asm: manejador de lbl_80212868 (evento de
 * escena 0 con matriz). o = b+0x954 (o b+0x40 si es 0). Matriz = traslación del hueco pc[0] de o (fn_80114B0C con su
 * +0x114 y el +0x3C de este, sin alternativa) · giro Y (pc[1]·16) · giro X (0x4000 − pc[2]·16) · giro Z (fctiwz de
 * 65536/360 · el float pc[3]) · escala uniforme (el float pc[4]); ángulos con la tabla de senos (0x10000 por vuelta,
 * releída antes de cada giro). La copia en GameState +0x960 y deja +0x868 = su dirección, +0x860 = b, +0x864 = o y el
 * evento 0 en +0x58; mensaje 0x800 a las tareas de prioridad 0x10, una vez. Sigue en pc + 5. */
extern gu32 lbl_8027703C;        /* tabla de senos (f32, 0x4000 por vuelta; coseno = +0x1000) */
extern const gf32 lbl_8027ACD8;  /* 182.04445 (65536/360) */
void PSMTXIdentity(f32* m);
void PSMTXScale(f32* m, f32 x, f32 y, f32 z);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void PSMTXRotTrig(f32* m, char axis, f32 sinA, f32 cosA);
void PSMTXTrans(f32* m, f32 x, f32 y, f32 z);
void PSMTXCopy(const f32* src, f32* dst);
#define EV_U32(a) (DP(gu32, (a))->v)
#define EV_F32(a) (DP(gf32, (a))->v)
/* seno y coseno de la tabla t para el ángulo a: índice ((a + 2) >> 2 con signo) · 4, 16 bits */
#define EV_SIN(t, a) EV_F32((t) + (((u32)((s32)((u32)(a) + 2u) >> 2) << 2) & 0xFFFC))
#define EV_COS(t, a) EV_F32((t) + ((((u32)((s32)((u32)(a) + 2u) >> 2) + 0x1000u) << 2) & 0xFFFC))
unsigned int* fn_80133914(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_80133914(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* g = lbl_8022342C;
    u32 o = ((gu32*)((u8*)b + 0x954))->v;
    f32 m44[12], m14[12];
    f32 s;
    u32 ax, ay, az, tb, a, m;

    (void)seq;
    if (o == 0) o = ((gu32*)((u8*)b + 0x40))->v;
    PSMTXIdentity(m44);
    s = ((gf32*)pc)[4].v;
    PSMTXScale(m14, s, s, s);
    PSMTXConcat(m14, m44, m44);
    az = (u32)PPC_FCTIWZ(PPC_FMULS(lbl_8027ACD8.v, ((gf32*)pc)[3].v));
    ay = ((gu32*)pc)[1].v << 4;
    ax = 0x4000u - (((gu32*)pc)[2].v << 4);
    tb = lbl_8027703C.v;
    PSMTXRotTrig(m14, 0x5A, EV_SIN(tb, az), EV_COS(tb, az));
    PSMTXConcat(m14, m44, m44);
    tb = lbl_8027703C.v;
    PSMTXRotTrig(m14, 0x58, EV_SIN(tb, ax), EV_COS(tb, ax));
    PSMTXConcat(m14, m44, m44);
    tb = lbl_8027703C.v;
    PSMTXRotTrig(m14, 0x59, EV_SIN(tb, ay), EV_COS(tb, ay));
    PSMTXConcat(m14, m44, m44);
    a = EV_U32(o + 0x114);
    m = GADDR(fn_80114B0C(DP(void, a), DP(void, EV_U32(a + 0x3C)), (s32)((gu32*)pc)[0].v, -1));
    PSMTXTrans(m14, EV_F32(m + 0xC), EV_F32(m + 0x1C), EV_F32(m + 0x2C));
    PSMTXConcat(m14, m44, m44);
    PSMTXCopy(m44, (f32*)(g + 0x960));
    ((gu32*)(g + 0x868))->v = GADDR(g + 0x960);
    ((gu32*)(g + 0x860))->v = GADDR(b);
    ((gu32*)(g + 0x864))->v = o;
    ((gs32*)(g + 0x58))->v = 0;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 5;
}

/* RKO (12/10/26 23:20) — T5.63: fn_801323D8 (72 llamadas como stub en la ejecución larga en cuanto fn_80133914 tuvo C),
 * desde el asm: manejador de lbl_80212868 (evento de escena 4 con posición del hueco y desplazamiento girado). b en
 * GameState +0x860; posición +0xAE0..0xAE8 = traslación del hueco pc[0] de b (fn_80114B0C con su +0x114 y el +0x3C de
 * este, sin alternativa); r = -(b+0x1B0 + pc[1]·16) si el +0x0 del +0x114 de b tiene el bit 4, y si no pc[1]·16 −
 * b+0x1B0; +0xAF8 = 0, +0xAF0 = K·(pc[2]·16 − 0x4000) y +0xAF4 = K·r (K = 360/65536, enteros con signo), el float pc[3]
 * en +0x460 y la palabra pc[4] en +0x60; la posición se desplaza (pc[5], pc[6], pc[7]) con x/z girados por r (fmadds) y
 * evento 4 en +0x58; mensaje 0x800 a las tareas de prioridad 0x10, una vez. Sigue en pc + 8. */
extern const gf32 lbl_8027AC78;  /* 360/65536 */
extern const gf32 lbl_8027AC7C;  /* 0.0 */
unsigned int* fn_801323D8(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_801323D8(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* g = lbl_8022342C;
    u32 a, m, r, x, tb, p1;
    f32 s, c, p5, p7;

    (void)seq;
    ((gu32*)(g + 0x860))->v = GADDR(b);
    a = ((gu32*)((u8*)b + 0x114))->v;
    m = GADDR(fn_80114B0C(DP(void, a), DP(void, EV_U32(a + 0x3C)), (s32)((gu32*)pc)[0].v, -1));
    ((gf32*)(g + 0xAE0))->v = EV_F32(m + 0xC);
    ((gf32*)(g + 0xAE4))->v = EV_F32(m + 0x1C);
    ((gf32*)(g + 0xAE8))->v = EV_F32(m + 0x2C);
    p1 = ((gu32*)pc)[1].v << 4;
    if (EV_U32(((gu32*)((u8*)b + 0x114))->v) & 4) {
        r = 0u - (((gu32*)((u8*)b + 0x1B0))->v + p1);
    } else {
        r = p1 - ((gu32*)((u8*)b + 0x1B0))->v;
    }
    x = (((gu32*)pc)[2].v << 4) - 0x4000u;
    ((gf32*)(g + 0xAF8))->v = lbl_8027AC7C.v;
    ((gf32*)(g + 0xAF0))->v = PPC_FMULS(lbl_8027AC78.v, (f32)(s32)x);
    ((gf32*)(g + 0xAF4))->v = PPC_FMULS(lbl_8027AC78.v, (f32)(s32)r);
    ((gf32*)(g + 0x460))->v = ((gf32*)pc)[3].v;
    ((gu32*)(g + 0x60))->v = ((gu32*)pc)[4].v;
    tb = lbl_8027703C.v;
    s = EV_SIN(tb, r);
    p7 = ((gf32*)pc)[7].v;
    c = EV_COS(tb, r);
    p5 = ((gf32*)pc)[5].v;
    ((gf32*)(g + 0xAE0))->v = PPC_FADDS(((gf32*)(g + 0xAE0))->v, PPC_FMADDS(p5, c, PPC_FMULS(p7, s)));
    ((gf32*)(g + 0xAE8))->v = PPC_FADDS(((gf32*)(g + 0xAE8))->v, PPC_FMADDS(p5, -s, PPC_FMULS(p7, c)));
    ((gs32*)(g + 0x58))->v = 4;
    ((gf32*)(g + 0xAE4))->v = PPC_FADDS(((gf32*)(g + 0xAE4))->v, ((gf32*)pc)[6].v);
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 8;
}
#undef EV_U32
#undef EV_F32
#undef EV_SIN
#undef EV_COS

/* RKO (14/10/26 19:51) — T5.64 (proyectiles, bloque para empalmar en code_80129894.c antes del #endif final):
 * fn_8013341C, desde el asm: manejador de lbl_80212868 (evento de escena 5 del 0x2A/00). Salió con 966 llamadas como
 * stub en la ejecución larga del árbol privado con los manejadores de proyectil de T5.64 (la partida cambia de camino);
 * en stub devolvía NULL y el hilo repetía el evento cada frame. b en GameState +0x860 y pc[0] en +0x60; r = -(b+0x1B0 +
 * pc[1]·16) si el +0x0 del +0x114 de b tiene el bit 4, y si no pc[1]·16 - b+0x1B0; +0xAE8 = 0, +0xAE0 = K·(pc[2]·16 -
 * 0x4000) y +0xAE4 = K·r (K = 2π/65536, enteros con signo), el float pc[3] en +0x460 y la palabra pc[4] en +0x64;
 * evento 5 en +0x58 y mensaje 0x800 a las tareas de prioridad 0x10, una vez. Sigue en pc + 5. */
extern const gf32 lbl_8027ACC0;  /* 2π/65536 */
extern const gf32 lbl_8027ACC4;  /* 0.0 */
unsigned int* fn_8013341C(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_8013341C(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* g = lbl_8022342C;
    u32 r, x, p1;

    (void)seq;
    ((gu32*)(g + 0x860))->v = GADDR(b);
    ((gu32*)(g + 0x60))->v = ((gu32*)pc)[0].v;
    p1 = ((gu32*)pc)[1].v << 4;
    if (DP(gu32, ((gu32*)((u8*)b + 0x114))->v)->v & 4) {
        r = 0u - (((gu32*)((u8*)b + 0x1B0))->v + p1);
    } else {
        r = p1 - ((gu32*)((u8*)b + 0x1B0))->v;
    }
    x = (((gu32*)pc)[2].v << 4) - 0x4000u;
    ((gf32*)(g + 0xAE8))->v = lbl_8027ACC4.v;
    ((gf32*)(g + 0xAE0))->v = PPC_FMULS(lbl_8027ACC0.v, (f32)(s32)x);
    ((gf32*)(g + 0xAE4))->v = PPC_FMULS(lbl_8027ACC0.v, (f32)(s32)r);
    ((gf32*)(g + 0x460))->v = ((gf32*)pc)[3].v;
    ((gu32*)(g + 0x64))->v = ((gu32*)pc)[4].v;
    ((gs32*)(g + 0x58))->v = 5;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 5;
}

/* RKO (14/10/26 19:54) — T5.64 (proyectiles, bloque para empalmar en code_80129894.c antes del #endif final, detrás de
 * fn_8013341C): fn_80132E9C, desde el asm: manejador de lbl_80212868 (evento de escena 9 del 0x2A/00), gemelo de
 * fn_801323D8 (evento 4) con su propia constante. Salió con 957 llamadas como stub en la ejecución larga del árbol
 * privado en cuanto fn_8013341C tuvo C. b en GameState +0x860; posición +0xAE0..0xAE8 = traslación del hueco pc[0] de b
 * (fn_80114B0C con su +0x114 y el +0x3C de este, sin alternativa); r = -(b+0x1B0 + pc[1]·16) si el +0x0 del +0x114 de b
 * tiene el bit 4, y si no pc[1]·16 - b+0x1B0; +0xAF8 = 0, +0xAF0 = K·(pc[2]·16 - 0x4000) y +0xAF4 = K·r (K = 360/65536,
 * enteros con signo), el float pc[3] en +0x460 y la palabra pc[4] en +0x60; la posición se desplaza (pc[5], pc[6],
 * pc[7]) con x/z girados por r (fmadds) y evento 9 en +0x58; mensaje 0x800 a las tareas de prioridad 0x10, una vez.
 * Sigue en pc + 8. */
extern const gf32 lbl_8027ACD0;  /* 360/65536 */
unsigned int* fn_80132E9C(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_80132E9C(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* g = lbl_8022342C;
    u32 a, m, r, x, tb, p1, st;
    f32 s, c, p5, p7;

    (void)seq;
    ((gu32*)(g + 0x860))->v = GADDR(b);
    a = ((gu32*)((u8*)b + 0x114))->v;
    m = GADDR(fn_80114B0C(DP(void, a), DP(void, DP(gu32, a + 0x3C)->v), (s32)((gu32*)pc)[0].v, -1));
    ((gf32*)(g + 0xAE0))->v = DP(gf32, m + 0xC)->v;
    ((gf32*)(g + 0xAE4))->v = DP(gf32, m + 0x1C)->v;
    ((gf32*)(g + 0xAE8))->v = DP(gf32, m + 0x2C)->v;
    p1 = ((gu32*)pc)[1].v << 4;
    if (DP(gu32, ((gu32*)((u8*)b + 0x114))->v)->v & 4) {
        r = 0u - (((gu32*)((u8*)b + 0x1B0))->v + p1);
    } else {
        r = p1 - ((gu32*)((u8*)b + 0x1B0))->v;
    }
    x = (((gu32*)pc)[2].v << 4) - 0x4000u;
    ((gf32*)(g + 0xAF8))->v = lbl_8027ACC4.v;
    ((gf32*)(g + 0xAF0))->v = PPC_FMULS(lbl_8027ACD0.v, (f32)(s32)x);
    ((gf32*)(g + 0xAF4))->v = PPC_FMULS(lbl_8027ACD0.v, (f32)(s32)r);
    ((gf32*)(g + 0x460))->v = ((gf32*)pc)[3].v;
    ((gu32*)(g + 0x60))->v = ((gu32*)pc)[4].v;
    /* seno y coseno de r: índice (r + 2) >> 2 con signo, rlwinm 2,16,29 */
    tb = lbl_8027703C.v;
    st = (u32)((s32)(r + 2u) >> 2);
    s = DP(gf32, tb + ((st << 2) & 0xFFFC))->v;
    p7 = ((gf32*)pc)[7].v;
    c = DP(gf32, tb + (((st + 0x1000u) << 2) & 0xFFFC))->v;
    p5 = ((gf32*)pc)[5].v;
    ((gf32*)(g + 0xAE0))->v = PPC_FADDS(((gf32*)(g + 0xAE0))->v, PPC_FMADDS(p5, c, PPC_FMULS(p7, s)));
    ((gf32*)(g + 0xAE8))->v = PPC_FADDS(((gf32*)(g + 0xAE8))->v, PPC_FMADDS(p5, -s, PPC_FMULS(p7, c)));
    ((gs32*)(g + 0x58))->v = 9;
    ((gf32*)(g + 0xAE4))->v = PPC_FADDS(((gf32*)(g + 0xAE4))->v, ((gf32*)pc)[6].v);
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 8;
}

/* RKO (14/10/26 19:58) — T5.64 (proyectiles, bloque para empalmar en code_80129894.c antes del #endif final, detrás de
 * fn_80132E9C): fn_801332D0, desde el asm: manejador de lbl_80212868 (evento de escena 6 del 0x2A/00). Salió con 847
 * llamadas como stub en la ejecución larga del árbol privado en cuanto fn_80132E9C tuvo C. b en GameState +0x860;
 * posición +0xAE0..0xAE8 = traslación del hueco pc[0] de b (fn_80114B0C con su +0x114 y el +0x3C de este, sin
 * alternativa) con la y del suelo (fn_80062090); r = -(b+0x1B0 + pc[1]·16) si el +0x0 del +0x114 de b tiene el bit 4, y
 * si no pc[1]·16 - b+0x1B0; +0xAF8 = 0, +0xAF0 = K·(pc[2]·16 - 0x4000) y +0xAF4 = K·r (K = 360/65536, enteros con
 * signo), el float pc[3] en +0x460, la palabra pc[4] en +0x60 y evento 6 en +0x58; mensaje 0x800 a las tareas de
 * prioridad 0x10, una vez. Sigue en pc + 5. */
f32 fn_80062090(void);           /* stage.c: y del suelo */
unsigned int* fn_801332D0(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_801332D0(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* g = lbl_8022342C;
    u32 a, m, r, x, p1;

    (void)seq;
    ((gu32*)(g + 0x860))->v = GADDR(b);
    a = ((gu32*)((u8*)b + 0x114))->v;
    m = GADDR(fn_80114B0C(DP(void, a), DP(void, DP(gu32, a + 0x3C)->v), (s32)((gu32*)pc)[0].v, -1));
    ((gf32*)(g + 0xAE0))->v = DP(gf32, m + 0xC)->v;
    ((gf32*)(g + 0xAE4))->v = DP(gf32, m + 0x1C)->v;
    ((gf32*)(g + 0xAE8))->v = DP(gf32, m + 0x2C)->v;
    ((gf32*)(g + 0xAE4))->v = fn_80062090();
    p1 = ((gu32*)pc)[1].v << 4;
    if (DP(gu32, ((gu32*)((u8*)b + 0x114))->v)->v & 4) {
        r = 0u - (((gu32*)((u8*)b + 0x1B0))->v + p1);
    } else {
        r = p1 - ((gu32*)((u8*)b + 0x1B0))->v;
    }
    x = (((gu32*)pc)[2].v << 4) - 0x4000u;
    ((gf32*)(g + 0xAF8))->v = lbl_8027ACC4.v;
    ((gf32*)(g + 0xAF0))->v = PPC_FMULS(lbl_8027ACD0.v, (f32)(s32)x);
    ((gf32*)(g + 0xAF4))->v = PPC_FMULS(lbl_8027ACD0.v, (f32)(s32)r);
    ((gf32*)(g + 0x460))->v = ((gf32*)pc)[3].v;
    ((gu32*)(g + 0x60))->v = ((gu32*)pc)[4].v;
    ((gs32*)(g + 0x58))->v = 6;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 5;
}

/* RKO (15/10/26 20:19) — T5.66: dos efectos de partículas por mensajes que crea la VM de seq6.c (fn_8012CEEC: 1
 * llamada como stub en la ejecución larga; fn_80131D18: 3), con su tarea, su liberador, su dibujo y los ayudantes
 * pequeños, desde el asm. Los dos siguen el patrón de fn_8011CECC/fn_8011AAB8 (code_80115dbc.c): GObj 0x8000 (p_link
 * 0x1E; dibujo en gx_link 0x19 con prioridad 0xFF; datos de usuario T con el liberador), listas con centinela de 0xC
 * B (+0x0 dueño, 1 en el centinela; +0x4 siguiente; +0x8 anterior) que se recorren hacia atrás desde el anterior del
 * centinela, nodos en un solo bloque de M_Alloc_Full y estados 0 → 0xF8 (en espera), 1 activo, 0xF0 → 0xF1 → borrar
 * el GObj (su liberador hace SLIB_M_Free de los nodos y TskFree de T) y -1.
 *  - fn_8012CEEC(c, d) (sin el 8 de MenuCursor+0x4 o sin personaje, NULL): fichero lbl_80213A48[1] con c+0x1C = 3,
 *    [2] con 0xA y [0] si no (0x808); T de 0x54 B del pool lbl_8027740C (fn_80014F24, prioridad 0x10, tarea
 *    fn_8012CC1C); dibujo fn_8012A98C y liberador fn_80129894. T: +0x0 flags (d+0x0), +0x4 estado, +0x8 GObj, +0xC
 *    c, +0x14 fichero, +0x18 id 0x47F, +0x1C c+0x4 + 1, +0x20 nº de nodos (d+0x4), +0x24/+0x28 (d+0x8, d+0xC, como
 *    mínimo 4) entradas de 0xC B que cuelgan de cada nodo (+0x54 y +0x58), +0x2C nodos (de 0x16C B más las entradas),
 *    centinelas +0x30 (todos, enlace +0x0), +0x3C (activos, enlace +0xC) y +0x48 (libres, enlace +0x18).
 *  - fn_8012CC1C(T, msg): 1 → 0xF0 y 1; 0x800 con el id 0x3E9: con el 0x200 de los flags, fn_8012CA84 y 0xF8 (0), y
 *    si no 0xF0 (1); 0x800 para este efecto (GameState +0x54 = T+0x1C y +0x58 = T+0x18): GameState +0x64 = 0 →
 *    fn_8012BB74(T, GameState +0x864) da 1 (activo) o 0xF0; 3 → fn_8012BB20(T, +0x864); los dos con recibido. Sin
 *    mensaje y fuera de 0xF0/0xF1: en pausa (lbl_80222FB0, lha) o con c+0x868/+0x86C > 0, nada (0); si no,
 *    fn_8012CAD4(T) y, con fn_8004F234(0) ≠ 0, si c acabó (0x01000000 de +0x140 con 0x04000000 de +0x12C o
 *    0x00800000 de +0x14C) fn_8012CA84 y, si no, una vez (0x400 de los flags), 0x20 en +0x24 de los activos sin el
 *    0x10; con fn_8004F234(0) = 0, se deshace. Después: 0 → 0xF8; 1 → fn_8012AAB4(T) = 0 → 0xF8; 0xF0/0xF1 → fin.
 *  - fn_8012CA84(T): todos los activos a libres. fn_8012BB20(T, p): los activos con +0x30 < 0 o igual a GameState
 *    +0x68 toman +0x130 = +0x134 = *p y el 0x2 de +0x24. fn_8012CAD4(T): por cada activo con algo de 3 en +0x24: con
 *    el 2, +0x12C = (f32)+0x130 / (f32)+0x134 y +0x130 - 1 (al llegar a ≤ 0 pierde el 2 y pasa a libres); con el 1,
 *    si c tiene el 0x20000000 de +0x12C (sin el 0x1000 de +0x154) o algo de 0x108000 en +0x128 y T está activo,
 *    fn_8012CA84 y 0xF8.
 *  - fn_8012A98C(GObj, pase): en el pase 2 con estado en [1, 0xF8), c+0x868 ≤ 0 y sin 0x80002 en c+0x130:
 *    fn_8012A754(cámara, T), coordenadas lbl_80204F18 (GXSetArray 0xD, 8 B), VAT 0 = posición, color y st indexada,
 *    fn_801298D4(cámara, T), culling 2 y HSD_StateInvalidate(-1).
 *  - fn_80131D18(c, d): igual de entrada; fichero lbl_80205078; T de 0x50 B con M_Alloc_Full (fn_80015004, tarea
 *    fn_80131A78); dibujo fn_8012D7A0 y liberador fn_8012D2E0. T: +0x0 flags, +0x4 estado, +0x8 GObj, +0xC c, +0x10
 *    fichero, +0x14 id (u16, d+0x4), +0x16 c+0x4 + 1 (u8), +0x18 nº de P (u16, d+0x8), +0x1A nº de E (u16, d+0xC),
 *    +0x1C nodos (primero los E de 0x11C B, luego las P de 0x10C B), centinelas +0x20 (E activos, enlace +0x0), +0x2C
 *    (E libres, enlace +0xC), +0x38 (P activas, enlace +0x0) y +0x44 (P libres, enlace +0xC). E: centinela propio en
 *    +0x18 (sus P, enlace +0x18 de la P) y T en +0x24. P: 15 floats -1 + 2·r/65536 en +0x8C..+0xC4 y +0xEC = 0.03 +
 *    0.07·r/65536 (r = HSD_Rand con signo; fmuls, fdivs y fadds en el orden del asm).
 *  - fn_80131A78(T, msg): como fn_8012CC1C, pero el 0x3E9 con 0x200 llama a fn_8012D8B4(T, NULL), el mensaje del
 *    efecto (GameState +0x54 = T+0x16 y +0x58 = T+0x14) solo actúa con GameState +0x60 = 1 (fn_80130C20(T, +0x860),
 *    activo y recibido), el estado 0 no pasa por la pausa, el personaje acabado es el 0x200 de c+0x148
 *    (fn_8012D8B4(T, NULL)) y la marca de los E activos es el 0x8 de +0x30 (sin el 0x4). 1 → fn_8012FA8C(T) y
 *    fn_8012DD5C(T) = 0 → 0xF8.
 *  - fn_8012D8B4(T, e): e = NULL: todas las P activas (fuera de las listas +0x0 y +0x18) a libres y todos los E
 *    activos a libres; con e, sus P y e.
 *  - fn_8012D7A0(GObj, pase): como fn_8012A98C sin mirar c+0x130, con fn_8012D5A0, lbl_80205058 y fn_8012D320.
 * Siguen en stub (solo se alcanzan con el efecto arrancado por mensaje): fn_8012BB74 (0xF10 B; en stub da 0 y el
 * efecto acaba: 0xF0 → 0xF1), fn_8012AAB4 (0x106C), fn_80130C20 (0xE58), fn_8012FA8C (0x1194), fn_8012DD5C (0x1D30;
 * en stub da 0 y el efecto vuelve a 0xF8) y los dibujos fn_8012A754, fn_801298D4, fn_8012D5A0 y fn_8012D320 (el
 * dibujo solo los llama con el efecto activo).
 * RKO (21/10/26 23:08) — T5.72 (grandes): fn_8012BB74 (T5.71 s2), fn_8012AAB4, fn_8012A754 y fn_801298D4 ya tienen C (al
 * final del fichero). */
#include "game/gobj.h"
#define EA_W(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define EA_S(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define EA_H(p, o) (((gu16*)((u8*)(p) + (o)))->v)
#define EA_F(p, o) (((gf32*)((u8*)(p) + (o)))->v)
#define EL(a, o)   (DP(gu32, (u32)(a) + (u32)(o))->v)   /* palabra de un enlace (dirección de consola) */
#define ELF(a, o)  (DP(gf32, (u32)(a) + (u32)(o))->v)

extern u8 lbl_802233A8[];          /* MenuCursor: +0x4 flags (8 = efectos) */
extern u8 lbl_80213A48[];          /* .data: rutas de los ficheros de fn_8012CEEC (3 punteros) */
extern u8 lbl_80205078[];          /* .data: ruta del fichero de fn_80131D18 */
extern u8 lbl_80204F18[];          /* .data: coordenadas de textura de fn_8012A98C */
extern u8 lbl_80205058[];          /* .data: coordenadas de textura de fn_8012D7A0 */
extern const gf32 lbl_8027ABD0;    /* 2.0 */
extern const gf32 lbl_8027AC14;    /* 65536.0 */
extern const gf32 lbl_8027AC68;    /* -1.0 */
extern const gf32 lbl_8027AC6C;    /* 0.03 */
extern const gf32 lbl_8027AC70;    /* 0.07 */
void* fn_800710B0(char* path, u32 flags);
void* fn_80014F24(int prio, void* fn, void* pool);   /* tsk.c: tarea de un pool */
void* fn_80015004(int prio, void* fn, u32 size);     /* tsk.c: tarea con M_Alloc_Full */
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
void fn_801D8F38(HSD_GObj* gobj, u8 kind, void* remove, void* data);
void SLIB_M_Free__FUlPv(unsigned long pool, void* block);
void TskFree(void* data);
void TskReciveMsg(void);
void* memset(void* p, int c, GSIZE n);
s32 fn_8004F234(s32 x);
void GXSetArray(s32 attr, void* base, u8 stride);
void GXClearVtxDesc(void);
void GXSetVtxDesc(int attr, int type);
void GXSetVtxAttrFmt(int vtxfmt, int attr, int cnt, int type, u8 frac);
void GXSetCullMode(s32 mode);
void HSD_StateInvalidate(int mask);
s32 fn_8012BB74(void* t, u32 p);         /* arranque de las partículas (C desde T5.71 s2, más abajo) */
s32 fn_8012AAB4(void* t);                /* paso de las partículas (C desde T5.72, más abajo) */
void fn_8012A754(void* cobj, void* t);   /* dibujo (C desde T5.72) */
void fn_801298D4(void* cobj, void* t);   /* dibujo (C desde T5.72) */
void fn_80130C20(void* t, u32 p);        /* arranque (C desde T5.68, más abajo) */
void fn_8012FA8C(void* t);               /* paso (C desde T5.68) */
s32 fn_8012DD5C(void* t);                /* paso (C desde T5.68) */
void fn_8012D5A0(void* cobj, void* t);   /* dibujo (C desde T5.68) */
void fn_8012D320(void* cobj, void* t);   /* dibujo (C desde T5.68) */
void fn_80129894(void* data);
void fn_8012A98C(void* gobj, int pass);
void fn_8012BB20(void* data, u32 p);
void fn_8012CA84(void* data);
void fn_8012CAD4(void* data);
s32 fn_8012CC1C(void* data, u32 msg);
void* fn_8012CEEC(void* c, void* data);
void fn_8012D2E0(void* data);
void fn_8012D7A0(void* gobj, int pass);
void fn_8012D8B4(void* data, void* e);
s32 fn_80131A78(void* data, u32 msg);
void* fn_80131D18(void* c, void* data);

/* sacar el enlace l de su lista: siguiente.anterior = anterior y anterior.siguiente = siguiente */
static void ea_unlink(u32 l) {
    u32 n = EL(l, 0x4);
    u32 p = EL(l, 0x8);

    EL(n, 0x8) = p;
    EL(p, 0x4) = n;
}

/* poner el enlace l (dueño o) al final de la lista con centinela en T+h (el anterior del centinela se relee) */
static void ea_append(u8* t, u32 h, u32 l, u32 o) {
    EL(EA_W(t, h + 0x8), 0x4) = l;
    EL(l, 0x0) = o;
    EL(l, 0x4) = GADDR(t) + h;
    EL(l, 0x8) = EA_W(t, h + 0x8);
    EA_W(t, h + 0x8) = l;
}

/* centinela vacío en T+h */
static void ea_head(u8* t, u32 h) {
    EA_W(t, h) = 1;
    EA_W(t, h + 0x4) = GADDR(t) + h;
    EA_W(t, h + 0x8) = GADDR(t) + h;
}

void fn_80129894(void* data) {
    SLIB_M_Free__FUlPv(GADDR(lbl_80222BA8), DP(void, EA_W(data, 0x2C)));
    TskFree(data);
}

void fn_8012A98C(void* gobj, int pass) {
    u32 ta = EA_W(gobj, 0x2C);
    void* cobj = HSD_CObjGetCurrent();
    u8* t;
    u8* c;
    s32 s;

    if ((u32)pass != 2) return;
    t = DP(u8, ta);
    s = EA_S(t, 0x4);
    if (s < 1) return;
    if (s >= 0xF8) return;
    c = DP(u8, EA_W(t, 0xC));
    if (EA_S(c, 0x868) > 0) return;
    if (EA_W(c, 0x130) & 0x80002) return;
    fn_8012A754(cobj, t);
    GXSetArray(0xD, (void*)lbl_80204F18, 8);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 2);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    fn_801298D4(cobj, t);
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}

void fn_8012BB20(void* data, u32 p) {
    u8* t = (u8*)data;
    u8* gs = lbl_8022342C;
    u32 l;

    for (l = EA_W(t, 0x44); EL(l, 0x0) != 1; l = EL(l, 0x8)) {
        u8* n = DP(u8, EL(l, 0x0));
        s32 k = EA_S(n, 0x30);

        if (k < 0 || k == EA_S(gs, 0x68)) {
            u32 v = DP(gu32, p)->v;

            EA_W(n, 0x134) = v;
            EA_W(n, 0x130) = v;
            EA_W(n, 0x24) = EA_W(n, 0x24) | 2;
        }
    }
}

void fn_8012CA84(void* data) {
    u8* t = (u8*)data;
    u32 l;

    for (l = EA_W(t, 0x44); EL(l, 0x0) != 1; l = EL(l, 0x8)) {
        u32 n = EL(l, 0x0);

        ea_unlink(n + 0xC);
        ea_append(t, 0x48, n + 0x18, n);
    }
}

void fn_8012CAD4(void* data) {
    u8* t = (u8*)data;
    u32 l;

    for (l = EA_W(t, 0x44); EL(l, 0x0) != 1; l = EL(l, 0x8)) {
        u8* n = DP(u8, EL(l, 0x0));
        u32 f = EA_W(n, 0x24);

        if ((f & 3) == 0) continue;
        if (f & 2) {
            s32 v;

            EA_F(n, 0x12C) = PPC_FDIVS((f32)EA_S(n, 0x130), (f32)EA_S(n, 0x134));
            v = (s32)((u32)EA_S(n, 0x130) - 1u);
            EA_S(n, 0x130) = v;
            if (v <= 0) {
                EA_W(n, 0x24) = EA_W(n, 0x24) & ~2u;
                ea_unlink(GADDR(n) + 0xC);
                ea_append(t, 0x48, GADDR(n) + 0x18, GADDR(n));
            }
        }
        if (EA_W(n, 0x24) & 1) {
            u8* c = DP(u8, EA_W(t, 0xC));

            if ((!(EA_W(c, 0x154) & 0x1000) && (EA_W(c, 0x12C) & 0x20000000)) || (EA_W(c, 0x128) & 0x108000)) {
                if (EA_S(t, 0x4) == 1) {
                    fn_8012CA84(t);
                    EA_S(t, 0x4) = 0xF8;
                }
            }
        }
    }
}

s32 fn_8012CC1C(void* data, u32 msg) {
    u8* t = (u8*)data;
    u8* gs = lbl_8022342C;
    s32 ret = 0;
    s32 s;

    if (msg != 0) {
        s32 id;

        if (msg & 1) {
            EA_S(t, 0x4) = 0xF0;
            return 1;
        }
        if (!(msg & 0x800)) return 0;
        id = EA_S(gs, 0x58);
        if (id == 0x3E9) {
            if (EA_W(t, 0x0) & 0x200) {
                fn_8012CA84(t);
                EA_S(t, 0x4) = 0xF8;
                return 0;
            }
            EA_S(t, 0x4) = 0xF0;
            return 1;
        }
        if (EA_S(gs, 0x54) != EA_S(t, 0x1C)) return 0;
        if (id != EA_S(t, 0x18)) return 0;
        switch (EA_S(gs, 0x64)) {
        case 0:
            if (fn_8012BB74(t, EA_W(gs, 0x864)) != 0) {
                EA_S(t, 0x4) = 1;
            } else {
                EA_S(t, 0x4) = 0xF0;
            }
            TskReciveMsg();
            break;
        case 3:
            fn_8012BB20(t, EA_W(gs, 0x864));
            TskReciveMsg();
            break;
        default:
            break;
        }
        return 0;
    }
    s = EA_S(t, 0x4);
    if (s >= 0xF2 || s < 0xF0) {
        u8* c;

        if (lbl_80222FB0.value != 0) return 0; /* SlibPause (lha) */
        c = DP(u8, EA_W(t, 0xC));
        if (EA_S(c, 0x868) > 0) return 0;
        if (EA_S(c, 0x86C) > 0) return 0;
        fn_8012CAD4(t);
        if (fn_8004F234(0) != 0) {
            c = DP(u8, EA_W(t, 0xC));
            if ((EA_W(c, 0x140) & 0x01000000) &&
                ((EA_W(c, 0x12C) & 0x04000000) || (EA_W(c, 0x14C) & 0x00800000))) {
                fn_8012CA84(t);
            } else if (!(EA_W(t, 0x0) & 0x400)) {
                u32 l;

                for (l = EA_W(t, 0x44); EL(l, 0x0) != 1; l = EL(l, 0x8)) {
                    u8* n = DP(u8, EL(l, 0x0));
                    u32 f = EA_W(n, 0x24);

                    if (!(f & 0x10)) EA_W(n, 0x24) = f | 0x20;
                }
                EA_W(t, 0x0) = EA_W(t, 0x0) | 0x400;
            }
        } else if (EA_W(t, 0x0) & 0x400) {
            u32 l;

            for (l = EA_W(t, 0x44); EL(l, 0x0) != 1; l = EL(l, 0x8)) {
                u8* n = DP(u8, EL(l, 0x0));

                EA_W(n, 0x24) = EA_W(n, 0x24) & ~0x20u;
            }
            EA_W(t, 0x0) = EA_W(t, 0x0) & ~0x400u;
        }
    }
    switch (EA_S(t, 0x4)) {
    case 0:
        EA_S(t, 0x4) = 0xF8;
        break;
    case 1:
        if (fn_8012AAB4(t) == 0) EA_S(t, 0x4) = 0xF8;
        break;
    case 0xF0:
        EA_S(t, 0x4) = 0xF1;
        /* fallthrough */
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, EA_W(t, 0x8)));
        EA_S(t, 0x4) = -1; /* T ya está libre (TskFree del liberador del GObj); el asm escribe igual */
        ret = 1;
        break;
    default:
        break;
    }
    return ret;
}

void* fn_8012CEEC(void* c, void* data) {
    u8* d = (u8*)data;
    u8* t;
    void* fl;
    HSD_GObj* g;
    u32 size, a;
    s32 k, i;

    if (!(EA_W(lbl_802233A8, 0x4) & 8)) return NULL;
    if (c == NULL) return NULL;
    k = EA_S(c, 0x1C);
    if (k == 0xA) {
        fl = fn_800710B0(DP(char, EA_W(lbl_80213A48, 0x8)), 0x808);
    } else if (k == 3) {
        fl = fn_800710B0(DP(char, EA_W(lbl_80213A48, 0x4)), 0x808);
    } else {
        fl = fn_800710B0(DP(char, EA_W(lbl_80213A48, 0x0)), 0x808);
    }
    if (fl == NULL) return NULL;
    t = (u8*)fn_80014F24(0x10, GFNP(fn_8012CC1C), DP(void, lbl_8027740C.v));
    if (t == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_8012A98C), 0x19, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(fn_80129894), t);
    memset(t, 0, 0x54);
    ea_head(t, 0x30);
    ea_head(t, 0x3C);
    ea_head(t, 0x48);
    EA_W(t, 0x0) = EA_W(d, 0x0);
    EA_W(t, 0x18) = 0x47F;
    EA_W(t, 0x4) = 0;
    EA_W(t, 0xC) = GADDR(c);
    EA_W(t, 0x1C) = EA_W(c, 0x4) + 1;
    EA_W(t, 0x8) = GADDR(g);
    EA_W(t, 0x14) = GADDR(fl);
    EA_W(t, 0x20) = EA_W(d, 0x4);
    EA_W(t, 0x24) = EA_W(d, 0x8);
    EA_W(t, 0x28) = EA_W(d, 0xC);
    if (EA_S(t, 0x28) < 4) EA_S(t, 0x28) = 4;
    size = EA_W(t, 0x20) * (EA_W(t, 0x24) * 0xC + EA_W(t, 0x28) * 0xC + 0x16C);
    a = GADDR(M_Alloc_Full(lbl_80222BA8, size));
    memset(DP(void, a), 0, size);
    EA_W(t, 0x2C) = a;
    for (i = 0; i < EA_S(t, 0x20); i++) {
        u32 e = a + 0x16C;

        ea_append(t, 0x30, a, a);
        ea_append(t, 0x48, a + 0x18, a);
        EL(a, 0x54) = e;
        EL(a, 0x58) = e + EA_W(t, 0x24) * 0xC;
        a = e + EA_W(t, 0x24) * 0xC + EA_W(t, 0x28) * 0xC;
    }
    return t;
}

void fn_8012D2E0(void* data) {
    SLIB_M_Free__FUlPv(GADDR(lbl_80222BA8), DP(void, EA_W(data, 0x1C)));
    TskFree(data);
}

void fn_8012D7A0(void* gobj, int pass) {
    u32 ta = EA_W(gobj, 0x2C);
    void* cobj = HSD_CObjGetCurrent();
    u8* t;
    s32 s;

    if ((u32)pass != 2) return;
    t = DP(u8, ta);
    s = EA_S(t, 0x4);
    if (s < 1) return;
    if (s >= 0xF8) return;
    if (EA_S(DP(u8, EA_W(t, 0xC)), 0x868) > 0) return;
    fn_8012D5A0(cobj, t);
    GXSetArray(0xD, (void*)lbl_80205058, 8);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 2);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    fn_8012D320(cobj, t);
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}

void fn_8012D8B4(void* data, void* e) {
    u8* t = (u8*)data;
    u32 l;

    if (e == NULL) {
        for (l = EA_W(t, 0x40); EL(l, 0x0) != 1; l = EL(l, 0x8)) {
            u32 p = EL(l, 0x0);

            ea_unlink(p);
            ea_unlink(p + 0x18);
            ea_append(t, 0x44, p + 0xC, p);
        }
        for (l = EA_W(t, 0x28); EL(l, 0x0) != 1; l = EL(l, 0x8)) {
            u32 q = EL(l, 0x0);

            ea_unlink(q);
            ea_append(t, 0x2C, q + 0xC, q);
        }
        return;
    }
    for (l = EA_W(e, 0x20); EL(l, 0x0) != 1; l = EL(l, 0x8)) {
        u32 p = EL(l, 0x0);

        ea_unlink(p + 0x18);
        ea_unlink(p);
        ea_append(t, 0x44, p + 0xC, p);
    }
    ea_unlink(GADDR(e));
    ea_append(t, 0x2C, GADDR(e) + 0xC, GADDR(e));
}

s32 fn_80131A78(void* data, u32 msg) {
    u8* t = (u8*)data;
    u8* gs = lbl_8022342C;
    s32 ret = 0;
    s32 s;

    if (msg != 0) {
        s32 id;

        if (msg & 1) {
            EA_S(t, 0x4) = 0xF0;
            return 1;
        }
        if (!(msg & 0x800)) return 0;
        id = EA_S(gs, 0x58);
        if (id == 0x3E9) {
            if (EA_W(t, 0x0) & 0x200) {
                fn_8012D8B4(t, NULL);
                EA_S(t, 0x4) = 0xF8;
                return 0;
            }
            EA_S(t, 0x4) = 0xF0;
            return 1;
        }
        if (EA_S(gs, 0x54) != (s32)((u8*)t)[0x16]) return 0;
        if (id != (s32)EA_H(t, 0x14)) return 0;
        if (EA_S(gs, 0x60) == 1) {
            fn_80130C20(t, EA_W(gs, 0x860));
            EA_S(t, 0x4) = 1;
            TskReciveMsg();
        }
        return 0;
    }
    s = EA_S(t, 0x4);
    if (s >= 0xF0 ? s >= 0xF2 : s != 0) {
        u8* c;

        if (lbl_80222FB0.value != 0) return 0; /* SlibPause (lha) */
        c = DP(u8, EA_W(t, 0xC));
        if (EA_S(c, 0x868) > 0) return 0;
        if (EA_S(c, 0x86C) > 0) return 0;
        if (fn_8004F234(0) != 0) {
            c = DP(u8, EA_W(t, 0xC));
            if (EA_W(c, 0x148) & 0x200) {
                fn_8012D8B4(t, NULL);
            } else if (!(EA_W(t, 0x0) & 0x400)) {
                u32 l;

                for (l = EA_W(t, 0x28); EL(l, 0x0) != 1; l = EL(l, 0x8)) {
                    u8* n = DP(u8, EL(l, 0x0));
                    u32 f = EA_W(n, 0x30);

                    if (!(f & 4)) EA_W(n, 0x30) = f | 8;
                }
                EA_W(t, 0x0) = EA_W(t, 0x0) | 0x400;
            }
        } else if (EA_W(t, 0x0) & 0x400) {
            u32 l;

            for (l = EA_W(t, 0x28); EL(l, 0x0) != 1; l = EL(l, 0x8)) {
                u8* n = DP(u8, EL(l, 0x0));

                EA_W(n, 0x30) = EA_W(n, 0x30) & ~8u;
            }
            EA_W(t, 0x0) = EA_W(t, 0x0) & ~0x400u;
        }
    }
    switch (EA_S(t, 0x4)) {
    case 0:
        EA_S(t, 0x4) = 0xF8;
        break;
    case 1:
        fn_8012FA8C(t);
        if (fn_8012DD5C(t) == 0) EA_S(t, 0x4) = 0xF8;
        break;
    case 0xF0:
        EA_S(t, 0x4) = 0xF1;
        /* fallthrough */
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, EA_W(t, 0x8)));
        EA_S(t, 0x4) = -1; /* T ya está libre (TskFree del liberador del GObj); el asm escribe igual */
        ret = 1;
        break;
    default:
        break;
    }
    return ret;
}

/* (s32)r de HSD_Rand a float (xoris + fsubs del 0x4330…), k·x / 65536 + b con fmuls (frA = k), fdivs y fadds (frA = b) */
static f32 ea_rnd(f32 k, f32 b) {
    f32 x = (f32)(s32)HSD_Rand();

    return PPC_FADDS(b, PPC_FDIVS(PPC_FMULS(k, x), lbl_8027AC14.v));
}

void* fn_80131D18(void* c, void* data) {
    u8* d = (u8*)data;
    u8* t;
    void* fl;
    HSD_GObj* g;
    u32 size, a;
    s32 i, j;

    if (!(EA_W(lbl_802233A8, 0x4) & 8)) return NULL;
    if (c == NULL) return NULL;
    fl = fn_800710B0((char*)lbl_80205078, 0x808);
    if (fl == NULL) return NULL;
    t = (u8*)fn_80015004(0x10, GFNP(fn_80131A78), 0x50);
    if (t == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_8012D7A0), 0x19, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(fn_8012D2E0), t);
    memset(t, 0, 0x50);
    ea_head(t, 0x20);
    ea_head(t, 0x2C);
    ea_head(t, 0x38);
    ea_head(t, 0x44);
    EA_W(t, 0x0) = EA_W(d, 0x0);
    EA_H(t, 0x14) = (u16)EA_W(d, 0x4);
    EA_W(t, 0x4) = 0;
    EA_W(t, 0xC) = GADDR(c);
    t[0x16] = (u8)(EA_W(c, 0x4) + 1);
    EA_W(t, 0x8) = GADDR(g);
    EA_W(t, 0x10) = GADDR(fl);
    EA_H(t, 0x18) = (u16)EA_W(d, 0x8);
    EA_H(t, 0x1A) = (u16)EA_W(d, 0xC);
    size = (u32)EA_H(t, 0x1A) * 0x11C + (u32)EA_H(t, 0x18) * 0x10C;
    a = GADDR(M_Alloc_Full(lbl_80222BA8, size));
    memset(DP(void, a), 0, size);
    EA_W(t, 0x1C) = a;
    for (i = 0; i < (s32)EA_H(t, 0x1A); i++) {
        EL(a, 0x18) = 1;
        EL(a, 0x1C) = a + 0x18;
        EL(a, 0x20) = a + 0x18;
        ea_append(t, 0x2C, a + 0xC, a);
        EL(a, 0x24) = GADDR(t);
        a += 0x11C;
    }
    for (i = 0; i < (s32)EA_H(t, 0x18); i++) {
        u32 p = a;

        ea_append(t, 0x44, a + 0xC, a);
        a += 0x10C;
        for (j = 0; j < 5; j++) {
            ELF(p, 0x8C + j * 0xC) = ea_rnd(lbl_8027ABD0.v, lbl_8027AC68.v);
            ELF(p, 0x90 + j * 0xC) = ea_rnd(lbl_8027ABD0.v, lbl_8027AC68.v);
            ELF(p, 0x94 + j * 0xC) = ea_rnd(lbl_8027ABD0.v, lbl_8027AC68.v);
        }
        ELF(p, 0xEC) = ea_rnd(lbl_8027AC70.v, lbl_8027AC6C.v);
    }
    return t;
}
#undef EA_W
#undef EA_S
#undef EA_H
#undef EA_F
#undef EL
#undef ELF

/* RKO (15/10/26 21:06) — T5.66: dos stubs que la ejecución larga con lo de T5.66 alcanza en esta TU, desde el asm:
 *  - fn_8012D214 (780 llamadas): manejador de lbl_80212868 (evento de escena 0 del 0x2A/00): b en GameState +0x860,
 *    el modelo de b (+0x954, o +0x40 si es 0) en +0x864, el float de lbl_80204E60[modelo+0x1C] en +0x464 y ese float
 *    menos 0.7 (fsub en doble y frsp) en +0x468, evento 0 en +0x58 y mensaje 0x800 a las tareas de prioridad 0x10. No
 *    consume palabras: devuelve el mismo pc.
 *  - fn_801337B8(c, i, f) (lo alcanza fn_80112F00 de code_8010a6ac.c con el personaje 6 en la escena 0x12): matriz del
 *    hueco i de c (fn_80114B0C con c+0x114, su +0x3C y -1) en +0x864, f en +0xAF0..0xAF8, c en +0x860, evento 2 para el
 *    personaje c+0x4 + 1 (+0x58 y +0x54) y el mensaje. Gemelo de fn_80124E34 (code_8011de50.c, evento 1). */
extern const gf64 lbl_8027AB18;  /* 0.7 (doble) */
extern u8 lbl_80204E60[];        /* .rodata: un f32 por personaje */
unsigned int* fn_8012D214(struct _SEQ_T* seq, void* b, unsigned int* pc);
void fn_801337B8(void* c, s32 i, f32 f);

unsigned int* fn_8012D214(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* g = lbl_8022342C;
    u32 m = ((gu32*)((u8*)b + 0x954))->v;
    f32 v;

    (void)seq;
    if (m == 0) m = ((gu32*)((u8*)b + 0x40))->v;
    v = ((gf32*)(lbl_80204E60 + (((gu32*)(DP(u8, m) + 0x1C))->v << 2)))->v;
    ((gu32*)(g + 0x860))->v = GADDR(b);
    ((gf32*)(g + 0x464))->v = v;
    ((gu32*)(g + 0x864))->v = m;
    ((gf32*)(g + 0x468))->v = PPC_FRSP((f64)v - lbl_8027AB18.v);
    ((gs32*)(g + 0x58))->v = 0;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc;
}

void fn_801337B8(void* c, s32 i, f32 f) {
    u8* g = lbl_8022342C;
    u8* ap = DP(u8, ((gu32*)((u8*)c + 0x114))->v);
    void* m = fn_80114B0C(ap, DP(void, ((gu32*)(ap + 0x3C))->v), i, -1);

    ((gu32*)(g + 0x864))->v = GADDR(m);
    ((gf32*)(g + 0xAF0))->v = f;
    ((gf32*)(g + 0xAF4))->v = f;
    ((gf32*)(g + 0xAF8))->v = f;
    ((gu32*)(g + 0x860))->v = GADDR(c);
    ((gs32*)(g + 0x58))->v = 2;
    ((gu32*)(g + 0x54))->v = ((gu32*)((u8*)c + 0x4))->v + 1;
    TskSendMsgTOT(0x10, 0x800, 1);
}

/* RKO (16/10/26 15:22) — T5.67: fn_801328D4, fn_80132A20 y fn_80132B74 (frontera del modo híbrido de T5.66 en vscom),
 * desde el asm: manejadores de lbl_80212868 (eventos de escena 2, 1 y 0 del 0x2A/00) con posición fija girada por el
 * personaje. b en GameState +0x860 y pc[0] en +0x60; r = -(b+0x1B0 + pc[1]·16) si el +0x0 del +0x114 de b tiene el bit 4,
 * y si no pc[1]·16 − b+0x1B0; +0xAF8 = 0, +0xAF0 = K·(pc[2]·16 − 0x4000) y +0xAF4 = K·r (enteros con signo; K = 2π/65536
 * en el evento 2 y 360/65536 en el 1 y el 0), el float pc[3] en +0x460 y (solo el evento 1) el float pc[4] en +0x464;
 * después, con o = 0 (eventos 2 y 0) u o = 1 (evento 1): la palabra pc[4+o] en +0x64 y la posición (pc[5+o]·cos r +
 * pc[7+o]·sen r, pc[6+o], −pc[5+o]·sen r + pc[7+o]·cos r) (fmadds; tabla de senos, índice (r + 2) >> 2) en
 * +0xAE0/+0xAE4/+0xAE8; el evento en +0x58 y mensaje 0x800 a las tareas de prioridad 0x10, una vez. Siguen en pc + 8
 * (pc + 9 el evento 1). Sin ellos, el hilo repetía el evento cada frame. */
extern const gf32 lbl_8027ACA8;  /* 2π/65536 */
extern const gf32 lbl_8027ACAC;  /* 0.0 */
extern const gf32 lbl_8027ACB8;  /* 360/65536 */
unsigned int* fn_801328D4(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80132A20(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80132B74(struct _SEQ_T* seq, void* b, unsigned int* pc);
#define EV_U32(a) (DP(gu32, (a))->v)
#define EV_F32(a) (DP(gf32, (a))->v)
#define EV_SIN(t, a) EV_F32((t) + (((u32)((s32)((u32)(a) + 2u) >> 2) << 2) & 0xFFFC))
#define EV_COS(t, a) EV_F32((t) + ((((u32)((s32)((u32)(a) + 2u) >> 2) + 0x1000u) << 2) & 0xFFFC))

static unsigned int* scene_evr_80129894(void* b, unsigned int* pc, s32 k, f32 kk, s32 o) {
    u8* g = lbl_8022342C;
    gu32* w = (gu32*)pc;
    gf32* f = (gf32*)pc;
    u32 p1, r, x, tb;
    f32 s, c, pa, pb;

    ((gu32*)(g + 0x860))->v = GADDR(b);
    ((gu32*)(g + 0x60))->v = w[0].v;
    p1 = w[1].v << 4;
    if (EV_U32(((gu32*)((u8*)b + 0x114))->v) & 4) {
        r = 0u - (((gu32*)((u8*)b + 0x1B0))->v + p1);
    } else {
        r = p1 - ((gu32*)((u8*)b + 0x1B0))->v;
    }
    x = (w[2].v << 4) - 0x4000u;
    ((gf32*)(g + 0xAF8))->v = lbl_8027ACAC.v;
    ((gf32*)(g + 0xAF0))->v = PPC_FMULS(kk, (f32)(s32)x);
    ((gf32*)(g + 0xAF4))->v = PPC_FMULS(kk, (f32)(s32)r);
    ((gf32*)(g + 0x460))->v = f[3].v;
    if (o) ((gf32*)(g + 0x464))->v = f[4].v;
    ((gu32*)(g + 0x64))->v = w[4 + o].v;
    tb = lbl_8027703C.v;
    s = EV_SIN(tb, r);
    c = EV_COS(tb, r);
    pb = f[7 + o].v;
    pa = f[5 + o].v;
    ((gf32*)(g + 0xAE0))->v = PPC_FMADDS(pa, c, PPC_FMULS(pb, s));
    ((gf32*)(g + 0xAE4))->v = f[6 + o].v;
    ((gf32*)(g + 0xAE8))->v = PPC_FMADDS(pa, -s, PPC_FMULS(pb, c));
    ((gs32*)(g + 0x58))->v = k;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 8 + o;
}

unsigned int* fn_801328D4(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_evr_80129894(b, pc, 2, lbl_8027ACA8.v, 0);
}

unsigned int* fn_80132A20(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_evr_80129894(b, pc, 1, lbl_8027ACB8.v, 1);
}

unsigned int* fn_80132B74(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_evr_80129894(b, pc, 0, lbl_8027ACB8.v, 0);
}
#undef EV_U32
#undef EV_F32
#undef EV_SIN
#undef EV_COS

/* RKO (16/10/26 18:36) — T5.68: el resto del efecto de partículas de fn_80131D18 (lo que alcanza la ejecución larga sin
 * mando: fn_80130C20, fn_8012FA8C y fn_8012DD5C, 7 llamadas cada una) y sus tres ayudantes de la TU, desde el asm.
 * T (0x50 B) como en fn_80131D18; E (0x11C B; activas desde T+0x20 con el enlace +0x0, libres desde T+0x2C con +0xC; sus P
 * con centinela en E+0x18) y P (0x10C B; activas desde T+0x38 con +0x0, libres desde T+0x44 con +0xC; en su E con +0x18).
 * Las listas se recorren hacia atrás desde el anterior del centinela y el siguiente se lee del enlace viejo (+0x8), como
 * el asm, también tras mover el nodo a otra lista.
 *  - fn_80130C20(T, d): arranque por el mensaje del efecto (d = GameState+0x860). Con fn_8004F234(0) ≠ 0 y
 *    fn_8004F234(c) = 0 (c = T+0xC), el dueño m es c+0x954 (o c+0x40 si es 0); si no, c+0x40. Según d+0x0 (0-9, sin
 *    signo): 0, 5, 6, 7, 8 y 9 sacan la última E libre a las activas con la cabecera de d (+0x2C = GameState+0x64, +0x34
 *    tipo, +0x30, +0x36/+0x38/+0x3A/+0x3C (sth), +0xE4, +0xE8 = 0.1·d+0x10·0.5 (fmul en doble y frsp), +0xEC-+0xF4) y la
 *    matriz del hueco (d+0x2C, d+0x30) de fn_80114B0C (de c en 0, 5 y 9; de m en 6 y 7; en 8 de GameState+0x868 si no es
 *    0, y dos huecos), el vector 0.1·d+0x34.. (o 0.1·d+0x40.. si el +0x0 del +0x114 del dueño tiene el bit 4) en +0x88 y
 *    lo propio de cada tipo (+0x118, +0xC4/+0xC8, +0xF8/+0xFC = 0x8000 − m+0x1B0 y +0x104 = 0x7000); la posición es la
 *    traslación de la matriz girada por fn_800E3ED4(−c+0x1B0) con y = +0x8C + suelo (8: solo el suelo) y fn_8012DCE4. 1,
 *    2, 3 y 4 actualizan las E activas con +0x2C = GameState+0x64 (1: el hueco +0x54 de m y +0x94/+0xD8; 3: +0xD8; 4: 4
 *    huecos del dueño de E+0x28 (+0x68) en +0x54.. con sus vectores). Otro valor, nada.
 *  - fn_8012FA8C(T): por cada E activa sin el 8 de +0x30 y con +0x36 ≠ 0: según el tipo +0x34 (0-9) saca P libres
 *    (fn_8012DC28 y la vida +0xEC; hasta +0x38 P, ×0x12 en 0 y 9), con dirección aleatoria (6: espiral con sin/cos de MSL
 *    del contador; 8: anillo de +0x38 pasos de 2π/+0x38; 7: dirección de los ángulos +0xFC/+0x104 con la tabla de senos;
 *    9: signos al azar) o reinicia sus P (1, 3, 4: vida en [+0x3A, +0x3C) y 4 trayectorias con la mitad (fctiwz de
 *    +0x3E·+0x40/100) en el arco 1/2 y el resto en 3/4); después +0x36 − 1.
 *  - fn_8012DD5C(T): paso de cada E activa según su tipo (ráfagas, caída con rebote ×0.97, interpolación cuadrática
 *    (+0xCA/+0xC8), curvas de Bézier de 3 puntos en el 4, órbitas de los 0x12 huecos de lbl_80204F38 en 0 y 9…), con
 *    fn_8012D9FC por P; la E que no tiene P (o es de un tipo > 9) pasa a libres. Devuelve las E vivas (1 si alguna tiene el
 *    8 de +0x30: el asm asigna, no suma). El tipo 7 hace el paso de +0xCC y fn_8012D9FC solo con la última P vista (r29 del
 *    asm); si no se ha visto ninguna en esta llamada, el asm usaría el r29 del llamador y el port no hace nada.
 *  - fn_8012D9FC(E, P): parpadeo de P con el interpolador de code_800d9434.c (tabla lbl_8020501C de 5 × (modo, fin,
 *    frames) que el asm copia a la pila); fn_8012DC28(E, P): P nueva; fn_8012DCE4(E): E nueva (GameState+0x860/+0x864).
 * Las cuentas en doble del asm (fmul/fdiv/fadd/fsub) van con el NaN de frA (ppcfp_nan2) y frsp; las de simple, con
 * ppcfp.h. sin/cos son los de MSL (msl_sin/msl_cos desde T5.73; el asm los llama con enteros o ángulos en float). */
extern gu32 lbl_8027703C;          /* tabla de senos (f32, 0x4000 por vuelta; coseno = +0x1000) */
extern u8 lbl_80204F38[];          /* .rodata: 0x13 × (hueco, alternativo) para fn_80114B0C (tipos 0 y 9) */
extern u8 lbl_80204FD0[];          /* .rodata: 0x13 escalas (f32) */
extern u8 lbl_80213AF0[];          /* .data: 0x13 vectores */
extern u8 lbl_8020501C[];          /* .data: 5 × (modo, fin, frames) en f32 del interpolador de fn_8012D9FC */
extern const gf32 lbl_8027AB30;    /* 0.0 */
extern const gf64 lbl_8027AB40;    /* 1.5 */
extern const gf32 lbl_8027AB48;    /* 1.5 */
extern const gf32 lbl_8027AB4C;    /* 182.04445 (65536 / 360) */
extern const gf64 lbl_8027AB50;    /* 0.6 */
extern const gf64 lbl_8027AB58;    /* 1.2 */
extern const gf64 lbl_8027AB60;    /* 65536.0 */
extern const gf64 lbl_8027AB68;    /* 0.2 */
extern const gf64 lbl_8027AB70;    /* 0.4 */
extern const gf64 lbl_8027AB78;    /* 0.05 */
extern const gf64 lbl_8027AB80;    /* 0.97 */
extern const gf64 lbl_8027AB88;    /* 0.5 */
extern const gf64 lbl_8027AB90;    /* 1.1 */
extern const gf64 lbl_8027AB98;    /* 0.3 */
extern const gf64 lbl_8027ABA0;    /* 0.15 (0.15000000000000002) */
extern const gf32 lbl_8027ABA8;    /* 0.975 */
extern const gf32 lbl_8027ABAC;    /* 0.95 */
extern const gf64 lbl_8027ABB0;    /* 0.7 */
extern const gf64 lbl_8027ABB8;    /* 0.4 (0.40000000000000013) */
extern const gf32 lbl_8027ABC0;    /* -0.015 */
extern const gf32 lbl_8027ABC4;    /* 1.0 */
extern const gf64 lbl_8027ABC8;    /* 1.0 */
extern const gf64 lbl_8027ABD8;    /* 0.06 */
extern const gf64 lbl_8027ABE0;    /* 0.04 (0.04000000000000001) */
extern const gf64 lbl_8027ABE8;    /* 0.08 */
extern const gf64 lbl_8027ABF0;    /* 0.04 (0.039999999999999994) */
extern const gf64 lbl_8027ABF8;    /* -1.0 */
extern const gf64 lbl_8027AC00;    /* 2.0 */
extern const gf64 lbl_8027AC08;    /* 0.8 */
extern const gf32 lbl_8027AC10;    /* π */
extern const gf32 lbl_8027AC18;    /* 2π */
extern const gf64 lbl_8027AC20;    /* -0.5 */
extern const gf64 lbl_8027AC28;    /* 0.1 */
extern const gf64 lbl_8027AC30;    /* 0.2 (0.19999999999999998) */
extern const gf32 lbl_8027AC38;    /* 3.0 */
extern const gf64 lbl_8027AC40;    /* 0.04 */
extern const gf64 lbl_8027AC48;    /* 0.03 (0.030000000000000006) */
extern const gf64 lbl_8027AC50;    /* 100.0 */
extern const gf64 lbl_8027AC58;    /* 0.15 */
extern const gf64 lbl_8027AC60;    /* 0.25 */
void fn_800E3ED4(void* out, s32 ang, void* v);              /* code_800d9434.c: v girado + out */
void fn_800E3E58(void* out, void* base, s32 ang, void* v);  /* code_800d9434.c: base + v girado */
void fn_800E3F50(void* a, void* b, f32 k, f32 lim, f32 cl); /* code_800d9434.c: acercar a a b */
f32 fn_800E413C(f32 x, f32 lo, f32 hi);                     /* code_800d9434.c: recorte */
void fn_800E3888(void* ip, s32 mode, f32 a, f32 b, s32 n);  /* code_800d9434.c: interpolador */
void fn_800E36AC(void* out, void* ip);                      /* code_800d9434.c: paso del interpolador */
void fn_800EEBEC(f32* v, f32* m);                           /* code_800e657c.c: traslación de m */
void fn_800EEC18(void* n);                                  /* code_800e657c.c: desenganchar */
void fn_800EED0C(void* data, void* node, void* list);       /* code_800e657c.c: enganchar al final */
void fn_800F3410(f32* v, s32 i, f32* m);                    /* code_800e657c.c: columna i de m */
void fn_8007A788(gf32* d, gf32* a, gf32* b);                /* vecutil.c: d = a − b */
void fn_8007A7F4(gf32* d, gf32* a, f32 k);                  /* vecutil.c: d = a·k */
void fn_8007A81C(gf32* d, gf32* a, gf32* b);                /* vecutil.c: d = a + b */
void dJointSetCharacterNoMotionDirection(gf32* d, gf32* s); /* vecutil.c: copia de 3 floats */
f64 msl_sin(f64 x);   /* RKO (22/10/26 11:12) — T5.73: la libm de MSL (port/src/os/msl_math.c), no la del host */
f64 msl_cos(f64 x);
void fn_8012D9FC(void* e, void* p);
void fn_8012DC28(void* e, void* p);
void fn_8012DCE4(void* e);

#define PW(p, o)  (((gu32*)((u8*)(p) + (o)))->v)
#define PS(p, o)  (((gs32*)((u8*)(p) + (o)))->v)
#define PH(p, o)  (((gu16*)((u8*)(p) + (o)))->v)
#define PHS(p, o) (((gs16*)((u8*)(p) + (o)))->v)
#define PB(p, o)  (((gu8*)((u8*)(p) + (o)))->v)
#define PF(p, o)  (((gf32*)((u8*)(p) + (o)))->v)
#define VF(p, o)  ((gf32*)(void*)((u8*)(p) + (o)))
#define AW(a)     (DP(gu32, (u32)(a))->v)
/* float de la tabla de senos en el desplazamiento off (bytes) */
#define TBF(tb, off) (DP(gf32, (u32)(tb) + (u32)(off))->v)

/* cuentas en doble con el NaN de frA (fmul, fdiv, fadd, fsub) */
static f64 pt_dmul(f64 a, f64 c) { return ppcfp_nan2(a * c, a, c); }
static f64 pt_ddiv(f64 a, f64 b) { return ppcfp_nan2(a / b, a, b); }
static f64 pt_dadd(f64 a, f64 b) { return ppcfp_nan2(a + b, a, b); }
static f64 pt_dsub(f64 a, f64 b) { return ppcfp_nan2(a - b, a, b); }

/* ángulo −c+0x1B0 del personaje de T (neg, releído en cada llamada como el asm) */
static s32 pt_angc(u8* t) {
    return (s32)(0u - PW(DP(u8, PW(t, 0xC)), 0x1B0));
}

/* frsp(b + k · r / 65536) con r = (s32)HSD_Rand() en doble (fmul con frA = k, fdiv, fadd con frA = b) */
static f32 pt_rk(f64 k, f64 b) {
    f64 r = (f64)(s32)HSD_Rand();

    return PPC_FRSP(pt_dadd(b, pt_ddiv(pt_dmul(k, r), lbl_8027AB60.v)));
}

/* ±pt_rk(0.2, 0.1) con el signo del bit 15 de otro HSD_Rand (antes) */
static f32 pt_sgn(void) {
    if (((HSD_Rand() & 0xFFFFu) << 1) >> 16) return -pt_rk(lbl_8027AC30.v, lbl_8027AC28.v);
    return pt_rk(lbl_8027AC30.v, lbl_8027AC28.v);
}

/* vida de P en [E+0x3A, E+0x3C) (lhz; (hi − lo)·(r & 0xFFFF) en 32 bits y srawi/addze) y +0xCA = 0 */
static void pt_rc8(u8* e, u8* p) {
    u32 lo = PH(e, 0x3A);
    u32 r = HSD_Rand() & 0xFFFFu;
    u32 hi = PH(e, 0x3C);

    PH(p, 0xC8) = (u16)(lo + (u32)((s32)((hi - lo) * r) / 0x10000));
    PH(p, 0xCA) = 0;
}

/* sacar la última P libre p (enlace +0xC) a las activas de T (+0x38, enlace +0x0) y a las de E (+0x18, enlace +0x18),
 * E+0x3E + 1 y fn_8012DC28 */
static void pt_spawn(u8* t, u8* e, u8* p) {
    u32 pa = GADDR(p);

    ea_unlink(pa + 0xC);
    ea_append(t, 0x38, pa, pa);
    ea_append(e, 0x18, pa + 0x18, pa);
    PH(e, 0x3E) = (u16)(PH(e, 0x3E) + 1);
    fn_8012DC28(e, p);
}

/* frsp(0.1·x) en doble (fmul con frA = 0.1) */
static f32 pt_k01(f32 x) {
    return PPC_FRSP(pt_dmul(lbl_8027AC28.v, x));
}

/* d[0..2] = 0.1·s[0..2] (las tres lecturas antes de las escrituras) */
static void pt_v3k(u8* d, u8* s) {
    f32 a = pt_k01(PF(s, 0x0));
    f32 b = pt_k01(PF(s, 0x4));
    f32 c = pt_k01(PF(s, 0x8));

    PF(d, 0x0) = a;
    PF(d, 0x4) = b;
    PF(d, 0x8) = c;
}

void fn_8012DCE4(void* ep) {
    u8* e = (u8*)ep;
    u8* gs = lbl_8022342C;

    PH(e, 0x3E) = 0;
    memset(e + 0x44, 0, 0xC);
    PW(e, 0x28) = PW(gs, 0x864);
    PW(e, 0x70) = PW(e, 0x64);
    PW(e, 0x74) = PW(e, 0x68);
    PW(e, 0x78) = PW(e, 0x6C);
    PW(gs, 0x860) = GADDR(e) + 0x70;
    PW(gs, 0x864) = GADDR(e) + 0x30;
}

void fn_8012DC28(void* ep, void* pp) {
    u8* e = (u8*)ep;
    u8* p = (u8*)pp;

    PB(p, 0x28) = 0;
    PW(p, 0xCC) = PW(e, 0xEC);
    pt_rc8(e, p);
    PF(p, 0xD0) = PPC_FRSP((f64)PB(e, 0xE7));
    PB(p, 0xF0) = 0;
    PW(p, 0xF8) = 0;
    PB(p, 0xF2) = 0;
    PB(p, 0xF1) = 0;
    PF(p, 0xE0) = lbl_8027AB30.v;
    PF(p, 0xE4) = lbl_8027AB30.v;
    PF(p, 0xE8) = lbl_8027AB30.v;
}

/* entrada k del interpolador (+0 modo con __cvt_fp2unsigned, +4 fin, +8 frames con fctiwz) desde P+0xF4 */
static void pt_blink(u8* p, u32 k) {
    u32 tb = GADDR(lbl_8020501C) + k * 0xC;

    fn_800E3888(p + 0xFC, (s32)PPC_FP2U(TBF(tb, 0x0)), PF(p, 0xF4), TBF(tb, 0x4), PPC_FCTIWZ(TBF(tb, 0x8)));
}

void fn_8012D9FC(void* ep, void* pp) {
    u8* p = (u8*)pp;
    u32 a, b, h;

    (void)ep; /* el asm no lee r3 */
    PB(p, 0xF2) = (u8)(PB(p, 0xF2) + 1);
    a = PB(p, 0xF2);
    b = PB(p, 0xF1);
    if (a >= b) {
        PB(p, 0xF2) = 0;
        PB(p, 0xF1) = (u8)(((HSD_Rand() & 0xFFFFu) * 0x28) / 0x10000 + 0x50);
        PB(p, 0xF0) = (u8)(((HSD_Rand() & 0xFFFFu) * 3) / 0x10000);
        PW(p, 0xF8) = 2;
        pt_blink(p, PB(p, 0xF0));
        return;
    }
    h = b - (b >> 2);
    if ((s32)a < (s32)h) {
        if (PW(p, 0xFC) & 1) {
            PB(p, 0xF0) = (u8)(PB(p, 0xF0) + 1);
            if (PB(p, 0xF0) >= 4) PB(p, 0xF0) = 0;
            pt_blink(p, PB(p, 0xF0));
        }
    } else if (a == h) {
        u32 tb = GADDR(lbl_8020501C) + 4 * 0xC;

        fn_800E3888(p + 0xFC, (s32)PPC_FP2U(TBF(tb, 0x0)), PF(p, 0xF4), TBF(tb, 0x4), (s32)(b - a));
    }
    fn_800E36AC(p + 0xF4, p + 0xFC);
    if ((PW(lbl_8022342C, 0x34) & 3) == 0) PW(p, 0xF8) = 0u - PW(p, 0xF8);
}

/* ---- fn_80130C20 ---- */

/* E libre → activa con la cabecera de d (el asm escribe en este orden) */
static u8* pt_newe(u8* t, u8* d) {
    u32 l = PW(t, 0x34);
    u8* e;

    if (AW(l) == 1) return NULL;
    e = DP(u8, AW(l));
    ea_unlink(GADDR(e) + 0xC);
    ea_append(t, 0x20, GADDR(e), GADDR(e));
    PW(e, 0x2C) = PW(lbl_8022342C, 0x64);
    PB(e, 0x34) = (u8)PW(d, 0x0);
    PW(e, 0x30) = PW(d, 0x4);
    PH(e, 0x36) = (u16)PW(d, 0x8);
    PH(e, 0x38) = (u16)PW(d, 0xC);
    PF(e, 0xE8) = PPC_FRSP(pt_dmul(pt_dmul(lbl_8027AC28.v, PF(d, 0x10)), lbl_8027AB88.v));
    PW(e, 0xE4) = PW(d, 0x14);
    PH(e, 0x3A) = (u16)PW(d, 0x18);
    PH(e, 0x3C) = (u16)PW(d, 0x1C);
    PW(e, 0xEC) = PW(d, 0x20);
    PW(e, 0xF0) = PW(d, 0x24);
    PW(e, 0xF4) = PW(d, 0x28);
    return e;
}

/* matriz del hueco (d+i, d+i+4) de fn_80114B0C con el dueño o en e+oe, y 0.1·d+v.. (o d+v+0xC.. con el bit 4 del +0x0
 * del +0x114 del dueño, releído tras la llamada) en e+ov */
static void pt_slot(u8* e, u32 oe, u8* o, u8* d, u32 i, u32 ov, u32 v) {
    PW(e, oe) = GADDR(fn_80114B0C(DP(void, PW(o, 0x114)), DP(void, PW(o, 0x110)), PS(d, i), PS(d, i + 4)));
    if (!(AW(PW(o, 0x114)) & 4)) {
        pt_v3k(e + ov, d + v);
    } else {
        pt_v3k(e + ov, d + v + 0xC);
    }
}

/* traslación de la matriz +0x50 en +0x64; si gira, fn_800E3ED4(+0x64, −c+0x1B0, +0x88) e y = +0x8C + suelo */
static void pt_pos(u8* t, u8* e, int gira) {
    u8* m = DP(u8, PW(e, 0x50));

    PW(e, 0x64) = PW(m, 0xC);
    PW(e, 0x68) = PW(m, 0x1C);
    PW(e, 0x6C) = PW(m, 0x2C);
    if (gira) {
        f32 g;

        fn_800E3ED4(e + 0x64, pt_angc(t), e + 0x88);
        g = fn_80062090();
        PF(e, 0x68) = PPC_FADDS(PF(e, 0x8C), g);
    } else {
        PF(e, 0x68) = fn_80062090();
    }
    fn_8012DCE4(e);
}

void fn_80130C20(void* data, u32 dp) {
    u8* t = (u8*)data;
    u8* d = DP(u8, dp);
    u8* gs = lbl_8022342C;
    u32 mo; /* r30: dueño (dirección; solo se desreferencia en 1, 6, 7 y 8) */
    u8* e;
    u32 l;
    s32 i;

    if (fn_8004F234(0) != 0 && fn_8004F234((s32)PW(t, 0xC)) == 0) {
        u8* c = DP(u8, PW(t, 0xC));

        mo = PW(c, 0x954);
        if (mo == 0) mo = PW(c, 0x40);
    } else {
        mo = PW(DP(u8, PW(t, 0xC)), 0x40);
    }
    switch (PW(d, 0x0)) {
    case 0:
    case 5:
    case 9:
        e = pt_newe(t, d);
        if (e == NULL) return;
        pt_slot(e, 0x50, DP(u8, PW(t, 0xC)), d, 0x2C, 0x88, 0x34);
        if (PW(d, 0x0) == 0) {
            PW(e, 0x118) = PW(d, 0x4C);
        } else if (PW(d, 0x0) == 5) {
            PF(e, 0xC4) = pt_k01(PF(d, 0x4C));
            PW(e, 0x118) = PW(d, 0x50);
        }
        pt_pos(t, e, 1);
        return;
    case 6:
    case 7:
        e = pt_newe(t, d);
        if (e == NULL) return;
        pt_slot(e, 0x50, DP(u8, mo), d, 0x2C, 0x88, 0x34);
        PF(e, 0xC4) = pt_k01(PF(d, 0x4C));
        if (PW(d, 0x0) == 6) {
            PF(e, 0xC8) = pt_k01(PF(d, 0x50));
        } else {
            PW(e, 0xF8) = 0x8000u - PW(DP(u8, mo), 0x1B0);
            PW(e, 0xFC) = 0x8000u - PW(DP(u8, mo), 0x1B0);
            PW(e, 0x104) = 0x7000;
        }
        pt_pos(t, e, 1);
        return;
    case 8:
        e = pt_newe(t, d);
        if (e == NULL) return;
        if (PW(gs, 0x868) != 0) mo = PW(gs, 0x868);
        for (i = 0; i < 2; i++) {
            u8* dd = d + i * 0x24;
            u8* o = DP(u8, mo);

            PW(e, 0x50 + i * 4) = GADDR(fn_80114B0C(DP(void, PW(o, 0x114)), DP(void, PW(o, 0x110)), PS(dd, 0x2C),
                                                    PS(dd, 0x30)));
            if (!(AW(PW(o, 0x114)) & 4)) {
                pt_v3k(e + 0x88 + i * 0xC, dd + 0x34);
            } else {
                pt_v3k(e + 0x88 + i * 0xC, dd + 0x40);
            }
            PF(e, 0xC4 + i * 4) = pt_k01(PF(dd, 0x4C));
        }
        pt_pos(t, e, 0);
        return;
    case 2:
        for (l = PW(t, 0x28); AW(l) != 1; l = AW(l + 8)) {
            e = DP(u8, AW(l));
            if (PS(e, 0x2C) == PS(gs, 0x64)) PB(e, 0x34) = (u8)PW(d, 0x0);
        }
        return;
    case 1:
        for (l = PW(t, 0x28); AW(l) != 1; l = AW(l + 8)) {
            u8* m;

            e = DP(u8, AW(l));
            if (PS(e, 0x2C) != PS(gs, 0x64)) continue;
            PB(e, 0x34) = (u8)PW(d, 0x0);
            PW(e, 0x30) = PW(d, 0x4);
            PH(e, 0x36) = 1;
            PH(e, 0x3A) = (u16)PW(d, 0x8);
            PH(e, 0x3C) = (u16)PW(d, 0xC);
            PW(e, 0x54) = GADDR(fn_80114B0C(DP(void, PW(DP(u8, mo), 0x114)), DP(void, PW(DP(u8, mo), 0x110)),
                                            PS(d, 0x10), PS(d, 0x14)));
            pt_v3k(e + 0x94, d + 0x18);
            PW(e, 0xD8) = PW(d, 0x24);
            PW(e, 0xDC) = PW(d, 0x28);
            PW(e, 0xE0) = PW(d, 0x2C);
            m = DP(u8, PW(e, 0x54));
            PW(e, 0x7C) = PW(m, 0xC);
            PW(e, 0x80) = PW(m, 0x1C);
            PW(e, 0x84) = PW(m, 0x2C);
            fn_800E3ED4(e + 0x64, pt_angc(t), e + 0x94); /* el asm pasa +0x64, no +0x7C */
            PF(e, 0x80) = fn_80062090();
        }
        return;
    case 3:
        for (l = PW(t, 0x28); AW(l) != 1; l = AW(l + 8)) {
            e = DP(u8, AW(l));
            if (PS(e, 0x2C) != PS(gs, 0x64)) continue;
            PB(e, 0x34) = (u8)PW(d, 0x0);
            PW(e, 0x30) = PW(d, 0x4);
            PH(e, 0x36) = 1;
            PH(e, 0x3A) = (u16)PW(d, 0x8);
            PH(e, 0x3C) = (u16)PW(d, 0xC);
            PW(e, 0xD8) = PW(d, 0x10);
        }
        return;
    case 4:
        for (l = PW(t, 0x28); AW(l) != 1; l = AW(l + 8)) {
            u8* o;

            e = DP(u8, AW(l));
            if (PS(e, 0x2C) != PS(gs, 0x64)) continue;
            PB(e, 0x34) = (u8)PW(d, 0x0);
            PW(e, 0x30) = PW(d, 0x4);
            PH(e, 0x36) = 1;
            PH(e, 0x3A) = (u16)PW(d, 0x8);
            PH(e, 0x3C) = (u16)PW(d, 0xC);
            PW(e, 0x40) = PW(d, 0x10);
            o = DP(u8, AW(PW(e, 0x28) + 0x68));
            for (i = 0; i < 4; i++) {
                u8* dd = d + i * 0x24;

                PW(e, 0x54 + i * 4) = GADDR(fn_80114B0C(DP(void, PW(o, 0x114)), DP(void, PW(o, 0x110)), PS(dd, 0x14),
                                                        PS(dd, 0x18)));
                if (!(AW(PW(o, 0x114)) & 4)) {
                    pt_v3k(e + 0x94 + i * 0xC, dd + 0x1C);
                } else {
                    pt_v3k(e + 0x94 + i * 0xC, dd + 0x28);
                }
                PF(e, 0xC8 + i * 4) = pt_k01(PF(dd, 0x34));
            }
        }
        return;
    default:
        return;
    }
}

/* ---- fn_8012FA8C ---- */

/* w = v·k (fmuls con frA = v) */
static void pt_vk(gf32* w, f32 x, f32 y, f32 z, f32 k) {
    w[0].v = PPC_FMULS(x, k);
    w[1].v = PPC_FMULS(y, k);
    w[2].v = PPC_FMULS(z, k);
}

/* P+d = P+s · E+k para tres floats (fmuls con frA = P) */
static void pt_pk3(u8* p, u32 d, u32 s, u8* e, u32 k) {
    f32 f = PF(e, k);

    PF(p, d) = PPC_FMULS(PF(p, s), f);
    PF(p, d + 4) = PPC_FMULS(PF(p, s + 4), f);
    PF(p, d + 8) = PPC_FMULS(PF(p, s + 8), f);
}

void fn_8012FA8C(void* data) {
    u8* t = (u8*)data;
    u32 l, f;

    for (l = PW(t, 0x28); AW(l) != 1; l = AW(l + 8)) {
        u8* e = DP(u8, AW(l));
        s32 n = 0;

        if (PW(e, 0x30) & 8) continue;
        if (PH(e, 0x36) == 0) continue;
        switch (PB(e, 0x34)) {
        case 0:
        case 5:
        case 9:
            for (f = PW(t, 0x4C); AW(f) != 1; f = AW(f + 8)) {
                u8* p = DP(u8, AW(f));
                s32 lim;

                pt_spawn(t, e, p);
                if (PB(e, 0x34) == 5) {
                    PF(p, 0xEC) = pt_rk(lbl_8027ABE0.v, lbl_8027ABD8.v);
                } else {
                    PF(p, 0xEC) = pt_rk(lbl_8027AB78.v, lbl_8027AB78.v);
                }
                if (PB(e, 0x34) == 9) {
                    PF(p, 0xE0) = pt_sgn();
                    PF(p, 0xE4) = pt_sgn();
                    PF(p, 0xE8) = pt_sgn();
                }
                n++;
                lim = (s32)PH(e, 0x38);
                if (PB(e, 0x34) != 5) lim *= 0x12;
                if (n >= lim) break;
            }
            break;
        case 6: {
            f32 a = lbl_8027AB30.v; /* f20: 0, +0.05 por P y vuelta a 0 al llegar a 1 */
            f32 z = a;              /* f21 */
            s32 j = 0;

            for (f = PW(t, 0x4C); AW(f) != 1; f = AW(f + 8)) {
                u8* p = DP(u8, AW(f));
                gf32 w[3];
                f32 vx, vy, vz;
                f64 r, s, c, h, q;

                j++;
                pt_spawn(t, e, p);
                PF(p, 0xD0) = z;
                PF(p, 0xD4) = PPC_FRSP((f64)PB(e, 0xE7));
                PF(p, 0xEC) = pt_rk(lbl_8027ABF0.v, lbl_8027ABE8.v);
                r = (f64)(s32)HSD_Rand();
                vx = PPC_FRSP(pt_dadd(lbl_8027ABF8.v, pt_ddiv(pt_dmul(lbl_8027AC00.v, r), lbl_8027AB60.v)));
                s = msl_sin((f64)j);
                h = pt_dmul(a, s);
                c = msl_cos((f64)j);
                vy = PPC_FRSP(pt_dmul(lbl_8027AC08.v, PPC_FMSUB(a, c, h)));
                c = msl_cos((f64)j);
                h = pt_dmul(a, c);
                s = msl_sin((f64)j);
                q = PPC_FMADD(a, s, h);
                a = PPC_FRSP(pt_dadd(a, lbl_8027AB78.v));
                vz = PPC_FRSP(q);
                if ((f64)a >= lbl_8027ABC8.v) a = lbl_8027AB30.v;
                pt_vk(w, vx, vy, vz, PF(e, 0xC4));
                fn_800E3E58(p + 0x2C, e + 0x64, pt_angc(t), (void*)w);
                pt_vk(w, vx, vy, vz, PF(e, 0xC8));
                fn_800E3E58(p + 0x38, e + 0x64, pt_angc(t), (void*)w);
                n++;
                if (n >= (s32)PH(e, 0x38)) break;
            }
            break;
        }
        case 8: {
            f32 a = PPC_FDIVS(PPC_FMULS(lbl_8027AC10.v, PPC_FRSP((f64)(s32)HSD_Rand())), lbl_8027AC14.v);
            f32 da = PPC_FDIVS(lbl_8027AC18.v, PPC_FRSP((f64)PH(e, 0x38)));

            for (f = PW(t, 0x4C); AW(f) != 1; f = AW(f + 8)) {
                u8* p = DP(u8, AW(f));
                gf32 av[2][3], bv[2][3];
                f32 vx, vy, vz;
                f64 s, c;
                s32 k;

                pt_spawn(t, e, p);
                PF(p, 0xD0) = lbl_8027AB30.v;
                PF(p, 0xD4) = PPC_FRSP((f64)PB(e, 0xE7));
                s = msl_sin((f64)a);
                c = msl_cos((f64)a);
                vx = PPC_FRSP(pt_dsub(c, s));
                vy = PPC_FRSP(pt_dadd(lbl_8027AC20.v, pt_ddiv((f64)(s32)HSD_Rand(), lbl_8027AB60.v)));
                c = msl_cos((f64)a);
                s = msl_sin((f64)a);
                vz = PPC_FRSP(pt_dadd(s, c));
                a = PPC_FADDS(a, da);
                for (k = 0; k < 2; k++) {
                    u8* m = DP(u8, PW(e, 0x50 + k * 4));
                    f32 sc;

                    ((gu32*)av[k])[0].v = PW(m, 0xC);
                    ((gu32*)av[k])[1].v = PW(m, 0x1C);
                    ((gu32*)av[k])[2].v = PW(m, 0x2C);
                    av[k][1].v = fn_80062090();
                    fn_800E3ED4((void*)av[k], pt_angc(t), e + 0x88 + k * 0xC);
                    sc = PF(e, 0xC4 + k * 4);
                    pt_vk(bv[k], vx, vy, vz, sc);
                    bv[k][1].v = fn_80062090();
                    fn_800E3E58(p + 0x2C + k * 0xC, (void*)av[k], pt_angc(t), (void*)bv[k]);
                }
                n++;
                if (n >= (s32)PH(e, 0x38)) break;
            }
            break;
        }
        case 7: {
            u32 tb = lbl_8027703C.v;
            f32 sa = TBF(tb, ((u32)PS(e, 0xFC) + 2u) & 0xFFFC);
            f32 sb = TBF(tb, ((u32)PS(e, 0x104) + 2u) & 0xFFFC);

            PF(e, 0x10C) = PPC_FRSP(pt_dmul(lbl_8027AC00.v, PPC_FMULS(sa, sb)));
            tb = lbl_8027703C.v;
            PF(e, 0x110) = PPC_FRSP(pt_dmul(lbl_8027AC00.v,
                                            -TBF(tb, (((u32)((s32)((u32)PS(e, 0x104) + 2u) >> 2) + 0x1000u) << 2) & 0xFFFC)));
            tb = lbl_8027703C.v;
            PF(e, 0x114) = PPC_FRSP(pt_dmul(lbl_8027AC00.v,
                                            PPC_FMULS(TBF(tb, (((u32)((s32)((u32)PS(e, 0xFC) + 2u) >> 2) + 0x1000u) << 2) & 0xFFFC),
                                                      TBF(tb, ((u32)PS(e, 0x104) + 2u) & 0xFFFC))));
            PF(e, 0x68) = PPC_FADDS(PF(e, 0x68), PPC_FDIVS(PF(e, 0xC4), lbl_8027AC38.v));
            for (f = PW(t, 0x4C); AW(f) != 1; f = AW(f + 8)) {
                u8* p = DP(u8, AW(f));
                gf32 w[3];
                f32 q, c8, kk;

                pt_spawn(t, e, p);
                q = PPC_FDIVS(PPC_FRSP((f64)(n + 1)), PPC_FRSP((f64)PH(e, 0x38)));
                c8 = PPC_FRSP((f64)PHS(p, 0xC8));
                kk = PPC_FRSP(PPC_FMADD(lbl_8027AB70.v, q, lbl_8027AB68.v));
                PHS(p, 0xC8) = (s16)PPC_FCTIWZ(PPC_FNMSUBS(c8, kk, c8));
                tb = lbl_8027703C.v;
                PF(p, 0xE0) = PPC_FRSP(pt_dmul(lbl_8027AC00.v, PPC_FMULS(TBF(tb, ((u32)PS(e, 0xFC) + 2u) & 0xFFFC),
                                                                          TBF(tb, ((u32)PS(e, 0x104) + 2u) & 0xFFFC))));
                tb = lbl_8027703C.v;
                PF(p, 0xE4) = PPC_FRSP(pt_dmul(lbl_8027AC00.v,
                                               -TBF(tb, (((u32)((s32)((u32)PS(e, 0x104) + 2u) >> 2) + 0x1000u) << 2) & 0xFFFC)));
                tb = lbl_8027703C.v;
                PF(p, 0xE8) = PPC_FRSP(pt_dmul(lbl_8027AC00.v,
                                               PPC_FMULS(TBF(tb, (((u32)((s32)((u32)PS(e, 0xFC) + 2u) >> 2) + 0x1000u) << 2) & 0xFFFC),
                                                         TBF(tb, ((u32)PS(e, 0x104) + 2u) & 0xFFFC))));
                PF(p, 0xEC) = pt_rk(lbl_8027AC48.v, lbl_8027AC40.v);
                pt_vk(w, PF(p, 0x8C), PF(p, 0x90), PF(p, 0x94), PF(e, 0xC4));
                fn_800E3E58(p + 0x80, e + 0x64, pt_angc(t), (void*)w);
                n++;
                if (n >= (s32)PH(e, 0x38)) break;
            }
            break;
        }
        case 1:
            for (f = PW(e, 0x20); AW(f) != 1; f = AW(f + 8)) {
                u8* p = DP(u8, AW(f));

                pt_rc8(e, p);
                PB(p, 0x28) = 0;
                PF(p, 0x44) = PPC_FSUBS(PF(p, 0x80), PF(e, 0x64));
                PF(p, 0x48) = PPC_FSUBS(PF(p, 0x84), PF(e, 0x68));
                PF(p, 0x4C) = PPC_FSUBS(PF(p, 0x88), PF(e, 0x6C));
            }
            break;
        case 3:
            for (f = PW(e, 0x20); AW(f) != 1; f = AW(f + 8)) {
                u8* p = DP(u8, AW(f));

                pt_rc8(e, p);
                PF(p, 0xD4) = PPC_FMULS(PF(p, 0xD0), PPC_FRSP(pt_ddiv(lbl_8027ABC8.v, (f64)PHS(p, 0xC8))));
            }
            break;
        case 4: {
            s32 lim = PPC_FCTIWZ(pt_ddiv(PPC_FMULS(PPC_FRSP((f64)PH(e, 0x3E)), PF(e, 0x40)), lbl_8027AC50.v));

            for (f = PW(e, 0x20); AW(f) != 1; f = AW(f + 8), n++) {
                u8* p = DP(u8, AW(f));

                pt_rc8(e, p);
                PF(p, 0x44) = PPC_FSUBS(PF(p, 0x80), PF(e, 0x64));
                PF(p, 0x48) = PPC_FSUBS(PF(p, 0x84), PF(e, 0x68));
                PF(p, 0x4C) = PPC_FSUBS(PF(p, 0x88), PF(e, 0x6C));
                if (lim > n) {
                    if (n & 1) {
                        PB(p, 0x28) = 1;
                        pt_pk3(p, 0x50, 0x98, e, 0xC8);
                        pt_pk3(p, 0x5C, 0xA4, e, 0xCC);
                        PF(p, 0x60) = lbl_8027AB30.v;
                        PF(p, 0x54) = lbl_8027AB30.v;
                    } else {
                        PB(p, 0x28) = 2;
                        pt_pk3(p, 0x68, 0xB0, e, 0xD0);
                        pt_pk3(p, 0x74, 0xBC, e, 0xD4);
                        PF(p, 0x78) = lbl_8027AB30.v;
                        PF(p, 0x6C) = lbl_8027AB30.v;
                    }
                } else if (n & 1) {
                    PB(p, 0x28) = 3;
                    pt_pk3(p, 0x50, 0x98, e, 0xC8);
                    pt_pk3(p, 0x5C, 0xA4, e, 0xCC);
                    if (PF(p, 0x54) < lbl_8027AB30.v) PF(p, 0x54) = fn_80062090();
                    if (PF(p, 0x60) < lbl_8027AB30.v) PF(p, 0x60) = fn_80062090();
                    PF(p, 0xEC) = pt_rk(lbl_8027AC60.v, lbl_8027AC58.v);
                } else {
                    PB(p, 0x28) = 4;
                    pt_pk3(p, 0x68, 0xB0, e, 0xD0);
                    pt_pk3(p, 0x74, 0xBC, e, 0xD4);
                    if (PF(p, 0x6C) < lbl_8027AB30.v) PF(p, 0x6C) = fn_80062090();
                    if (PF(p, 0x78) < lbl_8027AB30.v) PF(p, 0x78) = fn_80062090();
                    PF(p, 0xEC) = pt_rk(lbl_8027AC60.v, lbl_8027AC58.v);
                }
            }
            break;
        }
        default: /* 2 y > 9 */
            break;
        }
        PH(e, 0x36) = (u16)(PH(e, 0x36) - 1);
    }
}

/* ---- fn_8012DD5C ---- */

/* P+0xE4 += P+0xEC, con tope 1.5 (fcmpo + ble: no con NaN) */
static void pt_e4(u8* p) {
    PF(p, 0xE4) = PPC_FADDS(PF(p, 0xE4), PF(p, 0xEC));
    if ((f64)PF(p, 0xE4) > lbl_8027AB40.v) PF(p, 0xE4) = lbl_8027AB48.v;
}

/* P+0xCC += E+0xF4 y recorte a [E+0xEC, E+0xF0] */
static void pt_cc(u8* e, u8* p) {
    PF(p, 0xCC) = PPC_FADDS(PF(p, 0xCC), PF(e, 0xF4));
    PF(p, 0xCC) = fn_800E413C(PF(p, 0xCC), PF(e, 0xEC), PF(e, 0xF0));
}

/* caída: +0x84 += +0xE4; bajo el suelo, al suelo y otra P en el suelo (con todas, E+0x34 = 2 y, con or2, el 2 de
 * E+0x30); si no, avanza en x/z y frena ×0.97 */
static void pt_fall(u8* e, u8* p, s32* n25, int or2) {
    f32 g;

    pt_e4(p);
    PF(p, 0x84) = PPC_FADDS(PF(p, 0x84), PF(p, 0xE4));
    g = fn_80062090();
    if (PF(p, 0x84) < g) {
        PF(p, 0x84) = fn_80062090();
        (*n25)++;
        if ((s32)PH(e, 0x3E) == *n25) {
            if (or2) PW(e, 0x30) = PW(e, 0x30) | 2;
            PB(e, 0x34) = 2;
        }
    } else {
        PF(p, 0x80) = PPC_FADDS(PF(p, 0x80), PF(p, 0xE0));
        PF(p, 0x88) = PPC_FADDS(PF(p, 0x88), PF(p, 0xE8));
        PF(p, 0xE0) = PPC_FRSP(pt_dmul(PF(p, 0xE0), lbl_8027AB80.v));
        PF(p, 0xE8) = PPC_FRSP(pt_dmul(PF(p, 0xE8), lbl_8027AB80.v));
    }
}

/* tv · frsp(b + a·r/65536) · K (fmul con frA = a, fadd con frA = b; fmuls con frA = tv y luego K) */
static f32 pt_sc(f32 tv, f32 k, f64 a, f64 b, f64 r) {
    f32 s = PPC_FRSP(pt_dadd(b, pt_ddiv(pt_dmul(a, r), lbl_8027AB60.v)));

    return PPC_FMULS(k, PPC_FMULS(tv, s));
}

/* E+0x44 + 1 y ángulo fctiwz(182.04445 · ((n % 16) << 12) / 16) (rotlwi y srawi/addze del asm) */
static s32 pt_ang(u8* e) {
    s32 n, q;

    PS(e, 0x44) = (s32)((u32)PS(e, 0x44) + 1u);
    n = PS(e, 0x44);
    q = (s32)((u32)(n % 16) << 12) / 16;
    return PPC_FCTIWZ(PPC_FMULS(lbl_8027AB4C.v, PPC_FRSP((f64)q)));
}

/* ráfaga de P: +0xE0/+0xE8 = K·sen/cos(ángulo)·frsp(b + a·r/65536) (a = c1·E+0x118 − 0.6 con fmsub si fms) y +0xE4 =
 * frsp(c·(E+0x3E − E+0x44)/E+0x3E + d); K = el float de la tabla en +0xF05C */
static void pt_burst(u8* e, u8* p, f64 c1, int fms, f64 b, f64 c, f64 d) {
    s32 ang = pt_ang(e);
    u32 tb = lbl_8027703C.v;
    f64 r = (f64)(s32)HSD_Rand();
    s32 idx = (s32)((u32)ang + 2u) >> 2;
    f64 a = fms ? PPC_FMSUB(c1, PF(e, 0x118), lbl_8027AB50.v) : c1;
    f32 q;

    PF(p, 0xE0) = pt_sc(TBF(tb, ((u32)idx << 2) & 0xFFFC), TBF(tb, 0xF05C), a, b, r);
    q = PPC_FDIVS(PPC_FRSP((f64)(s32)((u32)PH(e, 0x3E) - (u32)PS(e, 0x44))), PPC_FRSP((f64)PH(e, 0x3E)));
    PF(p, 0xE4) = PPC_FRSP(PPC_FMADD(c, q, d));
    tb = lbl_8027703C.v;
    r = (f64)(s32)HSD_Rand();
    a = fms ? PPC_FMSUB(c1, PF(e, 0x118), lbl_8027AB50.v) : c1;
    PF(p, 0xE8) = pt_sc(TBF(tb, (((u32)idx + 0x1000u) << 2) & 0xFFFC), TBF(tb, 0xF05C), a, b, r);
}

/* posición interpolada entre +0x38.. y +0x2C.. con ((C8 − CA)/C8)² y +0xD0 entre E+0xE7 y +0xD4 */
static void pt_interp(u8* e, u8* p) {
    s32 b = PHS(p, 0xC8);
    s32 a = PHS(p, 0xCA);
    f32 w = PPC_FRSP((f64)(s32)((u32)b - (u32)a));
    f32 w2 = PPC_FMULS(w, w);
    f32 bb = PPC_FRSP((f64)(s32)((u32)b * (u32)b));
    f32 e7;

    PF(p, 0x80) = PPC_FADDS(PF(p, 0x38), PPC_FDIVS(PPC_FMULS(w2, PPC_FSUBS(PF(p, 0x2C), PF(p, 0x38))), bb));
    PF(p, 0x84) = PPC_FADDS(PF(p, 0x3C), PPC_FDIVS(PPC_FMULS(w2, PPC_FSUBS(PF(p, 0x30), PF(p, 0x3C))), bb));
    PF(p, 0x88) = PPC_FADDS(PF(p, 0x40), PPC_FDIVS(PPC_FMULS(w2, PPC_FSUBS(PF(p, 0x34), PF(p, 0x40))), bb));
    e7 = PPC_FRSP((f64)PB(e, 0xE7));
    PF(p, 0xD0) = PPC_FADDS(e7, PPC_FDIVS(PPC_FMULS(PPC_FRSP((f64)PHS(p, 0xCA)), PPC_FSUBS(PF(p, 0xD4), e7)),
                                          PPC_FRSP((f64)PHS(p, 0xC8))));
}

/* órbita: matriz del par k de lbl_80204F38 con el personaje de T y su traslación en v */
static void pt_k0(u8* t, s32 k, gf32* v) {
    u8* c = DP(u8, PW(t, 0xC));
    s32 i = PS(lbl_80204F38, (u32)k * 8);
    void* m = fn_80114B0C(DP(void, PW(c, 0x114)), DP(void, PW(c, 0x110)), i, i);

    fn_800EEBEC((f32*)(void*)v, (f32*)m);
}

/* posición de E: columna 3 de la matriz +0x50 girada (+0x88), y del suelo, y copia en +0x70 */
static void pt_epos(u8* t, u8* e) {
    fn_800F3410((f32*)(void*)(e + 0x64), 3, DP(f32, PW(e, 0x50)));
    fn_800E3ED4(e + 0x64, pt_angc(t), e + 0x88);
}

/* Bézier cuadrática de P (b1 + o1, b2 + o2 tras E+0x64 + P+0x44, girados) con u = +0xCA/+0xC8 hasta 1 (o hasta +0xEC) */
static void pt_bez(u8* t, u8* e, u8* p, gf32* b1, u32 o1, gf32* b2, u32 o2, int cl) {
    gf32 v38[3], v44[3], v50[3], a[3], b[3], c[3];
    f32 u, w;

    fn_800E3E58((void*)v38, e + 0x64, pt_angc(t), p + 0x44);
    fn_800E3E58((void*)v44, (void*)b1, pt_angc(t), p + o1);
    fn_800E3E58((void*)v50, (void*)b2, pt_angc(t), p + o2);
    u = PPC_FDIVS(PPC_FRSP((f64)PHS(p, 0xCA)), PPC_FRSP((f64)PHS(p, 0xC8)));
    if (cl) {
        if (u > PF(p, 0xEC)) u = PF(p, 0xEC);
    } else {
        if (lbl_8027ABC8.v < (f64)u) u = lbl_8027ABC4.v;
    }
    w = PPC_FSUBS(lbl_8027ABC4.v, u);
    fn_8007A7F4(a, v38, PPC_FMULS(w, w));
    fn_8007A7F4(b, v44, PPC_FMULS(PPC_FMULS(lbl_8027ABD0.v, w), u));
    fn_8007A7F4(c, v50, PPC_FMULS(u, u));
    fn_8007A81C(a, a, b);
    fn_8007A81C(VF(p, 0x80), a, c);
}

s32 fn_8012DD5C(void* data) {
    u8* t = (u8*)data;
    u8* p29 = NULL; /* r29 del asm: la última P tratada (el tipo 7 la usa tras su bucle) */
    gf32 v68[3], v74[3], v80[3], v8c[3], v98[3];
    s32 cnt = 0;
    u32 l;

    for (l = PW(t, 0x28); AW(l) != 1; l = AW(l + 8)) {
        u8* e = DP(u8, AW(l));
        s32 alive = 0; /* r28: P tratadas */
        s32 n25 = 0;   /* r25: P en el suelo o acabadas */
        u32 lp;
        f32 g;

        if (PW(e, 0x30) & 8) {
            cnt = 1;
            continue;
        }
        switch (PB(e, 0x34)) {
        case 2:
            for (lp = PW(e, 0x20); AW(lp) != 1; lp = AW(lp + 8)) {
                p29 = DP(u8, AW(lp));
                fn_8012D9FC(e, p29);
            }
            alive = 1;
            break;
        case 0:
        case 9: {
            s32 k = 0, j = 0;
            int nueve = PB(e, 0x34) == 9;

            pt_k0(t, 0, v68);
            PW(e, 0xC4) = PW(lbl_80204FD0, 0x0);
            for (lp = PW(e, 0x20); AW(lp) != 1; lp = AW(lp + 8), alive++) {
                u8* p = DP(u8, AW(lp));
                u32 st = PB(p, 0x28);

                p29 = p;
                if (st == 0) {
                    PHS(p, 0xC8) = (s16)(PHS(p, 0xC8) - 1);
                    if (PHS(p, 0xC8) < 0) {
                        if (nueve) {
                            fn_8007A81C(VF(p, 0x80), VF(p, 0x80), VF(p, 0xE0));
                            fn_8007A7F4(VF(p, 0xE0), VF(p, 0xE0), lbl_8027ABA8.v);
                        } else {
                            pt_e4(p);
                            fn_8007A788(VF(p, 0x80), VF(p, 0x80), VF(p, 0xE0));
                            g = fn_80062090();
                            if (PF(p, 0x84) < g) {
                                pt_burst(e, p, lbl_8027AB58.v, 1, lbl_8027AB50.v, lbl_8027AB70.v, lbl_8027AB68.v);
                                PF(p, 0xEC) = -pt_rk(lbl_8027AB78.v, lbl_8027AB78.v);
                                PF(p, 0x84) = fn_80062090();
                                PB(p, 0x28) = (u8)(PB(p, 0x28) + 1);
                            }
                        }
                    } else {
                        fn_8007A7F4(v74, VF(p, 0x8C), ((gf32*)(void*)(lbl_80204FD0 + k * 4))->v);
                        if (nueve) {
                            fn_800E3E58(p + 0x80, (void*)v68, pt_angc(t), (void*)v74);
                        } else {
                            fn_8007A81C(VF(p, 0x80), v68, v74);
                        }
                        fn_800E3ED4(p + 0x80, pt_angc(t), lbl_80213AF0 + k * 0xC);
                        pt_epos(t, e);
                        PF(e, 0x68) = fn_80062090();
                        dJointSetCharacterNoMotionDirection(VF(e, 0x70), VF(e, 0x64));
                        j++;
                        if (j >= (s32)PH(e, 0x38)) {
                            k++;
                            if (k >= 0x12) k = 0;
                            pt_k0(t, k, v68);
                            j = 0;
                        }
                    }
                } else if (st == 1 && !nueve) {
                    pt_fall(e, p, &n25, 1);
                }
                pt_cc(e, p);
                fn_8012D9FC(e, p);
            }
            break;
        }
        case 5:
            for (lp = PW(e, 0x20); AW(lp) != 1; lp = AW(lp + 8), alive++) {
                u8* p = DP(u8, AW(lp));

                p29 = p;
                switch (PB(p, 0x28)) {
                case 0:
                    PHS(p, 0xC8) = (s16)(PHS(p, 0xC8) - 1);
                    if (PHS(p, 0xC8) < 0) {
                        pt_e4(p);
                        fn_8007A788(VF(p, 0x80), VF(p, 0x80), VF(p, 0xE0));
                        PF(p, 0xCC) = PPC_FRSP(pt_dmul(fabs((f64)PF(p, 0xE4)), lbl_8027AB88.v));
                        PF(p, 0xCC) = fn_800E413C(PF(p, 0xCC), PF(e, 0xEC), PF(e, 0xF0));
                        if (alive == 0) {
                            fn_8007A788(VF(e, 0x64), VF(e, 0x64), VF(p, 0xE0));
                            g = fn_80062090();
                            if (PF(e, 0x68) < g) PF(e, 0x68) = fn_80062090();
                            dJointSetCharacterNoMotionDirection(VF(e, 0x70), VF(e, 0x64));
                        }
                        g = fn_80062090();
                        if (PF(p, 0x84) < g) {
                            PF(p, 0x84) = fn_80062090();
                            pt_burst(e, p, lbl_8027AB90.v, 1, lbl_8027AB50.v, lbl_8027AB98.v, lbl_8027AB68.v);
                            fn_8007A7F4(VF(p, 0xE0), VF(p, 0xE0), PF(e, 0x118));
                            PF(p, 0xEC) = -pt_rk(lbl_8027AB78.v, lbl_8027AB78.v);
                            PB(p, 0x28) = (u8)(PB(p, 0x28) + 1);
                        }
                    } else {
                        if (alive == 0) {
                            pt_epos(t, e);
                            dJointSetCharacterNoMotionDirection(VF(e, 0x70), VF(e, 0x64));
                        }
                        fn_8007A7F4(v74, VF(p, 0x8C), PF(e, 0xC4));
                        fn_800E3E58(p + 0x80, e + 0x64, pt_angc(t), (void*)v74);
                    }
                    break;
                case 1:
                    pt_fall(e, p, &n25, 1);
                    pt_cc(e, p);
                    break;
                default:
                    break;
                }
                fn_8012D9FC(e, p);
            }
            break;
        case 6:
            for (lp = PW(e, 0x20); AW(lp) != 1; lp = AW(lp + 8), alive++) {
                u8* p = DP(u8, AW(lp));

                p29 = p;
                switch (PB(p, 0x28)) {
                case 0:
                    if (PHS(p, 0xCA) < PHS(p, 0xC8)) {
                        PHS(p, 0xCA) = (s16)(PHS(p, 0xCA) + 1);
                        pt_interp(e, p);
                    } else {
                        PB(p, 0x28) = 1;
                        PHS(p, 0xCA) = 0;
                        PHS(p, 0xC8) = 6;
                    }
                    break;
                case 1:
                    PHS(p, 0xCA) = (s16)(PHS(p, 0xCA) + 1);
                    if (PHS(p, 0xCA) > PHS(p, 0xC8) || (PW(e, 0x30) & 1)) {
                        pt_e4(p);
                        fn_8007A788(VF(p, 0x80), VF(p, 0x80), VF(p, 0xE0));
                        if (alive == 0) {
                            fn_8007A788(VF(e, 0x70), VF(e, 0x70), VF(p, 0xE0));
                            g = fn_80062090();
                            if (PF(e, 0x74) < g) PF(e, 0x74) = fn_80062090();
                        }
                        g = fn_80062090();
                        if (PF(p, 0x84) < g) {
                            pt_burst(e, p, lbl_8027ABA0.v, 0, lbl_8027AB50.v, lbl_8027AB98.v, lbl_8027AB98.v);
                            PF(p, 0xEC) = -pt_rk(lbl_8027AB78.v, lbl_8027AB78.v);
                            PF(p, 0x84) = fn_80062090();
                            PB(p, 0x28) = (u8)(PB(p, 0x28) + 1);
                        }
                    }
                    break;
                case 2:
                    pt_fall(e, p, &n25, 0);
                    break;
                default:
                    break;
                }
                pt_cc(e, p);
                fn_8012D9FC(e, p);
            }
            break;
        case 8:
            for (lp = PW(e, 0x20); AW(lp) != 1; lp = AW(lp + 8), alive++) {
                u8* p = DP(u8, AW(lp));

                p29 = p;
                if (PB(p, 0x28) == 0) {
                    if (PHS(p, 0xCA) < PHS(p, 0xC8)) {
                        PHS(p, 0xCA) = (s16)(PHS(p, 0xCA) + 1);
                        pt_interp(e, p);
                    } else {
                        n25++;
                        if ((s32)PH(e, 0x3E) == n25) {
                            PW(e, 0x30) = PW(e, 0x30) | 2;
                            PB(e, 0x34) = 2;
                        }
                    }
                }
                pt_cc(e, p);
                fn_8012D9FC(e, p);
            }
            break;
        case 7:
            PF(e, 0x110) = PPC_FSUBS(PF(e, 0x110), PF(e, 0x108));
            fn_8007A81C(VF(e, 0x64), VF(e, 0x64), VF(e, 0x10C));
            dJointSetCharacterNoMotionDirection(VF(e, 0x70), VF(e, 0x64));
            for (lp = PW(e, 0x20); AW(lp) != 1; lp = AW(lp + 8)) {
                u8* p = DP(u8, AW(lp));

                p29 = p;
                switch (PB(p, 0x28)) {
                case 0:
                    PHS(p, 0xC8) = (s16)(PHS(p, 0xC8) - 1);
                    if (PHS(p, 0xC8) >= 0) break;
                    fn_8007A81C(VF(p, 0x80), VF(p, 0x80), VF(p, 0xE0));
                    fn_8007A7F4(VF(p, 0xE0), VF(p, 0xE0), lbl_8027ABAC.v);
                    g = fn_80062090();
                    if (!(PF(p, 0x84) < g)) break;
                    if (!(PF(p, 0xE4) <= lbl_8027AB30.v)) break;
                    PF(p, 0x84) = fn_80062090();
                    pt_burst(e, p, lbl_8027ABB8.v, 0, lbl_8027ABB0.v, lbl_8027AB98.v, lbl_8027AB68.v);
                    PF(p, 0xEC) = -pt_rk(lbl_8027AB78.v, lbl_8027AB78.v);
                    PB(p, 0x28) = (u8)(PB(p, 0x28) + 1);
                    break;
                case 1:
                    pt_fall(e, p, &n25, 0);
                    break;
                default:
                    break;
                }
            }
            if (p29 != NULL) { /* el asm usa r29 sin mirar (con ninguna P vista, el del llamador) */
                pt_cc(e, p29);
                fn_8012D9FC(e, p29);
            }
            alive = 1;
            break;
        case 1:
            if ((PW(lbl_8022342C, 0x34) & 7) == 0) {
                fn_800F3410((f32*)(void*)(e + 0x7C), 3, DP(f32, PW(e, 0x54)));
                fn_800E3ED4(e + 0x7C, pt_angc(t), e + 0x94);
                PF(e, 0x80) = fn_80062090();
            }
            fn_800E3F50(e + 0x64, e + 0x7C, PF(e, 0xD8), PF(e, 0xDC), PF(e, 0xE0));
            dJointSetCharacterNoMotionDirection(VF(e, 0x70), VF(e, 0x64));
            for (lp = PW(e, 0x20); AW(lp) != 1; lp = AW(lp + 8), alive++) {
                u8* p = DP(u8, AW(lp));

                p29 = p;
                PHS(p, 0xCA) = (s16)(PHS(p, 0xCA) + 1);
                fn_8007A81C(VF(p, 0x80), VF(e, 0x64), VF(p, 0x44));
                if (PHS(p, 0xCA) > PHS(p, 0xC8)) {
                    PB(e, 0x34) = 3;
                    PF(e, 0xD8) = lbl_8027ABC0.v;
                    PH(p, 0xC8) = (u16)(((HSD_Rand() & 0xFFFFu) * 0xA) / 0x10000 + 0xF);
                }
                pt_cc(e, p);
                fn_8012D9FC(e, p);
            }
            break;
        case 3:
            for (lp = PW(e, 0x20); AW(lp) != 1; lp = AW(lp + 8), alive++) {
                u8* p = DP(u8, AW(lp));

                p29 = p;
                PHS(p, 0xCA) = (s16)(PHS(p, 0xCA) + 1);
                PF(p, 0xD0) = PPC_FSUBS(PF(p, 0xD0), PF(p, 0xD4));
                PF(p, 0x84) = PPC_FADDS(PF(p, 0x84), PF(e, 0xD8));
                if (PF(p, 0xD0) <= lbl_8027AB30.v) {
                    fn_800EEC18(p + 0x18);
                    fn_800EEC18(p);
                    fn_800EED0C(p, p + 0xC, t + 0x44);
                }
                fn_8012D9FC(e, p);
            }
            break;
        case 4:
            fn_800F3410((f32*)(void*)v74, 3, DP(f32, PW(e, 0x54)));
            fn_800E3ED4((void*)v74, pt_angc(t), e + 0x94);
            fn_800F3410((f32*)(void*)v80, 3, DP(f32, PW(e, 0x58)));
            fn_800E3ED4((void*)v80, pt_angc(t), e + 0xA0);
            fn_800F3410((f32*)(void*)v8c, 3, DP(f32, PW(e, 0x5C)));
            fn_800E3ED4((void*)v8c, pt_angc(t), e + 0xAC);
            fn_800F3410((f32*)(void*)v98, 3, DP(f32, PW(e, 0x60)));
            fn_800E3ED4((void*)v98, pt_angc(t), e + 0xB8);
            for (lp = PW(e, 0x20); AW(lp) != 1; lp = AW(lp + 8), alive++) {
                u8* p = DP(u8, AW(lp));

                p29 = p;
                PHS(p, 0xCA) = (s16)(PHS(p, 0xCA) + 1);
                switch (PB(p, 0x28)) {
                case 1:
                    pt_bez(t, e, p, v74, 0x50, v80, 0x5C, 0);
                    break;
                case 2:
                    pt_bez(t, e, p, v8c, 0x68, v98, 0x74, 0);
                    break;
                case 3:
                    pt_bez(t, e, p, v74, 0x50, v80, 0x5C, 1);
                    break;
                case 4:
                    pt_bez(t, e, p, v8c, 0x68, v98, 0x74, 1);
                    break;
                default:
                    break;
                }
                if (PHS(p, 0xCA) >= PHS(p, 0xC8)) {
                    n25++;
                    if (n25 >= (s32)PH(e, 0x3E)) PB(e, 0x34) = 2;
                }
                pt_cc(e, p);
                fn_8012D9FC(e, p);
            }
            break;
        default: /* > 9: sin pasos, la E acaba */
            break;
        }
        if (alive == 0) {
            fn_800EEC18(e);
            fn_800EED0C(e, e + 0xC, t + 0x2C);
        } else {
            cnt++;
        }
    }
    return cnt;
}
#undef PW
#undef PS
#undef PH
#undef PHS
#undef PB
#undef PF
#undef VF
#undef AW
#undef TBF

/* RKO (16/10/26 19:11) — T5.68: el dibujo del efecto de fn_80131D18 (fn_8012D7A0 lo llama con el efecto activo; con los pasos ya
 * en C, la ejecución larga sin mando los alcanza 813 veces cada uno), desde el asm. Es el gemelo de fn_8011C348 y
 * fn_8011BFC0 (code_80115dbc.c):
 *  - fn_8012D5A0(cobj, T): estado de GX (un canal, mezcla 1/4/5, colores lbl_8027AB20/24, textura del fichero T+0x10,
 *    matriz de textura identidad y de posición la de vista del CObj), como fn_8011C348;
 *  - fn_8012D320(cobj, T): por cada E activa sin el 8 de +0x30, las 4 esquinas ±E+0xE8 (fn_800E3D88) y, por cada P
 *    suya, un quad en la FIFO: esquinas escaladas por P+0xCC · P+0xF4, giradas P+0xF8 y orientadas a la cámara
 *    (fn_800E38A4, code_800d9434.c) sumadas a P+0x80..; color E+0xE4..E+0xE6, alfa fctiwz(P+0xD0) y el índice de la
 *    esquina. Las esquinas q se ponen a 0 antes de la llamada: fn_800E38A4 escribe las 12 (no cambia nada), pero así
 *    el C no lee basura del host mientras fn_800E38A4 siga en stub. */
#include "game/sdk.h"
#include "sysdolphin/initialize.h"
extern const GXColor lbl_8027AB20; /* 0xFFFFFFFF */
extern const GXColor lbl_8027AB24; /* 0xFFFFFFFF */
void PSMTXIdentity(f32* m);
void fn_800E592C(void* tex, s32 img, s32 tlut, s32 map, s32 wrap); /* eft_main.c */
void fog_disable(void);
void GXSetNumChans(u8 n);
void GXSetChanCtrl(s32 chan, u8 enable, s32 amb_src, s32 mat_src, u32 light_mask, s32 diff_fn, s32 attn_fn);
void GXSetChanAmbColor(s32 chan, GXColor color);
void GXSetChanMatColor(s32 chan, GXColor color);
void GXSetZMode(u8 enable, int func, u8 update);
void GXSetBlendMode(s32 type, s32 src, s32 dst, s32 op);
void GXSetNumTexGens(u8 n);
void GXSetTexCoordGen2(u32 dst, u32 func, u32 src, u32 mtx, u8 normalize, u32 pt_mtx);
void GXSetNumTevStages(u8 n);
void GXSetTevOrder(u32 stage, u32 coord, u32 map, u32 color);
void GXSetTevColorOp(u32 stage, s32 op, u32 bias, u32 scale, u32 clamp, u32 out_reg);
void GXSetTevAlphaOp(u32 stage, s32 op, u32 bias, u32 scale, u32 clamp, u32 out_reg);
void GXSetTevColorIn(u32 stage, u32 a, u32 b, u32 c, u32 d);
void GXSetTevAlphaIn(u32 stage, u32 a, u32 b, u32 c, u32 d);
void GXSetZCompLoc(u8 before_tex);
void GXSetAlphaCompare(int c0, u8 r0, int op, int c1, u8 r1);
void GXSetColorUpdate(u8 on);
void GXSetAlphaUpdate(u8 on);
void GXLoadTexMtxImm(void* mtx, u32 id, s32 type);
void fn_800E3D88(void* out, f32 w, f32 h);                       /* code_800d9434.c: esquinas ±w, ±h */
void fn_800E38A4(void* cobj, void* q, void* out, void* k, f32 ang); /* code_800d9434.c: esquinas orientadas */

/* RKO (23/10/26 19:30) — T7.7: escrituras en la FIFO de GX (en el DOL, 0xCC008000) → escritor común del port
 * (guest/gxfifo.h: descartar, búfer o gancho); ppcdiff --fifo sigue enganchando estos shims */
#include "guest/gxfifo.h"
static void pt_fifo_f32(f32 v) { gxfifo_f32(v); }
static void pt_fifo_u8(u8 v) { gxfifo_u8(v); }

void fn_8012D5A0(void* cobj, void* data) {
    u8* t = (u8*)data;
    gf32 m[12];

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 1, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 0, 2, 2);
    GXSetChanAmbColor(4, lbl_8027AB20);
    GXSetChanMatColor(4, lbl_8027AB24);
    GXSetZMode(1, 1, 0);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 0xF, 8, 0xA, 0xF);
    GXSetTevAlphaIn(0, 7, 4, 5, 7);
    GXSetNumTevStages(1);
    fn_800E592C(DP(void, ((gu32*)(DP(u8, ((gu32*)(t + 0x10))->v) + 0x4))->v), 0, 0, 0, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(0);
    PSMTXIdentity((f32*)m);
    GXLoadTexMtxImm((void*)m, 0x1E, 1);
    HSD_CObjGetViewingMtx(cobj, (f32(*)[4])m);
    GXLoadPosMtxImm((f32(*)[4])m, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    fog_disable();
}

void fn_8012D320(void* cobj, void* data) {
    u8* t = (u8*)data;
    u32 l, lp;

    for (l = ((gu32*)(t + 0x28))->v; DP(gu32, l)->v != 1; l = DP(gu32, l + 8)->v) {
        u8* e = DP(u8, DP(gu32, l)->v);
        gf32 q4[12];

        if (((gu32*)(e + 0x30))->v & 8) continue;
        fn_800E3D88((void*)q4, ((gf32*)(e + 0xE8))->v, ((gf32*)(e + 0xE8))->v);
        for (lp = ((gu32*)(e + 0x20))->v; DP(gu32, lp)->v != 1; lp = DP(gu32, lp + 8)->v) {
            u8* p = DP(u8, DP(gu32, lp)->v);
            gf32 k[3], q[12];
            f32 v[12], s;
            u8 al;
            s32 i;

            s = PPC_FMULS(((gf32*)(p + 0xCC))->v, ((gf32*)(p + 0xF4))->v);
            k[0].v = s;
            k[1].v = s;
            k[2].v = s;
            al = (u8)PPC_FCTIWZ(((gf32*)(p + 0xD0))->v);
            memset((void*)q, 0, sizeof(q));
            fn_800E38A4(cobj, (void*)q4, (void*)q, (void*)k, PPC_FRSP((f64)((gs32*)(p + 0xF8))->v));
            for (i = 0; i < 12; i++) v[i] = PPC_FADDS(((gf32*)(p + 0x80 + 4 * (i % 3)))->v, q[i].v);
            GXBegin(0x80, 0, 4);
            for (i = 0; i < 4; i++) {
                pt_fifo_f32(v[3 * i + 0]);
                pt_fifo_f32(v[3 * i + 1]);
                pt_fifo_f32(v[3 * i + 2]);
                pt_fifo_u8(((gu8*)(e + 0xE4))->v);
                pt_fifo_u8(((gu8*)(e + 0xE5))->v);
                pt_fifo_u8(((gu8*)(e + 0xE6))->v);
                pt_fifo_u8(al);
                pt_fifo_u8((u8)i);
            }
        }
    }
}
/* RKO (16/10/26 19:05) — T5.68 (personajes, bloque para code_80129894.c, fichero del trabajo «escenarios»): fn_80132208,
 * manejador de lbl_80212868 (eventos de escena del 0x2A/00, despachado con (seq, b, pc)), desde el asm. 28 640 llamadas
 * en tools/pad/chr_vs_sin_kib.pad (Shino contra Kiba): por cada par (id, parámetro) de lbl_80204F38 hasta id = -1, con la
 * posición de lbl_80213AF0 (3 floats por par, copiados en crudo con lfs/stfs), GameState +0x860 = b, +0x864 = su
 * compañero (+0x954, o +0x40 si es 0), +0x60 = parámetro, +0x64 = id, +0x68 = 0, +0x6C = 0x400, +0x460 = 1.0,
 * +0xAE0..+0xAE8 = la posición, +0x70/+0x74 = pc[0]/pc[1] y evento 0 en +0x58; mensaje 0x800 a las tareas de prioridad
 * 0x10, una vez por par. Sigue en pc + 2. */
struct _SEQ_T;
extern u8 lbl_80204F38[];          /* .rodata: pares (id, parámetro), fin con id = -1 */
extern u8 lbl_80213AF0[];          /* .data: posición (3 floats) por par */
extern const gf32 lbl_8027ABC4;    /* 1.0 */
int TskSendMsgTOT(int prio, int msg, int cnt);
unsigned int* fn_80132208(struct _SEQ_T* seq, void* b, unsigned int* pc);

#define E80132208_W(p, o) (((gu32*)((u8*)(p) + (o)))->v)
unsigned int* fn_80132208(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* g = lbl_8022342C;
    u32 alt = E80132208_W(b, 0x954), e = GADDR(lbl_80204F38), v = GADDR(lbl_80213AF0);
    u32 one = ((const gu32*)(const void*)&lbl_8027ABC4)->v;

    (void)seq;
    if (alt == 0) alt = E80132208_W(b, 0x40);
    for (;; e += 8, v += 0xC) {
        u32 id = E80132208_W(DP(u8, e), 0x0), prm;

        if ((s32)id == -1) break;
        prm = E80132208_W(DP(u8, e), 0x4);
        E80132208_W(g, 0x860) = GADDR(b);
        E80132208_W(g, 0x864) = alt;
        E80132208_W(g, 0x60) = prm;
        E80132208_W(g, 0x64) = id;
        E80132208_W(g, 0x68) = 0;
        E80132208_W(g, 0x6C) = 0x400;
        E80132208_W(g, 0x460) = one;
        E80132208_W(g, 0xAE0) = E80132208_W(DP(u8, v), 0x0);
        E80132208_W(g, 0xAE4) = E80132208_W(DP(u8, v), 0x4);
        E80132208_W(g, 0xAE8) = E80132208_W(DP(u8, v), 0x8);
        E80132208_W(g, 0x70) = ((gu32*)pc)[0].v;
        E80132208_W(g, 0x74) = ((gu32*)pc)[1].v;
        E80132208_W(g, 0x58) = 0;
        TskSendMsgTOT(0x10, 0x800, 1);
    }
    return pc + 2;
}
#undef E80132208_W
/* RKO (21/10/26 19:21) — T5.71 s2: fn_8012BB74(T, d), arranque del efecto de partículas de fn_8012CEEC por el mensaje
 * 0x800 del evento 0x47F con GameState +0x64 = 0 (fn_8012CC1C; lo mandan los proyectiles de fn_8013FE48 con el
 * descriptor en +0x864), desde el asm. Se alcanzaba como stub en sg4_vscom (en stub devolvía 0 y el efecto acababa).
 * d: +0x0 nº de entradas; entradas de 0x24 B desde d (+0x4 tipo, +0x8, +0xC, +0x10 escala, +0x14..+0x17 bytes, +0x18/
 * +0x1C huecos, +0x20/+0x24 anchos). Normal N = cámara (fn_8001D71C(0): +0x24 ojo, +0x28 interés, posiciones en +0xC)
 * ojo − interés normalizado (PSVECMag; con módulo 0, x + 1e-5 y otra vez), cambiado de signo según el bit 0x4 del
 * +0x0 del +0x114 de c = T+0xC (con c+0x878 ≠ 0, sin el bit). Recorre los nodos libres hacia atrás (centinela T+0x48,
 * enlace +0x18, anterior en +0x8) saltando los que tienen el 0x20 de +0x24 (sin gastar entrada); cada nodo n gasta una
 * entrada (aunque se descarte) y la cuenta se mira después (con 0 entradas se procesa una). Por tipo:
 *  - el dueño o = c+0x40 (0, 1, 9) o c+0x954 (2, 3) va a T+0x10; o = 0 descarta la entrada; otros tipos, nada;
 *  - 0 y 2 / 1 y 3: n+0x28 tipo, +0x24, +0xD8, +0xD0 = 0.1·escala·0.5 (fmul en doble), bytes +0x121..+0x124, +0x34/
 *    +0x38 = matrices de los huecos +0x18 de c y +0x1C de o (fn_80114B0C, sin alternativa), +0xA4/+0xA8 = 0.1·anchos,
 *    +0x3C..+0x50 = 0, puntos A y B (PSMTXMultVec de +0x3C/+0x48) y A en las +0x24 de T entradas de 0xC B de +0x54;
 *    D = B − A unitario, C = D × N unitario (fmsubs) y el segmento: tipos 0/2, +0xAC = B + 0.5·(A − B) − a·C + b·N;
 *    tipos 1/3, +0xAC = B + 0.33·(A − B) − a·C + b·N y +0xB8 = B + 0.66·(A − B) + a·C − b·N (a = +0xA4, b = +0xA8);
 *  - 9: +0x2C = 1, +0xDC = 0, +0xE0 = d+0xC (en crudo), +0x138 = 0 y n encadenado en GameState +0x860 (+0x168 el
 *    anterior), +0x30 = GameState +0x68, +0x139 = el byte bajo de +0x6C; recoge hasta 9 objetos de las 4 listas de
 *    lbl_802261C8 (siguiente en +0xC, objeto en +0x0) con el bit 0x1 y sin 0x01000000 ni 0x10 en su +0x0 y busca el de
 *    +0x4 = n+0x139 (pasa a ser el dueño: T+0x10 y +0x139 = su +0x4); sin ninguno (y sin otro antes en esta llamada:
 *    r23), devuelve 0; A y B = traslaciones de las matrices, girados con −fn_80042254(A − B) (fn_800E3ED4), A en las
 *    entradas, +0x120 = 0, fn_800E3E58(+0xE4, B releído, −fn_80042254(A − B), +0x48) y +0x98..+0xA0 = A;
 *  - n pasa de libre a activo (centinela T+0x3C, enlace +0xC; ea_unlink/ea_append). Devuelve 1.
 * r23 (la marca «encontrado» del tipo 9) no se inicia en el asm: es la del llamador, y en la cadena real (main →
 * GAME_Battle → TsksExec → SEQ_Task → SEQ_Exec → 0x20 → fn_80054AE4 → fn_801074C0 → fn_8010742C → fn_8013FE48 →
 * TskSendMsg → fn_8012CC1C) nadie escribe r23 desde __init_registers, que lo deja a 0: aquí empieza en 0, como en
 * ppcdiff (no volátiles a cero). Las cuentas en doble (fmul) van con el NaN de frA y frsp; las de simple con PPC_*;
 * las copias lfs/stfs, en crudo. Sin parches de SCON4 en el rango. */
extern const gf32 lbl_8027AA8C;    /* 0.0 */
extern const gf32 lbl_8027AA94;    /* 1.0 */
extern const gf32 lbl_8027AA98;    /* 0.00001 */
extern const gf32 lbl_8027AAEC;    /* 0.5 */
extern const gf64 lbl_8027AB00;    /* 0.1 (doble) */
extern const gf64 lbl_8027AB08;    /* 0.5 (doble) */
extern const gf32 lbl_8027AB10;    /* 0.33 */
extern const gf32 lbl_8027AB14;    /* 0.66 */
extern u8 lbl_802261C8[];          /* 4 listas de objetos (siguiente en +0xC desde la cabeza) */
void* fn_8001D71C(s32 i);
f32 PSVECMag(const void* v);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
s32 fn_80042254(gf32* v);
void fn_800E3ED4(void* out, s32 ang, void* v);
void fn_800E3E58(void* out, void* base, s32 ang, void* v);
s32 fn_8012BB74(void* t, u32 p);

#define BB_W(p, o)  (((gu32*)((u8*)(p) + (o)))->v)
#define BB_S(p, o)  (((gs32*)((u8*)(p) + (o)))->v)
#define BB_B(p, o)  (((gu8*)((u8*)(p) + (o)))->v)
#define BB_F(p, o)  (((gf32*)((u8*)(p) + (o)))->v)
#define BB_AW(a, o) (DP(gu32, (u32)(a) + (u32)(o))->v)   /* palabra en una dirección de consola */
#define BB_AF(a, o) (DP(gf32, (u32)(a) + (u32)(o))->v)

/* frsp(k · x) con fmul en doble (frA = k) */
static f32 bb74_k(f64 k, f32 x) {
    return PPC_FRSP(ppcfp_nan2(k * (f64)x, k, (f64)x));
}

/* d = v / |v| (PSVECMag; con |v| = 0 —fcmpu, un NaN no entra—, v.x + 1e-5 y otra vez); d puede ser v */
static void bb74_unit(gf32* v, gf32* d) {
    f32 m = PSVECMag((void*)v);
    f32 k;

    if (lbl_8027AA8C.v == m) {
        v[0].v = PPC_FADDS(v[0].v, lbl_8027AA98.v);
        m = PSVECMag((void*)v);
    }
    k = PPC_FDIVS(lbl_8027AA94.v, m);
    d[0].v = PPC_FMULS(v[0].v, k);
    d[1].v = PPC_FMULS(v[1].v, k);
    d[2].v = PPC_FMULS(v[2].v, k);
}

/* tres palabras en crudo (lfs/stfs) */
static void bb74_cp3(gf32* d, const gf32* s) {
    ((gu32*)(void*)d)[0].v = ((const gu32*)(const void*)s)[0].v;
    ((gu32*)(void*)d)[1].v = ((const gu32*)(const void*)s)[1].v;
    ((gu32*)(void*)d)[2].v = ((const gu32*)(const void*)s)[2].v;
}

/* A en las T+0x24 entradas de 0xC B de n+0x54 (las dos se releen en cada vuelta; cmpw con signo) */
static void bb74_fill(u8* t, u8* n, gf32* a) {
    s32 i;

    for (i = 0; i < BB_S(t, 0x24); i++) bb74_cp3(DP(gf32, BB_W(n, 0x54) + (u32)i * 0xCu), a);
}

/* traslación (+0xC, +0x1C, +0x2C) de la matriz m, en crudo */
static void bb74_trans(gf32* d, u32 m) {
    ((gu32*)(void*)d)[0].v = BB_AW(m, 0xC);
    ((gu32*)(void*)d)[1].v = BB_AW(m, 0x1C);
    ((gu32*)(void*)d)[2].v = BB_AW(m, 0x2C);
}

/* p[0..2] += v · k (fmuls con frA = v; fadds con frA = p, releído) */
static void bb74_addk(u8* n, u32 o, const gf32* v, f32 k) {
    f32 x = PPC_FMULS(v[0].v, k), y = PPC_FMULS(v[1].v, k), z = PPC_FMULS(v[2].v, k);

    BB_F(n, o) = PPC_FADDS(BB_F(n, o), x);
    BB_F(n, o + 4) = PPC_FADDS(BB_F(n, o + 4), y);
    BB_F(n, o + 8) = PPC_FADDS(BB_F(n, o + 8), z);
}

/* p[0..2] = B + K·(A − B) (fsubs y fmadds) */
static void bb74_lerp(u8* n, u32 o, const gf32* a, const gf32* b, f32 k) {
    BB_F(n, o) = PPC_FMADDS(k, PPC_FSUBS(a[0].v, b[0].v), b[0].v);
    BB_F(n, o + 4) = PPC_FMADDS(k, PPC_FSUBS(a[1].v, b[1].v), b[1].v);
    BB_F(n, o + 8) = PPC_FMADDS(k, PPC_FSUBS(a[2].v, b[2].v), b[2].v);
}

/* cabecera común de n con la entrada d (el asm escribe en este orden; tipo 9 aparte) */
static void bb74_hdr(u8* n, u8* d) {
    BB_W(n, 0x28) = BB_W(d, 0x4);
    BB_W(n, 0x24) = BB_W(d, 0x8);
    BB_W(n, 0xD4) = 0;
}

/* +0xD0 = frsp((0.1 · d+0x10) · 0.5) en doble, los 4 bytes de d+0x14 y +0x128 = -1 */
static void bb74_bytes(u8* n, u8* d) {
    f64 s = (f64)BB_F(d, 0x10);
    f64 x = ppcfp_nan2(lbl_8027AB00.v * s, lbl_8027AB00.v, s);

    BB_F(n, 0xD0) = PPC_FRSP(ppcfp_nan2(x * lbl_8027AB08.v, x, lbl_8027AB08.v));
    BB_B(n, 0x121) = BB_B(d, 0x14);
    BB_B(n, 0x122) = BB_B(d, 0x15);
    BB_B(n, 0x123) = BB_B(d, 0x16);
    BB_B(n, 0x124) = BB_B(d, 0x17);
    BB_W(n, 0x128) = 0xFFFFFFFFu;
}

static void bb74_zero6(u8* n) {
    u32 o;

    for (o = 0x3C; o <= 0x50; o += 4) BB_F(n, o) = lbl_8027AA8C.v;
}

/* tipos 0-3: todo menos el segmento; deja A, B y C (D × N unitario) */
static void bb74_ab(u8* t, u8* n, u8* d, u8* c, u32 m25, u32 m26, const gf32* nv, gf32* a, gf32* b, gf32* cr) {
    gf32 dv[3];
    f32 dx, dy, dz;

    BB_W(n, 0x2C) = 0;
    bb74_hdr(n, d);
    BB_W(n, 0xD8) = BB_W(d, 0xC);
    bb74_bytes(n, d);
    BB_W(n, 0x34) = GADDR(fn_80114B0C(DP(void, BB_W(c, 0x114)), DP(void, BB_W(c, 0x110)), BB_S(d, 0x18), -1));
    BB_W(n, 0x38) = GADDR(fn_80114B0C(DP(void, m25), DP(void, m26), BB_S(d, 0x1C), -1));
    BB_F(n, 0xA4) = bb74_k(lbl_8027AB00.v, BB_F(d, 0x20));
    BB_F(n, 0xA8) = bb74_k(lbl_8027AB00.v, BB_F(d, 0x24));
    BB_F(n, 0x164) = lbl_8027AA8C.v;
    BB_F(n, 0x12C) = lbl_8027AA94.v;
    BB_W(n, 0x30) = 0xFFFFFFFFu;
    bb74_zero6(n);
    PSMTXMultVec(DP(f32, BB_W(n, 0x34)), n + 0x3C, (void*)a);
    PSMTXMultVec(DP(f32, BB_W(n, 0x38)), n + 0x48, (void*)b);
    bb74_fill(t, n, a);
    dv[0].v = PPC_FSUBS(b[0].v, a[0].v);
    dv[1].v = PPC_FSUBS(b[1].v, a[1].v);
    dv[2].v = PPC_FSUBS(b[2].v, a[2].v);
    bb74_unit(dv, dv);
    dx = dv[0].v;
    dy = dv[1].v;
    dz = dv[2].v;
    cr[0].v = PPC_FMSUBS(dy, nv[2].v, PPC_FMULS(dz, nv[1].v));
    cr[2].v = PPC_FMSUBS(dx, nv[1].v, PPC_FMULS(dy, nv[0].v));
    cr[1].v = PPC_FMSUBS(dz, nv[0].v, PPC_FMULS(dx, nv[2].v));
    bb74_unit(cr, cr);
}

s32 fn_8012BB74(void* data, u32 p) {
    u8* t = (u8*)data;
    u8* gs = lbl_8022342C;
    u8* c = DP(u8, BB_W(t, 0xC));                 /* r27 */
    u8* cam = (u8*)fn_8001D71C(0);
    u32 d = p;                                    /* r30: entrada actual; p (r22) da la cuenta */
    u32 l;                                        /* r29: enlace del nodo libre */
    u32 m25 = 0, m26 = 0;                         /* r25/r26: +0x114/+0x110 del dueño */
    s32 k = 0, found = 0;                         /* r24; r23 (ver arriba) */
    gf32 v[3], nv[3];

    {
        u8* it = DP(u8, BB_W(cam, 0x28));
        u8* ey = DP(u8, BB_W(cam, 0x24));

        v[0].v = PPC_FSUBS(BB_F(ey, 0xC), BB_F(it, 0xC));
        v[1].v = PPC_FSUBS(BB_F(ey, 0x10), BB_F(it, 0x10));
        v[2].v = PPC_FSUBS(BB_F(ey, 0x14), BB_F(it, 0x14));
    }
    bb74_unit(v, nv);
    if (BB_W(c, 0x878) != 0) {
        if (!(BB_AW(BB_W(c, 0x114), 0x0) & 4)) {
            nv[0].v = -nv[0].v;
            nv[1].v = -nv[1].v;
            nv[2].v = -nv[2].v;
        }
    } else if (BB_AW(BB_W(c, 0x114), 0x0) & 4) {
        nv[0].v = -nv[0].v;
        nv[1].v = -nv[1].v;
        nv[2].v = -nv[2].v;
    }
    for (l = BB_W(t, 0x50); BB_AW(l, 0x0) != 1; l = BB_AW(l, 0x8)) {
        u8* n = DP(u8, BB_AW(l, 0x0));
        u8* de;
        s32 ty;

        if (BB_W(n, 0x24) & 0x20) continue;
        de = DP(u8, d);
        ty = BB_S(de, 0x4);
        if ((ty >= 0 && ty <= 3) || ty == 9) {
            u32 o = (ty == 2 || ty == 3) ? BB_W(c, 0x954) : BB_W(c, 0x40);

            BB_W(t, 0x10) = o;
            if (o == 0) goto next;
            m26 = BB_AW(BB_W(t, 0x10), 0x110);
            m25 = BB_AW(BB_W(t, 0x10), 0x114);
        }
        switch (BB_S(de, 0x4)) {
        case 0:
        case 2: {
            gf32 a[3], b[3], cr[3];

            bb74_ab(t, n, de, c, m25, m26, nv, a, b, cr);
            bb74_lerp(n, 0xAC, a, b, lbl_8027AAEC.v);
            bb74_addk(n, 0xAC, cr, -BB_F(n, 0xA4));
            bb74_addk(n, 0xAC, nv, BB_F(n, 0xA8));
            ea_unlink(GADDR(n) + 0x18);
            ea_append(t, 0x3C, GADDR(n) + 0xC, GADDR(n));
            break;
        }
        case 1:
        case 3: {
            gf32 a[3], b[3], cr[3];

            bb74_ab(t, n, de, c, m25, m26, nv, a, b, cr);
            bb74_lerp(n, 0xAC, a, b, lbl_8027AB10.v);
            bb74_addk(n, 0xAC, cr, -BB_F(n, 0xA4));
            bb74_addk(n, 0xAC, nv, BB_F(n, 0xA8));
            bb74_lerp(n, 0xB8, a, b, lbl_8027AB14.v);
            bb74_addk(n, 0xB8, cr, BB_F(n, 0xA4));
            bb74_addk(n, 0xB8, nv, -BB_F(n, 0xA8));
            ea_unlink(GADDR(n) + 0x18);
            ea_append(t, 0x3C, GADDR(n) + 0xC, GADDR(n));
            break;
        }
        case 9: {
            gf32 a[3], b[3], e[3];
            u32 q, i, cnt, ang;

            BB_W(n, 0x2C) = 1;
            bb74_hdr(n, de);
            BB_F(n, 0xDC) = lbl_8027AA8C.v;
            BB_W(n, 0xE0) = BB_W(de, 0xC);
            bb74_bytes(n, de);
            BB_F(n, 0xA4) = bb74_k(lbl_8027AB00.v, BB_F(de, 0x20));
            BB_F(n, 0xA8) = bb74_k(lbl_8027AB00.v, BB_F(de, 0x24));
            BB_F(n, 0x12C) = lbl_8027AA94.v;
            BB_F(n, 0x164) = lbl_8027AA8C.v;
            BB_B(n, 0x138) = 0;
            BB_W(n, 0x168) = BB_W(gs, 0x860);
            BB_W(gs, 0x860) = GADDR(n);
            BB_W(n, 0x30) = BB_W(gs, 0x68);
            BB_B(n, 0x139) = (u8)BB_W(gs, 0x6C);
            bb74_zero6(n);
            for (q = 0; q < 4; q++) {
                u32 e2;

                for (e2 = BB_AW(BB_AW(GADDR(lbl_802261C8) + q * 4u, 0x0), 0xC); e2 != 0; e2 = BB_AW(e2, 0xC)) {
                    u32 ob = BB_AW(e2, 0x0), f;

                    if (ob == 0) continue;
                    f = BB_AW(ob, 0x0);
                    if ((f & 0x01000000) || !(f & 1) || (f & 0x10)) continue;
                    BB_W(n, 0x140 + (u32)BB_B(n, 0x138) * 4u) = ob;
                    BB_B(n, 0x138) = (u8)(BB_B(n, 0x138) + 1);
                    if (BB_B(n, 0x138) >= 9) goto scanned;
                }
            }
        scanned:
            cnt = BB_B(n, 0x138);
            for (i = 0; i < cnt; i++) {
                u32 ob = BB_W(n, 0x140 + i * 4u);

                if (BB_S(DP(u8, ob), 0x4) == (s32)BB_B(n, 0x139)) {
                    m26 = BB_AW(ob, 0x110);
                    found = 1;
                    m25 = BB_AW(ob, 0x114);
                    BB_W(t, 0x10) = ob;
                    BB_B(n, 0x139) = (u8)BB_AW(ob, 0x4);
                    break;
                }
            }
            if (found == 0) return 0;
            BB_W(n, 0x34) = GADDR(fn_80114B0C(DP(void, BB_W(c, 0x114)), DP(void, BB_W(c, 0x110)), BB_S(de, 0x18), -1));
            BB_W(n, 0x38) = GADDR(fn_80114B0C(DP(void, m25), DP(void, m26), BB_S(de, 0x1C), -1));
            bb74_trans(a, BB_W(n, 0x34));
            bb74_trans(b, BB_W(n, 0x38));
            e[0].v = PPC_FSUBS(a[0].v, b[0].v);
            e[1].v = PPC_FSUBS(a[1].v, b[1].v);
            e[2].v = PPC_FSUBS(a[2].v, b[2].v);
            ang = 0u - (u32)fn_80042254(e);
            fn_800E3ED4((void*)a, (s32)ang, n + 0x3C);
            fn_800E3ED4((void*)b, (s32)ang, n + 0x48);
            bb74_fill(t, n, a);
            BB_B(n, 0x120) = 0;
            e[0].v = PPC_FSUBS(a[0].v, b[0].v);
            e[1].v = PPC_FSUBS(a[1].v, b[1].v);
            e[2].v = PPC_FSUBS(a[2].v, b[2].v);
            ang = 0u - (u32)fn_80042254(e);
            bb74_trans(b, BB_W(n, 0x38));
            fn_800E3E58(n + 0xE4 + (u32)BB_B(n, 0x120) * 0xCu, (void*)b, (s32)ang, n + 0x48);
            bb74_cp3(DP(gf32, GADDR(n) + 0x98), a);
            ea_unlink(GADDR(n) + 0x18);
            ea_append(t, 0x3C, GADDR(n) + 0xC, GADDR(n));
            break;
        }
        default:
            break;
        }
    next:
        k++;
        d += 0x24;
        if (k >= (s32)BB_AW(p, 0x0)) return 1;
    }
    return 1;
}
#undef BB_W
#undef BB_S
#undef BB_B
#undef BB_F
#undef BB_AW
#undef BB_AF

/* RKO (21/10/26 22:39) — T5.72 (grandes): el paso y el dibujo del efecto de partículas de fn_8012CEEC que arranca
 * fn_8012BB74 (los alcanzan sg4_vscom y fd_bloqueo_sg4; en stub, fn_8012AAB4 daba 0 y el efecto volvía a 0xF8 en el
 * frame siguiente), desde el asm. Recorren los nodos activos de T hacia atrás (centinela T+0x3C, enlace +0xC, desde el
 * anterior en T+0x44). Nodo n: +0x24 flags (0x20 = no se dibuja), +0x28 tipo, +0x2C fase, +0x34/+0x38 matrices (huecos
 * de c = T+0xC y del dueño), +0x3C/+0x48 desplazamientos A y B, +0x54 (T+0x24 entradas) y +0x58 (T+0x28) listas de
 * puntos de 0xC B, +0x98 punto P, +0xAC/+0xB8 puntos de control, +0xD0 medio ancho, +0xD4 frame, +0xD8 duración,
 * +0x121..+0x123 color, +0x124 alfa (u8), +0x12C su escala, +0x164 ángulo (grados), +0x168 objeto (+0xF0 = ángulo).
 *  - fn_8012AAB4(T): devuelve cuántos nodos están en la fase 0, 1 o 2 (con otra no se tocan). A y B son vectores
 *    locales que, como en la pila del asm, duran de un nodo a otro (la fase 1 con un tipo ≠ 9 usa la A que dejó el
 *    nodo anterior; en el primero, 0, como en el arnés de ppcdiff). «Suelo» = 0.1 + fn_80062090 en la y de A y B.
 *     · Fase 0: +0xD4 + 1; A, B = matrices · desplazamientos (PSMTXMultVec); suelo en +0xBC, +0xB0, B y A; P = Bézier
 *       en u = +0xD4/+0xD8: cuadrática A, +0xAC, B con los tipos 0 y 2, cúbica A, +0xAC, +0xB8, B con 1 y 3 (otros
 *       tipos: P igual); la cola; ángulo; con +0xD4 ≥ +0xD8 (cmpw), +0x54 pasa a la recta de C = B + 0.5·(A − B) a M
 *       (M = +0x54[k] de la cola, copiado antes) y la fase a 2.
 *     · Fase 1, tipo 9: busca el dueño entre los +0x138 objetos de +0x140 (salta los de +0x4 igual al de c o sin el 0x1
 *       o con el 0x10 de +0x0; con el 9 de +0x24, solo el de +0x13C si su +0x4 casa; si no, el de +0x4 = +0x139: libre
 *       (sin el 0x2000 de +0x14C) pasa a T+0x10 sin más; ocupado, el primero libre y válido —también sin 0x01000000— de
 *       los +0x138), y con dueño nuevo, +0x34/+0x38 = fn_80114B0C(hueco 0); A y B = traslaciones de las matrices;
 *       ángulo, −ángulo en el +0xF0 de +0x168, A y B += desplazamientos girados (fn_800E3ED4), suelo y P se acerca a B
 *       (fn_800E3F50(P, B, 0.1, 1, 1.5)). Con cualquier tipo, después: la cola y +0xD4 + 1.
 *     · Fase 2: +0x54 se desplaza, A y B como en la fase 0, +0x54[0] = B + 0.5·(A − B) con la y en el suelo (A y B
 *       también), ángulo y +0x58[i] = Bézier A, +0x54[T+0x24 − 1], B (la última, B).
 *    La cola: +0x54[j] = +0x54[j − 1] de j = T+0x24 − 1 a 1, +0x54[0] = P (+0x54[T+0x24 − 1] si T+0x24 ≤ 1), y
 *    +0x58[i] = Bézier A, M, P con M = +0x54[k], k = +0xD4/6 (divw) recortado a [0, T+0x24 − 1]; la última, P. El
 *    ángulo: fn_80042254(A − B) y +0x164 = (360/65536)·(ángulo − c+0x1B0). Los parámetros s = 0, 1/(N − 1), … se
 *    acumulan con fadds; los productos y sumas con PPC_* en el orden del asm; las copias lfs/stfs, en crudo, y las
 *    listas se releen como el asm (los recuentos en cada vuelta).
 *  - fn_8012A754(cobj, T): estado de GX (un canal, colores lbl_8027AA84/88, tres texturas del fichero T+0x14 con
 *    fn_800E592C, TEV 0 con textura 1, matrices identidad y de vista), como fn_8012D5A0.
 *  - fn_801298D4(cobj, T) (cobj no se lee): U = (0, −1, 0) unitario; por nodo sin el 0x20: alfa = fctiwz(+0x124 ·
 *    +0x12C) (el byte bajo) y una tira de quads (GX_QUADS, VAT 0: posición f32, color RGBA8 = +0x121..+0x123 y alfa,
 *    índice de textura 0-3) a lo largo de +0x58: en cada punto i ≥ 1, D = unitario(e[i] − e[i − 1]), W = unitario(D
 *    × U) y las esquinas e[i] ± W·+0xD0. El primer quad (TEV 0 con textura 2) va de los extremos —las traslaciones de
 *    los JObj +0x2484 y +0x204C de los huecos del modelo de c, en un orden según +0x164 (doble, fcmpo: [270, ∞) o
 *    [−50, 130); con el 0x4 del +0x0 del +0x114 de c, [230, ∞) o [−130, 50)), con la y en el suelo— a las esquinas de
 *    e[1]; los siguientes (textura 1) hasta e[T+0x28 − 2]; el último tramo (hasta i < T+0x28 − 1; textura 0), igual,
 *    salvo en la fase 2: textura 2, del quad anterior a los JObj +0x204C/+0x2484 del dueño de c (+0x954, o +0x40 si
 *    es 0) con la y en el suelo. Cada quad acaba con sus esquinas como principio del siguiente.
 * Sin parches de SCON4 en el rango. */
extern const gf32 lbl_8027AA90;    /* -1.0 */
extern const gf64 lbl_8027AAA0;    /* 270.0 */
extern const gf64 lbl_8027AAA8;    /* -50.0 */
extern const gf64 lbl_8027AAB0;    /* 130.0 */
extern const gf64 lbl_8027AAB8;    /* 230.0 */
extern const gf64 lbl_8027AAC0;    /* -130.0 */
extern const gf64 lbl_8027AAC8;    /* 50.0 */
extern const gf32 lbl_8027AAD0;    /* 0.1 */
extern const gf32 lbl_8027AAE0;    /* 2.0 */
extern const gf32 lbl_8027AAE4;    /* 3.0 */
extern const gf32 lbl_8027AAE8;    /* 360/65536 */
extern const gf32 lbl_8027AAF0;    /* 1.5 */
extern const GXColor lbl_8027AA84; /* 0x80808040 */
extern const GXColor lbl_8027AA88; /* 0xFFFFFFFF */
void fn_800E3F50(void* a, void* b, f32 k, f32 lim, f32 cl); /* code_800d9434.c: acercar a a b */

#define AB_W(p, o)  (((gu32*)((u8*)(p) + (o)))->v)
#define AB_S(p, o)  (((gs32*)((u8*)(p) + (o)))->v)
#define AB_B(p, o)  (((gu8*)((u8*)(p) + (o)))->v)
#define AB_F(p, o)  (((gf32*)((u8*)(p) + (o)))->v)
#define AB_AW(a, o) (DP(gu32, (u32)(a) + (u32)(o))->v)   /* palabra en una dirección de consola */
#define AB_AF(a, o) (DP(gf32, (u32)(a) + (u32)(o))->v)
#define AB_I2F(x)   ((f32)(s32)(x))                       /* lfd de 0x4330… y fsubs: un solo redondeo */

/* (a·w2 + m·k) + e·s2 (fmuls con frA = el punto; fadds en el orden del asm) */
static f32 ab_q(f32 a, f32 m, f32 e, f32 w2, f32 k, f32 s2) {
    return PPC_FADDS(PPC_FADDS(PPC_FMULS(a, w2), PPC_FMULS(m, k)), PPC_FMULS(e, s2));
}

/* (a·v3 + p1·k1) + (p2·k2 + b·u3) */
static f32 ab_c(f32 a, f32 p1, f32 p2, f32 b, f32 v3, f32 k1, f32 k2, f32 u3) {
    return PPC_FADDS(PPC_FADDS(PPC_FMULS(a, v3), PPC_FMULS(p1, k1)), PPC_FADDS(PPC_FMULS(p2, k2), PPC_FMULS(b, u3)));
}

/* +0x54[j] = +0x54[j − 1] de j = T+0x24 − 1 a 1 (n+0x54 releído en cada copia); devuelve el j en que acaba (0, o
 * T+0x24 − 1 si no es > 0) */
static s32 ab_shift(u8* t, u8* n) {
    s32 j = (s32)((u32)AB_S(t, 0x24) - 1u);

    for (; j > 0; j--) {
        u32 e = AB_W(n, 0x54);

        bb74_cp3(DP(gf32, e + (u32)j * 0xCu), DP(gf32, e + (u32)(j - 1) * 0xCu));
    }
    return j;
}

/* suelo: 0.1 + fn_80062090 en +0xBC, +0xB0, B.y y A.y (en ese orden) */
static void ab_floor(u8* n, gf32* a, gf32* b) {
    f32 g = PPC_FADDS(lbl_8027AAD0.v, fn_80062090());

    AB_F(n, 0xBC) = g;
    AB_F(n, 0xB0) = g;
    b[1].v = g;
    a[1].v = g;
}

/* la cola sin el desplazamiento: +0x54[j] = P; +0x58[i] = Bézier A, M, P (i < T+0x28 − 1) y la última = P. Devuelve
 * 0xC·k */
static u32 ab_curve(u8* t, u8* n, s32 j, const gf32* a) {
    f32 st, s = lbl_8027AA8C.v;
    s32 q, i;
    u32 mo;

    bb74_cp3(DP(gf32, AB_W(n, 0x54) + (u32)j * 0xCu), (const gf32*)(const void*)(n + 0x98));
    st = PPC_FDIVS(lbl_8027AA94.v, AB_I2F((u32)AB_S(t, 0x28) - 1u));
    q = AB_S(n, 0xD4) / 6;
    if (q <= 0) {
        q = 0;
    } else if (q >= AB_S(t, 0x24)) {
        q = (s32)((u32)AB_S(t, 0x24) - 1u);
    }
    mo = (u32)q * 0xCu;
    for (i = 0; i < (s32)((u32)AB_S(t, 0x28) - 1u); i++) {
        u32 m = AB_W(n, 0x54) + mo;
        f32 w = PPC_FSUBS(lbl_8027AA94.v, s);
        f32 s2 = PPC_FMULS(s, s);
        f32 k = PPC_FMULS(PPC_FMULS(lbl_8027AAE0.v, w), s);
        f32 w2 = PPC_FMULS(w, w);
        f32 px = AB_F(n, 0x98), py = AB_F(n, 0x9C), pz = AB_F(n, 0xA0);
        f32 mx = AB_AF(m, 0x0), my = AB_AF(m, 0x4), mz = AB_AF(m, 0x8);
        u32 e = AB_W(n, 0x58) + (u32)i * 0xCu;
        f32 x = ab_q(a[0].v, mx, px, w2, k, s2);
        f32 y = ab_q(a[1].v, my, py, w2, k, s2);
        f32 z = ab_q(a[2].v, mz, pz, w2, k, s2);

        AB_AF(e, 0x0) = x;
        AB_AF(e, 0x4) = y;
        AB_AF(e, 0x8) = z;
        s = PPC_FADDS(s, st);
    }
    bb74_cp3(DP(gf32, AB_W(n, 0x58) + ((u32)AB_S(t, 0x28) - 1u) * 0xCu), (const gf32*)(const void*)(n + 0x98));
    return mo;
}

/* ángulo = fn_80042254(A − B); +0x164 = (f32)(ángulo − c+0x1B0), se relee y se escala por 360/65536 */
static s32 ab_ang(u8* n, u32 ca, const gf32* a, const gf32* b) {
    gf32 e[3];
    s32 ang;

    e[0].v = PPC_FSUBS(a[0].v, b[0].v);
    e[1].v = PPC_FSUBS(a[1].v, b[1].v);
    e[2].v = PPC_FSUBS(a[2].v, b[2].v);
    ang = fn_80042254(e);
    AB_F(n, 0x164) = AB_I2F((u32)ang - AB_AW(ca, 0x1B0));
    AB_F(n, 0x164) = PPC_FMULS(lbl_8027AAE8.v, AB_F(n, 0x164));
    return ang;
}

static void ab_fase0(u8* t, u8* n, u32 ca, gf32* a, gf32* b) {
    s32 ty, j;
    u32 mo;

    AB_S(n, 0xD4) = (s32)((u32)AB_S(n, 0xD4) + 1u);
    PSMTXMultVec(DP(f32, AB_W(n, 0x34)), n + 0x3C, (void*)a);
    PSMTXMultVec(DP(f32, AB_W(n, 0x38)), n + 0x48, (void*)b);
    ab_floor(n, a, b);
    ty = AB_S(n, 0x28);
    if (ty == 0 || ty == 2) {
        f32 u = PPC_FDIVS(AB_I2F(AB_S(n, 0xD4)), AB_I2F(AB_S(n, 0xD8)));
        f32 w = PPC_FSUBS(lbl_8027AA94.v, u);
        f32 u2 = PPC_FMULS(u, u), w2 = PPC_FMULS(w, w);
        f32 k = PPC_FMULS(PPC_FMULS(lbl_8027AAE0.v, w), u);
        f32 x = ab_q(a[0].v, AB_F(n, 0xAC), b[0].v, w2, k, u2);
        f32 y = ab_q(a[1].v, AB_F(n, 0xB0), b[1].v, w2, k, u2);
        f32 z = ab_q(a[2].v, AB_F(n, 0xB4), b[2].v, w2, k, u2);

        AB_F(n, 0x98) = x;
        AB_F(n, 0x9C) = y;
        AB_F(n, 0xA0) = z;
    } else if (ty == 1 || ty == 3) {
        f32 u = PPC_FDIVS(AB_I2F(AB_S(n, 0xD4)), AB_I2F(AB_S(n, 0xD8)));
        f32 v = PPC_FSUBS(lbl_8027AA94.v, u);
        f32 u2 = PPC_FMULS(u, u), v2 = PPC_FMULS(v, v);
        f32 u3 = PPC_FMULS(u, u2), v3 = PPC_FMULS(v, v2);
        f32 k1 = PPC_FMULS(u, PPC_FMULS(lbl_8027AAE4.v, v2));
        f32 k2 = PPC_FMULS(PPC_FMULS(lbl_8027AAE4.v, v), u2);
        f32 x = ab_c(a[0].v, AB_F(n, 0xAC), AB_F(n, 0xB8), b[0].v, v3, k1, k2, u3);
        f32 y = ab_c(a[1].v, AB_F(n, 0xB0), AB_F(n, 0xBC), b[1].v, v3, k1, k2, u3);
        f32 z = ab_c(a[2].v, AB_F(n, 0xB4), AB_F(n, 0xC0), b[2].v, v3, k1, k2, u3);

        AB_F(n, 0x98) = x;
        AB_F(n, 0x9C) = y;
        AB_F(n, 0xA0) = z;
    }
    j = ab_shift(t, n);
    mo = ab_curve(t, n, j, a);
    ab_ang(n, ca, a, b);
    if (AB_S(n, 0xD4) < AB_S(n, 0xD8)) return;
    {
        /* la recta: +0x54[i] = C + s·(M − C) (fmadds) para i < T+0x24 − 1 y la última = M */
        s32 cn = AB_S(t, 0x24), i;
        gf32 mv[3];
        f32 st, s = lbl_8027AA8C.v, cx, cy, cz, dx, dy, dz;

        bb74_cp3(mv, DP(gf32, AB_W(n, 0x54) + mo));
        st = PPC_FDIVS(lbl_8027AA94.v, AB_I2F((u32)cn - 1u));
        cx = PPC_FMADDS(lbl_8027AAEC.v, PPC_FSUBS(a[0].v, b[0].v), b[0].v);
        cy = PPC_FMADDS(lbl_8027AAEC.v, PPC_FSUBS(a[1].v, b[1].v), b[1].v);
        cz = PPC_FMADDS(lbl_8027AAEC.v, PPC_FSUBS(a[2].v, b[2].v), b[2].v);
        dx = PPC_FSUBS(mv[0].v, cx);
        dy = PPC_FSUBS(mv[1].v, cy);
        dz = PPC_FSUBS(mv[2].v, cz);
        for (i = 0; i < (s32)((u32)AB_S(t, 0x24) - 1u); i++) {
            u32 e = AB_W(n, 0x54) + (u32)i * 0xCu;
            f32 x = PPC_FMADDS(s, dx, cx), y = PPC_FMADDS(s, dy, cy), z = PPC_FMADDS(s, dz, cz);

            AB_AF(e, 0x0) = x;
            s = PPC_FADDS(s, st);
            AB_AF(e, 0x4) = y;
            AB_AF(e, 0x8) = z;
        }
        bb74_cp3(DP(gf32, AB_W(n, 0x54) + ((u32)AB_S(t, 0x24) - 1u) * 0xCu), mv);
        AB_S(n, 0x2C) = 2;
    }
}

static void ab_fase1(u8* t, u8* n, u32 ca, gf32* a, gf32* b) {
    if (AB_S(n, 0x28) == 9) {
        u32 cnt = AB_B(n, 0x138), i, m25 = 0, m31 = 0;
        s32 hit = 0, ang;

        for (i = 0; i < cnt; i++) {
            u32 ob = AB_W(n, 0x140 + 4u * i);
            u32 id = AB_AW(ca, 0x4);
            u32 oid = AB_AW(ob, 0x4);
            u32 f;

            if (oid == id) continue;
            f = AB_AW(ob, 0x0);
            if (!(f & 1) || (f & 0x10)) continue;
            if (AB_W(n, 0x24) & 9) {
                u32 o2 = AB_W(n, 0x13C);

                if (oid != AB_AW(o2, 0x4)) continue;
                m31 = AB_AW(o2, 0x110);
                m25 = AB_AW(o2, 0x114);
                AB_W(t, 0x10) = o2;
                hit = 1;
                break;
            }
            if ((u32)AB_B(n, 0x139) != oid) continue;
            if (AB_AW(ob, 0x14C) & 0x2000) {
                u32 k;

                for (k = 0; k < cnt; k++) {
                    u32 o3 = AB_W(n, 0x140 + 4u * k), f3;

                    if (o3 == 0) continue;
                    if (AB_AW(o3, 0x4) == id) continue;
                    f3 = AB_AW(o3, 0x0);
                    if ((f3 & 0x01000000) || !(f3 & 1) || (f3 & 0x10)) continue;
                    if (AB_AW(o3, 0x14C) & 0x2000) continue;
                    m31 = AB_AW(o3, 0x110);
                    m25 = AB_AW(o3, 0x114);
                    AB_W(t, 0x10) = o3;
                    hit = 1;
                    break;
                }
            } else {
                AB_W(t, 0x10) = ob;
            }
            break;
        }
        if (hit) {
            AB_W(n, 0x34) = GADDR(fn_80114B0C(DP(void, AB_AW(ca, 0x114)), DP(void, AB_AW(ca, 0x110)), 0, -1));
            AB_W(n, 0x38) = GADDR(fn_80114B0C(DP(void, m25), DP(void, m31), 0, -1));
        }
        bb74_trans(a, AB_W(n, 0x34));
        bb74_trans(b, AB_W(n, 0x38));
        ang = ab_ang(n, ca, a, b);
        AB_AW(AB_W(n, 0x168), 0xF0) = 0u - (u32)ang;
        fn_800E3ED4((void*)a, (s32)(0u - (u32)ang), n + 0x3C);
        fn_800E3ED4((void*)b, (s32)(0u - (u32)ang), n + 0x48);
        ab_floor(n, a, b);
        fn_800E3F50(n + 0x98, (void*)b, lbl_8027AAD0.v, lbl_8027AA94.v, lbl_8027AAF0.v);
    }
    ab_curve(t, n, ab_shift(t, n), a);
    AB_S(n, 0xD4) = (s32)((u32)AB_S(n, 0xD4) + 1u);
}

static void ab_fase2(u8* t, u8* n, u32 ca, gf32* a, gf32* b) {
    u32 e0;
    f32 g, st, s = lbl_8027AA8C.v;
    s32 i;

    ab_shift(t, n);
    PSMTXMultVec(DP(f32, AB_W(n, 0x34)), n + 0x3C, (void*)a);
    PSMTXMultVec(DP(f32, AB_W(n, 0x38)), n + 0x48, (void*)b);
    e0 = AB_W(n, 0x54);
    AB_AF(e0, 0x0) = PPC_FMADDS(lbl_8027AAEC.v, PPC_FSUBS(a[0].v, b[0].v), b[0].v);
    AB_AF(e0, 0x4) = PPC_FMADDS(lbl_8027AAEC.v, PPC_FSUBS(a[1].v, b[1].v), b[1].v);
    AB_AF(e0, 0x8) = PPC_FMADDS(lbl_8027AAEC.v, PPC_FSUBS(a[2].v, b[2].v), b[2].v);
    g = PPC_FADDS(lbl_8027AAD0.v, fn_80062090());
    AB_AF(AB_W(n, 0x54), 0x4) = g;
    b[1].v = g;
    a[1].v = g;
    ab_ang(n, ca, a, b);
    st = PPC_FDIVS(lbl_8027AA94.v, AB_I2F((u32)AB_S(t, 0x28) - 1u));
    for (i = 0; i < (s32)((u32)AB_S(t, 0x28) - 1u); i++) {
        u32 m = AB_W(n, 0x54) + ((u32)AB_S(t, 0x24) - 1u) * 0xCu;
        f32 w = PPC_FSUBS(lbl_8027AA94.v, s);
        f32 s2 = PPC_FMULS(s, s);
        f32 k = PPC_FMULS(PPC_FMULS(lbl_8027AAE0.v, w), s);
        f32 w2 = PPC_FMULS(w, w);
        f32 mx = AB_AF(m, 0x0), my = AB_AF(m, 0x4), mz = AB_AF(m, 0x8);
        u32 e = AB_W(n, 0x58) + (u32)i * 0xCu;
        f32 x = ab_q(a[0].v, mx, b[0].v, w2, k, s2);
        f32 y = ab_q(a[1].v, my, b[1].v, w2, k, s2);
        f32 z = ab_q(a[2].v, mz, b[2].v, w2, k, s2);

        AB_AF(e, 0x0) = x;
        AB_AF(e, 0x4) = y;
        AB_AF(e, 0x8) = z;
        s = PPC_FADDS(s, st);
    }
    bb74_cp3(DP(gf32, AB_W(n, 0x58) + ((u32)AB_S(t, 0x28) - 1u) * 0xCu), b);
}

s32 fn_8012AAB4(void* data) {
    u8* t = (u8*)data;
    u32 ca = AB_W(t, 0xC);                         /* r27: c (solo se desreferencia al usarlo) */
    u32 l;
    s32 cnt = 0, i;
    gf32 a[3], b[3];                               /* sp+0x14 / sp+0x8 del asm (ver arriba) */

    for (i = 0; i < 3; i++) {
        ((gu32*)(void*)a)[i].v = 0;
        ((gu32*)(void*)b)[i].v = 0;
    }
    for (l = AB_W(t, 0x44); AB_AW(l, 0x0) != 1; l = AB_AW(l, 0x8)) {
        u8* n = DP(u8, AB_AW(l, 0x0));

        switch (AB_S(n, 0x2C)) {
        case 0:
            ab_fase0(t, n, ca, a, b);
            cnt++;
            break;
        case 1:
            ab_fase1(t, n, ca, a, b);
            cnt++;
            break;
        case 2:
            ab_fase2(t, n, ca, a, b);
            cnt++;
            break;
        default:
            break;
        }
    }
    return cnt;
}

void fn_8012A754(void* cobj, void* data) {
    u8* t = (u8*)data;
    gf32 m[12];

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 1, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 0, 2, 2);
    GXSetChanAmbColor(4, lbl_8027AA84);
    GXSetChanMatColor(4, lbl_8027AA88);
    GXSetZMode(1, 1, 0);
    GXSetBlendMode(1, 4, 5, 0);
    fn_800E592C(DP(void, AB_AW(AB_W(t, 0x14), 0x4)), 0, 0, 0, 0);
    fn_800E592C(DP(void, AB_AW(AB_W(t, 0x14), 0x4)), 1, 0, 1, 0);
    fn_800E592C(DP(void, AB_AW(AB_W(t, 0x14), 0x4)), 2, 0, 2, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xFF, 1, 4);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 0xF, 8, 0xA, 0xF);
    GXSetTevAlphaIn(0, 7, 4, 5, 7);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(0);
    PSMTXIdentity((f32*)m);
    GXLoadTexMtxImm((void*)m, 0x1E, 1);
    HSD_CObjGetViewingMtx(cobj, (f32(*)[4])m);
    GXLoadPosMtxImm((f32(*)[4])m, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    fog_disable();
}

/* vértice: posición (3 f32), color +0x121..+0x123 (releído), alfa e índice de la coordenada de textura */
static void ab_vtx(u8* n, const gf32* p, u8 al, u8 k) {
    pt_fifo_f32(p[0].v);
    pt_fifo_f32(p[1].v);
    pt_fifo_f32(p[2].v);
    pt_fifo_u8(AB_B(n, 0x121));
    pt_fifo_u8(AB_B(n, 0x122));
    pt_fifo_u8(AB_B(n, 0x123));
    pt_fifo_u8(al);
    pt_fifo_u8(k);
}

/* un quad pa, q1, q2, pb (índices 0-3); después pa = q1 y pb = q2 (en crudo) */
static void ab_quad(u8* n, gf32* pa, gf32* pb, const gf32* q1, const gf32* q2, u8 al) {
    GXBegin(0x80, 0, 4);
    ab_vtx(n, pa, al, 0);
    ab_vtx(n, q1, al, 1);
    ab_vtx(n, q2, al, 2);
    ab_vtx(n, pb, al, 3);
    bb74_cp3(pa, q1);
    bb74_cp3(pb, q2);
}

/* esquinas en +0x58[i]: D = unitario(e[i] − e[i − 1]) (en su sitio), W = unitario(D × U) y q1/q2 = e[i] + W·h y
 * e[i] + W·(−h) (h = +0xD0; fneg) */
static void ab_seg(u8* n, u32 i, const gf32* up, gf32* q1, gf32* q2) {
    u32 e1 = AB_W(n, 0x58) + i * 0xCu, e0 = AB_W(n, 0x58) + (i - 1u) * 0xCu;
    gf32 d[3], x[3], w[3];
    f32 h, nh;

    d[0].v = PPC_FSUBS(AB_AF(e1, 0x0), AB_AF(e0, 0x0));
    d[1].v = PPC_FSUBS(AB_AF(e1, 0x4), AB_AF(e0, 0x4));
    d[2].v = PPC_FSUBS(AB_AF(e1, 0x8), AB_AF(e0, 0x8));
    bb74_unit(d, d);
    x[0].v = PPC_FMSUBS(d[1].v, up[2].v, PPC_FMULS(d[2].v, up[1].v));
    x[1].v = PPC_FMSUBS(d[2].v, up[0].v, PPC_FMULS(d[0].v, up[2].v));
    x[2].v = PPC_FMSUBS(d[0].v, up[1].v, PPC_FMULS(d[1].v, up[0].v));
    bb74_unit(x, w);
    h = AB_F(n, 0xD0);
    nh = -h;
    q1[0].v = PPC_FADDS(AB_AF(e1, 0x0), PPC_FMULS(w[0].v, h));
    q1[1].v = PPC_FADDS(AB_AF(e1, 0x4), PPC_FMULS(w[1].v, h));
    q1[2].v = PPC_FADDS(AB_AF(e1, 0x8), PPC_FMULS(w[2].v, h));
    q2[0].v = PPC_FADDS(AB_AF(e1, 0x0), PPC_FMULS(w[0].v, nh));
    q2[1].v = PPC_FADDS(AB_AF(e1, 0x4), PPC_FMULS(w[1].v, nh));
    q2[2].v = PPC_FADDS(AB_AF(e1, 0x8), PPC_FMULS(w[2].v, nh));
}

/* traslación de mundo (+0x50, +0x60, +0x70) del JObj j, en crudo */
static void ab_jt(gf32* d, u32 j) {
    ((gu32*)(void*)d)[0].v = AB_AW(j, 0x50);
    ((gu32*)(void*)d)[1].v = AB_AW(j, 0x60);
    ((gu32*)(void*)d)[2].v = AB_AW(j, 0x70);
}

/* extremos del primer quad: JObj +0x2484 y +0x204C de los huecos (+0x3C) del modelo (+0x110) de c, en el orden que dé
 * el ángulo +0x164 (en doble; con NaN, el segundo) */
static void ab_ends(u8* t, u8* n, gf32* pa, gf32* pb) {
    u32 c = AB_W(t, 0xC), bn;
    f64 dg = (f64)AB_F(n, 0x164);
    s32 sw;

    if (AB_AW(AB_AW(c, 0x114), 0x0) & 4) {
        sw = dg >= lbl_8027AAB8.v || (dg >= lbl_8027AAC0.v && dg < lbl_8027AAC8.v);
    } else {
        sw = dg >= lbl_8027AAA0.v || (dg >= lbl_8027AAA8.v && dg < lbl_8027AAB0.v);
    }
    bn = AB_AW(AB_AW(c, 0x110), 0x3C);
    if (sw) {
        ab_jt(pa, AB_AW(bn, 0x2484));
        ab_jt(pb, AB_AW(bn, 0x204C));
    } else {
        ab_jt(pa, AB_AW(bn, 0x204C));
        ab_jt(pb, AB_AW(bn, 0x2484));
    }
}

void fn_801298D4(void* cobj, void* data) {
    u8* t = (u8*)data;
    gf32 v[3], up[3];
    u32 l;

    (void)cobj;
    v[0].v = lbl_8027AA8C.v;
    v[1].v = lbl_8027AA90.v;
    v[2].v = lbl_8027AA8C.v;
    bb74_unit(v, up);
    for (l = AB_W(t, 0x44); AB_AW(l, 0x0) != 1; l = AB_AW(l, 0x8)) {
        u8* n = DP(u8, AB_AW(l, 0x0));
        gf32 pa[3], pb[3], q1[3], q2[3];
        f32 g;
        u8 al;
        s32 i;

        if (AB_W(n, 0x24) & 0x20) continue;
        al = (u8)PPC_FCTIWZ(PPC_FMULS(AB_I2F(AB_B(n, 0x124)), AB_F(n, 0x12C)));
        GXSetTevOrder(0, 0, 2, 4);
        ab_seg(n, 1, up, q1, q2);
        ab_ends(t, n, pa, pb);
        g = PPC_FADDS(lbl_8027AAD0.v, fn_80062090());
        pb[1].v = g;
        pa[1].v = g;
        ab_quad(n, pa, pb, q1, q2, al);
        for (i = 1; i < (s32)((u32)AB_S(t, 0x28) - 2u); i++) {
            GXSetTevOrder(0, 0, 1, 4);
            ab_seg(n, (u32)i + 1u, up, q1, q2);
            ab_quad(n, pa, pb, q1, q2, al);
        }
        for (; i < (s32)((u32)AB_S(t, 0x28) - 1u); i++) {
            if (AB_S(n, 0x2C) == 2) {
                u32 o, bn;

                GXSetTevOrder(0, 0, 2, 4);
                bb74_cp3(q1, pa);
                bb74_cp3(q2, pb);
                o = AB_AW(AB_W(t, 0xC), 0x954);
                if (o == 0) o = AB_AW(AB_W(t, 0xC), 0x40);
                bn = AB_AW(AB_AW(o, 0x110), 0x3C);
                ab_jt(pb, AB_AW(bn, 0x2484));
                ab_jt(pa, AB_AW(bn, 0x204C));
                g = PPC_FADDS(lbl_8027AAD0.v, fn_80062090());
                pb[1].v = g;
                pa[1].v = g;
            } else {
                GXSetTevOrder(0, 0, 0, 4);
                ab_seg(n, (u32)i + 1u, up, q1, q2);
            }
            ab_quad(n, pa, pb, q1, q2, al);
        }
    }
}
#undef AB_W
#undef AB_S
#undef AB_B
#undef AB_F
#undef AB_AW
#undef AB_AF
#undef AB_I2F
/* RKO (28/10/26 18:23) — T5.75 (P4): fn_80133184 y fn_80133038, desde el asm (eran stub; con Tsunade (29, SCON4) la acción
 * 291 se quedaba para siempre en fn_80133184 y, portada esta, en la técnica bloqueada o conectando, en fn_80133038: el stub
 * devuelve NULL y la VM repite el 0x2A/00). Manejadores de lbl_80212868 (índices 0x7B y 0x96; eventos de escena del 0x2A/00,
 * despachados por fn_800E9518 con (seq, b, pc)), iguales a fn_801332D0 instrucción a instrucción salvo el evento (7 y 8): b en
 * GameState +0x860; posición +0xAE0..+0xAE8 = traslación del hueco pc[0] de b (fn_80114B0C con su +0x114 y el +0x3C de este,
 * sin alternativa; sin comprobar NULL, como el asm) con la y del suelo (fn_80062090); r = -(b+0x1B0 + pc[1]·16) si el +0x0 del
 * +0x114 de b tiene el bit 4 y, si no, pc[1]·16 - b+0x1B0; +0xAF8 = 0, +0xAF0 = K·(pc[2]·16 - 0x4000) y +0xAF4 = K·r (K =
 * 360/65536, enteros con signo), el float pc[3] en +0x460, la palabra pc[4] en +0x60 y el evento en +0x58; mensaje 0x800 a las
 * tareas de prioridad 0x10, una vez. Siguen en pc + 5. (fn_801332D0 no se toca: está validada aparte.) */
unsigned int* fn_80133038(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80133184(struct _SEQ_T* seq, void* b, unsigned int* pc);

static unsigned int* scene_evpos_80129894(void* b, unsigned int* pc, s32 k) {
    u8* g = lbl_8022342C;
    u32 a, m, r, x, p1;

    ((gu32*)(g + 0x860))->v = GADDR(b);
    a = ((gu32*)((u8*)b + 0x114))->v;
    m = GADDR(fn_80114B0C(DP(void, a), DP(void, DP(gu32, a + 0x3C)->v), (s32)((gu32*)pc)[0].v, -1));
    ((gf32*)(g + 0xAE0))->v = DP(gf32, m + 0xC)->v;
    ((gf32*)(g + 0xAE4))->v = DP(gf32, m + 0x1C)->v;
    ((gf32*)(g + 0xAE8))->v = DP(gf32, m + 0x2C)->v;
    ((gf32*)(g + 0xAE4))->v = fn_80062090();
    p1 = ((gu32*)pc)[1].v << 4;
    if (DP(gu32, ((gu32*)((u8*)b + 0x114))->v)->v & 4) {
        r = 0u - (((gu32*)((u8*)b + 0x1B0))->v + p1);
    } else {
        r = p1 - ((gu32*)((u8*)b + 0x1B0))->v;
    }
    x = (((gu32*)pc)[2].v << 4) - 0x4000u;
    ((gf32*)(g + 0xAF8))->v = lbl_8027ACC4.v;
    ((gf32*)(g + 0xAF0))->v = PPC_FMULS(lbl_8027ACD0.v, (f32)(s32)x);
    ((gf32*)(g + 0xAF4))->v = PPC_FMULS(lbl_8027ACD0.v, (f32)(s32)r);
    ((gf32*)(g + 0x460))->v = ((gf32*)pc)[3].v;
    ((gu32*)(g + 0x60))->v = ((gu32*)pc)[4].v;
    ((gs32*)(g + 0x58))->v = k;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 5;
}

unsigned int* fn_80133038(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_evpos_80129894(b, pc, 8);
}

unsigned int* fn_80133184(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_evpos_80129894(b, pc, 7);
}

/* RKO (28/10/26 18:30) — T5.75 (P4): fn_801336D4, desde el asm (era stub; con Tsunade (29, SCON4) su técnica al aire llegaba aquí en cuanto
 * fn_80133184 tuvo C). Manejador de lbl_80212868 (índice 0x67): b en GameState +0x860, +0x460 = 1.0 (lbl_8027ACD4), pc[0] en
 * +0x60, pc[1] en +0x64 y el evento 1 en +0x58; mensaje 0x800 a las tareas de prioridad 0x10, una vez. Sigue en pc + 2. */
extern const gf32 lbl_8027ACD4;    /* 1.0 */
unsigned int* fn_801336D4(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_801336D4(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* g = lbl_8022342C;

    (void)seq;
    ((gu32*)(g + 0x860))->v = GADDR(b);
    ((gf32*)(g + 0x460))->v = lbl_8027ACD4.v;
    ((gu32*)(g + 0x60))->v = ((gu32*)pc)[0].v;
    ((gu32*)(g + 0x64))->v = ((gu32*)pc)[1].v;
    ((gs32*)(g + 0x58))->v = 1;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 2;
}

/* RKO (28/10/26 18:23) — T5.75 (P4): fn_80132574, desde el asm (era stub; con Temari (26) su técnica de chakra bloqueada, y en SCON4 también
 * al aire, llegaba aquí y el stub devolvía NULL: la VM repetía el 0x2A/00). Manejador de lbl_80212868 (índice 0x5E): b en GameState
 * +0x860; o = el otro personaje (b+0x954 o, sin él, b+0x40); el hueco i = pc[0] o, si es negativo (cmpwi), uno al azar de la
 * tabla lbl_80203404 (s16, lhax) con el índice (HSD_Rand() & 0xFFFF)·15 / 65536 (srawi + addze); en +0x864 la matriz del hueco
 * i de o (fn_80114B0C con su +0x114 y el +0x3C de este, sin alternativa; en crudo). Ángulo común +0xAF0/+0xAF4/+0xAF8 =
 * pc[3] + (pc[4] - pc[3])·r / 65536 con los floats pc[3]/pc[4] y r = HSD_Rand() con signo (fsubs, fmuls, fdivs y fadds en el
 * orden del asm). p1 = pc[1] o, si es negativo, (HSD_Rand() & 0xFFFF) << 12 / 65536; p2 = pc[2] o, si es negativo,
 * (HSD_Rand() & 0xFFFF) << 11 / 65536 (las dos con srawi + addze); +0x64 = p1·16, +0x68 = -(p2·16) y el evento 3 en +0x58;
 * mensaje 0x800 a las tareas de prioridad 0x10, una vez. Sigue en pc + 5. */
extern gs16 lbl_80203404[16];      /* .rodata: huecos para elegir al azar (4, 5, 6, 8, 9, 0xA…) */
extern const gf32 lbl_8027AC88;    /* 65536.0 */
unsigned int* fn_80132574(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_80132574(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* g = lbl_8022342C;
    u32 o, a, m, p1, p2;
    s32 i;
    f32 f3, x;

    (void)seq;
    ((gu32*)(g + 0x860))->v = GADDR(b);
    o = ((gu32*)((u8*)b + 0x954))->v;
    if (o == 0) o = ((gu32*)((u8*)b + 0x40))->v;
    i = (s32)((gu32*)pc)[0].v;
    if (i < 0) {
        i = lbl_80203404[(s32)((HSD_Rand() & 0xFFFFu) * 15u) / 65536].v;
    }
    a = DP(gu32, o + 0x114)->v;
    m = GA_RAW(fn_80114B0C(DP(void, a), DP(void, DP(gu32, a + 0x3C)->v), i, -1));
    ((gu32*)(g + 0x864))->v = m;
    f3 = ((gf32*)pc)[3].v;
    x = (f32)(s32)HSD_Rand();
    x = PPC_FMULS(PPC_FSUBS(((gf32*)pc)[4].v, f3), x);
    x = PPC_FADDS(f3, PPC_FDIVS(x, lbl_8027AC88.v));
    ((gf32*)(g + 0xAF0))->v = x;
    ((gf32*)(g + 0xAF4))->v = x;
    ((gf32*)(g + 0xAF8))->v = x;
    p1 = ((gu32*)pc)[1].v;
    if ((s32)p1 < 0) p1 = (u32)((s32)((HSD_Rand() & 0xFFFFu) << 12) / 65536);
    p2 = ((gu32*)pc)[2].v;
    if ((s32)p2 < 0) p2 = (u32)((s32)((HSD_Rand() & 0xFFFFu) << 11) / 65536);
    ((gu32*)(g + 0x64))->v = p1 << 4;
    ((gu32*)(g + 0x68))->v = 0u - (p2 << 4);
    ((gs32*)(g + 0x58))->v = 3;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 5;
}
/* RKO (28/10/26 18:34) — T5.75 (P4): fn_80132D00 y fn_8013351C, desde el asm (eran stub; con Tsunade (29, SCON4) las siguientes de la cadena
 * del 0x2A/00 en cuanto fn_80133038/fn_801336D4 tuvieron C: la técnica bloqueada o conectando y la del aire). Manejadores de
 * lbl_80212868 (índices 0x9F y 0x93). Los dos: b en GameState +0x860; posición +0xAE0..+0xAE8 = traslación del hueco pc[0] de b
 * (fn_80114B0C con su +0x114 y el +0x3C de este, sin alternativa; sin comprobar NULL), sin el suelo; a = -(b+0x1B0 + pc[1]·16)
 * si el +0x0 del +0x114 de b tiene el bit 4 y, si no, pc[1]·16 - b+0x1B0; +0xAF8 = 0, +0xAF0 = K·(pc[2]·16 - 0x4000) y +0xAF4 =
 * K·a (K = 2π/65536, lbl_8027ACC0; enteros con signo) y el float pc[3] en +0x460.
 *  - fn_80132D00 (evento 0xA, sigue en pc + 8): además pc[4] en +0x60 y un desplazamiento girado por a con la tabla de senos
 *    (lbl_8027703C; índice (a + 2) >> 2 con signo, el coseno 0x1000 más allá, 0x4000 por vuelta): +0xAE0 += pc[5]·cos + pc[7]·sen,
 *    +0xAE8 += pc[7]·cos - pc[5]·sen (fmadds) y +0xAE4 += pc[6] (floats; fmuls, fmadds y fadds en el orden del asm, con la
 *    posición releída).
 *  - fn_8013351C (evento 4, sigue en pc + 4).
 * Mensaje 0x800 a las tareas de prioridad 0x10, una vez. */
unsigned int* fn_80132D00(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8013351C(struct _SEQ_T* seq, void* b, unsigned int* pc);

/* lo común: b, posición del hueco pc[0], ángulos y pc[3]; devuelve a */
static u32 scene_evrot_80129894(void* b, unsigned int* pc) {
    u8* g = lbl_8022342C;
    u32 ap, m, a, x;

    ((gu32*)(g + 0x860))->v = GADDR(b);
    ap = ((gu32*)((u8*)b + 0x114))->v;
    m = GADDR(fn_80114B0C(DP(void, ap), DP(void, DP(gu32, ap + 0x3C)->v), (s32)((gu32*)pc)[0].v, -1));
    ((gf32*)(g + 0xAE0))->v = DP(gf32, m + 0xC)->v;
    ((gf32*)(g + 0xAE4))->v = DP(gf32, m + 0x1C)->v;
    ((gf32*)(g + 0xAE8))->v = DP(gf32, m + 0x2C)->v;
    if (DP(gu32, ((gu32*)((u8*)b + 0x114))->v)->v & 4) {
        a = 0u - (((gu32*)((u8*)b + 0x1B0))->v + (((gu32*)pc)[1].v << 4));
    } else {
        a = (((gu32*)pc)[1].v << 4) - ((gu32*)((u8*)b + 0x1B0))->v;
    }
    x = (((gu32*)pc)[2].v << 4) - 0x4000u;
    ((gf32*)(g + 0xAF8))->v = lbl_8027ACC4.v;
    ((gf32*)(g + 0xAF0))->v = PPC_FMULS(lbl_8027ACC0.v, (f32)(s32)x);
    ((gf32*)(g + 0xAF4))->v = PPC_FMULS(lbl_8027ACC0.v, (f32)(s32)a);
    ((gf32*)(g + 0x460))->v = ((gf32*)pc)[3].v;
    return a;
}

unsigned int* fn_80132D00(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* g = lbl_8022342C;
    gf32* qf = (gf32*)pc;
    u32 a, ia, tb;
    f32 sn, cs, x, z;

    (void)seq;
    a = scene_evrot_80129894(b, pc);
    ((gu32*)(g + 0x60))->v = ((gu32*)pc)[4].v;
    ia = (u32)((s32)(a + 2u) >> 2);
    tb = lbl_8027703C.v;
    sn = DP(gf32, tb + ((ia << 2) & 0xFFFCu))->v;
    cs = DP(gf32, tb + (((ia + 0x1000u) << 2) & 0xFFFCu))->v;
    x = PPC_FMADDS(qf[5].v, cs, PPC_FMULS(qf[7].v, sn));
    z = PPC_FMADDS(qf[5].v, -sn, PPC_FMULS(qf[7].v, cs));
    ((gf32*)(g + 0xAE0))->v = PPC_FADDS(((gf32*)(g + 0xAE0))->v, x);
    ((gf32*)(g + 0xAE8))->v = PPC_FADDS(((gf32*)(g + 0xAE8))->v, z);
    ((gs32*)(g + 0x58))->v = 0xA;
    ((gf32*)(g + 0xAE4))->v = PPC_FADDS(((gf32*)(g + 0xAE4))->v, qf[6].v);
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 8;
}

unsigned int* fn_8013351C(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    (void)scene_evrot_80129894(b, pc);
    ((gs32*)(lbl_8022342C + 0x58))->v = 4;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 4;
}
/* RKO (28/10/26 18:35) — T5.75 (P4): fn_80132098 y fn_80132154, desde el asm: los dos últimos manejadores de lbl_80212868 de esta TU que
 * seguían en stub (índices 0x99 y 0x6E). Ninguna pasada los alcanza aún, pero como stub devolverían NULL y la VM repetiría el
 * 0x2A/00 para siempre, como los de las técnicas de chakra de T7.12. o = el otro personaje (b+0x954 o, sin él, b+0x40); b en
 * GameState +0x860 y o en +0x864; las palabras del script en +0x60..+0x74 y el float de la 4.ª/5.ª en +0x460, y los floats
 * pc[7..9] (lfs/stfs) en +0xAE0..+0xAE8; mensaje 0x800 a las tareas de prioridad 0x10, una vez. Siguen en pc + 10.
 *  - fn_80132098 (evento 2): +0x60 = pc[0], +0x64 = pc[1]·16, +0x68 = pc[2]·16, +0x460 = pc[3], +0x6C/+0x70/+0x74 = pc[4..6].
 *  - fn_80132154 (evento 1): +0x60..+0x6C = pc[0..3], +0x460 = pc[4], +0x70/+0x74 = pc[5], pc[6]. */
unsigned int* fn_80132098(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80132154(struct _SEQ_T* seq, void* b, unsigned int* pc);

unsigned int* fn_80132098(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* g = lbl_8022342C;
    gu32* q = (gu32*)pc;
    u32 o = ((gu32*)((u8*)b + 0x954))->v;

    (void)seq;
    if (o == 0) o = ((gu32*)((u8*)b + 0x40))->v;
    ((gu32*)(g + 0x860))->v = GADDR(b);
    ((gu32*)(g + 0x864))->v = o;
    ((gu32*)(g + 0x60))->v = q[0].v;
    ((gu32*)(g + 0x64))->v = q[1].v << 4;
    ((gu32*)(g + 0x68))->v = q[2].v << 4;
    ((gu32*)(g + 0x460))->v = q[3].v;
    ((gu32*)(g + 0x6C))->v = q[4].v;
    ((gu32*)(g + 0x70))->v = q[5].v;
    ((gu32*)(g + 0x74))->v = q[6].v;
    ((gu32*)(g + 0xAE0))->v = q[7].v;
    ((gu32*)(g + 0xAE4))->v = q[8].v;
    ((gu32*)(g + 0xAE8))->v = q[9].v;
    ((gs32*)(g + 0x58))->v = 2;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 10;
}

unsigned int* fn_80132154(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* g = lbl_8022342C;
    gu32* q = (gu32*)pc;
    u32 o = ((gu32*)((u8*)b + 0x954))->v;

    (void)seq;
    if (o == 0) o = ((gu32*)((u8*)b + 0x40))->v;
    ((gu32*)(g + 0x860))->v = GADDR(b);
    ((gu32*)(g + 0x864))->v = o;
    ((gu32*)(g + 0x60))->v = q[0].v;
    ((gu32*)(g + 0x64))->v = q[1].v;
    ((gu32*)(g + 0x68))->v = q[2].v;
    ((gu32*)(g + 0x6C))->v = q[3].v;
    ((gu32*)(g + 0x460))->v = q[4].v;
    ((gu32*)(g + 0x70))->v = q[5].v;
    ((gu32*)(g + 0x74))->v = q[6].v;
    ((gu32*)(g + 0xAE0))->v = q[7].v;
    ((gu32*)(g + 0xAE4))->v = q[8].v;
    ((gu32*)(g + 0xAE8))->v = q[9].v;
    ((gs32*)(g + 0x58))->v = 1;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 10;
}
/* RKO (28/10/26 19:06) — T5.75 (P2, bloque para code_80129894.c): fn_80132300, desde el asm (era stub sin C; la alcanza fn_80142B20, el
 * j.X de Temari, al posarse en el suelo, en cuanto tiene C). Evento de escena 5 del personaje b, como fn_80132790 con otros
 * campos: GameState +0x860 = b, +0x864 = pos (la dirección, en crudo) y +0x868 = x (otra dirección del llamador, en crudo);
 * ángulos K·(0x4000 - k) en +0xAE0 y K·r en +0xAE4 (r = -(+0x1B0 de b + a) con el bit 0x4 del +0x0 del +0x114 de b y a -
 * +0x1B0 sin él; enteros → float con signo, K = lbl_8027AC78 = 360/65536), +0xAE8 = lbl_8027AC7C (0), f en +0x460, el
 * evento 5 en +0x58 y el +0x4 de b + 1 en +0x54; mensaje 0x800 a las tareas de prioridad 0x10, una vez. */
extern const gf32 lbl_8027AC78;  /* 360/65536 */
extern const gf32 lbl_8027AC7C;  /* 0.0 */
int TskSendMsgTOT(int prio, int msg, int cnt);
void fn_80132300(void* x, void* b, const void* pos, s32 a, s32 k, f32 f);

#define E80132300_W(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define E80132300_F(p, o) (((gf32*)((u8*)(p) + (o)))->v)

void fn_80132300(void* x, void* b, const void* pos, s32 a, s32 k, f32 f) {
    u8* g = lbl_8022342C;
    u32 r;

    E80132300_W(g, 0x860) = GADDR(b);
    E80132300_W(g, 0x864) = GADDR(pos);
    E80132300_W(g, 0x868) = GADDR(x);
    if (E80132300_W(DP(u8, E80132300_W(b, 0x114)), 0x0) & 4) {
        r = 0u - (E80132300_W(b, 0x1B0) + (u32)a);
    } else {
        r = (u32)a - E80132300_W(b, 0x1B0);
    }
    E80132300_F(g, 0xAE8) = lbl_8027AC7C.v;
    E80132300_F(g, 0xAE0) = PPC_FMULS(lbl_8027AC78.v, (f32)(s32)(0x4000u - (u32)k));
    E80132300_F(g, 0x460) = f;
    E80132300_F(g, 0xAE4) = PPC_FMULS(lbl_8027AC78.v, (f32)(s32)r);
    ((gs32*)(g + 0x58))->v = 5;
    E80132300_W(g, 0x54) = E80132300_W(b, 0x4) + 1;
    TskSendMsgTOT(0x10, 0x800, 1);
}
#undef E80132300_W
#undef E80132300_F

/* RKO (30/10/26 08:23) — T5.79 (P4): tsunade_confusion_logic, desde el asm (la llama damage_stuff, battle.c, con (a, b, 6, 0x258) cuando
 * golpea Tsunade, pj 0x1D): si b+0x2A4 es 0, evento de escena 2 (GameState +0x58 = 2, +0x54 = a+0x4 + 1) con b en +0x860,
 * n en +0x60, +0x64 = 0, +0x68 = 0x400, +0x460 = 1.0, t en +0x6C y la posición +0xAE0-+0xAE8 a 0, y TskSendMsgTOT(0x10, 0x800, 1).
 * El orden de las escrituras y la lectura de a+0x4 es el del asm. */
void tsunade_confusion_logic(void* a, void* b, s32 n, s32 t);

void tsunade_confusion_logic(void* a, void* b, s32 n, s32 t) {
    u8* g = lbl_8022342C;
    u32 k;

    if (((gs32*)((u8*)b + 0x2A4))->v != 0) return;
    ((gu32*)(g + 0x860))->v = GADDR(b);
    ((gs32*)(g + 0x60))->v = n;
    ((gs32*)(g + 0x64))->v = 0;
    ((gs32*)(g + 0x68))->v = 0x400;
    ((gf32*)(g + 0x460))->v = lbl_8027ACD4.v;
    ((gs32*)(g + 0x6C))->v = t;
    ((gf32*)(g + 0xAE0))->v = lbl_8027ACC4.v;
    ((gf32*)(g + 0xAE4))->v = lbl_8027ACC4.v;
    ((gf32*)(g + 0xAE8))->v = lbl_8027ACC4.v;
    k = ((gu32*)((u8*)a + 0x4))->v + 1;
    ((gs32*)(g + 0x58))->v = 2;
    ((gu32*)(g + 0x54))->v = k;
    TskSendMsgTOT(0x10, 0x800, 1);
}
#endif
