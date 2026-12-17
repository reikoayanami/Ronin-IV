/* RKO (01/10/26 08:03) — T5.46: game/code_800d9434.c (0x800D9434-0x800E592C, G4NJDA; trozo sin nombre en el hueco entre tcg_type.c y eft_main.c): fn_800D9648, listas de desbloqueos (fn_800DA1A0, fn_800DA6C4, fn_800DB640), print_character_modifiers/_2 y vecinas (104 funciones). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void C_MTXFrustum();
void C_MTXOrtho();
void C_MTXPerspective();
void F_LoadMalloc();
void GXBegin();
void GXClearVtxDesc();
void GXLoadPosMtxImm();
void GXLoadTexMtxImm();
void GXLoadTexObj();
void GXPeekARGB();
void GXProject();
void GXSetAlphaCompare();
void GXSetAlphaUpdate();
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
void GXSetTevColor();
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
void MATH_atan2();
void PSMTXConcat();
void PSMTXIdentity();
void PSMTXMultVecSR();
void PSMTXTrans();
void PSVECMag();
void SLIB_M_Free__FUlPv();
void TskFree();
void TskSendMsg();
void TskSetPrevMalloc();
void __cvt_fp2unsigned();
void atan2();
void cos();
void fn_8000AB1C();
void fn_8000ABE8();
void fn_8000AD04();
void fn_8000AED4();
void fn_8000B038();
void fn_8000B0A8();
void fn_8001D71C();
void fn_80029B10();
void fn_8004F460();
void fn_8004F550();
void fn_8004F570();
void fn_80056558();
void fn_8007EA0C();
void fn_80082364();
void fn_800824EC();
void fn_800828E8();
void fn_800849C0();
void fn_800849CC();
void fn_800849F4();
void fn_80084AB0();
void fn_80084B8C();
void fn_80084BB4();
void fn_80084C0C();
void fn_80084C84();
void fn_80087F84();
void fn_8009FBD4();
void fn_800D1428();
void fn_800D1D8C();
void fn_800D1FB8();
void fn_800D2070();
void fn_800D22D4();
void fn_800D25B4();
void fn_800D27AC();
void fn_800D2A50();
void fn_800D2C80();
void fn_800D3598();
void fn_800D38C4();
void fn_800D434C();
void fn_800D47A4();
void fn_800D47BC();
void fn_800D681C();
void fn_800E5A84();
void fn_801101E0();
void fn_801D7D88();
void fn_801D7E68();
void fn_801D8520();
void fn_801D8F38();
void fog_disable();
void get_chr_file_1();
void get_chr_file_2();
void get_chr_unlocked_1();
void get_lpCTD();
void get_options_unlocked();
void get_stg_unlocked();
void get_texture_by_id();
void get_voice_samples_1();
void get_voice_samples_2();
void init_tpl();
void init_tpl2();
extern u8 jumptable_80211424[];
extern u8 jumptable_80211B70[];
extern u8 lbl_80202694[];
extern u8 lbl_80211488[];
extern u8 lbl_8021166C[];
extern u8 lbl_80211A38[];
extern u8 lbl_80211AA4[];
extern u8 lbl_80211B24[];
extern u8 lbl_80211C18[];
extern u8 lbl_80222BA8[];
extern u8 lbl_802231E8[];
extern u8 lbl_802233A8[];
extern u8 lbl_8022342C[];
extern u8 lbl_802261D8[];
extern u8 lbl_80242848[];
extern u8 lbl_802431D0[];
extern u8 lbl_802432A8[];
extern u8 lbl_802769D0[8];
extern u8 lbl_802769D8[8];
extern u8 lbl_802769E0[8];
extern u8 lbl_802769E8[4];
extern u8 lbl_802769EC[4];
extern u8 lbl_8027703C[4];
extern u8 lbl_802772F0[8];
extern u8 lbl_80277308[8];
extern u8 lbl_80277310[8];
extern u8 lbl_80277318[8];
extern u8 lbl_80277320[8];
extern const gf32 lbl_80279D38;
extern const gf32 lbl_80279D58;
extern const gf64 lbl_80279D60;
extern const gf32 lbl_80279D68;
extern const gf32 lbl_80279D6C;
extern const gf32 lbl_80279D70;
extern const gf32 lbl_80279D74;
extern const gf32 lbl_80279DDC;
extern const gf32 lbl_80279DE0;
extern const gf32 lbl_80279DE4;
extern const gf32 lbl_80279DE8;
extern const gf32 lbl_80279DEC;
extern const gf32 lbl_80279DF0;
extern const gf32 lbl_80279DF4;
extern const gf32 lbl_80279DF8;
extern const gf32 lbl_80279DFC;
extern const gf32 lbl_80279E00;
extern const gf32 lbl_80279E04;
extern const u8 lbl_80279E08[3];
extern const gf32 lbl_80279E0C;
extern const gf64 lbl_80279E10;
extern const gf64 lbl_80279E18;
extern const u8 lbl_80279E20[5];
extern const u8 lbl_80279E28[3];
extern const gf32 lbl_80279E2C;
extern const gf32 lbl_80279E30;
extern const gf32 lbl_80279E34;
extern const gf32 lbl_80279E38;
extern const gf32 lbl_80279E3C;
extern const gf32 lbl_80279E40;
extern const gf32 lbl_80279E44;
extern const gf64 lbl_80279E48;
extern const gf32 lbl_80279E50;
extern const u8 lbl_80279E54[3];
extern const gf32 lbl_80279E58;
extern const gf64 lbl_80279E60;
extern const gf32 lbl_80279E68;
extern const gf32 lbl_80279E6C;
extern const gf32 lbl_80279E70;
extern const gf32 lbl_80279E74;
extern const gf32 lbl_80279E78;
extern const gf32 lbl_80279E7C;
extern const gf32 lbl_80279E80;
extern const gf64 lbl_80279E88;
extern const gf32 lbl_80279E90;
extern const gf64 lbl_80279E98;
extern const gf32 lbl_80279EA0;
extern const gf32 lbl_80279EA4;
extern const gf32 lbl_80279EA8;
extern const gf32 lbl_80279EAC;
extern const gf32 lbl_80279EB0;
extern const gf32 lbl_80279EB4;
extern const gf32 lbl_80279EB8;
extern const gf32 lbl_80279EBC;
extern const gf32 lbl_80279EC0;
extern const gf32 lbl_80279EC4;
extern const gf32 lbl_80279EC8;
extern const gf32 lbl_80279ECC;
extern const gf32 lbl_80279ED0;
extern const gf32 lbl_80279ED4;
extern const gf32 lbl_80279ED8;
extern const gf32 lbl_80279EDC;
extern const gf32 lbl_80279EE0;
extern const gf32 lbl_80279EE4;
extern const gf32 lbl_80279EE8;
extern const gf32 lbl_80279EEC;
extern const gf32 lbl_80279EF0;
extern const gf32 lbl_80279EF4;
extern const gf32 lbl_80279EF8;
extern const gf32 lbl_80279EFC;
extern const gf32 lbl_80279F00;
extern const gf32 lbl_80279F04;
extern const u8 lbl_80279F08[3];
extern const gf32 lbl_80279F0C;
extern const gf32 lbl_80279F10;
extern const gf32 lbl_80279F14;
extern const gf64 lbl_80279F18;
extern const gf32 lbl_80279F20;
extern const gf32 lbl_80279F24;
extern const gf32 lbl_80279F28;
extern const gf32 lbl_80279F2C;
extern const gf32 lbl_80279F30;
extern const gf32 lbl_80279F34;
extern const gf32 lbl_80279F38;
extern const gf32 lbl_80279F3C;
extern const gf32 lbl_80279F40;
extern const gf64 lbl_80279F48;
extern const gf64 lbl_80279F50;
extern const gf32 lbl_80279F58;
extern const gf32 lbl_80279F5C;
extern const gf32 lbl_80279F60;
extern const gf64 lbl_80279F68;
extern const gf32 lbl_80279F70;
extern const gf32 lbl_80279F74;
extern const gf32 lbl_80279F78;
extern const gf32 lbl_80279F7C;
extern const gf32 lbl_80279F80;
extern const gf32 lbl_80279F84;
extern const gf32 lbl_80279F88;
extern const gf32 lbl_80279F8C;
extern const gf32 lbl_80279F90;
extern const gf32 lbl_80279F94;
extern const gf32 lbl_80279F98;
extern const gf32 lbl_80279F9C;
extern const gf32 lbl_80279FA0;
extern const gf32 lbl_80279FA4;
extern const gf32 lbl_80279FA8;
extern const gf32 lbl_80279FAC;
extern const gf64 lbl_80279FB0;
extern const gf64 lbl_80279FB8;
extern const gf64 lbl_80279FC0;
extern const gf64 lbl_80279FC8;
extern const gf32 lbl_80279FD0;
extern const gf32 lbl_80279FD4;
extern const gf32 lbl_80279FD8;
extern const gf64 lbl_80279FE0;
extern const gf32 lbl_80279FE8;
extern const gf32 lbl_80279FEC;
extern const gf32 lbl_80279FF0;
extern const gf32 lbl_80279FF4;
extern const gf32 lbl_80279FF8;
extern const gf32 lbl_80279FFC;
extern const gf32 lbl_8027A000;
extern const gf32 lbl_8027A004;
extern const gf64 lbl_8027A008;
extern const gf32 lbl_8027A010;
extern const gf32 lbl_8027A014;
void memcpy();
void memset();
void print_text_to_screen();
void seq_init();
void set_rgba();
void set_tex_stretch();
void sin();
void sound_queue_add();
void sprintf();
void stats_update_fastest_win_time();
void fn_800D9434();
void fn_800D9648();
void fn_800D9A20();
void fn_800D9AB0();
void fn_800D9B54();
void fn_800D9BD8();
void fn_800D9C5C();
void fn_800D9F68();
void fn_800DA13C();
void fn_800DA168();
void fn_800DA1A0();
void fn_800DA1B4();
void fn_800DA5E8();
void fn_800DA6C4();
void fn_800DB640();
void fn_800DB754();
void fn_800DB778();
void fn_800DB7A4();
void fn_800DCFCC();
void fn_800DD000();
void fn_800DD254();
void fn_800DD49C();
void fn_800DD6C4();
void fn_800DD7F8();
void fn_800DD928();
void fn_800DDA34();
void fn_800DDCB0();
void fn_800DDFA0();
void fn_800DE140();
void fn_800DE2D0();
void fn_800DF52C();
void print_character_modifiers_2();
void print_character_modifiers();
void fn_800DFA70();
void fn_800DFBE8();
void fn_800DFCE4();
void fn_800E0034();
void fn_800E04B4();
void fn_800E06F0();
void fn_800E08B4();
void fn_800E0AB8();
void fn_800E0AF4();
void fn_800E0AF8();
void fn_800E0C0C();
void fn_800E0C10();
void fn_800E1438();
void fn_800E143C();
void fn_800E14F0();
void fn_800E151C();
void fn_800E1560();
void fn_800E156C();
void fn_800E15E8();
void fn_800E1878();
void fn_800E1FB4();
void fn_800E21BC();
void fn_800E22E0();
void fn_800E2304();
void fn_800E2328();
void fn_800E2354();
void fn_800E2384();
void fn_800E24D8();
void fn_800E251C();
void fn_800E2554();
void fn_800E26B0();
void fn_800E2E1C();
void fn_800E2FAC();
void fn_800E3100();
void fn_800E3224();
void fn_800E3254();
void fn_800E32E4();
void fn_800E3390();
void fn_800E33BC();
void fn_800E33D8();
void fn_800E33FC();
void fn_800E3418();
void fn_800E3440();
void fn_800E3608();
void fn_800E3684();
void fn_800E36AC();
void fn_800E3888();
void fn_800E38A4();
void fn_800E3B48();
void fn_800E3D88();
void fn_800E3DC8();
void fn_800E3E58();
void fn_800E3ED4();
void fn_800E3F50();
void fn_800E413C();
void fn_800E415C();
void fn_800E417C();
void fn_800E4230();
void fn_800E42F0();
void fn_800E4368();
void fn_800E43A8();
void fn_800E4634();
void fn_800E4794();
void fn_800E494C();
void fn_800E4D50();
void fn_800E53EC();
void fn_800E5510();
void fn_800E570C();
void fn_800E5740();
void fn_800E57CC();
void fn_800E588C();

asm void fn_800D9434() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lfs f0, lbl_80279D38(r2)
    stw r0, 0x44(r1)
    lfs f3, lbl_80279D58(r2)
    stmw r25, 0x24(r1)
    mr r25, r5
    lwz r31, 0x54(r1)
    mr r26, r6
    lwz r0, 0x50(r1)
    mr r27, r7
    lwz r30, 0x4c(r1)
    mr r28, r8
    clrlwi. r5, r0, 31
    lha r5, 0x4a(r1)
    mr r29, r9
    stfs f0, 0x0(r31)
    stfs f0, 0x4(r31)
    stfs f3, 0x8(r31)
    stfs f0, 0xc(r31)
    stfs f3, 0x10(r31)
    stfs f3, 0x14(r31)
    stfs f0, 0x18(r31)
    stfs f3, 0x1c(r31)
    beq lbl_800D94EC
    extsh r8, r28
    extsh r6, r10
    lis r7, 0x4330
    lfd f2, lbl_80279D60(r2)
    xoris r8, r8, 0x8000
    xoris r6, r6, 0x8000
    stw r8, 0xc(r1)
    stw r7, 0x8(r1)
    lfd f0, 0x8(r1)
    stw r6, 0x14(r1)
    fsubs f1, f0, f2
    stw r7, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fsubs f0, f3, f0
    fabs f0, f0
    frsp f0, f0
    stfs f0, 0x0(r31)
    stfs f0, 0x18(r31)
    b lbl_800D9540
lbl_800D94EC:
    rlwinm. r6, r0, 0, 30, 30
    beq lbl_800D9540
    extsh r8, r28
    extsh r6, r10
    lis r7, 0x4330
    lfd f2, lbl_80279D60(r2)
    xoris r8, r8, 0x8000
    xoris r6, r6, 0x8000
    stw r8, 0x14(r1)
    stw r7, 0x10(r1)
    lfd f0, 0x10(r1)
    stw r6, 0xc(r1)
    fsubs f1, f0, f2
    stw r7, 0x8(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fabs f0, f0
    frsp f0, f0
    stfs f0, 0x8(r31)
    stfs f0, 0x10(r31)
lbl_800D9540:
    rlwinm. r6, r0, 0, 29, 29
    beq lbl_800D958C
    extsh r0, r29
    lis r6, 0x4330
    xoris r7, r0, 0x8000
    xoris r0, r5, 0x8000
    stw r7, 0x14(r1)
    lfd f2, lbl_80279D60(r2)
    stw r6, 0x10(r1)
    lfd f0, 0x10(r1)
    stw r0, 0xc(r1)
    fsubs f1, f0, f2
    stw r6, 0x8(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    stfs f0, 0x14(r31)
    stfs f0, 0x1c(r31)
    b lbl_800D95DC
lbl_800D958C:
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_800D95DC
    extsh r0, r29
    lis r6, 0x4330
    xoris r7, r0, 0x8000
    xoris r0, r5, 0x8000
    stw r7, 0x14(r1)
    lfd f2, lbl_80279D60(r2)
    stw r6, 0x10(r1)
    lfs f3, lbl_80279D58(r2)
    lfd f0, 0x10(r1)
    stw r0, 0xc(r1)
    fsubs f1, f0, f2
    stw r6, 0x8(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fsubs f0, f3, f0
    stfs f0, 0x4(r31)
    stfs f0, 0xc(r31)
lbl_800D95DC:
    bl init_tpl
    extrwi r3, r30, 8, 8
    extrwi r4, r30, 8, 16
    clrlwi r5, r30, 24
    bl fn_80084C84
    mr r3, r25
    mr r4, r26
    bl fn_80084BB4
    mr r3, r28
    mr r4, r29
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    mr r3, r27
    bl set_rgba
    lfs f1, lbl_80279D58(r2)
    bl fn_80084AB0
    mr r3, r31
    bl fn_800849CC
    li r3, 0x1000
    bl fn_80084C0C
    bl fn_800849C0
    lmw r25, 0x24(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_800D9648() {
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
    stmw r26, 0x28(r1)
    mr r27, r3
    fmr f29, f1
    lwz r0, 0x4(r3)
    fmr f30, f2
    fmr f31, f3
    srwi r26, r0, 24
    extrwi r28, r0, 8, 8
    mr r3, r26
    clrlwi r29, r0, 16
    bl get_texture_by_id
    slwi r4, r28, 2
    lwz r0, 0x10(r27)
    addi r5, r4, 0x4
    lwz r4, 0x8(r27)
    lwzx r6, r3, r5
    rlwinm. r0, r0, 0, 29, 29
    srawi r3, r4, 31
    lwz r5, 0xc(r6)
    xor r4, r3, r4
    lwz r0, 0x10(r6)
    subf r4, r3, r4
    extsh r30, r5
    extsh r31, r0
    beq lbl_800D96DC
    mr r3, r26
    bl init_tpl
    b lbl_800D96E4
lbl_800D96DC:
    mr r3, r26
    bl init_tpl2
lbl_800D96E4:
    lwz r5, 0xc(r27)
    li r3, 0x4000
    lwz r4, 0x8(r27)
    rlwinm. r0, r5, 0, 21, 21
    srawi r0, r4, 31
    and r3, r3, r0
    beq lbl_800D9704
    ori r3, r3, 0x8000
lbl_800D9704:
    rlwinm r0, r5, 0, 22, 23
    cmpwi r0, 0x200
    beq lbl_800D9738
    bge lbl_800D9720
    cmpwi r0, 0x100
    beq lbl_800D972C
    b lbl_800D9750
lbl_800D9720:
    cmpwi r0, 0x300
    beq lbl_800D9744
    b lbl_800D9750
lbl_800D972C:
    ori r3, r3, 0x26
    bl fn_80084C0C
    b lbl_800D9754
lbl_800D9738:
    ori r3, r3, 0x46
    bl fn_80084C0C
    b lbl_800D9754
lbl_800D9744:
    ori r3, r3, 0x36
    bl fn_80084C0C
    b lbl_800D9754
lbl_800D9750:
    bl fn_80084C0C
lbl_800D9754:
    lwz r0, 0xc(r27)
    mr r3, r28
    clrlwi r4, r29, 24
    clrlwi r5, r0, 24
    bl fn_80084C84
    lfs f1, 0x3c(r27)
    lfs f0, 0x40(r27)
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x8(r1)
    stfd f0, 0x10(r1)
    lwz r3, 0xc(r1)
    lwz r4, 0x14(r1)
    bl fn_80084BB4
    fcmpu cr0, f29, f30
    bne lbl_800D9818
    lwz r0, 0x10(r27)
    cmpwi r0, 0x2
    beq lbl_800D97E4
    bge lbl_800D97B4
    cmpwi r0, 0x0
    beq lbl_800D97C0
    bge lbl_800D97D0
    b lbl_800D980C
lbl_800D97B4:
    cmpwi r0, 0x4
    bge lbl_800D980C
    b lbl_800D97F8
lbl_800D97C0:
    mr r3, r30
    mr r4, r31
    bl set_tex_stretch
    b lbl_800D980C
lbl_800D97D0:
    neg r0, r30
    mr r4, r31
    extsh r3, r0
    bl set_tex_stretch
    b lbl_800D980C
lbl_800D97E4:
    neg r0, r31
    mr r3, r30
    extsh r4, r0
    bl set_tex_stretch
    b lbl_800D980C
lbl_800D97F8:
    neg r3, r30
    neg r0, r31
    extsh r3, r3
    extsh r4, r0
    bl set_tex_stretch
lbl_800D980C:
    fmr f1, f29
    bl fn_80084AB0
    b lbl_800D99B0
lbl_800D9818:
    lwz r0, 0x10(r27)
    cmpwi r0, 0x2
    beq lbl_800D98F8
    bge lbl_800D9838
    cmpwi r0, 0x0
    beq lbl_800D9844
    bge lbl_800D989C
    b lbl_800D99B0
lbl_800D9838:
    cmpwi r0, 0x4
    bge lbl_800D99B0
    b lbl_800D9954
lbl_800D9844:
    lis r3, 0x4330
    xoris r4, r30, 0x8000
    xoris r0, r31, 0x8000
    stw r4, 0x14(r1)
    lfd f2, lbl_80279D60(r2)
    stw r3, 0x10(r1)
    lfd f0, 0x10(r1)
    stw r0, 0x1c(r1)
    fsubs f1, f0, f2
    stw r3, 0x18(r1)
    lfd f0, 0x18(r1)
    fmuls f1, f1, f29
    fsubs f0, f0, f2
    fctiwz f1, f1
    fmuls f0, f0, f30
    stfd f1, 0x8(r1)
    fctiwz f0, f0
    lwz r3, 0xc(r1)
    stfd f0, 0x20(r1)
    lwz r4, 0x24(r1)
    bl set_tex_stretch
    b lbl_800D99B0
lbl_800D989C:
    neg r0, r30
    lis r3, 0x4330
    xoris r4, r0, 0x8000
    xoris r0, r31, 0x8000
    stw r4, 0x24(r1)
    lfd f2, lbl_80279D60(r2)
    stw r3, 0x20(r1)
    lfd f0, 0x20(r1)
    stw r0, 0x14(r1)
    fsubs f1, f0, f2
    stw r3, 0x10(r1)
    lfd f0, 0x10(r1)
    fmuls f1, f1, f29
    fsubs f0, f0, f2
    fctiwz f1, f1
    fmuls f0, f0, f30
    stfd f1, 0x18(r1)
    fctiwz f0, f0
    lwz r3, 0x1c(r1)
    stfd f0, 0x8(r1)
    lwz r4, 0xc(r1)
    bl set_tex_stretch
    b lbl_800D99B0
lbl_800D98F8:
    neg r0, r31
    lis r3, 0x4330
    xoris r4, r30, 0x8000
    stw r3, 0x20(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_80279D60(r2)
    stw r4, 0x24(r1)
    lfd f0, 0x20(r1)
    stw r0, 0x14(r1)
    fsubs f1, f0, f2
    stw r3, 0x10(r1)
    lfd f0, 0x10(r1)
    fmuls f1, f1, f29
    fsubs f0, f0, f2
    fctiwz f1, f1
    fmuls f0, f0, f30
    stfd f1, 0x18(r1)
    fctiwz f0, f0
    lwz r3, 0x1c(r1)
    stfd f0, 0x8(r1)
    lwz r4, 0xc(r1)
    bl set_tex_stretch
    b lbl_800D99B0
lbl_800D9954:
    neg r4, r30
    neg r0, r31
    lis r3, 0x4330
    lfd f2, lbl_80279D60(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x24(r1)
    stw r3, 0x20(r1)
    lfd f0, 0x20(r1)
    stw r0, 0x14(r1)
    fsubs f1, f0, f2
    stw r3, 0x10(r1)
    lfd f0, 0x10(r1)
    fmuls f1, f1, f29
    fsubs f0, f0, f2
    fctiwz f1, f1
    fmuls f0, f0, f30
    stfd f1, 0x18(r1)
    fctiwz f0, f0
    lwz r3, 0x1c(r1)
    stfd f0, 0x8(r1)
    lwz r4, 0xc(r1)
    bl set_tex_stretch
lbl_800D99B0:
    fmr f1, f31
    lfs f2, lbl_80279D68(r2)
    lfs f0, lbl_80279D6C(r2)
    b lbl_800D99C4
lbl_800D99C0:
    fadds f1, f1, f2
lbl_800D99C4:
    fcmpo cr0, f1, f0
    blt lbl_800D99C0
    lfs f0, lbl_80279D68(r2)
    b lbl_800D99D8
lbl_800D99D4:
    fsubs f1, f1, f0
lbl_800D99D8:
    fcmpo cr0, f1, f0
    bgt lbl_800D99D4
    li r3, 0x800
    bl fn_800849F4
    lwz r3, 0xc0(r27)
    bl set_rgba
    bl fn_800849C0
    psq_l f31, 0x68(r1), 0, 0
    lfd f31, 0x60(r1)
    psq_l f30, 0x58(r1), 0, 0
    lfd f30, 0x50(r1)
    psq_l f29, 0x48(r1), 0, 0
    lfd f29, 0x40(r1)
    lmw r26, 0x28(r1)
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void fn_800D9A20() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    mr r25, r5
    lwz r31, 0x38(r1)
    mr r26, r6
    mr r27, r7
    mr r28, r8
    mr r29, r9
    mr r30, r10
    bl init_tpl2
    extrwi r3, r30, 8, 8
    extrwi r4, r30, 8, 16
    clrlwi r5, r30, 24
    bl fn_80084C84
    mr r3, r25
    mr r4, r26
    bl fn_80084BB4
    mr r3, r28
    mr r4, r29
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    mr r3, r27
    bl set_rgba
    lfs f1, lbl_80279D58(r2)
    bl fn_80084AB0
    mr r3, r31
    bl fn_80084C0C
    bl fn_800849C0
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800D9AB0() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stmw r26, 0x8(r1)
    fmr f31, f1
    mr r26, r5
    mr r27, r6
    mr r28, r7
    mr r29, r8
    mr r30, r9
    mr r31, r10
    bl init_tpl2
    extrwi r3, r31, 8, 8
    extrwi r4, r31, 8, 16
    clrlwi r5, r31, 24
    bl fn_80084C84
    mr r3, r26
    mr r4, r27
    bl fn_80084BB4
    mr r3, r29
    mr r4, r30
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    fmr f1, f31
    li r3, 0x800
    bl fn_800849F4
    mr r3, r28
    bl set_rgba
    lfs f1, lbl_80279D58(r2)
    bl fn_80084AB0
    bl fn_800849C0
    psq_l f31, 0x28(r1), 0, 0
    lfd f31, 0x20(r1)
    lmw r26, 0x8(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800D9B54() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r26, r5
    mr r27, r6
    mr r28, r7
    mr r29, r8
    mr r30, r9
    mr r31, r10
    bl init_tpl
    extrwi r3, r31, 8, 8
    extrwi r4, r31, 8, 16
    clrlwi r5, r31, 24
    bl fn_80084C84
    mr r3, r26
    mr r4, r27
    bl fn_80084BB4
    mr r3, r29
    mr r4, r30
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    mr r3, r28
    bl set_rgba
    lfs f1, lbl_80279D58(r2)
    bl fn_80084AB0
    bl fn_800849C0
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800D9BD8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r26, r5
    mr r27, r6
    mr r28, r7
    mr r29, r8
    mr r30, r9
    mr r31, r10
    bl init_tpl2
    extrwi r3, r31, 8, 8
    extrwi r4, r31, 8, 16
    clrlwi r5, r31, 24
    bl fn_80084C84
    mr r3, r26
    mr r4, r27
    bl fn_80084BB4
    mr r3, r29
    mr r4, r30
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    mr r3, r28
    bl set_rgba
    lfs f1, lbl_80279D58(r2)
    bl fn_80084AB0
    bl fn_800849C0
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800D9C5C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r26, r3
    mr r27, r4
    bl get_lpCTD
    lis r4, lbl_80242848@ha
    mr r30, r3
    addi r31, r4, lbl_80242848@l
    li r28, 0x0
    b lbl_800D9F4C
lbl_800D9C8C:
    lbz r0, 0x4(r26)
    lwz r3, 0x8(r30)
    mulli r0, r0, 0xf4
    add r4, r3, r0
    lwz r3, 0x14(r4)
    lwz r29, 0xec(r4)
    subi r0, r3, 0x64
    cmplwi r0, 0x17
    bgt lbl_800D9F44
    lis r3, jumptable_80211424@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80211424@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    clrlwi r3, r29, 24
    bl fn_800D2070
    mulli r3, r29, 0x78
    lwz r5, lbl_802772F0(r13)
    li r0, 0xe
    subi r4, r26, 0x4
    addi r3, r3, 0x144c
    add r5, r5, r3
    mtctr r0
    subi r5, r5, 0x4
lbl_800D9CF0:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz lbl_800D9CF0
    b lbl_800D9F44
    clrlwi r3, r29, 24
    bl fn_800D1FB8
    mulli r3, r29, 0x78
    lwz r5, lbl_802772F0(r13)
    li r0, 0xe
    subi r4, r26, 0x4
    addi r3, r3, 0x19ec
    add r5, r5, r3
    mtctr r0
    subi r5, r5, 0x4
lbl_800D9D30:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz lbl_800D9D30
    b lbl_800D9F44
    mulli r3, r29, 0x90
    lwz r5, lbl_802772F0(r13)
    li r0, 0xe
    subi r4, r26, 0x4
    addi r3, r3, 0x38
    add r5, r5, r3
    mtctr r0
    subi r5, r5, 0x4
lbl_800D9D68:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz lbl_800D9D68
    clrlwi r3, r29, 24
    bl fn_800D38C4
    b lbl_800D9F44
    mulli r3, r29, 0x90
    lwz r5, lbl_802772F0(r13)
    li r0, 0xe
    subi r4, r26, 0x4
    addi r3, r3, 0x38
    add r5, r5, r3
    mtctr r0
    subi r5, r5, 0x4
lbl_800D9DA8:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz lbl_800D9DA8
    clrlwi r3, r29, 24
    bl fn_800D1D8C
    b lbl_800D9F44
    clrlwi r3, r29, 24
    bl fn_800D25B4
    mulli r3, r29, 0x90
    lwz r5, lbl_802772F0(r13)
    li r0, 0xe
    subi r4, r26, 0x4
    addi r3, r3, 0xd88
    add r5, r5, r3
    mtctr r0
    subi r5, r5, 0x4
lbl_800D9DF0:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz lbl_800D9DF0
    b lbl_800D9F44
    clrlwi r3, r29, 24
    bl fn_800D2A50
    mulli r3, r29, 0x8c
    lwz r5, lbl_802772F0(r13)
    li r0, 0xe
    subi r4, r26, 0x4
    addi r3, r3, 0x710
    add r5, r5, r3
    mtctr r0
    subi r5, r5, 0x4
lbl_800D9E30:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz lbl_800D9E30
    b lbl_800D9F44
    mulli r3, r29, 0x90
    lwz r5, lbl_802772F0(r13)
    li r0, 0xe
    subi r4, r26, 0x4
    addi r3, r3, 0x38
    add r5, r5, r3
    mtctr r0
    subi r5, r5, 0x4
lbl_800D9E68:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz lbl_800D9E68
    clrlwi r3, r29, 24
    bl fn_800D2C80
    b lbl_800D9F44
    mulli r3, r29, 0x90
    lwz r5, lbl_802772F0(r13)
    li r0, 0xe
    subi r4, r26, 0x4
    addi r3, r3, 0xd88
    add r5, r5, r3
    mtctr r0
    subi r5, r5, 0x4
lbl_800D9EA8:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz lbl_800D9EA8
    clrlwi r3, r29, 24
    bl fn_800D22D4
    b lbl_800D9F44
    clrlwi r3, r29, 24
    bl fn_800D27AC
    mulli r3, r29, 0x8c
    lwz r5, lbl_802772F0(r13)
    li r0, 0xe
    subi r4, r26, 0x4
    addi r3, r3, 0x710
    add r5, r5, r3
    mtctr r0
    subi r5, r5, 0x4
lbl_800D9EF0:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz lbl_800D9EF0
    b lbl_800D9F44
    bl fn_800E0AF4
    b lbl_800D9F44
    bl fn_800D1428
    li r0, 0xe
    addi r5, r31, 0xc
    subi r4, r26, 0x4
    mtctr r0
lbl_800D9F24:
    lwz r3, 0x4(r4)
    lwzu r0, 0x8(r4)
    stw r3, 0x4(r5)
    stwu r0, 0x8(r5)
    bdnz lbl_800D9F24
    b lbl_800D9F44
    clrlwi r3, r29, 24
    bl fn_800D3598
lbl_800D9F44:
    addi r28, r28, 0x1
    addi r26, r26, 0x70
lbl_800D9F4C:
    cmpw r28, r27
    blt lbl_800D9C8C
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800D9F68() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r27, r3
    mr r28, r4
    mr r29, r5
    bl get_lpCTD
    cmpwi r29, 0xa
    mr r31, r3
    ble lbl_800D9F98
    li r29, 0xa
lbl_800D9F98:
    li r30, 0x0
    b lbl_800DA120
lbl_800D9FA0:
    mr r3, r28
    li r4, 0x0
    li r5, 0x70
    bl memset
    lwz r0, 0x8(r27)
    stw r0, 0x0(r28)
    lwz r0, 0xc(r27)
    clrlwi r0, r0, 24
    add r0, r0, r30
    stb r0, 0x4(r28)
    lwz r0, 0x10(r27)
    srwi r0, r0, 24
    stb r0, 0x5(r28)
    lwz r0, 0x10(r27)
    extrwi r0, r0, 8, 8
    sth r0, 0x6(r28)
    lwz r0, 0x10(r27)
    stb r0, 0x8(r28)
    lwz r0, 0x14(r27)
    stw r0, 0xc(r28)
    lwz r0, 0x18(r27)
    stw r0, 0x10(r28)
    lwz r0, 0x1c(r27)
    stw r0, 0x14(r28)
    lwz r0, 0x20(r27)
    stw r0, 0x18(r28)
    lwz r0, 0x24(r27)
    stw r0, 0x1c(r28)
    lwz r0, 0x28(r27)
    stw r0, 0x20(r28)
    lwz r0, 0x2c(r27)
    stw r0, 0x24(r28)
    lfs f0, 0x30(r27)
    stfs f0, 0x28(r28)
    lfs f0, 0x34(r27)
    stfs f0, 0x2c(r28)
    lfs f0, 0x38(r27)
    stfs f0, 0x30(r28)
    lfs f0, 0x3c(r27)
    stfs f0, 0x34(r28)
    lwz r0, 0x40(r27)
    stw r0, 0x58(r28)
    lwz r0, 0x58(r28)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_800DA064
    addi r3, r28, 0x38
    addi r4, r27, 0x44
    li r5, 0x20
    bl memcpy
lbl_800DA064:
    li r0, 0x0
    stw r0, 0x60(r28)
    stw r0, 0x64(r28)
    sth r0, 0x5c(r28)
    sth r0, 0x5e(r28)
    stw r0, 0x68(r28)
    stw r0, 0x6c(r28)
    lwz r0, 0x0(r28)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_800DA0C8
    lwz r3, 0x18(r28)
    lwz r0, 0x10(r28)
    lfs f1, lbl_80279D70(r2)
    add r0, r3, r0
    lfs f0, lbl_80279D74(r2)
    stw r0, 0x18(r28)
    lfs f2, 0x30(r28)
    fadds f1, f2, f1
    stfs f1, 0x30(r28)
    lfs f1, 0x30(r28)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_800DA0C8
    fsubs f0, f1, f0
    stfs f0, 0x30(r28)
lbl_800DA0C8:
    lbz r0, 0x4(r28)
    lwz r5, 0x0(r27)
    mulli r3, r0, 0xf4
    lwz r4, 0x8(r31)
    addi r0, r3, 0x14
    stwx r5, r4, r0
    lbz r0, 0x4(r28)
    lwz r5, 0x4(r27)
    mulli r3, r0, 0xf4
    lwz r4, 0x8(r31)
    add r5, r5, r30
    addi r30, r30, 0x1
    addi r0, r3, 0xec
    stwx r5, r4, r0
    lbz r0, 0x4(r28)
    addi r28, r28, 0x70
    lwz r4, 0x8(r31)
    mulli r3, r0, 0xf4
    addi r3, r3, 0x20
    lwzx r0, r4, r3
    ori r0, r0, 0x20
    stwx r0, r4, r3
lbl_800DA120:
    cmpw r30, r29
    blt lbl_800D9FA0
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800DA13C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80222BA8@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_80222BA8@l
    lwz r4, lbl_80277308(r13)
    bl SLIB_M_Free__FUlPv
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800DA168() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mulli r4, r3, 0x48
    lis r5, lbl_80222BA8@ha
    stw r0, 0x14(r1)
    addi r3, r5, lbl_80222BA8@l
    bl F_LoadMalloc
    stw r3, lbl_80277308(r13)
    li r0, 0x0
    stw r0, 0x0(r3)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800DA1A0() {
    nofralloc
    lis r4, lbl_8021166C@ha
    rlwinm r0, r3, 3, 21, 28
    addi r3, r4, lbl_8021166C@l
    lwzx r3, r3, r0
    blr
}

asm void fn_800DA1B4() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stfd f31, 0x70(r1)
    psq_st f31, 0x78(r1), 0, 0
    stfd f30, 0x60(r1)
    psq_st f30, 0x68(r1), 0, 0
    stmw r27, 0x4c(r1)
    lfs f0, lbl_80279DDC(r2)
    mr r27, r3
    lfs f3, lbl_80279DE0(r2)
    fmuls f4, f0, f2
    lfs f0, lbl_80279DE8(r2)
    fmuls f5, f3, f1
    lfs f2, lbl_80279DE4(r2)
    lwz r28, 0xa0(r3)
    fsubs f1, f0, f4
    fsubs f3, f2, f5
    fadds f2, f2, f5
    fadds f0, f0, f4
    fctiwz f3, f3
    fctiwz f2, f2
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f3, 0x10(r1)
    stfd f2, 0x18(r1)
    lwz r3, 0x14(r1)
    stfd f1, 0x20(r1)
    lwz r4, 0x1c(r1)
    stfd f0, 0x28(r1)
    lwz r5, 0x24(r1)
    lwz r6, 0x2c(r1)
    bl fn_800828E8
    lis r3, lbl_802231E8@ha
    lfd f30, lbl_80279E10(r2)
    lfs f31, lbl_80279DEC(r2)
    addi r30, r3, lbl_802231E8@l
    li r29, 0x0
    lis r31, 0x4330
    b lbl_800DA5A4
lbl_800DA254:
    xoris r0, r29, 0x8000
    stw r31, 0x28(r1)
    lfs f1, 0x40(r27)
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f30
    fadds f1, f1, f0
    fcmpo cr0, f1, f31
    ble lbl_800DA59C
    lfs f0, lbl_80279DF0(r2)
    fcmpo cr0, f1, f0
    bge lbl_800DA59C
    rlwinm. r0, r3, 0, 7, 7
    beq lbl_800DA2E8
    lbz r4, 0xc0(r27)
    lbz r3, 0xc1(r27)
    subi r0, r4, 0xc8
    srawi r4, r0, 31
    clrlwi r0, r0, 24
    subic. r3, r3, 0xc8
    andc r0, r0, r4
    stb r0, 0x8(r1)
    bge lbl_800DA2BC
    li r0, 0x0
    stb r0, 0x9(r1)
    b lbl_800DA2C0
lbl_800DA2BC:
    stb r3, 0x9(r1)
lbl_800DA2C0:
    lbz r3, 0xc2(r27)
    subic. r0, r3, 0xc8
    bge lbl_800DA2D8
    li r0, 0x0
    stb r0, 0xa(r1)
    b lbl_800DA2DC
lbl_800DA2D8:
    stb r0, 0xa(r1)
lbl_800DA2DC:
    lbz r0, 0xc3(r27)
    stb r0, 0xb(r1)
    b lbl_800DA2F0
lbl_800DA2E8:
    lwz r0, 0xc0(r27)
    stw r0, 0x8(r1)
lbl_800DA2F0:
    xoris r0, r29, 0x8000
    lis r5, 0x4330
    stw r0, 0x24(r1)
    lis r3, lbl_8021166C@ha
    lwz r4, 0x0(r28)
    addi r0, r3, lbl_8021166C@l
    stw r5, 0x20(r1)
    li r3, 0x32
    lfd f1, lbl_80279E10(r2)
    rlwinm r4, r4, 3, 21, 28
    lfd f0, 0x20(r1)
    add r4, r0, r4
    lfs f2, 0x40(r27)
    li r6, 0x0
    fsubs f0, f0, f1
    lfs f4, lbl_80279DF4(r2)
    lfs f3, 0x3c(r27)
    li r8, 0x1e
    lfs f1, lbl_80279DF8(r2)
    li r9, 0x20
    fadds f0, f2, f0
    lwz r7, 0x8(r1)
    fadds f2, f4, f3
    lwz r10, 0x4(r4)
    fadds f0, f1, f0
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x28(r1)
    stfd f0, 0x18(r1)
    lwz r4, 0x2c(r1)
    lwz r5, 0x1c(r1)
    bl fn_80082364
    lwz r4, 0x0(r28)
    rlwinm. r0, r4, 0, 7, 7
    bne lbl_800DA420
    lis r3, lbl_8021166C@ha
    rlwinm r0, r4, 3, 21, 28
    addi r3, r3, lbl_8021166C@l
    lwz r4, 0x20(r30)
    lwzx r0, r3, r0
    cmplw r4, r0
    bge lbl_800DA420
    lbz r4, 0xc0(r27)
    lis r3, 0x4330
    lbz r0, 0xc3(r27)
    stw r4, 0x2c(r1)
    lfd f4, lbl_80279E18(r2)
    stw r3, 0x28(r1)
    lfs f3, lbl_80279DFC(r2)
    lfd f0, 0x28(r1)
    stw r4, 0x1c(r1)
    fsubs f1, f0, f4
    lfs f2, lbl_80279E00(r2)
    stw r3, 0x18(r1)
    fmuls f3, f3, f1
    lfd f0, 0x18(r1)
    stw r4, 0x34(r1)
    fsubs f1, f0, f4
    stw r3, 0x30(r1)
    fctiwz f3, f3
    lfd f0, 0x30(r1)
    fmuls f1, f2, f1
    stfd f3, 0x20(r1)
    fsubs f0, f0, f4
    fctiwz f1, f1
    lwz r4, 0x24(r1)
    stb r0, 0xb(r1)
    fmuls f0, f2, f0
    stfd f1, 0x10(r1)
    fctiwz f0, f0
    lwz r3, 0x14(r1)
    stb r4, 0x8(r1)
    stfd f0, 0x38(r1)
    lwz r0, 0x3c(r1)
    stb r3, 0x9(r1)
    stb r0, 0xa(r1)
lbl_800DA420:
    lwz r0, 0x0(r28)
    clrlwi r5, r0, 24
    cmpwi r5, 0x1f
    beq lbl_800DA4AC
    xoris r0, r29, 0x8000
    lis r4, 0x4330
    stw r0, 0x34(r1)
    lis r3, lbl_80211488@ha
    lfs f3, lbl_80279DF4(r2)
    slwi r0, r5, 2
    stw r4, 0x30(r1)
    addi r3, r3, lbl_80211488@l
    lfs f2, 0x3c(r27)
    li r5, 0x18
    lfd f1, lbl_80279E10(r2)
    li r6, 0x18
    lfd f0, 0x30(r1)
    fadds f2, f3, f2
    lfs f3, lbl_80279E04(r2)
    la r8, lbl_80279E08(r2)
    fsubs f0, f0, f1
    lfs f1, 0x40(r27)
    fadds f2, f3, f2
    lwz r7, 0x8(r1)
    fadds f0, f1, f0
    lwzx r9, r3, r0
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x38(r1)
    stfd f0, 0x28(r1)
    lwz r3, 0x3c(r1)
    lwz r4, 0x2c(r1)
    crclr 6
    bl print_text_to_screen
    b lbl_800DA524
lbl_800DA4AC:
    xoris r0, r29, 0x8000
    lis r4, 0x4330
    stw r0, 0x34(r1)
    lis r3, lbl_80211488@ha
    lfs f3, lbl_80279DF4(r2)
    slwi r0, r5, 2
    stw r4, 0x30(r1)
    addi r3, r3, lbl_80211488@l
    lfs f2, 0x3c(r27)
    li r5, 0x16
    lfd f1, lbl_80279E10(r2)
    li r6, 0x16
    lfd f0, 0x30(r1)
    fadds f2, f3, f2
    lfs f3, lbl_80279E04(r2)
    la r8, lbl_80279E08(r2)
    fsubs f0, f0, f1
    lfs f1, 0x40(r27)
    fadds f2, f3, f2
    lwz r7, 0x8(r1)
    fadds f0, f1, f0
    lwzx r9, r3, r0
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x38(r1)
    stfd f0, 0x28(r1)
    lwz r3, 0x3c(r1)
    lwz r4, 0x2c(r1)
    crclr 6
    bl print_text_to_screen
lbl_800DA524:
    xoris r5, r29, 0x8000
    lis r0, 0x4330
    stw r0, 0x30(r1)
    lis r3, lbl_8021166C@ha
    lfs f1, lbl_80279DF4(r2)
    addi r4, r3, lbl_8021166C@l
    lfs f0, 0x3c(r27)
    mr r3, r27
    stw r5, 0x34(r1)
    fadds f2, f1, f0
    lfs f3, lbl_80279E04(r2)
    lfd f1, lbl_80279E10(r2)
    lfd f0, 0x30(r1)
    fadds f2, f3, f2
    lfs f3, lbl_80279E0C(r2)
    fsubs f0, f0, f1
    lfs f1, 0x40(r27)
    lwz r0, 0x0(r28)
    fadds f2, f3, f2
    fadds f0, f1, f0
    rlwinm r0, r0, 3, 21, 28
    lwz r6, 0x8(r1)
    fctiwz f1, f2
    lwzx r7, r4, r0
    fctiwz f0, f0
    stfd f1, 0x38(r1)
    stfd f0, 0x28(r1)
    lwz r4, 0x3c(r1)
    lwz r5, 0x2c(r1)
    bl fn_800DA5E8
lbl_800DA59C:
    addi r28, r28, 0x4
    addi r29, r29, 0x25
lbl_800DA5A4:
    lwz r3, 0x0(r28)
    cmpwi r3, -0x1
    bne lbl_800DA254
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
    psq_l f31, 0x78(r1), 0, 0
    lfd f31, 0x70(r1)
    psq_l f30, 0x68(r1), 0, 0
    lfd f30, 0x60(r1)
    lmw r27, 0x4c(r1)
    lwz r0, 0x84(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_800DA5E8() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    addi r3, r1, 0x8
    stmw r25, 0x24(r1)
    mr r25, r4
    mr r26, r5
    mr r27, r6
    mr r5, r7
    la r4, lbl_80279E20(r2)
    crclr 6
    bl sprintf
    mr r31, r3
    addi r30, r1, 0x8
    li r28, 0x0
    li r29, 0x0
    b lbl_800DA688
lbl_800DA62C:
    cmpwi r28, 0x0
    bne lbl_800DA648
    lbz r0, 0x0(r30)
    extsb r3, r0
    subic. r0, r3, 0x30
    beq lbl_800DA648
    li r28, 0x1
lbl_800DA648:
    cmpwi r28, 0x1
    bne lbl_800DA67C
    lbz r0, 0x0(r30)
    mr r3, r25
    mr r4, r26
    mr r7, r27
    extsb r6, r0
    li r5, 0x18
    subi r9, r6, 0x30
    li r6, 0x18
    la r8, lbl_80279E28(r2)
    crclr 6
    bl print_text_to_screen
lbl_800DA67C:
    addi r25, r25, 0x10
    addi r30, r30, 0x1
    addi r29, r29, 0x1
lbl_800DA688:
    cmpw r29, r31
    blt lbl_800DA62C
    mr r4, r26
    mr r7, r27
    addi r3, r25, 0x8
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80279E2C(r2)
    crclr 6
    bl print_text_to_screen
    lmw r25, 0x24(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_800DA6C4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80222BA8@ha
    li r4, 0x1e8
    stw r0, 0x14(r1)
    addi r3, r3, lbl_80222BA8@l
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    bl F_LoadMalloc
    li r4, -0x1
    mr r31, r3
    li r5, 0x1e8
    bl memset
    li r30, 0x0
    li r3, 0x1
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800DA71C
    slwi r0, r30, 2
    li r3, 0x0
    stwx r3, r31, r0
    li r30, 0x1
lbl_800DA71C:
    li r3, 0x400
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800DA73C
    slwi r0, r30, 2
    li r3, 0x1
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DA73C:
    li r3, 0x2
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800DA75C
    slwi r0, r30, 2
    li r3, 0x2
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DA75C:
    li r3, 0x300
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800DA77C
    slwi r0, r30, 2
    li r3, 0x3
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DA77C:
    lis r3, 0x1
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DA79C
    slwi r0, r30, 2
    li r3, 0x4
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DA79C:
    li r3, 0x4000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DA7BC
    slwi r0, r30, 2
    li r3, 0x5
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DA7BC:
    lis r3, 0x200
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DA7DC
    slwi r0, r30, 2
    li r3, 0x6
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DA7DC:
    li r3, 0x1000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DA7FC
    slwi r0, r30, 2
    li r3, 0x7
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DA7FC:
    li r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DA81C
    slwi r0, r30, 2
    li r3, 0x8
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DA81C:
    lis r3, 0x400
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DA83C
    slwi r0, r30, 2
    li r3, 0x9
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DA83C:
    li r3, 0x4
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DA85C
    slwi r0, r30, 2
    li r3, 0xa
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DA85C:
    lis r3, 0x4
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DA87C
    slwi r0, r30, 2
    li r3, 0xb
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DA87C:
    lis r3, 0x800
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DA89C
    slwi r0, r30, 2
    li r3, 0xc
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DA89C:
    li r3, 0x200
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DA8BC
    slwi r0, r30, 2
    li r3, 0xd
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DA8BC:
    li r3, 0x2000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DA8DC
    slwi r0, r30, 2
    li r3, 0xe
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DA8DC:
    lis r3, 0x1
    addi r3, r3, -0x8000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DA900
    slwi r0, r30, 2
    li r3, 0xf
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DA900:
    lis r3, 0x2
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DA920
    slwi r0, r30, 2
    li r3, 0x10
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DA920:
    lis r3, 0x8
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DA940
    slwi r0, r30, 2
    li r3, 0x11
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DA940:
    lis r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DA960
    slwi r0, r30, 2
    li r3, 0x12
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DA960:
    lis r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DA980
    slwi r0, r30, 2
    li r3, 0x13
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DA980:
    lis r3, 0x2000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DA9A0
    slwi r0, r30, 2
    li r3, 0x14
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DA9A0:
    lis r3, 0x4000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DA9C0
    slwi r0, r30, 2
    li r3, 0x15
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DA9C0:
    lis r3, 0x1000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DA9E0
    slwi r0, r30, 2
    li r3, 0x16
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DA9E0:
    li r3, 0x100
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800DAA00
    slwi r0, r30, 2
    li r3, 0x17
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAA00:
    li r3, 0x200
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800DAA20
    slwi r0, r30, 2
    li r3, 0x18
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAA20:
    li r3, 0x800
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800DAA40
    slwi r0, r30, 2
    li r3, 0x19
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAA40:
    li r3, 0x2000
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800DAA60
    slwi r0, r30, 2
    li r3, 0x1a
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAA60:
    li r3, 0x4000
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800DAA80
    slwi r0, r30, 2
    li r3, 0x1b
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAA80:
    lis r3, 0x1
    addi r3, r3, -0x8000
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800DAAA4
    slwi r0, r30, 2
    li r3, 0x1c
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAAA4:
    lis r3, 0x2
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800DAAC4
    slwi r0, r30, 2
    li r3, 0x1d
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAAC4:
    lis r3, 0x4
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800DAAE4
    slwi r0, r30, 2
    li r3, 0x1e
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAAE4:
    lis r3, 0x40
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800DAB04
    slwi r0, r30, 2
    li r3, 0x1f
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAB04:
    li r3, 0x1
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800DAB24
    slwi r0, r30, 2
    li r3, 0x20
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAB24:
    li r3, 0x4
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800DAB44
    slwi r0, r30, 2
    li r3, 0x21
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAB44:
    li r3, 0x10
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800DAB64
    slwi r0, r30, 2
    li r3, 0x22
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAB64:
    li r3, 0x20
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800DAB84
    slwi r0, r30, 2
    li r3, 0x23
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAB84:
    li r3, 0x4
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800DABA4
    slwi r0, r30, 2
    li r3, 0x24
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DABA4:
    li r3, 0x8
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800DABC4
    slwi r0, r30, 2
    li r3, 0x25
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DABC4:
    li r3, 0x10
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800DABE4
    slwi r0, r30, 2
    li r3, 0x26
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DABE4:
    li r3, 0x80
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800DAC04
    slwi r0, r30, 2
    li r3, 0x27
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAC04:
    li r3, 0x20
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800DAC24
    slwi r0, r30, 2
    li r3, 0x28
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAC24:
    li r3, 0x40
    bl get_options_unlocked
    cmpwi r3, 0x0
    beq lbl_800DAC44
    slwi r0, r30, 2
    li r3, 0x29
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAC44:
    li r3, 0x400
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_800DAC64
    slwi r0, r30, 2
    li r3, 0x2a
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAC64:
    li r3, 0x800
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_800DAC84
    slwi r0, r30, 2
    li r3, 0x2b
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAC84:
    li r3, 0x1000
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_800DACA4
    slwi r0, r30, 2
    li r3, 0x2c
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DACA4:
    li r3, 0x2000
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_800DACC4
    slwi r0, r30, 2
    li r3, 0x2d
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DACC4:
    li r3, 0x100
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DACE4
    slwi r0, r30, 2
    li r3, 0x2e
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DACE4:
    li r3, 0x2
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DAD04
    slwi r0, r30, 2
    li r3, 0x2f
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAD04:
    li r3, 0x80
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DAD24
    slwi r0, r30, 2
    li r3, 0x30
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAD24:
    li r3, 0x8
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DAD44
    slwi r0, r30, 2
    li r3, 0x31
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAD44:
    li r3, 0x4
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DAD64
    slwi r0, r30, 2
    li r3, 0x32
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAD64:
    li r3, 0x40
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DAD84
    slwi r0, r30, 2
    li r3, 0x33
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAD84:
    li r3, 0x2000
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DADA4
    slwi r0, r30, 2
    li r3, 0x34
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DADA4:
    li r3, 0x800
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DADC4
    slwi r0, r30, 2
    li r3, 0x35
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DADC4:
    li r3, 0x10
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DADE4
    slwi r0, r30, 2
    li r3, 0x36
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DADE4:
    lis r3, 0x200
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DAE04
    slwi r0, r30, 2
    li r3, 0x37
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAE04:
    li r3, 0x400
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DAE24
    slwi r0, r30, 2
    li r3, 0x38
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAE24:
    li r3, 0x200
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DAE44
    slwi r0, r30, 2
    li r3, 0x39
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAE44:
    lis r3, 0x100
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DAE64
    slwi r0, r30, 2
    li r3, 0x3a
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAE64:
    li r3, 0x20
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DAE84
    slwi r0, r30, 2
    li r3, 0x3b
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAE84:
    lis r3, 0x800
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DAEA4
    slwi r0, r30, 2
    li r3, 0x3c
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAEA4:
    lis r3, 0x1
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DAEC4
    slwi r0, r30, 2
    li r3, 0x3d
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAEC4:
    li r3, 0x1000
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DAEE4
    slwi r0, r30, 2
    li r3, 0x3e
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAEE4:
    lis r3, 0x4
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DAF04
    slwi r0, r30, 2
    li r3, 0x3f
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAF04:
    lis r3, 0x400
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DAF24
    slwi r0, r30, 2
    li r3, 0x40
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAF24:
    li r3, 0x4000
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DAF44
    slwi r0, r30, 2
    li r3, 0x41
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAF44:
    lis r3, 0x20
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DAF64
    slwi r0, r30, 2
    li r3, 0x42
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAF64:
    lis r3, 0x4000
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DAF84
    slwi r0, r30, 2
    li r3, 0x43
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAF84:
    lis r3, 0x80
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DAFA4
    slwi r0, r30, 2
    li r3, 0x44
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAFA4:
    lis r3, 0x2000
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DAFC4
    slwi r0, r30, 2
    li r3, 0x45
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAFC4:
    lis r3, 0x8
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DAFE4
    slwi r0, r30, 2
    li r3, 0x46
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DAFE4:
    lis r3, 0x40
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DB004
    slwi r0, r30, 2
    li r3, 0x47
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB004:
    lis r3, 0x1000
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DB024
    slwi r0, r30, 2
    li r3, 0x48
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB024:
    li r3, 0x100
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB044
    slwi r0, r30, 2
    li r3, 0x49
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB044:
    li r3, 0x2
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB064
    slwi r0, r30, 2
    li r3, 0x4a
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB064:
    li r3, 0x80
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB084
    slwi r0, r30, 2
    li r3, 0x4b
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB084:
    li r3, 0x8
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB0A4
    slwi r0, r30, 2
    li r3, 0x4c
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB0A4:
    li r3, 0x4
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB0C4
    slwi r0, r30, 2
    li r3, 0x4d
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB0C4:
    li r3, 0x40
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB0E4
    slwi r0, r30, 2
    li r3, 0x4e
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB0E4:
    li r3, 0x2000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB104
    slwi r0, r30, 2
    li r3, 0x4f
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB104:
    li r3, 0x800
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB124
    slwi r0, r30, 2
    li r3, 0x50
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB124:
    li r3, 0x10
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB144
    slwi r0, r30, 2
    li r3, 0x51
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB144:
    lis r3, 0x200
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB164
    slwi r0, r30, 2
    li r3, 0x52
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB164:
    li r3, 0x400
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB184
    slwi r0, r30, 2
    li r3, 0x53
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB184:
    li r3, 0x200
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB1A4
    slwi r0, r30, 2
    li r3, 0x54
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB1A4:
    lis r3, 0x100
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB1C4
    slwi r0, r30, 2
    li r3, 0x55
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB1C4:
    li r3, 0x20
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB1E4
    slwi r0, r30, 2
    li r3, 0x56
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB1E4:
    lis r3, 0x800
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB204
    slwi r0, r30, 2
    li r3, 0x57
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB204:
    lis r3, 0x1
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB224
    slwi r0, r30, 2
    li r3, 0x58
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB224:
    li r3, 0x1000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB244
    slwi r0, r30, 2
    li r3, 0x59
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB244:
    lis r3, 0x4
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB264
    slwi r0, r30, 2
    li r3, 0x5a
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB264:
    lis r3, 0x400
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB284
    slwi r0, r30, 2
    li r3, 0x5b
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB284:
    li r3, 0x4000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB2A4
    slwi r0, r30, 2
    li r3, 0x5c
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB2A4:
    lis r3, 0x20
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB2C4
    slwi r0, r30, 2
    li r3, 0x5d
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB2C4:
    lis r3, 0x4000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB2E4
    slwi r0, r30, 2
    li r3, 0x5e
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB2E4:
    lis r3, 0x80
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB304
    slwi r0, r30, 2
    li r3, 0x5f
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB304:
    lis r3, 0x2000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB324
    slwi r0, r30, 2
    li r3, 0x60
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB324:
    lis r3, 0x8
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB344
    slwi r0, r30, 2
    li r3, 0x61
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB344:
    lis r3, 0x40
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB364
    slwi r0, r30, 2
    li r3, 0x62
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB364:
    lis r3, 0x1000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DB384
    slwi r0, r30, 2
    li r3, 0x63
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB384:
    li r3, 0x1
    bl fn_8000ABE8
    cmpwi r3, 0x0
    beq lbl_800DB3A4
    slwi r0, r30, 2
    li r3, 0x64
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB3A4:
    li r3, 0x2
    bl fn_8000ABE8
    cmpwi r3, 0x0
    beq lbl_800DB3C4
    slwi r0, r30, 2
    li r3, 0x65
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB3C4:
    li r3, 0x8
    bl fn_8000ABE8
    cmpwi r3, 0x0
    beq lbl_800DB3E4
    slwi r0, r30, 2
    li r3, 0x66
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB3E4:
    li r3, 0x10
    bl fn_8000ABE8
    cmpwi r3, 0x0
    beq lbl_800DB404
    slwi r0, r30, 2
    li r3, 0x67
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB404:
    li r3, 0x20
    bl fn_8000ABE8
    cmpwi r3, 0x0
    beq lbl_800DB424
    slwi r0, r30, 2
    li r3, 0x68
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB424:
    li r3, 0x100
    bl fn_8000ABE8
    cmpwi r3, 0x0
    beq lbl_800DB444
    slwi r0, r30, 2
    li r3, 0x69
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB444:
    li r3, 0x200
    bl fn_8000ABE8
    cmpwi r3, 0x0
    beq lbl_800DB464
    slwi r0, r30, 2
    li r3, 0x6a
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB464:
    li r3, 0x1000
    bl fn_8000ABE8
    cmpwi r3, 0x0
    beq lbl_800DB484
    slwi r0, r30, 2
    li r3, 0x6b
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB484:
    li r3, 0x2000
    bl fn_8000ABE8
    cmpwi r3, 0x0
    beq lbl_800DB4A4
    slwi r0, r30, 2
    li r3, 0x6c
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB4A4:
    lis r3, 0x1
    addi r3, r3, -0x8000
    bl fn_8000ABE8
    cmpwi r3, 0x0
    beq lbl_800DB4C8
    slwi r0, r30, 2
    li r3, 0x6d
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB4C8:
    lis r3, 0x2000
    bl fn_8000ABE8
    cmpwi r3, 0x0
    beq lbl_800DB4E8
    slwi r0, r30, 2
    li r3, 0x6e
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB4E8:
    lis r3, 0x4000
    bl fn_8000ABE8
    cmpwi r3, 0x0
    beq lbl_800DB508
    slwi r0, r30, 2
    li r3, 0x6f
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB508:
    lis r3, 0x8000
    bl fn_8000ABE8
    cmpwi r3, 0x0
    beq lbl_800DB528
    slwi r0, r30, 2
    li r3, 0x70
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB528:
    lis r3, 0x100
    bl fn_8000AD04
    cmpwi r3, 0x0
    beq lbl_800DB548
    slwi r0, r30, 2
    li r3, 0x71
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB548:
    lis r3, 0x200
    bl fn_8000AD04
    cmpwi r3, 0x0
    beq lbl_800DB568
    slwi r0, r30, 2
    li r3, 0x72
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB568:
    lis r3, 0x400
    bl fn_8000AD04
    cmpwi r3, 0x0
    beq lbl_800DB588
    slwi r0, r30, 2
    li r3, 0x73
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB588:
    lis r3, 0x800
    bl fn_8000AD04
    cmpwi r3, 0x0
    beq lbl_800DB5A8
    slwi r0, r30, 2
    li r3, 0x74
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB5A8:
    lis r3, 0x1000
    bl fn_8000AD04
    cmpwi r3, 0x0
    beq lbl_800DB5C8
    slwi r0, r30, 2
    li r3, 0x75
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB5C8:
    lis r3, 0x2000
    bl fn_8000AD04
    cmpwi r3, 0x0
    beq lbl_800DB5E8
    slwi r0, r30, 2
    li r3, 0x76
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB5E8:
    lis r3, 0x4000
    bl fn_8000AD04
    cmpwi r3, 0x0
    beq lbl_800DB608
    slwi r0, r30, 2
    li r3, 0x77
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB608:
    lis r3, 0x8000
    bl fn_8000AD04
    cmpwi r3, 0x0
    beq lbl_800DB624
    slwi r0, r30, 2
    li r3, 0x78
    stwx r3, r31, r0
lbl_800DB624:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800DB640() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x3c00
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    li r31, 0x0
    bl fn_8000B0A8
    cmpwi r3, 0x3c00
    bne lbl_800DB668
    li r31, 0x1
lbl_800DB668:
    lis r3, 0x8
    subi r3, r3, 0x1
    bl get_options_unlocked
    subis r0, r3, 0x7
    cmplwi r0, 0xffff
    bne lbl_800DB684
    addi r31, r31, 0x1
lbl_800DB684:
    lis r3, 0x353f
    addi r3, r3, 0x7f7f
    bl get_stg_unlocked
    subis r0, r3, 0x353f
    cmplwi r0, 0x7f7f
    bne lbl_800DB6A0
    addi r31, r31, 0x1
lbl_800DB6A0:
    lis r3, 0xffed
    addi r3, r3, 0x7ffe
    bl get_chr_file_1
    addis r0, r3, 0x13
    cmplwi r0, 0x7ffe
    bne lbl_800DB6CC
    li r3, 0x3ff
    bl get_chr_file_2
    cmpwi r3, 0x3ff
    bne lbl_800DB6CC
    addi r31, r31, 0x1
lbl_800DB6CC:
    lis r3, 0xffed
    addi r3, r3, 0x7ffe
    bl get_voice_samples_1
    addis r0, r3, 0x13
    cmplwi r0, 0x7ffe
    bne lbl_800DB6F8
    li r3, 0x3ff
    bl get_voice_samples_2
    cmpwi r3, 0x3ff
    bne lbl_800DB6F8
    addi r31, r31, 0x1
lbl_800DB6F8:
    lis r3, 0xe001
    subi r3, r3, 0x4cc5
    bl fn_8000ABE8
    addis r0, r3, 0x2000
    cmplwi r0, 0xb33b
    bne lbl_800DB714
    addi r31, r31, 0x1
lbl_800DB714:
    lis r3, 0xff00
    bl fn_8000AD04
    addis r0, r3, 0x100
    cmplwi r0, 0x0
    bne lbl_800DB72C
    addi r31, r31, 0x1
lbl_800DB72C:
    cmpwi r31, 0x7
    bne lbl_800DB73C
    li r3, 0x1
    b lbl_800DB740
lbl_800DB73C:
    li r3, 0x0
lbl_800DB740:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800DB754() {
    nofralloc
    li r4, 0x0
    b lbl_800DB764
lbl_800DB75C:
    addi r4, r4, 0x1
    addi r3, r3, 0x4
lbl_800DB764:
    lwz r0, 0x0(r3)
    cmpwi r0, -0x1
    bne lbl_800DB75C
    mr r3, r4
    blr
}

asm void fn_800DB778() {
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

asm void fn_800DB7A4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80222BA8@ha
    li r4, 0x1e8
    stw r0, 0x14(r1)
    addi r3, r3, lbl_80222BA8@l
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    bl F_LoadMalloc
    li r4, -0x1
    mr r31, r3
    li r5, 0x1e8
    bl memset
    li r30, 0x0
    li r3, 0x2
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_800DB82C
    li r3, 0x1
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_800DB82C
    li r3, 0x4000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DB82C
    li r3, 0x1
    bl get_options_unlocked
    cmpwi r3, 0x0
    bne lbl_800DB82C
    slwi r0, r30, 2
    li r3, 0x0
    stwx r3, r31, r0
    li r30, 0x1
lbl_800DB82C:
    li r3, 0x10
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_800DB87C
    li r3, 0x1
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_800DB87C
    li r3, 0x2000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DB87C
    li r3, 0x400
    bl get_options_unlocked
    cmpwi r3, 0x0
    bne lbl_800DB87C
    slwi r0, r30, 2
    li r3, 0x1
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB87C:
    li r3, 0x8
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_800DB8CC
    li r3, 0x1
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_800DB8CC
    lis r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DB8CC
    li r3, 0x2
    bl get_options_unlocked
    cmpwi r3, 0x0
    bne lbl_800DB8CC
    slwi r0, r30, 2
    li r3, 0x2
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB8CC:
    li r3, -0x1
    bl fn_8000B038
    cmpwi r3, -0x1
    bne lbl_800DB8FC
    li r3, 0x300
    bl get_options_unlocked
    cmpwi r3, 0x0
    bne lbl_800DB8FC
    slwi r0, r30, 2
    li r3, 0x3
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB8FC:
    li r3, 0x1
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_800DBD18
    lis r3, 0x1
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_800DB92C
    slwi r0, r30, 2
    li r3, 0x4
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB92C:
    li r3, 0x4000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_800DB94C
    slwi r0, r30, 2
    li r3, 0x5
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB94C:
    li r3, 0x4000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DB97C
    lis r3, 0x200
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_800DB97C
    slwi r0, r30, 2
    li r3, 0x6
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB97C:
    lis r3, 0x1
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DB9AC
    li r3, 0x1000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_800DB9AC
    slwi r0, r30, 2
    li r3, 0x7
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB9AC:
    lis r3, 0x200
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DB9DC
    li r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_800DB9DC
    slwi r0, r30, 2
    li r3, 0x8
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DB9DC:
    li r3, 0x1000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DBA1C
    lis r3, 0x200
    bl fn_8000B038
    cmpwi r3, 0x0
    beq lbl_800DBA1C
    lis r3, 0x400
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_800DBA1C
    slwi r0, r30, 2
    li r3, 0x9
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBA1C:
    li r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DBA5C
    lis r3, 0x800
    bl fn_8000B038
    cmpwi r3, 0x0
    beq lbl_800DBA5C
    li r3, 0x4
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_800DBA5C
    slwi r0, r30, 2
    li r3, 0xa
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBA5C:
    li r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DBA9C
    li r3, 0x1000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DBA9C
    lis r3, 0x4
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_800DBA9C
    slwi r0, r30, 2
    li r3, 0xb
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBA9C:
    lis r3, 0x4
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DBACC
    lis r3, 0x800
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_800DBACC
    slwi r0, r30, 2
    li r3, 0xc
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBACC:
    lis r3, 0x4
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DBB0C
    lis r3, 0x2000
    bl fn_8000B038
    cmpwi r3, 0x0
    beq lbl_800DBB0C
    li r3, 0x200
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_800DBB0C
    slwi r0, r30, 2
    li r3, 0xd
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBB0C:
    lis r3, 0x800
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DBB4C
    lis r3, 0x1000
    bl fn_8000B038
    cmpwi r3, 0x0
    beq lbl_800DBB4C
    li r3, 0x2000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_800DBB4C
    slwi r0, r30, 2
    li r3, 0xe
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBB4C:
    li r3, 0x200
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DBB80
    lis r3, 0x1
    addi r3, r3, -0x8000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_800DBB80
    slwi r0, r30, 2
    li r3, 0xf
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBB80:
    li r3, 0x2000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DBBB0
    lis r3, 0x2
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_800DBBB0
    slwi r0, r30, 2
    li r3, 0x10
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBBB0:
    lis r3, 0x1
    addi r3, r3, -0x8000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DBBF4
    lis r3, 0x2
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DBBF4
    lis r3, 0x8
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_800DBBF4
    slwi r0, r30, 2
    li r3, 0x11
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBBF4:
    lis r3, 0x8
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DBC24
    lis r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_800DBC24
    slwi r0, r30, 2
    li r3, 0x12
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBC24:
    lis r3, 0x8
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DBC54
    lis r3, 0x20
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_800DBC54
    slwi r0, r30, 2
    li r3, 0x13
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBC54:
    lis r3, 0x8
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DBC94
    lis r3, 0x4000
    bl fn_8000B038
    cmpwi r3, 0x0
    beq lbl_800DBC94
    lis r3, 0x2000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_800DBC94
    slwi r0, r30, 2
    li r3, 0x14
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBC94:
    lis r3, 0x2000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DBCD4
    lis r3, 0x40
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DBCD4
    lis r3, 0x4000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_800DBCD4
    slwi r0, r30, 2
    li r3, 0x15
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBCD4:
    lis r3, 0x4000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DBD18
    lis r3, 0xff00
    bl fn_8000AD04
    addis r0, r3, 0x100
    cmplwi r0, 0x0
    bne lbl_800DBD18
    lis r3, 0x1000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    bne lbl_800DBD18
    slwi r0, r30, 2
    li r3, 0x16
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBD18:
    li r3, 0x1
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_800DBF90
    li r3, 0x100
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_800DBD48
    slwi r0, r30, 2
    li r3, 0x17
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBD48:
    li r3, 0x100
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800DBD78
    li r3, 0x200
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_800DBD78
    slwi r0, r30, 2
    li r3, 0x18
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBD78:
    li r3, 0x200
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800DBDA8
    li r3, 0x800
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_800DBDA8
    slwi r0, r30, 2
    li r3, 0x19
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBDA8:
    li r3, 0x800
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800DBDD8
    li r3, 0x2000
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_800DBDD8
    slwi r0, r30, 2
    li r3, 0x1a
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBDD8:
    li r3, 0x2000
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800DBE08
    li r3, 0x4000
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_800DBE08
    slwi r0, r30, 2
    li r3, 0x1b
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBE08:
    li r3, 0x4000
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800DBE3C
    lis r3, 0x1
    addi r3, r3, -0x8000
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_800DBE3C
    slwi r0, r30, 2
    li r3, 0x1c
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBE3C:
    lis r3, 0x1
    addi r3, r3, -0x8000
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800DBE70
    lis r3, 0x2
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_800DBE70
    slwi r0, r30, 2
    li r3, 0x1d
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBE70:
    lis r3, 0x2
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800DBEA0
    lis r3, 0x4
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_800DBEA0
    slwi r0, r30, 2
    li r3, 0x1e
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBEA0:
    lis r3, 0x4
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800DBED0
    lis r3, 0x40
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_800DBED0
    slwi r0, r30, 2
    li r3, 0x1f
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBED0:
    lis r3, 0x40
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800DBF00
    li r3, 0x1
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_800DBF00
    slwi r0, r30, 2
    li r3, 0x20
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBF00:
    li r3, 0x1
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800DBF30
    li r3, 0x4
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_800DBF30
    slwi r0, r30, 2
    li r3, 0x21
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBF30:
    li r3, 0x4
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800DBF60
    li r3, 0x10
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_800DBF60
    slwi r0, r30, 2
    li r3, 0x22
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBF60:
    li r3, 0x10
    bl get_stg_unlocked
    cmpwi r3, 0x0
    beq lbl_800DBF90
    li r3, 0x20
    bl get_stg_unlocked
    cmpwi r3, 0x0
    bne lbl_800DBF90
    slwi r0, r30, 2
    li r3, 0x23
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBF90:
    li r3, 0x10
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_800DBFC0
    li r3, 0x4
    bl get_options_unlocked
    cmpwi r3, 0x0
    bne lbl_800DBFC0
    slwi r0, r30, 2
    li r3, 0x24
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBFC0:
    li r3, 0x20
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_800DBFF0
    li r3, 0x8
    bl get_options_unlocked
    cmpwi r3, 0x0
    bne lbl_800DBFF0
    slwi r0, r30, 2
    li r3, 0x25
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DBFF0:
    lis r3, 0x353f
    addi r3, r3, 0x7f7f
    bl get_stg_unlocked
    subis r0, r3, 0x353f
    cmplwi r0, 0x7f7f
    bne lbl_800DC028
    li r3, 0x10
    bl get_options_unlocked
    cmpwi r3, 0x0
    bne lbl_800DC028
    slwi r0, r30, 2
    li r3, 0x26
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC028:
    li r3, 0x1
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_800DC058
    li r3, 0x80
    bl get_options_unlocked
    cmpwi r3, 0x0
    bne lbl_800DC058
    slwi r0, r30, 2
    li r3, 0x27
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC058:
    lis r3, 0x7fed
    addi r3, r3, 0x7ffe
    bl get_voice_samples_1
    subis r0, r3, 0x7fed
    cmplwi r0, 0x7ffe
    bne lbl_800DC0A0
    li r3, 0x0
    bl get_voice_samples_2
    cmpwi r3, 0x0
    bne lbl_800DC0A0
    li r3, 0x20
    bl get_options_unlocked
    cmpwi r3, 0x0
    bne lbl_800DC0A0
    slwi r0, r30, 2
    li r3, 0x28
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC0A0:
    lis r3, 0x1000
    bl get_chr_unlocked_1
    cmpwi r3, 0x0
    beq lbl_800DC0D0
    li r3, 0x40
    bl get_options_unlocked
    cmpwi r3, 0x0
    bne lbl_800DC0D0
    slwi r0, r30, 2
    li r3, 0x29
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC0D0:
    li r3, 0x200
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DC100
    li r3, 0x400
    bl fn_8000B0A8
    cmpwi r3, 0x0
    bne lbl_800DC100
    slwi r0, r30, 2
    li r3, 0x2a
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC100:
    li r3, 0x1000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DC130
    li r3, 0x800
    bl fn_8000B0A8
    cmpwi r3, 0x0
    bne lbl_800DC130
    slwi r0, r30, 2
    li r3, 0x2b
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC130:
    lis r3, 0x200
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DC170
    lis r3, 0x200
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DC170
    li r3, 0x1000
    bl fn_8000B0A8
    cmpwi r3, 0x0
    bne lbl_800DC170
    slwi r0, r30, 2
    li r3, 0x2c
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC170:
    lis r3, 0x400
    bl get_voice_samples_1
    cmpwi r3, 0x0
    beq lbl_800DC1B0
    lis r3, 0x400
    bl get_chr_file_1
    cmpwi r3, 0x0
    beq lbl_800DC1B0
    li r3, 0x2000
    bl fn_8000B0A8
    cmpwi r3, 0x0
    bne lbl_800DC1B0
    slwi r0, r30, 2
    li r3, 0x2d
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC1B0:
    li r3, 0x100
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC1E0
    li r3, 0x100
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC1E0
    slwi r0, r30, 2
    li r3, 0x2e
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC1E0:
    li r3, 0x2
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC210
    li r3, 0x2
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC210
    slwi r0, r30, 2
    li r3, 0x2f
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC210:
    li r3, 0x80
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC240
    li r3, 0x80
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC240
    slwi r0, r30, 2
    li r3, 0x30
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC240:
    li r3, 0x8
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC270
    li r3, 0x8
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC270
    slwi r0, r30, 2
    li r3, 0x31
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC270:
    li r3, 0x4
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC2A0
    li r3, 0x4
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC2A0
    slwi r0, r30, 2
    li r3, 0x32
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC2A0:
    li r3, 0x40
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC2D0
    li r3, 0x40
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC2D0
    slwi r0, r30, 2
    li r3, 0x33
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC2D0:
    li r3, 0x2000
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC300
    li r3, 0x2000
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC300
    slwi r0, r30, 2
    li r3, 0x34
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC300:
    li r3, 0x800
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC330
    li r3, 0x800
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC330
    slwi r0, r30, 2
    li r3, 0x35
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC330:
    li r3, 0x10
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC360
    li r3, 0x10
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC360
    slwi r0, r30, 2
    li r3, 0x36
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC360:
    lis r3, 0x200
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC390
    lis r3, 0x200
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC390
    slwi r0, r30, 2
    li r3, 0x37
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC390:
    li r3, 0x400
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC3C0
    li r3, 0x400
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC3C0
    slwi r0, r30, 2
    li r3, 0x38
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC3C0:
    li r3, 0x200
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC3F0
    li r3, 0x200
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC3F0
    slwi r0, r30, 2
    li r3, 0x39
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC3F0:
    lis r3, 0x100
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC420
    lis r3, 0x100
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC420
    slwi r0, r30, 2
    li r3, 0x3a
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC420:
    li r3, 0x20
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC450
    li r3, 0x20
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC450
    slwi r0, r30, 2
    li r3, 0x3b
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC450:
    lis r3, 0x800
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC480
    lis r3, 0x800
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC480
    slwi r0, r30, 2
    li r3, 0x3c
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC480:
    lis r3, 0x1
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC4B0
    lis r3, 0x1
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC4B0
    slwi r0, r30, 2
    li r3, 0x3d
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC4B0:
    li r3, 0x1000
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC4E0
    li r3, 0x1000
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC4E0
    slwi r0, r30, 2
    li r3, 0x3e
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC4E0:
    lis r3, 0x4
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC510
    lis r3, 0x4
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC510
    slwi r0, r30, 2
    li r3, 0x3f
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC510:
    lis r3, 0x400
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC540
    lis r3, 0x400
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC540
    slwi r0, r30, 2
    li r3, 0x40
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC540:
    li r3, 0x4000
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC570
    li r3, 0x4000
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC570
    slwi r0, r30, 2
    li r3, 0x41
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC570:
    lis r3, 0x20
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC5A0
    lis r3, 0x20
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC5A0
    slwi r0, r30, 2
    li r3, 0x42
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC5A0:
    lis r3, 0x4000
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC5D0
    lis r3, 0x4000
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC5D0
    slwi r0, r30, 2
    li r3, 0x43
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC5D0:
    lis r3, 0x80
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC600
    lis r3, 0x80
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC600
    slwi r0, r30, 2
    li r3, 0x44
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC600:
    lis r3, 0x2000
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC630
    lis r3, 0x2000
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC630
    slwi r0, r30, 2
    li r3, 0x45
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC630:
    lis r3, 0x8
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC660
    lis r3, 0x8
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC660
    slwi r0, r30, 2
    li r3, 0x46
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC660:
    lis r3, 0x40
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC690
    lis r3, 0x40
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC690
    slwi r0, r30, 2
    li r3, 0x47
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC690:
    lis r3, 0x1000
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC6C0
    lis r3, 0x1000
    bl get_chr_file_1
    cmpwi r3, 0x0
    bne lbl_800DC6C0
    slwi r0, r30, 2
    li r3, 0x48
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC6C0:
    li r3, 0x100
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC6F0
    li r3, 0x100
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DC6F0
    slwi r0, r30, 2
    li r3, 0x49
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC6F0:
    li r3, 0x2
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC720
    li r3, 0x2
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DC720
    slwi r0, r30, 2
    li r3, 0x4a
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC720:
    li r3, 0x80
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC750
    li r3, 0x80
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DC750
    slwi r0, r30, 2
    li r3, 0x4b
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC750:
    li r3, 0x8
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC780
    li r3, 0x8
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DC780
    slwi r0, r30, 2
    li r3, 0x4c
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC780:
    li r3, 0x4
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC7B0
    li r3, 0x4
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DC7B0
    slwi r0, r30, 2
    li r3, 0x4d
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC7B0:
    li r3, 0x40
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC7E0
    li r3, 0x40
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DC7E0
    slwi r0, r30, 2
    li r3, 0x4e
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC7E0:
    li r3, 0x2000
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC810
    li r3, 0x2000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DC810
    slwi r0, r30, 2
    li r3, 0x4f
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC810:
    li r3, 0x800
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC840
    li r3, 0x800
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DC840
    slwi r0, r30, 2
    li r3, 0x50
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC840:
    li r3, 0x10
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC870
    li r3, 0x10
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DC870
    slwi r0, r30, 2
    li r3, 0x51
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC870:
    lis r3, 0x200
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC8A0
    lis r3, 0x200
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DC8A0
    slwi r0, r30, 2
    li r3, 0x52
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC8A0:
    li r3, 0x400
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC8D0
    li r3, 0x400
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DC8D0
    slwi r0, r30, 2
    li r3, 0x53
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC8D0:
    li r3, 0x200
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC900
    li r3, 0x200
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DC900
    slwi r0, r30, 2
    li r3, 0x54
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC900:
    lis r3, 0x100
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC930
    lis r3, 0x100
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DC930
    slwi r0, r30, 2
    li r3, 0x55
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC930:
    li r3, 0x20
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC960
    li r3, 0x20
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DC960
    slwi r0, r30, 2
    li r3, 0x56
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC960:
    lis r3, 0x800
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC990
    lis r3, 0x800
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DC990
    slwi r0, r30, 2
    li r3, 0x57
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC990:
    lis r3, 0x1
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC9C0
    lis r3, 0x1
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DC9C0
    slwi r0, r30, 2
    li r3, 0x58
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC9C0:
    li r3, 0x1000
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DC9F0
    li r3, 0x1000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DC9F0
    slwi r0, r30, 2
    li r3, 0x59
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DC9F0:
    lis r3, 0x4
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DCA20
    lis r3, 0x4
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DCA20
    slwi r0, r30, 2
    li r3, 0x5a
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCA20:
    lis r3, 0x400
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DCA50
    lis r3, 0x400
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DCA50
    slwi r0, r30, 2
    li r3, 0x5b
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCA50:
    li r3, 0x4000
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DCA80
    li r3, 0x4000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DCA80
    slwi r0, r30, 2
    li r3, 0x5c
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCA80:
    lis r3, 0x20
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DCAB0
    lis r3, 0x20
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DCAB0
    slwi r0, r30, 2
    li r3, 0x5d
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCAB0:
    lis r3, 0x4000
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DCAE0
    lis r3, 0x4000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DCAE0
    slwi r0, r30, 2
    li r3, 0x5e
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCAE0:
    lis r3, 0x80
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DCB10
    lis r3, 0x80
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DCB10
    slwi r0, r30, 2
    li r3, 0x5f
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCB10:
    lis r3, 0x2000
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DCB40
    lis r3, 0x2000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DCB40
    slwi r0, r30, 2
    li r3, 0x60
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCB40:
    lis r3, 0x8
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DCB70
    lis r3, 0x8
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DCB70
    slwi r0, r30, 2
    li r3, 0x61
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCB70:
    lis r3, 0x40
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DCBA0
    lis r3, 0x40
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DCBA0
    slwi r0, r30, 2
    li r3, 0x62
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCBA0:
    lis r3, 0x1000
    bl fn_8000AED4
    cmpwi r3, 0x0
    beq lbl_800DCBD0
    lis r3, 0x1000
    bl get_voice_samples_1
    cmpwi r3, 0x0
    bne lbl_800DCBD0
    slwi r0, r30, 2
    li r3, 0x63
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCBD0:
    li r3, 0x1
    bl fn_8000ABE8
    cmpwi r3, 0x0
    bne lbl_800DCBF0
    slwi r0, r30, 2
    li r3, 0x64
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCBF0:
    li r3, 0x1
    bl fn_8000ABE8
    cmpwi r3, 0x0
    beq lbl_800DCC20
    li r3, 0x2
    bl fn_8000ABE8
    cmpwi r3, 0x0
    bne lbl_800DCC20
    slwi r0, r30, 2
    li r3, 0x65
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCC20:
    li r3, 0x2
    bl fn_8000ABE8
    cmpwi r3, 0x0
    beq lbl_800DCC50
    li r3, 0x8
    bl fn_8000ABE8
    cmpwi r3, 0x0
    bne lbl_800DCC50
    slwi r0, r30, 2
    li r3, 0x66
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCC50:
    li r3, 0x8
    bl fn_8000ABE8
    cmpwi r3, 0x0
    beq lbl_800DCC80
    li r3, 0x10
    bl fn_8000ABE8
    cmpwi r3, 0x0
    bne lbl_800DCC80
    slwi r0, r30, 2
    li r3, 0x67
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCC80:
    li r3, 0x10
    bl fn_8000ABE8
    cmpwi r3, 0x0
    beq lbl_800DCCB0
    li r3, 0x20
    bl fn_8000ABE8
    cmpwi r3, 0x0
    bne lbl_800DCCB0
    slwi r0, r30, 2
    li r3, 0x68
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCCB0:
    li r3, 0x20
    bl fn_8000ABE8
    cmpwi r3, 0x0
    beq lbl_800DCCE0
    lis r3, 0x2000
    bl fn_8000ABE8
    cmpwi r3, 0x0
    bne lbl_800DCCE0
    slwi r0, r30, 2
    li r3, 0x6e
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCCE0:
    lis r3, 0x2000
    bl fn_8000ABE8
    cmpwi r3, 0x0
    beq lbl_800DCD10
    lis r3, 0x4000
    bl fn_8000ABE8
    cmpwi r3, 0x0
    bne lbl_800DCD10
    slwi r0, r30, 2
    li r3, 0x6f
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCD10:
    lis r3, 0x4000
    bl fn_8000ABE8
    cmpwi r3, 0x0
    beq lbl_800DCD40
    lis r3, 0x8000
    bl fn_8000ABE8
    cmpwi r3, 0x0
    bne lbl_800DCD40
    slwi r0, r30, 2
    li r3, 0x70
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCD40:
    lis r3, 0x8000
    bl fn_8000ABE8
    cmpwi r3, 0x0
    beq lbl_800DCD70
    li r3, 0x100
    bl fn_8000ABE8
    cmpwi r3, 0x0
    bne lbl_800DCD70
    slwi r0, r30, 2
    li r3, 0x69
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCD70:
    li r3, 0x100
    bl fn_8000ABE8
    cmpwi r3, 0x0
    beq lbl_800DCDA0
    li r3, 0x200
    bl fn_8000ABE8
    cmpwi r3, 0x0
    bne lbl_800DCDA0
    slwi r0, r30, 2
    li r3, 0x6a
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCDA0:
    li r3, 0x200
    bl fn_8000ABE8
    cmpwi r3, 0x0
    beq lbl_800DCDD0
    li r3, 0x1000
    bl fn_8000ABE8
    cmpwi r3, 0x0
    bne lbl_800DCDD0
    slwi r0, r30, 2
    li r3, 0x6b
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCDD0:
    li r3, 0x1000
    bl fn_8000ABE8
    cmpwi r3, 0x0
    beq lbl_800DCE00
    li r3, 0x2000
    bl fn_8000ABE8
    cmpwi r3, 0x0
    bne lbl_800DCE00
    slwi r0, r30, 2
    li r3, 0x6c
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCE00:
    li r3, 0x2000
    bl fn_8000ABE8
    cmpwi r3, 0x0
    beq lbl_800DCE34
    lis r3, 0x1
    addi r3, r3, -0x8000
    bl fn_8000ABE8
    cmpwi r3, 0x0
    bne lbl_800DCE34
    slwi r0, r30, 2
    li r3, 0x6d
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCE34:
    li r3, 0x1
    bl fn_8000B0A8
    cmpwi r3, 0x0
    beq lbl_800DCFB0
    lis r3, 0x100
    bl fn_8000AD04
    cmpwi r3, 0x0
    bne lbl_800DCE64
    slwi r0, r30, 2
    li r3, 0x71
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCE64:
    lis r3, 0x100
    bl fn_8000B038
    cmpwi r3, 0x0
    beq lbl_800DCE94
    lis r3, 0x200
    bl fn_8000AD04
    cmpwi r3, 0x0
    bne lbl_800DCE94
    slwi r0, r30, 2
    li r3, 0x72
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCE94:
    lis r3, 0x200
    bl fn_8000B038
    cmpwi r3, 0x0
    beq lbl_800DCEC4
    lis r3, 0x400
    bl fn_8000AD04
    cmpwi r3, 0x0
    bne lbl_800DCEC4
    slwi r0, r30, 2
    li r3, 0x73
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCEC4:
    lis r3, 0x400
    bl fn_8000B038
    cmpwi r3, 0x0
    beq lbl_800DCEF4
    lis r3, 0x800
    bl fn_8000AD04
    cmpwi r3, 0x0
    bne lbl_800DCEF4
    slwi r0, r30, 2
    li r3, 0x74
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCEF4:
    lis r3, 0x800
    bl fn_8000B038
    cmpwi r3, 0x0
    beq lbl_800DCF24
    lis r3, 0x1000
    bl fn_8000AD04
    cmpwi r3, 0x0
    bne lbl_800DCF24
    slwi r0, r30, 2
    li r3, 0x75
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCF24:
    lis r3, 0x1000
    bl fn_8000B038
    cmpwi r3, 0x0
    beq lbl_800DCF54
    lis r3, 0x2000
    bl fn_8000AD04
    cmpwi r3, 0x0
    bne lbl_800DCF54
    slwi r0, r30, 2
    li r3, 0x76
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCF54:
    lis r3, 0x2000
    bl fn_8000B038
    cmpwi r3, 0x0
    beq lbl_800DCF84
    lis r3, 0x4000
    bl fn_8000AD04
    cmpwi r3, 0x0
    bne lbl_800DCF84
    slwi r0, r30, 2
    li r3, 0x77
    stwx r3, r31, r0
    addi r30, r30, 0x1
lbl_800DCF84:
    lis r3, 0x4000
    bl fn_8000B038
    cmpwi r3, 0x0
    beq lbl_800DCFB0
    lis r3, 0x8000
    bl fn_8000AD04
    cmpwi r3, 0x0
    bne lbl_800DCFB0
    slwi r0, r30, 2
    li r3, 0x78
    stwx r3, r31, r0
lbl_800DCFB0:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800DCFCC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8009FBD4
    lis r3, lbl_80202694@ha
    li r4, 0x3
    addi r3, r3, lbl_80202694@l
    li r5, 0x0
    bl seq_init
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800DD000() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    lis r11, 0x8889
    lis r12, 0x91a3
    stw r0, 0x54(r1)
    subi r0, r12, 0x4c3b
    mulhwu r12, r0, r10
    subi r11, r11, 0x7777
    stmw r15, 0xc(r1)
    mr r20, r3
    lwz r26, 0x5c(r1)
    mr r21, r4
    srwi r31, r12, 11
    rlwinm. r0, r26, 0, 19, 19
    mulli r3, r31, 0xe10
    lwz r25, 0x58(r1)
    mr r22, r7
    mr r23, r8
    mulhwu r0, r11, r10
    mr r24, r9
    subf r3, r3, r10
    mulhwu r3, r11, r3
    srwi r0, r0, 5
    mulli r0, r0, 0x3c
    srwi r16, r3, 5
    subf r4, r0, r10
    bne lbl_800DD078
    mulli r0, r4, 0x64
    mulhwu r0, r11, r0
    srwi r4, r0, 5
lbl_800DD078:
    clrlwi. r0, r26, 31
    mr r30, r5
    mr r29, r6
    beq lbl_800DD094
    mr r27, r23
    li r28, 0x0
    b lbl_800DD09C
lbl_800DD094:
    mr r28, r22
    li r27, 0x0
lbl_800DD09C:
    rlwinm. r0, r26, 0, 21, 21
    bne lbl_800DD134
    lis r3, 0xcccd
    mr r17, r4
    rlwinm r19, r25, 16, 8, 15
    li r18, 0x2
    subi r15, r3, 0x3333
lbl_800DD0B8:
    mulhwu r0, r15, r17
    mr r4, r21
    mr r7, r24
    clrlwi r3, r20, 16
    extsh r5, r30
    extsh r6, r29
    srwi r0, r0, 3
    extsh r8, r22
    mulli r0, r0, 0xa
    extsh r9, r23
    subf r10, r0, r17
    rlwinm r0, r10, 8, 16, 23
    clrlwi r10, r10, 24
    or r0, r19, r0
    or r10, r10, r0
    bl fn_800D9BD8
    mulhwu r0, r15, r17
    subic. r18, r18, 0x1
    subf r30, r28, r30
    subf r29, r27, r29
    srwi r17, r0, 3
    bne lbl_800DD0B8
    rlwinm. r0, r26, 0, 20, 20
    beq lbl_800DD12C
    add r3, r28, r28
    add r0, r27, r27
    subf r30, r3, r30
    subf r29, r0, r29
    b lbl_800DD134
lbl_800DD12C:
    subf r30, r28, r30
    subf r29, r27, r29
lbl_800DD134:
    rlwinm. r0, r26, 0, 22, 22
    bne lbl_800DD1CC
    lis r3, 0xcccd
    mr r17, r16
    rlwinm r19, r25, 16, 8, 15
    li r18, 0x2
    subi r16, r3, 0x3333
lbl_800DD150:
    mulhwu r0, r16, r17
    mr r4, r21
    mr r7, r24
    clrlwi r3, r20, 16
    extsh r5, r30
    extsh r6, r29
    srwi r0, r0, 3
    extsh r8, r22
    mulli r0, r0, 0xa
    extsh r9, r23
    subf r10, r0, r17
    rlwinm r0, r10, 8, 16, 23
    clrlwi r10, r10, 24
    or r0, r19, r0
    or r10, r10, r0
    bl fn_800D9BD8
    mulhwu r0, r16, r17
    subic. r18, r18, 0x1
    subf r30, r28, r30
    subf r29, r27, r29
    srwi r17, r0, 3
    bne lbl_800DD150
    rlwinm. r0, r26, 0, 20, 20
    beq lbl_800DD1C4
    add r3, r28, r28
    add r0, r27, r27
    subf r30, r3, r30
    subf r29, r0, r29
    b lbl_800DD1CC
lbl_800DD1C4:
    subf r30, r28, r30
    subf r29, r27, r29
lbl_800DD1CC:
    rlwinm. r0, r26, 0, 23, 23
    bne lbl_800DD240
    lis r3, 0xcccd
    rlwinm r19, r25, 16, 8, 15
    mr r18, r31
    li r25, 0x2
    subi r16, r3, 0x3333
lbl_800DD1E8:
    mulhwu r0, r16, r18
    mr r4, r21
    mr r7, r24
    clrlwi r3, r20, 16
    extsh r5, r30
    extsh r6, r29
    srwi r0, r0, 3
    extsh r8, r22
    mulli r0, r0, 0xa
    extsh r9, r23
    subf r10, r0, r18
    rlwinm r0, r10, 8, 16, 23
    clrlwi r10, r10, 24
    or r0, r19, r0
    or r10, r10, r0
    bl fn_800D9BD8
    mulhwu r0, r16, r18
    subic. r25, r25, 0x1
    subf r30, r28, r30
    subf r29, r27, r29
    srwi r18, r0, 3
    bne lbl_800DD1E8
lbl_800DD240:
    lmw r15, 0xc(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800DD254() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    lis r11, 0x8889
    stw r0, 0x54(r1)
    subi r12, r11, 0x7777
    mulhwu r11, r12, r9
    stmw r16, 0x10(r1)
    lis r16, 0x91a3
    lwz r26, 0x58(r1)
    mr r21, r3
    subi r16, r16, 0x4c3b
    mulhwu r16, r16, r9
    srwi r11, r11, 5
    clrlwi. r0, r26, 31
    mr r22, r6
    mr r23, r7
    mr r24, r8
    mulli r0, r11, 0x3c
    srwi r31, r16, 11
    mr r25, r10
    mr r30, r4
    mulli r3, r31, 0xe10
    mr r29, r5
    subf r0, r0, r9
    mulli r0, r0, 0x64
    subf r3, r3, r9
    mulhwu r3, r12, r3
    mulhwu r0, r12, r0
    srwi r17, r3, 5
    srwi r4, r0, 5
    beq lbl_800DD2DC
    mr r27, r23
    li r28, 0x0
    b lbl_800DD2E4
lbl_800DD2DC:
    mr r28, r22
    li r27, 0x0
lbl_800DD2E4:
    rlwinm. r0, r26, 0, 21, 21
    bne lbl_800DD37C
    lis r3, 0xcccd
    mr r18, r4
    rlwinm r20, r25, 16, 8, 15
    li r19, 0x2
    subi r16, r3, 0x3333
lbl_800DD300:
    mulhwu r0, r16, r18
    mr r7, r24
    clrlwi r3, r21, 16
    extsh r4, r30
    extsh r5, r29
    extsh r8, r22
    srwi r0, r0, 3
    extsh r9, r23
    mulli r0, r0, 0xa
    li r6, 0x0
    subf r10, r0, r18
    rlwinm r0, r10, 8, 16, 23
    clrlwi r10, r10, 24
    or r0, r20, r0
    or r10, r10, r0
    bl fn_800824EC
    mulhwu r0, r16, r18
    subic. r19, r19, 0x1
    subf r30, r28, r30
    subf r29, r27, r29
    srwi r18, r0, 3
    bne lbl_800DD300
    rlwinm. r0, r26, 0, 20, 20
    beq lbl_800DD374
    add r3, r28, r28
    add r0, r27, r27
    subf r30, r3, r30
    subf r29, r0, r29
    b lbl_800DD37C
lbl_800DD374:
    subf r30, r28, r30
    subf r29, r27, r29
lbl_800DD37C:
    rlwinm. r0, r26, 0, 22, 22
    bne lbl_800DD414
    lis r3, 0xcccd
    mr r18, r17
    rlwinm r20, r25, 16, 8, 15
    li r19, 0x2
    subi r17, r3, 0x3333
lbl_800DD398:
    mulhwu r0, r17, r18
    mr r7, r24
    clrlwi r3, r21, 16
    extsh r4, r30
    extsh r5, r29
    extsh r8, r22
    srwi r0, r0, 3
    extsh r9, r23
    mulli r0, r0, 0xa
    li r6, 0x0
    subf r10, r0, r18
    rlwinm r0, r10, 8, 16, 23
    clrlwi r10, r10, 24
    or r0, r20, r0
    or r10, r10, r0
    bl fn_800824EC
    mulhwu r0, r17, r18
    subic. r19, r19, 0x1
    subf r30, r28, r30
    subf r29, r27, r29
    srwi r18, r0, 3
    bne lbl_800DD398
    rlwinm. r0, r26, 0, 20, 20
    beq lbl_800DD40C
    add r3, r28, r28
    add r0, r27, r27
    subf r30, r3, r30
    subf r29, r0, r29
    b lbl_800DD414
lbl_800DD40C:
    subf r30, r28, r30
    subf r29, r27, r29
lbl_800DD414:
    rlwinm. r0, r26, 0, 23, 23
    bne lbl_800DD488
    lis r3, 0xcccd
    rlwinm r20, r25, 16, 8, 15
    mr r19, r31
    li r25, 0x2
    subi r17, r3, 0x3333
lbl_800DD430:
    mulhwu r0, r17, r19
    mr r7, r24
    clrlwi r3, r21, 16
    extsh r4, r30
    extsh r5, r29
    extsh r8, r22
    srwi r0, r0, 3
    extsh r9, r23
    mulli r0, r0, 0xa
    li r6, 0x0
    subf r10, r0, r19
    rlwinm r0, r10, 8, 16, 23
    clrlwi r10, r10, 24
    or r0, r20, r0
    or r10, r10, r0
    bl fn_800824EC
    mulhwu r0, r17, r19
    subic. r25, r25, 0x1
    subf r30, r28, r30
    subf r29, r27, r29
    srwi r19, r0, 3
    bne lbl_800DD430
lbl_800DD488:
    lmw r16, 0x10(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800DD49C() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stmw r16, 0x10(r1)
    mr r23, r5
    lwz r27, 0x64(r1)
    mr r21, r3
    lwz r25, 0x58(r1)
    mr r22, r4
    cmplwi r27, 0x0
    lwz r26, 0x5c(r1)
    lwz r16, 0x60(r1)
    mr r28, r8
    mr r20, r9
    mr r24, r10
    li r5, 0x0
    li r18, 0x1
    ble lbl_800DD530
    cmplwi r27, 0x8
    subi r4, r27, 0x8
    ble lbl_800DD518
    addi r0, r4, 0x7
    lis r3, 0x5f6
    srwi r0, r0, 3
    subi r3, r3, 0x1f00
    mtctr r0
    cmplwi r4, 0x0
    ble lbl_800DD518
lbl_800DD50C:
    mullw r18, r18, r3
    addi r5, r5, 0x8
    bdnz lbl_800DD50C
lbl_800DD518:
    subf r0, r5, r27
    mtctr r0
    cmplw r5, r27
    bge lbl_800DD530
lbl_800DD528:
    mulli r18, r18, 0xa
    bdnz lbl_800DD528
lbl_800DD530:
    divw r19, r25, r18
    clrlwi r3, r21, 16
    bl get_texture_by_id
    slwi r5, r26, 2
    clrlwi. r0, r16, 31
    addi r5, r5, 0x4
    lis r4, 0x51ec
    lwzx r5, r3, r5
    subi r4, r4, 0x7ae1
    mr r17, r22
    mr r16, r23
    lwz r3, 0xc(r5)
    lwz r0, 0x10(r5)
    extsh r3, r3
    mullw r3, r28, r3
    extsh r0, r0
    mullw r0, r20, r0
    mulhw r3, r4, r3
    mulhw r0, r4, r0
    srawi r3, r3, 5
    srwi r4, r3, 31
    srawi r0, r0, 5
    add r31, r3, r4
    srwi r3, r0, 31
    add r30, r0, r3
    beq lbl_800DD5A4
    mr r28, r30
    li r29, 0x0
    b lbl_800DD5AC
lbl_800DD5A4:
    mr r29, r31
    li r28, 0x0
lbl_800DD5AC:
    lis r3, 0x6666
    rlwinm r20, r26, 16, 8, 15
    addi r26, r3, 0x6667
lbl_800DD5B8:
    mulhw r0, r26, r19
    mr r7, r24
    clrlwi r3, r21, 16
    extsh r4, r17
    extsh r5, r16
    extsh r8, r31
    srawi r0, r0, 2
    extsh r9, r30
    srwi r10, r0, 31
    li r6, 0x0
    add r0, r0, r10
    mulli r0, r0, 0xa
    subf r10, r0, r19
    rlwinm r0, r10, 8, 16, 23
    clrlwi r10, r10, 24
    or r0, r20, r0
    or r10, r10, r0
    bl fn_800824EC
    mulhw r0, r26, r19
    subf r17, r29, r17
    subf r16, r28, r16
    srawi r0, r0, 2
    srwi r3, r0, 31
    add. r19, r0, r3
    bne lbl_800DD5B8
    divw r0, r25, r18
    lis r3, 0x6666
    add r22, r22, r29
    add r23, r23, r28
    addi r16, r3, 0x6667
    mullw r0, r0, r18
    mullw r3, r29, r27
    subf r19, r0, r25
    mullw r0, r28, r27
    add r22, r22, r3
    add r23, r23, r0
lbl_800DD648:
    mulhw r0, r16, r19
    mr r7, r24
    clrlwi r3, r21, 16
    extsh r4, r22
    extsh r5, r23
    extsh r8, r31
    srawi r0, r0, 2
    extsh r9, r30
    srwi r10, r0, 31
    li r6, 0x0
    add r0, r0, r10
    mulli r0, r0, 0xa
    subf r10, r0, r19
    rlwinm r0, r10, 8, 16, 23
    clrlwi r10, r10, 24
    or r0, r20, r0
    or r10, r10, r0
    bl fn_800824EC
    mulhw r0, r16, r19
    subf r22, r29, r22
    subf r23, r28, r23
    srawi r0, r0, 2
    subic. r27, r27, 0x1
    srwi r3, r0, 31
    add r19, r0, r3
    bne lbl_800DD648
    lmw r16, 0x10(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800DD6C4() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stmw r20, 0x10(r1)
    mr r21, r3
    lwz r30, 0x4c(r1)
    mr r22, r4
    lwz r23, 0x48(r1)
    mr r27, r5
    lwz r31, 0x50(r1)
    mr r26, r6
    lwz r20, 0x54(r1)
    mr r25, r9
    mr r24, r10
    clrlwi r3, r3, 16
    bl get_texture_by_id
    slwi r5, r31, 2
    lis r4, 0x51ec
    addi r5, r5, 0x4
    clrlwi. r0, r20, 31
    lwzx r5, r3, r5
    subi r4, r4, 0x7ae1
    mr r29, r27
    mr r28, r26
    lwz r3, 0xc(r5)
    lwz r0, 0x10(r5)
    extsh r3, r3
    mullw r3, r25, r3
    extsh r0, r0
    mullw r0, r24, r0
    mulhw r3, r4, r3
    mulhw r0, r4, r0
    srawi r3, r3, 5
    srwi r4, r3, 31
    srawi r0, r0, 5
    add r27, r3, r4
    srwi r3, r0, 31
    add r26, r0, r3
    beq lbl_800DD76C
    mr r24, r26
    li r25, 0x0
    b lbl_800DD774
lbl_800DD76C:
    mr r25, r27
    li r24, 0x0
lbl_800DD774:
    lis r3, 0x6666
    rlwinm r31, r31, 16, 8, 15
    addi r20, r3, 0x6667
lbl_800DD780:
    mulhw r0, r20, r30
    mr r4, r22
    mr r7, r23
    clrlwi r3, r21, 16
    extsh r5, r29
    extsh r6, r28
    srawi r0, r0, 2
    extsh r8, r27
    srwi r10, r0, 31
    extsh r9, r26
    add r0, r0, r10
    mulli r0, r0, 0xa
    subf r10, r0, r30
    rlwinm r0, r10, 8, 16, 23
    clrlwi r10, r10, 24
    or r0, r31, r0
    or r10, r10, r0
    bl fn_800D9BD8
    mulhw r0, r20, r30
    subf r29, r25, r29
    subf r28, r24, r28
    srawi r0, r0, 2
    srwi r3, r0, 31
    add. r30, r0, r3
    bne lbl_800DD780
    lmw r20, 0x10(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_800DD7F8() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stmw r21, 0x14(r1)
    mr r22, r3
    lwz r30, 0x48(r1)
    mr r27, r4
    lwz r31, 0x4c(r1)
    mr r26, r5
    lwz r21, 0x50(r1)
    mr r25, r8
    mr r24, r9
    mr r23, r10
    clrlwi r3, r3, 16
    bl get_texture_by_id
    slwi r5, r31, 2
    lis r4, 0x51ec
    addi r5, r5, 0x4
    clrlwi. r0, r21, 31
    lwzx r5, r3, r5
    subi r4, r4, 0x7ae1
    mr r29, r27
    mr r28, r26
    lwz r3, 0xc(r5)
    lwz r0, 0x10(r5)
    extsh r3, r3
    mullw r3, r25, r3
    extsh r0, r0
    mullw r0, r24, r0
    mulhw r3, r4, r3
    mulhw r0, r4, r0
    srawi r3, r3, 5
    srwi r4, r3, 31
    srawi r0, r0, 5
    add r27, r3, r4
    srwi r3, r0, 31
    add r26, r0, r3
    beq lbl_800DD89C
    mr r24, r26
    li r25, 0x0
    b lbl_800DD8A4
lbl_800DD89C:
    mr r25, r27
    li r24, 0x0
lbl_800DD8A4:
    lis r3, 0x6666
    rlwinm r31, r31, 16, 8, 15
    addi r21, r3, 0x6667
lbl_800DD8B0:
    mulhw r0, r21, r30
    mr r7, r23
    clrlwi r3, r22, 16
    extsh r4, r29
    extsh r5, r28
    extsh r8, r27
    srawi r0, r0, 2
    extsh r9, r26
    srwi r10, r0, 31
    li r6, 0x0
    add r0, r0, r10
    mulli r0, r0, 0xa
    subf r10, r0, r30
    rlwinm r0, r10, 8, 16, 23
    clrlwi r10, r10, 24
    or r0, r31, r0
    or r10, r10, r0
    bl fn_800824EC
    mulhw r0, r21, r30
    subf r29, r25, r29
    subf r28, r24, r28
    srawi r0, r0, 2
    srwi r3, r0, 31
    add. r30, r0, r3
    bne lbl_800DD8B0
    lmw r21, 0x14(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_800DD928() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r27, 0x1c(r1)
    lwz r31, 0x0(r3)
    lwz r0, 0x4(r31)
    lwz r30, 0xec(r31)
    cmpwi r0, -0x1
    beq lbl_800DDA20
    lfs f1, 0x3c(r31)
    srwi r29, r0, 24
    lfs f0, 0x40(r31)
    mr r3, r29
    fctiwz f1, f1
    lwz r4, 0x8(r31)
    fctiwz f0, f0
    lwz r7, 0xc0(r31)
    extrwi r27, r0, 8, 8
    clrlwi r28, r0, 16
    stfd f1, 0x8(r1)
    li r8, 0x48
    li r9, 0x56
    lis r10, 0xa
    stfd f0, 0x10(r1)
    lwz r5, 0xc(r1)
    lwz r6, 0x14(r1)
    bl fn_800D9BD8
    cmplwi r30, 0x0
    beq lbl_800DD9E4
    lfs f1, 0x3c(r31)
    rlwinm r10, r28, 8, 16, 23
    lfs f0, 0x40(r31)
    rlwimi r10, r27, 16, 8, 15
    fctiwz f1, f1
    lwz r4, 0x8(r31)
    fctiwz f0, f0
    lwz r7, 0xc0(r31)
    mr r3, r29
    rlwimi r10, r28, 0, 24, 31
    stfd f1, 0x10(r1)
    li r8, 0x36
    li r9, 0x44
    stfd f0, 0x8(r1)
    lwz r5, 0x14(r1)
    lwz r6, 0xc(r1)
    bl fn_800D9BD8
    b lbl_800DDA20
lbl_800DD9E4:
    lfs f1, 0x3c(r31)
    mr r3, r29
    lfs f0, 0x40(r31)
    li r8, 0x48
    fctiwz f1, f1
    lwz r4, 0x8(r31)
    fctiwz f0, f0
    lwz r7, 0xc0(r31)
    li r9, 0x56
    lis r10, 0xb
    stfd f1, 0x10(r1)
    stfd f0, 0x8(r1)
    lwz r5, 0x14(r1)
    lwz r6, 0xc(r1)
    bl fn_800D9BD8
lbl_800DDA20:
    lmw r27, 0x1c(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800DDA34() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    lfs f1, lbl_80279E38(r2)
    li r5, 0x0
    stw r0, 0x64(r1)
    li r6, 0x1e0
    lfs f0, lbl_80279E3C(r2)
    stw r31, 0x5c(r1)
    stw r30, 0x58(r1)
    stw r29, 0x54(r1)
    lwz r30, 0x0(r3)
    lfs f2, 0x3c(r30)
    lwz r0, 0x98(r30)
    fadds f1, f1, f2
    lwz r29, 0xec(r30)
    fadds f0, f0, f2
    subfic r31, r0, 0xa0
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x8(r1)
    stfd f0, 0x10(r1)
    lwz r3, 0xc(r1)
    lwz r4, 0x14(r1)
    bl fn_800828E8
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x1c(r1)
    li r3, 0x8a
    lfs f0, 0x40(r30)
    li r6, 0x0
    stw r0, 0x18(r1)
    li r8, 0x140
    lfd f2, lbl_80279E60(r2)
    fctiwz f0, f0
    lfd f1, 0x18(r1)
    li r9, 0x50
    lfs f3, 0x3c(r30)
    lis r10, 0x5
    fsubs f1, f1, f2
    stfd f0, 0x28(r1)
    lwz r7, 0xc0(r30)
    fadds f0, f3, f1
    lwz r5, 0x2c(r1)
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r4, 0x24(r1)
    bl fn_800824EC
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x34(r1)
    li r5, 0x40
    lfs f3, 0x3c(r30)
    li r6, 0x40
    stw r0, 0x30(r1)
    li r7, -0x1
    lfs f1, lbl_80279E40(r2)
    la r8, lbl_80279E48(r2)
    lfd f2, lbl_80279E60(r2)
    lfd f0, 0x30(r1)
    fsubs f3, f3, f1
    lfs f1, 0x40(r30)
    fsubs f2, f0, f2
    lfs f0, lbl_80279E44(r2)
    fsubs f0, f1, f0
    fadds f1, f3, f2
    fctiwz f0, f0
    fctiwz f1, f1
    stfd f0, 0x40(r1)
    stfd f1, 0x38(r1)
    lwz r4, 0x44(r1)
    lwz r3, 0x3c(r1)
    crclr 6
    bl print_text_to_screen
    addi r9, r29, 0x1
    cmplwi r9, 0xa
    bge lbl_800DDBD0
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x44(r1)
    li r5, 0x40
    lfs f3, lbl_80279E50(r2)
    li r6, 0x40
    stw r0, 0x40(r1)
    li r7, -0x1
    lfs f1, 0x3c(r30)
    la r8, lbl_80279E54(r2)
    lfd f2, lbl_80279E60(r2)
    lfd f0, 0x40(r1)
    fadds f3, f3, f1
    lfs f1, 0x40(r30)
    fsubs f2, f0, f2
    lfs f0, lbl_80279E44(r2)
    fsubs f0, f1, f0
    fadds f1, f3, f2
    fctiwz f0, f0
    fctiwz f1, f1
    stfd f0, 0x30(r1)
    stfd f1, 0x38(r1)
    lwz r4, 0x34(r1)
    lwz r3, 0x3c(r1)
    crclr 6
    bl print_text_to_screen
    b lbl_800DDC38
lbl_800DDBD0:
    xoris r3, r31, 0x8000
    lis r0, 0x4330
    stw r3, 0x44(r1)
    li r5, 0x40
    lfs f3, lbl_80279E58(r2)
    li r6, 0x40
    stw r0, 0x40(r1)
    li r7, -0x1
    lfs f1, 0x3c(r30)
    la r8, lbl_80279E54(r2)
    lfd f2, lbl_80279E60(r2)
    lfd f0, 0x40(r1)
    fadds f3, f3, f1
    lfs f1, 0x40(r30)
    fsubs f2, f0, f2
    lfs f0, lbl_80279E44(r2)
    fsubs f0, f1, f0
    fadds f1, f3, f2
    fctiwz f0, f0
    fctiwz f1, f1
    stfd f0, 0x30(r1)
    stfd f1, 0x38(r1)
    lwz r4, 0x34(r1)
    lwz r3, 0x3c(r1)
    crclr 6
    bl print_text_to_screen
lbl_800DDC38:
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
    lfs f2, 0x3c(r30)
    li r3, 0x8a
    lfs f1, 0x40(r30)
    li r8, 0x1c
    lfs f0, 0x64(r30)
    fctiwz f2, f2
    fctiwz f1, f1
    lwz r7, 0xc0(r30)
    fctiwz f0, f0
    li r9, 0x5e
    stfd f2, 0x40(r1)
    lis r10, 0x4
    stfd f1, 0x38(r1)
    lwz r4, 0x44(r1)
    stfd f0, 0x30(r1)
    lwz r5, 0x3c(r1)
    lwz r6, 0x34(r1)
    bl fn_800824EC
    lwz r0, 0x64(r1)
    lwz r31, 0x5c(r1)
    lwz r30, 0x58(r1)
    lwz r29, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_800DDCB0() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    stw r30, 0x48(r1)
    lwz r31, 0x0(r3)
    lwz r0, 0xec(r31)
    lwz r3, 0xf0(r31)
    cmplwi r0, 0x0
    bne lbl_800DDE4C
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lha r4, 0x6(r4)
    extsh. r0, r4
    bne lbl_800DDD08
    mulli r0, r3, 0x2bc
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    add r3, r3, r0
    lwz r0, 0x1b0(r3)
    subfic r30, r0, 0xf
    b lbl_800DDD44
lbl_800DDD08:
    cmpwi r4, 0x1
    bne lbl_800DDD2C
    mulli r0, r3, 0x2bc
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    add r3, r3, r0
    lwz r0, 0x1b0(r3)
    subfic r30, r0, 0x14
    b lbl_800DDD44
lbl_800DDD2C:
    mulli r0, r3, 0x2bc
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    add r3, r3, r0
    lwz r0, 0x1b0(r3)
    subfic r30, r0, 0x19
lbl_800DDD44:
    cmpwi r30, 0x0
    bge lbl_800DDD50
    li r30, 0x0
lbl_800DDD50:
    lfs f3, 0x3c(r31)
    li r3, 0x8a
    lfs f2, lbl_80279E68(r2)
    li r8, 0x32
    lfs f1, lbl_80279E6C(r2)
    li r9, 0x1a
    lfs f0, 0x40(r31)
    fsubs f2, f3, f2
    lwz r4, 0x8(r31)
    lis r10, 0x7
    fadds f0, f1, f0
    lwz r7, 0xc0(r31)
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x18(r1)
    stfd f0, 0x20(r1)
    lwz r5, 0x1c(r1)
    lwz r6, 0x24(r1)
    bl fn_800D9B54
    lwz r3, 0xc0(r31)
    li r4, 0x3
    li r0, 0x0
    lfs f1, lbl_80279E70(r2)
    stw r3, 0x8(r1)
    li r3, 0x8a
    li r7, 0x18
    li r8, 0x1e
    stw r30, 0xc(r1)
    stw r4, 0x10(r1)
    stw r0, 0x14(r1)
    lfs f0, 0x40(r31)
    lfs f2, 0x3c(r31)
    fadds f0, f1, f0
    lwz r4, 0x8(r31)
    fctiwz f1, f2
    lwz r9, 0x98(r31)
    lwz r10, 0x9c(r31)
    fctiwz f0, f0
    stfd f1, 0x28(r1)
    stfd f0, 0x30(r1)
    lwz r5, 0x2c(r1)
    lwz r6, 0x34(r1)
    bl fn_800DD6C4
    lfs f3, lbl_80279E74(r2)
    li r3, 0x8a
    lfs f2, 0x3c(r31)
    li r8, 0x1c
    lfs f1, lbl_80279E78(r2)
    li r9, 0x1a
    lfs f0, 0x40(r31)
    fadds f2, f3, f2
    lwz r4, 0x8(r31)
    lis r10, 0x8
    fadds f0, f1, f0
    lwz r7, 0xc0(r31)
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x38(r1)
    stfd f0, 0x40(r1)
    lwz r5, 0x3c(r1)
    lwz r6, 0x44(r1)
    bl fn_800D9B54
    b lbl_800DDF88
lbl_800DDE4C:
    li r4, 0x0
    bl fn_800E33BC
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    lha r4, 0x6(r4)
    extsh. r0, r4
    bne lbl_800DDE70
    subfic r30, r3, 0xa
    b lbl_800DDE84
lbl_800DDE70:
    cmpwi r4, 0x1
    bne lbl_800DDE80
    subfic r30, r3, 0xa
    b lbl_800DDE84
lbl_800DDE80:
    subfic r30, r3, 0xa
lbl_800DDE84:
    cmpwi r30, 0x0
    bge lbl_800DDE90
    li r30, 0x0
lbl_800DDE90:
    lfs f3, 0x3c(r31)
    li r3, 0x8a
    lfs f2, lbl_80279E68(r2)
    li r8, 0x32
    lfs f1, lbl_80279E6C(r2)
    li r9, 0x1a
    lfs f0, 0x40(r31)
    fsubs f2, f3, f2
    lwz r4, 0x8(r31)
    lis r10, 0x7
    fadds f0, f1, f0
    lwz r7, 0xc0(r31)
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x40(r1)
    stfd f0, 0x38(r1)
    lwz r5, 0x44(r1)
    lwz r6, 0x3c(r1)
    bl fn_800D9B54
    lwz r3, 0xc0(r31)
    li r4, 0x3
    li r0, 0x0
    lfs f1, lbl_80279E70(r2)
    stw r3, 0x8(r1)
    li r3, 0x8a
    li r7, 0x18
    li r8, 0x1e
    stw r30, 0xc(r1)
    stw r4, 0x10(r1)
    stw r0, 0x14(r1)
    lfs f0, 0x40(r31)
    lfs f2, 0x3c(r31)
    fadds f0, f1, f0
    lwz r4, 0x8(r31)
    fctiwz f1, f2
    lwz r9, 0x98(r31)
    lwz r10, 0x9c(r31)
    fctiwz f0, f0
    stfd f1, 0x30(r1)
    stfd f0, 0x28(r1)
    lwz r5, 0x34(r1)
    lwz r6, 0x2c(r1)
    bl fn_800DD6C4
    lfs f3, lbl_80279E74(r2)
    li r3, 0x8a
    lfs f2, 0x3c(r31)
    li r8, 0x1a
    lfs f1, lbl_80279E7C(r2)
    li r9, 0x16
    lfs f0, 0x40(r31)
    fadds f2, f3, f2
    lwz r4, 0x8(r31)
    lis r10, 0x9
    fadds f0, f1, f0
    lwz r7, 0xc0(r31)
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x20(r1)
    stfd f0, 0x18(r1)
    lwz r5, 0x24(r1)
    lwz r6, 0x1c(r1)
    bl fn_800D9B54
lbl_800DDF88:
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800DDFA0() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    lwz r30, 0x0(r3)
    lwz r0, 0xec(r30)
    lwz r31, 0xf0(r30)
    cmplwi r0, 0x0
    bne lbl_800DE078
    li r3, 0xa
    bl fn_800D681C
    lfs f2, 0x3c(r30)
    mr r31, r3
    lfs f1, lbl_80279E40(r2)
    li r3, 0x8a
    lfs f0, 0x40(r30)
    li r8, 0x52
    fsubs f1, f2, f1
    lwz r4, 0x8(r30)
    fctiwz f0, f0
    lwz r7, 0xc0(r30)
    li r9, 0x1e
    li r10, 0x0
    fctiwz f1, f1
    stfd f0, 0x20(r1)
    lwz r6, 0x24(r1)
    stfd f1, 0x18(r1)
    lwz r5, 0x1c(r1)
    bl fn_800D9B54
    addi r0, r31, 0x1
    li r4, 0x1
    stw r0, 0x8(r1)
    li r0, 0x0
    lfs f1, lbl_80279E70(r2)
    li r3, 0x8a
    stw r4, 0xc(r1)
    li r6, 0x18
    li r7, 0x1e
    stw r0, 0x10(r1)
    lfs f0, 0x40(r30)
    lfs f2, 0x3c(r30)
    fadds f0, f1, f0
    lwz r8, 0x98(r30)
    fctiwz f1, f2
    lwz r9, 0x9c(r30)
    lwz r10, 0xc0(r30)
    fctiwz f0, f0
    stfd f1, 0x28(r1)
    stfd f0, 0x30(r1)
    lwz r4, 0x2c(r1)
    lwz r5, 0x34(r1)
    bl fn_800DD7F8
    b lbl_800DE128
lbl_800DE078:
    lfs f2, lbl_80279E80(r2)
    li r3, 0x8a
    lfs f1, 0x3c(r30)
    li r8, 0x52
    lfs f0, 0x40(r30)
    li r9, 0x1e
    fadds f1, f2, f1
    lwz r4, 0x8(r30)
    fctiwz f0, f0
    lwz r7, 0xc0(r30)
    lis r10, 0x2
    fctiwz f1, f1
    stfd f0, 0x28(r1)
    stfd f1, 0x30(r1)
    lwz r6, 0x2c(r1)
    lwz r5, 0x34(r1)
    bl fn_800D9B54
    mulli r0, r31, 0x2bc
    lis r3, lbl_802261D8@ha
    li r4, 0x3
    lfs f1, lbl_80279E70(r2)
    addi r3, r3, lbl_802261D8@l
    add r3, r3, r0
    lwz r5, 0x1b0(r3)
    li r0, 0x0
    li r3, 0x8a
    li r6, 0x18
    stw r5, 0x8(r1)
    li r7, 0x1e
    stw r4, 0xc(r1)
    stw r0, 0x10(r1)
    lfs f0, 0x40(r30)
    lfs f2, 0x3c(r30)
    fadds f0, f1, f0
    lwz r8, 0x98(r30)
    fctiwz f1, f2
    lwz r9, 0x9c(r30)
    lwz r10, 0xc0(r30)
    fctiwz f0, f0
    stfd f1, 0x20(r1)
    stfd f0, 0x18(r1)
    lwz r4, 0x24(r1)
    lwz r5, 0x1c(r1)
    bl fn_800DD7F8
lbl_800DE128:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_800DE140() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lfd f1, lbl_80279E98(r2)
    stw r0, 0x44(r1)
    lis r0, 0x4330
    lfs f3, lbl_80279E90(r2)
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    stw r29, 0x34(r1)
    stw r28, 0x30(r1)
    lwz r31, 0x0(r3)
    stw r0, 0x8(r1)
    lwz r30, 0xec(r31)
    lfs f2, 0x64(r31)
    stw r30, 0xc(r1)
    lwz r29, 0xf0(r31)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f1
    fadds f0, f2, f0
    fmuls f1, f3, f0
    bl cos
    lis r0, 0x4330
    stw r30, 0x1c(r1)
    lfd f3, lbl_80279E88(r2)
    stw r0, 0x18(r1)
    lfs f0, 0x3c(r31)
    lfd f2, lbl_80279E98(r2)
    fmadd f3, f3, f1, f0
    lfd f0, 0x18(r1)
    lfs f1, 0x64(r31)
    fsubs f0, f0, f2
    lfs f2, lbl_80279E90(r2)
    fctiwz f3, f3
    fadds f0, f1, f0
    stfd f3, 0x10(r1)
    fmuls f1, f2, f0
    lwz r30, 0x14(r1)
    bl sin
    lfd f2, lbl_80279E88(r2)
    lfs f0, 0x40(r31)
    lwz r0, 0x10(r31)
    fmadd f0, f2, f1, f0
    rlwinm. r0, r0, 0, 12, 12
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r28, 0x24(r1)
    beq lbl_800DE25C
    addi r3, r30, 0x96
    addi r0, r28, 0x28
    lwz r4, 0x8(r31)
    extsh r5, r3
    lwz r7, 0xc0(r31)
    extsh r6, r0
    li r3, 0x88
    li r8, 0x102
    li r9, 0x56
    lis r10, 0x6
    bl fn_800D9BD8
    rlwinm r0, r29, 8, 16, 23
    clrlwi r3, r29, 24
    oris r0, r0, 0x7
    lwz r4, 0x8(r31)
    lwz r7, 0xc0(r31)
    extsh r5, r30
    extsh r6, r28
    or r10, r0, r3
    li r3, 0x88
    li r8, 0x35
    li r9, 0x2e
    bl fn_800D9BD8
    b lbl_800DE2B0
lbl_800DE25C:
    lwz r4, 0x8(r31)
    extsh r5, r30
    lwz r7, 0xc0(r31)
    extsh r6, r28
    li r3, 0x88
    li r8, 0x28
    li r9, 0x46
    lis r10, 0x5
    bl fn_800D9BD8
    rlwinm r0, r29, 8, 16, 23
    clrlwi r3, r29, 24
    oris r0, r0, 0x7
    lwz r4, 0x8(r31)
    lwz r7, 0xc0(r31)
    extsh r5, r30
    extsh r6, r28
    or r10, r0, r3
    li r3, 0x88
    li r8, 0x35
    li r9, 0x2e
    bl fn_800D9BD8
lbl_800DE2B0:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    lwz r28, 0x30(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_800DE2D0() {
    nofralloc
    stwu r1, -0xd0(r1)
    mflr r0
    lfd f3, lbl_80279E60(r2)
    stw r0, 0xd4(r1)
    lis r0, 0x4330
    lfs f1, lbl_80279EA0(r2)
    stmw r14, 0x88(r1)
    li r18, 0x0
    lfs f0, lbl_80279E30(r2)
    stw r0, 0x18(r1)
    lwz r25, 0x0(r3)
    lwz r0, 0x98(r25)
    lwz r24, 0xec(r25)
    xoris r0, r0, 0x8000
    lwz r23, 0xf0(r25)
    stw r0, 0x1c(r1)
    lwz r17, 0xc0(r25)
    lfd f2, 0x18(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    ble lbl_800DE35C
    fsubs f2, f1, f0
    lfs f0, 0x40(r25)
    lfs f3, lbl_80279EA4(r2)
    li r21, 0x0
    lfs f1, 0x3c(r25)
    fctiwz f0, f0
    fmadds f1, f3, f2, f1
    stfd f0, 0x20(r1)
    fctiwz f0, f1
    lwz r19, 0x24(r1)
    stfd f0, 0x18(r1)
    lwz r20, 0x1c(r1)
    b lbl_800DE394
lbl_800DE35C:
    lfs f0, lbl_80279EA8(r2)
    lfs f2, 0x3c(r25)
    fmuls f0, f0, f1
    lfs f1, 0x40(r25)
    fctiwz f2, f2
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f2, 0x20(r1)
    stfd f0, 0x28(r1)
    lwz r20, 0x24(r1)
    stfd f1, 0x18(r1)
    lwz r3, 0x2c(r1)
    lwz r19, 0x1c(r1)
    subi r21, r3, 0x1b6
lbl_800DE394:
    extsh r14, r20
    li r4, 0x280
    subi r15, r14, 0x12
    li r5, 0x68
    extsh r3, r15
    li r6, 0x1bc
    bl fn_800828E8
    xoris r3, r21, 0x8000
    lis r0, 0x4330
    stw r3, 0x2c(r1)
    mr r7, r17
    lfs f0, 0x40(r25)
    li r3, 0x90
    stw r0, 0x28(r1)
    li r6, 0x0
    lfs f4, lbl_80279EAC(r2)
    fctiwz f0, f0
    lfs f3, 0x3c(r25)
    li r8, 0x19a
    lfd f2, lbl_80279E60(r2)
    li r9, 0x44
    lfd f1, 0x28(r1)
    fadds f3, f4, f3
    stfd f0, 0x18(r1)
    fsubs f0, f1, f2
    lis r10, 0x8
    lwz r5, 0x1c(r1)
    fadds f0, f3, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r4, 0x24(r1)
    bl fn_800824EC
    xoris r3, r21, 0x8000
    lis r0, 0x4330
    stw r3, 0x34(r1)
    mr r7, r17
    lfs f0, 0x40(r25)
    li r3, 0x90
    stw r0, 0x30(r1)
    li r6, 0x0
    lfs f4, lbl_80279EA4(r2)
    fctiwz f0, f0
    lfs f3, 0x3c(r25)
    li r8, 0xe
    lfd f2, lbl_80279E60(r2)
    li r9, 0x44
    lfd f1, 0x30(r1)
    fadds f3, f4, f3
    stfd f0, 0x40(r1)
    fsubs f0, f1, f2
    lis r10, 0x9
    lwz r5, 0x44(r1)
    fadds f0, f3, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r4, 0x3c(r1)
    bl fn_800824EC
    rlwinm. r0, r23, 0, 15, 15
    stw r0, 0x78(r1)
    beq lbl_800DE4B4
    mr r3, r24
    li r4, 0x2
    bl fn_80056558
    mr r5, r3
    mr r4, r24
    lwz r18, 0x1c(r5)
    li r3, 0x2
    lha r28, 0x20(r5)
    mr r22, r5
    bl fn_800D434C
    mr r29, r3
    b lbl_800DE61C
lbl_800DE4B4:
    rlwinm. r0, r23, 0, 14, 14
    beq lbl_800DE4EC
    mr r3, r24
    li r4, 0x5
    bl fn_80056558
    mr r5, r3
    mr r4, r24
    lwz r18, 0x1c(r5)
    li r3, 0x5
    lha r28, 0x20(r5)
    mr r22, r5
    bl fn_800D434C
    mr r29, r3
    b lbl_800DE61C
lbl_800DE4EC:
    rlwinm. r0, r23, 0, 13, 13
    beq lbl_800DE524
    mr r3, r24
    li r4, 0x4
    bl fn_80056558
    mr r5, r3
    mr r4, r24
    lwz r18, 0x10(r5)
    li r3, 0x4
    lha r28, 0x20(r5)
    mr r22, r5
    bl fn_800D434C
    mr r29, r3
    b lbl_800DE61C
lbl_800DE524:
    rlwinm. r0, r23, 0, 12, 12
    beq lbl_800DE550
    addi r16, r24, 0x1
    mr r3, r16
    bl fn_800D47BC
    mr r0, r3
    mr r3, r16
    mr r28, r0
    bl fn_800D47A4
    mr r18, r3
    b lbl_800DE61C
lbl_800DE550:
    rlwinm. r0, r23, 0, 11, 11
    beq lbl_800DE588
    mr r3, r24
    li r4, 0x3
    bl fn_80056558
    mr r5, r3
    mr r4, r24
    lwz r18, 0x14(r5)
    li r3, 0x3
    lha r28, 0x20(r5)
    mr r22, r5
    bl fn_800D434C
    mr r29, r3
    b lbl_800DE61C
lbl_800DE588:
    rlwinm. r0, r23, 0, 10, 10
    beq lbl_800DE5D4
    mr r16, r24
    mr r3, r24
    li r4, 0x6
    bl fn_80056558
    lha r26, 0x22(r3)
    mr r22, r3
    lwz r18, 0x1c(r3)
    addi r27, r3, 0x5
    cmpwi r26, 0x0
    lha r28, 0x20(r3)
    bne lbl_800DE5C0
    li r26, 0x1
lbl_800DE5C0:
    mr r4, r16
    li r3, 0x6
    bl fn_800D434C
    mr r29, r3
    b lbl_800DE61C
lbl_800DE5D4:
    rlwinm. r0, r23, 0, 9, 9
    beq lbl_800DE61C
    mr r16, r24
    mr r3, r24
    li r4, 0x7
    bl fn_80056558
    lha r26, 0x22(r3)
    mr r22, r3
    lwz r18, 0x10(r3)
    addi r27, r3, 0x5
    cmpwi r26, 0x0
    lha r28, 0x20(r3)
    bne lbl_800DE60C
    li r26, 0x1
lbl_800DE60C:
    mr r4, r16
    li r3, 0x7
    bl fn_800D434C
    mr r29, r3
lbl_800DE61C:
    lfs f2, 0x40(r25)
    cmpwi r15, 0x209
    lfs f0, lbl_80279EB0(r2)
    li r4, 0x0
    li r3, 0x97
    fsubs f1, f2, f0
    fadds f0, f0, f2
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x40(r1)
    stfd f0, 0x38(r1)
    lwz r5, 0x44(r1)
    lwz r6, 0x3c(r1)
    ble lbl_800DE658
    li r4, 0x1
lbl_800DE658:
    extsh r0, r5
    cmpwi r0, 0x1bc
    ble lbl_800DE668
    li r4, 0x1
lbl_800DE668:
    extsh r0, r6
    cmpwi r0, 0x68
    bge lbl_800DE678
    li r4, 0x1
lbl_800DE678:
    cmpwi r4, 0x0
    bne lbl_800DE810
    cmpwi r15, 0x97
    ble lbl_800DE68C
    extsh r3, r15
lbl_800DE68C:
    extsh r0, r3
    cmpwi r0, 0x209
    bgt lbl_800DE810
    extsh r0, r5
    cmpwi r0, 0x68
    bge lbl_800DE6A8
    li r5, 0x68
lbl_800DE6A8:
    extsh r0, r6
    cmpwi r0, 0x1bc
    ble lbl_800DE6B8
    li r6, 0x1bc
lbl_800DE6B8:
    li r4, 0x209
    bl fn_800828E8
    rlwinm. r0, r23, 0, 10, 10
    bne lbl_800DE6D0
    rlwinm. r0, r23, 0, 9, 9
    beq lbl_800DE798
lbl_800DE6D0:
    lfs f2, lbl_80279EB4(r2)
    lis r3, lbl_80211B24@ha
    lfs f1, 0x3c(r25)
    addi r3, r3, lbl_80211B24@l
    lfs f0, 0x40(r25)
    subi r16, r3, 0x2
    fadds f1, f2, f1
    slwi r0, r28, 1
    lhax r4, r16, r0
    fctiwz f0, f0
    mr r7, r17
    li r3, 0x90
    fctiwz f1, f1
    stfd f0, 0x38(r1)
    rlwinm r0, r4, 8, 16, 23
    clrlwi r4, r4, 24
    oris r0, r0, 0x11
    lwz r5, 0x3c(r1)
    stfd f1, 0x40(r1)
    or r10, r0, r4
    li r6, 0x0
    li r8, 0x7e
    lwz r4, 0x44(r1)
    li r9, 0x26
    bl fn_800824EC
    lfs f1, lbl_80279EBC(r2)
    slwi r0, r26, 1
    lfs f0, 0x3c(r25)
    mr r7, r17
    lhax r4, r16, r0
    li r3, 0x90
    fadds f1, f1, f0
    lfs f2, lbl_80279EB8(r2)
    lfs f0, 0x40(r25)
    rlwinm r0, r4, 8, 16, 23
    clrlwi r4, r4, 24
    li r6, 0x0
    fadds f1, f2, f1
    oris r0, r0, 0x11
    fctiwz f0, f0
    or r10, r0, r4
    li r8, 0x7e
    li r9, 0x26
    fctiwz f1, f1
    stfd f0, 0x28(r1)
    lwz r5, 0x2c(r1)
    stfd f1, 0x30(r1)
    lwz r4, 0x34(r1)
    bl fn_800824EC
    b lbl_800DE7FC
lbl_800DE798:
    lfs f2, lbl_80279EC0(r2)
    lis r3, lbl_80211B24@ha
    lfs f1, 0x3c(r25)
    addi r3, r3, lbl_80211B24@l
    lfs f0, 0x40(r25)
    slwi r0, r28, 1
    fadds f1, f2, f1
    add r3, r3, r0
    lha r4, -0x2(r3)
    fctiwz f0, f0
    mr r7, r17
    li r3, 0x90
    fctiwz f1, f1
    stfd f0, 0x38(r1)
    rlwinm r0, r4, 8, 16, 23
    clrlwi r4, r4, 24
    oris r0, r0, 0x11
    lwz r5, 0x3c(r1)
    stfd f1, 0x40(r1)
    or r10, r0, r4
    li r6, 0x0
    li r8, 0x7e
    lwz r4, 0x44(r1)
    li r9, 0x26
    bl fn_800824EC
lbl_800DE7FC:
    extsh r3, r15
    li r4, 0x280
    li r5, 0x68
    li r6, 0x1bc
    bl fn_800828E8
lbl_800DE810:
    rlwinm. r26, r23, 0, 12, 12
    bne lbl_800DE8FC
    rlwinm. r0, r23, 0, 10, 10
    bne lbl_800DE828
    rlwinm. r0, r23, 0, 9, 9
    beq lbl_800DE894
lbl_800DE828:
    xoris r0, r21, 0x8000
    lis r3, 0x4330
    lfs f0, 0x40(r25)
    mr r7, r17
    stw r0, 0x44(r1)
    rlwinm r0, r29, 8, 16, 23
    fctiwz f0, f0
    lfs f4, lbl_80279EC4(r2)
    stw r3, 0x40(r1)
    oris r10, r0, 0x3
    lfs f3, 0x3c(r25)
    li r3, 0x90
    stfd f0, 0x30(r1)
    fadds f3, f4, f3
    lfd f2, lbl_80279E60(r2)
    li r6, 0x0
    lfd f1, 0x40(r1)
    li r8, 0x40
    lwz r5, 0x34(r1)
    fsubs f0, f1, f2
    li r9, 0x40
    fadds f0, f3, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r4, 0x3c(r1)
    bl fn_800824EC
    b lbl_800DE8FC
lbl_800DE894:
    xoris r0, r21, 0x8000
    lis r3, 0x4330
    lfs f0, 0x40(r25)
    mr r7, r17
    stw r0, 0x44(r1)
    rlwinm r0, r29, 8, 16, 23
    fctiwz f0, f0
    lfs f4, lbl_80279EC4(r2)
    stw r3, 0x40(r1)
    oris r10, r0, 0x3
    lfs f3, 0x3c(r25)
    li r3, 0x90
    stfd f0, 0x30(r1)
    fadds f3, f4, f3
    lfd f2, lbl_80279E60(r2)
    li r6, 0x0
    lfd f1, 0x40(r1)
    li r8, 0x40
    lwz r5, 0x34(r1)
    fsubs f0, f1, f2
    li r9, 0x40
    fadds f0, f3, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r4, 0x3c(r1)
    bl fn_800824EC
lbl_800DE8FC:
    cmplwi r26, 0x0
    bne lbl_800DEADC
    xoris r0, r21, 0x8000
    lis r3, 0x4330
    lfs f0, 0x40(r25)
    stw r0, 0x44(r1)
    rlwinm. r0, r23, 0, 10, 10
    fctiwz f0, f0
    lfs f4, lbl_80279EC8(r2)
    stw r3, 0x40(r1)
    lfs f3, 0x3c(r25)
    stfd f0, 0x30(r1)
    lfd f2, lbl_80279E60(r2)
    fadds f3, f4, f3
    lfd f1, 0x40(r1)
    lwz r28, 0x34(r1)
    fsubs f0, f1, f2
    fadds f0, f3, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r15, 0x3c(r1)
    bne lbl_800DE95C
    rlwinm. r0, r23, 0, 9, 9
    beq lbl_800DEA54
lbl_800DE95C:
    extsh r4, r28
    lis r3, 0x2e8c
    mr r30, r22
    mr r31, r27
    subi r28, r4, 0x9
    addi r27, r4, 0x9
    subi r29, r3, 0x5d17
    li r22, 0x0
    subi r15, r15, 0x38
lbl_800DE980:
    lbz r0, 0x0(r30)
    lbz r3, 0x0(r31)
    extsb r0, r0
    mulhw r4, r29, r0
    extsb r5, r3
    srawi r4, r4, 4
    mulhw r3, r29, r5
    srwi r6, r4, 31
    add r4, r4, r6
    mulli r6, r4, 0x58
    srawi r3, r3, 4
    srwi r4, r3, 31
    add r3, r3, r4
    subf r4, r6, r0
    mulli r0, r3, 0x58
    extsb r3, r4
    subf r0, r0, r5
    cmpwi r3, 0x54
    extsb r16, r0
    beq lbl_800DEA00
    rlwinm r0, r3, 8, 16, 23
    clrlwi r3, r3, 24
    oris r0, r0, 0xa
    mr r4, r15
    mr r7, r17
    extsh r5, r28
    or r10, r0, r3
    li r3, 0x90
    li r6, 0x0
    li r8, 0x1a
    li r9, 0x12
    bl fn_800824EC
lbl_800DEA00:
    cmpwi r16, 0x54
    beq lbl_800DEA38
    rlwinm r0, r16, 8, 16, 23
    clrlwi r3, r16, 24
    oris r0, r0, 0xa
    mr r4, r15
    mr r7, r17
    extsh r5, r27
    or r10, r0, r3
    li r3, 0x90
    li r6, 0x0
    li r8, 0x1a
    li r9, 0x12
    bl fn_800824EC
lbl_800DEA38:
    addi r22, r22, 0x1
    addi r31, r31, 0x1
    cmpwi r22, 0x5
    addi r30, r30, 0x1
    addi r15, r15, 0x20
    blt lbl_800DE980
    b lbl_800DEB40
lbl_800DEA54:
    lis r3, 0x2e8c
    mr r27, r22
    li r22, 0x0
    subi r15, r15, 0x1a
    subi r16, r3, 0x5d17
lbl_800DEA68:
    lbz r0, 0x0(r27)
    extsb r4, r0
    mulhw r0, r16, r4
    srawi r0, r0, 4
    srwi r3, r0, 31
    add r0, r0, r3
    mulli r0, r0, 0x58
    subf r0, r0, r4
    extsb r3, r0
    cmpwi r3, 0x54
    beq lbl_800DEAC4
    rlwinm r0, r3, 8, 16, 23
    clrlwi r3, r3, 24
    oris r0, r0, 0xa
    mr r4, r15
    mr r5, r28
    mr r7, r17
    or r10, r0, r3
    li r3, 0x90
    li r6, 0x0
    li r8, 0x1a
    li r9, 0x24
    bl fn_800824EC
lbl_800DEAC4:
    addi r22, r22, 0x1
    addi r27, r27, 0x1
    cmpwi r22, 0x5
    addi r15, r15, 0x1a
    blt lbl_800DEA68
    b lbl_800DEB40
lbl_800DEADC:
    lfs f2, lbl_80279ECC(r2)
    lis r3, lbl_80211B24@ha
    lfs f1, 0x3c(r25)
    addi r3, r3, lbl_80211B24@l
    lfs f0, 0x40(r25)
    slwi r0, r28, 1
    fadds f1, f2, f1
    add r3, r3, r0
    lha r4, -0x2(r3)
    fctiwz f0, f0
    mr r7, r17
    li r3, 0x90
    fctiwz f1, f1
    stfd f0, 0x38(r1)
    rlwinm r0, r4, 8, 16, 23
    clrlwi r4, r4, 24
    oris r0, r0, 0x12
    lwz r5, 0x3c(r1)
    stfd f1, 0x40(r1)
    or r10, r0, r4
    li r6, 0x0
    li r8, 0xa0
    lwz r4, 0x44(r1)
    li r9, 0x24
    bl fn_800824EC
lbl_800DEB40:
    lwz r0, 0x78(r1)
    cmplwi r0, 0x0
    beq lbl_800DECA4
    stw r18, 0x8(r1)
    li r3, 0xb
    xoris r4, r21, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    li r3, 0x0
    lfs f1, lbl_80279ED0(r2)
    mr r10, r17
    stw r3, 0x10(r1)
    li r3, 0x90
    lfd f2, lbl_80279E60(r2)
    li r6, 0xe
    lfs f0, 0x3c(r25)
    li r7, 0x1c
    stw r4, 0x44(r1)
    li r8, 0x64
    fadds f3, f1, f0
    lfs f0, 0x40(r25)
    stw r0, 0x40(r1)
    li r9, 0x64
    fctiwz f0, f0
    lfd f1, 0x40(r1)
    fsubs f1, f1, f2
    stfd f0, 0x30(r1)
    lwz r5, 0x34(r1)
    fadds f0, f3, f1
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r4, 0x3c(r1)
    bl fn_800DD7F8
    xoris r3, r21, 0x8000
    lis r0, 0x4330
    stw r3, 0x2c(r1)
    mr r7, r17
    lfs f0, 0x40(r25)
    li r3, 0x90
    stw r0, 0x28(r1)
    li r6, 0x0
    lfs f4, lbl_80279ED0(r2)
    fctiwz f0, f0
    lfs f3, 0x3c(r25)
    li r8, 0x1c
    lfd f2, lbl_80279E60(r2)
    li r9, 0x1c
    lfd f1, 0x28(r1)
    fadds f3, f4, f3
    stfd f0, 0x18(r1)
    fsubs f0, f1, f2
    lfs f1, lbl_80279ED4(r2)
    lwz r5, 0x1c(r1)
    lis r10, 0xe
    fadds f0, f3, f0
    fadds f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r4, 0x24(r1)
    bl fn_800824EC
    xoris r3, r21, 0x8000
    lis r0, 0x4330
    stw r3, 0x4c(r1)
    lis r3, 0xe
    lfs f0, 0x40(r25)
    mr r7, r17
    stw r0, 0x48(r1)
    addi r10, r3, 0x101
    lfs f4, lbl_80279ED0(r2)
    fctiwz f0, f0
    lfs f3, 0x3c(r25)
    li r3, 0x90
    lfd f2, lbl_80279E60(r2)
    li r6, 0x0
    lfd f1, 0x48(r1)
    fadds f3, f4, f3
    stfd f0, 0x58(r1)
    fsubs f0, f1, f2
    lfs f1, lbl_80279ED8(r2)
    lwz r5, 0x5c(r1)
    li r8, 0x1c
    fadds f0, f3, f0
    li r9, 0x1c
    fadds f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x50(r1)
    lwz r4, 0x54(r1)
    bl fn_800824EC
    b lbl_800DF44C
lbl_800DECA4:
    rlwinm. r0, r23, 0, 14, 14
    beq lbl_800DEE74
    stw r18, 0x8(r1)
    li r3, 0xb
    xoris r4, r21, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    li r3, 0x0
    lfs f1, lbl_80279EDC(r2)
    mr r10, r17
    stw r3, 0x10(r1)
    li r3, 0x90
    lfd f2, lbl_80279E60(r2)
    li r6, 0xe
    lfs f0, 0x3c(r25)
    li r7, 0x1c
    stw r4, 0x5c(r1)
    li r8, 0x64
    fadds f3, f1, f0
    lfs f0, 0x40(r25)
    stw r0, 0x58(r1)
    li r9, 0x64
    fctiwz f0, f0
    lfd f1, 0x58(r1)
    fsubs f1, f1, f2
    stfd f0, 0x48(r1)
    lwz r5, 0x4c(r1)
    fadds f0, f3, f1
    fctiwz f0, f0
    stfd f0, 0x50(r1)
    lwz r4, 0x54(r1)
    bl fn_800DD7F8
    xoris r3, r21, 0x8000
    lis r0, 0x4330
    stw r3, 0x44(r1)
    mr r7, r17
    lfs f0, 0x40(r25)
    li r3, 0x90
    stw r0, 0x40(r1)
    li r6, 0x0
    lfs f4, lbl_80279EDC(r2)
    fctiwz f0, f0
    lfs f3, 0x3c(r25)
    li r8, 0x1c
    lfd f2, lbl_80279E60(r2)
    li r9, 0x1c
    lfd f1, 0x40(r1)
    fadds f3, f4, f3
    stfd f0, 0x30(r1)
    fsubs f0, f1, f2
    lfs f1, lbl_80279ED4(r2)
    lwz r5, 0x34(r1)
    lis r10, 0xf
    fadds f0, f3, f0
    fadds f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r4, 0x3c(r1)
    bl fn_800824EC
    xoris r3, r21, 0x8000
    lis r0, 0x4330
    stw r3, 0x2c(r1)
    lis r3, 0xf
    lfs f0, 0x40(r25)
    mr r7, r17
    stw r0, 0x28(r1)
    addi r10, r3, 0x101
    lfs f4, lbl_80279EDC(r2)
    fctiwz f0, f0
    lfs f3, 0x3c(r25)
    li r3, 0x90
    lfd f2, lbl_80279E60(r2)
    li r6, 0x0
    lfd f1, 0x28(r1)
    fadds f3, f4, f3
    stfd f0, 0x18(r1)
    fsubs f0, f1, f2
    lfs f1, lbl_80279ED8(r2)
    lwz r5, 0x1c(r1)
    li r8, 0x1c
    fadds f0, f3, f0
    li r9, 0x1c
    fadds f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r4, 0x24(r1)
    bl fn_800824EC
    xoris r3, r21, 0x8000
    lis r0, 0x4330
    stw r3, 0x64(r1)
    lis r3, 0xf
    lfs f0, 0x40(r25)
    mr r7, r17
    stw r0, 0x60(r1)
    addi r10, r3, 0x202
    lfs f4, lbl_80279EDC(r2)
    fctiwz f0, f0
    lfs f3, 0x3c(r25)
    li r3, 0x90
    lfd f2, lbl_80279E60(r2)
    li r6, 0x0
    lfd f1, 0x60(r1)
    fadds f3, f4, f3
    stfd f0, 0x70(r1)
    fsubs f0, f1, f2
    lfs f1, lbl_80279EE0(r2)
    lwz r5, 0x74(r1)
    li r8, 0x1c
    fadds f0, f3, f0
    li r9, 0x1c
    fadds f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x68(r1)
    lwz r4, 0x6c(r1)
    bl fn_800824EC
    b lbl_800DF44C
lbl_800DEE74:
    rlwinm. r0, r23, 0, 13, 13
    beq lbl_800DEF64
    stw r18, 0x8(r1)
    li r3, 0xb
    xoris r4, r21, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    li r3, 0x0
    lfs f1, lbl_80279EE4(r2)
    mr r10, r17
    stw r3, 0x10(r1)
    li r3, 0x90
    lfd f2, lbl_80279E60(r2)
    li r6, 0xe
    lfs f0, 0x3c(r25)
    li r7, 0x1c
    stw r4, 0x74(r1)
    li r8, 0x64
    fadds f3, f1, f0
    lfs f0, 0x40(r25)
    stw r0, 0x70(r1)
    li r9, 0x64
    fctiwz f0, f0
    lfd f1, 0x70(r1)
    fsubs f1, f1, f2
    stfd f0, 0x60(r1)
    lwz r5, 0x64(r1)
    fadds f0, f3, f1
    fctiwz f0, f0
    stfd f0, 0x68(r1)
    lwz r4, 0x6c(r1)
    bl fn_800DD7F8
    xoris r3, r21, 0x8000
    lis r0, 0x4330
    stw r3, 0x5c(r1)
    mr r7, r17
    lfs f0, 0x40(r25)
    li r3, 0x90
    stw r0, 0x58(r1)
    li r6, 0x0
    lfs f4, lbl_80279EE4(r2)
    fctiwz f0, f0
    lfs f3, 0x3c(r25)
    li r8, 0x1c
    lfd f2, lbl_80279E60(r2)
    li r9, 0x1c
    lfd f1, 0x58(r1)
    fadds f3, f4, f3
    stfd f0, 0x48(r1)
    fsubs f0, f1, f2
    lfs f1, lbl_80279ED4(r2)
    lwz r5, 0x4c(r1)
    lis r10, 0xd
    fadds f0, f3, f0
    fadds f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x50(r1)
    lwz r4, 0x54(r1)
    bl fn_800824EC
    b lbl_800DF44C
lbl_800DEF64:
    cmplwi r26, 0x0
    beq lbl_800DF0BC
    stw r18, 0x8(r1)
    li r3, 0xb
    xoris r4, r21, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    li r3, 0x0
    li r5, 0x2
    lfs f1, lbl_80279EE8(r2)
    stw r3, 0x10(r1)
    mr r10, r17
    lfd f2, lbl_80279E60(r2)
    li r3, 0x90
    stw r5, 0x14(r1)
    li r6, 0xe
    li r7, 0x1c
    li r8, 0x64
    lfs f0, 0x3c(r25)
    li r9, 0x64
    stw r4, 0x74(r1)
    fadds f3, f1, f0
    lfs f0, 0x40(r25)
    stw r0, 0x70(r1)
    fctiwz f0, f0
    lfd f1, 0x70(r1)
    fsubs f1, f1, f2
    stfd f0, 0x60(r1)
    lwz r5, 0x64(r1)
    fadds f0, f3, f1
    fctiwz f0, f0
    stfd f0, 0x68(r1)
    lwz r4, 0x6c(r1)
    bl fn_800DD49C
    xoris r3, r21, 0x8000
    lis r0, 0x4330
    stw r3, 0x5c(r1)
    mr r7, r17
    lfs f0, 0x40(r25)
    li r3, 0x90
    stw r0, 0x58(r1)
    li r6, 0x0
    lfs f4, lbl_80279EEC(r2)
    fctiwz f0, f0
    lfs f3, 0x3c(r25)
    li r8, 0x1c
    lfd f2, lbl_80279E60(r2)
    li r9, 0x1c
    lfd f1, 0x58(r1)
    fadds f3, f4, f3
    stfd f0, 0x48(r1)
    fsubs f0, f1, f2
    lis r10, 0x10
    lwz r5, 0x4c(r1)
    fadds f0, f3, f0
    fctiwz f0, f0
    stfd f0, 0x50(r1)
    lwz r4, 0x54(r1)
    bl fn_800824EC
    xoris r3, r21, 0x8000
    lis r0, 0x4330
    stw r3, 0x44(r1)
    lis r3, 0xb
    lfs f0, 0x40(r25)
    mr r7, r17
    stw r0, 0x40(r1)
    addi r10, r3, 0xa0a
    lfs f4, lbl_80279EF0(r2)
    fctiwz f0, f0
    lfs f3, 0x3c(r25)
    li r3, 0x90
    lfd f2, lbl_80279E60(r2)
    li r6, 0x0
    lfd f1, 0x40(r1)
    fadds f3, f4, f3
    stfd f0, 0x30(r1)
    fsubs f0, f1, f2
    li r8, 0xe
    lwz r5, 0x34(r1)
    li r9, 0x1c
    fadds f0, f3, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r4, 0x3c(r1)
    bl fn_800824EC
    b lbl_800DF44C
lbl_800DF0BC:
    rlwinm. r0, r23, 0, 11, 11
    beq lbl_800DF200
    xoris r3, r21, 0x8000
    li r0, 0x800
    stw r0, 0x8(r1)
    lis r0, 0x4330
    lfs f1, lbl_80279EF4(r2)
    mr r8, r17
    lfs f0, 0x3c(r25)
    mr r9, r18
    stw r3, 0x74(r1)
    li r3, 0x90
    lfd f2, lbl_80279E60(r2)
    fadds f3, f1, f0
    stw r0, 0x70(r1)
    li r6, 0xe
    lfs f0, 0x40(r25)
    li r7, 0x1c
    lfd f1, 0x70(r1)
    fctiwz f0, f0
    li r10, 0xb
    fsubs f1, f1, f2
    stfd f0, 0x60(r1)
    fadds f0, f3, f1
    lwz r5, 0x64(r1)
    fctiwz f0, f0
    stfd f0, 0x68(r1)
    lwz r4, 0x6c(r1)
    bl fn_800DD254
    xoris r3, r21, 0x8000
    lis r0, 0x4330
    stw r3, 0x5c(r1)
    mr r7, r17
    lfs f0, 0x40(r25)
    li r3, 0x90
    stw r0, 0x58(r1)
    li r6, 0x0
    lfs f4, lbl_80279EF8(r2)
    fctiwz f0, f0
    lfs f3, 0x3c(r25)
    li r8, 0x1c
    lfd f2, lbl_80279E60(r2)
    li r9, 0x1c
    lfd f1, 0x58(r1)
    fadds f3, f4, f3
    stfd f0, 0x48(r1)
    fsubs f0, f1, f2
    lis r10, 0xc
    lwz r5, 0x4c(r1)
    fadds f0, f3, f0
    fctiwz f0, f0
    stfd f0, 0x50(r1)
    lwz r4, 0x54(r1)
    bl fn_800824EC
    xoris r3, r21, 0x8000
    lis r0, 0x4330
    stw r3, 0x44(r1)
    lis r3, 0xc
    lfs f0, 0x40(r25)
    mr r7, r17
    stw r0, 0x40(r1)
    addi r10, r3, 0x101
    lfs f4, lbl_80279EFC(r2)
    fctiwz f0, f0
    lfs f3, 0x3c(r25)
    li r3, 0x90
    lfd f2, lbl_80279E60(r2)
    li r6, 0x0
    lfd f1, 0x40(r1)
    fadds f3, f4, f3
    stfd f0, 0x30(r1)
    fsubs f0, f1, f2
    li r8, 0x1c
    lwz r5, 0x34(r1)
    li r9, 0x1c
    fadds f0, f3, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r4, 0x3c(r1)
    bl fn_800824EC
    b lbl_800DF44C
lbl_800DF200:
    rlwinm. r0, r23, 0, 10, 10
    beq lbl_800DF360
    stw r18, 0x8(r1)
    li r3, 0xb
    xoris r4, r21, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    li r3, 0x0
    lfs f1, lbl_80279ED0(r2)
    mr r10, r17
    stw r3, 0x10(r1)
    li r3, 0x90
    lfd f2, lbl_80279E60(r2)
    li r6, 0xe
    lfs f0, 0x3c(r25)
    li r7, 0x1c
    stw r4, 0x74(r1)
    li r8, 0x64
    fadds f3, f1, f0
    lfs f0, 0x40(r25)
    stw r0, 0x70(r1)
    li r9, 0x64
    fctiwz f0, f0
    lfd f1, 0x70(r1)
    fsubs f1, f1, f2
    stfd f0, 0x60(r1)
    lwz r5, 0x64(r1)
    fadds f0, f3, f1
    fctiwz f0, f0
    stfd f0, 0x68(r1)
    lwz r4, 0x6c(r1)
    bl fn_800DD7F8
    xoris r3, r21, 0x8000
    lis r0, 0x4330
    stw r3, 0x5c(r1)
    mr r7, r17
    lfs f0, 0x40(r25)
    li r3, 0x90
    stw r0, 0x58(r1)
    li r6, 0x0
    lfs f4, lbl_80279ED0(r2)
    fctiwz f0, f0
    lfs f3, 0x3c(r25)
    li r8, 0x1c
    lfd f2, lbl_80279E60(r2)
    li r9, 0x1c
    lfd f1, 0x58(r1)
    fadds f3, f4, f3
    stfd f0, 0x48(r1)
    fsubs f0, f1, f2
    lfs f1, lbl_80279ED4(r2)
    lwz r5, 0x4c(r1)
    lis r10, 0xe
    fadds f0, f3, f0
    fadds f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x50(r1)
    lwz r4, 0x54(r1)
    bl fn_800824EC
    xoris r3, r21, 0x8000
    lis r0, 0x4330
    stw r3, 0x44(r1)
    lis r3, 0xe
    lfs f0, 0x40(r25)
    mr r7, r17
    stw r0, 0x40(r1)
    addi r10, r3, 0x101
    lfs f4, lbl_80279ED0(r2)
    fctiwz f0, f0
    lfs f3, 0x3c(r25)
    li r3, 0x90
    lfd f2, lbl_80279E60(r2)
    li r6, 0x0
    lfd f1, 0x40(r1)
    fadds f3, f4, f3
    stfd f0, 0x30(r1)
    fsubs f0, f1, f2
    lfs f1, lbl_80279ED8(r2)
    lwz r5, 0x34(r1)
    li r8, 0x1c
    fadds f0, f3, f0
    li r9, 0x1c
    fadds f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r4, 0x3c(r1)
    bl fn_800824EC
    b lbl_800DF44C
lbl_800DF360:
    rlwinm. r0, r23, 0, 9, 9
    beq lbl_800DF44C
    stw r18, 0x8(r1)
    li r3, 0xb
    xoris r4, r21, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    li r3, 0x0
    lfs f1, lbl_80279EE4(r2)
    mr r10, r17
    stw r3, 0x10(r1)
    li r3, 0x90
    lfd f2, lbl_80279E60(r2)
    li r6, 0xe
    lfs f0, 0x3c(r25)
    li r7, 0x1c
    stw r4, 0x74(r1)
    li r8, 0x64
    fadds f3, f1, f0
    lfs f0, 0x40(r25)
    stw r0, 0x70(r1)
    li r9, 0x64
    fctiwz f0, f0
    lfd f1, 0x70(r1)
    fsubs f1, f1, f2
    stfd f0, 0x60(r1)
    lwz r5, 0x64(r1)
    fadds f0, f3, f1
    fctiwz f0, f0
    stfd f0, 0x68(r1)
    lwz r4, 0x6c(r1)
    bl fn_800DD7F8
    xoris r3, r21, 0x8000
    lis r0, 0x4330
    stw r3, 0x5c(r1)
    mr r7, r17
    lfs f0, 0x40(r25)
    li r3, 0x90
    stw r0, 0x58(r1)
    li r6, 0x0
    lfs f4, lbl_80279EE4(r2)
    fctiwz f0, f0
    lfs f3, 0x3c(r25)
    li r8, 0x1c
    lfd f2, lbl_80279E60(r2)
    li r9, 0x1c
    lfd f1, 0x58(r1)
    fadds f3, f4, f3
    stfd f0, 0x48(r1)
    fsubs f0, f1, f2
    lfs f1, lbl_80279ED4(r2)
    lwz r5, 0x4c(r1)
    lis r10, 0xd
    fadds f0, f3, f0
    fadds f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x50(r1)
    lwz r4, 0x54(r1)
    bl fn_800824EC
lbl_800DF44C:
    lfs f1, lbl_80279F00(r2)
    mr r4, r20
    lfs f0, 0x64(r25)
    mr r5, r19
    li r3, 0x90
    li r7, -0x1
    fmuls f0, f1, f0
    li r8, 0x26
    li r9, 0x44
    lis r10, 0x7
    fctiwz f0, f0
    stfd f0, 0x70(r1)
    lwz r6, 0x74(r1)
    bl fn_800824EC
    subi r0, r14, 0x1b
    li r4, 0x280
    extsh r3, r0
    li r5, 0x68
    li r6, 0x1bc
    bl fn_800828E8
    cmplwi r26, 0x0
    bne lbl_800DF4DC
    addi r0, r24, 0x1
    cmplwi r0, 0xa
    bgt lbl_800DF504
    rlwinm r10, r24, 8, 16, 23
    mr r4, r20
    mr r5, r19
    mr r7, r17
    rlwimi r10, r24, 0, 24, 31
    li r3, 0x90
    li r6, 0x0
    li r8, 0x36
    li r9, 0x3a
    bl fn_800824EC
    b lbl_800DF504
lbl_800DF4DC:
    rlwinm r10, r24, 8, 16, 23
    mr r4, r20
    mr r5, r19
    mr r7, r17
    rlwimi r10, r24, 0, 24, 31
    li r3, 0x90
    li r6, 0x0
    li r8, 0x36
    li r9, 0x3a
    bl fn_800824EC
lbl_800DF504:
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
    lmw r14, 0x88(r1)
    lwz r0, 0xd4(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

asm void fn_800DF52C() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    lwz r31, 0x0(r3)
    lis r0, 0x4330
    stw r0, 0x8(r1)
    li r3, 0x90
    lwz r0, 0x98(r31)
    li r8, 0x26
    lfs f0, 0x40(r31)
    li r9, 0x48
    xoris r0, r0, 0x8000
    lfd f3, lbl_80279E60(r2)
    stw r0, 0xc(r1)
    fctiwz f0, f0
    lfs f1, lbl_80279EA0(r2)
    lis r10, 0x7
    lfd f2, 0x8(r1)
    stfd f0, 0x18(r1)
    fsubs f0, f2, f3
    lfs f2, lbl_80279F04(r2)
    lfs f3, 0x3c(r31)
    lwz r4, 0x8(r31)
    fdivs f0, f0, f1
    lwz r6, 0x1c(r1)
    lwz r7, 0xc0(r31)
    fmuls f31, f2, f0
    fsubs f0, f3, f31
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r5, 0x14(r1)
    bl fn_800D9BD8
    lfs f0, lbl_80279E30(r2)
    fcmpo cr0, f31, f0
    ble lbl_800DF608
    lfs f2, 0x3c(r31)
    fctiwz f0, f31
    lfs f1, 0x40(r31)
    li r3, 0x90
    fctiwz f2, f2
    lwz r4, 0x8(r31)
    fctiwz f1, f1
    stfd f0, 0x8(r1)
    li r9, 0x48
    lwz r7, 0xc0(r31)
    stfd f2, 0x18(r1)
    lis r10, 0x8
    lwz r8, 0xc(r1)
    stfd f1, 0x10(r1)
    lwz r5, 0x1c(r1)
    lwz r6, 0x14(r1)
    bl fn_800D9BD8
lbl_800DF608:
    lfs f1, 0x3c(r31)
    li r3, 0x90
    lfs f0, 0x40(r31)
    li r8, 0xe
    fctiwz f1, f1
    lwz r4, 0x8(r31)
    fctiwz f0, f0
    lwz r7, 0xc0(r31)
    li r9, 0x48
    lis r10, 0x9
    stfd f1, 0x18(r1)
    stfd f0, 0x10(r1)
    lwz r5, 0x1c(r1)
    lwz r6, 0x14(r1)
    bl fn_800D9BD8
    psq_l f31, 0x38(r1), 0, 0
    lwz r0, 0x44(r1)
    lfd f31, 0x30(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void print_character_modifiers_2() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    stw r28, 0x20(r1)
    lwz r29, 0x0(r3)
    lfs f1, 0x3c(r29)
    lfs f0, 0x40(r29)
    fctiwz f1, f1
    lwz r0, 0xec(r29)
    fctiwz f0, f0
    lwz r28, 0xf0(r29)
    cmpwi r0, 0x2
    stfd f1, 0x8(r1)
    stfd f0, 0x10(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x14(r1)
    beq lbl_800DF6F8
    bge lbl_800DF710
    cmpwi r0, 0x0
    beq lbl_800DF6C8
    bge lbl_800DF6E0
    b lbl_800DF710
    b lbl_800DF710
lbl_800DF6C8:
    li r3, 0x0
    li r4, 0x140
    li r5, 0x4e
    li r6, 0xc4
    bl fn_800828E8
    b lbl_800DF724
lbl_800DF6E0:
    li r3, 0x140
    li r4, 0x280
    li r5, 0x4e
    li r6, 0xc4
    bl fn_800828E8
    b lbl_800DF724
lbl_800DF6F8:
    li r3, 0x0
    li r4, 0x140
    li r5, 0xf4
    li r6, 0x16a
    bl fn_800828E8
    b lbl_800DF724
lbl_800DF710:
    li r3, 0x140
    li r4, 0x280
    li r5, 0xf4
    li r6, 0x16a
    bl fn_800828E8
lbl_800DF724:
    lwz r3, 0x10(r29)
    lwz r7, 0xc0(r29)
    rlwinm. r0, r3, 0, 14, 14
    clrlwi r29, r7, 24
    beq lbl_800DF79C
    oris r29, r29, 0x3737
    addi r0, r31, 0x96
    ori r29, r29, 0x3700
    extsh r5, r30
    mr r7, r29
    extsh r4, r0
    li r3, 0x8e
    li r6, 0x0
    li r8, 0x12e
    li r9, 0x2c
    lis r10, 0xb
    bl fn_800824EC
    lis r3, lbl_80211AA4@ha
    slwi r0, r28, 2
    addi r3, r3, lbl_80211AA4@l
    mr r7, r29
    lwzx r9, r3, r0
    addi r3, r31, 0x1c
    subi r4, r30, 0xc
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80279F08(r2)
    crclr 6
    bl print_text_to_screen
    b lbl_800DF854
lbl_800DF79C:
    rlwinm. r0, r3, 0, 15, 15
    beq lbl_800DF7FC
    addi r0, r31, 0x96
    extsh r5, r30
    extsh r4, r0
    li r3, 0x8e
    li r6, 0x0
    li r8, 0x12e
    li r9, 0x2c
    lis r10, 0xb
    bl fn_800824EC
    lis r3, lbl_80211AA4@ha
    slwi r0, r28, 2
    addi r4, r3, lbl_80211AA4@l
    addi r3, r31, 0x1c
    lwzx r9, r4, r0
    subi r4, r30, 0xc
    oris r7, r29, 0xffff
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80279F08(r2)
    crclr 6
    bl print_text_to_screen
    b lbl_800DF854
lbl_800DF7FC:
    addi r0, r31, 0x96
    extsh r5, r30
    extsh r4, r0
    li r3, 0x8e
    li r6, 0x0
    li r8, 0x12e
    li r9, 0x2c
    lis r10, 0xb
    bl fn_800824EC
    lis r4, lbl_80211AA4@ha
    oris r7, r29, 0xffff
    slwi r0, r28, 2
    addi r3, r31, 0x1c
    addi r5, r4, lbl_80211AA4@l
    subi r4, r30, 0xc
    lwzx r9, r5, r0
    ori r7, r7, 0xff00
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80279F08(r2)
    crclr 6
    bl print_text_to_screen
lbl_800DF854:
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    lwz r28, 0x20(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void print_character_modifiers() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    stw r28, 0x20(r1)
    lwz r29, 0x0(r3)
    lfs f1, 0x3c(r29)
    lfs f0, 0x40(r29)
    fctiwz f1, f1
    lwz r0, 0xec(r29)
    fctiwz f0, f0
    lwz r28, 0xf0(r29)
    cmplwi r0, 0x0
    stfd f1, 0x8(r1)
    stfd f0, 0x10(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x14(r1)
    bne lbl_800DF8F0
    li r3, 0x0
    li r4, 0x140
    li r5, 0x5e
    li r6, 0x156
    bl fn_800828E8
    b lbl_800DF90C
lbl_800DF8F0:
    cmplwi r0, 0x1
    bne lbl_800DF90C
    li r3, 0x140
    li r4, 0x280
    li r5, 0x5e
    li r6, 0x156
    bl fn_800828E8
lbl_800DF90C:
    lwz r3, 0x10(r29)
    lwz r7, 0xc0(r29)
    rlwinm. r0, r3, 0, 14, 14
    clrlwi r29, r7, 24
    beq lbl_800DF984
    oris r29, r29, 0x3737
    addi r0, r31, 0x96
    ori r29, r29, 0x3700
    extsh r5, r30
    mr r7, r29
    extsh r4, r0
    li r3, 0x8e
    li r6, 0x0
    li r8, 0x12c
    li r9, 0x3c
    lis r10, 0x7
    bl fn_800824EC
    lis r3, lbl_80211AA4@ha
    slwi r0, r28, 2
    addi r3, r3, lbl_80211AA4@l
    mr r7, r29
    lwzx r9, r3, r0
    addi r3, r31, 0x1c
    subi r4, r30, 0xc
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80279F08(r2)
    crclr 6
    bl print_text_to_screen
    b lbl_800DFA3C
lbl_800DF984:
    rlwinm. r0, r3, 0, 15, 15
    beq lbl_800DF9E4
    addi r0, r31, 0x96
    extsh r5, r30
    extsh r4, r0
    li r3, 0x8e
    li r6, 0x0
    li r8, 0x12c
    li r9, 0x3c
    lis r10, 0x7
    bl fn_800824EC
    lis r3, lbl_80211AA4@ha
    slwi r0, r28, 2
    addi r4, r3, lbl_80211AA4@l
    addi r3, r31, 0x1c
    lwzx r9, r4, r0
    subi r4, r30, 0xc
    oris r7, r29, 0xffff
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80279F08(r2)
    crclr 6
    bl print_text_to_screen
    b lbl_800DFA3C
lbl_800DF9E4:
    addi r0, r31, 0x96
    extsh r5, r30
    extsh r4, r0
    li r3, 0x8e
    li r6, 0x0
    li r8, 0x12c
    li r9, 0x3c
    lis r10, 0x7
    bl fn_800824EC
    lis r4, lbl_80211AA4@ha
    oris r7, r29, 0xffff
    slwi r0, r28, 2
    addi r3, r31, 0x1c
    addi r5, r4, lbl_80211AA4@l
    subi r4, r30, 0xc
    lwzx r9, r5, r0
    ori r7, r7, 0xff00
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80279F08(r2)
    crclr 6
    bl print_text_to_screen
lbl_800DFA3C:
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    lwz r28, 0x20(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800DFA70() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stfd f31, 0x30(r1)
    psq_st f31, 0x38(r1), 0, 0
    stmw r26, 0x18(r1)
    lwz r29, 0x0(r3)
    li r3, 0x83
    li r8, 0x1a
    li r9, 0x50
    lfs f1, 0x3c(r29)
    lfs f0, 0x40(r29)
    fctiwz f1, f1
    lwz r0, 0xec(r29)
    fctiwz f0, f0
    lwz r28, 0xa0(r29)
    rlwinm r31, r0, 8, 16, 23
    lwz r4, 0x8(r29)
    stfd f1, 0x8(r1)
    mr r10, r31
    lwz r7, 0xc0(r29)
    clrlwi r30, r0, 24
    stfd f0, 0x10(r1)
    rlwimi r10, r0, 0, 24, 31
    lwz r27, 0xc(r1)
    lwz r26, 0x14(r1)
    extsh r5, r27
    extsh r6, r26
    bl fn_800D9BD8
    extsh r3, r27
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
    lwz r7, 0xc0(r29)
    extsh r5, r26
    li r3, 0x83
    li r4, 0x140
    li r6, 0x0
    li r8, 0x228
    li r9, 0x3a
    lis r10, 0x1
    bl fn_800824EC
    oris r0, r31, 0x2
    lwz r7, 0xc0(r29)
    extsh r5, r26
    li r3, 0x83
    or r10, r0, r30
    li r4, 0x68
    li r6, 0x0
    li r8, 0x50
    li r9, 0x20
    bl fn_800824EC
    lfs f31, lbl_80279F0C(r2)
    mr r31, r28
    li r26, 0x0
    li r30, 0xf0
lbl_800DFB54:
    lwz r3, 0x0(r31)
    cmpwi r3, 0x0
    beq lbl_800DFBB8
    lfs f0, 0x40(r29)
    subi r3, r3, 0x1
    rlwinm r0, r3, 8, 16, 23
    lwz r7, 0xc0(r29)
    fsubs f0, f0, f31
    clrlwi r3, r3, 24
    oris r0, r0, 0x4
    extsh r4, r30
    or r10, r0, r3
    li r3, 0x85
    fctiwz f0, f0
    li r6, 0x0
    li r8, 0x48
    li r9, 0x5e
    stfd f0, 0x10(r1)
    lwz r5, 0x14(r1)
    bl fn_800824EC
    addi r26, r26, 0x1
    addi r30, r30, 0x80
    cmpwi r26, 0x3
    addi r31, r31, 0x4
    blt lbl_800DFB54
lbl_800DFBB8:
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
    psq_l f31, 0x38(r1), 0, 0
    lfd f31, 0x30(r1)
    lmw r26, 0x18(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_800DFBE8() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lfs f0, lbl_80279F14(r2)
    li r9, 0x54
    stw r0, 0x34(r1)
    lis r10, 0x7
    fctiwz f0, f0
    lfs f1, lbl_80279F0C(r2)
    stw r31, 0x2c(r1)
    lfs f3, lbl_80279F10(r2)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    stw r28, 0x20(r1)
    lwz r30, 0x0(r3)
    li r3, 0x82
    stfd f0, 0x18(r1)
    lfs f2, 0x40(r30)
    lfs f4, 0x3c(r30)
    fsubs f1, f2, f1
    lwz r31, 0x1c(r1)
    fsubs f2, f4, f3
    lwz r4, 0x8(r30)
    lwz r7, 0xc0(r30)
    extsh r8, r31
    fctiwz f0, f1
    fctiwz f1, f2
    stfd f0, 0x10(r1)
    stfd f1, 0x8(r1)
    lwz r28, 0x14(r1)
    lwz r29, 0xc(r1)
    subi r0, r28, 0x2e
    extsh r5, r29
    extsh r6, r0
    bl fn_800D9B54
    add r3, r29, r31
    subi r0, r28, 0x2e
    lwz r4, 0x8(r30)
    extsh r5, r3
    lwz r7, 0xc0(r30)
    extsh r6, r0
    li r3, 0x82
    li r8, 0x1a
    li r9, 0x54
    lis r10, 0x8
    bl fn_800D9B54
    subi r0, r28, 0x4
    lwz r4, 0x8(r30)
    lwz r7, 0xc0(r30)
    extsh r5, r29
    extsh r6, r0
    li r3, 0x82
    li r8, 0x2e
    li r9, 0x54
    lis r10, 0x6
    bl fn_800D9BD8
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    lwz r28, 0x20(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800DFCE4() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stfd f31, 0x60(r1)
    psq_st f31, 0x68(r1), 0, 0
    stmw r26, 0x48(r1)
    lwz r31, 0x0(r3)
    lis r0, 0x4330
    stw r0, 0x18(r1)
    lwz r26, 0xec(r31)
    lfd f1, lbl_80279E98(r2)
    stw r26, 0x1c(r1)
    lfs f2, 0x64(r31)
    lfd f0, 0x18(r1)
    lfs f3, lbl_80279E90(r2)
    fsubs f0, f0, f1
    lwz r30, 0xa0(r31)
    lwz r29, 0xf0(r31)
    fadds f0, f2, f0
    fmuls f1, f3, f0
    bl cos
    lis r0, 0x4330
    stw r26, 0x2c(r1)
    lfd f3, lbl_80279F18(r2)
    stw r0, 0x28(r1)
    lfs f0, 0x3c(r31)
    lfd f2, lbl_80279E98(r2)
    fmadd f3, f3, f1, f0
    lfd f0, 0x28(r1)
    lfs f1, 0x64(r31)
    fsubs f0, f0, f2
    lfs f2, lbl_80279E90(r2)
    fctiwz f3, f3
    fadds f0, f1, f0
    stfd f3, 0x20(r1)
    fmuls f1, f2, f0
    lwz r28, 0x24(r1)
    bl sin
    lis r3, 0x51ec
    lwz r0, 0x98(r31)
    subi r4, r3, 0x7ae1
    lis r3, 0x4330
    mulhw r4, r4, r0
    lwz r5, 0x10(r31)
    lfd f2, lbl_80279F18(r2)
    lfs f0, 0x40(r31)
    andis. r0, r5, 0x16
    stw r3, 0x38(r1)
    fmadd f0, f2, f1, f0
    srawi r0, r4, 5
    srwi r3, r0, 31
    lfd f1, lbl_80279E60(r2)
    add r0, r0, r3
    xoris r0, r0, 0x8000
    stw r0, 0x3c(r1)
    fctiwz f2, f0
    lfd f0, 0x38(r1)
    stfd f2, 0x30(r1)
    fsubs f1, f0, f1
    lwz r27, 0x34(r1)
    beq lbl_800DFEEC
    lfs f0, lbl_80279E34(r2)
    fcmpu cr0, f0, f1
    bne lbl_800DFDEC
    lis r0, 0x1
    stw r0, 0x10(r31)
lbl_800DFDEC:
    lfs f0, lbl_80279F20(r2)
    subi r0, r27, 0x24
    lwz r4, 0x8(r31)
    extsh r5, r28
    fmuls f31, f0, f1
    lwz r7, 0xc0(r31)
    extsh r6, r0
    li r3, 0x82
    li r9, 0x45
    lis r10, 0xa
    fctiwz f0, f31
    stfd f0, 0x38(r1)
    lwz r26, 0x3c(r1)
    extsh r8, r26
    bl fn_800D9B54
    add r3, r28, r26
    subi r0, r27, 0x21
    lwz r4, 0x8(r31)
    extsh r5, r3
    lwz r7, 0xc0(r31)
    extsh r6, r0
    li r3, 0x82
    li r8, 0x16
    li r9, 0x42
    lis r10, 0xb
    bl fn_800D9B54
    lfs f0, lbl_80279F24(r2)
    rlwinm r4, r29, 8, 16, 23
    li r5, 0x2c
    addi r3, r28, 0x10
    fdivs f0, f31, f0
    lfs f1, lbl_80279ECC(r2)
    subi r0, r27, 0x12
    stw r5, 0x8(r1)
    clrlwi r5, r29, 24
    oris r4, r4, 0xa
    fmuls f0, f1, f0
    or r4, r4, r5
    stw r4, 0xc(r1)
    li r6, 0x1
    addi r4, r30, 0x28
    extsh r5, r3
    fctiwz f0, f0
    stw r6, 0x10(r1)
    extsh r6, r0
    li r3, 0x86
    stw r4, 0x14(r1)
    li r9, 0x2c
    stfd f0, 0x30(r1)
    li r10, 0xc8
    lwz r4, 0x8(r31)
    lwz r7, 0xc0(r31)
    lwz r8, 0x34(r1)
    bl fn_800D9434
    lwz r4, 0x8(r31)
    extsh r5, r28
    lwz r7, 0xc0(r31)
    extsh r6, r27
    li r3, 0x82
    li r8, 0x24
    li r9, 0x42
    lis r10, 0x9
    bl fn_800D9BD8
    b lbl_800E0018
lbl_800DFEEC:
    rlwinm. r0, r5, 0, 12, 12
    beq lbl_800DFFF4
    lfs f0, lbl_80279F20(r2)
    subi r0, r27, 0x2a
    lwz r4, 0x8(r31)
    extsh r5, r28
    fmuls f31, f0, f1
    lwz r7, 0xc0(r31)
    extsh r6, r0
    li r3, 0x82
    li r9, 0x54
    lis r10, 0x7
    fctiwz f0, f31
    stfd f0, 0x38(r1)
    lwz r26, 0x3c(r1)
    extsh r8, r26
    bl fn_800D9B54
    add r3, r28, r26
    subi r0, r27, 0x2a
    lwz r4, 0x8(r31)
    extsh r5, r3
    lwz r7, 0xc0(r31)
    extsh r6, r0
    li r3, 0x82
    li r8, 0x1a
    li r9, 0x54
    lis r10, 0x8
    bl fn_800D9B54
    lfs f0, lbl_80279F24(r2)
    rlwinm r4, r29, 8, 16, 23
    li r5, 0x2c
    addi r3, r28, 0x10
    fdivs f0, f31, f0
    lfs f1, lbl_80279ECC(r2)
    subi r0, r27, 0xe
    stw r5, 0x8(r1)
    clrlwi r5, r29, 24
    oris r4, r4, 0xa
    fmuls f0, f1, f0
    or r4, r4, r5
    stw r4, 0xc(r1)
    li r6, 0x1
    addi r4, r30, 0x28
    extsh r5, r3
    fctiwz f0, f0
    stw r6, 0x10(r1)
    extsh r6, r0
    li r3, 0x86
    stw r4, 0x14(r1)
    li r9, 0x2c
    stfd f0, 0x30(r1)
    li r10, 0xc8
    lwz r4, 0x8(r31)
    lwz r7, 0xc0(r31)
    lwz r8, 0x34(r1)
    bl fn_800D9434
    lwz r4, 0x8(r31)
    extsh r5, r28
    lwz r7, 0xc0(r31)
    extsh r6, r27
    li r3, 0x82
    li r8, 0x2e
    li r9, 0x54
    lis r10, 0x6
    bl fn_800D9BD8
    b lbl_800E0018
lbl_800DFFF4:
    lwz r4, 0x8(r31)
    extsh r5, r28
    lwz r7, 0xc0(r31)
    extsh r6, r27
    li r3, 0x82
    li r8, 0x24
    li r9, 0x42
    lis r10, 0x9
    bl fn_800D9BD8
lbl_800E0018:
    psq_l f31, 0x68(r1), 0, 0
    lfd f31, 0x60(r1)
    lmw r26, 0x48(r1)
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void fn_800E0034() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stfd f31, 0xa0(r1)
    psq_st f31, 0xa8(r1), 0, 0
    stfd f30, 0x90(r1)
    psq_st f30, 0x98(r1), 0, 0
    stfd f29, 0x80(r1)
    psq_st f29, 0x88(r1), 0, 0
    stfd f28, 0x70(r1)
    psq_st f28, 0x78(r1), 0, 0
    stmw r26, 0x58(r1)
    lwz r31, 0x0(r3)
    lis r3, 0x4330
    stw r3, 0x8(r1)
    lwz r4, 0x98(r31)
    lwz r0, 0x9c(r31)
    xoris r4, r4, 0x8000
    lwz r5, 0x4(r31)
    xoris r0, r0, 0x8000
    stw r4, 0xc(r1)
    lwz r30, 0xf0(r31)
    srwi r28, r5, 24
    stw r0, 0x14(r1)
    extrwi r26, r5, 8, 8
    lfd f3, lbl_80279E60(r2)
    clrlwi r27, r5, 16
    stw r3, 0x10(r1)
    lfd f1, 0x8(r1)
    lfd f0, 0x10(r1)
    fsubs f2, f1, f3
    lfs f5, lbl_80279EA0(r2)
    fsubs f4, f0, f3
    stw r30, 0x1c(r1)
    lfd f1, lbl_80279E98(r2)
    fdivs f31, f2, f5
    stw r3, 0x18(r1)
    lfs f2, 0x64(r31)
    lfd f0, 0x18(r1)
    lfs f3, lbl_80279E90(r2)
    lwz r29, 0xec(r31)
    fsubs f0, f0, f1
    fdivs f30, f4, f5
    fadds f0, f2, f0
    fmuls f1, f3, f0
    bl cos
    lis r0, 0x4330
    stw r29, 0x24(r1)
    lfd f5, lbl_80279E98(r2)
    stw r0, 0x20(r1)
    lfs f0, 0x3c(r31)
    lfd f2, 0x20(r1)
    stw r30, 0x34(r1)
    fsub f4, f2, f5
    lfs f2, 0x64(r31)
    stw r0, 0x30(r1)
    lfs f3, lbl_80279E90(r2)
    fnmsub f1, f4, f1, f0
    lfd f0, 0x30(r1)
    fsubs f0, f0, f5
    fctiwz f1, f1
    fadds f0, f2, f0
    stfd f1, 0x28(r1)
    fmuls f1, f3, f0
    lwz r30, 0x2c(r1)
    bl sin
    lis r3, 0x4330
    xoris r0, r30, 0x8000
    stw r29, 0x3c(r1)
    lfd f3, lbl_80279E98(r2)
    stw r3, 0x38(r1)
    lfs f0, 0x40(r31)
    lfd f2, 0x38(r1)
    stw r0, 0x4c(r1)
    fsub f3, f2, f3
    lfd f2, lbl_80279E60(r2)
    stw r3, 0x48(r1)
    fnmsub f1, f3, f1, f0
    lfd f0, 0x48(r1)
    stw r3, 0x50(r1)
    fsubs f0, f0, f2
    fctiwz f1, f1
    stfs f0, 0x3c(r31)
    stfd f1, 0x40(r1)
    lwz r29, 0x44(r1)
    xoris r0, r29, 0x8000
    stw r0, 0x54(r1)
    lfd f0, 0x50(r1)
    fsubs f0, f0, f2
    stfs f0, 0x40(r31)
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_800E0334
    cmpwi r26, 0x5
    bne lbl_800E0204
    lfs f0, lbl_80279ECC(r2)
    rlwinm r10, r27, 8, 16, 23
    lwz r7, 0xc0(r31)
    rlwimi r10, r26, 16, 8, 15
    fmuls f1, f0, f31
    lwz r0, 0xc(r31)
    fmuls f0, f0, f30
    lwz r4, 0x8(r31)
    mr r3, r28
    extsh r5, r30
    fctiwz f1, f1
    extsh r6, r29
    fctiwz f0, f0
    clrlwi r7, r7, 24
    rlwimi r10, r0, 0, 24, 31
    stfd f1, 0x50(r1)
    stfd f0, 0x48(r1)
    lwz r8, 0x54(r1)
    lwz r9, 0x4c(r1)
    bl fn_800D9BD8
    b lbl_800E02F0
lbl_800E0204:
    cmpwi r27, 0x0
    beq lbl_800E026C
    lfs f0, lbl_80279ECC(r2)
    lis r3, lbl_80211A38@ha
    addi r3, r3, lbl_80211A38@l
    slwi r0, r27, 2
    fmuls f1, f0, f31
    add r3, r3, r0
    fmuls f0, f0, f30
    lwz r5, -0x4(r3)
    lwz r4, 0x8(r31)
    mr r3, r28
    fctiwz f1, f1
    rlwinm r0, r5, 8, 16, 23
    fctiwz f0, f0
    clrlwi r8, r5, 24
    oris r0, r0, 0x5
    lwz r7, 0xc0(r31)
    stfd f1, 0x50(r1)
    extsh r5, r30
    extsh r6, r29
    or r10, r0, r8
    stfd f0, 0x48(r1)
    lwz r8, 0x54(r1)
    lwz r9, 0x4c(r1)
    bl fn_800D9BD8
lbl_800E026C:
    lfs f0, lbl_80279ECC(r2)
    rlwinm r10, r27, 8, 16, 23
    lwz r7, 0xc0(r31)
    rlwimi r10, r26, 16, 8, 15
    fmuls f28, f0, f31
    lwz r0, 0xc(r31)
    fmuls f29, f0, f30
    lwz r4, 0x8(r31)
    mr r3, r28
    extsh r5, r30
    fctiwz f1, f28
    extsh r6, r29
    fctiwz f0, f29
    clrlwi r7, r7, 24
    rlwimi r10, r0, 0, 24, 31
    stfd f1, 0x50(r1)
    stfd f0, 0x48(r1)
    lwz r8, 0x54(r1)
    lwz r9, 0x4c(r1)
    bl fn_800D9BD8
    fctiwz f1, f28
    lwz r4, 0x8(r31)
    fctiwz f0, f29
    lwz r7, 0xc0(r31)
    mr r3, r28
    extsh r5, r30
    stfd f1, 0x40(r1)
    extsh r6, r29
    lis r10, 0xa
    stfd f0, 0x38(r1)
    lwz r8, 0x44(r1)
    lwz r9, 0x3c(r1)
    bl fn_800D9BD8
lbl_800E02F0:
    lfs f0, lbl_80279F28(r2)
    mr r3, r28
    lwz r4, 0x8(r31)
    extsh r5, r30
    fmuls f1, f0, f31
    lwz r7, 0xc0(r31)
    fmuls f0, f0, f30
    extsh r6, r29
    lis r10, 0x4
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x50(r1)
    stfd f0, 0x48(r1)
    lwz r8, 0x54(r1)
    lwz r9, 0x4c(r1)
    bl fn_800D9BD8
    b lbl_800E0480
lbl_800E0334:
    cmpwi r26, 0x5
    bne lbl_800E038C
    lfs f0, lbl_80279ECC(r2)
    rlwinm r10, r27, 8, 16, 23
    lwz r0, 0xc(r31)
    rlwimi r10, r26, 16, 8, 15
    fmuls f1, f0, f31
    lwz r4, 0x8(r31)
    fmuls f0, f0, f30
    lwz r7, 0xc0(r31)
    mr r3, r28
    extsh r5, r30
    fctiwz f1, f1
    extsh r6, r29
    fctiwz f0, f0
    rlwimi r10, r0, 0, 24, 31
    stfd f1, 0x50(r1)
    stfd f0, 0x48(r1)
    lwz r8, 0x54(r1)
    lwz r9, 0x4c(r1)
    bl fn_800D9BD8
    b lbl_800E0440
lbl_800E038C:
    cmpwi r27, 0x0
    beq lbl_800E03F4
    lfs f0, lbl_80279ECC(r2)
    lis r3, lbl_80211A38@ha
    addi r3, r3, lbl_80211A38@l
    slwi r0, r27, 2
    fmuls f1, f0, f31
    add r3, r3, r0
    fmuls f0, f0, f30
    lwz r5, -0x4(r3)
    lwz r4, 0x8(r31)
    mr r3, r28
    fctiwz f1, f1
    rlwinm r0, r5, 8, 16, 23
    fctiwz f0, f0
    clrlwi r8, r5, 24
    oris r0, r0, 0x5
    lwz r7, 0xc0(r31)
    stfd f1, 0x50(r1)
    extsh r5, r30
    extsh r6, r29
    or r10, r0, r8
    stfd f0, 0x48(r1)
    lwz r8, 0x54(r1)
    lwz r9, 0x4c(r1)
    bl fn_800D9BD8
lbl_800E03F4:
    lfs f0, lbl_80279ECC(r2)
    rlwinm r10, r27, 8, 16, 23
    lwz r0, 0xc(r31)
    rlwimi r10, r26, 16, 8, 15
    fmuls f1, f0, f31
    lwz r4, 0x8(r31)
    fmuls f0, f0, f30
    lwz r7, 0xc0(r31)
    mr r3, r28
    extsh r5, r30
    fctiwz f1, f1
    extsh r6, r29
    fctiwz f0, f0
    rlwimi r10, r0, 0, 24, 31
    stfd f1, 0x50(r1)
    stfd f0, 0x48(r1)
    lwz r8, 0x54(r1)
    lwz r9, 0x4c(r1)
    bl fn_800D9BD8
lbl_800E0440:
    lfs f0, lbl_80279F28(r2)
    mr r3, r28
    lwz r4, 0x8(r31)
    extsh r5, r30
    fmuls f1, f0, f31
    lwz r7, 0xc0(r31)
    fmuls f0, f0, f30
    extsh r6, r29
    lis r10, 0x4
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x50(r1)
    stfd f0, 0x48(r1)
    lwz r8, 0x54(r1)
    lwz r9, 0x4c(r1)
    bl fn_800D9BD8
lbl_800E0480:
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    psq_l f30, 0x98(r1), 0, 0
    lfd f30, 0x90(r1)
    psq_l f29, 0x88(r1), 0, 0
    lfd f29, 0x80(r1)
    psq_l f28, 0x78(r1), 0, 0
    lfd f28, 0x70(r1)
    lmw r26, 0x58(r1)
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_800E04B4() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stfd f31, 0x60(r1)
    psq_st f31, 0x68(r1), 0, 0
    stfd f30, 0x50(r1)
    psq_st f30, 0x58(r1), 0, 0
    stw r31, 0x4c(r1)
    stw r30, 0x48(r1)
    lwz r31, 0x0(r3)
    lis r4, 0x4330
    stw r4, 0x8(r1)
    lwz r3, 0x98(r31)
    lwz r0, 0x9c(r31)
    xoris r5, r3, 0x8000
    stw r4, 0x10(r1)
    xoris r3, r0, 0x8000
    lwz r6, 0x10(r31)
    stw r5, 0xc(r1)
    lfd f4, lbl_80279E60(r2)
    clrlwi. r0, r6, 31
    stw r3, 0x14(r1)
    lfd f0, 0x8(r1)
    lfd f2, 0x10(r1)
    fsubs f0, f0, f4
    lfs f3, lbl_80279EA0(r2)
    fsubs f2, f2, f4
    lfs f1, lbl_80279F2C(r2)
    lwz r30, 0xec(r31)
    fdivs f31, f0, f3
    lfs f0, lbl_80279E44(r2)
    fdivs f30, f2, f3
    fmuls f1, f1, f31
    fmuls f4, f0, f30
    beq lbl_800E0544
    fneg f1, f1
lbl_800E0544:
    rlwinm. r0, r6, 0, 30, 30
    beq lbl_800E0550
    fneg f4, f4
lbl_800E0550:
    lfs f0, lbl_80279E34(r2)
    fcmpo cr0, f1, f0
    bge lbl_800E0614
    lfs f3, 0x3c(r31)
    fctiwz f1, f1
    lfs f2, 0x40(r31)
    fctiwz f0, f4
    fctiwz f3, f3
    lwz r4, 0x8(r31)
    fctiwz f2, f2
    stfd f1, 0x18(r1)
    li r3, 0x88
    lwz r7, 0xc0(r31)
    stfd f3, 0x10(r1)
    li r10, 0x0
    lwz r8, 0x1c(r1)
    stfd f2, 0x8(r1)
    lwz r5, 0x14(r1)
    stfd f0, 0x20(r1)
    lwz r6, 0xc(r1)
    lwz r9, 0x24(r1)
    bl fn_800D9BD8
    lfs f1, lbl_80279F30(r2)
    rlwinm r0, r30, 8, 16, 23
    lfs f0, lbl_80279F34(r2)
    clrlwi r3, r30, 24
    fmuls f1, f1, f31
    lfs f3, 0x3c(r31)
    fmuls f0, f0, f30
    lfs f2, 0x40(r31)
    fctiwz f3, f3
    oris r0, r0, 0x2
    fctiwz f2, f2
    lwz r4, 0x8(r31)
    fctiwz f1, f1
    stfd f3, 0x28(r1)
    fctiwz f0, f0
    lwz r7, 0xc0(r31)
    stfd f2, 0x30(r1)
    or r10, r0, r3
    lwz r5, 0x2c(r1)
    li r3, 0x88
    stfd f1, 0x38(r1)
    lwz r6, 0x34(r1)
    stfd f0, 0x40(r1)
    lwz r8, 0x3c(r1)
    lwz r9, 0x44(r1)
    bl fn_800D9BD8
    b lbl_800E06C8
lbl_800E0614:
    lfs f3, 0x3c(r31)
    fctiwz f1, f1
    lfs f2, 0x40(r31)
    fctiwz f0, f4
    fctiwz f3, f3
    lwz r4, 0x8(r31)
    fctiwz f2, f2
    stfd f1, 0x30(r1)
    li r3, 0x88
    lwz r7, 0xc0(r31)
    stfd f3, 0x40(r1)
    li r10, 0x0
    lwz r8, 0x34(r1)
    stfd f2, 0x38(r1)
    lwz r5, 0x44(r1)
    stfd f0, 0x28(r1)
    lwz r6, 0x3c(r1)
    lwz r9, 0x2c(r1)
    bl fn_800D9BD8
    lfs f1, lbl_80279F30(r2)
    rlwinm r0, r30, 8, 16, 23
    lfs f0, lbl_80279F34(r2)
    clrlwi r3, r30, 24
    fmuls f1, f1, f31
    lfs f3, 0x3c(r31)
    fmuls f0, f0, f30
    lfs f2, 0x40(r31)
    fctiwz f3, f3
    oris r0, r0, 0x2
    fctiwz f2, f2
    lwz r4, 0x8(r31)
    fctiwz f1, f1
    stfd f3, 0x20(r1)
    fctiwz f0, f0
    lwz r7, 0xc0(r31)
    stfd f2, 0x18(r1)
    or r10, r0, r3
    lwz r5, 0x24(r1)
    li r3, 0x88
    stfd f1, 0x10(r1)
    lwz r6, 0x1c(r1)
    stfd f0, 0x8(r1)
    lwz r8, 0x14(r1)
    lwz r9, 0xc(r1)
    bl fn_800D9BD8
lbl_800E06C8:
    psq_l f31, 0x68(r1), 0, 0
    lfd f31, 0x60(r1)
    psq_l f30, 0x58(r1), 0, 0
    lfd f30, 0x50(r1)
    lwz r31, 0x4c(r1)
    lwz r0, 0x74(r1)
    lwz r30, 0x48(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void fn_800E06F0() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lfd f4, lbl_80279E60(r2)
    stw r0, 0x34(r1)
    lfs f2, lbl_80279EA0(r2)
    lwz r5, 0x0(r3)
    lis r3, 0x4330
    stw r3, 0x8(r1)
    lwz r4, 0x98(r5)
    lwz r0, 0x9c(r5)
    xoris r4, r4, 0x8000
    stw r3, 0x10(r1)
    xoris r0, r0, 0x8000
    lwz r6, 0xf0(r5)
    stw r4, 0xc(r1)
    lwz r4, 0xec(r5)
    lfd f0, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f3, f0, f4
    lfs f0, lbl_80279E34(r2)
    lfd f1, 0x10(r1)
    fdivs f3, f3, f2
    fsubs f1, f1, f4
    fcmpu cr0, f0, f3
    fdivs f2, f1, f2
    beq lbl_800E08A4
    fcmpu cr0, f0, f2
    beq lbl_800E08A4
    cmplwi r4, 0x0
    bne lbl_800E07C8
    lfs f1, lbl_80279E50(r2)
    li r3, 0x85
    lfs f0, lbl_80279F38(r2)
    lis r10, 0x3
    fmuls f1, f1, f3
    lfs f3, 0x3c(r5)
    fmuls f0, f0, f2
    lfs f2, 0x40(r5)
    fctiwz f3, f3
    lwz r4, 0x8(r5)
    fctiwz f2, f2
    lwz r7, 0xc0(r5)
    fctiwz f1, f1
    stfd f3, 0x10(r1)
    fctiwz f0, f0
    stfd f2, 0x8(r1)
    lwz r5, 0x14(r1)
    stfd f1, 0x18(r1)
    lwz r6, 0xc(r1)
    stfd f0, 0x20(r1)
    lwz r8, 0x1c(r1)
    lwz r9, 0x24(r1)
    bl fn_800D9BD8
    b lbl_800E08A4
lbl_800E07C8:
    subi r0, r4, 0x1
    li r3, 0x1
    slw r0, r3, r0
    and. r0, r6, r0
    beq lbl_800E0848
    lfs f1, lbl_80279E50(r2)
    rlwinm r0, r4, 8, 16, 23
    lfs f0, lbl_80279F38(r2)
    clrlwi r3, r4, 24
    fmuls f1, f1, f3
    lfs f3, 0x3c(r5)
    fmuls f0, f0, f2
    lfs f2, 0x40(r5)
    fctiwz f3, f3
    oris r0, r0, 0x3
    fctiwz f2, f2
    lwz r4, 0x8(r5)
    fctiwz f1, f1
    stfd f3, 0x20(r1)
    fctiwz f0, f0
    lwz r7, 0xc0(r5)
    stfd f2, 0x18(r1)
    or r10, r0, r3
    lwz r5, 0x24(r1)
    li r3, 0x85
    stfd f1, 0x10(r1)
    lwz r6, 0x1c(r1)
    stfd f0, 0x8(r1)
    lwz r8, 0x14(r1)
    lwz r9, 0xc(r1)
    bl fn_800D9BD8
    b lbl_800E08A4
lbl_800E0848:
    lfs f1, lbl_80279E50(r2)
    li r3, 0x85
    lfs f0, lbl_80279F38(r2)
    lis r10, 0xb
    fmuls f1, f1, f3
    lfs f3, 0x3c(r5)
    fmuls f0, f0, f2
    lfs f2, 0x40(r5)
    fctiwz f3, f3
    lwz r4, 0x8(r5)
    fctiwz f2, f2
    lwz r7, 0xc0(r5)
    fctiwz f1, f1
    stfd f3, 0x20(r1)
    fctiwz f0, f0
    stfd f2, 0x18(r1)
    lwz r5, 0x24(r1)
    stfd f1, 0x10(r1)
    lwz r6, 0x1c(r1)
    stfd f0, 0x8(r1)
    lwz r8, 0x14(r1)
    lwz r9, 0xc(r1)
    bl fn_800D9BD8
lbl_800E08A4:
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800E08B4() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    lwz r10, 0x0(r3)
    lwz r3, lbl_80277310(r13)
    lwz r4, 0xec(r10)
    mulli r0, r4, 0x30
    add r11, r3, r0
    lwz r0, 0xc(r11)
    cmplwi r0, 0x1
    bne lbl_800E0938
    lwz r3, 0x10(r11)
    li r0, 0x0
    stw r3, 0x8(r1)
    lhz r3, 0x8(r11)
    stw r3, 0xc(r1)
    stw r0, 0x10(r1)
    lfs f1, 0x3c(r10)
    lfs f0, 0x40(r10)
    fctiwz f1, f1
    lwz r3, 0x0(r11)
    fctiwz f0, f0
    lwz r6, 0x24(r11)
    lwz r7, 0x28(r11)
    stfd f1, 0x18(r1)
    lwz r8, 0x98(r10)
    stfd f0, 0x20(r1)
    lwz r4, 0x1c(r1)
    lwz r5, 0x24(r1)
    lwz r9, 0x9c(r10)
    lwz r10, 0xc0(r10)
    bl fn_800DD7F8
    b lbl_800E0AA8
lbl_800E0938:
    cmplwi r0, 0x10
    bne lbl_800E09A0
    lwz r3, 0xc0(r10)
    li r0, 0x0
    stw r3, 0x8(r1)
    lwz r3, 0x10(r11)
    stw r3, 0xc(r1)
    lhz r3, 0x8(r11)
    stw r3, 0x10(r1)
    stw r0, 0x14(r1)
    lfs f1, 0x3c(r10)
    lfs f0, 0x40(r10)
    fctiwz f1, f1
    lwz r3, 0x0(r11)
    fctiwz f0, f0
    lwz r4, 0x8(r10)
    lwz r7, 0x24(r11)
    stfd f1, 0x20(r1)
    lwz r8, 0x28(r11)
    stfd f0, 0x18(r1)
    lwz r5, 0x24(r1)
    lwz r6, 0x1c(r1)
    lwz r9, 0x98(r10)
    lwz r10, 0x9c(r10)
    bl fn_800DD6C4
    b lbl_800E0AA8
lbl_800E09A0:
    cmplwi r0, 0x4
    bne lbl_800E0A04
    lwz r3, 0x10(r11)
    li r0, 0x0
    stw r3, 0x8(r1)
    lhz r3, 0x8(r11)
    stw r3, 0xc(r1)
    stw r0, 0x10(r1)
    stw r4, 0x14(r1)
    lfs f1, 0x3c(r10)
    lfs f0, 0x40(r10)
    fctiwz f1, f1
    lwz r3, 0x0(r11)
    fctiwz f0, f0
    lwz r6, 0x24(r11)
    lwz r7, 0x28(r11)
    stfd f1, 0x20(r1)
    lwz r8, 0x98(r10)
    stfd f0, 0x18(r1)
    lwz r4, 0x24(r1)
    lwz r5, 0x1c(r1)
    lwz r9, 0x9c(r10)
    lwz r10, 0xc0(r10)
    bl fn_800DD49C
    b lbl_800E0AA8
lbl_800E0A04:
    cmplwi r0, 0x8
    bne lbl_800E0A54
    li r0, 0x800
    stw r0, 0x8(r1)
    lfs f1, 0x3c(r10)
    lfs f0, 0x40(r10)
    fctiwz f1, f1
    lwz r3, 0x0(r11)
    fctiwz f0, f0
    lwz r6, 0x24(r11)
    lwz r7, 0x28(r11)
    stfd f1, 0x20(r1)
    lwz r8, 0xc0(r10)
    stfd f0, 0x18(r1)
    lwz r4, 0x24(r1)
    lwz r5, 0x1c(r1)
    lwz r9, 0x10(r11)
    lhz r10, 0x8(r11)
    bl fn_800DD254
    b lbl_800E0AA8
lbl_800E0A54:
    cmplwi r0, 0x20
    bne lbl_800E0AA8
    lhz r3, 0x8(r11)
    li r0, 0x800
    stw r3, 0x8(r1)
    stw r0, 0xc(r1)
    lfs f1, 0x3c(r10)
    lfs f0, 0x40(r10)
    fctiwz f1, f1
    lwz r3, 0x0(r11)
    fctiwz f0, f0
    lwz r4, 0x8(r10)
    lwz r7, 0x24(r11)
    stfd f1, 0x20(r1)
    lwz r8, 0x28(r11)
    stfd f0, 0x18(r1)
    lwz r5, 0x24(r1)
    lwz r6, 0x1c(r1)
    lwz r9, 0xc0(r10)
    lwz r10, 0x10(r11)
    bl fn_800DD000
lbl_800E0AA8:
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800E0AB8() {
    nofralloc
    lwz r3, 0x0(r3)
    lwz r4, lbl_80277310(r13)
    lwz r0, 0xec(r3)
    mulli r0, r0, 0x30
    add r4, r4, r0
    lwz r0, 0x4(r4)
    cmpwi r0, 0x0
    bnelr
    lis r3, lbl_802231E8@ha
    li r0, 0x1
    addi r3, r3, lbl_802231E8@l
    lwz r3, 0x20(r3)
    stw r3, 0x10(r4)
    stw r0, 0xc(r4)
    blr
}

asm void fn_800E0AF4() {
    nofralloc
    blr
}

asm void fn_800E0AF8() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stmw r27, 0x3c(r1)
    lwz r27, 0x0(r3)
    lwz r31, 0x0(r4)
    lwz r30, 0x4(r27)
    srwi r29, r30, 24
    extrwi r28, r30, 8, 8
    mr r3, r29
    bl get_texture_by_id
    lfs f1, 0x4(r31)
    lis r4, 0x4330
    lfs f0, lbl_80279E3C(r2)
    slwi r5, r28, 2
    addi r5, r5, 0x4
    rlwinm r8, r30, 8, 16, 23
    fsubs f0, f1, f0
    lfs f4, lbl_80279F3C(r2)
    lwzx r5, r3, r5
    rlwimi r8, r28, 16, 8, 15
    stw r4, 0x20(r1)
    mr r7, r29
    fdivs f0, f0, f4
    lwz r3, 0xc(r5)
    lwz r0, 0x10(r5)
    addi r5, r1, 0x8
    stw r4, 0x28(r1)
    addi r4, r1, 0x10
    stfs f0, 0x10(r1)
    li r9, 0x0
    lfd f6, lbl_80279E98(r2)
    li r10, 0x200
    stw r3, 0x24(r1)
    lfd f2, lbl_80279F48(r2)
    lfd f0, 0x20(r1)
    stw r0, 0x2c(r1)
    fsubs f0, f0, f6
    lfs f3, 0x8(r31)
    lfd f5, 0x28(r1)
    lfs f1, lbl_80279F40(r2)
    fdiv f0, f0, f2
    fsubs f3, f3, f1
    fsubs f5, f5, f6
    frsp f1, f0
    fdiv f0, f5, f2
    fneg f2, f3
    frsp f0, f0
    fdivs f2, f2, f4
    stfs f2, 0x14(r1)
    lfs f2, 0xc(r31)
    stfs f2, 0x18(r1)
    stfs f1, 0x8(r1)
    stfs f0, 0xc(r1)
    lwz r3, 0x0(r31)
    lwz r0, 0xc(r27)
    ori r3, r3, 0x1
    lwz r6, 0xc0(r27)
    lfs f1, 0x4c(r31)
    clrlwi r3, r3, 16
    lfs f2, 0x50(r31)
    rlwimi r8, r0, 0, 24, 31
    lfs f3, 0x54(r31)
    bl fn_8007EA0C
    lmw r27, 0x3c(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800E0C0C() {
    nofralloc
    blr
}

asm void fn_800E0C10() {
    nofralloc
    lwz r0, 0x98(r3)
    li r4, 0xf
    cmplwi r0, 0x29
    bgt lbl_800E135C
    lis r6, jumptable_80211B70@ha
    slwi r5, r0, 2
    addi r6, r6, jumptable_80211B70@l
    lwzx r5, r6, r5
    mtctr r5
    bctr
    lwz r6, 0x9c(r3)
    cmpwi r6, 0x8
    beq lbl_800E0C50
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x8
    bne lbl_800E0C6C
lbl_800E0C50:
    cmpwi r6, 0x7
    beq lbl_800E0C64
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x7
    bne lbl_800E0C6C
lbl_800E0C64:
    li r4, 0x0
    b lbl_800E135C
lbl_800E0C6C:
    cmpwi r6, 0x3
    beq lbl_800E0C80
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x3
    bne lbl_800E135C
lbl_800E0C80:
    cmpwi r6, 0x1c
    beq lbl_800E0C94
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x1c
    bne lbl_800E135C
lbl_800E0C94:
    li r4, 0x6
    b lbl_800E135C
    lwz r6, 0x9c(r3)
    cmpwi r6, 0x1
    beq lbl_800E0CB4
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x1
    bne lbl_800E135C
lbl_800E0CB4:
    cmpwi r6, 0x1c
    beq lbl_800E0CC8
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x1c
    bne lbl_800E135C
lbl_800E0CC8:
    li r4, 0x6
    b lbl_800E135C
    lwz r6, 0x9c(r3)
    cmpwi r6, 0xb
    beq lbl_800E0CE8
    lwz r5, 0xa0(r3)
    cmpwi r5, 0xb
    bne lbl_800E135C
lbl_800E0CE8:
    cmpwi r6, 0x19
    beq lbl_800E0CFC
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x19
    bne lbl_800E135C
lbl_800E0CFC:
    li r4, 0x3
    b lbl_800E135C
    lwz r6, 0x9c(r3)
    cmpwi r6, 0x8
    beq lbl_800E0D1C
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x8
    bne lbl_800E135C
lbl_800E0D1C:
    cmpwi r6, 0x1
    beq lbl_800E0D30
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x1
    bne lbl_800E135C
lbl_800E0D30:
    li r4, 0x0
    b lbl_800E135C
    lwz r6, 0x9c(r3)
    cmpwi r6, 0x1
    beq lbl_800E0D50
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x1
    bne lbl_800E135C
lbl_800E0D50:
    cmpwi r6, 0x7
    beq lbl_800E0D64
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x7
    bne lbl_800E135C
lbl_800E0D64:
    li r4, 0x0
    b lbl_800E135C
    lwz r6, 0x9c(r3)
    cmpwi r6, 0xa
    beq lbl_800E0D84
    lwz r5, 0xa0(r3)
    cmpwi r5, 0xa
    bne lbl_800E135C
lbl_800E0D84:
    cmpwi r6, 0x18
    beq lbl_800E0D98
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x18
    bne lbl_800E135C
lbl_800E0D98:
    li r4, 0x1
    b lbl_800E135C
    lwz r6, 0x9c(r3)
    cmpwi r6, 0x9
    beq lbl_800E0DB8
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x9
    bne lbl_800E135C
lbl_800E0DB8:
    cmpwi r6, 0x18
    beq lbl_800E0DCC
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x18
    bne lbl_800E135C
lbl_800E0DCC:
    li r4, 0x1
    b lbl_800E135C
    lwz r6, 0x9c(r3)
    cmpwi r6, 0x4
    beq lbl_800E0DEC
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x4
    bne lbl_800E135C
lbl_800E0DEC:
    cmpwi r6, 0x19
    beq lbl_800E0E00
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x19
    bne lbl_800E135C
lbl_800E0E00:
    li r4, 0x3
    b lbl_800E135C
    lwz r6, 0x9c(r3)
    cmpwi r6, 0x1b
    beq lbl_800E0E20
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x1b
    bne lbl_800E135C
lbl_800E0E20:
    cmpwi r6, 0x10
    beq lbl_800E0E34
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x10
    bne lbl_800E135C
lbl_800E0E34:
    li r4, 0x2
    b lbl_800E135C
    lwz r6, 0x9c(r3)
    cmpwi r6, 0x12
    beq lbl_800E0E54
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x12
    bne lbl_800E135C
lbl_800E0E54:
    cmpwi r6, 0x1a
    beq lbl_800E0E68
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x1a
    bne lbl_800E135C
lbl_800E0E68:
    li r4, 0x4
    b lbl_800E135C
    lwz r6, 0x9c(r3)
    cmpwi r6, 0x1b
    beq lbl_800E0E88
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x1b
    bne lbl_800E135C
lbl_800E0E88:
    cmpwi r6, 0xc
    beq lbl_800E0E9C
    lwz r5, 0xa0(r3)
    cmpwi r5, 0xc
    bne lbl_800E135C
lbl_800E0E9C:
    li r4, 0x2
    b lbl_800E135C
    lwz r6, 0x9c(r3)
    cmpwi r6, 0xe
    beq lbl_800E0EBC
    lwz r5, 0xa0(r3)
    cmpwi r5, 0xe
    bne lbl_800E135C
lbl_800E0EBC:
    cmpwi r6, 0x1a
    beq lbl_800E0ED0
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x1a
    bne lbl_800E135C
lbl_800E0ED0:
    li r4, 0x4
    b lbl_800E135C
    lwz r6, 0x9c(r3)
    cmpwi r6, 0x1d
    beq lbl_800E0EF0
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x1d
    bne lbl_800E0F0C
lbl_800E0EF0:
    cmpwi r6, 0x17
    beq lbl_800E0F04
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x17
    bne lbl_800E0F0C
lbl_800E0F04:
    li r4, 0x5
    b lbl_800E135C
lbl_800E0F0C:
    cmpwi r6, 0x1f
    beq lbl_800E0F20
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x1f
    bne lbl_800E135C
lbl_800E0F20:
    cmpwi r6, 0x27
    beq lbl_800E0F34
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x27
    bne lbl_800E135C
lbl_800E0F34:
    li r4, 0x7
    b lbl_800E135C
    lwz r6, 0x9c(r3)
    cmpwi r6, 0x1d
    beq lbl_800E0F54
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x1d
    bne lbl_800E135C
lbl_800E0F54:
    cmpwi r6, 0x13
    beq lbl_800E0F68
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x13
    bne lbl_800E135C
lbl_800E0F68:
    li r4, 0x5
    b lbl_800E135C
    lwz r6, 0x9c(r3)
    cmpwi r6, 0xa
    beq lbl_800E0F88
    lwz r5, 0xa0(r3)
    cmpwi r5, 0xa
    bne lbl_800E135C
lbl_800E0F88:
    cmpwi r6, 0x9
    beq lbl_800E0F9C
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x9
    bne lbl_800E135C
lbl_800E0F9C:
    li r4, 0x1
    b lbl_800E135C
    lwz r6, 0x9c(r3)
    cmpwi r6, 0xb
    beq lbl_800E0FBC
    lwz r5, 0xa0(r3)
    cmpwi r5, 0xb
    bne lbl_800E135C
lbl_800E0FBC:
    cmpwi r6, 0x4
    beq lbl_800E0FD0
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x4
    bne lbl_800E135C
lbl_800E0FD0:
    li r4, 0x3
    b lbl_800E135C
    lwz r6, 0x9c(r3)
    cmpwi r6, 0x12
    beq lbl_800E0FF0
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x12
    bne lbl_800E135C
lbl_800E0FF0:
    cmpwi r6, 0xe
    beq lbl_800E1004
    lwz r5, 0xa0(r3)
    cmpwi r5, 0xe
    bne lbl_800E135C
lbl_800E1004:
    li r4, 0x4
    b lbl_800E135C
    lwz r6, 0x9c(r3)
    cmpwi r6, 0xc
    beq lbl_800E1024
    lwz r5, 0xa0(r3)
    cmpwi r5, 0xc
    bne lbl_800E135C
lbl_800E1024:
    cmpwi r6, 0x10
    beq lbl_800E1038
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x10
    bne lbl_800E135C
lbl_800E1038:
    li r4, 0x2
    b lbl_800E135C
    lwz r6, 0x9c(r3)
    cmpwi r6, 0x1
    beq lbl_800E1058
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x1
    bne lbl_800E135C
lbl_800E1058:
    cmpwi r6, 0x3
    beq lbl_800E106C
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x3
    bne lbl_800E135C
lbl_800E106C:
    li r4, 0x6
    b lbl_800E135C
    lwz r6, 0x9c(r3)
    cmpwi r6, 0x13
    beq lbl_800E108C
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x13
    bne lbl_800E135C
lbl_800E108C:
    cmpwi r6, 0x17
    beq lbl_800E10A0
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x17
    bne lbl_800E135C
lbl_800E10A0:
    li r4, 0x5
    b lbl_800E135C
    lwz r6, 0x9c(r3)
    cmpwi r6, 0x13
    beq lbl_800E10C0
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x13
    bne lbl_800E135C
lbl_800E10C0:
    cmpwi r6, 0x27
    beq lbl_800E10D4
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x27
    bne lbl_800E135C
lbl_800E10D4:
    li r4, 0x7
    b lbl_800E135C
    lwz r6, 0x9c(r3)
    cmpwi r6, 0x21
    beq lbl_800E10F4
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x21
    bne lbl_800E1110
lbl_800E10F4:
    cmpwi r6, 0x23
    beq lbl_800E1108
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x23
    bne lbl_800E1110
lbl_800E1108:
    li r4, 0xb
    b lbl_800E135C
lbl_800E1110:
    cmpwi r6, 0x21
    beq lbl_800E1124
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x21
    bne lbl_800E1140
lbl_800E1124:
    cmpwi r6, 0x22
    beq lbl_800E1138
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x22
    bne lbl_800E1140
lbl_800E1138:
    li r4, 0xc
    b lbl_800E135C
lbl_800E1140:
    cmpwi r6, 0x22
    beq lbl_800E1154
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x22
    bne lbl_800E135C
lbl_800E1154:
    cmpwi r6, 0x23
    beq lbl_800E1168
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x23
    bne lbl_800E135C
lbl_800E1168:
    li r4, 0xd
    b lbl_800E135C
    lwz r6, 0x9c(r3)
    cmpwi r6, 0x20
    beq lbl_800E1188
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x20
    bne lbl_800E11A4
lbl_800E1188:
    cmpwi r6, 0x23
    beq lbl_800E119C
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x23
    bne lbl_800E11A4
lbl_800E119C:
    li r4, 0xb
    b lbl_800E135C
lbl_800E11A4:
    cmpwi r6, 0x20
    beq lbl_800E11B8
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x20
    bne lbl_800E11D4
lbl_800E11B8:
    cmpwi r6, 0x22
    beq lbl_800E11CC
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x22
    bne lbl_800E11D4
lbl_800E11CC:
    li r4, 0xc
    b lbl_800E135C
lbl_800E11D4:
    cmpwi r6, 0x23
    beq lbl_800E11E8
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x23
    bne lbl_800E135C
lbl_800E11E8:
    cmpwi r6, 0x22
    beq lbl_800E11FC
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x22
    bne lbl_800E135C
lbl_800E11FC:
    li r4, 0xe
    b lbl_800E135C
    lwz r6, 0x9c(r3)
    cmpwi r6, 0x21
    beq lbl_800E121C
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x21
    bne lbl_800E1238
lbl_800E121C:
    cmpwi r6, 0x20
    beq lbl_800E1230
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x20
    bne lbl_800E1238
lbl_800E1230:
    li r4, 0xc
    b lbl_800E135C
lbl_800E1238:
    cmpwi r6, 0x23
    beq lbl_800E124C
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x23
    bne lbl_800E1268
lbl_800E124C:
    cmpwi r6, 0x20
    beq lbl_800E1260
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x20
    bne lbl_800E1268
lbl_800E1260:
    li r4, 0xd
    b lbl_800E135C
lbl_800E1268:
    cmpwi r6, 0x23
    beq lbl_800E127C
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x23
    bne lbl_800E135C
lbl_800E127C:
    cmpwi r6, 0x21
    beq lbl_800E1290
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x21
    bne lbl_800E135C
lbl_800E1290:
    li r4, 0xe
    b lbl_800E135C
    lwz r6, 0x9c(r3)
    cmpwi r6, 0x20
    beq lbl_800E12B0
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x20
    bne lbl_800E12CC
lbl_800E12B0:
    cmpwi r6, 0x21
    beq lbl_800E12C4
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x21
    bne lbl_800E12CC
lbl_800E12C4:
    li r4, 0xb
    b lbl_800E135C
lbl_800E12CC:
    cmpwi r6, 0x22
    beq lbl_800E12E0
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x22
    bne lbl_800E12FC
lbl_800E12E0:
    cmpwi r6, 0x20
    beq lbl_800E12F4
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x20
    bne lbl_800E12FC
lbl_800E12F4:
    li r4, 0xd
    b lbl_800E135C
lbl_800E12FC:
    cmpwi r6, 0x22
    beq lbl_800E1310
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x22
    bne lbl_800E135C
lbl_800E1310:
    cmpwi r6, 0x21
    beq lbl_800E1324
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x21
    bne lbl_800E135C
lbl_800E1324:
    li r4, 0xe
    b lbl_800E135C
    lwz r6, 0x9c(r3)
    cmpwi r6, 0x13
    beq lbl_800E1344
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x13
    bne lbl_800E135C
lbl_800E1344:
    cmpwi r6, 0x1f
    beq lbl_800E1358
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x1f
    bne lbl_800E135C
lbl_800E1358:
    li r4, 0x7
lbl_800E135C:
    cmpwi r4, 0xf
    bne lbl_800E1430
    cmpwi r0, 0x12
    beq lbl_800E1384
    lwz r5, 0x9c(r3)
    cmpwi r5, 0x12
    beq lbl_800E1384
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x12
    bne lbl_800E13A8
lbl_800E1384:
    cmpwi r0, 0x4
    beq lbl_800E13A4
    lwz r5, 0x9c(r3)
    cmpwi r5, 0x4
    beq lbl_800E13A4
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x4
    bne lbl_800E13A8
lbl_800E13A4:
    li r4, 0x8
lbl_800E13A8:
    cmpwi r0, 0xe
    beq lbl_800E13C8
    lwz r5, 0x9c(r3)
    cmpwi r5, 0xe
    beq lbl_800E13C8
    lwz r5, 0xa0(r3)
    cmpwi r5, 0xe
    bne lbl_800E13EC
lbl_800E13C8:
    cmpwi r0, 0x10
    beq lbl_800E13E8
    lwz r5, 0x9c(r3)
    cmpwi r5, 0x10
    beq lbl_800E13E8
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x10
    bne lbl_800E13EC
lbl_800E13E8:
    li r4, 0x9
lbl_800E13EC:
    cmpwi r0, 0x1a
    beq lbl_800E140C
    lwz r5, 0x9c(r3)
    cmpwi r5, 0x1a
    beq lbl_800E140C
    lwz r5, 0xa0(r3)
    cmpwi r5, 0x1a
    bne lbl_800E1430
lbl_800E140C:
    cmpwi r0, 0xa
    beq lbl_800E142C
    lwz r0, 0x9c(r3)
    cmpwi r0, 0xa
    beq lbl_800E142C
    lwz r0, 0xa0(r3)
    cmpwi r0, 0xa
    bne lbl_800E1430
lbl_800E142C:
    li r4, 0xa
lbl_800E1430:
    mr r3, r4
    blr
}

asm void fn_800E1438() {
    nofralloc
    blr
}

asm void fn_800E143C() {
    nofralloc
    lis r4, lbl_802431D0@ha
    addi r6, r4, lbl_802431D0@l
    lwz r4, 0x0(r6)
    cmpwi r4, 0x0
    bltlr
    cmpwi r4, 0xf
    opword 0x40810008 /* ble +8: MWCC lo juntaría con el blr */
    blr
lbl_800E145C:
    mulli r0, r3, 0xc
    subi r5, r4, 0x1
    slwi r4, r3, 1
    stw r5, 0x0(r6)
    add r7, r6, r4
    add r8, r6, r0
    b lbl_800E14B4
lbl_800E1478:
    addi r0, r3, 0x1
    lha r5, 0x6(r7)
    mulli r4, r0, 0xc
    addi r3, r3, 0x1
    sth r5, 0x4(r7)
    addi r7, r7, 0x2
    addi r4, r4, 0x24
    add r4, r6, r4
    lfs f0, 0x0(r4)
    stfs f0, 0x24(r8)
    lfs f0, 0x4(r4)
    stfs f0, 0x28(r8)
    lfs f0, 0x8(r4)
    stfs f0, 0x2c(r8)
    addi r8, r8, 0xc
lbl_800E14B4:
    lwz r0, 0x0(r6)
    cmpw r3, r0
    blt lbl_800E1478
    mulli r4, r3, 0xc
    slwi r0, r3, 1
    li r5, 0x0
    lfs f0, lbl_80279F50(r2)
    add r3, r6, r0
    addi r4, r4, 0x24
    sth r5, 0x4(r3)
    add r4, r6, r4
    stfs f0, 0x0(r4)
    stfs f0, 0x4(r4)
    stfs f0, 0x8(r4)
    blr
}

asm void fn_800E14F0() {
    nofralloc
    cmpwi r3, 0x0
    lis r5, lbl_802431D0@ha
    addi r5, r5, lbl_802431D0@l
    bltlr
    cmpwi r3, 0xf
    opword 0x40810008 /* ble +8: MWCC lo juntaría con el blr */
    blr
lbl_800E150C:
    slwi r0, r3, 1
    add r3, r5, r0
    sth r4, 0x4(r3)
    blr
}

asm void fn_800E151C() {
    nofralloc
    cmpwi r3, 0x0
    lis r5, lbl_802431D0@ha
    addi r0, r5, lbl_802431D0@l
    bltlr
    cmpwi r3, 0xf
    opword 0x40810008 /* ble +8: MWCC lo juntaría con el blr */
    blr
lbl_800E1538:
    mulli r3, r3, 0xc
    lfs f0, 0x0(r4)
    addi r3, r3, 0x24
    add r3, r0, r3
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r4)
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r4)
    stfs f0, 0x8(r3)
    blr
}

asm void fn_800E1560() {
    nofralloc
    lis r4, lbl_802431D0@ha
    stw r3, lbl_802431D0@l(r4)
    blr
}

asm void fn_800E156C() {
    nofralloc
    li r3, 0x0
    lis r4, lbl_802431D0@ha
    stwu r3, lbl_802431D0@l(r4)
    li r0, 0x3
    lfs f0, lbl_80279F50(r2)
    mr r5, r4
    mtctr r0
lbl_800E1588:
    sth r3, 0x4(r4)
    stfs f0, 0x24(r5)
    stfs f0, 0x28(r5)
    stfs f0, 0x2c(r5)
    sth r3, 0x6(r4)
    stfs f0, 0x30(r5)
    stfs f0, 0x34(r5)
    stfs f0, 0x38(r5)
    sth r3, 0x8(r4)
    stfs f0, 0x3c(r5)
    stfs f0, 0x40(r5)
    stfs f0, 0x44(r5)
    sth r3, 0xa(r4)
    stfs f0, 0x48(r5)
    stfs f0, 0x4c(r5)
    stfs f0, 0x50(r5)
    sth r3, 0xc(r4)
    addi r4, r4, 0xa
    stfs f0, 0x54(r5)
    stfs f0, 0x58(r5)
    stfs f0, 0x5c(r5)
    addi r5, r5, 0x3c
    bdnz lbl_800E1588
    blr
}

asm void fn_800E15E8() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stfd f31, 0xa0(r1)
    psq_st f31, 0xa8(r1), 0, 0
    stfd f30, 0x90(r1)
    psq_st f30, 0x98(r1), 0, 0
    stmw r27, 0x7c(r1)
    lwz r6, 0xec(r3)
    addi r31, r1, 0x8
    lwz r3, 0xf0(r3)
    mr r5, r31
    mulli r0, r6, 0xf4
    li r28, 0x0
    cmpw r6, r3
    addi r3, r3, 0x1
    add r4, r4, r0
    subf r3, r6, r3
    bgt lbl_800E16AC
    srwi. r0, r3, 3
    mtctr r0
    beq lbl_800E1694
lbl_800E1640:
    stw r4, 0x0(r5)
    addi r4, r4, 0xf4
    addi r28, r28, 0x8
    stw r4, 0x4(r5)
    addi r4, r4, 0xf4
    stw r4, 0x8(r5)
    addi r4, r4, 0xf4
    stw r4, 0xc(r5)
    addi r4, r4, 0xf4
    stw r4, 0x10(r5)
    addi r4, r4, 0xf4
    stw r4, 0x14(r5)
    addi r4, r4, 0xf4
    stw r4, 0x18(r5)
    addi r4, r4, 0xf4
    stw r4, 0x1c(r5)
    addi r4, r4, 0xf4
    addi r5, r5, 0x20
    bdnz lbl_800E1640
    andi. r3, r3, 0x7
    beq lbl_800E16AC
lbl_800E1694:
    mtctr r3
lbl_800E1698:
    stw r4, 0x0(r5)
    addi r4, r4, 0xf4
    addi r5, r5, 0x4
    addi r28, r28, 0x1
    bdnz lbl_800E1698
lbl_800E16AC:
    mr r6, r31
    subi r3, r28, 0x1
    li r8, 0x0
    b lbl_800E1718
lbl_800E16BC:
    addi r10, r8, 0x1
    addi r5, r1, 0x8
    slwi r4, r10, 2
    lwz r9, 0x0(r6)
    subf r0, r10, r28
    add r5, r5, r4
    mtctr r0
    cmpw r10, r28
    bge lbl_800E1710
lbl_800E16E0:
    lwz r7, 0x0(r5)
    lwz r4, 0xec(r9)
    lwz r0, 0xec(r7)
    cmpw r4, r0
    ble lbl_800E1704
    lwz r0, 0x0(r6)
    stw r7, 0x0(r6)
    stw r0, 0x0(r5)
    lwz r9, 0x0(r6)
lbl_800E1704:
    addi r5, r5, 0x4
    addi r10, r10, 0x1
    bdnz lbl_800E16E0
lbl_800E1710:
    addi r6, r6, 0x4
    addi r8, r8, 0x1
lbl_800E1718:
    cmpw r8, r3
    blt lbl_800E16BC
    li r30, 0x0
    b lbl_800E184C
lbl_800E1728:
    lwz r29, 0x0(r31)
    lwz r0, 0x4(r29)
    lwz r27, 0xf0(r29)
    cmpwi r0, -0x1
    beq lbl_800E1844
    lwz r4, 0x98(r29)
    lis r3, 0x4330
    lwz r0, 0x9c(r29)
    cmpwi r27, -0x1
    xoris r4, r4, 0x8000
    stw r3, 0x58(r1)
    xoris r0, r0, 0x8000
    lfd f3, lbl_80279F68(r2)
    stw r4, 0x5c(r1)
    lfs f1, lbl_80279F58(r2)
    lfd f0, 0x58(r1)
    stw r0, 0x64(r1)
    fsubs f2, f0, f3
    stw r3, 0x60(r1)
    lfd f0, 0x60(r1)
    fdivs f31, f2, f1
    fsubs f0, f0, f3
    fdivs f30, f0, f1
    beq lbl_800E1828
    fmr f1, f31
    lfs f3, 0x64(r29)
    fmr f2, f30
    mr r3, r29
    bl fn_800D9648
    lis r3, lbl_802231E8@ha
    lwz r6, 0x4(r29)
    slwi r5, r27, 2
    li r4, 0x1
    addi r3, r3, lbl_802231E8@l
    clrlwi r0, r6, 16
    add r5, r3, r5
    srwi r3, r6, 24
    lwz r5, 0x108(r5)
    slw r0, r4, r0
    and. r0, r5, r0
    beq lbl_800E1844
    lfs f1, lbl_80279F5C(r2)
    lis r10, 0x3
    lfs f0, lbl_80279F60(r2)
    fmuls f1, f1, f31
    lfs f3, 0x3c(r29)
    fmuls f0, f0, f30
    lfs f2, 0x40(r29)
    fctiwz f3, f3
    lwz r4, 0x8(r29)
    fctiwz f2, f2
    lwz r7, 0xc0(r29)
    fctiwz f1, f1
    stfd f3, 0x60(r1)
    fctiwz f0, f0
    stfd f2, 0x58(r1)
    lwz r5, 0x64(r1)
    stfd f1, 0x68(r1)
    lwz r6, 0x5c(r1)
    stfd f0, 0x70(r1)
    lwz r8, 0x6c(r1)
    lwz r9, 0x74(r1)
    bl fn_800D9BD8
    b lbl_800E1844
lbl_800E1828:
    rlwinm. r0, r27, 0, 30, 30
    beq lbl_800E1844
    fmr f1, f31
    lfs f3, 0x64(r29)
    fmr f2, f30
    mr r3, r29
    bl fn_800D9648
lbl_800E1844:
    addi r31, r31, 0x4
    addi r30, r30, 0x1
lbl_800E184C:
    cmpw r30, r28
    blt lbl_800E1728
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    psq_l f30, 0x98(r1), 0, 0
    lfd f30, 0x90(r1)
    lmw r27, 0x7c(r1)
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_800E1878() {
    nofralloc
    stwu r1, -0x240(r1)
    mflr r0
    stw r0, 0x244(r1)
    stfd f31, 0x230(r1)
    psq_st f31, 0x238(r1), 0, 0
    stfd f30, 0x220(r1)
    psq_st f30, 0x228(r1), 0, 0
    stfd f29, 0x210(r1)
    psq_st f29, 0x218(r1), 0, 0
    stfd f28, 0x200(r1)
    psq_st f28, 0x208(r1), 0, 0
    stfd f27, 0x1f0(r1)
    psq_st f27, 0x1f8(r1), 0, 0
    stfd f26, 0x1e0(r1)
    psq_st f26, 0x1e8(r1), 0, 0
    stmw r20, 0x1b0(r1)
    lwz r5, lbl_80277318(r13)
    mr r22, r3
    lwz r20, 0xec(r3)
    mr r21, r4
    cmplwi r5, 0x0
    lwz r24, 0xf0(r3)
    beq lbl_800E1F70
    lwz r0, 0x4(r22)
    mulli r0, r0, 0x7c
    add r25, r5, r0
    stfs f1, 0x20(r25)
    lfs f0, 0x3c(r22)
    stfs f0, 0x3c(r25)
    lfs f0, 0x40(r22)
    stfs f0, 0x40(r25)
    lwz r3, 0x4(r22)
    bl fn_800E1FB4
    mulli r0, r20, 0xf4
    addi r3, r24, 0x1
    cmpw r20, r24
    lfs f3, lbl_80279F70(r2)
    lfs f2, lbl_80279F74(r2)
    subf r3, r20, r3
    add r21, r21, r0
    lfs f0, lbl_80279F78(r2)
    mr r6, r21
    bgt lbl_800E1A84
    srwi. r0, r3, 1
    mtctr r0
    beq lbl_800E1A10
lbl_800E1930:
    lfs f1, 0x64(r6)
    lwz r5, lbl_8027703C(r13)
    fmuls f1, f2, f1
    lwz r7, 0xa0(r6)
    fctiwz f1, f1
    stfd f1, 0x160(r1)
    lwz r4, 0x164(r1)
    addi r0, r4, 0x2
    srawi r4, r0, 2
    addi r0, r4, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r5, r0
    fmuls f1, f3, f1
    stfs f1, 0x18(r7)
    lfs f1, 0x64(r6)
    lwz r5, lbl_8027703C(r13)
    fmuls f1, f2, f1
    fctiwz f1, f1
    stfd f1, 0x168(r1)
    lwz r4, 0x16c(r1)
    addi r0, r4, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f1, r5, r0
    fmuls f1, f3, f1
    stfs f1, 0x1c(r7)
    stfs f0, 0x20(r7)
    lfs f1, 0x158(r6)
    lwz r5, lbl_8027703C(r13)
    fmuls f1, f2, f1
    lwz r7, 0x194(r6)
    fctiwz f1, f1
    stfd f1, 0x160(r1)
    lwz r4, 0x164(r1)
    addi r0, r4, 0x2
    srawi r4, r0, 2
    addi r0, r4, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r5, r0
    fmuls f1, f3, f1
    stfs f1, 0x18(r7)
    lfs f1, 0x158(r6)
    addi r6, r6, 0x1e8
    lwz r5, lbl_8027703C(r13)
    fmuls f1, f2, f1
    fctiwz f1, f1
    stfd f1, 0x168(r1)
    lwz r4, 0x16c(r1)
    addi r0, r4, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f1, r5, r0
    fmuls f1, f3, f1
    stfs f1, 0x1c(r7)
    stfs f0, 0x20(r7)
    bdnz lbl_800E1930
    andi. r3, r3, 0x1
    beq lbl_800E1A84
lbl_800E1A10:
    mtctr r3
lbl_800E1A14:
    lfs f1, 0x64(r6)
    lwz r5, lbl_8027703C(r13)
    fmuls f1, f2, f1
    lwz r7, 0xa0(r6)
    fctiwz f1, f1
    stfd f1, 0x160(r1)
    lwz r4, 0x164(r1)
    addi r0, r4, 0x2
    srawi r4, r0, 2
    addi r0, r4, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r5, r0
    fmuls f1, f3, f1
    stfs f1, 0x18(r7)
    lfs f1, 0x64(r6)
    addi r6, r6, 0xf4
    lwz r5, lbl_8027703C(r13)
    fmuls f1, f2, f1
    fctiwz f1, f1
    stfd f1, 0x168(r1)
    lwz r4, 0x16c(r1)
    addi r0, r4, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f1, r5, r0
    fmuls f1, f3, f1
    stfs f1, 0x1c(r7)
    stfs f0, 0x20(r7)
    bdnz lbl_800E1A14
lbl_800E1A84:
    addi r31, r1, 0x6c
    addi r30, r1, 0x1c
    mr r27, r20
    lfs f28, lbl_80279F7C(r2)
    mr r20, r30
    mr r26, r31
    li r23, 0x0
    b lbl_800E1AF8
lbl_800E1AA4:
    lwz r28, 0xa0(r21)
    addi r3, r1, 0x10
    addi r4, r25, 0x48
    addi r5, r28, 0x18
    bl fn_80087F84
    lwz r0, 0x0(r28)
    clrlwi. r0, r0, 31
    beq lbl_800E1AC8
    stfs f28, 0x18(r1)
lbl_800E1AC8:
    lfs f0, 0x10(r1)
    addi r23, r23, 0x1
    stw r21, 0x0(r20)
    addi r20, r20, 0x4
    lfs f1, 0x14(r1)
    addi r21, r21, 0xf4
    stfs f0, 0x0(r26)
    addi r27, r27, 0x1
    lfs f0, 0x18(r1)
    stfs f1, 0x4(r26)
    stfs f0, 0x8(r26)
    addi r26, r26, 0xc
lbl_800E1AF8:
    cmpw r27, r24
    ble lbl_800E1AA4
    mr r8, r31
    mr r9, r30
    subi r3, r23, 0x1
    li r10, 0x0
    b lbl_800E1BB4
lbl_800E1B14:
    addi r11, r10, 0x1
    addi r6, r1, 0x6c
    mulli r5, r11, 0xc
    addi r7, r1, 0x1c
    slwi r4, r11, 2
    subf r0, r11, r23
    add r6, r6, r5
    add r7, r7, r4
    mtctr r0
    cmpw r11, r23
    bge lbl_800E1BA8
lbl_800E1B40:
    lfs f3, 0x8(r8)
    lfs f0, 0x8(r6)
    fcmpo cr0, f3, f0
    bge lbl_800E1B98
    lfs f2, 0x0(r8)
    lfs f1, 0x4(r8)
    lfs f0, 0x0(r6)
    lwz r4, 0x0(r9)
    stfs f0, 0x0(r8)
    lwz r0, 0x0(r7)
    lfs f0, 0x4(r6)
    stw r0, 0x0(r9)
    stfs f0, 0x4(r8)
    lfs f0, 0x8(r6)
    stfs f2, 0x10(r1)
    stfs f0, 0x8(r8)
    stfs f2, 0x0(r6)
    stfs f1, 0x4(r6)
    stfs f1, 0x14(r1)
    stfs f3, 0x18(r1)
    stfs f3, 0x8(r6)
    stw r4, 0x0(r7)
lbl_800E1B98:
    addi r6, r6, 0xc
    addi r7, r7, 0x4
    addi r11, r11, 0x1
    bdnz lbl_800E1B40
lbl_800E1BA8:
    addi r8, r8, 0xc
    addi r9, r9, 0x4
    addi r10, r10, 0x1
lbl_800E1BB4:
    cmpw r10, r3
    blt lbl_800E1B14
    lfd f30, lbl_80279F68(r2)
    li r29, 0x0
    lfs f31, lbl_80279F58(r2)
    lis r21, 0x4330
    b lbl_800E1F68
lbl_800E1BD0:
    lwz r28, 0x0(r30)
    lfs f2, 0x0(r31)
    lwz r5, 0xa0(r28)
    lfs f1, 0x4(r31)
    fctiwz f3, f2
    lfs f0, 0x8(r31)
    stfs f2, 0x10(r1)
    fctiwz f2, f1
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    lwz r3, 0x98(r28)
    lwz r0, 0x9c(r28)
    xoris r3, r3, 0x8000
    stw r21, 0x170(r1)
    xoris r0, r0, 0x8000
    lwz r4, 0x4(r28)
    stw r3, 0x174(r1)
    lwz r3, 0x0(r5)
    srwi r27, r4, 24
    lfd f0, 0x170(r1)
    extrwi r26, r4, 8, 8
    stw r0, 0x17c(r1)
    clrlwi. r0, r3, 31
    fsubs f1, f0, f30
    clrlwi r20, r4, 16
    stw r21, 0x178(r1)
    lfd f0, 0x178(r1)
    fdivs f29, f1, f31
    stfd f3, 0x168(r1)
    stfd f2, 0x160(r1)
    lwz r25, 0x16c(r1)
    lwz r24, 0x164(r1)
    fsubs f0, f0, f30
    fdivs f28, f0, f31
    beq lbl_800E1E3C
    lwz r3, 0x98(r22)
    lis r4, 0x4330
    lwz r0, 0x9c(r22)
    xoris r5, r3, 0x8000
    lwz r6, 0xc0(r28)
    xoris r3, r0, 0x8000
    stw r5, 0x17c(r1)
    addis r0, r6, 0x1
    stw r4, 0x178(r1)
    cmplwi r0, 0xffff
    lfd f0, 0x178(r1)
    stw r3, 0x174(r1)
    fsubs f1, f0, f30
    stw r4, 0x170(r1)
    lfd f0, 0x170(r1)
    fdivs f27, f1, f31
    fsubs f0, f0, f30
    fdivs f26, f0, f31
    bne lbl_800E1CCC
    lfs f0, lbl_80279F84(r2)
    lfs f1, lbl_80279F80(r2)
    fsubs f0, f0, f27
    fmuls f0, f0, f0
    fmuls f1, f1, f0
    bl __cvt_fp2unsigned
    oris r7, r3, 0xffff
    ori r7, r7, 0xff00
    b lbl_800E1CD0
lbl_800E1CCC:
    mr r7, r6
lbl_800E1CD0:
    lfs f1, lbl_80279F88(r2)
    li r0, 0x26
    lfs f0, lbl_80279F8C(r2)
    mr r3, r27
    fmuls f1, f1, f27
    stw r0, 0x8(r1)
    fmuls f0, f0, f26
    extsh r5, r25
    lwz r4, 0x8(r28)
    extsh r6, r24
    fctiwz f1, f1
    lis r10, 0x1
    fctiwz f0, f0
    stfd f1, 0x178(r1)
    stfd f0, 0x170(r1)
    lwz r8, 0x17c(r1)
    lwz r9, 0x174(r1)
    bl fn_800D9A20
    lfs f1, lbl_80279F90(r2)
    mr r3, r27
    lfs f0, lbl_80279F94(r2)
    extsh r5, r25
    fmuls f1, f1, f29
    lwz r4, 0x8(r28)
    fmuls f0, f0, f28
    lwz r7, 0xc0(r28)
    extsh r6, r24
    li r10, 0x202
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x168(r1)
    stfd f0, 0x160(r1)
    lwz r8, 0x16c(r1)
    lwz r9, 0x164(r1)
    bl fn_800D9BD8
    lfs f1, lbl_80279F98(r2)
    addi r0, r25, 0x8
    lfs f0, lbl_80279F9C(r2)
    mr r3, r27
    fmuls f29, f1, f29
    lwz r4, 0x8(r28)
    fmuls f28, f0, f28
    lwz r7, 0xc0(r28)
    extsh r5, r0
    extsh r6, r24
    fctiwz f1, f29
    lis r10, 0x2
    fctiwz f0, f28
    stfd f1, 0x180(r1)
    stfd f0, 0x188(r1)
    lwz r8, 0x184(r1)
    lwz r9, 0x18c(r1)
    bl fn_800D9BD8
    fctiwz f1, f29
    rlwinm r20, r20, 8, 16, 23
    fctiwz f0, f28
    addi r5, r25, 0x8
    mr r10, r20
    lwz r0, 0xc(r28)
    stfd f1, 0x190(r1)
    rlwimi r10, r26, 16, 8, 15
    lwz r4, 0x8(r28)
    mr r3, r27
    stfd f0, 0x198(r1)
    extsh r5, r5
    lwz r7, 0xc0(r28)
    extsh r6, r24
    lwz r8, 0x194(r1)
    rlwimi r10, r0, 0, 24, 31
    lwz r9, 0x19c(r1)
    bl fn_800D9BD8
    fctiwz f1, f29
    addi r0, r26, 0x1
    fctiwz f0, f28
    lwz r3, 0xc(r28)
    rlwinm r0, r0, 16, 8, 15
    addi r5, r25, 0x8
    stfd f1, 0x1a0(r1)
    clrlwi r10, r3, 24
    or r0, r0, r20
    lwz r4, 0x8(r28)
    stfd f0, 0x1a8(r1)
    mr r3, r27
    lwz r7, 0xc0(r28)
    extsh r5, r5
    lwz r8, 0x1a4(r1)
    extsh r6, r24
    lwz r9, 0x1ac(r1)
    or r10, r10, r0
    bl fn_800D9BD8
    b lbl_800E1F5C
lbl_800E1E3C:
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_800E1E8C
    lfs f1, lbl_80279F90(r2)
    mr r3, r27
    lfs f0, lbl_80279F94(r2)
    extsh r5, r25
    fmuls f1, f1, f29
    lwz r4, 0x8(r28)
    fmuls f0, f0, f28
    lwz r7, 0xc0(r28)
    extsh r6, r24
    li r10, 0x101
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x1a8(r1)
    stfd f0, 0x1a0(r1)
    lwz r8, 0x1ac(r1)
    lwz r9, 0x1a4(r1)
    bl fn_800D9BD8
    b lbl_800E1ED0
lbl_800E1E8C:
    lfs f1, lbl_80279F90(r2)
    mr r3, r27
    lfs f0, lbl_80279F94(r2)
    extsh r5, r25
    fmuls f1, f1, f29
    lwz r4, 0x8(r28)
    fmuls f0, f0, f28
    lwz r7, 0xc0(r28)
    extsh r6, r24
    li r10, 0x0
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x1a8(r1)
    stfd f0, 0x1a0(r1)
    lwz r8, 0x1ac(r1)
    lwz r9, 0x1a4(r1)
    bl fn_800D9BD8
lbl_800E1ED0:
    lfs f1, lbl_80279F98(r2)
    addi r0, r25, 0x8
    lfs f0, lbl_80279F9C(r2)
    mr r3, r27
    fmuls f29, f1, f29
    lwz r4, 0x8(r28)
    fmuls f28, f0, f28
    lwz r7, 0xc0(r28)
    extsh r5, r0
    extsh r6, r24
    fctiwz f1, f29
    lis r10, 0x2
    fctiwz f0, f28
    stfd f1, 0x1a8(r1)
    stfd f0, 0x1a0(r1)
    lwz r8, 0x1ac(r1)
    lwz r9, 0x1a4(r1)
    bl fn_800D9BD8
    fctiwz f1, f29
    addi r5, r25, 0x8
    fctiwz f0, f28
    rlwinm r10, r20, 8, 16, 23
    lwz r0, 0xc(r28)
    rlwimi r10, r26, 16, 8, 15
    stfd f1, 0x198(r1)
    mr r3, r27
    lwz r4, 0x8(r28)
    extsh r5, r5
    stfd f0, 0x190(r1)
    extsh r6, r24
    lwz r7, 0xc0(r28)
    rlwimi r10, r0, 0, 24, 31
    lwz r8, 0x19c(r1)
    lwz r9, 0x194(r1)
    bl fn_800D9BD8
lbl_800E1F5C:
    addi r30, r30, 0x4
    addi r31, r31, 0xc
    addi r29, r29, 0x1
lbl_800E1F68:
    cmpw r29, r23
    blt lbl_800E1BD0
lbl_800E1F70:
    psq_l f31, 0x238(r1), 0, 0
    lfd f31, 0x230(r1)
    psq_l f30, 0x228(r1), 0, 0
    lfd f30, 0x220(r1)
    psq_l f29, 0x218(r1), 0, 0
    lfd f29, 0x210(r1)
    psq_l f28, 0x208(r1), 0, 0
    lfd f28, 0x200(r1)
    psq_l f27, 0x1f8(r1), 0, 0
    lfd f27, 0x1f0(r1)
    psq_l f26, 0x1e8(r1), 0, 0
    lfd f26, 0x1e0(r1)
    lmw r20, 0x1b0(r1)
    lwz r0, 0x244(r1)
    mtlr r0
    addi r1, r1, 0x240
    blr
}

asm void fn_800E1FB4() {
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
    stw r31, 0xbc(r1)
    mulli r0, r3, 0x7c
    lwz r3, lbl_80277318(r13)
    add r31, r3, r0
    lfs f30, 0x18(r31)
    addi r3, r31, 0x48
    lfs f29, 0x1c(r31)
    lfs f31, 0x20(r31)
    bl PSMTXIdentity
    lfs f1, 0x3c(r31)
    addi r3, r31, 0x48
    lfs f2, 0x40(r31)
    lfs f3, 0x44(r31)
    bl PSMTXTrans
    addi r3, r1, 0x68
    bl PSMTXIdentity
    lfs f0, lbl_80279F74(r2)
    addi r4, r1, 0x68
    lwz r7, lbl_8027703C(r13)
    mr r5, r4
    fmuls f0, f0, f30
    lfs f2, lbl_80279F78(r2)
    lfs f1, lbl_80279FA0(r2)
    addi r3, r31, 0x48
    fctiwz f0, f0
    stfd f0, 0x98(r1)
    lwz r0, 0x9c(r1)
    neg r6, r0
    addi r0, r6, 0x2
    srawi r6, r0, 2
    rlwinm r0, r6, 2, 16, 29
    lfsx f3, r7, r0
    addi r0, r6, 0x1000
    rlwinm r0, r0, 2, 16, 29
    fneg f0, f3
    lfsx f4, r7, r0
    stfs f4, 0x68(r1)
    stfs f2, 0x78(r1)
    stfs f3, 0x88(r1)
    stfs f2, 0x6c(r1)
    stfs f1, 0x7c(r1)
    stfs f2, 0x8c(r1)
    stfs f0, 0x70(r1)
    stfs f2, 0x80(r1)
    stfs f4, 0x90(r1)
    bl PSMTXConcat
    addi r3, r1, 0x38
    bl PSMTXIdentity
    lfs f0, lbl_80279F74(r2)
    addi r4, r1, 0x38
    lwz r7, lbl_8027703C(r13)
    mr r5, r4
    fmuls f0, f0, f29
    lfs f2, lbl_80279FA0(r2)
    lfs f1, lbl_80279F78(r2)
    addi r3, r1, 0x68
    fctiwz f0, f0
    stfd f0, 0xa0(r1)
    lwz r0, 0xa4(r1)
    neg r6, r0
    addi r0, r6, 0x2
    srawi r6, r0, 2
    rlwinm r0, r6, 2, 16, 29
    lfsx f3, r7, r0
    addi r0, r6, 0x1000
    rlwinm r0, r0, 2, 16, 29
    fneg f0, f3
    lfsx f4, r7, r0
    stfs f2, 0x38(r1)
    stfs f1, 0x48(r1)
    stfs f1, 0x58(r1)
    stfs f1, 0x3c(r1)
    stfs f4, 0x4c(r1)
    stfs f0, 0x5c(r1)
    stfs f1, 0x40(r1)
    stfs f3, 0x50(r1)
    stfs f4, 0x60(r1)
    bl PSMTXConcat
    addi r3, r1, 0x8
    bl PSMTXIdentity
    lfs f0, lbl_80279F74(r2)
    addi r3, r1, 0x38
    lwz r7, lbl_8027703C(r13)
    addi r4, r1, 0x8
    fmuls f1, f0, f31
    lfs f2, lbl_80279F78(r2)
    lfs f0, lbl_80279FA0(r2)
    addi r5, r31, 0x48
    fctiwz f1, f1
    stfd f1, 0xa8(r1)
    lwz r0, 0xac(r1)
    neg r6, r0
    addi r0, r6, 0x2
    srawi r6, r0, 2
    rlwinm r0, r6, 2, 16, 29
    lfsx f3, r7, r0
    addi r0, r6, 0x1000
    rlwinm r0, r0, 2, 16, 29
    fneg f1, f3
    lfsx f4, r7, r0
    stfs f4, 0x8(r1)
    stfs f3, 0x18(r1)
    stfs f2, 0x28(r1)
    stfs f1, 0xc(r1)
    stfs f4, 0x1c(r1)
    stfs f2, 0x2c(r1)
    stfs f2, 0x10(r1)
    stfs f2, 0x20(r1)
    stfs f0, 0x30(r1)
    bl PSMTXConcat
    psq_l f31, 0xe8(r1), 0, 0
    lfd f31, 0xe0(r1)
    psq_l f30, 0xd8(r1), 0, 0
    lfd f30, 0xd0(r1)
    psq_l f29, 0xc8(r1), 0, 0
    lfd f29, 0xc0(r1)
    lwz r0, 0xf4(r1)
    lwz r31, 0xbc(r1)
    mtlr r0
    addi r1, r1, 0xf0
    blr
}

asm void fn_800E21BC() {
    nofralloc
    stwu r1, -0x30(r1)
    lis r8, 0x4330
    xoris r0, r5, 0x8000
    xoris r5, r6, 0x8000
    stw r0, 0xc(r1)
    xoris r4, r4, 0x8000
    lfd f6, lbl_80279F68(r2)
    mulli r6, r3, 0x48
    stw r8, 0x8(r1)
    xoris r0, r7, 0x8000
    lfs f5, lbl_80279F74(r2)
    lfd f0, 0x8(r1)
    stw r5, 0x14(r1)
    fsubs f8, f0, f6
    lfs f3, lbl_80279F78(r2)
    stw r8, 0x10(r1)
    lfs f1, lbl_80279FA4(r2)
    lfd f0, 0x10(r1)
    stw r4, 0x1c(r1)
    fsubs f9, f0, f6
    stw r8, 0x18(r1)
    lfd f0, 0x18(r1)
    fsubs f7, f0, f6
    mtctr r7
    cmpwi r7, 0x0
    ble lbl_800E22D8
lbl_800E2224:
    fctiwz f0, f7
    lwz r3, lbl_80277308(r13)
    stw r8, 0x10(r1)
    add r9, r3, r6
    lwz r5, lbl_8027703C(r13)
    stfd f0, 0x18(r1)
    lwz r3, 0x1c(r1)
    stw r0, 0x2c(r1)
    xoris r3, r3, 0x8000
    stw r3, 0x14(r1)
    lfd f0, 0x10(r1)
    stw r8, 0x28(r1)
    fsubs f2, f0, f6
    lfd f0, 0x28(r1)
    stw r3, 0x24(r1)
    fsubs f0, f0, f6
    fmuls f2, f5, f2
    stw r8, 0x20(r1)
    fdivs f0, f1, f0
    fctiwz f4, f2
    lfd f2, 0x20(r1)
    fsubs f7, f7, f0
    fsubs f0, f2, f6
    stfd f4, 0x8(r1)
    fcmpo cr0, f7, f3
    lwz r3, 0xc(r1)
    neg r3, r3
    addi r3, r3, 0x2
    srawi r7, r3, 2
    addi r3, r7, 0x1000
    rlwinm r4, r3, 2, 16, 29
    lfsx f4, r5, r4
    rlwinm r3, r7, 2, 16, 29
    fmuls f2, f8, f4
    stfs f2, 0x18(r9)
    lwz r4, lbl_8027703C(r13)
    lfsx f2, r4, r3
    fmuls f2, f9, f2
    stfs f2, 0x1c(r9)
    stfs f3, 0x20(r9)
    stfs f0, 0x24(r9)
    bge lbl_800E22D0
    fadds f7, f7, f1
lbl_800E22D0:
    addi r6, r6, 0x48
    bdnz lbl_800E2224
lbl_800E22D8:
    addi r1, r1, 0x30
    blr
}

asm void fn_800E22E0() {
    nofralloc
    lwz r4, lbl_80277318(r13)
    cmplwi r4, 0x0
    beqlr
    mulli r0, r3, 0x7c
    add r3, r4, r0
    stfs f1, 0x3c(r3)
    stfs f2, 0x40(r3)
    stfs f3, 0x44(r3)
    blr
}

asm void fn_800E2304() {
    nofralloc
    lwz r4, lbl_80277318(r13)
    cmplwi r4, 0x0
    beqlr
    mulli r0, r3, 0x7c
    add r3, r4, r0
    stfs f1, 0x18(r3)
    stfs f2, 0x1c(r3)
    stfs f3, 0x20(r3)
    blr
}

asm void fn_800E2328() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80222BA8@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_80222BA8@l
    lwz r4, lbl_80277318(r13)
    bl SLIB_M_Free__FUlPv
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E2354() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mulli r4, r3, 0x7c
    lis r5, lbl_80222BA8@ha
    stw r0, 0x14(r1)
    addi r3, r5, lbl_80222BA8@l
    bl F_LoadMalloc
    stw r3, lbl_80277318(r13)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E2384() {
    nofralloc
    cmpwi r3, 0x159
    lis r4, lbl_80211C18@ha
    addi r4, r4, lbl_80211C18@l
    li r0, -0x1
    bge lbl_800E24D0
    cmpwi r3, 0x143
    bge lbl_800E24D0
    cmpwi r3, 0x11c
    blt lbl_800E23BC
    addi r4, r4, 0x1e0
    slwi r0, r3, 1
    add r3, r4, r0
    lha r0, -0x238(r3)
    b lbl_800E24D0
lbl_800E23BC:
    cmpwi r3, 0x118
    blt lbl_800E23D8
    slwi r0, r3, 1
    la r3, lbl_802769E0(r13)
    add r3, r3, r0
    lha r0, -0x230(r3)
    b lbl_800E24D0
lbl_800E23D8:
    cmpwi r3, 0x114
    blt lbl_800E23F4
    slwi r0, r3, 1
    la r3, lbl_802769D8(r13)
    add r3, r3, r0
    lha r0, -0x228(r3)
    b lbl_800E24D0
lbl_800E23F4:
    cmpwi r3, 0x111
    blt lbl_800E2410
    slwi r0, r3, 1
    la r3, lbl_802769D0(r13)
    add r3, r3, r0
    lha r0, -0x222(r3)
    b lbl_800E24D0
lbl_800E2410:
    cmpwi r3, 0x110
    bge lbl_800E24D0
    cmpwi r3, 0x10e
    bge lbl_800E24D0
    cmpwi r3, 0x10a
    blt lbl_800E243C
    addi r4, r4, 0x1d0
    slwi r0, r3, 2
    add r3, r4, r0
    lwz r0, -0x428(r3)
    b lbl_800E24D0
lbl_800E243C:
    cmpwi r3, 0xe3
    blt lbl_800E2458
    addi r4, r4, 0x180
    slwi r0, r3, 1
    add r3, r4, r0
    lha r0, -0x1c6(r3)
    b lbl_800E24D0
lbl_800E2458:
    cmpwi r3, 0xbd
    blt lbl_800E2474
    addi r4, r4, 0x134
    slwi r0, r3, 1
    add r3, r4, r0
    lha r0, -0x17a(r3)
    b lbl_800E24D0
lbl_800E2474:
    cmpwi r3, 0x97
    blt lbl_800E2490
    addi r4, r4, 0xe8
    slwi r0, r3, 1
    add r3, r4, r0
    lha r0, -0x12e(r3)
    b lbl_800E24D0
lbl_800E2490:
    cmpwi r3, 0x71
    blt lbl_800E24AC
    addi r4, r4, 0x9c
    slwi r0, r3, 1
    add r3, r4, r0
    lha r0, -0xe2(r3)
    b lbl_800E24D0
lbl_800E24AC:
    cmpwi r3, 0x4c
    bge lbl_800E24D0
    cmpwi r3, 0x27
    bge lbl_800E24D0
    cmpwi r3, 0x0
    blt lbl_800E24D0
    slwi r0, r3, 2
    addi r3, r4, 0x0
    lwzx r0, r3, r0
lbl_800E24D0:
    mr r3, r0
    blr
}

asm void fn_800E24D8() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_800E24E8
    li r3, 0x0
    blr
lbl_800E24E8:
    lwz r0, 0x1c(r3)
    cmpw r0, r4
    beq lbl_800E24FC
    li r3, 0x0
    blr
lbl_800E24FC:
    lwz r0, 0x140(r3)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_800E2510
    li r3, 0x1
    blr
lbl_800E2510:
    lwz r0, 0x144(r3)
    extrwi r3, r0, 1, 27
    blr
}

asm void fn_800E251C() {
    nofralloc
    lis r5, lbl_802261D8@ha
    slwi r0, r3, 2
    addi r3, r5, lbl_802261D8@l
    add r3, r3, r0
    lwz r3, 0x2220(r3)
    cmplwi r3, 0x0
    bne lbl_800E2540
    li r3, 0x0
    blr
lbl_800E2540:
    lwz r0, 0x1c(r3)
    cmpw r0, r4
    beqlr
    li r3, 0x0
    blr
}

asm void fn_800E2554() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r4, 0x2
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    li r31, -0x1
    stw r30, 0x8(r1)
    mr r30, r3
    beq lbl_800E2618
    bge lbl_800E258C
    cmpwi r4, 0x0
    beq lbl_800E2598
    bge lbl_800E25D8
    b lbl_800E2694
lbl_800E258C:
    cmpwi r4, 0x4
    bge lbl_800E2694
    b lbl_800E2658
lbl_800E2598:
    lwz r4, 0x0(r30)
    li r0, 0x1
    li r31, 0x5
    li r3, 0x0
    rlwinm r4, r4, 0, 21, 19
    stw r4, 0x0(r30)
    lwz r4, 0x0(r30)
    ori r4, r4, 0x400
    stw r4, 0x0(r30)
    stw r0, 0x10(r30)
    bl fn_80029B10
    cmpwi r3, 0x0
    beq lbl_800E2694
    lwz r3, 0x14(r30)
    bl stats_update_fastest_win_time
    b lbl_800E2694
lbl_800E25D8:
    lwz r4, 0x0(r30)
    li r0, 0x2
    li r31, 0x5
    li r3, 0x1
    rlwinm r4, r4, 0, 21, 19
    stw r4, 0x0(r30)
    lwz r4, 0x0(r30)
    ori r4, r4, 0x400
    stw r4, 0x0(r30)
    stw r0, 0x10(r30)
    bl fn_80029B10
    cmpwi r3, 0x0
    beq lbl_800E2694
    lwz r3, 0x14(r30)
    bl stats_update_fastest_win_time
    b lbl_800E2694
lbl_800E2618:
    lwz r4, 0x0(r30)
    li r0, 0x4
    li r31, 0x5
    li r3, 0x2
    rlwinm r4, r4, 0, 21, 19
    stw r4, 0x0(r30)
    lwz r4, 0x0(r30)
    ori r4, r4, 0x400
    stw r4, 0x0(r30)
    stw r0, 0x10(r30)
    bl fn_80029B10
    cmpwi r3, 0x0
    beq lbl_800E2694
    lwz r3, 0x14(r30)
    bl stats_update_fastest_win_time
    b lbl_800E2694
lbl_800E2658:
    lwz r4, 0x0(r30)
    li r0, 0x8
    li r31, 0x5
    li r3, 0x3
    rlwinm r4, r4, 0, 21, 19
    stw r4, 0x0(r30)
    lwz r4, 0x0(r30)
    ori r4, r4, 0x400
    stw r4, 0x0(r30)
    stw r0, 0x10(r30)
    bl fn_80029B10
    cmpwi r3, 0x0
    beq lbl_800E2694
    lwz r3, 0x14(r30)
    bl stats_update_fastest_win_time
lbl_800E2694:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E26B0() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_802261D8@ha
    stw r0, 0x24(r1)
    addi r6, r5, lbl_802261D8@l
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    li r29, -0x1
    stw r28, 0x10(r1)
    lwz r0, 0x14(r6)
    cmpwi r0, 0x12
    beq lbl_800E26EC
    li r3, -0x1
    b lbl_800E2DFC
lbl_800E26EC:
    lwz r0, 0x84(r6)
    li r5, 0x0
    stw r5, lbl_80277320(r13)
    cmpwi r0, 0x0
    beq lbl_800E2704
    b lbl_800E2CB4
lbl_800E2704:
    lwz r28, 0x2220(r6)
    lwz r31, 0x2228(r6)
    cmplwi r28, 0x0
    lwz r30, 0x2230(r6)
    beq lbl_800E2DF8
    cmplwi r31, 0x0
    beq lbl_800E2DF8
    cmplwi r30, 0x0
    beq lbl_800E2DF8
    lwz r0, 0xc(r3)
    cmpwi r0, 0x2
    beq lbl_800E29E4
    bge lbl_800E2748
    cmpwi r0, 0x0
    beq lbl_800E2758
    bge lbl_800E288C
    b lbl_800E2DF8
lbl_800E2748:
    cmpwi r0, 0x4
    beq lbl_800E2B88
    bge lbl_800E2DF8
    b lbl_800E2B30
lbl_800E2758:
    lwz r3, 0x114(r28)
    lwz r0, 0x20(r3)
    cmpwi r0, 0xa
    bne lbl_800E27A4
    li r3, 0x0
    li r4, 0x0
    bl fn_800E33BC
    cmpwi r3, 0x0
    bne lbl_800E27A4
    li r3, 0x0
    li r4, 0x0
    li r5, 0x1
    bl fn_800E33FC
    li r3, 0x300
    li r4, 0x253
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_800E27A4:
    lwz r3, 0x114(r31)
    lwz r0, 0x20(r3)
    cmpwi r0, 0xa
    bne lbl_800E27F0
    li r3, 0x1
    li r4, 0x0
    bl fn_800E33BC
    cmpwi r3, 0x0
    bne lbl_800E27F0
    li r3, 0x1
    li r4, 0x0
    li r5, 0x1
    bl fn_800E33FC
    li r3, 0x300
    li r4, 0x253
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_800E27F0:
    lwz r3, 0x114(r30)
    lwz r0, 0x20(r3)
    cmpwi r0, 0xa
    bne lbl_800E283C
    li r3, 0x2
    li r4, 0x0
    bl fn_800E33BC
    cmpwi r3, 0x0
    bne lbl_800E283C
    li r3, 0x2
    li r4, 0x0
    li r5, 0x1
    bl fn_800E33FC
    li r3, 0x300
    li r4, 0x253
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_800E283C:
    li r3, 0x0
    li r4, 0x0
    li r5, 0x1
    bl fn_800E3390
    cmpwi r3, 0x0
    bne lbl_800E2884
    li r3, 0x1
    li r4, 0x0
    li r5, 0x1
    bl fn_800E3390
    cmpwi r3, 0x0
    bne lbl_800E2884
    li r3, 0x2
    li r4, 0x0
    li r5, 0x1
    bl fn_800E3390
    cmpwi r3, 0x0
    beq lbl_800E2DF8
lbl_800E2884:
    li r29, 0x5
    b lbl_800E2DF8
lbl_800E288C:
    lwz r3, 0x114(r28)
    lwz r0, 0x20(r3)
    cmpwi r0, 0xa
    bne lbl_800E28E4
    lwz r0, 0x12c(r28)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_800E28E4
    li r3, 0x0
    li r4, 0x0
    bl fn_800E33BC
    cmpwi r3, 0x0
    bne lbl_800E28E4
    li r3, 0x0
    li r4, 0x0
    li r5, 0x1
    bl fn_800E33FC
    li r3, 0x300
    li r4, 0x253
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_800E28E4:
    lwz r3, 0x114(r31)
    lwz r0, 0x20(r3)
    cmpwi r0, 0xa
    bne lbl_800E293C
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_800E293C
    li r3, 0x1
    li r4, 0x0
    bl fn_800E33BC
    cmpwi r3, 0x0
    bne lbl_800E293C
    li r3, 0x1
    li r4, 0x0
    li r5, 0x1
    bl fn_800E33FC
    li r3, 0x300
    li r4, 0x253
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_800E293C:
    lwz r3, 0x114(r30)
    lwz r0, 0x20(r3)
    cmpwi r0, 0xa
    bne lbl_800E2994
    lwz r0, 0x12c(r30)
    rlwinm. r0, r0, 0, 25, 25
    beq lbl_800E2994
    li r3, 0x2
    li r4, 0x0
    bl fn_800E33BC
    cmpwi r3, 0x0
    bne lbl_800E2994
    li r3, 0x2
    li r4, 0x0
    li r5, 0x1
    bl fn_800E33FC
    li r3, 0x300
    li r4, 0x253
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_800E2994:
    li r3, 0x0
    li r4, 0x0
    li r5, 0x1
    bl fn_800E3390
    cmpwi r3, 0x0
    bne lbl_800E29DC
    li r3, 0x1
    li r4, 0x0
    li r5, 0x1
    bl fn_800E3390
    cmpwi r3, 0x0
    bne lbl_800E29DC
    li r3, 0x2
    li r4, 0x0
    li r5, 0x1
    bl fn_800E3390
    cmpwi r3, 0x0
    beq lbl_800E2DF8
lbl_800E29DC:
    li r29, 0x5
    b lbl_800E2DF8
lbl_800E29E4:
    lwz r0, 0x14c(r28)
    rlwinm. r0, r0, 0, 3, 3
    beq lbl_800E2A38
    lwz r0, 0x13c(r28)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_800E2A38
    li r3, 0x0
    li r4, 0x0
    bl fn_800E33BC
    cmpwi r3, 0x0
    bne lbl_800E2A38
    li r3, 0x0
    li r4, 0x0
    li r5, 0x1
    bl fn_800E33FC
    li r3, 0x300
    li r4, 0x253
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_800E2A38:
    lwz r0, 0x14c(r31)
    rlwinm. r0, r0, 0, 3, 3
    beq lbl_800E2A8C
    lwz r0, 0x13c(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_800E2A8C
    li r3, 0x1
    li r4, 0x0
    bl fn_800E33BC
    cmpwi r3, 0x0
    bne lbl_800E2A8C
    li r3, 0x1
    li r4, 0x0
    li r5, 0x1
    bl fn_800E33FC
    li r3, 0x300
    li r4, 0x253
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_800E2A8C:
    lwz r0, 0x14c(r30)
    rlwinm. r0, r0, 0, 3, 3
    beq lbl_800E2AE0
    lwz r0, 0x13c(r30)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_800E2AE0
    li r3, 0x2
    li r4, 0x0
    bl fn_800E33BC
    cmpwi r3, 0x0
    bne lbl_800E2AE0
    li r3, 0x2
    li r4, 0x0
    li r5, 0x1
    bl fn_800E33FC
    li r3, 0x300
    li r4, 0x253
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
lbl_800E2AE0:
    li r3, 0x0
    li r4, 0x0
    li r5, 0x1
    bl fn_800E3390
    cmpwi r3, 0x0
    bne lbl_800E2B28
    li r3, 0x1
    li r4, 0x0
    li r5, 0x1
    bl fn_800E3390
    cmpwi r3, 0x0
    bne lbl_800E2B28
    li r3, 0x2
    li r4, 0x0
    li r5, 0x1
    bl fn_800E3390
    cmpwi r3, 0x0
    beq lbl_800E2DF8
lbl_800E2B28:
    li r29, 0x5
    b lbl_800E2DF8
lbl_800E2B30:
    li r3, 0x1
    li r4, 0x5
    bl fn_800E251C
    li r4, 0x5
    bl fn_800E24D8
    cmpwi r3, 0x0
    beq lbl_800E2DF8
    lwz r3, 0x114(r28)
    lwz r0, 0x20(r3)
    cmpwi r0, 0x1fa
    bne lbl_800E2DF8
    lwz r0, 0x138(r28)
    rlwinm. r0, r0, 0, 13, 13
    bne lbl_800E2DF8
    li r3, 0x300
    li r4, 0x253
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    li r29, 0x5
    b lbl_800E2DF8
lbl_800E2B88:
    lwz r5, 0x0(r4)
    cmpwi r5, 0x0
    beq lbl_800E2BC8
    lwz r0, 0x4(r4)
    cmpwi r0, 0x0
    beq lbl_800E2BC8
    lwz r0, 0x8(r4)
    cmpwi r0, 0x0
    beq lbl_800E2BC8
    lwz r0, 0xc(r4)
    cmpwi r0, 0x0
    beq lbl_800E2BC8
    li r4, 0x1
    bl fn_800E2554
    mr r29, r3
    b lbl_800E2DF8
lbl_800E2BC8:
    cmpwi r5, 0x0
    bne lbl_800E2C0C
    lwz r0, 0x4(r4)
    cmpwi r0, 0x0
    beq lbl_800E2C0C
    lwz r0, 0x8(r4)
    cmpwi r0, 0x0
    beq lbl_800E2C0C
    lwz r0, 0xc(r4)
    cmpwi r0, 0x0
    beq lbl_800E2C0C
    li r4, 0x0
    bl fn_800E2554
    li r0, 0x1
    mr r29, r3
    stw r0, lbl_80277320(r13)
    b lbl_800E2DF8
lbl_800E2C0C:
    lwz r6, 0x4(r4)
    cmpwi r6, 0x0
    bne lbl_800E2C48
    cmpwi r5, 0x0
    beq lbl_800E2C48
    lwz r0, 0x8(r4)
    cmpwi r0, 0x0
    beq lbl_800E2C48
    lwz r0, 0xc(r4)
    cmpwi r0, 0x0
    beq lbl_800E2C48
    li r4, 0x1
    bl fn_800E2554
    mr r29, r3
    b lbl_800E2DF8
lbl_800E2C48:
    lwz r7, 0x8(r4)
    cmpwi r7, 0x0
    bne lbl_800E2C80
    cmpwi r5, 0x0
    beq lbl_800E2C80
    cmpwi r6, 0x0
    beq lbl_800E2C80
    lwz r0, 0xc(r4)
    cmpwi r0, 0x0
    beq lbl_800E2C80
    li r4, 0x2
    bl fn_800E2554
    mr r29, r3
    b lbl_800E2DF8
lbl_800E2C80:
    lwz r0, 0xc(r4)
    cmpwi r0, 0x0
    bne lbl_800E2DF8
    cmpwi r5, 0x0
    beq lbl_800E2DF8
    cmpwi r6, 0x0
    beq lbl_800E2DF8
    cmpwi r7, 0x0
    beq lbl_800E2DF8
    li r4, 0x3
    bl fn_800E2554
    mr r29, r3
    b lbl_800E2DF8
lbl_800E2CB4:
    lwz r5, 0x0(r4)
    cmpwi r5, 0x0
    beq lbl_800E2D10
    lwz r0, 0x4(r4)
    cmpwi r0, 0x0
    beq lbl_800E2D10
    lwz r0, 0x8(r4)
    cmpwi r0, 0x0
    beq lbl_800E2D10
    lwz r0, 0xc(r4)
    cmpwi r0, 0x0
    beq lbl_800E2D10
    lwz r0, 0x0(r3)
    li r29, 0x5
    rlwinm r0, r0, 0, 21, 19
    stw r0, 0x0(r3)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x200
    stw r0, 0x0(r3)
    lwz r0, 0x0(r3)
    extrwi r0, r0, 4, 3
    stw r0, 0x10(r3)
    b lbl_800E2DF8
lbl_800E2D10:
    cmpwi r5, 0x0
    bne lbl_800E2D54
    lwz r0, 0x4(r4)
    cmpwi r0, 0x0
    beq lbl_800E2D54
    lwz r0, 0x8(r4)
    cmpwi r0, 0x0
    beq lbl_800E2D54
    lwz r0, 0xc(r4)
    cmpwi r0, 0x0
    beq lbl_800E2D54
    li r4, 0x0
    bl fn_800E2554
    li r0, 0x1
    mr r29, r3
    stw r0, lbl_80277320(r13)
    b lbl_800E2DF8
lbl_800E2D54:
    lwz r6, 0x4(r4)
    cmpwi r6, 0x0
    bne lbl_800E2D90
    cmpwi r5, 0x0
    beq lbl_800E2D90
    lwz r0, 0x8(r4)
    cmpwi r0, 0x0
    beq lbl_800E2D90
    lwz r0, 0xc(r4)
    cmpwi r0, 0x0
    beq lbl_800E2D90
    li r4, 0x1
    bl fn_800E2554
    mr r29, r3
    b lbl_800E2DF8
lbl_800E2D90:
    lwz r7, 0x8(r4)
    cmpwi r7, 0x0
    bne lbl_800E2DC8
    cmpwi r5, 0x0
    beq lbl_800E2DC8
    cmpwi r6, 0x0
    beq lbl_800E2DC8
    lwz r0, 0xc(r4)
    cmpwi r0, 0x0
    beq lbl_800E2DC8
    li r4, 0x2
    bl fn_800E2554
    mr r29, r3
    b lbl_800E2DF8
lbl_800E2DC8:
    lwz r0, 0xc(r4)
    cmpwi r0, 0x0
    bne lbl_800E2DF8
    cmpwi r5, 0x0
    beq lbl_800E2DF8
    cmpwi r6, 0x0
    beq lbl_800E2DF8
    cmpwi r7, 0x0
    beq lbl_800E2DF8
    li r4, 0x3
    bl fn_800E2554
    mr r29, r3
lbl_800E2DF8:
    mr r3, r29
lbl_800E2DFC:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800E2E1C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_802261D8@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r5, lbl_802261D8@l
    stw r30, 0x18(r1)
    li r30, -0x1
    stw r29, 0x14(r1)
    mr r29, r4
    stw r28, 0x10(r1)
    mr r28, r3
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 2, 2
    bne lbl_800E2E60
    li r3, -0x1
    b lbl_800E2F8C
lbl_800E2E60:
    lwz r3, 0x3c(r31)
    rlwinm. r0, r3, 0, 1, 1
    beq lbl_800E2E74
    li r3, -0x1
    b lbl_800E2F8C
lbl_800E2E74:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_800E2E88
    li r3, -0x1
    b lbl_800E2F8C
lbl_800E2E88:
    rlwinm. r0, r3, 0, 2, 2
    beq lbl_800E2EA0
    oris r0, r3, 0x4000
    li r3, -0x1
    stw r0, 0x3c(r31)
    b lbl_800E2F8C
lbl_800E2EA0:
    lwz r3, 0x40(r31)
    bl fn_800E2384
    lwz r4, 0x3c(r31)
    rlwinm. r0, r4, 0, 23, 23
    beq lbl_800E2EE0
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_800E2EE0
    lwz r0, 0x0(r29)
    cmpwi r0, 0x0
    bne lbl_800E2EE0
    lwz r0, 0x4(r29)
    cmpwi r0, 0x0
    beq lbl_800E2EE0
    oris r0, r4, 0x6000
    stw r0, 0x3c(r31)
lbl_800E2EE0:
    lwz r4, 0x3c(r31)
    rlwinm. r0, r4, 0, 22, 22
    beq lbl_800E2F40
    lwz r0, 0x0(r29)
    cmpwi r0, 0x0
    bne lbl_800E2F24
    lwz r0, 0x4(r29)
    cmpwi r0, 0x0
    beq lbl_800E2F24
    lwz r0, 0x8(r29)
    cmpwi r0, 0x0
    beq lbl_800E2F24
    lwz r0, 0xc(r29)
    cmpwi r0, 0x0
    beq lbl_800E2F24
    oris r0, r4, 0x6000
    stw r0, 0x3c(r31)
lbl_800E2F24:
    lwz r0, 0x0(r29)
    cmpwi r0, 0x0
    beq lbl_800E2F40
    mr r3, r28
    li r4, 0x1
    bl fn_800E2554
    b lbl_800E2F8C
lbl_800E2F40:
    lwz r0, 0x3c(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_800E2F88
    lwz r5, 0x180(r31)
    lha r4, 0x164(r5)
    lha r0, 0x166(r5)
    add r0, r4, r0
    cmpw r0, r3
    blt lbl_800E2F88
    lwz r3, 0x40(r31)
    bl fn_8000AB1C
    lwz r0, 0x3c(r31)
    mr r3, r28
    li r4, 0x0
    oris r0, r0, 0x6000
    stw r0, 0x3c(r31)
    bl fn_800E2554
    mr r30, r3
lbl_800E2F88:
    mr r3, r30
lbl_800E2F8C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800E2FAC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_802261D8@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r3, lbl_802261D8@l
    stw r30, 0x8(r1)
    li r30, 0x0
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 2, 2
    bne lbl_800E2FE0
    li r3, -0x1
    b lbl_800E30E8
lbl_800E2FE0:
    lwz r3, 0x3c(r31)
    rlwinm. r0, r3, 0, 1, 1
    beq lbl_800E2FF4
    li r3, -0x1
    b lbl_800E30E8
lbl_800E2FF4:
    rlwinm. r0, r3, 0, 2, 2
    beq lbl_800E300C
    oris r0, r3, 0x4000
    li r3, -0x1
    stw r0, 0x3c(r31)
    b lbl_800E30E8
lbl_800E300C:
    lwz r3, 0x40(r31)
    bl fn_800E2384
    lwz r4, 0x3c(r31)
    rlwinm. r0, r4, 0, 28, 28
    beq lbl_800E3044
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_800E3034
    lwz r0, 0x1cc(r31)
    b lbl_800E3038
lbl_800E3034:
    lwz r0, 0x1c8(r31)
lbl_800E3038:
    cmpw r0, r3
    blt lbl_800E3044
    li r30, 0x1
lbl_800E3044:
    rlwinm. r0, r4, 0, 26, 26
    beq lbl_800E305C
    lwz r0, 0x1b0(r31)
    cmpw r0, r3
    blt lbl_800E305C
    li r30, 0x1
lbl_800E305C:
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_800E3074
    lwz r0, 0x1b0(r31)
    cmpw r0, r3
    blt lbl_800E3074
    li r30, 0x1
lbl_800E3074:
    rlwinm. r0, r4, 0, 23, 23
    beq lbl_800E30A8
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_800E30A8
    lwz r3, 0x180(r31)
    lwz r3, 0x40(r3)
    lwz r0, 0x260(r3)
    cmpwi r0, 0x0
    bge lbl_800E30A8
    lwz r0, 0x3c(r31)
    oris r0, r0, 0x6000
    stw r0, 0x3c(r31)
lbl_800E30A8:
    cmpwi r30, 0x0
    beq lbl_800E30E4
    lis r3, lbl_8022342C@ha
    li r5, 0x1d
    addi r4, r3, lbl_8022342C@l
    li r0, 0x0
    stw r5, 0x60(r4)
    li r3, 0x1000
    stw r0, 0x64(r4)
    bl TskSendMsg
    lwz r3, 0x40(r31)
    bl fn_8000AB1C
    lwz r0, 0x3c(r31)
    oris r0, r0, 0x6000
    stw r0, 0x3c(r31)
lbl_800E30E4:
    li r3, -0x1
lbl_800E30E8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E3100() {
    nofralloc
    lis r5, lbl_802261D8@ha
    li r7, -0x1
    addi r5, r5, lbl_802261D8@l
    lwz r6, 0x8(r5)
    rlwinm. r0, r6, 0, 2, 2
    bne lbl_800E3120
    li r3, -0x1
    blr
lbl_800E3120:
    lwz r0, 0x3c(r5)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_800E3134
    li r3, -0x1
    blr
lbl_800E3134:
    lwz r0, 0x40(r5)
    cmpwi r0, 0x159
    bge lbl_800E314C
    cmpwi r0, 0x143
    bge lbl_800E3158
    b lbl_800E321C
lbl_800E314C:
    cmpwi r0, 0x168
    bge lbl_800E321C
    b lbl_800E3168
lbl_800E3158:
    rlwinm. r0, r6, 0, 26, 26
    bne lbl_800E3168
    li r3, -0x1
    blr
lbl_800E3168:
    lfs f1, 0x0(r4)
    lfs f0, 0x4(r4)
    fcmpo cr0, f1, f0
    bge lbl_800E317C
    fmr f1, f0
lbl_800E317C:
    addi r6, r4, 0x8
    lfs f0, 0x8(r4)
    fcmpo cr0, f1, f0
    bge lbl_800E3190
    fmr f1, f0
lbl_800E3190:
    lfs f0, 0x4(r6)
    fcmpo cr0, f1, f0
    bge lbl_800E31A0
    fmr f1, f0
lbl_800E31A0:
    li r0, 0x4
    li r6, 0x0
    mtctr r0
lbl_800E31AC:
    lfs f0, 0x0(r4)
    fcmpu cr0, f1, f0
    bne lbl_800E31C8
    li r0, 0x1
    slw r0, r0, r6
    stw r0, 0x10(r3)
    b lbl_800E31D4
lbl_800E31C8:
    addi r4, r4, 0x4
    addi r6, r6, 0x1
    bdnz lbl_800E31AC
lbl_800E31D4:
    lwz r0, 0x0(r3)
    ori r0, r0, 0x800
    stw r0, 0x0(r3)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x400
    stw r0, 0x0(r3)
    lwz r0, 0x10(r3)
    clrlwi. r0, r0, 31
    beq lbl_800E3210
    lwz r0, 0x3c(r5)
    li r3, 0x1
    stw r3, lbl_80277320(r13)
    oris r0, r0, 0x6000
    stw r0, 0x3c(r5)
    b lbl_800E3218
lbl_800E3210:
    li r0, 0x0
    stw r0, lbl_80277320(r13)
lbl_800E3218:
    li r7, 0x5
lbl_800E321C:
    mr r3, r7
    blr
}

asm void fn_800E3224() {
    nofralloc
    lis r4, lbl_802261D8@ha
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x14(r4)
    cmpwi r0, 0x12
    bnelr
    li r0, 0x0
    cmpwi r3, 0x0
    stw r0, lbl_80277320(r13)
    beqlr
    li r0, 0x1
    stw r0, lbl_80277320(r13)
    blr
}

asm void fn_800E3254() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_802261D8@ha
    stw r0, 0x14(r1)
    addi r5, r5, lbl_802261D8@l
    lwz r0, 0x14(r5)
    cmpwi r0, 0x12
    bne lbl_800E32D4
    cmpwi r3, 0x10f
    beq lbl_800E32D4
    bge lbl_800E328C
    cmpwi r3, 0x10e
    bge lbl_800E3294
    b lbl_800E32D4
lbl_800E328C:
    cmpwi r3, 0x114
    bge lbl_800E32D4
lbl_800E3294:
    lwz r0, lbl_80277320(r13)
    cmpwi r0, 0x0
    beq lbl_800E32BC
    mr r6, r4
    li r3, 0x300
    li r4, 0x115
    li r5, 0x7f00
    li r7, 0x0
    bl sound_queue_add
    b lbl_800E32D4
lbl_800E32BC:
    mr r6, r4
    li r3, 0x300
    li r4, 0x116
    li r5, 0x7f00
    li r7, 0x0
    bl sound_queue_add
lbl_800E32D4:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E32E4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, lbl_802261D8@ha
    stw r0, 0x14(r1)
    addi r5, r5, lbl_802261D8@l
    lwz r0, 0x14(r5)
    cmpwi r0, 0x12
    bne lbl_800E3380
    cmpwi r3, 0xa
    bge lbl_800E3324
    cmpwi r3, 0x7
    beq lbl_800E3380
    bge lbl_800E3338
    cmpwi r3, 0x6
    bge lbl_800E3338
    b lbl_800E3380
lbl_800E3324:
    cmpwi r3, 0x10
    bge lbl_800E3380
    cmpwi r3, 0xe
    bge lbl_800E3338
    b lbl_800E3380
lbl_800E3338:
    lwz r0, lbl_80277320(r13)
    cmpwi r0, 0x0
    beq lbl_800E3364
    lis r3, lbl_8022342C@ha
    li r0, 0x1d
    addi r5, r3, lbl_8022342C@l
    li r3, 0x1000
    stw r0, 0x60(r5)
    stw r4, 0x64(r5)
    bl TskSendMsg
    b lbl_800E3380
lbl_800E3364:
    lis r3, lbl_8022342C@ha
    li r0, 0x1e
    addi r5, r3, lbl_8022342C@l
    li r3, 0x1000
    stw r0, 0x60(r5)
    stw r4, 0x64(r5)
    bl TskSendMsg
lbl_800E3380:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E3390() {
    nofralloc
    lis r6, lbl_802432A8@ha
    slwi r7, r3, 4
    addi r3, r6, lbl_802432A8@l
    slwi r0, r4, 2
    add r4, r3, r7
    lwzx r0, r4, r0
    srwi r3, r5, 31
    srawi r4, r0, 31
    subfc r0, r5, r0
    adde r3, r4, r3
    blr
}

asm void fn_800E33BC() {
    nofralloc
    lis r5, lbl_802432A8@ha
    slwi r6, r3, 4
    addi r3, r5, lbl_802432A8@l
    slwi r0, r4, 2
    add r3, r3, r6
    lwzx r3, r3, r0
    blr
}

asm void fn_800E33D8() {
    nofralloc
    lis r6, lbl_802432A8@ha
    slwi r7, r3, 4
    addi r0, r6, lbl_802432A8@l
    slwi r3, r4, 2
    add r4, r0, r7
    lwzx r0, r4, r3
    add r0, r0, r5
    stwx r0, r4, r3
    blr
}

asm void fn_800E33FC() {
    nofralloc
    lis r6, lbl_802432A8@ha
    slwi r7, r3, 4
    addi r3, r6, lbl_802432A8@l
    slwi r0, r4, 2
    add r3, r3, r7
    stwx r5, r3, r0
    blr
}

asm void fn_800E3418() {
    nofralloc
    lis r4, lbl_802432A8@ha
    slwi r3, r3, 4
    addi r0, r4, lbl_802432A8@l
    li r4, 0x0
    add r3, r0, r3
    stw r4, 0x0(r3)
    stw r4, 0x4(r3)
    stw r4, 0x8(r3)
    stw r4, 0xc(r3)
    blr
}

asm void fn_800E3440() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    addi r4, r31, 0x14
    lfs f0, 0x8(r3)
    addi r3, r31, 0x8
    stfs f0, 0xc(r31)
    bl fn_800E36AC
    lwz r0, 0x14(r31)
    clrlwi. r0, r0, 31
    beq lbl_800E35F0
    lbz r3, 0x0(r31)
    addi r0, r3, 0x3
    stb r0, 0x0(r31)
    lbz r5, 0x0(r31)
    lwz r6, 0x10(r31)
    rlwinm r0, r5, 2, 22, 29
    lfsx f0, r6, r0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r4, 0xc(r1)
    cmpwi r4, 0x1
    bne lbl_800E34B4
    li r0, 0xff
    li r3, 0x0
    stb r0, 0x0(r31)
    b lbl_800E35F4
lbl_800E34B4:
    cmpwi r4, 0x0
    bge lbl_800E355C
    cmpwi r4, -0xff
    beq lbl_800E34D0
    lhz r3, 0x24(r31)
    addi r0, r3, 0x1
    sth r0, 0x24(r31)
lbl_800E34D0:
    srawi r3, r4, 31
    lhz r5, 0x24(r31)
    xor r0, r3, r4
    subf r0, r3, r0
    cmpw r5, r0
    bne lbl_800E34F8
    li r0, 0xff
    li r3, 0x0
    stb r0, 0x0(r31)
    b lbl_800E35F4
lbl_800E34F8:
    srawi r0, r4, 31
    addi r3, r31, 0x14
    xor r4, r0, r4
    subf r4, r0, r4
    subi r0, r4, 0x1
    mulli r0, r0, 0x3
    stb r0, 0x0(r31)
    lbz r0, 0x0(r31)
    lwz r5, 0x10(r31)
    rlwinm r0, r0, 2, 22, 29
    lfs f2, 0x4(r31)
    add r4, r5, r0
    lfsx f1, r5, r0
    lfs f0, 0x8(r4)
    fctiwz f3, f1
    lfs f4, 0x4(r4)
    fctiwz f0, f0
    lfs f1, 0x8(r31)
    fmuls f2, f2, f4
    stfd f3, 0x8(r1)
    stfd f0, 0x10(r1)
    lwz r4, 0xc(r1)
    lwz r5, 0x14(r1)
    bl fn_800E3888
    b lbl_800E35F0
lbl_800E355C:
    lfs f3, 0x28(r31)
    lfs f0, lbl_80279FA8(r2)
    fcmpu cr0, f3, f0
    beq lbl_800E35C0
    add r3, r6, r0
    lfs f1, lbl_80279FAC(r2)
    lfs f0, 0xc(r3)
    fcmpu cr0, f1, f0
    beq lbl_800E3588
    cmpwi r4, 0x0
    bge lbl_800E35C0
lbl_800E3588:
    add r3, r6, r0
    lfs f1, 0x8(r31)
    lfs f0, 0x8(r3)
    lfs f2, 0x4(r3)
    addi r3, r31, 0x14
    fctiwz f0, f0
    fmuls f2, f2, f3
    stfd f0, 0x10(r1)
    lwz r5, 0x14(r1)
    bl fn_800E3888
    addi r3, r31, 0x8
    addi r4, r31, 0x14
    bl fn_800E36AC
    b lbl_800E35F0
lbl_800E35C0:
    rlwinm r0, r5, 2, 22, 29
    lfs f2, 0x4(r31)
    add r3, r6, r0
    lfs f1, 0x8(r31)
    lfs f0, 0x8(r3)
    lfs f3, 0x4(r3)
    addi r3, r31, 0x14
    fctiwz f0, f0
    fmuls f2, f2, f3
    stfd f0, 0x10(r1)
    lwz r5, 0x14(r1)
    bl fn_800E3888
lbl_800E35F0:
    li r3, 0x1
lbl_800E35F4:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800E3608() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    mr r5, r3
    lfs f0, lbl_80279FA8(r2)
    stw r0, 0x24(r1)
    li r0, 0x0
    stb r0, 0x0(r3)
    addi r3, r5, 0x14
    stfs f1, 0x4(r5)
    sth r0, 0x24(r5)
    stfs f0, 0x28(r5)
    stw r4, 0x10(r5)
    lbz r0, 0x0(r5)
    lfs f1, 0x4(r5)
    rlwinm r0, r0, 2, 22, 29
    add r5, r4, r0
    lfsx f2, r4, r0
    lfs f0, 0x8(r5)
    fctiwz f3, f2
    lfs f2, 0x4(r5)
    fctiwz f0, f0
    fmuls f2, f1, f2
    stfd f3, 0x8(r1)
    stfd f0, 0x10(r1)
    lwz r4, 0xc(r1)
    lwz r5, 0x14(r1)
    bl fn_800E3888
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800E3684() {
    nofralloc
    li r4, 0xff
    li r0, 0x0
    stb r4, 0x0(r3)
    lfs f0, lbl_80279FA8(r2)
    stfs f1, 0x4(r3)
    stfs f1, 0x8(r3)
    stw r0, 0x10(r3)
    sth r0, 0x24(r3)
    stfs f0, 0x28(r3)
    blr
}

asm void fn_800E36AC() {
    nofralloc
    stwu r1, -0x20(r1)
    lwz r0, 0x0(r4)
    cmplwi r0, 0x0
    beq lbl_800E3880
    li r0, 0x4
    li r5, 0x0
    mtctr r0
lbl_800E36C8:
    lwz r0, 0x0(r4)
    srw r0, r0, r5
    clrlwi. r0, r0, 31
    beq lbl_800E3878
    cmpwi r5, 0x2
    beq lbl_800E3770
    bge lbl_800E36F0
    cmpwi r5, 0x1
    bge lbl_800E36FC
    b lbl_800E3878
lbl_800E36F0:
    cmpwi r5, 0x4
    bge lbl_800E3878
    b lbl_800E37F4
lbl_800E36FC:
    lhz r6, 0xe(r4)
    lhz r0, 0xc(r4)
    cmplw r6, r0
    bge lbl_800E3764
    addi r0, r6, 0x1
    lis r6, 0x4330
    sth r0, 0xe(r4)
    lfd f3, lbl_80279FB0(r2)
    lhz r7, 0xe(r4)
    lhz r0, 0xc(r4)
    stw r7, 0xc(r1)
    lfs f4, 0x4(r4)
    stw r6, 0x8(r1)
    lfs f0, 0x8(r4)
    lfd f2, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f1, f0, f4
    fsubs f2, f2, f3
    stw r6, 0x10(r1)
    lfd f0, 0x10(r1)
    fmuls f1, f2, f1
    fsubs f0, f0, f3
    fdivs f0, f1, f0
    fadds f0, f4, f0
    stfs f0, 0x0(r3)
    b lbl_800E3878
lbl_800E3764:
    li r0, 0x1
    stw r0, 0x0(r4)
    b lbl_800E3878
lbl_800E3770:
    lhz r6, 0xe(r4)
    lhz r0, 0xc(r4)
    cmplw r6, r0
    bge lbl_800E37E8
    addi r6, r6, 0x1
    lis r0, 0x4330
    sth r6, 0xe(r4)
    lfd f2, lbl_80279FB8(r2)
    lhz r6, 0xe(r4)
    lhz r7, 0xc(r4)
    mullw r6, r6, r6
    stw r0, 0x10(r1)
    lfs f3, 0x4(r4)
    lfs f0, 0x8(r4)
    stw r0, 0x8(r1)
    fsubs f0, f0, f3
    mullw r0, r7, r7
    xoris r6, r6, 0x8000
    stw r6, 0x14(r1)
    lfd f1, 0x10(r1)
    xoris r0, r0, 0x8000
    fsubs f4, f1, f2
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fmuls f0, f4, f0
    fsubs f1, f1, f2
    fdivs f0, f0, f1
    fadds f0, f3, f0
    stfs f0, 0x0(r3)
    b lbl_800E3878
lbl_800E37E8:
    li r0, 0x1
    stw r0, 0x0(r4)
    b lbl_800E3878
lbl_800E37F4:
    lhz r6, 0xe(r4)
    lhz r0, 0xc(r4)
    cmplw r6, r0
    bge lbl_800E3870
    addi r0, r6, 0x1
    lis r6, 0x4330
    sth r0, 0xe(r4)
    lfd f2, lbl_80279FB8(r2)
    lhz r8, 0xc(r4)
    lhz r7, 0xe(r4)
    mullw r0, r8, r8
    stw r6, 0x10(r1)
    subf r7, r7, r8
    lfs f3, 0x8(r4)
    lfs f0, 0x4(r4)
    xoris r7, r7, 0x8000
    stw r7, 0x14(r1)
    xoris r0, r0, 0x8000
    fsubs f1, f0, f3
    lfd f0, 0x10(r1)
    stw r0, 0xc(r1)
    fsubs f0, f0, f2
    stw r6, 0x8(r1)
    fmuls f4, f0, f0
    lfd f0, 0x8(r1)
    fsubs f0, f0, f2
    fmuls f1, f4, f1
    fdivs f0, f1, f0
    fadds f0, f3, f0
    stfs f0, 0x0(r3)
    b lbl_800E3878
lbl_800E3870:
    li r0, 0x1
    stw r0, 0x0(r4)
lbl_800E3878:
    addi r5, r5, 0x1
    bdnz lbl_800E36C8
lbl_800E3880:
    addi r1, r1, 0x20
    blr
}

asm void fn_800E3888() {
    nofralloc
    stw r4, 0x0(r3)
    li r0, 0x0
    stfs f1, 0x4(r3)
    stfs f2, 0x8(r3)
    sth r0, 0xe(r3)
    sth r5, 0xc(r3)
    blr
}

asm void fn_800E38A4() {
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
    stw r31, 0x5c(r1)
    stw r30, 0x58(r1)
    stw r29, 0x54(r1)
    lwz r7, 0x28(r3)
    fmr f26, f1
    lwz r3, 0x24(r3)
    mr r29, r4
    lfs f0, 0xc(r7)
    mr r30, r5
    lfs f2, 0xc(r3)
    lfs f1, 0x14(r3)
    mr r31, r6
    fsubs f5, f2, f0
    lfs f0, 0x14(r7)
    lfs f4, 0x10(r3)
    fsubs f3, f1, f0
    lfs f0, 0x10(r7)
    fmuls f2, f5, f5
    fsubs f4, f4, f0
    lfs f0, lbl_80279FA8(r2)
    fmuls f1, f3, f3
    stfs f5, 0xc(r1)
    fadds f2, f2, f1
    stfs f4, 0x10(r1)
    stfs f3, 0x14(r1)
    fcmpo cr0, f2, f0
    ble lbl_800E3998
    frsqrte f1, f2
    lfd f4, lbl_80279FC0(r2)
    lfd f3, lbl_80279FC8(r2)
    fmul f0, f1, f1
    fmul f1, f4, f1
    fnmsub f0, f2, f0, f3
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f4, f1
    fnmsub f0, f2, f0, f3
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f4, f1
    fnmsub f0, f2, f0, f3
    fmul f0, f1, f0
    fmul f0, f2, f0
    frsp f0, f0
    stfs f0, 0x8(r1)
    lfs f2, 0x8(r1)
lbl_800E3998:
    lfs f1, 0x10(r1)
    bl atan2
    lfs f0, 0x14(r1)
    frsp f27, f1
    lfs f1, 0xc(r1)
    fneg f2, f0
    bl atan2
    frsp f28, f1
    fmr f1, f27
    bl sin
    frsp f31, f1
    fmr f1, f27
    bl cos
    frsp f30, f1
    fmr f1, f28
    bl sin
    frsp f29, f1
    fmr f1, f28
    bl cos
    frsp f28, f1
    fmr f1, f26
    bl sin
    frsp f27, f1
    fmr f1, f26
    bl cos
    frsp f0, f1
    li r0, 0x4
    mr r3, r29
    mr r5, r30
    addi r4, r1, 0x18
    mtctr r0
lbl_800E3A14:
    lfs f1, 0x0(r3)
    lfs f2, 0x4(r3)
    stfs f1, 0x0(r4)
    lfs f1, 0x8(r3)
    addi r3, r3, 0xc
    stfs f2, 0x4(r4)
    lfs f3, 0x0(r31)
    stfs f1, 0x8(r4)
    lfs f2, 0x4(r31)
    lfs f4, 0x0(r4)
    lfs f1, 0x8(r31)
    fmuls f3, f4, f3
    stfs f3, 0x0(r4)
    lfs f3, 0x4(r4)
    fmuls f2, f3, f2
    stfs f2, 0x4(r4)
    lfs f2, 0x8(r4)
    fmuls f1, f2, f1
    stfs f1, 0x8(r4)
    lfs f1, 0x4(r4)
    lfs f3, 0x0(r4)
    fmuls f2, f1, f27
    stfs f1, 0x10(r1)
    fmuls f1, f1, f0
    stfs f3, 0xc(r1)
    fmsubs f2, f3, f0, f2
    fmadds f1, f3, f27, f1
    stfs f2, 0x0(r4)
    stfs f1, 0x4(r4)
    lfs f1, 0x8(r4)
    lfs f3, 0x4(r4)
    fmuls f2, f1, f31
    stfs f1, 0x14(r1)
    fmuls f1, f1, f30
    stfs f3, 0x10(r1)
    fmsubs f2, f3, f30, f2
    fmadds f1, f3, f31, f1
    stfs f2, 0x4(r4)
    stfs f1, 0x8(r4)
    lfs f1, 0x8(r4)
    lfs f3, 0x0(r4)
    fmuls f2, f1, f29
    stfs f1, 0x14(r1)
    fmuls f1, f1, f28
    stfs f3, 0xc(r1)
    fmsubs f2, f3, f28, f2
    fmadds f1, f3, f29, f1
    stfs f2, 0x0(r4)
    stfs f1, 0x8(r4)
    lfs f1, 0x0(r4)
    lfs f2, 0x4(r4)
    stfs f1, 0x0(r5)
    lfs f1, 0x8(r4)
    addi r4, r4, 0xc
    stfs f2, 0x4(r5)
    stfs f1, 0x8(r5)
    addi r5, r5, 0xc
    bdnz lbl_800E3A14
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
    lwz r31, 0x5c(r1)
    lwz r30, 0x58(r1)
    lwz r0, 0xc4(r1)
    lwz r29, 0x54(r1)
    mtlr r0
    addi r1, r1, 0xc0
    blr
}

asm void fn_800E3B48() {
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
    lwz r7, 0x28(r3)
    mr r29, r4
    lwz r3, 0x24(r3)
    mr r30, r5
    lfs f0, 0xc(r7)
    mr r31, r6
    lfs f2, 0xc(r3)
    lfs f1, 0x14(r3)
    fsubs f5, f2, f0
    lfs f0, 0x14(r7)
    lfs f4, 0x10(r3)
    fsubs f3, f1, f0
    lfs f0, 0x10(r7)
    fmuls f2, f5, f5
    fsubs f4, f4, f0
    lfs f0, lbl_80279FA8(r2)
    fmuls f1, f3, f3
    stfs f5, 0xc(r1)
    fadds f2, f2, f1
    stfs f4, 0x10(r1)
    stfs f3, 0x14(r1)
    fcmpo cr0, f2, f0
    ble lbl_800E3C28
    frsqrte f1, f2
    lfd f4, lbl_80279FC0(r2)
    lfd f3, lbl_80279FC8(r2)
    fmul f0, f1, f1
    fmul f1, f4, f1
    fnmsub f0, f2, f0, f3
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f4, f1
    fnmsub f0, f2, f0, f3
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f4, f1
    fnmsub f0, f2, f0, f3
    fmul f0, f1, f0
    fmul f0, f2, f0
    frsp f0, f0
    stfs f0, 0x8(r1)
    lfs f2, 0x8(r1)
lbl_800E3C28:
    lfs f1, 0x10(r1)
    bl atan2
    lfs f0, 0x14(r1)
    frsp f29, f1
    lfs f1, 0xc(r1)
    fneg f2, f0
    bl atan2
    frsp f28, f1
    fmr f1, f29
    bl sin
    frsp f31, f1
    fmr f1, f29
    bl cos
    frsp f30, f1
    fmr f1, f28
    bl sin
    frsp f29, f1
    fmr f1, f28
    bl cos
    frsp f4, f1
    li r0, 0x4
    mr r3, r29
    mr r5, r30
    addi r4, r1, 0x18
    mtctr r0
lbl_800E3C8C:
    lfs f0, 0x0(r3)
    lfs f1, 0x4(r3)
    stfs f0, 0x0(r4)
    lfs f0, 0x8(r3)
    addi r3, r3, 0xc
    stfs f1, 0x4(r4)
    lfs f2, 0x0(r31)
    stfs f0, 0x8(r4)
    lfs f1, 0x4(r31)
    lfs f3, 0x0(r4)
    lfs f0, 0x8(r31)
    fmuls f2, f3, f2
    stfs f2, 0x0(r4)
    lfs f2, 0x4(r4)
    fmuls f1, f2, f1
    stfs f1, 0x4(r4)
    lfs f1, 0x8(r4)
    fmuls f0, f1, f0
    stfs f0, 0x8(r4)
    lfs f0, 0x8(r4)
    lfs f2, 0x4(r4)
    fmuls f1, f0, f31
    stfs f0, 0x14(r1)
    fmuls f0, f0, f30
    stfs f2, 0x10(r1)
    fmsubs f1, f2, f30, f1
    fmadds f0, f2, f31, f0
    stfs f1, 0x4(r4)
    stfs f0, 0x8(r4)
    lfs f0, 0x8(r4)
    lfs f2, 0x0(r4)
    fmuls f1, f0, f29
    stfs f0, 0x14(r1)
    fmuls f0, f0, f4
    stfs f2, 0xc(r1)
    fmsubs f1, f2, f4, f1
    fmadds f0, f2, f29, f0
    stfs f1, 0x0(r4)
    stfs f0, 0x8(r4)
    lfs f0, 0x0(r4)
    lfs f1, 0x4(r4)
    stfs f0, 0x0(r5)
    lfs f0, 0x8(r4)
    addi r4, r4, 0xc
    stfs f1, 0x4(r5)
    stfs f0, 0x8(r5)
    addi r5, r5, 0xc
    bdnz lbl_800E3C8C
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

asm void fn_800E3D88() {
    nofralloc
    fneg f3, f1
    lfs f0, lbl_80279FA8(r2)
    fneg f4, f2
    stfs f3, 0x0(r3)
    stfs f2, 0x4(r3)
    stfs f0, 0x8(r3)
    stfs f1, 0xc(r3)
    stfs f2, 0x10(r3)
    stfs f0, 0x14(r3)
    stfs f1, 0x18(r3)
    stfs f4, 0x1c(r3)
    stfs f0, 0x20(r3)
    stfs f3, 0x24(r3)
    stfs f4, 0x28(r3)
    stfs f0, 0x2c(r3)
    blr
}

asm void fn_800E3DC8() {
    nofralloc
    stwu r1, -0x20(r1)
    addi r0, r5, 0x2
    srawi r5, r0, 2
    lwz r7, lbl_8027703C(r13)
    rlwinm r8, r5, 2, 16, 29
    addi r0, r5, 0x1000
    lfs f5, 0xc(r4)
    lfs f1, 0x8(r6)
    rlwinm r0, r0, 2, 16, 29
    lfsx f0, r7, r8
    lfs f3, 0x1c(r4)
    fmuls f0, f1, f0
    lfs f2, 0x0(r6)
    lfsx f1, r7, r0
    lfs f4, 0x2c(r4)
    fmadds f0, f2, f1, f0
    stfs f3, 0xc(r1)
    stfs f5, 0x8(r1)
    fadds f0, f5, f0
    stfs f4, 0x10(r1)
    stfs f0, 0x0(r3)
    lfs f0, 0x4(r6)
    fadds f0, f3, f0
    stfs f0, 0x4(r3)
    lwz r4, lbl_8027703C(r13)
    lfs f1, 0x8(r6)
    lfsx f2, r4, r8
    lfsx f0, r4, r0
    fneg f2, f2
    lfs f3, 0x0(r6)
    fmuls f0, f1, f0
    fmadds f0, f3, f2, f0
    fadds f0, f4, f0
    stfs f0, 0x8(r3)
    addi r1, r1, 0x20
    blr
}

asm void fn_800E3E58() {
    nofralloc
    addi r0, r5, 0x2
    lwz r7, lbl_8027703C(r13)
    srawi r5, r0, 2
    lfs f1, 0x8(r6)
    rlwinm r8, r5, 2, 16, 29
    lfs f2, 0x0(r6)
    lfsx f0, r7, r8
    addi r0, r5, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfs f3, 0x0(r4)
    fmuls f0, f1, f0
    lfsx f1, r7, r0
    fmadds f0, f2, f1, f0
    fadds f0, f3, f0
    stfs f0, 0x0(r3)
    lfs f1, 0x4(r4)
    lfs f0, 0x4(r6)
    fadds f0, f1, f0
    stfs f0, 0x4(r3)
    lwz r5, lbl_8027703C(r13)
    lfs f1, 0x8(r6)
    lfsx f2, r5, r8
    lfsx f0, r5, r0
    fneg f2, f2
    lfs f3, 0x0(r6)
    fmuls f0, f1, f0
    lfs f1, 0x8(r4)
    fmadds f0, f3, f2, f0
    fadds f0, f1, f0
    stfs f0, 0x8(r3)
    blr
}

asm void fn_800E3ED4() {
    nofralloc
    addi r0, r4, 0x2
    lwz r6, lbl_8027703C(r13)
    srawi r4, r0, 2
    lfs f1, 0x8(r5)
    rlwinm r7, r4, 2, 16, 29
    lfs f2, 0x0(r5)
    lfsx f0, r6, r7
    addi r0, r4, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfs f3, 0x0(r3)
    fmuls f0, f1, f0
    lfsx f1, r6, r0
    fmadds f0, f2, f1, f0
    fadds f0, f3, f0
    stfs f0, 0x0(r3)
    lfs f1, 0x4(r3)
    lfs f0, 0x4(r5)
    fadds f0, f1, f0
    stfs f0, 0x4(r3)
    lwz r4, lbl_8027703C(r13)
    lfs f1, 0x8(r5)
    lfsx f2, r4, r7
    lfsx f0, r4, r0
    fneg f2, f2
    lfs f3, 0x0(r5)
    fmuls f0, f1, f0
    lfs f1, 0x8(r3)
    fmadds f0, f3, f2, f0
    fadds f0, f1, f0
    stfs f0, 0x8(r3)
    blr
}

asm void fn_800E3F50() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stfd f30, 0x40(r1)
    psq_st f30, 0x48(r1), 0, 0
    stfd f29, 0x30(r1)
    psq_st f29, 0x38(r1), 0, 0
    stfd f28, 0x20(r1)
    psq_st f28, 0x28(r1), 0, 0
    stfd f27, 0x10(r1)
    psq_st f27, 0x18(r1), 0, 0
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    mr r31, r4
    fmr f30, f3
    lfs f4, 0x0(r4)
    lfs f0, 0x0(r3)
    fmr f28, f1
    fmr f29, f2
    fsubs f27, f4, f0
    fneg f31, f30
    fmuls f1, f27, f28
    fmr f2, f31
    bl fn_800E413C
    fabs f0, f1
    fcmpo cr0, f0, f29
    bge lbl_800E4008
    fabs f0, f27
    fcmpo cr0, f0, f29
    ble lbl_800E4008
    lfs f0, lbl_80279FA8(r2)
    fcmpo cr0, f1, f0
    ble lbl_800E3FEC
    lfs f0, 0x0(r30)
    fadds f0, f0, f29
    stfs f0, 0x0(r30)
lbl_800E3FEC:
    lfs f0, lbl_80279FA8(r2)
    fcmpo cr0, f1, f0
    bge lbl_800E4014
    lfs f0, 0x0(r30)
    fsubs f0, f0, f29
    stfs f0, 0x0(r30)
    b lbl_800E4014
lbl_800E4008:
    lfs f0, 0x0(r30)
    fadds f0, f0, f1
    stfs f0, 0x0(r30)
lbl_800E4014:
    lfs f1, 0x4(r31)
    fmr f2, f31
    lfs f0, 0x4(r30)
    fmr f3, f30
    fsubs f27, f1, f0
    fmuls f1, f27, f28
    bl fn_800E413C
    fabs f0, f1
    fcmpo cr0, f0, f29
    bge lbl_800E407C
    fabs f0, f27
    fcmpo cr0, f0, f29
    ble lbl_800E407C
    lfs f0, lbl_80279FA8(r2)
    fcmpo cr0, f1, f0
    ble lbl_800E4060
    lfs f0, 0x4(r30)
    fadds f0, f0, f29
    stfs f0, 0x4(r30)
lbl_800E4060:
    lfs f0, lbl_80279FA8(r2)
    fcmpo cr0, f1, f0
    bge lbl_800E4088
    lfs f0, 0x4(r30)
    fsubs f0, f0, f29
    stfs f0, 0x4(r30)
    b lbl_800E4088
lbl_800E407C:
    lfs f0, 0x4(r30)
    fadds f0, f0, f1
    stfs f0, 0x4(r30)
lbl_800E4088:
    lfs f1, 0x8(r31)
    fmr f2, f31
    lfs f0, 0x8(r30)
    fmr f3, f30
    fsubs f30, f1, f0
    fmuls f1, f30, f28
    bl fn_800E413C
    fabs f0, f1
    fcmpo cr0, f0, f29
    bge lbl_800E40F0
    fabs f0, f30
    fcmpo cr0, f0, f29
    ble lbl_800E40F0
    lfs f0, lbl_80279FA8(r2)
    fcmpo cr0, f1, f0
    ble lbl_800E40D4
    lfs f0, 0x8(r30)
    fadds f0, f0, f29
    stfs f0, 0x8(r30)
lbl_800E40D4:
    lfs f0, lbl_80279FA8(r2)
    fcmpo cr0, f1, f0
    bge lbl_800E40FC
    lfs f0, 0x8(r30)
    fsubs f0, f0, f29
    stfs f0, 0x8(r30)
    b lbl_800E40FC
lbl_800E40F0:
    lfs f0, 0x8(r30)
    fadds f0, f0, f1
    stfs f0, 0x8(r30)
lbl_800E40FC:
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    psq_l f30, 0x48(r1), 0, 0
    lfd f30, 0x40(r1)
    psq_l f29, 0x38(r1), 0, 0
    lfd f29, 0x30(r1)
    psq_l f28, 0x28(r1), 0, 0
    lfd f28, 0x20(r1)
    psq_l f27, 0x18(r1), 0, 0
    lfd f27, 0x10(r1)
    lwz r31, 0xc(r1)
    lwz r0, 0x64(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_800E413C() {
    nofralloc
    fcmpo cr0, f1, f2
    ble lbl_800E4148
    b lbl_800E414C
lbl_800E4148:
    fmr f1, f2
lbl_800E414C:
    fcmpo cr0, f1, f3
    bltlr
    fmr f1, f3
    blr
}

asm void fn_800E415C() {
    nofralloc
    cmpw r3, r4
    ble lbl_800E4168
    mr r4, r3
lbl_800E4168:
    cmpw r4, r5
    bge lbl_800E4174
    mr r5, r4
lbl_800E4174:
    mr r3, r5
    blr
}

asm void fn_800E417C() {
    nofralloc
    stwu r1, -0x50(r1)
    lis r0, 0x4330
    lfd f2, lbl_80279FB0(r2)
    lbz r5, 0x0(r4)
    stw r0, 0x8(r1)
    stw r5, 0xc(r1)
    lfd f0, 0x8(r1)
    stw r0, 0x18(r1)
    fsubs f0, f0, f2
    stw r0, 0x28(r1)
    fmuls f0, f0, f1
    stw r0, 0x38(r1)
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
    stb r0, 0x0(r3)
    lbz r0, 0x1(r4)
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f2
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r0, 0x24(r1)
    stb r0, 0x1(r3)
    lbz r0, 0x2(r4)
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f2
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x30(r1)
    lwz r0, 0x34(r1)
    stb r0, 0x2(r3)
    lbz r0, 0x3(r4)
    stw r0, 0x3c(r1)
    lfd f0, 0x38(r1)
    fsubs f0, f0, f2
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x40(r1)
    lwz r0, 0x44(r1)
    stb r0, 0x3(r3)
    addi r1, r1, 0x50
    blr
}

asm void fn_800E4230() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, 0x140(r3)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_800E4254
    lwz r0, 0x12c(r3)
    rlwinm. r0, r0, 0, 5, 5
    bne lbl_800E4260
lbl_800E4254:
    lwz r0, 0x14c(r3)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_800E4268
lbl_800E4260:
    li r3, 0x1
    b lbl_800E42E0
lbl_800E4268:
    lwz r4, 0x0(r3)
    rlwinm. r0, r4, 0, 7, 7
    beq lbl_800E42A4
    bl fn_8004F550
    lwz r0, 0x140(r3)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_800E4290
    lwz r0, 0x12c(r3)
    rlwinm. r0, r0, 0, 5, 5
    bne lbl_800E429C
lbl_800E4290:
    lwz r0, 0x14c(r3)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_800E42DC
lbl_800E429C:
    li r3, 0x1
    b lbl_800E42E0
lbl_800E42A4:
    rlwinm. r0, r4, 0, 8, 8
    beq lbl_800E42DC
    bl fn_8004F570
    lwz r0, 0x140(r3)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_800E42C8
    lwz r0, 0x12c(r3)
    rlwinm. r0, r0, 0, 5, 5
    bne lbl_800E42D4
lbl_800E42C8:
    lwz r0, 0x14c(r3)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_800E42DC
lbl_800E42D4:
    li r3, 0x1
    b lbl_800E42E0
lbl_800E42DC:
    li r3, 0x0
lbl_800E42E0:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E42F0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    ble lbl_800E4354
    lwz r4, 0x0(r3)
    rlwinm. r0, r4, 0, 7, 7
    beq lbl_800E432C
    bl fn_8004F550
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    ble lbl_800E4354
    li r3, 0x1
    b lbl_800E4358
lbl_800E432C:
    rlwinm. r0, r4, 0, 8, 8
    beq lbl_800E434C
    bl fn_8004F570
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    ble lbl_800E4354
    li r3, 0x1
    b lbl_800E4358
lbl_800E434C:
    li r3, 0x1
    b lbl_800E4358
lbl_800E4354:
    li r3, 0x0
lbl_800E4358:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E4368() {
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

asm void fn_800E43A8() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stfd f31, 0xa0(r1)
    psq_st f31, 0xa8(r1), 0, 0
    stw r31, 0x9c(r1)
    stw r30, 0x98(r1)
    stw r29, 0x94(r1)
    mr r29, r3
    mr r31, r4
    mr r30, r5
    bl HSD_CObjGetCurrent
    lha r4, 0x32(r29)
    lis r0, 0x4330
    stw r0, 0x8(r1)
    li r3, 0x98
    xoris r0, r4, 0x8000
    lfd f2, lbl_80279FE0(r2)
    stw r0, 0xc(r1)
    li r4, 0x0
    lfs f0, lbl_80279FD0(r2)
    li r5, 0x4
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    fmuls f31, f1, f0
    bl GXBegin
    addi r0, r30, 0x2
    lfs f0, 0x0(r31)
    srawi r5, r0, 2
    lfs f1, 0x4(r31)
    addi r0, r5, 0x1000
    lwz r4, lbl_8027703C(r13)
    rlwinm r3, r0, 2, 16, 29
    fctiwz f0, f0
    lfsx f3, r4, r3
    rlwinm r0, r5, 2, 16, 29
    lfsx f2, r4, r0
    fctiwz f1, f1
    fmuls f3, f31, f3
    addi r0, r30, 0x4002
    fmuls f2, f31, f2
    stfd f0, 0x28(r1)
    srawi r10, r0, 2
    fctiwz f3, f3
    fctiwz f0, f2
    addis r6, r30, 0x1
    subi r0, r6, 0x3ffe
    stfd f1, 0x20(r1)
    srawi r11, r0, 2
    stfd f3, 0x10(r1)
    lwz r0, 0x2c(r1)
    addi r5, r11, 0x1000
    stfd f0, 0x18(r1)
    lis r3, 0xcc01
    lwz r8, 0x14(r1)
    addi r7, r10, 0x1000
    lwz r12, 0x1c(r1)
    rlwinm r5, r5, 2, 16, 29
    add r0, r0, r8
    lwz r9, 0x24(r1)
    sth r0, -0x8000(r3)
    rlwinm r8, r7, 2, 16, 29
    add r9, r9, r12
    rlwinm r7, r10, 2, 16, 29
    sth r9, -0x8000(r3)
    rlwinm r0, r11, 2, 16, 29
    lfs f0, lbl_80279FD4(r2)
    stfs f0, -0x8000(r3)
    lfs f0, lbl_80279FD4(r2)
    stfs f0, -0x8000(r3)
    lfsx f0, r4, r8
    lfsx f1, r4, r7
    fmuls f3, f31, f0
    lfs f0, 0x0(r31)
    fmuls f2, f31, f1
    lfs f1, 0x4(r31)
    fctiwz f0, f0
    fctiwz f3, f3
    fctiwz f2, f2
    fctiwz f1, f1
    stfd f0, 0x48(r1)
    stfd f3, 0x30(r1)
    lwz r7, 0x4c(r1)
    stfd f2, 0x38(r1)
    lwz r8, 0x34(r1)
    stfd f1, 0x40(r1)
    add r7, r7, r8
    lwz r9, 0x3c(r1)
    lwz r8, 0x44(r1)
    sth r7, -0x8000(r3)
    add r7, r8, r9
    sth r7, -0x8000(r3)
    lfs f0, lbl_80279FD8(r2)
    stfs f0, -0x8000(r3)
    lfs f0, lbl_80279FD4(r2)
    stfs f0, -0x8000(r3)
    lfsx f0, r4, r0
    lfsx f2, r4, r5
    fmuls f0, f31, f0
    lfs f1, 0x4(r31)
    fmuls f2, f31, f2
    fctiwz f1, f1
    fctiwz f0, f0
    fctiwz f2, f2
    stfd f1, 0x58(r1)
    stfd f0, 0x60(r1)
    lwz r5, 0x5c(r1)
    stfd f2, 0x50(r1)
    lwz r0, 0x64(r1)
    lwz r8, 0x54(r1)
    add r0, r5, r0
    extsh r7, r0
    lfs f0, 0x0(r31)
    subi r0, r6, 0x7ffe
    srawi r5, r0, 2
    fctiwz f0, f0
    addi r0, r5, 0x1000
    rlwinm r0, r0, 2, 16, 29
    rlwinm r5, r5, 2, 16, 29
    stfd f0, 0x68(r1)
    lwz r6, 0x6c(r1)
    add r6, r6, r8
    sth r6, -0x8000(r3)
    sth r7, -0x8000(r3)
    lfs f0, lbl_80279FD4(r2)
    stfs f0, -0x8000(r3)
    lfs f0, lbl_80279FD8(r2)
    stfs f0, -0x8000(r3)
    lfsx f0, r4, r0
    lfsx f2, r4, r5
    fmuls f0, f31, f0
    lfs f1, 0x0(r31)
    fmuls f2, f31, f2
    lfs f3, 0x4(r31)
    fctiwz f1, f1
    fctiwz f0, f0
    fctiwz f3, f3
    fctiwz f2, f2
    stfd f1, 0x80(r1)
    stfd f0, 0x88(r1)
    lwz r4, 0x84(r1)
    stfd f3, 0x70(r1)
    lwz r0, 0x8c(r1)
    stfd f2, 0x78(r1)
    add r0, r4, r0
    lwz r5, 0x74(r1)
    lwz r4, 0x7c(r1)
    sth r0, -0x8000(r3)
    add r0, r5, r4
    sth r0, -0x8000(r3)
    lfs f0, lbl_80279FD8(r2)
    stfs f0, -0x8000(r3)
    lfs f0, lbl_80279FD8(r2)
    stfs f0, -0x8000(r3)
    psq_l f31, 0xa8(r1), 0, 0
    lwz r0, 0xb4(r1)
    lfd f31, 0xa0(r1)
    lwz r31, 0x9c(r1)
    lwz r30, 0x98(r1)
    lwz r29, 0x94(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_800E4634() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    mr r31, r3
    stw r30, 0x48(r1)
    mr r30, r4
    bl HSD_CObjGetCurrent
    lha r6, 0x32(r31)
    li r3, 0x98
    li r4, 0x0
    li r5, 0x4
    srwi r0, r6, 31
    add r0, r0, r6
    srawi r0, r0, 1
    extsh r31, r0
    bl GXBegin
    lfs f0, 0x0(r30)
    lis r4, 0xcc01
    lfs f1, 0x4(r30)
    fctiwz f0, f0
    fctiwz f1, f1
    stfd f0, 0x10(r1)
    stfd f1, 0x8(r1)
    lwz r0, 0x14(r1)
    lwz r3, 0xc(r1)
    subf r0, r31, r0
    sth r0, -0x8000(r4)
    subf r3, r31, r3
    sth r3, -0x8000(r4)
    lfs f0, lbl_80279FD4(r2)
    stfs f0, -0x8000(r4)
    lfs f0, lbl_80279FD4(r2)
    stfs f0, -0x8000(r4)
    lfs f0, 0x0(r30)
    lfs f1, 0x4(r30)
    fctiwz f0, f0
    fctiwz f1, f1
    stfd f0, 0x20(r1)
    stfd f1, 0x18(r1)
    lwz r0, 0x24(r1)
    lwz r3, 0x1c(r1)
    add r0, r0, r31
    sth r0, -0x8000(r4)
    subf r3, r31, r3
    sth r3, -0x8000(r4)
    lfs f0, lbl_80279FD8(r2)
    stfs f0, -0x8000(r4)
    lfs f0, lbl_80279FD4(r2)
    stfs f0, -0x8000(r4)
    lfs f0, 0x0(r30)
    lfs f1, 0x4(r30)
    fctiwz f0, f0
    fctiwz f1, f1
    stfd f0, 0x30(r1)
    stfd f1, 0x28(r1)
    lwz r0, 0x34(r1)
    lwz r3, 0x2c(r1)
    subf r0, r31, r0
    sth r0, -0x8000(r4)
    add r3, r3, r31
    sth r3, -0x8000(r4)
    lfs f0, lbl_80279FD4(r2)
    stfs f0, -0x8000(r4)
    lfs f0, lbl_80279FD8(r2)
    stfs f0, -0x8000(r4)
    lfs f0, 0x0(r30)
    lfs f1, 0x4(r30)
    fctiwz f0, f0
    fctiwz f1, f1
    stfd f0, 0x40(r1)
    stfd f1, 0x38(r1)
    lwz r0, 0x44(r1)
    lwz r3, 0x3c(r1)
    add r0, r0, r31
    sth r0, -0x8000(r4)
    add r3, r3, r31
    sth r3, -0x8000(r4)
    lfs f0, lbl_80279FD8(r2)
    stfs f0, -0x8000(r4)
    lfs f0, lbl_80279FD8(r2)
    stfs f0, -0x8000(r4)
    lwz r31, 0x4c(r1)
    lwz r0, 0x54(r1)
    lwz r30, 0x48(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800E4794() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    li r3, 0x1
    stw r0, 0x44(r1)
    bl GXSetNumChans
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x2
    li r9, 0x2
    bl GXSetChanCtrl
    li r3, 0x2
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x2
    li r9, 0x2
    bl GXSetChanCtrl
    lwz r0, lbl_802769E8(r13)
    addi r4, r1, 0xc
    li r3, 0x4
    stw r0, 0xc(r1)
    bl GXSetChanAmbColor
    lwz r0, lbl_802769EC(r13)
    addi r4, r1, 0x8
    li r3, 0x4
    stw r0, 0x8(r1)
    bl GXSetChanMatColor
    li r3, 0x0
    li r4, 0x7
    li r5, 0x0
    bl GXSetZMode
    li r3, 0x1
    li r4, 0x4
    li r5, 0x1
    li r6, 0x0
    bl GXSetBlendMode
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
    li r5, 0x2
    li r6, 0x8
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x0
    li r4, 0x7
    li r5, 0x1
    li r6, 0x4
    li r7, 0x7
    bl GXSetTevAlphaIn
    li r3, 0x7
    li r4, 0x0
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    bl GXSetAlphaCompare
    li r3, 0x1
    bl GXSetZCompLoc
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
    bl HSD_CObjGetCurrent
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
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_800E494C() {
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
    stmw r25, 0x64(r1)
    mr r30, r3
    lfs f1, lbl_80279FE8(r2)
    lfs f0, 0x30(r3)
    mr r28, r4
    lfs f2, 0x34(r3)
    mr r26, r5
    fctiwz f3, f0
    lfs f0, 0x38(r3)
    fctiwz f2, f2
    lfs f30, lbl_80279FD8(r2)
    fmuls f1, f1, f0
    stfd f3, 0x48(r1)
    stfd f2, 0x50(r1)
    lwz r25, 0x4c(r1)
    lwz r27, 0x54(r1)
    bl __cvt_fp2unsigned
    mr r29, r3
    mr r3, r26
    addi r4, r1, 0x18
    bl HSD_CObjGetViewingMtx
    lfs f0, lbl_80279FD4(r2)
    addi r4, r1, 0xc
    mr r5, r4
    addi r3, r1, 0x18
    stfs f0, 0x14(r1)
    stfs f0, 0xc(r1)
    lfs f0, 0x3c(r30)
    stfs f0, 0x10(r1)
    bl PSMTXMultVecSR
    lfs f1, 0xc(r1)
    addi r3, r1, 0xc
    lfs f0, 0x0(r28)
    mr r4, r26
    lfs f2, 0x10(r1)
    mr r5, r3
    fadds f0, f1, f0
    lfs f1, 0x14(r1)
    stfs f0, 0xc(r1)
    lfs f0, 0x4(r28)
    fadds f0, f2, f0
    stfs f0, 0x10(r1)
    lfs f0, 0x8(r28)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl fn_800E588C
    lfs f1, 0xc(r1)
    addi r3, r1, 0xc
    lfs f0, 0x30(r30)
    lfs f2, 0x10(r1)
    fsubs f1, f1, f0
    lfs f0, lbl_80279FD4(r2)
    stfs f1, 0xc(r1)
    lfs f1, 0x34(r30)
    fsubs f1, f2, f1
    stfs f0, 0x14(r1)
    stfs f1, 0x10(r1)
    bl PSVECMag
    fmr f31, f1
    mr r3, r25
    mr r4, r27
    addi r5, r1, 0x8
    bl GXPeekARGB
    lwz r0, 0x8(r1)
    cmplw r0, r29
    bge lbl_800E4AA0
    subf r0, r29, r0
    srawi r3, r0, 31
    xor r0, r3, r0
    subf r0, r3, r0
    cmpwi r0, 0x3e8
    ble lbl_800E4AA0
    lfs f0, lbl_80279FEC(r2)
    fsubs f30, f30, f0
lbl_800E4AA0:
    lfs f0, lbl_80279FD0(r2)
    extsh r30, r25
    lfd f28, lbl_80279FE0(r2)
    extsh r31, r27
    fmuls f29, f31, f0
    li r27, 0x0
    li r28, 0x2000
    lis r25, 0x4330
lbl_800E4AC0:
    addi r0, r28, 0x2
    lwz r4, lbl_8027703C(r13)
    srawi r5, r0, 2
    stw r25, 0x58(r1)
    addi r0, r5, 0x1000
    lfs f0, 0xc(r26)
    rlwinm r3, r0, 2, 16, 29
    lfsx f2, r4, r3
    rlwinm r0, r5, 2, 16, 29
    lfsx f1, r4, r0
    fmuls f2, f29, f2
    fmuls f1, f29, f1
    fctiwz f2, f2
    fctiwz f1, f1
    stfd f2, 0x50(r1)
    lwz r0, 0x54(r1)
    stfd f1, 0x48(r1)
    add r0, r30, r0
    extsh r4, r0
    lwz r3, 0x4c(r1)
    xoris r0, r4, 0x8000
    stw r0, 0x5c(r1)
    add r3, r31, r3
    extsh r5, r3
    lfd f1, 0x58(r1)
    fsubs f1, f1, f28
    fcmpo cr0, f1, f0
    blt lbl_800E4B8C
    lis r3, 0x4330
    stw r0, 0x5c(r1)
    lfs f0, 0x10(r26)
    stw r3, 0x58(r1)
    lfd f1, 0x58(r1)
    fsubs f1, f1, f28
    fcmpo cr0, f1, f0
    bgt lbl_800E4B8C
    xoris r0, r5, 0x8000
    stw r3, 0x58(r1)
    lfs f0, 0x14(r26)
    stw r0, 0x5c(r1)
    lfd f1, 0x58(r1)
    fsubs f1, f1, f28
    fcmpo cr0, f1, f0
    blt lbl_800E4B8C
    stw r0, 0x5c(r1)
    lfs f0, 0x18(r26)
    stw r3, 0x58(r1)
    lfd f1, 0x58(r1)
    fsubs f1, f1, f28
    fcmpo cr0, f1, f0
    ble lbl_800E4B98
lbl_800E4B8C:
    lfs f0, lbl_80279FF0(r2)
    fsubs f30, f30, f0
    b lbl_800E4BD4
lbl_800E4B98:
    clrlwi r3, r4, 16
    clrlwi r4, r5, 16
    addi r5, r1, 0x8
    bl GXPeekARGB
    lwz r0, 0x8(r1)
    cmplw r0, r29
    bge lbl_800E4BD4
    subf r0, r29, r0
    srawi r3, r0, 31
    xor r0, r3, r0
    subf r0, r3, r0
    cmpwi r0, 0x3e8
    ble lbl_800E4BD4
    lfs f0, lbl_80279FF0(r2)
    fsubs f30, f30, f0
lbl_800E4BD4:
    addi r27, r27, 0x1
    addi r28, r28, 0x4000
    cmpwi r27, 0x4
    blt lbl_800E4AC0
    li r27, 0x0
    lfd f29, lbl_80279FE0(r2)
    mr r28, r27
    lis r25, 0x4330
lbl_800E4BF4:
    addi r0, r28, 0x2
    lwz r4, lbl_8027703C(r13)
    srawi r5, r0, 2
    stw r25, 0x48(r1)
    addi r0, r5, 0x1000
    lfs f0, 0xc(r26)
    rlwinm r3, r0, 2, 16, 29
    lfsx f2, r4, r3
    rlwinm r0, r5, 2, 16, 29
    lfsx f1, r4, r0
    fmuls f2, f31, f2
    fmuls f1, f31, f1
    fctiwz f2, f2
    fctiwz f1, f1
    stfd f2, 0x58(r1)
    lwz r0, 0x5c(r1)
    stfd f1, 0x50(r1)
    add r0, r30, r0
    extsh r4, r0
    lwz r3, 0x54(r1)
    xoris r0, r4, 0x8000
    stw r0, 0x4c(r1)
    add r3, r31, r3
    extsh r5, r3
    lfd f1, 0x48(r1)
    fsubs f1, f1, f29
    fcmpo cr0, f1, f0
    blt lbl_800E4CC0
    lis r3, 0x4330
    stw r0, 0x5c(r1)
    lfs f0, 0x10(r26)
    stw r3, 0x58(r1)
    lfd f1, 0x58(r1)
    fsubs f1, f1, f29
    fcmpo cr0, f1, f0
    bgt lbl_800E4CC0
    xoris r0, r5, 0x8000
    stw r3, 0x58(r1)
    lfs f0, 0x14(r26)
    stw r0, 0x5c(r1)
    lfd f1, 0x58(r1)
    fsubs f1, f1, f29
    fcmpo cr0, f1, f0
    blt lbl_800E4CC0
    stw r0, 0x5c(r1)
    lfs f0, 0x18(r26)
    stw r3, 0x58(r1)
    lfd f1, 0x58(r1)
    fsubs f1, f1, f29
    fcmpo cr0, f1, f0
    ble lbl_800E4CCC
lbl_800E4CC0:
    lfs f0, lbl_80279FF0(r2)
    fsubs f30, f30, f0
    b lbl_800E4D08
lbl_800E4CCC:
    clrlwi r3, r4, 16
    clrlwi r4, r5, 16
    addi r5, r1, 0x8
    bl GXPeekARGB
    lwz r0, 0x8(r1)
    cmplw r0, r29
    bge lbl_800E4D08
    subf r0, r29, r0
    srawi r3, r0, 31
    xor r0, r3, r0
    subf r0, r3, r0
    cmpwi r0, 0x3e8
    ble lbl_800E4D08
    lfs f0, lbl_80279FF0(r2)
    fsubs f30, f30, f0
lbl_800E4D08:
    addi r27, r27, 0x1
    addi r28, r28, 0x2000
    cmpwi r27, 0x8
    blt lbl_800E4BF4
    fmr f1, f30
    psq_l f31, 0xb8(r1), 0, 0
    lfd f31, 0xb0(r1)
    psq_l f30, 0xa8(r1), 0, 0
    lfd f30, 0xa0(r1)
    psq_l f29, 0x98(r1), 0, 0
    lfd f29, 0x90(r1)
    psq_l f28, 0x88(r1), 0, 0
    lfd f28, 0x80(r1)
    lmw r25, 0x64(r1)
    lwz r0, 0xc4(r1)
    mtlr r0
    addi r1, r1, 0xc0
    blr
}

asm void fn_800E4D50() {
    nofralloc
    stwu r1, -0xd0(r1)
    mflr r0
    stw r0, 0xd4(r1)
    stfd f31, 0xc0(r1)
    psq_st f31, 0xc8(r1), 0, 0
    stfd f30, 0xb0(r1)
    psq_st f30, 0xb8(r1), 0, 0
    stfd f29, 0xa0(r1)
    psq_st f29, 0xa8(r1), 0, 0
    stfd f28, 0x90(r1)
    psq_st f28, 0x98(r1), 0, 0
    stfd f27, 0x80(r1)
    psq_st f27, 0x88(r1), 0, 0
    stw r31, 0x7c(r1)
    stw r30, 0x78(r1)
    stw r29, 0x74(r1)
    cmplwi r4, 0x2
    lwz r31, 0x2c(r3)
    bne lbl_800E53A8
    lwz r0, 0x4(r31)
    cmpwi r0, 0x0
    beq lbl_800E53A8
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 15, 15
    bne lbl_800E53A8
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r0, 0x2e(r3)
    clrlwi. r0, r0, 31
    beq lbl_800E53A8
    li r3, 0x0
    bl fn_8004F460
    cmpwi r3, 0x0
    beq lbl_800E4DDC
    b lbl_800E53A8
lbl_800E4DDC:
    lwz r3, 0x0(r31)
    rlwinm. r0, r3, 0, 14, 14
    beq lbl_800E4E04
    lfs f0, 0x24(r31)
    stfs f0, 0x38(r1)
    lfs f0, 0x28(r31)
    stfs f0, 0x3c(r1)
    lfs f0, 0x2c(r31)
    stfs f0, 0x40(r1)
    b lbl_800E4E4C
lbl_800E4E04:
    rlwinm. r0, r3, 0, 13, 13
    beq lbl_800E4E28
    lfs f0, 0x24(r31)
    stfs f0, 0x38(r1)
    lfs f0, 0x28(r31)
    stfs f0, 0x3c(r1)
    lfs f0, 0x2c(r31)
    stfs f0, 0x40(r1)
    b lbl_800E4E4C
lbl_800E4E28:
    rlwinm. r0, r3, 0, 12, 12
    beq lbl_800E4E4C
    lwz r3, 0x24(r31)
    lfs f0, 0xc(r3)
    stfs f0, 0x38(r1)
    lfs f0, 0x1c(r3)
    stfs f0, 0x3c(r1)
    lfs f0, 0x2c(r3)
    stfs f0, 0x40(r1)
lbl_800E4E4C:
    li r3, 0x0
    bl fn_8001D71C
    mr r0, r3
    addi r3, r31, 0x30
    mr r29, r0
    addi r5, r1, 0x38
    mr r4, r29
    bl fn_800E588C
    lfs f1, 0x30(r31)
    lfs f0, 0xc(r29)
    fcmpo cr0, f1, f0
    blt lbl_800E53A8
    lfs f0, 0x10(r29)
    fcmpo cr0, f1, f0
    ble lbl_800E4E8C
    b lbl_800E53A8
lbl_800E4E8C:
    lfs f1, 0x34(r31)
    lfs f0, 0x14(r29)
    fcmpo cr0, f1, f0
    blt lbl_800E53A8
    lfs f0, 0x18(r29)
    fcmpo cr0, f1, f0
    ble lbl_800E4EAC
    b lbl_800E53A8
lbl_800E4EAC:
    lwz r5, 0x28(r29)
    addi r3, r1, 0x20
    lwz r4, 0x24(r29)
    lfs f0, 0xc(r5)
    lfs f4, 0xc(r4)
    lfs f2, 0x38(r1)
    fsubs f3, f4, f0
    lfs f1, 0x3c(r1)
    lfs f0, 0x40(r1)
    fsubs f2, f4, f2
    stfs f3, 0x20(r1)
    lfs f4, 0x10(r4)
    lfs f3, 0x10(r5)
    fsubs f1, f4, f1
    fsubs f3, f4, f3
    stfs f3, 0x24(r1)
    lfs f4, 0x14(r4)
    lfs f3, 0x14(r5)
    fsubs f0, f4, f0
    fsubs f3, f4, f3
    stfs f2, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f3, 0x28(r1)
    stfs f0, 0x1c(r1)
    bl PSVECMag
    lfs f0, lbl_80279FD4(r2)
    fcmpu cr0, f0, f1
    beq lbl_800E4F4C
    lfs f0, lbl_80279FD8(r2)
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
    b lbl_800E4F90
lbl_800E4F4C:
    lfs f1, 0x20(r1)
    addi r3, r1, 0x20
    lfs f0, lbl_80279FF4(r2)
    fadds f0, f1, f0
    stfs f0, 0x20(r1)
    bl PSVECMag
    lfs f0, lbl_80279FD8(r2)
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
lbl_800E4F90:
    addi r3, r1, 0x14
    bl PSVECMag
    lfs f0, lbl_80279FD4(r2)
    fcmpu cr0, f0, f1
    beq lbl_800E4FD4
    lfs f0, lbl_80279FD8(r2)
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
    b lbl_800E5018
lbl_800E4FD4:
    lfs f1, 0x14(r1)
    addi r3, r1, 0x14
    lfs f0, lbl_80279FF4(r2)
    fadds f0, f1, f0
    stfs f0, 0x14(r1)
    bl PSVECMag
    lfs f0, lbl_80279FD8(r2)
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
lbl_800E5018:
    lfs f1, 0x24(r1)
    lfs f0, 0x18(r1)
    lfs f2, 0x20(r1)
    fmuls f0, f1, f0
    lfs f1, 0x14(r1)
    lfs f4, 0x28(r1)
    lfs f3, 0x1c(r1)
    fmadds f1, f2, f1, f0
    lfs f0, lbl_80279FD4(r2)
    fmadds f1, f4, f3, f1
    fcmpo cr0, f1, f0
    blt lbl_800E53A8
    mr r3, r31
    mr r5, r29
    addi r4, r1, 0x38
    bl fn_800E494C
    fmr f31, f1
    lfs f0, lbl_80279FD4(r2)
    fcmpo cr0, f31, f0
    cror eq, lt, eq
    beq lbl_800E53A8
    lfs f7, 0xc(r29)
    lis r0, 0x4330
    lfs f0, 0x10(r29)
    lfs f6, lbl_80279FD0(r2)
    fadds f1, f7, f0
    lfs f5, 0x14(r29)
    lfs f2, 0x18(r29)
    lfs f0, 0x30(r31)
    fmuls f30, f1, f6
    lfs f1, 0x34(r31)
    fadds f4, f5, f2
    stw r0, 0x50(r1)
    lfd f2, lbl_80279FE0(r2)
    fsubs f3, f0, f30
    fmuls f29, f4, f6
    stw r0, 0x60(r1)
    lfs f0, lbl_80279FF8(r2)
    fctiwz f3, f3
    fsubs f1, f1, f29
    stfd f3, 0x48(r1)
    fctiwz f1, f1
    lwz r0, 0x4c(r1)
    stfd f1, 0x58(r1)
    srawi r4, r0, 31
    xor r3, r4, r0
    lwz r0, 0x5c(r1)
    subf r3, r4, r3
    xoris r4, r3, 0x8000
    srawi r3, r0, 31
    stw r4, 0x54(r1)
    xor r0, r3, r0
    subf r0, r3, r0
    lfd f1, 0x50(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x64(r1)
    fsubs f3, f1, f2
    lfd f1, 0x60(r1)
    fmuls f0, f0, f3
    fsubs f1, f1, f2
    fcmpo cr0, f0, f1
    ble lbl_800E5120
    lfs f0, lbl_80279FFC(r2)
    fadds f0, f0, f7
    fsubs f4, f30, f0
    b lbl_800E5130
lbl_800E5120:
    lfs f0, lbl_80279FFC(r2)
    fmr f3, f1
    fadds f0, f0, f5
    fsubs f4, f29, f0
lbl_800E5130:
    lfs f1, lbl_80279FFC(r2)
    lfs f0, 0xc(r29)
    lfs f2, 0x30(r31)
    fadds f0, f1, f0
    fcmpo cr0, f2, f0
    blt lbl_800E517C
    lfs f0, 0x10(r29)
    fsubs f0, f0, f1
    fcmpo cr0, f2, f0
    bgt lbl_800E517C
    lfs f0, 0x14(r29)
    lfs f2, 0x34(r31)
    fadds f0, f1, f0
    fcmpo cr0, f2, f0
    blt lbl_800E517C
    lfs f0, 0x18(r29)
    fsubs f0, f0, f1
    fcmpo cr0, f2, f0
    ble lbl_800E5194
lbl_800E517C:
    fsubs f1, f3, f4
    lfs f0, lbl_80279FFC(r2)
    lfs f2, lbl_80279FD8(r2)
    fdivs f0, f1, f0
    fsubs f28, f2, f0
    b lbl_800E5198
lbl_800E5194:
    fdivs f28, f3, f4
lbl_800E5198:
    lfs f0, lbl_80279FFC(r2)
    lfs f1, lbl_80279FD8(r2)
    fadds f0, f0, f4
    lfs f27, lbl_8027A000(r2)
    fdivs f0, f3, f0
    fsubs f0, f1, f0
    fcmpo cr0, f0, f27
    bge lbl_800E51BC
    b lbl_800E51C0
lbl_800E51BC:
    fmr f27, f0
lbl_800E51C0:
    lfs f2, lbl_80279FD4(r2)
    addi r3, r1, 0x20
    stfs f30, 0x20(r1)
    mr r4, r3
    lfs f1, lbl_8027A004(r2)
    addi r5, r1, 0x14
    stfs f29, 0x24(r1)
    stfs f2, 0x28(r1)
    lfs f0, 0x30(r31)
    stfs f0, 0x14(r1)
    lfs f0, 0x34(r31)
    stfs f0, 0x18(r1)
    stfs f2, 0x1c(r1)
    bl fn_801101E0
    bl fn_800E4794
    bl GXClearVtxDesc
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xd
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0x0
    li r4, 0x9
    li r5, 0x0
    li r6, 0x3
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r3, 0x0
    li r4, 0xd
    li r5, 0x1
    li r6, 0x4
    li r7, 0x0
    bl GXSetVtxAttrFmt
    lwz r30, 0x10(r31)
    addi r3, r1, 0x2c
    addi r4, r1, 0x20
    addi r5, r1, 0x14
    lwz r29, 0x0(r30)
    lfs f1, 0x34(r29)
    bl fn_801101E0
    addi r3, r29, 0x10
    li r4, 0x0
    bl GXLoadTexObj
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    bl GXSetTevOrder
    lwz r5, 0x38(r29)
    lis r0, 0x4330
    stw r0, 0x60(r1)
    addi r4, r1, 0xc
    lfd f1, lbl_8027A008(r2)
    li r3, 0x1
    stw r5, 0x10(r1)
    lbz r0, 0x13(r1)
    stw r0, 0x64(r1)
    lfd f0, 0x60(r1)
    fsubs f0, f0, f1
    fmuls f0, f0, f27
    fmuls f0, f31, f0
    fctiwz f0, f0
    stfd f0, 0x58(r1)
    lwz r0, 0x5c(r1)
    stb r0, 0x13(r1)
    lwz r0, 0x10(r1)
    stw r0, 0xc(r1)
    bl GXSetTevColor
    lfs f1, 0x34(r31)
    lfs f0, 0x30(r31)
    fsubs f1, f1, f29
    fsubs f2, f0, f30
    bl MATH_atan2
    mr r5, r3
    mr r3, r29
    addi r4, r1, 0x2c
    bl fn_800E43A8
    lwz r29, 0x8(r30)
    lis r31, 0x4330
    lfd f29, lbl_8027A008(r2)
    b lbl_800E5394
lbl_800E5308:
    lfs f1, 0x34(r30)
    addi r3, r1, 0x2c
    addi r4, r1, 0x20
    addi r5, r1, 0x14
    bl fn_801101E0
    addi r3, r30, 0x10
    li r4, 0x0
    bl GXLoadTexObj
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    bl GXSetTevOrder
    lwz r0, 0x38(r30)
    addi r4, r1, 0x8
    stw r31, 0x60(r1)
    li r3, 0x1
    stw r0, 0x10(r1)
    lbz r0, 0x13(r1)
    stw r0, 0x64(r1)
    lfd f0, 0x60(r1)
    fsubs f0, f0, f29
    fmuls f0, f0, f28
    fmuls f0, f31, f0
    fctiwz f0, f0
    stfd f0, 0x58(r1)
    lwz r0, 0x5c(r1)
    stb r0, 0x13(r1)
    lwz r0, 0x10(r1)
    stw r0, 0x8(r1)
    bl GXSetTevColor
    mr r3, r30
    addi r4, r1, 0x2c
    bl fn_800E4634
    lwz r29, 0x8(r29)
lbl_800E5394:
    lwz r30, 0x0(r29)
    cmplwi r30, 0x1
    bne lbl_800E5308
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_800E53A8:
    psq_l f31, 0xc8(r1), 0, 0
    lfd f31, 0xc0(r1)
    psq_l f30, 0xb8(r1), 0, 0
    lfd f30, 0xb0(r1)
    psq_l f29, 0xa8(r1), 0, 0
    lfd f29, 0xa0(r1)
    psq_l f28, 0x98(r1), 0, 0
    lfd f28, 0x90(r1)
    psq_l f27, 0x88(r1), 0, 0
    lfd f27, 0x80(r1)
    lwz r31, 0x7c(r1)
    lwz r30, 0x78(r1)
    lwz r0, 0xd4(r1)
    lwz r29, 0x74(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

asm void fn_800E53EC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    stw r30, 0x8(r1)
    beq lbl_800E5480
    clrlwi. r0, r4, 31
    beq lbl_800E5424
    li r0, 0xf1
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_800E54F8
lbl_800E5424:
    lwz r5, 0x0(r31)
    rlwinm. r0, r5, 0, 23, 23
    beq lbl_800E5478
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_800E5478
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x54(r3)
    cmpwi r0, 0x0
    bne lbl_800E5478
    lwz r0, 0x58(r3)
    cmpwi r0, 0x3f3
    bne lbl_800E5460
    oris r0, r5, 0x1
    stw r0, 0x0(r31)
lbl_800E5460:
    lwz r0, 0x58(r3)
    cmpwi r0, 0x3f2
    bne lbl_800E5478
    lwz r0, 0x0(r31)
    rlwinm r0, r0, 0, 16, 14
    stw r0, 0x0(r31)
lbl_800E5478:
    li r3, 0x0
    b lbl_800E54F8
lbl_800E5480:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    beq lbl_800E54F4
    bge lbl_800E549C
    cmpwi r0, 0x0
    bge lbl_800E54B0
    b lbl_800E54F4
lbl_800E549C:
    cmpwi r0, 0xf2
    bge lbl_800E54F4
    cmpwi r0, 0xf0
    bge lbl_800E54EC
    b lbl_800E54F4
lbl_800E54B0:
    lwz r30, 0x10(r31)
    b lbl_800E54D4
lbl_800E54B8:
    lwz r4, 0x14(r31)
    addi r3, r5, 0x10
    lha r5, 0x30(r5)
    li r6, 0x0
    lwz r4, 0x4(r4)
    bl fn_800E5A84
    lwz r30, 0x8(r30)
lbl_800E54D4:
    lwz r5, 0x0(r30)
    cmplwi r5, 0x1
    bne lbl_800E54B8
    li r0, 0x1
    stw r0, 0x4(r31)
    b lbl_800E54F4
lbl_800E54EC:
    lwz r3, 0x18(r31)
    bl fn_801D7E68
lbl_800E54F4:
    li r3, 0x0
lbl_800E54F8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E5510() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r6, fn_800E53EC@ha
    stw r0, 0x34(r1)
    addi r0, r6, fn_800E53EC@l
    stmw r25, 0x14(r1)
    mr r28, r3
    mr r29, r4
    mr r30, r5
    li r3, 0x10
    mr r4, r0
    li r5, 0x40
    bl TskSetPrevMalloc
    mr. r31, r3
    bne lbl_800E5554
    li r3, 0x0
    b lbl_800E56F8
lbl_800E5554:
    lis r3, 0x1
    li r4, 0x1e
    subi r3, r3, 0x5f8d
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_800E4D50@ha
    li r5, 0x31
    addi r4, r4, fn_800E4D50@l
    mr r26, r3
    li r6, 0x0
    bl fn_801D8520
    mulli r27, r30, 0x3c
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    mr r4, r27
    bl F_LoadMalloc
    mr r0, r3
    lis r4, fn_800E4368@ha
    addi r5, r4, fn_800E4368@l
    mr r3, r26
    mr r25, r0
    mr r6, r31
    li r4, 0xa
    bl fn_801D8F38
    mr r3, r31
    li r4, 0x0
    li r5, 0x40
    bl memset
    mr r3, r25
    mr r5, r27
    li r4, 0x0
    bl memset
    stw r28, 0x14(r31)
    li r0, 0x1
    addi r6, r31, 0x8
    cmpwi r30, 0x0
    stw r29, 0x0(r31)
    mr r3, r30
    li r4, -0x1
    stw r0, 0x8(r31)
    stw r6, 0xc(r31)
    stw r6, 0x10(r31)
    stw r25, 0x1c(r31)
    stw r26, 0x18(r31)
    stw r30, 0x20(r31)
    ble lbl_800E56F4
    srwi. r0, r30, 2
    mtctr r0
    beq lbl_800E56C4
lbl_800E5618:
    lwz r5, 0x10(r31)
    stw r25, 0x4(r5)
    stw r25, 0x0(r25)
    stw r6, 0x4(r25)
    lwz r0, 0x10(r31)
    stw r0, 0x8(r25)
    stw r25, 0x10(r31)
    stw r31, 0xc(r25)
    stw r4, 0x38(r25)
    addi r25, r25, 0x3c
    lwz r5, 0x10(r31)
    stw r25, 0x4(r5)
    stw r25, 0x0(r25)
    stw r6, 0x4(r25)
    lwz r0, 0x10(r31)
    stw r0, 0x8(r25)
    stw r25, 0x10(r31)
    stw r31, 0xc(r25)
    stw r4, 0x38(r25)
    addi r25, r25, 0x3c
    lwz r5, 0x10(r31)
    stw r25, 0x4(r5)
    stw r25, 0x0(r25)
    stw r6, 0x4(r25)
    lwz r0, 0x10(r31)
    stw r0, 0x8(r25)
    stw r25, 0x10(r31)
    stw r31, 0xc(r25)
    stw r4, 0x38(r25)
    addi r25, r25, 0x3c
    lwz r5, 0x10(r31)
    stw r25, 0x4(r5)
    stw r25, 0x0(r25)
    stw r6, 0x4(r25)
    lwz r0, 0x10(r31)
    stw r0, 0x8(r25)
    stw r25, 0x10(r31)
    stw r31, 0xc(r25)
    stw r4, 0x38(r25)
    addi r25, r25, 0x3c
    bdnz lbl_800E5618
    andi. r3, r3, 0x3
    beq lbl_800E56F4
lbl_800E56C4:
    mtctr r3
lbl_800E56C8:
    lwz r5, 0x10(r31)
    stw r25, 0x4(r5)
    stw r25, 0x0(r25)
    stw r6, 0x4(r25)
    lwz r0, 0x10(r31)
    stw r0, 0x8(r25)
    stw r25, 0x10(r31)
    stw r31, 0xc(r25)
    stw r4, 0x38(r25)
    addi r25, r25, 0x3c
    bdnz lbl_800E56C8
lbl_800E56F4:
    mr r3, r31
lbl_800E56F8:
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800E570C() {
    nofralloc
    lfs f0, 0xc(r4)
    lfs f1, lbl_8027A010(r2)
    stfs f0, 0x0(r3)
    lfs f0, lbl_8027A014(r2)
    lfs f2, 0x14(r4)
    stfs f2, 0x4(r3)
    lfs f2, 0x10(r4)
    stfs f2, 0x8(r3)
    lfs f2, 0x18(r4)
    stfs f2, 0xc(r3)
    stfs f1, 0x10(r3)
    stfs f0, 0x14(r3)
    blr
}

asm void fn_800E5740() {
    nofralloc
    cmpwi r5, 0x1
    beq lbl_800E5790
    bgelr
    cmpwi r5, 0x0
    bltlr
    lfs f0, lbl_8027A010(r2)
    stfs f0, 0x0(r3)
    lfs f0, 0x0(r4)
    stfs f0, 0x4(r3)
    lfs f0, 0x8(r4)
    stfs f0, 0x8(r3)
    lfs f0, 0x14(r4)
    stfs f0, 0xc(r3)
    lfs f0, 0x18(r4)
    stfs f0, 0x10(r3)
    lfs f0, 0x28(r4)
    stfs f0, 0x14(r3)
    lfs f0, 0x2c(r4)
    stfs f0, 0x18(r3)
    blr
lbl_800E5790:
    lfs f0, lbl_8027A014(r2)
    stfs f0, 0x0(r3)
    lfs f0, 0x0(r4)
    stfs f0, 0x4(r3)
    lfs f0, 0xc(r4)
    stfs f0, 0x8(r3)
    lfs f0, 0x14(r4)
    stfs f0, 0xc(r3)
    lfs f0, 0x1c(r4)
    stfs f0, 0x10(r3)
    lfs f0, 0x28(r4)
    stfs f0, 0x14(r3)
    lfs f0, 0x2c(r4)
    stfs f0, 0x18(r3)
    blr
}

asm void fn_800E57CC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r5, r3
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    lbz r0, 0x50(r3)
    cmpwi r0, 0x2
    beq lbl_800E5828
    bge lbl_800E57FC
    cmpwi r0, 0x1
    bge lbl_800E5808
    b lbl_800E5874
lbl_800E57FC:
    cmpwi r0, 0x4
    bge lbl_800E5874
    b lbl_800E5850
lbl_800E5808:
    lfs f1, 0x40(r5)
    mr r3, r4
    lfs f2, 0x44(r5)
    li r31, 0x0
    lfs f3, 0x38(r5)
    lfs f4, 0x3c(r5)
    bl C_MTXPerspective
    b lbl_800E5874
lbl_800E5828:
    lfs f1, 0x40(r5)
    mr r3, r4
    lfs f2, 0x44(r5)
    li r31, 0x0
    lfs f3, 0x48(r5)
    lfs f4, 0x4c(r5)
    lfs f5, 0x38(r5)
    lfs f6, 0x3c(r5)
    bl C_MTXFrustum
    b lbl_800E5874
lbl_800E5850:
    lfs f1, 0x40(r5)
    mr r3, r4
    lfs f2, 0x44(r5)
    li r31, 0x1
    lfs f3, 0x48(r5)
    lfs f4, 0x4c(r5)
    lfs f5, 0x38(r5)
    lfs f6, 0x3c(r5)
    bl C_MTXOrtho
lbl_800E5874:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800E588C() {
    nofralloc
    stwu r1, -0xd0(r1)
    mflr r0
    stw r0, 0xd4(r1)
    stw r31, 0xcc(r1)
    mr r31, r5
    stw r30, 0xc8(r1)
    mr r30, r4
    addi r4, r1, 0x88
    stw r29, 0xc4(r1)
    mr r29, r3
    mr r3, r30
    bl HSD_CObjGetViewingMtx
    mr r3, r30
    addi r4, r1, 0x48
    bl fn_800E57CC
    mr r0, r3
    addi r3, r1, 0x28
    mr r5, r0
    addi r4, r1, 0x48
    bl fn_800E5740
    mr r4, r30
    addi r3, r1, 0x8
    bl fn_800E570C
    lfs f1, 0x0(r31)
    mr r6, r29
    lfs f2, 0x4(r31)
    addi r3, r1, 0x88
    lfs f3, 0x8(r31)
    addi r4, r1, 0x28
    addi r5, r1, 0x8
    addi r7, r29, 0x4
    addi r8, r29, 0x8
    bl GXProject
    lwz r0, 0xd4(r1)
    lwz r31, 0xcc(r1)
    lwz r30, 0xc8(r1)
    lwz r29, 0xc4(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

#else
/* RKO (01/10/26 08:41) — T5.46: C del port, escrito desde el asm. Textura 2D de una celda de TCG con la variante de
 * capa de unk10 (fn_800D9648, por los objetos 2D de tex2d.c), la tabla de premios de lbl_8021166C, las listas de
 * desbloqueos que usa el grupo 0x40 de la VM (fn_800DA6C4: lo ya desbloqueado; fn_800DB7A4: lo que se puede
 * desbloquear ya; terminan en -1) y la comprobación de que está todo (fn_800DB640). */
#include "game/game.h"
#include "game/slib.h"
#include "game/tcgseq.h"
#include "guest/ppcfp.h"
#include <math.h>

#define U32AT(p, o) (((gu32*)((u8*)(p) + (o)))->v)

extern char lbl_80202694[];       /* script de la escena que arranca fn_800DCFCC */
extern gs32 lbl_8021166C[];       /* premios: 8 B por entrada, palabra 0 */
extern const gf32 lbl_80279D38;   /* 0.0 */
extern const gf32 lbl_80279D58;   /* 1.0 */
extern GPTR(gs32) lbl_80277308;   /* bloque de n × 0x48 B (fn_800DA168) */
extern const gf32 lbl_80279D68;   /* 720.0 */
extern const gf32 lbl_80279D6C;   /* -720.0 */

/* texturas y objetos 2D (texture.c, tex2d.c): misma firma que allí */
void* get_texture_by_id(u16 id);
void init_tpl(s32 id, u32 layer);
void init_tpl2(s32 id, u8 layer);
void fn_80084C0C(s32 f);
void fn_80084C84(s32 a, s32 b, s32 c);
void fn_80084BB4(s32 x, s32 y);
void set_tex_stretch(s32 w, s32 h);
void fn_80084AB0(f32 v);
void fn_800849F4(s32 f, f32 v);
void set_rgba(u32 c);
void fn_800849C0(void);
/* desbloqueos de la partida (save_data.c): consulta campo & m (las cinco primeras sin C del port: misma forma que
 * fn_8000AD04 en el asm) */
u32 fn_8000B0A8(u32 m);
u32 fn_8000B038(u32 m);
u32 fn_8000ABE8(u32 m);
u32 get_chr_file_1(u32 m);
u32 get_chr_file_2(u32 m);
u32 get_voice_samples_1(u32 m);
u32 get_voice_samples_2(u32 m);
u32 fn_8000AD04(u32 m);
u32 fn_8000AED4(u32 m);
u32 get_chr_unlocked_1(u32 m);
u32 get_options_unlocked(u32 m);
u32 get_stg_unlocked(u32 m);
void* memset(void* p, int c, GSIZE n);
void fn_8009FBD4(void);           /* code_8009a044.c */

/* de este fichero (mismas firmas que en seq5.c y tcg_type.c) */
void fn_800D9648(void* c, f32 sx, f32 sy, f32 rot);
s32 fn_800DA1A0(u8 i);
void* fn_800DA6C4(void);
s32 fn_800DB640(void);
s32 fn_800DB754(void* list);
void fn_800DB778(void* list);
void* fn_800DB7A4(void);
void fn_800DCFCC(void);
void fn_800D9A20(s32 id, u32 layer, s32 x, s32 y, u32 rgba, s32 w, s32 h, u32 uv, s32 fl);
void fn_800D9AB0(s32 id, u32 layer, s32 x, s32 y, u32 rgba, s32 w, s32 h, u32 uv, f32 rot);
void fn_800D9B54(s32 id, u32 layer, s32 x, s32 y, u32 rgba, s32 w, s32 h, u32 uv);
void fn_800D9BD8(s32 id, u32 layer, s32 x, s32 y, u32 rgba, s32 w, s32 h, u32 uv);
void fn_80084B8C(s32 z);          /* tex2d.c */
void fn_800849CC(void* uv);       /* tex2d.c */
void fn_800D9434(s32 id, u32 layer, s32 x, s32 y, u32 rgba, s32 w, s32 h, s16 tw, s16 th, u32 uv, u32 fl,
                 void* uvbuf);
void fn_800DA13C(void);
void fn_800DA168(s32 n);

/* textura de una celda de TCG (unk4 = id << 24 | imagen << 16 | uv) como objeto 2D: capa |unk8| (init_tpl con el bit
 * 2 de unk10, init_tpl2 sin él), mezcla (bits 8-10 de unkC, 0x4000 si unk8 < 0), imagen y uv, posición en pantalla,
 * tamaño de la imagen (con sx == sy, invertido según unk10 0-3 y escala sx; si no, por sx/sy con los mismos signos),
 * giro llevado a [-720, 720] y color unkC0 */
void fn_800D9648(void* p, f32 sx, f32 sy, f32 rot) {
    TcgCell* c = (TcgCell*)p;
    u32 v = (u32)c->unk4;
    u32 tex = v >> 24;
    u32 img = (v >> 16) & 0xFF;
    u32 lo = v & 0xFFFF;
    u8* im = DP(u8, ((gu32*)get_texture_by_id((u16)tex))[img + 1].v);
    u32 k = (u32)c->unk8;
    u32 s = (u32)((s32)k >> 31);
    u32 a = (k ^ s) - s;      /* |unk8| (srawi/xor/subf) */
    s32 w = (s16)U32AT(im, 0xC);
    s32 h = (s16)U32AT(im, 0x10);
    u32 m;
    u32 fl;

    if (c->unk10 & 4) {
        init_tpl((s32)tex, a);
    } else {
        init_tpl2((s32)tex, (u8)a);
    }
    m = (u32)c->unkC;
    fl = (c->unk8 < 0) ? 0x4000 : 0;
    if (m & 0x400) {
        fl |= 0x8000;
    }
    switch (m & 0x300) {
    case 0x100:
        fn_80084C0C((s32)(fl | 0x26));
        break;
    case 0x200:
        fn_80084C0C((s32)(fl | 0x46));
        break;
    case 0x300:
        fn_80084C0C((s32)(fl | 0x36));
        break;
    default:
        fn_80084C0C((s32)fl);
        break;
    }
    fn_80084C84((s32)img, (s32)(lo & 0xFF), (s32)((u32)c->unkC & 0xFF));
    fn_80084BB4(PPC_FCTIWZ(c->unk3C), PPC_FCTIWZ(c->unk40));
    if (sx == sy) {
        switch (c->unk10) {
        case 0:
            set_tex_stretch(w, h);
            break;
        case 1:
            set_tex_stretch((s16)-w, h);
            break;
        case 2:
            set_tex_stretch(w, (s16)-h);
            break;
        case 3:
            set_tex_stretch((s16)-w, (s16)-h);
            break;
        }
        fn_80084AB0(sx);
    } else {
        switch (c->unk10) {
        case 0:
            set_tex_stretch(PPC_FCTIWZ((f32)w * sx), PPC_FCTIWZ((f32)h * sy));
            break;
        case 1:
            set_tex_stretch(PPC_FCTIWZ((f32)-w * sx), PPC_FCTIWZ((f32)h * sy));
            break;
        case 2:
            set_tex_stretch(PPC_FCTIWZ((f32)w * sx), PPC_FCTIWZ((f32)-h * sy));
            break;
        case 3:
            set_tex_stretch(PPC_FCTIWZ((f32)-w * sx), PPC_FCTIWZ((f32)-h * sy));
            break;
        }
    }
    while (rot < lbl_80279D6C.v) {
        rot = rot + lbl_80279D68.v;
    }
    while (rot > lbl_80279D68.v) {
        rot = rot - lbl_80279D68.v;
    }
    fn_800849F4(0x800, rot);
    set_rgba((u32)c->unkC0);
    fn_800849C0();
}

/* RKO (01/10/26 08:41) — T5.46: palabra 0 de la entrada i (8 B) de la tabla de premios lbl_8021166C */
s32 fn_800DA1A0(u8 i) {
    return lbl_8021166C[i * 2].v;
}

/* lista de desbloqueos (0x1E8 B de F_LoadMalloc a -1): añadir la entrada k */
#define UNL_ADD(k) (l[n++].v = (k))

/* RKO (01/10/26 08:41) — T5.46: lista de lo ya desbloqueado (opciones, personajes, escenarios, ficheros de
 * personaje, voces y extras; 0-0x78 en orden), terminada en -1. Traducida del asm con un script (las condiciones son
 * las mismas llamadas con las mismas máscaras y en el mismo orden) */
void* fn_800DA6C4(void) {
    gs32* l = (gs32*)F_LoadMalloc(lbl_80222BA8, 0x1E8);
    s32 n = 0;

    memset(l, -1, 0x1E8);
    if (get_options_unlocked(0x1)) {
        UNL_ADD(0);
    }
    if (get_options_unlocked(0x400)) {
        UNL_ADD(1);
    }
    if (get_options_unlocked(0x2)) {
        UNL_ADD(2);
    }
    if (get_options_unlocked(0x300)) {
        UNL_ADD(3);
    }
    if (get_chr_unlocked_1(0x10000)) {
        UNL_ADD(4);
    }
    if (get_chr_unlocked_1(0x4000)) {
        UNL_ADD(5);
    }
    if (get_chr_unlocked_1(0x2000000)) {
        UNL_ADD(6);
    }
    if (get_chr_unlocked_1(0x1000)) {
        UNL_ADD(7);
    }
    if (get_chr_unlocked_1(0x40)) {
        UNL_ADD(8);
    }
    if (get_chr_unlocked_1(0x4000000)) {
        UNL_ADD(9);
    }
    if (get_chr_unlocked_1(0x4)) {
        UNL_ADD(10);
    }
    if (get_chr_unlocked_1(0x40000)) {
        UNL_ADD(11);
    }
    if (get_chr_unlocked_1(0x8000000)) {
        UNL_ADD(12);
    }
    if (get_chr_unlocked_1(0x200)) {
        UNL_ADD(13);
    }
    if (get_chr_unlocked_1(0x2000)) {
        UNL_ADD(14);
    }
    if (get_chr_unlocked_1(0x8000)) {
        UNL_ADD(15);
    }
    if (get_chr_unlocked_1(0x20000)) {
        UNL_ADD(16);
    }
    if (get_chr_unlocked_1(0x80000)) {
        UNL_ADD(17);
    }
    if (get_chr_unlocked_1(0x400000)) {
        UNL_ADD(18);
    }
    if (get_chr_unlocked_1(0x200000)) {
        UNL_ADD(19);
    }
    if (get_chr_unlocked_1(0x20000000)) {
        UNL_ADD(20);
    }
    if (get_chr_unlocked_1(0x40000000)) {
        UNL_ADD(21);
    }
    if (get_chr_unlocked_1(0x10000000)) {
        UNL_ADD(22);
    }
    if (get_stg_unlocked(0x100)) {
        UNL_ADD(23);
    }
    if (get_stg_unlocked(0x200)) {
        UNL_ADD(24);
    }
    if (get_stg_unlocked(0x800)) {
        UNL_ADD(25);
    }
    if (get_stg_unlocked(0x2000)) {
        UNL_ADD(26);
    }
    if (get_stg_unlocked(0x4000)) {
        UNL_ADD(27);
    }
    if (get_stg_unlocked(0x8000)) {
        UNL_ADD(28);
    }
    if (get_stg_unlocked(0x20000)) {
        UNL_ADD(29);
    }
    if (get_stg_unlocked(0x40000)) {
        UNL_ADD(30);
    }
    if (get_stg_unlocked(0x400000)) {
        UNL_ADD(31);
    }
    if (get_stg_unlocked(0x1)) {
        UNL_ADD(32);
    }
    if (get_stg_unlocked(0x4)) {
        UNL_ADD(33);
    }
    if (get_stg_unlocked(0x10)) {
        UNL_ADD(34);
    }
    if (get_stg_unlocked(0x20)) {
        UNL_ADD(35);
    }
    if (get_options_unlocked(0x4)) {
        UNL_ADD(36);
    }
    if (get_options_unlocked(0x8)) {
        UNL_ADD(37);
    }
    if (get_options_unlocked(0x10)) {
        UNL_ADD(38);
    }
    if (get_options_unlocked(0x80)) {
        UNL_ADD(39);
    }
    if (get_options_unlocked(0x20)) {
        UNL_ADD(40);
    }
    if (get_options_unlocked(0x40)) {
        UNL_ADD(41);
    }
    if (fn_8000B0A8(0x400)) {
        UNL_ADD(42);
    }
    if (fn_8000B0A8(0x800)) {
        UNL_ADD(43);
    }
    if (fn_8000B0A8(0x1000)) {
        UNL_ADD(44);
    }
    if (fn_8000B0A8(0x2000)) {
        UNL_ADD(45);
    }
    if (get_chr_file_1(0x100)) {
        UNL_ADD(46);
    }
    if (get_chr_file_1(0x2)) {
        UNL_ADD(47);
    }
    if (get_chr_file_1(0x80)) {
        UNL_ADD(48);
    }
    if (get_chr_file_1(0x8)) {
        UNL_ADD(49);
    }
    if (get_chr_file_1(0x4)) {
        UNL_ADD(50);
    }
    if (get_chr_file_1(0x40)) {
        UNL_ADD(51);
    }
    if (get_chr_file_1(0x2000)) {
        UNL_ADD(52);
    }
    if (get_chr_file_1(0x800)) {
        UNL_ADD(53);
    }
    if (get_chr_file_1(0x10)) {
        UNL_ADD(54);
    }
    if (get_chr_file_1(0x2000000)) {
        UNL_ADD(55);
    }
    if (get_chr_file_1(0x400)) {
        UNL_ADD(56);
    }
    if (get_chr_file_1(0x200)) {
        UNL_ADD(57);
    }
    if (get_chr_file_1(0x1000000)) {
        UNL_ADD(58);
    }
    if (get_chr_file_1(0x20)) {
        UNL_ADD(59);
    }
    if (get_chr_file_1(0x8000000)) {
        UNL_ADD(60);
    }
    if (get_chr_file_1(0x10000)) {
        UNL_ADD(61);
    }
    if (get_chr_file_1(0x1000)) {
        UNL_ADD(62);
    }
    if (get_chr_file_1(0x40000)) {
        UNL_ADD(63);
    }
    if (get_chr_file_1(0x4000000)) {
        UNL_ADD(64);
    }
    if (get_chr_file_1(0x4000)) {
        UNL_ADD(65);
    }
    if (get_chr_file_1(0x200000)) {
        UNL_ADD(66);
    }
    if (get_chr_file_1(0x40000000)) {
        UNL_ADD(67);
    }
    if (get_chr_file_1(0x800000)) {
        UNL_ADD(68);
    }
    if (get_chr_file_1(0x20000000)) {
        UNL_ADD(69);
    }
    if (get_chr_file_1(0x80000)) {
        UNL_ADD(70);
    }
    if (get_chr_file_1(0x400000)) {
        UNL_ADD(71);
    }
    if (get_chr_file_1(0x10000000)) {
        UNL_ADD(72);
    }
    if (get_voice_samples_1(0x100)) {
        UNL_ADD(73);
    }
    if (get_voice_samples_1(0x2)) {
        UNL_ADD(74);
    }
    if (get_voice_samples_1(0x80)) {
        UNL_ADD(75);
    }
    if (get_voice_samples_1(0x8)) {
        UNL_ADD(76);
    }
    if (get_voice_samples_1(0x4)) {
        UNL_ADD(77);
    }
    if (get_voice_samples_1(0x40)) {
        UNL_ADD(78);
    }
    if (get_voice_samples_1(0x2000)) {
        UNL_ADD(79);
    }
    if (get_voice_samples_1(0x800)) {
        UNL_ADD(80);
    }
    if (get_voice_samples_1(0x10)) {
        UNL_ADD(81);
    }
    if (get_voice_samples_1(0x2000000)) {
        UNL_ADD(82);
    }
    if (get_voice_samples_1(0x400)) {
        UNL_ADD(83);
    }
    if (get_voice_samples_1(0x200)) {
        UNL_ADD(84);
    }
    if (get_voice_samples_1(0x1000000)) {
        UNL_ADD(85);
    }
    if (get_voice_samples_1(0x20)) {
        UNL_ADD(86);
    }
    if (get_voice_samples_1(0x8000000)) {
        UNL_ADD(87);
    }
    if (get_voice_samples_1(0x10000)) {
        UNL_ADD(88);
    }
    if (get_voice_samples_1(0x1000)) {
        UNL_ADD(89);
    }
    if (get_voice_samples_1(0x40000)) {
        UNL_ADD(90);
    }
    if (get_voice_samples_1(0x4000000)) {
        UNL_ADD(91);
    }
    if (get_voice_samples_1(0x4000)) {
        UNL_ADD(92);
    }
    if (get_voice_samples_1(0x200000)) {
        UNL_ADD(93);
    }
    if (get_voice_samples_1(0x40000000)) {
        UNL_ADD(94);
    }
    if (get_voice_samples_1(0x800000)) {
        UNL_ADD(95);
    }
    if (get_voice_samples_1(0x20000000)) {
        UNL_ADD(96);
    }
    if (get_voice_samples_1(0x80000)) {
        UNL_ADD(97);
    }
    if (get_voice_samples_1(0x400000)) {
        UNL_ADD(98);
    }
    if (get_voice_samples_1(0x10000000)) {
        UNL_ADD(99);
    }
    if (fn_8000ABE8(0x1)) {
        UNL_ADD(100);
    }
    if (fn_8000ABE8(0x2)) {
        UNL_ADD(101);
    }
    if (fn_8000ABE8(0x8)) {
        UNL_ADD(102);
    }
    if (fn_8000ABE8(0x10)) {
        UNL_ADD(103);
    }
    if (fn_8000ABE8(0x20)) {
        UNL_ADD(104);
    }
    if (fn_8000ABE8(0x100)) {
        UNL_ADD(105);
    }
    if (fn_8000ABE8(0x200)) {
        UNL_ADD(106);
    }
    if (fn_8000ABE8(0x1000)) {
        UNL_ADD(107);
    }
    if (fn_8000ABE8(0x2000)) {
        UNL_ADD(108);
    }
    if (fn_8000ABE8(0x8000)) {
        UNL_ADD(109);
    }
    if (fn_8000ABE8(0x20000000)) {
        UNL_ADD(110);
    }
    if (fn_8000ABE8(0x40000000)) {
        UNL_ADD(111);
    }
    if (fn_8000ABE8(0x80000000)) {
        UNL_ADD(112);
    }
    if (fn_8000AD04(0x1000000)) {
        UNL_ADD(113);
    }
    if (fn_8000AD04(0x2000000)) {
        UNL_ADD(114);
    }
    if (fn_8000AD04(0x4000000)) {
        UNL_ADD(115);
    }
    if (fn_8000AD04(0x8000000)) {
        UNL_ADD(116);
    }
    if (fn_8000AD04(0x10000000)) {
        UNL_ADD(117);
    }
    if (fn_8000AD04(0x20000000)) {
        UNL_ADD(118);
    }
    if (fn_8000AD04(0x40000000)) {
        UNL_ADD(119);
    }
    if (fn_8000AD04(0x80000000)) {
        UNL_ADD(120);
    }
    return (void*)l;
}

/* RKO (01/10/26 08:41) — T5.46: 1 si todo está desbloqueado: las 7 comprobaciones con la máscara completa de cada
 * campo (fn_8000B0A8 0x3C00, opciones 0x7FFFF, escenarios 0x353F7F7F, ficheros de personaje y voces 0xFFED7FFE +
 * 0x3FF, fn_8000ABE8 0xE000B33B y fn_8000AD04 0xFF000000) */
s32 fn_800DB640(void) {
    s32 n = 0;

    if (fn_8000B0A8(0x3C00) == 0x3C00) {
        n = 1;
    }
    if (get_options_unlocked(0x7FFFF) == 0x7FFFF) {
        n++;
    }
    if (get_stg_unlocked(0x353F7F7F) == 0x353F7F7F) {
        n++;
    }
    if (get_chr_file_1(0xFFED7FFE) == 0xFFED7FFE && get_chr_file_2(0x3FF) == 0x3FF) {
        n++;
    }
    if (get_voice_samples_1(0xFFED7FFE) == 0xFFED7FFE && get_voice_samples_2(0x3FF) == 0x3FF) {
        n++;
    }
    if (fn_8000ABE8(0xE000B33B) == 0xE000B33B) {
        n++;
    }
    if (fn_8000AD04(0xFF000000) == 0xFF000000) {
        n++;
    }
    return n == 7;
}

/* RKO (01/10/26 08:41) — T5.46: nº de entradas de una lista de desbloqueos hasta el -1 */
s32 fn_800DB754(void* list) {
    u32 a = GADDR(list);
    s32 n = 0;

    while (DP(gs32, a)->v != -1) {
        n++;
        a += 4;
    }
    return n;
}

/* RKO (01/10/26 08:41) — T5.46: liberar una lista de desbloqueos */
void fn_800DB778(void* list) {
    SLIB_M_Free(GADDR(lbl_80222BA8), list);
}

/* RKO (01/10/26 08:41) — T5.46: lista de lo que se puede desbloquear ya (requisitos cumplidos y aún sin desbloquear;
 * 0-0x78 en orden), terminada en -1. Traducida del asm con el mismo script que fn_800DA6C4 */
void* fn_800DB7A4(void) {
    gs32* l = (gs32*)F_LoadMalloc(lbl_80222BA8, 0x1E8);
    s32 n = 0;

    memset(l, -1, 0x1E8);
    if (fn_8000B0A8(0x2) &&
        fn_8000B0A8(0x1) &&
        get_chr_unlocked_1(0x4000) &&
        !get_options_unlocked(0x1)) {
        UNL_ADD(0);
    }
    if (fn_8000B0A8(0x10) &&
        fn_8000B0A8(0x1) &&
        get_chr_unlocked_1(0x2000) &&
        !get_options_unlocked(0x400)) {
        UNL_ADD(1);
    }
    if (fn_8000B0A8(0x8) &&
        fn_8000B0A8(0x1) &&
        get_chr_unlocked_1(0x200000) &&
        !get_options_unlocked(0x2)) {
        UNL_ADD(2);
    }
    if (fn_8000B038(0xFFFFFFFF) == 0xFFFFFFFF &&
        !get_options_unlocked(0x300)) {
        UNL_ADD(3);
    }
    if (fn_8000B0A8(0x1)) {
        if (!get_chr_unlocked_1(0x10000)) {
            UNL_ADD(4);
        }
        if (!get_chr_unlocked_1(0x4000)) {
            UNL_ADD(5);
        }
        if (get_chr_unlocked_1(0x4000) &&
            !get_chr_unlocked_1(0x2000000)) {
            UNL_ADD(6);
        }
        if (get_chr_unlocked_1(0x10000) &&
            !get_chr_unlocked_1(0x1000)) {
            UNL_ADD(7);
        }
        if (get_chr_unlocked_1(0x2000000) &&
            !get_chr_unlocked_1(0x40)) {
            UNL_ADD(8);
        }
        if (get_chr_unlocked_1(0x1000) &&
            fn_8000B038(0x2000000) &&
            !get_chr_unlocked_1(0x4000000)) {
            UNL_ADD(9);
        }
        if (get_chr_unlocked_1(0x40) &&
            fn_8000B038(0x8000000) &&
            !get_chr_unlocked_1(0x4)) {
            UNL_ADD(10);
        }
        if (get_chr_unlocked_1(0x40) &&
            get_chr_unlocked_1(0x1000) &&
            !get_chr_unlocked_1(0x40000)) {
            UNL_ADD(11);
        }
        if (get_chr_unlocked_1(0x40000) &&
            !get_chr_unlocked_1(0x8000000)) {
            UNL_ADD(12);
        }
        if (get_chr_unlocked_1(0x40000) &&
            fn_8000B038(0x20000000) &&
            !get_chr_unlocked_1(0x200)) {
            UNL_ADD(13);
        }
        if (get_chr_unlocked_1(0x8000000) &&
            fn_8000B038(0x10000000) &&
            !get_chr_unlocked_1(0x2000)) {
            UNL_ADD(14);
        }
        if (get_chr_unlocked_1(0x200) &&
            !get_chr_unlocked_1(0x8000)) {
            UNL_ADD(15);
        }
        if (get_chr_unlocked_1(0x2000) &&
            !get_chr_unlocked_1(0x20000)) {
            UNL_ADD(16);
        }
        if (get_chr_unlocked_1(0x8000) &&
            get_chr_unlocked_1(0x20000) &&
            !get_chr_unlocked_1(0x80000)) {
            UNL_ADD(17);
        }
        if (get_chr_unlocked_1(0x80000) &&
            !get_chr_unlocked_1(0x400000)) {
            UNL_ADD(18);
        }
        if (get_chr_unlocked_1(0x80000) &&
            !get_chr_unlocked_1(0x200000)) {
            UNL_ADD(19);
        }
        if (get_chr_unlocked_1(0x80000) &&
            fn_8000B038(0x40000000) &&
            !get_chr_unlocked_1(0x20000000)) {
            UNL_ADD(20);
        }
        if (get_chr_unlocked_1(0x20000000) &&
            get_chr_unlocked_1(0x400000) &&
            !get_chr_unlocked_1(0x40000000)) {
            UNL_ADD(21);
        }
        if (get_chr_unlocked_1(0x40000000) &&
            fn_8000AD04(0xFF000000) == 0xFF000000 &&
            !get_chr_unlocked_1(0x10000000)) {
            UNL_ADD(22);
        }
    }
    if (fn_8000B0A8(0x1)) {
        if (!get_stg_unlocked(0x100)) {
            UNL_ADD(23);
        }
        if (get_stg_unlocked(0x100) &&
            !get_stg_unlocked(0x200)) {
            UNL_ADD(24);
        }
        if (get_stg_unlocked(0x200) &&
            !get_stg_unlocked(0x800)) {
            UNL_ADD(25);
        }
        if (get_stg_unlocked(0x800) &&
            !get_stg_unlocked(0x2000)) {
            UNL_ADD(26);
        }
        if (get_stg_unlocked(0x2000) &&
            !get_stg_unlocked(0x4000)) {
            UNL_ADD(27);
        }
        if (get_stg_unlocked(0x4000) &&
            !get_stg_unlocked(0x8000)) {
            UNL_ADD(28);
        }
        if (get_stg_unlocked(0x8000) &&
            !get_stg_unlocked(0x20000)) {
            UNL_ADD(29);
        }
        if (get_stg_unlocked(0x20000) &&
            !get_stg_unlocked(0x40000)) {
            UNL_ADD(30);
        }
        if (get_stg_unlocked(0x40000) &&
            !get_stg_unlocked(0x400000)) {
            UNL_ADD(31);
        }
        if (get_stg_unlocked(0x400000) &&
            !get_stg_unlocked(0x1)) {
            UNL_ADD(32);
        }
        if (get_stg_unlocked(0x1) &&
            !get_stg_unlocked(0x4)) {
            UNL_ADD(33);
        }
        if (get_stg_unlocked(0x4) &&
            !get_stg_unlocked(0x10)) {
            UNL_ADD(34);
        }
        if (get_stg_unlocked(0x10) &&
            !get_stg_unlocked(0x20)) {
            UNL_ADD(35);
        }
    }
    if (fn_8000B0A8(0x10) &&
        !get_options_unlocked(0x4)) {
        UNL_ADD(36);
    }
    if (fn_8000B0A8(0x20) &&
        !get_options_unlocked(0x8)) {
        UNL_ADD(37);
    }
    if (get_stg_unlocked(0x353F7F7F) == 0x353F7F7F &&
        !get_options_unlocked(0x10)) {
        UNL_ADD(38);
    }
    if (fn_8000B0A8(0x1) &&
        !get_options_unlocked(0x80)) {
        UNL_ADD(39);
    }
    if (get_voice_samples_1(0x7FED7FFE) == 0x7FED7FFE &&
        !get_voice_samples_2(0x0) &&
        !get_options_unlocked(0x20)) {
        UNL_ADD(40);
    }
    if (get_chr_unlocked_1(0x10000000) &&
        !get_options_unlocked(0x40)) {
        UNL_ADD(41);
    }
    if (get_voice_samples_1(0x200) &&
        !fn_8000B0A8(0x400)) {
        UNL_ADD(42);
    }
    if (get_voice_samples_1(0x1000) &&
        !fn_8000B0A8(0x800)) {
        UNL_ADD(43);
    }
    if (get_voice_samples_1(0x2000000) &&
        get_chr_file_1(0x2000000) &&
        !fn_8000B0A8(0x1000)) {
        UNL_ADD(44);
    }
    if (get_voice_samples_1(0x4000000) &&
        get_chr_file_1(0x4000000) &&
        !fn_8000B0A8(0x2000)) {
        UNL_ADD(45);
    }
    if (fn_8000AED4(0x100) &&
        !get_chr_file_1(0x100)) {
        UNL_ADD(46);
    }
    if (fn_8000AED4(0x2) &&
        !get_chr_file_1(0x2)) {
        UNL_ADD(47);
    }
    if (fn_8000AED4(0x80) &&
        !get_chr_file_1(0x80)) {
        UNL_ADD(48);
    }
    if (fn_8000AED4(0x8) &&
        !get_chr_file_1(0x8)) {
        UNL_ADD(49);
    }
    if (fn_8000AED4(0x4) &&
        !get_chr_file_1(0x4)) {
        UNL_ADD(50);
    }
    if (fn_8000AED4(0x40) &&
        !get_chr_file_1(0x40)) {
        UNL_ADD(51);
    }
    if (fn_8000AED4(0x2000) &&
        !get_chr_file_1(0x2000)) {
        UNL_ADD(52);
    }
    if (fn_8000AED4(0x800) &&
        !get_chr_file_1(0x800)) {
        UNL_ADD(53);
    }
    if (fn_8000AED4(0x10) &&
        !get_chr_file_1(0x10)) {
        UNL_ADD(54);
    }
    if (fn_8000AED4(0x2000000) &&
        !get_chr_file_1(0x2000000)) {
        UNL_ADD(55);
    }
    if (fn_8000AED4(0x400) &&
        !get_chr_file_1(0x400)) {
        UNL_ADD(56);
    }
    if (fn_8000AED4(0x200) &&
        !get_chr_file_1(0x200)) {
        UNL_ADD(57);
    }
    if (fn_8000AED4(0x1000000) &&
        !get_chr_file_1(0x1000000)) {
        UNL_ADD(58);
    }
    if (fn_8000AED4(0x20) &&
        !get_chr_file_1(0x20)) {
        UNL_ADD(59);
    }
    if (fn_8000AED4(0x8000000) &&
        !get_chr_file_1(0x8000000)) {
        UNL_ADD(60);
    }
    if (fn_8000AED4(0x10000) &&
        !get_chr_file_1(0x10000)) {
        UNL_ADD(61);
    }
    if (fn_8000AED4(0x1000) &&
        !get_chr_file_1(0x1000)) {
        UNL_ADD(62);
    }
    if (fn_8000AED4(0x40000) &&
        !get_chr_file_1(0x40000)) {
        UNL_ADD(63);
    }
    if (fn_8000AED4(0x4000000) &&
        !get_chr_file_1(0x4000000)) {
        UNL_ADD(64);
    }
    if (fn_8000AED4(0x4000) &&
        !get_chr_file_1(0x4000)) {
        UNL_ADD(65);
    }
    if (fn_8000AED4(0x200000) &&
        !get_chr_file_1(0x200000)) {
        UNL_ADD(66);
    }
    if (fn_8000AED4(0x40000000) &&
        !get_chr_file_1(0x40000000)) {
        UNL_ADD(67);
    }
    if (fn_8000AED4(0x800000) &&
        !get_chr_file_1(0x800000)) {
        UNL_ADD(68);
    }
    if (fn_8000AED4(0x20000000) &&
        !get_chr_file_1(0x20000000)) {
        UNL_ADD(69);
    }
    if (fn_8000AED4(0x80000) &&
        !get_chr_file_1(0x80000)) {
        UNL_ADD(70);
    }
    if (fn_8000AED4(0x400000) &&
        !get_chr_file_1(0x400000)) {
        UNL_ADD(71);
    }
    if (fn_8000AED4(0x10000000) &&
        !get_chr_file_1(0x10000000)) {
        UNL_ADD(72);
    }
    if (fn_8000AED4(0x100) &&
        !get_voice_samples_1(0x100)) {
        UNL_ADD(73);
    }
    if (fn_8000AED4(0x2) &&
        !get_voice_samples_1(0x2)) {
        UNL_ADD(74);
    }
    if (fn_8000AED4(0x80) &&
        !get_voice_samples_1(0x80)) {
        UNL_ADD(75);
    }
    if (fn_8000AED4(0x8) &&
        !get_voice_samples_1(0x8)) {
        UNL_ADD(76);
    }
    if (fn_8000AED4(0x4) &&
        !get_voice_samples_1(0x4)) {
        UNL_ADD(77);
    }
    if (fn_8000AED4(0x40) &&
        !get_voice_samples_1(0x40)) {
        UNL_ADD(78);
    }
    if (fn_8000AED4(0x2000) &&
        !get_voice_samples_1(0x2000)) {
        UNL_ADD(79);
    }
    if (fn_8000AED4(0x800) &&
        !get_voice_samples_1(0x800)) {
        UNL_ADD(80);
    }
    if (fn_8000AED4(0x10) &&
        !get_voice_samples_1(0x10)) {
        UNL_ADD(81);
    }
    if (fn_8000AED4(0x2000000) &&
        !get_voice_samples_1(0x2000000)) {
        UNL_ADD(82);
    }
    if (fn_8000AED4(0x400) &&
        !get_voice_samples_1(0x400)) {
        UNL_ADD(83);
    }
    if (fn_8000AED4(0x200) &&
        !get_voice_samples_1(0x200)) {
        UNL_ADD(84);
    }
    if (fn_8000AED4(0x1000000) &&
        !get_voice_samples_1(0x1000000)) {
        UNL_ADD(85);
    }
    if (fn_8000AED4(0x20) &&
        !get_voice_samples_1(0x20)) {
        UNL_ADD(86);
    }
    if (fn_8000AED4(0x8000000) &&
        !get_voice_samples_1(0x8000000)) {
        UNL_ADD(87);
    }
    if (fn_8000AED4(0x10000) &&
        !get_voice_samples_1(0x10000)) {
        UNL_ADD(88);
    }
    if (fn_8000AED4(0x1000) &&
        !get_voice_samples_1(0x1000)) {
        UNL_ADD(89);
    }
    if (fn_8000AED4(0x40000) &&
        !get_voice_samples_1(0x40000)) {
        UNL_ADD(90);
    }
    if (fn_8000AED4(0x4000000) &&
        !get_voice_samples_1(0x4000000)) {
        UNL_ADD(91);
    }
    if (fn_8000AED4(0x4000) &&
        !get_voice_samples_1(0x4000)) {
        UNL_ADD(92);
    }
    if (fn_8000AED4(0x200000) &&
        !get_voice_samples_1(0x200000)) {
        UNL_ADD(93);
    }
    if (fn_8000AED4(0x40000000) &&
        !get_voice_samples_1(0x40000000)) {
        UNL_ADD(94);
    }
    if (fn_8000AED4(0x800000) &&
        !get_voice_samples_1(0x800000)) {
        UNL_ADD(95);
    }
    if (fn_8000AED4(0x20000000) &&
        !get_voice_samples_1(0x20000000)) {
        UNL_ADD(96);
    }
    if (fn_8000AED4(0x80000) &&
        !get_voice_samples_1(0x80000)) {
        UNL_ADD(97);
    }
    if (fn_8000AED4(0x400000) &&
        !get_voice_samples_1(0x400000)) {
        UNL_ADD(98);
    }
    if (fn_8000AED4(0x10000000) &&
        !get_voice_samples_1(0x10000000)) {
        UNL_ADD(99);
    }
    if (!fn_8000ABE8(0x1)) {
        UNL_ADD(100);
    }
    if (fn_8000ABE8(0x1) &&
        !fn_8000ABE8(0x2)) {
        UNL_ADD(101);
    }
    if (fn_8000ABE8(0x2) &&
        !fn_8000ABE8(0x8)) {
        UNL_ADD(102);
    }
    if (fn_8000ABE8(0x8) &&
        !fn_8000ABE8(0x10)) {
        UNL_ADD(103);
    }
    if (fn_8000ABE8(0x10) &&
        !fn_8000ABE8(0x20)) {
        UNL_ADD(104);
    }
    if (fn_8000ABE8(0x20) &&
        !fn_8000ABE8(0x20000000)) {
        UNL_ADD(110);
    }
    if (fn_8000ABE8(0x20000000) &&
        !fn_8000ABE8(0x40000000)) {
        UNL_ADD(111);
    }
    if (fn_8000ABE8(0x40000000) &&
        !fn_8000ABE8(0x80000000)) {
        UNL_ADD(112);
    }
    if (fn_8000ABE8(0x80000000) &&
        !fn_8000ABE8(0x100)) {
        UNL_ADD(105);
    }
    if (fn_8000ABE8(0x100) &&
        !fn_8000ABE8(0x200)) {
        UNL_ADD(106);
    }
    if (fn_8000ABE8(0x200) &&
        !fn_8000ABE8(0x1000)) {
        UNL_ADD(107);
    }
    if (fn_8000ABE8(0x1000) &&
        !fn_8000ABE8(0x2000)) {
        UNL_ADD(108);
    }
    if (fn_8000ABE8(0x2000) &&
        !fn_8000ABE8(0x8000)) {
        UNL_ADD(109);
    }
    if (fn_8000B0A8(0x1)) {
        if (!fn_8000AD04(0x1000000)) {
            UNL_ADD(113);
        }
        if (fn_8000B038(0x1000000) &&
            !fn_8000AD04(0x2000000)) {
            UNL_ADD(114);
        }
        if (fn_8000B038(0x2000000) &&
            !fn_8000AD04(0x4000000)) {
            UNL_ADD(115);
        }
        if (fn_8000B038(0x4000000) &&
            !fn_8000AD04(0x8000000)) {
            UNL_ADD(116);
        }
        if (fn_8000B038(0x8000000) &&
            !fn_8000AD04(0x10000000)) {
            UNL_ADD(117);
        }
        if (fn_8000B038(0x10000000) &&
            !fn_8000AD04(0x20000000)) {
            UNL_ADD(118);
        }
        if (fn_8000B038(0x20000000) &&
            !fn_8000AD04(0x40000000)) {
            UNL_ADD(119);
        }
        if (fn_8000B038(0x40000000) &&
            !fn_8000AD04(0x80000000)) {
            UNL_ADD(120);
        }
    }
    return (void*)l;
}

#undef UNL_ADD

/* RKO (01/10/26 08:41) — T5.46: escena (fn_8009FBD4) y su script lbl_80202694 (prioridad 3) */
void fn_800DCFCC(void) {
    fn_8009FBD4();
    seq_init(lbl_80202694, 3, 0);
}
/* RKO (01/10/26 09:03) — T5.46: sprites 2D con textura id en la capa layer (init_tpl2 salvo fn_800D9B54, que usa
 * init_tpl): imagen y uv de uv (bytes 2, 1 y 0), posición (x, y), tamaño (w, h), z 0, color rgba y escala 1.0;
 * fn_800D9AB0 además gira rot (fn_800849F4(0x800, rot)) y fn_800D9A20 pone la mezcla fl (9.º argumento, en la pila) */
void fn_800D9A20(s32 id, u32 layer, s32 x, s32 y, u32 rgba, s32 w, s32 h, u32 uv, s32 fl) {
    init_tpl2(id, (u8)layer);
    fn_80084C84((s32)((uv >> 16) & 0xFF), (s32)((uv >> 8) & 0xFF), (s32)(uv & 0xFF));
    fn_80084BB4(x, y);
    set_tex_stretch(w, h);
    fn_80084B8C(0);
    set_rgba(rgba);
    fn_80084AB0(lbl_80279D58.v);
    fn_80084C0C(fl);
    fn_800849C0();
}

void fn_800D9AB0(s32 id, u32 layer, s32 x, s32 y, u32 rgba, s32 w, s32 h, u32 uv, f32 rot) {
    init_tpl2(id, (u8)layer);
    fn_80084C84((s32)((uv >> 16) & 0xFF), (s32)((uv >> 8) & 0xFF), (s32)(uv & 0xFF));
    fn_80084BB4(x, y);
    set_tex_stretch(w, h);
    fn_80084B8C(0);
    fn_800849F4(0x800, rot);
    set_rgba(rgba);
    fn_80084AB0(lbl_80279D58.v);
    fn_800849C0();
}

void fn_800D9B54(s32 id, u32 layer, s32 x, s32 y, u32 rgba, s32 w, s32 h, u32 uv) {
    init_tpl(id, layer);
    fn_80084C84((s32)((uv >> 16) & 0xFF), (s32)((uv >> 8) & 0xFF), (s32)(uv & 0xFF));
    fn_80084BB4(x, y);
    set_tex_stretch(w, h);
    fn_80084B8C(0);
    set_rgba(rgba);
    fn_80084AB0(lbl_80279D58.v);
    fn_800849C0();
}

void fn_800D9BD8(s32 id, u32 layer, s32 x, s32 y, u32 rgba, s32 w, s32 h, u32 uv) {
    init_tpl2(id, (u8)layer);
    fn_80084C84((s32)((uv >> 16) & 0xFF), (s32)((uv >> 8) & 0xFF), (s32)(uv & 0xFF));
    fn_80084BB4(x, y);
    set_tex_stretch(w, h);
    fn_80084B8C(0);
    set_rgba(rgba);
    fn_80084AB0(lbl_80279D58.v);
    fn_800849C0();
}
/* RKO (01/10/26 09:05) — T5.46: sprite 2D (init_tpl) con uv recortadas: uvbuf (8 floats) parte de (0,0) (1,0) (1,1)
 * (0,1); fl bit 0: u izquierda = |1 - w/tw|, si no bit 1: u derecha = |w/tw|; bit 2: v inferior = h/th, si no bit 3:
 * v superior = 1 - h/th. Después como fn_800D9B54, con las uv de uvbuf y la mezcla 0x1000 */
void fn_800D9434(s32 id, u32 layer, s32 x, s32 y, u32 rgba, s32 w, s32 h, s16 tw, s16 th, u32 uv, u32 fl,
                 void* uvbuf) {
    gf32* b = (gf32*)uvbuf;
    f32 z = lbl_80279D38.v;
    f32 one = lbl_80279D58.v;
    f32 t;

    b[0].v = z;
    b[1].v = z;
    b[2].v = one;
    b[3].v = z;
    b[4].v = one;
    b[5].v = one;
    b[6].v = z;
    b[7].v = one;
    if (fl & 1) {
        t = fabsf(one - (f32)(s16)w / (f32)tw);
        b[0].v = t;
        b[6].v = t;
    } else if (fl & 2) {
        t = fabsf((f32)(s16)w / (f32)tw);
        b[2].v = t;
        b[4].v = t;
    }
    if (fl & 4) {
        t = (f32)(s16)h / (f32)th;
        b[5].v = t;
        b[7].v = t;
    } else if (fl & 8) {
        t = lbl_80279D58.v - (f32)(s16)h / (f32)th;
        b[1].v = t;
        b[3].v = t;
    }
    init_tpl(id, layer);
    fn_80084C84((s32)((uv >> 16) & 0xFF), (s32)((uv >> 8) & 0xFF), (s32)(uv & 0xFF));
    fn_80084BB4(x, y);
    set_tex_stretch(w, h);
    fn_80084B8C(0);
    set_rgba(rgba);
    fn_80084AB0(lbl_80279D58.v);
    fn_800849CC(uvbuf);
    fn_80084C0C(0x1000);
    fn_800849C0();
}

/* RKO (01/10/26 09:05) — T5.46: liberar el bloque de lbl_80277308 */
void fn_800DA13C(void) {
    SLIB_M_Free(GADDR(lbl_80222BA8), GVP(void, lbl_80277308));
}

/* RKO (01/10/26 09:05) — T5.46: bloque de n × 0x48 B en lbl_80277308 con la 1.ª palabra a 0 */
void fn_800DA168(s32 n) {
    gs32* p = (gs32*)F_LoadMalloc(lbl_80222BA8, (u32)n * 0x48);

    DP_SET(GV(lbl_80277308), p);
    p->v = 0;
}

/* RKO (29/10/26 16:28) — T5.77 (R): fn_800E2354(n), desde el asm: bloque de n × 0x7C B de F_LoadMalloc en lbl_80277318
 * (.sbss; no inicia nada del bloque). Lo llama el 0x61 de la VM al entrar en Extra → Items de SCON4
 * (sg4_modo_extra_objetos); en stub, lbl_80277318 se quedaba sin bloque. */
extern GPTR(gu8) lbl_80277318;
void fn_800E2354(s32 n);
void fn_800E2354(s32 n) {
    u8* p = (u8*)F_LoadMalloc(lbl_80222BA8, (u32)n * 0x7Cu);

    DP_SET(GV(lbl_80277318), p);
}

/* RKO (29/10/26 17:15) — T5.78 (P1): fn_800E2328 (61/C9 de seq8.c, la pareja de fn_800E2354: sg4_modo_extra_objetos la alcanza al salir de
 * Unlocked Items), desde el asm: libera el bloque de lbl_80277318 (SLIB_M_Free del montón lbl_80222BA8; no lo pone a NULL) */
void fn_800E2328(void);
void fn_800E2328(void) {
    SLIB_M_Free(GADDR(lbl_80222BA8), GVP(void, lbl_80277318));
}

/* RKO (02/10/26 18:10) — T5.48: combinación de tres personajes (+0x98 el primero, +0x9C/+0xA0 los otros dos): 0-7 y 11-14
 * según el primero (tabla de salto jumptable_80211B70, traducida mecánicamente del asm), y si no hay ninguna (0xF),
 * 8/9/10 para parejas que pueden estar en cualquiera de los tres huecos (sin else: gana la última). */
#define CMB_A (((gs32*)((u8*)p + 0x98))->v)
#define CMB_B (((gs32*)((u8*)p + 0x9C))->v)
#define CMB_C (((gs32*)((u8*)p + 0xA0))->v)
#define HAS2(x) (CMB_B == (x) || CMB_C == (x))
#define HAS3(x) (CMB_A == (x) || CMB_B == (x) || CMB_C == (x))
s32 fn_800E0C10(void* p) {
    s32 r = 0xF;

    switch ((u32)CMB_A) {
    case 0x1:
        if (HAS2(0x8) && HAS2(0x7)) r = 0;
        else if (HAS2(0x3) && HAS2(0x1C)) r = 6;
        break;
    case 0x3:
        if (HAS2(0x1) && HAS2(0x1C)) r = 6;
        break;
    case 0x4:
        if (HAS2(0xB) && HAS2(0x19)) r = 3;
        break;
    case 0x7:
        if (HAS2(0x8) && HAS2(0x1)) r = 0;
        break;
    case 0x8:
        if (HAS2(0x1) && HAS2(0x7)) r = 0;
        break;
    case 0x9:
        if (HAS2(0xA) && HAS2(0x18)) r = 1;
        break;
    case 0xA:
        if (HAS2(0x9) && HAS2(0x18)) r = 1;
        break;
    case 0xB:
        if (HAS2(0x4) && HAS2(0x19)) r = 3;
        break;
    case 0xC:
        if (HAS2(0x1B) && HAS2(0x10)) r = 2;
        break;
    case 0xE:
        if (HAS2(0x12) && HAS2(0x1A)) r = 4;
        break;
    case 0x10:
        if (HAS2(0x1B) && HAS2(0xC)) r = 2;
        break;
    case 0x12:
        if (HAS2(0xE) && HAS2(0x1A)) r = 4;
        break;
    case 0x13:
        if (HAS2(0x1D) && HAS2(0x17)) r = 5;
        else if (HAS2(0x1F) && HAS2(0x27)) r = 7;
        break;
    case 0x17:
        if (HAS2(0x1D) && HAS2(0x13)) r = 5;
        break;
    case 0x18:
        if (HAS2(0xA) && HAS2(0x9)) r = 1;
        break;
    case 0x19:
        if (HAS2(0xB) && HAS2(0x4)) r = 3;
        break;
    case 0x1A:
        if (HAS2(0x12) && HAS2(0xE)) r = 4;
        break;
    case 0x1B:
        if (HAS2(0xC) && HAS2(0x10)) r = 2;
        break;
    case 0x1C:
        if (HAS2(0x1) && HAS2(0x3)) r = 6;
        break;
    case 0x1D:
        if (HAS2(0x13) && HAS2(0x17)) r = 5;
        break;
    case 0x1F:
        if (HAS2(0x13) && HAS2(0x27)) r = 7;
        break;
    case 0x20:
        if (HAS2(0x21) && HAS2(0x23)) r = 11;
        else if (HAS2(0x21) && HAS2(0x22)) r = 12;
        else if (HAS2(0x22) && HAS2(0x23)) r = 13;
        break;
    case 0x21:
        if (HAS2(0x20) && HAS2(0x23)) r = 11;
        else if (HAS2(0x20) && HAS2(0x22)) r = 12;
        else if (HAS2(0x23) && HAS2(0x22)) r = 14;
        break;
    case 0x22:
        if (HAS2(0x21) && HAS2(0x20)) r = 12;
        else if (HAS2(0x23) && HAS2(0x20)) r = 13;
        else if (HAS2(0x23) && HAS2(0x21)) r = 14;
        break;
    case 0x23:
        if (HAS2(0x20) && HAS2(0x21)) r = 11;
        else if (HAS2(0x22) && HAS2(0x20)) r = 13;
        else if (HAS2(0x22) && HAS2(0x21)) r = 14;
        break;
    case 0x27:
        if (HAS2(0x13) && HAS2(0x1F)) r = 7;
        break;
    }
    if (r == 0xF) {
        if (HAS3(0x12) && HAS3(0x4)) r = 8;
        if (HAS3(0xE) && HAS3(0x10)) r = 9;
        if (HAS3(0x1A) && HAS3(0xA)) r = 10;
    }
    return r;
}
#undef CMB_A
#undef CMB_B
#undef CMB_C
#undef HAS2
#undef HAS3

/* RKO (02/10/26 18:10) — T5.48: pone a cero la entrada x (16 B) de lbl_802432A8; dirección en u32, como el asm */
extern u8 lbl_802432A8[];
void fn_800E3418(u32 x) {
    u32 a = GADDR(lbl_802432A8) + (x << 4);

    DP(gu32, a)->v = 0;
    DP(gu32, a + 0x4)->v = 0;
    DP(gu32, a + 0x8)->v = 0;
    DP(gu32, a + 0xC)->v = 0;
}

/* RKO (09/10/26 18:28) — T5.56 (agua, para empalmar en code_800d9434.c): fn_800E413C, desde el asm: limita x a
 * [lo, hi]. fcmpo + ble («no mayor»: también con NaN) → x = lo; después, si no x < hi (bltlr; también con NaN), x = hi.
 * Devuelve un float: en stub, los manejadores de eventos de escena de code_8010a6ac.c (fn_80111E94, fn_801127A0,
 * fn_801128F4, fn_80112CB4) leían basura de xmm0 en el escenario 0x17 con agua. */
f32 fn_800E413C(f32 x, f32 lo, f32 hi) {
    if (!(x > lo)) x = lo;
    if (!(x < hi)) x = hi;
    return x;
}

/* RKO (10/10/26 18:28) — T5.60 (f103088, para empalmar en code_800d9434.c antes del #endif final): fn_800E3888,
 * fn_800E36AC, fn_800E3E58 y fn_800E3ED4, desde el asm. Las usa el efecto de chakra de code_800f7a88.c (fn_80102670,
 * fn_80102600, fn_801021DC): en stub, su valor +0x5C no bajaba nunca de 1.0 y la tarea no acababa sola. También las
 * llaman ya las burbujas del agua de code_80103550.c (fn_800E3888, fn_800E36AC, fn_800E3ED4; misma firma).
 * Interpolador (0x10 B): +0x0 modos (bit 1 lineal, bit 2 cuadrático de entrada, bit 3 cuadrático de salida; 1 = acabado),
 * +0x4 de, +0x8 a, +0xC frames (u16), +0xE frame actual (u16). */
extern gu32 lbl_8027703C; /* tabla de senos (f32, 0x4000 por vuelta; coseno = +0x1000 entradas) */

#define IPF(p, o) (((gf32*)((u8*)(p) + (o)))->v)
#define IPH(p, o) (((gu16*)((u8*)(p) + (o)))->v)

/* iniciar el interpolador ip: modos, de a a b en n frames (r5; a y b en f1/f2), frame 0 */
void fn_800E3888(void* ip, s32 mode, f32 a, f32 b, s32 n) { /* firma de code_80103550.c y code_800f7a88.c */
    U32AT(ip, 0x0) = mode;
    IPF(ip, 0x4) = a;
    IPF(ip, 0x8) = b;
    IPH(ip, 0xE) = 0;
    IPH(ip, 0xC) = (u16)n;
}

/* un paso del interpolador ip sobre *out, por cada bit 1..3 de +0x0 (releído en cada vuelta; el bit 0 no hace nada):
 * frame + 1 y out = de + (a - de)·f(frame)/f(n) con f lineal (bit 1) o cuadrática (bit 2); el bit 3 es la bajada
 * cuadrática a + (de - a)·(n - frame)²/n². Con frame ≥ n (cmplw), +0x0 = 1 (acabado). Los frames pasan a float sin
 * signo en el lineal y con signo (xoris) en los cuadráticos, como el asm. */
void fn_800E36AC(void* out, void* ip) {
    u32 i;

    if (U32AT(ip, 0x0) == 0) return;
    for (i = 0; i < 4; i++) {
        u32 cur, n;
        f32 a, b, q;

        if (!((U32AT(ip, 0x0) >> i) & 1)) continue;
        if (i == 0) continue;
        cur = IPH(ip, 0xE);
        n = IPH(ip, 0xC);
        if (cur >= n) {
            U32AT(ip, 0x0) = 1;
            continue;
        }
        IPH(ip, 0xE) = (u16)(cur + 1);
        cur = IPH(ip, 0xE);
        n = IPH(ip, 0xC);
        a = IPF(ip, 0x4);
        b = IPF(ip, 0x8);
        if (i == 1) {
            q = PPC_FDIVS(PPC_FMULS((f32)cur, PPC_FSUBS(b, a)), (f32)n);
            IPF(out, 0x0) = PPC_FADDS(a, q);
        } else if (i == 2) {
            q = PPC_FDIVS(PPC_FMULS((f32)(s32)(cur * cur), PPC_FSUBS(b, a)), (f32)(s32)(n * n));
            IPF(out, 0x0) = PPC_FADDS(a, q);
        } else {
            f32 d = (f32)(s32)(n - cur);

            q = PPC_FDIVS(PPC_FMULS(PPC_FMULS(d, d), PPC_FSUBS(a, b)), (f32)(s32)(n * n));
            IPF(out, 0x0) = PPC_FADDS(b, q);
        }
    }
}

/* out = base + v girado por el ángulo ang en y (tabla de senos, índice (ang + 2) >> 2): x' = v0·cos + v2·sin,
 * z' = v2·cos - v0·sin (fmadds con -sin); y' = v1. Lee y escribe componente a componente como el asm (out puede ser
 * base: fn_800E3ED4). */
void fn_800E3E58(void* out, void* base, s32 ang, void* v) {
    s32 k = (s32)((u32)ang + 2) >> 2;
    u32 si = ((u32)k << 2) & 0xFFFC;
    u32 ci = ((u32)(k + 0x1000) << 2) & 0xFFFC;
    u32 tb = lbl_8027703C.v;
    f32 s, c;

    s = DP(gf32, tb + si)->v;
    c = DP(gf32, tb + ci)->v;
    IPF(out, 0x0) = PPC_FADDS(IPF(base, 0x0), PPC_FMADDS(IPF(v, 0x0), c, PPC_FMULS(IPF(v, 0x8), s)));
    IPF(out, 0x4) = PPC_FADDS(IPF(base, 0x4), IPF(v, 0x4));
    tb = lbl_8027703C.v;
    s = DP(gf32, tb + si)->v;
    c = DP(gf32, tb + ci)->v;
    IPF(out, 0x8) = PPC_FADDS(IPF(base, 0x8), PPC_FMADDS(IPF(v, 0x0), -s, PPC_FMULS(IPF(v, 0x8), c)));
}

/* lo mismo sobre el propio out (out += v girado) */
void fn_800E3ED4(void* out, s32 ang, void* v) {
    s32 k = (s32)((u32)ang + 2) >> 2;
    u32 si = ((u32)k << 2) & 0xFFFC;
    u32 ci = ((u32)(k + 0x1000) << 2) & 0xFFFC;
    u32 tb = lbl_8027703C.v;
    f32 s, c;

    s = DP(gf32, tb + si)->v;
    c = DP(gf32, tb + ci)->v;
    IPF(out, 0x0) = PPC_FADDS(IPF(out, 0x0), PPC_FMADDS(IPF(v, 0x0), c, PPC_FMULS(IPF(v, 0x8), s)));
    IPF(out, 0x4) = PPC_FADDS(IPF(out, 0x4), IPF(v, 0x4));
    tb = lbl_8027703C.v;
    s = DP(gf32, tb + si)->v;
    c = DP(gf32, tb + ci)->v;
    IPF(out, 0x8) = PPC_FADDS(IPF(out, 0x8), PPC_FMADDS(IPF(v, 0x0), -s, PPC_FMULS(IPF(v, 0x8), c)));
}
#undef IPF
#undef IPH
/* RKO (12/10/26 17:29) — T5.62: fn_800E4230 (49 662 llamadas como stub) y fn_800E42F0 (49 761), desde el asm: las consultas
 * por frame de la VM de efectos y de los proyectiles sobre el personaje c (o, si c es acompañante, sobre su dueño:
 * fn_8004F550 con el bit 0x01000000 de c+0x0; si no, con el 0x00800000, el siguiente acompañante, fn_8004F570).
 *  - fn_800E4230: 1 si c (o el otro) «ha terminado»: bit 0x01000000 de +0x140 con el 0x04000000 de +0x12C, o el
 *    0x00800000 de +0x14C (EFT_SEQ_Exec acaba la tarea con ≠ 0). Primero mira c y solo después al otro.
 *  - fn_800E42F0: 1 si +0x868 > 0 (cmpwi) en c y, si lo hay, también en el otro; sin bits de acompañante basta c.
 * Como en el asm, el puntero que devuelven fn_8004F550/fn_8004F570 se usa sin mirar si es NULL. */
u8* fn_8004F550(u8* c);           /* code_8004cfac.c: dueño (acompañante anterior) o NULL */
u8* fn_8004F570(u8* c);           /* code_8004cfac.c: siguiente acompañante o NULL */
s32 fn_800E4230(void* cp);
s32 fn_800E42F0(void* cp);

static s32 chr_ended_800e4230(u8* c) {
    if ((U32AT(c, 0x140) & 0x01000000u) && (U32AT(c, 0x12C) & 0x04000000u)) return 1;
    if (U32AT(c, 0x14C) & 0x00800000u) return 1;
    return 0;
}

s32 fn_800E4230(void* cp) {
    u8* c = (u8*)cp;
    u32 f;

    if (chr_ended_800e4230(c)) return 1;
    f = U32AT(c, 0x0);
    if (f & 0x01000000u) return chr_ended_800e4230(fn_8004F550(c));
    if (f & 0x00800000u) return chr_ended_800e4230(fn_8004F570(c));
    return 0;
}

s32 fn_800E42F0(void* cp) {
    u8* c = (u8*)cp;
    u32 f;

    if ((s32)U32AT(c, 0x868) <= 0) return 0;
    f = U32AT(c, 0x0);
    if (f & 0x01000000u) return (s32)U32AT(fn_8004F550(c), 0x868) > 0;
    if (f & 0x00800000u) return (s32)U32AT(fn_8004F570(c), 0x868) > 0;
    return 1;
}
/* RKO (12/10/26 17:30) — T5.62 (mixtoB; bloque para code_800d9434.c, a empalmar antes del #endif final): fn_800E3D88,
 * desde el asm (hoja de 0x40 B): las 4 esquinas de un cuadro de lado (2w, 2h) en el plano z = 0, en el orden
 * (-w, h), (w, h), (w, -h), (-w, -h); z = lbl_80279FA8 (0.0f). fneg = cambio de signo bit a bit (también con NaN), y w/h
 * se guardan tal cual (stfs). La llama fn_80101B08 (dibujo del efecto de fn_80103088, code_800f7a88.c). */
extern const gf32 lbl_80279FA8; /* 0.0f */
void fn_800E3D88(void* out, f32 w, f32 h) {
    gf32* q = (gf32*)out;
    f32 z = lbl_80279FA8.v;

    q[0].v = -w;
    q[1].v = h;
    q[2].v = z;
    q[3].v = w;
    q[4].v = h;
    q[5].v = z;
    q[6].v = w;
    q[7].v = -h;
    q[8].v = z;
    q[9].v = -w;
    q[10].v = -h;
    q[11].v = z;
}


/* RKO (14/10/26 19:24) — T5.64 (diagnostico): fn_800E1438, desde el asm: un blr (48 llamadas como stub, desde chr_init en
 * chr_init.c, que no usa r3) */
void fn_800E1438(void* c);

void fn_800E1438(void* c) {
    (void)c;
}


/* RKO (14/10/26 19:43) — T5.64 (proyectiles, bloque para empalmar en code_800d9434.c antes del #endif final):
 * fn_800E415C, desde el asm: límite entero, min(max(x, lo), hi) (cmpw + ble / bge). La llama fn_80144E14 (tipo 0x22
 * de lbl_80213490, code_80133afc.c), que descarta el resultado: en stub solo contaba como stub alcanzado. */
s32 fn_800E415C(s32 x, s32 lo, s32 hi);

s32 fn_800E415C(s32 x, s32 lo, s32 hi) {
    if (x > lo) lo = x;
    if (lo < hi) hi = lo;
    return hi;
}
/* RKO (14/10/26 19:27) — T5.64 (estela, para empalmar en code_800d9434.c antes del #endif final): fn_800E417C, desde el asm.
 * Solo la llama fn_8010DB34 (code_8010a6ac.c), el dibujo de la estela con el bit 0x8 de T+0, dos veces por pareja de
 * puntos, con out en su pila: out[i] = fctiwz((f32)col[i] · s) para los 4 canales RGBA (el byte bajo; lbz + 0x4330… +
 * fsubs, fmuls con frA = el canal, fctiwz y stb, canal a canal). Como stub, la estela con ese bit dibujaba con colores de
 * la pila sin escribir. */
void fn_800E417C(u8* out, const u8* col, f32 s);

void fn_800E417C(u8* out, const u8* col, f32 s) {
    s32 i;

    for (i = 0; i < 4; i++) out[i] = (u8)PPC_FCTIWZ(PPC_FMULS((f32)col[i], s));
}

/* RKO (15/10/26 14:49) — T5.65: fn_800E5510 (4 llamadas como stub en la ejecución larga, desde un manejador de la VM de
 * efectos de code_800e657c.c), su tarea fn_800E53EC y su liberador fn_800E4368, desde el asm.
 *  - fn_800E5510(fichero, flags, n): tarea T de 0x40 B (prioridad 0x10, al final, TskSetPrevMalloc) y GObj 0xA073
 *    (p_link 0x1E; dibujo fn_800E4D50 en gx_link 0x31, prioridad 0; datos de usuario = T con el liberador fn_800E4368);
 *    n nodos de 0x3C B de F_LoadMalloc (borrados) encadenados tras el centinela de T+0x8 {dueño 1, siguiente, anterior}:
 *    cada nodo {dueño = él mismo, +0x4 = el centinela, +0x8 = el anterior último, +0xC = T, +0x38 = -1} y el último
 *    T+0x10. T: +0x0 flags, +0x14 fichero, +0x18 GObj, +0x1C nodos, +0x20 n. Devuelve T (NULL sin tarea; el asm no
 *    mira el GObj ni los nodos). n se compara con signo (cmpwi) y su producto por 0x3C va en u32.
 *  - fn_800E53EC(T, msg): mensaje 1 → estado 0xF1 y 1; 0x800 con el flag 0x100 y GameState +0x54 = 0: id +0x58 0x3F3
 *    pone el 0x10000 de los flags y 0x3F2 lo quita (devuelve 0). Sin mensaje: 0 → la textura de cada nodo (del último
 *    al primero: fn_800E5A84(nodo+0x10, fichero+0x4, (s16)nodo+0x30, 0)) y estado 1; 0xF0/0xF1 → borrar el GObj (su
 *    liberador hace TskFree de T); el resto, nada. Siempre 0.
 *  - fn_800E4368(T): SLIB_M_Free de los nodos (+0x1C) y TskFree(T).
 * El dibujo fn_800E4D50 sigue en stub: el efecto vive y acaba bien, pero no se dibuja. */
#include "game/gobj.h"
#include "game/tsk.h"
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority); /* gobjgxlink.c */
void fn_801D8F38(HSD_GObj* gobj, u8 kind, void* remove, void* data); /* gobjuserdata.c */
void fn_800E5A84(void* obj, void* tex, s32 img, s32 tlut); /* eft_main.c */
void fn_800E4D50(void* gobj, int pass);                    /* dibujo (stub) */
void fn_800E4368(void* data);
s32 fn_800E53EC(void* data, int msg);
void* fn_800E5510(void* file, u32 a, u32 n);

void fn_800E4368(void* data) {
    SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, U32AT(data, 0x1C)));
    TskFree(data);
}

s32 fn_800E53EC(void* data, int msg) {
    u8* t = (u8*)data;
    u8* gs = (u8*)&lbl_8022342C;

    if (msg != 0) {
        u32 f;

        if (msg & 1) {
            U32AT(t, 0x4) = 0xF1;
            return 1;
        }
        f = U32AT(t, 0x0);
        if ((f & 0x100) && (msg & 0x800) && (s32)U32AT(gs, 0x54) == 0) {
            if ((s32)U32AT(gs, 0x58) == 0x3F3) U32AT(t, 0x0) = f | 0x10000;
            if ((s32)U32AT(gs, 0x58) == 0x3F2) U32AT(t, 0x0) = U32AT(t, 0x0) & ~0x10000u;
        }
        return 0;
    }
    switch ((s32)U32AT(t, 0x4)) {
    case 0: {
        u32 e = U32AT(t, 0x10);
        u32 o;

        while ((o = U32AT(DP(u8, e), 0x0)) != 1) {
            u8* q = DP(u8, o);

            fn_800E5A84(q + 0x10, DP(void, U32AT(DP(u8, U32AT(t, 0x14)), 0x4)), ((gs16*)(q + 0x30))->v, 0);
            e = U32AT(DP(u8, e), 0x8);
        }
        U32AT(t, 0x4) = 1;
        break;
    }
    case 0xF0:
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, U32AT(t, 0x18)));
        break;
    default:
        break;
    }
    return 0;
}

void* fn_800E5510(void* file, u32 a, u32 n) {
    u8* t = (u8*)TskSetPrevMalloc(0x10, GFNP(fn_800E53EC), 0x40);
    HSD_GObj* g;
    u8* nd;
    u32 size, head;
    s32 i;

    if (t == NULL) return NULL;
    g = fn_801D7D88(0xA073, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_800E4D50), 0x31, 0);
    size = n * 0x3C;
    nd = (u8*)F_LoadMalloc(lbl_80222BA8, size);
    fn_801D8F38(g, 0xA, GFNP(fn_800E4368), t);
    memset(t, 0, 0x40);
    memset(nd, 0, size);
    head = GADDR(t) + 0x8;
    U32AT(t, 0x14) = GADDR(file);
    U32AT(t, 0x0) = a;
    U32AT(t, 0x8) = 1;
    U32AT(t, 0xC) = head;
    U32AT(t, 0x10) = head;
    U32AT(t, 0x1C) = GADDR(nd);
    U32AT(t, 0x18) = GADDR(g);
    U32AT(t, 0x20) = n;
    for (i = 0; i < (s32)n; i++) {
        u32 q = GADDR(nd);

        U32AT(DP(u8, U32AT(t, 0x10)), 0x4) = q;
        U32AT(nd, 0x0) = q;
        U32AT(nd, 0x4) = head;
        U32AT(nd, 0x8) = U32AT(t, 0x10);
        U32AT(t, 0x10) = q;
        U32AT(nd, 0xC) = GADDR(t);
        ((gs32*)(nd + 0x38))->v = -1;
        nd += 0x3C;
    }
    return t;
}
/* RKO (15/10/26 21:20) — T5.66: lo que alcanza el mando inyectado en este fichero, desde el asm.
 *  - Reglas de victoria por modo (GameCfg = lbl_802261D8; +0x8 bit 0x20000000 = partida con reglas, +0x3C estado:
 *    0x40000000 ya resuelto, 0x20000000 resolver en el siguiente frame, 0x60000000 = resuelto ahora; +0x40 misión):
 *    fn_800E2384 (límite de la misión por tablas de lbl_80211C18 y .sdata), fn_800E24D8/fn_800E251C (personaje con id),
 *    fn_800E2554 (resultado k → flags y +0x10 = 1 << k; 5), fn_800E26B0 (modo 0x12: retos de tres personajes con la
 *    tabla lbl_802432A8), fn_800E2E1C, fn_800E2FAC (tiempo, golpes…), fn_800E3100 (el mayor de 4 marcadores) y la
 *    tabla lbl_802432A8[i][j] (fn_800E3390 ≥, fn_800E33BC leer, fn_800E33FC escribir).
 *  - fn_800E156C: pone a cero lbl_802431D0.
 *  - Destello de lente (dibujo del GObj de fn_800E5510, gx_link 0x31): fn_800E4D50 con fn_800E588C (proyectar con la
 *    cámara: fn_800E57CC matriz de proyección, fn_800E5740 vector de 7 floats, fn_800E570C viewport), fn_800E494C
 *    (oclusión con GXPeekARGB), fn_800E4794 (estado de GX) y los quads fn_800E43A8 (girado) / fn_800E4634.
 * Lo que solo va a la FIFO (0xCC008000) pasa por e4d_fifo_s16/e4d_fifo_f32 (shims nulos: en el port no se dibuja;
 * ppcdiff --fifo los engancha). */
#include "sysdolphin/initialize.h" /* GXColor */
#include "guest/ppcint.h"

extern u8 lbl_80211C18[];          /* .data: límites por misión (s32 y s16) */
extern gs16 lbl_802769D0[4];       /* .sdata */
extern gs16 lbl_802769D8[4];
extern gs16 lbl_802769E0[4];
extern gs32 lbl_80277320;          /* .sbss: «último resultado por la primera regla» */
extern u8 lbl_802431D0[];          /* .bss (0xD8 B) */
extern const GXColor lbl_802769E8; /* 0x00000080 */
extern const GXColor lbl_802769EC; /* 0xFFFFFF00 */

s32 sound_queue_add(s32 id, s32 snd, s32 vol, s32 delay, s32 extra); /* sound.c */
void stats_update_fastest_win_time(s32 t);                            /* save_data.c */
void fn_8000AB1C(s32 k);                                              /* save_data.c */
s32 fn_80029B10(s32 team);                                            /* camera.c */
s32 fn_8004F460(s32 x);                                               /* code_8004cfac.c */
void* fn_8001D71C(s32 i);                                             /* camera.c */
s32 MATH_atan2(f32 y, f32 x);                                         /* math.c */
void* HSD_CObjGetCurrent(void);
void HSD_CObjGetViewingMtx(void* cobj, Mtx m);
void HSD_StateInvalidate(int mask);
void PSMTXIdentity(f32* m);
void PSMTXMultVecSR(const f32* m, const void* src, void* dst);
f32 PSVECMag(const void* v);
void C_MTXOrtho(f32* m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
void C_MTXFrustum(f32* m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
void C_MTXPerspective(f32* m, f32 fovY, f32 aspect, f32 n, f32 f);
void GXProject(f32 x, f32 y, f32 z, const void* mtx, const f32* pm, const f32* vp, f32* sx, f32* sy, f32* sz);
void GXPeekARGB(u16 x, u16 y, u32* color); /* stub en el port (no escribe *color) */
void GXSetNumChans(u8 n);
void GXSetChanCtrl(s32 chan, u8 enable, s32 amb_src, s32 mat_src, u32 light_mask, s32 diff_fn, s32 attn_fn);
void GXSetChanAmbColor(s32 chan, GXColor color);
void GXSetChanMatColor(s32 chan, GXColor color);
void GXSetZMode(u8 enable, int func, u8 update);
void GXSetBlendMode(s32 type, s32 src, s32 dst, s32 op);
void GXSetNumTexGens(u8 n);
void GXSetTexCoordGen2(u32 dst, u32 func, u32 src, u32 mtx, u8 normalize, u32 pt_mtx);
void GXSetNumTevStages(u8 n);
void GXSetTevColorOp(u32 stage, s32 op, u32 bias, u32 scale, u32 clamp, u32 out_reg);
void GXSetTevAlphaOp(u32 stage, s32 op, u32 bias, u32 scale, u32 clamp, u32 out_reg);
void GXSetTevColorIn(u32 stage, u32 a, u32 b, u32 c, u32 d);
void GXSetTevAlphaIn(u32 stage, u32 a, u32 b, u32 c, u32 d);
void GXSetAlphaCompare(int c0, u8 r0, int op, int c1, u8 r1);
void GXSetZCompLoc(u8 before_tex);
void GXSetColorUpdate(u8 on);
void GXSetAlphaUpdate(u8 on);
void GXLoadTexMtxImm(void* mtx, u32 id, s32 type);
void GXSetCullMode(s32 mode);
void GXLoadTexObj(void* obj, u32 id);
void GXSetTevOrder(u32 stage, u32 coord, u32 map, u32 color);
void GXSetTevColor(u32 id, GXColor color);
void GXClearVtxDesc(void);
void fog_disable(void);
void fn_801101E0(void* out, const void* a, const void* b, f32 t); /* code_8010a6ac.c: out = t·a + (1 - t)·b (x, y) */

s32 fn_800E2384(s32 m);
s32 fn_800E24D8(void* c, s32 id);
void* fn_800E251C(s32 i, s32 id);
s32 fn_800E2554(void* st, s32 k);
s32 fn_800E26B0(void* st, void* b);
s32 fn_800E2E1C(void* st, void* b);
s32 fn_800E2FAC(u32 a);
s32 fn_800E3100(void* st, void* v);
s32 fn_800E3390(s32 i, s32 j, s32 v);
s32 fn_800E33BC(s32 i, s32 j);
void fn_800E33FC(s32 i, s32 j, s32 v);
void fn_800E156C(void);
void fn_800E570C(void* out, void* cobj);
void fn_800E5740(void* out, void* m, s32 kind);
s32 fn_800E57CC(void* cobj, void* m);
void fn_800E588C(void* out, void* cobj, void* v);
void fn_800E43A8(void* e, void* pos, s32 ang);
void fn_800E4634(void* e, void* pos);
void fn_800E4794(void);
f32 fn_800E494C(void* d, void* pos, void* cobj);

#define D9_CFG(o) (((gs32*)((u8*)&lbl_802261D8 + (o)))->v)
#define D9_F(p, o) (((gf32*)((u8*)(p) + (o)))->v)
#define D9_S16(p, o) (((gs16*)((u8*)(p) + (o)))->v)
#define S32AT_D9(p, o) (((gs32*)((u8*)(p) + (o)))->v)

/* límite de la misión m (GameCfg+0x40): s32 de lbl_80211C18 (0-0x26 y 0x10A-0x10D), s16 de sus tablas (0x71-0x142 por
 * tramos) o de tres tablas de .sdata (0x111-0x11B); -1 en los huecos. Los tramos van de mayor a menor como el asm. */
s32 fn_800E2384(s32 m) {
    u32 t = GADDR(lbl_80211C18);

    if (m >= 0x159) return -1;
    if (m >= 0x143) return -1;
    if (m >= 0x11C) return DP(gs16, t + 0x1E0 + ((u32)(m - 0x11C) << 1))->v;
    if (m >= 0x118) return lbl_802769E0[m - 0x118].v;
    if (m >= 0x114) return lbl_802769D8[m - 0x114].v;
    if (m >= 0x111) return lbl_802769D0[m - 0x111].v;
    if (m >= 0x110) return -1;
    if (m >= 0x10E) return -1;
    if (m >= 0x10A) return DP(gs32, t + 0x1D0 + ((u32)(m - 0x10A) << 2))->v;
    if (m >= 0xE3) return DP(gs16, t + 0x180 + ((u32)(m - 0xE3) << 1))->v;
    if (m >= 0xBD) return DP(gs16, t + 0x134 + ((u32)(m - 0xBD) << 1))->v;
    if (m >= 0x97) return DP(gs16, t + 0xE8 + ((u32)(m - 0x97) << 1))->v;
    if (m >= 0x71) return DP(gs16, t + 0x9C + ((u32)(m - 0x71) << 1))->v;
    if (m >= 0x4C) return -1;
    if (m >= 0x27) return -1;
    if (m < 0) return -1;
    return DP(gs32, t + ((u32)m << 2))->v;
}

/* 1 si el personaje c existe, tiene id (+0x1C) y está «fuera» (+0x140 bit 0x01000000 o +0x144 bit 0x10) */
s32 fn_800E24D8(void* c, s32 id) {
    if (c == NULL) return 0;
    if (S32AT_D9(c, 0x1C) != id) return 0;
    if (U32AT(c, 0x140) & 0x01000000) return 1;
    return (U32AT(c, 0x144) >> 4) & 1;
}

/* el personaje del hueco i (GameCfg.chr[i]) si su id (+0x1C) es id; si no, NULL */
void* fn_800E251C(s32 i, s32 id) {
    u32 c = DP(gu32, GADDR(&lbl_802261D8) + 0x2220 + ((u32)i << 2))->v;

    if (c == 0) return NULL;
    if (S32AT_D9(DP(u8, c), 0x1C) == id) return DP(void, c);
    return NULL;
}

/* resultado k (0-3) del combate: st+0x0 sin 0x800 y con 0x400, st+0x10 = 1 << k; si el equipo k tiene a alguien en pie
 * (fn_80029B10), récord de tiempo con st+0x14. Devuelve 5 (o -1 con k fuera de 0-3, sin tocar nada) */
s32 fn_800E2554(void* st, s32 k) {
    s32 r = -1;

    switch (k) {
    case 0:
    case 1:
    case 2:
    case 3:
        U32AT(st, 0x0) = U32AT(st, 0x0) & ~0x800u;
        U32AT(st, 0x0) = U32AT(st, 0x0) | 0x400;
        U32AT(st, 0x10) = 1u << k;
        r = 5;
        if (fn_80029B10(k) != 0) stats_update_fastest_win_time(S32AT_D9(st, 0x14));
        break;
    default:
        break;
    }
    return r;
}

/* el «solo uno a cero» de los 4 marcadores b[0..3]: el primero cuyo marcador es 0 con los otros tres distintos de 0 →
 * fn_800E2554(st, k) (k = 0 además pone lbl_80277320 = 1); si no hay, *done = 0. Común a fn_800E26B0 (modo 4 y +0x84) */
static s32 d9_one_zero(void* st, void* b, s32* done) {
    s32 r;

    *done = 1;
    if (S32AT_D9(b, 0x0) == 0 && S32AT_D9(b, 0x4) != 0 && S32AT_D9(b, 0x8) != 0 && S32AT_D9(b, 0xC) != 0) {
        r = fn_800E2554(st, 0);
        lbl_80277320.v = 1;
        return r;
    }
    if (S32AT_D9(b, 0x4) == 0 && S32AT_D9(b, 0x0) != 0 && S32AT_D9(b, 0x8) != 0 && S32AT_D9(b, 0xC) != 0)
        return fn_800E2554(st, 1);
    if (S32AT_D9(b, 0x8) == 0 && S32AT_D9(b, 0x0) != 0 && S32AT_D9(b, 0x4) != 0 && S32AT_D9(b, 0xC) != 0)
        return fn_800E2554(st, 2);
    if (S32AT_D9(b, 0xC) == 0 && S32AT_D9(b, 0x0) != 0 && S32AT_D9(b, 0x4) != 0 && S32AT_D9(b, 0x8) != 0)
        return fn_800E2554(st, 3);
    *done = 0;
    return -1;
}

static int d9_all4(void* b) {
    return S32AT_D9(b, 0x0) != 0 && S32AT_D9(b, 0x4) != 0 && S32AT_D9(b, 0x8) != 0 && S32AT_D9(b, 0xC) != 0;
}

/* el reto j = 0 del personaje i cumplido → marcarlo (tabla[i][0] = 1) y sonido 0x253; c = personaje, cond = condición
 * del modo ya evaluada */
static void d9_mark(s32 i) {
    if (fn_800E33BC(i, 0) == 0) {
        fn_800E33FC(i, 0, 1);
        sound_queue_add(0x300, 0x253, 0x7F00, 0, 0);
    }
}

/* modo de combate 0x12 (retos de tres personajes, huecos 0, 2 y 4): según st+0xC (0-4) y GameCfg+0x84 */
s32 fn_800E26B0(void* st, void* b) {
    s32 r = -1;
    s32 done;
    u32 c0, c1, c2;

    if (D9_CFG(0x14) != 0x12) return -1;
    lbl_80277320.v = 0;
    if (D9_CFG(0x84) != 0) {
        if (d9_all4(b)) {
            r = 5;
            U32AT(st, 0x0) = U32AT(st, 0x0) & ~0x800u;
            U32AT(st, 0x0) = U32AT(st, 0x0) | 0x200;
            U32AT(st, 0x10) = (U32AT(st, 0x0) >> 25) & 0xF;
            return r;
        }
        r = d9_one_zero(st, b, &done);
        return done ? r : -1;
    }
    c0 = (u32)D9_CFG(0x2220);
    c1 = (u32)D9_CFG(0x2228);
    c2 = (u32)D9_CFG(0x2230);
    if (c0 == 0 || c1 == 0 || c2 == 0) return -1;
    switch (S32AT_D9(st, 0xC)) {
    case 0:
        if (S32AT_D9(DP(u8, U32AT(DP(u8, c0), 0x114)), 0x20) == 0xA) d9_mark(0);
        if (S32AT_D9(DP(u8, U32AT(DP(u8, c1), 0x114)), 0x20) == 0xA) d9_mark(1);
        if (S32AT_D9(DP(u8, U32AT(DP(u8, c2), 0x114)), 0x20) == 0xA) d9_mark(2);
        if (fn_800E3390(0, 0, 1) != 0 || fn_800E3390(1, 0, 1) != 0 || fn_800E3390(2, 0, 1) != 0) r = 5;
        break;
    case 1:
        if (S32AT_D9(DP(u8, U32AT(DP(u8, c0), 0x114)), 0x20) == 0xA && (U32AT(DP(u8, c0), 0x12C) & 0x40)) d9_mark(0);
        if (S32AT_D9(DP(u8, U32AT(DP(u8, c1), 0x114)), 0x20) == 0xA && (U32AT(DP(u8, c1), 0x12C) & 0x40)) d9_mark(1);
        if (S32AT_D9(DP(u8, U32AT(DP(u8, c2), 0x114)), 0x20) == 0xA && (U32AT(DP(u8, c2), 0x12C) & 0x40)) d9_mark(2);
        if (fn_800E3390(0, 0, 1) != 0 || fn_800E3390(1, 0, 1) != 0 || fn_800E3390(2, 0, 1) != 0) r = 5;
        break;
    case 2:
        if ((U32AT(DP(u8, c0), 0x14C) & 0x10000000) && (U32AT(DP(u8, c0), 0x13C) & 0x8)) d9_mark(0);
        if ((U32AT(DP(u8, c1), 0x14C) & 0x10000000) && (U32AT(DP(u8, c1), 0x13C) & 0x8)) d9_mark(1);
        if ((U32AT(DP(u8, c2), 0x14C) & 0x10000000) && (U32AT(DP(u8, c2), 0x13C) & 0x8)) d9_mark(2);
        if (fn_800E3390(0, 0, 1) != 0 || fn_800E3390(1, 0, 1) != 0 || fn_800E3390(2, 0, 1) != 0) r = 5;
        break;
    case 3:
        if (fn_800E24D8(fn_800E251C(1, 5), 5) != 0 && S32AT_D9(DP(u8, U32AT(DP(u8, c0), 0x114)), 0x20) == 0x1FA &&
            !(U32AT(DP(u8, c0), 0x138) & 0x40000)) {
            sound_queue_add(0x300, 0x253, 0x7F00, 0, 0);
            r = 5;
        }
        break;
    case 4:
        if (d9_all4(b)) return fn_800E2554(st, 1);
        r = d9_one_zero(st, b, &done);
        if (!done) r = -1;
        break;
    default:
        break;
    }
    return r;
}

/* reglas con marcador: b = 4 marcadores (s32) del llamador */
s32 fn_800E2E1C(void* st, void* b) {
    u32 f;
    s32 lim;

    if (!((u32)D9_CFG(0x8) & 0x20000000)) return -1;
    f = (u32)D9_CFG(0x3C);
    if (f & 0x40000000) return -1;
    if ((u32)D9_CFG(0x0) & 0x1000) return -1;
    if (f & 0x20000000) {
        D9_CFG(0x3C) = (s32)(f | 0x40000000);
        return -1;
    }
    lim = fn_800E2384(D9_CFG(0x40));
    f = (u32)D9_CFG(0x3C);
    if ((f & 0x100) && ((u32)D9_CFG(0x8) & 0x20) && S32AT_D9(b, 0x0) == 0 && S32AT_D9(b, 0x4) != 0)
        D9_CFG(0x3C) = (s32)(f | 0x60000000);
    f = (u32)D9_CFG(0x3C);
    if (f & 0x200) {
        if (S32AT_D9(b, 0x0) == 0 && S32AT_D9(b, 0x4) != 0 && S32AT_D9(b, 0x8) != 0 && S32AT_D9(b, 0xC) != 0)
            D9_CFG(0x3C) = (s32)(f | 0x60000000);
        if (S32AT_D9(b, 0x0) != 0) return fn_800E2554(st, 1);
    }
    if ((u32)D9_CFG(0x3C) & 0x80) {
        u8* p = DP(u8, (u32)D9_CFG(0x180));

        if ((s32)D9_S16(p, 0x164) + (s32)D9_S16(p, 0x166) >= lim) {
            fn_8000AB1C(D9_CFG(0x40));
            D9_CFG(0x3C) = (s32)((u32)D9_CFG(0x3C) | 0x60000000);
            return fn_800E2554(st, 0);
        }
    }
    return -1;
}

/* reglas por tiempo/golpes sin marcador: cumplida → GameState +0x60 = 0x1D, +0x64 = 0, TskSendMsg(0x1000) y misión
 * resuelta. Devuelve siempre -1. El argumento no se lee (r3 se pisa con lis). */
s32 fn_800E2FAC(u32 a) {
    s32 hit = 0;
    u32 f;
    s32 lim;

    (void)a;
    if (!((u32)D9_CFG(0x8) & 0x20000000)) return -1;
    f = (u32)D9_CFG(0x3C);
    if (f & 0x40000000) return -1;
    if (f & 0x20000000) {
        D9_CFG(0x3C) = (s32)(f | 0x40000000);
        return -1;
    }
    lim = fn_800E2384(D9_CFG(0x40));
    f = (u32)D9_CFG(0x3C);    /* una sola lectura para las cuatro pruebas, como el asm */
    if (f & 0x8) {
        s32 v = ((u32)D9_CFG(0x8) & 0x40000000) ? D9_CFG(0x1CC) : D9_CFG(0x1C8);

        if (v >= lim) hit = 1;
    }
    if ((f & 0x20) && D9_CFG(0x1B0) >= lim) hit = 1;
    if ((f & 0x40) && D9_CFG(0x1B0) >= lim) hit = 1;
    if ((f & 0x100) && ((u32)D9_CFG(0x8) & 0x20)) {
        u8* p = DP(u8, U32AT(DP(u8, (u32)D9_CFG(0x180)), 0x40));

        if (S32AT_D9(p, 0x260) < 0) D9_CFG(0x3C) = (s32)((u32)D9_CFG(0x3C) | 0x60000000);
    }
    if (hit) {
        U32AT(&lbl_8022342C, 0x60) = 0x1D;
        U32AT(&lbl_8022342C, 0x64) = 0;
        TskSendMsg(0x1000);
        fn_8000AB1C(D9_CFG(0x40));
        D9_CFG(0x3C) = (s32)((u32)D9_CFG(0x3C) | 0x60000000);
    }
    return -1;
}

/* ganador por el mayor de 4 marcadores float v[0..3] (misiones 0x143-0x158 con GameCfg+0x8 & 0x20, y 0x159-0x167):
 * st+0x10 = 1 << (primer índice igual al máximo; fcmpu: con NaN puede no haber ninguno y +0x10 no cambia), st+0x0 |=
 * 0x800 y luego 0x400; si gana el 0, lbl_80277320 = 1 y misión resuelta; si no, lbl_80277320 = 0. Devuelve 5 o -1 */
s32 fn_800E3100(void* st, void* v) {
    u32 f8 = (u32)D9_CFG(0x8);
    s32 m;
    f32 mx;
    s32 i;

    if (!(f8 & 0x20000000)) return -1;
    if ((u32)D9_CFG(0x3C) & 0x40000000) return -1;
    m = D9_CFG(0x40);
    if (m >= 0x159) {
        if (m >= 0x168) return -1;
    } else {
        if (m < 0x143) return -1;
        if (!(f8 & 0x20)) return -1;
    }
    mx = D9_F(v, 0x0);
    if (mx < D9_F(v, 0x4)) mx = D9_F(v, 0x4); /* fcmpo + bge: solo si es menor (con NaN no cambia) */
    if (mx < D9_F(v, 0x8)) mx = D9_F(v, 0x8);
    if (mx < D9_F(v, 0xC)) mx = D9_F(v, 0xC);
    for (i = 0; i < 4; i++) {
        if (mx == D9_F(v, (u32)i << 2)) {
            U32AT(st, 0x10) = 1u << i;
            break;
        }
    }
    U32AT(st, 0x0) = U32AT(st, 0x0) | 0x800;
    U32AT(st, 0x0) = U32AT(st, 0x0) | 0x400;
    if (U32AT(st, 0x10) & 1) {
        u32 f = (u32)D9_CFG(0x3C);

        lbl_80277320.v = 1;
        D9_CFG(0x3C) = (s32)(f | 0x60000000);
    } else {
        lbl_80277320.v = 0;
    }
    return 5;
}

/* tabla lbl_802432A8[i][j] (s32, 4 por fila; dirección en u32 como el asm) */
#define D9_TAB(i, j) DP(gs32, GADDR(lbl_802432A8) + ((u32)(i) << 4) + ((u32)(j) << 2))->v
s32 fn_800E3390(s32 i, s32 j, s32 v) {
    return D9_TAB(i, j) >= v; /* srwi/srawi/subfc/adde = comparación con signo */
}

s32 fn_800E33BC(s32 i, s32 j) {
    return D9_TAB(i, j);
}

void fn_800E33FC(s32 i, s32 j, s32 v) {
    D9_TAB(i, j) = v;
}

/* RKO (29/10/26 17:16) — T5.78 (P1): lo que usan los guiones del modo de combate 0x12 (retos con la tabla lbl_802432A8 y el marcador
 * lbl_80277320), desde el asm de GNT4 (cmpver: iguales en las dos versiones).
 *  - fn_800E33D8 (20/35 de seq9.c, Kimimaro): lbl_802432A8[i][j] += v.
 *  - fn_800E3224 (code_800cf300.c): solo en el modo 0x12 (GameCfg+0x14), marcador = x != 0 (el asm escribe 0 y luego 1).
 *  - fn_800E3254 (50/09 de seq6.c): en el modo 0x12, con a = 0x10E o 0x110-0x113 (0x10F no), sound_queue_add(0x300, 0x115 si
 *    el marcador está puesto y 0x116 si no, 0x7F00, b, 0).
 *  - fn_800E32E4 (50/08): en el modo 0x12, con a = 6, 8, 9, 14 o 15, GameState +0x60 = 0x1D (marcador puesto) o 0x1E, +0x64 =
 *    b y TskSendMsg(0x1000) (el asm deja b en r4 y GameState en r5; TskSendMsg solo lee r3).
 *  - fn_800E2304 / fn_800E22E0 (61/CA y 61/CB): con el bloque de lbl_80277318 (entradas de 0x7C B), la entrada i recibe tres
 *    floats en +0x18 o en +0x3C. */
void fn_800E33D8(s32 i, s32 j, s32 v);
void fn_800E3224(s32 x);
void fn_800E3254(s32 a, s32 b);
void fn_800E32E4(s32 a, s32 b);
void fn_800E2304(s32 i, f32 x, f32 y, f32 z);
void fn_800E22E0(s32 i, f32 x, f32 y, f32 z);

void fn_800E33D8(s32 i, s32 j, s32 v) {
    D9_TAB(i, j) = (s32)((u32)D9_TAB(i, j) + (u32)v);
}

void fn_800E3224(s32 x) {
    if (D9_CFG(0x14) != 0x12) return;
    lbl_80277320.v = 0;
    if (x == 0) return;
    lbl_80277320.v = 1;
}

void fn_800E3254(s32 a, s32 b) {
    if (D9_CFG(0x14) != 0x12) return;
    if (a == 0x10F) return;
    if (a < 0x10F ? a < 0x10E : a >= 0x114) return;
    if (lbl_80277320.v != 0) {
        sound_queue_add(0x300, 0x115, 0x7F00, b, 0);
    } else {
        sound_queue_add(0x300, 0x116, 0x7F00, b, 0);
    }
}

void fn_800E32E4(s32 a, s32 b) {
    if (D9_CFG(0x14) != 0x12) return;
    if (a < 10) {
        if (a == 7 || a < 6) return;
    } else {
        if (a >= 0x10 || a < 0xE) return;
    }
    if (lbl_80277320.v != 0) {
        U32AT(&lbl_8022342C, 0x60) = 0x1D;
        U32AT(&lbl_8022342C, 0x64) = (u32)b;
        TskSendMsg(0x1000);
    } else {
        U32AT(&lbl_8022342C, 0x60) = 0x1E;
        U32AT(&lbl_8022342C, 0x64) = (u32)b;
        TskSendMsg(0x1000);
    }
}

void fn_800E2304(s32 i, f32 x, f32 y, f32 z) {
    u32 p = GV(lbl_80277318);

    if (p == 0) return;
    p += (u32)i * 0x7Cu;
    DP(gf32, p + 0x18)->v = x;
    DP(gf32, p + 0x1C)->v = y;
    DP(gf32, p + 0x20)->v = z;
}

void fn_800E22E0(s32 i, f32 x, f32 y, f32 z) {
    u32 p = GV(lbl_80277318);

    if (p == 0) return;
    p += (u32)i * 0x7Cu;
    DP(gf32, p + 0x3C)->v = x;
    DP(gf32, p + 0x40)->v = y;
    DP(gf32, p + 0x44)->v = z;
}
#undef D9_TAB

/* lbl_802431D0: palabra 0 = 0 y 3 entradas de 5 s16 (+4, paso 10 B) y 15 floats (+0x24, paso 0x3C) a 0.0, en el
 * orden de escritura del asm */
void fn_800E156C(void) {
    extern const gf32 lbl_80279F50; /* 0.0 */
    u32 a = GADDR(lbl_802431D0);
    u32 h = a, f = a;
    f32 z = lbl_80279F50.v;
    s32 k;

    DP(gu32, a)->v = 0;
    for (k = 0; k < 3; k++) {
        DP(gs16, h + 0x4)->v = 0;
        DP(gf32, f + 0x24)->v = z;
        DP(gf32, f + 0x28)->v = z;
        DP(gf32, f + 0x2C)->v = z;
        DP(gs16, h + 0x6)->v = 0;
        DP(gf32, f + 0x30)->v = z;
        DP(gf32, f + 0x34)->v = z;
        DP(gf32, f + 0x38)->v = z;
        DP(gs16, h + 0x8)->v = 0;
        DP(gf32, f + 0x3C)->v = z;
        DP(gf32, f + 0x40)->v = z;
        DP(gf32, f + 0x44)->v = z;
        DP(gs16, h + 0xA)->v = 0;
        DP(gf32, f + 0x48)->v = z;
        DP(gf32, f + 0x4C)->v = z;
        DP(gf32, f + 0x50)->v = z;
        DP(gs16, h + 0xC)->v = 0;
        h += 0xA;
        DP(gf32, f + 0x54)->v = z;
        DP(gf32, f + 0x58)->v = z;
        DP(gf32, f + 0x5C)->v = z;
        f += 0x3C;
    }
}

/* viewport de la cámara (6 floats, como GXGetViewportv): izquierda (+0xC), arriba (+0x14), ancho (+0x10), alto (+0x18),
 * 0.0 y 1.0 */
void fn_800E570C(void* out, void* cobj) {
    f32 z = 0.0f, o = 1.0f;

    D9_F(out, 0x0) = D9_F(cobj, 0xC);
    D9_F(out, 0x4) = D9_F(cobj, 0x14);
    D9_F(out, 0x8) = D9_F(cobj, 0x10);
    D9_F(out, 0xC) = D9_F(cobj, 0x18);
    D9_F(out, 0x10) = z;
    D9_F(out, 0x14) = o;
}

/* vector de proyección (7 floats, como GXGetProjectionv) desde la 4×4 m: kind 0 = perspectiva, 1 = ortográfica; otro
 * valor no escribe nada */
void fn_800E5740(void* out, void* m, s32 kind) {
    if (kind == 1) {
        D9_F(out, 0x0) = 1.0f;
        D9_F(out, 0x4) = D9_F(m, 0x0);
        D9_F(out, 0x8) = D9_F(m, 0xC);
        D9_F(out, 0xC) = D9_F(m, 0x14);
        D9_F(out, 0x10) = D9_F(m, 0x1C);
        D9_F(out, 0x14) = D9_F(m, 0x28);
        D9_F(out, 0x18) = D9_F(m, 0x2C);
    } else if (kind == 0) {
        D9_F(out, 0x0) = 0.0f;
        D9_F(out, 0x4) = D9_F(m, 0x0);
        D9_F(out, 0x8) = D9_F(m, 0x8);
        D9_F(out, 0xC) = D9_F(m, 0x14);
        D9_F(out, 0x10) = D9_F(m, 0x18);
        D9_F(out, 0x14) = D9_F(m, 0x28);
        D9_F(out, 0x18) = D9_F(m, 0x2C);
    }
}

/* matriz de proyección de la cámara según su tipo (+0x50): 1 perspectiva y 2 frustum (devuelven 0), 3 ortográfica (1).
 * Con otro tipo el asm devuelve el r31 del llamador sin iniciar; su único llamador (fn_800E588C) tiene ahí su tercer
 * argumento, un puntero de consola (negativo como s32), y fn_800E5740 no hace nada con él: el port devuelve -1, que da
 * lo mismo. */
s32 fn_800E57CC(void* cobj, void* m) {
    switch (((u8*)cobj)[0x50]) {
    case 1:
        C_MTXPerspective((f32*)m, D9_F(cobj, 0x40), D9_F(cobj, 0x44), D9_F(cobj, 0x38), D9_F(cobj, 0x3C));
        return 0;
    case 2:
        C_MTXFrustum((f32*)m, D9_F(cobj, 0x40), D9_F(cobj, 0x44), D9_F(cobj, 0x48), D9_F(cobj, 0x4C), D9_F(cobj, 0x38),
                     D9_F(cobj, 0x3C));
        return 0;
    case 3:
        C_MTXOrtho((f32*)m, D9_F(cobj, 0x40), D9_F(cobj, 0x44), D9_F(cobj, 0x48), D9_F(cobj, 0x4C), D9_F(cobj, 0x38),
                   D9_F(cobj, 0x3C));
        return 1;
    default:
        return -1;
    }
}

/* proyecta v (3 floats) con la cámara cobj → out[0..2] (pantalla x, y, z) */
void fn_800E588C(void* out, void* cobj, void* v) {
    gf32 view[12];
    gf32 proj[16];
    gf32 pv[7];
    gf32 vp[6];
    s32 kind;

    HSD_CObjGetViewingMtx(cobj, (f32(*)[4])(void*)view);
    kind = fn_800E57CC(cobj, (void*)proj);
    fn_800E5740((void*)pv, (void*)proj, kind);
    fn_800E570C((void*)vp, cobj);
    GXProject(D9_F(v, 0x0), D9_F(v, 0x4), D9_F(v, 0x8), (void*)view, (f32*)(void*)pv, (f32*)(void*)vp, (f32*)out,
              (f32*)((u8*)out + 4), (f32*)((u8*)out + 8));
}

/* RKO (23/10/26 19:30) — T7.7: escrituras en la FIFO de GX (en el DOL, 0xCC008000) → escritor común del port
 * (guest/gxfifo.h: descartar, búfer o gancho); ppcdiff --fifo sigue enganchando estos shims */
#include "guest/gxfifo.h"
static void e4d_fifo_s16(s16 v) { gxfifo_s16(v); }
static void e4d_fifo_f32(f32 v) { gxfifo_f32(v); }

/* tabla de senos (0x4000 por vuelta): entrada i & 0x3FFF ((i << 2) & 0xFFFC en bytes, como el rlwinm del asm) */
static f32 e4d_tab(u32 i) {
    return DP(gf32, lbl_8027703C.v + ((i << 2) & 0xFFFC))->v;
}

/* un vértice: posición s16 (centro + desplazamiento, sumas en 32 bits y sth) y coordenadas de textura */
static void e4d_vtx(s32 x, s32 y, f32 s, f32 t) {
    e4d_fifo_s16((s16)x);
    e4d_fifo_s16((s16)y);
    e4d_fifo_f32(s);
    e4d_fifo_f32(t);
}

/* quad girado (tira de 4) del elemento e (+0x32 tamaño s16) en pos (2 floats) con ángulo ang (0x10000 por vuelta):
 * vértices a ang, ang + 0x4000, ang + 0xC000 y ang + 0x8000 a la mitad del tamaño */
void fn_800E43A8(void* e, void* pos, s32 ang) {
    f32 half;
    s32 k;
    static const u32 add[4] = {0, 0x4000, 0xC000, 0x8000};
    static const f32 st[4][2] = {{0.0f, 0.0f}, {1.0f, 0.0f}, {0.0f, 1.0f}, {1.0f, 1.0f}};

    HSD_CObjGetCurrent();
    half = PPC_FMULS((f32)D9_S16(e, 0x32), 0.5f);
    GXBegin(0x98, 0, 4);
    for (k = 0; k < 4; k++) {
        u32 i = (u32)((s32)((u32)ang + add[k] + 2) >> 2);
        s32 c = PPC_FCTIWZ(PPC_FMULS(half, e4d_tab(i + 0x1000)));
        s32 s = PPC_FCTIWZ(PPC_FMULS(half, e4d_tab(i)));
        s32 x = PPC_FCTIWZ(D9_F(pos, 0x0));
        s32 y = PPC_FCTIWZ(D9_F(pos, 0x4));

        e4d_vtx((s32)((u32)x + (u32)c), (s32)((u32)y + (u32)s), st[k][0], st[k][1]);
    }
}

/* quad sin girar del elemento e en pos: lado = +0x32 / 2 (división con signo, como srwi + add + srawi) */
void fn_800E4634(void* e, void* pos) {
    s32 h;

    HSD_CObjGetCurrent();
    h = (s16)(D9_S16(e, 0x32) / 2);
    GXBegin(0x98, 0, 4);
    e4d_vtx(PPC_FCTIWZ(D9_F(pos, 0x0)) - h, PPC_FCTIWZ(D9_F(pos, 0x4)) - h, 0.0f, 0.0f);
    e4d_vtx(PPC_FCTIWZ(D9_F(pos, 0x0)) + h, PPC_FCTIWZ(D9_F(pos, 0x4)) - h, 1.0f, 0.0f);
    e4d_vtx(PPC_FCTIWZ(D9_F(pos, 0x0)) - h, PPC_FCTIWZ(D9_F(pos, 0x4)) + h, 0.0f, 1.0f);
    e4d_vtx(PPC_FCTIWZ(D9_F(pos, 0x0)) + h, PPC_FCTIWZ(D9_F(pos, 0x4)) + h, 1.0f, 1.0f);
}

/* estado de GX del destello: un canal sin luz, mezcla aditiva, una textura, TEV (textura · color 1), sin z, matriz de
 * vista de la cámara en curso, sin niebla */
void fn_800E4794(void) {
    gf32 m[12];

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 0, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 0, 0, 2, 2);
    GXSetChanAmbColor(4, lbl_802769E8);
    GXSetChanMatColor(4, lbl_802769EC);
    GXSetZMode(0, 7, 0);
    GXSetBlendMode(1, 4, 1, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXSetNumTevStages(1);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 0xF, 2, 8, 0xF);
    GXSetTevAlphaIn(0, 7, 1, 4, 7);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetZCompLoc(1);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(0);
    PSMTXIdentity((f32*)(void*)m);
    GXLoadTexMtxImm((void*)m, 0x1E, 1);
    HSD_CObjGetViewingMtx(HSD_CObjGetCurrent(), (f32(*)[4])(void*)m);
    GXLoadPosMtxImm((f32(*)[4])(void*)m, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(0);
    fog_disable();
}

/* ¿la z del EFB en (x, y) tapa la del destello? (cmplw: menor sin signo y a más de 1000) */
static int e4d_hidden(u32 x, u32 y, u32 zl) {
    gu32 col; /* palabra de consola (big-endian), como la escribe GXPeekARGB */
    s32 d;

    col.v = 0; /* el stub del port no escribe; en la consola GXPeekARGB siempre lo hace */
    GXPeekARGB((u16)x, (u16)y, (u32*)(void*)&col);
    if (col.v >= zl) return 0;
    d = (s32)(col.v - zl);
    d = (d ^ (d >> 31)) - (d >> 31);
    return d > 1000;
}

/* visibilidad del destello d (pantalla +0x30/+0x34, z +0x38, altura +0x3C) en pos con la cámara cobj: 1.0 menos 0.1 si
 * el centro está tapado y 0.075 por cada punto tapado o fuera del viewport de dos anillos (4 a radio r/2 desde 0x2000 y
 * 8 a radio r desde 0, r = distancia en pantalla al punto «alto») */
f32 fn_800E494C(void* d, void* pos, void* cobj) {
    gf32 view[12];
    gf32 v[3];
    f32 vis = 1.0f;
    f32 r, rh;
    s32 x0 = PPC_FCTIWZ(D9_F(d, 0x30));
    s32 y0 = PPC_FCTIWZ(D9_F(d, 0x34));
    u32 zl = PPC_FP2U(PPC_FMULS(16777215.0f, D9_F(d, 0x38)));
    s32 k;
    u32 a;

    HSD_CObjGetViewingMtx(cobj, (f32(*)[4])(void*)view);
    v[2].v = 0.0f;
    v[0].v = 0.0f;
    v[1].v = D9_F(d, 0x3C);
    PSMTXMultVecSR((f32*)(void*)view, (void*)v, (void*)v);
    {
        f32 a0 = v[0].v, a1 = v[1].v, a2 = v[2].v;

        v[0].v = PPC_FADDS(a0, D9_F(pos, 0x0));
        v[1].v = PPC_FADDS(a1, D9_F(pos, 0x4));
        v[2].v = PPC_FADDS(a2, D9_F(pos, 0x8));
    }
    fn_800E588C((void*)v, cobj, (void*)v);
    {
        f32 a1 = v[1].v;

        v[0].v = PPC_FSUBS(v[0].v, D9_F(d, 0x30));
        v[2].v = 0.0f;
        v[1].v = PPC_FSUBS(a1, D9_F(d, 0x34));
    }
    r = PSVECMag((void*)v);
    if (e4d_hidden((u32)x0, (u32)y0, zl)) vis = PPC_FSUBS(vis, 0.1f);
    rh = PPC_FMULS(r, 0.5f);
    for (k = 0, a = 0x2000; k < 4; k++, a += 0x4000) {
        u32 i = (u32)((s32)(a + 2) >> 2);
        f32 fc = PPC_FMULS(rh, e4d_tab(i + 0x1000));
        f32 fs = PPC_FMULS(rh, e4d_tab(i));
        s32 px = (s16)((u32)(s16)x0 + (u32)PPC_FCTIWZ(fc));
        s32 py = (s16)((u32)(s16)y0 + (u32)PPC_FCTIWZ(fs));

        if ((f32)px < D9_F(cobj, 0xC) || (f32)px > D9_F(cobj, 0x10) || (f32)py < D9_F(cobj, 0x14) ||
            (f32)py > D9_F(cobj, 0x18)) {
            vis = PPC_FSUBS(vis, 0.075f);
        } else if (e4d_hidden((u32)px, (u32)py, zl)) {
            vis = PPC_FSUBS(vis, 0.075f);
        }
    }
    for (k = 0, a = 0; k < 8; k++, a += 0x2000) {
        u32 i = (u32)((s32)(a + 2) >> 2);
        f32 fc = PPC_FMULS(r, e4d_tab(i + 0x1000));
        f32 fs = PPC_FMULS(r, e4d_tab(i));
        s32 px = (s16)((u32)(s16)x0 + (u32)PPC_FCTIWZ(fc));
        s32 py = (s16)((u32)(s16)y0 + (u32)PPC_FCTIWZ(fs));

        if ((f32)px < D9_F(cobj, 0xC) || (f32)px > D9_F(cobj, 0x10) || (f32)py < D9_F(cobj, 0x14) ||
            (f32)py > D9_F(cobj, 0x18)) {
            vis = PPC_FSUBS(vis, 0.075f);
        } else if (e4d_hidden((u32)px, (u32)py, zl)) {
            vis = PPC_FSUBS(vis, 0.075f);
        }
    }
    return vis;
}

/* normaliza v (3 floats); con módulo 0, antes suma 1e-5 a la x */
static void e4d_norm(gf32* v) {
    f32 m = PSVECMag((void*)v);
    f32 inv;

    if (0.0f == m) {
        v[0].v = PPC_FADDS(v[0].v, 9.99999974738e-06f);
        m = PSVECMag((void*)v);
    }
    inv = PPC_FDIVS(1.0f, m);
    v[0].v = PPC_FMULS(v[0].v, inv);
    v[1].v = PPC_FMULS(v[1].v, inv);
    v[2].v = PPC_FMULS(v[2].v, inv);
}

/* color +0x38 del elemento con el alfa (byte bajo) escalado por vis · f (fctiwz y stb) → GXSetTevColor(1) */
static void e4d_tevcolor(void* e, f32 vis, f32 f) {
    u32 c = U32AT(e, 0x38);
    s32 a = PPC_FCTIWZ(PPC_FMULS(vis, PPC_FMULS((f32)(c & 0xFF), f)));
    gu32 w;

    w.v = (c & 0xFFFFFF00u) | ((u32)a & 0xFF);
    GXSetTevColor(1, *(GXColor*)(void*)&w);
}

/* dibujo del destello (pasada 2): fuente según los flags de los datos d (+0x24 posición o JObj), proyección, cara a la
 * cámara, visibilidad, y la cadena de elementos de +0x10 (del último al primero) a lo largo de la recta fuente → centro
 * de la pantalla. Si no hay ningún flag de fuente, el asm usa la pila sin iniciar: el port usa (0, 0, 0).
 * (-Warray-bounds: falso positivo de GCC con DP() que puede ser NULL, como en T5.32) */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Warray-bounds"
void fn_800E4D50(void* gobj, int pass) {
    u32 dr = U32AT(gobj, 0x2C); /* el asm lo lee antes de mirar la pasada */
    u8* d;
    gf32 p[3];
    gf32 dir[3];
    gf32 tl[3];
    gf32 q[2];
    u8* cobj;
    u32 f, node, e;
    f32 vis, cx, cy, num, den, f27, f28, dot;

    if ((u32)pass != 2) return;
    d = DP(u8, dr);
    if (S32AT_D9(d, 0x4) == 0) return;
    if (U32AT(d, 0x0) & 0x10000) return;
    if (!(D9_S16(&lbl_802233A8, 0x2E) & 1)) return;
    if (fn_8004F460(0) != 0) return;
    p[0].v = p[1].v = p[2].v = 0.0f;
    f = U32AT(d, 0x0);
    if (f & 0x20000) {
        p[0].v = D9_F(d, 0x24);
        p[1].v = D9_F(d, 0x28);
        p[2].v = D9_F(d, 0x2C);
    } else if (f & 0x40000) {
        p[0].v = D9_F(d, 0x24);
        p[1].v = D9_F(d, 0x28);
        p[2].v = D9_F(d, 0x2C);
    } else if (f & 0x80000) {
        u8* j = DP(u8, U32AT(d, 0x24));

        p[0].v = D9_F(j, 0xC);
        p[1].v = D9_F(j, 0x1C);
        p[2].v = D9_F(j, 0x2C);
    }
    cobj = (u8*)fn_8001D71C(0);
    fn_800E588C(d + 0x30, cobj, (void*)p);
    if (D9_F(d, 0x30) < D9_F(cobj, 0xC)) return;
    if (D9_F(d, 0x30) > D9_F(cobj, 0x10)) return;
    if (D9_F(d, 0x34) < D9_F(cobj, 0x14)) return;
    if (D9_F(d, 0x34) > D9_F(cobj, 0x18)) return;
    {
        u8* ey = DP(u8, U32AT(cobj, 0x24));
        u8* in = DP(u8, U32AT(cobj, 0x28));

        dir[0].v = PPC_FSUBS(D9_F(ey, 0xC), D9_F(in, 0xC));
        tl[0].v = PPC_FSUBS(D9_F(ey, 0xC), p[0].v);
        dir[1].v = PPC_FSUBS(D9_F(ey, 0x10), D9_F(in, 0x10));
        tl[1].v = PPC_FSUBS(D9_F(ey, 0x10), p[1].v);
        dir[2].v = PPC_FSUBS(D9_F(ey, 0x14), D9_F(in, 0x14));
        tl[2].v = PPC_FSUBS(D9_F(ey, 0x14), p[2].v);
    }
    e4d_norm(dir);
    e4d_norm(tl);
    dot = PPC_FMADDS(dir[2].v, tl[2].v, PPC_FMADDS(dir[0].v, tl[0].v, PPC_FMULS(dir[1].v, tl[1].v)));
    if (dot < 0.0f) return;
    vis = fn_800E494C(d, (void*)p, cobj);
    if (vis <= 0.0f) return; /* cror lt|eq + beq: con NaN sigue */
    cx = PPC_FMULS(PPC_FADDS(D9_F(cobj, 0xC), D9_F(cobj, 0x10)), 0.5f);
    cy = PPC_FMULS(PPC_FADDS(D9_F(cobj, 0x14), D9_F(cobj, 0x18)), 0.5f);
    {
        s32 ix = PPC_FCTIWZ(PPC_FSUBS(D9_F(d, 0x30), cx));
        s32 iy = PPC_FCTIWZ(PPC_FSUBS(D9_F(d, 0x34), cy));
        f32 ax, ay;

        ix = (ix ^ (ix >> 31)) - (ix >> 31);
        iy = (iy ^ (iy >> 31)) - (iy >> 31);
        ax = (f32)ix;
        ay = (f32)iy;
        if (PPC_FMULS(0.75f, ax) > ay) {
            num = ax;
            den = PPC_FSUBS(cx, PPC_FADDS(30.0f, D9_F(cobj, 0xC)));
        } else {
            num = ay;
            den = PPC_FSUBS(cy, PPC_FADDS(30.0f, D9_F(cobj, 0x14)));
        }
    }
    if (D9_F(d, 0x30) < PPC_FADDS(30.0f, D9_F(cobj, 0xC)) || D9_F(d, 0x30) > PPC_FSUBS(D9_F(cobj, 0x10), 30.0f) ||
        D9_F(d, 0x34) < PPC_FADDS(30.0f, D9_F(cobj, 0x14)) || D9_F(d, 0x34) > PPC_FSUBS(D9_F(cobj, 0x18), 30.0f)) {
        f28 = PPC_FSUBS(1.0f, PPC_FDIVS(PPC_FSUBS(num, den), 30.0f));
    } else {
        f28 = PPC_FDIVS(num, den);
    }
    {
        f32 t = PPC_FSUBS(1.0f, PPC_FDIVS(num, PPC_FADDS(30.0f, den)));

        f27 = (t < 0.4f) ? 0.4f : t; /* fcmpo + bge: con NaN se queda t */
    }
    dir[0].v = cx;
    dir[1].v = cy;
    dir[2].v = 0.0f;
    tl[0].v = D9_F(d, 0x30);
    tl[1].v = D9_F(d, 0x34);
    tl[2].v = 0.0f;
    fn_801101E0((void*)dir, (void*)dir, (void*)tl, 2.0f);
    fn_800E4794();
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xD, 1);
    GXSetVtxAttrFmt(0, 9, 0, 3, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    node = U32AT(d, 0x10);
    e = U32AT(DP(u8, node), 0x0);
    fn_801101E0((void*)q, (void*)dir, (void*)tl, D9_F(DP(u8, e), 0x34));
    GXLoadTexObj(DP(u8, e) + 0x10, 0);
    GXSetTevOrder(0, 0, 0, 4);
    e4d_tevcolor(DP(u8, e), vis, f27);
    fn_800E43A8(DP(u8, e), (void*)q, MATH_atan2(PPC_FSUBS(D9_F(d, 0x34), cy), PPC_FSUBS(D9_F(d, 0x30), cx)));
    /* el resto de la cadena (+0x8 = anterior) hasta el centinela (dueño 1) */
    for (node = U32AT(DP(u8, node), 0x8); (e = U32AT(DP(u8, node), 0x0)) != 1; node = U32AT(DP(u8, node), 0x8)) {
        fn_801101E0((void*)q, (void*)dir, (void*)tl, D9_F(DP(u8, e), 0x34));
        GXLoadTexObj(DP(u8, e) + 0x10, 0);
        GXSetTevOrder(0, 0, 0, 4);
        e4d_tevcolor(DP(u8, e), vis, f28);
        fn_800E4634(DP(u8, e), (void*)q);
    }
    HSD_StateInvalidate(-1);
}
#pragma GCC diagnostic pop
#undef D9_CFG
#undef D9_F
#undef D9_S16
#undef S32AT_D9
/* RKO (15/10/26 22:44) — T5.66 (extra): la tabla de luces lbl_802431D0 (fn_800E156C la pone a cero): +0x0 cuántas (s32),
 * +0x4 + 2·i el banco (s16, 15 entradas) y +0x24 + 0xC·i la posición (3 floats), desde el asm. Las alcanza el modo
 * híbrido (code_80133afc.c: fn_80134xxx, casillas de luz); firmas de allí. Los índices i no se comprueban en
 * fn_800E143C (como el asm): direcciones en u32. */
void fn_800E143C(s32 i);
void fn_800E14F0(s32 i, s32 bank);
void fn_800E151C(s32 i, void* pos);
void fn_800E1560(s32 n);

/* quita la entrada i: n = n - 1 (solo con 0 ≤ n ≤ 15) y baja las siguientes (hasta el n nuevo, releído en cada vuelta);
 * la última queda a 0 */
void fn_800E143C(s32 i) {
    extern const gf32 lbl_80279F50; /* 0.0 */
    u32 t = GADDR(lbl_802431D0);
    s32 n = DP(gs32, t)->v;
    s32 k;

    if (n < 0 || n > 0xF) return;
    DP(gs32, t)->v = n - 1;
    for (k = i; k < DP(gs32, t)->v; k++) {
        u32 s = t + 0x24 + (u32)(k + 1) * 0xC;
        u32 d = t + 0x24 + (u32)k * 0xC;

        DP(gs16, t + 4 + ((u32)k << 1))->v = DP(gs16, t + 6 + ((u32)k << 1))->v;
        DP(gf32, d)->v = DP(gf32, s)->v;
        DP(gf32, d + 4)->v = DP(gf32, s + 4)->v;
        DP(gf32, d + 8)->v = DP(gf32, s + 8)->v;
    }
    DP(gs16, t + 4 + ((u32)k << 1))->v = 0;
    {
        u32 d = t + 0x24 + (u32)k * 0xC;
        f32 z = lbl_80279F50.v;

        DP(gf32, d)->v = z;
        DP(gf32, d + 4)->v = z;
        DP(gf32, d + 8)->v = z;
    }
}

/* banco de la entrada i (0-15) */
void fn_800E14F0(s32 i, s32 bank) {
    if (i < 0 || i > 0xF) return;
    DP(gs16, GADDR(lbl_802431D0) + 4 + ((u32)i << 1))->v = (s16)bank;
}

/* posición de la entrada i (0-15) */
void fn_800E151C(s32 i, void* pos) {
    u32 d;

    if (i < 0 || i > 0xF) return;
    d = GADDR(lbl_802431D0) + 0x24 + (u32)i * 0xC;
    DP(gf32, d)->v = ((gf32*)pos)[0].v;
    DP(gf32, d + 4)->v = ((gf32*)pos)[1].v;
    DP(gf32, d + 8)->v = ((gf32*)pos)[2].v;
}

/* número de entradas */
void fn_800E1560(s32 n) {
    DP(gs32, GADDR(lbl_802431D0))->v = n;
}
/* RKO (15/10/26 20:38) — T5.66 (restosB, bloque para empalmar en code_800d9434.c antes del #endif final): fn_800E3DC8,
 * desde el asm. La usa fn_80119C0C (code_80115dbc.c, tipos 7/8 del efecto de fn_8011AAB8) para el punto base de sus
 * partículas; como stub no escribía su salida y el disparo leía la pila sin iniciar. Hermana de fn_800E3E58 con una matriz
 * en vez de un vector base: out = traslación de m (+0xC/+0x1C/+0x2C, leídas antes de escribir) + v girado ang en y (tabla
 * de senos, índice (ang + 2) >> 2 con signo): x' = v0·cos + v2·sin, y' = v1, z' = v0·(-sin) + v2·cos (fmadds); escribe
 * out[0] y out[1] antes de releer v y la tabla, como el asm. */
void fn_800E3DC8(void* out, void* m, s32 ang, void* v);

void fn_800E3DC8(void* out, void* m, s32 ang, void* v) {
    s32 k = (s32)((u32)ang + 2) >> 2;
    u32 si = ((u32)k << 2) & 0xFFFC;
    u32 ci = ((u32)(k + 0x1000) << 2) & 0xFFFC;
    u32 tb = lbl_8027703C.v;
    f32 mx = ((gf32*)((u8*)m + 0xC))->v, my = ((gf32*)((u8*)m + 0x1C))->v, mz = ((gf32*)((u8*)m + 0x2C))->v;
    f32 s, c;

    s = DP(gf32, tb + si)->v;
    c = DP(gf32, tb + ci)->v;
    ((gf32*)out)[0].v = PPC_FADDS(mx, PPC_FMADDS(((gf32*)v)[0].v, c, PPC_FMULS(((gf32*)v)[2].v, s)));
    ((gf32*)out)[1].v = PPC_FADDS(my, ((gf32*)v)[1].v);
    tb = lbl_8027703C.v;
    s = DP(gf32, tb + si)->v;
    c = DP(gf32, tb + ci)->v;
    ((gf32*)out)[2].v = PPC_FADDS(mz, PPC_FMADDS(((gf32*)v)[0].v, -s, PPC_FMULS(((gf32*)v)[2].v, c)));
}

/* RKO (16/10/26 18:44) — T5.68 (escenarios; bloque para empalmar en code_800d9434.c antes del #endif final): fn_800E3F50(a, b, k,
 * lim, cl), que alcanza el tipo 1 de fn_8012DD5C (code_80129894.c), desde el asm: acerca cada componente de a a la de b.
 * x = fn_800E413C((b − a)·k, −cl, cl) (fmuls con frA = b − a); si |x| < lim y |b − a| > lim, a + lim con x > 0 y a − lim
 * con x < 0 (nada con 0 o NaN); si no, a + x (fcmpo: las comparaciones con NaN no se cumplen). */
extern const gf32 lbl_80279FA8;   /* 0.0 */
f32 fn_800E413C(f32 x, f32 lo, f32 hi);
void fn_800E3F50(void* ap, void* bp, f32 k, f32 lim, f32 cl);

void fn_800E3F50(void* ap, void* bp, f32 k, f32 lim, f32 cl) {
    gf32* a = (gf32*)ap;
    gf32* b = (gf32*)bp;
    f32 ncl = -cl;
    s32 i;

    for (i = 0; i < 3; i++) {
        f32 d = PPC_FSUBS(b[i].v, a[i].v);
        f32 x = fn_800E413C(PPC_FMULS(d, k), ncl, cl);

        if (fabsf(x) < lim && fabsf(d) > lim) {
            if (x > lbl_80279FA8.v) a[i].v = PPC_FADDS(a[i].v, lim);
            if (x < lbl_80279FA8.v) a[i].v = PPC_FSUBS(a[i].v, lim);
        } else {
            a[i].v = PPC_FADDS(a[i].v, x);
        }
    }
}

/* RKO (16/10/26 19:11) — T5.68 (escenarios; bloque para empalmar en code_800d9434.c antes del #endif final, tras fn_800E3F50):
 * fn_800E38A4(cobj, q, out, k, ang), que alcanza el dibujo fn_8012D320 (code_80129894.c), desde el asm: las 4 esquinas q
 * escaladas por k, giradas ang en z y luego cabeceo a = atan2(dy, |dxz|) en x y guiñada b = atan2(dx, −dz) en y, con d =
 * ojo (cobj+0x24) − interés (cobj+0x28) en +0xC..+0x14; |dxz| es el sqrtf en línea de MSL (frsqrte y 3 pasos de Newton
 * en doble; sin raíz si la suma no es > 0). sin/cos/atan2 en doble y frsp; giros con fmuls/fmsubs/fmadds. */
extern const gf64 lbl_80279FC0;   /* 0.5 */
extern const gf64 lbl_80279FC8;   /* 3.0 */
f64 msl_sin(f64 x);   /* RKO (22/10/26 11:12) — T5.73: la libm de MSL (port/src/os/msl_math.c), no la del host */
f64 msl_cos(f64 x);
/* RKO (22/10/26 07:13) — T5.72 (efectos, 2.ª pasada): el atan2 de MSL bit a bit (port/src/os/msl_math.c, trabajo
 * «herramientas») en vez del de la libm del host, aquí y en fn_800E3B48; desde T5.73, también sin y cos */
f64 msl_atan2(f64 y, f64 x);
void fn_800E38A4(void* cobj, void* q, void* out, void* k, f32 ang);

/* fmul en doble con el NaN de frA y fnmsub sin cambiar el signo de un NaN (como PPC_FNMSUBS) */
static f64 e38_dmul(f64 a, f64 c) { return ppcfp_nan2(a * c, a, c); }
static f64 e38_fnmsub(f64 a, f64 c, f64 b) {
    f64 r = PPC_FMSUB(a, c, b);

    return isnan(r) ? r : -r;
}

static f32 e38_sqrtf(f32 x) {
    if (x > lbl_80279FA8.v) {
        f64 r = PPC_FRSQRTE(x);
        f64 t;
        int i;

        for (i = 0; i < 3; i++) {
            t = e38_dmul(r, r);
            r = e38_dmul(lbl_80279FC0.v, r);
            t = e38_fnmsub(x, t, lbl_80279FC8.v);
            r = e38_dmul(r, t);
        }
        return PPC_FRSP(e38_dmul(x, r));
    }
    return x;
}

void fn_800E38A4(void* cobj, void* qp, void* outp, void* kp, f32 ang) {
    u8* c = (u8*)cobj;
    u8* it = DP(u8, ((gu32*)(c + 0x28))->v);
    u8* ey = DP(u8, ((gu32*)(c + 0x24))->v);
    gf32* q = (gf32*)qp;
    gf32* o = (gf32*)outp;
    gf32* k = (gf32*)kp;
    f32 dx = PPC_FSUBS(((gf32*)(ey + 0xC))->v, ((gf32*)(it + 0xC))->v);
    f32 dz = PPC_FSUBS(((gf32*)(ey + 0x14))->v, ((gf32*)(it + 0x14))->v);
    f32 dy = PPC_FSUBS(((gf32*)(ey + 0x10))->v, ((gf32*)(it + 0x10))->v);
    f32 s = PPC_FADDS(PPC_FMULS(dx, dx), PPC_FMULS(dz, dz));
    f32 pa, pb, sa, ca, sb, cb, sc, cc;
    s32 i;

    s = e38_sqrtf(s);
    pa = PPC_FRSP(msl_atan2(dy, s));
    pb = PPC_FRSP(msl_atan2(dx, -dz));
    sa = PPC_FRSP(msl_sin(pa));
    ca = PPC_FRSP(msl_cos(pa));
    sb = PPC_FRSP(msl_sin(pb));
    cb = PPC_FRSP(msl_cos(pb));
    sc = PPC_FRSP(msl_sin(ang));
    cc = PPC_FRSP(msl_cos(ang));
    for (i = 0; i < 4; i++) {
        f32 x = PPC_FMULS(q[3 * i + 0].v, k[0].v);
        f32 y = PPC_FMULS(q[3 * i + 1].v, k[1].v);
        f32 z = PPC_FMULS(q[3 * i + 2].v, k[2].v);
        f32 x2 = PPC_FMSUBS(x, cc, PPC_FMULS(y, sc));
        f32 y2 = PPC_FMADDS(x, sc, PPC_FMULS(y, cc));
        f32 y3 = PPC_FMSUBS(y2, ca, PPC_FMULS(z, sa));
        f32 z3 = PPC_FMADDS(y2, sa, PPC_FMULS(z, ca));

        o[3 * i + 0].v = PPC_FMSUBS(x2, cb, PPC_FMULS(z3, sb));
        o[3 * i + 1].v = y3;
        o[3 * i + 2].v = PPC_FMADDS(x2, sb, PPC_FMULS(z3, cb));
    }
}

/* RKO (21/10/26 22:53) — T5.72 (efectos): el interpolador de tabla del efecto 4 de 0x4B/08 (fn_800FD1C0 y sus pasos en
 * code_800f7a88.c), desde el asm: fn_800E3684 (reposo), fn_800E3608 (arranque) y fn_800E3440 (paso por frame).
 * Estado (0x2C B): +0x0 (u8) índice de la entrada (en floats) de la tabla, +0x4 escala, +0x8 valor, +0xC valor anterior,
 * +0x10 tabla, +0x14 interpolador de fn_800E3888/fn_800E36AC (0x10 B), +0x24 (u16) vueltas, +0x28 escala alternativa.
 * Tabla: entradas de 3 floats (modo, destino, frames) que se recorren de 3 en 3; un modo (fctiwz) 1 acaba (+0x0 = 0xFF) y
 * uno negativo −n vuelve a la entrada n − 1 hasta n vueltas (−255 vuelve sin contar).
 *  - fn_800E3684(ip, v): +0x0 = 0xFF, valor = escala = v, sin tabla, vueltas 0, +0x28 = 0.0.
 *  - fn_800E3608(ip, k, tab): entrada 0, escala k (releída: stfs + lfs), vueltas 0, +0x28 = 0.0, tabla tab e interpolador
 *    de la entrada 0: de la escala a escala·destino (fmuls, frA = escala) en fctiwz(frames) frames con fctiwz(modo).
 *  - fn_800E3440(ip): valor anterior = valor (copia), un paso de fn_800E36AC y, si el interpolador acabó (bit 0 de
 *    +0x14), la entrada siguiente (+3): modo 1 → 0xFF y 0; modo < 0 → vueltas + 1 (salvo −255), si llegan a |modo|, 0xFF y
 *    0; si no, entrada (|modo| − 1)·3 con destino escala·destino; modo ≥ 0 → del valor actual a escala·destino; pero si
 *    +0x28 ≠ 0.0 (fcmpu) y el modo de la entrada siguiente (+0xC) es 1.0, a destino·+0x28 (frA = destino) y un paso más
 *    de fn_800E36AC. Devuelve 1 salvo al acabar. Las entradas se leen en tabla + ((índice << 2) & 0x3FC). */
extern const gf32 lbl_80279FAC; /* 1.0f */
s32 fn_800E3440(void* ip);
void fn_800E3608(void* ip, f32 k, void* tab);
void fn_800E3684(void* ip, f32 v);

#define ITF(p, o) (((gf32*)((u8*)(p) + (o)))->v)
#define ITH(p, o) (((gu16*)((u8*)(p) + (o)))->v)
#define ITB(p, o) (*((u8*)(p) + (o)))

/* entrada de la tabla para el índice b (u8) */
static gf32* it_entry(u32 tab, u32 b) {
    return DP(gf32, tab + ((b << 2) & 0x3FC));
}

void fn_800E3684(void* ip, f32 v) {
    ITB(ip, 0x0) = 0xFF;
    ITF(ip, 0x4) = v;
    ITF(ip, 0x8) = v;
    U32AT(ip, 0x10) = 0;
    ITH(ip, 0x24) = 0;
    ITF(ip, 0x28) = lbl_80279FA8.v;
}

void fn_800E3608(void* ip, f32 k, void* tab) {
    gf32* e;
    f32 sc;

    ITB(ip, 0x0) = 0;
    ITF(ip, 0x4) = k;
    ITH(ip, 0x24) = 0;
    ITF(ip, 0x28) = lbl_80279FA8.v;
    U32AT(ip, 0x10) = GADDR(tab);
    e = it_entry(GADDR(tab), ITB(ip, 0x0));
    sc = ITF(ip, 0x4);
    fn_800E3888((u8*)ip + 0x14, PPC_FCTIWZ(e[0].v), sc, PPC_FMULS(sc, e[1].v), PPC_FCTIWZ(e[2].v));
}

s32 fn_800E3440(void* ip) {
    u8* p = (u8*)ip;
    gf32* e;
    u32 b, am;
    s32 m;

    U32AT(p, 0xC) = U32AT(p, 0x8); /* lfs/stfs: copia de los bits */
    fn_800E36AC(p + 0x8, p + 0x14);
    if (!(U32AT(p, 0x14) & 1)) return 1;
    ITB(p, 0x0) = (u8)(ITB(p, 0x0) + 3);
    b = ITB(p, 0x0);
    e = it_entry(U32AT(p, 0x10), b);
    m = PPC_FCTIWZ(e[0].v);
    if (m == 1) {
        ITB(p, 0x0) = 0xFF;
        return 0;
    }
    if (m < 0) {
        if (m != -0xFF) ITH(p, 0x24) = (u16)(ITH(p, 0x24) + 1);
        am = ((u32)m ^ (u32)(m >> 31)) - (u32)(m >> 31); /* srawi/xor/subf */
        if ((s32)ITH(p, 0x24) == (s32)am) {
            ITB(p, 0x0) = 0xFF;
            return 0;
        }
        ITB(p, 0x0) = (u8)((am - 1) * 3);
        e = it_entry(U32AT(p, 0x10), ITB(p, 0x0));
        fn_800E3888(p + 0x14, PPC_FCTIWZ(e[0].v), ITF(p, 0x8), PPC_FMULS(ITF(p, 0x4), e[1].v), PPC_FCTIWZ(e[2].v));
        return 1;
    }
    if (ITF(p, 0x28) != lbl_80279FA8.v && lbl_80279FAC.v == e[3].v) { /* fcmpu: con NaN, distintos */
        fn_800E3888(p + 0x14, m, ITF(p, 0x8), PPC_FMULS(e[1].v, ITF(p, 0x28)), PPC_FCTIWZ(e[2].v));
        fn_800E36AC(p + 0x8, p + 0x14);
        return 1;
    }
    fn_800E3888(p + 0x14, m, ITF(p, 0x8), PPC_FMULS(ITF(p, 0x4), e[1].v), PPC_FCTIWZ(e[2].v));
    return 1;
}
#undef ITF
#undef ITH
#undef ITB

/* RKO (22/10/26 07:13) — T5.72 (efectos, 2.ª pasada): fn_800E3B48(cobj, q, out, k), las esquinas hacia la cámara del
 * efecto 6 de 0x4B/08 (su dibujo fn_800F9A78, code_800f7a88.c), desde el asm: fn_800E38A4 sin el giro en z. Las 4
 * esquinas q escaladas por k (fmuls, frA = la esquina), cabeceo a = atan2(dy, |dxz|) en x y guiñada b = atan2(dx, −dz) en
 * y con d = ojo (cobj+0x24) − interés (cobj+0x28) en +0xC..+0x14; |dxz| con el sqrtf en línea de MSL (e38_sqrtf); atan2
 * de MSL (msl_atan2), sin/cos de MSL (T5.73), en doble y frsp; giros con fmuls/fmsubs/fmadds. Cada esquina se lee entera (q y
 * luego k) antes de escribir la suya en out. */
void fn_800E3B48(void* cobj, void* q, void* out, void* k);

void fn_800E3B48(void* cobj, void* qp, void* outp, void* kp) {
    u8* c = (u8*)cobj;
    u8* it = DP(u8, ((gu32*)(c + 0x28))->v);
    u8* ey = DP(u8, ((gu32*)(c + 0x24))->v);
    gf32* q = (gf32*)qp;
    gf32* o = (gf32*)outp;
    gf32* k = (gf32*)kp;
    f32 dx = PPC_FSUBS(((gf32*)(ey + 0xC))->v, ((gf32*)(it + 0xC))->v);
    f32 dz = PPC_FSUBS(((gf32*)(ey + 0x14))->v, ((gf32*)(it + 0x14))->v);
    f32 dy = PPC_FSUBS(((gf32*)(ey + 0x10))->v, ((gf32*)(it + 0x10))->v);
    f32 s = PPC_FADDS(PPC_FMULS(dx, dx), PPC_FMULS(dz, dz));
    f32 pa, pb, sa, ca, sb, cb;
    s32 i;

    s = e38_sqrtf(s);
    pa = PPC_FRSP(msl_atan2(dy, s));
    pb = PPC_FRSP(msl_atan2(dx, -dz));
    sa = PPC_FRSP(msl_sin(pa));
    ca = PPC_FRSP(msl_cos(pa));
    sb = PPC_FRSP(msl_sin(pb));
    cb = PPC_FRSP(msl_cos(pb));
    for (i = 0; i < 4; i++) {
        f32 q0 = q[3 * i + 0].v;
        f32 q1 = q[3 * i + 1].v;
        f32 q2 = q[3 * i + 2].v;
        f32 x = PPC_FMULS(q0, k[0].v);
        f32 y = PPC_FMULS(q1, k[1].v);
        f32 z = PPC_FMULS(q2, k[2].v);
        f32 y3 = PPC_FMSUBS(y, ca, PPC_FMULS(z, sa));
        f32 z3 = PPC_FMADDS(y, sa, PPC_FMULS(z, ca));

        o[3 * i + 0].v = PPC_FMSUBS(x, cb, PPC_FMULS(z3, sb));
        o[3 * i + 1].v = y3;
        o[3 * i + 2].v = PPC_FMADDS(x, sb, PPC_FMULS(z3, cb));
    }
}

/* RKO (29/10/26 11:13) — T5.77 (P2): el tipo de celda 114 de la ネームエントリー (fn_800D8B98 dibuja y fn_800D8D50 actualiza, tcg_type.c;
 * una llamada por frame), desde el asm de GNT4 (SCON4 no parchea 0x800E08B4-0x800E0AF4; cmpver: iguales en las dos
 * versiones). Reciben la dirección de la local de la celda (TcgCell**, como sus vecinas de tcg_type.c). El estado de
 * cada entrada está en lbl_80277310 (.sbss: puntero a entradas de 0x30 B, índice = +0xEC de la celda): +0x0, +0x8
 * (u16), +0x10, +0x24, +0x28 se pasan a la función de dibujo; +0x4 ocupada; +0xC el modo de dibujo.
 *  - fn_800E08B4: según el modo (+0xC, sin signo) llama a la función de dibujo con la posición de la celda (fctiwz
 *    de +0x3C/+0x40): 1 → fn_800DD7F8, 0x10 → fn_800DD6C4, 4 → fn_800DD49C, 8 → fn_800DD254, 0x20 → fn_800DD000
 *    (argumentos en el orden del asm: los que pasan de 8 van por la pila; prototipos como los de fn_80158710 en
 *    code_80156bfc.c). Otros modos, nada. Las cinco siguen sin C (T5.78): hasta entonces la ネームエントリー no dibuja.
 *  - fn_800E0AB8: si la entrada no está ocupada (+0x4 == 0), +0x10 = lbl_802231E8+0x20 y modo 1. */
extern GPTR(u8) lbl_80277310;         /* .sbss: entradas de 0x30 B de la ネームエントリー */
extern u8 lbl_802231E8[];
void fn_800DD7F8(s32 tex, s32 x, s32 y, s32 a3, s32 a4, s32 w, s32 h, u32 rgba, s32 val, s32 n, s32 z);
void fn_800DD6C4(s32 tex, s32 b, s32 x, s32 y, s32 a3, s32 a4, s32 w, s32 h, u32 rgba, s32 val, s32 n, s32 z);
void fn_800DD49C(s32 tex, s32 x, s32 y, s32 a3, s32 a4, s32 w, s32 h, u32 rgba, s32 val, s32 n, s32 z, s32 k);
void fn_800DD254(s32 tex, s32 x, s32 y, s32 a3, s32 a4, u32 rgba, s32 val, s32 n, s32 f);
void fn_800DD000(s32 tex, s32 b, s32 x, s32 y, s32 a3, s32 a4, u32 rgba, s32 val, s32 n, s32 f);
void fn_800E08B4(TcgCell** pc);
void fn_800E0AB8(TcgCell** pc);

/* RKO (29/10/26 11:41) — T5.77 (P2): fn_800DD7F8 (la llaman fn_800E08B4 en el modo 1 de la ネームエントリー, una vez por frame, y
 * fn_80158710 para los valores de la ランキング), desde el asm de GNT4 (SCON4 no la parchea): número val en cifras de la
 * imagen n de la textura tex, de la última a la primera (do-while: el 0 da una cifra; cifras con signo si val < 0, como
 * el asm). Tamaño de cifra = w% y h% del de la imagen (+0xC/+0x10 de su entrada, s16; división con signo entre 100);
 * con el bit 0 de z se apilan hacia arriba (y −= alto), si no hacia la izquierda (x −= ancho). Cada cifra d con
 * fn_800824EC(tex, x, y, 0, rgba, ancho, alto, (n & 0xFF) << 16 | d << 8 | d). a3 y a4 no se leen. */
void* get_texture_by_id(u16 id);
void fn_800824EC(u16 tex, s16 x, s16 y, s32 rot, u32 rgba, s16 w, s16 h, u32 uv);
/* GCC ve la rama NULL de DP() en la entrada de la imagen (-Warray-bounds): falso positivo, como en chr_phys.c */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Warray-bounds"

void fn_800DD7F8(s32 tex, s32 x, s32 y, s32 a3, s32 a4, s32 w, s32 h, u32 rgba, s32 val, s32 n, s32 z) {
    u8* t = (u8*)get_texture_by_id((u16)tex);
    u32 e = U32AT(t, (u32)n * 4u + 4u);
    s32 dx = (s32)((u32)w * (u32)(s32)(s16)U32AT(DP(u8, e), 0xC)) / 100;
    s32 dy = (s32)((u32)h * (u32)(s32)(s16)U32AT(DP(u8, e), 0x10)) / 100;
    s32 sx, sy;
    u32 hi = ((u32)n & 0xFF) << 16;

    (void)a3;
    (void)a4;
    if (z & 1) {
        sy = dy;
        sx = 0;
    } else {
        sx = dx;
        sy = 0;
    }
    do {
        s32 d = val - (val / 10) * 10;

        fn_800824EC((u16)tex, (s16)x, (s16)y, 0, rgba, (s16)dx, (s16)dy,
                    hi | (((u32)d << 8) & 0xFF00u) | ((u32)d & 0xFFu));
        x = (s32)((u32)x - (u32)sx);
        y = (s32)((u32)y - (u32)sy);
        val /= 10;
    } while (val != 0);
}

/* RKO (29/10/26 11:46) — T5.77 (P2): fn_800DD6C4 (fn_800E08B4 en el modo 0x10 de la ネームエントリー: 828 llamadas en
 * modo_1p_superv con el híbrido), desde el asm: como fn_800DD7F8, con la capa b y fn_800D9BD8 en lugar de fn_800824EC;
 * aquí los argumentos de la pila son rgba, val, n y z. a3 y a4 no se leen. Sin ella, el modo híbrido le pasaba mal los 4
 * argumentos de pila (su puente desde C solo lleva 2) y el montón se desviaba en la ネームエントリー. */
void fn_800D9BD8(s32 id, u32 layer, s32 x, s32 y, u32 rgba, s32 w, s32 h, u32 uv);

void fn_800DD6C4(s32 tex, s32 b, s32 x, s32 y, s32 a3, s32 a4, s32 w, s32 h, u32 rgba, s32 val, s32 n, s32 z) {
    u8* t = (u8*)get_texture_by_id((u16)tex);
    u32 e = U32AT(t, (u32)n * 4u + 4u);
    s32 dx = (s32)((u32)w * (u32)(s32)(s16)U32AT(DP(u8, e), 0xC)) / 100;
    s32 dy = (s32)((u32)h * (u32)(s32)(s16)U32AT(DP(u8, e), 0x10)) / 100;
    s32 sx, sy;
    u32 hi = ((u32)n & 0xFF) << 16;

    (void)a3;
    (void)a4;
    if (z & 1) {
        sy = dy;
        sx = 0;
    } else {
        sx = dx;
        sy = 0;
    }
    do {
        s32 d = val - (val / 10) * 10;

        fn_800D9BD8((u16)tex, (u32)b, (s16)x, (s16)y, rgba, (s16)dx, (s16)dy,
                    hi | (((u32)d << 8) & 0xFF00u) | ((u32)d & 0xFFu));
        x = (s32)((u32)x - (u32)sx);
        y = (s32)((u32)y - (u32)sy);
        val /= 10;
    } while (val != 0);
}

#pragma GCC diagnostic pop

#define NE_ENT(c) DP(u8, GV(lbl_80277310) + (u32)(c)->unkEC * 0x30u)

void fn_800E08B4(TcgCell** pc) {
    TcgCell* c = *pc;
    u8* e = NE_ENT(c);
    u32 m = U32AT(e, 0xC);

    if (m == 1) {
        fn_800DD7F8(U32AT(e, 0x0), PPC_FCTIWZ(c->unk3C), PPC_FCTIWZ(c->unk40), U32AT(e, 0x24), U32AT(e, 0x28),
                    c->unk98, c->unk9C, (u32)c->unkC0, U32AT(e, 0x10), ((gu16*)(e + 0x8))->v, 0);
    } else if (m == 0x10) {
        fn_800DD6C4(U32AT(e, 0x0), U32AT(c, 0x8), PPC_FCTIWZ(c->unk3C), PPC_FCTIWZ(c->unk40), U32AT(e, 0x24),
                    U32AT(e, 0x28), c->unk98, c->unk9C, (u32)c->unkC0, U32AT(e, 0x10), ((gu16*)(e + 0x8))->v, 0);
    } else if (m == 4) {
        fn_800DD49C(U32AT(e, 0x0), PPC_FCTIWZ(c->unk3C), PPC_FCTIWZ(c->unk40), U32AT(e, 0x24), U32AT(e, 0x28),
                    c->unk98, c->unk9C, (u32)c->unkC0, U32AT(e, 0x10), ((gu16*)(e + 0x8))->v, 0, c->unkEC);
    } else if (m == 8) {
        fn_800DD254(U32AT(e, 0x0), PPC_FCTIWZ(c->unk3C), PPC_FCTIWZ(c->unk40), U32AT(e, 0x24), U32AT(e, 0x28),
                    (u32)c->unkC0, U32AT(e, 0x10), ((gu16*)(e + 0x8))->v, 0x800);
    } else if (m == 0x20) {
        fn_800DD000(U32AT(e, 0x0), U32AT(c, 0x8), PPC_FCTIWZ(c->unk3C), PPC_FCTIWZ(c->unk40), U32AT(e, 0x24),
                    U32AT(e, 0x28), (u32)c->unkC0, U32AT(e, 0x10), ((gu16*)(e + 0x8))->v, 0x800);
    }
}

void fn_800E0AB8(TcgCell** pc) {
    TcgCell* c = *pc;
    u8* e = NE_ENT(c);

    if (U32AT(e, 0x4) != 0) return;
    U32AT(e, 0x10) = U32AT(lbl_802231E8, 0x20);
    U32AT(e, 0xC) = 1;
}
#undef NE_ENT

/* RKO (29/10/26 17:06) — T5.78 (P1): los números de las celdas de la ランキング y de la ネームエントリー (fn_800E08B4 modos 0x20, 8 y
 * 4; fn_80158710 de code_80156bfc.c para los valores del detalle de la ランキング), desde el asm de GNT4 (cmpver: iguales en las dos
 * versiones). Un tiempo val en frames (60 por segundo) se dibuja como MM SS CC de derecha a izquierda, dos cifras por grupo y la
 * menos significativa primero: CC = centésimas ((val % 60) · 100 / 60) o, con el bit 0x1000 de f (solo fn_800DD000), los frames
 * (val % 60); SS = (val % 3600) / 60; MM = val / 3600 (todo sin signo, como los mulhwu del asm). Cada cifra d va con
 * uv = (n & 0xFF) << 16 | d << 8 | d, de ancho w y alto h (s16); entre cifras, (x, y) −= el paso (w, 0) o, con el bit 0
 * de f, (0, h). Los bits 0x400, 0x200 y 0x100 de f quitan CC, SS y MM; tras CC y SS se deja otro paso de hueco (el de los
 * dos puntos) si está el bit 0x800. fn_800DD254 dibuja con fn_800824EC y fn_800DD000 con fn_800D9BD8 en la capa b. */
static void dd_par_824ec(s32 tex, s32* px, s32* py, s32 w, s32 h, u32 rgba, u32 v, u32 hi, s32 sx, s32 sy) {
    s32 i;

    for (i = 2; i != 0; i--) {
        u32 d = v - (v / 10u) * 10u;

        fn_800824EC((u16)tex, (s16)*px, (s16)*py, 0, rgba, (s16)w, (s16)h, hi | ((d << 8) & 0xFF00u) | (d & 0xFFu));
        *px = (s32)((u32)*px - (u32)sx);
        *py = (s32)((u32)*py - (u32)sy);
        v /= 10u;
    }
}

static void dd_par_9bd8(s32 tex, u32 b, s32* px, s32* py, s32 w, s32 h, u32 rgba, u32 v, u32 hi, s32 sx, s32 sy) {
    s32 i;

    for (i = 2; i != 0; i--) {
        u32 d = v - (v / 10u) * 10u;

        fn_800D9BD8((u16)tex, b, (s16)*px, (s16)*py, rgba, (s16)w, (s16)h, hi | ((d << 8) & 0xFF00u) | (d & 0xFFu));
        *px = (s32)((u32)*px - (u32)sx);
        *py = (s32)((u32)*py - (u32)sy);
        v /= 10u;
    }
}

/* hueco tras un grupo: un paso más con el bit 0x800 de f (el asm resta 2·paso o paso) */
static void dd_hueco(s32 f, s32* px, s32* py, s32 sx, s32 sy) {
    if (f & 0x800) {
        *px = (s32)((u32)*px - ((u32)sx + (u32)sx));
        *py = (s32)((u32)*py - ((u32)sy + (u32)sy));
    } else {
        *px = (s32)((u32)*px - (u32)sx);
        *py = (s32)((u32)*py - (u32)sy);
    }
}

void fn_800DD254(s32 tex, s32 x, s32 y, s32 w, s32 h, u32 rgba, s32 val, s32 n, s32 f) {
    u32 v = (u32)val;
    u32 mm = v / 3600u;                                  /* r31 */
    u32 ss = (v - mm * 3600u) / 60u;                     /* r17 */
    u32 cc = ((v - (v / 60u) * 60u) * 100u) / 60u;       /* r4 */
    u32 hi = ((u32)n & 0xFFu) << 16;
    s32 sx, sy;

    if (f & 1) {
        sy = h;
        sx = 0;
    } else {
        sx = w;
        sy = 0;
    }
    if (!(f & 0x400)) {
        dd_par_824ec(tex, &x, &y, w, h, rgba, cc, hi, sx, sy);
        dd_hueco(f, &x, &y, sx, sy);
    }
    if (!(f & 0x200)) {
        dd_par_824ec(tex, &x, &y, w, h, rgba, ss, hi, sx, sy);
        dd_hueco(f, &x, &y, sx, sy);
    }
    if (!(f & 0x100)) {
        dd_par_824ec(tex, &x, &y, w, h, rgba, mm, hi, sx, sy);
    }
}

void fn_800DD000(s32 tex, s32 b, s32 x, s32 y, s32 w, s32 h, u32 rgba, s32 val, s32 n, s32 f) {
    u32 v = (u32)val;
    u32 mm = v / 3600u;                                  /* r31 */
    u32 ss = (v - mm * 3600u) / 60u;                     /* r16 */
    u32 cc = v - (v / 60u) * 60u;                        /* r4: frames */
    u32 hi = ((u32)n & 0xFFu) << 16;
    s32 sx, sy;

    if (!(f & 0x1000)) {
        cc = (cc * 100u) / 60u;                          /* centésimas */
    }
    if (f & 1) {
        sy = h;
        sx = 0;
    } else {
        sx = w;
        sy = 0;
    }
    if (!(f & 0x400)) {
        dd_par_9bd8(tex, (u32)b, &x, &y, w, h, rgba, cc, hi, sx, sy);
        dd_hueco(f, &x, &y, sx, sy);
    }
    if (!(f & 0x200)) {
        dd_par_9bd8(tex, (u32)b, &x, &y, w, h, rgba, ss, hi, sx, sy);
        dd_hueco(f, &x, &y, sx, sy);
    }
    if (!(f & 0x100)) {
        dd_par_9bd8(tex, (u32)b, &x, &y, w, h, rgba, mm, hi, sx, sy);
    }
}

/* RKO (29/10/26 17:06) — T5.78 (P1): fn_800DD49C (fn_80158710 con k = 2 para los valores con decimales de la ランキング;
 * fn_800E08B4 en el modo 4 de la ネームエントリー), desde el asm: número val con k decimales, en cifras de la imagen n de la
 * textura tex (fn_800824EC), como fn_800DD7F8 (tamaño de cifra = w% y h% del de la imagen, división con signo entre 100; paso
 * hacia la izquierda o, con el bit 0 de z, hacia arriba). p = 10^k (el bucle del asm, desenrollado de 8 en 8, multiplica en
 * 32 bits: desde k = 32 es 0, y aquí se para ahí con el mismo resultado). Primero la parte entera val / p (divw; con signo)
 * desde (x, y) hacia atrás, al menos una cifra; después las k cifras de val − (val / p) · p desde (x, y) + paso · (k + 1)
 * hacia atrás (el hueco de (x, y) + paso es el del punto, que dibuja el llamador). Con k = 0 el segundo bucle del asm da 2^32
 * vueltas (subic. sobre k): igual aquí; el juego no lo pide así. a3 y a4 no se leen. */
/* -Warray-bounds en la entrada de la imagen: falso positivo (rama NULL de DP), como en fn_800DD7F8 */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Warray-bounds"
void fn_800DD49C(s32 tex, s32 x, s32 y, s32 a3, s32 a4, s32 w, s32 h, u32 rgba, s32 val, s32 n, s32 z, s32 k) {
    u32 p = 1;                                           /* r18 */
    u32 i;
    s32 q;                                               /* r19 */
    u8* t;
    u32 e;
    s32 dx, dy, sx, sy, cx, cy;
    u32 hi, kk;

    (void)a3;
    (void)a4;
    for (i = 0; i < (u32)k; i++) {
        p *= 10u;
        if (p == 0) break;                               /* 10^32 ≡ 0 (mod 2^32): no cambia más */
    }
    q = PPC_DIVW(val, (s32)p);
    t = (u8*)get_texture_by_id((u16)tex);
    e = U32AT(t, (u32)n * 4u + 4u);
    dx = (s32)((u32)w * (u32)(s32)(s16)U32AT(DP(u8, e), 0xC)) / 100;   /* r31 */
    dy = (s32)((u32)h * (u32)(s32)(s16)U32AT(DP(u8, e), 0x10)) / 100;  /* r30 */
    if (z & 1) {
        sy = dy;
        sx = 0;
    } else {
        sx = dx;
        sy = 0;
    }
    hi = ((u32)n & 0xFFu) << 16;
    cx = x;
    cy = y;
    do {
        s32 d = q - (q / 10) * 10;

        fn_800824EC((u16)tex, (s16)cx, (s16)cy, 0, rgba, (s16)dx, (s16)dy,
                    hi | (((u32)d << 8) & 0xFF00u) | ((u32)d & 0xFFu));
        cx = (s32)((u32)cx - (u32)sx);
        cy = (s32)((u32)cy - (u32)sy);
        q /= 10;
    } while (q != 0);
    q = (s32)((u32)val - (u32)PPC_DIVW(val, (s32)p) * p);
    cx = (s32)((u32)x + (u32)sx + (u32)sx * (u32)k);
    cy = (s32)((u32)y + (u32)sy + (u32)sy * (u32)k);
    kk = (u32)k;
    do {
        s32 d = q - (q / 10) * 10;

        fn_800824EC((u16)tex, (s16)cx, (s16)cy, 0, rgba, (s16)dx, (s16)dy,
                    hi | (((u32)d << 8) & 0xFF00u) | ((u32)d & 0xFFu));
        cx = (s32)((u32)cx - (u32)sx);
        cy = (s32)((u32)cy - (u32)sy);
        q /= 10;
    } while (--kk != 0);
}
#pragma GCC diagnostic pop
/* RKO (29/10/26 17:10) — T5.78 (P1): dos tipos de celda del Kumite de SCON4 (tcg_type.c: fn_800D8B98 los dibuja cada frame), desde el asm
 * de GNT4 (cmpver: mismo código; fn_800DDA34 lee el texto lbl_80279E48, que SCON4 cambia: «レベル» → «Level », y se lee de la RAM
 * de consola).
 *  - fn_800DDA34 (tipo 128): recorte x de +14 a +320 sobre la celda (y 0-480), el fondo (textura 0x8A, 0x140 × 0x50, uv
 *    0x50000) desplazado 160 − unk98, el texto «レベル» y el número unkEC + 1 (print_text_to_screen de 64 × 64, blanco; el
 *    número en +72 si cabe en una cifra —(u32)(unkEC + 1) < 10— y en +40 si no), quita el recorte y dibuja el marco (0x1C ×
 *    0x5E, uv 0x40000) con el giro fctiwz(unk64).
 *  - fn_800DDFA0 (tipo 127): con unkEC = 0, el rótulo (fn_800D9B54, 0x52 × 0x1E en la capa unk8, uv 0) a −144 y el número
 *    fn_800D681C(10) + 1 con fn_800DD7F8 (imagen 1); si no, el rótulo con uv 0x20000 a +30 y el valor +0x1B0 del bloque del
 *    jugador unkF0 de GameCfg (0x2BC B por jugador; imagen 3). Las sumas y restas de floats, con el orden de frA del asm. */
extern const gf32 lbl_80279E38;   /* 14.0 */
extern const gf32 lbl_80279E3C;   /* 320.0 */
extern const gf32 lbl_80279E40;   /* 144.0 */
extern const gf32 lbl_80279E44;   /* 32.0 */
extern char lbl_80279E48[];       /* .sdata2: "レベル" (SG4JDA: "Level ") */
extern const gf32 lbl_80279E50;   /* 72.0 */
extern char lbl_80279E54[];       /* .sdata2: "%d" */
extern const gf32 lbl_80279E58;   /* 40.0 */
extern const gf32 lbl_80279E70;   /* 15.0 */
extern const gf32 lbl_80279E80;   /* 30.0 */
void fn_800828E8(s16 x0, s16 x1, s16 y0, s16 y1);                         /* code_8007f7e0.c: recorte */
void print_text_to_screen(s32 x, s32 y, s32 w, s32 h, u32 rgba, char* fmt, ...); /* code_80042de8.c */
s16 fn_800D681C(int i);                                                    /* seq_scene.c */
void fn_800DDA34(TcgCell** pc);
void fn_800DDFA0(TcgCell** pc);

void fn_800DDA34(TcgCell** pc) {
    TcgCell* c = *pc;
    s32 n = c->unkEC;                                    /* r29 */
    s32 dx = (s32)(0xA0u - (u32)c->unk98);               /* r31 */

    fn_800828E8((s16)PPC_FCTIWZ(PPC_FADDS(lbl_80279E38.v, c->unk3C)), (s16)PPC_FCTIWZ(PPC_FADDS(lbl_80279E3C.v, c->unk3C)),
                0, 0x1E0);
    fn_800824EC(0x8A, (s16)PPC_FCTIWZ(PPC_FADDS(c->unk3C, (f32)dx)), (s16)PPC_FCTIWZ(c->unk40), 0, (u32)c->unkC0, 0x140,
                0x50, 0x50000);
    print_text_to_screen(PPC_FCTIWZ(PPC_FADDS(PPC_FSUBS(c->unk3C, lbl_80279E40.v), (f32)dx)),
                         PPC_FCTIWZ(PPC_FSUBS(c->unk40, lbl_80279E44.v)), 0x40, 0x40, 0xFFFFFFFFu, lbl_80279E48);
    if ((u32)(n + 1) < 10u) {
        print_text_to_screen(PPC_FCTIWZ(PPC_FADDS(PPC_FADDS(lbl_80279E50.v, c->unk3C), (f32)dx)),
                             PPC_FCTIWZ(PPC_FSUBS(c->unk40, lbl_80279E44.v)), 0x40, 0x40, 0xFFFFFFFFu, lbl_80279E54, n + 1);
    } else {
        print_text_to_screen(PPC_FCTIWZ(PPC_FADDS(PPC_FADDS(lbl_80279E58.v, c->unk3C), (f32)dx)),
                             PPC_FCTIWZ(PPC_FSUBS(c->unk40, lbl_80279E44.v)), 0x40, 0x40, 0xFFFFFFFFu, lbl_80279E54, n + 1);
    }
    fn_800828E8(0, 0x280, 0, 0x1E0);
    fn_800824EC(0x8A, (s16)PPC_FCTIWZ(c->unk3C), (s16)PPC_FCTIWZ(c->unk40), PPC_FCTIWZ(c->unk64), (u32)c->unkC0, 0x1C, 0x5E,
                0x40000);
}

void fn_800DDFA0(TcgCell** pc) {
    TcgCell* c = *pc;
    s32 k = c->unkF0;                                    /* r31 */

    if (c->unkEC == 0) {
        k = fn_800D681C(10);
        fn_800D9B54(0x8A, (u32)c->unk8, PPC_FCTIWZ(PPC_FSUBS(c->unk3C, lbl_80279E40.v)), PPC_FCTIWZ(c->unk40),
                    (u32)c->unkC0, 0x52, 0x1E, 0);
        fn_800DD7F8(0x8A, PPC_FCTIWZ(c->unk3C), PPC_FCTIWZ(PPC_FADDS(lbl_80279E70.v, c->unk40)), 0x18, 0x1E, c->unk98,
                    c->unk9C, (u32)c->unkC0, k + 1, 1, 0);
    } else {
        fn_800D9B54(0x8A, (u32)c->unk8, PPC_FCTIWZ(PPC_FADDS(lbl_80279E80.v, c->unk3C)), PPC_FCTIWZ(c->unk40),
                    (u32)c->unkC0, 0x52, 0x1E, 0x20000);
        fn_800DD7F8(0x8A, PPC_FCTIWZ(c->unk3C), PPC_FCTIWZ(PPC_FADDS(lbl_80279E70.v, c->unk40)), 0x18, 0x1E, c->unk98,
                    c->unk9C, (u32)c->unkC0, DP(gs32, GADDR(&lbl_802261D8) + (u32)k * 0x2BCu + 0x1B0u)->v, 3, 0);
    }
}
/* RKO (29/10/26 17:14) — T5.78 (P1): el 61/04 de la VM (seq8.c) prepara y lanza «celdas especiales» del guion de un menú con un búfer de
 * 0x578 B de la pila del llamador (n = 1 en el juego), desde el asm de GNT4 (cmpver: iguales en las dos versiones).
 *  - fn_800D9F68(p, buf, n): con n ≤ 10, para cada i rellena un registro de 0x70 B de buf desde el bloque p del guion (+0x8 →
 *    +0x0 flags; celda k = (u8)(p+0xC) + i en +0x4; +0x10 → textura (byte alto) en +0x5, imagen ((v >> 16) & 0xFF) en +0x6 y
 *    byte bajo en +0x8; +0x14…+0x2C → +0xC…+0x24; los 4 floats +0x30…+0x3C → +0x28…+0x34; +0x40 → +0x58 y, con su bit 0x1000,
 *    las 8 uv de +0x44 → +0x38; el resto a 0). Con el bit 0x10000 de los flags, +0x18 += +0x10 y el ángulo +0x30 gira 180
 *    (y se le resta 360 si llega a 360; con NaN no). Después la celda k de get_lpCTD() pasa a ser del tipo especial p+0x0, con
 *    unkEC = p+0x4 + i y el bit 0x20 de unk20.
 *  - fn_800D9C5C(buf, n): para cada registro, según el tipo de su celda (unk14 − 100, sin signo, ≤ 23; tabla de salto
 *    jumptable_80211424) reinicia la ranura unkEC del tipo (las funciones de code_800cf300.c, con el índice en u8) y copia los
 *    0x70 B del registro a su ranura en el bloque lbl_802772F0 (por pares de palabras, como el asm), en el orden del asm; el
 *    113 copia a lbl_80242848+0x10 tras fn_800D1428 y el 114 llama a fn_800E0AF4 (vacía); los demás tipos, nada.
 * Los registros se releen de buf (y de p) en cada uso, como el asm: los dos pueden solaparse con las celdas. */
extern gu32 lbl_802772F0;          /* .sbss: bloque de las ranuras de los tipos especiales (code_800cf300.c) */
extern u8 lbl_80242848[];          /* .bss: ranura del tipo 113 (+0x10) */
extern const gf32 lbl_80279D70;    /* 180.0 */
extern const gf32 lbl_80279D74;    /* 360.0 */
void* memcpy(void* d, const void* s, GSIZE n);
/* code_800cf300.c: reinicio de la ranura i de cada tipo especial (clrlwi r3, 24 al llamar) */
void fn_800D38C4(u8 i);
void fn_800D25B4(u8 i);
void fn_800D2070(u8 i);
void fn_800D2A50(u8 i);
void fn_800D1FB8(u8 i);
void fn_800D1D8C(u8 i);
void fn_800D2C80(u8 i);
void fn_800D22D4(u8 i);
void fn_800D27AC(u8 i);
void fn_800D1428(void);
void fn_800D3598(u8 i);
void fn_800E0AF4(void);
void fn_800E0C0C(void);
void fn_800D9F68(u32 p, u8* buf, s32 n);
void fn_800D9C5C(u8* buf, s32 n);

#define D9F_F32(b, o) (((gf32*)((u8*)(b) + (o)))->v)

void fn_800D9F68(u32 p, u8* buf, s32 n) {
    _TCGCELLDATA* cd = get_lpCTD();
    u8* s = DP(u8, p);
    s32 i;
    s32 o;

    if (n > 10) {
        n = 10;
    }
    for (i = 0; i < n; i++) {
        memset(buf, 0, 0x70);
        U32AT(buf, 0x0) = U32AT(s, 0x8);
        buf[0x4] = (u8)(U32AT(s, 0xC) + (u32)i);
        buf[0x5] = (u8)(U32AT(s, 0x10) >> 24);
        ((gu16*)(buf + 0x6))->v = (u16)((U32AT(s, 0x10) >> 16) & 0xFF);
        buf[0x8] = (u8)U32AT(s, 0x10);
        for (o = 0; o < 0x1C; o += 4) {           /* +0x14…+0x2C → +0xC…+0x24 */
            U32AT(buf, 0xC + o) = U32AT(s, 0x14 + o);
        }
        for (o = 0; o < 0x10; o += 4) {           /* floats (lfs/stfs: copia de bits) */
            U32AT(buf, 0x28 + o) = U32AT(s, 0x30 + o);
        }
        U32AT(buf, 0x58) = U32AT(s, 0x40);
        if (U32AT(buf, 0x58) & 0x1000) {
            memcpy(buf + 0x38, s + 0x44, 0x20);
        }
        U32AT(buf, 0x60) = 0;
        U32AT(buf, 0x64) = 0;
        ((gu16*)(buf + 0x5C))->v = 0;
        ((gu16*)(buf + 0x5E))->v = 0;
        U32AT(buf, 0x68) = 0;
        U32AT(buf, 0x6C) = 0;
        if (U32AT(buf, 0x0) & 0x10000) {
            U32AT(buf, 0x18) = U32AT(buf, 0x18) + U32AT(buf, 0x10);
            D9F_F32(buf, 0x30) = PPC_FADDS(D9F_F32(buf, 0x30), lbl_80279D70.v);
            if (D9F_F32(buf, 0x30) >= lbl_80279D74.v) {
                D9F_F32(buf, 0x30) = PPC_FSUBS(D9F_F32(buf, 0x30), lbl_80279D74.v);
            }
        }
        U32AT(DP(u8, GADDR(DP(TcgCell, cd->cells)) + (u32)buf[0x4] * 0xF4u), 0x14) = U32AT(s, 0x0);
        U32AT(DP(u8, GADDR(DP(TcgCell, cd->cells)) + (u32)buf[0x4] * 0xF4u), 0xEC) = U32AT(s, 0x4) + (u32)i;
        U32AT(DP(u8, GADDR(DP(TcgCell, cd->cells)) + (u32)buf[0x4] * 0xF4u), 0x20) |= 0x20;
        buf += 0x70;
    }
}
#undef D9F_F32

/* copia de un registro (0x70 B) a la consola en dst, de dos en dos palabras (lwz, lwzu, stw, stwu del asm) */
static void d9c_copia(u32 dst, const u8* src) {
    s32 i;

    for (i = 0; i < 0x70; i += 8) {
        u32 a = U32AT(src, i);
        u32 b = U32AT(src, i + 4);

        DP(gu32, dst + (u32)i)->v = a;
        DP(gu32, dst + (u32)i + 4u)->v = b;
    }
}

void fn_800D9C5C(u8* buf, s32 n) {
    _TCGCELLDATA* cd = get_lpCTD();
    s32 i;

    for (i = 0; i < n; i++) {
        u8* c = DP(u8, GADDR(DP(TcgCell, cd->cells)) + (u32)buf[0x4] * 0xF4u);
        u32 e = U32AT(c, 0xEC);

        switch (U32AT(c, 0x14) - 100u) {
        case 0:   /* 100 */
            d9c_copia(lbl_802772F0.v + e * 0x90u + 0x38u, buf);
            fn_800D38C4((u8)e);
            break;
        case 1:   /* 101 */
            fn_800D25B4((u8)e);
            d9c_copia(lbl_802772F0.v + e * 0x90u + 0xD88u, buf);
            break;
        case 2:   /* 102 */
            fn_800D2070((u8)e);
            d9c_copia(lbl_802772F0.v + e * 0x78u + 0x144Cu, buf);
            break;
        case 3:   /* 103 */
            fn_800D2A50((u8)e);
            d9c_copia(lbl_802772F0.v + e * 0x8Cu + 0x710u, buf);
            break;
        case 5:   /* 105 */
            fn_800D1FB8((u8)e);
            d9c_copia(lbl_802772F0.v + e * 0x78u + 0x19ECu, buf);
            break;
        case 9:   /* 109 */
            d9c_copia(lbl_802772F0.v + e * 0x90u + 0x38u, buf);
            fn_800D1D8C((u8)e);
            break;
        case 10:  /* 110 */
            d9c_copia(lbl_802772F0.v + e * 0x90u + 0x38u, buf);
            fn_800D2C80((u8)e);
            break;
        case 11:  /* 111 */
            d9c_copia(lbl_802772F0.v + e * 0x90u + 0xD88u, buf);
            fn_800D22D4((u8)e);
            break;
        case 12:  /* 112 */
            fn_800D27AC((u8)e);
            d9c_copia(lbl_802772F0.v + e * 0x8Cu + 0x710u, buf);
            break;
        case 13:  /* 113 */
            fn_800D1428();
            d9c_copia(GADDR(lbl_80242848) + 0x10u, buf);  /* el asm no resta 4 a la base +0xC: copia en +0x10 */
            break;
        case 14:  /* 114 */
            fn_800E0AF4();
            break;
        case 23:  /* 123 */
            fn_800D3598((u8)e);
            break;
        default:
            break;
        }
        buf += 0x70;
    }
}

/* RKO (29/10/26 17:14) — T5.78 (P1): dos funciones vacías del asm (blr): fn_800E0AF4 (tipo especial 114 en fn_800D9C5C) y fn_800E0C0C
 * (actualización del tipo 200 en fn_800D8D50, tcg_type.c) */
void fn_800E0AF4(void) {
}

void fn_800E0C0C(void) {
}
/* RKO (29/10/26 18:17) — T5.78 (P1): tipos de celda especiales que dibuja fn_800D8B98 (tcg_type.c) cada frame, desde el asm de GNT4
 * (cmpver: iguales en las dos versiones). x, y = fctiwz de unk3C/unk40; capa unk8, color unkC0. Las sumas, restas,
 * productos y divisiones de floats, con el orden de frA del asm (PPC_*).
 *  - fn_800DD928 (129): con unk4 ≠ -1, el fondo (textura unk4 >> 24, 0x48 × 0x56, uv 0xA0000) y, si unkEC ≠ 0, la imagen
 *    ((unk4 >> 16) & 0xFF, uv bajo ·0x101) a 0x36 × 0x44; si unkEC = 0, otra (uv 0xB0000) a 0x48 × 0x56.
 *  - fn_800DE140 (118): posición en un círculo de radio 176 (fmadd en doble de cos/sin de MSL) de ángulo
 *    (unk64 + unkEC sin signo) · π/180; con el bit 0x80000 de unk10, un panel (0x102 × 0x56, uv 0x60000) en (+0x96, +0x28); si no,
 *    otro (0x28 × 0x46, uv 0x50000); después la imagen unkF0 (0x35 × 0x2E, uv 0x70000 | unkF0 · 0x101 en el byte bajo).
 *  - fn_800DF52C (121): barra de textura 0x90 de longitud unk98 / 100 · 410: el fondo desplazado a la izquierda, el relleno
 *    (fctiwz de la longitud de ancho; solo si es > 1.0, sin NaN) y el extremo (0xE × 0x48).
 *  - fn_800DFA70 (124): el rótulo unkEC (textura 0x83), recorte desde x, la banda (0x228 × 0x3A, uv 0x10000) y el número
 *    (uv 0x20000 | unkEC · 0x101), y hasta tres iconos (textura 0x85, imagen v − 1 de la lista de palabras que apunta unkA0,
 *    hasta la primera a 0) en x = 0xF0, 0x170, 0x1F0; quita el recorte.
 *  - fn_800DFBE8 (122): tres trozos de la textura 0x82 a (x − 160, y − 8): el centro de ancho fctiwz(310.8), el extremo
 *    derecho y el izquierdo (este con fn_800D9BD8). */
extern const gf64 lbl_80279E88;   /* 176.0 */
extern const gf32 lbl_80279E90;   /* 0.017453292 (π/180) */
extern const gf32 lbl_80279EA0;   /* 100.0 */
extern const gf32 lbl_80279F04;   /* 410.0 */
extern const gf32 lbl_80279E30;   /* 1.0 */
extern const gf32 lbl_80279F0C;   /* 8.0 */
extern const gf32 lbl_80279F10;   /* 160.0 */
extern const gf32 lbl_80279F14;   /* 310.8 */
void fn_800DD928(TcgCell** pc);
void fn_800DE140(TcgCell** pc);
void fn_800DF52C(TcgCell** pc);
void fn_800DFA70(TcgCell** pc);
void fn_800DFBE8(TcgCell** pc);

void fn_800DD928(TcgCell** pc) {
    TcgCell* c = *pc;
    u32 v = (u32)c->unk4;
    u32 e = (u32)c->unkEC;
    u32 tex, g, lo;

    if ((s32)v == -1) return;
    tex = v >> 24;
    g = (v >> 16) & 0xFF;
    lo = v & 0xFFFF;
    fn_800D9BD8((s32)tex, (u32)c->unk8, PPC_FCTIWZ(c->unk3C), PPC_FCTIWZ(c->unk40), (u32)c->unkC0, 0x48, 0x56, 0xA0000);
    if (e != 0) {
        fn_800D9BD8((s32)tex, (u32)c->unk8, PPC_FCTIWZ(c->unk3C), PPC_FCTIWZ(c->unk40), (u32)c->unkC0, 0x36, 0x44,
                    (g << 16) | ((lo << 8) & 0xFF00u) | (lo & 0xFFu));
    } else {
        fn_800D9BD8((s32)tex, (u32)c->unk8, PPC_FCTIWZ(c->unk3C), PPC_FCTIWZ(c->unk40), (u32)c->unkC0, 0x48, 0x56, 0xB0000);
    }
}

void fn_800DE140(TcgCell** pc) {
    TcgCell* c = *pc;
    s32 e = c->unkEC;                                    /* r30 */
    u32 f = (u32)c->unkF0;                               /* r29 */
    s32 x, y;
    u32 uv;

    /* unkEC a float SIN signo (el asm usa 2^52, lbl_80279E98, sin xoris) */
    x = PPC_FCTIWZ(PPC_FMADD(lbl_80279E88.v, msl_cos(PPC_FMULS(lbl_80279E90.v, PPC_FADDS(c->unk64, (f32)(u32)e))), c->unk3C));
    y = PPC_FCTIWZ(PPC_FMADD(lbl_80279E88.v, msl_sin(PPC_FMULS(lbl_80279E90.v, PPC_FADDS(c->unk64, (f32)(u32)e))), c->unk40));
    if (c->unk10 & 0x80000) {
        fn_800D9BD8(0x88, (u32)c->unk8, (s16)(x + 0x96), (s16)(y + 0x28), (u32)c->unkC0, 0x102, 0x56, 0x60000);
    } else {
        fn_800D9BD8(0x88, (u32)c->unk8, (s16)x, (s16)y, (u32)c->unkC0, 0x28, 0x46, 0x50000);
    }
    uv = ((f << 8) & 0xFF00u) | 0x70000u | (f & 0xFFu);
    fn_800D9BD8(0x88, (u32)c->unk8, (s16)x, (s16)y, (u32)c->unkC0, 0x35, 0x2E, uv);
}

void fn_800DF52C(TcgCell** pc) {
    TcgCell* c = *pc;
    f32 len = PPC_FMULS(lbl_80279F04.v, PPC_FDIVS((f32)c->unk98, lbl_80279EA0.v));   /* f31 */

    fn_800D9BD8(0x90, (u32)c->unk8, PPC_FCTIWZ(PPC_FSUBS(c->unk3C, len)), PPC_FCTIWZ(c->unk40), (u32)c->unkC0, 0x26, 0x48,
                0x70000);
    if (len > lbl_80279E30.v) {
        fn_800D9BD8(0x90, (u32)c->unk8, PPC_FCTIWZ(c->unk3C), PPC_FCTIWZ(c->unk40), (u32)c->unkC0, PPC_FCTIWZ(len), 0x48,
                    0x80000);
    }
    fn_800D9BD8(0x90, (u32)c->unk8, PPC_FCTIWZ(c->unk3C), PPC_FCTIWZ(c->unk40), (u32)c->unkC0, 0xE, 0x48, 0x90000);
}

void fn_800DFA70(TcgCell** pc) {
    TcgCell* c = *pc;
    s32 x = PPC_FCTIWZ(c->unk3C);                        /* r27 */
    s32 y = PPC_FCTIWZ(c->unk40);                        /* r26 */
    u32 e = (u32)c->unkEC;
    u32 hi = (e << 8) & 0xFF00u;                         /* r31 */
    u32 p = (u32)c->unkA0;                               /* r28: lista de palabras */
    s32 i, xx;

    fn_800D9BD8(0x83, (u32)c->unk8, (s16)x, (s16)y, (u32)c->unkC0, 0x1A, 0x50, hi | (e & 0xFFu));
    fn_800828E8((s16)x, 0x280, 0, 0x1E0);
    fn_800824EC(0x83, 0x140, (s16)y, 0, (u32)c->unkC0, 0x228, 0x3A, 0x10000);
    fn_800824EC(0x83, 0x68, (s16)y, 0, (u32)c->unkC0, 0x50, 0x20, (hi | 0x20000u) | (e & 0xFFu));
    for (i = 0, xx = 0xF0; i < 3; i++, xx += 0x80, p += 4) {
        u32 w = DP(gu32, p)->v;

        if (w == 0) break;
        w -= 1;
        fn_800824EC(0x85, (s16)xx, (s16)PPC_FCTIWZ(PPC_FSUBS(c->unk40, lbl_80279F0C.v)), 0, (u32)c->unkC0, 0x48, 0x5E,
                    ((w << 8) & 0xFF00u) | 0x40000u | (w & 0xFFu));
    }
    fn_800828E8(0, 0x280, 0, 0x1E0);
}

void fn_800DFBE8(TcgCell** pc) {
    TcgCell* c = *pc;
    s32 w = PPC_FCTIWZ(lbl_80279F14.v);                  /* r31 */
    s32 y = PPC_FCTIWZ(PPC_FSUBS(c->unk40, lbl_80279F0C.v));   /* r28 */
    s32 x = PPC_FCTIWZ(PPC_FSUBS(c->unk3C, lbl_80279F10.v));   /* r29 */

    fn_800D9B54(0x82, (u32)c->unk8, (s16)x, (s16)(y - 0x2E), (u32)c->unkC0, (s16)w, 0x54, 0x70000);
    fn_800D9B54(0x82, (u32)c->unk8, (s16)(x + w), (s16)(y - 0x2E), (u32)c->unkC0, 0x1A, 0x54, 0x80000);
    fn_800D9BD8(0x82, (u32)c->unk8, (s16)x, (s16)(y - 4), (u32)c->unkC0, 0x2E, 0x54, 0x60000);
}
/* RKO (29/10/26 18:18) — T5.78 (P1): print_character_modifiers (125) y print_character_modifiers_2 (126), tipos de celda de fn_800D8B98, desde
 * el asm de GNT4 (cmpver: iguales en las dos versiones): recorte según unkEC (la mitad izquierda o derecha de la pantalla; en
 * la _2, también arriba o abajo: 0 izquierda-arriba, 1 derecha-arriba, 2 izquierda-abajo, el resto —también negativos—
 * derecha-abajo; en la otra, 0 izquierda, 1 derecha, otro valor sin recorte), el marco (textura 0x8E en x + 0x96; 0x12C × 0x3C
 * uv 0x70000 o 0x12E × 0x2C uv 0xB0000) y el texto lbl_80211AA4[unkF0] con "%s" en (x + 0x1C, y − 0xC), 24 × 24. Colores por
 * los bits de unk10: 0x20000 → marco y texto 0x373737·alfa; 0x10000 → marco unkC0 y texto 0xFFFF00·alfa; si no, marco unkC0 y
 * texto blanco·alfa (alfa = byte bajo de unkC0). Al final quita el recorte. */
extern char lbl_80279F08[];       /* .sdata2: "%s" */
extern gu32 lbl_80211AA4[];       /* .data: textos (char*) por unkF0 */
void print_character_modifiers(TcgCell** pc);
void print_character_modifiers_2(TcgCell** pc);

static void pcm_cuerpo(TcgCell* c, s32 x, s32 y, u32 f, s16 w, s16 h, u32 uv) {
    u32 fl = (u32)c->unk10;
    u32 rgba = (u32)c->unkC0;
    u32 a = rgba & 0xFF;                                 /* r29 */
    char* txt = (char*)DP(char, lbl_80211AA4[f].v);

    if (fl & 0x20000) {
        a |= 0x37373700u;
        fn_800824EC(0x8E, (s16)(x + 0x96), (s16)y, 0, a, w, h, uv);
        print_text_to_screen(x + 0x1C, y - 0xC, 0x18, 0x18, a, lbl_80279F08, txt);
    } else if (fl & 0x10000) {
        fn_800824EC(0x8E, (s16)(x + 0x96), (s16)y, 0, rgba, w, h, uv);
        print_text_to_screen(x + 0x1C, y - 0xC, 0x18, 0x18, a | 0xFFFF0000u, lbl_80279F08, txt);
    } else {
        fn_800824EC(0x8E, (s16)(x + 0x96), (s16)y, 0, rgba, w, h, uv);
        print_text_to_screen(x + 0x1C, y - 0xC, 0x18, 0x18, a | 0xFFFFFF00u, lbl_80279F08, txt);
    }
    fn_800828E8(0, 0x280, 0, 0x1E0);
}

void print_character_modifiers(TcgCell** pc) {
    TcgCell* c = *pc;
    s32 x = PPC_FCTIWZ(c->unk3C);                        /* r31 */
    s32 y = PPC_FCTIWZ(c->unk40);                        /* r30 */
    u32 e = (u32)c->unkEC;

    if (e == 0) {
        fn_800828E8(0, 0x140, 0x5E, 0x156);
    } else if (e == 1) {
        fn_800828E8(0x140, 0x280, 0x5E, 0x156);
    }
    pcm_cuerpo(c, x, y, (u32)c->unkF0, 0x12C, 0x3C, 0x70000);
}

void print_character_modifiers_2(TcgCell** pc) {
    TcgCell* c = *pc;
    s32 x = PPC_FCTIWZ(c->unk3C);                        /* r31 */
    s32 y = PPC_FCTIWZ(c->unk40);                        /* r30 */
    s32 e = c->unkEC;

    if (e == 0) {
        fn_800828E8(0, 0x140, 0x4E, 0xC4);
    } else if (e == 1) {
        fn_800828E8(0x140, 0x280, 0x4E, 0xC4);
    } else if (e == 2) {
        fn_800828E8(0, 0x140, 0xF4, 0x16A);
    } else {
        fn_800828E8(0x140, 0x280, 0xF4, 0x16A);
    }
    pcm_cuerpo(c, x, y, (u32)c->unkF0, 0x12E, 0x2C, 0xB0000);
}
/* RKO (29/10/26 18:22) — T5.78 (P1): más tipos de celda de tcg_type.c, desde el asm de GNT4 (cmpver: iguales en las dos versiones).
 *  - fn_800DDCB0 (130): contador de 2 cifras (fn_800DD6C4, imagen 3) entre dos rótulos de la textura 0x8A: con unkEC = 0,
 *    15/20/25 (según el s16 de lbl_802231E8+6: 0, 1, otro) menos el valor +0x1B0 del bloque del jugador unkF0 de GameCfg; si
 *    no, 10 − lbl_802432A8[unkF0][0] (fn_800E33BC); nunca negativo. El rótulo derecho cambia con unkEC (0x80000 o 0x90000).
 *  - fn_800E06F0 (115): imagen de la textura 0x85 escalada a unk98/100 × 72 y unk9C/100 × 90 (nada si una de las escalas es
 *    0.0; con NaN sí dibuja): uv 0x30000 con unkEC = 0; con el bit unkEC − 1 de unkF0 (slw), 0x30000 | unkEC · 0x101 en el
 *    byte bajo; si no, 0xB0000.
 *  - fn_800E0AF8 (200, con la zona extra): la imagen (unk4 >> 16) & 0xFF de la textura unk4 >> 24 en 3D con fn_8007EA0C
 *    (code_8007a850.c, sin C): posición ((pos.x − 320) / 17.5, −(pos.y − 240) / 17.5, pos.z), tamaño = el de la imagen (+0xC,
 *    +0x10 sin signo) / 17.5 (fdiv en doble y frsp), id (u16)(extra+0x0 | 1), color unkC0, uv imagen << 16 | (unk4 · 0x100 &
 *    0xFF00) | byte bajo de unkC, 0, 0x200 y los floats +0x4C, +0x50, +0x54 de la zona extra. ppcdiff no ve los dos vectores
 *    de la pila que recibe el stub (solo que son de la pila): revisados contra el asm. */
extern const gf32 lbl_80279E68;   /* 94.0 */
extern const gf32 lbl_80279E6C;   /* 2.0 */
extern const gf32 lbl_80279E74;   /* 16.0 */
extern const gf32 lbl_80279E78;   /* 4.0 */
extern const gf32 lbl_80279E7C;   /* 6.0 */
extern const gf32 lbl_80279E34;   /* 0.0 */
extern const gf32 lbl_80279F38;   /* 90.0 */
extern const gf32 lbl_80279F3C;   /* 17.5 */
extern const gf32 lbl_80279F40;   /* 240.0 */
extern const gf64 lbl_80279F48;   /* 17.5 */
void fn_8007EA0C(u16 id, void* pos, void* size, u32 rgba, s32 tex, u32 uv, s32 z, s32 fl, f32 a, f32 b, f32 c);
void fn_800DDCB0(TcgCell** pc);
void fn_800E06F0(TcgCell** pc);
void fn_800E0AF8(TcgCell** pc, TcgExtra** pe);

void fn_800DDCB0(TcgCell** pc) {
    TcgCell* c = *pc;
    u32 e = (u32)c->unkEC;
    u32 k = (u32)c->unkF0;
    s32 r;                                               /* r30 */

    if (e == 0) {
        s16 d = ((gs16*)(lbl_802231E8 + 6))->v;
        u32 v = DP(gu32, GADDR(&lbl_802261D8) + k * 0x2BCu + 0x1B0u)->v;

        if (d == 0) {
            r = (s32)(15u - v);
        } else if (d == 1) {
            r = (s32)(20u - v);
        } else {
            r = (s32)(25u - v);
        }
    } else {
        r = (s32)(10u - (u32)fn_800E33BC((s32)k, 0));
    }
    if (r < 0) {
        r = 0;
    }
    fn_800D9B54(0x8A, (u32)c->unk8, PPC_FCTIWZ(PPC_FSUBS(c->unk3C, lbl_80279E68.v)),
                PPC_FCTIWZ(PPC_FADDS(lbl_80279E6C.v, c->unk40)), (u32)c->unkC0, 0x32, 0x1A, 0x70000);
    fn_800DD6C4(0x8A, c->unk8, PPC_FCTIWZ(c->unk3C), PPC_FCTIWZ(PPC_FADDS(lbl_80279E70.v, c->unk40)), 0x18, 0x1E, c->unk98,
                c->unk9C, (u32)c->unkC0, r, 3, 0);
    if (e == 0) {
        fn_800D9B54(0x8A, (u32)c->unk8, PPC_FCTIWZ(PPC_FADDS(lbl_80279E74.v, c->unk3C)),
                    PPC_FCTIWZ(PPC_FADDS(lbl_80279E78.v, c->unk40)), (u32)c->unkC0, 0x1C, 0x1A, 0x80000);
    } else {
        fn_800D9B54(0x8A, (u32)c->unk8, PPC_FCTIWZ(PPC_FADDS(lbl_80279E74.v, c->unk3C)),
                    PPC_FCTIWZ(PPC_FADDS(lbl_80279E7C.v, c->unk40)), (u32)c->unkC0, 0x1A, 0x16, 0x90000);
    }
}

void fn_800E06F0(TcgCell** pc) {
    TcgCell* c = *pc;
    f32 sx = PPC_FDIVS((f32)c->unk98, lbl_80279EA0.v);
    f32 sy = PPC_FDIVS((f32)c->unk9C, lbl_80279EA0.v);
    u32 e = (u32)c->unkEC;
    u32 f = (u32)c->unkF0;
    u32 uv;

    if (lbl_80279E34.v == sx) return;
    if (lbl_80279E34.v == sy) return;
    if (e == 0) {
        uv = 0x30000;
    } else if (f & PPC_SLW(1, e - 1u)) {
        uv = ((e << 8) & 0xFF00u) | 0x30000u | (e & 0xFFu);
    } else {
        uv = 0xB0000;
    }
    fn_800D9BD8(0x85, (u32)c->unk8, PPC_FCTIWZ(c->unk3C), PPC_FCTIWZ(c->unk40), (u32)c->unkC0,
                PPC_FCTIWZ(PPC_FMULS(lbl_80279E50.v, sx)), PPC_FCTIWZ(PPC_FMULS(lbl_80279F38.v, sy)), uv);
}

#define E0AF8_F(p, o) (((gf32*)((u8*)(p) + (o)))->v)
void fn_800E0AF8(TcgCell** pc, TcgExtra** pe) {
    TcgCell* c = *pc;
    u8* x = (u8*)*pe;                                    /* r31 */
    u32 v = (u32)c->unk4;                                /* r30 */
    u32 tex = v >> 24;                                   /* r29 */
    u32 img = (v >> 16) & 0xFF;                          /* r28 */
    u8* t = (u8*)get_texture_by_id((u16)tex);
    u8* im = DP(u8, U32AT(t, img * 4u + 4u));
    gf32 pos[3];                                         /* r1+0x10 */
    gf32 size[2];                                        /* r1+0x8 */
    u32 uv;

    pos[0].v = PPC_FDIVS(PPC_FSUBS(E0AF8_F(x, 0x4), lbl_80279E3C.v), lbl_80279F3C.v);
    size[0].v = PPC_FRSP((f64)(f32)U32AT(im, 0xC) / lbl_80279F48.v);
    size[1].v = PPC_FRSP((f64)(f32)U32AT(im, 0x10) / lbl_80279F48.v);
    pos[1].v = PPC_FDIVS(-PPC_FSUBS(E0AF8_F(x, 0x8), lbl_80279F40.v), lbl_80279F3C.v);
    pos[2].v = E0AF8_F(x, 0xC);
    uv = ((v << 8) & 0xFF00u) | (img << 16) | ((u32)c->unkC & 0xFFu);
    fn_8007EA0C((u16)(U32AT(x, 0x0) | 1u), (void*)pos, (void*)size, (u32)c->unkC0, (s32)tex, uv, 0, 0x200, E0AF8_F(x, 0x4C),
                E0AF8_F(x, 0x50), E0AF8_F(x, 0x54));
}
#undef E0AF8_F
/* RKO (29/10/26 18:25) — T5.78 (P1): dos barras de tcg_type.c, desde el asm de GNT4 (cmpver: iguales en las dos versiones).
 *  - fn_800E04B4 (119): dos imágenes de la textura 0x88 en (x, y) escaladas a unk98/100 y unk9C/100: el fondo de 150 × 32
 *    (con los bits 1 y 2 de unk10, ancho y alto negativos; uv 0) y la imagen unkEC (120 × 34, uv 0x20000 | unkEC · 0x101 en
 *    el byte bajo). Las dos ramas del asm (ancho < 0 o no) hacen lo mismo.
 *  - fn_800DFCE4 (117): como fn_800DE140, posición en un círculo de radio 128 de ángulo (unk64 + unkEC sin signo) · π/180; con
 *    alguno de los bits 0x160000 de unk10 (si unk98/100 —división entera con signo— es 0, unk10 pasa a 0x10000), una barra
 *    de longitud 21 · unk98/100 (textura 0x82), su extremo, el relleno (fn_800D9434, textura 0x86, ancho 200 · longitud/210,
 *    con las uv de unkA0+0x28) y la tapa (0x24 × 0x42, uv 0x90000); con 0x80000, la versión ancha (0x54 de alto); si no,
 *    solo la tapa. */
extern const gf32 lbl_80279F2C;   /* 150.0 */
extern const gf32 lbl_80279F30;   /* 120.0 */
extern const gf32 lbl_80279F34;   /* 34.0 */
extern const gf64 lbl_80279F18;   /* 128.0 */
extern const gf32 lbl_80279F20;   /* 21.0 */
extern const gf32 lbl_80279F24;   /* 210.0 */
extern const gf32 lbl_80279ECC;   /* 200.0 */
void fn_800E04B4(TcgCell** pc);
void fn_800DFCE4(TcgCell** pc);

void fn_800E04B4(TcgCell** pc) {
    TcgCell* c = *pc;
    f32 sx = PPC_FDIVS((f32)c->unk98, lbl_80279EA0.v);     /* f31 */
    f32 sy = PPC_FDIVS((f32)c->unk9C, lbl_80279EA0.v);     /* f30 */
    u32 fl = (u32)c->unk10;
    u32 e = (u32)c->unkEC;
    f32 w = PPC_FMULS(lbl_80279F2C.v, sx);
    f32 h = PPC_FMULS(lbl_80279E44.v, sy);

    if (fl & 1) {
        w = -w;
    }
    if (fl & 2) {
        h = -h;
    }
    fn_800D9BD8(0x88, (u32)c->unk8, PPC_FCTIWZ(c->unk3C), PPC_FCTIWZ(c->unk40), (u32)c->unkC0, PPC_FCTIWZ(w),
                PPC_FCTIWZ(h), 0);
    fn_800D9BD8(0x88, (u32)c->unk8, PPC_FCTIWZ(c->unk3C), PPC_FCTIWZ(c->unk40), (u32)c->unkC0,
                PPC_FCTIWZ(PPC_FMULS(lbl_80279F30.v, sx)), PPC_FCTIWZ(PPC_FMULS(lbl_80279F34.v, sy)),
                ((e << 8) & 0xFF00u) | 0x20000u | (e & 0xFFu));
}

void fn_800DFCE4(TcgCell** pc) {
    TcgCell* c = *pc;
    u32 e = (u32)c->unkEC;                               /* r26 */
    u32 p = (u32)c->unkA0;                               /* r30 */
    u32 f = (u32)c->unkF0;                               /* r29 */
    s32 x, y, lw;                                        /* r28, r27, r26 */
    f32 fq, len;
    u32 fl, uv;

    x = PPC_FCTIWZ(PPC_FMADD(lbl_80279F18.v, msl_cos(PPC_FMULS(lbl_80279E90.v, PPC_FADDS(c->unk64, (f32)e))), c->unk3C));
    y = PPC_FCTIWZ(PPC_FMADD(lbl_80279F18.v, msl_sin(PPC_FMULS(lbl_80279E90.v, PPC_FADDS(c->unk64, (f32)e))), c->unk40));
    fq = (f32)(c->unk98 / 100);
    fl = (u32)c->unk10;
    uv = ((f << 8) & 0xFF00u) | 0xA0000u | (f & 0xFFu);
    if (fl & 0x160000) {
        if (lbl_80279E34.v == fq) {
            c->unk10 = 0x10000;
        }
        len = PPC_FMULS(lbl_80279F20.v, fq);
        lw = PPC_FCTIWZ(len);
        fn_800D9B54(0x82, (u32)c->unk8, (s16)x, (s16)(y - 0x24), (u32)c->unkC0, (s16)lw, 0x45, 0xA0000);
        fn_800D9B54(0x82, (u32)c->unk8, (s16)(x + lw), (s16)(y - 0x21), (u32)c->unkC0, 0x16, 0x42, 0xB0000);
        fn_800D9434(0x86, (u32)c->unk8, (s16)(x + 0x10), (s16)(y - 0x12), (u32)c->unkC0,
                    PPC_FCTIWZ(PPC_FMULS(lbl_80279ECC.v, PPC_FDIVS(len, lbl_80279F24.v))), 0x2C, 0xC8, 0x2C, uv, 1,
                    DP(void, p + 0x28u));
        fn_800D9BD8(0x82, (u32)c->unk8, (s16)x, (s16)y, (u32)c->unkC0, 0x24, 0x42, 0x90000);
    } else if (fl & 0x80000) {
        len = PPC_FMULS(lbl_80279F20.v, fq);
        lw = PPC_FCTIWZ(len);
        fn_800D9B54(0x82, (u32)c->unk8, (s16)x, (s16)(y - 0x2A), (u32)c->unkC0, (s16)lw, 0x54, 0x70000);
        fn_800D9B54(0x82, (u32)c->unk8, (s16)(x + lw), (s16)(y - 0x2A), (u32)c->unkC0, 0x1A, 0x54, 0x80000);
        fn_800D9434(0x86, (u32)c->unk8, (s16)(x + 0x10), (s16)(y - 0xE), (u32)c->unkC0,
                    PPC_FCTIWZ(PPC_FMULS(lbl_80279ECC.v, PPC_FDIVS(len, lbl_80279F24.v))), 0x2C, 0xC8, 0x2C, uv, 1,
                    DP(void, p + 0x28u));
        fn_800D9BD8(0x82, (u32)c->unk8, (s16)x, (s16)y, (u32)c->unkC0, 0x2E, 0x54, 0x60000);
    } else {
        fn_800D9BD8(0x82, (u32)c->unk8, (s16)x, (s16)y, (u32)c->unkC0, 0x24, 0x42, 0x90000);
    }
}
/* RKO (29/10/26 18:26) — T5.78 (P1): fn_800DA5E8 (la llama fn_800DA1B4, actualizador de celdas de TCG_UpdateCellData), desde el asm de
 * GNT4 (cmpver: igual en las dos versiones): una cantidad de dinero val con sprintf de MSL "%06d" y, desde la primera cifra que
 * no es '0', cada cifra con print_text_to_screen("%d", c − '0') de 24 × 24 cada 16 píxeles; después «両» (lbl_80279E2C) en
 * x + 8. r3 no se lee. */
extern char lbl_80279E20[];       /* .sdata2: "%06d" */
extern char lbl_80279E28[];       /* .sdata2: "%d" */
extern char lbl_80279E2C[];       /* .sdata2: "両" */
int msl_sprintf(char* s, const char* fmt, ...);
void fn_800DA5E8(void* a0, s32 x, s32 y, u32 rgba, s32 val);

void fn_800DA5E8(void* a0, s32 x, s32 y, u32 rgba, s32 val) {
    char buf[0x1C];                                      /* r1+0x8 */
    s32 n = msl_sprintf(buf, lbl_80279E20, val);         /* r31 */
    s32 on = 0;                                          /* r28 */
    s32 i;

    (void)a0;
    for (i = 0; i < n; i++) {
        if (on == 0 && (s32)(s8)buf[i] - 0x30 != 0) {
            on = 1;
        }
        if (on == 1) {
            print_text_to_screen(x, y, 0x18, 0x18, rgba, lbl_80279E28, (s32)(s8)buf[i] - 0x30);
        }
        x += 0x10;
    }
    print_text_to_screen(x + 8, y, 0x18, 0x18, rgba, lbl_80279E2C);
}
/* RKO (29/10/26 18:27) — T5.78 (P1): fn_800E0034 (tipo de celda 116 de fn_800D8B98), desde el asm de GNT4 (cmpver: igual en las dos
 * versiones). Coloca la celda en un círculo de radio unkEC (sin signo, en doble) y ángulo (unk64 + unkF0 sin signo) · π/180
 * alrededor de (unk3C, unk40): x = unk3C − r·cos, y = unk40 − r·sin (fnmsub en doble, e38_fnmsub), y GUARDA la
 * posición entera en unk3C/unk40 (cada frame se mueve). Después dibuja la imagen (unk4 >> 16) & 0xFF de la textura unk4 >> 24
 * escalada a unk98/100 y unk9C/100 × 200: si la imagen es la 5, una sola (uv imagen · 0x10000 | (unk4 · 0x100 & 0xFF00) | byte
 * bajo de unkC); si no, con unk4 & 0xFFFF ≠ 0 antes otra (uv 0x50000 | lbl_80211A38[unk4 & 0xFFFF − 1] · 0x101 en el byte bajo)
 * y la normal; con el bit 0x10000 de unk0, además el marco 0xA0000 (y la imagen normal con solo el alfa de unkC0). Al final,
 * la sombra (260 × escala, uv 0x40000). */
extern const gf32 lbl_80279F28;   /* 260.0 */
extern gu32 lbl_80211A38[];       /* .data: imagen del icono por (unk4 & 0xFFFF) − 1 */
void fn_800E0034(TcgCell** pc);

void fn_800E0034(TcgCell** pc) {
    TcgCell* c = *pc;
    f32 sx = PPC_FDIVS((f32)c->unk98, lbl_80279EA0.v);     /* f31 */
    f32 sy = PPC_FDIVS((f32)c->unk9C, lbl_80279EA0.v);     /* f30 */
    u32 v = (u32)c->unk4;
    u32 tex = v >> 24;                                   /* r28 */
    u32 g = (v >> 16) & 0xFF;                            /* r26 */
    u32 lo = v & 0xFFFF;                                 /* r27 */
    u32 f = (u32)c->unkF0;
    u32 e = (u32)c->unkEC;
    s32 x, y;                                            /* r30, r29 */
    u32 uv1;
    f32 ws, hs;

    x = PPC_FCTIWZ(e38_fnmsub((f64)e, msl_cos(PPC_FMULS(lbl_80279E90.v, PPC_FADDS(c->unk64, (f32)f))), c->unk3C));
    y = PPC_FCTIWZ(e38_fnmsub((f64)e, msl_sin(PPC_FMULS(lbl_80279E90.v, PPC_FADDS(c->unk64, (f32)f))), c->unk40));
    c->unk3C = (f32)x;
    c->unk40 = (f32)y;
    ws = PPC_FMULS(lbl_80279ECC.v, sx);
    hs = PPC_FMULS(lbl_80279ECC.v, sy);
    if ((u32)c->unk0 & 0x10000) {
        uv1 = (g << 16) | ((lo << 8) & 0xFF00u) | ((u32)c->unkC & 0xFFu);
        if (g == 5) {
            fn_800D9BD8((s32)tex, (u32)c->unk8, (s16)x, (s16)y, (u32)c->unkC0 & 0xFFu, PPC_FCTIWZ(ws), PPC_FCTIWZ(hs), uv1);
        } else {
            if (lo != 0) {
                u32 w5 = DP(gu32, GADDR(lbl_80211A38) + lo * 4u - 4u)->v;

                fn_800D9BD8((s32)tex, (u32)c->unk8, (s16)x, (s16)y, (u32)c->unkC0, PPC_FCTIWZ(ws), PPC_FCTIWZ(hs),
                            ((w5 << 8) & 0xFF00u) | 0x50000u | (w5 & 0xFFu));
            }
            uv1 = (g << 16) | ((lo << 8) & 0xFF00u) | ((u32)c->unkC & 0xFFu);
            fn_800D9BD8((s32)tex, (u32)c->unk8, (s16)x, (s16)y, (u32)c->unkC0 & 0xFFu, PPC_FCTIWZ(ws), PPC_FCTIWZ(hs), uv1);
            fn_800D9BD8((s32)tex, (u32)c->unk8, (s16)x, (s16)y, (u32)c->unkC0, PPC_FCTIWZ(ws), PPC_FCTIWZ(hs), 0xA0000);
        }
    } else {
        if (g == 5) {
            uv1 = (g << 16) | ((lo << 8) & 0xFF00u) | ((u32)c->unkC & 0xFFu);
            fn_800D9BD8((s32)tex, (u32)c->unk8, (s16)x, (s16)y, (u32)c->unkC0, PPC_FCTIWZ(ws), PPC_FCTIWZ(hs), uv1);
        } else {
            if (lo != 0) {
                u32 w5 = DP(gu32, GADDR(lbl_80211A38) + lo * 4u - 4u)->v;

                fn_800D9BD8((s32)tex, (u32)c->unk8, (s16)x, (s16)y, (u32)c->unkC0, PPC_FCTIWZ(ws), PPC_FCTIWZ(hs),
                            ((w5 << 8) & 0xFF00u) | 0x50000u | (w5 & 0xFFu));
            }
            uv1 = (g << 16) | ((lo << 8) & 0xFF00u) | ((u32)c->unkC & 0xFFu);
            fn_800D9BD8((s32)tex, (u32)c->unk8, (s16)x, (s16)y, (u32)c->unkC0, PPC_FCTIWZ(ws), PPC_FCTIWZ(hs), uv1);
        }
    }
    fn_800D9BD8((s32)tex, (u32)c->unk8, (s16)x, (s16)y, (u32)c->unkC0, PPC_FCTIWZ(PPC_FMULS(lbl_80279F28.v, sx)),
                PPC_FCTIWZ(PPC_FMULS(lbl_80279F28.v, sy)), 0x40000);
}
/* RKO (29/10/26 18:28) — T5.78 (P1): fn_800E15E8 (tipo 31 de TCG_UpdateCellData, tcg_upd.c: recibe todas las celdas; rot no se lee), desde el
 * asm de GNT4 (cmpver: igual en las dos versiones): toma las celdas unkEC…unkF0 de la lista (en una tabla de la pila de 29
 * entradas), las ordena por su unkEC (con signo; selección con intercambio, como el asm) y dibuja cada una con unk4 ≠ -1 con
 * fn_800D9648 a escala unk98/100, unk9C/100 y su giro unk64: si su unkF0 es -1, solo si tiene el bit 2 (siempre, -1 lo tiene);
 * si no, y además el bit (unk4 & 0xFFFF) (slw) de la palabra lbl_802231E8+0x108+4·unkF0 está puesto, la marca (textura
 * unk4 >> 24, 264 × 200 escalado, uv 0x30000). Más de 29 celdas desbordarían la pila del asm: aquí, GUEST_CRASH. */
extern const gf32 lbl_80279F58;   /* 100.0 */
extern const gf32 lbl_80279F5C;   /* 264.0 */
extern const gf32 lbl_80279F60;   /* 200.0 */
void fn_800E15E8(void* p, void* cells, f32 rot);

void fn_800E15E8(void* p, void* cells, f32 rot) {
    TcgCell* c = (TcgCell*)p;
    s32 a = c->unkEC;
    s32 b = c->unkF0;
    TcgCell* t[0x1D];                                    /* r1+0x8 */
    u32 q = GADDR(cells) + (u32)a * 0xF4u;
    s32 n = 0;                                           /* r28 */
    s32 i, j;

    (void)rot;
    if (a <= b) {
        u32 k = (u32)b + 1u - (u32)a;

        if (k > 0x1Du) GUEST_CRASH();
        for (; k != 0; k--) {
            t[n++] = DP(TcgCell, q);
            q += 0xF4u;
        }
    }
    for (i = 0; i < n - 1; i++) {
        TcgCell* m = t[i];                               /* r9 */

        for (j = i + 1; j < n; j++) {
            if (m->unkEC > t[j]->unkEC) {
                TcgCell* x = t[i];

                t[i] = t[j];
                t[j] = x;
                m = t[i];
            }
        }
    }
    for (i = 0; i < n; i++) {
        TcgCell* e = t[i];
        u32 v = (u32)e->unk4;
        s32 f = e->unkF0;                                /* r27 */
        f32 sx, sy;

        if ((s32)v == -1) continue;
        sx = PPC_FDIVS((f32)e->unk98, lbl_80279F58.v);
        sy = PPC_FDIVS((f32)e->unk9C, lbl_80279F58.v);
        if (f != -1) {
            fn_800D9648((void*)e, sx, sy, e->unk64);
            v = (u32)e->unk4;
            if (DP(gu32, GADDR(lbl_802231E8) + 0x108u + (u32)f * 4u)->v & PPC_SLW(1, v & 0xFFFF)) {
                fn_800D9BD8((s32)(v >> 24), (u32)e->unk8, PPC_FCTIWZ(e->unk3C), PPC_FCTIWZ(e->unk40), (u32)e->unkC0,
                            PPC_FCTIWZ(PPC_FMULS(lbl_80279F5C.v, sx)), PPC_FCTIWZ(PPC_FMULS(lbl_80279F60.v, sy)), 0x30000);
            }
        } else if (f & 2) {
            fn_800D9648((void*)e, sx, sy, e->unk64);
        }
    }
}
/* RKO (29/10/26 18:30) — T5.78 (P1): fn_800DA1B4 (actualizador de celdas de TCG_UpdateCellData: la tienda de premios), desde el asm de GNT4
 * (cmpver: igual en las dos versiones). Recorte de (220 ∓ 194·sx, 212 ∓ 132·sy); recorre la lista de palabras de unkA0 hasta -1
 * (premio k = byte bajo; bit 0x01000000 = ya comprado), una fila cada 37 píxeles desde unk40, y dibuja solo las filas con
 * 28 < y < 340 (sin NaN): color = unkC0 o, si ya está comprado, con RGB − 200 (mínimo 0); el icono (fn_80082364, textura 0x32,
 * 30 × 32, uv = palabra 1 de lbl_8021166C[k]); si no está comprado y el dinero (lbl_802231E8+0x20, sin signo) no llega al precio
 * (palabra 0), el color pasa a (0.75·R, 0.4·R, 0.4·R, A) —el asm usa R en los tres—; el nombre lbl_80211488[k] ("%s", 24 × 24;
 * 22 × 22 si k = 31) y el precio (fn_800DA5E8). La lista se relee en cada uso, como el asm. Al final quita el recorte. */
extern const gf32 lbl_80279DDC;   /* 132.0 */
extern const gf32 lbl_80279DE0;   /* 194.0 */
extern const gf32 lbl_80279DE4;   /* 220.0 */
extern const gf32 lbl_80279DE8;   /* 212.0 */
extern const gf32 lbl_80279DEC;   /* 28.0 */
extern const gf32 lbl_80279DF0;   /* 340.0 */
extern const gf32 lbl_80279DF4;   /* 27.0 */
extern const gf32 lbl_80279DF8;   /* 12.0 */
extern const gf32 lbl_80279DFC;   /* 0.75 */
extern const gf32 lbl_80279E00;   /* 0.4 */
extern const gf32 lbl_80279E04;   /* 18.0 */
extern char lbl_80279E08[];       /* .sdata2: "%s" */
extern const gf32 lbl_80279E0C;   /* 206.0 */
extern gu32 lbl_80211488[];       /* .data: nombres de los premios (char*) */
void fn_80082364(u16 tex, s16 x, s16 y, s32 rot, u32 rgba, s16 w, s16 h, u32 uv);   /* code_80044b80.c */
void fn_800DA1B4(void* p, f32 sx, f32 sy, f32 rot);

void fn_800DA1B4(void* p, f32 sx, f32 sy, f32 rot) {
    TcgCell* c = (TcgCell*)p;
    f32 dy = PPC_FMULS(lbl_80279DDC.v, sy);
    f32 dx = PPC_FMULS(lbl_80279DE0.v, sx);
    u32 l = (u32)c->unkA0;                               /* r28 */
    s32 i = 0;                                           /* r29 */
    u8* cb = (u8*)c + 0xC0;                            /* los 4 bytes de unkC0 */

    (void)rot;
    fn_800828E8((s16)PPC_FCTIWZ(PPC_FSUBS(lbl_80279DE4.v, dx)), (s16)PPC_FCTIWZ(PPC_FADDS(lbl_80279DE4.v, dx)),
                (s16)PPC_FCTIWZ(PPC_FSUBS(lbl_80279DE8.v, dy)), (s16)PPC_FCTIWZ(PPC_FADDS(lbl_80279DE8.v, dy)));
    for (; (s32)DP(gu32, l)->v != -1; l += 4, i += 0x25) {
        u32 w = DP(gu32, l)->v;
        f32 yy = PPC_FADDS(c->unk40, (f32)i);
        u8 col[4];
        u32 rgba, k;

        if (!(yy > lbl_80279DEC.v)) continue;
        if (!(yy < lbl_80279DF0.v)) continue;
        if (w & 0x01000000) {
            s32 r = (s32)cb[0] - 0xC8, g = (s32)cb[1] - 0xC8, b = (s32)cb[2] - 0xC8;

            col[0] = r < 0 ? 0 : (u8)r;
            col[1] = g < 0 ? 0 : (u8)g;
            col[2] = b < 0 ? 0 : (u8)b;
            col[3] = cb[3];
        } else {
            u32 v = (u32)c->unkC0;

            col[0] = (u8)(v >> 24);
            col[1] = (u8)(v >> 16);
            col[2] = (u8)(v >> 8);
            col[3] = (u8)v;
        }
        rgba = ((u32)col[0] << 24) | ((u32)col[1] << 16) | ((u32)col[2] << 8) | col[3];
        fn_80082364(0x32, (s16)PPC_FCTIWZ(PPC_FADDS(lbl_80279DF4.v, c->unk3C)),
                    (s16)PPC_FCTIWZ(PPC_FADDS(lbl_80279DF8.v, PPC_FADDS(c->unk40, (f32)i))), 0, rgba, 0x1E, 0x20,
                    (u32)lbl_8021166C[(DP(gu32, l)->v & 0xFF) * 2 + 1].v);
        w = DP(gu32, l)->v;
        if (!(w & 0x01000000) && U32AT(lbl_802231E8, 0x20) < (u32)lbl_8021166C[(w & 0xFF) * 2].v) {
            u32 r0 = cb[0];

            col[3] = cb[3];
            col[0] = (u8)PPC_FCTIWZ(PPC_FMULS(lbl_80279DFC.v, (f32)r0));
            col[1] = (u8)PPC_FCTIWZ(PPC_FMULS(lbl_80279E00.v, (f32)r0));
            col[2] = (u8)PPC_FCTIWZ(PPC_FMULS(lbl_80279E00.v, (f32)r0));
        }
        rgba = ((u32)col[0] << 24) | ((u32)col[1] << 16) | ((u32)col[2] << 8) | col[3];
        k = DP(gu32, l)->v & 0xFF;
        if (k != 0x1F) {
            print_text_to_screen(PPC_FCTIWZ(PPC_FADDS(lbl_80279E04.v, PPC_FADDS(lbl_80279DF4.v, c->unk3C))),
                                 PPC_FCTIWZ(PPC_FADDS(c->unk40, (f32)i)), 0x18, 0x18, rgba, lbl_80279E08,
                                 DP(char, lbl_80211488[k].v));
        } else {
            print_text_to_screen(PPC_FCTIWZ(PPC_FADDS(lbl_80279E04.v, PPC_FADDS(lbl_80279DF4.v, c->unk3C))),
                                 PPC_FCTIWZ(PPC_FADDS(c->unk40, (f32)i)), 0x16, 0x16, rgba, lbl_80279E08,
                                 DP(char, lbl_80211488[k].v));
        }
        fn_800DA5E8(p, PPC_FCTIWZ(PPC_FADDS(lbl_80279E0C.v, PPC_FADDS(lbl_80279E04.v, PPC_FADDS(lbl_80279DF4.v, c->unk3C)))),
                    PPC_FCTIWZ(PPC_FADDS(c->unk40, (f32)i)), rgba,
                    lbl_8021166C[(DP(gu32, l)->v & 0xFF) * 2].v);
    }
    fn_800828E8(0, 0x280, 0, 0x1E0);
}
/* RKO (29/10/26 18:31) — T5.78 (P1): fn_800E21BC (61/CC de la VM, sin uso en los guiones: sin `case` en seq8.c todavía), desde el asm de
 * GNT4 (cmpver: igual en las dos versiones): reparte n entradas del bloque lbl_80277308 (0x48 B cada una, desde la k) en una
 * elipse de semiejes b y c: ángulo a (grados, float) que baja 360/n por entrada (y sube 360 si queda por debajo de 0.0, sin
 * NaN); por entrada, +0x18 = b · cos y +0x1C = c · sin de la tabla de senos (índice (2 − fctiwz(182.04 · fctiwz(a))) >> 2),
 * +0x20 = 0.0 y +0x24 = el ángulo entero de antes de bajar. */
extern const gf32 lbl_80279F74;   /* 182.04445 (65536 / 360) */
extern const gf32 lbl_80279F78;   /* 0.0 */
extern const gf32 lbl_80279FA4;   /* 360.0 */
void fn_800E21BC(s32 k, s32 a, s32 b, s32 c, s32 n);

void fn_800E21BC(s32 k, s32 a, s32 b, s32 c, s32 n) {
    f32 fb = (f32)b;                                     /* f8 */
    f32 fc = (f32)c;                                     /* f9 */
    f32 fa = (f32)a;                                     /* f7 */
    u32 o = (u32)k * 0x48u;                              /* r6 */
    s32 i;

    for (i = n; i > 0; i--, o += 0x48u) {
        s32 ai = PPC_FCTIWZ(fa);
        u32 e = GV(lbl_80277308) + o;                    /* r9 */
        s32 ang = PPC_FCTIWZ(PPC_FMULS(lbl_80279F74.v, (f32)ai));
        s32 q = (s32)(2u - (u32)ang) >> 2;               /* r7 */
        u32 tab = lbl_8027703C.v;

        fa = PPC_FSUBS(fa, PPC_FDIVS(lbl_80279FA4.v, (f32)n));
        DP(gf32, e + 0x18)->v = PPC_FMULS(fb, DP(gf32, tab + (((u32)(q + 0x1000) << 2) & 0xFFFCu))->v);
        DP(gf32, e + 0x1C)->v = PPC_FMULS(fc, DP(gf32, lbl_8027703C.v + (((u32)q << 2) & 0xFFFCu))->v);
        DP(gf32, e + 0x20)->v = lbl_80279F78.v;
        DP(gf32, e + 0x24)->v = (f32)ai;
        if (fa < lbl_80279F78.v) {
            fa = PPC_FADDS(fa, lbl_80279FA4.v);
        }
    }
}
/* RKO (29/10/26 18:32) — T5.78 (P1): fn_800E1FB4 (61/CD de la VM, sin uso en los guiones; también la llama fn_800E1878, sin C), desde el
 * asm de GNT4 (cmpver: igual en las dos versiones): matriz de la entrada i del bloque lbl_80277318 (0x7C B): +0x48 =
 * traslación (+0x3C, +0x40, +0x44) · Ry(+0x18) · Rx(+0x1C) · Rz(+0x20), ángulos en grados con la tabla de senos (índice
 * (2 − fctiwz(182.04 · ángulo)) >> 2, coseno = +0x1000), con las PSMTX de mtx.c y tres matrices locales (big-endian, como en
 * la pila del asm). */
extern const gf32 lbl_80279FA0;   /* 1.0 */
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void PSMTXTrans(f32* m, f32 x, f32 y, f32 z);
void fn_800E1FB4(s32 i);

/* seno y coseno de la tabla para un ángulo en grados (fmuls, fctiwz, neg + 2, srawi 2, índices & 0x3FFF) */
static void e1fb4_sc(f32 deg, f32* s, f32* c) {
    s32 q = (s32)(2u - (u32)PPC_FCTIWZ(PPC_FMULS(lbl_80279F74.v, deg))) >> 2;

    *s = DP(gf32, lbl_8027703C.v + (((u32)q << 2) & 0xFFFCu))->v;
    *c = DP(gf32, lbl_8027703C.v + (((u32)(q + 0x1000) << 2) & 0xFFFCu))->v;
}

void fn_800E1FB4(s32 i) {
    u32 e = GV(lbl_80277318) + (u32)i * 0x7Cu;           /* r31 */
    f32 ay = DP(gf32, e + 0x18)->v;                      /* f30 */
    f32 ax = DP(gf32, e + 0x1C)->v;                      /* f29 */
    f32 az = DP(gf32, e + 0x20)->v;                      /* f31 */
    f32* m = (f32*)(void*)DP(u8, e + 0x48);
    gf32 ma[12], mb[12], mc[12];                         /* r1+0x68, r1+0x38, r1+0x8 */
    f32 s, c, z = lbl_80279F78.v, one = lbl_80279FA0.v;

    PSMTXIdentity(m);
    PSMTXTrans(m, DP(gf32, e + 0x3C)->v, DP(gf32, e + 0x40)->v, DP(gf32, e + 0x44)->v);
    PSMTXIdentity((f32*)(void*)ma);
    e1fb4_sc(ay, &s, &c);
    ma[0].v = c;  ma[4].v = z;   ma[8].v = s;
    ma[1].v = z;  ma[5].v = one; ma[9].v = z;
    ma[2].v = -s; ma[6].v = z;   ma[10].v = c;
    PSMTXConcat(m, (f32*)(void*)ma, (f32*)(void*)ma);
    PSMTXIdentity((f32*)(void*)mb);
    e1fb4_sc(ax, &s, &c);
    mb[0].v = one; mb[4].v = z;  mb[8].v = z;
    mb[1].v = z;   mb[5].v = c;  mb[9].v = -s;
    mb[2].v = z;   mb[6].v = s;  mb[10].v = c;
    PSMTXConcat((f32*)(void*)ma, (f32*)(void*)mb, (f32*)(void*)mb);
    PSMTXIdentity((f32*)(void*)mc);
    e1fb4_sc(az, &s, &c);
    mc[0].v = c;  mc[4].v = s;  mc[8].v = z;
    mc[1].v = -s; mc[5].v = c;  mc[9].v = z;
    mc[2].v = z;  mc[6].v = z;  mc[10].v = one;
    PSMTXConcat((f32*)(void*)mb, (f32*)(void*)mc, m);
}
/* RKO (29/10/26 18:35) — T5.78 (P1): fn_800E1878 (tipo 30 de TCG_UpdateCellData: un carrusel 3D de celdas), desde el asm de GNT4 (cmpver:
 * igual en las dos versiones). Con el bloque de lbl_80277318: su entrada unk4 recibe el giro rot (+0x20) y la posición de la
 * celda (+0x3C, +0x40) y fn_800E1FB4 le calcula la matriz (+0x48). Las celdas unkEC…unkF0 de la lista: cada una pone en su
 * bloque unkA0 (+0x18, +0x1C, +0x20) el punto 140·(cos, sin) de su ángulo unk64 (tabla de senos, índice (fctiwz(182.04·unk64)
 * + 2) >> 2) y 0; ese punto se transforma con la matriz (fn_80087F84; con el bit 0 de unkA0+0x0, z = −1000) en una tabla de
 * la pila (20 entradas como mucho: más desbordaría la pila del asm; aquí, GUEST_CRASH), que se ordena por z de mayor a menor
 * (intercambio solo si z[i] < z[j], sin NaN) y se dibuja de atrás adelante, en (fctiwz x, fctiwz y), escalada a unk98/100 y
 * unk9C/100 de cada celda: con el bit 0 de unkA0+0x0, el halo (fn_800D9A20, mezcla 0x26, uv 0x10000, 336 × 96 por la escala
 * de la celda padre; color unkC0 o, si es -1, blanco con alfa = 255·(2 − escala x del padre)² sin signo), el fondo (318 × 78,
 * uv 0x202), el icono (232 × 46 en x + 8, uv 0x20000), la imagen y la siguiente (uv con la imagen + 1); si no, el fondo (uv
 * 0x101 con el bit 1, 0 sin él), el icono y la imagen. */
extern const gf32 lbl_80279F70;   /* 140.0 */
extern const gf32 lbl_80279F7C;   /* -1000.0 */
extern const gf32 lbl_80279F80;   /* 255.0 */
extern const gf32 lbl_80279F84;   /* 2.0 */
extern const gf32 lbl_80279F88;   /* 336.0 */
extern const gf32 lbl_80279F8C;   /* 96.0 */
extern const gf32 lbl_80279F90;   /* 318.0 */
extern const gf32 lbl_80279F94;   /* 78.0 */
extern const gf32 lbl_80279F98;   /* 232.0 */
extern const gf32 lbl_80279F9C;   /* 46.0 */
void fn_80087F84(f32* dst, f32* mtx, f32* src);           /* code_80087b48.c */
void fn_800E1878(void* p, void* cells, f32 rot);

void fn_800E1878(void* p, void* cells, f32 rot) {
    TcgCell* c = (TcgCell*)p;                            /* r22 */
    s32 a = c->unkEC;                                    /* r20 */
    s32 b = c->unkF0;                                    /* r24 */
    u32 ent;                                             /* r25 */
    u32 q;
    s32 k, n = 0, i, j;
    TcgCell* tp[20];                                     /* r1+0x1C */
    gf32 tz[20][3];                                      /* r1+0x6C */

    if (GV(lbl_80277318) == 0) return;
    ent = GV(lbl_80277318) + (u32)c->unk4 * 0x7Cu;
    DP(gf32, ent + 0x20)->v = rot;
    DP(gf32, ent + 0x3C)->v = c->unk3C;
    DP(gf32, ent + 0x40)->v = c->unk40;
    fn_800E1FB4(c->unk4);
    q = GADDR(cells) + (u32)a * 0xF4u;
    if (a <= b) {
        u32 m;
        u32 r = q;

        for (m = (u32)b + 1u - (u32)a; m != 0; m--, r += 0xF4u) {
            u8* t = DP(u8, r);
            u32 x = U32AT(t, 0xA0);
            s32 ang = PPC_FCTIWZ(PPC_FMULS(lbl_80279F74.v, ((gf32*)(t + 0x64))->v));

            DP(gf32, x + 0x18)->v = PPC_FMULS(lbl_80279F70.v,
                                             DP(gf32, lbl_8027703C.v + (((u32)(((ang + 2) >> 2) + 0x1000) << 2) & 0xFFFCu))->v);
            ang = PPC_FCTIWZ(PPC_FMULS(lbl_80279F74.v, ((gf32*)(t + 0x64))->v));
            DP(gf32, x + 0x1C)->v = PPC_FMULS(lbl_80279F70.v, DP(gf32, lbl_8027703C.v + (((u32)ang + 2u) & 0xFFFCu))->v);
            DP(gf32, x + 0x20)->v = lbl_80279F78.v;
        }
    }
    for (k = a; k <= b; k++, q += 0xF4u) {
        u32 x = U32AT(DP(u8, q), 0xA0);                  /* r28 */
        gf32 v[3];                                       /* r1+0x10 */

        fn_80087F84((f32*)(void*)v, (f32*)(void*)DP(u8, ent + 0x48), (f32*)(void*)DP(u8, x + 0x18));
        if (DP(gu32, x)->v & 1) {
            v[2].v = lbl_80279F7C.v;
        }
        if (n >= 20) GUEST_CRASH();
        tp[n] = DP(TcgCell, q);
        tz[n][0].v = v[0].v;
        tz[n][1].v = v[1].v;
        tz[n][2].v = v[2].v;
        n++;
    }
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (tz[i][2].v < tz[j][2].v) {
                f32 x0 = tz[i][0].v, y0 = tz[i][1].v, z0 = tz[i][2].v;
                TcgCell* t = tp[i];

                tz[i][0].v = tz[j][0].v;
                tp[i] = tp[j];
                tz[i][1].v = tz[j][1].v;
                tz[i][2].v = tz[j][2].v;
                tz[j][0].v = x0;
                tz[j][1].v = y0;
                tz[j][2].v = z0;
                tp[j] = t;
            }
        }
    }
    for (k = 0; k < n; k++) {
        TcgCell* e = tp[k];                              /* r28 */
        u32 x = (u32)e->unkA0;
        s32 ix = PPC_FCTIWZ(tz[k][0].v);                 /* r25 */
        s32 iy = PPC_FCTIWZ(tz[k][1].v);                 /* r24 */
        f32 sx = PPC_FDIVS((f32)e->unk98, lbl_80279F58.v);   /* f29 */
        f32 sy = PPC_FDIVS((f32)e->unk9C, lbl_80279F58.v);   /* f28 */
        u32 v = (u32)e->unk4;
        s32 tex = (s32)(v >> 24);                        /* r27 */
        u32 g = (v >> 16) & 0xFF;                        /* r26 */
        u32 lo = v & 0xFFFF;                             /* r20 */
        u32 w0 = DP(gu32, x)->v;

        if (w0 & 1) {
            f32 csx = PPC_FDIVS((f32)c->unk98, lbl_80279F58.v);  /* f27 */
            f32 csy = PPC_FDIVS((f32)c->unk9C, lbl_80279F58.v);  /* f26 */
            u32 rgba = (u32)e->unkC0;

            if (rgba + 0x10000u == 0xFFFFu) {
                f32 t = PPC_FSUBS(lbl_80279F84.v, csx);

                rgba = PPC_FP2U(PPC_FMULS(lbl_80279F80.v, PPC_FMULS(t, t))) | 0xFFFFFF00u;
            }
            fn_800D9A20(tex, (u32)e->unk8, (s16)ix, (s16)iy, rgba, PPC_FCTIWZ(PPC_FMULS(lbl_80279F88.v, csx)),
                        PPC_FCTIWZ(PPC_FMULS(lbl_80279F8C.v, csy)), 0x10000, 0x26);
            fn_800D9BD8(tex, (u32)e->unk8, (s16)ix, (s16)iy, (u32)e->unkC0, PPC_FCTIWZ(PPC_FMULS(lbl_80279F90.v, sx)),
                        PPC_FCTIWZ(PPC_FMULS(lbl_80279F94.v, sy)), 0x202);
            sx = PPC_FMULS(lbl_80279F98.v, sx);
            sy = PPC_FMULS(lbl_80279F9C.v, sy);
            fn_800D9BD8(tex, (u32)e->unk8, (s16)(ix + 8), (s16)iy, (u32)e->unkC0, PPC_FCTIWZ(sx), PPC_FCTIWZ(sy), 0x20000);
            fn_800D9BD8(tex, (u32)e->unk8, (s16)(ix + 8), (s16)iy, (u32)e->unkC0, PPC_FCTIWZ(sx), PPC_FCTIWZ(sy),
                        ((lo << 8) & 0xFF00u) | ((g << 16) & 0xFF0000u) | ((u32)e->unkC & 0xFFu));
            fn_800D9BD8(tex, (u32)e->unk8, (s16)(ix + 8), (s16)iy, (u32)e->unkC0, PPC_FCTIWZ(sx), PPC_FCTIWZ(sy),
                        (((g + 1u) << 16) & 0xFF0000u) | ((lo << 8) & 0xFF00u) | ((u32)e->unkC & 0xFFu));
        } else {
            fn_800D9BD8(tex, (u32)e->unk8, (s16)ix, (s16)iy, (u32)e->unkC0, PPC_FCTIWZ(PPC_FMULS(lbl_80279F90.v, sx)),
                        PPC_FCTIWZ(PPC_FMULS(lbl_80279F94.v, sy)), (w0 & 2) ? 0x101u : 0u);
            sx = PPC_FMULS(lbl_80279F98.v, sx);
            sy = PPC_FMULS(lbl_80279F9C.v, sy);
            fn_800D9BD8(tex, (u32)e->unk8, (s16)(ix + 8), (s16)iy, (u32)e->unkC0, PPC_FCTIWZ(sx), PPC_FCTIWZ(sy), 0x20000);
            fn_800D9BD8(tex, (u32)e->unk8, (s16)(ix + 8), (s16)iy, (u32)e->unkC0, PPC_FCTIWZ(sx), PPC_FCTIWZ(sy),
                        ((lo << 8) & 0xFF00u) | ((g << 16) & 0xFF0000u) | ((u32)e->unkC & 0xFFu));
        }
    }
}
/* RKO (29/10/26 18:39) — T5.78 (P1): fn_800DE2D0 (tipo de celda 120 de fn_800D8B98: una fila del detalle de la ランキング), desde el asm de
 * GNT4 (cmpver: igual en las dos versiones), hermana de fn_80158710 (code_80156bfc.c). unkEC = fila, unkF0 = qué tabla (un bit
 * de 0x10000…0x400000; las tablas 2, 5, 4, (0x80000: el par de fn_800D47BC/fn_800D47A4), 3, 6 y 7 de fn_80056558, con el puesto
 * de fn_800D434C y el valor en +0x1C, +0x10 o +0x14), color unkC0. Con unk98/100 = s > 1 la fila se ensancha (x + 434·(s − 1));
 * si no, se desplaza (r21 = fctiwz(438·s) − 0x1B6). Dibuja (textura 0x90) el marco en dos piezas, el retrato o los dos
 * (lbl_80211B24[pj − 1]; solo si la fila cabe en x 0x97-0x209 / y 0x68-0x1BC, con el recorte ajustado), el puesto (uv
 * 0x30000 | puesto · 0x100, sin byte bajo) y el nombre (5 caracteres % 88; el 84 no se dibuja; dos líneas en las tablas 6 y
 * 7) o, con 0x80000, el retrato grande; el valor con su unidad según la tabla (fn_800DD7F8, fn_800DD49C con 2 decimales o
 * fn_800DD254 con 0x800) y, al final, el fondo girado fctiwz(182.04 · unk64), el recorte desde x − 0x1B y el número de fila
 * (solo hasta la 10.ª salvo con 0x80000). Las sumas de floats, con el orden de frA del asm.
 * Registros sin iniciar del asm: sin ninguno de los bits, el asm usa el r22 (registro), r26, r27, r28 (personajes) y r29
 * (puesto) del llamador; aquí empiezan a 0 (el arnés de ppcdiff arranca los no volátiles a 0). El juego no crea celdas de
 * tipo 120 sin uno de esos bits (los pone el guion de la ランキング), como en fn_80158710.
 * RKO (29/10/26 20:28) — T5.78 (R): sin comprobar. En la ランキング de las dos versiones (modo_reglas_ranking y
 * sg4_modo_reglas_ranking) fn_800DE2D0 no se llama nunca (gdb: 0 llamadas; las filas son el tipo 45, fn_80158710): no se ha
 * visto ninguna celda de tipo 120. Lo que valdrían en la consola (build/t578/p5/origen.py, por fn_800D8B98 ←
 * TCG_UpdateCellData): r26 = 0x802233A8 y r27 = 0x802261D8 (constantes de TCG_UpdateCellData), r28/r29 = ancho/alto (s16)
 * de la última imagen dibujada en el bucle (r28, también un contador de 0x8009839C) y r22 = la palabra +0x4 de esa celda
 * & 0xFFFF (o los de TCGSEQ_Task si aún no hay ninguna);
 * con rec = 0, el nombre lee DP(u8, 0) y el port aborta donde la consola leería la RAM baja. */
extern const gf32 lbl_80279EA4;   /* 434.0 */
extern const gf32 lbl_80279EA8;   /* 438.0 */
extern const gf32 lbl_80279EAC;   /* 224.0 */
extern const gf32 lbl_80279EB0;   /* 19.0 */
extern const gf32 lbl_80279EB4;   /* 83.0 */
extern const gf32 lbl_80279EB8;   /* 167.0 */
extern const gf32 lbl_80279EBC;   /* 103.0 */
extern const gf32 lbl_80279EC0;   /* 93.0 */
extern const gf32 lbl_80279EC4;   /* 404.0 */
extern const gf32 lbl_80279EC8;   /* 168.0 */
extern const gf32 lbl_80279ED0;   /* 312.0 */
extern const gf32 lbl_80279ED4;   /* 22.0 */
extern const gf32 lbl_80279ED8;   /* 50.0 */
extern const gf32 lbl_80279EDC;   /* 304.0 */
extern const gf32 lbl_80279EE0;   /* 76.0 */
extern const gf32 lbl_80279EE4;   /* 360.0 */
extern const gf32 lbl_80279EE8;   /* 328.0 */
extern const gf32 lbl_80279EEC;   /* 394.0 */
extern const gf32 lbl_80279EF0;   /* 342.0 */
extern const gf32 lbl_80279EF4;   /* 400.0 */
extern const gf32 lbl_80279EF8;   /* 308.0 */
extern const gf32 lbl_80279EFC;   /* 364.0 */
extern const gf32 lbl_80279F00;   /* 182.04445 */
extern u8 lbl_80211B24[];         /* .data: s16 por personaje (1..): imagen de su retrato */
u8* fn_80056558(s32 idx, s32 k);  /* code_8005633c.c: registro idx de la tabla k */
s32 fn_800D434C(s32 k, s32 idx);  /* stg_obj.c: puesto de la fila */
s32 fn_800D47A4(s32 i);           /* stg_obj.c */
s32 fn_800D47BC(s32 i);           /* stg_obj.c */
void fn_800DE2D0(TcgCell** pc);

/* imagen del retrato de pj: lbl_80211B24[pj − 1] (lhax, índice en u32 como el asm) */
#define DE2_PJ(pj)    (DP(gs16, GADDR(lbl_80211B24) - 2u + (u32)(s32)(pj) * 2u)->v)
/* uv (grupo << 16) | (v & 0xFF) · 0x101 */
#define DE2_UV(g, v)  (((u32)(g) << 16) | (((u32)(v) << 8) & 0xFF00u) | ((u32)(v) & 0xFFu))

void fn_800DE2D0(TcgCell** pc) {
    TcgCell* c = *pc;                                    /* r25 */
    s32 e = c->unkEC;                                    /* r24 */
    u32 f = (u32)c->unkF0;                               /* r23 */
    u32 rgba = (u32)c->unkC0;                            /* r17 */
    s32 val = 0;                                         /* r18 */
    u32 rec = 0;                                         /* r22 */
    s32 pj1 = 0, pj2 = 0;                                /* r28, r26 */
    u32 rec5 = 0;                                        /* r27 */
    s32 rank = 0;                                        /* r29 */
    f32 s = PPC_FDIVS((f32)c->unk98, lbl_80279EA0.v);
    s32 x20, y19, r21, x14, x15, y0, y1, out;
    u32 f80000;
    f32 fr;

    if (s > lbl_80279E30.v) {
        y19 = PPC_FCTIWZ(c->unk40);
        x20 = PPC_FCTIWZ(PPC_FMADDS(lbl_80279EA4.v, PPC_FSUBS(s, lbl_80279E30.v), c->unk3C));
        r21 = 0;
    } else {
        x20 = PPC_FCTIWZ(c->unk3C);
        y19 = PPC_FCTIWZ(c->unk40);
        r21 = PPC_FCTIWZ(PPC_FMULS(lbl_80279EA8.v, s)) - 0x1B6;
    }
    fr = (f32)r21;
    x14 = (s16)x20;
    x15 = x14 - 0x12;
    fn_800828E8((s16)x15, 0x280, 0x68, 0x1BC);
    fn_800824EC(0x90, (s16)PPC_FCTIWZ(PPC_FADDS(PPC_FADDS(lbl_80279EAC.v, c->unk3C), fr)), (s16)PPC_FCTIWZ(c->unk40), 0, rgba,
                0x19A, 0x44, 0x80000);
    fn_800824EC(0x90, (s16)PPC_FCTIWZ(PPC_FADDS(PPC_FADDS(lbl_80279EA4.v, c->unk3C), fr)), (s16)PPC_FCTIWZ(c->unk40), 0, rgba,
                0xE, 0x44, 0x90000);

    if (f & 0x10000) {
        rec = GADDR(fn_80056558(e, 2));
        val = DP(gs32, rec + 0x1C)->v;
        pj1 = DP(gs16, rec + 0x20)->v;
        rank = fn_800D434C(2, e);
    } else if (f & 0x20000) {
        rec = GADDR(fn_80056558(e, 5));
        val = DP(gs32, rec + 0x1C)->v;
        pj1 = DP(gs16, rec + 0x20)->v;
        rank = fn_800D434C(5, e);
    } else if (f & 0x40000) {
        rec = GADDR(fn_80056558(e, 4));
        val = DP(gs32, rec + 0x10)->v;
        pj1 = DP(gs16, rec + 0x20)->v;
        rank = fn_800D434C(4, e);
    } else if (f & 0x80000) {
        pj1 = fn_800D47BC(e + 1);
        val = fn_800D47A4(e + 1);
    } else if (f & 0x100000) {
        rec = GADDR(fn_80056558(e, 3));
        val = DP(gs32, rec + 0x14)->v;
        pj1 = DP(gs16, rec + 0x20)->v;
        rank = fn_800D434C(3, e);
    } else if (f & 0x200000) {
        rec = GADDR(fn_80056558(e, 6));
        pj2 = DP(gs16, rec + 0x22)->v;
        val = DP(gs32, rec + 0x1C)->v;
        rec5 = rec + 5;
        pj1 = DP(gs16, rec + 0x20)->v;
        if (pj2 == 0) pj2 = 1;
        rank = fn_800D434C(6, e);
    } else if (f & 0x400000) {
        rec = GADDR(fn_80056558(e, 7));
        pj2 = DP(gs16, rec + 0x22)->v;
        val = DP(gs32, rec + 0x10)->v;
        rec5 = rec + 5;
        pj1 = DP(gs16, rec + 0x20)->v;
        if (pj2 == 0) pj2 = 1;
        rank = fn_800D434C(7, e);
    }

    /* retratos, solo si la fila cabe en el recorte */
    y0 = PPC_FCTIWZ(PPC_FSUBS(c->unk40, lbl_80279EB0.v));
    y1 = PPC_FCTIWZ(PPC_FADDS(lbl_80279EB0.v, c->unk40));
    out = 0;
    if (x15 > 0x209) out = 1;
    if ((s16)y0 > 0x1BC) out = 1;
    if ((s16)y1 < 0x68) out = 1;
    if (out == 0) {
        s32 xs = 0x97;

        if (x15 > 0x97) xs = (s16)x15;
        if ((s16)xs <= 0x209) {
            if ((s16)y0 < 0x68) y0 = 0x68;
            if ((s16)y1 > 0x1BC) y1 = 0x1BC;
            fn_800828E8((s16)xs, 0x209, (s16)y0, (s16)y1);
            if ((f & 0x200000) || (f & 0x400000)) {
                fn_800824EC(0x90, (s16)PPC_FCTIWZ(PPC_FADDS(lbl_80279EB4.v, c->unk3C)), (s16)PPC_FCTIWZ(c->unk40), 0, rgba,
                            0x7E, 0x26, DE2_UV(0x11, DE2_PJ(pj1)));
                fn_800824EC(0x90, (s16)PPC_FCTIWZ(PPC_FADDS(lbl_80279EB8.v, PPC_FADDS(lbl_80279EBC.v, c->unk3C))),
                            (s16)PPC_FCTIWZ(c->unk40), 0, rgba, 0x7E, 0x26, DE2_UV(0x11, DE2_PJ(pj2)));
            } else {
                fn_800824EC(0x90, (s16)PPC_FCTIWZ(PPC_FADDS(lbl_80279EC0.v, c->unk3C)), (s16)PPC_FCTIWZ(c->unk40), 0, rgba,
                            0x7E, 0x26, DE2_UV(0x11, DE2_PJ(pj1)));
            }
            fn_800828E8((s16)x15, 0x280, 0x68, 0x1BC);
        }
    }

    f80000 = f & 0x80000;                                /* r26 */
    if (f80000 == 0) {
        /* puesto (las dos ramas del asm son iguales) */
        fn_800824EC(0x90, (s16)PPC_FCTIWZ(PPC_FADDS(PPC_FADDS(lbl_80279EC4.v, c->unk3C), fr)), (s16)PPC_FCTIWZ(c->unk40), 0,
                    rgba, 0x40, 0x40, 0x30000u | (((u32)rank << 8) & 0xFF00u));
        /* nombre */
        {
            s32 yy = PPC_FCTIWZ(c->unk40);               /* r28 */
            s32 xx = PPC_FCTIWZ(PPC_FADDS(PPC_FADDS(lbl_80279EC8.v, c->unk3C), fr));   /* r15 */
            s32 i;

            if ((f & 0x200000) || (f & 0x400000)) {
                s32 ya = (s16)yy - 9, yb = (s16)yy + 9;

                xx -= 0x38;
                for (i = 0; i < 5; i++, xx += 0x20) {
                    s8 a = (s8)((s32)(s8)DP(u8, rec + (u32)i)[0] % 88);
                    s8 b = (s8)((s32)(s8)DP(u8, rec5 + (u32)i)[0] % 88);

                    if (a != 0x54) fn_800824EC(0x90, (s16)xx, (s16)ya, 0, rgba, 0x1A, 0x12, DE2_UV(0xA, (u8)a));
                    if (b != 0x54) fn_800824EC(0x90, (s16)xx, (s16)yb, 0, rgba, 0x1A, 0x12, DE2_UV(0xA, (u8)b));
                }
            } else {
                xx -= 0x1A;
                for (i = 0; i < 5; i++, xx += 0x1A) {
                    s8 a = (s8)((s32)(s8)DP(u8, rec + (u32)i)[0] % 88);

                    if (a != 0x54) fn_800824EC(0x90, (s16)xx, (s16)yy, 0, rgba, 0x1A, 0x24, DE2_UV(0xA, (u8)a));
                }
            }
        }
    } else {
        fn_800824EC(0x90, (s16)PPC_FCTIWZ(PPC_FADDS(lbl_80279ECC.v, c->unk3C)), (s16)PPC_FCTIWZ(c->unk40), 0, rgba, 0xA0, 0x24,
                    DE2_UV(0x12, DE2_PJ(pj1)));
    }

    /* valor y unidad */
#define DE2_X(k)     PPC_FCTIWZ(PPC_FADDS(PPC_FADDS((k), c->unk3C), fr))
#define DE2_X2(k, l) PPC_FCTIWZ(PPC_FADDS((l), PPC_FADDS(PPC_FADDS((k), c->unk3C), fr)))
#define DE2_Y        PPC_FCTIWZ(c->unk40)
    if (f & 0x10000) {
        fn_800DD7F8(0x90, DE2_X(lbl_80279ED0.v), DE2_Y, 0xE, 0x1C, 0x64, 0x64, rgba, val, 0xB, 0);
        fn_800824EC(0x90, (s16)DE2_X2(lbl_80279ED0.v, lbl_80279ED4.v), (s16)DE2_Y, 0, rgba, 0x1C, 0x1C, 0xE0000);
        fn_800824EC(0x90, (s16)DE2_X2(lbl_80279ED0.v, lbl_80279ED8.v), (s16)DE2_Y, 0, rgba, 0x1C, 0x1C, 0xE0101);
    } else if (f & 0x20000) {
        fn_800DD7F8(0x90, DE2_X(lbl_80279EDC.v), DE2_Y, 0xE, 0x1C, 0x64, 0x64, rgba, val, 0xB, 0);
        fn_800824EC(0x90, (s16)DE2_X2(lbl_80279EDC.v, lbl_80279ED4.v), (s16)DE2_Y, 0, rgba, 0x1C, 0x1C, 0xF0000);
        fn_800824EC(0x90, (s16)DE2_X2(lbl_80279EDC.v, lbl_80279ED8.v), (s16)DE2_Y, 0, rgba, 0x1C, 0x1C, 0xF0101);
        fn_800824EC(0x90, (s16)DE2_X2(lbl_80279EDC.v, lbl_80279EE0.v), (s16)DE2_Y, 0, rgba, 0x1C, 0x1C, 0xF0202);
    } else if (f & 0x40000) {
        fn_800DD7F8(0x90, DE2_X(lbl_80279EE4.v), DE2_Y, 0xE, 0x1C, 0x64, 0x64, rgba, val, 0xB, 0);
        fn_800824EC(0x90, (s16)DE2_X2(lbl_80279EE4.v, lbl_80279ED4.v), (s16)DE2_Y, 0, rgba, 0x1C, 0x1C, 0xD0000);
    } else if (f80000 != 0) {
        fn_800DD49C(0x90, DE2_X(lbl_80279EE8.v), DE2_Y, 0xE, 0x1C, 0x64, 0x64, rgba, val, 0xB, 0, 2);
        fn_800824EC(0x90, (s16)DE2_X(lbl_80279EEC.v), (s16)DE2_Y, 0, rgba, 0x1C, 0x1C, 0x100000);
        fn_800824EC(0x90, (s16)DE2_X(lbl_80279EF0.v), (s16)DE2_Y, 0, rgba, 0xE, 0x1C, 0xB0A0A);
    } else if (f & 0x100000) {
        fn_800DD254(0x90, DE2_X(lbl_80279EF4.v), DE2_Y, 0xE, 0x1C, rgba, val, 0xB, 0x800);
        fn_800824EC(0x90, (s16)DE2_X(lbl_80279EF8.v), (s16)DE2_Y, 0, rgba, 0x1C, 0x1C, 0xC0000);
        fn_800824EC(0x90, (s16)DE2_X(lbl_80279EFC.v), (s16)DE2_Y, 0, rgba, 0x1C, 0x1C, 0xC0101);
    } else if (f & 0x200000) {
        fn_800DD7F8(0x90, DE2_X(lbl_80279ED0.v), DE2_Y, 0xE, 0x1C, 0x64, 0x64, rgba, val, 0xB, 0);
        fn_800824EC(0x90, (s16)DE2_X2(lbl_80279ED0.v, lbl_80279ED4.v), (s16)DE2_Y, 0, rgba, 0x1C, 0x1C, 0xE0000);
        fn_800824EC(0x90, (s16)DE2_X2(lbl_80279ED0.v, lbl_80279ED8.v), (s16)DE2_Y, 0, rgba, 0x1C, 0x1C, 0xE0101);
    } else if (f & 0x400000) {
        fn_800DD7F8(0x90, DE2_X(lbl_80279EE4.v), DE2_Y, 0xE, 0x1C, 0x64, 0x64, rgba, val, 0xB, 0);
        fn_800824EC(0x90, (s16)DE2_X2(lbl_80279EE4.v, lbl_80279ED4.v), (s16)DE2_Y, 0, rgba, 0x1C, 0x1C, 0xD0000);
    }
#undef DE2_X
#undef DE2_X2
#undef DE2_Y

    /* fondo girado, recorte y número de fila */
    fn_800824EC(0x90, (s16)x20, (s16)y19, PPC_FCTIWZ(PPC_FMULS(lbl_80279F00.v, c->unk64)), 0xFFFFFFFFu, 0x26, 0x44, 0x70000);
    fn_800828E8((s16)(x14 - 0x1B), 0x280, 0x68, 0x1BC);
    if (f80000 != 0 || (u32)(e + 1) <= 0xAu) {
        fn_800824EC(0x90, (s16)x20, (s16)y19, 0, rgba, 0x36, 0x3A, DE2_UV(0, (u32)e));
    }
    fn_800828E8(0, 0x280, 0, 0x1E0);
}
#undef DE2_PJ
#undef DE2_UV
#endif
