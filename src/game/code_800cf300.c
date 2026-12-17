/* RKO (04/10/26 08:54) — T5.53: game/code_800cf300.c (0x800CF300-0x800D40B4, G4NJDA; trozo sin nombre en el hueco entre sound_song.c y stg_obj.c; decomp propio desde el asm de GNT4): sistema de sonido (SOUND_Init, set_sound_mode, update_sound_mode, sound_play_c, get/set_disable_water y vecinas, 91 funciones). SCON4 cambia la primera instrucción de sound_play_c por un blr (inventory.csv: 9421ffe0→4e800020) → MatchingFor(G4NJDA); en el port, if (SCON4()) return; al principio de sound_play_c. En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void AIInit();
void ARAlloc();
void ARInit();
void ARQInit();
void AudioFree();
void AudioInit();
void AudioInitMalloc();
void AudioMalloc();
void C_MTXFrustum();
void C_MTXOrtho();
void C_MTXPerspective();
void F_LoadMalloc();
void GXBegin();
void GXClearVtxDesc();
void GXLoadPosMtxImm();
void GXLoadTexMtxImm();
void GXProject();
void GXSetAlphaCompare();
void GXSetAlphaUpdate();
void GXSetBlendMode();
void GXSetColorUpdate();
void GXSetCurrentMtx();
void GXSetNumTevStages();
void GXSetNumTexGens();
void GXSetTevAlphaIn();
void GXSetTevAlphaOp();
void GXSetTevColorIn();
void GXSetTevColorOp();
void GXSetTevOrder();
void GXSetVtxAttrFmt();
void GXSetVtxDesc();
void GXSetZCompLoc();
void GXSetZMode();
void HSD_Alloc();
void HSD_CObjEndCurrent();
void HSD_CObjGetEyePosition();
void HSD_CObjGetFar();
void HSD_CObjGetViewingMtx();
void HSD_CObjLoadDesc();
void HSD_CObjSetCurrent();
void HSD_Free();
void HSD_JObjSetJSoundCallback();
void HSD_MtxGetRotation();
void HSD_MtxSRT();
void HSD_Rand();
void HSD_StateInvalidate();
void MATH_atan2();
void OSGetSoundMode();
void OSSetSoundMode();
void PSMTXIdentity();
void PSMTXMultVec();
void SLIB_LoadMallocFile();
void SLIB_M_Free__FUlPv();
void call_zz_80014968_1();
void cos();
void file_sprintf_concat();
void fn_8000F2E0();
void fn_80010BF8();
void fn_8001D71C();
void fn_80029F34();
void fn_8002A280();
void fn_800355E8();
void fn_80035764();
void fn_80041FF8();
void fn_80042254();
void fn_800651D8();
void fn_800654B4();
void fn_800655C4();
void fn_8006593C();
void fn_80082674();
void fn_800828E8();
void fn_800849C0();
void fn_800849CC();
void fn_800849F4();
void fn_80084AB0();
void fn_80084B8C();
void fn_80084BB4();
void fn_80084C0C();
void fn_80084C84();
void fn_800880B8();
void fn_8009F5F0();
void fn_800CDB50();
void fn_800CDE74();
void fn_800CE404();
void fn_800D9244();
void fn_800D9378();
void fn_800D9434();
void fn_800D9B54();
void fn_800E3224();
void fn_8010D4FC();
void fn_8010D5A0();
void fn_801A79F0();
void fn_801A7A18();
void fn_801D7D88();
void fn_801D86B8();
void fn_801D8E70();
void fn_801D8F38();
void fn_801D91B4();
void init_tpl();
extern u8 jumptable_80210784[];
extern u8 jumptable_80210828[];
extern u8 jumptable_80210864[];
extern u8 jumptable_802108E8[];
extern u8 jumptable_80210FE8[];
extern u8 lbl_80201F80[];
extern u8 lbl_80201FD8[];
extern u8 lbl_80210930[];
extern u8 lbl_80210C30[];
extern u8 lbl_80222BA8[];
extern u8 lbl_80222FB0[];
extern u8 lbl_802231E8[];
extern u8 lbl_802261C8[];
extern u8 lbl_802261D8[];
extern u8 lbl_80241A78[];
extern u8 lbl_80241CC8[];
extern u8 lbl_80242018[];
extern u8 lbl_802420D8[];
extern u8 lbl_80242138[];
extern u8 lbl_80242798[];
extern u8 lbl_80242848[];
extern u8 lbl_802769B8[8];
extern u8 lbl_8027703C[4];
extern u8 lbl_802772B4[4];
extern u8 lbl_802772B8[4];
extern u8 lbl_802772BC[4];
extern u8 lbl_802772C0[4];
extern u8 lbl_802772C4[4];
extern u8 lbl_802772C8[4];
extern u8 lbl_802772CC[4];
extern u8 lbl_802772D0[4];
extern u8 lbl_802772D4[4];
extern u8 lbl_802772DC[4];
extern u8 lbl_802772E0[4];
extern u8 lbl_802772E4[4];
extern u8 lbl_802772E8[8];
extern u8 lbl_802772F0[8];
extern u8 lbl_802772F8[4];
extern u8 lbl_802772FC[4];
extern u8 lbl_80277300[8];
extern u8 lbl_802778B0[4];
extern u8 lbl_802778B4[4];
extern u8 lbl_80277AC3[5];
extern const gf32 lbl_80279B40;
extern const gf32 lbl_80279B44;
extern const gf32 lbl_80279B48;
extern const gf32 lbl_80279B4C;
extern const gf32 lbl_80279B50;
extern const gf32 lbl_80279B54;
extern const gf32 lbl_80279B58;
extern const gf32 lbl_80279B5C;
extern const gf32 lbl_80279B60;
extern const gf32 lbl_80279B64;
extern const gf32 lbl_80279B68;
extern const gf32 lbl_80279B6C;
extern const gf32 lbl_80279B70;
extern const gf32 lbl_80279B74;
extern const gf32 lbl_80279B78;
extern const gf32 lbl_80279B7C;
extern const u8 lbl_80279B80[7];
extern const u8 lbl_80279B88[7];
extern const u8 lbl_80279B90[7];
extern const u8 lbl_80279B98[7];
extern const gf32 lbl_80279BA0;
extern const gf32 lbl_80279BA4;
extern const gf32 lbl_80279BA8;
extern const gf32 lbl_80279BAC;
extern const gf64 lbl_80279BB0;
extern const gf32 lbl_80279BB8;
extern const gf32 lbl_80279BBC;
extern const gf64 lbl_80279BC0;
extern const gf32 lbl_80279BC8;
extern const gf32 lbl_80279BCC;
extern const gf32 lbl_80279BD0;
extern const gf32 lbl_80279BD4;
extern const gf32 lbl_80279BD8;
extern const gf64 lbl_80279BE0;
extern const gf32 lbl_80279BE8;
extern const gf64 lbl_80279BF0;
extern const gf32 lbl_80279BF8;
extern const gf32 lbl_80279BFC;
extern const gf32 lbl_80279C00;
extern const gf32 lbl_80279C04;
extern const gf32 lbl_80279C3C;
extern const gf32 lbl_80279C40;
extern const gf32 lbl_80279C50;
extern const gf32 lbl_80279C54;
extern const gf32 lbl_80279C58;
void maybeLoadBonePosition();
void movement_set_chr();
void set_rgba();
void set_tex_stretch();
void set_text_properties();
void sin();
void sndAuxCallbackDelay();
void sndAuxCallbackPrepareDelay();
void sndAuxCallbackPrepareReverbHI();
void sndAuxCallbackReverbHI();
void sndAuxCallbackUpdateSettingsReverbHI();
void sndFXCheck();
void sndFXStartPara();
void sndOutputMode();
void sndPopGroup();
void sndPushGroup();
void sndSetAuxProcessingCallbacks();
void sprintf();
void fn_800CF300();
void fn_800CF308();
void fn_800CF310();
void fn_800CF36C();
void fn_800CF48C();
void fn_800CFE00();
void set_sound_mode();
void fn_800CFF38();
void fn_800CFFA4();
void fn_800D0010();
void fn_800D01B4();
void fn_800D01C4();
void fn_800D02B0();
void SOUND_Init();
void fn_800D04FC();
void sound_play_c();
void fn_800D059C();
void fn_800D0604();
void fn_800D0680();
void fn_800D06E4();
void fn_800D0720();
void fn_800D0794();
void fn_800D08EC();
void fn_800D091C();
void fn_800D0AD0();
void fn_800D0DC0();
void fn_800D0E24();
void fn_800D0E68();
void fn_800D0EF4();
void fn_800D0FD8();
void fn_800D10E8();
void fn_800D1160();
void fn_800D117C();
void fn_800D1380();
void fn_800D1428();
void fn_800D1554();
void fn_800D1568();
void fn_800D15D0();
void fn_800D1640();
void fn_800D1754();
void fn_800D1B38();
void fn_800D1B6C();
void fn_800D1BF8();
void fn_800D1CB8();
void fn_800D1D8C();
void fn_800D1DC0();
void fn_800D1E38();
void fn_800D1FB8();
void fn_800D1FE0();
void fn_800D2030();
void fn_800D2070();
void fn_800D2098();
void fn_800D21A4();
void fn_800D227C();
void fn_800D22D4();
void fn_800D2308();
void fn_800D2434();
void fn_800D255C();
void fn_800D25B4();
void fn_800D25E8();
void fn_800D2648();
void fn_800D2728();
void fn_800D27AC();
void fn_800D27E8();
void fn_800D28A0();
void fn_800D29CC();
void fn_800D2A50();
void fn_800D2A8C();
void fn_800D2B30();
void fn_800D2BFC();
void fn_800D2C80();
void fn_800D2CDC();
void fn_800D3354();
void fn_800D3598();
void fn_800D35C8();
void fn_800D3714();
void fn_800D3840();
void fn_800D38C4();
void fn_800D3920();
void fn_800D394C();
void fn_800D3A1C();
void fn_800D3A90();
void update_sound_mode();
void fn_800D3B60();
void get_disable_water();
void set_disable_water();
void fn_800D3CC0();
void fn_800D3CC8();
void fn_800D3EBC();
void fn_800D3F14();
void fn_800D3F3C();

asm void fn_800CF300() {
    nofralloc
    stw r3, lbl_802769B8(r13)
    blr
}

asm void fn_800CF308() {
    nofralloc
    lwz r3, lbl_802772CC(r13)
    blr
}

asm void fn_800CF310() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r0, lbl_802772CC(r13)
    cmpwi r0, 0x1
    bgt lbl_800CF330
    li r3, 0x1
    b lbl_800CF35C
lbl_800CF330:
    bl fn_800D0720
    lwz r6, lbl_802772CC(r13)
    lis r4, lbl_80242018@ha
    addi r5, r4, lbl_80242018@l
    li r0, -0x1
    subi r4, r6, 0x1
    slwi r6, r4, 3
    stw r4, lbl_802772CC(r13)
    add r4, r5, r6
    stwx r0, r5, r6
    stw r0, 0x4(r4)
lbl_800CF35C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CF36C() {
    nofralloc
    stwu r1, -0x110(r1)
    mflr r0
    stw r0, 0x114(r1)
    mr r0, r5
    stw r31, 0x10c(r1)
    mr r31, r6
    mr r6, r0
    stw r30, 0x108(r1)
    mr r30, r4
    mr r4, r3
    addi r3, r1, 0x8
    mr r5, r30
    bl fn_800CF48C
    cmpwi r3, 0x0
    bge lbl_800CF3B0
    mr r3, r30
    b lbl_800CF474
lbl_800CF3B0:
    bne lbl_800CF3BC
    li r3, -0x1
    b lbl_800CF474
lbl_800CF3BC:
    lwz r0, lbl_802772CC(r13)
    lis r3, lbl_80242018@ha
    addi r3, r3, lbl_80242018@l
    lwz r4, lbl_802772C0(r13)
    li r5, 0x0
    mtctr r0
    cmpwi r0, 0x0
    ble lbl_800CF41C
lbl_800CF3DC:
    lwz r0, 0x0(r3)
    cmpw r4, r0
    bne lbl_800CF410
    cmplwi r31, 0x0
    beq lbl_800CF3F8
    li r0, 0x0
    stw r0, 0x0(r31)
lbl_800CF3F8:
    lis r3, lbl_80242018@ha
    slwi r0, r5, 3
    addi r3, r3, lbl_80242018@l
    add r3, r3, r0
    lwz r3, 0x4(r3)
    b lbl_800CF474
lbl_800CF410:
    addi r3, r3, 0x8
    addi r5, r5, 0x1
    bdnz lbl_800CF3DC
lbl_800CF41C:
    addi r3, r1, 0x8
    clrlwi r4, r4, 16
    bl fn_800D0794
    cmpwi r3, 0x0
    bne lbl_800CF438
    li r3, 0x0
    b lbl_800CF474
lbl_800CF438:
    lwz r4, lbl_802772CC(r13)
    lis r3, lbl_80242018@ha
    lwz r5, lbl_802772C0(r13)
    addi r3, r3, lbl_80242018@l
    slwi r6, r4, 3
    addi r0, r4, 0x1
    stwx r5, r3, r6
    add r3, r3, r6
    cmplwi r31, 0x0
    stw r30, 0x4(r3)
    stw r0, lbl_802772CC(r13)
    beq lbl_800CF470
    li r0, 0x1
    stw r0, 0x0(r31)
lbl_800CF470:
    mr r3, r30
lbl_800CF474:
    lwz r0, 0x114(r1)
    lwz r31, 0x10c(r1)
    lwz r30, 0x108(r1)
    mtlr r0
    addi r1, r1, 0x110
    blr
}

asm void fn_800CF48C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r6, lbl_80241A78@ha
    cmplwi r5, 0x10
    stw r0, 0x24(r1)
    li r0, -0x1
    stw r31, 0x1c(r1)
    addi r31, r6, lbl_80241A78@l
    stw r30, 0x18(r1)
    slwi r30, r5, 2
    addi r5, r31, 0x660
    stw r29, 0x14(r1)
    li r29, 0x0
    stw r0, lbl_802772C0(r13)
    stwx r4, r5, r30
    bgt lbl_800CFA64
    lis r5, jumptable_802108E8@ha
    addi r5, r5, jumptable_802108E8@l
    lwzx r0, r5, r30
    mtctr r0
    bctr
    cmpwi r4, 0x0
    beq lbl_800CF4EC
    b lbl_800CFDC8
lbl_800CF4EC:
    li r0, 0x51
    li r29, 0xcb2
    stw r0, lbl_802772C0(r13)
    li r4, 0x0
    li r5, 0x0
    li r6, 0x1e
    li r7, 0x0
    la r8, lbl_80279B40(r2)
    bl file_sprintf_concat
    b lbl_800CFDC8
    cmpwi r4, 0x0
    beq lbl_800CF520
    b lbl_800CFDC8
lbl_800CF520:
    li r0, 0x55
    li r29, 0xdc3
    stw r0, lbl_802772C0(r13)
    li r4, 0x4
    li r5, 0x0
    li r6, 0x1e
    li r7, 0x4
    la r8, lbl_80279B40(r2)
    bl file_sprintf_concat
    b lbl_800CFDC8
    cmpwi r4, 0x0
    beq lbl_800CF554
    b lbl_800CFDC8
lbl_800CF554:
    li r0, 0x4d
    li r29, 0xb9c
    stw r0, lbl_802772C0(r13)
    li r4, 0x4
    li r5, 0x0
    li r6, 0x1e
    li r7, 0x0
    la r8, lbl_80279B40(r2)
    bl file_sprintf_concat
    b lbl_800CFDC8
    cmpwi r4, 0x1
    beq lbl_800CF5BC
    bge lbl_800CFDC8
    cmpwi r4, 0x0
    bge lbl_800CF594
    b lbl_800CFDC8
lbl_800CF594:
    li r0, 0x5c
    li r29, 0xf8d
    stw r0, lbl_802772C0(r13)
    li r4, 0x4
    li r5, 0x0
    li r6, 0x1e
    li r7, 0x1
    la r8, lbl_80279B40(r2)
    bl file_sprintf_concat
    b lbl_800CFDC8
lbl_800CF5BC:
    li r0, 0x5b
    li r29, 0xf65
    stw r0, lbl_802772C0(r13)
    li r4, 0x4
    li r5, 0x0
    li r6, 0x1e
    li r7, 0x5
    la r8, lbl_80279B40(r2)
    bl file_sprintf_concat
    b lbl_800CFDC8
    li r0, 0x59
    li r29, 0xedf
    stw r0, lbl_802772C0(r13)
    li r4, 0x4
    li r5, 0x0
    li r6, 0x1e
    li r7, 0x2
    la r8, lbl_80279B40(r2)
    bl file_sprintf_concat
    b lbl_800CFDC8
    li r0, 0x3b
    li r29, 0x5d4
    stw r0, lbl_802772C0(r13)
    li r4, 0x4
    li r5, 0x0
    li r6, 0x1e
    li r7, 0x3
    la r8, lbl_80279B40(r2)
    bl file_sprintf_concat
    b lbl_800CFDC8
    cmplwi r4, 0x20
    bgt lbl_800CF8D4
    lis r5, jumptable_80210864@ha
    slwi r0, r4, 2
    addi r4, r5, jumptable_80210864@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    li r0, 0x1f
    li r29, 0xf8
    stw r0, lbl_802772C0(r13)
    li r4, 0x1
    b lbl_800CF8E4
    li r0, 0x1e
    li r29, 0xf0
    stw r0, lbl_802772C0(r13)
    li r4, 0x2
    b lbl_800CF8E4
    li r0, 0x1d
    li r29, 0xe8
    stw r0, lbl_802772C0(r13)
    li r4, 0x3
    b lbl_800CF8E4
    li r0, 0x1c
    li r29, 0xe0
    stw r0, lbl_802772C0(r13)
    li r4, 0x4
    b lbl_800CF8E4
    li r0, 0x1b
    li r29, 0xd8
    stw r0, lbl_802772C0(r13)
    li r4, 0x5
    b lbl_800CF8E4
    li r0, 0x1a
    li r29, 0xd0
    stw r0, lbl_802772C0(r13)
    li r4, 0x6
    b lbl_800CF8E4
    li r0, 0x19
    li r29, 0xc8
    stw r0, lbl_802772C0(r13)
    li r4, 0x7
    b lbl_800CF8E4
    li r0, 0x18
    li r29, 0xc0
    stw r0, lbl_802772C0(r13)
    li r4, 0x8
    b lbl_800CF8E4
    li r0, 0x17
    li r29, 0xb8
    stw r0, lbl_802772C0(r13)
    li r4, 0x9
    b lbl_800CF8E4
    li r0, 0x16
    li r29, 0xb0
    stw r0, lbl_802772C0(r13)
    li r4, 0xa
    b lbl_800CF8E4
    li r0, 0x15
    li r29, 0xa8
    stw r0, lbl_802772C0(r13)
    li r4, 0xb
    b lbl_800CF8E4
    li r0, 0x14
    li r29, 0xa0
    stw r0, lbl_802772C0(r13)
    li r4, 0xc
    b lbl_800CF8E4
    li r0, 0x13
    li r29, 0x98
    stw r0, lbl_802772C0(r13)
    li r4, 0xd
    b lbl_800CF8E4
    li r0, 0x12
    li r29, 0x90
    stw r0, lbl_802772C0(r13)
    li r4, 0xe
    b lbl_800CF8E4
    li r0, 0x11
    li r29, 0x88
    stw r0, lbl_802772C0(r13)
    li r4, 0xf
    b lbl_800CF8E4
    li r0, 0x10
    li r29, 0x80
    stw r0, lbl_802772C0(r13)
    li r4, 0x10
    b lbl_800CF8E4
    li r0, 0xf
    li r29, 0x78
    stw r0, lbl_802772C0(r13)
    li r4, 0x11
    b lbl_800CF8E4
    li r0, 0xe
    li r29, 0x70
    stw r0, lbl_802772C0(r13)
    li r4, 0x12
    b lbl_800CF8E4
    li r0, 0xd
    li r29, 0x68
    stw r0, lbl_802772C0(r13)
    li r4, 0x13
    b lbl_800CF8E4
    li r0, 0xc
    li r29, 0x60
    stw r0, lbl_802772C0(r13)
    li r4, 0x14
    b lbl_800CF8E4
    li r0, 0xb
    li r29, 0x58
    stw r0, lbl_802772C0(r13)
    li r4, 0x15
    b lbl_800CF8E4
    li r0, 0xa
    li r29, 0x50
    stw r0, lbl_802772C0(r13)
    li r4, 0x16
    b lbl_800CF8E4
    li r0, 0x9
    li r29, 0x48
    stw r0, lbl_802772C0(r13)
    li r4, 0x17
    b lbl_800CF8E4
    li r0, 0x8
    li r29, 0x40
    stw r0, lbl_802772C0(r13)
    li r4, 0x18
    b lbl_800CF8E4
    li r0, 0x7
    li r29, 0x38
    stw r0, lbl_802772C0(r13)
    li r4, 0x19
    b lbl_800CF8E4
    li r0, 0x6
    li r29, 0x30
    stw r0, lbl_802772C0(r13)
    li r4, 0x1a
    b lbl_800CF8E4
    li r0, 0x5
    li r29, 0x28
    stw r0, lbl_802772C0(r13)
    li r4, 0x1b
    b lbl_800CF8E4
    li r0, 0x4
    li r29, 0x20
    stw r0, lbl_802772C0(r13)
    li r4, 0x1c
    b lbl_800CF8E4
    li r0, 0x3
    li r29, 0x18
    stw r0, lbl_802772C0(r13)
    li r4, 0x1d
    b lbl_800CF8E4
    li r0, 0x2
    li r29, 0x10
    stw r0, lbl_802772C0(r13)
    li r4, 0x1e
    b lbl_800CF8E4
    li r0, 0x1
    li r29, 0x8
    stw r0, lbl_802772C0(r13)
    li r4, 0x1f
    b lbl_800CF8E4
    li r0, 0x0
    li r29, 0x0
    stw r0, lbl_802772C0(r13)
    li r4, 0x20
    b lbl_800CF8E4
lbl_800CF8D4:
    li r0, 0x1f
    li r29, 0xf8
    stw r0, lbl_802772C0(r13)
    li r4, 0x1
lbl_800CF8E4:
    mr r5, r4
    li r4, 0x2
    li r6, 0x1e
    li r7, 0x0
    la r8, lbl_80279B40(r2)
    bl file_sprintf_concat
    b lbl_800CFDC8
    cmplwi r4, 0xe
    bgt lbl_800CFA48
    lis r5, jumptable_80210828@ha
    slwi r0, r4, 2
    addi r5, r5, jumptable_80210828@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    li r0, 0x50
    li r29, 0xca8
    stw r0, lbl_802772C0(r13)
    li r4, 0x0
    b lbl_800CFA48
    li r0, 0x39
    li r29, 0x5bc
    stw r0, lbl_802772C0(r13)
    li r4, 0x1
    b lbl_800CFA48
    li r0, 0x38
    li r29, 0x5b2
    stw r0, lbl_802772C0(r13)
    li r4, 0x2
    b lbl_800CFA48
    li r0, 0x3a
    li r29, 0x5ca
    stw r0, lbl_802772C0(r13)
    li r4, 0x3
    b lbl_800CFA48
    li r0, 0x37
    li r29, 0x5a8
    stw r0, lbl_802772C0(r13)
    li r4, 0x4
    b lbl_800CFA48
    li r0, 0x36
    li r29, 0x59e
    stw r0, lbl_802772C0(r13)
    li r4, 0x5
    b lbl_800CFA48
    li r0, 0x35
    li r29, 0x594
    stw r0, lbl_802772C0(r13)
    li r4, 0x6
    b lbl_800CFA48
    li r0, 0x30
    li r29, 0x562
    stw r0, lbl_802772C0(r13)
    li r4, 0x7
    b lbl_800CFA48
    li r0, 0x2d
    li r29, 0x544
    stw r0, lbl_802772C0(r13)
    li r4, 0x8
    b lbl_800CFA48
    li r0, 0x2f
    li r29, 0x558
    stw r0, lbl_802772C0(r13)
    li r4, 0x9
    b lbl_800CFA48
    li r0, 0x2e
    li r29, 0x54e
    stw r0, lbl_802772C0(r13)
    li r4, 0xa
    b lbl_800CFA48
    li r0, 0x34
    li r29, 0x58a
    stw r0, lbl_802772C0(r13)
    li r4, 0xb
    b lbl_800CFA48
    li r0, 0x33
    li r29, 0x580
    stw r0, lbl_802772C0(r13)
    li r4, 0xc
    b lbl_800CFA48
    li r0, 0x32
    li r29, 0x576
    stw r0, lbl_802772C0(r13)
    li r4, 0xd
    b lbl_800CFA48
    li r0, 0x31
    li r29, 0x56c
    stw r0, lbl_802772C0(r13)
    li r4, 0xe
lbl_800CFA48:
    mr r5, r4
    li r4, 0xc
    li r6, 0x1e
    li r7, 0x0
    la r8, lbl_80279B40(r2)
    bl file_sprintf_concat
    b lbl_800CFDC8
lbl_800CFA64:
    cmplwi r4, 0x28
    bgt lbl_800CFDA4
    lis r5, jumptable_80210784@ha
    slwi r0, r4, 2
    addi r4, r5, jumptable_80210784@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    li r0, 0x23
    li r29, 0x1fc
    stw r0, lbl_802772C0(r13)
    li r5, 0x1
    b lbl_800CFDB4
    li r0, 0x4b
    li r29, 0xaf4
    stw r0, lbl_802772C0(r13)
    li r5, 0x2
    b lbl_800CFDB4
    li r0, 0x43
    li r29, 0x854
    stw r0, lbl_802772C0(r13)
    li r5, 0x3
    b lbl_800CFDB4
    li r0, 0x3c
    li r29, 0x608
    stw r0, lbl_802772C0(r13)
    li r5, 0x4
    b lbl_800CFDB4
    li r0, 0x47
    li r29, 0x9a4
    stw r0, lbl_802772C0(r13)
    li r5, 0x5
    b lbl_800CFDB4
    li r0, 0x5d
    li r29, 0xfc9
    stw r0, lbl_802772C0(r13)
    li r5, 0x6
    b lbl_800CFDB4
    li r0, 0x25
    li r29, 0x2a4
    stw r0, lbl_802772C0(r13)
    li r5, 0x7
    b lbl_800CFDB4
    li r0, 0x2a
    li r29, 0x448
    stw r0, lbl_802772C0(r13)
    li r5, 0x8
    b lbl_800CFDB4
    li r0, 0x48
    li r29, 0x9f8
    stw r0, lbl_802772C0(r13)
    li r5, 0x9
    b lbl_800CFDB4
    li r0, 0x22
    li r29, 0x1a8
    stw r0, lbl_802772C0(r13)
    li r5, 0xa
    b lbl_800CFDB4
    li r0, 0x29
    li r29, 0x3f4
    stw r0, lbl_802772C0(r13)
    li r5, 0xb
    b lbl_800CFDB4
    li r0, 0x49
    li r29, 0xa4c
    stw r0, lbl_802772C0(r13)
    li r5, 0xc
    b lbl_800CFDB4
    li r0, 0x4e
    li r29, 0xc00
    stw r0, lbl_802772C0(r13)
    li r5, 0xd
    b lbl_800CFDB4
    li r0, 0x42
    li r29, 0x800
    stw r0, lbl_802772C0(r13)
    li r5, 0xe
    b lbl_800CFDB4
    li r0, 0x41
    li r29, 0x7ac
    stw r0, lbl_802772C0(r13)
    li r5, 0xf
    b lbl_800CFDB4
    li r0, 0x40
    li r29, 0x758
    stw r0, lbl_802772C0(r13)
    li r5, 0x10
    b lbl_800CFDB4
    li r0, 0x4f
    li r29, 0xc54
    stw r0, lbl_802772C0(r13)
    li r5, 0x11
    b lbl_800CFDB4
    li r0, 0x4c
    li r29, 0xb48
    stw r0, lbl_802772C0(r13)
    li r5, 0x12
    b lbl_800CFDB4
    li r0, 0x27
    li r29, 0x34c
    stw r0, lbl_802772C0(r13)
    li r5, 0x13
    b lbl_800CFDB4
    li r0, 0x28
    li r29, 0x3a0
    stw r0, lbl_802772C0(r13)
    li r5, 0x14
    b lbl_800CFDB4
    li r0, 0x2c
    li r29, 0x4f0
    stw r0, lbl_802772C0(r13)
    li r5, 0x15
    b lbl_800CFDB4
    li r0, 0x54
    li r29, 0xd6f
    stw r0, lbl_802772C0(r13)
    li r5, 0x16
    b lbl_800CFDB4
    li r0, 0x45
    li r29, 0x8fc
    stw r0, lbl_802772C0(r13)
    li r5, 0x17
    b lbl_800CFDB4
    li r0, 0x52
    li r29, 0xcc7
    stw r0, lbl_802772C0(r13)
    li r5, 0x18
    b lbl_800CFDB4
    li r0, 0x58
    li r29, 0xe8b
    stw r0, lbl_802772C0(r13)
    li r5, 0x19
    b lbl_800CFDB4
    li r0, 0x57
    li r29, 0xe37
    stw r0, lbl_802772C0(r13)
    li r5, 0x1a
    b lbl_800CFDB4
    li r0, 0x21
    li r29, 0x154
    stw r0, lbl_802772C0(r13)
    li r5, 0x1b
    b lbl_800CFDB4
    li r0, 0x46
    li r29, 0x950
    stw r0, lbl_802772C0(r13)
    li r5, 0x1c
    b lbl_800CFDB4
    li r0, 0x5a
    li r29, 0xf11
    stw r0, lbl_802772C0(r13)
    li r5, 0x1d
    b lbl_800CFDB4
    li r0, 0x24
    li r29, 0x250
    stw r0, lbl_802772C0(r13)
    li r5, 0x1e
    b lbl_800CFDB4
    li r0, 0x3e
    li r29, 0x6b0
    stw r0, lbl_802772C0(r13)
    li r5, 0x1f
    b lbl_800CFDB4
    li r0, 0x53
    li r29, 0xd1b
    stw r0, lbl_802772C0(r13)
    li r5, 0x20
    b lbl_800CFDB4
    li r0, 0x3f
    li r29, 0x704
    stw r0, lbl_802772C0(r13)
    li r5, 0x21
    b lbl_800CFDB4
    li r0, 0x20
    li r29, 0x100
    stw r0, lbl_802772C0(r13)
    li r5, 0x22
    b lbl_800CFDB4
    li r0, 0x56
    li r29, 0xde3
    stw r0, lbl_802772C0(r13)
    li r5, 0x23
    b lbl_800CFDB4
    li r0, 0x3d
    li r29, 0x65c
    stw r0, lbl_802772C0(r13)
    li r5, 0x24
    b lbl_800CFDB4
    li r0, 0x26
    li r29, 0x2f8
    stw r0, lbl_802772C0(r13)
    li r5, 0x25
    b lbl_800CFDB4
    li r0, 0x2b
    li r29, 0x49c
    stw r0, lbl_802772C0(r13)
    li r5, 0x26
    b lbl_800CFDB4
    li r0, 0x44
    li r29, 0x8a8
    stw r0, lbl_802772C0(r13)
    li r5, 0x27
    b lbl_800CFDB4
    li r0, 0x4a
    li r29, 0xaa0
    stw r0, lbl_802772C0(r13)
    li r5, 0x28
    b lbl_800CFDB4
lbl_800CFDA4:
    li r0, 0x2a
    li r29, 0x448
    stw r0, lbl_802772C0(r13)
    li r5, 0x8
lbl_800CFDB4:
    li r4, 0x1
    li r6, 0x1e
    li r7, 0x0
    la r8, lbl_80279B40(r2)
    bl file_sprintf_concat
lbl_800CFDC8:
    lwz r0, lbl_802772C0(r13)
    addi r3, r31, 0x6c0
    addi r4, r31, 0x450
    li r5, 0x1
    stwx r29, r3, r30
    li r3, 0x1
    stbx r5, r4, r0
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800CFE00() {
    nofralloc
    lis r4, lbl_802420D8@ha
    lis r3, lbl_80242138@ha
    addi r5, r4, lbl_802420D8@l
    li r0, -0x1
    addi r4, r3, lbl_80242138@l
    li r8, 0x0
    stw r0, 0x0(r5)
    li r3, 0x0
    stw r8, 0x0(r4)
    stw r0, 0x4(r5)
    stw r8, 0x4(r4)
    stw r0, 0x8(r5)
    stw r8, 0x8(r4)
    stw r0, 0xc(r5)
    stw r8, 0xc(r4)
    stw r0, 0x10(r5)
    stw r8, 0x10(r4)
    stw r0, 0x14(r5)
    stw r8, 0x14(r4)
    stw r0, 0x18(r5)
    stw r8, 0x18(r4)
    stw r0, 0x1c(r5)
    stw r8, 0x1c(r4)
    stw r0, 0x20(r5)
    stw r8, 0x20(r4)
    stw r0, 0x24(r5)
    stw r8, 0x24(r4)
    stw r0, 0x28(r5)
    stw r8, 0x28(r4)
    stw r0, 0x2c(r5)
    stw r8, 0x2c(r4)
    stw r0, 0x30(r5)
    stw r8, 0x30(r4)
    stw r0, 0x34(r5)
    stw r8, 0x34(r4)
    stw r0, 0x38(r5)
    stw r8, 0x38(r4)
    stw r0, 0x3c(r5)
    stw r8, 0x3c(r4)
    stw r0, 0x40(r5)
    stw r8, 0x40(r4)
    stw r0, 0x44(r5)
    stw r8, 0x44(r4)
    stw r0, 0x48(r5)
    stw r8, 0x48(r4)
    stw r0, 0x4c(r5)
    stw r8, 0x4c(r4)
    stw r0, 0x50(r5)
    stw r8, 0x50(r4)
    stw r0, 0x54(r5)
    stw r8, 0x54(r4)
    stw r0, 0x58(r5)
    stw r8, 0x58(r4)
    stw r0, 0x5c(r5)
    stw r8, 0x5c(r4)
    blr
}

asm void set_sound_mode() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r3, 0x1
    stw r0, 0x14(r1)
    beq lbl_800CFF18
    bge lbl_800CFF28
    cmpwi r3, 0x0
    bge lbl_800CFF04
    b lbl_800CFF28
lbl_800CFF04:
    li r3, 0x0
    bl sndOutputMode
    li r3, 0x0
    bl OSSetSoundMode
    b lbl_800CFF28
lbl_800CFF18:
    li r3, 0x1
    bl sndOutputMode
    li r3, 0x1
    bl OSSetSoundMode
lbl_800CFF28:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CFF38() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r3, 0x0
    stw r0, 0x14(r1)
    bge lbl_800CFF58
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r3, 0xc(r3)
lbl_800CFF58:
    mulli r0, r3, 0x64
    lis r3, 0x51ec
    li r4, 0x0
    subi r5, r3, 0x7ae1
    mulhw r0, r5, r0
    srawi r0, r0, 5
    srwi r3, r0, 31
    add r0, r0, r3
    mulli r0, r0, 0x7a
    mulhw r0, r5, r0
    srawi r0, r0, 5
    srwi r3, r0, 31
    add r3, r0, r3
    clrlwi r3, r3, 24
    bl fn_801A7A18
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800CFFA4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r3, 0x0
    stw r0, 0x14(r1)
    bge lbl_800CFFC4
    lis r3, lbl_802231E8@ha
    addi r3, r3, lbl_802231E8@l
    lha r3, 0xe(r3)
lbl_800CFFC4:
    mulli r0, r3, 0x64
    lis r3, 0x51ec
    subi r4, r3, 0x7ae1
    mulhw r0, r4, r0
    srawi r0, r0, 5
    srwi r3, r0, 31
    add r0, r0, r3
    mulli r0, r0, 0x78
    mulhw r0, r4, r0
    srawi r0, r0, 5
    srwi r3, r0, 31
    add r3, r0, r3
    clrlwi r3, r3, 24
    mr r4, r3
    bl fn_800CDB50
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D0010() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r3, 0x2
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r5
    stw r30, 0x8(r1)
    mr r30, r4
    beq lbl_800D00A4
    bge lbl_800D0048
    cmpwi r3, 0x0
    beq lbl_800D0058
    bge lbl_800D0068
    b lbl_800D0058
lbl_800D0048:
    cmpwi r3, 0x4
    beq lbl_800D010C
    bge lbl_800D0058
    b lbl_800D00D8
lbl_800D0058:
    li r0, 0x0
    stw r0, lbl_802772C8(r13)
    stw r0, lbl_802772C4(r13)
    b lbl_800D019C
lbl_800D0068:
    lis r3, lbl_80241CC8@ha
    lfs f5, lbl_80279B44(r2)
    addi r3, r3, lbl_80241CC8@l
    lfs f4, lbl_80279B48(r2)
    lfs f3, lbl_80279B4C(r2)
    lfs f2, lbl_80279B50(r2)
    lfs f1, lbl_80279B54(r2)
    lfs f0, lbl_80279B58(r2)
    stfs f5, 0x1d0(r3)
    stfs f4, 0x1d8(r3)
    stfs f3, 0x1d4(r3)
    stfs f2, 0x1c8(r3)
    stfs f1, 0x1dc(r3)
    stfs f0, 0x1cc(r3)
    b lbl_800D0140
lbl_800D00A4:
    lis r3, lbl_80241CC8@ha
    lfs f3, lbl_80279B5C(r2)
    addi r3, r3, lbl_80241CC8@l
    lfs f1, lbl_80279B58(r2)
    lfs f2, lbl_80279B48(r2)
    lfs f0, lbl_80279B60(r2)
    stfs f3, 0x1d0(r3)
    stfs f2, 0x1d8(r3)
    stfs f3, 0x1d4(r3)
    stfs f1, 0x1c8(r3)
    stfs f0, 0x1dc(r3)
    stfs f1, 0x1cc(r3)
    b lbl_800D0140
lbl_800D00D8:
    lis r3, lbl_80241CC8@ha
    lfs f3, lbl_80279B58(r2)
    addi r3, r3, lbl_80241CC8@l
    lfs f2, lbl_80279B64(r2)
    lfs f1, lbl_80279B68(r2)
    lfs f0, lbl_80279B6C(r2)
    stfs f3, 0x1d0(r3)
    stfs f2, 0x1d8(r3)
    stfs f3, 0x1d4(r3)
    stfs f3, 0x1c8(r3)
    stfs f1, 0x1dc(r3)
    stfs f0, 0x1cc(r3)
    b lbl_800D0140
lbl_800D010C:
    lis r3, lbl_80241CC8@ha
    lfs f4, lbl_80279B58(r2)
    addi r3, r3, lbl_80241CC8@l
    lfs f3, lbl_80279B48(r2)
    lfs f2, lbl_80279B5C(r2)
    lfs f1, lbl_80279B50(r2)
    lfs f0, lbl_80279B54(r2)
    stfs f4, 0x1d0(r3)
    stfs f3, 0x1d8(r3)
    stfs f2, 0x1d4(r3)
    stfs f1, 0x1c8(r3)
    stfs f0, 0x1dc(r3)
    stfs f4, 0x1cc(r3)
lbl_800D0140:
    lis r4, lbl_80241A78@ha
    lis r3, lbl_80241CC8@ha
    addi r9, r4, lbl_80241A78@l
    li r5, 0x3c
    li r4, 0x46
    li r10, 0xaa
    li r8, 0xb9
    li r7, 0xbe
    li r6, 0x41
    li r0, 0x28
    stw r10, 0x3c(r9)
    addi r3, r3, lbl_80241CC8@l
    stw r8, 0x40(r9)
    stw r7, 0x44(r9)
    stw r6, 0x48(r9)
    stw r5, 0x4c(r9)
    stw r5, 0x50(r9)
    stw r4, 0x54(r9)
    stw r4, 0x58(r9)
    stw r0, 0x5c(r9)
    bl sndAuxCallbackUpdateSettingsReverbHI
    stw r30, lbl_802772C8(r13)
    stw r31, lbl_802772C4(r13)
lbl_800D019C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D01B4() {
    nofralloc
    li r0, 0x0
    stw r0, lbl_802772C8(r13)
    stw r0, lbl_802772C4(r13)
    blr
}

asm void fn_800D01C4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80241CC8@ha
    lis r4, lbl_80241A78@ha
    stw r0, 0x14(r1)
    li r8, 0x0
    addi r6, r4, lbl_80241A78@l
    li r7, 0xfa
    li r4, 0x2d
    li r0, 0x1e
    addi r3, r3, lbl_80241CC8@l
    lfs f5, lbl_80279B70(r2)
    lfs f4, lbl_80279B74(r2)
    li r5, 0xa
    lfs f3, lbl_80279B78(r2)
    lfs f2, lbl_80279B7C(r2)
    lfs f1, lbl_80279B68(r2)
    lfs f0, lbl_80279B5C(r2)
    stw r8, lbl_802772C8(r13)
    stw r8, lbl_802772C4(r13)
    stb r8, 0x1c4(r3)
    stfs f5, 0x1d0(r3)
    stfs f4, 0x1d8(r3)
    stfs f3, 0x1d4(r3)
    stfs f2, 0x1c8(r3)
    stfs f1, 0x1dc(r3)
    stfs f0, 0x1cc(r3)
    stw r7, 0x3c(r6)
    stw r7, 0x40(r6)
    stw r5, 0x44(r6)
    stw r4, 0x48(r6)
    stw r4, 0x4c(r6)
    stw r8, 0x50(r6)
    stw r0, 0x54(r6)
    stw r0, 0x58(r6)
    stw r8, 0x5c(r6)
    bl sndAuxCallbackPrepareReverbHI
    lis r3, lbl_80241A78@ha
    addi r3, r3, lbl_80241A78@l
    bl sndAuxCallbackPrepareDelay
    li r0, 0x0
    lis r4, sndAuxCallbackReverbHI@ha
    lis r5, lbl_80241CC8@ha
    lis r6, sndAuxCallbackDelay@ha
    lis r3, lbl_80241A78@ha
    stw r0, 0x8(r1)
    addi r8, r6, sndAuxCallbackDelay@l
    addi r4, r4, sndAuxCallbackReverbHI@l
    addi r9, r3, lbl_80241A78@l
    addi r5, r5, lbl_80241CC8@l
    li r3, 0x0
    li r6, 0xff
    li r7, 0x0
    li r10, 0xff
    bl sndSetAuxProcessingCallbacks
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D02B0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_800CFE00
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    bl fn_800CF36C
    li r3, 0x0
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    bl fn_800CF36C
    li r3, 0x0
    li r4, 0x2
    li r5, 0x0
    li r6, 0x0
    bl fn_800CF36C
    bl fn_800D01C4
    lwz r0, 0x14(r1)
    li r3, 0x0
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void SOUND_Init() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmpwi r6, 0x0
    lis r3, lbl_80241A78@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r3, lbl_80241A78@l
    stw r30, 0x18(r1)
    mr r30, r5
    stw r29, 0x14(r1)
    mr r29, r4
    bne lbl_800D0378
    addi r3, r31, 0x430
    li r4, 0x8
    bl ARInit
    bl ARQInit
    li r3, 0x0
    bl AIInit
    lis r3, 0x60
    bl ARAlloc
    lis r3, 0x10
    bl ARAlloc
    lis r0, 0x100
    subf r4, r3, r0
    bl fn_80010BF8
lbl_800D0378:
    lis r3, HSD_Alloc@ha
    lis r4, HSD_Free@ha
    addi r3, r3, HSD_Alloc@l
    addi r4, r4, HSD_Free@l
    bl AudioInitMalloc
    li r3, 0x20
    li r4, 0x0
    li r5, 0x20
    lis r6, 0x60
    bl AudioInit
    bl fn_800CDE74
    li r5, 0x0
    li r4, -0x1
    li r0, 0x2000
    stw r5, lbl_802772E4(r13)
    mr r3, r29
    stw r5, lbl_802772E0(r13)
    stw r4, lbl_802772DC(r13)
    stw r5, lbl_802772D4(r13)
    stw r0, lbl_802772D0(r13)
    stw r5, lbl_802772CC(r13)
    stw r5, lbl_802772E8(r13)
    bl fn_800CFFA4
    mr r3, r30
    bl fn_800CFF38
    bl fn_800CFE00
    bl fn_800CE404
    li r3, 0x0
    bl fn_800D04FC
    li r0, 0x8
    addi r4, r31, 0x450
    li r3, 0x0
    mtctr r0
lbl_800D03FC:
    stb r3, 0x0(r4)
    stb r3, 0x1(r4)
    stb r3, 0x2(r4)
    stb r3, 0x3(r4)
    stb r3, 0x4(r4)
    stb r3, 0x5(r4)
    stb r3, 0x6(r4)
    stb r3, 0x7(r4)
    stb r3, 0x8(r4)
    stb r3, 0x9(r4)
    stb r3, 0xa(r4)
    stb r3, 0xb(r4)
    stb r3, 0xc(r4)
    stb r3, 0xd(r4)
    stb r3, 0xe(r4)
    stb r3, 0xf(r4)
    stb r3, 0x10(r4)
    stb r3, 0x11(r4)
    stb r3, 0x12(r4)
    stb r3, 0x13(r4)
    stb r3, 0x14(r4)
    stb r3, 0x15(r4)
    stb r3, 0x16(r4)
    stb r3, 0x17(r4)
    stb r3, 0x18(r4)
    stb r3, 0x19(r4)
    stb r3, 0x1a(r4)
    stb r3, 0x1b(r4)
    stb r3, 0x1c(r4)
    stb r3, 0x1d(r4)
    stb r3, 0x1e(r4)
    stb r3, 0x1f(r4)
    addi r4, r4, 0x20
    bdnz lbl_800D03FC
    li r0, 0x3
    addi r3, r31, 0x5a0
    mtctr r0
    li r0, -0x1
lbl_800D0494:
    stw r0, 0x0(r3)
    stw r0, 0x4(r3)
    stw r0, 0x8(r3)
    stw r0, 0xc(r3)
    stw r0, 0x10(r3)
    stw r0, 0x14(r3)
    stw r0, 0x18(r3)
    stw r0, 0x1c(r3)
    stw r0, 0x20(r3)
    stw r0, 0x24(r3)
    stw r0, 0x28(r3)
    stw r0, 0x2c(r3)
    stw r0, 0x30(r3)
    stw r0, 0x34(r3)
    stw r0, 0x38(r3)
    stw r0, 0x3c(r3)
    addi r3, r3, 0x40
    bdnz lbl_800D0494
    lwz r0, 0x24(r1)
    li r3, 0x0
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800D04FC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r3, 0x0
    stw r0, 0x14(r1)
    bge lbl_800D051C
    li r3, 0x0
    bl HSD_JObjSetJSoundCallback
    b lbl_800D0528
lbl_800D051C:
    lis r3, sound_play_c@ha
    addi r3, r3, sound_play_c@l
    bl HSD_JObjSetJSoundCallback
lbl_800D0528:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void sound_play_c() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    li r4, 0xff
    li r5, 0x40
    stw r0, 0x24(r1)
    li r0, 0x0
    li r6, 0x0
    li r7, 0x2
    stw r31, 0x1c(r1)
    mr r31, r3
    li r8, 0x5b
    li r10, 0x5d
    stw r0, 0x8(r1)
    addi r0, r31, 0x80
    clrlwi r3, r0, 16
    lwz r9, lbl_802772C8(r13)
    crclr 6
    bl sndFXStartPara
    clrlwi r4, r31, 16
    bl fn_800D0604
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800D059C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    lwz r3, lbl_802778B4(r13)
    lwz r31, 0x0(r3)
    b lbl_800D05E4
lbl_800D05BC:
    lwz r30, 0x0(r31)
    lwz r3, 0x4(r31)
    bl sndFXCheck
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    beq lbl_800D05E0
    lwz r3, 0x4(r31)
    li r4, 0x0
    bl fn_801A79F0
lbl_800D05E0:
    mr r31, r30
lbl_800D05E4:
    cmplwi r31, 0x0
    bne lbl_800D05BC
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D0604() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r0, lbl_802778B0(r13)
    cmplwi r0, 0x0
    bne lbl_800D0630
    bl fn_800D0680
lbl_800D0630:
    lwz r3, lbl_802778B0(r13)
    cmplwi r3, 0x0
    bne lbl_800D0644
    li r3, 0x0
    b lbl_800D0668
lbl_800D0644:
    lwz r0, 0x0(r3)
    stw r0, lbl_802778B0(r13)
    stw r30, 0x4(r3)
    sth r31, 0x8(r3)
    lwz r4, lbl_802778B4(r13)
    lwz r0, 0x0(r4)
    stw r0, 0x0(r3)
    lwz r4, lbl_802778B4(r13)
    stw r3, 0x0(r4)
lbl_800D0668:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D0680() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    lwz r3, lbl_802778B4(r13)
    lwz r31, 0x0(r3)
    b lbl_800D06C4
lbl_800D06A0:
    lwz r30, 0x0(r31)
    lwz r3, 0x4(r31)
    bl sndFXCheck
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    bne lbl_800D06C0
    mr r3, r31
    bl fn_800D06E4
lbl_800D06C0:
    mr r31, r30
lbl_800D06C4:
    cmplwi r31, 0x0
    bne lbl_800D06A0
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D06E4() {
    nofralloc
    lwz r4, lbl_802778B4(r13)
    b lbl_800D0710
lbl_800D06EC:
    cmplw r0, r3
    bne lbl_800D070C
    lwz r0, 0x0(r3)
    stw r0, 0x0(r4)
    lwz r0, lbl_802778B0(r13)
    stw r0, 0x0(r3)
    stw r3, lbl_802778B0(r13)
    blr
lbl_800D070C:
    mr r4, r0
lbl_800D0710:
    lwz r0, 0x0(r4)
    cmplwi r0, 0x0
    bne lbl_800D06EC
    blr
}

asm void fn_800D0720() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    lwz r3, lbl_802772B8(r13)
    subi r0, r3, 0x1
    stw r0, lbl_802772B8(r13)
    bl sndPopGroup
    lwz r4, lbl_802772B4(r13)
    mr r30, r3
    lwz r3, 0x4(r4)
    mr r31, r4
    bl AudioFree
    lwz r3, 0x8(r31)
    bl AudioFree
    lwz r3, 0xc(r31)
    bl AudioFree
    lwz r0, 0x0(r31)
    mr r3, r31
    stw r0, lbl_802772B4(r13)
    bl AudioFree
    lwz r0, 0x14(r1)
    mr r3, r30
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D0794() {
    nofralloc
    stwu r1, -0xf0(r1)
    mflr r0
    stw r0, 0xf4(r1)
    stmw r27, 0xdc(r1)
    mr r28, r3
    mr r27, r4
    lwz r5, lbl_802772B8(r13)
    lwz r3, lbl_802772BC(r13)
    addi r4, r5, 0x1
    mr r5, r28
    addi r0, r3, 0x1
    stw r4, lbl_802772B8(r13)
    addi r3, r1, 0x8
    la r4, lbl_80279B80(r2)
    stw r0, lbl_802772BC(r13)
    crclr 6
    bl sprintf
    addi r3, r1, 0x8
    li r4, 0x0
    bl fn_800D08EC
    mr. r31, r3
    bne lbl_800D07F4
    li r3, 0x0
    b lbl_800D08D8
lbl_800D07F4:
    mr r5, r28
    addi r3, r1, 0x8
    la r4, lbl_80279B88(r2)
    crclr 6
    bl sprintf
    addi r3, r1, 0x8
    li r4, 0x0
    bl fn_800D08EC
    mr. r30, r3
    bne lbl_800D0824
    li r3, 0x0
    b lbl_800D08D8
lbl_800D0824:
    mr r5, r28
    addi r3, r1, 0x8
    la r4, lbl_80279B90(r2)
    crclr 6
    bl sprintf
    addi r3, r1, 0x8
    li r4, 0x0
    bl fn_800D08EC
    mr. r29, r3
    bne lbl_800D0854
    li r3, 0x0
    b lbl_800D08D8
lbl_800D0854:
    mr r5, r28
    addi r3, r1, 0x8
    la r4, lbl_80279B98(r2)
    crclr 6
    bl sprintf
    addi r3, r1, 0x8
    li r4, 0x1
    bl fn_800D08EC
    mr. r28, r3
    bne lbl_800D0884
    li r3, 0x0
    b lbl_800D08D8
lbl_800D0884:
    mr r3, r30
    mr r4, r27
    mr r5, r28
    mr r6, r29
    mr r7, r31
    bl sndPushGroup
    lis r4, lbl_80222BA8@ha
    addi r0, r4, lbl_80222BA8@l
    mr r4, r28
    mr r28, r3
    mr r3, r0
    bl SLIB_M_Free__FUlPv
    li r3, 0x10
    bl AudioMalloc
    stw r31, 0x4(r3)
    stw r30, 0x8(r3)
    stw r29, 0xc(r3)
    lwz r0, lbl_802772B4(r13)
    stw r0, 0x0(r3)
    stw r3, lbl_802772B4(r13)
    mr r3, r28
lbl_800D08D8:
    lmw r27, 0xdc(r1)
    lwz r0, 0xf4(r1)
    mtlr r0
    addi r1, r1, 0xf0
    blr
}

asm void fn_800D08EC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r4, 0x0
    stw r0, 0x14(r1)
    bne lbl_800D0908
    bl fn_8000F2E0
    b lbl_800D090C
lbl_800D0908:
    bl SLIB_LoadMallocFile
lbl_800D090C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D091C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    addi r3, r4, lbl_802261D8@l
    lha r0, 0x152(r3)
    cmpwi r0, 0x2
    bne lbl_800D094C
    lwz r5, 0x1b0(r3)
    b lbl_800D095C
lbl_800D094C:
    lha r0, 0x40e(r3)
    cmpwi r0, 0x2
    bne lbl_800D095C
    lwz r5, 0x46c(r3)
lbl_800D095C:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x8(r3)
    clrrwi. r0, r3, 31
    beq lbl_800D0A2C
    cmpwi r5, 0x46
    beq lbl_800D09D8
    bge lbl_800D09A0
    cmpwi r5, 0x15
    beq lbl_800D09C4
    bge lbl_800D0994
    cmpwi r5, 0x7
    beq lbl_800D09C4
    b lbl_800D09EC
lbl_800D0994:
    cmpwi r5, 0x2a
    beq lbl_800D09D8
    b lbl_800D09EC
lbl_800D09A0:
    cmpwi r5, 0x93
    beq lbl_800D09D8
    bge lbl_800D09B8
    cmpwi r5, 0x69
    beq lbl_800D09D8
    b lbl_800D09EC
lbl_800D09B8:
    cmpwi r5, 0xc4
    beq lbl_800D09D8
    b lbl_800D09EC
lbl_800D09C4:
    mr r4, r31
    li r3, 0x0
    li r5, 0x2
    bl fn_8010D5A0
    b lbl_800D0ABC
lbl_800D09D8:
    mr r4, r31
    li r3, 0x1
    li r5, 0x2
    bl fn_8010D5A0
    b lbl_800D0ABC
lbl_800D09EC:
    cmpwi r5, 0x69
    ble lbl_800D0A20
    bl fn_800D0E68
    cmpwi r3, 0x0
    beq lbl_800D0A14
    mr r4, r31
    li r3, 0x1
    li r5, 0x2
    bl fn_8010D5A0
    b lbl_800D0ABC
lbl_800D0A14:
    mr r3, r31
    bl fn_8010D4FC
    b lbl_800D0ABC
lbl_800D0A20:
    mr r3, r31
    bl fn_8010D4FC
    b lbl_800D0ABC
lbl_800D0A2C:
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_800D0ABC
    bl HSD_Rand
    lis r4, 0x6666
    addi r0, r4, 0x6667
    mulhw r0, r0, r3
    srawi r0, r0, 3
    srwi r4, r0, 31
    add r0, r0, r4
    mulli r0, r0, 0x14
    subf. r0, r0, r3
    blt lbl_800D0A78
    cmpwi r0, 0x2
    bgt lbl_800D0A78
    mr r4, r31
    li r3, 0x1
    li r5, 0x2
    bl fn_8010D5A0
    b lbl_800D0ABC
lbl_800D0A78:
    cmpwi r0, 0x3
    blt lbl_800D0A9C
    cmpwi r0, 0x8
    bgt lbl_800D0A9C
    mr r4, r31
    li r3, 0x0
    li r5, 0x2
    bl fn_8010D5A0
    b lbl_800D0ABC
lbl_800D0A9C:
    cmpwi r0, 0x12
    blt lbl_800D0ABC
    cmpwi r0, 0x13
    bgt lbl_800D0ABC
    mr r4, r31
    li r3, 0x2
    li r5, 0x2
    bl fn_8010D5A0
lbl_800D0ABC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D0AD0() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    stw r29, 0x34(r1)
    lis r6, 0x6666
    lis r5, lbl_802261D8@ha
    addi r6, r6, 0x6667
    mr r29, r3
    mulhw r3, r6, r4
    addi r30, r5, lbl_802261D8@l
    lwz r5, 0x8(r30)
    rlwinm. r0, r5, 0, 29, 29
    srawi r3, r3, 2
    srwi r0, r3, 31
    add r0, r3, r0
    mulli r0, r0, 0xa
    subf r4, r0, r4
    beq lbl_800D0B30
    lfs f4, lbl_80279BA0(r2)
    b lbl_800D0B68
lbl_800D0B30:
    mulhw r3, r6, r4
    lis r0, 0x4330
    stw r0, 0x20(r1)
    lfd f1, lbl_80279BB0(r2)
    srawi r0, r3, 2
    srwi r3, r0, 31
    add r0, r0, r3
    mulli r0, r0, 0xa
    subf r0, r0, r4
    mulli r0, r0, 0xa
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f4, f0, f1
lbl_800D0B68:
    mulli r3, r4, 0x24
    lis r0, 0x4330
    lfs f1, lbl_80279BA0(r2)
    stw r0, 0x28(r1)
    addi r0, r3, 0x5a
    lfd f2, lbl_80279BB0(r2)
    xoris r0, r0, 0x8000
    lfs f0, lbl_80279BA4(r2)
    stw r0, 0x2c(r1)
    fadds f4, f4, f1
    lfd f1, 0x28(r1)
    fsubs f31, f1, f2
    fcmpo cr0, f31, f0
    ble lbl_800D0BA4
    fsubs f31, f31, f0
lbl_800D0BA4:
    lis r3, lbl_802261D8@ha
    rlwinm. r0, r5, 0, 28, 28
    addi r31, r3, lbl_802261D8@l
    lwz r7, 0x2220(r31)
    beq lbl_800D0C48
    cmplwi r7, 0x0
    beq lbl_800D0C48
    lfs f0, lbl_80279BA8(r2)
    addi r4, r1, 0x14
    lwz r6, lbl_8027703C(r13)
    fmuls f0, f0, f31
    lfs f1, lbl_80279BAC(r2)
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r3, 0x2c(r1)
    addi r0, r3, 0x2
    srawi r5, r0, 2
    addi r0, r5, 0x1000
    rlwinm r3, r0, 2, 16, 29
    rlwinm r0, r5, 2, 16, 29
    lfsx f2, r6, r3
    lfsx f0, r6, r0
    fmuls f3, f4, f2
    fmuls f2, f4, f0
    stfs f1, 0x18(r1)
    stfs f3, 0x1c(r1)
    stfs f2, 0x14(r1)
    lfs f0, 0x19c(r7)
    fadds f0, f0, f2
    stfs f0, 0x14(r1)
    lfs f0, 0x1a0(r7)
    fadds f0, f0, f1
    stfs f0, 0x18(r1)
    lfs f0, 0x1a4(r7)
    fadds f0, f0, f3
    stfs f0, 0x1c(r1)
    lfs f0, 0x174(r29)
    stfs f0, 0x18(r1)
    lwz r3, 0x110(r29)
    bl fn_800655C4
    b lbl_800D0CC8
lbl_800D0C48:
    lfs f0, lbl_80279BA8(r2)
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    addi r4, r1, 0x14
    fmuls f1, f0, f31
    lwz r8, lbl_8027703C(r13)
    lfs f0, lbl_80279BAC(r2)
    mr r5, r4
    lwz r3, 0x221c(r3)
    fctiwz f1, f1
    stfd f1, 0x28(r1)
    lwz r6, 0x2c(r1)
    addi r0, r6, 0x2
    srawi r7, r0, 2
    addi r0, r7, 0x1000
    rlwinm r6, r0, 2, 16, 29
    rlwinm r0, r7, 2, 16, 29
    lfsx f2, r8, r6
    lfsx f1, r8, r0
    fmuls f2, f4, f2
    fmuls f1, f4, f1
    stfs f0, 0x18(r1)
    stfs f2, 0x1c(r1)
    stfs f1, 0x14(r1)
    lwz r3, 0x3c(r3)
    addi r3, r3, 0x7c
    bl PSMTXMultVec
    lfs f0, 0x174(r29)
    addi r4, r1, 0x14
    stfs f0, 0x18(r1)
    lwz r3, 0x110(r29)
    bl fn_800655C4
lbl_800D0CC8:
    lwz r0, 0x8(r30)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800D0D50
    lwz r0, 0x2220(r31)
    cmplwi r0, 0x0
    beq lbl_800D0D30
    lwz r3, 0x110(r29)
    addi r4, r1, 0x8
    bl movement_set_chr
    lfs f1, 0x8(r1)
    lfs f0, 0x14(r1)
    lfs f2, 0x10(r1)
    fsubs f1, f1, f0
    lfs f0, 0x1c(r1)
    lfs f3, 0xc(r1)
    fsubs f2, f2, f0
    lfs f0, 0x18(r1)
    stfs f1, 0x14(r1)
    fsubs f0, f3, f0
    stfs f2, 0x1c(r1)
    stfs f0, 0x18(r1)
    bl MATH_atan2
    mr r4, r3
    lwz r3, 0x110(r29)
    bl fn_8006593C
    b lbl_800D0D6C
lbl_800D0D30:
    lfs f0, lbl_80279BA8(r2)
    lwz r3, 0x110(r29)
    fmuls f0, f0, f31
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r4, 0x2c(r1)
    bl fn_8006593C
    b lbl_800D0D6C
lbl_800D0D50:
    lfs f0, lbl_80279BA8(r2)
    lwz r3, 0x110(r29)
    fmuls f0, f0, f31
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r4, 0x2c(r1)
    bl fn_8006593C
lbl_800D0D6C:
    lwz r3, 0x110(r29)
    bl fn_800651D8
    lwz r3, 0x110(r29)
    bl fn_800654B4
    stw r3, 0x1b0(r29)
    mr r3, r29
    lwz r4, 0x1b0(r29)
    bl fn_80041FF8
    stw r3, 0x1ac(r29)
    addi r4, r29, 0x19c
    lwz r3, 0x110(r29)
    bl movement_set_chr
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

asm void fn_800D0DC0() {
    nofralloc
    lis r5, lbl_802261D8@ha
    slwi r0, r3, 2
    addi r3, r5, lbl_802261D8@l
    add r5, r3, r0
    lwzu r3, 0x2220(r5)
    cmplwi r3, 0x0
    beqlr
    cmpwi r4, 0x0
    beq lbl_800D0E04
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
    lwz r3, 0x0(r5)
    lwz r0, 0x130(r3)
    rlwinm r0, r0, 0, 31, 29
    stw r0, 0x130(r3)
    blr
lbl_800D0E04:
    lwz r0, 0x0(r3)
    clrrwi r0, r0, 1
    stw r0, 0x0(r3)
    lwz r3, 0x0(r5)
    lwz r0, 0x130(r3)
    ori r0, r0, 0x2
    stw r0, 0x130(r3)
    blr
}

asm void fn_800D0E24() {
    nofralloc
    lis r5, lbl_802261D8@ha
    slwi r0, r3, 2
    addi r3, r5, lbl_802261D8@l
    add r3, r3, r0
    lwz r3, 0x2220(r3)
    cmplwi r3, 0x0
    beqlr
    cmpwi r4, 0x0
    beq lbl_800D0E58
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
    blr
lbl_800D0E58:
    lwz r0, 0x0(r3)
    clrrwi r0, r0, 1
    stw r0, 0x0(r3)
    blr
}

asm void fn_800D0E68() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_802261D8@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_802261D8@l
    stw r31, 0xc(r1)
    li r31, 0x0
    lha r0, 0x152(r3)
    cmpwi r0, 0x2
    bne lbl_800D0E98
    li r31, 0x1
    b lbl_800D0EA8
lbl_800D0E98:
    lha r0, 0x40e(r3)
    cmpwi r0, 0x2
    bne lbl_800D0EA8
    li r31, 0x0
lbl_800D0EA8:
    mr r3, r31
    li r4, 0xa
    li r5, 0x10
    bl fn_80029F34
    cmpwi r3, 0x0
    beq lbl_800D0EC8
    li r3, 0x1
    b lbl_800D0EE0
lbl_800D0EC8:
    mr r3, r31
    li r4, 0xa
    li r5, 0x1
    bl fn_8002A280
    cntlzw r0, r3
    srwi r3, r0, 5
lbl_800D0EE0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D0EF4() {
    nofralloc
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lha r5, 0x152(r3)
    cmpwi r5, 0x2
    bne lbl_800D0F1C
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x0(r3)
    lwz r6, 0xc(r3)
    b lbl_800D0F38
lbl_800D0F1C:
    lha r0, 0x40e(r3)
    cmpwi r0, 0x2
    bne lbl_800D0F38
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x4(r3)
    lwz r6, 0xc(r3)
lbl_800D0F38:
    lis r3, 0x800
    addi r3, r3, 0x8
    b lbl_800D0F60
lbl_800D0F44:
    lwz r4, 0x0(r6)
    lwz r0, 0x148(r4)
    and. r0, r0, r3
    beq lbl_800D0F5C
    li r3, -0x1
    blr
lbl_800D0F5C:
    lwz r6, 0xc(r6)
lbl_800D0F60:
    cmplwi r6, 0x0
    bne lbl_800D0F44
    cmpwi r5, 0x2
    bne lbl_800D0F84
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x4(r3)
    lwz r6, 0xc(r3)
    b lbl_800D0FC8
lbl_800D0F84:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lha r0, 0x40e(r3)
    cmpwi r0, 0x2
    bne lbl_800D0FC8
    lis r3, lbl_802261C8@ha
    addi r3, r3, lbl_802261C8@l
    lwz r3, 0x0(r3)
    lwz r6, 0xc(r3)
    b lbl_800D0FC8
lbl_800D0FAC:
    lwz r3, 0x0(r6)
    lwz r0, 0x0(r3)
    clrlwi. r0, r0, 31
    bne lbl_800D0FC4
    lwz r3, 0x4(r3)
    blr
lbl_800D0FC4:
    lwz r6, 0xc(r6)
lbl_800D0FC8:
    cmplwi r6, 0x0
    bne lbl_800D0FAC
    li r3, -0x1
    blr
}

asm void fn_800D0FD8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_802261D8@ha
    stw r0, 0x14(r1)
    addi r5, r4, lbl_802261D8@l
    stw r31, 0xc(r1)
    mr r31, r3
    li r3, -0x1
    stw r30, 0x8(r1)
    lha r0, 0x152(r5)
    cmpwi r0, 0x2
    bne lbl_800D1018
    lis r4, lbl_802261C8@ha
    lwz r5, 0x2220(r5)
    lwz r30, lbl_802261C8@l(r4)
    b lbl_800D1028
lbl_800D1018:
    lis r4, lbl_802261C8@ha
    lwz r5, 0x2224(r5)
    addi r4, r4, lbl_802261C8@l
    lwz r30, 0x4(r4)
lbl_800D1028:
    lwz r4, 0x0(r31)
    rlwinm. r0, r4, 0, 21, 21
    beq lbl_800D106C
    lwz r0, 0x10(r31)
    clrlwi. r0, r0, 31
    beq lbl_800D106C
    li r3, 0x1
    bl fn_800E3224
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 26, 27
    beq lbl_800D1064
    mr r3, r31
    mr r4, r30
    li r5, 0x1
    bl fn_80035764
lbl_800D1064:
    li r3, 0x5
    b lbl_800D10D0
lbl_800D106C:
    lwz r0, 0x0(r5)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_800D10D0
    rlwinm. r0, r4, 0, 26, 27
    beq lbl_800D1098
    li r3, 0x0
    bl fn_800E3224
    mr r3, r31
    mr r4, r30
    li r5, 0x1
    bl fn_800355E8
lbl_800D1098:
    lwz r0, 0x0(r31)
    ori r0, r0, 0x400
    stw r0, 0x0(r31)
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_800D10B8
    li r0, 0x2
    stw r0, 0x10(r31)
lbl_800D10B8:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_800D10CC
    li r0, 0x1
    stw r0, 0x10(r31)
lbl_800D10CC:
    li r3, 0x5
lbl_800D10D0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D10E8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    li r31, -0x1
    lwz r0, 0x8(r3)
    cmpwi r0, 0x5
    beq lbl_800D1148
    bge lbl_800D1118
    cmpwi r0, 0x3
    bge lbl_800D112C
    b lbl_800D1148
lbl_800D1118:
    cmpwi r0, 0xd
    bge lbl_800D1148
    cmpwi r0, 0x7
    bge lbl_800D1148
    b lbl_800D1140
lbl_800D112C:
    li r4, 0x1
    bl fn_800D0FD8
    mr. r31, r3
    blt lbl_800D1148
    b lbl_800D114C
lbl_800D1140:
    li r4, 0x1
    bl fn_800D0FD8
lbl_800D1148:
    mr r3, r31
lbl_800D114C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D1160() {
    nofralloc
    lis r3, lbl_802261D8@ha
    li r0, 0x0
    addi r4, r3, lbl_802261D8@l
    li r3, 0x0
    lwz r4, 0x221c(r4)
    stw r0, 0x38(r4)
    blr
}

asm void fn_800D117C() {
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
    stmw r26, 0x38(r1)
    lwz r3, 0x0(r3)
    lis r4, lbl_80242848@ha
    addi r31, r4, lbl_80242848@l
    lfs f28, lbl_80279BB8(r2)
    lwz r8, 0xc0(r3)
    mr r30, r31
    lwz r7, 0x20(r31)
    li r29, 0x0
    lwz r6, 0x24(r31)
    lis r28, 0x4330
    lwz r5, 0x28(r31)
    lwz r4, 0x0(r31)
    lwz r3, 0x2c(r31)
    lwz r0, 0x4(r31)
    add r27, r5, r4
    stw r8, 0x34(r31)
    lfs f30, lbl_80279BBC(r2)
    add r26, r3, r0
    sth r7, 0x6c(r31)
    lfd f31, lbl_80279BC0(r2)
    sth r6, 0x6e(r31)
lbl_800D1200:
    fmuls f29, f30, f28
    fmr f1, f29
    bl cos
    lwz r3, 0x80(r30)
    xoris r0, r27, 0x8000
    stw r28, 0x8(r1)
    xoris r3, r3, 0x8000
    stw r3, 0xc(r1)
    lfd f0, 0x8(r1)
    stw r0, 0x14(r1)
    fsub f2, f0, f31
    stw r28, 0x10(r1)
    lfd f0, 0x10(r1)
    fsub f0, f0, f31
    fmadd f0, f2, f1, f0
    fmr f1, f29
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r0, 0x1c(r1)
    stw r0, 0x78(r31)
    bl sin
    lwz r3, 0x80(r30)
    xoris r0, r26, 0x8000
    stw r28, 0x20(r1)
    xoris r4, r3, 0x8000
    lbz r3, 0x15(r31)
    stw r4, 0x24(r1)
    lwz r4, 0x1c(r31)
    lfd f0, 0x20(r1)
    stw r0, 0x2c(r1)
    fsub f2, f0, f31
    stw r28, 0x28(r1)
    lfd f0, 0x28(r1)
    fsub f0, f0, f31
    fmadd f0, f2, f1, f0
    fctiwz f0, f0
    stfd f0, 0x30(r1)
    lwz r0, 0x34(r1)
    stw r0, 0x7c(r31)
    lfs f0, 0x90(r30)
    fadds f28, f28, f0
    stfs f28, 0x44(r31)
    bl init_tpl
    lwz r0, 0x30(r31)
    lhz r3, 0x16(r31)
    lbz r4, 0x18(r31)
    clrlwi r5, r0, 24
    clrlwi r3, r3, 24
    bl fn_80084C84
    lwz r3, 0x78(r31)
    lwz r0, 0x7c(r31)
    extsh r3, r3
    extsh r4, r0
    bl fn_80084BB4
    lha r3, 0x6c(r31)
    lha r4, 0x6e(r31)
    bl set_tex_stretch
    li r3, 0x0
    bl fn_80084B8C
    lwz r3, 0x34(r31)
    bl set_rgba
    lfs f1, 0x38(r31)
    bl fn_80084AB0
    lfs f1, 0x3c(r31)
    li r3, 0x200
    bl fn_800849F4
    lfs f1, 0x40(r31)
    li r3, 0x400
    bl fn_800849F4
    lfs f1, 0x44(r31)
    li r3, 0x800
    bl fn_800849F4
    addi r3, r31, 0x48
    bl fn_800849CC
    lwz r3, 0x68(r31)
    bl fn_80084C0C
    bl fn_800849C0
    addi r29, r29, 0x1
    lwz r27, 0x78(r31)
    cmpwi r29, 0x14
    lwz r26, 0x7c(r31)
    addi r30, r30, 0x18
    blt lbl_800D1200
    psq_l f31, 0x88(r1), 0, 0
    lfd f31, 0x80(r1)
    psq_l f30, 0x78(r1), 0, 0
    lfd f30, 0x70(r1)
    psq_l f29, 0x68(r1), 0, 0
    lfd f29, 0x60(r1)
    psq_l f28, 0x58(r1), 0, 0
    lfd f28, 0x50(r1)
    lmw r26, 0x38(r1)
    lwz r0, 0x94(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void fn_800D1380() {
    nofralloc
    lis r3, lbl_80242848@ha
    addi r4, r3, lbl_80242848@l
    lwz r5, 0x8(r4)
    mulli r0, r5, 0x18
    add r3, r4, r0
    lfs f1, 0x90(r3)
    lfs f0, 0x94(r3)
    fcmpu cr0, f1, f0
    beq lbl_800D140C
    lfs f0, 0xc(r4)
    fadds f0, f1, f0
    stfs f0, 0x90(r3)
    lfs f0, 0x90(r3)
    lfs f1, 0x94(r3)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    addi r3, r3, 0x90
    bne lbl_800D140C
    stfs f1, 0x0(r3)
    lwz r3, 0x8(r4)
    cmpwi r3, 0x13
    bge lbl_800D140C
    addi r0, r3, 0x1
    cmpwi r0, 0xa
    stw r0, 0x8(r4)
    blt lbl_800D13FC
    lfs f1, 0xc(r4)
    lfs f0, lbl_80279BC8(r2)
    fadds f0, f1, f0
    stfs f0, 0xc(r4)
    b lbl_800D140C
lbl_800D13FC:
    lfs f1, 0xc(r4)
    lfs f0, lbl_80279BCC(r2)
    fadds f0, f1, f0
    stfs f0, 0xc(r4)
lbl_800D140C:
    addi r5, r5, 0x1
    subfic r0, r5, 0x14
    mtctr r0
    cmpwi r5, 0x14
    bgelr
lbl_800D1420:
    bdnz lbl_800D1420
    blr
}

asm void fn_800D1428() {
    nofralloc
    li r5, 0x0
    lis r4, lbl_80242848@ha
    stwu r5, lbl_80242848@l(r4)
    lis r3, lbl_80210930@ha
    lfs f0, lbl_80279BD0(r2)
    li r0, 0x4
    addi r3, r3, lbl_80210930@l
    stw r5, 0x4(r4)
    stw r5, 0x8(r4)
    stfs f0, 0xc(r4)
    mtctr r0
lbl_800D1454:
    lwz r5, 0x0(r3)
    lwz r0, 0x4(r3)
    stw r5, 0x80(r4)
    lwz r5, 0x8(r3)
    stw r0, 0x84(r4)
    lwz r0, 0xc(r3)
    stw r5, 0x88(r4)
    lwz r5, 0x10(r3)
    stw r0, 0x8c(r4)
    lwz r0, 0x14(r3)
    stw r5, 0x90(r4)
    lwz r5, 0x18(r3)
    stw r0, 0x94(r4)
    lwz r0, 0x1c(r3)
    stw r5, 0x98(r4)
    lwz r5, 0x20(r3)
    stw r0, 0x9c(r4)
    lwz r0, 0x24(r3)
    stw r5, 0xa0(r4)
    lwz r5, 0x28(r3)
    stw r0, 0xa4(r4)
    lwz r0, 0x2c(r3)
    stw r5, 0xa8(r4)
    lwz r5, 0x30(r3)
    stw r0, 0xac(r4)
    lwz r0, 0x34(r3)
    stw r5, 0xb0(r4)
    lwz r5, 0x38(r3)
    stw r0, 0xb4(r4)
    lwz r0, 0x3c(r3)
    stw r5, 0xb8(r4)
    lwz r5, 0x40(r3)
    stw r0, 0xbc(r4)
    lwz r0, 0x44(r3)
    stw r5, 0xc0(r4)
    lwz r5, 0x48(r3)
    stw r0, 0xc4(r4)
    lwz r0, 0x4c(r3)
    stw r5, 0xc8(r4)
    lwz r5, 0x50(r3)
    stw r0, 0xcc(r4)
    lwz r0, 0x54(r3)
    stw r5, 0xd0(r4)
    lwz r5, 0x58(r3)
    stw r0, 0xd4(r4)
    lwz r0, 0x5c(r3)
    stw r5, 0xd8(r4)
    lwz r5, 0x60(r3)
    stw r0, 0xdc(r4)
    lwz r0, 0x64(r3)
    stw r5, 0xe0(r4)
    lwz r5, 0x68(r3)
    stw r0, 0xe4(r4)
    lwz r0, 0x6c(r3)
    stw r5, 0xe8(r4)
    lwz r5, 0x70(r3)
    stw r0, 0xec(r4)
    lwz r0, 0x74(r3)
    addi r3, r3, 0x78
    stw r5, 0xf0(r4)
    stw r0, 0xf4(r4)
    addi r4, r4, 0x78
    bdnz lbl_800D1454
    blr
}

asm void fn_800D1554() {
    nofralloc
    mulli r3, r3, 0x90
    lwz r4, lbl_802772F0(r13)
    addi r0, r3, 0xbc
    lwzx r3, r4, r0
    blr
}

asm void fn_800D1568() {
    nofralloc
    mulli r6, r3, 0x90
    lis r4, 0x51ec
    lwz r7, lbl_802772F0(r13)
    slwi r0, r3, 2
    subi r5, r4, 0x7ae1
    addi r8, r6, 0x34
    add r8, r7, r8
    add r6, r7, r0
    lwz r4, 0x80(r8)
    li r3, 0x0
    lwz r0, 0x78(r8)
    mulli r4, r4, 0x3c
    lwz r6, 0x4(r6)
    mulhw r4, r5, r4
    srawi r4, r4, 5
    srwi r5, r4, 31
    add r4, r4, r5
    cmpw r4, r0
    bgt lbl_800D15BC
    li r3, 0x1
    blr
lbl_800D15BC:
    lwz r0, 0x260(r6)
    cmpwi r0, -0x1
    bnelr
    li r3, 0x2
    blr
}

asm void fn_800D15D0() {
    nofralloc
    mulli r3, r3, 0x90
    lwz r0, lbl_802772F0(r13)
    addi r4, r3, 0xd84
    add r4, r0, r4
    lwz r3, 0x78(r4)
    lwz r4, 0x80(r4)
    cmpw r3, r4
    blt lbl_800D15F8
    li r3, 0x4
    blr
lbl_800D15F8:
    mulli r0, r4, 0x4b
    mulli r3, r3, 0x64
    cmpw r0, r3
    bgt lbl_800D1610
    li r3, 0x3
    blr
lbl_800D1610:
    mulli r0, r4, 0x32
    cmpw r0, r3
    bgt lbl_800D1624
    li r3, 0x2
    blr
lbl_800D1624:
    mulli r0, r4, 0x19
    cmpw r0, r3
    bgt lbl_800D1638
    li r3, 0x1
    blr
lbl_800D1638:
    li r3, 0x0
    blr
}

asm void fn_800D1640() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    lwz r7, 0x0(r3)
    lwz r6, lbl_802772F0(r13)
    lwz r3, 0xec(r7)
    rlwinm r0, r3, 2, 22, 29
    clrlwi r4, r3, 24
    add r3, r6, r0
    mulli r5, r4, 0x90
    lwz r30, 0x4(r3)
    cmplwi r30, 0x0
    addi r31, r5, 0x34
    add r31, r6, r31
    beq lbl_800D173C
    lwz r0, 0x88(r31)
    cmpwi r0, 0x0
    beq lbl_800D173C
    lwz r0, 0x64(r31)
    stw r0, 0x6c(r31)
    lwz r0, 0x68(r31)
    stw r0, 0x70(r31)
    lwz r0, 0x88(r31)
    cmpwi r0, 0x2
    bne lbl_800D16C4
    lhz r0, 0x84(r31)
    mulli r0, r0, 0x3f
    oris r0, r0, 0xffff
    ori r0, r0, 0xff00
    stw r0, 0x28(r31)
    b lbl_800D16CC
lbl_800D16C4:
    lwz r0, 0xc0(r7)
    stw r0, 0x28(r31)
lbl_800D16CC:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_800D1720
    lhz r3, 0x84(r31)
    subi r0, r3, 0x1
    sth r0, 0x84(r31)
    lhz r0, 0x84(r31)
    cmplwi r0, 0x0
    bne lbl_800D1728
    lwz r0, 0x88(r31)
    cmpwi r0, 0x2
    bne lbl_800D170C
    li r0, 0x0
    stw r0, 0x88(r31)
    b lbl_800D1728
lbl_800D170C:
    li r3, 0x2
    li r0, 0x4
    stw r3, 0x88(r31)
    sth r0, 0x84(r31)
    b lbl_800D1728
lbl_800D1720:
    mr r3, r31
    bl fn_800D1754
lbl_800D1728:
    lwz r0, 0x260(r30)
    cmpwi r0, -0x1
    beq lbl_800D173C
    addi r3, r31, 0x4
    bl fn_800D9244
lbl_800D173C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D1754() {
    nofralloc
    stwu r1, -0x1a0(r1)
    mflr r0
    stw r0, 0x1a4(r1)
    stfd f31, 0x190(r1)
    psq_st f31, 0x198(r1), 0, 0
    stfd f30, 0x180(r1)
    psq_st f30, 0x188(r1), 0, 0
    stmw r27, 0x16c(r1)
    lwz r5, lbl_802772F0(r13)
    rlwinm r0, r4, 2, 22, 29
    mr r29, r3
    add r3, r5, r0
    lwz r30, 0x4(r3)
    cmplwi r30, 0x0
    beq lbl_800D1B14
    lbz r0, 0x74(r29)
    extsb r0, r0
    cmpwi r0, 0x2
    bge lbl_800D1B14
    cmpwi r0, 0x0
    bge lbl_800D17AC
    b lbl_800D1B14
lbl_800D17AC:
    lwz r3, 0x78(r29)
    lis r4, 0x4330
    lwz r0, 0x80(r29)
    xoris r5, r3, 0x8000
    lwz r6, 0x14(r29)
    xoris r3, r0, 0x8000
    stw r5, 0x12c(r1)
    xoris r0, r6, 0x8000
    lfd f3, lbl_80279BC0(r2)
    stw r4, 0x128(r1)
    lfs f1, lbl_80279BCC(r2)
    lfd f0, 0x128(r1)
    stw r3, 0x134(r1)
    fsubs f2, f0, f3
    stw r4, 0x130(r1)
    lfd f0, 0x130(r1)
    stw r0, 0x13c(r1)
    fsubs f0, f0, f3
    stw r4, 0x138(r1)
    fdivs f31, f2, f0
    lfd f0, 0x138(r1)
    fsubs f2, f0, f3
    fsubs f0, f1, f31
    fmuls f3, f2, f0
    fcmpo cr0, f3, f1
    bge lbl_800D1818
    fmr f3, f1
lbl_800D1818:
    xoris r3, r6, 0x8000
    lis r0, 0x4330
    stw r3, 0x144(r1)
    fctiwz f0, f3
    lfd f2, lbl_80279BC0(r2)
    li r3, 0x0
    stw r0, 0x140(r1)
    stfd f0, 0x150(r1)
    lfd f1, 0x140(r1)
    lwz r0, 0x154(r1)
    fsubs f0, f1, f2
    sth r0, 0x60(r29)
    fsubs f0, f0, f3
    lwz r0, 0x18(r29)
    sth r0, 0x62(r29)
    fctiwz f0, f0
    stfd f0, 0x148(r1)
    lwz r31, 0x14c(r1)
    bl fn_8001D71C
    lwz r5, 0x110(r30)
    mr r28, r3
    addi r4, r1, 0xf8
    lwz r5, 0x3c(r5)
    lwz r27, 0xf6c(r5)
    bl HSD_CObjGetViewingMtx
    mr r3, r28
    addi r4, r1, 0x88
    bl fn_800D1BF8
    mr r0, r3
    addi r3, r1, 0x68
    mr r5, r0
    addi r4, r1, 0x88
    bl fn_800D1B6C
    mr r4, r28
    addi r3, r1, 0x48
    bl fn_800D1B38
    addi r3, r1, 0xc8
    bl PSMTXIdentity
    addi r3, r27, 0x44
    addi r4, r1, 0x14
    bl HSD_MtxGetRotation
    lfs f1, lbl_80279BB8(r2)
    addi r3, r1, 0xc8
    lfs f0, lbl_80279BCC(r2)
    addi r4, r1, 0x3c
    stfs f1, 0x18(r1)
    addi r5, r1, 0x14
    addi r6, r1, 0x30
    li r7, 0x0
    stfs f0, 0x3c(r1)
    stfs f0, 0x40(r1)
    stfs f0, 0x44(r1)
    stfs f1, 0x30(r1)
    stfs f1, 0x34(r1)
    stfs f1, 0x38(r1)
    bl HSD_MtxSRT
    addi r3, r27, 0x44
    addi r4, r1, 0xc8
    bl fn_800880B8
    mr r3, r28
    addi r4, r1, 0x3c
    bl HSD_CObjGetEyePosition
    lfs f2, 0x19c(r30)
    addi r3, r1, 0x24
    lfs f0, 0x3c(r1)
    lfs f1, 0x40(r1)
    fsubs f2, f2, f0
    lfs f0, 0x44(r1)
    stfs f2, 0x24(r1)
    lfs f2, 0x1a0(r30)
    fsubs f1, f2, f1
    stfs f1, 0x28(r1)
    lfs f1, 0x1a4(r30)
    fsubs f0, f1, f0
    stfs f0, 0x2c(r1)
    bl fn_80042254
    lwz r4, 0x40(r30)
    mr r28, r3
    lfs f1, 0x19c(r30)
    addi r3, r1, 0x30
    lfs f0, 0x19c(r4)
    fsubs f0, f1, f0
    stfs f0, 0x30(r1)
    lfs f1, 0x1a0(r30)
    lfs f0, 0x1a0(r4)
    fsubs f0, f1, f0
    stfs f0, 0x34(r1)
    lfs f1, 0x1a4(r30)
    lfs f0, 0x1a4(r4)
    fsubs f0, f1, f0
    stfs f0, 0x38(r1)
    bl fn_80042254
    lis r4, 0x4330
    xoris r0, r28, 0x8000
    stw r0, 0x15c(r1)
    xoris r0, r3, 0x8000
    lfd f3, lbl_80279BC0(r2)
    stw r4, 0x158(r1)
    lfs f4, lbl_80279BD4(r2)
    lfd f0, 0x158(r1)
    stw r0, 0x164(r1)
    fsubs f2, f0, f3
    lfs f0, lbl_80279BB8(r2)
    stw r4, 0x160(r1)
    lfd f1, 0x160(r1)
    fmuls f2, f4, f2
    fsubs f1, f1, f3
    fcmpo cr0, f2, f0
    fmuls f1, f4, f1
    bge lbl_800D19D8
    lfs f0, lbl_80279BD8(r2)
    fadds f2, f2, f0
lbl_800D19D8:
    lfs f0, lbl_80279BB8(r2)
    fcmpo cr0, f1, f0
    bge lbl_800D19EC
    lfs f0, lbl_80279BD8(r2)
    fadds f1, f1, f0
lbl_800D19EC:
    fsubs f30, f1, f2
    addi r3, r27, 0x44
    addi r4, r1, 0x3c
    bl maybeLoadBonePosition
    lfs f1, 0x3c(r1)
    addi r3, r1, 0xf8
    lfs f2, 0x40(r1)
    addi r4, r1, 0x68
    lfs f3, 0x44(r1)
    addi r5, r1, 0x48
    addi r6, r1, 0x10
    addi r7, r1, 0xc
    addi r8, r1, 0x8
    bl GXProject
    lfd f0, lbl_80279BE0(r2)
    fcmpo cr0, f30, f0
    bge lbl_800D1A38
    lfs f0, lbl_80279BD8(r2)
    fadds f30, f30, f0
lbl_800D1A38:
    lfs f0, lbl_80279BB8(r2)
    fcmpo cr0, f30, f0
    cror eq, gt, eq
    bne lbl_800D1A60
    lha r3, 0x8c(r29)
    cmpwi r3, 0x14
    bge lbl_800D1A74
    addi r0, r3, 0x4
    sth r0, 0x8c(r29)
    b lbl_800D1A74
lbl_800D1A60:
    lha r3, 0x8c(r29)
    cmpwi r3, -0x14
    ble lbl_800D1A74
    subi r0, r3, 0x4
    sth r0, 0x8c(r29)
lbl_800D1A74:
    lwz r0, 0x4(r29)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_800D1AC4
    lfs f0, 0x10(r1)
    lwz r3, 0x14(r29)
    fctiwz f0, f0
    lha r0, 0x8c(r29)
    srawi r4, r3, 1
    stfd f0, 0x160(r1)
    lwz r3, 0x164(r1)
    add r0, r3, r0
    subf r0, r31, r0
    add r0, r4, r0
    stw r0, 0x64(r29)
    lfs f0, 0xc(r1)
    fctiwz f0, f0
    stfd f0, 0x158(r1)
    lwz r0, 0x15c(r1)
    stw r0, 0x68(r29)
    b lbl_800D1B04
lbl_800D1AC4:
    lfs f0, 0x10(r1)
    lha r0, 0x8c(r29)
    fctiwz f0, f0
    lwz r3, 0x14(r29)
    add r0, r0, r31
    srawi r4, r3, 1
    stfd f0, 0x160(r1)
    lwz r3, 0x164(r1)
    add r0, r3, r0
    subf r0, r4, r0
    stw r0, 0x64(r29)
    lfs f0, 0xc(r1)
    fctiwz f0, f0
    stfd f0, 0x158(r1)
    lwz r0, 0x15c(r1)
    stw r0, 0x68(r29)
lbl_800D1B04:
    stfs f31, 0x54(r29)
    stfs f31, 0x3c(r29)
    lwz r0, 0x78(r29)
    stw r0, 0x7c(r29)
lbl_800D1B14:
    psq_l f31, 0x198(r1), 0, 0
    lfd f31, 0x190(r1)
    psq_l f30, 0x188(r1), 0, 0
    lfd f30, 0x180(r1)
    lmw r27, 0x16c(r1)
    lwz r0, 0x1a4(r1)
    mtlr r0
    addi r1, r1, 0x1a0
    blr
}

asm void fn_800D1B38() {
    nofralloc
    lfs f0, 0xc(r4)
    lfs f1, lbl_80279BB8(r2)
    stfs f0, 0x0(r3)
    lfs f0, lbl_80279BCC(r2)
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

asm void fn_800D1B6C() {
    nofralloc
    cmpwi r5, 0x1
    beq lbl_800D1BBC
    bgelr
    cmpwi r5, 0x0
    bltlr
    lfs f0, lbl_80279BB8(r2)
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
lbl_800D1BBC:
    lfs f0, lbl_80279BCC(r2)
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

asm void fn_800D1BF8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mr r5, r3
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    lbz r0, 0x50(r3)
    cmpwi r0, 0x2
    beq lbl_800D1C54
    bge lbl_800D1C28
    cmpwi r0, 0x1
    bge lbl_800D1C34
    b lbl_800D1CA0
lbl_800D1C28:
    cmpwi r0, 0x4
    bge lbl_800D1CA0
    b lbl_800D1C7C
lbl_800D1C34:
    lfs f1, 0x40(r5)
    mr r3, r4
    lfs f2, 0x44(r5)
    li r31, 0x0
    lfs f3, 0x38(r5)
    lfs f4, 0x3c(r5)
    bl C_MTXPerspective
    b lbl_800D1CA0
lbl_800D1C54:
    lfs f1, 0x40(r5)
    mr r3, r4
    lfs f2, 0x44(r5)
    li r31, 0x0
    lfs f3, 0x48(r5)
    lfs f4, 0x4c(r5)
    lfs f5, 0x38(r5)
    lfs f6, 0x3c(r5)
    bl C_MTXFrustum
    b lbl_800D1CA0
lbl_800D1C7C:
    lfs f1, 0x40(r5)
    mr r3, r4
    lfs f2, 0x44(r5)
    li r31, 0x1
    lfs f3, 0x48(r5)
    lfs f4, 0x4c(r5)
    lfs f5, 0x38(r5)
    lfs f6, 0x3c(r5)
    bl C_MTXOrtho
lbl_800D1CA0:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D1CB8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    lwz r3, 0x0(r3)
    lwz r6, lbl_802772F0(r13)
    lwz r3, 0xec(r3)
    rlwinm r0, r3, 2, 22, 29
    clrlwi r4, r3, 24
    add r3, r6, r0
    mulli r5, r4, 0x90
    lwz r30, 0x4(r3)
    cmplwi r30, 0x0
    addi r31, r5, 0x34
    add r31, r6, r31
    beq lbl_800D1D74
    lwz r0, 0x27c(r30)
    stw r0, 0x80(r31)
    lwz r0, 0x260(r30)
    stw r0, 0x78(r31)
    lwz r0, 0x78(r31)
    cmpwi r0, -0x1
    beq lbl_800D1D4C
    lwz r3, 0x7c(r31)
    cmpw r3, r0
    bge lbl_800D1D38
    li r3, 0x1
    li r0, 0x78
    stw r3, 0x88(r31)
    sth r0, 0x84(r31)
    b lbl_800D1D44
lbl_800D1D38:
    ble lbl_800D1D44
    li r0, 0x0
    stw r0, 0x88(r31)
lbl_800D1D44:
    mr r3, r31
    bl fn_800D1754
lbl_800D1D4C:
    lwz r0, 0x868(r30)
    cmpwi r0, 0x0
    bne lbl_800D1D6C
    lwz r3, 0x130(r30)
    rlwinm. r0, r3, 0, 30, 30
    bne lbl_800D1D6C
    rlwinm. r0, r3, 0, 12, 12
    beq lbl_800D1D74
lbl_800D1D6C:
    li r0, 0x0
    stw r0, 0x88(r31)
lbl_800D1D74:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D1D8C() {
    nofralloc
    clrlwi r0, r3, 24
    lwz r4, lbl_802772F0(r13)
    mulli r3, r0, 0x90
    li r0, 0x0
    addi r3, r3, 0x34
    add r3, r4, r3
    stb r0, 0x74(r3)
    stw r0, 0x88(r3)
    sth r0, 0x84(r3)
    sth r0, 0x8c(r3)
    stw r0, 0x78(r3)
    stw r0, 0x7c(r3)
    blr
}

asm void fn_800D1DC0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    lwz r5, 0x0(r3)
    lwz r4, lbl_802772F0(r13)
    lwz r3, 0xec(r5)
    lwz r0, 0xc0(r5)
    mulli r3, r3, 0x78
    addi r31, r3, 0x19e4
    add r31, r4, r31
    stw r0, 0x2c(r31)
    addi r3, r31, 0x8
    bl fn_800D9378
    lwz r4, 0x70(r31)
    li r8, 0xd4
    lwz r0, 0x74(r31)
    li r9, 0x34
    lbz r3, 0xd(r31)
    extsh r5, r4
    lwz r4, 0x14(r31)
    extsh r6, r0
    lwz r7, 0x2c(r31)
    lis r10, 0xc
    bl fn_800D9B54
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D1E38() {
    nofralloc
    stwu r1, -0x20(r1)
    lis r7, 0x4330
    lfd f4, lbl_80279BC0(r2)
    lwz r3, 0x0(r3)
    lwz r4, lbl_802772F0(r13)
    lwz r0, 0xec(r3)
    stw r7, 0x10(r1)
    clrlwi r0, r0, 24
    lfs f2, lbl_80279BE8(r2)
    mulli r3, r0, 0x78
    stw r7, 0x8(r1)
    stw r7, 0x18(r1)
    addi r3, r3, 0x19e4
    add r3, r4, r3
    lha r0, 0x4(r3)
    lha r4, 0x2(r3)
    xoris r0, r0, 0x8000
    lwz r6, 0x18(r3)
    stw r0, 0x14(r1)
    xoris r8, r4, 0x8000
    srawi r5, r6, 31
    lwz r0, 0x8(r3)
    lfd f0, 0x10(r1)
    xor r4, r5, r6
    stw r8, 0xc(r1)
    subf r4, r5, r4
    fsubs f0, f0, f4
    xoris r4, r4, 0x8000
    lfd f3, 0x8(r1)
    rlwinm. r0, r0, 0, 15, 15
    stw r4, 0x1c(r1)
    fdivs f1, f2, f0
    lfd f0, 0x18(r1)
    fdivs f1, f1, f2
    fsubs f2, f3, f4
    fsubs f0, f0, f4
    fmuls f2, f2, f1
    fmuls f0, f2, f0
    beq lbl_800D1F30
    srawi r4, r6, 31
    fneg f0, f0
    xor r0, r4, r6
    stw r7, 0x18(r1)
    subf r0, r4, r0
    xoris r0, r0, 0x8000
    fctiwz f0, f0
    stw r0, 0x1c(r1)
    lfd f1, 0x18(r1)
    stfd f0, 0x8(r1)
    fsubs f0, f1, f4
    lwz r0, 0xc(r1)
    fmuls f0, f2, f0
    sth r0, 0x64(r3)
    lwz r0, 0x20(r3)
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r4, 0x14(r1)
    add r0, r0, r4
    stw r0, 0x70(r3)
    lwz r0, 0x24(r3)
    stw r0, 0x74(r3)
    b lbl_800D1F84
lbl_800D1F30:
    srawi r4, r6, 31
    fctiwz f0, f0
    xor r0, r4, r6
    stw r7, 0x18(r1)
    subf r0, r4, r0
    xoris r0, r0, 0x8000
    stfd f0, 0x8(r1)
    stw r0, 0x1c(r1)
    lwz r0, 0xc(r1)
    lfd f0, 0x18(r1)
    sth r0, 0x64(r3)
    fsubs f0, f0, f4
    lwz r0, 0x20(r3)
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r4, 0x14(r1)
    subf r0, r4, r0
    stw r0, 0x70(r3)
    lwz r0, 0x24(r3)
    stw r0, 0x74(r3)
lbl_800D1F84:
    lfd f0, lbl_80279BF0(r2)
    fsub f0, f0, f2
    frsp f0, f0
    stfs f0, 0x58(r3)
    stfs f0, 0x40(r3)
    lha r4, 0x2(r3)
    lha r0, 0x4(r3)
    cmpw r4, r0
    bge lbl_800D1FB0
    addi r0, r4, 0x1
    sth r0, 0x2(r3)
lbl_800D1FB0:
    addi r1, r1, 0x20
    blr
}

asm void fn_800D1FB8() {
    nofralloc
    clrlwi r0, r3, 24
    lwz r5, lbl_802772F0(r13)
    mulli r4, r0, 0x78
    li r3, 0x0
    li r0, 0x3c
    addi r4, r4, 0x19e4
    add r4, r5, r4
    sth r3, 0x2(r4)
    sth r0, 0x4(r4)
    blr
}

asm void fn_800D1FE0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r6, 0x0(r3)
    lwz r4, lbl_802772F0(r13)
    lwz r0, 0xec(r6)
    mulli r3, r0, 0x78
    addi r5, r3, 0x1444
    add r5, r4, r5
    lha r0, 0x64(r5)
    cmpwi r0, 0x0
    beq lbl_800D2020
    lwz r0, 0xc0(r6)
    addi r3, r5, 0x8
    stw r0, 0x2c(r5)
    bl fn_800D9378
lbl_800D2020:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D2030() {
    nofralloc
    lwz r3, 0x0(r3)
    lwz r4, lbl_802772F0(r13)
    lwz r0, 0xec(r3)
    clrlwi r0, r0, 24
    mulli r3, r0, 0x78
    addi r3, r3, 0x1444
    add r3, r4, r3
    lwz r0, 0x18(r3)
    sth r0, 0x64(r3)
    lwz r0, 0x1c(r3)
    sth r0, 0x66(r3)
    lwz r0, 0x20(r3)
    stw r0, 0x70(r3)
    lwz r0, 0x24(r3)
    stw r0, 0x74(r3)
    blr
}

asm void fn_800D2070() {
    nofralloc
    clrlwi r0, r3, 24
    lwz r5, lbl_802772F0(r13)
    mulli r4, r0, 0x78
    li r3, 0x0
    li r0, 0x3c
    addi r4, r4, 0x1444
    add r4, r5, r4
    sth r3, 0x2(r4)
    sth r0, 0x4(r4)
    blr
}

asm void fn_800D2098() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    lwz r30, 0x0(r3)
    lwz r0, lbl_802772F0(r13)
    lwz r3, 0xec(r30)
    clrlwi r3, r3, 24
    mulli r4, r3, 0x90
    addi r31, r4, 0xd84
    add r31, r0, r31
    lwz r0, 0x78(r31)
    cmpwi r0, 0x78
    ble lbl_800D2188
    lfs f0, 0x3c(r30)
    lwz r4, 0x64(r31)
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    add r0, r4, r0
    stw r0, 0x6c(r31)
    lfs f0, 0x40(r30)
    lwz r4, 0x68(r31)
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
    add r0, r4, r0
    stw r0, 0x70(r31)
    bl fn_800D15D0
    cmpwi r3, 0x1
    beq lbl_800D2144
    bge lbl_800D212C
    cmpwi r3, 0x0
    bge lbl_800D2138
    b lbl_800D2158
lbl_800D212C:
    cmpwi r3, 0x3
    bge lbl_800D2158
    b lbl_800D2150
lbl_800D2138:
    lis r3, 0x4041
    subi r29, r3, 0x1
    b lbl_800D2158
lbl_800D2144:
    lis r3, 0x40ff
    addi r29, r3, 0x40ff
    b lbl_800D2158
lbl_800D2150:
    lis r3, 0xffff
    addi r29, r3, 0x40ff
lbl_800D2158:
    lwz r0, 0xc0(r30)
    addi r3, r31, 0x4
    stw r0, 0x28(r31)
    bl fn_800D9378
    lwz r0, 0xc0(r30)
    cmplwi r0, 0x0
    beq lbl_800D2188
    li r0, 0x100
    addi r3, r31, 0x4
    stw r0, 0x24(r31)
    stw r29, 0x28(r31)
    bl fn_800D9244
lbl_800D2188:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800D21A4() {
    nofralloc
    stwu r1, -0x20(r1)
    lis r5, 0x4330
    lfd f3, lbl_80279BC0(r2)
    lwz r4, 0x78(r3)
    lwz r0, 0x80(r3)
    xoris r6, r4, 0x8000
    stw r5, 0x8(r1)
    xoris r4, r0, 0x8000
    lwz r7, 0x14(r3)
    stw r6, 0xc(r1)
    xoris r0, r7, 0x8000
    lfs f0, lbl_80279BCC(r2)
    lfd f1, 0x8(r1)
    stw r4, 0x14(r1)
    fsubs f2, f1, f3
    stw r5, 0x10(r1)
    lfd f1, 0x10(r1)
    stw r0, 0x1c(r1)
    fsubs f1, f1, f3
    stw r5, 0x18(r1)
    fdivs f4, f2, f1
    lfd f1, 0x18(r1)
    fsubs f1, f1, f3
    fmuls f3, f1, f4
    fcmpo cr0, f3, f0
    bge lbl_800D2210
    fmr f3, f0
lbl_800D2210:
    lfs f2, lbl_80279BC8(r2)
    fcmpo cr0, f3, f2
    cror eq, lt, eq
    bne lbl_800D2244
    xoris r4, r7, 0x8000
    lis r0, 0x4330
    stw r4, 0x1c(r1)
    fmr f3, f2
    lfd f1, lbl_80279BC0(r2)
    stw r0, 0x18(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f1
    fdivs f4, f2, f0
lbl_800D2244:
    fctiwz f1, f3
    lfs f0, lbl_80279BCC(r2)
    fsubs f0, f0, f4
    stfd f1, 0x18(r1)
    lwz r0, 0x1c(r1)
    sth r0, 0x60(r3)
    lwz r0, 0x1c(r3)
    stw r0, 0x64(r3)
    lwz r0, 0x20(r3)
    stw r0, 0x68(r3)
    stfs f0, 0x54(r3)
    stfs f0, 0x3c(r3)
    addi r1, r1, 0x20
    blr
}

asm void fn_800D227C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, 0x0(r3)
    lwz r6, lbl_802772F0(r13)
    lwz r0, 0xec(r3)
    clrlwi r4, r0, 24
    rlwinm r0, r0, 2, 22, 29
    mulli r5, r4, 0x90
    add r3, r6, r0
    lwz r7, 0x4(r3)
    addi r3, r5, 0xd84
    add r3, r6, r3
    lwz r0, 0x78(r3)
    stw r0, 0x7c(r3)
    lwz r0, 0x28c(r7)
    stw r0, 0x78(r3)
    bl fn_800D21A4
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D22D4() {
    nofralloc
    clrlwi r0, r3, 24
    lwz r5, lbl_802772F0(r13)
    mulli r4, r0, 0x90
    li r3, 0x0
    li r0, 0x3c00
    addi r4, r4, 0xd84
    add r4, r5, r4
    stb r3, 0x74(r4)
    sth r3, 0x84(r4)
    stw r0, 0x7c(r4)
    stw r3, 0x78(r4)
    stw r0, 0x80(r4)
    blr
}

asm void fn_800D2308() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    lwz r30, 0x0(r3)
    lwz r0, lbl_802772F0(r13)
    lwz r3, 0xec(r30)
    clrlwi r3, r3, 24
    mulli r4, r3, 0x90
    addi r31, r4, 0xd84
    add r31, r0, r31
    lwz r0, 0x78(r31)
    cmpwi r0, 0x78
    ble lbl_800D2418
    lfs f0, 0x3c(r30)
    lwz r4, 0x64(r31)
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    add r0, r4, r0
    stw r0, 0x6c(r31)
    lfs f0, 0x40(r30)
    lwz r4, 0x68(r31)
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
    add r0, r4, r0
    stw r0, 0x70(r31)
    bl fn_800D15D0
    cmpwi r3, 0x2
    beq lbl_800D23C8
    bge lbl_800D23A0
    cmpwi r3, 0x0
    beq lbl_800D23B0
    bge lbl_800D23BC
    b lbl_800D23E8
lbl_800D23A0:
    cmpwi r3, 0x4
    beq lbl_800D23E0
    bge lbl_800D23E8
    b lbl_800D23D4
lbl_800D23B0:
    lis r3, 0x2021
    subi r29, r3, 0x3f01
    b lbl_800D23E8
lbl_800D23BC:
    lis r3, 0x2041
    subi r29, r3, 0x7f01
    b lbl_800D23E8
lbl_800D23C8:
    lis r3, 0x2080
    addi r29, r3, 0x40ff
    b lbl_800D23E8
lbl_800D23D4:
    lis r3, 0x20c0
    addi r29, r3, 0x20ff
    b lbl_800D23E8
lbl_800D23E0:
    lis r3, 0xc0c0
    addi r29, r3, 0x40ff
lbl_800D23E8:
    lwz r0, 0xc0(r30)
    addi r3, r31, 0x4
    stw r0, 0x28(r31)
    bl fn_800D9378
    lwz r0, 0xc0(r30)
    cmplwi r0, 0x0
    beq lbl_800D2418
    li r0, 0x100
    addi r3, r31, 0x4
    stw r0, 0x24(r31)
    stw r29, 0x28(r31)
    bl fn_800D9244
lbl_800D2418:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800D2434() {
    nofralloc
    stwu r1, -0x20(r1)
    lis r5, 0x4330
    lfd f3, lbl_80279BC0(r2)
    lwz r4, 0x78(r3)
    lwz r0, 0x80(r3)
    xoris r6, r4, 0x8000
    stw r5, 0x8(r1)
    xoris r4, r0, 0x8000
    lwz r7, 0x14(r3)
    stw r6, 0xc(r1)
    xoris r0, r7, 0x8000
    lfs f0, lbl_80279BCC(r2)
    lfd f1, 0x8(r1)
    stw r4, 0x14(r1)
    fsubs f2, f1, f3
    stw r5, 0x10(r1)
    lfd f1, 0x10(r1)
    stw r0, 0x1c(r1)
    fsubs f1, f1, f3
    stw r5, 0x18(r1)
    fdivs f4, f2, f1
    lfd f1, 0x18(r1)
    fsubs f1, f1, f3
    fmuls f3, f1, f4
    fcmpo cr0, f3, f0
    bge lbl_800D24A0
    fmr f3, f0
lbl_800D24A0:
    lfs f2, lbl_80279BC8(r2)
    fcmpo cr0, f3, f2
    cror eq, lt, eq
    bne lbl_800D24D4
    xoris r4, r7, 0x8000
    lis r0, 0x4330
    stw r4, 0x1c(r1)
    fmr f3, f2
    lfd f1, lbl_80279BC0(r2)
    stw r0, 0x18(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f1
    fdivs f4, f2, f0
lbl_800D24D4:
    fctiwz f0, f3
    stfd f0, 0x18(r1)
    lwz r0, 0x1c(r1)
    sth r0, 0x60(r3)
    lha r0, 0x60(r3)
    cmpwi r0, 0x0
    bgt lbl_800D24F8
    li r0, 0x1
    sth r0, 0x60(r3)
lbl_800D24F8:
    lwz r4, 0x4(r3)
    rlwinm. r0, r4, 0, 7, 7
    beq lbl_800D2520
    lwz r0, 0x1c(r3)
    stw r0, 0x64(r3)
    lwz r0, 0x20(r3)
    stw r0, 0x68(r3)
    stfs f4, 0x4c(r3)
    stfs f4, 0x44(r3)
    b lbl_800D2554
lbl_800D2520:
    rlwinm. r0, r4, 0, 15, 15
    beq lbl_800D253C
    lwz r0, 0x1c(r3)
    stw r0, 0x64(r3)
    lwz r0, 0x20(r3)
    stw r0, 0x68(r3)
    b lbl_800D254C
lbl_800D253C:
    lwz r0, 0x1c(r3)
    stw r0, 0x64(r3)
    lwz r0, 0x20(r3)
    stw r0, 0x68(r3)
lbl_800D254C:
    stfs f4, 0x4c(r3)
    stfs f4, 0x44(r3)
lbl_800D2554:
    addi r1, r1, 0x20
    blr
}

asm void fn_800D255C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, 0x0(r3)
    lwz r6, lbl_802772F0(r13)
    lwz r0, 0xec(r3)
    clrlwi r4, r0, 24
    rlwinm r0, r0, 2, 22, 29
    mulli r5, r4, 0x90
    add r3, r6, r0
    lwz r7, 0x4(r3)
    addi r3, r5, 0xd84
    add r3, r6, r3
    lwz r0, 0x78(r3)
    stw r0, 0x7c(r3)
    lwz r0, 0x28c(r7)
    stw r0, 0x78(r3)
    bl fn_800D2434
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D25B4() {
    nofralloc
    clrlwi r0, r3, 24
    lwz r5, lbl_802772F0(r13)
    mulli r4, r0, 0x90
    li r3, 0x0
    li r0, 0x3c00
    addi r4, r4, 0xd84
    add r4, r5, r4
    stb r3, 0x74(r4)
    sth r3, 0x84(r4)
    stw r0, 0x7c(r4)
    stw r3, 0x78(r4)
    stw r0, 0x80(r4)
    blr
}

asm void fn_800D25E8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r4, 0x0(r3)
    lwz r5, lbl_802772F0(r13)
    lwz r3, 0xec(r4)
    lwz r0, 0xc0(r4)
    clrlwi r4, r3, 24
    rlwinm r3, r3, 2, 22, 29
    mulli r4, r4, 0x8c
    add r3, r5, r3
    lwz r6, 0x4(r3)
    addi r3, r4, 0x6f4
    add r3, r5, r3
    stw r0, 0x40(r3)
    lwz r0, 0x260(r6)
    cmpwi r0, -0x1
    beq lbl_800D2638
    addi r3, r3, 0x1c
    bl fn_800D9378
lbl_800D2638:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D2648() {
    nofralloc
    stwu r1, -0x30(r1)
    lis r4, 0x4330
    lfd f3, lbl_80279BC0(r2)
    lwz r5, 0x4(r3)
    lwz r0, 0x14(r3)
    xoris r5, r5, 0x8000
    stw r4, 0x8(r1)
    xoris r0, r0, 0x8000
    lfs f0, lbl_80279BF8(r2)
    stw r5, 0xc(r1)
    lfd f1, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f2, f1, f3
    stw r4, 0x10(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f3
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    ble lbl_800D2698
    fmr f1, f0
lbl_800D2698:
    lwz r4, 0x2c(r3)
    lis r0, 0x4330
    lfs f0, lbl_80279BCC(r2)
    xoris r4, r4, 0x8000
    stw r0, 0x18(r1)
    lfd f2, lbl_80279BC0(r2)
    fsubs f3, f0, f1
    stw r4, 0x1c(r1)
    lfs f0, lbl_80279BC8(r2)
    lfd f1, 0x18(r1)
    fsubs f1, f1, f2
    fmuls f1, f1, f3
    fcmpo cr0, f1, f0
    bge lbl_800D26D4
    fmr f1, f0
lbl_800D26D4:
    fctiwz f0, f1
    stfd f0, 0x20(r1)
    lwz r0, 0x24(r1)
    sth r0, 0x78(r3)
    lwz r0, 0x30(r3)
    sth r0, 0x7a(r3)
    lha r0, 0x78(r3)
    cmpwi r0, 0x0
    bge lbl_800D2700
    li r0, 0x0
    sth r0, 0x78(r3)
lbl_800D2700:
    lwz r0, 0x34(r3)
    stw r0, 0x84(r3)
    lwz r0, 0x38(r3)
    stw r0, 0x88(r3)
    stfs f3, 0x64(r3)
    stfs f3, 0x5c(r3)
    lwz r0, 0xc(r3)
    stw r0, 0x10(r3)
    addi r1, r1, 0x30
    blr
}

asm void fn_800D2728() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, 0x0(r3)
    lwz r6, lbl_802772F0(r13)
    lwz r0, 0xec(r3)
    clrlwi r4, r0, 24
    rlwinm r0, r0, 2, 22, 29
    add r3, r6, r0
    lwz r7, 0x4(r3)
    mulli r5, r4, 0x8c
    lwz r0, 0x260(r7)
    addi r3, r5, 0x6f4
    add r3, r6, r3
    stw r0, 0xc(r3)
    lwz r5, 0x128(r7)
    rlwinm. r0, r5, 0, 14, 16
    beq lbl_800D2778
    rlwinm. r0, r5, 0, 13, 13
    beq lbl_800D2798
lbl_800D2778:
    lwz r0, 0xc(r3)
    lwz r5, 0x4(r3)
    cmpw r0, r5
    ble lbl_800D2794
    addi r0, r5, 0x2
    stw r0, 0x4(r3)
    b lbl_800D2798
lbl_800D2794:
    stw r0, 0x4(r3)
lbl_800D2798:
    bl fn_800D2648
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D27AC() {
    nofralloc
    clrlwi r0, r3, 24
    lwz r5, lbl_802772F0(r13)
    mulli r4, r0, 0x8c
    rlwinm r3, r3, 2, 22, 29
    li r0, 0x0
    add r3, r5, r3
    addi r4, r4, 0x6f4
    lwz r3, 0x4(r3)
    add r4, r5, r4
    stw r0, 0x10(r4)
    stw r0, 0xc(r4)
    stw r0, 0x4(r4)
    lwz r0, 0x27c(r3)
    stw r0, 0x14(r4)
    blr
}

asm void fn_800D27E8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    lwz r7, 0x0(r3)
    lwz r5, lbl_802772F0(r13)
    lwz r3, 0xec(r7)
    lwz r0, 0xc0(r7)
    clrlwi r4, r3, 24
    rlwinm r3, r3, 2, 22, 29
    mulli r4, r4, 0x8c
    add r3, r5, r3
    lwz r6, 0x4(r3)
    addi r4, r4, 0x6f4
    add r4, r5, r4
    stw r0, 0x40(r4)
    lwz r0, 0x18(r7)
    cmpwi r0, -0x1
    beq lbl_800D286C
    lfs f0, 0x3c(r7)
    lwz r3, 0x7c(r4)
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    add r0, r3, r0
    stw r0, 0x84(r4)
    lfs f0, 0x40(r7)
    lwz r3, 0x80(r4)
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
    add r0, r3, r0
    stw r0, 0x88(r4)
    b lbl_800D287C
lbl_800D286C:
    lwz r0, 0x7c(r4)
    stw r0, 0x84(r4)
    lwz r0, 0x80(r4)
    stw r0, 0x88(r4)
lbl_800D287C:
    lwz r0, 0x260(r6)
    cmpwi r0, -0x1
    beq lbl_800D2890
    addi r3, r4, 0x1c
    bl fn_800D9378
lbl_800D2890:
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800D28A0() {
    nofralloc
    stwu r1, -0x40(r1)
    lis r4, 0x4330
    lfd f3, lbl_80279BC0(r2)
    lwz r5, 0x4(r3)
    lwz r0, 0x14(r3)
    xoris r5, r5, 0x8000
    stw r4, 0x8(r1)
    xoris r0, r0, 0x8000
    lfs f0, lbl_80279BF8(r2)
    stw r5, 0xc(r1)
    lfd f1, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f2, f1, f3
    stw r4, 0x10(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f3
    fdivs f3, f2, f1
    fcmpo cr0, f3, f0
    ble lbl_800D28F0
    fmr f3, f0
lbl_800D28F0:
    lwz r4, 0x2c(r3)
    lis r0, 0x4330
    stw r0, 0x18(r1)
    xoris r0, r4, 0x8000
    lfd f2, lbl_80279BC0(r2)
    stw r0, 0x1c(r1)
    lfs f0, lbl_80279BB8(r2)
    lfd f1, 0x18(r1)
    fsubs f1, f1, f2
    fmuls f4, f1, f3
    fcmpo cr0, f4, f0
    bge lbl_800D2924
    fmr f4, f0
lbl_800D2924:
    xoris r4, r4, 0x8000
    lis r0, 0x4330
    stw r4, 0x2c(r1)
    fctiwz f2, f4
    lfd f1, lbl_80279BC0(r2)
    stw r0, 0x28(r1)
    lfd f0, 0x28(r1)
    stfd f2, 0x20(r1)
    fsubs f0, f0, f1
    lwz r4, 0x24(r1)
    fsubs f0, f0, f4
    fctiwz f0, f0
    stfd f0, 0x30(r1)
    lwz r0, 0x34(r1)
    sth r0, 0x78(r3)
    lwz r0, 0x30(r3)
    sth r0, 0x7a(r3)
    lwz r0, 0x1c(r3)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_800D298C
    lwz r0, 0x34(r3)
    subf r0, r4, r0
    stw r0, 0x7c(r3)
    lwz r0, 0x38(r3)
    stw r0, 0x80(r3)
    b lbl_800D29A0
lbl_800D298C:
    lwz r0, 0x34(r3)
    add r0, r0, r4
    stw r0, 0x7c(r3)
    lwz r0, 0x38(r3)
    stw r0, 0x80(r3)
lbl_800D29A0:
    lha r0, 0x78(r3)
    cmpwi r0, 0x1
    bgt lbl_800D29B4
    li r0, 0x2
    sth r0, 0x78(r3)
lbl_800D29B4:
    stfs f3, 0x6c(r3)
    stfs f3, 0x54(r3)
    lwz r0, 0xc(r3)
    stw r0, 0x10(r3)
    addi r1, r1, 0x40
    blr
}

asm void fn_800D29CC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, 0x0(r3)
    lwz r6, lbl_802772F0(r13)
    lwz r0, 0xec(r3)
    clrlwi r4, r0, 24
    rlwinm r0, r0, 2, 22, 29
    add r3, r6, r0
    lwz r7, 0x4(r3)
    mulli r5, r4, 0x8c
    lwz r0, 0x260(r7)
    addi r3, r5, 0x6f4
    add r3, r6, r3
    stw r0, 0xc(r3)
    lwz r5, 0x128(r7)
    rlwinm. r0, r5, 0, 14, 16
    beq lbl_800D2A1C
    rlwinm. r0, r5, 0, 13, 13
    beq lbl_800D2A3C
lbl_800D2A1C:
    lwz r0, 0xc(r3)
    lwz r5, 0x4(r3)
    cmpw r0, r5
    ble lbl_800D2A38
    addi r0, r5, 0x2
    stw r0, 0x4(r3)
    b lbl_800D2A3C
lbl_800D2A38:
    stw r0, 0x4(r3)
lbl_800D2A3C:
    bl fn_800D28A0
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D2A50() {
    nofralloc
    clrlwi r0, r3, 24
    lwz r5, lbl_802772F0(r13)
    mulli r4, r0, 0x8c
    rlwinm r3, r3, 2, 22, 29
    li r0, 0x0
    add r3, r5, r3
    addi r4, r4, 0x6f4
    lwz r3, 0x4(r3)
    add r4, r5, r4
    stw r0, 0x10(r4)
    stw r0, 0xc(r4)
    stw r0, 0x4(r4)
    lwz r0, 0x27c(r3)
    stw r0, 0x14(r4)
    blr
}

asm void fn_800D2A8C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    lwz r7, 0x0(r3)
    lwz r5, lbl_802772F0(r13)
    lwz r3, 0xec(r7)
    lwz r0, 0xc0(r7)
    clrlwi r4, r3, 24
    rlwinm r3, r3, 2, 22, 29
    mulli r4, r4, 0x90
    add r3, r5, r3
    lwz r6, 0x4(r3)
    addi r4, r4, 0x34
    add r4, r5, r4
    stw r0, 0x28(r4)
    lfs f0, 0x3c(r7)
    lwz r3, 0x64(r4)
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    add r0, r3, r0
    stw r0, 0x6c(r4)
    lfs f0, 0x40(r7)
    lwz r3, 0x68(r4)
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
    add r0, r3, r0
    stw r0, 0x70(r4)
    lwz r0, 0x260(r6)
    cmpwi r0, -0x1
    beq lbl_800D2B20
    lha r0, 0x60(r4)
    cmpwi r0, 0x0
    beq lbl_800D2B20
    addi r3, r4, 0x4
    bl fn_800D9378
lbl_800D2B20:
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800D2B30() {
    nofralloc
    stwu r1, -0x30(r1)
    lis r4, 0x4330
    lfd f3, lbl_80279BC0(r2)
    lwz r5, 0x78(r3)
    lwz r0, 0x80(r3)
    xoris r5, r5, 0x8000
    stw r4, 0x8(r1)
    xoris r0, r0, 0x8000
    lfs f0, lbl_80279BF8(r2)
    stw r5, 0xc(r1)
    lfd f1, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f2, f1, f3
    stw r4, 0x10(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f3
    fdivs f1, f2, f1
    fcmpo cr0, f1, f0
    ble lbl_800D2B80
    fmr f1, f0
lbl_800D2B80:
    lwz r4, 0x14(r3)
    lis r0, 0x4330
    lfs f0, lbl_80279BCC(r2)
    xoris r4, r4, 0x8000
    stw r0, 0x18(r1)
    lfd f2, lbl_80279BC0(r2)
    fsubs f3, f0, f1
    stw r4, 0x1c(r1)
    lfs f0, lbl_80279BC8(r2)
    lfd f1, 0x18(r1)
    fsubs f1, f1, f2
    fmuls f1, f1, f3
    fcmpo cr0, f1, f0
    bge lbl_800D2BBC
    fmr f1, f0
lbl_800D2BBC:
    fctiwz f0, f1
    stfd f0, 0x20(r1)
    lwz r0, 0x24(r1)
    sth r0, 0x60(r3)
    lwz r0, 0x18(r3)
    sth r0, 0x62(r3)
    lwz r0, 0x1c(r3)
    stw r0, 0x64(r3)
    lwz r0, 0x20(r3)
    stw r0, 0x68(r3)
    stfs f3, 0x4c(r3)
    stfs f3, 0x44(r3)
    lwz r0, 0x78(r3)
    stw r0, 0x7c(r3)
    addi r1, r1, 0x30
    blr
}

asm void fn_800D2BFC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    li r0, 0x0
    stw r31, 0xc(r1)
    lwz r3, 0x0(r3)
    lwz r6, lbl_802772F0(r13)
    lwz r3, 0xec(r3)
    clrlwi r4, r3, 24
    rlwinm r3, r3, 2, 22, 29
    mulli r5, r4, 0x90
    add r3, r6, r3
    lwz r3, 0x4(r3)
    addi r31, r5, 0x34
    add r31, r6, r31
    stw r0, 0x88(r31)
    lwz r0, 0x260(r3)
    stw r0, 0x78(r31)
    lwz r3, 0x78(r31)
    cmpwi r3, -0x1
    beq lbl_800D2C6C
    lwz r0, 0x7c(r31)
    cmpw r0, r3
    beq lbl_800D2C6C
    mr r3, r31
    bl fn_800D2B30
    li r0, 0x1
    stw r0, 0x88(r31)
lbl_800D2C6C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D2C80() {
    nofralloc
    clrlwi r0, r3, 24
    lwz r6, lbl_802772F0(r13)
    mulli r5, r0, 0x90
    rlwinm r0, r3, 2, 22, 29
    li r4, 0x0
    add r3, r6, r0
    addi r5, r5, 0x34
    lwz r7, 0x4(r3)
    add r5, r6, r5
    li r3, 0x3b
    stb r4, 0x74(r5)
    li r0, 0x1
    sth r3, 0x84(r5)
    stw r4, 0x78(r5)
    stw r4, 0x7c(r5)
    lwz r3, 0x27c(r7)
    stw r3, 0x80(r5)
    stb r0, 0x74(r5)
    lwz r0, 0x27c(r7)
    stw r0, 0x80(r5)
    stw r0, 0x78(r5)
    stw r0, 0x7c(r5)
    blr
}

asm void fn_800D2CDC() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    stw r30, 0x48(r1)
    lwz r31, 0x0(r3)
    lis r3, lbl_80242798@ha
    addi r3, r3, lbl_80242798@l
    lwz r4, 0xec(r31)
    lwz r0, 0x10(r31)
    clrlwi r4, r4, 24
    mulli r4, r4, 0x58
    clrlwi. r0, r0, 31
    add r30, r3, r4
    beq lbl_800D302C
    lwz r0, 0xf0(r31)
    cmpwi r0, 0x3
    beq lbl_800D2E34
    bge lbl_800D2D38
    cmpwi r0, 0x1
    beq lbl_800D2D44
    bge lbl_800D2D84
    b lbl_800D333C
lbl_800D2D38:
    cmpwi r0, 0x5
    bge lbl_800D333C
    b lbl_800D2F54
lbl_800D2D44:
    lfs f1, 0x3c(r31)
    li r3, 0x87
    lfs f0, 0x40(r31)
    li r8, -0x21
    fctiwz f1, f1
    lwz r4, 0x8(r31)
    fctiwz f0, f0
    lwz r7, 0xc0(r31)
    li r9, 0x34
    lis r10, 0xc
    stfd f1, 0x18(r1)
    stfd f0, 0x20(r1)
    lwz r5, 0x1c(r1)
    lwz r6, 0x24(r1)
    bl fn_800D9B54
    b lbl_800D333C
lbl_800D2D84:
    lfs f1, 0x3c(r31)
    li r3, 0x87
    lfs f0, 0x40(r31)
    li r8, -0x21
    fctiwz f1, f1
    lwz r4, 0x8(r31)
    fctiwz f0, f0
    lwz r7, 0xc0(r31)
    li r9, 0x34
    lis r10, 0xc
    stfd f1, 0x20(r1)
    stfd f0, 0x18(r1)
    lwz r5, 0x24(r1)
    lwz r6, 0x1c(r1)
    bl fn_800D9B54
    li r0, 0x34
    lis r3, 0xd
    stw r0, 0x8(r1)
    li r4, 0x2
    addi r0, r30, 0x18
    lfs f2, lbl_80279BFC(r2)
    stw r3, 0xc(r1)
    li r3, 0x87
    lfs f1, lbl_80279BCC(r2)
    li r9, 0x34
    stw r4, 0x10(r1)
    li r10, -0xd4
    stw r0, 0x14(r1)
    lfs f3, 0x3c(r31)
    lfs f0, 0x40(r31)
    fsubs f2, f3, f2
    lwz r0, 0x8(r30)
    fadds f0, f1, f0
    lwz r4, 0x8(r31)
    lwz r7, 0xc0(r31)
    extsh r8, r0
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x28(r1)
    stfd f0, 0x30(r1)
    lwz r5, 0x2c(r1)
    lwz r6, 0x34(r1)
    bl fn_800D9434
    b lbl_800D333C
lbl_800D2E34:
    lfs f1, 0x3c(r31)
    li r3, 0x87
    lfs f0, 0x40(r31)
    li r8, -0x21
    fctiwz f1, f1
    lwz r4, 0x8(r31)
    fctiwz f0, f0
    lwz r7, 0xc0(r31)
    li r9, 0x34
    lis r10, 0xc
    stfd f1, 0x30(r1)
    stfd f0, 0x28(r1)
    lwz r5, 0x34(r1)
    lwz r6, 0x2c(r1)
    bl fn_800D9B54
    li r0, 0x34
    lis r3, 0xd
    stw r0, 0x8(r1)
    li r4, 0x2
    addi r0, r30, 0x18
    lfs f2, lbl_80279BFC(r2)
    stw r3, 0xc(r1)
    li r3, 0x87
    lfs f1, lbl_80279BCC(r2)
    li r9, 0x34
    stw r4, 0x10(r1)
    li r10, -0xd4
    stw r0, 0x14(r1)
    lfs f3, 0x3c(r31)
    lfs f0, 0x40(r31)
    fsubs f2, f3, f2
    lwz r0, 0x8(r30)
    fadds f0, f1, f0
    lwz r4, 0x8(r31)
    lwz r7, 0xc0(r31)
    extsh r8, r0
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x20(r1)
    stfd f0, 0x18(r1)
    lwz r5, 0x24(r1)
    lwz r6, 0x1c(r1)
    bl fn_800D9434
    li r0, 0x28
    lis r3, 0x7
    stw r0, 0x8(r1)
    li r4, 0x2
    addi r0, r30, 0x38
    lfs f2, lbl_80279C00(r2)
    stw r3, 0xc(r1)
    li r3, 0x87
    lfs f1, lbl_80279C04(r2)
    li r9, 0x28
    stw r4, 0x10(r1)
    li r10, -0xb8
    stw r0, 0x14(r1)
    lfs f3, 0x3c(r31)
    lfs f0, 0x40(r31)
    fsubs f2, f3, f2
    lwz r0, 0x10(r30)
    fadds f0, f1, f0
    lwz r4, 0x8(r31)
    lwz r7, 0xc0(r31)
    extsh r8, r0
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x38(r1)
    stfd f0, 0x40(r1)
    lwz r5, 0x3c(r1)
    lwz r6, 0x44(r1)
    bl fn_800D9434
    b lbl_800D333C
lbl_800D2F54:
    lfs f1, 0x3c(r31)
    li r3, 0x87
    lfs f0, 0x40(r31)
    li r8, -0x21
    fctiwz f1, f1
    lwz r4, 0x8(r31)
    fctiwz f0, f0
    lwz r7, 0xc0(r31)
    li r9, 0x34
    lis r10, 0xc
    stfd f1, 0x40(r1)
    stfd f0, 0x38(r1)
    lwz r5, 0x44(r1)
    lwz r6, 0x3c(r1)
    bl fn_800D9B54
    lfs f3, 0x3c(r31)
    li r3, 0x87
    lfs f2, lbl_80279BFC(r2)
    li r8, -0xd4
    lfs f1, lbl_80279BCC(r2)
    li r9, 0x34
    lfs f0, 0x40(r31)
    fsubs f2, f3, f2
    lwz r4, 0x8(r31)
    lis r10, 0xd
    fadds f0, f1, f0
    lwz r7, 0xc0(r31)
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x30(r1)
    stfd f0, 0x28(r1)
    lwz r5, 0x34(r1)
    lwz r6, 0x2c(r1)
    bl fn_800D9B54
    lfs f3, 0x3c(r31)
    li r3, 0x87
    lfs f2, lbl_80279C00(r2)
    li r8, -0xb8
    lfs f1, lbl_80279C04(r2)
    li r9, 0x28
    lfs f0, 0x40(r31)
    fsubs f2, f3, f2
    lwz r4, 0x8(r31)
    lis r10, 0x7
    fadds f0, f1, f0
    lwz r7, 0xc0(r31)
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x20(r1)
    stfd f0, 0x18(r1)
    lwz r5, 0x24(r1)
    lwz r6, 0x1c(r1)
    bl fn_800D9B54
    b lbl_800D333C
lbl_800D302C:
    lwz r0, 0xf0(r31)
    cmpwi r0, 0x3
    beq lbl_800D3148
    bge lbl_800D304C
    cmpwi r0, 0x1
    beq lbl_800D3058
    bge lbl_800D3098
    b lbl_800D333C
lbl_800D304C:
    cmpwi r0, 0x5
    bge lbl_800D333C
    b lbl_800D3268
lbl_800D3058:
    lfs f1, 0x3c(r31)
    li r3, 0x87
    lfs f0, 0x40(r31)
    li r8, 0x21
    fctiwz f1, f1
    lwz r4, 0x8(r31)
    fctiwz f0, f0
    lwz r7, 0xc0(r31)
    li r9, 0x34
    lis r10, 0xc
    stfd f1, 0x40(r1)
    stfd f0, 0x38(r1)
    lwz r5, 0x44(r1)
    lwz r6, 0x3c(r1)
    bl fn_800D9B54
    b lbl_800D333C
lbl_800D3098:
    lfs f1, 0x3c(r31)
    li r3, 0x87
    lfs f0, 0x40(r31)
    li r8, 0x21
    fctiwz f1, f1
    lwz r4, 0x8(r31)
    fctiwz f0, f0
    lwz r7, 0xc0(r31)
    li r9, 0x34
    lis r10, 0xc
    stfd f1, 0x40(r1)
    stfd f0, 0x38(r1)
    lwz r5, 0x44(r1)
    lwz r6, 0x3c(r1)
    bl fn_800D9B54
    li r0, 0x34
    lis r3, 0xd
    stw r0, 0x8(r1)
    li r4, 0x2
    addi r0, r30, 0x18
    lfs f3, lbl_80279BFC(r2)
    stw r3, 0xc(r1)
    li r3, 0x87
    lfs f1, lbl_80279BCC(r2)
    li r9, 0x34
    stw r4, 0x10(r1)
    li r10, 0xd4
    stw r0, 0x14(r1)
    lfs f2, 0x3c(r31)
    lfs f0, 0x40(r31)
    fadds f2, f3, f2
    lwz r0, 0x8(r30)
    fadds f0, f1, f0
    lwz r4, 0x8(r31)
    lwz r7, 0xc0(r31)
    extsh r8, r0
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x30(r1)
    stfd f0, 0x28(r1)
    lwz r5, 0x34(r1)
    lwz r6, 0x2c(r1)
    bl fn_800D9434
    b lbl_800D333C
lbl_800D3148:
    lfs f1, 0x3c(r31)
    li r3, 0x87
    lfs f0, 0x40(r31)
    li r8, 0x21
    fctiwz f1, f1
    lwz r4, 0x8(r31)
    fctiwz f0, f0
    lwz r7, 0xc0(r31)
    li r9, 0x34
    lis r10, 0xc
    stfd f1, 0x40(r1)
    stfd f0, 0x38(r1)
    lwz r5, 0x44(r1)
    lwz r6, 0x3c(r1)
    bl fn_800D9B54
    li r0, 0x34
    lis r3, 0xd
    stw r0, 0x8(r1)
    li r4, 0x2
    addi r0, r30, 0x18
    lfs f3, lbl_80279BFC(r2)
    stw r3, 0xc(r1)
    li r3, 0x87
    lfs f1, lbl_80279BCC(r2)
    li r9, 0x34
    stw r4, 0x10(r1)
    li r10, 0xd4
    stw r0, 0x14(r1)
    lfs f2, 0x3c(r31)
    lfs f0, 0x40(r31)
    fadds f2, f3, f2
    lwz r0, 0x8(r30)
    fadds f0, f1, f0
    lwz r4, 0x8(r31)
    lwz r7, 0xc0(r31)
    extsh r8, r0
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x30(r1)
    stfd f0, 0x28(r1)
    lwz r5, 0x34(r1)
    lwz r6, 0x2c(r1)
    bl fn_800D9434
    li r0, 0x28
    lis r3, 0x7
    stw r0, 0x8(r1)
    li r4, 0x2
    addi r0, r30, 0x38
    lfs f3, lbl_80279C00(r2)
    stw r3, 0xc(r1)
    li r3, 0x87
    lfs f1, lbl_80279C04(r2)
    li r9, 0x28
    stw r4, 0x10(r1)
    li r10, 0xb8
    stw r0, 0x14(r1)
    lfs f2, 0x3c(r31)
    lfs f0, 0x40(r31)
    fadds f2, f3, f2
    lwz r0, 0x10(r30)
    fadds f0, f1, f0
    lwz r4, 0x8(r31)
    lwz r7, 0xc0(r31)
    extsh r8, r0
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x20(r1)
    stfd f0, 0x18(r1)
    lwz r5, 0x24(r1)
    lwz r6, 0x1c(r1)
    bl fn_800D9434
    b lbl_800D333C
lbl_800D3268:
    lfs f1, 0x3c(r31)
    li r3, 0x87
    lfs f0, 0x40(r31)
    li r8, 0x21
    fctiwz f1, f1
    lwz r4, 0x8(r31)
    fctiwz f0, f0
    lwz r7, 0xc0(r31)
    li r9, 0x34
    lis r10, 0xc
    stfd f1, 0x40(r1)
    stfd f0, 0x38(r1)
    lwz r5, 0x44(r1)
    lwz r6, 0x3c(r1)
    bl fn_800D9B54
    lfs f3, lbl_80279BFC(r2)
    li r3, 0x87
    lfs f2, 0x3c(r31)
    li r8, 0xd4
    lfs f1, lbl_80279BCC(r2)
    li r9, 0x34
    lfs f0, 0x40(r31)
    fadds f2, f3, f2
    lwz r4, 0x8(r31)
    lis r10, 0xd
    fadds f0, f1, f0
    lwz r7, 0xc0(r31)
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x30(r1)
    stfd f0, 0x28(r1)
    lwz r5, 0x34(r1)
    lwz r6, 0x2c(r1)
    bl fn_800D9B54
    lfs f3, lbl_80279C00(r2)
    li r3, 0x87
    lfs f2, 0x3c(r31)
    li r8, 0xb8
    lfs f1, lbl_80279C04(r2)
    li r9, 0x28
    lfs f0, 0x40(r31)
    fadds f2, f3, f2
    lwz r4, 0x8(r31)
    lis r10, 0x7
    fadds f0, f1, f0
    lwz r7, 0xc0(r31)
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x20(r1)
    stfd f0, 0x18(r1)
    lwz r5, 0x24(r1)
    lwz r6, 0x1c(r1)
    bl fn_800D9B54
lbl_800D333C:
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800D3354() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    lwz r31, 0x0(r3)
    lis r3, lbl_80242798@ha
    addi r4, r3, lbl_80242798@l
    lwz r3, 0xec(r31)
    lwz r0, 0xf0(r31)
    clrlwi r3, r3, 24
    mulli r5, r3, 0x58
    cmpwi r0, 0x2
    add r30, r4, r5
    beq lbl_800D3420
    bge lbl_800D33A4
    cmpwi r0, 0x0
    beq lbl_800D33B4
    bge lbl_800D33C0
    b lbl_800D3580
lbl_800D33A4:
    cmpwi r0, 0x4
    beq lbl_800D3580
    bge lbl_800D3580
    b lbl_800D34A8
lbl_800D33B4:
    bl fn_800D3598
    li r0, 0x1
    stw r0, 0xf0(r31)
lbl_800D33C0:
    lha r3, 0x2(r30)
    subi r0, r3, 0x1
    sth r0, 0x2(r30)
    lha r0, 0x2(r30)
    cmpwi r0, 0x0
    bne lbl_800D3580
    lwz r0, 0x10(r31)
    clrlwi. r0, r0, 31
    beq lbl_800D33F8
    li r3, -0x8
    li r0, 0x0
    stw r3, 0x8(r30)
    stw r0, 0xc(r30)
    b lbl_800D3408
lbl_800D33F8:
    li r3, 0x8
    li r0, 0x0
    stw r3, 0x8(r30)
    stw r0, 0xc(r30)
lbl_800D3408:
    li r3, 0x3
    li r0, 0x2
    sth r3, 0x2(r30)
    stb r0, 0x1(r30)
    stw r0, 0xf0(r31)
    b lbl_800D3580
lbl_800D3420:
    lwz r0, 0x10(r31)
    clrlwi. r0, r0, 31
    beq lbl_800D343C
    lwz r3, 0x8(r30)
    subi r0, r3, 0x8
    stw r0, 0x8(r30)
    b lbl_800D3448
lbl_800D343C:
    lwz r3, 0x8(r30)
    addi r0, r3, 0x8
    stw r0, 0x8(r30)
lbl_800D3448:
    lha r3, 0x2(r30)
    subi r0, r3, 0x1
    sth r0, 0x2(r30)
    lha r0, 0x2(r30)
    cmpwi r0, 0x0
    bne lbl_800D3580
    lwz r0, 0x10(r31)
    clrlwi. r0, r0, 31
    beq lbl_800D3480
    li r3, -0x8
    li r0, 0x0
    stw r3, 0x10(r30)
    stw r0, 0x14(r30)
    b lbl_800D3490
lbl_800D3480:
    li r3, 0x8
    li r0, 0x0
    stw r3, 0x10(r30)
    stw r0, 0x14(r30)
lbl_800D3490:
    li r3, 0x64
    li r0, 0x3
    sth r3, 0x2(r30)
    stb r0, 0x1(r30)
    stw r0, 0xf0(r31)
    b lbl_800D3580
lbl_800D34A8:
    lwz r0, 0x10(r31)
    clrlwi. r0, r0, 31
    beq lbl_800D351C
    lwz r3, 0x8(r30)
    subi r0, r3, 0x8
    stw r0, 0x8(r30)
    lwz r3, 0x10(r30)
    subi r0, r3, 0x8
    stw r0, 0x10(r30)
    lwz r0, 0x8(r30)
    cmpwi r0, -0xd4
    bge lbl_800D34E0
    li r0, -0xd4
    stw r0, 0x8(r30)
lbl_800D34E0:
    lwz r0, 0x10(r30)
    cmpwi r0, -0xb8
    bge lbl_800D34F4
    li r0, -0xb8
    stw r0, 0x10(r30)
lbl_800D34F4:
    lwz r0, 0x8(r30)
    cmpwi r0, -0xd4
    bne lbl_800D3580
    lwz r0, 0x10(r30)
    cmpwi r0, -0xb8
    bne lbl_800D3580
    li r0, 0x4
    stb r0, 0x1(r30)
    stw r0, 0xf0(r31)
    b lbl_800D3580
lbl_800D351C:
    lwz r3, 0x8(r30)
    addi r0, r3, 0x8
    stw r0, 0x8(r30)
    lwz r3, 0x10(r30)
    addi r0, r3, 0x8
    stw r0, 0x10(r30)
    lwz r0, 0x8(r30)
    cmpwi r0, 0xd4
    ble lbl_800D3548
    li r0, 0xd4
    stw r0, 0x8(r30)
lbl_800D3548:
    lwz r0, 0x10(r30)
    cmpwi r0, 0xb8
    ble lbl_800D355C
    li r0, 0xb8
    stw r0, 0x10(r30)
lbl_800D355C:
    lwz r0, 0x8(r30)
    cmpwi r0, 0xd4
    bne lbl_800D3580
    lwz r0, 0x10(r30)
    cmpwi r0, 0xb8
    bne lbl_800D3580
    li r0, 0x4
    stb r0, 0x1(r30)
    stw r0, 0xf0(r31)
lbl_800D3580:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D3598() {
    nofralloc
    clrlwi r0, r3, 24
    lis r3, lbl_80242798@ha
    mulli r5, r0, 0x58
    li r4, 0x1e
    addi r0, r3, lbl_80242798@l
    li r3, 0x0
    add r5, r0, r5
    li r0, 0x87
    sth r4, 0x2(r5)
    stb r3, 0x1(r5)
    stb r0, 0x0(r5)
    blr
}

asm void fn_800D35C8() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    li r0, -0x1
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    lwz r30, 0x0(r3)
    lwz r5, lbl_802772F0(r13)
    lwz r3, 0xec(r30)
    clrlwi r29, r3, 24
    rlwinm r3, r3, 2, 22, 29
    mulli r4, r29, 0x90
    add r3, r5, r3
    lwz r6, 0x4(r3)
    addi r31, r4, 0x34
    add r31, r5, r31
    stw r0, 0x28(r31)
    lwz r0, 0x18(r30)
    cmpwi r0, -0x1
    beq lbl_800D3658
    lfs f0, 0x3c(r30)
    lwz r3, 0x64(r31)
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    add r0, r3, r0
    stw r0, 0x6c(r31)
    lfs f0, 0x40(r30)
    lwz r3, 0x68(r31)
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
    add r0, r3, r0
    stw r0, 0x70(r31)
    b lbl_800D3668
lbl_800D3658:
    lwz r0, 0x64(r31)
    stw r0, 0x6c(r31)
    lwz r0, 0x68(r31)
    stw r0, 0x70(r31)
lbl_800D3668:
    lwz r0, 0x260(r6)
    cmpwi r0, -0x1
    beq lbl_800D36F8
    lwz r0, 0xa4(r30)
    cmpwi r0, 0x1
    bgt lbl_800D36A0
    lwz r0, 0xc0(r30)
    stw r0, 0x28(r31)
    lha r0, 0x60(r31)
    cmpwi r0, 0x0
    beq lbl_800D36F8
    addi r3, r31, 0x4
    bl fn_800D9378
    b lbl_800D36F8
lbl_800D36A0:
    lha r0, 0x60(r31)
    cmpwi r0, 0x0
    beq lbl_800D36F8
    addi r3, r31, 0x4
    bl fn_800D9378
    mr r3, r29
    bl fn_800D1568
    cmpwi r3, 0x1
    bne lbl_800D36F8
    addi r29, r31, 0x4
    lhz r4, 0xa(r31)
    mr r3, r29
    addi r0, r4, 0x1
    sth r0, 0xa(r31)
    lwz r0, 0xc0(r30)
    stw r0, 0x28(r31)
    lwz r30, 0x5c(r31)
    bl fn_800D9378
    stw r30, 0x58(r29)
    lhz r3, 0x6(r29)
    subi r0, r3, 0x1
    sth r0, 0x6(r29)
lbl_800D36F8:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800D3714() {
    nofralloc
    stwu r1, -0x40(r1)
    lis r4, 0x4330
    lfd f3, lbl_80279BC0(r2)
    lwz r5, 0x78(r3)
    lwz r0, 0x80(r3)
    xoris r5, r5, 0x8000
    stw r4, 0x8(r1)
    xoris r0, r0, 0x8000
    lfs f0, lbl_80279BF8(r2)
    stw r5, 0xc(r1)
    lfd f1, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f2, f1, f3
    stw r4, 0x10(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f3
    fdivs f3, f2, f1
    fcmpo cr0, f3, f0
    ble lbl_800D3764
    fmr f3, f0
lbl_800D3764:
    lwz r4, 0x14(r3)
    lis r0, 0x4330
    stw r0, 0x18(r1)
    xoris r0, r4, 0x8000
    lfd f2, lbl_80279BC0(r2)
    stw r0, 0x1c(r1)
    lfs f0, lbl_80279BB8(r2)
    lfd f1, 0x18(r1)
    fsubs f1, f1, f2
    fmuls f4, f1, f3
    fcmpo cr0, f4, f0
    bge lbl_800D3798
    fmr f4, f0
lbl_800D3798:
    xoris r4, r4, 0x8000
    lis r0, 0x4330
    stw r4, 0x2c(r1)
    fctiwz f2, f4
    lfd f1, lbl_80279BC0(r2)
    stw r0, 0x28(r1)
    lfd f0, 0x28(r1)
    stfd f2, 0x20(r1)
    fsubs f0, f0, f1
    lwz r4, 0x24(r1)
    fsubs f0, f0, f4
    fctiwz f0, f0
    stfd f0, 0x30(r1)
    lwz r0, 0x34(r1)
    sth r0, 0x60(r3)
    lwz r0, 0x18(r3)
    sth r0, 0x62(r3)
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_800D3800
    lwz r0, 0x1c(r3)
    subf r0, r4, r0
    stw r0, 0x64(r3)
    lwz r0, 0x20(r3)
    stw r0, 0x68(r3)
    b lbl_800D3814
lbl_800D3800:
    lwz r0, 0x1c(r3)
    add r0, r0, r4
    stw r0, 0x64(r3)
    lwz r0, 0x20(r3)
    stw r0, 0x68(r3)
lbl_800D3814:
    stfs f3, 0x54(r3)
    stfs f3, 0x3c(r3)
    lha r0, 0x60(r3)
    cmpwi r0, 0x1
    bgt lbl_800D3830
    li r0, 0x2
    sth r0, 0x60(r3)
lbl_800D3830:
    lwz r0, 0x78(r3)
    stw r0, 0x7c(r3)
    addi r1, r1, 0x40
    blr
}

asm void fn_800D3840() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    li r0, 0x0
    stw r31, 0xc(r1)
    lwz r3, 0x0(r3)
    lwz r6, lbl_802772F0(r13)
    lwz r3, 0xec(r3)
    clrlwi r4, r3, 24
    rlwinm r3, r3, 2, 22, 29
    mulli r5, r4, 0x90
    add r3, r6, r3
    lwz r3, 0x4(r3)
    addi r31, r5, 0x34
    add r31, r6, r31
    stw r0, 0x88(r31)
    lwz r0, 0x260(r3)
    stw r0, 0x78(r31)
    lwz r3, 0x78(r31)
    cmpwi r3, -0x1
    beq lbl_800D38B0
    lwz r0, 0x7c(r31)
    cmpw r0, r3
    beq lbl_800D38B0
    mr r3, r31
    bl fn_800D3714
    li r0, 0x1
    stw r0, 0x88(r31)
lbl_800D38B0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D38C4() {
    nofralloc
    clrlwi r0, r3, 24
    lwz r6, lbl_802772F0(r13)
    mulli r5, r0, 0x90
    rlwinm r0, r3, 2, 22, 29
    li r4, 0x0
    add r3, r6, r0
    addi r5, r5, 0x34
    lwz r7, 0x4(r3)
    add r5, r6, r5
    li r3, 0x3b
    stb r4, 0x74(r5)
    li r0, 0x1
    sth r3, 0x84(r5)
    stw r4, 0x78(r5)
    stw r4, 0x7c(r5)
    lwz r3, 0x27c(r7)
    stw r3, 0x80(r5)
    stb r0, 0x74(r5)
    lwz r0, 0x27c(r7)
    stw r0, 0x80(r5)
    stw r0, 0x78(r5)
    stw r0, 0x7c(r5)
    blr
}

asm void fn_800D3920() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80222BA8@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_80222BA8@l
    lwz r4, lbl_802772F0(r13)
    bl SLIB_M_Free__FUlPv
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D394C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80222BA8@ha
    li r4, 0x1f84
    stw r0, 0x14(r1)
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    stw r3, lbl_802772F0(r13)
    li r0, 0x0
    lis r4, lbl_802261D8@ha
    stw r0, 0x0(r3)
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x2220(r4)
    lwz r3, lbl_802772F0(r13)
    stw r0, 0x4(r3)
    lwz r0, 0x2224(r4)
    lwz r3, lbl_802772F0(r13)
    stw r0, 0x8(r3)
    lwz r0, 0x2228(r4)
    lwz r3, lbl_802772F0(r13)
    stw r0, 0xc(r3)
    lwz r0, 0x222c(r4)
    lwz r3, lbl_802772F0(r13)
    stw r0, 0x10(r3)
    lwz r0, 0x2230(r4)
    lwz r3, lbl_802772F0(r13)
    stw r0, 0x14(r3)
    lwz r0, 0x2234(r4)
    lwz r3, lbl_802772F0(r13)
    stw r0, 0x18(r3)
    lwz r0, 0x2238(r4)
    lwz r3, lbl_802772F0(r13)
    stw r0, 0x1c(r3)
    lwz r0, 0x223c(r4)
    lwz r3, lbl_802772F0(r13)
    stw r0, 0x20(r3)
    lwz r0, 0x2240(r4)
    lwz r3, lbl_802772F0(r13)
    stw r0, 0x24(r3)
    lwz r0, 0x2244(r4)
    lwz r3, lbl_802772F0(r13)
    stw r0, 0x28(r3)
    lwz r0, 0x2248(r4)
    lwz r3, lbl_802772F0(r13)
    stw r0, 0x2c(r3)
    lwz r0, 0x224c(r4)
    lwz r3, lbl_802772F0(r13)
    stw r0, 0x30(r3)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D3A1C() {
    nofralloc
    lhz r7, 0x0(r4)
    addi r4, r4, 0x2
    extrwi r0, r7, 8, 16
    cmpwi r0, 0xa
    beqlr
    cmplwi r7, 0x8140
    bne lbl_800D3A44
    li r0, 0x54
    stb r0, 0x0(r3)
    b lbl_800D3A84
lbl_800D3A44:
    cmplwi r7, 0x815b
    bne lbl_800D3A58
    li r0, 0x51
    stb r0, 0x0(r3)
    b lbl_800D3A84
lbl_800D3A58:
    lis r6, lbl_80201F80@ha
    lis r5, lbl_80210C30@ha
    addi r0, r6, lbl_80201F80@l
    add r6, r0, r7
    addi r5, r5, lbl_80210C30@l
    subis r6, r6, 0x1
    lbz r0, 0x7cc0(r6)
    extsb r0, r0
    clrlwi r0, r0, 16
    lbzx r0, r5, r0
    stb r0, 0x0(r3)
lbl_800D3A84:
    addi r3, r3, 0x1
    b fn_800D3A1C
    blr
}

asm void fn_800D3A90() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, 0x0
    li r5, 0x0
    stw r0, 0x14(r1)
    li r6, 0xd0
    li r9, 0x0
    lwz r8, 0x0(r3)
    li r3, 0x0
    lwz r7, 0xec(r8)
    lwz r0, 0xf0(r8)
    extsh r7, r7
    extsh r8, r0
    bl fn_80082674
    li r3, 0x13
    bl set_text_properties
    li r3, 0x3
    bl set_text_properties
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void update_sound_mode() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_802231E8@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r3, lbl_802231E8@l
    bl OSGetSoundMode
    extsh r0, r3
    lis r4, lbl_802231E8@ha
    addi r4, r4, lbl_802231E8@l
    cmpwi r0, 0x1
    sth r3, 0x8(r4)
    beq lbl_800D3B38
    bge lbl_800D3B40
    cmpwi r0, 0x0
    bge lbl_800D3B2C
    b lbl_800D3B40
lbl_800D3B2C:
    li r0, 0x0
    sth r0, 0x8(r31)
    b lbl_800D3B40
lbl_800D3B38:
    li r0, 0x1
    sth r0, 0x8(r31)
lbl_800D3B40:
    lha r3, 0x8(r31)
    bl set_sound_mode
    lwz r0, 0x14(r1)
    lha r3, 0x8(r31)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D3B60() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    lwz r31, 0x0(r3)
    lwz r0, 0x4(r31)
    cmpwi r0, -0x1
    beq lbl_800D3C20
    lwz r0, 0xf0(r31)
    cmpwi r0, 0x1
    bne lbl_800D3BA0
    lwz r3, 0xec(r31)
    mulli r0, r3, 0x88
    stw r3, lbl_802772F8(r13)
    divw r3, r0, r3
    b lbl_800D3BB0
lbl_800D3BA0:
    lwz r3, 0xec(r31)
    lwz r0, lbl_802772F8(r13)
    mulli r3, r3, 0x88
    divw r3, r3, r0
lbl_800D3BB0:
    lwz r0, 0xec(r31)
    cmpwi r0, 0x0
    beq lbl_800D3BC8
    cmpwi r3, 0x0
    bne lbl_800D3BC8
    li r3, 0x1
lbl_800D3BC8:
    lfs f1, 0x3c(r31)
    li r5, 0x55
    lfs f0, lbl_80279C3C(r2)
    li r6, 0x1b3
    fsubs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r4, 0xc(r1)
    add r0, r4, r3
    extsh r3, r4
    extsh r4, r0
    bl fn_800828E8
    lfs f1, lbl_80279C40(r2)
    mr r3, r31
    fmr f2, f1
    fmr f3, f1
    bl fn_8009F5F0
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
lbl_800D3C20:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void get_disable_water() {
    nofralloc
    lwz r3, lbl_802772FC(r13)
    blr
}

asm void set_disable_water() {
    nofralloc
    lis r3, lbl_802261D8@ha
    li r0, 0x0
    addi r3, r3, lbl_802261D8@l
    stw r0, lbl_802772FC(r13)
    lwz r3, 0x14(r3)
    subi r0, r3, 0x3
    cmplwi r0, 0x17
    bgt lbl_800D3C7C
    lis r3, jumptable_80210FE8@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80210FE8@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r0, 0x1
    stw r0, lbl_802772FC(r13)
lbl_800D3C7C:
    lis r4, lbl_802261D8@ha
    lis r3, 0xc000
    addi r4, r4, lbl_802261D8@l
    lwz r4, 0x8(r4)
    addi r0, r3, 0xc
    and. r0, r4, r0
    beq lbl_800D3CA0
    li r0, 0x1
    stw r0, lbl_802772FC(r13)
lbl_800D3CA0:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x34(r3)
    cmpwi r0, 0x2
    blelr
    li r0, 0x1
    stw r0, lbl_802772FC(r13)
    blr
}

asm void fn_800D3CC0() {
    nofralloc
    stw r3, lbl_80277300(r13)
    blr
}

asm void fn_800D3CC8() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stw r31, 0x3c(r1)
    mr r31, r3
    bl HSD_CObjGetFar
    lfs f0, lbl_80279C50(r2)
    li r3, 0x1
    li r4, 0x7
    li r5, 0x1
    fsubs f31, f1, f0
    bl GXSetZMode
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    bl GXSetBlendMode
    li r3, 0x0
    bl GXSetNumTexGens
    li r3, 0x1
    bl GXSetNumTevStages
    li r3, 0x0
    li r4, 0xff
    li r5, 0xff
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
    li r5, 0xc
    li r6, 0xa
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x0
    li r4, 0x7
    li r5, 0x6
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
    li r3, 0x0
    bl GXSetColorUpdate
    li r3, 0x0
    bl GXSetAlphaUpdate
    addi r3, r1, 0x8
    bl PSMTXIdentity
    addi r3, r1, 0x8
    li r4, 0x1e
    li r5, 0x1
    bl GXLoadTexMtxImm
    mr r3, r31
    addi r4, r1, 0x8
    bl HSD_CObjGetViewingMtx
    addi r3, r1, 0x8
    li r4, 0x0
    bl GXLoadPosMtxImm
    li r3, 0x0
    bl GXSetCurrentMtx
    bl GXClearVtxDesc
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0x0
    li r4, 0x9
    li r5, 0x1
    li r6, 0x4
    li r7, 0x0
    bl GXSetVtxAttrFmt
    li r3, 0x80
    li r4, 0x0
    li r5, 0x4
    bl GXBegin
    lfs f0, lbl_80279C40(r2)
    lis r4, 0xcc01
    fneg f1, f31
    li r3, -0x1
    stfs f0, -0x8000(r4)
    lfs f0, lbl_80279C40(r2)
    stfs f0, -0x8000(r4)
    stfs f1, -0x8000(r4)
    lfs f0, lbl_80279C54(r2)
    stfs f0, -0x8000(r4)
    lfs f0, lbl_80279C40(r2)
    stfs f0, -0x8000(r4)
    stfs f1, -0x8000(r4)
    lfs f0, lbl_80279C54(r2)
    stfs f0, -0x8000(r4)
    lfs f0, lbl_80279C58(r2)
    stfs f0, -0x8000(r4)
    stfs f1, -0x8000(r4)
    lfs f0, lbl_80279C40(r2)
    stfs f0, -0x8000(r4)
    lfs f0, lbl_80279C58(r2)
    stfs f0, -0x8000(r4)
    stfs f1, -0x8000(r4)
    bl HSD_StateInvalidate
    psq_l f31, 0x48(r1), 0, 0
    lwz r0, 0x54(r1)
    lfd f31, 0x40(r1)
    lwz r31, 0x3c(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800D3EBC() {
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
    beq lbl_800D3F00
    lwz r3, 0x28(r31)
    bl fn_800D3CC8
    mr r3, r31
    li r4, 0x7
    bl fn_801D91B4
    bl HSD_CObjEndCurrent
lbl_800D3F00:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D3F14() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r4, 0x18(r3)
    stw r5, 0x1c(r3)
    bl HSD_CObjLoadDesc
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800D3F3C() {
    nofralloc
    stwu r1, -0xc0(r1)
    mflr r0
    lis r5, lbl_80201FD8@ha
    stw r0, 0xc4(r1)
    addi r6, r5, lbl_80201FD8@l
    li r5, 0x60
    stmw r14, 0x78(r1)
    stw r3, 0x8(r1)
    li r3, 0x2000
    stb r4, 0xc(r1)
    li r4, 0x0
    lwz r15, 0xe8(r6)
    lwz r16, 0xec(r6)
    lwz r17, 0xf0(r6)
    lwz r18, 0xf4(r6)
    lwz r19, 0xf8(r6)
    lwz r20, 0xfc(r6)
    lwz r21, 0x100(r6)
    lwz r22, 0x104(r6)
    lwz r23, 0x108(r6)
    lwz r24, 0x10c(r6)
    lwz r25, 0x110(r6)
    lwz r26, 0x114(r6)
    lwz r27, 0x118(r6)
    lwz r28, 0x11c(r6)
    lwz r29, 0x120(r6)
    lwz r30, 0x124(r6)
    lwz r31, 0x128(r6)
    lwz r12, 0x12c(r6)
    lwz r11, 0x130(r6)
    lwz r10, 0x134(r6)
    lwz r9, 0x138(r6)
    lwz r8, 0x13c(r6)
    lwz r7, 0x140(r6)
    lwz r0, 0x144(r6)
    lwz r14, 0x148(r6)
    lwz r6, 0x14c(r6)
    stw r15, 0x24(r1)
    stw r16, 0x28(r1)
    stw r17, 0x2c(r1)
    stw r18, 0x30(r1)
    stw r19, 0x34(r1)
    stw r20, 0x10(r1)
    stw r21, 0x14(r1)
    stw r22, 0x18(r1)
    stw r23, 0x1c(r1)
    stw r24, 0x20(r1)
    stw r25, 0x38(r1)
    stw r26, 0x3c(r1)
    stw r27, 0x40(r1)
    stw r28, 0x44(r1)
    stw r29, 0x48(r1)
    stw r30, 0x4c(r1)
    stw r31, 0x50(r1)
    stw r12, 0x54(r1)
    stw r11, 0x58(r1)
    stw r10, 0x5c(r1)
    stw r9, 0x60(r1)
    stw r8, 0x64(r1)
    stw r7, 0x68(r1)
    stw r0, 0x6c(r1)
    stw r14, 0x70(r1)
    stw r6, 0x74(r1)
    bl fn_801D7D88
    mr r0, r3
    addi r3, r1, 0x38
    mr r14, r0
    addi r4, r1, 0x24
    addi r5, r1, 0x10
    bl fn_800D3F14
    lbz r4, lbl_80277AC3(r13)
    mr r5, r3
    mr r3, r14
    bl fn_801D8E70
    lis r4, call_zz_80014968_1@ha
    lwz r6, 0x8(r1)
    addi r5, r4, call_zz_80014968_1@l
    mr r3, r14
    li r4, 0x2
    bl fn_801D8F38
    lis r4, fn_800D3EBC@ha
    lbz r5, 0xc(r1)
    mr r3, r14
    addi r4, r4, fn_800D3EBC@l
    bl fn_801D86B8
    li r0, 0x0
    mr r3, r14
    stw r0, 0x24(r14)
    stw r0, 0x20(r14)
    lmw r14, 0x78(r1)
    lwz r0, 0xc4(r1)
    mtlr r0
    addi r1, r1, 0xc0
    blr
}

#else
/* …C del port… */
/* RKO (04/10/26 09:05) — T5.53: C del port del sistema de sonido (trabajo «huecos», paso 3), desde el asm de GNT4.
 * El sonido del port es mudo (port/src/os/ai.c) hasta F8: aquí va la lógica del juego (estado, tablas, grupos de
 * sonido, volúmenes, agua del escenario) y las llamadas a MusyX (snd*, audio.c: AudioInit, AudioFree, fn_801A7A18…)
 * y al SDK de ARAM/AI (ARInit, ARQInit, AIInit, ARAlloc, OSSetSoundMode) se quedan como están: stubs del port o shims
 * mudos. Sin MusyX, fn_800CF48C (carga del grupo, sin portar) devuelve 0 y fn_800CF36C da -1 sin registrar nada. */
