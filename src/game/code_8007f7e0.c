/* RKO (01/10/26 08:06) — T5.46: game/code_8007f7e0.c (0x8007F7E0-0x80083E70, G4NJDA; trozo sin nombre en el hueco entre txtscr.c y tex2d.c): intérprete y búfer de texto (read_text_buffer, read_text_opcode, set_text_*, read_bytes), fn_8007FE50, fn_8007FE60, fn_80080484, fn_800828E8 y vecinas (70 funciones). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void C_MTXFrustum();
void C_MTXOrtho();
void C_MTXPerspective();
void DCFlushRange();
void F_LoadMalloc();
void GObj_CreateProcWithCallback();
void GXGetScissor();
void GXLoadPosMtxImm();
void GXSetCurrentMtx();
void GXSetProjection();
void GXSetScissor();
void GXSetTevDirect();
void GXSetTevSwapMode();
void GXSetTevSwapModeTable();
void GXSetViewport();
void GXSetViewportJitter();
void HSD_CObjEndCurrent();
void HSD_CObjGetCurrent();
void HSD_CObjGetViewingMtx();
void HSD_CObjSetCurrent();
void HSD_CObjSetScissor();
void HSD_CObjSetViewport();
void HSD_CObjSetupViewingMtx();
void HSD_StateInvalidate();
void SLIB_M_Free__FUlPv();
void VIGetNextField();
void __cvt_fp2unsigned();
void _set_rgba();
void _set_tex_stretch();
void fn_80066ECC();
void fn_8007AF1C();
void fn_8007B80C();
void fn_8007B88C();
void fn_8007B890();
void fn_8007C440();
void fn_8007F5B0();
void fn_8007F5DC();
void fn_80083E70();
void fn_80083F4C();
void fn_80083F74();
void fn_80083F98();
void fn_80084004();
void fn_8008419C();
void fn_800841C4();
void fn_800841F8();
void fn_80084218();
void fn_8008422C();
void fn_80084280();
void fn_800842DC();
void fn_800842F8();
void fn_80084358();
void fn_800843B0();
void fn_80084E64();
void fn_80084F48();
void fn_80084F8C();
void fn_80084FAC();
void fn_8008515C();
void fn_80085B2C();
void fn_80086910();
void fn_80086D70();
void fn_80087B3C();
void fn_801D7D88();
void fn_801D8520();
void fn_801D86B8();
void fn_801D8E70();
void fn_801D8F38();
void fn_801D91B4();
void fog_disable();
void handle_tex_obj();
extern u8 lbl_802015F0[];
extern u8 lbl_8020AC60[];
extern u8 lbl_8020ACE4[];
extern u8 lbl_8020ADB4[];
extern u8 lbl_8020ADC4[];
extern u8 lbl_8020AE24[];
extern u8 lbl_80222BA8[];
extern u8 lbl_8022342C[];
extern u8 lbl_8022B150[];
extern u8 lbl_8022B168[];
extern u8 lbl_8024B1C0[];
extern u8 lbl_802770F0[4];
extern u8 lbl_802770F8[1];
extern u8 lbl_802770FC[4];
extern u8 lbl_80277100[4];
extern u8 lbl_80277108[4];
extern u8 lbl_8027710C[4];
extern u8 lbl_80277134[4];
extern u8 lbl_80277138[4];
extern u8 lbl_8027713C[4];
extern u8 lbl_80277140[4];
extern u8 lbl_80277144[4];
extern u8 lbl_80277AC3[5];
extern const gf64 lbl_802792B8;
extern const gf32 lbl_802792C0;
extern const gf32 lbl_802792CC;
extern const gf32 lbl_802792D0;
extern const gf64 lbl_802792D8;
extern const gf32 lbl_802792E0;
extern const gf32 lbl_80279300;
extern const gf32 lbl_8027930C;
void memset();
void set_tex_id();
void strcpy();
void strlen();
void fn_8007F7E0();
void fn_8007F944();
void fn_8007FBA0();
void fn_8007FC60();
void fn_8007FCA8();
void fn_8007FCF0();
void fn_8007FDE8();
void fn_8007FE1C();
void fn_8007FE50();
void fn_8007FE60();
void fn_80080014();
void fn_80080084();
void fn_800800B0();
void fn_800800C8();
void fn_800802A0();
void fn_80080434();
void fn_80080484();
void fn_800804A0();
void fn_800804C0();
void fn_800804E0();
void fn_800804F8();
void fn_80080560();
void fn_80080624();
void fn_80080740();
void fn_80080908();
void read_text_buffer();
void fn_80080A58();
void fn_80080D68();
void fn_800810A0();
void read_text_opcode();
void fn_800822E0();
void fn_80082318();
void fn_8008233C();
void fn_80082364();
void fn_800824EC();
void fn_80082674();
void fn_800827DC();
void set_text_position_2();
void fn_800828E8();
void fn_800829F0();
void fn_80082AE0();
void fn_80082B7C();
void fn_80082C18();
void fn_80082CB4();
void fn_80082D78();
void set_text_properties();
void fn_80082EDC();
void fn_80082F50();
void fn_80082FC4();
void fn_80083034();
void fn_800830A4();
void fn_80083114();
void set_text_position();
void fn_80083224();
void fn_800832BC();
void fn_8008332C();
void fn_8008339C();
void set_text_color();
void fn_800834A8();
void fn_80083570();
void set_text_size();
void fn_80083664();
void fn_800836FC();
void set_text();
void set_text_p();
void clear_next_text_buffer_byte();
void set_text_data();
void read_bytes();
void fn_80083D30();
void fn_80083D88();

asm void fn_8007F7E0() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    lwz r31, 0x2c(r3)
    lwz r0, 0x8(r31)
    cmplw r4, r0
    bne lbl_8007F924
    lis r3, lbl_8020ADB4@ha
    li r29, 0x0
    addi r30, r3, lbl_8020ADB4@l
lbl_8007F818:
    lwz r4, 0x0(r30)
    cmplwi r4, 0x0
    beq lbl_8007F908
    lwz r3, 0x0(r31)
    lwz r4, 0x2c(r4)
    cmpwi r3, -0x1
    beq lbl_8007F840
    lwz r0, 0x4(r4)
    cmpw r0, r3
    bne lbl_8007F908
lbl_8007F840:
    bl fog_disable
    bl HSD_CObjGetCurrent
    stw r3, lbl_80277134(r13)
    lwz r3, 0x0(r30)
    lwz r28, 0x28(r3)
    mr r3, r28
    bl fn_8007F944
    lis r3, lbl_8020ADC4@ha
    addi r3, r3, lbl_8020ADC4@l
    bl fn_80086910
    li r3, 0x0
    bl GXSetCurrentMtx
    lwz r3, 0xc(r31)
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_8007F888
    mr r4, r28
    bl handle_tex_obj
lbl_8007F888:
    li r3, -0x1
    bl HSD_StateInvalidate
    lwz r3, lbl_802770F0(r13)
    li r0, -0x91
    and r3, r3, r0
    rlwinm. r0, r3, 0, 26, 26
    stw r3, lbl_802770F0(r13)
    beq lbl_8007F8DC
    li r3, 0x0
    li r4, 0x0
    li r5, 0x1
    li r6, 0x2
    li r7, 0x3
    bl GXSetTevSwapModeTable
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl GXSetTevSwapMode
    lwz r0, lbl_802770F0(r13)
    rlwinm r0, r0, 0, 27, 25
    stw r0, lbl_802770F0(r13)
lbl_8007F8DC:
    lwz r0, lbl_802770F0(r13)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_8007F8FC
    li r3, 0x0
    bl GXSetTevDirect
    lwz r0, lbl_802770F0(r13)
    rlwinm r0, r0, 0, 26, 24
    stw r0, lbl_802770F0(r13)
lbl_8007F8FC:
    bl fn_80066ECC
    lwz r3, lbl_80277134(r13)
    bl fn_8007F944
lbl_8007F908:
    addi r29, r29, 0x1
    addi r30, r30, 0x4
    cmpwi r29, 0x4
    blt lbl_8007F818
    lwz r0, 0x4(r31)
    ori r0, r0, 0x1
    stw r0, 0x4(r31)
lbl_8007F924:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8007F944() {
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
    stfd f28, 0xa0(r1)
    psq_st f28, 0xa8(r1), 0, 0
    stfd f27, 0x90(r1)
    psq_st f27, 0x98(r1), 0, 0
    stfd f26, 0x80(r1)
    psq_st f26, 0x88(r1), 0, 0
    stw r31, 0x7c(r1)
    stw r30, 0x78(r1)
    stw r29, 0x74(r1)
    stw r28, 0x70(r1)
    mr. r31, r3
    lis r3, lbl_8024B1C0@ha
    addi r7, r3, lbl_8024B1C0@l
    bne lbl_8007F9A8
    li r3, 0x0
    b lbl_8007FB50
lbl_8007F9A8:
    lhz r0, 0x4(r7)
    lis r6, 0x4330
    lhz r5, 0xe(r7)
    lhz r4, 0x6(r7)
    lhz r3, 0x10(r7)
    stw r0, 0x4c(r1)
    lfd f6, lbl_802792D8(r2)
    stw r6, 0x48(r1)
    lbz r0, 0x18(r7)
    lfd f0, 0x48(r1)
    stw r5, 0x54(r1)
    cmplwi r0, 0x0
    fsubs f5, f0, f6
    lfs f3, 0xc(r31)
    stw r6, 0x50(r1)
    lfs f2, 0x14(r31)
    lfd f0, 0x50(r1)
    stw r4, 0x5c(r1)
    fsubs f4, f0, f6
    lfs f1, 0x10(r31)
    stw r6, 0x58(r1)
    lfs f0, 0x18(r31)
    fdivs f31, f5, f4
    lfd f5, 0x58(r1)
    stw r3, 0x64(r1)
    stw r6, 0x60(r1)
    lfd f4, 0x60(r1)
    fsubs f5, f5, f6
    fsubs f4, f4, f6
    fmuls f28, f3, f31
    fmuls f1, f1, f31
    fdivs f30, f5, f4
    fmuls f29, f2, f30
    fmuls f0, f0, f30
    fsubs f27, f1, f28
    fsubs f26, f0, f29
    beq lbl_8007FA60
    bl VIGetNextField
    fmr f1, f28
    lfs f5, lbl_802792C0(r2)
    fmr f2, f29
    lfs f6, lbl_80279300(r2)
    fmr f3, f27
    fmr f4, f26
    bl GXSetViewportJitter
    b lbl_8007FA7C
lbl_8007FA60:
    fmr f1, f28
    lfs f5, lbl_802792C0(r2)
    fmr f2, f29
    lfs f6, lbl_80279300(r2)
    fmr f3, f27
    fmr f4, f26
    bl GXSetViewport
lbl_8007FA7C:
    lhz r3, 0x20(r31)
    lis r4, 0x4330
    lhz r0, 0x22(r31)
    stw r3, 0x5c(r1)
    lhz r3, 0x1c(r31)
    stw r4, 0x58(r1)
    lfd f2, lbl_802792D8(r2)
    lfd f0, 0x58(r1)
    stw r0, 0x54(r1)
    fsubs f1, f0, f2
    stw r4, 0x50(r1)
    lfd f0, 0x50(r1)
    fmuls f29, f1, f30
    stw r3, 0x64(r1)
    fsubs f0, f0, f2
    stw r4, 0x60(r1)
    lfd f1, 0x60(r1)
    fmuls f0, f0, f30
    fsubs f2, f1, f2
    fsubs f1, f0, f29
    fmuls f30, f2, f31
    bl __cvt_fp2unsigned
    lhz r4, 0x1e(r31)
    lis r0, 0x4330
    stw r0, 0x48(r1)
    mr r28, r3
    lfd f1, lbl_802792D8(r2)
    stw r4, 0x4c(r1)
    lfd f0, 0x48(r1)
    fsubs f0, f0, f1
    fmuls f0, f0, f31
    fsubs f1, f0, f30
    bl __cvt_fp2unsigned
    fmr f1, f29
    mr r29, r3
    bl __cvt_fp2unsigned
    fmr f1, f30
    mr r30, r3
    bl __cvt_fp2unsigned
    mr r4, r30
    mr r5, r29
    mr r6, r28
    bl GXSetScissor
    mr r3, r31
    addi r4, r1, 0x8
    bl fn_8007FBA0
    mr r0, r3
    addi r3, r1, 0x8
    mr r4, r0
    bl GXSetProjection
    mr r3, r31
    bl HSD_CObjSetupViewingMtx
    li r3, 0x1
lbl_8007FB50:
    psq_l f31, 0xd8(r1), 0, 0
    lfd f31, 0xd0(r1)
    psq_l f30, 0xc8(r1), 0, 0
    lfd f30, 0xc0(r1)
    psq_l f29, 0xb8(r1), 0, 0
    lfd f29, 0xb0(r1)
    psq_l f28, 0xa8(r1), 0, 0
    lfd f28, 0xa0(r1)
    psq_l f27, 0x98(r1), 0, 0
    lfd f27, 0x90(r1)
    psq_l f26, 0x88(r1), 0, 0
    lfd f26, 0x80(r1)
    lwz r31, 0x7c(r1)
    lwz r30, 0x78(r1)
    lwz r29, 0x74(r1)
    lwz r0, 0xe4(r1)
    lwz r28, 0x70(r1)
    mtlr r0
    addi r1, r1, 0xe0
    blr
}

asm void fn_8007FBA0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r5, r3
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    lbz r0, 0x50(r3)
    cmpwi r0, 0x2
    beq lbl_8007FBFC
    bge lbl_8007FBD0
    cmpwi r0, 0x1
    bge lbl_8007FBDC
    b lbl_8007FC48
lbl_8007FBD0:
    cmpwi r0, 0x4
    bge lbl_8007FC48
    b lbl_8007FC24
lbl_8007FBDC:
    lfs f1, 0x40(r5)
    mr r3, r4
    lfs f2, 0x44(r5)
    li r31, 0x0
    lfs f3, 0x38(r5)
    lfs f4, 0x3c(r5)
    bl C_MTXPerspective
    b lbl_8007FC48
lbl_8007FBFC:
    lfs f1, 0x40(r5)
    mr r3, r4
    lfs f2, 0x44(r5)
    li r31, 0x0
    lfs f3, 0x48(r5)
    lfs f4, 0x4c(r5)
    lfs f5, 0x38(r5)
    lfs f6, 0x3c(r5)
    bl C_MTXFrustum
    b lbl_8007FC48
lbl_8007FC24:
    lfs f1, 0x40(r5)
    mr r3, r4
    lfs f2, 0x44(r5)
    li r31, 0x1
    lfs f3, 0x48(r5)
    lfs f4, 0x4c(r5)
    lfs f5, 0x38(r5)
    lfs f6, 0x3c(r5)
    bl C_MTXOrtho
lbl_8007FC48:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8007FC60() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    li r3, 0x0
    bl fn_8007FCF0
    stw r3, lbl_802770FC(r13)
    mr r4, r31
    bl set_tex_id
    lwz r3, lbl_802770FC(r13)
    li r4, 0x100
    bl fn_80084F8C
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8007FCA8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    li r3, 0x0
    bl fn_8007FCF0
    stw r3, lbl_802770FC(r13)
    mr r4, r31
    bl set_tex_id
    lwz r3, lbl_802770FC(r13)
    li r4, 0x0
    bl fn_80084F8C
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8007FCF0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    addi r3, r4, lbl_8022342C@l
    lwz r0, 0x3c(r3)
    cmpwi r0, 0x0
    beq lbl_8007FD20
    li r3, 0x0
    b lbl_8007FDD4
lbl_8007FD20:
    lwz r3, lbl_80277100(r13)
    lwz r0, 0x10(r3)
    cmplwi r0, 0x0
    beq lbl_8007FD4C
    li r3, 0x34
    li r4, 0x1
    bl fn_8008515C
    lwz r4, lbl_80277100(r13)
    lwz r4, 0x10(r4)
    stw r3, 0x0(r4)
    b lbl_8007FD60
lbl_8007FD4C:
    li r3, 0x34
    li r4, 0x1
    bl fn_8008515C
    lwz r4, lbl_80277100(r13)
    stw r3, 0xc(r4)
lbl_8007FD60:
    cmplwi r3, 0x0
    beq lbl_8007FDD4
    lwz r5, lbl_80277100(r13)
    li r4, 0x0
    cmplwi r31, 0x0
    stw r3, 0x10(r5)
    stw r4, 0x0(r3)
    stw r4, 0x4(r3)
    stb r4, 0x8(r3)
    bne lbl_8007FDD4
    stb r4, 0x9(r3)
    li r0, -0x1
    lfs f1, lbl_80279300(r2)
    sth r4, 0xe(r3)
    lfs f0, lbl_802792C0(r2)
    sth r4, 0xc(r3)
    sth r4, 0xa(r3)
    sth r4, 0x10(r3)
    sth r4, 0x14(r3)
    sth r4, 0x12(r3)
    stw r0, 0x18(r3)
    stw r4, 0x1c(r3)
    stb r4, 0x23(r3)
    stb r4, 0x22(r3)
    stb r4, 0x21(r3)
    stfs f1, 0x24(r3)
    stfs f0, 0x28(r3)
    stfs f0, 0x2c(r3)
    stfs f0, 0x30(r3)
lbl_8007FDD4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8007FDE8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_80222BA8@ha
    mr r4, r3
    stw r0, 0x14(r1)
    li r0, 0x0
    addi r3, r5, lbl_80222BA8@l
    stw r0, lbl_80277100(r13)
    bl SLIB_M_Free__FUlPv
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8007FE1C() {
    nofralloc
    stw r5, 0x0(r3)
    li r0, 0x0
    cmplwi r4, 0x0
    stw r0, 0x4(r3)
    beq lbl_8007FE38
    stw r4, 0x8(r3)
    b lbl_8007FE3C
lbl_8007FE38:
    stw r0, 0x8(r3)
lbl_8007FE3C:
    li r0, 0x0
    stw r0, 0x10(r3)
    stw r0, 0xc(r3)
    stw r3, lbl_80277100(r13)
    blr
}

asm void fn_8007FE50() {
    nofralloc
    li r0, 0x0
    stw r0, lbl_802770FC(r13)
    stw r0, lbl_80277100(r13)
    blr
}

asm void fn_8007FE60() {
    nofralloc
    stwu r1, -0xd0(r1)
    mflr r0
    lis r7, lbl_802015F0@ha
    stw r0, 0xd4(r1)
    addi r7, r7, lbl_802015F0@l
    stmw r14, 0x88(r1)
    stw r6, 0x14(r1)
    stw r3, 0x8(r1)
    li r3, 0x4000
    stb r4, 0xc(r1)
    li r4, 0x0
    stw r5, 0x10(r1)
    li r5, 0x0
    lwz r0, 0x44(r7)
    lwz r14, 0x48(r7)
    lwz r15, 0x4c(r7)
    lwz r16, 0x50(r7)
    lwz r17, 0x54(r7)
    lwz r18, 0x58(r7)
    lwz r19, 0x5c(r7)
    lwz r20, 0x60(r7)
    lwz r21, 0x64(r7)
    lwz r22, 0x68(r7)
    lwz r23, 0x6c(r7)
    lwz r24, 0x70(r7)
    lwz r25, 0x74(r7)
    lwz r26, 0x78(r7)
    lwz r27, 0x7c(r7)
    lwz r28, 0x80(r7)
    lwz r29, 0x84(r7)
    lwz r30, 0x88(r7)
    lwz r31, 0x8c(r7)
    lwz r12, 0x90(r7)
    lwz r11, 0x94(r7)
    lwz r10, 0x98(r7)
    lwz r9, 0x9c(r7)
    lwz r8, 0xa0(r7)
    lwz r6, 0xa4(r7)
    lwz r7, 0xa8(r7)
    stw r0, 0x2c(r1)
    stw r14, 0x30(r1)
    stw r15, 0x34(r1)
    stw r16, 0x38(r1)
    stw r17, 0x3c(r1)
    stw r18, 0x18(r1)
    stw r19, 0x1c(r1)
    stw r20, 0x20(r1)
    stw r21, 0x24(r1)
    stw r22, 0x28(r1)
    stw r23, 0x40(r1)
    stw r24, 0x44(r1)
    stw r25, 0x48(r1)
    stw r26, 0x4c(r1)
    stw r27, 0x50(r1)
    stw r28, 0x54(r1)
    stw r29, 0x58(r1)
    stw r30, 0x5c(r1)
    stw r31, 0x60(r1)
    stw r12, 0x64(r1)
    stw r11, 0x68(r1)
    stw r10, 0x6c(r1)
    stw r9, 0x70(r1)
    stw r8, 0x74(r1)
    stw r6, 0x78(r1)
    stw r7, 0x7c(r1)
    bl fn_801D7D88
    mr r0, r3
    addi r3, r1, 0x40
    mr r14, r0
    addi r4, r1, 0x2c
    addi r5, r1, 0x18
    bl fn_80086D70
    lbz r4, lbl_80277AC3(r13)
    mr r5, r3
    mr r3, r14
    bl fn_801D8E70
    lis r3, lbl_80222BA8@ha
    li r4, 0xc
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    lwz r4, 0x8(r1)
    mr r15, r3
    bl fn_800800B0
    lis r4, fn_80080084@ha
    mr r3, r14
    addi r5, r4, fn_80080084@l
    mr r6, r15
    li r4, 0xe0
    bl fn_801D8F38
    lis r4, fn_80080014@ha
    lbz r5, 0xc(r1)
    mr r3, r14
    addi r4, r4, fn_80080014@l
    bl fn_801D86B8
    lwz r0, 0x14(r1)
    lis r3, fn_80087B3C@ha
    addi r4, r3, fn_80087B3C@l
    li r5, 0x0
    stw r0, 0x24(r14)
    mr r3, r14
    lwz r0, 0x10(r1)
    stw r0, 0x20(r14)
    bl GObj_CreateProcWithCallback
    mr r3, r14
    lmw r14, 0x88(r1)
    lwz r0, 0xd4(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

asm void fn_80080014() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r3, 0x2c(r3)
    lwz r0, 0x0(r3)
    clrlwi. r0, r0, 31
    bne lbl_80080070
    lwz r3, 0x28(r31)
    bl HSD_CObjSetCurrent
    cmpwi r3, 0x0
    beq lbl_80080070
    mr r3, r31
    li r4, 0x7
    bl fn_801D91B4
    bl HSD_CObjEndCurrent
    li r3, 0x1
    bl fn_8007F5DC
    mr r3, r31
    bl fn_8007C440
    li r3, -0x2
    bl fn_8007F5B0
lbl_80080070:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80080084() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_80222BA8@ha
    mr r4, r3
    stw r0, 0x14(r1)
    addi r3, r5, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800800B0() {
    nofralloc
    li r0, 0x0
    stw r0, 0x0(r3)
    stw r4, 0x4(r3)
    sth r0, 0xa(r3)
    sth r0, 0x8(r3)
    blr
}

asm void fn_800800C8() {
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
    stw r31, 0x5c(r1)
    stw r30, 0x58(r1)
    stw r29, 0x54(r1)
    mr r30, r4
    mr r29, r6
    extsh. r0, r30
    bne lbl_80080128
    lwz r3, lbl_80277144(r13)
    lwz r4, lbl_80277140(r13)
    lwz r5, lbl_8027713C(r13)
    lwz r6, lbl_80277138(r13)
    bl GXSetScissor
    b lbl_80080264
lbl_80080128:
    lis r4, lbl_8024B1C0@ha
    lis r11, 0x4330
    addi r6, r4, lbl_8024B1C0@l
    extsh r3, r3
    lhz r4, 0x4(r6)
    extsh r0, r5
    lhz r10, 0xe(r6)
    xoris r7, r3, 0x8000
    lhz r9, 0x6(r6)
    xoris r0, r0, 0x8000
    lhz r8, 0x10(r6)
    la r3, lbl_80277144(r13)
    stw r4, 0xc(r1)
    la r4, lbl_80277140(r13)
    lfd f5, lbl_802792D8(r2)
    la r5, lbl_8027713C(r13)
    stw r11, 0x8(r1)
    la r6, lbl_80277138(r13)
    lfd f2, lbl_802792B8(r2)
    lfd f0, 0x8(r1)
    stw r10, 0x14(r1)
    fsubs f1, f0, f5
    stw r11, 0x10(r1)
    lfd f0, 0x10(r1)
    stw r9, 0x1c(r1)
    fsubs f0, f0, f5
    stw r11, 0x18(r1)
    lfd f3, 0x18(r1)
    fdivs f31, f1, f0
    stw r8, 0x24(r1)
    stw r11, 0x20(r1)
    lfd f1, 0x20(r1)
    stw r7, 0x2c(r1)
    stw r11, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f4, f3, f5
    fsubs f3, f1, f5
    stw r0, 0x34(r1)
    fsubs f1, f0, f2
    stw r11, 0x30(r1)
    fdivs f28, f4, f3
    lfd f0, 0x30(r1)
    fsubs f0, f0, f2
    fmuls f29, f1, f31
    fmuls f30, f0, f28
    bl GXGetScissor
    extsh r3, r29
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x38(r1)
    lfd f1, lbl_802792B8(r2)
    stw r3, 0x3c(r1)
    lfd f0, 0x38(r1)
    fsubs f0, f0, f1
    fmuls f0, f0, f28
    fsubs f1, f0, f30
    bl __cvt_fp2unsigned
    extsh r4, r30
    lis r0, 0x4330
    xoris r4, r4, 0x8000
    stw r0, 0x40(r1)
    lfd f1, lbl_802792B8(r2)
    mr r29, r3
    stw r4, 0x44(r1)
    lfd f0, 0x40(r1)
    fsubs f0, f0, f1
    fmuls f0, f0, f31
    fsubs f1, f0, f29
    bl __cvt_fp2unsigned
    fmr f1, f30
    mr r30, r3
    bl __cvt_fp2unsigned
    fmr f1, f29
    mr r31, r3
    bl __cvt_fp2unsigned
    mr r4, r31
    mr r5, r30
    mr r6, r29
    bl GXSetScissor
lbl_80080264:
    psq_l f31, 0x98(r1), 0, 0
    lfd f31, 0x90(r1)
    psq_l f30, 0x88(r1), 0, 0
    lfd f30, 0x80(r1)
    psq_l f29, 0x78(r1), 0, 0
    lfd f29, 0x70(r1)
    psq_l f28, 0x68(r1), 0, 0
    lfd f28, 0x60(r1)
    lwz r31, 0x5c(r1)
    lwz r30, 0x58(r1)
    lwz r0, 0xa4(r1)
    lwz r29, 0x54(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_800802A0() {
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
    stw r31, 0x4c(r1)
    lis r7, lbl_8024B1C0@ha
    lis r11, 0x4330
    addi r31, r7, lbl_8024B1C0@l
    extsh r7, r3
    lhz r12, 0x4(r31)
    extsh r5, r5
    lhz r10, 0xe(r31)
    extsh r3, r4
    lhz r9, 0x6(r31)
    extsh r0, r6
    lhz r8, 0x10(r31)
    xoris r6, r7, 0x8000
    stw r12, 0xc(r1)
    xoris r5, r5, 0x8000
    lfd f3, lbl_802792D8(r2)
    xoris r4, r3, 0x8000
    stw r11, 0x8(r1)
    xoris r3, r0, 0x8000
    lbz r0, 0x18(r31)
    lfd f0, 0x8(r1)
    stw r10, 0x14(r1)
    cmplwi r0, 0x0
    fsubs f1, f0, f3
    lfd f4, lbl_802792B8(r2)
    stw r11, 0x10(r1)
    lfd f0, 0x10(r1)
    stw r9, 0x1c(r1)
    fsubs f0, f0, f3
    stw r11, 0x18(r1)
    lfd f2, 0x18(r1)
    fdivs f5, f1, f0
    stw r8, 0x24(r1)
    stw r11, 0x20(r1)
    lfd f1, 0x20(r1)
    stw r6, 0x2c(r1)
    stw r11, 0x28(r1)
    lfd f0, 0x28(r1)
    fsubs f2, f2, f3
    fsubs f1, f1, f3
    stw r5, 0x34(r1)
    fsubs f3, f0, f4
    stw r11, 0x30(r1)
    fdivs f6, f2, f1
    lfd f1, 0x30(r1)
    stw r4, 0x3c(r1)
    stw r11, 0x38(r1)
    lfd f0, 0x38(r1)
    stw r3, 0x44(r1)
    stw r11, 0x40(r1)
    fsubs f2, f1, f4
    fsubs f1, f0, f4
    lfd f0, 0x40(r1)
    fmuls f30, f3, f5
    fmuls f31, f2, f6
    fsubs f0, f0, f4
    fmuls f1, f1, f5
    fmuls f0, f0, f6
    fsubs f29, f1, f30
    fsubs f28, f0, f31
    beq lbl_800803E4
    bl VIGetNextField
    fmr f1, f30
    lfs f5, lbl_802792C0(r2)
    fmr f2, f31
    lfs f6, lbl_80279300(r2)
    fmr f3, f29
    fmr f4, f28
    bl GXSetViewportJitter
    b lbl_80080400
lbl_800803E4:
    fmr f1, f30
    lfs f5, lbl_802792C0(r2)
    fmr f2, f31
    lfs f6, lbl_80279300(r2)
    fmr f3, f29
    fmr f4, f28
    bl GXSetViewport
lbl_80080400:
    psq_l f31, 0x88(r1), 0, 0
    lfd f31, 0x80(r1)
    psq_l f30, 0x78(r1), 0, 0
    lfd f30, 0x70(r1)
    psq_l f29, 0x68(r1), 0, 0
    lfd f29, 0x60(r1)
    psq_l f28, 0x58(r1), 0, 0
    lfd f28, 0x50(r1)
    lwz r0, 0x94(r1)
    lwz r31, 0x4c(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void fn_80080434() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    lwz r31, 0x28(r3)
    sth r4, 0x8(r1)
    mr r3, r31
    addi r4, r1, 0x8
    sth r5, 0xa(r1)
    sth r6, 0xc(r1)
    sth r7, 0xe(r1)
    bl HSD_CObjSetViewport
    mr r3, r31
    addi r4, r1, 0x8
    bl HSD_CObjSetScissor
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80080484() {
    nofralloc
    lwz r3, 0x2c(r3)
    lwz r0, 0x4(r3)
    cmpw r0, r4
    bnelr
    sth r5, 0x8(r3)
    sth r6, 0xa(r3)
    blr
}

asm void fn_800804A0() {
    nofralloc
    lwz r3, 0x2c(r3)
    lwz r0, 0x4(r3)
    cmpw r0, r4
    bnelr
    lwz r0, 0x0(r3)
    and r0, r0, r5
    stw r0, 0x0(r3)
    blr
}

asm void fn_800804C0() {
    nofralloc
    lwz r3, 0x2c(r3)
    lwz r0, 0x4(r3)
    cmpw r0, r4
    bnelr
    lwz r0, 0x0(r3)
    or r0, r0, r5
    stw r0, 0x0(r3)
    blr
}

asm void fn_800804E0() {
    nofralloc
    lwz r3, 0x2c(r3)
    lwz r0, 0x4(r3)
    cmpw r0, r4
    bnelr
    stw r5, 0x0(r3)
    blr
}

asm void fn_800804F8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, 0x1
    li r5, 0xff
    stw r0, 0x14(r1)
    subi r3, r3, 0x5000
    stw r31, 0xc(r1)
    mr r31, r4
    li r4, 0x28
    bl fn_801D7D88
    lis r4, fn_80080624@ha
    mr r5, r31
    addi r4, r4, fn_80080624@l
    mr r31, r3
    li r6, 0xf7
    bl fn_801D8520
    lis r4, fn_80087B3C@ha
    mr r3, r31
    addi r4, r4, fn_80087B3C@l
    li r5, 0x0
    bl GObj_CreateProcWithCallback
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80080560() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r4
    lwz r0, lbl_80277108(r13)
    cmplwi r0, 0x0
    bne lbl_80080608
    lis r3, 0x1
    li r4, 0x28
    subi r3, r3, 0x5000
    li r5, 0xff
    bl fn_801D7D88
    lis r4, lbl_80222BA8@ha
    mr r30, r3
    addi r0, r4, lbl_80222BA8@l
    li r4, 0x38
    mr r3, r0
    bl F_LoadMalloc
    mr r4, r31
    mr r31, r3
    bl fn_80083D88
    lis r4, fn_80083D30@ha
    mr r3, r30
    addi r5, r4, fn_80083D30@l
    mr r6, r31
    li r4, 0xe3
    bl fn_801D8F38
    lis r4, fn_80080740@ha
    mr r3, r30
    addi r4, r4, fn_80080740@l
    mr r5, r29
    li r6, 0xf7
    bl fn_801D8520
    lis r4, fn_80087B3C@ha
    mr r3, r30
    addi r4, r4, fn_80087B3C@l
    li r5, 0x0
    bl GObj_CreateProcWithCallback
lbl_80080608:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80080624() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x2
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    bne lbl_80080720
    lis r4, lbl_8022B168@ha
    lis r3, lbl_8020ADC4@ha
    addi r30, r4, lbl_8022B168@l
    li r28, 0x0
    addi r31, r3, lbl_8020ADC4@l
lbl_8008065C:
    lwz r29, 0xc(r30)
    mr r3, r31
    bl fn_80086910
    li r3, 0x0
    bl GXSetCurrentMtx
    b lbl_80080694
lbl_80080674:
    lwz r0, 0x4(r29)
    rlwinm. r0, r0, 0, 17, 17
    beq lbl_80080690
    bl HSD_CObjGetCurrent
    mr r4, r3
    mr r3, r29
    bl handle_tex_obj
lbl_80080690:
    lwz r29, 0x0(r29)
lbl_80080694:
    cmplwi r29, 0x0
    bne lbl_80080674
    addi r28, r28, 0x1
    addi r30, r30, 0x4
    cmplwi r28, 0x8
    blt lbl_8008065C
    li r3, -0x1
    bl HSD_StateInvalidate
    lwz r3, lbl_802770F0(r13)
    li r0, -0x91
    and r3, r3, r0
    rlwinm. r0, r3, 0, 26, 26
    stw r3, lbl_802770F0(r13)
    beq lbl_80080700
    li r3, 0x0
    li r4, 0x0
    li r5, 0x1
    li r6, 0x2
    li r7, 0x3
    bl GXSetTevSwapModeTable
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl GXSetTevSwapMode
    lwz r0, lbl_802770F0(r13)
    rlwinm r0, r0, 0, 27, 25
    stw r0, lbl_802770F0(r13)
lbl_80080700:
    lwz r0, lbl_802770F0(r13)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_80080720
    li r3, 0x0
    bl GXSetTevDirect
    lwz r0, lbl_802770F0(r13)
    rlwinm r0, r0, 0, 26, 24
    stw r0, lbl_802770F0(r13)
lbl_80080720:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80080740() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x2
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r29, r3
    bne lbl_800808F4
    lis r3, lbl_8020ADC4@ha
    lwz r31, 0x2c(r29)
    addi r3, r3, lbl_8020ADC4@l
    bl fn_80086910
    li r3, 0x0
    bl GXSetCurrentMtx
    lis r3, lbl_8022B168@ha
    li r30, 0x0
    addi r28, r3, lbl_8022B168@l
lbl_80080780:
    cmplwi r30, 0x5
    lwz r27, 0xc(r28)
    bne lbl_800807D4
    mr r3, r29
    li r4, 0x0
    bl fn_80080908
    mr r3, r29
    li r4, 0x0
    bl read_text_buffer
    lis r3, lbl_8020ADC4@ha
    addi r3, r3, lbl_8020ADC4@l
    bl fn_80086910
    b lbl_800807D4
lbl_800807B4:
    lwz r0, 0x4(r27)
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_800807D0
    bl HSD_CObjGetCurrent
    mr r4, r3
    mr r3, r27
    bl handle_tex_obj
lbl_800807D0:
    lwz r27, 0x0(r27)
lbl_800807D4:
    cmplwi r27, 0x0
    bne lbl_800807B4
    cmplwi r30, 0x7
    bne lbl_80080808
    lwz r0, 0x8(r31)
    clrrwi. r0, r0, 31
    beq lbl_80080808
    mr r3, r29
    li r4, 0x1
    bl read_text_buffer
    lis r3, lbl_8020ADC4@ha
    addi r3, r3, lbl_8020ADC4@l
    bl fn_80086910
lbl_80080808:
    cmplwi r30, 0x5
    bne lbl_80080830
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 28, 29
    bne lbl_80080854
    li r3, 0xa
    bl fn_80085B2C
    li r3, 0x9
    bl fn_80085B2C
    b lbl_80080854
lbl_80080830:
    cmplwi r30, 0x0
    bne lbl_80080854
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_80080854
    li r3, 0xa
    bl fn_80085B2C
    li r3, 0x9
    bl fn_80085B2C
lbl_80080854:
    addi r30, r30, 0x1
    addi r28, r28, 0x4
    cmplwi r30, 0x8
    blt lbl_80080780
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80080878
    li r3, 0xa
    bl fn_80085B2C
lbl_80080878:
    li r3, 0x9
    bl fn_80085B2C
    li r3, -0x1
    bl HSD_StateInvalidate
    lwz r3, lbl_802770F0(r13)
    li r0, -0x91
    and r3, r3, r0
    rlwinm. r0, r3, 0, 26, 26
    stw r3, lbl_802770F0(r13)
    beq lbl_800808D4
    li r3, 0x0
    li r4, 0x0
    li r5, 0x1
    li r6, 0x2
    li r7, 0x3
    bl GXSetTevSwapModeTable
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl GXSetTevSwapMode
    lwz r0, lbl_802770F0(r13)
    rlwinm r0, r0, 0, 27, 25
    stw r0, lbl_802770F0(r13)
lbl_800808D4:
    lwz r0, lbl_802770F0(r13)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_800808F4
    li r3, 0x0
    bl GXSetTevDirect
    lwz r0, lbl_802770F0(r13)
    rlwinm r0, r0, 0, 26, 24
    stw r0, lbl_802770F0(r13)
lbl_800808F4:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80080908() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r4
    lwz r31, 0x2c(r3)
    lwz r30, 0x28(r31)
    cmplwi r30, 0x0
    beq lbl_80080998
    cmpwi r29, 0x0
    bne lbl_80080998
    lwz r4, 0x4(r31)
    mr r3, r30
    bl DCFlushRange
    lwz r3, 0x24(r31)
    bl fn_80086910
    li r3, 0x0
    bl GXSetCurrentMtx
    lbz r3, 0x33(r31)
    bl fn_80083F98
    li r3, 0x16
    bl fn_80083F4C
    b lbl_8008098C
lbl_8008096C:
    bl HSD_CObjGetCurrent
    mr r6, r3
    mr r3, r31
    mr r4, r30
    mr r7, r29
    li r5, 0x0
    bl fn_800810A0
    mr r30, r3
lbl_8008098C:
    lbz r0, 0x0(r30)
    cmplwi r0, 0x0
    bne lbl_8008096C
lbl_80080998:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void read_text_buffer() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r4
    lwz r31, 0x2c(r3)
    lwz r30, 0x28(r31)
    cmplwi r30, 0x0
    beq lbl_80080A3C
    lwz r4, 0x4(r31)
    mr r3, r30
    bl DCFlushRange
    lwz r3, 0x24(r31)
    bl fn_80086910
    li r3, 0x0
    bl GXSetCurrentMtx
    lbz r3, 0x33(r31)
    bl fn_80083F98
    li r3, 0x16
    bl fn_80083F4C
    b lbl_80080A30
lbl_80080A10:
    bl HSD_CObjGetCurrent
    mr r6, r3
    mr r3, r31
    mr r4, r30
    mr r7, r29
    li r5, 0x0
    bl read_text_opcode
    mr r30, r3
lbl_80080A30:
    lbz r0, 0x0(r30)
    cmplwi r0, 0x0
    bne lbl_80080A10
lbl_80080A3C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80080A58() {
    nofralloc
    stwu r1, -0x60(r1)
    li r10, 0x0
    lfs f0, lbl_802792C0(r2)
    li r0, 0x1
    lwz r9, lbl_80277108(r13)
    addi r11, r1, 0x8
    fmr f2, f0
    stw r10, 0x8(r1)
    stw r10, 0xc(r1)
    stw r6, 0x10(r1)
    stfs f0, 0x20(r1)
    stfs f0, 0x1c(r1)
    stfs f0, 0x18(r1)
    stfs f0, 0x14(r1)
    stw r10, 0x24(r1)
    stw r10, 0x28(r1)
    stw r10, 0x2c(r1)
    stw r10, 0x30(r1)
    stw r10, 0x34(r1)
    stb r4, 0x38(r1)
    stb r5, 0x39(r1)
    stb r10, 0x3a(r1)
    stb r7, 0x3b(r1)
    stw r11, lbl_80277108(r13)
    b lbl_80080D1C
lbl_80080ABC:
    lfs f1, 0x14(r1)
    fcmpo cr0, f0, f1
    bge lbl_80080ACC
    fmr f0, f1
lbl_80080ACC:
    clrlwi r4, r7, 24
    cmplwi r4, 0xa5
    bne lbl_80080ADC
    li r7, 0x7f
lbl_80080ADC:
    clrlwi r6, r7, 24
    cmplwi r6, 0x80
    bge lbl_80080D34
    cmpwi r6, 0xd
    beq lbl_80080B0C
    bge lbl_80080B00
    cmpwi r6, 0xa
    beq lbl_80080B0C
    b lbl_80080B58
lbl_80080B00:
    cmpwi r6, 0x20
    beq lbl_80080C7C
    b lbl_80080B58
lbl_80080B0C:
    lbz r4, 0x39(r1)
    lis r0, 0x4330
    lfs f5, 0x1c(r1)
    extsb r4, r4
    stw r0, 0x40(r1)
    xoris r0, r4, 0x8000
    lfd f3, lbl_802792B8(r2)
    stw r0, 0x44(r1)
    lfs f4, 0x18(r1)
    lfd f1, 0x40(r1)
    stfs f5, 0x14(r1)
    fsubs f1, f1, f3
    fadds f1, f4, f1
    fcmpo cr0, f2, f1
    stfs f1, 0x18(r1)
    bge lbl_80080B50
    fmr f2, f1
lbl_80080B50:
    li r0, 0x0
    b lbl_80080D18
lbl_80080B58:
    lis r5, lbl_8020ACE4@ha
    clrlwi r4, r7, 24
    slwi r6, r6, 1
    addi r5, r5, lbl_8020ACE4@l
    cmplwi r4, 0x20
    add r4, r5, r6
    lhz r4, -0x40(r4)
    ble lbl_80080BDC
    lwz r5, 0x10(r1)
    clrlwi. r5, r5, 31
    beq lbl_80080BDC
    lbz r6, 0x3b(r1)
    lis r5, lbl_8022B150@ha
    addi r5, r5, lbl_8022B150@l
    slwi r6, r6, 2
    add r5, r5, r6
    lwz r10, 0x10(r5)
    cmplwi r10, 0x0
    beq lbl_80080BDC
    lbz r7, 0x38(r1)
    lis r6, 0x4330
    stw r6, 0x40(r1)
    rlwinm r5, r4, 27, 21, 28
    extsb r6, r7
    lfd f5, lbl_802792B8(r2)
    xoris r6, r6, 0x8000
    lfsx f3, r10, r5
    stw r6, 0x44(r1)
    lfs f1, 0x14(r1)
    lfd f4, 0x40(r1)
    fsubs f4, f4, f5
    fnmsubs f1, f4, f3, f1
    stfs f1, 0x14(r1)
lbl_80080BDC:
    lwz r5, 0x10(r1)
    clrlwi. r5, r5, 31
    beq lbl_80080C48
    lbz r6, 0x3b(r1)
    lis r5, lbl_8022B150@ha
    addi r5, r5, lbl_8022B150@l
    slwi r6, r6, 2
    add r5, r5, r6
    lwz r7, 0x10(r5)
    cmplwi r7, 0x0
    beq lbl_80080C48
    lbz r6, 0x38(r1)
    lis r5, 0x4330
    stw r5, 0x40(r1)
    rlwinm r4, r4, 27, 21, 28
    extsb r5, r6
    lfd f5, lbl_802792B8(r2)
    xoris r5, r5, 0x8000
    addi r4, r4, 0x4
    stw r5, 0x44(r1)
    lfsx f3, r7, r4
    lfd f4, 0x40(r1)
    lfs f1, 0x14(r1)
    fsubs f4, f4, f5
    fmadds f1, f4, f3, f1
    stfs f1, 0x14(r1)
    b lbl_80080D18
lbl_80080C48:
    lbz r5, 0x38(r1)
    lis r4, 0x4330
    stw r4, 0x40(r1)
    extsb r4, r5
    lfd f3, lbl_802792B8(r2)
    xoris r4, r4, 0x8000
    lfs f4, 0x14(r1)
    stw r4, 0x44(r1)
    lfd f1, 0x40(r1)
    fsubs f1, f1, f3
    fadds f1, f4, f1
    stfs f1, 0x14(r1)
    b lbl_80080D18
lbl_80080C7C:
    lwz r4, 0x10(r1)
    clrlwi. r4, r4, 31
    beq lbl_80080CE8
    lbz r5, 0x38(r1)
    lis r4, 0x4330
    stw r4, 0x40(r1)
    extsb r5, r5
    lfd f3, lbl_802792B8(r2)
    xoris r5, r5, 0x8000
    lfs f4, lbl_802792D0(r2)
    stw r5, 0x44(r1)
    lfs f5, 0x14(r1)
    lfd f1, 0x40(r1)
    stw r4, 0x50(r1)
    fsubs f1, f1, f3
    fmuls f1, f4, f1
    fctiwz f1, f1
    stfd f1, 0x48(r1)
    lwz r4, 0x4c(r1)
    extsh r4, r4
    xoris r4, r4, 0x8000
    stw r4, 0x54(r1)
    lfd f1, 0x50(r1)
    fsubs f1, f1, f3
    fadds f1, f5, f1
    stfs f1, 0x14(r1)
    b lbl_80080D18
lbl_80080CE8:
    lbz r5, 0x38(r1)
    lis r4, 0x4330
    stw r4, 0x50(r1)
    extsb r4, r5
    lfd f3, lbl_802792B8(r2)
    xoris r4, r4, 0x8000
    lfs f4, 0x14(r1)
    stw r4, 0x54(r1)
    lfd f1, 0x50(r1)
    fsubs f1, f1, f3
    fadds f1, f4, f1
    stfs f1, 0x14(r1)
lbl_80080D18:
    addi r3, r3, 0x1
lbl_80080D1C:
    lbz r4, 0x0(r3)
    cmplwi r4, 0x0
    mr r7, r4
    beq lbl_80080D34
    cmpwi r0, 0x0
    bne lbl_80080ABC
lbl_80080D34:
    lfs f1, 0x14(r1)
    fcmpo cr0, f0, f1
    bge lbl_80080D44
    fmr f0, f1
lbl_80080D44:
    lfs f1, lbl_802792CC(r2)
    stw r9, lbl_80277108(r13)
    fsubs f3, f1, f0
    lfs f1, lbl_802792D0(r2)
    stfs f0, 0x0(r8)
    fmuls f1, f3, f1
    stfs f2, 0x4(r8)
    addi r1, r1, 0x60
    blr
}

asm void fn_80080D68() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stw r31, 0x6c(r1)
    stw r30, 0x68(r1)
    stw r29, 0x64(r1)
    mr r29, r4
    addi r4, r1, 0x10
    stw r28, 0x60(r1)
    mr r28, r3
    mr r3, r5
    bl HSD_CObjGetViewingMtx
    li r31, 0x1
    b lbl_80081074
lbl_80080DA0:
    cmplwi r30, 0xa5
    bne lbl_80080DAC
    li r30, 0x7f
lbl_80080DAC:
    clrlwi r0, r30, 24
    cmplwi r0, 0x80
    bge lbl_80081080
    lwz r6, 0x8(r28)
    rlwinm. r0, r6, 0, 30, 30
    beq lbl_80080DEC
    clrlwi. r0, r31, 24
    beq lbl_80080DEC
    lbz r4, 0x30(r28)
    mr r3, r29
    lbz r5, 0x31(r28)
    addi r8, r1, 0x8
    lbz r7, 0x33(r28)
    bl fn_80080A58
    stfs f1, 0xc(r28)
    li r31, 0x0
lbl_80080DEC:
    clrlwi r4, r30, 24
    cmpwi r4, 0xd
    beq lbl_80080E14
    bge lbl_80080E08
    cmpwi r4, 0xa
    beq lbl_80080E14
    b lbl_80080E54
lbl_80080E08:
    cmpwi r4, 0x20
    beq lbl_80080FD4
    b lbl_80080E54
lbl_80080E14:
    lfs f0, 0x14(r28)
    lis r0, 0x4330
    stw r0, 0x40(r1)
    li r31, 0x1
    lfd f1, lbl_802792B8(r2)
    stfs f0, 0xc(r28)
    lbz r0, 0x31(r28)
    lfs f2, 0x10(r28)
    extsb r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x44(r1)
    lfd f0, 0x40(r1)
    fsubs f0, f0, f1
    fadds f0, f2, f0
    stfs f0, 0x10(r28)
    b lbl_80081070
lbl_80080E54:
    lis r3, lbl_8020ACE4@ha
    clrlwi r0, r30, 24
    slwi r4, r4, 1
    addi r3, r3, lbl_8020ACE4@l
    cmplwi r0, 0x20
    add r3, r3, r4
    lhz r30, -0x40(r3)
    ble lbl_80080F34
    clrlwi r3, r30, 24
    bl fn_80084004
    lwz r0, 0x8(r28)
    clrlwi. r0, r0, 31
    beq lbl_80080EE0
    lbz r4, 0x33(r28)
    lis r3, lbl_8022B150@ha
    addi r0, r3, lbl_8022B150@l
    slwi r3, r4, 2
    add r3, r0, r3
    lwz r5, 0x10(r3)
    cmplwi r5, 0x0
    beq lbl_80080EE0
    lbz r4, 0x30(r28)
    lis r3, 0x4330
    stw r3, 0x40(r1)
    rlwinm r0, r30, 27, 21, 28
    extsb r3, r4
    lfd f3, lbl_802792B8(r2)
    xoris r3, r3, 0x8000
    lfsx f1, r5, r0
    stw r3, 0x44(r1)
    lfs f0, 0xc(r28)
    lfd f2, 0x40(r1)
    fsubs f2, f2, f3
    fnmsubs f0, f2, f1, f0
    stfs f0, 0xc(r28)
lbl_80080EE0:
    lfs f0, 0xc(r28)
    lis r0, 0x4330
    stw r0, 0x40(r1)
    addi r3, r1, 0x10
    lfd f2, lbl_802792B8(r2)
    li r4, 0x0
    stfs f0, 0x1c(r1)
    lfs f0, lbl_802792E0(r2)
    lfs f1, 0x10(r28)
    stfs f1, 0x2c(r1)
    lbz r0, 0x32(r28)
    extsb r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x44(r1)
    lfd f1, 0x40(r1)
    fsubs f1, f1, f2
    fsubs f0, f1, f0
    stfs f0, 0x3c(r1)
    bl GXLoadPosMtxImm
    lwz r3, 0x20(r28)
    bl fn_80083E70
lbl_80080F34:
    lwz r0, 0x8(r28)
    clrlwi. r0, r0, 31
    beq lbl_80080FA0
    lbz r4, 0x33(r28)
    lis r3, lbl_8022B150@ha
    addi r0, r3, lbl_8022B150@l
    slwi r3, r4, 2
    add r3, r0, r3
    lwz r5, 0x10(r3)
    cmplwi r5, 0x0
    beq lbl_80080FA0
    lbz r4, 0x30(r28)
    lis r0, 0x4330
    stw r0, 0x40(r1)
    rlwinm r3, r30, 27, 21, 28
    extsb r0, r4
    lfd f3, lbl_802792B8(r2)
    xoris r4, r0, 0x8000
    lfs f0, 0xc(r28)
    stw r4, 0x44(r1)
    addi r0, r3, 0x4
    lfsx f1, r5, r0
    lfd f2, 0x40(r1)
    fsubs f2, f2, f3
    fmadds f0, f2, f1, f0
    stfs f0, 0xc(r28)
    b lbl_80081070
lbl_80080FA0:
    lbz r3, 0x30(r28)
    lis r0, 0x4330
    stw r0, 0x40(r1)
    extsb r0, r3
    lfd f1, lbl_802792B8(r2)
    xoris r0, r0, 0x8000
    lfs f2, 0xc(r28)
    stw r0, 0x44(r1)
    lfd f0, 0x40(r1)
    fsubs f0, f0, f1
    fadds f0, f2, f0
    stfs f0, 0xc(r28)
    b lbl_80081070
lbl_80080FD4:
    lwz r0, 0x8(r28)
    clrlwi. r0, r0, 31
    beq lbl_80081040
    lbz r3, 0x30(r28)
    lis r0, 0x4330
    stw r0, 0x40(r1)
    extsb r3, r3
    lfd f1, lbl_802792B8(r2)
    xoris r3, r3, 0x8000
    lfs f2, lbl_802792D0(r2)
    stw r3, 0x44(r1)
    lfs f3, 0xc(r28)
    lfd f0, 0x40(r1)
    stw r0, 0x50(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x48(r1)
    lwz r0, 0x4c(r1)
    extsh r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x54(r1)
    lfd f0, 0x50(r1)
    fsubs f0, f0, f1
    fadds f0, f3, f0
    stfs f0, 0xc(r28)
    b lbl_80081070
lbl_80081040:
    lbz r3, 0x30(r28)
    lis r0, 0x4330
    stw r0, 0x50(r1)
    extsb r0, r3
    lfd f1, lbl_802792B8(r2)
    xoris r0, r0, 0x8000
    lfs f2, 0xc(r28)
    stw r0, 0x54(r1)
    lfd f0, 0x50(r1)
    fsubs f0, f0, f1
    fadds f0, f2, f0
    stfs f0, 0xc(r28)
lbl_80081070:
    addi r29, r29, 0x1
lbl_80081074:
    lbz r30, 0x0(r29)
    cmplwi r30, 0x0
    bne lbl_80080DA0
lbl_80081080:
    lwz r0, 0x74(r1)
    lwz r31, 0x6c(r1)
    lwz r30, 0x68(r1)
    lwz r29, 0x64(r1)
    lwz r28, 0x60(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void fn_800810A0() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    clrlwi r0, r5, 24
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    stw r28, 0x10(r1)
    lbz r4, 0x0(r4)
    add r0, r4, r0
    cmpwi r0, 0x91
    beq lbl_80081264
    bge lbl_80081160
    cmpwi r0, 0x87
    beq lbl_80081214
    bge lbl_80081124
    cmpwi r0, 0x82
    beq lbl_800811E4
    bge lbl_8008110C
    cmpwi r0, 0x0
    beq lbl_800814CC
    blt lbl_800814C8
    cmpwi r0, 0x81
    bge lbl_800811DC
    b lbl_800814C8
lbl_8008110C:
    cmpwi r0, 0x85
    beq lbl_80081204
    bge lbl_8008120C
    cmpwi r0, 0x84
    bge lbl_800811FC
    b lbl_800811F4
lbl_80081124:
    cmpwi r0, 0x8c
    beq lbl_8008123C
    bge lbl_80081148
    cmpwi r0, 0x8a
    beq lbl_8008122C
    bge lbl_80081234
    cmpwi r0, 0x89
    bge lbl_80081224
    b lbl_8008121C
lbl_80081148:
    cmpwi r0, 0x8f
    beq lbl_80081254
    bge lbl_8008125C
    cmpwi r0, 0x8e
    bge lbl_8008124C
    b lbl_80081244
lbl_80081160:
    cmpwi r0, 0x9b
    beq lbl_80081304
    bge lbl_800811A8
    cmpwi r0, 0x96
    beq lbl_8008128C
    bge lbl_80081190
    cmpwi r0, 0x94
    beq lbl_8008127C
    bge lbl_80081284
    cmpwi r0, 0x93
    bge lbl_80081274
    b lbl_8008126C
lbl_80081190:
    cmpwi r0, 0x99
    beq lbl_800812A4
    bge lbl_800812FC
    cmpwi r0, 0x98
    bge lbl_8008129C
    b lbl_80081294
lbl_800811A8:
    cmpwi r0, 0xa0
    beq lbl_80081338
    bge lbl_800811CC
    cmpwi r0, 0x9e
    beq lbl_80081328
    bge lbl_80081330
    cmpwi r0, 0x9d
    bge lbl_80081314
    b lbl_8008130C
lbl_800811CC:
    cmpwi r0, 0xa2
    beq lbl_800814A8
    bge lbl_800814C8
    b lbl_800814A0
lbl_800811DC:
    addi r30, r30, 0x5
    b lbl_800814CC
lbl_800811E4:
    lbz r0, 0x1(r30)
    add r30, r0, r30
    addi r30, r30, 0x3
    b lbl_800814CC
lbl_800811F4:
    addi r30, r30, 0x4
    b lbl_800814CC
lbl_800811FC:
    addi r30, r30, 0x3
    b lbl_800814CC
lbl_80081204:
    addi r30, r30, 0x2
    b lbl_800814CC
lbl_8008120C:
    addi r30, r30, 0xe
    b lbl_800814CC
lbl_80081214:
    addi r30, r30, 0x5
    b lbl_800814CC
lbl_8008121C:
    addi r30, r30, 0x4
    b lbl_800814CC
lbl_80081224:
    addi r30, r30, 0x2
    b lbl_800814CC
lbl_8008122C:
    addi r30, r30, 0x2
    b lbl_800814CC
lbl_80081234:
    addi r30, r30, 0x5
    b lbl_800814CC
lbl_8008123C:
    addi r30, r30, 0x2
    b lbl_800814CC
lbl_80081244:
    addi r30, r30, 0x2
    b lbl_800814CC
lbl_8008124C:
    addi r30, r30, 0x2
    b lbl_800814CC
lbl_80081254:
    addi r30, r30, 0x5
    b lbl_800814CC
lbl_8008125C:
    addi r30, r30, 0x5
    b lbl_800814CC
lbl_80081264:
    addi r30, r30, 0x5
    b lbl_800814CC
lbl_8008126C:
    addi r30, r30, 0x4
    b lbl_800814CC
lbl_80081274:
    addi r30, r30, 0x9
    b lbl_800814CC
lbl_8008127C:
    addi r30, r30, 0x9
    b lbl_800814CC
lbl_80081284:
    addi r30, r30, 0x9
    b lbl_800814CC
lbl_8008128C:
    addi r30, r30, 0x9
    b lbl_800814CC
lbl_80081294:
    addi r30, r30, 0x9
    b lbl_800814CC
lbl_8008129C:
    addi r30, r30, 0x9
    b lbl_800814CC
lbl_800812A4:
    addi r3, r30, 0x7
    li r4, 0x2
    bl read_bytes
    extsh r31, r3
    addi r3, r30, 0x5
    li r4, 0x2
    bl read_bytes
    extsh r29, r3
    addi r3, r30, 0x3
    li r4, 0x2
    bl read_bytes
    extsh r28, r3
    addi r3, r30, 0x1
    li r4, 0x2
    bl read_bytes
    extsh r3, r3
    mr r4, r28
    mr r5, r29
    mr r6, r31
    bl fn_800800C8
    addi r30, r30, 0x9
    b lbl_800814CC
lbl_800812FC:
    addi r30, r30, 0x19
    b lbl_800814CC
lbl_80081304:
    addi r30, r30, 0x1
    b lbl_800814CC
lbl_8008130C:
    addi r30, r30, 0x12
    b lbl_800814CC
lbl_80081314:
    addi r3, r30, 0x1
    bl strlen
    add r30, r3, r30
    addi r30, r30, 0x2
    b lbl_800814CC
lbl_80081328:
    addi r30, r30, 0x3
    b lbl_800814CC
lbl_80081330:
    addi r30, r30, 0x3
    b lbl_800814CC
lbl_80081338:
    li r3, 0x34
    li r4, 0x1
    bl fn_8008515C
    li r0, 0x0
    mr r31, r3
    stw r0, 0x0(r3)
    addi r3, r30, 0x1
    lfs f1, lbl_80279300(r2)
    li r4, 0x2
    stb r0, 0x8(r31)
    lfs f0, lbl_802792C0(r2)
    stb r0, 0x9(r31)
    sth r0, 0xe(r31)
    stw r0, 0x1c(r31)
    stfs f1, 0x24(r31)
    stfs f0, 0x28(r31)
    stfs f0, 0x2c(r31)
    stfs f0, 0x30(r31)
    bl read_bytes
    clrlwi r4, r3, 16
    mr r3, r31
    bl set_tex_id
    lbz r0, lbl_802770F8(r13)
    mr r3, r31
    extsb r0, r0
    ori r4, r0, 0x900
    bl fn_80084F8C
    addi r3, r30, 0x5
    li r4, 0x2
    bl read_bytes
    extsh r28, r3
    addi r3, r30, 0x3
    li r4, 0x2
    bl read_bytes
    extsh r4, r3
    mr r3, r31
    mr r5, r28
    bl fn_80084F48
    addi r3, r30, 0x7
    li r4, 0x4
    bl read_bytes
    mr r4, r3
    mr r3, r31
    bl _set_rgba
    addi r3, r30, 0xd
    li r4, 0x2
    bl read_bytes
    extsh r28, r3
    addi r3, r30, 0xb
    li r4, 0x2
    bl read_bytes
    extsh r4, r3
    mr r3, r31
    mr r5, r28
    bl _set_tex_stretch
    lbz r4, 0xf(r30)
    mr r3, r31
    lbz r5, 0x10(r30)
    lbz r6, 0x11(r30)
    bl fn_80084FAC
    addi r3, r30, 0x12
    li r4, 0x2
    bl read_bytes
    lis r0, 0x4330
    stw r3, 0xc(r1)
    lfd f2, lbl_802792D8(r2)
    mr r3, r31
    stw r0, 0x8(r1)
    li r4, 0x7a
    lfs f0, lbl_8027930C(r2)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f1, f0, f1
    bl fn_80084E64
    lis r3, lbl_8020ADC4@ha
    addi r3, r3, lbl_8020ADC4@l
    bl fn_80086910
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_80081488
    bl HSD_CObjGetCurrent
    mr r4, r3
    mr r3, r31
    bl handle_tex_obj
lbl_80081488:
    lwz r3, 0x24(r29)
    bl fn_80086910
    lbz r3, 0x33(r29)
    bl fn_80083F98
    addi r30, r30, 0x14
    b lbl_800814CC
lbl_800814A0:
    addi r30, r30, 0x14
    b lbl_800814CC
lbl_800814A8:
    mr r4, r7
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_800814C0
    lbz r0, 0x1(r30)
    stb r0, lbl_802770F8(r13)
lbl_800814C0:
    addi r30, r30, 0x2
    b lbl_800814CC
lbl_800814C8:
    addi r30, r30, 0x1
lbl_800814CC:
    lwz r0, 0x24(r1)
    mr r3, r30
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void read_text_opcode() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stmw r25, 0x34(r1)
    mr r30, r3
    mr r31, r4
    mr r27, r5
    mr r28, r6
    mr r29, r7
    lwz r3, 0x8(r3)
    rlwinm. r0, r3, 0, 26, 27
    beq lbl_8008154C
    lwz r0, lbl_8027710C(r13)
    rlwinm. r0, r0, 0, 26, 27
    bne lbl_8008154C
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_80081540
    li r3, 0x0
    bl fn_8007B890
    b lbl_80081548
lbl_80081540:
    li r3, 0x1
    bl fn_8007B890
lbl_80081548:
    bl fn_8007B88C
lbl_8008154C:
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_8008158C
    lwz r0, lbl_8027710C(r13)
    rlwinm. r0, r0, 0, 26, 27
    beq lbl_8008158C
    bl fn_8007B80C
    cmpwi r3, 0x0
    beq lbl_80081580
    lwz r0, 0x8(r30)
    rlwinm r0, r0, 0, 25, 23
    stw r0, 0x8(r30)
    b lbl_8008158C
lbl_80081580:
    lwz r0, 0x8(r30)
    rlwinm r0, r0, 0, 28, 23
    stw r0, 0x8(r30)
lbl_8008158C:
    lbz r3, 0x0(r31)
    clrlwi r0, r27, 24
    add r0, r3, r0
    cmpwi r0, 0x91
    beq lbl_80081A48
    bge lbl_80081628
    cmpwi r0, 0x87
    beq lbl_80081838
    bge lbl_800815EC
    cmpwi r0, 0x82
    beq lbl_80081708
    bge lbl_800815D4
    cmpwi r0, 0x0
    beq lbl_800822C8
    blt lbl_800822C4
    cmpwi r0, 0x81
    bge lbl_800816A4
    b lbl_800822C4
lbl_800815D4:
    cmpwi r0, 0x85
    beq lbl_800817C4
    bge lbl_800817EC
    cmpwi r0, 0x84
    bge lbl_80081794
    b lbl_8008175C
lbl_800815EC:
    cmpwi r0, 0x8c
    beq lbl_8008195C
    bge lbl_80081610
    cmpwi r0, 0x8a
    beq lbl_800818B4
    bge lbl_800818D8
    cmpwi r0, 0x89
    bge lbl_80081890
    b lbl_80081864
lbl_80081610:
    cmpwi r0, 0x8f
    beq lbl_80081A18
    bge lbl_80081A30
    cmpwi r0, 0x8e
    bge lbl_800819F4
    b lbl_800819A8
lbl_80081628:
    cmpwi r0, 0x9b
    beq lbl_80081EC0
    bge lbl_80081670
    cmpwi r0, 0x96
    beq lbl_80081C54
    bge lbl_80081658
    cmpwi r0, 0x94
    beq lbl_80081B60
    bge lbl_80081BE4
    cmpwi r0, 0x93
    bge lbl_80081A94
    b lbl_80081A60
lbl_80081658:
    cmpwi r0, 0x99
    beq lbl_80081D8C
    bge lbl_80081DE4
    cmpwi r0, 0x98
    bge lbl_80081D34
    b lbl_80081CC4
lbl_80081670:
    cmpwi r0, 0xa0
    beq lbl_80082140
    bge lbl_80081694
    cmpwi r0, 0x9e
    beq lbl_800820A8
    bge lbl_800820F4
    cmpwi r0, 0x9d
    bge lbl_80082094
    b lbl_80081F58
lbl_80081694:
    cmpwi r0, 0xa2
    beq lbl_800822BC
    bge lbl_800822C4
    b lbl_80082148
lbl_800816A4:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_80081700
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 26, 27
    beq lbl_800816E4
    addi r3, r31, 0x1
    li r4, 0x4
    bl read_bytes
    mr r4, r3
    mr r3, r30
    mr r5, r28
    bl fn_8007AF1C
    b lbl_80081700
lbl_800816E4:
    addi r3, r31, 0x1
    li r4, 0x4
    bl read_bytes
    mr r4, r3
    mr r3, r30
    mr r5, r28
    bl fn_80080D68
lbl_80081700:
    addi r31, r31, 0x5
    b lbl_800822C8
lbl_80081708:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_8008174C
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 26, 27
    beq lbl_8008173C
    mr r3, r30
    mr r5, r28
    addi r4, r31, 0x2
    bl fn_8007AF1C
    b lbl_8008174C
lbl_8008173C:
    mr r3, r30
    mr r5, r28
    addi r4, r31, 0x2
    bl fn_80080D68
lbl_8008174C:
    lbz r0, 0x1(r31)
    add r31, r0, r31
    addi r31, r31, 0x3
    b lbl_800822C8
lbl_8008175C:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_8008178C
    lbz r3, 0x1(r31)
    lbz r4, 0x2(r31)
    lbz r0, 0x3(r31)
    extsb r3, r3
    extsb r4, r4
    extsb r5, r0
    bl fn_80084280
lbl_8008178C:
    addi r31, r31, 0x4
    b lbl_800822C8
lbl_80081794:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_800817BC
    lbz r3, 0x1(r31)
    lbz r0, 0x2(r31)
    extsb r3, r3
    extsb r4, r0
    bl fn_8008422C
lbl_800817BC:
    addi r31, r31, 0x3
    b lbl_800822C8
lbl_800817C4:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_800817E4
    lbz r0, 0x1(r31)
    extsb r3, r0
    bl fn_80084218
lbl_800817E4:
    addi r31, r31, 0x2
    b lbl_800822C8
lbl_800817EC:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_80081830
    addi r3, r31, 0xa
    li r4, 0x4
    bl read_bytes
    mr r26, r3
    addi r3, r31, 0x2
    li r4, 0x4
    bl read_bytes
    mr r4, r3
    lbz r3, 0x1(r31)
    lbz r5, 0x6(r31)
    mr r6, r26
    bl fn_800843B0
lbl_80081830:
    addi r31, r31, 0xe
    b lbl_800822C8
lbl_80081838:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_8008185C
    addi r3, r31, 0x1
    li r4, 0x4
    bl read_bytes
    bl fn_800841F8
lbl_8008185C:
    addi r31, r31, 0x5
    b lbl_800822C8
lbl_80081864:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_80081888
    lbz r3, 0x1(r31)
    lbz r4, 0x2(r31)
    lbz r5, 0x3(r31)
    bl fn_800841C4
lbl_80081888:
    addi r31, r31, 0x4
    b lbl_800822C8
lbl_80081890:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_800818AC
    lbz r3, 0x1(r31)
    bl fn_8008419C
lbl_800818AC:
    addi r31, r31, 0x2
    b lbl_800822C8
lbl_800818B4:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_800818D0
    lbz r3, 0x1(r31)
    bl fn_80083F98
lbl_800818D0:
    addi r31, r31, 0x2
    b lbl_800822C8
lbl_800818D8:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_80081954
    addi r3, r31, 0x1
    li r4, 0x2
    bl read_bytes
    extsh r3, r3
    lis r0, 0x4330
    xoris r4, r3, 0x8000
    stw r0, 0x18(r1)
    lfd f1, lbl_802792B8(r2)
    addi r3, r31, 0x3
    stw r4, 0x1c(r1)
    li r4, 0x2
    lfd f0, 0x18(r1)
    fsubs f0, f0, f1
    stfs f0, 0xc(r30)
    stfs f0, 0x14(r30)
    bl read_bytes
    extsh r3, r3
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x20(r1)
    lfd f1, lbl_802792B8(r2)
    stw r3, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    stfs f0, 0x10(r30)
    stfs f0, 0x18(r30)
lbl_80081954:
    addi r31, r31, 0x5
    b lbl_800822C8
lbl_8008195C:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_800819A0
    lbz r3, 0x1(r31)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    extsb r0, r3
    lfd f1, lbl_802792B8(r2)
    xoris r0, r0, 0x8000
    lfs f2, 0xc(r30)
    stw r0, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    fadds f0, f2, f0
    stfs f0, 0xc(r30)
lbl_800819A0:
    addi r31, r31, 0x2
    b lbl_800822C8
lbl_800819A8:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_800819EC
    lbz r3, 0x1(r31)
    lis r0, 0x4330
    stw r0, 0x20(r1)
    extsb r0, r3
    lfd f1, lbl_802792B8(r2)
    xoris r0, r0, 0x8000
    lfs f2, 0x10(r30)
    stw r0, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    fadds f0, f2, f0
    stfs f0, 0x10(r30)
lbl_800819EC:
    addi r31, r31, 0x2
    b lbl_800822C8
lbl_800819F4:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_80081A10
    lbz r3, 0x1(r31)
    bl fn_80083F4C
lbl_80081A10:
    addi r31, r31, 0x2
    b lbl_800822C8
lbl_80081A18:
    addi r3, r31, 0x1
    li r4, 0x4
    bl read_bytes
    bl fn_80084358
    addi r31, r31, 0x5
    b lbl_800822C8
lbl_80081A30:
    addi r3, r31, 0x1
    li r4, 0x4
    bl read_bytes
    bl fn_800842F8
    addi r31, r31, 0x5
    b lbl_800822C8
lbl_80081A48:
    addi r3, r31, 0x1
    li r4, 0x4
    bl read_bytes
    bl fn_800842DC
    addi r31, r31, 0x5
    b lbl_800822C8
lbl_80081A60:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_80081A8C
    lbz r3, 0x1(r31)
    lbz r4, 0x2(r31)
    lbz r5, 0x3(r31)
    bl fn_80083F74
    lbz r3, 0x33(r30)
    bl fn_80083F98
lbl_80081A8C:
    addi r31, r31, 0x4
    b lbl_800822C8
lbl_80081A94:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_80081B58
    lis r3, lbl_8020ADB4@ha
    li r29, 0x0
    addi r30, r3, lbl_8020ADB4@l
lbl_80081AB4:
    lwz r3, 0x0(r30)
    cmplwi r3, 0x0
    beq lbl_80081B48
    lwz r25, 0x2c(r3)
    addi r3, r31, 0x7
    li r4, 0x2
    bl read_bytes
    lha r0, 0xa(r25)
    extsh r5, r3
    addi r3, r31, 0x5
    li r4, 0x2
    add r0, r0, r5
    extsh r26, r0
    bl read_bytes
    lha r0, 0xa(r25)
    extsh r5, r3
    addi r3, r31, 0x3
    li r4, 0x2
    add r0, r0, r5
    extsh r28, r0
    bl read_bytes
    lha r0, 0x8(r25)
    extsh r5, r3
    addi r3, r31, 0x1
    li r4, 0x2
    add r0, r0, r5
    extsh r27, r0
    bl read_bytes
    lha r0, 0x8(r25)
    extsh r4, r3
    lwz r3, 0x0(r30)
    mr r5, r27
    add r0, r0, r4
    mr r6, r28
    extsh r4, r0
    mr r7, r26
    bl fn_80080434
lbl_80081B48:
    addi r29, r29, 0x1
    addi r30, r30, 0x4
    cmpwi r29, 0x4
    blt lbl_80081AB4
lbl_80081B58:
    addi r31, r31, 0x9
    b lbl_800822C8
lbl_80081B60:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_80081BDC
    lis r3, lbl_8020ADB4@ha
    li r26, 0x0
    addi r25, r3, lbl_8020ADB4@l
lbl_80081B80:
    lwz r0, 0x0(r25)
    cmplwi r0, 0x0
    beq lbl_80081BCC
    addi r3, r31, 0x7
    li r4, 0x2
    bl read_bytes
    extsh r28, r3
    addi r3, r31, 0x5
    li r4, 0x2
    bl read_bytes
    extsh r27, r3
    addi r3, r31, 0x1
    li r4, 0x4
    bl read_bytes
    mr r4, r3
    lwz r3, 0x0(r25)
    mr r5, r27
    mr r6, r28
    bl fn_80080484
lbl_80081BCC:
    addi r26, r26, 0x1
    addi r25, r25, 0x4
    cmpwi r26, 0x4
    blt lbl_80081B80
lbl_80081BDC:
    addi r31, r31, 0x9
    b lbl_800822C8
lbl_80081BE4:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_80081C4C
    lis r3, lbl_8020ADB4@ha
    li r26, 0x0
    addi r25, r3, lbl_8020ADB4@l
lbl_80081C04:
    lwz r0, 0x0(r25)
    cmplwi r0, 0x0
    beq lbl_80081C3C
    addi r3, r31, 0x5
    li r4, 0x4
    bl read_bytes
    mr r27, r3
    addi r3, r31, 0x1
    li r4, 0x4
    bl read_bytes
    mr r4, r3
    lwz r3, 0x0(r25)
    mr r5, r27
    bl fn_800804E0
lbl_80081C3C:
    addi r26, r26, 0x1
    addi r25, r25, 0x4
    cmpwi r26, 0x4
    blt lbl_80081C04
lbl_80081C4C:
    addi r31, r31, 0x9
    b lbl_800822C8
lbl_80081C54:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_80081CBC
    lis r3, lbl_8020ADB4@ha
    li r26, 0x0
    addi r25, r3, lbl_8020ADB4@l
lbl_80081C74:
    lwz r0, 0x0(r25)
    cmplwi r0, 0x0
    beq lbl_80081CAC
    addi r3, r31, 0x5
    li r4, 0x4
    bl read_bytes
    mr r27, r3
    addi r3, r31, 0x1
    li r4, 0x4
    bl read_bytes
    mr r4, r3
    lwz r3, 0x0(r25)
    mr r5, r27
    bl fn_800804C0
lbl_80081CAC:
    addi r26, r26, 0x1
    addi r25, r25, 0x4
    cmpwi r26, 0x4
    blt lbl_80081C74
lbl_80081CBC:
    addi r31, r31, 0x9
    b lbl_800822C8
lbl_80081CC4:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_80081D2C
    lis r3, lbl_8020ADB4@ha
    li r26, 0x0
    addi r25, r3, lbl_8020ADB4@l
lbl_80081CE4:
    lwz r0, 0x0(r25)
    cmplwi r0, 0x0
    beq lbl_80081D1C
    addi r3, r31, 0x5
    li r4, 0x4
    bl read_bytes
    mr r27, r3
    addi r3, r31, 0x1
    li r4, 0x4
    bl read_bytes
    mr r4, r3
    lwz r3, 0x0(r25)
    mr r5, r27
    bl fn_800804A0
lbl_80081D1C:
    addi r26, r26, 0x1
    addi r25, r25, 0x4
    cmpwi r26, 0x4
    blt lbl_80081CE4
lbl_80081D2C:
    addi r31, r31, 0x9
    b lbl_800822C8
lbl_80081D34:
    addi r3, r31, 0x7
    li r4, 0x2
    bl read_bytes
    extsh r29, r3
    addi r3, r31, 0x5
    li r4, 0x2
    bl read_bytes
    extsh r28, r3
    addi r3, r31, 0x3
    li r4, 0x2
    bl read_bytes
    extsh r27, r3
    addi r3, r31, 0x1
    li r4, 0x2
    bl read_bytes
    extsh r3, r3
    mr r4, r27
    mr r5, r28
    mr r6, r29
    bl fn_800802A0
    addi r31, r31, 0x9
    b lbl_800822C8
lbl_80081D8C:
    addi r3, r31, 0x7
    li r4, 0x2
    bl read_bytes
    extsh r29, r3
    addi r3, r31, 0x5
    li r4, 0x2
    bl read_bytes
    extsh r28, r3
    addi r3, r31, 0x3
    li r4, 0x2
    bl read_bytes
    extsh r27, r3
    addi r3, r31, 0x1
    li r4, 0x2
    bl read_bytes
    extsh r3, r3
    mr r4, r27
    mr r5, r28
    mr r6, r29
    bl fn_800800C8
    addi r31, r31, 0x9
    b lbl_800822C8
lbl_80081DE4:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_80081EB8
    addi r25, r31, 0x5
    lwz r3, 0x1c(r30)
    addi r5, r25, 0x10
    li r4, 0x4
    bl set_text_data
    stw r25, 0x1c(r30)
    mr r5, r25
    li r4, 0x4
    lwz r3, 0xc(r30)
    bl set_text_data
    mr r5, r3
    lwz r3, 0x10(r30)
    li r4, 0x4
    bl set_text_data
    mr r5, r3
    lwz r3, 0x14(r30)
    li r4, 0x4
    bl set_text_data
    mr r5, r3
    lwz r3, 0x18(r30)
    li r4, 0x4
    bl set_text_data
    addi r3, r31, 0x1
    li r4, 0x2
    bl read_bytes
    extsh r3, r3
    lis r0, 0x4330
    xoris r4, r3, 0x8000
    stw r0, 0x20(r1)
    lfd f1, lbl_802792B8(r2)
    addi r3, r31, 0x3
    stw r4, 0x24(r1)
    li r4, 0x2
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    stfs f0, 0xc(r30)
    stfs f0, 0x14(r30)
    bl read_bytes
    extsh r3, r3
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x18(r1)
    lfd f1, lbl_802792B8(r2)
    stw r3, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f1
    stfs f0, 0x10(r30)
    stfs f0, 0x18(r30)
lbl_80081EB8:
    addi r31, r31, 0x19
    b lbl_800822C8
lbl_80081EC0:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_80081F50
    lwz r25, 0x1c(r30)
    cmplwi r25, 0x0
    beq lbl_80081F50
    mr r3, r25
    li r4, 0x4
    bl read_bytes
    stw r3, 0x14(r1)
    addi r3, r25, 0x4
    li r4, 0x4
    bl read_bytes
    stw r3, 0x10(r1)
    addi r3, r25, 0x8
    li r4, 0x4
    bl read_bytes
    stw r3, 0xc(r1)
    addi r3, r25, 0xc
    li r4, 0x4
    bl read_bytes
    lfs f1, 0x14(r1)
    li r4, 0x4
    stw r3, 0x8(r1)
    addi r3, r25, 0x10
    lfs f0, 0x10(r1)
    stfs f1, 0xc(r30)
    lfs f1, 0xc(r1)
    stfs f0, 0x10(r30)
    lfs f0, 0x8(r1)
    stfs f1, 0x14(r30)
    stfs f0, 0x18(r30)
    bl read_bytes
    stw r3, 0x1c(r30)
lbl_80081F50:
    addi r31, r31, 0x1
    b lbl_800822C8
lbl_80081F58:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_8008208C
    li r3, 0x34
    li r4, 0x1
    bl fn_8008515C
    li r0, 0x0
    mr r25, r3
    stw r0, 0x0(r3)
    addi r3, r31, 0x1
    lfs f1, lbl_80279300(r2)
    li r4, 0x2
    stb r0, 0x8(r25)
    lfs f0, lbl_802792C0(r2)
    stb r0, 0x9(r25)
    sth r0, 0xe(r25)
    stw r0, 0x1c(r25)
    stfs f1, 0x24(r25)
    stfs f0, 0x28(r25)
    stfs f0, 0x2c(r25)
    stfs f0, 0x30(r25)
    bl read_bytes
    clrlwi r4, r3, 16
    mr r3, r25
    bl set_tex_id
    mr r3, r25
    li r4, 0x0
    bl fn_80084F8C
    addi r3, r31, 0x5
    li r4, 0x2
    bl read_bytes
    extsh r27, r3
    addi r3, r31, 0x3
    li r4, 0x2
    bl read_bytes
    extsh r4, r3
    mr r3, r25
    mr r5, r27
    bl fn_80084F48
    addi r3, r31, 0x7
    li r4, 0x4
    bl read_bytes
    mr r4, r3
    mr r3, r25
    bl _set_rgba
    addi r3, r31, 0xd
    li r4, 0x2
    bl read_bytes
    extsh r27, r3
    addi r3, r31, 0xb
    li r4, 0x2
    bl read_bytes
    extsh r4, r3
    mr r3, r25
    mr r5, r27
    bl _set_tex_stretch
    lbz r4, 0xf(r31)
    mr r3, r25
    lbz r5, 0x10(r31)
    lbz r6, 0x11(r31)
    bl fn_80084FAC
    lis r3, lbl_8020ADC4@ha
    addi r3, r3, lbl_8020ADC4@l
    bl fn_80086910
    lwz r0, 0x4(r25)
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_8008207C
    bl HSD_CObjGetCurrent
    mr r4, r3
    mr r3, r25
    bl handle_tex_obj
lbl_8008207C:
    lwz r3, 0x24(r30)
    bl fn_80086910
    lbz r3, 0x33(r30)
    bl fn_80083F98
lbl_8008208C:
    addi r31, r31, 0x12
    b lbl_800822C8
lbl_80082094:
    addi r3, r31, 0x1
    bl strlen
    add r31, r3, r31
    addi r31, r31, 0x2
    b lbl_800822C8
lbl_800820A8:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_800820EC
    addi r3, r31, 0x1
    li r4, 0x2
    bl read_bytes
    extsh r3, r3
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x20(r1)
    lfd f1, lbl_802792B8(r2)
    stw r3, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    stfs f0, 0xc(r30)
lbl_800820EC:
    addi r31, r31, 0x3
    b lbl_800822C8
lbl_800820F4:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_80082138
    addi r3, r31, 0x1
    li r4, 0x2
    bl read_bytes
    extsh r3, r3
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x20(r1)
    lfd f1, lbl_802792B8(r2)
    stw r3, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    stfs f0, 0x10(r30)
lbl_80082138:
    addi r31, r31, 0x3
    b lbl_800822C8
lbl_80082140:
    addi r31, r31, 0x14
    b lbl_800822C8
lbl_80082148:
    mr r3, r30
    mr r4, r29
    bl fn_800822E0
    cmpwi r3, 0x0
    beq lbl_800822B4
    li r3, 0x34
    li r4, 0x1
    bl fn_8008515C
    li r0, 0x0
    mr r25, r3
    stw r0, 0x0(r3)
    addi r3, r31, 0x1
    lfs f1, lbl_80279300(r2)
    li r4, 0x2
    stb r0, 0x8(r25)
    lfs f0, lbl_802792C0(r2)
    stb r0, 0x9(r25)
    sth r0, 0xe(r25)
    stw r0, 0x1c(r25)
    stfs f1, 0x24(r25)
    stfs f0, 0x28(r25)
    stfs f0, 0x2c(r25)
    stfs f0, 0x30(r25)
    bl read_bytes
    clrlwi r4, r3, 16
    mr r3, r25
    bl set_tex_id
    mr r3, r25
    li r4, 0x900
    bl fn_80084F8C
    addi r3, r31, 0x5
    li r4, 0x2
    bl read_bytes
    extsh r27, r3
    addi r3, r31, 0x3
    li r4, 0x2
    bl read_bytes
    extsh r4, r3
    mr r3, r25
    mr r5, r27
    bl fn_80084F48
    addi r3, r31, 0x7
    li r4, 0x4
    bl read_bytes
    mr r4, r3
    mr r3, r25
    bl _set_rgba
    addi r3, r31, 0xd
    li r4, 0x2
    bl read_bytes
    extsh r27, r3
    addi r3, r31, 0xb
    li r4, 0x2
    bl read_bytes
    extsh r4, r3
    mr r3, r25
    mr r5, r27
    bl _set_tex_stretch
    lbz r4, 0xf(r31)
    mr r3, r25
    lbz r5, 0x10(r31)
    lbz r6, 0x11(r31)
    bl fn_80084FAC
    addi r3, r31, 0x12
    li r4, 0x2
    bl read_bytes
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f2, lbl_802792D8(r2)
    mr r3, r25
    stw r0, 0x20(r1)
    li r4, 0x7a
    lfs f0, lbl_8027930C(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f1, f0, f1
    bl fn_80084E64
    lis r3, lbl_8020ADC4@ha
    addi r3, r3, lbl_8020ADC4@l
    bl fn_80086910
    lwz r0, 0x4(r25)
    rlwinm. r0, r0, 0, 17, 17
    bne lbl_800822A4
    bl HSD_CObjGetCurrent
    mr r4, r3
    mr r3, r25
    bl handle_tex_obj
lbl_800822A4:
    lwz r3, 0x24(r30)
    bl fn_80086910
    lbz r3, 0x33(r30)
    bl fn_80083F98
lbl_800822B4:
    addi r31, r31, 0x14
    b lbl_800822C8
lbl_800822BC:
    addi r31, r31, 0x2
    b lbl_800822C8
lbl_800822C4:
    addi r31, r31, 0x1
lbl_800822C8:
    mr r3, r31
    lmw r25, 0x34(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800822E0() {
    nofralloc
    cmpwi r4, 0x0
    beq lbl_800822FC
    lwz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_80082310
    li r3, 0x1
    blr
lbl_800822FC:
    lwz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 23, 23
    bne lbl_80082310
    li r3, 0x1
    blr
lbl_80082310:
    li r3, 0x0
    blr
}

asm void fn_80082318() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, -0x101
    stw r0, 0x14(r1)
    bl fn_80082EDC
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008233C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, 0x8000
    stw r0, 0x14(r1)
    addi r3, r3, 0x100
    bl set_text_properties
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80082364() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r11, lbl_8022342C@ha
    stw r0, 0x34(r1)
    addi r11, r11, lbl_8022342C@l
    stmw r25, 0x14(r1)
    mr r25, r4
    mr r26, r5
    mr r30, r6
    mr r27, r7
    mr r28, r8
    mr r29, r9
    mr r31, r10
    lwz r0, 0x3c(r11)
    cmpwi r0, 0x0
    bne lbl_800824D8
    lwz r4, lbl_80277108(r13)
    cmplwi r4, 0x0
    beq lbl_800824D8
    lwz r6, 0x2c(r4)
    cmplwi r6, 0x0
    beq lbl_800824D8
    addi r0, r6, 0x1
    li r5, 0xa1
    stw r0, 0x2c(r4)
    clrlwi r3, r3, 16
    li r4, 0x2
    stb r5, 0x0(r6)
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x2
    stw r3, 0x2c(r5)
    extsh r3, r25
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x2
    stw r3, 0x2c(r5)
    extsh r3, r26
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x4
    stw r3, 0x2c(r5)
    mr r3, r27
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x2
    stw r3, 0x2c(r5)
    extsh r3, r28
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x2
    stw r3, 0x2c(r5)
    extsh r3, r29
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r4, lbl_80277108(r13)
    extrwi r8, r31, 8, 8
    extrwi r7, r31, 8, 16
    stw r3, 0x2c(r4)
    mr r3, r30
    li r4, 0x2
    lwz r6, lbl_80277108(r13)
    lwz r5, 0x2c(r6)
    addi r0, r5, 0x1
    stw r0, 0x2c(r6)
    stb r8, 0x0(r5)
    lwz r6, lbl_80277108(r13)
    lwz r5, 0x2c(r6)
    addi r0, r5, 0x1
    stw r0, 0x2c(r6)
    stb r7, 0x0(r5)
    lwz r6, lbl_80277108(r13)
    lwz r5, 0x2c(r6)
    addi r0, r5, 0x1
    stw r0, 0x2c(r6)
    stb r31, 0x0(r5)
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r4, lbl_80277108(r13)
    stw r3, 0x2c(r4)
    bl clear_next_text_buffer_byte
lbl_800824D8:
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800824EC() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r11, lbl_8022342C@ha
    stw r0, 0x34(r1)
    addi r11, r11, lbl_8022342C@l
    stmw r25, 0x14(r1)
    mr r25, r4
    mr r26, r5
    mr r30, r6
    mr r27, r7
    mr r28, r8
    mr r29, r9
    mr r31, r10
    lwz r0, 0x3c(r11)
    cmpwi r0, 0x0
    bne lbl_80082660
    lwz r4, lbl_80277108(r13)
    cmplwi r4, 0x0
    beq lbl_80082660
    lwz r6, 0x2c(r4)
    cmplwi r6, 0x0
    beq lbl_80082660
    addi r0, r6, 0x1
    li r5, 0xa0
    stw r0, 0x2c(r4)
    clrlwi r3, r3, 16
    li r4, 0x2
    stb r5, 0x0(r6)
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x2
    stw r3, 0x2c(r5)
    extsh r3, r25
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x2
    stw r3, 0x2c(r5)
    extsh r3, r26
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x4
    stw r3, 0x2c(r5)
    mr r3, r27
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x2
    stw r3, 0x2c(r5)
    extsh r3, r28
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x2
    stw r3, 0x2c(r5)
    extsh r3, r29
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r4, lbl_80277108(r13)
    extrwi r8, r31, 8, 8
    extrwi r7, r31, 8, 16
    stw r3, 0x2c(r4)
    mr r3, r30
    li r4, 0x2
    lwz r6, lbl_80277108(r13)
    lwz r5, 0x2c(r6)
    addi r0, r5, 0x1
    stw r0, 0x2c(r6)
    stb r8, 0x0(r5)
    lwz r6, lbl_80277108(r13)
    lwz r5, 0x2c(r6)
    addi r0, r5, 0x1
    stw r0, 0x2c(r6)
    stb r7, 0x0(r5)
    lwz r6, lbl_80277108(r13)
    lwz r5, 0x2c(r6)
    addi r0, r5, 0x1
    stw r0, 0x2c(r6)
    stb r31, 0x0(r5)
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r4, lbl_80277108(r13)
    stw r3, 0x2c(r4)
    bl clear_next_text_buffer_byte
lbl_80082660:
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80082674() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r10, lbl_8022342C@ha
    stw r0, 0x24(r1)
    addi r10, r10, lbl_8022342C@l
    stmw r26, 0x8(r1)
    mr r26, r4
    mr r27, r5
    mr r28, r6
    mr r29, r7
    mr r30, r8
    mr r31, r9
    lwz r0, 0x3c(r10)
    cmpwi r0, 0x0
    bne lbl_800827C8
    lwz r4, lbl_80277108(r13)
    cmplwi r4, 0x0
    beq lbl_800827C8
    lwz r6, 0x2c(r4)
    cmplwi r6, 0x0
    beq lbl_800827C8
    addi r0, r6, 0x1
    li r5, 0x9c
    stw r0, 0x2c(r4)
    clrlwi r3, r3, 16
    li r4, 0x2
    stb r5, 0x0(r6)
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x2
    stw r3, 0x2c(r5)
    extsh r3, r26
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x2
    stw r3, 0x2c(r5)
    extsh r3, r27
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x4
    stw r3, 0x2c(r5)
    mr r3, r28
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x2
    stw r3, 0x2c(r5)
    extsh r3, r29
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x2
    stw r3, 0x2c(r5)
    extsh r3, r30
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r4, lbl_80277108(r13)
    extrwi r6, r31, 8, 8
    extrwi r5, r31, 8, 16
    stw r3, 0x2c(r4)
    lwz r4, lbl_80277108(r13)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    stb r6, 0x0(r3)
    lwz r4, lbl_80277108(r13)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    stb r5, 0x0(r3)
    lwz r4, lbl_80277108(r13)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    stb r31, 0x0(r3)
    bl clear_next_text_buffer_byte
lbl_800827C8:
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800827DC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x3c(r3)
    cmpwi r0, 0x0
    bne lbl_80082828
    lwz r5, lbl_80277108(r13)
    cmplwi r5, 0x0
    beq lbl_80082828
    lwz r4, 0x2c(r5)
    cmplwi r4, 0x0
    beq lbl_80082828
    addi r0, r4, 0x1
    li r3, 0x9b
    stw r0, 0x2c(r5)
    stb r3, 0x0(r4)
    bl clear_next_text_buffer_byte
lbl_80082828:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void set_text_position_2() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r5, r5, lbl_8022342C@l
    stw r31, 0xc(r1)
    mr r31, r4
    lwz r0, 0x3c(r5)
    cmpwi r0, 0x0
    bne lbl_800828D4
    lwz r4, lbl_80277108(r13)
    cmplwi r4, 0x0
    beq lbl_800828D4
    lwz r6, 0x2c(r4)
    cmplwi r6, 0x0
    beq lbl_800828D4
    addi r0, r6, 0x1
    li r5, 0x9a
    stw r0, 0x2c(r4)
    extsh r3, r3
    li r4, 0x2
    stb r5, 0x0(r6)
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x2
    stw r3, 0x2c(r5)
    extsh r3, r31
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r4, lbl_80277108(r13)
    stw r3, 0x2c(r4)
    lwz r4, lbl_80277108(r13)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x14
    stw r0, 0x2c(r4)
    bl clear_next_text_buffer_byte
lbl_800828D4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800828E8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r7, lbl_8022342C@ha
    stw r0, 0x24(r1)
    addi r7, r7, lbl_8022342C@l
    stw r31, 0x1c(r1)
    mr r31, r6
    stw r30, 0x18(r1)
    mr r30, r5
    stw r29, 0x14(r1)
    mr r29, r4
    lwz r0, 0x3c(r7)
    cmpwi r0, 0x0
    bne lbl_800829D4
    lwz r6, lbl_80277108(r13)
    cmplwi r6, 0x0
    beq lbl_800829D4
    lwz r5, 0x2c(r6)
    cmplwi r5, 0x0
    beq lbl_800829D4
    addi r4, r5, 0x1
    extsh. r0, r3
    stw r4, 0x2c(r6)
    li r0, 0x99
    stb r0, 0x0(r5)
    bge lbl_80082954
    li r3, 0x0
lbl_80082954:
    extsh. r0, r30
    bge lbl_80082960
    li r30, 0x0
lbl_80082960:
    lwz r5, lbl_80277108(r13)
    extsh r3, r3
    li r4, 0x2
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x2
    stw r3, 0x2c(r5)
    extsh r3, r29
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x2
    stw r3, 0x2c(r5)
    extsh r3, r30
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x2
    stw r3, 0x2c(r5)
    extsh r3, r31
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r4, lbl_80277108(r13)
    stw r3, 0x2c(r4)
    bl clear_next_text_buffer_byte
lbl_800829D4:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800829F0() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r7, lbl_8022342C@ha
    stw r0, 0x24(r1)
    addi r7, r7, lbl_8022342C@l
    stw r31, 0x1c(r1)
    mr r31, r6
    stw r30, 0x18(r1)
    mr r30, r5
    stw r29, 0x14(r1)
    mr r29, r4
    lwz r0, 0x3c(r7)
    cmpwi r0, 0x0
    bne lbl_80082AC4
    lwz r4, lbl_80277108(r13)
    cmplwi r4, 0x0
    beq lbl_80082AC4
    lwz r6, 0x2c(r4)
    cmplwi r6, 0x0
    beq lbl_80082AC4
    addi r0, r6, 0x1
    li r5, 0x98
    stw r0, 0x2c(r4)
    extsh r3, r3
    li r4, 0x2
    stb r5, 0x0(r6)
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x2
    stw r3, 0x2c(r5)
    extsh r3, r29
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x2
    stw r3, 0x2c(r5)
    extsh r3, r30
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x2
    stw r3, 0x2c(r5)
    extsh r3, r31
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r4, lbl_80277108(r13)
    stw r3, 0x2c(r4)
    bl clear_next_text_buffer_byte
lbl_80082AC4:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80082AE0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_8022342C@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    addi r4, r5, lbl_8022342C@l
    lwz r0, 0x3c(r4)
    cmpwi r0, 0x0
    bne lbl_80082B68
    lwz r4, lbl_80277108(r13)
    cmplwi r4, 0x0
    beq lbl_80082B68
    lwz r6, 0x2c(r4)
    cmplwi r6, 0x0
    beq lbl_80082B68
    addi r0, r6, 0x1
    li r5, 0x97
    stw r0, 0x2c(r4)
    li r4, 0x4
    stb r5, 0x0(r6)
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x4
    stw r3, 0x2c(r5)
    mr r3, r31
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r4, lbl_80277108(r13)
    stw r3, 0x2c(r4)
    bl clear_next_text_buffer_byte
lbl_80082B68:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80082B7C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_8022342C@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    addi r4, r5, lbl_8022342C@l
    lwz r0, 0x3c(r4)
    cmpwi r0, 0x0
    bne lbl_80082C04
    lwz r4, lbl_80277108(r13)
    cmplwi r4, 0x0
    beq lbl_80082C04
    lwz r6, 0x2c(r4)
    cmplwi r6, 0x0
    beq lbl_80082C04
    addi r0, r6, 0x1
    li r5, 0x96
    stw r0, 0x2c(r4)
    li r4, 0x4
    stb r5, 0x0(r6)
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x4
    stw r3, 0x2c(r5)
    mr r3, r31
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r4, lbl_80277108(r13)
    stw r3, 0x2c(r4)
    bl clear_next_text_buffer_byte
lbl_80082C04:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80082C18() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_8022342C@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    addi r4, r5, lbl_8022342C@l
    lwz r0, 0x3c(r4)
    cmpwi r0, 0x0
    bne lbl_80082CA0
    lwz r4, lbl_80277108(r13)
    cmplwi r4, 0x0
    beq lbl_80082CA0
    lwz r6, 0x2c(r4)
    cmplwi r6, 0x0
    beq lbl_80082CA0
    addi r0, r6, 0x1
    li r5, 0x95
    stw r0, 0x2c(r4)
    li r4, 0x4
    stb r5, 0x0(r6)
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x4
    stw r3, 0x2c(r5)
    mr r3, r31
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r4, lbl_80277108(r13)
    stw r3, 0x2c(r4)
    bl clear_next_text_buffer_byte
lbl_80082CA0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80082CB4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r6, lbl_8022342C@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    stw r30, 0x8(r1)
    mr r30, r4
    addi r4, r6, lbl_8022342C@l
    lwz r0, 0x3c(r4)
    cmpwi r0, 0x0
    bne lbl_80082D60
    lwz r4, lbl_80277108(r13)
    cmplwi r4, 0x0
    beq lbl_80082D60
    lwz r6, 0x2c(r4)
    cmplwi r6, 0x0
    beq lbl_80082D60
    addi r0, r6, 0x1
    li r5, 0x94
    stw r0, 0x2c(r4)
    li r4, 0x4
    stb r5, 0x0(r6)
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x2
    stw r3, 0x2c(r5)
    extsh r3, r30
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x2
    stw r3, 0x2c(r5)
    extsh r3, r31
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r4, lbl_80277108(r13)
    stw r3, 0x2c(r4)
    bl clear_next_text_buffer_byte
lbl_80082D60:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80082D78() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r7, lbl_8022342C@ha
    stw r0, 0x24(r1)
    addi r7, r7, lbl_8022342C@l
    stw r31, 0x1c(r1)
    mr r31, r6
    stw r30, 0x18(r1)
    mr r30, r5
    stw r29, 0x14(r1)
    mr r29, r4
    lwz r0, 0x3c(r7)
    cmpwi r0, 0x0
    bne lbl_80082E4C
    lwz r4, lbl_80277108(r13)
    cmplwi r4, 0x0
    beq lbl_80082E4C
    lwz r6, 0x2c(r4)
    cmplwi r6, 0x0
    beq lbl_80082E4C
    addi r0, r6, 0x1
    li r5, 0x93
    stw r0, 0x2c(r4)
    extsh r3, r3
    li r4, 0x2
    stb r5, 0x0(r6)
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x2
    stw r3, 0x2c(r5)
    extsh r3, r29
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x2
    stw r3, 0x2c(r5)
    extsh r3, r30
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x2
    stw r3, 0x2c(r5)
    extsh r3, r31
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r4, lbl_80277108(r13)
    stw r3, 0x2c(r4)
    bl clear_next_text_buffer_byte
lbl_80082E4C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void set_text_properties() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r4, r4, lbl_8022342C@l
    lwz r0, 0x3c(r4)
    cmpwi r0, 0x0
    bne lbl_80082ECC
    lwz r4, lbl_80277108(r13)
    cmplwi r4, 0x0
    beq lbl_80082ECC
    lwz r6, 0x2c(r4)
    cmplwi r6, 0x0
    beq lbl_80082ECC
    addi r0, r6, 0x1
    li r5, 0x91
    stw r0, 0x2c(r4)
    li r4, 0x4
    stb r5, 0x0(r6)
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r4, lbl_80277108(r13)
    stw r3, 0x2c(r4)
    bl clear_next_text_buffer_byte
lbl_80082ECC:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80082EDC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r4, r4, lbl_8022342C@l
    lwz r0, 0x3c(r4)
    cmpwi r0, 0x0
    bne lbl_80082F40
    lwz r4, lbl_80277108(r13)
    cmplwi r4, 0x0
    beq lbl_80082F40
    lwz r6, 0x2c(r4)
    cmplwi r6, 0x0
    beq lbl_80082F40
    addi r0, r6, 0x1
    li r5, 0x90
    stw r0, 0x2c(r4)
    li r4, 0x4
    stb r5, 0x0(r6)
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r4, lbl_80277108(r13)
    stw r3, 0x2c(r4)
    bl clear_next_text_buffer_byte
lbl_80082F40:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80082F50() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r4, r4, lbl_8022342C@l
    lwz r0, 0x3c(r4)
    cmpwi r0, 0x0
    bne lbl_80082FB4
    lwz r4, lbl_80277108(r13)
    cmplwi r4, 0x0
    beq lbl_80082FB4
    lwz r6, 0x2c(r4)
    cmplwi r6, 0x0
    beq lbl_80082FB4
    addi r0, r6, 0x1
    li r5, 0x8f
    stw r0, 0x2c(r4)
    li r4, 0x4
    stb r5, 0x0(r6)
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r4, lbl_80277108(r13)
    stw r3, 0x2c(r4)
    bl clear_next_text_buffer_byte
lbl_80082FB4:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80082FC4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r4, r4, lbl_8022342C@l
    lwz r0, 0x3c(r4)
    cmpwi r0, 0x0
    bne lbl_80083024
    lwz r6, lbl_80277108(r13)
    cmplwi r6, 0x0
    beq lbl_80083024
    lwz r5, 0x2c(r6)
    cmplwi r5, 0x0
    beq lbl_80083024
    addi r0, r5, 0x1
    li r4, 0xa2
    stw r0, 0x2c(r6)
    stb r4, 0x0(r5)
    lwz r5, lbl_80277108(r13)
    lwz r4, 0x2c(r5)
    addi r0, r4, 0x1
    stw r0, 0x2c(r5)
    stb r3, 0x0(r4)
    bl clear_next_text_buffer_byte
lbl_80083024:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80083034() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r4, r4, lbl_8022342C@l
    lwz r0, 0x3c(r4)
    cmpwi r0, 0x0
    bne lbl_80083094
    lwz r6, lbl_80277108(r13)
    cmplwi r6, 0x0
    beq lbl_80083094
    lwz r5, 0x2c(r6)
    cmplwi r5, 0x0
    beq lbl_80083094
    addi r0, r5, 0x1
    li r4, 0x8e
    stw r0, 0x2c(r6)
    stb r4, 0x0(r5)
    lwz r5, lbl_80277108(r13)
    lwz r4, 0x2c(r5)
    addi r0, r4, 0x1
    stw r0, 0x2c(r5)
    stb r3, 0x0(r4)
    bl clear_next_text_buffer_byte
lbl_80083094:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800830A4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r4, r4, lbl_8022342C@l
    lwz r0, 0x3c(r4)
    cmpwi r0, 0x0
    bne lbl_80083104
    lwz r6, lbl_80277108(r13)
    cmplwi r6, 0x0
    beq lbl_80083104
    lwz r5, 0x2c(r6)
    cmplwi r5, 0x0
    beq lbl_80083104
    addi r0, r5, 0x1
    li r4, 0x8d
    stw r0, 0x2c(r6)
    stb r4, 0x0(r5)
    lwz r5, lbl_80277108(r13)
    lwz r4, 0x2c(r5)
    addi r0, r4, 0x1
    stw r0, 0x2c(r5)
    stb r3, 0x0(r4)
    bl clear_next_text_buffer_byte
lbl_80083104:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80083114() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r4, r4, lbl_8022342C@l
    lwz r0, 0x3c(r4)
    cmpwi r0, 0x0
    bne lbl_80083174
    lwz r6, lbl_80277108(r13)
    cmplwi r6, 0x0
    beq lbl_80083174
    lwz r5, 0x2c(r6)
    cmplwi r5, 0x0
    beq lbl_80083174
    addi r0, r5, 0x1
    li r4, 0x8c
    stw r0, 0x2c(r6)
    stb r4, 0x0(r5)
    lwz r5, lbl_80277108(r13)
    lwz r4, 0x2c(r5)
    addi r0, r4, 0x1
    stw r0, 0x2c(r5)
    stb r3, 0x0(r4)
    bl clear_next_text_buffer_byte
lbl_80083174:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void set_text_position() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r5, r5, lbl_8022342C@l
    stw r31, 0xc(r1)
    mr r31, r4
    lwz r0, 0x3c(r5)
    cmpwi r0, 0x0
    bne lbl_80083210
    lwz r4, lbl_80277108(r13)
    cmplwi r4, 0x0
    beq lbl_80083210
    lwz r6, 0x2c(r4)
    cmplwi r6, 0x0
    beq lbl_80083210
    addi r0, r6, 0x1
    li r5, 0x8b
    stw r0, 0x2c(r4)
    extsh r3, r3
    li r4, 0x2
    stb r5, 0x0(r6)
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x2
    stw r3, 0x2c(r5)
    extsh r3, r31
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r4, lbl_80277108(r13)
    stw r3, 0x2c(r4)
    bl clear_next_text_buffer_byte
lbl_80083210:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80083224() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r6, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r6, r6, lbl_8022342C@l
    lwz r0, 0x3c(r6)
    cmpwi r0, 0x0
    bne lbl_800832AC
    lwz r8, lbl_80277108(r13)
    cmplwi r8, 0x0
    beq lbl_800832AC
    lwz r7, 0x2c(r8)
    cmplwi r7, 0x0
    beq lbl_800832AC
    addi r0, r7, 0x1
    li r6, 0x92
    stw r0, 0x2c(r8)
    stb r6, 0x0(r7)
    lwz r7, lbl_80277108(r13)
    lwz r6, 0x2c(r7)
    addi r0, r6, 0x1
    stw r0, 0x2c(r7)
    stb r3, 0x0(r6)
    lwz r6, lbl_80277108(r13)
    lwz r3, 0x2c(r6)
    addi r0, r3, 0x1
    stw r0, 0x2c(r6)
    stb r4, 0x0(r3)
    lwz r4, lbl_80277108(r13)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    stb r5, 0x0(r3)
    bl clear_next_text_buffer_byte
lbl_800832AC:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800832BC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r4, r4, lbl_8022342C@l
    lwz r0, 0x3c(r4)
    cmpwi r0, 0x0
    bne lbl_8008331C
    lwz r6, lbl_80277108(r13)
    cmplwi r6, 0x0
    beq lbl_8008331C
    lwz r5, 0x2c(r6)
    cmplwi r5, 0x0
    beq lbl_8008331C
    addi r0, r5, 0x1
    li r4, 0x8a
    stw r0, 0x2c(r6)
    stb r4, 0x0(r5)
    lwz r5, lbl_80277108(r13)
    lwz r4, 0x2c(r5)
    addi r0, r4, 0x1
    stw r0, 0x2c(r5)
    stb r3, 0x0(r4)
    bl clear_next_text_buffer_byte
lbl_8008331C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008332C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r4, r4, lbl_8022342C@l
    lwz r0, 0x3c(r4)
    cmpwi r0, 0x0
    bne lbl_8008338C
    lwz r6, lbl_80277108(r13)
    cmplwi r6, 0x0
    beq lbl_8008338C
    lwz r5, 0x2c(r6)
    cmplwi r5, 0x0
    beq lbl_8008338C
    addi r0, r5, 0x1
    li r4, 0x89
    stw r0, 0x2c(r6)
    stb r4, 0x0(r5)
    lwz r5, lbl_80277108(r13)
    lwz r4, 0x2c(r5)
    addi r0, r4, 0x1
    stw r0, 0x2c(r5)
    stb r3, 0x0(r4)
    bl clear_next_text_buffer_byte
lbl_8008338C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008339C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r6, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r6, r6, lbl_8022342C@l
    lwz r0, 0x3c(r6)
    cmpwi r0, 0x0
    bne lbl_80083424
    lwz r8, lbl_80277108(r13)
    cmplwi r8, 0x0
    beq lbl_80083424
    lwz r7, 0x2c(r8)
    cmplwi r7, 0x0
    beq lbl_80083424
    addi r0, r7, 0x1
    li r6, 0x88
    stw r0, 0x2c(r8)
    stb r6, 0x0(r7)
    lwz r7, lbl_80277108(r13)
    lwz r6, 0x2c(r7)
    addi r0, r6, 0x1
    stw r0, 0x2c(r7)
    stb r3, 0x0(r6)
    lwz r6, lbl_80277108(r13)
    lwz r3, 0x2c(r6)
    addi r0, r3, 0x1
    stw r0, 0x2c(r6)
    stb r4, 0x0(r3)
    lwz r4, lbl_80277108(r13)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    stb r5, 0x0(r3)
    bl clear_next_text_buffer_byte
lbl_80083424:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void set_text_color() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r4, r4, lbl_8022342C@l
    lwz r0, 0x3c(r4)
    cmpwi r0, 0x0
    bne lbl_80083498
    lwz r4, lbl_80277108(r13)
    cmplwi r4, 0x0
    beq lbl_80083498
    lwz r6, 0x2c(r4)
    cmplwi r6, 0x0
    beq lbl_80083498
    addi r0, r6, 0x1
    li r5, 0x87
    stw r0, 0x2c(r4)
    li r4, 0x4
    stb r5, 0x0(r6)
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r4, lbl_80277108(r13)
    stw r3, 0x2c(r4)
    bl clear_next_text_buffer_byte
lbl_80083498:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800834A8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_8022342C@l
    stw r31, 0xc(r1)
    mr r31, r6
    stw r30, 0x8(r1)
    mr r30, r5
    lwz r0, 0x3c(r3)
    cmpwi r0, 0x0
    bne lbl_80083558
    lwz r3, lbl_80277108(r13)
    cmplwi r3, 0x0
    beq lbl_80083558
    lwz r6, 0x2c(r3)
    cmplwi r6, 0x0
    beq lbl_80083558
    addi r0, r6, 0x1
    li r5, 0x86
    stw r0, 0x2c(r3)
    mr r3, r4
    li r4, 0x4
    stb r5, 0x0(r6)
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r5, lbl_80277108(r13)
    li r4, 0x4
    stw r3, 0x2c(r5)
    mr r3, r31
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    stw r30, 0x0(r5)
    lwz r6, lbl_80277108(r13)
    lwz r5, 0x2c(r6)
    addi r0, r5, 0x4
    stw r0, 0x2c(r6)
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r4, lbl_80277108(r13)
    stw r3, 0x2c(r4)
    bl clear_next_text_buffer_byte
lbl_80083558:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80083570() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r4, r4, lbl_8022342C@l
    lwz r0, 0x3c(r4)
    cmpwi r0, 0x0
    bne lbl_800835D0
    lwz r6, lbl_80277108(r13)
    cmplwi r6, 0x0
    beq lbl_800835D0
    lwz r5, 0x2c(r6)
    cmplwi r5, 0x0
    beq lbl_800835D0
    addi r0, r5, 0x1
    li r4, 0x85
    stw r0, 0x2c(r6)
    stb r4, 0x0(r5)
    lwz r5, lbl_80277108(r13)
    lwz r4, 0x2c(r5)
    addi r0, r4, 0x1
    stw r0, 0x2c(r5)
    stb r3, 0x0(r4)
    bl clear_next_text_buffer_byte
lbl_800835D0:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void set_text_size() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r5, r5, lbl_8022342C@l
    lwz r0, 0x3c(r5)
    cmpwi r0, 0x0
    bne lbl_80083654
    lwz r7, lbl_80277108(r13)
    cmplwi r7, 0x0
    beq lbl_80083654
    lwz r6, 0x2c(r7)
    cmplwi r6, 0x0
    beq lbl_80083654
    addi r0, r6, 0x1
    li r5, 0x84
    stw r0, 0x2c(r7)
    stb r5, 0x0(r6)
    lwz r6, lbl_80277108(r13)
    lwz r5, 0x2c(r6)
    addi r0, r5, 0x1
    stw r0, 0x2c(r6)
    stb r3, 0x0(r5)
    lwz r5, lbl_80277108(r13)
    lwz r3, 0x2c(r5)
    addi r0, r3, 0x1
    stw r0, 0x2c(r5)
    stb r4, 0x0(r3)
    bl clear_next_text_buffer_byte
lbl_80083654:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80083664() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r6, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r6, r6, lbl_8022342C@l
    lwz r0, 0x3c(r6)
    cmpwi r0, 0x0
    bne lbl_800836EC
    lwz r8, lbl_80277108(r13)
    cmplwi r8, 0x0
    beq lbl_800836EC
    lwz r7, 0x2c(r8)
    cmplwi r7, 0x0
    beq lbl_800836EC
    addi r0, r7, 0x1
    li r6, 0x83
    stw r0, 0x2c(r8)
    stb r6, 0x0(r7)
    lwz r7, lbl_80277108(r13)
    lwz r6, 0x2c(r7)
    addi r0, r6, 0x1
    stw r0, 0x2c(r7)
    stb r3, 0x0(r6)
    lwz r6, lbl_80277108(r13)
    lwz r3, 0x2c(r6)
    addi r0, r3, 0x1
    stw r0, 0x2c(r6)
    stb r4, 0x0(r3)
    lwz r4, lbl_80277108(r13)
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    stb r5, 0x0(r3)
    bl clear_next_text_buffer_byte
lbl_800836EC:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800836FC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r5, r5, lbl_8022342C@l
    lwz r0, 0x3c(r5)
    cmpwi r0, 0x0
    bne lbl_80083AAC
    lwz r6, lbl_80277108(r13)
    cmplwi r6, 0x0
    beq lbl_80083AAC
    lwz r7, 0x2c(r6)
    cmplwi r7, 0x0
    beq lbl_80083AAC
    addi r0, r7, 0x1
    lis r5, 0xcccd
    stw r0, 0x2c(r6)
    li r6, 0x82
    mr r8, r3
    subi r0, r5, 0x3333
    stb r6, 0x0(r7)
    li r5, 0x0
lbl_80083754:
    cmplwi r8, 0x0
    beq lbl_80083764
    mulhwu r6, r0, r8
    srwi r8, r6, 3
lbl_80083764:
    cmplwi r8, 0x0
    addi r5, r5, 0x1
    bne lbl_80083754
    clrlwi. r11, r4, 28
    beq lbl_80083980
    lwz r7, lbl_80277108(r13)
    rlwinm. r0, r4, 0, 27, 27
    li r10, 0x30
    li r9, 0x20
    lwz r6, 0x2c(r7)
    addi r0, r6, 0x1
    stw r0, 0x2c(r7)
    stb r11, 0x0(r6)
    beq lbl_80083880
    cmplwi r11, 0x0
    mr r6, r11
    beq lbl_80083960
    srwi. r0, r11, 3
    mtctr r0
    beq lbl_80083860
lbl_800837B4:
    lwz r8, lbl_80277108(r13)
    lwz r7, 0x2c(r8)
    addi r0, r7, 0x1
    stw r0, 0x2c(r8)
    stb r10, 0x0(r7)
    lwz r8, lbl_80277108(r13)
    lwz r7, 0x2c(r8)
    addi r0, r7, 0x1
    stw r0, 0x2c(r8)
    stb r10, 0x0(r7)
    lwz r8, lbl_80277108(r13)
    lwz r7, 0x2c(r8)
    addi r0, r7, 0x1
    stw r0, 0x2c(r8)
    stb r10, 0x0(r7)
    lwz r8, lbl_80277108(r13)
    lwz r7, 0x2c(r8)
    addi r0, r7, 0x1
    stw r0, 0x2c(r8)
    stb r10, 0x0(r7)
    lwz r8, lbl_80277108(r13)
    lwz r7, 0x2c(r8)
    addi r0, r7, 0x1
    stw r0, 0x2c(r8)
    stb r10, 0x0(r7)
    lwz r8, lbl_80277108(r13)
    lwz r7, 0x2c(r8)
    addi r0, r7, 0x1
    stw r0, 0x2c(r8)
    stb r10, 0x0(r7)
    lwz r8, lbl_80277108(r13)
    lwz r7, 0x2c(r8)
    addi r0, r7, 0x1
    stw r0, 0x2c(r8)
    stb r10, 0x0(r7)
    lwz r8, lbl_80277108(r13)
    lwz r7, 0x2c(r8)
    addi r0, r7, 0x1
    stw r0, 0x2c(r8)
    stb r10, 0x0(r7)
    bdnz lbl_800837B4
    andi. r6, r6, 0x7
    beq lbl_80083960
lbl_80083860:
    mtctr r6
lbl_80083864:
    lwz r8, lbl_80277108(r13)
    lwz r7, 0x2c(r8)
    addi r0, r7, 0x1
    stw r0, 0x2c(r8)
    stb r10, 0x0(r7)
    bdnz lbl_80083864
    b lbl_80083960
lbl_80083880:
    cmplwi r11, 0x0
    mr r6, r11
    beq lbl_80083960
    srwi. r0, r11, 3
    mtctr r0
    beq lbl_80083944
lbl_80083898:
    lwz r8, lbl_80277108(r13)
    lwz r7, 0x2c(r8)
    addi r0, r7, 0x1
    stw r0, 0x2c(r8)
    stb r9, 0x0(r7)
    lwz r8, lbl_80277108(r13)
    lwz r7, 0x2c(r8)
    addi r0, r7, 0x1
    stw r0, 0x2c(r8)
    stb r9, 0x0(r7)
    lwz r8, lbl_80277108(r13)
    lwz r7, 0x2c(r8)
    addi r0, r7, 0x1
    stw r0, 0x2c(r8)
    stb r9, 0x0(r7)
    lwz r8, lbl_80277108(r13)
    lwz r7, 0x2c(r8)
    addi r0, r7, 0x1
    stw r0, 0x2c(r8)
    stb r9, 0x0(r7)
    lwz r8, lbl_80277108(r13)
    lwz r7, 0x2c(r8)
    addi r0, r7, 0x1
    stw r0, 0x2c(r8)
    stb r9, 0x0(r7)
    lwz r8, lbl_80277108(r13)
    lwz r7, 0x2c(r8)
    addi r0, r7, 0x1
    stw r0, 0x2c(r8)
    stb r9, 0x0(r7)
    lwz r8, lbl_80277108(r13)
    lwz r7, 0x2c(r8)
    addi r0, r7, 0x1
    stw r0, 0x2c(r8)
    stb r9, 0x0(r7)
    lwz r8, lbl_80277108(r13)
    lwz r7, 0x2c(r8)
    addi r0, r7, 0x1
    stw r0, 0x2c(r8)
    stb r9, 0x0(r7)
    bdnz lbl_80083898
    andi. r6, r6, 0x7
    beq lbl_80083960
lbl_80083944:
    mtctr r6
lbl_80083948:
    lwz r8, lbl_80277108(r13)
    lwz r7, 0x2c(r8)
    addi r0, r7, 0x1
    stw r0, 0x2c(r8)
    stb r9, 0x0(r7)
    bdnz lbl_80083948
lbl_80083960:
    cmplw r5, r11
    ble lbl_800839A4
    rlwinm. r0, r4, 0, 26, 26
    mr r5, r11
    beq lbl_800839A4
    lis r3, 0x3b9b
    subi r3, r3, 0x3601
    b lbl_800839A4
lbl_80083980:
    lwz r6, lbl_80277108(r13)
    lwz r4, 0x2c(r6)
    addi r0, r4, 0x1
    stw r0, 0x2c(r6)
    stb r5, 0x0(r4)
    lwz r4, lbl_80277108(r13)
    lwz r0, 0x2c(r4)
    add r0, r0, r5
    stw r0, 0x2c(r4)
lbl_800839A4:
    cmplwi r5, 0x0
    lis r6, 0x6666
    mr r4, r5
    li r11, 0x1
    addi r9, r6, 0x6667
    beq lbl_80083A90
    srwi. r0, r5, 1
    mtctr r0
    beq lbl_80083A4C
lbl_800839C8:
    mulhw r10, r9, r3
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    subf r6, r11, r5
    srawi r7, r10, 2
    addi r11, r11, 0x1
    srwi r8, r7, 31
    srawi r0, r10, 2
    add r7, r7, r8
    mulli r7, r7, 0xa
    srwi r5, r0, 31
    subf r7, r7, r3
    add r3, r0, r5
    mulhw r10, r9, r3
    addi r0, r7, 0x30
    stb r0, 0x0(r6)
    lwz r5, lbl_80277108(r13)
    srawi r7, r10, 2
    srwi r8, r7, 31
    lwz r5, 0x2c(r5)
    add r7, r7, r8
    srawi r0, r10, 2
    mulli r7, r7, 0xa
    subf r6, r11, r5
    srwi r5, r0, 31
    addi r11, r11, 0x1
    subf r7, r7, r3
    add r3, r0, r5
    addi r0, r7, 0x30
    stb r0, 0x0(r6)
    bdnz lbl_800839C8
    andi. r4, r4, 0x1
    beq lbl_80083A90
lbl_80083A4C:
    mtctr r4
lbl_80083A50:
    mulhw r10, r9, r3
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    subf r6, r11, r5
    srawi r7, r10, 2
    addi r11, r11, 0x1
    srwi r8, r7, 31
    srawi r0, r10, 2
    add r7, r7, r8
    mulli r7, r7, 0xa
    srwi r5, r0, 31
    subf r7, r7, r3
    add r3, r0, r5
    addi r0, r7, 0x30
    stb r0, 0x0(r6)
    bdnz lbl_80083A50
lbl_80083A90:
    lwz r4, lbl_80277108(r13)
    li r5, 0x0
    lwz r3, 0x2c(r4)
    addi r0, r3, 0x1
    stw r0, 0x2c(r4)
    stb r5, 0x0(r3)
    bl clear_next_text_buffer_byte
lbl_80083AAC:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void set_text() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r4, r4, lbl_8022342C@l
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r0, 0x3c(r4)
    cmpwi r0, 0x0
    bne lbl_80083B80
    lwz r4, lbl_80277108(r13)
    cmplwi r4, 0x0
    beq lbl_80083B80
    lwz r0, 0x2c(r4)
    cmplwi r0, 0x0
    beq lbl_80083B80
    bl strlen
    lwz r5, lbl_80277108(r13)
    mr r31, r3
    li r6, 0x9d
    mr r4, r30
    lwz r3, 0x2c(r5)
    addi r0, r3, 0x1
    stw r0, 0x2c(r5)
    stb r6, 0x0(r3)
    lwz r3, lbl_80277108(r13)
    lwz r3, 0x2c(r3)
    mr r30, r3
    bl strcpy
    lwz r6, lbl_80277108(r13)
    li r7, 0x81
    mr r3, r30
    li r4, 0x4
    lwz r0, 0x2c(r6)
    add r5, r31, r0
    addi r0, r5, 0x1
    stw r0, 0x2c(r6)
    lwz r6, lbl_80277108(r13)
    lwz r5, 0x2c(r6)
    addi r0, r5, 0x1
    stw r0, 0x2c(r6)
    stb r7, 0x0(r5)
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r4, lbl_80277108(r13)
    stw r3, 0x2c(r4)
    bl clear_next_text_buffer_byte
lbl_80083B80:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void set_text_p() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r4, r4, lbl_8022342C@l
    lwz r0, 0x3c(r4)
    cmpwi r0, 0x0
    bne lbl_80083BFC
    lwz r4, lbl_80277108(r13)
    cmplwi r4, 0x0
    beq lbl_80083BFC
    lwz r6, 0x2c(r4)
    cmplwi r6, 0x0
    beq lbl_80083BFC
    addi r0, r6, 0x1
    li r5, 0x81
    stw r0, 0x2c(r4)
    li r4, 0x4
    stb r5, 0x0(r6)
    lwz r5, lbl_80277108(r13)
    lwz r5, 0x2c(r5)
    bl set_text_data
    lwz r4, lbl_80277108(r13)
    stw r3, 0x2c(r4)
    bl clear_next_text_buffer_byte
lbl_80083BFC:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void clear_next_text_buffer_byte() {
    nofralloc
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x3c(r3)
    cmpwi r0, 0x0
    bnelr
    lwz r3, lbl_80277108(r13)
    cmplwi r3, 0x0
    beqlr
    lwz r3, 0x2c(r3)
    cmplwi r3, 0x0
    beqlr
    li r0, 0x0
    stb r0, 0x0(r3)
    blr
}

asm void set_text_data() {
    nofralloc
    clrlwi r0, r4, 24
    cmplwi r0, 0x4
    ble lbl_80083C54
    li r4, 0x4
lbl_80083C54:
    clrlwi r6, r4, 24
    subic. r6, r6, 0x1
    add r7, r5, r6
    addi r6, r6, 0x1
    blt lbl_80083CD8
    srwi. r0, r6, 3
    mtctr r0
    beq lbl_80083CC4
lbl_80083C74:
    stb r3, 0x0(r7)
    srwi r3, r3, 8
    stb r3, -0x1(r7)
    srwi r3, r3, 8
    stb r3, -0x2(r7)
    srwi r3, r3, 8
    stb r3, -0x3(r7)
    srwi r3, r3, 8
    stb r3, -0x4(r7)
    srwi r3, r3, 8
    stb r3, -0x5(r7)
    srwi r3, r3, 8
    stb r3, -0x6(r7)
    srwi r3, r3, 8
    stb r3, -0x7(r7)
    srwi r3, r3, 8
    subi r7, r7, 0x8
    bdnz lbl_80083C74
    andi. r6, r6, 0x7
    beq lbl_80083CD8
lbl_80083CC4:
    mtctr r6
lbl_80083CC8:
    stb r3, 0x0(r7)
    srwi r3, r3, 8
    subi r7, r7, 0x1
    bdnz lbl_80083CC8
lbl_80083CD8:
    clrlwi r0, r4, 24
    add r3, r5, r0
    blr
}

asm void read_bytes() {
    nofralloc
    clrlwi r0, r4, 24
    li r5, 0x0
    cmplwi r0, 0x4
    ble lbl_80083CF8
    li r4, 0x4
lbl_80083CF8:
    clrlwi. r0, r4, 24
    li r4, 0x0
    mtctr r0
    ble lbl_80083D28
lbl_80083D08:
    cmpwi r4, 0x0
    beq lbl_80083D14
    slwi r5, r5, 8
lbl_80083D14:
    lbz r0, 0x0(r3)
    addi r4, r4, 0x1
    addi r3, r3, 0x1
    or r5, r5, r0
    bdnz lbl_80083D08
lbl_80083D28:
    mr r3, r5
    blr
}

asm void fn_80083D30() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    li r0, 0x0
    stw r31, 0xc(r1)
    mr r31, r3
    stw r0, lbl_80277108(r13)
    lwz r4, 0x0(r3)
    cmplwi r4, 0x0
    beq lbl_80083D64
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
lbl_80083D64:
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

asm void fn_80083D88() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    stw r30, lbl_80277108(r13)
    beq lbl_80083DE4
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    stw r3, 0x0(r30)
    mr r5, r31
    li r4, 0x0
    stw r31, 0x4(r30)
    lwz r0, 0x0(r30)
    stw r0, 0x28(r30)
    lwz r0, 0x28(r30)
    stw r0, 0x2c(r30)
    lwz r3, 0x2c(r30)
    bl memset
    b lbl_80083DF8
lbl_80083DE4:
    li r0, 0x0
    stw r0, 0x2c(r30)
    stw r0, 0x28(r30)
    stw r0, 0x0(r30)
    stw r0, 0x4(r30)
lbl_80083DF8:
    li r7, 0x0
    lis r4, lbl_8020AC60@ha
    stw r7, 0x8(r30)
    lis r3, lbl_8020AE24@ha
    lfs f0, lbl_802792C0(r2)
    addi r6, r4, lbl_8020AC60@l
    addi r0, r3, lbl_8020AE24@l
    li r3, 0x10
    stfs f0, 0x18(r30)
    li r4, 0x10
    li r5, 0x0
    stfs f0, 0x14(r30)
    stfs f0, 0x10(r30)
    stfs f0, 0xc(r30)
    stw r7, 0x1c(r30)
    stw r6, 0x20(r30)
    stw r0, 0x24(r30)
    stb r7, 0x33(r30)
    stb r7, 0x37(r30)
    stb r7, 0x36(r30)
    stb r7, 0x35(r30)
    bl fn_80084280
    li r3, -0x1
    bl fn_800841F8
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (01/10/26 08:26) — T5.46: C del port de las pantallas de texto y del búfer de órdenes de texto
 * (0x8007F7E0-0x80083E70), escrito desde el asm: cámaras 2D (fn_8007FE60, una por pantalla de lbl_8020ADB4, con
 * datos de 0xC B: +0 flags, +4 número, +8/+0xA desplazamiento), GObj de capa 2D (fn_800804F8) y de texto
 * (fn_80080560 + fn_80083D88/fn_80083D30: texto en curso lbl_80277108, 0x38 B, búfer de órdenes en +0x28/+0x2C), y
 * la orden 0x99 (recorte) del búfer (fn_800828E8 con set_text_data/clear_next_text_buffer_byte). Nada de esto se
 * escribe mientras m_game procesa mandos atrasados (GameState.padQueue != 0). El dibujo con GX queda para F7. */
