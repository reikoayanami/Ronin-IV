/* RKO (08/10/26 13:50) — T5.54: game/code_80088390.c (0x80088390-0x8008D5AC, G4NJDA; trozo sin nombre en el hueco entre vec4.c y memory_card.c; decomp propio desde el asm de GNT4): partida guardada y tarjeta de memoria (fn_80088390, call_zz_80090800_, fn_80089244, fn_80089308, fn_8008C7F4, queryContinueWithoutSaving, CARDProbeAndSet y vecinas, 87 funciones). SCON4 («Skip Memory Card Warning Message», inventory.csv) escribe palabras en fn_8008A09C (+0x19C: li r3, 0x14 → 0; +0x244: bl MsgMoveCursor → li r3, 0xA) y en _queryContinueWithoutSaving (+0x2C: li r0, 1 → 0; +0x80: li r0, 0x14 → 0; +0x184: bl MsgMoveCursor → li r3, 0xA) → MatchingFor(G4NJDA); en el port, if (SCON4()) en esas dos si se portan. En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void CARDGetSerialNo();
void DCStoreRange();
void GXFlush();
void MsgMoveCursor();
void OSPanic();
void OSResetSystem();
void SLIB_LoadMallocBFile();
void SLIB_M_Free__FUlPv();
void TskExecFunc();
void TskFree();
void TskSetPrevMalloc();
void _CARDProbeAndSet();
void _CARDProbeAndSet2();
void do_nothing();
void fn_800116D0();
void fn_8001B6CC();
void fn_8007DA6C();
void fn_800827DC();
void fn_80082EDC();
void fn_800830A4();
void fn_800849C0();
void fn_80084BB4();
void fn_80084C0C();
void fn_8008D67C();
void fn_8008D6B0();
void fn_8008D70C();
void fn_8008EBA0();
void fn_8008EBB4();
void fn_8008EBC4();
void fn_8008EBD4();
void fn_8008EC04();
void fn_8008EC20();
void fn_8008ED54();
void fn_8008EEB0();
void fn_8008EF08();
void fn_8008EF94();
void fn_8008F070();
void fn_8008F680();
void fn_8008F704();
void fn_8008F814();
void fn_8008F9A4();
void fn_8008FBFC();
void fn_8008FD68();
void fn_8008FEC0();
void fn_8009009C();
void fn_80090168();
void fn_80090290();
void fn_80090354();
void fn_800903A0();
void fn_8009045C();
void fn_80090490();
void fn_80090514();
void fn_80090570();
void fn_800905E4();
void fn_80090638();
void fn_8009067C();
void fn_800906C0();
void fn_80090704();
void fn_80090718();
void fn_8009072C();
void fn_8009073C();
void fn_80090754();
void fn_8009076C();
void fn_800907BC();
void fn_800907CC();
void fn_800907E0();
void fn_800907F4();
void fn_80090800();
void init_tpl2();
extern u8 jumptable_8020C0D8[];
extern u8 jumptable_8020C0F4[];
extern u8 jumptable_8020C148[];
extern u8 jumptable_8020C19C[];
extern u8 jumptable_8020C1F0[];
extern u8 jumptable_8020C244[];
extern u8 jumptable_8020C298[];
extern u8 jumptable_8020C2EC[];
extern u8 jumptable_8020C340[];
extern u8 jumptable_8020C368[];
extern u8 jumptable_8020C3BC[];
extern u8 jumptable_8020C3E4[];
extern u8 jumptable_8020C458[];
extern u8 jumptable_8020C4A4[];
extern u8 lbl_802017B0[];
extern u8 lbl_802017CC[];
extern u8 lbl_802017DC[];
extern u8 lbl_802018A0[];
extern u8 lbl_802018AC[];
extern u8 lbl_8020BE90[];
extern u8 lbl_8020C004[];
extern u8 lbl_8020C010[];
extern u8 lbl_8020C074[];
extern u8 lbl_8020C438[];
extern u8 lbl_8020C448[];
extern u8 lbl_80222BA8[];
extern u8 lbl_80222FB0[];
extern u8 lbl_8022342C[];
extern u8 lbl_80224B58[];
extern u8 lbl_80277160[8];
extern const gf32 lbl_80279368;
extern const gf32 lbl_8027936C;
extern const gf32 lbl_80279370;
extern const gf32 lbl_80279374;
extern const gf64 lbl_80279378;
void memcpy();
void memory_card_close();
void memory_card_create();
void memory_card_delete();
void memory_card_format();
void memory_card_free_blocks();
void memory_card_get_sector_size();
void memory_card_get_status();
void memory_card_get_xferred_bytes();
void memory_card_mount();
void memory_card_open();
void memory_card_read();
void memory_card_set_status();
void memory_card_write();
void save_data_process();
void set_rgba();
void set_tex_stretch();
void set_text();
void set_text_color();
void set_text_position_2();
void set_text_properties();
void sprintf();
void fn_80088390();
void fn_800883B4();
void fn_800883BC();
void fn_80088510();
void call_zz_80090800_();
void fn_80089244();
void fn_80089308();
void fn_80089374();
void save_data_process_if_found();
void call_zz_8008a054_1();
void call_zz_8008a054_2();
void fn_800895C4();
void fn_800895E8();
void fn_80089654();
void fn_800896A0();
void fn_800896FC();
void fn_800897A4();
void fn_80089834();
void fn_800898AC();
void fn_800898E8();
void fn_80089948();
void fn_800899A4();
void fn_80089A0C();
void fn_80089A74();
void fn_80089AB0();
void fn_80089AEC();
void language_related_print();
void fn_80089DCC();
void fn_80089E48();
void fn_80089E98();
void fn_80089EE8();
void fn_80089F38();
void fn_80089FA4();
void call_zz_8008a054_3();
void call_zz_8008a054_4();
void fn_8008A054();
void fn_8008A058();
void fn_8008A05C();
void fn_8008A098();
void fn_8008A09C();
void fn_8008A534();
void fn_8008A620();
void fn_8008A704();
void fn_8008A920();
void fn_8008AB48();
void fn_8008ADBC();
void fn_8008AEA0();
void fn_8008B088();
void queryContinueWithoutSaving();
void _queryContinueWithoutSaving();
void fn_8008B3D8();
void fn_8008B6BC();
void fn_8008B9F4();
void fn_8008BC04();
void fn_8008BE00();
void fn_8008C064();
void fn_8008C1CC();
void fn_8008C358();
void fn_8008C4FC();
void fn_8008C6FC();
void fn_8008C788();
void fn_8008C7F4();
void fn_8008C874();
void fn_8008C884();
void fn_8008C998();
void fn_8008CA04();
void fn_8008CA40();
void fn_8008CA94();
void fn_8008CB00();
void fn_8008CB38();
void fn_8008CB78();
void fn_8008CBD4();
void fn_8008CC08();
void fn_8008CE10();
void fn_8008CE50();
void fn_8008CE90();
void fn_8008CF28();
void fn_8008CF68();
void fn_8008CFA8();
void fn_8008D040();
void fn_8008D104();
void fn_8008D1C4();
void fn_8008D2D0();
void CARDProbeAndSet2();
void CARDProbeAndSet();
void fn_8008D480();
void fn_8008D504();

asm void fn_80088390() {
    nofralloc
    lwz r4, 0x8(r3)
    li r3, 0x0
    b lbl_800883A4
lbl_8008839C:
    addi r4, r4, 0x4
    addi r3, r3, 0x1
lbl_800883A4:
    lwz r0, 0x0(r4)
    cmplwi r0, 0x0
    bne lbl_8008839C
    blr
}

asm void fn_800883B4() {
    nofralloc
    li r3, 0x0
    blr
}

asm void fn_800883BC() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stfd f30, 0x30(r1)
    psq_st f30, 0x38(r1), 0, 0
    stfd f29, 0x20(r1)
    psq_st f29, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    lis r6, fn_80088510@ha
    fmr f29, f1
    fmr f30, f2
    addi r0, r6, fn_80088510@l
    mr r28, r3
    mr r29, r4
    mr r30, r5
    fmr f31, f3
    mr r4, r0
    li r3, 0xf
    li r5, 0x48
    bl TskSetPrevMalloc
    cmplwi r29, 0x0
    mr r31, r3
    beq lbl_80088478
    cmplwi r30, 0x0
    beq lbl_80088478
    lfs f1, 0x0(r29)
    lfs f0, 0x0(r30)
    lfs f2, lbl_80279368(r2)
    fadds f0, f1, f0
    fmuls f0, f2, f0
    stfs f0, 0x28(r31)
    lfs f1, 0x4(r29)
    lfs f0, 0x4(r30)
    fadds f0, f1, f0
    fmuls f0, f2, f0
    stfs f0, 0x2c(r31)
    lfs f1, 0x8(r29)
    lfs f0, 0x8(r30)
    fadds f0, f1, f0
    fmuls f0, f2, f0
    stfs f0, 0x30(r31)
    b lbl_800884B4
lbl_80088478:
    cmplwi r29, 0x0
    beq lbl_8008849C
    lfs f0, 0x0(r29)
    stfs f0, 0x28(r31)
    lfs f0, 0x4(r29)
    stfs f0, 0x2c(r31)
    lfs f0, 0x8(r29)
    stfs f0, 0x30(r31)
    b lbl_800884B4
lbl_8008849C:
    lfs f0, 0x0(r30)
    stfs f0, 0x28(r31)
    lfs f0, 0x4(r30)
    stfs f0, 0x2c(r31)
    lfs f0, 0x8(r30)
    stfs f0, 0x30(r31)
lbl_800884B4:
    stfs f29, 0x34(r31)
    li r0, 0x0
    mr r3, r31
    stfs f30, 0x38(r31)
    stfs f31, 0x3c(r31)
    stw r0, 0x0(r31)
    stw r28, 0x4(r31)
    bl TskExecFunc
    mr r3, r31
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    psq_l f30, 0x38(r1), 0, 0
    lfd f30, 0x30(r1)
    psq_l f29, 0x28(r1), 0, 0
    lfd f29, 0x20(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r0, 0x54(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_80088510() {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0xa4(r1)
    stw r31, 0x9c(r1)
    mr r31, r3
    beq lbl_8008854C
    clrlwi. r0, r4, 31
    beq lbl_80088544
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x0(r31)
    b lbl_80089210
lbl_80088544:
    li r3, 0x0
    b lbl_80089210
lbl_8008854C:
    lwz r0, 0x0(r31)
    cmpwi r0, 0xf0
    beq lbl_800891FC
    bge lbl_80088574
    cmpwi r0, 0x1
    beq lbl_800885C8
    bge lbl_8008920C
    cmpwi r0, 0x0
    bge lbl_80088580
    b lbl_8008920C
lbl_80088574:
    cmpwi r0, 0xf2
    bge lbl_8008920C
    b lbl_80089204
lbl_80088580:
    li r0, 0x1c
    li r3, 0x89
    stw r0, 0x8(r31)
    li r0, 0xf00
    stw r3, 0xc(r31)
    stw r0, 0x10(r31)
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_800885B4
    lfs f1, 0x34(r31)
    lfs f0, lbl_8027936C(r2)
    fdivs f0, f1, f0
    stfs f0, 0x40(r31)
lbl_800885B4:
    li r0, 0x4
    stw r0, 0x14(r31)
    lwz r3, 0x0(r31)
    addi r0, r3, 0x1
    stw r0, 0x0(r31)
lbl_800885C8:
    lwz r3, 0x4(r31)
    li r9, 0x600
    clrlwi r0, r3, 28
    cmpwi r0, 0x2
    beq lbl_80088618
    bge lbl_800885F0
    cmpwi r0, 0x0
    beq lbl_80088600
    bge lbl_8008860C
    b lbl_80088638
lbl_800885F0:
    cmpwi r0, 0x4
    beq lbl_80088630
    bge lbl_80088638
    b lbl_80088624
lbl_80088600:
    ori r0, r9, 0x17
    clrlwi r9, r0, 16
    b lbl_80088638
lbl_8008860C:
    ori r0, r9, 0x27
    clrlwi r9, r0, 16
    b lbl_80088638
lbl_80088618:
    ori r0, r9, 0x37
    clrlwi r9, r0, 16
    b lbl_80088638
lbl_80088624:
    ori r0, r9, 0x47
    clrlwi r9, r0, 16
    b lbl_80088638
lbl_80088630:
    ori r0, r9, 0x7
    clrlwi r9, r0, 16
lbl_80088638:
    rlwinm r0, r3, 0, 24, 27
    cmpwi r0, 0x80
    beq lbl_80088B74
    bge lbl_80088678
    cmpwi r0, 0x20
    beq lbl_80088908
    bge lbl_8008866C
    cmpwi r0, 0x10
    beq lbl_800887A4
    bge lbl_80089088
    cmpwi r0, 0x0
    beq lbl_8008869C
    b lbl_80089088
lbl_8008866C:
    cmpwi r0, 0x30
    beq lbl_80088A10
    b lbl_80089088
lbl_80088678:
    cmpwi r0, 0xa0
    beq lbl_80088DA4
    bge lbl_80088690
    cmpwi r0, 0x90
    beq lbl_80088C8C
    b lbl_80089088
lbl_80088690:
    cmpwi r0, 0xb0
    beq lbl_80088F18
    b lbl_80089088
lbl_8008869C:
    li r4, 0x1
    li r0, -0x100
    cmpwi r4, 0x22
    stw r0, 0x8(r1)
    bge lbl_80089088
    li r0, 0x4
    addi r3, r1, 0xc
    mtctr r0
lbl_800886BC:
    lwz r0, 0x10(r31)
    addi r4, r4, 0x8
    srawi r0, r0, 4
    oris r0, r0, 0xffff
    ori r0, r0, 0xff0f
    stw r0, 0x0(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    oris r0, r0, 0xffff
    ori r0, r0, 0xff0f
    stw r0, 0x4(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    oris r0, r0, 0xffff
    ori r0, r0, 0xff0f
    stw r0, 0x8(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    oris r0, r0, 0xffff
    ori r0, r0, 0xff0f
    stw r0, 0xc(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    oris r0, r0, 0xffff
    ori r0, r0, 0xff0f
    stw r0, 0x10(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    oris r0, r0, 0xffff
    ori r0, r0, 0xff0f
    stw r0, 0x14(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    oris r0, r0, 0xffff
    ori r0, r0, 0xff0f
    stw r0, 0x18(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    oris r0, r0, 0xffff
    ori r0, r0, 0xff0f
    stw r0, 0x1c(r3)
    addi r3, r3, 0x20
    bdnz lbl_800886BC
    slwi r3, r4, 2
    addi r5, r1, 0x8
    subfic r0, r4, 0x22
    add r5, r5, r3
    mtctr r0
    cmpwi r4, 0x22
    bge lbl_80089088
lbl_80088784:
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    oris r0, r0, 0xffff
    ori r0, r0, 0xff0f
    stw r0, 0x0(r5)
    addi r5, r5, 0x4
    bdnz lbl_80088784
    b lbl_80089088
lbl_800887A4:
    li r4, 0x1
    li r0, 0x0
    cmpwi r4, 0x22
    stw r0, 0x8(r1)
    bge lbl_80089088
    li r0, 0x2
    addi r3, r1, 0xc
    mtctr r0
lbl_800887C4:
    lwz r0, 0x10(r31)
    addi r4, r4, 0x10
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x0(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x4(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x8(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0xc(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x10(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x14(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x18(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x1c(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x20(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x24(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x28(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x2c(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x30(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x34(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x38(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x3c(r3)
    addi r3, r3, 0x40
    bdnz lbl_800887C4
    slwi r3, r4, 2
    addi r5, r1, 0x8
    subfic r0, r4, 0x22
    add r5, r5, r3
    mtctr r0
    cmpwi r4, 0x22
    bge lbl_80089088
lbl_800888EC:
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x0(r5)
    addi r5, r5, 0x4
    bdnz lbl_800888EC
    b lbl_80089088
lbl_80088908:
    li r4, 0x1
    li r0, -0x1
    cmpwi r4, 0x22
    stw r0, 0x8(r1)
    bge lbl_80089088
    li r0, 0x4
    addi r3, r1, 0xc
    mtctr r0
lbl_80088928:
    lwz r0, 0x10(r31)
    addi r4, r4, 0x8
    srawi r0, r0, 4
    oris r0, r0, 0xffff
    ori r0, r0, 0xff0f
    stw r0, 0x0(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    oris r0, r0, 0xffff
    ori r0, r0, 0xff0f
    stw r0, 0x4(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    oris r0, r0, 0xffff
    ori r0, r0, 0xff0f
    stw r0, 0x8(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    oris r0, r0, 0xffff
    ori r0, r0, 0xff0f
    stw r0, 0xc(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    oris r0, r0, 0xffff
    ori r0, r0, 0xff0f
    stw r0, 0x10(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    oris r0, r0, 0xffff
    ori r0, r0, 0xff0f
    stw r0, 0x14(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    oris r0, r0, 0xffff
    ori r0, r0, 0xff0f
    stw r0, 0x18(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    oris r0, r0, 0xffff
    ori r0, r0, 0xff0f
    stw r0, 0x1c(r3)
    addi r3, r3, 0x20
    bdnz lbl_80088928
    slwi r3, r4, 2
    addi r5, r1, 0x8
    subfic r0, r4, 0x22
    add r5, r5, r3
    mtctr r0
    cmpwi r4, 0x22
    bge lbl_80089088
lbl_800889F0:
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    oris r0, r0, 0xffff
    ori r0, r0, 0xff0f
    stw r0, 0x0(r5)
    addi r5, r5, 0x4
    bdnz lbl_800889F0
    b lbl_80089088
lbl_80088A10:
    li r4, 0x1
    li r0, 0xff
    cmpwi r4, 0x22
    stw r0, 0x8(r1)
    bge lbl_80089088
    li r0, 0x2
    addi r3, r1, 0xc
    mtctr r0
lbl_80088A30:
    lwz r0, 0x10(r31)
    addi r4, r4, 0x10
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x0(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x4(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x8(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0xc(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x10(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x14(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x18(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x1c(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x20(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x24(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x28(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x2c(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x30(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x34(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x38(r3)
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x3c(r3)
    addi r3, r3, 0x40
    bdnz lbl_80088A30
    slwi r3, r4, 2
    addi r5, r1, 0x8
    subfic r0, r4, 0x22
    add r5, r5, r3
    mtctr r0
    cmpwi r4, 0x22
    bge lbl_80089088
lbl_80088B58:
    lwz r0, 0x10(r31)
    srawi r0, r0, 4
    ori r0, r0, 0xf
    stw r0, 0x0(r5)
    addi r5, r5, 0x4
    bdnz lbl_80088B58
    b lbl_80089088
lbl_80088B74:
    li r4, 0x1
    li r0, -0x100
    cmpwi r4, 0x22
    stw r0, 0x8(r1)
    bge lbl_80089088
    lis r6, 0x1111
    li r5, 0x4
    addi r3, r1, 0xc
    addi r0, r6, 0x1100
    mtctr r5
lbl_80088B9C:
    lwz r5, 0x10(r31)
    addi r4, r4, 0x8
    srawi r5, r5, 8
    mullw r5, r5, r0
    ori r5, r5, 0xff
    stw r5, 0x0(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    ori r5, r5, 0xff
    stw r5, 0x4(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    ori r5, r5, 0xff
    stw r5, 0x8(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    ori r5, r5, 0xff
    stw r5, 0xc(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    ori r5, r5, 0xff
    stw r5, 0x10(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    ori r5, r5, 0xff
    stw r5, 0x14(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    ori r5, r5, 0xff
    stw r5, 0x18(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    ori r5, r5, 0xff
    stw r5, 0x1c(r3)
    addi r3, r3, 0x20
    bdnz lbl_80088B9C
    lis r3, 0x1111
    slwi r5, r4, 2
    addi r6, r1, 0x8
    subfic r0, r4, 0x22
    add r6, r6, r5
    addi r3, r3, 0x1100
    mtctr r0
    cmpwi r4, 0x22
    bge lbl_80089088
lbl_80088C6C:
    lwz r0, 0x10(r31)
    srawi r0, r0, 8
    mullw r0, r0, r3
    ori r0, r0, 0xff
    stw r0, 0x0(r6)
    addi r6, r6, 0x4
    bdnz lbl_80088C6C
    b lbl_80089088
lbl_80088C8C:
    li r4, 0x1
    li r0, -0x1
    cmpwi r4, 0x22
    stw r0, 0x8(r1)
    bge lbl_80089088
    lis r6, 0x1111
    li r5, 0x4
    addi r3, r1, 0xc
    addi r0, r6, 0x1100
    mtctr r5
lbl_80088CB4:
    lwz r5, 0x10(r31)
    addi r4, r4, 0x8
    srawi r5, r5, 8
    mullw r5, r5, r0
    ori r5, r5, 0xff
    stw r5, 0x0(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    ori r5, r5, 0xff
    stw r5, 0x4(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    ori r5, r5, 0xff
    stw r5, 0x8(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    ori r5, r5, 0xff
    stw r5, 0xc(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    ori r5, r5, 0xff
    stw r5, 0x10(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    ori r5, r5, 0xff
    stw r5, 0x14(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    ori r5, r5, 0xff
    stw r5, 0x18(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    ori r5, r5, 0xff
    stw r5, 0x1c(r3)
    addi r3, r3, 0x20
    bdnz lbl_80088CB4
    lis r3, 0x1111
    slwi r5, r4, 2
    addi r6, r1, 0x8
    subfic r0, r4, 0x22
    add r6, r6, r5
    addi r3, r3, 0x1100
    mtctr r0
    cmpwi r4, 0x22
    bge lbl_80089088
lbl_80088D84:
    lwz r0, 0x10(r31)
    srawi r0, r0, 8
    mullw r0, r0, r3
    ori r0, r0, 0xff
    stw r0, 0x0(r6)
    addi r6, r6, 0x4
    bdnz lbl_80088D84
    b lbl_80089088
lbl_80088DA4:
    li r4, 0x1
    li r0, -0x100
    cmpwi r4, 0x22
    stw r0, 0x8(r1)
    bge lbl_80089088
    lis r6, 0x1111
    li r5, 0x2
    addi r3, r1, 0xc
    addi r0, r6, 0x1100
    mtctr r5
lbl_80088DCC:
    lwz r5, 0x10(r31)
    addi r4, r4, 0x10
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x0(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x4(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x8(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0xc(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x10(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x14(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x18(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x1c(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x20(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x24(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x28(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x2c(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x30(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x34(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x38(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x3c(r3)
    addi r3, r3, 0x40
    bdnz lbl_80088DCC
    lis r3, 0x1111
    slwi r5, r4, 2
    addi r6, r1, 0x8
    subfic r0, r4, 0x22
    add r6, r6, r5
    addi r3, r3, 0x1100
    mtctr r0
    cmpwi r4, 0x22
    bge lbl_80089088
lbl_80088EFC:
    lwz r0, 0x10(r31)
    srawi r0, r0, 8
    mullw r0, r0, r3
    stw r0, 0x0(r6)
    addi r6, r6, 0x4
    bdnz lbl_80088EFC
    b lbl_80089088
lbl_80088F18:
    li r4, 0x1
    li r0, -0x1
    cmpwi r4, 0x22
    stw r0, 0x8(r1)
    bge lbl_80089088
    lis r6, 0x1111
    li r5, 0x2
    addi r3, r1, 0xc
    addi r0, r6, 0x1100
    mtctr r5
lbl_80088F40:
    lwz r5, 0x10(r31)
    addi r4, r4, 0x10
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x0(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x4(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x8(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0xc(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x10(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x14(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x18(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x1c(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x20(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x24(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x28(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x2c(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x30(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x34(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x38(r3)
    lwz r5, 0x10(r31)
    srawi r5, r5, 8
    mullw r5, r5, r0
    stw r5, 0x3c(r3)
    addi r3, r3, 0x40
    bdnz lbl_80088F40
    lis r3, 0x1111
    slwi r5, r4, 2
    addi r6, r1, 0x8
    subfic r0, r4, 0x22
    add r6, r6, r5
    addi r3, r3, 0x1100
    mtctr r0
    cmpwi r4, 0x22
    bge lbl_80089088
lbl_80089070:
    lwz r0, 0x10(r31)
    srawi r0, r0, 8
    mullw r0, r0, r3
    stw r0, 0x0(r6)
    addi r6, r6, 0x4
    bdnz lbl_80089070
lbl_80089088:
    lwz r3, 0x4(r31)
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_800890BC
    lfs f1, 0x34(r31)
    addi r3, r31, 0x28
    lfs f2, lbl_80279370(r2)
    addi r4, r1, 0x8
    addi r5, r31, 0x38
    li r6, 0x20
    lis r7, 0x1000
    li r8, 0x0
    bl fn_8007DA6C
    b lbl_80089110
lbl_800890BC:
    rlwinm. r0, r3, 0, 22, 22
    beq lbl_800890EC
    lfs f1, 0x34(r31)
    addi r3, r31, 0x28
    lfs f2, lbl_80279370(r2)
    addi r4, r1, 0x8
    addi r5, r31, 0x38
    li r6, 0x20
    li r7, 0x0
    li r8, 0x0
    bl fn_8007DA6C
    b lbl_80089110
lbl_800890EC:
    lfs f1, 0x34(r31)
    addi r3, r31, 0x28
    lfs f2, lbl_80279370(r2)
    addi r4, r1, 0x8
    addi r5, r31, 0x38
    li r6, 0x20
    lis r7, 0x1000
    li r8, 0x0
    bl fn_8007DA6C
lbl_80089110:
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_80089160
    lwz r0, 0x14(r31)
    cmpwi r0, 0x0
    beq lbl_80089160
    li r3, 0x0
    li r4, 0x0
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
    bl set_rgba
    bl fn_800849C0
lbl_80089160:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_800891F0
    lwz r3, 0x14(r31)
    cmpwi r3, 0x0
    beq lbl_80089184
    subi r0, r3, 0x1
    stw r0, 0x14(r31)
lbl_80089184:
    lwz r3, 0xc(r31)
    lwz r0, 0x10(r31)
    subf r0, r3, r0
    stw r0, 0x10(r31)
    lwz r3, 0x8(r31)
    subic. r0, r3, 0x1
    stw r0, 0x8(r31)
    bgt lbl_800891B0
    li r0, 0xf0
    stw r0, 0x0(r31)
    b lbl_8008920C
lbl_800891B0:
    lwz r0, 0x8(r31)
    cmpwi r0, 0xe
    bge lbl_8008920C
    lwz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_800891DC
    lfs f1, 0x34(r31)
    lfs f0, 0x40(r31)
    fsubs f0, f1, f0
    stfs f0, 0x34(r31)
    b lbl_8008920C
lbl_800891DC:
    lfs f1, 0x34(r31)
    lfs f0, lbl_80279374(r2)
    fmuls f0, f1, f0
    stfs f0, 0x34(r31)
    b lbl_8008920C
lbl_800891F0:
    li r3, 0x1
    bl fn_800883B4
    b lbl_8008920C
lbl_800891FC:
    li r0, 0xf1
    stw r0, 0x0(r31)
lbl_80089204:
    mr r3, r31
    bl TskFree
lbl_8008920C:
    li r3, 0x0
lbl_80089210:
    lwz r0, 0xa4(r1)
    lwz r31, 0x9c(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

asm void call_zz_80090800_() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_80090800
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80089244() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    bl fn_800907F4
    lwz r0, 0x4(r3)
    lis r4, lbl_8020C010@ha
    addi r4, r4, lbl_8020C010@l
    mr r31, r3
    stw r0, 0x8(r3)
    lwz r0, 0x8(r3)
    slwi r0, r0, 2
    lwzx r12, r4, r0
    mtctr r12
    bctrl
    mr r3, r31
    li r4, 0x1
    bl fn_800903A0
    lwz r0, 0x8(r31)
    lis r3, lbl_8020C074@ha
    addi r4, r3, lbl_8020C074@l
    mr r3, r31
    slwi r0, r0, 2
    lwzx r12, r4, r0
    mtctr r12
    bctrl
    mr r3, r31
    bl fn_80090354
    lwz r3, 0x8(r31)
    lwz r0, 0x4(r31)
    cmpw r3, r0
    beq lbl_800892DC
    li r0, 0x0
    sth r0, 0xe(r31)
    sth r0, 0xc(r31)
    lwz r0, 0x10(r31)
    rlwinm r0, r0, 0, 31, 25
    stw r0, 0x10(r31)
lbl_800892DC:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x18
    bne lbl_800892F0
    li r3, 0x0
    b lbl_800892F4
lbl_800892F0:
    li r3, 0x1
lbl_800892F4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80089308() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_802017B0@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_802017B0@l
    bl fn_8009076C
    li r3, 0x2
    li r4, 0x2000
    li r5, 0x166c
    bl fn_80090754
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    bl fn_8009073C
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    bl fn_8009072C
    li r3, 0x84
    li r4, 0x170
    bl fn_80090718
    li r3, 0x18
    li r4, 0x18
    bl fn_80090704
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80089374() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r3
    lis r3, lbl_802017B0@ha
    stw r29, 0x14(r1)
    addi r29, r3, lbl_802017B0@l
    stw r28, 0x10(r1)
    lbz r0, 0xb4(r30)
    cmplwi r0, 0x0
    beq lbl_80089420
    lbz r3, 0x43(r30)
    bl fn_8008EBB4
    lhz r0, 0xd0(r30)
    mullw r3, r0, r3
    bl fn_80090570
    lis r4, lbl_8020BE90@ha
    lwz r31, 0xb8(r30)
    addi r0, r4, lbl_8020BE90@l
    mr r28, r3
    addi r4, r29, 0x10
    mr r3, r0
    bl fn_8008D6B0
    la r3, lbl_80279378(r2)
    bl SLIB_LoadMallocBFile
    li r4, -0x1
    bl fn_8008CA94
    mr r0, r3
    la r3, lbl_80279378(r2)
    mr r29, r0
    bl SLIB_LoadMallocBFile
    li r4, -0x1
    bl fn_8008CA94
    lis r6, lbl_8020C004@ha
    lis r7, lbl_8020BE90@ha
    mr r5, r3
    mr r4, r29
    addi r3, r7, lbl_8020BE90@l
    addi r6, r6, lbl_8020C004@l
    bl fn_8008CC08
    b lbl_800894A4
lbl_80089420:
    lbz r3, 0x43(r30)
    bl fn_8008EBB4
    lhz r0, 0xb0(r30)
    mullw r3, r0, r3
    bl fn_80090570
    lwz r31, 0x9c(r30)
    mr r28, r3
    li r3, 0x1
    li r4, 0x0
    bl fn_8008CB00
    cmplwi r3, 0x0
    bne lbl_80089460
    addi r3, r29, 0x1c
    bl SLIB_LoadMallocBFile
    li r4, 0x0
    bl fn_8008CA94
lbl_80089460:
    li r3, 0x1
    li r4, 0x1
    bl fn_8008CB00
    cmplwi r3, 0x0
    bne lbl_80089484
    addi r3, r29, 0x2c
    bl SLIB_LoadMallocBFile
    li r4, 0x1
    bl fn_8008CA94
lbl_80089484:
    lis r3, lbl_8020BE90@ha
    lis r5, lbl_8020C004@ha
    addi r6, r5, lbl_8020C004@l
    li r4, 0x0
    addi r3, r3, lbl_8020BE90@l
    li r5, 0x1
    bl fn_8008CC08
    bl fn_8001B6CC
lbl_800894A4:
    cmplwi r28, 0x0
    bne lbl_800894B4
    li r3, 0x1
    b lbl_800894E8
lbl_800894B4:
    lis r3, lbl_8020BE90@ha
    lwz r4, 0x98(r30)
    addi r3, r3, lbl_8020BE90@l
    mr r5, r31
    li r6, 0x0
    bl fn_8008D70C
    stw r3, 0x48(r30)
    li r3, 0x0
    bl fn_8008C998
    lwz r3, 0x48(r30)
    neg r0, r3
    or r0, r0, r3
    srwi r3, r0, 31
lbl_800894E8:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void save_data_process_if_found() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    li r31, 0x0
    stw r30, 0x8(r1)
    mr r30, r3
    li r3, 0x20
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_80089550
    lbz r3, 0x44(r30)
    rlwinm. r0, r3, 0, 26, 26
    bne lbl_80089554
    clrlwi. r0, r3, 31
    beq lbl_80089554
    li r31, 0x1
    b lbl_80089554
lbl_80089550:
    li r31, 0x1
lbl_80089554:
    cmpwi r31, 0x0
    beq lbl_80089568
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    bl save_data_process
lbl_80089568:
    lwz r0, 0x14(r1)
    li r3, 0x0
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_8008a054_1() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8008A054
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_8008a054_2() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8008A054
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800895C4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, 0x40
    stw r0, 0x14(r1)
    bl fn_80090290
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800895E8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    li r3, 0x2000
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_80089640
    lis r3, 0x400
    bl fn_800907BC
    cmpwi r3, 0x0
    bne lbl_80089640
    mr r3, r31
    li r4, 0x40
    bl fn_80090290
    lbz r4, 0x46(r31)
    lis r5, 0xff00
    mr r3, r31
    subi r4, r4, 0x1
    addi r5, r5, 0xff
    bl fn_8008FBFC
lbl_80089640:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80089654() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, 0x40
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl fn_80090290
    mr r3, r31
    li r4, 0xd
    li r5, -0x1
    bl fn_8009009C
    mr r3, r31
    li r4, 0x0
    bl fn_8008FEC0
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800896A0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lis r3, 0x400
    bl fn_800907BC
    cmpwi r3, 0x0
    bne lbl_800896E8
    mr r3, r31
    li r4, 0x40
    bl fn_80090290
    lbz r4, 0x46(r31)
    lis r5, 0xff00
    mr r3, r31
    subi r4, r4, 0x1
    addi r5, r5, 0xff
    bl fn_8008FBFC
lbl_800896E8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800896FC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, 0x40
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl fn_80090290
    lha r0, 0xc(r31)
    cmpwi r0, 0x2
    bge lbl_80089730
    cmpwi r0, 0x0
    bge lbl_8008973C
    b lbl_80089790
lbl_80089730:
    cmpwi r0, 0x4
    bge lbl_80089790
    b lbl_80089784
lbl_8008973C:
    lis r3, 0x808
    addi r3, r3, 0x80
    bl fn_800907BC
    subis r0, r3, 0x808
    cmplwi r0, 0x80
    bne lbl_80089764
    mr r3, r31
    li r4, 0x6
    li r5, -0x1
    bl fn_8009009C
lbl_80089764:
    mr r3, r31
    li r4, 0xb
    li r5, -0x1
    bl fn_8009009C
    mr r3, r31
    li r4, 0x0
    bl fn_8008FEC0
    b lbl_80089790
lbl_80089784:
    mr r3, r31
    li r4, 0x170
    bl fn_80090168
lbl_80089790:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800897A4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, 0x40
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl fn_80090290
    lis r3, 0x808
    addi r3, r3, 0x80
    bl fn_800907BC
    subis r0, r3, 0x808
    cmplwi r0, 0x80
    bne lbl_800897E8
    mr r3, r31
    li r4, 0x6
    li r5, -0x1
    bl fn_8009009C
lbl_800897E8:
    mr r3, r31
    li r4, 0x10
    li r5, -0x1
    bl fn_8009009C
    lbz r0, 0x17(r31)
    cmplwi r0, 0x2
    bne lbl_80089814
    mr r3, r31
    li r4, 0x1
    bl fn_8008FEC0
    b lbl_80089820
lbl_80089814:
    mr r3, r31
    li r4, 0x0
    bl fn_8008FEC0
lbl_80089820:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80089834() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, 0x40
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl fn_80090290
    lha r0, 0xc(r31)
    cmpwi r0, 0x2
    beq lbl_8008988C
    bge lbl_80089898
    cmpwi r0, 0x0
    bge lbl_8008986C
    b lbl_80089898
lbl_8008986C:
    mr r3, r31
    li r4, 0xa
    li r5, -0x1
    bl fn_8009009C
    mr r3, r31
    li r4, 0x0
    bl fn_8008FEC0
    b lbl_80089898
lbl_8008988C:
    mr r3, r31
    li r4, 0x170
    bl fn_80090168
lbl_80089898:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800898AC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, 0x40
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl fn_80090290
    mr r3, r31
    li r4, 0x170
    bl fn_80090168
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800898E8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lis r3, 0x400
    bl fn_800907BC
    cmpwi r3, 0x0
    bne lbl_80089934
    mr r3, r31
    li r4, 0x40
    bl fn_80090290
    mr r3, r31
    li r4, 0x9
    li r5, -0x1
    bl fn_8009009C
    mr r3, r31
    li r4, 0x0
    bl fn_8008FEC0
lbl_80089934:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80089948() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lis r3, 0x400
    bl fn_800907BC
    cmpwi r3, 0x0
    bne lbl_80089990
    mr r3, r31
    li r4, 0x40
    bl fn_80090290
    lbz r4, 0x46(r31)
    lis r5, 0xff00
    mr r3, r31
    subi r4, r4, 0x1
    addi r5, r5, 0xff
    bl fn_8008FBFC
lbl_80089990:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800899A4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, 0x40
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl fn_80090290
    mr r3, r31
    li r4, 0xe
    li r5, -0x1
    bl fn_8009009C
    lbz r0, 0x17(r31)
    cmplwi r0, 0x2
    bne lbl_800899EC
    mr r3, r31
    li r4, 0x1
    bl fn_8008FEC0
    b lbl_800899F8
lbl_800899EC:
    mr r3, r31
    li r4, 0x0
    bl fn_8008FEC0
lbl_800899F8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80089A0C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, 0x40
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl fn_80090290
    mr r3, r31
    li r4, 0xc
    li r5, -0x1
    bl fn_8009009C
    lbz r0, 0x17(r31)
    cmplwi r0, 0x2
    bne lbl_80089A54
    mr r3, r31
    li r4, 0x1
    bl fn_8008FEC0
    b lbl_80089A60
lbl_80089A54:
    mr r3, r31
    li r4, 0x0
    bl fn_8008FEC0
lbl_80089A60:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80089A74() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, 0x40
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl fn_80090290
    mr r3, r31
    li r4, 0x170
    bl fn_80090168
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80089AB0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, 0x40
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl fn_80090290
    mr r3, r31
    li r4, 0x170
    bl fn_80090168
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80089AEC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r4, 0x40
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl fn_80090290
    lha r0, 0xc(r31)
    cmpwi r0, 0x8
    beq lbl_80089B4C
    bge lbl_80089B24
    cmpwi r0, 0x4
    beq lbl_80089B30
    b lbl_80089B4C
lbl_80089B24:
    cmpwi r0, 0xa
    beq lbl_80089B40
    b lbl_80089B4C
lbl_80089B30:
    mr r3, r31
    li r4, 0x170
    bl fn_80090168
    b lbl_80089B4C
lbl_80089B40:
    mr r3, r31
    li r4, 0x170
    bl fn_80090168
lbl_80089B4C:
    mr r3, r31
    bl language_related_print
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void language_related_print() {
    nofralloc
    stwu r1, -0x130(r1)
    mflr r0
    lis r4, lbl_802017B0@ha
    stw r0, 0x134(r1)
    stmw r25, 0x114(r1)
    mr r26, r3
    addi r30, r4, lbl_802017B0@l
    li r3, 0x0
    bl do_nothing
    li r3, -0x3
    bl fn_80082EDC
    li r3, 0x60
    li r4, 0x80
    bl set_text_position_2
    lis r3, lbl_8022342C@ha
    lwz r28, 0xc4(r26)
    lwz r29, 0xcc(r26)
    addi r31, r3, lbl_8022342C@l
    li r27, 0x0
    b lbl_80089DA0
lbl_80089BB8:
    lbz r0, 0x14(r26)
    lwz r3, 0xc0(r26)
    extsb r0, r0
    lbzx r3, r3, r27
    cmpw r27, r0
    clrlwi r25, r3, 28
    bne lbl_80089BE0
    li r3, -0x1
    bl set_text_color
    b lbl_80089BEC
lbl_80089BE0:
    lis r3, 0x4040
    addi r3, r3, 0x40ff
    bl set_text_color
lbl_80089BEC:
    lwz r3, 0xc0(r26)
    lbzx r3, r3, r27
    rlwinm. r4, r3, 0, 27, 27
    bne lbl_80089C08
    lbz r0, 0xb4(r26)
    cmplw r3, r0
    bge lbl_80089C2C
lbl_80089C08:
    cmpwi r4, 0x0
    beq lbl_80089C24
    lwz r0, 0x34(r31)
    rlwinm. r0, r0, 0, 26, 27
    beq lbl_80089C24
    li r5, 0x0
    b lbl_80089C30
lbl_80089C24:
    li r5, 0x1
    b lbl_80089C30
lbl_80089C2C:
    li r5, 0x0
lbl_80089C30:
    lwz r0, 0xc68(r31)
    cmpwi r0, 0x7
    bge lbl_80089D90
    cmpwi r0, 0x0
    bge lbl_80089C48
    b lbl_80089D90
lbl_80089C48:
    cmpwi r5, 0x0
    beq lbl_80089C78
    mulli r0, r25, 0x6c
    lwz r7, 0x0(r29)
    addi r3, r1, 0x8
    addi r4, r30, 0x3c
    add r6, r28, r0
    addi r5, r27, 0x1
    lwz r8, 0x24(r6)
    crclr 6
    bl sprintf
    b lbl_80089D88
lbl_80089C78:
    cmpwi r4, 0x0
    beq lbl_80089D4C
    lbz r0, 0x5(r29)
    cmplwi r0, 0x6
    bgt lbl_80089D88
    lis r3, jumptable_8020C0D8@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020C0D8@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    addi r3, r1, 0x8
    addi r4, r30, 0x4c
    addi r5, r27, 0x1
    crclr 6
    bl sprintf
    b lbl_80089D88
    addi r3, r1, 0x8
    addi r4, r30, 0x5c
    addi r5, r27, 0x1
    crclr 6
    bl sprintf
    b lbl_80089D88
    addi r3, r1, 0x8
    addi r4, r30, 0x68
    addi r5, r27, 0x1
    crclr 6
    bl sprintf
    b lbl_80089D88
    addi r3, r1, 0x8
    addi r4, r30, 0x78
    addi r5, r27, 0x1
    crclr 6
    bl sprintf
    b lbl_80089D88
    addi r3, r1, 0x8
    addi r4, r30, 0x8c
    addi r5, r27, 0x1
    crclr 6
    bl sprintf
    b lbl_80089D88
    addi r3, r1, 0x8
    addi r4, r30, 0xa0
    addi r5, r27, 0x1
    crclr 6
    bl sprintf
    b lbl_80089D88
    addi r3, r1, 0x8
    addi r4, r30, 0xb4
    addi r5, r27, 0x1
    crclr 6
    bl sprintf
    b lbl_80089D88
lbl_80089D4C:
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_80089D6C
    addi r3, r1, 0x8
    addi r4, r30, 0xc8
    addi r5, r27, 0x1
    crclr 6
    bl sprintf
    b lbl_80089D88
lbl_80089D6C:
    rlwinm. r0, r3, 0, 24, 24
    beq lbl_80089D88
    addi r3, r1, 0x8
    addi r4, r30, 0xdc
    addi r5, r27, 0x1
    crclr 6
    bl sprintf
lbl_80089D88:
    addi r3, r1, 0x8
    bl set_text
lbl_80089D90:
    li r3, 0x8
    bl fn_800830A4
    addi r29, r29, 0x208
    addi r27, r27, 0x1
lbl_80089DA0:
    lbz r0, 0xb4(r26)
    cmpw r27, r0
    blt lbl_80089BB8
    bl fn_800827DC
    li r3, 0x2
    bl set_text_properties
    lmw r25, 0x114(r1)
    lwz r0, 0x134(r1)
    mtlr r0
    addi r1, r1, 0x130
    blr
}

asm void fn_80089DCC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lha r0, 0xc(r3)
    cmpwi r0, 0x4
    bge lbl_80089E34
    li r4, 0x40
    bl fn_80090290
    lis r3, 0x1
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_80089E18
    mr r3, r31
    li r4, 0x8
    li r5, -0x1
    bl fn_8009009C
    b lbl_80089E28
lbl_80089E18:
    mr r3, r31
    li r4, 0x7
    li r5, -0x1
    bl fn_8009009C
lbl_80089E28:
    mr r3, r31
    li r4, 0x0
    bl fn_8008FEC0
lbl_80089E34:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80089E48() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    li r3, 0x2000
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_80089E84
    mr r3, r31
    li r4, 0x40
    bl fn_80090290
    mr r3, r31
    li r4, 0x170
    bl fn_80090168
lbl_80089E84:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80089E98() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    li r3, 0x2000
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_80089ED4
    mr r3, r31
    li r4, 0x40
    bl fn_80090290
    mr r3, r31
    li r4, 0x170
    bl fn_80090168
lbl_80089ED4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80089EE8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    li r3, 0x2000
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_80089F24
    mr r3, r31
    li r4, 0x40
    bl fn_80090290
    mr r3, r31
    li r4, 0x170
    bl fn_80090168
lbl_80089F24:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80089F38() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lha r0, 0x18(r3)
    cmpwi r0, 0x0
    beq lbl_80089F64
    li r4, 0x170
    bl fn_80090168
    b lbl_80089F90
lbl_80089F64:
    lis r3, 0x1
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_80089F84
    mr r3, r31
    li r4, 0x3
    bl fn_8008FD68
    b lbl_80089F90
lbl_80089F84:
    mr r3, r31
    li r4, 0x2
    bl fn_8008FD68
lbl_80089F90:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80089FA4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    li r3, 0x2000
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008A000
    li r3, 0x20
    bl fn_800907BC
    cmpwi r3, 0x0
    bne lbl_80089FE8
    li r3, 0x80
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008A000
lbl_80089FE8:
    mr r3, r31
    li r4, 0x40
    bl fn_80090290
    mr r3, r31
    li r4, 0x170
    bl fn_80090168
lbl_8008A000:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_8008a054_3() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8008A054
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void call_zz_8008a054_4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_8008A054
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008A054() {
    nofralloc
    blr
}

asm void fn_8008A058() {
    nofralloc
    blr
}

asm void fn_8008A05C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl fn_800905E4
    bl fn_80090514
    bl fn_8009067C
    li r0, 0x18
    stw r0, 0x4(r31)
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008A098() {
    nofralloc
    blr
}

asm void fn_8008A09C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r3
    lis r3, 0x400
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008A0E0
    li r3, 0x1
    bl fn_80090490
    li r0, 0x17
    stw r0, 0x4(r30)
    b lbl_8008A514
lbl_8008A0E0:
    li r3, 0x20
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008A374
    li r3, 0x80
    bl fn_800907BC
    lha r0, 0xc(r30)
    cntlzw r3, r3
    srwi r31, r3, 5
    cmpwi r0, 0x1
    beq lbl_8008A248
    lbz r0, 0x43(r30)
    cmplwi r0, 0x0
    bne lbl_8008A150
    cmpwi r31, 0x0
    beq lbl_8008A150
    li r3, 0x1
    bl fn_80090490
    li r3, -0x2001
    bl fn_800907CC
    li r3, 0x0
    li r0, 0x4
    stb r3, 0x14(r30)
    lbz r3, 0x43(r30)
    addi r3, r3, 0x1
    stb r3, 0x43(r30)
    stw r0, 0x4(r30)
    b lbl_8008A248
lbl_8008A150:
    li r3, 0x0
    bl fn_80090490
    cmpwi r31, 0x0
    beq lbl_8008A170
    lha r3, 0x58(r30)
    lha r0, 0x5a(r30)
    cmpw r3, r0
    bne lbl_8008A184
lbl_8008A170:
    li r0, 0x0
    stb r0, 0x43(r30)
    lha r0, 0x58(r30)
    stb r0, 0x46(r30)
    b lbl_8008A1B0
lbl_8008A184:
    cmpwi r3, 0x1
    bne lbl_8008A1A0
    li r0, 0x1
    stb r0, 0x43(r30)
    lha r0, 0x5a(r30)
    stb r0, 0x46(r30)
    b lbl_8008A1B0
lbl_8008A1A0:
    li r0, 0x0
    stb r0, 0x43(r30)
    lha r0, 0x58(r30)
    stb r0, 0x46(r30)
lbl_8008A1B0:
    li r3, 0x2000
    bl fn_800907E0
    lbz r0, 0x46(r30)
    cmplwi r0, 0x1
    beq lbl_8008A238
    li r3, 0x1
    bl fn_800907BC
    cmpwi r3, 0x0
    bne lbl_8008A1F8
    lbz r0, 0x44(r30)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_8008A1F8
    lbz r0, 0x46(r30)
    cmplwi r0, 0x9
    beq lbl_8008A1F8
    li r0, 0x8
    stb r0, 0x46(r30)
    b lbl_8008A238
lbl_8008A1F8:
    lbz r0, 0x46(r30)
    cmplwi r0, 0x5
    bne lbl_8008A210
    li r0, 0x13
    stw r0, 0x4(r30)
    b lbl_8008A514
lbl_8008A210:
    cmplwi r0, 0x4
    bne lbl_8008A224
    li r0, 0xe
    stw r0, 0x4(r30)
    b lbl_8008A514
lbl_8008A224:
    cmplwi r0, 0x3
    bne lbl_8008A238
    li r0, 0xd
    stw r0, 0x4(r30)
    b lbl_8008A514
lbl_8008A238:
    li r3, 0x14
    li r0, 0x1
    sth r3, 0x18(r30)
    sth r0, 0xc(r30)
lbl_8008A248:
    mr r29, r30
    addi r31, r31, 0x1
    li r28, 0x0
    b lbl_8008A2B4
lbl_8008A258:
    lha r0, 0x58(r29)
    cmpwi r0, 0x1
    bne lbl_8008A288
    mr r3, r28
    bl CARDProbeAndSet
    cmpwi r3, 0x0
    bne lbl_8008A2AC
    li r3, 0x1
    bl fn_80090490
    li r0, 0x1
    stw r0, 0x4(r30)
    b lbl_8008A2BC
lbl_8008A288:
    mr r3, r28
    bl CARDProbeAndSet2
    cmpwi r3, 0x0
    beq lbl_8008A2AC
    li r3, 0x1
    bl fn_80090490
    li r0, 0x1
    stw r0, 0x4(r30)
    b lbl_8008A2BC
lbl_8008A2AC:
    addi r29, r29, 0x2
    addi r28, r28, 0x1
lbl_8008A2B4:
    cmpw r28, r31
    blt lbl_8008A258
lbl_8008A2BC:
    lha r3, 0x18(r30)
    cmpwi r3, 0x0
    beq lbl_8008A2D4
    subi r0, r3, 0x1
    sth r0, 0x18(r30)
    b lbl_8008A514
lbl_8008A2D4:
    mr r3, r30
    li r4, 0x100
    li r5, 0x0
    bl MsgMoveCursor
    cmpwi r3, 0x0
    beq lbl_8008A514
    cmpwi r3, 0xa
    beq lbl_8008A2F8
    b lbl_8008A514
lbl_8008A2F8:
    lis r3, 0x1
    bl fn_800907BC
    cmpwi r3, 0x0
    bne lbl_8008A340
    lbz r0, 0x46(r30)
    cmplwi r0, 0x8
    bne lbl_8008A340
    lwz r0, 0x8(r30)
    cmpwi r0, 0x10
    bne lbl_8008A334
    li r3, 0x1
    bl fn_80090490
    li r0, 0xb
    stw r0, 0x4(r30)
    b lbl_8008A514
lbl_8008A334:
    li r0, 0x10
    stw r0, 0x4(r30)
    b lbl_8008A514
lbl_8008A340:
    lbz r0, 0x46(r30)
    cmplwi r0, 0xe
    bne lbl_8008A360
    li r3, 0x1
    bl fn_80090490
    li r0, 0x17
    stw r0, 0x4(r30)
    b lbl_8008A514
lbl_8008A360:
    li r3, 0x1
    bl fn_80090490
    li r0, 0xb
    stw r0, 0x4(r30)
    b lbl_8008A514
lbl_8008A374:
    lha r0, 0xc(r30)
    cmpwi r0, 0x0
    bne lbl_8008A3A4
    li r3, 0x0
    bl fn_80090490
    li r3, 0x0
    li r0, 0x14
    stb r3, 0x14(r30)
    sth r0, 0x18(r30)
    lha r3, 0xc(r30)
    addi r0, r3, 0x1
    sth r0, 0xc(r30)
lbl_8008A3A4:
    lbz r0, 0x46(r30)
    cmplwi r0, 0x1
    bne lbl_8008A3CC
    lbz r3, 0x43(r30)
    bl CARDProbeAndSet
    cmpwi r3, 0x0
    bne lbl_8008A3E8
    li r0, 0x1
    stw r0, 0x4(r30)
    b lbl_8008A514
lbl_8008A3CC:
    lbz r3, 0x43(r30)
    bl CARDProbeAndSet2
    cmpwi r3, 0x0
    beq lbl_8008A3E8
    li r0, 0x1
    stw r0, 0x4(r30)
    b lbl_8008A514
lbl_8008A3E8:
    lha r3, 0x18(r30)
    cmpwi r3, 0x0
    beq lbl_8008A400
    subi r0, r3, 0x1
    sth r0, 0x18(r30)
    b lbl_8008A514
lbl_8008A400:
    mr r3, r30
    li r4, 0x100
    li r5, 0x0
    bl MsgMoveCursor
    cmpwi r3, 0x0
    beq lbl_8008A514
    cmpwi r3, 0xa
    beq lbl_8008A424
    b lbl_8008A514
lbl_8008A424:
    lis r3, 0x1
    bl fn_800907BC
    cmpwi r3, 0x0
    bne lbl_8008A44C
    lbz r0, 0x46(r30)
    cmplwi r0, 0x8
    bne lbl_8008A44C
    li r0, 0x10
    stw r0, 0x4(r30)
    b lbl_8008A514
lbl_8008A44C:
    lis r3, 0x2
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008A470
    li r3, 0x1
    bl fn_80090490
    li r0, 0x14
    stw r0, 0x4(r30)
    b lbl_8008A514
lbl_8008A470:
    lbz r0, 0xb4(r30)
    cmplwi r0, 0x0
    beq lbl_8008A4C4
    lbz r0, 0x46(r30)
    cmplwi r0, 0x7
    blt lbl_8008A494
    li r0, 0x8
    stw r0, 0x4(r30)
    b lbl_8008A514
lbl_8008A494:
    li r3, 0x1
    bl fn_80090490
    li r3, 0x80
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008A4B8
    li r0, 0x17
    stw r0, 0x4(r30)
    b lbl_8008A514
lbl_8008A4B8:
    li r0, 0x1
    stw r0, 0x4(r30)
    b lbl_8008A514
lbl_8008A4C4:
    li r3, 0x1
    bl fn_80090490
    li r3, 0x80
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008A50C
    lis r3, 0x1
    addi r3, r3, 0x800
    bl fn_800907BC
    subis r0, r3, 0x1
    cmplwi r0, 0x800
    bne lbl_8008A500
    li r0, 0xb
    stw r0, 0x4(r30)
    b lbl_8008A514
lbl_8008A500:
    li r0, 0x17
    stw r0, 0x4(r30)
    b lbl_8008A514
lbl_8008A50C:
    li r0, 0x1
    stw r0, 0x4(r30)
lbl_8008A514:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8008A534() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lha r0, 0xc(r3)
    cmpwi r0, 0x0
    bne lbl_8008A574
    li r3, 0x1
    li r0, 0x14
    stb r3, 0x14(r31)
    stb r3, 0x17(r31)
    sth r0, 0x18(r31)
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
lbl_8008A574:
    lbz r3, 0x43(r31)
    bl fn_8008EC20
    cmpwi r3, 0x0
    beq lbl_8008A598
    li r0, 0x15
    li r3, 0x1
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008A60C
lbl_8008A598:
    lha r3, 0x18(r31)
    cmpwi r3, 0x0
    beq lbl_8008A5B0
    subi r0, r3, 0x1
    sth r0, 0x18(r31)
    b lbl_8008A60C
lbl_8008A5B0:
    mr r3, r31
    li r4, 0x100
    li r5, 0x200
    bl MsgMoveCursor
    cmpwi r3, 0x0
    beq lbl_8008A60C
    addi r0, r3, 0xa
    cmplwi r0, 0x14
    bgt lbl_8008A60C
    lis r3, jumptable_8020C0F4@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020C0F4@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lbz r0, 0x14(r31)
    extsb. r0, r0
    bne lbl_8008A604
    li r0, 0x1
    stw r0, 0x4(r31)
    b lbl_8008A60C
lbl_8008A604:
    li r0, 0x17
    stw r0, 0x4(r31)
lbl_8008A60C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008A620() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lis r3, 0x400
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008A658
    li r3, 0x1
    bl fn_80090490
    li r0, 0x17
    stw r0, 0x4(r31)
    b lbl_8008A6F0
lbl_8008A658:
    lha r0, 0xc(r31)
    cmpwi r0, 0x0
    bne lbl_8008A688
    li r3, 0x0
    bl fn_80090490
    li r3, 0x0
    li r0, 0x14
    stb r3, 0x14(r31)
    sth r0, 0x18(r31)
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
lbl_8008A688:
    lbz r3, 0x43(r31)
    bl fn_8008EC20
    cmpwi r3, 0x0
    beq lbl_8008A6AC
    li r0, 0x15
    li r3, 0x1
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008A6F0
lbl_8008A6AC:
    lha r3, 0x18(r31)
    cmpwi r3, 0x0
    beq lbl_8008A6C4
    subi r0, r3, 0x1
    sth r0, 0x18(r31)
    b lbl_8008A6F0
lbl_8008A6C4:
    mr r3, r31
    li r4, 0x100
    li r5, 0x0
    bl MsgMoveCursor
    cmpwi r3, 0x0
    beq lbl_8008A6F0
    cmpwi r3, 0xa
    beq lbl_8008A6E8
    b lbl_8008A6F0
lbl_8008A6E8:
    li r0, 0xe
    stw r0, 0x4(r31)
lbl_8008A6F0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008A704() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r3
    lbz r3, 0x43(r3)
    bl fn_8008EC20
    cmpwi r3, 0x0
    beq lbl_8008A73C
    li r0, 0x15
    li r3, 0x1
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008A90C
lbl_8008A73C:
    lha r0, 0xc(r31)
    cmpwi r0, 0x2
    beq lbl_8008A88C
    bge lbl_8008A75C
    cmpwi r0, 0x0
    beq lbl_8008A768
    bge lbl_8008A7C0
    b lbl_8008A90C
lbl_8008A75C:
    cmpwi r0, 0x4
    bge lbl_8008A90C
    b lbl_8008A904
lbl_8008A768:
    li r4, 0x1
    li r0, 0x14
    stb r4, 0x14(r31)
    lis r3, 0x8
    stb r4, 0x17(r31)
    sth r0, 0x18(r31)
    lha r4, 0xc(r31)
    addi r0, r4, 0x1
    sth r0, 0xc(r31)
    bl fn_800907BC
    cmpwi r3, 0x0
    bne lbl_8008A7C0
    lbz r0, 0xb4(r31)
    cmplwi r0, 0x0
    bne lbl_8008A7C0
    li r3, 0x800
    bl fn_800907BC
    cmpwi r3, 0x800
    bne lbl_8008A7C0
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
lbl_8008A7C0:
    lha r3, 0x18(r31)
    cmpwi r3, 0x0
    beq lbl_8008A7D8
    subi r0, r3, 0x1
    sth r0, 0x18(r31)
    b lbl_8008A90C
lbl_8008A7D8:
    mr r3, r31
    li r4, 0x100
    li r5, 0x200
    bl MsgMoveCursor
    cmpwi r3, 0x0
    beq lbl_8008A90C
    addi r0, r3, 0xa
    cmplwi r0, 0x14
    bgt lbl_8008A90C
    lis r3, jumptable_8020C148@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020C148@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lbz r0, 0x14(r31)
    extsb. r0, r0
    bne lbl_8008A830
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
    b lbl_8008A90C
lbl_8008A830:
    lis r3, 0x2
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008A84C
    li r0, 0x14
    stw r0, 0x4(r31)
    b lbl_8008A90C
lbl_8008A84C:
    lbz r0, 0xb4(r31)
    cmplwi r0, 0x0
    beq lbl_8008A864
    li r0, 0x8
    stw r0, 0x4(r31)
    b lbl_8008A90C
lbl_8008A864:
    li r3, 0x80
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008A880
    li r0, 0x17
    stw r0, 0x4(r31)
    b lbl_8008A90C
lbl_8008A880:
    li r0, 0x1
    stw r0, 0x4(r31)
    b lbl_8008A90C
lbl_8008A88C:
    lwz r0, 0x10(r31)
    ori r0, r0, 0xa
    stw r0, 0x10(r31)
    bl fn_800906C0
    lbz r5, 0xb4(r31)
    mr r4, r31
    addi r3, r1, 0x8
    bl fn_8008F704
    lbz r3, 0x43(r31)
    addi r4, r1, 0x8
    lhz r5, 0xb2(r31)
    bl fn_8008D104
    cmpwi r3, 0x0
    stw r3, 0x48(r31)
    beq lbl_8008A8F8
    li r0, 0x15
    stw r0, 0x4(r31)
    lwz r0, 0x48(r31)
    cmpwi r0, 0x6
    beq lbl_8008A8E0
    b lbl_8008A8EC
lbl_8008A8E0:
    li r3, 0x2
    bl fn_8009045C
    b lbl_8008A90C
lbl_8008A8EC:
    li r3, 0xb
    bl fn_8009045C
    b lbl_8008A90C
lbl_8008A8F8:
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
lbl_8008A904:
    li r0, 0xa
    stw r0, 0x4(r31)
lbl_8008A90C:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8008A920() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r3
    lbz r3, 0x43(r3)
    bl fn_8008EC20
    cmpwi r3, 0x0
    beq lbl_8008A958
    li r0, 0x15
    li r3, 0x1
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008AB34
lbl_8008A958:
    lha r0, 0xc(r31)
    cmpwi r0, 0x2
    beq lbl_8008AA7C
    bge lbl_8008A978
    cmpwi r0, 0x0
    beq lbl_8008A984
    bge lbl_8008A9A4
    b lbl_8008AB34
lbl_8008A978:
    cmpwi r0, 0x4
    bge lbl_8008AB34
    b lbl_8008AB20
lbl_8008A984:
    li r3, 0x1
    li r0, 0x14
    stb r3, 0x14(r31)
    stb r3, 0x17(r31)
    sth r0, 0x18(r31)
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
lbl_8008A9A4:
    lha r3, 0x18(r31)
    cmpwi r3, 0x0
    beq lbl_8008A9BC
    subi r0, r3, 0x1
    sth r0, 0x18(r31)
    b lbl_8008AB34
lbl_8008A9BC:
    mr r3, r31
    li r4, 0x100
    li r5, 0x200
    bl MsgMoveCursor
    cmpwi r3, 0x0
    beq lbl_8008AB34
    addi r0, r3, 0xa
    cmplwi r0, 0x14
    bgt lbl_8008AB34
    lis r3, jumptable_8020C19C@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020C19C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lbz r0, 0x14(r31)
    extsb. r0, r0
    bne lbl_8008AA20
    lwz r0, 0x10(r31)
    ori r0, r0, 0xa
    stw r0, 0x10(r31)
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
    b lbl_8008AB34
lbl_8008AA20:
    lis r3, 0x2
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008AA3C
    li r0, 0x14
    stw r0, 0x4(r31)
    b lbl_8008AB34
lbl_8008AA3C:
    lbz r0, 0xb4(r31)
    cmplwi r0, 0x0
    beq lbl_8008AA54
    li r0, 0x8
    stw r0, 0x4(r31)
    b lbl_8008AB34
lbl_8008AA54:
    li r3, 0x80
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008AA70
    li r0, 0x17
    stw r0, 0x4(r31)
    b lbl_8008AB34
lbl_8008AA70:
    li r0, 0x1
    stw r0, 0x4(r31)
    b lbl_8008AB34
lbl_8008AA7C:
    bl fn_800906C0
    lbz r5, 0xb4(r31)
    mr r4, r31
    addi r3, r1, 0x8
    bl fn_8008F704
    lbz r3, 0x43(r31)
    addi r4, r1, 0x8
    lhz r5, 0xb2(r31)
    bl fn_8008D040
    cmpwi r3, 0x0
    stw r3, 0x48(r31)
    beq lbl_8008AB10
    li r0, 0x15
    stw r0, 0x4(r31)
    lwz r0, 0x48(r31)
    cmpwi r0, 0x9
    bge lbl_8008AACC
    cmpwi r0, 0x6
    beq lbl_8008AAF8
    b lbl_8008AB04
lbl_8008AACC:
    cmpwi r0, 0xb
    bge lbl_8008AB04
    lbz r0, 0xb4(r31)
    cmplwi r0, 0x0
    beq lbl_8008AAEC
    li r3, 0x11
    bl fn_8009045C
    b lbl_8008AB34
lbl_8008AAEC:
    li r3, 0xf
    bl fn_8009045C
    b lbl_8008AB34
lbl_8008AAF8:
    li r3, 0x2
    bl fn_8009045C
    b lbl_8008AB34
lbl_8008AB04:
    li r3, 0x9
    bl fn_8009045C
    b lbl_8008AB34
lbl_8008AB10:
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
    b lbl_8008AB34
lbl_8008AB20:
    li r0, 0xa
    stw r0, 0x4(r31)
    lha r3, 0xc(r31)
    subi r0, r3, 0x1
    sth r0, 0xc(r31)
lbl_8008AB34:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8008AB48() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r3
    lbz r3, 0x43(r3)
    bl fn_8008EC20
    cmpwi r3, 0x0
    beq lbl_8008AB80
    li r0, 0x15
    li r3, 0x1
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008ADA8
lbl_8008AB80:
    lwz r0, 0x10(r31)
    ori r0, r0, 0x22
    stw r0, 0x10(r31)
    lha r0, 0xc(r31)
    cmpwi r0, 0x2
    beq lbl_8008ACA8
    bge lbl_8008ABAC
    cmpwi r0, 0x0
    beq lbl_8008ABBC
    bge lbl_8008ABDC
    b lbl_8008ADA8
lbl_8008ABAC:
    cmpwi r0, 0x4
    beq lbl_8008AD58
    bge lbl_8008ADA8
    b lbl_8008ACF0
lbl_8008ABBC:
    li r3, 0x1
    li r0, 0x14
    stb r3, 0x14(r31)
    stb r3, 0x17(r31)
    sth r0, 0x18(r31)
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
lbl_8008ABDC:
    lha r3, 0x18(r31)
    cmpwi r3, 0x0
    beq lbl_8008ABF4
    subi r0, r3, 0x1
    sth r0, 0x18(r31)
    b lbl_8008ADA8
lbl_8008ABF4:
    mr r3, r31
    li r4, 0x100
    li r5, 0x200
    bl MsgMoveCursor
    cmpwi r3, 0x0
    beq lbl_8008ADA8
    addi r0, r3, 0xa
    cmplwi r0, 0x14
    bgt lbl_8008ADA8
    lis r3, jumptable_8020C1F0@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020C1F0@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lbz r0, 0x14(r31)
    extsb. r0, r0
    bne lbl_8008AC4C
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
    b lbl_8008ADA8
lbl_8008AC4C:
    li r3, 0x20
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008AC68
    li r0, 0xc
    stw r0, 0x4(r31)
    b lbl_8008ADA8
lbl_8008AC68:
    lbz r0, 0xb4(r31)
    cmplwi r0, 0x0
    beq lbl_8008AC80
    li r0, 0x8
    stw r0, 0x4(r31)
    b lbl_8008ADA8
lbl_8008AC80:
    li r3, 0x80
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008AC9C
    li r0, 0x17
    stw r0, 0x4(r31)
    b lbl_8008ADA8
lbl_8008AC9C:
    li r0, 0x1
    stw r0, 0x4(r31)
    b lbl_8008ADA8
lbl_8008ACA8:
    lbz r3, 0x43(r31)
    bl fn_8008EC04
    cmpwi r3, 0x0
    beq lbl_8008ACE4
    lbz r3, 0x43(r31)
    bl fn_8008D2D0
    cmpwi r3, 0x0
    stw r3, 0x48(r31)
    beq lbl_8008ACE0
    li r0, 0x15
    li r3, 0x9
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008ADA8
lbl_8008ACE0:
    bl fn_80090638
lbl_8008ACE4:
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
lbl_8008ACF0:
    li r3, 0x20
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008AD14
    mr r4, r31
    addi r3, r1, 0x8
    li r5, 0x0
    bl fn_8008F704
    b lbl_8008AD24
lbl_8008AD14:
    lbz r5, 0xb4(r31)
    mr r4, r31
    addi r3, r1, 0x8
    bl fn_8008F704
lbl_8008AD24:
    lbz r3, 0x43(r31)
    addi r4, r1, 0x8
    bl memory_card_delete
    cmpwi r3, 0x0
    beq lbl_8008AD4C
    li r0, 0x15
    li r3, 0x9
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008ADA8
lbl_8008AD4C:
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
lbl_8008AD58:
    li r3, 0x20
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008AD78
    bl fn_800905E4
    li r0, 0x1
    stw r0, 0x4(r31)
    b lbl_8008ADA8
lbl_8008AD78:
    lbz r0, 0xb4(r31)
    cmplwi r0, 0x0
    beq lbl_8008ADA0
    lwz r4, 0xc0(r31)
    li r5, 0x80
    lbz r3, 0xb6(r31)
    li r0, 0x8
    stbx r5, r4, r3
    stw r0, 0x4(r31)
    b lbl_8008ADA8
lbl_8008ADA0:
    li r0, 0x17
    stw r0, 0x4(r31)
lbl_8008ADA8:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8008ADBC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lbz r3, 0x43(r3)
    bl fn_8008EC20
    cmpwi r3, 0x0
    beq lbl_8008ADF4
    li r0, 0x15
    li r3, 0x1
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008AE8C
lbl_8008ADF4:
    lwz r0, 0x10(r31)
    ori r0, r0, 0x12
    stw r0, 0x10(r31)
    lha r0, 0xc(r31)
    cmpwi r0, 0x1
    beq lbl_8008AE48
    bge lbl_8008AE8C
    cmpwi r0, 0x0
    bge lbl_8008AE1C
    b lbl_8008AE8C
lbl_8008AE1C:
    mr r3, r31
    bl fn_8008F680
    lbz r0, 0xb4(r31)
    cmplwi r0, 0x0
    bne lbl_8008AE38
    li r3, -0x1001
    bl fn_800907CC
lbl_8008AE38:
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
    b lbl_8008AE8C
lbl_8008AE48:
    lbz r3, 0x43(r31)
    bl fn_8008D1C4
    cmpwi r3, 0x0
    stw r3, 0x48(r31)
    beq lbl_8008AE78
    li r3, 0x300
    bl fn_800907E0
    li r0, 0x15
    li r3, 0xc
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008AE8C
lbl_8008AE78:
    bl fn_800905E4
    li r3, -0x301
    bl fn_800907CC
    li r0, 0x4
    stw r0, 0x4(r31)
lbl_8008AE8C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008AEA0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lis r3, 0x400
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008AED8
    li r3, 0x1
    bl fn_80090490
    li r0, 0x17
    stw r0, 0x4(r31)
    b lbl_8008B074
lbl_8008AED8:
    lbz r3, 0x43(r31)
    bl fn_8008EC20
    cmpwi r3, 0x0
    beq lbl_8008AEFC
    li r0, 0x15
    li r3, 0x1
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008B074
lbl_8008AEFC:
    lha r0, 0xc(r31)
    cmpwi r0, 0x1
    beq lbl_8008AF48
    bge lbl_8008AF18
    cmpwi r0, 0x0
    bge lbl_8008AF24
    b lbl_8008B074
lbl_8008AF18:
    cmpwi r0, 0x3
    bge lbl_8008B074
    b lbl_8008B030
lbl_8008AF24:
    li r3, 0x1
    li r0, 0x14
    stb r3, 0x14(r31)
    stb r3, 0x17(r31)
    sth r0, 0x18(r31)
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
    b lbl_8008B074
lbl_8008AF48:
    lha r3, 0x18(r31)
    cmpwi r3, 0x0
    beq lbl_8008AF60
    subi r0, r3, 0x1
    sth r0, 0x18(r31)
    b lbl_8008B074
lbl_8008AF60:
    mr r3, r31
    li r4, 0x100
    li r5, 0x200
    bl MsgMoveCursor
    cmpwi r3, 0x0
    beq lbl_8008B074
    addi r0, r3, 0xa
    cmplwi r0, 0x14
    bgt lbl_8008B074
    lis r3, jumptable_8020C244@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020C244@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lbz r0, 0x14(r31)
    extsb. r0, r0
    bne lbl_8008AFB8
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
    b lbl_8008B074
lbl_8008AFB8:
    li r3, 0x20
    bl fn_800907BC
    cmpwi r3, 0x0
    bne lbl_8008AFE0
    lis r3, 0x1
    addi r3, r3, 0x880
    bl fn_800907BC
    subis r0, r3, 0x1
    cmplwi r0, 0x880
    bne lbl_8008AFEC
lbl_8008AFE0:
    li r0, 0xb
    stw r0, 0x4(r31)
    b lbl_8008B074
lbl_8008AFEC:
    lis r3, 0x2
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008B008
    li r0, 0x14
    stw r0, 0x4(r31)
    b lbl_8008B074
lbl_8008B008:
    li r3, 0x80
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008B024
    li r0, 0x17
    stw r0, 0x4(r31)
    b lbl_8008B074
lbl_8008B024:
    li r0, 0x1
    stw r0, 0x4(r31)
    b lbl_8008B074
lbl_8008B030:
    lbz r3, 0x43(r31)
    bl fn_8008EC04
    cmpwi r3, 0x0
    beq lbl_8008B06C
    lbz r3, 0x43(r31)
    bl fn_8008D2D0
    cmpwi r3, 0x0
    stw r3, 0x48(r31)
    beq lbl_8008B068
    li r0, 0x15
    li r3, 0x9
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008B074
lbl_8008B068:
    bl fn_80090638
lbl_8008B06C:
    li r0, 0xf
    stw r0, 0x4(r31)
lbl_8008B074:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008B088() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lis r3, 0x400
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008B0C0
    li r3, 0x1
    bl fn_80090490
    li r0, 0x17
    stw r0, 0x4(r31)
    b lbl_8008B158
lbl_8008B0C0:
    lha r0, 0xc(r31)
    cmpwi r0, 0x0
    bne lbl_8008B0F0
    li r3, 0x0
    bl fn_80090490
    li r3, 0x0
    li r0, 0x14
    stb r3, 0x14(r31)
    sth r0, 0x18(r31)
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
lbl_8008B0F0:
    lbz r3, 0x43(r31)
    bl fn_8008EC20
    cmpwi r3, 0x0
    beq lbl_8008B114
    li r0, 0x15
    li r3, 0x1
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008B158
lbl_8008B114:
    lha r3, 0x18(r31)
    cmpwi r3, 0x0
    beq lbl_8008B12C
    subi r0, r3, 0x1
    sth r0, 0x18(r31)
    b lbl_8008B158
lbl_8008B12C:
    mr r3, r31
    li r4, 0x100
    li r5, 0x0
    bl MsgMoveCursor
    cmpwi r3, 0x0
    beq lbl_8008B158
    cmpwi r3, 0xa
    beq lbl_8008B150
    b lbl_8008B158
lbl_8008B150:
    li r0, 0xe
    stw r0, 0x4(r31)
lbl_8008B158:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void queryContinueWithoutSaving() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl _queryContinueWithoutSaving
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void _queryContinueWithoutSaving() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    lha r0, 0xc(r3)
    cmpwi r0, 0x0
    bne lbl_8008B220
    li r0, 0x1
    lis r3, 0x1000
    stb r0, 0x14(r31)
    bl fn_800907BC
    cmpwi r3, 0x0
    bne lbl_8008B204
    lbz r0, 0x46(r31)
    cmplwi r0, 0xf
    beq lbl_8008B1EC
    cmplwi r0, 0x11
    beq lbl_8008B1EC
    cmplwi r0, 0x13
    bne lbl_8008B1F8
lbl_8008B1EC:
    li r0, 0x2
    stb r0, 0x17(r31)
    b lbl_8008B20C
lbl_8008B1F8:
    li r0, 0x1
    stb r0, 0x17(r31)
    b lbl_8008B20C
lbl_8008B204:
    li r0, 0x1
    stb r0, 0x17(r31)
lbl_8008B20C:
    li r0, 0x14
    sth r0, 0x18(r31)
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
lbl_8008B220:
    li r3, 0x20
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008B2A8
    li r3, 0x80
    bl fn_800907BC
    cntlzw r0, r3
    mr r29, r31
    srwi r3, r0, 5
    li r28, 0x0
    addi r30, r3, 0x1
    b lbl_8008B29C
lbl_8008B250:
    lha r0, 0x58(r29)
    cmpwi r0, 0x1
    bne lbl_8008B278
    mr r3, r28
    bl CARDProbeAndSet
    cmpwi r3, 0x0
    bne lbl_8008B294
    li r0, 0x1
    stw r0, 0x4(r31)
    b lbl_8008B3B8
lbl_8008B278:
    mr r3, r28
    bl CARDProbeAndSet2
    cmpwi r3, 0x0
    beq lbl_8008B294
    li r0, 0x1
    stw r0, 0x4(r31)
    b lbl_8008B3B8
lbl_8008B294:
    addi r29, r29, 0x2
    addi r28, r28, 0x1
lbl_8008B29C:
    cmpw r28, r30
    blt lbl_8008B250
    b lbl_8008B2EC
lbl_8008B2A8:
    lbz r0, 0x46(r31)
    cmplwi r0, 0x1
    bne lbl_8008B2D0
    lbz r3, 0x43(r31)
    bl CARDProbeAndSet
    cmpwi r3, 0x0
    bne lbl_8008B2EC
    li r0, 0x1
    stw r0, 0x4(r31)
    b lbl_8008B3B8
lbl_8008B2D0:
    lbz r3, 0x43(r31)
    bl CARDProbeAndSet2
    cmpwi r3, 0x0
    beq lbl_8008B2EC
    li r0, 0x1
    stw r0, 0x4(r31)
    b lbl_8008B3B8
lbl_8008B2EC:
    lha r3, 0x18(r31)
    cmpwi r3, 0x0
    beq lbl_8008B304
    subi r0, r3, 0x1
    sth r0, 0x18(r31)
    b lbl_8008B3B8
lbl_8008B304:
    mr r3, r31
    li r4, 0x100
    li r5, 0x200
    bl MsgMoveCursor
    cmpwi r3, 0x0
    beq lbl_8008B3B8
    addi r0, r3, 0xa
    cmplwi r0, 0x14
    bgt lbl_8008B3B8
    lis r3, jumptable_8020C298@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020C298@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lbz r3, 0x14(r31)
    extsb. r0, r3
    bne lbl_8008B364
    lis r3, 0xf800
    subi r3, r3, 0x1
    bl fn_800907CC
    li r0, 0x17
    stw r0, 0x4(r31)
    b lbl_8008B3B8
lbl_8008B364:
    extsb r0, r3
    cmpwi r0, 0x2
    bne lbl_8008B398
    li r3, 0x0
    bl fn_800116D0
    li r3, 0x0
    bl fn_800116D0
    bl GXFlush
    li r3, 0x1
    li r4, 0x0
    li r5, 0x1
    bl OSResetSystem
    b lbl_8008B3B8
lbl_8008B398:
    li r3, 0x300
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008B3B0
    li r3, 0x300
    bl fn_800907E0
lbl_8008B3B0:
    li r0, 0x1
    stw r0, 0x4(r31)
lbl_8008B3B8:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8008B3D8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lbz r3, 0x43(r3)
    bl fn_8008EC20
    cmpwi r3, 0x0
    beq lbl_8008B410
    li r0, 0x15
    li r3, 0x1
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008B6A8
lbl_8008B410:
    lwz r0, 0x10(r31)
    ori r0, r0, 0xa
    stw r0, 0x10(r31)
    lha r0, 0xc(r31)
    cmpwi r0, 0x2
    beq lbl_8008B590
    bge lbl_8008B43C
    cmpwi r0, 0x0
    beq lbl_8008B44C
    bge lbl_8008B52C
    b lbl_8008B6A8
lbl_8008B43C:
    cmpwi r0, 0x4
    beq lbl_8008B638
    bge lbl_8008B6A8
    b lbl_8008B600
lbl_8008B44C:
    lbz r0, 0xb4(r31)
    cmplwi r0, 0x0
    bne lbl_8008B460
    li r3, 0x1000
    bl fn_800907E0
lbl_8008B460:
    lis r4, lbl_8020BE90@ha
    lbz r3, 0x43(r31)
    addi r4, r4, lbl_8020BE90@l
    bl fn_8008D67C
    lbz r0, 0xb4(r31)
    cmplwi r0, 0x0
    beq lbl_8008B4A0
    lhz r0, 0xd0(r31)
    sth r0, 0xb2(r31)
    lwz r3, 0x98(r31)
    lwz r0, 0xb8(r31)
    lwz r4, 0x94(r31)
    lwz r5, 0xbc(r31)
    add r3, r3, r0
    bl memcpy
    b lbl_8008B4C0
lbl_8008B4A0:
    lhz r0, 0xb0(r31)
    sth r0, 0xb2(r31)
    lwz r3, 0x98(r31)
    lwz r0, 0x9c(r31)
    lwz r4, 0x90(r31)
    lwz r5, 0xa0(r31)
    add r3, r3, r0
    bl memcpy
lbl_8008B4C0:
    lbz r3, 0x43(r31)
    bl fn_8008EBB4
    lhz r0, 0xb2(r31)
    mullw r4, r0, r3
    lwz r3, 0x98(r31)
    subi r4, r4, 0x4
    bl fn_8008D480
    lhz r0, 0xb2(r31)
    lwz r5, 0x98(r31)
    slwi r0, r0, 13
    srawi r0, r0, 2
    addze r0, r0
    slwi r4, r0, 2
    subi r0, r4, 0x4
    stwx r3, r5, r0
    lbz r3, 0x43(r31)
    bl fn_8008EBB4
    lhz r0, 0xb2(r31)
    mullw r4, r0, r3
    lwz r3, 0x98(r31)
    bl DCStoreRange
    lbz r3, 0x43(r31)
    li r4, 0x1
    bl memory_card_get_xferred_bytes
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
lbl_8008B52C:
    lbz r3, 0x43(r31)
    li r6, 0x0
    lwz r4, 0x98(r31)
    lhz r5, 0xb2(r31)
    bl fn_8008CE50
    stw r3, 0x48(r31)
    lwz r0, 0x48(r31)
    cmpwi r0, 0x0
    beq lbl_8008B580
    li r0, 0x15
    stw r0, 0x4(r31)
    lwz r0, 0x48(r31)
    cmpwi r0, 0x6
    beq lbl_8008B568
    b lbl_8008B574
lbl_8008B568:
    li r3, 0x2
    bl fn_8009045C
    b lbl_8008B6A8
lbl_8008B574:
    li r3, 0xb
    bl fn_8009045C
    b lbl_8008B6A8
lbl_8008B580:
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
    b lbl_8008B6A8
lbl_8008B590:
    lbz r3, 0x43(r31)
    li r6, 0x0
    lwz r4, 0x98(r31)
    lhz r5, 0xb2(r31)
    bl fn_8008CE10
    stw r3, 0x48(r31)
    lwz r0, 0x48(r31)
    cmpwi r0, 0x1
    beq lbl_8008B6A8
    cmpwi r0, 0x0
    beq lbl_8008B5EC
    li r0, 0x15
    stw r0, 0x4(r31)
    lwz r0, 0x48(r31)
    cmpwi r0, 0x6
    beq lbl_8008B5D4
    b lbl_8008B5E0
lbl_8008B5D4:
    li r3, 0x2
    bl fn_8009045C
    b lbl_8008B6A8
lbl_8008B5E0:
    li r3, 0xb
    bl fn_8009045C
    b lbl_8008B6A8
lbl_8008B5EC:
    bl fn_80090514
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
    b lbl_8008B6A8
lbl_8008B600:
    lbz r3, 0x43(r31)
    bl memory_card_set_status
    lbz r3, 0x43(r31)
    bl fn_8008EBC4
    cmpwi r3, 0x0
    beq lbl_8008B62C
    li r0, 0x15
    li r3, 0xb
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008B6A8
lbl_8008B62C:
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
lbl_8008B638:
    lbz r3, 0x43(r31)
    bl memory_card_get_status
    lbz r3, 0x43(r31)
    bl fn_8008EBC4
    cmpwi r3, 0x0
    beq lbl_8008B664
    li r0, 0x15
    li r3, 0xb
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008B6A8
lbl_8008B664:
    lbz r3, 0x43(r31)
    bl fn_8008EBA0
    lwz r4, 0x24(r3)
    lis r3, lbl_80224B58@ha
    addi r3, r3, lbl_80224B58@l
    li r0, 0x0
    stw r4, 0x4c(r31)
    stw r0, 0x20(r3)
    lbz r3, 0x43(r31)
    bl memory_card_close
    bl fn_8009067C
    lis r3, 0x200
    bl fn_800907E0
    mr r3, r31
    bl fn_8008EEB0
    li r0, 0x17
    stw r0, 0x4(r31)
lbl_8008B6A8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008B6BC() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r3
    stw r30, 0x38(r1)
    lbz r3, 0x43(r3)
    bl fn_8008EC20
    cmpwi r3, 0x0
    beq lbl_8008B6F8
    li r0, 0x15
    li r3, 0x1
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008B9DC
lbl_8008B6F8:
    lwz r0, 0x10(r31)
    ori r0, r0, 0x6
    stw r0, 0x10(r31)
    lha r0, 0xc(r31)
    cmpwi r0, 0x2
    beq lbl_8008B890
    bge lbl_8008B724
    cmpwi r0, 0x0
    beq lbl_8008B730
    bge lbl_8008B82C
    b lbl_8008B9DC
lbl_8008B724:
    cmpwi r0, 0x4
    bge lbl_8008B9DC
    b lbl_8008B904
lbl_8008B730:
    lbz r0, 0xb4(r31)
    cmplwi r0, 0x0
    bne lbl_8008B744
    li r3, -0x1001
    bl fn_800907CC
lbl_8008B744:
    lbz r5, 0xb4(r31)
    mr r4, r31
    addi r3, r1, 0x8
    bl fn_8008F704
    bl fn_800906C0
    lbz r3, 0x43(r31)
    addi r4, r1, 0x8
    lhz r5, 0xb2(r31)
    bl fn_8008D104
    cmpwi r3, 0x0
    stw r3, 0x48(r31)
    beq lbl_8008B7BC
    li r0, 0x15
    stw r0, 0x4(r31)
    lwz r0, 0x48(r31)
    cmpwi r0, 0xb
    beq lbl_8008B798
    bge lbl_8008B7B0
    cmpwi r0, 0x6
    beq lbl_8008B7A4
    b lbl_8008B7B0
lbl_8008B798:
    li r3, 0x7
    bl fn_8009045C
    b lbl_8008B9DC
lbl_8008B7A4:
    li r3, 0x2
    bl fn_8009045C
    b lbl_8008B9DC
lbl_8008B7B0:
    li r3, 0xa
    bl fn_8009045C
    b lbl_8008B9DC
lbl_8008B7BC:
    lbz r3, 0x43(r31)
    bl fn_8008EBA0
    lwz r3, 0x38(r3)
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    bne lbl_8008B7E8
    li r0, 0x15
    li r3, 0x8
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008B9DC
lbl_8008B7E8:
    lbz r3, 0x43(r31)
    bl fn_8008EBB4
    lhz r0, 0xb2(r31)
    mullw r3, r0, r3
    bl fn_80090570
    lwz r0, 0x98(r31)
    cmplwi r0, 0x0
    bne lbl_8008B81C
    li r0, 0x15
    li r3, 0xa
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008B9DC
lbl_8008B81C:
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
    b lbl_8008B9DC
lbl_8008B82C:
    lbz r3, 0x43(r31)
    li r6, 0x0
    lwz r4, 0x98(r31)
    lhz r5, 0xb2(r31)
    bl fn_8008CF68
    stw r3, 0x48(r31)
    lwz r0, 0x48(r31)
    cmpwi r0, 0x0
    beq lbl_8008B880
    li r0, 0x15
    stw r0, 0x4(r31)
    lwz r0, 0x48(r31)
    cmpwi r0, 0x6
    beq lbl_8008B868
    b lbl_8008B874
lbl_8008B868:
    li r3, 0x2
    bl fn_8009045C
    b lbl_8008B9DC
lbl_8008B874:
    li r3, 0xa
    bl fn_8009045C
    b lbl_8008B9DC
lbl_8008B880:
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
    b lbl_8008B9DC
lbl_8008B890:
    lbz r3, 0x43(r31)
    li r6, 0x0
    lwz r4, 0x98(r31)
    lhz r5, 0xb2(r31)
    bl fn_8008CF28
    stw r3, 0x48(r31)
    lwz r0, 0x48(r31)
    cmpwi r0, 0x1
    beq lbl_8008B9DC
    cmpwi r0, 0x0
    beq lbl_8008B8EC
    li r0, 0x15
    stw r0, 0x4(r31)
    lwz r0, 0x48(r31)
    cmpwi r0, 0x6
    beq lbl_8008B8D4
    b lbl_8008B8E0
lbl_8008B8D4:
    li r3, 0x2
    bl fn_8009045C
    b lbl_8008B9DC
lbl_8008B8E0:
    li r3, 0xa
    bl fn_8009045C
    b lbl_8008B9DC
lbl_8008B8EC:
    lbz r3, 0x43(r31)
    bl memory_card_close
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
    b lbl_8008B9DC
lbl_8008B904:
    lbz r3, 0x43(r31)
    bl fn_8008EBB4
    lhz r0, 0xb2(r31)
    mullw r4, r0, r3
    lwz r3, 0x98(r31)
    subi r4, r4, 0x4
    bl fn_8008D480
    lhz r0, 0xb2(r31)
    lwz r6, 0x98(r31)
    slwi r0, r0, 13
    srawi r0, r0, 2
    addze r0, r0
    slwi r4, r0, 2
    subi r0, r4, 0x4
    lwzx r0, r6, r0
    cmplw r3, r0
    beq lbl_8008B95C
    li r0, 0x15
    li r3, 0x8
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008B9DC
lbl_8008B95C:
    lbz r0, 0xb4(r31)
    cmplwi r0, 0x0
    beq lbl_8008B990
    lwz r30, 0xbc(r31)
    lwz r0, 0xb8(r31)
    lwz r3, 0x94(r31)
    mr r5, r30
    add r4, r6, r0
    bl memcpy
    lwz r3, 0x94(r31)
    mr r4, r30
    bl DCStoreRange
    b lbl_8008B9B4
lbl_8008B990:
    lwz r30, 0xa0(r31)
    lwz r0, 0x9c(r31)
    lwz r3, 0x90(r31)
    mr r5, r30
    add r4, r6, r0
    bl memcpy
    lwz r3, 0x90(r31)
    mr r4, r30
    bl DCStoreRange
lbl_8008B9B4:
    bl fn_80090514
    bl fn_8009067C
    mr r3, r31
    bl save_data_process_if_found
    lis r3, 0x100
    bl fn_800907E0
    mr r3, r31
    bl fn_8008EEB0
    li r0, 0x17
    stw r0, 0x4(r31)
lbl_8008B9DC:
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_8008B9F4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lbz r3, 0x43(r3)
    bl fn_8008EC20
    cmpwi r3, 0x0
    beq lbl_8008BA2C
    li r0, 0x15
    li r3, 0x1
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008BBF0
lbl_8008BA2C:
    lha r0, 0xc(r31)
    cmplwi r0, 0x9
    bgt lbl_8008BBF0
    lis r3, jumptable_8020C340@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020C340@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lbz r3, 0xb7(r31)
    li r0, 0xa
    stb r3, 0x16(r31)
    stb r3, 0x15(r31)
    stb r3, 0x14(r31)
    lbz r3, 0xb4(r31)
    subi r3, r3, 0x1
    stb r3, 0x17(r31)
    sth r0, 0x18(r31)
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
    lha r3, 0x18(r31)
    cmpwi r3, 0x0
    beq lbl_8008BA98
    subi r0, r3, 0x1
    sth r0, 0x18(r31)
    b lbl_8008BBF0
lbl_8008BA98:
    mr r3, r31
    li r4, 0x100
    li r5, 0x200
    bl fn_8008F9A4
    cmpwi r3, 0x0
    beq lbl_8008BBF0
    addi r0, r3, 0xa
    cmplwi r0, 0x14
    bgt lbl_8008BBF0
    lis r3, jumptable_8020C2EC@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020C2EC@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lbz r0, 0x14(r31)
    lis r3, 0x1
    stb r0, 0x15(r31)
    stb r0, 0x16(r31)
    lbz r0, 0x14(r31)
    stb r0, 0xb7(r31)
    lbz r0, 0x14(r31)
    stb r0, 0xb6(r31)
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008BB0C
    li r0, 0x8
    sth r0, 0xc(r31)
    b lbl_8008BBF0
lbl_8008BB0C:
    li r0, 0x4
    sth r0, 0xc(r31)
    b lbl_8008BBF0
    li r3, 0x80
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008BB34
    li r0, 0x17
    stw r0, 0x4(r31)
    b lbl_8008BBF0
lbl_8008BB34:
    li r0, 0x1
    stw r0, 0x4(r31)
    b lbl_8008BBF0
    lbz r0, 0x14(r31)
    lwz r3, 0xc0(r31)
    extsb r0, r0
    lbzx r3, r3, r0
    rlwinm. r0, r3, 0, 24, 24
    beq lbl_8008BB6C
    li r0, 0x15
    li r3, 0x7
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008BBF0
lbl_8008BB6C:
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_8008BB88
    li r0, 0x15
    li r3, 0x8
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008BBF0
lbl_8008BB88:
    li r0, 0x9
    stw r0, 0x4(r31)
    b lbl_8008BBF0
    mr r3, r31
    bl fn_80089374
    cmpwi r3, 0x0
    beq lbl_8008BBB8
    li r0, 0x15
    li r3, 0xb
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008BBF0
lbl_8008BBB8:
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
    lbz r0, 0x14(r31)
    lwz r3, 0xc0(r31)
    extsb r0, r0
    lbzx r0, r3, r0
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_8008BBE8
    li r0, 0x11
    stw r0, 0x4(r31)
    b lbl_8008BBF0
lbl_8008BBE8:
    li r0, 0x12
    stw r0, 0x4(r31)
lbl_8008BBF0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008BC04() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lbz r3, 0x43(r3)
    bl fn_8008EC20
    cmpwi r3, 0x0
    beq lbl_8008BC3C
    li r0, 0x15
    li r3, 0x1
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008BDEC
lbl_8008BC3C:
    lha r0, 0xc(r31)
    cmplwi r0, 0x9
    bgt lbl_8008BDEC
    lis r3, jumptable_8020C3BC@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020C3BC@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lis r3, 0x1
    addi r3, r3, 0x880
    bl fn_800907BC
    subis r0, r3, 0x1
    cmplwi r0, 0x880
    bne lbl_8008BC84
    li r0, 0x8
    sth r0, 0xc(r31)
    b lbl_8008BDEC
lbl_8008BC84:
    li r3, 0x1
    li r0, 0x14
    stb r3, 0x14(r31)
    stb r3, 0x17(r31)
    sth r0, 0x18(r31)
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
    lha r3, 0x18(r31)
    cmpwi r3, 0x0
    beq lbl_8008BCBC
    subi r0, r3, 0x1
    sth r0, 0x18(r31)
    b lbl_8008BDEC
lbl_8008BCBC:
    mr r3, r31
    li r4, 0x100
    li r5, 0x200
    bl MsgMoveCursor
    cmpwi r3, 0x0
    beq lbl_8008BDEC
    addi r0, r3, 0xa
    cmplwi r0, 0x14
    bgt lbl_8008BDEC
    lis r3, jumptable_8020C368@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020C368@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lbz r0, 0x14(r31)
    extsb. r0, r0
    bne lbl_8008BD2C
    lis r3, 0x1
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008BD20
    li r0, 0x8
    sth r0, 0xc(r31)
    b lbl_8008BDEC
lbl_8008BD20:
    li r0, 0x4
    sth r0, 0xc(r31)
    b lbl_8008BDEC
lbl_8008BD2C:
    lis r3, 0x2
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008BD48
    li r0, 0x14
    stw r0, 0x4(r31)
    b lbl_8008BDEC
lbl_8008BD48:
    li r3, 0x80
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008BD64
    li r0, 0x17
    stw r0, 0x4(r31)
    b lbl_8008BDEC
lbl_8008BD64:
    li r0, 0x1
    stw r0, 0x4(r31)
    b lbl_8008BDEC
    lbz r0, 0x44(r31)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_8008BD90
    li r0, 0x15
    li r3, 0x8
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008BDEC
lbl_8008BD90:
    li r0, 0x9
    stw r0, 0x4(r31)
    b lbl_8008BDEC
    mr r3, r31
    bl fn_80089374
    cmpwi r3, 0x0
    beq lbl_8008BDC0
    li r0, 0x15
    li r3, 0xb
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008BDEC
lbl_8008BDC0:
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
    lbz r0, 0x44(r31)
    clrlwi. r0, r0, 31
    beq lbl_8008BDE4
    li r0, 0x12
    stw r0, 0x4(r31)
    b lbl_8008BDEC
lbl_8008BDE4:
    li r0, 0x11
    stw r0, 0x4(r31)
lbl_8008BDEC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008BE00() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    lwz r0, 0x10(r3)
    ori r0, r0, 0x2
    stw r0, 0x10(r3)
    lbz r3, 0x43(r3)
    bl fn_8008EC20
    cmpwi r3, 0x0
    beq lbl_8008BE50
    li r0, 0x15
    li r3, 0x1
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008C044
lbl_8008BE50:
    lbz r3, 0x43(r31)
    rlwinm r0, r3, 2, 22, 29
    add r5, r31, r0
    addi r4, r5, 0x5c
    addi r5, r5, 0x64
    bl memory_card_free_blocks
    cmpwi r3, 0x0
    beq lbl_8008BE84
    li r0, 0x15
    li r3, 0x9
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008C044
lbl_8008BE84:
    lbz r0, 0x43(r31)
    lhz r5, 0xb0(r31)
    slwi r4, r0, 2
    lhz r7, 0xd0(r31)
    add r3, r31, r4
    add r0, r5, r7
    lwz r6, 0x5c(r3)
    slwi r0, r0, 13
    cmpw r6, r0
    blt lbl_8008BEC0
    lwz r0, 0x64(r3)
    cmpwi r0, 0x1
    ble lbl_8008BEC0
    li r28, 0x1
    b lbl_8008BEC4
lbl_8008BEC0:
    li r28, 0x0
lbl_8008BEC4:
    slwi r0, r5, 13
    cmpw r6, r0
    blt lbl_8008BEE8
    add r3, r31, r4
    lwz r0, 0x64(r3)
    cmpwi r0, 0x0
    beq lbl_8008BEE8
    li r30, 0x1
    b lbl_8008BEEC
lbl_8008BEE8:
    li r30, 0x0
lbl_8008BEEC:
    slwi r0, r7, 13
    cmpw r6, r0
    blt lbl_8008BF10
    add r3, r31, r4
    lwz r0, 0x64(r3)
    cmpwi r0, 0x0
    beq lbl_8008BF10
    li r29, 0x1
    b lbl_8008BF14
lbl_8008BF10:
    li r29, 0x0
lbl_8008BF14:
    li r3, 0x1
    bl fn_800907BC
    cmpwi r3, 0x0
    bne lbl_8008BFFC
    lbz r3, 0x44(r31)
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_8008BF44
    li r0, 0x15
    li r3, 0x8
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008C044
lbl_8008BF44:
    lbz r0, 0xb4(r31)
    cmplwi r0, 0x0
    beq lbl_8008BFC0
    cmpwi r28, 0x0
    beq lbl_8008BF64
    li r0, 0x17
    stw r0, 0x4(r31)
    b lbl_8008C044
lbl_8008BF64:
    rlwinm. r0, r3, 0, 24, 24
    beq lbl_8008BF80
    li r0, 0x15
    li r3, 0x13
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008C044
lbl_8008BF80:
    cmpwi r29, 0x0
    beq lbl_8008BF94
    li r0, 0x17
    stw r0, 0x4(r31)
    b lbl_8008C044
lbl_8008BF94:
    li r0, 0x15
    stw r0, 0x4(r31)
    lbz r0, 0xb5(r31)
    cmplwi r0, 0x0
    beq lbl_8008BFB4
    li r3, 0xe
    bl fn_8009045C
    b lbl_8008C044
lbl_8008BFB4:
    li r3, 0x11
    bl fn_8009045C
    b lbl_8008C044
lbl_8008BFC0:
    cmpwi r30, 0x0
    beq lbl_8008BFD4
    li r0, 0x17
    stw r0, 0x4(r31)
    b lbl_8008C044
lbl_8008BFD4:
    rlwinm. r0, r3, 0, 24, 24
    beq lbl_8008BFF0
    li r0, 0x15
    li r3, 0xf
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008C044
lbl_8008BFF0:
    li r0, 0x17
    stw r0, 0x4(r31)
    b lbl_8008C044
lbl_8008BFFC:
    lbz r0, 0xb4(r31)
    cmplwi r0, 0x0
    beq lbl_8008C044
    cmpwi r29, 0x0
    beq lbl_8008C01C
    li r0, 0x17
    stw r0, 0x4(r31)
    b lbl_8008C044
lbl_8008C01C:
    li r0, 0x15
    stw r0, 0x4(r31)
    lbz r0, 0xb5(r31)
    cmplwi r0, 0x0
    beq lbl_8008C03C
    li r3, 0xe
    bl fn_8009045C
    b lbl_8008C044
lbl_8008C03C:
    li r3, 0x11
    bl fn_8009045C
lbl_8008C044:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8008C064() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r0, 0x10(r3)
    ori r0, r0, 0x2
    stw r0, 0x10(r3)
    lbz r3, 0x43(r3)
    bl fn_8008EC20
    cmpwi r3, 0x0
    beq lbl_8008C0A8
    li r0, 0x15
    li r3, 0x1
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008C1B8
lbl_8008C0A8:
    lbz r3, 0x43(r31)
    rlwinm r4, r3, 3, 21, 28
    addi r4, r4, 0x70
    add r4, r31, r4
    bl fn_8008D504
    cmpwi r3, 0x0
    beq lbl_8008C0D8
    li r0, 0x15
    li r3, 0x9
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008C1B8
lbl_8008C0D8:
    lis r3, 0x400
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008C118
    mr r3, r31
    bl fn_8008EF94
    cmpwi r3, 0x0
    beq lbl_8008C10C
    li r0, 0x15
    li r3, 0x1
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008C1B8
lbl_8008C10C:
    li r0, 0x17
    stw r0, 0x4(r31)
    b lbl_8008C1B8
lbl_8008C118:
    mr r3, r31
    bl fn_8008F070
    cmpwi r3, 0x0
    beq lbl_8008C13C
    li r0, 0x15
    li r3, 0x1
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008C1B8
lbl_8008C13C:
    mr r3, r31
    bl fn_8008EF08
    cmpwi r3, 0x0
    beq lbl_8008C160
    lis r3, 0x8
    bl fn_800907E0
    li r0, 0x7
    stw r0, 0x4(r31)
    b lbl_8008C1B8
lbl_8008C160:
    lis r3, 0xfff8
    subi r3, r3, 0x1
    bl fn_800907CC
    li r3, 0x20
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008C198
    mr r3, r31
    bl save_data_process_if_found
    li r0, 0x6
    lis r3, 0x800
    stw r0, 0x4(r31)
    bl fn_800907E0
    b lbl_8008C1B8
lbl_8008C198:
    lbz r0, 0xb4(r31)
    cmplwi r0, 0x0
    beq lbl_8008C1B0
    li r0, 0x8
    stw r0, 0x4(r31)
    b lbl_8008C1B8
lbl_8008C1B0:
    li r0, 0x7
    stw r0, 0x4(r31)
lbl_8008C1B8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008C1CC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r0, 0x10(r3)
    ori r0, r0, 0x2
    stw r0, 0x10(r3)
    lbz r3, 0x43(r3)
    bl fn_8008EC20
    cmpwi r3, 0x0
    beq lbl_8008C210
    li r0, 0x15
    li r3, 0x1
    stw r0, 0x4(r31)
    bl fn_8009045C
    b lbl_8008C344
lbl_8008C210:
    lbz r3, 0x43(r31)
    bl fn_8008D2D0
    cmpwi r3, 0x0
    stw r3, 0x48(r31)
    beq lbl_8008C338
    li r0, 0x15
    stw r0, 0x4(r31)
    lwz r0, 0x48(r31)
    cmpwi r0, 0x6
    beq lbl_8008C2B4
    bge lbl_8008C24C
    cmpwi r0, 0x4
    beq lbl_8008C29C
    bge lbl_8008C2A8
    b lbl_8008C2C0
lbl_8008C24C:
    cmpwi r0, 0xc
    beq lbl_8008C258
    b lbl_8008C2C0
lbl_8008C258:
    li r3, 0x300
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008C274
    li r3, 0x2
    bl fn_8009045C
    b lbl_8008C2C8
lbl_8008C274:
    lbz r3, 0x43(r31)
    bl fn_8008EBD4
    cmpwi r3, 0x0
    beq lbl_8008C290
    li r3, 0x3
    bl fn_8009045C
    b lbl_8008C2C8
lbl_8008C290:
    li r3, 0x4
    bl fn_8009045C
    b lbl_8008C2C8
lbl_8008C29C:
    li r3, 0x5
    bl fn_8009045C
    b lbl_8008C2C8
lbl_8008C2A8:
    li r3, 0x6
    bl fn_8009045C
    b lbl_8008C2C8
lbl_8008C2B4:
    li r3, 0x2
    bl fn_8009045C
    b lbl_8008C2C8
lbl_8008C2C0:
    li r3, 0x9
    bl fn_8009045C
lbl_8008C2C8:
    lwz r0, 0x10(r31)
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_8008C344
    lbz r0, 0x46(r31)
    cmpwi r0, 0x4
    beq lbl_8008C310
    bge lbl_8008C2F0
    cmpwi r0, 0x3
    bge lbl_8008C2FC
    b lbl_8008C344
lbl_8008C2F0:
    cmpwi r0, 0x6
    bge lbl_8008C344
    b lbl_8008C324
lbl_8008C2FC:
    li r3, 0xd
    li r0, 0x0
    stw r3, 0x4(r31)
    stb r0, 0x14(r31)
    b lbl_8008C344
lbl_8008C310:
    li r3, 0xe
    li r0, 0x0
    stw r3, 0x4(r31)
    stb r0, 0x14(r31)
    b lbl_8008C344
lbl_8008C324:
    li r3, 0x13
    li r0, 0x0
    stw r3, 0x4(r31)
    stb r0, 0x14(r31)
    b lbl_8008C344
lbl_8008C338:
    bl fn_80090638
    li r0, 0x5
    stw r0, 0x4(r31)
lbl_8008C344:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008C358() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    stw r30, 0x8(r1)
    lwz r0, 0x10(r3)
    ori r0, r0, 0x2
    stw r0, 0x10(r3)
    lha r0, 0xc(r3)
    cmpwi r0, 0x0
    bne lbl_8008C39C
    li r0, 0x1e
    sth r0, 0x18(r31)
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
lbl_8008C39C:
    li r3, 0x0
    bl CARDProbeAndSet
    clrlwi r30, r3, 24
    li r3, 0x1
    bl CARDProbeAndSet
    slwi r0, r3, 4
    lbz r3, 0x42(r31)
    or r0, r30, r0
    clrlwi r30, r0, 24
    cmplw r3, r30
    beq lbl_8008C414
    li r3, -0x301
    bl fn_800907CC
    stb r30, 0x42(r31)
    lbz r0, 0x42(r31)
    cmplwi r0, 0x11
    bne lbl_8008C3EC
    li r0, 0x2
    stb r0, 0x14(r31)
    b lbl_8008C408
lbl_8008C3EC:
    clrlwi. r0, r0, 31
    bne lbl_8008C400
    li r0, 0x0
    stb r0, 0x14(r31)
    b lbl_8008C408
lbl_8008C400:
    li r0, 0x1
    stb r0, 0x14(r31)
lbl_8008C408:
    li r0, 0x0
    sth r0, 0xc(r31)
    b lbl_8008C454
lbl_8008C414:
    lbz r0, 0x14(r31)
    extsb r0, r0
    cmpwi r0, -0x1
    bne lbl_8008C454
    cmplwi r3, 0x11
    bne lbl_8008C438
    li r0, 0x2
    stb r0, 0x14(r31)
    b lbl_8008C454
lbl_8008C438:
    clrlwi. r0, r3, 31
    bne lbl_8008C44C
    li r0, 0x0
    stb r0, 0x14(r31)
    b lbl_8008C454
lbl_8008C44C:
    li r0, 0x1
    stb r0, 0x14(r31)
lbl_8008C454:
    lbz r0, 0x42(r31)
    cmplwi r0, 0x11
    bne lbl_8008C46C
    li r0, 0x0
    stb r0, 0x17(r31)
    b lbl_8008C474
lbl_8008C46C:
    li r0, 0x2
    stb r0, 0x17(r31)
lbl_8008C474:
    lha r3, 0x18(r31)
    cmpwi r3, 0x0
    beq lbl_8008C48C
    subi r0, r3, 0x1
    sth r0, 0x18(r31)
    b lbl_8008C4E4
lbl_8008C48C:
    mr r3, r31
    li r4, 0x100
    li r5, 0x200
    bl fn_8008F814
    addi r0, r3, 0xa
    cmplwi r0, 0x14
    bgt lbl_8008C4E4
    lis r3, jumptable_8020C3E4@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020C3E4@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lbz r3, 0x14(r31)
    cmpwi r3, 0x2
    beq lbl_8008C4DC
    stb r3, 0x43(r31)
    li r0, 0x4
    stw r0, 0x4(r31)
    b lbl_8008C4E4
lbl_8008C4DC:
    li r0, 0x17
    stw r0, 0x4(r31)
lbl_8008C4E4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008C4FC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    li r3, 0x20
    lwz r0, 0x10(r31)
    ori r0, r0, 0x2
    stw r0, 0x10(r31)
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008C678
    lha r3, 0xc(r31)
    cmpwi r3, 0x2
    beq lbl_8008C5D8
    bge lbl_8008C54C
    cmpwi r3, 0x0
    beq lbl_8008C55C
    bge lbl_8008C578
    b lbl_8008C6E8
lbl_8008C54C:
    cmpwi r3, 0x4
    beq lbl_8008C66C
    bge lbl_8008C6E8
    b lbl_8008C60C
lbl_8008C55C:
    addi r3, r3, 0x1
    li r0, 0x1e
    sth r3, 0xc(r31)
    sth r0, 0x18(r31)
    lbz r0, 0x44(r31)
    rlwinm r0, r0, 0, 27, 25
    stb r0, 0x44(r31)
lbl_8008C578:
    li r3, 0x0
    bl CARDProbeAndSet
    cmpwi r3, 0x0
    bne lbl_8008C590
    li r0, 0x0
    sth r0, 0x18(r31)
lbl_8008C590:
    lha r3, 0x18(r31)
    cmpwi r3, 0x0
    beq lbl_8008C5A8
    subi r0, r3, 0x1
    sth r0, 0x18(r31)
    b lbl_8008C6E8
lbl_8008C5A8:
    li r3, 0x0
    bl fn_8008EC20
    cmpwi r3, 0x0
    beq lbl_8008C5C4
    li r0, 0x1
    sth r0, 0x58(r31)
    b lbl_8008C5CC
lbl_8008C5C4:
    li r0, -0x1
    sth r0, 0x58(r31)
lbl_8008C5CC:
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
lbl_8008C5D8:
    lha r4, 0xc(r31)
    li r3, 0x80
    addi r0, r4, 0x1
    sth r0, 0xc(r31)
    bl fn_800907BC
    cmpwi r3, 0x0
    bne lbl_8008C600
    li r0, 0x1e
    sth r0, 0x18(r31)
    b lbl_8008C60C
lbl_8008C600:
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
lbl_8008C60C:
    li r3, 0x1
    bl CARDProbeAndSet
    cmpwi r3, 0x0
    bne lbl_8008C624
    li r0, 0x0
    sth r0, 0x18(r31)
lbl_8008C624:
    lha r3, 0x18(r31)
    cmpwi r3, 0x0
    beq lbl_8008C63C
    subi r0, r3, 0x1
    sth r0, 0x18(r31)
    b lbl_8008C6E8
lbl_8008C63C:
    li r3, 0x1
    bl fn_8008EC20
    cmpwi r3, 0x0
    beq lbl_8008C658
    li r0, 0x1
    sth r0, 0x5a(r31)
    b lbl_8008C660
lbl_8008C658:
    li r0, -0x1
    sth r0, 0x5a(r31)
lbl_8008C660:
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
lbl_8008C66C:
    li r0, 0x4
    stw r0, 0x4(r31)
    b lbl_8008C6E8
lbl_8008C678:
    li r3, 0x80
    bl fn_800907BC
    cmpwi r3, 0x0
    bne lbl_8008C694
    li r0, 0x3
    stw r0, 0x4(r31)
    b lbl_8008C6E8
lbl_8008C694:
    lha r0, 0xc(r31)
    cmpwi r0, 0x0
    bne lbl_8008C6BC
    li r3, 0x0
    li r0, 0x1e
    stb r3, 0x43(r31)
    sth r0, 0x18(r31)
    lha r3, 0xc(r31)
    addi r0, r3, 0x1
    sth r0, 0xc(r31)
lbl_8008C6BC:
    lha r3, 0x18(r31)
    subi r3, r3, 0x1
    extsh. r0, r3
    sth r3, 0x18(r31)
    ble lbl_8008C6E0
    lbz r3, 0x43(r31)
    bl CARDProbeAndSet
    cmpwi r3, 0x0
    bne lbl_8008C6E8
lbl_8008C6E0:
    li r0, 0x4
    stw r0, 0x4(r31)
lbl_8008C6E8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008C6FC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    li r3, 0x20
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008C72C
    li r0, 0x0
    stb r0, 0x43(r31)
    b lbl_8008C734
lbl_8008C72C:
    li r3, 0x2000
    bl fn_800907E0
lbl_8008C734:
    li r4, 0x0
    li r0, -0x1
    sth r4, 0xc(r31)
    li r3, 0x200
    sth r4, 0xe(r31)
    stb r0, 0x14(r31)
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008C764
    li r3, -0x201
    bl fn_800907CC
    b lbl_8008C76C
lbl_8008C764:
    li r3, -0x301
    bl fn_800907CC
lbl_8008C76C:
    li r0, 0x2
    stw r0, 0x4(r31)
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008C788() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    li r3, 0x20
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008C7D0
    li r3, 0x40
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008C7C8
    li r0, 0x18
    stw r0, 0x4(r31)
    b lbl_8008C7E0
lbl_8008C7C8:
    li r3, 0x40
    bl fn_800907E0
lbl_8008C7D0:
    li r3, 0x1
    bl fn_8008ED54
    li r0, 0x1
    stw r0, 0x4(r31)
lbl_8008C7E0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008C7F4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_802017CC@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    addi r3, r4, lbl_802017CC@l
    bl SLIB_LoadMallocBFile
    cmplwi r3, 0x0
    beq lbl_8008C860
    li r4, 0x0
    bl fn_8008CA94
    lis r3, lbl_802017DC@ha
    addi r3, r3, lbl_802017DC@l
    bl SLIB_LoadMallocBFile
    cmplwi r3, 0x0
    beq lbl_8008C860
    li r4, 0x1
    bl fn_8008CA94
    cmpwi r31, 0x0
    beq lbl_8008C860
    li r3, 0x1
    li r4, 0x0
    bl fn_8008CB38
    li r3, 0x1
    li r4, 0x1
    bl fn_8008CB38
lbl_8008C860:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008C874() {
    nofralloc
    lwz r3, 0x8(r3)
    slwi r0, r4, 3
    add r3, r3, r0
    blr
}

asm void fn_8008C884() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r3)
    subis r0, r3, 0x20
    cmplwi r0, 0xaf30
    beq lbl_8008C8C4
    lis r3, lbl_802018A0@ha
    lis r5, lbl_802018AC@ha
    addi r3, r3, lbl_802018A0@l
    li r4, 0x2af
    addi r5, r5, lbl_802018AC@l
    crclr 6
    bl OSPanic
lbl_8008C8C4:
    lwz r0, 0x8(r31)
    li r3, 0x0
    add r0, r0, r31
    stw r0, 0x8(r31)
    b lbl_8008C974
lbl_8008C8D8:
    lwz r4, 0x8(r31)
    rlwinm r5, r3, 3, 13, 28
    lwzx r0, r4, r5
    cmplwi r0, 0x0
    beq lbl_8008C924
    add r0, r31, r0
    stwx r0, r4, r5
    lwz r4, 0x8(r31)
    lwzx r6, r4, r5
    lbz r0, 0x23(r6)
    cmplwi r0, 0x0
    bne lbl_8008C924
    lwz r4, 0x8(r6)
    li r0, 0x1
    add r4, r31, r4
    stw r4, 0x8(r6)
    lwz r4, 0x8(r31)
    lwzx r4, r4, r5
    stb r0, 0x23(r4)
lbl_8008C924:
    lwz r4, 0x8(r31)
    addi r5, r5, 0x4
    lwzx r0, r4, r5
    cmplwi r0, 0x0
    beq lbl_8008C970
    add r0, r31, r0
    stwx r0, r4, r5
    lwz r4, 0x8(r31)
    lwzx r6, r4, r5
    lbz r0, 0x2(r6)
    cmplwi r0, 0x0
    bne lbl_8008C970
    lwz r4, 0x8(r6)
    li r0, 0x1
    add r4, r31, r4
    stw r4, 0x8(r6)
    lwz r4, 0x8(r31)
    lwzx r4, r4, r5
    stb r0, 0x2(r4)
lbl_8008C970:
    addi r3, r3, 0x1
lbl_8008C974:
    lwz r0, 0x4(r31)
    clrlwi r4, r3, 16
    cmplw r4, r0
    blt lbl_8008C8D8
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008C998() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_8020C438@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r4, lbl_8020C438@l
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    mr r29, r3
lbl_8008C9C0:
    lwz r0, 0x0(r31)
    clrlwi. r0, r0, 31
    bne lbl_8008C9D8
    mr r3, r30
    mr r4, r29
    bl fn_8008CA04
lbl_8008C9D8:
    addi r30, r30, 0x1
    addi r31, r31, 0x4
    cmpwi r30, 0x4
    blt lbl_8008C9C0
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8008CA04() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    bl fn_8008CBD4
    cmplwi r3, 0x0
    beq lbl_8008CA2C
    mr r4, r31
    bl fn_8008CA40
lbl_8008CA2C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008CA40() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    beq lbl_8008CA80
    cmpwi r4, 0x0
    beq lbl_8008CA78
    lis r3, lbl_80222BA8@ha
    mr r4, r0
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
lbl_8008CA78:
    li r0, 0x0
    stw r0, 0x0(r31)
lbl_8008CA80:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008CA94() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    bge lbl_8008CAC8
    bl fn_8008CB78
    mr. r31, r3
    bge lbl_8008CAC8
    li r3, -0x1
    b lbl_8008CAE8
lbl_8008CAC8:
    mr r3, r31
    bl fn_8008CBD4
    cmplwi r3, 0x0
    beq lbl_8008CAE4
    stw r30, 0x0(r3)
    mr r3, r30
    bl fn_8008C884
lbl_8008CAE4:
    mr r3, r31
lbl_8008CAE8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008CB00() {
    nofralloc
    cmpwi r4, 0x0
    bge lbl_8008CB10
    li r3, 0x0
    blr
lbl_8008CB10:
    cmpwi r4, 0x4
    blt lbl_8008CB20
    li r3, 0x0
    blr
lbl_8008CB20:
    lis r5, lbl_8020C438@ha
    slwi r0, r4, 2
    addi r4, r5, lbl_8020C438@l
    lwzx r0, r4, r0
    and r3, r3, r0
    blr
}

asm void fn_8008CB38() {
    nofralloc
    cmpwi r4, 0x0
    bge lbl_8008CB48
    li r3, 0x0
    blr
lbl_8008CB48:
    cmpwi r4, 0x4
    blt lbl_8008CB58
    li r3, 0x0
    blr
lbl_8008CB58:
    lis r5, lbl_8020C438@ha
    slwi r6, r4, 2
    addi r4, r5, lbl_8020C438@l
    lwzx r0, r4, r6
    or r0, r0, r3
    stwx r0, r4, r6
    lwzx r3, r4, r6
    blr
}

asm void fn_8008CB78() {
    nofralloc
    lis r3, lbl_8020C448@ha
    lwzu r0, lbl_8020C448@l(r3)
    cmplwi r0, 0x0
    bne lbl_8008CB90
    li r3, 0x0
    blr
lbl_8008CB90:
    lwzu r0, 0x4(r3)
    cmplwi r0, 0x0
    bne lbl_8008CBA4
    li r3, 0x1
    blr
lbl_8008CBA4:
    lwzu r0, 0x4(r3)
    cmplwi r0, 0x0
    bne lbl_8008CBB8
    li r3, 0x2
    blr
lbl_8008CBB8:
    lwz r0, 0x4(r3)
    cmplwi r0, 0x0
    bne lbl_8008CBCC
    li r3, 0x3
    blr
lbl_8008CBCC:
    li r3, -0x1
    blr
}

asm void fn_8008CBD4() {
    nofralloc
    cmpwi r3, 0x0
    bge lbl_8008CBE4
    li r3, 0x0
    blr
lbl_8008CBE4:
    cmpwi r3, 0x4
    blt lbl_8008CBF4
    li r3, 0x0
    blr
lbl_8008CBF4:
    lis r4, lbl_8020C448@ha
    slwi r3, r3, 2
    addi r0, r4, lbl_8020C448@l
    add r3, r0, r3
    blr
}

asm void fn_8008CC08() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    cmpwi r4, 0x0
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    mr r27, r3
    mr r25, r5
    mr r28, r6
    blt lbl_8008CC7C
    mr r3, r4
    bl fn_8008CBD4
    cmplwi r3, 0x0
    bne lbl_8008CC44
    li r3, 0x0
    b lbl_8008CDFC
lbl_8008CC44:
    lwz r3, 0x0(r3)
    li r4, 0x0
    bl fn_8008C874
    mr. r30, r3
    bne lbl_8008CC60
    li r3, 0x0
    b lbl_8008CDFC
lbl_8008CC60:
    lwz r3, 0x0(r30)
    lwz r0, 0x8(r3)
    stw r0, 0x148(r27)
    lwz r3, 0x4(r30)
    lwz r0, 0x8(r3)
    stw r0, 0x14c(r27)
    b lbl_8008CC88
lbl_8008CC7C:
    li r0, 0x0
    stw r0, 0x148(r27)
    stw r0, 0x14c(r27)
lbl_8008CC88:
    cmpwi r25, 0x0
    blt lbl_8008CDF8
    mr r3, r25
    bl fn_8008CBD4
    mr. r31, r3
    bne lbl_8008CCA8
    li r3, 0x0
    b lbl_8008CDFC
lbl_8008CCA8:
    cmplwi r28, 0x0
    beq lbl_8008CD64
    lbz r0, 0x3(r28)
    li r25, 0x0
    mr r26, r27
    li r29, 0x0
    stw r0, 0x140(r27)
    stw r25, 0x144(r27)
    b lbl_8008CD1C
lbl_8008CCCC:
    lwz r3, 0x0(r31)
    mr r4, r29
    bl fn_8008C874
    mr. r30, r3
    bne lbl_8008CCE8
    li r3, 0x0
    b lbl_8008CDFC
lbl_8008CCE8:
    lwz r3, 0x0(r30)
    addi r0, r29, 0x4
    addi r29, r29, 0x1
    lwz r3, 0x8(r3)
    stw r3, 0x150(r26)
    addi r26, r26, 0x4
    lbzx r0, r28, r0
    lwz r3, 0x144(r27)
    clrlwi r0, r0, 30
    slw r0, r0, r25
    addi r25, r25, 0x2
    or r0, r3, r0
    stw r0, 0x144(r27)
lbl_8008CD1C:
    lwz r0, 0x140(r27)
    cmpw r29, r0
    blt lbl_8008CCCC
    lwz r3, 0x4(r30)
    cmplwi r3, 0x0
    beq lbl_8008CD40
    lwz r0, 0x8(r3)
    stw r0, 0x170(r27)
    b lbl_8008CD48
lbl_8008CD40:
    li r0, 0x0
    stw r0, 0x170(r27)
lbl_8008CD48:
    lhz r0, 0x0(r28)
    clrlwi. r0, r0, 31
    beq lbl_8008CDF8
    lwz r0, 0x144(r27)
    ori r0, r0, 0x1
    stw r0, 0x144(r27)
    b lbl_8008CDF8
lbl_8008CD64:
    lwz r3, 0x0(r31)
    li r29, 0x0
    mr r25, r27
    li r28, 0x2
    lwz r0, 0x4(r3)
    mr r26, r29
    stw r0, 0x140(r27)
    stw r29, 0x144(r27)
    b lbl_8008CDCC
lbl_8008CD88:
    lwz r3, 0x0(r31)
    mr r4, r29
    bl fn_8008C874
    mr. r30, r3
    bne lbl_8008CDA4
    li r3, 0x0
    b lbl_8008CDFC
lbl_8008CDA4:
    lwz r3, 0x0(r30)
    slw r0, r28, r26
    addi r26, r26, 0x2
    addi r29, r29, 0x1
    lwz r3, 0x8(r3)
    stw r3, 0x150(r25)
    addi r25, r25, 0x4
    lwz r3, 0x144(r27)
    or r0, r3, r0
    stw r0, 0x144(r27)
lbl_8008CDCC:
    lwz r0, 0x140(r27)
    cmpw r29, r0
    blt lbl_8008CD88
    lwz r3, 0x4(r30)
    cmplwi r3, 0x0
    beq lbl_8008CDF0
    lwz r0, 0x8(r3)
    stw r0, 0x170(r27)
    b lbl_8008CDF8
lbl_8008CDF0:
    li r0, 0x0
    stw r0, 0x170(r27)
lbl_8008CDF8:
    lwz r3, 0x144(r27)
lbl_8008CDFC:
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8008CE10() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r7, 0x1
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl memory_card_write
    mr r0, r3
    mr r3, r31
    mr r4, r0
    bl fn_8008CE90
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008CE50() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r7, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl memory_card_write
    mr r0, r3
    mr r3, r31
    mr r4, r0
    bl fn_8008CE90
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008CE90() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    bl fn_8008EBC4
    cmpwi r3, 0x4
    beq lbl_8008CEDC
    bge lbl_8008CEC0
    cmpwi r3, 0x0
    beq lbl_8008CECC
    b lbl_8008CEDC
lbl_8008CEC0:
    cmpwi r3, 0x6
    bge lbl_8008CEDC
    b lbl_8008CED4
lbl_8008CECC:
    li r31, 0x0
    b lbl_8008CF10
lbl_8008CED4:
    li r31, 0x1
    b lbl_8008CF10
lbl_8008CEDC:
    cmpwi r31, -0xb
    bge lbl_8008CEFC
    cmpwi r31, -0xe
    beq lbl_8008CF04
    bge lbl_8008CF04
    cmpwi r31, -0x80
    beq lbl_8008CF04
    b lbl_8008CF04
lbl_8008CEFC:
    cmpwi r31, -0x5
    beq lbl_8008CF0C
lbl_8008CF04:
    li r31, 0xe
    b lbl_8008CF10
lbl_8008CF0C:
    li r31, 0x6
lbl_8008CF10:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008CF28() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r7, 0x1
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl memory_card_read
    mr r0, r3
    mr r3, r31
    mr r4, r0
    bl fn_8008CFA8
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008CF68() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r7, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl memory_card_read
    mr r0, r3
    mr r3, r31
    mr r4, r0
    bl fn_8008CFA8
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008CFA8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    bl fn_8008EBC4
    cmpwi r3, 0x4
    beq lbl_8008CFF4
    bge lbl_8008CFD8
    cmpwi r3, 0x0
    beq lbl_8008CFE4
    b lbl_8008CFF4
lbl_8008CFD8:
    cmpwi r3, 0x6
    bge lbl_8008CFF4
    b lbl_8008CFEC
lbl_8008CFE4:
    li r31, 0x0
    b lbl_8008D028
lbl_8008CFEC:
    li r31, 0x1
    b lbl_8008D028
lbl_8008CFF4:
    cmpwi r31, -0xb
    bge lbl_8008D014
    cmpwi r31, -0xe
    beq lbl_8008D01C
    bge lbl_8008D01C
    cmpwi r31, -0x80
    beq lbl_8008D01C
    b lbl_8008D01C
lbl_8008D014:
    cmpwi r31, -0x5
    beq lbl_8008D024
lbl_8008D01C:
    li r31, 0xd
    b lbl_8008D028
lbl_8008D024:
    li r31, 0x6
lbl_8008D028:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008D040() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    bl memory_card_create
    mr r31, r3
    mr r3, r30
    bl fn_8008EBC4
    cmpwi r3, 0x4
    beq lbl_8008D088
    bge lbl_8008D088
    cmpwi r3, 0x0
    beq lbl_8008D080
    b lbl_8008D088
lbl_8008D080:
    li r3, 0x0
    b lbl_8008D0EC
lbl_8008D088:
    cmpwi r31, -0x8
    beq lbl_8008D0D8
    bge lbl_8008D0B8
    cmpwi r31, -0xc
    beq lbl_8008D0D0
    bge lbl_8008D0AC
    cmpwi r31, -0x80
    beq lbl_8008D0D0
    b lbl_8008D0D0
lbl_8008D0AC:
    cmpwi r31, -0x9
    bge lbl_8008D0E0
    b lbl_8008D0D0
lbl_8008D0B8:
    cmpwi r31, -0x4
    beq lbl_8008D0D0
    bge lbl_8008D0D0
    cmpwi r31, -0x6
    beq lbl_8008D0D0
    bge lbl_8008D0E8
lbl_8008D0D0:
    li r3, 0x2
    b lbl_8008D0EC
lbl_8008D0D8:
    li r3, 0x9
    b lbl_8008D0EC
lbl_8008D0E0:
    li r3, 0xa
    b lbl_8008D0EC
lbl_8008D0E8:
    li r3, 0x6
lbl_8008D0EC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008D104() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    bl memory_card_open
    mr r31, r3
    mr r3, r30
    bl fn_8008EBC4
    cmpwi r3, 0x4
    beq lbl_8008D160
    bge lbl_8008D144
    cmpwi r3, 0x0
    beq lbl_8008D150
    b lbl_8008D160
lbl_8008D144:
    cmpwi r3, 0x13
    beq lbl_8008D158
    b lbl_8008D160
lbl_8008D150:
    li r3, 0x0
    b lbl_8008D1AC
lbl_8008D158:
    li r3, 0xb
    b lbl_8008D1AC
lbl_8008D160:
    cmpwi r31, -0xa
    beq lbl_8008D198
    bge lbl_8008D184
    cmpwi r31, -0xd
    beq lbl_8008D1A8
    bge lbl_8008D198
    cmpwi r31, -0x80
    beq lbl_8008D198
    b lbl_8008D198
lbl_8008D184:
    cmpwi r31, -0x3
    beq lbl_8008D198
    bge lbl_8008D198
    cmpwi r31, -0x6
    beq lbl_8008D1A0
lbl_8008D198:
    li r3, 0x2
    b lbl_8008D1AC
lbl_8008D1A0:
    li r3, 0x3
    b lbl_8008D1AC
lbl_8008D1A8:
    li r3, 0x4
lbl_8008D1AC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008D1C4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    bl fn_8008EC04
    cmpwi r3, 0x0
    beq lbl_8008D1F0
    li r3, 0x2
    b lbl_8008D2B8
lbl_8008D1F0:
    mr r3, r30
    bl memory_card_format
    mr r31, r3
    mr r3, r30
    bl fn_8008EBC4
    cmplwi r3, 0x12
    bgt lbl_8008D22C
    lis r4, jumptable_8020C458@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_8020C458@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0x0
    b lbl_8008D2B8
lbl_8008D22C:
    cmpwi r31, -0x5
    beq lbl_8008D23C
    li r3, 0x2
    b lbl_8008D2B8
lbl_8008D23C:
    li r3, 0x6
    b lbl_8008D2B8
    li r31, 0x0
lbl_8008D248:
    mr r3, r30
    li r4, 0x1
    bl memory_card_get_sector_size
    cmpwi r3, 0x0
    beq lbl_8008D268
    addi r31, r31, 0x1
    cmpwi r31, 0xa
    blt lbl_8008D248
lbl_8008D268:
    cmpwi r31, 0xa
    bne lbl_8008D278
    li r3, 0x2
    b lbl_8008D2B8
lbl_8008D278:
    li r31, 0x0
lbl_8008D27C:
    mr r3, r30
    li r4, 0x0
    bl memory_card_get_sector_size
    cmpwi r3, 0x0
    beq lbl_8008D29C
    addi r31, r31, 0x1
    cmpwi r31, 0xa
    blt lbl_8008D27C
lbl_8008D29C:
    cmpwi r31, 0xa
    bne lbl_8008D2AC
    li r3, 0x2
    b lbl_8008D2B8
lbl_8008D2AC:
    li r3, 0x0
    b lbl_8008D2B8
    li r3, 0x8
lbl_8008D2B8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008D2D0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    bl fn_8008EC20
    cmpwi r3, 0x0
    beq lbl_8008D2FC
    li r3, 0x2
    b lbl_8008D408
lbl_8008D2FC:
    mr r3, r30
    bl memory_card_mount
    mr r31, r3
    mr r3, r30
    bl fn_8008EBC4
    cmplwi r3, 0xf
    bgt lbl_8008D338
    lis r4, jumptable_8020C4A4@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_8020C4A4@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0x0
    b lbl_8008D408
lbl_8008D338:
    mr r3, r30
    bl fn_8008EC04
    cmpwi r3, 0x0
    beq lbl_8008D374
    cmpwi r31, -0x2
    beq lbl_8008D364
    bge lbl_8008D35C
    cmpwi r31, -0x5
    beq lbl_8008D36C
lbl_8008D35C:
    li r3, 0x2
    b lbl_8008D408
lbl_8008D364:
    li r3, 0x5
    b lbl_8008D408
lbl_8008D36C:
    li r3, 0x6
    b lbl_8008D408
lbl_8008D374:
    cmpwi r31, -0xd
    beq lbl_8008D384
    li r3, 0xc
    b lbl_8008D408
lbl_8008D384:
    li r3, 0x4
    b lbl_8008D408
    li r3, 0x2
    b lbl_8008D408
    li r31, 0x0
lbl_8008D398:
    mr r3, r30
    li r4, 0x1
    bl memory_card_get_sector_size
    cmpwi r3, 0x0
    beq lbl_8008D3B8
    addi r31, r31, 0x1
    cmpwi r31, 0xa
    blt lbl_8008D398
lbl_8008D3B8:
    cmpwi r31, 0xa
    bne lbl_8008D3C8
    li r3, 0x2
    b lbl_8008D408
lbl_8008D3C8:
    li r31, 0x0
lbl_8008D3CC:
    mr r3, r30
    li r4, 0x0
    bl memory_card_get_sector_size
    cmpwi r3, 0x0
    beq lbl_8008D3EC
    addi r31, r31, 0x1
    cmpwi r31, 0xa
    blt lbl_8008D3CC
lbl_8008D3EC:
    cmpwi r31, 0xa
    bne lbl_8008D3FC
    li r3, 0x2
    b lbl_8008D408
lbl_8008D3FC:
    li r3, 0x0
    b lbl_8008D408
    li r3, 0x8
lbl_8008D408:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void CARDProbeAndSet2() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl _CARDProbeAndSet2
    subfic r4, r3, 0x1
    subi r0, r3, 0x1
    or r0, r4, r0
    srwi r3, r0, 31
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void CARDProbeAndSet() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl _CARDProbeAndSet
    subfic r4, r3, 0x1
    subi r0, r3, 0x1
    or r0, r4, r0
    srwi r3, r0, 31
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008D480() {
    nofralloc
    cmplwi r4, 0x0
    li r5, 0x0
    ble lbl_8008D4FC
    srwi. r0, r4, 3
    mtctr r0
    beq lbl_8008D4E8
lbl_8008D498:
    lbz r0, 0x0(r3)
    add r5, r5, r0
    lbz r0, 0x1(r3)
    add r5, r5, r0
    lbz r0, 0x2(r3)
    add r5, r5, r0
    lbz r0, 0x3(r3)
    add r5, r5, r0
    lbz r0, 0x4(r3)
    add r5, r5, r0
    lbz r0, 0x5(r3)
    add r5, r5, r0
    lbz r0, 0x6(r3)
    add r5, r5, r0
    lbz r0, 0x7(r3)
    addi r3, r3, 0x8
    add r5, r5, r0
    bdnz lbl_8008D498
    andi. r4, r4, 0x7
    beq lbl_8008D4FC
lbl_8008D4E8:
    mtctr r4
lbl_8008D4EC:
    lbz r0, 0x0(r3)
    addi r3, r3, 0x1
    add r5, r5, r0
    bdnz lbl_8008D4EC
lbl_8008D4FC:
    mr r3, r5
    blr
}

asm void fn_8008D504() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r27, r3
    lis r3, 0x8000
    mr r28, r4
    la r30, lbl_80277160(r13)
    slwi r31, r27, 2
    subi r29, r3, 0x1
lbl_8008D52C:
    mr r3, r27
    mr r4, r28
    subi r29, r29, 0x1
    bl CARDGetSerialNo
    cmpwi r3, -0x2
    beq lbl_8008D584
    bge lbl_8008D558
    cmpwi r3, -0x80
    beq lbl_8008D584
    blt lbl_8008D584
    b lbl_8008D584
lbl_8008D558:
    cmpwi r3, 0x0
    beq lbl_8008D568
    bge lbl_8008D584
    b lbl_8008D578
lbl_8008D568:
    li r0, 0x0
    li r29, 0x0
    stwx r0, r30, r31
    b lbl_8008D590
lbl_8008D578:
    li r0, 0x5
    stwx r0, r30, r31
    b lbl_8008D590
lbl_8008D584:
    li r0, 0x4
    li r29, 0x0
    stwx r0, r30, r31
lbl_8008D590:
    cmpwi r29, 0x0
    bne lbl_8008D52C
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

#else
/* …C del port… */
/* RKO (08/10/26 14:02) — T5.54: C del port de lo que alcanza el arranque en este trozo (trabajo «h-vec4»), desde el
 * asm de GNT4. Ninguna de estas funciones lleva parches de SCON4 (los de «Skip Memory Card Warning Message» están en
 * fn_8008A09C y _queryContinueWithoutSaving, que siguen sin C). fn_80089244, la bomba de la máquina de estados de la
 * tarjeta, se queda sin C a propósito: sus 50 manejadores (lbl_8020C010/lbl_8020C074) y la tarjeta del port (F8)
 * no existen todavía, y con ellos en stub el estado +4 no llega nunca a 0x18 y los bucles de fn_8009B90C/fn_8009BA2C
 * no saldrían del arranque. */
