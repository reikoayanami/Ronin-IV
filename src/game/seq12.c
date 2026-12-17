/* RKO (27/09/26 13:24) — RKO (27/09/26 13:24) — T5.30: trozo de seq.c (0x800B1590-0x800BA19C, G4NJDA): grupos 0x2B-0x21 de la VM (0x24 = acciones del personaje en combate). SG4JDA engancha el grupo 0x24 (C2 «Turn off grab break while DEF or SDEF is active») → MatchingFor(G4NJDA). En el DOL, su asm original; en el port, C por frontera de los grupos 0x21 y 0x24. */
/* RKO (30/09/26 16:17) — T5.44: C del port de los grupos 0x2C-0x30 (vacíos: sin subopcodes), 0x22 (cámara de combate) y 0x23 (escenario) completos (el 0x2A, en T5.43). */
#include "game/seq.h"

EXTERN_C_BEGIN
seqw* seq_opcode_group_21(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_24(_SEQ_T* seq, SREG_T* r, seqw* pc);
EXTERN_C_END

#if defined(__MWERKS__)
void EFT_MdlSetSeqTsk();
void EFT_SeqTskSet();
void EFT_SeqTskSetMem();
void Set__9nlVector3Ffff();
void HSD_CObjClearFlags();
void HSD_CObjGetCurrent();
void HSD_CObjGetFlags();
void HSD_CObjSetFlags();
void HSD_CObjSetScissorx4();
void HSD_JObjClearFlagsAll();
void HSD_JObjSetFlagsAll();
void HSD_Rand();
void MATH_800127f4_();
void MATH_vec_zx_atan2();
void PSMTXMultVec();
void PSVECDistance();
void SLIB_M_Free__FUlPv();
void TskSendMsg();
void TskSendMsgCnt();
void animation_parse();
void chakra_meter_add();
void check_new_action();
void correct_forward_movement_towards_opponent();
void create_hitbox();
void dJointSetCharacterNoMotionDirection();
void damage_multiplier();
void fn_80016B4C();
void fn_80017610();
void fn_80017664();
void fn_8001ADA4();
void fn_8001B05C();
void fn_8001D624();
void fn_8001D71C();
void fn_8001D7C8();
void fn_8001D8E4();
void fn_8001DE8C();
void fn_8001E990();
void fn_8001EA8C();
void fn_8001EC94();
void fn_8001FC74();
void fn_80020010();
void fn_800200F4();
void fn_8002774C();
void fn_80029964();
void fn_800299D8();
void fn_800299DC();
void fn_8002C6E0();
void fn_80034860();
void fn_8003CD00();
void fn_8003CE10();
void fn_8003D2D4();
void fn_8003D744();
void fn_8003E1B8();
void fn_8003F4D4();
void fn_8003F54C();
void fn_80041790();
void fn_8004189C();
void fn_80041FC0();
void fn_80041FF8();
void fn_800575A8();
void fn_800575C8();
void fn_800575E8();
void fn_80057634();
void fn_80057644();
void fn_80057734();
void fn_80057844();
void fn_80057854();
void fn_80057864();
void fn_80057874();
void fn_80057A0C();
void fn_80058F0C();
void fn_80058F14();
void fn_800590BC();
void fn_80060A80();
void fn_80060AA0();
void fn_80060ABC();
void fn_80060B8C();
void fn_80060D04();
void fn_800611B4();
void fn_800612AC();
void fn_80061510();
void fn_80061764();
void fn_80061870();
void fn_8006196C();
void fn_800619CC();
void fn_80061A10();
void fn_80061E08();
void fn_80061FF4();
void fn_80062050();
void fn_80062090();
void fn_80062440();
void fn_80062478();
void fn_800624B0();
void fn_800627C8();
void fn_80062928();
void fn_80063F08();
void fn_80064BD8();
void fn_80064C0C();
void fn_800654B4();
void fn_800655C4();
void fn_8006593C();
void fn_80065CA4();
void fn_8006B5AC();
void fn_8006BE8C();
void fn_8006C0E8();
void fn_8006C8FC();
void fn_8006D568();
void fn_800710B0();
void fn_8007A81C();
void fn_8007DA6C();
void fn_8007DE48();
void fn_8007DEE4();
void fn_8007E478();
void fn_8007ECD8();
void fn_8007EF7C();
void fn_8007F378();
void fn_8007F608();
void fn_8007F648();
void fn_8007F6E0();
void fn_8007FC60();
void fn_8007FCA8();
void fn_80082674();
void fn_800827DC();
void fn_800828E8();
void fn_800829F0();
void fn_80082AE0();
void fn_80082B7C();
void fn_80082C18();
void fn_80082CB4();
void fn_80082D78();
void fn_80082EDC();
void fn_80082F50();
void fn_80083034();
void fn_800830A4();
void fn_80083114();
void fn_80083224();
void fn_800832BC();
void fn_8008332C();
void fn_8008339C();
void fn_800834A8();
void fn_80083570();
void fn_80083664();
void fn_800836FC();
void fn_800842DC();
void fn_800842F8();
void fn_80084358();
void fn_800849C0();
void fn_800849CC();
void fn_800849F4();
void fn_80084A7C();
void fn_80084AB0();
void fn_80084B8C();
void fn_80084BB4();
void fn_80084BE4();
void fn_80084C0C();
void fn_80084C34();
void fn_80084C5C();
void fn_80084C84();
void fn_80084FD4();
void fn_80085010();
void fn_800869A0();
void fn_80086ABC();
void fn_8009D1CC();
void fn_800A0370();
void fn_800A0434();
void fn_800A0498();
void fn_800B0310();
void fn_800E5BC4();
void fn_800E5D74();
void fn_800E5F98();
void fn_800E6168();
void fn_800E6198();
void fn_800E9518();
void fn_800F87B8();
void fn_800F8CD4();
void fn_8010F870();
void fn_8010FDEC();
void fn_80156BFC();
void fn_801D7D88();
void fn_801D8520();
void fn_801D8E70();
void getFunctionCurve();
void get_disable_water();
void init_tpl();
void init_tpl2();
extern u8 jumptable_8020EC10[];
extern u8 jumptable_8020EC90[];
extern u8 jumptable_8020ECB0[];
extern u8 jumptable_8020ECD0[];
extern u8 jumptable_8020ED4C[];
extern u8 jumptable_8020EDB4[];
extern u8 jumptable_8020EE30[];
extern u8 jumptable_8020EE68[];
extern u8 jumptable_8020EFD0[];
extern u8 jumptable_8020F00C[];
extern u8 jumptable_8020F044[];
extern u8 jumptable_8020F074[];
extern u8 jumptable_8020F090[];
extern u8 jumptable_8020F0B8[];
extern u8 jumptable_8020F0D8[];
extern u8 jumptable_8020F0F4[];
extern u8 jumptable_8020F13C[];
extern u8 jumptable_8020F178[];
extern u8 jumptable_8020F1EC[];
extern u8 jumptable_8020F260[];
extern u8 jumptable_8020F2B0[];
extern u8 jumptable_8020F358[];
extern u8 lbl_80212BB0[];
extern u8 lbl_80222BA8[];
extern u8 lbl_8022342C[];
extern u8 lbl_802261D8[];
extern u8 lbl_80228F28[];
extern u8 lbl_802402F0[];
extern u8 lbl_80240310[];
extern u8 lbl_8027703C[4];
extern u8 lbl_802771E8[4];
extern u8 lbl_802771EC[4];
extern u8 lbl_802771F0[8];
extern u8 lbl_802771F8[2];
extern u8 lbl_802771FA[2];
extern u8 lbl_802771FC[4];
extern u8 lbl_80277200[4];
extern u8 lbl_80277204[8];
extern u8 lbl_8027720C[1];
extern u8 lbl_8027720D[1];
extern u8 lbl_80277210[4];
extern u8 lbl_80277214[4];
extern u8 lbl_80277218[4];
extern u8 lbl_8027721C[4];
extern u8 lbl_80277220[8];
extern u8 lbl_80277228[8];
extern u8 lbl_80277AC1[1];
extern const gf32 lbl_802797A0;
extern const gf32 lbl_802797A4;
extern const gf64 lbl_802797A8;
extern const gf32 lbl_802797B0;
extern const gf32 lbl_802797B4;
extern const gf32 lbl_802797B8;
extern const gf32 lbl_802797BC;
extern const gf64 lbl_802797C0;
extern const gf32 lbl_802797C8;
extern const gf64 lbl_802797D0;
extern const gf32 lbl_802797D8;
extern const gf64 lbl_802797E0;
extern const gf64 lbl_802797E8;
extern const gf32 lbl_802797F0;
extern const gf64 lbl_802797F8;
extern const gf64 lbl_80279800;
extern const gf64 lbl_80279808;
extern const gf32 lbl_80279810;
extern const gf64 lbl_80279818;
extern const gf32 lbl_80279820;
extern const gf32 lbl_80279824;
extern const gf32 lbl_80279828;
extern const gf32 lbl_8027982C;
extern const gf64 lbl_80279830;
extern const gf64 lbl_80279838;
extern const gf32 lbl_80279840;
extern const gf32 lbl_80279844;
extern const gf32 lbl_80279848;
extern const gf32 lbl_8027984C;
extern const gf32 lbl_80279850;
extern const gf32 lbl_80279854;
extern const gf32 lbl_80279858;
extern const gf32 lbl_8027985C;
extern const gf32 lbl_80279860;
extern const gf64 lbl_80279868;
extern const gf32 lbl_80279870;
extern const gf32 lbl_80279874;
extern const gf32 lbl_80279878;
extern const gf32 lbl_8027987C;
extern const gf32 lbl_80279880;
void load_texture();
void memcpy();
void memset();
void modify_attack_power();
void movement_set_chr();
void play_hiki_or_hiki2_sound();
void psInitDataBank();
void psKillAllGenerator();
void psKillAllParticle();
void psSetBillboardCamera();
void rev2_knockback_modify();
void set_DAT_80277100_to_0();
void set_DAT_80277148();
void set_alpha();
void set_ang_dir();
void set_attack_power();
void set_hitbox_timer();
void set_knockback_function_curve();
void set_knockback_function_curve_2();
void set_pow_dmg_grd();
void set_rev();
void set_rev2();
void set_rgb();
void set_rgba();
void set_tex_stretch();
void set_text_color();
void set_text_p();
void set_text_position();
void set_text_position_2();
void set_text_properties();
void set_text_size();
void set_timer_decrement();
void sound_effect_randomize();
void sound_id_land();
void sound_id_run();
void sound_id_walk();
void sound_queue_add();
void transform_chr_model();
void unused_switch();
void seq_opcode_group_2B();
void seq_opcode_group_2A();
void seq_opcode_group_29();
void seq_opcode_group_30();
void seq_opcode_group_2F();
void seq_opcode_group_2E();
void seq_opcode_group_2D();
void seq_opcode_group_2C();
void seq_opcode_group_34();
void seq_opcode_group_33();
void seq_opcode_group_32();
void seq_opcode_group_31();
void seq_opcode_group_25();
void fn_800B7D1C();
void fn_800B7D74();
void fn_800B7D80();
void seq_opcode_group_23();
void seq_opcode_group_22();

asm void seq_opcode_group_2B() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmpwi r0, 0x2
    beq lbl_800B168C
    bge lbl_800B15D0
    cmpwi r0, 0x0
    beq lbl_800B15E0
    bge lbl_800B1650
    b lbl_800B1734
lbl_800B15D0:
    cmpwi r0, 0x4
    beq lbl_800B16D0
    bge lbl_800B1734
    b lbl_800B16C0
lbl_800B15E0:
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    ori r4, r0, 0x4
    bl LoadObj
    cmplwi r3, 0x0
    beq lbl_800B1610
    lwz r0, 0x34(r3)
    b lbl_800B1614
lbl_800B1610:
    li r0, 0x0
lbl_800B1614:
    stw r0, 0x4c(r30)
    stw r0, 0x54(r30)
lbl_800B161C:
    lwz r3, 0x0(r31)
    clrrwi. r0, r3, 24
    beq lbl_800B1648
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_800B1648
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_800B1648
    clrlwi. r0, r3, 24
    beq lbl_800B1648
    addi r31, r31, 0x4
    b lbl_800B161C
lbl_800B1648:
    addi r31, r31, 0x4
    b lbl_800B1734
lbl_800B1650:
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0x8(r1)
    mr r31, r3
    lwz r4, 0xc(r1)
    li r7, 0x0
    lwz r6, 0x0(r5)
    lwz r3, 0x0(r4)
    lwz r4, 0x0(r6)
    lwz r5, 0x4(r6)
    lwz r6, 0x8(r6)
    bl psInitDataBank
    b lbl_800B1734
lbl_800B168C:
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    li r7, 0x0
    lwz r6, 0x0(r4)
    lwz r4, 0x0(r6)
    lwz r5, 0x4(r6)
    lhz r3, 0x2(r4)
    lwz r6, 0x8(r6)
    bl psInitDataBank
    b lbl_800B1734
lbl_800B16C0:
    bl psKillAllGenerator
    bl psKillAllParticle
    addi r31, r31, 0x4
    b lbl_800B1734
lbl_800B16D0:
    lwz r0, 0x4(r31)
    cmplwi r0, 0x0
    beq lbl_800B1728
    lis r3, lbl_80222BA8@ha
    li r4, 0x8c
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    mr r30, r3
    bl HSD_CObjGetCurrent
    mr r4, r3
    mr r3, r30
    li r5, 0x8c
    bl memcpy
    mr r3, r30
    li r4, 0x0
    li r5, 0x8
    bl memset
    li r0, 0x0
    mr r3, r30
    stw r0, 0x84(r30)
    bl psSetBillboardCamera
    b lbl_800B1730
lbl_800B1728:
    li r3, 0x0
    bl psSetBillboardCamera
lbl_800B1730:
    addi r31, r31, 0x8
lbl_800B1734:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void seq_opcode_group_2A() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r27, 0x1c(r1)
    mr r30, r5
    mr r29, r3
    mr r31, r4
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x1f
    bgt lbl_800B2134
    lis r5, jumptable_8020EC10@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020EC10@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r6, 0x10(r1)
    mr r4, r3
    lwz r0, 0x0(r3)
    addi r8, r4, 0x4
    lwz r7, 0xc(r1)
    mr r3, r29
    lwz r6, 0x0(r6)
    srwi r4, r0, 16
    lwz r7, 0x0(r7)
    clrlwi r5, r0, 16
    bl fn_800E9518
    mr r30, r3
    b lbl_800B2134
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    mr r7, r3
    lis r3, lbl_80212BB0@ha
    lwz r6, 0x0(r7)
    addi r4, r3, lbl_80212BB0@l
    lwz r5, 0xc(r1)
    mr r3, r29
    rlwinm r0, r6, 18, 14, 29
    lwz r8, 0x10(r1)
    lwzx r12, r4, r0
    clrlwi r6, r6, 16
    addi r7, r7, 0x4
    lwz r4, 0x0(r8)
    lwz r5, 0x0(r5)
    mtctr r12
    bctrl
    mr r30, r3
    b lbl_800B2134
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    mr r6, r3
    mr r3, r29
    mr r4, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x14(r29)
    mr r29, r3
    lwz r3, 0x10(r1)
    lwz r6, 0xc(r1)
    lwz r7, 0x8(r1)
    lwz r5, 0x5c(r4)
    lwz r0, 0x0(r29)
    lwz r3, 0x0(r3)
    lwz r4, 0x0(r6)
    add r6, r5, r0
    lwz r5, 0x0(r7)
    bl fn_80156BFC
    addi r30, r29, 0x4
    b lbl_800B2134
    bl fn_800E5D74
    addi r30, r30, 0x4
    b lbl_800B2134
    bl fn_800E6198
    addi r30, r30, 0x4
    b lbl_800B2134
    bl fn_800E6168
    addi r30, r30, 0x4
    b lbl_800B2134
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r5, 0x10(r1)
    lwz r0, 0x0(r4)
    lwz r4, 0x0(r5)
    ori r5, r0, 0x1
    bl fn_8006C0E8
    lwz r3, 0x5c(r31)
    addi r0, r3, 0x4
    stw r0, 0x5c(r31)
    b lbl_800B2134
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    cmpwi r0, 0x0
    bge lbl_800B1914
    li r30, 0x1
    b lbl_800B1918
lbl_800B1914:
    mr r30, r0
lbl_800B1918:
    lis r29, 0x1
lbl_800B191C:
    lwz r3, 0x10(r1)
    mr r4, r30
    lwz r3, 0x0(r3)
    bl fn_8006BE8C
    cmplwi r3, 0x0
    beq lbl_800B19DC
    lwz r3, 0x10(r1)
    mr r4, r30
    lwz r3, 0x0(r3)
    bl fn_8006BE8C
    mr r28, r3
    lwz r0, 0x0(r31)
    lwz r6, 0x0(r28)
    addi r3, r29, -0x8000
    li r4, 0x1e
    li r5, 0x0
    or r0, r6, r0
    stw r0, 0x0(r28)
    lwz r6, 0x0(r28)
    lwz r0, 0x4(r31)
    andc r0, r6, r0
    stw r0, 0x0(r28)
    bl fn_801D7D88
    stw r3, 0x30(r28)
    lwz r3, 0x30(r28)
    lbz r4, lbl_80277AC1(r13)
    lwz r5, 0x34(r28)
    bl fn_801D8E70
    lwz r3, 0x30(r28)
    mr r4, r28
    bl fn_80064BD8
    lwz r0, 0x8(r31)
    cmplwi r0, 0x0
    beq lbl_800B19BC
    lwz r0, 0x0(r28)
    oris r0, r0, 0x4
    stw r0, 0x0(r28)
    lwz r3, 0x30(r28)
    bl fn_800A0434
    b lbl_800B19C4
lbl_800B19BC:
    lwz r3, 0x30(r28)
    bl fn_800A0498
lbl_800B19C4:
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    cmpwi r0, 0x0
    bge lbl_800B19DC
    addi r30, r30, 0x1
    b lbl_800B191C
lbl_800B19DC:
    addi r30, r31, 0xc
    b lbl_800B2134
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r0, 0x0(r4)
    cmpwi r0, 0x0
    bge lbl_800B1A10
    li r31, 0x1
    b lbl_800B1A14
lbl_800B1A10:
    mr r31, r0
lbl_800B1A14:
    lis r29, 0x1
lbl_800B1A18:
    lwz r3, 0x10(r1)
    mr r4, r31
    lwz r3, 0x0(r3)
    bl fn_8006BE8C
    mr. r28, r3
    beq lbl_800B1AD4
    lwz r6, 0x0(r28)
    addi r3, r29, -0x8000
    lwz r0, 0x0(r30)
    li r4, 0x1e
    li r5, 0x0
    or r0, r6, r0
    stw r0, 0x0(r28)
    lwz r6, 0x0(r28)
    lwz r0, 0x4(r30)
    andc r0, r6, r0
    stw r0, 0x0(r28)
    bl fn_801D7D88
    stw r3, 0x30(r28)
    lwz r3, 0x30(r28)
    lbz r4, lbl_80277AC1(r13)
    lwz r5, 0x34(r28)
    bl fn_801D8E70
    lwz r3, 0x30(r28)
    mr r4, r28
    bl fn_80064BD8
    lwz r4, 0x8(r30)
    mr r3, r28
    lwz r5, 0xc(r30)
    bl fn_80063F08
    lwz r0, 0x10(r30)
    cmplwi r0, 0x0
    beq lbl_800B1AB4
    lwz r0, 0x0(r28)
    oris r0, r0, 0x4
    stw r0, 0x0(r28)
    lwz r3, 0x30(r28)
    bl fn_800A0434
    b lbl_800B1ABC
lbl_800B1AB4:
    lwz r3, 0x30(r28)
    bl fn_800A0498
lbl_800B1ABC:
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    cmpwi r0, 0x0
    bge lbl_800B1AD4
    addi r31, r31, 0x1
    b lbl_800B1A18
lbl_800B1AD4:
    addi r30, r30, 0x14
    b lbl_800B2134
    bl fn_800E5F98
    addi r30, r30, 0x4
    b lbl_800B2134
    bl fn_800E5BC4
    addi r30, r30, 0x4
    b lbl_800B2134
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x14(r29)
    mr r29, r3
    lwz r3, 0x10(r1)
    lwz r4, 0x5c(r4)
    lwz r0, 0x0(r29)
    lwz r3, 0x0(r3)
    lwz r5, 0x4(r29)
    add r4, r4, r0
    lwz r6, 0x8(r29)
    lwz r7, 0xc(r29)
    bl EFT_SeqTskSet
    stw r3, 0x4c(r31)
    addi r30, r29, 0x10
    stw r3, 0x54(r31)
    b lbl_800B2134
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r5, 0x10(r1)
    lis r4, fn_80064C0C@ha
    mr r30, r3
    li r27, 0x0
    lwz r28, 0x0(r5)
    addi r29, r4, fn_80064C0C@l
    mr r31, r28
    b lbl_800B1B94
lbl_800B1B68:
    lwz r5, 0x34(r31)
    mr r4, r29
    lwz r3, 0x0(r30)
    lwz r6, 0x4(r5)
    lwz r0, 0x4(r30)
    clrlwi r5, r3, 24
    lwz r3, 0x30(r6)
    clrlwi r6, r0, 24
    bl fn_801D8520
    addi r31, r31, 0x4
    addi r27, r27, 0x1
lbl_800B1B94:
    lwz r0, 0x54(r28)
    cmpw r27, r0
    blt lbl_800B1B68
    addi r30, r30, 0x8
    b lbl_800B2134
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lis r4, lbl_8022342C@ha
    addi r6, r4, lbl_8022342C@l
    lwz r0, 0x58(r6)
    cmpwi r0, 0x3e8
    ble lbl_800B1BDC
    lwz r4, 0x14(r29)
    lwz r0, 0x0(r3)
    lwz r3, 0x5c(r4)
    add r3, r3, r0
    b lbl_800B2138
lbl_800B1BDC:
    lwz r4, 0x10(r1)
    lwz r5, 0x54(r6)
    lwz r0, 0x0(r4)
    cmplw r5, r0
    beq lbl_800B1C04
    lwz r4, 0x14(r29)
    lwz r0, 0x0(r3)
    lwz r3, 0x5c(r4)
    add r3, r3, r0
    b lbl_800B2138
lbl_800B1C04:
    lwz r4, 0x860(r6)
    cmplwi r4, 0x0
    beq lbl_800B1C30
    lwz r0, 0x130(r4)
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_800B1C30
    lwz r4, 0x14(r29)
    lwz r0, 0x0(r3)
    lwz r3, 0x5c(r4)
    add r3, r3, r0
    b lbl_800B2138
lbl_800B1C30:
    addi r30, r3, 0x4
    b lbl_800B2134
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    addi r30, r3, 0x8
    lwz r0, 0x0(r3)
    lwz r4, 0x0(r4)
    slwi r0, r0, 2
    lwz r5, 0xc(r1)
    add r4, r4, r0
    lwz r0, 0x4(r3)
    lwz r5, 0x0(r5)
    lwz r3, 0x10(r4)
    slwi r0, r0, 2
    stwx r5, r3, r0
    b lbl_800B2134
    lwz r3, 0x14(r29)
    lwz r0, 0x4(r30)
    lwz r3, 0x5c(r3)
    lwz r4, 0x8(r30)
    lwz r5, 0xc(r30)
    add r3, r3, r0
    lwz r6, 0x10(r30)
    bl EFT_SeqTskSetMem
    stw r3, 0x4c(r31)
    addi r30, r30, 0x14
    stw r3, 0x54(r31)
    b lbl_800B2134
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0xc(r1)
    mr r29, r3
    lwz r3, 0x10(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r3)
    lwz r5, 0x0(r29)
    bl EFT_MdlSetSeqTsk
    stw r3, 0x54(r31)
    addi r30, r29, 0x4
    b lbl_800B2134
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r4, 0x0(r4)
    bl fn_800710B0
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
lbl_800B1D08:
    lwz r3, 0x0(r30)
    clrrwi. r0, r3, 24
    beq lbl_800B1D34
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_800B1D34
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_800B1D34
    clrlwi. r0, r3, 24
    beq lbl_800B1D34
    addi r30, r30, 0x4
    b lbl_800B1D08
lbl_800B1D34:
    addi r30, r30, 0x4
    b lbl_800B2134
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r0, 0x0(r4)
    cmpwi r0, 0x1
    beq lbl_800B1D8C
    bge lbl_800B1D70
    cmpwi r0, 0x0
    bge lbl_800B1D7C
    b lbl_800B2134
lbl_800B1D70:
    cmpwi r0, 0x3
    bge lbl_800B2134
    b lbl_800B1D9C
lbl_800B1D7C:
    lwz r3, 0x10(r1)
    lwz r0, 0x0(r3)
    stw r0, lbl_802771F0(r13)
    b lbl_800B2134
lbl_800B1D8C:
    lwz r3, 0x10(r1)
    lwz r0, 0x0(r3)
    stw r0, lbl_802771EC(r13)
    b lbl_800B2134
lbl_800B1D9C:
    lwz r3, 0x10(r1)
    lwz r0, 0x0(r3)
    stw r0, lbl_802771E8(r13)
    b lbl_800B2134
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r0, 0x0(r4)
    cmpwi r0, 0x1
    beq lbl_800B1DFC
    bge lbl_800B1DE0
    cmpwi r0, 0x0
    bge lbl_800B1DEC
    b lbl_800B2134
lbl_800B1DE0:
    cmpwi r0, 0x3
    bge lbl_800B2134
    b lbl_800B1E0C
lbl_800B1DEC:
    lwz r0, lbl_802771F0(r13)
    lwz r3, 0x10(r1)
    stw r0, 0x0(r3)
    b lbl_800B2134
lbl_800B1DFC:
    lwz r0, lbl_802771EC(r13)
    lwz r3, 0x10(r1)
    stw r0, 0x0(r3)
    b lbl_800B2134
lbl_800B1E0C:
    lwz r0, lbl_802771E8(r13)
    lwz r3, 0x10(r1)
    stw r0, 0x0(r3)
    b lbl_800B2134
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    addi r30, r3, 0x4
    lwz r0, 0x0(r3)
    lwz r3, 0x0(r4)
    slwi r0, r0, 2
    lwz r4, 0xc(r1)
    add r3, r3, r0
    lwz r0, 0x0(r4)
    lwz r3, 0x34(r3)
    stw r0, 0x4(r3)
    b lbl_800B2134
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x10(r1)
    mr r29, r3
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    beq lbl_800B1E90
    lwz r4, 0x14(r3)
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    addi r0, r4, 0x1
    stw r0, 0x54(r3)
    b lbl_800B1EA0
lbl_800B1E90:
    lis r3, lbl_8022342C@ha
    li r0, 0x0
    addi r3, r3, lbl_8022342C@l
    stw r0, 0x54(r3)
lbl_800B1EA0:
    lis r3, lbl_8022342C@ha
    lwz r0, 0x0(r29)
    addi r3, r3, lbl_8022342C@l
    stw r0, 0x58(r3)
    lwz r4, 0x4(r29)
    cmpwi r4, 0x0
    bgt lbl_800B1EC8
    li r3, 0x800
    bl TskSendMsg
    b lbl_800B1ED0
lbl_800B1EC8:
    li r3, 0x800
    bl TskSendMsgCnt
lbl_800B1ED0:
    addi r30, r29, 0x8
    b lbl_800B2134
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x10(r1)
    mr r29, r3
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    beq lbl_800B1F10
    lwz r4, 0x14(r3)
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    addi r0, r4, 0x1
    stw r0, 0x54(r3)
    b lbl_800B1F20
lbl_800B1F10:
    lis r3, lbl_8022342C@ha
    li r0, 0x0
    addi r3, r3, lbl_8022342C@l
    stw r0, 0x54(r3)
lbl_800B1F20:
    lis r3, lbl_8022342C@ha
    lwz r0, 0x0(r29)
    addi r3, r3, lbl_8022342C@l
    stw r0, 0x58(r3)
    lwz r0, 0x8(r29)
    stw r0, 0x64(r3)
    lwz r4, 0x4(r29)
    cmpwi r4, 0x0
    bgt lbl_800B1F50
    li r3, 0x800
    bl TskSendMsg
    b lbl_800B1F58
lbl_800B1F50:
    li r3, 0x800
    bl TskSendMsgCnt
lbl_800B1F58:
    addi r30, r29, 0xc
    b lbl_800B2134
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x10(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    beq lbl_800B1F98
    lwz r4, 0x14(r3)
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    addi r0, r4, 0x1
    stw r0, 0x54(r3)
    b lbl_800B1FA8
lbl_800B1F98:
    lis r3, lbl_8022342C@ha
    li r0, 0x0
    addi r3, r3, lbl_8022342C@l
    stw r0, 0x54(r3)
lbl_800B1FA8:
    lis r3, lbl_8022342C@ha
    lwz r0, 0x0(r31)
    addi r4, r3, lbl_8022342C@l
    stw r0, 0x58(r4)
    lwz r0, 0x8(r31)
    stw r0, 0x64(r4)
    lwz r3, 0x14(r29)
    lwz r0, 0xc(r31)
    lwz r3, 0x5c(r3)
    add r0, r3, r0
    stw r0, 0x864(r4)
    lwz r4, 0x4(r31)
    cmpwi r4, 0x0
    bgt lbl_800B1FEC
    li r3, 0x800
    bl TskSendMsg
    b lbl_800B1FF4
lbl_800B1FEC:
    li r3, 0x800
    bl TskSendMsgCnt
lbl_800B1FF4:
    addi r30, r31, 0x10
    b lbl_800B2134
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    mr r29, r3
    lwz r0, 0x0(r3)
    cmpwi r0, 0x0
    beq lbl_800B2020
    blt lbl_800B2040
    b lbl_800B2040
lbl_800B2020:
    lwz r3, 0x10(r1)
    li r4, -0x1
    lwz r3, 0x0(r3)
    bl fn_8001E990
    lwz r3, 0x10(r1)
    li r4, -0x1
    lwz r3, 0x0(r3)
    bl fn_80062440
lbl_800B2040:
    addi r30, r29, 0x4
    b lbl_800B2134
    mr r6, r30
    addi r5, r1, 0x10
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x14(r29)
    mr r29, r3
    lwz r3, 0x10(r1)
    lwz r4, 0x5c(r4)
    lwz r0, 0x0(r29)
    lwz r3, 0x0(r3)
    lwz r5, 0x4(r29)
    add r4, r4, r0
    lwz r6, 0x8(r29)
    lwz r7, 0xc(r29)
    bl fn_800F8CD4
    stw r3, 0x4c(r31)
    addi r30, r29, 0x10
    stw r3, 0x54(r31)
    b lbl_800B2134
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0xc(r1)
    mr r29, r3
    lwz r3, 0x10(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r3)
    lwz r5, 0x0(r29)
    bl fn_800F87B8
    stw r3, 0x54(r31)
    addi r30, r29, 0x4
    b lbl_800B2134
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r30, r3
    lwz r4, 0x0(r4)
    bl fn_800710B0
    lwz r4, 0xc(r1)
    mr r29, r3
    lwz r0, 0x0(r4)
    clrlwi r4, r0, 16
    bl load_texture
    stw r29, 0x4c(r31)
    stw r29, 0x54(r31)
lbl_800B2104:
    lwz r3, 0x0(r30)
    clrrwi. r0, r3, 24
    beq lbl_800B2130
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_800B2130
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_800B2130
    clrlwi. r0, r3, 24
    beq lbl_800B2130
    addi r30, r30, 0x4
    b lbl_800B2104
lbl_800B2130:
    addi r30, r30, 0x4
lbl_800B2134:
    mr r3, r30
lbl_800B2138:
    lmw r27, 0x1c(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void seq_opcode_group_29() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    mr r31, r5
    stw r30, 0x38(r1)
    mr r30, r4
    stw r29, 0x34(r1)
    mr r29, r3
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x6
    bgt lbl_800B2478
    lis r5, jumptable_8020EC90@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020EC90@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r7, r31
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0xc(r1)
    addi r31, r3, 0x4
    lwz r0, 0x0(r3)
    lwz r4, 0x10(r1)
    slwi r0, r0, 2
    lfs f0, 0x0(r5)
    add r3, r4, r0
    stfsx f0, r4, r0
    lfs f0, 0x4(r5)
    stfs f0, 0x10(r3)
    lfs f0, 0x8(r5)
    stfs f0, 0x20(r3)
    b lbl_800B2478
    mr r7, r31
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r0, 0x0(r3)
    addi r31, r3, 0x4
    lwz r3, 0x10(r1)
    slwi r0, r0, 2
    lwz r4, 0xc(r1)
    lfsx f0, r3, r0
    add r3, r3, r0
    stfs f0, 0x0(r4)
    lfs f0, 0x10(r3)
    stfs f0, 0x4(r4)
    lfs f0, 0x20(r3)
    stfs f0, 0x8(r4)
    b lbl_800B2478
    mr r7, r31
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    mr r0, r3
    lwz r3, 0x10(r1)
    lwz r4, 0xc(r1)
    mr r31, r0
    bl fn_8010FDEC
    b lbl_800B2478
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r0, 0x0(r3)
    li r7, 0x0
    lwz r5, 0x10(r1)
    mulli r4, r0, 0xb4
    lwz r6, 0x4(r3)
    lwz r5, 0x0(r5)
    addi r0, r4, 0xb0
    lwzx r4, r5, r0
    b lbl_800B2280
lbl_800B2278:
    lwz r4, 0x4(r4)
    addi r7, r7, 0x1
lbl_800B2280:
    cmplw r7, r6
    bge lbl_800B2290
    cmplwi r4, 0x0
    bne lbl_800B2278
lbl_800B2290:
    lwz r4, 0x8(r4)
    lwz r0, 0xc(r4)
    cmplwi r0, 0x0
    beq lbl_800B22AC
    stw r0, 0x4c(r30)
    stw r0, 0x54(r30)
    b lbl_800B22B8
lbl_800B22AC:
    li r0, 0x0
    stw r0, 0x4c(r30)
    stw r0, 0x54(r30)
lbl_800B22B8:
    addi r31, r3, 0x8
    b lbl_800B2478
    mr r7, r31
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0x10(r1)
    mr r31, r3
    lwz r4, 0xc(r1)
    lwz r3, 0x0(r5)
    lwz r5, 0x0(r4)
    lwz r4, 0x3c(r3)
    bl fn_8010F870
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800B2478
    mr r7, r31
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    mr r0, r3
    mr r3, r29
    mr r31, r0
    mr r4, r30
    mr r6, r31
    addi r5, r1, 0x8
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r6, 0x8(r1)
    lwz r30, 0x0(r4)
    addi r4, r1, 0x20
    lfs f0, 0x0(r6)
    lwz r5, 0x3c(r30)
    mr r3, r30
    lwz r7, 0x10(r1)
    fneg f3, f0
    lwz r5, 0xa8(r5)
    lwz r6, 0x0(r7)
    lfs f0, 0x48(r5)
    stfs f0, 0x20(r1)
    fmuls f2, f0, f3
    lfs f0, 0x58(r5)
    stfs f0, 0x24(r1)
    fmuls f1, f0, f3
    lfs f0, 0x68(r5)
    fmuls f5, f0, f3
    stfs f0, 0x28(r1)
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f5, 0x28(r1)
    lwz r5, 0x3c(r6)
    lwz r5, 0xa8(r5)
    lfs f0, 0x50(r5)
    lfs f4, 0x60(r5)
    lfs f3, 0x70(r5)
    fadds f2, f2, f0
    fadds f1, f1, f4
    stfs f0, 0x14(r1)
    fadds f0, f5, f3
    stfs f4, 0x18(r1)
    stfs f3, 0x1c(r1)
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    bl fn_800655C4
    mr r3, r30
    bl fn_80065CA4
    b lbl_800B2478
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x10(r1)
    lwz r0, 0x0(r3)
    lwz r4, 0x0(r4)
    rlwinm. r0, r0, 0, 25, 25
    lwz r6, 0x80(r4)
    beq lbl_800B2414
    lwz r0, 0x4(r3)
    lwz r5, 0x3c(r6)
    mulli r4, r0, 0xb4
    lfs f0, lbl_802797A0(r2)
    addi r4, r4, 0x4
    add r4, r5, r4
    stfs f0, 0x0(r4)
    stfs f0, 0x4(r4)
    stfs f0, 0x8(r4)
lbl_800B2414:
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_800B2444
    lwz r0, 0x4(r3)
    lwz r5, 0x3c(r6)
    mulli r4, r0, 0xb4
    lfs f0, lbl_802797A4(r2)
    addi r4, r4, 0x14
    add r4, r5, r4
    stfs f0, 0x0(r4)
    stfs f0, 0x4(r4)
    stfs f0, 0x8(r4)
lbl_800B2444:
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_800B2474
    lwz r0, 0x4(r3)
    lwz r5, 0x3c(r6)
    mulli r4, r0, 0xb4
    lfs f0, lbl_802797A0(r2)
    addi r4, r4, 0x34
    add r4, r5, r4
    stfs f0, 0x0(r4)
    stfs f0, 0x4(r4)
    stfs f0, 0x8(r4)
lbl_800B2474:
    addi r31, r3, 0x8
lbl_800B2478:
    lwz r0, 0x44(r1)
    mr r3, r31
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void seq_opcode_group_30() {
    nofralloc
    mr r3, r5
    blr
}

asm void seq_opcode_group_2F() {
    nofralloc
    mr r3, r5
    blr
}

asm void seq_opcode_group_2E() {
    nofralloc
    mr r3, r5
    blr
}

asm void seq_opcode_group_2D() {
    nofralloc
    mr r3, r5
    blr
}

asm void seq_opcode_group_2C() {
    nofralloc
    mr r3, r5
    blr
}

asm void seq_opcode_group_34() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmpwi r0, 0xc
    beq lbl_800B2538
    bge lbl_800B24F8
    cmpwi r0, 0xa
    beq lbl_800B2504
    bge lbl_800B252C
    b lbl_800B25B8
lbl_800B24F8:
    cmpwi r0, 0xe
    bge lbl_800B25B8
    b lbl_800B2548
lbl_800B2504:
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r5, 0xc(r1)
    mr r31, r3
    li r4, 0x0
    lwz r0, 0x0(r5)
    clrlwi r3, r0, 16
    bl fn_80086ABC
    b lbl_800B25B8
lbl_800B252C:
    bl fn_800869A0
    addi r31, r31, 0x4
    b lbl_800B25B8
lbl_800B2538:
    lwz r3, 0x4(r31)
    bl set_DAT_80277148
    addi r31, r31, 0x8
    b lbl_800B25B8
lbl_800B2548:
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    cmpwi r0, 0x1
    beq lbl_800B2598
    bge lbl_800B257C
    cmpwi r0, 0x0
    bge lbl_800B2588
    b lbl_800B25B8
lbl_800B257C:
    cmpwi r0, 0x3
    bge lbl_800B25B8
    b lbl_800B25AC
lbl_800B2588:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_80084358
    b lbl_800B25B8
lbl_800B2598:
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    nor r3, r0, r0
    bl fn_800842F8
    b lbl_800B25B8
lbl_800B25AC:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_800842DC
lbl_800B25B8:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void seq_opcode_group_33() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r5
    stw r30, 0x28(r1)
    mr r30, r4
    stw r29, 0x24(r1)
    stw r28, 0x20(r1)
    mr r28, r3
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x1e
    bgt lbl_800B2FFC
    lis r5, jumptable_8020ECD0@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020ECD0@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r7, r31
    addi r5, r1, 0x14
    addi r6, r1, 0x10
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    cmpwi r0, 0x1
    beq lbl_800B2694
    bge lbl_800B2FFC
    cmpwi r0, 0x0
    bge lbl_800B2654
    b lbl_800B2FFC
lbl_800B2654:
    lwz r4, lbl_80277214(r13)
    cmplwi r4, 0x0
    beq lbl_800B2674
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stw r0, lbl_80277214(r13)
lbl_800B2674:
    lwz r4, 0x14(r1)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r0, 0x0(r4)
    mulli r4, r0, 0xc
    bl F_LoadMalloc
    stw r3, lbl_80277214(r13)
    b lbl_800B2FFC
lbl_800B2694:
    lwz r4, lbl_80277210(r13)
    cmplwi r4, 0x0
    beq lbl_800B26B4
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stw r0, lbl_80277210(r13)
lbl_800B26B4:
    lwz r4, 0x14(r1)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r0, 0x0(r4)
    slwi r4, r0, 2
    bl F_LoadMalloc
    stw r3, lbl_80277210(r13)
    b lbl_800B2FFC
    mr r6, r31
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x14(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    cmpwi r0, 0x1
    beq lbl_800B2728
    bge lbl_800B2FFC
    cmpwi r0, 0x0
    bge lbl_800B2704
    b lbl_800B2FFC
lbl_800B2704:
    lwz r4, lbl_80277214(r13)
    cmplwi r4, 0x0
    beq lbl_800B2FFC
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stw r0, lbl_80277214(r13)
    b lbl_800B2FFC
lbl_800B2728:
    lwz r4, lbl_80277210(r13)
    cmplwi r4, 0x0
    beq lbl_800B2FFC
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stw r0, lbl_80277210(r13)
    b lbl_800B2FFC
    mr r6, r31
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x14(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    cmpwi r0, 0x1
    beq lbl_800B2788
    bge lbl_800B2FFC
    cmpwi r0, 0x0
    bge lbl_800B277C
    b lbl_800B2FFC
lbl_800B277C:
    li r0, 0x0
    stw r0, lbl_80277214(r13)
    b lbl_800B2FFC
lbl_800B2788:
    li r0, 0x0
    stw r0, lbl_80277210(r13)
    b lbl_800B2FFC
    mr r6, r31
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x14(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    stw r0, lbl_8027721C(r13)
    b lbl_800B2FFC
    mr r6, r31
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x14(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    stw r0, lbl_80277218(r13)
    b lbl_800B2FFC
    mr r6, r31
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r0, 0x14(r1)
    mr r31, r3
    stw r0, lbl_80277214(r13)
    b lbl_800B2FFC
    mr r7, r31
    addi r5, r1, 0x14
    addi r6, r1, 0x10
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r0, 0x0(r3)
    addi r31, r3, 0x4
    lwz r4, 0x14(r1)
    mulli r0, r0, 0xc
    lwz r6, 0x5c(r30)
    lfs f0, 0x0(r4)
    lwz r4, lbl_80277214(r13)
    stfsx f0, r4, r0
    lwz r0, 0x0(r3)
    lwz r5, 0x10(r1)
    mulli r0, r0, 0xc
    lwz r4, lbl_80277214(r13)
    lfs f0, 0x0(r5)
    add r4, r4, r0
    stfs f0, 0x4(r4)
    lwz r0, 0x0(r3)
    lwz r3, lbl_80277214(r13)
    mulli r0, r0, 0xc
    lfs f0, 0x0(r6)
    add r3, r3, r0
    stfs f0, 0x8(r3)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800B2FFC
    mr r6, r31
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r0, 0x14(r1)
    mr r31, r3
    stw r0, lbl_80277210(r13)
    b lbl_800B2FFC
    mr r6, r31
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x14(r1)
    addi r31, r3, 0x4
    lwz r0, 0x0(r3)
    lwz r4, 0x0(r4)
    lwz r3, lbl_80277210(r13)
    slwi r0, r0, 2
    stwx r4, r3, r0
    b lbl_800B2FFC
    mr r7, r31
    addi r5, r1, 0x14
    addi r6, r1, 0x10
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    addi r31, r3, 0x4
    lwz r5, 0x14(r1)
    lwz r0, 0x0(r4)
    lwz r4, 0x0(r5)
    lwz r6, 0x0(r3)
    rlwinm r3, r0, 16, 8, 15
    lwz r5, 0x5c(r30)
    rlwimi r3, r4, 24, 0, 7
    lwz r7, lbl_80277210(r13)
    lwz r4, 0x0(r5)
    slwi r5, r6, 2
    lwzx r0, r7, r5
    rlwimi r3, r4, 8, 16, 23
    rlwimi r3, r0, 0, 24, 31
    stwx r3, r7, r5
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800B2FFC
    mr r6, r31
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r0, 0x0(r3)
    addi r31, r3, 0x4
    lwz r3, 0x14(r1)
    lwz r5, lbl_80277210(r13)
    slwi r4, r0, 2
    lwz r3, 0x0(r3)
    lwzx r0, r5, r4
    rlwimi r0, r3, 0, 24, 31
    stwx r0, r5, r4
    b lbl_800B2FFC
    mr r6, r31
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x14(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    stb r0, lbl_8027720D(r13)
    b lbl_800B2FFC
    mr r6, r31
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x14(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    stb r0, lbl_8027720C(r13)
    b lbl_800B2FFC
    mr r6, r31
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x14(r1)
    mr r31, r3
    la r3, lbl_80277204(r13)
    li r5, 0x8
    bl memcpy
    b lbl_800B2FFC
    mr r7, r31
    addi r5, r1, 0x14
    addi r6, r1, 0x10
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r6, 0x14(r1)
    la r4, lbl_80277204(r13)
    lwz r5, 0x10(r1)
    mr r31, r3
    lfs f0, 0x0(r6)
    stfs f0, lbl_80277204(r13)
    lfs f0, 0x0(r5)
    stfs f0, 0x4(r4)
    b lbl_800B2FFC
    mr r6, r31
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lis r4, lbl_802402F0@ha
    mr r31, r3
    addi r0, r4, lbl_802402F0@l
    lwz r4, 0x14(r1)
    li r5, 0x20
    mr r3, r0
    bl memcpy
    b lbl_800B2FFC
    mr r7, r31
    addi r5, r1, 0x14
    addi r6, r1, 0x10
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r6, 0x14(r1)
    lis r4, lbl_802402F0@ha
    lwz r0, 0x0(r3)
    addi r5, r4, lbl_802402F0@l
    lfs f0, 0x0(r6)
    addi r31, r3, 0x4
    slwi r0, r0, 3
    lwz r4, 0x10(r1)
    stfsx f0, r5, r0
    lwz r0, 0x0(r3)
    lfs f0, 0x0(r4)
    slwi r0, r0, 3
    add r3, r5, r0
    stfs f0, 0x4(r3)
    b lbl_800B2FFC
    mr r6, r31
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x14(r1)
    mr r31, r3
    lfs f0, 0x0(r4)
    stfs f0, lbl_80277200(r13)
    b lbl_800B2FFC
    mr r6, r31
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x14(r1)
    mr r31, r3
    lfs f0, 0x0(r4)
    stfs f0, lbl_802771FC(r13)
    b lbl_800B2FFC
    mr r6, r31
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x14(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    sth r0, lbl_802771FA(r13)
    b lbl_800B2FFC
    mr r6, r31
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x14(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    sth r0, lbl_802771F8(r13)
    b lbl_800B2FFC
    lwz r4, lbl_80277210(r13)
    lwz r3, lbl_80277214(r13)
    lwz r5, 0x0(r4)
    lwz r6, 0x4(r4)
    addi r4, r3, 0xc
    lbz r7, lbl_8027720C(r13)
    lhz r8, lbl_802771FA(r13)
    bl fn_8007F378
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    b lbl_800B2FFC
    lwz r3, lbl_80277214(r13)
    lwz r4, lbl_80277210(r13)
    lbz r5, lbl_8027720D(r13)
    lbz r6, lbl_8027720C(r13)
    lhz r7, lbl_802771FA(r13)
    bl fn_8007EF7C
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    b lbl_800B2FFC
    lwz r5, lbl_80277210(r13)
    lis r3, lbl_802402F0@ha
    addi r9, r3, lbl_802402F0@l
    lhz r3, lbl_802771F8(r13)
    lwz r6, 0x0(r5)
    la r5, lbl_80277204(r13)
    lwz r4, lbl_80277214(r13)
    lwz r7, lbl_8027721C(r13)
    lwz r8, lbl_80277218(r13)
    lfs f1, lbl_80277200(r13)
    lhz r10, lbl_802771FA(r13)
    bl fn_8007ECD8
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    b lbl_800B2FFC
    lhz r0, lbl_802771FA(r13)
    lis r3, lbl_802402F0@ha
    addi r5, r3, lbl_802402F0@l
    li r6, 0x0
    stw r0, 0x8(r1)
    li r7, 0x0
    lwz r3, lbl_80277214(r13)
    lwz r4, lbl_80277210(r13)
    lbz r8, lbl_8027720D(r13)
    lwz r9, lbl_8027721C(r13)
    lwz r10, lbl_80277218(r13)
    bl fn_8007E478
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    b lbl_800B2FFC
    lhz r0, lbl_802771FA(r13)
    lis r3, lbl_802402F0@ha
    addi r5, r3, lbl_802402F0@l
    li r6, 0x0
    stw r0, 0x8(r1)
    li r7, 0x0
    lwz r3, lbl_80277214(r13)
    lwz r4, lbl_80277210(r13)
    lbz r8, lbl_8027720D(r13)
    lwz r9, lbl_8027721C(r13)
    lwz r10, lbl_80277218(r13)
    bl fn_8007DEE4
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    b lbl_800B2FFC
    lwz r4, lbl_80277210(r13)
    lwz r3, lbl_80277214(r13)
    lwz r4, 0x0(r4)
    lfs f1, lbl_802771FC(r13)
    lbz r5, lbl_8027720D(r13)
    lbz r6, lbl_8027720C(r13)
    lhz r7, lbl_802771FA(r13)
    bl fn_8007DE48
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    b lbl_800B2FFC
    lis r4, lbl_802402F0@ha
    lwz r3, lbl_80277214(r13)
    addi r5, r4, lbl_802402F0@l
    lwz r4, lbl_80277210(r13)
    lfs f1, lbl_802771FC(r13)
    lfs f2, lbl_80277200(r13)
    lbz r6, lbl_8027720D(r13)
    lwz r7, lbl_8027721C(r13)
    lwz r8, lbl_80277218(r13)
    lhz r9, lbl_802771FA(r13)
    bl fn_8007DA6C
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    b lbl_800B2FFC
    mr r6, r31
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    mr r0, r3
    lwz r3, 0x14(r1)
    mr r31, r0
    bl fn_8007F648
    b lbl_800B2FFC
    bl fn_8007F608
    addi r31, r31, 0x4
    b lbl_800B2FFC
    mr r6, r31
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x14(r1)
    mr r31, r3
    lwz r3, 0x14(r28)
    lwz r0, 0x0(r4)
    lwz r4, 0x5c(r3)
    lwz r3, 0x0(r31)
    cmplwi r0, 0x7
    add r29, r4, r3
    bgt lbl_800B2FF8
    lis r3, jumptable_8020ECB0@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020ECB0@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r6, 0x20(r29)
    mr r3, r29
    lwz r0, 0x24(r29)
    addi r4, r29, 0xc
    lwz r5, 0x18(r29)
    clrlwi r7, r6, 24
    lwz r6, 0x1c(r29)
    clrlwi r8, r0, 16
    bl fn_8007F378
    stw r3, 0x4c(r30)
    b lbl_800B2FF8
    lwz r0, 0x0(r29)
    addi r3, r29, 0x4
    clrlwi r5, r0, 24
    stb r0, lbl_8027720D(r13)
    mulli r4, r5, 0x3
    rlwinm r7, r0, 2, 22, 29
    stw r3, lbl_80277214(r13)
    slwi r6, r4, 2
    addi r0, r6, 0x4
    add r4, r29, r0
    add r0, r29, r6
    stw r4, lbl_80277210(r13)
    add r7, r0, r7
    lwz r0, 0x4(r7)
    stb r0, lbl_8027720C(r13)
    clrlwi r6, r0, 24
    lwz r0, 0x8(r7)
    sth r0, lbl_802771FA(r13)
    clrlwi r7, r0, 16
    bl fn_8007EF7C
    stw r3, 0x4c(r30)
    li r0, 0x0
    stw r0, lbl_80277214(r13)
    stw r0, lbl_80277210(r13)
    b lbl_800B2FF8
    lwz r3, 0x0(r29)
    addi r6, r29, 0x8
    addi r0, r29, 0x14
    addi r4, r29, 0x18
    stw r3, lbl_8027721C(r13)
    la r3, lbl_80277204(r13)
    li r5, 0x8
    lwz r7, 0x4(r29)
    stw r7, lbl_80277218(r13)
    stw r6, lbl_80277214(r13)
    stw r0, lbl_80277210(r13)
    bl memcpy
    lis r3, lbl_802402F0@ha
    addi r4, r29, 0x20
    addi r3, r3, lbl_802402F0@l
    li r5, 0x20
    bl memcpy
    lfs f1, 0x40(r29)
    lis r3, lbl_802402F0@ha
    addi r9, r3, lbl_802402F0@l
    lwz r6, lbl_80277210(r13)
    stfs f1, lbl_80277200(r13)
    la r5, lbl_80277204(r13)
    lwz r4, lbl_80277214(r13)
    lwz r0, 0x44(r29)
    lwz r7, lbl_8027721C(r13)
    sth r0, lbl_802771F8(r13)
    clrlwi r3, r0, 16
    lwz r8, lbl_80277218(r13)
    lwz r0, 0x48(r29)
    sth r0, lbl_802771FA(r13)
    clrlwi r10, r0, 16
    lwz r6, 0x0(r6)
    bl fn_8007ECD8
    stw r3, 0x4c(r30)
    li r0, 0x0
    stw r0, lbl_80277214(r13)
    stw r0, lbl_80277210(r13)
    b lbl_800B2FF8
    lwz r4, 0x0(r29)
    lis r3, lbl_802402F0@ha
    addi r0, r29, 0xc
    li r5, 0x20
    stw r4, lbl_8027721C(r13)
    addi r3, r3, lbl_802402F0@l
    lwz r4, 0x4(r29)
    stw r4, lbl_80277218(r13)
    lwz r7, 0x8(r29)
    clrlwi r6, r7, 24
    rlwinm r4, r7, 2, 22, 29
    mulli r6, r6, 0x3
    stw r0, lbl_80277214(r13)
    addi r4, r4, 0xc
    stb r7, lbl_8027720D(r13)
    slwi r28, r6, 2
    add r6, r29, r28
    addi r0, r6, 0xc
    stw r0, lbl_80277210(r13)
    add r4, r6, r4
    bl memcpy
    lbz r8, lbl_8027720D(r13)
    lis r3, lbl_802402F0@ha
    addi r5, r3, lbl_802402F0@l
    li r6, 0x0
    add r3, r29, r28
    rlwinm r0, r8, 2, 22, 29
    add r3, r3, r0
    li r7, 0x0
    lwz r0, 0x2c(r3)
    sth r0, lbl_802771FA(r13)
    clrlwi r0, r0, 16
    stw r0, 0x8(r1)
    lwz r3, lbl_80277214(r13)
    lwz r4, lbl_80277210(r13)
    lwz r9, lbl_8027721C(r13)
    lwz r10, lbl_80277218(r13)
    bl fn_8007E478
    stw r3, 0x4c(r30)
    li r0, 0x0
    stw r0, lbl_80277214(r13)
    stw r0, lbl_80277210(r13)
    b lbl_800B2FF8
    lwz r4, 0x0(r29)
    lis r3, lbl_802402F0@ha
    addi r0, r29, 0xc
    li r5, 0x20
    stw r4, lbl_8027721C(r13)
    addi r3, r3, lbl_802402F0@l
    lwz r4, 0x4(r29)
    stw r4, lbl_80277218(r13)
    lwz r7, 0x8(r29)
    clrlwi r6, r7, 24
    rlwinm r4, r7, 2, 22, 29
    mulli r6, r6, 0x3
    stw r0, lbl_80277214(r13)
    addi r4, r4, 0xc
    stb r7, lbl_8027720D(r13)
    slwi r28, r6, 2
    add r6, r29, r28
    addi r0, r6, 0xc
    stw r0, lbl_80277210(r13)
    add r4, r6, r4
    bl memcpy
    lbz r8, lbl_8027720D(r13)
    lis r3, lbl_802402F0@ha
    addi r5, r3, lbl_802402F0@l
    li r6, 0x0
    add r3, r29, r28
    rlwinm r0, r8, 2, 22, 29
    add r3, r3, r0
    li r7, 0x0
    lwz r0, 0x2c(r3)
    sth r0, lbl_802771FA(r13)
    clrlwi r0, r0, 16
    stw r0, 0x8(r1)
    lwz r3, lbl_80277214(r13)
    lwz r4, lbl_80277210(r13)
    lwz r9, lbl_8027721C(r13)
    lwz r10, lbl_80277218(r13)
    bl fn_8007DEE4
    stw r3, 0x4c(r30)
    li r0, 0x0
    stw r0, lbl_80277214(r13)
    stw r0, lbl_80277210(r13)
    b lbl_800B2FF8
    lwz r4, 0x14(r29)
    mr r3, r29
    lwz r6, 0x18(r29)
    lwz r0, 0x1c(r29)
    clrlwi r5, r4, 24
    lwz r4, 0xc(r29)
    clrlwi r6, r6, 24
    lfs f1, 0x10(r29)
    clrlwi r7, r0, 16
    bl fn_8007DE48
    stw r3, 0x4c(r30)
    b lbl_800B2FF8
    lwz r0, 0x0(r29)
    lis r3, lbl_802402F0@ha
    addi r6, r29, 0x10
    addi r5, r29, 0x1c
    stw r0, lbl_8027721C(r13)
    addi r3, r3, lbl_802402F0@l
    li r4, 0x1
    lwz r0, 0x4(r29)
    stw r0, lbl_80277218(r13)
    lwz r0, 0x8(r29)
    stb r0, lbl_8027720D(r13)
    clrlwi r8, r0, 24
    lwz r7, 0xc(r29)
    rlwinm. r0, r7, 0, 23, 23
    sth r7, lbl_802771FA(r13)
    stw r6, lbl_80277214(r13)
    stw r5, lbl_80277210(r13)
    bne lbl_800B2FAC
    mr r4, r8
lbl_800B2FAC:
    slwi r0, r4, 2
    li r5, 0x8
    add r28, r29, r0
    addi r4, r28, 0x1c
    bl memcpy
    lfs f1, 0x24(r28)
    lis r3, lbl_802402F0@ha
    addi r5, r3, lbl_802402F0@l
    lwz r3, lbl_80277214(r13)
    stfs f1, lbl_802771FC(r13)
    lwz r4, lbl_80277210(r13)
    lfs f2, 0x28(r28)
    lbz r6, lbl_8027720D(r13)
    stfs f2, lbl_80277200(r13)
    lwz r7, lbl_8027721C(r13)
    lwz r8, lbl_80277218(r13)
    lhz r9, lbl_802771FA(r13)
    bl fn_8007DA6C
    stw r3, 0x4c(r30)
lbl_800B2FF8:
    addi r31, r31, 0x4
lbl_800B2FFC:
    lwz r0, 0x34(r1)
    mr r3, r31
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    lwz r28, 0x20(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void seq_opcode_group_32() {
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
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x19
    bgt lbl_800B3560
    lis r5, jumptable_8020ED4C@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020ED4C@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r0, 0x0(r5)
    lwz r4, 0x0(r4)
    clrlwi r3, r0, 16
    bl init_tpl
    b lbl_800B3560
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r0, 0x0(r5)
    lwz r4, 0x0(r4)
    clrlwi r3, r0, 16
    bl init_tpl2
    b lbl_800B3560
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r3, 0x5c(r30)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    lwz r0, 0x0(r3)
    clrlwi r4, r4, 24
    clrlwi r3, r5, 24
    clrlwi r5, r0, 24
    bl fn_80084C84
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800B3560
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    clrlwi r3, r0, 24
    bl fn_80084BE4
    b lbl_800B3560
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_80084C5C
    b lbl_800B3560
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_80084C0C
    b lbl_800B3560
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_80084C34
    b lbl_800B3560
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    extsh r4, r0
    extsh r3, r3
    bl fn_80084BB4
    b lbl_800B3560
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    extsh r3, r0
    bl fn_80084B8C
    b lbl_800B3560
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    extsh r4, r0
    extsh r3, r3
    bl set_tex_stretch
    b lbl_800B3560
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl set_rgba
    b lbl_800B3560
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r3, 0x5c(r30)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    lwz r0, 0x0(r3)
    clrlwi r4, r4, 24
    clrlwi r3, r5, 24
    clrlwi r5, r0, 24
    bl set_rgb
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800B3560
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    clrlwi r3, r0, 24
    bl set_alpha
    b lbl_800B3560
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lfs f1, 0x0(r4)
    bl fn_80084AB0
    b lbl_800B3560
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lfs f1, 0x0(r4)
    bl fn_80084A7C
    b lbl_800B3560
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lfs f1, 0x0(r5)
    lwz r3, 0x0(r4)
    bl fn_800849F4
    b lbl_800B3560
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r0, 0x0(r3)
    lis r3, lbl_802402F0@ha
    lfs f0, 0x0(r4)
    addi r3, r3, lbl_802402F0@l
    slwi r0, r0, 3
    lwz r4, 0x8(r1)
    stfsx f0, r3, r0
    lwz r0, 0x0(r30)
    lfs f0, 0x0(r4)
    slwi r0, r0, 3
    add r4, r3, r0
    stfs f0, 0x4(r4)
    bl fn_800849CC
    addi r31, r30, 0x4
    b lbl_800B3560
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lis r4, lbl_802402F0@ha
    mr r31, r3
    addi r0, r4, lbl_802402F0@l
    lwz r4, 0xc(r1)
    li r5, 0x20
    mr r3, r0
    bl memcpy
    lis r3, lbl_802402F0@ha
    addi r3, r3, lbl_802402F0@l
    bl fn_800849CC
    b lbl_800B3560
    bl fn_800849C0
    addi r31, r31, 0x4
    b lbl_800B3560
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_80085010
    b lbl_800B3560
    bl fn_80084FD4
    addi r31, r31, 0x4
    b lbl_800B3560
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0x5c(r30)
    mr r31, r3
    lwz r4, 0xc(r1)
    lwz r0, 0x0(r5)
    lwz r3, 0x8(r1)
    lwz r7, 0x0(r4)
    clrlwi r6, r0, 16
    lwz r4, 0x0(r3)
    lwz r5, 0x4(r5)
    clrlwi r3, r7, 24
    clrlwi r4, r4, 24
    bl fn_8007F6E0
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x8
    stw r0, 0x5c(r30)
    b lbl_800B3560
    bl set_DAT_80277100_to_0
    addi r31, r31, 0x4
    b lbl_800B3560
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    clrlwi r3, r0, 16
    bl fn_8007FCA8
    b lbl_800B3560
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    clrlwi r3, r0, 16
    bl fn_8007FC60
    b lbl_800B3560
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r3, 0x14(r29)
    lwz r0, 0x0(r4)
    lwz r4, 0x5c(r3)
    lwz r3, 0x0(r30)
    cmplwi r0, 0x0
    add r31, r4, r3
    beq lbl_800B34D0
    lwz r0, 0x0(r31)
    lwz r4, 0x4(r31)
    clrlwi r3, r0, 16
    bl init_tpl2
    b lbl_800B34E0
lbl_800B34D0:
    lwz r0, 0x0(r31)
    lwz r4, 0x4(r31)
    clrlwi r3, r0, 16
    bl init_tpl
lbl_800B34E0:
    lwz r3, 0x8(r31)
    lwz r4, 0xc(r31)
    lwz r0, 0x10(r31)
    clrlwi r3, r3, 24
    clrlwi r4, r4, 24
    clrlwi r5, r0, 24
    bl fn_80084C84
    lwz r3, 0x14(r31)
    lwz r0, 0x18(r31)
    extsh r3, r3
    extsh r4, r0
    bl fn_80084BB4
    lwz r3, 0x1c(r31)
    lwz r0, 0x20(r31)
    extsh r3, r3
    extsh r4, r0
    bl set_tex_stretch
    lwz r3, 0x24(r31)
    bl set_rgba
    lfs f1, 0x28(r31)
    bl fn_80084AB0
    lfs f1, 0x2c(r31)
    bl fn_80084A7C
    lwz r3, 0x30(r31)
    bl fn_80084C5C
    lwz r0, 0x30(r31)
    rlwinm. r0, r0, 0, 19, 19
    beq lbl_800B3558
    addi r3, r31, 0x34
    bl fn_800849CC
lbl_800B3558:
    bl fn_800849C0
    addi r31, r30, 0x4
lbl_800B3560:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void seq_opcode_group_31() {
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
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x1e
    bgt lbl_800B3CC4
    lis r5, jumptable_8020EDB4@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020EDB4@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    addi r31, r31, 0x4
    mr r3, r31
    bl set_text_p
lbl_800B35D8:
    lwz r3, 0x0(r31)
    clrrwi. r0, r3, 24
    beq lbl_800B3604
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_800B3604
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_800B3604
    clrlwi. r0, r3, 24
    beq lbl_800B3604
    addi r31, r31, 0x4
    b lbl_800B35D8
lbl_800B3604:
    addi r31, r31, 0x4
    b lbl_800B3CC4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_800836FC
    b lbl_800B3CC4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r3, 0x5c(r30)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    lwz r0, 0x0(r3)
    clrlwi r4, r4, 24
    clrlwi r3, r5, 24
    extsb r5, r0
    bl fn_80083664
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800B3CC4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    clrlwi r4, r0, 24
    clrlwi r3, r3, 24
    bl set_text_size
    b lbl_800B3CC4
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    extsb r3, r0
    bl fn_80083570
    b lbl_800B3CC4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0x5c(r30)
    mr r31, r3
    lwz r4, 0xc(r1)
    lwz r0, 0x4(r5)
    lwz r5, 0x0(r5)
    lwz r6, 0x8(r1)
    clrlwi r3, r0, 24
    bl fn_800834A8
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x8
    stw r0, 0x5c(r30)
    b lbl_800B3CC4
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl set_text_color
    b lbl_800B3CC4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r3, 0x5c(r30)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    lwz r0, 0x0(r3)
    clrlwi r4, r4, 24
    clrlwi r3, r5, 24
    clrlwi r5, r0, 24
    bl fn_8008339C
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800B3CC4
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    clrlwi r3, r0, 24
    bl fn_8008332C
    b lbl_800B3CC4
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    clrlwi r3, r0, 24
    bl fn_800832BC
    b lbl_800B3CC4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r3, 0x5c(r30)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    lwz r0, 0x0(r3)
    clrlwi r4, r4, 24
    clrlwi r3, r5, 24
    clrlwi r5, r0, 24
    bl fn_80083224
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800B3CC4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    clrlwi r0, r0, 16
    clrlwi r3, r3, 16
    extsh r3, r3
    extsh r4, r0
    bl set_text_position
    b lbl_800B3CC4
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    extsb r3, r0
    bl fn_80083114
    b lbl_800B3CC4
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    extsb r3, r0
    bl fn_800830A4
    b lbl_800B3CC4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    extsb r3, r0
    bl fn_80083114
    lwz r3, 0x8(r1)
    lwz r0, 0x0(r3)
    extsb r3, r0
    bl fn_800830A4
    b lbl_800B3CC4
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    clrlwi r3, r0, 24
    bl fn_80083034
    b lbl_800B3CC4
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_80082F50
    b lbl_800B3CC4
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_80082EDC
    b lbl_800B3CC4
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    nor r3, r0, r0
    bl fn_80082EDC
    b lbl_800B3CC4
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl set_text_properties
    b lbl_800B3CC4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r6, 0x5c(r30)
    lwz r3, 0x8(r1)
    lwz r0, 0x0(r4)
    lwz r4, 0x0(r3)
    lwz r5, 0x4(r6)
    extsh r3, r0
    lwz r0, 0x0(r6)
    extsh r4, r4
    extsh r5, r5
    extsh r6, r0
    bl fn_80082D78
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x8
    stw r0, 0x5c(r30)
    b lbl_800B3CC4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r3, 0x5c(r30)
    lwz r5, 0x0(r5)
    lwz r0, 0x0(r4)
    extsh r4, r5
    lwz r3, 0x0(r3)
    extsh r5, r0
    bl fn_80082CB4
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800B3CC4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80082C18
    b lbl_800B3CC4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80082B7C
    b lbl_800B3CC4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80082AE0
    b lbl_800B3CC4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r6, 0x5c(r30)
    lwz r3, 0x8(r1)
    lwz r0, 0x0(r4)
    lwz r4, 0x0(r3)
    lwz r5, 0x4(r6)
    extsh r3, r0
    lwz r0, 0x0(r6)
    extsh r4, r4
    extsh r5, r5
    extsh r6, r0
    bl fn_800829F0
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x8
    stw r0, 0x5c(r30)
    b lbl_800B3CC4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r6, 0x5c(r30)
    lwz r3, 0x8(r1)
    lwz r0, 0x0(r4)
    lwz r4, 0x0(r3)
    lwz r5, 0x4(r6)
    extsh r3, r0
    lwz r0, 0x0(r6)
    extsh r4, r4
    extsh r5, r5
    extsh r6, r0
    bl fn_800828E8
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x8
    stw r0, 0x5c(r30)
    b lbl_800B3CC4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    clrlwi r0, r0, 16
    clrlwi r3, r3, 16
    extsh r3, r3
    extsh r4, r0
    bl set_text_position_2
    b lbl_800B3CC4
    bl fn_800827DC
    addi r31, r31, 0x4
    b lbl_800B3CC4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x8(r1)
    lwz r8, 0x5c(r30)
    lwz r4, 0x0(r4)
    lwz r0, 0x0(r3)
    lwz r5, 0x10(r8)
    clrlwi r3, r4, 16
    lwz r7, 0x8(r8)
    extsh r4, r0
    lwz r0, 0x4(r8)
    extsh r5, r5
    lwz r6, 0xc(r8)
    extsh r7, r7
    lwz r9, 0x0(r8)
    extsh r8, r0
    bl fn_80082674
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x14
    stw r0, 0x5c(r30)
    b lbl_800B3CC4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r3, 0x14(r29)
    lwz r0, 0x0(r4)
    lwz r4, 0x5c(r3)
    lwz r3, 0x0(r31)
    cmplwi r0, 0x0
    add r30, r4, r3
    beq lbl_800B3C44
    lwz r0, 0x0(r30)
    extsb r3, r0
    bl fn_80083114
    lwz r0, 0x4(r30)
    extsb r3, r0
    bl fn_800830A4
    b lbl_800B3C60
lbl_800B3C44:
    lwz r3, 0x0(r30)
    lwz r0, 0x4(r30)
    clrlwi r3, r3, 16
    clrlwi r0, r0, 16
    extsh r3, r3
    extsh r4, r0
    bl set_text_position
lbl_800B3C60:
    lwz r3, 0x8(r30)
    lwz r4, 0xc(r30)
    lwz r0, 0x10(r30)
    clrlwi r3, r3, 24
    clrlwi r4, r4, 24
    extsb r5, r0
    bl fn_80083664
    lwz r3, 0x14(r30)
    bl set_text_color
    lwz r3, 0x18(r30)
    bl set_text_properties
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    cmplwi r0, 0x0
    beq lbl_800B3CAC
    lwz r3, 0x1c(r30)
    lwz r4, 0x20(r30)
    bl fn_800836FC
    b lbl_800B3CB4
lbl_800B3CAC:
    addi r3, r30, 0x1c
    bl set_text_p
lbl_800B3CB4:
    lwz r0, 0x18(r30)
    nor r3, r0, r0
    bl fn_80082EDC
    addi r31, r31, 0x4
lbl_800B3CC4:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void seq_opcode_group_25() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0xd
    bgt lbl_800B3EA8
    lis r5, jumptable_8020EE30@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020EE30@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_800590BC
    b lbl_800B3EA8
    li r3, 0x0
    addi r31, r31, 0x4
    bl fn_80058F14
    b lbl_800B3EA8
    li r3, 0x0
    addi r31, r31, 0x4
    bl fn_80057874
    b lbl_800B3EA8
    li r3, 0x0
    addi r31, r31, 0x4
    bl fn_80057864
    b lbl_800B3EA8
    li r3, 0x0
    addi r31, r31, 0x4
    bl fn_80057854
    b lbl_800B3EA8
    li r3, 0x0
    addi r31, r31, 0x4
    bl fn_80057844
    b lbl_800B3EA8
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r5, 0xc(r1)
    mr r31, r3
    li r4, 0x0
    lwz r3, 0x0(r5)
    bl fn_80057734
    b lbl_800B3EA8
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r5, 0xc(r1)
    mr r31, r3
    li r4, 0x0
    lwz r3, 0x0(r5)
    bl fn_80057644
    b lbl_800B3EA8
    li r3, 0x0
    addi r31, r31, 0x4
    bl fn_80057634
    b lbl_800B3EA8
    li r3, 0x0
    addi r31, r31, 0x4
    bl fn_800575E8
    b lbl_800B3EA8
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_800575C8
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800B3EA8
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_800575A8
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800B3EA8
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_80057A0C
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800B3EA8
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_80058F0C
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
lbl_800B3EA8:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm seqw* seq_opcode_group_24(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stfd f31, 0xa0(r1)
    psq_st f31, 0xa8(r1), 0, 0
    stfd f30, 0x90(r1)
    psq_st f30, 0x98(r1), 0, 0
    stmw r25, 0x74(r1)
    mr r30, r5
    lwz r5, 0x14(r3)
    lwz r28, 0x0(r30)
    mr r26, r3
    lwz r31, 0x38(r5)
    mr r29, r4
    extrwi r0, r28, 8, 8
    cmplwi r0, 0x1c
    lwz r27, 0x40(r31)
    bgt lbl_800B7CF4
    lis r5, jumptable_8020F1EC@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020F1EC@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r7, r30
    addi r5, r1, 0x1c
    addi r6, r1, 0x20
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x20(r1)
    lis r0, 0x4330
    stw r0, 0x60(r1)
    mr r30, r3
    lwz r0, 0x0(r4)
    lfd f2, lbl_80279838(r2)
    xoris r0, r0, 0x8000
    lfs f0, lbl_802797B4(r2)
    stw r0, 0x64(r1)
    lfs f3, lbl_802797B0(r2)
    lfd f1, 0x60(r1)
    lfd f4, lbl_802797A8(r2)
    fsubs f1, f1, f2
    lwz r3, 0x1c(r1)
    fmuls f0, f1, f0
    fmuls f0, f3, f0
    fmul f0, f4, f0
    frsp f0, f0
    stfs f0, 0x0(r3)
    b lbl_800B7CF4
    mr r7, r30
    addi r5, r1, 0x18
    addi r6, r1, 0x20
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x20(r1)
    lis r0, 0x4330
    stw r0, 0x60(r1)
    mr r30, r3
    lwz r0, 0x0(r4)
    lfd f2, lbl_80279838(r2)
    xoris r0, r0, 0x8000
    lfs f0, lbl_802797B8(r2)
    stw r0, 0x64(r1)
    lfs f3, lbl_802797B0(r2)
    lfd f1, 0x60(r1)
    lfd f4, lbl_802797A8(r2)
    fsubs f1, f1, f2
    lwz r3, 0x18(r1)
    fdivs f0, f1, f0
    fmuls f0, f3, f0
    fmul f0, f4, f0
    frsp f0, f0
    stfs f0, 0x0(r3)
    b lbl_800B7CF4
    mr r7, r30
    addi r5, r1, 0x14
    addi r6, r1, 0x20
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x20(r1)
    lis r0, 0x4330
    stw r0, 0x60(r1)
    mr r30, r3
    lwz r0, 0x0(r4)
    lfd f2, lbl_80279838(r2)
    xoris r0, r0, 0x8000
    lfs f0, lbl_802797BC(r2)
    stw r0, 0x64(r1)
    lwz r3, 0x14(r1)
    lfd f1, 0x60(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfs f0, 0x0(r3)
    b lbl_800B7CF4
    mr r7, r30
    addi r5, r1, 0x10
    addi r6, r1, 0x20
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0x20(r1)
    lis r0, 0x4330
    stw r0, 0x60(r1)
    mr r30, r3
    lwz r5, 0x0(r5)
    lfd f2, lbl_80279838(r2)
    xoris r0, r5, 0x8000
    lfs f1, lbl_802797B4(r2)
    stw r0, 0x64(r1)
    lfs f3, lbl_802797B0(r2)
    lfd f0, 0x60(r1)
    lwz r4, 0x10(r1)
    fsubs f2, f0, f2
    lfd f4, lbl_802797A8(r2)
    lfs f0, 0x0(r4)
    fmuls f1, f2, f1
    fmuls f1, f3, f1
    fmadd f0, f4, f1, f0
    frsp f0, f0
    stfs f0, 0x0(r4)
    b lbl_800B7CF4
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x20
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0x20(r1)
    lis r0, 0x4330
    stw r0, 0x60(r1)
    mr r30, r3
    lwz r5, 0x0(r5)
    lfd f2, lbl_80279838(r2)
    xoris r0, r5, 0x8000
    lfs f1, lbl_802797B8(r2)
    stw r0, 0x64(r1)
    lfs f3, lbl_802797B0(r2)
    lfd f0, 0x60(r1)
    lwz r4, 0xc(r1)
    fsubs f2, f0, f2
    lfd f4, lbl_802797A8(r2)
    lfs f0, 0x0(r4)
    fdivs f1, f2, f1
    fmuls f1, f3, f1
    fmadd f0, f4, f1, f0
    frsp f0, f0
    stfs f0, 0x0(r4)
    b lbl_800B7CF4
    mr r7, r30
    addi r5, r1, 0x8
    addi r6, r1, 0x20
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x20(r1)
    lis r0, 0x4330
    lwz r5, 0x8(r1)
    mr r30, r3
    lwz r4, 0x0(r4)
    stw r0, 0x60(r1)
    xoris r0, r4, 0x8000
    lfd f2, lbl_80279838(r2)
    stw r0, 0x64(r1)
    lfs f3, 0x0(r5)
    lfd f1, 0x60(r1)
    lfs f0, lbl_802797BC(r2)
    fsubs f1, f1, f2
    fmuls f1, f3, f1
    fmuls f0, f1, f0
    stfs f0, 0x0(r5)
    b lbl_800B7CF4
    lwz r3, 0x4(r30)
    extrwi. r4, r28, 8, 16
    lwz r0, 0x1cc(r31)
    clrlwi r28, r28, 24
    srwi r3, r3, 16
    addi r30, r30, 0x8
    rlwinm r0, r0, 0, 30, 28
    extsh r3, r3
    stw r0, 0x1cc(r31)
    slwi r25, r3, 4
    bne lbl_800B41F8
    lwz r4, 0x1bc(r31)
    mr r27, r25
    mr r3, r31
    bl fn_80041FC0
    cmpwi r28, 0x0
    bne lbl_800B41C4
    srawi r4, r3, 31
    xor r0, r4, r3
    subf r0, r4, r0
    cmpw r0, r25
    blt lbl_800B41AC
    li r3, 0x0
    b lbl_800B4214
lbl_800B41AC:
    lwz r0, 0x238(r31)
    mulli r0, r0, 0xb60
    srawi r0, r0, 8
    addze r0, r0
    divw r3, r25, r0
    b lbl_800B4214
lbl_800B41C4:
    srawi r4, r3, 31
    xor r0, r4, r3
    subf r0, r4, r0
    cmpw r0, r25
    bgt lbl_800B41E0
    li r3, 0x0
    b lbl_800B4214
lbl_800B41E0:
    lwz r0, 0x238(r31)
    mulli r0, r0, 0xb60
    srawi r0, r0, 8
    addze r0, r0
    divw r3, r25, r0
    b lbl_800B4214
lbl_800B41F8:
    rlwinm. r0, r4, 0, 24, 24
    mr r27, r25
    clrlwi r3, r4, 25
    beq lbl_800B4214
    lwz r0, 0x1cc(r31)
    ori r0, r0, 0x4
    stw r0, 0x1cc(r31)
lbl_800B4214:
    stw r27, 0x1fc(r31)
    slwi r0, r3, 8
    cmpwi r28, 0x0
    stw r0, 0x208(r31)
    bne lbl_800B4238
    lwz r0, 0x12c(r31)
    rlwinm r0, r0, 0, 5, 3
    stw r0, 0x12c(r31)
    b lbl_800B4244
lbl_800B4238:
    lwz r0, 0x12c(r31)
    oris r0, r0, 0x800
    stw r0, 0x12c(r31)
lbl_800B4244:
    cmpwi r3, 0x0
    beq lbl_800B425C
    lwz r0, 0x12c(r31)
    oris r0, r0, 0x2
    stw r0, 0x12c(r31)
    b lbl_800B7CF4
lbl_800B425C:
    lwz r0, 0x12c(r31)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x12c(r31)
    b lbl_800B7CF4
    extrwi r3, r28, 8, 16
    li r0, 0x0
    cmplwi r3, 0x1c
    bgt lbl_800B4588
    lis r4, jumptable_8020F178@ha
    slwi r3, r3, 2
    addi r4, r4, jumptable_8020F178@l
    lwzx r3, r4, r3
    mtctr r3
    bctr
    lwz r3, 0x24(r31)
    rlwinm. r3, r3, 0, 24, 27
    bne lbl_800B4588
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r3, 0x24(r31)
    rlwinm. r3, r3, 0, 24, 27
    beq lbl_800B4588
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r3, 0x24(r27)
    rlwinm. r3, r3, 0, 24, 27
    bne lbl_800B4588
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r3, 0x24(r27)
    rlwinm. r3, r3, 0, 24, 27
    beq lbl_800B4588
    clrlwi r0, r28, 24
    b lbl_800B4588
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r3, 0x54(r29)
    cmpwi r3, 0x0
    bne lbl_800B4588
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r3, 0x54(r29)
    cmpwi r3, 0x0
    beq lbl_800B4588
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r3, 0x24(r31)
    clrlwi. r3, r3, 28
    bne lbl_800B4588
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r3, 0x24(r31)
    clrlwi. r3, r3, 28
    beq lbl_800B4588
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r3, 0x24(r27)
    clrlwi. r3, r3, 28
    bne lbl_800B4588
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r3, 0x24(r27)
    clrlwi. r3, r3, 28
    beq lbl_800B4588
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r3, 0x24(r31)
    srawi r3, r3, 4
    addze r3, r3
    cmpwi r3, 0x3
    bne lbl_800B4588
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r3, 0x24(r27)
    srawi r3, r3, 4
    addze r3, r3
    cmpwi r3, 0x3
    bne lbl_800B4588
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r3, 0x24(r31)
    srawi r3, r3, 4
    addze r3, r3
    cmpwi r3, 0x3
    beq lbl_800B4588
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r3, 0x24(r27)
    srawi r3, r3, 4
    addze r3, r3
    cmpwi r3, 0x3
    beq lbl_800B4588
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r3, 0x24(r31)
    srawi r3, r3, 4
    addze r3, r3
    cmpwi r3, 0x3
    bne lbl_800B4588
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r3, 0x24(r27)
    srawi r3, r3, 4
    addze r3, r3
    cmpwi r3, 0x3
    bne lbl_800B4588
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r3, 0x24(r31)
    srawi r3, r3, 4
    addze r3, r3
    cmpwi r3, 0x3
    beq lbl_800B4588
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r3, 0x24(r27)
    srawi r3, r3, 4
    addze r3, r3
    cmpwi r3, 0x3
    beq lbl_800B4588
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r4, 0x24(r31)
    srawi r3, r4, 4
    addze r3, r3
    cmpwi r3, 0x3
    beq lbl_800B4460
    rlwinm. r3, r4, 0, 24, 27
    bne lbl_800B4588
lbl_800B4460:
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r4, 0x24(r27)
    srawi r3, r4, 4
    addze r3, r3
    cmpwi r3, 0x3
    beq lbl_800B4484
    rlwinm. r3, r4, 0, 24, 27
    bne lbl_800B4588
lbl_800B4484:
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r4, 0x24(r31)
    rlwinm. r3, r4, 0, 24, 27
    beq lbl_800B4588
    srawi r3, r4, 4
    addze r3, r3
    cmpwi r3, 0x3
    beq lbl_800B4588
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r4, 0x24(r27)
    rlwinm. r3, r4, 0, 24, 27
    beq lbl_800B4588
    srawi r3, r4, 4
    addze r3, r3
    cmpwi r3, 0x3
    beq lbl_800B4588
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r4, 0x24(r31)
    srawi r3, r4, 4
    addze r3, r3
    cmpwi r3, 0x3
    beq lbl_800B44F0
    clrlwi. r3, r4, 28
    bne lbl_800B4588
lbl_800B44F0:
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r4, 0x24(r27)
    srawi r3, r4, 4
    addze r3, r3
    cmpwi r3, 0x3
    beq lbl_800B4514
    clrlwi. r3, r4, 28
    bne lbl_800B4588
lbl_800B4514:
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r4, 0x24(r31)
    clrlwi. r3, r4, 28
    beq lbl_800B4588
    srawi r3, r4, 4
    addze r3, r3
    cmpwi r3, 0x3
    beq lbl_800B4588
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r4, 0x24(r27)
    clrlwi. r3, r4, 28
    beq lbl_800B4588
    srawi r3, r4, 4
    addze r3, r3
    cmpwi r3, 0x3
    beq lbl_800B4588
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r3, 0x854(r31)
    rlwinm. r3, r3, 0, 30, 30
    bne lbl_800B4588
    clrlwi r0, r28, 24
    b lbl_800B4588
    lwz r3, 0x854(r31)
    rlwinm. r3, r3, 0, 29, 29
    bne lbl_800B4588
    clrlwi r0, r28, 24
lbl_800B4588:
    add r30, r30, r0
    addi r30, r30, 0x4
    b lbl_800B7CF4
    extrwi r0, r28, 8, 16
    addi r30, r30, 0x4
    cmpwi r0, 0x3
    beq lbl_800B461C
    bge lbl_800B45C0
    cmpwi r0, 0x1
    beq lbl_800B45E4
    bge lbl_800B45F8
    cmpwi r0, 0x0
    bge lbl_800B45D0
    b lbl_800B7CF4
lbl_800B45C0:
    cmpwi r0, 0x5
    beq lbl_800B4674
    bge lbl_800B7CF4
    b lbl_800B4650
lbl_800B45D0:
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_800B7CF4
    li r30, 0x0
    b lbl_800B7CF4
lbl_800B45E4:
    lwz r0, 0x12c(r27)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_800B7CF4
    li r30, 0x0
    b lbl_800B7CF4
lbl_800B45F8:
    lwz r0, 0x12c(r31)
    andi. r0, r0, 0x28
    bne lbl_800B7CF4
    lwz r3, 0x114(r31)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_800B7CF4
    li r30, 0x0
    b lbl_800B7CF4
lbl_800B461C:
    lfs f30, 0x174(r31)
    li r4, 0x3
    lwz r3, 0x110(r31)
    bl fn_800B7D80
    lfs f1, 0x1c(r3)
    lfd f0, lbl_802797C0(r2)
    fsubs f1, f30, f1
    fadd f0, f0, f30
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    beq lbl_800B7CF4
    li r30, 0x0
    b lbl_800B7CF4
lbl_800B4650:
    lwz r0, 0x2f4(r31)
    cmpwi r0, 0x0
    beq lbl_800B7CF4
    lwz r3, 0x114(r31)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_800B7CF4
    li r30, 0x0
    b lbl_800B7CF4
lbl_800B4674:
    lwz r0, 0x12c(r31)
    andi. r0, r0, 0x28
    bne lbl_800B7CF4
    lwz r0, 0x2b4(r31)
    cmpwi r0, 0x0
    bgt lbl_800B7CF4
    li r30, 0x0
    b lbl_800B7CF4
    lfs f1, lbl_802797C8(r2)
    addi r3, r1, 0x54
    fmr f2, f1
    fmr f3, f1
    bl Set__9nlVector3Ffff
    lwz r3, 0x4(r30)
    lis r4, 0x4330
    extrwi r0, r28, 8, 16
    stw r4, 0x60(r1)
    srwi r5, r3, 16
    extsh r3, r3
    extsh r5, r5
    stw r4, 0x68(r1)
    xoris r4, r5, 0x8000
    xoris r3, r3, 0x8000
    stw r4, 0x64(r1)
    cmplwi r0, 0xe
    lfd f3, lbl_80279838(r2)
    stw r3, 0x6c(r1)
    lfd f1, 0x60(r1)
    lfd f0, 0x68(r1)
    fsubs f1, f1, f3
    lfs f2, lbl_802797B4(r2)
    fsubs f0, f0, f3
    lfs f3, lbl_802797B0(r2)
    lfd f4, lbl_802797A8(r2)
    fmuls f1, f1, f2
    fmuls f0, f0, f2
    fmuls f1, f3, f1
    fmuls f0, f3, f0
    fmul f31, f4, f1
    fmul f30, f4, f0
    frsp f31, f31
    frsp f30, f30
    bgt lbl_800B4BF0
    lis r3, jumptable_8020F13C@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020F13C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r3, 0x0
    bl fn_80062050
    lfs f0, 0xc(r3)
    li r3, 0x0
    fadds f0, f31, f0
    stfs f0, 0x54(r1)
    bl fn_80062090
    stfs f1, 0x58(r1)
    li r3, 0x0
    bl fn_80062050
    lfs f0, 0x2c(r3)
    addi r4, r1, 0x54
    fadds f0, f30, f0
    stfs f0, 0x5c(r1)
    lwz r3, 0x110(r31)
    bl fn_800655C4
    lwz r3, 0x110(r31)
    addi r4, r1, 0x54
    bl movement_set_chr
    b lbl_800B4BF0
    addi r3, r1, 0x54
    stfs f31, 0x54(r1)
    mr r5, r3
    addi r4, r31, 0x19c
    stfs f30, 0x5c(r1)
    bl fn_8007A81C
    lwz r3, 0x110(r31)
    addi r4, r1, 0x54
    bl fn_800655C4
    b lbl_800B4BF0
    stfs f31, 0x54(r1)
    addi r3, r1, 0x54
    mr r5, r3
    stfs f30, 0x5c(r1)
    lwz r4, 0x40(r31)
    addi r4, r4, 0x19c
    bl fn_8007A81C
    lwz r3, 0x110(r27)
    addi r4, r1, 0x54
    bl fn_800655C4
    b lbl_800B4BF0
    lwz r5, 0x114(r31)
    li r4, 0x3
    lwz r3, 0x110(r31)
    lwz r5, 0x4(r5)
    lfs f0, 0xa4(r5)
    fmuls f30, f30, f0
    bl fn_800B7D80
    lfs f0, 0xc(r3)
    li r4, 0x3
    stfs f0, 0x54(r1)
    lwz r3, 0x110(r31)
    bl fn_800B7D80
    lfs f0, 0x1c(r3)
    li r4, 0x3
    fadds f0, f30, f0
    stfs f0, 0x58(r1)
    lwz r3, 0x110(r31)
    bl fn_800B7D80
    lfs f1, 0x2c(r3)
    addi r4, r1, 0x54
    lfd f0, lbl_802797D0(r2)
    stfs f1, 0x5c(r1)
    fadd f0, f0, f30
    lfs f1, lbl_802797C8(r2)
    lwz r3, 0x110(r31)
    lwz r3, 0x3c(r3)
    frsp f0, f0
    stfs f1, 0xb8(r3)
    lwz r3, 0x110(r31)
    lwz r3, 0x3c(r3)
    stfs f1, 0xbc(r3)
    lwz r3, 0x110(r31)
    lwz r3, 0x3c(r3)
    stfs f0, 0xc0(r3)
    lwz r3, 0x110(r31)
    lwz r3, 0x3c(r3)
    stfs f1, 0x220(r3)
    lwz r3, 0x110(r31)
    lwz r3, 0x3c(r3)
    stfs f1, 0x224(r3)
    lwz r3, 0x110(r31)
    lwz r3, 0x3c(r3)
    stfs f1, 0x228(r3)
    lwz r3, 0x114(r31)
    lwz r3, 0x4(r3)
    stfs f1, 0xc0(r3)
    lwz r3, 0x114(r31)
    lwz r3, 0x4(r3)
    stfs f1, 0xc4(r3)
    lwz r3, 0x114(r31)
    lwz r3, 0x4(r3)
    stfs f0, 0xc8(r3)
    lwz r3, 0x114(r31)
    lwz r3, 0x4(r3)
    stfs f1, 0x200(r3)
    lwz r3, 0x114(r31)
    lwz r3, 0x4(r3)
    stfs f1, 0x204(r3)
    lwz r3, 0x114(r31)
    lwz r3, 0x4(r3)
    stfs f1, 0x208(r3)
    lwz r3, 0x110(r31)
    bl fn_800655C4
    b lbl_800B4BF0
    addi r3, r1, 0x54
    addi r4, r31, 0x19c
    bl dJointSetCharacterNoMotionDirection
    lfs f1, 0x1a0(r31)
    fneg f0, f31
    lfs f3, 0x174(r31)
    lfs f2, lbl_802797D8(r2)
    fsubs f1, f1, f3
    fadds f1, f2, f1
    fcmpo cr0, f1, f0
    bge lbl_800B4BF0
    fsubs f0, f3, f31
    addi r4, r1, 0x54
    stfs f0, 0x58(r1)
    lwz r3, 0x110(r31)
    bl fn_800655C4
    b lbl_800B4BF0
    addi r3, r1, 0x54
    addi r4, r31, 0x19c
    bl dJointSetCharacterNoMotionDirection
    lfs f0, 0x174(r31)
    addi r4, r1, 0x54
    fsubs f0, f0, f31
    stfs f0, 0x58(r1)
    lwz r3, 0x110(r31)
    bl fn_800655C4
    b lbl_800B4BF0
    addi r3, r1, 0x54
    addi r4, r31, 0x178
    bl dJointSetCharacterNoMotionDirection
    lfs f0, 0x58(r1)
    addi r4, r1, 0x54
    fsubs f0, f0, f31
    stfs f0, 0x58(r1)
    lwz r3, 0x110(r31)
    bl fn_800655C4
    b lbl_800B4BF0
    addi r3, r1, 0x54
    addi r4, r31, 0x19c
    bl dJointSetCharacterNoMotionDirection
    lwz r3, 0x110(r31)
    li r4, 0x3
    bl fn_800B7D80
    lfs f0, 0xc(r3)
    li r4, 0x3
    stfs f0, 0x54(r1)
    lwz r3, 0x110(r31)
    bl fn_800B7D80
    lfs f0, 0x2c(r3)
    addi r4, r1, 0x54
    stfs f0, 0x5c(r1)
    lwz r3, 0x110(r31)
    bl fn_800655C4
    b lbl_800B4BF0
    lwz r4, 0x1b0(r31)
    slwi r0, r5, 4
    addi r3, r1, 0x54
    lwz r7, lbl_8027703C(r13)
    add r0, r4, r0
    addi r4, r31, 0x19c
    neg r6, r0
    mr r5, r3
    addi r0, r6, 0x2
    srawi r6, r0, 2
    addi r6, r6, 0x1000
    rlwinm r0, r0, 0, 16, 29
    rlwinm r6, r6, 2, 16, 29
    lfsx f0, r7, r6
    fmuls f0, f30, f0
    stfs f0, 0x54(r1)
    lfsx f0, r7, r0
    fneg f0, f0
    fmuls f0, f30, f0
    stfs f0, 0x5c(r1)
    bl fn_8007A81C
    lwz r3, 0x110(r31)
    addi r4, r1, 0x54
    bl fn_800655C4
    b lbl_800B4BF0
    addi r3, r1, 0x54
    addi r4, r31, 0x19c
    bl dJointSetCharacterNoMotionDirection
    lfs f0, 0x174(r31)
    addi r4, r1, 0x54
    fsubs f0, f0, f31
    stfs f0, 0x58(r1)
    lwz r3, 0x110(r31)
    bl fn_800655C4
    b lbl_800B4BF0
    lwz r0, 0x1b4(r31)
    slwi r4, r5, 4
    addi r3, r1, 0x54
    lwz r6, 0x1b0(r31)
    add r4, r0, r4
    lwz r7, lbl_8027703C(r13)
    addi r0, r4, 0x2
    mr r5, r3
    add r6, r6, r0
    addi r4, r31, 0x19c
    rlwinm r0, r6, 0, 16, 29
    lfsx f0, r7, r0
    srawi r6, r6, 2
    addi r0, r6, 0x1000
    fneg f0, f0
    rlwinm r0, r0, 2, 16, 29
    fmuls f0, f30, f0
    stfs f0, 0x54(r1)
    lfsx f0, r7, r0
    fmuls f0, f30, f0
    stfs f0, 0x5c(r1)
    bl fn_8007A81C
    lwz r3, 0x110(r31)
    addi r4, r1, 0x54
    bl fn_800655C4
    b lbl_800B4BF0
    lwz r3, 0x974(r31)
    lwz r3, 0x4(r3)
    cmplwi r3, 0x0
    beq lbl_800B4BF0
    lwz r3, 0x0(r3)
    addi r4, r1, 0x54
    lwz r3, 0x110(r3)
    bl movement_set_chr
    lfs f1, 0x54(r1)
    addi r4, r1, 0x54
    lfs f0, 0x5c(r1)
    fadds f1, f1, f31
    fadds f0, f0, f30
    stfs f1, 0x54(r1)
    stfs f0, 0x5c(r1)
    lwz r3, 0x110(r31)
    bl fn_800655C4
    b lbl_800B4BF0
    lwz r3, 0x974(r31)
    lwz r3, 0x8(r3)
    cmplwi r3, 0x0
    beq lbl_800B4BF0
    lwz r3, 0x0(r3)
    addi r4, r1, 0x54
    lwz r3, 0x110(r3)
    bl movement_set_chr
    lfs f1, 0x54(r1)
    addi r4, r1, 0x54
    lfs f0, 0x5c(r1)
    fadds f1, f1, f31
    fadds f0, f0, f30
    stfs f1, 0x54(r1)
    stfs f0, 0x5c(r1)
    lwz r3, 0x110(r31)
    bl fn_800655C4
    b lbl_800B4BF0
    lwz r3, 0x974(r31)
    lwz r25, 0x8(r3)
    cmplwi r25, 0x0
    beq lbl_800B4BF0
    lwz r3, 0x110(r31)
    addi r4, r1, 0x54
    bl movement_set_chr
    lfs f1, 0x54(r1)
    addi r4, r1, 0x54
    lfs f0, 0x5c(r1)
    fadds f1, f1, f31
    fadds f0, f0, f30
    stfs f1, 0x54(r1)
    stfs f0, 0x5c(r1)
    lwz r3, 0x0(r25)
    lwz r3, 0x110(r3)
    bl fn_800655C4
    lwz r4, 0x0(r25)
    lwz r3, 0x110(r4)
    addi r4, r4, 0x19c
    bl movement_set_chr
    addi r3, r30, 0x8
    b lbl_800B7CF8
    lwz r25, 0x110(r31)
    cmplwi r25, 0x0
    lwz r26, 0x124(r25)
    beq lbl_800B4BF0
    cmplwi r26, 0x0
    beq lbl_800B4BF0
    lwz r0, 0x0(r25)
    mr r3, r25
    addi r4, r1, 0x48
    oris r0, r0, 0x8
    stw r0, 0x0(r26)
    bl movement_set_chr
    mr r3, r26
    addi r4, r1, 0x48
    bl fn_800655C4
    mr r3, r25
    bl fn_800654B4
    mr r0, r3
    mr r3, r26
    mr r4, r0
    bl fn_8006593C
    addi r3, r30, 0x8
    b lbl_800B7CF8
lbl_800B4BF0:
    lwz r3, 0x110(r31)
    addi r4, r31, 0x19c
    bl movement_set_chr
    addi r30, r30, 0x8
    b lbl_800B7CF4
    lwz r3, 0x128(r31)
    extrwi r28, r28, 8, 16
    lwz r26, 0x1bc(r31)
    rlwinm. r0, r3, 0, 1, 1
    beq lbl_800B4C2C
    lwz r0, 0x954(r31)
    cmplwi r0, 0x0
    beq lbl_800B4C2C
    mr r25, r0
    b lbl_800B4C88
lbl_800B4C2C:
    rlwinm. r0, r3, 0, 11, 11
    beq lbl_800B4C48
    lwz r0, 0x958(r31)
    cmplwi r0, 0x0
    beq lbl_800B4C48
    mr r25, r0
    b lbl_800B4C88
lbl_800B4C48:
    lwz r0, 0x150(r31)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_800B4C84
    lwz r3, 0x974(r31)
    lwz r3, 0x4(r3)
    cmplwi r3, 0x0
    beq lbl_800B4C88
    lwz r4, 0x0(r3)
    mr r3, r31
    li r5, 0x0
    lwz r4, 0x40(r4)
    mr r25, r4
    bl fn_80041790
    mr r26, r3
    b lbl_800B4C88
lbl_800B4C84:
    mr r25, r27
lbl_800B4C88:
    lwz r3, 0x110(r31)
    bl fn_800654B4
    stw r3, 0x1b0(r31)
    mr r3, r31
    lwz r4, 0x1b0(r31)
    bl fn_80041FF8
    stw r3, 0x1ac(r31)
    cmplwi r28, 0x11
    lwz r0, 0x4(r30)
    srwi r0, r0, 16
    extsh r0, r0
    slwi r27, r0, 4
    bgt lbl_800B5018
    lis r3, jumptable_8020F0F4@ha
    slwi r0, r28, 2
    addi r3, r3, jumptable_8020F0F4@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r4, 0x1ac(r31)
    lwz r0, 0x1b0(r31)
    lwz r3, 0x110(r31)
    subf r0, r4, r0
    subf r4, r0, r27
    bl fn_8006593C
    b lbl_800B5018
    lwz r4, 0x1ac(r31)
    lwz r0, 0x1b0(r31)
    add r5, r4, r27
    lwz r3, 0x110(r31)
    subf r0, r4, r0
    subf r4, r0, r5
    bl fn_8006593C
    b lbl_800B5018
    lwz r0, 0x1b0(r25)
    lwz r5, 0x1ac(r31)
    lwz r4, 0x1b0(r31)
    subf r0, r27, r0
    lwz r3, 0x110(r31)
    subf r4, r5, r4
    subf r4, r4, r0
    bl fn_8006593C
    b lbl_800B5018
    lwz r5, 0x1b0(r31)
    lwz r0, 0x1ac(r31)
    add r4, r5, r26
    lwz r3, 0x110(r31)
    subf r4, r27, r4
    subf r0, r0, r5
    subf r4, r0, r4
    bl fn_8006593C
    b lbl_800B5018
    lwz r3, 0x1f0(r31)
    lwz r5, 0x1ac(r31)
    addis r3, r3, 0x1
    lwz r4, 0x1b0(r31)
    addi r0, r3, -0x8000
    lwz r3, 0x110(r31)
    subf r4, r5, r4
    subf r0, r27, r0
    subf r4, r4, r0
    bl fn_8006593C
    b lbl_800B5018
    lwz r5, 0x1b0(r31)
    lwz r3, 0x1b4(r31)
    lwz r0, 0x1ac(r31)
    add r4, r5, r3
    lwz r3, 0x110(r31)
    subf r4, r27, r4
    subf r0, r0, r5
    subf r4, r0, r4
    bl fn_8006593C
    b lbl_800B5018
    addi r3, r31, 0x188
    bl MATH_vec_zx_atan2
    lwz r4, 0x1ac(r31)
    add r5, r3, r27
    lwz r0, 0x1b0(r31)
    subi r5, r5, 0x4000
    lwz r3, 0x110(r31)
    subf r0, r4, r0
    subf r4, r0, r5
    bl fn_8006593C
    b lbl_800B5018
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 11, 11
    bne lbl_800B5018
    neg r0, r27
    lwz r4, 0x1b0(r31)
    cmpw r26, r0
    bge lbl_800B4DFC
    subf r5, r27, r4
    b lbl_800B4E10
lbl_800B4DFC:
    cmpw r26, r27
    ble lbl_800B4E0C
    add r5, r4, r27
    b lbl_800B4E10
lbl_800B4E0C:
    add r5, r4, r26
lbl_800B4E10:
    lwz r0, 0x1ac(r31)
    lwz r3, 0x110(r31)
    subf r0, r0, r4
    subf r4, r0, r5
    bl fn_8006593C
    b lbl_800B5018
    lwz r3, 0x110(r31)
    li r4, 0x3
    bl fn_800B7D80
    lfs f0, 0xc(r3)
    li r4, 0x3
    stfs f0, 0x3c(r1)
    lfs f0, 0x1a0(r31)
    stfs f0, 0x40(r1)
    lwz r3, 0x110(r31)
    bl fn_800B7D80
    lfs f0, 0x2c(r3)
    addi r4, r1, 0x3c
    stfs f0, 0x44(r1)
    lwz r3, 0x110(r31)
    bl fn_800655C4
    lwz r3, 0x110(r31)
    addi r4, r31, 0x19c
    bl movement_set_chr
    lwz r3, 0x1f0(r31)
    lwz r5, 0x1ac(r31)
    addis r3, r3, 0x1
    lwz r4, 0x1b0(r31)
    addi r0, r3, -0x8000
    lwz r3, 0x110(r31)
    subf r4, r5, r4
    subf r0, r27, r0
    subf r4, r4, r0
    bl fn_8006593C
    b lbl_800B5018
    lwz r4, 0x1ac(r31)
    lwz r0, 0x1b0(r31)
    subf r5, r27, r4
    lwz r3, 0x110(r31)
    subf r0, r4, r0
    subf r4, r0, r5
    bl fn_8006593C
    b lbl_800B5018
    lwz r3, 0x110(r31)
    mr r4, r27
    bl correct_forward_movement_towards_opponent
    b lbl_800B5018
    lwz r3, 0x974(r31)
    lwz r3, 0x4(r3)
    cmplwi r3, 0x0
    beq lbl_800B5018
    lwz r3, 0x0(r3)
    lwz r4, 0x1b0(r3)
    bl fn_80041FF8
    lwz r4, 0x1ac(r31)
    subf r5, r27, r3
    lwz r0, 0x1b0(r31)
    lwz r3, 0x110(r31)
    subf r0, r4, r0
    subf r4, r0, r5
    bl fn_8006593C
    b lbl_800B5018
    lwz r3, 0x974(r31)
    lwz r3, 0x8(r3)
    cmplwi r3, 0x0
    beq lbl_800B5018
    lwz r3, 0x0(r3)
    lwz r4, 0x1b0(r3)
    bl fn_80041FF8
    lwz r4, 0x1ac(r31)
    subf r5, r27, r3
    lwz r0, 0x1b0(r31)
    lwz r3, 0x110(r31)
    subf r0, r4, r0
    subf r4, r0, r5
    bl fn_8006593C
    b lbl_800B5018
    lwz r4, 0x95c(r31)
    cmplwi r4, 0x0
    beq lbl_800B5018
    mr r3, r31
    li r5, 0x0
    bl fn_8004189C
    lwz r5, 0x1b0(r31)
    lwz r0, 0x1ac(r31)
    add r4, r5, r3
    lwz r3, 0x110(r31)
    subf r4, r27, r4
    subf r0, r0, r5
    subf r4, r0, r4
    bl fn_8006593C
    b lbl_800B5018
    lwz r4, 0x954(r31)
    cmplwi r4, 0x0
    beq lbl_800B5018
    mr r3, r31
    li r5, 0x0
    bl fn_8004189C
    lwz r5, 0x1b0(r31)
    lwz r0, 0x1ac(r31)
    add r4, r5, r3
    lwz r3, 0x110(r31)
    subf r4, r27, r4
    subf r0, r0, r5
    subf r4, r0, r4
    bl fn_8006593C
    b lbl_800B5018
    lwz r4, 0x958(r31)
    cmplwi r4, 0x0
    beq lbl_800B5018
    mr r3, r31
    li r5, 0x0
    bl fn_8004189C
    lwz r5, 0x1b0(r31)
    lwz r0, 0x1ac(r31)
    add r4, r5, r3
    lwz r3, 0x110(r31)
    subf r4, r27, r4
    subf r0, r0, r5
    subf r4, r0, r4
    bl fn_8006593C
    b lbl_800B5018
    lwz r4, 0x1b0(r31)
    mr r3, r31
    bl fn_80041FF8
    subf r0, r27, r3
    addi r3, r30, 0x8
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF8
lbl_800B5018:
    lwz r3, 0x110(r31)
    bl fn_800654B4
    stw r3, 0x1b0(r31)
    mr r3, r31
    lwz r4, 0x1b0(r31)
    bl fn_80041FF8
    stw r3, 0x1ac(r31)
    addi r30, r30, 0x8
    b lbl_800B7CF4
    lwz r4, 0x128(r31)
    srwi r0, r28, 8
    extsb r3, r0
    rlwinm. r0, r4, 0, 1, 1
    beq lbl_800B5064
    lwz r0, 0x954(r31)
    cmplwi r0, 0x0
    beq lbl_800B5064
    mr r5, r0
    b lbl_800B5084
lbl_800B5064:
    rlwinm. r0, r4, 0, 11, 11
    beq lbl_800B5080
    lwz r0, 0x958(r31)
    cmplwi r0, 0x0
    beq lbl_800B5080
    mr r5, r0
    b lbl_800B5084
lbl_800B5080:
    mr r5, r27
lbl_800B5084:
    cmpwi r3, -0x3
    addi r30, r30, 0x4
    beq lbl_800B5094
    b lbl_800B7CF4
lbl_800B5094:
    lwz r4, 0x114(r31)
    li r0, -0x205
    lwz r3, 0x0(r4)
    and r0, r3, r0
    stw r0, 0x0(r4)
    lwz r3, 0x114(r5)
    lwz r4, 0x114(r31)
    lwz r0, 0x0(r3)
    lwz r3, 0x0(r4)
    andi. r0, r0, 0x204
    or r0, r3, r0
    stw r0, 0x0(r4)
    lwz r3, 0x114(r31)
    bl animation_parse
    b lbl_800B7CF4
    srwi r0, r28, 8
    lwz r3, 0x4(r30)
    extsb r0, r0
    cmplwi r0, 0x6
    srwi r3, r3, 16
    extsh r4, r3
    bgt lbl_800B5178
    lis r3, jumptable_8020F0D8@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020F0D8@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r0, 0x2dc(r31)
    cmpwi r0, 0x0
    blt lbl_800B5178
    li r0, 0xf00
    stw r0, 0x2dc(r31)
    b lbl_800B5178
    slwi r0, r4, 8
    stw r0, 0x2f0(r31)
    b lbl_800B5178
    slwi r0, r4, 8
    stw r0, 0x2f4(r31)
    b lbl_800B5178
    slwi r0, r4, 8
    stw r0, 0x2e8(r31)
    b lbl_800B5178
    slwi r0, r4, 8
    stw r0, 0x2f8(r31)
    b lbl_800B5178
    lwz r0, 0x2dc(r31)
    cmpwi r0, 0x0
    blt lbl_800B5178
    slwi r0, r4, 8
    stw r0, 0x2dc(r31)
    b lbl_800B5178
    lwz r0, 0x2dc(r31)
    cmpwi r0, 0x0
    blt lbl_800B5178
    slwi r0, r4, 8
    stw r0, 0x2e0(r31)
lbl_800B5178:
    addi r30, r30, 0x8
    b lbl_800B7CF4
    lwz r3, 0x4(r30)
    srwi r0, r28, 8
    lwz r6, 0x128(r31)
    extsb r5, r0
    srwi r3, r3, 16
    extsh r3, r3
    rlwinm. r0, r6, 0, 1, 1
    mr r4, r3
    beq lbl_800B51B8
    lwz r0, 0x954(r31)
    cmplwi r0, 0x0
    beq lbl_800B51B8
    mr r27, r0
    b lbl_800B51D0
lbl_800B51B8:
    rlwinm. r0, r6, 0, 11, 11
    beq lbl_800B51D0
    lwz r0, 0x958(r31)
    cmplwi r0, 0x0
    beq lbl_800B51D0
    mr r27, r0
lbl_800B51D0:
    cmpwi r5, 0x2
    beq lbl_800B5368
    bge lbl_800B51EC
    cmpwi r5, 0x0
    beq lbl_800B51F8
    bge lbl_800B52B8
    b lbl_800B553C
lbl_800B51EC:
    cmpwi r5, 0x4
    bge lbl_800B553C
    b lbl_800B54F8
lbl_800B51F8:
    lwz r3, 0x2e8(r31)
    addi r0, r3, 0x200
    stw r0, 0x2e8(r31)
    lwz r3, 0x260(r31)
    lwz r4, 0x280(r31)
    lwz r0, 0x27c(r31)
    add r3, r3, r4
    cmpw r3, r0
    bgt lbl_800B553C
    cmpwi r4, 0x0
    beq lbl_800B5228
    stw r4, 0x288(r31)
lbl_800B5228:
    lwz r5, 0x288(r31)
    lis r3, 0x6666
    lwz r0, 0x2dc(r31)
    addi r6, r3, 0x6667
    srawi r4, r5, 31
    xor r3, r4, r5
    cmpwi r0, 0x0
    subf r3, r4, r3
    mulli r0, r3, 0x3
    mulhw r0, r6, r0
    srawi r0, r0, 2
    srwi r3, r0, 31
    add r4, r0, r3
    blt lbl_800B5268
    li r0, 0xf00
    stw r0, 0x2dc(r31)
lbl_800B5268:
    lwz r5, 0x2e0(r31)
    cmpwi r5, 0x0
    blt lbl_800B5288
    lwz r3, 0x2dc(r31)
    li r0, 0x0
    add r3, r3, r5
    stw r3, 0x2dc(r31)
    stw r0, 0x2e0(r31)
lbl_800B5288:
    mr r3, r31
    bl damage_multiplier
    lwz r4, 0x260(r31)
    lwz r0, 0x280(r31)
    lwz r5, 0x27c(r31)
    add r0, r4, r0
    cmpw r0, r5
    ble lbl_800B553C
    mr r3, r31
    subf r4, r4, r5
    bl fn_8003E1B8
    b lbl_800B553C
lbl_800B52B8:
    lwz r3, 0x260(r31)
    lwz r4, 0x280(r31)
    lwz r0, 0x27c(r31)
    add r3, r3, r4
    cmpw r3, r0
    bgt lbl_800B553C
    cmpwi r4, 0x0
    beq lbl_800B52DC
    stw r4, 0x288(r31)
lbl_800B52DC:
    lwz r5, 0x288(r31)
    lis r3, 0x6666
    lwz r0, 0x2dc(r31)
    addi r6, r3, 0x6667
    srawi r4, r5, 31
    xor r3, r4, r5
    cmpwi r0, 0x0
    subf r3, r4, r3
    mulhw r0, r6, r3
    srawi r0, r0, 2
    srwi r3, r0, 31
    add r4, r0, r3
    blt lbl_800B5318
    li r0, 0xf00
    stw r0, 0x2dc(r31)
lbl_800B5318:
    lwz r5, 0x2e0(r31)
    cmpwi r5, 0x0
    blt lbl_800B5338
    lwz r3, 0x2dc(r31)
    li r0, 0x0
    add r3, r3, r5
    stw r3, 0x2dc(r31)
    stw r0, 0x2e0(r31)
lbl_800B5338:
    mr r3, r31
    bl damage_multiplier
    lwz r4, 0x260(r31)
    lwz r0, 0x280(r31)
    lwz r5, 0x27c(r31)
    add r0, r4, r0
    cmpw r0, r5
    ble lbl_800B553C
    mr r3, r31
    subf r4, r4, r5
    bl fn_8003E1B8
    b lbl_800B553C
lbl_800B5368:
    lwz r3, 0x2bc(r27)
    lwz r0, 0x284(r31)
    mullw r5, r3, r4
    add r5, r5, r0
    clrlwi r0, r5, 25
    stw r0, 0x284(r31)
    lwz r0, 0x2dc(r31)
    cmpwi r0, 0x0
    blt lbl_800B5394
    li r0, 0xf00
    stw r0, 0x2dc(r31)
lbl_800B5394:
    lwz r4, 0x2e0(r31)
    cmpwi r4, 0x0
    blt lbl_800B53B4
    lwz r3, 0x2dc(r31)
    li r0, 0x0
    add r3, r3, r4
    stw r3, 0x2dc(r31)
    stw r0, 0x2e0(r31)
lbl_800B53B4:
    li r0, 0x0
    srawi r28, r5, 7
    stw r0, 0x2e8(r31)
    mr r3, r31
    mr r4, r28
    bl damage_multiplier
    stw r28, 0x288(r31)
    stw r27, 0x95c(r31)
    lwz r0, 0x2c0(r27)
    stw r0, 0x88c(r31)
    lwz r3, 0x1b0(r27)
    lwz r0, 0x2b8(r27)
    add r0, r3, r0
    stw r0, 0x890(r31)
    lwz r3, 0x138(r27)
    rlwinm. r0, r3, 0, 30, 30
    bne lbl_800B543C
    rlwinm. r0, r3, 0, 18, 18
    bne lbl_800B543C
    mulli r4, r28, 0x3c
    lis r0, 0x4330
    stw r0, 0x68(r1)
    mr r3, r27
    lfd f1, lbl_80279838(r2)
    xoris r0, r4, 0x8000
    stw r0, 0x6c(r1)
    lfd f2, lbl_802797E0(r2)
    lfd f0, 0x68(r1)
    fsub f0, f0, f1
    fmul f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x60(r1)
    lwz r4, 0x64(r1)
    bl fn_8003F4D4
lbl_800B543C:
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_800B5454
    lwz r0, 0x150(r31)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_800B5498
lbl_800B5454:
    mulli r4, r28, 0x3c
    lis r0, 0x4330
    stw r0, 0x68(r1)
    mr r3, r31
    lfd f1, lbl_80279838(r2)
    xoris r0, r4, 0x8000
    stw r0, 0x6c(r1)
    lfd f2, lbl_802797E8(r2)
    lfd f0, 0x68(r1)
    lfd f3, lbl_802797E0(r2)
    fsub f0, f0, f1
    fmul f0, f2, f0
    fmul f0, f3, f0
    fctiwz f0, f0
    stfd f0, 0x60(r1)
    lwz r4, 0x64(r1)
    bl fn_8003F4D4
lbl_800B5498:
    mr r3, r27
    mr r4, r31
    mr r5, r28
    li r6, 0x2
    bl fn_8003D744
    lwz r0, 0x154(r27)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_800B553C
    xoris r3, r28, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    mr r3, r27
    lfd f1, lbl_80279838(r2)
    stw r0, 0x68(r1)
    lfs f2, lbl_802797F0(r2)
    lfd f0, 0x68(r1)
    fsubs f0, f0, f1
    fmuls f0, f2, f0
    fneg f0, f0
    fctiwz f0, f0
    stfd f0, 0x60(r1)
    lwz r4, 0x64(r1)
    bl damage_multiplier
    b lbl_800B553C
lbl_800B54F8:
    lwz r0, 0x2dc(r31)
    cmpwi r0, 0x0
    blt lbl_800B550C
    li r0, 0xf00
    stw r0, 0x2dc(r31)
lbl_800B550C:
    lwz r5, 0x2e0(r31)
    cmpwi r5, 0x0
    blt lbl_800B552C
    lwz r3, 0x2dc(r31)
    li r0, 0x0
    add r3, r3, r5
    stw r3, 0x2dc(r31)
    stw r0, 0x2e0(r31)
lbl_800B552C:
    li r0, 0x0
    mr r3, r31
    stw r0, 0x2e8(r31)
    bl damage_multiplier
lbl_800B553C:
    addi r30, r30, 0x8
    b lbl_800B7CF4
    srwi r0, r28, 8
    lwz r3, 0x4(r30)
    extsb r0, r0
    cmplwi r0, 0x7
    srwi r3, r3, 16
    extsh r4, r3
    bgt lbl_800B56E0
    lis r3, jumptable_8020F0B8@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020F0B8@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    xoris r3, r4, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    lfd f2, lbl_80279838(r2)
    stw r0, 0x68(r1)
    lfs f3, 0x1f4(r31)
    lfd f1, 0x68(r1)
    lfs f0, lbl_802797BC(r2)
    fsubs f1, f1, f2
    fmuls f1, f3, f1
    fmuls f0, f1, f0
    stfs f0, 0x1f4(r31)
    b lbl_800B56E0
    xoris r3, r4, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    lfd f2, lbl_80279838(r2)
    stw r0, 0x68(r1)
    lfs f3, 0x1f4(r27)
    lfd f1, 0x68(r1)
    lfs f0, lbl_802797BC(r2)
    fsubs f1, f1, f2
    fmuls f1, f3, f1
    fmuls f0, f1, f0
    stfs f0, 0x1f4(r27)
    b lbl_800B56E0
    lwz r3, 0x1b0(r31)
    slwi r0, r4, 4
    add r0, r3, r0
    stw r0, 0x1f0(r31)
    b lbl_800B56E0
    lwz r3, 0x1b4(r31)
    slwi r0, r4, 4
    lwz r4, 0x1b0(r31)
    add r0, r3, r0
    add r0, r4, r0
    stw r0, 0x1f0(r31)
    b lbl_800B56E0
    xoris r3, r4, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    lfd f2, lbl_80279838(r2)
    stw r0, 0x68(r1)
    lfs f0, lbl_802797BC(r2)
    lfd f1, 0x68(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfs f0, 0x1f8(r31)
    lfs f1, 0x1e8(r31)
    bl fn_800B7D74
    lfs f2, 0x1f4(r31)
    lfs f0, lbl_802797C8(r2)
    fadds f1, f2, f1
    stfs f1, 0x1f4(r31)
    stfs f0, 0x1e8(r31)
    b lbl_800B56E0
    xoris r3, r4, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    lfd f2, lbl_80279838(r2)
    stw r0, 0x68(r1)
    lfs f0, lbl_802797BC(r2)
    lfd f1, 0x68(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    stfs f0, 0x1f8(r31)
    b lbl_800B56E0
    xoris r3, r4, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    lfd f2, lbl_80279838(r2)
    stw r0, 0x68(r1)
    lfs f3, 0x1b8(r31)
    lfd f1, 0x68(r1)
    lfs f0, lbl_802797BC(r2)
    fsubs f1, f1, f2
    fmuls f1, f3, f1
    fmuls f0, f1, f0
    stfs f0, 0x1f4(r31)
    b lbl_800B56E0
    xoris r3, r4, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    lfd f1, lbl_80279838(r2)
    stw r0, 0x68(r1)
    lfs f2, 0x1b8(r31)
    lfd f0, 0x68(r1)
    fsubs f0, f0, f1
    fdivs f0, f2, f0
    stfs f0, 0x1f4(r31)
lbl_800B56E0:
    addi r30, r30, 0x8
    b lbl_800B7CF4
    extsb. r0, r28
    srwi r0, r28, 8
    mr r6, r31
    extsb r5, r0
    beq lbl_800B5700
    mr r6, r27
lbl_800B5700:
    lwz r0, 0x4(r30)
    cmplwi r5, 0x9
    srwi r0, r0, 16
    extsh r4, r0
    bgt lbl_800B58E4
    lis r3, jumptable_8020F090@ha
    slwi r0, r5, 2
    addi r3, r3, jumptable_8020F090@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    neg r3, r4
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x68(r1)
    lfd f2, lbl_80279838(r2)
    stw r3, 0x6c(r1)
    lfs f1, lbl_802797B4(r2)
    lfd f0, 0x68(r1)
    lfs f3, lbl_802797B0(r2)
    fsubs f2, f0, f2
    lfd f4, lbl_802797A8(r2)
    lfs f0, 0x1a0(r6)
    lfd f5, lbl_802797F8(r2)
    fmuls f1, f2, f1
    fmuls f1, f3, f1
    fmsub f0, f4, f1, f0
    fmul f0, f5, f0
    fctiwz f0, f0
    stfd f0, 0x60(r1)
    lwz r0, 0x64(r1)
    stw r0, 0x54(r29)
    b lbl_800B58E4
    neg r3, r4
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x68(r1)
    lfd f2, lbl_80279838(r2)
    stw r3, 0x6c(r1)
    lfs f1, lbl_802797B8(r2)
    lfd f0, 0x68(r1)
    lfs f3, lbl_802797B0(r2)
    fsubs f2, f0, f2
    lfd f4, lbl_802797A8(r2)
    lfs f0, 0x1dc(r6)
    lfd f5, lbl_802797F8(r2)
    fdivs f1, f2, f1
    fmuls f1, f3, f1
    fmsub f0, f4, f1, f0
    fmul f0, f5, f0
    fctiwz f0, f0
    stfd f0, 0x60(r1)
    lwz r0, 0x64(r1)
    stw r0, 0x54(r29)
    b lbl_800B58E4
    lwz r0, 0x23c(r6)
    subf r0, r4, r0
    stw r0, 0x54(r29)
    b lbl_800B58E4
    lwz r3, 0x114(r6)
    lwz r0, 0x20(r3)
    subf r0, r4, r0
    stw r0, 0x54(r29)
    b lbl_800B58E4
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    lwz r0, 0x20(r3)
    subf r0, r4, r0
    stw r0, 0x54(r29)
    b lbl_800B58E4
    xoris r3, r4, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    lfd f2, lbl_80279838(r2)
    stw r0, 0x68(r1)
    lfs f1, lbl_802797B8(r2)
    lfd f0, 0x68(r1)
    lfs f3, lbl_802797B0(r2)
    fsubs f2, f0, f2
    lfd f4, lbl_802797A8(r2)
    lfs f0, 0x1e8(r6)
    lfd f5, lbl_802797F8(r2)
    fdivs f1, f2, f1
    fmuls f1, f3, f1
    fnmsub f0, f4, f1, f0
    fmul f0, f5, f0
    fctiwz f0, f0
    stfd f0, 0x60(r1)
    lwz r0, 0x64(r1)
    stw r0, 0x54(r29)
    b lbl_800B58E4
    lwz r3, 0x114(r6)
    lwz r0, 0x0(r3)
    rlwinm r0, r0, 0, 29, 29
    stw r0, 0x54(r29)
    b lbl_800B58E4
    lwz r0, 0x2f4(r6)
    subf r0, r4, r0
    stw r0, 0x54(r29)
    b lbl_800B58E4
    xoris r3, r4, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    lfd f2, lbl_80279838(r2)
    stw r0, 0x68(r1)
    lfs f1, lbl_802797B4(r2)
    lfd f0, 0x68(r1)
    lfs f3, lbl_802797B0(r2)
    fsubs f2, f0, f2
    lfd f4, lbl_802797A8(r2)
    lfs f0, 0x1c4(r6)
    lfd f5, lbl_802797F8(r2)
    fmuls f1, f2, f1
    fmuls f1, f3, f1
    fnmsub f0, f4, f1, f0
    fmul f0, f5, f0
    fctiwz f0, f0
    stfd f0, 0x60(r1)
    lwz r0, 0x64(r1)
    stw r0, 0x54(r29)
lbl_800B58E4:
    addi r30, r30, 0x8
    b lbl_800B7CF4
    extsb r0, r28
    srwi r3, r28, 8
    cmpwi r0, 0x2
    mr r25, r31
    extsb r4, r3
    beq lbl_800B5928
    bge lbl_800B5914
    cmpwi r0, 0x1
    bge lbl_800B5920
    b lbl_800B595C
lbl_800B5914:
    cmpwi r0, 0x4
    bge lbl_800B595C
    b lbl_800B5944
lbl_800B5920:
    mr r25, r27
    b lbl_800B595C
lbl_800B5928:
    lwz r0, 0x95c(r31)
    cmplwi r0, 0x0
    beq lbl_800B593C
    mr r25, r0
    b lbl_800B595C
lbl_800B593C:
    mr r25, r27
    b lbl_800B595C
lbl_800B5944:
    lwz r0, 0x960(r31)
    cmplwi r0, 0x0
    beq lbl_800B5958
    mr r25, r0
    b lbl_800B595C
lbl_800B5958:
    mr r25, r27
lbl_800B595C:
    cmplwi r4, 0x6
    addi r30, r30, 0x4
    bgt lbl_800B7CF4
    lis r3, jumptable_8020F074@ha
    slwi r0, r4, 2
    addi r3, r3, jumptable_8020F074@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r0, 0x0
    li r4, 0x3
    stw r0, 0x54(r29)
    lwz r3, 0x110(r25)
    bl fn_800B7D80
    lfd f1, lbl_80279800(r2)
    lfs f0, 0x174(r31)
    lfs f2, 0x1c(r3)
    fadd f0, f1, f0
    fcmpo cr0, f2, f0
    bgt lbl_800B7CF4
    lwz r0, 0x12c(r25)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_800B7CF4
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    li r0, 0x0
    li r4, 0x3
    stw r0, 0x54(r29)
    lwz r3, 0x110(r25)
    bl fn_800B7D80
    lfd f1, lbl_80279800(r2)
    lfs f0, 0x174(r31)
    lfs f2, 0x1c(r3)
    fadd f0, f1, f0
    fcmpo cr0, f2, f0
    bgt lbl_800B7CF4
    lwz r0, 0x12c(r25)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_800B7CF4
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r0, 0x128(r25)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800B5A28
    lwz r0, 0x2b0(r25)
    cmpwi r0, 0x0
    beq lbl_800B5A28
    li r3, 0x1
lbl_800B5A28:
    stw r3, 0x54(r29)
    b lbl_800B7CF4
    lwz r0, 0x128(r25)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800B5A5C
    lwz r0, 0x2b0(r25)
    cmpwi r0, 0x0
    bne lbl_800B5A5C
    lwz r0, 0x2ac(r25)
    cmpwi r0, 0x0
    beq lbl_800B5A5C
    li r3, 0x1
lbl_800B5A5C:
    stw r3, 0x54(r29)
    b lbl_800B7CF4
    lwz r0, 0x128(r25)
    li r3, 0x0
    clrrwi. r0, r0, 31
    beq lbl_800B5A84
    lwz r0, 0x2b4(r25)
    cmpwi r0, 0x0
    ble lbl_800B5A84
    li r3, 0x1
lbl_800B5A84:
    stw r3, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x128(r25)
    li r3, 0x0
    rlwinm. r0, r4, 0, 20, 20
    bne lbl_800B5AA8
    andis. r0, r4, 0x803
    beq lbl_800B5AA8
    li r3, 0x1
lbl_800B5AA8:
    stw r3, 0x54(r29)
    b lbl_800B7CF4
    lwz r0, 0x12c(r31)
    andi. r0, r0, 0x28
    beq lbl_800B5AC8
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800B7CF4
lbl_800B5AC8:
    lwz r0, 0x2b4(r31)
    cmpwi r0, 0x0
    ble lbl_800B5AE0
    li r0, 0x1
    stw r0, 0x54(r29)
    b lbl_800B7CF4
lbl_800B5AE0:
    li r0, 0x0
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    bl HSD_Rand
    extrwi r3, r3, 8, 16
    extrwi r0, r28, 8, 16
    cmpw r0, r3
    ble lbl_800B5B08
    addi r30, r30, 0x8
    b lbl_800B7CF4
lbl_800B5B08:
    lwz r4, 0x4(r30)
    mr r3, r26
    bl fn_800B0310
    mr r30, r3
    b lbl_800B7CF4
    lwz r0, 0x24(r31)
    rlwinm. r0, r0, 0, 24, 27
    bne lbl_800B5B44
    mr r3, r31
    li r4, 0x0
    bl fn_8003F54C
    cmpwi r3, 0x0
    bne lbl_800B5B44
    addi r30, r30, 0x8
    b lbl_800B7CF4
lbl_800B5B44:
    lwz r4, 0x4(r30)
    mr r3, r26
    bl fn_800B0310
    mr r30, r3
    b lbl_800B7CF4
    lha r0, 0x7f6(r31)
    extrwi r4, r28, 8, 16
    addi r30, r30, 0x4
    slwi r0, r0, 1
    add r3, r31, r0
    sth r4, 0x7e0(r3)
    b lbl_800B7CF4
    srwi r0, r28, 8
    lwz r4, 0x4(r30)
    extsb r0, r0
    cmplwi r0, 0xb
    srwi r3, r4, 16
    extsh r5, r3
    extsh r4, r4
    bgt lbl_800B5F58
    lis r3, jumptable_8020F044@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020F044@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    xoris r3, r4, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    slwi r3, r5, 4
    lfd f2, lbl_80279838(r2)
    stw r0, 0x68(r1)
    lfs f0, lbl_802797B8(r2)
    lfd f1, 0x68(r1)
    lfs f3, lbl_802797B0(r2)
    fsubs f1, f1, f2
    lfd f2, lbl_802797A8(r2)
    stw r3, 0x1d0(r31)
    fdivs f0, f1, f0
    fmuls f0, f3, f0
    fmul f0, f2, f0
    frsp f0, f0
    stfs f0, 0x1d4(r31)
    b lbl_800B5F58
    xoris r3, r4, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    slwi r3, r5, 4
    lfd f2, lbl_80279838(r2)
    stw r0, 0x68(r1)
    lfs f0, lbl_802797B8(r2)
    lfd f1, 0x68(r1)
    lfs f3, lbl_802797B0(r2)
    fsubs f1, f1, f2
    lfd f2, lbl_802797A8(r2)
    stw r3, 0x1e4(r31)
    fdivs f0, f1, f0
    fmuls f0, f3, f0
    fmul f0, f2, f0
    frsp f0, f0
    stfs f0, 0x1e8(r31)
    b lbl_800B5F58
    lis r3, 0x4330
    xoris r0, r5, 0x8000
    stw r0, 0x6c(r1)
    xoris r0, r4, 0x8000
    lfd f3, lbl_80279838(r2)
    stw r3, 0x68(r1)
    lfs f2, lbl_802797B8(r2)
    lfd f0, 0x68(r1)
    stw r0, 0x64(r1)
    fsubs f1, f0, f3
    lfs f4, lbl_802797B0(r2)
    stw r3, 0x60(r1)
    lfd f5, lbl_802797A8(r2)
    lfd f0, 0x60(r1)
    fdivs f1, f1, f2
    fsubs f0, f0, f3
    fmuls f1, f4, f1
    fdivs f0, f0, f2
    fmuls f0, f4, f0
    fmul f1, f5, f1
    fmul f0, f5, f0
    fneg f1, f1
    fneg f0, f0
    frsp f1, f1
    frsp f0, f0
    stfs f1, 0x1dc(r31)
    stfs f0, 0x1e0(r31)
    b lbl_800B5F58
    xoris r3, r5, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    lfd f2, lbl_80279838(r2)
    stw r0, 0x68(r1)
    lfs f0, lbl_802797B8(r2)
    lfd f1, 0x68(r1)
    lfs f3, lbl_802797B0(r2)
    fsubs f1, f1, f2
    lfd f2, lbl_802797A8(r2)
    fdivs f0, f1, f0
    fmuls f0, f3, f0
    fmul f0, f2, f0
    frsp f0, f0
    stfs f0, 0x1d8(r31)
    b lbl_800B5F58
    xoris r0, r5, 0x8000
    lis r3, 0x4330
    stw r0, 0x6c(r1)
    lwz r0, 0x1bc(r31)
    stw r3, 0x68(r1)
    lfd f2, lbl_80279838(r2)
    lfd f1, 0x68(r1)
    lfs f0, lbl_802797B4(r2)
    fsubs f1, f1, f2
    stw r0, 0x1e4(r31)
    lfs f3, lbl_802797B0(r2)
    lfd f4, lbl_802797A8(r2)
    fmuls f0, f1, f0
    lfs f5, 0x1c4(r31)
    fmuls f0, f3, f0
    fmul f1, f4, f0
    fcmpo cr0, f5, f1
    ble lbl_800B5D58
    xoris r0, r4, 0x8000
    stw r3, 0x68(r1)
    stw r0, 0x6c(r1)
    lfd f0, 0x68(r1)
    fsub f0, f0, f2
    fdiv f0, f1, f0
    frsp f0, f0
    stfs f0, 0x1e8(r31)
    b lbl_800B5F58
lbl_800B5D58:
    xoris r0, r4, 0x8000
    stw r3, 0x68(r1)
    stw r0, 0x6c(r1)
    lfd f0, 0x68(r1)
    fsubs f0, f0, f2
    fdivs f0, f5, f0
    stfs f0, 0x1e8(r31)
    b lbl_800B5F58
    xoris r3, r4, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    slwi r3, r5, 4
    lwz r4, 0x1b4(r31)
    stw r0, 0x68(r1)
    lfd f2, lbl_80279838(r2)
    add r0, r4, r3
    lfd f1, 0x68(r1)
    slwi r0, r0, 16
    lfs f0, lbl_802797B8(r2)
    srawi r0, r0, 16
    fsubs f1, f1, f2
    lfs f2, lbl_802797B0(r2)
    lfd f3, lbl_802797A8(r2)
    stw r0, 0x1e4(r31)
    fdivs f0, f1, f0
    fmuls f0, f2, f0
    fmul f0, f3, f0
    frsp f0, f0
    stfs f0, 0x1e8(r31)
    b lbl_800B5F58
    slwi r0, r5, 4
    stw r0, 0x1e4(r31)
    b lbl_800B5F58
    xoris r3, r5, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    lfd f2, lbl_80279838(r2)
    stw r0, 0x68(r1)
    lfs f0, lbl_802797B8(r2)
    lfd f1, 0x68(r1)
    lfs f3, lbl_802797B0(r2)
    fsubs f1, f1, f2
    lfd f2, lbl_802797A8(r2)
    fdivs f0, f1, f0
    fmuls f0, f3, f0
    fmul f0, f2, f0
    fneg f0, f0
    frsp f0, f0
    stfs f0, 0x1e0(r31)
    b lbl_800B5F58
    xoris r3, r5, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    lfd f2, lbl_80279838(r2)
    stw r0, 0x68(r1)
    lfs f1, lbl_802797B8(r2)
    lfd f0, 0x68(r1)
    lfs f3, lbl_802797B0(r2)
    fsubs f2, f0, f2
    lfd f4, lbl_802797A8(r2)
    lfs f0, 0x1e8(r31)
    fdivs f1, f2, f1
    fmuls f1, f3, f1
    fmadd f0, f4, f1, f0
    frsp f0, f0
    stfs f0, 0x1e8(r31)
    b lbl_800B5F58
    xoris r3, r5, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    lfd f1, lbl_80279838(r2)
    stw r0, 0x68(r1)
    lfs f2, lbl_802797B8(r2)
    lfd f0, 0x68(r1)
    lfs f4, lbl_802797B0(r2)
    fsubs f3, f0, f1
    lfd f5, lbl_802797A8(r2)
    lfs f1, 0x1e8(r31)
    lfd f0, lbl_80279808(r2)
    fdivs f2, f3, f2
    fmuls f2, f4, f2
    fmadd f1, f5, f2, f1
    frsp f1, f1
    stfs f1, 0x1e8(r31)
    lfs f1, 0x1e8(r31)
    fcmpo cr0, f1, f0
    ble lbl_800B5EC0
    lfs f0, lbl_80279810(r2)
    stfs f0, 0x1e8(r31)
    b lbl_800B5F58
lbl_800B5EC0:
    lfd f0, lbl_80279818(r2)
    fcmpo cr0, f1, f0
    bge lbl_800B5F58
    lfs f0, lbl_80279820(r2)
    stfs f0, 0x1e8(r31)
    b lbl_800B5F58
    xoris r3, r5, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    lfd f2, lbl_80279838(r2)
    stw r0, 0x68(r1)
    lfs f3, 0x1e8(r31)
    lfd f1, 0x68(r1)
    lfs f0, lbl_802797BC(r2)
    fsubs f1, f1, f2
    fmuls f1, f3, f1
    fmuls f0, f1, f0
    stfs f0, 0x1e8(r31)
    b lbl_800B5F58
    xoris r3, r4, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    slwi r3, r5, 4
    lwz r4, 0x1bc(r31)
    stw r0, 0x68(r1)
    lfd f2, lbl_80279838(r2)
    add r0, r4, r3
    lfd f1, 0x68(r1)
    lfs f0, lbl_802797B8(r2)
    fsubs f1, f1, f2
    lfs f2, lbl_802797B0(r2)
    lfd f3, lbl_802797A8(r2)
    stw r0, 0x1d0(r31)
    fdivs f0, f1, f0
    fmuls f0, f2, f0
    fmul f0, f3, f0
    frsp f0, f0
    stfs f0, 0x1d4(r31)
lbl_800B5F58:
    addi r30, r30, 0x8
    b lbl_800B7CF4
    lwz r3, 0x4(r30)
    srwi r0, r28, 8
    extsb r0, r0
    addi r30, r30, 0x8
    srwi r3, r3, 16
    extsh r4, r3
    cmplwi r0, 0xd
    mr r25, r4
    bgt lbl_800B7CF4
    lis r3, jumptable_8020F00C@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020F00C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    xoris r3, r4, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    lfd f2, lbl_80279838(r2)
    stw r0, 0x68(r1)
    lfs f0, lbl_80279824(r2)
    lfd f1, 0x68(r1)
    lwz r3, 0x114(r31)
    fsubs f1, f1, f2
    fdivs f0, f1, f0
    stfs f0, 0x14(r3)
    b lbl_800B7CF4
    lwz r3, 0x114(r31)
    bl getFunctionCurve
    lwz r3, 0x114(r31)
    fmr f30, f1
    lwz r0, 0x0(r3)
    ori r0, r0, 0x40
    stw r0, 0x0(r3)
    lwz r3, 0x114(r31)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 24, 24
    bne lbl_800B6000
    li r4, 0x0
    bl fn_8006D568
lbl_800B6000:
    lwz r3, 0x114(r31)
    bl animation_parse
    lfs f0, lbl_80279828(r2)
    addi r4, r25, 0x1
    lwz r3, 0x114(r31)
    fsubs f0, f30, f0
    stfs f0, 0xc(r3)
    lwz r3, 0x114(r31)
    stfs f0, 0x18(r3)
    lwz r3, 0x114(r31)
    bl getFunctionCurve
    lwz r3, 0x114(r31)
    stfs f1, 0x14(r3)
    b lbl_800B7CF4
    lwz r3, 0x114(r31)
    lwz r25, 0x2d8(r31)
    lfs f1, 0xc(r3)
    bl fn_8006C8FC
    mr r4, r3
    lwz r3, 0x114(r31)
    addi r4, r4, 0x1
    bl getFunctionCurve
    lwz r5, 0x114(r31)
    fmr f2, f1
    mr r3, r31
    mr r4, r25
    lfs f1, 0xc(r5)
    bl set_knockback_function_curve_2
    b lbl_800B7CF4
    lwz r3, 0x114(r31)
    lfs f1, 0xc(r3)
    bl fn_8006C8FC
    mr r26, r3
    lwz r3, 0x114(r31)
    addi r4, r26, 0x2
    bl getFunctionCurve
    fmr f30, f1
    lwz r3, 0x114(r31)
    addi r4, r26, 0x1
    bl getFunctionCurve
    fmr f2, f30
    mr r3, r31
    mr r4, r25
    bl set_knockback_function_curve
    b lbl_800B7CF4
    lfs f1, 0x1f4(r31)
    xoris r3, r4, 0x8000
    lfs f0, lbl_8027982C(r2)
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    fdivs f2, f1, f0
    lfd f1, lbl_80279838(r2)
    stw r0, 0x68(r1)
    lfd f0, 0x68(r1)
    fsubs f0, f0, f1
    fadds f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x60(r1)
    lwz r25, 0x64(r1)
    cmpwi r25, 0xf
    ble lbl_800B60F8
    li r25, 0xf
lbl_800B60F8:
    lwz r3, 0x114(r31)
    lfs f1, 0xc(r3)
    bl fn_8006C8FC
    mr r4, r3
    lwz r3, 0x114(r31)
    addi r4, r4, 0x1
    bl getFunctionCurve
    lwz r5, 0x114(r31)
    fmr f2, f1
    mr r3, r31
    mr r4, r25
    lfs f1, 0xc(r5)
    bl set_knockback_function_curve_2
    b lbl_800B7CF4
    lwz r3, 0x114(r31)
    lwz r26, 0x2e4(r31)
    lfs f1, 0xc(r3)
    bl fn_8006C8FC
    mr r25, r3
    lwz r3, 0x114(r31)
    addi r4, r25, 0x2
    bl getFunctionCurve
    fmr f30, f1
    lwz r3, 0x114(r31)
    addi r4, r25, 0x1
    bl getFunctionCurve
    fmr f2, f30
    mr r3, r31
    mr r4, r26
    bl set_knockback_function_curve
    b lbl_800B7CF4
    lwz r3, 0x114(r31)
    lwz r26, 0x2d8(r31)
    lfs f1, 0xc(r3)
    bl fn_8006C8FC
    mr r25, r3
    lwz r3, 0x114(r31)
    addi r4, r25, 0x2
    bl getFunctionCurve
    fmr f30, f1
    lwz r3, 0x114(r31)
    addi r4, r25, 0x1
    bl getFunctionCurve
    fmr f2, f30
    mr r3, r31
    mr r4, r26
    bl set_knockback_function_curve
    b lbl_800B7CF4
    lwz r3, 0x114(r31)
    lfs f1, 0xc(r3)
    bl fn_8006C8FC
    mr r4, r3
    lwz r3, 0x114(r31)
    addi r4, r4, 0x1
    bl getFunctionCurve
    lwz r5, 0x114(r31)
    fmr f2, f1
    mr r3, r31
    mr r4, r25
    lfs f1, 0xc(r5)
    bl set_knockback_function_curve_2
    b lbl_800B7CF4
    lwz r3, 0x114(r31)
    bl getFunctionCurve
    lwz r3, 0x114(r31)
    lfs f2, lbl_802797D8(r2)
    lfs f0, 0xc(r3)
    fadds f0, f2, f0
    fcmpo cr0, f0, f1
    bge lbl_800B7CF4
    li r30, 0x0
    b lbl_800B7CF4
    lwz r3, 0x114(r31)
    lfs f1, 0xc(r3)
    bl fn_800B7D1C
    cmpw r3, r25
    bge lbl_800B7CF4
    li r30, 0x0
    b lbl_800B7CF4
    lwz r3, 0x114(r31)
    lfs f1, 0xc(r3)
    bl fn_800B7D1C
    subf r0, r25, r3
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r3, 0x258(r31)
    lwz r0, 0x238(r31)
    divw r0, r3, r0
    subf r0, r4, r0
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    xoris r3, r4, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    lfd f2, lbl_80279838(r2)
    stw r0, 0x68(r1)
    lfs f0, lbl_80279824(r2)
    lfd f1, 0x68(r1)
    lwz r3, 0x114(r31)
    fsubs f1, f1, f2
    fdivs f0, f1, f0
    stfs f0, 0xd4(r3)
    b lbl_800B7CF4
    lwz r3, 0x114(r31)
    addi r3, r3, 0xc0
    bl getFunctionCurve
    lwz r3, 0x114(r31)
    fmr f30, f1
    lwz r0, 0xc0(r3)
    ori r0, r0, 0x40
    stw r0, 0xc0(r3)
    lwz r3, 0x114(r31)
    lwzu r0, 0xc0(r3)
    rlwinm. r0, r0, 0, 24, 24
    bne lbl_800B62CC
    li r4, 0x0
    bl fn_8006D568
lbl_800B62CC:
    lwz r3, 0x114(r31)
    addi r3, r3, 0xc0
    bl animation_parse
    lfs f0, lbl_80279828(r2)
    addi r4, r25, 0x1
    lwz r3, 0x114(r31)
    fsubs f0, f30, f0
    stfs f0, 0xcc(r3)
    lwz r3, 0x114(r31)
    stfs f0, 0xd8(r3)
    lwz r3, 0x114(r31)
    addi r3, r3, 0xc0
    bl getFunctionCurve
    lwz r3, 0x114(r31)
    stfs f1, 0xd4(r3)
    b lbl_800B7CF4
    srwi r0, r28, 8
    lwz r5, 0x4(r30)
    lwz r7, 0x8(r30)
    extsb r0, r0
    cmpwi r0, 0x2
    srwi r3, r5, 16
    srwi r4, r7, 16
    extsh r5, r5
    extsh r6, r3
    extsh r3, r7
    extsh r4, r4
    addi r30, r30, 0xc
    beq lbl_800B6374
    bge lbl_800B6354
    cmpwi r0, 0x0
    beq lbl_800B6364
    bge lbl_800B636C
    b lbl_800B7CF4
lbl_800B6354:
    cmpwi r0, 0x4
    beq lbl_800B6384
    bge lbl_800B7CF4
    b lbl_800B637C
lbl_800B6364:
    stw r6, 0x818(r31)
    b lbl_800B7CF4
lbl_800B636C:
    stw r6, 0x81c(r31)
    b lbl_800B7CF4
lbl_800B6374:
    stw r6, 0x820(r31)
    b lbl_800B7CF4
lbl_800B637C:
    stw r6, 0x824(r31)
    b lbl_800B7CF4
lbl_800B6384:
    stw r6, 0x818(r31)
    stw r5, 0x81c(r31)
    stw r4, 0x820(r31)
    stw r3, 0x824(r31)
    b lbl_800B7CF4
    extsb. r0, r28
    srwi r0, r28, 8
    mr r25, r31
    extsb r4, r0
    beq lbl_800B63B0
    mr r25, r27
lbl_800B63B0:
    lwz r3, 0x4(r30)
    cmplwi r4, 0xe
    addi r30, r30, 0x8
    srwi r0, r3, 16
    extsh r26, r3
    extsh r29, r0
    bgt lbl_800B7CF4
    lis r3, jumptable_8020EFD0@ha
    slwi r0, r4, 2
    addi r3, r3, jumptable_8020EFD0@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r0, 0x1c(r25)
    cmpwi r0, 0xf
    beq lbl_800B63F4
    b lbl_800B6474
lbl_800B63F4:
    cmpwi r29, 0x212
    bne lbl_800B6424
    lwz r4, 0x844(r25)
    li r3, 0x300
    li r5, 0x7f00
    li r6, 0x0
    subi r0, r4, 0xb
    li r7, 0x0
    slwi r4, r0, 8
    addi r4, r4, 0xb49
    bl sound_queue_add
    b lbl_800B7CF4
lbl_800B6424:
    rlwinm r0, r29, 0, 20, 23
    cmpwi r0, 0xb00
    bne lbl_800B6458
    lwz r4, 0x844(r25)
    li r3, 0x300
    li r5, 0x7f00
    li r6, 0x0
    subi r0, r4, 0xb
    li r7, 0x0
    slwi r0, r0, 8
    add r4, r29, r0
    bl sound_queue_add
    b lbl_800B7CF4
lbl_800B6458:
    mr r4, r29
    li r3, 0x30a
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_800B7CF4
lbl_800B6474:
    rlwinm r0, r29, 0, 20, 23
    cmpwi r0, 0xb00
    bne lbl_800B64A8
    lwz r4, 0x844(r25)
    li r3, 0x300
    li r5, 0x7f00
    li r6, 0x0
    subi r0, r4, 0xb
    li r7, 0x0
    slwi r0, r0, 8
    add r4, r29, r0
    bl sound_queue_add
    b lbl_800B7CF4
lbl_800B64A8:
    mr r4, r29
    li r3, 0x30a
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_800B7CF4
    lwz r4, 0x830(r25)
    cmpwi r4, 0x203
    beq lbl_800B64EC
    bge lbl_800B64E0
    cmpwi r4, -0x1
    beq lbl_800B7CF4
    b lbl_800B65F4
lbl_800B64E0:
    cmpwi r4, 0x209
    beq lbl_800B6570
    b lbl_800B65F4
lbl_800B64EC:
    lwz r0, 0x1c(r25)
    cmpwi r0, 0xf
    beq lbl_800B64FC
    b lbl_800B6524
lbl_800B64FC:
    lwz r4, 0x844(r25)
    li r3, 0x300
    li r5, 0x7f00
    li r6, 0x0
    subi r0, r4, 0xb
    li r7, 0x0
    slwi r4, r0, 8
    addi r4, r4, 0xb4a
    bl sound_queue_add
    b lbl_800B7CF4
lbl_800B6524:
    rlwinm r0, r4, 0, 20, 23
    cmpwi r0, 0xb00
    bne lbl_800B6558
    lwz r7, 0x844(r25)
    li r3, 0x300
    li r5, 0x7f00
    li r6, 0x0
    subi r0, r7, 0xb
    li r7, 0x0
    slwi r0, r0, 8
    add r4, r4, r0
    bl sound_queue_add
    b lbl_800B7CF4
lbl_800B6558:
    li r3, 0x30a
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_800B7CF4
lbl_800B6570:
    lwz r0, 0x1c(r25)
    cmpwi r0, 0xf
    beq lbl_800B6580
    b lbl_800B65A8
lbl_800B6580:
    lwz r4, 0x844(r25)
    li r3, 0x300
    li r5, 0x7f00
    li r6, 0x0
    subi r0, r4, 0xb
    li r7, 0x0
    slwi r4, r0, 8
    addi r4, r4, 0xb4a
    bl sound_queue_add
    b lbl_800B7CF4
lbl_800B65A8:
    rlwinm r0, r4, 0, 20, 23
    cmpwi r0, 0xb00
    bne lbl_800B65DC
    lwz r7, 0x844(r25)
    li r3, 0x300
    li r5, 0x7f00
    li r6, 0x0
    subi r0, r7, 0xb
    li r7, 0x0
    slwi r0, r0, 8
    add r4, r4, r0
    bl sound_queue_add
    b lbl_800B7CF4
lbl_800B65DC:
    li r3, 0x30a
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_800B7CF4
lbl_800B65F4:
    lwz r0, 0x1c(r25)
    cmpwi r0, 0xf
    beq lbl_800B6604
    b lbl_800B662C
lbl_800B6604:
    lwz r4, 0x844(r25)
    li r3, 0x300
    li r5, 0x7f00
    li r6, 0x0
    subi r0, r4, 0xb
    li r7, 0x0
    slwi r4, r0, 8
    addi r4, r4, 0xb4a
    bl sound_queue_add
    b lbl_800B7CF4
lbl_800B662C:
    rlwinm r0, r4, 0, 20, 23
    cmpwi r0, 0xb00
    bne lbl_800B6660
    lwz r7, 0x844(r25)
    li r3, 0x300
    li r5, 0x7f00
    li r6, 0x0
    subi r0, r7, 0xb
    li r7, 0x0
    slwi r0, r0, 8
    add r4, r4, r0
    bl sound_queue_add
    b lbl_800B7CF4
lbl_800B6660:
    li r3, 0x30a
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_800B7CF4
    stw r29, 0x834(r25)
    b lbl_800B7CF4
    stw r29, 0x838(r25)
    b lbl_800B7CF4
    slwi r0, r26, 8
    stw r0, 0x83c(r25)
    b lbl_800B7CF4
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x80(r3)
    cmpwi r0, 0x17
    bne lbl_800B66CC
    bl get_disable_water
    cmpwi r3, 0x0
    beq lbl_800B66C4
    mr r3, r25
    bl sound_id_run
    mr r4, r3
    b lbl_800B66D8
lbl_800B66C4:
    li r4, 0x300
    b lbl_800B66D8
lbl_800B66CC:
    mr r3, r25
    bl sound_id_run
    mr r4, r3
lbl_800B66D8:
    cmpwi r4, 0x0
    blt lbl_800B7CF4
    rlwinm r0, r4, 0, 20, 23
    cmpwi r0, 0xb00
    bne lbl_800B6714
    lwz r7, 0x844(r25)
    li r3, 0x300
    li r5, 0x7f00
    li r6, 0x0
    subi r0, r7, 0xb
    li r7, 0x0
    slwi r0, r0, 8
    add r4, r4, r0
    bl sound_queue_add
    b lbl_800B7CF4
lbl_800B6714:
    li r3, 0x30a
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_800B7CF4
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_800B6744
    addi r3, r29, 0x3
    bl fn_80062478
    b lbl_800B7CF4
lbl_800B6744:
    addi r3, r29, 0x1
    bl fn_80062478
    b lbl_800B7CF4
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x80(r3)
    cmpwi r0, 0x17
    bne lbl_800B6788
    bl get_disable_water
    cmpwi r3, 0x0
    beq lbl_800B6780
    mr r3, r25
    bl sound_id_land
    mr r4, r3
    b lbl_800B6794
lbl_800B6780:
    li r4, 0x303
    b lbl_800B6794
lbl_800B6788:
    mr r3, r25
    bl sound_id_land
    mr r4, r3
lbl_800B6794:
    cmpwi r4, 0x0
    blt lbl_800B7CF4
    rlwinm r0, r4, 0, 20, 23
    cmpwi r0, 0xb00
    bne lbl_800B67D0
    lwz r7, 0x844(r25)
    li r3, 0x300
    li r5, 0x7f00
    li r6, 0x0
    subi r0, r7, 0xb
    li r7, 0x0
    slwi r0, r0, 8
    add r4, r4, r0
    bl sound_queue_add
    b lbl_800B7CF4
lbl_800B67D0:
    li r3, 0x30a
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_800B7CF4
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 12, 12
    beq lbl_800B681C
    li r3, 0x0
    bl fn_80062090
    lfd f0, lbl_80279830(r2)
    li r4, 0x3
    lwz r3, 0x110(r31)
    fadd f30, f0, f1
    bl fn_800B7D80
    lfs f0, 0x1c(r3)
    fcmpo cr0, f0, f30
    bgt lbl_800B7CF4
lbl_800B681C:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x80(r3)
    cmpwi r0, 0x17
    bne lbl_800B6858
    bl get_disable_water
    cmpwi r3, 0x0
    bne lbl_800B6858
    li r3, 0x300
    li r4, 0x303
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_800B7CF4
lbl_800B6858:
    lwz r0, 0x1c(r25)
    cmpwi r0, 0xf
    beq lbl_800B6868
    b lbl_800B6890
lbl_800B6868:
    lwz r4, 0x844(r25)
    li r3, 0x300
    li r5, 0x7f00
    li r6, 0x0
    subi r0, r4, 0xb
    li r7, 0x0
    slwi r4, r0, 8
    addi r4, r4, 0xb49
    bl sound_queue_add
    b lbl_800B7CF4
lbl_800B6890:
    cmpwi r29, 0x0
    beq lbl_800B689C
    b lbl_800B68B8
lbl_800B689C:
    li r3, 0x300
    li r4, 0x212
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_800B7CF4
lbl_800B68B8:
    li r3, 0x300
    li r4, 0x212
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_800B7CF4
    rlwinm r0, r29, 0, 20, 23
    cmpwi r0, 0xb00
    bne lbl_800B690C
    lwz r0, 0x238(r31)
    slwi r4, r26, 8
    lwz r7, 0x4(r25)
    li r3, 0x300
    divw r6, r4, r0
    li r5, 0x7f00
    slwi r0, r7, 8
    li r7, 0x0
    add r4, r29, r0
    bl sound_queue_add
    b lbl_800B7CF4
lbl_800B690C:
    lwz r0, 0x238(r31)
    slwi r5, r26, 8
    mr r4, r29
    li r3, 0x300
    divw r6, r5, r0
    li r5, 0x7f00
    li r7, 0x0
    bl sound_queue_add
    b lbl_800B7CF4
    lwz r0, 0x130(r31)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_800B7CF4
    mr r3, r25
    mr r4, r29
    li r5, 0x0
    bl sound_effect_randomize
    cmpwi r3, 0x0
    blt lbl_800B7CF4
    stw r3, 0x828(r25)
    slwi r0, r26, 8
    stw r0, 0x82c(r25)
    b lbl_800B7CF4
    mr r3, r29
    mr r4, r26
    bl play_hiki_or_hiki2_sound
    b lbl_800B7CF4
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r0, 0x80(r3)
    cmpwi r0, 0x17
    bne lbl_800B69AC
    bl get_disable_water
    cmpwi r3, 0x0
    beq lbl_800B69A4
    mr r3, r25
    bl sound_id_walk
    mr r4, r3
    b lbl_800B69B8
lbl_800B69A4:
    li r4, 0x300
    b lbl_800B69B8
lbl_800B69AC:
    mr r3, r25
    bl sound_id_walk
    mr r4, r3
lbl_800B69B8:
    cmpwi r4, 0x0
    blt lbl_800B7CF4
    rlwinm r0, r4, 0, 20, 23
    cmpwi r0, 0xb00
    bne lbl_800B69F4
    lwz r7, 0x844(r25)
    li r3, 0x300
    li r5, 0x7f00
    li r6, 0x0
    subi r0, r7, 0xb
    li r7, 0x0
    slwi r0, r0, 8
    add r4, r4, r0
    bl sound_queue_add
    b lbl_800B7CF4
lbl_800B69F4:
    li r3, 0x30a
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_800B7CF4
    rlwinm r0, r29, 0, 20, 23
    cmpwi r0, 0x700
    bne lbl_800B6A40
    lwz r4, 0x84c(r25)
    li r3, 0x300
    li r5, 0x7f00
    li r6, 0x0
    subi r0, r4, 0x7
    li r7, 0x0
    slwi r0, r0, 8
    add r4, r29, r0
    bl sound_queue_add
    b lbl_800B7CF4
lbl_800B6A40:
    mr r4, r29
    li r3, 0x30a
    li r5, 0x7f00
    li r6, 0x0
    li r7, 0x0
    bl sound_queue_add
    b lbl_800B7CF4
    lwz r0, 0x130(r31)
    srwi r4, r28, 8
    lwz r3, 0x4(r30)
    extsb r4, r4
    rlwinm. r0, r0, 0, 30, 30
    addi r30, r30, 0x8
    srwi r0, r3, 16
    extsh r3, r0
    bne lbl_800B7CF4
    cmpwi r4, 0x2
    beq lbl_800B6B54
    bge lbl_800B6A9C
    cmpwi r4, 0x0
    beq lbl_800B6AAC
    bge lbl_800B6AB8
    b lbl_800B7CF4
lbl_800B6A9C:
    cmpwi r4, 0x4
    beq lbl_800B6BB4
    bge lbl_800B7CF4
    b lbl_800B6B88
lbl_800B6AAC:
    li r4, -0x1
    bl fn_8001E990
    b lbl_800B7CF4
lbl_800B6AB8:
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 12, 12
    bne lbl_800B7CF4
    lwz r5, 0x170(r31)
    lis r3, lbl_80228F28@ha
    addi r3, r3, lbl_80228F28@l
    li r4, 0x0
    lwz r8, 0x3c(r5)
    addi r7, r3, 0x18
    li r5, 0x1000
    li r6, 0x0
    lwz r0, 0x0(r8)
    clrrwi r0, r0, 1
    stw r0, 0x0(r8)
    lwz r3, 0x170(r31)
    bl fn_8006B5AC
    cmplwi r3, 0x0
    beq lbl_800B7CF4
    lis r4, lbl_8022342C@ha
    lis r3, 0x51ec
    addi r5, r4, lbl_8022342C@l
    li r0, 0x1
    stw r0, 0x60(r5)
    subi r4, r3, 0x7ae1
    li r0, 0x2
    lwz r3, 0x858(r31)
    mulhw r3, r4, r3
    stw r0, 0x68(r5)
    srawi r0, r3, 4
    srwi r3, r0, 31
    add r0, r0, r3
    cmpwi r0, 0x5
    stw r0, 0x64(r5)
    bge lbl_800B6B48
    li r0, 0x5
    stw r0, 0x64(r5)
lbl_800B6B48:
    li r3, 0x200
    bl TskSendMsg
    b lbl_800B7CF4
lbl_800B6B54:
    lwz r3, 0x858(r31)
    li r4, -0x1
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r3, r0, 1
    bl fn_8001E990
    lwz r3, 0x858(r31)
    li r4, -0x1
    srwi r0, r3, 31
    add r0, r0, r3
    srawi r3, r0, 1
    bl fn_80062440
    b lbl_800B7CF4
lbl_800B6B88:
    lwz r0, 0x858(r31)
    li r4, -0x1
    srawi r0, r0, 4
    addze r3, r0
    bl fn_8001E990
    lwz r0, 0x858(r31)
    li r4, -0x1
    srawi r0, r0, 4
    addze r3, r0
    bl fn_80062440
    b lbl_800B7CF4
lbl_800B6BB4:
    lwz r0, 0x12c(r31)
    rlwinm. r0, r0, 0, 12, 12
    bne lbl_800B6BD8
    lwz r3, 0x858(r31)
    li r4, -0x1
    bl fn_8001E990
    lwz r3, 0x858(r31)
    li r4, -0x1
    bl fn_80062440
lbl_800B6BD8:
    li r3, 0x0
    bl fn_80062478
    b lbl_800B7CF4
    srwi r0, r28, 8
    lwz r4, 0x4(r30)
    extsb r0, r0
    addi r30, r30, 0x8
    cmpwi r0, 0x1
    srwi r3, r4, 16
    extsh r6, r3
    extsh r5, r4
    beq lbl_800B6C74
    bge lbl_800B6C18
    cmpwi r0, 0x0
    bge lbl_800B6C24
    b lbl_800B7CF4
lbl_800B6C18:
    cmpwi r0, 0x3
    bge lbl_800B7CF4
    b lbl_800B6C94
lbl_800B6C24:
    cmpwi r6, 0x0
    bne lbl_800B6C50
    lis r3, lbl_8022342C@ha
    li r5, 0x5
    addi r4, r3, lbl_8022342C@l
    li r0, -0x4
    stw r5, 0x60(r4)
    li r3, 0x200
    stw r0, 0x64(r4)
    bl TskSendMsg
    b lbl_800B7CF4
lbl_800B6C50:
    lis r3, lbl_8022342C@ha
    li r5, 0x5
    addi r4, r3, lbl_8022342C@l
    li r0, 0x8
    stw r5, 0x60(r4)
    li r3, 0x200
    stw r0, 0x64(r4)
    bl TskSendMsg
    b lbl_800B7CF4
lbl_800B6C74:
    srawi r0, r6, 31
    mr r3, r31
    xor r4, r0, r6
    subf r4, r0, r4
    addi r0, r4, 0xff
    divw r4, r0, r6
    bl fn_80017664
    b lbl_800B7CF4
lbl_800B6C94:
    mr r3, r31
    bl fn_80017610
    b lbl_800B7CF4
    clrlwi r5, r28, 24
    lwz r0, 0x4(r30)
    cmpwi r5, 0x3
    extrwi r6, r28, 8, 16
    addi r30, r30, 0x8
    beq lbl_800B6CFC
    bge lbl_800B6CCC
    cmpwi r5, 0x1
    beq lbl_800B6CDC
    bge lbl_800B6CEC
    b lbl_800B6D30
lbl_800B6CCC:
    cmpwi r5, 0x5
    beq lbl_800B6D24
    bge lbl_800B6D30
    b lbl_800B6D14
lbl_800B6CDC:
    lwz r4, 0x24(r31)
    clrlwi. r4, r4, 28
    bne lbl_800B7CF4
    b lbl_800B6D30
lbl_800B6CEC:
    lwz r4, 0x24(r31)
    clrlwi. r4, r4, 28
    beq lbl_800B7CF4
    b lbl_800B6D30
lbl_800B6CFC:
    lwz r4, 0x24(r31)
    srawi r4, r4, 4
    addze r4, r4
    cmpwi r4, 0x3
    bne lbl_800B7CF4
    b lbl_800B6D30
lbl_800B6D14:
    lwz r4, 0x854(r31)
    rlwinm. r4, r4, 0, 30, 30
    beq lbl_800B7CF4
    b lbl_800B6D30
lbl_800B6D24:
    lwz r4, 0x854(r31)
    rlwinm. r4, r4, 0, 29, 29
    beq lbl_800B7CF4
lbl_800B6D30:
    srawi r4, r5, 4
    cmpwi r4, 0x1
    beq lbl_800B6D54
    bge lbl_800B6DA4
    cmpwi r4, 0x0
    bge lbl_800B6D4C
    b lbl_800B6DA4
lbl_800B6D4C:
    mr r3, r31
    b lbl_800B6DA4
lbl_800B6D54:
    lwz r4, 0x128(r31)
    rlwinm. r3, r4, 0, 1, 1
    beq lbl_800B6D70
    lwz r3, 0x954(r31)
    cmplwi r3, 0x0
    beq lbl_800B6D70
    b lbl_800B6DA4
lbl_800B6D70:
    rlwinm. r3, r4, 0, 11, 11
    beq lbl_800B6D88
    lwz r3, 0x958(r31)
    cmplwi r3, 0x0
    beq lbl_800B6D88
    b lbl_800B6DA4
lbl_800B6D88:
    rlwinm. r3, r4, 0, 16, 16
    beq lbl_800B6DA0
    lwz r3, 0x95c(r31)
    cmplwi r3, 0x0
    beq lbl_800B6DA0
    b lbl_800B6DA4
lbl_800B6DA0:
    mr r3, r27
lbl_800B6DA4:
    cmplwi r6, 0x59
    bgt lbl_800B7CF4
    lis r5, jumptable_8020EE68@ha
    slwi r4, r6, 2
    addi r5, r5, jumptable_8020EE68@l
    lwzx r4, r5, r4
    mtctr r4
    bctr
    stw r0, 0x128(r3)
    lwz r3, 0x128(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x128(r3)
    andc r0, r4, r0
    stw r0, 0x128(r3)
    lwz r3, 0x128(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x128(r3)
    and r0, r4, r0
    stw r0, 0x128(r3)
    lwz r3, 0x128(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x128(r3)
    or r0, r4, r0
    stw r0, 0x128(r3)
    lwz r3, 0x128(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x128(r3)
    xor r0, r4, r0
    stw r0, 0x128(r3)
    lwz r3, 0x128(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r3, 0x128(r3)
    and r3, r3, r0
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    stw r0, 0x130(r3)
    lwz r3, 0x130(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x130(r3)
    andc r0, r4, r0
    stw r0, 0x130(r3)
    lwz r3, 0x130(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x130(r3)
    and r0, r4, r0
    stw r0, 0x130(r3)
    lwz r3, 0x130(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x130(r3)
    or r0, r4, r0
    stw r0, 0x130(r3)
    lwz r3, 0x130(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x130(r3)
    xor r0, r4, r0
    stw r0, 0x130(r3)
    lwz r3, 0x130(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r3, 0x130(r3)
    and r3, r3, r0
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    stw r0, 0x12c(r3)
    lwz r3, 0x12c(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x12c(r3)
    andc r0, r4, r0
    stw r0, 0x12c(r3)
    lwz r3, 0x12c(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x12c(r3)
    and r0, r4, r0
    stw r0, 0x12c(r3)
    lwz r3, 0x12c(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x12c(r3)
    or r0, r4, r0
    stw r0, 0x12c(r3)
    lwz r3, 0x12c(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x12c(r3)
    xor r0, r4, r0
    stw r0, 0x12c(r3)
    lwz r3, 0x12c(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r3, 0x12c(r3)
    and r3, r3, r0
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    stw r0, 0x138(r3)
    lwz r3, 0x138(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x138(r3)
    andc r0, r4, r0
    stw r0, 0x138(r3)
    lwz r3, 0x138(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x138(r3)
    and r0, r4, r0
    stw r0, 0x138(r3)
    lwz r3, 0x138(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x138(r3)
    or r0, r4, r0
    stw r0, 0x138(r3)
    lwz r3, 0x138(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x138(r3)
    xor r0, r4, r0
    stw r0, 0x138(r3)
    lwz r3, 0x138(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r3, 0x138(r3)
    and r3, r3, r0
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    stw r0, 0x140(r3)
    lwz r3, 0x140(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x140(r3)
    andc r0, r4, r0
    stw r0, 0x140(r3)
    lwz r3, 0x140(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x140(r3)
    and r0, r4, r0
    stw r0, 0x140(r3)
    lwz r3, 0x140(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x140(r3)
    or r0, r4, r0
    stw r0, 0x140(r3)
    lwz r3, 0x140(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x140(r3)
    xor r0, r4, r0
    stw r0, 0x140(r3)
    lwz r3, 0x140(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r3, 0x140(r3)
    and r3, r3, r0
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    stw r0, 0x148(r3)
    lwz r3, 0x148(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x148(r3)
    andc r0, r4, r0
    stw r0, 0x148(r3)
    lwz r3, 0x148(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x148(r3)
    and r0, r4, r0
    stw r0, 0x148(r3)
    lwz r3, 0x148(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x148(r3)
    or r0, r4, r0
    stw r0, 0x148(r3)
    lwz r3, 0x148(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x148(r3)
    xor r0, r4, r0
    stw r0, 0x148(r3)
    lwz r3, 0x148(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r3, 0x148(r3)
    and r3, r3, r0
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    stw r0, 0x124(r3)
    lwz r3, 0x124(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x124(r3)
    andc r0, r4, r0
    stw r0, 0x124(r3)
    lwz r3, 0x124(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x124(r3)
    and r0, r4, r0
    stw r0, 0x124(r3)
    lwz r3, 0x124(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x124(r3)
    or r0, r4, r0
    stw r0, 0x124(r3)
    lwz r3, 0x124(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x124(r3)
    xor r0, r4, r0
    stw r0, 0x124(r3)
    lwz r3, 0x124(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r3, 0x124(r3)
    and r3, r3, r0
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    stw r0, 0x14c(r3)
    lwz r3, 0x14c(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x14c(r3)
    andc r0, r4, r0
    stw r0, 0x14c(r3)
    lwz r3, 0x14c(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x14c(r3)
    and r0, r4, r0
    stw r0, 0x14c(r3)
    lwz r3, 0x14c(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x14c(r3)
    or r0, r4, r0
    stw r0, 0x14c(r3)
    lwz r3, 0x14c(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x14c(r3)
    xor r0, r4, r0
    stw r0, 0x14c(r3)
    lwz r3, 0x14c(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r3, 0x14c(r3)
    and r3, r3, r0
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    stw r0, 0x87c(r3)
    lwz r3, 0x87c(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x87c(r3)
    andc r0, r4, r0
    stw r0, 0x87c(r3)
    lwz r3, 0x87c(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x87c(r3)
    and r0, r4, r0
    stw r0, 0x87c(r3)
    lwz r3, 0x87c(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x87c(r3)
    or r0, r4, r0
    stw r0, 0x87c(r3)
    lwz r3, 0x87c(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x87c(r3)
    xor r0, r4, r0
    stw r0, 0x87c(r3)
    lwz r3, 0x87c(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r3, 0x87c(r3)
    and r3, r3, r0
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    stw r0, 0x880(r3)
    lwz r3, 0x880(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x880(r3)
    andc r0, r4, r0
    stw r0, 0x880(r3)
    lwz r3, 0x880(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x880(r3)
    and r0, r4, r0
    stw r0, 0x880(r3)
    lwz r3, 0x880(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x880(r3)
    or r0, r4, r0
    stw r0, 0x880(r3)
    lwz r3, 0x880(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x880(r3)
    xor r0, r4, r0
    stw r0, 0x880(r3)
    lwz r3, 0x880(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r3, 0x880(r3)
    and r3, r3, r0
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x0(r3)
    rlwinm. r4, r4, 0, 7, 7
    beq lbl_800B76B0
    stw r0, 0x150(r3)
    lwz r3, 0x150(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
lbl_800B76B0:
    li r0, 0x0
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x0(r3)
    rlwinm. r4, r4, 0, 7, 7
    beq lbl_800B76F4
    lwz r4, 0x150(r3)
    andc r0, r4, r0
    stw r0, 0x150(r3)
    lwz r3, 0x150(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
lbl_800B76F4:
    li r0, 0x0
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x0(r3)
    rlwinm. r4, r4, 0, 7, 7
    beq lbl_800B7738
    lwz r4, 0x150(r3)
    and r0, r4, r0
    stw r0, 0x150(r3)
    lwz r3, 0x150(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
lbl_800B7738:
    li r0, 0x0
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x0(r3)
    rlwinm. r4, r4, 0, 7, 7
    beq lbl_800B777C
    lwz r4, 0x150(r3)
    or r0, r4, r0
    stw r0, 0x150(r3)
    lwz r3, 0x150(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
lbl_800B777C:
    li r0, 0x0
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x0(r3)
    rlwinm. r4, r4, 0, 7, 7
    beq lbl_800B77C0
    lwz r4, 0x150(r3)
    xor r0, r4, r0
    stw r0, 0x150(r3)
    lwz r3, 0x150(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
lbl_800B77C0:
    li r0, 0x0
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x0(r3)
    rlwinm. r4, r4, 0, 7, 7
    beq lbl_800B77FC
    lwz r3, 0x150(r3)
    and r3, r3, r0
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
lbl_800B77FC:
    li r0, 0x0
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    stw r0, 0x154(r3)
    lwz r3, 0x154(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x154(r3)
    andc r0, r4, r0
    stw r0, 0x154(r3)
    lwz r3, 0x154(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x154(r3)
    and r0, r4, r0
    stw r0, 0x154(r3)
    lwz r3, 0x154(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x154(r3)
    or r0, r4, r0
    stw r0, 0x154(r3)
    lwz r3, 0x154(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x154(r3)
    xor r0, r4, r0
    stw r0, 0x154(r3)
    lwz r3, 0x154(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r3, 0x154(r3)
    and r3, r3, r0
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    stw r0, 0x13c(r3)
    lwz r3, 0x13c(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x13c(r3)
    andc r0, r4, r0
    stw r0, 0x13c(r3)
    lwz r3, 0x13c(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x13c(r3)
    and r0, r4, r0
    stw r0, 0x13c(r3)
    lwz r3, 0x13c(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x13c(r3)
    or r0, r4, r0
    stw r0, 0x13c(r3)
    lwz r3, 0x13c(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x13c(r3)
    xor r0, r4, r0
    stw r0, 0x13c(r3)
    lwz r3, 0x13c(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r3, 0x13c(r3)
    and r3, r3, r0
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    stw r0, 0x144(r3)
    lwz r3, 0x144(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x144(r3)
    andc r0, r4, r0
    stw r0, 0x144(r3)
    lwz r3, 0x144(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x144(r3)
    and r0, r4, r0
    stw r0, 0x144(r3)
    lwz r3, 0x144(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x144(r3)
    or r0, r4, r0
    stw r0, 0x144(r3)
    lwz r3, 0x144(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x144(r3)
    xor r0, r4, r0
    stw r0, 0x144(r3)
    lwz r3, 0x144(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r3, 0x144(r3)
    and r3, r3, r0
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    stw r0, 0x134(r3)
    lwz r3, 0x134(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x134(r3)
    andc r0, r4, r0
    stw r0, 0x134(r3)
    lwz r3, 0x134(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x134(r3)
    and r0, r4, r0
    stw r0, 0x134(r3)
    lwz r3, 0x134(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x134(r3)
    or r0, r4, r0
    stw r0, 0x134(r3)
    lwz r3, 0x134(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r4, 0x134(r3)
    xor r0, r4, r0
    stw r0, 0x134(r3)
    lwz r3, 0x134(r3)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r3, 0x134(r3)
    and r3, r3, r0
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stw r0, 0x4c(r29)
    stw r0, 0x54(r29)
    b lbl_800B7CF4
    lwz r25, 0x8(r30)
    lis r3, 0x4330
    stw r3, 0x68(r1)
    addi r4, r31, 0x19c
    srwi r5, r25, 16
    lfd f2, lbl_80279838(r2)
    extsh r3, r5
    lfs f0, lbl_802797B4(r2)
    xoris r3, r3, 0x8000
    lfs f3, lbl_802797B0(r2)
    stw r3, 0x6c(r1)
    lwz r3, 0x110(r31)
    lfd f1, 0x68(r1)
    fsubs f1, f1, f2
    lfd f2, lbl_802797A8(r2)
    fmuls f0, f1, f0
    fmuls f0, f3, f0
    fmul f30, f2, f0
    frsp f30, f30
    bl movement_set_chr
    lwz r4, 0x1ac(r31)
    extsh r0, r25
    xoris r3, r0, 0x8000
    lwz r5, lbl_8027703C(r13)
    addi r4, r4, 0x2
    lis r0, 0x4330
    rlwinm r4, r4, 0, 16, 29
    lfs f1, 0x19c(r31)
    lfsx f0, r5, r4
    addi r4, r1, 0x30
    stw r3, 0x64(r1)
    fneg f3, f0
    lfd f2, lbl_80279838(r2)
    stw r0, 0x60(r1)
    lfs f0, lbl_802797B4(r2)
    fmadds f4, f30, f3, f1
    lfd f1, 0x60(r1)
    lfs f3, lbl_802797B0(r2)
    fsubs f1, f1, f2
    lfd f2, lbl_802797A8(r2)
    stfs f4, 0x19c(r31)
    lwz r3, 0x1ac(r31)
    fmuls f0, f1, f0
    lwz r5, lbl_8027703C(r13)
    addi r0, r3, 0x2
    lfs f1, 0x1a4(r31)
    srawi r3, r0, 2
    fmuls f0, f3, f0
    addi r0, r3, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfsx f3, r5, r0
    fmul f0, f2, f0
    fmadds f1, f30, f3, f1
    frsp f0, f0
    stfs f1, 0x1a4(r31)
    lfs f1, 0x1a0(r31)
    fadds f0, f1, f0
    stfs f0, 0x1a0(r31)
    lfs f0, 0x19c(r31)
    stfs f0, 0x30(r1)
    lfs f0, 0x1a0(r31)
    stfs f0, 0x34(r1)
    lfs f0, 0x1a4(r31)
    stfs f0, 0x38(r1)
    lwz r3, 0x110(r31)
    bl fn_800655C4
    lwz r3, 0x110(r31)
    addi r4, r31, 0x19c
    bl movement_set_chr
    addi r30, r30, 0xc
    b lbl_800B7CF4
    lwz r0, 0x150(r31)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_800B7CCC
    lwz r3, 0x974(r31)
    lwz r3, 0x4(r3)
    cmplwi r3, 0x0
    beq lbl_800B7CCC
    lwz r3, 0x0(r3)
    lwz r27, 0x40(r3)
lbl_800B7CCC:
    lwz r3, 0x110(r27)
    addi r4, r1, 0x24
    bl movement_set_chr
    lwz r3, 0x110(r31)
    addi r4, r1, 0x24
    bl fn_800655C4
    lwz r3, 0x110(r31)
    addi r4, r31, 0x19c
    bl movement_set_chr
    addi r30, r30, 0x4
lbl_800B7CF4:
    mr r3, r30
lbl_800B7CF8:
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    psq_l f30, 0x98(r1), 0, 0
    lfd f30, 0x90(r1)
    lmw r25, 0x74(r1)
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_800B7D1C() {
    nofralloc
    lfs f2, lbl_80279824(r2)
    lfs f0, lbl_802797C8(r2)
    fmuls f1, f2, f1
    stwu r1, -0x20(r1)
    fcmpo cr0, f1, f0
    ble lbl_800B7D4C
    lfs f0, lbl_80279840(r2)
    fadds f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r3, 0xc(r1)
    b lbl_800B7D60
lbl_800B7D4C:
    lfs f0, lbl_80279840(r2)
    fsubs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r3, 0x14(r1)
lbl_800B7D60:
    subic. r3, r3, 0x1
    bge lbl_800B7D6C
    li r3, 0x0
lbl_800B7D6C:
    addi r1, r1, 0x20
    blr
}

asm void fn_800B7D74() {
    nofralloc
    fabs f0, f1
    frsp f1, f0
    blr
}

asm void fn_800B7D80() {
    nofralloc
    mulli r0, r4, 0xb4
    lwz r3, 0x3c(r3)
    add r3, r3, r0
    lwz r3, 0xa8(r3)
    addi r3, r3, 0x44
    blr
}

asm void seq_opcode_group_23() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stmw r27, 0x2c(r1)
    lwz r29, 0x0(r5)
    mr r31, r5
    mr r30, r4
    extrwi r0, r29, 8, 8
    cmplwi r0, 0x13
    bgt lbl_800B830C
    lis r5, jumptable_8020F260@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020F260@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80062928
    b lbl_800B830C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_800627C8
    b lbl_800B830C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80061A10
    b lbl_800B830C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80060D04
    b lbl_800B830C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r5, 0xc(r1)
    mr r0, r3
    extrwi r4, r29, 8, 16
    lwz r3, 0x0(r5)
    mr r31, r0
    bl fn_8006196C
    b lbl_800B830C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r6, 0xc(r1)
    lwz r5, 0x5c(r30)
    lwz r3, 0x0(r6)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    bl fn_80061E08
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800B830C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_800624B0
    b lbl_800B830C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x5c(r30)
    mr r31, r3
    addi r0, r4, 0x4
    stw r0, 0x5c(r30)
    b lbl_800B830C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_800619CC
    b lbl_800B830C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80061870
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800B830C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80061764
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800B830C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    mr r31, r3
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r31)
    lwz r4, 0x8(r1)
    srwi r0, r0, 16
    lwz r3, 0x0(r3)
    lwz r4, 0x0(r4)
    extsh r5, r0
    bl fn_80061510
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    stw r3, 0x54(r30)
    b lbl_800B830C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    mr r31, r3
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r31)
    lwz r4, 0x8(r1)
    srwi r0, r0, 16
    lwz r3, 0x0(r3)
    lwz r4, 0x0(r4)
    extsh r5, r0
    bl fn_800612AC
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    stw r3, 0x54(r30)
    b lbl_800B830C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    mr r31, r3
    lwz r3, 0xc(r1)
    lwz r5, 0x0(r31)
    lwz r4, 0x8(r1)
    srwi r0, r5, 16
    lwz r3, 0x0(r3)
    extsh r6, r5
    lwz r4, 0x0(r4)
    extsh r5, r0
    bl fn_800611B4
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    stw r3, 0x54(r30)
    b lbl_800B830C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r6, 0x8(r1)
    lis r5, lbl_802261D8@ha
    lwz r4, 0xc(r1)
    addi r5, r5, lbl_802261D8@l
    lwz r0, 0x0(r6)
    mr r31, r3
    lwz r6, 0x0(r4)
    li r27, 0x0
    mulli r0, r0, 0xb4
    lwz r4, 0x221c(r5)
    lwz r3, 0x3c(r6)
    lwz r29, 0x2220(r5)
    add r3, r3, r0
    lwz r28, 0x40(r4)
    lwz r3, 0xa8(r3)
    cmplwi r29, 0x0
    lfs f31, lbl_80279844(r2)
    lfs f0, 0x50(r3)
    stfs f0, 0x10(r1)
    lfs f0, 0x60(r3)
    stfs f0, 0x14(r1)
    lfs f0, 0x70(r3)
    stfs f0, 0x18(r1)
    beq lbl_800B8130
    addi r3, r1, 0x10
    addi r4, r29, 0x19c
    bl PSVECDistance
    lfs f0, lbl_80279844(r2)
    fcmpo cr0, f0, f1
    ble lbl_800B8130
    fmr f31, f1
    mr r27, r29
lbl_800B8130:
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r29, 0x2224(r3)
    cmplwi r29, 0x0
    beq lbl_800B8160
    addi r3, r1, 0x10
    addi r4, r29, 0x19c
    bl PSVECDistance
    fcmpo cr0, f31, f1
    ble lbl_800B8160
    fmr f31, f1
    mr r27, r29
lbl_800B8160:
    cmplwi r28, 0x0
    beq lbl_800B81A8
    lfs f1, 0xf0(r28)
    addi r3, r1, 0x10
    lfs f0, lbl_802797C8(r2)
    addi r4, r1, 0x1c
    stfs f1, 0x1c(r1)
    stfs f0, 0x20(r1)
    lfs f0, 0xf8(r28)
    stfs f0, 0x24(r1)
    bl PSVECDistance
    lfd f0, lbl_80279830(r2)
    fadd f0, f1, f0
    frsp f0, f0
    fcmpo cr0, f31, f0
    ble lbl_800B81A8
    fmr f31, f0
    li r27, 0x0
lbl_800B81A8:
    stfs f31, 0x4c(r30)
    stw r27, 0x54(r30)
    b lbl_800B830C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r3, 0xc(r1)
    lwz r28, 0x0(r4)
    lwz r27, 0x0(r3)
    mulli r31, r28, 0xb4
    b lbl_800B81FC
lbl_800B81E0:
    lwz r0, 0x3c(r27)
    mr r3, r27
    lfs f1, lbl_80279848(r2)
    add r4, r0, r31
    bl fn_800A0370
    addi r31, r31, 0xb4
    addi r28, r28, 0x1
lbl_800B81FC:
    lwz r3, 0x0(r30)
    addi r0, r3, 0x1
    cmplw r28, r0
    blt lbl_800B81E0
    addi r31, r30, 0x4
    b lbl_800B830C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80061FF4
    b lbl_800B830C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_8009D1CC
    b lbl_800B830C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80060B8C
    b lbl_800B830C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    mr r30, r3
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r30)
    lwz r4, 0x0(r3)
    cmpwi r0, 0x1
    beq lbl_800B82E8
    bge lbl_800B8308
    cmpwi r0, 0x0
    bge lbl_800B82C4
    b lbl_800B8308
lbl_800B82C4:
    lwz r3, 0x8(r1)
    lwz r5, 0x3c(r4)
    lwz r0, 0x0(r3)
    lwz r4, 0x4(r30)
    mulli r0, r0, 0xb4
    add r3, r5, r0
    lwz r3, 0xa8(r3)
    bl HSD_JObjSetFlagsAll
    b lbl_800B8308
lbl_800B82E8:
    lwz r3, 0x8(r1)
    lwz r5, 0x3c(r4)
    lwz r0, 0x0(r3)
    lwz r4, 0x4(r30)
    mulli r0, r0, 0xb4
    add r3, r5, r0
    lwz r3, 0xa8(r3)
    bl HSD_JObjClearFlagsAll
lbl_800B8308:
    addi r31, r30, 0x8
lbl_800B830C:
    mr r3, r31
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    lmw r27, 0x2c(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void seq_opcode_group_22() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stmw r26, 0x58(r1)
    mr r29, r5
    mr r30, r4
    lwz r27, 0x0(r5)
    extrwi r0, r27, 8, 8
    cmplwi r0, 0x29
    bgt lbl_800B9440
    lis r5, jumptable_8020F2B0@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020F2B0@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r7, r29
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r29, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_800299DC
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r29, r3
    lwz r3, 0x0(r4)
    bl fn_800299D8
    b lbl_800B9440
    mr r7, r29
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r29, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80020010
    b lbl_800B9440
    mr r7, r29
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r29, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80029964
    b lbl_800B9440
    mr r7, r29
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r29, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_8001FC74
    b lbl_800B9440
    mr r7, r29
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r29, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_8001EC94
    b lbl_800B9440
    mr r7, r29
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r29, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_8001EA8C
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r29, r3
    lfs f3, lbl_8027984C(r2)
    lwz r27, 0x0(r4)
    lfs f1, 0x184(r27)
    addi r3, r27, 0x210
    lfs f0, 0x180(r27)
    fmuls f2, f3, f1
    lfs f1, 0x188(r27)
    fmuls f0, f3, f0
    fctiwz f2, f2
    fctiwz f0, f0
    stfd f2, 0x28(r1)
    stfd f0, 0x30(r1)
    lwz r4, 0x2c(r1)
    lwz r5, 0x34(r1)
    bl MATH_800127f4_
    lwz r0, 0x50(r27)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_800B850C
    addi r4, r27, 0x210
    addi r3, r27, 0x21c
    mr r5, r4
    bl PSMTXMultVec
    b lbl_800B9440
lbl_800B850C:
    lfs f1, 0x228(r27)
    lfs f0, 0x210(r27)
    fadds f0, f1, f0
    stfs f0, 0x210(r27)
    lfs f1, 0x238(r27)
    lfs f0, 0x214(r27)
    fadds f0, f1, f0
    stfs f0, 0x214(r27)
    lfs f1, 0x248(r27)
    lfs f0, 0x218(r27)
    fadds f0, f1, f0
    stfs f0, 0x218(r27)
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r29, r3
    lfs f3, lbl_8027984C(r2)
    lwz r27, 0x0(r4)
    lfs f1, 0x190(r27)
    addi r3, r27, 0x210
    lfs f0, 0x18c(r27)
    fmuls f2, f3, f1
    lfs f1, 0x194(r27)
    fmuls f0, f3, f0
    fctiwz f2, f2
    fctiwz f0, f0
    stfd f2, 0x30(r1)
    stfd f0, 0x28(r1)
    lwz r4, 0x34(r1)
    lwz r5, 0x2c(r1)
    bl MATH_800127f4_
    lwz r0, 0x50(r27)
    rlwinm. r0, r0, 0, 24, 24
    beq lbl_800B85B0
    addi r4, r27, 0x210
    addi r3, r27, 0x21c
    mr r5, r4
    bl PSMTXMultVec
    b lbl_800B9440
lbl_800B85B0:
    lfs f1, 0x228(r27)
    lfs f0, 0x210(r27)
    fadds f0, f1, f0
    stfs f0, 0x210(r27)
    lfs f1, 0x238(r27)
    lfs f0, 0x214(r27)
    fadds f0, f1, f0
    stfs f0, 0x214(r27)
    lfs f1, 0x248(r27)
    lfs f0, 0x218(r27)
    fadds f0, f1, f0
    stfs f0, 0x218(r27)
    b lbl_800B9440
    lwz r27, 0x5c(r30)
    mr r7, r29
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    lis r5, 0x4330
    lwz r6, 0x0(r27)
    mr r29, r3
    lwz r0, 0x0(r4)
    xoris r6, r6, 0x8000
    stw r5, 0x30(r1)
    xoris r4, r0, 0x8000
    lwz r3, 0x5c(r30)
    stw r6, 0x34(r1)
    lfd f1, lbl_80279838(r2)
    addi r0, r3, 0x8
    lfd f0, 0x30(r1)
    stw r4, 0x2c(r1)
    fsubs f2, f0, f1
    lfs f3, 0x4(r27)
    stw r5, 0x28(r1)
    lfd f0, 0x28(r1)
    stfs f2, 0x20(r1)
    fsubs f0, f0, f1
    stfs f3, 0x24(r1)
    stfs f0, 0x1c(r1)
    stw r0, 0x5c(r30)
    b lbl_800B9440
    lwz r27, 0x5c(r30)
    mr r7, r29
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    lis r5, 0x4330
    lwz r6, 0x0(r27)
    mr r29, r3
    lwz r0, 0x0(r4)
    xoris r6, r6, 0x8000
    stw r5, 0x30(r1)
    xoris r4, r0, 0x8000
    lwz r3, 0x5c(r30)
    stw r6, 0x34(r1)
    lfd f1, lbl_80279838(r2)
    addi r0, r3, 0x8
    lfd f0, 0x30(r1)
    stw r4, 0x2c(r1)
    fsubs f2, f0, f1
    lfs f3, 0x4(r27)
    stw r5, 0x28(r1)
    lfd f0, 0x28(r1)
    stfs f2, 0x14(r1)
    fsubs f0, f0, f1
    stfs f3, 0x18(r1)
    stfs f0, 0x10(r1)
    stw r0, 0x5c(r30)
    b lbl_800B9440
    mr r7, r29
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r28, r3
    lwz r5, 0xc(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    stw r0, 0x24(r3)
    lwz r0, 0x0(r28)
    srwi r0, r0, 16
    extsh r0, r0
    stw r0, 0x1c(r3)
    lwz r0, 0x0(r28)
    extsh r0, r0
    stw r0, 0x20(r3)
    lwz r0, 0x50(r3)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_800B8738
    lwz r5, 0x24(r3)
    addi r4, r3, 0x21c
    lwz r6, 0x1c(r3)
    li r8, 0x1
    lwz r7, 0x20(r3)
    bl fn_8001DE8C
    b lbl_800B8750
lbl_800B8738:
    lwz r5, 0x24(r3)
    addi r4, r3, 0x21c
    lwz r6, 0x1c(r3)
    li r8, 0x0
    lwz r7, 0x20(r3)
    bl fn_8001DE8C
lbl_800B8750:
    addi r29, r28, 0x4
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lfs f0, 0x0(r3)
    addi r29, r3, 0xc
    lwz r4, 0xc(r1)
    fneg f0, f0
    lfd f1, lbl_802797A8(r2)
    lwz r4, 0x0(r4)
    stfs f0, 0x180(r4)
    lfs f0, 0x4(r3)
    fneg f0, f0
    stfs f0, 0x184(r4)
    lfs f0, 0x8(r3)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x188(r4)
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lfs f0, 0x0(r3)
    addi r29, r3, 0xc
    lwz r4, 0xc(r1)
    fneg f0, f0
    lfd f1, lbl_802797A8(r2)
    lwz r4, 0x0(r4)
    stfs f0, 0x18c(r4)
    lfs f0, 0x4(r3)
    fneg f0, f0
    stfs f0, 0x190(r4)
    lfs f0, 0x8(r3)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x194(r4)
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    addi r29, r3, 0x8
    lwz r0, 0x0(r3)
    lwz r4, 0x0(r4)
    srwi r0, r0, 16
    extsh r0, r0
    stw r0, 0x5c(r4)
    lwz r0, 0x0(r3)
    extsh r0, r0
    stw r0, 0x6c(r4)
    lwz r0, 0x4(r3)
    srwi r0, r0, 16
    extsh r0, r0
    stw r0, 0x7c(r4)
    lwz r0, 0x4(r3)
    extsh r0, r0
    stw r0, 0x8c(r4)
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    addi r29, r3, 0x8
    lwz r0, 0x0(r3)
    lwz r4, 0x0(r4)
    srwi r0, r0, 16
    extsh r0, r0
    stw r0, 0x60(r4)
    lwz r0, 0x0(r3)
    extsh r0, r0
    stw r0, 0x70(r4)
    lwz r0, 0x4(r3)
    srwi r0, r0, 16
    extsh r0, r0
    stw r0, 0x80(r4)
    lwz r0, 0x4(r3)
    extsh r0, r0
    stw r0, 0x90(r4)
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    lwz r0, 0x0(r3)
    lwz r4, 0x0(r4)
    lwz r4, 0x50(r4)
    and. r0, r4, r0
    beq lbl_800B88BC
    li r29, 0x0
    b lbl_800B9440
lbl_800B88BC:
    addi r29, r3, 0x4
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lfs f0, 0x0(r3)
    addi r29, r3, 0xc
    lwz r4, 0xc(r1)
    fneg f0, f0
    lfd f1, lbl_802797A8(r2)
    lwz r4, 0x0(r4)
    stfs f0, 0x1b0(r4)
    lfs f0, 0x4(r3)
    fneg f0, f0
    stfs f0, 0x1b4(r4)
    lfs f0, 0x8(r3)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x1b8(r4)
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lfs f0, 0x0(r3)
    addi r29, r3, 0xc
    lwz r4, 0xc(r1)
    fneg f0, f0
    lfd f1, lbl_802797A8(r2)
    lwz r4, 0x0(r4)
    stfs f0, 0x1bc(r4)
    lfs f0, 0x4(r3)
    fneg f0, f0
    stfs f0, 0x1c0(r4)
    lfs f0, 0x8(r3)
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x1c4(r4)
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r29, r3
    lwz r3, 0x0(r4)
    bl fn_8001D71C
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800B9440
    mr r7, r29
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r29, r3
    lwz r5, 0xc(r1)
    li r6, 0x0
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    lwz r5, 0x954(r4)
    bl fn_800200F4
    lwz r3, 0xc(r1)
    li r4, 0x5
    lwz r3, 0x0(r3)
    bl fn_80020010
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r5, 0xc(r1)
    extrwi r4, r27, 8, 16
    addi r29, r3, 0x8
    li r0, 0x0
    lwz r7, 0x0(r5)
    li r6, 0x0
    lfd f1, lbl_802797A8(r2)
    stw r4, 0x2e4(r7)
    mr r5, r7
    lwz r4, 0x0(r3)
    srwi r4, r4, 16
    extsh r4, r4
    stw r4, 0x5c(r7)
    lwz r4, 0x0(r3)
    extsh r4, r4
    stw r4, 0x6c(r7)
    lwz r4, 0x4(r3)
    srwi r4, r4, 16
    extsh r4, r4
    stw r4, 0x7c(r7)
    lwz r3, 0x4(r3)
    extsh r3, r3
    stw r3, 0x2dc(r7)
    stw r0, 0x8c(r7)
    b lbl_800B8B3C
lbl_800B8A30:
    cmpwi r6, 0x10
    li r3, 0x0
    bne lbl_800B8A48
    li r0, 0xf
    stw r0, 0x2e4(r7)
    b lbl_800B8B48
lbl_800B8A48:
    lfs f0, 0x0(r29)
    cmpwi r6, 0x0
    fneg f0, f0
    stfs f0, 0x2ec(r5)
    lfs f0, 0x4(r29)
    fneg f0, f0
    stfs f0, 0x2f0(r5)
    ble lbl_800B8B20
    lfs f3, 0x2f0(r5)
    lfs f0, 0x2e4(r5)
    lfs f2, lbl_80279850(r2)
    fsubs f3, f3, f0
    fcmpo cr0, f3, f2
    bge lbl_800B8AC8
    lfs f0, lbl_80279854(r2)
    b lbl_800B8A90
lbl_800B8A88:
    fadds f3, f3, f0
    addi r3, r3, 0x1
lbl_800B8A90:
    fcmpo cr0, f3, f2
    blt lbl_800B8A88
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x34(r1)
    lfd f3, lbl_80279838(r2)
    stw r0, 0x30(r1)
    lfs f4, lbl_80279854(r2)
    lfd f2, 0x30(r1)
    lfs f0, 0x2f0(r5)
    fsubs f2, f2, f3
    fmadds f0, f4, f2, f0
    stfs f0, 0x2f0(r5)
    b lbl_800B8B20
lbl_800B8AC8:
    lfs f2, lbl_80279858(r2)
    fcmpo cr0, f3, f2
    cror eq, gt, eq
    bne lbl_800B8B20
    lfs f0, lbl_80279854(r2)
    b lbl_800B8AE8
lbl_800B8AE0:
    fsubs f3, f3, f0
    addi r3, r3, 0x1
lbl_800B8AE8:
    fcmpo cr0, f3, f2
    cror eq, gt, eq
    beq lbl_800B8AE0
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x34(r1)
    lfd f3, lbl_80279838(r2)
    stw r0, 0x30(r1)
    lfs f4, lbl_80279854(r2)
    lfd f2, 0x30(r1)
    lfs f0, 0x2f0(r5)
    fsubs f2, f2, f3
    fnmsubs f0, f4, f2, f0
    stfs f0, 0x2f0(r5)
lbl_800B8B20:
    lfs f0, 0x8(r29)
    addi r29, r29, 0xc
    addi r6, r6, 0x1
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x2f4(r5)
    addi r5, r5, 0xc
lbl_800B8B3C:
    lwz r0, 0x2e4(r7)
    cmpw r6, r0
    blt lbl_800B8A30
lbl_800B8B48:
    lfs f0, 0x2ec(r7)
    addi r4, r7, 0x5ec
    addi r5, r7, 0x2ec
    addi r6, r7, 0x46c
    stfs f0, 0x1b0(r7)
    lfs f0, 0x2f0(r7)
    stfs f0, 0x1b4(r7)
    lfs f0, 0x2f4(r7)
    stfs f0, 0x1b8(r7)
    lwz r0, 0x2e4(r7)
    mulli r0, r0, 0xc
    add r3, r7, r0
    lfs f0, 0x2e0(r3)
    stfs f0, 0x180(r7)
    lwz r0, 0x2e4(r7)
    mulli r0, r0, 0xc
    add r3, r7, r0
    lfs f0, 0x2e4(r3)
    stfs f0, 0x184(r7)
    lwz r0, 0x2e4(r7)
    mulli r0, r0, 0xc
    add r3, r7, r0
    lfs f0, 0x2e8(r3)
    stfs f0, 0x188(r7)
    lwz r3, 0x2e4(r7)
    bl fn_8002774C
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r5, 0xc(r1)
    extrwi r4, r27, 8, 16
    addi r29, r3, 0x8
    li r0, 0x0
    lwz r7, 0x0(r5)
    li r6, 0x0
    lfd f1, lbl_802797A8(r2)
    stw r4, 0x2e8(r7)
    mr r5, r7
    lwz r4, 0x0(r3)
    srwi r4, r4, 16
    extsh r4, r4
    stw r4, 0x60(r7)
    lwz r4, 0x0(r3)
    extsh r4, r4
    stw r4, 0x70(r7)
    lwz r4, 0x4(r3)
    srwi r4, r4, 16
    extsh r4, r4
    stw r4, 0x80(r7)
    lwz r3, 0x4(r3)
    extsh r3, r3
    stw r3, 0x2e0(r7)
    stw r0, 0x90(r7)
    b lbl_800B8D30
lbl_800B8C24:
    cmpwi r6, 0x10
    li r3, 0x0
    bne lbl_800B8C3C
    li r0, 0xf
    stw r0, 0x2e8(r7)
    b lbl_800B8D3C
lbl_800B8C3C:
    lfs f0, 0x0(r29)
    cmpwi r6, 0x0
    fneg f0, f0
    stfs f0, 0x3ac(r5)
    lfs f0, 0x4(r29)
    fneg f0, f0
    stfs f0, 0x3b0(r5)
    ble lbl_800B8D14
    lfs f3, 0x3b0(r5)
    lfs f0, 0x3a4(r5)
    lfs f2, lbl_80279850(r2)
    fsubs f3, f3, f0
    fcmpo cr0, f3, f2
    bge lbl_800B8CBC
    lfs f0, lbl_80279854(r2)
    b lbl_800B8C84
lbl_800B8C7C:
    fadds f3, f3, f0
    addi r3, r3, 0x1
lbl_800B8C84:
    fcmpo cr0, f3, f2
    blt lbl_800B8C7C
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x34(r1)
    lfd f3, lbl_80279838(r2)
    stw r0, 0x30(r1)
    lfs f4, lbl_80279854(r2)
    lfd f2, 0x30(r1)
    lfs f0, 0x3b0(r5)
    fsubs f2, f2, f3
    fmadds f0, f4, f2, f0
    stfs f0, 0x3b0(r5)
    b lbl_800B8D14
lbl_800B8CBC:
    lfs f2, lbl_80279858(r2)
    fcmpo cr0, f3, f2
    cror eq, gt, eq
    bne lbl_800B8D14
    lfs f0, lbl_80279854(r2)
    b lbl_800B8CDC
lbl_800B8CD4:
    fsubs f3, f3, f0
    addi r3, r3, 0x1
lbl_800B8CDC:
    fcmpo cr0, f3, f2
    cror eq, gt, eq
    beq lbl_800B8CD4
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x34(r1)
    lfd f3, lbl_80279838(r2)
    stw r0, 0x30(r1)
    lfs f4, lbl_80279854(r2)
    lfd f2, 0x30(r1)
    lfs f0, 0x3b0(r5)
    fsubs f2, f2, f3
    fnmsubs f0, f4, f2, f0
    stfs f0, 0x3b0(r5)
lbl_800B8D14:
    lfs f0, 0x8(r29)
    addi r29, r29, 0xc
    addi r6, r6, 0x1
    fmul f0, f1, f0
    frsp f0, f0
    stfs f0, 0x3b4(r5)
    addi r5, r5, 0xc
lbl_800B8D30:
    lwz r0, 0x2e8(r7)
    cmpw r6, r0
    blt lbl_800B8C24
lbl_800B8D3C:
    lfs f0, 0x3ac(r7)
    addi r4, r7, 0x62c
    addi r5, r7, 0x3ac
    addi r6, r7, 0x52c
    stfs f0, 0x1bc(r7)
    lfs f0, 0x3b0(r7)
    stfs f0, 0x1c0(r7)
    lfs f0, 0x3b4(r7)
    stfs f0, 0x1c4(r7)
    lwz r0, 0x2e8(r7)
    mulli r0, r0, 0xc
    add r3, r7, r0
    lfs f0, 0x3a0(r3)
    stfs f0, 0x18c(r7)
    lwz r0, 0x2e8(r7)
    mulli r0, r0, 0xc
    add r3, r7, r0
    lfs f0, 0x3a4(r3)
    stfs f0, 0x190(r7)
    lwz r0, 0x2e8(r7)
    mulli r0, r0, 0xc
    add r3, r7, r0
    lfs f0, 0x3a8(r3)
    stfs f0, 0x194(r7)
    lwz r3, 0x2e8(r7)
    bl fn_8002774C
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    addi r29, r3, 0x4
    lwz r0, 0x0(r3)
    lwz r3, 0x0(r4)
    stw r0, 0x2dc(r3)
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    addi r29, r3, 0x4
    lwz r0, 0x0(r3)
    lwz r3, 0x0(r4)
    stw r0, 0x2e0(r3)
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r29, r3
    lwz r3, 0x0(r4)
    lfs f0, 0xe4(r3)
    stfs f0, 0x1b0(r3)
    lfs f0, 0xe8(r3)
    stfs f0, 0x1b4(r3)
    lfs f0, 0xec(r3)
    stfs f0, 0x1b8(r3)
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    mr r29, r3
    lwz r3, 0x0(r4)
    lfs f0, 0xf0(r3)
    stfs f0, 0x1bc(r3)
    lfs f0, 0xf4(r3)
    stfs f0, 0x1c0(r3)
    lfs f0, 0xf8(r3)
    stfs f0, 0x1c4(r3)
    b lbl_800B9440
    mr r7, r29
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r29, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_8001D624
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800B9440
    bl fn_8001D7C8
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    lwz r3, 0x4c(r30)
    lwz r4, 0x4(r29)
    bl HSD_CObjSetFlags
    addi r29, r29, 0x8
    b lbl_800B9440
    mr r7, r29
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lfs f0, 0x0(r3)
    addi r29, r3, 0xc
    lwz r5, 0x8(r1)
    lwz r4, 0xc(r1)
    fneg f0, f0
    lwz r5, 0x0(r5)
    lwz r4, 0x0(r4)
    lfs f1, lbl_8027985C(r2)
    stfs f0, 0x180(r4)
    lfs f0, 0x4(r3)
    fneg f0, f0
    stfs f0, 0x184(r4)
    lfs f0, 0x1c4(r5)
    fmuls f0, f1, f0
    stfs f0, 0x188(r4)
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    addi r29, r3, 0x4
    lfs f0, 0x0(r3)
    lwz r3, 0x0(r4)
    stfs f0, 0x198(r3)
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    addi r29, r3, 0x4
    lfs f0, 0x0(r3)
    lwz r3, 0x0(r4)
    stfs f0, 0x1c8(r3)
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    addi r29, r3, 0x8
    lwz r0, 0x0(r3)
    lwz r4, 0x0(r4)
    srwi r0, r0, 16
    extsh r0, r0
    stw r0, 0x64(r4)
    lwz r0, 0x0(r3)
    extsh r0, r0
    stw r0, 0x74(r4)
    lwz r0, 0x4(r3)
    srwi r0, r0, 16
    extsh r0, r0
    stw r0, 0x84(r4)
    lwz r0, 0x4(r3)
    extsh r0, r0
    stw r0, 0x94(r4)
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    addi r29, r3, 0x4
    lfs f0, 0x0(r3)
    lwz r3, 0x0(r4)
    stfs f0, 0x1a4(r3)
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    addi r29, r3, 0x4
    lfs f0, 0x0(r3)
    lwz r3, 0x0(r4)
    stfs f0, 0x1d4(r3)
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    addi r29, r3, 0x8
    lwz r0, 0x0(r3)
    lwz r4, 0x0(r4)
    srwi r0, r0, 16
    extsh r0, r0
    stw r0, 0x68(r4)
    lwz r0, 0x0(r3)
    extsh r0, r0
    stw r0, 0x78(r4)
    lwz r0, 0x4(r3)
    srwi r0, r0, 16
    extsh r0, r0
    stw r0, 0x88(r4)
    lwz r0, 0x4(r3)
    extsh r0, r0
    stw r0, 0x98(r4)
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    mr r31, r3
    lwz r4, 0xc(r1)
    lwz r3, 0x0(r3)
    li r0, 0x0
    lwz r7, 0x0(r4)
    srwi r3, r3, 16
    extsh r3, r3
    stw r3, 0x29c(r7)
    lwz r3, 0x0(r31)
    extsh r3, r3
    stw r3, 0x2a0(r7)
    lwz r3, 0x4(r31)
    srwi r3, r3, 16
    extsh r3, r3
    stw r3, 0x2a4(r7)
    lwz r3, 0x4(r31)
    extsh r3, r3
    stw r3, 0x2a8(r7)
    lwz r3, 0x0(r7)
    rlwinm r3, r3, 0, 3, 1
    stw r3, 0x0(r7)
    stw r0, 0x2bc(r7)
    stw r0, 0x2c0(r7)
    lwz r0, 0x29c(r7)
    lwz r3, 0x2a0(r7)
    lwz r6, 0x2a4(r7)
    clrlwi r4, r0, 16
    lwz r0, 0x2a8(r7)
    clrlwi r5, r3, 16
    lwz r3, 0x670(r7)
    clrlwi r6, r6, 16
    clrlwi r7, r0, 16
    bl HSD_CObjSetScissorx4
    addi r29, r31, 0x8
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r1)
    li r0, 0x0
    addi r29, r3, 0xc
    lwz r5, 0x0(r4)
    lwz r4, 0x0(r5)
    oris r4, r4, 0x2000
    stw r4, 0x0(r5)
    lwz r4, 0x0(r3)
    srwi r4, r4, 16
    extsh r4, r4
    stw r4, 0x2ac(r5)
    lwz r4, 0x0(r3)
    extsh r4, r4
    stw r4, 0x2b0(r5)
    lwz r4, 0x4(r3)
    srwi r4, r4, 16
    extsh r4, r4
    stw r4, 0x2b4(r5)
    lwz r4, 0x4(r3)
    extsh r4, r4
    stw r4, 0x2b8(r5)
    lwz r3, 0x8(r3)
    srwi r3, r3, 16
    extsh r3, r3
    stw r3, 0x2bc(r5)
    stw r0, 0x2c0(r5)
    b lbl_800B9440
    mr r7, r29
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r28, r3
    lwz r5, 0xc(r1)
    li r0, -0x1
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    stw r4, 0x24(r3)
    lwz r4, 0x0(r28)
    srwi r4, r4, 16
    extsh r4, r4
    stw r4, 0x1c(r3)
    stw r0, 0x20(r3)
    lwz r0, 0x50(r3)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_800B91A8
    lwz r5, 0x24(r3)
    addi r4, r3, 0x21c
    lwz r6, 0x1c(r3)
    li r7, 0x1
    bl fn_8001D8E4
    b lbl_800B91BC
lbl_800B91A8:
    lwz r5, 0x24(r3)
    addi r4, r3, 0x21c
    lwz r6, 0x1c(r3)
    li r7, 0x0
    bl fn_8001D8E4
lbl_800B91BC:
    addi r29, r28, 0x4
    b lbl_800B9440
    mr r7, r29
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x8(r1)
    li r29, 0x0
    lwz r30, 0x0(r4)
    lwz r0, 0x0(r3)
    stw r0, 0x24(r30)
    lwz r3, 0x24(r30)
    lwz r0, 0x0(r31)
    lwz r26, 0x34(r3)
    srwi r0, r0, 16
    extsh r0, r0
    mr r27, r26
    stw r0, 0x1c(r30)
    lwz r0, 0x0(r31)
    extsh r0, r0
    stw r0, 0x20(r30)
    lwz r0, 0x4(r31)
    srwi r0, r0, 16
    extsh r28, r0
lbl_800B9224:
    lwz r3, 0xbc(r27)
    cmplwi r3, 0x0
    beq lbl_800B9298
    lwz r0, 0x1c(r3)
    cmpw r0, r28
    bne lbl_800B9298
    slwi r0, r29, 2
    add r3, r26, r0
    lwz r0, 0xbc(r3)
    stw r0, 0x24(r30)
    lwz r0, 0x50(r30)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_800B9278
    lwz r5, 0xbc(r3)
    mr r3, r30
    lwz r6, 0x1c(r30)
    addi r4, r30, 0x21c
    lwz r7, 0x20(r30)
    li r8, 0x1
    bl fn_8001DE8C
    b lbl_800B92F0
lbl_800B9278:
    lwz r5, 0xbc(r3)
    mr r3, r30
    lwz r6, 0x1c(r30)
    addi r4, r30, 0x21c
    lwz r7, 0x20(r30)
    li r8, 0x0
    bl fn_8001DE8C
    b lbl_800B92F0
lbl_800B9298:
    lwz r0, 0x50(r30)
    rlwinm. r0, r0, 0, 23, 23
    beq lbl_800B92C4
    lwz r5, 0x24(r30)
    mr r3, r30
    lwz r6, 0x1c(r30)
    addi r4, r30, 0x21c
    lwz r7, 0x20(r30)
    li r8, 0x1
    bl fn_8001DE8C
    b lbl_800B92E0
lbl_800B92C4:
    lwz r5, 0x24(r30)
    mr r3, r30
    lwz r6, 0x1c(r30)
    addi r4, r30, 0x21c
    lwz r7, 0x20(r30)
    li r8, 0x0
    bl fn_8001DE8C
lbl_800B92E0:
    addi r29, r29, 0x1
    addi r27, r27, 0x4
    cmpwi r29, 0x3
    blt lbl_800B9224
lbl_800B92F0:
    addi r29, r31, 0x8
    b lbl_800B9440
    mr r6, r29
    addi r5, r1, 0xc
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0xc(r3)
    lis r6, 0x4330
    lwz r0, 0x0(r3)
    addi r29, r3, 0x10
    xoris r5, r4, 0x8000
    lwz r4, 0x4(r3)
    xoris r0, r0, 0x8000
    stw r6, 0x30(r1)
    xoris r4, r4, 0x8000
    lwz r3, 0x8(r3)
    stw r0, 0x34(r1)
    xoris r0, r3, 0x8000
    lfd f5, lbl_80279838(r2)
    lfd f0, 0x30(r1)
    stw r5, 0x2c(r1)
    fsubs f1, f0, f5
    lwz r3, 0xc(r1)
    stw r6, 0x28(r1)
    lwz r3, 0x0(r3)
    lfd f0, 0x28(r1)
    stw r4, 0x3c(r1)
    fsubs f0, f0, f5
    stw r6, 0x38(r1)
    lfd f2, 0x38(r1)
    fdivs f4, f1, f0
    stw r5, 0x44(r1)
    stw r6, 0x40(r1)
    lfd f1, 0x40(r1)
    stw r0, 0x4c(r1)
    stw r6, 0x48(r1)
    lfd f0, 0x48(r1)
    fsubs f3, f2, f5
    fsubs f2, f1, f5
    stw r5, 0x54(r1)
    fsubs f1, f0, f5
    stw r6, 0x50(r1)
    fdivs f2, f3, f2
    lfd f0, 0x50(r1)
    stfs f4, 0x2c4(r3)
    fsubs f0, f0, f5
    stfs f2, 0x2c8(r3)
    fdivs f0, f1, f0
    stfs f0, 0x2cc(r3)
    b lbl_800B9440
    mr r7, r29
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x8(r1)
    mr r29, r3
    lwz r0, 0x0(r4)
    cmpwi r0, 0x1
    beq lbl_800B9408
    bge lbl_800B93E8
    cmpwi r0, 0x0
    bge lbl_800B93F4
    b lbl_800B943C
lbl_800B93E8:
    cmpwi r0, 0x3
    bge lbl_800B943C
    b lbl_800B941C
lbl_800B93F4:
    lwz r3, 0xc(r1)
    lwz r4, 0x0(r29)
    lwz r3, 0x0(r3)
    bl HSD_CObjSetFlags
    b lbl_800B943C
lbl_800B9408:
    lwz r3, 0xc(r1)
    lwz r4, 0x0(r29)
    lwz r3, 0x0(r3)
    bl HSD_CObjClearFlags
    b lbl_800B943C
lbl_800B941C:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl HSD_CObjGetFlags
    lwz r0, 0x0(r29)
    lwz r5, 0xc(r1)
    or r4, r3, r0
    lwz r3, 0x0(r5)
    bl HSD_CObjSetFlags
lbl_800B943C:
    addi r29, r29, 0x4
lbl_800B9440:
    mr r3, r29
    lmw r26, 0x58(r1)
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm seqw* seq_opcode_group_21(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stfd f31, 0x90(r1)
    psq_st f31, 0x98(r1), 0, 0
    stmw r27, 0x7c(r1)
    lwz r31, 0x0(r5)
    mr r29, r5
    mr r27, r3
    mr r28, r4
    extrwi r0, r31, 8, 8
    cmplwi r0, 0x20
    bgt lbl_800BA17C
    lis r5, jumptable_8020F358@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020F358@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r7, r29
    addi r5, r1, 0x14
    addi r6, r1, 0x10
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r29, r3
    lwz r5, 0x14(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl check_new_action
    stw r3, 0x4c(r28)
    stw r3, 0x54(r28)
    b lbl_800BA17C
    mr r6, r29
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x14(r1)
    mr r29, r3
    lwz r3, 0x0(r4)
    bl fn_8002C6E0
    b lbl_800BA17C
    mr r6, r29
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x14(r1)
    mr r29, r3
    lwz r3, 0x0(r4)
    bl fn_80060ABC
    b lbl_800BA17C
    mr r6, r29
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x14(r1)
    mr r29, r3
    lwz r3, 0x0(r4)
    bl fn_80060AA0
    lwz r3, 0x14(r1)
    lwz r3, 0x0(r3)
    bl fn_80060A80
    b lbl_800BA17C
    srwi r0, r31, 8
    mr r6, r29
    extsb r0, r0
    addi r5, r1, 0x14
    mr r29, r0
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    mr r28, r3
    lwz r0, 0x0(r3)
    extsh r0, r0
    cmpwi r0, 0x1
    bne lbl_800B9578
    lfs f1, lbl_80279860(r2)
    b lbl_800B95B8
lbl_800B9578:
    xoris r3, r0, 0x8000
    lis r0, 0x4330
    stw r3, 0x5c(r1)
    lfd f2, lbl_80279838(r2)
    stw r0, 0x58(r1)
    lfs f0, lbl_802797B4(r2)
    lfd f1, 0x58(r1)
    lfs f3, lbl_802797B0(r2)
    fsubs f1, f1, f2
    lfd f2, lbl_802797A8(r2)
    lfd f4, lbl_80279868(r2)
    fmuls f0, f1, f0
    fmuls f0, f3, f0
    fmul f0, f2, f0
    fmul f1, f4, f0
    frsp f1, f1
lbl_800B95B8:
    lfs f0, lbl_802797C8(r2)
    mr r4, r29
    stfs f1, 0x50(r1)
    addi r6, r1, 0x44
    lwz r3, 0x14(r1)
    stfs f0, 0x44(r1)
    stfs f0, 0x48(r1)
    stfs f0, 0x4c(r1)
    lwz r0, 0x0(r28)
    lwz r3, 0x0(r3)
    srwi r0, r0, 16
    extsh r5, r0
    bl create_hitbox
    lwz r6, 0x14(r1)
    mr r4, r3
    lwz r5, 0x4(r28)
    lwz r3, 0x0(r6)
    bl unused_switch
    addi r29, r28, 0x8
    b lbl_800BA17C
    mr r6, r29
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    mr r28, r3
    lwz r6, 0x0(r3)
    lwz r0, 0x4(r28)
    srwi r3, r31, 8
    lwz r7, 0x14(r1)
    srwi r5, r6, 16
    extsb r4, r3
    srwi r0, r0, 16
    lwz r3, 0x0(r7)
    extsh r6, r6
    extsh r5, r5
    extsh r7, r0
    bl set_pow_dmg_grd
    addi r29, r28, 0x8
    b lbl_800BA17C
    mr r6, r29
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    mr r28, r3
    lwz r3, 0x14(r1)
    lwz r0, 0x0(r28)
    lwz r3, 0x0(r3)
    srwi r4, r0, 16
    extsh r0, r0
    extsh r4, r4
    neg r5, r0
    bl set_ang_dir
    addi r29, r28, 0x4
    b lbl_800BA17C
    mr r6, r29
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    mr r28, r3
    lwz r3, 0x14(r1)
    lwz r5, 0x0(r28)
    srwi r0, r31, 8
    extsb r4, r0
    lwz r3, 0x0(r3)
    srwi r0, r5, 16
    extsh r6, r5
    extsh r5, r0
    bl set_hitbox_timer
    lwz r3, 0x14(r1)
    lwz r3, 0x0(r3)
    bl fn_80016B4C
    addi r29, r28, 0x4
    b lbl_800BA17C
    mr r6, r29
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r5, 0x14(r1)
    mr r6, r3
    srwi r0, r31, 8
    lwz r3, 0x0(r5)
    extsb r4, r0
    mr r29, r6
    bl transform_chr_model
    b lbl_800BA17C
    mr r6, r29
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r6, 0x14(r1)
    mr r7, r3
    srwi r0, r31, 8
    li r5, 0x1
    lwz r3, 0x0(r6)
    extsb r4, r0
    mr r29, r7
    bl fn_8001ADA4
    b lbl_800BA17C
    mr r6, r29
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r5, 0x14(r1)
    mr r6, r3
    srwi r0, r31, 8
    lwz r3, 0x0(r5)
    extsb r4, r0
    mr r29, r6
    bl fn_8001B05C
    b lbl_800BA17C
    mr r6, r29
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r5, 0x14(r1)
    mr r6, r3
    srwi r0, r31, 8
    lwz r3, 0x0(r5)
    extsb r4, r0
    mr r29, r6
    bl rev2_knockback_modify
    b lbl_800BA17C
    mr r6, r29
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    mr r28, r3
    lwz r3, 0x14(r1)
    lwz r0, 0x0(r28)
    lwz r3, 0x0(r3)
    srwi r0, r0, 16
    extsh r4, r0
    bl set_rev
    lwz r3, 0x14(r1)
    lwz r0, 0x0(r28)
    lwz r3, 0x0(r3)
    extsh r4, r0
    bl set_rev2
    addi r29, r28, 0x4
    b lbl_800BA17C
    mr r6, r29
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r5, 0x14(r1)
    mr r6, r3
    srwi r0, r31, 8
    lwz r3, 0x0(r5)
    extsb r4, r0
    mr r29, r6
    bl set_rev
    b lbl_800BA17C
    mr r6, r29
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r5, 0x14(r1)
    mr r6, r3
    srwi r0, r31, 8
    lwz r3, 0x0(r5)
    extsb r4, r0
    mr r29, r6
    bl set_rev2
    b lbl_800BA17C
    mr r6, r29
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x14(r27)
    mr r29, r3
    lwz r5, 0x14(r1)
    lwz r0, 0x8(r4)
    lwz r5, 0x0(r5)
    ori r0, r0, 0x10
    stw r0, 0x8(r4)
    lwz r3, 0x958(r5)
    cmplwi r3, 0x0
    beq lbl_800B986C
    lwz r4, 0x38(r3)
    lwz r3, 0x38(r5)
    lwz r0, 0x2c(r4)
    lwz r3, 0x1c(r3)
    stw r0, 0x5c(r3)
    b lbl_800BA17C
lbl_800B986C:
    lwz r4, 0x40(r5)
    lwz r3, 0x38(r5)
    lwz r4, 0x38(r4)
    lwz r3, 0x1c(r3)
    lwz r0, 0x2c(r4)
    stw r0, 0x5c(r3)
    b lbl_800BA17C
    mr r6, r29
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x14(r1)
    mr r29, r3
    lwz r3, 0x0(r4)
    bl fn_80034860
    b lbl_800BA17C
    srwi r0, r31, 8
    mr r6, r29
    extsb r30, r0
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    mr r31, r3
    lis r4, 0x4330
    lwz r3, 0x0(r3)
    stw r4, 0x58(r1)
    extsh r0, r3
    srwi r3, r3, 16
    xoris r0, r0, 0x8000
    lfd f3, lbl_80279838(r2)
    stw r0, 0x5c(r1)
    extsh r0, r3
    lfs f2, lbl_802797B4(r2)
    mr r5, r0
    lfd f0, 0x58(r1)
    lfs f4, lbl_802797B0(r2)
    fsubs f0, f0, f3
    lfd f5, lbl_802797A8(r2)
    stw r4, 0x60(r1)
    fmuls f0, f0, f2
    stw r4, 0x68(r1)
    fmuls f0, f4, f0
    fmul f0, f5, f0
    frsp f0, f0
    stfs f0, 0x34(r1)
    lwz r0, 0x4(r31)
    srwi r3, r0, 16
    extsh r0, r0
    extsh r3, r3
    xoris r3, r3, 0x8000
    xoris r0, r0, 0x8000
    stw r3, 0x64(r1)
    stw r0, 0x6c(r1)
    lfd f1, 0x60(r1)
    lfd f0, 0x68(r1)
    fsubs f1, f1, f3
    fsubs f0, f0, f3
    fmuls f1, f1, f2
    fmuls f0, f0, f2
    fmuls f1, f4, f1
    fmuls f0, f4, f0
    fmul f1, f5, f1
    fmul f0, f5, f0
    frsp f1, f1
    frsp f0, f0
    stfs f1, 0x38(r1)
    stfs f0, 0x3c(r1)
    lwz r0, 0x8(r31)
    srwi r0, r0, 16
    extsh r0, r0
    cmpwi r0, 0x1
    bne lbl_800B998C
    lfs f0, lbl_80279860(r2)
    b lbl_800B99B8
lbl_800B998C:
    xoris r0, r0, 0x8000
    stw r4, 0x70(r1)
    lfd f1, lbl_80279868(r2)
    stw r0, 0x74(r1)
    lfd f0, 0x70(r1)
    fsubs f0, f0, f3
    fmuls f0, f0, f2
    fmuls f0, f4, f0
    fmul f0, f5, f0
    fmul f0, f1, f0
    frsp f0, f0
lbl_800B99B8:
    stfs f0, 0x40(r1)
    mr r4, r30
    lwz r3, 0x14(r1)
    addi r6, r1, 0x34
    lwz r3, 0x0(r3)
    bl create_hitbox
    lwz r6, 0x14(r1)
    mr r4, r3
    lwz r5, 0xc(r31)
    lwz r3, 0x0(r6)
    bl unused_switch
    addi r29, r31, 0x10
    b lbl_800BA17C
    mr r7, r29
    addi r5, r1, 0x14
    addi r6, r1, 0x10
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r29, r3
    lwz r5, 0x14(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl set_timer_decrement
    b lbl_800BA17C
    srwi r0, r31, 8
    mr r6, r29
    extsb r29, r0
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    mr r28, r3
    lwz r0, 0x0(r3)
    extsh r0, r0
    cmpwi r0, 0x1
    bne lbl_800B9A48
    lfs f1, lbl_80279860(r2)
    b lbl_800B9A88
lbl_800B9A48:
    xoris r3, r0, 0x8000
    lis r0, 0x4330
    stw r3, 0x74(r1)
    lfd f2, lbl_80279838(r2)
    stw r0, 0x70(r1)
    lfs f0, lbl_802797B4(r2)
    lfd f1, 0x70(r1)
    lfs f3, lbl_802797B0(r2)
    fsubs f1, f1, f2
    lfd f2, lbl_802797A8(r2)
    lfd f4, lbl_80279868(r2)
    fmuls f0, f1, f0
    fmuls f0, f3, f0
    fmul f0, f2, f0
    fmul f1, f4, f0
    frsp f1, f1
lbl_800B9A88:
    lfs f0, lbl_802797C8(r2)
    mr r4, r29
    stfs f1, 0x30(r1)
    addi r6, r1, 0x24
    lwz r7, 0x14(r1)
    stfs f0, 0x24(r1)
    stfs f0, 0x28(r1)
    stfs f0, 0x2c(r1)
    lwz r3, 0x0(r28)
    lwz r0, 0x8(r28)
    srwi r5, r3, 16
    lwz r3, 0x0(r7)
    srwi r0, r0, 16
    lfs f1, 0xc(r28)
    extsh r5, r5
    extsh r7, r0
    bl fn_8003CE10
    lwz r6, 0x14(r1)
    mr r4, r3
    lwz r5, 0x4(r28)
    lwz r3, 0x0(r6)
    bl unused_switch
    addi r29, r28, 0x10
    b lbl_800BA17C
    mr r6, r29
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r4, 0x14(r1)
    mr r29, r3
    lwz r0, 0x0(r4)
    stw r0, lbl_80277228(r13)
    b lbl_800BA17C
    mr r7, r29
    addi r5, r1, 0x14
    addi r6, r1, 0x10
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r5, 0x14(r1)
    lis r4, lbl_80240310@ha
    lwz r7, 0x10(r1)
    mr r29, r3
    lwz r0, 0x0(r5)
    addi r5, r4, lbl_80240310@l
    li r8, 0x10
    stw r0, 0x0(r5)
    slwi r4, r8, 2
    subfic r0, r8, 0x11
    lwz r3, 0x0(r7)
    add r4, r5, r4
    stw r3, 0x4(r5)
    lwz r3, 0x0(r7)
    stw r3, 0x8(r5)
    lwz r3, 0x0(r7)
    stw r3, 0xc(r5)
    lwz r3, 0x0(r7)
    stw r3, 0x10(r5)
    lwz r3, 0x0(r7)
    stw r3, 0x14(r5)
    lwz r3, 0x0(r7)
    stw r3, 0x18(r5)
    lwz r3, 0x0(r7)
    stw r3, 0x1c(r5)
    lwz r3, 0x0(r7)
    stw r3, 0x20(r5)
    lwz r3, 0x0(r7)
    stw r3, 0x24(r5)
    lwz r3, 0x0(r7)
    stw r3, 0x28(r5)
    lwz r3, 0x0(r7)
    stw r3, 0x2c(r5)
    lwz r3, 0x0(r7)
    stw r3, 0x30(r5)
    lwz r3, 0x0(r7)
    stw r3, 0x34(r5)
    lwz r3, 0x0(r7)
    stw r3, 0x38(r5)
    lwz r3, 0x0(r7)
    stw r3, 0x3c(r5)
    lwz r3, 0x0(r7)
    stw r3, 0x40(r5)
    mtctr r0
    cmpwi r8, 0x11
    bge lbl_800BA17C
lbl_800B9BD0:
    lwz r0, 0x0(r7)
    stwu r0, 0x4(r4)
    bdnz lbl_800B9BD0
    b lbl_800BA17C
    mr r7, r29
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r6, 0xc(r1)
    la r4, lbl_80277220(r13)
    lwz r5, 0x8(r1)
    mr r29, r3
    lfs f0, 0x0(r6)
    stfs f0, lbl_80277220(r13)
    lfs f0, 0x0(r5)
    stfs f0, 0x4(r4)
    b lbl_800BA17C
    mr r6, r29
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    mr r31, r3
    lwz r4, lbl_80277228(r13)
    lwz r0, 0x0(r3)
    extsh r3, r0
    srwi r0, r0, 16
    cmpwi r3, 0x5b
    or r5, r4, r0
    beq lbl_800B9D64
    lwz r4, 0x14(r1)
    clrlwi r0, r5, 28
    mulli r3, r3, 0xb4
    lwz r4, 0x0(r4)
    cmpwi r0, 0x1
    lwz r4, 0x110(r4)
    lwz r4, 0x3c(r4)
    add r3, r4, r3
    lwz r3, 0xa8(r3)
    lfs f0, 0x50(r3)
    stfs f0, 0x18(r1)
    lfs f0, 0x60(r3)
    stfs f0, 0x1c(r1)
    lfs f0, 0x70(r3)
    stfs f0, 0x20(r1)
    beq lbl_800B9CA4
    bge lbl_800B9C90
    cmpwi r0, 0x0
    bge lbl_800B9C9C
    b lbl_800B9CB0
lbl_800B9C90:
    cmpwi r0, 0x3
    bge lbl_800B9CB0
    b lbl_800B9CAC
lbl_800B9C9C:
    li r30, 0x616
    b lbl_800B9CB0
lbl_800B9CA4:
    li r30, 0x636
    b lbl_800B9CB0
lbl_800B9CAC:
    li r30, 0x626
lbl_800B9CB0:
    rlwinm r0, r5, 0, 24, 27
    cmpwi r0, 0x10
    beq lbl_800B9CCC
    bge lbl_800B9CD0
    cmpwi r0, 0x0
    beq lbl_800B9CD0
    b lbl_800B9CD0
lbl_800B9CCC:
    ori r30, r30, 0x1
lbl_800B9CD0:
    rlwinm r0, r5, 0, 20, 23
    cmpwi r0, 0x100
    beq lbl_800B9D28
    bge lbl_800B9D64
    cmpwi r0, 0x0
    beq lbl_800B9CEC
    b lbl_800B9D64
lbl_800B9CEC:
    lfd f1, lbl_802797A8(r2)
    lis r3, lbl_80240310@ha
    lfs f0, 0x4(r31)
    addi r4, r3, lbl_80240310@l
    lfs f2, lbl_802797C8(r2)
    addi r3, r1, 0x18
    fmul f1, f1, f0
    clrlwi r9, r30, 16
    li r5, 0x0
    li r6, 0x10
    li r7, 0x0
    li r8, 0x0
    frsp f1, f1
    bl fn_8007DA6C
    b lbl_800B9D64
lbl_800B9D28:
    lfd f1, lbl_802797A8(r2)
    lis r3, lbl_80240310@ha
    lfs f0, 0x4(r31)
    ori r0, r30, 0x400
    addi r4, r3, lbl_80240310@l
    lfs f2, lbl_802797C8(r2)
    fmul f1, f1, f0
    addi r3, r1, 0x18
    clrlwi r9, r0, 16
    la r5, lbl_80277220(r13)
    li r6, 0x10
    lis r7, 0x1000
    frsp f1, f1
    li r8, 0x0
    bl fn_8007DA6C
lbl_800B9D64:
    addi r29, r31, 0x8
    b lbl_800BA17C
    mr r7, r29
    addi r5, r1, 0x14
    addi r6, r1, 0x10
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x14(r1)
    li r0, 0x0
    mr r29, r3
    lwz r4, 0x0(r4)
    stw r0, 0x4c(r28)
    stw r0, 0x54(r28)
    lwz r3, 0x10(r1)
    lwz r0, 0x0(r3)
    cmpwi r0, 0x0
    bge lbl_800B9DD4
    lwz r3, 0x0(r4)
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_800BA17C
    rlwinm r3, r3, 0, 22, 19
    li r0, 0x1
    stw r3, 0x0(r4)
    lwz r3, 0x0(r4)
    ori r3, r3, 0x400
    stw r3, 0x0(r4)
    stw r0, 0x4c(r28)
    stw r0, 0x54(r28)
    b lbl_800BA17C
lbl_800B9DD4:
    lwz r3, 0x0(r4)
    rlwinm. r0, r3, 0, 29, 29
    bne lbl_800BA17C
    rlwinm r3, r3, 0, 22, 19
    li r0, 0x1
    stw r3, 0x0(r4)
    lwz r3, 0x0(r4)
    ori r3, r3, 0x800
    stw r3, 0x0(r4)
    stw r0, 0x4c(r28)
    stw r0, 0x54(r28)
    b lbl_800BA17C
    mr r7, r29
    addi r5, r1, 0x14
    addi r6, r1, 0x10
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r29, r3
    lwz r5, 0x14(r1)
    lwz r3, 0x0(r4)
    lwz r4, 0x0(r5)
    srawi r0, r3, 31
    xor r30, r0, r3
    subf r30, r0, r30
    cmpwi r30, 0x200
    blt lbl_800B9E58
    lwz r3, 0x0(r4)
    li r0, 0x1
    rlwinm r3, r3, 0, 22, 19
    stw r3, 0x0(r4)
    stw r0, 0x4c(r28)
    stw r0, 0x54(r28)
    b lbl_800BA17C
lbl_800B9E58:
    li r3, 0x0
    li r4, 0x5
    bl init_tpl2
    cmpwi r30, 0x100
    bge lbl_800B9F00
    xoris r3, r30, 0x8000
    lis r0, 0x4330
    stw r3, 0x74(r1)
    lwz r3, 0x10(r1)
    stw r0, 0x70(r1)
    lfd f1, lbl_80279838(r2)
    lfd f0, 0x70(r1)
    lwz r0, 0x0(r3)
    fsubs f1, f0, f1
    lfs f0, lbl_802797B4(r2)
    cmpwi r0, 0x0
    fmuls f31, f1, f0
    bge lbl_800B9ECC
    lfs f1, lbl_80279878(r2)
    li r30, 0xf0
    lfs f0, lbl_80279874(r2)
    lfs f2, lbl_80279870(r2)
    fmadds f0, f1, f31, f0
    lfs f1, lbl_80279848(r2)
    fmadds f31, f2, f31, f1
    fctiwz f0, f0
    stfd f0, 0x70(r1)
    lwz r31, 0x74(r1)
    b lbl_800B9F8C
lbl_800B9ECC:
    li r3, 0x26
    bl fn_80084C0C
    lfs f1, lbl_80279878(r2)
    li r30, 0xf0
    lfs f0, lbl_80279874(r2)
    lfs f2, lbl_8027987C(r2)
    fmadds f0, f1, f31, f0
    lfs f1, lbl_80279848(r2)
    fmadds f31, f2, f31, f1
    fctiwz f0, f0
    stfd f0, 0x70(r1)
    lwz r31, 0x74(r1)
    b lbl_800B9F8C
lbl_800B9F00:
    subi r0, r30, 0x100
    lis r4, 0x4330
    xoris r0, r0, 0x8000
    lwz r3, 0x10(r1)
    stw r0, 0x74(r1)
    lwz r0, 0x0(r3)
    stw r4, 0x70(r1)
    lfd f2, lbl_80279838(r2)
    cmpwi r0, 0x0
    lfd f1, 0x70(r1)
    lfs f0, lbl_802797B4(r2)
    fsubs f1, f1, f2
    lfs f2, lbl_80279848(r2)
    fnmsubs f31, f1, f0, f2
    bge lbl_800B9F60
    lfs f0, lbl_80279880(r2)
    li r30, 0xf0
    lfs f1, lbl_80279870(r2)
    fmuls f0, f0, f31
    fmadds f31, f1, f31, f2
    fctiwz f0, f0
    stfd f0, 0x70(r1)
    lwz r31, 0x74(r1)
    b lbl_800B9F8C
lbl_800B9F60:
    li r3, 0x26
    bl fn_80084C0C
    lfs f0, lbl_80279880(r2)
    li r30, 0xf0
    lfs f2, lbl_8027987C(r2)
    fmuls f0, f0, f31
    lfs f1, lbl_80279848(r2)
    fmadds f31, f2, f31, f1
    fctiwz f0, f0
    stfd f0, 0x70(r1)
    lwz r31, 0x74(r1)
lbl_800B9F8C:
    li r3, 0x140
    li r4, 0xf0
    bl fn_80084BB4
    li r3, 0x280
    li r4, 0x1e0
    bl set_tex_stretch
    li r3, 0x10
    bl fn_80084BE4
    fmr f1, f31
    bl fn_80084AB0
    clrlwi r3, r31, 24
    bl set_alpha
    clrlwi r3, r30, 24
    mr r4, r3
    mr r5, r3
    bl set_rgb
    bl fn_800849C0
    li r0, 0x0
    stw r0, 0x4c(r28)
    stw r0, 0x54(r28)
    b lbl_800BA17C
    mr r7, r29
    addi r5, r1, 0x14
    addi r6, r1, 0x10
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x14(r1)
    lis r5, lbl_8022342C@ha
    lwz r6, 0x10(r1)
    addi r5, r5, lbl_8022342C@l
    lwz r7, 0x0(r4)
    lis r4, 0x1
    lwz r0, 0x0(r6)
    mr r29, r3
    li r6, 0x0
    addi r3, r4, -0x8000
    stw r0, 0x10(r7)
    stw r6, 0x60(r5)
    lwz r0, 0x10(r7)
    stw r0, 0x64(r5)
    stw r6, 0x68(r5)
    bl TskSendMsg
    b lbl_800BA17C
    mr r6, r29
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    mr r28, r3
    lwz r3, 0x14(r1)
    lwz r0, 0x0(r28)
    lwz r3, 0x0(r3)
    srwi r0, r0, 16
    extsh r4, r0
    bl chakra_meter_add
    addi r29, r28, 0x4
    b lbl_800BA17C
    mr r6, r29
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r5, 0x14(r1)
    mr r6, r3
    srwi r0, r31, 8
    lwz r3, 0x0(r5)
    extsb r4, r0
    mr r29, r6
    bl fn_8003CD00
    stw r3, 0x4c(r28)
    stw r3, 0x54(r28)
    b lbl_800BA17C
    mr r6, r29
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r6, 0x14(r1)
    mr r7, r3
    srwi r0, r31, 8
    li r4, 0x0
    lwz r3, 0x0(r6)
    extsb r5, r0
    mr r29, r7
    bl fn_8003D2D4
    b lbl_800BA17C
    mr r6, r29
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r6, 0x14(r1)
    mr r7, r3
    srwi r0, r31, 8
    li r4, 0x1
    lwz r3, 0x0(r6)
    extsb r5, r0
    mr r29, r7
    bl fn_8003D2D4
    b lbl_800BA17C
    mr r6, r29
    addi r5, r1, 0x14
    bl SEQ_RegCMD1__FP6_SEQ_TP6SREG_TPPUiPUi
    lwz r5, 0x14(r1)
    mr r29, r3
    li r4, 0x2
    lwz r3, 0x0(r5)
    li r5, 0x0
    bl fn_8003D2D4
    b lbl_800BA17C
    mr r7, r29
    addi r5, r1, 0x14
    addi r6, r1, 0x10
    bl SEQ_RegCMD2__FP6_SEQ_TP6SREG_TPPUiPPUiPUi
    lwz r4, 0x10(r1)
    mr r28, r3
    lwz r0, 0x0(r4)
    cmpwi r0, 0x1
    beq lbl_800BA168
    bge lbl_800BA178
    cmpwi r0, 0x0
    bge lbl_800BA154
    b lbl_800BA178
lbl_800BA154:
    lwz r3, 0x14(r1)
    lfs f1, 0x0(r28)
    lwz r3, 0x0(r3)
    bl set_attack_power
    b lbl_800BA178
lbl_800BA168:
    lwz r3, 0x14(r1)
    lfs f1, 0x0(r28)
    lwz r3, 0x0(r3)
    bl modify_attack_power
lbl_800BA178:
    addi r29, r28, 0x4
lbl_800BA17C:
    mr r3, r29
    psq_l f31, 0x98(r1), 0, 0
    lfd f31, 0x90(r1)
    lmw r27, 0x7c(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}

#else
#include "game/chr.h"

void transform_chr_model(ChrP* c, int x);
#define RES(v) do { s32 v_ = (s32)(v); r->r[0x13] = v_; r->r[0x15] = v_; } while (0)
#define U32AT(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define S32AT(p, o) (((gs32*)((u8*)(p) + (o)))->v)
#define F32AT(p, o) (((gf32*)((u8*)(p) + (o)))->v)
extern GPTR(f32) lbl_8027703C;
#define SIN16(i) (((gf32*)GVP(f32, lbl_8027703C))[(i) & 0x3FFF].v)

/* personaje dueño del script: registro 0x0E del hilo global */
static u8* seq_chr(_SEQ_T* seq) { return DP(u8, DP(SREG_T, seq->reg)->r[0x0E]); }

/* RKO (02/10/26 20:09) — T5.49: grupo 0x21 completo (33 subopcodes). Faltaba 0x18 (y casi todos), y el SEQ-UNIMPL
 * abortaba el manejador de eventos 0x200 del hilo 1 con dos llamadas sin desapilar: la pila del script perdía 8 B por
 * evento hasta pisar la tabla de modelos (g26) y el 0x12/05 caía con un modelo basura. Los callees que siguen en asm
 * son stubs del port. */
#include "guest/ppcfp.h"

extern gf32 lbl_802797B0;   /* 100.0f */
extern gf32 lbl_802797B4;   /* 1/256 */
extern gf32 lbl_802797C8;   /* 0.0f */
extern gf32 lbl_80279848;   /* 1.0f */
extern gf32 lbl_80279860;   /* -24.0f: radio por defecto (valor 1) */
extern gf32 lbl_80279870;   /* 0.05f */
extern gf32 lbl_80279874;   /* 64.0f */
extern gf32 lbl_80279878;   /* 128.0f */
extern gf32 lbl_8027987C;   /* 0.15f */
extern gf32 lbl_80279880;   /* 192.0f */
extern gf64 lbl_802797A8;   /* 0.1 */
extern gf64 lbl_80279868;   /* 0.5 */
extern gu32 lbl_80240310[18];   /* tabla de 0x15 (+0 valor a, +4..+0x44 valor b) para fn_8007DA6C */
extern gu32 lbl_80277220[2];    /* dos floats de 0x16 */
extern gu32 lbl_80277228;       /* bits que 0x17 añade al modo */

s32 check_new_action(void* c, s32 act);
void set_timer_decrement(void* c, s32 v);
void fn_8002C6E0(u8* c);
void fn_80060ABC(u8* c);
void fn_80060AA0(u8* c);
void fn_80060A80(u8* c);
u32 create_hitbox(void* c, s32 kind, s32 bone, f32* pos);
u32 fn_8003CE10(void* c, s32 kind, s32 bone, f32* pos, s32 x, f32 f);
void unused_switch(void* c, u32 hitbox, u32 w);
void set_pow_dmg_grd(void* chr, s32 kind, s32 pow, s32 dmg, s32 grd);
void set_ang_dir(void* c, s32 ang, s32 dir);
void set_hitbox_timer(void* c, s32 kind, s32 t0, s32 t1);
void fn_80016B4C(void* c);
void fn_8001ADA4(u8* c);
void fn_8001B05C(u8* c, s32 x);
void rev2_knockback_modify(void* c, s32 x);
void set_rev(void* c, s32 x);
void set_rev2(void* c, s32 x);
void fn_80034860(void* c);
/* RKO (29/10/26 11:13) — T5.77 (P3): devuelve void* (code_8007a850.c); el 0x33/1B usa el resultado */
void* fn_8007DA6C(f32* pos, void* tbl, void* col, s32 n, u32 flags, s32 e, u32 kind, f32 scale, f32 z);
void init_tpl2(s32 a, u8 mode);
void fn_80084C0C(s32 x);
void fn_80084BB4(s32 x, s32 y);
void set_tex_stretch(s32 w, s32 h);
void fn_80084BE4(s32 x);
void fn_80084AB0(f32 x);
void set_alpha(s32 a);
void set_rgb(s32 r, s32 g, s32 b);
void fn_800849C0(void);
int TskSendMsg(int msg);
void chakra_meter_add(void* c, s32 x);
s32 fn_8003CD00(void* c, s32 x);
void fn_8003D2D4(void* c, s32 a, s32 b);
void set_attack_power(void* c, f32 v);
void modify_attack_power(void* c, f32 v);

/* coordenada de una caja de impacto: s16 / 256 · 100 (fmuls) · 0.1 (en doble) → frsp */
static f64 g21_unit(s32 x) { return lbl_802797A8.v * (f64)PPC_FMULS(lbl_802797B0.v, PPC_FMULS((f32)x, lbl_802797B4.v)); }
static f32 g21_coord(s32 x) { return PPC_FRSP(g21_unit(x)); }
/* radio: 1 → -24 (por defecto); si no, la mitad de la coordenada */
static f32 g21_radius(s32 x) { return x == 1 ? lbl_80279860.v : PPC_FRSP(lbl_80279868.v * g21_unit(x)); }

/* grupo 0x21: acciones del personaje en combate (golpes, cajas de impacto, chakra…) */
seqw* seq_opcode_group_21(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    u32 op = SEQ_W(pc);
    s32 sb = (s8)(op >> 8);
    seqw* a;
    seqw* b;

    switch ((op >> 16) & 0xFF) {
    case 0x00: /* ¿puede el personaje a empezar la acción b? → r19/r21 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(check_new_action(DP(void, SEQ_W(a)), SEQ_W(b)));
        break;
    case 0x01:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_8002C6E0(DP(u8, SEQ_W(a)));
        break;
    case 0x02:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80060ABC(DP(u8, SEQ_W(a)));
        break;
    case 0x03:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80060AA0(DP(u8, SEQ_W(a)));
        fn_80060A80(DP(u8, SEQ_W(a)));
        break;
    case 0x04: { /* caja de impacto en el hueso (s16)w0>>16, centrada, radio (s16)w0; w1 → unused_switch */
        gf32 pos[4];
        u32 h;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        pos[3].v = g21_radius((s16)SEQ_W(pc));
        pos[0].v = lbl_802797C8.v;
        pos[1].v = lbl_802797C8.v;
        pos[2].v = lbl_802797C8.v;
        h = create_hitbox(DP(void, SEQ_W(a)), sb, (s16)(SEQ_W(pc) >> 16), (f32*)(void*)pos);
        unused_switch(DP(void, SEQ_W(a)), h, SEQ_W(pc + 1));
        pc += 2;
        break;
    }
    case 0x05: /* potencia, daño y guardia del golpe de tipo sb */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        set_pow_dmg_grd(DP(void, SEQ_W(a)), sb, (s16)(SEQ_W(pc) >> 16), (s16)SEQ_W(pc), (s16)(SEQ_W(pc + 1) >> 16));
        pc += 2;
        break;
    case 0x06:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        set_ang_dir(DP(void, SEQ_W(a)), (s16)(SEQ_W(pc) >> 16), -(s32)(s16)SEQ_W(pc));
        pc += 1;
        break;
    case 0x07:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        set_hitbox_timer(DP(void, SEQ_W(a)), sb, (s16)(SEQ_W(pc) >> 16), (s16)SEQ_W(pc));
        fn_80016B4C(DP(void, SEQ_W(a)));
        pc += 1;
        break;
    case 0x08: /* transformar el modelo del personaje a al estado sb */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        transform_chr_model(DP(ChrP, SEQ_W(a)), sb);
        break;
    case 0x09: /* volver a la forma 0 (el asm pasa también sb y 1, que fn_8001ADA4 no lee) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_8001ADA4(DP(u8, SEQ_W(a)));
        break;
    case 0x0A:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_8001B05C(DP(u8, SEQ_W(a)), sb);
        break;
    case 0x0B:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        rev2_knockback_modify(DP(void, SEQ_W(a)), sb);
        break;
    case 0x0C:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        set_rev(DP(void, SEQ_W(a)), (s16)(SEQ_W(pc) >> 16));
        set_rev2(DP(void, SEQ_W(a)), (s16)SEQ_W(pc));
        pc += 1;
        break;
    case 0x0D:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        set_rev(DP(void, SEQ_W(a)), sb);
        break;
    case 0x0E:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        set_rev2(DP(void, SEQ_W(a)), sb);
        break;
    case 0x0F: { /* bit 0x10 del registro 2 global; copia +0x2C del JObj de +0x958 (o el de +0x40) en el del modelo */
        u8* c;
        u32 src;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        DP(SREG_T, seq->reg)->r[2] |= 0x10;
        c = DP(u8, SEQ_W(a));
        src = U32AT(c, 0x958) != 0 ? U32AT(DP(u8, U32AT(c, 0x958)), 0x38) : U32AT(DP(u8, U32AT(c, 0x40)), 0x38);
        U32AT(DP(u8, U32AT(DP(u8, U32AT(c, 0x38)), 0x1C)), 0x5C) = U32AT(DP(u8, src), 0x2C);
        break;
    }
    case 0x10:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80034860(DP(void, SEQ_W(a)));
        break;
    case 0x11: { /* caja de impacto con desplazamiento: hueso w0>>16, (x, y, z) = w0, w1>>16, w1; radio w2>>16 */
        gf32 pos[4];
        u32 h;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        pos[0].v = g21_coord((s16)SEQ_W(pc));
        pos[1].v = g21_coord((s16)(SEQ_W(pc + 1) >> 16));
        pos[2].v = g21_coord((s16)SEQ_W(pc + 1));
        pos[3].v = g21_radius((s16)(SEQ_W(pc + 2) >> 16));
        h = create_hitbox(DP(void, SEQ_W(a)), sb, (s16)(SEQ_W(pc) >> 16), (f32*)(void*)pos);
        unused_switch(DP(void, SEQ_W(a)), h, SEQ_W(pc + 3));
        pc += 4;
        break;
    }
    case 0x12: /* T5.34: velocidad de la acción del personaje a */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        set_timer_decrement(DP(void, SEQ_W(a)), SEQ_W(b));
        break;
    case 0x13: { /* caja de impacto con fn_8003CE10: hueso w0>>16, radio w0, (w2>>16, f32 w3); w1 → unused_switch */
        gf32 pos[4];
        u32 h;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        pos[3].v = g21_radius((s16)SEQ_W(pc));
        pos[0].v = lbl_802797C8.v;
        pos[1].v = lbl_802797C8.v;
        pos[2].v = lbl_802797C8.v;
        h = fn_8003CE10(DP(void, SEQ_W(a)), sb, (s16)(SEQ_W(pc) >> 16), (f32*)(void*)pos, (s16)(SEQ_W(pc + 2) >> 16),
                        F32AT(pc, 0xC));
        unused_switch(DP(void, SEQ_W(a)), h, SEQ_W(pc + 1));
        pc += 4;
        break;
    }
    case 0x14:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        lbl_80277228.v = SEQ_W(a);
        break;
    case 0x15: { /* tabla: a y 17 veces b (el asm relee b en cada palabra) */
        int i;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        lbl_80240310[0].v = SEQ_W(a);
        for (i = 1; i <= 17; i++) lbl_80240310[i].v = SEQ_W(b);
        break;
    }
    case 0x16: /* dos floats (copia de bits, lfs/stfs) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        lbl_80277220[0].v = SEQ_W(a);
        lbl_80277220[1].v = SEQ_W(b);
        break;
    case 0x17: { /* efecto en la posición de mundo del hueso (s16)w0 (0x5B = ninguno); modo = lbl_80277228 | w0>>16 */
        u32 mode;
        s32 bone;
        u32 kind = 0;   /* el asm deja r30 del llamante con los modos 3..15 (bits 0-3): basura; aquí 0 */
        gu32 pos[3];

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        bone = (s16)SEQ_W(pc);
        mode = lbl_80277228.v | (SEQ_W(pc) >> 16);
        if (bone != 0x5B) {
            u8* c = DP(u8, SEQ_W(a));
            u32 hues = U32AT(DP(u8, U32AT(c, 0x110)), 0x3C);
            u8* jobj = DP(u8, U32AT(DP(u8, hues + (u32)(bone * 0xB4)), 0xA8));
            f32 scale;

            pos[0].v = U32AT(jobj, 0x50);
            pos[1].v = U32AT(jobj, 0x60);
            pos[2].v = U32AT(jobj, 0x70);
            switch (mode & 0xF) {
            case 0: kind = 0x616; break;
            case 1: kind = 0x636; break;
            case 2: kind = 0x626; break;
            }
            if ((mode & 0xF0) == 0x10) kind |= 1;
            scale = PPC_FRSP(lbl_802797A8.v * (f64)F32AT(pc, 4));
            if ((mode & 0xF00) == 0) {
                fn_8007DA6C((f32*)(void*)pos, (void*)lbl_80240310, NULL, 0x10, 0, 0, kind & 0xFFFF, scale, lbl_802797C8.v);
            } else if ((mode & 0xF00) == 0x100) {
                fn_8007DA6C((f32*)(void*)pos, (void*)lbl_80240310, (void*)lbl_80277220, 0x10, 0x10000000, 0, (kind | 0x400) & 0xFFFF,
                            scale, lbl_802797C8.v);
            }
        }
        pc += 2;
        break;
    }
    case 0x18: { /* bits 0xC00 de *a según el signo de b y el bit 4 → r19/r21 = 1 si cambian */
        gu32* f;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        f = DP(gu32, SEQ_W(a));
        RES(0);
        if ((s32)SEQ_W(b) < 0) {
            if (f->v & 4) {
                f->v &= ~0xC00u;
                f->v |= 0x400;
                RES(1);
            }
        } else if (!(f->v & 4)) {
            f->v &= ~0xC00u;
            f->v |= 0x800;
            RES(1);
        }
        break;
    }
    case 0x19: { /* fundido de pantalla de |b| (0..0x1FF): textura a pantalla completa con alfa y escala */
        gu32* f;
        s32 n;
        f32 t, k;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        n = (s32)SEQ_W(b);
        f = DP(gu32, SEQ_W(a));
        n = n < 0 ? -n : n;
        if (n >= 0x200) {
            f->v &= ~0xC00u;
            RES(1);
            break;
        }
        init_tpl2(0, 5);
        if (n < 0x100) {
            t = PPC_FMULS((f32)n, lbl_802797B4.v);
            if ((s32)SEQ_W(b) < 0) {
                k = PPC_FMADDS(lbl_80279878.v, t, lbl_80279874.v);
                t = PPC_FMADDS(lbl_80279870.v, t, lbl_80279848.v);
            } else {
                fn_80084C0C(0x26);
                k = PPC_FMADDS(lbl_80279878.v, t, lbl_80279874.v);
                t = PPC_FMADDS(lbl_8027987C.v, t, lbl_80279848.v);
            }
        } else {
            t = PPC_FNMSUBS((f32)(n - 0x100), lbl_802797B4.v, lbl_80279848.v);
            if ((s32)SEQ_W(b) < 0) {
                k = PPC_FMULS(lbl_80279880.v, t);
                t = PPC_FMADDS(lbl_80279870.v, t, lbl_80279848.v);
            } else {
                fn_80084C0C(0x26);
                k = PPC_FMULS(lbl_80279880.v, t);
                t = PPC_FMADDS(lbl_8027987C.v, t, lbl_80279848.v);
            }
        }
        n = PPC_FCTIWZ(k);
        fn_80084BB4(0x140, 0xF0);
        set_tex_stretch(0x280, 0x1E0);
        fn_80084BE4(0x10);
        fn_80084AB0(t);
        set_alpha(n & 0xFF);
        set_rgb(0xF0, 0xF0, 0xF0);
        fn_800849C0();
        RES(0);
        break;
    }
    case 0x1A: { /* +0x10 de a = b; mensaje 0x8000 a las tareas con (0, b, 0) en el estado del juego */
        u8* p;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        p = DP(u8, SEQ_W(a));
        U32AT(p, 0x10) = SEQ_W(b);
        U32AT(&lbl_8022342C, 0x60) = 0;   /* GameState (game.h) */
        U32AT(&lbl_8022342C, 0x64) = U32AT(p, 0x10);
        U32AT(&lbl_8022342C, 0x68) = 0;
        TskSendMsg(0x8000);
        break;
    }
    case 0x1B:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        chakra_meter_add(DP(void, SEQ_W(a)), (s16)(SEQ_W(pc) >> 16));
        pc += 1;
        break;
    case 0x1C:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(fn_8003CD00(DP(void, SEQ_W(a)), sb));
        break;
    case 0x1D:
    case 0x1E:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_8003D2D4(DP(void, SEQ_W(a)), ((op >> 16) & 0xFF) - 0x1D, sb);
        break;
    case 0x1F:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_8003D2D4(DP(void, SEQ_W(a)), 2, 0);
        break;
    case 0x20: { /* potencia de ataque: b = 0 fijar, 1 modificar (f32 inmediato) */
        s32 m;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        m = (s32)SEQ_W(b);
        if (m == 1) {
            modify_attack_power(DP(void, SEQ_W(a)), F32AT(pc, 0));
        } else if (m == 0) {
            set_attack_power(DP(void, SEQ_W(a)), F32AT(pc, 0));
        }
        pc += 1;
        break;
    }
    default:
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* grupo 0x24, caso 0x1A: campos de flags del personaje; b / 6 elige el campo y b % 6 la operación
 * (poner, quitar, and, or, xor, comprobar); el resultado (campo != 0) va a los registros 0x13/0x15 */
static const u16 flag_fields[15] = {0x128, 0x130, 0x12C, 0x138, 0x140, 0x148, 0x124, 0x14C,
                                    0x87C, 0x880, 0x150, 0x154, 0x13C, 0x144, 0x134};

/* RKO (02/10/26 21:33) — T5.50: grupo 0x24, caso 0x15 (0x800B5F60-0x800B630C): reproductor de animación del personaje
 * (chr+0x114; su gemelo en +0xC0) y curvas de retroceso. hi = (s16)(w1 >> 16); sb (s8) elige la operación 0-0xD, otro
 * valor no hace nada. 8 y 9 devuelven 0 (el hilo cede) mientras la animación no llegue al frame hi. */
#include "guest/ppcint.h"

extern gf32 lbl_802797D8;   /* 0.0001f */
extern gf32 lbl_80279824;   /* 60.0f */
extern gf32 lbl_80279828;   /* 1/60 */
extern gf32 lbl_8027982C;   /* 200.0f */
extern gf32 lbl_80279840;   /* 0.5f */

f32 getFunctionCurve(void* p, s32 i);
s32 fn_8006C8FC(void* p, f32 t);
void fn_8006D568(void* p, int x);
s32 animation_parse(void* p);
void set_knockback_function_curve(void* c, s32 x, f32 a, f32 b);
void set_knockback_function_curve_2(void* c, s32 x, f32 a, f32 b);

/* 0x800B7D1C: frame de la animación para el tiempo t: redondeo de 60·t al entero más cercano − 1 (mínimo 0) */
s32 fn_800B7D1C(f32 t) {
    f32 x = PPC_FMULS(lbl_80279824.v, t);
    s32 n;

    if (x > lbl_802797C8.v) n = PPC_FCTIWZ((f32)(lbl_80279840.v + x));
    else n = PPC_FCTIWZ((f32)(x - lbl_80279840.v)); /* también NaN (ble salta si no es «mayor») */
    n = (s32)((u32)n - 1);
    return n < 0 ? 0 : n;
}

/* RKO (03/10/26 18:19) — T5.52: 0x800B7D74 y 0x800B7D80, ayudantes del grupo 0x24 (0x08, 0x09, 0x0E, 0x10, 0x17) escritos
 * desde el asm. fn_800B7D74: |x| redondeado a simple. fn_800B7D80: dirección de la matriz (+0x44) del JObj del hueco i del
 * modelo m ([[m+0x3C] + i·0xB4 + 0xA8] + 0x44); aritmética u32 como el asm, que no comprueba nada. */
f32 fn_800B7D74(f32 x) { return PPC_FRSP(__builtin_fabs((f64)x)); }

u32 fn_800B7D80(void* m, s32 i) {
    u32 s = U32AT(m, 0x3C) + (u32)i * 0xB4;

    return U32AT(DP(u8, s), 0xA8) + 0x44;
}

/* reproductor de animación del personaje (+off: 0 el propio, 0xC0 el gemelo); se relee chr+0x114 como el asm */
#define G24_MP(chr, off) DP(u8, U32AT(chr, 0x114) + (off))

/* 0x15/01 y 0x15/0D: ir al frame hi del reproductor (flag 0x40, reinicio si no tiene 0x80, parse) */
static void g24_anim_goto(u8* chr, u32 off, s32 hi) {
    f32 t = getFunctionCurve(G24_MP(chr, off), hi);
    f32 d;

    U32AT(G24_MP(chr, off), 0x0) = U32AT(G24_MP(chr, off), 0x0) | 0x40;
    if (!(U32AT(G24_MP(chr, off), 0x0) & 0x80)) fn_8006D568(G24_MP(chr, off), 0);
    animation_parse(G24_MP(chr, off));
    d = t - lbl_80279828.v;
    F32AT(G24_MP(chr, off), 0xC) = d;
    F32AT(G24_MP(chr, off), 0x18) = d;
    {
        f32 v = getFunctionCurve(G24_MP(chr, off), hi + 1);

        F32AT(G24_MP(chr, off), 0x14) = v;
    }
}

/* 0x15/02, 04 y 07: set_knockback_function_curve_2(chr, x, t, curva en el frame siguiente) */
static void g24_kb2(u8* chr, s32 x) {
    s32 k = fn_8006C8FC(G24_MP(chr, 0), F32AT(G24_MP(chr, 0), 0xC));
    f32 f = getFunctionCurve(G24_MP(chr, 0), k + 1);

    set_knockback_function_curve_2(chr, x, F32AT(G24_MP(chr, 0), 0xC), f);
}

/* 0x15/03, 05 y 06: set_knockback_function_curve(chr, x, curva en k+1, curva en k+2) */
static void g24_kb(u8* chr, s32 x) {
    s32 k = fn_8006C8FC(G24_MP(chr, 0), F32AT(G24_MP(chr, 0), 0xC));
    f32 f2 = getFunctionCurve(G24_MP(chr, 0), k + 2);
    f32 f1 = getFunctionCurve(G24_MP(chr, 0), k + 1);

    set_knockback_function_curve(chr, x, f1, f2);
}

/* RKO (03/10/26 15:11) — T5.51: grupo 0x24, caso 0x14 (0x800B5B74-0x800B5F5C): parámetros de movimiento del personaje
 * (+0x1D0/+0x1D4, +0x1D8, +0x1DC/+0x1E0 y +0x1E4/+0x1E8: ángulo ·16 y velocidad). hi/lo = mitades s16 de la palabra 1;
 * sb (s8) elige la operación 0-0xB, otro valor no hace nada. Velocidad = 0.1 (en doble) · fmuls(100, x / 32768) → frsp. */
extern gf32 lbl_802797B4;   /* 1/256 */
extern gf32 lbl_802797B8;   /* 32768.0f */
extern gf32 lbl_802797BC;   /* 1/128 */
extern gf64 lbl_80279808;   /* 1.25 */
extern gf32 lbl_80279810;   /* 1.25f */
extern gf64 lbl_80279818;   /* -0.390625 */
extern gf32 lbl_80279820;   /* -0.390625f */

u32 HSD_Rand(void);
s32 fn_8003F54C(void* c, s32 x);           /* solo lee c; el asm pone r4 = 0 */
void fn_80017664(void* c, s32 x, s32 y);
s32 fn_80017610(void* c);                  /* RKO (29/10/26 11:29) — T5.77 (P3): devuelve s32 (chr_act.c, P2) */
u32 fn_800B0310(_SEQ_T* seq, s32 off);   /* seq10.c: script + off */
void fn_800655C4(void* m, void* v);
void movement_set_chr(void* m, void* v);

/* fdivs: cociente en doble y redondeo a simple */
static f32 g24_fdivs(f32 a, f32 b) { return PPC_FRSP((f64)a / (f64)b); }
/* 0.1 · fmuls(100, x / 32768), sin redondear a simple (fmul en doble) */
static f64 g24_speed(s32 x) { return lbl_802797A8.v * (f64)PPC_FMULS(lbl_802797B0.v, g24_fdivs((f32)x, lbl_802797B8.v)); }
/* 0.1 · fmuls(100, fmuls(x, 1/256)), sin redondear a simple */
static f64 g24_dist(s32 x) { return lbl_802797A8.v * (f64)PPC_FMULS(lbl_802797B0.v, PPC_FMULS((f32)x, lbl_802797B4.v)); }

static void g24_move(u8* chr, u32 sub, s32 hi, s32 lo) {
    switch (sub) {
    case 0x0: /* ángulo y velocidad de +0x1D0 */
        S32AT(chr, 0x1D0) = (s32)((u32)hi << 4);
        F32AT(chr, 0x1D4) = PPC_FRSP(g24_speed(lo));
        break;
    case 0x1: /* ángulo y velocidad de +0x1E4 */
        S32AT(chr, 0x1E4) = (s32)((u32)hi << 4);
        F32AT(chr, 0x1E8) = PPC_FRSP(g24_speed(lo));
        break;
    case 0x2: /* +0x1DC = −v(hi), +0x1E0 = −v(lo) (fneg antes del frsp) */
        F32AT(chr, 0x1DC) = PPC_FRSP(-g24_speed(hi));
        F32AT(chr, 0x1E0) = PPC_FRSP(-g24_speed(lo));
        break;
    case 0x3:
        F32AT(chr, 0x1D8) = PPC_FRSP(g24_speed(hi));
        break;
    case 0x4: { /* +0x1E4 = +0x1BC; +0x1E8 = d / lo en doble si +0x1C4 > d (ble: con NaN, la otra rama), si no
                 * +0x1C4 / lo en simple; d = 0.1 · fmuls(100, fmuls(hi, 1/256)) */
        f64 d;
        f32 m;

        S32AT(chr, 0x1E4) = S32AT(chr, 0x1BC);
        d = g24_dist(hi);
        m = F32AT(chr, 0x1C4);
        if ((f64)m > d) F32AT(chr, 0x1E8) = PPC_FRSP(d / (f64)lo);
        else F32AT(chr, 0x1E8) = g24_fdivs(m, (f32)lo);
        break;
    }
    case 0x5: /* ángulo = (s16)(+0x1B4 + hi·16) */
        S32AT(chr, 0x1E4) = (s16)((u32)S32AT(chr, 0x1B4) + ((u32)hi << 4));
        F32AT(chr, 0x1E8) = PPC_FRSP(g24_speed(lo));
        break;
    case 0x6:
        S32AT(chr, 0x1E4) = (s32)((u32)hi << 4);
        break;
    case 0x7:
        F32AT(chr, 0x1E0) = PPC_FRSP(-g24_speed(hi));
        break;
    case 0x8: /* +0x1E8 += v(hi) (fmadd en doble) */
        F32AT(chr, 0x1E8) = PPC_FRSP(PPC_FMADD(lbl_802797A8.v, (f64)PPC_FMULS(lbl_802797B0.v, g24_fdivs((f32)hi, lbl_802797B8.v)),
                                               (f64)F32AT(chr, 0x1E8)));
        break;
    case 0x9: { /* como 0x8 y después a [-0.390625, 1.25] (fcmpo + ble/bge: con NaN no se toca) */
        f32 v;

        F32AT(chr, 0x1E8) = PPC_FRSP(PPC_FMADD(lbl_802797A8.v, (f64)PPC_FMULS(lbl_802797B0.v, g24_fdivs((f32)hi, lbl_802797B8.v)),
                                               (f64)F32AT(chr, 0x1E8)));
        v = F32AT(chr, 0x1E8);
        if ((f64)v > lbl_80279808.v) F32AT(chr, 0x1E8) = lbl_80279810.v;
        else if ((f64)v < lbl_80279818.v) F32AT(chr, 0x1E8) = lbl_80279820.v;
        break;
    }
    case 0xA: /* +0x1E8 = fmuls(fmuls(+0x1E8, hi), 1/128) */
        F32AT(chr, 0x1E8) = PPC_FMULS(PPC_FMULS(F32AT(chr, 0x1E8), (f32)hi), lbl_802797BC.v);
        break;
    case 0xB: /* ángulo = +0x1BC + hi·16 (sin recortar a s16) */
        S32AT(chr, 0x1D0) = (s32)((u32)S32AT(chr, 0x1BC) + ((u32)hi << 4));
        F32AT(chr, 0x1D4) = PPC_FRSP(g24_speed(lo));
        break;
    }
}

/* RKO (03/10/26 18:19) — T5.52: resto del grupo 0x24 (0x06-0x08, 0x09/3, 7 y ≥ 0xB, 0x0C-0x10, 0x17, 0x18 y 0x1A con destino
 * c>>4 ≥ 2), escrito desde el asm. Ayudantes y callees: */
extern gf64 lbl_802797C0;   /* 9.0 */
extern gf64 lbl_802797D0;   /* 10.0 */
extern gf64 lbl_802797E0;   /* 1.5 */
extern gf64 lbl_802797E8;   /* 0.8 */
extern gf32 lbl_802797F0;   /* 0.2f */
extern gf64 lbl_802797F8;   /* 99.9999985098839 */
extern gf64 lbl_80279800;   /* 25.0 */
extern gf64 lbl_80279830;   /* 30.0 */

s32 fn_80041FC0(u8* c, s32 a);
void damage_multiplier(void* c, s32 x);
void fn_8003E1B8(void* c, s32 x);
void fn_8003F4D4(void* c, s32 x);
s32 fn_8003D744(void* a, void* b, s32 n, s32 k);
void fn_8001E990(s32 x, s32 y);
void fn_80062440(s32 x, s32 y);       /* solo lee r3; el asm pone r4 = -1 */
void fn_80062478(s32 x);
s32 fn_8006B5AC(void* node, u32 a, u32 b, u32 c, void* l);
s32 sound_queue_add(s32 id, s32 snd, s32 vol, s32 delay, s32 extra);
s32 sound_id_run(void);                /* hojas de 8 B: no leen r3 (el asm pasa el personaje) */
s32 sound_id_land(void);
s32 sound_id_walk(void);
s32 get_disable_water(void);
s32 sound_effect_randomize(u8* c, s32 id, s32 x);
void play_hiki_or_hiki2_sound(u32 x, s32 y);
s32 fn_800654B4(u8* m);
void fn_8006593C(void* m, s32 ang);
f32 fn_80062090(void);
s32 fn_80041790(u8* c, u8* t);            /* el asm pone r5 = 0, que no lee */
s16 fn_80041FF8(u8* c, s32 a);             /* chr_phys.c */
s32 fn_8004189C(void* a, void* b, s32 x);
s32 MATH_vec_zx_atan2(void* v);
void correct_forward_movement_towards_opponent(u8* m, s32 ang);

#define G24_FOE(chr) DP(u8, U32AT(chr, 0x40))

/* (s32)+0x24 / 16 == 3 (srawi + addze: división con signo) */
static int g24_k3(u8* x) { return S32AT(x, 0x24) / 16 == 3; }

/* 0x07: condición b (0-0x1C) para saltar op & 0xFF bytes de más (chr, rival = +0x40, registro 0x15) */
static int g24_cond07(u8* chr, SREG_T* r, u32 b) {
    switch (b) {
    case 0x00: return !(U32AT(chr, 0x24) & 0xF0);
    case 0x01: return (U32AT(chr, 0x24) & 0xF0) != 0;
    case 0x02: return !(U32AT(G24_FOE(chr), 0x24) & 0xF0);
    case 0x03: return (U32AT(G24_FOE(chr), 0x24) & 0xF0) != 0;
    case 0x04: return 1;
    case 0x05: return r->r[0x15] == 0;
    case 0x06: return r->r[0x15] != 0;
    case 0x07: return !(U32AT(chr, 0x24) & 0xF);
    case 0x08: return (U32AT(chr, 0x24) & 0xF) != 0;
    case 0x09: return !(U32AT(G24_FOE(chr), 0x24) & 0xF);
    case 0x0A: return (U32AT(G24_FOE(chr), 0x24) & 0xF) != 0;
    case 0x0B: case 0x0F: return g24_k3(chr);
    case 0x0C: case 0x10: return g24_k3(G24_FOE(chr));
    case 0x0D: case 0x11: return !g24_k3(chr);
    case 0x0E: case 0x12: return !g24_k3(G24_FOE(chr));
    case 0x13: return g24_k3(chr) || !(U32AT(chr, 0x24) & 0xF0);
    case 0x14: return g24_k3(G24_FOE(chr)) || !(U32AT(G24_FOE(chr), 0x24) & 0xF0);
    case 0x15: return (U32AT(chr, 0x24) & 0xF0) != 0 && !g24_k3(chr);
    case 0x16: return (U32AT(G24_FOE(chr), 0x24) & 0xF0) != 0 && !g24_k3(G24_FOE(chr));
    case 0x17: return g24_k3(chr) || !(U32AT(chr, 0x24) & 0xF);
    case 0x18: return g24_k3(G24_FOE(chr)) || !(U32AT(G24_FOE(chr), 0x24) & 0xF);
    case 0x19: return (U32AT(chr, 0x24) & 0xF) != 0 && !g24_k3(chr);
    case 0x1A: return (U32AT(G24_FOE(chr), 0x24) & 0xF) != 0 && !g24_k3(G24_FOE(chr));
    case 0x1B: return !(U32AT(chr, 0x854) & 2);
    case 0x1C: return !(U32AT(chr, 0x854) & 4);
    }
    return 0;
}

/* 0x0D: +0x2DC = 0xF00 si no es negativo; si +0x2E0 no es negativo, se suma a +0x2DC y se pone a 0 */
static void g24_2dc(u8* chr) {
    s32 e;

    if (S32AT(chr, 0x2DC) >= 0) S32AT(chr, 0x2DC) = 0xF00;
    e = S32AT(chr, 0x2E0);
    if (e >= 0) {
        S32AT(chr, 0x2DC) = (s32)((u32)S32AT(chr, 0x2DC) + (u32)e);
        S32AT(chr, 0x2E0) = 0;
    }
}

/* 0x17: id con banco 0xB00 → sonido del personaje (0x300, id + (t+0x844 − 0xB) << 8); otro → 0x30A, id */
static void g24_snd(u8* t, s32 id) {
    if ((id & 0xF00) == 0xB00) sound_queue_add(0x300, (s32)((u32)id + ((u32)(S32AT(t, 0x844) - 0xB) << 8)), 0x7F00, 0, 0);
    else sound_queue_add(0x30A, id, 0x7F00, 0, 0);
}

/* 0x17: id de pasos/carrera/caída: en el escenario 0x17 (agua), con get_disable_water() == 0 el id fijo; si no, el de f */
static s32 g24_step_id(s32 (*f)(void), s32 water) {
    if (S32AT(&lbl_802261D8, 0x80) == 0x17) return get_disable_water() != 0 ? f() : water;
    return f();
}

seqw* seq_opcode_group_24(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    u32 op = SEQ_W(pc);
    u8* chr = seq_chr(seq);

    switch ((op >> 16) & 0xFF) {
    case 0x09: { /* T5.34: colocar: 0 = escenario + (x, z), 1 = uno mismo + (x, z), 2 = el rival + (x, z) */
        void Set__9nlVector3Ffff(gf32* v, f32 x, f32 y, f32 z);
        void fn_8007A81C(gf32* d, gf32* a, gf32* b);
        void* fn_80062050(void);
        f32 fn_80062090(void);
        void fn_800655C4(void* m, void* v);
        void movement_set_chr(void* m, void* v);
        extern gf32 lbl_802797C8;
        extern gf64 lbl_802797A8;
        extern gf32 lbl_802797B0, lbl_802797B4, lbl_802797D8;
        void dJointSetCharacterNoMotionDirection(gf32* d, gf32* s);
        u32 w = SEQ_W(pc + 1);
        u32 foe = U32AT(chr, 0x40);   /* T5.52: DP solo en el caso 2, el único que lo usa (como el asm) */
        gf32 v[3];
        f32 dx = (f32)(lbl_802797A8.v * (f64)(lbl_802797B0.v * ((f32)(s16)(w >> 16) * lbl_802797B4.v)));
        f32 dz = (f32)(lbl_802797A8.v * (f64)(lbl_802797B0.v * ((f32)(s16)w * lbl_802797B4.v)));

        Set__9nlVector3Ffff(v, lbl_802797C8.v, lbl_802797C8.v, lbl_802797C8.v);
        switch ((op >> 8) & 0xFF) {
        /* RKO (03/10/26 18:19) — T5.52: 3, 7 y 0xB-0xE, desde el asm (0x800B47DC-0x800B4BEC); > 0xE solo hace la cola */
        case 3: { /* al hueco 3 del modelo, con altura dz·escala (+0x114 → +4 → +0xA4); topes del hueco y del reproductor */
            f32 s = PPC_FMULS(dz, F32AT(DP(u8, U32AT(DP(u8, U32AT(chr, 0x114)), 4)), 0xA4));
            f32 h;

            v[0].v = F32AT(DP(u8, fn_800B7D80(DP(void, U32AT(chr, 0x110)), 3)), 0xC);
            v[1].v = s + F32AT(DP(u8, fn_800B7D80(DP(void, U32AT(chr, 0x110)), 3)), 0x1C);
            v[2].v = F32AT(DP(u8, fn_800B7D80(DP(void, U32AT(chr, 0x110)), 3)), 0x2C);
            h = PPC_FRSP(lbl_802797D0.v + (f64)s);
            F32AT(DP(u8, U32AT(DP(u8, U32AT(chr, 0x110)), 0x3C)), 0xB8) = lbl_802797C8.v;
            F32AT(DP(u8, U32AT(DP(u8, U32AT(chr, 0x110)), 0x3C)), 0xBC) = lbl_802797C8.v;
            F32AT(DP(u8, U32AT(DP(u8, U32AT(chr, 0x110)), 0x3C)), 0xC0) = h;
            F32AT(DP(u8, U32AT(DP(u8, U32AT(chr, 0x110)), 0x3C)), 0x220) = lbl_802797C8.v;
            F32AT(DP(u8, U32AT(DP(u8, U32AT(chr, 0x110)), 0x3C)), 0x224) = lbl_802797C8.v;
            F32AT(DP(u8, U32AT(DP(u8, U32AT(chr, 0x110)), 0x3C)), 0x228) = lbl_802797C8.v;
            F32AT(DP(u8, U32AT(DP(u8, U32AT(chr, 0x114)), 4)), 0xC0) = lbl_802797C8.v;
            F32AT(DP(u8, U32AT(DP(u8, U32AT(chr, 0x114)), 4)), 0xC4) = lbl_802797C8.v;
            F32AT(DP(u8, U32AT(DP(u8, U32AT(chr, 0x114)), 4)), 0xC8) = h;
            F32AT(DP(u8, U32AT(DP(u8, U32AT(chr, 0x114)), 4)), 0x200) = lbl_802797C8.v;
            F32AT(DP(u8, U32AT(DP(u8, U32AT(chr, 0x114)), 4)), 0x204) = lbl_802797C8.v;
            F32AT(DP(u8, U32AT(DP(u8, U32AT(chr, 0x114)), 4)), 0x208) = lbl_802797C8.v;
            fn_800655C4(DP(void, U32AT(chr, 0x110)), (void*)v);
            break;
        }
        case 7: /* x/z del hueco 3 del modelo, altura de la posición actual */
            dJointSetCharacterNoMotionDirection(v, (gf32*)(chr + 0x19C));
            v[0].v = F32AT(DP(u8, fn_800B7D80(DP(void, U32AT(chr, 0x110)), 3)), 0xC);
            v[2].v = F32AT(DP(u8, fn_800B7D80(DP(void, U32AT(chr, 0x110)), 3)), 0x2C);
            fn_800655C4(DP(void, U32AT(chr, 0x110)), (void*)v);
            break;
        case 0xB: /* a la posición de la pareja [[+0x974] + 4] (o + 8) + (dx, dz), si existe */
        case 0xC: {
            u32 q = U32AT(DP(u8, U32AT(chr, 0x974)), ((op >> 8) & 0xFF) == 0xB ? 4 : 8);

            if (q != 0) {
                movement_set_chr(DP(void, U32AT(DP(u8, U32AT(DP(u8, q), 0)), 0x110)), (void*)v);
                v[0].v = v[0].v + dx;
                v[2].v = v[2].v + dz;
                fn_800655C4(DP(void, U32AT(chr, 0x110)), (void*)v);
            }
            break;
        }
        case 0xD: { /* al revés: la pareja [[+0x974] + 8] a la posición propia + (dx, dz); sin la cola */
            u32 q = U32AT(DP(u8, U32AT(chr, 0x974)), 8);

            if (q == 0) break;
            movement_set_chr(DP(void, U32AT(chr, 0x110)), (void*)v);
            v[0].v = v[0].v + dx;
            v[2].v = v[2].v + dz;
            fn_800655C4(DP(void, U32AT(DP(u8, U32AT(DP(u8, q), 0)), 0x110)), (void*)v);
            {
                u8* o = DP(u8, U32AT(DP(u8, q), 0));

                movement_set_chr(DP(void, U32AT(o, 0x110)), o + 0x19C);
            }
            return pc + 2;
        }
        case 0xE: { /* el gemelo del modelo (+0x124) toma el flag 0x80000, la posición y la orientación del modelo; sin la cola */
            u32 m = U32AT(chr, 0x110);

            if (m != 0) {
                u32 tw = U32AT(DP(u8, m), 0x124);

                if (tw != 0) {
                    gf32 l[3];

                    U32AT(DP(u8, tw), 0x0) = U32AT(DP(u8, m), 0x0) | 0x80000;
                    movement_set_chr(DP(void, m), (void*)l);
                    fn_800655C4(DP(void, tw), (void*)l);
                    fn_8006593C(DP(void, tw), fn_800654B4(DP(u8, m)));
                    return pc + 2;
                }
            }
            break;
        }
        case 0:
            v[0].v = dx + ((gf32*)((u8*)fn_80062050() + 0xC))->v;
            v[1].v = fn_80062090();
            v[2].v = dz + ((gf32*)((u8*)fn_80062050() + 0x2C))->v;
            fn_800655C4(DP(void, U32AT(chr, 0x110)), (void*)v);
            movement_set_chr(DP(void, U32AT(chr, 0x110)), (void*)v);
            break;
        case 1:
            v[0].v = dx;
            v[2].v = dz;
            fn_8007A81C(v, (gf32*)(chr + 0x19C), v);
            fn_800655C4(DP(void, U32AT(chr, 0x110)), (void*)v);
            break;
        case 2:
            v[0].v = dx;
            v[2].v = dz;
            fn_8007A81C(v, (gf32*)(DP(u8, foe) + 0x19C), v);
            fn_800655C4(DP(void, U32AT(DP(u8, foe), 0x110)), (void*)v);
            break;
        case 4: /* bajar al suelo − dx si está por encima */
            dJointSetCharacterNoMotionDirection(v, (gf32*)(chr + 0x19C));
            if (lbl_802797D8.v + (F32AT(chr, 0x1A0) - F32AT(chr, 0x174)) < -dx) {
                v[1].v = F32AT(chr, 0x174) - dx;
                fn_800655C4(DP(void, U32AT(chr, 0x110)), (void*)v);
            }
            break;
        case 5: /* a la altura suelo − dx */
        case 9:
            dJointSetCharacterNoMotionDirection(v, (gf32*)(chr + 0x19C));
            v[1].v = F32AT(chr, 0x174) - dx;
            fn_800655C4(DP(void, U32AT(chr, 0x110)), (void*)v);
            break;
        case 6: /* +0x178 − dx en altura */
            dJointSetCharacterNoMotionDirection(v, (gf32*)(chr + 0x178));
            v[1].v = v[1].v - dx;
            fn_800655C4(DP(void, U32AT(chr, 0x110)), (void*)v);
            break;
        case 8: /* dz en la dirección −(orientación + (s16)hi·16) */
        case 10: { /* dz en la dirección orientación + referencia al rival + (s16)hi·16 */
            s32 ang;

            if (((op >> 8) & 0xFF) == 8) {
                ang = -(S32AT(chr, 0x1B0) + (s16)(w >> 16) * 0x10) + 2;
                v[0].v = dz * SIN16((ang >> 2) + 0x1000);
                v[2].v = dz * -SIN16(ang >> 2);
            } else {
                ang = S32AT(chr, 0x1B0) + (S32AT(chr, 0x1B4) + (s16)(w >> 16) * 0x10 + 2);
                v[0].v = dz * -SIN16(ang >> 2);
                v[2].v = dz * SIN16((ang >> 2) + 0x1000);
            }
            fn_8007A81C(v, (gf32*)(chr + 0x19C), v);
            fn_800655C4(DP(void, U32AT(chr, 0x110)), (void*)v);
            break;
        }
        }
        movement_set_chr(DP(void, U32AT(chr, 0x110)), (void*)(chr + 0x19C));
        pc += 2;
        break;
    }
    case 0x1A: {
        u32 w = SEQ_W(pc + 1);
        u32 b = (op >> 8) & 0xFF, c = op & 0xFF;
        int doit;
        u8* t;

        pc += 2;
        switch (c) { /* condición sobre el personaje */
        case 1: doit = !(U32AT(chr, 0x24) & 0xF); break;
        case 2: doit = (U32AT(chr, 0x24) & 0xF) != 0; break;
        case 3: doit = (s32)U32AT(chr, 0x24) / 16 == 3; break;
        case 4: doit = (U32AT(chr, 0x854) & 2) != 0; break;
        case 5: doit = (U32AT(chr, 0x854) & 4) != 0; break;
        default: doit = 1; break;
        }
        if (!doit) break;
        switch (c >> 4) { /* destino: el personaje o su pareja activa */
        case 0:
            t = chr;
            break;
        case 1: {
            u32 f = U32AT(chr, 0x128);

            if ((f & 0x40000000) && U32AT(chr, 0x954) != 0) t = DP(u8, U32AT(chr, 0x954));
            else if ((f & 0x100000) && U32AT(chr, 0x958) != 0) t = DP(u8, U32AT(chr, 0x958));
            else if ((f & 0x8000) && U32AT(chr, 0x95C) != 0) t = DP(u8, U32AT(chr, 0x95C));
            else t = DP(u8, U32AT(chr, 0x40));
            break;
        }
        default: /* RKO (03/10/26 18:19) — T5.52: c>>4 ≥ 2: el asm deja en r3 el primer argumento (seq) y opera sobre
                  * seq + campo, como el DOL (sin uso en los scripts vistos) */
            t = (u8*)seq;
            break;
        }
        if (b < 6 * 15) {
            gu32* fld = (gu32*)(t + flag_fields[b / 6]);

            if (b / 6 == 10 && !(U32AT(t, 0x0) & 0x01000000)) { /* 0x150: solo acompañantes */
                RES(0);
                break;
            }
            switch (b % 6) {
            case 0: fld->v = w; break;
            case 1: fld->v &= ~w; break;
            case 2: fld->v &= w; break;
            case 3: fld->v |= w; break;
            case 4: fld->v ^= w; break;
            case 5: RES((fld->v & w) != 0); return pc;
            }
            RES(fld->v != 0);
        }
        break;
    }
    /* RKO (03/10/26 15:13) — T5.51: subopcodes pequeños del 0x24 (0x00-0x05, 0x0B, 0x11-0x13, 0x16, 0x19), escritos desde el
     * asm. 0x00-0x05: registro float a con el entero b en unidades del juego (RegCMD2; b se lee antes que a). */
    case 0x00: /* 0x800B3F24: a = 0.1 · fmuls(100, fmuls(b, 1/256)) */
    case 0x03: { /* 0x800B4030: a += lo mismo (fmadd en doble) */
        seqw* a;
        seqw* b;
        s32 x;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        x = (s32)SEQ_W(b);
        if (((op >> 16) & 0xFF) == 0x00) F32AT(a, 0) = PPC_FRSP(g24_dist(x));
        else F32AT(a, 0) = PPC_FRSP(PPC_FMADD(lbl_802797A8.v, (f64)PPC_FMULS(lbl_802797B0.v, PPC_FMULS((f32)x, lbl_802797B4.v)),
                                              (f64)F32AT(a, 0)));
        break;
    }
    case 0x01: /* 0x800B3F84: a = 0.1 · fmuls(100, b / 32768) */
    case 0x04: { /* 0x800B4094: a += lo mismo (fmadd en doble) */
        seqw* a;
        seqw* b;
        s32 x;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        x = (s32)SEQ_W(b);
        if (((op >> 16) & 0xFF) == 0x01) F32AT(a, 0) = PPC_FRSP(g24_speed(x));
        else F32AT(a, 0) = PPC_FRSP(PPC_FMADD(lbl_802797A8.v, (f64)PPC_FMULS(lbl_802797B0.v, g24_fdivs((f32)x, lbl_802797B8.v)),
                                              (f64)F32AT(a, 0)));
        break;
    }
    case 0x02: /* 0x800B3FE4: a = fmuls(b, 1/128) */
    case 0x05: { /* 0x800B40F8: a = fmuls(fmuls(a, b), 1/128) */
        seqw* a;
        seqw* b;
        s32 x;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        x = (s32)SEQ_W(b);
        if (((op >> 16) & 0xFF) == 0x02) F32AT(a, 0) = PPC_FMULS((f32)x, lbl_802797BC.v);
        else F32AT(a, 0) = PPC_FMULS(PPC_FMULS(F32AT(a, 0), (f32)x), lbl_802797BC.v);
        break;
    }
    case 0x0B: /* 0x800B503C: sb == -3: los flags 0x204 del reproductor de animación pasan a ser los de la pareja activa
                * (+0x954 / +0x958 según +0x128) o, si no hay, del rival (+0x40); después animation_parse */
        pc += 1;
        if ((s8)(op >> 8) == -3) {
            u32 f = U32AT(chr, 0x128);
            u8* t;
            u32 x;

            if ((f & 0x40000000) && U32AT(chr, 0x954) != 0) t = DP(u8, U32AT(chr, 0x954));
            else if ((f & 0x100000) && U32AT(chr, 0x958) != 0) t = DP(u8, U32AT(chr, 0x958));
            else t = DP(u8, U32AT(chr, 0x40));
            U32AT(G24_MP(chr, 0), 0x0) = U32AT(G24_MP(chr, 0), 0x0) & ~0x204u;
            x = U32AT(DP(u8, U32AT(t, 0x114)), 0x0) & 0x204;   /* se lee después de borrar (puede ser el mismo) */
            U32AT(G24_MP(chr, 0), 0x0) = U32AT(G24_MP(chr, 0), 0x0) | x;
            animation_parse(G24_MP(chr, 0));
        }
        break;
    case 0x11: /* 0x800B5AEC: saltar a script + p[1] si el byte (op >> 8) <= byte 1 de HSD_Rand(); si no, seguir */
        if (((op >> 8) & 0xFF) <= ((HSD_Rand() >> 8) & 0xFF)) pc = DP(seqw, fn_800B0310(seq, (s32)SEQ_W(pc + 1)));
        else pc += 2;
        break;
    case 0x12: /* 0x800B5B1C: saltar a script + p[1] si chr+0x24 & 0xF0 o fn_8003F54C(chr) != 0; si no, seguir */
        if ((U32AT(chr, 0x24) & 0xF0) != 0 || fn_8003F54C(chr, 0) != 0) pc = DP(seqw, fn_800B0310(seq, (s32)SEQ_W(pc + 1)));
        else pc += 2;
        break;
    case 0x13: /* 0x800B5B58: u16 [chr + 0x7E0 + 2·(s16)chr+0x7F6] = byte (op >> 8) (dirección en u32, como el asm) */
        DP(gu16, GADDR(chr) + 0x7E0 + (u32)((gs16*)(chr + 0x7F6))->v * 2)->v = (u16)((op >> 8) & 0xFF);
        pc += 1;
        break;
    case 0x16: { /* 0x800B630C: s16 de p[1]/p[2] en +0x818..+0x824 según sb (0-3: hi de p[1] en uno; 4: los cuatro) */
        u32 w1 = SEQ_W(pc + 1);
        u32 w2 = SEQ_W(pc + 2);
        s32 hi1 = (s16)(w1 >> 16);

        pc += 3;
        switch ((s8)(op >> 8)) {
        case 0: S32AT(chr, 0x818) = hi1; break;
        case 1: S32AT(chr, 0x81C) = hi1; break;
        case 2: S32AT(chr, 0x820) = hi1; break;
        case 3: S32AT(chr, 0x824) = hi1; break;
        case 4:
            S32AT(chr, 0x818) = hi1;
            S32AT(chr, 0x81C) = (s16)w1;
            S32AT(chr, 0x820) = (s16)(w2 >> 16);
            S32AT(chr, 0x824) = (s16)w2;
            break;
        }
        break;
    }
    case 0x19: { /* 0x800B6BE4: sb 0 = mensaje 0x200 con GS+0x60 = 5 y GS+0x64 = -4 (hi == 0) u 8; 1 = fn_80017664(chr,
                  * (|hi| + 255) / hi, lo); 2 = fn_80017610(chr); otro: nada */
        u32 w = SEQ_W(pc + 1);
        s32 hi = (s16)(w >> 16);
        s32 lo = (s16)w;

        pc += 2;
        switch ((s8)(op >> 8)) {
        case 0:
            U32AT(&lbl_8022342C, 0x60) = 5;
            U32AT(&lbl_8022342C, 0x64) = hi == 0 ? (u32)-4 : 8;
            TskSendMsg(0x200);
            break;
        case 1:
            fn_80017664(chr, PPC_DIVW((hi < 0 ? -hi : hi) + 0xFF, hi), lo);
            break;
        case 2:
            fn_80017610(chr);
            break;
        }
        break;
    }
    /* RKO (03/10/26 15:29) — T5.51: 0x1B y 0x1C (posición del personaje en +0x19C; movement_set_chr la lee del modelo +0x110 y
     * fn_800655C4 la aplica), escritos desde el asm. */
    case 0x1B: { /* 0x800B7B8C: p[2]: hi = avance en la orientación +0x1AC (x += d·−sin, z += d·cos, fmadds), lo = altura */
        u32 w = SEQ_W(pc + 2);
        f32 d = PPC_FRSP(g24_dist((s16)(w >> 16)));
        gf32 v[3];

        movement_set_chr(DP(void, U32AT(chr, 0x110)), chr + 0x19C);
        F32AT(chr, 0x19C) = PPC_FMADDS(d, -SIN16(((u32)S32AT(chr, 0x1AC) + 2) >> 2), F32AT(chr, 0x19C));
        F32AT(chr, 0x1A4) = PPC_FMADDS(d, SIN16((((u32)S32AT(chr, 0x1AC) + 2) >> 2) + 0x1000), F32AT(chr, 0x1A4));
        F32AT(chr, 0x1A0) = F32AT(chr, 0x1A0) + PPC_FRSP(g24_dist((s16)w));
        v[0].v = F32AT(chr, 0x19C);
        v[1].v = F32AT(chr, 0x1A0);
        v[2].v = F32AT(chr, 0x1A4);
        fn_800655C4(DP(void, U32AT(chr, 0x110)), (void*)v);
        movement_set_chr(DP(void, U32AT(chr, 0x110)), chr + 0x19C);
        pc += 3;
        break;
    }
    case 0x1C: { /* 0x800B7CA8: a la posición del rival (+0x40) o, con el bit 0x10000 de +0x150, del +0x40 de [[[+0x974] + 4]]
                  * si existe; después se relee la propia */
        u32 t = U32AT(chr, 0x40);
        gf32 v[3];

        if (U32AT(chr, 0x150) & 0x10000) {
            u32 q = U32AT(DP(u8, U32AT(chr, 0x974)), 4);

            if (q != 0) t = U32AT(DP(u8, U32AT(DP(u8, q), 0)), 0x40);
        }
        movement_set_chr(DP(void, U32AT(DP(u8, t), 0x110)), (void*)v);
        fn_800655C4(DP(void, U32AT(chr, 0x110)), (void*)v);
        movement_set_chr(DP(void, U32AT(chr, 0x110)), chr + 0x19C);
        pc += 1;
        break;
    }
    case 0x14: /* T5.51: parámetros de movimiento (ver g24_move) */
        g24_move(chr, (u32)(s32)(s8)(op >> 8), (s16)(SEQ_W(pc + 1) >> 16), (s16)SEQ_W(pc + 1)); /* extsb + cmplwi */
        pc += 2;
        break;
    case 0x15: { /* T5.50: animación del personaje y curvas de retroceso (ver g24_anim_goto) */
        s32 hi = (s16)(SEQ_W(pc + 1) >> 16);
        u32 sub = (u32)(s32)(s8)(op >> 8); /* extsb + cmplwi: negativos = nada */

        pc += 2;
        switch (sub) {
        case 0x0: /* velocidad: hi / 60 */
            F32AT(G24_MP(chr, 0), 0x14) = (f32)hi / lbl_80279824.v;
            break;
        case 0x1:
            g24_anim_goto(chr, 0, hi);
            break;
        case 0x2:
            g24_kb2(chr, S32AT(chr, 0x2D8));
            break;
        case 0x3:
            g24_kb(chr, hi);
            break;
        case 0x4: { /* x = (s32)(chr+0x1F4 / 200 + hi), tope 15 */
            f32 q = F32AT(chr, 0x1F4) / lbl_8027982C.v;
            s32 x = PPC_FCTIWZ((f32)(q + (f32)hi));

            g24_kb2(chr, x > 15 ? 15 : x);
            break;
        }
        case 0x5:
            g24_kb(chr, S32AT(chr, 0x2E4));
            break;
        case 0x6:
            g24_kb(chr, S32AT(chr, 0x2D8));
            break;
        case 0x7:
            g24_kb2(chr, hi);
            break;
        case 0x8: { /* ceder mientras t + 0.0001 < curva en hi (bge salta si no es «menor»: con un NaN, sigue) */
            f32 c = getFunctionCurve(G24_MP(chr, 0), hi);

            if ((f32)(lbl_802797D8.v + F32AT(G24_MP(chr, 0), 0xC)) < c) pc = NULL;
            break;
        }
        case 0x9: /* ceder mientras el frame actual sea menor que hi */
            if (fn_800B7D1C(F32AT(G24_MP(chr, 0), 0xC)) < hi) pc = NULL;
            break;
        case 0xA: /* registro 0x15 = frame actual − hi */
            r->r[0x15] = (s32)((u32)fn_800B7D1C(F32AT(G24_MP(chr, 0), 0xC)) - (u32)hi);
            break;
        case 0xB: /* registro 0x15 = chr+0x258 / chr+0x238 − hi */
            r->r[0x15] = (s32)((u32)PPC_DIVW(S32AT(chr, 0x258), S32AT(chr, 0x238)) - (u32)hi);
            break;
        case 0xC: /* velocidad del gemelo */
            F32AT(G24_MP(chr, 0), 0xD4) = (f32)hi / lbl_80279824.v;
            break;
        case 0xD:
            g24_anim_goto(chr, 0xC0, hi);
            break;
        }
        break;
    }
    /* RKO (03/10/26 18:19) — T5.52: 0x06 (0x800B414C): giro hacia el ángulo a = (s16)hi·16 en +0x1FC con n pasos en +0x208
     * (·256). b = 0: n = a / ((+0x238·0xB60) / 256) si |fn_80041FC0(chr, +0x1BC)| < a (c = 0) o > a (c ≠ 0), si no 0;
     * b ≠ 0: n = b & 0x7F y el bit 0x80 pone el flag 4 de +0x1CC. c ≠ 0 pone 0x08000000 en +0x12C y n ≠ 0 el 0x20000. */
    case 0x06: {
        u32 b = (op >> 8) & 0xFF, c = op & 0xFF;
        s32 a = (s32)((u32)(s32)(s16)(SEQ_W(pc + 1) >> 16) << 4);
        s32 n;

        pc += 2;
        U32AT(chr, 0x1CC) = U32AT(chr, 0x1CC) & ~4u;
        if (b == 0) {
            s32 d = fn_80041FC0(chr, S32AT(chr, 0x1BC));
            s32 ad = (s32)((u32)(d ^ (d >> 31)) - (u32)(d >> 31));

            if (c == 0 ? ad < a : ad > a) n = PPC_DIVW(a, (s32)((u32)S32AT(chr, 0x238) * 0xB60) / 256);
            else n = 0;
        } else {
            n = (s32)(b & 0x7F);
            if (b & 0x80) U32AT(chr, 0x1CC) = U32AT(chr, 0x1CC) | 4;
        }
        S32AT(chr, 0x1FC) = a;
        S32AT(chr, 0x208) = (s32)((u32)n << 8);
        if (c == 0) U32AT(chr, 0x12C) = U32AT(chr, 0x12C) & ~0x08000000u;
        else U32AT(chr, 0x12C) = U32AT(chr, 0x12C) | 0x08000000u;
        if (n != 0) U32AT(chr, 0x12C) = U32AT(chr, 0x12C) | 0x20000;
        else U32AT(chr, 0x12C) = U32AT(chr, 0x12C) & ~0x20000u;
        break;
    }
    /* RKO (03/10/26 19:03) — T5.52: 0x0A (0x800B4C04): orientación del modelo. Se renuevan +0x1B0 (fn_800654B4) y +0x1AC
     * (fn_80041FF8) y el modelo gira a un ángulo destino − (+0x1B0 − +0x1AC) con fn_8006593C según sb (0-0x11; otro y 8: nada);
     * a = (s16)hi·16, t = pareja activa (+0x954/+0x958), la de [[+0x974]+4] (con 0x10000 en +0x150) o el rival; d = +0x1BC o,
     * con esa pareja, fn_80041790. Al final se renuevan otra vez +0x1B0/+0x1AC (salvo 0x11, que solo da r13/r15). */
    case 0x0A: {
        u32 sb = (op >> 8) & 0xFF;
        u32 f = U32AT(chr, 0x128);
        s32 d = S32AT(chr, 0x1BC);
        u32 t;
        u32 a, x;

        if ((f & 0x40000000) && U32AT(chr, 0x954) != 0) t = U32AT(chr, 0x954);
        else if ((f & 0x100000) && U32AT(chr, 0x958) != 0) t = U32AT(chr, 0x958);
        else if (U32AT(chr, 0x150) & 0x10000) {
            u32 q = U32AT(DP(u8, U32AT(chr, 0x974)), 4);

            t = 0; /* sin pareja, el asm deja r25 sin inicializar (basura del llamante; solo lo lee sb = 2) */
            if (q != 0) {
                t = U32AT(DP(u8, U32AT(DP(u8, q), 0x0)), 0x40);
                d = fn_80041790(chr, DP(u8, t));
            }
        } else t = U32AT(chr, 0x40);
        S32AT(chr, 0x1B0) = fn_800654B4(DP(u8, U32AT(chr, 0x110)));
        S32AT(chr, 0x1AC) = fn_80041FF8(chr, S32AT(chr, 0x1B0));
        a = (u32)(s32)(s16)(SEQ_W(pc + 1) >> 16) << 4;
#define G24_REL() ((u32)S32AT(chr, 0x1B0) - (u32)S32AT(chr, 0x1AC))
#define G24_TURN(x) fn_8006593C(DP(void, U32AT(chr, 0x110)), (s32)(x))
        switch (sb) {
        case 0x0: G24_TURN(a - G24_REL()); break;
        case 0x1: G24_TURN(((u32)S32AT(chr, 0x1AC) + a) - G24_REL()); break;
        case 0x2: G24_TURN(((u32)S32AT(DP(u8, t), 0x1B0) - a) - G24_REL()); break;
        case 0x3: G24_TURN(((u32)S32AT(chr, 0x1B0) + (u32)d - a) - G24_REL()); break;
        case 0x4: G24_TURN(((u32)S32AT(chr, 0x1F0) + 0x8000 - a) - G24_REL()); break;
        case 0x5: G24_TURN(((u32)S32AT(chr, 0x1B0) + (u32)S32AT(chr, 0x1B4) - a) - G24_REL()); break;
        case 0x6: x = (u32)MATH_vec_zx_atan2(chr + 0x188); G24_TURN((x + a - 0x4000) - G24_REL()); break;
        case 0x7: { /* hacia el ángulo d, como mucho a por cada lado (sin el flag 0x100000 de +0x12C) */
            u32 b0;

            if (U32AT(chr, 0x12C) & 0x100000) break;
            b0 = (u32)S32AT(chr, 0x1B0);
            if (d < (s32)(0u - a)) x = b0 - a;
            else if (d > (s32)a) x = b0 + a;
            else x = b0 + (u32)d;
            G24_TURN(x - (b0 - (u32)S32AT(chr, 0x1AC)));
            break;
        }
        case 0x9: { /* x/z del hueco 3, altura propia; después como 4 */
            gf32 v[3];

            v[0].v = F32AT(DP(u8, fn_800B7D80(DP(void, U32AT(chr, 0x110)), 3)), 0xC);
            v[1].v = F32AT(chr, 0x1A0);
            v[2].v = F32AT(DP(u8, fn_800B7D80(DP(void, U32AT(chr, 0x110)), 3)), 0x2C);
            fn_800655C4(DP(void, U32AT(chr, 0x110)), (void*)v);
            movement_set_chr(DP(void, U32AT(chr, 0x110)), chr + 0x19C);
            G24_TURN(((u32)S32AT(chr, 0x1F0) + 0x8000 - a) - G24_REL());
            break;
        }
        case 0xA: G24_TURN(((u32)S32AT(chr, 0x1AC) - a) - G24_REL()); break;
        case 0xB: correct_forward_movement_towards_opponent(DP(u8, U32AT(chr, 0x110)), (s32)a); break;
        case 0xC: /* hacia la pareja [[+0x974] + 4] (o + 8) */
        case 0xD: {
            u32 q = U32AT(DP(u8, U32AT(chr, 0x974)), sb == 0xC ? 4 : 8);

            if (q != 0) {
                u8* o = DP(u8, U32AT(DP(u8, q), 0x0));

                x = (u32)(s32)fn_80041FF8(o, S32AT(o, 0x1B0));
                G24_TURN((x - a) - G24_REL());
            }
            break;
        }
        case 0xE: /* hacia +0x95C, +0x954 o +0x958 (fn_8004189C) */
        case 0xF:
        case 0x10: {
            u32 o = U32AT(chr, sb == 0xE ? 0x95C : sb == 0xF ? 0x954 : 0x958);

            if (o != 0) {
                x = (u32)fn_8004189C(chr, DP(void, o), 0);
                G24_TURN(((u32)S32AT(chr, 0x1B0) + x - a) - G24_REL());
            }
            break;
        }
        case 0x11: /* r13 = r15 = fn_80041FF8(chr, +0x1B0) − a; sin la renovación final */
            x = (u32)(s32)fn_80041FF8(chr, S32AT(chr, 0x1B0));
            r->r[0x13] = (s32)(x - a);
            r->r[0x15] = (s32)(x - a);
            return pc + 2;
        }
#undef G24_REL
#undef G24_TURN
        S32AT(chr, 0x1B0) = fn_800654B4(DP(u8, U32AT(chr, 0x110)));
        S32AT(chr, 0x1AC) = fn_80041FF8(chr, S32AT(chr, 0x1B0));
        pc += 2;
        break;
    }
    case 0x07: /* 0x800B426C: si se cumple la condición b (g24_cond07), saltar op & 0xFF bytes además de la palabra */
        pc = (seqw*)((u8*)pc + 4 + (g24_cond07(chr, r, (op >> 8) & 0xFF) ? (op & 0xFF) : 0));
        break;
    case 0x08: /* 0x800B4594: ceder (pc = 0) mientras se cumpla la condición sb (0-5; otro valor: seguir) */
        pc += 1;
        switch ((op >> 8) & 0xFF) {
        case 0: if (U32AT(chr, 0x12C) & 0x80) pc = NULL; break;
        case 1: if (U32AT(G24_FOE(chr), 0x12C) & 0x80) pc = NULL; break;
        case 2: if (!(U32AT(chr, 0x12C) & 0x28) && !(U32AT(G24_MP(chr, 0), 0x0) & 2)) pc = NULL; break;
        case 3: { /* altura del hueco 3 por encima de +0x174 + 9 (fcmpo + cror: con NaN, cede) */
            f32 a = F32AT(chr, 0x174);
            f32 d = a - F32AT(DP(u8, fn_800B7D80(DP(void, U32AT(chr, 0x110)), 3)), 0x1C);

            if (!((f64)d <= lbl_802797C0.v + (f64)a)) pc = NULL;
            break;
        }
        case 4: if (S32AT(chr, 0x2F4) != 0 && !(U32AT(G24_MP(chr, 0), 0x0) & 2)) pc = NULL; break;
        case 5: if (!(U32AT(chr, 0x12C) & 0x28) && S32AT(chr, 0x2B4) <= 0) pc = NULL; break;
        }
        break;
    case 0x0C: { /* 0x800B50D0: temporizadores ·256 del personaje según sb (s8; negativo o > 6: nada) */
        s32 hi = (s16)(SEQ_W(pc + 1) >> 16);

        pc += 2;
        switch ((u32)(s32)(s8)(op >> 8)) {
        case 0: if (S32AT(chr, 0x2DC) >= 0) S32AT(chr, 0x2DC) = 0xF00; break;
        case 1: S32AT(chr, 0x2F0) = (s32)((u32)hi << 8); break;
        case 2: S32AT(chr, 0x2F4) = (s32)((u32)hi << 8); break;
        case 3: S32AT(chr, 0x2E8) = (s32)((u32)hi << 8); break;
        case 4: /* SCON4 engancha aquí un C2 (0x800B5140 → 0x80196924, «Turn off grab break while DEF or SDEF is
                 * active [Nick]»): no lo escribe con el bit 0x10000000 de +0x128 */
            if (!SCON4() || !(U32AT(chr, 0x128) & 0x10000000)) S32AT(chr, 0x2F8) = (s32)((u32)hi << 8);
            break;
        case 5: if (S32AT(chr, 0x2DC) >= 0) S32AT(chr, 0x2DC) = (s32)((u32)hi << 8); break;
        case 6: if (S32AT(chr, 0x2DC) >= 0) S32AT(chr, 0x2E0) = (s32)((u32)hi << 8); break;
        }
        break;
    }
    case 0x0D: { /* 0x800B5180: daño/aturdimiento según sb (s8). t = pareja activa (+0x954/+0x958 según +0x128) o el rival */
        s32 hi = (s16)(SEQ_W(pc + 1) >> 16);
        s32 sb = (s8)(op >> 8);
        u32 f = U32AT(chr, 0x128);
        u32 tt = U32AT(chr, 0x40);

        if ((f & 0x40000000) && U32AT(chr, 0x954) != 0) tt = U32AT(chr, 0x954);
        else if ((f & 0x100000) && U32AT(chr, 0x958) != 0) tt = U32AT(chr, 0x958);
        pc += 2;
        switch (sb) {
        case 0: /* +0x2E8 += 0x200 y después como 1, con n = |+0x288|·3 / 10 */
        case 1: { /* si +0x260 + +0x280 ≤ +0x27C: +0x288 = +0x280 (si no es 0), n = |+0x288| / 10, damage_multiplier */
            s32 x;

            if (sb == 0) S32AT(chr, 0x2E8) = (s32)((u32)S32AT(chr, 0x2E8) + 0x200);
            if ((s32)((u32)S32AT(chr, 0x260) + (u32)S32AT(chr, 0x280)) > S32AT(chr, 0x27C)) break;
            if (S32AT(chr, 0x280) != 0) S32AT(chr, 0x288) = S32AT(chr, 0x280);
            x = S32AT(chr, 0x288);
            x = (s32)((u32)(x ^ (x >> 31)) - (u32)(x >> 31));
            if (sb == 0) x = (s32)((u32)x * 3);
            g24_2dc(chr);
            damage_multiplier(chr, x / 10);
            if ((s32)((u32)S32AT(chr, 0x260) + (u32)S32AT(chr, 0x280)) > S32AT(chr, 0x27C))
                fn_8003E1B8(chr, (s32)((u32)S32AT(chr, 0x27C) - (u32)S32AT(chr, 0x260)));
            break;
        }
        case 2: { /* v = t+0x2BC · hi + +0x284: resto en +0x284 (& 0x7F), n = v >> 7 */
            u8* t = DP(u8, tt);
            s32 v = (s32)((u32)S32AT(t, 0x2BC) * (u32)hi + (u32)S32AT(chr, 0x284));
            s32 n;
            u32 g;

            S32AT(chr, 0x284) = v & 0x7F;
            g24_2dc(chr);
            n = v >> 7;
            S32AT(chr, 0x2E8) = 0;
            damage_multiplier(chr, n);
            S32AT(chr, 0x288) = n;
            U32AT(chr, 0x95C) = tt;
            S32AT(chr, 0x88C) = S32AT(t, 0x2C0);
            S32AT(chr, 0x890) = (s32)((u32)S32AT(t, 0x1B0) + (u32)S32AT(t, 0x2B8));
            g = U32AT(t, 0x138);
            if (!(g & 2) && !(g & 0x2000)) fn_8003F4D4(t, PPC_FCTIWZ(lbl_802797E0.v * (f64)(s32)((u32)n * 0x3C)));
            if (!(U32AT(chr, 0x0) & 0x01000000) || !(U32AT(chr, 0x150) & 2))
                fn_8003F4D4(chr, PPC_FCTIWZ(lbl_802797E0.v * (lbl_802797E8.v * (f64)(s32)((u32)n * 0x3C))));
            fn_8003D744(t, chr, n, 2);
            if (U32AT(t, 0x154) & 0x20) damage_multiplier(t, PPC_FCTIWZ(-(f64)PPC_FMULS(lbl_802797F0.v, (f32)n)));
            break;
        }
        case 3:
            g24_2dc(chr);
            S32AT(chr, 0x2E8) = 0;
            damage_multiplier(chr, hi);
            break;
        }
        break;
    }
    case 0x0E: { /* 0x800B5544: escalas y giros del personaje (+0x1F0-+0x1F8) según sb (s8; negativo o > 7: nada) */
        s32 hi = (s16)(SEQ_W(pc + 1) >> 16);

        pc += 2;
        switch ((u32)(s32)(s8)(op >> 8)) {
        case 0: F32AT(chr, 0x1F4) = PPC_FMULS(PPC_FMULS(F32AT(chr, 0x1F4), (f32)hi), lbl_802797BC.v); break;
        case 1: {
            u8* foe = G24_FOE(chr);

            F32AT(foe, 0x1F4) = PPC_FMULS(PPC_FMULS(F32AT(foe, 0x1F4), (f32)hi), lbl_802797BC.v);
            break;
        }
        case 2: S32AT(chr, 0x1F0) = (s32)((u32)S32AT(chr, 0x1B0) + ((u32)hi << 4)); break;
        case 3: S32AT(chr, 0x1F0) = (s32)((u32)S32AT(chr, 0x1B0) + ((u32)S32AT(chr, 0x1B4) + ((u32)hi << 4))); break;
        case 4: { /* +0x1F8 = hi / 128; +0x1F4 += |+0x1E8|; +0x1E8 = 0 */
            f32 m;

            F32AT(chr, 0x1F8) = PPC_FMULS((f32)hi, lbl_802797BC.v);
            m = fn_800B7D74(F32AT(chr, 0x1E8));
            F32AT(chr, 0x1F4) = F32AT(chr, 0x1F4) + m;
            F32AT(chr, 0x1E8) = lbl_802797C8.v;
            break;
        }
        case 5: F32AT(chr, 0x1F8) = PPC_FMULS((f32)hi, lbl_802797BC.v); break;
        case 6: F32AT(chr, 0x1F4) = PPC_FMULS(PPC_FMULS(F32AT(chr, 0x1B8), (f32)hi), lbl_802797BC.v); break;
        case 7: F32AT(chr, 0x1F4) = g24_fdivs(F32AT(chr, 0x1B8), (f32)hi); break;
        }
        break;
    }
    case 0x0F: { /* 0x800B56E8: registro 0x15 = medida de t (el personaje, o el rival si el byte bajo no es 0) según sb (s8;
                  * negativo, 5 o > 9: nada); las distancias, en unidades del juego ·99.99 truncadas (fctiwz) */
        u8* t = (s8)op != 0 ? G24_FOE(chr) : chr;
        s32 hi = (s16)(SEQ_W(pc + 1) >> 16);

        pc += 2;
        switch ((u32)(s32)(s8)(op >> 8)) {
        case 0: /* 99.99 · (0.1 · fmuls(100, fmuls(−hi, 1/256)) − t+0x1A0) (fmsub en doble) */
            r->r[0x15] = PPC_FCTIWZ(lbl_802797F8.v * PPC_FMSUB(lbl_802797A8.v,
                (f64)PPC_FMULS(lbl_802797B0.v, PPC_FMULS((f32)(s32)((u32)0 - (u32)hi), lbl_802797B4.v)), (f64)F32AT(t, 0x1A0)));
            break;
        case 1: /* 99.99 · (0.1 · fmuls(100, −hi / 32768) − t+0x1DC) */
            r->r[0x15] = PPC_FCTIWZ(lbl_802797F8.v * PPC_FMSUB(lbl_802797A8.v,
                (f64)PPC_FMULS(lbl_802797B0.v, g24_fdivs((f32)(s32)((u32)0 - (u32)hi), lbl_802797B8.v)), (f64)F32AT(t, 0x1DC)));
            break;
        case 2: r->r[0x15] = (s32)((u32)S32AT(t, 0x23C) - (u32)hi); break;
        case 3: r->r[0x15] = (s32)((u32)S32AT(DP(u8, U32AT(t, 0x114)), 0x20) - (u32)hi); break;
        case 4: r->r[0x15] = (s32)((u32)S32AT(DP(u8, U32AT(&lbl_802261D8, 0x221C)), 0x20) - (u32)hi); break;
        case 6: /* 99.99 · −(0.1 · fmuls(100, hi / 32768) − t+0x1E8) (fnmsub) */
            r->r[0x15] = PPC_FCTIWZ(lbl_802797F8.v * -PPC_FMSUB(lbl_802797A8.v,
                (f64)PPC_FMULS(lbl_802797B0.v, g24_fdivs((f32)hi, lbl_802797B8.v)), (f64)F32AT(t, 0x1E8)));
            break;
        case 7: r->r[0x15] = (s32)(U32AT(DP(u8, U32AT(t, 0x114)), 0x0) & 4); break;
        case 8: r->r[0x15] = (s32)((u32)S32AT(t, 0x2F4) - (u32)hi); break;
        case 9: /* 99.99 · −(0.1 · fmuls(100, fmuls(hi, 1/256)) − t+0x1C4) (fnmsub) */
            r->r[0x15] = PPC_FCTIWZ(lbl_802797F8.v * -PPC_FMSUB(lbl_802797A8.v,
                (f64)PPC_FMULS(lbl_802797B0.v, PPC_FMULS((f32)hi, lbl_802797B4.v)), (f64)F32AT(t, 0x1C4)));
            break;
        }
        break;
    }
    case 0x10: { /* 0x800B58EC: registro 0x15 = 0/1 según la comprobación sb (s8; negativo o > 6: nada) sobre t: byte bajo (s8)
                  * 1 = rival, 2 = +0x95C (o el rival), 3 = +0x960 (o el rival), otro = el personaje */
        s32 lo = (s8)op;
        u8* t = chr;

        if (lo == 1) t = G24_FOE(chr);
        else if (lo == 2) t = U32AT(chr, 0x95C) != 0 ? DP(u8, U32AT(chr, 0x95C)) : G24_FOE(chr);
        else if (lo == 3) t = U32AT(chr, 0x960) != 0 ? DP(u8, U32AT(chr, 0x960)) : G24_FOE(chr);
        pc += 1;
        switch ((u32)(s32)(s8)(op >> 8)) {
        case 0:
        case 1: /* hueco 3 de t no más alto que +0x174 (propio) + 25 (bgt: con NaN, se comprueba) y flag 0x01000000 */
            r->r[0x15] = 0;
            if (!((f64)F32AT(DP(u8, fn_800B7D80(DP(void, U32AT(t, 0x110)), 3)), 0x1C) > lbl_80279800.v + (f64)F32AT(chr, 0x174))
                && (U32AT(t, 0x12C) & 0x01000000))
                r->r[0x15] = 1;
            break;
        case 2: r->r[0x15] = (U32AT(t, 0x128) & 0x80000000) && S32AT(t, 0x2B0) != 0; break;
        case 3: r->r[0x15] = (U32AT(t, 0x128) & 0x80000000) && S32AT(t, 0x2B0) == 0 && S32AT(t, 0x2AC) != 0; break;
        case 4: r->r[0x15] = (U32AT(t, 0x128) & 0x80000000) && S32AT(t, 0x2B4) > 0; break;
        case 5: r->r[0x15] = !(U32AT(t, 0x128) & 0x800) && (U32AT(t, 0x128) & 0x08030000); break;
        case 6: r->r[0x15] = (U32AT(chr, 0x12C) & 0x28) || S32AT(chr, 0x2B4) > 0; break;
        }
        break;
    }
    case 0x17: { /* 0x800B6398: sonidos del personaje t (el propio, o el rival si el byte bajo no es 0) según sb (s8; negativo
                  * o > 0xE: nada); hi/lo = mitades s16 de p[1] */
        u8* t = (s8)op != 0 ? G24_FOE(chr) : chr;
        u32 w = SEQ_W(pc + 1);
        s32 hi = (s16)(w >> 16), lo = (s16)w;

        pc += 2;
        switch ((u32)(s32)(s8)(op >> 8)) {
        case 0x0: /* sonido hi (0x212 con t+0x1C == 0xF: el del personaje 0xB49) */
            if (S32AT(t, 0x1C) == 0xF && hi == 0x212)
                sound_queue_add(0x300, (s32)(((u32)(S32AT(t, 0x844) - 0xB) << 8) + 0xB49), 0x7F00, 0, 0);
            else g24_snd(t, hi);
            break;
        case 0x1: { /* sonido t+0x830 (-1: ninguno; con t+0x1C == 0xF, el 0xB4A del personaje) */
            s32 x = S32AT(t, 0x830);

            if (x == -1) break;
            if (S32AT(t, 0x1C) == 0xF) sound_queue_add(0x300, (s32)(((u32)(S32AT(t, 0x844) - 0xB) << 8) + 0xB4A), 0x7F00, 0, 0);
            else g24_snd(t, x);
            break;
        }
        case 0x2: S32AT(t, 0x834) = hi; break;
        case 0x3: S32AT(t, 0x838) = hi; break;
        case 0x4: S32AT(t, 0x83C) = (s32)((u32)lo << 8); break;
        case 0x5: { /* carrera (agua: 0x300) */
            s32 id = g24_step_id(sound_id_run, 0x300);

            if (id >= 0) g24_snd(t, id);
            break;
        }
        case 0x7: /* fn_80062478(hi + 3) con el flag 0x80000 de +0x12C (propio), si no hi + 1 */
            if (U32AT(chr, 0x12C) & 0x80000) fn_80062478(hi + 3);
            else fn_80062478(hi + 1);
            break;
        case 0x8: { /* caída (agua: 0x303) */
            s32 id = g24_step_id(sound_id_land, 0x303);

            if (id >= 0) g24_snd(t, id);
            break;
        }
        case 0x9: /* aterrizaje: con el flag 0x80000, solo si el hueco 3 no está por encima del suelo + 30 (bgt: NaN sigue) */
            if (U32AT(chr, 0x12C) & 0x80000) {
                f64 lim = lbl_80279830.v + (f64)fn_80062090();

                if ((f64)F32AT(DP(u8, fn_800B7D80(DP(void, U32AT(chr, 0x110)), 3)), 0x1C) > lim) break;
            }
            if (S32AT(&lbl_802261D8, 0x80) == 0x17 && get_disable_water() == 0) sound_queue_add(0x300, 0x303, 0x7F00, 0, 0);
            else if (S32AT(t, 0x1C) == 0xF)
                sound_queue_add(0x300, (s32)(((u32)(S32AT(t, 0x844) - 0xB) << 8) + 0xB49), 0x7F00, 0, 0);
            else sound_queue_add(0x300, 0x212, 0x7F00, 0, 0);
            break;
        case 0xA: /* sonido hi con retardo (lo · 256) / +0x238 (propio); banco 0xB00: + t+0x4 << 8 */
            if ((hi & 0xF00) == 0xB00)
                sound_queue_add(0x300, (s32)((u32)hi + ((u32)S32AT(t, 0x4) << 8)), 0x7F00,
                                PPC_DIVW((s32)((u32)lo << 8), S32AT(chr, 0x238)), 0);
            else sound_queue_add(0x300, hi, 0x7F00, PPC_DIVW((s32)((u32)lo << 8), S32AT(chr, 0x238)), 0);
            break;
        case 0xB: /* sin el flag 2 de +0x130 (propio): t+0x828 = sound_effect_randomize(t, hi, 0) (si ≥ 0), t+0x82C = lo·256 */
            if (!(U32AT(chr, 0x130) & 2)) {
                s32 x = sound_effect_randomize(t, hi, 0);

                if (x >= 0) {
                    S32AT(t, 0x828) = x;
                    S32AT(t, 0x82C) = (s32)((u32)lo << 8);
                }
            }
            break;
        case 0xC: play_hiki_or_hiki2_sound((u32)hi, lo); break;
        case 0xD: { /* pasos (agua: 0x300) */
            s32 id = g24_step_id(sound_id_walk, 0x300);

            if (id >= 0) g24_snd(t, id);
            break;
        }
        case 0xE: /* banco 0x700: sonido de voz (0x300, hi + (t+0x84C − 7) << 8); otro: 0x30A, hi */
            if ((hi & 0xF00) == 0x700) sound_queue_add(0x300, (s32)((u32)hi + ((u32)(S32AT(t, 0x84C) - 7) << 8)), 0x7F00, 0, 0);
            else sound_queue_add(0x30A, hi, 0x7F00, 0, 0);
            break;
        }
        break;
    }
    case 0x18: { /* 0x800B6A5C: temblor y vibración (fn_8001E990/fn_80062440 con +0x858) según sb (s8), salvo con el flag 2
                  * de +0x130 */
        s32 hi = (s16)(SEQ_W(pc + 1) >> 16);

        pc += 2;
        if (U32AT(chr, 0x130) & 2) break;
        switch ((s8)(op >> 8)) {
        case 0: fn_8001E990(hi, -1); break;
        case 1: /* sin el flag 0x80000: quitar el bit 1 del modelo de +0x170 y, si fn_8006B5AC lo acepta, mensaje 0x200 */
            if (!(U32AT(chr, 0x12C) & 0x80000)) {
                u8* m8 = DP(u8, U32AT(DP(u8, U32AT(chr, 0x170)), 0x3C));
                s32 n;

                U32AT(m8, 0x0) = U32AT(m8, 0x0) & ~1u;
                if (fn_8006B5AC(DP(void, U32AT(chr, 0x170)), 0, 0x1000, 0, lbl_80228F28 + 0x18) == 0) break;
                U32AT(&lbl_8022342C, 0x60) = 1;
                n = S32AT(chr, 0x858) / 50;
                U32AT(&lbl_8022342C, 0x68) = 2;
                S32AT(&lbl_8022342C, 0x64) = n;
                if (n < 5) S32AT(&lbl_8022342C, 0x64) = 5;
                TskSendMsg(0x200);
            }
            break;
        case 2:
            fn_8001E990(S32AT(chr, 0x858) / 2, -1);
            fn_80062440(S32AT(chr, 0x858) / 2, -1);
            break;
        case 3:
            fn_8001E990(S32AT(chr, 0x858) / 16, -1);
            fn_80062440(S32AT(chr, 0x858) / 16, -1);
            break;
        case 4:
            if (!(U32AT(chr, 0x12C) & 0x80000)) {
                fn_8001E990(S32AT(chr, 0x858), -1);
                fn_80062440(S32AT(chr, 0x858), -1);
            }
            fn_80062478(0);
            break;
        }
        break;
    }
    default:
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}
/* RKO (30/09/26 07:50) — T5.42: grupo 0x34 (0x800B24C0, 0x110 B), el sistema 2D desde el script; escrito desde el asm */
void fn_80086ABC(u16 ntex, u32 flags);
void fn_800869A0(void);
void set_DAT_80277148(s32 x);
void fn_80084358(s32 f);
void fn_800842F8(s32 mask);
void fn_800842DC(s32 f);

seqw* seq_opcode_group_34(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x0A: /* 0x800B2504: arrancar el sistema 2D con un registro de n texturas (sin flags) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80086ABC((u16)SEQ_W(a), 0);
        break;
    case 0x0B: /* 0x800B252C: reiniciarlo */
        fn_800869A0();
        pc += 1;
        break;
    case 0x0C: /* 0x800B2538: palabra cruda */
        set_DAT_80277148((s32)SEQ_W(pc + 1));
        pc += 2;
        break;
    case 0x0D: /* 0x800B2548: flags del texto en curso: b = 0 fijar, 1 quitar, 2 poner (3 o más: nada) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        switch ((s32)SEQ_W(b)) {
        case 0: fn_80084358((s32)SEQ_W(a)); break;
        case 1: fn_800842F8((s32)~SEQ_W(a)); break;
        case 2: fn_800842DC((s32)SEQ_W(a)); break;
        }
        break;
    default: /* 0x800B25B8: el asm devuelve el mismo pc (la consola repetiría el opcode) */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* RKO (30/09/26 15:01) — T5.43: grupo 0x2A (0x800B1750, 0x9FC B): efectos (EFT_*), GObj de submodelos, carga de
 * ficheros por nombre y eventos de escena (GameState +0x54/+0x58/+0x64/+0x860/+0x864); escrito desde el asm */
#include "game/gobj.h"
#include "game/model.h"
#include "game/tsk.h"

/* subopcode 0x01: 20 manejadores en .data (lbl_80212BB0, direcciones de consola); reciben los valores crudos de a y b */
typedef seqw* (*Seq2AFn)(_SEQ_T* seq, u32 a, u32 b, u32 x, seqw* pc);
extern gu32 lbl_80212BB0[];
extern gu32 lbl_802771E8, lbl_802771EC, lbl_802771F0;   /* .sbss: 3 valores que el script guarda y lee (0x16/0x17) */
extern u8 lbl_80277AC1;
seqw* fn_800E9518(_SEQ_T* seq, u32 id, u32 idx, void* a, void* b, seqw* pc);
void* fn_80156BFC(void* a, void* mdl_b, void* mdl_c, void* data);
void fn_800E5BC4(void);
void fn_800E5D74(void);
void fn_800E5F98(void);
void fn_800E6168(void);
void fn_800E6198(void);
void* fn_8006C0E8(char* path, int idx, u32 flags);
void* fn_8006BE8C(void* model, s32 i);
void fn_801D8E70(HSD_GObj* gobj, u8 kind, void* obj);
void fn_80064BD8(void* model, u32 x);
void fn_800A0434(void* model);
void fn_800A0498(void* model);
s32 fn_80063F08(void* model, s32 anim, s32 x);
void* EFT_SeqTskSet(void* model, void* data, s32 n1, s32 n2, s32 x);
void* EFT_SeqTskSetMem(void* data, s32 n1, s32 n2, s32 prio);
s32 EFT_MdlSetSeqTsk(void* eft, void* model, u32 i);
void fn_80064C0C(void);
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
void fn_8001E990(s32 x, s32 y);
void fn_80062440(s32 x, s32 y);
void* fn_800F8CD4(void* model, void* data, s32 n1, s32 n2, s32 x);
s32 fn_800F87B8(void* eft, void* model, u32 i);
void* fn_800710B0(char* path, u32 flags);
s32 load_texture(void* data, u16 id);

/* base del script (_SEQ_T.script = r[SG_SEQ + 8] del hilo 0) + desplazamiento, en aritmética u32 como el asm */
#define SEQ2A_SCRIPT(off) ((u32)DP(SREG_T, seq->reg)->r[SG_SEQ + 8] + (u32)(off))
/* campos de GameState que game.h aún no nombra */
#define SEQ2A_GS(o) U32AT(&lbl_8022342C, o)
#define SEQ2A_SKIP_STRING(pc)                                                                        \
    for (;;) {                                                                                       \
        u32 w_ = SEQ_W(pc);                                                                          \
        if (!(w_ & 0xFF000000) || !(w_ & 0x00FF0000) || !(w_ & 0x0000FF00) || !(w_ & 0x000000FF)) { \
            break;                                                                                   \
        }                                                                                            \
        pc++;                                                                                        \
    }                                                                                                \
    pc++

/* 0x0B/0x0C: flags del submodelo (|= p[0], &= ~p[1]), GObj nuevo (0x8000, 0x1E, 0) con su JObj y enlace al modelo */
static void seq2A_model_gobj(GameModel* m, seqw* p) {
    m->unk0 |= SEQ_W(p);
    m->unk0 &= ~SEQ_W(p + 1);
    m->unk30 = GADDR(fn_801D7D88(0x8000, 0x1E, 0));
    fn_801D8E70(DP(HSD_GObj, m->unk30), lbl_80277AC1, DP(void, m->jobj));
    fn_80064BD8(DP(void, m->unk30), GADDR(m));
}

/* 0x0B/0x0C: on != 0 → flag 0x40000 y fn_800A0434; si no, fn_800A0498 */
static void seq2A_model_show(GameModel* m, u32 on) {
    if (on != 0) {
        m->unk0 |= 0x40000;
        fn_800A0434(DP(void, m->unk30));
    } else {
        fn_800A0498(DP(void, m->unk30));
    }
}

/* 0x19-0x1B: GameState+0x54 = personaje c → c->unk14 + 1 (0 sin personaje) */
static void seq2A_ev_chr(u32 c) {
    if (c != 0) {
        SEQ2A_GS(0x54) = U32AT(DP(u8, c), 0x14) + 1;
    } else {
        SEQ2A_GS(0x54) = 0;
    }
}

/* 0x19-0x1B: mensaje 0x800 a las tareas (n > 0: con cuenta n) */
static void seq2A_ev_send(s32 n) {
    if (n <= 0) {
        TskSendMsg(0x800);
    } else {
        TskSendMsgCnt(0x800, n);
    }
}

seqw* seq_opcode_group_2A(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: { /* 0x800B1794: evento de escena: fn_800E9518(id = hi, idx = lo de la palabra, a, b) da el pc */
        u32 w;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        w = SEQ_W(pc);
        pc = fn_800E9518(seq, w >> 16, w & 0xFFFF, DP(void, SEQ_W(a)), DP(void, SEQ_W(b)), pc + 1);
        break;
    }
    case 0x01: { /* 0x800B17D8: manejador hi de lbl_80212BB0 con (a, b, lo); da el pc */
        u32 w;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        w = SEQ_W(pc);
        pc = GFNCALL(Seq2AFn, lbl_80212BB0[w >> 16].v)(seq, SEQ_W(a), SEQ_W(b), w & 0xFFFF, pc + 1);
        break;
    }
    case 0x02: { /* 0x800B182C: fn_80156BFC(a, modelo b, modelo c, script + palabra) */
        seqw* c;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        pc = SEQ_RegCMD1(seq, r, &c, pc);
        fn_80156BFC(DP(void, SEQ_W(a)), DP(void, SEQ_W(b)), DP(void, SEQ_W(c)), DP(void, SEQ2A_SCRIPT(SEQ_W(pc))));
        pc += 1;
        break;
    }
    case 0x03: /* 0x800B1888 */
    case 0x07:
        fn_800E5D74();
        pc += 1;
        break;
    case 0x08: /* 0x800B1894 */
        fn_800E6198();
        pc += 1;
        break;
    case 0x09: /* 0x800B18A0 */
        fn_800E6168();
        pc += 1;
        break;
    case 0x0A: /* 0x800B18AC: fn_8006C0E8(ruta en línea = pc, a, b | 1) y desapila una palabra sin leerla; en el asm el 1.er argumento
                * (r3) es el pc que devuelve RegCMD2 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_8006C0E8((char*)pc, SEQ_W(a), SEQ_W(b) | 1);
        r->r[ST_SP] += 4;
        break;
    case 0x0B: { /* 0x800B18E8: submodelo b del modelo a (b < 0: todos desde el 1): flags, GObj, visible si p[2] */
        s32 i;
        GameModel* m;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        i = (s32)SEQ_W(b) < 0 ? 1 : (s32)SEQ_W(b);
        for (;;) {
            if (fn_8006BE8C(DP(void, SEQ_W(a)), i) == NULL) break;
            m = (GameModel*)fn_8006BE8C(DP(void, SEQ_W(a)), i);   /* el asm la llama dos veces */
            seq2A_model_gobj(m, pc);
            seq2A_model_show(m, SEQ_W(pc + 2));
            if ((s32)SEQ_W(b) >= 0) break;
            i++;
        }
        pc += 3;
        break;
    }
    case 0x0C: { /* 0x800B19E4: como 0x0B + animación fn_80063F08(m, p[2], p[3]); visible si p[4] */
        s32 i;
        GameModel* m;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        i = (s32)SEQ_W(b) < 0 ? 1 : (s32)SEQ_W(b);
        for (;;) {
            m = (GameModel*)fn_8006BE8C(DP(void, SEQ_W(a)), i);
            if (m == NULL) break;
            seq2A_model_gobj(m, pc);
            fn_80063F08((void*)m, SEQ_W(pc + 2), SEQ_W(pc + 3));
            seq2A_model_show(m, SEQ_W(pc + 4));
            if ((s32)SEQ_W(b) >= 0) break;
            i++;
        }
        pc += 5;
        break;
    }
    case 0x0D: /* 0x800B1ADC: crear los pools de efectos */
        fn_800E5F98();
        pc += 1;
        break;
    case 0x0E: /* 0x800B1AE8: liberarlos */
        fn_800E5BC4();
        pc += 1;
        break;
    case 0x0F: /* 0x800B1AF4: EFT_SeqTskSet(modelo a, script + p[0], p[1], p[2], p[3]) → r19/r21 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GA_RAW(EFT_SeqTskSet(DP(void, SEQ_W(a)), DP(void, SEQ2A_SCRIPT(SEQ_W(pc))), SEQ_W(pc + 1), SEQ_W(pc + 2),
                                 SEQ_W(pc + 3))));
        pc += 4;
        break;
    case 0x10: { /* 0x800B1B3C: gx_link/prioridad (p[0], p[1]) de los GObj de los modelos del efecto a */
        u8* e;
        s32 i;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        e = DP(u8, SEQ_W(a));
        for (i = 0; i < S32AT(e, 0x54); i++) {
            u8* s = DP(u8, U32AT(e, 0x34 + i * 4));

            fn_801D8520(DP(HSD_GObj, DP(GameModel, U32AT(s, 4))->unk30), GFNP(fn_80064C0C), (u8)SEQ_W(pc),
                        (u8)SEQ_W(pc + 1));
        }
        pc += 2;
        break;
    }
    case 0x11: { /* 0x800B1BA8: saltar a script + p[0] salvo si GS+0x58 <= 1000, GS+0x54 == a y el personaje de
                  * GS+0x860 no tiene el bit 2 en +0x130 */
        u32 c;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        if ((s32)SEQ2A_GS(0x58) > 1000 || SEQ2A_GS(0x54) != SEQ_W(a) ||
            ((c = SEQ2A_GS(0x860)) != 0 && (U32AT(DP(u8, c), 0x130) & 2))) {
            pc = DP(seqw, SEQ2A_SCRIPT(SEQ_W(pc)));
        } else {
            pc += 1;
        }
        break;
    }
    case 0x12: { /* 0x800B1C38: [[a + 4·p[0] + 0x10] + 4·p[1]] = b */
        u32 t;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        t = DP(gu32, SEQ_W(a) + SEQ_W(pc) * 4 + 0x10)->v;
        DP(gu32, t + SEQ_W(pc + 1) * 4)->v = SEQ_W(b);
        pc += 2;
        break;
    }
    case 0x13: /* 0x800B1C7C: EFT_SeqTskSetMem(script + p[1], p[2], p[3], p[4]) → r19/r21 (sin registros) */
        RES(GA_RAW(EFT_SeqTskSetMem(DP(void, SEQ2A_SCRIPT(SEQ_W(pc + 1))), SEQ_W(pc + 2), SEQ_W(pc + 3), SEQ_W(pc + 4))));
        pc += 5;
        break;
    case 0x14: /* 0x800B1CAC: EFT_MdlSetSeqTsk(efecto a, modelo b, hueco p[0]) → solo r21 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        r->r[0x15] = EFT_MdlSetSeqTsk(DP(void, SEQ_W(a)), DP(void, SEQ_W(b)), SEQ_W(pc));
        pc += 1;
        break;
    case 0x15: /* 0x800B1CE4: cargar el fichero de nombre en línea con flags a → r19/r21 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GA_RAW(fn_800710B0((char*)pc, SEQ_W(a))));
        SEQ2A_SKIP_STRING(pc);
        break;
    case 0x16: /* 0x800B1D3C: guardar a en el valor b (0-2; otro: nada) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        switch ((s32)SEQ_W(b)) {
        case 0: lbl_802771F0.v = SEQ_W(a); break;
        case 1: lbl_802771EC.v = SEQ_W(a); break;
        case 2: lbl_802771E8.v = SEQ_W(a); break;
        }
        break;
    case 0x17: /* 0x800B1DAC: leer el valor b (0-2; otro: nada) en a */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        switch ((s32)SEQ_W(b)) {
        case 0: SEQ_W(a) = lbl_802771F0.v; break;
        case 1: SEQ_W(a) = lbl_802771EC.v; break;
        case 2: SEQ_W(a) = lbl_802771E8.v; break;
        }
        break;
    case 0x18: /* 0x800B1E1C: [[a + 4·p[0] + 0x34] + 4] = b (modelo del hueco p[0] del efecto a) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        DP(gu32, DP(gu32, SEQ_W(a) + SEQ_W(pc) * 4 + 0x34)->v + 4)->v = SEQ_W(b);
        pc += 1;
        break;
    case 0x19: /* 0x800B1E58: evento: personaje a, GS+0x58 = p[0]; mensaje 0x800 (cuenta p[1]) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        seq2A_ev_chr(SEQ_W(a));
        SEQ2A_GS(0x58) = SEQ_W(pc);
        seq2A_ev_send(SEQ_W(pc + 1));
        pc += 2;
        break;
    case 0x1A: /* 0x800B1ED8: como 0x19 + GS+0x64 = p[2] */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        seq2A_ev_chr(SEQ_W(a));
        SEQ2A_GS(0x58) = SEQ_W(pc);
        SEQ2A_GS(0x64) = SEQ_W(pc + 2);
        seq2A_ev_send(SEQ_W(pc + 1));
        pc += 3;
        break;
    case 0x1B: /* 0x800B1F60: como 0x1A + GS+0x864 = script + p[3] */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        seq2A_ev_chr(SEQ_W(a));
        SEQ2A_GS(0x58) = SEQ_W(pc);
        SEQ2A_GS(0x64) = SEQ_W(pc + 2);
        SEQ2A_GS(0x864) = SEQ2A_SCRIPT(SEQ_W(pc + 3));
        seq2A_ev_send(SEQ_W(pc + 1));
        pc += 4;
        break;
    case 0x1C: /* 0x800B1FFC: p[0] == 0: fn_8001E990(a, -1) y fn_80062440(a, -1) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        switch ((s32)SEQ_W(pc)) {
        case 0:
            fn_8001E990(SEQ_W(a), -1);
            fn_80062440(SEQ_W(a), -1);
            break;
        }
        pc += 1;
        break;
    case 0x1D: /* 0x800B2048: fn_800F8CD4(modelo a, script + p[0], p[1], p[2], p[3]) → r19/r21 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GA_RAW(fn_800F8CD4(DP(void, SEQ_W(a)), DP(void, SEQ2A_SCRIPT(SEQ_W(pc))), SEQ_W(pc + 1), SEQ_W(pc + 2),
                               SEQ_W(pc + 3))));
        pc += 4;
        break;
    case 0x1E: /* 0x800B2090: fn_800F87B8(efecto a, modelo b, hueco p[0]) → solo r21 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        r->r[0x15] = fn_800F87B8(DP(void, SEQ_W(a)), DP(void, SEQ_W(b)), SEQ_W(pc));
        pc += 1;
        break;
    case 0x1F: { /* 0x800B20C8: cargar el fichero de nombre en línea (flags a) como textura b → r19/r21 */
        void* f;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        f = fn_800710B0((char*)pc, SEQ_W(a));
        load_texture(f, (u16)SEQ_W(b));
        RES(GA_RAW(f));
        SEQ2A_SKIP_STRING(pc);
        break;
    }
    default: /* 0x04-0x06 y > 0x1F (0x800B2134): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}
#undef SEQ2A_SCRIPT
#undef SEQ2A_GS
#undef SEQ2A_SKIP_STRING

/* RKO (03/10/26 14:44) — T5.51: grupo 0x2B (0x800B1590, 0x1C0 B, subopcodes 0x00-0x04 por comparaciones): sistema de
 * partículas (bancos de datos, matar todo, cámara de billboard); escrito desde el asm. Los punteros a tablas que salen
 * del script se pasan sin comprobar (GP_RAW), como el asm, que no los desreferencia. */
void psInitDataBank(s32 bank, void* cmd, void* tex, void* ref, void* form);
void psKillAllGenerator(void);
void psKillAllParticle(void);
void psSetBillboardCamera(void* cobj);

/* 0x01/0x02: banco con las tres tablas de d (+0, +4, +8) y el 5.º argumento a NULL */
static void seq2B_bank(s32 bank, u32 d) {
    gu32* t = DP(gu32, d);

    psInitDataBank(bank, GP_RAW(void, t[0].v), GP_RAW(void, t[1].v), GP_RAW(void, t[2].v), NULL);
}

seqw* seq_opcode_group_2B(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: { /* 0x800B15E0: LoadObj(nombre en línea = pc tras RegCMD1, a | OBJ_PTL) → r19/r21 = su +0x34 (ptl) o 0;
                  * después salta el nombre (palabras hasta la primera con un byte 0, incluida) */
        ObjEntry* o;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        o = LoadObj((char*)pc, SEQ_W(a) | OBJ_PTL);
        RES(o != NULL ? o->ptl : 0);
        for (;;) {
            u32 w = SEQ_W(pc);

            if (!(w & 0xFF000000) || !(w & 0x00FF0000) || !(w & 0x0000FF00) || !(w & 0x000000FF)) break;
            pc++;
        }
        pc++;
        break;
    }
    case 0x01: /* 0x800B1650: banco a con las tablas de b */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        seq2B_bank((s32)SEQ_W(a), SEQ_W(b));
        break;
    case 0x02: /* 0x800B168C: tablas de a; el número de banco es el u16 de +2 de la primera (cabecera del .ptl) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        seq2B_bank(DP(gu16, DP(gu32, SEQ_W(a))->v + 2)->v, SEQ_W(a));
        break;
    case 0x03: /* 0x800B16C0: matar todos los generadores y partículas */
        psKillAllGenerator();
        psKillAllParticle();
        pc += 1;
        break;
    case 0x04: /* 0x800B16D0: p[1] != 0: copia de 0x8C B de la CObj actual, sin cabecera de 8 B ni +0x84, como cámara de
                * billboard; 0: sin cámara */
        if (SEQ_W(pc + 1) != 0) {
            u8* c = (u8*)F_LoadMalloc(lbl_80222BA8, 0x8C);

            memcpy(c, HSD_CObjGetCurrent(), 0x8C);
            memset(c, 0, 8);
            U32AT(c, 0x84) = 0;
            psSetBillboardCamera(c);
        } else {
            psSetBillboardCamera(NULL);
        }
        pc += 2;
        break;
    default: /* 0x800B1734: > 0x04, el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}
/* RKO (30/09/26 15:25) — T5.44: grupos 0x2C-0x30 (0x800B24A0-0x800B24C0): vacíos en el original (mr r3, r5; blr → el mismo pc,
 * la consola repetiría el opcode). No los usa ningún script; en el port, como un subopcode inexistente */
seqw* seq_opcode_group_2C(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    (void)seq;
    (void)r;
    SEQ_CASE_UNIMPL(pc);
}

seqw* seq_opcode_group_2D(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    (void)seq;
    (void)r;
    SEQ_CASE_UNIMPL(pc);
}

seqw* seq_opcode_group_2E(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    (void)seq;
    (void)r;
    SEQ_CASE_UNIMPL(pc);
}

seqw* seq_opcode_group_2F(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    (void)seq;
    (void)r;
    SEQ_CASE_UNIMPL(pc);
}

seqw* seq_opcode_group_30(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    (void)seq;
    (void)r;
    SEQ_CASE_UNIMPL(pc);
}

/* RKO (30/09/26 16:12) — T5.44: grupo 0x23 (0x800B7D98, 0x594 B, jumptable_8020F260, 20 subopcodes): escenario (0x00-0x08
 * y 0x11-0x12: a = struct de escenario, modelos en +0x10…) y modelos (a = GameModel, huecos de 0xB4 B en +0x3C con el
 * JObj en +0xA8); escrito desde el asm */
#include "guest/ppcfp.h"

struct HSD_JObj;
void fn_80062928(void* s, s32 b);
void fn_800627C8(void* s);
void fn_80061A10(void* s, s32 b);
void fn_80060D04(void* s, s32 b);
void fn_8006196C(void);
void fn_80061E08(void* s, s32 b, s32 c);
void fn_800624B0(void* s, s32 mode);
void fn_800619CC(void* s, s32 n);
s32 fn_80061870(void* m, s32 slot);
s32 fn_80061764(void* m, s32 slot);
s32 fn_80061510(void* m, s32 slot, s32 x);
s32 fn_800612AC(void* m, s32 slot, s32 x);
s32 fn_800611B4(void* m, s32 slot, s32 x, s32 y);
f32 PSVECDistance(const void* a, const void* b);
s32 fn_800A0370(void* m, void* slot, f32 x);
void fn_80061FF4(void* m, s32 slot);
void fn_8009D1CC(void* s);
void fn_80060B8C(void* s, s32 x);
void HSD_JObjSetFlagsAll(struct HSD_JObj* jobj, u32 flags);
void HSD_JObjClearFlagsAll(struct HSD_JObj* jobj, u32 flags);
extern gf32 lbl_80279844, lbl_80279848, lbl_802797C8;   /* 1000.0, 1.0, 0.0 */
extern gf64 lbl_80279830;                               /* 30.0 */

/* hueco i del modelo m (dirección de consola): +0x3C + 0xB4·i en aritmética u32, como el asm */
#define SEQ23_SLOT(m, i) DP(ModelSlot, DP(GameModel, (m))->slots + (u32)(i) * 0xB4)

seqw* seq_opcode_group_23(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    u32 op = SEQ_W(pc);
    seqw* a;
    seqw* b;

    switch ((op >> 16) & 0xFF) {
    case 0x00: /* 0x800B7DE0: inicializar el escenario a (b no se lee) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80062928(DP(void, SEQ_W(a)), SEQ_W(b));
        break;
    case 0x01: /* 0x800B7E0C: liberar sus modelos (+0x10/+0x14/+0x18…) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_800627C8(DP(void, SEQ_W(a)));
        break;
    case 0x02: /* 0x800B7E2C */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80061A10(DP(void, SEQ_W(a)), SEQ_W(b));
        break;
    case 0x03: /* 0x800B7E58 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80060D04(DP(void, SEQ_W(a)), SEQ_W(b));
        break;
    case 0x04: /* 0x800B7E84: fn_8006196C está vacía (el asm le pasa a y (op >> 8) & 0xFF) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_8006196C();
        break;
    case 0x05: /* 0x800B7EAC: fn_80061E08(a, b, cima de la pila) y la saca */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80061E08(DP(void, SEQ_W(a)), SEQ_W(b), SEQ_W(DP(seqw, r->r[ST_SP])));
        r->r[ST_SP] += 4;
        break;
    case 0x06: /* 0x800B7EEC: modo b del escenario a */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_800624B0(DP(void, SEQ_W(a)), SEQ_W(b));
        break;
    case 0x07: /* 0x800B7F18: solo saca una palabra de la pila (a y b no se usan) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        r->r[ST_SP] += 4;
        break;
    case 0x08: /* 0x800B7F3C: +0x5C += b (hasta 2000; entonces flag 0x20) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_800619CC(DP(void, SEQ_W(a)), SEQ_W(b));
        break;
    case 0x09: /* 0x800B7F68: hueco b del modelo a → r19/r21 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(fn_80061870(DP(void, SEQ_W(a)), SEQ_W(b)));
        break;
    case 0x0A: /* 0x800B7F9C */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(fn_80061764(DP(void, SEQ_W(a)), SEQ_W(b)));
        break;
    case 0x0B: /* 0x800B7FD0: hueco b del modelo a con p[0].hi → r19/r21 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(fn_80061510(DP(void, SEQ_W(a)), SEQ_W(b), (s16)(SEQ_W(pc) >> 16)));
        pc += 1;
        break;
    case 0x0C: /* 0x800B8014 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(fn_800612AC(DP(void, SEQ_W(a)), SEQ_W(b), (s16)(SEQ_W(pc) >> 16)));
        pc += 1;
        break;
    case 0x0D: /* 0x800B8058: con p[0].hi y p[0].lo */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(fn_800611B4(DP(void, SEQ_W(a)), SEQ_W(b), (s16)(SEQ_W(pc) >> 16), (s16)SEQ_W(pc)));
        pc += 1;
        break;
    case 0x0E: { /* 0x800B80A0: lo más cercano al JObj del hueco b del modelo a: los personajes 0 y 1 (+0x19C) o el punto
                  * (+0xF0, 0, +0xF8) de sceneWork+0x40 (+30); r19 = la distancia (float, 1000 si no hay nada más cerca),
                  * r21 = el personaje (0 si es el punto o nada) */
        u8* j;
        u32 o, c, best_c = 0;
        gf32 v[3], w[3];
        f32 best, d;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        j = DP(u8, SEQ23_SLOT(SEQ_W(a), SEQ_W(b))->jobj);
        o = U32AT(DP(u8, lbl_802261D8.sceneWork), 0x40);
        c = lbl_802261D8.chr[0];
        best = lbl_80279844.v;
        v[0].v = F32AT(j, 0x50);
        v[1].v = F32AT(j, 0x60);
        v[2].v = F32AT(j, 0x70);
        if (c != 0) {
            d = PSVECDistance((void*)v, DP(u8, c) + 0x19C);
            if (lbl_80279844.v > d) { /* el asm compara con la constante (best aún vale 1000) */
                best = d;
                best_c = c;
            }
        }
        c = lbl_802261D8.chr[1];
        if (c != 0) {
            d = PSVECDistance((void*)v, DP(u8, c) + 0x19C);
            if (best > d) {
                best = d;
                best_c = c;
            }
        }
        if (o != 0) {
            w[0].v = F32AT(DP(u8, o), 0xF0);
            w[1].v = lbl_802797C8.v;
            w[2].v = F32AT(DP(u8, o), 0xF8);
            d = (f32)((f64)PSVECDistance((void*)v, (void*)w) + lbl_80279830.v);
            if (best > d) {
                best = d;
                best_c = 0;
            }
        }
        ((gf32*)SEQ_REGP(r, 0x13))->v = best;
        r->r[0x15] = (s32)best_c;
        break;
    }
    case 0x0F: { /* 0x800B81B4: fn_800A0370(a, hueco i, 1.0) para i = b..p[0] (sin signo; p[0] se relee en cada vuelta) */
        u32 m, i;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        m = SEQ_W(a);
        for (i = SEQ_W(b); i < SEQ_W(pc) + 1; i++) {
            fn_800A0370(DP(void, m), (void*)SEQ23_SLOT(m, i), lbl_80279848.v);
        }
        pc += 1;
        break;
    }
    case 0x10: /* 0x800B8214: matriz del JObj del hueco b del modelo a → matriz del escenario (sceneWork+0x3C, +0x7C) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80061FF4(DP(void, SEQ_W(a)), SEQ_W(b));
        break;
    case 0x11: /* 0x800B8240 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_8009D1CC(DP(void, SEQ_W(a)));
        break;
    case 0x12: /* 0x800B8260 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80060B8C(DP(void, SEQ_W(a)), SEQ_W(b));
        break;
    case 0x13: { /* 0x800B828C: banderas p[1] en todo el árbol del JObj del hueco b del modelo a: p[0] = 0 poner, 1 quitar
                  * (otro: nada) */
        u32 m;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        m = SEQ_W(a);
        switch ((s32)SEQ_W(pc)) {
        case 0:
            HSD_JObjSetFlagsAll(DP(struct HSD_JObj, SEQ23_SLOT(m, SEQ_W(b))->jobj), SEQ_W(pc + 1));
            break;
        case 1:
            HSD_JObjClearFlagsAll(DP(struct HSD_JObj, SEQ23_SLOT(m, SEQ_W(b))->jobj), SEQ_W(pc + 1));
            break;
        }
        pc += 2;
        break;
    }
    default: /* > 0x13 (0x800B830C): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}
#undef SEQ23_SLOT

/* RKO (30/09/26 16:12) — T5.44: grupo 0x22 (0x800B832C, 0x112C B, jumptable_8020F2B0, 42 subopcodes): la cámara de combate
 * (a = su estado de 0x674 B, el de fn_800D605C): ángulos en grados (1/65536 de vuelta = ·182.04) y distancias ·0.1 de la
 * posición (+0x180) y del objetivo (+0x18C), personaje seguido (+0x24), claves de recorrido, tijera y banderas de su CObj
 * (+0x670); escrito desde el asm */
void* fn_800299DC(void* cam, s32 b);
void fn_800299D8(void);
void fn_80020010(void* p, s32 x);
void fn_80029964(void* cam, s32 b);
void fn_8001FC74(void* cam, u32 x);
void fn_8001EC94(void* p, u32 cobj);
void fn_8001EA8C(void* cam, s32 b);
void MATH_800127f4_(void* v, s32 a, s32 b, f32 r);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
void fn_8001DE8C(void* cam, void* mtx, void* chr, s32 x, s32 y, s32 flag);
void* fn_8001D71C(s32 i);
void fn_800200F4(void* cam, void* c1, void* c2, s32 x);
void fn_8002774C(s32 n, void* out, void* keys, void* x);
void* fn_8001D624(s32 a, s32 b);
void* fn_8001D7C8(void);
void HSD_CObjSetFlags(void* cobj, u32 f);
void HSD_CObjClearFlags(void* cobj, u32 f);
u32 HSD_CObjGetFlags(void* cobj);
void HSD_CObjSetScissorx4(void* cobj, u16 l, u16 r, u16 t, u16 b);
void fn_8001D8E4(void* cam, void* mtx, void* chr, s32 x, s32 flag);
extern gf32 lbl_8027984C, lbl_80279850, lbl_80279854, lbl_80279858, lbl_8027985C; /* 182.04, -180, 360, 180, 1.5 */
extern gf64 lbl_802797A8;                                                          /* 0.1 */

/* 0x07/0x08: +0x210 = punto de la esfera (ángulos +o+4 y +o en grados, radio +o+8); con el flag de +0x50, pasado por la
 * matriz +0x21C; si no, sumándole su traslación */
static void seq22_sphere(u8* cam, u32 o, u32 flag) {
    MATH_800127f4_(cam + 0x210, PPC_FCTIWZ(lbl_8027984C.v * F32AT(cam, o + 4)), PPC_FCTIWZ(lbl_8027984C.v * F32AT(cam, o)),
                   F32AT(cam, o + 8));
    if (U32AT(cam, 0x50) & flag) {
        PSMTXMultVec((const f32*)(cam + 0x21C), cam + 0x210, cam + 0x210);
    } else {
        F32AT(cam, 0x210) = F32AT(cam, 0x228) + F32AT(cam, 0x210);
        F32AT(cam, 0x214) = F32AT(cam, 0x238) + F32AT(cam, 0x214);
        F32AT(cam, 0x218) = F32AT(cam, 0x248) + F32AT(cam, 0x218);
    }
}

/* 0x0C/0x0D/0x11/0x12: +o = (-p[0], -p[1], 0.1 · p[2]) (floats) */
static void seq22_angles(u8* cam, u32 o, seqw* p) {
    F32AT(cam, o) = -F32AT(p, 0);
    F32AT(cam, o + 4) = -F32AT(p, 4);
    F32AT(cam, o + 8) = (f32)(lbl_802797A8.v * (f64)F32AT(p, 8));
}

/* 0x0E/0x0F/0x20/0x23: +o, +o+0x10, +o+0x20, +o+0x30 = p[0].hi, p[0].lo, p[1].hi, p[1].lo (con signo) */
static void seq22_halves(u8* cam, u32 o, seqw* p) {
    S32AT(cam, o) = (s16)(SEQ_W(p) >> 16);
    S32AT(cam, o + 0x10) = (s16)SEQ_W(p);
    S32AT(cam, o + 0x20) = (s16)(SEQ_W(p + 1) >> 16);
    S32AT(cam, o + 0x30) = (s16)SEQ_W(p + 1);
}

/* 0x15/0x16: recorrido k (0 = posición, claves en +0x2EC; 1 = objetivo, en +0x3AC): (op >> 8) & 0xFF claves de 3 floats
 * (-x, -y, 0.1 · z) tras 2 palabras de cabecera; la y de cada clave se desenrolla ±360 respecto a la anterior hasta
 * quedar en [-180, 180). Con más de 16 claves corta (cuenta = 15 y el pc queda tras la 16.ª, como el asm). La 1.ª clave va a
 * +0x1B0 + 0xC·k, la última a +0x180 + 0xC·k, y fn_8002774C(cuenta, +0x5EC + 0x40·k, claves, +0x46C + 0xC0·k).
 * Devuelve el pc tras las claves leídas */
static seqw* seq22_keys(u8* cam, u32 op, seqw* p, u32 k) {
    u32 cnt = 0x2E4 + 4 * k;
    u32 key = 0x2EC + 0xC0 * k;
    u8* e = cam;
    s32 i;

    S32AT(cam, cnt) = (op >> 8) & 0xFF;
    S32AT(cam, 0x5C + 4 * k) = (s16)(SEQ_W(p) >> 16);
    S32AT(cam, 0x6C + 4 * k) = (s16)SEQ_W(p);
    S32AT(cam, 0x7C + 4 * k) = (s16)(SEQ_W(p + 1) >> 16);
    S32AT(cam, 0x2DC + 4 * k) = (s16)SEQ_W(p + 1);
    S32AT(cam, 0x8C + 4 * k) = 0;
    p += 2;
    for (i = 0; i < S32AT(cam, cnt); i++) {
        s32 n = 0;

        if (i == 0x10) {
            S32AT(cam, cnt) = 0xF;
            break;
        }
        F32AT(e, key) = -F32AT(p, 0);
        F32AT(e, key + 4) = -F32AT(p, 4);
        if (i > 0) {
            f32 d = F32AT(e, key + 4) - F32AT(e, key - 8);   /* y − y de la clave anterior */

            if (d < lbl_80279850.v) {
                while (d < lbl_80279850.v) {
                    d += lbl_80279854.v;
                    n++;
                }
                F32AT(e, key + 4) = PPC_FMADDS(lbl_80279854.v, (f32)n, F32AT(e, key + 4));
            } else if (d >= lbl_80279858.v) {
                while (d >= lbl_80279858.v) {
                    d -= lbl_80279854.v;
                    n++;
                }
                F32AT(e, key + 4) = PPC_FNMSUBS(lbl_80279854.v, (f32)n, F32AT(e, key + 4));
            }
        }
        F32AT(e, key + 8) = (f32)(lbl_802797A8.v * (f64)F32AT(p, 8));
        p += 3;
        e += 0xC;
    }
    F32AT(cam, 0x1B0 + 0xC * k) = F32AT(cam, key);
    F32AT(cam, 0x1B4 + 0xC * k) = F32AT(cam, key + 4);
    F32AT(cam, 0x1B8 + 0xC * k) = F32AT(cam, key + 8);
    F32AT(cam, 0x180 + 0xC * k) = F32AT(cam, S32AT(cam, cnt) * 0xC + key - 0xC);
    F32AT(cam, 0x184 + 0xC * k) = F32AT(cam, S32AT(cam, cnt) * 0xC + key - 8);
    F32AT(cam, 0x188 + 0xC * k) = F32AT(cam, S32AT(cam, cnt) * 0xC + key - 4);
    fn_8002774C(S32AT(cam, cnt), cam + 0x5EC + 0x40 * k, cam + key, cam + 0x46C + 0xC0 * k);
    return p;
}

/* 0x0B/0x27: fn_8001DE8C(cam, matriz +0x21C, personaje c, +0x1C, +0x20, flag 0x100 de +0x50) */
static void seq22_follow(u8* cam, u32 c) {
    if (U32AT(cam, 0x50) & 0x100) {
        fn_8001DE8C(cam, cam + 0x21C, DP(void, c), S32AT(cam, 0x1C), S32AT(cam, 0x20), 1);
    } else {
        fn_8001DE8C(cam, cam + 0x21C, DP(void, c), S32AT(cam, 0x1C), S32AT(cam, 0x20), 0);
    }
}

seqw* seq_opcode_group_22(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    u32 op = SEQ_W(pc);
    seqw* a;
    seqw* b;
    u8* cam;

    switch ((op >> 16) & 0xFF) {
    case 0x00: /* 0x800B836C: reiniciar la cámara a (b no se lee) → r19/r21 = a (la función no toca r3: devuelve su
                * argumento) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(GA_RAW(fn_800299DC(DP(void, SEQ_W(a)), SEQ_W(b))));
        break;
    case 0x01: /* 0x800B83A0: fn_800299D8 está vacía (el asm le pasa a) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_800299D8();
        break;
    case 0x02: /* 0x800B83C0: modo b de la cámara a */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80020010(DP(void, SEQ_W(a)), SEQ_W(b));
        break;
    case 0x03: /* 0x800B83EC: (b no se lee) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80029964(DP(void, SEQ_W(a)), SEQ_W(b));
        break;
    case 0x04: /* 0x800B8418: actualizar la cámara a */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_8001FC74(DP(void, SEQ_W(a)), SEQ_W(b));
        break;
    case 0x05: /* 0x800B8444: pasar la cámara a al CObj b */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_8001EC94(DP(void, SEQ_W(a)), SEQ_W(b));
        break;
    case 0x06: /* 0x800B8470: (b no se lee) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_8001EA8C(DP(void, SEQ_W(a)), SEQ_W(b));
        break;
    case 0x07: /* 0x800B849C: +0x210 desde la posición (+0x180, flag 8) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        seq22_sphere(DP(u8, SEQ_W(a)), 0x180, 0x8);
        break;
    case 0x08: /* 0x800B8540: +0x210 desde el objetivo (+0x18C, flag 0x80) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        seq22_sphere(DP(u8, SEQ_W(a)), 0x18C, 0x80);
        break;
    case 0x09: /* 0x800B85E4: saca 2 palabras de la pila (entero, float) y arma con b el vector (b, [sp], [sp + 4]) en */
    case 0x0A: /* 0x800B8658:   la pila del marco, que el asm no usa (a no se lee) */
    {
        seqw* sp = DP(seqw, r->r[ST_SP]);
        gf32 v[3];

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        v[0].v = (f32)(s32)SEQ_W(b);
        v[1].v = (f32)(s32)SEQ_W(sp);
        v[2].v = F32AT(sp, 4);
        (void)v;
        r->r[ST_SP] += 8;
        break;
    }
    case 0x0B: /* 0x800B86CC: seguir al personaje b (+0x24) con p[0].hi/lo en +0x1C/+0x20 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        cam = DP(u8, SEQ_W(a));
        U32AT(cam, 0x24) = SEQ_W(b);
        S32AT(cam, 0x1C) = (s16)(SEQ_W(pc) >> 16);
        S32AT(cam, 0x20) = (s16)SEQ_W(pc);
        seq22_follow(cam, U32AT(cam, 0x24));
        pc += 1;
        break;
    case 0x0C: /* 0x800B8758: ángulos y distancia de la posición */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        seq22_angles(DP(u8, SEQ_W(a)), 0x180, pc);
        pc += 3;
        break;
    case 0x0D: /* 0x800B87A0: del objetivo */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        seq22_angles(DP(u8, SEQ_W(a)), 0x18C, pc);
        pc += 3;
        break;
    case 0x0E: /* 0x800B87E8: +0x5C/+0x6C/+0x7C/+0x8C */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        seq22_halves(DP(u8, SEQ_W(a)), 0x5C, pc);
        pc += 2;
        break;
    case 0x0F: /* 0x800B883C: +0x60/+0x70/+0x80/+0x90 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        seq22_halves(DP(u8, SEQ_W(a)), 0x60, pc);
        pc += 2;
        break;
    case 0x10: /* 0x800B8890: esperar (el hilo cede, NULL) mientras +0x50 tenga algún bit de p[0] */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        if (U32AT(DP(u8, SEQ_W(a)), 0x50) & SEQ_W(pc)) {
            pc = NULL;
        } else {
            pc += 1;
        }
        break;
    case 0x11: /* 0x800B88C4: +0x1B0 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        seq22_angles(DP(u8, SEQ_W(a)), 0x1B0, pc);
        pc += 3;
        break;
    case 0x12: /* 0x800B890C: +0x1BC */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        seq22_angles(DP(u8, SEQ_W(a)), 0x1BC, pc);
        pc += 3;
        break;
    case 0x13: /* 0x800B8954: CObj de la cámara de GObj (fn_8001D71C no lee a) → r19/r21 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GA_RAW(fn_8001D71C((s32)SEQ_W(a))));
        break;
    case 0x14: /* 0x800B897C: fn_800200F4(a, personaje b, su pareja +0x954, 0) y modo 5 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_800200F4(DP(void, SEQ_W(a)), DP(void, SEQ_W(b)), DP(void, U32AT(DP(u8, SEQ_W(b)), 0x954)), 0);
        fn_80020010(DP(void, SEQ_W(a)), 5);
        break;
    case 0x15: /* 0x800B89C0: recorrido de la posición */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        pc = seq22_keys(DP(u8, SEQ_W(a)), op, pc, 0);
        break;
    case 0x16: /* 0x800B8BB4: recorrido del objetivo */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        pc = seq22_keys(DP(u8, SEQ_W(a)), op, pc, 1);
        break;
    case 0x17: /* 0x800B8DA8: +0x2DC = p[0] */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        S32AT(DP(u8, SEQ_W(a)), 0x2DC) = (s32)SEQ_W(pc);
        pc += 1;
        break;
    case 0x18: /* 0x800B8DCC: +0x2E0 = p[0] */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        S32AT(DP(u8, SEQ_W(a)), 0x2E0) = (s32)SEQ_W(pc);
        pc += 1;
        break;
    case 0x19: /* 0x800B8DF0: +0x1B0 = +0xE4 (3 floats) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        cam = DP(u8, SEQ_W(a));
        F32AT(cam, 0x1B0) = F32AT(cam, 0xE4);
        F32AT(cam, 0x1B4) = F32AT(cam, 0xE8);
        F32AT(cam, 0x1B8) = F32AT(cam, 0xEC);
        break;
    case 0x1A: /* 0x800B8E24: +0x1BC = +0xF0 (3 floats) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        cam = DP(u8, SEQ_W(a));
        F32AT(cam, 0x1BC) = F32AT(cam, 0xF0);
        F32AT(cam, 0x1C0) = F32AT(cam, 0xF4);
        F32AT(cam, 0x1C4) = F32AT(cam, 0xF8);
        break;
    case 0x1B: /* 0x800B8E58: CObj de la cámara de GObj con enlace b (fn_8001D624 no lee a) → r19/r21 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(GA_RAW(fn_8001D624((s32)SEQ_W(a), (s32)SEQ_W(b))));
        break;
    case 0x1C: /* 0x800B8E8C: CObj nuevo (fn_8001D7C8) → r19/r21 y sus banderas = p[1] (sin operandos) */
        RES(GA_RAW(fn_8001D7C8()));
        HSD_CObjSetFlags(DP(void, r->r[0x13]), SEQ_W(pc + 1));
        pc += 2;
        break;
    case 0x1D: /* 0x800B8EAC: ángulos de la posición = -p[0], -p[1]; distancia = 1.5 · (+0x1C4 del personaje b); p[2] no se
                * lee */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        cam = DP(u8, SEQ_W(a));
        F32AT(cam, 0x180) = -F32AT(pc, 0);
        F32AT(cam, 0x184) = -F32AT(pc, 4);
        F32AT(cam, 0x188) = lbl_8027985C.v * F32AT(DP(u8, SEQ_W(b)), 0x1C4);
        pc += 3;
        break;
    case 0x1E: /* 0x800B8EFC: +0x198 = p[0] (float) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        F32AT(DP(u8, SEQ_W(a)), 0x198) = F32AT(pc, 0);
        pc += 1;
        break;
    case 0x1F: /* 0x800B8F20: +0x1C8 = p[0] (float) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        F32AT(DP(u8, SEQ_W(a)), 0x1C8) = F32AT(pc, 0);
        pc += 1;
        break;
    case 0x20: /* 0x800B8F44: +0x64/+0x74/+0x84/+0x94 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        seq22_halves(DP(u8, SEQ_W(a)), 0x64, pc);
        pc += 2;
        break;
    case 0x21: /* 0x800B8F98: +0x1A4 = p[0] (float) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        F32AT(DP(u8, SEQ_W(a)), 0x1A4) = F32AT(pc, 0);
        pc += 1;
        break;
    case 0x22: /* 0x800B8FBC: +0x1D4 = p[0] (float) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        F32AT(DP(u8, SEQ_W(a)), 0x1D4) = F32AT(pc, 0);
        pc += 1;
        break;
    case 0x23: /* 0x800B8FE0: +0x68/+0x78/+0x88/+0x98 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        seq22_halves(DP(u8, SEQ_W(a)), 0x68, pc);
        pc += 2;
        break;
    case 0x24: /* 0x800B9034: tijera fija (+0x29C…+0x2A8 = p[0].hi/lo, p[1].hi/lo) en el CObj +0x670; quita el flag
                * 0x20000000 (tijera animada) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        cam = DP(u8, SEQ_W(a));
        S32AT(cam, 0x29C) = (s16)(SEQ_W(pc) >> 16);
        S32AT(cam, 0x2A0) = (s16)SEQ_W(pc);
        S32AT(cam, 0x2A4) = (s16)(SEQ_W(pc + 1) >> 16);
        S32AT(cam, 0x2A8) = (s16)SEQ_W(pc + 1);
        U32AT(cam, 0x0) &= ~0x20000000u;
        S32AT(cam, 0x2BC) = 0;
        S32AT(cam, 0x2C0) = 0;
        HSD_CObjSetScissorx4(DP(void, U32AT(cam, 0x670)), (u16)S32AT(cam, 0x29C), (u16)S32AT(cam, 0x2A0),
                             (u16)S32AT(cam, 0x2A4), (u16)S32AT(cam, 0x2A8));
        pc += 2;
        break;
    case 0x25: /* 0x800B90CC: tijera animada: flag 0x20000000, destino +0x2AC…+0x2B8 = p[0].hi/lo, p[1].hi/lo, +0x2BC =
                * p[2].hi, +0x2C0 = 0 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        cam = DP(u8, SEQ_W(a));
        U32AT(cam, 0x0) |= 0x20000000u;
        S32AT(cam, 0x2AC) = (s16)(SEQ_W(pc) >> 16);
        S32AT(cam, 0x2B0) = (s16)SEQ_W(pc);
        S32AT(cam, 0x2B4) = (s16)(SEQ_W(pc + 1) >> 16);
        S32AT(cam, 0x2B8) = (s16)SEQ_W(pc + 1);
        S32AT(cam, 0x2BC) = (s16)(SEQ_W(pc + 2) >> 16);
        S32AT(cam, 0x2C0) = 0;
        pc += 3;
        break;
    case 0x26: /* 0x800B9144: como 0x0B con +0x20 = -1 y fn_8001D8E4 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        cam = DP(u8, SEQ_W(a));
        U32AT(cam, 0x24) = SEQ_W(b);
        S32AT(cam, 0x1C) = (s16)(SEQ_W(pc) >> 16);
        S32AT(cam, 0x20) = -1;
        if (U32AT(cam, 0x50) & 0x100) {
            fn_8001D8E4(cam, cam + 0x21C, DP(void, U32AT(cam, 0x24)), S32AT(cam, 0x1C), 1);
        } else {
            fn_8001D8E4(cam, cam + 0x21C, DP(void, U32AT(cam, 0x24)), S32AT(cam, 0x1C), 0);
        }
        pc += 1;
        break;
    case 0x27: { /* 0x800B91C4: como 0x0B, pero si uno de los 3 personajes del jugador de b (PlayerCfg +0x34 → +0xBC) es el
                  * personaje p[1].hi (+0x1C), la cámara pasa a seguirlo; hasta dar con él, fn_8001DE8C con +0x24 en cada
                  * hueco que no lo es (como el asm) */
        u32 pl;
        s32 i, id;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        cam = DP(u8, SEQ_W(a));
        U32AT(cam, 0x24) = SEQ_W(b);
        pl = U32AT(DP(u8, U32AT(cam, 0x24)), 0x34);
        S32AT(cam, 0x1C) = (s16)(SEQ_W(pc) >> 16);
        S32AT(cam, 0x20) = (s16)SEQ_W(pc);
        id = (s16)(SEQ_W(pc + 1) >> 16);
        for (i = 0; i < 3; i++) {
            u32 c = U32AT(DP(u8, pl), 0xBC + i * 4);

            if (c != 0 && S32AT(DP(u8, c), 0x1C) == id) {
                U32AT(cam, 0x24) = U32AT(DP(u8, pl), 0xBC + i * 4);
                seq22_follow(cam, U32AT(DP(u8, pl), 0xBC + i * 4));
                break;
            }
            seq22_follow(cam, U32AT(cam, 0x24));
        }
        pc += 2;
        break;
    }
    case 0x28: /* 0x800B92F8: +0x2C4/+0x2C8/+0x2CC = p[0]/p[3], p[1]/p[3], p[2]/p[3] (enteros con signo → float) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        cam = DP(u8, SEQ_W(a));
        F32AT(cam, 0x2C4) = (f32)(s32)SEQ_W(pc) / (f32)(s32)SEQ_W(pc + 3);
        F32AT(cam, 0x2C8) = (f32)(s32)SEQ_W(pc + 1) / (f32)(s32)SEQ_W(pc + 3);
        F32AT(cam, 0x2CC) = (f32)(s32)SEQ_W(pc + 2) / (f32)(s32)SEQ_W(pc + 3);
        pc += 4;
        break;
    case 0x29: /* 0x800B93B4: banderas p[0] del CObj a: b = 0 fijar, 1 quitar, 2 añadir (otro: nada) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        switch ((s32)SEQ_W(b)) {
        case 0:
            HSD_CObjSetFlags(DP(void, SEQ_W(a)), SEQ_W(pc));
            break;
        case 1:
            HSD_CObjClearFlags(DP(void, SEQ_W(a)), SEQ_W(pc));
            break;
        case 2: {
            u32 f = HSD_CObjGetFlags(DP(void, SEQ_W(a))) | SEQ_W(pc);

            HSD_CObjSetFlags(DP(void, SEQ_W(a)), f);
            break;
        }
        }
        pc += 1;
        break;
    default: /* > 0x29 (0x800B9440): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* RKO (16/10/26 18:34) — T5.68: grupo 0x31 completo (0x00-0x1E, jumptable_8020EDB4), desde el asm: órdenes del búfer de
 * texto 2D de code_8007f7e0.c (posición, tamaño, color, propiedades, recorte, cadenas, cuadros). Los operandos van por
 * SEQ_RegCMD1/2 y los que sobran se sacan de la pila del hilo (r[ST_SP], que sube 4 B por palabra al acabar). Los
 * callees que siguen en stub (casi todos) reciben los registros como el asm (clrlwi = sin signo, extsh/extsb = con
 * signo). El 0x1E lee un registro de texto en script + p[0] (base del script = r[ST_SP] del hilo global, como en los
 * grupos TCG). Con el subopcode > 0x1E el asm devuelve el mismo pc. */
void set_text_p(const char* s);
void fn_800836FC(u32 a, u32 b);
void fn_80083664(s32 a, s32 b, s32 c);
void set_text_size(s32 w, s32 h);
void fn_80083570(s32 a);
void fn_800834A8(s32 x, seqw* a, u32 y, seqw* b);
void set_text_color(u32 rgba);
void fn_8008339C(s32 a, s32 b, s32 c);
void fn_8008332C(s32 a);
void fn_800832BC(s32 a);
void fn_80083224(s32 a, s32 b, s32 c);
void set_text_position(s32 x, s32 y);
void fn_80083114(s32 a);
void fn_800830A4(s32 a);
void fn_80083034(s32 a);
void fn_80082F50(u32 a);
void fn_80082EDC(s32 x);
void set_text_properties(s32 x);
void fn_80082D78(s32 a, s32 b, s32 c, s32 d);
void fn_80082CB4(u32 a, s32 b, s32 c);
void fn_80082C18(u32 a, u32 b);
void fn_80082B7C(u32 a, u32 b);
void fn_80082AE0(u32 a, u32 b);
void fn_800829F0(s32 a, s32 b, s32 c, s32 d);
void fn_800828E8(s16 x0, s16 x1, s16 y0, s16 y1);
void set_text_position_2(s32 x, s32 y);
void fn_800827DC(void);
void fn_80082674(s32 tex, s32 x, s32 y, u32 rgba, s32 w, s32 h, u32 uv);

/* palabra i de la pila del hilo */
#define G31_SP(i) (DP(gu32, r->r[ST_SP] + 4u * (i))->v)

seqw* seq_opcode_group_31(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: { /* cadena en línea tras el opcode (alineada a 4) */
        u32 w;

        pc += 1;
        set_text_p((const char*)pc);
        for (;;) {
            w = SEQ_W(pc);
            if (!(w & 0xFF000000u) || !(w & 0xFF0000u) || !(w & 0xFF00u) || !(w & 0xFFu)) break;
            pc += 1;
        }
        pc += 1;
        break;
    }
    case 0x01:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_800836FC(SEQ_W(a), SEQ_W(b));
        break;
    case 0x02:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80083664((u8)SEQ_W(a), (u8)SEQ_W(b), (s8)G31_SP(0));
        r->r[ST_SP] += 4;
        break;
    case 0x03:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        set_text_size((u8)SEQ_W(a), (u8)SEQ_W(b));
        break;
    case 0x04:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80083570((s8)SEQ_W(a));
        break;
    case 0x05: /* el callee recibe los dos operandos por dirección (y no lee r3) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_800834A8((u8)G31_SP(1), a, G31_SP(0), b);
        r->r[ST_SP] += 8;
        break;
    case 0x06:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        set_text_color(SEQ_W(a));
        break;
    case 0x07:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_8008339C((u8)SEQ_W(a), (u8)SEQ_W(b), (u8)G31_SP(0));
        r->r[ST_SP] += 4;
        break;
    case 0x08:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_8008332C((u8)SEQ_W(a));
        break;
    case 0x09:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_800832BC((u8)SEQ_W(a));
        break;
    case 0x0A:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80083224((u8)SEQ_W(a), (u8)SEQ_W(b), (u8)G31_SP(0));
        r->r[ST_SP] += 4;
        break;
    case 0x0B:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        set_text_position((s16)SEQ_W(a), (s16)SEQ_W(b));
        break;
    case 0x0C:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80083114((s8)SEQ_W(a));
        break;
    case 0x0D:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_800830A4((s8)SEQ_W(a));
        break;
    case 0x0E:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80083114((s8)SEQ_W(a));
        fn_800830A4((s8)SEQ_W(b));
        break;
    case 0x0F:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80083034((u8)SEQ_W(a));
        break;
    case 0x10:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80082F50(SEQ_W(a));
        break;
    case 0x11:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80082EDC((s32)SEQ_W(a));
        break;
    case 0x12:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80082EDC((s32)~SEQ_W(a));
        break;
    case 0x13:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        set_text_properties((s32)SEQ_W(a));
        break;
    case 0x14:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80082D78((s16)SEQ_W(a), (s16)SEQ_W(b), (s16)G31_SP(1), (s16)G31_SP(0));
        r->r[ST_SP] += 8;
        break;
    case 0x15:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80082CB4(G31_SP(0), (s16)SEQ_W(a), (s16)SEQ_W(b));
        r->r[ST_SP] += 4;
        break;
    case 0x16:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80082C18(SEQ_W(a), SEQ_W(b));
        break;
    case 0x17:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80082B7C(SEQ_W(a), SEQ_W(b));
        break;
    case 0x18:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80082AE0(SEQ_W(a), SEQ_W(b));
        break;
    case 0x19:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_800829F0((s16)SEQ_W(a), (s16)SEQ_W(b), (s16)G31_SP(1), (s16)G31_SP(0));
        r->r[ST_SP] += 8;
        break;
    case 0x1A: /* recorte */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_800828E8((s16)SEQ_W(a), (s16)SEQ_W(b), (s16)G31_SP(1), (s16)G31_SP(0));
        r->r[ST_SP] += 8;
        break;
    case 0x1B:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        set_text_position_2((s16)SEQ_W(a), (s16)SEQ_W(b));
        break;
    case 0x1C:
        fn_800827DC();
        pc += 1;
        break;
    case 0x1D: /* cuadro 2D: textura a, x b; y, rgba, w, h y uv de la pila */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80082674((u16)SEQ_W(a), (s16)SEQ_W(b), (s16)G31_SP(4), G31_SP(3), (s16)G31_SP(2), (s16)G31_SP(1),
                    G31_SP(0));
        r->r[ST_SP] += 0x14;
        break;
    case 0x1E: { /* registro de texto en script + p[0]: posición (b ≠ 0: las dos coordenadas por separado), fuente,
                  * color, propiedades y la cadena (a ≠ 0: por id con fn_800836FC; si no, en línea en +0x1C) */
        u8* rec;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        rec = DP(u8, DP(SREG_T, seq->reg)->r[ST_SP] + SEQ_W(pc));
        if (SEQ_W(b) != 0) {
            fn_80083114((s8)U32AT(rec, 0x0));
            fn_800830A4((s8)U32AT(rec, 0x4));
        } else {
            set_text_position((s16)U32AT(rec, 0x0), (s16)U32AT(rec, 0x4));
        }
        fn_80083664((u8)U32AT(rec, 0x8), (u8)U32AT(rec, 0xC), (s8)U32AT(rec, 0x10));
        set_text_color(U32AT(rec, 0x14));
        set_text_properties((s32)U32AT(rec, 0x18));
        if (SEQ_W(a) != 0) {
            fn_800836FC(U32AT(rec, 0x1C), U32AT(rec, 0x20));
        } else {
            set_text_p((const char*)(rec + 0x1C));
        }
        fn_80082EDC((s32)~U32AT(rec, 0x18));
        pc += 1;
        break;
    }
    default: /* > 0x1E (0x800B3CC4): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}
#undef G31_SP

/* RKO (29/10/26 11:10) — T5.77 (P3): grupos 0x29, 0x32, 0x33 y 0x25 completos, escritos desde el asm (0x800B214C,
 * 0x800B3020, 0x800B25D0 y 0x800B3CE4). Hasta ahora eran stubs enteros: cualquier instrucción de estos grupos dejaba el
 * hilo cedido para siempre. Los callees que siguen en stub reciben los registros como el asm (clrlwi = sin signo,
 * extsh = con signo); los índices del script se suman en u32, como el asm (slwi/mulli + add), para que un índice basura
 * dé la vuelta en 32 bits en vez de salir a > 4 GB en el host. Los floats que el asm solo copia (lfs + stfs) se copian
 * como palabras. */

/* palabra de consola en dirección u32 (base + desplazamiento ya sumados en 32 bits) */
#define W32(a) (DP(gu32, (u32)(a))->v)

/* --- grupo 0x29: matrices de huesos y vectores (jumptable_8020EC90, 0x00-0x06) --- */
void fn_8010FDEC(f32* m, f32* v);             /* code_8010a6ac.c */
void* fn_8010F870(void* ap, void* mp, s32 i); /* code_8010a6ac.c */
void fn_80065CA4(u8* m);                      /* model_pos.c */
extern gf32 lbl_802797A0;                     /* .sdata2 (escala 1 de 0x29/06) */
extern gf32 lbl_802797A4;                     /* .sdata2 (rotación 0 de 0x29/06) */

seqw* seq_opcode_group_29(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: { /* 0x800B2198: columna i (palabra en línea) de la matriz a = vector b: a[i], a[i + 4], a[i + 8] */
        u32 m;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        m = GADDR(a) + (SEQ_W(pc) << 2);
        W32(m) = SEQ_W(b);
        W32(m + 0x10) = SEQ_W(b + 1);
        W32(m + 0x20) = SEQ_W(b + 2);
        pc += 1;
        break;
    }
    case 0x01: { /* 0x800B21DC: vector b = columna i de la matriz a */
        u32 m;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        m = GADDR(a) + (SEQ_W(pc) << 2);
        SEQ_W(b) = W32(m);
        SEQ_W(b + 1) = W32(m + 0x10);
        SEQ_W(b + 2) = W32(m + 0x20);
        pc += 1;
        break;
    }
    case 0x02: /* 0x800B2220: los punteros de los operandos (no sus valores) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_8010FDEC((f32*)a, (f32*)b);
        break;
    case 0x03: { /* 0x800B2248: lista del hueco k (palabra en línea) del objeto a (+k·0xB4 + 0xB0, siguiente en +4):
                  * avanza n nodos (2.ª palabra) o hasta NULL; resultado = +0xC del objeto de +8 del nodo */
        u32 n, p, j;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        n = SEQ_W(pc + 1);
        p = W32(SEQ_W(a) + SEQ_W(pc) * 0xB4 + 0xB0);
        for (j = 0; j < n && p != 0; j++) {
            p = W32(p + 4);
        }
        p = W32(W32(p + 8) + 0xC);
        RES(p != 0 ? p : 0);
        pc += 2;
        break;
    }
    case 0x04: /* 0x800B22C0: r19/r21 = fn_8010F870(a, +0x3C de a, b) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(GADDR(fn_8010F870(DP(void, SEQ_W(a)), DP(void, W32(SEQ_W(a) + 0x3C)), (s32)SEQ_W(b))));
        break;
    case 0x05: { /* 0x800B22F8: el modelo de b a la traslación del hueso 0 de a menos c · el eje z del hueso 0 de b */
        seqw* c;
        u8* mb;
        u8* ja;
        u8* jb;
        gf32 v[3];
        gf32 t[3];
        f32 nc;
        f32 x, y, z;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        pc = SEQ_RegCMD1(seq, r, &c, pc);
        mb = DP(u8, SEQ_W(b));
        nc = -F32AT(c, 0);
        jb = DP(u8, U32AT(DP(u8, U32AT(mb, 0x3C)), 0xA8));
        v[0].v = F32AT(jb, 0x48);
        x = PPC_FMULS(F32AT(jb, 0x48), nc);
        v[1].v = F32AT(jb, 0x58);
        y = PPC_FMULS(F32AT(jb, 0x58), nc);
        z = PPC_FMULS(F32AT(jb, 0x68), nc);
        v[2].v = F32AT(jb, 0x68);
        ja = DP(u8, U32AT(DP(u8, U32AT(DP(u8, SEQ_W(a)), 0x3C)), 0xA8));
        t[0].v = F32AT(ja, 0x50);   /* el asm guarda también la traslación en su pila (no la usa) */
        t[1].v = F32AT(ja, 0x60);
        t[2].v = F32AT(ja, 0x70);
        v[0].v = PPC_FADDS(x, t[0].v);
        v[1].v = PPC_FADDS(y, t[1].v);
        v[2].v = PPC_FADDS(z, t[2].v);
        fn_800655C4(mb, (void*)v);
        fn_80065CA4(mb);
        break;
    }
    case 0x06: { /* 0x800B23CC: hueso k (2.ª palabra) del modelo de +0x80 de a: bits 0x40/0x80/0x100 (1.ª palabra) =
                  * escala (1,1,1) en +4, rotación (0,0,0) en +0x14 y (1,1,1) en +0x34 */
        u32 m;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        m = W32(SEQ_W(a) + 0x80);
        if (SEQ_W(pc) & 0x40) {
            u32 p = W32(m + 0x3C) + SEQ_W(pc + 1) * 0xB4 + 0x4;

            DP(gf32, p)->v = lbl_802797A0.v;
            DP(gf32, p + 4)->v = lbl_802797A0.v;
            DP(gf32, p + 8)->v = lbl_802797A0.v;
        }
        if (SEQ_W(pc) & 0x80) {
            u32 p = W32(m + 0x3C) + SEQ_W(pc + 1) * 0xB4 + 0x14;

            DP(gf32, p)->v = lbl_802797A4.v;
            DP(gf32, p + 4)->v = lbl_802797A4.v;
            DP(gf32, p + 8)->v = lbl_802797A4.v;
        }
        if (SEQ_W(pc) & 0x100) {
            u32 p = W32(m + 0x3C) + SEQ_W(pc + 1) * 0xB4 + 0x34;

            DP(gf32, p)->v = lbl_802797A0.v;
            DP(gf32, p + 4)->v = lbl_802797A0.v;
            DP(gf32, p + 8)->v = lbl_802797A0.v;
        }
        pc += 2;
        break;
    }
    default: /* > 0x06 (0x800B2478): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* --- grupo 0x32: estado del dibujo 2D de tex2d.c y de txtscr.c (jumptable_8020ED4C, 0x00-0x19) --- */
void init_tpl(s32 id, u32 layer);                  /* tex2d.c */
void fn_80084C84(s32 a, s32 b, s32 c);
void fn_80084C5C(s32 f);
void fn_80084C34(s32 f);
void fn_80084B8C(s32 z);
void set_rgba(u32 c);
void fn_80084A7C(f32 v);
void fn_800849F4(s32 f, f32 v);
void fn_800849CC(void* uv);
void fn_80085010(u32 layer);
void fn_80084FD4(void);
void fn_8007F6E0(s32 gx_link, s32 prio, s32 a, s32 b); /* txtscr.c */
void set_DAT_80277100_to_0(void);
void fn_8007FCA8(s32 x);                           /* code_8007f7e0.c (stub; el asm pasa un u16) */
void fn_8007FC60(s32 x);
extern gu32 lbl_802402F0[8];                       /* .bss: 4 pares de floats (uv) del dibujo 2D */

seqw* seq_opcode_group_32(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x800B306C */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        init_tpl((u16)SEQ_W(a), SEQ_W(b));
        break;
    case 0x01: /* 0x800B309C */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        init_tpl2((u16)SEQ_W(a), SEQ_W(b));
        break;
    case 0x02: /* 0x800B30CC: (u8) a, b y la cima de la pila */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80084C84((u8)SEQ_W(a), (u8)SEQ_W(b), (u8)SEQ_W(DP(seqw, r->r[ST_SP])));
        r->r[ST_SP] += 4;
        break;
    case 0x03: /* 0x800B3118 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80084BE4((u8)SEQ_W(a));
        break;
    case 0x04: /* 0x800B313C */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80084C5C((s32)SEQ_W(a));
        break;
    case 0x05: /* 0x800B315C */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80084C0C((s32)SEQ_W(a));
        break;
    case 0x06: /* 0x800B317C */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80084C34((s32)SEQ_W(a));
        break;
    case 0x07: /* 0x800B319C */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80084BB4((s16)SEQ_W(a), (s16)SEQ_W(b));
        break;
    case 0x08: /* 0x800B31D0 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80084B8C((s16)SEQ_W(a));
        break;
    case 0x09: /* 0x800B31F4 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        set_tex_stretch((s16)SEQ_W(a), (s16)SEQ_W(b));
        break;
    case 0x0A: /* 0x800B3228 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        set_rgba(SEQ_W(a));
        break;
    case 0x0B: /* 0x800B3248: (u8) a, b y la cima de la pila */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        set_rgb((u8)SEQ_W(a), (u8)SEQ_W(b), (u8)SEQ_W(DP(seqw, r->r[ST_SP])));
        r->r[ST_SP] += 4;
        break;
    case 0x0C: /* 0x800B3294 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        set_alpha((u8)SEQ_W(a));
        break;
    case 0x0D: /* 0x800B32B8 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80084AB0(F32AT(a, 0));
        break;
    case 0x0E: /* 0x800B32D8 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80084A7C(F32AT(a, 0));
        break;
    case 0x0F: /* 0x800B32F8: fn_800849F4(b, float a) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_800849F4((s32)SEQ_W(b), F32AT(a, 0));
        break;
    case 0x10: { /* 0x800B3324: par i (palabra en línea) de lbl_802402F0 = (a, b) y fn_800849CC(lbl_802402F0) */
        u32 t = GADDR(lbl_802402F0);

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        W32(t + (SEQ_W(pc) << 3)) = SEQ_W(a);
        W32(t + (SEQ_W(pc) << 3) + 4) = SEQ_W(b);
        fn_800849CC((void*)lbl_802402F0);
        pc += 1;
        break;
    }
    case 0x11: /* 0x800B3378: copia 0x20 B de a en lbl_802402F0 y fn_800849CC */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        memcpy((void*)lbl_802402F0, a, 0x20);
        fn_800849CC((void*)lbl_802402F0);
        break;
    case 0x12: /* 0x800B33B0 */
        fn_800849C0();
        pc += 1;
        break;
    case 0x13: /* 0x800B33BC */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80085010(SEQ_W(a));
        break;
    case 0x14: /* 0x800B33DC */
        fn_80084FD4();
        pc += 1;
        break;
    case 0x15: { /* 0x800B33E8: (u8) a, (u8) b y dos palabras de la pila (la 2.ª, la de +4, va de 3.er argumento) */
        seqw* sp;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        sp = DP(seqw, r->r[ST_SP]);
        fn_8007F6E0((u8)SEQ_W(a), (u8)SEQ_W(b), (s32)SEQ_W(sp + 1), (u16)SEQ_W(sp));
        r->r[ST_SP] += 8;
        break;
    }
    case 0x16: /* 0x800B3438 */
        set_DAT_80277100_to_0();
        pc += 1;
        break;
    case 0x17: /* 0x800B3444 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_8007FCA8((u16)SEQ_W(a));
        break;
    case 0x18: /* 0x800B3468 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_8007FC60((u16)SEQ_W(a));
        break;
    case 0x19: { /* 0x800B348C: registro de dibujo en script + palabra en línea (base = r[ST_SP] del hilo global):
                  * textura (init_tpl2 si a ≠ 0, init_tpl si no), color, desplazamiento, estiramiento, rgba, dos
                  * floats, flags y, con el bit 0x1000 de los flags, las uv de +0x34 */
        u32 p;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        p = DP(SREG_T, seq->reg)->r[ST_SP] + SEQ_W(pc);
        if (SEQ_W(a) != 0) {
            init_tpl2((u16)W32(p), W32(p + 0x4));
        } else {
            init_tpl((u16)W32(p), W32(p + 0x4));
        }
        fn_80084C84((u8)W32(p + 0x8), (u8)W32(p + 0xC), (u8)W32(p + 0x10));
        fn_80084BB4((s16)W32(p + 0x14), (s16)W32(p + 0x18));
        set_tex_stretch((s16)W32(p + 0x1C), (s16)W32(p + 0x20));
        set_rgba(W32(p + 0x24));
        fn_80084AB0(DP(gf32, p + 0x28)->v);
        fn_80084A7C(DP(gf32, p + 0x2C)->v);
        fn_80084C5C((s32)W32(p + 0x30));
        if (W32(p + 0x30) & 0x1000) {
            fn_800849CC(DP(void, p + 0x34));
        }
        fn_800849C0();
        pc += 1;
        break;
    }
    default: /* > 0x19 (0x800B3560): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* --- grupo 0x33: tiras y polígonos 2D de code_8007a850.c (jumptable_8020ECD0, 0x00-0x1E): el script deja en .sbss
 * los punteros a los vértices (P = lbl_80277214, 3 floats por vértice) y a los colores (Q = lbl_80277210), la textura,
 * los flags y los floats, y los subopcodes 0x15-0x1B dibujan con ellos; el 0x1E lo hace desde un registro del script.
 * El resultado va solo a r19. --- */
void fn_8007F648(void* p);                         /* txtscr.c */
void fn_8007F608(void);
/* code_8007a850.c, en stub (firmas de callgraph argregs; el 9.º de fn_8007E478/fn_8007DEE4 va en la pila: lhz +0xA) */
u32 fn_8007F378(void* v, void* v2, u32 c0, u32 c1, s32 n, s32 flags);
u32 fn_8007EF7C(void* v, void* c, s32 n, s32 tex, s32 flags);
u32 fn_8007E478(void* v, void* c, void* uv, s32 x, s32 y, s32 n, u32 tex, u32 b, s32 flags);
u32 fn_8007DEE4(void* v, void* c, void* uv, s32 x, s32 y, s32 n, u32 tex, u32 b, s32 flags);
u32 fn_8007DE48(void* v, u32 c, s32 n, s32 tex, s32 flags, f32 f);
void* fn_8007ECD8(s32 a, void* pos, void* scale, u32 color, u32 tex, u32 b, void* uv, u32 flags, f32 z);
extern gu32 lbl_80277214;     /* P: vértices (3 floats cada uno) */
extern gu32 lbl_80277210;     /* Q: colores (una palabra cada uno) */
extern gu32 lbl_8027721C;     /* textura */
extern gu32 lbl_80277218;
extern gu8 lbl_8027720D;      /* número de vértices */
extern gu8 lbl_8027720C;
extern gu32 lbl_80277204[2];  /* dos floats (escala) */
extern gf32 lbl_80277200;
extern gf32 lbl_802771FC;
extern gu16 lbl_802771FA;     /* flags */
extern gu16 lbl_802771F8;

/* libera P (k = 0) o Q (k = 1) del pool de F_LoadMalloc si hay algo */
static void g33_free(gu32* g) {
    if (g->v != 0) {
        SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, g->v));
        g->v = 0;
    }
}

seqw* seq_opcode_group_33(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;

#define G33_P lbl_80277214.v
#define G33_Q lbl_80277210.v
/* por GADDR/DP: pasada directa como 7.º argumento (en la pila del host), ld no puede relajar el GOTPCREL (ppcdiff, -fPIC) */
#define G33_UV DP(void, GADDR(lbl_802402F0))
    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x800B2620: b = 0: P = a vértices nuevos (0xC B); b = 1: Q = a colores (4 B); libera los de antes */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        switch ((s32)SEQ_W(b)) {
        case 0:
            g33_free(&lbl_80277214);
            G33_P = GADDR(F_LoadMalloc(lbl_80222BA8, SEQ_W(a) * 0xC));
            break;
        case 1:
            g33_free(&lbl_80277210);
            G33_Q = GADDR(F_LoadMalloc(lbl_80222BA8, SEQ_W(a) << 2));
            break;
        }
        break;
    case 0x01: /* 0x800B26D4: a = 0: libera P; 1: libera Q */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        switch ((s32)SEQ_W(a)) {
        case 0: g33_free(&lbl_80277214); break;
        case 1: g33_free(&lbl_80277210); break;
        }
        break;
    case 0x02: /* 0x800B274C: a = 0: P = NULL; 1: Q = NULL (sin liberar) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        switch ((s32)SEQ_W(a)) {
        case 0: G33_P = 0; break;
        case 1: G33_Q = 0; break;
        }
        break;
    case 0x03: /* 0x800B2794 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        lbl_8027721C.v = SEQ_W(a);
        break;
    case 0x04: /* 0x800B27B4 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        lbl_80277218.v = SEQ_W(a);
        break;
    case 0x05: /* 0x800B27D4: P = el propio operando */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        G33_P = GADDR(a);
        break;
    case 0x06: { /* 0x800B27F0: vértice i (palabra en línea) = (a, b, cima de la pila) */
        u32 sp;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        sp = r->r[ST_SP];
        W32(G33_P + SEQ_W(pc) * 0xC) = SEQ_W(a);
        W32(G33_P + SEQ_W(pc) * 0xC + 4) = SEQ_W(b);
        W32(G33_P + SEQ_W(pc) * 0xC + 8) = W32(sp);
        r->r[ST_SP] += 4;
        pc += 1;
        break;
    }
    case 0x07: /* 0x800B2864: Q = el propio operando */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        G33_Q = GADDR(a);
        break;
    case 0x08: /* 0x800B2880: color i (palabra en línea) = a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        W32(G33_Q + (SEQ_W(pc) << 2)) = SEQ_W(a);
        pc += 1;
        break;
    case 0x09: { /* 0x800B28AC: color i = (a, b, cima de la pila, su alfa): un byte de cada uno */
        u32 sp;
        u32 q;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        sp = r->r[ST_SP];
        q = G33_Q + (SEQ_W(pc) << 2);
        W32(q) = (SEQ_W(a) << 24) | ((SEQ_W(b) & 0xFF) << 16) | ((W32(sp) & 0xFF) << 8) | (W32(q) & 0xFF);
        r->r[ST_SP] += 4;
        pc += 1;
        break;
    }
    case 0x0A: { /* 0x800B290C: alfa del color i = a */
        u32 q;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        q = G33_Q + (SEQ_W(pc) << 2);
        W32(q) = (W32(q) & 0xFFFFFF00) | (SEQ_W(a) & 0xFF);
        pc += 1;
        break;
    }
    case 0x0B: /* 0x800B2940 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        lbl_8027720D.v = (u8)SEQ_W(a);
        break;
    case 0x0C: /* 0x800B2960 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        lbl_8027720C.v = (u8)SEQ_W(a);
        break;
    case 0x0D: /* 0x800B2980: los dos floats de lbl_80277204 desde a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        memcpy((void*)lbl_80277204, a, 8);
        break;
    case 0x0E: /* 0x800B29A4: lbl_80277204 = (a, b) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        lbl_80277204[0].v = SEQ_W(a);
        lbl_80277204[1].v = SEQ_W(b);
        break;
    case 0x0F: /* 0x800B29D8: las uv (0x20 B) desde a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        memcpy(G33_UV, a, 0x20);
        break;
    case 0x10: { /* 0x800B2A04: par i de las uv = (a, b) */
        u32 t = GADDR(lbl_802402F0);

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        W32(t + (SEQ_W(pc) << 3)) = SEQ_W(a);
        W32(t + (SEQ_W(pc) << 3) + 4) = SEQ_W(b);
        pc += 1;
        break;
    }
    case 0x11: /* 0x800B2A50 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        lbl_80277200.v = F32AT(a, 0);
        break;
    case 0x12: /* 0x800B2A70 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        lbl_802771FC.v = F32AT(a, 0);
        break;
    case 0x13: /* 0x800B2A90 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        lbl_802771FA.v = (u16)SEQ_W(a);
        break;
    case 0x14: /* 0x800B2AB0 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        lbl_802771F8.v = (u16)SEQ_W(a);
        break;
    case 0x15: /* 0x800B2AD0 */
        r->r[0x13] = fn_8007F378(DP(void, G33_P), DP(void, G33_P + 0xC), W32(G33_Q), W32(G33_Q + 4), lbl_8027720C.v,
                                 lbl_802771FA.v);
        pc += 1;
        break;
    case 0x16: /* 0x800B2AFC */
        r->r[0x13] = fn_8007EF7C(DP(void, G33_P), DP(void, G33_Q), lbl_8027720D.v, lbl_8027720C.v, lbl_802771FA.v);
        pc += 1;
        break;
    case 0x17: /* 0x800B2B20 */
        r->r[0x13] = GADDR(fn_8007ECD8(lbl_802771F8.v, DP(void, G33_P), (void*)lbl_80277204, W32(G33_Q),
                                       lbl_8027721C.v, lbl_80277218.v, G33_UV, lbl_802771FA.v, lbl_80277200.v));
        pc += 1;
        break;
    case 0x18: /* 0x800B2B5C */
        r->r[0x13] = fn_8007E478(DP(void, G33_P), DP(void, G33_Q), G33_UV, 0, 0, lbl_8027720D.v, lbl_8027721C.v,
                                 lbl_80277218.v, lbl_802771FA.v);
        pc += 1;
        break;
    case 0x19: /* 0x800B2B98 */
        r->r[0x13] = fn_8007DEE4(DP(void, G33_P), DP(void, G33_Q), G33_UV, 0, 0, lbl_8027720D.v, lbl_8027721C.v,
                                 lbl_80277218.v, lbl_802771FA.v);
        pc += 1;
        break;
    case 0x1A: /* 0x800B2BD4 */
        r->r[0x13] = fn_8007DE48(DP(void, G33_P), W32(G33_Q), lbl_8027720D.v, lbl_8027720C.v, lbl_802771FA.v,
                                 lbl_802771FC.v);
        pc += 1;
        break;
    case 0x1B: /* 0x800B2C00 */
        r->r[0x13] = GADDR(fn_8007DA6C(DP(f32, G33_P), DP(void, G33_Q), G33_UV, lbl_8027720D.v, lbl_8027721C.v,
                                       lbl_80277218.v, lbl_802771FA.v, lbl_802771FC.v, lbl_80277200.v));
        pc += 1;
        break;
    case 0x1C: /* 0x800B2C38: el puntero del operando */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_8007F648((void*)a);
        break;
    case 0x1D: /* 0x800B2C58 */
        fn_8007F608();
        pc += 1;
        break;
    case 0x1E: { /* 0x800B2C64: dibujo k = a (1-7) desde el registro R = script + palabra en línea (base = r[ST_SP] del
                  * hilo global); 2-5 dejan P y Q a NULL al acabar */
        u32 R, k, n, c;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        k = SEQ_W(a);
        R = DP(SREG_T, seq->reg)->r[ST_SP] + SEQ_W(pc);
        switch (k) {
        case 0: /* 0x800B2FF8: nada */
            break;
        case 1: /* 0x800B2CAC */
            r->r[0x13] = fn_8007F378(DP(void, R), DP(void, R + 0xC), W32(R + 0x18), W32(R + 0x1C), (u8)W32(R + 0x20),
                                     (u16)W32(R + 0x24));
            break;
        case 2: { /* 0x800B2CD8: R = {n, n vértices, n colores, ?, flags} */
            u32 q, e, d;

            n = W32(R);
            lbl_8027720D.v = (u8)n;
            G33_P = R + 4;
            q = R + (u8)n * 0xC + 4;
            G33_Q = q;
            e = R + (u8)n * 0xC + ((u8)n << 2);
            c = W32(e + 4);
            lbl_8027720C.v = (u8)c;
            d = W32(e + 8);
            lbl_802771FA.v = (u16)d;
            r->r[0x13] = fn_8007EF7C(DP(void, R + 4), DP(void, q), (u8)n, (u8)c, (u16)d);
            G33_P = 0;
            G33_Q = 0;
            break;
        }
        case 3: { /* 0x800B2D3C: R = {tex, b, 1 vértice, 1 color, escala, uv, z, a, flags}; el asm pasa z, a y los
                   * flags desde sus registros y el resto releyendo los globales */
            f32 z;
            u16 a0, fl;

            lbl_8027721C.v = W32(R);
            lbl_80277218.v = W32(R + 4);
            G33_P = R + 8;
            G33_Q = R + 0x14;
            memcpy((void*)lbl_80277204, DP(void, R + 0x18), 8);
            memcpy(G33_UV, DP(void, R + 0x20), 0x20);
            z = DP(gf32, R + 0x40)->v;
            lbl_80277200.v = z;
            a0 = (u16)W32(R + 0x44);
            lbl_802771F8.v = a0;
            fl = (u16)W32(R + 0x48);
            lbl_802771FA.v = fl;
            r->r[0x13] = GADDR(fn_8007ECD8(a0, DP(void, G33_P), (void*)lbl_80277204, W32(G33_Q), lbl_8027721C.v,
                                           lbl_80277218.v, G33_UV, fl, z));
            G33_P = 0;
            G33_Q = 0;
            break;
        }
        case 4: /* 0x800B2DD8: R = {tex, b, n, n vértices, n colores, uv, flags} */
        case 5: { /* 0x800B2E84: igual con fn_8007DEE4 */
            u32 o;

            lbl_8027721C.v = W32(R);
            lbl_80277218.v = W32(R + 4);
            n = W32(R + 8);
            G33_P = R + 0xC;
            lbl_8027720D.v = (u8)n;
            o = (u8)n * 0xC;
            G33_Q = R + o + 0xC;
            memcpy(G33_UV, DP(void, R + o + ((u8)n << 2) + 0xC), 0x20);
            c = W32(R + o + ((u32)lbl_8027720D.v << 2) + 0x2C);
            lbl_802771FA.v = (u16)c;
            if (k == 4) {
                r->r[0x13] = fn_8007E478(DP(void, G33_P), DP(void, G33_Q), G33_UV, 0, 0, lbl_8027720D.v,
                                         lbl_8027721C.v, lbl_80277218.v, (u16)c);
            } else {
                r->r[0x13] = fn_8007DEE4(DP(void, G33_P), DP(void, G33_Q), G33_UV, 0, 0, lbl_8027720D.v,
                                         lbl_8027721C.v, lbl_80277218.v, (u16)c);
            }
            G33_P = 0;
            G33_Q = 0;
            break;
        }
        case 6: /* 0x800B2F30 */
            r->r[0x13] = fn_8007DE48(DP(void, R), W32(R + 0xC), (u8)W32(R + 0x14), (u8)W32(R + 0x18),
                                     (u16)W32(R + 0x1C), DP(gf32, R + 0x10)->v);
            break;
        case 7: { /* 0x800B2F60: R = {tex, b, n, flags, 1 vértice, 1 + n colores…}: con el bit 0x100 de los flags,
                   * un solo color (índice 1); si no, n; detrás del color elegido, escala (8 B) y dos floats */
            u32 o;
            f32 f1, f2;

            lbl_8027721C.v = W32(R);
            lbl_80277218.v = W32(R + 4);
            n = W32(R + 8);
            lbl_8027720D.v = (u8)n;
            c = W32(R + 0xC);
            lbl_802771FA.v = (u16)c;
            G33_P = R + 0x10;
            G33_Q = R + 0x1C;
            o = R + (((c & 0x100) ? 1 : (u8)n) << 2);
            memcpy(G33_UV, DP(void, o + 0x1C), 8);
            f1 = DP(gf32, o + 0x24)->v;
            lbl_802771FC.v = f1;
            f2 = DP(gf32, o + 0x28)->v;
            lbl_80277200.v = f2;
            r->r[0x13] = GADDR(fn_8007DA6C(DP(f32, G33_P), DP(void, G33_Q), G33_UV, lbl_8027720D.v, lbl_8027721C.v,
                                           lbl_80277218.v, lbl_802771FA.v, f1, f2));
            break;
        }
        default: /* > 7: nada */
            break;
        }
        pc += 1;
        break;
    }
    default: /* > 0x1E (0x800B2FFC): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
#undef G33_P
#undef G33_Q
#undef G33_UV
    return pc;
}

/* --- grupo 0x25: inicio y estado de los modos de juego de code_80057598.c (jumptable_8020EE30, 0x00-0x0D). Los
 * «li r3, 0» y «li r4, 0» que el asm pone antes de varias llamadas no son argumentos (argregs: el callee no los lee);
 * las funciones siguen en stub hasta que P1 las porte. --- */
void fn_800590BC(u32 a, u32 b);
void fn_80058F14(void);
void fn_80057874(void);
void fn_80057864(void);
void fn_80057854(void);
void fn_80057844(void);
void fn_80057734(u32 v);
void fn_80057644(u32 v);
void fn_80057634(void);
void fn_800575E8(void);
s32 fn_800575C8(s32 x);
s32 fn_800575A8(s32 x);
s32 fn_80057A0C(void);
s32 fn_80058F0C(void);

seqw* seq_opcode_group_25(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x800B3D28 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_800590BC(SEQ_W(a), SEQ_W(b));
        break;
    case 0x01: /* 0x800B3D54 */
        pc += 1;
        fn_80058F14();
        break;
    case 0x02: /* 0x800B3D64 */
        pc += 1;
        fn_80057874();
        break;
    case 0x03: /* 0x800B3D74 */
        pc += 1;
        fn_80057864();
        break;
    case 0x04: /* 0x800B3D84 */
        pc += 1;
        fn_80057854();
        break;
    case 0x05: /* 0x800B3D94 */
        pc += 1;
        fn_80057844();
        break;
    case 0x06: /* 0x800B3DA4 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80057734(SEQ_W(a));
        break;
    case 0x07: /* 0x800B3DC8 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80057644(SEQ_W(a));
        break;
    case 0x08: /* 0x800B3DEC */
        pc += 1;
        fn_80057634();
        break;
    case 0x09: /* 0x800B3DFC */
        pc += 1;
        fn_800575E8();
        break;
    case 0x0A: /* 0x800B3E0C: r19/r21 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(fn_800575C8((s32)SEQ_W(a)));
        break;
    case 0x0B: /* 0x800B3E34 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(fn_800575A8((s32)SEQ_W(a)));
        break;
    case 0x0C: /* 0x800B3E5C: el asm le pasa el valor de a, que fn_80057A0C no lee */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(fn_80057A0C());
        break;
    case 0x0D: /* 0x800B3E84: ídem (fn_80058F0C devuelve 0) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(fn_80058F0C());
        break;
    default: /* > 0x0D (0x800B3EA8): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}
#undef W32

#endif