#include "game/sdk.h"
#include "sysdolphin/memory.h"

#define SND_U32(b, o) (((gu32*)((u8*)(b) + (o)))->v)
#define SND_S32(b, o) (((gs32*)((u8*)(b) + (o)))->v)
#define SND_F32(b, o) (((gf32*)((u8*)(b) + (o)))->v)

extern u8 lbl_80241A78[];           /* estado: +0x3C-0x5C eco (delay), +0x430 bloques de ARAM (8), +0x450 0x100 B, +0x5A0 0xC0 B */
extern u8 lbl_80241CC8[];           /* parámetros de la reverberación (+0x1C4-0x1DC) */
extern gs32 lbl_80242018[];         /* grupos de sonido cargados: pares (id del grupo, valor devuelto) */
extern gs32 lbl_802420D8[0x18];     /* 0x18 palabras a -1 */
extern gs32 lbl_80242138[0x18];     /* 0x18 palabras a 0 */
extern u8 lbl_802231E8[];           /* volúmenes por defecto (s16): +0xC efectos, +0xE streaming */
extern u8 lbl_802261D8[];           /* GameCfg: +0x8 flags, +0x14, +0x34 */
extern gs32 lbl_802769B8;
extern gs32 lbl_802772B8;           /* grupos apilados en MusyX (sndPushGroup) */
extern gu32 lbl_802772B4;           /* lista de bloques (0x10 B) de los grupos apilados */
extern gu32 lbl_802772BC;
extern gs32 lbl_802772C0;           /* id del grupo que deja fn_800CF48C */
extern gs32 lbl_802772C4, lbl_802772C8;
extern gs32 lbl_802772CC;           /* grupos en lbl_80242018 */
extern gs32 lbl_802772D0, lbl_802772D4, lbl_802772DC, lbl_802772E0, lbl_802772E4;
extern gu32 lbl_802772E8;           /* máscara de canales (sound_play.c) */
extern gs32 lbl_802772FC;           /* 1 = sin sonido de agua */
extern gs32 lbl_80277300;
extern gu32 lbl_802778B0;           /* nodos libres (0xC B: +0 siguiente, +4 voz, +8 id) */
extern gu32 lbl_802778B4;           /* → centinela de la lista de voces activas */
extern gf32 lbl_80279B5C, lbl_80279B68, lbl_80279B70, lbl_80279B74, lbl_80279B78, lbl_80279B7C;