#include "game/slib.h"

#define MC_W32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define MC_A32(a)    (DP(gu32, (u32)(a))->v)    /* palabra en una dirección de consola calculada en u32 */

extern char lbl_802017B0[];     /* "NARUTO4_DATA_" (nombre del fichero de la tarjeta) */
extern char lbl_802017CC[];     /* "cmn/bannerj.tpl" */
extern char lbl_802017DC[];     /* "cmn/icon.tpl" */
extern char lbl_802018A0[];     /* "mc_main.c" */
extern char lbl_802018AC[];     /* "invalid version number for texture palette" */
extern u8 lbl_8020C438[];       /* banderas de las 4 ranuras de TPL (u32) */
extern u8 lbl_8020C448[];       /* las 4 ranuras de TPL: dirección del fichero o 0 */
extern u8 lbl_80224B58[];       /* búfer de la partida (.bss, 0x1670 B) */

void OSPanic(const char* file, int line, const char* msg, ...);
void fn_80090800(void);
void fn_8009076C(char* name);
void fn_80090754(s32 a, u32 b, u32 c);
void fn_8009073C(s32 a, u32 b, u32 c);
void fn_8009072C(void* buf);
void fn_80090718(s32 a, s32 b);
void fn_80090704(s32 a, s32 b);

s32 fn_80088390(void* scene);
void call_zz_80090800_(void);
void fn_80089308(void);
void fn_8008C7F4(int x);
void fn_8008C884(void* tpl);
s32 fn_8008CA94(void* tpl, s32 slot);
u32 fn_8008CB38(u32 bits, s32 slot);
s32 fn_8008CB78(void);
gu32* fn_8008CBD4(s32 slot);

