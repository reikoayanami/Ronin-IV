/* RKO (27/09/26 13:03) — T5.28: trozo de game/model.c (0x8006682C-0x8006C0E8, G4NJDA; nombre propio): matrices de los huecos de animación de los modelos (parámetros del hueco → matriz), el gestor de 8 listas y el pool de nodos de huesos dinámicos (lbl_80228F28; la de +0xA8 es la de los modelos) y el resto del bloque de modelos. En el DOL, sus 65 funciones con el asm original; en el port, C de lo que el juego alcanza. */
#include "game/model.h"
#include "game/slib.h"
#include "sysdolphin/jobj.h"

struct DynList;
EXTERN_C_BEGIN
void fn_8006682C(HSD_JObj* jobj, ModelSlot* slot, f32* mtx);
void fn_80066974(f32* m, f32* q, HSD_Vec3* s, HSD_Vec3* t);
void fn_800680E0(struct DynList* l, int n);
u8* fn_80067FBC(int n, struct DynList* l);
u8* fn_80067E94(int n, struct DynList* l);
void fn_80067A88(u8* node, struct DynList* l);
void fn_80067C50(u8* node, int mode);
void fn_80067D14(u8* node, struct DynList* l);
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_CObjGetFlags();
void HSD_CObjGetInvViewingMtxPtr();
void HSD_FogLoadDesc();
void HSD_FogSet();
void HSD_JObjRemoveAll();
void HSD_LObjAddAnimAll();
void HSD_LObjAddCurrent();
void HSD_LObjAlloc();
void HSD_LObjAnimAll();
void HSD_LObjClearFlags();
void HSD_LObjGetPosition();
void HSD_LObjLoadDesc();
void HSD_LObjReqAnimByFlags();
void HSD_LObjSetColor();
void HSD_LObjSetDistAttn();
void HSD_LObjSetFlags();
void HSD_LObjSetInterest();
void HSD_LObjSetPosition();
void HSD_LObjSetSpot();
void HSD_LObjSetupInit();
void HSD_MtxSRT();
void MATH_vec_euler_rotation();
void PSMTXConcat();
void PSMTXInverse();
void PSMTXMultVec();
void PSMTXMultVecSR();
void PSVECDistance();
void PSVECMag();
void PSVECSquareMag();
void SLIB_M_Free__FUlPv();
void fn_80062090();
void fn_80065FD0();
void fn_8006C0E8();
void fn_8006C474();
void fn_8006C4D4();
void fn_80070F08();
void fn_8007BE44();
void fn_8007BE7C();
void fn_8007C40C();
void fn_80087EEC();
void fn_80088390();
void fn_801D7E68();
void fn_801D8E20();
extern u8 lbl_802013A0[];
extern u8 lbl_802013B8[];
extern u8 lbl_802013C4[];
extern u8 lbl_802013D0[];
extern u8 lbl_802013DC[];
extern u8 lbl_80222BA8[];
extern u8 lbl_802233A8[];
extern u8 lbl_8022342C[];
extern u8 lbl_80228ED0[];
extern u8 lbl_80228FE8[];
extern u8 lbl_8027703C[4];
extern u8 lbl_802770D8[8];
extern u8 lbl_80277A80[4];
extern u8 lbl_80277A9C[4];
extern u8 lbl_80277AA4[4];
extern const gf32 lbl_80278EF0;
extern const gf32 lbl_80278EF4;
extern const gf64 lbl_80278F08;
extern const gf64 lbl_80278F10;
extern const gf32 lbl_80278F18;
extern const gf64 lbl_80278F20;
extern const gf32 lbl_80278F28;
extern const gf32 lbl_80278F2C;
extern const gf32 lbl_80278F30;
extern const gf32 lbl_80278F34;
extern const gf32 lbl_80278F38;
extern const gf32 lbl_80278F3C;
extern const gf64 lbl_80278F40;
extern const gf64 lbl_80278F48;
extern const gf64 lbl_80278F50;
extern const gf32 lbl_80278F58;
extern const gf32 lbl_80278F5C;
extern const gf32 lbl_80278F60;
extern const gf32 lbl_80278F64;
extern const gf64 lbl_80278F68;
extern const gf32 lbl_80278F70;
extern const gf32 lbl_80278F74;
extern const gf32 lbl_80278F78;
extern const gf32 lbl_80278F7C;
extern const gf32 lbl_80278F80;
extern const gf32 lbl_80278F84;
extern const gf64 lbl_80278F88;
void fn_80066C60();
void fn_80066E94();
void fn_80066EA0();
void fog_disable();
void fn_80066ECC();
void fn_80066F10();
void fn_80066F6C();
void fn_80066FC4();
void fn_80066FCC();
void fn_80067034();
void fn_80067098();
void fn_80067218();
void fn_8006733C();
void fn_80067444();
void fn_800675D8();
void fn_8006764C();
void fn_800676DC();
void fn_80067AB8();
void fn_80067B10();
void fn_80067B98();
void fn_80067D6C();
void fn_800681F4();
void fn_80068678();
void fn_800688B0();
void call_zz_80068bc8_();
void fn_80068BC8();
void fn_80068D00();
void fn_80069490();
void fn_80069D00();
void fn_8006A104();
void fn_8006A48C();
void fn_8006AC80();
void fn_8006AE58();
void fn_8006B114();
void fn_8006B40C();
void fn_8006B4C4();
void fn_8006B5AC();
void fn_8006B6B0();
void fn_8006B6E4();
void fn_8006B730();
void fn_8006B7A0();
void fn_8006B86C();
void fn_8006B900();
void fn_8006B980();
void fn_8006B9D4();
void fn_8006BA90();
void fn_8006BB4C();
void fn_8006BBF0();
void fn_8006BC48();
void fn_8006BC90();
void fn_8006BC98();
void fn_8006BD94();
void fn_8006BE8C();
void fn_8006BF00();
void fn_8006BF90();
void fn_8006BFC4();
void fn_8006C028();

asm void fn_8006682C(HSD_JObj* jobj, ModelSlot* slot, f32* mtx) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r3, 0x0(r4)
    rlwinm. r0, r3, 0, 30, 30
    bne lbl_800668B8
    rlwinm. r0, r3, 0, 29, 29
    bne lbl_80066870
    addi r3, r30, 0x34
    addi r4, r30, 0x24
    bl MATH_vec_euler_rotation
lbl_80066870:
    lfs f0, 0x34(r30)
    stfs f0, 0x1c(r29)
    lfs f0, 0x38(r30)
    stfs f0, 0x20(r29)
    lfs f0, 0x3c(r30)
    stfs f0, 0x24(r29)
    lfs f0, 0x14(r30)
    stfs f0, 0x2c(r29)
    lfs f0, 0x18(r30)
    stfs f0, 0x30(r29)
    lfs f0, 0x1c(r30)
    stfs f0, 0x34(r29)
    lfs f0, 0x4(r30)
    stfs f0, 0x38(r29)
    lfs f0, 0x8(r30)
    stfs f0, 0x3c(r29)
    lfs f0, 0xc(r30)
    stfs f0, 0x40(r29)
lbl_800668B8:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 29, 30
    bne lbl_80066910
    lwz r4, 0xc(r29)
    li r3, 0x0
    cmplwi r4, 0x0
    beq lbl_800668E4
    lwz r0, 0x74(r4)
    cmplwi r0, 0x0
    beq lbl_800668E4
    li r3, 0x1
lbl_800668E4:
    cmpwi r3, 0x0
    beq lbl_800668F4
    lwz r7, 0x74(r4)
    b lbl_800668F8
lbl_800668F4:
    li r7, 0x0
lbl_800668F8:
    mr r3, r31
    addi r4, r30, 0x24
    addi r5, r29, 0x2c
    addi r6, r29, 0x38
    bl fn_80066974
    b lbl_80066958
lbl_80066910:
    lwz r4, 0xc(r29)
    li r3, 0x0
    cmplwi r4, 0x0
    beq lbl_80066930
    lwz r0, 0x74(r4)
    cmplwi r0, 0x0
    beq lbl_80066930
    li r3, 0x1
lbl_80066930:
    cmpwi r3, 0x0
    beq lbl_80066940
    lwz r7, 0x74(r4)
    b lbl_80066944
lbl_80066940:
    li r7, 0x0
lbl_80066944:
    mr r3, r31
    addi r4, r29, 0x2c
    addi r5, r29, 0x1c
    addi r6, r29, 0x38
    bl HSD_MtxSRT
lbl_80066958:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80066974(f32* m, f32* q, HSD_Vec3* s, HSD_Vec3* t) {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stw r31, 0x5c(r1)
    mr r31, r6
    stw r30, 0x58(r1)
    mr r30, r5
    stw r29, 0x54(r1)
    mr r29, r3
    lfs f1, 0x0(r4)
    lfs f0, 0x4(r4)
    fmuls f2, f1, f1
    lfs f3, 0x8(r4)
    fmuls f1, f0, f0
    lfs f0, lbl_80278EF0(r2)
    fmuls f3, f3, f3
    fadds f1, f2, f1
    fadds f4, f3, f1
    fcmpo cr0, f4, f0
    ble lbl_80066A10
    frsqrte f1, f4
    lfd f3, lbl_80278F08(r2)
    lfd f2, lbl_80278F10(r2)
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
lbl_80066A10:
    lfs f3, lbl_80278EF4(r2)
    lfs f0, 0x0(r4)
    fdivs f1, f3, f4
    lfs f2, lbl_80278EF0(r2)
    fmuls f0, f0, f1
    stfs f0, 0x0(r29)
    lfs f0, 0x4(r4)
    fmuls f0, f0, f1
    stfs f0, 0x10(r29)
    lfs f0, 0x8(r4)
    fmuls f0, f0, f1
    stfs f0, 0x20(r29)
    lfs f0, 0x10(r29)
    lfs f1, 0x20(r29)
    fmuls f5, f0, f0
    fmuls f6, f1, f1
    fadds f4, f5, f6
    fcmpu cr0, f2, f4
    beq lbl_80066B40
    lfs f1, 0x0(r29)
    fneg f0, f0
    fsubs f1, f3, f1
    stfs f0, 0x4(r29)
    fdivs f4, f1, f4
    lfs f0, 0x0(r29)
    fmadds f0, f6, f4, f0
    stfs f0, 0x14(r29)
    lfs f1, 0x20(r29)
    lfs f0, 0x10(r29)
    fneg f1, f1
    fmuls f0, f1, f0
    fmuls f0, f4, f0
    stfs f0, 0x24(r29)
    lfs f0, 0x20(r29)
    fneg f0, f0
    stfs f0, 0x8(r29)
    lfs f1, 0x20(r29)
    lfs f0, 0x10(r29)
    fneg f1, f1
    fmuls f0, f1, f0
    fmuls f0, f4, f0
    stfs f0, 0x18(r29)
    lfs f0, 0x0(r29)
    fmadds f0, f5, f4, f0
    stfs f0, 0x28(r29)
    lfs f1, 0xc(r4)
    fcmpu cr0, f2, f1
    beq lbl_80066B94
    lfs f0, lbl_80278F18(r2)
    mr r3, r29
    lwz r7, lbl_8027703C(r13)
    mr r5, r29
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
    b lbl_80066B94
lbl_80066B40:
    lfs f0, 0xc(r4)
    lfs f1, lbl_80278F18(r2)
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
    stfs f2, 0x4(r29)
    stfs f2, 0x8(r29)
    stfs f3, 0x14(r29)
    stfs f0, 0x18(r29)
    stfs f1, 0x24(r29)
    stfs f3, 0x28(r29)
lbl_80066B94:
    cmplwi r30, 0x0
    beq lbl_80066C2C
    lfs f1, 0x0(r29)
    lfs f0, 0x0(r30)
    fmuls f0, f1, f0
    stfs f0, 0x0(r29)
    lfs f1, 0x10(r29)
    lfs f0, 0x0(r30)
    fmuls f0, f1, f0
    stfs f0, 0x10(r29)
    lfs f1, 0x20(r29)
    lfs f0, 0x0(r30)
    fmuls f0, f1, f0
    stfs f0, 0x20(r29)
    lfs f1, 0x4(r29)
    lfs f0, 0x4(r30)
    fmuls f0, f1, f0
    stfs f0, 0x4(r29)
    lfs f1, 0x14(r29)
    lfs f0, 0x4(r30)
    fmuls f0, f1, f0
    stfs f0, 0x14(r29)
    lfs f1, 0x24(r29)
    lfs f0, 0x4(r30)
    fmuls f0, f1, f0
    stfs f0, 0x24(r29)
    lfs f1, 0x8(r29)
    lfs f0, 0x8(r30)
    fmuls f0, f1, f0
    stfs f0, 0x8(r29)
    lfs f1, 0x18(r29)
    lfs f0, 0x8(r30)
    fmuls f0, f1, f0
    stfs f0, 0x18(r29)
    lfs f1, 0x28(r29)
    lfs f0, 0x8(r30)
    fmuls f0, f1, f0
    stfs f0, 0x28(r29)
lbl_80066C2C:
    lfs f0, 0x0(r31)
    stfs f0, 0xc(r29)
    lfs f0, 0x4(r31)
    stfs f0, 0x1c(r29)
    lfs f0, 0x8(r31)
    stfs f0, 0x2c(r29)
    lwz r31, 0x5c(r1)
    lwz r30, 0x58(r1)
    lwz r29, 0x54(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_80066C60() {
    nofralloc
    lis r3, lbl_80228ED0@ha
    li r0, 0x4
    stwu r1, -0x20(r1)
    addi r3, r3, lbl_80228ED0@l
    li r5, 0x0
    mtctr r0
lbl_80066C78:
    lwz r0, 0x0(r3)
    sraw r0, r0, r5
    clrlwi. r0, r0, 31
    beq lbl_80066E84
    cmpwi r5, 0x2
    beq lbl_80066D38
    bge lbl_80066CA0
    cmpwi r5, 0x1
    bge lbl_80066CAC
    b lbl_80066E84
lbl_80066CA0:
    cmpwi r5, 0x4
    bge lbl_80066E84
    b lbl_80066DC4
lbl_80066CAC:
    lwz r4, 0x44(r3)
    lwz r0, 0x48(r3)
    cmpw r4, r0
    bge lbl_80066D24
    addi r7, r4, 0x1
    lis r4, 0x4330
    xoris r6, r7, 0x8000
    xoris r0, r0, 0x8000
    stw r6, 0x14(r1)
    lwz r6, lbl_802770D8(r13)
    stw r4, 0x10(r1)
    lfs f4, 0x24(r3)
    cmplwi r6, 0x0
    lfs f0, 0x2c(r3)
    lfd f3, lbl_80278F20(r2)
    lfd f2, 0x10(r1)
    fsubs f1, f0, f4
    stw r0, 0x1c(r1)
    fsubs f2, f2, f3
    stw r4, 0x18(r1)
    lfd f0, 0x18(r1)
    fmuls f1, f2, f1
    stw r7, 0x44(r3)
    fsubs f0, f0, f3
    fdivs f0, f1, f0
    fadds f0, f4, f0
    stfs f0, 0x1c(r3)
    beq lbl_80066E84
    stfs f0, 0x10(r6)
    b lbl_80066E84
lbl_80066D24:
    lis r4, lbl_80228ED0@ha
    lwzu r0, lbl_80228ED0@l(r4)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x0(r4)
    b lbl_80066E84
lbl_80066D38:
    lwz r4, 0x4c(r3)
    lwz r0, 0x50(r3)
    cmpw r4, r0
    bge lbl_80066DB0
    addi r7, r4, 0x1
    lis r4, 0x4330
    xoris r6, r7, 0x8000
    xoris r0, r0, 0x8000
    stw r6, 0x1c(r1)
    lwz r6, lbl_802770D8(r13)
    stw r4, 0x18(r1)
    lfs f4, 0x28(r3)
    cmplwi r6, 0x0
    lfs f0, 0x30(r3)
    lfd f3, lbl_80278F20(r2)
    lfd f2, 0x18(r1)
    fsubs f1, f0, f4
    stw r0, 0x14(r1)
    fsubs f2, f2, f3
    stw r4, 0x10(r1)
    lfd f0, 0x10(r1)
    fmuls f1, f2, f1
    stw r7, 0x4c(r3)
    fsubs f0, f0, f3
    fdivs f0, f1, f0
    fadds f0, f4, f0
    stfs f0, 0x20(r3)
    beq lbl_80066E84
    stfs f0, 0x14(r6)
    b lbl_80066E84
lbl_80066DB0:
    lis r4, lbl_80228ED0@ha
    lwzu r0, lbl_80228ED0@l(r4)
    rlwinm r0, r0, 0, 30, 28
    stw r0, 0x0(r4)
    b lbl_80066E84
lbl_80066DC4:
    lwz r4, 0x34(r3)
    lwz r9, 0x38(r3)
    cmpw r4, r9
    bge lbl_80066DE0
    addi r6, r4, 0x1
    stw r6, 0x34(r3)
    b lbl_80066DF4
lbl_80066DE0:
    lis r4, lbl_80228ED0@ha
    lwzu r0, lbl_80228ED0@l(r4)
    clrrwi r0, r0, 2
    stw r0, 0x0(r4)
    b lbl_80066E84
lbl_80066DF4:
    lwz r10, 0x3c(r3)
    lwz r0, 0x40(r3)
    lwz r4, lbl_802770D8(r13)
    subf r0, r10, r0
    lbz r11, 0x14(r3)
    mullw r8, r6, r0
    lbz r6, 0x18(r3)
    lbz r12, 0x15(r3)
    cmplwi r4, 0x0
    lbz r0, 0x19(r3)
    subf r7, r11, r6
    divw r8, r8, r9
    subf r6, r12, r0
    lbz r9, 0x16(r3)
    lbz r0, 0x1a(r3)
    subf r0, r9, r0
    add r8, r10, r8
    mullw r7, r8, r7
    srawi r7, r7, 8
    addze r7, r7
    mullw r6, r8, r6
    add r7, r11, r7
    stb r7, 0x10(r3)
    srawi r6, r6, 8
    addze r6, r6
    mullw r0, r8, r0
    add r6, r12, r6
    stb r6, 0x11(r3)
    srawi r0, r0, 8
    addze r0, r0
    add r0, r9, r0
    stb r0, 0x12(r3)
    lwz r0, 0x10(r3)
    stw r0, 0x8(r1)
    beq lbl_80066E84
    stw r0, 0x18(r4)
lbl_80066E84:
    addi r5, r5, 0x1
    bdnz lbl_80066C78
    addi r1, r1, 0x20
    blr
}

asm void fn_80066E94() {
    nofralloc
    lis r3, lbl_80228ED0@ha
    addi r3, r3, lbl_80228ED0@l
    blr
}

asm void fn_80066EA0() {
    nofralloc
    lwz r3, lbl_802770D8(r13)
    blr
}

asm void fog_disable() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x0
    stw r0, 0x14(r1)
    bl HSD_FogSet
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80066ECC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_802233A8@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_802233A8@l
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_80066EF8
    lwz r3, lbl_802770D8(r13)
    bl HSD_FogSet
    b lbl_80066F00
lbl_80066EF8:
    li r3, 0x0
    bl HSD_FogSet
lbl_80066F00:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80066F10() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_802233A8@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    lwz r31, 0x28(r3)
    addi r3, r4, lbl_802233A8@l
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_80066F48
    mr r3, r31
    bl HSD_FogSet
    stw r31, lbl_802770D8(r13)
    b lbl_80066F58
lbl_80066F48:
    li r3, 0x0
    bl HSD_FogSet
    li r0, 0x0
    stw r0, lbl_802770D8(r13)
lbl_80066F58:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80066F6C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    li r31, 0x0
lbl_80066F80:
    li r3, 0x7000
    bl fn_801D8E20
    cmplwi r3, 0x0
    beq lbl_80066F9C
    bl fn_801D7E68
    addi r31, r31, 0x1
    b lbl_80066F80
lbl_80066F9C:
    li r3, 0x0
    bl HSD_FogSet
    li r0, 0x0
    mr r3, r31
    stw r0, lbl_802770D8(r13)
    lwz r31, 0xc(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80066FC4() {
    nofralloc
    li r3, 0x0
    blr
}

asm void fn_80066FCC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    ori r4, r4, 0x1
    stw r0, 0x14(r1)
    bl LoadObj
    cmplwi r3, 0x0
    bne lbl_80066FF0
    li r3, 0x0
    b lbl_80067024
lbl_80066FF0:
    lwz r3, 0x28(r3)
    lwz r3, 0xc(r3)
    cmplwi r3, 0x0
    bne lbl_80067008
    li r3, 0x0
    b lbl_80067024
lbl_80067008:
    lwz r3, 0x0(r3)
    bl HSD_FogLoadDesc
    cmplwi r3, 0x0
    stw r3, lbl_802770D8(r13)
    beq lbl_80067024
    li r0, 0x4
    stw r0, 0x8(r3)
lbl_80067024:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80067034() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, 0x20(r3)
    cmplwi r3, 0x0
    bne lbl_80067054
    li r3, 0x0
    b lbl_80067088
lbl_80067054:
    lwz r3, 0x28(r3)
    lwz r3, 0xc(r3)
    cmplwi r3, 0x0
    bne lbl_8006706C
    li r3, 0x0
    b lbl_80067088
lbl_8006706C:
    lwz r3, 0x0(r3)
    bl HSD_FogLoadDesc
    cmplwi r3, 0x0
    stw r3, lbl_802770D8(r13)
    beq lbl_80067088
    li r0, 0x4
    stw r0, 0x8(r3)
lbl_80067088:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80067098() {
    nofralloc
    stwu r1, -0x20(r1)
    lis r5, lbl_8022342C@ha
    li r0, 0x0
    lfs f5, lbl_80278F38(r2)
    lwz r7, 0xc(r4)
    addi r4, r5, lbl_8022342C@l
    stw r0, 0x864(r4)
    stw r0, 0x60(r4)
    b lbl_800671F0
lbl_800670BC:
    lwz r8, 0x3c(r7)
    li r6, 0x0
    b lbl_800671E0
lbl_800670C8:
    lwz r5, 0x0(r8)
    clrlwi. r0, r5, 30
    bne lbl_800671D8
    lfs f2, lbl_80278F2C(r2)
    lfs f0, 0x1c(r8)
    fcmpu cr0, f2, f0
    beq lbl_800671D8
    rlwinm. r0, r5, 0, 27, 27
    li r9, 0x0
    beq lbl_80067140
    rlwinm. r0, r5, 0, 4, 4
    beq lbl_80067140
    lwz r5, 0x4(r8)
    li r9, 0x1
    lfs f0, 0x30(r8)
    lfs f2, 0xc(r5)
    lfs f4, 0x2c(r5)
    fadds f0, f2, f0
    lfs f3, 0x1c(r5)
    stfs f2, 0x14(r1)
    stfs f0, 0x10(r8)
    lfs f0, 0x34(r8)
    stfs f3, 0x18(r1)
    fadds f0, f3, f0
    stfs f4, 0x1c(r1)
    stfs f0, 0x14(r8)
    lfs f0, 0x38(r8)
    fadds f0, f4, f0
    stfs f0, 0x18(r8)
    b lbl_80067194
lbl_80067140:
    rlwinm. r0, r5, 0, 26, 26
    beq lbl_80067194
    rlwinm. r0, r5, 0, 5, 5
    beq lbl_80067194
    lwz r5, 0x4(r8)
    li r9, 0x1
    lfs f0, 0x20(r8)
    lfs f2, 0xc(r5)
    lfs f4, 0x2c(r5)
    fadds f0, f2, f0
    lfs f3, 0x1c(r5)
    stfs f2, 0x8(r1)
    stfs f0, 0x10(r8)
    lfs f0, 0x24(r8)
    stfs f3, 0xc(r1)
    fadds f0, f3, f0
    stfs f4, 0x10(r1)
    stfs f0, 0x14(r8)
    lfs f0, 0x28(r8)
    fadds f0, f4, f0
    stfs f0, 0x18(r8)
lbl_80067194:
    cmpwi r9, 0x0
    beq lbl_800671D8
    lfs f3, 0x14(r8)
    fcmpo cr0, f3, f1
    bge lbl_800671D8
    lfs f2, 0x4(r3)
    lfs f0, lbl_80278F3C(r2)
    fsubs f2, f2, f3
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    beq lbl_800671D8
    fcmpo cr0, f5, f2
    ble lbl_800671D8
    fmr f5, f2
    stw r8, 0x864(r4)
    stw r7, 0x860(r4)
    stw r6, 0x60(r4)
lbl_800671D8:
    addi r6, r6, 0x1
    addi r8, r8, 0x40
lbl_800671E0:
    lwz r0, 0x34(r7)
    cmpw r6, r0
    blt lbl_800670C8
    lwz r7, 0xc(r7)
lbl_800671F0:
    cmplwi r7, 0x0
    bne lbl_800670BC
    lfd f0, lbl_80278F40(r2)
    fcmpu cr0, f0, f5
    bne lbl_8006720C
    lfs f1, lbl_80278F28(r2)
    b lbl_80067210
lbl_8006720C:
    fmr f1, f5
lbl_80067210:
    addi r1, r1, 0x20
    blr
}

asm void fn_80067218() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stmw r26, 0x18(r1)
    stw r3, 0x8(r1)
    lis r3, lbl_8022342C@ha
    addi r31, r3, lbl_8022342C@l
    li r0, 0x0
    lwz r27, 0xc(r4)
    addi r30, r31, 0x864
    addi r29, r31, 0x60
    lfs f31, lbl_80278F38(r2)
    stw r0, 0x864(r31)
    stw r0, 0x60(r31)
    b lbl_80067300
lbl_8006725C:
    lwz r26, 0x3c(r27)
    li r28, 0x0
    b lbl_800672F0
lbl_80067268:
    lwz r3, 0x0(r26)
    clrlwi. r0, r3, 30
    bne lbl_800672E8
    lfs f1, lbl_80278F2C(r2)
    lfs f0, 0x1c(r26)
    fcmpu cr0, f1, f0
    beq lbl_800672E8
    rlwinm. r0, r3, 0, 24, 27
    beq lbl_8006729C
    addi r3, r1, 0x8
    addi r4, r26, 0x10
    bl PSVECDistance
    b lbl_800672C4
lbl_8006729C:
    lwz r5, 0x4(r26)
    addi r3, r1, 0x8
    addi r4, r1, 0xc
    lfs f2, 0x2c(r5)
    lfs f1, 0x1c(r5)
    lfs f0, 0xc(r5)
    stfs f0, 0xc(r1)
    stfs f1, 0x10(r1)
    stfs f2, 0x14(r1)
    bl PSVECDistance
lbl_800672C4:
    lfd f0, lbl_80278F48(r2)
    fcmpo cr0, f1, f0
    bgt lbl_800672E8
    fcmpo cr0, f31, f1
    ble lbl_800672E8
    fmr f31, f1
    stw r26, 0x0(r30)
    stw r27, 0x860(r31)
    stw r28, 0x0(r29)
lbl_800672E8:
    addi r28, r28, 0x1
    addi r26, r26, 0x40
lbl_800672F0:
    lwz r0, 0x34(r27)
    cmpw r28, r0
    blt lbl_80067268
    lwz r27, 0xc(r27)
lbl_80067300:
    cmplwi r27, 0x0
    bne lbl_8006725C
    lfd f0, lbl_80278F40(r2)
    fcmpu cr0, f0, f31
    bne lbl_8006731C
    lfs f1, lbl_80278F28(r2)
    b lbl_80067320
lbl_8006731C:
    fmr f1, f31
lbl_80067320:
    psq_l f31, 0x38(r1), 0, 0
    lfd f31, 0x30(r1)
    lmw r26, 0x18(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8006733C() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    lis r5, lbl_8022342C@ha
    stw r3, 0x8(r1)
    addi r3, r5, lbl_8022342C@l
    lwz r29, 0xc(r4)
    addi r31, r3, 0xae0
    b lbl_80067410
lbl_80067378:
    lwz r28, 0x3c(r29)
    li r30, 0x0
    b lbl_80067400
lbl_80067384:
    lwz r3, 0x0(r28)
    clrlwi. r0, r3, 30
    bne lbl_800673F8
    lfs f31, 0x1c(r28)
    lfs f0, lbl_80278F2C(r2)
    fcmpu cr0, f0, f31
    beq lbl_800673F8
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_800673BC
    lwz r4, 0x8(r1)
    mr r3, r28
    mr r5, r31
    bl fn_80068BC8
    b lbl_800673F8
lbl_800673BC:
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_800673D8
    lwz r4, 0x8(r1)
    mr r3, r28
    mr r5, r31
    bl call_zz_80068bc8_
    b lbl_800673F8
lbl_800673D8:
    lfs f1, 0x8(r1)
    lfs f0, 0xc(r1)
    stfs f1, 0x0(r31)
    stfs f0, 0x4(r31)
    lfs f0, 0x10(r1)
    stfs f0, 0x8(r31)
    lfs f0, 0x14(r1)
    stfs f0, 0xc(r31)
lbl_800673F8:
    addi r30, r30, 0x1
    addi r28, r28, 0x40
lbl_80067400:
    lwz r0, 0x34(r29)
    cmpw r30, r0
    blt lbl_80067384
    lwz r29, 0xc(r29)
lbl_80067410:
    cmplwi r29, 0x0
    bne lbl_80067378
    fmr f1, f31
    psq_l f31, 0x28(r1), 0, 0
    lwz r0, 0x34(r1)
    lfd f31, 0x20(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80067444() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stmw r26, 0x18(r1)
    lis r4, lbl_8022342C@ha
    lfs f31, lbl_80278F2C(r2)
    addi r31, r4, lbl_8022342C@l
    lwz r27, 0xc(r3)
    addi r30, r31, 0xae4
    li r0, 0x0
    addi r29, r31, 0xae8
    stfs f31, 0xae0(r31)
    stfs f31, 0xae4(r31)
    stfs f31, 0xae8(r31)
    stfs f31, 0xaec(r31)
    stw r0, 0x864(r31)
    b lbl_800675B0
lbl_80067490:
    lwz r26, 0x3c(r27)
    li r28, 0x0
    b lbl_800675A0
lbl_8006749C:
    lwz r3, 0x0(r26)
    clrlwi. r0, r3, 30
    bne lbl_80067598
    rlwinm. r0, r3, 0, 1, 1
    bne lbl_80067598
    lfs f31, 0x1c(r26)
    lfs f0, lbl_80278F2C(r2)
    fcmpo cr0, f31, f0
    ble lbl_80067598
    addi r3, r26, 0x10
    bl PSVECMag
    lfs f0, lbl_80278F2C(r2)
    fcmpu cr0, f0, f1
    beq lbl_80067504
    lfs f0, lbl_80278F30(r2)
    lfs f2, 0x10(r26)
    fdivs f3, f0, f1
    lfs f1, 0x14(r26)
    lfs f0, 0x18(r26)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    b lbl_80067548
lbl_80067504:
    lfs f1, 0x10(r26)
    addi r3, r26, 0x10
    lfs f0, lbl_80278F34(r2)
    fadds f0, f1, f0
    stfs f0, 0x10(r26)
    bl PSVECMag
    lfs f0, lbl_80278F30(r2)
    lfs f2, 0x10(r26)
    fdivs f3, f0, f1
    lfs f1, 0x14(r26)
    lfs f0, 0x18(r26)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
lbl_80067548:
    lfs f2, 0x8(r1)
    lfs f1, 0xc(r1)
    lfs f0, 0x10(r1)
    fmuls f5, f2, f31
    fmuls f4, f1, f31
    lfs f2, 0xae0(r31)
    fmuls f3, f0, f31
    lfs f1, 0x0(r30)
    lfs f0, 0x0(r29)
    fadds f2, f2, f5
    fadds f1, f1, f4
    stfs f5, 0x8(r1)
    fadds f0, f0, f3
    stfs f4, 0xc(r1)
    stfs f3, 0x10(r1)
    stfs f2, 0xae0(r31)
    stfs f1, 0x0(r30)
    stfs f0, 0x0(r29)
    stw r26, 0x864(r31)
    stw r27, 0x860(r31)
lbl_80067598:
    addi r28, r28, 0x1
    addi r26, r26, 0x40
lbl_800675A0:
    lwz r0, 0x34(r27)
    cmpw r28, r0
    blt lbl_8006749C
    lwz r27, 0xc(r27)
lbl_800675B0:
    cmplwi r27, 0x0
    bne lbl_80067490
    fmr f1, f31
    psq_l f31, 0x38(r1), 0, 0
    lfd f31, 0x30(r1)
    lmw r26, 0x18(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_800675D8() {
    nofralloc
    lis r4, lbl_8022342C@ha
    lwz r6, 0xc(r3)
    addi r3, r4, lbl_8022342C@l
    li r0, 0x0
    addi r4, r3, 0x864
    lfs f1, lbl_80278F28(r2)
    stw r0, 0x864(r3)
    b lbl_80067640
lbl_800675F8:
    lwz r7, 0x3c(r6)
    li r5, 0x0
    b lbl_80067630
lbl_80067604:
    lwz r0, 0x0(r7)
    clrlwi. r0, r0, 30
    bne lbl_80067628
    lfs f0, 0x1c(r7)
    fcmpo cr0, f1, f0
    bge lbl_80067628
    fmr f1, f0
    stw r7, 0x0(r4)
    stw r6, 0x860(r3)
lbl_80067628:
    addi r5, r5, 0x1
    addi r7, r7, 0x40
lbl_80067630:
    lwz r0, 0x34(r6)
    cmpw r5, r0
    blt lbl_80067604
    lwz r6, 0xc(r6)
lbl_80067640:
    cmplwi r6, 0x0
    bne lbl_800675F8
    blr
}

asm void fn_8006764C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r5
    stw r29, 0x14(r1)
    mr r29, r4
    stw r28, 0x10(r1)
    mr r28, r3
    lwz r31, 0x8(r6)
    b lbl_800676B0
lbl_8006767C:
    lwz r4, 0x30(r3)
    and. r0, r4, r29
    bne lbl_800676AC
    and. r0, r4, r28
    beq lbl_800676AC
    lwz r0, 0x34(r3)
    cmpwi r0, 0x0
    beq lbl_800676AC
    clrrwi. r0, r0, 31
    bne lbl_800676AC
    mr r4, r30
    bl fn_800676DC
lbl_800676AC:
    lwz r31, 0x8(r31)
lbl_800676B0:
    lwz r3, 0x0(r31)
    cmplwi r3, 0x1
    bne lbl_8006767C
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800676DC() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    stfd f31, 0x80(r1)
    psq_st f31, 0x88(r1), 0, 0
    stw r31, 0x7c(r1)
    stw r30, 0x78(r1)
    stw r29, 0x74(r1)
    stw r28, 0x70(r1)
    lwz r29, 0x3c(r3)
    mr r28, r3
    mr r31, r4
    li r30, 0x0
    b lbl_80067A54
lbl_80067714:
    lwz r8, 0x0(r29)
    clrlwi. r0, r8, 30
    bne lbl_80067A4C
    rlwinm. r0, r8, 0, 29, 29
    beq lbl_800677D4
    lwz r3, 0x4(r29)
    cmplwi r3, 0x0
    bne lbl_80067748
    lfs f0, lbl_80278F2C(r2)
    stfs f0, 0x58(r1)
    stfs f0, 0x5c(r1)
    stfs f0, 0x60(r1)
    b lbl_8006776C
lbl_80067748:
    lfs f0, 0x20(r29)
    addi r4, r1, 0x58
    mr r5, r4
    stfs f0, 0x58(r1)
    lfs f0, 0x24(r29)
    stfs f0, 0x5c(r1)
    lfs f0, 0x28(r29)
    stfs f0, 0x60(r1)
    bl PSMTXMultVec
lbl_8006776C:
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 15, 15
    bne lbl_80067790
    lfs f1, 0x2c(r29)
    mr r5, r31
    addi r4, r1, 0x58
    li r3, 0x0
    bl fn_8007BE44
    b lbl_80067A4C
lbl_80067790:
    lfs f1, 0x2c(r29)
    addi r3, r1, 0x48
    lfs f0, lbl_80278F2C(r2)
    mr r5, r3
    stfs f1, 0x48(r1)
    stfs f0, 0x4c(r1)
    stfs f0, 0x50(r1)
    stfs f0, 0x54(r1)
    lwz r4, 0x4(r29)
    bl fn_80087EEC
    addi r3, r1, 0x48
    bl PSVECMag
    mr r5, r31
    addi r4, r1, 0x58
    li r3, 0x0
    bl fn_8007BE44
    b lbl_80067A4C
lbl_800677D4:
    rlwinm. r0, r8, 0, 28, 28
    beq lbl_80067910
    lfs f0, 0x20(r29)
    stfs f0, 0x3c(r1)
    lfs f0, 0x24(r29)
    stfs f0, 0x40(r1)
    lfs f0, 0x28(r29)
    stfs f0, 0x44(r1)
    lfs f0, 0x30(r29)
    stfs f0, 0x30(r1)
    lfs f0, 0x34(r29)
    stfs f0, 0x34(r1)
    lfs f0, 0x38(r29)
    stfs f0, 0x38(r1)
    lwz r3, 0x4(r29)
    cmplwi r3, 0x0
    beq lbl_80067864
    addi r4, r1, 0x3c
    mr r5, r4
    bl PSMTXMultVec
    lwz r4, 0x0(r29)
    rlwinm. r0, r4, 0, 3, 3
    bne lbl_80067864
    lwz r3, 0xc(r29)
    cmplwi r3, 0x0
    beq lbl_80067854
    rlwinm. r0, r4, 0, 2, 2
    bne lbl_80067854
    addi r4, r1, 0x30
    mr r5, r4
    bl PSMTXMultVec
    b lbl_80067864
lbl_80067854:
    addi r4, r1, 0x30
    lwz r3, 0x4(r29)
    mr r5, r4
    bl PSMTXMultVec
lbl_80067864:
    mr r6, r31
    addi r4, r1, 0x3c
    addi r5, r1, 0x30
    li r3, 0x0
    bl fn_8007C40C
    lfs f1, 0x2c(r29)
    lfs f0, lbl_80278F2C(r2)
    fcmpo cr0, f1, f0
    ble lbl_80067A4C
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 15, 15
    bne lbl_800678BC
    mr r5, r31
    addi r4, r1, 0x3c
    li r3, 0x0
    bl fn_8007BE44
    lfs f1, 0x2c(r29)
    mr r5, r31
    addi r4, r1, 0x30
    li r3, 0x0
    bl fn_8007BE44
    b lbl_80067A4C
lbl_800678BC:
    stfs f1, 0x20(r1)
    addi r3, r1, 0x20
    mr r5, r3
    stfs f0, 0x24(r1)
    stfs f0, 0x28(r1)
    stfs f0, 0x2c(r1)
    lwz r4, 0x4(r29)
    bl fn_80087EEC
    addi r3, r1, 0x20
    bl PSVECMag
    fmr f31, f1
    mr r5, r31
    addi r4, r1, 0x3c
    li r3, 0x0
    bl fn_8007BE44
    fmr f1, f31
    mr r5, r31
    addi r4, r1, 0x30
    li r3, 0x0
    bl fn_8007BE44
    b lbl_80067A4C
lbl_80067910:
    rlwinm. r0, r8, 0, 27, 27
    beq lbl_8006795C
    lwz r4, 0x4(r29)
    cmplwi r4, 0x0
    bne lbl_80067944
    lis r3, lbl_8022342C@ha
    mr r7, r31
    addi r4, r3, lbl_8022342C@l
    addi r5, r29, 0x20
    addi r6, r29, 0x30
    li r3, 0x0
    bl fn_8007BE7C
    b lbl_80067A4C
lbl_80067944:
    mr r7, r31
    addi r5, r29, 0x20
    addi r6, r29, 0x30
    li r3, 0x0
    bl fn_8007BE7C
    b lbl_80067A4C
lbl_8006795C:
    rlwinm. r0, r8, 0, 26, 26
    beq lbl_800679A8
    lwz r4, 0x4(r29)
    cmplwi r4, 0x0
    bne lbl_80067990
    lis r3, lbl_8022342C@ha
    mr r7, r31
    addi r4, r3, lbl_8022342C@l
    addi r5, r29, 0x20
    addi r6, r29, 0x30
    li r3, 0x0
    bl fn_8007BE7C
    b lbl_80067A4C
lbl_80067990:
    mr r7, r31
    addi r5, r29, 0x20
    addi r6, r29, 0x30
    li r3, 0x0
    bl fn_8007BE7C
    b lbl_80067A4C
lbl_800679A8:
    rlwinm. r0, r8, 0, 25, 25
    bne lbl_80067A4C
    rlwinm. r0, r8, 0, 24, 24
    bne lbl_80067A4C
    rlwinm. r0, r8, 0, 23, 23
    bne lbl_80067A4C
    rlwinm. r0, r8, 0, 22, 22
    beq lbl_80067A4C
    lwz r3, 0x4(r29)
    cmplwi r3, 0x0
    beq lbl_800679EC
    lfs f0, 0xc(r3)
    stfs f0, 0x14(r1)
    lfs f0, 0x1c(r3)
    stfs f0, 0x18(r1)
    lfs f0, 0x2c(r3)
    stfs f0, 0x1c(r1)
lbl_800679EC:
    lwz r3, 0xc(r29)
    cmplwi r3, 0x0
    beq lbl_80067A10
    lfs f0, 0xc(r3)
    stfs f0, 0x8(r1)
    lfs f0, 0x1c(r3)
    stfs f0, 0xc(r1)
    lfs f0, 0x2c(r3)
    stfs f0, 0x10(r1)
lbl_80067A10:
    mr r6, r31
    addi r4, r1, 0x14
    addi r5, r1, 0x8
    li r3, 0x0
    bl fn_8007C40C
    lfs f1, 0x2c(r29)
    mr r5, r31
    addi r4, r1, 0x14
    li r3, 0x0
    bl fn_8007BE44
    lfs f1, 0x2c(r29)
    mr r5, r31
    addi r4, r1, 0x8
    li r3, 0x0
    bl fn_8007BE44
lbl_80067A4C:
    addi r30, r30, 0x1
    addi r29, r29, 0x40
lbl_80067A54:
    lwz r0, 0x34(r28)
    cmpw r30, r0
    blt lbl_80067714
    psq_l f31, 0x88(r1), 0, 0
    lwz r0, 0x94(r1)
    lfd f31, 0x80(r1)
    lwz r31, 0x7c(r1)
    lwz r30, 0x78(r1)
    lwz r29, 0x74(r1)
    lwz r28, 0x70(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void fn_80067A88(u8* node, struct DynList* l) {
    nofralloc
    lwz r6, 0x4(r3)
    cmplwi r6, 0x0
    beqlr
    lwz r5, 0x8(r3)
    li r0, 0x0
    stw r5, 0x8(r6)
    stw r6, 0x4(r5)
    stw r0, 0x4(r3)
    lwz r3, 0x14(r4)
    subi r0, r3, 0x1
    stw r0, 0x14(r4)
    blr
}

asm void fn_80067AB8() {
    nofralloc
    li r6, 0x0
    lfs f0, lbl_80278F2C(r2)
    stw r6, 0x20(r3)
    stw r6, 0x28(r3)
    lwz r5, 0x8(r4)
    stw r3, 0x4(r5)
    stw r3, 0x0(r3)
    stw r4, 0x4(r3)
    lwz r0, 0x8(r4)
    stw r0, 0x8(r3)
    stw r3, 0x8(r4)
    lwz r5, 0x14(r4)
    addi r0, r5, 0x1
    stw r0, 0x14(r4)
    stw r6, 0xc(r3)
    stfs f0, 0x10(r3)
    stfs f0, 0x14(r3)
    stfs f0, 0x18(r3)
    stfs f0, 0x1c(r3)
    stw r6, 0x2c(r3)
    stw r6, 0x30(r3)
    blr
}

asm void fn_80067B10() {
    nofralloc
    li r9, 0x0
    li r8, 0x0
    b lbl_80067B88
lbl_80067B1C:
    lwz r7, 0x3c(r3)
    lwzx r6, r7, r8
    and. r0, r6, r5
    beq lbl_80067B80
    cmpwi r4, 0x2
    beq lbl_80067B6C
    bge lbl_80067B48
    cmpwi r4, 0x0
    beq lbl_80067B54
    bge lbl_80067B60
    b lbl_80067B80
lbl_80067B48:
    cmpwi r4, 0x4
    bge lbl_80067B80
    b lbl_80067B78
lbl_80067B54:
    ori r0, r6, 0x1
    stwx r0, r7, r8
    b lbl_80067B80
lbl_80067B60:
    clrrwi r0, r6, 1
    stwx r0, r7, r8
    b lbl_80067B80
lbl_80067B6C:
    ori r0, r6, 0x2
    stwx r0, r7, r8
    b lbl_80067B80
lbl_80067B78:
    rlwinm r0, r6, 0, 31, 29
    stwx r0, r7, r8
lbl_80067B80:
    addi r8, r8, 0x40
    addi r9, r9, 0x1
lbl_80067B88:
    lwz r0, 0x34(r3)
    cmpw r9, r0
    blt lbl_80067B1C
    blr
}

asm void fn_80067B98() {
    nofralloc
    li r10, 0x0
    li r8, 0x0
    b lbl_80067C40
lbl_80067BA4:
    lwz r7, 0x3c(r3)
    lwzx r0, r7, r8
    rlwinm r0, r0, 0, 31, 29
    stwx r0, r7, r8
    lwzx r5, r7, r8
    rlwinm. r0, r5, 0, 26, 29
    beq lbl_80067C30
    lwz r0, 0x3c(r3)
    li r11, 0x0
    add r9, r0, r8
    lwz r0, 0x8(r9)
    cmpwi r0, 0x0
    bge lbl_80067BE8
    lis r5, lbl_8022342C@ha
    addi r0, r5, lbl_8022342C@l
    mr r11, r0
    b lbl_80067C04
lbl_80067BE8:
    mulli r5, r0, 0xb4
    lwz r6, 0x3c(r4)
    addi r0, r5, 0xa8
    lwzx r5, r6, r0
    cmplwi r5, 0x0
    beq lbl_80067C04
    addi r11, r5, 0x44
lbl_80067C04:
    stw r11, 0x4(r9)
    cmplwi r11, 0x0
    addi r0, r8, 0xc
    li r6, 0x0
    lwz r5, 0x3c(r3)
    stwx r6, r5, r0
    bne lbl_80067C38
    lwzx r0, r7, r8
    ori r0, r0, 0x2
    stwx r0, r7, r8
    b lbl_80067C38
lbl_80067C30:
    ori r0, r5, 0x2
    stwx r0, r7, r8
lbl_80067C38:
    addi r8, r8, 0x40
    addi r10, r10, 0x1
lbl_80067C40:
    lwz r0, 0x34(r3)
    cmpw r10, r0
    blt lbl_80067BA4
    blr
}

asm void fn_80067C50(u8* node, int mode) {
    nofralloc
    cmpwi r4, 0x1
    beq lbl_80067CA8
    bge lbl_80067C68
    cmpwi r4, 0x0
    bge lbl_80067C74
    blr
lbl_80067C68:
    cmpwi r4, 0x3
    bgelr
    b lbl_80067CE4
lbl_80067C74:
    li r6, 0x0
    li r5, 0x0
    b lbl_80067C98
lbl_80067C80:
    lwz r4, 0x3c(r3)
    addi r6, r6, 0x1
    lwzx r0, r4, r5
    ori r0, r0, 0x1
    stwx r0, r4, r5
    addi r5, r5, 0x40
lbl_80067C98:
    lwz r0, 0x34(r3)
    cmpw r6, r0
    blt lbl_80067C80
    blr
lbl_80067CA8:
    li r7, 0x0
    mr r6, r7
    b lbl_80067CD4
lbl_80067CB4:
    lwz r5, 0x3c(r3)
    lwzx r4, r5, r6
    rlwinm. r0, r4, 0, 26, 29
    beq lbl_80067CCC
    clrrwi r0, r4, 1
    stwx r0, r5, r6
lbl_80067CCC:
    addi r6, r6, 0x40
    addi r7, r7, 0x1
lbl_80067CD4:
    lwz r0, 0x34(r3)
    cmpw r7, r0
    blt lbl_80067CB4
    blr
lbl_80067CE4:
    li r7, 0x0
    li r5, 0x3
    mr r6, r7
    b lbl_80067D04
lbl_80067CF4:
    lwz r4, 0x3c(r3)
    addi r7, r7, 0x1
    stwx r5, r4, r6
    addi r6, r6, 0x40
lbl_80067D04:
    lwz r0, 0x34(r3)
    cmpw r7, r0
    blt lbl_80067CF4
    blr
}

asm void fn_80067D14(u8* node, struct DynList* l) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r6, 0x4(r3)
    cmplwi r6, 0x0
    beq lbl_80067D4C
    lwz r5, 0x8(r3)
    li r0, 0x0
    stw r5, 0x8(r6)
    stw r6, 0x4(r5)
    stw r0, 0x4(r3)
    lwz r5, 0x14(r4)
    subi r0, r5, 0x1
    stw r0, 0x14(r4)
lbl_80067D4C:
    lis r5, lbl_80222BA8@ha
    mr r4, r3
    addi r3, r5, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80067D6C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    lis r3, lbl_80222BA8@ha
    slwi r4, r30, 6
    addi r3, r3, lbl_80222BA8@l
    addi r4, r4, 0x40
    bl M_Alloc_Full
    cmplwi r3, 0x0
    bne lbl_80067DAC
    li r3, 0x0
    b lbl_80067E7C
lbl_80067DAC:
    li r8, 0x0
    lfs f0, lbl_80278F2C(r2)
    stw r8, 0x20(r3)
    addi r0, r3, 0x40
    mr r10, r8
    li r11, 0x0
    stw r8, 0x28(r3)
    li r7, 0x3
    lwz r5, 0x4(r31)
    lwz r4, 0x8(r5)
    stw r3, 0x4(r4)
    stw r3, 0x0(r3)
    stw r5, 0x4(r3)
    lwz r4, 0x8(r5)
    stw r4, 0x8(r3)
    stw r3, 0x8(r5)
    lwz r4, 0x14(r31)
    addi r4, r4, 0x1
    stw r4, 0x14(r31)
    stw r8, 0xc(r3)
    stfs f0, 0x10(r3)
    stfs f0, 0x14(r3)
    stfs f0, 0x18(r3)
    stfs f0, 0x1c(r3)
    stw r8, 0x2c(r3)
    stw r8, 0x30(r3)
    stw r30, 0x34(r3)
    stw r0, 0x3c(r3)
    b lbl_80067E70
lbl_80067E20:
    lwz r6, 0x3c(r3)
    addi r5, r10, 0x4
    addi r4, r10, 0x8
    addi r0, r10, 0xc
    stwx r7, r6, r10
    addi r9, r10, 0x10
    addi r10, r10, 0x40
    addi r11, r11, 0x1
    lwz r6, 0x3c(r3)
    stwx r8, r6, r5
    lwz r5, 0x3c(r3)
    stwx r8, r5, r4
    lwz r4, 0x3c(r3)
    stwx r8, r4, r0
    lwz r0, 0x3c(r3)
    add r9, r0, r9
    stfs f0, 0x0(r9)
    stfs f0, 0x4(r9)
    stfs f0, 0x8(r9)
    stfs f0, 0xc(r9)
lbl_80067E70:
    lwz r0, 0x34(r3)
    cmpw r11, r0
    blt lbl_80067E20
lbl_80067E7C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm u8* fn_80067E94(int n, struct DynList* l) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    lis r3, lbl_80222BA8@ha
    slwi r4, r30, 6
    addi r3, r3, lbl_80222BA8@l
    addi r4, r4, 0x40
    bl F_LoadMalloc
    cmplwi r3, 0x0
    bne lbl_80067ED4
    li r3, 0x0
    b lbl_80067FA4
lbl_80067ED4:
    li r8, 0x0
    lfs f0, lbl_80278F2C(r2)
    stw r8, 0x20(r3)
    addi r0, r3, 0x40
    mr r10, r8
    li r11, 0x0
    stw r8, 0x28(r3)
    li r7, 0x3
    lwz r5, 0x4(r31)
    lwz r4, 0x8(r5)
    stw r3, 0x4(r4)
    stw r3, 0x0(r3)
    stw r5, 0x4(r3)
    lwz r4, 0x8(r5)
    stw r4, 0x8(r3)
    stw r3, 0x8(r5)
    lwz r4, 0x14(r31)
    addi r4, r4, 0x1
    stw r4, 0x14(r31)
    stw r8, 0xc(r3)
    stfs f0, 0x10(r3)
    stfs f0, 0x14(r3)
    stfs f0, 0x18(r3)
    stfs f0, 0x1c(r3)
    stw r8, 0x2c(r3)
    stw r8, 0x30(r3)
    stw r30, 0x34(r3)
    stw r0, 0x3c(r3)
    b lbl_80067F98
lbl_80067F48:
    lwz r6, 0x3c(r3)
    addi r5, r10, 0x4
    addi r4, r10, 0x8
    addi r0, r10, 0xc
    stwx r7, r6, r10
    addi r9, r10, 0x10
    addi r10, r10, 0x40
    addi r11, r11, 0x1
    lwz r6, 0x3c(r3)
    stwx r8, r6, r5
    lwz r5, 0x3c(r3)
    stwx r8, r5, r4
    lwz r4, 0x3c(r3)
    stwx r8, r4, r0
    lwz r0, 0x3c(r3)
    add r9, r0, r9
    stfs f0, 0x0(r9)
    stfs f0, 0x4(r9)
    stfs f0, 0x8(r9)
    stfs f0, 0xc(r9)
lbl_80067F98:
    lwz r0, 0x34(r3)
    cmpw r11, r0
    blt lbl_80067F48
lbl_80067FA4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm u8* fn_80067FBC(int n, struct DynList* l) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    lis r3, lbl_80222BA8@ha
    slwi r4, r30, 6
    addi r3, r3, lbl_80222BA8@l
    addi r4, r4, 0x40
    bl F_LoadMalloc
    cmplwi r3, 0x0
    bne lbl_80067FFC
    li r3, 0x0
    b lbl_800680C8
lbl_80067FFC:
    li r8, 0x0
    lfs f0, lbl_80278F2C(r2)
    stw r8, 0x20(r3)
    addi r0, r3, 0x40
    mr r10, r8
    li r11, 0x0
    stw r8, 0x28(r3)
    li r7, 0x3
    lwz r4, 0x8(r31)
    stw r3, 0x4(r4)
    stw r3, 0x0(r3)
    stw r31, 0x4(r3)
    lwz r4, 0x8(r31)
    stw r4, 0x8(r3)
    stw r3, 0x8(r31)
    lwz r4, 0x14(r31)
    addi r4, r4, 0x1
    stw r4, 0x14(r31)
    stw r8, 0xc(r3)
    stfs f0, 0x10(r3)
    stfs f0, 0x14(r3)
    stfs f0, 0x18(r3)
    stfs f0, 0x1c(r3)
    stw r8, 0x2c(r3)
    stw r8, 0x30(r3)
    stw r30, 0x34(r3)
    stw r0, 0x3c(r3)
    b lbl_800680BC
lbl_8006806C:
    lwz r6, 0x3c(r3)
    addi r5, r10, 0x4
    addi r4, r10, 0x8
    addi r0, r10, 0xc
    stwx r7, r6, r10
    addi r9, r10, 0x10
    addi r10, r10, 0x40
    addi r11, r11, 0x1
    lwz r6, 0x3c(r3)
    stwx r8, r6, r5
    lwz r5, 0x3c(r3)
    stwx r8, r5, r4
    lwz r4, 0x3c(r3)
    stwx r8, r4, r0
    lwz r0, 0x3c(r3)
    add r9, r0, r9
    stfs f0, 0x0(r9)
    stfs f0, 0x4(r9)
    stfs f0, 0x8(r9)
    stfs f0, 0xc(r9)
lbl_800680BC:
    lwz r0, 0x34(r3)
    cmpw r11, r0
    blt lbl_8006806C
lbl_800680C8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800680E0(struct DynList* l, int n) {
    nofralloc
    cmpwi r4, 0x0
    li r6, 0x1
    li r5, 0x0
    blelr
    srwi. r0, r4, 3
    mtctr r0
    beq lbl_800681CC
lbl_800680FC:
    stw r6, 0x0(r3)
    stw r3, 0x4(r3)
    stw r3, 0x8(r3)
    stw r5, 0xc(r3)
    stw r5, 0x10(r3)
    stw r5, 0x14(r3)
    stwu r6, 0x18(r3)
    stw r3, 0x4(r3)
    stw r3, 0x8(r3)
    stw r5, 0xc(r3)
    stw r5, 0x10(r3)
    stw r5, 0x14(r3)
    stwu r6, 0x18(r3)
    stw r3, 0x4(r3)
    stw r3, 0x8(r3)
    stw r5, 0xc(r3)
    stw r5, 0x10(r3)
    stw r5, 0x14(r3)
    stwu r6, 0x18(r3)
    stw r3, 0x4(r3)
    stw r3, 0x8(r3)
    stw r5, 0xc(r3)
    stw r5, 0x10(r3)
    stw r5, 0x14(r3)
    stwu r6, 0x18(r3)
    stw r3, 0x4(r3)
    stw r3, 0x8(r3)
    stw r5, 0xc(r3)
    stw r5, 0x10(r3)
    stw r5, 0x14(r3)
    stwu r6, 0x18(r3)
    stw r3, 0x4(r3)
    stw r3, 0x8(r3)
    stw r5, 0xc(r3)
    stw r5, 0x10(r3)
    stw r5, 0x14(r3)
    stwu r6, 0x18(r3)
    stw r3, 0x4(r3)
    stw r3, 0x8(r3)
    stw r5, 0xc(r3)
    stw r5, 0x10(r3)
    stw r5, 0x14(r3)
    stwu r6, 0x18(r3)
    stw r3, 0x4(r3)
    stw r3, 0x8(r3)
    stw r5, 0xc(r3)
    stw r5, 0x10(r3)
    stw r5, 0x14(r3)
    addi r3, r3, 0x18
    bdnz lbl_800680FC
    andi. r4, r4, 0x7
    beqlr
lbl_800681CC:
    mtctr r4
lbl_800681D0:
    stw r6, 0x0(r3)
    stw r3, 0x4(r3)
    stw r3, 0x8(r3)
    stw r5, 0xc(r3)
    stw r5, 0x10(r3)
    stw r5, 0x14(r3)
    addi r3, r3, 0x18
    bdnz lbl_800681D0
    blr
}

asm void fn_800681F4() {
    nofralloc
    stwu r1, -0xd0(r1)
    mflr r0
    stw r0, 0xd4(r1)
    stfd f31, 0xc0(r1)
    psq_st f31, 0xc8(r1), 0, 0
    stfd f30, 0xb0(r1)
    psq_st f30, 0xb8(r1), 0, 0
    stw r31, 0xac(r1)
    stw r30, 0xa8(r1)
    stw r29, 0xa4(r1)
    lwz r0, 0x0(r3)
    mr r29, r3
    mr r30, r4
    mr r31, r5
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_8006826C
    lwz r3, 0x4(r30)
    lfs f0, 0x2c(r30)
    lfs f3, 0x1c(r3)
    lfs f4, 0xc(r3)
    fsubs f1, f3, f0
    lfd f0, lbl_80278F50(r2)
    lfs f2, 0x2c(r3)
    stfs f4, 0x28(r1)
    fcmpo cr0, f1, f0
    stfs f3, 0x2c(r1)
    stfs f2, 0x30(r1)
    ble lbl_8006826C
    li r3, 0x0
    b lbl_8006864C
lbl_8006826C:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_800682A8
    lwz r3, 0x4(r29)
    lfd f0, lbl_80278F50(r2)
    lfs f2, 0x1c(r3)
    lfs f3, 0xc(r3)
    lfs f1, 0x2c(r3)
    fcmpo cr0, f2, f0
    stfs f3, 0x38(r1)
    stfs f2, 0x3c(r1)
    stfs f1, 0x40(r1)
    ble lbl_800682A8
    li r3, 0x0
    b lbl_8006864C
lbl_800682A8:
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 15, 15
    bne lbl_800682BC
    lfs f31, 0x2c(r29)
    b lbl_800682F0
lbl_800682BC:
    lfs f1, 0x2c(r29)
    addi r3, r1, 0x18
    lfs f0, lbl_80278F58(r2)
    mr r5, r3
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    stfs f0, 0x20(r1)
    stfs f0, 0x24(r1)
    lwz r4, 0x4(r29)
    bl fn_80087EEC
    addi r3, r1, 0x18
    bl PSVECMag
    fmr f31, f1
lbl_800682F0:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 15, 15
    bne lbl_80068308
    lfs f0, 0x2c(r30)
    fadds f31, f31, f0
    b lbl_8006833C
lbl_80068308:
    lfs f1, 0x2c(r30)
    addi r3, r1, 0x8
    lfs f0, lbl_80278F58(r2)
    mr r5, r3
    stfs f1, 0x8(r1)
    stfs f0, 0xc(r1)
    stfs f0, 0x10(r1)
    stfs f0, 0x14(r1)
    lwz r4, 0x4(r30)
    bl fn_80087EEC
    addi r3, r1, 0x8
    bl PSVECMag
    fadds f31, f31, f1
lbl_8006833C:
    lfs f0, 0x20(r29)
    addi r4, r1, 0x88
    mr r5, r4
    stfs f0, 0x88(r1)
    lfs f0, 0x24(r29)
    stfs f0, 0x8c(r1)
    lfs f0, 0x28(r29)
    stfs f0, 0x90(r1)
    lfs f0, 0x30(r29)
    stfs f0, 0x58(r1)
    lfs f0, 0x34(r29)
    stfs f0, 0x5c(r1)
    lfs f0, 0x38(r29)
    stfs f0, 0x60(r1)
    lwz r3, 0x4(r29)
    bl PSMTXMultVec
    lwz r4, 0x0(r29)
    rlwinm. r3, r4, 0, 3, 3
    beq lbl_80068390
    rlwinm. r0, r4, 0, 2, 2
    bne lbl_800683E8
lbl_80068390:
    cmplwi r3, 0x0
    beq lbl_800683B4
    lfs f0, 0x88(r1)
    stfs f0, 0x30(r29)
    lfs f0, 0x8c(r1)
    stfs f0, 0x34(r29)
    lfs f0, 0x90(r1)
    stfs f0, 0x38(r29)
    b lbl_800683E8
lbl_800683B4:
    lwz r3, 0xc(r29)
    cmplwi r3, 0x0
    beq lbl_800683D8
    rlwinm. r0, r4, 0, 2, 2
    bne lbl_800683D8
    addi r4, r1, 0x58
    mr r5, r4
    bl PSMTXMultVec
    b lbl_800683E8
lbl_800683D8:
    addi r4, r1, 0x58
    lwz r3, 0x4(r29)
    mr r5, r4
    bl PSMTXMultVec
lbl_800683E8:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_80068414
    lwz r3, 0x4(r30)
    lfs f0, 0xc(r3)
    stfs f0, 0x78(r1)
    lfs f0, 0x1c(r3)
    stfs f0, 0x7c(r1)
    lfs f0, 0x2c(r3)
    stfs f0, 0x80(r1)
    b lbl_8006843C
lbl_80068414:
    lfs f0, 0x20(r30)
    addi r4, r1, 0x78
    mr r5, r4
    stfs f0, 0x78(r1)
    lfs f0, 0x24(r30)
    stfs f0, 0x7c(r1)
    lfs f0, 0x28(r30)
    stfs f0, 0x80(r1)
    lwz r3, 0x4(r30)
    bl PSMTXMultVec
lbl_8006843C:
    lfs f1, 0x78(r1)
    addi r3, r1, 0x68
    lfs f0, 0x58(r1)
    lfs f3, 0x7c(r1)
    lfs f2, 0x5c(r1)
    fsubs f4, f1, f0
    lfs f1, 0x80(r1)
    lfs f0, 0x60(r1)
    fsubs f2, f3, f2
    stfs f4, 0x68(r1)
    fsubs f0, f1, f0
    stfs f2, 0x6c(r1)
    stfs f0, 0x70(r1)
    bl PSVECMag
    fcmpo cr0, f1, f31
    cror eq, lt, eq
    bne lbl_800684AC
    lfs f0, 0x68(r1)
    lfs f2, lbl_80278F5C(r2)
    fmuls f0, f0, f2
    stfs f0, 0x0(r31)
    lfs f0, 0x6c(r1)
    fmuls f0, f0, f2
    stfs f0, 0x4(r31)
    lfs f0, 0x70(r1)
    fmuls f0, f0, f2
    stfs f0, 0x8(r31)
    b lbl_80068640
lbl_800684AC:
    lfs f1, 0x58(r1)
    addi r3, r1, 0x68
    lfs f2, 0x88(r1)
    lfs f0, 0x78(r1)
    fsubs f6, f1, f2
    lfs f3, 0x5c(r1)
    lfs f1, 0x8c(r1)
    fsubs f2, f0, f2
    lfs f0, 0x7c(r1)
    fsubs f5, f3, f1
    fsubs f1, f0, f1
    lfs f3, 0x60(r1)
    lfs f4, 0x90(r1)
    lfs f0, 0x80(r1)
    fsubs f3, f3, f4
    stfs f6, 0x58(r1)
    fsubs f0, f0, f4
    stfs f5, 0x5c(r1)
    stfs f3, 0x60(r1)
    stfs f2, 0x68(r1)
    stfs f1, 0x6c(r1)
    stfs f0, 0x70(r1)
    bl PSVECMag
    fcmpo cr0, f1, f31
    cror eq, lt, eq
    bne lbl_80068540
    lfs f0, 0x68(r1)
    lfs f2, lbl_80278F5C(r2)
    fmuls f0, f0, f2
    stfs f0, 0x0(r31)
    lfs f0, 0x6c(r1)
    fmuls f0, f0, f2
    stfs f0, 0x4(r31)
    lfs f0, 0x70(r1)
    fmuls f0, f0, f2
    stfs f0, 0x8(r31)
    b lbl_80068640
lbl_80068540:
    lfs f0, 0x58(r1)
    lfs f1, lbl_80278F58(r2)
    fcmpu cr0, f0, f1
    bne lbl_80068570
    lfs f0, 0x5c(r1)
    fcmpu cr0, f0, f1
    bne lbl_80068570
    lfs f0, 0x60(r1)
    fcmpu cr0, f0, f1
    bne lbl_80068570
    li r3, 0x0
    b lbl_8006864C
lbl_80068570:
    lfs f1, 0x6c(r1)
    addi r3, r1, 0x58
    lfs f0, 0x5c(r1)
    lfs f2, 0x68(r1)
    fmuls f0, f1, f0
    lfs f1, 0x58(r1)
    lfs f4, 0x70(r1)
    lfs f3, 0x60(r1)
    fmadds f0, f2, f1, f0
    fmadds f30, f4, f3, f0
    bl PSVECSquareMag
    lfs f0, lbl_80278F58(r2)
    fcmpo cr0, f0, f30
    bge lbl_800685B0
    fcmpo cr0, f30, f1
    blt lbl_800685B8
lbl_800685B0:
    li r3, 0x0
    b lbl_8006864C
lbl_800685B8:
    fdivs f4, f30, f1
    lfs f0, 0x58(r1)
    lfs f2, 0x5c(r1)
    mr r3, r31
    lfs f1, 0x60(r1)
    lfs f3, 0x88(r1)
    fmuls f6, f0, f4
    lfs f0, 0x78(r1)
    fmuls f5, f2, f4
    lfs f2, 0x8c(r1)
    fmuls f4, f1, f4
    lfs f1, 0x90(r1)
    fadds f3, f6, f3
    stfs f6, 0x48(r1)
    fadds f2, f5, f2
    stfs f5, 0x4c(r1)
    fadds f1, f4, f1
    fsubs f0, f3, f0
    stfs f4, 0x50(r1)
    stfs f0, 0x0(r31)
    lfs f0, 0x7c(r1)
    stfs f3, 0x48(r1)
    fsubs f0, f2, f0
    stfs f2, 0x4c(r1)
    stfs f0, 0x4(r31)
    lfs f0, 0x80(r1)
    stfs f1, 0x50(r1)
    fsubs f0, f1, f0
    stfs f0, 0x8(r31)
    bl PSVECMag
    fcmpo cr0, f1, f31
    ble lbl_80068640
    li r3, 0x0
    b lbl_8006864C
lbl_80068640:
    fsubs f0, f31, f1
    li r3, 0x1
    stfs f0, 0xc(r31)
lbl_8006864C:
    psq_l f31, 0xc8(r1), 0, 0
    lfd f31, 0xc0(r1)
    psq_l f30, 0xb8(r1), 0, 0
    lfd f30, 0xb0(r1)
    lwz r31, 0xac(r1)
    lwz r30, 0xa8(r1)
    lwz r0, 0xd4(r1)
    lwz r29, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

asm void fn_80068678() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stw r31, 0x4c(r1)
    stw r30, 0x48(r1)
    stw r29, 0x44(r1)
    lwz r0, 0x0(r3)
    mr r29, r3
    mr r30, r4
    mr r31, r5
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_800686D0
    lwz r3, 0x4(r29)
    lfs f0, 0xc(r3)
    stfs f0, 0x30(r1)
    lfs f0, 0x1c(r3)
    stfs f0, 0x34(r1)
    lfs f0, 0x2c(r3)
    stfs f0, 0x38(r1)
    b lbl_800686F8
lbl_800686D0:
    lfs f0, 0x20(r29)
    addi r4, r1, 0x30
    mr r5, r4
    stfs f0, 0x30(r1)
    lfs f0, 0x24(r29)
    stfs f0, 0x34(r1)
    lfs f0, 0x28(r29)
    stfs f0, 0x38(r1)
    lwz r3, 0x4(r29)
    bl PSMTXMultVec
lbl_800686F8:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_80068724
    lwz r3, 0x4(r30)
    lfs f0, 0xc(r3)
    stfs f0, 0x20(r1)
    lfs f0, 0x1c(r3)
    stfs f0, 0x24(r1)
    lfs f0, 0x2c(r3)
    stfs f0, 0x28(r1)
    b lbl_8006874C
lbl_80068724:
    lfs f0, 0x20(r30)
    addi r4, r1, 0x20
    mr r5, r4
    stfs f0, 0x20(r1)
    lfs f0, 0x24(r30)
    stfs f0, 0x24(r1)
    lfs f0, 0x28(r30)
    stfs f0, 0x28(r1)
    lwz r3, 0x4(r30)
    bl PSMTXMultVec
lbl_8006874C:
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_8006877C
    li r3, 0x0
    bl fn_80062090
    lfs f2, 0x24(r1)
    lfs f0, 0x2c(r30)
    fsubs f0, f2, f0
    fcmpo cr0, f0, f1
    ble lbl_8006877C
    li r3, 0x0
    b lbl_8006888C
lbl_8006877C:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 14, 14
    beq lbl_800687AC
    li r3, 0x0
    bl fn_80062090
    lfs f2, 0x34(r1)
    lfs f0, 0x2c(r29)
    fsubs f0, f2, f0
    fcmpo cr0, f0, f1
    ble lbl_800687AC
    li r3, 0x0
    b lbl_8006888C
lbl_800687AC:
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 15, 15
    bne lbl_800687C0
    lfs f31, 0x2c(r29)
    b lbl_800687F0
lbl_800687C0:
    lfs f1, 0x2c(r29)
    addi r3, r1, 0x14
    lfs f0, lbl_80278F58(r2)
    mr r5, r3
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    stfs f0, 0x1c(r1)
    lwz r4, 0x4(r29)
    bl fn_80087EEC
    addi r3, r1, 0x14
    bl PSVECMag
    fmr f31, f1
lbl_800687F0:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 15, 15
    bne lbl_80068808
    lfs f0, 0x2c(r30)
    fadds f31, f31, f0
    b lbl_80068838
lbl_80068808:
    lfs f1, 0x2c(r30)
    addi r3, r1, 0x8
    lfs f0, lbl_80278F58(r2)
    mr r5, r3
    stfs f1, 0x8(r1)
    stfs f0, 0xc(r1)
    stfs f0, 0x10(r1)
    lwz r4, 0x4(r30)
    bl fn_80087EEC
    addi r3, r1, 0x8
    bl PSVECMag
    fadds f31, f31, f1
lbl_80068838:
    lfs f1, 0x30(r1)
    mr r3, r31
    lfs f0, 0x20(r1)
    fsubs f0, f1, f0
    stfs f0, 0x0(r31)
    lfs f1, 0x34(r1)
    lfs f0, 0x24(r1)
    fsubs f0, f1, f0
    stfs f0, 0x4(r31)
    lfs f1, 0x38(r1)
    lfs f0, 0x28(r1)
    fsubs f0, f1, f0
    stfs f0, 0x8(r31)
    bl PSVECMag
    fcmpo cr0, f1, f31
    ble lbl_80068880
    li r3, 0x0
    b lbl_8006888C
lbl_80068880:
    fsubs f0, f31, f1
    li r3, 0x1
    stfs f0, 0xc(r31)
lbl_8006888C:
    psq_l f31, 0x58(r1), 0, 0
    lwz r0, 0x64(r1)
    lfd f31, 0x50(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    lwz r29, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_800688B0() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r28, r3
    mr r29, r5
    li r31, 0x0
    lwz r0, 0x34(r3)
    lwz r30, 0x3c(r3)
    cmpwi r0, 0x0
    beq lbl_800688E4
    clrrwi. r0, r0, 31
    beq lbl_800688EC
lbl_800688E4:
    li r3, 0x0
    b lbl_80068B94
lbl_800688EC:
    lwz r3, 0x0(r29)
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_80068A10
    li r27, 0x0
    b lbl_80068A00
lbl_80068900:
    cmplw r29, r30
    lwz r3, 0x0(r30)
    beq lbl_800689F8
    clrlwi. r0, r3, 30
    bne lbl_800689F8
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_80068944
    lfs f0, lbl_80278F58(r2)
    mr r3, r29
    mr r4, r30
    addi r5, r30, 0x10
    stfs f0, 0x1c(r30)
    bl fn_80068678
    cmpwi r3, 0x0
    beq lbl_800689F8
    addi r31, r31, 0x1
    b lbl_800689F8
lbl_80068944:
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_8006899C
    lfs f0, lbl_80278F58(r2)
    mr r3, r30
    mr r4, r29
    addi r5, r30, 0x10
    stfs f0, 0x1c(r30)
    bl fn_800681F4
    cmpwi r3, 0x0
    beq lbl_80068970
    addi r31, r31, 0x1
lbl_80068970:
    lfs f0, 0x10(r30)
    lfs f1, lbl_80278F5C(r2)
    fmuls f0, f0, f1
    stfs f0, 0x10(r30)
    lfs f0, 0x14(r30)
    fmuls f0, f0, f1
    stfs f0, 0x14(r30)
    lfs f0, 0x18(r30)
    fmuls f0, f0, f1
    stfs f0, 0x18(r30)
    b lbl_800689F8
lbl_8006899C:
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_800689CC
    lfs f0, lbl_80278F58(r2)
    mr r3, r29
    mr r4, r30
    addi r5, r30, 0x10
    stfs f0, 0x1c(r30)
    bl fn_8006A48C
    cmpwi r3, 0x0
    beq lbl_800689F8
    addi r31, r31, 0x1
    b lbl_800689F8
lbl_800689CC:
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_800689F8
    lfs f0, lbl_80278F58(r2)
    mr r3, r29
    mr r4, r30
    addi r5, r30, 0x10
    stfs f0, 0x1c(r30)
    bl fn_8006A104
    cmpwi r3, 0x0
    beq lbl_800689F8
    addi r31, r31, 0x1
lbl_800689F8:
    addi r27, r27, 0x1
    addi r30, r30, 0x40
lbl_80068A00:
    lwz r0, 0x34(r28)
    cmpw r27, r0
    blt lbl_80068900
    b lbl_80068B90
lbl_80068A10:
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_80068B08
    li r27, 0x0
    b lbl_80068AF8
lbl_80068A20:
    cmplw r29, r30
    lwz r3, 0x0(r30)
    beq lbl_80068AF0
    clrlwi. r0, r3, 30
    bne lbl_80068AF0
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_80068A64
    lfs f0, lbl_80278F58(r2)
    mr r3, r29
    mr r4, r30
    addi r5, r30, 0x10
    stfs f0, 0x1c(r30)
    bl fn_80069D00
    cmpwi r3, 0x0
    beq lbl_80068AF0
    addi r31, r31, 0x1
    b lbl_80068AF0
lbl_80068A64:
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_80068A94
    lfs f0, lbl_80278F58(r2)
    mr r3, r29
    mr r4, r30
    addi r5, r30, 0x10
    stfs f0, 0x1c(r30)
    bl fn_80069D00
    cmpwi r3, 0x0
    beq lbl_80068AF0
    addi r31, r31, 0x1
    b lbl_80068AF0
lbl_80068A94:
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_80068AC4
    lfs f0, lbl_80278F58(r2)
    mr r3, r29
    mr r4, r30
    addi r5, r30, 0x10
    stfs f0, 0x1c(r30)
    bl fn_80069490
    cmpwi r3, 0x0
    beq lbl_80068AF0
    addi r31, r31, 0x1
    b lbl_80068AF0
lbl_80068AC4:
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_80068AF0
    lfs f0, lbl_80278F58(r2)
    mr r3, r29
    mr r4, r30
    addi r5, r30, 0x10
    stfs f0, 0x1c(r30)
    bl fn_80068D00
    cmpwi r3, 0x0
    beq lbl_80068AF0
    addi r31, r31, 0x1
lbl_80068AF0:
    addi r27, r27, 0x1
    addi r30, r30, 0x40
lbl_80068AF8:
    lwz r0, 0x34(r28)
    cmpw r27, r0
    blt lbl_80068A20
    b lbl_80068B90
lbl_80068B08:
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_80068B90
    li r27, 0x0
    b lbl_80068B84
lbl_80068B18:
    cmplw r29, r30
    lwz r3, 0x0(r30)
    beq lbl_80068B7C
    clrlwi. r0, r3, 30
    bne lbl_80068B7C
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_80068B7C
    lfs f0, lbl_80278F58(r2)
    mr r3, r30
    mr r4, r29
    addi r5, r30, 0x10
    stfs f0, 0x1c(r30)
    bl fn_8006A48C
    cmpwi r3, 0x0
    beq lbl_80068B7C
    lfs f0, 0x10(r30)
    addi r31, r31, 0x1
    fneg f0, f0
    stfs f0, 0x10(r30)
    lfs f0, 0x14(r30)
    fneg f0, f0
    stfs f0, 0x14(r30)
    lfs f0, 0x18(r30)
    fneg f0, f0
    stfs f0, 0x18(r30)
lbl_80068B7C:
    addi r27, r27, 0x1
    addi r30, r30, 0x40
lbl_80068B84:
    lwz r0, 0x34(r28)
    cmpw r27, r0
    blt lbl_80068B18
lbl_80068B90:
    mr r3, r31
lbl_80068B94:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void call_zz_80068bc8_() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_80068BC8
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80068BC8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lis r0, 0x200
    lwz r6, 0x0(r3)
    cmpw r6, r0
    beq lbl_80068C54
    bge lbl_80068C18
    lis r0, 0x80
    cmpw r6, r0
    beq lbl_80068C38
    bge lbl_80068C08
    lis r0, 0x40
    cmpw r6, r0
    beq lbl_80068CA8
    b lbl_80068CDC
lbl_80068C08:
    lis r0, 0x100
    cmpw r6, r0
    beq lbl_80068CC4
    b lbl_80068CDC
lbl_80068C18:
    lis r0, 0x800
    cmpw r6, r0
    beq lbl_80068C8C
    bge lbl_80068CDC
    lis r0, 0x400
    cmpw r6, r0
    beq lbl_80068C70
    b lbl_80068CDC
lbl_80068C38:
    lfs f2, 0x8(r4)
    lfs f1, 0x4(r4)
    lfs f0, 0x20(r3)
    stfs f0, 0x0(r5)
    stfs f1, 0x4(r5)
    stfs f2, 0x8(r5)
    b lbl_80068CDC
lbl_80068C54:
    lfs f2, 0x8(r4)
    lfs f1, 0x4(r4)
    lfs f0, 0x30(r3)
    stfs f0, 0x0(r5)
    stfs f1, 0x4(r5)
    stfs f2, 0x8(r5)
    b lbl_80068CDC
lbl_80068C70:
    lfs f2, 0x8(r4)
    lfs f1, 0x24(r3)
    lfs f0, 0x0(r4)
    stfs f0, 0x0(r5)
    stfs f1, 0x4(r5)
    stfs f2, 0x8(r5)
    b lbl_80068CDC
lbl_80068C8C:
    lfs f2, 0x8(r4)
    lfs f1, 0x34(r3)
    lfs f0, 0x0(r4)
    stfs f0, 0x0(r5)
    stfs f1, 0x4(r5)
    stfs f2, 0x8(r5)
    b lbl_80068CDC
lbl_80068CA8:
    lfs f2, 0x28(r3)
    lfs f1, 0x4(r4)
    lfs f0, 0x0(r4)
    stfs f0, 0x0(r5)
    stfs f1, 0x4(r5)
    stfs f2, 0x8(r5)
    b lbl_80068CDC
lbl_80068CC4:
    lfs f2, 0x38(r3)
    lfs f1, 0x4(r4)
    lfs f0, 0x0(r4)
    stfs f0, 0x0(r5)
    stfs f1, 0x4(r5)
    stfs f2, 0x8(r5)
lbl_80068CDC:
    lwz r3, 0x4(r3)
    cmplwi r3, 0x0
    beq lbl_80068CF0
    mr r4, r5
    bl PSMTXMultVec
lbl_80068CF0:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80068D00() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stmw r27, 0x5c(r1)
    mr r28, r4
    mr r27, r3
    addi r4, r1, 0x18
    mr r29, r5
    li r31, 0x0
    mr r5, r4
    li r30, 0x0
    lfs f0, 0x20(r3)
    stfs f0, 0x18(r1)
    lfs f0, 0x24(r3)
    stfs f0, 0x1c(r1)
    lfs f0, 0x28(r3)
    stfs f0, 0x20(r1)
    lfs f0, 0x30(r3)
    stfs f0, 0x8(r1)
    lfs f0, 0x34(r3)
    stfs f0, 0xc(r1)
    lfs f0, 0x38(r3)
    stfs f0, 0x10(r1)
    lwz r3, 0x4(r3)
    bl PSMTXMultVec
    lwz r4, 0x0(r27)
    rlwinm. r3, r4, 0, 3, 3
    beq lbl_80068D78
    rlwinm. r0, r4, 0, 2, 2
    bne lbl_80068DD0
lbl_80068D78:
    cmplwi r3, 0x0
    beq lbl_80068D9C
    lfs f0, 0x18(r1)
    stfs f0, 0x30(r27)
    lfs f0, 0x1c(r1)
    stfs f0, 0x34(r27)
    lfs f0, 0x20(r1)
    stfs f0, 0x38(r27)
    b lbl_80068DD0
lbl_80068D9C:
    lwz r3, 0xc(r27)
    cmplwi r3, 0x0
    beq lbl_80068DC0
    rlwinm. r0, r4, 0, 2, 2
    bne lbl_80068DC0
    addi r4, r1, 0x8
    mr r5, r4
    bl PSMTXMultVec
    b lbl_80068DD0
lbl_80068DC0:
    addi r4, r1, 0x8
    lwz r3, 0x4(r27)
    mr r5, r4
    bl PSMTXMultVec
lbl_80068DD0:
    lwz r3, 0x4(r28)
    cmplwi r3, 0x0
    beq lbl_80068E58
    lfs f2, 0x18(r1)
    addi r4, r1, 0x28
    lfs f1, 0xc(r3)
    lfs f4, 0x1c(r1)
    fsubs f5, f2, f1
    lfs f0, 0x8(r1)
    lfs f3, 0x20(r1)
    fsubs f2, f0, f1
    lfs f1, 0xc(r1)
    stfs f5, 0x18(r1)
    lfs f0, 0x10(r1)
    lfs f5, 0x1c(r3)
    fsubs f4, f4, f5
    fsubs f1, f1, f5
    stfs f4, 0x1c(r1)
    lfs f4, 0x2c(r3)
    fsubs f3, f3, f4
    stfs f2, 0x8(r1)
    fsubs f0, f0, f4
    stfs f1, 0xc(r1)
    stfs f3, 0x20(r1)
    stfs f0, 0x10(r1)
    bl PSMTXInverse
    addi r4, r1, 0x18
    addi r3, r1, 0x28
    mr r5, r4
    bl PSMTXMultVecSR
    addi r4, r1, 0x8
    addi r3, r1, 0x28
    mr r5, r4
    bl PSMTXMultVecSR
lbl_80068E58:
    lwz r4, 0x0(r28)
    rlwinm. r0, r4, 0, 11, 11
    beq lbl_80068F48
    lfs f1, 0x2c(r27)
    lfs f0, lbl_80278F58(r2)
    fcmpu cr0, f1, f0
    beq lbl_80068EBC
    lfs f0, 0x1c(r1)
    li r3, 0x0
    lfs f1, 0x24(r28)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_80068E90
    li r3, 0x1
lbl_80068E90:
    lfs f0, 0xc(r1)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_80068EA4
    addi r3, r3, 0x1
lbl_80068EA4:
    cmpwi r3, 0x0
    bne lbl_80068EB4
    li r30, 0x1
    b lbl_80068F48
lbl_80068EB4:
    cmpwi r3, 0x2
    beq lbl_80068F48
lbl_80068EBC:
    lfs f3, 0x1c(r1)
    lfs f1, 0x24(r28)
    lfs f0, 0xc(r1)
    fsubs f2, f1, f3
    lfs f4, 0x18(r1)
    fsubs f0, f0, f3
    lfs f3, 0x8(r1)
    lfs f6, 0x20(r1)
    lfs f1, 0x10(r1)
    fdivs f5, f2, f0
    lfs f0, 0x20(r28)
    fsubs f2, f3, f4
    fsubs f1, f1, f6
    fmadds f2, f2, f5, f4
    fmadds f1, f1, f5, f6
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_80068F48
    lfs f0, 0x30(r28)
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_80068F48
    lfs f0, 0x28(r28)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_80068F48
    lfs f0, 0x38(r28)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_80068F48
    stfs f2, 0x0(r29)
    oris r31, r31, 0x400
    lfs f0, 0x24(r28)
    stfs f0, 0x4(r29)
    stfs f1, 0x8(r29)
lbl_80068F48:
    rlwinm. r0, r4, 0, 10, 10
    beq lbl_80069034
    lfs f1, 0x2c(r27)
    lfs f0, lbl_80278F58(r2)
    fcmpu cr0, f1, f0
    beq lbl_80068FA8
    lfs f0, 0x1c(r1)
    li r3, 0x0
    lfs f1, 0x34(r28)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_80068F7C
    li r3, 0x1
lbl_80068F7C:
    lfs f0, 0xc(r1)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_80068F90
    addi r3, r3, 0x1
lbl_80068F90:
    cmpwi r3, 0x0
    bne lbl_80068FA0
    li r30, 0x1
    b lbl_80069034
lbl_80068FA0:
    cmpwi r3, 0x2
    beq lbl_80069034
lbl_80068FA8:
    lfs f3, 0x1c(r1)
    lfs f1, 0x34(r28)
    lfs f0, 0xc(r1)
    fsubs f2, f1, f3
    lfs f4, 0x18(r1)
    fsubs f0, f0, f3
    lfs f3, 0x8(r1)
    lfs f6, 0x20(r1)
    lfs f1, 0x10(r1)
    fdivs f5, f2, f0
    lfs f0, 0x20(r28)
    fsubs f2, f3, f4
    fsubs f1, f1, f6
    fmadds f2, f2, f5, f4
    fmadds f1, f1, f5, f6
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_80069034
    lfs f0, 0x30(r28)
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_80069034
    lfs f0, 0x28(r28)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_80069034
    lfs f0, 0x38(r28)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_80069034
    stfs f2, 0x0(r29)
    oris r31, r31, 0x800
    lfs f0, 0x34(r28)
    stfs f0, 0x4(r29)
    stfs f1, 0x8(r29)
lbl_80069034:
    rlwinm. r0, r4, 0, 15, 15
    beq lbl_80069120
    lfs f1, 0x2c(r27)
    lfs f0, lbl_80278F58(r2)
    fcmpu cr0, f1, f0
    beq lbl_80069094
    lfs f0, 0x20(r1)
    li r3, 0x0
    lfs f1, 0x28(r28)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_80069068
    li r3, 0x1
lbl_80069068:
    lfs f0, 0x10(r1)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_8006907C
    addi r3, r3, 0x1
lbl_8006907C:
    cmpwi r3, 0x0
    bne lbl_8006908C
    li r30, 0x1
    b lbl_80069120
lbl_8006908C:
    cmpwi r3, 0x2
    beq lbl_80069120
lbl_80069094:
    lfs f3, 0x20(r1)
    lfs f1, 0x28(r28)
    lfs f0, 0x10(r1)
    fsubs f2, f1, f3
    lfs f4, 0x18(r1)
    fsubs f0, f0, f3
    lfs f3, 0x8(r1)
    lfs f6, 0x1c(r1)
    lfs f1, 0xc(r1)
    fdivs f5, f2, f0
    lfs f0, 0x20(r28)
    fsubs f2, f3, f4
    fsubs f1, f1, f6
    fmadds f2, f2, f5, f4
    fmadds f1, f1, f5, f6
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_80069120
    lfs f0, 0x30(r28)
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_80069120
    lfs f0, 0x24(r28)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_80069120
    lfs f0, 0x34(r28)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_80069120
    stfs f2, 0x0(r29)
    oris r31, r31, 0x40
    stfs f1, 0x4(r29)
    lfs f0, 0x28(r28)
    stfs f0, 0x8(r29)
lbl_80069120:
    rlwinm. r0, r4, 0, 13, 13
    beq lbl_8006920C
    lfs f1, 0x2c(r27)
    lfs f0, lbl_80278F58(r2)
    fcmpu cr0, f1, f0
    beq lbl_80069180
    lfs f0, 0x20(r1)
    li r3, 0x0
    lfs f1, 0x38(r28)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_80069154
    li r3, 0x1
lbl_80069154:
    lfs f0, 0x10(r1)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_80069168
    addi r3, r3, 0x1
lbl_80069168:
    cmpwi r3, 0x0
    bne lbl_80069178
    li r30, 0x1
    b lbl_8006920C
lbl_80069178:
    cmpwi r3, 0x2
    beq lbl_8006920C
lbl_80069180:
    lfs f3, 0x20(r1)
    lfs f1, 0x38(r28)
    lfs f0, 0x10(r1)
    fsubs f2, f1, f3
    lfs f4, 0x18(r1)
    fsubs f0, f0, f3
    lfs f3, 0x8(r1)
    lfs f6, 0x1c(r1)
    lfs f1, 0xc(r1)
    fdivs f5, f2, f0
    lfs f0, 0x20(r28)
    fsubs f2, f3, f4
    fsubs f1, f1, f6
    fmadds f2, f2, f5, f4
    fmadds f1, f1, f5, f6
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_8006920C
    lfs f0, 0x30(r28)
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_8006920C
    lfs f0, 0x24(r28)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_8006920C
    lfs f0, 0x34(r28)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_8006920C
    stfs f2, 0x0(r29)
    oris r31, r31, 0x100
    stfs f1, 0x4(r29)
    lfs f0, 0x38(r28)
    stfs f0, 0x8(r29)
lbl_8006920C:
    rlwinm. r0, r4, 0, 14, 14
    beq lbl_800692F4
    lfs f1, 0x2c(r27)
    lfs f0, lbl_80278F58(r2)
    fcmpu cr0, f1, f0
    beq lbl_8006926C
    lfs f0, 0x18(r1)
    li r3, 0x0
    lfs f1, 0x20(r28)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_80069240
    li r3, 0x1
lbl_80069240:
    lfs f0, 0x8(r1)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_80069254
    addi r3, r3, 0x1
lbl_80069254:
    cmpwi r3, 0x0
    bne lbl_80069264
    li r30, 0x1
    b lbl_800692F4
lbl_80069264:
    cmpwi r3, 0x2
    beq lbl_800692F4
lbl_8006926C:
    lfs f1, 0x18(r1)
    lfs f7, 0x20(r28)
    lfs f0, 0x8(r1)
    fsubs f2, f7, f1
    lfs f4, 0x1c(r1)
    fsubs f0, f0, f1
    lfs f3, 0xc(r1)
    lfs f6, 0x20(r1)
    lfs f1, 0x10(r1)
    fdivs f5, f2, f0
    lfs f0, 0x24(r28)
    fsubs f2, f3, f4
    fsubs f1, f1, f6
    fmadds f2, f2, f5, f4
    fmadds f1, f1, f5, f6
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_800692F4
    lfs f0, 0x34(r28)
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_800692F4
    lfs f0, 0x28(r28)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_800692F4
    lfs f0, 0x38(r28)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_800692F4
    stfs f7, 0x0(r29)
    oris r31, r31, 0x80
    stfs f2, 0x4(r29)
    stfs f1, 0x8(r29)
lbl_800692F4:
    rlwinm. r0, r4, 0, 12, 12
    beq lbl_800693DC
    lfs f1, 0x2c(r27)
    lfs f0, lbl_80278F58(r2)
    fcmpu cr0, f1, f0
    beq lbl_80069354
    lfs f0, 0x18(r1)
    li r3, 0x0
    lfs f1, 0x30(r28)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_80069328
    li r3, 0x1
lbl_80069328:
    lfs f0, 0x8(r1)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_8006933C
    addi r3, r3, 0x1
lbl_8006933C:
    cmpwi r3, 0x0
    bne lbl_8006934C
    li r30, 0x1
    b lbl_800693DC
lbl_8006934C:
    cmpwi r3, 0x2
    beq lbl_800693DC
lbl_80069354:
    lfs f1, 0x18(r1)
    lfs f7, 0x30(r28)
    lfs f0, 0x8(r1)
    fsubs f2, f7, f1
    lfs f4, 0x1c(r1)
    fsubs f0, f0, f1
    lfs f3, 0xc(r1)
    lfs f6, 0x20(r1)
    lfs f1, 0x10(r1)
    fdivs f5, f2, f0
    lfs f0, 0x24(r28)
    fsubs f2, f3, f4
    fsubs f1, f1, f6
    fmadds f2, f2, f5, f4
    fmadds f1, f1, f5, f6
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_800693DC
    lfs f0, 0x34(r28)
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_800693DC
    lfs f0, 0x28(r28)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_800693DC
    lfs f0, 0x38(r28)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_800693DC
    stfs f7, 0x0(r29)
    oris r31, r31, 0x200
    stfs f2, 0x4(r29)
    stfs f1, 0x8(r29)
lbl_800693DC:
    lfs f1, 0x2c(r27)
    lfs f0, lbl_80278F58(r2)
    fcmpu cr0, f1, f0
    beq lbl_80069404
    cmpwi r31, 0x0
    bne lbl_80069404
    cmpwi r30, 0x0
    bne lbl_80069404
    li r3, 0x0
    b lbl_8006947C
lbl_80069404:
    lwz r3, 0x4(r28)
    cmplwi r3, 0x0
    beq lbl_80069458
    mr r4, r29
    mr r5, r29
    bl PSMTXMultVecSR
    lwz r3, 0x4(r28)
    lfs f1, 0x0(r29)
    lfs f0, 0xc(r3)
    fadds f0, f1, f0
    stfs f0, 0x0(r29)
    lwz r3, 0x4(r28)
    lfs f1, 0x4(r29)
    lfs f0, 0x1c(r3)
    fadds f0, f1, f0
    stfs f0, 0x4(r29)
    lwz r3, 0x4(r28)
    lfs f1, 0x8(r29)
    lfs f0, 0x2c(r3)
    fadds f0, f1, f0
    stfs f0, 0x8(r29)
lbl_80069458:
    lwz r0, 0x0(r28)
    li r3, 0x1
    lfs f0, lbl_80278F60(r2)
    rlwinm r0, r0, 0, 10, 3
    stw r0, 0x0(r28)
    lwz r0, 0x0(r28)
    or r0, r0, r31
    stw r0, 0x0(r28)
    stfs f0, 0xc(r29)
lbl_8006947C:
    lmw r27, 0x5c(r1)
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void fn_80069490() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    stmw r27, 0x7c(r1)
    mr r27, r3
    lis r3, lbl_802013A0@ha
    mr r28, r4
    addi r10, r3, lbl_802013A0@l
    addi r4, r1, 0x18
    mr r29, r5
    li r31, 0x0
    mr r5, r4
    li r30, 0x0
    lfs f0, 0x20(r27)
    lwz r9, 0x0(r10)
    stfs f0, 0x18(r1)
    lwz r8, 0x4(r10)
    lfs f0, 0x24(r27)
    lwz r7, 0x8(r10)
    stfs f0, 0x1c(r1)
    lwz r3, 0xc(r10)
    lfs f0, 0x28(r27)
    lwz r6, 0x10(r10)
    stfs f0, 0x20(r1)
    lwz r0, 0x14(r10)
    lfs f0, 0x30(r27)
    stw r9, 0x28(r1)
    stfs f0, 0x8(r1)
    lfs f0, 0x34(r27)
    stw r8, 0x2c(r1)
    stfs f0, 0xc(r1)
    lfs f0, 0x38(r27)
    stw r7, 0x30(r1)
    stfs f0, 0x10(r1)
    stw r3, 0x34(r1)
    lwz r3, 0x4(r27)
    stw r6, 0x38(r1)
    stw r0, 0x3c(r1)
    bl PSMTXMultVec
    lwz r4, 0x0(r27)
    rlwinm. r3, r4, 0, 3, 3
    beq lbl_80069540
    rlwinm. r0, r4, 0, 2, 2
    bne lbl_80069598
lbl_80069540:
    cmplwi r3, 0x0
    beq lbl_80069564
    lfs f0, 0x18(r1)
    stfs f0, 0x30(r27)
    lfs f0, 0x1c(r1)
    stfs f0, 0x34(r27)
    lfs f0, 0x20(r1)
    stfs f0, 0x38(r27)
    b lbl_80069598
lbl_80069564:
    lwz r3, 0xc(r27)
    cmplwi r3, 0x0
    beq lbl_80069588
    rlwinm. r0, r4, 0, 2, 2
    bne lbl_80069588
    addi r4, r1, 0x8
    mr r5, r4
    bl PSMTXMultVec
    b lbl_80069598
lbl_80069588:
    addi r4, r1, 0x8
    lwz r3, 0x4(r27)
    mr r5, r4
    bl PSMTXMultVec
lbl_80069598:
    lwz r3, 0x4(r28)
    cmplwi r3, 0x0
    beq lbl_80069620
    lfs f2, 0x18(r1)
    addi r4, r1, 0x40
    lfs f1, 0xc(r3)
    lfs f4, 0x1c(r1)
    fsubs f5, f2, f1
    lfs f0, 0x8(r1)
    lfs f3, 0x20(r1)
    fsubs f2, f0, f1
    lfs f1, 0xc(r1)
    stfs f5, 0x18(r1)
    lfs f0, 0x10(r1)
    lfs f5, 0x1c(r3)
    fsubs f4, f4, f5
    fsubs f1, f1, f5
    stfs f4, 0x1c(r1)
    lfs f4, 0x2c(r3)
    fsubs f3, f3, f4
    stfs f2, 0x8(r1)
    fsubs f0, f0, f4
    stfs f1, 0xc(r1)
    stfs f3, 0x20(r1)
    stfs f0, 0x10(r1)
    bl PSMTXInverse
    addi r4, r1, 0x18
    addi r3, r1, 0x40
    mr r5, r4
    bl PSMTXMultVecSR
    addi r4, r1, 0x8
    addi r3, r1, 0x40
    mr r5, r4
    bl PSMTXMultVecSR
lbl_80069620:
    lfs f7, 0x2c(r27)
    lfs f0, lbl_80278F58(r2)
    fcmpu cr0, f7, f0
    beq lbl_800697F4
    lfs f1, 0x18(r1)
    lfs f0, 0x20(r28)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_80069650
    lwz r3, 0x28(r1)
    addi r0, r3, 0x1
    stw r0, 0x28(r1)
lbl_80069650:
    lfs f2, 0x8(r1)
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_8006966C
    lwz r3, 0x28(r1)
    addi r0, r3, 0x1
    stw r0, 0x28(r1)
lbl_8006966C:
    lwz r0, 0x28(r1)
    cmpwi r0, 0x2
    bne lbl_80069680
    li r3, 0x0
    b lbl_80069CEC
lbl_80069680:
    lfs f0, 0x30(r28)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_8006969C
    lwz r3, 0x2c(r1)
    addi r0, r3, 0x1
    stw r0, 0x2c(r1)
lbl_8006969C:
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_800696B4
    lwz r3, 0x2c(r1)
    addi r0, r3, 0x1
    stw r0, 0x2c(r1)
lbl_800696B4:
    lwz r0, 0x2c(r1)
    cmpwi r0, 0x2
    bne lbl_800696C8
    li r3, 0x0
    b lbl_80069CEC
lbl_800696C8:
    lfs f2, 0x1c(r1)
    lfs f0, 0x24(r28)
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_800696E8
    lwz r3, 0x30(r1)
    addi r0, r3, 0x1
    stw r0, 0x30(r1)
lbl_800696E8:
    lfs f3, 0xc(r1)
    fcmpo cr0, f3, f0
    cror eq, lt, eq
    bne lbl_80069704
    lwz r3, 0x30(r1)
    addi r0, r3, 0x1
    stw r0, 0x30(r1)
lbl_80069704:
    lwz r0, 0x30(r1)
    cmpwi r0, 0x2
    bne lbl_80069718
    li r3, 0x0
    b lbl_80069CEC
lbl_80069718:
    lfs f0, 0x34(r28)
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_80069734
    lwz r3, 0x34(r1)
    addi r0, r3, 0x1
    stw r0, 0x34(r1)
lbl_80069734:
    fcmpo cr0, f3, f0
    cror eq, gt, eq
    bne lbl_8006974C
    lwz r3, 0x34(r1)
    addi r0, r3, 0x1
    stw r0, 0x34(r1)
lbl_8006974C:
    lwz r0, 0x34(r1)
    cmpwi r0, 0x2
    bne lbl_80069760
    li r3, 0x0
    b lbl_80069CEC
lbl_80069760:
    lfs f0, 0x28(r28)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_8006977C
    lwz r3, 0x38(r1)
    addi r0, r3, 0x1
    stw r0, 0x38(r1)
lbl_8006977C:
    lfs f2, 0x10(r1)
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_80069798
    lwz r3, 0x38(r1)
    addi r0, r3, 0x1
    stw r0, 0x38(r1)
lbl_80069798:
    lwz r0, 0x38(r1)
    cmpwi r0, 0x2
    bne lbl_800697AC
    li r3, 0x0
    b lbl_80069CEC
lbl_800697AC:
    lfs f0, 0x38(r28)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_800697C8
    lwz r3, 0x3c(r1)
    addi r0, r3, 0x1
    stw r0, 0x3c(r1)
lbl_800697C8:
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_800697E0
    lwz r3, 0x3c(r1)
    addi r0, r3, 0x1
    stw r0, 0x3c(r1)
lbl_800697E0:
    lwz r0, 0x3c(r1)
    cmpwi r0, 0x2
    bne lbl_800697F4
    li r3, 0x0
    b lbl_80069CEC
lbl_800697F4:
    lwz r3, 0x0(r28)
    rlwinm. r0, r3, 0, 11, 11
    beq lbl_800698AC
    lfs f3, 0x1c(r1)
    lfs f1, 0x24(r28)
    lfs f0, 0xc(r1)
    fsubs f2, f1, f3
    lfs f4, 0x18(r1)
    fsubs f0, f0, f3
    lfs f3, 0x8(r1)
    lfs f6, 0x20(r1)
    lfs f1, 0x10(r1)
    fdivs f5, f2, f0
    lfs f0, 0x20(r28)
    fsubs f2, f3, f4
    fsubs f1, f1, f6
    fmadds f2, f2, f5, f4
    fmadds f1, f1, f5, f6
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_800698AC
    lfs f0, 0x30(r28)
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_800698AC
    lfs f0, 0x28(r28)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_800698AC
    lfs f0, 0x38(r28)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_800698AC
    lfs f0, lbl_80278F58(r2)
    fcmpu cr0, f7, f0
    beq lbl_80069898
    lwz r0, 0x30(r1)
    cmpwi r0, 0x0
    bne lbl_80069898
    li r30, 0x1
    b lbl_800698AC
lbl_80069898:
    stfs f2, 0x0(r29)
    oris r31, r31, 0x400
    lfs f0, 0x24(r28)
    stfs f0, 0x4(r29)
    stfs f1, 0x8(r29)
lbl_800698AC:
    rlwinm. r0, r3, 0, 10, 10
    beq lbl_80069964
    lfs f3, 0x1c(r1)
    lfs f1, 0x34(r28)
    lfs f0, 0xc(r1)
    fsubs f2, f1, f3
    lfs f4, 0x18(r1)
    fsubs f0, f0, f3
    lfs f3, 0x8(r1)
    lfs f6, 0x20(r1)
    lfs f1, 0x10(r1)
    fdivs f5, f2, f0
    lfs f0, 0x20(r28)
    fsubs f2, f3, f4
    fsubs f1, f1, f6
    fmadds f2, f2, f5, f4
    fmadds f3, f1, f5, f6
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_80069964
    lfs f0, 0x30(r28)
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_80069964
    lfs f0, 0x28(r28)
    fcmpo cr0, f3, f0
    cror eq, gt, eq
    bne lbl_80069964
    lfs f0, 0x38(r28)
    fcmpo cr0, f3, f0
    cror eq, lt, eq
    bne lbl_80069964
    lfs f1, 0x2c(r27)
    lfs f0, lbl_80278F58(r2)
    fcmpu cr0, f1, f0
    beq lbl_80069950
    lwz r0, 0x34(r1)
    cmpwi r0, 0x0
    bne lbl_80069950
    li r30, 0x1
    b lbl_80069964
lbl_80069950:
    stfs f2, 0x0(r29)
    oris r31, r31, 0x800
    lfs f0, 0x34(r28)
    stfs f0, 0x4(r29)
    stfs f3, 0x8(r29)
lbl_80069964:
    rlwinm. r0, r3, 0, 15, 15
    beq lbl_80069A1C
    lfs f3, 0x20(r1)
    lfs f1, 0x28(r28)
    lfs f0, 0x10(r1)
    fsubs f2, f1, f3
    lfs f4, 0x18(r1)
    fsubs f0, f0, f3
    lfs f3, 0x8(r1)
    lfs f6, 0x1c(r1)
    lfs f1, 0xc(r1)
    fdivs f5, f2, f0
    lfs f0, 0x20(r28)
    fsubs f2, f3, f4
    fsubs f1, f1, f6
    fmadds f2, f2, f5, f4
    fmadds f3, f1, f5, f6
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_80069A1C
    lfs f0, 0x30(r28)
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_80069A1C
    lfs f0, 0x24(r28)
    fcmpo cr0, f3, f0
    cror eq, gt, eq
    bne lbl_80069A1C
    lfs f0, 0x34(r28)
    fcmpo cr0, f3, f0
    cror eq, lt, eq
    bne lbl_80069A1C
    lfs f1, 0x2c(r27)
    lfs f0, lbl_80278F58(r2)
    fcmpu cr0, f1, f0
    beq lbl_80069A08
    lwz r0, 0x38(r1)
    cmpwi r0, 0x0
    bne lbl_80069A08
    li r30, 0x1
    b lbl_80069A1C
lbl_80069A08:
    stfs f2, 0x0(r29)
    oris r31, r31, 0x40
    stfs f3, 0x4(r29)
    lfs f0, 0x28(r28)
    stfs f0, 0x8(r29)
lbl_80069A1C:
    rlwinm. r0, r3, 0, 13, 13
    beq lbl_80069AD4
    lfs f3, 0x20(r1)
    lfs f1, 0x38(r28)
    lfs f0, 0x10(r1)
    fsubs f2, f1, f3
    lfs f4, 0x18(r1)
    fsubs f0, f0, f3
    lfs f3, 0x8(r1)
    lfs f6, 0x1c(r1)
    lfs f1, 0xc(r1)
    fdivs f5, f2, f0
    lfs f0, 0x20(r28)
    fsubs f2, f3, f4
    fsubs f1, f1, f6
    fmadds f2, f2, f5, f4
    fmadds f3, f1, f5, f6
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_80069AD4
    lfs f0, 0x30(r28)
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_80069AD4
    lfs f0, 0x24(r28)
    fcmpo cr0, f3, f0
    cror eq, gt, eq
    bne lbl_80069AD4
    lfs f0, 0x34(r28)
    fcmpo cr0, f3, f0
    cror eq, lt, eq
    bne lbl_80069AD4
    lfs f1, 0x2c(r27)
    lfs f0, lbl_80278F58(r2)
    fcmpu cr0, f1, f0
    beq lbl_80069AC0
    lwz r0, 0x3c(r1)
    cmpwi r0, 0x0
    bne lbl_80069AC0
    li r30, 0x1
    b lbl_80069AD4
lbl_80069AC0:
    stfs f2, 0x0(r29)
    oris r31, r31, 0x100
    stfs f3, 0x4(r29)
    lfs f0, 0x38(r28)
    stfs f0, 0x8(r29)
lbl_80069AD4:
    rlwinm. r0, r3, 0, 14, 14
    beq lbl_80069B88
    lfs f1, 0x18(r1)
    lfs f7, 0x20(r28)
    lfs f0, 0x8(r1)
    fsubs f2, f7, f1
    lfs f4, 0x1c(r1)
    fsubs f0, f0, f1
    lfs f3, 0xc(r1)
    lfs f6, 0x20(r1)
    lfs f1, 0x10(r1)
    fdivs f5, f2, f0
    lfs f0, 0x24(r28)
    fsubs f2, f3, f4
    fsubs f1, f1, f6
    fmadds f3, f2, f5, f4
    fmadds f2, f1, f5, f6
    fcmpo cr0, f3, f0
    cror eq, gt, eq
    bne lbl_80069B88
    lfs f0, 0x34(r28)
    fcmpo cr0, f3, f0
    cror eq, lt, eq
    bne lbl_80069B88
    lfs f0, 0x28(r28)
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_80069B88
    lfs f0, 0x38(r28)
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_80069B88
    lfs f1, 0x2c(r27)
    lfs f0, lbl_80278F58(r2)
    fcmpu cr0, f1, f0
    beq lbl_80069B78
    lwz r0, 0x28(r1)
    cmpwi r0, 0x0
    bne lbl_80069B78
    li r30, 0x1
    b lbl_80069B88
lbl_80069B78:
    stfs f7, 0x0(r29)
    oris r31, r31, 0x80
    stfs f3, 0x4(r29)
    stfs f2, 0x8(r29)
lbl_80069B88:
    rlwinm. r0, r3, 0, 12, 12
    beq lbl_80069C3C
    lfs f1, 0x18(r1)
    lfs f7, 0x30(r28)
    lfs f0, 0x8(r1)
    fsubs f2, f7, f1
    lfs f4, 0x1c(r1)
    fsubs f0, f0, f1
    lfs f3, 0xc(r1)
    lfs f6, 0x20(r1)
    lfs f1, 0x10(r1)
    fdivs f5, f2, f0
    lfs f0, 0x24(r28)
    fsubs f2, f3, f4
    fsubs f1, f1, f6
    fmadds f3, f2, f5, f4
    fmadds f2, f1, f5, f6
    fcmpo cr0, f3, f0
    cror eq, gt, eq
    bne lbl_80069C3C
    lfs f0, 0x34(r28)
    fcmpo cr0, f3, f0
    cror eq, lt, eq
    bne lbl_80069C3C
    lfs f0, 0x28(r28)
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_80069C3C
    lfs f0, 0x38(r28)
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_80069C3C
    lfs f1, 0x2c(r27)
    lfs f0, lbl_80278F58(r2)
    fcmpu cr0, f1, f0
    beq lbl_80069C2C
    lwz r0, 0x2c(r1)
    cmpwi r0, 0x0
    bne lbl_80069C2C
    li r30, 0x1
    b lbl_80069C3C
lbl_80069C2C:
    stfs f7, 0x0(r29)
    oris r31, r31, 0x200
    stfs f3, 0x4(r29)
    stfs f2, 0x8(r29)
lbl_80069C3C:
    lfs f1, 0x2c(r27)
    lfs f0, lbl_80278F58(r2)
    fcmpu cr0, f1, f0
    beq lbl_80069C64
    cmpwi r31, 0x0
    bne lbl_80069C74
    cmpwi r30, 0x0
    bne lbl_80069C74
    li r3, 0x0
    b lbl_80069CEC
lbl_80069C64:
    cmpwi r31, 0x0
    bne lbl_80069C74
    li r3, 0x0
    b lbl_80069CEC
lbl_80069C74:
    lwz r3, 0x4(r28)
    cmplwi r3, 0x0
    beq lbl_80069CC8
    mr r4, r29
    mr r5, r29
    bl PSMTXMultVecSR
    lwz r3, 0x4(r28)
    lfs f1, 0x0(r29)
    lfs f0, 0xc(r3)
    fadds f0, f1, f0
    stfs f0, 0x0(r29)
    lwz r3, 0x4(r28)
    lfs f1, 0x4(r29)
    lfs f0, 0x1c(r3)
    fadds f0, f1, f0
    stfs f0, 0x4(r29)
    lwz r3, 0x4(r28)
    lfs f1, 0x8(r29)
    lfs f0, 0x2c(r3)
    fadds f0, f1, f0
    stfs f0, 0x8(r29)
lbl_80069CC8:
    lwz r0, 0x0(r28)
    li r3, 0x1
    lfs f0, lbl_80278F60(r2)
    rlwinm r0, r0, 0, 10, 3
    stw r0, 0x0(r28)
    lwz r0, 0x0(r28)
    or r0, r0, r31
    stw r0, 0x0(r28)
    stfs f0, 0xc(r29)
lbl_80069CEC:
    lmw r27, 0x7c(r1)
    lwz r0, 0x94(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void fn_80069D00() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stfd f31, 0xa0(r1)
    psq_st f31, 0xa8(r1), 0, 0
    stfd f30, 0x90(r1)
    psq_st f30, 0x98(r1), 0, 0
    stw r31, 0x8c(r1)
    stw r30, 0x88(r1)
    stw r29, 0x84(r1)
    lwz r0, 0x0(r3)
    mr r29, r3
    mr r30, r4
    mr r31, r5
    rlwinm. r0, r0, 0, 15, 15
    bne lbl_80069D48
    lfs f31, 0x2c(r29)
    b lbl_80069D7C
lbl_80069D48:
    lfs f1, 0x2c(r29)
    addi r3, r1, 0x18
    lfs f0, lbl_80278F58(r2)
    mr r5, r3
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    stfs f0, 0x20(r1)
    stfs f0, 0x24(r1)
    lwz r4, 0x4(r29)
    bl fn_80087EEC
    addi r3, r1, 0x18
    bl PSVECMag
    fmr f31, f1
lbl_80069D7C:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 15, 15
    bne lbl_80069D94
    lfs f0, 0x2c(r30)
    fadds f31, f31, f0
    b lbl_80069DC8
lbl_80069D94:
    lfs f1, 0x2c(r30)
    addi r3, r1, 0x8
    lfs f0, lbl_80278F58(r2)
    mr r5, r3
    stfs f1, 0x8(r1)
    stfs f0, 0xc(r1)
    stfs f0, 0x10(r1)
    stfs f0, 0x14(r1)
    lwz r4, 0x4(r30)
    bl fn_80087EEC
    addi r3, r1, 0x8
    bl PSVECMag
    fadds f31, f31, f1
lbl_80069DC8:
    lfs f0, 0x20(r29)
    addi r4, r1, 0x68
    mr r5, r4
    stfs f0, 0x68(r1)
    lfs f0, 0x24(r29)
    stfs f0, 0x6c(r1)
    lfs f0, 0x28(r29)
    stfs f0, 0x70(r1)
    lfs f0, 0x30(r29)
    stfs f0, 0x38(r1)
    lfs f0, 0x34(r29)
    stfs f0, 0x3c(r1)
    lfs f0, 0x38(r29)
    stfs f0, 0x40(r1)
    lwz r3, 0x4(r29)
    bl PSMTXMultVec
    lwz r4, 0x0(r29)
    rlwinm. r3, r4, 0, 3, 3
    beq lbl_80069E1C
    rlwinm. r0, r4, 0, 2, 2
    bne lbl_80069E74
lbl_80069E1C:
    cmplwi r3, 0x0
    beq lbl_80069E40
    lfs f0, 0x68(r1)
    stfs f0, 0x30(r29)
    lfs f0, 0x6c(r1)
    stfs f0, 0x34(r29)
    lfs f0, 0x70(r1)
    stfs f0, 0x38(r29)
    b lbl_80069E74
lbl_80069E40:
    lwz r3, 0xc(r29)
    cmplwi r3, 0x0
    beq lbl_80069E64
    rlwinm. r0, r4, 0, 2, 2
    bne lbl_80069E64
    addi r4, r1, 0x38
    mr r5, r4
    bl PSMTXMultVec
    b lbl_80069E74
lbl_80069E64:
    addi r4, r1, 0x38
    lwz r3, 0x4(r29)
    mr r5, r4
    bl PSMTXMultVec
lbl_80069E74:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_80069EA0
    lwz r3, 0x4(r30)
    lfs f0, 0xc(r3)
    stfs f0, 0x58(r1)
    lfs f0, 0x1c(r3)
    stfs f0, 0x5c(r1)
    lfs f0, 0x2c(r3)
    stfs f0, 0x60(r1)
    b lbl_80069EC8
lbl_80069EA0:
    lfs f0, 0x20(r30)
    addi r4, r1, 0x58
    mr r5, r4
    stfs f0, 0x58(r1)
    lfs f0, 0x24(r30)
    stfs f0, 0x5c(r1)
    lfs f0, 0x28(r30)
    stfs f0, 0x60(r1)
    lwz r3, 0x4(r30)
    bl PSMTXMultVec
lbl_80069EC8:
    lfs f1, 0x58(r1)
    addi r3, r1, 0x48
    lfs f0, 0x38(r1)
    lfs f3, 0x5c(r1)
    lfs f2, 0x3c(r1)
    fsubs f4, f1, f0
    lfs f1, 0x60(r1)
    lfs f0, 0x40(r1)
    fsubs f2, f3, f2
    stfs f4, 0x48(r1)
    fsubs f0, f1, f0
    stfs f2, 0x4c(r1)
    stfs f0, 0x50(r1)
    bl PSVECMag
    fcmpo cr0, f1, f31
    cror eq, lt, eq
    bne lbl_80069F38
    lfs f0, 0x48(r1)
    lfs f2, lbl_80278F5C(r2)
    fmuls f0, f0, f2
    stfs f0, 0x0(r31)
    lfs f0, 0x4c(r1)
    fmuls f0, f0, f2
    stfs f0, 0x4(r31)
    lfs f0, 0x50(r1)
    fmuls f0, f0, f2
    stfs f0, 0x8(r31)
    b lbl_8006A0CC
lbl_80069F38:
    lfs f1, 0x38(r1)
    addi r3, r1, 0x48
    lfs f2, 0x68(r1)
    lfs f0, 0x58(r1)
    fsubs f6, f1, f2
    lfs f3, 0x3c(r1)
    lfs f1, 0x6c(r1)
    fsubs f2, f0, f2
    lfs f0, 0x5c(r1)
    fsubs f5, f3, f1
    fsubs f1, f0, f1
    lfs f3, 0x40(r1)
    lfs f4, 0x70(r1)
    lfs f0, 0x60(r1)
    fsubs f3, f3, f4
    stfs f6, 0x38(r1)
    fsubs f0, f0, f4
    stfs f5, 0x3c(r1)
    stfs f3, 0x40(r1)
    stfs f2, 0x48(r1)
    stfs f1, 0x4c(r1)
    stfs f0, 0x50(r1)
    bl PSVECMag
    fcmpo cr0, f1, f31
    cror eq, lt, eq
    bne lbl_80069FCC
    lfs f0, 0x48(r1)
    lfs f2, lbl_80278F5C(r2)
    fmuls f0, f0, f2
    stfs f0, 0x0(r31)
    lfs f0, 0x4c(r1)
    fmuls f0, f0, f2
    stfs f0, 0x4(r31)
    lfs f0, 0x50(r1)
    fmuls f0, f0, f2
    stfs f0, 0x8(r31)
    b lbl_8006A0CC
lbl_80069FCC:
    lfs f0, 0x38(r1)
    lfs f1, lbl_80278F58(r2)
    fcmpu cr0, f0, f1
    bne lbl_80069FFC
    lfs f0, 0x3c(r1)
    fcmpu cr0, f0, f1
    bne lbl_80069FFC
    lfs f0, 0x40(r1)
    fcmpu cr0, f0, f1
    bne lbl_80069FFC
    li r3, 0x0
    b lbl_8006A0D8
lbl_80069FFC:
    lfs f1, 0x4c(r1)
    addi r3, r1, 0x38
    lfs f0, 0x3c(r1)
    lfs f2, 0x48(r1)
    fmuls f0, f1, f0
    lfs f1, 0x38(r1)
    lfs f4, 0x50(r1)
    lfs f3, 0x40(r1)
    fmadds f0, f2, f1, f0
    fmadds f30, f4, f3, f0
    bl PSVECSquareMag
    lfs f0, lbl_80278F58(r2)
    fcmpo cr0, f0, f30
    bge lbl_8006A03C
    fcmpo cr0, f30, f1
    blt lbl_8006A044
lbl_8006A03C:
    li r3, 0x0
    b lbl_8006A0D8
lbl_8006A044:
    fdivs f4, f30, f1
    lfs f0, 0x38(r1)
    lfs f2, 0x3c(r1)
    mr r3, r31
    lfs f1, 0x40(r1)
    lfs f3, 0x68(r1)
    fmuls f6, f0, f4
    lfs f0, 0x58(r1)
    fmuls f5, f2, f4
    lfs f2, 0x6c(r1)
    fmuls f4, f1, f4
    lfs f1, 0x70(r1)
    fadds f3, f6, f3
    stfs f6, 0x28(r1)
    fadds f2, f5, f2
    stfs f5, 0x2c(r1)
    fadds f1, f4, f1
    fsubs f0, f3, f0
    stfs f4, 0x30(r1)
    stfs f0, 0x0(r31)
    lfs f0, 0x5c(r1)
    stfs f3, 0x28(r1)
    fsubs f0, f2, f0
    stfs f2, 0x2c(r1)
    stfs f0, 0x4(r31)
    lfs f0, 0x60(r1)
    stfs f1, 0x30(r1)
    fsubs f0, f1, f0
    stfs f0, 0x8(r31)
    bl PSVECMag
    fcmpo cr0, f1, f31
    ble lbl_8006A0CC
    li r3, 0x0
    b lbl_8006A0D8
lbl_8006A0CC:
    fsubs f0, f31, f1
    li r3, 0x1
    stfs f0, 0xc(r31)
lbl_8006A0D8:
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    psq_l f30, 0x98(r1), 0, 0
    lfd f30, 0x90(r1)
    lwz r31, 0x8c(r1)
    lwz r30, 0x88(r1)
    lwz r0, 0xb4(r1)
    lwz r29, 0x84(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_8006A104() {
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
    stw r28, 0x60(r1)
    lwz r0, 0x0(r3)
    mr r28, r3
    mr r30, r4
    mr r31, r5
    rlwinm. r0, r0, 0, 15, 15
    bne lbl_8006A150
    lfs f30, 0x2c(r28)
    b lbl_8006A184
lbl_8006A150:
    lfs f1, 0x2c(r28)
    addi r3, r1, 0x8
    lfs f0, lbl_80278F58(r2)
    mr r5, r3
    stfs f1, 0x8(r1)
    stfs f0, 0xc(r1)
    stfs f0, 0x10(r1)
    stfs f0, 0x14(r1)
    lwz r4, 0x4(r28)
    bl fn_80087EEC
    addi r3, r1, 0x8
    bl PSVECMag
    fmr f30, f1
lbl_8006A184:
    lwz r0, 0x0(r28)
    lwz r29, 0x0(r30)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_8006A1B4
    lwz r3, 0x4(r28)
    lfs f0, 0xc(r3)
    stfs f0, 0x18(r1)
    lfs f0, 0x1c(r3)
    stfs f0, 0x1c(r1)
    lfs f0, 0x2c(r3)
    stfs f0, 0x20(r1)
    b lbl_8006A1DC
lbl_8006A1B4:
    lfs f0, 0x20(r28)
    addi r4, r1, 0x18
    mr r5, r4
    stfs f0, 0x18(r1)
    lfs f0, 0x24(r28)
    stfs f0, 0x1c(r1)
    lfs f0, 0x28(r28)
    stfs f0, 0x20(r1)
    lwz r3, 0x4(r28)
    bl PSMTXMultVec
lbl_8006A1DC:
    lwz r3, 0x4(r30)
    cmplwi r3, 0x0
    beq lbl_8006A230
    lfs f1, 0x18(r1)
    addi r4, r1, 0x28
    lfs f0, 0xc(r3)
    lfs f2, 0x1c(r1)
    fsubs f0, f1, f0
    lfs f1, 0x20(r1)
    stfs f0, 0x18(r1)
    lfs f0, 0x1c(r3)
    fsubs f0, f2, f0
    stfs f0, 0x1c(r1)
    lfs f0, 0x2c(r3)
    fsubs f0, f1, f0
    stfs f0, 0x20(r1)
    bl PSMTXInverse
    addi r4, r1, 0x18
    addi r3, r1, 0x28
    mr r5, r4
    bl PSMTXMultVecSR
lbl_8006A230:
    rlwinm. r0, r29, 0, 11, 11
    lfs f31, lbl_80278F64(r2)
    li r4, 0x0
    beq lbl_8006A250
    lfs f1, 0x1c(r1)
    lis r4, 0x400
    lfs f0, 0x24(r30)
    fsubs f31, f1, f0
lbl_8006A250:
    rlwinm. r0, r29, 0, 10, 10
    beq lbl_8006A274
    lfs f1, 0x34(r30)
    lfs f0, 0x1c(r1)
    fsubs f0, f1, f0
    fcmpo cr0, f0, f31
    bge lbl_8006A274
    fmr f31, f0
    lis r4, 0x800
lbl_8006A274:
    rlwinm. r0, r29, 0, 15, 15
    beq lbl_8006A298
    lfs f1, 0x20(r1)
    lfs f0, 0x28(r30)
    fsubs f0, f1, f0
    fcmpo cr0, f0, f31
    bge lbl_8006A298
    fmr f31, f0
    lis r4, 0x40
lbl_8006A298:
    rlwinm. r0, r29, 0, 13, 13
    beq lbl_8006A2BC
    lfs f1, 0x38(r30)
    lfs f0, 0x20(r1)
    fsubs f0, f1, f0
    fcmpo cr0, f0, f31
    bge lbl_8006A2BC
    fmr f31, f0
    lis r4, 0x100
lbl_8006A2BC:
    rlwinm. r0, r29, 0, 14, 14
    beq lbl_8006A2E0
    lfs f1, 0x18(r1)
    lfs f0, 0x20(r30)
    fsubs f0, f1, f0
    fcmpo cr0, f0, f31
    bge lbl_8006A2E0
    fmr f31, f0
    lis r4, 0x80
lbl_8006A2E0:
    rlwinm. r0, r29, 0, 12, 12
    beq lbl_8006A304
    lfs f1, 0x30(r30)
    lfs f0, 0x18(r1)
    fsubs f0, f1, f0
    fcmpo cr0, f0, f31
    bge lbl_8006A304
    fmr f31, f0
    lis r4, 0x200
lbl_8006A304:
    fcmpo cr0, f31, f30
    cror eq, gt, eq
    bne lbl_8006A318
    li r3, 0x0
    b lbl_8006A45C
lbl_8006A318:
    lwz r3, 0x0(r30)
    lis r0, 0x200
    cmpw r4, r0
    rlwinm r0, r3, 0, 10, 3
    stw r0, 0x0(r30)
    lwz r0, 0x0(r30)
    or r0, r0, r4
    stw r0, 0x0(r30)
    beq lbl_8006A3A8
    bge lbl_8006A370
    lis r0, 0x80
    cmpw r4, r0
    beq lbl_8006A390
    bge lbl_8006A360
    lis r0, 0x40
    cmpw r4, r0
    beq lbl_8006A3F0
    b lbl_8006A41C
lbl_8006A360:
    lis r0, 0x100
    cmpw r4, r0
    beq lbl_8006A408
    b lbl_8006A41C
lbl_8006A370:
    lis r0, 0x800
    cmpw r4, r0
    beq lbl_8006A3D8
    bge lbl_8006A41C
    lis r0, 0x400
    cmpw r4, r0
    beq lbl_8006A3C0
    b lbl_8006A41C
lbl_8006A390:
    lfs f0, lbl_80278F58(r2)
    lfs f1, lbl_80278F60(r2)
    stfs f0, 0x1c(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x20(r1)
    b lbl_8006A41C
lbl_8006A3A8:
    lfs f0, lbl_80278F58(r2)
    lfs f1, lbl_80278F5C(r2)
    stfs f0, 0x1c(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x20(r1)
    b lbl_8006A41C
lbl_8006A3C0:
    lfs f1, lbl_80278F58(r2)
    lfs f0, lbl_80278F60(r2)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    stfs f1, 0x20(r1)
    b lbl_8006A41C
lbl_8006A3D8:
    lfs f1, lbl_80278F58(r2)
    lfs f0, lbl_80278F5C(r2)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    stfs f1, 0x20(r1)
    b lbl_8006A41C
lbl_8006A3F0:
    lfs f1, lbl_80278F58(r2)
    lfs f0, lbl_80278F60(r2)
    stfs f1, 0x18(r1)
    stfs f1, 0x1c(r1)
    stfs f0, 0x20(r1)
    b lbl_8006A41C
lbl_8006A408:
    lfs f1, lbl_80278F58(r2)
    lfs f0, lbl_80278F5C(r2)
    stfs f1, 0x18(r1)
    stfs f1, 0x1c(r1)
    stfs f0, 0x20(r1)
lbl_8006A41C:
    lwz r3, 0x4(r30)
    cmplwi r3, 0x0
    beq lbl_8006A438
    mr r5, r31
    addi r4, r1, 0x18
    bl PSMTXMultVecSR
    b lbl_8006A450
lbl_8006A438:
    lfs f0, 0x18(r1)
    stfs f0, 0x0(r31)
    lfs f0, 0x1c(r1)
    stfs f0, 0x4(r31)
    lfs f0, 0x20(r1)
    stfs f0, 0x8(r31)
lbl_8006A450:
    fsubs f0, f30, f31
    li r3, 0x1
    stfs f0, 0xc(r31)
lbl_8006A45C:
    psq_l f31, 0x88(r1), 0, 0
    lfd f31, 0x80(r1)
    psq_l f30, 0x78(r1), 0, 0
    lfd f30, 0x70(r1)
    lwz r31, 0x6c(r1)
    lwz r30, 0x68(r1)
    lwz r29, 0x64(r1)
    lwz r0, 0x94(r1)
    lwz r28, 0x60(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void fn_8006A48C() {
    nofralloc
    stwu r1, -0xe0(r1)
    mflr r0
    stw r0, 0xe4(r1)
    stfd f31, 0xd0(r1)
    psq_st f31, 0xd8(r1), 0, 0
    stfd f30, 0xc0(r1)
    psq_st f30, 0xc8(r1), 0, 0
    stfd f29, 0xb0(r1)
    psq_st f29, 0xb8(r1), 0, 0
    stmw r27, 0x9c(r1)
    lwz r0, 0x0(r3)
    mr r27, r3
    mr r28, r4
    mr r29, r5
    rlwinm. r0, r0, 0, 15, 15
    li r30, 0x0
    bne lbl_8006A4D8
    lfs f29, 0x2c(r27)
    b lbl_8006A50C
lbl_8006A4D8:
    lfs f1, 0x2c(r27)
    addi r3, r1, 0x8
    lfs f0, lbl_80278F58(r2)
    mr r5, r3
    stfs f1, 0x8(r1)
    stfs f0, 0xc(r1)
    stfs f0, 0x10(r1)
    stfs f0, 0x14(r1)
    lwz r4, 0x4(r27)
    bl fn_80087EEC
    addi r3, r1, 0x8
    bl PSVECMag
    fmr f29, f1
lbl_8006A50C:
    lwz r0, 0x0(r27)
    lwz r31, 0x0(r28)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_8006A53C
    lwz r3, 0x4(r27)
    lfs f0, 0xc(r3)
    stfs f0, 0x58(r1)
    lfs f0, 0x1c(r3)
    stfs f0, 0x5c(r1)
    lfs f0, 0x2c(r3)
    stfs f0, 0x60(r1)
    b lbl_8006A564
lbl_8006A53C:
    lfs f0, 0x20(r27)
    addi r4, r1, 0x58
    mr r5, r4
    stfs f0, 0x58(r1)
    lfs f0, 0x24(r27)
    stfs f0, 0x5c(r1)
    lfs f0, 0x28(r27)
    stfs f0, 0x60(r1)
    lwz r3, 0x4(r27)
    bl PSMTXMultVec
lbl_8006A564:
    lwz r3, 0x4(r28)
    cmplwi r3, 0x0
    beq lbl_8006A5B8
    lfs f1, 0x58(r1)
    addi r4, r1, 0x68
    lfs f0, 0xc(r3)
    lfs f2, 0x5c(r1)
    fsubs f0, f1, f0
    lfs f1, 0x60(r1)
    stfs f0, 0x58(r1)
    lfs f0, 0x1c(r3)
    fsubs f0, f2, f0
    stfs f0, 0x5c(r1)
    lfs f0, 0x2c(r3)
    fsubs f0, f1, f0
    stfs f0, 0x60(r1)
    bl PSMTXInverse
    addi r4, r1, 0x58
    addi r3, r1, 0x68
    mr r5, r4
    bl PSMTXMultVecSR
lbl_8006A5B8:
    lwz r0, 0x0(r27)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_8006A68C
    rlwinm. r0, r31, 0, 11, 11
    beq lbl_8006A5E4
    lfs f1, 0x5c(r1)
    lfs f0, 0x24(r28)
    fcmpo cr0, f1, f0
    bge lbl_8006A5E4
    li r3, 0x0
    b lbl_8006AC54
lbl_8006A5E4:
    rlwinm. r0, r31, 0, 10, 10
    beq lbl_8006A604
    lfs f1, 0x5c(r1)
    lfs f0, 0x34(r28)
    fcmpo cr0, f1, f0
    ble lbl_8006A604
    li r3, 0x0
    b lbl_8006AC54
lbl_8006A604:
    rlwinm. r0, r31, 0, 15, 15
    beq lbl_8006A624
    lfs f1, 0x60(r1)
    lfs f0, 0x28(r28)
    fcmpo cr0, f1, f0
    bge lbl_8006A624
    li r3, 0x0
    b lbl_8006AC54
lbl_8006A624:
    rlwinm. r0, r31, 0, 13, 13
    beq lbl_8006A644
    lfs f1, 0x60(r1)
    lfs f0, 0x38(r28)
    fcmpo cr0, f1, f0
    ble lbl_8006A644
    li r3, 0x0
    b lbl_8006AC54
lbl_8006A644:
    rlwinm. r0, r31, 0, 14, 14
    beq lbl_8006A664
    lfs f1, 0x58(r1)
    lfs f0, 0x20(r28)
    fcmpo cr0, f1, f0
    bge lbl_8006A664
    li r3, 0x0
    b lbl_8006AC54
lbl_8006A664:
    rlwinm. r0, r31, 0, 12, 12
    beq lbl_8006A684
    lfs f1, 0x58(r1)
    lfs f0, 0x30(r28)
    fcmpo cr0, f1, f0
    ble lbl_8006A684
    li r3, 0x0
    b lbl_8006AC54
lbl_8006A684:
    li r27, 0x3
    b lbl_8006A934
lbl_8006A68C:
    lfs f2, 0x58(r1)
    rlwinm. r0, r31, 0, 14, 14
    lfs f1, 0x5c(r1)
    li r27, 0x0
    lfs f0, 0x60(r1)
    stfs f2, 0x38(r1)
    stfs f1, 0x3c(r1)
    stfs f0, 0x40(r1)
    beq lbl_8006A700
    lfs f1, 0x20(r28)
    fsubs f0, f1, f29
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_8006A6CC
    li r3, 0x0
    b lbl_8006AC54
lbl_8006A6CC:
    fcmpo cr0, f2, f1
    bge lbl_8006A700
    stfs f1, 0x48(r1)
    lfs f1, 0x24(r28)
    lfs f0, 0x34(r28)
    fcmpu cr0, f1, f0
    beq lbl_8006A76C
    lfs f1, 0x28(r28)
    lfs f0, 0x38(r28)
    fcmpu cr0, f1, f0
    beq lbl_8006A76C
    oris r30, r30, 0x80
    b lbl_8006A76C
lbl_8006A700:
    rlwinm. r0, r31, 0, 12, 12
    beq lbl_8006A75C
    lfs f1, 0x30(r28)
    lfs f2, 0x58(r1)
    fadds f0, f1, f29
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_8006A728
    li r3, 0x0
    b lbl_8006AC54
lbl_8006A728:
    fcmpo cr0, f2, f1
    ble lbl_8006A75C
    stfs f1, 0x48(r1)
    lfs f1, 0x24(r28)
    lfs f0, 0x34(r28)
    fcmpu cr0, f1, f0
    beq lbl_8006A76C
    lfs f1, 0x28(r28)
    lfs f0, 0x38(r28)
    fcmpu cr0, f1, f0
    beq lbl_8006A76C
    oris r30, r30, 0x200
    b lbl_8006A76C
lbl_8006A75C:
    lfs f0, lbl_80278F58(r2)
    li r27, 0x1
    stfs f0, 0x48(r1)
    stfs f0, 0x38(r1)
lbl_8006A76C:
    rlwinm. r0, r31, 0, 11, 11
    beq lbl_8006A7C8
    lfs f1, 0x24(r28)
    lfs f2, 0x5c(r1)
    fsubs f0, f1, f29
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_8006A794
    li r3, 0x0
    b lbl_8006AC54
lbl_8006A794:
    fcmpo cr0, f2, f1
    bge lbl_8006A7C8
    stfs f1, 0x4c(r1)
    lfs f1, 0x20(r28)
    lfs f0, 0x30(r28)
    fcmpu cr0, f1, f0
    beq lbl_8006A834
    lfs f1, 0x28(r28)
    lfs f0, 0x38(r28)
    fcmpu cr0, f1, f0
    beq lbl_8006A834
    oris r30, r30, 0x400
    b lbl_8006A834
lbl_8006A7C8:
    rlwinm. r0, r31, 0, 10, 10
    beq lbl_8006A824
    lfs f1, 0x34(r28)
    lfs f2, 0x5c(r1)
    fadds f0, f1, f29
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_8006A7F0
    li r3, 0x0
    b lbl_8006AC54
lbl_8006A7F0:
    fcmpo cr0, f2, f1
    ble lbl_8006A824
    stfs f1, 0x4c(r1)
    lfs f1, 0x20(r28)
    lfs f0, 0x30(r28)
    fcmpu cr0, f1, f0
    beq lbl_8006A834
    lfs f1, 0x28(r28)
    lfs f0, 0x38(r28)
    fcmpu cr0, f1, f0
    beq lbl_8006A834
    oris r30, r30, 0x800
    b lbl_8006A834
lbl_8006A824:
    lfs f0, lbl_80278F58(r2)
    addi r27, r27, 0x1
    stfs f0, 0x4c(r1)
    stfs f0, 0x3c(r1)
lbl_8006A834:
    rlwinm. r0, r31, 0, 15, 15
    beq lbl_8006A878
    lfs f0, 0x60(r1)
    lfs f1, 0x28(r28)
    fcmpo cr0, f0, f1
    bge lbl_8006A878
    stfs f1, 0x50(r1)
    lfs f1, 0x20(r28)
    lfs f0, 0x30(r28)
    fcmpu cr0, f1, f0
    beq lbl_8006A8E4
    lfs f1, 0x24(r28)
    lfs f0, 0x34(r28)
    fcmpu cr0, f1, f0
    beq lbl_8006A8E4
    oris r30, r30, 0x40
    b lbl_8006A8E4
lbl_8006A878:
    rlwinm. r0, r31, 0, 13, 13
    beq lbl_8006A8D4
    lfs f1, 0x38(r28)
    lfs f2, 0x60(r1)
    fadds f0, f1, f29
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_8006A8A0
    li r3, 0x0
    b lbl_8006AC54
lbl_8006A8A0:
    fcmpo cr0, f2, f1
    ble lbl_8006A8D4
    stfs f1, 0x50(r1)
    lfs f1, 0x20(r28)
    lfs f0, 0x30(r28)
    fcmpu cr0, f1, f0
    beq lbl_8006A8E4
    lfs f1, 0x24(r28)
    lfs f0, 0x34(r28)
    fcmpu cr0, f1, f0
    beq lbl_8006A8E4
    oris r30, r30, 0x100
    b lbl_8006A8E4
lbl_8006A8D4:
    lfs f0, lbl_80278F58(r2)
    addi r27, r27, 0x1
    stfs f0, 0x50(r1)
    stfs f0, 0x40(r1)
lbl_8006A8E4:
    lfs f1, 0x38(r1)
    addi r3, r1, 0x48
    lfs f0, 0x48(r1)
    lfs f3, 0x3c(r1)
    lfs f2, 0x4c(r1)
    fsubs f4, f1, f0
    lfs f1, 0x40(r1)
    lfs f0, 0x50(r1)
    fsubs f2, f3, f2
    stfs f4, 0x48(r1)
    fsubs f0, f1, f0
    stfs f2, 0x4c(r1)
    stfs f0, 0x50(r1)
    bl PSVECMag
    fcmpo cr0, f1, f29
    fmr f30, f1
    cror eq, gt, eq
    bne lbl_8006A934
    li r3, 0x0
    b lbl_8006AC54
lbl_8006A934:
    cmplwi r27, 0x3
    lfs f31, lbl_80278F64(r2)
    bge lbl_8006A9D8
    rlwinm r0, r31, 6, 4, 9
    addi r3, r1, 0x48
    xor r30, r30, r0
    bl PSVECMag
    lfs f0, lbl_80278F58(r2)
    fcmpu cr0, f0, f1
    beq lbl_8006A98C
    lfs f0, lbl_80278F60(r2)
    lfs f2, 0x48(r1)
    fdivs f3, f0, f1
    lfs f1, 0x4c(r1)
    lfs f0, 0x50(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x58(r1)
    stfs f1, 0x5c(r1)
    stfs f0, 0x60(r1)
    b lbl_8006A9D0
lbl_8006A98C:
    lfs f1, 0x48(r1)
    addi r3, r1, 0x48
    lfs f0, lbl_80278F68(r2)
    fadds f0, f1, f0
    stfs f0, 0x48(r1)
    bl PSVECMag
    lfs f0, lbl_80278F60(r2)
    lfs f2, 0x48(r1)
    fdivs f3, f0, f1
    lfs f1, 0x4c(r1)
    lfs f0, 0x50(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x58(r1)
    stfs f1, 0x5c(r1)
    stfs f0, 0x60(r1)
lbl_8006A9D0:
    fmr f31, f30
    b lbl_8006ABFC
lbl_8006A9D8:
    lfs f10, 0x20(r28)
    lfs f0, 0x58(r1)
    lfs f4, 0x30(r28)
    fsubs f9, f10, f0
    lfs f2, 0x24(r28)
    lfs f1, 0x5c(r1)
    fsubs f3, f0, f4
    lfs f0, 0x34(r28)
    fcmpu cr0, f10, f4
    fsubs f8, f2, f1
    lfs f7, 0x28(r28)
    lfs f6, 0x60(r1)
    fsubs f2, f1, f0
    lfs f1, 0x38(r28)
    fsubs f5, f7, f6
    fsubs f0, f6, f1
    stfs f9, 0x28(r1)
    stfs f8, 0x2c(r1)
    stfs f5, 0x30(r1)
    stfs f3, 0x18(r1)
    stfs f2, 0x1c(r1)
    stfs f0, 0x20(r1)
    beq lbl_8006AA68
    fcmpu cr0, f7, f1
    beq lbl_8006AA68
    rlwinm. r0, r31, 0, 11, 11
    beq lbl_8006AA4C
    fmr f31, f8
    lis r30, 0x400
lbl_8006AA4C:
    rlwinm. r0, r31, 0, 10, 10
    beq lbl_8006AA68
    lfs f30, 0x1c(r1)
    fcmpo cr0, f30, f31
    bge lbl_8006AA68
    fmr f31, f30
    lis r30, 0x800
lbl_8006AA68:
    fcmpu cr0, f10, f4
    beq lbl_8006AAB8
    lfs f1, 0x24(r28)
    lfs f0, 0x34(r28)
    fcmpu cr0, f1, f0
    beq lbl_8006AAB8
    rlwinm. r0, r31, 0, 15, 15
    beq lbl_8006AA9C
    lfs f0, 0x30(r1)
    fcmpo cr0, f0, f31
    bge lbl_8006AA9C
    fmr f31, f0
    lis r30, 0x40
lbl_8006AA9C:
    rlwinm. r0, r31, 0, 13, 13
    beq lbl_8006AAB8
    lfs f0, 0x20(r1)
    fcmpo cr0, f0, f31
    bge lbl_8006AAB8
    fmr f31, f0
    lis r30, 0x100
lbl_8006AAB8:
    lfs f1, 0x24(r28)
    lfs f0, 0x34(r28)
    fcmpu cr0, f1, f0
    beq lbl_8006AB10
    lfs f1, 0x28(r28)
    lfs f0, 0x38(r28)
    fcmpu cr0, f1, f0
    beq lbl_8006AB10
    rlwinm. r0, r31, 0, 14, 14
    beq lbl_8006AAF4
    lfs f0, 0x28(r1)
    fcmpo cr0, f0, f31
    bge lbl_8006AAF4
    fmr f31, f0
    lis r30, 0x80
lbl_8006AAF4:
    rlwinm. r0, r31, 0, 12, 12
    beq lbl_8006AB10
    lfs f0, 0x18(r1)
    fcmpo cr0, f0, f31
    bge lbl_8006AB10
    fmr f31, f0
    lis r30, 0x200
lbl_8006AB10:
    lis r0, 0x200
    cmpw r30, r0
    beq lbl_8006AB88
    bge lbl_8006AB50
    lis r0, 0x80
    cmpw r30, r0
    beq lbl_8006AB70
    bge lbl_8006AB40
    lis r0, 0x40
    cmpw r30, r0
    beq lbl_8006ABD0
    b lbl_8006ABFC
lbl_8006AB40:
    lis r0, 0x100
    cmpw r30, r0
    beq lbl_8006ABE8
    b lbl_8006ABFC
lbl_8006AB50:
    lis r0, 0x800
    cmpw r30, r0
    beq lbl_8006ABB8
    bge lbl_8006ABFC
    lis r0, 0x400
    cmpw r30, r0
    beq lbl_8006ABA0
    b lbl_8006ABFC
lbl_8006AB70:
    lfs f0, lbl_80278F58(r2)
    lfs f1, lbl_80278F5C(r2)
    stfs f0, 0x5c(r1)
    stfs f1, 0x58(r1)
    stfs f0, 0x60(r1)
    b lbl_8006ABFC
lbl_8006AB88:
    lfs f0, lbl_80278F58(r2)
    lfs f1, lbl_80278F60(r2)
    stfs f0, 0x5c(r1)
    stfs f1, 0x58(r1)
    stfs f0, 0x60(r1)
    b lbl_8006ABFC
lbl_8006ABA0:
    lfs f1, lbl_80278F58(r2)
    lfs f0, lbl_80278F5C(r2)
    stfs f1, 0x58(r1)
    stfs f0, 0x5c(r1)
    stfs f1, 0x60(r1)
    b lbl_8006ABFC
lbl_8006ABB8:
    lfs f1, lbl_80278F58(r2)
    lfs f0, lbl_80278F60(r2)
    stfs f1, 0x58(r1)
    stfs f0, 0x5c(r1)
    stfs f1, 0x60(r1)
    b lbl_8006ABFC
lbl_8006ABD0:
    lfs f1, lbl_80278F58(r2)
    lfs f0, lbl_80278F5C(r2)
    stfs f1, 0x58(r1)
    stfs f1, 0x5c(r1)
    stfs f0, 0x60(r1)
    b lbl_8006ABFC
lbl_8006ABE8:
    lfs f1, lbl_80278F58(r2)
    lfs f0, lbl_80278F60(r2)
    stfs f1, 0x58(r1)
    stfs f1, 0x5c(r1)
    stfs f0, 0x60(r1)
lbl_8006ABFC:
    lwz r0, 0x0(r28)
    rlwinm r0, r0, 0, 10, 3
    stw r0, 0x0(r28)
    lwz r0, 0x0(r28)
    or r0, r0, r30
    stw r0, 0x0(r28)
    lwz r3, 0x4(r28)
    cmplwi r3, 0x0
    beq lbl_8006AC30
    mr r5, r29
    addi r4, r1, 0x58
    bl PSMTXMultVecSR
    b lbl_8006AC48
lbl_8006AC30:
    lfs f0, 0x58(r1)
    stfs f0, 0x0(r29)
    lfs f0, 0x5c(r1)
    stfs f0, 0x4(r29)
    lfs f0, 0x60(r1)
    stfs f0, 0x8(r29)
lbl_8006AC48:
    fsubs f0, f29, f31
    li r3, 0x1
    stfs f0, 0xc(r29)
lbl_8006AC54:
    psq_l f31, 0xd8(r1), 0, 0
    lfd f31, 0xd0(r1)
    psq_l f30, 0xc8(r1), 0, 0
    lfd f30, 0xc0(r1)
    psq_l f29, 0xb8(r1), 0, 0
    lfd f29, 0xb0(r1)
    lmw r27, 0x9c(r1)
    lwz r0, 0xe4(r1)
    mtlr r0
    addi r1, r1, 0xe0
    blr
}

asm void fn_8006AC80() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stw r31, 0x4c(r1)
    stw r30, 0x48(r1)
    stw r29, 0x44(r1)
    lwz r0, 0x0(r3)
    mr r29, r3
    mr r30, r4
    mr r31, r5
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_8006ACD8
    lwz r3, 0x4(r29)
    lfs f0, 0xc(r3)
    stfs f0, 0x30(r1)
    lfs f0, 0x1c(r3)
    stfs f0, 0x34(r1)
    lfs f0, 0x2c(r3)
    stfs f0, 0x38(r1)
    b lbl_8006AD00
lbl_8006ACD8:
    lfs f0, 0x20(r29)
    addi r4, r1, 0x30
    mr r5, r4
    stfs f0, 0x30(r1)
    lfs f0, 0x24(r29)
    stfs f0, 0x34(r1)
    lfs f0, 0x28(r29)
    stfs f0, 0x38(r1)
    lwz r3, 0x4(r29)
    bl PSMTXMultVec
lbl_8006AD00:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_8006AD2C
    lwz r3, 0x4(r30)
    lfs f0, 0xc(r3)
    stfs f0, 0x20(r1)
    lfs f0, 0x1c(r3)
    stfs f0, 0x24(r1)
    lfs f0, 0x2c(r3)
    stfs f0, 0x28(r1)
    b lbl_8006AD54
lbl_8006AD2C:
    lfs f0, 0x20(r30)
    addi r4, r1, 0x20
    mr r5, r4
    stfs f0, 0x20(r1)
    lfs f0, 0x24(r30)
    stfs f0, 0x24(r1)
    lfs f0, 0x28(r30)
    stfs f0, 0x28(r1)
    lwz r3, 0x4(r30)
    bl PSMTXMultVec
lbl_8006AD54:
    lwz r0, 0x0(r29)
    rlwinm. r0, r0, 0, 15, 15
    bne lbl_8006AD68
    lfs f31, 0x2c(r29)
    b lbl_8006AD98
lbl_8006AD68:
    lfs f1, 0x2c(r29)
    addi r3, r1, 0x14
    lfs f0, lbl_80278F58(r2)
    mr r5, r3
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    stfs f0, 0x1c(r1)
    lwz r4, 0x4(r29)
    bl fn_80087EEC
    addi r3, r1, 0x14
    bl PSVECMag
    fmr f31, f1
lbl_8006AD98:
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 15, 15
    bne lbl_8006ADB0
    lfs f0, 0x2c(r30)
    fadds f31, f31, f0
    b lbl_8006ADE0
lbl_8006ADB0:
    lfs f1, 0x2c(r30)
    addi r3, r1, 0x8
    lfs f0, lbl_80278F58(r2)
    mr r5, r3
    stfs f1, 0x8(r1)
    stfs f0, 0xc(r1)
    stfs f0, 0x10(r1)
    lwz r4, 0x4(r30)
    bl fn_80087EEC
    addi r3, r1, 0x8
    bl PSVECMag
    fadds f31, f31, f1
lbl_8006ADE0:
    lfs f1, 0x30(r1)
    mr r3, r31
    lfs f0, 0x20(r1)
    fsubs f0, f1, f0
    stfs f0, 0x0(r31)
    lfs f1, 0x34(r1)
    lfs f0, 0x24(r1)
    fsubs f0, f1, f0
    stfs f0, 0x4(r31)
    lfs f1, 0x38(r1)
    lfs f0, 0x28(r1)
    fsubs f0, f1, f0
    stfs f0, 0x8(r31)
    bl PSVECMag
    fcmpo cr0, f1, f31
    ble lbl_8006AE28
    li r3, 0x0
    b lbl_8006AE34
lbl_8006AE28:
    fsubs f0, f31, f1
    li r3, 0x1
    stfs f0, 0xc(r31)
lbl_8006AE34:
    psq_l f31, 0x58(r1), 0, 0
    lwz r0, 0x64(r1)
    lfd f31, 0x50(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    lwz r29, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_8006AE58() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stmw r27, 0x1c(r1)
    mr r28, r3
    mr r29, r5
    lwz r0, 0x34(r3)
    li r31, 0x0
    lwz r30, 0x3c(r3)
    cmpwi r0, 0x0
    beq lbl_8006AE94
    clrrwi. r0, r0, 31
    beq lbl_8006AE9C
lbl_8006AE94:
    li r3, 0x0
    b lbl_8006B0F8
lbl_8006AE9C:
    lwz r3, 0x0(r29)
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_8006AF98
    li r27, 0x0
    b lbl_8006AF88
lbl_8006AEB0:
    cmplw r29, r30
    lwz r3, 0x0(r30)
    beq lbl_8006AF80
    clrlwi. r0, r3, 30
    bne lbl_8006AF80
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_8006AEF4
    lfs f0, lbl_80278F58(r2)
    mr r3, r29
    mr r4, r30
    addi r5, r1, 0x8
    stfs f0, 0x14(r1)
    bl fn_8006AC80
    cmpwi r3, 0x0
    beq lbl_8006AF80
    addi r31, r31, 0x1
    b lbl_8006AF80
lbl_8006AEF4:
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_8006AF24
    lfs f0, lbl_80278F58(r2)
    mr r3, r30
    mr r4, r29
    addi r5, r1, 0x8
    stfs f0, 0x14(r1)
    bl fn_80069D00
    cmpwi r3, 0x0
    beq lbl_8006AF80
    addi r31, r31, 0x1
    b lbl_8006AF80
lbl_8006AF24:
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_8006AF54
    lfs f0, lbl_80278F58(r2)
    mr r3, r29
    mr r4, r30
    addi r5, r1, 0x8
    stfs f0, 0x14(r1)
    bl fn_8006A48C
    cmpwi r3, 0x0
    beq lbl_8006AF80
    addi r31, r31, 0x1
    b lbl_8006AF80
lbl_8006AF54:
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_8006AF80
    lfs f0, lbl_80278F58(r2)
    mr r3, r29
    mr r4, r30
    addi r5, r1, 0x8
    stfs f0, 0x14(r1)
    bl fn_8006A104
    cmpwi r3, 0x0
    beq lbl_8006AF80
    addi r31, r31, 0x1
lbl_8006AF80:
    addi r27, r27, 0x1
    addi r30, r30, 0x40
lbl_8006AF88:
    lwz r0, 0x34(r28)
    cmpw r27, r0
    blt lbl_8006AEB0
    b lbl_8006B0F4
lbl_8006AF98:
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_8006B090
    li r27, 0x0
    b lbl_8006B080
lbl_8006AFA8:
    cmplw r29, r30
    lwz r3, 0x0(r30)
    beq lbl_8006B078
    clrlwi. r0, r3, 30
    bne lbl_8006B078
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_8006AFEC
    lfs f0, lbl_80278F58(r2)
    mr r3, r29
    mr r4, r30
    addi r5, r1, 0x8
    stfs f0, 0x14(r1)
    bl fn_80069D00
    cmpwi r3, 0x0
    beq lbl_8006B078
    addi r31, r31, 0x1
    b lbl_8006B078
lbl_8006AFEC:
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_8006B01C
    lfs f0, lbl_80278F58(r2)
    mr r3, r29
    mr r4, r30
    addi r5, r1, 0x8
    stfs f0, 0x14(r1)
    bl fn_80069D00
    cmpwi r3, 0x0
    beq lbl_8006B078
    addi r31, r31, 0x1
    b lbl_8006B078
lbl_8006B01C:
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_8006B04C
    lfs f0, lbl_80278F58(r2)
    mr r3, r29
    mr r4, r30
    addi r5, r1, 0x8
    stfs f0, 0x14(r1)
    bl fn_80069490
    cmpwi r3, 0x0
    beq lbl_8006B078
    addi r31, r31, 0x1
    b lbl_8006B078
lbl_8006B04C:
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_8006B078
    lfs f0, lbl_80278F58(r2)
    mr r3, r29
    mr r4, r30
    addi r5, r1, 0x8
    stfs f0, 0x14(r1)
    bl fn_80068D00
    cmpwi r3, 0x0
    beq lbl_8006B078
    addi r31, r31, 0x1
lbl_8006B078:
    addi r27, r27, 0x1
    addi r30, r30, 0x40
lbl_8006B080:
    lwz r0, 0x34(r28)
    cmpw r27, r0
    blt lbl_8006AFA8
    b lbl_8006B0F4
lbl_8006B090:
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_8006B0F4
    lfs f31, lbl_80278F58(r2)
    li r27, 0x0
    b lbl_8006B0E8
lbl_8006B0A4:
    cmplw r29, r30
    lwz r3, 0x0(r30)
    beq lbl_8006B0E0
    clrlwi. r0, r3, 30
    bne lbl_8006B0E0
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_8006B0E0
    stfs f31, 0x14(r1)
    mr r3, r30
    mr r4, r29
    addi r5, r1, 0x8
    bl fn_8006A48C
    cmpwi r3, 0x0
    beq lbl_8006B0E0
    addi r31, r31, 0x1
lbl_8006B0E0:
    addi r27, r27, 0x1
    addi r30, r30, 0x40
lbl_8006B0E8:
    lwz r0, 0x34(r28)
    cmpw r27, r0
    blt lbl_8006B0A4
lbl_8006B0F4:
    mr r3, r31
lbl_8006B0F8:
    psq_l f31, 0x38(r1), 0, 0
    lfd f31, 0x30(r1)
    lmw r27, 0x1c(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8006B114() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r28, r3
    mr r29, r5
    li r31, 0x0
    lwz r0, 0x34(r3)
    lwz r30, 0x3c(r3)
    cmpwi r0, 0x0
    beq lbl_8006B148
    clrrwi. r0, r0, 31
    beq lbl_8006B150
lbl_8006B148:
    li r3, 0x0
    b lbl_8006B3F8
lbl_8006B150:
    lwz r3, 0x0(r29)
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_8006B274
    li r27, 0x0
    b lbl_8006B264
lbl_8006B164:
    cmplw r29, r30
    lwz r3, 0x0(r30)
    beq lbl_8006B25C
    clrlwi. r0, r3, 30
    bne lbl_8006B25C
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_8006B1A8
    lfs f0, lbl_80278F58(r2)
    mr r3, r29
    mr r4, r30
    addi r5, r30, 0x10
    stfs f0, 0x1c(r30)
    bl fn_8006AC80
    cmpwi r3, 0x0
    beq lbl_8006B25C
    addi r31, r31, 0x1
    b lbl_8006B25C
lbl_8006B1A8:
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_8006B200
    lfs f0, lbl_80278F58(r2)
    mr r3, r30
    mr r4, r29
    addi r5, r30, 0x10
    stfs f0, 0x1c(r30)
    bl fn_80069D00
    cmpwi r3, 0x0
    beq lbl_8006B1D4
    addi r31, r31, 0x1
lbl_8006B1D4:
    lfs f0, 0x10(r30)
    lfs f1, lbl_80278F5C(r2)
    fmuls f0, f0, f1
    stfs f0, 0x10(r30)
    lfs f0, 0x14(r30)
    fmuls f0, f0, f1
    stfs f0, 0x14(r30)
    lfs f0, 0x18(r30)
    fmuls f0, f0, f1
    stfs f0, 0x18(r30)
    b lbl_8006B25C
lbl_8006B200:
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_8006B230
    lfs f0, lbl_80278F58(r2)
    mr r3, r29
    mr r4, r30
    addi r5, r30, 0x10
    stfs f0, 0x1c(r30)
    bl fn_8006A48C
    cmpwi r3, 0x0
    beq lbl_8006B25C
    addi r31, r31, 0x1
    b lbl_8006B25C
lbl_8006B230:
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_8006B25C
    lfs f0, lbl_80278F58(r2)
    mr r3, r29
    mr r4, r30
    addi r5, r30, 0x10
    stfs f0, 0x1c(r30)
    bl fn_8006A104
    cmpwi r3, 0x0
    beq lbl_8006B25C
    addi r31, r31, 0x1
lbl_8006B25C:
    addi r27, r27, 0x1
    addi r30, r30, 0x40
lbl_8006B264:
    lwz r0, 0x34(r28)
    cmpw r27, r0
    blt lbl_8006B164
    b lbl_8006B3F4
lbl_8006B274:
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_8006B36C
    li r27, 0x0
    b lbl_8006B35C
lbl_8006B284:
    cmplw r29, r30
    lwz r3, 0x0(r30)
    beq lbl_8006B354
    clrlwi. r0, r3, 30
    bne lbl_8006B354
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_8006B2C8
    lfs f0, lbl_80278F58(r2)
    mr r3, r29
    mr r4, r30
    addi r5, r30, 0x10
    stfs f0, 0x1c(r30)
    bl fn_80069D00
    cmpwi r3, 0x0
    beq lbl_8006B354
    addi r31, r31, 0x1
    b lbl_8006B354
lbl_8006B2C8:
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_8006B2F8
    lfs f0, lbl_80278F58(r2)
    mr r3, r29
    mr r4, r30
    addi r5, r30, 0x10
    stfs f0, 0x1c(r30)
    bl fn_80069D00
    cmpwi r3, 0x0
    beq lbl_8006B354
    addi r31, r31, 0x1
    b lbl_8006B354
lbl_8006B2F8:
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_8006B328
    lfs f0, lbl_80278F58(r2)
    mr r3, r29
    mr r4, r30
    addi r5, r30, 0x10
    stfs f0, 0x1c(r30)
    bl fn_80069490
    cmpwi r3, 0x0
    beq lbl_8006B354
    addi r31, r31, 0x1
    b lbl_8006B354
lbl_8006B328:
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_8006B354
    lfs f0, lbl_80278F58(r2)
    mr r3, r29
    mr r4, r30
    addi r5, r30, 0x10
    stfs f0, 0x1c(r30)
    bl fn_80068D00
    cmpwi r3, 0x0
    beq lbl_8006B354
    addi r31, r31, 0x1
lbl_8006B354:
    addi r27, r27, 0x1
    addi r30, r30, 0x40
lbl_8006B35C:
    lwz r0, 0x34(r28)
    cmpw r27, r0
    blt lbl_8006B284
    b lbl_8006B3F4
lbl_8006B36C:
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_8006B3F4
    li r27, 0x0
    b lbl_8006B3E8
lbl_8006B37C:
    cmplw r29, r30
    lwz r3, 0x0(r30)
    beq lbl_8006B3E0
    clrlwi. r0, r3, 30
    bne lbl_8006B3E0
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_8006B3E0
    lfs f0, lbl_80278F58(r2)
    mr r3, r30
    mr r4, r29
    addi r5, r30, 0x10
    stfs f0, 0x1c(r30)
    bl fn_8006A48C
    cmpwi r3, 0x0
    beq lbl_8006B3E0
    lfs f0, 0x10(r30)
    addi r31, r31, 0x1
    fneg f0, f0
    stfs f0, 0x10(r30)
    lfs f0, 0x14(r30)
    fneg f0, f0
    stfs f0, 0x14(r30)
    lfs f0, 0x18(r30)
    fneg f0, f0
    stfs f0, 0x18(r30)
lbl_8006B3E0:
    addi r27, r27, 0x1
    addi r30, r30, 0x40
lbl_8006B3E8:
    lwz r0, 0x34(r28)
    cmpw r27, r0
    blt lbl_8006B37C
lbl_8006B3F4:
    mr r3, r31
lbl_8006B3F8:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8006B40C() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    li r31, 0x0
    mr r28, r6
    mr r25, r3
    mr r26, r4
    mr r27, r5
    stw r31, 0x10(r6)
    stw r31, 0xc(r6)
    lwz r0, 0x0(r3)
    clrlwi. r0, r0, 30
    beq lbl_8006B44C
    li r3, 0x0
    b lbl_8006B4B0
lbl_8006B44C:
    lwz r29, 0x8(r28)
    b lbl_8006B4A0
lbl_8006B454:
    lwz r3, 0x30(r30)
    and. r0, r3, r27
    bne lbl_8006B49C
    and. r0, r3, r26
    beq lbl_8006B49C
    stw r31, 0xc(r30)
    mr r3, r30
    mr r5, r25
    li r4, 0x0
    bl fn_8006B114
    cmpwi r3, 0x0
    beq lbl_8006B49C
    lwz r0, 0xc(r28)
    stw r0, 0xc(r30)
    stw r30, 0xc(r28)
    lwz r3, 0x10(r28)
    addi r0, r3, 0x1
    stw r0, 0x10(r28)
lbl_8006B49C:
    lwz r29, 0x8(r29)
lbl_8006B4A0:
    lwz r30, 0x0(r29)
    cmplwi r30, 0x1
    bne lbl_8006B454
    lwz r3, 0xc(r28)
lbl_8006B4B0:
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8006B4C4() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    li r27, 0x0
    mr. r28, r3
    mr r29, r5
    mr r30, r6
    li r31, 0x0
    stw r27, 0x10(r7)
    stw r27, 0xc(r7)
    bne lbl_8006B4FC
    li r3, 0x0
    b lbl_8006B598
lbl_8006B4FC:
    lwz r0, 0x34(r28)
    cmpwi r0, 0x0
    beq lbl_8006B510
    clrrwi. r0, r0, 31
    beq lbl_8006B518
lbl_8006B510:
    li r3, 0x0
    b lbl_8006B598
lbl_8006B518:
    lwz r3, 0x3c(r28)
    slwi r0, r4, 6
    add r25, r3, r0
    lwz r0, 0x0(r25)
    clrlwi. r0, r0, 30
    beq lbl_8006B538
    li r3, 0x0
    b lbl_8006B598
lbl_8006B538:
    lwz r26, 0x8(r7)
    b lbl_8006B588
lbl_8006B540:
    lwz r4, 0x30(r3)
    and. r0, r4, r30
    bne lbl_8006B584
    and. r0, r4, r29
    beq lbl_8006B584
    cmplw r3, r28
    bne lbl_8006B568
    lwz r0, 0x2c(r3)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_8006B584
lbl_8006B568:
    stw r27, 0xc(r3)
    mr r4, r28
    mr r5, r25
    bl fn_8006B114
    cmpwi r3, 0x0
    beq lbl_8006B584
    li r31, 0x1
lbl_8006B584:
    lwz r26, 0x8(r26)
lbl_8006B588:
    lwz r3, 0x0(r26)
    cmplwi r3, 0x1
    bne lbl_8006B540
    mr r3, r31
lbl_8006B598:
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8006B5AC() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    li r0, 0x0
    stmw r25, 0x14(r1)
    mr. r28, r3
    mr r31, r7
    mr r29, r5
    mr r30, r6
    stw r0, 0x10(r7)
    stw r0, 0xc(r7)
    bne lbl_8006B5E4
    li r3, 0x0
    b lbl_8006B69C
lbl_8006B5E4:
    lwz r0, 0x34(r28)
    cmpwi r0, 0x0
    beq lbl_8006B5F8
    clrrwi. r0, r0, 31
    beq lbl_8006B600
lbl_8006B5F8:
    li r3, 0x0
    b lbl_8006B69C
lbl_8006B600:
    lwz r3, 0x3c(r28)
    slwi r0, r4, 6
    add r25, r3, r0
    lwz r0, 0x0(r25)
    clrlwi. r0, r0, 30
    beq lbl_8006B620
    li r3, 0x0
    b lbl_8006B69C
lbl_8006B620:
    lwz r26, 0x8(r31)
    b lbl_8006B68C
lbl_8006B628:
    lwz r3, 0x30(r27)
    and. r0, r3, r30
    bne lbl_8006B688
    and. r0, r3, r29
    beq lbl_8006B688
    cmplw r27, r28
    bne lbl_8006B650
    lwz r0, 0x2c(r27)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_8006B688
lbl_8006B650:
    li r0, 0x0
    mr r3, r27
    stw r0, 0xc(r27)
    mr r4, r28
    mr r5, r25
    bl fn_8006B114
    cmpwi r3, 0x0
    beq lbl_8006B688
    lwz r0, 0xc(r31)
    stw r0, 0xc(r27)
    stw r27, 0xc(r31)
    lwz r3, 0x10(r31)
    addi r0, r3, 0x1
    stw r0, 0x10(r31)
lbl_8006B688:
    lwz r26, 0x8(r26)
lbl_8006B68C:
    lwz r27, 0x0(r26)
    cmplwi r27, 0x1
    bne lbl_8006B628
    lwz r3, 0xc(r31)
lbl_8006B69C:
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8006B6B0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8006B730
    cmplwi r3, 0x0
    beq lbl_8006B6D4
    lis r4, lbl_80228FE8@ha
    addi r4, r4, lbl_80228FE8@l
    bl HSD_LObjSetPosition
lbl_8006B6D4:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8006B6E4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    bl fn_8006B730
    cmplwi r3, 0x0
    beq lbl_8006B720
    addi r4, r1, 0x8
    bl HSD_LObjGetPosition
    lfs f2, 0x8(r1)
    lis r3, lbl_80228FE8@ha
    lfs f1, 0xc(r1)
    stfsu f2, lbl_80228FE8@l(r3)
    lfs f0, 0x10(r1)
    stfs f1, 0x4(r3)
    stfs f0, 0x8(r3)
lbl_8006B720:
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8006B730() {
    nofralloc
    lwz r4, lbl_80277A9C(r13)
    rlwinm r0, r3, 2, 22, 29
    lwzx r5, r4, r0
    b lbl_8006B790
lbl_8006B740:
    lhz r0, 0x0(r5)
    cmplwi r0, 0x6000
    bne lbl_8006B78C
    cmplwi r5, 0x0
    beq lbl_8006B798
    lwz r3, 0x28(r5)
    b lbl_8006B784
lbl_8006B75C:
    cmplwi r3, 0x0
    bne lbl_8006B76C
    li r4, 0x0
    b lbl_8006B770
lbl_8006B76C:
    lwz r4, 0xc(r3)
lbl_8006B770:
    lhz r0, 0x8(r3)
    clrlwi. r0, r0, 30
    opword 0x41820008 /* beq +8: MWCC lo juntaría con el blr */
    blr
lbl_8006B780:
    mr r3, r4
lbl_8006B784:
    cmplwi r3, 0x0
    bne lbl_8006B75C
lbl_8006B78C:
    lwz r5, 0x8(r5)
lbl_8006B790:
    cmplwi r5, 0x0
    bne lbl_8006B740
lbl_8006B798:
    li r3, 0x0
    blr
}

asm void fn_8006B7A0() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r3, lbl_802013DC@ha
    lis r4, lbl_802013D0@ha
    stw r0, 0x34(r1)
    addi r5, r3, lbl_802013DC@l
    stw r31, 0x2c(r1)
    lwzu r8, lbl_802013D0@l(r4)
    lwz r9, lbl_80278F7C(r2)
    lwz r7, 0x4(r4)
    lwz r6, 0x8(r4)
    lwz r4, 0x0(r5)
    lwz r3, 0x4(r5)
    lwz r0, 0x8(r5)
    stw r9, 0xc(r1)
    stw r8, 0x1c(r1)
    stw r7, 0x20(r1)
    stw r6, 0x24(r1)
    stw r4, 0x10(r1)
    stw r3, 0x14(r1)
    stw r0, 0x18(r1)
    bl HSD_LObjAlloc
    li r4, 0x7
    mr r31, r3
    bl HSD_LObjSetFlags
    lwz r0, 0xc(r1)
    mr r3, r31
    addi r4, r1, 0x8
    stw r0, 0x8(r1)
    bl HSD_LObjSetColor
    mr r3, r31
    addi r4, r1, 0x1c
    bl HSD_LObjSetPosition
    mr r3, r31
    addi r4, r1, 0x10
    bl HSD_LObjSetInterest
    lfs f1, lbl_80278F80(r2)
    mr r3, r31
    lfs f2, lbl_80278F84(r2)
    li r4, 0x0
    bl HSD_LObjSetDistAttn
    lfs f1, lbl_80278F88(r2)
    mr r3, r31
    li r4, 0x0
    bl HSD_LObjSetSpot
    lwz r0, 0x34(r1)
    mr r3, r31
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8006B86C() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r3, lbl_802013C4@ha
    stw r0, 0x34(r1)
    addi r5, r3, lbl_802013C4@l
    stw r31, 0x2c(r1)
    lwz r6, lbl_80278F78(r2)
    lwz r4, 0x0(r5)
    lwz r3, 0x4(r5)
    lwz r0, 0x8(r5)
    stw r6, 0xc(r1)
    stw r4, 0x10(r1)
    stw r3, 0x14(r1)
    stw r0, 0x18(r1)
    bl HSD_LObjAlloc
    li r4, 0x6
    mr r31, r3
    bl HSD_LObjSetFlags
    lwz r0, 0xc(r1)
    mr r3, r31
    addi r4, r1, 0x8
    stw r0, 0x8(r1)
    bl HSD_LObjSetColor
    mr r3, r31
    addi r4, r1, 0x10
    bl HSD_LObjSetPosition
    lfs f1, lbl_80278F80(r2)
    mr r3, r31
    lfs f2, lbl_80278F84(r2)
    li r4, 0x0
    bl HSD_LObjSetDistAttn
    lwz r0, 0x34(r1)
    mr r3, r31
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8006B900() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r3, lbl_802013B8@ha
    stw r0, 0x34(r1)
    addi r5, r3, lbl_802013B8@l
    stw r31, 0x2c(r1)
    lwz r6, lbl_80278F74(r2)
    lwz r4, 0x0(r5)
    lwz r3, 0x4(r5)
    lwz r0, 0x8(r5)
    stw r6, 0xc(r1)
    stw r4, 0x10(r1)
    stw r3, 0x14(r1)
    stw r0, 0x18(r1)
    bl HSD_LObjAlloc
    li r4, 0x5
    mr r31, r3
    bl HSD_LObjSetFlags
    lwz r0, 0xc(r1)
    mr r3, r31
    addi r4, r1, 0x8
    stw r0, 0x8(r1)
    bl HSD_LObjSetColor
    mr r3, r31
    addi r4, r1, 0x10
    bl HSD_LObjSetPosition
    lwz r0, 0x34(r1)
    mr r3, r31
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8006B980() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    lwz r0, lbl_80278F70(r2)
    stw r0, 0xc(r1)
    bl HSD_LObjAlloc
    li r4, 0x0
    mr r31, r3
    bl HSD_LObjSetFlags
    lwz r0, 0xc(r1)
    mr r3, r31
    addi r4, r1, 0x8
    stw r0, 0x8(r1)
    bl HSD_LObjSetColor
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8006B9D4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    b lbl_8006BA64
lbl_8006B9F4:
    lwz r3, lbl_80277AA4(r13)
    rlwinm r0, r30, 2, 22, 29
    lwzx r29, r3, r0
    b lbl_8006BA58
lbl_8006BA04:
    lhz r0, 0x0(r29)
    cmplwi r0, 0x6000
    bne lbl_8006BA54
    cmplwi r29, 0x0
    beq lbl_8006BA60
    lwz r3, 0x28(r29)
    b lbl_8006BA4C
lbl_8006BA20:
    cmplwi r3, 0x0
    bne lbl_8006BA30
    li r31, 0x0
    b lbl_8006BA34
lbl_8006BA30:
    lwz r31, 0xc(r3)
lbl_8006BA34:
    lhz r0, 0x8(r3)
    clrlwi. r0, r0, 30
    beq lbl_8006BA48
    li r4, 0x20
    bl HSD_LObjSetFlags
lbl_8006BA48:
    mr r3, r31
lbl_8006BA4C:
    cmplwi r3, 0x0
    bne lbl_8006BA20
lbl_8006BA54:
    lwz r29, 0x8(r29)
lbl_8006BA58:
    cmplwi r29, 0x0
    bne lbl_8006BA04
lbl_8006BA60:
    addi r30, r30, 0x1
lbl_8006BA64:
    lbz r0, lbl_80277A80(r13)
    cmpw r30, r0
    ble lbl_8006B9F4
    lwz r0, 0x24(r1)
    mr r3, r30
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8006BA90() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    b lbl_8006BB20
lbl_8006BAB0:
    lwz r3, lbl_80277AA4(r13)
    rlwinm r0, r30, 2, 22, 29
    lwzx r29, r3, r0
    b lbl_8006BB14
lbl_8006BAC0:
    lhz r0, 0x0(r29)
    cmplwi r0, 0x6000
    bne lbl_8006BB10
    cmplwi r29, 0x0
    beq lbl_8006BB1C
    lwz r3, 0x28(r29)
    b lbl_8006BB08
lbl_8006BADC:
    cmplwi r3, 0x0
    bne lbl_8006BAEC
    li r31, 0x0
    b lbl_8006BAF0
lbl_8006BAEC:
    lwz r31, 0xc(r3)
lbl_8006BAF0:
    lhz r0, 0x8(r3)
    clrlwi. r0, r0, 30
    beq lbl_8006BB04
    li r4, 0x20
    bl HSD_LObjClearFlags
lbl_8006BB04:
    mr r3, r31
lbl_8006BB08:
    cmplwi r3, 0x0
    bne lbl_8006BADC
lbl_8006BB10:
    lwz r29, 0x8(r29)
lbl_8006BB14:
    cmplwi r29, 0x0
    bne lbl_8006BAC0
lbl_8006BB1C:
    addi r30, r30, 0x1
lbl_8006BB20:
    lbz r0, lbl_80277A80(r13)
    cmpw r30, r0
    ble lbl_8006BAB0
    lwz r0, 0x24(r1)
    mr r3, r30
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8006BB4C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r3
    bne lbl_8006BBD8
    bl HSD_CObjGetCurrent
    mr r31, r3
    bl HSD_CObjGetFlags
    rlwinm. r0, r3, 0, 7, 7
    beq lbl_8006BBB0
    mr r3, r31
    bl HSD_CObjGetInvViewingMtxPtr
    lfs f0, lbl_80278F84(r2)
    addi r4, r1, 0x8
    mr r5, r4
    stfs f0, 0x8(r1)
    stfs f0, 0xc(r1)
    stfs f0, 0x10(r1)
    bl PSMTXMultVec
    lwz r3, 0x28(r30)
    addi r4, r1, 0x8
    bl HSD_LObjSetPosition
lbl_8006BBB0:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_8006BBC8
    lwz r3, 0x28(r30)
    bl HSD_LObjAnimAll
lbl_8006BBC8:
    lwz r3, 0x28(r30)
    bl HSD_LObjAddCurrent
    bl HSD_CObjGetCurrent
    bl HSD_LObjSetupInit
lbl_8006BBD8:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8006BBF0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bne lbl_8006BC34
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_8006BC24
    lwz r3, 0x28(r31)
    bl HSD_LObjAnimAll
lbl_8006BC24:
    lwz r3, 0x28(r31)
    bl HSD_LObjAddCurrent
    bl HSD_CObjGetCurrent
    bl HSD_LObjSetupInit
lbl_8006BC34:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8006BC48() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    li r31, 0x0
lbl_8006BC5C:
    li r3, 0x6000
    bl fn_801D8E20
    cmplwi r3, 0x0
    beq lbl_8006BC78
    bl fn_801D7E68
    addi r31, r31, 0x1
    b lbl_8006BC5C
lbl_8006BC78:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8006BC90() {
    nofralloc
    li r3, 0x0
    blr
}

asm void fn_8006BC98() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    ori r4, r5, 0x1
    stw r30, 0x8(r1)
    bl LoadObj
    cmplwi r3, 0x0
    bne lbl_8006BCC8
    li r3, 0x0
    b lbl_8006BD7C
lbl_8006BCC8:
    lwz r3, 0x28(r3)
    lwz r30, 0x8(r3)
    bl fn_80088390
    cmpw r31, r3
    blt lbl_8006BCE4
    li r3, 0x0
    b lbl_8006BD7C
lbl_8006BCE4:
    slwi r31, r31, 2
    lwzx r3, r30, r31
    lwz r3, 0x0(r3)
    bl HSD_LObjLoadDesc
    lwzx r4, r30, r31
    mr r30, r3
    lwz r4, 0x4(r4)
    cmplwi r4, 0x0
    beq lbl_8006BD14
    lwz r4, 0x0(r4)
    bl HSD_LObjAddAnimAll
    b lbl_8006BD1C
lbl_8006BD14:
    li r4, 0x0
    bl HSD_LObjAddAnimAll
lbl_8006BD1C:
    lfs f1, lbl_80278F84(r2)
    mr r3, r30
    bl HSD_LObjReqAnimByFlags
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 24, 24
    bne lbl_8006BD78
    mr r3, r30
    b lbl_8006BD70
lbl_8006BD44:
    cmplwi r3, 0x0
    bne lbl_8006BD54
    li r31, 0x0
    b lbl_8006BD58
lbl_8006BD54:
    lwz r31, 0xc(r3)
lbl_8006BD58:
    lhz r0, 0x8(r3)
    clrlwi. r0, r0, 30
    beq lbl_8006BD6C
    li r4, 0x20
    bl HSD_LObjSetFlags
lbl_8006BD6C:
    mr r3, r31
lbl_8006BD70:
    cmplwi r3, 0x0
    bne lbl_8006BD44
lbl_8006BD78:
    mr r3, r30
lbl_8006BD7C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8006BD94() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    lwz r3, 0x20(r3)
    cmplwi r3, 0x0
    bne lbl_8006BDC0
    li r3, 0x0
    b lbl_8006BE74
lbl_8006BDC0:
    lwz r3, 0x28(r3)
    lwz r30, 0x8(r3)
    bl fn_80088390
    cmpw r31, r3
    blt lbl_8006BDDC
    li r3, 0x0
    b lbl_8006BE74
lbl_8006BDDC:
    slwi r31, r31, 2
    lwzx r3, r30, r31
    lwz r3, 0x0(r3)
    bl HSD_LObjLoadDesc
    lwzx r4, r30, r31
    mr r30, r3
    lwz r4, 0x4(r4)
    cmplwi r4, 0x0
    beq lbl_8006BE0C
    lwz r4, 0x0(r4)
    bl HSD_LObjAddAnimAll
    b lbl_8006BE14
lbl_8006BE0C:
    li r4, 0x0
    bl HSD_LObjAddAnimAll
lbl_8006BE14:
    lfs f1, lbl_80278F84(r2)
    mr r3, r30
    bl HSD_LObjReqAnimByFlags
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 24, 24
    bne lbl_8006BE70
    mr r3, r30
    b lbl_8006BE68
lbl_8006BE3C:
    cmplwi r3, 0x0
    bne lbl_8006BE4C
    li r31, 0x0
    b lbl_8006BE50
lbl_8006BE4C:
    lwz r31, 0xc(r3)
lbl_8006BE50:
    lhz r0, 0x8(r3)
    clrlwi. r0, r0, 30
    beq lbl_8006BE64
    li r4, 0x20
    bl HSD_LObjSetFlags
lbl_8006BE64:
    mr r3, r31
lbl_8006BE68:
    cmplwi r3, 0x0
    bne lbl_8006BE3C
lbl_8006BE70:
    mr r3, r30
lbl_8006BE74:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8006BE8C() {
    nofralloc
    cmpwi r4, 0x0
    li r6, 0x1
    bne lbl_8006BEA4
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 14, 14
    beqlr
lbl_8006BEA4:
    lwz r5, 0x1c(r3)
    b lbl_8006BEEC
lbl_8006BEAC:
    cmpwi r4, 0x0
    bge lbl_8006BEC4
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 14, 14
    bne lbl_8006BEE4
    blr
lbl_8006BEC4:
    cmpw r6, r4
    bne lbl_8006BEE4
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 14, 14
    beqlr
    li r3, 0x0
    blr
    blr
lbl_8006BEE4:
    lwz r5, 0x8(r5)
    addi r6, r6, 0x1
lbl_8006BEEC:
    lwz r3, 0x0(r5)
    cmplwi r3, 0x1
    bne lbl_8006BEAC
    li r3, 0x0
    blr
}

asm void fn_8006BF00() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r27, r3
    mr r28, r4
    li r31, 0x0
    li r30, 0x0
    lwz r0, 0x0(r3)
    lwz r29, 0x20(r3)
    oris r0, r0, 0x1
    stw r0, 0x0(r3)
    b lbl_8006BF70
lbl_8006BF34:
    lwz r5, 0x0(r29)
    addi r3, r29, 0x14
    li r4, 0x0
    bl fn_8006C0E8
    lwz r6, 0x18(r27)
    addi r5, r3, 0x14
    addi r31, r31, 0x1
    addi r30, r30, 0x1
    lwz r4, 0x8(r6)
    stw r5, 0x4(r4)
    stw r3, 0x14(r3)
    stw r6, 0x18(r3)
    lwz r0, 0x8(r6)
    stw r0, 0x1c(r3)
    stw r5, 0x8(r6)
lbl_8006BF70:
    cmpw r30, r28
    blt lbl_8006BF34
    mr r3, r31
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8006BF90() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
lbl_8006BF9C:
    li r3, 0x0
    bl fn_8006C474
    cmplwi r3, 0x0
    beq lbl_8006BFB4
    bl fn_8006BFC4
    b lbl_8006BF9C
lbl_8006BFB4:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8006BFC4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr. r30, r3
    beq lbl_8006C010
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_8006C008
    lwz r31, 0x1c(r30)
    b lbl_8006BFFC
lbl_8006BFF4:
    bl fn_8006C028
    lwz r31, 0x8(r31)
lbl_8006BFFC:
    lwz r3, 0x0(r31)
    cmplwi r3, 0x1
    bne lbl_8006BFF4
lbl_8006C008:
    mr r3, r30
    bl fn_8006C028
lbl_8006C010:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8006C028() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, 0x1
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl fn_80065FD0
    mr r3, r31
    bl fn_80070F08
    lwz r3, 0x30(r31)
    cmplwi r3, 0x0
    beq lbl_8006C060
    bl fn_801D7E68
    b lbl_8006C068
lbl_8006C060:
    lwz r3, 0x34(r31)
    bl HSD_JObjRemoveAll
lbl_8006C068:
    mr r3, r31
    bl fn_8006C4D4
    lwz r3, 0x124(r31)
    cmplwi r3, 0x0
    beq lbl_8006C0C4
    li r4, 0x1
    bl fn_80065FD0
    lwz r3, 0x124(r31)
    bl fn_80070F08
    lwz r4, 0x124(r31)
    lwz r3, 0x30(r4)
    cmplwi r3, 0x0
    beq lbl_8006C0A4
    bl fn_801D7E68
    b lbl_8006C0AC
lbl_8006C0A4:
    lwz r3, 0x34(r4)
    bl HSD_JObjRemoveAll
lbl_8006C0AC:
    lwz r3, 0x124(r31)
    bl fn_8006C4D4
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x124(r31)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
lbl_8006C0C4:
    lis r3, lbl_80222BA8@ha
    mr r4, r31
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
#include "guest/ppcfp.h"
extern const gf32 lbl_80278EF0;  /* 0.0f */
extern const gf32 lbl_80278EF4;  /* 1.0f */
extern const gf64 lbl_80278F08;  /* 0.5 */
extern const gf64 lbl_80278F10;  /* 3.0 */
extern const gf32 lbl_80278F18;  /* 65536/360 */
extern GPTR(f32) lbl_8027703C;    /* tabla de senos */
void MATH_vec_euler_rotation(f32* out, f32* in);
void HSD_MtxSRT(f32* m, HSD_Vec3* vs, f32* r, HSD_Vec3* vt, HSD_Vec3* psv);
void PSMTXConcat(f32* a, f32* b, f32* ab);
#define F(p, i)    (((gf32*)(p))[i].v)
#define SIN16(i)   (((gf32*)GVP(f32, lbl_8027703C))[(i) & 0x3FFF].v)
#define DEG2IDX(d) ((s32)((u32)PPC_FCTIWZ(lbl_80278F18.v * (d)) + 2u) >> 2) /* RKO (01/10/26 08:15) — T5.46: fctiwz y suma en 32 bits */

/* RKO (01/10/26 08:15) — T5.46: fnmsub con un solo redondeo, como el asm (ppcdiff daba el último bit distinto) */
static f64 m1_fnmsub(f64 a, f64 c, f64 b) {
    f64 r = PPC_FMSUB(a, c, b);

    return isnan(r) ? r : -r;
}

static f32 m1_sqrt(f32 x) {
    if (x > lbl_80278EF0.v) {
        f64 e = PPC_FRSQRTE(x);

        e = (lbl_80278F08.v * e) * m1_fnmsub((f64)x, e * e, lbl_80278F10.v);
        e = (lbl_80278F08.v * e) * m1_fnmsub((f64)x, e * e, lbl_80278F10.v);
        e = (lbl_80278F08.v * e) * m1_fnmsub((f64)x, e * e, lbl_80278F10.v);
        return PPC_FRSP((f64)x * e);
    }
    return x;
}

/* eje (x, y, z) + giro (grados) → base que lleva X al eje · giro alrededor de X; luego escala y traslación */
void fn_80066974(f32* m, f32* q, HSD_Vec3* s, HSD_Vec3* t) {
    f32 inv = lbl_80278EF4.v / m1_sqrt(F(q, 0) * F(q, 0) + F(q, 1) * F(q, 1) + F(q, 2) * F(q, 2));
    f32 yy;
    f32 zz;
    f32 sum;

    F(m, 0) = F(q, 0) * inv;
    F(m, 4) = F(q, 1) * inv;
    F(m, 8) = F(q, 2) * inv;
    yy = F(m, 4) * F(m, 4);
    zz = F(m, 8) * F(m, 8);
    sum = yy + zz;
    if (lbl_80278EF0.v != sum) {
        f32 k;

        F(m, 1) = -F(m, 4);
        k = (lbl_80278EF4.v - F(m, 0)) / sum;
        F(m, 5) = PPC_FMADDS(zz, k, F(m, 0)); /* RKO (01/10/26 08:15) — T5.46: fmadds */
        F(m, 9) = k * (-F(m, 8) * F(m, 4));
        F(m, 2) = -F(m, 8);
        F(m, 6) = k * (-F(m, 8) * F(m, 4));
        F(m, 10) = PPC_FMADDS(yy, k, F(m, 0));
        if (lbl_80278EF0.v != F(q, 3)) {
            s32 i = DEG2IDX(F(q, 3));
            f32 sn = SIN16(i);
            f32 cs = SIN16(i + 0x1000);
            typedef struct DISC_STRUCT { f32 v[12]; } BEM;
            BEM rx;

            rx.v[0] = lbl_80278EF4.v;
            rx.v[1] = lbl_80278EF0.v;
            rx.v[2] = lbl_80278EF0.v;
            rx.v[3] = lbl_80278EF0.v;
            rx.v[4] = lbl_80278EF0.v;
            rx.v[5] = cs;
            rx.v[6] = -sn;
            rx.v[7] = lbl_80278EF0.v;
            rx.v[8] = lbl_80278EF0.v;
            rx.v[9] = sn;
            rx.v[10] = cs;
            rx.v[11] = lbl_80278EF0.v;
            PSMTXConcat(m, (f32*)&rx, m);
        }
    } else {
        s32 i = DEG2IDX(F(q, 3));
        f32 sn = SIN16(i);
        f32 cs = SIN16(i + 0x1000);

        F(m, 1) = lbl_80278EF0.v;
        F(m, 2) = lbl_80278EF0.v;
        F(m, 5) = cs;
        F(m, 6) = -sn;
        F(m, 9) = sn;
        F(m, 10) = cs;
    }
    if (s != NULL) {
        F(m, 0) *= s->x;
        F(m, 4) *= s->x;
        F(m, 8) *= s->x;
        F(m, 1) *= s->y;
        F(m, 5) *= s->y;
        F(m, 9) *= s->y;
        F(m, 2) *= s->z;
        F(m, 6) *= s->z;
        F(m, 10) *= s->z;
    }
    F(m, 3) = t->x;
    F(m, 7) = t->y;
    F(m, 11) = t->z;
}

/* matriz del JObj a partir de los parámetros del hueco (traslación +4, escala +0x14, eje-giro +0x24, Euler +0x34) */
void fn_8006682C(HSD_JObj* jobj, ModelSlot* slot, f32* mtx) {
    HSD_JObj* parent = DP(HSD_JObj, jobj->parent);
    HSD_Vec3* psv = (parent != NULL && parent->scl != 0) ? DP(HSD_Vec3, parent->scl) : NULL;
    gf32* p = (gf32*)((u8*)slot + 4);

    if (!(slot->flags & 2)) {
        if (!(slot->flags & 4)) {
            MATH_vec_euler_rotation((f32*)&p[12], (f32*)&p[8]);
        }
        jobj->rotate[0] = p[12].v;
        jobj->rotate[1] = p[13].v;
        jobj->rotate[2] = p[14].v;
        jobj->scale.x = p[4].v;
        jobj->scale.y = p[5].v;
        jobj->scale.z = p[6].v;
        jobj->translate.x = p[0].v;
        jobj->translate.y = p[1].v;
        jobj->translate.z = p[2].v;
    }
    if (!(slot->flags & 6)) {
        fn_80066974(mtx, (f32*)&p[8], &jobj->scale, &jobj->translate);
        (void)psv;
        return;
    }
    HSD_MtxSRT(mtx, &jobj->scale, (f32*)((u8*)jobj + 0x1C), &jobj->translate, psv);
}

/* 8 listas con centinela de 0x18 B (marca 1, anterior, siguiente, …, cuenta en +0x14) */
typedef struct DISC_STRUCT DynList {
    u32 mark;                  /* 0x00 1 = centinela / el propio nodo */
    gmem_u32 prev;             /* 0x04 */
    gmem_u32 next;             /* 0x08 */
    u32 unkC;                  /* 0x0C */
    u32 unk10;                 /* 0x10 */
    s32 count;                 /* 0x14 */
} DynList;

void fn_800680E0(DynList* l, int n) {
    int i;

    for (i = 0; i < n; i++, l++) {
        l->mark = 1;
        l->prev = GADDR(l);
        l->next = GADDR(l);
        l->unkC = 0;
        l->unk10 = 0;
        l->count = 0;
    }
}

extern const gf32 lbl_80278F2C;  /* 0.0f */

/* nodo de huesos dinámicos (0x40 B + n restricciones de 0x40 B) enganchado al principio de la lista */
u8* fn_80067FBC(int n, DynList* l) {
    u8* node = (u8*)F_LoadMalloc(lbl_80222BA8, (n << 6) + 0x40);
    int i;

#define NU32(o) (((gu32*)(node + (o)))->v)
#define NF32(o) (((gf32*)(node + (o)))->v)
    if (node == NULL) {
        return NULL;
    }
    NU32(0x20) = 0;
    NU32(0x28) = 0;
    ((gu32*)DP(u8, l->next))[1].v = GADDR(node);
    NU32(0x0) = GADDR(node);
    NU32(0x4) = GADDR(l);
    NU32(0x8) = l->next;
    l->next = GADDR(node);
    l->count++;
    NU32(0xC) = 0;
    NF32(0x10) = lbl_80278F2C.v;
    NF32(0x14) = lbl_80278F2C.v;
    NF32(0x18) = lbl_80278F2C.v;
    NF32(0x1C) = lbl_80278F2C.v;
    NU32(0x2C) = 0;
    NU32(0x30) = 0;
    NU32(0x34) = n;
    NU32(0x3C) = GADDR(node + 0x40);
    for (i = 0; i < n; i++) {
        u8* e = node + 0x40 + i * 0x40;

        ((gu32*)e)[0].v = 3;
        ((gu32*)e)[1].v = 0;
        ((gu32*)e)[2].v = 0;
        ((gu32*)e)[3].v = 0;
        ((gf32*)e)[4].v = lbl_80278F2C.v;
        ((gf32*)e)[5].v = lbl_80278F2C.v;
        ((gf32*)e)[6].v = lbl_80278F2C.v;
        ((gf32*)e)[7].v = lbl_80278F2C.v;
    }
#undef NU32
#undef NF32
    return node;
}

/* RKO (02/10/26 19:04) — T5.48: fn_80067D6C, como fn_80067FBC pero el nodo va al FINAL de la lista (tras el último, antes del
 * centinela) y se reserva con M_Alloc_Full. Era un stub (devolvía NULL) y el subopcode 0x46/04 (fn_801095D8, eft_proj.c)
 * escribía en nodo+0x30 → el port caía en cuanto el script lo ejecutaba. */
u8* fn_80067D6C(int n, DynList* l) {
    u8* node = (u8*)M_Alloc_Full(lbl_80222BA8, ((u32)n << 6) + 0x40);
    u8* last;
    int i;

#define NU32(o) (((gu32*)(node + (o)))->v)
#define NF32(o) (((gf32*)(node + (o)))->v)
    if (node == NULL) {
        return NULL;
    }
    NU32(0x20) = 0;
    NU32(0x28) = 0;
    last = DP(u8, l->prev);
    ((gu32*)DP(u8, ((gu32*)last)[2].v))[1].v = GADDR(node);   /* (último→siguiente)→anterior = nodo */
    NU32(0x0) = GADDR(node);
    NU32(0x4) = GADDR(last);
    NU32(0x8) = ((gu32*)last)[2].v;
    ((gu32*)last)[2].v = GADDR(node);
    l->count++;
    NU32(0xC) = 0;
    NF32(0x10) = lbl_80278F2C.v;
    NF32(0x14) = lbl_80278F2C.v;
    NF32(0x18) = lbl_80278F2C.v;
    NF32(0x1C) = lbl_80278F2C.v;
    NU32(0x2C) = 0;
    NU32(0x30) = 0;
    NU32(0x34) = n;
    NU32(0x3C) = GADDR(node + 0x40);
    for (i = 0; i < n; i++) {
        u8* e = DP(u8, NU32(0x3C)) + i * 0x40;
        ((gu32*)e)[0].v = 3;
        ((gu32*)e)[1].v = 0;
        ((gu32*)e)[2].v = 0;
        ((gu32*)e)[3].v = 0;
        ((gf32*)e)[4].v = lbl_80278F2C.v;
        ((gf32*)e)[5].v = lbl_80278F2C.v;
        ((gf32*)e)[6].v = lbl_80278F2C.v;
        ((gf32*)e)[7].v = lbl_80278F2C.v;
    }
#undef NU32
#undef NF32
    return node;
}
void fn_80067D14(u8* node, DynList* l) {
    gu32* n = (gu32*)node;

    if (n[1].v != 0) {
        u8* prev = DP(u8, n[1].v);
        u8* next = DP(u8, n[2].v);

        ((gu32*)prev)[2].v = GADDR(next);
        ((gu32*)next)[1].v = GADDR(prev);
        n[1].v = 0;
        l->count--;
    }
    SLIB_M_Free(GADDR(lbl_80222BA8), node);
}
/* RKO (27/09/26 13:09) — T5.29: nodo nuevo al final de la lista (tras el anterior del centinela) */
u8* fn_80067E94(int n, DynList* l) {
    u8* node = (u8*)F_LoadMalloc(lbl_80222BA8, (n << 6) + 0x40);
    u8* last;
    int i;

    if (node == NULL) {
        return NULL;
    }
#define NU32(o) (((gu32*)(node + (o)))->v)
#define NF32(o) (((gf32*)(node + (o)))->v)
    NU32(0x20) = 0;
    NU32(0x28) = 0;
    last = DP(u8, l->prev);
    ((gu32*)DP(u8, ((gu32*)last)[2].v))[1].v = GADDR(node);
    NU32(0x0) = GADDR(node);
    NU32(0x4) = GADDR(last);
    NU32(0x8) = ((gu32*)last)[2].v;
    ((gu32*)last)[2].v = GADDR(node);
    l->count++;
    NU32(0xC) = 0;
    NF32(0x10) = lbl_80278F2C.v;
    NF32(0x14) = lbl_80278F2C.v;
    NF32(0x18) = lbl_80278F2C.v;
    NF32(0x1C) = lbl_80278F2C.v;
    NU32(0x2C) = 0;
    NU32(0x30) = 0;
    NU32(0x34) = n;
    NU32(0x3C) = GADDR(node + 0x40);
    for (i = 0; i < n; i++) {
        u8* e = node + 0x40 + i * 0x40;

        ((gu32*)e)[0].v = 3;
        ((gu32*)e)[1].v = 0;
        ((gu32*)e)[2].v = 0;
        ((gu32*)e)[3].v = 0;
        ((gf32*)e)[4].v = lbl_80278F2C.v;
        ((gf32*)e)[5].v = lbl_80278F2C.v;
        ((gf32*)e)[6].v = lbl_80278F2C.v;
        ((gf32*)e)[7].v = lbl_80278F2C.v;
    }
#undef NU32
#undef NF32
    return node;
}

/* RKO (08/10/26 14:06) — T5.54: iniciar un nodo dinámico y engancharlo justo detrás del centinela de l (marca = el
 * propio nodo, +0x20/+0x28/+0xC/+0x2C/+0x30 a 0 y los cuatro floats de +0x10 a lbl_80278F2C), en el orden del asm. Lo
 * usa fn_80062E50 (code_800620c8.c) seguido de fn_80067A88: sin él, fn_80067A88 desenganchaba basura de la tarea. */
void fn_80067AB8(u8* node, DynList* l) {
    gu32* n = (gu32*)node;
    f32 z = lbl_80278F2C.v;

    n[0x20 / 4].v = 0;
    n[0x28 / 4].v = 0;
    ((gu32*)DP(u8, l->next))[1].v = GADDR(node);
    n[0].v = GADDR(node);
    n[1].v = GADDR(l);
    n[2].v = l->next;
    l->next = GADDR(node);
    l->count++;
    n[3].v = 0;
    ((gf32*)n)[4].v = z;
    ((gf32*)n)[5].v = z;
    ((gf32*)n)[6].v = z;
    ((gf32*)n)[7].v = z;
    n[0x2C / 4].v = 0;
    n[0x30 / 4].v = 0;
}

/* desenganchar un nodo sin liberarlo */
void fn_80067A88(u8* node, DynList* l) {
    gu32* n = (gu32*)node;

    if (n[1].v != 0) {
        u8* prev = DP(u8, n[1].v);
        u8* next = DP(u8, n[2].v);

        ((gu32*)prev)[2].v = GADDR(next);
        ((gu32*)next)[1].v = GADDR(prev);
        n[1].v = 0;
        l->count--;
    }
}
/* RKO (27/09/26 13:13) — T5.29: restricciones del nodo: 0 = todas desactivadas (bit 1), 1 = activar las de tipo 4-0x20, 2 = reiniciar */
void fn_80067C50(u8* node, int mode) {
    gu32* c = DP(gu32, ((gu32*)node)[0x3C / 4].v);
    s32 n = ((gs32*)node)[0x34 / 4].v;
    s32 i;

    for (i = 0; i < n; i++, c += 0x10) {
        switch (mode) {
        case 0:
            c->v |= 1;
            break;
        case 1:
            if (c->v & 0x3C) {
                c->v &= ~1;
            }
            break;
        case 2:
            c->v = 3;
            break;
        }
    }
}
/* RKO (30/09/26 15:44) — T5.44: accesores de la niebla de la escena (los usa el grupo 0x41 de la VM) */
extern u8 lbl_80228ED0[];   /* transición de niebla */
extern gu32 lbl_802770D8;   /* HSD_Fog actual */

void* fn_80066E94(void) { return lbl_80228ED0; }
void* fn_80066EA0(void) { return DP(void, lbl_802770D8.v); }

/* RKO (30/09/26 23:12) — T5.45: luces de la escena. Constructores de LObj por tipo (ambiental, infinita, puntual y
 * foco: color blanco, en el origen), búsqueda de la luz no ambiental de un GObj 0x6000, ocultar/mostrar todas, y los
 * render de los GObj de luces (fn_8006BB4C la pone en la posición de la cámara si esta lo pide; los dos la animan si no
 * hay pausa y la añaden a las actuales). Las HSD_LObj* son de lobj.c. */
#include "game/gobj.h"
#include "sysdolphin/lobj.h"

extern const GXColor lbl_80278F70;  /* 0xFFFFFFFF */
extern const GXColor lbl_80278F74;
extern const GXColor lbl_80278F78;
extern const GXColor lbl_80278F7C;
extern const gf32 lbl_80278F80;     /* 100.0f */
extern const gf32 lbl_80278F84;     /* 0.0f */
extern const gf32 lbl_80278F88;     /* 90.0f */
extern const HSD_Vec3 lbl_802013B8; /* (0, 0, 0) */
extern const HSD_Vec3 lbl_802013C4;
extern const HSD_Vec3 lbl_802013D0;
extern const HSD_Vec3 lbl_802013DC;
extern HSD_Vec3 lbl_80228FE8;       /* posición guardada de la luz (fn_8006B6E4 / fn_8006B6B0) */
struct HSD_CObj;
u32 HSD_CObjGetFlags(struct HSD_CObj* c);
f32* HSD_CObjGetInvViewingMtxPtr(void* cobj);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
HSD_GObj* fn_801D8E20(u16 classifier);

/* primera LObj no ambiental de los GObj de luces (0x6000) desde el primero del gx_link i (sigue la lista de p_link,
 * como el original) */
void* fn_8006B730(u8 i) {
    HSD_GObj* g;

    for (g = DP(HSD_GObj, GARR(lbl_80277A9C, i)); g != NULL; g = DP(HSD_GObj, g->next)) {
        u32 l;

        if (g->classifier != 0x6000) continue;
        for (l = g->hsd_obj; l != 0;) {
            HSD_LObj* p = DP(HSD_LObj, l);

            l = p->next;
            if (p->flags & LOBJ_TYPE_MASK) return (void*)p;
        }
    }
    return NULL;
}

/* restaurar la posición guardada en la luz del enlace i */
void fn_8006B6B0(u8 i) {
    void* l = fn_8006B730(i);

    if (l != NULL) HSD_LObjSetPosition(l, &lbl_80228FE8);
}

/* guardar la posición de la luz del enlace i */
void fn_8006B6E4(u8 i) {
    HSD_LObj* l = (HSD_LObj*)fn_8006B730(i);

    if (l != NULL) {
        HSD_Vec3 v;

        v.x = v.y = v.z = 0.0f; /* el original copia lo que haya en su pila si la LObj no tiene posición */
        HSD_LObjGetPosition(l, (void*)&v);
        lbl_80228FE8.x = v.x;
        lbl_80228FE8.y = v.y;
        lbl_80228FE8.z = v.z;
    }
}

/* foco (7 = foco + difusa) en el origen mirando al origen, 100 de distancia, 90° */
void* fn_8006B7A0(s32 a, s32 b) {
    HSD_Vec3 pos = lbl_802013D0;
    HSD_Vec3 at = lbl_802013DC;
    GXColor c = lbl_80278F7C;
    HSD_LObj* l;

    (void)a;
    (void)b;
    l = HSD_LObjAlloc();
    HSD_LObjSetFlags(l, 7);
    HSD_LObjSetColor(l, &c);
    HSD_LObjSetPosition((void*)l, &pos);
    HSD_LObjSetInterest(l, &at);
    HSD_LObjSetDistAttn((void*)l, lbl_80278F80.v, lbl_80278F84.v, 0);
    HSD_LObjSetSpot(l, lbl_80278F88.v, 0);
    return (void*)l;
}

/* puntual (6 = puntual + difusa) */
void* fn_8006B86C(s32 a, s32 b) {
    HSD_Vec3 pos = lbl_802013C4;
    GXColor c = lbl_80278F78;
    HSD_LObj* l;

    (void)a;
    (void)b;
    l = HSD_LObjAlloc();
    HSD_LObjSetFlags(l, 6);
    HSD_LObjSetColor(l, &c);
    HSD_LObjSetPosition((void*)l, &pos);
    HSD_LObjSetDistAttn((void*)l, lbl_80278F80.v, lbl_80278F84.v, 0);
    return (void*)l;
}

/* infinita (5 = infinita + difusa) */
void* fn_8006B900(s32 a, s32 b) {
    HSD_Vec3 pos = lbl_802013B8;
    GXColor c = lbl_80278F74;
    HSD_LObj* l;

    (void)a;
    (void)b;
    l = HSD_LObjAlloc();
    HSD_LObjSetFlags(l, 5);
    HSD_LObjSetColor(l, &c);
    HSD_LObjSetPosition((void*)l, &pos);
    return (void*)l;
}

/* ambiental */
void* fn_8006B980(s32 a, s32 b) {
    GXColor c = lbl_80278F70;
    HSD_LObj* l;

    (void)a;
    (void)b;
    l = HSD_LObjAlloc();
    HSD_LObjSetFlags(l, 0);
    HSD_LObjSetColor(l, &c);
    return (void*)l;
}

/* ocultar (on) o mostrar las luces no ambientales de todos los GObj 0x6000; devuelve el nº de p_links + 1 */
static s32 m1_lights_hidden(int on) {
    s32 i;

    for (i = 0; i <= lbl_80277A80.p_link_max; i++) {
        HSD_GObj* g;

        for (g = DP(HSD_GObj, GARR(lbl_80277AA4, (u8)i)); g != NULL; g = DP(HSD_GObj, g->next)) {
            u32 l;

            if (g->classifier != 0x6000) continue;
            for (l = g->hsd_obj; l != 0;) {
                HSD_LObj* p = DP(HSD_LObj, l);

                l = p->next;
                if (p->flags & LOBJ_TYPE_MASK) {
                    if (on) HSD_LObjSetFlags(p, LOBJ_HIDDEN);
                    else HSD_LObjClearFlags(p, LOBJ_HIDDEN);
                }
            }
        }
    }
    return i;
}

s32 fn_8006B9D4(void) { return m1_lights_hidden(1); }
s32 fn_8006BA90(void) { return m1_lights_hidden(0); }

/* render del GObj de una luz que sigue a la cámara (flag 0x01000000 de la CObj actual: en su origen) */
void fn_8006BB4C(void* gobj, int pass) {
    HSD_GObj* g = (HSD_GObj*)gobj;
    void* cobj;

    if (pass != 0) return;
    cobj = HSD_CObjGetCurrent();
    if (HSD_CObjGetFlags((struct HSD_CObj*)cobj) & 0x01000000) {
        f32* m = HSD_CObjGetInvViewingMtxPtr(cobj);
        HSD_Vec3 v;

        v.x = lbl_80278F84.v;
        v.y = lbl_80278F84.v;
        v.z = lbl_80278F84.v;
        PSMTXMultVec(m, (void*)&v, (void*)&v);
        HSD_LObjSetPosition(DP(void, g->hsd_obj), &v);
    }
    if (lbl_80222FB0.value == 0) HSD_LObjAnimAll(DP(HSD_LObj, g->hsd_obj));
    HSD_LObjAddCurrent(DP(HSD_LObj, g->hsd_obj));
    HSD_LObjSetupInit(HSD_CObjGetCurrent());
}

/* render del GObj de luces: animar (sin pausa) y añadir a las actuales */
void fn_8006BBF0(void* gobj, int pass) {
    HSD_GObj* g = (HSD_GObj*)gobj;

    if (pass != 0) return;
    if (lbl_80222FB0.value == 0) HSD_LObjAnimAll(DP(HSD_LObj, g->hsd_obj));
    HSD_LObjAddCurrent(DP(HSD_LObj, g->hsd_obj));
    HSD_LObjSetupInit(HSD_CObjGetCurrent());
}

/* borrar todos los GObj de luces; devuelve cuántos */
s32 fn_8006BC48(void) {
    s32 n = 0;
    HSD_GObj* g;

    while ((g = fn_801D8E20(0x6000)) != NULL) {
        fn_801D7E68(g);
        n++;
    }
    return n;
}

s32 fn_8006BC90(void) { return 0; }

extern u8 lbl_802233A8[];  /* +4: 0x80 = no ocultar las luces de los .dat */
s32 fn_80088390(void* scene);

/* luz idx de la escena de un .dat (lista nula de {LightDesc*, LightAnim**} en +8), con su animación en el frame 0;
 * sin el bit 0x80 de lbl_802233A8+4 se ocultan sus luces no ambientales */
static void* m1_scene_light(ObjEntry* e, s32 idx) {
    u8* scene = DP(u8, e->scene);
    u32 lights = ((gu32*)(scene + 8))->v;
    u32 anim;
    HSD_LObj* l;

    if (idx >= fn_80088390(scene)) return NULL;
    l = (HSD_LObj*)HSD_LObjLoadDesc(DP(void, ((gu32*)DP(u8, ((gu32*)DP(u8, lights + (u32)idx * 4u))->v))[0].v));
    anim = ((gu32*)DP(u8, ((gu32*)DP(u8, lights + (u32)idx * 4u))->v))[1].v;
    HSD_LObjAddAnimAll(l, anim != 0 ? DP(HSD_LightAnim, ((gu32*)DP(u8, anim))->v) : NULL);
    HSD_LObjReqAnimByFlags(l, lbl_80278F84.v);
    if (!(((gu32*)(lbl_802233A8 + 4))->v & 0x80)) {
        u32 p = GADDR(l);

        while (p != 0) {
            HSD_LObj* q = DP(HSD_LObj, p);

            p = q->next;
            if (q->flags & LOBJ_TYPE_MASK) HSD_LObjSetFlags(q, LOBJ_HIDDEN);
        }
    }
    return (void*)l;
}

void* fn_8006BC98(char* path, s32 idx, u32 types) {
    ObjEntry* e = LoadObj(path, types | OBJ_DAT);

    if (e == NULL) return NULL;
    return m1_scene_light(e, idx);
}

/* lo mismo con el .dat del modelo (GameModel +0x20) */
void* fn_8006BD94(void* m, s32 i) {
    ObjEntry* e = DP(ObjEntry, ((GameModel*)m)->obj);

    if (e == NULL) return NULL;
    return m1_scene_light(e, i);
}

/* RKO (01/10/26 08:04) — T5.46: niebla de la escena y copias de un modelo (C del port, escrito desde el asm) */
void HSD_FogSet(void* fog);
void* HSD_FogLoadDesc(void* desc);   /* fog.c, sin C del port */
GameModel* fn_8006C0E8(char* path, int idx, u32 flags); /* model.c */

/* poner la niebla actual (lbl_802770D8) si el bit 0x100 de lbl_802233A8+4 lo permite; si no, ninguna */
void fn_80066ECC(void) {
    if (((gu32*)(lbl_802233A8 + 4))->v & 0x100) {
        HSD_FogSet(DP(void, lbl_802770D8.v));
    } else {
        HSD_FogSet(NULL);
    }
}

/* RKO (02/10/26 21:46) — T5.50: fog_disable, sin niebla (HSD_FogSet(NULL)); la llaman los dibujos 2D y de escena */
void fog_disable(void);
void fog_disable(void) { HSD_FogSet(NULL); }

/* niebla de la escena del .dat del modelo (GameModel +0x20; lista de descriptores en +0xC de la escena): carga la
 * primera, la deja como actual con tipo 4 (+0x8) y la devuelve; sin .dat o sin lista, NULL sin tocar la actual */
void* fn_80067034(void* m) {
    ObjEntry* e = DP(ObjEntry, ((GameModel*)m)->obj);
    u32 l;
    void* fog;

    if (e == NULL) return NULL;
    l = ((gu32*)(DP(u8, e->scene) + 0xC))->v;
    if (l == 0) return NULL;
    fog = HSD_FogLoadDesc(DP(void, ((gu32*)DP(u8, l))->v));
    lbl_802770D8.v = GADDR(fog);
    if (fog != NULL) ((gu32*)((u8*)fog + 0x8))->v = 4;
    return fog;
}

/* copia i del modelo (lista de +0x14; la 0 es el propio modelo) saltando las ocultas (bit 0x20000 de +0x0); i < 0: la
 * primera copia visible. NULL si no hay o si la i-ésima está oculta */
void* fn_8006BE8C(void* model, s32 i) {
    GameModel* m = (GameModel*)model;
    u32 l;
    s32 k = 1;

    if (i == 0 && !(m->unk0 & 0x20000)) return model;
    for (l = m->anims.next;; k++) {
        ObjLink* n = DP(ObjLink, l);
        u32 o = n->owner;
        GameModel* g;

        if (o == 1) return NULL;
        g = DP(GameModel, o);
        if (i < 0) {
            if (!(g->unk0 & 0x20000)) return (void*)g;
        } else if (k == i) {
            return (g->unk0 & 0x20000) ? NULL : (void*)g;
        }
        l = n->next;
    }
}

/* n copias del modelo (cargadas del mismo .dat: nombre y tipos de su ObjEntry, modelo 0), enganchadas al final de su
 * lista de +0x14; marca el modelo con el bit 0x10000. Devuelve cuántas */
s32 fn_8006BF00(void* m, s32 n) {
    GameModel* g = (GameModel*)m;
    ObjEntry* e;
    s32 cnt = 0;
    s32 i;

    e = DP(ObjEntry, g->obj);
    g->unk0 = g->unk0 | 0x10000;
    for (i = 0; i < n; i++) {
        u32 fl = e->flags;
        GameModel* c = fn_8006C0E8(e->name, 0, fl);
        ObjLink* last = DP(ObjLink, g->anims.prev);
        u32 node = GADDR(c) + 0x14u;

        cnt++;
        DP(ObjLink, last->next)->prev = node;
        c->anims.owner = GADDR(c);
        c->anims.prev = GADDR(last);
        c->anims.next = last->next;
        last->next = node;
    }
    return cnt;
}

/* RKO (02/10/26 14:12) — T5.47: C del port de fn_80066F10, fn_8006BFC4 y fn_8006C028, desde el asm: render del GObj
 * de niebla y borrado de un modelo con sus copias. */
void fn_80070F08(void* m);   /* modeldyn.c: libera las dos HSD_Shadow del modelo */
void fn_8006C4D4(GameModel* m); /* model.c: quitarlo de la lista global */

/* render del GObj de niebla (pase ignorado): con el bit 0x100 de lbl_802233A8+4 pone su HSD_Fog y la deja como actual;
 * sin él, ninguna */
void fn_80066F10(void* gobj, int pass) {
    u32 fog = ((HSD_GObj*)gobj)->hsd_obj;

    (void)pass;
    if (((gu32*)(lbl_802233A8 + 4))->v & 0x100) {
        HSD_FogSet(DP(void, fog));
        lbl_802770D8.v = fog;
    } else {
        HSD_FogSet(NULL);
        lbl_802770D8.v = 0;
    }
}

/* RKO (08/10/26 13:50) — T5.54: C del port de fn_80066F6C, desde el asm: borrar todos los GObj de niebla (0x7000; como
 * fn_8006BC48 con las luces), quitar la niebla (HSD_FogSet(NULL)) y la actual (lbl_802770D8 = 0). Devuelve cuántos */
s32 fn_80066F6C(void) {
    s32 n = 0;
    HSD_GObj* g;

    while ((g = fn_801D8E20(0x7000)) != NULL) {
        fn_801D7E68(g);
        n++;
    }
    HSD_FogSet(NULL);
    lbl_802770D8.v = 0;
    return n;
}

/* borrar el modelo: sus sombras, su GObj (+0x30) o su árbol de JObj, quitarlo de la lista global y liberarlo; con el
 * gemelo de +0x124, lo mismo antes (releyendo +0x124 en cada paso, como el asm) */
void fn_8006C028(GameModel* m) {
    fn_80065FD0(m, 1);
    fn_80070F08((void*)m);
    if (m->unk30 != 0) {
        fn_801D7E68(DP(HSD_GObj, m->unk30));
    } else {
        HSD_JObjRemoveAll(DP(HSD_JObj, m->jobj));
    }
    fn_8006C4D4(m);
    if (m->twin != 0) {
        GameModel* t;

        fn_80065FD0(DP(GameModel, m->twin), 1);
        fn_80070F08(DP(void, m->twin));
        t = DP(GameModel, m->twin);
        if (t->unk30 != 0) {
            fn_801D7E68(DP(HSD_GObj, t->unk30));
        } else {
            HSD_JObjRemoveAll(DP(HSD_JObj, t->jobj));
        }
        fn_8006C4D4(DP(GameModel, m->twin));
        SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, m->twin));
    }
    SLIB_M_Free(GADDR(lbl_80222BA8), (void*)m);
}

/* borrar el modelo m (NULL: nada) y, si tiene copias (bit 0x10000), antes cada copia de su lista de +0x14 hasta el
 * centinela (owner 1); el siguiente nodo se lee después de liberar la copia, como el asm */
void fn_8006BFC4(void* m) {
    GameModel* g = (GameModel*)m;

    if (g == NULL) return;
    if (g->unk0 & 0x10000) {
        ObjLink* n = DP(ObjLink, g->anims.next);
        u32 o;

        while ((o = n->owner) != 1) {
            fn_8006C028(DP(GameModel, o));
            n = DP(ObjLink, n->next);
        }
    }
    fn_8006C028(g);
}

/* RKO (03/10/26 14:47) — T5.51: C del port de fn_80067444, desde el asm. Suma de los empujes de los nodos que chocan: recorre
 * la cadena de la DynList l (+0xC, enlazada por el +0xC de cada nodo; la llena fn_80074C60) y, de cada restricción del nodo
 * (0x40 B en +0x3C, cuántas en +0x34, releída en cada vuelta) sin los bits 3 ni 0x40000000 y con módulo (+0x1C) > 0, suma a
 * lbl_8022342C+0xAE0 su vector (+0x10) normalizado por ese módulo; si el vector es nulo, antes le suma 1e-5 a x (en la propia
 * restricción). Deja en +0x864/+0x860 la última restricción y su nodo. Devuelve el último +0x1C leído (aunque no pase de 0),
 * o 0 si no hay ninguna. Un solo argumento: el original no lee r4 (seq7.c le pasa además lbl_80228F28; ver followups). */
extern u8 lbl_8022342C[];
extern const gf32 lbl_80278F30;  /* 1.0f */
extern const gf32 lbl_80278F34;  /* 1e-5 */
f32 PSVECMag(const void* v);
#define DLU32(a, o) (((gu32*)DP(u8, (u32)(a) + (u32)(o)))->v)
#define DLF32(a, o) (((gf32*)DP(u8, (u32)(a) + (u32)(o)))->v)

f32 fn_80067444(DynList* l) {
    u32 g = GADDR(lbl_8022342C);
    f32 w = lbl_80278F2C.v;
    u32 c = l->unkC;

    DLF32(g, 0xAE0) = w;
    DLF32(g, 0xAE4) = w;
    DLF32(g, 0xAE8) = w;
    DLF32(g, 0xAEC) = w;
    DLU32(g, 0x864) = 0;
    for (; c != 0; c = DLU32(c, 0xC)) {
        u32 q = DLU32(c, 0x3C);
        s32 i;

        for (i = 0; i < (s32)DLU32(c, 0x34); i++, q += 0x40u) {
            u32 f = DLU32(q, 0x0);
            f32 mag, k, n0, n1, n2, a0, a1, a2;

            if ((f & 3) || (f & 0x40000000)) continue;
            w = DLF32(q, 0x1C);
            /* fcmpo + ble: solo si w > 0 (NaN no pasa) */
            if (!(w > lbl_80278F2C.v)) continue;
            mag = PSVECMag(DP(void, q + 0x10u));
            /* fcmpu + beq: con NaN se normaliza directamente */
            if (lbl_80278F2C.v == mag) {
                DLF32(q, 0x10) = DLF32(q, 0x10) + lbl_80278F34.v;
                mag = PSVECMag(DP(void, q + 0x10u));
            }
            k = lbl_80278F30.v / mag;
            n0 = DLF32(q, 0x10) * k;
            n1 = DLF32(q, 0x14) * k;
            n2 = DLF32(q, 0x18) * k;
            n0 = n0 * w;
            n1 = n1 * w;
            n2 = n2 * w;
            a0 = DLF32(g, 0xAE0);
            a1 = DLF32(g, 0xAE4);
            a2 = DLF32(g, 0xAE8);
            DLF32(g, 0xAE0) = a0 + n0;
            DLF32(g, 0xAE4) = a1 + n1;
            DLF32(g, 0xAE8) = a2 + n2;
            DLU32(g, 0x864) = q;
            DLU32(g, 0x860) = c;
        }
    }
    return w;
}

/* RKO (08/10/26 14:28) — T5.54: C del port de fn_80067098, desde el asm (la llama fn_80061E14 cuando fn_8006B40C
 * encuentra algo). Suelo bajo v (y = el tope): de cada restricción activa (sin los bits 1-2) con módulo +0x1C != 0
 * (fcmpu: un NaN cuenta) de la cadena de list (+0xC, como en fn_80067444), las de tipo 0x10 con el bit 0x08000000
 * (punto = traslación de su matriz +0x4 más su +0x30) o tipo 0x20 con el 0x04000000 (más su +0x20) guardan ese punto
 * en su +0x10; las demás no se tocan. Si su y (+0x14) < y (sin NaN) y d = v.y - esa y no es <= -1e-4 (un NaN pasa) y
 * es menor que la mejor (sin NaN), gana: lbl_8022342C+0x864 = la restricción, +0x860 su nodo y +0x60 su índice
 * (+0x864 y +0x60 a 0 al entrar, tras leer la cadena). Devuelve la mejor d desde 100000.0 (si no cambia, -1.0). La
 * cuenta (+0x34) se relee en cada vuelta */
extern const gf32 lbl_80278F28;  /* -1.0f */
extern const gf32 lbl_80278F38;  /* 100000.0f */
extern const gf32 lbl_80278F3C;  /* -1e-4f */
extern const gf64 lbl_80278F40;  /* 100000.0 */
f32 fn_80067098(void* v, void* list, f32 y) {
    u32 g = GADDR(lbl_8022342C);
    u32 pv = GADDR(v);
    f32 best = lbl_80278F38.v;
    u32 c = DLU32(GADDR(list), 0xC);

    DLU32(g, 0x864) = 0;
    DLU32(g, 0x60) = 0;
    for (; c != 0; c = DLU32(c, 0xC)) {
        u32 q = DLU32(c, 0x3C);
        s32 i;

        for (i = 0; i < (s32)DLU32(c, 0x34); i++, q += 0x40u) {
            u32 f = DLU32(q, 0x0);
            int hit = 0;
            f32 d;

            if (f & 3) continue;
            if (lbl_80278F2C.v == DLF32(q, 0x1C)) continue;
            if ((f & 0x10) && (f & 0x08000000)) {
                u32 m = DLU32(q, 0x4);
                f32 o = DLF32(q, 0x30);
                f32 mx = DLF32(m, 0xC);
                f32 mz = DLF32(m, 0x2C);
                f32 my = DLF32(m, 0x1C);

                hit = 1;
                DLF32(q, 0x10) = mx + o;
                DLF32(q, 0x14) = my + DLF32(q, 0x34);
                DLF32(q, 0x18) = mz + DLF32(q, 0x38);
            } else if ((f & 0x20) && (f & 0x04000000)) {
                u32 m = DLU32(q, 0x4);
                f32 o = DLF32(q, 0x20);
                f32 mx = DLF32(m, 0xC);
                f32 mz = DLF32(m, 0x2C);
                f32 my = DLF32(m, 0x1C);

                hit = 1;
                DLF32(q, 0x10) = mx + o;
                DLF32(q, 0x14) = my + DLF32(q, 0x24);
                DLF32(q, 0x18) = mz + DLF32(q, 0x28);
            }
            if (!hit) continue;
            if (!(DLF32(q, 0x14) < y)) continue;           /* fcmpo + bge */
            d = DLF32(pv, 0x4) - DLF32(q, 0x14);
            if (d <= lbl_80278F3C.v) continue;              /* cror lt|eq + beq: un NaN sigue */
            if (!(best > d)) continue;                      /* fcmpo + ble */
            best = d;
            DLU32(g, 0x864) = q;
            DLU32(g, 0x860) = c;
            DLU32(g, 0x60) = (u32)i;
        }
    }
    if (lbl_80278F40.v == (f64)best) return lbl_80278F28.v;
    return best;
}
#undef DLU32
#undef DLF32

/* RKO (04/10/26 08:54) — T5.53: C del port de fn_80067B10, fn_8006B114, fn_8006B5AC y fn_80066C60, desde el asm. Las
 * restricciones de un nodo de huesos dinámicos son bloques de 0x40 B (en +0x3C, cuántas en +0x34): +0x0 flags (bits 1-2 =
 * desactivada; 4/8/0x10/0x20 = tipo de forma), +0x10 vector de empuje, +0x1C su módulo. Las firmas siguen a las de
 * code_800376b0.c y seq7.c (punteros como void*). */
#include "guest/ppcint.h"
#define NDU32(a, o) (((gu32*)DP(u8, (u32)(a) + (u32)(o)))->v)
#define NDS32(a, o) (((gs32*)DP(u8, (u32)(a) + (u32)(o)))->v)
#define NDF32(a, o) (((gf32*)DP(u8, (u32)(a) + (u32)(o)))->v)

/* activar/desactivar las restricciones del nodo cuyo +0x0 tenga algún bit de mask: 0 = poner el bit 1, 1 = quitarlo,
 * 2 = poner el bit 2, 3 = quitarlo; otro modo, nada. La cuenta (+0x34) y la tabla (+0x3C) se releen en cada vuelta */
void fn_80067B10(void* node, s32 mode, u32 mask) {
    u32 n = GADDR(node);
    u32 off = 0;
    s32 i;

    for (i = 0; i < NDS32(n, 0x34); i++, off += 0x40u) {
        u32 c = NDU32(n, 0x3C) + off;
        u32 v = NDU32(c, 0x0);

        if (!(v & mask)) continue;
        switch (mode) {
        case 0: NDU32(c, 0x0) = v | 1; break;
        case 1: NDU32(c, 0x0) = v & ~1u; break;
        case 2: NDU32(c, 0x0) = v | 2; break;
        case 3: NDU32(c, 0x0) = v & ~2u; break;
        default: break;
        }
    }
}

/* RKO (04/10/26 10:24) — T5.53: pruebas de choque por forma. Reciben dos restricciones y el vector de empuje (+0x10) de la
 * del nodo. fn_8006AC80, fn_80069D00 y fn_8006A104 tienen C del port más abajo; fn_8006A48C, fn_80069490 y fn_80068D00
 * todavía no: en el port son stubs que devuelven 0 («no choca»).
 * RKO (08/10/26 14:03) — T5.54: ya tienen C las tres (más abajo, tras fn_8006A104) */
s32 fn_8006AC80(void* a, void* b, void* push);
s32 fn_80069D00(void* a, void* b, void* push);
s32 fn_8006A48C(void* a, void* b, void* push);
s32 fn_8006A104(void* a, void* b, void* push);
s32 fn_80069490(void* a, void* b, void* push);
s32 fn_80068D00(void* a, void* b, void* push);
extern const gf32 lbl_80278F58;  /* 0.0f */
extern const gf32 lbl_80278F5C;  /* -1.0f */

/* RKO (04/10/26 09:18) — T5.53: C del port de fn_8006AC80, desde el asm. Choque esfera-esfera: centro de cada restricción
 * (con el bit 0x800 de +0x0, la traslación de su matriz +0x4; si no, +0x20 por esa matriz) y radio (+0x2C; con el bit
 * 0x10000, el módulo de (r, 0, 0) pasado por fn_80087EEC con la matriz). push = ca - cb; si |push| <= ra + rb (fcmpo + ble:
 * también con NaN), push+0xC = el solape y devuelve 1; si no, 0. push puede ser el +0x10 de b: b se lee entero antes */
void fn_80087EEC(f32* d, f32* m, f32* v);   /* code_80087b48.c (C del port desde T5.79, P1) */
s32 fn_8006AC80(void* a, void* b, void* push) {
    typedef struct DISC_STRUCT { f32 v[3]; } AcV3;
    u32 pa = GADDR(a);
    u32 pb = GADDR(b);
    u32 po = GADDR(push);
    AcV3 ca, cb, t;
    f32 sum;
    f32 d;

    if (NDU32(pa, 0x0) & 0x800) {
        u32 m = NDU32(pa, 0x4);

        ca.v[0] = NDF32(m, 0xC);
        ca.v[1] = NDF32(m, 0x1C);
        ca.v[2] = NDF32(m, 0x2C);
    } else {
        ca.v[0] = NDF32(pa, 0x20);
        ca.v[1] = NDF32(pa, 0x24);
        ca.v[2] = NDF32(pa, 0x28);
        PSMTXMultVec(DP(f32, NDU32(pa, 0x4)), (void*)&ca, (void*)&ca);
    }
    if (NDU32(pb, 0x0) & 0x800) {
        u32 m = NDU32(pb, 0x4);

        cb.v[0] = NDF32(m, 0xC);
        cb.v[1] = NDF32(m, 0x1C);
        cb.v[2] = NDF32(m, 0x2C);
    } else {
        cb.v[0] = NDF32(pb, 0x20);
        cb.v[1] = NDF32(pb, 0x24);
        cb.v[2] = NDF32(pb, 0x28);
        PSMTXMultVec(DP(f32, NDU32(pb, 0x4)), (void*)&cb, (void*)&cb);
    }
    if (!(NDU32(pa, 0x0) & 0x10000)) {
        sum = NDF32(pa, 0x2C);
    } else {
        t.v[0] = NDF32(pa, 0x2C);
        t.v[1] = lbl_80278F58.v;
        t.v[2] = lbl_80278F58.v;
        fn_80087EEC((f32*)&t, DP(f32, NDU32(pa, 0x4)), (f32*)&t);
        sum = PSVECMag((void*)&t);
    }
    if (!(NDU32(pb, 0x0) & 0x10000)) {
        sum = sum + NDF32(pb, 0x2C);
    } else {
        t.v[0] = NDF32(pb, 0x2C);
        t.v[1] = lbl_80278F58.v;
        t.v[2] = lbl_80278F58.v;
        fn_80087EEC((f32*)&t, DP(f32, NDU32(pb, 0x4)), (f32*)&t);
        sum = sum + PSVECMag((void*)&t);
    }
    NDF32(po, 0x0) = ca.v[0] - cb.v[0];
    NDF32(po, 0x4) = ca.v[1] - cb.v[1];
    NDF32(po, 0x8) = ca.v[2] - cb.v[2];
    d = PSVECMag(DP(void, po));
    if (d > sum) return 0;
    NDF32(po, 0xC) = sum - d;
    return 1;
}

/* RKO (04/10/26 09:27) — T5.53: C del port de fn_80069D00, desde el asm. Choque cápsula-esfera: a es la cápsula (extremos
 * p0 = +0x20 y p1 = +0x30, radio +0x2C) y b la esfera (como en fn_8006AC80). p0 pasa por la matriz +0x4 de a. p1: con el
 * bit 0x10000000 de a+0x0 no se transforma, y si además falta el 0x20000000, a+0x30 recibe p0 ya transformado (el p1 local
 * se queda como estaba); sin él, pasa por la matriz +0xC (si existe y falta el 0x20000000) o por la +0x4. Si la esfera
 * toca p1 o p0 (|cb - p| <= ra + rb, sin NaN: cror lt|eq), push = -(cb - p); si no, el punto del segmento más cercano (solo
 * con 0 < t < 1, sin NaN; segmento nulo, 0) da push = punto - cb y vale si |push| <= suma (fcmpo + ble: también NaN). Al
 * chocar, push+0xC = el solape y devuelve 1 */
f32 PSVECSquareMag(const void* v);
s32 fn_80069D00(void* a, void* b, void* push) {
    typedef struct DISC_STRUCT { f32 v[3]; } CsV3;
    typedef struct DISC_STRUCT { f32 v[4]; } CsV4;
    u32 pa = GADDR(a);
    u32 pb = GADDR(b);
    u32 po = GADDR(push);
    CsV4 t;
    CsV3 p0, p1, cb, df;
    f32 sum, d, dot, sq, k, c0, c1, c2;
    u32 f;

    if (!(NDU32(pa, 0x0) & 0x10000)) {
        sum = NDF32(pa, 0x2C);
    } else {
        t.v[0] = NDF32(pa, 0x2C);
        t.v[1] = lbl_80278F58.v;
        t.v[2] = lbl_80278F58.v;
        t.v[3] = lbl_80278F58.v;
        fn_80087EEC((f32*)&t, DP(f32, NDU32(pa, 0x4)), (f32*)&t);
        sum = PSVECMag((void*)&t);
    }
    if (!(NDU32(pb, 0x0) & 0x10000)) {
        sum = sum + NDF32(pb, 0x2C);
    } else {
        t.v[0] = NDF32(pb, 0x2C);
        t.v[1] = lbl_80278F58.v;
        t.v[2] = lbl_80278F58.v;
        t.v[3] = lbl_80278F58.v;
        fn_80087EEC((f32*)&t, DP(f32, NDU32(pb, 0x4)), (f32*)&t);
        sum = sum + PSVECMag((void*)&t);
    }
    p0.v[0] = NDF32(pa, 0x20);
    p0.v[1] = NDF32(pa, 0x24);
    p0.v[2] = NDF32(pa, 0x28);
    p1.v[0] = NDF32(pa, 0x30);
    p1.v[1] = NDF32(pa, 0x34);
    p1.v[2] = NDF32(pa, 0x38);
    PSMTXMultVec(DP(f32, NDU32(pa, 0x4)), (void*)&p0, (void*)&p0);
    f = NDU32(pa, 0x0);
    if ((f & 0x10000000) && (f & 0x20000000)) {
        /* p1 se queda sin transformar */
    } else if (f & 0x10000000) {
        NDF32(pa, 0x30) = p0.v[0];
        NDF32(pa, 0x34) = p0.v[1];
        NDF32(pa, 0x38) = p0.v[2];
    } else {
        u32 m2 = NDU32(pa, 0xC);

        if (m2 != 0 && !(f & 0x20000000)) {
            PSMTXMultVec(DP(f32, m2), (void*)&p1, (void*)&p1);
        } else {
            PSMTXMultVec(DP(f32, NDU32(pa, 0x4)), (void*)&p1, (void*)&p1);
        }
    }
    if (NDU32(pb, 0x0) & 0x800) {
        u32 m = NDU32(pb, 0x4);

        cb.v[0] = NDF32(m, 0xC);
        cb.v[1] = NDF32(m, 0x1C);
        cb.v[2] = NDF32(m, 0x2C);
    } else {
        cb.v[0] = NDF32(pb, 0x20);
        cb.v[1] = NDF32(pb, 0x24);
        cb.v[2] = NDF32(pb, 0x28);
        PSMTXMultVec(DP(f32, NDU32(pb, 0x4)), (void*)&cb, (void*)&cb);
    }
    df.v[0] = cb.v[0] - p1.v[0];
    df.v[1] = cb.v[1] - p1.v[1];
    df.v[2] = cb.v[2] - p1.v[2];
    d = PSVECMag((void*)&df);
    if (d <= sum) goto hit_end;
    /* extremo p0: p1 pasa a ser el segmento p1 - p0 */
    df.v[0] = cb.v[0] - p0.v[0];
    p1.v[0] = p1.v[0] - p0.v[0];
    p1.v[1] = p1.v[1] - p0.v[1];
    df.v[1] = cb.v[1] - p0.v[1];
    p1.v[2] = p1.v[2] - p0.v[2];
    df.v[2] = cb.v[2] - p0.v[2];
    d = PSVECMag((void*)&df);
    if (d <= sum) goto hit_end;
    if (p1.v[0] == lbl_80278F58.v && p1.v[1] == lbl_80278F58.v && p1.v[2] == lbl_80278F58.v) return 0;
    dot = df.v[1] * p1.v[1];
    dot = PPC_FMADDS(df.v[0], p1.v[0], dot);
    dot = PPC_FMADDS(df.v[2], p1.v[2], dot);
    sq = PSVECSquareMag((void*)&p1);
    /* fcmpo + bge y fcmpo + blt: sigue solo si 0 < dot < sq (con NaN, 0) */
    if (!(lbl_80278F58.v < dot)) return 0;
    if (!(dot < sq)) return 0;
    k = dot / sq;
    c0 = p1.v[0] * k + p0.v[0];
    c1 = p1.v[1] * k + p0.v[1];
    c2 = p1.v[2] * k + p0.v[2];
    NDF32(po, 0x0) = c0 - cb.v[0];
    NDF32(po, 0x4) = c1 - cb.v[1];
    NDF32(po, 0x8) = c2 - cb.v[2];
    d = PSVECMag(DP(void, po));
    if (d > sum) return 0;
    NDF32(po, 0xC) = sum - d;
    return 1;
hit_end:
    NDF32(po, 0x0) = df.v[0] * lbl_80278F5C.v;
    NDF32(po, 0x4) = df.v[1] * lbl_80278F5C.v;
    NDF32(po, 0x8) = df.v[2] * lbl_80278F5C.v;
    NDF32(po, 0xC) = sum - d;
    return 1;
}

/* RKO (04/10/26 09:41) — T5.53: C del port de fn_8006A104, desde el asm. Choque esfera (a, como en fn_8006AC80) - caja (b):
 * el centro pasa al espacio de la caja (menos la traslación de su matriz +0x4 y por la inversa, solo giro y escala; sin
 * matriz, tal cual). Cada cara activa en b+0x0 (0x100000 = suelo y +0x24, 0x200000 = techo y +0x34, 0x10000/0x40000 = z
 * +0x28/+0x38, 0x20000/0x80000 = x +0x20/+0x30) da su distancia; gana la menor (fcmpo + bge: un NaN no gana). Si es
 * >= el radio (sin NaN: cror gt|eq), 0. Si no, b+0x0 cambia sus bits 0x0FC00000 por los de esa cara, push = la normal
 * de la cara (sin cara, el centro tal cual) por la matriz de b (solo giro y escala), push+0xC = radio - distancia y 1 */
u32 PSMTXInverse(const f32* src, f32* inv);
void PSMTXMultVecSR(const f32* m, const void* src, void* dst);
extern const gf32 lbl_80278F60;  /* 1.0f */
extern const gf32 lbl_80278F64;  /* FLT_MAX */
s32 fn_8006A104(void* a, void* b, void* push) {
    typedef struct DISC_STRUCT { f32 v[4]; } BxV4;
    typedef struct DISC_STRUCT { f32 v[3]; } BxV3;
    typedef struct DISC_STRUCT { f32 m[12]; } BxM;
    u32 pa = GADDR(a);
    u32 pb = GADDR(b);
    u32 po = GADDR(push);
    BxV4 t;
    BxV3 c;
    BxM inv;
    f32 ra, best, v;
    u32 bf, side, mb;

    if (!(NDU32(pa, 0x0) & 0x10000)) {
        ra = NDF32(pa, 0x2C);
    } else {
        t.v[0] = NDF32(pa, 0x2C);
        t.v[1] = lbl_80278F58.v;
        t.v[2] = lbl_80278F58.v;
        t.v[3] = lbl_80278F58.v;
        fn_80087EEC((f32*)&t, DP(f32, NDU32(pa, 0x4)), (f32*)&t);
        ra = PSVECMag((void*)&t);
    }
    bf = NDU32(pb, 0x0);
    if (NDU32(pa, 0x0) & 0x800) {
        u32 m = NDU32(pa, 0x4);

        c.v[0] = NDF32(m, 0xC);
        c.v[1] = NDF32(m, 0x1C);
        c.v[2] = NDF32(m, 0x2C);
    } else {
        c.v[0] = NDF32(pa, 0x20);
        c.v[1] = NDF32(pa, 0x24);
        c.v[2] = NDF32(pa, 0x28);
        PSMTXMultVec(DP(f32, NDU32(pa, 0x4)), (void*)&c, (void*)&c);
    }
    mb = NDU32(pb, 0x4);
    if (mb != 0) {
        int i;

        /* con una matriz singular, PSMTXInverse no escribe y el asm usaría lo que haya en su pila: aquí, ceros */
        for (i = 0; i < 12; i++) inv.m[i] = lbl_80278F58.v;
        c.v[0] = c.v[0] - NDF32(mb, 0xC);
        c.v[1] = c.v[1] - NDF32(mb, 0x1C);
        c.v[2] = c.v[2] - NDF32(mb, 0x2C);
        PSMTXInverse(DP(f32, mb), (f32*)&inv);
        PSMTXMultVecSR((f32*)&inv, (void*)&c, (void*)&c);
    }
    best = lbl_80278F64.v;
    side = 0;
    if (bf & 0x100000) {
        best = c.v[1] - NDF32(pb, 0x24);
        side = 0x4000000;
    }
    if (bf & 0x200000) {
        v = NDF32(pb, 0x34) - c.v[1];
        if (v < best) { best = v; side = 0x8000000; }
    }
    if (bf & 0x10000) {
        v = c.v[2] - NDF32(pb, 0x28);
        if (v < best) { best = v; side = 0x400000; }
    }
    if (bf & 0x40000) {
        v = NDF32(pb, 0x38) - c.v[2];
        if (v < best) { best = v; side = 0x1000000; }
    }
    if (bf & 0x20000) {
        v = c.v[0] - NDF32(pb, 0x20);
        if (v < best) { best = v; side = 0x800000; }
    }
    if (bf & 0x80000) {
        v = NDF32(pb, 0x30) - c.v[0];
        if (v < best) { best = v; side = 0x2000000; }
    }
    if (best >= ra) return 0;
    NDU32(pb, 0x0) = NDU32(pb, 0x0) & ~0x0FC00000u;
    NDU32(pb, 0x0) = NDU32(pb, 0x0) | side;
    switch (side) {
    case 0x4000000: c.v[0] = lbl_80278F58.v; c.v[1] = lbl_80278F60.v; c.v[2] = lbl_80278F58.v; break;
    case 0x8000000: c.v[0] = lbl_80278F58.v; c.v[1] = lbl_80278F5C.v; c.v[2] = lbl_80278F58.v; break;
    case 0x400000:  c.v[0] = lbl_80278F58.v; c.v[1] = lbl_80278F58.v; c.v[2] = lbl_80278F60.v; break;
    case 0x1000000: c.v[0] = lbl_80278F58.v; c.v[1] = lbl_80278F58.v; c.v[2] = lbl_80278F5C.v; break;
    case 0x800000:  c.v[0] = lbl_80278F60.v; c.v[1] = lbl_80278F58.v; c.v[2] = lbl_80278F58.v; break;
    case 0x2000000: c.v[0] = lbl_80278F5C.v; c.v[1] = lbl_80278F58.v; c.v[2] = lbl_80278F58.v; break;
    default: break;
    }
    mb = NDU32(pb, 0x4);
    if (mb != 0) {
        PSMTXMultVecSR(DP(f32, mb), (void*)&c, DP(void, po));
    } else {
        NDF32(po, 0x0) = c.v[0];
        NDF32(po, 0x4) = c.v[1];
        NDF32(po, 0x8) = c.v[2];
    }
    NDF32(po, 0xC) = ra - best;
    return 1;
}

/* RKO (08/10/26 13:32) — T5.54: C del port de fn_8006A48C, desde el asm. Choque esfera (a, como en fn_8006AC80) - caja
 * (b, caras como en fn_8006A104: 0x20000/0x80000 = x +0x20/+0x30, 0x100000/0x200000 = y +0x24/+0x34, 0x10000/0x40000 =
 * z +0x28/+0x38; matriz +0x4, inversa solo giro y escala). Con el bit 0x400 de a+0x0 (punto), 0 si el centro queda fuera
 * de alguna cara activa (fcmpo: con NaN, no) y si no, «dentro». Sin él, por eje (x, y, z): si el centro pasa de la cara
 * más que el radio, 0 (cror: sin NaN; la z mínima no lo mira, como el asm); si solo la pasa, el punto más cercano es esa
 * cara, con su bit de lado si la caja no es plana (fcmpu) en los otros dos ejes; si no la pasa, el eje no cuenta (0 en el
 * centro y en el punto). Fuera en algún eje: |centro - punto| >= radio (sin NaN) da 0; si no, push = (centro - punto)
 * normalizado (módulo 0: x + 1e-5), los bits de lado se cambian por xor con las caras activas << 6 y el solape es radio
 * - distancia. Dentro en los tres ejes: gana la cara más profunda (la y mínima sin comparar; fcmpo + bge: un NaN no
 * gana), push = su normal (sin cara, el centro) y el solape radio - profundidad. Al final b+0x0 cambia sus bits
 * 0x0FC00000 por los de lado, push pasa por la matriz de b (releída; solo giro y escala) y devuelve 1 */
extern const gf32 lbl_80278F68;  /* 1e-5f */
s32 fn_8006A48C(void* a, void* b, void* push) {
    typedef struct DISC_STRUCT { f32 v[4]; } SbV4;
    typedef struct DISC_STRUCT { f32 v[3]; } SbV3;
    typedef struct DISC_STRUCT { f32 m[12]; } SbM;
    u32 pa = GADDR(a);
    u32 pb = GADDR(b);
    u32 po = GADDR(push);
    SbV4 t;
    SbV3 c, p, q;
    SbM inv;
    f32 ra, best, len, k;
    f32 d = 0.0f;
    u32 bf, mb;
    u32 side = 0;
    u32 in = 0;   /* ejes con el centro dentro (r27; 3 = dentro de la caja) */

    if (!(NDU32(pa, 0x0) & 0x10000)) {
        ra = NDF32(pa, 0x2C);
    } else {
        t.v[0] = NDF32(pa, 0x2C);
        t.v[1] = lbl_80278F58.v;
        t.v[2] = lbl_80278F58.v;
        t.v[3] = lbl_80278F58.v;
        fn_80087EEC((f32*)&t, DP(f32, NDU32(pa, 0x4)), (f32*)&t);
        ra = PSVECMag((void*)&t);
    }
    bf = NDU32(pb, 0x0);
    if (NDU32(pa, 0x0) & 0x800) {
        u32 m = NDU32(pa, 0x4);

        c.v[0] = NDF32(m, 0xC);
        c.v[1] = NDF32(m, 0x1C);
        c.v[2] = NDF32(m, 0x2C);
    } else {
        c.v[0] = NDF32(pa, 0x20);
        c.v[1] = NDF32(pa, 0x24);
        c.v[2] = NDF32(pa, 0x28);
        PSMTXMultVec(DP(f32, NDU32(pa, 0x4)), (void*)&c, (void*)&c);
    }
    mb = NDU32(pb, 0x4);
    if (mb != 0) {
        int i;

        /* con una matriz singular, PSMTXInverse no escribe y el asm usaría lo que haya en su pila: aquí, ceros */
        for (i = 0; i < 12; i++) inv.m[i] = lbl_80278F58.v;
        c.v[0] = c.v[0] - NDF32(mb, 0xC);
        c.v[1] = c.v[1] - NDF32(mb, 0x1C);
        c.v[2] = c.v[2] - NDF32(mb, 0x2C);
        PSMTXInverse(DP(f32, mb), (f32*)&inv);
        PSMTXMultVecSR((f32*)&inv, (void*)&c, (void*)&c);
    }
    if (NDU32(pa, 0x0) & 0x400) {
        /* punto: fuera de una cara activa (fcmpo + bge/ble: con NaN sigue), 0 */
        if ((bf & 0x100000) && c.v[1] < NDF32(pb, 0x24)) return 0;
        if ((bf & 0x200000) && c.v[1] > NDF32(pb, 0x34)) return 0;
        if ((bf & 0x10000) && c.v[2] < NDF32(pb, 0x28)) return 0;
        if ((bf & 0x40000) && c.v[2] > NDF32(pb, 0x38)) return 0;
        if ((bf & 0x20000) && c.v[0] < NDF32(pb, 0x20)) return 0;
        if ((bf & 0x80000) && c.v[0] > NDF32(pb, 0x30)) return 0;
        in = 3;
    } else {
        p = c;
        /* x: cara mínima (0x20000) y máxima (0x80000) */
        if (bf & 0x20000) {
            f32 f = NDF32(pb, 0x20);

            if (c.v[0] <= f - ra) return 0;
            if (c.v[0] < f) {
                q.v[0] = f;
                if (NDF32(pb, 0x24) != NDF32(pb, 0x34) && NDF32(pb, 0x28) != NDF32(pb, 0x38)) side |= 0x800000;
                goto axis_y;
            }
        }
        if (bf & 0x80000) {
            f32 f = NDF32(pb, 0x30);

            if (c.v[0] >= f + ra) return 0;
            if (c.v[0] > f) {
                q.v[0] = f;
                if (NDF32(pb, 0x24) != NDF32(pb, 0x34) && NDF32(pb, 0x28) != NDF32(pb, 0x38)) side |= 0x2000000;
                goto axis_y;
            }
        }
        q.v[0] = lbl_80278F58.v;
        in = 1;
        p.v[0] = lbl_80278F58.v;
    axis_y:
        /* y: 0x100000 y 0x200000 */
        if (bf & 0x100000) {
            f32 f = NDF32(pb, 0x24);

            if (c.v[1] <= f - ra) return 0;
            if (c.v[1] < f) {
                q.v[1] = f;
                if (NDF32(pb, 0x20) != NDF32(pb, 0x30) && NDF32(pb, 0x28) != NDF32(pb, 0x38)) side |= 0x4000000;
                goto axis_z;
            }
        }
        if (bf & 0x200000) {
            f32 f = NDF32(pb, 0x34);

            if (c.v[1] >= f + ra) return 0;
            if (c.v[1] > f) {
                q.v[1] = f;
                if (NDF32(pb, 0x20) != NDF32(pb, 0x30) && NDF32(pb, 0x28) != NDF32(pb, 0x38)) side |= 0x8000000;
                goto axis_z;
            }
        }
        q.v[1] = lbl_80278F58.v;
        in++;
        p.v[1] = lbl_80278F58.v;
    axis_z:
        /* z: 0x10000 (sin la prueba del radio) y 0x40000 */
        if (bf & 0x10000) {
            f32 f = NDF32(pb, 0x28);

            if (c.v[2] < f) {
                q.v[2] = f;
                if (NDF32(pb, 0x20) != NDF32(pb, 0x30) && NDF32(pb, 0x24) != NDF32(pb, 0x34)) side |= 0x400000;
                goto axes_done;
            }
        }
        if (bf & 0x40000) {
            f32 f = NDF32(pb, 0x38);

            if (c.v[2] >= f + ra) return 0;
            if (c.v[2] > f) {
                q.v[2] = f;
                if (NDF32(pb, 0x20) != NDF32(pb, 0x30) && NDF32(pb, 0x24) != NDF32(pb, 0x34)) side |= 0x1000000;
                goto axes_done;
            }
        }
        q.v[2] = lbl_80278F58.v;
        in++;
        p.v[2] = lbl_80278F58.v;
    axes_done:
        q.v[0] = p.v[0] - q.v[0];
        q.v[1] = p.v[1] - q.v[1];
        q.v[2] = p.v[2] - q.v[2];
        d = PSVECMag((void*)&q);
        if (d >= ra) return 0;
    }
    best = lbl_80278F64.v;
    if (in < 3) {
        side ^= (bf << 6) & 0x0FC00000u;
        len = PSVECMag((void*)&q);
        if (lbl_80278F58.v == len) {   /* fcmpu + beq: un NaN divide */
            q.v[0] = q.v[0] + lbl_80278F68.v;
            len = PSVECMag((void*)&q);
        }
        k = lbl_80278F60.v / len;
        c.v[0] = q.v[0] * k;
        c.v[1] = q.v[1] * k;
        c.v[2] = q.v[2] * k;
        best = d;
    } else {
        f32 x0 = NDF32(pb, 0x20), x1 = NDF32(pb, 0x30);
        f32 y0 = NDF32(pb, 0x24), y1 = NDF32(pb, 0x34);
        f32 z0 = NDF32(pb, 0x28), z1 = NDF32(pb, 0x38);
        f32 nx = x0 - c.v[0], px = c.v[0] - x1;
        f32 ny = y0 - c.v[1], py = c.v[1] - y1;
        f32 nz = z0 - c.v[2], pz = c.v[2] - z1;

        /* profundidad por cara (cara - centro o centro - cara); cada eje solo si la caja no es plana en los otros dos */
        if (x0 != x1 && z0 != z1) {
            if (bf & 0x100000) { best = ny; side = 0x4000000; }
            if ((bf & 0x200000) && py < best) { best = py; side = 0x8000000; }
        }
        if (x0 != x1 && y0 != y1) {
            if ((bf & 0x10000) && nz < best) { best = nz; side = 0x400000; }
            if ((bf & 0x40000) && pz < best) { best = pz; side = 0x1000000; }
        }
        if (y0 != y1 && z0 != z1) {
            if ((bf & 0x20000) && nx < best) { best = nx; side = 0x800000; }
            if ((bf & 0x80000) && px < best) { best = px; side = 0x2000000; }
        }
        switch (side) {
        case 0x800000:  c.v[0] = lbl_80278F5C.v; c.v[1] = lbl_80278F58.v; c.v[2] = lbl_80278F58.v; break;
        case 0x2000000: c.v[0] = lbl_80278F60.v; c.v[1] = lbl_80278F58.v; c.v[2] = lbl_80278F58.v; break;
        case 0x4000000: c.v[0] = lbl_80278F58.v; c.v[1] = lbl_80278F5C.v; c.v[2] = lbl_80278F58.v; break;
        case 0x8000000: c.v[0] = lbl_80278F58.v; c.v[1] = lbl_80278F60.v; c.v[2] = lbl_80278F58.v; break;
        case 0x400000:  c.v[0] = lbl_80278F58.v; c.v[1] = lbl_80278F58.v; c.v[2] = lbl_80278F5C.v; break;
        case 0x1000000: c.v[0] = lbl_80278F58.v; c.v[1] = lbl_80278F58.v; c.v[2] = lbl_80278F60.v; break;
        default: break;
        }
    }
    NDU32(pb, 0x0) = NDU32(pb, 0x0) & ~0x0FC00000u;
    NDU32(pb, 0x0) = NDU32(pb, 0x0) | side;
    mb = NDU32(pb, 0x4);
    if (mb != 0) {
        PSMTXMultVecSR(DP(f32, mb), (void*)&c, DP(void, po));
    } else {
        NDF32(po, 0x0) = c.v[0];
        NDF32(po, 0x4) = c.v[1];
        NDF32(po, 0x8) = c.v[2];
    }
    NDF32(po, 0xC) = ra - best;
    return 1;
}

/* RKO (08/10/26 14:03) — T5.54: C del port de fn_80068D00 y fn_80069490, desde el asm. Choques cápsula (a) - caja (b;
 * 0x20 y 0x10) por cortes del segmento p0-p1 con los planos de las caras activas de b+0x0, en el orden del asm: y
 * (0x100000 = +0x24, 0x200000 = +0x34), z (0x10000 = +0x28, 0x40000 = +0x38) y x (0x20000 = +0x20, 0x80000 = +0x30).
 * Los extremos (+0x20 y +0x30) se transforman como en fn_80069D00 y pasan al espacio de b. Un corte (t con fdivs y
 * fmadds) que cae en el rectángulo de la cara (fcmpo + cror: sin NaN) deja en push el punto (la coordenada de la cara
 * releída de b) y suma su bit de lado (bit de la cara << 6); gana el último. Si chocan, push pasa por la matriz de b
 * (giro y escala, más su traslación releyendo +0x4), b+0x0 cambia sus bits 0x0FC00000 por los de lado, push+0xC = 1.0
 * y devuelven 1. Lo que cambia entre las dos está en cada una */
typedef struct DISC_STRUCT { f32 v[3]; } CbV3;
typedef struct DISC_STRUCT { f32 m[12]; } CbM;
/* caras en el orden del asm: eje, ejes del rectángulo (u < v), máxima, bit en b+0x0 */
static const struct { u8 a, u, v, max; u32 en; } m1_cb_face[6] = {
    {1, 0, 2, 0, 0x100000}, {1, 0, 2, 1, 0x200000}, {2, 0, 1, 0, 0x10000},
    {2, 0, 1, 1, 0x40000},  {0, 1, 2, 0, 0x20000},  {0, 1, 2, 1, 0x80000},
};
#define CB_PLANE(i) ((m1_cb_face[i].max ? 0x30u : 0x20u) + 4u * m1_cb_face[i].a)

/* extremos de la cápsula a en el espacio de la caja b. p1: con el bit 0x10000000 no se transforma, y si además falta el
 * 0x20000000, a+0x30 recibe p0 ya transformado; sin él, por la matriz +0xC (si la hay y falta el 0x20000000) o la +0x4.
 * Con una matriz de b singular, PSMTXInverse no escribe y el asm usaría lo que haya en su pila: aquí, ceros */
static void m1_cb_points(u32 pa, u32 pb, CbV3* p0, CbV3* p1) {
    CbM inv;
    u32 f, mb;

    p0->v[0] = NDF32(pa, 0x20);
    p0->v[1] = NDF32(pa, 0x24);
    p0->v[2] = NDF32(pa, 0x28);
    p1->v[0] = NDF32(pa, 0x30);
    p1->v[1] = NDF32(pa, 0x34);
    p1->v[2] = NDF32(pa, 0x38);
    PSMTXMultVec(DP(f32, NDU32(pa, 0x4)), (void*)p0, (void*)p0);
    f = NDU32(pa, 0x0);
    if ((f & 0x10000000) && (f & 0x20000000)) {
        /* p1 se queda sin transformar */
    } else if (f & 0x10000000) {
        NDF32(pa, 0x30) = p0->v[0];
        NDF32(pa, 0x34) = p0->v[1];
        NDF32(pa, 0x38) = p0->v[2];
    } else {
        u32 m2 = NDU32(pa, 0xC);

        if (m2 != 0 && !(f & 0x20000000)) {
            PSMTXMultVec(DP(f32, m2), (void*)p1, (void*)p1);
        } else {
            PSMTXMultVec(DP(f32, NDU32(pa, 0x4)), (void*)p1, (void*)p1);
        }
    }
    mb = NDU32(pb, 0x4);
    if (mb != 0) {
        int i;

        for (i = 0; i < 12; i++) inv.m[i] = lbl_80278F58.v;
        p0->v[0] = p0->v[0] - NDF32(mb, 0xC);
        p1->v[0] = p1->v[0] - NDF32(mb, 0xC);
        p0->v[1] = p0->v[1] - NDF32(mb, 0x1C);
        p1->v[1] = p1->v[1] - NDF32(mb, 0x1C);
        p0->v[2] = p0->v[2] - NDF32(mb, 0x2C);
        p1->v[2] = p1->v[2] - NDF32(mb, 0x2C);
        PSMTXInverse(DP(f32, mb), (f32*)&inv);
        PSMTXMultVecSR((f32*)&inv, (void*)p0, (void*)p0);
        PSMTXMultVecSR((f32*)&inv, (void*)p1, (void*)p1);
    }
}

/* corte del segmento con el plano de la cara i: 1 si cae dentro de su rectángulo (límites incluidos, sin NaN) */
static int m1_cb_cut(u32 pb, const CbV3* p0, const CbV3* p1, int i, f32* cu, f32* cv) {
    int a = m1_cb_face[i].a;
    int u = m1_cb_face[i].u;
    int v = m1_cb_face[i].v;
    f32 t = (NDF32(pb, CB_PLANE(i)) - p0->v[a]) / (p1->v[a] - p0->v[a]);
    f32 x = PPC_FMADDS(p1->v[u] - p0->v[u], t, p0->v[u]);
    f32 y = PPC_FMADDS(p1->v[v] - p0->v[v], t, p0->v[v]);

    *cu = x;
    *cv = y;
    return x >= NDF32(pb, 0x20u + 4u * u) && x <= NDF32(pb, 0x30u + 4u * u) &&
           y >= NDF32(pb, 0x20u + 4u * v) && y <= NDF32(pb, 0x30u + 4u * v);
}

/* el punto de corte a push, en orden x, y, z; la coordenada de la cara se relee de b al escribirla, como el asm */
static void m1_cb_store(u32 pb, u32 po, int i, f32 cu, f32 cv) {
    int k;

    for (k = 0; k < 3; k++) {
        if (k == m1_cb_face[i].a) NDF32(po, 4u * k) = NDF32(pb, CB_PLANE(i));
        else NDF32(po, 4u * k) = k == m1_cb_face[i].u ? cu : cv;
    }
}

static void m1_cb_out(u32 pb, u32 po, u32 side) {
    if (NDU32(pb, 0x4) != 0) {
        PSMTXMultVecSR(DP(f32, NDU32(pb, 0x4)), DP(void, po), DP(void, po));
        NDF32(po, 0x0) = NDF32(po, 0x0) + NDF32(NDU32(pb, 0x4), 0xC);
        NDF32(po, 0x4) = NDF32(po, 0x4) + NDF32(NDU32(pb, 0x4), 0x1C);
        NDF32(po, 0x8) = NDF32(po, 0x8) + NDF32(NDU32(pb, 0x4), 0x2C);
    }
    NDU32(pb, 0x0) = NDU32(pb, 0x0) & ~0x0FC00000u;
    NDU32(pb, 0x0) = NDU32(pb, 0x0) | side;
    NDF32(po, 0xC) = lbl_80278F60.v;
}

/* cápsula - caja 0x20. Con radio (a+0x2C != 0; fcmpu: un NaN cuenta), cada cara mira antes sus dos extremos (dentro =
 * >= la mínima o <= la máxima; sin NaN): ninguno dentro marca «fuera» y salta la cara, los dos dentro la salta; con
 * uno, se corta. Sin radio, se corta siempre. Devuelve 0 solo si hay radio y no hubo ni corte ni «fuera» (sin radio y
 * sin corte devuelve 1, como el asm). El radio se relee en cada cara */
s32 fn_80068D00(void* a, void* b, void* push) {
    u32 pa = GADDR(a);
    u32 pb = GADDR(b);
    u32 po = GADDR(push);
    CbV3 p0, p1;
    u32 bf;
    u32 side = 0;
    u32 out = 0;
    int i;

    m1_cb_points(pa, pb, &p0, &p1);
    bf = NDU32(pb, 0x0);
    for (i = 0; i < 6; i++) {
        int ax = m1_cb_face[i].a;
        f32 cu, cv;

        if (!(bf & m1_cb_face[i].en)) continue;
        if (NDF32(pa, 0x2C) != lbl_80278F58.v) {
            f32 w = NDF32(pb, CB_PLANE(i));
            int n = 0;

            if (m1_cb_face[i].max) {
                if (p0.v[ax] <= w) n = 1;
                if (p1.v[ax] <= w) n++;
            } else {
                if (p0.v[ax] >= w) n = 1;
                if (p1.v[ax] >= w) n++;
            }
            if (n == 0) {
                out = 1;
                continue;
            }
            if (n == 2) continue;
        }
        if (m1_cb_cut(pb, &p0, &p1, i, &cu, &cv)) {
            m1_cb_store(pb, po, i, cu, cv);
            side |= m1_cb_face[i].en << 6;
        }
    }
    if (NDF32(pa, 0x2C) != lbl_80278F58.v && side == 0 && out == 0) return 0;
    m1_cb_out(pb, po, side);
    return 1;
}

/* cápsula - caja 0x10. Con radio (fcmpu: un NaN cuenta), antes de las caras cuenta por cara los extremos fuera (<= la
 * mínima, >= la máxima; sin NaN; contadores iniciales de lbl_802013A0, ceros) y con los dos fuera de una cara devuelve
 * 0; en z el asm compara p0.x (no p0.z) con las caras, y se reproduce. Después corta todas las caras activas; un corte
 * en el rectángulo de una cara sin extremos fuera, con radio, solo marca «tocado» (la primera cara usa el radio leído
 * al principio; las demás lo releen). Devuelve 0 sin corte (y, con radio, sin «tocado») */
extern u8 lbl_802013A0[];
s32 fn_80069490(void* a, void* b, void* push) {
    u32 pa = GADDR(a);
    u32 pb = GADDR(b);
    u32 po = GADDR(push);
    CbV3 p0, p1;
    s32 cnt[6];
    f32 ra;
    u32 bf;
    u32 side = 0;
    u32 touch = 0;
    int i;

    for (i = 0; i < 6; i++) cnt[i] = ((gs32*)lbl_802013A0)[i].v;
    m1_cb_points(pa, pb, &p0, &p1);
    ra = NDF32(pa, 0x2C);
    if (ra != lbl_80278F58.v) {
        if (p0.v[0] <= NDF32(pb, 0x20)) cnt[0]++;
        if (p1.v[0] <= NDF32(pb, 0x20)) cnt[0]++;
        if (cnt[0] == 2) return 0;
        if (p0.v[0] >= NDF32(pb, 0x30)) cnt[1]++;
        if (p1.v[0] >= NDF32(pb, 0x30)) cnt[1]++;
        if (cnt[1] == 2) return 0;
        if (p0.v[1] <= NDF32(pb, 0x24)) cnt[2]++;
        if (p1.v[1] <= NDF32(pb, 0x24)) cnt[2]++;
        if (cnt[2] == 2) return 0;
        if (p0.v[1] >= NDF32(pb, 0x34)) cnt[3]++;
        if (p1.v[1] >= NDF32(pb, 0x34)) cnt[3]++;
        if (cnt[3] == 2) return 0;
        if (p0.v[0] <= NDF32(pb, 0x28)) cnt[4]++;   /* p0.x: así en el asm */
        if (p1.v[2] <= NDF32(pb, 0x28)) cnt[4]++;
        if (cnt[4] == 2) return 0;
        if (p0.v[0] >= NDF32(pb, 0x38)) cnt[5]++;   /* p0.x: así en el asm */
        if (p1.v[2] >= NDF32(pb, 0x38)) cnt[5]++;
        if (cnt[5] == 2) return 0;
    }
    bf = NDU32(pb, 0x0);
    for (i = 0; i < 6; i++) {
        f32 cu, cv, r;

        if (!(bf & m1_cb_face[i].en)) continue;
        if (!m1_cb_cut(pb, &p0, &p1, i, &cu, &cv)) continue;
        r = i == 0 ? ra : NDF32(pa, 0x2C);
        if (r != lbl_80278F58.v && cnt[2 * m1_cb_face[i].a + m1_cb_face[i].max] == 0) {
            touch = 1;
            continue;
        }
        m1_cb_store(pb, po, i, cu, cv);
        side |= m1_cb_face[i].en << 6;
    }
    if (NDF32(pa, 0x2C) == lbl_80278F58.v) {
        if (side == 0) return 0;
    } else if (side == 0 && touch == 0) {
        return 0;
    }
    m1_cb_out(pb, po, side);
    return 1;
}

/* choques de la restricción e (de otro nodo) con cada restricción activa de node: el tipo de e (+0x0: 4, si no 8, si no
 * 0x10) y el de la del nodo eligen la prueba; antes de cada prueba se pone a 0 el módulo (+0x1C) de la del nodo.
 * Devuelve cuántas chocan. other (r4) no se lee. La palabra +0x0 de cada restricción se lee antes de compararla con e. */
u32 fn_8006B114(void* node, void* other, void* e) {
    u32 nd = GADDR(node);
    u32 ce = GADDR(e);
    s32 n = NDS32(nd, 0x34);
    u32 q = NDU32(nd, 0x3C);
    s32 cnt = 0;
    s32 i;
    u32 ef;

    (void)other;
    if (n == 0 || n < 0) return 0;
    ef = NDU32(ce, 0x0);
    if (ef & 4) {
        for (i = 0; i < NDS32(nd, 0x34); i++, q += 0x40u) {
            u32 w = NDU32(q, 0x0);

            if (ce == q) continue;
            if (w & 3) continue;
            if (w & 4) {
                NDF32(q, 0x1C) = lbl_80278F58.v;
                if (fn_8006AC80(DP(void, ce), DP(void, q), DP(void, q + 0x10u)) != 0) cnt++;
            } else if (w & 8) {
                NDF32(q, 0x1C) = lbl_80278F58.v;
                if (fn_80069D00(DP(void, q), DP(void, ce), DP(void, q + 0x10u)) != 0) cnt++;
                /* el empuje se invierte aunque no choque (como el asm) */
                NDF32(q, 0x10) = NDF32(q, 0x10) * lbl_80278F5C.v;
                NDF32(q, 0x14) = NDF32(q, 0x14) * lbl_80278F5C.v;
                NDF32(q, 0x18) = NDF32(q, 0x18) * lbl_80278F5C.v;
            } else if (w & 0x10) {
                NDF32(q, 0x1C) = lbl_80278F58.v;
                if (fn_8006A48C(DP(void, ce), DP(void, q), DP(void, q + 0x10u)) != 0) cnt++;
            } else if (w & 0x20) {
                NDF32(q, 0x1C) = lbl_80278F58.v;
                if (fn_8006A104(DP(void, ce), DP(void, q), DP(void, q + 0x10u)) != 0) cnt++;
            }
        }
    } else if (ef & 8) {
        for (i = 0; i < NDS32(nd, 0x34); i++, q += 0x40u) {
            u32 w = NDU32(q, 0x0);

            if (ce == q) continue;
            if (w & 3) continue;
            if (w & 4) {
                NDF32(q, 0x1C) = lbl_80278F58.v;
                if (fn_80069D00(DP(void, ce), DP(void, q), DP(void, q + 0x10u)) != 0) cnt++;
            } else if (w & 8) {
                NDF32(q, 0x1C) = lbl_80278F58.v;
                if (fn_80069D00(DP(void, ce), DP(void, q), DP(void, q + 0x10u)) != 0) cnt++;
            } else if (w & 0x10) {
                NDF32(q, 0x1C) = lbl_80278F58.v;
                if (fn_80069490(DP(void, ce), DP(void, q), DP(void, q + 0x10u)) != 0) cnt++;
            } else if (w & 0x20) {
                NDF32(q, 0x1C) = lbl_80278F58.v;
                if (fn_80068D00(DP(void, ce), DP(void, q), DP(void, q + 0x10u)) != 0) cnt++;
            }
        }
    } else if (ef & 0x10) {
        for (i = 0; i < NDS32(nd, 0x34); i++, q += 0x40u) {
            u32 w = NDU32(q, 0x0);

            if (ce == q) continue;
            if (w & 3) continue;
            if (!(w & 4)) continue;
            NDF32(q, 0x1C) = lbl_80278F58.v;
            if (fn_8006A48C(DP(void, q), DP(void, ce), DP(void, q + 0x10u)) != 0) {
                cnt++;
                /* fneg: cambia solo el signo (también en NaN) */
                NDF32(q, 0x10) = -NDF32(q, 0x10);
                NDF32(q, 0x14) = -NDF32(q, 0x14);
                NDF32(q, 0x18) = -NDF32(q, 0x18);
            }
        }
    }
    return (u32)cnt;
}

/* RKO (08/10/26 13:50) — T5.54: C del port de fn_8006B40C, desde el asm. Como fn_8006B5AC, pero con una restricción
 * suelta q (la consulta de fn_80061E14, en su pila) en vez de la restricción idx de un nodo: los nodos de la lista list
 * (+0x8, centinela con marca 1; +0x0 de cada enlace = el nodo, +0x8 el siguiente) cuyo +0x30 tenga algún bit de type
 * y ninguno de x, y que chocan con q (fn_8006B114 con other = NULL), se encadenan por su +0xC desde list+0xC (el último
 * delante) y se cuentan en list+0x10; los dos a 0 al entrar (+0x10 antes). q inactiva (bits 1-2 de +0x0): 0. No hay
 * excepción para ningún nodo. Devuelve la cadena (list+0xC; el siguiente enlace se lee tras la prueba) */
s32 fn_8006B40C(void* q, s32 type, s32 x, void* list) {
    u32 c = GADDR(q);
    u32 lo = GADDR(list);
    u32 it;
    u32 o;

    NDU32(lo, 0x10) = 0;
    NDU32(lo, 0xC) = 0;
    if (NDU32(c, 0x0) & 3) return 0;
    for (it = NDU32(lo, 0x8); (o = NDU32(it, 0x0)) != 1; it = NDU32(it, 0x8)) {
        u32 f = NDU32(o, 0x30);

        if (f & (u32)x) continue;
        if (!(f & (u32)type)) continue;
        NDU32(o, 0xC) = 0;
        if (fn_8006B114(DP(void, o), NULL, DP(void, c)) == 0) continue;
        NDU32(o, 0xC) = NDU32(lo, 0xC);
        NDU32(lo, 0xC) = o;
        NDU32(lo, 0x10) = NDU32(lo, 0x10) + 1;
    }
    return (s32)NDU32(lo, 0xC);
}

/* nodos de la lista out (+0x8, centinela con marca 1; el +0x0 de cada enlace es el propio nodo) cuyo +0x30 tenga algún
 * bit de mask y ninguno de excl, y que chocan con la restricción idx de node (activa: sin los bits 1-2). El propio node
 * solo cuenta con el bit 0x40000000 de su +0x2C. Los que chocan se encadenan por su +0xC desde out+0xC (el último
 * delante) y se cuentan en out+0x10; los dos se ponen a 0 al entrar, antes de mirar node. Devuelve la cadena (out+0xC) */
u32 fn_8006B5AC(void* node, s32 idx, u32 mask, u32 excl, void* out) {
    u32 nd = GADDR(node);
    u32 lo = GADDR(out);
    u32 c;
    u32 it;
    u32 o;

    NDU32(lo, 0x10) = 0;
    NDU32(lo, 0xC) = 0;
    if (nd == 0) return 0;
    if (NDS32(nd, 0x34) == 0 || NDS32(nd, 0x34) < 0) return 0;
    c = NDU32(nd, 0x3C) + ((u32)idx << 6);
    if (NDU32(c, 0x0) & 3) return 0;
    for (it = NDU32(lo, 0x8); (o = NDU32(it, 0x0)) != 1; it = NDU32(it, 0x8)) {
        u32 f = NDU32(o, 0x30);

        if (f & excl) continue;
        if (!(f & mask)) continue;
        if (o == nd && !(NDU32(o, 0x2C) & 0x40000000)) continue;
        NDU32(o, 0xC) = 0;
        if (fn_8006B114(DP(void, o), DP(void, nd), DP(void, c)) == 0) continue;
        NDU32(o, 0xC) = NDU32(lo, 0xC);
        NDU32(lo, 0xC) = o;
        NDU32(lo, 0x10) = NDU32(lo, 0x10) + 1;
    }
    return NDU32(lo, 0xC);
}

/* avanzar la transición de niebla (lbl_80228ED0): por cada bit de +0x0, 2 = inicio (+0x1C, de +0x24 a +0x2C en +0x48
 * pasos, contador +0x44), 4 = fin (+0x20, de +0x28 a +0x30 en +0x50 pasos, contador +0x4C) y 8 = color (+0x10 RGB, de
 * +0x14 a +0x18 con t = +0x3C..+0x40 en +0x38 pasos, contador +0x34, en 1/256); al acabar se quita el bit (el de color
 * quita 0x3 y no 0x8, como el asm: clrrwi 2). Cada valor se copia a la HSD_Fog actual (lbl_802770D8: +0x10, +0x14,
 * +0x18). El bit 0x1 no hace nada */
static void m1_fog_fade(u8* st, u32 ocnt, u32 ofrom, u32 oto, u32 ocur, u32 ofog, u32 bit) {
    s32 n = ((gs32*)(st + ocnt))->v;
    s32 tot = ((gs32*)(st + ocnt + 4))->v;

    if (n < tot) {
        u32 fog;
        f32 a;
        f32 r;

        n++;
        fog = lbl_802770D8.v;
        a = ((gf32*)(st + ofrom))->v;
        r = (f32)n * (((gf32*)(st + oto))->v - a);
        ((gs32*)(st + ocnt))->v = n;
        r = a + r / (f32)tot;
        ((gf32*)(st + ocur))->v = r;
        if (fog != 0) NDF32(fog, ofog) = r;
    } else {
        ((gu32*)st)->v &= ~bit;
    }
}

void fn_80066C60(void) {
    u8* st = lbl_80228ED0;
    s32 k;

    for (k = 0; k < 4; k++) {
        if (!((((gs32*)st)->v >> k) & 1)) continue;
        if (k == 1) {
            m1_fog_fade(st, 0x44, 0x24, 0x2C, 0x1C, 0x10, 2);
        } else if (k == 2) {
            m1_fog_fade(st, 0x4C, 0x28, 0x30, 0x20, 0x14, 4);
        } else if (k == 3) {
            s32 n = ((gs32*)(st + 0x34))->v;
            s32 tot = ((gs32*)(st + 0x38))->v;

            if (n < tot) {
                s32 a, t;
                u32 fog, w;
                s32 c0, c1, c2, d0, d1, d2;

                n++;
                ((gs32*)(st + 0x34))->v = n;
                a = ((gs32*)(st + 0x3C))->v;
                fog = lbl_802770D8.v;
                c0 = st[0x14];
                d0 = st[0x18];
                c1 = st[0x15];
                d1 = st[0x19];
                c2 = st[0x16];
                d2 = st[0x1A];
                t = (s32)((u32)a + (u32)PPC_DIVW((s32)((u32)n * ((u32)((gs32*)(st + 0x40))->v - (u32)a)), tot));
                /* srawi 8 + addze: división entre 256 hacia cero */
                st[0x10] = (u8)(c0 + (s32)((u32)t * (u32)(d0 - c0)) / 256);
                st[0x11] = (u8)(c1 + (s32)((u32)t * (u32)(d1 - c1)) / 256);
                st[0x12] = (u8)(c2 + (s32)((u32)t * (u32)(d2 - c2)) / 256);
                w = ((gu32*)(st + 0x10))->v;
                if (fog != 0) NDU32(fog, 0x18) = w;
            } else {
                ((gu32*)st)->v &= ~3u;
            }
        }
    }
}

/* RKO (10/10/26 17:14) — T5.60 (mixto, para empalmar en model1.c): fn_8006B4C4 desde el asm: ¿choca la caja i del
 * modelo de cajas m con algún nodo de la lista (+0x8 primer nodo; nodo +0 objeto, 1 = centinela, +0x8 siguiente)? Prueba
 * los objetos con +0x30 & mask y sin +0x30 & z (el propio m solo con 0x40000000 en +0x2C), les pone +0xC = 0 y llama a
 * fn_8006B114(objeto, m, caja). Pone list+0x10 = list+0xC = 0 al entrar (también con m NULL). 0 sin m, sin cajas
 * (m+0x34 ≤ 0) o con la caja de tipo (bits 0-1) distinto de 0. La llaman fn_8005F73C/fn_8005F1E0 (code_8005d4c8.c). */
s32 fn_8006B4C4(void* m, s32 i, u32 mask, u32 z, void* list) {
    u32 mm = GADDR(m);
    u32 l = GADDR(list);
    u32 e, n, x;
    s32 hit = 0;

    NDU32(l, 0x10) = 0;
    NDU32(l, 0xC) = 0;
    if (mm == 0) return 0;
    if (NDS32(mm, 0x34) == 0 || NDS32(mm, 0x34) < 0) return 0;
    e = NDU32(mm, 0x3C) + ((u32)i << 6);
    if (NDU32(e, 0x0) & 3) return 0;
    for (n = NDU32(l, 0x8); (x = NDU32(n, 0x0)) != 1; n = NDU32(n, 0x8)) {
        u32 f = NDU32(x, 0x30);

        if (f & z) continue;
        if (!(f & mask)) continue;
        if (x == mm && !(NDU32(x, 0x2C) & 0x40000000)) continue;
        NDU32(x, 0xC) = 0;
        if (fn_8006B114(DP(void, x), m, DP(void, e)) != 0) hit = 1;
    }
    return hit;
}


/* RKO (10/10/26 17:20) — T5.60 (mixto, para empalmar en model1.c): fn_8006AE58 desde el asm: gemelo de fn_8006B114 que
 * cuenta los choques de la restricción e (por su tipo: 4 esfera, 8 cápsula, 0x10) con las restricciones activas del nodo
 * (+0x34 cuenta, releída en cada vuelta; +0x3C tabla de 0x40 B) sin escribir el empuje en la entrada: las pruebas
 * escriben en un vector local (sp+0x8, con +0xC = 0.0 antes de cada una) que se descarta. Lo usan damage_stuff
 * (battle.c) y fn_8005F1E0 (code_8005d4c8.c) con los nodos de guardia del personaje (+0x16C/+0x168); r4 no se lee.
 * El vector local empieza a 0 (en la consola, basura de la pila; las pruebas lo escriben antes de leerlo). */
u32 fn_8006AE58(void* node, void* other, void* e) {
    u32 nd = GADDR(node);
    u32 ce = GADDR(e);
    s32 n = NDS32(nd, 0x34);
    u32 q = NDU32(nd, 0x3C);
    s32 cnt = 0;
    s32 i;
    u32 ef;
    gf32 t[4] = {{0}, {0}, {0}, {0}};   /* sp+0x8 */

    (void)other;
    if (n == 0 || n < 0) return 0;
    ef = NDU32(ce, 0x0);
    if (ef & 4) {
        for (i = 0; i < NDS32(nd, 0x34); i++, q += 0x40u) {
            u32 w = NDU32(q, 0x0);

            if (ce == q) continue;
            if (w & 3) continue;
            if (w & 4) {
                t[3].v = lbl_80278F58.v;
                if (fn_8006AC80(DP(void, ce), DP(void, q), (void*)t) != 0) cnt++;
            } else if (w & 8) {
                t[3].v = lbl_80278F58.v;
                if (fn_80069D00(DP(void, q), DP(void, ce), (void*)t) != 0) cnt++;
            } else if (w & 0x10) {
                t[3].v = lbl_80278F58.v;
                if (fn_8006A48C(DP(void, ce), DP(void, q), (void*)t) != 0) cnt++;
            } else if (w & 0x20) {
                t[3].v = lbl_80278F58.v;
                if (fn_8006A104(DP(void, ce), DP(void, q), (void*)t) != 0) cnt++;
            }
        }
    } else if (ef & 8) {
        for (i = 0; i < NDS32(nd, 0x34); i++, q += 0x40u) {
            u32 w = NDU32(q, 0x0);

            if (ce == q) continue;
            if (w & 3) continue;
            if (w & 4) {
                t[3].v = lbl_80278F58.v;
                if (fn_80069D00(DP(void, ce), DP(void, q), (void*)t) != 0) cnt++;
            } else if (w & 8) {
                t[3].v = lbl_80278F58.v;
                if (fn_80069D00(DP(void, ce), DP(void, q), (void*)t) != 0) cnt++;
            } else if (w & 0x10) {
                t[3].v = lbl_80278F58.v;
                if (fn_80069490(DP(void, ce), DP(void, q), (void*)t) != 0) cnt++;
            } else if (w & 0x20) {
                t[3].v = lbl_80278F58.v;
                if (fn_80068D00(DP(void, ce), DP(void, q), (void*)t) != 0) cnt++;
            }
        }
    } else if (ef & 0x10) {
        for (i = 0; i < NDS32(nd, 0x34); i++, q += 0x40u) {
            u32 w = NDU32(q, 0x0);

            if (ce == q) continue;
            if (w & 3) continue;
            if (!(w & 4)) continue;
            t[3].v = lbl_80278F58.v;
            if (fn_8006A48C(DP(void, q), DP(void, ce), (void*)t) != 0) cnt++;
        }
    }
    return (u32)cnt;
}

/* RKO (12/10/26 22:05) — T5.63: fn_800688B0, desde el asm. La misma forma que fn_8006B114 (choques de la restricción e con
 * las del nodo, que no sean e ni estén desactivadas; +0x1C = 0.0 antes de cada prueba; cuenta los choques), con otras
 * pruebas en el tipo 4 de e: fn_80068678(e, q) con las de tipo 4 y fn_800681F4(q, e) con las de tipo 8 (empuje × -1.0
 * aunque no choque). La llama fn_8005D39C (chr_tbl.c: choque entre dos proyectiles, caja 1 del modelo de a contra el
 * modelo de b). r4 no se lee. n == 0 o n < 0 → 0 (beq + clrrwi.); la cuenta (+0x34) se relee en cada vuelta. */
s32 fn_80068678(void* a, void* b, void* push);
s32 fn_800681F4(void* a, void* b, void* push);

s32 fn_800688B0(void* node, void* other, void* e) {
    u32 nd = GADDR(node);
    u32 ce = GADDR(e);
    s32 n = NDS32(nd, 0x34);
    u32 q = NDU32(nd, 0x3C);
    s32 cnt = 0;
    s32 i;
    u32 ef;

    (void)other;
    if (n == 0 || n < 0) return 0;
    ef = NDU32(ce, 0x0);
    if (ef & 4) {
        for (i = 0; i < NDS32(nd, 0x34); i++, q += 0x40u) {
            u32 w = NDU32(q, 0x0);

            if (ce == q) continue;
            if (w & 3) continue;
            if (w & 4) {
                NDF32(q, 0x1C) = lbl_80278F58.v;
                if (fn_80068678(DP(void, ce), DP(void, q), DP(void, q + 0x10u)) != 0) cnt++;
            } else if (w & 8) {
                NDF32(q, 0x1C) = lbl_80278F58.v;
                if (fn_800681F4(DP(void, q), DP(void, ce), DP(void, q + 0x10u)) != 0) cnt++;
                NDF32(q, 0x10) = PPC_FMULS(NDF32(q, 0x10), lbl_80278F5C.v);
                NDF32(q, 0x14) = PPC_FMULS(NDF32(q, 0x14), lbl_80278F5C.v);
                NDF32(q, 0x18) = PPC_FMULS(NDF32(q, 0x18), lbl_80278F5C.v);
            } else if (w & 0x10) {
                NDF32(q, 0x1C) = lbl_80278F58.v;
                if (fn_8006A48C(DP(void, ce), DP(void, q), DP(void, q + 0x10u)) != 0) cnt++;
            } else if (w & 0x20) {
                NDF32(q, 0x1C) = lbl_80278F58.v;
                if (fn_8006A104(DP(void, ce), DP(void, q), DP(void, q + 0x10u)) != 0) cnt++;
            }
        }
    } else if (ef & 8) {
        for (i = 0; i < NDS32(nd, 0x34); i++, q += 0x40u) {
            u32 w = NDU32(q, 0x0);

            if (ce == q) continue;
            if (w & 3) continue;
            if (w & 4) {
                NDF32(q, 0x1C) = lbl_80278F58.v;
                if (fn_80069D00(DP(void, ce), DP(void, q), DP(void, q + 0x10u)) != 0) cnt++;
            } else if (w & 8) {
                NDF32(q, 0x1C) = lbl_80278F58.v;
                if (fn_80069D00(DP(void, ce), DP(void, q), DP(void, q + 0x10u)) != 0) cnt++;
            } else if (w & 0x10) {
                NDF32(q, 0x1C) = lbl_80278F58.v;
                if (fn_80069490(DP(void, ce), DP(void, q), DP(void, q + 0x10u)) != 0) cnt++;
            } else if (w & 0x20) {
                NDF32(q, 0x1C) = lbl_80278F58.v;
                if (fn_80068D00(DP(void, ce), DP(void, q), DP(void, q + 0x10u)) != 0) cnt++;
            }
        }
    } else if (ef & 0x10) {
        for (i = 0; i < NDS32(nd, 0x34); i++, q += 0x40u) {
            u32 w = NDU32(q, 0x0);

            if (ce == q) continue;
            if (w & 3) continue;
            if (!(w & 4)) continue;
            NDF32(q, 0x1C) = lbl_80278F58.v;
            if (fn_8006A48C(DP(void, q), DP(void, ce), DP(void, q + 0x10u)) != 0) {
                cnt++;
                /* fneg: cambia solo el signo (también en NaN) */
                NDF32(q, 0x10) = -NDF32(q, 0x10);
                NDF32(q, 0x14) = -NDF32(q, 0x14);
                NDF32(q, 0x18) = -NDF32(q, 0x18);
            }
        }
    }
    return cnt;
}

/* RKO (12/10/26 23:20) — T5.63: fn_80068678 y fn_800681F4, desde el asm (stubs que alcanzó fn_800688B0 en la ejecución
 * larga: 52 y 26 llamadas). Son fn_8006AC80 (esfera-esfera) y fn_80069D00 (cápsula-esfera) con dos pruebas de suelo
 * (bit 0x20000 de +0x0):
 *  - fn_80068678: tras calcular los dos centros, con el bit en a, si cb.y − rb > y del suelo (fn_80062090), no choca; con
 *    el bit en b, lo mismo con ca.y − ra. Después, igual que fn_8006AC80 (fcmpo + ble: con NaN sigue).
 *  - fn_800681F4: antes de nada, con el bit en a, si la y de la traslación de la matriz de b (+0x4) − rb > 0.0 (en doble),
 *    no choca; con el bit en b, si la y de la de a > 0.0. El resto del asm es el de fn_80069D00 instrucción a instrucción
 *    (solo cambian los desplazamientos de la pila), así que se llama a su C. Las x/z de las dos traslaciones se leen y se
 *    tiran, como el asm. */
f32 fn_80062090(void);                       /* stage.c: y del suelo */
extern const gf64 lbl_80278F50;              /* 0.0 */

s32 fn_80068678(void* a, void* b, void* push) {
    typedef struct DISC_STRUCT { f32 v[3]; } GsV3;
    u32 pa = GADDR(a);
    u32 pb = GADDR(b);
    u32 po = GADDR(push);
    GsV3 ca, cb, t;
    f32 sum;
    f32 d;

    if (NDU32(pa, 0x0) & 0x800) {
        u32 m = NDU32(pa, 0x4);

        ca.v[0] = NDF32(m, 0xC);
        ca.v[1] = NDF32(m, 0x1C);
        ca.v[2] = NDF32(m, 0x2C);
    } else {
        ca.v[0] = NDF32(pa, 0x20);
        ca.v[1] = NDF32(pa, 0x24);
        ca.v[2] = NDF32(pa, 0x28);
        PSMTXMultVec(DP(f32, NDU32(pa, 0x4)), (void*)&ca, (void*)&ca);
    }
    if (NDU32(pb, 0x0) & 0x800) {
        u32 m = NDU32(pb, 0x4);

        cb.v[0] = NDF32(m, 0xC);
        cb.v[1] = NDF32(m, 0x1C);
        cb.v[2] = NDF32(m, 0x2C);
    } else {
        cb.v[0] = NDF32(pb, 0x20);
        cb.v[1] = NDF32(pb, 0x24);
        cb.v[2] = NDF32(pb, 0x28);
        PSMTXMultVec(DP(f32, NDU32(pb, 0x4)), (void*)&cb, (void*)&cb);
    }
    if (NDU32(pa, 0x0) & 0x20000) {
        f32 g = fn_80062090();

        if (PPC_FSUBS(cb.v[1], NDF32(pb, 0x2C)) > g) return 0;
    }
    if (NDU32(pb, 0x0) & 0x20000) {
        f32 g = fn_80062090();

        if (PPC_FSUBS(ca.v[1], NDF32(pa, 0x2C)) > g) return 0;
    }
    if (!(NDU32(pa, 0x0) & 0x10000)) {
        sum = NDF32(pa, 0x2C);
    } else {
        t.v[0] = NDF32(pa, 0x2C);
        t.v[1] = lbl_80278F58.v;
        t.v[2] = lbl_80278F58.v;
        fn_80087EEC((f32*)&t, DP(f32, NDU32(pa, 0x4)), (f32*)&t);
        sum = PSVECMag((void*)&t);
    }
    if (!(NDU32(pb, 0x0) & 0x10000)) {
        sum = PPC_FADDS(sum, NDF32(pb, 0x2C));
    } else {
        t.v[0] = NDF32(pb, 0x2C);
        t.v[1] = lbl_80278F58.v;
        t.v[2] = lbl_80278F58.v;
        fn_80087EEC((f32*)&t, DP(f32, NDU32(pb, 0x4)), (f32*)&t);
        sum = PPC_FADDS(sum, PSVECMag((void*)&t));
    }
    NDF32(po, 0x0) = PPC_FSUBS(ca.v[0], cb.v[0]);
    NDF32(po, 0x4) = PPC_FSUBS(ca.v[1], cb.v[1]);
    NDF32(po, 0x8) = PPC_FSUBS(ca.v[2], cb.v[2]);
    d = PSVECMag(DP(void, po));
    if (d > sum) return 0;
    NDF32(po, 0xC) = PPC_FSUBS(sum, d);
    return 1;
}

s32 fn_800681F4(void* a, void* b, void* push) {
    u32 pa = GADDR(a);
    u32 pb = GADDR(b);

    if (NDU32(pa, 0x0) & 0x20000) {
        u32 m = NDU32(pb, 0x4);
        f32 y = NDF32(m, 0x1C);
        f32 x = NDF32(m, 0xC);
        f32 z = NDF32(m, 0x2C);

        (void)x;
        (void)z;
        if ((f64)PPC_FSUBS(y, NDF32(pb, 0x2C)) > lbl_80278F50.v) return 0;
    }
    if (NDU32(pb, 0x0) & 0x20000) {
        u32 m = NDU32(pa, 0x4);
        f32 y = NDF32(m, 0x1C);
        f32 x = NDF32(m, 0xC);
        f32 z = NDF32(m, 0x2C);

        (void)x;
        (void)z;
        if ((f64)y > lbl_80278F50.v) return 0;
    }
    return fn_80069D00(a, b, push);
}

#undef NDU32
#undef NDS32
#undef NDF32
/* RKO (30/10/26 08:30) — T5.79 (P3): las de este trozo que quedaban sin C del port, desde el asm: 0x1A/00-01 (fn_80066FC4,
 * niebla de un .dat fn_80066FCC), las consultas de huesos dinámicos de 0x14 (fn_80067218, fn_8006733C con
 * fn_80068BC8 y su envoltorio, fn_800675D8, fn_80067B98), el dibujo de depuración de las restricciones (fn_8006764C,
 * fn_800676DC) y el borrado de todos los modelos (fn_8006BF90). Ningún guion las alcanza. Nodos de huesos dinámicos como
 * en fn_80067444: +0x34 cuántas restricciones, +0x3C su tabla de 0x40 B (+0x0 flags, +0x4/+0xC matrices, +0x1C módulo,
 * +0x20/+0x30 extremos), +0xC el nodo siguiente; direcciones en u32 como el asm. */
#define P3U32(a, o) (((gu32*)DP(u8, (u32)(a) + (u32)(o)))->v)
#define P3S32(a, o) (((gs32*)DP(u8, (u32)(a) + (u32)(o)))->v)
#define P3F32(a, o) (((gf32*)DP(u8, (u32)(a) + (u32)(o)))->v)
#define P3W(p, o) (((gu32*)((u8*)(p) + (o)))->v)
f32 PSVECDistance(const void* va, const void* vb);
GameModel* fn_8006C474(int i);   /* model.c */
u32 fn_8007BE44(s32 a, f32* v, u32 color, f32 r);                                /* code_8007a850.c */
u32 fn_8007C40C(s32 a, f32* v0, f32* v1, u32 color);                             /* code_8007a850.c */
void fn_8007BE7C(s32 a, f32* m, f32* p0, f32* p1, u32 color, u32 faces);         /* code_8007a850.c */
extern const gf64 lbl_80278F48;  /* 10000.0 */
s32 fn_80066FC4(void);
void* fn_80066FCC(char* path, u32 types);
f32 fn_80067218(void* node, void* l);
f32 fn_8006733C(void* node, void* l);
f32 fn_800675D8(void* l, void* lists);
void fn_8006764C(u32 mask, u32 excl, u32 color, void* l);
void fn_800676DC(void* node, u32 color);
void fn_80067B98(void* node, u32 a);
void call_zz_80068bc8_(void* q, void* p, void* out);
void fn_80068BC8(void* q, void* p, void* out);
void fn_8006BF90(void);

/* 0x1A/00: siempre 0 */
s32 fn_80066FC4(void) { return 0; }

/* 0x1A/01: niebla de la escena de un .dat (como fn_80067034, pero cargándolo con LoadObj(path, types | OBJ_DAT)): la
 * primera de su lista de descriptores (+0xC de la escena) pasa a ser la actual con tipo 4 (+0x8) y se devuelve; sin el
 * .dat o sin lista, NULL sin tocar la actual */
void* fn_80066FCC(char* path, u32 types) {
    ObjEntry* e = LoadObj(path, types | OBJ_DAT);
    u32 l;
    void* fog;

    if (e == NULL) return NULL;
    l = ((gu32*)(DP(u8, e->scene) + 0xC))->v;
    if (l == 0) return NULL;
    fog = HSD_FogLoadDesc(DP(void, ((gu32*)DP(u8, l))->v));
    lbl_802770D8.v = GADDR(fog);
    if (fog != NULL) ((gu32*)((u8*)fog + 0x8))->v = 4;
    return fog;
}

/* 0x14/11: la restricción activa (sin los bits 1-2) con módulo +0x1C != 0 (fcmpu: un NaN cuenta) de la cadena de l más
 * cercana: lbl_8022342C+0x864 = la restricción, +0x860 su nodo y +0x60 su índice (+0x864 y +0x60 a 0 al entrar, tras
 * leer la cadena); devuelve la distancia desde 100000.0 (si no cambia, -1.0). Distancias de más de 10000 (en doble; un
 * NaN no) no cuentan, y gana la menor (fcmpo + ble: con NaN no). El asm mide desde &node, no desde node (el original
 * pasaba la dirección del parámetro): el «vector» es (la dirección node como float, t.x, t.y), con t (sp+0xC) = la
 * traslación de la matriz +0x4 de la última restricción sin los bits 0xF0; con esos bits se mide hasta su +0x10, y sin
 * ellos de ese «vector» a t. t empieza sin iniciar en la consola: aquí, 0 (el arnés de ppcdiff arranca con la pila a 0). */
f32 fn_80067218(void* node, void* l) {
    gu32 st[4];   /* sp+0x8: node y t */
    u32 g = GADDR(lbl_8022342C);
    u32 c = P3U32(GADDR(l), 0xC);
    f32 best = lbl_80278F38.v;

    st[0].v = GADDR(node);
    st[1].v = 0;
    st[2].v = 0;
    st[3].v = 0;
    P3U32(g, 0x864) = 0;
    P3U32(g, 0x60) = 0;
    for (; c != 0; c = P3U32(c, 0xC)) {
        u32 q = P3U32(c, 0x3C);
        s32 i;

        for (i = 0; i < P3S32(c, 0x34); i++, q += 0x40u) {
            u32 f = P3U32(q, 0x0);
            f32 d;

            if (f & 3) continue;
            if (lbl_80278F2C.v == P3F32(q, 0x1C)) continue;
            if (f & 0xF0) {
                d = PSVECDistance((const void*)st, DP(void, q + 0x10u));
            } else {
                u32 m = P3U32(q, 0x4);

                st[1].v = P3U32(m, 0xC);
                st[2].v = P3U32(m, 0x1C);
                st[3].v = P3U32(m, 0x2C);
                d = PSVECDistance((const void*)st, (const void*)&st[1]);
            }
            if ((f64)d > lbl_80278F48.v) continue;   /* fcmpo + bgt */
            if (!(best > d)) continue;               /* fcmpo + ble */
            best = d;
            P3U32(g, 0x864) = q;
            P3U32(g, 0x860) = c;
            P3U32(g, 0x60) = (u32)i;
        }
    }
    if (lbl_80278F40.v == (f64)best) return lbl_80278F28.v;
    return best;
}

/* 0x14/10: para cada restricción activa (sin los bits 1-2) de la cadena de l con módulo +0x1C != 0, el punto de
 * referencia en lbl_8022342C+0xAE0: con el bit 0x10, fn_80068BC8(restricción, node, …); con el 0x20, su envoltorio; sin
 * ninguno, los 16 B que hay en &node (el original copiaba desde la dirección del parámetro: la dirección node como float
 * y 12 B de su pila que nadie escribe; aquí, 0, como la pila del arnés). Devuelve el módulo +0x1C de la última que pasó
 * del filtro de los bits 1-2 (aunque fuera 0); sin ninguna, el f31 del llamador sin iniciar: aquí, 0. */
f32 fn_8006733C(void* node, void* l) {
    gu32 st[4];   /* sp+0x8 */
    u32 out = GADDR(lbl_8022342C) + 0xAE0u;
    u32 c = P3U32(GADDR(l), 0xC);
    f32 w = 0.0f;

    st[0].v = GADDR(node);
    st[1].v = 0;
    st[2].v = 0;
    st[3].v = 0;
    for (; c != 0; c = P3U32(c, 0xC)) {
        u32 q = P3U32(c, 0x3C);
        s32 i;

        for (i = 0; i < P3S32(c, 0x34); i++, q += 0x40u) {
            u32 f = P3U32(q, 0x0);

            if (f & 3) continue;
            w = P3F32(q, 0x1C);
            if (lbl_80278F2C.v == w) continue;
            if (f & 0x10) {
                fn_80068BC8(DP(void, q), node, DP(void, out));
            } else if (f & 0x20) {
                call_zz_80068bc8_(DP(void, q), node, DP(void, out));
            } else {
                P3U32(out, 0x0) = st[0].v;
                P3U32(out, 0x4) = st[1].v;
                P3U32(out, 0x8) = st[2].v;
                P3U32(out, 0xC) = st[3].v;
            }
        }
    }
    return w;
}

/* envoltorio de fn_80068BC8 (0x80068BA8) */
void call_zz_80068bc8_(void* q, void* p, void* out) { fn_80068BC8(q, p, out); }

/* out = p con una coordenada sustituida por la de la restricción q según su +0x0 exacto (0x800000/0x2000000: x de
 * +0x20/+0x30; 0x4000000/0x8000000: y de +0x24/+0x34; 0x400000/0x1000000: z de +0x28/+0x38; otro valor, out no se
 * toca) y, si q tiene matriz (+0x4), out = matriz · out. Lee los tres valores antes de escribir (como el asm). */
void fn_80068BC8(void* q, void* p, void* out) {
    u32 x, y, z;
    u32 m;

    switch (P3W(q, 0x0)) {
    case 0x00800000:
        z = P3W(p, 0x8); y = P3W(p, 0x4); x = P3W(q, 0x20);
        goto put;
    case 0x02000000:
        z = P3W(p, 0x8); y = P3W(p, 0x4); x = P3W(q, 0x30);
        goto put;
    case 0x04000000:
        z = P3W(p, 0x8); y = P3W(q, 0x24); x = P3W(p, 0x0);
        goto put;
    case 0x08000000:
        z = P3W(p, 0x8); y = P3W(q, 0x34); x = P3W(p, 0x0);
        goto put;
    case 0x00400000:
        z = P3W(q, 0x28); y = P3W(p, 0x4); x = P3W(p, 0x0);
        goto put;
    case 0x01000000:
        z = P3W(q, 0x38); y = P3W(p, 0x4); x = P3W(p, 0x0);
    put:
        P3W(out, 0x0) = x;
        P3W(out, 0x4) = y;
        P3W(out, 0x8) = z;
        break;
    default:
        break;
    }
    m = P3W(q, 0x4);
    if (m != 0) PSMTXMultVec(DP(f32, m), out, out);
}

/* 0x14/0E: el mayor módulo +0x1C (desde -1.0; fcmpo + bge: con NaN no) de las restricciones activas de la cadena de l:
 * lbl_8022342C+0x864 = la restricción y +0x860 su nodo (+0x864 a 0 al entrar). El segundo argumento no se lee (el asm
 * pisa r4 con el lis de lbl_8022342C). */
f32 fn_800675D8(void* l, void* lists) {
    u32 g = GADDR(lbl_8022342C);
    u32 c = P3U32(GADDR(l), 0xC);
    f32 best = lbl_80278F28.v;

    (void)lists;
    P3U32(g, 0x864) = 0;
    for (; c != 0; c = P3U32(c, 0xC)) {
        u32 q = P3U32(c, 0x3C);
        s32 i;

        for (i = 0; i < P3S32(c, 0x34); i++, q += 0x40u) {
            f32 v;

            if (P3U32(q, 0x0) & 3) continue;
            v = P3F32(q, 0x1C);
            if (best < v) {
                best = v;
                P3U32(g, 0x864) = q;
                P3U32(g, 0x860) = c;
            }
        }
    }
    return best;
}

/* dibujo de depuración de los nodos de la lista l (+0x8 el primero; cada uno +0x0 su objeto y +0x8 el siguiente, hasta
 * el centinela con objeto 1): los objetos con algún bit de mask en +0x30, ninguno de excl y +0x34 > 0 (con signo) */
void fn_8006764C(u32 mask, u32 excl, u32 color, void* l) {
    u32 n = P3U32(GADDR(l), 0x8);
    u32 o;

    while ((o = P3U32(n, 0x0)) != 1) {
        u32 f = P3U32(o, 0x30);

        if (!(f & excl) && (f & mask)) {
            s32 k = P3S32(o, 0x34);

            if (k != 0 && k >= 0) fn_800676DC(DP(void, o), color);
        }
        n = P3U32(n, 0x8);
    }
}

/* dibujo de depuración de las restricciones activas (sin los bits 1-2) de un nodo, según su forma: 0x4 esfera de radio
 * +0x1C... (+0x2C) en +0x20 por la matriz +0x4 (sin matriz, en el origen); 0x8 cápsula: segmento de +0x20 (por +0x4) a
 * +0x30 (por +0xC si existe y sin el bit 0x20000000, si no por +0x4; sin el bit 0x10000000) y, con radio > 0 (fcmpo +
 * ble: NaN no), una esfera en cada extremo; 0x10/0x20 caja de +0x20 a +0x30 por +0x4 (sin matriz, lbl_8022342C) con
 * las caras de sus flags; sin 0x40/0x80/0x100 y con 0x200, segmento entre las traslaciones de las matrices +0x4 y +0xC
 * con una esfera en cada punta. Con el bit 0x10000, el radio de las esferas es |matriz · (r, 0, 0)| (fn_80087EEC, con C
 * del port de P1 en T5.79, y PSVECMag). Los puntos del 0x200 se quedan con los de la vuelta anterior si falta una
 * matriz (sin iniciar en la consola la primera vez: aquí, 0). */
void fn_800676DC(void* node, u32 color) {
    u32 nd = GADDR(node);
    u32 q = P3U32(nd, 0x3C);
    gu32 s14[3] = {{0}, {0}, {0}};   /* sp+0x14 */
    gu32 s8[3] = {{0}, {0}, {0}};    /* sp+0x8 */
    s32 i;

    for (i = 0; i < P3S32(nd, 0x34); i++, q += 0x40u) {
        u32 f = P3U32(q, 0x0);

        if (f & 3) continue;
        if (f & 0x4) {
            gu32 v[3];   /* sp+0x58 */

            if (P3U32(q, 0x4) == 0) {
                ((gf32*)v)[0].v = lbl_80278F2C.v;
                ((gf32*)v)[1].v = lbl_80278F2C.v;
                ((gf32*)v)[2].v = lbl_80278F2C.v;
            } else {
                v[0].v = P3U32(q, 0x20);
                v[1].v = P3U32(q, 0x24);
                v[2].v = P3U32(q, 0x28);
                PSMTXMultVec(DP(f32, P3U32(q, 0x4)), (void*)v, (void*)v);
            }
            if (!(P3U32(q, 0x0) & 0x10000)) {
                fn_8007BE44(0, (f32*)(void*)v, color, P3F32(q, 0x2C));
            } else {
                gf32 t[4];   /* sp+0x48 */

                t[0].v = P3F32(q, 0x2C);
                t[1].v = lbl_80278F2C.v;
                t[2].v = lbl_80278F2C.v;
                t[3].v = lbl_80278F2C.v;
                fn_80087EEC((f32*)(void*)t, DP(f32, P3U32(q, 0x4)), (f32*)(void*)t);
                fn_8007BE44(0, (f32*)(void*)v, color, PSVECMag((const void*)t));
            }
        } else if (f & 0x8) {
            gu32 a[3];   /* sp+0x3C */
            gu32 b[3];   /* sp+0x30 */
            f32 r;

            a[0].v = P3U32(q, 0x20);
            a[1].v = P3U32(q, 0x24);
            a[2].v = P3U32(q, 0x28);
            b[0].v = P3U32(q, 0x30);
            b[1].v = P3U32(q, 0x34);
            b[2].v = P3U32(q, 0x38);
            if (P3U32(q, 0x4) != 0) {
                u32 g;

                PSMTXMultVec(DP(f32, P3U32(q, 0x4)), (void*)a, (void*)a);
                g = P3U32(q, 0x0);
                if (!(g & 0x10000000)) {
                    if (P3U32(q, 0xC) != 0 && !(g & 0x20000000))
                        PSMTXMultVec(DP(f32, P3U32(q, 0xC)), (void*)b, (void*)b);
                    else
                        PSMTXMultVec(DP(f32, P3U32(q, 0x4)), (void*)b, (void*)b);
                }
            }
            fn_8007C40C(0, (f32*)(void*)a, (f32*)(void*)b, color);
            r = P3F32(q, 0x2C);
            if (!(r > lbl_80278F2C.v)) continue;
            if (!(P3U32(q, 0x0) & 0x10000)) {
                fn_8007BE44(0, (f32*)(void*)a, color, r);
                fn_8007BE44(0, (f32*)(void*)b, color, P3F32(q, 0x2C));
            } else {
                gf32 t[4];   /* sp+0x20 */
                f32 mag;

                t[0].v = r;
                t[1].v = lbl_80278F2C.v;
                t[2].v = lbl_80278F2C.v;
                t[3].v = lbl_80278F2C.v;
                fn_80087EEC((f32*)(void*)t, DP(f32, P3U32(q, 0x4)), (f32*)(void*)t);
                mag = PSVECMag((const void*)t);
                fn_8007BE44(0, (f32*)(void*)a, color, mag);
                fn_8007BE44(0, (f32*)(void*)b, color, mag);
            }
        } else if (f & 0x30) {
            u32 m = P3U32(q, 0x4);

            fn_8007BE7C(0, m == 0 ? (f32*)(void*)lbl_8022342C : DP(f32, m), DP(f32, q + 0x20u), DP(f32, q + 0x30u),
                        color, f);
        } else if (!(f & 0x1C0) && (f & 0x200)) {
            u32 m = P3U32(q, 0x4);

            if (m != 0) {
                s14[0].v = P3U32(m, 0xC);
                s14[1].v = P3U32(m, 0x1C);
                s14[2].v = P3U32(m, 0x2C);
            }
            m = P3U32(q, 0xC);
            if (m != 0) {
                s8[0].v = P3U32(m, 0xC);
                s8[1].v = P3U32(m, 0x1C);
                s8[2].v = P3U32(m, 0x2C);
            }
            fn_8007C40C(0, (f32*)(void*)s14, (f32*)(void*)s8, color);
            fn_8007BE44(0, (f32*)(void*)s14, color, P3F32(q, 0x2C));
            fn_8007BE44(0, (f32*)(void*)s8, color, P3F32(q, 0x2C));
        }
    }
}

/* 0x14/12: prepara las restricciones del nodo con el modelo a: a cada una le quita el bit 2 (activa) y, si tiene forma
 * (bits 0x3C), su matriz de referencia +0x4 pasa a ser la del JObj del hueco +0x8 del modelo (+0x44; sin JObj, 0) o,
 * con +0x8 < 0, lbl_8022342C (la cámara), con +0xC = 0; sin referencia, o sin forma, vuelve a llevar el bit 2. La
 * tabla (+0x3C) se relee donde el asm. */
void fn_80067B98(void* node, u32 a) {
    u32 nd = GADDR(node);
    u32 off = 0;
    s32 i;

    for (i = 0; i < P3S32(nd, 0x34); i++, off += 0x40u) {
        u32 base = P3U32(nd, 0x3C);
        u32 f;

        P3U32(base, off) = P3U32(base, off) & ~2u;
        f = P3U32(base, off);
        if (f & 0x3C) {
            u32 e = P3U32(nd, 0x3C) + off;
            s32 j = P3S32(e, 0x8);
            u32 ref = 0;

            if (j < 0) {
                ref = GADDR(lbl_8022342C);
            } else {
                u32 jo = P3U32(P3U32(a, 0x3C), (u32)j * 0xB4u + 0xA8u);

                if (jo != 0) ref = jo + 0x44u;
            }
            P3U32(e, 0x4) = ref;
            P3U32(P3U32(nd, 0x3C), off + 0xCu) = 0;
            if (ref == 0) P3U32(base, off) = P3U32(base, off) | 2u;
        } else {
            P3U32(base, off) = f | 2u;
        }
    }
}

/* borra todos los modelos: mientras fn_8006C474(0) dé uno, fn_8006BFC4 */
void fn_8006BF90(void) {
    GameModel* m;

    while ((m = fn_8006C474(0)) != NULL) fn_8006BFC4((void*)m);
}
#undef P3U32
#undef P3S32
#undef P3F32
#undef P3W
#endif