#include "game/game.h"
#include "game/gobj.h"
#include "game/slib.h"
#include <string.h>

extern gu32 lbl_802770FC;           /* objeto 2D en curso */
extern gu32 lbl_80277100;
extern gu32 lbl_80277108;           /* texto en curso (0x38 B) */
extern u8 lbl_802015F0[];           /* cámara 2D: +0x44 WObjDesc del ojo, +0x58 del punto de mira, +0x6C CObjDesc */
extern u8 lbl_8020AC60[];
extern u8 lbl_8020AE24[];
extern u8 lbl_80277AC3;             /* tipo de objeto de GObj para CObj */
extern const gf32 lbl_802792C0;     /* 0.0 */
s32 HSD_CObjSetCurrent(void* cobj);
void HSD_CObjEndCurrent(void);
void fn_801D91B4(HSD_GObj* camera, u32 pass_mask);
void fn_801D8E70(HSD_GObj* gobj, u8 kind, void* obj);
void fn_801D86B8(HSD_GObj* gobj, void* cb, u8 priority);
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
void fn_801D8F38(HSD_GObj* gobj, u8 kind, void* remove, void* data);
void* fn_80086D70(void* desc, void* eye, void* interest);
void fn_80087B3C(void* gobj);
s32 fn_8007F5B0(s32 mask);
s32 fn_8007F5DC(s32 f);
void fn_8007C440(void* gobj);
void fn_80084280(u8 a, u8 b, u8 c);
void fn_800841F8(u32 rgba);