/* cuántas entradas tiene la lista nula de la escena en +8 (luces) */
s32 fn_80088390(void* scene) {
    u32 p = MC_W32(scene, 0x8);
    s32 n = 0;

    while (MC_A32(p) != 0) {
        p += 4;
        n++;
    }
    return n;
}

/* cierre de la operación de la tarjeta: libera sus búferes (fn_80090800) */
void call_zz_80090800_(void) {
    fn_80090800();
}

/* parámetros del fichero de partida para la operación en curso: nombre, tamaños, búfer y textos */
void fn_80089308(void) {
    fn_8009076C(lbl_802017B0);
    fn_80090754(2, 0x2000, 0x166C);
    fn_8009073C(0, 0, 0);
    fn_8009072C(lbl_80224B58);
    fn_80090718(0x84, 0x170);
    fn_80090704(0x18, 0x18);
}

/* RKO (08/10/26 14:02) — T5.54: ranuras de TPL de la tarjeta (banner e icono). fn_8008C7F4 los carga en el arranque
 * (m_boot.c) en las ranuras 0 y 1, los reubica y, con x != 0, les pone la bandera 1. */
void fn_8008C7F4(int x) {
    void* f;

    f = SLIB_LoadMallocBFile(lbl_802017CC);
    if (f == NULL) return;
    fn_8008CA94(f, 0);
    f = SLIB_LoadMallocBFile(lbl_802017DC);
    if (f == NULL) return;
    fn_8008CA94(f, 1);
    if (x != 0) {
        fn_8008CB38(1, 0);
        fn_8008CB38(1, 1);
    }
}

