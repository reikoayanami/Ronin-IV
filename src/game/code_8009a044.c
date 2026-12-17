/* RKO (01/10/26 08:03) — T5.46: game/code_8009a044.c (0x8009A044-0x800A1248, G4NJDA; trozo sin nombre en el hueco entre fade.c y chr_face.c): textos de pantalla (print_shift_jis, print_save_data_stats, print_shop_text, print_score_attack_score), fn_8009F5F0, fn_8009FBD4, fn_8009FD8C, fn_8009FF68, fn_800A0434/0498/0504, fn_800A068C, seq_init_options_ y vecinas (90 funciones). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void Debug_PadPollRawQueueCount();
void DeleteAllObj();
void F_LoadMalloc();
void GObj_CreateProcWithCallback();
void HSD_CObjAlloc();
void HSD_CObjGetInterest();
void HSD_CObjGetScissor();
void HSD_CObjGetViewportf();
void HSD_CObjSetEyePosition();
void HSD_CObjSetFar();
void HSD_CObjSetFlags();
void HSD_CObjSetInterest();
void HSD_CObjSetNear();
void HSD_CObjSetOrtho();
void HSD_CObjSetPerspective();
void HSD_CObjSetProjectionType();
void HSD_CObjSetRoll();
void HSD_CObjSetScissorx4();
void HSD_CObjSetViewportfx4();
void HSD_JObjGetDObj();
void HSD_JObjWalkTree();
void HSD_LObjLoadDesc();
void HSD_MObjCompileTev();
void HSD_Rand();
void SLIB_M_Free__FUlPv();
void SetToonTObj();
void TskExecFunc();
void TskFree();
void TskSetPrevMalloc();
void call_zz_80090800_();
void fn_8000ABD4();
void fn_8000ABE8();
void fn_8000B010();
void fn_8000B024();
void fn_8000B038();
void fn_800116D0();
void fn_80012140();
void fn_80014CC4();
void fn_8002E638();
void fn_80041FF8();
void fn_800430AC();
void fn_80064120();
void fn_800641A4();
void fn_800651A4();
void fn_800654B4();
void fn_800655C4();
void fn_8006593C();
void fn_80066F6C();
void fn_8006BBF0();
void fn_8006BC48();
void fn_8006BF90();
void fn_800710B0();
void fn_8007A8B8();
void fn_8007E478();
void fn_8007ECD8();
void fn_80082364();
void fn_800824EC();
void fn_800828E8();
void fn_80082FC4();
void fn_800849C0();
void fn_800849F4();
void fn_80084AB0();
void fn_80084BB4();
void fn_80084BE4();
void fn_80084C0C();
void fn_80084C84();
void fn_80089244();
void fn_80089308();
void fn_800907CC();
void fn_800907E0();
void fn_800908C8();
void fn_80090A84();
void fn_801D7D88();
void fn_801D7E68();
void fn_801D8520();
void fn_801D86B8();
void fn_801D8E20();
void fn_801D8E70();
void fn_801D8F38();
void get_lpCTD();
void get_texture_by_id();
void handle_controller_inputs();
void init_tpl2();
extern u8 jumptable_8020D300[];
extern u8 jumptable_8020D3C0[];
extern u8 jumptable_8020DC44[];
extern u8 lbl_802018E8[];
extern u8 lbl_80201B34[];
extern u8 lbl_80201CF0[];
extern u8 lbl_80201D00[];
extern u8 lbl_8020DBE0[];
extern u8 lbl_8020DC28[];
extern u8 lbl_80211488[];
extern u8 lbl_8021166C[];
extern u8 lbl_80222BA8[];
extern u8 lbl_80222EB0[];
extern u8 lbl_80222FB0[];
extern u8 lbl_802231E8[];
extern u8 lbl_802233A8[];
extern u8 lbl_8022342C[];
extern u8 lbl_80224B58[];
extern u8 lbl_802261C8[];
extern u8 lbl_802261D8[];
extern u8 lbl_80276990[8];
extern u8 lbl_8027703C[4];
extern u8 lbl_802771B8[8];
extern u8 lbl_802771C0[8];
extern u8 lbl_80277AC2[1];
extern u8 lbl_80277AC3[5];
extern const gf32 lbl_80279420;
extern const gf32 lbl_80279424;
extern const gf32 lbl_80279428;
extern const gf32 lbl_8027942C;
extern const gf32 lbl_80279430;
extern const gf32 lbl_80279434;
extern const gf32 lbl_80279438;
extern const gf32 lbl_8027943C;
extern const gf32 lbl_80279440;
extern const gf64 lbl_80279448;
extern const gf32 lbl_80279450;
extern const gf32 lbl_80279454;
extern const gf32 lbl_80279458;
extern const gf32 lbl_8027945C;
extern const gf64 lbl_80279470;
extern const gf32 lbl_80279478;
extern const gf32 lbl_8027947C;
extern const gf64 lbl_80279480;
extern const gf32 lbl_80279488;
extern const gf32 lbl_8027948C;
extern const gf64 lbl_80279490;
extern const gf32 lbl_80279498;
extern const gf64 lbl_8027949C;
extern const gf64 lbl_802794A4;
extern const gf32 lbl_802794AC;
extern const gf32 lbl_802794B0;
extern const gf32 lbl_802794B4;
extern const gf32 lbl_802794B8;
extern const gf32 lbl_802794BC;
extern const gf32 lbl_802794C0;
extern const gf32 lbl_802794C4;
extern const gf32 lbl_802794C8;
extern const u8 lbl_802794CC[3];
extern const gf32 lbl_802794D0;
extern const gf32 lbl_802794D4;
extern const gf64 lbl_802794D8;
extern const gf32 lbl_802794E0;
extern const u8 lbl_802794E4[5];
extern const gf32 lbl_802794EC;
extern const gf32 lbl_802794F0;
extern const gf64 lbl_802794F4;
extern const gf64 lbl_802794FC;
extern const u8 lbl_80279504[6];
extern const u8 lbl_8027950C[8];
extern const gf64 lbl_80279518;
extern const gf32 lbl_80279520;
extern const gf32 lbl_80279524;
extern const gf32 lbl_80279528;
extern const gf64 lbl_80279530;
extern const gf64 lbl_80279538;
extern const gf64 lbl_80279540;
extern const gf32 lbl_80279548;
extern const gf32 lbl_8027954C;
extern const gf32 lbl_80279550;
extern const gf64 lbl_80279558;
extern const gf32 lbl_80279560;
extern const gf32 lbl_80279564;
extern const gf32 lbl_80279568;
extern const gf32 lbl_8027956C;
extern const gf32 lbl_80279570;
extern const gf32 lbl_80279574;
extern const gf32 lbl_80279578;
extern const gf32 lbl_8027957C;
extern const gf64 lbl_80279580;
extern const gf32 lbl_80279588;
extern const gf64 lbl_8027958C;
extern const u8 lbl_80279594[5];
extern const gf64 lbl_802795A0;
extern const gf64 lbl_802795A8;
extern const gf32 lbl_802795B0;
extern const gf32 lbl_802795B4;
extern const gf64 lbl_802795B8;
extern const gf32 lbl_802795C0;
extern const u8 lbl_802795C4[5];
extern const u8 lbl_802795CC[3];
extern const gf32 lbl_802795D0;
extern const gf32 lbl_802795D4;
extern const gf32 lbl_802795D8;
extern const gf32 lbl_802795DC;
extern const gf64 lbl_802795E0;
extern const gf32 lbl_802795E8;
extern const gf32 lbl_802795EC;
extern const gf32 lbl_802795F0;
extern const gf32 lbl_802795F4;
extern const gf32 lbl_802795F8;
extern const gf32 lbl_802795FC;
extern const gf32 lbl_80279600;
extern const gf32 lbl_80279604;
extern const gf64 lbl_80279608;
extern const gf32 lbl_80279610;
extern const gf32 lbl_80279614;
extern const gf32 lbl_80279618;
extern const gf32 lbl_8027961C;
extern const gf32 lbl_80279620;
extern const gf32 lbl_80279624;
extern const gf32 lbl_80279628;
extern const gf32 lbl_8027962C;
extern const gf32 lbl_80279630;
extern const gf32 lbl_80279634;
extern const gf32 lbl_80279638;
extern const gf32 lbl_8027963C;
extern const gf32 lbl_80279640;
extern const gf32 lbl_80279644;
extern const gf32 lbl_80279648;
extern const gf32 lbl_8027964C;
extern const gf32 lbl_80279650;
extern const gf64 lbl_80279658;
extern const gf32 lbl_80279660;
extern const gf32 lbl_80279664;
extern const gf32 lbl_80279668;
extern const gf32 lbl_8027966C;
extern const gf32 lbl_80279670;
extern const gf64 lbl_80279678;
extern const gf32 lbl_80279680;
extern const gf32 lbl_80279684;
extern const gf32 lbl_80279688;
extern const gf32 lbl_8027968C;
extern const gf32 lbl_80279690;
extern const gf32 lbl_80279694;
void memset();
void movement_set_chr();
void print_text_to_screen();
void seq_init();
void set_alpha();
void set_rgb();
void set_rgba();
void set_tex_stretch();
void sprintf();
void fn_8009A044();
void print_shift_jis();
void fn_8009A350();
void fn_8009A420();
void fn_8009A4B8();
void fn_8009A528();
void fn_8009A5A4();
void fn_8009A5C0();
void fn_8009A5DC();
void fn_8009A5F8();
void fn_8009A614();
void fn_8009A62C();
void fn_8009A660();
void fn_8009AFC8();
void fn_8009AFD4();
void fn_8009AFE0();
void fn_8009AFEC();
void fn_8009AFF8();
void fn_8009B004();
void fn_8009B020();
void fn_8009B048();
void fn_8009B488();
void fn_8009B4C8();
void fn_8009B514();
void fn_8009B58C();
void fn_8009B604();
void fn_8009B704();
void fn_8009B7DC();
void fn_8009B90C();
void fn_8009BA2C();
void fn_8009BB8C();
void fn_8009BF84();
void fn_8009C328();
void fn_8009C490();
void print_save_data_stats();
void fn_8009CFB8();
void fn_8009D1CC();
void print_shop_text();
void fn_8009DB6C();
void fn_8009DC7C();
void fn_8009DD34();
void print_score_attack_score();
void fn_8009E29C();
void fn_8009E2A0();
void fn_8009E840();
void fn_8009E9E0();
void fn_8009EB94();
void fn_8009ECEC();
void fn_8009EE08();
void fn_8009EF24();
void fn_8009EFE4();
void fn_8009F0A4();
void fn_8009F178();
void fn_8009F24C();
void fn_8009F320();
void fn_8009F5F0();
void call_zz_8006bc48_1();
void fn_8009F8E0();
void call_zz_800641a4_();
void fn_8009F92C();
void fn_8009F9E0();
void fn_8009FAFC();
void fn_8009FB00();
void fn_8009FBD4();
void fn_8009FC68();
void fn_8009FD8C();
void fn_8009FF68();
void fn_800A0198();
void fn_800A02A8();
void fn_800A0370();
void fn_800A0410();
void fn_800A0434();
void fn_800A0498();
void fn_800A0504();
void fn_800A05C8();
void fn_800A0638();
void fn_800A0684();
void fn_800A0688();
void fn_800A068C();
void fn_800A0694();
void fn_800A0700();
void call_zz_8006bc48_2();
void fn_800A0728();
void fn_800A0798();
void fn_800A07C4();
void fn_800A07F4();
void fn_800A08B8();
void fn_800A0F38();
void fn_800A104C();
void seq_init_options_();

asm void fn_8009A044() {
    nofralloc
    cmplwi r4, 0x0
    bne lbl_8009A054
    li r3, 0x0
    blr
lbl_8009A054:
    lwz r5, 0x14(r3)
    li r3, 0x0
    lwz r0, 0x5c(r5)
    add r4, r0, r4
lbl_8009A064:
    lbz r0, 0x3(r4)
    cmplwi r0, 0x80
    blt lbl_8009A078
    cmplwi r0, 0x9f
    ble lbl_8009A080
lbl_8009A078:
    cmplwi r0, 0xe0
    blt lbl_8009A08C
lbl_8009A080:
    addi r3, r3, 0x1
    addi r4, r4, 0x4
    b lbl_8009A090
lbl_8009A08C:
    addi r4, r4, 0x4
lbl_8009A090:
    lwz r0, 0x0(r4)
    cmpwi r0, 0x1a
    bne lbl_8009A064
    blr
}

asm void print_shift_jis() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    cmplwi r9, 0x0
    stw r0, 0x44(r1)
    stmw r21, 0x14(r1)
    mr r22, r4
    mr r23, r5
    mr r24, r6
    mr r25, r7
    mr r28, r22
    beq lbl_8009A33C
    cmplwi r10, 0x0
    beq lbl_8009A33C
    lwz r3, 0x14(r3)
    mr r27, r9
    li r30, 0x0
    li r21, 0x0
    lwz r0, 0x5c(r3)
    li r29, 0x0
    add r26, r0, r10
    lwz r0, 0x10(r26)
    cmpwi r0, 0x0
    bne lbl_8009A130
    lwz r0, 0x8(r26)
    li r3, 0xff
    lbz r6, 0xc(r26)
    divw r3, r3, r0
    lwz r0, 0x4(r26)
    lbz r5, 0xd(r26)
    lbz r4, 0xe(r26)
    stb r6, 0xc(r1)
    stb r5, 0xd(r1)
    mullw r0, r3, r0
    stb r4, 0xe(r1)
    stb r0, 0xf(r1)
    b lbl_8009A150
lbl_8009A130:
    lbz r5, 0x0(r8)
    lbz r4, 0x1(r8)
    lbz r3, 0x2(r8)
    lbz r0, 0x3(r8)
    stb r5, 0xc(r1)
    stb r4, 0xd(r1)
    stb r3, 0xe(r1)
    stb r0, 0xf(r1)
lbl_8009A150:
    lbz r3, 0xe(r1)
    lbz r0, 0xd(r1)
    slwi r3, r3, 8
    lbz r4, 0xc(r1)
    ori r31, r3, 0xff
    rlwimi r31, r0, 16, 8, 15
    rlwimi r31, r4, 24, 0, 7
lbl_8009A16C:
    lbz r3, 0x3(r27)
    cmplwi r3, 0x80
    blt lbl_8009A180
    cmplwi r3, 0x9f
    ble lbl_8009A188
lbl_8009A180:
    cmplwi r3, 0xe0
    blt lbl_8009A24C
lbl_8009A188:
    stb r3, 0x8(r1)
    li r0, 0x0
    lbz r3, 0x2(r27)
    stb r3, 0x9(r1)
    stb r0, 0xa(r1)
    lwz r0, 0x0(r26)
    cmpw r30, r0
    bne lbl_8009A1D0
    mulli r0, r29, 0x19
    lwz r7, 0xc(r1)
    mr r5, r24
    mr r6, r25
    add r3, r22, r0
    add r4, r23, r21
    addi r8, r1, 0x8
    crclr 6
    bl print_text_to_screen
    b lbl_8009A228
lbl_8009A1D0:
    lwz r0, 0x10(r26)
    cmpwi r0, 0x0
    bne lbl_8009A204
    mulli r0, r29, 0x19
    mr r5, r24
    mr r6, r25
    mr r7, r31
    add r3, r22, r0
    add r4, r23, r21
    addi r8, r1, 0x8
    crclr 6
    bl print_text_to_screen
    b lbl_8009A228
lbl_8009A204:
    mulli r0, r29, 0x19
    lwz r7, 0xc(r1)
    mr r5, r24
    mr r6, r25
    add r3, r22, r0
    add r4, r23, r21
    addi r8, r1, 0x8
    crclr 6
    bl print_text_to_screen
lbl_8009A228:
    addi r29, r29, 0x1
    cmpwi r29, 0x16
    bne lbl_8009A240
    lwz r29, 0x14(r26)
    mr r22, r28
    addi r21, r21, 0x19
lbl_8009A240:
    addi r30, r30, 0x1
    addi r27, r27, 0x4
    b lbl_8009A324
lbl_8009A24C:
    subi r0, r3, 0xa
    cmplwi r0, 0x2f
    bgt lbl_8009A320
    lis r3, jumptable_8020D300@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020D300@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r29, 0x14(r26)
    mr r22, r28
    addi r21, r21, 0x19
    b lbl_8009A320
    li r0, 0x0
    stw r0, 0x14(r26)
    b lbl_8009A320
    li r0, 0x1
    addi r29, r29, 0x1
    stw r0, 0x14(r26)
    b lbl_8009A320
    li r0, 0x2
    addi r29, r29, 0x2
    stw r0, 0x14(r26)
    b lbl_8009A320
    li r0, 0x3
    addi r29, r29, 0x3
    stw r0, 0x14(r26)
    b lbl_8009A320
    li r0, 0x4
    addi r29, r29, 0x4
    stw r0, 0x14(r26)
    b lbl_8009A320
    li r0, 0x5
    addi r29, r29, 0x5
    stw r0, 0x14(r26)
    b lbl_8009A320
    li r0, 0x6
    addi r29, r29, 0x6
    stw r0, 0x14(r26)
    b lbl_8009A320
    li r0, 0x7
    addi r29, r29, 0x7
    stw r0, 0x14(r26)
    b lbl_8009A320
    li r0, 0x8
    addi r29, r29, 0x8
    stw r0, 0x14(r26)
    b lbl_8009A320
    li r0, 0x9
    addi r29, r29, 0x9
    stw r0, 0x14(r26)
    b lbl_8009A320
    addi r22, r22, 0xc
lbl_8009A320:
    addi r27, r27, 0x4
lbl_8009A324:
    lwz r0, 0x0(r26)
    cmpw r30, r0
    bgt lbl_8009A33C
    lwz r0, 0x0(r27)
    cmpwi r0, 0x1a
    bne lbl_8009A16C
lbl_8009A33C:
    lmw r21, 0x14(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8009A350() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r8, 0x0
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r26, r3
    mr r27, r4
    mr r28, r5
    mr r29, r6
    mr r30, r7
    beq lbl_8009A40C
    lwz r3, 0x14(r26)
    lwz r0, 0x5c(r3)
    add r31, r0, r8
    bl get_lpCTD
    li r4, 0x0
    stw r4, 0x0(r31)
    mulli r0, r27, 0xf4
    stw r4, 0x4(r31)
    stw r29, 0xc(r31)
    stw r30, 0x10(r31)
    stw r4, 0x14(r31)
    lwz r3, 0x8(r3)
    add r3, r3, r0
    lwz r4, 0xa0(r3)
    cmplwi r4, 0x0
    beq lbl_8009A40C
    lwz r3, 0x14(r26)
    li r5, 0x0
    lwz r0, 0x5c(r3)
    add r3, r0, r4
lbl_8009A3CC:
    lbz r0, 0x3(r3)
    cmplwi r0, 0x80
    blt lbl_8009A3E0
    cmplwi r0, 0x9f
    ble lbl_8009A3E8
lbl_8009A3E0:
    cmplwi r0, 0xe0
    blt lbl_8009A3F4
lbl_8009A3E8:
    addi r5, r5, 0x1
    addi r3, r3, 0x4
    b lbl_8009A3F8
lbl_8009A3F4:
    addi r3, r3, 0x4
lbl_8009A3F8:
    lwz r0, 0x0(r3)
    cmpwi r0, 0x1a
    bne lbl_8009A3CC
    divw r0, r28, r5
    stw r0, 0x8(r31)
lbl_8009A40C:
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8009A420() {
    nofralloc
    cmplwi r4, 0x0
    beqlr
    cmplwi r5, 0x0
    beqlr
    lwz r3, 0x14(r3)
    li r6, 0x0
    lwz r0, 0x5c(r3)
    add r5, r0, r5
lbl_8009A440:
    lbz r0, 0x3(r4)
    cmplwi r0, 0x80
    blt lbl_8009A454
    cmplwi r0, 0x9f
    ble lbl_8009A45C
lbl_8009A454:
    cmplwi r0, 0xe0
    blt lbl_8009A468
lbl_8009A45C:
    addi r6, r6, 0x1
    addi r4, r4, 0x4
    b lbl_8009A46C
lbl_8009A468:
    addi r4, r4, 0x4
lbl_8009A46C:
    lwz r0, 0x0(r4)
    cmpwi r0, 0x1a
    bne lbl_8009A440
    lwz r0, 0x0(r5)
    cmpw r6, r0
    blelr
    lwz r3, 0x4(r5)
    addi r0, r3, 0x1
    stw r0, 0x4(r5)
    lwz r3, 0x4(r5)
    lwz r0, 0x8(r5)
    cmpw r3, r0
    bltlr
    lwz r3, 0x0(r5)
    li r0, 0x0
    addi r3, r3, 0x1
    stw r3, 0x0(r5)
    stw r0, 0x4(r5)
    blr
}

asm void fn_8009A4B8() {
    nofralloc
    cmplwi r4, 0x0
    beqlr
    cmplwi r5, 0x0
    beqlr
    lwz r3, 0x14(r3)
    li r0, 0x0
    lwz r3, 0x5c(r3)
    add r5, r3, r5
    stw r0, 0x0(r5)
    lwz r0, 0x8(r5)
    stw r0, 0x4(r5)
lbl_8009A4E4:
    lbz r0, 0x3(r4)
    cmplwi r0, 0x80
    blt lbl_8009A4F8
    cmplwi r0, 0x9f
    ble lbl_8009A500
lbl_8009A4F8:
    cmplwi r0, 0xe0
    blt lbl_8009A514
lbl_8009A500:
    lwz r3, 0x0(r5)
    addi r4, r4, 0x4
    addi r0, r3, 0x1
    stw r0, 0x0(r5)
    b lbl_8009A518
lbl_8009A514:
    addi r4, r4, 0x4
lbl_8009A518:
    lwz r0, 0x0(r4)
    cmpwi r0, 0x1a
    bne lbl_8009A4E4
    blr
}

asm void fn_8009A528() {
    nofralloc
    cmplwi r4, 0x0
    bne lbl_8009A538
    li r3, 0x1
    blr
lbl_8009A538:
    cmplwi r5, 0x0
    bne lbl_8009A548
    li r3, 0x1
    blr
lbl_8009A548:
    lwz r3, 0x14(r3)
    li r6, 0x0
    lwz r3, 0x5c(r3)
lbl_8009A554:
    lbz r0, 0x3(r4)
    cmplwi r0, 0x80
    blt lbl_8009A568
    cmplwi r0, 0x9f
    ble lbl_8009A570
lbl_8009A568:
    cmplwi r0, 0xe0
    blt lbl_8009A57C
lbl_8009A570:
    addi r6, r6, 0x1
    addi r4, r4, 0x4
    b lbl_8009A580
lbl_8009A57C:
    addi r4, r4, 0x4
lbl_8009A580:
    lwz r0, 0x0(r4)
    cmpwi r0, 0x1a
    bne lbl_8009A554
    lwzx r0, r3, r5
    srwi r3, r6, 31
    srawi r4, r0, 31
    subfc r0, r6, r0
    adde r3, r4, r3
    blr
}

asm void fn_8009A5A4() {
    nofralloc
    cmplwi r5, 0x0
    beqlr
    lwz r3, 0x14(r3)
    addi r0, r5, 0x10
    lwz r3, 0x5c(r3)
    stwx r4, r3, r0
    blr
}

asm void fn_8009A5C0() {
    nofralloc
    cmplwi r5, 0x0
    beqlr
    lwz r3, 0x14(r3)
    addi r0, r5, 0xc
    lwz r3, 0x5c(r3)
    stwx r4, r3, r0
    blr
}

asm void fn_8009A5DC() {
    nofralloc
    cmplwi r5, 0x0
    beqlr
    lwz r3, 0x14(r3)
    addi r0, r5, 0x8
    lwz r3, 0x5c(r3)
    stwx r4, r3, r0
    blr
}

asm void fn_8009A5F8() {
    nofralloc
    cmplwi r5, 0x0
    beqlr
    lwz r3, 0x14(r3)
    addi r0, r5, 0x4
    lwz r3, 0x5c(r3)
    stwx r4, r3, r0
    blr
}

asm void fn_8009A614() {
    nofralloc
    cmplwi r5, 0x0
    beqlr
    lwz r3, 0x14(r3)
    lwz r3, 0x5c(r3)
    stwx r4, r3, r5
    blr
}

asm void fn_8009A62C() {
    nofralloc
    cmplwi r6, 0x0
    beqlr
    lwz r3, 0x14(r3)
    li r0, 0x0
    lwz r3, 0x5c(r3)
    add r3, r3, r6
    stw r0, 0x0(r3)
    stw r0, 0x4(r3)
    stw r4, 0x8(r3)
    stw r5, 0xc(r3)
    stw r7, 0x10(r3)
    stw r0, 0x14(r3)
    blr
}

asm void fn_8009A660() {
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
    stmw r23, 0x3c(r1)
    cmplwi r4, 0x0
    mr r31, r3
    beq lbl_8009A6C8
    clrlwi. r0, r4, 31
    beq lbl_8009A6C0
    bl fn_8009B488
    li r3, 0x1
    b lbl_8009AF84
lbl_8009A6C0:
    li r3, 0x0
    b lbl_8009AF84
lbl_8009A6C8:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_8009ACC0
    lwz r0, 0x0(r31)
    cmpwi r0, 0x0
    beq lbl_8009ACC0
    lwz r3, 0x1c(r31)
    lwz r0, 0x20(r31)
    cmpw r3, r0
    bge lbl_8009A6FC
    addi r0, r3, 0x1
    stw r0, 0x1c(r31)
lbl_8009A6FC:
    lwz r5, 0x14(r31)
    lwz r0, 0x18(r31)
    lwz r4, 0x1c(r31)
    subf r3, r5, r0
    lwz r0, 0x38(r31)
    mullw r4, r4, r3
    lwz r3, 0x20(r31)
    stw r0, 0xc(r1)
    lwz r0, 0x3c(r31)
    lbz r6, 0xc(r1)
    stw r0, 0x8(r1)
    divw r4, r4, r3
    lbz r3, 0x8(r1)
    lbz r7, 0xd(r1)
    lbz r0, 0x9(r1)
    subf r3, r6, r3
    lbz r8, 0xe(r1)
    add r10, r5, r4
    subf r4, r7, r0
    mullw r5, r10, r3
    lbz r0, 0xa(r1)
    lbz r9, 0xf(r1)
    subf r3, r8, r0
    lbz r0, 0xb(r1)
    subf r0, r9, r0
    srawi r5, r5, 8
    addze r5, r5
    mullw r4, r10, r4
    add r5, r6, r5
    stb r5, 0x34(r31)
    srawi r4, r4, 8
    addze r4, r4
    mullw r3, r10, r3
    add r4, r7, r4
    stb r4, 0x35(r31)
    srawi r3, r3, 8
    addze r3, r3
    mullw r0, r10, r0
    add r3, r8, r3
    stb r3, 0x36(r31)
    srawi r0, r0, 8
    addze r0, r0
    add r0, r9, r0
    stb r0, 0x37(r31)
    lwz r3, 0x8(r31)
    cmpwi r3, -0x1
    beq lbl_8009A7F0
    bl fn_8002E638
    cmplwi r3, 0x0
    bne lbl_8009A7CC
    li r3, 0x0
    b lbl_8009AF84
lbl_8009A7CC:
    lwz r0, 0x878(r3)
    cmpwi r0, 0x0
    beq lbl_8009A7E8
    lwz r3, 0xc(r31)
    addi r0, r3, 0x1
    clrlwi r0, r0, 31
    b lbl_8009A7F4
lbl_8009A7E8:
    lwz r0, 0xc(r31)
    b lbl_8009A7F4
lbl_8009A7F0:
    lwz r0, 0xc(r31)
lbl_8009A7F4:
    cmpwi r0, 0x2
    beq lbl_8009A9E4
    bge lbl_8009A810
    cmpwi r0, 0x0
    beq lbl_8009A820
    bge lbl_8009A900
    b lbl_8009AB9C
lbl_8009A810:
    cmpwi r0, 0x4
    beq lbl_8009A9E4
    bge lbl_8009AB9C
    b lbl_8009AAC0
lbl_8009A820:
    lfs f28, lbl_80279420(r2)
    mr r29, r31
    li r23, 0x0
lbl_8009A82C:
    lfs f1, 0x40(r29)
    lfs f0, 0x180(r29)
    fadds f0, f1, f0
    stfs f0, 0x40(r29)
    lfs f0, 0x40(r29)
    fcmpo cr0, f0, f28
    ble lbl_8009A8EC
    lfs f0, lbl_80279424(r2)
    stfs f0, 0x40(r29)
    lwz r24, 0x24(r31)
    bl HSD_Rand
    clrlwi r3, r3, 16
    lis r0, 0x4330
    mullw r3, r24, r3
    stw r0, 0x10(r1)
    lfd f1, lbl_80279448(r2)
    srawi r0, r3, 16
    addze r0, r0
    add r0, r24, r0
    subf r0, r23, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f1
    stfs f0, 0x180(r29)
    bl HSD_Rand
    lis r4, 0x8889
    lis r0, 0x4330
    subi r4, r4, 0x7777
    stw r0, 0x18(r1)
    mulhw r0, r4, r3
    lfd f2, lbl_80279448(r2)
    lfs f0, lbl_80279428(r2)
    add r0, r0, r3
    srawi r0, r0, 8
    srwi r4, r0, 31
    add r0, r0, r4
    mulli r0, r0, 0x1e0
    subf r0, r0, r3
    xoris r0, r0, 0x8000
    stw r0, 0x1c(r1)
    lfd f1, 0x18(r1)
    fsubs f1, f1, f2
    stfs f1, 0x44(r29)
    lfs f1, 0x180(r29)
    fcmpo cr0, f1, f0
    bge lbl_8009A8EC
    stfs f0, 0x180(r29)
lbl_8009A8EC:
    addi r23, r23, 0x1
    addi r29, r29, 0x8
    cmpwi r23, 0x28
    blt lbl_8009A82C
    b lbl_8009AB9C
lbl_8009A900:
    lfs f28, lbl_80279424(r2)
    mr r29, r31
    li r23, 0x0
lbl_8009A90C:
    lfs f1, 0x40(r29)
    lfs f0, 0x180(r29)
    fsubs f0, f1, f0
    stfs f0, 0x40(r29)
    lfs f0, 0x40(r29)
    fcmpo cr0, f0, f28
    bge lbl_8009A9D0
    lfs f0, lbl_80279420(r2)
    stfs f0, 0x40(r29)
    lwz r24, 0x24(r31)
    bl HSD_Rand
    clrlwi r3, r3, 16
    lis r0, 0x4330
    mullw r3, r24, r3
    stw r0, 0x18(r1)
    lfd f1, lbl_80279448(r2)
    srawi r0, r3, 16
    addze r0, r0
    add r0, r24, r0
    subf r0, r23, r0
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f1
    stfs f0, 0x180(r29)
    bl HSD_Rand
    lis r4, 0x8889
    lis r0, 0x4330
    subi r4, r4, 0x7777
    stw r0, 0x10(r1)
    mulhw r0, r4, r3
    lfd f2, lbl_80279448(r2)
    lfs f0, lbl_8027942C(r2)
    add r0, r0, r3
    srawi r0, r0, 8
    srwi r4, r0, 31
    add r0, r0, r4
    mulli r0, r0, 0x1e0
    subf r0, r0, r3
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    stfs f1, 0x44(r29)
    lfs f1, 0x180(r29)
    fcmpo cr0, f1, f0
    ble lbl_8009A9D0
    stfs f0, 0x180(r29)
lbl_8009A9D0:
    addi r23, r23, 0x1
    addi r29, r29, 0x8
    cmpwi r23, 0x28
    blt lbl_8009A90C
    b lbl_8009AB9C
lbl_8009A9E4:
    lfs f28, lbl_80279430(r2)
    mr r29, r31
    li r23, 0x0
lbl_8009A9F0:
    lfs f1, 0x44(r29)
    lfs f0, 0x184(r29)
    fadds f0, f1, f0
    stfs f0, 0x44(r29)
    lfs f0, 0x44(r29)
    fcmpo cr0, f0, f28
    ble lbl_8009AAAC
    lfs f0, lbl_80279424(r2)
    stfs f0, 0x44(r29)
    lwz r24, 0x24(r31)
    bl HSD_Rand
    clrlwi r3, r3, 16
    lis r0, 0x4330
    mullw r3, r24, r3
    stw r0, 0x18(r1)
    lfd f1, lbl_80279448(r2)
    srawi r0, r3, 16
    addze r0, r0
    add r0, r24, r0
    subf r0, r23, r0
    xoris r0, r0, 0x8000
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f1
    stfs f0, 0x184(r29)
    bl HSD_Rand
    lis r4, 0x6666
    lis r0, 0x4330
    addi r4, r4, 0x6667
    stw r0, 0x10(r1)
    mulhw r0, r4, r3
    lfd f2, lbl_80279448(r2)
    lfs f0, lbl_80279428(r2)
    srawi r0, r0, 8
    srwi r4, r0, 31
    add r0, r0, r4
    mulli r0, r0, 0x280
    subf r0, r0, r3
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    stfs f1, 0x40(r29)
    lfs f1, 0x184(r29)
    fcmpo cr0, f1, f0
    bge lbl_8009AAAC
    stfs f0, 0x184(r29)
lbl_8009AAAC:
    addi r23, r23, 0x1
    addi r29, r29, 0x8
    cmpwi r23, 0x28
    blt lbl_8009A9F0
    b lbl_8009AB9C
lbl_8009AAC0:
    lfs f28, lbl_80279424(r2)
    mr r29, r31
    li r23, 0x0
lbl_8009AACC:
    lfs f1, 0x44(r29)
    lfs f0, 0x184(r29)
    fadds f0, f1, f0
    stfs f0, 0x44(r29)
    lfs f0, 0x44(r29)
    fcmpo cr0, f0, f28
    bge lbl_8009AB8C
    lfs f0, lbl_80279430(r2)
    stfs f0, 0x44(r29)
    lwz r24, 0x24(r31)
    bl HSD_Rand
    clrlwi r3, r3, 16
    lis r0, 0x4330
    mullw r3, r24, r3
    stw r0, 0x18(r1)
    lfd f1, lbl_80279448(r2)
    srawi r0, r3, 16
    addze r0, r0
    add r0, r24, r0
    subf r0, r23, r0
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f1
    stfs f0, 0x184(r29)
    bl HSD_Rand
    lis r4, 0x6666
    lis r0, 0x4330
    addi r4, r4, 0x6667
    stw r0, 0x10(r1)
    mulhw r0, r4, r3
    lfd f2, lbl_80279448(r2)
    lfs f0, lbl_8027942C(r2)
    srawi r0, r0, 8
    srwi r4, r0, 31
    add r0, r0, r4
    mulli r0, r0, 0x280
    subf r0, r0, r3
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x10(r1)
    fsubs f1, f1, f2
    stfs f1, 0x40(r29)
    lfs f1, 0x184(r29)
    fcmpo cr0, f1, f0
    ble lbl_8009AB8C
    stfs f0, 0x184(r29)
lbl_8009AB8C:
    addi r23, r23, 0x1
    addi r29, r29, 0x8
    cmpwi r23, 0x28
    blt lbl_8009AACC
lbl_8009AB9C:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    beq lbl_8009AC48
    bge lbl_8009ACC0
    cmpwi r0, 0x0
    bge lbl_8009ABB8
    b lbl_8009ACC0
lbl_8009ABB8:
    lwz r3, 0x8(r31)
    bl fn_8002E638
    cmplwi r3, 0x0
    bne lbl_8009ABD0
    li r3, 0x0
    b lbl_8009AF84
lbl_8009ABD0:
    lwz r0, 0x28(r31)
    cmpwi r0, 0x0
    bne lbl_8009AC2C
    lwz r3, 0x128(r3)
    clrrwi. r0, r3, 31
    beq lbl_8009ABF0
    rlwinm. r0, r3, 0, 16, 16
    beq lbl_8009ACC0
lbl_8009ABF0:
    lbz r0, 0x35(r31)
    lbz r5, 0x36(r31)
    slwi r4, r0, 16
    lbz r0, 0x34(r31)
    lwz r3, 0x34(r31)
    rlwimi r4, r5, 8, 16, 23
    rlwimi r4, r0, 24, 0, 7
    bl fn_8009B004
    li r3, 0x0
    li r4, 0x100
    li r5, 0xa
    bl fn_8009B020
    li r0, 0x1
    stw r0, 0x28(r31)
    b lbl_8009ACC0
lbl_8009AC2C:
    lwz r3, 0x1c(r31)
    lwz r0, 0x20(r31)
    cmpw r3, r0
    bne lbl_8009ACC0
    li r0, 0x0
    stw r0, 0x0(r31)
    b lbl_8009ACC0
lbl_8009AC48:
    lwz r3, 0x2c(r31)
    cmpwi r3, 0x0
    beq lbl_8009AC60
    subi r0, r3, 0x1
    stw r0, 0x2c(r31)
    b lbl_8009ACC0
lbl_8009AC60:
    lwz r0, 0x28(r31)
    cmpwi r0, 0x0
    bne lbl_8009ACA8
    lbz r0, 0x35(r31)
    lbz r5, 0x36(r31)
    slwi r4, r0, 16
    lbz r0, 0x34(r31)
    lwz r3, 0x34(r31)
    rlwimi r4, r5, 8, 16, 23
    rlwimi r4, r0, 24, 0, 7
    bl fn_8009B004
    li r3, 0x0
    li r4, 0x100
    li r5, 0xa
    bl fn_8009B020
    li r0, 0x1
    stw r0, 0x28(r31)
    b lbl_8009ACC0
lbl_8009ACA8:
    lwz r3, 0x1c(r31)
    lwz r0, 0x20(r31)
    cmpw r3, r0
    bne lbl_8009ACC0
    li r0, 0x0
    stw r0, 0x0(r31)
lbl_8009ACC0:
    lwz r0, 0x0(r31)
    cmpwi r0, 0x0
    beq lbl_8009AF80
    lwz r5, 0xc(r31)
    li r3, 0x4000
    lwz r0, 0x10(r31)
    cmpwi r5, 0x4
    srawi r4, r0, 31
    srawi r0, r0, 31
    and r3, r3, r4
    bne lbl_8009AE6C
    li r23, 0x0
    lfs f28, lbl_80279434(r2)
    lfs f29, lbl_80279438(r2)
    mr r30, r31
    lfs f30, lbl_8027943C(r2)
    mr r28, r23
    lfd f31, lbl_80279448(r2)
    mr r27, r23
    mr r26, r23
    ori r25, r3, 0x26
    lis r29, 0x4330
lbl_8009AD18:
    lwz r0, 0x30(r31)
    li r3, 0xd
    lfs f0, 0x44(r30)
    xoris r0, r0, 0x8000
    lfs f1, 0x40(r30)
    stw r0, 0x1c(r1)
    fsubs f5, f0, f29
    lwz r6, lbl_8027703C(r13)
    fsubs f4, f1, f28
    stw r29, 0x18(r1)
    lwz r4, 0x10(r31)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f31
    fmuls f0, f30, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
    neg r0, r0
    extsh r5, r0
    addi r0, r5, 0x2
    srawi r7, r0, 2
    addi r0, r7, 0x1000
    rlwinm r5, r0, 2, 16, 29
    rlwinm r0, r7, 2, 16, 29
    lfsx f3, r6, r5
    lfsx f2, r6, r0
    fmuls f1, f5, f3
    fmuls f0, f5, f2
    fmadds f1, f4, f2, f1
    fmsubs f27, f4, f3, f0
    fadds f26, f1, f29
    fadds f27, f27, f28
    bl init_tpl2
    mr r3, r25
    bl fn_80084C0C
    fctiwz f1, f27
    fctiwz f0, f26
    stfd f1, 0x20(r1)
    stfd f0, 0x28(r1)
    lwz r3, 0x24(r1)
    lwz r4, 0x2c(r1)
    bl fn_80084BB4
    lwz r4, 0x30(r31)
    li r3, 0x800
    stw r29, 0x30(r1)
    addi r0, r4, 0x5a
    neg r0, r0
    xoris r0, r0, 0x8000
    stw r0, 0x34(r1)
    lfd f0, 0x30(r1)
    fsubs f1, f0, f31
    bl fn_800849F4
    li r3, 0x2
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    subfic r3, r27, 0x140
    subfic r0, r28, 0x80
    extsh r3, r3
    extsh r4, r0
    bl set_tex_stretch
    lfs f1, lbl_80279440(r2)
    bl fn_80084AB0
    lbz r0, 0x37(r31)
    subf. r5, r26, r0
    bge lbl_8009AE24
    li r5, 0x0
lbl_8009AE24:
    lbz r0, 0x36(r31)
    lbz r3, 0x35(r31)
    slwi r0, r0, 8
    lbz r4, 0x34(r31)
    slwi r3, r3, 16
    or r0, r5, r0
    slwi r4, r4, 24
    or r0, r3, r0
    or r3, r4, r0
    bl set_rgba
    addi r23, r23, 0x1
    addi r28, r28, 0x3
    cmpwi r23, 0x28
    addi r27, r27, 0x4
    addi r26, r26, 0x2
    addi r30, r30, 0x8
    blt lbl_8009AD18
    b lbl_8009AF80
lbl_8009AE6C:
    cmpwi r5, 0x2
    beq lbl_8009AE7C
    cmpwi r5, 0x3
    bne lbl_8009AE84
lbl_8009AE7C:
    li r0, 0x5a
    b lbl_8009AE88
lbl_8009AE84:
    li r0, 0x0
lbl_8009AE88:
    li r23, 0x0
    lfd f31, lbl_80279448(r2)
    mr r25, r31
    ori r24, r3, 0x26
    mr r26, r23
    mr r27, r23
    mr r28, r23
    xoris r29, r0, 0x8000
    lis r30, 0x4330
lbl_8009AEAC:
    lwz r4, 0x10(r31)
    li r3, 0xd
    bl init_tpl2
    mr r3, r24
    bl fn_80084C0C
    li r3, 0x2
    li r4, 0x0
    li r5, 0x0
    bl fn_80084C84
    lfs f1, 0x40(r25)
    lfs f0, 0x44(r25)
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x30(r1)
    stfd f0, 0x28(r1)
    lwz r3, 0x34(r1)
    lwz r4, 0x2c(r1)
    bl fn_80084BB4
    subfic r3, r27, 0x140
    subfic r0, r26, 0x80
    extsh r3, r3
    extsh r4, r0
    bl set_tex_stretch
    lfs f1, lbl_80279440(r2)
    bl fn_80084AB0
    stw r29, 0x24(r1)
    li r3, 0x800
    stw r30, 0x20(r1)
    lfd f0, 0x20(r1)
    fsubs f1, f0, f31
    bl fn_800849F4
    lbz r0, 0x37(r31)
    subf. r5, r28, r0
    bge lbl_8009AF38
    li r5, 0x0
lbl_8009AF38:
    lbz r0, 0x36(r31)
    lbz r3, 0x35(r31)
    slwi r0, r0, 8
    lbz r4, 0x34(r31)
    slwi r3, r3, 16
    or r0, r5, r0
    slwi r4, r4, 24
    or r0, r3, r0
    or r3, r4, r0
    bl set_rgba
    bl fn_800849C0
    addi r23, r23, 0x1
    addi r26, r26, 0x3
    cmpwi r23, 0x28
    addi r27, r27, 0x4
    addi r28, r28, 0x2
    addi r25, r25, 0x8
    blt lbl_8009AEAC
lbl_8009AF80:
    li r3, 0x0
lbl_8009AF84:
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
    lmw r23, 0x3c(r1)
    lwz r0, 0xc4(r1)
    mtlr r0
    addi r1, r1, 0xc0
    blr
}

asm void fn_8009AFC8() {
    nofralloc
    lwz r4, lbl_802771B8(r13)
    stw r3, 0x30(r4)
    blr
}

asm void fn_8009AFD4() {
    nofralloc
    lwz r4, lbl_802771B8(r13)
    stw r3, 0xc(r4)
    blr
}

asm void fn_8009AFE0() {
    nofralloc
    lwz r4, lbl_802771B8(r13)
    stw r3, 0x4(r4)
    blr
}

asm void fn_8009AFEC() {
    nofralloc
    lwz r4, lbl_802771B8(r13)
    stw r3, 0x2c(r4)
    blr
}

asm void fn_8009AFF8() {
    nofralloc
    lwz r4, lbl_802771B8(r13)
    stw r3, 0x0(r4)
    blr
}

asm void fn_8009B004() {
    nofralloc
    lwz r5, lbl_802771B8(r13)
    stw r3, 0x38(r5)
    lwz r5, lbl_802771B8(r13)
    stw r4, 0x3c(r5)
    lwz r4, lbl_802771B8(r13)
    stw r3, 0x34(r4)
    blr
}

asm void fn_8009B020() {
    nofralloc
    lwz r6, lbl_802771B8(r13)
    li r0, 0x0
    stw r3, 0x14(r6)
    lwz r3, lbl_802771B8(r13)
    stw r4, 0x18(r3)
    lwz r3, lbl_802771B8(r13)
    stw r0, 0x1c(r3)
    lwz r3, lbl_802771B8(r13)
    stw r5, 0x20(r3)
    blr
}

asm void fn_8009B048() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stfd f30, 0x40(r1)
    psq_st f30, 0x48(r1), 0, 0
    stmw r26, 0x28(r1)
    lwz r11, lbl_802771B8(r13)
    srwi r0, r10, 31
    add r0, r0, r10
    li r10, 0x0
    stw r4, 0x0(r11)
    srawi r28, r0, 1
    lwz r12, 0x68(r1)
    li r4, -0x100
    stw r5, 0x4(r11)
    li r0, -0x1
    cmplwi r3, 0x0
    mr r5, r11
    stw r6, 0xc(r11)
    stw r7, 0x14(r11)
    stw r8, 0x18(r11)
    stw r10, 0x1c(r11)
    stw r9, 0x20(r11)
    stw r12, 0x10(r11)
    stw r28, 0x24(r11)
    stw r10, 0x28(r11)
    stw r4, 0x38(r11)
    stw r0, 0x3c(r11)
    stw r4, 0x34(r11)
    beq lbl_8009B0F4
    lwz r0, 0x4(r3)
    stw r0, 0x8(r11)
    lwz r0, 0x878(r3)
    cmpwi r0, 0x0
    beq lbl_8009B0EC
    lwz r3, 0xc(r11)
    addi r0, r3, 0x1
    clrlwi r3, r0, 31
    b lbl_8009B0FC
lbl_8009B0EC:
    lwz r3, 0xc(r11)
    b lbl_8009B0FC
lbl_8009B0F4:
    lwz r3, 0xc(r11)
    stw r0, 0x8(r11)
lbl_8009B0FC:
    cmpwi r3, 0x2
    beq lbl_8009B2C8
    bge lbl_8009B118
    cmpwi r3, 0x0
    beq lbl_8009B128
    bge lbl_8009B1F8
    b lbl_8009B464
lbl_8009B118:
    cmpwi r3, 0x4
    beq lbl_8009B2C8
    bge lbl_8009B464
    b lbl_8009B398
lbl_8009B128:
    lis r3, 0x8889
    lfd f31, lbl_80279448(r2)
    lfs f30, lbl_80279428(r2)
    mr r30, r5
    subi r26, r3, 0x7777
    li r27, 0x0
    li r31, 0x0
    lis r29, 0x4330
lbl_8009B148:
    bl HSD_Rand
    clrlwi r0, r3, 16
    stw r29, 0x8(r1)
    mullw r0, r28, r0
    stw r29, 0x10(r1)
    srawi r0, r0, 16
    addze r4, r0
    subfic r0, r31, -0x80
    xoris r3, r0, 0x8000
    add r0, r4, r28
    stw r3, 0xc(r1)
    subf r0, r27, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x8(r1)
    lfd f0, 0x10(r1)
    fsubs f1, f1, f31
    fsubs f0, f0, f31
    stfs f1, 0x40(r30)
    stfs f0, 0x180(r30)
    bl HSD_Rand
    mulhw r0, r26, r3
    stw r29, 0x18(r1)
    add r0, r0, r3
    srawi r0, r0, 8
    srwi r4, r0, 31
    add r0, r0, r4
    mulli r0, r0, 0x1e0
    subf r0, r0, r3
    xoris r0, r0, 0x8000
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f31
    stfs f0, 0x44(r30)
    lfs f0, 0x180(r30)
    fcmpo cr0, f0, f30
    bge lbl_8009B1E0
    stfs f30, 0x180(r30)
lbl_8009B1E0:
    addi r27, r27, 0x1
    addi r30, r30, 0x8
    cmpwi r27, 0x28
    addi r31, r31, 0xf
    blt lbl_8009B148
    b lbl_8009B464
lbl_8009B1F8:
    lis r3, 0x8889
    lfd f31, lbl_80279448(r2)
    lfs f30, lbl_8027942C(r2)
    mr r29, r5
    subi r26, r3, 0x7777
    li r27, 0x0
    li r30, 0x300
    lis r31, 0x4330
lbl_8009B218:
    bl HSD_Rand
    clrlwi r3, r3, 16
    xoris r0, r30, 0x8000
    mullw r3, r28, r3
    stw r0, 0x1c(r1)
    stw r31, 0x18(r1)
    lfd f0, 0x18(r1)
    srawi r0, r3, 16
    stw r31, 0x10(r1)
    addze r0, r0
    fsubs f0, f0, f31
    add r0, r0, r28
    subf r0, r27, r0
    neg r0, r0
    stfs f0, 0x40(r29)
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f31
    stfs f0, 0x180(r29)
    bl HSD_Rand
    mulhw r0, r26, r3
    stw r31, 0x8(r1)
    add r0, r0, r3
    srawi r0, r0, 8
    srwi r4, r0, 31
    add r0, r0, r4
    mulli r0, r0, 0x1e0
    subf r0, r0, r3
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f31
    stfs f0, 0x44(r29)
    lfs f0, 0x180(r29)
    fcmpo cr0, f0, f30
    ble lbl_8009B2B0
    stfs f30, 0x180(r29)
lbl_8009B2B0:
    addi r27, r27, 0x1
    addi r29, r29, 0x8
    cmpwi r27, 0x28
    addi r30, r30, 0xf
    blt lbl_8009B218
    b lbl_8009B464
lbl_8009B2C8:
    li r27, 0x0
    lis r3, 0x8889
    lfd f31, lbl_80279448(r2)
    mr r29, r27
    lfs f30, lbl_80279428(r2)
    mr r30, r5
    subi r26, r3, 0x7777
    lis r31, 0x4330
lbl_8009B2E8:
    bl HSD_Rand
    clrlwi r0, r3, 16
    stw r31, 0x18(r1)
    mullw r0, r28, r0
    stw r31, 0x10(r1)
    srawi r0, r0, 16
    addze r4, r0
    subfic r0, r29, -0x80
    xoris r3, r0, 0x8000
    add r0, r4, r28
    stw r3, 0x1c(r1)
    subf r0, r27, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f1, 0x18(r1)
    lfd f0, 0x10(r1)
    fsubs f1, f1, f31
    fsubs f0, f0, f31
    stfs f1, 0x44(r30)
    stfs f0, 0x184(r30)
    bl HSD_Rand
    mulhw r0, r26, r3
    stw r31, 0x8(r1)
    add r0, r0, r3
    srawi r0, r0, 8
    srwi r4, r0, 31
    add r0, r0, r4
    mulli r0, r0, 0x1e0
    subf r0, r0, r3
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f31
    stfs f0, 0x44(r30)
    lfs f0, 0x184(r30)
    fcmpo cr0, f0, f30
    bge lbl_8009B380
    stfs f30, 0x184(r30)
lbl_8009B380:
    addi r27, r27, 0x1
    addi r30, r30, 0x8
    cmpwi r27, 0x28
    addi r29, r29, 0xf
    blt lbl_8009B2E8
    b lbl_8009B464
lbl_8009B398:
    lis r3, 0x8889
    lfd f30, lbl_80279448(r2)
    lfs f31, lbl_8027942C(r2)
    mr r30, r5
    subi r26, r3, 0x7777
    li r27, 0x0
    li r29, 0x260
    lis r31, 0x4330
lbl_8009B3B8:
    bl HSD_Rand
    clrlwi r3, r3, 16
    xoris r0, r29, 0x8000
    mullw r3, r28, r3
    stw r0, 0x1c(r1)
    stw r31, 0x18(r1)
    lfd f0, 0x18(r1)
    srawi r0, r3, 16
    stw r31, 0x10(r1)
    addze r0, r0
    fsubs f0, f0, f30
    add r0, r0, r28
    subf r0, r27, r0
    neg r0, r0
    stfs f0, 0x44(r30)
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f30
    stfs f0, 0x184(r30)
    bl HSD_Rand
    mulhw r0, r26, r3
    stw r31, 0x8(r1)
    add r0, r0, r3
    srawi r0, r0, 8
    srwi r4, r0, 31
    add r0, r0, r4
    mulli r0, r0, 0x1e0
    subf r0, r0, r3
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f30
    stfs f0, 0x44(r30)
    lfs f0, 0x184(r30)
    fcmpo cr0, f0, f31
    ble lbl_8009B450
    stfs f31, 0x184(r30)
lbl_8009B450:
    addi r27, r27, 0x1
    addi r30, r30, 0x8
    cmpwi r27, 0x28
    addi r29, r29, 0xf
    blt lbl_8009B3B8
lbl_8009B464:
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    psq_l f30, 0x48(r1), 0, 0
    lfd f30, 0x40(r1)
    lmw r26, 0x28(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_8009B488() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, lbl_802771B8(r13)
    cmplwi r3, 0x0
    beq lbl_8009B4B8
    li r4, 0x0
    li r5, 0x2c0
    bl memset
    lwz r3, lbl_802771B8(r13)
    li r0, -0x1
    stw r0, 0x8(r3)
lbl_8009B4B8:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8009B4C8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, fn_8009A660@ha
    li r3, 0x14
    stw r0, 0x14(r1)
    addi r4, r4, fn_8009A660@l
    li r5, 0x2c0
    bl TskSetPrevMalloc
    stw r3, lbl_802771B8(r13)
    li r4, 0x0
    li r5, 0x2c0
    bl memset
    lwz r3, lbl_802771B8(r13)
    li r0, -0x1
    stw r0, 0x8(r3)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8009B514() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, fn_8009B704@ha
    stw r0, 0x24(r1)
    addi r0, r5, fn_8009B704@l
    li r5, 0xc
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r4
    mr r4, r0
    stw r29, 0x14(r1)
    mr r29, r3
    li r3, 0xf
    bl TskSetPrevMalloc
    mr. r31, r3
    beq lbl_8009B570
    li r4, 0x0
    li r5, 0xc
    bl memset
    li r0, 0x0
    stw r0, 0x0(r31)
    stw r29, 0x4(r31)
    stw r30, 0x8(r31)
lbl_8009B570:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8009B58C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, fn_8009B604@ha
    stw r0, 0x24(r1)
    addi r0, r5, fn_8009B604@l
    li r5, 0xc
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r4
    mr r4, r0
    stw r29, 0x14(r1)
    mr r29, r3
    li r3, 0xf
    bl TskSetPrevMalloc
    mr. r31, r3
    beq lbl_8009B5E8
    li r4, 0x0
    li r5, 0xc
    bl memset
    li r0, 0x0
    stw r0, 0x0(r31)
    stw r29, 0x4(r31)
    stw r30, 0x8(r31)
lbl_8009B5E8:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8009B604() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    beq lbl_8009B628
    li r3, 0x0
    b lbl_8009B6F0
lbl_8009B628:
    lwz r0, 0x0(r31)
    cmpwi r0, 0xf0
    beq lbl_8009B6C4
    bge lbl_8009B650
    cmpwi r0, 0x1
    beq lbl_8009B6AC
    bge lbl_8009B6EC
    cmpwi r0, 0x0
    bge lbl_8009B65C
    b lbl_8009B6EC
lbl_8009B650:
    cmpwi r0, 0xf2
    bge lbl_8009B6EC
    b lbl_8009B6CC
lbl_8009B65C:
    lwz r0, 0x4(r31)
    clrlwi. r0, r0, 31
    beq lbl_8009B678
    li r3, 0x0
    li r4, 0x0
    bl fn_800908C8
    b lbl_8009B698
lbl_8009B678:
    li r3, 0x0
    li r4, 0x0
    bl fn_800908C8
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_8009B698
    li r3, 0x800
    bl fn_800907E0
lbl_8009B698:
    lis r3, 0x1
    bl fn_800907E0
    bl fn_80089308
    li r0, 0x1
    stw r0, 0x0(r31)
lbl_8009B6AC:
    bl fn_80089244
    cmpwi r3, 0x0
    bne lbl_8009B6EC
    li r0, 0xf0
    stw r0, 0x0(r31)
    b lbl_8009B6EC
lbl_8009B6C4:
    li r0, 0xf1
    stw r0, 0x0(r31)
lbl_8009B6CC:
    li r0, -0x1
    stw r0, 0x0(r31)
    bl call_zz_80090800_
    lwz r4, 0x8(r31)
    li r0, 0x1
    mr r3, r31
    stw r0, 0x0(r4)
    bl TskFree
lbl_8009B6EC:
    li r3, 0x0
lbl_8009B6F0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8009B704() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    beq lbl_8009B728
    li r3, 0x0
    b lbl_8009B7C8
lbl_8009B728:
    lwz r0, 0x0(r31)
    cmpwi r0, 0x1
    beq lbl_8009B78C
    bge lbl_8009B744
    cmpwi r0, 0x0
    bge lbl_8009B758
    b lbl_8009B7C4
lbl_8009B744:
    cmpwi r0, 0xf2
    bge lbl_8009B7C4
    cmpwi r0, 0xf0
    bge lbl_8009B7A4
    b lbl_8009B7C4
lbl_8009B758:
    lwz r0, 0x4(r31)
    clrlwi. r0, r0, 31
    beq lbl_8009B774
    li r3, 0x0
    li r4, 0x0
    bl fn_800908C8
    b lbl_8009B780
lbl_8009B774:
    li r3, 0x0
    li r4, 0x0
    bl fn_800908C8
lbl_8009B780:
    bl fn_80089308
    li r0, 0x1
    stw r0, 0x0(r31)
lbl_8009B78C:
    bl fn_80089244
    cmpwi r3, 0x0
    bne lbl_8009B7C4
    li r0, 0xf0
    stw r0, 0x0(r31)
    b lbl_8009B7C4
lbl_8009B7A4:
    li r0, -0x1
    stw r0, 0x0(r31)
    bl call_zz_80090800_
    lwz r4, 0x8(r31)
    li r0, 0x1
    mr r3, r31
    stw r0, 0x0(r4)
    bl TskFree
lbl_8009B7C4:
    li r3, 0x0
lbl_8009B7C8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8009B7DC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    stw r0, 0x24(r1)
    li r0, 0x0
    stw r31, 0x1c(r1)
    addi r31, r4, lbl_8022342C@l
    stw r30, 0x18(r1)
    clrlwi r30, r3, 31
    stw r29, 0x14(r1)
    rlwinm r29, r3, 0, 27, 27
    stw r0, 0x4c(r31)
    stw r0, 0x50(r31)
    b lbl_8009B8E0
lbl_8009B814:
    li r0, 0x0
    stw r0, 0x3c(r31)
    bl Debug_PadPollRawQueueCount
    li r3, 0x0
    bl fn_80012140
    bl handle_controller_inputs
    lwz r0, 0x4c(r31)
    cmpwi r0, 0xf0
    beq lbl_8009B8C4
    bge lbl_8009B854
    cmpwi r0, 0x1
    beq lbl_8009B8AC
    bge lbl_8009B8D8
    cmpwi r0, 0x0
    bge lbl_8009B860
    b lbl_8009B8D8
lbl_8009B854:
    cmpwi r0, 0xf2
    bge lbl_8009B8D8
    b lbl_8009B8CC
lbl_8009B860:
    cmpwi r30, 0x0
    beq lbl_8009B878
    li r3, 0x0
    li r4, 0x0
    bl fn_800908C8
    b lbl_8009B894
lbl_8009B878:
    li r3, 0x0
    li r4, 0x0
    bl fn_800908C8
    cmpwi r29, 0x0
    beq lbl_8009B894
    li r3, 0x800
    bl fn_800907E0
lbl_8009B894:
    lis r3, 0x1
    bl fn_800907E0
    bl fn_80089308
    lwz r3, 0x4c(r31)
    addi r0, r3, 0x1
    stw r0, 0x4c(r31)
lbl_8009B8AC:
    bl fn_80089244
    cmpwi r3, 0x0
    bne lbl_8009B8D8
    li r0, 0xf0
    stw r0, 0x4c(r31)
    b lbl_8009B8D8
lbl_8009B8C4:
    li r0, 0xf1
    stw r0, 0x4c(r31)
lbl_8009B8CC:
    bl call_zz_80090800_
    li r0, -0x1
    stw r0, 0x4c(r31)
lbl_8009B8D8:
    bl fn_80014CC4
    bl fn_800116D0
lbl_8009B8E0:
    lwz r0, 0x4c(r31)
    cmpwi r0, 0x0
    bge lbl_8009B814
    lwz r0, 0x24(r1)
    li r3, 0x1
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8009B90C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    stw r0, 0x14(r1)
    li r0, 0x0
    stw r31, 0xc(r1)
    addi r31, r4, lbl_8022342C@l
    stw r30, 0x8(r1)
    clrlwi r30, r3, 31
    stw r0, 0x4c(r31)
    stw r0, 0x50(r31)
    b lbl_8009BA04
lbl_8009B93C:
    li r0, 0x0
    stw r0, 0x3c(r31)
    bl Debug_PadPollRawQueueCount
    li r3, 0x0
    bl fn_80012140
    bl handle_controller_inputs
    lwz r0, 0x4c(r31)
    cmpwi r0, 0xf0
    beq lbl_8009B9DC
    bge lbl_8009B97C
    cmpwi r0, 0x1
    beq lbl_8009B9C4
    bge lbl_8009B9FC
    cmpwi r0, 0x0
    bge lbl_8009B988
    b lbl_8009B9FC
lbl_8009B97C:
    cmpwi r0, 0xf2
    bge lbl_8009B9FC
    b lbl_8009B9E4
lbl_8009B988:
    cmpwi r30, 0x0
    beq lbl_8009B9A0
    li r3, 0x0
    li r4, 0x0
    bl fn_800908C8
    b lbl_8009B9AC
lbl_8009B9A0:
    li r3, 0x0
    li r4, 0x0
    bl fn_800908C8
lbl_8009B9AC:
    lis r3, 0x400
    bl fn_800907E0
    bl fn_80089308
    lwz r3, 0x4c(r31)
    addi r0, r3, 0x1
    stw r0, 0x4c(r31)
lbl_8009B9C4:
    bl fn_80089244
    cmpwi r3, 0x0
    bne lbl_8009B9FC
    li r0, 0xf0
    stw r0, 0x4c(r31)
    b lbl_8009B9FC
lbl_8009B9DC:
    li r0, 0xf1
    stw r0, 0x4c(r31)
lbl_8009B9E4:
    bl call_zz_80090800_
    lis r3, 0xfc00
    subi r3, r3, 0x1
    bl fn_800907CC
    li r0, -0x1
    stw r0, 0x4c(r31)
lbl_8009B9FC:
    bl fn_80014CC4
    bl fn_800116D0
lbl_8009BA04:
    lwz r0, 0x4c(r31)
    cmpwi r0, 0x0
    bge lbl_8009B93C
    lwz r0, 0x14(r1)
    li r3, 0x1
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8009BA2C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_8022342C@ha
    stw r0, 0x24(r1)
    li r0, 0x0
    stw r31, 0x1c(r1)
    addi r31, r4, lbl_8022342C@l
    stw r30, 0x18(r1)
    rlwinm r30, r3, 0, 30, 30
    stw r29, 0x14(r1)
    clrlwi r29, r3, 31
    stw r28, 0x10(r1)
    rlwinm r28, r3, 0, 27, 27
    stw r0, 0x4c(r31)
    stw r0, 0x50(r31)
    b lbl_8009BB54
lbl_8009BA6C:
    li r0, 0x0
    stw r0, 0x3c(r31)
    bl Debug_PadPollRawQueueCount
    li r3, 0x0
    bl fn_80012140
    bl handle_controller_inputs
    lwz r0, 0x4c(r31)
    cmpwi r0, 0xf0
    beq lbl_8009BB38
    bge lbl_8009BAAC
    cmpwi r0, 0x1
    beq lbl_8009BB20
    bge lbl_8009BB4C
    cmpwi r0, 0x0
    bge lbl_8009BAB8
    b lbl_8009BB4C
lbl_8009BAAC:
    cmpwi r0, 0xf2
    bge lbl_8009BB4C
    b lbl_8009BB40
lbl_8009BAB8:
    cmpwi r30, 0x0
    beq lbl_8009BAD4
    li r3, 0x21
    li r4, 0x0
    li r5, 0x0
    bl fn_80090A84
    b lbl_8009BB00
lbl_8009BAD4:
    cmpwi r29, 0x0
    beq lbl_8009BAF0
    li r3, 0x20
    li r4, 0x0
    li r5, 0x0
    bl fn_80090A84
    b lbl_8009BB00
lbl_8009BAF0:
    li r3, 0x20
    li r4, 0x0
    li r5, 0x0
    bl fn_80090A84
lbl_8009BB00:
    cmpwi r28, 0x0
    beq lbl_8009BB10
    li r3, 0x80
    bl fn_800907E0
lbl_8009BB10:
    bl fn_80089308
    lwz r3, 0x4c(r31)
    addi r0, r3, 0x1
    stw r0, 0x4c(r31)
lbl_8009BB20:
    bl fn_80089244
    cmpwi r3, 0x0
    bne lbl_8009BB4C
    li r0, 0xf0
    stw r0, 0x4c(r31)
    b lbl_8009BB4C
lbl_8009BB38:
    li r0, 0xf1
    stw r0, 0x4c(r31)
lbl_8009BB40:
    bl call_zz_80090800_
    li r0, -0x1
    stw r0, 0x4c(r31)
lbl_8009BB4C:
    bl fn_80014CC4
    bl fn_800116D0
lbl_8009BB54:
    lwz r0, 0x4c(r31)
    cmpwi r0, 0x0
    bge lbl_8009BA6C
    lis r3, 0x1000
    bl fn_800907E0
    lwz r0, 0x24(r1)
    li r3, 0x1
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8009BB8C() {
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
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    fmr f30, f1
    mr r30, r3
    fmr f31, f2
    li r3, 0x3b
    bl get_texture_by_id
    lwz r0, 0xec(r30)
    lis r5, 0x4330
    lwz r4, 0x8(r30)
    slwi r6, r0, 2
    stw r5, 0x8(r1)
    addi r6, r6, 0x4
    srawi r0, r4, 31
    lwzx r31, r3, r6
    xor r3, r0, r4
    subf r3, r0, r3
    stw r5, 0x10(r1)
    lwz r5, 0xc(r31)
    addi r4, r3, 0x1
    lwz r0, 0x10(r31)
    li r3, 0x3b
    extsh r5, r5
    lfd f2, lbl_80279490(r2)
    extsh r0, r0
    xoris r5, r5, 0x8000
    xoris r0, r0, 0x8000
    stw r5, 0xc(r1)
    stw r0, 0x14(r1)
    lfd f1, 0x8(r1)
    lfd f0, 0x10(r1)
    fsubs f29, f1, f2
    fsubs f28, f0, f2
    bl init_tpl2
    lwz r5, 0xc(r30)
    li r3, 0x4000
    lwz r4, 0x8(r30)
    rlwinm. r0, r5, 0, 21, 21
    srawi r0, r4, 31
    and r3, r3, r0
    beq lbl_8009BC60
    ori r3, r3, 0x8000
lbl_8009BC60:
    rlwinm r0, r5, 0, 22, 23
    cmpwi r0, 0x200
    beq lbl_8009BC94
    bge lbl_8009BC7C
    cmpwi r0, 0x100
    beq lbl_8009BC88
    b lbl_8009BCAC
lbl_8009BC7C:
    cmpwi r0, 0x300
    beq lbl_8009BCA0
    b lbl_8009BCAC
lbl_8009BC88:
    ori r3, r3, 0x26
    bl fn_80084C0C
    b lbl_8009BCB0
lbl_8009BC94:
    ori r3, r3, 0x46
    bl fn_80084C0C
    b lbl_8009BCB0
lbl_8009BCA0:
    ori r3, r3, 0x36
    bl fn_80084C0C
    b lbl_8009BCB0
lbl_8009BCAC:
    bl fn_80084C0C
lbl_8009BCB0:
    lwz r0, 0xec(r30)
    li r4, 0x0
    li r5, 0x0
    clrlwi r3, r0, 24
    bl fn_80084C84
    lfs f1, 0x3c(r30)
    lfs f0, 0x40(r30)
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x10(r1)
    stfd f0, 0x8(r1)
    lwz r3, 0x14(r1)
    lwz r4, 0xc(r1)
    bl fn_80084BB4
    lfs f0, lbl_8027947C(r2)
    fcmpo cr0, f29, f0
    ble lbl_8009BD04
    lfd f0, lbl_80279470(r2)
    fdiv f3, f0, f29
    frsp f3, f3
    b lbl_8009BD08
lbl_8009BD04:
    lfs f3, lbl_80279478(r2)
lbl_8009BD08:
    lfs f0, lbl_80279488(r2)
    fcmpo cr0, f28, f0
    ble lbl_8009BD24
    lfd f0, lbl_80279480(r2)
    fdiv f4, f0, f28
    frsp f4, f4
    b lbl_8009BD28
lbl_8009BD24:
    lfs f4, lbl_80279478(r2)
lbl_8009BD28:
    fcmpo cr0, f3, f4
    ble lbl_8009BD38
    fmr f3, f4
    b lbl_8009BD40
lbl_8009BD38:
    bge lbl_8009BD40
    fmr f4, f3
lbl_8009BD40:
    lwz r4, 0xc(r31)
    lis r3, 0x4330
    lwz r0, 0x10(r31)
    fcmpu cr0, f30, f31
    extsh r4, r4
    stw r3, 0x10(r1)
    extsh r0, r0
    lfd f2, lbl_80279490(r2)
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0x14(r1)
    lfd f0, 0x10(r1)
    stw r0, 0xc(r1)
    fsubs f1, f0, f2
    stw r3, 0x8(r1)
    lfd f0, 0x8(r1)
    fmuls f3, f3, f1
    fsubs f0, f0, f2
    fmuls f4, f4, f0
    bne lbl_8009BE54
    lwz r0, 0x10(r30)
    cmpwi r0, 0x2
    beq lbl_8009BE00
    bge lbl_8009BDB0
    cmpwi r0, 0x0
    beq lbl_8009BDBC
    bge lbl_8009BDDC
    b lbl_8009BE48
lbl_8009BDB0:
    cmpwi r0, 0x4
    bge lbl_8009BE48
    b lbl_8009BE24
lbl_8009BDBC:
    fctiwz f1, f3
    fctiwz f0, f4
    stfd f1, 0x10(r1)
    stfd f0, 0x8(r1)
    lwz r3, 0x14(r1)
    lwz r4, 0xc(r1)
    bl set_tex_stretch
    b lbl_8009BE48
lbl_8009BDDC:
    fneg f1, f3
    fctiwz f0, f4
    fctiwz f1, f1
    stfd f0, 0x8(r1)
    stfd f1, 0x10(r1)
    lwz r4, 0xc(r1)
    lwz r3, 0x14(r1)
    bl set_tex_stretch
    b lbl_8009BE48
lbl_8009BE00:
    fneg f0, f4
    fctiwz f1, f3
    fctiwz f0, f0
    stfd f1, 0x10(r1)
    stfd f0, 0x8(r1)
    lwz r3, 0x14(r1)
    lwz r4, 0xc(r1)
    bl set_tex_stretch
    b lbl_8009BE48
lbl_8009BE24:
    fneg f1, f3
    fneg f0, f4
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x10(r1)
    stfd f0, 0x8(r1)
    lwz r3, 0x14(r1)
    lwz r4, 0xc(r1)
    bl set_tex_stretch
lbl_8009BE48:
    fmr f1, f30
    bl fn_80084AB0
    b lbl_8009BF2C
lbl_8009BE54:
    lwz r0, 0x10(r30)
    cmpwi r0, 0x2
    beq lbl_8009BED4
    bge lbl_8009BE74
    cmpwi r0, 0x0
    beq lbl_8009BE80
    bge lbl_8009BEA8
    b lbl_8009BF2C
lbl_8009BE74:
    cmpwi r0, 0x4
    bge lbl_8009BF2C
    b lbl_8009BF00
lbl_8009BE80:
    fmuls f1, f3, f30
    fmuls f0, f4, f31
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x10(r1)
    stfd f0, 0x8(r1)
    lwz r3, 0x14(r1)
    lwz r4, 0xc(r1)
    bl set_tex_stretch
    b lbl_8009BF2C
lbl_8009BEA8:
    fneg f1, f3
    fmuls f0, f4, f31
    fmuls f1, f1, f30
    fctiwz f0, f0
    fctiwz f1, f1
    stfd f0, 0x8(r1)
    stfd f1, 0x10(r1)
    lwz r4, 0xc(r1)
    lwz r3, 0x14(r1)
    bl set_tex_stretch
    b lbl_8009BF2C
lbl_8009BED4:
    fneg f0, f4
    fmuls f1, f3, f30
    fmuls f0, f0, f31
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x10(r1)
    stfd f0, 0x8(r1)
    lwz r3, 0x14(r1)
    lwz r4, 0xc(r1)
    bl set_tex_stretch
    b lbl_8009BF2C
lbl_8009BF00:
    fneg f1, f3
    fneg f0, f4
    fmuls f1, f1, f30
    fmuls f0, f0, f31
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x10(r1)
    stfd f0, 0x8(r1)
    lwz r3, 0x14(r1)
    lwz r4, 0xc(r1)
    bl set_tex_stretch
lbl_8009BF2C:
    lfs f1, lbl_80279478(r2)
    bl fn_80084AB0
    lfs f1, lbl_8027948C(r2)
    li r3, 0x800
    bl fn_800849F4
    lwz r3, 0xc0(r30)
    bl set_rgba
    bl fn_800849C0
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    psq_l f30, 0x48(r1), 0, 0
    lfd f30, 0x40(r1)
    psq_l f29, 0x38(r1), 0, 0
    lfd f29, 0x30(r1)
    psq_l f28, 0x28(r1), 0, 0
    lfd f28, 0x20(r1)
    lwz r31, 0x1c(r1)
    lwz r0, 0x64(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_8009BF84() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stmw r25, 0x24(r1)
    mr r31, r3
    lis r3, lbl_802018E8@ha
    lwz r0, 0xec(r31)
    fmr f31, f3
    addi r30, r3, lbl_802018E8@l
    li r26, 0x20
    cmplwi r0, 0x7
    li r25, 0x20
    bgt lbl_8009C064
    lis r3, jumptable_8020D3C0@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020D3C0@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r29, 0x0
    li r28, 0x0
    li r27, 0x0
    b lbl_8009C064
    li r29, 0x1
    li r28, 0x0
    li r27, 0x1
    b lbl_8009C064
    li r29, 0x3
    li r28, 0x0
    li r27, 0x3
    b lbl_8009C064
    li r29, 0x4
    li r28, 0x0
    li r27, 0x4
    b lbl_8009C064
    li r29, 0x6
    li r28, 0x0
    li r27, 0x6
    b lbl_8009C064
    li r29, 0x5
    li r28, 0x0
    li r27, 0x5
    b lbl_8009C064
    li r29, 0x0
    li r28, 0x3
    li r27, 0x0
    li r26, 0x3a
    li r25, 0x1a
    b lbl_8009C064
    li r29, 0x0
    li r28, 0x1
    li r27, 0x0
    li r26, 0x26
    li r25, 0x1a
lbl_8009C064:
    li r3, 0xd
    li r4, 0x5
    bl init_tpl2
    li r3, 0x0
    bl fn_80084C0C
    clrlwi r3, r28, 24
    clrlwi r4, r29, 24
    clrlwi r5, r27, 24
    bl fn_80084C84
    lfs f1, 0x3c(r31)
    lfs f0, 0x40(r31)
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x8(r1)
    stfd f0, 0x10(r1)
    lwz r3, 0xc(r1)
    lwz r4, 0x14(r1)
    bl fn_80084BB4
    extsh r3, r26
    extsh r4, r25
    bl set_tex_stretch
    lfs f1, lbl_80279478(r2)
    bl fn_80084AB0
    fmr f1, f31
    li r3, 0x800
    bl fn_800849F4
    lwz r3, 0xc0(r31)
    bl set_rgba
    bl fn_800849C0
    lwz r0, 0xf0(r31)
    cmpwi r0, 0x2
    beq lbl_8009C1D8
    bge lbl_8009C0F8
    cmpwi r0, 0x0
    beq lbl_8009C108
    bge lbl_8009C170
    b lbl_8009C30C
lbl_8009C0F8:
    cmpwi r0, 0x4
    beq lbl_8009C2A8
    bge lbl_8009C30C
    b lbl_8009C240
lbl_8009C108:
    srawi r3, r26, 1
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x10(r1)
    lfd f2, lbl_80279490(r2)
    addi r8, r30, 0x2f8
    stw r3, 0x14(r1)
    li r5, 0x18
    lfs f3, 0x3c(r31)
    li r6, 0x18
    lfd f0, 0x10(r1)
    lfs f1, 0x40(r31)
    fsubs f2, f0, f2
    lfs f0, lbl_80279498(r2)
    lwz r7, 0xc0(r31)
    fsubs f0, f1, f0
    fadds f1, f3, f2
    fctiwz f0, f0
    fctiwz f1, f1
    stfd f0, 0x18(r1)
    stfd f1, 0x8(r1)
    lwz r4, 0x1c(r1)
    lwz r3, 0xc(r1)
    crclr 6
    bl print_text_to_screen
    b lbl_8009C30C
lbl_8009C170:
    srawi r3, r26, 1
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x18(r1)
    lfd f2, lbl_80279490(r2)
    addi r8, r30, 0x304
    stw r3, 0x1c(r1)
    li r5, 0x18
    lfs f3, 0x3c(r31)
    li r6, 0x18
    lfd f0, 0x18(r1)
    lfs f1, 0x40(r31)
    fsubs f2, f0, f2
    lfs f0, lbl_80279498(r2)
    lwz r7, 0xc0(r31)
    fsubs f0, f1, f0
    fadds f1, f3, f2
    fctiwz f0, f0
    fctiwz f1, f1
    stfd f0, 0x8(r1)
    stfd f1, 0x10(r1)
    lwz r4, 0xc(r1)
    lwz r3, 0x14(r1)
    crclr 6
    bl print_text_to_screen
    b lbl_8009C30C
lbl_8009C1D8:
    srawi r3, r26, 1
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x18(r1)
    lfd f2, lbl_80279490(r2)
    li r5, 0x18
    stw r3, 0x1c(r1)
    li r6, 0x18
    lfs f3, 0x3c(r31)
    la r8, lbl_8027949C(r2)
    lfd f0, 0x18(r1)
    lfs f1, 0x40(r31)
    fsubs f2, f0, f2
    lfs f0, lbl_80279498(r2)
    lwz r7, 0xc0(r31)
    fsubs f0, f1, f0
    fadds f1, f3, f2
    fctiwz f0, f0
    fctiwz f1, f1
    stfd f0, 0x8(r1)
    stfd f1, 0x10(r1)
    lwz r4, 0xc(r1)
    lwz r3, 0x14(r1)
    crclr 6
    bl print_text_to_screen
    b lbl_8009C30C
lbl_8009C240:
    srawi r3, r26, 1
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x18(r1)
    lfd f2, lbl_80279490(r2)
    li r5, 0x18
    stw r3, 0x1c(r1)
    li r6, 0x18
    lfs f3, 0x3c(r31)
    la r8, lbl_802794A4(r2)
    lfd f0, 0x18(r1)
    lfs f1, 0x40(r31)
    fsubs f2, f0, f2
    lfs f0, lbl_80279498(r2)
    lwz r7, 0xc0(r31)
    fsubs f0, f1, f0
    fadds f1, f3, f2
    fctiwz f0, f0
    fctiwz f1, f1
    stfd f0, 0x8(r1)
    stfd f1, 0x10(r1)
    lwz r4, 0xc(r1)
    lwz r3, 0x14(r1)
    crclr 6
    bl print_text_to_screen
    b lbl_8009C30C
lbl_8009C2A8:
    srawi r3, r26, 1
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x18(r1)
    lfd f2, lbl_80279490(r2)
    addi r8, r30, 0x310
    stw r3, 0x1c(r1)
    li r5, 0x18
    lfs f3, 0x3c(r31)
    li r6, 0x18
    lfd f0, 0x18(r1)
    lfs f1, 0x40(r31)
    fsubs f2, f0, f2
    lfs f0, lbl_80279498(r2)
    lwz r7, 0xc0(r31)
    fsubs f0, f1, f0
    fadds f1, f3, f2
    fctiwz f0, f0
    fctiwz f1, f1
    stfd f0, 0x8(r1)
    stfd f1, 0x10(r1)
    lwz r4, 0xc(r1)
    lwz r3, 0x14(r1)
    crclr 6
    bl print_text_to_screen
lbl_8009C30C:
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    lmw r25, 0x24(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_8009C328() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stmw r26, 0x28(r1)
    mr r29, r3
    fmr f31, f3
    lwz r0, 0x4(r3)
    cmpwi r0, 0x0
    blt lbl_8009C360
    srwi r30, r0, 24
    extrwi r26, r0, 8, 8
    b lbl_8009C368
lbl_8009C360:
    li r30, 0x32
    li r26, 0x5
lbl_8009C368:
    lwz r5, 0xec(r29)
    li r3, 0x0
    lwz r0, 0xf0(r29)
    li r4, 0x280
    extsh r5, r5
    extsh r6, r0
    bl fn_800828E8
    fctiwz f0, f31
    lis r3, 0xb60b
    lis r0, 0x4330
    lfs f1, 0x3c(r29)
    addi r3, r3, 0x60b7
    stw r0, 0x18(r1)
    stfd f0, 0x10(r1)
    fctiwz f0, f1
    lfd f1, lbl_80279490(r2)
    rlwinm r28, r26, 16, 8, 15
    lwz r4, 0x14(r1)
    li r31, 0x0
    stfd f0, 0x8(r1)
    mulhw r0, r3, r4
    lfs f2, 0x40(r29)
    lwz r27, 0xc(r1)
    add r0, r0, r4
    srawi r0, r0, 8
    srwi r3, r0, 31
    add r0, r0, r3
    mulli r0, r0, 0x168
    subf r0, r0, r4
    xoris r0, r0, 0x8000
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f1
    fsubs f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r26, 0x24(r1)
lbl_8009C3FC:
    rlwinm r0, r31, 8, 16, 23
    clrlwi r6, r31, 24
    or r0, r28, r0
    lwz r7, 0xc0(r29)
    clrlwi r3, r30, 16
    extsh r4, r27
    extsh r5, r26
    or r10, r6, r0
    li r6, 0x0
    li r8, 0x18
    li r9, 0x1c
    bl fn_800824EC
    addi r31, r31, 0x1
    addi r26, r26, 0x24
    cmpwi r31, 0xa
    blt lbl_8009C3FC
    lwz r7, 0xc0(r29)
    mr r10, r28
    clrlwi r3, r30, 16
    extsh r4, r27
    extsh r5, r26
    li r6, 0x0
    li r8, 0x18
    li r9, 0x1c
    bl fn_800824EC
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    lmw r26, 0x28(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_8009C490() {
    nofralloc
    stwu r1, -0x90(r1)
    mflr r0
    stw r0, 0x94(r1)
    stfd f31, 0x80(r1)
    psq_st f31, 0x88(r1), 0, 0
    stfd f30, 0x70(r1)
    psq_st f30, 0x78(r1), 0, 0
    stmw r24, 0x50(r1)
    mr r26, r3
    li r3, 0x4000
    lwz r5, 0x8(r26)
    li r30, 0x0
    lwz r27, 0xa0(r26)
    lis r31, 0x4330
    srawi r4, r5, 31
    lfd f30, lbl_80279490(r2)
    srawi r0, r5, 31
    lfs f31, lbl_802794AC(r2)
    xor r5, r0, r5
    and r3, r3, r4
    subf r5, r0, r5
    mr r29, r5
    mr r28, r3
    b lbl_8009C720
lbl_8009C4F0:
    xoris r0, r30, 0x8000
    stw r31, 0x8(r1)
    lfs f1, 0x40(r26)
    stw r0, 0xc(r1)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f30
    fadds f1, f1, f0
    fcmpo cr0, f1, f31
    bge lbl_8009C718
    lfs f0, lbl_802794B0(r2)
    fcmpo cr0, f1, f0
    ble lbl_8009C718
    lis r3, lbl_8021166C@ha
    rlwinm r5, r4, 3, 21, 28
    addi r0, r3, lbl_8021166C@l
    mr r4, r29
    add r3, r0, r5
    lwz r25, 0x4(r3)
    li r3, 0x36
    bl init_tpl2
    mr r3, r28
    bl fn_80084C0C
    extrwi r24, r25, 8, 16
    clrlwi r25, r25, 24
    mr r4, r24
    li r3, 0x1
    mr r5, r25
    bl fn_80084C84
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x14(r1)
    lfd f1, lbl_80279490(r2)
    stw r0, 0x10(r1)
    lfs f2, 0x40(r26)
    lfd f0, 0x10(r1)
    lfs f4, lbl_802794B4(r2)
    fsubs f0, f0, f1
    lfs f3, 0x3c(r26)
    lfs f1, lbl_802794B8(r2)
    fadds f3, f4, f3
    fadds f0, f2, f0
    fctiwz f2, f3
    fadds f0, f1, f0
    stfd f2, 0x8(r1)
    fctiwz f0, f0
    lwz r3, 0xc(r1)
    stfd f0, 0x18(r1)
    lwz r4, 0x1c(r1)
    bl fn_80084BB4
    li r3, 0x2e
    li r4, 0x2e
    bl set_tex_stretch
    lfs f1, lbl_80279478(r2)
    bl fn_80084AB0
    lfs f1, lbl_8027948C(r2)
    li r3, 0x800
    bl fn_800849F4
    lwz r3, 0xc0(r26)
    bl set_rgba
    bl fn_800849C0
    mr r4, r29
    li r3, 0x36
    bl init_tpl2
    mr r3, r28
    bl fn_80084C0C
    mr r4, r24
    mr r5, r25
    li r3, 0x3
    bl fn_80084C84
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x2c(r1)
    lfs f3, lbl_802794B4(r2)
    stw r0, 0x28(r1)
    lfs f2, 0x3c(r26)
    lfd f1, lbl_80279490(r2)
    lfd f0, 0x28(r1)
    fadds f2, f3, f2
    lfs f3, lbl_802794C0(r2)
    fsubs f0, f0, f1
    lfs f1, 0x40(r26)
    fadds f3, f3, f2
    lfs f4, lbl_802794BC(r2)
    lfs f2, lbl_802794B8(r2)
    fadds f0, f1, f0
    fadds f1, f4, f3
    fadds f0, f2, f0
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x20(r1)
    stfd f0, 0x30(r1)
    lwz r3, 0x24(r1)
    lwz r4, 0x34(r1)
    bl fn_80084BB4
    li r3, 0xf4
    li r4, 0x38
    bl set_tex_stretch
    lfs f1, lbl_80279478(r2)
    bl fn_80084AB0
    lfs f1, lbl_8027948C(r2)
    li r3, 0x800
    bl fn_800849F4
    lwz r3, 0xc0(r26)
    bl set_rgba
    bl fn_800849C0
    xoris r0, r30, 0x8000
    lis r4, 0x4330
    stw r0, 0x44(r1)
    lis r3, lbl_80211488@ha
    lwz r0, 0x0(r27)
    addi r3, r3, lbl_80211488@l
    stw r4, 0x40(r1)
    li r5, 0x18
    lfd f1, lbl_80279490(r2)
    rlwinm r0, r0, 2, 22, 29
    lfd f0, 0x40(r1)
    li r6, 0x18
    lfs f3, lbl_802794B4(r2)
    la r8, lbl_802794CC(r2)
    fsubs f0, f0, f1
    lfs f2, 0x3c(r26)
    lfs f1, 0x40(r26)
    fadds f2, f3, f2
    lfs f3, lbl_802794C4(r2)
    fadds f0, f1, f0
    lfs f1, lbl_802794C8(r2)
    fadds f2, f3, f2
    lwz r7, 0xc0(r26)
    fadds f0, f1, f0
    lwzx r9, r3, r0
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x38(r1)
    stfd f0, 0x48(r1)
    lwz r3, 0x3c(r1)
    lwz r4, 0x4c(r1)
    crclr 6
    bl print_text_to_screen
lbl_8009C718:
    addi r27, r27, 0x4
    addi r30, r30, 0x3c
lbl_8009C720:
    lwz r4, 0x0(r27)
    cmpwi r4, -0x1
    bne lbl_8009C4F0
    psq_l f31, 0x88(r1), 0, 0
    lfd f31, 0x80(r1)
    psq_l f30, 0x78(r1), 0, 0
    lfd f30, 0x70(r1)
    lmw r24, 0x50(r1)
    lwz r0, 0x94(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm void print_save_data_stats() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stfd f31, 0x70(r1)
    psq_st f31, 0x78(r1), 0, 0
    stmw r25, 0x54(r1)
    mr r26, r3
    lis r3, lbl_802018E8@ha
    lwz r0, 0x4(r26)
    fmr f31, f3
    addi r31, r3, lbl_802018E8@l
    cmpwi r0, -0x1
    beq lbl_8009CF9C
    lfs f1, 0x40(r26)
    lfs f0, lbl_802794D4(r2)
    lwz r0, 0xec(r26)
    fsubs f0, f1, f0
    lfs f1, lbl_8027947C(r2)
    lfs f3, 0x3c(r26)
    cmpwi r0, 0x0
    lfs f2, lbl_802794D0(r2)
    fadds f0, f1, f0
    fsubs f1, f3, f2
    fctiwz f0, f0
    fctiwz f1, f1
    stfd f0, 0x18(r1)
    stfd f1, 0x10(r1)
    lwz r27, 0x1c(r1)
    lwz r28, 0x14(r1)
    bne lbl_8009CBCC
    lis r4, lbl_802231E8@ha
    lis r3, 0x8889
    addi r4, r4, lbl_802231E8@l
    lwz r7, 0xc0(r26)
    lwz r29, 0x178(r4)
    subi r10, r3, 0x7777
    mr r4, r27
    addi r3, r28, 0x2d
    mulhw r0, r10, r29
    addi r8, r31, 0x31c
    li r5, 0x18
    li r6, 0x18
    add r0, r0, r29
    srawi r0, r0, 5
    srwi r9, r0, 31
    add r0, r0, r9
    mulli r0, r0, 0x3c
    subf r0, r0, r29
    mulli r0, r0, 0x64
    mulhw r9, r10, r0
    add r0, r9, r0
    srawi r0, r0, 5
    srwi r9, r0, 31
    add r25, r0, r9
    crclr 6
    bl print_text_to_screen
    lis r3, 0x8889
    lwz r7, 0xc0(r26)
    subi r12, r3, 0x7777
    mr r10, r25
    mulhw r0, r12, r29
    addi r3, r28, 0xd2
    addi r4, r27, 0x16
    addi r8, r31, 0x32c
    li r5, 0x18
    li r6, 0x18
    add r0, r0, r29
    srawi r0, r0, 5
    srwi r9, r0, 31
    add r11, r0, r9
    mulhw r0, r12, r11
    add r0, r0, r11
    srawi r0, r0, 5
    srwi r9, r0, 31
    add r0, r0, r9
    mulli r0, r0, 0x3c
    subf r9, r0, r11
    crclr 6
    bl print_text_to_screen
    lwz r7, 0xc0(r26)
    addi r3, r28, 0x2d
    addi r4, r27, 0x2e
    addi r8, r31, 0x338
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    lis r3, lbl_802231E8@ha
    lwz r7, 0xc0(r26)
    addi r4, r3, lbl_802231E8@l
    addi r3, r28, 0xd2
    lwz r9, 0x17c(r4)
    addi r4, r27, 0x44
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_802794D8(r2)
    crclr 6
    bl print_text_to_screen
    lwz r7, 0xc0(r26)
    addi r3, r28, 0x2d
    addi r4, r27, 0x5c
    addi r8, r31, 0x348
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    lis r3, lbl_802231E8@ha
    lwz r7, 0xc0(r26)
    addi r29, r3, lbl_802231E8@l
    addi r3, r28, 0xd2
    lwz r9, 0x180(r29)
    addi r4, r27, 0x72
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_802794D8(r2)
    crclr 6
    bl print_text_to_screen
    lwz r7, 0xc0(r26)
    addi r3, r28, 0x2d
    addi r4, r27, 0x8a
    addi r8, r31, 0x354
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    lis r3, lbl_802231E8@ha
    lwz r7, 0xc0(r26)
    addi r4, r3, lbl_802231E8@l
    addi r3, r28, 0xd2
    lwz r9, 0x188(r4)
    addi r4, r27, 0xa0
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_802794D8(r2)
    crclr 6
    bl print_text_to_screen
    lwz r7, 0xc0(r26)
    addi r3, r28, 0x2d
    addi r4, r27, 0xb8
    addi r8, r31, 0x360
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    lis r3, lbl_802231E8@ha
    lwz r7, 0xc0(r26)
    addi r4, r3, lbl_802231E8@l
    addi r3, r28, 0xd2
    lwz r9, 0x18c(r4)
    addi r4, r27, 0xce
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_802794D8(r2)
    crclr 6
    bl print_text_to_screen
    lis r3, lbl_802231E8@ha
    lwz r0, 0x180(r29)
    addi r3, r3, lbl_802231E8@l
    lwz r4, 0x184(r3)
    add. r3, r0, r4
    bne lbl_8009C9DC
    li r25, 0x0
    b lbl_8009CA1C
lbl_8009C9DC:
    lis r0, 0x4330
    stw r4, 0x1c(r1)
    lfd f2, lbl_80279518(r2)
    stw r0, 0x18(r1)
    lfs f3, lbl_802794E0(r2)
    lfd f0, 0x18(r1)
    stw r3, 0x14(r1)
    fsubs f1, f0, f2
    stw r0, 0x10(r1)
    lfd f0, 0x10(r1)
    fsubs f0, f0, f2
    fdivs f0, f1, f0
    fmuls f0, f3, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r25, 0x24(r1)
lbl_8009CA1C:
    lwz r7, 0xc0(r26)
    addi r3, r28, 0x2d
    addi r4, r27, 0xe6
    addi r8, r31, 0x370
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    lwz r7, 0xc0(r26)
    mr r9, r25
    addi r3, r28, 0xd2
    addi r4, r27, 0xfc
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_802794E4(r2)
    crclr 6
    bl print_text_to_screen
    li r29, 0x0
    li r25, 0x0
lbl_8009CA68:
    cmpwi r29, 0x20
    bge lbl_8009CA80
    li r0, 0x1
    slw r3, r0, r29
    bl fn_8000B038
    b lbl_8009CAAC
lbl_8009CA80:
    cmpwi r29, 0x40
    bge lbl_8009CA9C
    subi r0, r29, 0x20
    li r3, 0x1
    slw r3, r3, r0
    bl fn_8000B024
    b lbl_8009CAAC
lbl_8009CA9C:
    subi r0, r29, 0x40
    li r3, 0x1
    slw r3, r3, r0
    bl fn_8000B010
lbl_8009CAAC:
    cmpwi r3, 0x0
    beq lbl_8009CAB8
    addi r25, r25, 0x1
lbl_8009CAB8:
    addi r29, r29, 0x1
    cmpwi r29, 0x18
    blt lbl_8009CA68
    xoris r3, r25, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    addi r3, r28, 0x2d
    lfd f2, lbl_80279490(r2)
    addi r4, r27, 0x114
    stw r0, 0x20(r1)
    addi r8, r31, 0x37c
    lfs f0, lbl_802794EC(r2)
    li r5, 0x18
    lfd f1, 0x20(r1)
    li r6, 0x18
    lfs f3, lbl_802794E0(r2)
    fsubs f1, f1, f2
    lwz r7, 0xc0(r26)
    fdivs f0, f1, f0
    fmuls f0, f3, f0
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r25, 0x1c(r1)
    crclr 6
    bl print_text_to_screen
    lwz r7, 0xc0(r26)
    mr r9, r25
    addi r3, r28, 0xd2
    addi r4, r27, 0x12a
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_802794E4(r2)
    crclr 6
    bl print_text_to_screen
    lfs f1, 0x3c(r26)
    li r3, 0x34
    lfs f0, 0x40(r26)
    li r6, 0x0
    fctiwz f1, f1
    lwz r7, 0xc0(r26)
    fctiwz f0, f0
    li r8, 0x13e
    li r9, 0x1ac
    li r10, 0x0
    stfd f1, 0x10(r1)
    stfd f0, 0x28(r1)
    lwz r4, 0x14(r1)
    lwz r5, 0x2c(r1)
    bl fn_800824EC
    lfs f0, lbl_802794F0(r2)
    li r3, 0x34
    lfs f2, 0x3c(r26)
    li r8, 0x118
    fmuls f0, f0, f31
    lfs f1, 0x40(r26)
    fctiwz f2, f2
    lwz r7, 0xc0(r26)
    fctiwz f1, f1
    li r9, 0x11a
    fctiwz f0, f0
    stfd f2, 0x30(r1)
    lis r10, 0x2
    stfd f1, 0x38(r1)
    lwz r4, 0x34(r1)
    stfd f0, 0x40(r1)
    lwz r5, 0x3c(r1)
    lwz r6, 0x44(r1)
    bl fn_800824EC
    b lbl_8009CF9C
lbl_8009CBCC:
    lis r3, lbl_80224B58@ha
    lis r4, 0x8889
    addi r5, r3, lbl_80224B58@l
    lis r3, 0xd1b7
    lwz r5, 0x1608(r5)
    subi r9, r4, 0x7777
    addi r0, r3, 0x1759
    lwz r7, 0xc0(r26)
    mulhwu r10, r9, r5
    mr r4, r27
    addi r3, r28, 0x2d
    addi r8, r31, 0x390
    li r5, 0x18
    li r6, 0x18
    srwi r29, r10, 5
    mulhwu r10, r9, r29
    srwi r30, r10, 5
    mulhwu r9, r9, r30
    srwi r9, r9, 5
    mulhwu r0, r0, r9
    srwi r0, r0, 13
    mulli r0, r0, 0x2710
    subf r25, r0, r9
    crclr 6
    bl print_text_to_screen
    lis r3, 0x8889
    mr r9, r25
    subi r0, r3, 0x7777
    addi r3, r28, 0x5e
    mulhwu r7, r0, r29
    addi r4, r27, 0x16
    addi r8, r31, 0x39c
    li r5, 0x18
    li r6, 0x18
    mulhwu r0, r0, r30
    srwi r7, r7, 5
    mulli r7, r7, 0x3c
    srwi r0, r0, 5
    subf r7, r7, r29
    stw r7, 0x8(r1)
    mulli r0, r0, 0x3c
    lwz r7, 0xc0(r26)
    subf r10, r0, r30
    crclr 6
    bl print_text_to_screen
    lwz r7, 0xc0(r26)
    addi r3, r28, 0x2d
    addi r4, r27, 0x2e
    addi r8, r31, 0x3b4
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    lis r3, lbl_80224B58@ha
    lwz r7, 0xc0(r26)
    addi r4, r3, lbl_80224B58@l
    addi r3, r28, 0xd2
    lwz r9, 0x160c(r4)
    addi r4, r27, 0x44
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_802794D8(r2)
    crclr 6
    bl print_text_to_screen
    lis r3, lbl_80224B58@ha
    li r0, 0x5
    addi r3, r3, lbl_80224B58@l
    li r5, 0x1
    addi r4, r3, 0xe
    li r29, 0x0
    mtctr r0
lbl_8009CCE8:
    lhz r3, 0x1398(r4)
    addi r5, r5, 0x8
    lhz r0, 0x13a6(r4)
    add r29, r29, r3
    lhz r3, 0x13b4(r4)
    add r29, r29, r0
    lhz r0, 0x13c2(r4)
    add r29, r29, r3
    lhz r3, 0x13d0(r4)
    add r29, r29, r0
    lhz r0, 0x13de(r4)
    add r29, r29, r3
    lhz r3, 0x13ec(r4)
    add r29, r29, r0
    lhz r0, 0x13fa(r4)
    add r29, r29, r3
    addi r4, r4, 0x70
    add r29, r29, r0
    bdnz lbl_8009CCE8
    mulli r4, r5, 0xe
    lis r3, lbl_80224B58@ha
    subfic r0, r5, 0x2a
    addi r3, r3, lbl_80224B58@l
    add r3, r3, r4
    mtctr r0
    cmpwi r5, 0x2a
    bge lbl_8009CD64
lbl_8009CD54:
    lhz r0, 0x1398(r3)
    addi r3, r3, 0xe
    add r29, r29, r0
    bdnz lbl_8009CD54
lbl_8009CD64:
    lwz r7, 0xc0(r26)
    addi r3, r28, 0x2d
    addi r4, r27, 0x5c
    addi r8, r31, 0x3c0
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    lwz r7, 0xc0(r26)
    mr r9, r29
    addi r3, r28, 0xd2
    addi r4, r27, 0x72
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_802794D8(r2)
    crclr 6
    bl print_text_to_screen
    lwz r7, 0xc0(r26)
    addi r3, r28, 0x2d
    addi r4, r27, 0x8a
    addi r8, r31, 0x3d8
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    lis r3, lbl_802231E8@ha
    lwz r7, 0xc0(r26)
    addi r4, r3, lbl_802231E8@l
    addi r3, r28, 0xd2
    lwz r9, 0x16c(r4)
    addi r4, r27, 0xa0
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_802794D8(r2)
    crclr 6
    bl print_text_to_screen
    lwz r7, 0xc0(r26)
    addi r3, r28, 0x2d
    addi r4, r27, 0xb8
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_802794F4(r2)
    crclr 6
    bl print_text_to_screen
    lis r3, lbl_802231E8@ha
    lwz r7, 0xc0(r26)
    addi r4, r3, lbl_802231E8@l
    addi r3, r28, 0xba
    lwz r9, 0x20(r4)
    addi r4, r27, 0xce
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_802794FC(r2)
    crclr 6
    bl print_text_to_screen
    li r30, 0x0
    li r29, 0x1
    mr r25, r30
lbl_8009CE4C:
    cmpwi r30, 0x20
    bge lbl_8009CE60
    slw r3, r29, r30
    bl fn_8000ABE8
    b lbl_8009CE6C
lbl_8009CE60:
    subi r0, r30, 0x20
    slw r3, r29, r0
    bl fn_8000ABD4
lbl_8009CE6C:
    cmpwi r3, 0x0
    beq lbl_8009CE78
    addi r25, r25, 0x1
lbl_8009CE78:
    addi r30, r30, 0x1
    cmpwi r30, 0x20
    blt lbl_8009CE4C
    lwz r7, 0xc0(r26)
    addi r3, r28, 0x2d
    addi r4, r27, 0xe6
    addi r8, r31, 0x3e8
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    lwz r7, 0xc0(r26)
    mr r9, r25
    addi r3, r28, 0xd2
    addi r4, r27, 0xfc
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_80279504(r2)
    crclr 6
    bl print_text_to_screen
    lwz r7, 0xc0(r26)
    addi r3, r28, 0x2d
    addi r4, r27, 0x114
    addi r8, r31, 0x3f8
    li r5, 0x18
    li r6, 0x18
    crclr 6
    bl print_text_to_screen
    lis r3, lbl_802231E8@ha
    lwz r7, 0xc0(r26)
    addi r4, r3, lbl_802231E8@l
    addi r3, r28, 0xd2
    lwz r9, 0x174(r4)
    addi r4, r27, 0x12a
    li r5, 0x18
    li r6, 0x18
    la r8, lbl_8027950C(r2)
    crclr 6
    bl print_text_to_screen
    lfs f1, 0x3c(r26)
    li r3, 0x34
    lfs f0, 0x40(r26)
    li r6, 0x0
    fctiwz f1, f1
    lwz r7, 0xc0(r26)
    fctiwz f0, f0
    li r8, 0x13e
    li r9, 0x1ac
    lis r10, 0x1
    stfd f1, 0x40(r1)
    stfd f0, 0x38(r1)
    lwz r4, 0x44(r1)
    lwz r5, 0x3c(r1)
    bl fn_800824EC
    lfs f0, lbl_802794F0(r2)
    li r3, 0x34
    lfs f2, 0x3c(r26)
    li r8, 0x118
    fmuls f0, f0, f31
    lfs f1, 0x40(r26)
    fctiwz f2, f2
    lwz r7, 0xc0(r26)
    fctiwz f1, f1
    li r9, 0x11a
    fctiwz f0, f0
    stfd f2, 0x30(r1)
    lis r10, 0x2
    stfd f1, 0x28(r1)
    lwz r4, 0x34(r1)
    stfd f0, 0x20(r1)
    lwz r5, 0x2c(r1)
    lwz r6, 0x24(r1)
    bl fn_800824EC
lbl_8009CF9C:
    psq_l f31, 0x78(r1), 0, 0
    lfd f31, 0x70(r1)
    lmw r25, 0x54(r1)
    lwz r0, 0x84(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_8009CFB8() {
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
    stfd f27, 0x60(r1)
    psq_st f27, 0x68(r1), 0, 0
    stw r31, 0x5c(r1)
    stw r30, 0x58(r1)
    stw r29, 0x54(r1)
    mr r29, r3
    fmr f29, f1
    lwz r0, 0x4(r3)
    fmr f30, f2
    fmr f31, f3
    cmpwi r0, -0x1
    beq lbl_8009D188
    lfs f1, lbl_80279520(r2)
    lfs f0, lbl_80279524(r2)
    fmuls f28, f1, f30
    lfs f4, 0x40(r29)
    fmuls f27, f0, f29
    lfs f0, 0x3c(r29)
    fsubs f1, f4, f28
    fsubs f3, f0, f27
    fadds f2, f0, f27
    fadds f0, f4, f28
    fctiwz f3, f3
    fctiwz f2, f2
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f3, 0x8(r1)
    stfd f2, 0x10(r1)
    lwz r3, 0xc(r1)
    stfd f1, 0x18(r1)
    lwz r4, 0x14(r1)
    stfd f0, 0x20(r1)
    lwz r5, 0x1c(r1)
    lwz r6, 0x24(r1)
    bl fn_800828E8
    lis r3, 0x330b
    lwz r30, 0x4(r29)
    lwz r31, 0xc(r29)
    addi r3, r3, 0x1
    fmr f1, f29
    li r0, 0x1
    stw r3, 0x4(r29)
    fmr f2, f30
    fmr f3, f31
    mr r3, r29
    stw r0, 0xc(r29)
    bl fn_8009F5F0
    stw r30, 0x4(r29)
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    stw r31, 0xc(r29)
    li r6, 0x1e0
    bl fn_800828E8
    lfs f0, 0x40(r29)
    lfs f2, 0x3c(r29)
    fsubs f1, f0, f28
    fsubs f3, f2, f27
    fadds f2, f2, f27
    fadds f0, f0, f28
    fctiwz f3, f3
    fctiwz f2, f2
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f3, 0x28(r1)
    stfd f2, 0x30(r1)
    lwz r3, 0x2c(r1)
    stfd f1, 0x38(r1)
    lwz r4, 0x34(r1)
    stfd f0, 0x40(r1)
    lwz r5, 0x3c(r1)
    lwz r6, 0x44(r1)
    bl fn_800828E8
    lwz r0, 0x8(r29)
    cmpwi r0, 0x5
    bne lbl_8009D12C
    lfs f1, lbl_80279478(r2)
    fmr f3, f31
    mr r3, r29
    fmr f2, f1
    bl fn_8009F320
    b lbl_8009D140
lbl_8009D12C:
    lfs f1, lbl_80279478(r2)
    fmr f3, f31
    mr r3, r29
    fmr f2, f1
    bl fn_8009F5F0
lbl_8009D140:
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
    lwz r31, 0x4(r29)
    lis r3, 0x330b
    lwz r30, 0xc(r29)
    fmr f1, f29
    fmr f2, f30
    li r0, 0x0
    stw r3, 0x4(r29)
    fmr f3, f31
    mr r3, r29
    stw r0, 0xc(r29)
    bl fn_8009F5F0
    stw r31, 0x4(r29)
    stw r30, 0xc(r29)
lbl_8009D188:
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    psq_l f30, 0x98(r1), 0, 0
    lfd f30, 0x90(r1)
    psq_l f29, 0x88(r1), 0, 0
    lfd f29, 0x80(r1)
    psq_l f28, 0x78(r1), 0, 0
    lfd f28, 0x70(r1)
    psq_l f27, 0x68(r1), 0, 0
    lfd f27, 0x60(r1)
    lwz r31, 0x5c(r1)
    lwz r30, 0x58(r1)
    lwz r0, 0xb4(r1)
    lwz r29, 0x54(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_8009D1CC() {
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
    stmw r17, 0x154(r1)
    lwz r5, lbl_80279458(r2)
    lis r4, lbl_80201B34@ha
    lwz r7, lbl_8027945C(r2)
    addi r4, r4, lbl_80201B34@l
    li r0, 0x15
    stw r5, 0x18(r1)
    addi r6, r1, 0x60
    subi r5, r4, 0x4
    stw r7, 0x1c(r1)
    mtctr r0
lbl_8009D22C:
    lwz r4, 0x4(r5)
    lwzu r0, 0x8(r5)
    stw r4, 0x4(r6)
    stwu r0, 0x8(r6)
    bdnz lbl_8009D22C
    lis r4, lbl_802261D8@ha
    lwz r5, 0x4(r5)
    addi r4, r4, lbl_802261D8@l
    lwz r0, 0x14(r4)
    stw r5, 0x4(r6)
    cmpwi r0, 0x16
    beq lbl_8009DA48
    lis r4, lbl_802233A8@ha
    addi r4, r4, lbl_802233A8@l
    lha r0, 0x2e(r4)
    clrlwi. r0, r0, 31
    beq lbl_8009DA48
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_8009DA48
    lis r3, lbl_802261C8@ha
    li r26, 0x0
    addi r29, r3, lbl_802261C8@l
    li r27, 0x0
    lwz r3, 0x0(r29)
    lwz r0, 0xc(r3)
    cmplwi r0, 0x0
    beq lbl_8009D2A0
    li r27, 0x1
lbl_8009D2A0:
    addi r4, r29, 0x4
    lwz r3, 0x4(r29)
    lwz r0, 0xc(r3)
    cmplwi r0, 0x0
    beq lbl_8009D2B8
    addi r27, r27, 0x1
lbl_8009D2B8:
    lwzu r3, 0x4(r4)
    lwz r0, 0xc(r3)
    cmplwi r0, 0x0
    beq lbl_8009D2CC
    addi r27, r27, 0x1
lbl_8009D2CC:
    lwz r3, 0x4(r4)
    lwz r0, 0xc(r3)
    cmplwi r0, 0x0
    beq lbl_8009D2E0
    addi r27, r27, 0x1
lbl_8009D2E0:
    lis r3, lbl_802261D8@ha
    subi r27, r27, 0x1
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x34(r3)
    cmpwi r0, 0x3
    beq lbl_8009D36C
    bge lbl_8009D308
    cmpwi r0, 0x2
    bge lbl_8009D3C8
    b lbl_8009D3E4
lbl_8009D308:
    cmpwi r0, 0x5
    bge lbl_8009D3E4
    subfic r0, r27, 0x3
    lfs f0, lbl_8027954C(r2)
    xoris r3, r0, 0x8000
    lis r0, 0x4330
    stw r3, 0x114(r1)
    lfs f6, lbl_80279528(r2)
    stw r0, 0x110(r1)
    lfd f2, lbl_80279490(r2)
    lfd f1, 0x110(r1)
    lfd f5, lbl_80279538(r2)
    fsub f4, f1, f2
    lfd f3, lbl_80279530(r2)
    lfs f1, lbl_80279548(r2)
    lfd f2, lbl_80279540(r2)
    fnmsub f3, f5, f4, f3
    stfs f6, 0x2c(r1)
    stfs f1, 0x34(r1)
    fsub f1, f3, f2
    stfs f0, 0x18(r1)
    stfs f0, 0x1c(r1)
    frsp f0, f1
    stfs f0, 0x30(r1)
    b lbl_8009D3FC
lbl_8009D36C:
    subfic r0, r27, 0x3
    lfs f0, lbl_80279560(r2)
    xoris r3, r0, 0x8000
    lis r0, 0x4330
    stw r3, 0x114(r1)
    lfs f6, lbl_80279550(r2)
    stw r0, 0x110(r1)
    lfd f2, lbl_80279490(r2)
    lfd f1, 0x110(r1)
    lfd f5, lbl_80279538(r2)
    fsub f4, f1, f2
    lfd f3, lbl_80279530(r2)
    lfs f1, lbl_80279548(r2)
    lfd f2, lbl_80279558(r2)
    fnmsub f3, f5, f4, f3
    stfs f6, 0x2c(r1)
    stfs f1, 0x34(r1)
    fsub f1, f3, f2
    stfs f0, 0x18(r1)
    stfs f0, 0x1c(r1)
    frsp f0, f1
    stfs f0, 0x30(r1)
    b lbl_8009D3FC
lbl_8009D3C8:
    lfs f2, lbl_80279564(r2)
    lfs f1, lbl_80279568(r2)
    lfs f0, lbl_80279548(r2)
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
    b lbl_8009D3FC
lbl_8009D3E4:
    lfs f2, lbl_80279564(r2)
    lfs f1, lbl_8027956C(r2)
    lfs f0, lbl_80279548(r2)
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
lbl_8009D3FC:
    lis r3, lbl_802261D8@ha
    addi r31, r3, lbl_802261D8@l
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_8009D434
    lfs f0, lbl_80279574(r2)
    lfs f3, lbl_80279570(r2)
    lfs f2, lbl_8027956C(r2)
    lfs f1, lbl_80279548(r2)
    stfs f3, 0x2c(r1)
    stfs f2, 0x30(r1)
    stfs f1, 0x34(r1)
    stfs f0, 0x18(r1)
    stfs f0, 0x1c(r1)
lbl_8009D434:
    lfs f0, lbl_8027948C(r2)
    li r28, 0x0
    lwz r30, 0x10c(r1)
    stfs f0, 0x3c(r1)
    stfs f0, 0x40(r1)
lbl_8009D448:
    lwz r3, 0x0(r29)
    lwz r25, 0xc(r3)
    b lbl_8009D85C
lbl_8009D454:
    lwz r0, 0x8(r31)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_8009D65C
    lwz r3, 0x0(r25)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 7, 7
    bne lbl_8009D654
    lwz r0, 0x1c(r3)
    cmpwi r26, 0x0
    addi r3, r1, 0x64
    slwi r0, r0, 2
    lwzx r23, r3, r0
    bne lbl_8009D490
    lfs f4, lbl_8027948C(r2)
    b lbl_8009D49C
lbl_8009D490:
    lfs f1, lbl_8027954C(r2)
    lfs f0, 0x18(r1)
    fmuls f4, f1, f0
lbl_8009D49C:
    lfs f3, 0x30(r1)
    lis r24, 0x4330
    lfs f2, 0x3c(r1)
    lis r17, 0xfafa
    lfs f1, 0x34(r1)
    lfs f0, 0x40(r1)
    fadds f28, f3, f2
    stfs f4, 0x38(r1)
    fadds f27, f1, f0
    lfd f31, lbl_80279518(r2)
    lfs f30, lbl_80279578(r2)
    lfs f29, 0x2c(r1)
    b lbl_8009D61C
lbl_8009D4D0:
    mr r3, r23
    addi r4, r1, 0xc
    addi r5, r1, 0x8
    addi r6, r1, 0x10
    bl fn_8007A8B8
    lbz r8, 0x10(r1)
    mr r23, r3
    lbz r0, 0x11(r1)
    addi r4, r1, 0x20
    stw r8, 0x114(r1)
    addi r5, r1, 0x18
    lbz r22, 0x12(r1)
    addi r6, r17, 0x64ff
    stw r24, 0x110(r1)
    addi r9, r1, 0x44
    lbz r21, 0x13(r1)
    li r3, 0x70
    lfd f2, 0x110(r1)
    li r7, 0xc
    stw r0, 0x11c(r1)
    li r10, 0x216
    fsubs f3, f2, f31
    lbz r20, 0x14(r1)
    stw r24, 0x118(r1)
    lbz r19, 0x15(r1)
    fmuls f9, f3, f30
    lfd f2, 0x118(r1)
    stw r22, 0x124(r1)
    fsubs f3, f2, f31
    lbz r18, 0x16(r1)
    stw r24, 0x120(r1)
    lbz r12, 0x17(r1)
    fmuls f8, f3, f30
    lfd f2, 0x120(r1)
    stw r21, 0x12c(r1)
    fsubs f3, f2, f31
    lfs f0, 0x38(r1)
    stw r24, 0x128(r1)
    fadds f0, f29, f0
    lwz r11, 0xc(r1)
    fmuls f7, f3, f30
    lfd f2, 0x128(r1)
    rlwinm r8, r11, 8, 16, 23
    stw r20, 0x134(r1)
    fsubs f3, f2, f31
    lfs f1, lbl_8027948C(r2)
    stw r24, 0x130(r1)
    rlwimi r8, r11, 0, 24, 31
    fmuls f6, f3, f30
    lfd f2, 0x130(r1)
    stw r19, 0x13c(r1)
    fsubs f3, f2, f31
    stw r24, 0x138(r1)
    fmuls f5, f3, f30
    lfd f2, 0x138(r1)
    stw r18, 0x144(r1)
    fsubs f3, f2, f31
    stw r24, 0x140(r1)
    fmuls f4, f3, f30
    lfd f2, 0x140(r1)
    stw r12, 0x14c(r1)
    fsubs f3, f2, f31
    stw r24, 0x148(r1)
    lfd f2, 0x148(r1)
    fmuls f3, f3, f30
    stfs f9, 0x44(r1)
    fsubs f2, f2, f31
    stfs f8, 0x48(r1)
    fmuls f2, f2, f30
    stfs f7, 0x4c(r1)
    stfs f6, 0x50(r1)
    stfs f5, 0x54(r1)
    stfs f4, 0x58(r1)
    stfs f3, 0x5c(r1)
    stfs f2, 0x60(r1)
    stfs f0, 0x20(r1)
    stfs f28, 0x24(r1)
    stfs f27, 0x28(r1)
    bl fn_8007ECD8
    lfs f1, 0x38(r1)
    lfs f0, 0x18(r1)
    fadds f0, f1, f0
    stfs f0, 0x38(r1)
lbl_8009D61C:
    lbz r0, 0x0(r23)
    cmplwi r0, 0x0
    bne lbl_8009D4D0
    lfs f1, 0x3c(r1)
    lfs f0, 0x1c(r1)
    lwz r0, 0x8(r31)
    fsubs f0, f1, f0
    clrrwi. r0, r0, 31
    stfs f0, 0x3c(r1)
    beq lbl_8009D654
    lwz r3, 0x0(r25)
    lwz r0, 0x1c(r3)
    cmpwi r0, 0x14
    beq lbl_8009D864
lbl_8009D654:
    lwz r25, 0xc(r25)
    b lbl_8009D85C
lbl_8009D65C:
    lwz r4, 0x0(r25)
    lwz r3, 0x0(r4)
    rlwinm. r0, r3, 0, 7, 7
    bne lbl_8009D858
    clrlwi. r0, r3, 31
    beq lbl_8009D858
    lwz r0, 0x1c(r4)
    cmpwi r26, 0x0
    addi r3, r1, 0x64
    slwi r0, r0, 2
    lwzx r23, r3, r0
    bne lbl_8009D694
    lfs f4, lbl_8027948C(r2)
    b lbl_8009D6A0
lbl_8009D694:
    lfs f1, lbl_8027954C(r2)
    lfs f0, 0x18(r1)
    fmuls f4, f1, f0
lbl_8009D6A0:
    lfs f3, 0x30(r1)
    lis r24, 0x4330
    lfs f2, 0x3c(r1)
    lis r18, 0xfafa
    lfs f1, 0x34(r1)
    lfs f0, 0x40(r1)
    fadds f28, f3, f2
    stfs f4, 0x38(r1)
    fadds f27, f1, f0
    lfd f31, lbl_80279518(r2)
    lfs f30, lbl_80279578(r2)
    lfs f29, 0x2c(r1)
    b lbl_8009D820
lbl_8009D6D4:
    mr r3, r23
    addi r4, r1, 0xc
    addi r5, r1, 0x8
    addi r6, r1, 0x10
    bl fn_8007A8B8
    lbz r8, 0x10(r1)
    mr r23, r3
    lbz r0, 0x11(r1)
    addi r4, r1, 0x20
    stw r8, 0x14c(r1)
    addi r5, r1, 0x18
    lbz r17, 0x12(r1)
    addi r6, r18, 0x64ff
    stw r24, 0x148(r1)
    addi r9, r1, 0x44
    lbz r22, 0x13(r1)
    li r3, 0x70
    lfd f2, 0x148(r1)
    li r7, 0xc
    stw r0, 0x144(r1)
    li r10, 0x216
    fsubs f3, f2, f31
    lbz r21, 0x14(r1)
    stw r24, 0x140(r1)
    lbz r20, 0x15(r1)
    fmuls f9, f3, f30
    lfd f2, 0x140(r1)
    stw r17, 0x13c(r1)
    fsubs f3, f2, f31
    lbz r19, 0x16(r1)
    stw r24, 0x138(r1)
    lbz r12, 0x17(r1)
    fmuls f8, f3, f30
    lfd f2, 0x138(r1)
    stw r22, 0x134(r1)
    fsubs f3, f2, f31
    lfs f0, 0x38(r1)
    stw r24, 0x130(r1)
    fadds f0, f29, f0
    lwz r11, 0xc(r1)
    fmuls f7, f3, f30
    lfd f2, 0x130(r1)
    rlwinm r8, r11, 8, 16, 23
    stw r21, 0x12c(r1)
    fsubs f3, f2, f31
    lfs f1, lbl_8027948C(r2)
    stw r24, 0x128(r1)
    rlwimi r8, r11, 0, 24, 31
    fmuls f6, f3, f30
    lfd f2, 0x128(r1)
    stw r20, 0x124(r1)
    fsubs f3, f2, f31
    stw r24, 0x120(r1)
    fmuls f5, f3, f30
    lfd f2, 0x120(r1)
    stw r19, 0x11c(r1)
    fsubs f3, f2, f31
    stw r24, 0x118(r1)
    fmuls f4, f3, f30
    lfd f2, 0x118(r1)
    stw r12, 0x114(r1)
    fsubs f3, f2, f31
    stw r24, 0x110(r1)
    lfd f2, 0x110(r1)
    fmuls f3, f3, f30
    stfs f9, 0x44(r1)
    fsubs f2, f2, f31
    stfs f8, 0x48(r1)
    fmuls f2, f2, f30
    stfs f7, 0x4c(r1)
    stfs f6, 0x50(r1)
    stfs f5, 0x54(r1)
    stfs f4, 0x58(r1)
    stfs f3, 0x5c(r1)
    stfs f2, 0x60(r1)
    stfs f0, 0x20(r1)
    stfs f28, 0x24(r1)
    stfs f27, 0x28(r1)
    bl fn_8007ECD8
    lfs f1, 0x38(r1)
    lfs f0, 0x18(r1)
    fadds f0, f1, f0
    stfs f0, 0x38(r1)
lbl_8009D820:
    lbz r0, 0x0(r23)
    cmplwi r0, 0x0
    bne lbl_8009D6D4
    lfs f1, 0x3c(r1)
    lfs f0, 0x1c(r1)
    lwz r0, 0x8(r31)
    fsubs f0, f1, f0
    clrrwi. r0, r0, 31
    stfs f0, 0x3c(r1)
    beq lbl_8009D858
    lwz r3, 0x0(r25)
    lwz r0, 0x1c(r3)
    cmpwi r0, 0x14
    beq lbl_8009D864
lbl_8009D858:
    lwz r25, 0xc(r25)
lbl_8009D85C:
    cmplwi r25, 0x0
    bne lbl_8009D454
lbl_8009D864:
    lwz r3, 0x0(r29)
    lwz r0, 0xc(r3)
    cmplwi r0, 0x0
    beq lbl_8009DA38
    cmpwi r27, 0x0
    xori r26, r26, 0x1
    beq lbl_8009DA38
    lfs f5, 0x18(r1)
    mr r24, r30
    lfs f0, lbl_8027957C(r2)
    lis r25, 0x4330
    lfs f4, lbl_8027954C(r2)
    lis r23, 0xfafa
    fmuls f0, f5, f0
    lfs f3, 0x30(r1)
    lfs f2, 0x3c(r1)
    subi r27, r27, 0x1
    lfs f1, 0x34(r1)
    fmadds f4, f4, f5, f0
    lfs f0, 0x40(r1)
    fadds f28, f3, f2
    lfd f30, lbl_80279518(r2)
    fadds f29, f1, f0
    stfs f4, 0x38(r1)
    lfs f31, lbl_80279578(r2)
    lfs f27, 0x2c(r1)
    b lbl_8009DA1C
lbl_8009D8D0:
    mr r3, r24
    addi r4, r1, 0xc
    addi r5, r1, 0x8
    addi r6, r1, 0x10
    bl fn_8007A8B8
    lbz r0, 0x10(r1)
    mr r24, r3
    lbz r18, 0x11(r1)
    addi r4, r1, 0x20
    stw r0, 0x14c(r1)
    addi r5, r1, 0x18
    lbz r19, 0x12(r1)
    addi r6, r23, 0x64ff
    stw r25, 0x148(r1)
    addi r9, r1, 0x44
    lbz r20, 0x13(r1)
    li r3, 0x70
    lfd f2, 0x148(r1)
    li r7, 0xc
    stw r18, 0x144(r1)
    li r10, 0x216
    fsubs f3, f2, f30
    lbz r21, 0x14(r1)
    stw r25, 0x140(r1)
    lbz r22, 0x15(r1)
    fmuls f9, f3, f31
    lfd f2, 0x140(r1)
    stw r19, 0x13c(r1)
    fsubs f3, f2, f30
    lbz r12, 0x16(r1)
    stw r25, 0x138(r1)
    lbz r11, 0x17(r1)
    fmuls f8, f3, f31
    lfd f2, 0x138(r1)
    stw r20, 0x134(r1)
    fsubs f3, f2, f30
    lfs f0, 0x38(r1)
    stw r25, 0x130(r1)
    fadds f0, f27, f0
    lwz r0, 0xc(r1)
    fmuls f7, f3, f31
    lfd f2, 0x130(r1)
    rlwinm r8, r0, 8, 16, 23
    stw r21, 0x12c(r1)
    fsubs f3, f2, f30
    lfs f1, lbl_8027948C(r2)
    stw r25, 0x128(r1)
    rlwimi r8, r0, 0, 24, 31
    fmuls f6, f3, f31
    lfd f2, 0x128(r1)
    stw r22, 0x124(r1)
    fsubs f3, f2, f30
    stw r25, 0x120(r1)
    fmuls f5, f3, f31
    lfd f2, 0x120(r1)
    stw r12, 0x11c(r1)
    fsubs f3, f2, f30
    stw r25, 0x118(r1)
    fmuls f4, f3, f31
    lfd f2, 0x118(r1)
    stw r11, 0x114(r1)
    fsubs f3, f2, f30
    stw r25, 0x110(r1)
    lfd f2, 0x110(r1)
    fmuls f3, f3, f31
    stfs f9, 0x44(r1)
    fsubs f2, f2, f30
    stfs f8, 0x48(r1)
    fmuls f2, f2, f31
    stfs f7, 0x4c(r1)
    stfs f6, 0x50(r1)
    stfs f5, 0x54(r1)
    stfs f4, 0x58(r1)
    stfs f3, 0x5c(r1)
    stfs f2, 0x60(r1)
    stfs f0, 0x20(r1)
    stfs f28, 0x24(r1)
    stfs f29, 0x28(r1)
    bl fn_8007ECD8
    lfs f1, 0x38(r1)
    lfs f0, 0x18(r1)
    fadds f0, f1, f0
    stfs f0, 0x38(r1)
lbl_8009DA1C:
    lbz r0, 0x0(r24)
    cmplwi r0, 0x0
    bne lbl_8009D8D0
    lfs f1, 0x3c(r1)
    lfs f0, 0x1c(r1)
    fsubs f0, f1, f0
    stfs f0, 0x3c(r1)
lbl_8009DA38:
    addi r28, r28, 0x1
    addi r29, r29, 0x4
    cmpwi r28, 0x4
    blt lbl_8009D448
lbl_8009DA48:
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
    lmw r17, 0x154(r1)
    lwz r0, 0x1e4(r1)
    mtlr r0
    addi r1, r1, 0x1e0
    blr
}

asm void print_shop_text() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    lfs f0, lbl_802794EC(r2)
    la r8, lbl_80279580(r2)
    stw r0, 0x54(r1)
    fmuls f1, f0, f1
    stw r31, 0x4c(r1)
    fmuls f0, f0, f2
    stw r30, 0x48(r1)
    fctiwz f1, f1
    fctiwz f0, f0
    stw r29, 0x44(r1)
    mr r29, r3
    lfs f4, 0x3c(r3)
    lfs f3, 0x40(r3)
    fctiwz f4, f4
    stfd f1, 0x18(r1)
    fctiwz f2, f3
    lwz r7, 0xc0(r3)
    stfd f0, 0x20(r1)
    lwz r30, 0x1c(r1)
    stfd f4, 0x8(r1)
    lwz r31, 0x24(r1)
    mr r5, r30
    stfd f2, 0x10(r1)
    lwz r3, 0xc(r1)
    mr r6, r31
    lwz r4, 0x14(r1)
    crclr 6
    bl print_text_to_screen
    lfs f3, lbl_80279588(r2)
    lis r3, lbl_802231E8@ha
    lfs f2, 0x3c(r29)
    addi r3, r3, lbl_802231E8@l
    lfs f1, lbl_802794B8(r2)
    mr r5, r30
    lfs f0, 0x40(r29)
    fadds f2, f3, f2
    lwz r7, 0xc0(r29)
    mr r6, r31
    fadds f0, f1, f0
    lwz r9, 0x20(r3)
    fctiwz f1, f2
    la r8, lbl_8027958C(r2)
    fctiwz f0, f0
    stfd f1, 0x28(r1)
    stfd f0, 0x30(r1)
    lwz r3, 0x2c(r1)
    lwz r4, 0x34(r1)
    crclr 6
    bl print_text_to_screen
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    lwz r29, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_8009DB6C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r0, 0xf0(r3)
    cmpwi r0, 0x0
    blt lbl_8009DBBC
    cmpwi r0, 0xc
    bge lbl_8009DBBC
    lis r3, lbl_802261D8@ha
    slwi r0, r0, 2
    addi r3, r3, lbl_802261D8@l
    add r3, r3, r0
    lwz r3, 0x2220(r3)
    cmplwi r3, 0x0
    beq lbl_8009DBBC
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    bne lbl_8009DC68
lbl_8009DBBC:
    lwz r4, 0x8(r31)
    li r3, 0x0
    bl init_tpl2
    lis r3, 0x1
    addi r3, r3, -0x8000
    bl fn_80084C0C
    li r3, 0x140
    li r4, 0xf0
    bl fn_80084BB4
    li r3, 0x280
    li r4, 0x1e0
    bl set_tex_stretch
    lwz r0, 0xc0(r31)
    clrlwi r3, r0, 24
    bl set_alpha
    li r3, 0x20
    bl fn_80084BE4
    li r3, 0xff
    li r4, 0xff
    li r5, 0xff
    bl set_rgb
    bl fn_800849C0
    lwz r0, 0xec(r31)
    clrlwi. r0, r0, 31
    beq lbl_8009DC68
    lwz r4, 0x8(r31)
    li r3, 0x0
    bl init_tpl2
    li r3, 0x46
    bl fn_80084C0C
    li r3, 0x140
    li r4, 0xf0
    bl fn_80084BB4
    li r3, 0x280
    li r4, 0x1e0
    bl set_tex_stretch
    li r3, 0xff
    bl set_alpha
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl set_rgb
    bl fn_800849C0
lbl_8009DC68:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8009DC7C() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stfd f30, 0x30(r1)
    psq_st f30, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    fmr f30, f1
    mr r31, r3
    fmr f31, f2
    bl get_lpCTD
    lfs f0, lbl_802794EC(r2)
    la r8, lbl_80279594(r2)
    lfs f3, 0x3c(r31)
    fmuls f1, f0, f30
    lfs f2, 0x40(r31)
    fmuls f0, f0, f31
    lwz r0, 0xec(r31)
    fctiwz f3, f3
    lwz r9, 0x0(r3)
    fctiwz f2, f2
    slwi r0, r0, 2
    fctiwz f1, f1
    stfd f3, 0x8(r1)
    fctiwz f0, f0
    lwz r7, 0xc0(r31)
    stfd f2, 0x10(r1)
    lwz r3, 0xc(r1)
    stfd f1, 0x18(r1)
    lwz r4, 0x14(r1)
    stfd f0, 0x20(r1)
    lwz r5, 0x1c(r1)
    lwz r6, 0x24(r1)
    lwzx r9, r9, r0
    crclr 6
    bl print_text_to_screen
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    psq_l f30, 0x38(r1), 0, 0
    lfd f30, 0x30(r1)
    lwz r0, 0x54(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_8009DD34() {
    nofralloc
    stwu r1, -0x110(r1)
    mflr r0
    stw r0, 0x114(r1)
    stfd f31, 0x100(r1)
    psq_st f31, 0x108(r1), 0, 0
    stfd f30, 0xf0(r1)
    psq_st f30, 0xf8(r1), 0, 0
    stfd f29, 0xe0(r1)
    psq_st f29, 0xe8(r1), 0, 0
    stfd f28, 0xd0(r1)
    psq_st f28, 0xd8(r1), 0, 0
    stfd f27, 0xc0(r1)
    psq_st f27, 0xc8(r1), 0, 0
    stfd f26, 0xb0(r1)
    psq_st f26, 0xb8(r1), 0, 0
    stfd f25, 0xa0(r1)
    psq_st f25, 0xa8(r1), 0, 0
    stfd f24, 0x90(r1)
    psq_st f24, 0x98(r1), 0, 0
    stfd f23, 0x80(r1)
    psq_st f23, 0x88(r1), 0, 0
    stmw r26, 0x68(r1)
    lis r4, lbl_802018E8@ha
    fmr f25, f1
    addi r6, r4, lbl_802018E8@l
    mr r26, r3
    lwz r3, 0x0(r6)
    addi r4, r1, 0x28
    lwz r7, 0x4(r6)
    lwz r8, 0x8(r6)
    addi r5, r1, 0x10
    lwz r0, 0xc(r6)
    li r6, -0x1
    stw r3, 0x18(r1)
    li r3, 0x61
    lfd f0, lbl_802795A0(r2)
    li r9, 0x0
    stw r7, 0x1c(r1)
    li r7, 0x82
    lfs f2, lbl_802794C8(r2)
    li r10, 0x211
    stw r8, 0x20(r1)
    lis r8, 0x5
    lfd f5, lbl_802795A8(r2)
    stw r0, 0x24(r1)
    lfs f4, lbl_802795B0(r2)
    lfs f6, 0x3c(r26)
    lfs f3, 0x40(r26)
    fdiv f6, f6, f0
    lfs f1, lbl_8027948C(r2)
    lwz r11, lbl_80279450(r2)
    lwz r0, lbl_80279454(r2)
    lfs f0, lbl_80279498(r2)
    stfs f1, 0x30(r1)
    fdivs f2, f3, f2
    stw r11, 0x10(r1)
    stw r0, 0x14(r1)
    fsub f24, f6, f5
    fmadds f23, f4, f2, f0
    frsp f24, f24
    stfs f23, 0x2c(r1)
    stfs f24, 0x28(r1)
    bl fn_8007ECD8
    lwz r27, 0xec(r26)
    lfs f1, lbl_8027948C(r2)
    lfs f0, 0x0(r27)
    fcmpu cr0, f1, f0
    bne lbl_8009DEE8
    lfs f0, 0x4(r27)
    fcmpu cr0, f1, f0
    bne lbl_8009DEE8
    lfs f0, 0x8(r27)
    fcmpu cr0, f1, f0
    bne lbl_8009DEE8
    lfs f0, 0xc(r27)
    fcmpu cr0, f1, f0
    bne lbl_8009DEE8
    lfs f0, 0x10(r27)
    fcmpu cr0, f1, f0
    bne lbl_8009DEE8
    lfs f0, 0x14(r27)
    fcmpu cr0, f1, f0
    bne lbl_8009DEE8
    lfs f0, 0x18(r27)
    fcmpu cr0, f1, f0
    bne lbl_8009DEE8
    lfs f0, 0x1c(r27)
    fcmpu cr0, f1, f0
    bne lbl_8009DEE8
    lfs f3, 0x3c(r26)
    li r3, 0x82
    lfs f2, lbl_80279498(r2)
    li r6, 0x0
    lfs f1, lbl_802794C8(r2)
    li r7, -0x1
    lfs f0, 0x40(r26)
    fsubs f2, f3, f2
    li r8, 0x34
    li r9, 0x44
    fadds f0, f1, f0
    lis r10, 0x39
    fctiwz f1, f2
    fctiwz f0, f0
    stfd f1, 0x50(r1)
    stfd f0, 0x58(r1)
    lwz r4, 0x54(r1)
    lwz r5, 0x5c(r1)
    bl fn_800824EC
    b lbl_8009E0C0
lbl_8009DEE8:
    lfs f0, lbl_802795B4(r2)
    mr r30, r27
    lfs f26, lbl_8027948C(r2)
    li r29, 0x0
    fmuls f25, f0, f25
    lfs f27, lbl_80279478(r2)
    stfs f24, 0x34(r1)
    li r28, 0x0
    lfs f28, lbl_802794F0(r2)
    lis r31, 0x4330
    stfs f23, 0x38(r1)
    lfd f29, lbl_80279490(r2)
    stfs f26, 0x3c(r1)
    lfs f30, lbl_8027957C(r2)
    lfd f31, lbl_802795B8(r2)
lbl_8009DF24:
    lfs f4, 0x0(r30)
    fdivs f5, f25, f4
    fcmpo cr0, f5, f27
    ble lbl_8009DF3C
    fmr f5, f27
    b lbl_8009DF4C
lbl_8009DF3C:
    lfs f0, lbl_8027948C(r2)
    fcmpo cr0, f5, f0
    bge lbl_8009DF4C
    fmr f5, f0
lbl_8009DF4C:
    xoris r0, r29, 0x8000
    stw r31, 0x58(r1)
    addi r3, r28, 0x1
    lwz r11, lbl_8027703C(r13)
    stw r0, 0x5c(r1)
    slwi r0, r3, 29
    srwi r3, r3, 31
    lfd f0, 0x58(r1)
    subf r0, r3, r0
    rotlwi r0, r0, 3
    fsubs f2, f0, f29
    add r0, r0, r3
    slwi r0, r0, 2
    lfsx f0, r27, r0
    fmuls f2, f28, f2
    fdivs f1, f25, f0
    fctiwz f2, f2
    fcmpo cr0, f1, f27
    stfd f2, 0x50(r1)
    lwz r3, 0x54(r1)
    addi r0, r3, 0x2
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    rlwinm r3, r3, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f3, r11, r3
    lfsx f2, r11, r0
    fmuls f3, f3, f4
    fmuls f2, f2, f4
    fmuls f3, f3, f30
    fmuls f2, f2, f30
    fmuls f3, f5, f3
    fmuls f4, f5, f2
    ble lbl_8009DFDC
    fmr f1, f27
    b lbl_8009DFEC
lbl_8009DFDC:
    lfs f2, lbl_8027948C(r2)
    fcmpo cr0, f1, f2
    bge lbl_8009DFEC
    fmr f1, f2
lbl_8009DFEC:
    addi r0, r29, 0x2d
    fmadd f2, f31, f4, f23
    xoris r3, r0, 0x8000
    stw r31, 0x58(r1)
    fmadd f3, f31, f3, f24
    li r0, 0x217
    stw r3, 0x5c(r1)
    lfd f4, 0x58(r1)
    frsp f2, f2
    frsp f3, f3
    fsubs f4, f4, f29
    addi r3, r1, 0x28
    addi r4, r1, 0x18
    li r5, 0x0
    li r6, 0x0
    fmuls f4, f28, f4
    li r7, 0x0
    li r8, 0x3
    li r9, 0x0
    li r10, 0x0
    fctiwz f4, f4
    stfd f4, 0x50(r1)
    lwz r12, 0x54(r1)
    addi r12, r12, 0x2
    srawi r26, r12, 2
    addi r12, r26, 0x1000
    rlwinm r26, r26, 2, 16, 29
    rlwinm r12, r12, 2, 16, 29
    lfsx f5, r11, r26
    lfsx f4, r11, r12
    fmuls f5, f5, f0
    fmuls f0, f4, f0
    stfs f3, 0x28(r1)
    fmuls f3, f5, f30
    stfs f2, 0x2c(r1)
    fmuls f0, f0, f30
    stfs f26, 0x30(r1)
    fmuls f2, f1, f3
    fmuls f0, f1, f0
    stfs f26, 0x48(r1)
    fmadd f1, f31, f2, f24
    fmadd f0, f31, f0, f23
    frsp f1, f1
    frsp f0, f0
    stfs f1, 0x40(r1)
    stfs f0, 0x44(r1)
    stw r0, 0x8(r1)
    bl fn_8007E478
    addi r29, r29, 0x2d
    addi r28, r28, 0x1
    cmpwi r29, 0x168
    addi r30, r30, 0x4
    blt lbl_8009DF24
lbl_8009E0C0:
    psq_l f31, 0x108(r1), 0, 0
    lfd f31, 0x100(r1)
    psq_l f30, 0xf8(r1), 0, 0
    lfd f30, 0xf0(r1)
    psq_l f29, 0xe8(r1), 0, 0
    lfd f29, 0xe0(r1)
    psq_l f28, 0xd8(r1), 0, 0
    lfd f28, 0xd0(r1)
    psq_l f27, 0xc8(r1), 0, 0
    lfd f27, 0xc0(r1)
    psq_l f26, 0xb8(r1), 0, 0
    lfd f26, 0xb0(r1)
    psq_l f25, 0xa8(r1), 0, 0
    lfd f25, 0xa0(r1)
    psq_l f24, 0x98(r1), 0, 0
    lfd f24, 0x90(r1)
    psq_l f23, 0x88(r1), 0, 0
    lfd f23, 0x80(r1)
    lmw r26, 0x68(r1)
    lwz r0, 0x114(r1)
    mtlr r0
    addi r1, r1, 0x110
    blr
}

asm void print_score_attack_score() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stfd f30, 0x40(r1)
    psq_st f30, 0x48(r1), 0, 0
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    stw r29, 0x34(r1)
    stw r28, 0x30(r1)
    mr r30, r3
    fmr f31, f1
    lwz r0, 0xf0(r3)
    li r31, 0x0
    cmpwi r0, 0x1
    bne lbl_8009E170
    lfs f1, lbl_802795C0(r2)
    lfs f0, 0x3c(r30)
    fnmsubs f30, f1, f31, f0
    b lbl_8009E178
lbl_8009E170:
    lfs f0, 0x3c(r30)
    fmuls f30, f0, f31
lbl_8009E178:
    lis r3, lbl_802261D8@ha
    addi r6, r3, lbl_802261D8@l
    lwz r0, 0x14(r6)
    cmpwi r0, 0x3
    bne lbl_8009E1AC
    lwz r5, 0x17c(r6)
    addi r3, r1, 0x8
    lwz r0, 0x438(r6)
    la r4, lbl_802795C4(r2)
    add r5, r5, r0
    crclr 6
    bl sprintf
    b lbl_8009E1CC
lbl_8009E1AC:
    lwz r0, 0xec(r30)
    addi r3, r1, 0x8
    la r4, lbl_802795C4(r2)
    mulli r0, r0, 0x2bc
    add r5, r6, r0
    lwz r5, 0x17c(r5)
    crclr 6
    bl sprintf
lbl_8009E1CC:
    lfs f0, lbl_80279588(r2)
    addi r29, r1, 0x8
    li r28, 0x0
    fmuls f31, f0, f31
lbl_8009E1DC:
    cmpwi r28, 0x6
    beq lbl_8009E204
    cmpwi r31, 0x0
    bne lbl_8009E208
    lbz r0, 0x0(r29)
    extsb r3, r0
    subic. r0, r3, 0x30
    beq lbl_8009E208
    li r31, 0x1
    b lbl_8009E208
lbl_8009E204:
    li r31, 0x1
lbl_8009E208:
    cmpwi r31, 0x1
    bne lbl_8009E258
    lfs f1, 0x40(r30)
    fctiwz f2, f30
    lfs f0, lbl_802794EC(r2)
    li r5, 0x18
    lbz r0, 0x0(r29)
    li r6, 0x18
    fsubs f0, f1, f0
    stfd f2, 0x18(r1)
    extsb r3, r0
    lwz r7, 0xc0(r30)
    subi r9, r3, 0x30
    fctiwz f0, f0
    lwz r3, 0x1c(r1)
    la r8, lbl_802795CC(r2)
    stfd f0, 0x20(r1)
    lwz r4, 0x24(r1)
    crclr 6
    bl print_text_to_screen
lbl_8009E258:
    addi r28, r28, 0x1
    fadds f30, f30, f31
    cmpwi r28, 0x7
    addi r29, r29, 0x1
    blt lbl_8009E1DC
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    psq_l f30, 0x48(r1), 0, 0
    lfd f30, 0x40(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    lwz r0, 0x64(r1)
    lwz r28, 0x30(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_8009E29C() {
    nofralloc
    blr
}

asm void fn_8009E2A0() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    mr r29, r3
    bl get_lpCTD
    lis r4, lbl_802261D8@ha
    lwz r0, 0xec(r29)
    addi r4, r4, lbl_802261D8@l
    lis r5, lbl_80222EB0@ha
    lwz r6, 0x221c(r4)
    addi r4, r5, lbl_80222EB0@l
    slwi r0, r0, 6
    mr r31, r3
    add r4, r4, r0
    cmplwi r6, 0x0
    lwz r30, 0x28(r4)
    beq lbl_8009E82C
    lwz r0, 0x0(r6)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_8009E3AC
    li r0, 0x20
    lfs f0, lbl_8027948C(r2)
    li r3, 0x0
    mtctr r0
lbl_8009E304:
    lwz r5, 0x8(r31)
    addi r4, r3, 0x4
    li r28, -0x1
    addi r0, r3, 0x8
    stwx r28, r5, r4
    li r27, 0x0
    addi r25, r3, 0xc
    addi r12, r3, 0x10
    lwz r4, 0x8(r31)
    addi r11, r3, 0x14
    addi r10, r3, 0x18
    addi r9, r3, 0x1c
    stwx r27, r4, r0
    addi r8, r3, 0x20
    addi r7, r3, 0xc0
    addi r5, r3, 0x64
    lwz r26, 0x8(r31)
    addi r4, r3, 0x98
    addi r0, r3, 0x9c
    li r6, 0x64
    stwx r27, r26, r25
    addi r3, r3, 0xf4
    lwz r25, 0x8(r31)
    stwx r27, r25, r12
    lwz r12, 0x8(r31)
    stwx r27, r12, r11
    lwz r11, 0x8(r31)
    stwx r28, r11, r10
    lwz r10, 0x8(r31)
    stwx r27, r10, r9
    lwz r9, 0x8(r31)
    stwx r27, r9, r8
    lwz r8, 0x8(r31)
    stwx r28, r8, r7
    lwz r7, 0x8(r31)
    stfsx f0, r7, r5
    lwz r5, 0x8(r31)
    stwx r6, r5, r4
    lwz r4, 0x8(r31)
    stwx r6, r4, r0
    bdnz lbl_8009E304
    b lbl_8009E82C
lbl_8009E3AC:
    cmplwi r30, 0x0
    beq lbl_8009E6D8
    lwz r0, 0x8(r6)
    cmpwi r0, 0x4
    bne lbl_8009E6D8
    lwz r0, 0x2c(r29)
    cmpwi r0, 0x1
    bne lbl_8009E484
    li r3, 0x0
    li r0, 0x20
    stw r3, 0x2c(r29)
    lfs f0, lbl_8027948C(r2)
    mtctr r0
lbl_8009E3E0:
    lwz r5, 0x8(r31)
    addi r4, r3, 0x4
    li r25, -0x1
    addi r0, r3, 0x8
    stwx r25, r5, r4
    li r26, 0x0
    addi r28, r3, 0xc
    addi r12, r3, 0x10
    lwz r4, 0x8(r31)
    addi r11, r3, 0x14
    addi r10, r3, 0x18
    addi r9, r3, 0x1c
    stwx r26, r4, r0
    addi r8, r3, 0x20
    addi r7, r3, 0xc0
    addi r5, r3, 0x64
    lwz r27, 0x8(r31)
    addi r4, r3, 0x98
    addi r0, r3, 0x9c
    li r6, 0x64
    stwx r26, r27, r28
    addi r3, r3, 0xf4
    lwz r28, 0x8(r31)
    stwx r26, r28, r12
    lwz r12, 0x8(r31)
    stwx r26, r12, r11
    lwz r11, 0x8(r31)
    stwx r25, r11, r10
    lwz r10, 0x8(r31)
    stwx r26, r10, r9
    lwz r9, 0x8(r31)
    stwx r26, r9, r8
    lwz r8, 0x8(r31)
    stwx r25, r8, r7
    lwz r7, 0x8(r31)
    stfsx f0, r7, r5
    lwz r5, 0x8(r31)
    stwx r6, r5, r4
    lwz r4, 0x8(r31)
    stwx r6, r4, r0
    bdnz lbl_8009E3E0
lbl_8009E484:
    rlwinm. r0, r30, 0, 13, 13
    beq lbl_8009E4B8
    mr r3, r29
    mr r4, r31
    bl fn_8009E840
    lis r6, 0xd00
    mr r3, r29
    mr r4, r31
    li r5, 0x0
    addi r6, r6, 0x7
    li r7, 0x7
    li r8, 0x10e
    bl fn_8009E9E0
lbl_8009E4B8:
    rlwinm. r0, r30, 0, 12, 12
    beq lbl_8009E4EC
    mr r3, r29
    mr r4, r31
    bl fn_8009E840
    lis r6, 0xd00
    mr r3, r29
    mr r4, r31
    li r5, 0x0
    addi r6, r6, 0x7
    li r7, 0x7
    li r8, 0x5a
    bl fn_8009E9E0
lbl_8009E4EC:
    rlwinm. r0, r30, 0, 15, 15
    beq lbl_8009E520
    mr r3, r29
    mr r4, r31
    bl fn_8009E840
    lis r6, 0xd00
    mr r3, r29
    mr r4, r31
    li r5, 0x0
    addi r6, r6, 0x7
    li r7, 0x7
    li r8, 0x0
    bl fn_8009E9E0
lbl_8009E520:
    rlwinm. r0, r30, 0, 14, 14
    beq lbl_8009E554
    mr r3, r29
    mr r4, r31
    bl fn_8009E840
    lis r6, 0xd00
    mr r3, r29
    mr r4, r31
    li r5, 0x0
    addi r6, r6, 0x7
    li r7, 0x7
    li r8, 0xb4
    bl fn_8009E9E0
lbl_8009E554:
    rlwinm. r0, r30, 0, 23, 23
    beq lbl_8009E584
    mr r3, r29
    mr r4, r31
    bl fn_8009E840
    mr r3, r29
    mr r4, r31
    li r5, 0x0
    lis r6, 0xd00
    li r7, 0x0
    li r8, 0x0
    bl fn_8009E9E0
lbl_8009E584:
    rlwinm. r0, r30, 0, 22, 22
    beq lbl_8009E5B8
    mr r3, r29
    mr r4, r31
    bl fn_8009E840
    lis r6, 0xd00
    mr r3, r29
    mr r4, r31
    li r5, 0x0
    addi r6, r6, 0x1
    li r7, 0x1
    li r8, 0x0
    bl fn_8009E9E0
lbl_8009E5B8:
    rlwinm. r0, r30, 0, 21, 21
    beq lbl_8009E5EC
    mr r3, r29
    mr r4, r31
    bl fn_8009E840
    lis r6, 0xd00
    mr r3, r29
    mr r4, r31
    li r5, 0x0
    addi r6, r6, 0x3
    li r7, 0x3
    li r8, 0x0
    bl fn_8009E9E0
lbl_8009E5EC:
    rlwinm. r0, r30, 0, 20, 20
    beq lbl_8009E620
    mr r3, r29
    mr r4, r31
    bl fn_8009E840
    lis r6, 0xd00
    mr r3, r29
    mr r4, r31
    li r5, 0x0
    addi r6, r6, 0x4
    li r7, 0x4
    li r8, 0x0
    bl fn_8009E9E0
lbl_8009E620:
    rlwinm. r0, r30, 0, 26, 26
    beq lbl_8009E654
    mr r3, r29
    mr r4, r31
    bl fn_8009E840
    lis r6, 0xd00
    mr r3, r29
    mr r4, r31
    li r5, 0x0
    addi r6, r6, 0x6
    li r7, 0x6
    li r8, 0x0
    bl fn_8009E9E0
lbl_8009E654:
    rlwinm. r0, r30, 0, 25, 25
    beq lbl_8009E688
    mr r3, r29
    mr r4, r31
    bl fn_8009E840
    lis r6, 0xd00
    mr r3, r29
    mr r4, r31
    li r5, 0x0
    addi r6, r6, 0x5
    li r7, 0x5
    li r8, 0x0
    bl fn_8009E9E0
lbl_8009E688:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x8(r3)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_8009E6CC
    rlwinm. r0, r30, 0, 27, 27
    beq lbl_8009E6CC
    mr r3, r29
    mr r4, r31
    bl fn_8009E840
    mr r3, r29
    mr r4, r31
    li r5, 0x0
    lis r6, 0xd01
    li r7, 0x0
    li r8, 0x0
    bl fn_8009E9E0
lbl_8009E6CC:
    li r0, 0x0
    stw r0, 0x28(r29)
    b lbl_8009E82C
lbl_8009E6D8:
    lwz r3, 0x28(r29)
    cmpwi r3, -0x1
    beq lbl_8009E6EC
    addi r0, r3, 0x1
    stw r0, 0x28(r29)
lbl_8009E6EC:
    lwz r0, 0x28(r29)
    cmpwi r0, 0x78
    bne lbl_8009E82C
    li r0, -0x1
    li r26, 0x0
    stw r0, 0x28(r29)
    li r3, 0x1
    li r0, 0x10
    mr r25, r26
    stw r3, 0x2c(r29)
    mtctr r0
lbl_8009E718:
    lwz r0, 0x8(r31)
    add r4, r0, r25
    lwz r0, 0xec(r4)
    cmpwi r0, 0x13
    bge lbl_8009E790
    li r3, 0x1
    addi r0, r25, 0xb0
    stw r3, 0xa4(r4)
    li r12, 0x0
    addi r8, r25, 0xb4
    li r11, 0xff
    lwz r3, 0x8(r31)
    addi r7, r25, 0xac
    li r9, 0xf
    addi r5, r25, 0xa8
    stwx r12, r3, r0
    addi r3, r25, 0xbc
    li r6, -0x100
    addi r0, r25, 0xb8
    lwz r10, 0x8(r31)
    li r4, -0x1
    stwx r11, r10, r8
    lwz r8, 0x8(r31)
    stwx r9, r8, r7
    lwz r7, 0x8(r31)
    stwx r12, r7, r5
    lwz r5, 0x8(r31)
    stwx r6, r5, r3
    lwz r3, 0x8(r31)
    stwx r4, r3, r0
lbl_8009E790:
    lwz r0, 0x8(r31)
    addi r25, r25, 0xf4
    add r4, r0, r25
    lwz r0, 0xec(r4)
    cmpwi r0, 0x13
    bge lbl_8009E80C
    li r3, 0x1
    addi r0, r25, 0xb0
    stw r3, 0xa4(r4)
    li r12, 0x0
    addi r8, r25, 0xb4
    li r11, 0xff
    lwz r3, 0x8(r31)
    addi r7, r25, 0xac
    li r9, 0xf
    addi r5, r25, 0xa8
    stwx r12, r3, r0
    addi r3, r25, 0xbc
    li r6, -0x100
    addi r0, r25, 0xb8
    lwz r10, 0x8(r31)
    li r4, -0x1
    stwx r11, r10, r8
    lwz r8, 0x8(r31)
    stwx r9, r8, r7
    lwz r7, 0x8(r31)
    stwx r12, r7, r5
    lwz r5, 0x8(r31)
    stwx r6, r5, r3
    lwz r3, 0x8(r31)
    stwx r4, r3, r0
lbl_8009E80C:
    addi r25, r25, 0xf4
    addi r26, r26, 0x1
    bdnz lbl_8009E718
    lwz r0, 0xf0(r29)
    li r4, 0x0
    lwz r3, 0x0(r31)
    slwi r0, r0, 2
    stwx r4, r3, r0
lbl_8009E82C:
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8009E840() {
    nofralloc
    stwu r1, -0x20(r1)
    lfd f2, lbl_80279490(r2)
    stw r31, 0x1c(r1)
    lis r31, 0x4330
    lfs f0, lbl_802795D0(r2)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    lwz r0, 0xf0(r3)
    lwz r7, 0x0(r4)
    slwi r6, r0, 2
    lwzx r5, r7, r6
    addi r0, r5, 0x1
    stwx r0, r7, r6
    lwz r0, 0xf0(r3)
    lwz r6, 0x0(r4)
    slwi r5, r0, 2
    lwzx r0, r6, r5
    clrlwi r0, r0, 27
    stwx r0, r6, r5
    lwz r0, 0xf0(r3)
    lwz r3, 0x0(r4)
    slwi r0, r0, 2
    lwzx r5, r3, r0
    subi r0, r5, 0x1
    clrlwi r0, r0, 27
    b lbl_8009E9C4
lbl_8009E8A8:
    mulli r3, r5, 0xf4
    lwz r8, 0x8(r4)
    addi r7, r3, 0xec
    lwzx r6, r8, r7
    addi r6, r6, 0x1
    stwx r6, r8, r7
    lwz r6, 0x8(r4)
    add r8, r6, r3
    lwz r6, 0xec(r8)
    cmpwi r6, 0x13
    bne lbl_8009E938
    li r7, 0x1
    addi r6, r3, 0xb0
    stw r7, 0xa4(r8)
    li r29, 0x0
    addi r10, r3, 0xb4
    li r30, 0xff
    lwz r8, 0x8(r4)
    addi r9, r3, 0xac
    li r11, 0x5
    addi r7, r3, 0xa8
    stwx r29, r8, r6
    addi r6, r3, 0xbc
    li r8, -0x100
    lwz r12, 0x8(r4)
    stwx r30, r12, r10
    lwz r10, 0x8(r4)
    stwx r11, r10, r9
    lwz r9, 0x8(r4)
    stwx r29, r9, r7
    lwz r7, 0x8(r4)
    stwx r8, r7, r6
    lwz r6, 0x8(r4)
    add r7, r6, r3
    lwz r6, 0xc0(r7)
    stw r6, 0xb8(r7)
lbl_8009E938:
    lwz r6, 0x8(r4)
    addi r5, r5, 0x1
    addi r12, r3, 0x50
    addi r10, r3, 0x2c
    add r6, r6, r3
    addi r8, r3, 0x28
    lfs f1, 0x34(r6)
    li r11, 0x5
    stw r31, 0x8(r1)
    li r9, 0x0
    li r7, 0x8
    clrlwi r5, r5, 27
    stfs f1, 0x44(r6)
    addi r6, r3, 0x1c
    lwz r30, 0x8(r4)
    add r29, r30, r3
    lfs f1, 0x38(r29)
    stfs f1, 0x48(r29)
    lwz r30, 0x8(r4)
    add r29, r30, r3
    lwz r3, 0xec(r29)
    mulli r3, r3, 0x21
    xoris r3, r3, 0x8000
    stw r3, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    stfs f1, 0x4c(r29)
    lwz r3, 0x8(r4)
    stfsx f0, r3, r12
    lwz r3, 0x8(r4)
    stwx r11, r3, r10
    lwz r3, 0x8(r4)
    stwx r9, r3, r8
    lwz r3, 0x8(r4)
    stwx r7, r3, r6
lbl_8009E9C4:
    cmpw r0, r5
    bne lbl_8009E8A8
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    addi r1, r1, 0x20
    blr
}

asm void fn_8009E9E0() {
    nofralloc
    stwu r1, -0x30(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    lwz r0, 0xf0(r3)
    lis r30, 0x4330
    lwz r3, 0x0(r4)
    xoris r5, r8, 0x8000
    slwi r0, r0, 2
    lwz r8, 0x8(r4)
    lwzx r3, r3, r0
    li r0, 0x1
    li r29, 0x3
    lfs f1, lbl_8027948C(r2)
    subi r3, r3, 0x1
    lfs f3, lbl_802795D0(r2)
    clrlwi r3, r3, 27
    stw r30, 0x8(r1)
    mulli r3, r3, 0xf4
    lfd f2, lbl_80279490(r2)
    li r31, 0x5
    stw r5, 0x14(r1)
    li r12, 0x0
    add r5, r8, r3
    stw r0, 0xec(r5)
    li r11, 0x8
    li r10, -0x100
    li r9, 0xff
    lwz r5, 0x8(r4)
    li r8, -0x1
    stw r30, 0x10(r1)
    add r5, r5, r3
    stw r6, 0x4(r5)
    lfd f0, 0x10(r1)
    lwz r5, 0x8(r4)
    fsubs f0, f0, f2
    add r5, r5, r3
    stw r7, 0xc(r5)
    lwz r5, 0x8(r4)
    add r5, r5, r3
    stw r29, 0x8(r5)
    lwz r5, 0x8(r4)
    add r5, r5, r3
    stfs f1, 0x34(r5)
    lwz r5, 0x8(r4)
    add r5, r5, r3
    stfs f3, 0x38(r5)
    lwz r5, 0x8(r4)
    add r5, r5, r3
    lfs f1, 0x34(r5)
    stfs f1, 0x44(r5)
    lwz r5, 0x8(r4)
    add r5, r5, r3
    lfs f1, 0x38(r5)
    stfs f1, 0x48(r5)
    lwz r5, 0x8(r4)
    add r6, r5, r3
    lwz r5, 0xec(r6)
    slwi r5, r5, 5
    xoris r5, r5, 0x8000
    stw r5, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f2
    stfs f1, 0x4c(r6)
    lwz r5, 0x8(r4)
    add r5, r5, r3
    stfs f3, 0x50(r5)
    lwz r5, 0x8(r4)
    add r5, r5, r3
    stw r31, 0x2c(r5)
    lwz r5, 0x8(r4)
    add r5, r5, r3
    stw r12, 0x28(r5)
    lwz r5, 0x8(r4)
    add r5, r5, r3
    stw r11, 0x1c(r5)
    lwz r5, 0x8(r4)
    add r5, r5, r3
    stw r10, 0xc0(r5)
    lwz r5, 0x8(r4)
    add r5, r5, r3
    stw r0, 0xa4(r5)
    lwz r0, 0x8(r4)
    add r5, r0, r3
    stw r12, 0xb0(r5)
    lwz r0, 0x8(r4)
    add r5, r0, r3
    stw r9, 0xb4(r5)
    lwz r0, 0x8(r4)
    add r5, r0, r3
    stw r31, 0xac(r5)
    lwz r0, 0x8(r4)
    add r5, r0, r3
    stw r12, 0xa8(r5)
    lwz r0, 0x8(r4)
    add r5, r0, r3
    stw r8, 0xbc(r5)
    lwz r0, 0x8(r4)
    add r5, r0, r3
    lwz r0, 0xc0(r5)
    stw r0, 0xb8(r5)
    lwz r0, 0x8(r4)
    add r3, r0, r3
    stfs f0, 0x64(r3)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    addi r1, r1, 0x30
    blr
}

asm void fn_8009EB94() {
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
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    fmr f29, f1
    mr r30, r3
    fmr f30, f2
    mr r31, r4
    fmr f31, f3
    bl get_lpCTD
    subic. r0, r31, 0x1
    blt lbl_8009ECBC
    subi r4, r31, 0x1
    lwz r0, 0x4(r30)
    mulli r4, r4, 0xf4
    lwz r3, 0x8(r3)
    cmpwi r0, -0x1
    add r31, r3, r4
    beq lbl_8009ECBC
    lfs f1, lbl_802795D4(r2)
    lfs f0, lbl_802795D8(r2)
    fmuls f4, f1, f30
    lfs f5, 0x40(r30)
    fmuls f0, f0, f29
    lfs f2, 0x3c(r30)
    fsubs f1, f5, f4
    fsubs f3, f2, f0
    fadds f2, f2, f0
    fadds f0, f5, f4
    fctiwz f3, f3
    fctiwz f2, f2
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f3, 0x8(r1)
    stfd f2, 0x10(r1)
    lwz r3, 0xc(r1)
    stfd f1, 0x18(r1)
    lwz r4, 0x14(r1)
    stfd f0, 0x20(r1)
    lwz r5, 0x1c(r1)
    lwz r6, 0x24(r1)
    bl fn_800828E8
    lwz r0, 0x4(r30)
    stw r0, 0x4(r31)
    lwz r0, 0xc(r30)
    stw r0, 0xc(r31)
    lwz r0, 0x8(r30)
    cmpwi r0, 0x5
    bne lbl_8009EC8C
    fmr f1, f29
    mr r3, r31
    fmr f2, f30
    fmr f3, f31
    bl fn_8009F320
    b lbl_8009ECA0
lbl_8009EC8C:
    fmr f1, f29
    mr r3, r31
    fmr f2, f30
    fmr f3, f31
    bl fn_8009F5F0
lbl_8009ECA0:
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
    li r0, -0x1
    stw r0, 0x4(r31)
lbl_8009ECBC:
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    psq_l f30, 0x48(r1), 0, 0
    lfd f30, 0x40(r1)
    psq_l f29, 0x38(r1), 0, 0
    lfd f29, 0x30(r1)
    lwz r31, 0x2c(r1)
    lwz r0, 0x64(r1)
    lwz r30, 0x28(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_8009ECEC() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stfd f30, 0x30(r1)
    psq_st f30, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    mr r31, r3
    fmr f30, f1
    lwz r5, 0x70(r3)
    fmr f31, f2
    lwz r3, 0x74(r3)
    mr r30, r4
    srwi r0, r5, 31
    add r4, r0, r5
    srwi r0, r3, 31
    srawi r5, r4, 1
    lwz r4, 0xec(r31)
    add r0, r0, r3
    lwz r6, 0xf0(r31)
    srawi r0, r0, 1
    subf r3, r5, r4
    add r4, r4, r5
    subf r5, r0, r6
    add r0, r6, r0
    extsh r3, r3
    extsh r4, r4
    extsh r5, r5
    extsh r6, r0
    bl fn_800828E8
    lfs f0, lbl_802794EC(r2)
    lfs f3, 0x3c(r31)
    fmuls f1, f0, f30
    lfs f2, 0x40(r31)
    fmuls f0, f0, f31
    lwz r3, 0x14(r30)
    fctiwz f3, f3
    lwz r0, 0xa0(r31)
    fctiwz f2, f2
    lwz r3, 0x5c(r3)
    fctiwz f1, f1
    stfd f3, 0x8(r1)
    fctiwz f0, f0
    lwz r7, 0xc0(r31)
    stfd f2, 0x10(r1)
    add r8, r3, r0
    lwz r3, 0xc(r1)
    stfd f1, 0x18(r1)
    lwz r4, 0x14(r1)
    stfd f0, 0x20(r1)
    lwz r5, 0x1c(r1)
    lwz r6, 0x24(r1)
    crclr 6
    bl fn_800430AC
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    psq_l f30, 0x38(r1), 0, 0
    lfd f30, 0x30(r1)
    lwz r31, 0x2c(r1)
    lwz r0, 0x54(r1)
    lwz r30, 0x28(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_8009EE08() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stfd f30, 0x30(r1)
    psq_st f30, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    mr r31, r3
    fmr f30, f1
    lwz r5, 0x70(r3)
    fmr f31, f2
    lwz r3, 0x74(r3)
    mr r30, r4
    srwi r0, r5, 31
    add r4, r0, r5
    srwi r0, r3, 31
    srawi r5, r4, 1
    lwz r4, 0xec(r31)
    add r0, r0, r3
    lwz r6, 0xf0(r31)
    srawi r0, r0, 1
    subf r3, r5, r4
    add r4, r4, r5
    subf r5, r0, r6
    add r0, r6, r0
    extsh r3, r3
    extsh r4, r4
    extsh r5, r5
    extsh r6, r0
    bl fn_800828E8
    lfs f0, lbl_802794EC(r2)
    lfs f3, 0x3c(r31)
    fmuls f1, f0, f30
    lfs f2, 0x40(r31)
    fmuls f0, f0, f31
    lwz r3, 0x14(r30)
    fctiwz f3, f3
    lwz r0, 0xa0(r31)
    fctiwz f2, f2
    lwz r3, 0x5c(r3)
    fctiwz f1, f1
    stfd f3, 0x8(r1)
    fctiwz f0, f0
    lwz r7, 0xc0(r31)
    stfd f2, 0x10(r1)
    add r8, r3, r0
    lwz r3, 0xc(r1)
    stfd f1, 0x18(r1)
    lwz r4, 0x14(r1)
    stfd f0, 0x20(r1)
    lwz r5, 0x1c(r1)
    lwz r6, 0x24(r1)
    crclr 6
    bl print_text_to_screen
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    psq_l f30, 0x38(r1), 0, 0
    lfd f30, 0x30(r1)
    lwz r31, 0x2c(r1)
    lwz r0, 0x54(r1)
    lwz r30, 0x28(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_8009EF24() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x28(r1)
    fmr f31, f3
    stfd f30, 0x20(r1)
    fmr f30, f2
    stfd f29, 0x18(r1)
    fmr f29, f1
    stw r31, 0x14(r1)
    mr r31, r3
    lwz r0, 0x4(r3)
    cmpwi r0, -0x1
    beq lbl_8009EFC4
    lwz r5, 0xec(r31)
    li r3, 0x0
    lwz r0, 0xf0(r31)
    li r4, 0x280
    extsh r5, r5
    extsh r6, r0
    bl fn_800828E8
    lwz r0, 0x8(r31)
    cmpwi r0, 0x5
    bne lbl_8009EF9C
    fmr f1, f29
    mr r3, r31
    fmr f2, f30
    fmr f3, f31
    bl fn_8009F320
    b lbl_8009EFB0
lbl_8009EF9C:
    fmr f1, f29
    mr r3, r31
    fmr f2, f30
    fmr f3, f31
    bl fn_8009F5F0
lbl_8009EFB0:
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
lbl_8009EFC4:
    lwz r0, 0x34(r1)
    lfd f31, 0x28(r1)
    lfd f30, 0x20(r1)
    lfd f29, 0x18(r1)
    lwz r31, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8009EFE4() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x28(r1)
    fmr f31, f3
    stfd f30, 0x20(r1)
    fmr f30, f2
    stfd f29, 0x18(r1)
    fmr f29, f1
    stw r31, 0x14(r1)
    mr r31, r3
    lwz r0, 0x4(r3)
    cmpwi r0, -0x1
    beq lbl_8009F084
    lwz r3, 0xec(r31)
    li r5, 0x0
    lwz r0, 0xf0(r31)
    li r6, 0x1e0
    extsh r3, r3
    extsh r4, r0
    bl fn_800828E8
    lwz r0, 0x8(r31)
    cmpwi r0, 0x5
    bne lbl_8009F05C
    fmr f1, f29
    mr r3, r31
    fmr f2, f30
    fmr f3, f31
    bl fn_8009F320
    b lbl_8009F070
lbl_8009F05C:
    fmr f1, f29
    mr r3, r31
    fmr f2, f30
    fmr f3, f31
    bl fn_8009F5F0
lbl_8009F070:
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
lbl_8009F084:
    lwz r0, 0x34(r1)
    lfd f31, 0x28(r1)
    lfd f30, 0x20(r1)
    lfd f29, 0x18(r1)
    lwz r31, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8009F0A4() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x28(r1)
    fmr f31, f3
    stfd f30, 0x20(r1)
    fmr f30, f2
    stfd f29, 0x18(r1)
    fmr f29, f1
    stw r31, 0x14(r1)
    mr r31, r3
    lwz r0, 0x4(r3)
    cmpwi r0, -0x1
    beq lbl_8009F158
    lwz r3, 0xf0(r31)
    lwz r4, 0xec(r31)
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r3, r0, 1
    add r0, r4, r3
    subf r3, r3, r4
    extsh r3, r3
    extsh r4, r0
    mr r5, r3
    mr r6, r4
    bl fn_800828E8
    lwz r0, 0x8(r31)
    cmpwi r0, 0x5
    bne lbl_8009F130
    fmr f1, f29
    mr r3, r31
    fmr f2, f30
    fmr f3, f31
    bl fn_8009F320
    b lbl_8009F144
lbl_8009F130:
    fmr f1, f29
    mr r3, r31
    fmr f2, f30
    fmr f3, f31
    bl fn_8009F5F0
lbl_8009F144:
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
lbl_8009F158:
    lwz r0, 0x34(r1)
    lfd f31, 0x28(r1)
    lfd f30, 0x20(r1)
    lfd f29, 0x18(r1)
    lwz r31, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8009F178() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x28(r1)
    fmr f31, f3
    stfd f30, 0x20(r1)
    fmr f30, f2
    stfd f29, 0x18(r1)
    fmr f29, f1
    stw r31, 0x14(r1)
    mr r31, r3
    lwz r0, 0x4(r3)
    cmpwi r0, -0x1
    beq lbl_8009F22C
    lwz r5, 0xf0(r31)
    li r3, 0x0
    lwz r6, 0xec(r31)
    li r4, 0x280
    srwi r0, r5, 31
    add r0, r0, r5
    srawi r0, r0, 1
    subf r5, r0, r6
    add r0, r6, r0
    extsh r5, r5
    extsh r6, r0
    bl fn_800828E8
    lwz r0, 0x8(r31)
    cmpwi r0, 0x5
    bne lbl_8009F204
    fmr f1, f29
    mr r3, r31
    fmr f2, f30
    fmr f3, f31
    bl fn_8009F320
    b lbl_8009F218
lbl_8009F204:
    fmr f1, f29
    mr r3, r31
    fmr f2, f30
    fmr f3, f31
    bl fn_8009F5F0
lbl_8009F218:
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
lbl_8009F22C:
    lwz r0, 0x34(r1)
    lfd f31, 0x28(r1)
    lfd f30, 0x20(r1)
    lfd f29, 0x18(r1)
    lwz r31, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8009F24C() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x28(r1)
    fmr f31, f3
    stfd f30, 0x20(r1)
    fmr f30, f2
    stfd f29, 0x18(r1)
    fmr f29, f1
    stw r31, 0x14(r1)
    mr r31, r3
    lwz r0, 0x4(r3)
    cmpwi r0, -0x1
    beq lbl_8009F300
    lwz r3, 0xf0(r31)
    li r5, 0x0
    lwz r4, 0xec(r31)
    li r6, 0x1e0
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r0, r0, 1
    subf r3, r0, r4
    add r0, r4, r0
    extsh r3, r3
    extsh r4, r0
    bl fn_800828E8
    lwz r0, 0x8(r31)
    cmpwi r0, 0x5
    bne lbl_8009F2D8
    fmr f1, f29
    mr r3, r31
    fmr f2, f30
    fmr f3, f31
    bl fn_8009F320
    b lbl_8009F2EC
lbl_8009F2D8:
    fmr f1, f29
    mr r3, r31
    fmr f2, f30
    fmr f3, f31
    bl fn_8009F5F0
lbl_8009F2EC:
    li r3, 0x0
    li r4, 0x280
    li r5, 0x0
    li r6, 0x1e0
    bl fn_800828E8
lbl_8009F300:
    lwz r0, 0x34(r1)
    lfd f31, 0x28(r1)
    lfd f30, 0x20(r1)
    lfd f29, 0x18(r1)
    lwz r31, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8009F320() {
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
    stmw r27, 0x3c(r1)
    mr r27, r3
    fmr f27, f1
    lwz r0, 0x4(r3)
    fmr f28, f2
    fmr f31, f3
    li r28, 0x0
    cmpwi r0, -0x1
    beq lbl_8009F5B4
    srwi r31, r0, 24
    extrwi r29, r0, 8, 8
    mr r3, r31
    clrlwi r30, r0, 16
    bl get_texture_by_id
    slwi r5, r29, 2
    lis r4, 0x4330
    addi r5, r5, 0x4
    stw r4, 0x8(r1)
    lwzx r5, r3, r5
    fcmpu cr0, f27, f28
    stw r4, 0x10(r1)
    lwz r3, 0xc(r5)
    lwz r0, 0x10(r5)
    extsh r3, r3
    lfd f2, lbl_80279490(r2)
    extsh r0, r0
    xoris r3, r3, 0x8000
    xoris r0, r0, 0x8000
    stw r3, 0xc(r1)
    stw r0, 0x14(r1)
    lfd f1, 0x8(r1)
    lfd f0, 0x10(r1)
    fsubs f30, f1, f2
    fsubs f29, f0, f2
    bne lbl_8009F43C
    lwz r0, 0x10(r27)
    cmpwi r0, 0x2
    beq lbl_8009F418
    bge lbl_8009F400
    cmpwi r0, 0x0
    beq lbl_8009F430
    bge lbl_8009F40C
    b lbl_8009F430
lbl_8009F400:
    cmpwi r0, 0x4
    bge lbl_8009F430
    b lbl_8009F424
lbl_8009F40C:
    lfs f0, lbl_802795B0(r2)
    fmuls f30, f30, f0
    b lbl_8009F430
lbl_8009F418:
    lfs f0, lbl_802795B0(r2)
    fmuls f29, f29, f0
    b lbl_8009F430
lbl_8009F424:
    lfs f0, lbl_802795B0(r2)
    fmuls f30, f30, f0
    fmuls f29, f29, f0
lbl_8009F430:
    fmuls f30, f30, f27
    fmuls f29, f29, f27
    b lbl_8009F4A8
lbl_8009F43C:
    lwz r0, 0x10(r27)
    cmpwi r0, 0x2
    beq lbl_8009F488
    bge lbl_8009F45C
    cmpwi r0, 0x0
    beq lbl_8009F468
    bge lbl_8009F474
    b lbl_8009F4A8
lbl_8009F45C:
    cmpwi r0, 0x4
    bge lbl_8009F4A8
    b lbl_8009F498
lbl_8009F468:
    fmuls f30, f30, f27
    fmuls f29, f29, f28
    b lbl_8009F4A8
lbl_8009F474:
    fneg f1, f27
    fneg f0, f28
    fmuls f30, f30, f1
    fmuls f29, f29, f0
    b lbl_8009F4A8
lbl_8009F488:
    fneg f0, f28
    fmuls f30, f30, f27
    fmuls f29, f29, f0
    b lbl_8009F4A8
lbl_8009F498:
    fneg f1, f27
    fneg f0, f28
    fmuls f30, f30, f1
    fmuls f29, f29, f0
lbl_8009F4A8:
    lfs f1, lbl_802795DC(r2)
    lfs f0, lbl_802795E0(r2)
    b lbl_8009F4B8
lbl_8009F4B4:
    fadds f31, f31, f1
lbl_8009F4B8:
    fcmpo cr0, f31, f0
    blt lbl_8009F4B4
    lfs f0, lbl_802795DC(r2)
    b lbl_8009F4CC
lbl_8009F4C8:
    fsubs f31, f31, f0
lbl_8009F4CC:
    fcmpo cr0, f31, f0
    bgt lbl_8009F4C8
    lwz r3, 0xc(r27)
    rlwinm. r0, r3, 0, 21, 21
    beq lbl_8009F4E4
    ori r28, r28, 0x8000
lbl_8009F4E4:
    rlwinm r0, r3, 0, 22, 23
    cmpwi r0, 0x200
    beq lbl_8009F51C
    bge lbl_8009F500
    cmpwi r0, 0x100
    beq lbl_8009F50C
    b lbl_8009F53C
lbl_8009F500:
    cmpwi r0, 0x300
    beq lbl_8009F52C
    b lbl_8009F53C
lbl_8009F50C:
    ori r0, r28, 0x26
    clrlwi r3, r0, 24
    bl fn_80082FC4
    b lbl_8009F544
lbl_8009F51C:
    ori r0, r28, 0x46
    clrlwi r3, r0, 24
    bl fn_80082FC4
    b lbl_8009F544
lbl_8009F52C:
    ori r0, r28, 0x36
    clrlwi r3, r0, 24
    bl fn_80082FC4
    b lbl_8009F544
lbl_8009F53C:
    clrlwi r3, r28, 24
    bl fn_80082FC4
lbl_8009F544:
    lfs f2, lbl_802794F0(r2)
    fctiwz f1, f30
    lfs f4, 0x3c(r27)
    fctiwz f0, f29
    fmuls f2, f2, f31
    lfs f3, 0x40(r27)
    stfd f1, 0x20(r1)
    fctiwz f4, f4
    rlwinm r10, r30, 8, 16, 23
    fctiwz f3, f3
    fctiwz f1, f2
    stfd f0, 0x28(r1)
    lwz r0, 0xc(r27)
    stfd f4, 0x10(r1)
    rlwimi r10, r29, 16, 8, 15
    lwz r7, 0xc0(r27)
    stfd f3, 0x8(r1)
    mr r3, r31
    lwz r4, 0x14(r1)
    rlwimi r10, r0, 0, 24, 31
    stfd f1, 0x18(r1)
    lwz r5, 0xc(r1)
    lwz r6, 0x1c(r1)
    lwz r8, 0x24(r1)
    lwz r9, 0x2c(r1)
    bl fn_80082364
    li r3, 0x0
    bl fn_80082FC4
lbl_8009F5B4:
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
    lmw r27, 0x3c(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void fn_8009F5F0() {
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
    stmw r27, 0x3c(r1)
    mr r27, r3
    fmr f27, f1
    lwz r0, 0x4(r3)
    fmr f28, f2
    fmr f31, f3
    li r28, 0x0
    cmpwi r0, -0x1
    beq lbl_8009F884
    srwi r31, r0, 24
    extrwi r29, r0, 8, 8
    mr r3, r31
    clrlwi r30, r0, 16
    bl get_texture_by_id
    slwi r5, r29, 2
    lis r4, 0x4330
    addi r5, r5, 0x4
    stw r4, 0x8(r1)
    lwzx r5, r3, r5
    fcmpu cr0, f27, f28
    stw r4, 0x10(r1)
    lwz r3, 0xc(r5)
    lwz r0, 0x10(r5)
    extsh r3, r3
    lfd f2, lbl_80279490(r2)
    extsh r0, r0
    xoris r3, r3, 0x8000
    xoris r0, r0, 0x8000
    stw r3, 0xc(r1)
    stw r0, 0x14(r1)
    lfd f1, 0x8(r1)
    lfd f0, 0x10(r1)
    fsubs f30, f1, f2
    fsubs f29, f0, f2
    bne lbl_8009F70C
    lwz r0, 0x10(r27)
    cmpwi r0, 0x2
    beq lbl_8009F6E8
    bge lbl_8009F6D0
    cmpwi r0, 0x0
    beq lbl_8009F700
    bge lbl_8009F6DC
    b lbl_8009F700
lbl_8009F6D0:
    cmpwi r0, 0x4
    bge lbl_8009F700
    b lbl_8009F6F4
lbl_8009F6DC:
    lfs f0, lbl_802795B0(r2)
    fmuls f30, f30, f0
    b lbl_8009F700
lbl_8009F6E8:
    lfs f0, lbl_802795B0(r2)
    fmuls f29, f29, f0
    b lbl_8009F700
lbl_8009F6F4:
    lfs f0, lbl_802795B0(r2)
    fmuls f30, f30, f0
    fmuls f29, f29, f0
lbl_8009F700:
    fmuls f30, f30, f27
    fmuls f29, f29, f27
    b lbl_8009F778
lbl_8009F70C:
    lwz r0, 0x10(r27)
    cmpwi r0, 0x2
    beq lbl_8009F758
    bge lbl_8009F72C
    cmpwi r0, 0x0
    beq lbl_8009F738
    bge lbl_8009F744
    b lbl_8009F778
lbl_8009F72C:
    cmpwi r0, 0x4
    bge lbl_8009F778
    b lbl_8009F768
lbl_8009F738:
    fmuls f30, f30, f27
    fmuls f29, f29, f28
    b lbl_8009F778
lbl_8009F744:
    fneg f1, f27
    fneg f0, f28
    fmuls f30, f30, f1
    fmuls f29, f29, f0
    b lbl_8009F778
lbl_8009F758:
    fneg f0, f28
    fmuls f30, f30, f27
    fmuls f29, f29, f0
    b lbl_8009F778
lbl_8009F768:
    fneg f1, f27
    fneg f0, f28
    fmuls f30, f30, f1
    fmuls f29, f29, f0
lbl_8009F778:
    lfs f1, lbl_802795DC(r2)
    lfs f0, lbl_802795E0(r2)
    b lbl_8009F788
lbl_8009F784:
    fadds f31, f31, f1
lbl_8009F788:
    fcmpo cr0, f31, f0
    blt lbl_8009F784
    lfs f0, lbl_802795DC(r2)
    b lbl_8009F79C
lbl_8009F798:
    fsubs f31, f31, f0
lbl_8009F79C:
    fcmpo cr0, f31, f0
    bgt lbl_8009F798
    lwz r3, 0xc(r27)
    rlwinm. r0, r3, 0, 21, 21
    beq lbl_8009F7B4
    ori r28, r28, 0x8000
lbl_8009F7B4:
    rlwinm r0, r3, 0, 22, 23
    cmpwi r0, 0x200
    beq lbl_8009F7EC
    bge lbl_8009F7D0
    cmpwi r0, 0x100
    beq lbl_8009F7DC
    b lbl_8009F80C
lbl_8009F7D0:
    cmpwi r0, 0x300
    beq lbl_8009F7FC
    b lbl_8009F80C
lbl_8009F7DC:
    ori r0, r28, 0x26
    clrlwi r3, r0, 24
    bl fn_80082FC4
    b lbl_8009F814
lbl_8009F7EC:
    ori r0, r28, 0x46
    clrlwi r3, r0, 24
    bl fn_80082FC4
    b lbl_8009F814
lbl_8009F7FC:
    ori r0, r28, 0x36
    clrlwi r3, r0, 24
    bl fn_80082FC4
    b lbl_8009F814
lbl_8009F80C:
    clrlwi r3, r28, 24
    bl fn_80082FC4
lbl_8009F814:
    lfs f2, lbl_802794F0(r2)
    fctiwz f1, f30
    lfs f4, 0x3c(r27)
    fctiwz f0, f29
    fmuls f2, f2, f31
    lfs f3, 0x40(r27)
    stfd f1, 0x20(r1)
    fctiwz f4, f4
    rlwinm r10, r30, 8, 16, 23
    fctiwz f3, f3
    fctiwz f1, f2
    stfd f0, 0x28(r1)
    lwz r0, 0xc(r27)
    stfd f4, 0x10(r1)
    rlwimi r10, r29, 16, 8, 15
    lwz r7, 0xc0(r27)
    stfd f3, 0x8(r1)
    mr r3, r31
    lwz r4, 0x14(r1)
    rlwimi r10, r0, 0, 24, 31
    stfd f1, 0x18(r1)
    lwz r5, 0xc(r1)
    lwz r6, 0x1c(r1)
    lwz r8, 0x24(r1)
    lwz r9, 0x2c(r1)
    bl fn_800824EC
    li r3, 0x0
    bl fn_80082FC4
lbl_8009F884:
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
    lmw r27, 0x3c(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void call_zz_8006bc48_1() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8006BC48
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8009F8E0() {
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

asm void call_zz_800641a4_() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_800641A4
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8009F92C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x0
    li r4, 0x0
    stw r0, 0x14(r1)
    li r5, 0x80
    stw r31, 0xc(r1)
    bl fn_801D7D88
    mr r31, r3
    bl fn_8009F9E0
    lbz r4, lbl_80277AC3(r13)
    mr r5, r3
    mr r3, r31
    bl fn_801D8E70
    lis r4, fn_80064120@ha
    mr r3, r31
    addi r4, r4, fn_80064120@l
    li r5, 0x1e
    bl fn_801D86B8
    lis r3, 0x201
    lis r4, 0x80
    subi r0, r3, 0x7fdf
    li r5, 0x0
    stw r0, 0x24(r31)
    addi r0, r4, 0x108
    lis r3, fn_8009FAFC@ha
    stw r0, 0x20(r31)
    addi r4, r3, fn_8009FAFC@l
    mr r3, r31
    bl GObj_CreateProcWithCallback
    lis r3, lbl_80222BA8@ha
    li r4, 0x4
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    lis r4, fn_8009F8E0@ha
    mr r6, r3
    addi r5, r4, fn_8009F8E0@l
    mr r3, r31
    li r4, 0x0
    bl fn_801D8F38
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8009F9E0() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    bl HSD_CObjAlloc
    li r4, 0x0
    mr r31, r3
    bl HSD_CObjSetFlags
    mr r3, r31
    li r4, 0x1
    bl HSD_CObjSetProjectionType
    mr r3, r31
    addi r4, r1, 0x1c
    bl HSD_CObjGetViewportf
    mr r3, r31
    addi r4, r1, 0x8
    bl HSD_CObjGetScissor
    lfs f1, lbl_802795E8(r2)
    mr r3, r31
    lfs f2, lbl_802795EC(r2)
    fmr f3, f1
    lfs f4, lbl_802795F0(r2)
    bl HSD_CObjSetViewportfx4
    mr r3, r31
    li r4, 0x0
    li r5, 0x280
    li r6, 0x0
    li r7, 0x1e0
    bl HSD_CObjSetScissorx4
    lfs f2, lbl_802795E8(r2)
    mr r3, r31
    lfs f1, lbl_802795F4(r2)
    addi r4, r1, 0x10
    lfs f0, lbl_802795F8(r2)
    stfs f2, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    bl HSD_CObjSetEyePosition
    lfs f1, lbl_802795E8(r2)
    mr r3, r31
    lfs f0, lbl_802795F4(r2)
    addi r4, r1, 0x10
    stfs f1, 0x10(r1)
    stfs f0, 0x14(r1)
    stfs f1, 0x18(r1)
    bl HSD_CObjSetInterest
    lfs f1, lbl_802795E8(r2)
    mr r3, r31
    bl HSD_CObjSetRoll
    lfs f1, lbl_802795FC(r2)
    mr r3, r31
    bl HSD_CObjSetNear
    lfs f1, lbl_80279600(r2)
    mr r3, r31
    bl HSD_CObjSetFar
    lfs f1, lbl_802795E8(r2)
    mr r3, r31
    lfs f2, lbl_802795F0(r2)
    fmr f3, f1
    lfs f4, lbl_802795EC(r2)
    bl HSD_CObjSetOrtho
    lfs f1, lbl_80279604(r2)
    mr r3, r31
    lfs f2, lbl_80279608(r2)
    bl HSD_CObjSetPerspective
    lwz r0, 0x44(r1)
    mr r3, r31
    lwz r31, 0x3c(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8009FAFC() {
    nofralloc
    blr
}

asm void fn_8009FB00() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    beq lbl_8009FB3C
    clrlwi. r0, r4, 31
    beq lbl_8009FB34
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x0(r31)
    b lbl_8009FBC0
lbl_8009FB34:
    li r3, 0x0
    b lbl_8009FBC0
lbl_8009FB3C:
    lwz r0, 0x0(r31)
    cmpwi r0, 0xf0
    beq lbl_8009FB80
    bge lbl_8009FB64
    cmpwi r0, 0x1
    beq lbl_8009FBBC
    bge lbl_8009FBBC
    cmpwi r0, 0x0
    bge lbl_8009FB70
    b lbl_8009FBBC
lbl_8009FB64:
    cmpwi r0, 0xf2
    bge lbl_8009FBBC
    b lbl_8009FB88
lbl_8009FB70:
    bl fn_8009F92C
    li r0, 0x1
    stw r0, 0x0(r31)
    b lbl_8009FBBC
lbl_8009FB80:
    li r0, 0xf1
    stw r0, 0x0(r31)
lbl_8009FB88:
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x4(r31)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    bl call_zz_800641a4_
    bl fn_80066F6C
    bl call_zz_8006bc48_1
    bl fn_8006BF90
    li r3, 0x1
    lis r4, 0x3
    bl DeleteAllObj
    mr r3, r31
    bl TskFree
lbl_8009FBBC:
    li r3, 0x0
lbl_8009FBC0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8009FBD4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80222BA8@ha
    li r4, 0x170
    stw r0, 0x14(r1)
    addi r3, r3, lbl_80222BA8@l
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    bl F_LoadMalloc
    lis r5, lbl_802261D8@ha
    li r4, 0x0
    addi r31, r5, lbl_802261D8@l
    li r5, 0x170
    stw r3, 0x221c(r31)
    bl memset
    lis r4, fn_8009FB00@ha
    li r3, 0xf
    addi r4, r4, fn_8009FB00@l
    li r5, 0x8
    bl TskSetPrevMalloc
    mr. r30, r3
    beq lbl_8009FC50
    li r4, 0x0
    li r5, 0x8
    bl memset
    li r0, 0x0
    mr r3, r30
    stw r0, 0x0(r30)
    lwz r0, 0x221c(r31)
    stw r0, 0x4(r30)
    bl TskExecFunc
lbl_8009FC50:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8009FC68() {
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
    fmr f31, f1
    cmplwi r3, 0x0
    mr r28, r4
    mr r29, r5
    mr r30, r6
    bne lbl_8009FCAC
    li r3, 0x0
    b lbl_8009FD64
lbl_8009FCAC:
    lwz r4, 0x3c(r3)
    cmplwi r4, 0x0
    bne lbl_8009FCC0
    li r3, 0x0
    b lbl_8009FD64
lbl_8009FCC0:
    lwz r4, 0xb0(r4)
    cmplwi r4, 0x0
    bne lbl_8009FCD4
    li r3, 0x0
    b lbl_8009FD64
lbl_8009FCD4:
    lwz r0, 0x0(r3)
    mr r31, r4
    rlwinm r0, r0, 0, 14, 12
    stw r0, 0x0(r3)
    addi r3, r1, 0x8
    bl fn_800651A4
    b lbl_8009FD58
lbl_8009FCF0:
    cmplwi r31, 0x0
    beq lbl_8009FD00
    lwz r4, 0x8(r31)
    b lbl_8009FD04
lbl_8009FD00:
    li r4, 0x0
lbl_8009FD04:
    cmplwi r4, 0x0
    bne lbl_8009FD14
    lwz r31, 0x4(r31)
    b lbl_8009FD58
lbl_8009FD14:
    lwz r5, 0xc(r4)
    cmplwi r5, 0x0
    bne lbl_8009FD28
    lwz r31, 0x4(r31)
    b lbl_8009FD58
lbl_8009FD28:
    lwz r3, 0x4(r4)
    li r0, 0x0
    oris r3, r3, 0x4000
    stw r3, 0x4(r4)
    stb r28, 0x4(r5)
    stb r29, 0x5(r5)
    stb r30, 0x6(r5)
    stb r0, 0x7(r5)
    lfs f0, 0x10(r5)
    fmuls f0, f0, f31
    stfs f0, 0xc(r5)
    lwz r31, 0x4(r31)
lbl_8009FD58:
    cmplwi r31, 0x0
    bne lbl_8009FCF0
    li r3, 0x0
lbl_8009FD64:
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

asm void fn_8009FD8C() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_8009FD9C
    li r3, 0x0
    blr
lbl_8009FD9C:
    lwz r5, 0x3c(r3)
    cmplwi r5, 0x0
    bne lbl_8009FDB0
    li r3, 0x0
    blr
lbl_8009FDB0:
    lwz r0, 0xb0(r5)
    cmplwi r0, 0x0
    bne lbl_8009FDC4
    li r3, 0x0
    blr
lbl_8009FDC4:
    mr r7, r0
    b lbl_8009FF58
lbl_8009FDCC:
    cmplwi r7, 0x0
    beq lbl_8009FDDC
    lwz r5, 0x8(r7)
    b lbl_8009FDE0
lbl_8009FDDC:
    li r5, 0x0
lbl_8009FDE0:
    cmplwi r5, 0x0
    bne lbl_8009FDF0
    lwz r7, 0x4(r7)
    b lbl_8009FF58
lbl_8009FDF0:
    lwz r6, 0x3c(r3)
    lwz r0, 0x164(r6)
    cmplw r7, r0
    bne lbl_8009FE08
    lwz r7, 0x4(r7)
    b lbl_8009FF58
lbl_8009FE08:
    lwz r0, 0x218(r6)
    cmplw r7, r0
    bne lbl_8009FE1C
    lwz r7, 0x4(r7)
    b lbl_8009FF58
lbl_8009FE1C:
    lwz r0, 0x920(r6)
    cmplw r7, r0
    bne lbl_8009FE30
    lwz r7, 0x4(r7)
    b lbl_8009FF58
lbl_8009FE30:
    lwz r0, 0xbf0(r6)
    cmplw r7, r0
    bne lbl_8009FE44
    lwz r7, 0x4(r7)
    b lbl_8009FF58
lbl_8009FE44:
    lwz r0, 0x1028(r6)
    cmplw r7, r0
    bne lbl_8009FE58
    lwz r7, 0x4(r7)
    b lbl_8009FF58
lbl_8009FE58:
    lwz r0, 0x1244(r6)
    cmplw r7, r0
    bne lbl_8009FE6C
    lwz r7, 0x4(r7)
    b lbl_8009FF58
lbl_8009FE6C:
    lwz r0, 0x13ac(r6)
    cmplw r7, r0
    bne lbl_8009FE80
    lwz r7, 0x4(r7)
    b lbl_8009FF58
lbl_8009FE80:
    lwz r0, 0x194c(r6)
    cmplw r7, r0
    bne lbl_8009FE94
    lwz r7, 0x4(r7)
    b lbl_8009FF58
lbl_8009FE94:
    lwz r0, 0x1ab4(r6)
    cmplw r7, r0
    bne lbl_8009FEA8
    lwz r7, 0x4(r7)
    b lbl_8009FF58
lbl_8009FEA8:
    lwz r0, 0x1c1c(r6)
    cmplw r7, r0
    bne lbl_8009FEBC
    lwz r7, 0x4(r7)
    b lbl_8009FF58
lbl_8009FEBC:
    lwz r0, 0x1d84(r6)
    cmplw r7, r0
    bne lbl_8009FED0
    lwz r7, 0x4(r7)
    b lbl_8009FF58
lbl_8009FED0:
    lwz r0, 0x275c(r6)
    cmplw r7, r0
    bne lbl_8009FEE4
    lwz r7, 0x4(r7)
    b lbl_8009FF58
lbl_8009FEE4:
    lwz r0, 0x28c4(r6)
    cmplw r7, r0
    bne lbl_8009FEF8
    lwz r7, 0x4(r7)
    b lbl_8009FF58
lbl_8009FEF8:
    lwz r0, 0x2a2c(r6)
    cmplw r7, r0
    bne lbl_8009FF0C
    lwz r7, 0x4(r7)
    b lbl_8009FF58
lbl_8009FF0C:
    lwz r0, 0x2b94(r6)
    cmplw r7, r0
    bne lbl_8009FF20
    lwz r7, 0x4(r7)
    b lbl_8009FF58
lbl_8009FF20:
    lwz r5, 0xc(r5)
    cmplwi r5, 0x0
    bne lbl_8009FF34
    lwz r7, 0x4(r7)
    b lbl_8009FF58
lbl_8009FF34:
    lbz r0, 0x0(r4)
    stb r0, 0x4(r5)
    lbz r0, 0x1(r4)
    stb r0, 0x5(r5)
    lbz r0, 0x2(r4)
    stb r0, 0x6(r5)
    lbz r0, 0x3(r4)
    stb r0, 0x7(r5)
    lwz r7, 0x4(r7)
lbl_8009FF58:
    cmplwi r7, 0x0
    bne lbl_8009FDCC
    li r3, 0x0
    blr
}

asm void fn_8009FF68() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    beq lbl_800A0184
    lwz r8, 0x3c(r3)
    cmplwi r8, 0x0
    beq lbl_800A0184
    lwz r0, 0xb0(r8)
    cmplwi r0, 0x0
    beq lbl_800A0184
    mr r5, r0
    b lbl_800A0150
lbl_8009FFA0:
    cmplwi r5, 0x0
    beq lbl_8009FFB0
    lwz r7, 0x8(r5)
    b lbl_8009FFB4
lbl_8009FFB0:
    li r7, 0x0
lbl_8009FFB4:
    cmplwi r7, 0x0
    bne lbl_8009FFC4
    lwz r5, 0x4(r5)
    b lbl_800A0150
lbl_8009FFC4:
    lwz r6, 0x3c(r3)
    lwz r0, 0x164(r6)
    cmplw r5, r0
    bne lbl_8009FFDC
    lwz r5, 0x4(r5)
    b lbl_800A0150
lbl_8009FFDC:
    lwz r0, 0x218(r6)
    cmplw r5, r0
    bne lbl_8009FFF0
    lwz r5, 0x4(r5)
    b lbl_800A0150
lbl_8009FFF0:
    lwz r0, 0x920(r6)
    cmplw r5, r0
    bne lbl_800A0004
    lwz r5, 0x4(r5)
    b lbl_800A0150
lbl_800A0004:
    lwz r0, 0xbf0(r6)
    cmplw r5, r0
    bne lbl_800A0018
    lwz r5, 0x4(r5)
    b lbl_800A0150
lbl_800A0018:
    lwz r0, 0x1028(r6)
    cmplw r5, r0
    bne lbl_800A002C
    lwz r5, 0x4(r5)
    b lbl_800A0150
lbl_800A002C:
    lwz r0, 0x1244(r6)
    cmplw r5, r0
    bne lbl_800A0040
    lwz r5, 0x4(r5)
    b lbl_800A0150
lbl_800A0040:
    lwz r0, 0x13ac(r6)
    cmplw r5, r0
    bne lbl_800A0054
    lwz r5, 0x4(r5)
    b lbl_800A0150
lbl_800A0054:
    lwz r0, 0x194c(r6)
    cmplw r5, r0
    bne lbl_800A0068
    lwz r5, 0x4(r5)
    b lbl_800A0150
lbl_800A0068:
    lwz r0, 0x1ab4(r6)
    cmplw r5, r0
    bne lbl_800A007C
    lwz r5, 0x4(r5)
    b lbl_800A0150
lbl_800A007C:
    lwz r0, 0x1c1c(r6)
    cmplw r5, r0
    bne lbl_800A0090
    lwz r5, 0x4(r5)
    b lbl_800A0150
lbl_800A0090:
    lwz r0, 0x1d84(r6)
    cmplw r5, r0
    bne lbl_800A00A4
    lwz r5, 0x4(r5)
    b lbl_800A0150
lbl_800A00A4:
    lwz r0, 0x275c(r6)
    cmplw r5, r0
    bne lbl_800A00B8
    lwz r5, 0x4(r5)
    b lbl_800A0150
lbl_800A00B8:
    lwz r0, 0x28c4(r6)
    cmplw r5, r0
    bne lbl_800A00CC
    lwz r5, 0x4(r5)
    b lbl_800A0150
lbl_800A00CC:
    lwz r0, 0x2a2c(r6)
    cmplw r5, r0
    bne lbl_800A00E0
    lwz r5, 0x4(r5)
    b lbl_800A0150
lbl_800A00E0:
    lwz r0, 0x2b94(r6)
    cmplw r5, r0
    bne lbl_800A00F4
    lwz r5, 0x4(r5)
    b lbl_800A0150
lbl_800A00F4:
    lwz r6, 0x8(r7)
    cmplwi r6, 0x0
    beq lbl_800A011C
    lwz r0, 0x4c(r6)
    rlwinm r0, r0, 0, 16, 11
    stw r0, 0x4c(r6)
    lwz r6, 0x8(r7)
    lwz r0, 0x4c(r6)
    oris r0, r0, 0x7
    stw r0, 0x4c(r6)
lbl_800A011C:
    lwz r6, 0xc(r7)
    cmplwi r6, 0x0
    bne lbl_800A0130
    lwz r5, 0x4(r5)
    b lbl_800A0150
lbl_800A0130:
    li r0, 0x0
    stb r0, 0x4(r6)
    stb r0, 0x5(r6)
    stb r0, 0x6(r6)
    stb r0, 0x7(r6)
    lfs f0, 0xc(r6)
    stfs f0, 0x10(r6)
    lwz r5, 0x4(r5)
lbl_800A0150:
    cmplwi r5, 0x0
    bne lbl_8009FFA0
    cmpwi r4, 0x0
    beq lbl_800A0184
    lwz r31, 0xb0(r8)
    b lbl_800A017C
lbl_800A0168:
    cmplwi r31, 0x0
    beq lbl_800A0178
    lwz r3, 0x8(r31)
    bl HSD_MObjCompileTev
lbl_800A0178:
    lwz r31, 0x4(r31)
lbl_800A017C:
    cmplwi r31, 0x0
    bne lbl_800A0168
lbl_800A0184:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800A0198() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    fmr f31, f1
    cmplwi r4, 0x0
    bne lbl_800A01C4
    li r3, 0x0
    b lbl_800A028C
lbl_800A01C4:
    lwz r4, 0xb0(r4)
    cmplwi r4, 0x0
    bne lbl_800A01D8
    li r3, 0x0
    b lbl_800A028C
lbl_800A01D8:
    beq lbl_800A01E4
    lwz r4, 0x8(r4)
    b lbl_800A01E8
lbl_800A01E4:
    li r4, 0x0
lbl_800A01E8:
    cmplwi r4, 0x0
    bne lbl_800A01F8
    li r3, 0x0
    b lbl_800A028C
lbl_800A01F8:
    lwz r31, 0xc(r4)
    cmplwi r31, 0x0
    bne lbl_800A020C
    li r3, 0x0
    b lbl_800A028C
lbl_800A020C:
    lwz r4, 0x0(r3)
    li r0, -0xdbf
    rlwinm r4, r4, 0, 14, 12
    stw r4, 0x0(r3)
    lwz r4, 0x4(r3)
    and r0, r4, r0
    stw r0, 0x4(r3)
    addi r3, r1, 0x8
    bl fn_800651A4
    lbz r0, 0x8(r1)
    lfs f0, lbl_80279610(r2)
    stb r0, 0x4(r31)
    lbz r0, 0x9(r1)
    stb r0, 0x5(r31)
    lbz r0, 0xa(r1)
    stb r0, 0x6(r31)
    lfs f1, 0xc(r31)
    fadds f1, f1, f31
    stfs f1, 0xc(r31)
    lfs f1, 0xc(r31)
    fcmpo cr0, f1, f0
    ble lbl_800A0270
    stfs f0, 0xc(r31)
    li r3, 0x1
    b lbl_800A028C
lbl_800A0270:
    lfs f0, lbl_80279614(r2)
    fcmpo cr0, f1, f0
    bge lbl_800A0288
    stfs f0, 0xc(r31)
    li r3, 0x1
    b lbl_800A028C
lbl_800A0288:
    li r3, 0x0
lbl_800A028C:
    psq_l f31, 0x28(r1), 0, 0
    lwz r0, 0x34(r1)
    lfd f31, 0x20(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800A02A8() {
    nofralloc
    cmplwi r4, 0x0
    bne lbl_800A02B8
    li r3, 0x0
    blr
lbl_800A02B8:
    lwz r0, 0xb0(r4)
    cmplwi r0, 0x0
    bne lbl_800A02CC
    li r3, 0x0
    blr
lbl_800A02CC:
    lfs f3, lbl_80279610(r2)
    mr r4, r0
    lfs f0, lbl_80279614(r2)
    li r6, 0x0
    li r5, 0x0
    b lbl_800A0358
lbl_800A02E4:
    cmplwi r4, 0x0
    beq lbl_800A02F4
    lwz r3, 0x8(r4)
    b lbl_800A02F8
lbl_800A02F4:
    li r3, 0x0
lbl_800A02F8:
    cmplwi r3, 0x0
    bne lbl_800A0308
    li r3, 0x0
    blr
lbl_800A0308:
    lwz r3, 0xc(r3)
    cmplwi r3, 0x0
    bne lbl_800A031C
    li r3, 0x0
    blr
lbl_800A031C:
    lfs f2, 0xc(r3)
    fadds f2, f2, f1
    stfs f2, 0xc(r3)
    lfs f2, 0xc(r3)
    fcmpo cr0, f2, f3
    ble lbl_800A033C
    stfs f3, 0xc(r3)
    addi r5, r5, 0x1
lbl_800A033C:
    lfs f2, 0xc(r3)
    fcmpo cr0, f2, f0
    bge lbl_800A0350
    stfs f0, 0xc(r3)
    addi r5, r5, 0x1
lbl_800A0350:
    lwz r4, 0x4(r4)
    addi r6, r6, 0x1
lbl_800A0358:
    cmplwi r4, 0x0
    bne lbl_800A02E4
    subf r0, r6, r5
    cntlzw r0, r0
    srwi r3, r0, 5
    blr
}

asm void fn_800A0370() {
    nofralloc
    cmplwi r4, 0x0
    bne lbl_800A0380
    li r3, 0x0
    blr
lbl_800A0380:
    lwz r3, 0xb0(r4)
    cmplwi r3, 0x0
    bne lbl_800A0394
    li r3, 0x0
    blr
lbl_800A0394:
    beq lbl_800A03A0
    lwz r3, 0x8(r3)
    b lbl_800A03A4
lbl_800A03A0:
    li r3, 0x0
lbl_800A03A4:
    cmplwi r3, 0x0
    bne lbl_800A03B4
    li r3, 0x0
    blr
lbl_800A03B4:
    lwz r3, 0xc(r3)
    cmplwi r3, 0x0
    bne lbl_800A03C8
    li r3, 0x0
    blr
lbl_800A03C8:
    lfs f2, 0xc(r3)
    lfs f0, lbl_80279610(r2)
    fadds f1, f2, f1
    stfs f1, 0xc(r3)
    lfs f1, 0xc(r3)
    fcmpo cr0, f1, f0
    ble lbl_800A03F0
    stfs f0, 0xc(r3)
    li r3, 0x1
    blr
lbl_800A03F0:
    lfs f0, lbl_80279614(r2)
    fcmpo cr0, f1, f0
    bge lbl_800A0408
    stfs f0, 0xc(r3)
    li r3, 0x1
    blr
lbl_800A0408:
    li r3, 0x0
    blr
}

asm void fn_800A0410() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, lbl_80276990(r13)
    bl SetToonTObj
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800A0434() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r3, lbl_80276990(r13)
    bl SetToonTObj
    lis r3, fn_800A0638@ha
    lwz r30, 0x28(r30)
    addi r31, r3, fn_800A0638@l
    b lbl_800A0478
lbl_800A0464:
    mr r3, r30
    mr r4, r31
    li r5, 0x0
    bl HSD_JObjWalkTree
    lwz r30, 0x8(r30)
lbl_800A0478:
    cmplwi r30, 0x0
    bne lbl_800A0464
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800A0498() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    li r3, 0x0
    bl SetToonTObj
    lis r3, fn_800A0638@ha
    lwz r30, 0x28(r30)
    addi r31, r3, fn_800A0638@l
    b lbl_800A04DC
lbl_800A04C8:
    mr r3, r30
    mr r4, r31
    li r5, 0x0
    bl HSD_JObjWalkTree
    lwz r30, 0x8(r30)
lbl_800A04DC:
    cmplwi r30, 0x0
    bne lbl_800A04C8
    lwz r3, lbl_80276990(r13)
    bl SetToonTObj
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800A0504() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    cmpwi r31, 0x21
    blt lbl_800A0528
    li r31, 0x21
    b lbl_800A0534
lbl_800A0528:
    cmpwi r31, 0x1
    bge lbl_800A0534
    li r31, 0x1
lbl_800A0534:
    cmpwi r31, 0x15
    beq lbl_800A0540
    b lbl_800A0558
lbl_800A0540:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x88(r3)
    cmpwi r0, 0x0
    beq lbl_800A0558
    li r31, 0x12
lbl_800A0558:
    lis r3, lbl_80201CF0@ha
    lis r4, 0x1
    addi r3, r3, lbl_80201CF0@l
    addi r4, r4, 0x800
    bl fn_800710B0
    lwz r6, 0x4(r3)
    lis r3, lbl_8020DBE0@ha
    addi r5, r3, lbl_8020DBE0@l
    slwi r0, r31, 2
    lwz r4, 0xc(r6)
    add r3, r6, r0
    lfs f0, lbl_80279614(r2)
    li r0, 0x0
    sth r4, 0x4(r5)
    lwz r4, 0x10(r6)
    sth r4, 0x6(r5)
    lwz r3, 0x14(r3)
    stw r3, 0x0(r5)
    lwz r3, 0x4(r6)
    stw r3, 0x8(r5)
    stw r0, 0xc(r5)
    stfs f0, 0x10(r5)
    stfs f0, 0x14(r5)
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800A05C8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_80201CF0@ha
    lis r4, 0x1
    stw r0, 0x14(r1)
    addi r3, r3, lbl_80201CF0@l
    addi r4, r4, 0x800
    bl fn_800710B0
    lwz r5, 0x4(r3)
    lis r3, lbl_8020DBE0@ha
    addi r4, r3, lbl_8020DBE0@l
    lfs f0, lbl_80279614(r2)
    lwz r3, 0xc(r5)
    li r0, 0x0
    sth r3, 0x4(r4)
    lwz r3, 0x10(r5)
    sth r3, 0x6(r4)
    lwz r3, 0x18(r5)
    stw r3, 0x0(r4)
    lwz r3, 0x4(r5)
    stw r3, 0x8(r4)
    stw r0, 0xc(r4)
    stfs f0, 0x10(r4)
    stfs f0, 0x14(r4)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800A0638() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    bl HSD_JObjGetDObj
    mr r31, r3
    b lbl_800A0668
lbl_800A0654:
    cmplwi r31, 0x0
    beq lbl_800A0664
    lwz r3, 0x8(r31)
    bl HSD_MObjCompileTev
lbl_800A0664:
    lwz r31, 0x4(r31)
lbl_800A0668:
    cmplwi r31, 0x0
    bne lbl_800A0654
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800A0684() {
    nofralloc
    blr
}

asm void fn_800A0688() {
    nofralloc
    blr
}

asm void fn_800A068C() {
    nofralloc
    li r3, 0x0
    blr
}

asm void fn_800A0694() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_80224B58@ha
    stw r0, 0x14(r1)
    mulli r0, r3, 0xe
    addi r4, r4, lbl_80224B58@l
    stw r31, 0xc(r1)
    lis r3, 0x5555
    add r4, r4, r0
    lhz r0, 0x1398(r4)
    addi r5, r3, 0x5556
    li r3, 0x3b
    mulhw r4, r5, r0
    srwi r0, r4, 31
    add r4, r4, r0
    addi r31, r4, 0x1
    bl get_texture_by_id
    lwz r0, 0x0(r3)
    cmpw r0, r31
    bgt lbl_800A06E8
    mr r31, r0
lbl_800A06E8:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800A0700() {
    nofralloc
    li r3, 0x0
    blr
}

asm void call_zz_8006bc48_2() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8006BC48
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800A0728() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x6000
    li r4, 0xa
    stw r0, 0x14(r1)
    li r5, 0x80
    stw r31, 0xc(r1)
    bl fn_801D7D88
    lis r4, lbl_8020DC28@ha
    mr r31, r3
    addi r0, r4, lbl_8020DC28@l
    mr r3, r0
    bl HSD_LObjLoadDesc
    lbz r4, lbl_80277AC2(r13)
    mr r5, r3
    mr r3, r31
    bl fn_801D8E70
    lis r4, fn_8006BBF0@ha
    mr r3, r31
    addi r4, r4, fn_8006BBF0@l
    li r5, 0x0
    li r6, 0x80
    bl fn_801D8520
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800A0798() {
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

asm void fn_800A07C4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x0
    stw r0, 0x14(r1)
    bl fn_801D8E20
    cmplwi r3, 0x0
    beq lbl_800A07E4
    bl fn_801D7E68
lbl_800A07E4:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800A07F4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x0
    li r4, 0x0
    stw r0, 0x14(r1)
    li r5, 0x80
    stw r31, 0xc(r1)
    bl fn_801D7D88
    mr r31, r3
    bl fn_800A0F38
    lbz r4, lbl_80277AC3(r13)
    mr r5, r3
    mr r3, r31
    bl fn_801D8E70
    lis r4, fn_80064120@ha
    mr r3, r31
    addi r4, r4, fn_80064120@l
    li r5, 0x1e
    bl fn_801D86B8
    lis r4, 0xfe00
    li r0, 0x8
    addi r4, r4, 0x21
    lis r3, fn_800A08B8@ha
    stw r4, 0x24(r31)
    addi r4, r3, fn_800A08B8@l
    mr r3, r31
    li r5, 0x0
    stw r0, 0x20(r31)
    bl GObj_CreateProcWithCallback
    lis r3, lbl_80222BA8@ha
    li r4, 0x14
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    lfs f0, lbl_80279620(r2)
    mr r6, r3
    lis r3, fn_800A0798@ha
    li r0, 0x0
    stfs f0, 0x4(r6)
    addi r5, r3, fn_800A0798@l
    mr r3, r31
    li r4, 0x0
    stfs f0, 0x8(r6)
    stw r0, 0xc(r6)
    bl fn_801D8F38
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800A08B8() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stmw r26, 0x38(r1)
    lwz r29, 0x28(r3)
    lwz r28, 0x2c(r3)
    li r3, 0x0
    bl fn_8002E638
    mr r0, r3
    li r3, 0xb
    mr r26, r0
    bl fn_8002E638
    cmplwi r26, 0x0
    mr r30, r3
    li r27, 0xa
    beq lbl_800A0ED8
    lwz r3, 0xc(r28)
    lwz r0, 0x1c(r26)
    cmpw r3, r0
    beq lbl_800A09A4
    lfs f1, lbl_80279620(r2)
    lfs f0, lbl_80279624(r2)
    stfs f1, 0x4(r28)
    stfs f0, 0x8(r28)
    lwz r0, 0x1c(r26)
    cmplwi r0, 0x29
    bgt lbl_800A099C
    lis r3, jumptable_8020DC44@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020DC44@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lfs f0, lbl_80279628(r2)
    stfs f0, 0x10(r28)
    b lbl_800A09A4
    lfs f0, lbl_8027962C(r2)
    stfs f0, 0x10(r28)
    b lbl_800A09A4
    lfs f0, lbl_80279630(r2)
    stfs f0, 0x10(r28)
    b lbl_800A09A4
    lfs f0, lbl_80279634(r2)
    stfs f0, 0x10(r28)
    b lbl_800A09A4
    lfs f0, lbl_80279638(r2)
    stfs f0, 0x10(r28)
    b lbl_800A09A4
    lfs f0, lbl_8027963C(r2)
    stfs f0, 0x10(r28)
    b lbl_800A09A4
    lfs f0, lbl_80279640(r2)
    stfs f0, 0x10(r28)
    b lbl_800A09A4
    lfs f0, lbl_80279644(r2)
    stfs f0, 0x10(r28)
    b lbl_800A09A4
lbl_800A099C:
    lfs f0, lbl_80279648(r2)
    stfs f0, 0x10(r28)
lbl_800A09A4:
    lwz r0, 0x1c(r26)
    cmpwi r0, 0x24
    beq lbl_800A09C0
    bge lbl_800A09CC
    cmpwi r0, 0x6
    beq lbl_800A09C0
    b lbl_800A09CC
lbl_800A09C0:
    lfs f0, lbl_8027964C(r2)
    li r27, 0x3
    stfs f0, 0x8(r28)
lbl_800A09CC:
    lwz r3, 0x110(r26)
    cmplwi r3, 0x0
    beq lbl_800A0EE0
    lwz r0, 0x148(r26)
    rlwinm. r0, r0, 0, 3, 3
    beq lbl_800A0CEC
    lwz r0, 0x1c(r26)
    stw r0, 0xc(r28)
    lwz r3, 0x110(r26)
    bl fn_800654B4
    stw r3, 0x1b0(r26)
    mr r3, r26
    lwz r4, 0x1b0(r26)
    bl fn_80041FF8
    lis r4, lbl_80222EB0@ha
    stw r3, 0x1ac(r26)
    addi r31, r4, lbl_80222EB0@l
    lwz r0, 0x24(r31)
    rlwinm. r0, r0, 0, 9, 9
    bne lbl_800A0A28
    lwz r0, 0x64(r31)
    rlwinm. r0, r0, 0, 9, 9
    beq lbl_800A0AD0
lbl_800A0A28:
    lfs f1, 0x4(r28)
    lis r0, 0x4330
    lfs f0, lbl_80279650(r2)
    stw r0, 0x20(r1)
    fadds f0, f1, f0
    lfd f1, lbl_80279678(r2)
    stfs f0, 0x4(r28)
    lwz r3, 0x1ac(r26)
    lwz r0, 0x1b0(r26)
    lfs f2, 0x4(r28)
    subf r0, r3, r0
    lwz r3, 0x110(r26)
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    fsubs f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r4, 0x2c(r1)
    bl fn_8006593C
    cmplwi r30, 0x0
    beq lbl_800A0AD0
    lwz r3, 0x110(r30)
    cmplwi r3, 0x0
    beq lbl_800A0AD0
    lwz r5, 0x1ac(r30)
    lis r0, 0x4330
    lwz r4, 0x1b0(r30)
    stw r0, 0x28(r1)
    subf r0, r5, r4
    lfd f1, lbl_80279678(r2)
    xoris r0, r0, 0x8000
    lfs f2, 0x4(r28)
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f1
    fsubs f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r4, 0x24(r1)
    bl fn_8006593C
lbl_800A0AD0:
    lwz r0, 0x24(r31)
    rlwinm. r0, r0, 0, 8, 8
    bne lbl_800A0AF0
    lis r3, lbl_80222EB0@ha
    addi r3, r3, lbl_80222EB0@l
    lwz r0, 0x64(r3)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_800A0B98
lbl_800A0AF0:
    lfs f1, 0x4(r28)
    lis r0, 0x4330
    lfs f0, lbl_80279650(r2)
    stw r0, 0x28(r1)
    fsubs f0, f1, f0
    lfd f1, lbl_80279678(r2)
    stfs f0, 0x4(r28)
    lwz r3, 0x1ac(r26)
    lwz r0, 0x1b0(r26)
    lfs f2, 0x4(r28)
    subf r0, r3, r0
    lwz r3, 0x110(r26)
    xoris r0, r0, 0x8000
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f1
    fsubs f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r4, 0x24(r1)
    bl fn_8006593C
    cmplwi r30, 0x0
    beq lbl_800A0B98
    lwz r3, 0x110(r30)
    cmplwi r3, 0x0
    beq lbl_800A0B98
    lwz r5, 0x1ac(r30)
    lis r0, 0x4330
    lwz r4, 0x1b0(r30)
    stw r0, 0x28(r1)
    subf r0, r5, r4
    lfd f1, lbl_80279678(r2)
    xoris r0, r0, 0x8000
    lfs f2, 0x4(r28)
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f1
    fsubs f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r4, 0x24(r1)
    bl fn_8006593C
lbl_800A0B98:
    lfs f0, 0x19c(r26)
    lfs f1, lbl_80279660(r2)
    stfs f0, 0x10(r1)
    lfd f2, lbl_80279658(r2)
    lfs f3, 0x1a0(r26)
    lfs f0, lbl_80279620(r2)
    stfs f3, 0x14(r1)
    lfs f3, 0x1a4(r26)
    stfs f3, 0x18(r1)
    lfs f3, 0x8(r28)
    fdivs f1, f3, f1
    stfs f3, 0x18(r1)
    fsub f1, f2, f1
    frsp f1, f1
    stfs f1, 0x10(r1)
    lfs f4, 0x10(r28)
    fcmpo cr0, f4, f0
    ble lbl_800A0C10
    xoris r3, r27, 0x8000
    lis r0, 0x4330
    stw r3, 0x2c(r1)
    lfd f1, lbl_80279678(r2)
    stw r0, 0x28(r1)
    lfs f2, 0x174(r26)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f1
    fsubs f0, f3, f0
    fdivs f0, f0, f4
    fsubs f0, f2, f0
    stfs f0, 0x14(r1)
lbl_800A0C10:
    lwz r3, 0x110(r26)
    addi r4, r1, 0x10
    bl fn_800655C4
    lwz r0, 0x0(r26)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_800A0E28
    cmplwi r30, 0x0
    beq lbl_800A0E28
    lwz r0, 0x110(r30)
    cmplwi r0, 0x0
    beq lbl_800A0E28
    lwz r3, 0x148(r30)
    rlwinm. r0, r3, 0, 1, 1
    beq lbl_800A0C78
    lwz r3, lbl_8027703C(r13)
    lfs f3, lbl_80279624(r2)
    lfs f0, 0x0(r3)
    lfs f1, 0x10(r1)
    fneg f2, f0
    lfs f0, 0x18(r1)
    fmadds f1, f3, f2, f1
    stfs f1, 0x10(r1)
    lfs f1, 0x4000(r3)
    fmadds f0, f3, f1, f0
    stfs f0, 0x18(r1)
    b lbl_800A0CDC
lbl_800A0C78:
    rlwinm. r0, r3, 0, 2, 2
    bne lbl_800A0CDC
    lfs f0, 0x4(r28)
    lwz r4, lbl_8027703C(r13)
    fctiwz f2, f0
    lfs f3, lbl_80279624(r2)
    lfs f1, 0x10(r1)
    lfs f0, 0x18(r1)
    stfd f2, 0x28(r1)
    lwz r3, 0x2c(r1)
    stfd f2, 0x20(r1)
    addi r0, r3, 0x2
    rlwinm r0, r0, 0, 16, 29
    lwz r3, 0x24(r1)
    lfsx f2, r4, r0
    addi r0, r3, 0x2
    fneg f2, f2
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    rlwinm r0, r0, 2, 16, 29
    fmadds f1, f3, f2, f1
    stfs f1, 0x10(r1)
    lfsx f1, r4, r0
    fmadds f0, f3, f1, f0
    stfs f0, 0x18(r1)
lbl_800A0CDC:
    lwz r3, 0x110(r30)
    addi r4, r1, 0x10
    bl fn_800655C4
    b lbl_800A0E28
lbl_800A0CEC:
    addi r4, r1, 0x10
    bl movement_set_chr
    lis r4, 0x2e8c
    lis r3, 0x4330
    subi r4, r4, 0x5d17
    xoris r0, r27, 0x8000
    mulhw r5, r4, r27
    stw r3, 0x28(r1)
    lfd f2, lbl_80279678(r2)
    addi r4, r1, 0x10
    lfd f3, lbl_80279658(r2)
    stw r0, 0x24(r1)
    srawi r0, r5, 2
    stw r3, 0x20(r1)
    srwi r3, r0, 31
    add r0, r0, r3
    lfd f0, 0x20(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x2c(r1)
    fsubs f0, f0, f2
    lfd f1, 0x28(r1)
    stfs f0, 0x18(r1)
    fsub f0, f1, f2
    fsub f0, f3, f0
    frsp f0, f0
    stfs f0, 0x10(r1)
    lwz r3, 0x110(r26)
    bl fn_800655C4
    lwz r0, 0x0(r26)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_800A0E28
    cmplwi r30, 0x0
    beq lbl_800A0E28
    lwz r0, 0x110(r30)
    cmplwi r0, 0x0
    beq lbl_800A0E28
    lwz r3, 0x148(r30)
    rlwinm. r0, r3, 0, 1, 1
    beq lbl_800A0DB8
    lwz r3, lbl_8027703C(r13)
    lfs f3, lbl_80279624(r2)
    lfs f0, 0x0(r3)
    lfs f1, 0x10(r1)
    fneg f2, f0
    lfs f0, 0x18(r1)
    fmadds f1, f3, f2, f1
    stfs f1, 0x10(r1)
    lfs f1, 0x4000(r3)
    fmadds f0, f3, f1, f0
    stfs f0, 0x18(r1)
    b lbl_800A0E1C
lbl_800A0DB8:
    rlwinm. r0, r3, 0, 2, 2
    bne lbl_800A0E1C
    lfs f0, 0x4(r28)
    lwz r4, lbl_8027703C(r13)
    fctiwz f2, f0
    lfs f3, lbl_80279624(r2)
    lfs f1, 0x10(r1)
    lfs f0, 0x18(r1)
    stfd f2, 0x28(r1)
    lwz r3, 0x2c(r1)
    stfd f2, 0x20(r1)
    addi r0, r3, 0x2
    rlwinm r0, r0, 0, 16, 29
    lwz r3, 0x24(r1)
    lfsx f2, r4, r0
    addi r0, r3, 0x2
    fneg f2, f2
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    rlwinm r0, r0, 2, 16, 29
    fmadds f1, f3, f2, f1
    stfs f1, 0x10(r1)
    lfsx f1, r4, r0
    fmadds f0, f3, f1, f0
    stfs f0, 0x18(r1)
lbl_800A0E1C:
    lwz r3, 0x110(r30)
    addi r4, r1, 0x10
    bl fn_800655C4
lbl_800A0E28:
    xoris r3, r27, 0x8000
    lis r0, 0x4330
    stw r3, 0x2c(r1)
    lwz r3, lbl_80279618(r2)
    stw r0, 0x28(r1)
    lwz r0, lbl_8027961C(r2)
    lfd f1, lbl_80279678(r2)
    lfd f0, 0x28(r1)
    stw r3, 0x8(r1)
    fsubs f3, f0, f1
    lfs f0, lbl_80279660(r2)
    stw r0, 0xc(r1)
    lfd f1, lbl_80279658(r2)
    lfs f4, 0x8(r28)
    lfs f2, 0x10(r28)
    fsubs f3, f4, f3
    lfs f5, lbl_80279664(r2)
    fdivs f0, f4, f0
    stfs f4, 0x18(r1)
    fdivs f2, f3, f2
    fsubs f2, f5, f2
    fsub f0, f1, f0
    fcmpo cr0, f2, f5
    stfs f2, 0x14(r1)
    frsp f0, f0
    stfs f0, 0x10(r1)
    ble lbl_800A0E98
    stfs f5, 0x14(r1)
lbl_800A0E98:
    lfs f2, 0x14(r1)
    addi r4, r1, 0x10
    lfd f0, lbl_80279658(r2)
    addi r5, r1, 0x8
    lfs f1, lbl_80279668(r2)
    li r3, 0x63
    fsub f0, f2, f0
    li r6, -0x1
    li r7, 0x82
    lis r8, 0x6
    li r9, 0x0
    li r10, 0x214
    frsp f0, f0
    stfs f0, 0x14(r1)
    bl fn_8007ECD8
    b lbl_800A0EE0
lbl_800A0ED8:
    li r0, 0x0
    stw r0, 0xc(r28)
lbl_800A0EE0:
    lfs f2, lbl_8027966C(r2)
    mr r3, r29
    lfs f1, lbl_80279620(r2)
    addi r4, r1, 0x10
    lfs f0, lbl_80279670(r2)
    stfs f2, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    bl HSD_CObjSetEyePosition
    mr r3, r29
    addi r4, r1, 0x10
    bl HSD_CObjGetInterest
    lfs f0, lbl_80279620(r2)
    mr r3, r29
    addi r4, r1, 0x10
    stfs f0, 0x14(r1)
    bl HSD_CObjSetInterest
    lmw r26, 0x38(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800A0F38() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    bl HSD_CObjAlloc
    li r4, 0x0
    mr r31, r3
    bl HSD_CObjSetFlags
    mr r3, r31
    li r4, 0x1
    bl HSD_CObjSetProjectionType
    mr r3, r31
    addi r4, r1, 0x1c
    bl HSD_CObjGetViewportf
    mr r3, r31
    addi r4, r1, 0x8
    bl HSD_CObjGetScissor
    lfs f1, lbl_80279620(r2)
    mr r3, r31
    lfs f2, lbl_80279680(r2)
    fmr f3, f1
    lfs f4, lbl_80279684(r2)
    bl HSD_CObjSetViewportfx4
    mr r3, r31
    li r4, 0x0
    li r5, 0x280
    li r6, 0x0
    li r7, 0x1e0
    bl HSD_CObjSetScissorx4
    lfs f1, lbl_80279620(r2)
    mr r3, r31
    lfs f0, lbl_80279670(r2)
    addi r4, r1, 0x10
    stfs f1, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    bl HSD_CObjSetEyePosition
    lfs f0, lbl_80279620(r2)
    mr r3, r31
    addi r4, r1, 0x10
    stfs f0, 0x10(r1)
    stfs f0, 0x14(r1)
    stfs f0, 0x18(r1)
    bl HSD_CObjSetInterest
    lfs f1, lbl_80279620(r2)
    mr r3, r31
    bl HSD_CObjSetRoll
    lfs f1, lbl_80279688(r2)
    mr r3, r31
    bl HSD_CObjSetNear
    lfs f1, lbl_8027968C(r2)
    mr r3, r31
    bl HSD_CObjSetFar
    lfs f1, lbl_80279620(r2)
    mr r3, r31
    lfs f2, lbl_80279684(r2)
    fmr f3, f1
    lfs f4, lbl_80279680(r2)
    bl HSD_CObjSetOrtho
    lfs f1, lbl_80279690(r2)
    mr r3, r31
    lfs f2, lbl_80279694(r2)
    bl HSD_CObjSetPerspective
    lwz r0, 0x44(r1)
    mr r3, r31
    lwz r31, 0x3c(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_800A104C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    beq lbl_800A1088
    clrlwi. r0, r4, 31
    beq lbl_800A1080
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x0(r31)
    b lbl_800A1144
lbl_800A1080:
    li r3, 0x0
    b lbl_800A1144
lbl_800A1088:
    lwz r0, 0x0(r31)
    cmpwi r0, 0xf0
    beq lbl_800A1104
    bge lbl_800A10B0
    cmpwi r0, 0x1
    beq lbl_800A1140
    bge lbl_800A1140
    cmpwi r0, 0x0
    bge lbl_800A10BC
    b lbl_800A1140
lbl_800A10B0:
    cmpwi r0, 0xf2
    bge lbl_800A1140
    b lbl_800A1110
lbl_800A10BC:
    lis r3, lbl_80222BA8@ha
    li r4, 0x170
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    lis r5, lbl_802261D8@ha
    li r4, 0x0
    addi r6, r5, lbl_802261D8@l
    li r5, 0x170
    stw r3, 0x221c(r6)
    bl memset
    li r0, 0x1
    li r3, 0x4
    stw r0, 0x0(r31)
    li r4, 0x0
    bl fn_800A0504
    bl fn_800A0728
    bl fn_800A07F4
    b lbl_800A1140
lbl_800A1104:
    li r0, 0xf1
    stw r0, 0x0(r31)
    b lbl_800A1140
lbl_800A1110:
    li r0, -0x1
    lis r3, lbl_802261D8@ha
    stw r0, 0x0(r31)
    addi r4, r3, lbl_802261D8@l
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x221c(r4)
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    bl call_zz_8006bc48_2
    bl fn_800A07C4
    mr r3, r31
    bl TskFree
lbl_800A1140:
    li r3, 0x0
lbl_800A1144:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void seq_init_options_() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r3, 0x2
    lis r4, lbl_80201D00@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r4, lbl_80201D00@l
    beq lbl_800A11C4
    bge lbl_800A118C
    cmpwi r3, 0x0
    beq lbl_800A119C
    bge lbl_800A11B0
    b lbl_800A1234
lbl_800A118C:
    cmpwi r3, 0x4
    beq lbl_800A1224
    bge lbl_800A1234
    b lbl_800A1210
lbl_800A119C:
    addi r3, r31, 0x0
    li r4, 0x3
    li r5, 0x0
    bl seq_init
    b lbl_800A1234
lbl_800A11B0:
    addi r3, r31, 0x10
    li r4, 0x3
    li r5, 0x0
    bl seq_init
    b lbl_800A1234
lbl_800A11C4:
    lis r4, fn_800A104C@ha
    li r3, 0x6
    addi r4, r4, fn_800A104C@l
    li r5, 0x4
    bl TskSetPrevMalloc
    cmplwi r3, 0x0
    stw r3, lbl_802771C0(r13)
    beq lbl_800A11FC
    li r4, 0x0
    li r5, 0x4
    bl memset
    lwz r3, lbl_802771C0(r13)
    li r0, 0x0
    stw r0, 0x0(r3)
lbl_800A11FC:
    addi r3, r31, 0x20
    li r4, 0x3
    li r5, 0x0
    bl seq_init
    b lbl_800A1234
lbl_800A1210:
    addi r3, r31, 0x30
    li r4, 0x3
    li r5, 0x0
    bl seq_init
    b lbl_800A1234
lbl_800A1224:
    addi r3, r31, 0x3c
    li r4, 0x3
    li r5, 0x0
    bl seq_init
lbl_800A1234:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (01/10/26 08:21) — T5.46: C del port, escrito desde el asm. Textura 2D de una celda de TCG (fn_8009F5F0, por el
 * búfer de órdenes de texto), la tarea de la escena (GameCfg.sceneWork + CObj 2D de 640 × 480), color y transparencia
 * de los materiales de los DObj de un modelo (fn_8009FC68…fn_800A0370), sombreado toon de los GObj de modelo
 * (fn_800A0434/0498), fondo de pantalla (fn_800A0504/05C8), las triviales del grupo 0x40 de la VM y el GObj de luces y
 * de cámara de los menús. */
#include "game/game.h"
#include "game/gobj.h"
#include "game/slib.h"
#include "game/tsk.h"
#include "game/tcgseq.h"
#include "sysdolphin/jobj.h"
#include "sysdolphin/mobj.h"
#include "guest/ppcfp.h"

#define U8AT(p, o)  (((gu8*)((u8*)(p) + (o)))->v)
#define S16AT(p, o) (((gs16*)((u8*)(p) + (o)))->v)
#define U32AT(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define S32AT(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define F32AT(p, o) (((gf32*)((u8*)(p) + (o)))->v)

extern u8 lbl_80277AC2;           /* tipo de objeto de GObj para LObj */
extern u8 lbl_80277AC3;           /* tipo de objeto de GObj para CObj */
extern GPTR(void) lbl_80276990;   /* imagen del sombreado toon (SetToonTObj) */
extern char lbl_80201CF0[];       /* "cmn/…" (.dat del fondo de pantalla) */
extern u8 lbl_8020DBE0[0x18];     /* fondo de pantalla: +0 imagen, +4/+6 ancho/alto (s16), +8, +0xC, +0x10/+0x14 */
extern u8 lbl_8020DC28[];         /* descriptor de las luces de los menús (LObj) */
extern const gf32 lbl_802794F0;   /* 182.04445 (65536 / 360) */
extern const gf32 lbl_802795B0;   /* -1.0 */
extern const gf32 lbl_802795DC;   /* 720.0 */
extern const gf32 lbl_802795E0;   /* -720.0 */
extern const gf32 lbl_802795E8;   /* 0.0 */
extern const gf32 lbl_802795EC;   /* 640.0 */
extern const gf32 lbl_802795F0;   /* 480.0 */
extern const gf32 lbl_802795F4;   /* 15.0 */
extern const gf32 lbl_802795F8;   /* 30.0 */
extern const gf32 lbl_802795FC;   /* 0.1 */
extern const gf32 lbl_80279600;   /* 32768.0 */
extern const gf32 lbl_80279604;   /* 25.0 */
extern const gf32 lbl_80279608;   /* 1.27 */
extern const gf32 lbl_80279610;   /* 1.0 */
extern const gf32 lbl_80279614;   /* 0.0 */
extern const gf32 lbl_80279620;   /* 0.0 */
extern const gf32 lbl_80279670;   /* 64.0 */
extern const gf32 lbl_80279680;   /* 640.0 */
extern const gf32 lbl_80279684;   /* 480.0 */
extern const gf32 lbl_80279688;   /* 0.1 */
extern const gf32 lbl_8027968C;   /* 32768.0 */
extern const gf32 lbl_80279690;   /* 25.0 */
extern const gf32 lbl_80279694;   /* 1.27 */
extern char lbl_80201D00[];       /* scripts de opciones: "maki/m_sndplr" +0, "maki/m_nsiki" +0x10, "maki/m_nfile"
                                   * +0x20, "maki/m_gal" +0x30, "maki/m_viewe…" +0x3C */
extern GPTR(gs32) lbl_802771C0;   /* tarea de fn_800A104C */

/* texturas y búfer de órdenes de texto 2D (texture.c, code_8007f7e0.c; firmas deducidas del asm: fn_80082FC4 guarda
 * el byte de r3; fn_800824EC trunca r3 a u16, r4/r5/r8/r9 a s16 y guarda r6 en 2 B y r7 en 4 B) */
void* get_texture_by_id(u16 id);
void fn_80082FC4(u8 f);
void fn_800824EC(u16 tex, s16 x, s16 y, s32 rot, u32 rgba, s16 w, s16 h, u32 uv);
/* escena, luces y GObj (model1.c, scene_draw.c, model_pos.c, gobj*.c, cobj.c, lobj.c, mobj3.c, jobj*.c) */
s32 fn_800641A4(void);
s32 fn_80066F6C(void);
s32 fn_8006BC48(void);
void fn_8006BF90(void);
void fn_800651A4(u8* rgb);        /* copia los 3 B del color de lbl_802770B8 */
void fn_80064120(void* gobj, int pass);
void fn_8006BBF0(void* gobj, int pass);
void* HSD_CObjAlloc(void);
void HSD_CObjSetFlags(void* cobj, u32 f);
void HSD_CObjSetProjectionType(void* cobj, s32 t);
void HSD_CObjGetViewportf(void* cobj, void* v);
void HSD_CObjGetScissor(void* cobj, void* v);
void HSD_CObjSetViewportfx4(void* cobj, f32 l, f32 r, f32 t, f32 b);
void HSD_CObjSetScissorx4(void* cobj, u16 a, u16 b, u16 c, u16 d);
void HSD_CObjSetEyePosition(void* cobj, void* v);
void HSD_CObjSetInterest(void* cobj, void* v);
void HSD_CObjSetRoll(void* cobj, f32 x);
void HSD_CObjSetNear(void* cobj, f32 x);
void HSD_CObjSetFar(void* cobj, f32 x);
void HSD_CObjSetOrtho(void* cobj, f32 t, f32 b, f32 l, f32 r);
void HSD_CObjSetPerspective(void* cobj, f32 fov, f32 aspect);
HSD_GObj* fn_801D8E20(u16 classifier);
void fn_801D8E70(HSD_GObj* gobj, u8 kind, void* obj);
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
void fn_801D86B8(HSD_GObj* gobj, void* cb, u8 priority);
void fn_801D8F38(HSD_GObj* gobj, u8 kind, void* remove, void* data);
void* HSD_LObjLoadDesc(void* desc);
void SetToonTObj(void* imagedesc);
void HSD_JObjWalkTree(HSD_JObj* jobj, void* cb, void* arg);
HSD_DObj* HSD_JObjGetDObj(HSD_JObj* jobj);
void* fn_800710B0(char* path, u32 flags);
int DeleteAllObj(u32 with, u32 without);
void* memset(void* p, int c, GSIZE n);

/* de este fichero (mismas firmas que en seq5.c, seq6.c, seq7.c, seq12.c, tcg_type.c, chr_form.c y stg_obj.c) */
void fn_8009F5F0(void* c, f32 sx, f32 sy, f32 rot);
void call_zz_8006bc48_1(void);
void fn_8009F8E0(void* data);
void call_zz_800641a4_(void);
void fn_8009F92C(void);
void* fn_8009F9E0(void);
void fn_8009FAFC(HSD_GObj* gobj);
s32 fn_8009FB00(gs32* t, u32 msg);
void fn_8009FBD4(void);
s32 fn_8009FC68(void* m, u8 r, u8 g, u8 b, f32 k);
void fn_8009FD8C(void* model, void* v);
void fn_8009FF68(void* model, int x);
s32 fn_800A0198(void* m, void* slot, f32 x);
s32 fn_800A02A8(void* m, void* slot, f32 x);
s32 fn_800A0370(void* m, void* slot, f32 x);
void fn_800A0410(void);
void fn_800A0434(void* model);
void fn_800A0498(void* model);
void fn_800A0504(s32 a, s32 b);
void fn_800A05C8(void);
void fn_800A0638(HSD_JObj* jobj, void* arg, u32 type);
void fn_800A0684(s32 a, s32 b);
void fn_800A0688(s32 a);
s32 fn_800A068C(s32 a);
s32 fn_800A0694(s32 i);
s32 fn_800A0700(s32 a);
void call_zz_8006bc48_2(void);
void fn_800A0728(void);
void fn_800A0798(void* data);
void fn_800A07C4(void);
void fn_800A07F4(void);
void fn_800A08B8(HSD_GObj* gobj);  /* proceso de la cámara de los menús (sin C del port) */
void* fn_800A0F38(void);
s32 fn_800A104C(gs32* t, u32 msg);
void seq_init_options_(int x);

/* textura de una celda de TCG (unk4 = id de textura << 24 | imagen << 16 | uv) por el búfer de órdenes de texto: tamaño
 * de la imagen (s16 de +0xC/+0x10) escalado por sx/sy según la simetría unk10 (con sx == sy, 1/2/3 invierten x/y/ambos y
 * los dos ejes van por sx; si no, 0: (sx, sy), 2: (sx, -sy), 1 y 3: (-sx, -sy)), giro llevado a [-720, 720], mezcla
 * (bits 8-9 de unkC; el 0x8000 del bit 10 se pierde al pasar el u8) y color unkC0. Con unk4 = -1, nada */
void fn_8009F5F0(void* p, f32 sx, f32 sy, f32 rot) {
    TcgCell* c = (TcgCell*)p;
    s32 v = c->unk4;
    u32 tex;
    u32 img;
    u32 lo;
    u32 fl = 0;
    u32 m;
    u8* im;
    f32 w;
    f32 h;

    if (v == -1) {
        return;
    }
    tex = (u32)v >> 24;
    img = ((u32)v >> 16) & 0xFF;
    lo = (u32)v & 0xFFFF;
    im = DP(u8, ((gu32*)get_texture_by_id((u16)tex))[img + 1].v);
    w = (f32)(s16)U32AT(im, 0xC);
    h = (f32)(s16)U32AT(im, 0x10);
    if (sx == sy) {
        switch (c->unk10) {
        case 1:
            w = w * lbl_802795B0.v;
            break;
        case 2:
            h = h * lbl_802795B0.v;
            break;
        case 3:
            w = w * lbl_802795B0.v;
            h = h * lbl_802795B0.v;
            break;
        }
        w = w * sx;
        h = h * sx;
    } else {
        switch (c->unk10) {
        case 0:
            w = w * sx;
            h = h * sy;
            break;
        case 1:
            w = w * -sx;
            h = h * -sy;
            break;
        case 2:
            w = w * sx;
            h = h * -sy;
            break;
        case 3:
            w = w * -sx;
            h = h * -sy;
            break;
        }
    }
    while (rot < lbl_802795E0.v) {
        rot = rot + lbl_802795DC.v;
    }
    while (rot > lbl_802795DC.v) {
        rot = rot - lbl_802795DC.v;
    }
    m = (u32)c->unkC;
    if (m & 0x400) {
        fl |= 0x8000;
    }
    switch (m & 0x300) {
    case 0x100:
        fn_80082FC4((u8)(fl | 0x26));
        break;
    case 0x200:
        fn_80082FC4((u8)(fl | 0x46));
        break;
    case 0x300:
        fn_80082FC4((u8)(fl | 0x36));
        break;
    default:
        fn_80082FC4((u8)fl);
        break;
    }
    fn_800824EC((u16)tex, (s16)PPC_FCTIWZ(c->unk3C), (s16)PPC_FCTIWZ(c->unk40), PPC_FCTIWZ(lbl_802794F0.v * rot),
                (u32)c->unkC0, (s16)PPC_FCTIWZ(w), (s16)PPC_FCTIWZ(h),
                ((lo & 0xFF) << 8) | (img << 16) | ((u32)c->unkC & 0xFF));
    fn_80082FC4(0);
}

/* RKO (01/10/26 08:21) — T5.46: borrar los GObj de luces (fn_8006BC48) */
void call_zz_8006bc48_1(void) {
    fn_8006BC48();
}

/* RKO (01/10/26 08:21) — T5.46: liberación de los datos (4 B) del GObj de la cámara de la escena */
void fn_8009F8E0(void* data) {
    SLIB_M_Free(GADDR(lbl_80222BA8), data);
}

/* RKO (01/10/26 08:21) — T5.46: fn_800641A4 */
void call_zz_800641a4_(void) {
    fn_800641A4();
}

/* RKO (01/10/26 08:21) — T5.46: GObj de la cámara de la escena (clase 0): CObj de fn_8009F9E0, dibujo por fn_80064120
 * con prioridad 0x1E, gx_links 0x0080010802008021, proceso vacío y datos de 4 B sin inicializar */
void fn_8009F92C(void) {
    HSD_GObj* g = fn_801D7D88(0, 0, 0x80);
    void* cobj = fn_8009F9E0();
    void* d;

    fn_801D8E70(g, lbl_80277AC3, cobj);
    fn_801D86B8(g, GFNP(fn_80064120), 0x1E);
    g->gxlink_prios = ((u64)0x00800108 << 32) | 0x02008021; /* el original: 0x24 y luego 0x20 */
    GObj_CreateProcWithCallback(g, GFNP(fn_8009FAFC), 0);
    d = F_LoadMalloc(lbl_80222BA8, 4);
    fn_801D8F38(g, 0, GFNP(fn_8009F8E0), d);
}

/* RKO (01/10/26 08:21) — T5.46: CObj de la escena: viewport, scissor y ortográfica de 640 × 480, ojo en (0, 15, 30)
 * mirando a (0, 15, 0), cerca 0,1, lejos 32768 y perspectiva de 25° (1,27) */
void* fn_8009F9E0(void) {
    void* c = HSD_CObjAlloc();
    u8 sc[8];                  /* sp+0x08 */
    gf32 v[3];                 /* sp+0x10 */
    u8 vp[0x10];               /* sp+0x1C */

    HSD_CObjSetFlags(c, 0);
    HSD_CObjSetProjectionType(c, 1);
    HSD_CObjGetViewportf(c, vp);
    HSD_CObjGetScissor(c, sc);
    HSD_CObjSetViewportfx4(c, lbl_802795E8.v, lbl_802795EC.v, lbl_802795E8.v, lbl_802795F0.v);
    HSD_CObjSetScissorx4(c, 0, 0x280, 0, 0x1E0);
    v[0].v = lbl_802795E8.v;
    v[1].v = lbl_802795F4.v;
    v[2].v = lbl_802795F8.v;
    HSD_CObjSetEyePosition(c, (void*)v);
    v[0].v = lbl_802795E8.v;
    v[1].v = lbl_802795F4.v;
    v[2].v = lbl_802795E8.v;
    HSD_CObjSetInterest(c, (void*)v);
    HSD_CObjSetRoll(c, lbl_802795E8.v);
    HSD_CObjSetNear(c, lbl_802795FC.v);
    HSD_CObjSetFar(c, lbl_80279600.v);
    HSD_CObjSetOrtho(c, lbl_802795E8.v, lbl_802795F0.v, lbl_802795E8.v, lbl_802795EC.v);
    HSD_CObjSetPerspective(c, lbl_80279604.v, lbl_80279608.v);
    return c;
}

/* RKO (01/10/26 08:21) — T5.46: proceso del GObj de la cámara de la escena: nada */
void fn_8009FAFC(HSD_GObj* gobj) {
    (void)gobj;
}

/* RKO (01/10/26 08:21) — T5.46: tarea de la escena, datos = {estado, sceneWork}. Mensaje con el bit 0: estado 0xF0
 * (devuelve 1). Estado 0: crea la cámara (fn_8009F92C) y pasa a 1. 0xF0 → 0xF1 y, en los dos, libera sceneWork, borra
 * la escena (fn_800641A4, fn_80066F6C), las luces, fn_8006BF90 y los objetos con el bit 0 (salvo 0x30000) y se libera */
s32 fn_8009FB00(gs32* t, u32 msg) {
    s32 st;

    if (msg != 0) {
        if (msg & 1) {
            t[0].v = 0xF0;
            return 1;
        }
        return 0;
    }
    st = t[0].v;
    if (st == 0xF0) {
        t[0].v = 0xF1;
    } else if (st != 0xF1) {
        if (st == 0) {
            fn_8009F92C();
            t[0].v = 1;
        }
        return 0;
    }
    SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, t[1].v));
    call_zz_800641a4_();
    fn_80066F6C();
    call_zz_8006bc48_1();
    fn_8006BF90();
    DeleteAllObj(1, 0x30000);
    TskFree((void*)t);
    return 0;
}

/* RKO (01/10/26 08:21) — T5.46: GameCfg.sceneWork (0x170 B a 0) y la tarea fn_8009FB00 (prioridad 0xF, 8 B: estado 0 y
 * sceneWork), que se ejecuta ya una vez */
void fn_8009FBD4(void) {
    gu32* t;
    void* w = F_LoadMalloc(lbl_80222BA8, 0x170);

    DP_SET(lbl_802261D8.sceneWork, w);
    memset(w, 0, 0x170);
    t = (gu32*)TskSetPrevMalloc(0xF, GFNP(fn_8009FB00), 8);
    if (t != NULL) {
        memset(t, 0, 8);
        t[0].v = 0;
        t[1].v = lbl_802261D8.sceneWork;
        TskExecFunc((void*)t);
    }
}

/* RKO (01/10/26 08:21) — T5.46: color difuso (r, g, b, 0) y alfa = brillo · k en los materiales de todos los DObj del
 * modelo de m->+0x3C (+0xB0); quita el bit 0x40000 de m+0 y marca 0x40000000 en el modo de dibujo de cada MObj. El
 * color de fn_800651A4 no se usa. Devuelve 0 */
s32 fn_8009FC68(void* m, u8 r, u8 g, u8 b, f32 k) {
    u8* p;
    HSD_DObj* d;
    HSD_MObj* mo;
    HSD_Material* mat;
    u8 rgb[8];                 /* sp+0x08 */

    if (m == NULL) {
        return 0;
    }
    p = DP(u8, U32AT(m, 0x3C));
    if (p == NULL) {
        return 0;
    }
    d = DP(HSD_DObj, U32AT(p, 0xB0));
    if (d == NULL) {
        return 0;
    }
    U32AT(m, 0x0) &= ~0x40000u;
    fn_800651A4(rgb);
    while (d != NULL) {
        mo = DP(HSD_MObj, d->mobj);
        if (mo == NULL || (mat = DP(HSD_Material, mo->mat)) == NULL) {
            d = DP(HSD_DObj, d->next);
            continue;
        }
        mo->rendermode |= 0x40000000;
        U8AT(mat, 4) = r;
        U8AT(mat, 5) = g;
        U8AT(mat, 6) = b;
        U8AT(mat, 7) = 0;
        mat->alpha = mat->shininess * k;
        d = DP(HSD_DObj, d->next);
    }
    return 0;
}

/* DObj del modelo de personaje que fn_8009FD8C y fn_8009FF68 no tocan (+0x164… del bloque de m->+0x3C) */
static int fn_8009a044_skip(u8* p, HSD_DObj* d) {
    static const u16 offs[15] = {0x164, 0x218, 0x920, 0xBF0, 0x1028, 0x1244, 0x13AC, 0x194C,
                                 0x1AB4, 0x1C1C, 0x1D84, 0x275C, 0x28C4, 0x2A2C, 0x2B94};
    u32 a = GA_RAW(d);
    int i;

    for (i = 0; i < 15; i++) {
        if (a == U32AT(p, offs[i])) {
            return 1;
        }
    }
    return 0;
}

/* RKO (01/10/26 08:21) — T5.46: color difuso v[0..3] en los materiales de los DObj del modelo de m->+0x3C (+0xB0),
 * salvo los 15 DObj apuntados desde +0x164… de ese mismo bloque (releído en cada vuelta). Devuelve 0 (no se lee) */
void fn_8009FD8C(void* model, void* v) {
    u8* m = (u8*)model;
    u8* c = (u8*)v;
    u8* p;
    HSD_DObj* d;
    HSD_MObj* mo;
    HSD_Material* mat;

    if (m == NULL) {
        return;
    }
    p = DP(u8, U32AT(m, 0x3C));
    if (p == NULL) {
        return;
    }
    d = DP(HSD_DObj, U32AT(p, 0xB0));
    while (d != NULL) {
        mo = DP(HSD_MObj, d->mobj);
        if (mo != NULL && !fn_8009a044_skip(DP(u8, U32AT(m, 0x3C)), d) &&
            (mat = DP(HSD_Material, mo->mat)) != NULL) {
            U8AT(mat, 4) = c[0];
            U8AT(mat, 5) = c[1];
            U8AT(mat, 6) = c[2];
            U8AT(mat, 7) = c[3];
        }
        d = DP(HSD_DObj, d->next);
    }
}

/* RKO (01/10/26 08:21) — T5.46: restaurar los materiales de los DObj del modelo de m->+0x3C (salvo los 15 de
 * fn_8009FD8C): bits 16-19 del TObj (+0x4C) a 7, color difuso a 0 y brillo = alfa; con x ≠ 0, recompilar el TEV de
 * todos los MObj */
void fn_8009FF68(void* model, int x) {
    u8* m = (u8*)model;
    u8* p;
    u8* t;
    HSD_DObj* d;
    HSD_MObj* mo;
    HSD_Material* mat;

    if (m == NULL) {
        return;
    }
    p = DP(u8, U32AT(m, 0x3C));
    if (p == NULL) {
        return;
    }
    d = DP(HSD_DObj, U32AT(p, 0xB0));
    if (d == NULL) {
        return;
    }
    while (d != NULL) {
        mo = DP(HSD_MObj, d->mobj);
        if (mo != NULL && !fn_8009a044_skip(DP(u8, U32AT(m, 0x3C)), d)) {
            t = DP(u8, mo->tobj);
            if (t != NULL) {
                U32AT(t, 0x4C) &= ~0xF0000u;
                t = DP(u8, mo->tobj);
                U32AT(t, 0x4C) |= 0x70000;
            }
            mat = DP(HSD_Material, mo->mat);
            if (mat != NULL) {
                U8AT(mat, 4) = 0;
                U8AT(mat, 5) = 0;
                U8AT(mat, 6) = 0;
                U8AT(mat, 7) = 0;
                U32AT(mat, 0x10) = U32AT(mat, 0xC);
            }
        }
        d = DP(HSD_DObj, d->next);
    }
    if (x != 0) {
        for (d = DP(HSD_DObj, U32AT(p, 0xB0)); d != NULL; d = DP(HSD_DObj, d->next)) {
            HSD_MObjCompileTev(DP(HSD_MObj, d->mobj));
        }
    }
}

/* RKO (01/10/26 08:21) — T5.46: primer DObj del modelo slot (+0xB0): color difuso RGB de fn_800651A4, alfa += x
 * recortado a [0, 1] (devuelve 1 si recorta); quita el bit 0x40000 de m+0 y los 0x9BE de m+4. Sin material, 0 */
s32 fn_800A0198(void* m, void* slot, f32 x) {
    HSD_DObj* d;
    HSD_MObj* mo;
    HSD_Material* mat;
    u8 rgb[8] = {0};           /* sp+0x08 (fn_800651A4 escribe 3 B; a 0 para que ppcdiff, con el callee en stub,
                                * compare lo mismo que la pila del intérprete) */
    f32 a;

    if (slot == NULL) {
        return 0;
    }
    d = DP(HSD_DObj, U32AT(slot, 0xB0));
    if (d == NULL) {
        return 0;
    }
    mo = DP(HSD_MObj, d->mobj);
    if (mo == NULL) {
        return 0;
    }
    mat = DP(HSD_Material, mo->mat);
    if (mat == NULL) {
        return 0;
    }
    U32AT(m, 0x0) &= ~0x40000u;
    U32AT(m, 0x4) &= 0xFFFFF241u;
    fn_800651A4(rgb);
    U8AT(mat, 4) = rgb[0];
    U8AT(mat, 5) = rgb[1];
    U8AT(mat, 6) = rgb[2];
    mat->alpha = mat->alpha + x;
    a = mat->alpha;
    if (a > lbl_80279610.v) {
        mat->alpha = lbl_80279610.v;
        return 1;
    }
    if (a < lbl_80279614.v) {
        mat->alpha = lbl_80279614.v;
        return 1;
    }
    return 0;
}

/* RKO (01/10/26 08:21) — T5.46: alfa += x recortado a [0, 1] en los materiales de todos los DObj del modelo slot; 1 si
 * todos han tocado un tope (cada recorte cuenta) y 0 si falta un MObj o un material (se para ahí) */
s32 fn_800A02A8(void* m, void* slot, f32 x) {
    HSD_DObj* d;
    HSD_MObj* mo;
    HSD_Material* mat;
    s32 n = 0;
    s32 k = 0;

    (void)m;
    if (slot == NULL) {
        return 0;
    }
    d = DP(HSD_DObj, U32AT(slot, 0xB0));
    if (d == NULL) {
        return 0;
    }
    for (; d != NULL; d = DP(HSD_DObj, d->next), n++) {
        mo = DP(HSD_MObj, d->mobj);
        if (mo == NULL) {
            return 0;
        }
        mat = DP(HSD_Material, mo->mat);
        if (mat == NULL) {
            return 0;
        }
        mat->alpha = mat->alpha + x;
        if (mat->alpha > lbl_80279610.v) {
            mat->alpha = lbl_80279610.v;
            k++;
        }
        if (mat->alpha < lbl_80279614.v) {
            mat->alpha = lbl_80279614.v;
            k++;
        }
    }
    return k == n;
}

/* RKO (01/10/26 08:21) — T5.46: alfa += x recortado a [0, 1] en el material del primer DObj del modelo slot (1 si
 * recorta; 0 sin material). m no se lee */
s32 fn_800A0370(void* m, void* slot, f32 x) {
    HSD_DObj* d;
    HSD_MObj* mo;
    HSD_Material* mat;
    f32 a;

    (void)m;
    if (slot == NULL) {
        return 0;
    }
    d = DP(HSD_DObj, U32AT(slot, 0xB0));
    if (d == NULL) {
        return 0;
    }
    mo = DP(HSD_MObj, d->mobj);
    if (mo == NULL) {
        return 0;
    }
    mat = DP(HSD_Material, mo->mat);
    if (mat == NULL) {
        return 0;
    }
    mat->alpha = mat->alpha + x;
    a = mat->alpha;
    if (a > lbl_80279610.v) {
        mat->alpha = lbl_80279610.v;
        return 1;
    }
    if (a < lbl_80279614.v) {
        mat->alpha = lbl_80279614.v;
        return 1;
    }
    return 0;
}

/* RKO (01/10/26 08:21) — T5.46: activar el sombreado toon con la imagen lbl_80276990 */
void fn_800A0410(void) {
    SetToonTObj(GVP(void, lbl_80276990));
}

/* RKO (01/10/26 08:21) — T5.46: recompilar el TEV de los JObj del GObj de modelo (hsd_obj y sus hermanos) con el toon
 * activado y dejarlo activado */
void fn_800A0434(void* model) {
    HSD_JObj* j;

    SetToonTObj(GVP(void, lbl_80276990));
    for (j = DP(HSD_JObj, ((HSD_GObj*)model)->hsd_obj); j != NULL; j = DP(HSD_JObj, j->next)) {
        HSD_JObjWalkTree(j, GFNP(fn_800A0638), NULL);
    }
}

/* RKO (01/10/26 08:21) — T5.46: lo mismo sin toon (SetToonTObj(NULL)) y, al acabar, volver a activarlo */
void fn_800A0498(void* model) {
    HSD_JObj* j;

    SetToonTObj(NULL);
    for (j = DP(HSD_JObj, ((HSD_GObj*)model)->hsd_obj); j != NULL; j = DP(HSD_JObj, j->next)) {
        HSD_JObjWalkTree(j, GFNP(fn_800A0638), NULL);
    }
    SetToonTObj(GVP(void, lbl_80276990));
}

/* RKO (01/10/26 08:21) — T5.46: fondo de pantalla a (imagen a de lbl_80201CF0, recortada a 1-0x21; la 0x15 pasa a ser
 * la 0x12 si GameCfg+0x88 ≠ 0): imagen, ancho/alto, +8 de la cabecera, +0xC a 0 y +0x10/+0x14 a 0.0. b no se lee */
void fn_800A0504(s32 a, s32 b) {
    u8* p;
    u8* bg = lbl_8020DBE0;

    (void)b;
    if (a >= 0x21) {
        a = 0x21;
    } else if (a < 1) {
        a = 1;
    }
    if (a == 0x15 && S32AT(&lbl_802261D8, 0x88) != 0) {
        a = 0x12;
    }
    p = DP(u8, U32AT(fn_800710B0(lbl_80201CF0, 0x10800), 0x4));
    S16AT(bg, 0x4) = (s16)U32AT(p, 0xC);
    S16AT(bg, 0x6) = (s16)U32AT(p, 0x10);
    U32AT(bg, 0x0) = U32AT(p, 0x14 + a * 4);
    U32AT(bg, 0x8) = U32AT(p, 0x4);
    U32AT(bg, 0xC) = 0;
    F32AT(bg, 0x10) = lbl_80279614.v;
    F32AT(bg, 0x14) = lbl_80279614.v;
}

/* RKO (01/10/26 08:21) — T5.46: fondo de pantalla por defecto (la imagen de +0x18 de lbl_80201CF0) */
void fn_800A05C8(void) {
    u8* p = DP(u8, U32AT(fn_800710B0(lbl_80201CF0, 0x10800), 0x4));
    u8* bg = lbl_8020DBE0;

    S16AT(bg, 0x4) = (s16)U32AT(p, 0xC);
    S16AT(bg, 0x6) = (s16)U32AT(p, 0x10);
    U32AT(bg, 0x0) = U32AT(p, 0x18);
    U32AT(bg, 0x8) = U32AT(p, 0x4);
    U32AT(bg, 0xC) = 0;
    F32AT(bg, 0x10) = lbl_80279614.v;
    F32AT(bg, 0x14) = lbl_80279614.v;
}

/* RKO (01/10/26 08:21) — T5.46: (HSD_JObjWalkTree) recompilar el TEV de los MObj de los DObj del JObj */
void fn_800A0638(HSD_JObj* jobj, void* arg, u32 type) {
    HSD_DObj* d;

    (void)arg;
    (void)type;
    for (d = HSD_JObjGetDObj(jobj); d != NULL; d = DP(HSD_DObj, d->next)) {
        HSD_MObjCompileTev(DP(HSD_MObj, d->mobj));
    }
}

/* RKO (01/10/26 08:21) — T5.46: vacías / devuelven 0 (grupo 0x40 de la VM) */
void fn_800A0684(s32 a, s32 b) {
    (void)a;
    (void)b;
}

void fn_800A0688(s32 a) {
    (void)a;
}

s32 fn_800A068C(s32 a) {
    (void)a;
    return 0;
}

/* RKO (01/10/26 08:21) — T5.46: mín(u16 de los datos guardados +0x1398 + 0xE·i, entero / 3, + 1; cuenta de la textura
 * 0x3B) */
s32 fn_800A0694(s32 i) {
    u32 v = ((gu16*)DP(u8, GADDR(lbl_80224B58) + (u32)i * 0xE + 0x1398))->v;
    s32 n = (s32)v / 3 + 1;       /* mulhw por 0x55555556: v / 3 (v ≥ 0) */
    s32 t = ((gs32*)get_texture_by_id(0x3B))->v;

    if (t <= n) {
        n = t;
    }
    return n;
}

s32 fn_800A0700(s32 a) {
    (void)a;
    return 0;
}

/* RKO (01/10/26 08:21) — T5.46: borrar los GObj de luces (fn_8006BC48) */
void call_zz_8006bc48_2(void) {
    fn_8006BC48();
}

/* RKO (01/10/26 08:21) — T5.46: GObj de las luces de los menús (clase 0x6000, descriptor lbl_8020DC28), dibujado por
 * fn_8006BBF0 */
void fn_800A0728(void) {
    HSD_GObj* g = fn_801D7D88(0x6000, 0xA, 0x80);
    void* l = HSD_LObjLoadDesc(lbl_8020DC28);

    fn_801D8E70(g, lbl_80277AC2, l);
    fn_801D8520(g, GFNP(fn_8006BBF0), 0, 0x80);
}

/* RKO (01/10/26 08:21) — T5.46: liberación de los datos del GObj de la cámara de los menús */
void fn_800A0798(void* data) {
    SLIB_M_Free(GADDR(lbl_80222BA8), data);
}

/* RKO (01/10/26 08:21) — T5.46: borrar el GObj de la cámara (el primero de clase 0) */
void fn_800A07C4(void) {
    HSD_GObj* g = fn_801D8E20(0);

    if (g != NULL) {
        fn_801D7E68(g);
    }
}
/* RKO (01/10/26 09:00) — T5.46: GObj de la cámara de los menús (clase 0): CObj de fn_800A0F38, dibujo por fn_80064120
 * con prioridad 0x1E, gx_links 0x00000008FE000021, proceso fn_800A08B8 y datos de 0x14 B (+4 y +8 a 0.0, +0xC a 0;
 * el resto sin tocar) */
void fn_800A07F4(void) {
    HSD_GObj* g = fn_801D7D88(0, 0, 0x80);
    void* cobj = fn_800A0F38();
    u8* d;

    fn_801D8E70(g, lbl_80277AC3, cobj);
    fn_801D86B8(g, GFNP(fn_80064120), 0x1E);
    g->gxlink_prios = ((u64)8 << 32) | 0xFE000021; /* el original: 0x24 y luego 0x20 */
    GObj_CreateProcWithCallback(g, GFNP(fn_800A08B8), 0);
    d = (u8*)F_LoadMalloc(lbl_80222BA8, 0x14);
    F32AT(d, 0x4) = lbl_80279620.v;
    F32AT(d, 0x8) = lbl_80279620.v;
    S32AT(d, 0xC) = 0;
    fn_801D8F38(g, 0, GFNP(fn_800A0798), d);
}

/* RKO (01/10/26 09:00) — T5.46: CObj de los menús: viewport, scissor y ortográfica de 640 × 480, ojo en (0, 0, 64)
 * mirando al origen, cerca 0,1, lejos 32768 y perspectiva de 25° (1,27) */
void* fn_800A0F38(void) {
    void* c = HSD_CObjAlloc();
    u8 sc[8];                  /* sp+0x08 */
    gf32 v[3];                 /* sp+0x10 */
    u8 vp[0x10];               /* sp+0x1C */

    HSD_CObjSetFlags(c, 0);
    HSD_CObjSetProjectionType(c, 1);
    HSD_CObjGetViewportf(c, vp);
    HSD_CObjGetScissor(c, sc);
    HSD_CObjSetViewportfx4(c, lbl_80279620.v, lbl_80279680.v, lbl_80279620.v, lbl_80279684.v);
    HSD_CObjSetScissorx4(c, 0, 0x280, 0, 0x1E0);
    v[0].v = lbl_80279620.v;
    v[1].v = lbl_80279620.v;
    v[2].v = lbl_80279670.v;
    HSD_CObjSetEyePosition(c, (void*)v);
    v[0].v = lbl_80279620.v;
    v[1].v = lbl_80279620.v;
    v[2].v = lbl_80279620.v;
    HSD_CObjSetInterest(c, (void*)v);
    HSD_CObjSetRoll(c, lbl_80279620.v);
    HSD_CObjSetNear(c, lbl_80279688.v);
    HSD_CObjSetFar(c, lbl_8027968C.v);
    HSD_CObjSetOrtho(c, lbl_80279620.v, lbl_80279684.v, lbl_80279620.v, lbl_80279680.v);
    HSD_CObjSetPerspective(c, lbl_80279690.v, lbl_80279694.v);
    return c;
}

/* RKO (01/10/26 09:00) — T5.46: tarea de los menús de opciones con fondo (seq_init_options_(2)). Mensaje con el bit 0:
 * estado 0xF0 (devuelve 1). Estado 0: GameCfg.sceneWork (0x170 B a 0), fondo 4, luces y cámara, y pasa a 1. 0xF0 →
 * 0xF1; 0xF1 → -1, libera sceneWork, borra las luces y la cámara y se libera */
s32 fn_800A104C(gs32* t, u32 msg) {
    s32 st;
    void* w;

    if (msg != 0) {
        if (msg & 1) {
            t[0].v = 0xF0;
            return 1;
        }
        return 0;
    }
    st = t[0].v;
    if (st == 0) {
        w = F_LoadMalloc(lbl_80222BA8, 0x170);
        DP_SET(lbl_802261D8.sceneWork, w);
        memset(w, 0, 0x170);
        t[0].v = 1;
        fn_800A0504(4, 0);
        fn_800A0728();
        fn_800A07F4();
    } else if (st == 0xF0) {
        t[0].v = 0xF1;
    } else if (st == 0xF1) {
        t[0].v = -1;
        SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, lbl_802261D8.sceneWork));
        call_zz_8006bc48_2();
        fn_800A07C4();
        TskFree((void*)t);
    }
    return 0;
}

/* RKO (01/10/26 09:00) — T5.46: script de opciones x (prioridad 3): 0 maki/m_sndplr, 1 maki/m_nsiki, 2 maki/m_nfile
 * (antes, la tarea fn_800A104C, guardada en lbl_802771C0), 3 maki/m_gal, 4 maki/m_viewe…; otro valor, nada */
void seq_init_options_(int x) {
    gs32* t;

    switch (x) {
    case 0:
        seq_init(lbl_80201D00 + 0x0, 3, 0);
        break;
    case 1:
        seq_init(lbl_80201D00 + 0x10, 3, 0);
        break;
    case 2:
        t = (gs32*)TskSetPrevMalloc(6, GFNP(fn_800A104C), 4);
        DP_SET(GV(lbl_802771C0), t);
        if (t != NULL) {
            memset(t, 0, 4);
            GVP(gs32, lbl_802771C0)->v = 0;
        }
        seq_init(lbl_80201D00 + 0x20, 3, 0);
        break;
    case 3:
        seq_init(lbl_80201D00 + 0x30, 3, 0);
        break;
    case 4:
        seq_init(lbl_80201D00 + 0x3C, 3, 0);
        break;
    }
}

/* RKO (02/10/26 18:07) — T5.48: tarea de prioridad 0x14 con fn_8009A660 y 0x2C0 B de trabajo (lbl_802771B8), a cero
 * salvo +0x8 = -1. Llamada única desde main. */
extern GPTR(u8) lbl_802771B8;       /* trabajo de la tarea fn_8009A660 */
void* TskSetPrevMalloc(int prio, void* fn, u32 size);
s32 fn_8009A660(void* t, u32 msg);  /* la tarea (C del port al final del fichero, T5.50) */
void fn_8009B4C8(void) {
    u8* w = (u8*)TskSetPrevMalloc(0x14, GFNP(fn_8009A660), 0x2C0);

    DP_SET(GV(lbl_802771B8), w);
    memset(w, 0, 0x2C0);
    S32AT(GVP(u8, lbl_802771B8), 0x8) = -1;
}

/* RKO (02/10/26 18:07) — T5.48: bucles de frame de la tarjeta de memoria en el arranque (m_boot.c). Corren hasta que
 * GameState.result < 0: frame 0 lanza la operación, después se espera a fn_80089244 == 0 y se cierra
 * (call_zz_80090800_). fn_8009BA2C: bits 2/1 del argumento eligen la orden de fn_80090A84 (0x21/0x20) y el 0x10
 * activa fn_800907E0(0x80); al salir, fn_800907E0(0x10000000). fn_8009B90C: comprobación (fn_800908C8) con
 * fn_800907E0(0x4000000) y, al cerrar, fn_800907CC(0xFBFFFFFF). Las dos ramas del bit 0 llaman igual (como el asm). */
u8 Debug_PadPollRawQueueCount(void);
void fn_80012140(int reset);
void handle_controller_inputs(void);
void fn_80014CC4(void);
void fn_800116D0(void);
s32 fn_800908C8(s32 a, s32 b);
s32 fn_80090A84(s32 a, s32 b, s32 c);
void fn_800907E0(u32 m);
void fn_800907CC(u32 m);
void fn_80089308(void);
s32 fn_80089244(void);
void call_zz_80090800_(void);
void fn_8009B90C(int x) {
    s32 f = x & 1;

    lbl_8022342C.result = 0;
    lbl_8022342C.unk50 = 0;
    while (lbl_8022342C.result >= 0) {
        lbl_8022342C.padQueue = 0;
        Debug_PadPollRawQueueCount();
        fn_80012140(0);
        handle_controller_inputs();
        switch (lbl_8022342C.result) {
        case 0:
            if (f) {
                fn_800908C8(0, 0);
            } else {
                fn_800908C8(0, 0);
            }
            fn_800907E0(0x4000000);
            fn_80089308();
            lbl_8022342C.result++;
            /* fallthrough */
        case 1:
            if (fn_80089244() == 0) lbl_8022342C.result = 0xF0;
            break;
        case 0xF0:
            lbl_8022342C.result = 0xF1;
            /* fallthrough */
        case 0xF1:
            call_zz_80090800_();
            fn_800907CC(0xFBFFFFFF);
            lbl_8022342C.result = -1;
            break;
        }
        fn_80014CC4();
        fn_800116D0();
    }
}

void fn_8009BA2C(int x) {
    s32 f2 = x & 2;
    s32 f1 = x & 1;
    s32 f10 = x & 0x10;

    lbl_8022342C.result = 0;
    lbl_8022342C.unk50 = 0;
    while (lbl_8022342C.result >= 0) {
        lbl_8022342C.padQueue = 0;
        Debug_PadPollRawQueueCount();
        fn_80012140(0);
        handle_controller_inputs();
        switch (lbl_8022342C.result) {
        case 0:
            if (f2) {
                fn_80090A84(0x21, 0, 0);
            } else if (f1) {
                fn_80090A84(0x20, 0, 0);
            } else {
                fn_80090A84(0x20, 0, 0);
            }
            if (f10) fn_800907E0(0x80);
            fn_80089308();
            lbl_8022342C.result++;
            /* fallthrough */
        case 1:
            if (fn_80089244() == 0) lbl_8022342C.result = 0xF0;
            break;
        case 0xF0:
            lbl_8022342C.result = 0xF1;
            /* fallthrough */
        case 0xF1:
            call_zz_80090800_();
            lbl_8022342C.result = -1;
            break;
        }
        fn_80014CC4();
        fn_800116D0();
    }
    fn_800907E0(0x10000000);
}

/* RKO (02/10/26 21:51) — T5.50: fn_8009A660, la tarea de prioridad 0x14 que crea fn_8009B4C8 (trabajo de 0x2C0 B en
 * lbl_802771B8): 40 partículas 2D que cruzan la pantalla (textura 0xD de init_tpl2, capa +0x10) con un color que pasa
 * de c0 a c1 en len frames. Con mensaje: bit 0 → fn_8009B488 (vaciar el trabajo) y devuelve 1; si no, 0. Cada frame
 * (sin pausa de SLIB_MainPause y activa):
 *   1. t (+0x1C) avanza hasta len (+0x20); rgba (+0x34) = c0 + (from + t·(to - from)/len)·(c1 - c0)/256 por canal
 *      (divisiones de 32 bits con signo y truncamiento, como divw y srawi + addze).
 *   2. Mueve las partículas según dir (+0xC; con personaje +0x8 y su +0x878 != 0, dir = (dir + 1) & 1): 0 → x+, 1 → x−,
 *      2/4 → y+, 3 → y−. La que sale de la pantalla vuelve al borde de entrada con velocidad speed + speed·rand16/65536
 *      - i (negada hacia x− / y−; mínimo 5 en valor absoluto) y la otra coordenada al azar (rand % 480 o % 640).
 *   3. Arranque (mode +0x4): 0 → cuando el personaje no esté ocupado (+0x128: bit 31 sin el 0x8000); 1 → tras delay
 *      (+0x2C) frames. Arrancar = fn_8009B004(rgba, rgb) y fn_8009B020(0, 0x100, 10); ya arrancada, se apaga al llegar t
 *      a len.
 *   4. Dibujo de las 40 (alfa = rgba.a - 2i, mínimo 0; tamaño 320 - 4i × 128 - 3i): con dir == 4 (el de +0xC, sin el
 *      cambio del personaje) giradas angle (+0x30, grados) alrededor de (320, 240) por la tabla de senos y con
 *      rotación -(angle + 90); si no, en su sitio con rotación 90 (dir 2/3) o 0, y fn_800849C0 tras cada una.
 * Coma flotante como el asm: fadds/fsubs simples, fmuls con PPC_FMULS, fmadds/fmsubs fusionados y fctiwz; las
 * comparaciones son ble/bge (con NaN se toma el salto: la partícula no se reinicia). */
typedef struct DISC_STRUCT FxRainWork {
    s32 active;   /* 0x000 */
    s32 mode;     /* 0x004 arranque: 0 = con el personaje libre, 1 = tras delay */
    s32 chr;      /* 0x008 índice para fn_8002E638 o -1 */
    s32 dir;      /* 0x00C */
    s32 layer;    /* 0x010 init_tpl2; negativa: bit 0x4000 en fn_80084C0C */
    s32 from;     /* 0x014 */
    s32 to;       /* 0x018 */
    s32 t;        /* 0x01C */
    s32 len;      /* 0x020 */
    s32 speed;    /* 0x024 */
    s32 started;  /* 0x028 */
    s32 delay;    /* 0x02C */
    s32 angle;    /* 0x030 grados (dir == 4) */
    u8 rgba[4];   /* 0x034 color actual */
    u8 c0[4];     /* 0x038 */
    u8 c1[4];     /* 0x03C */
    f32 pos[40][2]; /* 0x040 x, y */
    f32 vel[40][2]; /* 0x180 vx, vy */
} FxRainWork;
GMEM_ASSERT_SIZE(FxRainWork, 0x2C0);

extern GPTR(f32) lbl_8027703C;      /* tabla de senos (0x4000 entradas por vuelta) */
extern const gf32 lbl_80279420;     /* 768.0 */
extern const gf32 lbl_80279424;     /* -128.0 */
extern const gf32 lbl_80279428;     /* 5.0 */
extern const gf32 lbl_8027942C;     /* -5.0 */
extern const gf32 lbl_80279430;     /* 608.0 */
extern const gf32 lbl_80279434;     /* 320.0 */
extern const gf32 lbl_80279438;     /* 240.0 */
extern const gf32 lbl_8027943C;     /* 182.04445 (65536 / 360) */
extern const gf32 lbl_80279440;     /* 1.0 */
u32 HSD_Rand(void);
u8* fn_8002E638(s32 i);
void init_tpl2(s32 id, u8 layer);
void fn_80084C0C(s32 f);
void fn_80084BB4(s32 x, s32 y);
void fn_800849F4(s32 f, f32 v);
void fn_80084C84(s32 a, s32 b, s32 c);
void set_tex_stretch(s32 w, s32 h);
void fn_80084AB0(f32 v);
void set_rgba(u32 c);
void fn_800849C0(void);
void fn_8009B004(u32 rgba, u32 rgb);
void fn_8009B020(s32 from, s32 to, s32 len);
void fn_8009B488(void);

#include "guest/ppcint.h"
#define FX_SIN(i) (((gf32*)GVP(f32, lbl_8027703C))[(i) & 0x3FFF].v)

/* RKO (02/10/26 21:51) — T5.50: fn_8009B004, colores del trabajo: c0 = rgba y rgba actual = rgba; c1 = rgb (cada
 * escritura vuelve a leer lbl_802771B8, como el asm) */
void fn_8009B004(u32 rgba, u32 rgb) {
    U32AT(GVP(u8, lbl_802771B8), 0x38) = rgba;
    U32AT(GVP(u8, lbl_802771B8), 0x3C) = rgb;
    U32AT(GVP(u8, lbl_802771B8), 0x34) = rgba;
}

/* RKO (02/10/26 21:51) — T5.50: fn_8009B020, rampa del color: from, to, t = 0 y len */
void fn_8009B020(s32 from, s32 to, s32 len) {
    S32AT(GVP(u8, lbl_802771B8), 0x14) = from;
    S32AT(GVP(u8, lbl_802771B8), 0x18) = to;
    S32AT(GVP(u8, lbl_802771B8), 0x1C) = 0;
    S32AT(GVP(u8, lbl_802771B8), 0x20) = len;
}

/* RKO (04/10/26 08:55) — T5.53: setters de una palabra del trabajo lbl_802771B8 (subopcodes 0x06-0x0A de seq5.c), desde
 * el asm, sin comprobar el puntero (como el original): fn_8009AFF8 → +0x0 (active), fn_8009AFEC → +0x2C (delay),
 * fn_8009AFE0 → +0x4 (mode), fn_8009AFD4 → +0xC (dir), fn_8009AFC8 → +0x30 (angle). */
void fn_8009AFF8(s32 a) { S32AT(GVP(u8, lbl_802771B8), 0x0) = a; }
void fn_8009AFEC(s32 a) { S32AT(GVP(u8, lbl_802771B8), 0x2C) = a; }
void fn_8009AFE0(s32 a) { S32AT(GVP(u8, lbl_802771B8), 0x4) = a; }
void fn_8009AFD4(s32 a) { S32AT(GVP(u8, lbl_802771B8), 0xC) = a; }
void fn_8009AFC8(s32 a) { S32AT(GVP(u8, lbl_802771B8), 0x30) = a; }

/* RKO (02/10/26 21:51) — T5.50: fn_8009B488, vaciar el trabajo (si existe) y sin personaje (+0x8 = -1) */
void fn_8009B488(void) {
    if (GV(lbl_802771B8) == 0) return;
    memset(GVP(u8, lbl_802771B8), 0, 0x2C0);
    S32AT(GVP(u8, lbl_802771B8), 0x8) = -1;
}

/* velocidad de reaparición de la partícula i: speed + speed·(rand & 0xFFFF)/65536 - i (aritmética de 32 bits) */
static s32 fx_speed(s32 speed, s32 i) {
    u32 r = HSD_Rand() & 0xFFFF;

    return (s32)((u32)speed + (u32)((s32)((u32)speed * r) / 0x10000) - (u32)i);
}

/* arranque de la rampa: el asm pasa la palabra rgba y sus tres bytes altos (rgb) */
static void fx_start(FxRainWork* w) {
    u32 c = ((u32)w->rgba[0] << 24) | ((u32)w->rgba[1] << 16) | ((u32)w->rgba[2] << 8);

    fn_8009B004(U32AT(w, 0x34), c);
    fn_8009B020(0, 0x100, 0xA);
    w->started = 1;
}

/* color de dibujo de la partícula i: rgb actual y alfa - 2i (mínimo 0) */
static u32 fx_rgba(FxRainWork* w, s32 i) {
    s32 a = (s32)w->rgba[3] - 2 * i;

    if (a < 0) a = 0;
    return ((u32)w->rgba[0] << 24) | ((u32)w->rgba[1] << 16) | ((u32)w->rgba[2] << 8) | (u32)a;
}

s32 fn_8009A660(void* t, u32 msg) {
    FxRainWork* w = (FxRainWork*)t;
    s32 i, d;

    if (msg != 0) {
        if (msg & 1) {
            fn_8009B488();
            return 1;
        }
        return 0;
    }
    if (lbl_80222FB0.value == 0 && w->active != 0) {
        u32 c0, c1;
        s32 v, k;

        if (w->t < w->len) w->t = w->t + 1;
        v = (s32)((u32)w->t * (u32)(w->to - w->from));
        c0 = U32AT(w, 0x38);
        c1 = U32AT(w, 0x3C);
        v = (s32)((u32)w->from + (u32)PPC_DIVW(v, w->len));
        for (k = 0; k < 4; k++) {
            s32 a = (s32)((c0 >> (24 - 8 * k)) & 0xFF), b = (s32)((c1 >> (24 - 8 * k)) & 0xFF);

            w->rgba[k] = (u8)(a + (s32)((u32)v * (u32)(b - a)) / 256);
        }
        if (w->chr != -1) {
            u8* c = fn_8002E638(w->chr);

            if (c == NULL) return 0;
            d = S32AT(c, 0x878) != 0 ? (w->dir + 1) & 1 : w->dir;
        } else {
            d = w->dir;
        }
        switch (d) {
        case 0:
            for (i = 0; i < 40; i++) {
                w->pos[i][0] = w->pos[i][0] + w->vel[i][0];
                if (w->pos[i][0] > lbl_80279420.v) {
                    w->pos[i][0] = lbl_80279424.v;
                    w->vel[i][0] = (f32)fx_speed(w->speed, i);
                    w->pos[i][1] = (f32)((s32)HSD_Rand() % 480);
                    if (w->vel[i][0] < lbl_80279428.v) w->vel[i][0] = lbl_80279428.v;
                }
            }
            break;
        case 1:
            for (i = 0; i < 40; i++) {
                w->pos[i][0] = w->pos[i][0] - w->vel[i][0];
                if (w->pos[i][0] < lbl_80279424.v) {
                    w->pos[i][0] = lbl_80279420.v;
                    w->vel[i][0] = (f32)(s32)(0u - (u32)fx_speed(w->speed, i));
                    w->pos[i][1] = (f32)((s32)HSD_Rand() % 480);
                    if (w->vel[i][0] > lbl_8027942C.v) w->vel[i][0] = lbl_8027942C.v;
                }
            }
            break;
        case 2:
        case 4:
            for (i = 0; i < 40; i++) {
                w->pos[i][1] = w->pos[i][1] + w->vel[i][1];
                if (w->pos[i][1] > lbl_80279430.v) {
                    w->pos[i][1] = lbl_80279424.v;
                    w->vel[i][1] = (f32)fx_speed(w->speed, i);
                    w->pos[i][0] = (f32)((s32)HSD_Rand() % 640);
                    if (w->vel[i][1] < lbl_80279428.v) w->vel[i][1] = lbl_80279428.v;
                }
            }
            break;
        case 3:
            for (i = 0; i < 40; i++) {
                w->pos[i][1] = w->pos[i][1] + w->vel[i][1];
                if (w->pos[i][1] < lbl_80279424.v) {
                    w->pos[i][1] = lbl_80279430.v;
                    w->vel[i][1] = (f32)(s32)(0u - (u32)fx_speed(w->speed, i));
                    w->pos[i][0] = (f32)((s32)HSD_Rand() % 640);
                    if (w->vel[i][1] > lbl_8027942C.v) w->vel[i][1] = lbl_8027942C.v;
                }
            }
            break;
        default:
            break;
        }
        switch (w->mode) {
        case 0: {
            u8* c = fn_8002E638(w->chr);

            if (c == NULL) return 0;
            if (w->started == 0) {
                u32 f = U32AT(c, 0x128);

                if (!(f & 0x80000000u) || (f & 0x8000)) fx_start(w);
            } else if (w->t == w->len) {
                w->active = 0;
            }
            break;
        }
        case 1:
            if (w->delay != 0)
                w->delay = w->delay - 1;
            else if (w->started == 0)
                fx_start(w);
            else if (w->t == w->len)
                w->active = 0;
            break;
        default:
            break;
        }
    }
    if (w->active != 0) {
        s32 dir = w->dir;
        s32 fl = (w->layer < 0 ? 0x4000 : 0) | 0x26;

        if (dir == 4) {
            for (i = 0; i < 40; i++) {
                s32 ang = w->angle, a, n;
                f32 dy = w->pos[i][1] - lbl_80279438.v, dx = w->pos[i][0] - lbl_80279434.v;
                f32 sn, cs, nx, ny, t1, t0;

                a = PPC_FCTIWZ(PPC_FMULS(lbl_8027943C.v, (f32)ang));
                n = PPC_SRAW((s32)(s16)(0u - (u32)a) + 2, 2);
                cs = FX_SIN(n + 0x1000);
                sn = FX_SIN(n);
                t1 = PPC_FMULS(dy, cs);
                t0 = PPC_FMULS(dy, sn);
                ny = PPC_FMADDS(dx, sn, t1) + lbl_80279438.v;
                nx = PPC_FMSUBS(dx, cs, t0) + lbl_80279434.v;
                init_tpl2(0xD, (u8)w->layer);
                fn_80084C0C(fl);
                fn_80084BB4(PPC_FCTIWZ(nx), PPC_FCTIWZ(ny));
                fn_800849F4(0x800, (f32)(s32)(0u - ((u32)w->angle + 0x5A)));
                fn_80084C84(2, 0, 0);
                set_tex_stretch((s16)(0x140 - 4 * i), (s16)(0x80 - 3 * i));
                fn_80084AB0(lbl_80279440.v);
                set_rgba(fx_rgba(w, i));
            }
        } else {
            f32 rot = (f32)((dir == 2 || dir == 3) ? 0x5A : 0);

            for (i = 0; i < 40; i++) {
                init_tpl2(0xD, (u8)w->layer);
                fn_80084C0C(fl);
                fn_80084C84(2, 0, 0);
                fn_80084BB4(PPC_FCTIWZ(w->pos[i][0]), PPC_FCTIWZ(w->pos[i][1]));
                set_tex_stretch((s16)(0x140 - 4 * i), (s16)(0x80 - 3 * i));
                fn_80084AB0(lbl_80279440.v);
                fn_800849F4(0x800, rot);
                set_rgba(fx_rgba(w, i));
                fn_800849C0();
            }
        }
    }
    return 0;
}

/* RKO (12/10/26 17:49) — T5.62: fn_8009D1CC, desde el asm: texto de depuración con los personajes de las 4 listas de
 * equipo (lbl_802261C8: centinela +0xC primero; nodo +0x0 personaje, +0xC siguiente). Lo llama la VM (seq12.c) y en la
 * ejecución larga de T5.61 era un stub (1803 llamadas). Solo con el bit 0 de lbl_802233A8+0x2E (depuración), fuera de
 * la escena 0x16 y sin el bit 0x8 de s+0x0.
 *  - Nombres: tabla de 43 cadenas Shift-JIS lbl_80201B34 (el asm la copia antes a la pila) por el +0x1C del personaje;
 *    la 42 («ＶＳ») va entre equipo y equipo mientras queden equipos no vacíos (n = nº de listas no vacías − 1).
 *  - Origen (x0, y0, z0) y escala (6.5, 6.5) según GameCfg +0x34 (4: escala 4 e y0 = 149.253 − 3·(3 − n) − 1; 3: escala 5
 *    y − 0.85; 2 y el resto, fijos) y, con el bit 0x40000000 de GameCfg +0x8, otro origen y escala 4.5. Cada línea baja
 *    la escala y; la x de las líneas de los equipos alternos se desplaza 4·escala x (y la de «ＶＳ» 4.5·escala x).
 *  - Personajes que se saltan: con el bit 0x40000000, los del bit 0x01000000 de su +0x0; sin él, también los que no
 *    tienen el bit 0. Con el bit 0x80000000 de GameCfg +0x8, la lista se corta tras el personaje 0x14.
 *  - Cada carácter (fn_8007A8B8: hoja, ancho y celda uv en bytes) es una primitiva fn_8007ECD8(0x70, pos, escala,
 *    0xFAFA64FF, 0xC, hoja·0x101, uv/128, 0x216, 0), y la x avanza la escala x (releída tras cada llamada, como el asm).
 * Cada suma, resta y producto con el orden de frA del asm. Un +0x1C fuera de 0..42 no existe en el juego (el asm leería
 * otra palabra de su pila). fn_8007ECD8 (code_8007a850.c) sigue sin C del port: su bloque está en build/t562/mixtoB/. */
extern gu32 lbl_80201B34[43];     /* .rodata: 43 punteros a nombres Shift-JIS; [42] = «ＶＳ» */
extern gu32 lbl_802261C8[4];      /* centinelas de las 4 listas de equipo */
extern const gf32 lbl_80279458;   /* 6.5 */
extern const gf32 lbl_8027945C;   /* 6.5 */
extern const gf32 lbl_8027948C;   /* 0.0 */
extern const gf32 lbl_80279528;   /* -136.201 */
extern const gf64 lbl_80279530;   /* 149.253 */
extern const gf64 lbl_80279538;   /* 3.0 */
extern const gf64 lbl_80279540;   /* 1.0 */
extern const gf32 lbl_80279548;   /* -234.984 */
extern const gf32 lbl_8027954C;   /* 4.0 */
extern const gf32 lbl_80279550;   /* -142.201 */
extern const gf64 lbl_80279558;   /* 0.85 (en doble, del float) */
extern const gf32 lbl_80279560;   /* 5.0 */
extern const gf32 lbl_80279564;   /* -152.201 */
extern const gf32 lbl_80279568;   /* 144.253 */
extern const gf32 lbl_8027956C;   /* 149.503 */
extern const gf32 lbl_80279570;   /* -138.201 */
extern const gf32 lbl_80279574;   /* 4.5 */
extern const gf32 lbl_80279578;   /* 1/128 */
extern const gf32 lbl_8027957C;   /* 0.5 */
u8* fn_8007A8B8(u8* p, gs32* sel, gs32* width, u8* uv); /* code_8007a850.c */
void* fn_8007ECD8(s32 a, void* pos, void* scale, u32 color, u32 tex, u32 b, void* uv, u32 flags, f32 z); /* ídem */
void fn_8009D1CC(void* s);

/* una línea de texto str en (xb + cx, y, z): cada carácter, una primitiva; devuelve la x final (sin uso) */
static f32 dbg_team_line(u8* str, f32 xb, f32 y, f32 z, f32 cx, gf32* sc) {
    gs32 sel, width;
    u8 uv[8];
    gf32 uvf[8], pos[3];
    int j;

    while (*str != 0) {
        u32 h;

        str = fn_8007A8B8(str, &sel, &width, uv);
        for (j = 0; j < 8; j++) uvf[j].v = PPC_FMULS((f32)uv[j], lbl_80279578.v);
        pos[0].v = PPC_FADDS(xb, cx);
        pos[1].v = y;
        pos[2].v = z;
        h = (u32)sel.v & 0xFF;
        fn_8007ECD8(0x70, (void*)pos, (void*)sc, 0xFAFA64FFu, 0xC, (h << 8) | h, (void*)uvf, 0x216, lbl_8027948C.v);
        cx = PPC_FADDS(cx, sc[0].v);
    }
    return cx;
}

void fn_8009D1CC(void* s) {
    gu32 tbl[43];
    gf32 sc[2];
    f32 x0, y0, z0, dy, dz;
    u32 vs;
    s32 n, k, alt;
    int i;

    sc[0].v = lbl_80279458.v; /* lwz/stw: 6.5 */
    sc[1].v = lbl_8027945C.v;
    for (i = 0; i < 43; i++) tbl[i].v = lbl_80201B34[i].v;
    if (S32AT(&lbl_802261D8, 0x14) == 0x16) return;
    if (!(S16AT(&lbl_802233A8, 0x2E) & 1)) return;
    if (U32AT(s, 0x0) & 8) return;
    alt = 0;
    n = 0;
    for (i = 0; i < 4; i++) {
        if (U32AT(DP(u8, lbl_802261C8[i].v), 0xC) != 0) n++;
    }
    n--;
    switch (S32AT(&lbl_802261D8, 0x34)) {
    case 4:
        x0 = lbl_80279528.v;
        z0 = lbl_80279548.v;
        sc[0].v = lbl_8027954C.v;
        sc[1].v = lbl_8027954C.v;
        y0 = PPC_FRSP(-PPC_FMSUB(lbl_80279538.v, (f64)(3 - n), lbl_80279530.v) - lbl_80279540.v); /* fnmsub + fsub */
        break;
    case 3:
        x0 = lbl_80279550.v;
        z0 = lbl_80279548.v;
        sc[0].v = lbl_80279560.v;
        sc[1].v = lbl_80279560.v;
        y0 = PPC_FRSP(-PPC_FMSUB(lbl_80279538.v, (f64)(3 - n), lbl_80279530.v) - lbl_80279558.v);
        break;
    case 2:
        x0 = lbl_80279564.v;
        y0 = lbl_80279568.v;
        z0 = lbl_80279548.v;
        break;
    default:
        x0 = lbl_80279564.v;
        y0 = lbl_8027956C.v;
        z0 = lbl_80279548.v;
        break;
    }
    if (U32AT(&lbl_802261D8, 0x8) & 0x40000000) {
        x0 = lbl_80279570.v;
        y0 = lbl_8027956C.v;
        z0 = lbl_80279548.v;
        sc[0].v = lbl_80279574.v;
        sc[1].v = lbl_80279574.v;
    }
    vs = tbl[42].v;
    dy = lbl_8027948C.v;
    dz = lbl_8027948C.v;
    for (k = 0; k < 4; k++) {
        u32 node = U32AT(DP(u8, lbl_802261C8[k].v), 0xC);

        while (node != 0) {
            u8* nd = DP(u8, node);
            u8* obj = DP(u8, U32AT(nd, 0x0));
            u32 f = U32AT(obj, 0x0);
            f32 cx;

            if (U32AT(&lbl_802261D8, 0x8) & 0x40000000) {
                if (f & 0x01000000) {
                    node = U32AT(nd, 0xC);
                    continue;
                }
            } else if ((f & 0x01000000) || !(f & 1)) {
                node = U32AT(nd, 0xC);
                continue;
            }
            cx = (alt == 0) ? lbl_8027948C.v : PPC_FMULS(lbl_8027954C.v, sc[0].v);
            dbg_team_line(DP(u8, tbl[S32AT(obj, 0x1C)].v), x0, PPC_FADDS(y0, dy), PPC_FADDS(z0, dz), cx, sc);
            dy = PPC_FSUBS(dy, sc[1].v);
            if ((U32AT(&lbl_802261D8, 0x8) & 0x80000000) && S32AT(DP(u8, U32AT(nd, 0x0)), 0x1C) == 0x14) break;
            node = U32AT(nd, 0xC);
        }
        if (U32AT(DP(u8, lbl_802261C8[k].v), 0xC) != 0) {
            alt ^= 1;
            if (n != 0) {
                f32 s0 = sc[0].v;
                f32 cx;

                n--;
                cx = PPC_FMADDS(lbl_8027954C.v, s0, PPC_FMULS(s0, lbl_8027957C.v));
                dbg_team_line(DP(u8, vs), x0, PPC_FADDS(y0, dy), PPC_FADDS(z0, dz), cx, sc);
                dy = PPC_FSUBS(dy, sc[1].v);
            }
        }
    }
}

/* RKO (12/10/26 22:05) — T5.63: fn_8009DB6C, desde el asm (tipo 18 de las celdas de TCG, tcg_upd.c). Fundido a pantalla
 * completa: si el hueco +0xF0 (0..11) tiene personaje y su +0x868 no es 0 (fuera de combate), nada. Si no, imagen 0 de la
 * capa +0x8 (init_tpl2 trunca a u8) con flags 0x8000, centrada en (320, 240), 640 × 480, alfa = byte bajo de +0xC0, modo
 * 0x20 y blanco; con el bit 0 de +0xEC, otra encima con flags 0x46, opaca y negra. */
void set_alpha(s32 a);
void set_rgb(s32 r, s32 g, s32 b);
void fn_80084BE4(s32 b);
void fn_8009DB6C(void* c);

void fn_8009DB6C(void* c) {
    s32 i = S32AT(c, 0xF0);

    if (i >= 0 && i < 12) {
        u8* p = DP(u8, lbl_802261D8.chr[i]);

        if (p != NULL && S32AT(p, 0x868) != 0) return;
    }
    init_tpl2(0, (u8)U32AT(c, 0x8));
    fn_80084C0C(0x8000);
    fn_80084BB4(0x140, 0xF0);
    set_tex_stretch(0x280, 0x1E0);
    set_alpha((s32)(U32AT(c, 0xC0) & 0xFF));
    fn_80084BE4(0x20);
    set_rgb(0xFF, 0xFF, 0xFF);
    fn_800849C0();
    if (U32AT(c, 0xEC) & 1) {
        init_tpl2(0, (u8)U32AT(c, 0x8));
        fn_80084C0C(0x46);
        fn_80084BB4(0x140, 0xF0);
        set_tex_stretch(0x280, 0x1E0);
        set_alpha(0xFF);
        set_rgb(0, 0, 0);
        fn_800849C0();
    }
}

/* RKO (15/10/26 20:09) — T5.66: fn_8009B048 (2 llamadas como stub, desde 0x2B/03 de seq5.c), desde el asm: arranque
 * de las partículas de fn_8009A660 en el trabajo lbl_802771B8. x = personaje (dirección de consola o 0, como la pasa
 * seq5.c), a → active, b → mode, c → dir, d → from, e → to, f → len, g → speed = g/2 (división con signo, srawi +
 * addze), h (9.º, en la pila) → layer; t = started = 0, rgba = c0 = 0xFFFFFF00 y c1 = 0xFFFFFFFF. Con personaje:
 * chr = su +0x4 y, si su +0x878 != 0, la dirección de esta vez es (dir + 1) & 1 (no se guarda); sin él, chr = -1.
 * Después, las 40 partículas según la dirección (0 → x+, 1 → x−, 2/4 → y+, 3 → y−): posición de entrada -0x80 - 15i
 * (o 0x300 + 15i hacia x−, 0x260 + 15i hacia y−), velocidad fx_speed (negada hacia x−/y−; mínimo 5 en valor
 * absoluto con fcmpo + bge/ble: con NaN no se recorta) y la otra coordenada rand % 480. Como el asm, las direcciones
 * 2/4 y 3 escriben la entrada en pos[i][1] y luego la pisan con el rand % 480 (pos[i][0] no se toca). */
void fn_8009B048(s32 x, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
void fn_8009B048(s32 x, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h) {
    FxRainWork* w = GVP(FxRainWork, lbl_802771B8);
    s32 speed = g / 2;
    s32 dir;
    s32 i;

    w->active = a;
    w->mode = b;
    w->dir = c;
    w->from = d;
    w->to = e;
    w->t = 0;
    w->len = f;
    w->layer = h;
    w->speed = speed;
    w->started = 0;
    S32AT(w, 0x38) = -0x100;
    S32AT(w, 0x3C) = -1;
    S32AT(w, 0x34) = -0x100;
    if (x != 0) {
        u8* ch = DP(u8, (u32)x);

        w->chr = S32AT(ch, 0x4);
        if (S32AT(ch, 0x878) != 0) {
            dir = (w->dir + 1) & 1;
        } else {
            dir = w->dir;
        }
    } else {
        dir = w->dir;
        w->chr = -1;
    }
    switch (dir) {
    case 0:
        for (i = 0; i < 40; i++) {
            s32 v = fx_speed(speed, i);

            w->pos[i][0] = (f32)(-0x80 - i * 15);
            w->vel[i][0] = (f32)v;
            w->pos[i][1] = (f32)((s32)HSD_Rand() % 480);
            if (w->vel[i][0] < lbl_80279428.v) w->vel[i][0] = lbl_80279428.v;
        }
        break;
    case 1:
        for (i = 0; i < 40; i++) {
            s32 v;

            w->pos[i][0] = (f32)(0x300 + i * 15);
            v = fx_speed(speed, i);
            w->vel[i][0] = (f32)(s32)(0u - (u32)v);
            w->pos[i][1] = (f32)((s32)HSD_Rand() % 480);
            if (w->vel[i][0] > lbl_8027942C.v) w->vel[i][0] = lbl_8027942C.v;
        }
        break;
    case 2:
    case 4:
        for (i = 0; i < 40; i++) {
            s32 v = fx_speed(speed, i);

            w->pos[i][1] = (f32)(-0x80 - i * 15);
            w->vel[i][1] = (f32)v;
            w->pos[i][1] = (f32)((s32)HSD_Rand() % 480);
            if (w->vel[i][1] < lbl_80279428.v) w->vel[i][1] = lbl_80279428.v;
        }
        break;
    case 3:
        for (i = 0; i < 40; i++) {
            s32 v;

            w->pos[i][1] = (f32)(0x260 + i * 15);
            v = fx_speed(speed, i);
            w->vel[i][1] = (f32)(s32)(0u - (u32)v);
            w->pos[i][1] = (f32)((s32)HSD_Rand() % 480);
            if (w->vel[i][1] > lbl_8027942C.v) w->vel[i][1] = lbl_8027942C.v;
        }
        break;
    }
}

/* RKO (16/10/26 14:47) — T5.67: frontera híbrida de esta TU (texto y paneles de los menús), desde el asm:
 *  - Texto Shift-JIS de los scripts de TCG: una palabra BE por carácter; el byte 3 es el primer byte Shift-JIS si está en
 *    0x80-0x9F o ≥ 0xE0 (el segundo va en el byte 2); fin en la palabra 0x1A, que se mira después del primer carácter
 *    (do … while). Estado del escritor en script + off (el script es [[seq+0x14]+0x5C]; 0x18 B): +0x0 caracteres
 *    visibles, +0x4 frames desde el último, +0x8 frames por carácter, +0xC/+0xD/+0xE color, +0x10 color propio (0) o el
 *    de la celda (≠ 0), +0x14 sangría (columna tras un salto).
 *    print_shift_jis dibuja hasta el carácter +0x0 (incluido) con print_text_to_screen, 25 puntos por columna y 22
 *    columnas por línea; el último con el color con alfa (0xFF / +0x8 · +0x4: aparece poco a poco), los demás opacos
 *    (con color propio) o con el de la celda. Controles: 0x0A salto (columna = sangría), 0x20 media columna (x + 12),
 *    '0'-'9' sangría = d y columna + d. fn_8009A62C y fn_8009A350 crean el estado (este con +0x8 = n / caracteres del
 *    texto de la celda i), fn_8009A420 lo avanza un frame y fn_8009A4B8 lo deja con todo visible.
 *  - fn_8009BF84: indicación de botón del entrenamiento (icono de la textura 0xD según +0xEC y su texto según +0xF0).
 *  - fn_8009E29C (vacía) y fn_8009E2A0: historial de botones del entrenamiento (tipo especial 6 de la celda): con la
 *    escena en el modo 4 y botones pulsados en el mando +0xEC, cada botón empuja una celda nueva (fn_8009E840 baja las
 *    anteriores y fn_8009E9E0 crea la nueva en el anillo de 32 celdas de get_lpCTD(), con el índice en tex[+0xF0]);
 *    sin pulsar, a los 120 frames se desvanecen. Con el bit 0x800000 de la escena se vacían las 32 celdas.
 *  - fn_8009F178: recorte vertical de ±(+0xF0 / 2) alrededor de +0xEC y la textura de la celda (fn_8009F320 si +0x8 es
 *    5, si no fn_8009F5F0); fn_8009F320 es fn_8009F5F0 con fn_80082364 (sin C del port, code_8007f7e0.c) en lugar de
 *    fn_800824EC. */
extern u8 lbl_80222EB0[0x100];     /* mandos: 4 bloques de 0x40 B; +0x28 = botones pulsados en el frame */
extern u8 lbl_802018E8[];          /* .rodata: textos de botón (+0x2F8 «スキップ», +0x304 «キャンセル», +0x310
                                    * «カラー変更») */
extern char lbl_8027949C[8];       /* .sdata2: «決定» */
extern char lbl_802794A4[8];       /* .sdata2: «戻る» */
extern const gf32 lbl_80279478;    /* 1.0 */
extern const gf32 lbl_80279498;    /* 12.0 */
extern const gf32 lbl_802795D0;    /* 380.0 */
void print_text_to_screen(s32 x, s32 y, s32 w, s32 h, u32 rgba, char* fmt, ...);
void fn_800828E8(s16 x0, s16 x1, s16 y0, s16 y1);
void fn_80082364(u16 tex, s16 x, s16 y, s32 rot, u32 rgba, s16 w, s16 h, u32 uv); /* sin C del port */
void print_shift_jis(void* seq, s32 x, s32 y, s32 w, s32 h, void* rgba, void* text, s32 off, s32 unused);
void fn_8009A350(void* seq, s32 i, s32 n, s32 a, s32 b, s32 off);
void fn_8009A420(void* seq, void* text, s32 off);
void fn_8009A4B8(void* seq, void* text, s32 off);
void fn_8009A62C(void* seq, s32 a, s32 b, s32 off, s32 c);
void fn_8009BF84(void* p, f32 sx, f32 sy, f32 rot);
void fn_8009E29C(void* c);
void fn_8009E2A0(void* c);
void fn_8009E840(void* c, void* ctd);
void fn_8009E9E0(void* c, void* ctd, s32 unused, u32 id, s32 a, s32 b);
void fn_8009F178(void* p, f32 sx, f32 sy, f32 rot);
void fn_8009F320(void* p, f32 sx, f32 sy, f32 rot);

/* ¿es p[3] el primer byte de un carácter Shift-JIS de dos bytes? (cmplwi 0x80/0x9F/0xE0) */
static int sj_lead(u8 b) {
    return (b >= 0x80 && b <= 0x9F) || b >= 0xE0;
}

/* estado del escritor: script del hilo ([[seq+0x14]+0x5C]) + off, en u32 como el add del asm */
static u8* sj_state(void* seq, s32 off) {
    return DP(u8, U32AT(DP(u8, U32AT(seq, 0x14)), 0x5C) + (u32)off);
}

/* caracteres Shift-JIS del texto (el primero se mira antes que el fin) */
static s32 sj_count(u8* p) {
    s32 n = 0;

    do {
        if (sj_lead(p[3])) n++;
        p += 4;
    } while (S32AT(p, 0x0) != 0x1A);
    return n;
}

void print_shift_jis(void* seq, s32 x, s32 y, s32 w, s32 h, void* rgba, void* text, s32 off, s32 unused) {
    u8* p = (u8*)text;
    u8* st;
    u8 cb[4];
    u32 full, opaque, dy = 0, col = 0;
    s32 x0 = x;
    s32 i = 0;
    char buf[4];

    (void)unused; /* el asm solo lee r3-r10 */
    if (text == NULL) return;
    if (off == 0) return;
    st = sj_state(seq, off);
    if (S32AT(st, 0x10) == 0) {
        cb[0] = U8AT(st, 0xC);
        cb[1] = U8AT(st, 0xD);
        cb[2] = U8AT(st, 0xE);
        cb[3] = (u8)((u32)PPC_DIVW(0xFF, S32AT(st, 0x8)) * (u32)S32AT(st, 0x4));
    } else {
        cb[0] = ((u8*)rgba)[0];
        cb[1] = ((u8*)rgba)[1];
        cb[2] = ((u8*)rgba)[2];
        cb[3] = ((u8*)rgba)[3];
    }
    full = ((u32)cb[0] << 24) | ((u32)cb[1] << 16) | ((u32)cb[2] << 8) | cb[3];
    opaque = ((u32)cb[0] << 24) | ((u32)cb[1] << 16) | ((u32)cb[2] << 8) | 0xFF;
    do {
        u8 b = p[3];

        if (sj_lead(b)) {
            u32 c;

            buf[0] = (char)b;
            buf[1] = (char)p[2];
            buf[2] = 0;
            if (i == S32AT(st, 0x0)) {
                c = full;
            } else if (S32AT(st, 0x10) == 0) {
                c = opaque;
            } else {
                c = full;
            }
            print_text_to_screen((s32)((u32)x + col * 0x19), (s32)((u32)y + dy), w, h, c, buf);
            col++;
            if (col == 0x16) {
                col = (u32)S32AT(st, 0x14);
                x = x0;
                dy += 0x19;
            }
            i++;
        } else {
            switch (b) {
            case 0x0A: /* salto de línea */
                col = (u32)S32AT(st, 0x14);
                x = x0;
                dy += 0x19;
                break;
            case 0x20: /* media columna */
                x = (s32)((u32)x + 0xC);
                break;
            case '0': case '1': case '2': case '3': case '4':
            case '5': case '6': case '7': case '8': case '9': /* sangría */
                S32AT(st, 0x14) = b - '0';
                col += (u32)(b - '0');
                break;
            default:
                break;
            }
        }
        p += 4;
        if (i > S32AT(st, 0x0)) return;
    } while (S32AT(p, 0x0) != 0x1A);
}

void fn_8009A350(void* seq, s32 i, s32 n, s32 a, s32 b, s32 off) {
    _TCGCELLDATA* ctd;
    u8* st;
    u32 t;

    if (off == 0) return;
    st = sj_state(seq, off);
    ctd = get_lpCTD();
    S32AT(st, 0x0) = 0;
    S32AT(st, 0x4) = 0;
    S32AT(st, 0xC) = a;
    S32AT(st, 0x10) = b;
    S32AT(st, 0x14) = 0;
    t = U32AT(DP(u8, U32AT(ctd, 0x8) + (u32)i * 0xF4), 0xA0);
    if (t == 0) return;
    S32AT(st, 0x8) = PPC_DIVW(n, sj_count(sj_state(seq, (s32)t)));
}

void fn_8009A420(void* seq, void* text, s32 off) {
    u8* st;

    if (text == NULL) return;
    if (off == 0) return;
    st = sj_state(seq, off);
    if (sj_count((u8*)text) <= S32AT(st, 0x0)) return;
    S32AT(st, 0x4) = S32AT(st, 0x4) + 1;
    if (S32AT(st, 0x4) < S32AT(st, 0x8)) return;
    S32AT(st, 0x0) = S32AT(st, 0x0) + 1;
    S32AT(st, 0x4) = 0;
}

void fn_8009A4B8(void* seq, void* text, s32 off) {
    u8* p = (u8*)text;
    u8* st;

    if (text == NULL) return;
    if (off == 0) return;
    st = sj_state(seq, off);
    S32AT(st, 0x0) = 0;
    S32AT(st, 0x4) = S32AT(st, 0x8);
    do {
        if (sj_lead(p[3])) S32AT(st, 0x0) = S32AT(st, 0x0) + 1;
        p += 4;
    } while (S32AT(p, 0x0) != 0x1A);
}

void fn_8009A62C(void* seq, s32 a, s32 b, s32 off, s32 c) {
    u8* st;

    if (off == 0) return;
    st = sj_state(seq, off);
    S32AT(st, 0x0) = 0;
    S32AT(st, 0x4) = 0;
    S32AT(st, 0x8) = a;
    S32AT(st, 0xC) = b;
    S32AT(st, 0x10) = c;
    S32AT(st, 0x14) = 0;
}

/* RKO (16/10/26 16:10) — T5.67 (rev-texto): los demás ayudantes del escritor que llama el grupo 0x3F (code_800c5edc.c,
 * subopcodes 01-04, 06, 07 y 09), desde el asm; con el grupo en C seguían en stub (el 04 daba siempre «sin acabar»).
 *  - fn_8009A044: caracteres Shift-JIS del texto en script + off (0 con off 0); r5 no se lee.
 *  - fn_8009A528: ¿texto escrito entero? 1 con text u off a 0; si no, caracteres de text ≤ +0x0 del estado (con signo:
 *    srwi/srawi/subfc/adde).
 *  - fn_8009A5A4/5C0/5DC/5F8/614: +0x10/+0xC/+0x8/+0x4/+0x0 del estado = v (nada con off 0). */
s32 fn_8009A044(void* seq, s32 off, s32 z);
s32 fn_8009A528(void* seq, void* text, s32 off);
void fn_8009A5A4(void* seq, s32 v, s32 off);
void fn_8009A5C0(void* seq, s32 v, s32 off);
void fn_8009A5DC(void* seq, s32 v, s32 off);
void fn_8009A5F8(void* seq, s32 v, s32 off);
void fn_8009A614(void* seq, s32 v, s32 off);

s32 fn_8009A044(void* seq, s32 off, s32 z) {
    (void)z;
    if (off == 0) return 0;
    return sj_count(sj_state(seq, off));
}

s32 fn_8009A528(void* seq, void* text, s32 off) {
    u8* st;

    if (text == NULL) return 1;
    if (off == 0) return 1;
    st = sj_state(seq, off);
    return sj_count((u8*)text) <= S32AT(st, 0x0);
}

void fn_8009A5A4(void* seq, s32 v, s32 off) {
    if (off == 0) return;
    S32AT(sj_state(seq, off), 0x10) = v;
}

void fn_8009A5C0(void* seq, s32 v, s32 off) {
    if (off == 0) return;
    S32AT(sj_state(seq, off), 0xC) = v;
}

void fn_8009A5DC(void* seq, s32 v, s32 off) {
    if (off == 0) return;
    S32AT(sj_state(seq, off), 0x8) = v;
}

void fn_8009A5F8(void* seq, s32 v, s32 off) {
    if (off == 0) return;
    S32AT(sj_state(seq, off), 0x4) = v;
}

void fn_8009A614(void* seq, s32 v, s32 off) {
    if (off == 0) return;
    S32AT(sj_state(seq, off), 0x0) = v;
}

/* Indicación de botón: icono (textura 0xD, capa 5) en (+0x3C, +0x40) con el aspecto que da +0xEC (0-5: botones de
 * 32 × 32; 6 y 7: de 58 × 26 y 38 × 26) y, según +0xF0, su texto a 24 puntos en (x + ancho/2, y - 12) con el color de
 * +0xC0. Con +0xEC > 7, el asm pasa a fn_80084C84 tres registros sin iniciar (r27-r29 del llamador): el port usa 0, como
 * el arnés de ppcdiff. sx y sy no se leen. */
void fn_8009BF84(void* p, f32 sx, f32 sy, f32 rot) {
    u8* c = (u8*)p;
    u32 a = 0, b = 0, d = 0; /* r29, r28, r27 */
    s32 w = 0x20;
    s32 h = 0x20;
    char* s;

    (void)sx;
    (void)sy;
    switch (U32AT(c, 0xEC)) {
    case 0:
        a = 0; b = 0; d = 0;
        break;
    case 1:
        a = 1; b = 0; d = 1;
        break;
    case 2:
        a = 3; b = 0; d = 3;
        break;
    case 3:
        a = 4; b = 0; d = 4;
        break;
    case 4:
        a = 6; b = 0; d = 6;
        break;
    case 5:
        a = 5; b = 0; d = 5;
        break;
    case 6:
        a = 0; b = 3; d = 0;
        w = 0x3A;
        h = 0x1A;
        break;
    case 7:
        a = 0; b = 1; d = 0;
        w = 0x26;
        h = 0x1A;
        break;
    default:
        break;
    }
    init_tpl2(0xD, 5);
    fn_80084C0C(0);
    fn_80084C84((u8)b, (u8)a, (u8)d);
    fn_80084BB4(PPC_FCTIWZ(F32AT(c, 0x3C)), PPC_FCTIWZ(F32AT(c, 0x40)));
    set_tex_stretch((s16)w, (s16)h);
    fn_80084AB0(lbl_80279478.v);
    fn_800849F4(0x800, rot);
    set_rgba(U32AT(c, 0xC0));
    fn_800849C0();
    switch (S32AT(c, 0xF0)) {
    case 0:
        s = (char*)lbl_802018E8 + 0x2F8;
        break;
    case 1:
        s = (char*)lbl_802018E8 + 0x304;
        break;
    case 2:
        s = lbl_8027949C;
        break;
    case 3:
        s = lbl_802794A4;
        break;
    case 4:
        s = (char*)lbl_802018E8 + 0x310;
        break;
    default:
        return;
    }
    print_text_to_screen(PPC_FCTIWZ(PPC_FADDS(F32AT(c, 0x3C), (f32)(w >> 1))),
                         PPC_FCTIWZ(PPC_FSUBS(F32AT(c, 0x40), lbl_80279498.v)), 0x18, 0x18, U32AT(c, 0xC0), s);
}

/* tipo especial 6, dibujo: nada (blr) */
void fn_8009E29C(void* c) {
    (void)c;
}

/* celda o del anillo (las celdas de get_lpCTD(), 0xF4 B): el asm relee ctd->cells antes de cada acceso. GCC avisa con
 * -Warray-bounds de que DP() puede dar NULL (falso positivo, regla de T5.32): solo en el port */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Warray-bounds"
#define HB_CELL(ctd, o) DP(u8, U32AT(ctd, 0x8) + (o))
/* palabra k (desplazamiento en bytes) de ctd->tex (índices del anillo por +0xF0), en u32 como el lwzx del asm */
#define HB_TEX(ctd, k) (DP(gu32, U32AT(ctd, 0x0) + (k))->v)

/* vaciar las 32 celdas del anillo */
static void hb_clear(u8* ctd) {
    u32 o;
    s32 i;

    for (i = 0, o = 0; i < 0x20; i++, o += 0xF4) {
        S32AT(HB_CELL(ctd, o), 0x4) = -1;
        S32AT(HB_CELL(ctd, o), 0x8) = 0;
        S32AT(HB_CELL(ctd, o), 0xC) = 0;
        S32AT(HB_CELL(ctd, o), 0x10) = 0;
        S32AT(HB_CELL(ctd, o), 0x14) = 0;
        S32AT(HB_CELL(ctd, o), 0x18) = -1;
        S32AT(HB_CELL(ctd, o), 0x1C) = 0;
        S32AT(HB_CELL(ctd, o), 0x20) = 0;
        S32AT(HB_CELL(ctd, o), 0xC0) = -1;
        F32AT(HB_CELL(ctd, o), 0x64) = lbl_8027948C.v;
        S32AT(HB_CELL(ctd, o), 0x98) = 100;
        S32AT(HB_CELL(ctd, o), 0x9C) = 100;
    }
}

/* una celda nueva por botón: bajan las anteriores y entra la del icono id (aspecto a, giro b) */
static void hb_push(u8* c, u8* ctd, u32 id, s32 a, s32 b) {
    fn_8009E840(c, ctd);
    fn_8009E9E0(c, ctd, 0, id, a, b);
}

/* tipo especial 6, actualización: historial de botones del mando +0xEC (ver arriba). +0x28 = frames sin pulsar (-1 =
 * ya desvanecido), +0x2C = 1 si hay que vaciar el anillo con la próxima pulsación. Los botones se leen antes de mirar
 * la escena, como el asm. */
void fn_8009E2A0(void* p) {
    u8* c = (u8*)p;
    u8* ctd = (u8*)get_lpCTD();
    u32 btn = DP(gu32, GADDR(lbl_80222EB0) + ((u32)S32AT(c, 0xEC) << 6) + 0x28)->v;
    u8* sc;

    if (lbl_802261D8.sceneWork == 0) return;
    sc = DP(u8, lbl_802261D8.sceneWork);
    if (U32AT(sc, 0x0) & 0x800000) {
        hb_clear(ctd);
        return;
    }
    if (btn != 0 && S32AT(sc, 0x8) == 4) {
        if (S32AT(c, 0x2C) == 1) {
            S32AT(c, 0x2C) = 0;
            hb_clear(ctd);
        }
        if (btn & 0x40000) hb_push(c, ctd, 0x0D000007, 7, 0x10E);
        if (btn & 0x80000) hb_push(c, ctd, 0x0D000007, 7, 0x5A);
        if (btn & 0x10000) hb_push(c, ctd, 0x0D000007, 7, 0);
        if (btn & 0x20000) hb_push(c, ctd, 0x0D000007, 7, 0xB4);
        if (btn & 0x100) hb_push(c, ctd, 0x0D000000, 0, 0);
        if (btn & 0x200) hb_push(c, ctd, 0x0D000001, 1, 0);
        if (btn & 0x400) hb_push(c, ctd, 0x0D000003, 3, 0);
        if (btn & 0x800) hb_push(c, ctd, 0x0D000004, 4, 0);
        if (btn & 0x20) hb_push(c, ctd, 0x0D000006, 6, 0);
        if (btn & 0x40) hb_push(c, ctd, 0x0D000005, 5, 0);
        if ((lbl_802261D8.flags8 & 0x40000000) && (btn & 0x10)) hb_push(c, ctd, 0x0D010000, 0, 0);
        S32AT(c, 0x28) = 0;
        return;
    }
    if (S32AT(c, 0x28) != -1) S32AT(c, 0x28) = S32AT(c, 0x28) + 1;
    if (S32AT(c, 0x28) == 0x78) {
        u32 o;
        s32 i;

        S32AT(c, 0x28) = -1;
        S32AT(c, 0x2C) = 1;
        for (i = 0, o = 0; i < 0x20; i++, o += 0xF4) {
            if (S32AT(HB_CELL(ctd, o), 0xEC) < 0x13) { /* las que no se están desvaneciendo ya */
                S32AT(HB_CELL(ctd, o), 0xA4) = 1;
                S32AT(HB_CELL(ctd, o), 0xB0) = 0;
                S32AT(HB_CELL(ctd, o), 0xB4) = 0xFF;
                S32AT(HB_CELL(ctd, o), 0xAC) = 0xF;
                S32AT(HB_CELL(ctd, o), 0xA8) = 0;
                S32AT(HB_CELL(ctd, o), 0xBC) = -0x100;
                S32AT(HB_CELL(ctd, o), 0xB8) = -1;
            }
        }
        HB_TEX(ctd, (u32)S32AT(c, 0xF0) << 2) = 0;
    }
}

/* empuje del anillo: tex[+0xF0] avanza (módulo 32) y cada celda desde la nueva cabeza hasta la anterior a ella
 * (módulo 32) baja un puesto: +0xEC + 1 (a la 0x13 empieza a desvanecerse en 5 frames), movimiento 8 de (+0x34, +0x38)
 * a (33·puesto, 380) en 5 frames */
void fn_8009E840(void* p, void* q) {
    u8* c = (u8*)p;
    u8* ctd = (u8*)q;
    u32 k, j, end;

    k = (u32)S32AT(c, 0xF0) << 2;
    HB_TEX(ctd, k) = HB_TEX(ctd, k) + 1;
    k = (u32)S32AT(c, 0xF0) << 2;
    HB_TEX(ctd, k) = HB_TEX(ctd, k) & 0x1F;
    k = (u32)S32AT(c, 0xF0) << 2;
    j = HB_TEX(ctd, k);
    end = (j - 1) & 0x1F;
    while (end != j) {
        u32 o = j * 0xF4;

        S32AT(HB_CELL(ctd, o), 0xEC) = S32AT(HB_CELL(ctd, o), 0xEC) + 1;
        if (S32AT(HB_CELL(ctd, o), 0xEC) == 0x13) {
            u8* e = HB_CELL(ctd, o); /* el asm usa la misma base para +0xA4 que para la comparación */

            S32AT(e, 0xA4) = 1;
            S32AT(HB_CELL(ctd, o), 0xB0) = 0;
            S32AT(HB_CELL(ctd, o), 0xB4) = 0xFF;
            S32AT(HB_CELL(ctd, o), 0xAC) = 5;
            S32AT(HB_CELL(ctd, o), 0xA8) = 0;
            S32AT(HB_CELL(ctd, o), 0xBC) = -0x100;
            U32AT(HB_CELL(ctd, o), 0xB8) = U32AT(HB_CELL(ctd, o), 0xC0);
        }
        j = (j + 1) & 0x1F;
        U32AT(HB_CELL(ctd, o), 0x44) = U32AT(HB_CELL(ctd, o), 0x34); /* lfs/stfs: copia de los bits */
        U32AT(HB_CELL(ctd, o), 0x48) = U32AT(HB_CELL(ctd, o), 0x38);
        {
            u8* e = HB_CELL(ctd, o);

            F32AT(e, 0x4C) = (f32)(s32)((u32)S32AT(e, 0xEC) * 0x21);
        }
        F32AT(HB_CELL(ctd, o), 0x50) = lbl_802795D0.v;
        S32AT(HB_CELL(ctd, o), 0x2C) = 5;
        S32AT(HB_CELL(ctd, o), 0x28) = 0;
        S32AT(HB_CELL(ctd, o), 0x1C) = 8;
    }
}

/* celda nueva en la cabeza del anillo (tex[+0xF0] - 1, módulo 32): textura id, aspecto a, tipo 3, puesto 1, movimiento 8
 * de (0, 380) a (32, 380) en 5 frames, color -0x100 que se funde desde -1 en 5 frames y giro b. El tercer argumento no
 * se lee (r5 se pisa antes). */
void fn_8009E9E0(void* p, void* q, s32 unused, u32 id, s32 a, s32 b) {
    u8* c = (u8*)p;
    u8* ctd = (u8*)q;
    f32 rot = (f32)b;
    u32 o;

    (void)unused;
    o = ((HB_TEX(ctd, (u32)S32AT(c, 0xF0) << 2) - 1) & 0x1F) * 0xF4;
    S32AT(HB_CELL(ctd, o), 0xEC) = 1;
    U32AT(HB_CELL(ctd, o), 0x4) = id;
    S32AT(HB_CELL(ctd, o), 0xC) = a;
    S32AT(HB_CELL(ctd, o), 0x8) = 3;
    F32AT(HB_CELL(ctd, o), 0x34) = lbl_8027948C.v;
    F32AT(HB_CELL(ctd, o), 0x38) = lbl_802795D0.v;
    U32AT(HB_CELL(ctd, o), 0x44) = U32AT(HB_CELL(ctd, o), 0x34); /* lfs/stfs: copia de los bits */
    U32AT(HB_CELL(ctd, o), 0x48) = U32AT(HB_CELL(ctd, o), 0x38);
    {
        u8* e = HB_CELL(ctd, o);

        F32AT(e, 0x4C) = (f32)(s32)((u32)S32AT(e, 0xEC) << 5);
    }
    F32AT(HB_CELL(ctd, o), 0x50) = lbl_802795D0.v;
    S32AT(HB_CELL(ctd, o), 0x2C) = 5;
    S32AT(HB_CELL(ctd, o), 0x28) = 0;
    S32AT(HB_CELL(ctd, o), 0x1C) = 8;
    S32AT(HB_CELL(ctd, o), 0xC0) = -0x100;
    S32AT(HB_CELL(ctd, o), 0xA4) = 1;
    S32AT(HB_CELL(ctd, o), 0xB0) = 0;
    S32AT(HB_CELL(ctd, o), 0xB4) = 0xFF;
    S32AT(HB_CELL(ctd, o), 0xAC) = 5;
    S32AT(HB_CELL(ctd, o), 0xA8) = 0;
    S32AT(HB_CELL(ctd, o), 0xBC) = -1;
    U32AT(HB_CELL(ctd, o), 0xB8) = U32AT(HB_CELL(ctd, o), 0xC0);
    F32AT(HB_CELL(ctd, o), 0x64) = rot;
}
#undef HB_CELL
#undef HB_TEX
#pragma GCC diagnostic pop

void fn_8009F178(void* p, f32 sx, f32 sy, f32 rot) {
    u8* c = (u8*)p;
    s32 v, e;

    if (S32AT(c, 0x4) == -1) return;
    v = S32AT(c, 0xF0) / 2; /* srwi/add/srawi: división con signo hacia cero */
    e = S32AT(c, 0xEC);
    fn_800828E8(0, 0x280, (s16)((u32)e - (u32)v), (s16)((u32)e + (u32)v));
    if (S32AT(c, 0x8) == 5) {
        fn_8009F320(c, sx, sy, rot);
    } else {
        fn_8009F5F0(c, sx, sy, rot);
    }
    fn_800828E8(0, 0x280, 0, 0x1E0);
}

/* como fn_8009F5F0 (mismo asm salvo el callee), con fmuls/fadds/fsubs del asm */
void fn_8009F320(void* p, f32 sx, f32 sy, f32 rot) {
    TcgCell* c = (TcgCell*)p;
    s32 v = c->unk4;
    u32 tex, img, lo, m;
    u32 fl = 0;
    u8* im;
    f32 w, h;

    if (v == -1) return;
    tex = (u32)v >> 24;
    img = ((u32)v >> 16) & 0xFF;
    lo = (u32)v & 0xFFFF;
    im = DP(u8, ((gu32*)get_texture_by_id((u16)tex))[img + 1].v);
    w = (f32)(s16)U32AT(im, 0xC);
    h = (f32)(s16)U32AT(im, 0x10);
    if (sx == sy) { /* fcmpu + bne */
        switch (c->unk10) {
        case 1:
            w = PPC_FMULS(w, lbl_802795B0.v);
            break;
        case 2:
            h = PPC_FMULS(h, lbl_802795B0.v);
            break;
        case 3:
            w = PPC_FMULS(w, lbl_802795B0.v);
            h = PPC_FMULS(h, lbl_802795B0.v);
            break;
        }
        w = PPC_FMULS(w, sx);
        h = PPC_FMULS(h, sx);
    } else {
        switch (c->unk10) {
        case 0:
            w = PPC_FMULS(w, sx);
            h = PPC_FMULS(h, sy);
            break;
        case 1:
            w = PPC_FMULS(w, -sx);
            h = PPC_FMULS(h, -sy);
            break;
        case 2:
            w = PPC_FMULS(w, sx);
            h = PPC_FMULS(h, -sy);
            break;
        case 3:
            w = PPC_FMULS(w, -sx);
            h = PPC_FMULS(h, -sy);
            break;
        }
    }
    while (rot < lbl_802795E0.v) rot = PPC_FADDS(rot, lbl_802795DC.v);
    while (rot > lbl_802795DC.v) rot = PPC_FSUBS(rot, lbl_802795DC.v);
    m = (u32)c->unkC;
    if (m & 0x400) fl |= 0x8000;
    switch (m & 0x300) {
    case 0x100:
        fn_80082FC4((u8)(fl | 0x26));
        break;
    case 0x200:
        fn_80082FC4((u8)(fl | 0x46));
        break;
    case 0x300:
        fn_80082FC4((u8)(fl | 0x36));
        break;
    default:
        fn_80082FC4((u8)fl);
        break;
    }
    fn_80082364((u16)tex, (s16)PPC_FCTIWZ(c->unk3C), (s16)PPC_FCTIWZ(c->unk40),
                PPC_FCTIWZ(PPC_FMULS(lbl_802794F0.v, rot)), (u32)c->unkC0, (s16)PPC_FCTIWZ(w), (s16)PPC_FCTIWZ(h),
                ((lo & 0xFF) << 8) | (img << 16) | ((u32)c->unkC & 0xFF));
    fn_80082FC4(0);
}

/* RKO (16/10/26 18:16) — T5.68: print_score_attack_score (tipo de celda del marcador; 7902 llamadas en vscom con mando), desde el
 * asm: la puntuación con sprintf("%07d") (en el modo de combate 3, la suma de las de los jugadores 0 y 1, +0x17C y
 * +0x438 de GameCfg; si no, la del jugador c+0xEC) y un dígito por columna con print_text_to_screen("%d"), desde el
 * primero que no es '0' (el séptimo siempre). x empieza en c+0x3C · sx (con c+0xF0 = 1, c+0x3C − 72 · sx, fnmsubs) y
 * avanza 16 · sx por columna (también en las que no se dibujan); y = c+0x40 − 24; 24 × 24 y el color c+0xC0. El asm
 * solo lee sx (f1); sy y rot son los de la firma de los dibujos de celda de tcg_upd.c. */
extern char lbl_802795C4[8];      /* .sdata2: "%07d" */
extern char lbl_802795CC[4];      /* .sdata2: "%d" */
extern const gf32 lbl_802795C0;   /* 72.0 */
extern const gf32 lbl_80279588;   /* 16.0 */
extern const gf32 lbl_802794EC;   /* 24.0 */
/* RKO (22/10/26 11:00) — T5.73: el sprintf de MSL (port/src/os/osreport.c), no el del host (ADR 005) */
int msl_sprintf(char* s, const char* fmt, ...);
void print_score_attack_score(void* p, f32 sx, f32 sy, f32 rot);

void print_score_attack_score(void* p, f32 sx, f32 sy, f32 rot) {
    u8* c = (u8*)p;
    u32 g = GADDR(&lbl_802261D8);
    char buf[0x10];
    f32 x, dx;
    s32 i, on = 0;

    (void)sy;
    (void)rot;
    if (S32AT(c, 0xF0) == 1) {
        x = PPC_FNMSUBS(lbl_802795C0.v, sx, F32AT(c, 0x3C));
    } else {
        x = PPC_FMULS(F32AT(c, 0x3C), sx);
    }
    if (DP(gs32, g + 0x14)->v == 3) {
        msl_sprintf(buf, lbl_802795C4, (s32)(DP(gu32, g + 0x17C)->v + DP(gu32, g + 0x438)->v));
    } else {
        msl_sprintf(buf, lbl_802795C4, DP(gs32, g + U32AT(c, 0xEC) * 0x2BCu + 0x17C)->v);
    }
    dx = PPC_FMULS(lbl_80279588.v, sx);
    for (i = 0; i < 7; i++) {
        s32 d = (s32)(s8)buf[i] - 0x30;

        if (i == 6) {
            on = 1;
        } else if (on == 0 && d != 0) {
            on = 1;
        }
        if (on == 1) {
            print_text_to_screen(PPC_FCTIWZ(x), PPC_FCTIWZ(PPC_FSUBS(F32AT(c, 0x40), lbl_802794EC.v)), 0x18, 0x18,
                                 U32AT(c, 0xC0), lbl_802795CC, d);
        }
        x = PPC_FADDS(x, dx);
    }
}

/* RKO (29/10/26 11:09) — T5.77 (P2): las tareas de ロード y セーブ del menú de la tarjeta (0x40/0C y 0x40/0B de seq5.c), desde el
 * asm de GNT4 (SCON4 no parchea 0x8009B514-0x8009B7DC; cmpver: iguales en las dos versiones). fn_8009B514(a, var) y
 * fn_8009B58C(a, var) crean una tarea de prioridad 0xF (fn_8009B704 y fn_8009B604) con 0xC B de trabajo: +0x0 estado
 * (0), +0x4 = a (bits de la orden) y +0x8 = la dirección de la variable del script que la tarea pone a 1 al acabar
 * (el asm devuelve el trabajo en r3; seq5.c no lo usa). Cada tarea, sin mensaje (msg == 0): estado 0 → comprobación
 * fn_800908C8(0, 0) (con y sin el bit 0 de a llama igual, como el asm); en fn_8009B604, sin el bit 0 y con el bit 4,
 * fn_800907E0(0x800), y después fn_800907E0(0x10000); fn_80089308 (parámetros del fichero), estado 1 y, en el mismo
 * frame, el estado 1: espera a que fn_80089244 (la bomba de la máquina de la tarjeta) devuelva 0 → estado 0xF0. En
 * 0xF0 (fn_8009B604 pasa antes por 0xF1 en el mismo frame) y 0xF1: estado -1, cierre call_zz_80090800_, *var = 1 y
 * TskFree. Con fn_80089244 en stub (tarjeta en F8) la tarea acaba al 2.º frame sin haber tocado la tarjeta. */
s32 fn_8009B604(void* tp, u32 msg);
s32 fn_8009B704(void* tp, u32 msg);
void fn_8009B514(s32 a, void* var);
void fn_8009B58C(s32 a, void* var);

void fn_8009B514(s32 a, void* var) {
    u8* t = (u8*)TskSetPrevMalloc(0xF, GFNP(fn_8009B704), 0xC);

    if (t == NULL) return;
    memset(t, 0, 0xC);
    S32AT(t, 0x0) = 0;
    S32AT(t, 0x4) = a;
    U32AT(t, 0x8) = GADDR(var);
}

void fn_8009B58C(s32 a, void* var) {
    u8* t = (u8*)TskSetPrevMalloc(0xF, GFNP(fn_8009B604), 0xC);

    if (t == NULL) return;
    memset(t, 0, 0xC);
    S32AT(t, 0x0) = 0;
    S32AT(t, 0x4) = a;
    U32AT(t, 0x8) = GADDR(var);
}

s32 fn_8009B604(void* tp, u32 msg) {
    u8* t = tp;

    if (msg != 0) return 0;
    switch (S32AT(t, 0x0)) {
    case 0:
        if (U32AT(t, 0x4) & 1) {
            fn_800908C8(0, 0);
        } else {
            fn_800908C8(0, 0);
            if (U32AT(t, 0x4) & 0x10) fn_800907E0(0x800);
        }
        fn_800907E0(0x10000);
        fn_80089308();
        S32AT(t, 0x0) = 1;
        /* sigue */
    case 1:
        if (fn_80089244() == 0) S32AT(t, 0x0) = 0xF0;
        break;
    case 0xF0:
        S32AT(t, 0x0) = 0xF1;
        /* sigue */
    case 0xF1:
        S32AT(t, 0x0) = -1;
        call_zz_80090800_();
        U32AT(DP(u8, U32AT(t, 0x8)), 0x0) = 1;
        TskFree(t);
        break;
    default:
        break;
    }
    return 0;
}

s32 fn_8009B704(void* tp, u32 msg) {
    u8* t = tp;

    if (msg != 0) return 0;
    switch (S32AT(t, 0x0)) {
    case 0:
        if (U32AT(t, 0x4) & 1) {
            fn_800908C8(0, 0);
        } else {
            fn_800908C8(0, 0);
        }
        fn_80089308();
        S32AT(t, 0x0) = 1;
        /* sigue */
    case 1:
        if (fn_80089244() == 0) S32AT(t, 0x0) = 0xF0;
        break;
    case 0xF0:
    case 0xF1:
        S32AT(t, 0x0) = -1;
        call_zz_80090800_();
        U32AT(DP(u8, U32AT(t, 0x8)), 0x0) = 1;
        TskFree(t);
        break;
    default:
        break;
    }
    return 0;
}

/* RKO (29/10/26 17:16) — T5.78 (P3): proceso de la cámara de los menús (fn_800A07F4 lo pone en su GObj), desde el asm. Datos del GObj
 * (0x14 B): +0x4 giro del modelo (unidades de 0x10000 por vuelta), +0x8 distancia, +0xC personaje para el que se calcularon,
 * +0x10 divisor de la altura. Con el personaje de fn_8002E638(0) y su modelo (+0x110):
 *  - si cambió de personaje: giro 0, distancia 10 y divisor según el personaje (tabla de salto jumptable_8020DC44: 0x00-0x29;
 *    fuera, 13); los personajes 6 y 0x24 van a distancia 3 (también r27, la «distancia base», que vale 10 si no);
 *  - con el bit 0x10000000 de +0x148 (modelo con giro propio): +0xC = personaje, +0x1B0 = fn_800654B4 y +0x1AC = fn_80041FF8;
 *    L/R del mando 0 o 1 (+0x24/+0x64 de lbl_80222EB0, bits 0x400000/0x800000) giran ±182 y aplican el giro a los dos modelos
 *    (el del 0xB también, si existe); posición (0,5 − d/22, +0x174 − (d − base)/div si div > 0, d) desde la del modelo
 *    (+0x19C…); sin el bit: la de movement_set_chr con x = 0,5 − base/22 (entera) y z = base;
 *  - con el bit 0x800000 del personaje y el modelo del 0xB: este va 10 a la izquierda en el giro (0x40000000 de su +0x148: giro
 *    0; 0x20000000: no se mueve);
 *  - sombra (fn_8007ECD8 0x63, escala 20 × 20, color -1, textura 0x82) en (0,5 − d/22, mín(−9 − (d − base)/div, −9) − 0,5).
 * Sin personaje, +0xC = 0. Al final, siempre: ojo en (−2, 0, 64) y el interés a la altura 0 */
extern const gf32 lbl_80279618;   /* 20.0 (escala de la sombra, x) */
extern const gf32 lbl_8027961C;   /* 20.0 (y) */
extern const gf32 lbl_80279624;   /* 10.0 */
extern const gf32 lbl_80279628;   /* 16.0 */
extern const gf32 lbl_8027962C;   /* 15.0 */
extern const gf32 lbl_80279630;   /* 12.0 */
extern const gf32 lbl_80279634;   /* 11.0 */
extern const gf32 lbl_80279638;   /* 9.0 */
extern const gf32 lbl_8027963C;   /* 7.0 */
extern const gf32 lbl_80279640;   /* 6.0 */
extern const gf32 lbl_80279644;   /* 5.0 */
extern const gf32 lbl_80279648;   /* 13.0 */
extern const gf32 lbl_8027964C;   /* 3.0 */
extern const gf32 lbl_80279650;   /* 182.0 (paso de giro) */
extern const gf64 lbl_80279658;   /* 0.5 */
extern const gf32 lbl_80279660;   /* 22.0 */
extern const gf32 lbl_80279664;   /* -9.0 */
extern const gf32 lbl_80279668;   /* 80.0 */
extern const gf32 lbl_8027966C;   /* -2.0 */
extern u8 lbl_80222EB0[0x100];    /* bloques de mando de 0x40 B por puerto: +0x24 = botones del frame */
s32 fn_800654B4(u8* m);
s16 fn_80041FF8(u8* c, s32 a);
void fn_8006593C(void* m, s32 ang);
void fn_800655C4(u8* m, gf32* v);
void movement_set_chr(u8* m, gf32* v);
void HSD_CObjGetInterest(void* cobj, void* v);

/* gira el modelo del personaje c al ángulo del menú: ang − (c+0x1B0 − c+0x1AC) */
static void a08b8_giro(u8* c, f32 ang) {
    fn_8006593C(DP(void, U32AT(c, 0x110)), PPC_FCTIWZ(PPC_FSUBS(ang, (f32)(S32AT(c, 0x1B0) - S32AT(c, 0x1AC)))));
}

/* el modelo del 0xB, 10 a la izquierda en el giro del menú (o en el giro 0, o quieto) */
static void a08b8_otro(u8* c, u8* o, u8* d, gf32* v) {
    const gf32* tab = (const gf32*)GVP(f32, lbl_8027703C);
    u32 f;

    if (!(U32AT(c, 0x0) & 0x800000) || o == NULL || U32AT(o, 0x110) == 0) {
        return;
    }
    f = U32AT(o, 0x148);
    if (f & 0x40000000) {
        v[0].v = PPC_FMADDS(lbl_80279624.v, -tab[0].v, v[0].v);
        v[2].v = PPC_FMADDS(lbl_80279624.v, tab[0x1000].v, v[2].v);
    } else if (!(f & 0x20000000)) {
        s32 a = PPC_FCTIWZ(F32AT(d, 0x4));
        f32 s = ((const gf32*)((const u8*)tab + ((a + 2) & 0xFFFC)))->v;

        v[0].v = PPC_FMADDS(lbl_80279624.v, -s, v[0].v);
        v[2].v = PPC_FMADDS(lbl_80279624.v, ((const gf32*)((const u8*)tab + (((((a + 2) >> 2) + 0x1000) << 2) & 0xFFFC)))->v,
                            v[2].v);
    }
    fn_800655C4(DP(u8, U32AT(o, 0x110)), v);
}

void fn_800A08B8(HSD_GObj* gobj) {
    void* cobj = DP(void, gobj->hsd_obj);
    u8* d = DP(u8, gobj->user_data);
    u8* c = fn_8002E638(0);
    u8* o = fn_8002E638(0xB);
    s32 base = 10;              /* r27 */
    gf32 sc[2];                 /* sp+0x08 */
    gf32 v[3];                  /* sp+0x10 */

    if (c == NULL) {
        S32AT(d, 0xC) = 0;
    } else {
        if (S32AT(d, 0xC) != S32AT(c, 0x1C)) {
            F32AT(d, 0x4) = lbl_80279620.v;
            F32AT(d, 0x8) = lbl_80279624.v;
            switch ((u32)S32AT(c, 0x1C)) {
            case 4: case 7: case 8: case 9: case 14: case 15: case 38:
                F32AT(d, 0x10) = lbl_80279628.v;
                break;
            case 11: case 12: case 34: case 40:
                F32AT(d, 0x10) = lbl_8027962C.v;
                break;
            case 16:
                F32AT(d, 0x10) = lbl_80279630.v;
                break;
            case 10: case 18: case 33:
                F32AT(d, 0x10) = lbl_80279634.v;
                break;
            case 26: case 35:
                F32AT(d, 0x10) = lbl_80279638.v;
                break;
            case 2: case 22: case 27: case 29:
                F32AT(d, 0x10) = lbl_8027963C.v;
                break;
            case 3: case 5: case 13: case 19: case 21: case 28: case 31: case 32:
                F32AT(d, 0x10) = lbl_80279640.v;
                break;
            case 6: case 23: case 36: case 41:
                F32AT(d, 0x10) = lbl_80279644.v;
                break;
            default: /* 0, 1, 17, 20, 24, 25, 30, 37, 39 y > 0x29 */
                F32AT(d, 0x10) = lbl_80279648.v;
                break;
            }
        }
        if (S32AT(c, 0x1C) == 6 || S32AT(c, 0x1C) == 0x24) {
            base = 3;
            F32AT(d, 0x8) = lbl_8027964C.v;
        }
        if (U32AT(c, 0x110) != 0) {
            if (U32AT(c, 0x148) & 0x10000000) {
                S32AT(d, 0xC) = S32AT(c, 0x1C);
                S32AT(c, 0x1B0) = fn_800654B4(DP(u8, U32AT(c, 0x110)));
                S32AT(c, 0x1AC) = fn_80041FF8(c, S32AT(c, 0x1B0));
                if ((U32AT(lbl_80222EB0, 0x24) & 0x400000) || (U32AT(lbl_80222EB0, 0x64) & 0x400000)) {
                    F32AT(d, 0x4) = PPC_FADDS(F32AT(d, 0x4), lbl_80279650.v);
                    a08b8_giro(c, F32AT(d, 0x4));
                    if (o != NULL && U32AT(o, 0x110) != 0) {
                        a08b8_giro(o, F32AT(d, 0x4));
                    }
                }
                if ((U32AT(lbl_80222EB0, 0x24) & 0x800000) || (U32AT(lbl_80222EB0, 0x64) & 0x800000)) {
                    F32AT(d, 0x4) = PPC_FSUBS(F32AT(d, 0x4), lbl_80279650.v);
                    a08b8_giro(c, F32AT(d, 0x4));
                    if (o != NULL && U32AT(o, 0x110) != 0) {
                        a08b8_giro(o, F32AT(d, 0x4));
                    }
                }
                v[0].v = F32AT(c, 0x19C);   /* el asm copia la posición del modelo y pisa x y z */
                v[1].v = F32AT(c, 0x1A0);
                v[2].v = F32AT(c, 0x1A4);
                v[2].v = F32AT(d, 0x8);
                v[0].v = PPC_FRSP(lbl_80279658.v - (f64)PPC_FDIVS(F32AT(d, 0x8), lbl_80279660.v));
                if (F32AT(d, 0x10) > lbl_80279620.v) {
                    v[1].v = PPC_FSUBS(F32AT(c, 0x174),
                                       PPC_FDIVS(PPC_FSUBS(F32AT(d, 0x8), (f32)base), F32AT(d, 0x10)));
                }
                fn_800655C4(DP(u8, U32AT(c, 0x110)), v);
            } else {
                movement_set_chr(DP(u8, U32AT(c, 0x110)), v);
                v[2].v = (f32)base;
                v[0].v = PPC_FRSP(lbl_80279658.v - (f64)(base / 22));
                fn_800655C4(DP(u8, U32AT(c, 0x110)), v);
            }
            a08b8_otro(c, o, d, v);
            /* sombra */
            sc[0].v = lbl_80279618.v;
            sc[1].v = lbl_8027961C.v;
            {
                f32 dd = F32AT(d, 0x8);
                f32 y = PPC_FSUBS(lbl_80279664.v, PPC_FDIVS(PPC_FSUBS(dd, (f32)base), F32AT(d, 0x10)));
                f32 x = PPC_FDIVS(dd, lbl_80279660.v);

                v[2].v = dd;
                v[1].v = y;
                v[0].v = PPC_FRSP(lbl_80279658.v - (f64)x);
                if (y > lbl_80279664.v) {
                    v[1].v = lbl_80279664.v;
                }
                v[1].v = PPC_FRSP((f64)v[1].v - lbl_80279658.v);
            }
            fn_8007ECD8(0x63, (void*)v, (void*)sc, 0xFFFFFFFFu, 0x82, 0x60000, NULL, 0x214, lbl_80279668.v);
        }
    }
    v[0].v = lbl_8027966C.v;
    v[1].v = lbl_80279620.v;
    v[2].v = lbl_80279670.v;
    HSD_CObjSetEyePosition(cobj, (void*)v);
    HSD_CObjGetInterest(cobj, (void*)v);
    v[1].v = lbl_80279620.v;
    HSD_CObjSetInterest(cobj, (void*)v);
}

/* RKO (29/10/26 18:19) — T5.78 (P3): tipos especiales 15 y 10 de las celdas TCG (tcg_upd.c), desde el asm; los usan Extra → Sound Test
 * (15) y Extra → Nin's Files (10) de SCON4 (cmpver: iguales en las dos versiones, también los datos). */
extern const gf32 lbl_802794EC;   /* 24.0 */
extern char lbl_80279594[];       /* .sdata2: "%02d" */
extern const gf64 lbl_802795A0;   /* 18.8235 (píxeles por unidad del mundo, x) */
extern const gf32 lbl_802794C8;   /* 20.0 (ídem, y) */
extern const gf64 lbl_802795A8;   /* 17.0 */
extern const gf32 lbl_8027948C;   /* 0.0 */
extern const gf32 lbl_80279450;   /* 10.0 (escala del fondo del radar) */
extern const gf32 lbl_80279454;   /* 10.0 */
extern const gf32 lbl_80279498;   /* 12.0 */
extern const gf32 lbl_802795B4;   /* 10.0 */
extern const gf32 lbl_80279478;   /* 1.0 */
extern const gf32 lbl_802794F0;   /* 182.04445 (65536 / 360) */
extern const gf32 lbl_8027957C;   /* 0.5 */
extern const gf64 lbl_802795B8;   /* 0.8 */
/* code_8007a850.c: polígono de n vértices (la firma de seq12.c; el 9.º va en la pila) */
u32 fn_8007E478(void* v, void* c, void* uv, s32 x, s32 y, s32 n, u32 tex, u32 b, s32 flags);

/* tipo 15: número de dos cifras ("%02d") de la variable unkEC del script (get_lpCTD()->tex), 24 puntos por la escala, en la
 * posición de la celda y con su color */
void fn_8009DC7C(void* p, f32 sx, f32 sy, f32 rot) {
    u8* c = (u8*)p;
    _TCGCELLDATA* cd = get_lpCTD();

    (void)rot;
    print_text_to_screen(PPC_FCTIWZ(F32AT(c, 0x3C)), PPC_FCTIWZ(F32AT(c, 0x40)), PPC_FCTIWZ(PPC_FMULS(lbl_802794EC.v, sx)),
                         PPC_FCTIWZ(PPC_FMULS(lbl_802794EC.v, sy)), U32AT(c, 0xC0), lbl_80279594,
                         DP(gs32, cd->tex + ((u32)S32AT(c, 0xEC) << 2))->v);
}

/* tipo 10: radar de 8 valores (los f32 de unkEC, uno cada 45°) de Nin's Files. Fondo (fn_8007ECD8 0x61, textura 0x82, escala
 * 10 × 10) en el centro: x = unk3C / 18,8235 − 17 (en doble), y = 12 − unk40 / 20. Si los 8 valen 0, solo un sprite de 0x34 × 0x44
 * (textura 0x82, uv 0x390000) en (unk3C − 12, 20 + unk40). Si no, 8 triángulos (fn_8007E478 con 3 vértices: el punto del valor i,
 * el centro y el del i+1, colores de lbl_802018E8): cada punto a 0,8 · r · v · 0,5 · (sen, cos) del centro, con r = 10·sx / v
 * limitado a [0, 1] (con NaN, sin limitar, como fcmpo + ble/bge) y el ángulo en la tabla de senos (182,04 por grado) */
void fn_8009DD34(void* p, f32 sx, f32 sy, f32 rot) {
    u8* c = (u8*)p;
    const gf32* tab;
    gf32* st;
    gu32 col[4];               /* sp+0x18 */
    gf32 sc[2];                /* sp+0x10 */
    gf32 v[9];                 /* sp+0x28: punto i, centro (sp+0x34) y punto i+1 (sp+0x40) */
    f32 cx;                    /* f24 */
    f32 cy;                    /* f23 */
    f32 k;                     /* f25 */
    s32 i;
    s32 deg;

    (void)sy;
    (void)rot;
    col[0].v = U32AT(lbl_802018E8, 0x0);   /* lbl_802018E8: los 4 colores de los vértices (0xFFF50099) */
    col[1].v = U32AT(lbl_802018E8, 0x4);
    col[2].v = U32AT(lbl_802018E8, 0x8);
    col[3].v = U32AT(lbl_802018E8, 0xC);
    cx = PPC_FRSP((f64)F32AT(c, 0x3C) / lbl_802795A0.v - lbl_802795A8.v);
    cy = PPC_FMADDS(lbl_802795B0.v, PPC_FDIVS(F32AT(c, 0x40), lbl_802794C8.v), lbl_80279498.v);
    v[2].v = lbl_8027948C.v;
    sc[0].v = lbl_80279450.v;  /* el asm copia las palabras */
    sc[1].v = lbl_80279454.v;
    v[1].v = cy;
    v[0].v = cx;
    fn_8007ECD8(0x61, (void*)v, (void*)sc, 0xFFFFFFFFu, 0x82, 0x50000, NULL, 0x211, lbl_8027948C.v);
    st = DP(gf32, U32AT(c, 0xEC));
    if (st[0].v == lbl_8027948C.v && st[1].v == lbl_8027948C.v && st[2].v == lbl_8027948C.v && st[3].v == lbl_8027948C.v &&
        st[4].v == lbl_8027948C.v && st[5].v == lbl_8027948C.v && st[6].v == lbl_8027948C.v && st[7].v == lbl_8027948C.v) {
        fn_800824EC(0x82, (s16)PPC_FCTIWZ(PPC_FSUBS(F32AT(c, 0x3C), lbl_80279498.v)),
                    (s16)PPC_FCTIWZ(PPC_FADDS(lbl_802794C8.v, F32AT(c, 0x40))), 0, 0xFFFFFFFFu, 0x34, 0x44, 0x390000);
        return;
    }
    tab = (const gf32*)GVP(f32, lbl_8027703C);
    k = PPC_FMULS(lbl_802795B4.v, sx);
    v[3].v = cx;
    v[4].v = cy;
    v[5].v = lbl_8027948C.v;
    for (i = 0, deg = 0; deg < 360; deg += 45, i++) {
        f32 s = st[i].v;
        f32 s2 = st[(i + 1) % 8].v;
        f32 r = PPC_FDIVS(k, s);
        f32 r2;
        s32 a;
        f32 x;
        f32 y;

        if (r > lbl_80279478.v) {
            r = lbl_80279478.v;
        } else if (r < lbl_8027948C.v) {
            r = lbl_8027948C.v;
        }
        a = PPC_FCTIWZ(PPC_FMULS(lbl_802794F0.v, (f32)deg));
        r2 = PPC_FDIVS(k, s2);
        x = PPC_FMULS(r, PPC_FMULS(PPC_FMULS(((const gf32*)((const u8*)tab + ((a + 2) & 0xFFFC)))->v, s), lbl_8027957C.v));
        y = PPC_FMULS(r, PPC_FMULS(PPC_FMULS(((const gf32*)((const u8*)tab + (((((a + 2) >> 2) + 0x1000) << 2) & 0xFFFC)))->v,
                                             s), lbl_8027957C.v));
        if (r2 > lbl_80279478.v) {
            r2 = lbl_80279478.v;
        } else if (r2 < lbl_8027948C.v) {
            r2 = lbl_8027948C.v;
        }
        v[1].v = PPC_FRSP(PPC_FMADD(lbl_802795B8.v, y, cy));
        v[0].v = PPC_FRSP(PPC_FMADD(lbl_802795B8.v, x, cx));
        v[2].v = lbl_8027948C.v;
        a = PPC_FCTIWZ(PPC_FMULS(lbl_802794F0.v, (f32)(deg + 45)));
        x = PPC_FMULS(r2, PPC_FMULS(PPC_FMULS(((const gf32*)((const u8*)tab + ((a + 2) & 0xFFFC)))->v, s2), lbl_8027957C.v));
        y = PPC_FMULS(r2, PPC_FMULS(PPC_FMULS(((const gf32*)((const u8*)tab + (((((a + 2) >> 2) + 0x1000) << 2) & 0xFFFC)))->v,
                                              s2), lbl_8027957C.v));
        v[8].v = lbl_8027948C.v;
        v[6].v = PPC_FRSP(PPC_FMADD(lbl_802795B8.v, x, cx));
        v[7].v = PPC_FRSP(PPC_FMADD(lbl_802795B8.v, y, cy));
        fn_8007E478((void*)v, (void*)col, NULL, 0, 0, 3, 0, 0, 0x217);
    }
}

/* RKO (29/10/26 18:56) — T5.78 (P3): tipos especiales de las celdas TCG con recorte (fn_800828E8 = scissor de los objetos 2D en
 * x0..x1 × y0..y1; al acabar, la pantalla entera 0..0x280 × 0..0x1E0) y la tienda, desde el asm (cmpver: iguales en las dos
 * versiones). Sin uso en los guiones de las dos ISO (tools/seq_scan.py): validadas solo con ppcdiff. */
extern char lbl_80279580[8];      /* .sdata2: «所持金» (Shift-JIS) */
extern char lbl_8027958C[8];      /* .sdata2: «%6d 両» */
extern const gf32 lbl_802794B8;   /* 28.0 */
extern const gf32 lbl_802795D4;   /* 107.0 */
extern const gf32 lbl_802795D8;   /* 95.0 */
void fn_800430AC(s32 x, s32 y, s32 w, s32 h, u32 rgba, char* fmt, ...);

/* tipo 19: la tienda: «所持金» y el dinero de la partida (lbl_802231E8+0x20, «%6d 両») 16 a la derecha y 28 más abajo, a 24
 * puntos por la escala */
void print_shop_text(void* p, f32 sx, f32 sy, f32 rot) {
    u8* c = (u8*)p;
    s32 w = PPC_FCTIWZ(PPC_FMULS(lbl_802794EC.v, sx));
    s32 h = PPC_FCTIWZ(PPC_FMULS(lbl_802794EC.v, sy));

    (void)rot;
    print_text_to_screen(PPC_FCTIWZ(F32AT(c, 0x3C)), PPC_FCTIWZ(F32AT(c, 0x40)), w, h, U32AT(c, 0xC0), lbl_80279580);
    print_text_to_screen(PPC_FCTIWZ(PPC_FADDS(lbl_80279588.v, F32AT(c, 0x3C))),
                         PPC_FCTIWZ(PPC_FADDS(lbl_802794B8.v, F32AT(c, 0x40))), w, h, U32AT(c, 0xC0), lbl_8027958C,
                         S32AT(lbl_802231E8, 0x20));
}

/* tipo 13: la textura de esta celda dibujada en la celda anterior (índice i − 1 de get_lpCTD(); nada si i − 1 < 0 con signo
 * o la celda no tiene textura) recortada a ±95·sx × ±107·sy alrededor de su posición; la anterior se queda sin textura (-1).
 * Con capa 5, fn_8009F320; si no, fn_8009F5F0 */
void fn_8009EB94(void* p, u32 i, f32 sx, f32 sy, f32 rot) {
    u8* c = (u8*)p;
    _TCGCELLDATA* cd = get_lpCTD();
    u8* d;
    f32 dy;
    f32 dx;

    if ((s32)(i - 1) < 0) {
        return;
    }
    d = DP(u8, cd->cells + (i - 1) * 0xF4u);
    if (S32AT(c, 0x4) == -1) {
        return;
    }
    dy = PPC_FMULS(lbl_802795D4.v, sy);
    dx = PPC_FMULS(lbl_802795D8.v, sx);
    fn_800828E8((s16)PPC_FCTIWZ(PPC_FSUBS(F32AT(c, 0x3C), dx)), (s16)PPC_FCTIWZ(PPC_FADDS(F32AT(c, 0x3C), dx)),
                (s16)PPC_FCTIWZ(PPC_FSUBS(F32AT(c, 0x40), dy)), (s16)PPC_FCTIWZ(PPC_FADDS(F32AT(c, 0x40), dy)));
    S32AT(d, 0x4) = S32AT(c, 0x4);
    S32AT(d, 0xC) = S32AT(c, 0xC);
    if (S32AT(c, 0x8) == 5) {
        fn_8009F320(d, sx, sy, rot);
    } else {
        fn_8009F5F0(d, sx, sy, rot);
    }
    fn_800828E8(0, 0x280, 0, 0x1E0);
    S32AT(d, 0x4) = -1;
}

/* recorte de los tipos 14 y 16: unkEC ± unk70/2 × unkF0 ± unk74/2 (división con signo hacia cero) */
static void tcg_clip_texto(u8* c) {
    s32 a = S32AT(c, 0x70) / 2;
    s32 b = S32AT(c, 0x74) / 2;
    u32 e = (u32)S32AT(c, 0xEC);
    u32 f = (u32)S32AT(c, 0xF0);

    fn_800828E8((s16)(e - (u32)a), (s16)(e + (u32)a), (s16)(f - (u32)b), (s16)(f + (u32)b));
}

/* tipo 16: el texto del script (script + unkA0, tal cual como formato) con fn_800430AC a 24 puntos, recortado */
void fn_8009ECEC(void* p, void* seq, f32 sx, f32 sy, f32 rot) {
    u8* c = (u8*)p;

    (void)rot;
    tcg_clip_texto(c);
    fn_800430AC(PPC_FCTIWZ(F32AT(c, 0x3C)), PPC_FCTIWZ(F32AT(c, 0x40)), PPC_FCTIWZ(PPC_FMULS(lbl_802794EC.v, sx)),
                PPC_FCTIWZ(PPC_FMULS(lbl_802794EC.v, sy)), U32AT(c, 0xC0),
                DP(char, DP(SREG_T, ((_SEQ_T*)seq)->reg)->r[0x17] + (u32)S32AT(c, 0xA0)));
    fn_800828E8(0, 0x280, 0, 0x1E0);
}

/* tipo 14: lo mismo con print_text_to_screen */
void fn_8009EE08(void* p, void* seq, f32 sx, f32 sy, f32 rot) {
    u8* c = (u8*)p;

    (void)rot;
    tcg_clip_texto(c);
    print_text_to_screen(PPC_FCTIWZ(F32AT(c, 0x3C)), PPC_FCTIWZ(F32AT(c, 0x40)), PPC_FCTIWZ(PPC_FMULS(lbl_802794EC.v, sx)),
                         PPC_FCTIWZ(PPC_FMULS(lbl_802794EC.v, sy)), U32AT(c, 0xC0),
                         DP(char, DP(SREG_T, ((_SEQ_T*)seq)->reg)->r[0x17] + (u32)S32AT(c, 0xA0)));
    fn_800828E8(0, 0x280, 0, 0x1E0);
}

/* textura de la celda (capa 5: fn_8009F320; si no, fn_8009F5F0) recortada a x0..x1 × y0..y1 y después la pantalla entera;
 * nada sin textura (los tipos 12, 11, 5 y 3) */
static void tcg_tex_recorte(u8* c, s32 x0, s32 x1, s32 y0, s32 y1, f32 sx, f32 sy, f32 rot) {
    fn_800828E8((s16)x0, (s16)x1, (s16)y0, (s16)y1);
    if (S32AT(c, 0x8) == 5) {
        fn_8009F320(c, sx, sy, rot);
    } else {
        fn_8009F5F0(c, sx, sy, rot);
    }
    fn_800828E8(0, 0x280, 0, 0x1E0);
}

/* tipo 12: recorte vertical unkEC..unkF0 (toda la anchura) */
void fn_8009EF24(void* p, f32 sx, f32 sy, f32 rot) {
    u8* c = (u8*)p;

    if (S32AT(c, 0x4) == -1) {
        return;
    }
    tcg_tex_recorte(c, 0, 0x280, S32AT(c, 0xEC), S32AT(c, 0xF0), sx, sy, rot);
}

/* tipo 11: recorte horizontal unkEC..unkF0 (toda la altura) */
void fn_8009EFE4(void* p, f32 sx, f32 sy, f32 rot) {
    u8* c = (u8*)p;

    if (S32AT(c, 0x4) == -1) {
        return;
    }
    tcg_tex_recorte(c, S32AT(c, 0xEC), S32AT(c, 0xF0), 0, 0x1E0, sx, sy, rot);
}

/* tipo 5: cuadrado unkEC ± unkF0/2 en los dos ejes */
void fn_8009F0A4(void* p, f32 sx, f32 sy, f32 rot) {
    u8* c = (u8*)p;
    s32 v;
    u32 e;

    if (S32AT(c, 0x4) == -1) {
        return;
    }
    v = S32AT(c, 0xF0) / 2;
    e = (u32)S32AT(c, 0xEC);
    tcg_tex_recorte(c, (s32)(e - (u32)v), (s32)(e + (u32)v), (s32)(e - (u32)v), (s32)(e + (u32)v), sx, sy, rot);
}

/* tipo 3: unkEC ± unkF0/2 en horizontal (toda la altura) */
void fn_8009F24C(void* p, f32 sx, f32 sy, f32 rot) {
    u8* c = (u8*)p;
    s32 v;
    u32 e;

    if (S32AT(c, 0x4) == -1) {
        return;
    }
    v = S32AT(c, 0xF0) / 2;
    e = (u32)S32AT(c, 0xEC);
    tcg_tex_recorte(c, (s32)(e - (u32)v), (s32)(e + (u32)v), 0, 0x1E0, sx, sy, rot);
}

/* RKO (29/10/26 18:57) — T5.78 (P3): fn_8009B7DC(x), desde el asm (cmpver: igual en las dos versiones). La llama GAME_Battle con 0x10:
 * espera síncrona a la máquina de la tarjeta con su propio bucle de frames (pads y tareas), con el estado en GameState+0x4C
 * (+0x50 a 0; +0x3C a 0 en cada vuelta), como las tareas fn_8009B604/fn_8009B704: estado 0 → fn_800908C8(0, 0) (sin el bit 0
 * de x y con el bit 4, también fn_800907E0(0x800)), fn_800907E0(0x10000), fn_80089308 y estado 1 en el mismo frame; 1 → 0xF0
 * cuando fn_80089244 (la bomba de la tarjeta, F8) devuelve 0; 0xF0 → 0xF1 → cierre call_zz_80090800_ y -1, que acaba el bucle.
 * El asm devuelve 1 (nadie lo usa: m_game.c la declara void). */
void fn_8009B7DC(int x);

void fn_8009B7DC(int x) {
    u8* gs = (u8*)&lbl_8022342C;
    u32 b0 = (u32)x & 1;
    u32 b4 = (u32)x & 0x10;

    S32AT(gs, 0x4C) = 0;
    S32AT(gs, 0x50) = 0;
    while (S32AT(gs, 0x4C) >= 0) {
        S32AT(gs, 0x3C) = 0;
        Debug_PadPollRawQueueCount();
        fn_80012140(0);
        handle_controller_inputs();
        switch (S32AT(gs, 0x4C)) {
        case 0:
            if (b0 != 0) {
                fn_800908C8(0, 0);
            } else {
                fn_800908C8(0, 0);
                if (b4 != 0) {
                    fn_800907E0(0x800);
                }
            }
            fn_800907E0(0x10000);
            fn_80089308();
            S32AT(gs, 0x4C) = S32AT(gs, 0x4C) + 1;
            /* sigue */
        case 1:
            if (fn_80089244() == 0) {
                S32AT(gs, 0x4C) = 0xF0;
            }
            break;
        case 0xF0:
            S32AT(gs, 0x4C) = 0xF1;
            /* sigue */
        case 0xF1:
            call_zz_80090800_();
            S32AT(gs, 0x4C) = -1;
            break;
        default:
            break;
        }
        fn_80014CC4();
        fn_800116D0();
    }
}

/* RKO (29/10/26 19:02) — T5.78 (P3): tipo especial 24 de las celdas TCG (fn_8009C328), desde el asm (cmpver: igual en las dos versiones;
 * sin uso en los guiones): columna de 11 cifras (uv 0x00II0K0K, K = 0-9 y otra vez 0) de 0x18 × 0x1C cada 0x24 hacia abajo,
 * de la textura e imagen de unk4 (sin textura, -1 o negativa: la 0x32, imagen 5), recortada en vertical a unkEC..unkF0 y
 * desplazada hacia arriba (rot % 360) píxeles, con giro (rot) entero y división con signo hacia cero como el asm */
void fn_8009C328(void* p, f32 sx, f32 sy, f32 rot) {
    u8* c = (u8*)p;
    s32 v = S32AT(c, 0x4);
    u32 tex;
    u32 img;
    u32 hi;
    s32 r;
    s32 x;
    s32 y;
    s32 k;

    (void)sx;
    (void)sy;
    if (v >= 0) {
        tex = (u32)v >> 24;
        img = ((u32)v >> 16) & 0xFF;
    } else {
        tex = 0x32;
        img = 5;
    }
    fn_800828E8(0, 0x280, (s16)S32AT(c, 0xEC), (s16)S32AT(c, 0xF0));
    r = PPC_FCTIWZ(rot);
    x = PPC_FCTIWZ(F32AT(c, 0x3C));
    hi = (img << 16) & 0xFF0000;
    y = PPC_FCTIWZ(PPC_FSUBS(F32AT(c, 0x40), (f32)(r % 360)));
    for (k = 0; k < 10; k++, y += 0x24) {
        fn_800824EC((u16)tex, (s16)x, (s16)y, 0, U32AT(c, 0xC0), 0x18, 0x1C,
                    hi | (((u32)k << 8) & 0xFF00) | ((u32)k & 0xFF));
    }
    fn_800824EC((u16)tex, (s16)x, (s16)y, 0, U32AT(c, 0xC0), 0x18, 0x1C, hi);
    fn_800828E8(0, 0x280, 0, 0x1E0);
}

/* RKO (29/10/26 19:04) — T5.78 (P3): tipo especial 21 de las celdas TCG (fn_8009CFB8), desde el asm (cmpver: igual en las dos versiones;
 * sin uso en los guiones). Con textura y recortado a la celda (±70·sx × ±57·sy alrededor de su posición): el fondo (textura
 * 0x33, imagen 0xB, dato 1, mezcla 1) a la escala de la celda; después la textura de la celda a escala 1 (capa 5: fn_8009F320)
 * y, sin recorte, el marco (la misma imagen con dato 0 y mezcla 0) a la escala de la celda. unk4 y unkC se restauran tras cada
 * dibujo prestado */
extern const gf32 lbl_80279520;   /* 57.0 */
extern const gf32 lbl_80279524;   /* 70.0 */

static void cfb8_recorte(u8* c, f32 dx, f32 dy) {
    fn_800828E8((s16)PPC_FCTIWZ(PPC_FSUBS(F32AT(c, 0x3C), dx)), (s16)PPC_FCTIWZ(PPC_FADDS(F32AT(c, 0x3C), dx)),
                (s16)PPC_FCTIWZ(PPC_FSUBS(F32AT(c, 0x40), dy)), (s16)PPC_FCTIWZ(PPC_FADDS(F32AT(c, 0x40), dy)));
}

void fn_8009CFB8(void* p, f32 sx, f32 sy, f32 rot) {
    u8* c = (u8*)p;
    f32 dy;
    f32 dx;
    s32 t4;
    s32 tC;

    if (S32AT(c, 0x4) == -1) {
        return;
    }
    dy = PPC_FMULS(lbl_80279520.v, sy);
    dx = PPC_FMULS(lbl_80279524.v, sx);
    cfb8_recorte(c, dx, dy);
    t4 = S32AT(c, 0x4);
    tC = S32AT(c, 0xC);
    S32AT(c, 0x4) = 0x330B0001;
    S32AT(c, 0xC) = 1;
    fn_8009F5F0(c, sx, sy, rot);
    S32AT(c, 0x4) = t4;
    S32AT(c, 0xC) = tC;
    fn_800828E8(0, 0x280, 0, 0x1E0);
    cfb8_recorte(c, dx, dy);
    if (S32AT(c, 0x8) == 5) {
        fn_8009F320(c, lbl_80279478.v, lbl_80279478.v, rot);
    } else {
        fn_8009F5F0(c, lbl_80279478.v, lbl_80279478.v, rot);
    }
    fn_800828E8(0, 0x280, 0, 0x1E0);
    t4 = S32AT(c, 0x4);
    tC = S32AT(c, 0xC);
    S32AT(c, 0x4) = 0x330B0000;
    S32AT(c, 0xC) = 0;
    fn_8009F5F0(c, sx, sy, rot);
    S32AT(c, 0x4) = t4;
    S32AT(c, 0xC) = tC;
}

/* RKO (30/10/26 08:20) — T5.79 (P2): los tres tipos especiales de celda TCG que quedaban en la TU (los llama tcg_special de tcg_upd.c con
 * (celda, sx, sy, unk64 + rot)), desde el asm de GNT4 (cmpver --datos: iguales en las dos versiones; 0 palabras en los guiones:
 * validadas solo con ppcdiff). Ninguna es de la tarjeta: print_save_data_stats lee los contadores de la partida y de los datos
 * guardados en la RAM (lbl_802231E8, lbl_80224B58) y los desbloqueos (fn_8000B038, fn_8000ABE8…), sin CARD. */
extern const gf64 lbl_80279470;   /* 45.0 (doble) */
extern const gf32 lbl_8027947C;   /* 45.0 */
extern const gf64 lbl_80279480;   /* 55.0 (doble) */
extern const gf32 lbl_80279488;   /* 55.0 */
extern const gf32 lbl_802794AC;   /* 480.0 */
extern const gf32 lbl_802794B0;   /* -24.0 */
extern const gf32 lbl_802794B4;   /* 25.0 */
extern const gf32 lbl_802794BC;   /* 40.0 */
extern const gf32 lbl_802794C0;   /* 122.0 */
extern const gf32 lbl_802794C4;   /* 68.0 */
extern const gf32 lbl_802794D0;   /* 180.0 */
extern const gf32 lbl_802794D4;   /* 207.0 */
extern const gf32 lbl_802794E0;   /* 100.0 */
extern char lbl_802794CC[3];      /* .sdata2: «%s» */
extern char lbl_802794D8[8];      /* «%d 回» */
extern char lbl_802794E4[5];      /* «%d %» */
extern char lbl_802794F4[8];      /* «所持金» */
extern char lbl_802794FC[8];      /* «%d 両» */
extern char lbl_80279504[6];      /* «%d/32» */
extern char lbl_8027950C[0xC];    /* «%d 連続» */
extern u8 lbl_80211488[0x1E4];    /* .data: textos (char*) por índice */
extern u8 lbl_8021166C[0x3CC];    /* .data: 8 B por índice; +0x4 = celda (dato << 8 | imagen) */
u32 fn_8000B038(u32 m);           /* save_data.c: bits de desbloqueos */
u32 fn_8000B024(u32 m);
u32 fn_8000B010(u32 m);
u32 fn_8000ABE8(u32 m);
u32 fn_8000ABD4(u32 m);
void fn_8009BB8C(void* p, f32 sx, f32 sy, f32 rot);
void fn_8009C490(void* p, f32 sx, f32 sy, f32 rot);
void print_save_data_stats(void* p, f32 sx, f32 sy, f32 rot);

/* |x| como el asm (srawi/xor/subf: 0x80000000 se queda igual) */
static u32 st_abs(s32 x) {
    u32 m = (u32)(x >> 31);

    return ((u32)x ^ m) - m;
}

/* flags del objeto 2D como TCG_UpdateCellData: 0x4000 con capa negativa, 0x8000 con el bit 0x400 de unkC y el modo de mezcla
 * por los bits 0x300 (0x26 / 0x46 / 0x36) */
static s32 st_flags(u8* c) {
    u32 m = U32AT(c, 0xC);
    s32 fl = S32AT(c, 0x8) < 0 ? 0x4000 : 0;

    if (m & 0x400) fl |= 0x8000;
    switch (m & 0x300) {
    case 0x100: fl |= 0x26; break;
    case 0x200: fl |= 0x46; break;
    case 0x300: fl |= 0x36; break;
    default: break;
    }
    return fl;
}

/* fn_8009BB8C: la imagen unkEC de la textura 0x3B, en la capa |unk8| + 1, encajada en 45 × 55 (la escala, min(45/ancho,
 * 55/alto) en doble y frsp, o 1.0 si cabe; sin NaN: fcmpo + ble/bge), con espejo por unk10 (0-3) y la escala de la celda:
 * con sx = sy (fcmpu), el tamaño y fn_80084AB0(sx); si no, el tamaño por sx/sy. Escala 1.0, giro 0, color unkC0. rot no se lee */
void fn_8009BB8C(void* p, f32 sx, f32 sy, f32 rot) {
    u8* c = (u8*)p;
    u8* im = DP(u8, DP(gu32, GADDR(get_texture_by_id(0x3B)) + (u32)S32AT(c, 0xEC) * 4u + 4u)->v);
    f32 w = (f32)(s16)S32AT(im, 0xC);
    f32 h = (f32)(s16)S32AT(im, 0x10);
    f32 kx, ky, fw, fh;

    (void)rot;
    init_tpl2(0x3B, (u8)(st_abs(S32AT(c, 0x8)) + 1));
    fn_80084C0C(st_flags(c));
    fn_80084C84((u8)S32AT(c, 0xEC), 0, 0);
    fn_80084BB4(PPC_FCTIWZ(F32AT(c, 0x3C)), PPC_FCTIWZ(F32AT(c, 0x40)));
    kx = (w > lbl_8027947C.v) ? PPC_FRSP(lbl_80279470.v / (f64)w) : lbl_80279478.v;
    ky = (h > lbl_80279488.v) ? PPC_FRSP(lbl_80279480.v / (f64)h) : lbl_80279478.v;
    if (kx > ky) {
        kx = ky;
    } else if (kx < ky) {
        ky = kx;
    }
    fw = PPC_FMULS(kx, (f32)(s16)S32AT(im, 0xC));
    fh = PPC_FMULS(ky, (f32)(s16)S32AT(im, 0x10));
    if (sx == sy) {
        switch (S32AT(c, 0x10)) {
        case 0: set_tex_stretch(PPC_FCTIWZ(fw), PPC_FCTIWZ(fh)); break;
        case 1: set_tex_stretch(PPC_FCTIWZ(-fw), PPC_FCTIWZ(fh)); break;
        case 2: set_tex_stretch(PPC_FCTIWZ(fw), PPC_FCTIWZ(-fh)); break;
        case 3: set_tex_stretch(PPC_FCTIWZ(-fw), PPC_FCTIWZ(-fh)); break;
        default: break;
        }
        fn_80084AB0(sx);
    } else {
        switch (S32AT(c, 0x10)) {
        case 0: set_tex_stretch(PPC_FCTIWZ(PPC_FMULS(fw, sx)), PPC_FCTIWZ(PPC_FMULS(fh, sy))); break;
        case 1: set_tex_stretch(PPC_FCTIWZ(PPC_FMULS(-fw, sx)), PPC_FCTIWZ(PPC_FMULS(fh, sy))); break;
        case 2: set_tex_stretch(PPC_FCTIWZ(PPC_FMULS(fw, sx)), PPC_FCTIWZ(PPC_FMULS(-fh, sy))); break;
        case 3: set_tex_stretch(PPC_FCTIWZ(PPC_FMULS(-fw, sx)), PPC_FCTIWZ(PPC_FMULS(-fh, sy))); break;
        default: break;
        }
    }
    fn_80084AB0(lbl_80279478.v);
    fn_800849F4(0x800, lbl_8027948C.v);
    set_rgba(U32AT(c, 0xC0));
    fn_800849C0();
}

/* fn_8009C490: lista de índices de unkA0 (palabras hasta -1), una fila cada 0x3C hacia abajo, solo las que caen en (-24, 480)
 * (fcmpo: con NaN, no): dos piezas de la textura 0x36 en la capa |unk8| (dato 1 y 3, celda de lbl_8021166C[i & 0xFF] +0x4),
 * 0x2E × 0x2E en (x + 25, y + 28) y 0xF4 × 0x38 en (x + 25 + 122 + 40, …), y el texto lbl_80211488[i & 0xFF] («%s», 24 × 24)
 * en (x + 25 + 68, y + 20) */
void fn_8009C490(void* p, f32 sx, f32 sy, f32 rot) {
    u8* c = (u8*)p;
    u32 lay = st_abs(S32AT(c, 0x8));
    s32 fl = S32AT(c, 0x8) < 0 ? 0x4000 : 0;
    u32 lp = U32AT(c, 0xA0);
    s32 dy = 0;
    s32 v;

    (void)sx;
    (void)sy;
    (void)rot;
    for (; (v = DP(gs32, lp)->v) != -1; lp += 4, dy += 0x3C) {
        f32 y = PPC_FADDS(F32AT(c, 0x40), (f32)dy);
        u32 e, d, k;

        if (!(y < lbl_802794AC.v) || !(y > lbl_802794B0.v)) continue;
        e = DP(gu32, GADDR(lbl_8021166C) + ((u32)v & 0xFF) * 8u + 4u)->v;
        d = (e >> 8) & 0xFF;
        k = e & 0xFF;
        init_tpl2(0x36, (u8)lay);
        fn_80084C0C(fl);
        fn_80084C84(1, (s32)d, (s32)k);
        fn_80084BB4(PPC_FCTIWZ(PPC_FADDS(lbl_802794B4.v, F32AT(c, 0x3C))),
                    PPC_FCTIWZ(PPC_FADDS(lbl_802794B8.v, PPC_FADDS(F32AT(c, 0x40), (f32)dy))));
        set_tex_stretch(0x2E, 0x2E);
        fn_80084AB0(lbl_80279478.v);
        fn_800849F4(0x800, lbl_8027948C.v);
        set_rgba(U32AT(c, 0xC0));
        fn_800849C0();
        init_tpl2(0x36, (u8)lay);
        fn_80084C0C(fl);
        fn_80084C84(3, (s32)d, (s32)k);
        fn_80084BB4(PPC_FCTIWZ(PPC_FADDS(lbl_802794BC.v, PPC_FADDS(lbl_802794C0.v, PPC_FADDS(lbl_802794B4.v, F32AT(c, 0x3C))))),
                    PPC_FCTIWZ(PPC_FADDS(lbl_802794B8.v, PPC_FADDS(F32AT(c, 0x40), (f32)dy))));
        set_tex_stretch(0xF4, 0x38);
        fn_80084AB0(lbl_80279478.v);
        fn_800849F4(0x800, lbl_8027948C.v);
        set_rgba(U32AT(c, 0xC0));
        fn_800849C0();
        print_text_to_screen(PPC_FCTIWZ(PPC_FADDS(lbl_802794C4.v, PPC_FADDS(lbl_802794B4.v, F32AT(c, 0x3C)))),
                             PPC_FCTIWZ(PPC_FADDS(lbl_802794C8.v, PPC_FADDS(F32AT(c, 0x40), (f32)dy))), 0x18, 0x18,
                             U32AT(c, 0xC0), lbl_802794CC,
                             DP(char, DP(gu32, GADDR(lbl_80211488) + ((u32)DP(gs32, lp)->v & 0xFF) * 4u)->v));
    }
}

/* print_save_data_stats: las estadísticas de la partida en dos columnas (rótulo en x + 0x2D, valor en x + 0xD2, filas cada
 * 0x16-0x18 desde y; x = fctiwz(unk3C − 180), y = fctiwz(45 + (unk40 − 207))), nada sin textura (unk4 = -1). unkEC = 0, la
 * partida (lbl_802231E8): mejor tiempo +0x178 (frames: segundos y centésimas, con signo), contadores +0x17C/+0x180/+0x188/
 * +0x18C, porcentaje +0x184 / (+0x180 + +0x184) (sin signo; 0 si la suma es 0) y desbloqueos de historia (24 bits de
 * fn_8000B038; las ramas de fn_8000B024/fn_8000B010 no se alcanzan) en % de 24. Si no, los datos guardados (lbl_80224B58):
 * tiempo de juego +0x1608 (frames, sin signo: horas % 10000, minutos y segundos), partidas +0x160C, la suma de las 41 medias
 * palabras de +0x13A6 cada 0xE, +0x16C y +0x20 de la partida, los 32 bits de fn_8000ABE8 («%d/32») y +0x174. Al final, el
 * marco (textura 0x34, celda 0 o 0x10000) y la aguja girada fctiwz(65536/360 · rot) (celda 0x20000) */
void print_save_data_stats(void* p, f32 sx, f32 sy, f32 rot) {
    u8* c = (u8*)p;
    char* tx = (char*)lbl_802018E8;
    u32 rgba;
    s32 x, y, k, n;
    u32 i;

    (void)sx;
    (void)sy;
    if (S32AT(c, 0x4) == -1) return;
    y = PPC_FCTIWZ(PPC_FADDS(lbl_8027947C.v, PPC_FSUBS(F32AT(c, 0x40), lbl_802794D4.v)));
    x = PPC_FCTIWZ(PPC_FSUBS(F32AT(c, 0x3C), lbl_802794D0.v));
    if (S32AT(c, 0xEC) == 0) {
        s32 t = S32AT(lbl_802231E8, 0x178);
        s32 cs = (t % 60) * 100 / 60;
        u32 a, b, ab;
        s32 pc;

        rgba = U32AT(c, 0xC0);
        print_text_to_screen(x + 0x2D, y, 0x18, 0x18, rgba, tx + 0x31C);
        print_text_to_screen(x + 0xD2, y + 0x16, 0x18, 0x18, U32AT(c, 0xC0), tx + 0x32C, (t / 60) % 60, cs);
        print_text_to_screen(x + 0x2D, y + 0x2E, 0x18, 0x18, U32AT(c, 0xC0), tx + 0x338);
        print_text_to_screen(x + 0xD2, y + 0x44, 0x18, 0x18, U32AT(c, 0xC0), lbl_802794D8, S32AT(lbl_802231E8, 0x17C));
        print_text_to_screen(x + 0x2D, y + 0x5C, 0x18, 0x18, U32AT(c, 0xC0), tx + 0x348);
        print_text_to_screen(x + 0xD2, y + 0x72, 0x18, 0x18, U32AT(c, 0xC0), lbl_802794D8, S32AT(lbl_802231E8, 0x180));
        print_text_to_screen(x + 0x2D, y + 0x8A, 0x18, 0x18, U32AT(c, 0xC0), tx + 0x354);
        print_text_to_screen(x + 0xD2, y + 0xA0, 0x18, 0x18, U32AT(c, 0xC0), lbl_802794D8, S32AT(lbl_802231E8, 0x188));
        print_text_to_screen(x + 0x2D, y + 0xB8, 0x18, 0x18, U32AT(c, 0xC0), tx + 0x360);
        print_text_to_screen(x + 0xD2, y + 0xCE, 0x18, 0x18, U32AT(c, 0xC0), lbl_802794D8, S32AT(lbl_802231E8, 0x18C));
        a = U32AT(lbl_802231E8, 0x180);
        b = U32AT(lbl_802231E8, 0x184);
        ab = a + b;
        pc = ab == 0 ? 0 : PPC_FCTIWZ(PPC_FMULS(lbl_802794E0.v, PPC_FDIVS((f32)b, (f32)ab)));
        print_text_to_screen(x + 0x2D, y + 0xE6, 0x18, 0x18, U32AT(c, 0xC0), tx + 0x370);
        print_text_to_screen(x + 0xD2, y + 0xFC, 0x18, 0x18, U32AT(c, 0xC0), lbl_802794E4, pc);
        n = 0;
        for (k = 0; k < 0x18; k++) {
            u32 r;

            if (k < 0x20) {
                r = fn_8000B038(1u << k);
            } else if (k < 0x40) {
                r = fn_8000B024(PPC_SLW(1, (u32)(k - 0x20)));
            } else {
                r = fn_8000B010(PPC_SLW(1, (u32)(k - 0x40)));
            }
            if (r != 0) n++;
        }
        pc = PPC_FCTIWZ(PPC_FMULS(lbl_802794E0.v, PPC_FDIVS((f32)n, lbl_802794EC.v)));
        print_text_to_screen(x + 0x2D, y + 0x114, 0x18, 0x18, U32AT(c, 0xC0), tx + 0x37C);
        print_text_to_screen(x + 0xD2, y + 0x12A, 0x18, 0x18, U32AT(c, 0xC0), lbl_802794E4, pc);
        fn_800824EC(0x34, (s16)PPC_FCTIWZ(F32AT(c, 0x3C)), (s16)PPC_FCTIWZ(F32AT(c, 0x40)), 0, U32AT(c, 0xC0), 0x13E, 0x1AC, 0);
        fn_800824EC(0x34, (s16)PPC_FCTIWZ(F32AT(c, 0x3C)), (s16)PPC_FCTIWZ(F32AT(c, 0x40)),
                    PPC_FCTIWZ(PPC_FMULS(lbl_802794F0.v, rot)), U32AT(c, 0xC0), 0x118, 0x11A, 0x20000);
    } else {
        u32 t = U32AT(lbl_80224B58, 0x1608);
        u32 s = t / 60;
        u32 m = s / 60;
        u32 h = m / 60;
        u32 sum = 0;

        print_text_to_screen(x + 0x2D, y, 0x18, 0x18, U32AT(c, 0xC0), tx + 0x390);
        print_text_to_screen(x + 0x5E, y + 0x16, 0x18, 0x18, U32AT(c, 0xC0), tx + 0x39C, (s32)(h % 10000), (s32)(m % 60),
                             (s32)(s % 60));
        print_text_to_screen(x + 0x2D, y + 0x2E, 0x18, 0x18, U32AT(c, 0xC0), tx + 0x3B4);
        print_text_to_screen(x + 0xD2, y + 0x44, 0x18, 0x18, U32AT(c, 0xC0), lbl_802794D8, S32AT(lbl_80224B58, 0x160C));
        for (i = 1; i < 0x2A; i++) sum += ((gu16*)(lbl_80224B58 + 0x1398 + i * 0xE))->v;
        print_text_to_screen(x + 0x2D, y + 0x5C, 0x18, 0x18, U32AT(c, 0xC0), tx + 0x3C0);
        print_text_to_screen(x + 0xD2, y + 0x72, 0x18, 0x18, U32AT(c, 0xC0), lbl_802794D8, (s32)sum);
        print_text_to_screen(x + 0x2D, y + 0x8A, 0x18, 0x18, U32AT(c, 0xC0), tx + 0x3D8);
        print_text_to_screen(x + 0xD2, y + 0xA0, 0x18, 0x18, U32AT(c, 0xC0), lbl_802794D8, S32AT(lbl_802231E8, 0x16C));
        print_text_to_screen(x + 0x2D, y + 0xB8, 0x18, 0x18, U32AT(c, 0xC0), lbl_802794F4);
        print_text_to_screen(x + 0xBA, y + 0xCE, 0x18, 0x18, U32AT(c, 0xC0), lbl_802794FC, S32AT(lbl_802231E8, 0x20));
        n = 0;
        for (k = 0; k < 0x20; k++) {
            u32 r = (k < 0x20) ? fn_8000ABE8(1u << k) : fn_8000ABD4(PPC_SLW(1, (u32)(k - 0x20)));

            if (r != 0) n++;
        }
        print_text_to_screen(x + 0x2D, y + 0xE6, 0x18, 0x18, U32AT(c, 0xC0), tx + 0x3E8);
        print_text_to_screen(x + 0xD2, y + 0xFC, 0x18, 0x18, U32AT(c, 0xC0), lbl_80279504, n);
        print_text_to_screen(x + 0x2D, y + 0x114, 0x18, 0x18, U32AT(c, 0xC0), tx + 0x3F8);
        print_text_to_screen(x + 0xD2, y + 0x12A, 0x18, 0x18, U32AT(c, 0xC0), lbl_8027950C, S32AT(lbl_802231E8, 0x174));
        fn_800824EC(0x34, (s16)PPC_FCTIWZ(F32AT(c, 0x3C)), (s16)PPC_FCTIWZ(F32AT(c, 0x40)), 0, U32AT(c, 0xC0), 0x13E, 0x1AC,
                    0x10000);
        fn_800824EC(0x34, (s16)PPC_FCTIWZ(F32AT(c, 0x3C)), (s16)PPC_FCTIWZ(F32AT(c, 0x40)),
                    PPC_FCTIWZ(PPC_FMULS(lbl_802794F0.v, rot)), U32AT(c, 0xC0), 0x118, 0x11A, 0x20000);
    }
}
#endif