void fn_8007FDE8(void* p);
void fn_8007FE1C(void* p, s32 a, s32 b);
void fn_8007FE50(void);
u32 fn_8007FE60(s32 i, s32 a, s32 b, s32 size);
void fn_80080014(void* gobj, int pass);
void fn_80080084(void* p);
void fn_800800B0(void* d, s32 i);
void fn_80080484(u32 h, s32 i, s32 x, s32 y);
void fn_800804A0(u32 h, s32 i, u32 mask);
void fn_800804C0(u32 h, s32 i, u32 flags);
void fn_800804E0(u32 h, s32 i, s32 x);
void fn_800804F8(s32 a, s32 b);
void fn_80080560(s32 a, s32 b);
void fn_80080624(void* gobj, int pass);
void fn_80080740(void* gobj, int pass);
void fn_800824EC(u16 tex, s16 x, s16 y, s32 rot, u32 rgba, s16 w, s16 h, u32 uv);
void fn_800828E8(s16 x0, s16 x1, s16 y0, s16 y1);
void set_text_properties(s32 x);
void fn_80082FC4(u8 f);
void clear_next_text_buffer_byte(void* t);
u8* set_text_data(u32 val, u8 n, u8* p);
void fn_80083D30(void* t);
void fn_80083D88(void* t, u32 size);