/* reubicación de un TPL cargado (versión 0x0020AF30; si no, OSPanic y sigue): +8 tabla de descriptores de 8 B
 * (cabecera de textura, cabecera de paleta) y +4 cuántos. Desplazamientos → direcciones sumando la base; el dato de
 * cada cabecera (+8) se reubica una sola vez (marca: textura +0x23, paleta +2). Índice u16 y relecturas de la tabla
 * tras cada escritura, como el asm. */
void fn_8008C884(void* tpl) {
    u32 base = GADDR(tpl);
    u16 i;

    if (MC_W32(tpl, 0x0) != 0x0020AF30) OSPanic(lbl_802018A0, 0x2AF, lbl_802018AC);
    MC_W32(tpl, 0x8) = MC_W32(tpl, 0x8) + base;
    for (i = 0; i < MC_W32(tpl, 0x4); i++) {
        u32 o = (u32)i << 3;
        u32 v;
        u32 h;

        v = MC_A32(MC_W32(tpl, 0x8) + o);
        if (v != 0) {
            MC_A32(MC_W32(tpl, 0x8) + o) = v + base;
            h = MC_A32(MC_W32(tpl, 0x8) + o);
            if (DP(u8, h)[0x23] == 0) {
                MC_A32(h + 0x8) = MC_A32(h + 0x8) + base;
                DP(u8, MC_A32(MC_W32(tpl, 0x8) + o))[0x23] = 1;
            }
        }
        o += 4;
        v = MC_A32(MC_W32(tpl, 0x8) + o);
        if (v != 0) {
            MC_A32(MC_W32(tpl, 0x8) + o) = base + v;
            h = MC_A32(MC_W32(tpl, 0x8) + o);
            if (DP(u8, h)[0x2] == 0) {
                MC_A32(h + 0x8) = MC_A32(h + 0x8) + base;
                DP(u8, MC_A32(MC_W32(tpl, 0x8) + o))[0x2] = 1;
            }
        }
    }
}