u32 ARInit(void* stack, u32 n);
void ARQInit(void);
void AIInit(void* stack);
u32 ARAlloc(u32 length);
void fn_80010BF8(u32 base, u32 size);
void AudioInitMalloc(void* alloc, void* free);
void AudioInit(s32 a, s32 b, s32 c, u32 d);
void AudioFree(void* p);
void fn_800CDE74(void);
void fn_800CDB50(u8 left, u8 right);
void fn_800CE404(void);
void fn_801A7A18(u8 vol, s32 x);
void sndOutputMode(u32 mode);
void OSSetSoundMode(u32 mode);
s32 sndPopGroup(void);
s32 sndFXCheck(u32 vid);
void sndAuxCallbackPrepareReverbHI(void* rev);
void sndAuxCallbackPrepareDelay(void* del);
s32 sndSetAuxProcessingCallbacks(u8 studio, void* auxA, void* userA, u8 midiA, u16 seqA, void* auxB, void* userB,
                                 u8 midiB, u16 seqB);
void sndAuxCallbackReverbHI(u8 reason, void* info, void* user);
void sndAuxCallbackDelay(u8 reason, void* info, void* user);
void HSD_JObjSetJSoundCallback(void* cb);
void sound_play_c(s32 id);
s32 fn_800CF48C(void* buf, u32 a, s32 id, u32 c);
s32 fn_800D0794(void* buf, u16 key);
s32 fn_800D0720(void);
void fn_800D06E4(void* node);
void fn_800D0680(void);
void fn_800CFE00(void);
void fn_800CFF38(s32 vol);
void fn_800CFFA4(s32 vol);
void fn_800D04FC(s32 x);
s32 fn_800CF36C(u32 a, s32 id, u32 c, gs32* out);
void fn_800D01C4(void);