#define W32(p, o)  (((gu32*)((u8*)(p) + (o)))->v)
#define H16(p, o)  (((gs16*)((u8*)(p) + (o)))->v)
#define F32(p, o)  (((gf32*)((u8*)(p) + (o)))->v)
#define TXT()      DP(u8, lbl_80277108.v)
/* datos de la cámara 2D de un GObj de pantalla */
#define SCR(h)     DP(u8, DP(HSD_GObj, (h))->user_data)
/* RKO (01/10/26 08:47) — T5.46: escribir en el búfer de órdenes del texto en curso n bytes big-endian / un byte */
#define TXT_PUT(v, n) (W32(TXT(), 0x2C) = GADDR(set_text_data((u32)(v), (n), DP(u8, W32(TXT(), 0x2C)))))
#define TXT_BYTE(b)                                \
    do {                                           \
        u8* q_ = DP(u8, W32(TXT(), 0x2C));         \
        W32(TXT(), 0x2C) = GADDR(q_) + 1;          \
        *q_ = (u8)(b);                             \
    } while (0)

/* RKO (01/10/26 08:47) — T5.46: liberación de la pantalla de texto de txtscr.c (tipo 0xE0 de GObj) */
void fn_8007FDE8(void* p) {
    lbl_80277100.v = 0;
    SLIB_M_Free(GADDR(lbl_80222BA8), p);
}

