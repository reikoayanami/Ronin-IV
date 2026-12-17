/* RKO (12/10/26 14:28) — T5.61: game/code_80124ec4.c (0x80124EC4-0x80129894, G4NJDA; tercer tramo del hueco entre code_80114b74.c y code_80148418.c, hasta las entradas del personaje 0x1E; sin parches de SCON4; decomp propio desde el asm de GNT4): efectos por personaje (entradas de lbl_802135C8/lbl_80213670 de los personajes 0x13 —con el pool lbl_80277404 de fn_80128E34/fn_80128E78—, 1/0x25, 7 y 0x1E) y manejadores de eventos de escena de lbl_80212868. En el DOL, su asm original; en el port, C de lo que se alcanza. */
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
void HSD_StateInvalidate();
void M_Alloc_Full();
void PSMTXIdentity();
void PSMTXMultVec();
void PSVECMag();
void SLIB_M_Free__FUlPv();
void TskFree();
void TskReciveMsg();
void TskSendMsgTOT();
void dJointSetCharacterNoMotionDirection();
void fn_80014F24();
void fn_80014FBC();
void fn_8001D71C();
void fn_80021C8C();
void fn_80062090();
void fn_800710B0();
void fn_8007A788();
void fn_8007A7F4();
void fn_8007A81C();
void fn_800E3ED4();
void fn_800E592C();
void fn_800EEC18();
void fn_800EED0C();
void fn_801033B4();
void fn_80103484();
void fn_80114B0C();
void fn_801D7D88();
void fn_801D7E68();
void fn_801D8520();
void fn_801D8F38();
void fog_disable();
extern u8 jumptable_802139B0[];
extern u8 jumptable_802139DC[];
extern u8 jumptable_80213A00[];
extern u8 jumptable_80213A2C[];
extern u8 lbl_80204E30[];
extern u8 lbl_80204E3C[];
extern u8 lbl_802139A0[];
extern u8 lbl_80222BA8[];
extern u8 lbl_80222FB0[];
extern u8 lbl_802233A8[];
extern u8 lbl_8022342C[];
extern u8 lbl_8027703C[4];
extern u8 lbl_802773EC[4];
extern u8 lbl_80277400[4];
extern u8 lbl_80277404[4];
extern const gf32 lbl_8027A9EC;
extern const gf32 lbl_8027A9F0;
extern const gf32 lbl_8027A9F4;
extern const gf32 lbl_8027A9F8;
extern const gf32 lbl_8027A9FC;
extern const gf64 lbl_8027AA00;
extern const gf32 lbl_8027AA08;
extern const gf32 lbl_8027AA0C;
extern const gf32 lbl_8027AA10;
extern const gf32 lbl_8027AA14;
extern const gf64 lbl_8027AA18;
extern const gf64 lbl_8027AA20;
extern const gf32 lbl_8027AA28;
extern const gf64 lbl_8027AA30;
extern const gf64 lbl_8027AA38;
extern const gf32 lbl_8027AA40;
extern const gf32 lbl_8027AA44;
extern const gf32 lbl_8027AA48;
extern const gf32 lbl_8027AA4C;
extern const gf64 lbl_8027AA50;
extern const gf32 lbl_8027AA58;
extern const gf32 lbl_8027AA5C;
extern const gf32 lbl_8027AA60;
extern const gf64 lbl_8027AA68;
extern const gf64 lbl_8027AA70;
extern const gf64 lbl_8027AA78;
void memset();
void fn_80124EC4();
void fn_80124F04();
void fn_8012592C();
void fn_80125B48();
void fn_80125C70();
void fn_8012718C();
void fn_801271CC();
void fn_801271F8();
void fn_80127224();
void fn_801273BC();
void fn_801273F0();
void fn_80127C08();
void fn_80128738();
void fn_80128794();
void fn_8012891C();
void fn_80128B68();
void fn_80128E34();
void fn_80128E78();
void fn_80128EB8();
void fn_80128F3C();
void fn_80128FCC();
void fn_80129030();
void fn_80129058();
void fn_80129080();
void fn_801290D0();
void fn_80129238();
void fn_80129288();
void fn_801292D8();
void fn_80129328();
void fn_8012934C();
void fn_80129370();
void fn_8012941C();
void fn_80129420();
void fn_80129424();
void fn_80129520();
void fn_801295E4();
void fn_8012969C();
void fn_801297E0();
void fn_8012984C();
void fn_80129870();