void fn_800CF300(s32 x) {
    lbl_802769B8.v = x;
}

s32 fn_800CF308(void) {
    return lbl_802772CC.v;
}

/* descargar el último grupo cargado (si hay más de uno); devuelve lo que deja fn_800D0720 en r3 */
s32 fn_800CF310(void) {
    s32 r, n;

    if (lbl_802772CC.v <= 1) return 1;
    r = fn_800D0720();
    n = lbl_802772CC.v - 1;
    lbl_802772CC.v = n;
    lbl_80242018[n * 2].v = -1;
    lbl_80242018[n * 2 + 1].v = -1;
    return r;
}

/* cargar el grupo de sonido id (fn_800CF48C prepara el búfer y deja el id del grupo en lbl_802772C0): si ya está en la
 * tabla, devuelve su valor (*out = 0); si no, lo apila en MusyX (fn_800D0794) y lo anota (*out = 1) */
s32 fn_800CF36C(u32 a, s32 id, u32 c, gs32* out) {
    u8 buf[0x100];
    s32 r, n, i, key;

    r = fn_800CF48C(buf, a, id, c);
    if (r < 0) return id;
    if (r == 0) return -1;
    n = lbl_802772CC.v;
    key = lbl_802772C0.v;
    for (i = 0; i < n; i++) {
        if (key == lbl_80242018[i * 2].v) {
            if (out != NULL) out->v = 0;
            return lbl_80242018[i * 2 + 1].v;
        }
    }
    if (fn_800D0794(buf, (u16)key) == 0) return 0;
    n = lbl_802772CC.v;
    lbl_80242018[n * 2].v = lbl_802772C0.v;
    lbl_80242018[n * 2 + 1].v = id;
    lbl_802772CC.v = n + 1;
    if (out != NULL) out->v = 1;
    return id;
}