/* RKO (01/10/26 08:47) — T5.46: iniciar la pantalla de texto p (0x14 B) de txtscr.c como la actual: +0 = b, +8 = a,
 * resto a 0 (la llama fn_8007F6E0 con r3 = los datos recién reservados) */
void fn_8007FE1C(void* p, s32 a, s32 b) {
    W32(p, 0) = (u32)b;
    W32(p, 4) = 0;
    W32(p, 8) = a != 0 ? (u32)a : 0;
    W32(p, 0x10) = 0;
    W32(p, 0xC) = 0;
    lbl_80277100.v = GADDR(p);
}

void fn_8007FE50(void) {
    lbl_802770FC.v = 0;
    lbl_80277100.v = 0;
}

/* cámara 2D de la pantalla i: GObj 0x4000 con el CObj de los descriptores de lbl_802015F0 (copiados a la pila, como
 * el asm), datos de 0xC B, callback fn_80080014 con prioridad a y máscara de gx_link (b:size) en gxlink_prios */
u32 fn_8007FE60(s32 i, s32 a, s32 b, s32 size) {
    u8 eye[0x14] __attribute__((aligned(4)));
    u8 interest[0x14] __attribute__((aligned(4)));
    u8 desc[0x40] __attribute__((aligned(4)));
    HSD_GObj* g;
    void* cobj;
    void* d;

    memcpy(eye, lbl_802015F0 + 0x44, sizeof(eye));
    memcpy(interest, lbl_802015F0 + 0x58, sizeof(interest));
    memcpy(desc, lbl_802015F0 + 0x6C, sizeof(desc));
    g = fn_801D7D88(0x4000, 0, 0);
    cobj = fn_80086D70(desc, eye, interest);
    fn_801D8E70(g, lbl_80277AC3, cobj);
    d = F_LoadMalloc(lbl_80222BA8, 0xC);
    fn_800800B0(d, i);
    fn_801D8F38(g, 0xE0, GFNP(fn_80080084), d);
    fn_801D86B8(g, GFNP(fn_80080014), (u8)a);
    W32(g, 0x24) = (u32)size;
    W32(g, 0x20) = (u32)b;
    GObj_CreateProcWithCallback(g, GFNP(fn_80087B3C), 0);
    return GADDR(g);
}