/* guardar el TPL tpl en la ranura slot (< 0: la primera libre; sin ninguna, -1) y reubicarlo; devuelve la ranura */
s32 fn_8008CA94(void* tpl, s32 slot) {
    gu32* e;

    if (slot < 0) {
        slot = fn_8008CB78();
        if (slot < 0) return -1;
    }
    e = fn_8008CBD4(slot);
    if (e != NULL) {
        e->v = GADDR(tpl);
        fn_8008C884(tpl);
    }
    return slot;
}

/* banderas de la ranura |= bits; devuelve las nuevas (0 si la ranura no existe) */
u32 fn_8008CB38(u32 bits, s32 slot) {
    if (slot < 0) return 0;
    if (slot >= 4) return 0;
    MC_W32(lbl_8020C438, slot * 4) = MC_W32(lbl_8020C438, slot * 4) | bits;
    return MC_W32(lbl_8020C438, slot * 4);
}

/* primera ranura libre (-1 si están las 4 ocupadas) */
s32 fn_8008CB78(void) {
    if (MC_W32(lbl_8020C448, 0x0) == 0) return 0;
    if (MC_W32(lbl_8020C448, 0x4) == 0) return 1;
    if (MC_W32(lbl_8020C448, 0x8) == 0) return 2;
    if (MC_W32(lbl_8020C448, 0xC) == 0) return 3;
    return -1;
}

/* entrada de la ranura slot (NULL fuera de 0-3) */
gu32* fn_8008CBD4(s32 slot) {
    if (slot < 0) return NULL;
    if (slot >= 4) return NULL;
    return (gu32*)(lbl_8020C448 + slot * 4);
}

/* RKO (15/10/26 16:11) — T5.65: fn_800883BC (9 llamadas como stub en la ejecución larga, desde code_800376b0.c), su
 * tarea fn_80088510 y fn_800883B4, desde el asm. Un destello circular en 2D (fn_8007DA6C, círculo de 32 segmentos) que
 * se apaga en 0x1C frames.
 *  - fn_800883BC(id, va, vb, s, a, b): tarea T de 0x48 B (prioridad 0xF, al final de la prioridad); centro +0x28 = el
 *    punto medio de va y vb (fadds y fmuls por 0.5) o el que no sea NULL (copia exacta; el asm no mira T ni vb), +0x34
 *    radio s, +0x38/+0x3C = a, b (los uv que se pasan al círculo), +0x0 estado 0, +0x4 = id; la ejecuta ya una vez
 *    (TskExecFunc) y devuelve T.
 *  - fn_80088510(T, msg): mensaje 1 → 0xF0 y 1 (otro mensaje, 0). Estado 0: +0x8 = 0x1C frames, +0xC = 0x89, +0x10 =
 *    0xF00, con el 0x400 de +0x4 +0x40 = +0x34 / 14 (fdivs), +0x14 = 4, estado 1 y sigue. Estado 1: tabla de 34 colores
 *    en la pila según +0x4 & 0xF0 (0x00/0x20: x | 0xFFFFFF0F con x = +0x10 >> 4 aritmético; 0x10/0x30: x | 0xF;
 *    0x80/0x90: (+0x10 >> 8)·0x11111100 | 0xFF; 0xA0/0xB0: sin el | 0xFF; la primera entrada fija: 0xFFFFFF00, 0, -1,
 *    0xFF, 0xFFFFFF00, -1, 0xFFFFFF00, -1) y el círculo fn_8007DA6C(+0x28, tabla, +0x38, 0x20, tex, 0, flags, +0x34,
 *    0.0) con tex = 0x10000000 salvo con el 0x200 de +0x4 sin el 0x100 (0) y flags = 0x600 | (0x17, 0x27, 0x37, 0x47 o
 *    0x07 según +0x4 & 0xF = 0..4; si no, nada); con el 0x1000 de +0x4 y +0x14 ≠ 0, un velo de pantalla (init_tpl2 y
 *    los ajustes 2D de tex2d.c). En pausa (lbl_80222FB0, lha), solo fn_800883B4(1); si no, +0x14 - 1 (hasta 0), +0x10 -=
 *    +0xC, +0x8 - 1 y, al llegar a ≤ 0, estado 0xF0; con +0x8 < 14, el radio baja +0x40 (0x400) o se multiplica por
 *    1.07. 0xF0 → 0xF1 y TskFree(T); 0xF1 → TskFree(T). Devuelve 0.
 *  - Con otros valores de +0x4 & 0xF0 el asm no rellena la tabla y fn_8007DA6C copia lo que haya en su pila (con 0x200 en
 *    los flags, siempre); el port la deja a cero. Los llamadores del juego (code_800376b0.c) usan 0x1000, 0x413 y 0x181.
 *  - fn_800883B4(x): devuelve 0 (li r3, 0; blr). */
#include "game/tsk.h"
#include "guest/ppcfp.h"
extern const gf32 lbl_80279368;   /* 0.5 */
extern const gf32 lbl_8027936C;   /* 14.0 */
extern const gf32 lbl_80279370;   /* 0.0 */
extern const gf32 lbl_80279374;   /* 1.07 */
void* fn_8007DA6C(f32* center, void* colors, void* uv, s32 nseg, u32 tex, s32 rgb, u32 flags, f32 radius, f32 angle);
void init_tpl2(s32 id, u8 layer);  /* tex2d.c */
void fn_80084C0C(s32 f);           /* tex2d.c */
void fn_80084BB4(s32 x, s32 y);    /* tex2d.c */
void set_tex_stretch(s32 w, s32 h);/* tex2d.c */
void set_rgba(u32 c);              /* tex2d.c */
void fn_800849C0(void);            /* tex2d.c */
s32 fn_800883B4(s32 x);
void* fn_800883BC(s32 id, void* va, void* vb, f32 s, f32 a, f32 b);
s32 fn_80088510(void* data, int msg);

s32 fn_800883B4(s32 x) {
    (void)x;
    return 0;
}

#define FL_W(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define FL_S(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define FL_F(p, o) (((gf32*)((u8*)(p) + (o)))->v)

s32 fn_80088510(void* data, int msg) {
    u8* t = (u8*)data;
    gu32 tab[34];
    u32 f, code, tex, first, i;
    s32 kind;

    if (msg != 0) {
        if (msg & 1) {
            FL_S(t, 0x0) = 0xF0;
            return 1;
        }
        return 0;
    }
    switch (FL_S(t, 0x0)) {
    case 0:
        FL_S(t, 0x8) = 0x1C;
        FL_S(t, 0xC) = 0x89;
        FL_S(t, 0x10) = 0xF00;
        if (FL_W(t, 0x4) & 0x400) FL_F(t, 0x40) = PPC_FDIVS(FL_F(t, 0x34), lbl_8027936C.v);
        FL_S(t, 0x14) = 4;
        FL_S(t, 0x0) = FL_S(t, 0x0) + 1;
        /* fallthrough */
    case 1:
        break;
    case 0xF0:
        FL_S(t, 0x0) = 0xF1;
        /* fallthrough */
    case 0xF1:
        TskFree(t);
        return 0;
    default:
        return 0;
    }
    f = FL_W(t, 0x4);
    switch (f & 0xF) {
    case 0: code = 0x617; break;
    case 1: code = 0x627; break;
    case 2: code = 0x637; break;
    case 3: code = 0x647; break;
    case 4: code = 0x607; break;
    default: code = 0x600; break;
    }
    for (i = 0; i < 34; i++) tab[i].v = 0; /* el asm deja la pila sin escribir con los tipos que no rellena */
    kind = (s32)(f & 0xF0);
    switch (kind) {
    case 0x00: first = 0xFFFFFF00u; break;
    case 0x10: first = 0; break;
    case 0x20: first = 0xFFFFFFFFu; break;
    case 0x30: first = 0xFF; break;
    case 0x80: first = 0xFFFFFF00u; break;
    case 0x90: first = 0xFFFFFFFFu; break;
    case 0xA0: first = 0xFFFFFF00u; break;
    case 0xB0: first = 0xFFFFFFFFu; break;
    default: kind = -1; first = 0; break;
    }
    if (kind >= 0) {
        tab[0].v = first;
        for (i = 1; i < 34; i++) {
            u32 x4 = (u32)(FL_S(t, 0x10) >> 4);
            u32 x8 = (u32)(FL_S(t, 0x10) >> 8) * 0x11111100u;

            switch (kind) {
            case 0x00:
            case 0x20:
                tab[i].v = x4 | 0xFFFFFF0Fu;
                break;
            case 0x10:
            case 0x30:
                tab[i].v = x4 | 0xF;
                break;
            case 0x80:
            case 0x90:
                tab[i].v = x8 | 0xFF;
                break;
            default:
                tab[i].v = x8;
                break;
            }
        }
    }
    f = FL_W(t, 0x4);
    tex = (!(f & 0x100) && (f & 0x200)) ? 0 : 0x10000000u;
    fn_8007DA6C((f32*)(t + 0x28), (void*)tab, t + 0x38, 0x20, tex, 0, code, FL_F(t, 0x34), lbl_80279370.v);
    if ((FL_W(t, 0x4) & 0x1000) && FL_S(t, 0x14) != 0) {
        init_tpl2(0, 0);
        fn_80084C0C(0x46);
        fn_80084BB4(0x140, 0xF0);
        set_tex_stretch(0x280, 0x1E0);
        set_rgba(0xFF);
        fn_800849C0();
    }
    if (lbl_80222FB0.value != 0) {
        fn_800883B4(1);
        return 0;
    }
    if (FL_S(t, 0x14) != 0) FL_S(t, 0x14) = FL_S(t, 0x14) - 1;
    FL_W(t, 0x10) = FL_W(t, 0x10) - FL_W(t, 0xC);
    {
        s32 n = FL_S(t, 0x8) - 1;

        FL_S(t, 0x8) = n;
        if (n <= 0) {
            FL_S(t, 0x0) = 0xF0;
            return 0;
        }
    }
    if (FL_S(t, 0x8) >= 0xE) return 0;
    if (FL_W(t, 0x4) & 0x400) {
        FL_F(t, 0x34) = PPC_FSUBS(FL_F(t, 0x34), FL_F(t, 0x40));
    } else {
        FL_F(t, 0x34) = PPC_FMULS(FL_F(t, 0x34), lbl_80279374.v);
    }
    return 0;
}