/* RKO (08/10/26 13:51) — T5.54: nombre y grupo del banco de sonido de (tipo kind, variante a). Deja el id del grupo en
 * lbl_802772C0 (-1 si no hay banco), escribe el nombre en buf (file_sprintf_concat) y anota en la tabla de estado:
 * +0x660 + kind·4 = a, +0x6C0 + kind·4 = base de los ids de efectos del grupo (0 sin banco) y +0x450 + grupo = 1.
 * Tipos (switch de 0-16 por tabla de salto, sin signo; > 16 como 11-16): 0-2 solo con a == 0; 3 → ficheros de tipo 2
 * (a de 1 a 0x20, si no 1; grupo 0x20 - a, base grupo·8); 4 con a 0 o 1; 5 y 6 fijos; 7-10 → tipo 0xC con a tal cual
 * (banco solo si a <= 0xE); 11-16 → tipo 1 (a de 1 a 0x28, si no 8). Las tablas son las de los `case` del asm (en el
 * DOL, tablas de salto; aquí, datos del host). Los rangos de las variantes van sin signo (cmplwi); la de 4 solo se
 * compara por igualdad. Devuelve siempre 1. El cuarto argumento no se lee (r6 se pisa con 0x1E). */
void file_sprintf_concat(char* dst, u32 kind, int idx, int a, int b, char* ext);
extern char lbl_80279B40[];         /* "" (extensión vacía) */

static const u16 snd_bank_c[0xF][2] = { /* tipos 7-10: (grupo, base) por variante 0-0xE */
    {0x50, 0xCA8}, {0x39, 0x5BC}, {0x38, 0x5B2}, {0x3A, 0x5CA}, {0x37, 0x5A8}, {0x36, 0x59E}, {0x35, 0x594},
    {0x30, 0x562}, {0x2D, 0x544}, {0x2F, 0x558}, {0x2E, 0x54E}, {0x34, 0x58A}, {0x33, 0x580}, {0x32, 0x576},
    {0x31, 0x56C},
};
static const u16 snd_bank_chr[0x29][2] = { /* tipos 11-16: (grupo, base) por variante 1-0x28 (la 0 no se usa) */
    {0x2A, 0x448}, {0x23, 0x1FC}, {0x4B, 0xAF4}, {0x43, 0x854}, {0x3C, 0x608}, {0x47, 0x9A4}, {0x5D, 0xFC9},
    {0x25, 0x2A4}, {0x2A, 0x448}, {0x48, 0x9F8}, {0x22, 0x1A8}, {0x29, 0x3F4}, {0x49, 0xA4C}, {0x4E, 0xC00},
    {0x42, 0x800}, {0x41, 0x7AC}, {0x40, 0x758}, {0x4F, 0xC54}, {0x4C, 0xB48}, {0x27, 0x34C}, {0x28, 0x3A0},
    {0x2C, 0x4F0}, {0x54, 0xD6F}, {0x45, 0x8FC}, {0x52, 0xCC7}, {0x58, 0xE8B}, {0x57, 0xE37}, {0x21, 0x154},
    {0x46, 0x950}, {0x5A, 0xF11}, {0x24, 0x250}, {0x3E, 0x6B0}, {0x53, 0xD1B}, {0x3F, 0x704}, {0x20, 0x100},
    {0x56, 0xDE3}, {0x3D, 0x65C}, {0x26, 0x2F8}, {0x2B, 0x49C}, {0x44, 0x8A8}, {0x4A, 0xAA0},
};

s32 fn_800CF48C(void* buf, u32 a, s32 id, u32 c) {
    u32 s = GADDR(lbl_80241A78);
    u32 off = (u32)id << 2;     /* slwi: en 32 bits */
    u32 base = 0;
    u32 n;
    s32 grp;

    (void)c;
    lbl_802772C0.v = -1;
    DP(gu32, s + 0x660 + off)->v = a;
    switch ((u32)id) {
    case 0:
        if (a == 0) {
            lbl_802772C0.v = 0x51;
            base = 0xCB2;
            file_sprintf_concat(buf, 0, 0, 0x1E, 0, lbl_80279B40);
        }
        break;
    case 1:
        if (a == 0) {
            lbl_802772C0.v = 0x55;
            base = 0xDC3;
            file_sprintf_concat(buf, 4, 0, 0x1E, 4, lbl_80279B40);
        }
        break;
    case 2:
        if (a == 0) {
            lbl_802772C0.v = 0x4D;
            base = 0xB9C;
            file_sprintf_concat(buf, 4, 0, 0x1E, 0, lbl_80279B40);
        }
        break;
    case 3:
        n = (a - 1u < 0x20u) ? a : 1;
        lbl_802772C0.v = 0x20 - (s32)n;
        base = (0x20 - n) * 8;
        file_sprintf_concat(buf, 2, n, 0x1E, 0, lbl_80279B40);
        break;
    case 4:
        if (a == 0) {
            lbl_802772C0.v = 0x5C;
            base = 0xF8D;
            file_sprintf_concat(buf, 4, 0, 0x1E, 1, lbl_80279B40);
        } else if (a == 1) {
            lbl_802772C0.v = 0x5B;
            base = 0xF65;
            file_sprintf_concat(buf, 4, 0, 0x1E, 5, lbl_80279B40);
        }
        break;
    case 5:
        lbl_802772C0.v = 0x59;
        base = 0xEDF;
        file_sprintf_concat(buf, 4, 0, 0x1E, 2, lbl_80279B40);
        break;
    case 6:
        lbl_802772C0.v = 0x3B;
        base = 0x5D4;
        file_sprintf_concat(buf, 4, 0, 0x1E, 3, lbl_80279B40);
        break;
    case 7:
    case 8:
    case 9:
    case 10:
        if (a <= 0xE) {
            lbl_802772C0.v = snd_bank_c[a][0];
            base = snd_bank_c[a][1];
        }
        file_sprintf_concat(buf, 0xC, a, 0x1E, 0, lbl_80279B40);
        break;
    default: /* 11-16 y > 16 */
        n = (a - 1u < 0x28u) ? a : 8;
        lbl_802772C0.v = snd_bank_chr[n][0];
        base = snd_bank_chr[n][1];
        file_sprintf_concat(buf, 1, n, 0x1E, 0, lbl_80279B40);
        break;
    }
    grp = lbl_802772C0.v;           /* el asm lo relee antes de escribir la base */
    DP(gu32, s + 0x6C0 + off)->v = base;
    DP(u8, s + 0x450 + (u32)grp)[0] = 1;
    return 1;
}

void fn_800CFE00(void) {
    s32 i;

    for (i = 0; i < 0x18; i++) {
        lbl_802420D8[i].v = -1;
        lbl_80242138[i].v = 0;
    }
}

/* 0 = mono, 1 = estéreo; otros valores no hacen nada */
void set_sound_mode(s32 mode) {
    if (mode == 1) {
        sndOutputMode(1);
        OSSetSoundMode(1);
    } else if (mode == 0) {
        sndOutputMode(0);
        OSSetSoundMode(0);
    }
}

/* volumen de efectos (0-100; < 0 = el de la tabla) → escala de 0x7A */
void fn_800CFF38(s32 vol) {
    s32 v;

    if (vol < 0) vol = ((gs16*)(lbl_802231E8 + 0xC))->v;
    v = (s32)((u32)vol * 100u) / 100;
    v = (s32)((u32)v * 0x7Au) / 100;
    fn_801A7A18((u8)v, 0);
}

/* volumen del streaming (0-100; < 0 = el de la tabla) → escala de 0x78 en los dos canales */
void fn_800CFFA4(s32 vol) {
    s32 v;

    if (vol < 0) vol = ((gs16*)(lbl_802231E8 + 0xE))->v;
    v = (s32)((u32)vol * 100u) / 100;
    v = (s32)((u32)v * 0x78u) / 100;
    fn_800CDB50((u8)v, (u8)v);
}

void fn_800D01B4(void) {
    lbl_802772C8.v = 0;
    lbl_802772C4.v = 0;
}

/* efectos auxiliares del estudio 0: reverberación (lbl_80241CC8) y eco (lbl_80241A78) */
void fn_800D01C4(void) {
    u8* rev = lbl_80241CC8;
    u8* del = lbl_80241A78;

    lbl_802772C8.v = 0;
    lbl_802772C4.v = 0;
    rev[0x1C4] = 0;
    SND_F32(rev, 0x1D0) = lbl_80279B70.v;
    SND_F32(rev, 0x1D8) = lbl_80279B74.v;
    SND_F32(rev, 0x1D4) = lbl_80279B78.v;
    SND_F32(rev, 0x1C8) = lbl_80279B7C.v;
    SND_F32(rev, 0x1DC) = lbl_80279B68.v;
    SND_F32(rev, 0x1CC) = lbl_80279B5C.v;
    SND_S32(del, 0x3C) = 0xFA;
    SND_S32(del, 0x40) = 0xFA;
    SND_S32(del, 0x44) = 0xA;
    SND_S32(del, 0x48) = 0x2D;
    SND_S32(del, 0x4C) = 0x2D;
    SND_S32(del, 0x50) = 0;
    SND_S32(del, 0x54) = 0x1E;
    SND_S32(del, 0x58) = 0x1E;
    SND_S32(del, 0x5C) = 0;
    sndAuxCallbackPrepareReverbHI(rev);
    sndAuxCallbackPrepareDelay(del);
    sndSetAuxProcessingCallbacks(0, GFNP(sndAuxCallbackReverbHI), rev, 0xFF, 0, GFNP(sndAuxCallbackDelay), del, 0xFF, 0);
}