/* callback GX de la cámara 2D (el pase no se usa): sin el flag 1 de sus datos, dibuja sus gx_link y el pase 2D con
 * el flag 1 de la pantalla de texto puesto */
void fn_80080014(void* gobj, int pass) {
    HSD_GObj* g = (HSD_GObj*)gobj;

    (void)pass;
    if (W32(DP(u8, g->user_data), 0) & 1) return;
    if (HSD_CObjSetCurrent(DP(void, g->hsd_obj)) == 0) return;
    fn_801D91B4(g, 7);
    HSD_CObjEndCurrent();
    fn_8007F5DC(1);
    fn_8007C440(gobj);
    fn_8007F5B0(-2);
}

void fn_80080084(void* p) { SLIB_M_Free(GADDR(lbl_80222BA8), p); }

void fn_800800B0(void* d, s32 i) {
    W32(d, 0) = 0;
    W32(d, 4) = (u32)i;
    H16(d, 0xA) = 0;
    H16(d, 8) = 0;
}

/* desplazamiento (x, y) de la cámara 2D h si es la pantalla i */
void fn_80080484(u32 h, s32 i, s32 x, s32 y) {
    u8* d = SCR(h);

    if ((s32)W32(d, 4) != i) return;
    H16(d, 8) = (s16)x;
    H16(d, 0xA) = (s16)y;
}

void fn_800804A0(u32 h, s32 i, u32 mask) {
    u8* d = SCR(h);

    if ((s32)W32(d, 4) != i) return;
    W32(d, 0) &= mask;
}

void fn_800804C0(u32 h, s32 i, u32 flags) {
    u8* d = SCR(h);

    if ((s32)W32(d, 4) != i) return;
    W32(d, 0) |= flags;
}

/* flags de la cámara 2D h si es la pantalla i */
void fn_800804E0(u32 h, s32 i, s32 x) {
    u8* d = SCR(h);

    if ((s32)W32(d, 4) != i) return;
    W32(d, 0) = (u32)x;
}

/* GObj de capa 2D (clase 0xB000) dibujado por fn_80080624 en el gx_link b (a no se usa) */
void fn_800804F8(s32 a, s32 b) {
    HSD_GObj* g;

    (void)a;
    g = fn_801D7D88(0xB000, 0x28, 0xFF);
    fn_801D8520(g, GFNP(fn_80080624), (u8)b, 0xF7);
    GObj_CreateProcWithCallback(g, GFNP(fn_80087B3C), 0);
}

/* GObj del texto (clase 0xB000) con un búfer de órdenes de a B, dibujado por fn_80080740 en el gx_link b; solo si no
 * hay texto en curso */
void fn_80080560(s32 a, s32 b) {
    HSD_GObj* g;
    void* t;

    if (lbl_80277108.v != 0) return;
    g = fn_801D7D88(0xB000, 0x28, 0xFF);
    t = F_LoadMalloc(lbl_80222BA8, 0x38);
    fn_80083D88(t, (u32)a);
    fn_801D8F38(g, 0xE3, GFNP(fn_80083D30), t);
    fn_801D8520(g, GFNP(fn_80080740), (u8)b, 0xF7);
    GObj_CreateProcWithCallback(g, GFNP(fn_80087B3C), 0);
}

/* RKO (02/10/26 17:49) — T5.48: dibujo por frame de las capas 2D y del texto (callbacks GX de fn_800804F8 y
 * fn_80080560), escrito desde el asm. Las capas son las 8 listas de objetos 2D de lbl_8022B168 (+0xC: cabeza de cada
 * una; objeto: +0 siguiente, +4 flags, 0x4000 = «z desde el plano lejano», ver TexObj en tex2d.c). */
extern u8 lbl_8022B168[];           /* registro de texturas: capas head[8] +0xC, tail[8] +0x2C */
extern u8 lbl_8020ADC4[];           /* descriptor de vértices 2D (0x60 B) para fn_80086910 */
extern gu32 lbl_802770F0;           /* estado GX sucio: 0x20 tabla de swap, 0x40 TEV indirecto (0x10/0x80 se limpian) */
void fn_80086910(void* desc);
void handle_tex_obj(void* o, void* cobj);
void HSD_StateInvalidate(int what);
void GXSetTevSwapModeTable(int id, int r, int g, int b, int a);
void GXSetTevSwapMode(int stage, int ras_sel, int tex_sel);
void GXSetTevDirect(int stage);
void* fn_80085B2C(s32 cmd); /* T5.46: devuelve un puntero (code_800854d0.c) */
void fn_80083F98(u8 font);
void fn_80083F4C(u8 a);
void fn_80080908(void* gobj, s32 flag);
void read_text_buffer(void* gobj, s32 flag);
u8* fn_800810A0(void* t, u8* p, u8 mode, void* cobj, s32 flag);
u8* read_text_opcode(void* t, u8* p, u8 mode, void* cobj, s32 flag);

/* RKO (02/10/26 17:49) — T5.48: fin del pase 2D (también en fn_8007C638): invalidar el estado de HSD, olvidar los
 * bits 0x10/0x80 y deshacer la tabla de swap (0x20) y el TEV indirecto (0x40) si se tocaron */
static void layer2d_reset_state(void) {
    HSD_StateInvalidate(-1);
    lbl_802770F0.v &= ~0x90u;
    if (lbl_802770F0.v & 0x20) {
        GXSetTevSwapModeTable(0, 0, 1, 2, 3);
        GXSetTevSwapMode(0, 0, 0);
        lbl_802770F0.v &= ~0x20u;
    }
    if (lbl_802770F0.v & 0x40) {
        GXSetTevDirect(0);
        lbl_802770F0.v &= ~0x40u;
    }
}

/* RKO (02/10/26 17:49) — T5.48: callback GX del GObj de capa 2D: en el pase 2, por cada capa (descriptor de vértices
 * 2D, matriz 0) dibuja sus objetos con el flag 0x4000 (la cabeza se lee antes de preparar GX, como el asm) */
void fn_80080624(void* gobj, int pass) {
    u32 i, o;

    (void)gobj;
    if ((u32)pass != 2) return;
    for (i = 0; i < 8; i++) {
        o = W32(lbl_8022B168, 0xC + i * 4);
        fn_80086910(lbl_8020ADC4);
        GXSetCurrentMtx(0);
        for (; o != 0; o = W32(DP(u8, o), 0)) {
            if (W32(DP(u8, o), 4) & 0x4000) handle_tex_obj(DP(void, o), HSD_CObjGetCurrent());
        }
    }
    layer2d_reset_state();
}

/* RKO (02/10/26 17:49) — T5.48: callback GX del GObj del texto: en el pase 2 dibuja las capas 2D sin el flag 0x4000;
 * antes de la capa 5, el búfer de órdenes del texto (fn_80080908 y read_text_buffer con 0); tras la 7, con el bit 31
 * de las flags del texto (+8), una segunda lectura con 1. Copias de pantalla (fn_80085B2C 0xA y 9) tras la capa 5 si
 * no hay bits 0xC, tras la 0 con el 0x8 y al final (0xA solo con el 0x4) */
void fn_80080740(void* gobj, int pass) {
    u8* t;
    u32 i, o;

    if ((u32)pass != 2) return;
    t = DP(u8, ((HSD_GObj*)gobj)->user_data);
    fn_80086910(lbl_8020ADC4);
    GXSetCurrentMtx(0);
    for (i = 0; i < 8; i++) {
        o = W32(lbl_8022B168, 0xC + i * 4);
        if (i == 5) {
            fn_80080908(gobj, 0);
            read_text_buffer(gobj, 0);
            fn_80086910(lbl_8020ADC4);
        }
        for (; o != 0; o = W32(DP(u8, o), 0)) {
            if (!(W32(DP(u8, o), 4) & 0x4000)) handle_tex_obj(DP(void, o), HSD_CObjGetCurrent());
        }
        if (i == 7 && (W32(t, 8) & 0x80000000u)) {
            read_text_buffer(gobj, 1);
            fn_80086910(lbl_8020ADC4);
        }
        if (i == 5) {
            if (!(W32(t, 8) & 0xC)) {
                fn_80085B2C(0xA);
                fn_80085B2C(9);
            }
        } else if (i == 0) {
            if (W32(t, 8) & 0x8) {
                fn_80085B2C(0xA);
                fn_80085B2C(9);
            }
        }
    }
    if (W32(t, 8) & 0x4) fn_80085B2C(0xA);
    fn_80085B2C(9);
    layer2d_reset_state();
}

/* RKO (02/10/26 17:49) — T5.48: primera pasada del búfer de órdenes del texto del GObj (solo con flag 0): vaciar la
 * caché de datos del búfer, preparar GX (descriptor de vértices del texto +0x24, matriz 0, su fuente +0x33, modo 0x16)
 * e interpretar las órdenes con fn_800810A0 hasta el 0 final */
void fn_80080908(void* gobj, s32 flag) {
    u8* t = DP(u8, ((HSD_GObj*)gobj)->user_data);
    u8* p = DP(u8, W32(t, 0x28));

    if (p == NULL) return;
    if (flag != 0) return;
    DCFlushRange(p, W32(t, 4));
    fn_80086910(DP(void, W32(t, 0x24)));
    GXSetCurrentMtx(0);
    fn_80083F98(t[0x33]);
    fn_80083F4C(0x16);
    while (*p != 0) p = fn_800810A0(t, p, 0, HSD_CObjGetCurrent(), flag);
}

/* RKO (02/10/26 17:49) — T5.48: lo mismo que fn_80080908 con read_text_opcode y cualquier flag (0: pasada normal; 1:
 * la segunda, tras la última capa) */
void read_text_buffer(void* gobj, s32 flag) {
    u8* t = DP(u8, ((HSD_GObj*)gobj)->user_data);
    u8* p = DP(u8, W32(t, 0x28));

    if (p == NULL) return;
    DCFlushRange(p, W32(t, 4));
    fn_80086910(DP(void, W32(t, 0x24)));
    GXSetCurrentMtx(0);
    fn_80083F98(t[0x33]);
    fn_80083F4C(0x16);
    while (*p != 0) p = read_text_opcode(t, p, 0, HSD_CObjGetCurrent(), flag);
}

/* RKO (04/10/26 11:13) — T5.53: intérprete de la primera pasada del búfer de órdenes del texto (fn_800810A0, el que
 * llama fn_80080908) y sus ayudantes de la TU (fn_800800C8, fn_800822E0, read_bytes), escritos desde el asm. Esta
 * pasada solo ejecuta el recorte (0x99), los cuadros 2D (0xA0, dibujados al momento) y los flags de los cuadros
 * (0xA2); las demás órdenes se saltan por su tamaño (las interpreta read_text_opcode). */
#include "guest/ppcfp.h"
extern gs8 lbl_802770F8;            /* flags extra de los cuadros 0xA0 (los pone la orden 0xA2; lbz + extsb) */
extern u8 lbl_8024B1C0[];           /* HSD_VIData: rmode en +0 (u16: +4 fbWidth, +6 efbHeight, +0xE viWidth, +0x10
                                     * viHeight) */
extern gu32 lbl_80277138;           /* recorte guardado por la orden 0x99: alto */
extern gu32 lbl_8027713C;           /* ancho */
extern gu32 lbl_80277140;           /* arriba */
extern gu32 lbl_80277144;           /* izquierda */
extern const gf32 lbl_80279300;     /* 1.0 */
extern const gf32 lbl_8027930C;     /* 360/65536 (0x3BB40000): grados por unidad de giro */
void GXSetScissor(u32 left, u32 top, u32 wd, u32 ht);
void GXGetScissor(u32* left, u32* top, u32* wd, u32* ht);
void* fn_8008515C(s32 size, u32 count);   /* tex2d.c: reservar del búfer de objetos 2D del frame */
void set_tex_id(void* o, s16 id);         /* tex2d.c (TexObj*) */
void fn_80084F8C(void* o, s32 f);
void fn_80084F48(void* o, s16 x, s16 y);
void _set_rgba(void* o, u32 c);
void _set_tex_stretch(void* o, s16 w, s16 h);
void fn_80084FAC(void* o, u8 a, u8 b, u8 c);
void fn_80084E64(void* o, s8 axis, f32 v);
void fn_800800C8(s16 x0, s16 x1, s16 y0, s16 y1);
s32 fn_800822E0(void* t, s32 flag);
u32 read_bytes(u8* p, u8 n);

#define VI_U16(o) (((gu16*)(lbl_8024B1C0 + (o)))->v) /* lhz */

/* RKO (04/10/26 11:13) — T5.53: orden 0x99 (recorte) con las coordenadas de pantalla (x0, y0)-(x1, y1). Con x1 = 0
 * restaura el recorte guardado; si no, guarda el actual (GXGetScissor) y recorta escalando al EFB: x por
 * fbWidth/viWidth, y por efbHeight/viHeight. Todo en simple como el asm (fdivs, fmuls, fsubs) y a u32 con
 * __cvt_fp2unsigned. */
void fn_800800C8(s16 x0, s16 x1, s16 y0, s16 y1) {
    f32 sx, sy, l, tp;
    u32 h, w, top;

    if (x1 == 0) {
        GXSetScissor(lbl_80277144.v, lbl_80277140.v, lbl_8027713C.v, lbl_80277138.v);
        return;
    }
    sx = (f32)VI_U16(4) / (f32)VI_U16(0xE);
    sy = (f32)VI_U16(6) / (f32)VI_U16(0x10);
    l = PPC_FMULS((f32)x0, sx);
    tp = PPC_FMULS((f32)y0, sy);
    GXGetScissor((u32*)(void*)&lbl_80277144, (u32*)(void*)&lbl_80277140, (u32*)(void*)&lbl_8027713C,
                 (u32*)(void*)&lbl_80277138);
    h = PPC_FP2U(PPC_FMULS((f32)y1, sy) - tp);
    w = PPC_FP2U(PPC_FMULS((f32)x1, sx) - l);
    top = PPC_FP2U(tp);
    GXSetScissor(PPC_FP2U(l), top, w, h);
}

/* RKO (04/10/26 11:13) — T5.53: una orden del búfer de texto en la primera pasada; devuelve la siguiente. El código
 * es el byte de la orden + mode (en int: puede pasar de 0xFF, y entonces se salta 1 B). cobj no se usa (el cuadro 0xA0
 * pide HSD_CObjGetCurrent). Tamaños de las órdenes que se saltan: los del asm, caso a caso. */
u8* fn_800810A0(void* t, u8* p, u8 mode, void* cobj, s32 flag) {
    (void)cobj;
    switch (*p + mode) {
    case 0: /* fin: no avanza */
        break;
    case 0x81: case 0x87: case 0x8B: case 0x8F: case 0x90: case 0x91:
        p += 5;
        break;
    case 0x82: /* cadena con su longitud en p[1] */
        p += p[1] + 3;
        break;
    case 0x83: case 0x88: case 0x92:
        p += 4;
        break;
    case 0x84: case 0x9E: case 0x9F:
        p += 3;
        break;
    case 0x85: case 0x89: case 0x8A: case 0x8C: case 0x8D: case 0x8E:
        p += 2;
        break;
    case 0x86:
        p += 0xE;
        break;
    case 0x93: case 0x94: case 0x95: case 0x96: case 0x97: case 0x98:
        p += 9;
        break;
    case 0x99: { /* recorte: x0, x1, y0, y1 (2 B con signo; se leen de atrás adelante, como el asm) */
        s16 y1 = (s16)read_bytes(p + 7, 2);
        s16 y0 = (s16)read_bytes(p + 5, 2);
        s16 x1 = (s16)read_bytes(p + 3, 2);

        fn_800800C8((s16)read_bytes(p + 1, 2), x1, y0, y1);
        p += 9;
        break;
    }
    case 0x9A:
        p += 0x19;
        break;
    case 0x9C:
        p += 0x12;
        break;
    case 0x9D: /* cadena terminada en 0 */
        p += strlen((const char*)p + 1) + 2;
        break;
    case 0xA0: { /* cuadro 2D (formato de fn_800824EC): objeto del búfer del frame, sin capa, dibujado ya */
        u8* o = (u8*)fn_8008515C(0x34, 1); /* el asm no mira NULL (búfer lleno): en la consola también caería */
        s16 a, b;

        W32(o, 0) = 0;
        o[8] = 0;
        o[9] = 0;
        H16(o, 0xE) = 0;
        W32(o, 0x1C) = 0;
        F32(o, 0x24) = lbl_80279300.v;
        F32(o, 0x28) = lbl_802792C0.v;
        F32(o, 0x2C) = lbl_802792C0.v;
        F32(o, 0x30) = lbl_802792C0.v;
        set_tex_id(o, (u16)read_bytes(p + 1, 2));
        fn_80084F8C(o, lbl_802770F8.v | 0x900);
        b = (s16)read_bytes(p + 5, 2);
        a = (s16)read_bytes(p + 3, 2);
        fn_80084F48(o, a, b);
        _set_rgba(o, read_bytes(p + 7, 4));
        b = (s16)read_bytes(p + 0xD, 2);
        a = (s16)read_bytes(p + 0xB, 2);
        _set_tex_stretch(o, a, b);
        fn_80084FAC(o, p[0xF], p[0x10], p[0x11]);
        fn_80084E64(o, 0x7A, PPC_FMULS(lbl_8027930C.v, (f32)read_bytes(p + 0x12, 2)));
        fn_80086910(lbl_8020ADC4);
        if (!(W32(o, 4) & 0x4000)) handle_tex_obj(o, HSD_CObjGetCurrent());
        fn_80086910(DP(void, W32(t, 0x24)));
        fn_80083F98(((u8*)t)[0x33]);
        p += 0x14;
        break;
    }
    case 0xA1:
        p += 0x14;
        break;
    case 0xA2: /* flags de los cuadros, si la orden es de esta pasada */
        if (fn_800822E0(t, flag) != 0) lbl_802770F8.v = (s8)p[1];
        p += 2;
        break;
    default: /* 0x01-0x80, 0x9B y desde 0xA3 */
        p += 1;
        break;
    }
    return p;
}

/* RKO (04/10/26 12:11) — T5.53: segunda pasada del búfer de órdenes del texto (read_text_opcode, la que llama
 * read_text_buffer), escrita desde el asm: la que dibuja. Antes de cada orden sincroniza la fuente del sistema: si el
 * texto pide una (bits 0x30 de sus flags +8; 0x10 = la de la IPL) y no hay ninguna (lbl_8027710C), la carga
 * (fn_8007B890 + fn_8007B88C); con el bit 0x80 y fuente del sistema, fn_8007B80C dice si basta con quitar el 0x80 o
 * hay que quitar también los 0x70. Las órdenes que miran fn_800822E0 solo actúan en su pasada; 0x8F-0x91, 0x98, 0x99 y
 * 0x9D actúan siempre; 0xA0 (cuadro de la primera pasada) y 0xA2 solo se saltan. Los tamaños son los del asm. */
extern gu32 lbl_8027710C;           /* fuente del sistema: 0x10 la de la IPL (ROM), 0x20 cargada */
extern gu32 lbl_8020ADB4[4];        /* GObj de las 4 pantallas de texto (0 = sin pantalla) */
void fn_8007B890(s32 x);
void fn_8007B88C(void);
s32 fn_8007B80C(void);
void fn_8007AF1C(void* t, u8* p, void* cobj);
void fn_8008422C(u8 a, u8 b);
void fn_80084218(u8 a);
void fn_800843B0(s32 idx, void* tex, u32 flags, void* extra);
void fn_800841C4(s32 r, s32 g, s32 b);
void fn_8008419C(s32 a);
void fn_80084358(s32 f);
void fn_800842F8(s32 mask);
void fn_800842DC(s32 f);
void fn_80083F74(u8 r, u8 g, u8 b);
void fn_80080D68(void* t, const u8* s, void* cobj);
void fn_800802A0(s16 x0, s16 x1, s16 y0, s16 y1);
void fn_80080434(u32 g, s16 l, s16 r, s16 t, s16 b);

/* RKO (04/10/26 12:11) — T5.53: cuadro 2D de las órdenes 0x9C (flags 0, sin giro, 0x12 B) y 0xA1 (flags 0x900 y giro
 * en p+0x12, 0x14 B), con el formato de fn_800824EC; igual que el 0xA0 de fn_800810A0 */