void* fn_800883BC(s32 id, void* va, void* vb, f32 s, f32 a, f32 b) {
    u8* t = (u8*)TskSetPrevMalloc(0xF, GFNP(fn_80088510), 0x48);
    const gf32* p = (const gf32*)va;
    const gf32* q = (const gf32*)vb;

    if (va != NULL && vb != NULL) {
        FL_F(t, 0x28) = PPC_FMULS(lbl_80279368.v, PPC_FADDS(p[0].v, q[0].v));
        FL_F(t, 0x2C) = PPC_FMULS(lbl_80279368.v, PPC_FADDS(p[1].v, q[1].v));
        FL_F(t, 0x30) = PPC_FMULS(lbl_80279368.v, PPC_FADDS(p[2].v, q[2].v));
    } else if (va != NULL) {
        FL_W(t, 0x28) = ((const gu32*)p)[0].v; /* lfs/stfs: copias de los bits */
        FL_W(t, 0x2C) = ((const gu32*)p)[1].v;
        FL_W(t, 0x30) = ((const gu32*)p)[2].v;
    } else {
        FL_W(t, 0x28) = ((const gu32*)q)[0].v;
        FL_W(t, 0x2C) = ((const gu32*)q)[1].v;
        FL_W(t, 0x30) = ((const gu32*)q)[2].v;
    }
    FL_F(t, 0x34) = s;
    FL_F(t, 0x38) = a;
    FL_F(t, 0x3C) = b;
    FL_S(t, 0x0) = 0;
    FL_S(t, 0x4) = id;
    TskExecFunc(t);
    return t;
}
#undef FL_W
#undef FL_S
#undef FL_F


/* RKO (16/11/26 15:05; hora corregida, la anterior se escribió a mano) — T8.5 (A): las 22 auxiliares de la tarjeta de este trozo, desde el asm de GNT4 (la máquina de estados que las
 * llama es de T8.6; ninguna la alcanza todavía el juego del port). Las de banner e icono trabajan sobre la cabecera del fichero
 * lbl_8020BE90 (0x174 B: comentario en +0/+0x20, +0x140 número de iconos, +0x144 velocidades y banderas, +0x148/+0x14C banner y su
 * paleta, +0x150 los iconos, +0x170 su paleta común) y sobre las ranuras de TPL (lbl_8020C448, banderas en lbl_8020C438). Las que
 * envuelven memory_card.c traducen su resultado (estado por canal + código del CARD) a los mensajes de la máquina. */
extern u8 lbl_8020BE90[];       /* cabecera del fichero (comentario, banner, iconos) */
extern u8 lbl_8020C004[];       /* descripción de los iconos: +1 (u16) bit 0, +3 cuántos, +4… velocidad de cada uno */
extern u8 lbl_80279378[];       /* .sdata2: "" */
#include "game/sdk.h"   /* gnames.h: _CARDProbeAndSet[2] → guest__… */
#include "guest/ppcint.h"
extern u8 lbl_80277160[];       /* estado por canal (memory_card.c) */

s32 CARDGetSerialNo(s32 chan, u64* serialNo);
u32 fn_8008EBB4(s32 chan);              /* code_8008eba0.c: tamaño de sector del canal */
s32 fn_8008EBC4(s32 chan);              /* code_8008eba0.c: estado del canal (lbl_80277160) */
s32 fn_8008EC04(s32 chan);              /* code_8008eba0.c: 1 si el canal no está montado */
s32 fn_8008EC20(s32 chan);              /* code_8008eba0.c: 1 sin la bandera 0x1 del canal */
s32 _CARDProbeAndSet(s32 chan);         /* code_8008eba0.c */
s32 _CARDProbeAndSet2(s32 chan);        /* code_8008eba0.c */
void* fn_80090570(u32 size);            /* code_8008eba0.c: búfer de la cabecera (lbl_8020CD78+0x98) */
u32 fn_800907BC(u32 m);                 /* code_8008eba0.c */
void fn_8001B6CC(void);                 /* camera.c: la partida al búfer antes de guardar */
void save_data_process(void* buf);      /* camera.c */
s32 fn_8008D6B0(void* hdr, char* src);  /* memory_card.c */
s32 fn_8008D70C(void* hdr, void* buf, s32 size, u32 speed);
s32 memory_card_write(s32 chan, void* buf, s32 len, s32 ofs, u32 flags);
s32 memory_card_read(s32 chan, void* buf, s32 len, s32 ofs, u32 flags);
s32 memory_card_create(s32 chan, char* name, u32 size);
s32 memory_card_open(s32 chan, char* name);
s32 memory_card_format(s32 chan);
s32 memory_card_mount(s32 chan);
u32 memory_card_get_sector_size(s32 chan, s32 which);

s32 fn_80089374(void* op);
s32 save_data_process_if_found(void* op);
u32 fn_8008C874(void* tpl, s32 i);
void fn_8008C998(s32 free);
void fn_8008CA04(s32 slot, s32 free);
void fn_8008CA40(gu32* e, s32 free);
u32 fn_8008CB00(u32 bits, s32 slot);
u32 fn_8008CC08(void* hdr, s32 a, s32 b, void* desc);
s32 fn_8008CE10(s32 chan, void* buf, s32 len, s32 ofs);
s32 fn_8008CE50(s32 chan, void* buf, s32 len, s32 ofs);
s32 fn_8008CE90(s32 chan, s32 r);
s32 fn_8008CF28(s32 chan, void* buf, s32 len, s32 ofs);
s32 fn_8008CF68(s32 chan, void* buf, s32 len, s32 ofs);
s32 fn_8008CFA8(s32 chan, s32 r);
s32 fn_8008D040(s32 chan, char* name, u32 size);
s32 fn_8008D104(s32 chan, char* name);
s32 fn_8008D1C4(s32 chan);
s32 fn_8008D2D0(s32 chan);
s32 CARDProbeAndSet2(s32 chan);
s32 CARDProbeAndSet(s32 chan);
u32 fn_8008D480(const u8* p, u32 n);
s32 fn_8008D504(s32 chan, u64* serial);

/* prepara la cabecera del fichero para la operación op (lbl_8020CD78): búfer de n sectores (fn_80090570), comentario y TPL; con op+0xB4
 * (ficheros extra) carga dos TPL de nombre "" (lbl_80279378) en ranuras libres; si no, los de banner e icono en las ranuras 0 y 1 si no
 * están ya, y la partida al búfer (fn_8001B6CC). Copia todo al búfer de op+0x98 (fn_8008D70C, resultado en op+0x48) y suelta las ranuras
 * sin la bandera 1. Devuelve 1 sin búfer o si fn_8008D70C falla. SCON4 solo cambia los datos (nombre y comentario), no el código */
s32 fn_80089374(void* op) {
    u8* s = (u8*)op;
    char* nm = lbl_802017B0;
    void* buf;
    u32 size;

    if (s[0xB4] != 0) {
        s32 a, b;

        buf = fn_80090570((u32)((gu16*)(s + 0xD0))->v * fn_8008EBB4(s[0x43]));
        size = MC_W32(s, 0xB8);
        fn_8008D6B0(lbl_8020BE90, nm + 0x10);
        a = fn_8008CA94(SLIB_LoadMallocBFile((char*)lbl_80279378), -1);
        b = fn_8008CA94(SLIB_LoadMallocBFile((char*)lbl_80279378), -1);
        fn_8008CC08(lbl_8020BE90, a, b, lbl_8020C004);
    } else {
        buf = fn_80090570((u32)((gu16*)(s + 0xB0))->v * fn_8008EBB4(s[0x43]));
        size = MC_W32(s, 0x9C);
        if (fn_8008CB00(1, 0) == 0) fn_8008CA94(SLIB_LoadMallocBFile(nm + 0x1C), 0);
        if (fn_8008CB00(1, 1) == 0) fn_8008CA94(SLIB_LoadMallocBFile(nm + 0x2C), 1);
        fn_8008CC08(lbl_8020BE90, 0, 1, lbl_8020C004);
        fn_8001B6CC();
    }
    if (buf == NULL) return 1;
    MC_W32(s, 0x48) = (u32)fn_8008D70C(lbl_8020BE90, DP(void, MC_W32(s, 0x98)), (s32)size, 0);
    fn_8008C998(0);
    return MC_W32(s, 0x48) != 0;
}

/* aplica la partida leída (lbl_80224B58) salvo si la operación tiene la bandera 0x20 y op+0x44 no tiene el bit 0 o tiene el 0x20 */
s32 save_data_process_if_found(void* op) {
    s32 apply = 0;

    if (fn_800907BC(0x20) != 0) {
        u8 b = ((u8*)op)[0x44];

        if (!(b & 0x20) && (b & 1)) apply = 1;
    } else {
        apply = 1;
    }
    if (apply != 0) save_data_process(lbl_80224B58);
    return 0;
}

/* entrada i (8 B: cabecera de textura, cabecera de paleta) de la tabla de un TPL (dirección de consola, aritmética de 32 bits) */
u32 fn_8008C874(void* tpl, s32 i) {
    return MC_W32(tpl, 0x8) + ((u32)i << 3);
}

/* suelta las ranuras de TPL sin la bandera 1 (con free ≠ 0, libera también el fichero) */
void fn_8008C998(s32 free) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (!(MC_W32(lbl_8020C438, i * 4) & 1)) fn_8008CA04(i, free);
    }
}

void fn_8008CA04(s32 slot, s32 free) {
    gu32* e = fn_8008CBD4(slot);

    if (e != NULL) fn_8008CA40(e, free);
}

/* vacía una ranura de TPL (con free ≠ 0, SLIB_M_Free del fichero en el pool) */
void fn_8008CA40(gu32* e, s32 free) {
    u32 v = e->v;

    if (v != 0) {
        if (free != 0) SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, v));
        e->v = 0;
    }
}

/* banderas & bits de la ranura (0 si no existe) */
u32 fn_8008CB00(u32 bits, s32 slot) {
    if (slot < 0) return 0;
    if (slot >= 4) return 0;
    return bits & MC_W32(lbl_8020C438, slot * 4);
}

/* banner (TPL de la ranura a: textura y paleta de su entrada 0; a < 0, sin banner) e iconos (TPL de la ranura b; b < 0, nada) de la
 * cabecera hdr. Con desc: tantos iconos como desc[3], velocidad de cada uno desc[4 + i] & 3 y, con el bit 0 de la palabra de desc+0,
 * el bit 0 de hdr+0x144; sin desc, tantos como entradas tiene el TPL, velocidad 2. Paleta común = la de la última entrada leída.
 * Devuelve hdr+0x144 (0 si falta una ranura o una entrada). Con a < 0 y ningún icono, el asm lee la paleta de su r30 sin escribir (el
 * del llamador; fn_80089374 pasa lbl_8020C004 con 1 icono, así que no pasa): aquí se queda en 0 */
u32 fn_8008CC08(void* hdr, s32 a, s32 b, void* desc) {
    u8* h = (u8*)hdr;
    gu32* e;
    u32 t = 0;
    u32 sh;
    s32 i;

    if (a >= 0) {
        e = fn_8008CBD4(a);
        if (e == NULL) return 0;
        t = fn_8008C874(DP(void, e->v), 0);
        if (t == 0) return 0;
        MC_W32(h, 0x148) = MC_A32(MC_A32(t) + 8);
        MC_W32(h, 0x14C) = MC_A32(MC_A32(t + 4) + 8);
    } else {
        MC_W32(h, 0x148) = 0;
        MC_W32(h, 0x14C) = 0;
    }
    if (b < 0) return MC_W32(h, 0x144);
    e = fn_8008CBD4(b);
    if (e == NULL) return 0;
    if (desc != NULL) {
        u32 d = GADDR(desc);

        MC_W32(h, 0x140) = DP(u8, d)[3];
        MC_W32(h, 0x144) = 0;
        sh = 0;
        for (i = 0; i < (s32)MC_W32(h, 0x140); i++) {
            t = fn_8008C874(DP(void, e->v), i);
            if (t == 0) return 0;
            MC_A32(GADDR(h) + 0x150 + (u32)i * 4) = MC_A32(MC_A32(t) + 8);
            MC_W32(h, 0x144) = MC_W32(h, 0x144) | PPC_SLW(DP(u8, d + (u32)i + 4)[0] & 3, sh);
            sh += 2;
        }
        MC_W32(h, 0x170) = MC_A32(t + 4) != 0 ? MC_A32(MC_A32(t + 4) + 8) : 0;
        if (DP(gu16, d)->v & 1) MC_W32(h, 0x144) = MC_W32(h, 0x144) | 1;
    } else {
        MC_W32(h, 0x140) = MC_A32(e->v + 4);
        MC_W32(h, 0x144) = 0;
        sh = 0;
        for (i = 0; i < (s32)MC_W32(h, 0x140); i++) {
            t = fn_8008C874(DP(void, e->v), i);
            if (t == 0) return 0;
            MC_A32(GADDR(h) + 0x150 + (u32)i * 4) = MC_A32(MC_A32(t) + 8);
            MC_W32(h, 0x144) = MC_W32(h, 0x144) | PPC_SLW(2, sh);
            sh += 2;
        }
        MC_W32(h, 0x170) = MC_A32(t + 4) != 0 ? MC_A32(MC_A32(t + 4) + 8) : 0;
    }
    return MC_W32(h, 0x144);
}

/* escribir con memory_card_write (flags 1: esperar la orden en curso; 0: arrancarla) y traducir el resultado */
s32 fn_8008CE10(s32 chan, void* buf, s32 len, s32 ofs) {
    return fn_8008CE90(chan, memory_card_write(chan, buf, len, ofs, 1));
}

s32 fn_8008CE50(s32 chan, void* buf, s32 len, s32 ofs) {
    return fn_8008CE90(chan, memory_card_write(chan, buf, len, ofs, 0));
}

/* estado 0 → 0; estado 5 (ocupada) → 1; si no, IOERROR → 6 y lo demás 0xE */
s32 fn_8008CE90(s32 chan, s32 r) {
    s32 s = fn_8008EBC4(chan);

    if (s == 0) return 0;
    if (s == 5) return 1;
    if (r == -5) return 6;
    return 0xE;
}

/* leer con memory_card_read (flags 1 / 0) y traducir el resultado */
s32 fn_8008CF28(s32 chan, void* buf, s32 len, s32 ofs) {
    return fn_8008CFA8(chan, memory_card_read(chan, buf, len, ofs, 1));
}

s32 fn_8008CF68(s32 chan, void* buf, s32 len, s32 ofs) {
    return fn_8008CFA8(chan, memory_card_read(chan, buf, len, ofs, 0));
}

/* como fn_8008CE90 con 0xD */
s32 fn_8008CFA8(s32 chan, s32 r) {
    s32 s = fn_8008EBC4(chan);

    if (s == 0) return 0;
    if (s == 5) return 1;
    if (r == -5) return 6;
    return 0xD;
}

/* crear el fichero: estado 0 → 0; si no, EXIST → 9, NOENT → 0xA (sin entradas), INSSPACE → 6… según el código:
 * -8 → 9, -9 → 0xA, -5 → 6, lo demás 2 */
s32 fn_8008D040(s32 chan, char* name, u32 size) {
    s32 r = memory_card_create(chan, name, size);

    if (fn_8008EBC4(chan) == 0) return 0;
    if (r == -8) return 9;
    if (r == -9) return 0xA;
    if (r == -5) return 6;
    return 2;
}

/* abrir el fichero: estado 0 → 0; estado 0x13 (NOFILE) → 0xB; si no, ENCODING (-13) → 4, BROKEN (-6) → 3, lo demás 2 */
s32 fn_8008D104(s32 chan, char* name) {
    s32 r = memory_card_open(chan, name);
    s32 s = fn_8008EBC4(chan);

    if (s == 0) return 0;
    if (s == 0x13) return 0xB;
    if (r == -13) return 4;
    if (r == -6) return 3;
    return 2;
}

/* hasta 10 intentos de leer el tamaño de la tarjeta (which 1) o del sector (which 0); 1 si los agota */
static s32 mc_size_retry(s32 chan, s32 which) {
    s32 i = 0;

    do {
        if (memory_card_get_sector_size(chan, which) == 0) break;
        i++;
    } while (i < 10);
    return i == 10;
}

/* formatear (sin montar, 2): estado 0 → 0; 0x10 (falló el tamaño) → reintenta tamaño y sector; 0x11 (sector) → el sector; 0 o 2 si
 * agota los 10 intentos; 0x12 → 8; los demás estados (y los de más de 0x12) → IOERROR 6, lo demás 2 (tabla jumptable_8020C458) */
s32 fn_8008D1C4(s32 chan) {
    s32 r, s;

    if (fn_8008EC04(chan) != 0) return 2;
    r = memory_card_format(chan);
    s = fn_8008EBC4(chan);
    switch ((u32)s) {
    case 0:
        return 0;
    case 0x10:
        if (mc_size_retry(chan, 1)) return 2;
        /* fallthrough */
    case 0x11:
        if (mc_size_retry(chan, 0)) return 2;
        return 0;
    case 0x12:
        return 8;
    default:
        if (r == -5) return 6;
        return 2;
    }
}

/* montar (con la bandera 0x1 del canal apagada, 2): estado 0 → 0; 0xA → 2; 0xB → reintenta tamaño y sector, 0xC y 0xE → el sector
 * (0 o 2); 0xD y 0xF → 8; los demás: sin montar, WRONGDEVICE (-2) → 5, IOERROR → 6, lo demás 2; montada, ENCODING → 4, lo demás 0xC
 * (tabla jumptable_8020C4A4) */
s32 fn_8008D2D0(s32 chan) {
    s32 r, s;

    if (fn_8008EC20(chan) != 0) return 2;
    r = memory_card_mount(chan);
    s = fn_8008EBC4(chan);
    switch ((u32)s) {
    case 0:
        return 0;
    case 0xA:
        return 2;
    case 0xB:
        if (mc_size_retry(chan, 1)) return 2;
        /* fallthrough */
    case 0xC:
    case 0xE:
        if (mc_size_retry(chan, 0)) return 2;
        return 0;
    case 0xD:
    case 0xF:
        return 8;
    default:
        if (fn_8008EC04(chan) != 0) {
            if (r == -2) return 5;
            if (r == -5) return 6;
            return 2;
        }
        if (r == -13) return 4;
        return 0xC;
    }
}

/* 1 si _CARDProbeAndSet[2] no devuelve 1 (el asm: signo de (1 - r) | (r - 1)) */
s32 CARDProbeAndSet2(s32 chan) {
    s32 r = _CARDProbeAndSet2(chan);

    return (s32)((((u32)1 - (u32)r) | ((u32)r - 1)) >> 31);
}

s32 CARDProbeAndSet(s32 chan) {
    s32 r = _CARDProbeAndSet(chan);

    return (s32)((((u32)1 - (u32)r) | ((u32)r - 1)) >> 31);
}

/* suma de los n bytes de p (la suma propia de la partida, en su último u32) */
u32 fn_8008D480(const u8* p, u32 n) {
    u32 s = 0;
    u32 i;

    for (i = 0; i < n; i++) s += p[i];
    return s;
}

/* número de serie de la tarjeta (CARDGetSerialNo) en *serial; solo guarda el estado del canal */
s32 fn_8008D504(s32 chan, u64* serial) {
    s32 n = 0x7FFFFFFF;
    s32 r;

    do {
        r = CARDGetSerialNo(chan, serial);
        n--;
        if (r == 0) {
            n = 0;
            DP(gs32, GADDR(lbl_80277160) + (u32)chan * 4)->v = 0;
        } else if (r == -1) {
            DP(gs32, GADDR(lbl_80277160) + (u32)chan * 4)->v = 5;
        } else {
            n = 0;
            DP(gs32, GADDR(lbl_80277160) + (u32)chan * 4)->v = 4;
        }
    } while (n != 0);
    return r;
}

/* ==== T8.6 (B): el dibujo de la máquina de la tarjeta (los 25 estados de lbl_8020C074), fn_8008A054 y language_related_print ==== */
/* RKO (16/11/26 17:23) — T8.6 (B): desde el asm de GNT4. La bomba fn_80089244 (A) llama a cada uno con r3 = la operación
 * (lbl_8020CD78, fn_800907F4): firma void X(u8* op). Ninguno lleva parches de SCON4 (inventory.csv); los textos cambian en los datos.
 * Los estados 0, 1, 23 y 24 solo llaman a fn_8008A054 (blr). Lo que dibujan son las funciones de code_8008eba0.c (T8.5): fn_80090290
 * el nombre de la ranura, fn_8009009C/fn_8008FBFC los mensajes de +0xD8/+0xE0, fn_8008FEC0/fn_8008FD68 las preguntas de +0xDC y
 * fn_80090168 la línea de ayuda. +0xC es el paso del estado (s16), +0x17 el tipo de pregunta, +0x46 el resultado de la operación. */
extern u8 lbl_8022342C[];           /* GameState: +0x34 banderas, +0xC68 idioma/región (0-6) */
void do_nothing(void);
void set_text(char* s);
void set_text_color(u32 rgba);
void set_text_position_2(s32 x, s32 y);
void set_text_properties(s32 x);
void fn_80082EDC(s32 x);
void fn_800827DC(void);
void fn_800830A4(s32 a);
int msl_sprintf(char* s, const char* fmt, ...);
void fn_8008FBFC(u8* s, s32 k, u32 color);   /* code_8008eba0.c */
void fn_8008FD68(u8* s, s32 k);
void fn_8008FEC0(u8* s, s32 k);
void fn_8009009C(u8* s, s32 k, u32 color);
void fn_80090168(u8* s, s32 y);
void fn_80090290(u8* s, s32 y);

void fn_8008A054(void);
void call_zz_8008a054_1(u8* op);
void call_zz_8008a054_2(u8* op);
void fn_800895C4(u8* op);
void fn_800895E8(u8* op);
void fn_80089654(u8* op);
void fn_800896A0(u8* op);
void fn_800896FC(u8* op);
void fn_800897A4(u8* op);
void fn_80089834(u8* op);
void fn_800898AC(u8* op);
void fn_800898E8(u8* op);
void fn_80089948(u8* op);
void fn_800899A4(u8* op);
void fn_80089A0C(u8* op);
void fn_80089A74(u8* op);
void fn_80089AB0(u8* op);
void fn_80089AEC(u8* op);
void language_related_print(u8* op);
void fn_80089DCC(u8* op);
void fn_80089E48(u8* op);
void fn_80089E98(u8* op);
void fn_80089EE8(u8* op);
void fn_80089F38(u8* op);
void fn_80089FA4(u8* op);
void call_zz_8008a054_3(u8* op);
void call_zz_8008a054_4(u8* op);

#define MCB_S16(p, o) (((gs16*)((u8*)(p) + (o)))->v)
#define MCB_ROJO 0xFF0000FFu        /* el color de los mensajes de error (lis 0xFF00 + 0xFF) */
#define MCB_AVISO 0x08080080u       /* bits 0x80, 0x80000 y 0x8000000 de la operación: el mensaje 6 delante */

/* estados 24, 23, 1 y 0: nada que dibujar (fn_8008A054 es un blr y no lee r3) */
void call_zz_8008a054_1(u8* op) {
    (void)op;
    fn_8008A054();
}

void call_zz_8008a054_2(u8* op) {
    (void)op;
    fn_8008A054();
}

/* estado 22: el nombre de la ranura */
void fn_800895C4(u8* op) {
    fn_80090290(op, 0x40);
}

/* estado 21 (error): con la bandera 0x2000 y sin la 0x4000000, la ranura y el mensaje de error +0x46 - 1 en rojo */
void fn_800895E8(u8* op) {
    if (fn_800907BC(0x2000) == 0) return;
    if (fn_800907BC(0x4000000) != 0) return;
    fn_80090290(op, 0x40);
    fn_8008FBFC(op, op[0x46] - 1, MCB_ROJO);
}

/* estado 20: la ranura, el mensaje 0xD y la pregunta 0 */
void fn_80089654(u8* op) {
    fn_80090290(op, 0x40);
    fn_8009009C(op, 0xD, 0xFFFFFFFFu);
    fn_8008FEC0(op, 0);
}

/* estado 19: sin la bandera 0x4000000, la ranura y el mensaje de error +0x46 - 1 en rojo */
void fn_800896A0(u8* op) {
    if (fn_800907BC(0x4000000) != 0) return;
    fn_80090290(op, 0x40);
    fn_8008FBFC(op, op[0x46] - 1, MCB_ROJO);
}

/* estado 18: la ranura; pasos 0-1: (el mensaje 6 si están los tres bits de MCB_AVISO), el 0xB y la pregunta 0; pasos 2-3: la
 * línea de ayuda */
void fn_800896FC(u8* op) {
    s16 paso;

    fn_80090290(op, 0x40);
    paso = MCB_S16(op, 0xC);
    if (paso >= 0 && paso < 2) {
        if (fn_800907BC(MCB_AVISO) == MCB_AVISO) fn_8009009C(op, 6, 0xFFFFFFFFu);
        fn_8009009C(op, 0xB, 0xFFFFFFFFu);
        fn_8008FEC0(op, 0);
    } else if (paso >= 2 && paso < 4) {
        fn_80090168(op, 0x170);
    }
}

/* estado 17: la ranura, (el mensaje 6), el 0x10 y la pregunta 1 si +0x17 = 2 (si no, la 0) */
void fn_800897A4(u8* op) {
    fn_80090290(op, 0x40);
    if (fn_800907BC(MCB_AVISO) == MCB_AVISO) fn_8009009C(op, 6, 0xFFFFFFFFu);
    fn_8009009C(op, 0x10, 0xFFFFFFFFu);
    if (op[0x17] == 2) {
        fn_8008FEC0(op, 1);
    } else {
        fn_8008FEC0(op, 0);
    }
}

/* estado 16: la ranura; pasos 0-1: el mensaje 0xA y la pregunta 0; paso 2: la línea de ayuda */
void fn_80089834(u8* op) {
    s16 paso;

    fn_80090290(op, 0x40);
    paso = MCB_S16(op, 0xC);
    if (paso == 2) {
        fn_80090168(op, 0x170);
    } else if (paso >= 0 && paso < 2) {
        fn_8009009C(op, 0xA, 0xFFFFFFFFu);
        fn_8008FEC0(op, 0);
    }
}

/* estado 15: la ranura y la línea de ayuda */
void fn_800898AC(u8* op) {
    fn_80090290(op, 0x40);
    fn_80090168(op, 0x170);
}

/* estado 14: sin la bandera 0x4000000, la ranura, el mensaje 9 y la pregunta 0 */
void fn_800898E8(u8* op) {
    if (fn_800907BC(0x4000000) != 0) return;
    fn_80090290(op, 0x40);
    fn_8009009C(op, 9, 0xFFFFFFFFu);
    fn_8008FEC0(op, 0);
}

/* estado 13: como el 19 */
void fn_80089948(u8* op) {
    if (fn_800907BC(0x4000000) != 0) return;
    fn_80090290(op, 0x40);
    fn_8008FBFC(op, op[0x46] - 1, MCB_ROJO);
}

/* estado 12: la ranura, el mensaje 0xE y la pregunta 1 si +0x17 = 2 (si no, la 0) */
void fn_800899A4(u8* op) {
    fn_80090290(op, 0x40);
    fn_8009009C(op, 0xE, 0xFFFFFFFFu);
    if (op[0x17] == 2) {
        fn_8008FEC0(op, 1);
    } else {
        fn_8008FEC0(op, 0);
    }
}

/* estado 11 («ゲームを進めますか？»): la ranura, el mensaje 0xC y la pregunta 1 si +0x17 = 2 (si no, la 0) */
void fn_80089A0C(u8* op) {
    fn_80090290(op, 0x40);
    fn_8009009C(op, 0xC, 0xFFFFFFFFu);
    if (op[0x17] == 2) {
        fn_8008FEC0(op, 1);
    } else {
        fn_8008FEC0(op, 0);
    }
}

/* estados 10 y 9: la ranura y la línea de ayuda */
void fn_80089A74(u8* op) {
    fn_80090290(op, 0x40);
    fn_80090168(op, 0x170);
}

void fn_80089AB0(u8* op) {
    fn_80090290(op, 0x40);
    fn_80090168(op, 0x170);
}

/* estado 8: la ranura, la línea de ayuda en los pasos 4 y 0xA, y la lista de ficheros extra (language_related_print) */
void fn_80089AEC(u8* op) {
    s16 paso;

    fn_80090290(op, 0x40);
    paso = MCB_S16(op, 0xC);
    if (paso == 4 || paso == 0xA) fn_80090168(op, 0x170);
    language_related_print(op);
}

/* la lista de los op[0xB4] ficheros extra en (0x60, 0x80), una línea de 8 por fichero; la elegida (+0x14) en blanco y las demás en
 * gris. Estado de cada uno en DP(+0xC0)[i]: los 4 bits bajos eligen su CARDStat (+0xC4 + k·0x6C), 0x10 = leído (con el idioma del
 * byte +5 de sus datos, +0xCC + i·0x208), 0x20 = roto, 0x80 = vacío. «%2d：nombre：%x:%x» (primera palabra de los datos y hora del
 * CARDStat) si está bien (leído sin los bits 0x30 de GameState+0x34, o un estado sin 0x10 menor que op[0xB4]); si no, el idioma
 * (0-6), «？？？？？» o «NO DATA». Solo con GameState+0xC68 en 0-6. En la consola, con un idioma > 6 o sin ningún bit, set_text dibuja lo
 * que quedara en el búfer de la pila (la línea anterior o restos de otras llamadas en la primera): el port empieza con el búfer vacío
 * y conserva la línea anterior, como el asm. En GNT4 op[0xB4] es 0 (fn_80089308: 0 ficheros extra) y el bucle no se ejecuta. */