/* grupos de sonido del sistema (0, 1 y 2) y efectos auxiliares */
s32 fn_800D02B0(void) {
    fn_800CFE00();
    fn_800CF36C(0, 0, 0, NULL);
    fn_800CF36C(0, 1, 0, NULL);
    fn_800CF36C(0, 2, 0, NULL);
    fn_800D01C4();
    return 0;
}

/* arranque del sonido: ARAM (salvo no_aram), MusyX con el heap de HSD, streaming, volúmenes y tablas.
 * El primer argumento no se lee. */
s32 SOUND_Init(s32 unused, s32 dtk_vol, s32 fx_vol, s32 no_aram) {
    u8* s = lbl_80241A78;
    s32 i;

    (void)unused;
    if (no_aram == 0) {
        u32 a;

        ARInit(s + 0x430, 8);
        ARQInit();
        AIInit(NULL);
        ARAlloc(0x600000);
        a = ARAlloc(0x100000);
        fn_80010BF8(a, 0x1000000u - a);
    }
    AudioInitMalloc(GFNP(HSD_Alloc), GFNP(HSD_Free));
    AudioInit(0x20, 0, 0x20, 0x600000);
    fn_800CDE74();
    lbl_802772E4.v = 0;
    lbl_802772E0.v = 0;
    lbl_802772DC.v = -1;
    lbl_802772D4.v = 0;
    lbl_802772D0.v = 0x2000;
    lbl_802772CC.v = 0;
    lbl_802772E8.v = 0;
    fn_800CFFA4(dtk_vol);
    fn_800CFF38(fx_vol);
    fn_800CFE00();
    fn_800CE404();
    fn_800D04FC(0);
    for (i = 0; i < 0x100; i++) s[0x450 + i] = 0;
    for (i = 0; i < 0x30; i++) SND_S32(s, 0x5A0 + i * 4) = -1;
    return 0;
}

/* x < 0: sin callback de sonido en las animaciones de JObj; si no, sound_play_c */
void fn_800D04FC(s32 x) {
    if (x < 0) {
        HSD_JObjSetJSoundCallback(NULL);
    } else {
        HSD_JObjSetJSoundCallback(GFNP(sound_play_c));
    }
}

/* RKO (04/10/26 09:41) — T5.53: lista de voces de efectos (fn_800D0604, fn_800D0680, fn_800D06E4). Validadas con
 * ppcdiff (0 DISTINTOS, también con listas coherentes por --poke) pero FUERA del port de momento: la lista la crea
 * AudioInit (audio.c, sin C del port: lbl_802778B4 = centinela, lbl_802778B0 = libres), así que con su stub
 * lbl_802778B4 vale 0 y la primera voz (sound_play.c ya llama a fn_800D0604) leería [0] → SIGSEGV. Con el stub de
 * fn_800D0604 se devuelve 0 y no pasa nada. Quitar este #if 0 cuando AudioInit tenga C.
 * RKO (08/10/26 13:51) — T5.54: AudioInit ya tiene C (audio.c): fuera el #if 0 y revalidadas con ppcdiff. Sin MusyX,
 * sndFXCheck (stub) devuelve 0 = «la voz sigue»: los nodos no se recogen y, gastados los 0x21 libres, fn_800D0604
 * devuelve 0 tras recorrer la lista con fn_800D0680. */
/* anotar la voz vid (id fid) en la lista de activas; si no quedan nodos libres, recoge antes los de voces acabadas */
s32 fn_800D0604(u32 vid, u16 fid) {
    u8* n;
    u8* head;

    if (lbl_802778B0.v == 0) fn_800D0680();
    if (lbl_802778B0.v == 0) return 0;
    n = DP(u8, lbl_802778B0.v);
    lbl_802778B0.v = SND_U32(n, 0x0);
    SND_U32(n, 0x4) = vid;
    ((gu16*)(n + 0x8))->v = fid;
    head = DP(u8, lbl_802778B4.v);
    SND_U32(n, 0x0) = SND_U32(head, 0x0);
    head = DP(u8, lbl_802778B4.v);
    SND_U32(head, 0x0) = GADDR(n);
    return GADDR(n);
}

/* devolver a la lista libre los nodos de las voces que MusyX ya no tiene (sndFXCheck == -1) */
void fn_800D0680(void) {
    u8* n = DP(u8, SND_U32(DP(u8, lbl_802778B4.v), 0x0));

    while (n != NULL) {
        u8* next = DP(u8, SND_U32(n, 0x0));

        if (sndFXCheck(SND_U32(n, 0x4)) == -1) fn_800D06E4(n);
        n = next;
    }
}

/* sacar el nodo de la lista de activas y ponerlo el primero de la libre */
void fn_800D06E4(void* node) {
    u8* p = DP(u8, lbl_802778B4.v);
    u32 a = GADDR(node);

    while (SND_U32(p, 0x0) != 0) {
        u32 q = SND_U32(p, 0x0);

        if (q == a) {
            SND_U32(p, 0x0) = SND_U32(node, 0x0);
            SND_U32(node, 0x0) = lbl_802778B0.v;
            lbl_802778B0.v = a;
            return;
        }
        p = DP(u8, q);
    }
}

/* RKO (08/10/26 13:51) — T5.54: silenciar las voces activas que siguen sonando (sndFXCheck != -1): controlador 7
 * (volumen) a 0 con fn_800D059C → fn_801A79F0 (audio.c). El siguiente se lee antes de la llamada y la voz se relee
 * tras sndFXCheck, como el asm. */
void fn_801A79F0(u32 vid, u32 val);
void fn_800D059C(void) {
    u32 n = SND_U32(DP(u8, lbl_802778B4.v), 0x0);

    while (n != 0) {
        u8* p = DP(u8, n);
        u32 next = SND_U32(p, 0x0);

        if (sndFXCheck(SND_U32(p, 0x4)) != -1) fn_801A79F0(SND_U32(p, 0x4), 0);
        n = next;
    }
}

/* desapilar el último grupo de MusyX y liberar sus tres búferes y su bloque */
s32 fn_800D0720(void) {
    s32 r;
    u8* b;

    lbl_802772B8.v = lbl_802772B8.v - 1;
    r = sndPopGroup();
    b = DP(u8, lbl_802772B4.v);
    AudioFree(DP(void, SND_U32(b, 0x4)));
    AudioFree(DP(void, SND_U32(b, 0x8)));
    AudioFree(DP(void, SND_U32(b, 0xC)));
    lbl_802772B4.v = SND_U32(b, 0x0);
    AudioFree(b);
    return r;
}

/* RKO (09/10/26 22:56) — T5.58 (sonido): carga de un grupo de sonido de MusyX (fn_800D0794 y su cargador fn_800D08EC),
 * desde el asm de GNT4. Con el shim de sndPushGroup (port/src/os/musyx_shim.c) ya no hace falta dejarla en stub. */
/* RKO (10/10/26 13:45) — T5.59: empalmado aquí desde build/t558/sonido/fn_800D0794.c y revalidado en esta TU. */
extern char lbl_80279B80[];         /* "%s.poo" (pool de macros/curvas/mapas/capas) */
extern char lbl_80279B88[];         /* "%s.pro" (proyecto: cadena de GROUP_DATA) */
extern char lbl_80279B90[];         /* "%s.sdi" (directorio de muestras) */
extern char lbl_80279B98[];         /* "%s.sam" (muestras, para la ARAM) */
extern u8 lbl_80222BA8[];           /* pool de memoria de SLIB */
/* RKO (22/10/26 11:00) — T5.73: el sprintf de MSL (port/src/os/osreport.c), no el del host (ADR 005) */
int msl_sprintf(char* s, const char* fmt, ...);
void* fn_8000F2E0(char* path);
void* SLIB_LoadMallocFile(char* path);
void SLIB_M_Free__FUlPv(unsigned long pool, void* block);
void* AudioMalloc(u32 size);
u32 sndPushGroup(void* prj, u16 gid, void* samples, void* sdir, void* pool);
void* fn_800D08EC(char* name, s32 mode);

/* cargar un fichero de un grupo: mode 0 en el heap de audio (fn_8000F2E0 → AudioMalloc, el heap de HSD), si no en el
 * pool de SLIB (SLIB_LoadMallocFile); NULL si no existe o no cabe */
void* fn_800D08EC(char* name, s32 mode) {
    if (mode == 0) return fn_8000F2E0(name);
    return SLIB_LoadMallocFile(name);
}

/* grupo de sonido name con id key: lbl_802772B8 (grupos apilados) y lbl_802772BC suben al entrar; carga name.poo,
 * .pro y .sdi en el heap de audio y .sam en el pool de SLIB; si falta alguno, 0 (sin liberar lo ya cargado ni bajar los
 * contadores, como el asm). Con los cuatro, sndPushGroup(proyecto, key, muestras, directorio, pool); las muestras se
 * liberan (MusyX ya las ha subido a la ARAM) y un bloque de 0x10 B (+0 siguiente, +4 pool, +8 proyecto, +0xC
 * directorio) entra el primero en la lista lbl_802772B4, la que deshace fn_800D0720. Devuelve lo de sndPushGroup. La
 * ruta va en 0xD4 B de la pila (r1+8 hasta los registros guardados en r1+0xDC). */
s32 fn_800D0794(void* name, u16 key) {
    char path[0xD4];
    void *pool, *prj, *sdir, *sam;
    u8* node;
    s32 r;

    lbl_802772B8.v = lbl_802772B8.v + 1;
    lbl_802772BC.v = lbl_802772BC.v + 1;
    msl_sprintf(path, lbl_80279B80, (char*)name);
    pool = fn_800D08EC(path, 0);
    if (pool == NULL) return 0;
    msl_sprintf(path, lbl_80279B88, (char*)name);
    prj = fn_800D08EC(path, 0);
    if (prj == NULL) return 0;
    msl_sprintf(path, lbl_80279B90, (char*)name);
    sdir = fn_800D08EC(path, 0);
    if (sdir == NULL) return 0;
    msl_sprintf(path, lbl_80279B98, (char*)name);
    sam = fn_800D08EC(path, 1);
    if (sam == NULL) return 0;
    r = (s32)sndPushGroup(prj, key, sam, sdir, pool);
    SLIB_M_Free__FUlPv(GADDR(lbl_80222BA8), sam);
    node = (u8*)AudioMalloc(0x10);
    SND_U32(node, 0x4) = GADDR(pool);
    SND_U32(node, 0x8) = GADDR(prj);
    SND_U32(node, 0xC) = GADDR(sdir);
    SND_U32(node, 0x0) = lbl_802772B4.v;
    lbl_802772B4.v = GADDR(node);
    return r;
}

s32 get_disable_water(void) {
    return lbl_802772FC.v;
}

/* sin sonido de agua: escenarios 3, 12, 13, 20 y 23-26 (+0x14), flags 0xC000000C (+0x8) o más de 2 en +0x34 */
void set_disable_water(void) {
    u8* g = lbl_802261D8;
    u32 st;

    lbl_802772FC.v = 0;
    st = SND_U32(g, 0x14) - 3;
    if (st <= 0x17) {
        switch (st) {
        case 0:
        case 9:
        case 10:
        case 17:
        case 20:
        case 21:
        case 22:
        case 23:
            lbl_802772FC.v = 1;
            break;
        default:
            break;
        }
    }
    if (SND_U32(g, 0x8) & 0xC000000Cu) lbl_802772FC.v = 1;
    if (SND_S32(g, 0x34) > 2) lbl_802772FC.v = 1;
}

void fn_800D3CC0(s32 x) {
    lbl_80277300.v = x;
}

/* Callees del grupo 0x43 de la VM (code_800bba48.c): personajes de los equipos 0/1 según el modo de +0x152/+0x40E de
 * GameCfg (lbl_802261C8: centinelas de las listas de equipo, primer nodo en +0xC; nodo: +0 personaje, +0xC siguiente) */
extern gu32 lbl_802261C8[4];
s32 fn_80029F34(s32 team, s32 kind, u32 mask);
s32 fn_8002A280(s32 team, s32 kind, u32 mask);
void fn_800E3224(s32 x);
void fn_80035764(void* p, u32 team, s32 x);
void fn_800355E8(void* p, u32 team, s32 x);
#define SND_S16(b, o) (((gs16*)((u8*)(b) + (o)))->v)

/* activar (x != 0) o retirar el personaje de la ranura slot: bit 0 de +0 y bit 1 de +0x130 */
void fn_800D0DC0(s32 slot, s32 x) {
    gu32* e = (gu32*)(lbl_802261D8 + 0x2220) + slot;
    u8* c = DP(u8, e->v);

    if (c == NULL) return;
    if (x != 0) {
        SND_U32(c, 0x0) |= 1;
        c = DP(u8, e->v);
        SND_U32(c, 0x130) &= ~2u;
    } else {
        SND_U32(c, 0x0) &= ~1u;
        c = DP(u8, e->v);
        SND_U32(c, 0x130) |= 2;
    }
}

/* solo el bit 0 de +0 */
void fn_800D0E24(s32 slot, s32 x) {
    u8* c = DP(u8, ((gu32*)(lbl_802261D8 + 0x2220))[slot].v);

    if (c == NULL) return;
    if (x != 0) {
        SND_U32(c, 0x0) |= 1;
    } else {
        SND_U32(c, 0x0) &= ~1u;
    }
}

s32 fn_800D0E68(void) {
    s32 team = 0;

    if (SND_S16(lbl_802261D8, 0x152) == 2) {
        team = 1;
    } else if (SND_S16(lbl_802261D8, 0x40E) == 2) {
        team = 0;
    }
    if (fn_80029F34(team, 0xA, 0x10) != 0) return 1;
    return fn_8002A280(team, 0xA, 1) == 0;
}

/* -1 si algún personaje del primer equipo tiene 0x08000008 en +0x148; si no, la ranura (+4) del primer personaje sin
 * el bit 0 del otro equipo, o -1. Con +0x152 y +0x40E distintos de 2, el asm recorre la lista desde el r6 que deja el
 * llamante (basura): aquí se toma NULL (no se recorre). */
s32 fn_800D0EF4(void) {
    s16 m = SND_S16(lbl_802261D8, 0x152);
    u8* n = NULL;

    if (m == 2) {
        n = DP(u8, SND_U32(DP(u8, lbl_802261C8[0].v), 0xC));
    } else if (SND_S16(lbl_802261D8, 0x40E) == 2) {
        n = DP(u8, SND_U32(DP(u8, lbl_802261C8[1].v), 0xC));
    }
    for (; n != NULL; n = DP(u8, SND_U32(n, 0xC))) {
        if (SND_U32(DP(u8, SND_U32(n, 0x0)), 0x148) & 0x08000008u) return -1;
    }
    if (m == 2) {
        n = DP(u8, SND_U32(DP(u8, lbl_802261C8[1].v), 0xC));
    } else if (SND_S16(lbl_802261D8, 0x40E) == 2) {
        n = DP(u8, SND_U32(DP(u8, lbl_802261C8[0].v), 0xC));
    }
    for (; n != NULL; n = DP(u8, SND_U32(n, 0xC))) {
        u8* c = DP(u8, SND_U32(n, 0x0));

        if ((SND_U32(c, 0x0) & 1) == 0) return SND_S32(c, 0x4);
    }
    return -1;
}

/* objeto p (+0 flags, +0x10 estado): si ya está activo (0x400) y su estado es impar, fn_800E3224(1) y, con 0x30,
 * fn_80035764; si no, y el personaje del equipo tiene 0x10, lo activa (estado 2 con 0x10, 1 con 0x20). 5 o -1. */
s32 fn_800D0FD8(void* p) {
    u8* c;
    u32 team, f;

    if (SND_S16(lbl_802261D8, 0x152) == 2) {
        c = DP(u8, SND_U32(lbl_802261D8, 0x2220));
        team = lbl_802261C8[0].v;
    } else {
        c = DP(u8, SND_U32(lbl_802261D8, 0x2224));
        team = lbl_802261C8[1].v;
    }
    f = SND_U32(p, 0x0);
    if ((f & 0x400) && (SND_U32(p, 0x10) & 1)) {
        fn_800E3224(1);
        if (SND_U32(p, 0x0) & 0x30) fn_80035764(p, team, 1);
        return 5;
    }
    if ((SND_U32(c, 0x0) & 0x10) == 0) return -1;
    if (f & 0x30) {
        fn_800E3224(0);
        fn_800355E8(p, team, 1);
    }
    SND_U32(p, 0x0) |= 0x400;
    if (SND_U32(p, 0x0) & 0x10) SND_S32(p, 0x10) = 2;
    if (SND_U32(p, 0x0) & 0x20) SND_S32(p, 0x10) = 1;
    return 5;
}

/* según el tipo (+8) del objeto a: 3-4 → fn_800D0FD8; 6 → fn_800D0FD8 y -1; el resto, -1 */
s32 fn_800D10E8(u32 a) {
    u8* p = DP(u8, a);
    s32 k = SND_S32(p, 0x8);

    if (k == 3 || k == 4) return fn_800D0FD8(p);
    if (k == 6) fn_800D0FD8(p);
    return -1;
}

s32 fn_800D1160(void) {
    SND_U32(DP(u8, SND_U32(lbl_802261D8, 0x221C)), 0x38) = 0;
    return 0;
}

/* GObj de la tarea de fn_800D40D4 (stg_obj.c): CObj desde el descriptor de lbl_80201FD8+0x110 (ojo e interés de
 * +0xE8/+0xFC, copiados a la pila como el asm), datos = la tarea, dibujo por fn_800D3EBC con el enlace link */
extern u8 lbl_80201FD8[];
extern u8 lbl_80277AC3;             /* tipo de objeto de GObj para CObj */
extern gf32 lbl_80279C40, lbl_80279C50, lbl_80279C54, lbl_80279C58;
#include "game/gobj.h"
void fn_801D86B8(HSD_GObj* gobj, void* cb, u8 priority);
void fn_801D8E70(HSD_GObj* gobj, u8 kind, void* obj);
void fn_801D8F38(HSD_GObj* gobj, u8 kind, void* remove, void* data);
void fn_801D91B4(HSD_GObj* camera, u32 pass_mask);
void* HSD_CObjLoadDesc(void* p);
s32 HSD_CObjSetCurrent(void* c);
void HSD_CObjEndCurrent(void);
f32 HSD_CObjGetFar(void* c);
void HSD_StateInvalidate(int what);
void call_zz_80014968_1(void* p);
void GXSetZMode(u8 enable, int func, u8 update);
void GXSetBlendMode(s32 type, s32 src, s32 dst, s32 op);
void GXSetNumTexGens(u8 n);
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
void GXClearVtxDesc(void);
void PSMTXIdentity(f32* m);
void fn_800D3CC8(void* cobj);
void fn_800D3EBC(HSD_GObj* gobj);

/* RKO (23/10/26 19:30) — T7.7: escrituras en la FIFO de GX (en el DOL, 0xCC008000) → escritor común del port
 * (guest/gxfifo.h: descartar, búfer o gancho); ppcdiff --fifo sigue enganchando estos shims */
#include "guest/gxfifo.h"
static void snd_fifo_f32(f32 v) {
    gxfifo_f32(v);
}

/* cuadrado a pantalla completa en el plano lejano (far − lbl_80279C50) sin color ni alfa: solo escribe Z */
void fn_800D3CC8(void* cobj) {
    gf32 m[12];
    f32 z = HSD_CObjGetFar(cobj) - lbl_80279C50.v;
    f32 nz;

    GXSetZMode(1, 7, 1);
    GXSetBlendMode(0, 0, 0, 0);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevColorOp(0, 0, 0, 0, 1, 0);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
    GXSetTevColorIn(0, 0xF, 0xC, 0xA, 0xF);
    GXSetTevAlphaIn(0, 7, 6, 5, 7);
    GXSetZCompLoc(1);
    GXSetAlphaCompare(7, 0, 0, 7, 0);
    GXSetColorUpdate(0);
    GXSetAlphaUpdate(0);
    PSMTXIdentity((f32*)m);
    GXLoadTexMtxImm((void*)m, 0x1E, 1);
    HSD_CObjGetViewingMtx(cobj, (f32(*)[4])m);
    GXLoadPosMtxImm((f32(*)[4])m, 0);
    GXSetCurrentMtx(0);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXBegin(0x80, 0, 4);
    nz = -z;
    snd_fifo_f32(lbl_80279C40.v);
    snd_fifo_f32(lbl_80279C40.v);
    snd_fifo_f32(nz);
    snd_fifo_f32(lbl_80279C54.v);
    snd_fifo_f32(lbl_80279C40.v);
    snd_fifo_f32(nz);
    snd_fifo_f32(lbl_80279C54.v);
    snd_fifo_f32(lbl_80279C58.v);
    snd_fifo_f32(nz);
    snd_fifo_f32(lbl_80279C40.v);
    snd_fifo_f32(lbl_80279C58.v);
    snd_fifo_f32(nz);
    HSD_StateInvalidate(-1);
}

/* dibujo del GObj de fn_800D3F3C: con su CObj (+0x28) como cámara actual, fn_800D3CC8 y los GObj de la máscara 7 */
void fn_800D3EBC(HSD_GObj* gobj) {
    u8* g = (u8*)gobj;

    HSD_StateInvalidate(-1);
    if (HSD_CObjSetCurrent(DP(void, SND_U32(g, 0x28))) != 0) {
        fn_800D3CC8(DP(void, SND_U32(g, 0x28)));
        fn_801D91B4(gobj, 7);
        HSD_CObjEndCurrent();
    }
}

void* fn_800D3F14(void* desc, void* eye, void* interest) {
    SND_U32(desc, 0x18) = GA_RAW(eye);
    SND_U32(desc, 0x1C) = GA_RAW(interest);
    return HSD_CObjLoadDesc(desc);
}

void* fn_800D3F3C(void* t, u8 link) {
    gu32 interest[5], eye[5], desc[0x10];
    const gu32* src = (const gu32*)(lbl_80201FD8 + 0xE8);
    HSD_GObj* g;
    void* c;
    s32 i;

    for (i = 0; i < 5; i++) eye[i].v = src[i].v;
    for (i = 0; i < 5; i++) interest[i].v = src[5 + i].v;
    for (i = 0; i < 0x10; i++) desc[i].v = src[10 + i].v;
    g = fn_801D7D88(0x2000, 0, 0x60);
    c = fn_800D3F14((void*)desc, (void*)eye, (void*)interest);
    fn_801D8E70(g, lbl_80277AC3, c);
    fn_801D8F38(g, 2, GFNP(call_zz_80014968_1), t);
    fn_801D86B8(g, GFNP(fn_800D3EBC), link);
    SND_U32(g, 0x24) = 0;
    SND_U32(g, 0x20) = 0;
    return (void*)g;
}


/* RKO (04/10/26 09:36) — T5.53: callback de sonido de las animaciones de JObj (lo registra fn_800D04FC). SG4JDA cambia
 * su primera instrucción por un blr (inventory.csv: 9421ffe0→4e800020): con SCON4 no suena nada. En G4NJDA, efecto
 * id + 0x80 por MusyX (volumen 0xFF, centro, estudio 0, controladores 0x5B = lbl_802772C8 y 0x5D = 0) y la voz se
 * anota con fn_800D0604. */
u32 sndFXStartPara(u16 fid, u8 vol, u8 pan, u8 studio, u8 numPara, ...);
s32 fn_800D0604(u32 vid, u16 fid);

void sound_play_c(s32 id) {
    u32 v;

    if (SCON4()) return;
    v = sndFXStartPara((u16)(id + 0x80), 0xFF, 0x40, 0, 2, 0x5B, lbl_802772C8.v, 0x5D, 0);
    fn_800D0604(v, (u16)id);
}


/* RKO (04/10/26 09:53) — T5.53: preajuste de reverberación de la VM (seq.c): modos 1-4 cargan los parámetros de la
 * reverberación (lbl_80241CC8 +0x1C8-0x1DC) y del eco, los aplican en MusyX y guardan a y b en lbl_802772C8/C4 (el
 * valor del controlador 0x5B de sound_play_c); otro modo los pone a 0. El cuarto argumento no se lee. */
extern gf32 lbl_80279B44, lbl_80279B48, lbl_80279B4C, lbl_80279B50, lbl_80279B54, lbl_80279B58, lbl_80279B60,
    lbl_80279B64, lbl_80279B6C;
void sndAuxCallbackUpdateSettingsReverbHI(void* rev);
void fn_800D0010(s32 mode, s32 a, s32 b);

static void snd_rev(u8* rev, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f) {
    SND_F32(rev, 0x1D0) = a;
    SND_F32(rev, 0x1D8) = b;
    SND_F32(rev, 0x1D4) = c;
    SND_F32(rev, 0x1C8) = d;
    SND_F32(rev, 0x1DC) = e;
    SND_F32(rev, 0x1CC) = f;
}

void fn_800D0010(s32 mode, s32 a, s32 b) {
    u8* rev = lbl_80241CC8;
    u8* del = lbl_80241A78;

    switch (mode) {
    case 1:
        snd_rev(rev, lbl_80279B44.v, lbl_80279B48.v, lbl_80279B4C.v, lbl_80279B50.v, lbl_80279B54.v, lbl_80279B58.v);
        break;
    case 2:
        snd_rev(rev, lbl_80279B5C.v, lbl_80279B48.v, lbl_80279B5C.v, lbl_80279B58.v, lbl_80279B60.v, lbl_80279B58.v);
        break;
    case 3:
        snd_rev(rev, lbl_80279B58.v, lbl_80279B64.v, lbl_80279B58.v, lbl_80279B58.v, lbl_80279B68.v, lbl_80279B6C.v);
        break;
    case 4:
        snd_rev(rev, lbl_80279B58.v, lbl_80279B48.v, lbl_80279B5C.v, lbl_80279B50.v, lbl_80279B54.v, lbl_80279B58.v);
        break;
    default:
        lbl_802772C8.v = 0;
        lbl_802772C4.v = 0;
        return;
    }
    SND_S32(del, 0x3C) = 0xAA;
    SND_S32(del, 0x40) = 0xB9;
    SND_S32(del, 0x44) = 0xBE;
    SND_S32(del, 0x48) = 0x41;
    SND_S32(del, 0x4C) = 0x3C;
    SND_S32(del, 0x50) = 0x3C;
    SND_S32(del, 0x54) = 0x46;
    SND_S32(del, 0x58) = 0x46;
    SND_S32(del, 0x5C) = 0x28;
    sndAuxCallbackUpdateSettingsReverbHI(rev);
    lbl_802772C8.v = a;
    lbl_802772C4.v = b;
}

/* RKO (15/10/26 21:07) — T5.66: tres utilidades de la selección de personaje que alcanza la partida con mando, desde
 * el asm. lbl_802772F0 = bloque de 0x1F84 B del pool de SLIB: +0x0 = 0 y +0x4…+0x30 = copia de GameCfg.chr[0..11]. */
extern gu32 lbl_802772F0;
extern char lbl_80201F80[];         /* .rodata: índice (s8) de cada carácter Shift-JIS desde 0x8340 */
extern u8 lbl_80210C30[];           /* código de letra por índice */
void* F_LoadMalloc(void* pool, u32 size);

/* liberar el bloque */
void fn_800D3920(void) {
    SLIB_M_Free__FUlPv(GADDR(lbl_80222BA8), DP(void, lbl_802772F0.v));
}

/* crear el bloque (sin comprobar NULL, como el asm) y copiar los 12 personajes; +0x0 se escribe con el puntero
 * devuelto y el resto releyendo lbl_802772F0 */
void fn_800D394C(void) {
    u8* t = (u8*)F_LoadMalloc(lbl_80222BA8, 0x1F84);
    s32 i;

    lbl_802772F0.v = GADDR(t);
    SND_U32(t, 0x0) = 0;
    for (i = 0; i < 12; i++) SND_U32(DP(u8, lbl_802772F0.v), 0x4 + 4 * i) = SND_U32(lbl_802261D8, 0x2220 + 4 * i);
}

/* Shift-JIS (medias palabras) → códigos de 1 B hasta un carácter con byte alto 0x0A (sin escribir terminador): 0x8140
 * (espacio) → 0x54, 0x815B (ー) → 0x51 y el resto por las dos tablas (índice s8 extendido a u16). El asm se llama a sí
 * mismo en cola por cada carácter. */
void fn_800D3A1C(u8* dst, const void* sjis) {
    u32 s = GADDR(sjis);
    u32 d = GADDR(dst);

    for (;;) {
        u32 c = DP(gu16, s)->v;

        s += 2;
        if (((c >> 8) & 0xFF) == 0xA) return;
        if (c == 0x8140) {
            *DP(u8, d) = 0x54;
        } else if (c == 0x815B) {
            *DP(u8, d) = 0x51;
        } else {
            u32 k = (u16)(s8)*DP(u8, GADDR(lbl_80201F80) + c - 0x8340u);

            *DP(u8, d) = *DP(u8, GADDR(lbl_80210C30) + k);
        }
        d++;
    }
}


/* RKO (29/10/26 17:17) — T5.78 (P2): las dos funciones de esta TU que alcanza el Kumite de SCON4 (Single Player → Kumite,
 * modo 22), desde el asm de GNT4 (cmpver: iguales en las dos versiones; el Kumite pone el bit 0x80000000 de GameCfg+0x8). */
#include "guest/ppcfp.h"

extern gu32 lbl_8027703C;           /* tabla de senos (f32, 0x4000 por vuelta; coseno = +0x1000) */
extern const gf32 lbl_80279BA0;     /* 10.0 */
extern const gf32 lbl_80279BA4;     /* 360.0 */
extern const gf32 lbl_80279BA8;     /* 182.04445 (0x10000 / 360) */
extern const gf32 lbl_80279BAC;     /* 0.0 */
u32 HSD_Rand(void);
void fn_8010D5A0(s32 a, void* c, s32 b);   /* code_8010a6ac.c */
void fn_8010D4FC(void* c);                 /* ídem */
void fn_800655C4(u8* m, gf32* v);          /* model_pos.c */
void movement_set_chr(u8* m, gf32* v);     /* ídem */
void fn_8006593C(void* m, s32 ang);        /* ídem */
void fn_800651D8(u8* m);                   /* ídem */
s32 fn_800654B4(u8* m);                    /* ídem */
s16 fn_80041FF8(u8* c, s32 a);             /* chr_phys.c */
s32 MATH_atan2(f32 y, f32 x);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
void fn_800D091C(void* cp);
void fn_800D0AD0(u8* c, s32 x);

/* fn_800D091C: la pose de victoria del personaje c al ganar un combate (la llaman damage_handler y fn_8001959C tras
 * fn_80034808). n = victorias seguidas del jugador humano: GameCfg+0x1B0 si el lado 1 (+0x152, s16) es 2; si no,
 * +0x46C si el lado 2 (+0x40E) es 2. Con el bit 0x80000000 de GameCfg+0x8 (Kumite): 7 y 21 victorias → fn_8010D5A0(0, c,
 * 2); 42, 70, 105, 147 y 196 → fn_8010D5A0(1, c, 2); más de 105 y fn_800D0E68() ≠ 0 → fn_8010D5A0(1, c, 2); lo demás,
 * fn_8010D4FC(c). Si no, con el bit 4: HSD_Rand() % 20 (con signo) 0-2 → fn_8010D5A0(1, c, 2), 3-8 → (0, c, 2),
 * 18-19 → (2, c, 2) y el resto nada. Si ningún lado es 2, el asm usa el r5 que deja fn_80034808 (sin iniciar a efectos
 * de esta función: lo último de fn_80112F00, que depende de su camino); aquí n = 0 (→ fn_8010D4FC con el bit de Kumite):
 * en el Kumite siempre hay un lado humano. */
void fn_800D091C(void* cp) {
    s32 n = 0;
    u32 fl;

    if (SND_S16(lbl_802261D8, 0x152) == 2) {
        n = SND_S32(lbl_802261D8, 0x1B0);
    } else if (SND_S16(lbl_802261D8, 0x40E) == 2) {
        n = SND_S32(lbl_802261D8, 0x46C);
    }
    fl = SND_U32(lbl_802261D8, 0x8);
    if (fl & 0x80000000u) {
        switch (n) {
        case 0x7:
        case 0x15:
            fn_8010D5A0(0, cp, 2);
            break;
        case 0x2A:
        case 0x46:
        case 0x69:
        case 0x93:
        case 0xC4:
            fn_8010D5A0(1, cp, 2);
            break;
        default:
            if (n > 0x69 && fn_800D0E68() != 0) {
                fn_8010D5A0(1, cp, 2);
            } else {
                fn_8010D4FC(cp);
            }
            break;
        }
    } else if (fl & 4) {
        s32 r = (s32)HSD_Rand() % 20;

        if (r >= 0 && r <= 2) {
            fn_8010D5A0(1, cp, 2);
        } else if (r >= 3 && r <= 8) {
            fn_8010D5A0(0, cp, 2);
        } else if (r >= 0x12 && r <= 0x13) {
            fn_8010D5A0(2, cp, 2);
        }
    }
}

/* fn_800D0AD0: coloca al personaje c (en el Kumite, el rival x; la llama fn_80051D94) en un círculo: k = x % 10 (con
 * signo), radio r = 10 + (bit 4 de GameCfg+0x8 ? 10 : 10·k) y ángulo a = 36·k + 90 (− 360 si pasa de 360). La posición
 * es (r·sen, 0, r·cos) con la tabla de senos (índice (fctiwz(a·0x10000/360) + 2) >> 2): con el bit 8 y GameCfg.chr[0],
 * sumada a la posición de chr[0] (+0x19C); si no, por la matriz de la cámara (GameCfg+0x221C → +0x3C → +0x7C,
 * PSMTXMultVec); la altura, la de c (+0x174). fn_800655C4 lo lleva allí; la orientación (fn_8006593C) mira a chr[0] (atan2
 * de la diferencia, con el bit 4 y chr[0]) o el ángulo a; después fn_800651D8, +0x1B0 = fn_800654B4, +0x1AC =
 * fn_80041FF8(c, +0x1B0) y movement_set_chr(+0x19C). Las sumas, productos y restas van con PPC_* en el orden del asm. */
void fn_800D0AD0(u8* c, s32 x) {
    s32 k = x % 10;
    u32 fl = SND_U32(lbl_802261D8, 0x8);
    u32 c0, tab;
    s32 t;
    f32 r, a, sn, cs;
    gf32 v[3];

    if (fl & 4) {
        r = lbl_80279BA0.v;
    } else {
        r = (f32)((k % 10) * 10);
    }
    r = PPC_FADDS(r, lbl_80279BA0.v);
    a = (f32)(k * 0x24 + 0x5A);
    if (a > lbl_80279BA4.v) a = PPC_FSUBS(a, lbl_80279BA4.v);
    c0 = SND_U32(lbl_802261D8, 0x2220);
    t = (s32)((u32)PPC_FCTIWZ(PPC_FMULS(lbl_80279BA8.v, a)) + 2u) >> 2;
    tab = lbl_8027703C.v;
    cs = DP(gf32, tab + (((u32)(t + 0x1000) << 2) & 0xFFFC))->v;
    sn = DP(gf32, tab + (((u32)t << 2) & 0xFFFC))->v;
    if ((fl & 8) && c0 != 0) {
        f32 vz = PPC_FMULS(r, cs);
        f32 vx = PPC_FMULS(r, sn);

        v[0].v = PPC_FADDS(SND_F32(DP(u8, c0), 0x19C), vx);
        v[1].v = PPC_FADDS(SND_F32(DP(u8, c0), 0x1A0), lbl_80279BAC.v);
        v[2].v = PPC_FADDS(SND_F32(DP(u8, c0), 0x1A4), vz);
        v[1].v = SND_F32(c, 0x174);
        fn_800655C4(DP(u8, SND_U32(c, 0x110)), v);
    } else {
        v[2].v = PPC_FMULS(r, cs);
        v[0].v = PPC_FMULS(r, sn);
        v[1].v = lbl_80279BAC.v;
        PSMTXMultVec(DP(f32, SND_U32(DP(u8, SND_U32(lbl_802261D8, 0x221C)), 0x3C) + 0x7C), (void*)v, (void*)v);
        v[1].v = SND_F32(c, 0x174);
        fn_800655C4(DP(u8, SND_U32(c, 0x110)), v);
    }
    if ((SND_U32(lbl_802261D8, 0x8) & 4) && SND_U32(lbl_802261D8, 0x2220) != 0) {
        gf32 p[3];
        f32 dx, dz;

        movement_set_chr(DP(u8, SND_U32(c, 0x110)), p);
        dx = PPC_FSUBS(p[0].v, v[0].v);
        dz = PPC_FSUBS(p[2].v, v[2].v);
        fn_8006593C(DP(void, SND_U32(c, 0x110)), MATH_atan2(dx, dz));
    } else {
        fn_8006593C(DP(void, SND_U32(c, 0x110)), PPC_FCTIWZ(PPC_FMULS(lbl_80279BA8.v, a)));
    }
    fn_800651D8(DP(u8, SND_U32(c, 0x110)));
    SND_S32(c, 0x1B0) = fn_800654B4(DP(u8, SND_U32(c, 0x110)));
    SND_S32(c, 0x1AC) = fn_80041FF8(c, SND_S32(c, 0x1B0));
    movement_set_chr(DP(u8, SND_U32(c, 0x110)), (gf32*)(c + 0x19C));
}