static void text_opcode_quad(void* t, u8* p, s32 flags, int rot) {
    u8* o = (u8*)fn_8008515C(0x34, 1); /* sin mirar NULL, como el asm */
    s16 a, b;

    W32(o, 0) = 0;
    o[8] = 0;
    o[9] = 0;
    H16(o, 0xE) = 0;
    W32(o, 0x1C) = 0;
    F32(o, 0x24) = lbl_80279300.v;
    F32(o, 0x28) = lbl_802792C0.v;
    F32(o, 0x2C) = lbl_802792C0.v;
    F32(o, 0x30) = lbl_802792C0.v;
    set_tex_id(o, (u16)read_bytes(p + 1, 2));
    fn_80084F8C(o, flags);
    b = (s16)read_bytes(p + 5, 2);
    a = (s16)read_bytes(p + 3, 2);
    fn_80084F48(o, a, b);
    _set_rgba(o, read_bytes(p + 7, 4));
    b = (s16)read_bytes(p + 0xD, 2);
    a = (s16)read_bytes(p + 0xB, 2);
    _set_tex_stretch(o, a, b);
    fn_80084FAC(o, p[0xF], p[0x10], p[0x11]);
    if (rot) fn_80084E64(o, 0x7A, PPC_FMULS(lbl_8027930C.v, (f32)read_bytes(p + 0x12, 2)));
    fn_80086910(lbl_8020ADC4);
    if (!(W32(o, 4) & 0x4000)) handle_tex_obj(o, HSD_CObjGetCurrent());
    fn_80086910(DP(void, W32(t, 0x24)));
    fn_80083F98(((u8*)t)[0x33]);
}

/* RKO (04/10/26 12:11) — T5.53: una orden del búfer de texto en la segunda pasada; devuelve la siguiente. Mismo árbol
 * de códigos que fn_800810A0 (byte + mode en int). Cadenas (0x81: puntero de 4 B; 0x82: en línea con su longitud en
 * p[1]): con fuente del sistema (bits 0x30) las dibuja fn_8007AF1C y si no fn_80080D68. Cursor: +0xC/+0x10 x/y y
 * +0x14/+0x18 x/y de principio de línea; 0x9A guarda los cuatro (y el enlace +0x1C) en sus 0x14 B de datos y 0x9B
 * los restaura desde +0x1C (pila de cursores dentro del propio búfer). */
#define TXT_PASS() (fn_800822E0(t, flag) != 0)
u8* read_text_opcode(void* t, u8* p, u8 mode, void* cobj, s32 flag) {
    s32 i;

    if ((W32(t, 8) & 0x30) && !(lbl_8027710C.v & 0x30)) {
        fn_8007B890((W32(t, 8) & 0x10) ? 0 : 1);
        fn_8007B88C();
    }
    if ((W32(t, 8) & 0x80) && (lbl_8027710C.v & 0x30)) {
        if (fn_8007B80C() != 0) W32(t, 8) &= ~0x80u;
        else W32(t, 8) &= ~0xF0u;
    }
    switch (*p + mode) {
    case 0: /* fin: no avanza */
        break;
    case 0x81: /* cadena por puntero (4 B) */
        if (TXT_PASS()) {
            if (W32(t, 8) & 0x30) fn_8007AF1C(t, DP(u8, read_bytes(p + 1, 4)), cobj);
            else fn_80080D68(t, DP(u8, read_bytes(p + 1, 4)), cobj);
        }
        p += 5;
        break;
    case 0x82: /* cadena en línea: longitud en p[1] (leída después de dibujar, como el asm) */
        if (TXT_PASS()) {
            if (W32(t, 8) & 0x30) fn_8007AF1C(t, p + 2, cobj);
            else fn_80080D68(t, p + 2, cobj);
        }
        p += p[1] + 3;
        break;
    case 0x83: /* avance, alto de línea y z (el asm los pasa con extsb; los callees se quedan con el byte) */
        if (TXT_PASS()) fn_80084280(p[1], p[2], p[3]);
        p += 4;
        break;
    case 0x84: /* avance y alto de línea */
        if (TXT_PASS()) fn_8008422C(p[1], p[2]);
        p += 3;
        break;
    case 0x85: /* z */
        if (TXT_PASS()) fn_80084218(p[1]);
        p += 2;
        break;
    case 0x86: /* fuente p[1]: textura (4 B en p+2), rejilla (el byte p[6]) y tabla de anchos (4 B en p+0xA) */
        if (TXT_PASS()) {
            u32 extra = read_bytes(p + 0xA, 4);

            fn_800843B0(p[1], DP(void, read_bytes(p + 2, 4)), p[6], DP(void, extra));
        }
        p += 0xE;
        break;
    case 0x87: /* rgba del glifo */
        if (TXT_PASS()) fn_800841F8(read_bytes(p + 1, 4));
        p += 5;
        break;
    case 0x88: /* rgb del glifo */
        if (TXT_PASS()) fn_800841C4(p[1], p[2], p[3]);
        p += 4;
        break;
    case 0x89: /* alfa del glifo */
        if (TXT_PASS()) fn_8008419C(p[1]);
        p += 2;
        break;
    case 0x8A: /* fuente */
        if (TXT_PASS()) fn_80083F98(p[1]);
        p += 2;
        break;
    case 0x8B: /* cursor y principio de línea a (x, y) (2 B con signo cada uno) */
        if (TXT_PASS()) {
            f32 v = (f32)(s16)read_bytes(p + 1, 2);

            F32(t, 0xC) = v;
            F32(t, 0x14) = v;
            v = (f32)(s16)read_bytes(p + 3, 2);
            F32(t, 0x10) = v;
            F32(t, 0x18) = v;
        }
        p += 5;
        break;
    case 0x8C: /* x += p[1] (s8) */
        if (TXT_PASS()) F32(t, 0xC) = F32(t, 0xC) + (f32)(s8)p[1];
        p += 2;
        break;
    case 0x8D: /* y += p[1] (s8) */
        if (TXT_PASS()) F32(t, 0x10) = F32(t, 0x10) + (f32)(s8)p[1];
        p += 2;
        break;
    case 0x8E: /* modo de mezcla */
        if (TXT_PASS()) fn_80083F4C(p[1]);
        p += 2;
        break;
    case 0x8F: /* flags del texto: = (4 B) */
        fn_80084358((s32)read_bytes(p + 1, 4));
        p += 5;
        break;
    case 0x90: /* &= */
        fn_800842F8((s32)read_bytes(p + 1, 4));
        p += 5;
        break;
    case 0x91: /* |= */
        fn_800842DC((s32)read_bytes(p + 1, 4));
        p += 5;
        break;
    case 0x92: /* color de la fuente (rgb) y volver a montarla */
        if (TXT_PASS()) {
            fn_80083F74(p[1], p[2], p[3]);
            fn_80083F98(((u8*)t)[0x33]);
        }
        p += 4;
        break;
    case 0x93: /* viewport y recorte de cada pantalla: l, r, t, b (2 B) más su desplazamiento (+8 x, +0xA y) */
        if (TXT_PASS()) {
            for (i = 0; i < 4; i++) {
                u8* d;
                s16 l, r, tp, b;

                if (lbl_8020ADB4[i].v == 0) continue;
                d = SCR(lbl_8020ADB4[i].v);
                b = (s16)(H16(d, 0xA) + (s16)read_bytes(p + 7, 2));
                tp = (s16)(H16(d, 0xA) + (s16)read_bytes(p + 5, 2));
                r = (s16)(H16(d, 8) + (s16)read_bytes(p + 3, 2));
                l = (s16)(H16(d, 8) + (s16)read_bytes(p + 1, 2));
                fn_80080434(lbl_8020ADB4[i].v, l, r, tp, b);
            }
        }
        p += 9;
        break;
    case 0x94: /* desplazamiento de la pantalla número (4 B): x, y (2 B con signo) */
        if (TXT_PASS()) {
            for (i = 0; i < 4; i++) {
                s16 x, y;

                if (lbl_8020ADB4[i].v == 0) continue;
                y = (s16)read_bytes(p + 7, 2);
                x = (s16)read_bytes(p + 5, 2);
                fn_80080484(lbl_8020ADB4[i].v, (s32)read_bytes(p + 1, 4), x, y);
            }
        }
        p += 9;
        break;
    case 0x95: /* flags de la pantalla número (4 B): = (4 B) */
        if (TXT_PASS()) {
            for (i = 0; i < 4; i++) {
                u32 v;

                if (lbl_8020ADB4[i].v == 0) continue;
                v = read_bytes(p + 5, 4);
                fn_800804E0(lbl_8020ADB4[i].v, (s32)read_bytes(p + 1, 4), (s32)v);
            }
        }
        p += 9;
        break;
    case 0x96: /* |= */
        if (TXT_PASS()) {
            for (i = 0; i < 4; i++) {
                u32 v;

                if (lbl_8020ADB4[i].v == 0) continue;
                v = read_bytes(p + 5, 4);
                fn_800804C0(lbl_8020ADB4[i].v, (s32)read_bytes(p + 1, 4), v);
            }
        }
        p += 9;
        break;
    case 0x97: /* &= */
        if (TXT_PASS()) {
            for (i = 0; i < 4; i++) {
                u32 v;

                if (lbl_8020ADB4[i].v == 0) continue;
                v = read_bytes(p + 5, 4);
                fn_800804A0(lbl_8020ADB4[i].v, (s32)read_bytes(p + 1, 4), v);
            }
        }
        p += 9;
        break;
    case 0x98: { /* viewport: x0, x1, y0, y1 (2 B con signo; de atrás adelante, como el asm) */
        s16 y1 = (s16)read_bytes(p + 7, 2);
        s16 y0 = (s16)read_bytes(p + 5, 2);
        s16 x1 = (s16)read_bytes(p + 3, 2);

        fn_800802A0((s16)read_bytes(p + 1, 2), x1, y0, y1);
        p += 9;
        break;
    }
    case 0x99: { /* recorte: lo mismo con fn_800800C8 */
        s16 y1 = (s16)read_bytes(p + 7, 2);
        s16 y0 = (s16)read_bytes(p + 5, 2);
        s16 x1 = (s16)read_bytes(p + 3, 2);

        fn_800800C8((s16)read_bytes(p + 1, 2), x1, y0, y1);
        p += 9;
        break;
    }
    case 0x9A: /* guardar el cursor en p+5 (x, y, x0, y0 y el enlace anterior en +0x10) y moverlo a (x, y) de 2 B */
        if (TXT_PASS()) {
            u8* q = p + 5;
            f32 v;

            set_text_data(W32(t, 0x1C), 4, q + 0x10);
            W32(t, 0x1C) = GADDR(q);
            q = set_text_data(W32(t, 0xC), 4, q);
            q = set_text_data(W32(t, 0x10), 4, q);
            q = set_text_data(W32(t, 0x14), 4, q);
            set_text_data(W32(t, 0x18), 4, q);
            v = (f32)(s16)read_bytes(p + 1, 2);
            F32(t, 0xC) = v;
            F32(t, 0x14) = v;
            v = (f32)(s16)read_bytes(p + 3, 2);
            F32(t, 0x10) = v;
            F32(t, 0x18) = v;
        }
        p += 0x19;
        break;
    case 0x9B: /* restaurar el último cursor guardado (+0x1C) y su enlace; copia de bits (lfs/stfs) */
        if (TXT_PASS()) {
            u8* q = DP(u8, W32(t, 0x1C));

            if (q != NULL) {
                u32 x = read_bytes(q, 4);
                u32 y = read_bytes(q + 4, 4);
                u32 x0 = read_bytes(q + 8, 4);
                u32 y0 = read_bytes(q + 0xC, 4);

                W32(t, 0xC) = x;
                W32(t, 0x10) = y;
                W32(t, 0x14) = x0;
                W32(t, 0x18) = y0;
                W32(t, 0x1C) = read_bytes(q + 0x10, 4);
            }
        }
        p += 1;
        break;
    case 0x9C: /* cuadro 2D sin giro */
        if (TXT_PASS()) text_opcode_quad(t, p, 0, 0);
        p += 0x12;
        break;
    case 0x9D: /* cadena terminada en 0 (aquí no se usa) */
        p += strlen((const char*)p + 1) + 2;
        break;
    case 0x9E: /* x = (2 B con signo) */
        if (TXT_PASS()) F32(t, 0xC) = (f32)(s16)read_bytes(p + 1, 2);
        p += 3;
        break;
    case 0x9F: /* y = */
        if (TXT_PASS()) F32(t, 0x10) = (f32)(s16)read_bytes(p + 1, 2);
        p += 3;
        break;
    case 0xA0: /* cuadro de la primera pasada */
        p += 0x14;
        break;
    case 0xA1: /* cuadro 2D con giro */
        if (TXT_PASS()) text_opcode_quad(t, p, 0x900, 1);
        p += 0x14;
        break;
    case 0xA2:
        p += 2;
        break;
    default: /* 0x01-0x80 y desde 0xA3 */
        p += 1;
        break;
    }
    return p;
}
#undef TXT_PASS

/* RKO (04/10/26 11:13) — T5.53: ¿la orden 0xA2 es de esta pasada? Con flag (segunda pasada), si el texto tiene el
 * bit 0x100 de +8; con 0, si no lo tiene */
s32 fn_800822E0(void* t, s32 flag) {
    if (flag != 0) {
        if (W32(t, 8) & 0x100) return 1;
    } else {
        if (!(W32(t, 8) & 0x100)) return 1;
    }
    return 0;
}

/* RKO (04/10/26 11:13) — T5.53: leer n (≤ 4, u8) bytes en big-endian desde p */
u32 read_bytes(u8* p, u8 n) {
    u32 v = 0;
    s32 i;

    if (n > 4) n = 4;
    for (i = 0; i < n; i++) {
        if (i != 0) v <<= 8;
        v |= *p++;
    }
    return v;
}

/* RKO (04/10/26 11:50) — T5.53: callees de read_text_opcode dentro de la TU, escritos desde el asm: dibujo de una
 * cadena (fn_80080D68) con su medida (fn_80080A58, que llaman también 14 funciones de menú: fn_80042E90,
 * training_mode_option…), viewport de pantalla (fn_800802A0) y viewport + recorte de la cámara 2D de una pantalla
 * (fn_80080434). Prototipos para read_text_opcode:
 *   fn_80080D68(t, s, cobj)          t = texto (el de read_text_opcode), s = cadena (puntero de consola), cobj el suyo
 *   fn_800802A0(x0, x1, y0, y1)      los mismos cuatro s16 que fn_800800C8, en el mismo orden
 *   fn_80080434(g, l, r, t, b)       g = GObj de pantalla (palabra de lbl_8020ADB4), s16 izquierda, derecha, arriba,
 *                                    abajo
 * Texto t (0x38 B): +8 flags (bit 0: anchos de la fuente; bit 1: centrar cada línea), +0xC/+0x10 x/y del cursor,
 * +0x14 x de principio de línea, +0x20 vértices del glifo, +0x30 avance (s8), +0x31 alto de línea (s8), +0x32 z (s8),
 * +0x33 fuente. Glifos: lbl_8020ACE4, un u16 por carácter desde el 0x20 (el byte alto indexa la tabla de anchos de la
 * fuente, dos floats por glifo que, por el avance, se restan antes de dibujar y se suman después; el bajo va a
 * fn_80084004). Los controles 0x01-0x1F (salvo \n y \r) leen su entrada de antes de la tabla, como el asm. */
extern u8 lbl_8020ACE4[];           /* glifos (u16) de 0x20-0x7F */
extern u8 lbl_8022B150[];           /* +0x10: tabla de anchos de cada fuente (u32 por fuente, 0 = monoespaciada) */
extern const gf32 lbl_802792CC;     /* 640.0: ancho de pantalla */
extern const gf32 lbl_802792D0;     /* 0.5 */
extern const gf32 lbl_802792E0;     /* 128.0 */
u32 VIGetNextField(void);
void GXSetViewport(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz);
void GXSetViewportJitter(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz, u32 field);
void HSD_CObjSetViewport(void* cobj, const void* v);
void HSD_CObjSetScissor(void* cobj, const void* v);
void fn_80084004(u8 c);             /* tex2d.c: UV del glifo c en los vértices del texto */
void fn_80083E70(void* v);          /* tex2d.c: dibujar el cuadro del glifo (GX, F7) */
f32 fn_80080A58(const u8* s, s8 adv, s8 lh, u32 flags, u8 font, void* size);
void fn_80080D68(void* t, const u8* s, void* cobj);
void fn_800802A0(s16 x0, s16 x1, s16 y0, s16 y1);
void fn_80080434(u32 g, s16 l, s16 r, s16 t, s16 b);

#define TXT_GLYPH(c) (DP(gu16, GADDR(lbl_8020ACE4) + (c) * 2 - 0x40)->v)   /* lhz: c ≥ 1 */
#define TXT_FONTW(f) W32(lbl_8022B150, 0x10 + (u32)(f) * 4)                /* tabla de anchos de la fuente f */

/* RKO (04/10/26 11:50) — T5.53: medir la primera línea de la cadena s como la dibujaría fn_80080D68 (avance adv, alto
 * de línea lh, flags y fuente como en el texto), desde x = y = 0: acaba en el 0, en un código ≥ 0x80 o tras el primer
 * \n o \r. size[0] = ancho (la x máxima) y size[1] = alto (la y tras el salto; 0 sin salto), en big-endian como en la
 * consola. Devuelve la x que centra ese ancho: (640 - ancho) * 0,5. El asm monta un texto de pega en la pila y lo deja
 * en lbl_80277108 mientras mide; es hoja y lo restaura, así que en el port no se hace. */
f32 fn_80080A58(const u8* s, s8 adv, s8 lh, u32 flags, u8 font, void* size) {
    f32 x = lbl_802792C0.v, y = lbl_802792C0.v;
    f32 w = lbl_802792C0.v, h = lbl_802792C0.v;
    u32 c, g;
    int more = 1;

    for (; (c = *s) != 0 && more; s++) {
        if (w < x) w = x; /* fcmpo + bge: con NaN no cambia */
        if (c == 0xA5) c = 0x7F;
        if (c >= 0x80) break;
        if (c == 0xA || c == 0xD) {
            x = lbl_802792C0.v; /* x de principio de línea del texto de pega */
            y = y + (f32)lh;
            if (h < y) h = y;
            more = 0;
        } else if (c == 0x20) {
            if (flags & 1) x = x + (f32)(s16)PPC_FCTIWZ(PPC_FMULS(lbl_802792D0.v, (f32)adv));
            else x = x + (f32)adv;
        } else {
            g = TXT_GLYPH(c);
            if (c > 0x20 && (flags & 1) && TXT_FONTW(font) != 0)
                x = PPC_FNMSUBS((f32)adv, F32(DP(u8, TXT_FONTW(font)), (g >> 8) * 8), x);
            if ((flags & 1) && TXT_FONTW(font) != 0)
                x = PPC_FMADDS((f32)adv, F32(DP(u8, TXT_FONTW(font)), (g >> 8) * 8 + 4), x);
            else
                x = x + (f32)adv;
        }
    }
    if (w < x) w = x;
    F32(size, 0) = w;
    F32(size, 4) = h;
    return PPC_FMULS(lbl_802792CC.v - w, lbl_802792D0.v);
}

/* RKO (04/10/26 11:50) — T5.53: dibujar la cadena s con el texto t desde su cursor (+0xC, +0x10) hasta el 0 o un
 * código ≥ 0x80 (0xA5 cuenta como 0x7F), dejando el cursor detrás. Con el bit 1 de las flags, al empezar cada línea
 * x = la que la centra (fn_80080A58). \n y \r: x vuelve a +0x14 e y baja el alto de línea. Espacio: avance, o su mitad
 * (truncada) con el bit 0. Glifo > 0x20: UV (fn_80084004), x menos su primer ancho (bit 0 y fuente con tabla), matriz
 * de vista del cobj trasladada a (x, y, z - 128) y su cuadro (fn_80083E70). Glifo o control: x más su segundo ancho
 * multiplicado por el avance o, sin tabla, el avance. La matriz va en big-endian como la de HSD (BEMtx). */
void fn_80080D68(void* t, const u8* s, void* cobj) {
    u8* tt = (u8*)t;
    f32 m[3][4];
    f32 size[2]; /* tamaño de la línea de fn_80080A58: aquí no se usa */
    u32 c, g;
    u8 first = 1;

    HSD_CObjGetViewingMtx(cobj, m);
    for (; (c = *s) != 0; s++) {
        if (c == 0xA5) c = 0x7F;
        if (c >= 0x80) break;
        if ((W32(t, 8) & 2) && first) {
            F32(t, 0xC) = fn_80080A58(s, (s8)tt[0x30], (s8)tt[0x31], W32(t, 8), tt[0x33], size);
            first = 0;
        }
        if (c == 0xA || c == 0xD) {
            F32(t, 0xC) = F32(t, 0x14);
            first = 1;
            F32(t, 0x10) = F32(t, 0x10) + (f32)(s8)tt[0x31];
        } else if (c == 0x20) {
            if (W32(t, 8) & 1)
                F32(t, 0xC) = F32(t, 0xC) + (f32)(s16)PPC_FCTIWZ(PPC_FMULS(lbl_802792D0.v, (f32)(s8)tt[0x30]));
            else
                F32(t, 0xC) = F32(t, 0xC) + (f32)(s8)tt[0x30];
        } else {
            g = TXT_GLYPH(c);
            if (c > 0x20) {
                fn_80084004((u8)g);
                if ((W32(t, 8) & 1) && TXT_FONTW(tt[0x33]) != 0)
                    F32(t, 0xC) = PPC_FNMSUBS((f32)(s8)tt[0x30], F32(DP(u8, TXT_FONTW(tt[0x33])), (g >> 8) * 8),
                                              F32(t, 0xC));
                F32(m, 0xC) = F32(t, 0xC);
                F32(m, 0x1C) = F32(t, 0x10);
                F32(m, 0x2C) = (f32)(s8)tt[0x32] - lbl_802792E0.v;
                GXLoadPosMtxImm(m, 0);
                fn_80083E70(DP(void, W32(t, 0x20)));
            }
            if ((W32(t, 8) & 1) && TXT_FONTW(tt[0x33]) != 0)
                F32(t, 0xC) = PPC_FMADDS((f32)(s8)tt[0x30], F32(DP(u8, TXT_FONTW(tt[0x33])), (g >> 8) * 8 + 4),
                                         F32(t, 0xC));
            else
                F32(t, 0xC) = F32(t, 0xC) + (f32)(s8)tt[0x30];
        }
    }
}

/* RKO (04/10/26 11:50) — T5.53: viewport de GX para las coordenadas de pantalla (x0, y0)-(x1, y1), escaladas al EFB
 * como el recorte de fn_800800C8 (x por fbWidth/viWidth, y por efbHeight/viHeight) y con z de 0 a 1. Con
 * field_rendering (+0x18 del rmode), con el jitter del campo siguiente. En simple como el asm (fdivs, fmuls, fsubs). */
void fn_800802A0(s16 x0, s16 x1, s16 y0, s16 y1) {
    f32 sx = (f32)VI_U16(4) / (f32)VI_U16(0xE);
    f32 sy = (f32)VI_U16(6) / (f32)VI_U16(0x10);
    f32 l = PPC_FMULS((f32)x0, sx);
    f32 tp = PPC_FMULS((f32)y0, sy);
    f32 w = PPC_FMULS((f32)x1, sx) - l;
    f32 h = PPC_FMULS((f32)y1, sy) - tp;

    if (lbl_8024B1C0[0x18] != 0) {
        u32 field = VIGetNextField();

        GXSetViewportJitter(l, tp, w, h, lbl_802792C0.v, lbl_80279300.v, field);
    } else {
        GXSetViewport(l, tp, w, h, lbl_802792C0.v, lbl_80279300.v);
    }
}

/* RKO (04/10/26 11:50) — T5.53: viewport y recorte del CObj de la cámara 2D de la pantalla g (su hsd_obj) a
 * (l, r, t, b); los dos los leen de los mismos cuatro s16 big-endian de la pila, como en el asm */
void fn_80080434(u32 g, s16 l, s16 r, s16 t, s16 b) {
    void* cobj = DP(void, DP(HSD_GObj, g)->hsd_obj);
    u8 v[8];

    H16(v, 0) = l;
    H16(v, 2) = r;
    H16(v, 4) = t;
    H16(v, 6) = b;
    HSD_CObjSetViewport(cobj, v);
    HSD_CObjSetScissor(cobj, v);
}

/* RKO (08/10/26 13:53) — T5.54: fn_8007FBA0 y fn_8007F944, desde el asm: poner una cámara (HSD_CObj) como la actual
 * escalando su viewport y su recorte al EFB. CObj: +0xC/+0x10/+0x14/+0x18 viewport (izquierda, derecha, arriba,
 * abajo; f32), +0x1C/+0x1E/+0x20/+0x22 recorte (u16, mismo orden), +0x38/+0x3C cerca/lejos, +0x40-+0x4C parámetros
 * de la proyección (perspectiva: fovY, aspecto; frustum/orto: arriba, abajo, izquierda, derecha) y +0x50 su tipo
 * (u8: 1 perspectiva, 2 frustum, 3 ortográfica). */