void language_related_print(u8* op) {
    char buf[0x10C];            /* sp+0x8, hasta los registros guardados en sp+0x114 */
    u32 stat = MC_W32(op, 0xC4);
    u32 datos = MC_W32(op, 0xCC);
    s32 i;

    buf[0] = 0;
    do_nothing();
    fn_80082EDC(-3);
    set_text_position_2(0x60, 0x80);
    for (i = 0; i < (s32)op[0xB4]; i++) {
        u8 b = DP(u8, MC_W32(op, 0xC0))[i];
        u32 k = b & 0xF;
        s32 bien;
        s32 idioma;

        if (i == (s8)op[0x14]) {
            set_text_color(0xFFFFFFFFu);
        } else {
            set_text_color(0x404040FFu);
        }
        b = DP(u8, MC_W32(op, 0xC0))[i];
        if (b & 0x10) {
            bien = (MC_W32(lbl_8022342C, 0x34) & 0x30) == 0;
        } else {
            bien = b < op[0xB4];
        }
        idioma = (s32)MC_W32(lbl_8022342C, 0xC68);
        if (idioma >= 0 && idioma < 7) {
            if (bien) {
                u32 st = stat + k * 0x6C;

                msl_sprintf(buf, lbl_802017B0 + 0x3C, i + 1, DP(char, st), MC_A32(datos), MC_A32(st + 0x24));
            } else if (b & 0x10) {
                u32 f = 0;

                switch (DP(u8, datos)[5]) {     /* jumptable_8020C0D8: 日本語, 英語, ドイツ語, フランス語, スペイン語, イタリア語, オランダ語 */
                case 0: f = 0x4C; break;
                case 1: f = 0x5C; break;
                case 2: f = 0x68; break;
                case 3: f = 0x78; break;
                case 4: f = 0x8C; break;
                case 5: f = 0xA0; break;
                case 6: f = 0xB4; break;
                default: break;
                }
                if (f != 0) msl_sprintf(buf, lbl_802017B0 + f, i + 1);
            } else if (b & 0x20) {
                msl_sprintf(buf, lbl_802017B0 + 0xC8, i + 1);
            } else if (b & 0x80) {
                msl_sprintf(buf, lbl_802017B0 + 0xDC, i + 1);
            }
            set_text(buf);
        }
        fn_800830A4(8);
        datos += 0x208;
    }
    fn_800827DC();
    set_text_properties(2);
}

/* estado 7: en los pasos < 4, la ranura, el mensaje 8 (con la bandera 0x10000) o el 7, y la pregunta 0 */
void fn_80089DCC(u8* op) {
    if (MCB_S16(op, 0xC) >= 4) return;
    fn_80090290(op, 0x40);
    if (fn_800907BC(0x10000) != 0) {
        fn_8009009C(op, 8, 0xFFFFFFFFu);
    } else {
        fn_8009009C(op, 7, 0xFFFFFFFFu);
    }
    fn_8008FEC0(op, 0);
}

/* estados 6, 5 y 4: con la bandera 0x2000, la ranura y la línea de ayuda */
void fn_80089E48(u8* op) {
    if (fn_800907BC(0x2000) == 0) return;
    fn_80090290(op, 0x40);
    fn_80090168(op, 0x170);
}

void fn_80089E98(u8* op) {
    if (fn_800907BC(0x2000) == 0) return;
    fn_80090290(op, 0x40);
    fn_80090168(op, 0x170);
}

void fn_80089EE8(u8* op) {
    if (fn_800907BC(0x2000) == 0) return;
    fn_80090290(op, 0x40);
    fn_80090168(op, 0x170);
}

/* estado 3: con +0x18 ≠ 0, la línea de ayuda; si no, la pregunta de 3 opciones 3 (con la bandera 0x10000) o la 2 */
void fn_80089F38(u8* op) {
    if (MCB_S16(op, 0x18) != 0) {
        fn_80090168(op, 0x170);
    } else if (fn_800907BC(0x10000) != 0) {
        fn_8008FD68(op, 3);
    } else {
        fn_8008FD68(op, 2);
    }
}

/* estado 2: con la bandera 0x2000 y la 0x20 o la 0x80, la ranura y la línea de ayuda */
void fn_80089FA4(u8* op) {
    if (fn_800907BC(0x2000) == 0) return;
    if (fn_800907BC(0x20) == 0 && fn_800907BC(0x80) == 0) return;
    fn_80090290(op, 0x40);
    fn_80090168(op, 0x170);
}

void call_zz_8008a054_3(u8* op) {
    (void)op;
    fn_8008A054();
}

void call_zz_8008a054_4(u8* op) {
    (void)op;
    fn_8008A054();
}

void fn_8008A054(void) {
}
#undef MCB_S16
#undef MCB_ROJO
#undef MCB_AVISO
/* ==== fin T8.6 (B) ==== */

/* ==== T8.6 (A): la lógica de la máquina de la tarjeta (los 25 estados de lbl_8020C010) y la bomba fn_80089244 ==== */
/* RKO (16/11/26 17:24) — T8.6 (A): la máquina de guardar y cargar de la tarjeta, desde el asm de GNT4 (tarjeta.md §1.1). El estado de la
 * operación es lbl_8020CD78 (fn_800907F4): +0x0 banderas (fn_800907BC/CC/E0), +0x4 estado pedido, +0x8 estado en curso, +0xC paso dentro del
 * estado (s16), +0x10 banderas de dibujo, +0x14 cursor (s8), +0x17 última opción, +0x18 espera en frames (s16), +0x42 tarjetas presentes
 * (bit 0 ranura A, bit 4 ranura B), +0x43 canal, +0x44 cómo fue la lectura (0x80 sin mirar, 0x20 mal, 1 leída), +0x46 mensaje de error (fn_8009045C),
 * +0x48 último resultado, +0x58/+0x5A el mensaje de cada canal (s16), +0x5C/+0x64 bytes y ficheros libres por canal, +0x70 la serie leída por canal,
 * +0x90/+0x94 búferes de la partida y de los extra, +0x98 el del fichero, +0x9C/+0xA0 y +0xB8/+0xBC dónde va la partida (o el extra) en el fichero y
 * cuánto mide, +0xB0/+0xD0 bloques de la partida y de un extra, +0xB2 los del fichero en curso, +0xB4 cuántos extra, +0xB6/+0xB7 cuál, +0xC0 su
 * estado. Cada estado elige el siguiente en +0x4; 0x15 (21) enseña un error y espera un botón, 0x17 (23) cierra y 0x18 (24) es «hecho».
 * Las tablas de estados son punteros a función en la RAM de consola: la bomba las recorre con GFNCALL (lbl_8020C010 para la lógica, lbl_8020C074
 * para el dibujo, que es de B) y cada estado recibe el estado de la operación en r3. SCON4 («Skip Memory Card Warning Message») toca dos: los
 * avisos de fn_8008A09C y _queryContinueWithoutSaving no esperan (if (SCON4())). */
#define MQ_W(p, o)  (((gu32*)((u8*)(p) + (o)))->v)
#define MQ_H(p, o)  (((gs16*)((u8*)(p) + (o)))->v)
#define MQ_UH(p, o) (((gu16*)((u8*)(p) + (o)))->v)
#define MQ_A32(a)   (DP(gu32, (u32)(a))->v)    /* palabra en una dirección de consola calculada en u32 */
#define MQ_AB(a)    (DP(u8, (u32)(a))[0])      /* byte en una dirección de consola calculada en u32 */

#include <string.h>
extern u8 lbl_8020C010[];       /* .data: los 25 estados de lógica (punteros a función) */
extern u8 lbl_8020C074[];       /* .data: los 25 de dibujo (B) */

int gos_tarjeta(void);          /* port/src/os/tarjeta.c: el modo de SCON4_TARJETA (0 = NO: la bomba nula) */
void fn_800907CC(u32 m);
void fn_800907E0(u32 m);
void* fn_800907F4(void);
void fn_8008ED54(s32 init);
void fn_8009045C(s32 v);
void fn_80090490(s32 unmount);
void fn_80090514(void);
void fn_800905E4(void);
void fn_80090638(void);
void fn_8009067C(void);
void fn_800906C0(void);
void* fn_8008EBA0(s32 chan);
s32 fn_8008EBD4(s32 chan);
void fn_8008EEB0(u8* s);
s32 fn_8008EF08(u8* s);
s32 fn_8008EF94(u8* s);
s32 fn_8008F070(u8* s);
void fn_8008F680(u8* s);
u16 fn_8008F704(char* dst, u8* s, s32 extra);
s32 fn_8008F814(u8* s, u32 up, u32 down);
s32 fn_8008F9A4(u8* s, u32 up, u32 down);
s32 MsgMoveCursor(u8* s, u32 up, u32 down);
void fn_800903A0(u8* s, u32 on);
void fn_80090354(void);
s32 memory_card_free_blocks(s32 chan, s32* bytes, s32* files);
s32 memory_card_delete(s32 chan, char* name);
s32 memory_card_close(s32 chan);
s32 memory_card_set_status(s32 chan);
s32 memory_card_get_status(s32 chan);
s32 memory_card_get_xferred_bytes(s32 chan, s32 update);
s32 fn_8008D67C(s32 chan, void* hdr);
void DCStoreRange(void* addr, u32 len);
void fn_800116D0(void);

s32 fn_80089244(void);
void fn_8008A058(void* op);
void fn_8008A05C(void* op);
void fn_8008A098(void* op);
void fn_8008A09C(void* op);
void fn_8008A534(void* op);
void fn_8008A620(void* op);
void fn_8008A704(void* op);
void fn_8008A920(void* op);
void fn_8008AB48(void* op);
void fn_8008ADBC(void* op);
void fn_8008AEA0(void* op);
void fn_8008B088(void* op);
void queryContinueWithoutSaving(void* op);
void _queryContinueWithoutSaving(void* op);
void fn_8008B3D8(void* op);
void fn_8008B6BC(void* op);
void fn_8008B9F4(void* op);
void fn_8008BC04(void* op);
void fn_8008BE00(void* op);
void fn_8008C064(void* op);
void fn_8008C1CC(void* op);
void fn_8008C358(void* op);
void fn_8008C4FC(void* op);
void fn_8008C6FC(void* op);
void fn_8008C788(void* op);

/* la bomba: un frame de la máquina. Copia el estado pedido (+0x4) al de este frame (+0x8), ejecuta su lógica, prepara el texto
 * (fn_800903A0 con la bandera 0x400), ejecuta su dibujo con el mismo índice (+0x8, aunque la lógica haya pedido otro) y cierra el texto
 * (fn_80090354). Si la lógica cambió de estado, el siguiente empieza con el paso y su contador (+0xC, +0xE) a 0 y sin las banderas de
 * dibujo 0x3E. Devuelve 0 cuando el estado pedido es 0x18 (hecho). En el port, con SCON4_TARJETA sin definir o «no» (gos_tarjeta() = 0),
 * es la bomba nula de siempre: 0 a la primera sin tocar nada (lo que hacía el stub; los 75 escenarios siguen iguales a T5.80). */
s32 fn_80089244(void) {
    u8* s;

    if (gos_tarjeta() == 0) return 0;
    s = (u8*)fn_800907F4();
    MQ_W(s, 0x8) = MQ_W(s, 0x4);
    GFNCALL(void (*)(void*), MQ_A32(GADDR(lbl_8020C010) + MQ_W(s, 0x8) * 4))(s);
    fn_800903A0(s, 1);
    GFNCALL(void (*)(void*), MQ_A32(GADDR(lbl_8020C074) + MQ_W(s, 0x8) * 4))(s);
    fn_80090354();
    if (MQ_W(s, 0x8) != MQ_W(s, 0x4)) {
        MQ_H(s, 0xE) = 0;
        MQ_H(s, 0xC) = 0;
        MQ_W(s, 0x10) = MQ_W(s, 0x10) & ~0x3Eu;
    }
    return MQ_W(s, 0x4) != 0x18;
}

/* estado 24: hecho (blr) */
void fn_8008A058(void* op) {
    (void)op;
}

/* estado 23: cierre: desmonta (si se pidió), suelta el búfer del fichero y el aviso de acceso, y pasa a 24 */
void fn_8008A05C(void* op) {
    fn_800905E4();
    fn_80090514();
    fn_8009067C();
    MQ_W(op, 0x4) = 0x18;
}

/* estado 22: nada (blr) */
void fn_8008A098(void* op) {
    (void)op;
}

/* sondeo de los canales mientras se enseña un aviso (estados 11 y 21, con la bandera 0x20): canal 0 (y 1 sin la bandera 0x80); si el
 * canal tenía el mensaje 1 (sin tarjeta) y ahora la hay, o si la tarjeta que había desaparece, 1; si no, 0 */
static s32 mq_sondeo(u8* s, s32 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        if (MQ_H(s, 0x58 + i * 2) == 1) {
            if (CARDProbeAndSet(i) == 0) return 1;
        } else {
            if (CARDProbeAndSet2(i) != 0) return 1;
        }
    }
    return 0;
}

/* estado 21: el mensaje de error (+0x46) y la espera de A. Con la bandera 0x4000000 (el recorrido de la bonificación), cierra sin más.
 * Con la bandera 0x20 (operación sobre los dos canales): elige qué canal enseña (si no hay tarjeta en el 0 y se miran los dos, prueba
 * el 1 desde el estado 4) y salta a las preguntas de los estados 13/14/19 según el mensaje; si cambia la tarjeta, vuelve al 1. SCON4 no
 * espera los 0x14 frames ni la A (+0x19C y +0x244 del asm). Sin la bandera 0x20, la espera y la A deciden entre formatear (0x10),
 * borrar (0x14), los extra (8), cerrar (0x17), preguntar si seguir sin guardar (0xB) o volver a empezar (1). El asm del ramal 0x20 compara
 * +0x8 con 0x10 aunque la bomba lo pone a 0x15 */
void fn_8008A09C(void* op) {
    u8* s = (u8*)op;
    s32 n;
    s32 r;

    if (fn_800907BC(0x04000000) != 0) {
        fn_80090490(1);
        MQ_W(s, 0x4) = 0x17;
        return;
    }
    if (fn_800907BC(0x20) != 0) {
        n = fn_800907BC(0x80) == 0;
        if (MQ_H(s, 0xC) != 1) {
            if (s[0x43] == 0 && n != 0) {
                fn_80090490(1);
                fn_800907CC(0xFFFFDFFFu);
                s[0x14] = 0;
                s[0x43] = s[0x43] + 1;
                MQ_W(s, 0x4) = 4;
            } else {
                fn_80090490(0);
                if (n == 0 || MQ_H(s, 0x58) == MQ_H(s, 0x5A)) {
                    s[0x43] = 0;
                    s[0x46] = (u8)MQ_H(s, 0x58);
                } else if (MQ_H(s, 0x58) == 1) {
                    s[0x43] = 1;
                    s[0x46] = (u8)MQ_H(s, 0x5A);
                } else {
                    s[0x43] = 0;
                    s[0x46] = (u8)MQ_H(s, 0x58);
                }
                fn_800907E0(0x2000);
                if (s[0x46] != 1) {
                    if (fn_800907BC(1) == 0 && (s[0x44] & 0x20) && s[0x46] != 9) {
                        s[0x46] = 8;
                    } else if (s[0x46] == 5) {
                        MQ_W(s, 0x4) = 0x13;
                        return;
                    } else if (s[0x46] == 4) {
                        MQ_W(s, 0x4) = 0xE;
                        return;
                    } else if (s[0x46] == 3) {
                        MQ_W(s, 0x4) = 0xD;
                        return;
                    }
                }
                MQ_H(s, 0x18) = SCON4() ? 0 : 0x14;
                MQ_H(s, 0xC) = 1;
            }
        }
        if (mq_sondeo(s, n + 1) != 0) {
            fn_80090490(1);
            MQ_W(s, 0x4) = 1;
        }
        if (MQ_H(s, 0x18) != 0) {
            MQ_H(s, 0x18) = MQ_H(s, 0x18) - 1;
            return;
        }
        r = SCON4() ? 0xA : MsgMoveCursor(s, 0x100, 0);
        if (r == 0) return;
        if (r != 0xA) return;
        if (fn_800907BC(0x10000) == 0 && s[0x46] == 8) {
            if (MQ_W(s, 0x8) == 0x10) {
                fn_80090490(1);
                MQ_W(s, 0x4) = 0xB;
            } else {
                MQ_W(s, 0x4) = 0x10;
            }
            return;
        }
        if (s[0x46] == 0xE) {
            fn_80090490(1);
            MQ_W(s, 0x4) = 0x17;
        } else {
            fn_80090490(1);
            MQ_W(s, 0x4) = 0xB;
        }
        return;
    }
    if (MQ_H(s, 0xC) == 0) {
        fn_80090490(0);
        s[0x14] = 0;
        MQ_H(s, 0x18) = 0x14;
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
    }
    if (s[0x46] == 1) {
        if (CARDProbeAndSet(s[0x43]) == 0) {
            MQ_W(s, 0x4) = 1;
            return;
        }
    } else {
        if (CARDProbeAndSet2(s[0x43]) != 0) {
            MQ_W(s, 0x4) = 1;
            return;
        }
    }
    if (MQ_H(s, 0x18) != 0) {
        MQ_H(s, 0x18) = MQ_H(s, 0x18) - 1;
        return;
    }
    r = MsgMoveCursor(s, 0x100, 0);
    if (r == 0) return;
    if (r != 0xA) return;
    if (fn_800907BC(0x10000) == 0 && s[0x46] == 8) {
        MQ_W(s, 0x4) = 0x10;
        return;
    }
    if (fn_800907BC(0x20000) != 0) {
        fn_80090490(1);
        MQ_W(s, 0x4) = 0x14;
        return;
    }
    if (s[0xB4] != 0) {
        if (s[0x46] >= 7) {
            MQ_W(s, 0x4) = 8;
            return;
        }
        fn_80090490(1);
        MQ_W(s, 0x4) = fn_800907BC(0x80) != 0 ? 0x17 : 1;
        return;
    }
    fn_80090490(1);
    if (fn_800907BC(0x80) != 0) {
        MQ_W(s, 0x4) = fn_800907BC(0x10800) == 0x10800 ? 0xB : 0x17;
    } else {
        MQ_W(s, 0x4) = 1;
    }
}

/* estado 20: pregunta de dos opciones (cursor en 1): con A, la primera (0) vuelve al estado 1 y la otra cierra; con B, cierra */
void fn_8008A534(void* op) {
    u8* s = (u8*)op;

    if (MQ_H(s, 0xC) == 0) {
        s[0x14] = 1;
        s[0x17] = 1;
        MQ_H(s, 0x18) = 0x14;
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
    }
    if (fn_8008EC20(s[0x43]) != 0) {
        MQ_W(s, 0x4) = 0x15;
        fn_8009045C(1);
        return;
    }
    if (MQ_H(s, 0x18) != 0) {
        MQ_H(s, 0x18) = MQ_H(s, 0x18) - 1;
        return;
    }
    switch (MsgMoveCursor(s, 0x100, 0x200)) {
    case 0xA:
        if ((s8)s[0x14] == 0) {
            MQ_W(s, 0x4) = 1;
            break;
        }
        /* fallthrough */
    case -0xA:
        MQ_W(s, 0x4) = 0x17;
        break;
    }
}

/* estados 19 y 13 (iguales): aviso con espera; con la bandera 0x4000000 cierra; sin tarjeta, error 1; con A, el estado 0xE */
void fn_8008A620(void* op) {
    u8* s = (u8*)op;

    if (fn_800907BC(0x04000000) != 0) {
        fn_80090490(1);
        MQ_W(s, 0x4) = 0x17;
        return;
    }
    if (MQ_H(s, 0xC) == 0) {
        fn_80090490(0);
        s[0x14] = 0;
        MQ_H(s, 0x18) = 0x14;
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
    }
    if (fn_8008EC20(s[0x43]) != 0) {
        MQ_W(s, 0x4) = 0x15;
        fn_8009045C(1);
        return;
    }
    if (MQ_H(s, 0x18) != 0) {
        MQ_H(s, 0x18) = MQ_H(s, 0x18) - 1;
        return;
    }
    if (MsgMoveCursor(s, 0x100, 0) == 0xA) MQ_W(s, 0x4) = 0xE;
}

/* después de una pregunta con A en «no» o con B (estados 17 y 18): el estado al que se vuelve sin hacer nada (0x14 con la
 * bandera 0x20000, 8 con extra, 0x17 con la bandera 0x80, si no 1) */
static void mq_no(u8* s) {
    if (fn_800907BC(0x20000) != 0) {
        MQ_W(s, 0x4) = 0x14;
    } else if (s[0xB4] != 0) {
        MQ_W(s, 0x4) = 8;
    } else if (fn_800907BC(0x80) != 0) {
        MQ_W(s, 0x4) = 0x17;
    } else {
        MQ_W(s, 0x4) = 1;
    }
}

/* estado 18: ¿sobrescribir? (cursor en 1; sin la bandera 0x80000, sin extra y con la 0x800 se salta la pregunta). Paso 2: abre el fichero
 * (+0x10 |= 0xA, aviso de acceso) y pasa a escribir (0xA); si falla, error 2 (IOERROR) u 0xB */
void fn_8008A704(void* op) {
    u8* s = (u8*)op;
    char name[0x34];    /* sp+0x8 */
    s32 r;

    if (fn_8008EC20(s[0x43]) != 0) {
        MQ_W(s, 0x4) = 0x15;
        fn_8009045C(1);
        return;
    }
    switch (MQ_H(s, 0xC)) {
    case 0:
        s[0x14] = 1;
        s[0x17] = 1;
        MQ_H(s, 0x18) = 0x14;
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
        if (fn_800907BC(0x80000) == 0 && s[0xB4] == 0 && fn_800907BC(0x800) == 0x800) MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
        /* fallthrough */
    case 1:
        if (MQ_H(s, 0x18) != 0) {
            MQ_H(s, 0x18) = MQ_H(s, 0x18) - 1;
            return;
        }
        switch (MsgMoveCursor(s, 0x100, 0x200)) {
        case 0xA:
            if ((s8)s[0x14] == 0) {
                MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
                break;
            }
            /* fallthrough */
        case -0xA:
            mq_no(s);
            break;
        }
        break;
    case 2:
        MQ_W(s, 0x10) = MQ_W(s, 0x10) | 0xA;
        fn_800906C0();
        fn_8008F704(name, s, s[0xB4]);
        r = fn_8008D104(s[0x43], name);
        MQ_W(s, 0x48) = (u32)r;
        if (r != 0) {
            MQ_W(s, 0x4) = 0x15;
            fn_8009045C((s32)MQ_W(s, 0x48) == 6 ? 2 : 0xB);
            break;
        }
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
        /* fallthrough */
    case 3:
        MQ_W(s, 0x4) = 0xA;
        break;
    }
}

/* estado 17: ¿crear la partida? (cursor en 1). Con A en «sí», +0x10 |= 0xA y paso 2: crea el fichero (fn_8008D040, aviso de acceso); si
 * falla, error 0x11/0xF (sin sitio: con extra o sin ellos), 2 (IOERROR) o 9. Paso 3: a escribir (0xA) con el paso a 2 (la bomba lo pone a 0) */
void fn_8008A920(void* op) {
    u8* s = (u8*)op;
    char name[0x34];    /* sp+0x8 */
    s32 r;

    if (fn_8008EC20(s[0x43]) != 0) {
        MQ_W(s, 0x4) = 0x15;
        fn_8009045C(1);
        return;
    }
    switch (MQ_H(s, 0xC)) {
    case 0:
        s[0x14] = 1;
        s[0x17] = 1;
        MQ_H(s, 0x18) = 0x14;
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
        /* fallthrough */
    case 1:
        if (MQ_H(s, 0x18) != 0) {
            MQ_H(s, 0x18) = MQ_H(s, 0x18) - 1;
            return;
        }
        switch (MsgMoveCursor(s, 0x100, 0x200)) {
        case 0xA:
            if ((s8)s[0x14] == 0) {
                MQ_W(s, 0x10) = MQ_W(s, 0x10) | 0xA;
                MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
                break;
            }
            /* fallthrough */
        case -0xA:
            mq_no(s);
            break;
        }
        break;
    case 2:
        fn_800906C0();
        fn_8008F704(name, s, s[0xB4]);
        r = fn_8008D040(s[0x43], name, MQ_UH(s, 0xB2));
        MQ_W(s, 0x48) = (u32)r;
        if (r != 0) {
            MQ_W(s, 0x4) = 0x15;
            switch ((s32)MQ_W(s, 0x48)) {
            case 9:
            case 0xA:
                fn_8009045C(s[0xB4] != 0 ? 0x11 : 0xF);
                break;
            case 6:
                fn_8009045C(2);
                break;
            default:
                fn_8009045C(9);
                break;
            }
            break;
        }
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
        break;
    case 3:
        MQ_W(s, 0x4) = 0xA;
        MQ_H(s, 0xC) = MQ_H(s, 0xC) - 1;
        break;
    }
}

/* estado 16: ¿borrar? (cursor en 1; +0x10 |= 0x22). Con A en «sí»: monta si hace falta, borra el fichero (con la bandera 0x20, la partida;
 * si no, la del extra en curso) y, con la bandera 0x20, desmonta y vuelve a 1; con extra, lo marca sin mirar (0x80) y vuelve a 8; si no, cierra.
 * «No» o B: 0xC con la bandera 0x20, 8 con extra, 0x17 con la 0x80, si no 1. Errores: 9 */
void fn_8008AB48(void* op) {
    u8* s = (u8*)op;
    char name[0x34];    /* sp+0x8 */
    s32 r;

    if (fn_8008EC20(s[0x43]) != 0) {
        MQ_W(s, 0x4) = 0x15;
        fn_8009045C(1);
        return;
    }
    MQ_W(s, 0x10) = MQ_W(s, 0x10) | 0x22;
    switch (MQ_H(s, 0xC)) {
    case 0:
        s[0x14] = 1;
        s[0x17] = 1;
        MQ_H(s, 0x18) = 0x14;
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
        /* fallthrough */
    case 1:
        if (MQ_H(s, 0x18) != 0) {
            MQ_H(s, 0x18) = MQ_H(s, 0x18) - 1;
            return;
        }
        switch (MsgMoveCursor(s, 0x100, 0x200)) {
        case 0xA:
            if ((s8)s[0x14] == 0) {
                MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
                break;
            }
            /* fallthrough */
        case -0xA:
            if (fn_800907BC(0x20) != 0) {
                MQ_W(s, 0x4) = 0xC;
            } else if (s[0xB4] != 0) {
                MQ_W(s, 0x4) = 8;
            } else if (fn_800907BC(0x80) != 0) {
                MQ_W(s, 0x4) = 0x17;
            } else {
                MQ_W(s, 0x4) = 1;
            }
        }
        break;
    case 2:
        if (fn_8008EC04(s[0x43]) != 0) {
            r = fn_8008D2D0(s[0x43]);
            MQ_W(s, 0x48) = (u32)r;
            if (r != 0) {
                MQ_W(s, 0x4) = 0x15;
                fn_8009045C(9);
                break;
            }
            fn_80090638();
        }
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
        /* fallthrough */
    case 3:
        if (fn_800907BC(0x20) != 0) {
            fn_8008F704(name, s, 0);
        } else {
            fn_8008F704(name, s, s[0xB4]);
        }
        if (memory_card_delete(s[0x43], name) != 0) {
            MQ_W(s, 0x4) = 0x15;
            fn_8009045C(9);
            break;
        }
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
        /* fallthrough */
    case 4:
        if (fn_800907BC(0x20) != 0) {
            fn_800905E4();
            MQ_W(s, 0x4) = 1;
        } else if (s[0xB4] != 0) {
            MQ_AB(MQ_W(s, 0xC0) + s[0xB6]) = 0x80;
            MQ_W(s, 0x4) = 8;
        } else {
            MQ_W(s, 0x4) = 0x17;
        }
        break;
    }
}

/* estado 15: formatear (+0x10 |= 0x12). Paso 0: quita la lectura (fn_8008F680) y, sin extra, la bandera 0x1000. Paso 1: fn_8008D1C4; bien,
 * desmonta, quita 0x300 y vuelve al montaje (4); mal, banderas 0x300 y error 0xC */
void fn_8008ADBC(void* op) {
    u8* s = (u8*)op;
    s32 r;

    if (fn_8008EC20(s[0x43]) != 0) {
        MQ_W(s, 0x4) = 0x15;
        fn_8009045C(1);
        return;
    }
    MQ_W(s, 0x10) = MQ_W(s, 0x10) | 0x12;
    switch (MQ_H(s, 0xC)) {
    case 0:
        fn_8008F680(s);
        if (s[0xB4] == 0) fn_800907CC(0xFFFFEFFFu);
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
        break;
    case 1:
        r = fn_8008D1C4(s[0x43]);
        MQ_W(s, 0x48) = (u32)r;
        if (r != 0) {
            fn_800907E0(0x300);
            MQ_W(s, 0x4) = 0x15;
            fn_8009045C(0xC);
            break;
        }
        fn_800905E4();
        fn_800907CC(0xFFFFFCFFu);
        MQ_W(s, 0x4) = 4;
        break;
    }
}

/* estado 14: ¿formatear? (cursor en 1). Con la bandera 0x4000000 cierra. Con A en «sí», paso 2: monta si hace falta (error 9) y pasa a 0xF.
 * «No» o B: 0xB con la bandera 0x20 o con las 0x10880 juntas; si no, 0x14 / 0x17 / 1 */
void fn_8008AEA0(void* op) {
    u8* s = (u8*)op;
    s32 r;

    if (fn_800907BC(0x04000000) != 0) {
        fn_80090490(1);
        MQ_W(s, 0x4) = 0x17;
        return;
    }
    if (fn_8008EC20(s[0x43]) != 0) {
        MQ_W(s, 0x4) = 0x15;
        fn_8009045C(1);
        return;
    }
    switch (MQ_H(s, 0xC)) {
    case 0:
        s[0x14] = 1;
        s[0x17] = 1;
        MQ_H(s, 0x18) = 0x14;
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
        break;
    case 1:
        if (MQ_H(s, 0x18) != 0) {
            MQ_H(s, 0x18) = MQ_H(s, 0x18) - 1;
            return;
        }
        switch (MsgMoveCursor(s, 0x100, 0x200)) {
        case 0xA:
            if ((s8)s[0x14] == 0) {
                MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
                break;
            }
            /* fallthrough */
        case -0xA:
            if (fn_800907BC(0x20) != 0 || fn_800907BC(0x10880) == 0x10880) {
                MQ_W(s, 0x4) = 0xB;
            } else if (fn_800907BC(0x20000) != 0) {
                MQ_W(s, 0x4) = 0x14;
            } else if (fn_800907BC(0x80) != 0) {
                MQ_W(s, 0x4) = 0x17;
            } else {
                MQ_W(s, 0x4) = 1;
            }
        }
        break;
    case 2:
        if (fn_8008EC04(s[0x43]) != 0) {
            r = fn_8008D2D0(s[0x43]);
            MQ_W(s, 0x48) = (u32)r;
            if (r != 0) {
                MQ_W(s, 0x4) = 0x15;
                fn_8009045C(9);
                break;
            }
            fn_80090638();
        }
        MQ_W(s, 0x4) = 0xF;
        break;
    }
}