/* RKO (29/10/26 18:25) — T5.78 (P2): funciones de los menús y del bloque de lbl_802772F0 (el de 0x1F84 B de fn_800D394C), desde el
 * asm de GNT4 (cmpver: todas iguales en las dos versiones). Las del 61/04 (fn_800D9C5C, code_800d9434.c) reciben el
 * índice como u8 (el asm hace clrlwi 24 para el producto y usa r3 entero solo en (r3 << 2) & 0x3FC, que es lo mismo). */
#include "guest/ppcint.h"
#include "game/tcgseq.h"

#define MB_W(o) (((gu32*)(DP(u8, lbl_802772F0.v) + (o)))->v)
extern u8 lbl_80210930[];           /* .data: 4 × 0x78 B que fn_800D1428 copia a lbl_80242848+0x80 */
extern u8 lbl_80242798[];           /* 0x58 B por elemento */
extern u8 lbl_80242848[];           /* +0x8 elemento en curso, +0xC paso (f32), +0x90 + 0x18·i (actual, destino) */
extern gs32 lbl_802772F8;           /* divisor de la barra de fn_800D3B60 */
extern const gf32 lbl_80279BC8;     /* 2.0 */
extern const gf32 lbl_80279BCC;     /* 1.0 */
extern const gf32 lbl_80279BD0;     /* 6.0 */
extern const gf32 lbl_80279C3C;     /* 68.0 */
/* lbl_80279C40 (0.0): ya declarada arriba (gf32, sin const) */
u32 OSGetSoundMode(void);
void fn_80082674(s32 tex, s32 x, s32 y, u32 rgba, s32 w, s32 h, u32 uv);    /* code_8007f7e0.c */
void fn_800828E8(s16 x0, s16 x1, s16 y0, s16 y1);                            /* ídem */
void set_text_properties(s32 x);                                             /* ídem */
void fn_8009F5F0(void* p, f32 sx, f32 sy, f32 rot);                          /* code_8009a044.c */
s16 update_sound_mode(void);
void fn_800D3A90(TcgCell** pc);
void fn_800D3B60(TcgCell** pc);
s32 fn_800D1554(s32 i);
s32 fn_800D1568(s32 i);
s32 fn_800D15D0(u32 x);
void fn_800D1428(void);
void fn_800D1380(void);
void fn_800D1D8C(u8 i);
void fn_800D1FB8(u8 i);
void fn_800D2070(u8 i);
void fn_800D22D4(u8 i);
void fn_800D25B4(u8 i);
void fn_800D27AC(u8 i);
void fn_800D2A50(u8 i);
void fn_800D2C80(u8 i);
void fn_800D38C4(u8 i);
void fn_800D3598(u8 i);

/* update_sound_mode: lbl_802231E8+0x8 (s16) = el modo de sonido del SDK (OSGetSoundMode; 0 y 1 se reescriben igual, el
 * resto se queda tal cual), set_sound_mode con él y lo devuelve (lha) */
s16 update_sound_mode(void) {
    u32 m = OSGetSoundMode();

    ((gs16*)(lbl_802231E8 + 0x8))->v = (s16)m;
    if ((s16)m == 1) {
        ((gs16*)(lbl_802231E8 + 0x8))->v = 1;
    } else if ((s16)m == 0) {
        ((gs16*)(lbl_802231E8 + 0x8))->v = 0;
    }
    set_sound_mode(((gs16*)(lbl_802231E8 + 0x8))->v);
    return ((gs16*)(lbl_802231E8 + 0x8))->v;
}

/* fn_800D3A90 (tipo de celda 108 de fn_800D8B98): rectángulo de color 0xD0 (fn_80082674) de unkEC × unkF0 (s16) en
 * (0, 0) y propiedades de texto 0x13 y 3 */
void fn_800D3A90(TcgCell** pc) {
    TcgCell* c = *pc;

    fn_80082674(0, 0, 0, 0xD0, (s16)c->unkEC, (s16)c->unkF0, 0);
    set_text_properties(0x13);
    set_text_properties(3);
}

/* fn_800D3B60 (tipo de celda 107): barra de progreso. Con unkF0 = 1, unkEC es el total (lo guarda en lbl_802772F8);
 * el ancho es unkEC·0x88 / total (divw), al menos 1 si unkEC ≠ 0; recorta a [x, x + ancho] × [0x55, 0x1B3] con
 * x = fctiwz(unk3C − 68), dibuja la textura de la celda (fn_8009F5F0 con 0, 0, 0) y quita el recorte */
void fn_800D3B60(TcgCell** pc) {
    TcgCell* c = *pc;
    s32 w, x;

    if (c->unk4 == -1) return;
    if (c->unkF0 == 1) {
        s32 n = c->unkEC;

        lbl_802772F8.v = n;
        w = PPC_DIVW((s32)((u32)n * 0x88u), n);
    } else {
        w = PPC_DIVW((s32)((u32)c->unkEC * 0x88u), lbl_802772F8.v);
    }
    if (c->unkEC != 0 && w == 0) w = 1;
    x = PPC_FCTIWZ(PPC_FSUBS(c->unk3C, lbl_80279C3C.v));
    fn_800828E8((s16)x, (s16)(x + w), 0x55, 0x1B3);
    fn_8009F5F0((void*)c, lbl_80279C40.v, lbl_80279C40.v, lbl_80279C40.v);
    fn_800828E8(0, 0x280, 0, 0x1E0);
}

/* fn_800D1554 (61/03): palabra +0xBC del elemento i (0x90 B desde +0x0) del bloque */
s32 fn_800D1554(s32 i) {
    return (s32)MB_W((u32)i * 0x90u + 0xBC);
}

/* fn_800D1568 (61/07): elemento i (desde +0x34): 1 si +0x80·60/100 (divw por 100 con signo) ≤ +0x78; si no, 2 si el
 * personaje i (bloque +0x4 + 4·i) tiene +0x260 = -1; si no, 0 */
s32 fn_800D1568(s32 i) {
    u32 e = (u32)i * 0x90u + 0x34;
    u32 ch = MB_W((u32)i * 4u + 4);
    s32 v = (s32)(MB_W(e + 0x80) * 0x3Cu) / 100;

    if (v <= (s32)MB_W(e + 0x78)) return 1;
    if (DP(gs32, ch + 0x260)->v == -1) return 2;
    return 0;
}

/* fn_800D15D0 (61/xx): nivel 0-4 del elemento x (desde +0xD84): a = +0x78, m = +0x80; 4 si a ≥ m; si no, 3, 2 o 1
 * según 100·a ≥ 75·m, 50·m o 25·m (productos de 32 bits, con signo); 0 si no */
s32 fn_800D15D0(u32 x) {
    u32 e = x * 0x90u + 0xD84;
    s32 a = (s32)MB_W(e + 0x78);
    s32 m = (s32)MB_W(e + 0x80);
    s32 t;

    if (a >= m) return 4;
    t = (s32)((u32)a * 100u);
    if ((s32)((u32)m * 75u) <= t) return 3;
    if ((s32)((u32)m * 50u) <= t) return 2;
    if ((s32)((u32)m * 25u) <= t) return 1;
    return 0;
}

/* fn_800D1428 (61/04, tipo 113): reinicia lbl_80242848 (+0x0, +0x4, +0x8 a 0; paso +0xC = 6.0) y copia las 4 × 0x78 B de
 * lbl_80210930 a +0x80 (palabra a palabra, como el asm) */
void fn_800D1428(void) {
    u32 i;

    ((gu32*)(lbl_80242848 + 0x0))->v = 0;
    ((gu32*)(lbl_80242848 + 0x4))->v = 0;
    ((gu32*)(lbl_80242848 + 0x8))->v = 0;
    ((gf32*)(lbl_80242848 + 0xC))->v = lbl_80279BD0.v;
    for (i = 0; i < 0x1E0; i += 4) ((gu32*)(lbl_80242848 + 0x80 + i))->v = ((gu32*)(lbl_80210930 + i))->v;
}

/* fn_800D1380 (tipo 113 de fn_800D8D50): avance del elemento k = +0x8 (0x18 B desde +0x90: actual, destino). Si actual ≠
 * destino (fcmpu: con NaN también), actual += paso (+0xC); si entonces actual ≥ destino (fcmpo + cror: sin NaN), actual =
 * destino y, si k < 0x13, pasa al siguiente (+0x8 = k + 1, releído) y el paso crece 1.0 (2.0 desde el 10.º). El asm
 * acaba con un bucle vacío de 0x14 − (k + 1) vueltas (bdnz, sin efecto): no se reproduce. */
void fn_800D1380(void) {
    u32 s = GADDR(lbl_80242848);
    s32 k = DP(gs32, s + 0x8)->v;
    u32 e = s + (u32)k * 0x18u + 0x90;
    f32 a = DP(gf32, e)->v;
    f32 b = DP(gf32, e + 0x4)->v;

    if (a != b) {
        DP(gf32, e)->v = PPC_FADDS(a, DP(gf32, s + 0xC)->v);
        a = DP(gf32, e)->v;
        b = DP(gf32, e + 0x4)->v;
        if (a >= b) {
            s32 n;

            DP(gf32, e)->v = b;
            n = DP(gs32, s + 0x8)->v;
            if (n < 0x13) {
                DP(gs32, s + 0x8)->v = n + 1;
                if (n + 1 < 0xA) {
                    DP(gf32, s + 0xC)->v = PPC_FADDS(DP(gf32, s + 0xC)->v, lbl_80279BCC.v);
                } else {
                    DP(gf32, s + 0xC)->v = PPC_FADDS(DP(gf32, s + 0xC)->v, lbl_80279BC8.v);
                }
            }
        }
    }
}

/* fn_800D1D8C (61/04): limpia el elemento i (0x90 B desde +0x34): +0x74 (u8), +0x88, +0x84 (h), +0x8C (h), +0x78, +0x7C */
void fn_800D1D8C(u8 i) {
    u32 e = GADDR(DP(u8, lbl_802772F0.v)) + i * 0x90u + 0x34;

    *DP(u8, e + 0x74) = 0;
    DP(gu32, e + 0x88)->v = 0;
    DP(gu16, e + 0x84)->v = 0;
    DP(gu16, e + 0x8C)->v = 0;
    DP(gu32, e + 0x78)->v = 0;
    DP(gu32, e + 0x7C)->v = 0;
}

/* fn_800D1FB8 / fn_800D2070 (61/04): elemento i de 0x78 B desde +0x19E4 / +0x1444: +0x2 = 0, +0x4 = 0x3C (medias palabras) */
void fn_800D1FB8(u8 i) {
    u32 e = GADDR(DP(u8, lbl_802772F0.v)) + i * 0x78u + 0x19E4;

    DP(gu16, e + 0x2)->v = 0;
    DP(gu16, e + 0x4)->v = 0x3C;
}

void fn_800D2070(u8 i) {
    u32 e = GADDR(DP(u8, lbl_802772F0.v)) + i * 0x78u + 0x1444;

    DP(gu16, e + 0x2)->v = 0;
    DP(gu16, e + 0x4)->v = 0x3C;
}

/* fn_800D22D4 / fn_800D25B4 (61/04, iguales): elemento i (0x90 B desde +0xD84): +0x74 (u8) = 0, +0x84 (h) = 0,
 * +0x7C = 0x3C00, +0x78 = 0, +0x80 = 0x3C00 */
static void mb_d84(u8 i) {
    u32 e = GADDR(DP(u8, lbl_802772F0.v)) + i * 0x90u + 0xD84;

    *DP(u8, e + 0x74) = 0;
    DP(gu16, e + 0x84)->v = 0;
    DP(gu32, e + 0x7C)->v = 0x3C00;
    DP(gu32, e + 0x78)->v = 0;
    DP(gu32, e + 0x80)->v = 0x3C00;
}

void fn_800D22D4(u8 i) {
    mb_d84(i);
}

void fn_800D25B4(u8 i) {
    mb_d84(i);
}

/* fn_800D27AC / fn_800D2A50 (61/04, iguales): elemento i (0x8C B desde +0x6F4): +0x10, +0xC, +0x4 = 0 y +0x14 = +0x27C
 * del personaje i (bloque +0x4 + 4·i, leído antes de escribir) */
static void mb_6f4(u8 i) {
    u32 b = GADDR(DP(u8, lbl_802772F0.v));
    u32 e = b + i * 0x8Cu + 0x6F4;
    u32 ch = DP(gu32, b + i * 4u + 4)->v;

    DP(gu32, e + 0x10)->v = 0;
    DP(gu32, e + 0xC)->v = 0;
    DP(gu32, e + 0x4)->v = 0;
    DP(gu32, e + 0x14)->v = DP(gu32, ch + 0x27C)->v;
}

void fn_800D27AC(u8 i) {
    mb_6f4(i);
}

void fn_800D2A50(u8 i) {
    mb_6f4(i);
}

/* fn_800D2C80 / fn_800D38C4 (61/04, iguales): elemento i (0x90 B desde +0x34): +0x74 (u8) = 0, +0x84 (h) = 0x3B,
 * +0x78 = +0x7C = 0, +0x80 = +0x27C del personaje i, +0x74 = 1 y, releyendo +0x27C, +0x80 = +0x78 = +0x7C = ese valor */
static void mb_34(u8 i) {
    u32 b = GADDR(DP(u8, lbl_802772F0.v));
    u32 e = b + i * 0x90u + 0x34;
    u32 ch = DP(gu32, b + i * 4u + 4)->v;
    u32 v;

    *DP(u8, e + 0x74) = 0;
    DP(gu16, e + 0x84)->v = 0x3B;
    DP(gu32, e + 0x78)->v = 0;
    DP(gu32, e + 0x7C)->v = 0;
    DP(gu32, e + 0x80)->v = DP(gu32, ch + 0x27C)->v;
    *DP(u8, e + 0x74) = 1;
    v = DP(gu32, ch + 0x27C)->v;
    DP(gu32, e + 0x80)->v = v;
    DP(gu32, e + 0x78)->v = v;
    DP(gu32, e + 0x7C)->v = v;
}

void fn_800D2C80(u8 i) {
    mb_34(i);
}

void fn_800D38C4(u8 i) {
    mb_34(i);
}

/* fn_800D3598 (61/04): elemento i de lbl_80242798 (0x58 B): +0x2 (h) = 0x1E, +0x1 = 0, +0x0 = 0x87 */
void fn_800D3598(u8 i) {
    u32 e = GADDR(lbl_80242798) + i * 0x58u;

    DP(gu16, e + 0x2)->v = 0x1E;
    *DP(u8, e + 0x1) = 0;
    *DP(u8, e + 0x0) = 0x87;
}
#undef MB_W

/* RKO (29/10/26 18:48) — T5.78 (P2): tipos de celda de TCG ≥ 100 (los llama fn_800D8B98 de tcg_type.c con la celda en *pc) que
 * dibujan los elementos del bloque de lbl_802772F0, desde el asm de GNT4 (cmpver: iguales en las dos versiones). Cada
 * elemento lleva sprites TcgSpr (fn_800D9378: sin mezcla; fn_800D9244: con mezcla) y el índice es la palabra unkEC de
 * la celda (unas con clrlwi 24 y otras entera, como el asm); «personaje i» = bloque +0x4 + 4·i, que no dibuja si
 * +0x260 = -1. */
#define MB_E(o) (lbl_802772F0.v + (u32)(o))
#define MB_PW(a) (DP(gu32, (a))->v)
void fn_800D9378(void* p);                                                   /* tcg_type.c */
void fn_800D9244(void* p);                                                   /* ídem */
void fn_800D9B54(s32 id, u32 layer, s32 x, s32 y, u32 rgba, s32 w, s32 h, u32 uv);   /* code_800d9434.c */
void fn_800D1DC0(TcgCell** pc);
void fn_800D1FE0(TcgCell** pc);
void fn_800D2030(TcgCell** pc);
void fn_800D25E8(TcgCell** pc);
void fn_800D27E8(TcgCell** pc);
void fn_800D2A8C(TcgCell** pc);
void fn_800D2098(TcgCell** pc);
void fn_800D2308(TcgCell** pc);
void fn_800D35C8(TcgCell** pc);

/* fn_800D1DC0: elemento unkEC (0x78 B desde +0x19E4, índice entero): color = unkC0, su sprite (+0x8) y el marco
 * fn_800D9B54(id +0xD (u8), capa +0x14, (s16)+0x70, (s16)+0x74, color, 0xD4 × 0x34, uv 0xC0000) */
void fn_800D1DC0(TcgCell** pc) {
    TcgCell* c = *pc;
    u32 e = MB_E((u32)c->unkEC * 0x78u + 0x19E4);

    MB_PW(e + 0x2C) = (u32)c->unkC0;
    fn_800D9378(DP(void, e + 0x8));
    fn_800D9B54(*DP(u8, e + 0xD), MB_PW(e + 0x14), (s16)MB_PW(e + 0x70), (s16)MB_PW(e + 0x74), MB_PW(e + 0x2C), 0xD4,
                0x34, 0xC0000);
}

/* fn_800D1FE0: elemento unkEC (0x78 B desde +0x1444, índice entero): si +0x64 (s16) ≠ 0, color = unkC0 y su sprite (+0x8) */
void fn_800D1FE0(TcgCell** pc) {
    TcgCell* c = *pc;
    u32 e = MB_E((u32)c->unkEC * 0x78u + 0x1444);

    if (DP(gs16, e + 0x64)->v != 0) {
        MB_PW(e + 0x2C) = (u32)c->unkC0;
        fn_800D9378(DP(void, e + 0x8));
    }
}

/* fn_800D2030: elemento (u8)unkEC (0x78 B desde +0x1444): +0x64/+0x66 (h) = +0x18/+0x1C y +0x70/+0x74 = +0x20/+0x24 */
void fn_800D2030(TcgCell** pc) {
    TcgCell* c = *pc;
    u32 e = MB_E((u32)(u8)c->unkEC * 0x78u + 0x1444);

    DP(gu16, e + 0x64)->v = (u16)MB_PW(e + 0x18);
    DP(gu16, e + 0x66)->v = (u16)MB_PW(e + 0x1C);
    MB_PW(e + 0x70) = MB_PW(e + 0x20);
    MB_PW(e + 0x74) = MB_PW(e + 0x24);
}

/* fn_800D25E8: elemento (u8)unkEC (0x8C B desde +0x6F4): color +0x40 = unkC0 y, si el personaje no es -1, su sprite (+0x1C) */
void fn_800D25E8(TcgCell** pc) {
    TcgCell* c = *pc;
    u32 i = (u8)c->unkEC;
    u32 ch = MB_PW(MB_E(i * 4u + 4));
    u32 e = MB_E(i * 0x8Cu + 0x6F4);

    MB_PW(e + 0x40) = (u32)c->unkC0;
    if (DP(gs32, ch + 0x260)->v != -1) fn_800D9378(DP(void, e + 0x1C));
}

/* fn_800D27E8: como fn_800D25E8, y antes la posición +0x84/+0x88 = +0x7C/+0x80 (+ fctiwz de unk3C/unk40 si unk18 ≠ -1) */
void fn_800D27E8(TcgCell** pc) {
    TcgCell* c = *pc;
    u32 i = (u8)c->unkEC;
    u32 ch = MB_PW(MB_E(i * 4u + 4));
    u32 e = MB_E(i * 0x8Cu + 0x6F4);

    MB_PW(e + 0x40) = (u32)c->unkC0;
    if (c->unk18 != -1) {
        MB_PW(e + 0x84) = MB_PW(e + 0x7C) + (u32)PPC_FCTIWZ(c->unk3C);
        MB_PW(e + 0x88) = MB_PW(e + 0x80) + (u32)PPC_FCTIWZ(c->unk40);
    } else {
        MB_PW(e + 0x84) = MB_PW(e + 0x7C);
        MB_PW(e + 0x88) = MB_PW(e + 0x80);
    }
    if (DP(gs32, ch + 0x260)->v != -1) fn_800D9378(DP(void, e + 0x1C));
}

/* fn_800D2A8C: elemento (u8)unkEC (0x90 B desde +0x34): color +0x28 = unkC0, posición +0x6C/+0x70 = +0x64/+0x68 + fctiwz
 * de unk3C/unk40 y, si el personaje no es -1 y +0x60 (s16) ≠ 0, su sprite (+0x4) */
void fn_800D2A8C(TcgCell** pc) {
    TcgCell* c = *pc;
    u32 i = (u8)c->unkEC;
    u32 ch = MB_PW(MB_E(i * 4u + 4));
    u32 e = MB_E(i * 0x90u + 0x34);

    MB_PW(e + 0x28) = (u32)c->unkC0;
    MB_PW(e + 0x6C) = MB_PW(e + 0x64) + (u32)PPC_FCTIWZ(c->unk3C);
    MB_PW(e + 0x70) = MB_PW(e + 0x68) + (u32)PPC_FCTIWZ(c->unk40);
    if (DP(gs32, ch + 0x260)->v != -1 && DP(gs16, e + 0x60)->v != 0) fn_800D9378(DP(void, e + 0x4));
}

/* fn_800D2098 y fn_800D2308: elemento (u8)unkEC (0x90 B desde +0xD84); si +0x78 > 0x78: posición +0x6C/+0x70 = +0x64/+0x68
 * + fctiwz(unk3C/unk40), color = unkC0, su sprite (+0x4) y, si unkC0 ≠ 0, otra vez con mezcla (+0x24 = 0x100) y el color
 * del nivel fn_800D15D0(i). fn_800D2098 solo tiene color para los niveles 0-2; con 3 y 4 el asm guarda el r29 de su
 * llamador (TCG_UpdateCellData no lo toca: el de quien la llame; sin iniciar a efectos de esta función): aquí 0.
 * RKO (29/10/26 20:28) — T5.78 (R): no es así. TCG_UpdateCellData SÍ escribe r29: en 0x80098D58 (extsh r29, r5) = el alto
 * (s16, +0x10 de la imagen) de la última celda con textura que dibujó antes en el mismo bucle; si aún no ha dibujado
 * ninguna, el r29 de TCGSEQ_Task (0x80090DFC, mr r29, r3: la dirección de la tarea). En la consola el segundo dibujo de los
 * niveles 3-4 (barra ≥ 75 %) lleva ese color (un alto pequeño → negro con alfa bajo; la tarea → 0x80xxxxxx), no 0
 * (build/t578/p5/origen.py fn_800D2098 r29 --en 0x800D2180). Pendiente: un global como seq_exec_r26 que ponga tcg_tex.
 * RKO (30/10/26 08:04) — T5.79 (P2): hecho. fn_800D8B98 no toca r29, así que el color de los niveles 3-4 es tcg_upd_r29 (tcg_upd.c: la
 * tarea TCGSEQ_Task o el alto de la última imagen, como en la consola). */
extern u32 tcg_upd_r29;
static void mb_nivel(TcgCell* c, u32 e, u32 col) {
    MB_PW(e + 0x28) = (u32)c->unkC0;
    fn_800D9378(DP(void, e + 0x4));
    if (c->unkC0 != 0) {
        MB_PW(e + 0x24) = 0x100;
        MB_PW(e + 0x28) = col;
        fn_800D9244(DP(void, e + 0x4));
    }
}

void fn_800D2098(TcgCell** pc) {
    TcgCell* c = *pc;
    u32 i = (u8)c->unkEC;
    u32 e = MB_E(i * 0x90u + 0xD84);
    u32 col = 0;

    if ((s32)MB_PW(e + 0x78) <= 0x78) return;
    MB_PW(e + 0x6C) = MB_PW(e + 0x64) + (u32)PPC_FCTIWZ(c->unk3C);
    MB_PW(e + 0x70) = MB_PW(e + 0x68) + (u32)PPC_FCTIWZ(c->unk40);
    switch (fn_800D15D0(i)) {
    case 0: col = 0x4040FFFF; break;
    case 1: col = 0x40FF40FF; break;
    case 2: col = 0xFFFF40FF; break;
    default: col = tcg_upd_r29; break;   /* niveles 3-4: el r29 del llamador (TCG_UpdateCellData) */
    }
    mb_nivel(c, e, col);
}

void fn_800D2308(TcgCell** pc) {
    TcgCell* c = *pc;
    u32 i = (u8)c->unkEC;
    u32 e = MB_E(i * 0x90u + 0xD84);
    u32 col = 0;

    if ((s32)MB_PW(e + 0x78) <= 0x78) return;
    MB_PW(e + 0x6C) = MB_PW(e + 0x64) + (u32)PPC_FCTIWZ(c->unk3C);
    MB_PW(e + 0x70) = MB_PW(e + 0x68) + (u32)PPC_FCTIWZ(c->unk40);
    switch (fn_800D15D0(i)) {
    case 0: col = 0x2020C0FF; break;
    case 1: col = 0x204080FF; break;
    case 2: col = 0x208040FF; break;
    case 3: col = 0x20C020FF; break;
    case 4: col = 0xC0C040FF; break;
    default: break;            /* fn_800D15D0 solo da 0-4 (el asm dejaría el r29 del llamador) */
    }
    mb_nivel(c, e, col);
}

/* fn_800D35C8 (tipo 100): elemento (u8)unkEC (0x90 B desde +0x34): color +0x28 = -1, posición +0x6C/+0x70 = +0x64/+0x68
 * (+ fctiwz de unk3C/unk40 si unk18 ≠ -1). Si el personaje no es -1: con unkA4 ≤ 1, color = unkC0 y el sprite (+0x4) si
 * +0x60 (s16) ≠ 0; si no, el sprite (sin color) si +0x60 ≠ 0 y, si además fn_800D1568(i) = 1, otra pasada con +0xA (u16)
 * + 1 y el color unkC0, devolviendo después +0x5C (leído antes) y +0xA − 1 */
void fn_800D35C8(TcgCell** pc) {
    TcgCell* c = *pc;
    u32 i = (u8)c->unkEC;
    u32 ch = MB_PW(MB_E(i * 4u + 4));
    u32 e = MB_E(i * 0x90u + 0x34);
    u32 t;

    MB_PW(e + 0x28) = 0xFFFFFFFFu;
    if (c->unk18 != -1) {
        MB_PW(e + 0x6C) = MB_PW(e + 0x64) + (u32)PPC_FCTIWZ(c->unk3C);
        MB_PW(e + 0x70) = MB_PW(e + 0x68) + (u32)PPC_FCTIWZ(c->unk40);
    } else {
        MB_PW(e + 0x6C) = MB_PW(e + 0x64);
        MB_PW(e + 0x70) = MB_PW(e + 0x68);
    }
    if (DP(gs32, ch + 0x260)->v == -1) return;
    if (c->unkA4 <= 1) {
        MB_PW(e + 0x28) = (u32)c->unkC0;
        if (DP(gs16, e + 0x60)->v != 0) fn_800D9378(DP(void, e + 0x4));
        return;
    }
    if (DP(gs16, e + 0x60)->v == 0) return;
    fn_800D9378(DP(void, e + 0x4));
    if (fn_800D1568((s32)i) != 1) return;
    DP(gu16, e + 0xA)->v = (u16)(DP(gu16, e + 0xA)->v + 1);
    MB_PW(e + 0x28) = (u32)c->unkC0;
    t = MB_PW(e + 0x5C);
    fn_800D9378(DP(void, e + 0x4));
    MB_PW(e + 0x5C) = t;
    DP(gu16, e + 0xA)->v = (u16)(DP(gu16, e + 0xA)->v - 1);
}
#undef MB_E
#undef MB_PW

/* RKO (29/10/26 18:50) — T5.78 (P2): las barras de los elementos del bloque de lbl_802772F0 (tipos de celda 101, 103, 111 y
 * 112 de fn_800D8D50, tcg_type.c), desde el asm de GNT4 (cmpver: iguales en las dos versiones). Cada tipo actualiza el
 * elemento (u8)unkEC con datos de su personaje (bloque +0x4 + 4·i) y llama a su función de barra con el elemento (dirección
 * del bloque, en el port un puntero del host). Las conversiones entero → float son con signo (0x4330…/0x80000000, en
 * simple por el fsubs) y los productos y cocientes van con PPC_* en el orden del asm; las comparaciones, como fcmpo (NaN
 * no cumple ninguna). */
#define MB_E(o) (lbl_802772F0.v + (u32)(o))
#define EW(o) (((gu32*)(e + (o)))->v)
#define EF(o) (((gf32*)(e + (o)))->v)
#define EH(o) (((gs16*)(e + (o)))->v)
extern const gf32 lbl_80279BF8;     /* 0.99 */
extern const gf32 lbl_80279BB8;     /* 0.0 */
void fn_800D21A4(u8* e);
void fn_800D227C(TcgCell** pc);
void fn_800D2434(u8* e);
void fn_800D255C(TcgCell** pc);
void fn_800D2648(u8* e);
void fn_800D2728(TcgCell** pc);
void fn_800D28A0(u8* e);
void fn_800D29CC(TcgCell** pc);

/* fn_800D21A4 / fn_800D2434 (elemento de 0x90 B desde +0xD84): q = +0x78 / +0x80 y v = +0x14 · q, al menos 1.0; si v ≤ 2.0,
 * v = 2.0 y q = 2.0 / +0x14. +0x60 (h) = fctiwz(v), +0x64/+0x68 = +0x1C/+0x20. fn_800D21A4 guarda 1 − q en +0x54 y +0x3C;
 * fn_800D2434 pone +0x60 a 1 si queda ≤ 0 y guarda q en +0x4C y +0x44 (sus tres ramas por los bits 0x01000000 y 0x10000 de
 * +0x4 hacen lo mismo) */
static f32 mb_barra(u8* e, f32* qo) {
    f32 n = (f32)(s32)EW(0x14);
    f32 q = PPC_FDIVS((f32)(s32)EW(0x78), (f32)(s32)EW(0x80));
    f32 v = PPC_FMULS(n, q);

    if (v < lbl_80279BCC.v) v = lbl_80279BCC.v;
    if (v <= lbl_80279BC8.v) {
        v = lbl_80279BC8.v;
        q = PPC_FDIVS(lbl_80279BC8.v, n);     /* el asm reutiliza el +0x14 leído al principio */
    }
    *qo = q;
    return v;
}

void fn_800D21A4(u8* e) {
    f32 q;
    f32 v = mb_barra(e, &q);
    f32 r;

    EH(0x60) = (s16)PPC_FCTIWZ(v);
    r = PPC_FSUBS(lbl_80279BCC.v, q);
    EW(0x64) = EW(0x1C);
    EW(0x68) = EW(0x20);
    EF(0x54) = r;
    EF(0x3C) = r;
}

void fn_800D2434(u8* e) {
    f32 q;
    f32 v = mb_barra(e, &q);

    EH(0x60) = (s16)PPC_FCTIWZ(v);
    if (EH(0x60) <= 0) EH(0x60) = 1;
    EW(0x64) = EW(0x1C);
    EW(0x68) = EW(0x20);
    EF(0x4C) = q;
    EF(0x44) = q;
}

/* fn_800D227C / fn_800D255C: elemento (u8)unkEC (desde +0xD84): +0x7C = +0x78 (el valor anterior), +0x78 = +0x28C del
 * personaje y la barra */
static u8* mb_d84_val(TcgCell* c) {
    u32 i = (u8)c->unkEC;
    u32 ch = DP(gu32, MB_E(i * 4u + 4))->v;
    u8* e = DP(u8, MB_E(i * 0x90u + 0xD84));

    EW(0x7C) = EW(0x78);
    EW(0x78) = DP(gu32, ch + 0x28C)->v;
    return e;
}

void fn_800D227C(TcgCell** pc) {
    fn_800D21A4(mb_d84_val(*pc));
}

void fn_800D255C(TcgCell** pc) {
    fn_800D2434(mb_d84_val(*pc));
}

/* fn_800D2648 (elemento de 0x8C B desde +0x6F4): q = +0x4 / +0x14 (como mucho 0.99), r = 1 − q y t = +0x2C · r (al menos
 * 2.0): +0x78 (h) = fctiwz(t) (0 si queda negativo), +0x7A (h) = +0x30, +0x84/+0x88 = +0x34/+0x38, r en +0x64 y +0x5C y
 * +0x10 = +0xC */
void fn_800D2648(u8* e) {
    f32 q = PPC_FDIVS((f32)(s32)EW(0x4), (f32)(s32)EW(0x14));
    f32 r, t;

    if (q > lbl_80279BF8.v) q = lbl_80279BF8.v;
    r = PPC_FSUBS(lbl_80279BCC.v, q);
    t = PPC_FMULS((f32)(s32)EW(0x2C), r);
    if (t < lbl_80279BC8.v) t = lbl_80279BC8.v;
    EH(0x78) = (s16)PPC_FCTIWZ(t);
    EH(0x7A) = (s16)EW(0x30);
    if (EH(0x78) < 0) EH(0x78) = 0;
    EW(0x84) = EW(0x34);
    EW(0x88) = EW(0x38);
    EF(0x64) = r;
    EF(0x5C) = r;
    EW(0x10) = EW(0xC);
}

/* fn_800D28A0 (el mismo elemento): q = +0x4 / +0x14 (como mucho 0.99) y t = +0x2C · q (al menos 0.0); +0x78 (h) =
 * fctiwz(+0x2C − t) (2 si queda ≤ 1), +0x7A (h) = +0x30, +0x7C = +0x34 ∓ fctiwz(t) (− con el bit 0x10000 de +0x1C),
 * +0x80 = +0x38, q en +0x6C y +0x54 y +0x10 = +0xC */
void fn_800D28A0(u8* e) {
    f32 q = PPC_FDIVS((f32)(s32)EW(0x4), (f32)(s32)EW(0x14));
    f32 t;
    u32 k;

    if (q > lbl_80279BF8.v) q = lbl_80279BF8.v;
    t = PPC_FMULS((f32)(s32)EW(0x2C), q);
    if (t < lbl_80279BB8.v) t = lbl_80279BB8.v;
    k = (u32)PPC_FCTIWZ(t);
    EH(0x78) = (s16)PPC_FCTIWZ(PPC_FSUBS((f32)(s32)EW(0x2C), t));
    EH(0x7A) = (s16)EW(0x30);
    if (EW(0x1C) & 0x10000) {
        EW(0x7C) = EW(0x34) - k;
    } else {
        EW(0x7C) = EW(0x34) + k;
    }
    EW(0x80) = EW(0x38);
    if (EH(0x78) <= 1) EH(0x78) = 2;
    EF(0x6C) = q;
    EF(0x54) = q;
    EW(0x10) = EW(0xC);
}

/* fn_800D2728 / fn_800D29CC: elemento (u8)unkEC (desde +0x6F4): +0xC = +0x260 del personaje; con los bits 0x38000 de su
 * +0x128 a 0 o el bit 0x40000 puesto, +0x4 = +0xC si +0xC ≤ +0x4 y si no +0x4 + 2; después la barra */
static u8* mb_6f4_val(TcgCell* c) {
    u32 i = (u8)c->unkEC;
    u32 ch = DP(gu32, MB_E(i * 4u + 4))->v;
    u8* e = DP(u8, MB_E(i * 0x8Cu + 0x6F4));
    u32 f;

    EW(0xC) = DP(gu32, ch + 0x260)->v;
    f = DP(gu32, ch + 0x128)->v;
    if ((f & 0x38000) == 0 || (f & 0x40000) != 0) {
        s32 a = (s32)EW(0xC);
        s32 v = (s32)EW(0x4);

        if (a > v) {
            EW(0x4) = (u32)v + 2;
        } else {
            EW(0x4) = (u32)a;
        }
    }
    return e;
}