void C_MTXPerspective(f32* m, f32 fovY, f32 aspect, f32 n, f32 f);
void C_MTXFrustum(f32* m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
void C_MTXOrtho(f32* m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
void GXSetProjection(void* mtx44, u32 type);
void HSD_CObjSetupViewingMtx(void* cobj);
#define CO_U16(c, o) (((gu16*)((u8*)(c) + (o)))->v) /* lhz */

/* matriz de proyección (4×4, big-endian) del tipo de la cámara en m; devuelve el tipo de GX (0 perspectiva, 1
 * ortográfica). Con un tipo que no es 1-3 el asm no escribe la matriz y devuelve el r31 del llamador sin tocar (en
 * fn_8007F944, el propio cobj): aquí 0, por la pauta de los registros sin inicializar. */
u32 fn_8007FBA0(void* cobj, f32* m) {
    switch (((u8*)cobj)[0x50]) {
    case 1:
        C_MTXPerspective(m, F32(cobj, 0x40), F32(cobj, 0x44), F32(cobj, 0x38), F32(cobj, 0x3C));
        return 0;
    case 2:
        C_MTXFrustum(m, F32(cobj, 0x40), F32(cobj, 0x44), F32(cobj, 0x48), F32(cobj, 0x4C), F32(cobj, 0x38),
                     F32(cobj, 0x3C));
        return 0;
    case 3:
        C_MTXOrtho(m, F32(cobj, 0x40), F32(cobj, 0x44), F32(cobj, 0x48), F32(cobj, 0x4C), F32(cobj, 0x38),
                   F32(cobj, 0x3C));
        return 1;
    }
    return 0;
}

/* cámara actual: sin cobj, 0. Escala x por fbWidth/viWidth e y por efbHeight/viHeight (rmode de HSD_VIData), pone el
 * viewport (con jitter del campo siguiente si field_rendering) con z de 0 a 1, el recorte (a u32 con
 * __cvt_fp2unsigned), la proyección y la matriz de vista; devuelve 1. En simple como el asm (fdivs, fmuls, fsubs). */
s32 fn_8007F944(void* cobj) {
    f32 sx, sy, l, tp, w, h;
    u32 sh, sw, st;
    f32 mtx[16];

    if (cobj == NULL) return 0;
    sx = (f32)VI_U16(4) / (f32)VI_U16(0xE);
    sy = (f32)VI_U16(6) / (f32)VI_U16(0x10);
    l = PPC_FMULS(F32(cobj, 0xC), sx);
    tp = PPC_FMULS(F32(cobj, 0x14), sy);
    w = PPC_FMULS(F32(cobj, 0x10), sx) - l;
    h = PPC_FMULS(F32(cobj, 0x18), sy) - tp;
    if (lbl_8024B1C0[0x18] != 0) {
        u32 field = VIGetNextField();

        GXSetViewportJitter(l, tp, w, h, lbl_802792C0.v, lbl_80279300.v, field);
    } else {
        GXSetViewport(l, tp, w, h, lbl_802792C0.v, lbl_80279300.v);
    }
    tp = PPC_FMULS((f32)CO_U16(cobj, 0x20), sy);
    sh = PPC_FP2U(PPC_FMULS((f32)CO_U16(cobj, 0x22), sy) - tp);
    l = PPC_FMULS((f32)CO_U16(cobj, 0x1C), sx);
    sw = PPC_FP2U(PPC_FMULS((f32)CO_U16(cobj, 0x1E), sx) - l);
    st = PPC_FP2U(tp);
    GXSetScissor(PPC_FP2U(l), st, sw, sh);
    GXSetProjection(mtx, fn_8007FBA0(cobj, mtx));
    HSD_CObjSetupViewingMtx(cobj);
    return 1;
}

/* RKO (01/10/26 08:47) — T5.46: orden 0xA0 del búfer de texto (cuadro 2D): textura (2 B), x, y (2 B), rgba (4 B),
 * w, h (2 B), uv (3 B: bits 23-16, 15-8, 7-0) y rot (2 B), en ese orden; firma de code_8009a044.c */
void fn_800824EC(u16 tex, s16 x, s16 y, s32 rot, u32 rgba, s16 w, s16 h, u32 uv) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0xA0;
    TXT_PUT(tex, 2);
    TXT_PUT((s32)x, 2);
    TXT_PUT((s32)y, 2);
    TXT_PUT(rgba, 4);
    TXT_PUT((s32)w, 2);
    TXT_PUT((s32)h, 2);
    TXT_BYTE(uv >> 16);
    TXT_BYTE(uv >> 8);
    TXT_BYTE(uv);
    TXT_PUT(rot, 2);
    clear_next_text_buffer_byte(NULL);
}

/* RKO (01/10/26 08:47) — T5.46: orden 0xA2 del búfer de texto (modo f, 1 B); firma de code_8009a044.c */
void fn_80082FC4(u8 f) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0xA2;
    TXT_BYTE(f);
    clear_next_text_buffer_byte(NULL);
}

/* RKO (15/10/26 21:05) — T5.66: órdenes del búfer de texto que piden los textos de la selección de personaje y de los
 * marcadores (print_text_to_screen y compañía), desde el asm. Como las demás: nada mientras GameState.padQueue != 0 o
 * sin texto en curso o sin búfer; byte de orden, operandos en big-endian y 0 de cierre (clear_next_text_buffer_byte).
 * Los parámetros enteros son los registros tal cual: el asm recorta (extsh/clrlwi) dentro. */

/* orden 0x9C: cuadro 2D sin giro: textura (2 B), x, y (2 B), rgba (4 B), w, h (2 B) y uv (3 B: bits 23-16, 15-8, 7-0) */
void fn_80082674(s32 tex, s32 x, s32 y, u32 rgba, s32 w, s32 h, u32 uv) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x9C;
    TXT_PUT((u16)tex, 2);
    TXT_PUT((s32)(s16)x, 2);
    TXT_PUT((s32)(s16)y, 2);
    TXT_PUT(rgba, 4);
    TXT_PUT((s32)(s16)w, 2);
    TXT_PUT((s32)(s16)h, 2);
    TXT_BYTE(uv >> 16);
    TXT_BYTE(uv >> 8);
    TXT_BYTE(uv);
    clear_next_text_buffer_byte(NULL);
}

/* orden 0x90 (4 B, el r3 tal cual) */
void fn_80082EDC(s32 x) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x90;
    TXT_PUT(x, 4);
    clear_next_text_buffer_byte(NULL);
}

/* orden 0x8B: posición del texto (x, y de 2 B) */
void set_text_position(s32 x, s32 y) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x8B;
    TXT_PUT((s32)(s16)x, 2);
    TXT_PUT((s32)(s16)y, 2);
    clear_next_text_buffer_byte(NULL);
}

/* orden 0x87: color del texto (rgba, 4 B) */
void set_text_color(u32 rgba) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x87;
    TXT_PUT(rgba, 4);
    clear_next_text_buffer_byte(NULL);
}

/* orden 0x84: tamaño de la letra (w, h de 1 B) */
void set_text_size(s32 w, s32 h) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x84;
    TXT_BYTE(w);
    TXT_BYTE(h);
    clear_next_text_buffer_byte(NULL);
}

/* orden 0x9D: la cadena s se copia en el búfer (con su 0) y detrás va 0x81 y la dirección de consola de la copia (4 B) */
void set_text(char* s) {
    u8* p;
    u8* q;
    u32 n;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    if (W32(TXT(), 0x2C) == 0) return;
    n = (u32)strlen(s);
    p = DP(u8, W32(TXT(), 0x2C));
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x9D;
    q = DP(u8, W32(TXT(), 0x2C));
    strcpy((char*)q, s);
    W32(TXT(), 0x2C) = n + W32(TXT(), 0x2C) + 1;
    TXT_BYTE(0x81);
    TXT_PUT(GADDR(q), 4);
    clear_next_text_buffer_byte(NULL);
}

/* orden 0x99 del búfer de texto: recorte (x0, x1, y0, y1), con x0/y0 negativos a 0, en big-endian de 2 B */
void fn_800828E8(s16 x0, s16 x1, s16 y0, s16 y1) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x99;
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    W32(TXT(), 0x2C) = GADDR(set_text_data((u32)(s32)x0, 2, DP(u8, W32(TXT(), 0x2C))));
    W32(TXT(), 0x2C) = GADDR(set_text_data((u32)(s32)x1, 2, DP(u8, W32(TXT(), 0x2C))));
    W32(TXT(), 0x2C) = GADDR(set_text_data((u32)(s32)y0, 2, DP(u8, W32(TXT(), 0x2C))));
    W32(TXT(), 0x2C) = GADDR(set_text_data((u32)(s32)y1, 2, DP(u8, W32(TXT(), 0x2C))));
    clear_next_text_buffer_byte(NULL);
}

/* RKO (01/10/26 08:51) — T5.46: orden 0x91 del búfer de texto (propiedades, 4 B); el asm pasa r3 sin tocar a
 * set_text_data */
void set_text_properties(s32 x) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x91;
    TXT_PUT(x, 4);
    clear_next_text_buffer_byte(NULL);
}

/* terminar el búfer de órdenes del texto en curso (0 en la posición de escritura); el argumento no se usa (r3 no
 * se lee: firma de tex2d.c) */
void clear_next_text_buffer_byte(void* t) {
    u8* p;

    (void)t;
    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    *p = 0;
}

/* escribir los n (≤ 4) bytes bajos de val en big-endian en p; devuelve p + n */
u8* set_text_data(u32 val, u8 n, u8* p) {
    s32 k;

    if (n > 4) n = 4;
    for (k = n - 1; k >= 0; k--) {
        p[k] = (u8)val;
        val >>= 8;
    }
    return p + n;
}

/* liberación del texto (tipo 0xE3 de GObj): ya no hay texto en curso; libera su búfer y su bloque */
void fn_80083D30(void* t) {
    lbl_80277108.v = 0;
    if (W32(t, 0) != 0) SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, W32(t, 0)));
    SLIB_M_Free(GADDR(lbl_80222BA8), t);
}

/* iniciar el texto t (0x38 B) como texto en curso, con un búfer de órdenes de size B (0 = sin búfer) */
void fn_80083D88(void* t, u32 size) {
    lbl_80277108.v = GADDR(t);
    if (size != 0) {
        W32(t, 0) = GADDR(F_LoadMalloc(lbl_80222BA8, size));
        W32(t, 4) = size;
        W32(t, 0x28) = W32(t, 0);
        W32(t, 0x2C) = W32(t, 0x28);
        memset(DP(void, W32(t, 0x2C)), 0, size);
    } else {
        W32(t, 0x2C) = 0;
        W32(t, 0x28) = 0;
        W32(t, 0) = 0;
        W32(t, 4) = 0;
    }
    W32(t, 8) = 0;
    F32(t, 0x18) = lbl_802792C0.v;
    F32(t, 0x14) = lbl_802792C0.v;
    F32(t, 0x10) = lbl_802792C0.v;
    F32(t, 0xC) = lbl_802792C0.v;
    W32(t, 0x1C) = 0;
    W32(t, 0x20) = GADDR(lbl_8020AC60);
    W32(t, 0x24) = GADDR(lbl_8020AE24);
    ((u8*)t)[0x33] = 0;
    ((u8*)t)[0x37] = 0;
    ((u8*)t)[0x36] = 0;
    ((u8*)t)[0x35] = 0;
    fn_80084280(0x10, 0x10, 0);
    fn_800841F8(0xFFFFFFFF);
}

/* RKO (16/10/26 15:45) — T5.67 (texto): orden 0xA1 del búfer de texto (cuadro 2D con giro), desde el asm: el asm de
 * fn_80082364 es el de fn_800824EC con 0xA1 en lugar de 0xA0 (mismo formato: textura (2 B), x, y (2 B), rgba (4 B),
 * w, h (2 B), uv (3 B) y rot (2 B)). La llama fn_8009F320 (code_8009a044.c, textura de las celdas con +0x8 = 5). */
void fn_80082364(u16 tex, s16 x, s16 y, s32 rot, u32 rgba, s16 w, s16 h, u32 uv) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0xA1;
    TXT_PUT(tex, 2);
    TXT_PUT((s32)x, 2);
    TXT_PUT((s32)y, 2);
    TXT_PUT(rgba, 4);
    TXT_PUT((s32)w, 2);
    TXT_PUT((s32)h, 2);
    TXT_BYTE(uv >> 16);
    TXT_BYTE(uv >> 8);
    TXT_BYTE(uv);
    TXT_PUT(rot, 2);
    clear_next_text_buffer_byte(NULL);
}

/* RKO (16/10/26 18:44) — T5.68 (escenarios; bloque para empalmar en code_8007f7e0.c antes del #endif final): dos órdenes del
 * búfer de texto que alcanzan las opciones de la pausa del entrenamiento (training_mode_option_description,
 * code_80042de8.c) y seq12.c, desde el asm; mismas guardas que las demás (sin texto en curso, sin búfer o sin posición
 * de escritura, nada):
 *  - set_text_position_2(x, y): orden 0x9A con x e y de 2 B (extsh) y 0x14 B reservados detrás (la posición avanza
 *    0x14 sin escribirlos);
 *  - fn_800827DC: orden 0x9B sin operandos. */
void set_text_position_2(s32 x, s32 y) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x9A;
    TXT_PUT((s32)(s16)x, 2);
    TXT_PUT((s32)(s16)y, 2);
    W32(TXT(), 0x2C) = W32(TXT(), 0x2C) + 0x14;
    clear_next_text_buffer_byte(NULL);
}

void fn_800827DC(void) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x9B;
    clear_next_text_buffer_byte(NULL);
}

/* RKO (16/10/26 19:10) — T5.68 (scon4, bloque para code_8007f7e0.c): orden 0x81 del búfer de texto: la cadena s (su
 * dirección de consola, 4 B). La llaman el 技表 (menu_select_strings_task) y el grupo 0x31 de la VM (0x00 y 0x1E) */
void set_text_p(const char* s) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x81;
    TXT_PUT(GADDR(s), 4);
    clear_next_text_buffer_byte(NULL);
}

/* RKO (04/11/26 18:06) — T5.80 (P2): lo que quedaba de la TU, desde el asm: las órdenes del búfer de texto que pide el grupo 0x31
 * de la VM (seq12.c) y el objeto 2D de la pantalla de texto de txtscr.c (lbl_80277100) con su dibujo. Las órdenes, como
 * las de arriba: nada mientras GameState.padQueue != 0, sin texto en curso o sin posición de escritura; byte de orden,
 * operandos en big-endian (set_text_data o un byte) y el 0 de cierre (clear_next_text_buffer_byte, que no lee su r3).
 * Los parámetros enteros son los registros tal cual (seq12.c ya pasa los recortes del asm del grupo): los bytes se
 * quedan con los 8 bits bajos (stb) y los de 2 B, con los 16 bajos (extsh + set_text_data). */
#include "game/seq.h"
extern gu32 lbl_80277134;           /* CObj en curso guardado durante el dibujo de la pantalla de texto (fn_8007F7E0) */
void fog_disable(void);
void fn_80066ECC(void);             /* model1.c: niebla de la escena (o ninguna) */
s32 fn_8007F944(void* cobj);
void* fn_8007FCF0(u32 mode);
void fn_8007F7E0(HSD_GObj* g, int pass);
void fn_8007FC60(s32 x);
void fn_8007FCA8(s32 x);

/* orden 0x82: cadena en línea con el número val en decimal (la lee read_text_opcode: longitud en p[1], los dígitos y su
 * 0). Las cifras se cuentan sin signo (divwu entre 10; al menos 1). Con la anchura w = flags & 0xF (≠ 0), la longitud es
 * w y se rellena con w «0» (flags & 0x10) o espacios; si sobran cifras, se escriben solo las w últimas y, con flags & 0x20,
 * de 999999999 (todo nueves). Sin anchura, la longitud es el número de cifras. Las cifras se escriben de atrás adelante
 * desde la posición de escritura con la división CON signo (mulhw 0x66666667: con val ≥ 0x80000000 salen restos
 * negativos, '0' + resto, como en la consola). La alcanza el 0x31/01 (y el 0x31/1E) de la grabación del entrenamiento de
 * SCON4 (sg4_modo_entreno_grabar: el contador de la grabación). */
void fn_800836FC(u32 val, u32 flags) {
    u8* p;
    u32 v;
    u32 n;
    u32 w;
    u32 i;
    s32 sv;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x82;
    n = 0;
    v = val;
    do {
        if (v != 0) v /= 10;
        n++;
    } while (v != 0);
    w = flags & 0xF;
    if (w != 0) {
        TXT_BYTE(w);
        if (flags & 0x10) {
            for (i = 0; i < w; i++) TXT_BYTE('0');
        } else {
            for (i = 0; i < w; i++) TXT_BYTE(' ');
        }
        if (n > w) {
            n = w;
            if (flags & 0x20) val = 999999999;
        }
    } else {
        TXT_BYTE(n);
        W32(TXT(), 0x2C) = W32(TXT(), 0x2C) + n;
    }
    sv = (s32)val;
    for (i = 1; i <= n; i++) {
        *DP(u8, W32(TXT(), 0x2C) - i) = (u8)('0' + sv % 10);
        sv /= 10;
    }
    TXT_BYTE(0);
    clear_next_text_buffer_byte(NULL);
}

/* orden 0x85 (1 B): z */
void fn_80083570(s32 a) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x85;
    TXT_BYTE(a);
    clear_next_text_buffer_byte(NULL);
}

/* orden 0x89 (1 B): alfa del glifo */
void fn_8008332C(s32 a) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x89;
    TXT_BYTE(a);
    clear_next_text_buffer_byte(NULL);
}

/* orden 0x8A (1 B): fuente */
void fn_800832BC(s32 a) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x8A;
    TXT_BYTE(a);
    clear_next_text_buffer_byte(NULL);
}

/* orden 0x8C (1 B): x += a (s8) */
void fn_80083114(s32 a) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x8C;
    TXT_BYTE(a);
    clear_next_text_buffer_byte(NULL);
}

/* orden 0x8D (1 B): y += a (s8) */
void fn_800830A4(s32 a) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x8D;
    TXT_BYTE(a);
    clear_next_text_buffer_byte(NULL);
}

/* orden 0x8E (1 B): modo de mezcla */
void fn_80083034(s32 a) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x8E;
    TXT_BYTE(a);
    clear_next_text_buffer_byte(NULL);
}

/* orden 0x83 (3 B): avance, alto de línea y z */
void fn_80083664(s32 a, s32 b, s32 c) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x83;
    TXT_BYTE(a);
    TXT_BYTE(b);
    TXT_BYTE(c);
    clear_next_text_buffer_byte(NULL);
}

/* orden 0x88 (3 B): rgb del glifo */
void fn_8008339C(s32 a, s32 b, s32 c) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x88;
    TXT_BYTE(a);
    TXT_BYTE(b);
    TXT_BYTE(c);
    clear_next_text_buffer_byte(NULL);
}

/* orden 0x92 (3 B): color de la fuente (rgb) */
void fn_80083224(s32 a, s32 b, s32 c) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x92;
    TXT_BYTE(a);
    TXT_BYTE(b);
    TXT_BYTE(c);
    clear_next_text_buffer_byte(NULL);
}

/* orden 0x95 (2 × 4 B): flags de la pantalla número a: = b */
void fn_80082C18(u32 a, u32 b) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x95;
    TXT_PUT(a, 4);
    TXT_PUT(b, 4);
    clear_next_text_buffer_byte(NULL);
}

/* orden 0x96 (2 × 4 B): |= b */
void fn_80082B7C(u32 a, u32 b) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x96;
    TXT_PUT(a, 4);
    TXT_PUT(b, 4);
    clear_next_text_buffer_byte(NULL);
}

/* orden 0x97 (2 × 4 B): &= b */
void fn_80082AE0(u32 a, u32 b) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x97;
    TXT_PUT(a, 4);
    TXT_PUT(b, 4);
    clear_next_text_buffer_byte(NULL);
}

/* orden 0x93 (4 × 2 B, extsh): viewport y recorte de cada pantalla (l, r, t, b) */
void fn_80082D78(s32 a, s32 b, s32 c, s32 d) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x93;
    TXT_PUT((s32)(s16)a, 2);
    TXT_PUT((s32)(s16)b, 2);
    TXT_PUT((s32)(s16)c, 2);
    TXT_PUT((s32)(s16)d, 2);
    clear_next_text_buffer_byte(NULL);
}

/* orden 0x98 (4 × 2 B, extsh): cuatro medias palabras (read_text_opcode la salta: 9 B) */
void fn_800829F0(s32 a, s32 b, s32 c, s32 d) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x98;
    TXT_PUT((s32)(s16)a, 2);
    TXT_PUT((s32)(s16)b, 2);
    TXT_PUT((s32)(s16)c, 2);
    TXT_PUT((s32)(s16)d, 2);
    clear_next_text_buffer_byte(NULL);
}

/* orden 0x94: desplazamiento de la pantalla número a (4 B): x, y (2 B, extsh) */
void fn_80082CB4(u32 a, s32 b, s32 c) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x94;
    TXT_PUT(a, 4);
    TXT_PUT((s32)(s16)b, 2);
    TXT_PUT((s32)(s16)c, 2);
    clear_next_text_buffer_byte(NULL);
}

/* orden 0x8F: flags del texto = a (4 B) */
void fn_80082F50(u32 a) {
    u8* p;

    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x8F;
    TXT_PUT(a, 4);
    clear_next_text_buffer_byte(NULL);
}

/* orden 0x86 (fuente) del 0x31/05: el asm no lee r3 y escribe tal cual las DIRECCIONES de los dos operandos de la VM (a y
 * b, 4 B cada una, con set_text_data) con la palabra y en medio (un stw en la posición de escritura, sin alinear): 13 B
 * tras el byte de orden, aunque read_text_opcode lee la 0x86 como fuente p[1], textura p+2, rejilla p[6] y tabla de anchos
 * p+0xA y salta 0xE (así en la consola) */
void fn_800834A8(s32 x, seqw* a, u32 y, seqw* b) {
    u8* p;

    (void)x;
    if (lbl_8022342C.padQueue != 0) return;
    if (TXT() == NULL) return;
    p = DP(u8, W32(TXT(), 0x2C));
    if (p == NULL) return;
    W32(TXT(), 0x2C) = GADDR(p) + 1;
    *p = 0x86;
    TXT_PUT(GADDR(a), 4);
    p = DP(u8, W32(TXT(), 0x2C));
    p[0] = (u8)(y >> 24);
    p[1] = (u8)(y >> 16);
    p[2] = (u8)(y >> 8);
    p[3] = (u8)y;
    W32(TXT(), 0x2C) = W32(TXT(), 0x2C) + 4;
    TXT_PUT(GADDR(b), 4);
    clear_next_text_buffer_byte(NULL);
}

/* atajos de las propiedades del texto: orden 0x90 (&=) con ~0x100 y 0x91 (|=) con 0x80000100 */
void fn_80082318(void) { fn_80082EDC(-0x101); }

void fn_8008233C(void) { set_text_properties((s32)0x80000100); }

/* objeto 2D nuevo (0x34 B, del búfer de objetos del frame) al final de la lista de la pantalla de texto en curso
 * (lbl_80277100: +0xC primero, +0x10 último; el asm no comprueba que haya pantalla): siguiente, flags y +8 a 0 y, con
 * mode = 0, el resto como set_tex_id y compañía lo esperan (+0x18 = -1, escala 1 en +0x24, 0 en +0x28-0x30). Devuelve el
 * objeto (0 sin hueco o con GameState.padQueue != 0) */
void* fn_8007FCF0(u32 mode) {
    u8* o;

    if (lbl_8022342C.padQueue != 0) return NULL;
    if (W32(DP(u8, lbl_80277100.v), 0x10) != 0) {
        o = (u8*)fn_8008515C(0x34, 1);
        W32(DP(u8, W32(DP(u8, lbl_80277100.v), 0x10)), 0) = GADDR(o);
    } else {
        o = (u8*)fn_8008515C(0x34, 1);
        W32(DP(u8, lbl_80277100.v), 0xC) = GADDR(o);
    }
    if (o == NULL) return NULL;
    W32(DP(u8, lbl_80277100.v), 0x10) = GADDR(o);
    W32(o, 0) = 0;
    W32(o, 4) = 0;
    o[8] = 0;
    if (mode != 0) return o;
    o[9] = 0;
    H16(o, 0xE) = 0;
    H16(o, 0xC) = 0;
    H16(o, 0xA) = 0;
    H16(o, 0x10) = 0;
    H16(o, 0x14) = 0;
    H16(o, 0x12) = 0;
    W32(o, 0x18) = 0xFFFFFFFFu;
    W32(o, 0x1C) = 0;
    o[0x23] = 0;
    o[0x22] = 0;
    o[0x21] = 0;
    F32(o, 0x24) = lbl_80279300.v;
    F32(o, 0x28) = lbl_802792C0.v;
    F32(o, 0x2C) = lbl_802792C0.v;
    F32(o, 0x30) = lbl_802792C0.v;
    return o;
}

/* 0x32/17 y 0x32/18 de seq12.c: objeto 2D de la textura x en la pantalla de texto (objeto en curso lbl_802770FC), con el modo 0x100
 * (fn_8007FC60) o 0 (fn_8007FCA8) de fn_80084F8C. Al stub de set_tex_id le llega el registro tal cual en el asm; aquí,
 * con el s16 de su prototipo (set_tex_id lo usa con extsh) */
void fn_8007FC60(s32 x) {
    lbl_802770FC.v = GADDR(fn_8007FCF0(0));
    set_tex_id(DP(void, lbl_802770FC.v), (s16)x);
    fn_80084F8C(DP(void, lbl_802770FC.v), 0x100);
}

void fn_8007FCA8(s32 x) {
    lbl_802770FC.v = GADDR(fn_8007FCF0(0));
    set_tex_id(DP(void, lbl_802770FC.v), (s16)x);
    fn_80084F8C(DP(void, lbl_802770FC.v), 0);
}

/* callback GX del GObj de la pantalla de texto de txtscr.c (datos d = la pantalla: +0 número de pantalla o -1 para todas,
 * +4 flags, +8 el pase, +0xC primer objeto 2D): en su pase, por cada cámara 2D de lbl_8020ADB4 de ese número (o todas),
 * sin niebla, con la cámara de la pantalla (guardando la actual en lbl_80277134), el descriptor de vértices 2D y la
 * matriz 0, dibuja su lista de objetos 2D si el primero no lleva el flag 0x4000; deshace el estado como el pase 2D
 * (layer2d_reset_state), vuelve a la niebla de la escena y a la cámara guardada. Al acabar, flag 1 (ya dibujada: el
 * proceso fn_8007F7B0 la borra) */
void fn_8007F7E0(HSD_GObj* g, int pass) {
    u8* d = DP(u8, g->user_data);
    void* cobj;
    s32 i;

    if ((u32)pass != W32(d, 8)) return;
    for (i = 0; i < 4; i++) {
        if (lbl_8020ADB4[i].v == 0) continue;
        if ((s32)W32(d, 0) != -1 && (s32)W32(SCR(lbl_8020ADB4[i].v), 4) != (s32)W32(d, 0)) continue;
        fog_disable();
        lbl_80277134.v = GADDR(HSD_CObjGetCurrent());
        cobj = DP(void, DP(HSD_GObj, lbl_8020ADB4[i].v)->hsd_obj);
        fn_8007F944(cobj);
        fn_80086910(lbl_8020ADC4);
        GXSetCurrentMtx(0);
        if (!(W32(DP(u8, W32(d, 0xC)), 4) & 0x4000)) handle_tex_obj(DP(void, W32(d, 0xC)), cobj);
        layer2d_reset_state();
        fn_80066ECC();
        fn_8007F944(DP(void, lbl_80277134.v));
    }
    W32(d, 4) |= 1;
}
#endif