asm void fn_80124EC4() {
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

asm void fn_80124F04() {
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
    lwz r5, 0x28(r3)
    mr r25, r4
    lwz r4, 0x24(r3)
    addi r3, r1, 0x14
    lfs f0, 0xc(r5)
    lfs f1, 0xc(r4)
    fsubs f0, f1, f0
    stfs f0, 0x14(r1)
    lfs f1, 0x10(r4)
    lfs f0, 0x10(r5)
    fsubs f0, f1, f0
    stfs f0, 0x18(r1)
    lfs f1, 0x14(r4)
    lfs f0, 0x14(r5)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F4(r2)
    fcmpu cr0, f0, f1
    beq lbl_80124FCC
    lfs f0, lbl_8027A9F8(r2)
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
    b lbl_80125010
lbl_80124FCC:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027A9FC(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F8(r2)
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
lbl_80125010:
    lwz r27, 0x44(r25)
    lis r31, 0xcc01
    lfs f31, lbl_8027A9F4(r2)
    lis r30, 0x4330
    lfs f29, 0x44(r1)
    lfs f27, 0x4c(r1)
    lfs f28, 0x48(r1)
    lfd f30, lbl_8027AA00(r2)
    b lbl_801258D4
lbl_80125034:
    li r3, 0x0
    li r4, 0x0
    li r5, 0x1
    li r6, 0x4
    bl GXSetTevOrder
    lwz r5, 0xcc(r28)
    li r3, 0x80
    li r4, 0x0
    subi r0, r5, 0x2
    rlwinm r5, r0, 2, 16, 29
    bl GXBegin
    lwz r4, 0x58(r28)
    addi r3, r1, 0x14
    lfs f1, 0xc(r4)
    lfs f0, 0x0(r4)
    fsubs f0, f1, f0
    stfs f0, 0x14(r1)
    lfs f1, 0x10(r4)
    lfs f0, 0x4(r4)
    fsubs f0, f1, f0
    stfs f0, 0x18(r1)
    lfs f1, 0x14(r4)
    lfs f0, 0x8(r4)
    fsubs f0, f1, f0
    stfs f0, 0x1c(r1)
    bl PSVECMag
    fcmpu cr0, f31, f1
    beq lbl_801250D4
    lfs f0, lbl_8027A9F8(r2)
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
    b lbl_80125118
lbl_801250D4:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027A9FC(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F8(r2)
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
lbl_80125118:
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
    beq lbl_80125188
    lfs f0, lbl_8027A9F8(r2)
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
    b lbl_801251CC
lbl_80125188:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_8027A9FC(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F8(r2)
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
lbl_801251CC:
    lbz r0, 0x124(r28)
    li r26, 0x0
    lwz r3, 0x58(r28)
    li r29, 0x0
    lfs f3, 0xd0(r28)
    stw r0, 0x84(r1)
    fneg f8, f3
    lfs f1, 0x38(r1)
    lfs f4, 0x3c(r1)
    lfs f0, 0x40(r1)
    fmuls f7, f1, f3
    stw r30, 0x80(r1)
    fmuls f5, f4, f3
    lfs f2, 0x0(r3)
    fmuls f10, f1, f8
    lfd f1, 0x80(r1)
    fmuls f3, f0, f3
    lfs f6, 0x4(r3)
    fmuls f9, f4, f8
    lfs f4, 0x8(r3)
    fmuls f8, f0, f8
    lfs f0, 0x12c(r28)
    fsubs f1, f1, f30
    stfs f7, 0x2c(r1)
    fadds f7, f2, f7
    stfs f5, 0x30(r1)
    fmuls f26, f1, f0
    fadds f5, f6, f5
    stfs f3, 0x34(r1)
    fadds f3, f4, f3
    fadds f2, f2, f10
    stfs f10, 0x20(r1)
    fadds f1, f6, f9
    fadds f0, f4, f8
    stfs f9, 0x24(r1)
    fctiwz f25, f26
    stfs f8, 0x28(r1)
    stfs f7, 0x50(r1)
    stfs f5, 0x54(r1)
    stfs f3, 0x58(r1)
    stfs f2, 0x74(r1)
    stfs f1, 0x78(r1)
    stfs f0, 0x7c(r1)
    b lbl_80125598
lbl_8012527C:
    addi r0, r26, 0x1
    lwz r4, 0x58(r28)
    mulli r25, r0, 0xc
    addi r3, r1, 0x14
    add r5, r4, r29
    lfs f0, 0x0(r5)
    add r4, r4, r25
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
    beq lbl_80125300
    lfs f0, lbl_8027A9F8(r2)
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
    b lbl_80125344
lbl_80125300:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027A9FC(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F8(r2)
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
lbl_80125344:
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
    beq lbl_801253B4
    lfs f0, lbl_8027A9F8(r2)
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
    b lbl_801253F8
lbl_801253B4:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_8027A9FC(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F8(r2)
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
lbl_801253F8:
    lwz r3, 0x58(r28)
    li r0, 0x0
    lfs f5, 0xd0(r28)
    add r3, r3, r25
    lfs f0, 0x50(r1)
    lfs f4, 0x0(r3)
    fneg f6, f5
    lfs f3, 0x4(r3)
    lfs f2, 0x8(r3)
    lfs f1, 0x54(r1)
    stfs f0, -0x8000(r31)
    lfs f0, 0x58(r1)
    stfs f1, -0x8000(r31)
    lfs f1, 0x38(r1)
    stfs f0, -0x8000(r31)
    fmuls f12, f1, f5
    lfs f0, 0x3c(r1)
    lbz r6, 0x123(r28)
    fmuls f9, f1, f6
    lbz r5, 0x122(r28)
    fmuls f11, f0, f5
    lbz r4, 0x121(r28)
    fmuls f1, f0, f6
    stfd f25, 0x80(r1)
    fadds f8, f4, f12
    lfs f0, 0x40(r1)
    fadds f7, f3, f11
    stb r4, -0x8000(r31)
    lwz r3, 0x84(r1)
    fmuls f10, f0, f5
    stb r5, -0x8000(r31)
    fmuls f0, f0, f6
    fadds f5, f4, f9
    stb r6, -0x8000(r31)
    fadds f4, f3, f1
    fadds f6, f2, f10
    stb r3, -0x8000(r31)
    fadds f3, f2, f0
    stb r0, -0x8000(r31)
    stfs f8, -0x8000(r31)
    stfs f7, -0x8000(r31)
    stfs f6, -0x8000(r31)
    stfd f25, 0x88(r1)
    lbz r5, 0x123(r28)
    lbz r4, 0x122(r28)
    lbz r3, 0x121(r28)
    lwz r0, 0x8c(r1)
    stb r3, -0x8000(r31)
    stb r4, -0x8000(r31)
    stb r5, -0x8000(r31)
    stfs f12, 0x2c(r1)
    stfs f11, 0x30(r1)
    stfs f10, 0x34(r1)
    stfs f9, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    stfs f8, 0x5c(r1)
    stfs f7, 0x60(r1)
    stfs f6, 0x64(r1)
    stfs f5, 0x68(r1)
    stfs f4, 0x6c(r1)
    stfs f3, 0x70(r1)
    stb r0, -0x8000(r31)
    li r0, 0x1
    stfd f25, 0x90(r1)
    lfs f2, 0x74(r1)
    li r4, 0x2
    stb r0, -0x8000(r31)
    li r0, 0x3
    lfs f1, 0x78(r1)
    addi r29, r29, 0xc
    stfs f5, -0x8000(r31)
    addi r26, r26, 0x1
    lfs f0, 0x7c(r1)
    stfs f4, -0x8000(r31)
    lwz r5, 0x94(r1)
    stfs f3, -0x8000(r31)
    lbz r7, 0x123(r28)
    lbz r6, 0x122(r28)
    lbz r3, 0x121(r28)
    stfd f25, 0x98(r1)
    stb r3, -0x8000(r31)
    lwz r3, 0x9c(r1)
    stb r6, -0x8000(r31)
    stb r7, -0x8000(r31)
    stb r5, -0x8000(r31)
    stb r4, -0x8000(r31)
    stfs f2, -0x8000(r31)
    stfs f1, -0x8000(r31)
    stfs f0, -0x8000(r31)
    lbz r6, 0x123(r28)
    lbz r5, 0x122(r28)
    lbz r4, 0x121(r28)
    stfs f8, 0x50(r1)
    stb r4, -0x8000(r31)
    stb r5, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r3, -0x8000(r31)
    stb r0, -0x8000(r31)
    stfs f7, 0x54(r1)
    stfs f6, 0x58(r1)
    stfs f5, 0x74(r1)
    stfs f4, 0x78(r1)
    stfs f3, 0x7c(r1)
lbl_80125598:
    lwz r3, 0xcc(r28)
    subi r0, r3, 0x2
    cmpw r26, r0
    blt lbl_8012527C
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    bl GXSetTevOrder
    li r3, 0x80
    li r4, 0x0
    li r5, 0x4
    bl GXBegin
    addi r0, r26, 0x1
    lwz r6, 0x58(r28)
    mulli r4, r26, 0xc
    addi r3, r1, 0x14
    mulli r25, r0, 0xc
    add r5, r6, r4
    lfs f0, 0x0(r5)
    add r4, r6, r25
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
    beq lbl_80125654
    lfs f0, lbl_8027A9F8(r2)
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
    b lbl_80125698
lbl_80125654:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027A9FC(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F8(r2)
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
lbl_80125698:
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
    beq lbl_80125708
    lfs f0, lbl_8027A9F8(r2)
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
    b lbl_8012574C
lbl_80125708:
    lfs f1, 0x8(r1)
    addi r3, r1, 0x8
    lfs f0, lbl_8027A9FC(r2)
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F8(r2)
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
lbl_8012574C:
    lwz r0, 0x58(r28)
    fctiwz f3, f26
    lfs f8, 0xd0(r28)
    li r3, 0x0
    add r4, r0, r25
    lfs f5, 0x38(r1)
    lfs f2, 0x0(r4)
    lfs f6, 0x4(r4)
    fmuls f13, f5, f8
    lfs f4, 0x8(r4)
    fneg f25, f8
    lfs f0, 0x50(r1)
    lfs f1, 0x54(r1)
    fadds f7, f2, f13
    stfs f0, -0x8000(r31)
    fmuls f10, f5, f25
    lfs f0, 0x58(r1)
    stfs f1, -0x8000(r31)
    lfs f5, 0x3c(r1)
    fadds f1, f2, f10
    stfs f0, -0x8000(r31)
    fmuls f12, f5, f8
    lfs f0, 0x40(r1)
    lbz r6, 0x123(r28)
    fmuls f9, f5, f25
    stfd f3, 0x98(r1)
    fmuls f11, f0, f8
    lbz r5, 0x122(r28)
    fmuls f8, f0, f25
    lbz r0, 0x121(r28)
    fadds f2, f4, f11
    lwz r4, 0x9c(r1)
    fadds f5, f6, f12
    stb r0, -0x8000(r31)
    fadds f0, f6, f9
    stb r5, -0x8000(r31)
    fadds f4, f4, f8
    stb r6, -0x8000(r31)
    stb r4, -0x8000(r31)
    stb r3, -0x8000(r31)
    stfs f7, -0x8000(r31)
    stfs f5, -0x8000(r31)
    stfs f2, -0x8000(r31)
    stfd f3, 0x90(r1)
    lbz r5, 0x123(r28)
    lbz r4, 0x122(r28)
    lbz r3, 0x121(r28)
    lwz r0, 0x94(r1)
    stb r3, -0x8000(r31)
    stb r4, -0x8000(r31)
    li r4, 0x2
    stb r5, -0x8000(r31)
    stb r0, -0x8000(r31)
    li r0, 0x1
    stb r0, -0x8000(r31)
    li r0, 0x3
    stfs f1, -0x8000(r31)
    stfs f0, -0x8000(r31)
    stfs f4, -0x8000(r31)
    stfd f3, 0x88(r1)
    lbz r7, 0x123(r28)
    stfs f2, 0x64(r1)
    lbz r6, 0x122(r28)
    lbz r3, 0x121(r28)
    stfs f1, 0x68(r1)
    lwz r5, 0x8c(r1)
    stb r3, -0x8000(r31)
    lfs f2, 0x74(r1)
    stb r6, -0x8000(r31)
    lfs f1, 0x78(r1)
    stb r7, -0x8000(r31)
    stb r5, -0x8000(r31)
    stb r4, -0x8000(r31)
    stfs f2, -0x8000(r31)
    stfs f0, 0x6c(r1)
    lfs f0, 0x7c(r1)
    stfs f1, -0x8000(r31)
    stfs f0, -0x8000(r31)
    stfd f3, 0x80(r1)
    lbz r6, 0x123(r28)
    lbz r5, 0x122(r28)
    lbz r4, 0x121(r28)
    lwz r3, 0x84(r1)
    stb r4, -0x8000(r31)
    stb r5, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r3, -0x8000(r31)
    stb r0, -0x8000(r31)
    stfs f13, 0x2c(r1)
    lwz r27, 0x8(r27)
    stfs f12, 0x30(r1)
    stfs f11, 0x34(r1)
    stfs f10, 0x20(r1)
    stfs f9, 0x24(r1)
    stfs f8, 0x28(r1)
    stfs f7, 0x5c(r1)
    stfs f5, 0x60(r1)
    stfs f4, 0x70(r1)
lbl_801258D4:
    lwz r28, 0x0(r27)
    cmplwi r28, 0x1
    bne lbl_80125034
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

asm void fn_8012592C() {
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
    lwz r0, lbl_8027A9EC(r2)
    addi r4, r1, 0xc
    li r3, 0x4
    stw r0, 0xc(r1)
    bl GXSetChanAmbColor
    lwz r0, lbl_8027A9F0(r2)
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

asm void fn_80125B48() {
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
    bne lbl_80125C58
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    blt lbl_80125C58
    cmpwi r0, 0xf8
    blt lbl_80125B8C
    b lbl_80125C58
lbl_80125B8C:
    lwz r5, 0xc(r31)
    lwz r0, 0x868(r5)
    cmpwi r0, 0x0
    bgt lbl_80125C58
    lis r4, 0x8
    lwz r5, 0x130(r5)
    addi r0, r4, 0x2
    and. r0, r5, r0
    bne lbl_80125C58
    mr r4, r31
    bl fn_8012592C
    lis r4, lbl_80204E3C@ha
    li r3, 0xd
    addi r4, r4, lbl_80204E3C@l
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
    bl fn_80124F04
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_80125C58:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80125C70() {
    nofralloc
    stwu r1, -0x100(r1)
    mflr r0
    stw r0, 0x104(r1)
    stfd f31, 0xf0(r1)
    psq_st f31, 0xf8(r1), 0, 0
    stfd f30, 0xe0(r1)
    psq_st f30, 0xe8(r1), 0, 0
    stfd f29, 0xd0(r1)
    psq_st f29, 0xd8(r1), 0, 0
    stfd f28, 0xc0(r1)
    psq_st f28, 0xc8(r1), 0, 0
    stfd f27, 0xb0(r1)
    psq_st f27, 0xb8(r1), 0, 0
    stfd f26, 0xa0(r1)
    psq_st f26, 0xa8(r1), 0, 0
    stmw r22, 0x78(r1)
    mr r29, r3
    li r30, 0x0
    lwz r28, 0x44(r3)
    b lbl_80127138
lbl_80125CC0:
    lwz r0, 0x2c(r31)
    cmplwi r0, 0x8
    bgt lbl_80127134
    lis r3, jumptable_802139DC@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_802139DC@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r3, 0xd4(r31)
    addi r4, r31, 0x3c
    addi r5, r1, 0x50
    addi r0, r3, 0x1
    stw r0, 0xd4(r31)
    lwz r3, 0x34(r31)
    bl PSMTXMultVec
    lwz r3, 0x38(r31)
    addi r4, r31, 0x48
    addi r5, r1, 0x44
    bl PSMTXMultVec
    lwz r0, 0x28(r31)
    cmplwi r0, 0xa
    bgt lbl_80125EA0
    lis r3, jumptable_802139B0@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_802139B0@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r4, 0xd4(r31)
    lis r5, 0x4330
    lwz r0, 0xd8(r31)
    addi r3, r1, 0x38
    xoris r4, r4, 0x8000
    stw r5, 0x60(r1)
    xoris r0, r0, 0x8000
    lfd f3, lbl_8027AA18(r2)
    stw r4, 0x64(r1)
    addi r4, r1, 0x50
    lfs f0, lbl_8027A9F8(r2)
    lfd f1, 0x60(r1)
    stw r0, 0x6c(r1)
    fsubs f2, f1, f3
    stw r5, 0x68(r1)
    lfd f1, 0x68(r1)
    fsubs f1, f1, f3
    fdivs f26, f2, f1
    fsubs f30, f0, f26
    fmuls f1, f30, f30
    bl fn_8007A7F4
    lfs f0, lbl_8027AA08(r2)
    addi r3, r1, 0x2c
    addi r4, r31, 0xac
    fmuls f0, f0, f30
    fmuls f1, f0, f26
    bl fn_8007A7F4
    fmuls f1, f26, f26
    addi r3, r1, 0x20
    addi r4, r1, 0x44
    bl fn_8007A7F4
    addi r3, r1, 0x38
    addi r5, r1, 0x2c
    mr r4, r3
    bl fn_8007A81C
    addi r3, r31, 0x98
    addi r4, r1, 0x38
    addi r5, r1, 0x20
    bl fn_8007A81C
    b lbl_80125EA0
    lwz r4, 0xd4(r31)
    lis r5, 0x4330
    lwz r0, 0xd8(r31)
    addi r3, r1, 0x38
    xoris r4, r4, 0x8000
    stw r5, 0x68(r1)
    xoris r0, r0, 0x8000
    lfd f3, lbl_8027AA18(r2)
    stw r4, 0x6c(r1)
    addi r4, r1, 0x50
    lfs f0, lbl_8027A9F8(r2)
    lfd f1, 0x68(r1)
    stw r0, 0x64(r1)
    fsubs f2, f1, f3
    stw r5, 0x60(r1)
    lfd f1, 0x60(r1)
    fsubs f1, f1, f3
    fdivs f27, f2, f1
    fsubs f30, f0, f27
    fmuls f31, f30, f30
    fmuls f1, f30, f31
    bl fn_8007A7F4
    lfs f0, lbl_8027AA0C(r2)
    addi r3, r1, 0x2c
    addi r4, r31, 0xac
    fmuls f0, f0, f31
    fmuls f1, f27, f0
    bl fn_8007A7F4
    lfs f0, lbl_8027AA0C(r2)
    fmuls f31, f27, f27
    addi r3, r1, 0x20
    addi r4, r31, 0xb8
    fmuls f0, f0, f30
    fmuls f1, f0, f31
    bl fn_8007A7F4
    fmuls f1, f27, f31
    addi r3, r1, 0x14
    addi r4, r1, 0x44
    bl fn_8007A7F4
    addi r3, r1, 0x38
    addi r5, r1, 0x2c
    mr r4, r3
    bl fn_8007A81C
    addi r3, r1, 0x20
    addi r5, r1, 0x14
    mr r4, r3
    bl fn_8007A81C
    addi r3, r31, 0x98
    addi r4, r1, 0x38
    addi r5, r1, 0x20
    bl fn_8007A81C
lbl_80125EA0:
    lwz r3, 0x24(r29)
    subi r22, r3, 0x1
    mulli r25, r22, 0xc
    b lbl_80125ED0
lbl_80125EB0:
    subi r0, r22, 0x1
    lwz r4, 0x54(r31)
    mulli r0, r0, 0xc
    add r3, r4, r25
    add r4, r4, r0
    bl dJointSetCharacterNoMotionDirection
    subi r25, r25, 0xc
    subi r22, r22, 0x1
lbl_80125ED0:
    cmpwi r22, 0x0
    bgt lbl_80125EB0
    lwz r3, 0x54(r31)
    addi r4, r31, 0x98
    bl dJointSetCharacterNoMotionDirection
    lwz r4, 0x24(r29)
    cmpwi r4, 0x4
    bge lbl_80125EFC
    li r27, 0x0
    li r25, 0x1
    b lbl_80125F0C
lbl_80125EFC:
    srawi r3, r4, 2
    subi r0, r4, 0x1
    addze r27, r3
    subf r25, r27, r0
lbl_80125F0C:
    lwz r3, 0x28(r29)
    lis r0, 0x4330
    li r26, 0x0
    stw r0, 0x68(r1)
    subi r0, r3, 0x1
    lfd f1, lbl_8027AA18(r2)
    xoris r0, r0, 0x8000
    lfs f31, lbl_8027A9F8(r2)
    stw r0, 0x6c(r1)
    mulli r23, r25, 0xc
    lfs f27, lbl_8027A9F4(r2)
    mr r24, r26
    lfd f0, 0x68(r1)
    mulli r22, r27, 0xc
    lfs f30, lbl_8027AA0C(r2)
    fsubs f0, f0, f1
    fdivs f26, f31, f0
    b lbl_80125FF0
lbl_80125F54:
    fsubs f29, f31, f27
    addi r3, r1, 0x38
    addi r4, r1, 0x50
    fmuls f28, f29, f29
    fmuls f1, f29, f28
    bl fn_8007A7F4
    fmuls f0, f30, f28
    lwz r0, 0x54(r31)
    addi r3, r1, 0x2c
    add r4, r0, r23
    fmuls f1, f27, f0
    bl fn_8007A7F4
    fmuls f0, f30, f29
    lwz r0, 0x54(r31)
    fmuls f28, f27, f27
    addi r3, r1, 0x20
    add r4, r0, r22
    fmuls f1, f0, f28
    bl fn_8007A7F4
    fmuls f1, f27, f28
    lwz r4, 0x54(r31)
    addi r3, r1, 0x14
    bl fn_8007A7F4
    addi r3, r1, 0x38
    addi r5, r1, 0x2c
    mr r4, r3
    bl fn_8007A81C
    addi r3, r1, 0x20
    addi r5, r1, 0x14
    mr r4, r3
    bl fn_8007A81C
    lwz r0, 0x58(r31)
    addi r4, r1, 0x38
    addi r5, r1, 0x20
    add r3, r0, r24
    bl fn_8007A81C
    fadds f27, f27, f26
    addi r24, r24, 0xc
    addi r26, r26, 0x1
lbl_80125FF0:
    lwz r3, 0x28(r29)
    subi r0, r3, 0x1
    cmpw r26, r0
    blt lbl_80125F54
    mulli r0, r0, 0xc
    lwz r3, 0x58(r31)
    addi r4, r31, 0x98
    add r3, r3, r0
    bl dJointSetCharacterNoMotionDirection
    lwz r3, 0xd4(r31)
    lwz r0, 0xd8(r31)
    cmpw r3, r0
    blt lbl_8012610C
    srwi r0, r27, 31
    lwz r4, 0x54(r31)
    add r0, r0, r27
    addi r3, r1, 0x38
    srawi r0, r0, 1
    subf r25, r0, r25
    mulli r0, r25, 0xc
    add r4, r4, r0
    bl dJointSetCharacterNoMotionDirection
    lfs f1, lbl_8027AA10(r2)
    addi r3, r1, 0x2c
    addi r4, r1, 0x50
    addi r5, r1, 0x44
    bl fn_8012718C
    lwz r3, 0x24(r29)
    lis r0, 0x4330
    li r23, 0x0
    stw r0, 0x68(r1)
    subi r0, r3, 0x1
    lfd f1, lbl_8027AA18(r2)
    xoris r0, r0, 0x8000
    lfs f2, lbl_8027A9F8(r2)
    stw r0, 0x6c(r1)
    mr r22, r23
    lfs f27, lbl_8027A9F4(r2)
    lfd f0, 0x68(r1)
    fsubs f0, f0, f1
    fdivs f26, f2, f0
    b lbl_801260BC
lbl_80126098:
    lwz r0, 0x54(r31)
    fmr f1, f27
    addi r4, r1, 0x38
    addi r5, r1, 0x2c
    add r3, r0, r22
    bl fn_8012718C
    fadds f27, f27, f26
    addi r22, r22, 0xc
    addi r23, r23, 0x1
lbl_801260BC:
    lwz r3, 0x24(r29)
    subi r0, r3, 0x1
    cmpw r23, r0
    blt lbl_80126098
    mulli r0, r0, 0xc
    lwz r3, 0x54(r31)
    addi r4, r1, 0x38
    add r3, r3, r0
    bl dJointSetCharacterNoMotionDirection
    lwz r3, 0x24(r29)
    subi r0, r3, 0x1
    stw r0, 0xd4(r31)
    lwz r0, 0x28(r31)
    cmpwi r0, 0xa
    beq lbl_80126104
    li r0, 0x1
    stw r0, 0x2c(r31)
    b lbl_8012610C
lbl_80126104:
    li r0, 0x6
    stw r0, 0x2c(r31)
lbl_8012610C:
    addi r30, r30, 0x1
    b lbl_80127134
    lwz r3, 0x34(r31)
    addi r4, r31, 0x3c
    addi r5, r1, 0x50
    bl PSMTXMultVec
    lwz r3, 0x38(r31)
    addi r4, r31, 0x48
    addi r5, r1, 0x44
    bl PSMTXMultVec
    lwz r3, 0x54(r31)
    addi r4, r1, 0x50
    lfs f1, lbl_8027AA10(r2)
    addi r5, r1, 0x44
    bl fn_8012718C
    lwz r3, 0xd4(r31)
    lis r6, 0x4330
    lwz r5, 0x24(r29)
    xoris r3, r3, 0x8000
    stw r6, 0x68(r1)
    xoris r4, r5, 0x8000
    subi r0, r5, 0x1
    stw r3, 0x6c(r1)
    mulli r0, r0, 0xc
    lfd f2, lbl_8027AA18(r2)
    lfd f0, 0x68(r1)
    stw r4, 0x64(r1)
    fsubs f1, f0, f2
    lwz r5, 0x54(r31)
    stw r6, 0x60(r1)
    add r3, r5, r0
    lfd f0, 0x60(r1)
    mr r4, r3
    fsubs f0, f0, f2
    fdivs f1, f1, f0
    bl fn_8012718C
    lwz r3, 0x24(r29)
    lis r0, 0x4330
    stw r0, 0x70(r1)
    li r23, 0x1
    subi r0, r3, 0x1
    lfd f1, lbl_8027AA18(r2)
    xoris r0, r0, 0x8000
    lfs f2, lbl_8027A9F8(r2)
    stw r0, 0x74(r1)
    li r22, 0xc
    lfd f0, 0x70(r1)
    fsubs f0, f0, f1
    fdivs f26, f2, f0
    fmr f27, f26
    b lbl_801261FC
lbl_801261D8:
    mulli r0, r0, 0xc
    lwz r5, 0x54(r31)
    fmr f1, f27
    add r3, r5, r22
    add r4, r5, r0
    bl fn_8012718C
    fadds f27, f27, f26
    addi r22, r22, 0xc
    addi r23, r23, 0x1
lbl_801261FC:
    lwz r3, 0x24(r29)
    subi r0, r3, 0x1
    cmpw r23, r0
    blt lbl_801261D8
    lwz r3, 0x28(r29)
    lis r0, 0x4330
    li r23, 0x0
    stw r0, 0x70(r1)
    subi r0, r3, 0x1
    lfd f1, lbl_8027AA18(r2)
    xoris r0, r0, 0x8000
    lfs f31, lbl_8027A9F8(r2)
    stw r0, 0x74(r1)
    mr r22, r23
    lfs f27, lbl_8027A9F4(r2)
    lfd f0, 0x70(r1)
    lfs f30, lbl_8027AA08(r2)
    fsubs f0, f0, f1
    fdivs f26, f31, f0
    b lbl_801262C4
lbl_8012624C:
    fsubs f28, f31, f27
    addi r3, r1, 0x38
    addi r4, r1, 0x50
    fmuls f1, f28, f28
    bl fn_8007A7F4
    lwz r4, 0x24(r29)
    fmuls f0, f30, f28
    lwz r5, 0x54(r31)
    addi r3, r1, 0x2c
    subi r0, r4, 0x1
    mulli r0, r0, 0xc
    fmuls f1, f0, f27
    add r4, r5, r0
    bl fn_8007A7F4
    fmuls f1, f27, f27
    addi r3, r1, 0x20
    addi r4, r1, 0x44
    bl fn_8007A7F4
    addi r3, r1, 0x38
    addi r5, r1, 0x2c
    mr r4, r3
    bl fn_8007A81C
    lwz r0, 0x58(r31)
    addi r4, r1, 0x38
    addi r5, r1, 0x20
    add r3, r0, r22
    bl fn_8007A81C
    fadds f27, f27, f26
    addi r22, r22, 0xc
    addi r23, r23, 0x1
lbl_801262C4:
    lwz r3, 0x28(r29)
    subi r0, r3, 0x1
    cmpw r23, r0
    blt lbl_8012624C
    mulli r0, r0, 0xc
    lwz r3, 0x58(r31)
    addi r4, r1, 0x44
    add r3, r3, r0
    bl dJointSetCharacterNoMotionDirection
    lwz r3, 0xd4(r31)
    subic. r0, r3, 0x1
    stw r0, 0xd4(r31)
    bgt lbl_8012632C
    li r23, 0x1
    li r22, 0xc
    b lbl_80126318
lbl_80126304:
    lwz r4, 0x54(r31)
    add r3, r4, r22
    bl dJointSetCharacterNoMotionDirection
    addi r22, r22, 0xc
    addi r23, r23, 0x1
lbl_80126318:
    lwz r0, 0x24(r29)
    cmpw r23, r0
    blt lbl_80126304
    li r0, 0x2
    stw r0, 0x2c(r31)
lbl_8012632C:
    addi r30, r30, 0x1
    b lbl_80127134
    lwz r3, 0x24(r29)
    subi r23, r3, 0x1
    mulli r22, r23, 0xc
    b lbl_80126364
lbl_80126344:
    subi r0, r23, 0x1
    lwz r4, 0x54(r31)
    mulli r0, r0, 0xc
    add r3, r4, r22
    add r4, r4, r0
    bl dJointSetCharacterNoMotionDirection
    subi r22, r22, 0xc
    subi r23, r23, 0x1
lbl_80126364:
    cmpwi r23, 0x0
    bgt lbl_80126344
    lwz r3, 0x34(r31)
    addi r4, r31, 0x3c
    addi r5, r1, 0x50
    bl PSMTXMultVec
    lwz r3, 0x38(r31)
    addi r4, r31, 0x48
    addi r5, r1, 0x44
    bl PSMTXMultVec
    lwz r3, 0x54(r31)
    addi r4, r1, 0x50
    lfs f1, lbl_8027AA10(r2)
    addi r5, r1, 0x44
    bl fn_8012718C
    lwz r5, 0x24(r29)
    addi r3, r1, 0x38
    lwz r4, 0x54(r31)
    subi r0, r5, 0x1
    mulli r0, r0, 0xc
    add r5, r4, r0
    bl fn_8007A788
    addi r3, r1, 0x2c
    addi r4, r1, 0x38
    bl fn_80021C8C
    addi r3, r1, 0x38
    bl PSVECMag
    addi r3, r1, 0x20
    addi r4, r1, 0x2c
    bl fn_8007A7F4
    lwz r4, 0x54(r31)
    addi r3, r1, 0x14
    addi r5, r1, 0x20
    bl fn_8007A81C
    li r3, 0x0
    bl fn_80062090
    lfs f0, 0x18(r1)
    fcmpo cr0, f0, f1
    bge lbl_8012640C
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x18(r1)
lbl_8012640C:
    lwz r3, 0x28(r29)
    lis r0, 0x4330
    li r23, 0x0
    stw r0, 0x70(r1)
    subi r0, r3, 0x1
    lfd f1, lbl_8027AA18(r2)
    xoris r0, r0, 0x8000
    lfs f31, lbl_8027A9F8(r2)
    stw r0, 0x74(r1)
    mr r22, r23
    lfs f27, lbl_8027A9F4(r2)
    lfd f0, 0x70(r1)
    lfs f30, lbl_8027AA08(r2)
    fsubs f0, f0, f1
    fdivs f26, f31, f0
    b lbl_801264B4
lbl_8012644C:
    fsubs f28, f31, f27
    addi r3, r1, 0x38
    addi r4, r1, 0x50
    fmuls f1, f28, f28
    bl fn_8007A7F4
    fmuls f0, f30, f28
    addi r3, r1, 0x2c
    addi r4, r1, 0x14
    fmuls f1, f0, f27
    bl fn_8007A7F4
    fmuls f1, f27, f27
    addi r3, r1, 0x20
    addi r4, r1, 0x44
    bl fn_8007A7F4
    addi r3, r1, 0x38
    addi r5, r1, 0x2c
    mr r4, r3
    bl fn_8007A81C
    lwz r0, 0x58(r31)
    addi r4, r1, 0x38
    addi r5, r1, 0x20
    add r3, r0, r22
    bl fn_8007A81C
    fadds f27, f27, f26
    addi r22, r22, 0xc
    addi r23, r23, 0x1
lbl_801264B4:
    lwz r3, 0x28(r29)
    subi r0, r3, 0x1
    cmpw r23, r0
    blt lbl_8012644C
    mulli r0, r0, 0xc
    lwz r3, 0x58(r31)
    addi r4, r1, 0x44
    add r3, r3, r0
    bl dJointSetCharacterNoMotionDirection
    addi r30, r30, 0x1
    b lbl_80127134
    lwz r3, 0x24(r29)
    subi r23, r3, 0x1
    mulli r22, r23, 0xc
    b lbl_80126510
lbl_801264F0:
    subi r0, r23, 0x1
    lwz r4, 0x54(r31)
    mulli r0, r0, 0xc
    add r3, r4, r22
    add r4, r4, r0
    bl dJointSetCharacterNoMotionDirection
    subi r22, r22, 0xc
    subi r23, r23, 0x1
lbl_80126510:
    cmpwi r23, 0x0
    bgt lbl_801264F0
    lwz r3, 0x34(r31)
    addi r4, r31, 0x3c
    addi r5, r1, 0x50
    bl PSMTXMultVec
    lwz r3, 0x38(r31)
    addi r4, r31, 0x48
    addi r5, r1, 0x44
    bl PSMTXMultVec
    lwz r3, 0x54(r31)
    addi r4, r1, 0x50
    lfs f1, lbl_8027AA10(r2)
    addi r5, r1, 0x44
    bl fn_8012718C
    lwz r5, 0x24(r29)
    addi r3, r1, 0x38
    lwz r4, 0x54(r31)
    subi r0, r5, 0x1
    mulli r0, r0, 0xc
    add r5, r4, r0
    bl fn_8007A788
    addi r3, r1, 0x2c
    addi r4, r1, 0x38
    bl fn_80021C8C
    addi r3, r1, 0x38
    bl PSVECMag
    addi r3, r1, 0x20
    addi r4, r1, 0x2c
    bl fn_8007A7F4
    lwz r4, 0x54(r31)
    addi r3, r1, 0x8
    addi r5, r1, 0x20
    bl fn_8007A81C
    li r3, 0x0
    bl fn_80062090
    lfs f0, 0xc(r1)
    fcmpo cr0, f0, f1
    bge lbl_801265B8
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0xc(r1)
lbl_801265B8:
    lwz r0, 0xc8(r31)
    lwz r3, 0xc4(r31)
    slwi r0, r0, 1
    add r0, r3, r0
    cmpwi r0, 0x2
    beq lbl_801266E8
    bge lbl_801265E0
    cmpwi r0, 0x1
    bge lbl_801265EC
    b lbl_801268DC
lbl_801265E0:
    cmpwi r0, 0x4
    bge lbl_801268DC
    b lbl_801267E4
lbl_801265EC:
    lwz r3, 0x28(r29)
    lis r0, 0x4330
    li r23, 0x0
    stw r0, 0x70(r1)
    subi r0, r3, 0x1
    lfd f1, lbl_8027AA18(r2)
    xoris r0, r0, 0x8000
    lfs f31, lbl_8027A9F8(r2)
    stw r0, 0x74(r1)
    mr r22, r23
    lfs f27, lbl_8027A9F4(r2)
    lfd f0, 0x70(r1)
    lfs f30, lbl_8027AA0C(r2)
    fsubs f0, f0, f1
    fdivs f26, f31, f0
    b lbl_801266C0
lbl_8012662C:
    fsubs f28, f31, f27
    addi r3, r1, 0x38
    addi r4, r1, 0x50
    fmuls f29, f28, f28
    fmuls f1, f28, f29
    bl fn_8007A7F4
    fmuls f0, f30, f29
    addi r3, r1, 0x2c
    addi r4, r31, 0x5c
    fmuls f1, f27, f0
    bl fn_8007A7F4
    fmuls f0, f30, f28
    addi r3, r1, 0x20
    fmuls f28, f27, f27
    addi r4, r1, 0x8
    fmuls f1, f0, f28
    bl fn_8007A7F4
    fmuls f1, f27, f28
    addi r3, r1, 0x14
    addi r4, r1, 0x44
    bl fn_8007A7F4
    addi r3, r1, 0x38
    addi r5, r1, 0x2c
    mr r4, r3
    bl fn_8007A81C
    addi r3, r1, 0x20
    addi r5, r1, 0x14
    mr r4, r3
    bl fn_8007A81C
    lwz r0, 0x58(r31)
    addi r4, r1, 0x38
    addi r5, r1, 0x20
    add r3, r0, r22
    bl fn_8007A81C
    fadds f27, f27, f26
    addi r22, r22, 0xc
    addi r23, r23, 0x1
lbl_801266C0:
    lwz r3, 0x28(r29)
    subi r0, r3, 0x1
    cmpw r23, r0
    blt lbl_8012662C
    mulli r0, r0, 0xc
    lwz r3, 0x58(r31)
    addi r4, r1, 0x44
    add r3, r3, r0
    bl dJointSetCharacterNoMotionDirection
    b lbl_801268DC
lbl_801266E8:
    lwz r3, 0x28(r29)
    lis r0, 0x4330
    li r23, 0x0
    stw r0, 0x70(r1)
    subi r0, r3, 0x1
    lfd f1, lbl_8027AA18(r2)
    xoris r0, r0, 0x8000
    lfs f31, lbl_8027A9F8(r2)
    stw r0, 0x74(r1)
    mr r22, r23
    lfs f27, lbl_8027A9F4(r2)
    lfd f0, 0x70(r1)
    lfs f30, lbl_8027AA0C(r2)
    fsubs f0, f0, f1
    fdivs f26, f31, f0
    b lbl_801267BC
lbl_80126728:
    fsubs f28, f31, f27
    addi r3, r1, 0x38
    addi r4, r1, 0x50
    fmuls f29, f28, f28
    fmuls f1, f28, f29
    bl fn_8007A7F4
    fmuls f0, f30, f29
    addi r3, r1, 0x2c
    addi r4, r1, 0x8
    fmuls f1, f27, f0
    bl fn_8007A7F4
    fmuls f0, f30, f28
    addi r3, r1, 0x20
    fmuls f28, f27, f27
    addi r4, r31, 0x68
    fmuls f1, f0, f28
    bl fn_8007A7F4
    fmuls f1, f27, f28
    addi r3, r1, 0x14
    addi r4, r1, 0x44
    bl fn_8007A7F4
    addi r3, r1, 0x38
    addi r5, r1, 0x2c
    mr r4, r3
    bl fn_8007A81C
    addi r3, r1, 0x20
    addi r5, r1, 0x14
    mr r4, r3
    bl fn_8007A81C
    lwz r0, 0x58(r31)
    addi r4, r1, 0x38
    addi r5, r1, 0x20
    add r3, r0, r22
    bl fn_8007A81C
    fadds f27, f27, f26
    addi r22, r22, 0xc
    addi r23, r23, 0x1
lbl_801267BC:
    lwz r3, 0x28(r29)
    subi r0, r3, 0x1
    cmpw r23, r0
    blt lbl_80126728
    mulli r0, r0, 0xc
    lwz r3, 0x58(r31)
    addi r4, r1, 0x44
    add r3, r3, r0
    bl dJointSetCharacterNoMotionDirection
    b lbl_801268DC
lbl_801267E4:
    lwz r3, 0x28(r29)
    lis r0, 0x4330
    li r23, 0x0
    stw r0, 0x70(r1)
    subi r0, r3, 0x1
    lfd f1, lbl_8027AA18(r2)
    xoris r0, r0, 0x8000
    lfs f31, lbl_8027A9F8(r2)
    stw r0, 0x74(r1)
    mr r22, r23
    lfs f27, lbl_8027A9F4(r2)
    lfd f0, 0x70(r1)
    lfs f30, lbl_8027AA0C(r2)
    fsubs f0, f0, f1
    fdivs f26, f31, f0
    b lbl_801268B8
lbl_80126824:
    fsubs f28, f31, f27
    addi r3, r1, 0x38
    addi r4, r1, 0x50
    fmuls f29, f28, f28
    fmuls f1, f28, f29
    bl fn_8007A7F4
    fmuls f0, f30, f29
    addi r3, r1, 0x2c
    addi r4, r31, 0x5c
    fmuls f1, f27, f0
    bl fn_8007A7F4
    fmuls f0, f30, f28
    addi r3, r1, 0x20
    fmuls f28, f27, f27
    addi r4, r31, 0x68
    fmuls f1, f0, f28
    bl fn_8007A7F4
    fmuls f1, f27, f28
    addi r3, r1, 0x14
    addi r4, r1, 0x44
    bl fn_8007A7F4
    addi r3, r1, 0x38
    addi r5, r1, 0x2c
    mr r4, r3
    bl fn_8007A81C
    addi r3, r1, 0x20
    addi r5, r1, 0x14
    mr r4, r3
    bl fn_8007A81C
    lwz r0, 0x58(r31)
    addi r4, r1, 0x38
    addi r5, r1, 0x20
    add r3, r0, r22
    bl fn_8007A81C
    fadds f27, f27, f26
    addi r22, r22, 0xc
    addi r23, r23, 0x1
lbl_801268B8:
    lwz r3, 0x28(r29)
    subi r0, r3, 0x1
    cmpw r23, r0
    blt lbl_80126824
    mulli r0, r0, 0xc
    lwz r3, 0x58(r31)
    addi r4, r1, 0x44
    add r3, r3, r0
    bl dJointSetCharacterNoMotionDirection
lbl_801268DC:
    addi r30, r30, 0x1
    b lbl_80127134
    lwz r3, 0x34(r31)
    addi r4, r31, 0x3c
    addi r5, r31, 0x5c
    bl PSMTXMultVec
    lis r3, lbl_80204E30@ha
    lfs f30, lbl_8027A9F4(r2)
    addi r22, r3, lbl_80204E30@l
    mr r24, r31
    mr r25, r31
    addi r23, r31, 0xc
    li r26, 0x1
lbl_80126910:
    lfs f1, 0x60(r23)
    li r3, 0x0
    lfs f0, 0x0(r22)
    fsubs f0, f1, f0
    stfs f0, 0x60(r23)
    bl fn_80062090
    lfs f0, 0x60(r23)
    fcmpo cr0, f0, f1
    bge lbl_80126940
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x60(r23)
lbl_80126940:
    addi r3, r1, 0x38
    addi r4, r24, 0x5c
    addi r5, r23, 0x5c
    bl fn_8007A788
    addi r3, r1, 0x38
    bl PSVECMag
    lfs f0, 0x8c(r25)
    fsubs f26, f1, f0
    fcmpo cr0, f26, f30
    ble lbl_80126994
    addi r3, r1, 0x2c
    addi r4, r1, 0x38
    bl fn_80021C8C
    fmr f1, f26
    addi r3, r1, 0x20
    addi r4, r1, 0x2c
    bl fn_8007A7F4
    addi r3, r23, 0x5c
    addi r5, r1, 0x20
    mr r4, r3
    bl fn_8007A81C
lbl_80126994:
    addi r26, r26, 0x1
    addi r22, r22, 0x4
    cmpwi r26, 0x4
    addi r24, r24, 0xc
    addi r25, r25, 0x4
    addi r23, r23, 0xc
    blt lbl_80126910
    lwz r3, 0x28(r29)
    lis r0, 0x4330
    li r23, 0x0
    stw r0, 0x70(r1)
    subi r0, r3, 0x1
    lfd f1, lbl_8027AA18(r2)
    xoris r0, r0, 0x8000
    lfs f31, lbl_8027A9F8(r2)
    stw r0, 0x74(r1)
    mr r22, r23
    lfs f27, lbl_8027A9F4(r2)
    lfd f0, 0x70(r1)
    lfs f30, lbl_8027AA0C(r2)
    fsubs f0, f0, f1
    fdivs f26, f31, f0
    b lbl_80126A84
lbl_801269F0:
    fsubs f28, f31, f27
    addi r3, r1, 0x38
    addi r4, r31, 0x5c
    fmuls f29, f28, f28
    fmuls f1, f28, f29
    bl fn_8007A7F4
    fmuls f0, f30, f29
    addi r3, r1, 0x2c
    addi r4, r31, 0x68
    fmuls f1, f27, f0
    bl fn_8007A7F4
    fmuls f0, f30, f28
    addi r3, r1, 0x20
    fmuls f28, f27, f27
    addi r4, r31, 0x74
    fmuls f1, f0, f28
    bl fn_8007A7F4
    fmuls f1, f27, f28
    addi r3, r1, 0x14
    addi r4, r31, 0x80
    bl fn_8007A7F4
    addi r3, r1, 0x38
    addi r5, r1, 0x2c
    mr r4, r3
    bl fn_8007A81C
    addi r3, r1, 0x20
    addi r5, r1, 0x14
    mr r4, r3
    bl fn_8007A81C
    lwz r0, 0x58(r31)
    addi r4, r1, 0x38
    addi r5, r1, 0x20
    add r3, r0, r22
    bl fn_8007A81C
    fadds f27, f27, f26
    addi r22, r22, 0xc
    addi r23, r23, 0x1
lbl_80126A84:
    lwz r3, 0x28(r29)
    subi r0, r3, 0x1
    cmpw r23, r0
    blt lbl_801269F0
    mulli r0, r0, 0xc
    lwz r3, 0x58(r31)
    addi r4, r31, 0x80
    add r3, r3, r0
    bl dJointSetCharacterNoMotionDirection
    addi r30, r30, 0x1
    b lbl_80127134
    lwz r3, 0xcc(r31)
    subi r0, r3, 0x1
    cmpwi r0, 0x3
    stw r0, 0xcc(r31)
    bge lbl_80126ADC
    addi r3, r31, 0xc
    bl fn_800EEC18
    mr r3, r31
    addi r4, r31, 0x18
    addi r5, r29, 0x48
    bl fn_800EED0C
lbl_80126ADC:
    addi r30, r30, 0x1
    b lbl_80127134
    lwz r3, 0x34(r31)
    addi r4, r31, 0x3c
    addi r5, r1, 0x50
    bl PSMTXMultVec
    lwz r3, 0x38(r31)
    addi r4, r31, 0x48
    addi r5, r1, 0x44
    bl PSMTXMultVec
    lwz r3, 0x54(r31)
    addi r4, r1, 0x50
    lfs f1, lbl_8027AA10(r2)
    addi r5, r1, 0x44
    bl fn_8012718C
    lwz r3, 0xd4(r31)
    lis r6, 0x4330
    lwz r5, 0x24(r29)
    xoris r3, r3, 0x8000
    stw r6, 0x70(r1)
    xoris r4, r5, 0x8000
    subi r0, r5, 0x1
    stw r3, 0x74(r1)
    mulli r0, r0, 0xc
    lfd f2, lbl_8027AA18(r2)
    lfd f0, 0x70(r1)
    stw r4, 0x6c(r1)
    fsubs f1, f0, f2
    lwz r5, 0x54(r31)
    stw r6, 0x68(r1)
    add r3, r5, r0
    lfd f0, 0x68(r1)
    mr r4, r3
    fsubs f0, f0, f2
    fdivs f1, f1, f0
    bl fn_8012718C
    lwz r3, 0x24(r29)
    lis r0, 0x4330
    stw r0, 0x60(r1)
    li r26, 0x1
    subi r0, r3, 0x1
    lfd f1, lbl_8027AA18(r2)
    xoris r0, r0, 0x8000
    lfs f2, lbl_8027A9F8(r2)
    stw r0, 0x64(r1)
    li r27, 0xc
    lfd f0, 0x60(r1)
    fsubs f0, f0, f1
    fdivs f27, f2, f0
    fmr f28, f27
    b lbl_80126C1C
lbl_80126BA8:
    lwz r0, 0x24(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80126BF0
    lfs f1, lbl_8027A9F4(r2)
    addi r5, r1, 0x38
    lfs f0, lbl_8027AA14(r2)
    stfs f1, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
    lwz r4, 0x24(r29)
    lwz r3, 0xc(r29)
    subi r0, r4, 0x1
    lwz r7, 0x54(r31)
    mulli r6, r0, 0xc
    lwz r0, 0x1b0(r3)
    neg r4, r0
    add r3, r7, r6
    bl fn_800E3ED4
lbl_80126BF0:
    lwz r3, 0x24(r29)
    fmr f1, f28
    lwz r5, 0x54(r31)
    subi r0, r3, 0x1
    mulli r0, r0, 0xc
    add r3, r5, r27
    add r4, r5, r0
    bl fn_8012718C
    fadds f28, f28, f27
    addi r27, r27, 0xc
    addi r26, r26, 0x1
lbl_80126C1C:
    lwz r3, 0x24(r29)
    subi r0, r3, 0x1
    cmpw r26, r0
    blt lbl_80126BA8
    lwz r3, 0x28(r29)
    lis r0, 0x4330
    li r23, 0x0
    stw r0, 0x70(r1)
    subi r0, r3, 0x1
    lfd f1, lbl_8027AA18(r2)
    xoris r0, r0, 0x8000
    lfs f31, lbl_8027A9F8(r2)
    stw r0, 0x74(r1)
    mr r22, r23
    lfs f29, lbl_8027A9F4(r2)
    lfd f0, 0x70(r1)
    lfs f30, lbl_8027AA08(r2)
    fsubs f0, f0, f1
    fdivs f27, f31, f0
    b lbl_80126CE4
lbl_80126C6C:
    fsubs f28, f31, f29
    addi r3, r1, 0x38
    addi r4, r1, 0x50
    fmuls f1, f28, f28
    bl fn_8007A7F4
    lwz r4, 0x24(r29)
    fmuls f0, f30, f28
    lwz r5, 0x54(r31)
    addi r3, r1, 0x2c
    subi r0, r4, 0x1
    mulli r0, r0, 0xc
    fmuls f1, f0, f29
    add r4, r5, r0
    bl fn_8007A7F4
    fmuls f1, f29, f29
    addi r3, r1, 0x20
    addi r4, r1, 0x44
    bl fn_8007A7F4
    addi r3, r1, 0x38
    addi r5, r1, 0x2c
    mr r4, r3
    bl fn_8007A81C
    lwz r0, 0x58(r31)
    addi r4, r1, 0x38
    addi r5, r1, 0x20
    add r3, r0, r22
    bl fn_8007A81C
    fadds f29, f29, f27
    addi r22, r22, 0xc
    addi r23, r23, 0x1
lbl_80126CE4:
    lwz r3, 0x28(r29)
    subi r0, r3, 0x1
    cmpw r23, r0
    blt lbl_80126C6C
    mulli r0, r0, 0xc
    lwz r3, 0x58(r31)
    addi r4, r1, 0x44
    add r3, r3, r0
    bl dJointSetCharacterNoMotionDirection
    addi r30, r30, 0x1
    b lbl_80127134
    lwz r3, 0x24(r29)
    subi r23, r3, 0x1
    mulli r22, r23, 0xc
    b lbl_80126D40
lbl_80126D20:
    subi r0, r23, 0x1
    lwz r4, 0x54(r31)
    mulli r0, r0, 0xc
    add r3, r4, r22
    add r4, r4, r0
    bl dJointSetCharacterNoMotionDirection
    subi r22, r22, 0xc
    subi r23, r23, 0x1
lbl_80126D40:
    cmpwi r23, 0x0
    bgt lbl_80126D20
    lwz r3, 0x34(r31)
    addi r4, r31, 0x3c
    addi r5, r1, 0x50
    bl PSMTXMultVec
    lwz r3, 0x38(r31)
    addi r4, r31, 0x48
    addi r5, r1, 0x44
    bl PSMTXMultVec
    lwz r3, 0x54(r31)
    addi r4, r1, 0x50
    lfs f1, lbl_8027AA10(r2)
    addi r5, r1, 0x44
    bl fn_8012718C
    lwz r5, 0x24(r29)
    addi r3, r1, 0x38
    lwz r4, 0x54(r31)
    subi r0, r5, 0x1
    mulli r0, r0, 0xc
    add r5, r4, r0
    bl fn_8007A788
    addi r3, r1, 0x2c
    addi r4, r1, 0x38
    bl fn_80021C8C
    addi r3, r1, 0x38
    bl PSVECMag
    addi r3, r1, 0x20
    addi r4, r1, 0x2c
    bl fn_8007A7F4
    lwz r0, 0x24(r31)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_80126DD8
    lwz r4, 0x54(r31)
    addi r3, r1, 0x14
    addi r5, r1, 0x20
    bl fn_8007A81C
    b lbl_80126DE8
lbl_80126DD8:
    lwz r4, 0x54(r31)
    addi r3, r1, 0x14
    addi r5, r1, 0x20
    bl fn_8007A788
lbl_80126DE8:
    li r3, 0x0
    bl fn_80062090
    lfs f0, 0x18(r1)
    fcmpo cr0, f0, f1
    bge lbl_80126E08
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x18(r1)
lbl_80126E08:
    lwz r3, 0x28(r29)
    lis r0, 0x4330
    li r23, 0x0
    stw r0, 0x70(r1)
    subi r0, r3, 0x1
    lfd f1, lbl_8027AA18(r2)
    xoris r0, r0, 0x8000
    lfs f31, lbl_8027A9F8(r2)
    stw r0, 0x74(r1)
    mr r22, r23
    lfs f29, lbl_8027A9F4(r2)
    lfd f0, 0x70(r1)
    lfs f30, lbl_8027AA08(r2)
    fsubs f0, f0, f1
    fdivs f27, f31, f0
    b lbl_80126EB0
lbl_80126E48:
    fsubs f28, f31, f29
    addi r3, r1, 0x38
    addi r4, r1, 0x50
    fmuls f1, f28, f28
    bl fn_8007A7F4
    fmuls f0, f30, f28
    addi r3, r1, 0x2c
    addi r4, r1, 0x14
    fmuls f1, f0, f29
    bl fn_8007A7F4
    fmuls f1, f29, f29
    addi r3, r1, 0x20
    addi r4, r1, 0x44
    bl fn_8007A7F4
    addi r3, r1, 0x38
    addi r5, r1, 0x2c
    mr r4, r3
    bl fn_8007A81C
    lwz r0, 0x58(r31)
    addi r4, r1, 0x38
    addi r5, r1, 0x20
    add r3, r0, r22
    bl fn_8007A81C
    fadds f29, f29, f27
    addi r22, r22, 0xc
    addi r23, r23, 0x1
lbl_80126EB0:
    lwz r3, 0x28(r29)
    subi r0, r3, 0x1
    cmpw r23, r0
    blt lbl_80126E48
    mulli r0, r0, 0xc
    lwz r3, 0x58(r31)
    addi r4, r1, 0x44
    add r3, r3, r0
    bl dJointSetCharacterNoMotionDirection
    addi r30, r30, 0x1
    b lbl_80127134
    lwz r3, 0xcc(r31)
    subi r0, r3, 0x1
    cmpwi r0, 0x3
    stw r0, 0xcc(r31)
    bge lbl_80126F0C
    addi r3, r31, 0xc
    bl fn_800EEC18
    mr r3, r31
    addi r4, r31, 0x18
    addi r5, r29, 0x48
    bl fn_800EED0C
    b lbl_80127130
lbl_80126F0C:
    lwz r3, 0x34(r31)
    addi r4, r31, 0x3c
    addi r5, r1, 0x50
    bl PSMTXMultVec
    lwz r3, 0x38(r31)
    addi r4, r31, 0x48
    addi r5, r1, 0x44
    bl PSMTXMultVec
    lwz r3, 0x54(r31)
    addi r4, r1, 0x50
    lfs f1, lbl_8027AA10(r2)
    addi r5, r1, 0x44
    bl fn_8012718C
    lwz r3, 0xd4(r31)
    lis r6, 0x4330
    lwz r5, 0x24(r29)
    xoris r3, r3, 0x8000
    stw r6, 0x70(r1)
    xoris r4, r5, 0x8000
    subi r0, r5, 0x1
    stw r3, 0x74(r1)
    mulli r0, r0, 0xc
    lfd f2, lbl_8027AA18(r2)
    lfd f0, 0x70(r1)
    stw r4, 0x6c(r1)
    fsubs f1, f0, f2
    lwz r5, 0x54(r31)
    stw r6, 0x68(r1)
    add r3, r5, r0
    lfd f0, 0x68(r1)
    mr r4, r3
    fsubs f0, f0, f2
    fdivs f1, f1, f0
    bl fn_8012718C
    lwz r3, 0x24(r29)
    lis r0, 0x4330
    stw r0, 0x60(r1)
    li r26, 0x1
    subi r0, r3, 0x1
    lfd f1, lbl_8027AA18(r2)
    xoris r0, r0, 0x8000
    lfs f2, lbl_8027A9F8(r2)
    stw r0, 0x64(r1)
    li r27, 0xc
    lfd f0, 0x60(r1)
    fsubs f0, f0, f1
    fdivs f27, f2, f0
    fmr f28, f27
    b lbl_80127044
lbl_80126FD0:
    lwz r0, 0x24(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80127018
    lfs f1, lbl_8027A9F4(r2)
    addi r5, r1, 0x38
    lfs f0, lbl_8027AA14(r2)
    stfs f1, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
    lwz r4, 0x24(r29)
    lwz r3, 0xc(r29)
    subi r0, r4, 0x1
    lwz r7, 0x54(r31)
    mulli r6, r0, 0xc
    lwz r0, 0x1b0(r3)
    neg r4, r0
    add r3, r7, r6
    bl fn_800E3ED4
lbl_80127018:
    lwz r3, 0x24(r29)
    fmr f1, f28
    lwz r5, 0x54(r31)
    subi r0, r3, 0x1
    mulli r0, r0, 0xc
    add r3, r5, r27
    add r4, r5, r0
    bl fn_8012718C
    fadds f28, f28, f27
    addi r27, r27, 0xc
    addi r26, r26, 0x1
lbl_80127044:
    lwz r3, 0x24(r29)
    subi r0, r3, 0x1
    cmpw r26, r0
    blt lbl_80126FD0
    lwz r3, 0x28(r29)
    lis r0, 0x4330
    li r23, 0x0
    stw r0, 0x70(r1)
    subi r0, r3, 0x1
    lfd f1, lbl_8027AA18(r2)
    xoris r0, r0, 0x8000
    lfs f30, lbl_8027A9F8(r2)
    stw r0, 0x74(r1)
    mr r22, r23
    lfs f29, lbl_8027A9F4(r2)
    lfd f0, 0x70(r1)
    lfs f31, lbl_8027AA08(r2)
    fsubs f0, f0, f1
    fdivs f27, f30, f0
    b lbl_8012710C
lbl_80127094:
    fsubs f28, f30, f29
    addi r3, r1, 0x38
    addi r4, r1, 0x50
    fmuls f1, f28, f28
    bl fn_8007A7F4
    lwz r4, 0x24(r29)
    fmuls f0, f31, f28
    lwz r5, 0x54(r31)
    addi r3, r1, 0x2c
    subi r0, r4, 0x1
    mulli r0, r0, 0xc
    fmuls f1, f0, f29
    add r4, r5, r0
    bl fn_8007A7F4
    fmuls f1, f29, f29
    addi r3, r1, 0x20
    addi r4, r1, 0x44
    bl fn_8007A7F4
    addi r3, r1, 0x38
    addi r5, r1, 0x2c
    mr r4, r3
    bl fn_8007A81C
    lwz r0, 0x58(r31)
    addi r4, r1, 0x38
    addi r5, r1, 0x20
    add r3, r0, r22
    bl fn_8007A81C
    fadds f29, f29, f27
    addi r22, r22, 0xc
    addi r23, r23, 0x1
lbl_8012710C:
    lwz r3, 0x28(r29)
    subi r0, r3, 0x1
    cmpw r23, r0
    blt lbl_80127094
    mulli r0, r0, 0xc
    lwz r3, 0x58(r31)
    addi r4, r1, 0x44
    add r3, r3, r0
    bl dJointSetCharacterNoMotionDirection
lbl_80127130:
    addi r30, r30, 0x1
lbl_80127134:
    lwz r28, 0x8(r28)
lbl_80127138:
    lwz r31, 0x0(r28)
    cmplwi r31, 0x1
    bne lbl_80125CC0
    mr r3, r30
    psq_l f31, 0xf8(r1), 0, 0
    lfd f31, 0xf0(r1)
    psq_l f30, 0xe8(r1), 0, 0
    lfd f30, 0xe0(r1)
    psq_l f29, 0xd8(r1), 0, 0
    lfd f29, 0xd0(r1)
    psq_l f28, 0xc8(r1), 0, 0
    lfd f28, 0xc0(r1)
    psq_l f27, 0xb8(r1), 0, 0
    lfd f27, 0xb0(r1)
    psq_l f26, 0xa8(r1), 0, 0
    lfd f26, 0xa0(r1)
    lmw r22, 0x78(r1)
    lwz r0, 0x104(r1)
    mtlr r0
    addi r1, r1, 0x100
    blr
}

asm void fn_8012718C() {
    nofralloc
    lfs f2, 0x0(r5)
    lfs f0, 0x0(r4)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x0(r3)
    lfs f2, 0x4(r5)
    lfs f0, 0x4(r4)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x4(r3)
    lfs f2, 0x8(r5)
    lfs f0, 0x8(r4)
    fsubs f0, f0, f2
    fmadds f0, f1, f0, f2
    stfs f0, 0x8(r3)
    blr
}

asm void fn_801271CC() {
    nofralloc
    lwz r5, 0x44(r3)
    li r0, 0x8
    b lbl_801271E0
lbl_801271D8:
    stw r0, 0x2c(r4)
    lwz r5, 0x8(r5)
lbl_801271E0:
    lwz r4, 0x0(r5)
    cmplwi r4, 0x1
    bne lbl_801271D8
    li r0, 0x0
    stw r0, 0x10(r3)
    blr
}

asm void fn_801271F8() {
    nofralloc
    lwz r5, 0x44(r3)
    li r0, 0x5
    b lbl_8012720C
lbl_80127204:
    stw r0, 0x2c(r4)
    lwz r5, 0x8(r5)
lbl_8012720C:
    lwz r4, 0x0(r5)
    cmplwi r4, 0x1
    bne lbl_80127204
    li r0, 0x0
    stw r0, 0x10(r3)
    blr
}

asm void fn_80127224() {
    nofralloc
    lwz r0, 0x0(r4)
    lwz r4, 0x4(r4)
    cmpwi r0, 0x0
    bne lbl_80127260
    cmpwi r4, 0x0
    blt lbl_80127260
    lwz r6, 0x28(r3)
    srwi r5, r6, 31
    add r5, r5, r6
    srawi r5, r5, 1
    cmpw r4, r5
    ble lbl_80127260
    addi r4, r5, 0x1
    li r0, 0x1
    b lbl_80127290
lbl_80127260:
    cmpwi r0, 0x1
    bne lbl_80127290
    cmpwi r4, 0x0
    blt lbl_80127290
    lwz r6, 0x28(r3)
    srwi r5, r6, 31
    add r5, r5, r6
    srawi r5, r5, 1
    cmpw r4, r5
    bge lbl_80127290
    li r0, 0x0
    subi r4, r5, 0x1
lbl_80127290:
    mulli r7, r4, 0xc
    lwz r9, 0x44(r3)
    b lbl_801273AC
lbl_8012729C:
    lwz r3, 0x2c(r8)
    cmpwi r3, 0x4
    beqlr
    bgelr
    cmpwi r3, 0x2
    bge lbl_801272C4
    cmpwi r3, 0x0
    bgelr
    blr
    blr
lbl_801272C4:
    cmpwi r0, 0x1
    beq lbl_80127344
    bge lbl_801273A8
    cmpwi r0, 0x0
    bge lbl_801272DC
    b lbl_801273A8
lbl_801272DC:
    cmpwi r4, 0x0
    blt lbl_80127324
    lwz r3, 0xc4(r8)
    cmpwi r3, 0x0
    bnelr
    lwz r6, 0x58(r8)
    li r5, 0x1
    li r3, 0x3
    add r6, r6, r7
    lfs f0, 0x0(r6)
    stfs f0, 0x5c(r8)
    lfs f0, 0x4(r6)
    stfs f0, 0x60(r8)
    lfs f0, 0x8(r6)
    stfs f0, 0x64(r8)
    stw r5, 0xc4(r8)
    stw r3, 0x2c(r8)
    b lbl_801273A8
lbl_80127324:
    li r3, 0x0
    stw r3, 0xc4(r8)
    lwz r3, 0xc8(r8)
    cmpwi r3, 0x0
    bne lbl_801273A8
    li r3, 0x2
    stw r3, 0x2c(r8)
    b lbl_801273A8
lbl_80127344:
    cmpwi r4, 0x0
    blt lbl_8012738C
    lwz r3, 0xc8(r8)
    cmpwi r3, 0x0
    bnelr
    lwz r6, 0x58(r8)
    li r5, 0x1
    li r3, 0x3
    add r6, r6, r7
    lfs f0, 0x0(r6)
    stfs f0, 0x68(r8)
    lfs f0, 0x4(r6)
    stfs f0, 0x6c(r8)
    lfs f0, 0x8(r6)
    stfs f0, 0x70(r8)
    stw r5, 0xc8(r8)
    stw r3, 0x2c(r8)
    b lbl_801273A8
lbl_8012738C:
    li r3, 0x0
    stw r3, 0xc8(r8)
    lwz r3, 0xc4(r8)
    cmpwi r3, 0x0
    bne lbl_801273A8
    li r3, 0x2
    stw r3, 0x2c(r8)
lbl_801273A8:
    lwz r9, 0x8(r9)
lbl_801273AC:
    lwz r8, 0x0(r9)
    cmplwi r8, 0x1
    bne lbl_8012729C
    blr
}

asm void fn_801273BC() {
    nofralloc
    lwz r5, 0x44(r3)
    b lbl_801273E0
lbl_801273C4:
    lwz r0, 0x0(r4)
    stw r0, 0x134(r3)
    stw r0, 0x130(r3)
    lwz r0, 0x24(r3)
    ori r0, r0, 0x2
    stw r0, 0x24(r3)
    lwz r5, 0x8(r5)
lbl_801273E0:
    lwz r3, 0x0(r5)
    cmplwi r3, 0x1
    bne lbl_801273C4
    blr
}

asm void fn_801273F0() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    cmpwi r4, 0x1
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r3
    stw r30, 0x38(r1)
    stw r29, 0x34(r1)
    beq lbl_8012782C
    bge lbl_80127BEC
    cmpwi r4, 0x0
    bge lbl_80127424
    b lbl_80127BEC
lbl_80127424:
    lwz r29, 0x44(r31)
    b lbl_8012781C
lbl_8012742C:
    lwz r0, 0x2c(r30)
    cmpwi r0, 0x2
    bne lbl_80127818
    lwz r3, 0x38(r30)
    addi r4, r30, 0x3c
    lwz r0, 0x34(r30)
    addi r5, r30, 0x5c
    stw r0, 0x38(r30)
    stw r3, 0x34(r30)
    lfs f3, 0x48(r30)
    lfs f2, 0x4c(r30)
    lfs f1, 0x50(r30)
    lfs f0, 0x3c(r30)
    stfs f3, 0x8(r1)
    stfs f0, 0x48(r30)
    lfs f0, 0x40(r30)
    stfs f2, 0xc(r1)
    stfs f0, 0x4c(r30)
    lfs f0, 0x44(r30)
    stfs f1, 0x10(r1)
    stfs f0, 0x50(r30)
    stfs f3, 0x3c(r30)
    stfs f2, 0x40(r30)
    stfs f1, 0x44(r30)
    lwz r3, 0x34(r30)
    bl PSMTXMultVec
    lwz r3, 0x38(r30)
    addi r4, r30, 0x48
    addi r5, r30, 0x80
    bl PSMTXMultVec
    lwz r4, 0x24(r31)
    addi r3, r1, 0x20
    lwz r5, 0x54(r30)
    subi r0, r4, 0x1
    mulli r0, r0, 0xc
    lfs f1, 0x0(r5)
    add r4, r5, r0
    lfs f0, 0x0(r4)
    fsubs f0, f1, f0
    stfs f0, 0x20(r1)
    lfs f1, 0x4(r5)
    lfs f0, 0x4(r4)
    fsubs f0, f1, f0
    stfs f0, 0x24(r1)
    lfs f1, 0x8(r5)
    lfs f0, 0x8(r4)
    fsubs f0, f1, f0
    stfs f0, 0x28(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F4(r2)
    fcmpu cr0, f0, f1
    beq lbl_8012752C
    lfs f0, lbl_8027A9F8(r2)
    lfs f2, 0x20(r1)
    fdivs f3, f0, f1
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_80127570
lbl_8012752C:
    lfs f1, 0x20(r1)
    addi r3, r1, 0x20
    lfs f0, lbl_8027A9FC(r2)
    fadds f0, f1, f0
    stfs f0, 0x20(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F8(r2)
    lfs f2, 0x20(r1)
    fdivs f3, f0, f1
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
lbl_80127570:
    addi r3, r1, 0x20
    bl PSVECMag
    lfs f3, 0x14(r1)
    li r3, 0x0
    lfs f2, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f3, f3, f1
    fmuls f2, f2, f1
    fmuls f1, f0, f1
    stfs f3, 0x14(r1)
    stfs f2, 0x18(r1)
    stfs f1, 0x1c(r1)
    lwz r4, 0x54(r30)
    lfs f0, 0x0(r4)
    fadds f0, f0, f3
    stfs f0, 0x20(r1)
    lfs f0, 0x4(r4)
    fadds f0, f0, f2
    stfs f0, 0x24(r1)
    lfs f0, 0x8(r4)
    fadds f0, f0, f1
    stfs f0, 0x28(r1)
    bl fn_80062090
    lfs f0, 0x24(r1)
    fcmpo cr0, f0, f1
    bge lbl_801275E4
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x24(r1)
lbl_801275E4:
    lfs f0, 0x20(r1)
    addi r3, r1, 0x14
    lfs f4, lbl_8027AA10(r2)
    stfs f0, 0x74(r30)
    lfs f0, 0x24(r1)
    stfs f0, 0x78(r30)
    lfs f0, 0x28(r1)
    stfs f0, 0x7c(r30)
    lfs f2, 0x74(r30)
    lfs f1, 0x5c(r30)
    fsubs f0, f1, f2
    fmadds f0, f4, f0, f2
    stfs f0, 0x20(r1)
    fsubs f1, f1, f0
    lfs f3, 0x78(r30)
    lfs f2, 0x60(r30)
    fsubs f0, f2, f3
    fmadds f0, f4, f0, f3
    stfs f0, 0x24(r1)
    fsubs f0, f2, f0
    lfs f5, 0x7c(r30)
    lfs f3, 0x64(r30)
    fsubs f2, f3, f5
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    fmadds f1, f4, f2, f5
    fsubs f0, f3, f1
    stfs f1, 0x28(r1)
    stfs f0, 0x1c(r1)
    bl PSVECMag
    lfd f0, lbl_8027AA20(r2)
    fcmpo cr0, f1, f0
    ble lbl_8012777C
    lfs f1, 0x74(r30)
    addi r3, r1, 0x20
    lfs f0, 0x5c(r30)
    fsubs f0, f1, f0
    stfs f0, 0x20(r1)
    lfs f1, 0x78(r30)
    lfs f0, 0x60(r30)
    fsubs f0, f1, f0
    stfs f0, 0x24(r1)
    lfs f1, 0x7c(r30)
    lfs f0, 0x64(r30)
    fsubs f0, f1, f0
    stfs f0, 0x28(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F4(r2)
    fcmpu cr0, f0, f1
    beq lbl_801276DC
    lfs f0, lbl_8027A9F8(r2)
    lfs f2, 0x20(r1)
    fdivs f3, f0, f1
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    b lbl_80127720
lbl_801276DC:
    lfs f1, 0x20(r1)
    addi r3, r1, 0x20
    lfs f0, lbl_8027A9FC(r2)
    fadds f0, f1, f0
    stfs f0, 0x20(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F8(r2)
    lfs f2, 0x20(r1)
    fdivs f3, f0, f1
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
lbl_80127720:
    lfs f2, 0x20(r1)
    lfs f3, lbl_8027AA28(r2)
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    lfs f0, 0x5c(r30)
    fadds f0, f0, f2
    stfs f0, 0x68(r30)
    lfs f1, 0x60(r30)
    lfs f0, 0x18(r1)
    fadds f0, f1, f0
    stfs f0, 0x6c(r30)
    lfs f1, 0x64(r30)
    lfs f0, 0x1c(r1)
    fadds f0, f1, f0
    stfs f0, 0x70(r30)
    stfs f3, 0x8c(r30)
    b lbl_80127798
lbl_8012777C:
    lfs f0, 0x20(r1)
    stfs f0, 0x68(r30)
    lfs f0, 0x24(r1)
    stfs f0, 0x6c(r30)
    lfs f0, 0x28(r1)
    stfs f0, 0x70(r30)
    stfs f1, 0x8c(r30)
lbl_80127798:
    lfs f1, 0x68(r30)
    addi r3, r1, 0x20
    lfs f0, 0x74(r30)
    fsubs f0, f1, f0
    stfs f0, 0x20(r1)
    lfs f1, 0x6c(r30)
    lfs f0, 0x78(r30)
    fsubs f0, f1, f0
    stfs f0, 0x24(r1)
    lfs f1, 0x70(r30)
    lfs f0, 0x7c(r30)
    fsubs f0, f1, f0
    stfs f0, 0x28(r1)
    bl PSVECMag
    stfs f1, 0x90(r30)
    addi r3, r1, 0x20
    lfs f1, 0x74(r30)
    lfs f0, 0x80(r30)
    fsubs f0, f1, f0
    stfs f0, 0x20(r1)
    lfs f1, 0x78(r30)
    lfs f0, 0x84(r30)
    fsubs f0, f1, f0
    stfs f0, 0x24(r1)
    lfs f1, 0x7c(r30)
    lfs f0, 0x88(r30)
    fsubs f0, f1, f0
    stfs f0, 0x28(r1)
    bl PSVECMag
    stfs f1, 0x94(r30)
    li r0, 0x4
    stw r0, 0x2c(r30)
lbl_80127818:
    lwz r29, 0x8(r29)
lbl_8012781C:
    lwz r30, 0x0(r29)
    cmplwi r30, 0x1
    bne lbl_8012742C
    b lbl_80127BEC
lbl_8012782C:
    lwz r29, 0x44(r31)
    b lbl_80127BD8
lbl_80127834:
    lwz r0, 0x2c(r30)
    cmpwi r0, 0x2
    bne lbl_80127BD4
    lwz r3, 0x34(r30)
    addi r4, r30, 0x3c
    addi r5, r30, 0x5c
    bl PSMTXMultVec
    lwz r3, 0x38(r30)
    addi r4, r30, 0x48
    addi r5, r30, 0x80
    bl PSMTXMultVec
    lwz r4, 0x24(r31)
    addi r3, r1, 0x20
    lwz r5, 0x54(r30)
    subi r0, r4, 0x1
    mulli r0, r0, 0xc
    lfs f1, 0x0(r5)
    add r4, r5, r0
    lfs f0, 0x0(r4)
    fsubs f0, f1, f0
    stfs f0, 0x20(r1)
    lfs f1, 0x4(r5)
    lfs f0, 0x4(r4)
    fsubs f0, f1, f0
    stfs f0, 0x24(r1)
    lfs f1, 0x8(r5)
    lfs f0, 0x8(r4)
    fsubs f0, f1, f0
    stfs f0, 0x28(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F4(r2)
    fcmpu cr0, f0, f1
    beq lbl_801278E8
    lfs f0, lbl_8027A9F8(r2)
    lfs f2, 0x20(r1)
    fdivs f3, f0, f1
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    b lbl_8012792C
lbl_801278E8:
    lfs f1, 0x20(r1)
    addi r3, r1, 0x20
    lfs f0, lbl_8027A9FC(r2)
    fadds f0, f1, f0
    stfs f0, 0x20(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F8(r2)
    lfs f2, 0x20(r1)
    fdivs f3, f0, f1
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
lbl_8012792C:
    addi r3, r1, 0x20
    bl PSVECMag
    lfs f3, 0x14(r1)
    li r3, 0x0
    lfs f2, 0x18(r1)
    lfs f0, 0x1c(r1)
    fmuls f3, f3, f1
    fmuls f2, f2, f1
    fmuls f1, f0, f1
    stfs f3, 0x14(r1)
    stfs f2, 0x18(r1)
    stfs f1, 0x1c(r1)
    lwz r4, 0x54(r30)
    lfs f0, 0x0(r4)
    fadds f0, f0, f3
    stfs f0, 0x20(r1)
    lfs f0, 0x4(r4)
    fadds f0, f0, f2
    stfs f0, 0x24(r1)
    lfs f0, 0x8(r4)
    fadds f0, f0, f1
    stfs f0, 0x28(r1)
    bl fn_80062090
    lfs f0, 0x24(r1)
    fcmpo cr0, f0, f1
    bge lbl_801279A0
    li r3, 0x0
    bl fn_80062090
    stfs f1, 0x24(r1)
lbl_801279A0:
    lfs f0, 0x20(r1)
    addi r3, r1, 0x14
    lfs f4, lbl_8027AA10(r2)
    stfs f0, 0x74(r30)
    lfs f0, 0x24(r1)
    stfs f0, 0x78(r30)
    lfs f0, 0x28(r1)
    stfs f0, 0x7c(r30)
    lfs f2, 0x74(r30)
    lfs f1, 0x5c(r30)
    fsubs f0, f1, f2
    fmadds f0, f4, f0, f2
    stfs f0, 0x20(r1)
    fsubs f1, f1, f0
    lfs f3, 0x78(r30)
    lfs f2, 0x60(r30)
    fsubs f0, f2, f3
    fmadds f0, f4, f0, f3
    stfs f0, 0x24(r1)
    fsubs f0, f2, f0
    lfs f5, 0x7c(r30)
    lfs f3, 0x64(r30)
    fsubs f2, f3, f5
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    fmadds f1, f4, f2, f5
    fsubs f0, f3, f1
    stfs f1, 0x28(r1)
    stfs f0, 0x1c(r1)
    bl PSVECMag
    lfd f0, lbl_8027AA20(r2)
    fcmpo cr0, f1, f0
    ble lbl_80127B38
    lfs f1, 0x74(r30)
    addi r3, r1, 0x20
    lfs f0, 0x5c(r30)
    fsubs f0, f1, f0
    stfs f0, 0x20(r1)
    lfs f1, 0x78(r30)
    lfs f0, 0x60(r30)
    fsubs f0, f1, f0
    stfs f0, 0x24(r1)
    lfs f1, 0x7c(r30)
    lfs f0, 0x64(r30)
    fsubs f0, f1, f0
    stfs f0, 0x28(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F4(r2)
    fcmpu cr0, f0, f1
    beq lbl_80127A98
    lfs f0, lbl_8027A9F8(r2)
    lfs f2, 0x20(r1)
    fdivs f3, f0, f1
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    b lbl_80127ADC
lbl_80127A98:
    lfs f1, 0x20(r1)
    addi r3, r1, 0x20
    lfs f0, lbl_8027A9FC(r2)
    fadds f0, f1, f0
    stfs f0, 0x20(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F8(r2)
    lfs f2, 0x20(r1)
    fdivs f3, f0, f1
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
lbl_80127ADC:
    lfs f2, 0x20(r1)
    lfs f3, lbl_8027AA28(r2)
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    lfs f0, 0x5c(r30)
    fadds f0, f0, f2
    stfs f0, 0x68(r30)
    lfs f1, 0x60(r30)
    lfs f0, 0x18(r1)
    fadds f0, f1, f0
    stfs f0, 0x6c(r30)
    lfs f1, 0x64(r30)
    lfs f0, 0x1c(r1)
    fadds f0, f1, f0
    stfs f0, 0x70(r30)
    stfs f3, 0x8c(r30)
    b lbl_80127B54
lbl_80127B38:
    lfs f0, 0x20(r1)
    stfs f0, 0x68(r30)
    lfs f0, 0x24(r1)
    stfs f0, 0x6c(r30)
    lfs f0, 0x28(r1)
    stfs f0, 0x70(r30)
    stfs f1, 0x8c(r30)
lbl_80127B54:
    lfs f1, 0x68(r30)
    addi r3, r1, 0x20
    lfs f0, 0x74(r30)
    fsubs f0, f1, f0
    stfs f0, 0x20(r1)
    lfs f1, 0x6c(r30)
    lfs f0, 0x78(r30)
    fsubs f0, f1, f0
    stfs f0, 0x24(r1)
    lfs f1, 0x70(r30)
    lfs f0, 0x7c(r30)
    fsubs f0, f1, f0
    stfs f0, 0x28(r1)
    bl PSVECMag
    stfs f1, 0x90(r30)
    addi r3, r1, 0x20
    lfs f1, 0x74(r30)
    lfs f0, 0x80(r30)
    fsubs f0, f1, f0
    stfs f0, 0x20(r1)
    lfs f1, 0x78(r30)
    lfs f0, 0x84(r30)
    fsubs f0, f1, f0
    stfs f0, 0x24(r1)
    lfs f1, 0x7c(r30)
    lfs f0, 0x88(r30)
    fsubs f0, f1, f0
    stfs f0, 0x28(r1)
    bl PSVECMag
    stfs f1, 0x94(r30)
    li r0, 0x4
    stw r0, 0x2c(r30)
lbl_80127BD4:
    lwz r29, 0x8(r29)
lbl_80127BD8:
    lwz r30, 0x0(r29)
    cmplwi r30, 0x1
    bne lbl_80127834
    li r0, 0x0
    stw r0, 0x10(r31)
lbl_80127BEC:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_80127C08() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    li r5, 0x0
    stw r0, 0x74(r1)
    stmw r23, 0x4c(r1)
    mr r24, r4
    mr r23, r3
    lwz r4, 0x0(r4)
    cmpwi r4, 0x0
    ble lbl_80127C6C
    cmpwi r4, 0x8
    subi r3, r4, 0x8
    ble lbl_80127C58
    addi r0, r3, 0x7
    srwi r0, r0, 3
    mtctr r0
    cmpwi r3, 0x0
    ble lbl_80127C58
lbl_80127C50:
    addi r5, r5, 0x8
    bdnz lbl_80127C50
lbl_80127C58:
    subf r0, r5, r4
    mtctr r0
    cmpw r5, r4
    bge lbl_80127C6C
lbl_80127C68:
    bdnz lbl_80127C68
lbl_80127C6C:
    lwz r28, 0xc(r23)
    li r3, 0x0
    bl fn_8001D71C
    lwz r5, 0x28(r3)
    lwz r4, 0x24(r3)
    addi r3, r1, 0x20
    lfs f0, 0xc(r5)
    lfs f1, 0xc(r4)
    fsubs f0, f1, f0
    stfs f0, 0x20(r1)
    lfs f1, 0x10(r4)
    lfs f0, 0x10(r5)
    fsubs f0, f1, f0
    stfs f0, 0x24(r1)
    lfs f1, 0x14(r4)
    lfs f0, 0x14(r5)
    fsubs f0, f1, f0
    stfs f0, 0x28(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F4(r2)
    fcmpu cr0, f0, f1
    beq lbl_80127CF4
    lfs f0, lbl_8027A9F8(r2)
    lfs f2, 0x20(r1)
    fdivs f3, f0, f1
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80127D38
lbl_80127CF4:
    lfs f1, 0x20(r1)
    addi r3, r1, 0x20
    lfs f0, lbl_8027A9FC(r2)
    fadds f0, f1, f0
    stfs f0, 0x20(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F8(r2)
    lfs f2, 0x20(r1)
    fdivs f3, f0, f1
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
lbl_80127D38:
    lwz r0, 0x878(r28)
    cmpwi r0, 0x0
    beq lbl_80127D7C
    lwz r3, 0x114(r28)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_80127DB0
    lfs f2, 0x8(r1)
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fneg f2, f2
    fneg f1, f1
    fneg f0, f0
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80127DB0
lbl_80127D7C:
    lwz r3, 0x114(r28)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80127DB0
    lfs f2, 0x8(r1)
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fneg f2, f2
    fneg f1, f1
    fneg f0, f0
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
lbl_80127DB0:
    lwz r29, 0x50(r23)
    mr r31, r24
    li r25, 0x0
    b lbl_80128718
lbl_80127DC0:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x7
    bge lbl_80127DEC
    cmpwi r0, 0x2
    bge lbl_80127DE0
    cmpwi r0, 0x0
    bge lbl_80127E04
    b lbl_80128700
lbl_80127DE0:
    cmpwi r0, 0x4
    bge lbl_80128700
    b lbl_80127E24
lbl_80127DEC:
    cmpwi r0, 0xa
    beq lbl_80127E44
    bge lbl_80128700
    cmpwi r0, 0x9
    bge lbl_80128700
    b lbl_80127E44
lbl_80127E04:
    lwz r0, 0x40(r28)
    cmplwi r0, 0x0
    stw r0, 0x10(r23)
    beq lbl_80128700
    lwz r3, 0x10(r23)
    lwz r27, 0x110(r3)
    lwz r26, 0x114(r3)
    b lbl_80127E50
lbl_80127E24:
    lwz r0, 0x954(r28)
    cmplwi r0, 0x0
    stw r0, 0x10(r23)
    beq lbl_80128700
    lwz r3, 0x10(r23)
    lwz r27, 0x110(r3)
    lwz r26, 0x114(r3)
    b lbl_80127E50
lbl_80127E44:
    lwz r3, 0xc(r23)
    lwz r27, 0x110(r3)
    lwz r26, 0x114(r3)
lbl_80127E50:
    lwz r0, 0x4(r31)
    cmplwi r0, 0xa
    bgt lbl_80128700
    lis r3, jumptable_80213A00@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80213A00@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r4, 0x0
    lfd f2, lbl_8027AA30(r2)
    stw r4, 0x2c(r30)
    li r0, -0x1
    lfd f0, lbl_8027AA38(r2)
    li r6, -0x1
    lwz r3, 0x4(r31)
    stw r3, 0x28(r30)
    lwz r3, 0x8(r31)
    stw r3, 0x24(r30)
    stw r4, 0xd4(r30)
    lwz r3, 0xc(r31)
    stw r3, 0xd8(r30)
    lfs f1, 0x10(r31)
    fmul f1, f2, f1
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xd0(r30)
    lbz r3, 0x14(r31)
    stb r3, 0x121(r30)
    lbz r3, 0x15(r31)
    stb r3, 0x122(r30)
    lbz r3, 0x16(r31)
    stb r3, 0x123(r30)
    lbz r3, 0x17(r31)
    stb r3, 0x124(r30)
    stw r0, 0x128(r30)
    lwz r3, 0x114(r28)
    lwz r4, 0x110(r28)
    lwz r5, 0x18(r31)
    bl fn_80114B0C
    stw r3, 0x34(r30)
    mr r3, r26
    mr r4, r27
    li r6, -0x1
    lwz r5, 0x1c(r31)
    bl fn_80114B0C
    stw r3, 0x38(r30)
    li r0, 0x0
    lfd f2, lbl_8027AA30(r2)
    addi r4, r30, 0x3c
    lfs f1, 0x20(r31)
    addi r5, r1, 0x38
    lfs f0, lbl_8027A9F8(r2)
    fmul f1, f2, f1
    frsp f1, f1
    stfs f1, 0xa4(r30)
    lfs f1, 0x24(r31)
    fmul f1, f2, f1
    frsp f1, f1
    stfs f1, 0xa8(r30)
    stfs f0, 0x12c(r30)
    lwz r3, 0x28(r23)
    stw r3, 0xcc(r30)
    stw r0, 0xc8(r30)
    stw r0, 0xc4(r30)
    lwz r3, 0x34(r30)
    bl PSMTXMultVec
    lwz r3, 0x38(r30)
    addi r4, r30, 0x48
    addi r5, r1, 0x2c
    bl PSMTXMultVec
    li r5, 0x0
    mr r4, r5
    b lbl_80127FA0
lbl_80127F78:
    lwz r0, 0x54(r30)
    addi r5, r5, 0x1
    lfs f0, 0x38(r1)
    add r3, r0, r4
    addi r4, r4, 0xc
    stfs f0, 0x0(r3)
    lfs f0, 0x3c(r1)
    stfs f0, 0x4(r3)
    lfs f0, 0x40(r1)
    stfs f0, 0x8(r3)
lbl_80127FA0:
    lwz r0, 0x24(r23)
    cmpw r5, r0
    blt lbl_80127F78
    lfs f1, 0x2c(r1)
    addi r3, r1, 0x20
    lfs f0, 0x38(r1)
    lfs f3, 0x30(r1)
    lfs f2, 0x3c(r1)
    fsubs f4, f1, f0
    lfs f1, 0x34(r1)
    lfs f0, 0x40(r1)
    fsubs f2, f3, f2
    stfs f4, 0x20(r1)
    fsubs f0, f1, f0
    stfs f2, 0x24(r1)
    stfs f0, 0x28(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F4(r2)
    fcmpu cr0, f0, f1
    beq lbl_80128020
    lfs f0, lbl_8027A9F8(r2)
    lfs f2, 0x20(r1)
    fdivs f3, f0, f1
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    b lbl_80128064
lbl_80128020:
    lfs f1, 0x20(r1)
    addi r3, r1, 0x20
    lfs f0, lbl_8027A9FC(r2)
    fadds f0, f1, f0
    stfs f0, 0x20(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F8(r2)
    lfs f2, 0x20(r1)
    fdivs f3, f0, f1
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
lbl_80128064:
    lfs f6, 0x28(r1)
    addi r3, r1, 0x14
    lfs f5, 0xc(r1)
    lfs f3, 0x8(r1)
    lfs f7, 0x24(r1)
    fmuls f0, f6, f5
    lfs f2, 0x10(r1)
    lfs f4, 0x20(r1)
    fmuls f1, f7, f3
    fmsubs f0, f7, f2, f0
    fmuls f2, f4, f2
    fmsubs f1, f4, f5, f1
    stfs f0, 0x14(r1)
    fmsubs f0, f6, f3, f2
    stfs f1, 0x1c(r1)
    stfs f0, 0x18(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F4(r2)
    fcmpu cr0, f0, f1
    beq lbl_801280E4
    lfs f0, lbl_8027A9F8(r2)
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
    b lbl_80128128
lbl_801280E4:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027A9FC(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F8(r2)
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
lbl_80128128:
    lfs f5, 0x2c(r1)
    addi r4, r30, 0xc
    lfs f0, 0x38(r1)
    addi r0, r23, 0x3c
    lfs f4, lbl_8027AA10(r2)
    fsubs f3, f0, f5
    lfs f2, 0x8(r1)
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmadds f3, f4, f3, f5
    stfs f3, 0xac(r30)
    lfs f5, 0x30(r1)
    lfs f3, 0x3c(r1)
    fsubs f3, f3, f5
    fmadds f3, f4, f3, f5
    stfs f3, 0xb0(r30)
    lfs f5, 0x34(r1)
    lfs f3, 0x40(r1)
    fsubs f3, f3, f5
    fmadds f3, f4, f3, f5
    stfs f3, 0xb4(r30)
    lfs f3, 0xa4(r30)
    lfs f5, 0x14(r1)
    fneg f6, f3
    lfs f4, 0x18(r1)
    lfs f3, 0x1c(r1)
    fmuls f5, f5, f6
    fmuls f4, f4, f6
    fmuls f3, f3, f6
    stfs f5, 0x20(r1)
    stfs f4, 0x24(r1)
    stfs f3, 0x28(r1)
    lfs f3, 0xac(r30)
    fadds f3, f3, f5
    stfs f3, 0xac(r30)
    lfs f4, 0xb0(r30)
    lfs f3, 0x24(r1)
    fadds f3, f4, f3
    stfs f3, 0xb0(r30)
    lfs f4, 0xb4(r30)
    lfs f3, 0x28(r1)
    fadds f3, f4, f3
    stfs f3, 0xb4(r30)
    lfs f3, 0xa8(r30)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    lfs f0, 0xac(r30)
    fadds f0, f0, f2
    stfs f0, 0xac(r30)
    lfs f1, 0xb0(r30)
    lfs f0, 0x24(r1)
    fadds f0, f1, f0
    stfs f0, 0xb0(r30)
    lfs f1, 0xb4(r30)
    lfs f0, 0x28(r1)
    fadds f0, f1, f0
    stfs f0, 0xb4(r30)
    lwz r5, 0x1c(r30)
    lwz r3, 0x20(r30)
    stw r3, 0x8(r5)
    stw r5, 0x4(r3)
    lwz r3, 0x44(r23)
    stw r4, 0x4(r3)
    stw r30, 0xc(r30)
    stw r0, 0x10(r30)
    lwz r0, 0x44(r23)
    stw r0, 0x14(r30)
    stw r4, 0x44(r23)
    b lbl_80128700
    li r4, 0x0
    lfd f2, lbl_8027AA30(r2)
    stw r4, 0x2c(r30)
    li r0, -0x1
    lfd f0, lbl_8027AA38(r2)
    li r6, -0x1
    lwz r3, 0x4(r31)
    stw r3, 0x28(r30)
    lwz r3, 0x8(r31)
    stw r3, 0x24(r30)
    stw r4, 0xd4(r30)
    lwz r3, 0xc(r31)
    stw r3, 0xd8(r30)
    lfs f1, 0x10(r31)
    fmul f1, f2, f1
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xd0(r30)
    lbz r3, 0x14(r31)
    stb r3, 0x121(r30)
    lbz r3, 0x15(r31)
    stb r3, 0x122(r30)
    lbz r3, 0x16(r31)
    stb r3, 0x123(r30)
    lbz r3, 0x17(r31)
    stb r3, 0x124(r30)
    stw r0, 0x128(r30)
    lwz r3, 0x114(r28)
    lwz r4, 0x110(r28)
    lwz r5, 0x18(r31)
    bl fn_80114B0C
    stw r3, 0x34(r30)
    mr r3, r26
    mr r4, r27
    li r6, -0x1
    lwz r5, 0x1c(r31)
    bl fn_80114B0C
    stw r3, 0x38(r30)
    li r0, 0x0
    lfd f2, lbl_8027AA30(r2)
    addi r4, r30, 0x3c
    lfs f1, 0x20(r31)
    addi r5, r1, 0x38
    lfs f0, lbl_8027A9F8(r2)
    fmul f1, f2, f1
    frsp f1, f1
    stfs f1, 0xa4(r30)
    lfs f1, 0x24(r31)
    fmul f1, f2, f1
    frsp f1, f1
    stfs f1, 0xa8(r30)
    stfs f0, 0x12c(r30)
    lwz r3, 0x28(r23)
    stw r3, 0xcc(r30)
    stw r0, 0xc8(r30)
    stw r0, 0xc4(r30)
    lwz r3, 0x34(r30)
    bl PSMTXMultVec
    lwz r3, 0x38(r30)
    addi r4, r30, 0x48
    addi r5, r1, 0x2c
    bl PSMTXMultVec
    li r5, 0x0
    mr r4, r5
    b lbl_80128378
lbl_80128350:
    lwz r0, 0x54(r30)
    addi r5, r5, 0x1
    lfs f0, 0x38(r1)
    add r3, r0, r4
    addi r4, r4, 0xc
    stfs f0, 0x0(r3)
    lfs f0, 0x3c(r1)
    stfs f0, 0x4(r3)
    lfs f0, 0x40(r1)
    stfs f0, 0x8(r3)
lbl_80128378:
    lwz r0, 0x24(r23)
    cmpw r5, r0
    blt lbl_80128350
    lfs f1, 0x2c(r1)
    addi r3, r1, 0x20
    lfs f0, 0x38(r1)
    lfs f3, 0x30(r1)
    lfs f2, 0x3c(r1)
    fsubs f4, f1, f0
    lfs f1, 0x34(r1)
    lfs f0, 0x40(r1)
    fsubs f2, f3, f2
    stfs f4, 0x20(r1)
    fsubs f0, f1, f0
    stfs f2, 0x24(r1)
    stfs f0, 0x28(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F4(r2)
    fcmpu cr0, f0, f1
    beq lbl_801283F8
    lfs f0, lbl_8027A9F8(r2)
    lfs f2, 0x20(r1)
    fdivs f3, f0, f1
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    b lbl_8012843C
lbl_801283F8:
    lfs f1, 0x20(r1)
    addi r3, r1, 0x20
    lfs f0, lbl_8027A9FC(r2)
    fadds f0, f1, f0
    stfs f0, 0x20(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F8(r2)
    lfs f2, 0x20(r1)
    fdivs f3, f0, f1
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
lbl_8012843C:
    lfs f6, 0x28(r1)
    addi r3, r1, 0x14
    lfs f5, 0xc(r1)
    lfs f3, 0x8(r1)
    lfs f7, 0x24(r1)
    fmuls f0, f6, f5
    lfs f2, 0x10(r1)
    lfs f4, 0x20(r1)
    fmuls f1, f7, f3
    fmsubs f0, f7, f2, f0
    fmuls f2, f4, f2
    fmsubs f1, f4, f5, f1
    stfs f0, 0x14(r1)
    fmsubs f0, f6, f3, f2
    stfs f1, 0x1c(r1)
    stfs f0, 0x18(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F4(r2)
    fcmpu cr0, f0, f1
    beq lbl_801284BC
    lfs f0, lbl_8027A9F8(r2)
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
    b lbl_80128500
lbl_801284BC:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_8027A9FC(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_8027A9F8(r2)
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
lbl_80128500:
    lfs f4, 0x2c(r1)
    lfs f0, 0x38(r1)
    lfs f5, lbl_8027AA40(r2)
    fsubs f3, f0, f4
    lfs f2, 0x8(r1)
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmadds f3, f5, f3, f4
    lfs f4, lbl_8027AA44(r2)
    stfs f3, 0xac(r30)
    lfs f6, 0x30(r1)
    lfs f3, 0x3c(r1)
    fsubs f3, f3, f6
    fmadds f3, f5, f3, f6
    stfs f3, 0xb0(r30)
    lfs f6, 0x34(r1)
    lfs f3, 0x40(r1)
    fsubs f3, f3, f6
    fmadds f3, f5, f3, f6
    stfs f3, 0xb4(r30)
    lfs f3, 0xa4(r30)
    lfs f6, 0x14(r1)
    fneg f7, f3
    lfs f5, 0x18(r1)
    lfs f3, 0x1c(r1)
    fmuls f6, f6, f7
    fmuls f5, f5, f7
    fmuls f3, f3, f7
    stfs f6, 0x20(r1)
    stfs f5, 0x24(r1)
    stfs f3, 0x28(r1)
    lfs f3, 0xac(r30)
    fadds f3, f3, f6
    stfs f3, 0xac(r30)
    lfs f5, 0xb0(r30)
    lfs f3, 0x24(r1)
    fadds f3, f5, f3
    stfs f3, 0xb0(r30)
    lfs f5, 0xb4(r30)
    lfs f3, 0x28(r1)
    fadds f3, f5, f3
    stfs f3, 0xb4(r30)
    lfs f3, 0xa8(r30)
    fmuls f6, f2, f3
    fmuls f5, f1, f3
    fmuls f3, f0, f3
    stfs f6, 0x20(r1)
    stfs f5, 0x24(r1)
    stfs f3, 0x28(r1)
    lfs f3, 0xac(r30)
    fadds f3, f3, f6
    stfs f3, 0xac(r30)
    lfs f5, 0xb0(r30)
    lfs f3, 0x24(r1)
    fadds f3, f5, f3
    stfs f3, 0xb0(r30)
    lfs f5, 0xb4(r30)
    lfs f3, 0x28(r1)
    fadds f3, f5, f3
    stfs f3, 0xb4(r30)
    lfs f5, 0x2c(r1)
    lfs f3, 0x38(r1)
    fsubs f3, f3, f5
    fmadds f3, f4, f3, f5
    stfs f3, 0xb8(r30)
    lfs f5, 0x30(r1)
    lfs f3, 0x3c(r1)
    fsubs f3, f3, f5
    fmadds f3, f4, f3, f5
    stfs f3, 0xbc(r30)
    lfs f5, 0x34(r1)
    lfs f3, 0x40(r1)
    fsubs f3, f3, f5
    fmadds f3, f4, f3, f5
    stfs f3, 0xc0(r30)
    lfs f6, 0xa4(r30)
    lfs f5, 0x14(r1)
    lfs f4, 0x18(r1)
    lfs f3, 0x1c(r1)
    fmuls f5, f5, f6
    fmuls f4, f4, f6
    fmuls f3, f3, f6
    stfs f5, 0x20(r1)
    stfs f4, 0x24(r1)
    stfs f3, 0x28(r1)
    lfs f3, 0xb8(r30)
    fadds f3, f3, f5
    stfs f3, 0xb8(r30)
    lfs f4, 0xbc(r30)
    lfs f3, 0x24(r1)
    fadds f3, f4, f3
    stfs f3, 0xbc(r30)
    lfs f4, 0xc0(r30)
    addi r4, r30, 0xc
    lfs f3, 0x28(r1)
    addi r0, r23, 0x3c
    fadds f3, f4, f3
    stfs f3, 0xc0(r30)
    lfs f3, 0xa8(r30)
    fneg f3, f3
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    lfs f0, 0xb8(r30)
    fadds f0, f0, f2
    stfs f0, 0xb8(r30)
    lfs f1, 0xbc(r30)
    lfs f0, 0x24(r1)
    fadds f0, f1, f0
    stfs f0, 0xbc(r30)
    lfs f1, 0xc0(r30)
    lfs f0, 0x28(r1)
    fadds f0, f1, f0
    stfs f0, 0xc0(r30)
    lwz r5, 0x1c(r30)
    lwz r3, 0x20(r30)
    stw r3, 0x8(r5)
    stw r5, 0x4(r3)
    lwz r3, 0x44(r23)
    stw r4, 0x4(r3)
    stw r30, 0xc(r30)
    stw r0, 0x10(r30)
    lwz r0, 0x44(r23)
    stw r0, 0x14(r30)
    stw r4, 0x44(r23)
lbl_80128700:
    lwz r0, 0x0(r24)
    addi r25, r25, 0x1
    addi r31, r31, 0x24
    cmpw r25, r0
    bge lbl_80128724
    lwz r29, 0x8(r29)
lbl_80128718:
    lwz r30, 0x0(r29)
    cmplwi r30, 0x1
    bne lbl_80127DC0
lbl_80128724:
    lmw r23, 0x4c(r1)
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void fn_80128738() {
    nofralloc
    lwz r10, 0x44(r3)
    addi r4, r3, 0x48
    li r7, 0x0
    b lbl_80128784
lbl_80128748:
    stw r7, 0xc8(r9)
    addi r6, r9, 0x18
    stw r7, 0xc4(r9)
    lwz r8, 0x10(r9)
    lwz r5, 0x14(r9)
    stw r5, 0x8(r8)
    stw r8, 0x4(r5)
    lwz r5, 0x50(r3)
    stw r6, 0x4(r5)
    stw r9, 0x18(r9)
    stw r4, 0x1c(r9)
    lwz r0, 0x50(r3)
    stw r0, 0x20(r9)
    stw r6, 0x50(r3)
    lwz r10, 0x8(r10)
lbl_80128784:
    lwz r9, 0x0(r10)
    cmplwi r9, 0x1
    bne lbl_80128748
    blr
}

asm void fn_80128794() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r3
    lwz r31, 0x44(r3)
    b lbl_801288F8
lbl_801287B4:
    lwz r4, 0x24(r3)
    clrlwi. r0, r4, 30
    beq lbl_801288F4
    rlwinm. r0, r4, 0, 30, 30
    beq lbl_80128864
    lwz r5, 0x130(r3)
    lis r4, 0x4330
    lwz r0, 0x134(r3)
    xoris r5, r5, 0x8000
    stw r4, 0x8(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_8027AA18(r2)
    stw r5, 0xc(r1)
    lfd f0, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f1, f0, f2
    stw r4, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    stfs f0, 0x12c(r3)
    lwz r4, 0x130(r3)
    subic. r0, r4, 0x1
    stw r0, 0x130(r3)
    bgt lbl_80128864
    lwz r5, 0x24(r3)
    addi r6, r3, 0x18
    addi r4, r30, 0x48
    li r0, 0x0
    rlwinm r5, r5, 0, 31, 29
    stw r5, 0x24(r3)
    lwz r7, 0x10(r3)
    lwz r5, 0x14(r3)
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x50(r30)
    stw r6, 0x4(r5)
    stw r3, 0x18(r3)
    stw r4, 0x1c(r3)
    lwz r4, 0x50(r30)
    stw r4, 0x20(r3)
    stw r6, 0x50(r30)
    stw r0, 0xc8(r3)
    stw r0, 0xc4(r3)
lbl_80128864:
    lwz r0, 0x24(r3)
    clrlwi. r0, r0, 31
    beq lbl_801288F4
    lwz r5, 0xc(r30)
    lwz r0, 0x154(r5)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_8012888C
    lwz r0, 0x12c(r5)
    rlwinm. r0, r0, 0, 2, 2
    bne lbl_801288A0
lbl_8012888C:
    lis r4, 0x11
    lwz r5, 0x128(r5)
    addi r0, r4, -0x8000
    and. r0, r5, r0
    beq lbl_801288F4
lbl_801288A0:
    lwz r0, 0x4(r30)
    cmpwi r0, 0x1
    beq lbl_801288B0
    b lbl_801288F4
lbl_801288B0:
    lwz r0, 0x2c(r3)
    cmpwi r0, 0x3
    bge lbl_801288CC
    cmpwi r0, 0x0
    beq lbl_801288D4
    bge lbl_801288E8
    b lbl_801288F4
lbl_801288CC:
    cmpwi r0, 0x9
    bge lbl_801288F4
lbl_801288D4:
    mr r3, r30
    bl fn_80128738
    li r0, 0xf8
    stw r0, 0x4(r30)
    b lbl_801288F4
lbl_801288E8:
    mr r3, r30
    li r4, 0x0
    bl fn_801273F0
lbl_801288F4:
    lwz r31, 0x8(r31)
lbl_801288F8:
    lwz r3, 0x0(r31)
    cmplwi r3, 0x1
    bne lbl_801287B4
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8012891C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    stw r30, 0x8(r1)
    li r30, 0x0
    beq lbl_80128A68
    clrlwi. r0, r4, 31
    beq lbl_80128958
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_80128B50
lbl_80128958:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_80128A60
    lis r4, lbl_8022342C@ha
    addi r5, r4, lbl_8022342C@l
    lwz r6, 0x58(r5)
    cmpwi r6, 0x3e9
    bne lbl_801289A4
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_80128994
    bl fn_80128738
    li r0, 0xf8
    li r3, 0x0
    stw r0, 0x4(r31)
    b lbl_80128B50
lbl_80128994:
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_80128B50
lbl_801289A4:
    lwz r4, 0x54(r5)
    lwz r0, 0x1c(r31)
    cmpw r4, r0
    bne lbl_80128A60
    lwz r0, 0x18(r31)
    cmpw r6, r0
    bne lbl_80128A60
    lwz r0, 0x64(r5)
    cmplwi r0, 0x6
    bgt lbl_80128A58
    lis r4, jumptable_80213A2C@ha
    slwi r0, r0, 2
    addi r4, r4, jumptable_80213A2C@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    lwz r4, 0x864(r5)
    bl fn_80127C08
    li r0, 0x1
    stw r0, 0x4(r31)
    bl TskReciveMsg
    b lbl_80128A58
    li r4, 0x0
    bl fn_801273F0
    bl TskReciveMsg
    b lbl_80128A58
    li r4, 0x1
    bl fn_801273F0
    bl TskReciveMsg
    b lbl_80128A58
    lwz r4, 0x864(r5)
    bl fn_801273BC
    bl TskReciveMsg
    b lbl_80128A58
    lwz r4, 0x864(r5)
    bl fn_80127224
    bl TskReciveMsg
    b lbl_80128A58
    lwz r4, 0x864(r5)
    bl fn_801271F8
    bl TskReciveMsg
    b lbl_80128A58
    lwz r4, 0x864(r5)
    bl fn_801271CC
    bl TskReciveMsg
lbl_80128A58:
    li r3, 0x0
    b lbl_80128B50
lbl_80128A60:
    li r3, 0x0
    b lbl_80128B50
lbl_80128A68:
    lwz r0, 0x4(r31)
    cmpwi r0, 0xf2
    bge lbl_80128A7C
    cmpwi r0, 0xf0
    bge lbl_80128AC8
lbl_80128A7C:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    beq lbl_80128A94
    li r3, 0x0
    b lbl_80128B50
lbl_80128A94:
    lwz r3, 0xc(r31)
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    ble lbl_80128AAC
    li r3, 0x0
    b lbl_80128B50
lbl_80128AAC:
    lwz r0, 0x86c(r3)
    cmpwi r0, 0x0
    ble lbl_80128AC0
    li r3, 0x0
    b lbl_80128B50
lbl_80128AC0:
    mr r3, r31
    bl fn_80128794
lbl_80128AC8:
    lwz r0, 0x4(r31)
    cmpwi r0, 0xf0
    beq lbl_80128B30
    bge lbl_80128AF0
    cmpwi r0, 0x1
    beq lbl_80128B14
    bge lbl_80128B4C
    cmpwi r0, 0x0
    bge lbl_80128B08
    b lbl_80128B4C
lbl_80128AF0:
    cmpwi r0, 0xf8
    beq lbl_80128B4C
    bge lbl_80128B4C
    cmpwi r0, 0xf2
    bge lbl_80128B4C
    b lbl_80128B38
lbl_80128B08:
    li r0, 0xf8
    stw r0, 0x4(r31)
    b lbl_80128B4C
lbl_80128B14:
    mr r3, r31
    bl fn_80125C70
    cmpwi r3, 0x0
    bne lbl_80128B4C
    li r0, 0xf8
    stw r0, 0x4(r31)
    b lbl_80128B4C
lbl_80128B30:
    li r0, 0xf1
    stw r0, 0x4(r31)
lbl_80128B38:
    lwz r3, 0x8(r31)
    bl fn_801D7E68
    li r0, -0x1
    li r30, 0x1
    stw r0, 0x4(r31)
lbl_80128B4C:
    mr r3, r30
lbl_80128B50:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80128B68() {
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
    bne lbl_80128B9C
    li r3, 0x0
    b lbl_80128E20
lbl_80128B9C:
    cmplwi r28, 0x0
    bne lbl_80128BAC
    li r3, 0x0
    b lbl_80128E20
lbl_80128BAC:
    lwz r0, 0x1c(r28)
    cmpwi r0, 0x13
    beq lbl_80128BF0
    bge lbl_80128BC8
    cmpwi r0, 0x4
    beq lbl_80128BD4
    b lbl_80128C28
lbl_80128BC8:
    cmpwi r0, 0x19
    beq lbl_80128C0C
    b lbl_80128C28
lbl_80128BD4:
    lis r3, lbl_802139A0@ha
    li r4, 0x808
    addi r3, r3, lbl_802139A0@l
    lwz r3, 0x4(r3)
    bl fn_800710B0
    mr r30, r3
    b lbl_80128C40
lbl_80128BF0:
    lis r3, lbl_802139A0@ha
    li r4, 0x808
    addi r3, r3, lbl_802139A0@l
    lwz r3, 0x8(r3)
    bl fn_800710B0
    mr r30, r3
    b lbl_80128C40
lbl_80128C0C:
    lis r3, lbl_802139A0@ha
    li r4, 0x808
    addi r3, r3, lbl_802139A0@l
    lwz r3, 0xc(r3)
    bl fn_800710B0
    mr r30, r3
    b lbl_80128C40
lbl_80128C28:
    lis r3, lbl_802139A0@ha
    li r4, 0x808
    addi r3, r3, lbl_802139A0@l
    lwz r3, 0x0(r3)
    bl fn_800710B0
    mr r30, r3
lbl_80128C40:
    cmplwi r30, 0x0
    bne lbl_80128C50
    li r3, 0x0
    b lbl_80128E20
lbl_80128C50:
    lis r3, fn_8012891C@ha
    lwz r5, lbl_80277404(r13)
    addi r4, r3, fn_8012891C@l
    li r3, 0x10
    bl fn_80014F24
    mr. r31, r3
    bne lbl_80128C74
    li r3, 0x0
    b lbl_80128E20
lbl_80128C74:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_80125B48@ha
    li r5, 0x19
    addi r4, r4, fn_80125B48@l
    mr r27, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, fn_80124EC4@ha
    mr r3, r27
    addi r5, r4, fn_80124EC4@l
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
    li r3, 0x47e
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
    cmpwi r0, 0x3
    bge lbl_80128D58
    li r0, 0x3
    stw r0, 0x28(r31)
lbl_80128D58:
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
    b lbl_80128E10
lbl_80128DAC:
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
lbl_80128E10:
    lwz r0, 0x20(r31)
    cmpw r8, r0
    blt lbl_80128DAC
    mr r3, r31
lbl_80128E20:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80128E34() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, lbl_80277400(r13)
    cmpwi r0, 0x1
    bne lbl_80128E68
    lis r3, lbl_80222BA8@ha
    lwz r4, lbl_80277404(r13)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stw r0, lbl_80277404(r13)
    stw r0, lbl_80277400(r13)
lbl_80128E68:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80128E78() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, lbl_80277400(r13)
    cmpwi r0, 0x0
    bne lbl_80128EA8
    li r3, 0x4
    li r4, 0x54
    bl fn_80014FBC
    li r0, 0x1
    stw r3, lbl_80277404(r13)
    stw r0, lbl_80277400(r13)
lbl_80128EA8:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80128EB8() {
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

asm void fn_80128F3C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r7, r3, lbl_8022342C@l
    li r0, 0x1
    li r3, 0x10
    stw r31, 0xc(r1)
    mr r31, r5
    li r5, 0x1
    stw r4, 0x860(r7)
    li r4, 0x800
    lwz r6, 0x0(r31)
    stw r6, 0x60(r7)
    lwz r6, 0x4(r31)
    stw r6, 0x64(r7)
    lwz r6, 0x8(r31)
    stw r6, 0x68(r7)
    lwz r6, 0xc(r31)
    stw r6, 0x6c(r7)
    lwz r6, 0x10(r31)
    stw r6, 0x70(r7)
    lfs f2, 0x1c(r31)
    lfs f1, 0x18(r31)
    lfs f0, 0x14(r31)
    stfs f0, 0xae0(r7)
    stfs f1, 0xae4(r7)
    stfs f2, 0xae8(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x20
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80128FCC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r7, 0x954(r4)
    cmplwi r7, 0x0
    bne lbl_80128FF0
    lwz r7, 0x40(r4)
lbl_80128FF0:
    lis r3, lbl_8022342C@ha
    li r0, 0x0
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

asm void fn_80129030() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_80128E34
    lwz r3, lbl_802773EC(r13)
    bl fn_801033B4
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80129058() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_80128E78
    lwz r3, lbl_802773EC(r13)
    bl fn_80103484
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80129080() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r6, r3, lbl_8022342C@l
    li r0, 0x4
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

asm void fn_801290D0() {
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
    addi r4, r4, lbl_8022342C@l
    stw r3, 0x864(r4)
    lwz r3, 0x114(r30)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80129140
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r7, r0
    b lbl_80129150
lbl_80129140:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r30)
    slwi r0, r0, 4
    subf r7, r3, r0
lbl_80129150:
    lwz r0, 0x8(r31)
    lis r5, 0x4330
    xoris r3, r7, 0x8000
    lis r4, lbl_8022342C@ha
    slwi r6, r0, 4
    stw r3, 0x14(r1)
    subi r6, r6, 0x4000
    addi r8, r4, lbl_8022342C@l
    xoris r6, r6, 0x8000
    stw r5, 0x10(r1)
    addi r0, r7, 0x2
    lfd f3, lbl_8027AA50(r2)
    stw r5, 0x8(r1)
    srawi r7, r0, 2
    lfd f1, 0x10(r1)
    addi r0, r7, 0x1000
    stw r6, 0xc(r1)
    rlwinm r6, r7, 2, 16, 29
    rlwinm r7, r0, 2, 16, 29
    lfs f4, lbl_8027AA48(r2)
    lfd f0, 0x8(r1)
    li r0, 0x3
    lwz r9, lbl_8027703C(r13)
    li r3, 0x10
    fsubs f2, f0, f3
    lfs f0, lbl_8027AA4C(r2)
    li r4, 0x800
    li r5, 0x1
    stfs f0, 0xaf8(r8)
    fsubs f0, f1, f3
    fmuls f2, f4, f2
    fmuls f0, f4, f0
    stfs f2, 0xaf0(r8)
    stfs f0, 0xaf4(r8)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r8)
    lfsx f0, r9, r6
    lfs f3, 0x18(r31)
    lfsx f4, r9, r7
    fneg f1, f0
    fmuls f2, f3, f0
    lfs f5, 0x10(r31)
    fmuls f0, f3, f4
    fmadds f2, f5, f4, f2
    fmadds f0, f5, f1, f0
    stfs f2, 0xae0(r8)
    lfs f1, 0x14(r31)
    stfs f1, 0xae4(r8)
    stfs f0, 0xae8(r8)
    stw r0, 0x58(r8)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x1c
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80129238() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r6, r3, lbl_8022342C@l
    li r0, 0x2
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

asm void fn_80129288() {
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

asm void fn_801292D8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r6, r3, lbl_8022342C@l
    li r0, 0x0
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

asm void fn_80129328() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, lbl_802773EC(r13)
    bl fn_801033B4
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8012934C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, lbl_802773EC(r13)
    bl fn_80103484
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80129370() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r3, 0x114(r4)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_801293A8
    lis r3, lbl_8022342C@ha
    li r0, 0x1
    addi r3, r3, lbl_8022342C@l
    stw r0, 0x64(r3)
    b lbl_801293B8
lbl_801293A8:
    lis r3, lbl_8022342C@ha
    li r0, 0x0
    addi r3, r3, lbl_8022342C@l
    stw r0, 0x64(r3)
lbl_801293B8:
    lis r3, lbl_8022342C@ha
    addi r5, r3, lbl_8022342C@l
    stw r4, 0x860(r5)
    lwz r0, 0x0(r31)
    cmplwi r0, 0x0
    bne lbl_801293EC
    li r0, 0x0
    li r3, 0x10
    stw r0, 0x58(r5)
    li r4, 0x800
    li r5, 0x1
    bl TskSendMsgTOT
    b lbl_80129404
lbl_801293EC:
    li r0, 0x1
    li r3, 0x10
    stw r0, 0x58(r5)
    li r4, 0x800
    li r5, 0x1
    bl TskSendMsgTOT
lbl_80129404:
    lwz r0, 0x14(r1)
    addi r3, r31, 0x4
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8012941C() {
    nofralloc
    blr
}

asm void fn_80129420() {
    nofralloc
    blr
}

asm void fn_80129424() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r8, lbl_8022342C@ha
    stw r0, 0x24(r1)
    addi r8, r8, lbl_8022342C@l
    stw r3, 0x860(r8)
    stw r4, 0x864(r8)
    lfs f0, 0x0(r5)
    stfs f0, 0xae0(r8)
    lfs f0, 0x4(r5)
    stfs f0, 0xae4(r8)
    lfs f0, 0x8(r5)
    stfs f0, 0xae8(r8)
    lwz r4, 0x114(r3)
    lwz r0, 0x0(r4)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8012947C
    lwz r4, 0x1b0(r3)
    slwi r0, r6, 4
    add r0, r4, r0
    neg r5, r0
    b lbl_80129488
lbl_8012947C:
    lwz r4, 0x1b0(r3)
    slwi r0, r6, 4
    subf r5, r4, r0
lbl_80129488:
    slwi r4, r7, 4
    lis r8, 0x4330
    subi r0, r4, 0x4000
    xoris r6, r5, 0x8000
    xoris r0, r0, 0x8000
    lis r4, lbl_8022342C@ha
    stw r0, 0xc(r1)
    addi r7, r4, lbl_8022342C@l
    lfs f1, lbl_8027AA5C(r2)
    li r0, 0x4
    stw r8, 0x8(r1)
    li r4, 0x800
    lfd f4, lbl_8027AA68(r2)
    li r5, 0x1
    lfd f0, 0x8(r1)
    stw r6, 0x14(r1)
    fsubs f3, f0, f4
    lfs f5, lbl_8027AA58(r2)
    stw r8, 0x10(r1)
    lfs f0, lbl_8027AA60(r2)
    lfd f2, 0x10(r1)
    fmuls f3, f5, f3
    stfs f1, 0xaf8(r7)
    fsubs f1, f2, f4
    stfs f3, 0xaf0(r7)
    fmuls f1, f5, f1
    stfs f0, 0x460(r7)
    stfs f1, 0xaf4(r7)
    lwz r6, 0x4(r3)
    li r3, 0x10
    addi r6, r6, 0x1
    stw r0, 0x58(r7)
    stw r6, 0x54(r7)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80129520() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r5
    stw r29, 0x14(r1)
    mr r29, r4
    lwz r31, 0x954(r4)
    cmplwi r31, 0x0
    bne lbl_80129550
    lwz r31, 0x40(r29)
lbl_80129550:
    lwz r3, 0x114(r31)
    li r6, -0x1
    lwz r5, 0x0(r30)
    lwz r4, 0x3c(r3)
    bl fn_80114B0C
    lis r4, lbl_8022342C@ha
    lfd f1, lbl_8027AA70(r2)
    addi r7, r4, lbl_8022342C@l
    li r0, 0x3
    stw r3, 0x868(r7)
    li r3, 0x10
    li r4, 0x800
    li r5, 0x1
    lfs f0, 0xc(r30)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0xaf0(r7)
    stfs f0, 0xaf4(r7)
    stfs f0, 0xaf8(r7)
    lwz r6, 0x4(r30)
    slwi r6, r6, 4
    stw r6, 0x64(r7)
    lwz r6, 0x8(r30)
    slwi r6, r6, 4
    stw r29, 0x860(r7)
    stw r6, 0x68(r7)
    stw r31, 0x864(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r30, 0x10
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801295E4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    xoris r8, r5, 0x8000
    lis r9, lbl_8022342C@ha
    stw r0, 0x24(r1)
    addi r10, r9, lbl_8022342C@l
    lis r9, 0x4330
    xoris r6, r6, 0x8000
    stw r3, 0x860(r10)
    li r0, 0x2
    lfd f4, lbl_8027AA68(r2)
    li r5, 0x1
    lfs f2, 0x0(r4)
    stw r6, 0xc(r1)
    lfs f5, lbl_8027AA78(r2)
    stfs f2, 0xae0(r10)
    lfs f0, lbl_8027AA5C(r2)
    stw r9, 0x8(r1)
    lfs f6, 0x4(r4)
    lfd f2, 0x8(r1)
    stw r8, 0x14(r1)
    fsubs f2, f2, f4
    stw r9, 0x10(r1)
    fmuls f3, f5, f2
    lfd f2, 0x10(r1)
    stfs f6, 0xae4(r10)
    fsubs f2, f2, f4
    lfs f4, 0x8(r4)
    li r4, 0x800
    fmuls f2, f5, f2
    stfs f4, 0xae8(r10)
    stfs f3, 0xaf0(r10)
    stfs f2, 0xaf4(r10)
    stfs f0, 0xaf8(r10)
    stfs f1, 0x460(r10)
    stw r7, 0x60(r10)
    lwz r6, 0x4(r3)
    li r3, 0x10
    addi r6, r6, 0x1
    stw r0, 0x58(r10)
    stw r6, 0x54(r10)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8012969C() {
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
    beq lbl_801296EC
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r4)
    slwi r0, r0, 4
    add r0, r3, r0
    neg r7, r0
    b lbl_801296FC
lbl_801296EC:
    lwz r0, 0x4(r31)
    lwz r3, 0x1b0(r4)
    slwi r0, r0, 4
    subf r7, r3, r0
lbl_801296FC:
    lwz r0, 0x8(r31)
    lis r5, 0x4330
    xoris r3, r7, 0x8000
    lis r4, lbl_8022342C@ha
    slwi r6, r0, 4
    stw r3, 0x14(r1)
    subi r6, r6, 0x4000
    addi r8, r4, lbl_8022342C@l
    xoris r6, r6, 0x8000
    stw r5, 0x10(r1)
    addi r0, r7, 0x2
    lfd f3, lbl_8027AA68(r2)
    stw r5, 0x8(r1)
    srawi r7, r0, 2
    lfd f1, 0x10(r1)
    addi r0, r7, 0x1000
    stw r6, 0xc(r1)
    rlwinm r6, r7, 2, 16, 29
    rlwinm r7, r0, 2, 16, 29
    lfs f4, lbl_8027AA78(r2)
    lfd f0, 0x8(r1)
    li r0, 0x1
    lwz r9, lbl_8027703C(r13)
    li r3, 0x10
    fsubs f2, f0, f3
    lfs f0, lbl_8027AA5C(r2)
    li r4, 0x800
    li r5, 0x1
    stfs f0, 0xaf8(r8)
    fsubs f0, f1, f3
    fmuls f2, f4, f2
    fmuls f0, f4, f0
    stfs f2, 0xaf0(r8)
    stfs f0, 0xaf4(r8)
    lfs f0, 0xc(r31)
    stfs f0, 0x460(r8)
    lfsx f0, r9, r6
    lfs f3, 0x18(r31)
    lfsx f4, r9, r7
    fneg f1, f0
    fmuls f2, f3, f0
    lfs f5, 0x10(r31)
    fmuls f0, f3, f4
    fmadds f2, f5, f4, f2
    fmadds f0, f5, f1, f0
    stfs f2, 0xae0(r8)
    lfs f1, 0x14(r31)
    stfs f1, 0xae4(r8)
    stfs f0, 0xae8(r8)
    stw r0, 0x58(r8)
    bl TskSendMsgTOT
    lwz r0, 0x24(r1)
    addi r3, r31, 0x1c
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801297E0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    lwz r6, 0x954(r4)
    cmplwi r6, 0x0
    bne lbl_80129804
    lwz r6, 0x40(r4)
lbl_80129804:
    lis r3, lbl_8022342C@ha
    li r0, 0x0
    addi r7, r3, lbl_8022342C@l
    li r3, 0x10
    stw r4, 0x860(r7)
    li r4, 0x800
    li r5, 0x1
    stw r6, 0x864(r7)
    lwz r6, 0x0(r31)
    stw r6, 0x60(r7)
    stw r0, 0x58(r7)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    addi r3, r31, 0x4
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8012984C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, lbl_802773EC(r13)
    bl fn_801033B4
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80129870() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, lbl_802773EC(r13)
    bl fn_80103484
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (12/10/26 14:35) — T5.61: C del port de code_80124ec4.c, escrito desde el asm. De momento:
 *  - las entradas de carga (lbl_802135C8) y liberación (lbl_80213670) por personaje que crean y liberan los pools de
 *    tareas del efecto de chakra (fn_80103484/fn_801033B4 de code_800f7a88.c) del personaje en curso (lbl_802773EC,
 *    que ponen fn_80114A20/fn_801148FC justo antes de llamarlas): 0x13 → fn_80129058/fn_80129030 (además el pool
 *    lbl_80277404 de fn_80128E78/fn_80128E34), 1 y 0x25 → fn_8012934C/fn_80129328, 0x1E → fn_80129870/fn_8012984C;
 *    las de 7 (fn_80129420/fn_8012941C) son vacías. Es el bloque validado en T5.60
 *    (build/t560/f103088/bloque_hueco_80115dbc.c), repartido entre code_80115dbc.c (0x17) y esta TU: sin él,
 *    lbl_80243398 queda a 0 y fn_80103088 pasa un pool NULL a fn_80014F24;
 *  - fn_801295E4: evento de escena 2 con posición y ángulos (lo usa el proyectil de fn_8013F5C0, code_80133afc.c). */
#include "game/slib.h"
#include "guest/ppcfp.h"

extern u8 lbl_8022342C[];        /* GameState */
extern gu32 lbl_802773EC;        /* personaje en curso de la carga/liberación por personaje (fn_80114A20/fn_801148FC) */
extern gs32 lbl_80277400;        /* 1 = el pool lbl_80277404 está creado */
extern gu32 lbl_80277404;        /* pool de 4 × 0x54 B (fn_80128E78) */
extern const gf32 lbl_8027AA5C;  /* 0.0 */
extern const gf32 lbl_8027AA78;  /* 360/65536 */

void* fn_80014FBC(int count, u32 size); /* tsk.c */
void fn_801033B4(void* c);              /* code_800f7a88.c */
void fn_80103484(void* c);              /* code_800f7a88.c */
int TskSendMsgTOT(int prio, int msg, int cnt);

void fn_80128E34(void);
void fn_80128E78(void);
void fn_80129030(void);
void fn_80129058(void);
void fn_80129328(void);
void fn_8012934C(void);
void fn_8012941C(void);
void fn_80129420(void);
void fn_8012984C(void);
void fn_80129870(void);
void fn_801295E4(void* b, const void* pos, s32 a, s32 c, s32 n, f32 f);

#define W32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define S32(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define F32(p, o) (((gf32*)((u8*)(p) + (o)))->v)

/* pool de 4 × 0x54 B en lbl_80277404: liberarlo si está (marca 1) / crearlo si no (marca 0); cmpwi con signo */
void fn_80128E34(void) {
    if (lbl_80277400.v == 1) {
        SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, lbl_80277404.v));
        lbl_80277404.v = 0;
        lbl_80277400.v = 0;
    }
}

void fn_80128E78(void) {
    if (lbl_80277400.v == 0) {
        lbl_80277404.v = GADDR(fn_80014FBC(4, 0x54));
        lbl_80277400.v = 1;
    }
}

/* 0x13 (Orochimaru): los dos pools */
void fn_80129030(void) {
    fn_80128E34();
    fn_801033B4(DP(void, lbl_802773EC.v));
}

void fn_80129058(void) {
    fn_80128E78();
    fn_80103484(DP(void, lbl_802773EC.v));
}

/* 1 y 0x25 (Sasuke) */
void fn_80129328(void) {
    fn_801033B4(DP(void, lbl_802773EC.v));
}

void fn_8012934C(void) {
    fn_80103484(DP(void, lbl_802773EC.v));
}

/* 7: entradas vacías (blr) */
void fn_8012941C(void) {
}

void fn_80129420(void) {
}

/* evento de escena 2 del personaje b: b en GameState +0x860, la posición pos[0..2] en +0xAE0-+0xAE8 (copiada como
 * float), ángulos K·c en +0xAF0 y K·a en +0xAF4 (enteros → float con signo, K = 360/65536), +0xAF8 = 0, f en +0x460, n
 * en +0x60, evento 2 en +0x58 y el +0x4 de b + 1 en +0x54; mensaje 0x800 a las tareas de prioridad 0x10, una vez */
void fn_801295E4(void* b, const void* pos, s32 a, s32 c, s32 n, f32 f) {
    u8* g = lbl_8022342C;

    W32(g, 0x860) = GADDR(b);
    F32(g, 0xAE0) = F32(pos, 0x0);
    F32(g, 0xAE4) = F32(pos, 0x4);
    F32(g, 0xAE8) = F32(pos, 0x8);
    F32(g, 0xAF0) = PPC_FMULS(lbl_8027AA78.v, (f32)c);
    F32(g, 0xAF4) = PPC_FMULS(lbl_8027AA78.v, (f32)a);
    F32(g, 0xAF8) = lbl_8027AA5C.v;
    F32(g, 0x460) = f;
    S32(g, 0x60) = n;
    S32(g, 0x58) = 2;
    W32(g, 0x54) = W32(b, 0x4) + 1;
    TskSendMsgTOT(0x10, 0x800, 1);
}

/* 0x1E */
void fn_8012984C(void) {
    fn_801033B4(DP(void, lbl_802773EC.v));
}

void fn_80129870(void) {
    fn_80103484(DP(void, lbl_802773EC.v));
}
#undef W32
#undef S32
#undef F32
/* RKO (12/10/26 15:05) — T5.61: manejadores de lbl_80212868 (eventos de escena del 0x2A/00, despachados por fn_800E9518 con
 * (seq, b, pc); devuelven el pc) de esta TU con las dos formas más comunes, desde el asm: sin operandos (b en GameState
 * +0x860, el evento en +0x58 y mensaje 0x800 a las tareas de prioridad 0x10, una vez; devuelven el mismo pc) y con la
 * matriz del hueco pc[0] del personaje b (fn_80114B0C con su +0x114 y el +0x3C de este, sin alternativa; en crudo) en
 * +0x864, antes de lo mismo; siguen en pc + 1. Aún no los alcanza la ejecución larga: así no repiten el evento cada
 * pasada cuando lleguen (T5.56). */
struct _SEQ_T;
int TskSendMsgTOT(int prio, int msg, int cnt);
void* fn_80114B0C(void* ap, void* mp, s32 i, s32 alt); /* code_8010a6ac.c: matriz del hueco i */

static unsigned int* scene_ev0_80124ec4(void* b, unsigned int* pc, s32 k) {
    ((gu32*)(lbl_8022342C + 0x860))->v = GADDR(b);
    ((gs32*)(lbl_8022342C + 0x58))->v = k;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc;
}

unsigned int* fn_80129080(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80129080(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_ev0_80124ec4(b, pc, 4);
}

unsigned int* fn_80129238(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80129238(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_ev0_80124ec4(b, pc, 2);
}

unsigned int* fn_80129288(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80129288(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_ev0_80124ec4(b, pc, 1);
}

unsigned int* fn_801292D8(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_801292D8(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_ev0_80124ec4(b, pc, 0);
}

/* RKO (12/10/26 15:14) — T5.61: manejadores de lbl_80212868 de la tercera forma, desde el asm: matriz del hueco pc[0] (como
 * arriba) en GameState +0x864, el float pc[1] (copiado con lfs/stfs) en los tres ángulos +0xAF0/+0xAF4/+0xAF8, b en
 * +0x860 y el evento en +0x58; mensaje 0x800 a las tareas de prioridad 0x10, una vez. Siguen en pc + 2. */
struct _SEQ_T;
int TskSendMsgTOT(int prio, int msg, int cnt);
void* fn_80114B0C(void* ap, void* mp, s32 i, s32 alt); /* code_8010a6ac.c: matriz del hueco i */

static unsigned int* scene_evm2_80124ec4(void* b, unsigned int* pc, s32 k) {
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

unsigned int* fn_80128EB8(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80128EB8(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    return scene_evm2_80124ec4(b, pc, 2);
}

/* RKO (12/10/26 15:32) — T5.61: fn_801290D0, manejador de lbl_80212868 (182 llamadas como stub en la ejecución larga), desde
 * el asm: evento 3 con cámara: b en GameState +0x860 (antes de nada), matriz del hueco pc[0] en +0x864, ángulos
 * K·((pc[2] << 4) - 0x4000) en +0xAF0 y K·r en +0xAF4 (r = -(+0x1B0 de b + (pc[1] << 4)) con el bit 0x4 del +0x0 del
 * +0x114 de b y (pc[1] << 4) - +0x1B0 sin él; K = 360/65536), +0xAF8 = 0, el float pc[3] en +0x460, y en +0xAE0-+0xAE8
 * el desplazamiento (pc[4], pc[5], pc[6]) girado en y por r; mensaje 0x800 a las tareas de prioridad 0x10, una vez.
 * Sigue en pc + 7. */
extern gu32 lbl_8027703C;        /* tabla de senos (f32, 0x4000 por vuelta; coseno = +0x1000) */
extern const gf32 lbl_8027AA48;  /* 360/65536 */
extern const gf32 lbl_8027AA4C;  /* 0.0 */
struct _SEQ_T;
unsigned int* fn_801290D0(struct _SEQ_T* seq, void* b, unsigned int* pc);

#define W32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define S32(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define F32(p, o) (((gf32*)((u8*)(p) + (o)))->v)
unsigned int* fn_801290D0(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u8* g = lbl_8022342C;
    u8* a;
    u32 r, y, tb, i;
    f32 sn, cs;

    (void)seq;
    W32(g, 0x860) = GADDR(b);
    a = DP(u8, W32(b, 0x114));
    W32(g, 0x864) = GA_RAW(fn_80114B0C(a, DP(void, W32(a, 0x3C)), (s32)((gu32*)pc)[0].v, -1));
    if (W32(DP(u8, W32(b, 0x114)), 0x0) & 4) {
        r = 0u - (W32(b, 0x1B0) + (((gu32*)pc)[1].v << 4));
    } else {
        r = (((gu32*)pc)[1].v << 4) - W32(b, 0x1B0);
    }
    y = (((gu32*)pc)[2].v << 4) - 0x4000u;
    F32(g, 0xAF8) = lbl_8027AA4C.v;
    F32(g, 0xAF0) = PPC_FMULS(lbl_8027AA48.v, (f32)(s32)y);
    F32(g, 0xAF4) = PPC_FMULS(lbl_8027AA48.v, (f32)(s32)r);
    F32(g, 0x460) = ((gf32*)pc)[3].v;
    tb = lbl_8027703C.v;
    i = (u32)((s32)(r + 2u) >> 2);
    sn = ((gf32*)DP(u8, tb + ((i << 2) & 0xFFFC)))->v;
    cs = ((gf32*)DP(u8, tb + (((i + 0x1000u) << 2) & 0xFFFC)))->v;
    F32(g, 0xAE0) = PPC_FMADDS(((gf32*)pc)[4].v, cs, PPC_FMULS(((gf32*)pc)[6].v, sn));
    F32(g, 0xAE4) = ((gf32*)pc)[5].v;
    F32(g, 0xAE8) = PPC_FMADDS(((gf32*)pc)[4].v, -sn, PPC_FMULS(((gf32*)pc)[6].v, cs));
    S32(g, 0x58) = 3;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 7;
}
#undef W32
#undef S32
#undef F32
/* RKO (15/10/26 14:35) — T5.65 (eventos): fn_80129370 y fn_80128F3C, manejadores 0x1D y 0x73 de lbl_80212868 (0x2A/00,
 * despachados por fn_800E9518 con (seq, b, pc); como stub devolvían NULL y el hilo repetía el evento cada frame: 593
 * llamadas fn_80128F3C en la ejecución larga de T5.64), desde el asm. Los dos acaban con el mensaje 0x800 a las tareas de
 * prioridad 0x10, una vez.
 *  - fn_80129370: +0x64 = 1 si el +0x0 del +0x114 de b tiene el bit 0x4 (0 si no), +0x860 = b y evento +0x58 = 1 si
 *    pc[0] != 0 (cmplwi) o 0; pc + 1.
 *  - fn_80128F3C: +0x860 = b, +0x60…+0x70 = pc[0..4], +0xAE0/+0xAE4/+0xAE8 = pc[5..7] (lfs/stfs: bits; el asm lee los
 *    tres antes de escribir), evento 1; pc + 8. */
#include "game/gobj.h"
#include "game/tsk.h"
#include <string.h>

unsigned int* fn_80129370(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80128F3C(struct _SEQ_T* seq, void* b, unsigned int* pc);

#define E65C_W(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define E65C_S(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define E65C_F(p, o) (((gf32*)((u8*)(p) + (o)))->v)
#define E65C_GSU(o)  (((gu32*)(lbl_8022342C + (o)))->v)
#define E65C_PC(i)   (((gu32*)pc)[i].v)

unsigned int* fn_80129370(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    (void)seq;
    E65C_GSU(0x64) = (E65C_W(DP(u8, E65C_W(b, 0x114)), 0x0) & 4) ? 1 : 0;
    E65C_GSU(0x860) = GADDR(b);
    E65C_GSU(0x58) = (E65C_PC(0) == 0) ? 0 : 1;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 1;
}

unsigned int* fn_80128F3C(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 x, y, z;

    (void)seq;
    E65C_GSU(0x860) = GADDR(b);
    E65C_GSU(0x60) = E65C_PC(0);
    E65C_GSU(0x64) = E65C_PC(1);
    E65C_GSU(0x68) = E65C_PC(2);
    E65C_GSU(0x6C) = E65C_PC(3);
    E65C_GSU(0x70) = E65C_PC(4);
    z = E65C_PC(7);
    y = E65C_PC(6);
    x = E65C_PC(5);
    E65C_GSU(0xAE0) = x;
    E65C_GSU(0xAE4) = y;
    E65C_GSU(0xAE8) = z;
    E65C_GSU(0x58) = 1;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 8;
}

/* RKO (15/10/26 14:35) — T5.65 (eventos): el efecto de chakra de fn_80128B68 (0x47/0B de seq6.c, 7 veces como stub en la
 * ejecución larga de T5.64), desde el asm, con su tarea y su liberador. Mismo esquema que fn_80105904 (code_80103550.c):
 * una tarea W de 0x54 B del pool lbl_80277404 (fn_80014F24, prioridad 0x10, fn_8012891C) y un GObj 0x8000 (p_link 0x1E,
 * gx_link 0x19, dibujo fn_80125B48) que la lleva como datos de usuario (tipo 0x70) con fn_80124EC4 como liberador, que
 * devuelve también su bloque de elementos (SLIB_M_Free en lbl_80222BA8) y la tarea a su pool (TskFree): sin él en C, la
 * tarea sobreviviría al GObj (la doble liberación de T5.54).
 * W: +0x0 flags (d[0]), +0x4 estado, +0x8 GObj, +0xC personaje c, +0x10 contador que ponen a 0 fn_801271CC/fn_801271F8,
 * +0x14 fichero (lbl_802139A0[k]: k = 1, 2 o 3 con c+0x1C = 4, 0x13 o 0x19, 0 si no; fn_800710B0 con 0x808), +0x18 id de
 * mensaje 0x47E, +0x1C c+0x4 + 1, +0x20 n elementos (d[1]), +0x24 a (d[2]) y +0x28 m (d[3], al menos 3), +0x2C bloque de
 * n·(0x16C + 12·a + 12·m) B (M_Alloc_Full + memset), y tres listas con centinela (+0x0 dato, 1 = fin; +0x4 anterior, +0x8
 * siguiente): +0x30 todos (nodo en el elemento +0x0), +0x3C activos (nodo +0xC) y +0x48 libres (nodo +0x18); cada nuevo
 * va detrás del centinela. Elemento: +0x24 flags, +0x2C estado, +0x54 = sus a puntos (+0x16C), +0x58 = sus m puntos
 * (detrás), +0x5C/+0x68 puntos copiados, +0x12C/+0x130/+0x134 desvanecido, +0xC4/+0xC8 marcas.
 * Sin lbl_802233A8+4 & 8, sin c, sin fichero o sin tarea: NULL. Devuelve W. */
extern u8 lbl_802233A8[];        /* +0x4: flags de opciones (8 = efectos) */
extern gu32 lbl_802139A0[4];     /* .data: los 4 ficheros del efecto (char*) */
void* fn_800710B0(char* path, u32 flags);
void* fn_80014F24(int prio, void* fn, void* pool);
s32 fn_8012891C(void* data, int msg);
void fn_80125B48(void* gobj, int pass);   /* dibujo (C del port más abajo) */
void fn_80124EC4(void* data);
void* fn_80128B68(void* c, void* data);
void fn_80128738(void* data);
void fn_80128794(void* data);
void fn_801271CC(void* data, void* p);
void fn_801271F8(void* data, void* p);
void fn_801273BC(void* data, void* p);
void fn_80127224(void* data, void* p);
void fn_80127C08(void* data, void* p);    /* T5.75: C del port al final */
void fn_801273F0(void* data, s32 k);      /* T5.75: C del port al final */
s32 fn_80125C70(void* data);              /* T5.75: C del port al final */
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);   /* gobjgxlink.c */
void fn_801D8F38(HSD_GObj* gobj, u8 kind, void* remove, void* data);    /* gobjuserdata.c */

/* liberador de los datos de usuario del GObj del efecto: el bloque de elementos y la propia tarea */
void fn_80124EC4(void* data) {
    SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, E65C_W(data, 0x2C)));
    TskFree(data);
}

/* nodo n (dato, anterior, siguiente) del elemento e detrás del centinela s de W (lista con siguiente en s+0x8) */
static void e65c_push(u8* w, u32 s, u8* n, u8* e) {
    u32 nx = E65C_W(w, s + 0x8);

    E65C_W(DP(u8, nx), 0x4) = GADDR(n);
    E65C_W(n, 0x0) = GADDR(e);
    E65C_W(n, 0x4) = GADDR(w + s);
    E65C_W(n, 0x8) = E65C_W(w, s + 0x8);
    E65C_W(w, s + 0x8) = GADDR(n);
}

void* fn_80128B68(void* cp, void* data) {
    u8* c = (u8*)cp;
    u8* d = (u8*)data;
    u8 *fl, *w, *p;
    HSD_GObj* g;
    u32 size, q;
    s32 k, i;

    if (!(E65C_W(lbl_802233A8, 0x4) & 8)) return NULL;
    if (c == NULL) return NULL;
    switch (E65C_S(c, 0x1C)) {
    case 4: k = 1; break;
    case 0x13: k = 2; break;
    case 0x19: k = 3; break;
    default: k = 0; break;
    }
    fl = (u8*)fn_800710B0(DP(char, lbl_802139A0[k].v), 0x808);
    if (fl == NULL) return NULL;
    w = (u8*)fn_80014F24(0x10, GFNP(fn_8012891C), DP(void, lbl_80277404.v));
    if (w == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_80125B48), 0x19, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(fn_80124EC4), w);
    memset(w, 0, 0x54);
    E65C_W(w, 0x30) = 1;
    E65C_W(w, 0x34) = GADDR(w + 0x30);
    E65C_W(w, 0x38) = GADDR(w + 0x30);
    E65C_W(w, 0x3C) = 1;
    E65C_W(w, 0x40) = GADDR(w + 0x3C);
    E65C_W(w, 0x44) = GADDR(w + 0x3C);
    E65C_W(w, 0x48) = 1;
    E65C_W(w, 0x4C) = GADDR(w + 0x48);
    E65C_W(w, 0x50) = GADDR(w + 0x48);
    E65C_W(w, 0x0) = E65C_W(d, 0x0);
    E65C_W(w, 0x18) = 0x47E;
    E65C_W(w, 0x4) = 0;
    E65C_W(w, 0xC) = GADDR(c);
    E65C_W(w, 0x1C) = E65C_W(c, 0x4) + 1;
    E65C_W(w, 0x8) = GADDR(g);
    E65C_W(w, 0x14) = GADDR(fl);
    E65C_W(w, 0x20) = E65C_W(d, 0x4);
    E65C_W(w, 0x24) = E65C_W(d, 0x8);
    E65C_W(w, 0x28) = E65C_W(d, 0xC);
    if (E65C_S(w, 0x28) < 3) E65C_W(w, 0x28) = 3;
    size = E65C_W(w, 0x20) * (E65C_W(w, 0x24) * 0xC + E65C_W(w, 0x28) * 0xC + 0x16C);   /* mullw: 32 bits */
    p = (u8*)M_Alloc_Full(lbl_80222BA8, size);
    memset(p, 0, size);
    E65C_W(w, 0x2C) = GADDR(p);
    for (i = 0; i < E65C_S(w, 0x20); i++) {
        e65c_push(w, 0x30, p, p);
        e65c_push(w, 0x48, p + 0x18, p);
        E65C_W(p, 0x54) = GADDR(p + 0x16C);
        q = GADDR(p + 0x16C) + E65C_W(w, 0x24) * 0xC;
        E65C_W(p, 0x58) = q;
        p = DP(u8, q + E65C_W(w, 0x28) * 0xC);
    }
    return w;
}

/* elemento e: fuera de la lista de activos (su nodo +0xC: el anterior y el siguiente se enlazan entre sí; el nodo no
 * cambia) y a la de libres (nodo +0x18) */
static void e65c_free(u8* w, u8* e) {
    u32 pv = E65C_W(e, 0x10), nx = E65C_W(e, 0x14);

    E65C_W(DP(u8, pv), 0x8) = nx;
    E65C_W(DP(u8, nx), 0x4) = pv;
    e65c_push(w, 0x48, e + 0x18, e);
}

/* todos los activos a libres (con +0xC4 = +0xC8 = 0); el recorrido sigue el siguiente de cada nodo ya quitado */
void fn_80128738(void* data) {
    u8* w = (u8*)data;
    u32 n, e;

    for (n = E65C_W(w, 0x44); (e = E65C_W(DP(u8, n), 0x0)) != 1; n = E65C_W(DP(u8, n), 0x8)) {
        u8* p = DP(u8, e);
        u32 pv, nx;

        E65C_W(p, 0xC8) = 0;
        E65C_W(p, 0xC4) = 0;
        pv = E65C_W(p, 0x10);
        nx = E65C_W(p, 0x14);
        E65C_W(DP(u8, pv), 0x8) = nx;
        E65C_W(DP(u8, nx), 0x4) = pv;
        e65c_push(w, 0x48, p + 0x18, p);
    }
}

/* paso por frame de los activos: con el bit 0x2 de +0x24, +0x12C = +0x130/+0x134 (enteros con signo → float, fdivs) y
 * +0x130 − 1; al llegar a ≤ 0 (subic.), quita el bit y lo pasa a libres con +0xC8 = +0xC4 = 0. Con el bit 0x1 (releído),
 * si W está en el estado 1 y el personaje c (+0xC) cumple (c+0x154 & 0x1000 ? c+0x128 & 0x108000 : c+0x12C & 0x20000000
 * o c+0x128 & 0x108000): con el estado del elemento 0 o 3..8, fn_80128738 y W a 0xF8; con 1 o 2, fn_801273F0(W, 0). */
void fn_80128794(void* data) {
    u8* w = (u8*)data;
    u32 n, e, f, m;

    for (n = E65C_W(w, 0x44); (e = E65C_W(DP(u8, n), 0x0)) != 1; n = E65C_W(DP(u8, n), 0x8)) {
        u8* p = DP(u8, e);
        u8* c;
        s32 s;

        f = E65C_W(p, 0x24);
        if (!(f & 3)) continue;
        if (f & 2) {
            E65C_F(p, 0x12C) = PPC_FDIVS((f32)E65C_S(p, 0x130), (f32)E65C_S(p, 0x134));
            m = E65C_W(p, 0x130) - 1u;     /* subic.: el signo del resultado, no una relectura */
            E65C_W(p, 0x130) = m;
            if ((s32)m <= 0) {
                E65C_W(p, 0x24) = E65C_W(p, 0x24) & ~2u;
                e65c_free(w, p);
                E65C_W(p, 0xC8) = 0;
                E65C_W(p, 0xC4) = 0;
            }
        }
        if (!(E65C_W(p, 0x24) & 1)) continue;
        c = DP(u8, E65C_W(w, 0xC));
        if (!(E65C_W(c, 0x154) & 0x1000) && (E65C_W(c, 0x12C) & 0x20000000u)) {
            /* sigue */
        } else if (!(E65C_W(c, 0x128) & 0x108000u)) {
            continue;
        }
        if (E65C_S(w, 0x4) != 1) continue;
        s = E65C_S(p, 0x2C);
        if (s == 0 || (s >= 3 && s < 9)) {
            fn_80128738(w);
            E65C_W(w, 0x4) = 0xF8;
        } else if (s == 1 || s == 2) {
            fn_801273F0(w, 0);
        }
    }
}

/* mensajes 5 y 6 del 0x47E (fn_801271F8/fn_801271CC): el estado de cada activo a 5 u 8 y W+0x10 = 0 (p no se lee) */
void fn_801271F8(void* data, void* p) {
    u8* w = (u8*)data;
    u32 n, e;

    (void)p;
    for (n = E65C_W(w, 0x44); (e = E65C_W(DP(u8, n), 0x0)) != 1; n = E65C_W(DP(u8, n), 0x8))
        E65C_W(DP(u8, e), 0x2C) = 5;
    E65C_W(w, 0x10) = 0;
}

void fn_801271CC(void* data, void* p) {
    u8* w = (u8*)data;
    u32 n, e;

    (void)p;
    for (n = E65C_W(w, 0x44); (e = E65C_W(DP(u8, n), 0x0)) != 1; n = E65C_W(DP(u8, n), 0x8))
        E65C_W(DP(u8, e), 0x2C) = 8;
    E65C_W(w, 0x10) = 0;
}

/* mensaje 3: cada activo empieza a desvanecerse en *p frames (+0x134 = +0x130 = *p, releído en cada uno; +0x24 |= 2) */
void fn_801273BC(void* data, void* p) {
    u8* w = (u8*)data;
    u32 n, e;

    for (n = E65C_W(w, 0x44); (e = E65C_W(DP(u8, n), 0x0)) != 1; n = E65C_W(DP(u8, n), 0x8)) {
        u8* q = DP(u8, e);
        u32 v = E65C_W(p, 0x0);

        E65C_W(q, 0x134) = v;
        E65C_W(q, 0x130) = v;
        E65C_W(q, 0x24) = E65C_W(q, 0x24) | 2;
    }
}

/* mensaje 6: lado a = p[0] y punto k = p[1], con h = W+0x28 / 2 (división con signo): a 0 con k > h pasa al lado 1 con
 * k = h + 1, y a 1 con 0 ≤ k < h al lado 0 con k = h − 1. Para cada activo en el estado 2 o 3 (con cualquier otro, se
 * acaba ahí): con k ≥ 0, si su marca del lado (+0xC4 o +0xC8) ya está puesta se acaba ahí; si no, copia el punto k de
 * sus m puntos (+0x58, 12 B: bits) a +0x5C (lado 0) o +0x68 (lado 1), marca y estado 3; con k < 0, quita la marca del
 * lado y, si la otra tampoco está, estado 2. Con a ∉ {0, 1}, nada. */
void fn_80127224(void* data, void* p) {
    u8* w = (u8*)data;
    s32 a = E65C_S(p, 0x0), k = E65C_S(p, 0x4), h;
    u32 n, e, o;

    if (a == 0 && k >= 0) {
        h = E65C_S(w, 0x28) / 2;
        if (k > h) {
            k = h + 1;
            a = 1;
            goto lista;
        }
    }
    if (a == 1 && k >= 0) {
        h = E65C_S(w, 0x28) / 2;
        if (k < h) {
            a = 0;
            k = h - 1;
        }
    }
lista:
    o = (u32)k * 0xC;
    for (n = E65C_W(w, 0x44); (e = E65C_W(DP(u8, n), 0x0)) != 1; n = E65C_W(DP(u8, n), 0x8)) {
        u8* q = DP(u8, e);
        s32 s = E65C_S(q, 0x2C);

        if (s != 2 && s != 3) return;
        if (a == 0) {
            if (k >= 0) {
                u8* v;

                if (E65C_S(q, 0xC4) != 0) return;
                v = DP(u8, E65C_W(q, 0x58) + o);
                E65C_W(q, 0x5C) = E65C_W(v, 0x0);
                E65C_W(q, 0x60) = E65C_W(v, 0x4);
                E65C_W(q, 0x64) = E65C_W(v, 0x8);
                E65C_W(q, 0xC4) = 1;
                E65C_W(q, 0x2C) = 3;
            } else {
                E65C_W(q, 0xC4) = 0;
                if (E65C_S(q, 0xC8) == 0) E65C_W(q, 0x2C) = 2;
            }
        } else if (a == 1) {
            if (k >= 0) {
                u8* v;

                if (E65C_S(q, 0xC8) != 0) return;
                v = DP(u8, E65C_W(q, 0x58) + o);
                E65C_W(q, 0x68) = E65C_W(v, 0x0);
                E65C_W(q, 0x6C) = E65C_W(v, 0x4);
                E65C_W(q, 0x70) = E65C_W(v, 0x8);
                E65C_W(q, 0xC8) = 1;
                E65C_W(q, 0x2C) = 3;
            } else {
                E65C_W(q, 0xC8) = 0;
                if (E65C_S(q, 0xC4) == 0) E65C_W(q, 0x2C) = 2;
            }
        }
    }
}

/* tarea del efecto. Mensajes: 1 → estado 0xF0 y devuelve 1; 0x800 con el id 0x3E9 en GameState +0x58: con el flag 0x200
 * de W, fn_80128738 y 0xF8 (devuelve 0), sin él 0xF0 y devuelve 1; si +0x54 = W+0x1C y +0x58 = W+0x18 (0x47E), según
 * +0x64 (cmplwi ≤ 6): 0 fn_80127C08(W, +0x864) y estado 1, 1/2 fn_801273F0(W, 0/1), 3 fn_801273BC, 4 fn_801271F8, 5
 * fn_801271CC y 6 fn_80127224 (con +0x864), y TskReciveMsg; devuelve 0. Sin mensaje: fuera de 0xF0/0xF1, en pausa o con
 * c+0x868 > 0 o c+0x86C > 0 no hace nada; si no, fn_80128794. Después, según el estado (releído): 0 → 0xF8; 1 → 0xF8 si
 * fn_80125C70 da 0; 0xF0 → 0xF1 → borrar el GObj, −1 y devolver 1. */
s32 fn_8012891C(void* data, int msg) {
    u8* w = (u8*)data;
    s32 s;

    if (msg != 0) {
        s32 id;

        if (msg & 1) {
            E65C_W(w, 0x4) = 0xF0;
            return 1;
        }
        if (!(msg & 0x800)) return 0;
        id = (s32)E65C_GSU(0x58);
        if (id == 0x3E9) {
            if (E65C_W(w, 0x0) & 0x200) {
                fn_80128738(w);
                E65C_W(w, 0x4) = 0xF8;
                return 0;
            }
            E65C_W(w, 0x4) = 0xF0;
            return 1;
        }
        if ((s32)E65C_GSU(0x54) != E65C_S(w, 0x1C)) return 0;
        if (id != E65C_S(w, 0x18)) return 0;
        switch (E65C_GSU(0x64)) {
        case 0:
            fn_80127C08(w, DP(void, E65C_GSU(0x864)));
            E65C_W(w, 0x4) = 1;
            TskReciveMsg();
            break;
        case 1:
            fn_801273F0(w, 0);
            TskReciveMsg();
            break;
        case 2:
            fn_801273F0(w, 1);
            TskReciveMsg();
            break;
        case 3:
            fn_801273BC(w, DP(void, E65C_GSU(0x864)));
            TskReciveMsg();
            break;
        case 4:
            fn_801271F8(w, DP(void, E65C_GSU(0x864)));
            TskReciveMsg();
            break;
        case 5:
            fn_801271CC(w, DP(void, E65C_GSU(0x864)));
            TskReciveMsg();
            break;
        case 6:
            fn_80127224(w, DP(void, E65C_GSU(0x864)));
            TskReciveMsg();
            break;
        default:
            break;
        }
        return 0;
    }
    s = E65C_S(w, 0x4);
    if (s >= 0xF2 || s < 0xF0) {
        u8* c;

        if (lbl_80222FB0.value != 0) return 0;
        c = DP(u8, E65C_W(w, 0xC));
        if (E65C_S(c, 0x868) > 0) return 0;
        if (E65C_S(c, 0x86C) > 0) return 0;
        fn_80128794(w);
    }
    switch (E65C_S(w, 0x4)) {
    case 0:
        E65C_W(w, 0x4) = 0xF8;
        return 0;
    case 1:
        if (fn_80125C70(w) == 0) E65C_W(w, 0x4) = 0xF8;
        return 0;
    case 0xF0:
        E65C_W(w, 0x4) = 0xF1;
        /* fallthrough */
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, E65C_W(w, 0x8)));
        E65C_W(w, 0x4) = (u32)-1;
        return 1;
    default:
        return 0;
    }
}
#undef E65C_W
#undef E65C_S
#undef E65C_F
#undef E65C_GSU
#undef E65C_PC
/* RKO (15/10/26 14:44) — T5.65 (eventos): fn_80125B48, el dibujo (callback GX, gx_link 0x19) del GObj del efecto de chakra de
 * fn_80128B68, desde el asm, como fn_80103A7C (code_80103550.c): HSD_CObjGetCurrent antes de mirar el pase; solo en el
 * pase 2 (cmplwi), con la tarea W (datos de usuario, +0x2C del GObj) en el estado 1..0xF7, el personaje c (W+0xC) sin
 * +0x868 > 0 y sin los bits 0x80002 de c+0x130: fn_8012592C(cobj, W), formato de vértices (posición f32, color
 * directo, uv por índice de lbl_80204E3C), fn_80124F04(cobj, W), GXSetCullMode(2) y HSD_StateInvalidate(−1). Sin C del
 * port aún: fn_8012592C y fn_80124F04 (el dibujo de verdad). Con fn_80125C70 (tarea, estado 1) en stub, el estado pasa a
 * 0xF8 en el primer frame y apenas se llega a ellos. (T5.75: las tres tienen ya C del port, al final de la TU.) */
extern u8 lbl_80204E3C[];              /* .rodata: uv del efecto (8 B por índice) */
void fn_8012592C(void* cobj, void* w);  /* T5.75: C del port al final */
void fn_80124F04(void* cobj, void* w);  /* T5.75: C del port al final */
void GXSetArray(s32 attr, void* base, u8 stride);
void GXClearVtxDesc(void);
void GXSetCullMode(s32 mode);
void HSD_StateInvalidate(int what);

void fn_80125B48(void* gobj, int pass) {
    u32 wa = ((gu32*)((u8*)gobj + 0x2C))->v;
    void* cobj = HSD_CObjGetCurrent();
    u8 *w, *c;
    s32 s;

    if ((u32)pass != 2) return;
    w = DP(u8, wa);
    s = ((gs32*)(w + 0x4))->v;
    if (s < 1) return;
    if (s >= 0xF8) return;
    c = DP(u8, ((gu32*)(w + 0xC))->v);
    if (((gs32*)(c + 0x868))->v > 0) return;
    if (((gu32*)(c + 0x130))->v & 0x80002) return;
    fn_8012592C(cobj, w);
    GXSetArray(0xD, lbl_80204E3C, 8);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 2);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    fn_80124F04(cobj, w);
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}
/* RKO (15/10/26 15:02) — T5.65 (eventos): los otros 4 manejadores de lbl_80212868 de esta TU que seguían en stub (0x2A/00,
 * despachados por fn_800E9518 con (seq, b, pc)), desde el asm. Ponen b en GameState +0x860 y el evento en +0x58 y acaban
 * con el mensaje 0x800 a las tareas de prioridad 0x10, una vez; «rival» = b+0x954 o, si es 0, b+0x40 (en crudo).
 *  - fn_80128FCC (evento 0): +0x864 = rival; mismo pc.
 *  - fn_801297E0 (0): +0x864 = rival, +0x60 = pc[0]; pc + 1.
 *  - fn_80129520 (3): con el rival r: +0x868 = matriz del hueco pc[0] de r (fn_80114B0C con su +0x114 y el +0x3C de este,
 *    sin alternativa; en crudo), +0xAF0/+0xAF4/+0xAF8 = 0.1·pc[3] (fmul doble + frsp), +0x64 = pc[1]·16, +0x68 =
 *    pc[2]·16, +0x864 = r; pc + 4 (como fn_80123730 de code_8011de50.c).
 *  - fn_8012969C (1): +0x60 = pc[0]; ángulos en grados +0xAF0 = K·(pc[2]·16 − 0x4000) y +0xAF4 = K·h, con h = pc[1]·16 −
 *    b+0x1B0, o −(b+0x1B0 + pc[1]·16) con el bit 0x4 del +0x0 del +0x114 de b, +0xAF8 = 0; +0x460 = pc[3] (bits);
 *    +0xAE0/+0xAE8 = (pc[4]·c + pc[6]·s, pc[4]·(−s) + pc[6]·c) con s/c de la tabla de senos en (h + 2) >> 2 (fmuls +
 *    fmadds) y +0xAE4 = pc[5] (bits); pc + 7. */
extern const gf64 lbl_8027AA70;  /* 0.1 (doble) */
unsigned int* fn_80128FCC(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_801297E0(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_80129520(struct _SEQ_T* seq, void* b, unsigned int* pc);
unsigned int* fn_8012969C(struct _SEQ_T* seq, void* b, unsigned int* pc);

#define E65E_W(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define E65E_GSU(o)  (((gu32*)(lbl_8022342C + (o)))->v)
#define E65E_GSF(o)  (((gf32*)(lbl_8022342C + (o)))->v)
#define E65E_PC(i)   (((gu32*)pc)[i].v)
#define E65E_PCF(i)  (((gf32*)pc)[i].v)
#define E65E_TAB(i)  (DP(gf32, lbl_8027703C.v + (((u32)(i) << 2) & 0xFFFCu))->v)   /* rlwinm 2,16,29 + lfsx */

static u32 e65e_rival(void* b) {
    u32 r = E65E_W(b, 0x954);

    if (r == 0) r = E65E_W(b, 0x40);
    return r;
}

unsigned int* fn_80128FCC(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 r = e65e_rival(b);

    (void)seq;
    E65E_GSU(0x860) = GADDR(b);
    E65E_GSU(0x864) = r;
    E65E_GSU(0x58) = 0;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc;
}

unsigned int* fn_801297E0(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 r = e65e_rival(b);

    (void)seq;
    E65E_GSU(0x860) = GADDR(b);
    E65E_GSU(0x864) = r;
    E65E_GSU(0x60) = E65E_PC(0);
    E65E_GSU(0x58) = 0;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 1;
}

unsigned int* fn_80129520(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 r = e65e_rival(b);
    u8* a;
    f32 f;

    (void)seq;
    a = DP(u8, E65E_W(DP(u8, r), 0x114));
    E65E_GSU(0x868) = GA_RAW(fn_80114B0C(a, DP(void, E65E_W(a, 0x3C)), (s32)E65E_PC(0), -1));
    f = PPC_FRSP(lbl_8027AA70.v * (f64)E65E_PCF(3));
    E65E_GSF(0xAF0) = f;
    E65E_GSF(0xAF4) = f;
    E65E_GSF(0xAF8) = f;
    E65E_GSU(0x64) = E65E_PC(1) << 4;
    E65E_GSU(0x860) = GADDR(b);
    E65E_GSU(0x68) = E65E_PC(2) << 4;
    E65E_GSU(0x864) = r;
    E65E_GSU(0x58) = 3;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 4;
}

unsigned int* fn_8012969C(struct _SEQ_T* seq, void* b, unsigned int* pc) {
    u32 h, v;
    s32 k;
    f32 s, c;

    (void)seq;
    E65E_GSU(0x860) = GADDR(b);
    E65E_GSU(0x60) = E65E_PC(0);
    if (E65E_W(DP(u8, E65E_W(b, 0x114)), 0x0) & 4)
        h = 0u - (E65E_W(b, 0x1B0) + (E65E_PC(1) << 4));
    else
        h = (E65E_PC(1) << 4) - E65E_W(b, 0x1B0);
    v = (E65E_PC(2) << 4) - 0x4000u;
    k = (s32)(h + 2u) >> 2;     /* srawi */
    E65E_GSF(0xAF8) = lbl_8027AA5C.v;
    E65E_GSF(0xAF0) = PPC_FMULS(lbl_8027AA78.v, (f32)(s32)v);
    E65E_GSF(0xAF4) = PPC_FMULS(lbl_8027AA78.v, (f32)(s32)h);
    E65E_GSU(0x460) = E65E_PC(3);
    s = E65E_TAB(k);
    c = E65E_TAB(k + 0x1000);
    E65E_GSF(0xAE0) = PPC_FMADDS(E65E_PCF(4), c, PPC_FMULS(E65E_PCF(6), s));
    E65E_GSU(0xAE4) = E65E_PC(5);
    E65E_GSF(0xAE8) = PPC_FMADDS(E65E_PCF(4), -s, PPC_FMULS(E65E_PCF(6), c));
    E65E_GSU(0x58) = 1;
    TskSendMsgTOT(0x10, 0x800, 1);
    return pc + 7;
}
#undef E65E_W
#undef E65E_GSU
#undef E65E_GSF
#undef E65E_PC
#undef E65E_PCF
#undef E65E_TAB
/* RKO (28/10/26 18:28) — T5.75 (P1): el efecto de chakra de fn_80128B68 (Lee, Orochimaru, Tenten) y el evento 4 de fn_80129424
 * (Sarutobi), desde el asm; los alcanzaba solo el barrido de técnicas de chakra de T7.12. W es la tarea del efecto
 * (fn_8012891C); e, un elemento de su bloque (0x16C B + a puntos +0x54 + m puntos +0x58; a = W+0x24, m = W+0x28).
 *  - fn_80125C70 (paso por frame del estado 1 de W): recorre los activos (W+0x44) y, según el estado del elemento (+0x2C,
 *    0..8; con otro, nada y no cuenta), mueve la estela: los a puntos de +0x54 (desplazar y meter la cabeza, o repartir
 *    con fn_8012718C) y los m puntos de +0x58, curva de Bézier cuadrática (K = 2) o cúbica (K = 3) entre la mano (+0x34
 *    por +0x3C), los puntos de control y el destino (+0x38 por +0x48). Devuelve cuántos elementos tenían estado 0..8;
 *    con 0, fn_8012891C pasa W a 0xF8. Estados: 0 vuelo (t = +0xD4/+0xD8; al llegar, 1, o 6 con tipo 10), 1 recoger
 *    (+0xD4 baja; a 0, 2), 2/7 tendido hacia el suelo (fn_80062090), 3 con los puntos fijados de fn_80127224 (+0xC4/+0xC8),
 *    4 caída de la cadena (+0x5C..+0x80 con lbl_80204E30 y las longitudes de +0x8C), 5/8 desvanecer (+0xCC baja; con
 *    < 3, a la lista libre W+0x48), 6/8 recoger girando (+0x24 & 8: fn_800E3ED4 con el ángulo del personaje).
 *  - fn_8012718C: d = b + t·(a − b) (fsubs + fmadds por componente).
 *  - fn_801273F0 (mensajes 1 y 2 de 0x47E): con k = 0, intercambia mano y destino (+0x34/+0x38 y +0x3C/+0x48); con 0 y
 *    1, los elementos en estado 2 calculan su cadena de 4 puntos (+0x5C, +0x68, +0x74, +0x80) y longitudes (+0x8C, +0x90,
 *    +0x94) y pasan al 4; con k = 1, además W+0x10 = 0. Con otro k, nada.
 *  - fn_80127C08 (mensaje 0 de 0x47E, p = GameState +0x864: p[0] descriptores de 0x24 B desde p+4): saca un elemento de
 *    la lista libre (W+0x50) por descriptor, lo inicia (tipo +0x0: 0/1 rival c+0x40, 2/3 c+0x954 —en W+0x10—, 7/8/10 el
 *    propio c; 4-6, 9 y fuera de rango no gastan elemento) y lo pasa a activos: mano y destino (fn_80114B0C), anchura,
 *    color y los dos puntos de control +0xAC/+0xB8 (0.5, o 0.33 y 0.66, del segmento, desplazados por la normal al plano
 *    de la cámara y por el eje de la cámara, que gira con el espejo del personaje y c+0x878). El bucle vacío del
 *    principio sobre p[0] (restos de depuración) no hace nada.
 *  - fn_8012592C / fn_80124F04: el dibujo del GObj (fn_80125B48, pase 2): estado de GX (textura de W+0x14 → +0x4, mezcla
 *    1/4/5) y, por elemento activo, la tira de +0xCC − 1 cuadros (GX_QUADS) entre los puntos de +0x58, de anchura +0xD0
 *    a los dos lados de la normal (segmento × eje de la cámara), color +0x121..+0x123 y alfa fctiwz(+0x124 · +0x12C), uv
 *    0-3 por índice; el último cuadro en un GXBegin aparte con otro orden de TEV (sin textura 1).
 *  - fn_80129424 (evento de escena 4 del golpe de code_8005d4c8.c, bit 0x10000): a y b en GameState +0x860/+0x864, la
 *    posición v en +0xAE0..+0xAE8 (bits), ángulos K·((y << 4) − 0x4000) en +0xAF0 y K·h en +0xAF4 (h = (x << 4) −
 *    a+0x1B0, o −(a+0x1B0 + (x << 4)) con el bit 4 del +0x0 del +0x114 de a; K = 2π/65536), +0xAF8 = 0, +0x460 = 0.7,
 *    +0x54 = a+0x4 + 1; mensaje 0x800 a las tareas de prioridad 0x10, una vez.
 * Floats con PPC_* en el orden de operandos del asm; copias lfs/stfs como bits; los puntos y W+0x24/+0x28 se releen
 * donde el asm los relee. */
#include "guest/gxfifo.h"
#include "sysdolphin/initialize.h"
/* vectores locales gf32[3] (big-endian, como la pila del asm) pasados a PSVECMag, PSMTXMultVec, fn_8012718C…, que los
 * leen como RAM de consola: el aviso de orden de escalares no aplica (T5.38) */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wscalar-storage-order"

extern const gf32 lbl_8027A9F4;   /* 0.0 */
extern const gf32 lbl_8027A9F8;   /* 1.0 */
extern const gf32 lbl_8027A9FC;   /* 1e-5 */
extern const gf32 lbl_8027AA08;   /* 2.0 */
extern const gf32 lbl_8027AA0C;   /* 3.0 */
extern const gf32 lbl_8027AA10;   /* 0.5 */
extern const gf32 lbl_8027AA14;   /* 0.1 */
extern const gf64 lbl_8027AA20;   /* 10.0 (doble) */
extern const gf32 lbl_8027AA28;   /* 5.0 */
extern const gf64 lbl_8027AA30;   /* 0.1 (doble) */
extern const gf64 lbl_8027AA38;   /* 0.5 (doble) */
extern const gf32 lbl_8027AA40;   /* 0.33 */
extern const gf32 lbl_8027AA44;   /* 0.66 */
extern const gf32 lbl_8027AA58;   /* 2π/65536 */
extern const gf32 lbl_8027AA60;   /* 0.7 */
extern const gf32 lbl_80204E30[3]; /* .rodata: caída de los puntos 1-3 de la cadena (0.4, 0.3, 0.2) */
extern const GXColor lbl_8027A9EC; /* 0x80808040 */
extern const GXColor lbl_8027A9F0; /* 0xFFFFFFFF */

void PSMTXMultVec(const f32* m, const void* src, void* dst);
void PSMTXIdentity(f32* m);
f32 PSVECMag(const void* v);
void dJointSetCharacterNoMotionDirection(gf32* d, gf32* s);   /* vecutil.c: d = s (3 floats) */
void fn_8007A788(gf32* d, gf32* a, gf32* b);                   /* d = a − b */
void fn_8007A7F4(gf32* d, gf32* a, f32 k);                     /* d = a · k */
void fn_8007A81C(gf32* d, gf32* a, gf32* b);                   /* d = a + b */
void fn_80021C8C(void* dst, void* src);                        /* camera.c: dst = src normalizado */
f32 fn_80062090(void);                                         /* stage.c: altura del suelo */
void* fn_8001D71C(s32 i);                                      /* camera.c: la cámara del juego */
void fn_800E3ED4(void* out, s32 ang, void* v);                 /* code_800d9434.c: out += v girado en y */
void fn_800EEC18(void* n);                                     /* code_800e657c.c: desenganchar n */
void fn_800EED0C(void* data, void* node, void* list);          /* code_800e657c.c: enganchar al final */
void fn_800E592C(void* tex, s32 img, s32 tlut, s32 map, s32 wrap);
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
void fog_disable(void);

void fn_8012718C(void* d, void* a, void* b, f32 t);
void fn_80129424(void* a, void* b, void* v, s32 x, s32 y);

#define W32(p, o)  (((gu32*)((u8*)(p) + (o)))->v)
#define S32(p, o)  (((gs32*)((u8*)(p) + (o)))->v)
#define F32(p, o)  (((gf32*)((u8*)(p) + (o)))->v)
#define B8(p, o)   (*((u8*)(p) + (o)))
#define PTR(p, o)  DP(u8, W32(p, o))
#define VEC(p, o)  ((gf32*)((u8*)(p) + (o)))
#define CPY3(d, s) (W32(d, 0x0) = W32(s, 0x0), W32(d, 0x4) = W32(s, 0x4), W32(d, 0x8) = W32(s, 0x8))   /* lfs/stfs */

/* o = v normalizado (o puede ser v): 1/|v| (fdivs) y tres fmuls con v como frA; con |v| == 0 (fcmpu: con NaN no),
 * v.x += 1e-5 y se vuelve a medir sin comprobar (el patrón en línea de las cuatro funciones) */
static void p1_norm(gf32* o, gf32* v) {
    f32 m = PSVECMag(v), k;

    if (lbl_8027A9F4.v == m) {
        v[0].v = PPC_FADDS(v[0].v, lbl_8027A9FC.v);
        m = PSVECMag(v);
    }
    k = PPC_FDIVS(lbl_8027A9F8.v, m);
    o[0].v = PPC_FMULS(v[0].v, k);
    o[1].v = PPC_FMULS(v[1].v, k);
    o[2].v = PPC_FMULS(v[2].v, k);
}

/* o = a × b (fmuls + fmsubs, como el asm) */
static void p1_cross(gf32* o, const gf32* a, const gf32* b) {
    f32 ax = a[0].v, ay = a[1].v, az = a[2].v, bx = b[0].v, by = b[1].v, bz = b[2].v;

    o[0].v = PPC_FMSUBS(ay, bz, PPC_FMULS(az, by));
    o[1].v = PPC_FMSUBS(az, bx, PPC_FMULS(ax, bz));
    o[2].v = PPC_FMSUBS(ax, by, PPC_FMULS(ay, bx));
}

/* punto de control de una curva: fijo (p) o el k-ésimo de +0x54 del elemento (k = −1: el último, a − 1), releídos
 * en cada vuelta como el asm */
typedef struct { gf32* p; s32 k; } P1Ctl;
#define P1_FIJO(q) ((P1Ctl){ (q), 0 })
#define P1_A(i)    ((P1Ctl){ NULL, (i) })

static gf32* p1_ctl(u8* w, u8* e, P1Ctl c) {
    s32 k;

    if (c.p != NULL) return c.p;
    k = c.k < 0 ? S32(w, 0x24) - 1 : c.k;
    return (gf32*)(PTR(e, 0x54) + (u32)k * 0xCu);
}

/* los m = W+0x28 puntos de +0x58 del elemento sobre la curva de Bézier de p0..p3 (cúbica, K = 3) o p0..p2 (cuadrática,
 * K = 2), t de 0 en pasos de 1/(m − 1) (fadds); el último, copia del final (pf). m y +0x58 se releen en cada vuelta */
static void p1_bez(u8* w, u8* e, s32 cub, P1Ctl c0, P1Ctl c1, P1Ctl c2, P1Ctl c3, gf32* pf) {
    gf32 a[3], b[3], c[3], d[3];
    f32 one = lbl_8027A9F8.v, t = lbl_8027A9F4.v, k = cub ? lbl_8027AA0C.v : lbl_8027AA08.v, dt, u, uu, tt;
    s32 j, n;

    dt = PPC_FDIVS(one, (f32)(S32(w, 0x28) - 1));
    for (j = 0;; j++) {
        n = S32(w, 0x28) - 1;
        if (j >= n) break;
        u = PPC_FSUBS(one, t);
        if (cub) {
            uu = PPC_FMULS(u, u);
            fn_8007A7F4(a, p1_ctl(w, e, c0), PPC_FMULS(u, uu));
            fn_8007A7F4(b, p1_ctl(w, e, c1), PPC_FMULS(t, PPC_FMULS(k, uu)));
            tt = PPC_FMULS(t, t);
            fn_8007A7F4(c, p1_ctl(w, e, c2), PPC_FMULS(PPC_FMULS(k, u), tt));
            fn_8007A7F4(d, p1_ctl(w, e, c3), PPC_FMULS(t, tt));
            fn_8007A81C(a, a, b);
            fn_8007A81C(c, c, d);
        } else {
            fn_8007A7F4(a, p1_ctl(w, e, c0), PPC_FMULS(u, u));
            fn_8007A7F4(b, p1_ctl(w, e, c1), PPC_FMULS(PPC_FMULS(k, u), t));
            fn_8007A7F4(c, p1_ctl(w, e, c2), PPC_FMULS(t, t));
            fn_8007A81C(a, a, b);
        }
        fn_8007A81C((gf32*)(PTR(e, 0x58) + (u32)j * 0xCu), a, c);
        t = PPC_FADDS(t, dt);
    }
    dJointSetCharacterNoMotionDirection((gf32*)(PTR(e, 0x58) + (u32)n * 0xCu), pf);
}

/* los a puntos de +0x54, un sitio hacia atrás (el i-ésimo = el i − 1, de a − 1 a 1) */
static void p1_shift(u8* w, u8* e) {
    s32 i;

    for (i = S32(w, 0x24) - 1; i > 0; i--)
        dJointSetCharacterNoMotionDirection((gf32*)(PTR(e, 0x54) + (u32)i * 0xCu),
                                            (gf32*)(PTR(e, 0x54) + (u32)(i - 1) * 0xCu));
}

/* mano (+0x34 por +0x3C) en h y destino (+0x38 por +0x48) en g */
static void p1_ends(u8* e, gf32* h, gf32* g) {
    PSMTXMultVec(DP(f32, W32(e, 0x34)), e + 0x3C, h);
    PSMTXMultVec(DP(f32, W32(e, 0x38)), e + 0x48, g);
}

/* estados 1, 6 y 8: el punto 0 a medio camino entre h y g, el último hacia el 0 con t = +0xD4 / a, y los de en medio
 * repartidos entre el último y el 0 (t = i/(a − 1)); con rot, antes de cada uno, el último += (0, 0, 0.1) girado por
 * −(c+0x1B0) si +0x24 & 8 */
static void p1_gather(u8* w, u8* e, gf32* h, gf32* g, s32 rot) {
    f32 dt, t;
    s32 a, i;
    u8* p;

    fn_8012718C(PTR(e, 0x54), h, g, lbl_8027AA10.v);
    a = S32(w, 0x24);
    p = PTR(e, 0x54) + (u32)(a - 1) * 0xCu;
    fn_8012718C(p, p, PTR(e, 0x54), PPC_FDIVS((f32)S32(e, 0xD4), (f32)a));
    dt = PPC_FDIVS(lbl_8027A9F8.v, (f32)(S32(w, 0x24) - 1));
    t = dt;
    for (i = 1; i < S32(w, 0x24) - 1; i++) {
        if (rot && (W32(e, 0x24) & 8)) {
            gf32 v[3];

            v[0].v = lbl_8027A9F4.v;
            v[1].v = lbl_8027A9F4.v;
            v[2].v = lbl_8027AA14.v;
            fn_800E3ED4(PTR(e, 0x54) + (u32)(S32(w, 0x24) - 1) * 0xCu, (s32)(0u - W32(PTR(w, 0xC), 0x1B0)), v);
        }
        fn_8012718C(PTR(e, 0x54) + (u32)i * 0xCu, PTR(e, 0x54) + (u32)(S32(w, 0x24) - 1) * 0xCu, PTR(e, 0x54), t);
        t = PPC_FADDS(t, dt);
    }
}

/* estados 2, 3 y 7: el punto 0 a medio camino entre h y g y o = punto 0 ± (punto 0 − último) (fn_8007A7F4 de la
 * dirección por |dif|; resta con sub), sin bajar del suelo */
static void p1_lay(u8* w, u8* e, gf32* h, gf32* g, gf32* o, s32 sub) {
    gf32 d[3], n[3], s[3];

    fn_8012718C(PTR(e, 0x54), h, g, lbl_8027AA10.v);
    fn_8007A788(d, (gf32*)PTR(e, 0x54), (gf32*)(PTR(e, 0x54) + (u32)(S32(w, 0x24) - 1) * 0xCu));
    fn_80021C8C(n, d);
    fn_8007A7F4(s, n, PSVECMag(d));
    if (sub)
        fn_8007A788(o, (gf32*)PTR(e, 0x54), s);
    else
        fn_8007A81C(o, (gf32*)PTR(e, 0x54), s);
    if (o[1].v < fn_80062090()) o[1].v = fn_80062090();
}

void fn_8012718C(void* d, void* a, void* b, f32 t) {
    gf32* o = (gf32*)d;
    gf32* x = (gf32*)a;
    gf32* y = (gf32*)b;
    f32 v;

    v = y[0].v;
    o[0].v = PPC_FMADDS(t, PPC_FSUBS(x[0].v, v), v);
    v = y[1].v;
    o[1].v = PPC_FMADDS(t, PPC_FSUBS(x[1].v, v), v);
    v = y[2].v;
    o[2].v = PPC_FMADDS(t, PPC_FSUBS(x[2].v, v), v);
}

s32 fn_80125C70(void* data) {
    u8* w = (u8*)data;
    s32 cnt = 0;
    u32 l;

    for (l = W32(w, 0x44);; l = W32(DP(u8, l), 0x8)) {
        u32 eo = W32(DP(u8, l), 0x0);
        gf32 h[3], g[3], s[3], q[3], o[3];
        u8* e;
        f32 t, u, uu;

        if (eo == 1) break;
        e = DP(u8, eo);
        switch (W32(e, 0x2C)) {
        case 0: {
            s32 a, qa, ha, i;
            f32 dt;

            W32(e, 0xD4) = W32(e, 0xD4) + 1;
            p1_ends(e, h, g);
            switch (W32(e, 0x28)) {   /* jumptable_802139B0 */
            case 0: case 2: case 7: case 10:
                t = PPC_FDIVS((f32)S32(e, 0xD4), (f32)S32(e, 0xD8));
                u = PPC_FSUBS(lbl_8027A9F8.v, t);
                fn_8007A7F4(s, h, PPC_FMULS(u, u));
                fn_8007A7F4(q, VEC(e, 0xAC), PPC_FMULS(PPC_FMULS(lbl_8027AA08.v, u), t));
                fn_8007A7F4(o, g, PPC_FMULS(t, t));
                fn_8007A81C(s, s, q);
                fn_8007A81C(VEC(e, 0x98), s, o);
                break;
            case 1: case 3: case 8: {
                gf32 r[3];

                t = PPC_FDIVS((f32)S32(e, 0xD4), (f32)S32(e, 0xD8));
                u = PPC_FSUBS(lbl_8027A9F8.v, t);
                uu = PPC_FMULS(u, u);
                fn_8007A7F4(s, h, PPC_FMULS(u, uu));
                fn_8007A7F4(q, VEC(e, 0xAC), PPC_FMULS(t, PPC_FMULS(lbl_8027AA0C.v, uu)));
                uu = PPC_FMULS(t, t);
                fn_8007A7F4(o, VEC(e, 0xB8), PPC_FMULS(PPC_FMULS(lbl_8027AA0C.v, u), uu));
                fn_8007A7F4(r, g, PPC_FMULS(t, uu));
                fn_8007A81C(s, s, q);
                fn_8007A81C(o, o, r);
                fn_8007A81C(VEC(e, 0x98), s, o);
                break;
            }
            default:
                break;
            }
            p1_shift(w, e);
            dJointSetCharacterNoMotionDirection((gf32*)PTR(e, 0x54), VEC(e, 0x98));
            a = S32(w, 0x24);
            if (a < 4) {
                qa = 0;
                ha = 1;
            } else {
                qa = a / 4;              /* srawi + addze */
                ha = (a - 1) - qa;
            }
            p1_bez(w, e, 1, P1_FIJO(h), P1_A(ha), P1_A(qa), P1_A(0), VEC(e, 0x98));
            if (S32(e, 0xD4) >= S32(e, 0xD8)) {
                dJointSetCharacterNoMotionDirection(s, (gf32*)(PTR(e, 0x54) + (u32)(ha - qa / 2) * 0xCu));
                fn_8012718C(q, h, g, lbl_8027AA10.v);
                dt = PPC_FDIVS(lbl_8027A9F8.v, (f32)(S32(w, 0x24) - 1));
                t = lbl_8027A9F4.v;
                for (i = 0;; i++) {
                    a = S32(w, 0x24) - 1;
                    if (i >= a) break;
                    fn_8012718C(PTR(e, 0x54) + (u32)i * 0xCu, s, q, t);
                    t = PPC_FADDS(t, dt);
                }
                dJointSetCharacterNoMotionDirection((gf32*)(PTR(e, 0x54) + (u32)a * 0xCu), s);
                W32(e, 0xD4) = W32(w, 0x24) - 1;
                W32(e, 0x2C) = (S32(e, 0x28) != 0xA) ? 1 : 6;
            }
            cnt++;
            break;
        }
        case 1: {
            s32 i;
            u32 d;

            p1_ends(e, h, g);
            p1_gather(w, e, h, g, 0);
            p1_bez(w, e, 0, P1_FIJO(h), P1_A(-1), P1_FIJO(g), P1_FIJO(NULL), g);
            d = W32(e, 0xD4) - 1u;   /* subic.: el signo del resultado */
            W32(e, 0xD4) = d;
            if ((s32)d <= 0) {
                for (i = 1; i < S32(w, 0x24); i++)
                    dJointSetCharacterNoMotionDirection((gf32*)(PTR(e, 0x54) + (u32)i * 0xCu), (gf32*)PTR(e, 0x54));
                W32(e, 0x2C) = 2;
            }
            cnt++;
            break;
        }
        case 2:
            p1_shift(w, e);
            p1_ends(e, h, g);
            p1_lay(w, e, h, g, o, 0);
            p1_bez(w, e, 0, P1_FIJO(h), P1_FIJO(o), P1_FIJO(g), P1_FIJO(NULL), g);
            cnt++;
            break;
        case 3:
            p1_shift(w, e);
            p1_ends(e, h, g);
            p1_lay(w, e, h, g, o, 0);
            switch ((s32)(W32(e, 0xC4) + (W32(e, 0xC8) << 1))) {
            case 1:
                p1_bez(w, e, 1, P1_FIJO(h), P1_FIJO(VEC(e, 0x5C)), P1_FIJO(o), P1_FIJO(g), g);
                break;
            case 2:
                p1_bez(w, e, 1, P1_FIJO(h), P1_FIJO(o), P1_FIJO(VEC(e, 0x68)), P1_FIJO(g), g);
                break;
            case 3:
                p1_bez(w, e, 1, P1_FIJO(h), P1_FIJO(VEC(e, 0x5C)), P1_FIJO(VEC(e, 0x68)), P1_FIJO(g), g);
                break;
            default:
                break;
            }
            cnt++;
            break;
        case 4: {
            f32 zero = lbl_8027A9F4.v;
            s32 k;

            PSMTXMultVec(DP(f32, W32(e, 0x34)), e + 0x3C, e + 0x5C);
            for (k = 1; k < 4; k++) {
                u8* pk = e + 0x5C + (u32)k * 0xCu;
                f32 f;

                F32(pk, 0x4) = PPC_FSUBS(F32(pk, 0x4), lbl_80204E30[k - 1].v);
                if (F32(pk, 0x4) < fn_80062090()) F32(pk, 0x4) = fn_80062090();
                fn_8007A788(s, (gf32*)(pk - 0xC), (gf32*)pk);
                f = PPC_FSUBS(PSVECMag(s), F32(e, 0x8C + (u32)(k - 1) * 4u));
                if (f > zero) {
                    fn_80021C8C(q, s);
                    fn_8007A7F4(o, q, f);
                    fn_8007A81C((gf32*)pk, (gf32*)pk, o);
                }
            }
            p1_bez(w, e, 1, P1_FIJO(VEC(e, 0x5C)), P1_FIJO(VEC(e, 0x68)), P1_FIJO(VEC(e, 0x74)), P1_FIJO(VEC(e, 0x80)),
                   VEC(e, 0x80));
            cnt++;
            break;
        }
        case 5: {
            u32 c = W32(e, 0xCC) - 1u;

            W32(e, 0xCC) = c;
            if ((s32)c < 3) {
                fn_800EEC18(e + 0xC);
                fn_800EED0C(e, e + 0x18, w + 0x48);
            }
            cnt++;
            break;
        }
        case 6:
            p1_ends(e, h, g);
            p1_gather(w, e, h, g, 1);
            p1_bez(w, e, 0, P1_FIJO(h), P1_A(-1), P1_FIJO(g), P1_FIJO(NULL), g);
            cnt++;
            break;
        case 7:
            p1_shift(w, e);
            p1_ends(e, h, g);
            p1_lay(w, e, h, g, o, (W32(e, 0x24) & 4) != 0);
            p1_bez(w, e, 0, P1_FIJO(h), P1_FIJO(o), P1_FIJO(g), P1_FIJO(NULL), g);
            cnt++;
            break;
        case 8: {
            u32 c = W32(e, 0xCC) - 1u;

            W32(e, 0xCC) = c;
            if ((s32)c < 3) {
                fn_800EEC18(e + 0xC);
                fn_800EED0C(e, e + 0x18, w + 0x48);
            } else {
                p1_ends(e, h, g);
                p1_gather(w, e, h, g, 1);
                p1_bez(w, e, 0, P1_FIJO(h), P1_A(-1), P1_FIJO(g), P1_FIJO(NULL), g);
            }
            cnt++;
            break;
        }
        default:
            break;
        }
    }
    return cnt;
}

/* la cadena de 4 puntos del elemento en estado 2 (mano +0x5C y destino +0x80 ya puestos) y sus longitudes */
static void p1_chain(u8* w, u8* e) {
    gf32 v[3], s[3];
    f32 m, f4;
    u8* p = PTR(e, 0x54);
    u8* z = p + (u32)(S32(w, 0x24) - 1) * 0xCu;

    v[0].v = PPC_FSUBS(F32(p, 0x0), F32(z, 0x0));
    v[1].v = PPC_FSUBS(F32(p, 0x4), F32(z, 0x4));
    v[2].v = PPC_FSUBS(F32(p, 0x8), F32(z, 0x8));
    p1_norm(s, v);
    m = PSVECMag(v);
    s[0].v = PPC_FMULS(s[0].v, m);
    s[1].v = PPC_FMULS(s[1].v, m);
    s[2].v = PPC_FMULS(s[2].v, m);
    p = PTR(e, 0x54);
    v[0].v = PPC_FADDS(F32(p, 0x0), s[0].v);
    v[1].v = PPC_FADDS(F32(p, 0x4), s[1].v);
    v[2].v = PPC_FADDS(F32(p, 0x8), s[2].v);
    if (v[1].v < fn_80062090()) v[1].v = fn_80062090();
    CPY3(e + 0x74, v);
    f4 = lbl_8027AA10.v;
    v[0].v = PPC_FMADDS(f4, PPC_FSUBS(F32(e, 0x5C), F32(e, 0x74)), F32(e, 0x74));
    s[0].v = PPC_FSUBS(F32(e, 0x5C), v[0].v);
    v[1].v = PPC_FMADDS(f4, PPC_FSUBS(F32(e, 0x60), F32(e, 0x78)), F32(e, 0x78));
    s[1].v = PPC_FSUBS(F32(e, 0x60), v[1].v);
    v[2].v = PPC_FMADDS(f4, PPC_FSUBS(F32(e, 0x64), F32(e, 0x7C)), F32(e, 0x7C));
    s[2].v = PPC_FSUBS(F32(e, 0x64), v[2].v);
    m = PSVECMag(s);
    if ((f64)m > lbl_8027AA20.v) {
        f32 k5 = lbl_8027AA28.v;

        v[0].v = PPC_FSUBS(F32(e, 0x74), F32(e, 0x5C));
        v[1].v = PPC_FSUBS(F32(e, 0x78), F32(e, 0x60));
        v[2].v = PPC_FSUBS(F32(e, 0x7C), F32(e, 0x64));
        p1_norm(v, v);
        s[0].v = PPC_FMULS(v[0].v, k5);
        s[1].v = PPC_FMULS(v[1].v, k5);
        s[2].v = PPC_FMULS(v[2].v, k5);
        F32(e, 0x68) = PPC_FADDS(F32(e, 0x5C), s[0].v);
        F32(e, 0x6C) = PPC_FADDS(F32(e, 0x60), s[1].v);
        F32(e, 0x70) = PPC_FADDS(F32(e, 0x64), s[2].v);
        F32(e, 0x8C) = k5;
    } else {
        CPY3(e + 0x68, v);
        F32(e, 0x8C) = m;
    }
    v[0].v = PPC_FSUBS(F32(e, 0x68), F32(e, 0x74));
    v[1].v = PPC_FSUBS(F32(e, 0x6C), F32(e, 0x78));
    v[2].v = PPC_FSUBS(F32(e, 0x70), F32(e, 0x7C));
    F32(e, 0x90) = PSVECMag(v);
    v[0].v = PPC_FSUBS(F32(e, 0x74), F32(e, 0x80));
    v[1].v = PPC_FSUBS(F32(e, 0x78), F32(e, 0x84));
    v[2].v = PPC_FSUBS(F32(e, 0x7C), F32(e, 0x88));
    F32(e, 0x94) = PSVECMag(v);
    W32(e, 0x2C) = 4;
}

void fn_801273F0(void* data, s32 k) {
    u8* w = (u8*)data;
    u32 l;

    if (k != 0 && k != 1) return;
    for (l = W32(w, 0x44);; l = W32(DP(u8, l), 0x8)) {
        u32 eo = W32(DP(u8, l), 0x0);
        u8* e;

        if (eo == 1) break;
        e = DP(u8, eo);
        if (S32(e, 0x2C) != 2) continue;
        if (k == 0) {
            u32 m = W32(e, 0x38), x = W32(e, 0x48), y = W32(e, 0x4C), z = W32(e, 0x50);

            W32(e, 0x38) = W32(e, 0x34);
            W32(e, 0x34) = m;
            W32(e, 0x48) = W32(e, 0x3C);
            W32(e, 0x4C) = W32(e, 0x40);
            W32(e, 0x50) = W32(e, 0x44);
            W32(e, 0x3C) = x;
            W32(e, 0x40) = y;
            W32(e, 0x44) = z;
        }
        PSMTXMultVec(DP(f32, W32(e, 0x34)), e + 0x3C, e + 0x5C);
        PSMTXMultVec(DP(f32, W32(e, 0x38)), e + 0x48, e + 0x80);
        p1_chain(w, e);
    }
    if (k == 1) W32(w, 0x10) = 0;
}

void fn_80127C08(void* data, void* pp) {
    u8* w = (u8*)data;
    u8* p = (u8*)pp;
    u8 *c, *cam, *ca, *cb, *q;
    gf32 v[3], d[3], n[3], h[3], g[3];
    u32 l;
    s32 i, j;

    c = PTR(w, 0xC);
    cam = (u8*)fn_8001D71C(0);
    ca = PTR(cam, 0x24);
    cb = PTR(cam, 0x28);
    v[0].v = PPC_FSUBS(F32(ca, 0xC), F32(cb, 0xC));
    v[1].v = PPC_FSUBS(F32(ca, 0x10), F32(cb, 0x10));
    v[2].v = PPC_FSUBS(F32(ca, 0x14), F32(cb, 0x14));
    p1_norm(d, v);
    if (S32(c, 0x878) != 0 ? !(W32(PTR(c, 0x114), 0x0) & 4) : (W32(PTR(c, 0x114), 0x0) & 4) != 0) {
        d[0].v = -d[0].v;   /* fneg */
        d[1].v = -d[1].v;
        d[2].v = -d[2].v;
    }
    l = W32(w, 0x50);
    q = p;
    for (i = 0;;) {
        u32 eo = W32(DP(u8, l), 0x0);
        u32 xm, xa;
        s32 ty, b;
        u8 *e, *x;

        if (eo == 1) break;
        e = DP(u8, eo);
        ty = S32(q, 0x4);
        if (ty < 0) goto sig;
        if (ty < 2) {
            W32(w, 0x10) = W32(c, 0x40);
        } else if (ty < 4) {
            W32(w, 0x10) = W32(c, 0x954);
        } else if (ty == 7 || ty == 8 || ty == 0xA) {
            x = PTR(w, 0xC);
            goto ok;
        } else {
            goto sig;
        }
        if (W32(w, 0x10) == 0) goto sig;
        x = PTR(w, 0x10);
    ok:
        xm = W32(x, 0x110);
        xa = W32(x, 0x114);
        b = S32(q, 0x4);
        if ((u32)b > 0xA) goto sig;
        switch (b) {   /* jumptable_80213A00: 0/2/7/10 → A, 1/3/8 → B, el resto fuera */
        case 0: case 2: case 7: case 10: b = 0; break;
        case 1: case 3: case 8: b = 1; break;
        default: goto sig;
        }
        W32(e, 0x2C) = 0;
        W32(e, 0x28) = W32(q, 0x4);
        W32(e, 0x24) = W32(q, 0x8);
        W32(e, 0xD4) = 0;
        W32(e, 0xD8) = W32(q, 0xC);
        F32(e, 0xD0) = PPC_FRSP((lbl_8027AA30.v * (f64)F32(q, 0x10)) * lbl_8027AA38.v);
        B8(e, 0x121) = B8(q, 0x14);
        B8(e, 0x122) = B8(q, 0x15);
        B8(e, 0x123) = B8(q, 0x16);
        B8(e, 0x124) = B8(q, 0x17);
        W32(e, 0x128) = (u32)-1;
        W32(e, 0x34) = GA_RAW(fn_80114B0C(DP(void, W32(c, 0x114)), DP(void, W32(c, 0x110)), S32(q, 0x18), -1));
        W32(e, 0x38) = GA_RAW(fn_80114B0C(DP(void, xa), DP(void, xm), S32(q, 0x1C), -1));
        F32(e, 0xA4) = PPC_FRSP(lbl_8027AA30.v * (f64)F32(q, 0x20));
        F32(e, 0xA8) = PPC_FRSP(lbl_8027AA30.v * (f64)F32(q, 0x24));
        F32(e, 0x12C) = lbl_8027A9F8.v;
        W32(e, 0xCC) = W32(w, 0x28);
        W32(e, 0xC8) = 0;
        W32(e, 0xC4) = 0;
        PSMTXMultVec(DP(f32, W32(e, 0x34)), e + 0x3C, h);
        PSMTXMultVec(DP(f32, W32(e, 0x38)), e + 0x48, g);
        for (j = 0; j < S32(w, 0x24); j++)
            CPY3(PTR(e, 0x54) + (u32)j * 0xCu, h);
        v[0].v = PPC_FSUBS(g[0].v, h[0].v);
        v[1].v = PPC_FSUBS(g[1].v, h[1].v);
        v[2].v = PPC_FSUBS(g[2].v, h[2].v);
        p1_norm(v, v);
        p1_cross(n, v, d);
        p1_norm(n, n);
        {
            f32 k0 = b ? lbl_8027AA40.v : lbl_8027AA10.v, s;

            /* +0xAC: el punto k0 del segmento g→h, −+0xA4 por la normal y +0xA8 por el eje */
            F32(e, 0xAC) = PPC_FMADDS(k0, PPC_FSUBS(h[0].v, g[0].v), g[0].v);
            F32(e, 0xB0) = PPC_FMADDS(k0, PPC_FSUBS(h[1].v, g[1].v), g[1].v);
            F32(e, 0xB4) = PPC_FMADDS(k0, PPC_FSUBS(h[2].v, g[2].v), g[2].v);
            s = -F32(e, 0xA4);
            F32(e, 0xAC) = PPC_FADDS(F32(e, 0xAC), PPC_FMULS(n[0].v, s));
            F32(e, 0xB0) = PPC_FADDS(F32(e, 0xB0), PPC_FMULS(n[1].v, s));
            F32(e, 0xB4) = PPC_FADDS(F32(e, 0xB4), PPC_FMULS(n[2].v, s));
            s = F32(e, 0xA8);
            F32(e, 0xAC) = PPC_FADDS(F32(e, 0xAC), PPC_FMULS(d[0].v, s));
            F32(e, 0xB0) = PPC_FADDS(F32(e, 0xB0), PPC_FMULS(d[1].v, s));
            F32(e, 0xB4) = PPC_FADDS(F32(e, 0xB4), PPC_FMULS(d[2].v, s));
            if (b) {
                /* +0xB8: el punto 0.66, al revés: +0xA4 por la normal y −+0xA8 por el eje */
                f32 k1 = lbl_8027AA44.v;

                F32(e, 0xB8) = PPC_FMADDS(k1, PPC_FSUBS(h[0].v, g[0].v), g[0].v);
                F32(e, 0xBC) = PPC_FMADDS(k1, PPC_FSUBS(h[1].v, g[1].v), g[1].v);
                F32(e, 0xC0) = PPC_FMADDS(k1, PPC_FSUBS(h[2].v, g[2].v), g[2].v);
                s = F32(e, 0xA4);
                F32(e, 0xB8) = PPC_FADDS(F32(e, 0xB8), PPC_FMULS(n[0].v, s));
                F32(e, 0xBC) = PPC_FADDS(F32(e, 0xBC), PPC_FMULS(n[1].v, s));
                F32(e, 0xC0) = PPC_FADDS(F32(e, 0xC0), PPC_FMULS(n[2].v, s));
                s = -F32(e, 0xA8);
                F32(e, 0xB8) = PPC_FADDS(F32(e, 0xB8), PPC_FMULS(d[0].v, s));
                F32(e, 0xBC) = PPC_FADDS(F32(e, 0xBC), PPC_FMULS(d[1].v, s));
                F32(e, 0xC0) = PPC_FADDS(F32(e, 0xC0), PPC_FMULS(d[2].v, s));
            }
        }
        /* de la lista libre (nodo +0x18) a la de activos (nodo +0xC, detrás del centinela W+0x3C) */
        {
            u32 pv = W32(e, 0x1C), nx = W32(e, 0x20);

            W32(DP(u8, pv), 0x8) = nx;
            W32(DP(u8, nx), 0x4) = pv;
        }
        e65c_push(w, 0x3C, e + 0xC, e);
    sig:
        i++;
        q += 0x24;
        if (i >= S32(p, 0x0)) break;
        l = W32(DP(u8, l), 0x8);
    }
}

/* RKO (28/10/26 18:28) — T5.75 (P1): el dibujo */
static void p1_fifo_f32(f32 v) { gxfifo_f32(v); }
static void p1_fifo_u8(u8 v) { gxfifo_u8(v); }

static void p1_vtx(u8* e, f32 x, f32 y, f32 z, u8 al, u8 uv) {
    p1_fifo_f32(x);
    p1_fifo_f32(y);
    p1_fifo_f32(z);
    p1_fifo_u8(B8(e, 0x121));
    p1_fifo_u8(B8(e, 0x122));
    p1_fifo_u8(B8(e, 0x123));
    p1_fifo_u8(al);
    p1_fifo_u8(uv);
}

/* normal del segmento k → k + 1 de +0x58 respecto al eje d de la cámara (las dos normalizadas) */
static void p1_snorm(u8* e, s32 k, const gf32* d, gf32* n) {
    gf32 t[3], c[3];
    u8* p = PTR(e, 0x58);
    u8* a = p + (u32)k * 0xCu;
    u8* b = p + (u32)(k + 1) * 0xCu;

    t[0].v = PPC_FSUBS(F32(b, 0x0), F32(a, 0x0));
    t[1].v = PPC_FSUBS(F32(b, 0x4), F32(a, 0x4));
    t[2].v = PPC_FSUBS(F32(b, 0x8), F32(a, 0x8));
    p1_norm(t, t);
    p1_cross(c, t, d);
    p1_norm(n, c);
}

/* el cuadro A, C, D, B (uv 0-3) con C/D = punto k + 1 ± n·anchura; después A = C y B = D */
static void p1_quad(u8* e, s32 k, const gf32* n, gf32* A, gf32* B, u8 al) {
    f32 wd = F32(e, 0xD0), nw = -wd;
    u8* q = PTR(e, 0x58) + (u32)(k + 1) * 0xCu;
    f32 cx = PPC_FADDS(F32(q, 0x0), PPC_FMULS(n[0].v, wd));
    f32 cy = PPC_FADDS(F32(q, 0x4), PPC_FMULS(n[1].v, wd));
    f32 cz = PPC_FADDS(F32(q, 0x8), PPC_FMULS(n[2].v, wd));
    f32 dx = PPC_FADDS(F32(q, 0x0), PPC_FMULS(n[0].v, nw));
    f32 dy = PPC_FADDS(F32(q, 0x4), PPC_FMULS(n[1].v, nw));
    f32 dz = PPC_FADDS(F32(q, 0x8), PPC_FMULS(n[2].v, nw));

    p1_vtx(e, A[0].v, A[1].v, A[2].v, al, 0);
    p1_vtx(e, cx, cy, cz, al, 1);
    p1_vtx(e, dx, dy, dz, al, 2);
    p1_vtx(e, B[0].v, B[1].v, B[2].v, al, 3);
    A[0].v = cx;
    A[1].v = cy;
    A[2].v = cz;
    B[0].v = dx;
    B[1].v = dy;
    B[2].v = dz;
}

void fn_80124F04(void* cobj, void* wp) {
    u8* w = (u8*)wp;
    u8* ca = PTR(cobj, 0x24);
    u8* cb = PTR(cobj, 0x28);
    gf32 v[3], d[3];
    u32 l;

    v[0].v = PPC_FSUBS(F32(ca, 0xC), F32(cb, 0xC));
    v[1].v = PPC_FSUBS(F32(ca, 0x10), F32(cb, 0x10));
    v[2].v = PPC_FSUBS(F32(ca, 0x14), F32(cb, 0x14));
    p1_norm(d, v);
    for (l = W32(w, 0x44);; l = W32(DP(u8, l), 0x8)) {
        u32 eo = W32(DP(u8, l), 0x0);
        gf32 n[3], A[3], B[3];
        f32 wd, nw;
        u8 *e, *p;
        u8 al;
        s32 k;

        if (eo == 1) break;
        e = DP(u8, eo);
        GXSetTevOrder(0, 0, 1, 4);
        GXBegin(0x80, 0, (u16)((W32(e, 0xCC) - 2u) << 2));
        p1_snorm(e, 0, d, n);
        wd = F32(e, 0xD0);
        nw = -wd;
        p = PTR(e, 0x58);
        A[0].v = PPC_FADDS(F32(p, 0x0), PPC_FMULS(n[0].v, wd));
        A[1].v = PPC_FADDS(F32(p, 0x4), PPC_FMULS(n[1].v, wd));
        A[2].v = PPC_FADDS(F32(p, 0x8), PPC_FMULS(n[2].v, wd));
        B[0].v = PPC_FADDS(F32(p, 0x0), PPC_FMULS(n[0].v, nw));
        B[1].v = PPC_FADDS(F32(p, 0x4), PPC_FMULS(n[1].v, nw));
        B[2].v = PPC_FADDS(F32(p, 0x8), PPC_FMULS(n[2].v, nw));
        al = (u8)PPC_FCTIWZ(PPC_FMULS((f32)B8(e, 0x124), F32(e, 0x12C)));   /* byte bajo de fctiwz */
        for (k = 0; k < S32(e, 0xCC) - 2; k++) {
            p1_snorm(e, k, d, n);
            p1_quad(e, k, n, A, B, al);
        }
        GXSetTevOrder(0, 0, 0, 4);
        GXBegin(0x80, 0, 4);
        p1_snorm(e, k, d, n);
        p1_quad(e, k, n, A, B, al);
    }
}

/* estado de GX de la estela: un canal de color con ambiente 0x80808040 y material blanco, mezcla 1/4/5, textura de
 * W+0x14 → +0x4 (dos veces: imagen 0 y, con mapa 1, la 1), TEV modulado, matriz de textura identidad, matriz de vista
 * de la cámara, sin culling ni niebla */
void fn_8012592C(void* cobj, void* wp) {
    u8* w = (u8*)wp;
    gf32 m[12];

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 1, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 0, 2, 2);
    GXSetChanAmbColor(4, lbl_8027A9EC);
    GXSetChanMatColor(4, lbl_8027A9F0);
    GXSetZMode(1, 1, 0);
    GXSetBlendMode(1, 4, 5, 0);
    fn_800E592C(DP(void, W32(PTR(w, 0x14), 0x4)), 0, 0, 0, 0);
    fn_800E592C(DP(void, W32(PTR(w, 0x14), 0x4)), 1, 0, 1, 0);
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

void fn_80129424(void* a, void* b, void* v, s32 x, s32 y) {
    u8* g = lbl_8022342C;
    u32 h;

    W32(g, 0x860) = GADDR(a);
    W32(g, 0x864) = GADDR(b);
    W32(g, 0xAE0) = W32(v, 0x0);
    W32(g, 0xAE4) = W32(v, 0x4);
    W32(g, 0xAE8) = W32(v, 0x8);
    if (W32(PTR(a, 0x114), 0x0) & 4)
        h = 0u - (W32(a, 0x1B0) + ((u32)x << 4));
    else
        h = ((u32)x << 4) - W32(a, 0x1B0);
    F32(g, 0xAF8) = lbl_8027AA5C.v;
    F32(g, 0xAF0) = PPC_FMULS(lbl_8027AA58.v, (f32)(s32)(((u32)y << 4) - 0x4000u));
    F32(g, 0x460) = lbl_8027AA60.v;
    F32(g, 0xAF4) = PPC_FMULS(lbl_8027AA58.v, (f32)(s32)h);
    S32(g, 0x58) = 4;
    W32(g, 0x54) = W32(a, 0x4) + 1;
    TskSendMsgTOT(0x10, 0x800, 1);
}
#undef W32
#undef S32
#undef F32
#undef B8
#undef PTR
#undef VEC
#undef CPY3
#undef P1_FIJO
#undef P1_A
#pragma GCC diagnostic pop
#endif