void fn_800D2728(TcgCell** pc) {
    fn_800D2648(mb_6f4_val(*pc));
}

void fn_800D29CC(TcgCell** pc) {
    fn_800D28A0(mb_6f4_val(*pc));
}
#undef MB_E
#undef EW
#undef EF
#undef EH

/* RKO (29/10/26 18:53) — T5.78 (P2): tipos de celda 110 y 100 de fn_800D8D50 (barras del elemento de 0x90 B desde +0x34), desde el
 * asm de GNT4 (cmpver: iguales en las dos versiones); mismas reglas que las barras de arriba. */
#define MB_E(o) (lbl_802772F0.v + (u32)(o))
#define EW(o) (((gu32*)(e + (o)))->v)
#define EF(o) (((gf32*)(e + (o)))->v)
#define EH(o) (((gs16*)(e + (o)))->v)
void fn_800D2B30(u8* e);
void fn_800D2BFC(TcgCell** pc);
void fn_800D3714(u8* e);
void fn_800D3840(TcgCell** pc);

/* fn_800D2B30: q = +0x78 / +0x80 (como mucho 0.99), r = 1 − q, t = +0x14 · r (al menos 2.0): +0x60 (h) = fctiwz(t),
 * +0x62 (h) = +0x18, +0x64/+0x68 = +0x1C/+0x20, r en +0x4C y +0x44 y +0x7C = +0x78 */
void fn_800D2B30(u8* e) {
    f32 q = PPC_FDIVS((f32)(s32)EW(0x78), (f32)(s32)EW(0x80));
    f32 r, t;

    if (q > lbl_80279BF8.v) q = lbl_80279BF8.v;
    r = PPC_FSUBS(lbl_80279BCC.v, q);
    t = PPC_FMULS((f32)(s32)EW(0x14), r);
    if (t < lbl_80279BC8.v) t = lbl_80279BC8.v;
    EH(0x60) = (s16)PPC_FCTIWZ(t);
    EH(0x62) = (s16)EW(0x18);
    EW(0x64) = EW(0x1C);
    EW(0x68) = EW(0x20);
    EF(0x4C) = r;
    EF(0x44) = r;
    EW(0x7C) = EW(0x78);
}

/* fn_800D3714: q = +0x78 / +0x80 (como mucho 0.99), t = +0x14 · q (al menos 0.0): +0x60 (h) = fctiwz(+0x14 − t),
 * +0x62 (h) = +0x18, +0x64 = +0x1C ∓ fctiwz(t) (− con el bit 0x10000 de +0x4), +0x68 = +0x20, q en +0x54 y +0x3C, +0x60
 * = 2 si quedó ≤ 1 y +0x7C = +0x78 */
void fn_800D3714(u8* e) {
    f32 q = PPC_FDIVS((f32)(s32)EW(0x78), (f32)(s32)EW(0x80));
    f32 t;
    u32 k;

    if (q > lbl_80279BF8.v) q = lbl_80279BF8.v;
    t = PPC_FMULS((f32)(s32)EW(0x14), q);
    if (t < lbl_80279BB8.v) t = lbl_80279BB8.v;
    k = (u32)PPC_FCTIWZ(t);
    EH(0x60) = (s16)PPC_FCTIWZ(PPC_FSUBS((f32)(s32)EW(0x14), t));
    EH(0x62) = (s16)EW(0x18);
    if (EW(0x4) & 0x10000) {
        EW(0x64) = EW(0x1C) - k;
    } else {
        EW(0x64) = EW(0x1C) + k;
    }
    EW(0x68) = EW(0x20);
    EF(0x54) = q;
    EF(0x3C) = q;
    if (EH(0x60) <= 1) EH(0x60) = 2;
    EW(0x7C) = EW(0x78);
}

/* fn_800D2BFC / fn_800D3840: elemento (u8)unkEC: +0x88 = 0, +0x78 = +0x260 del personaje; si no es -1 y cambió (≠ +0x7C),
 * la barra y +0x88 = 1 */
static void mb_34_barra(TcgCell* c, void (*barra)(u8*)) {
    u32 i = (u8)c->unkEC;
    u32 ch = DP(gu32, MB_E(i * 4u + 4))->v;
    u8* e = DP(u8, MB_E(i * 0x90u + 0x34));
    s32 a;

    EW(0x88) = 0;
    EW(0x78) = DP(gu32, ch + 0x260)->v;
    a = (s32)EW(0x78);
    if (a != -1 && (s32)EW(0x7C) != a) {
        barra(e);
        EW(0x88) = 1;
    }
}

void fn_800D2BFC(TcgCell** pc) {
    mb_34_barra(*pc, fn_800D2B30);
}

void fn_800D3840(TcgCell** pc) {
    mb_34_barra(*pc, fn_800D3714);
}
#undef MB_E
#undef EW
#undef EF
#undef EH

/* RKO (29/10/26 18:55) — T5.78 (P2): fn_800D1E38 (tipo de celda 105 de fn_800D8D50; elemento (u8)unkEC de 0x78 B desde +0x19E4 del
 * bloque de lbl_802772F0), desde el asm de GNT4 (cmpver: igual en las dos versiones): animación de entrada. Con a = +0x2
 * y n = +0x4 (s16, frame y frames), u = (100 / n) / 100, p = a·u y d = p·|+0x18| (|x| con srawi/xor/subf: |INT_MIN| =
 * INT_MIN): +0x64 (h) = fctiwz(±d) y +0x70 = +0x20 ± fctiwz(d) (con el bit 0x10000 de +0x8, −d y +; si no, +d y −),
 * +0x74 = +0x24, +0x58 y +0x40 = (f32)(1.0 − p) (en doble y frsp, como el asm) y el frame avanza si a < n. */
#define EW(o) (((gu32*)(e + (o)))->v)
#define EF(o) (((gf32*)(e + (o)))->v)
#define EH(o) (((gs16*)(e + (o)))->v)
extern const gf32 lbl_80279BE8;     /* 100.0 */
extern const gf64 lbl_80279BF0;     /* 1.0 (doble) */
void fn_800D1E38(TcgCell** pc);

void fn_800D1E38(TcgCell** pc) {
    TcgCell* c = *pc;
    u8* e = DP(u8, lbl_802772F0.v + (u32)(u8)c->unkEC * 0x78u + 0x19E4);
    s32 v = (s32)EW(0x18);
    u32 m = (u32)(v >> 31);
    s32 w = (s32)(((u32)v ^ m) - m);
    f32 u = PPC_FDIVS(PPC_FDIVS(lbl_80279BE8.v, (f32)EH(0x4)), lbl_80279BE8.v);
    f32 p = PPC_FMULS((f32)EH(0x2), u);
    f32 d = PPC_FMULS(p, (f32)w);
    f32 r;

    if (EW(0x8) & 0x10000) {
        EH(0x64) = (s16)PPC_FCTIWZ(-d);
        EW(0x70) = EW(0x20) + (u32)PPC_FCTIWZ(PPC_FMULS(p, (f32)w));
        EW(0x74) = EW(0x24);
    } else {
        EH(0x64) = (s16)PPC_FCTIWZ(d);
        EW(0x70) = EW(0x20) - (u32)PPC_FCTIWZ(PPC_FMULS(p, (f32)w));
        EW(0x74) = EW(0x24);
    }
    r = PPC_FRSP(lbl_80279BF0.v - (f64)p);
    EF(0x58) = r;
    EF(0x40) = r;
    if (EH(0x2) < EH(0x4)) EH(0x2) = (s16)(EH(0x2) + 1);
}
#undef EW
#undef EF
#undef EH

/* RKO (29/10/26 18:58) — T5.78 (P2): fn_800D3354 (tipo de celda 123 de fn_800D8D50), desde el asm de GNT4 (cmpver: igual en las
 * dos versiones): la máquina de estados de la celda en unkF0 sobre el elemento (u8)unkEC de lbl_80242798 (0x58 B: +0x1
 * fase, +0x2 cuenta (s16), +0x8/+0xC y +0x10/+0x14 desplazamientos). El sentido sale del bit 0 de unk10 (con él, −8).
 * 0: fn_800D3598 (fase 0x87, cuenta 0x1E) y pasa a 1 sin salir; 1: cuenta − 1 y, al llegar a 0, +0x8 = ∓8 (+0xC = 0),
 * cuenta 3, fase 2 y unkF0 = 2; 2: +0x8 ∓= 8, cuenta − 1 y, al llegar a 0, +0x10 = ∓8 (+0x14 = 0), cuenta 100, fase 3 y
 * unkF0 = 3; 3: +0x8 y +0x10 ∓= 8 hasta ∓0xD4 y ∓0xB8 y, cuando llegan los dos, fase 4 y unkF0 = 4; 4 y el resto, nada. */
void fn_800D3354(TcgCell** pc);

void fn_800D3354(TcgCell** pc) {
    TcgCell* c = *pc;
    u32 e = GADDR(lbl_80242798) + (u32)(u8)c->unkEC * 0x58u;
    gs16* n = DP(gs16, e + 0x2);
    gs32* x = DP(gs32, e + 0x8);
    gs32* y = DP(gs32, e + 0x10);
    s32 izq;

    switch (c->unkF0) {
    case 0:
        fn_800D3598((u8)c->unkEC);
        c->unkF0 = 1;
        /* fallthrough - sigue con la fase 1 */
    case 1:
        n->v = (s16)(n->v - 1);
        if (n->v != 0) return;
        DP(gs32, e + 0x8)->v = (c->unk10 & 1) ? -8 : 8;
        DP(gs32, e + 0xC)->v = 0;
        n->v = 3;
        *DP(u8, e + 0x1) = 2;
        c->unkF0 = 2;
        return;
    case 2:
        x->v = (c->unk10 & 1) ? (s32)((u32)x->v - 8) : (s32)((u32)x->v + 8);
        n->v = (s16)(n->v - 1);
        if (n->v != 0) return;
        y->v = (c->unk10 & 1) ? -8 : 8;
        DP(gs32, e + 0x14)->v = 0;
        n->v = 0x64;
        *DP(u8, e + 0x1) = 3;
        c->unkF0 = 3;
        return;
    case 3:
        izq = c->unk10 & 1;
        if (izq) {
            x->v = (s32)((u32)x->v - 8);
            y->v = (s32)((u32)y->v - 8);
            if (x->v < -0xD4) x->v = -0xD4;
            if (y->v < -0xB8) y->v = -0xB8;
            if (x->v != -0xD4 || y->v != -0xB8) return;
        } else {
            x->v = (s32)((u32)x->v + 8);
            y->v = (s32)((u32)y->v + 8);
            if (x->v > 0xD4) x->v = 0xD4;
            if (y->v > 0xB8) y->v = 0xB8;
            if (x->v != 0xD4 || y->v != 0xB8) return;
        }
        *DP(u8, e + 0x1) = 4;
        c->unkF0 = 4;
        return;
    default:
        return;
    }
}

/* RKO (29/10/26 18:59) — T5.78 (P2): dos ayudantes de fn_800D1754 (aún sin C: la cámara del icono de los menús), desde el asm de
 * GNT4 (cmpver: iguales en las dos versiones): los parámetros de GXProject. fn_800D1B38: el viewport de la CObj (+0xC,
 * +0x14, +0x10, +0x18 → out[0..3]) y la profundidad 0.0-1.0 (out[4], out[5]). fn_800D1B6C: los 7 floats de proyección
 * de GX desde la matriz 4×4 in según el tipo k (0 perspectiva: in[0], in[2], in[5], in[6], in[10], in[11]; 1 ortográfica:
 * in[0], in[3], in[5], in[7], in[10], in[11]), con out[0] = k como float; otros k, nada. Todo copia de floats (lfs/stfs). */
void fn_800D1B38(void* out, void* cobj);
void fn_800D1B6C(void* out, void* in, s32 k);

void fn_800D1B38(void* out, void* cobj) {
    gf32* o = (gf32*)out;
    gf32* c = (gf32*)cobj;

    o[0].v = c[3].v;
    o[1].v = c[5].v;
    o[2].v = c[4].v;
    o[3].v = c[6].v;
    o[4].v = lbl_80279BB8.v;
    o[5].v = lbl_80279BCC.v;
}

void fn_800D1B6C(void* out, void* in, s32 k) {
    gf32* o = (gf32*)out;
    gf32* m = (gf32*)in;

    if (k == 1) {
        o[0].v = lbl_80279BCC.v;
        o[1].v = m[0].v;
        o[2].v = m[3].v;
        o[3].v = m[5].v;
        o[4].v = m[7].v;
        o[5].v = m[10].v;
        o[6].v = m[11].v;
    } else if (k == 0) {
        o[0].v = lbl_80279BB8.v;
        o[1].v = m[0].v;
        o[2].v = m[2].v;
        o[3].v = m[5].v;
        o[4].v = m[6].v;
        o[5].v = m[10].v;
        o[6].v = m[11].v;
    }
}

/* RKO (29/10/26 19:19) — T5.78 (P2): fn_800D2CDC (tipo de celda de fn_800D8B98, compañero de fn_800D3354), desde el asm de GNT4
 * (cmpver: igual en las dos versiones): dibuja la pieza 0x87 según la fase unkF0 (1-4) del elemento (u8)unkEC de
 * lbl_80242798, a la izquierda con el bit 0 de unk10 (anchos y desplazamientos negativos) o a la derecha. Siempre el
 * extremo (fn_800D9B54 en fctiwz(unk3C/unk40), ±0x21 × 0x34, celda 0xC0000); desde la fase 2, el primer tramo en
 * (unk3C ∓ 24, unk40 + 8) y desde la 3 el segundo en (unk3C ∓ 36, unk40 + 8): en las fases 2 y 3 con fn_800D9434 (ancho
 * +0x8 / +0x10 del elemento como s16, alto 0x34 / 0x28, textura ±0xD4 × 0x34 / ±0xB8 × 0x28, celda 0xD0000 / 0x70000,
 * modo 2 y las uv del elemento +0x18 / +0x38) y en la 4, ya completos, con fn_800D9B54. Las sumas y restas, en el orden
 * del asm (fsubs unk3C − k a la izquierda; fadds k + unk3C a la derecha; fadds 8 + unk40). */
extern const gf32 lbl_80279BFC;     /* 24.0 */
extern const gf32 lbl_80279C00;     /* 36.0 */
extern const gf32 lbl_80279C04;     /* 8.0 */
void fn_800D9434(s32 id, u32 layer, s32 x, s32 y, u32 rgba, s32 w, s32 h, s16 tw, s16 th, u32 uv, u32 fl,
                 void* uvbuf);                                               /* code_800d9434.c */
void fn_800D2CDC(TcgCell** pc);

/* x del tramo k (24 o 36): unk3C − k a la izquierda, k + unk3C a la derecha */
static s32 d2cdc_x(TcgCell* c, s32 izq, f32 k) {
    return PPC_FCTIWZ(izq ? PPC_FSUBS(c->unk3C, k) : PPC_FADDS(k, c->unk3C));
}

void fn_800D2CDC(TcgCell** pc) {
    TcgCell* c = *pc;
    u32 e = GADDR(lbl_80242798) + (u32)(u8)c->unkEC * 0x58u;
    s32 izq = c->unk10 & 1;
    s32 sg = izq ? -1 : 1;
    s32 f = c->unkF0;

    if (f < 1 || f > 4) return;
    fn_800D9B54(0x87, (u32)c->unk8, PPC_FCTIWZ(c->unk3C), PPC_FCTIWZ(c->unk40), (u32)c->unkC0, sg * 0x21, 0x34, 0xC0000);
    if (f == 2 || f == 3) {
        fn_800D9434(0x87, (u32)c->unk8, d2cdc_x(c, izq, lbl_80279BFC.v), PPC_FCTIWZ(PPC_FADDS(lbl_80279BCC.v, c->unk40)),
                    (u32)c->unkC0, (s16)DP(gu32, e + 0x8)->v, 0x34, (s16)(sg * 0xD4), 0x34, 0xD0000, 2, DP(void, e + 0x18));
    }
    if (f == 3) {
        fn_800D9434(0x87, (u32)c->unk8, d2cdc_x(c, izq, lbl_80279C00.v), PPC_FCTIWZ(PPC_FADDS(lbl_80279C04.v, c->unk40)),
                    (u32)c->unkC0, (s16)DP(gu32, e + 0x10)->v, 0x28, (s16)(sg * 0xB8), 0x28, 0x70000, 2,
                    DP(void, e + 0x38));
    }
    if (f == 4) {
        fn_800D9B54(0x87, (u32)c->unk8, d2cdc_x(c, izq, lbl_80279BFC.v), PPC_FCTIWZ(PPC_FADDS(lbl_80279BCC.v, c->unk40)),
                    (u32)c->unkC0, sg * 0xD4, 0x34, 0xD0000);
        fn_800D9B54(0x87, (u32)c->unk8, d2cdc_x(c, izq, lbl_80279C00.v), PPC_FCTIWZ(PPC_FADDS(lbl_80279C04.v, c->unk40)),
                    (u32)c->unkC0, sg * 0xB8, 0x28, 0x70000);
    }
}

/* RKO (30/10/26 08:07) — T5.79 (P2): lo que quedaba de los tipos 109 y 113 (fn_800D8B98 / fn_800D8D50 de tcg_type.c), desde el asm de GNT4
 * (cmpver: iguales en las dos versiones). fn_800D117C dibuja los 20 iconos del tipo 113 encadenados en círculo; fn_800D1640
 * y fn_800D1CB8 (tipo 109) actualizan el elemento (u8)unkEC del bloque de lbl_802772F0 (0x90 B desde +0x34) y, con la
 * pausa (fn_800D1640) o con un valor nuevo del personaje (fn_800D1CB8), llaman a fn_800D1754: la barra del elemento y su
 * posición en pantalla junto al personaje (proyección de su hueco 21 con la cámara del juego, desplazada hacia el lado
 * del rival). */
#define CF_W(b, o) (((gu32*)((u8*)(b) + (o)))->v)
#define CF_S(b, o) (((gs32*)((u8*)(b) + (o)))->v)
#define CF_F(b, o) (((gf32*)((u8*)(b) + (o)))->v)
#define CF_H(b, o) (((gs16*)((u8*)(b) + (o)))->v)
extern const gf32 lbl_80279BBC;     /* π/180 */
extern const gf64 lbl_80279BC0;     /* 2^52 + 2^31 (int → float con signo) */
extern const gf32 lbl_80279BD4;     /* 360/65536 */
extern const gf32 lbl_80279BD8;     /* 360.0 */
extern const gf64 lbl_80279BE0;     /* -180.0 (doble) */
f64 msl_cos(f64 x);                 /* la libm de MSL (port/src/os/msl_math.c) */
f64 msl_sin(f64 x);
void init_tpl(s32 id, u32 layer);   /* primitivas 2D (tex2d.c): misma firma que allí */
void fn_80084C84(s32 a, s32 b, s32 c);
void fn_80084BB4(s32 x, s32 y);
void set_tex_stretch(s32 w, s32 h);
void fn_80084B8C(s32 z);
void set_rgba(u32 c);
void fn_80084AB0(f32 v);
void fn_800849F4(s32 f, f32 v);
void fn_800849CC(void* uv);
void fn_80084C0C(s32 f);
void fn_800849C0(void);
void* fn_8001D71C(s32 i);                                                  /* camera.c */
void C_MTXPerspective(f32* m, f32 fovY, f32 aspect, f32 n, f32 f);        /* mtx2.c */
void C_MTXFrustum(f32* m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
void C_MTXOrtho(f32* m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f);
void HSD_MtxGetRotation(const f32* m, void* rot);                         /* mtx.c */
void HSD_MtxSRT(void* m, void* vs, void* vr, void* vt, void* sv);              /* (HSD_Mtx*, HSD_Vec3*…) */
void fn_800880B8(f32* src, f32* dst);                                      /* code_80087b48.c */
void maybeLoadBonePosition(void* m, void* v);                              /* ídem (Mtx34*, HSD_Vec3*) */
void HSD_CObjGetEyePosition(void* c, void* v);                             /* cobj.c (HSD_CObj*) */
s32 fn_80042254(gf32* v);                                                  /* chr_phys.c */
void GXProject(f32 x, f32 y, f32 z, const void* mtx, const f32* pm, const f32* vp, f32* sx, f32* sy, f32* sz);
void fn_800D117C(TcgCell** pc);
void fn_800D1640(TcgCell** pc);
void fn_800D1754(u8* e, s32 i);
s32 fn_800D1BF8(void* cobj, void* m);
void fn_800D1CB8(TcgCell** pc);

/* fn_800D117C (tipo 113 de fn_800D8B98): los 20 elementos de lbl_80242848 (0x18 B desde +0x80: radio +0x80, giro +0x90 que
 * anima fn_800D1380). El ángulo a se acumula (empieza en 0.0 y suma el giro de cada uno tras usarlo) y cada icono va a
 * (x, y) = centro + radio · (cos, sin)(a · π/180) en doble (fmadd, fctiwz); el centro del primero es +0x28 + +0x0 /
 * +0x2C + +0x4 y el de los demás, el icono anterior. Cada uno se dibuja con el objeto 2D del bloque (textura +0x15/+0x1C,
 * celda +0x16/+0x18/+0x30, tamaño +0x20/+0x24 copiado a +0x6C/+0x6E (h), color unkC0 en +0x34, escala +0x38, giros
 * +0x3C/+0x40 y a en +0x44, uv +0x48, flags +0x68). cos y sin, las de MSL (msl_cos/msl_sin), como el asm. */
void fn_800D117C(TcgCell** pc) {
    TcgCell* c = *pc;
    u8* b = lbl_80242848;
    f32 a = lbl_80279BB8.v;
    s32 x0 = (s32)(CF_W(b, 0x28) + CF_W(b, 0x0));
    s32 y0 = (s32)(CF_W(b, 0x2C) + CF_W(b, 0x4));
    s32 i;

    CF_W(b, 0x34) = (u32)c->unkC0;
    CF_H(b, 0x6C) = (s16)CF_W(b, 0x20);
    CF_H(b, 0x6E) = (s16)CF_W(b, 0x24);
    for (i = 0; i < 0x14; i++) {
        u8* e = b + (u32)i * 0x18u;
        f32 r = PPC_FMULS(lbl_80279BBC.v, a);

        CF_S(b, 0x78) = PPC_FCTIWZ(PPC_FMADD((f64)CF_S(e, 0x80), msl_cos(r), (f64)x0));
        CF_S(b, 0x7C) = PPC_FCTIWZ(PPC_FMADD((f64)CF_S(e, 0x80), msl_sin(r), (f64)y0));
        a = PPC_FADDS(a, CF_F(e, 0x90));
        CF_F(b, 0x44) = a;
        init_tpl(b[0x15], CF_W(b, 0x1C));
        fn_80084C84((u8)CF_H(b, 0x16), b[0x18], (u8)CF_W(b, 0x30));
        fn_80084BB4((s16)CF_W(b, 0x78), (s16)CF_W(b, 0x7C));
        set_tex_stretch(CF_H(b, 0x6C), CF_H(b, 0x6E));
        fn_80084B8C(0);
        set_rgba(CF_W(b, 0x34));
        fn_80084AB0(CF_F(b, 0x38));
        fn_800849F4(0x200, CF_F(b, 0x3C));
        fn_800849F4(0x400, CF_F(b, 0x40));
        fn_800849F4(0x800, CF_F(b, 0x44));
        fn_800849CC(b + 0x48);
        fn_80084C0C((s32)CF_W(b, 0x68));
        fn_800849C0();
        x0 = CF_S(b, 0x78);
        y0 = CF_S(b, 0x7C);
    }
}

/* fn_800D1640 (tipo 109 de fn_800D8B98): elemento e = (u8)unkEC; nada sin personaje (bloque +0x4 + 4·i = 0) o con +0x88 = 0.
 * Posición +0x6C/+0x70 = +0x64/+0x68; color +0x28 = (+0x84 (u16) · 0x3F) | 0xFFFFFF00 en la fase 2 o unkC0. Sin pausa
 * (lbl_80222FB0.value = 0) cuenta +0x84 hacia abajo: al llegar a 0, la fase 2 pasa a 0 y las demás a 2 con 4 frames; con
 * pausa, fn_800D1754. Dibuja el sprite +0x4 con mezcla si el personaje no tiene +0x260 = -1 */
void fn_800D1640(TcgCell** pc) {
    TcgCell* c = *pc;
    u32 i = (u8)c->unkEC;
    u32 ch = CF_W(DP(u8, lbl_802772F0.v), i * 4u + 4);
    u8* e = DP(u8, lbl_802772F0.v + i * 0x90u + 0x34);

    if (ch == 0 || CF_S(e, 0x88) == 0) return;
    CF_W(e, 0x6C) = CF_W(e, 0x64);
    CF_W(e, 0x70) = CF_W(e, 0x68);
    if (CF_S(e, 0x88) == 2) {
        CF_W(e, 0x28) = ((u32)(u16)CF_H(e, 0x84) * 0x3Fu) | 0xFFFFFF00u;
    } else {
        CF_W(e, 0x28) = (u32)c->unkC0;
    }
    if (lbl_80222FB0.value == 0) {
        CF_H(e, 0x84) = (s16)((u16)CF_H(e, 0x84) - 1);
        if ((u16)CF_H(e, 0x84) == 0) {
            if (CF_S(e, 0x88) == 2) {
                CF_W(e, 0x88) = 0;
            } else {
                CF_W(e, 0x88) = 2;
                CF_H(e, 0x84) = 4;
            }
        }
    } else {
        fn_800D1754(e, (s32)i);
    }
    if (DP(gs32, ch + 0x260)->v != -1) fn_800D9244(e + 0x4);
}

/* el r31 de fn_800D1754 cuando llama a fn_800D1BF8 (fctiwz(+0x14 − ancho), ver abajo): fn_800D1BF8 lo devuelve tal cual con
 * los tipos de proyección que no son 1-3, como en la consola (su único llamador es fn_800D1754) */
static s32 cf1754_r31;

/* fn_800D1754 (e = elemento de 0x90 B, i = su índice; los llaman fn_800D1640 y fn_800D1CB8): con personaje i y el estado
 * +0x74 (s8) en 0-1. q = +0x78 / +0x80 (en simple, int → float con signo); el ancho w = +0x14 · (1 − q), al menos 1.0
 * (fcmpo: con NaN se queda), va a +0x60 (h, fctiwz) y +0x62 = +0x18. Después la pantalla: la cámara del juego
 * (fn_8001D71C(0)) da la matriz de vista, la de proyección (fn_800D1BF8 → fn_800D1B6C) y el viewport (fn_800D1B38);
 * el hueco 21 del modelo (+0x110 → +0x3C → +0xF6C, su JObj) se proyecta con GXProject (maybeLoadBonePosition). La matriz
 * SRT local (identidad, giro del hueco sin el y, fn_800880B8) no la lee nadie: se calcula igual que el asm. La dirección
 * d = ángulo(personaje − rival) − ángulo(personaje − ojo de la cámara) (fn_80042254 en unidades de 65536, a grados en
 * [0, 360), y d < −180 → +360) mueve +0x8C (s16) 4 hacia +20 (d ≥ 0) o hacia −20 (si no, también con NaN). x = la
 * proyectada + +0x8C ∓ r31 ± +0x14/2 según el bit 0x10000 de +0x4 (r31 = fctiwz(+0x14 − w)), y = la proyectada;
 * +0x54 = +0x3C = q y +0x7C = +0x78. Las cuentas en simple con PPC_* en el orden del asm. */
void fn_800D1754(u8* e, s32 i) {
    u32 ch = CF_W(DP(u8, lbl_802772F0.v), (((u32)i << 2) & 0x3FCu) + 4);
    s8 st;
    f32 q, w, f2, f1, d;
    s32 r31, k, a1, a2, sxi;
    void* cobj;
    u32 jobj;
    gf32 view[12], prj[16], pj[7], vp[6], srt[12], rot[3], scl[3], tr[3], eye[3], v1[3], v2[3], pos[3], sx, sy, sz;

    if (ch == 0) return;
    st = (s8)e[0x74];
    if (st >= 2 || st < 0) return;
    q = PPC_FDIVS((f32)CF_S(e, 0x78), (f32)CF_S(e, 0x80));
    w = PPC_FMULS((f32)CF_S(e, 0x14), PPC_FSUBS(lbl_80279BCC.v, q));
    if (w < lbl_80279BCC.v) w = lbl_80279BCC.v;
    CF_H(e, 0x60) = (s16)PPC_FCTIWZ(w);
    CF_H(e, 0x62) = (s16)CF_W(e, 0x18);
    r31 = PPC_FCTIWZ(PPC_FSUBS((f32)CF_S(e, 0x14), w));
    cobj = fn_8001D71C(0);
    jobj = CF_W(DP(u8, CF_W(DP(u8, CF_W(DP(u8, ch), 0x110)), 0x3C)), 0xF6C);
    HSD_CObjGetViewingMtx(cobj, (f32(*)[4])view);
    /* port: con un tipo de proyección que no es 1-3, fn_800D1BF8 no escribe prj y fn_800D1B6C (k = el r31 de aquí) copia a pj
     * lo que haya o no escribe nada: en la consola, restos de su pila; aquí, ceros. Las CObj del juego son de los tipos 1-3
     * (fn_8001D71C(0) da la de clase 0, creada con HSD_CObjSetProjectionType(c, 1) por fn_8001D7C8, tcg_type.c, stg_obj.c…) */
    memset(prj, 0, sizeof prj);
    memset(pj, 0, sizeof pj);
    cf1754_r31 = r31;
    k = fn_800D1BF8(cobj, (void*)prj);
    fn_800D1B6C((void*)pj, (void*)prj, k);
    fn_800D1B38((void*)vp, cobj);
    PSMTXIdentity((f32*)srt);
    HSD_MtxGetRotation(DP(f32, jobj + 0x44), (void*)rot);
    rot[1].v = lbl_80279BB8.v;
    scl[0].v = lbl_80279BCC.v;
    scl[1].v = lbl_80279BCC.v;
    scl[2].v = lbl_80279BCC.v;
    tr[0].v = lbl_80279BB8.v;
    tr[1].v = lbl_80279BB8.v;
    tr[2].v = lbl_80279BB8.v;
    HSD_MtxSRT((void*)srt, (void*)scl, (void*)rot, (void*)tr, NULL);
    fn_800880B8(DP(f32, jobj + 0x44), (f32*)srt);
    HSD_CObjGetEyePosition(cobj, (void*)eye);
    v1[0].v = PPC_FSUBS(CF_F(DP(u8, ch), 0x19C), eye[0].v);
    v1[1].v = PPC_FSUBS(CF_F(DP(u8, ch), 0x1A0), eye[1].v);
    v1[2].v = PPC_FSUBS(CF_F(DP(u8, ch), 0x1A4), eye[2].v);
    a1 = fn_80042254(v1);
    {
        u8* r = DP(u8, CF_W(DP(u8, ch), 0x40));   /* el rival */

        v2[0].v = PPC_FSUBS(CF_F(DP(u8, ch), 0x19C), CF_F(r, 0x19C));
        v2[1].v = PPC_FSUBS(CF_F(DP(u8, ch), 0x1A0), CF_F(r, 0x1A0));
        v2[2].v = PPC_FSUBS(CF_F(DP(u8, ch), 0x1A4), CF_F(r, 0x1A4));
    }
    a2 = fn_80042254(v2);
    f2 = PPC_FMULS(lbl_80279BD4.v, (f32)a1);
    f1 = PPC_FMULS(lbl_80279BD4.v, (f32)a2);
    if (f2 < lbl_80279BB8.v) f2 = PPC_FADDS(f2, lbl_80279BD8.v);
    if (f1 < lbl_80279BB8.v) f1 = PPC_FADDS(f1, lbl_80279BD8.v);
    d = PPC_FSUBS(f1, f2);
    maybeLoadBonePosition(DP(void, jobj + 0x44), (void*)pos);
    GXProject(pos[0].v, pos[1].v, pos[2].v, (void*)view, (const f32*)pj, (const f32*)vp, (f32*)&sx, (f32*)&sy, (f32*)&sz);
    if ((f64)d < lbl_80279BE0.v) d = PPC_FADDS(d, lbl_80279BD8.v);
    if (d >= lbl_80279BB8.v) {
        if (CF_H(e, 0x8C) < 0x14) CF_H(e, 0x8C) = (s16)(CF_H(e, 0x8C) + 4);
    } else {
        if (CF_H(e, 0x8C) > -0x14) CF_H(e, 0x8C) = (s16)(CF_H(e, 0x8C) - 4);
    }
    sxi = PPC_FCTIWZ(sx.v);
    if (CF_W(e, 0x4) & 0x10000) {
        CF_W(e, 0x64) = (u32)(CF_S(e, 0x14) >> 1) + ((u32)sxi + (u32)(s32)CF_H(e, 0x8C) - (u32)r31);
    } else {
        CF_W(e, 0x64) = (u32)sxi + ((u32)(s32)CF_H(e, 0x8C) + (u32)r31) - (u32)(CF_S(e, 0x14) >> 1);
    }
    CF_S(e, 0x68) = PPC_FCTIWZ(sy.v);
    CF_F(e, 0x54) = q;
    CF_F(e, 0x3C) = q;
    CF_W(e, 0x7C) = CF_W(e, 0x78);
}

/* fn_800D1BF8 (la llama fn_800D1754): la matriz de proyección 4×4 de la CObj según su tipo (+0x50, u8): 1 perspectiva
 * (+0x40 fov, +0x44 aspecto), 2 frustum y 3 ortográfica (+0x40/+0x44/+0x48/+0x4C), con near/far en +0x38/+0x3C; devuelve 0
 * (1 en la ortográfica), el tipo de GX que espera fn_800D1B6C. Con otro tipo no escribe nada y devuelve su r31 sin
 * iniciar: el del llamador, que en la consola es el r31 de fn_800D1754 (fctiwz(+0x14 − ancho), cf1754_r31) */
s32 fn_800D1BF8(void* cobj, void* m) {
    u8* c = (u8*)cobj;

    switch (c[0x50]) {
    case 1:
        C_MTXPerspective((f32*)m, CF_F(c, 0x40), CF_F(c, 0x44), CF_F(c, 0x38), CF_F(c, 0x3C));
        return 0;
    case 2:
        C_MTXFrustum((f32*)m, CF_F(c, 0x40), CF_F(c, 0x44), CF_F(c, 0x48), CF_F(c, 0x4C), CF_F(c, 0x38), CF_F(c, 0x3C));
        return 0;
    case 3:
        C_MTXOrtho((f32*)m, CF_F(c, 0x40), CF_F(c, 0x44), CF_F(c, 0x48), CF_F(c, 0x4C), CF_F(c, 0x38), CF_F(c, 0x3C));
        return 1;
    default:
        return cf1754_r31;
    }
}

/* fn_800D1CB8 (tipo 109 de fn_800D8D50): elemento e = (u8)unkEC con personaje: +0x80 = +0x27C y +0x78 = +0x260 del
 * personaje; si no es -1, compara con el valor de antes (+0x7C): sube → fase 1 (+0x88) con 0x78 frames (+0x84), baja →
 * fase 0, y fn_800D1754. Al final, la fase pasa a 0 si el personaje tiene +0x868 ≠ 0 o el bit 0x2 o 0x80000 de +0x130 */
void fn_800D1CB8(TcgCell** pc) {
    TcgCell* c = *pc;
    u32 i = (u8)c->unkEC;
    u32 ch = CF_W(DP(u8, lbl_802772F0.v), i * 4u + 4);
    u8* e = DP(u8, lbl_802772F0.v + i * 0x90u + 0x34);
    u32 f;

    if (ch == 0) return;
    CF_W(e, 0x80) = CF_W(DP(u8, ch), 0x27C);
    CF_W(e, 0x78) = CF_W(DP(u8, ch), 0x260);
    if (CF_S(e, 0x78) != -1) {
        if (CF_S(e, 0x7C) < CF_S(e, 0x78)) {
            CF_W(e, 0x88) = 1;
            CF_H(e, 0x84) = 0x78;
        } else if (CF_S(e, 0x7C) > CF_S(e, 0x78)) {
            CF_W(e, 0x88) = 0;
        }
        fn_800D1754(e, (s32)i);
    }
    f = CF_W(DP(u8, ch), 0x130);
    if (CF_S(DP(u8, ch), 0x868) != 0 || (f & 2) || (f & 0x80000)) CF_W(e, 0x88) = 0;
}
#undef CF_W
#undef CF_S
#undef CF_F
#undef CF_H
#endif