/* estado 13: igual que el 19 */
void fn_8008B088(void* op) {
    u8* s = (u8*)op;

    if (fn_800907BC(0x04000000) != 0) {
        fn_80090490(1);
        MQ_W(s, 0x4) = 0x17;
        return;
    }
    if (MQ_H(s, 0xC) == 0) {
        fn_80090490(0);
        s[0x14] = 0;
        MQ_H(s, 0x18) = 0x14;
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
    }
    if (fn_8008EC20(s[0x43]) != 0) {
        MQ_W(s, 0x4) = 0x15;
        fn_8009045C(1);
        return;
    }
    if (MQ_H(s, 0x18) != 0) {
        MQ_H(s, 0x18) = MQ_H(s, 0x18) - 1;
        return;
    }
    if (MsgMoveCursor(s, 0x100, 0) == 0xA) MQ_W(s, 0x4) = 0xE;
}

/* estado 12: el 11 (el asm llama a _queryContinueWithoutSaving con op en r3) */
void queryContinueWithoutSaving(void* op) {
    _queryContinueWithoutSaving(op);
}

/* estado 11: «このまま進めた場合セーブできません / ゲームを進めますか？» (sí / no / 本体メモリーカード画面へ si +0x46 es 0xF, 0x11 o 0x13). Si la
 * tarjeta cambia (con la bandera 0x20, en los canales que se miran; si no, en el de la operación), vuelve al estado 1. Con A: «sí» (0)
 * quita la bandera 0x8000000 y cierra (0x17); la tercera opción vuelve al menú de la consola (OSResetSystem(1, 0, 1), tras dos frames
 * vacíos y GXFlush); «no» o B, vuelve a 1 (con las banderas 0x300 si alguna estaba). SCON4 no espera: cursor en «sí», sin los 0x14 frames y
 * como si se pulsara A (+0x2C, +0x80 y +0x184 del asm) */
void _queryContinueWithoutSaving(void* op) {
    u8* s = (u8*)op;
    s32 r;

    if (MQ_H(s, 0xC) == 0) {
        s[0x14] = SCON4() ? 0 : 1;
        if (fn_800907BC(0x10000000) == 0) {
            if (s[0x46] == 0xF || s[0x46] == 0x11 || s[0x46] == 0x13) {
                s[0x17] = 2;
            } else {
                s[0x17] = 1;
            }
        } else {
            s[0x17] = 1;
        }
        MQ_H(s, 0x18) = SCON4() ? 0 : 0x14;
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
    }
    if (fn_800907BC(0x20) != 0) {
        if (mq_sondeo(s, (fn_800907BC(0x80) == 0) + 1) != 0) {
            MQ_W(s, 0x4) = 1;
            return;
        }
    } else if (s[0x46] == 1) {
        if (CARDProbeAndSet(s[0x43]) == 0) {
            MQ_W(s, 0x4) = 1;
            return;
        }
    } else {
        if (CARDProbeAndSet2(s[0x43]) != 0) {
            MQ_W(s, 0x4) = 1;
            return;
        }
    }
    if (MQ_H(s, 0x18) != 0) {
        MQ_H(s, 0x18) = MQ_H(s, 0x18) - 1;
        return;
    }
    r = SCON4() ? 0xA : MsgMoveCursor(s, 0x100, 0x200);
    switch (r) {
    case 0xA:
        if ((s8)s[0x14] == 0) {
            fn_800907CC(0xF7FFFFFFu);
            MQ_W(s, 0x4) = 0x17;
            break;
        }
        if ((s8)s[0x14] == 2) {
            fn_800116D0();
            fn_800116D0();
            GXFlush();
            OSResetSystem(1, 0, 1);
            break;
        }
        /* fallthrough */
    case -0xA:
        if (fn_800907BC(0x300) != 0) fn_800907E0(0x300);
        MQ_W(s, 0x4) = 1;
        break;
    }
}

/* estado 10: escribir. +0x10 |= 0xA. Paso 0: sin extra, bandera 0x1000; cabecera (fn_8008D67C), la partida (o el extra) al búfer del
 * fichero, la suma propia en su última palabra, DCStoreRange y la cuenta de bytes a 0. Pasos 1 y 2: arrancar y esperar la escritura (errores
 * 2/0xB). Pasos 3 y 4: CARDSetStatus y CARDGetStatus; la hora del fichero en +0x4C, lbl_80224B58+0x20 a 0 (el autoguardado), cierra el
 * fichero, quita el aviso de acceso, bandera 0x2000000, la serie (fn_8008EEB0) y cierra (0x17) */
void fn_8008B3D8(void* op) {
    u8* s = (u8*)op;
    s32 r;

    if (fn_8008EC20(s[0x43]) != 0) {
        MQ_W(s, 0x4) = 0x15;
        fn_8009045C(1);
        return;
    }
    MQ_W(s, 0x10) = MQ_W(s, 0x10) | 0xA;
    switch (MQ_H(s, 0xC)) {
    case 0:
        if (s[0xB4] == 0) fn_800907E0(0x1000);
        fn_8008D67C(s[0x43], lbl_8020BE90);
        if (s[0xB4] != 0) {
            MQ_UH(s, 0xB2) = MQ_UH(s, 0xD0);
            memcpy(DP(void, MQ_W(s, 0x98) + MQ_W(s, 0xB8)), DP(void, MQ_W(s, 0x94)), MQ_W(s, 0xBC));
        } else {
            MQ_UH(s, 0xB2) = MQ_UH(s, 0xB0);
            memcpy(DP(void, MQ_W(s, 0x98) + MQ_W(s, 0x9C)), DP(void, MQ_W(s, 0x90)), MQ_W(s, 0xA0));
        }
        {
            u32 sum = fn_8008D480(DP(u8, MQ_W(s, 0x98)), MQ_UH(s, 0xB2) * fn_8008EBB4(s[0x43]) - 4);

            MQ_A32(MQ_W(s, 0x98) + ((u32)MQ_UH(s, 0xB2) << 13) - 4) = sum;
        }
        DCStoreRange(DP(void, MQ_W(s, 0x98)), MQ_UH(s, 0xB2) * fn_8008EBB4(s[0x43]));
        memory_card_get_xferred_bytes(s[0x43], 1);
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
        /* fallthrough */
    case 1:
        r = fn_8008CE50(s[0x43], DP(void, MQ_W(s, 0x98)), MQ_UH(s, 0xB2), 0);
        MQ_W(s, 0x48) = (u32)r;
        if ((s32)MQ_W(s, 0x48) != 0) {
            MQ_W(s, 0x4) = 0x15;
            fn_8009045C((s32)MQ_W(s, 0x48) == 6 ? 2 : 0xB);
            break;
        }
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
        break;
    case 2:
        r = fn_8008CE10(s[0x43], DP(void, MQ_W(s, 0x98)), MQ_UH(s, 0xB2), 0);
        MQ_W(s, 0x48) = (u32)r;
        if ((s32)MQ_W(s, 0x48) == 1) break;
        if ((s32)MQ_W(s, 0x48) != 0) {
            MQ_W(s, 0x4) = 0x15;
            fn_8009045C((s32)MQ_W(s, 0x48) == 6 ? 2 : 0xB);
            break;
        }
        fn_80090514();
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
        break;
    case 3:
        memory_card_set_status(s[0x43]);
        if (fn_8008EBC4(s[0x43]) != 0) {
            MQ_W(s, 0x4) = 0x15;
            fn_8009045C(0xB);
            break;
        }
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
        /* fallthrough */
    case 4:
        memory_card_get_status(s[0x43]);
        if (fn_8008EBC4(s[0x43]) != 0) {
            MQ_W(s, 0x4) = 0x15;
            fn_8009045C(0xB);
            break;
        }
        MQ_W(s, 0x4C) = MQ_W(fn_8008EBA0(s[0x43]), 0x24);
        MQ_W(lbl_80224B58, 0x20) = 0;
        memory_card_close(s[0x43]);
        fn_8009067C();
        fn_800907E0(0x02000000);
        fn_8008EEB0(s);
        MQ_W(s, 0x4) = 0x17;
        break;
    }
}

/* estado 9: leer. +0x10 |= 6. Paso 0: sin extra, quita la bandera 0x1000; abre el fichero (errores 7 NOFILE, 2 IOERROR, 0xA), comentario
 * sin dirección (+0x38 = -1 en el CARDStat del canal) → 8, búfer de +0xB2 sectores (sin él, 0xA). Pasos 1 y 2: arrancar y esperar la lectura
 * (2/0xA) y cerrar. Paso 3: la suma propia (si no casa, 8: «セーブデータが壊れています»), la partida (o el extra) a su sitio, DCStoreRange,
 * suelta el búfer y el aviso, aplica la partida (save_data_process_if_found), bandera 0x1000000, la serie y cierra (0x17) */
void fn_8008B6BC(void* op) {
    u8* s = (u8*)op;
    char name[0x30];    /* sp+0x8 */
    s32 r;

    if (fn_8008EC20(s[0x43]) != 0) {
        MQ_W(s, 0x4) = 0x15;
        fn_8009045C(1);
        return;
    }
    MQ_W(s, 0x10) = MQ_W(s, 0x10) | 6;
    switch (MQ_H(s, 0xC)) {
    case 0:
        if (s[0xB4] == 0) fn_800907CC(0xFFFFEFFFu);
        fn_8008F704(name, s, s[0xB4]);
        fn_800906C0();
        r = fn_8008D104(s[0x43], name);
        MQ_W(s, 0x48) = (u32)r;
        if (r != 0) {
            MQ_W(s, 0x4) = 0x15;
            switch ((s32)MQ_W(s, 0x48)) {
            case 0xB:
                fn_8009045C(7);
                break;
            case 6:
                fn_8009045C(2);
                break;
            default:
                fn_8009045C(0xA);
                break;
            }
            break;
        }
        if (MQ_W(fn_8008EBA0(s[0x43]), 0x38) == 0xFFFFFFFFu) {
            MQ_W(s, 0x4) = 0x15;
            fn_8009045C(8);
            break;
        }
        fn_80090570(MQ_UH(s, 0xB2) * fn_8008EBB4(s[0x43]));
        if (MQ_W(s, 0x98) == 0) {
            MQ_W(s, 0x4) = 0x15;
            fn_8009045C(0xA);
            break;
        }
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
        break;
    case 1:
        r = fn_8008CF68(s[0x43], DP(void, MQ_W(s, 0x98)), MQ_UH(s, 0xB2), 0);
        MQ_W(s, 0x48) = (u32)r;
        if ((s32)MQ_W(s, 0x48) != 0) {
            MQ_W(s, 0x4) = 0x15;
            fn_8009045C((s32)MQ_W(s, 0x48) == 6 ? 2 : 0xA);
            break;
        }
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
        break;
    case 2:
        r = fn_8008CF28(s[0x43], DP(void, MQ_W(s, 0x98)), MQ_UH(s, 0xB2), 0);
        MQ_W(s, 0x48) = (u32)r;
        if ((s32)MQ_W(s, 0x48) == 1) break;
        if ((s32)MQ_W(s, 0x48) != 0) {
            MQ_W(s, 0x4) = 0x15;
            fn_8009045C((s32)MQ_W(s, 0x48) == 6 ? 2 : 0xA);
            break;
        }
        memory_card_close(s[0x43]);
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
        break;
    case 3: {
        u32 sum = fn_8008D480(DP(u8, MQ_W(s, 0x98)), MQ_UH(s, 0xB2) * fn_8008EBB4(s[0x43]) - 4);
        u32 buf = MQ_W(s, 0x98);
        u32 n;

        if (sum != MQ_A32(buf + ((u32)MQ_UH(s, 0xB2) << 13) - 4)) {
            MQ_W(s, 0x4) = 0x15;
            fn_8009045C(8);
            break;
        }
        if (s[0xB4] != 0) {
            n = MQ_W(s, 0xBC);
            memcpy(DP(void, MQ_W(s, 0x94)), DP(void, buf + MQ_W(s, 0xB8)), n);
            DCStoreRange(DP(void, MQ_W(s, 0x94)), n);
        } else {
            n = MQ_W(s, 0xA0);
            memcpy(DP(void, MQ_W(s, 0x90)), DP(void, buf + MQ_W(s, 0x9C)), n);
            DCStoreRange(DP(void, MQ_W(s, 0x90)), n);
        }
        fn_80090514();
        fn_8009067C();
        save_data_process_if_found(s);
        fn_800907E0(0x01000000);
        fn_8008EEB0(s);
        MQ_W(s, 0x4) = 0x17;
        break;
    }
    }
}

/* estado 8: elegir el fichero extra (cursor que no da la vuelta, de 0 a +0xB4 - 1, desde +0xB7). Con A: lo recuerda (+0xB6/+0xB7) y pasa al
 * paso 8 (con la bandera 0x10000: escribir) o al 4 (leer: error 7 si está sin mirar, 8 si está mal; si no, 9). B: 0x17 con la bandera 0x80, si
 * no 1. Paso 8: prepara la cabecera (fn_80089374; si falla, error 0xB); paso 9: a crear (0x11) si está sin mirar, si no a sobrescribir (0x12) */
void fn_8008B9F4(void* op) {
    u8* s = (u8*)op;

    if (fn_8008EC20(s[0x43]) != 0) {
        MQ_W(s, 0x4) = 0x15;
        fn_8009045C(1);
        return;
    }
    switch (MQ_H(s, 0xC)) {
    case 0: {
        u8 v = s[0xB7];

        s[0x16] = v;
        s[0x15] = v;
        s[0x14] = v;
        s[0x17] = s[0xB4] - 1;
        MQ_H(s, 0x18) = 0xA;
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
    }
        /* fallthrough */
    case 1:
        if (MQ_H(s, 0x18) != 0) {
            MQ_H(s, 0x18) = MQ_H(s, 0x18) - 1;
            return;
        }
        switch (fn_8008F9A4(s, 0x100, 0x200)) {
        case 0xA: {
            u8 v = s[0x14];

            s[0x15] = v;
            s[0x16] = v;
            s[0xB7] = s[0x14];
            s[0xB6] = s[0x14];
            MQ_H(s, 0xC) = fn_800907BC(0x10000) != 0 ? 8 : 4;
            break;
        }
        case -0xA:
            MQ_W(s, 0x4) = fn_800907BC(0x80) != 0 ? 0x17 : 1;
            break;
        }
        break;
    case 4: {
        u8 b = MQ_AB(MQ_W(s, 0xC0) + (u32)(s32)(s8)s[0x14]);

        if (b & 0x80) {
            MQ_W(s, 0x4) = 0x15;
            fn_8009045C(7);
        } else if (b & 0x20) {
            MQ_W(s, 0x4) = 0x15;
            fn_8009045C(8);
        } else {
            MQ_W(s, 0x4) = 9;
        }
        break;
    }
    case 8:
        if (fn_80089374(s) != 0) {
            MQ_W(s, 0x4) = 0x15;
            fn_8009045C(0xB);
            break;
        }
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
        /* fallthrough */
    case 9:
        MQ_W(s, 0x4) = (MQ_AB(MQ_W(s, 0xC0) + (u32)(s32)(s8)s[0x14]) & 0x80) ? 0x11 : 0x12;
        break;
    }
}

/* estado 7: ¿guardar / cargar? (sin pregunta con las banderas 0x10880 juntas: paso 8). Con A en «sí»: paso 8 con la bandera 0x10000 (guardar)
 * o 4 (cargar: error 8 si la lectura salió mal, si no 9). «No» o B: 0x14 / 0x17 / 1. Paso 8: prepara la cabecera (si falla, 0xB); paso 9:
 * sobrescribir (0x12) si se leyó la partida (+0x44 bit 0), si no crearla (0x11) */
void fn_8008BC04(void* op) {
    u8* s = (u8*)op;

    if (fn_8008EC20(s[0x43]) != 0) {
        MQ_W(s, 0x4) = 0x15;
        fn_8009045C(1);
        return;
    }
    switch (MQ_H(s, 0xC)) {
    case 0:
        if (fn_800907BC(0x10880) == 0x10880) {
            MQ_H(s, 0xC) = 8;
            break;
        }
        s[0x14] = 1;
        s[0x17] = 1;
        MQ_H(s, 0x18) = 0x14;
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
        /* fallthrough */
    case 1:
        if (MQ_H(s, 0x18) != 0) {
            MQ_H(s, 0x18) = MQ_H(s, 0x18) - 1;
            return;
        }
        switch (MsgMoveCursor(s, 0x100, 0x200)) {
        case 0xA:
            if ((s8)s[0x14] == 0) {
                MQ_H(s, 0xC) = fn_800907BC(0x10000) != 0 ? 8 : 4;
                break;
            }
            /* fallthrough */
        case -0xA:
            if (fn_800907BC(0x20000) != 0) {
                MQ_W(s, 0x4) = 0x14;
            } else if (fn_800907BC(0x80) != 0) {
                MQ_W(s, 0x4) = 0x17;
            } else {
                MQ_W(s, 0x4) = 1;
            }
            break;
        }
        break;
    case 4:
        if (s[0x44] & 0x20) {
            MQ_W(s, 0x4) = 0x15;
            fn_8009045C(8);
        } else {
            MQ_W(s, 0x4) = 9;
        }
        break;
    case 8:
        if (fn_80089374(s) != 0) {
            MQ_W(s, 0x4) = 0x15;
            fn_8009045C(0xB);
            break;
        }
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
        /* fallthrough */
    case 9:
        MQ_W(s, 0x4) = (s[0x44] & 1) ? 0x12 : 0x11;
        break;
    }
}

/* estado 6: bloques y ficheros libres (memory_card_free_blocks en +0x5C/+0x64 del canal; error 9). Hay sitio para la partida y un extra (más
 * de 1 fichero libre), para la partida o para un extra (1 fichero libre). Sin la bandera 1: lectura mala → 8; con extra: sitio para los dos →
 * 0x17, extra sin mirar → 0x13, sitio para el extra → 0x17, si no 0xE (con extra en curso) u 0x11; sin extra: sitio → 0x17, sin mirar → 0xF, si
 * no 0x17. Con la bandera 1 y extra: sitio para el extra → 0x17, si no 0xE / 0x11; sin extra, el estado no cambia */
void fn_8008BE00(void* op) {
    u8* s = (u8*)op;
    u8* c;
    s32 b, both, save, extra;
    u32 nb, nd;

    MQ_W(s, 0x10) = MQ_W(s, 0x10) | 2;
    if (fn_8008EC20(s[0x43]) != 0) {
        MQ_W(s, 0x4) = 0x15;
        fn_8009045C(1);
        return;
    }
    c = s + s[0x43] * 4;
    if (memory_card_free_blocks(s[0x43], (s32*)(c + 0x5C), (s32*)(c + 0x64)) != 0) {
        MQ_W(s, 0x4) = 0x15;
        fn_8009045C(9);
        return;
    }
    nb = MQ_UH(s, 0xB0);
    nd = MQ_UH(s, 0xD0);
    c = s + s[0x43] * 4;
    b = (s32)MQ_W(c, 0x5C);
    both = (b >= (s32)((nb + nd) << 13) && (s32)MQ_W(c, 0x64) > 1) ? 1 : 0;
    save = (b >= (s32)(nb << 13) && (s32)MQ_W(c, 0x64) != 0) ? 1 : 0;
    extra = (b >= (s32)(nd << 13) && (s32)MQ_W(c, 0x64) != 0) ? 1 : 0;
    if (fn_800907BC(1) == 0) {
        u8 st = s[0x44];

        if (st & 0x20) {
            MQ_W(s, 0x4) = 0x15;
            fn_8009045C(8);
        } else if (s[0xB4] != 0) {
            if (both != 0) {
                MQ_W(s, 0x4) = 0x17;
            } else if (st & 0x80) {
                MQ_W(s, 0x4) = 0x15;
                fn_8009045C(0x13);
            } else if (extra != 0) {
                MQ_W(s, 0x4) = 0x17;
            } else {
                MQ_W(s, 0x4) = 0x15;
                fn_8009045C(s[0xB5] != 0 ? 0xE : 0x11);
            }
        } else if (save != 0) {
            MQ_W(s, 0x4) = 0x17;
        } else if (st & 0x80) {
            MQ_W(s, 0x4) = 0x15;
            fn_8009045C(0xF);
        } else {
            MQ_W(s, 0x4) = 0x17;
        }
    } else if (s[0xB4] != 0) {
        if (extra != 0) {
            MQ_W(s, 0x4) = 0x17;
        } else {
            MQ_W(s, 0x4) = 0x15;
            fn_8009045C(s[0xB5] != 0 ? 0xE : 0x11);
        }
    }
}

/* estado 5: la serie (fn_8008D504 en +0x70 del canal; error 9) y, con la bandera 0x4000000, solo la bonificación de GNT3 (fn_8008EF94) y
 * cerrar; si no, buscar y leer la partida (fn_8008F070); otra tarjeta (fn_8008EF08) → bandera 0x80000 y 7; si no, quita 0x80000 y, con la
 * bandera 0x20, aplica la partida, bandera 0x8000000 y 6; con extra 8, si no 7. Si la tarjeta desaparece, error 1 */
void fn_8008C064(void* op) {
    u8* s = (u8*)op;

    MQ_W(s, 0x10) = MQ_W(s, 0x10) | 2;
    if (fn_8008EC20(s[0x43]) != 0) {
        MQ_W(s, 0x4) = 0x15;
        fn_8009045C(1);
        return;
    }
    if (fn_8008D504(s[0x43], (u64*)(s + s[0x43] * 8 + 0x70)) != 0) {
        MQ_W(s, 0x4) = 0x15;
        fn_8009045C(9);
        return;
    }
    if (fn_800907BC(0x04000000) != 0) {
        if (fn_8008EF94(s) != 0) {
            MQ_W(s, 0x4) = 0x15;
            fn_8009045C(1);
            return;
        }
        MQ_W(s, 0x4) = 0x17;
        return;
    }
    if (fn_8008F070(s) != 0) {
        MQ_W(s, 0x4) = 0x15;
        fn_8009045C(1);
        return;
    }
    if (fn_8008EF08(s) != 0) {
        fn_800907E0(0x80000);
        MQ_W(s, 0x4) = 7;
        return;
    }
    fn_800907CC(0xFFF7FFFFu);
    if (fn_800907BC(0x20) != 0) {
        save_data_process_if_found(s);
        MQ_W(s, 0x4) = 6;
        fn_800907E0(0x08000000);
        return;
    }
    MQ_W(s, 0x4) = s[0xB4] != 0 ? 8 : 7;
}

/* estado 4: montar (fn_8008D2D0). Bien: bandera 8 (desmontar al acabar) y 5. Mal: error según el resultado (0xC ENCODING/otra: 2 con las
 * banderas 0x300, 3 si la tarjeta está rota (bit 0x10 del canal), si no 4; 4 → 5, 5 → 6, 6 → 2, lo demás 9) y, sin la bandera de dibujo 4,
 * las preguntas: 3 → 0xD, 4 → 0xE, 5 → 0x13 (cursor a 0) */
void fn_8008C1CC(void* op) {
    u8* s = (u8*)op;
    s32 r;

    MQ_W(s, 0x10) = MQ_W(s, 0x10) | 2;
    if (fn_8008EC20(s[0x43]) != 0) {
        MQ_W(s, 0x4) = 0x15;
        fn_8009045C(1);
        return;
    }
    r = fn_8008D2D0(s[0x43]);
    MQ_W(s, 0x48) = (u32)r;
    if (r == 0) {
        fn_80090638();
        MQ_W(s, 0x4) = 5;
        return;
    }
    MQ_W(s, 0x4) = 0x15;
    switch ((s32)MQ_W(s, 0x48)) {
    case 0xC:
        if (fn_800907BC(0x300) != 0) {
            fn_8009045C(2);
        } else if (fn_8008EBD4(s[0x43]) != 0) {
            fn_8009045C(3);
        } else {
            fn_8009045C(4);
        }
        break;
    case 4:
        fn_8009045C(5);
        break;
    case 5:
        fn_8009045C(6);
        break;
    case 6:
        fn_8009045C(2);
        break;
    default:
        fn_8009045C(9);
        break;
    }
    if (MQ_W(s, 0x10) & 4) return;
    switch (s[0x46]) {
    case 3:
        MQ_W(s, 0x4) = 0xD;
        s[0x14] = 0;
        break;
    case 4:
        MQ_W(s, 0x4) = 0xE;
        s[0x14] = 0;
        break;
    case 5:
        MQ_W(s, 0x4) = 0x13;
        s[0x14] = 0;
        break;
    }
}

/* estado 3: ¿qué ranura? (sin la bandera 0x80 y sin la 0x20). Sondea las dos (+0x42: bit 0 sin tarjeta en A, bit 4 sin tarjeta en B); si
 * cambian, quita 0x300, recoloca el cursor (2 sin ninguna, 0 si hay en A, si no 1) y repite la espera. Con A en una ranura (0 o 1): ese canal y
 * montar (4); con A en la tercera opción (sin tarjetas) o B: cerrar (0x17) */
void fn_8008C358(void* op) {
    u8* s = (u8*)op;
    u8 old;
    u8 m;

    MQ_W(s, 0x10) = MQ_W(s, 0x10) | 2;
    if (MQ_H(s, 0xC) == 0) {
        MQ_H(s, 0x18) = 0x1E;
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
    }
    m = (u8)CARDProbeAndSet(0);
    m = (u8)(m | (CARDProbeAndSet(1) << 4));
    old = s[0x42];
    if (old != m) {
        fn_800907CC(0xFFFFFCFFu);
        s[0x42] = m;
        if (s[0x42] == 0x11) {
            s[0x14] = 2;
        } else if ((s[0x42] & 1) == 0) {
            s[0x14] = 0;
        } else {
            s[0x14] = 1;
        }
        MQ_H(s, 0xC) = 0;
    } else if ((s8)s[0x14] == -1) {
        if (old == 0x11) {
            s[0x14] = 2;
        } else if ((old & 1) == 0) {
            s[0x14] = 0;
        } else {
            s[0x14] = 1;
        }
    }
    s[0x17] = s[0x42] == 0x11 ? 0 : 2;
    if (MQ_H(s, 0x18) != 0) {
        MQ_H(s, 0x18) = MQ_H(s, 0x18) - 1;
        return;
    }
    switch (fn_8008F814(s, 0x100, 0x200)) {
    case 0xA:
        if (s[0x14] != 2) {
            s[0x43] = s[0x14];
            MQ_W(s, 0x4) = 4;
            break;
        }
        /* fallthrough */
    case -0xA:
        MQ_W(s, 0x4) = 0x17;
        break;
    }
}

/* estado 2: sondeo inicial. Con la bandera 0x20 (los dos canales): 0x1E frames de sondeo por canal (se acaban antes si hay tarjeta),
 * +0x58/+0x5A = 1 sin tarjeta o -1 con ella (el canal 1 solo sin la bandera 0x80, que salta su espera) y montar (4). Sin la bandera 0x20: con
 * la bandera 0x80, el canal 0 durante 0x1E frames o hasta que haya tarjeta y montar; sin ella, elegir ranura (3) */
void fn_8008C4FC(void* op) {
    u8* s = (u8*)op;

    MQ_W(s, 0x10) = MQ_W(s, 0x10) | 2;
    if (fn_800907BC(0x20) != 0) {
        switch (MQ_H(s, 0xC)) {
        case 0:
            MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
            MQ_H(s, 0x18) = 0x1E;
            s[0x44] = s[0x44] & ~0x20;
            /* fallthrough */
        case 1:
            if (CARDProbeAndSet(0) == 0) MQ_H(s, 0x18) = 0;
            if (MQ_H(s, 0x18) != 0) {
                MQ_H(s, 0x18) = MQ_H(s, 0x18) - 1;
                return;
            }
            MQ_H(s, 0x58) = fn_8008EC20(0) != 0 ? 1 : -1;
            MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
            /* fallthrough */
        case 2:
            MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
            if (fn_800907BC(0x80) == 0) {
                MQ_H(s, 0x18) = 0x1E;
            } else {
                MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
            }
            /* fallthrough */
        case 3:
            if (CARDProbeAndSet(1) == 0) MQ_H(s, 0x18) = 0;
            if (MQ_H(s, 0x18) != 0) {
                MQ_H(s, 0x18) = MQ_H(s, 0x18) - 1;
                return;
            }
            MQ_H(s, 0x5A) = fn_8008EC20(1) != 0 ? 1 : -1;
            MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
            /* fallthrough */
        case 4:
            MQ_W(s, 0x4) = 4;
            break;
        }
        return;
    }
    if (fn_800907BC(0x80) == 0) {
        MQ_W(s, 0x4) = 3;
        return;
    }
    if (MQ_H(s, 0xC) == 0) {
        s[0x43] = 0;
        MQ_H(s, 0x18) = 0x1E;
        MQ_H(s, 0xC) = MQ_H(s, 0xC) + 1;
    }
    MQ_H(s, 0x18) = MQ_H(s, 0x18) - 1;
    if (MQ_H(s, 0x18) <= 0 || CARDProbeAndSet(s[0x43]) == 0) MQ_W(s, 0x4) = 4;
}

/* estado 1: empezar. Con la bandera 0x20, el canal 0; si no, bandera 0x2000. Paso y contador a 0, cursor a -1 y quita 0x200 (si estaba) o
 * 0x300; pasa a 2 */
void fn_8008C6FC(void* op) {
    u8* s = (u8*)op;

    if (fn_800907BC(0x20) != 0) {
        s[0x43] = 0;
    } else {
        fn_800907E0(0x2000);
    }
    MQ_H(s, 0xC) = 0;
    MQ_H(s, 0xE) = 0;
    s[0x14] = 0xFF;
    if (fn_800907BC(0x200) != 0) {
        fn_800907CC(0xFFFFFDFFu);
    } else {
        fn_800907CC(0xFFFFFCFFu);
    }
    MQ_W(s, 0x4) = 2;
}

/* estado 0: CARDInit y el estado de los canales (fn_8008ED54(1)) y a 1. Con la bandera 0x20 lo hace una sola vez (bandera 0x40): la segunda,
 * hecho (0x18) */
void fn_8008C788(void* op) {
    u8* s = (u8*)op;

    if (fn_800907BC(0x20) != 0) {
        if (fn_800907BC(0x40) != 0) {
            MQ_W(s, 0x4) = 0x18;
            return;
        }
        fn_800907E0(0x40);
    }
    fn_8008ED54(1);
    MQ_W(s, 0x4) = 1;
}
#undef MQ_W
#undef MQ_H
#undef MQ_UH
#undef MQ_A32
#undef MQ_AB
/* ==== fin T8.6 (A) ==== */
#endif
