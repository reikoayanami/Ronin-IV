/* RKO (27/09/26 11:05) — T5.21: game/seq7.c = trozo de seq.c (0x800A76EC-0x800AA430, G4NJDA): grupos de opcodes 0x14,
 * 0x13, 0x12, 0x11 (SEQ_CmdOBJ) y 0x10, más el helper fn_800AA3C4. En el DOL, su asm original; en el port, C solo de
 * los subopcodes que pidió la frontera (el resto avisa con SEQ_CASE_UNIMPL). C++ en el DOL. */
#include "game/gobj.h"
#include "game/seq.h"
#include "game/obj.h"

EXTERN_C_BEGIN
#if defined(__MWERKS__)
extern u8 jumptable_8020E318[];
extern u8 jumptable_8020E37C[];
extern u8 jumptable_8020E3DC[];
extern u8 jumptable_8020E474[];
extern u8 jumptable_8020E494[];
extern u8 lbl_8022342C[0xC7C];
extern u8 lbl_80228F28[0xC0];
extern u8 lbl_80277AC0;
extern u8 lbl_80277AC1;
extern u8 lbl_80277AC2;
extern u8 lbl_80277AC3[0x5];
extern gf64 lbl_802796E8;
extern gf32 lbl_80279700;
extern gf64 lbl_80279708;
extern gf32 lbl_80279710;
extern gf32 lbl_80279714;
extern gf32 lbl_80279718;
extern gf32 lbl_8027971C;
extern gf64 lbl_80279720;
extern gf32 lbl_80279728;
extern gf32 lbl_8027972C;
/* destinos de los `bl` del asm (declarados solo para MWCC) */
void fn_8006BBF0();
void fn_80064C0C();
void fn_80066F10();
void fn_80064120();
void fn_801D8E70();
void fn_800AA3C4();
void fn_801D86B8();
void fn_801D8700();
void fn_801D878C();
void fn_801D8748();
void fn_801D8520();
void fn_801D85B4();
void fn_801D8680();
void fn_801D8648();
void fn_801D8CF0();
void fn_801D8D30();
void fn_801D8DB0();
void fn_801D8D70();
void fn_801D8B80();
void fn_801D8C04();
void fn_801D8CBC();
void fn_801D8C88();
void __shl2i();
void HSD_CObjSetScissorx4();
void DeleteNameObj();
void fn_80070158();
void fn_8006C0E8();
void fn_8006BFC4();
void fn_80065CA4();
void movement_calculate();
void fn_800651D8();
void fn_800652F8();
void fn_800655C4();
void fn_8006593C();
void movement_set_chr();
void fn_800654B4();
void fn_80065500();
void correct_forward_movement_towards_opponent();
void HSD_JObjSetFlagsAll();
void HSD_JObjClearFlagsAll();
void fn_8006BD94();
void fn_80088390();
void fn_80067034();
void fn_8006428C();
void fn_80064BD8();
void fn_80065FD0();
void fn_8006BF00();
void fn_8006BE8C();
void fn_800A0434();
void fn_800A0498();
void fn_800A0504();
void fn_800651C4();
void fn_800A0410();
void fn_800A0370();
void fn_8009FF68();
void fn_80062050();
void fn_80062090();
void HSD_JObjGetDObj();
void HSD_MObjGetTObj();
void fn_8006EBCC();
void fn_8006EB98();
void handle_mot_flags();
void fn_8006EA3C();
void animation_parse();
void fn_8006C698();
void fn_8006E480();
void fn_8006E3F8();
void fn_8006E8D8();
void fn_8006EA0C();
void fn_800704A4();
void fn_8006EB0C();
void fn_8006E994();
void fn_80067E94();
void fn_80067FBC();
void fn_80067D14();
void fn_80067A88();
void fn_80067C50();
void fn_8006764C();
void fn_8006B5AC();
void fn_800675D8();
void fn_80067444();
void fn_8006733C();
void fn_80067218();
void fn_80067B98();
void __cvt_fp2unsigned();
asm seqw* seq_opcode_group_14(_SEQ_T* seq, SREG_T* r, seqw* pc) {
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
    stfd f27, 0x40(r1)
    psq_st f27, 0x48(r1), 0, 0
    stfd f26, 0x30(r1)
    psq_st f26, 0x38(r1), 0, 0
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    stw r28, 0x20(r1)
    lwz r0, 0x0(r5)
    mr r31, r5
    mr r30, r4
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x18
    bgt lbl_800A8540
    lis r5, jumptable_8020E318@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020E318@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0x8(r1)
    lis r4, lbl_80228F28@ha
    mr r6, r3
    lwz r3, 0xc(r1)
    lwz r5, 0x0(r5)
    addi r0, r4, lbl_80228F28@l
    lwz r3, 0x0(r3)
    mr r31, r6
    mulli r4, r5, 0x18
    add r4, r0, r4
    bl fn_80067E94
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800A8540
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0x8(r1)
    lis r4, lbl_80228F28@ha
    mr r6, r3
    lwz r3, 0xc(r1)
    lwz r5, 0x0(r5)
    addi r0, r4, lbl_80228F28@l
    lwz r3, 0x0(r3)
    mr r31, r6
    mulli r4, r5, 0x18
    add r4, r0, r4
    bl fn_80067FBC
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800A8540
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    cmpwi r3, 0x0
    beq lbl_800A8540
    lwz r5, 0x8(r1)
    lis r4, lbl_80228F28@ha
    addi r0, r4, lbl_80228F28@l
    lwz r4, 0x0(r5)
    mulli r4, r4, 0x18
    add r4, r0, r4
    bl fn_80067D14
    b lbl_800A8540
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0x8(r1)
    lis r4, lbl_80228F28@ha
    mr r6, r3
    lwz r3, 0xc(r1)
    lwz r5, 0x0(r5)
    addi r0, r4, lbl_80228F28@l
    lwz r3, 0x0(r3)
    mr r31, r6
    mulli r4, r5, 0x18
    add r4, r0, r4
    bl fn_80067A88
    b lbl_800A8540
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    li r7, 0x0
    lwz r0, 0x0(r3)
    lwz r4, 0x0(r4)
    extsh. r6, r0
    srwi r0, r0, 16
    lwz r5, 0x8(r1)
    extsh r0, r0
    lwz r4, 0x3c(r4)
    slwi r0, r0, 6
    lwz r5, 0x0(r5)
    add r8, r4, r0
    bge lbl_800A78D0
    lis r4, lbl_8022342C@ha
    addi r0, r4, lbl_8022342C@l
    mr r7, r0
    b lbl_800A7920
lbl_800A78D0:
    lwz r4, 0x28(r5)
    cmplwi r4, 0x0
    bne lbl_800A78E4
    li r6, -0x1
    b lbl_800A7904
lbl_800A78E4:
    lha r4, 0x0(r4)
    extsh. r0, r4
    bgt lbl_800A78F8
    li r6, -0x1
    b lbl_800A7904
lbl_800A78F8:
    cmpw r6, r4
    blt lbl_800A7904
    li r6, -0x1
lbl_800A7904:
    cmpwi r6, 0x0
    blt lbl_800A7920
    mulli r0, r6, 0xb4
    lwz r4, 0x3c(r5)
    add r4, r4, r0
    lwz r4, 0xa8(r4)
    addi r7, r4, 0x44
lbl_800A7920:
    lfd f3, lbl_802796E8(r2)
    li r0, 0x4
    lfs f1, 0x10(r3)
    lfs f0, 0xc(r3)
    fmul f5, f3, f1
    lfs f2, 0x8(r3)
    lfs f1, 0x4(r3)
    fmul f4, f3, f0
    lfs f0, lbl_80279700(r2)
    stw r0, 0x0(r8)
    fmul f2, f3, f2
    fmul f1, f3, f1
    frsp f5, f5
    frsp f4, f4
    frsp f2, f2
    fcmpu cr0, f0, f5
    frsp f1, f1
    bne lbl_800A7974
    lwz r0, 0x0(r8)
    ori r0, r0, 0x400
    stw r0, 0x0(r8)
lbl_800A7974:
    lfs f0, lbl_80279700(r2)
    fcmpu cr0, f0, f1
    bne lbl_800A799C
    fcmpu cr0, f0, f2
    bne lbl_800A799C
    fcmpu cr0, f0, f4
    bne lbl_800A799C
    lwz r0, 0x0(r8)
    ori r0, r0, 0x800
    stw r0, 0x0(r8)
lbl_800A799C:
    cmplwi r7, 0x0
    beq lbl_800A79A8
    stw r7, 0x4(r8)
lbl_800A79A8:
    stfs f1, 0x20(r8)
    cmplwi r7, 0x0
    stfs f2, 0x24(r8)
    stfs f4, 0x28(r8)
    stfs f5, 0x2c(r8)
    bne lbl_800A79CC
    lwz r0, 0x0(r8)
    ori r0, r0, 0x2
    stw r0, 0x0(r8)
lbl_800A79CC:
    lwz r0, 0x0(r8)
    addi r31, r3, 0x14
    ori r0, r0, 0x1
    stw r0, 0x0(r8)
    lwz r0, 0x0(r3)
    extsh r0, r0
    stw r0, 0x8(r8)
    b lbl_800A8540
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    li r7, 0x0
    lwz r0, 0x0(r3)
    lwz r4, 0x0(r4)
    extsh. r6, r0
    srwi r0, r0, 16
    lwz r5, 0x8(r1)
    extsh r0, r0
    lwz r4, 0x3c(r4)
    slwi r0, r0, 6
    lwz r5, 0x0(r5)
    add r8, r4, r0
    bge lbl_800A7A40
    lis r4, lbl_8022342C@ha
    addi r0, r4, lbl_8022342C@l
    mr r7, r0
    b lbl_800A7A90
lbl_800A7A40:
    lwz r4, 0x28(r5)
    cmplwi r4, 0x0
    bne lbl_800A7A54
    li r6, -0x1
    b lbl_800A7A74
lbl_800A7A54:
    lha r4, 0x0(r4)
    extsh. r0, r4
    bgt lbl_800A7A68
    li r6, -0x1
    b lbl_800A7A74
lbl_800A7A68:
    cmpw r6, r4
    blt lbl_800A7A74
    li r6, -0x1
lbl_800A7A74:
    cmpwi r6, 0x0
    blt lbl_800A7A90
    mulli r0, r6, 0xb4
    lwz r4, 0x3c(r5)
    add r4, r4, r0
    lwz r4, 0xa8(r4)
    addi r7, r4, 0x44
lbl_800A7A90:
    lfd f6, lbl_802796E8(r2)
    cmplwi r7, 0x0
    lfs f1, 0x20(r3)
    li r0, 0x8
    lfs f0, 0x1c(r3)
    lfs f5, 0x18(r3)
    fmul f8, f6, f1
    lfs f4, 0x14(r3)
    lfs f3, 0x10(r3)
    fmul f7, f6, f0
    lfs f2, 0xc(r3)
    lfs f1, 0x8(r3)
    lfs f0, 0x4(r3)
    fmul f5, f6, f5
    fmul f4, f6, f4
    stw r0, 0x0(r8)
    fmul f3, f6, f3
    fmul f2, f6, f2
    fmul f1, f6, f1
    fmul f0, f6, f0
    frsp f8, f8
    frsp f7, f7
    frsp f5, f5
    frsp f4, f4
    frsp f3, f3
    frsp f2, f2
    frsp f1, f1
    frsp f0, f0
    beq lbl_800A7B0C
    stw r7, 0x4(r8)
    stw r7, 0xc(r8)
lbl_800A7B0C:
    stfs f0, 0x20(r8)
    cmplwi r7, 0x0
    stfs f1, 0x24(r8)
    stfs f2, 0x28(r8)
    stfs f7, 0x2c(r8)
    stfs f3, 0x30(r8)
    stfs f4, 0x34(r8)
    stfs f5, 0x38(r8)
    stfs f8, 0x2c(r8)
    bne lbl_800A7B40
    lwz r0, 0x0(r8)
    ori r0, r0, 0x2
    stw r0, 0x0(r8)
lbl_800A7B40:
    lwz r0, 0x0(r8)
    addi r31, r3, 0x24
    ori r0, r0, 0x1
    stw r0, 0x0(r8)
    lwz r0, 0x0(r3)
    extsh r0, r0
    stw r0, 0x8(r8)
    b lbl_800A8540
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    li r7, 0x0
    lwz r0, 0x0(r3)
    lwz r4, 0x0(r4)
    extsh. r6, r0
    srwi r0, r0, 16
    lwz r5, 0x8(r1)
    extsh r0, r0
    lwz r4, 0x3c(r4)
    slwi r0, r0, 6
    lwz r5, 0x0(r5)
    add r8, r4, r0
    bge lbl_800A7BB4
    lis r4, lbl_8022342C@ha
    addi r0, r4, lbl_8022342C@l
    mr r7, r0
    b lbl_800A7C04
lbl_800A7BB4:
    lwz r4, 0x28(r5)
    cmplwi r4, 0x0
    bne lbl_800A7BC8
    li r6, -0x1
    b lbl_800A7BE8
lbl_800A7BC8:
    lha r4, 0x0(r4)
    extsh. r0, r4
    bgt lbl_800A7BDC
    li r6, -0x1
    b lbl_800A7BE8
lbl_800A7BDC:
    cmpw r6, r4
    blt lbl_800A7BE8
    li r6, -0x1
lbl_800A7BE8:
    cmpwi r6, 0x0
    blt lbl_800A7C04
    mulli r0, r6, 0xb4
    lwz r4, 0x3c(r5)
    add r4, r4, r0
    lwz r4, 0xa8(r4)
    addi r7, r4, 0x44
lbl_800A7C04:
    lfd f4, lbl_802796E8(r2)
    cmplwi r7, 0x0
    lfs f1, 0x18(r3)
    lfs f0, 0x14(r3)
    lfs f3, 0x10(r3)
    fmul f6, f4, f1
    lfs f2, 0xc(r3)
    lfs f1, 0x8(r3)
    fmul f5, f4, f0
    lfs f0, 0x4(r3)
    fmul f3, f4, f3
    lwz r0, 0x1c(r3)
    fmul f2, f4, f2
    ori r0, r0, 0x10
    fmul f1, f4, f1
    stw r0, 0x0(r8)
    fmul f0, f4, f0
    frsp f6, f6
    frsp f5, f5
    frsp f3, f3
    frsp f2, f2
    frsp f1, f1
    frsp f0, f0
    beq lbl_800A7C68
    stw r7, 0x4(r8)
lbl_800A7C68:
    stfs f0, 0x20(r8)
    cmplwi r7, 0x0
    stfs f1, 0x24(r8)
    stfs f2, 0x28(r8)
    stfs f3, 0x30(r8)
    stfs f5, 0x34(r8)
    stfs f6, 0x38(r8)
    bne lbl_800A7C94
    lwz r0, 0x0(r8)
    ori r0, r0, 0x2
    stw r0, 0x0(r8)
lbl_800A7C94:
    lwz r0, 0x0(r8)
    addi r31, r3, 0x20
    ori r0, r0, 0x1
    stw r0, 0x0(r8)
    lwz r0, 0x0(r3)
    extsh r0, r0
    stw r0, 0x8(r8)
    b lbl_800A8540
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    li r7, 0x0
    lwz r0, 0x0(r3)
    lwz r4, 0x0(r4)
    extsh. r6, r0
    srwi r0, r0, 16
    lwz r5, 0x8(r1)
    extsh r0, r0
    lwz r4, 0x3c(r4)
    slwi r0, r0, 6
    lwz r5, 0x0(r5)
    add r8, r4, r0
    bge lbl_800A7D08
    lis r4, lbl_8022342C@ha
    addi r0, r4, lbl_8022342C@l
    mr r7, r0
    b lbl_800A7D58
lbl_800A7D08:
    lwz r4, 0x28(r5)
    cmplwi r4, 0x0
    bne lbl_800A7D1C
    li r6, -0x1
    b lbl_800A7D3C
lbl_800A7D1C:
    lha r4, 0x0(r4)
    extsh. r0, r4
    bgt lbl_800A7D30
    li r6, -0x1
    b lbl_800A7D3C
lbl_800A7D30:
    cmpw r6, r4
    blt lbl_800A7D3C
    li r6, -0x1
lbl_800A7D3C:
    cmpwi r6, 0x0
    blt lbl_800A7D58
    mulli r0, r6, 0xb4
    lwz r4, 0x3c(r5)
    add r4, r4, r0
    lwz r4, 0xa8(r4)
    addi r7, r4, 0x44
lbl_800A7D58:
    lfd f4, lbl_802796E8(r2)
    cmplwi r7, 0x0
    lfs f1, 0x18(r3)
    lfs f0, 0x14(r3)
    lfs f3, 0x10(r3)
    fmul f6, f4, f1
    lfs f2, 0xc(r3)
    lfs f1, 0x8(r3)
    fmul f5, f4, f0
    lfs f0, 0x4(r3)
    fmul f3, f4, f3
    lwz r0, 0x1c(r3)
    fmul f2, f4, f2
    ori r0, r0, 0x20
    fmul f1, f4, f1
    stw r0, 0x0(r8)
    fmul f0, f4, f0
    frsp f6, f6
    frsp f5, f5
    frsp f3, f3
    frsp f2, f2
    frsp f1, f1
    frsp f0, f0
    beq lbl_800A7DBC
    stw r7, 0x4(r8)
lbl_800A7DBC:
    stfs f0, 0x20(r8)
    cmplwi r7, 0x0
    stfs f1, 0x24(r8)
    stfs f2, 0x28(r8)
    stfs f3, 0x30(r8)
    stfs f5, 0x34(r8)
    stfs f6, 0x38(r8)
    bne lbl_800A7DE8
    lwz r0, 0x0(r8)
    ori r0, r0, 0x2
    stw r0, 0x0(r8)
lbl_800A7DE8:
    lwz r0, 0x0(r8)
    addi r31, r3, 0x20
    ori r0, r0, 0x1
    stw r0, 0x0(r8)
    lwz r0, 0x0(r3)
    extsh r0, r0
    stw r0, 0x8(r8)
    b lbl_800A8540
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r5, 0xc(r1)
    mr r31, r3
    li r4, 0x1
    lwz r3, 0x0(r5)
    bl fn_80067C50
    b lbl_800A8540
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r5, 0xc(r1)
    mr r31, r3
    li r4, 0x0
    lwz r3, 0x0(r5)
    bl fn_80067C50
    b lbl_800A8540
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r3, 0x0(r5)
    lwz r0, 0x0(r4)
    lwz r5, 0x3c(r3)
    slwi r4, r0, 6
    lwzx r3, r5, r4
    rlwinm. r0, r3, 0, 26, 29
    beq lbl_800A8540
    clrrwi r0, r3, 1
    stwx r0, r5, r4
    b lbl_800A8540
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r3, 0x0(r5)
    lwz r0, 0x0(r4)
    lwz r4, 0x3c(r3)
    slwi r3, r0, 6
    lwzx r0, r4, r3
    ori r0, r0, 0x1
    stwx r0, r4, r3
    b lbl_800A8540
    lwz r29, 0x5c(r30)
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r0, 0x0(r29)
    lis r4, lbl_80228F28@ha
    lwz r5, 0x8(r1)
    mr r7, r3
    lwz r3, 0xc(r1)
    mulli r6, r0, 0x18
    addi r0, r4, lbl_80228F28@l
    lwz r4, 0x0(r5)
    lwz r3, 0x0(r3)
    mr r31, r7
    lwz r5, 0x4(r29)
    add r6, r0, r6
    bl fn_8006764C
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x8
    stw r0, 0x5c(r30)
    b lbl_800A8540
    lwz r29, 0x5c(r30)
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r0, 0x0(r29)
    lis r4, lbl_80228F28@ha
    lwz r5, 0x8(r1)
    mr r6, r3
    lwz r3, 0xc(r1)
    mulli r7, r0, 0x18
    addi r0, r4, lbl_80228F28@l
    lwz r4, 0x0(r5)
    lwz r3, 0x0(r3)
    mr r31, r6
    lwz r5, 0x8(r29)
    lwz r6, 0x4(r29)
    add r7, r0, r7
    bl fn_8006B5AC
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0xc
    stw r0, 0x5c(r30)
    b lbl_800A8540
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r5, 0xc(r1)
    lis r4, lbl_80228F28@ha
    mr r31, r3
    lwz r5, 0x0(r5)
    addi r0, r4, lbl_80228F28@l
    mulli r3, r5, 0x18
    add r3, r0, r3
    bl fn_800675D8
    stfs f1, 0x4c(r30)
    lfs f0, 0x4c(r30)
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
    stw r0, 0x54(r30)
    b lbl_800A8540
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r5, 0xc(r1)
    lis r4, lbl_80228F28@ha
    mr r31, r3
    lwz r5, 0x0(r5)
    addi r0, r4, lbl_80228F28@l
    mulli r3, r5, 0x18
    add r3, r0, r3
    bl fn_80067444
    stfs f1, 0x4c(r30)
    lfs f0, 0x4c(r30)
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
    stw r0, 0x54(r30)
    b lbl_800A8540
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0x8(r1)
    mr r6, r3
    lis r4, lbl_80228F28@ha
    lwz r3, 0xc(r1)
    lwz r5, 0x0(r5)
    addi r0, r4, lbl_80228F28@l
    mr r31, r6
    mulli r4, r5, 0x18
    add r4, r0, r4
    bl fn_8006733C
    stfs f1, 0x4c(r30)
    lfs f0, 0x4c(r30)
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
    stw r0, 0x54(r30)
    b lbl_800A8540
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0x8(r1)
    mr r6, r3
    lis r4, lbl_80228F28@ha
    lwz r3, 0xc(r1)
    lwz r5, 0x0(r5)
    addi r0, r4, lbl_80228F28@l
    mr r31, r6
    mulli r4, r5, 0x18
    add r4, r0, r4
    bl fn_80067218
    stfs f1, 0x4c(r30)
    lfs f0, 0x4c(r30)
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
    stw r0, 0x54(r30)
    b lbl_800A8540
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80067B98
    b lbl_800A8540
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lfd f3, lbl_802796E8(r2)
    li r0, 0x4
    lfs f0, 0x10(r3)
    lwz r5, 0xc(r1)
    fmul f5, f3, f0
    lfs f2, 0xc(r3)
    lfs f1, 0x8(r3)
    lfs f0, 0x4(r3)
    fmul f4, f3, f2
    lwz r4, 0x0(r3)
    fmul f2, f3, f1
    lwz r5, 0x0(r5)
    srwi r4, r4, 16
    lwz r6, 0x8(r1)
    fmul f1, f3, f0
    extsh r4, r4
    frsp f5, f5
    lfs f0, lbl_80279700(r2)
    lwz r5, 0x3c(r5)
    slwi r4, r4, 6
    lwz r6, 0x0(r6)
    frsp f4, f4
    add r4, r5, r4
    fcmpu cr0, f0, f5
    frsp f2, f2
    stw r0, 0x0(r4)
    frsp f1, f1
    bne lbl_800A817C
    lwz r0, 0x0(r4)
    ori r0, r0, 0x400
    stw r0, 0x0(r4)
lbl_800A817C:
    lfs f0, lbl_80279700(r2)
    fcmpu cr0, f0, f1
    bne lbl_800A81A4
    fcmpu cr0, f0, f2
    bne lbl_800A81A4
    fcmpu cr0, f0, f4
    bne lbl_800A81A4
    lwz r0, 0x0(r4)
    ori r0, r0, 0x800
    stw r0, 0x0(r4)
lbl_800A81A4:
    cmplwi r6, 0x0
    beq lbl_800A81B0
    stw r6, 0x4(r4)
lbl_800A81B0:
    stfs f1, 0x20(r4)
    cmplwi r6, 0x0
    stfs f2, 0x24(r4)
    stfs f4, 0x28(r4)
    stfs f5, 0x2c(r4)
    bne lbl_800A81D4
    lwz r0, 0x0(r4)
    ori r0, r0, 0x2
    stw r0, 0x0(r4)
lbl_800A81D4:
    lwz r0, 0x0(r4)
    addi r31, r3, 0x14
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r0, 0x0(r3)
    extsh r0, r0
    stw r0, 0x8(r4)
    b lbl_800A8540
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    li r0, 0x8
    lwz r4, 0x0(r3)
    lwz r6, 0x8(r1)
    lwz r5, 0x0(r5)
    srwi r4, r4, 16
    extsh r4, r4
    lwz r6, 0x0(r6)
    lfd f6, lbl_802796E8(r2)
    slwi r4, r4, 6
    lfs f1, 0x20(r3)
    cmplwi r6, 0x0
    lfs f0, 0x1c(r3)
    lfs f5, 0x18(r3)
    fmul f8, f6, f1
    lfs f4, 0x14(r3)
    lfs f3, 0x10(r3)
    fmul f7, f6, f0
    lfs f2, 0xc(r3)
    lfs f1, 0x8(r3)
    lfs f0, 0x4(r3)
    fmul f5, f6, f5
    lwz r5, 0x3c(r5)
    fmul f4, f6, f4
    add r4, r5, r4
    fmul f3, f6, f3
    stw r0, 0x0(r4)
    fmul f2, f6, f2
    fmul f1, f6, f1
    fmul f0, f6, f0
    frsp f8, f8
    frsp f7, f7
    frsp f5, f5
    frsp f4, f4
    frsp f3, f3
    frsp f2, f2
    frsp f1, f1
    frsp f0, f0
    beq lbl_800A82A8
    stw r6, 0x4(r4)
    stw r6, 0xc(r4)
lbl_800A82A8:
    stfs f0, 0x20(r4)
    cmplwi r6, 0x0
    stfs f1, 0x24(r4)
    stfs f2, 0x28(r4)
    stfs f7, 0x2c(r4)
    stfs f3, 0x30(r4)
    stfs f4, 0x34(r4)
    stfs f5, 0x38(r4)
    stfs f8, 0x2c(r4)
    bne lbl_800A82DC
    lwz r0, 0x0(r4)
    ori r0, r0, 0x2
    stw r0, 0x0(r4)
lbl_800A82DC:
    lwz r0, 0x0(r4)
    addi r31, r3, 0x24
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r0, 0x0(r3)
    extsh r0, r0
    stw r0, 0x8(r4)
    b lbl_800A8540
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    mr r30, r3
    lis r0, 0x4330
    lwz r3, 0x1c(r3)
    lwz r4, 0xc(r1)
    stw r3, 0x14(r1)
    lwz r3, 0x0(r30)
    stw r0, 0x10(r1)
    lfd f4, lbl_802796E8(r2)
    srwi r0, r3, 16
    lfs f0, 0x18(r30)
    extsh r0, r0
    lfs f2, 0x14(r30)
    slwi r0, r0, 6
    lfs f3, 0x10(r30)
    fmul f26, f4, f0
    lfs f1, 0xc(r30)
    lfs f0, 0x8(r30)
    fmul f27, f4, f2
    lfs f2, 0x4(r30)
    fmul f28, f4, f3
    lwz r3, 0x0(r4)
    fmul f29, f4, f1
    lwz r4, 0x8(r1)
    lwz r3, 0x3c(r3)
    fmul f30, f4, f0
    lfd f1, lbl_80279708(r2)
    add r28, r3, r0
    lfd f0, 0x10(r1)
    fmul f31, f4, f2
    lwz r29, 0x0(r4)
    fsubs f0, f0, f1
    frsp f26, f26
    frsp f27, f27
    fmul f1, f4, f0
    frsp f28, f28
    frsp f29, f29
    frsp f30, f30
    frsp f31, f31
    bl __cvt_fp2unsigned
    ori r0, r3, 0x10
    cmplwi r29, 0x0
    stw r0, 0x0(r28)
    beq lbl_800A83BC
    stw r29, 0x4(r28)
lbl_800A83BC:
    stfs f31, 0x20(r28)
    cmplwi r29, 0x0
    stfs f30, 0x24(r28)
    stfs f29, 0x28(r28)
    stfs f28, 0x30(r28)
    stfs f27, 0x34(r28)
    stfs f26, 0x38(r28)
    bne lbl_800A83E8
    lwz r0, 0x0(r28)
    ori r0, r0, 0x2
    stw r0, 0x0(r28)
lbl_800A83E8:
    lwz r0, 0x0(r28)
    addi r31, r30, 0x20
    ori r0, r0, 0x1
    stw r0, 0x0(r28)
    lwz r0, 0x0(r30)
    extsh r0, r0
    stw r0, 0x8(r28)
    b lbl_800A8540
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    mr r30, r3
    lis r0, 0x4330
    lwz r3, 0x1c(r3)
    lwz r4, 0xc(r1)
    stw r3, 0x14(r1)
    lwz r3, 0x0(r30)
    stw r0, 0x10(r1)
    lfd f4, lbl_802796E8(r2)
    srwi r0, r3, 16
    lfs f0, 0x18(r30)
    extsh r0, r0
    lfs f2, 0x14(r30)
    slwi r0, r0, 6
    lfs f3, 0x10(r30)
    fmul f31, f4, f0
    lfs f1, 0xc(r30)
    lfs f0, 0x8(r30)
    fmul f30, f4, f2
    lfs f2, 0x4(r30)
    fmul f29, f4, f3
    lwz r3, 0x0(r4)
    fmul f28, f4, f1
    lwz r4, 0x8(r1)
    lwz r3, 0x3c(r3)
    fmul f27, f4, f0
    lfd f1, lbl_80279708(r2)
    add r29, r3, r0
    lfd f0, 0x10(r1)
    fmul f26, f4, f2
    lwz r28, 0x0(r4)
    fsubs f0, f0, f1
    frsp f31, f31
    frsp f30, f30
    fmul f1, f4, f0
    frsp f29, f29
    frsp f28, f28
    frsp f27, f27
    frsp f26, f26
    bl __cvt_fp2unsigned
    ori r0, r3, 0x20
    cmplwi r28, 0x0
    stw r0, 0x0(r29)
    beq lbl_800A84C8
    stw r28, 0x4(r29)
lbl_800A84C8:
    stfs f26, 0x20(r29)
    cmplwi r28, 0x0
    stfs f27, 0x24(r29)
    stfs f28, 0x28(r29)
    stfs f29, 0x30(r29)
    stfs f30, 0x34(r29)
    stfs f31, 0x38(r29)
    bne lbl_800A84F4
    lwz r0, 0x0(r29)
    ori r0, r0, 0x2
    stw r0, 0x0(r29)
lbl_800A84F4:
    lwz r0, 0x0(r29)
    addi r31, r30, 0x20
    ori r0, r0, 0x1
    stw r0, 0x0(r29)
    lwz r0, 0x0(r30)
    extsh r0, r0
    stw r0, 0x8(r29)
    b lbl_800A8540
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    addi r31, r3, 0x8
    b lbl_800A8540
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    addi r31, r3, 0x8
lbl_800A8540:
    mr r3, r31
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
    psq_l f26, 0x38(r1), 0, 0
    lfd f26, 0x30(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    lwz r0, 0x94(r1)
    lwz r28, 0x20(r1)
    mtlr r0
    addi r1, r1, 0x90
    blr
}

asm seqw* seq_opcode_group_13(_SEQ_T* seq, SREG_T* r, seqw* pc) {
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
    cmplwi r0, 0x17
    bgt lbl_800A8E4C
    lis r5, jumptable_8020E37C@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020E37C@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    mr r31, r3
    lwz r3, 0xc(r1)
    lwz r4, 0x0(r31)
    lwz r6, 0x8(r1)
    srwi r0, r4, 16
    lwz r3, 0x0(r3)
    extsh r5, r4
    lwz r6, 0x0(r6)
    extsh r4, r0
    bl fn_8006EBCC
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    stw r3, 0x54(r30)
    b lbl_800A8E4C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    beq lbl_800A8E4C
    bl fn_8006EB98
    b lbl_800A8E4C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r0, 0x0(r4)
    ori r4, r0, 0x2
    bl LoadObj
    lwz r0, 0x30(r3)
    lwz r3, 0xc(r1)
    stw r0, 0x0(r3)
lbl_800A8678:
    lwz r3, 0x0(r31)
    clrrwi. r0, r3, 24
    beq lbl_800A86A4
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_800A86A4
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_800A86A4
    clrlwi. r0, r3, 24
    beq lbl_800A86A4
    addi r31, r31, 0x4
    b lbl_800A8678
lbl_800A86A4:
    addi r31, r31, 0x4
    b lbl_800A8E4C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x5c(r30)
    mr r31, r3
    lwz r5, 0x8(r1)
    lwz r0, 0x0(r4)
    lwz r3, 0x0(r5)
    ori r4, r0, 0x2
    bl LoadObj
    lwz r0, 0x30(r3)
    lwz r3, 0xc(r1)
    stw r0, 0x0(r3)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800A8E4C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl handle_mot_flags
    b lbl_800A8E4C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r3, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r3)
    lfs f1, 0x0(r31)
    bl fn_8006EA3C
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    stw r3, 0x54(r30)
    b lbl_800A8E4C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_800A8E4C
    li r31, 0x0
    b lbl_800A8E4C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl animation_parse
    b lbl_800A8E4C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_8006C698
    b lbl_800A8E4C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0x0(r3)
    mr r30, r3
    lwz r0, 0x4(r3)
    lwz r4, 0x8(r1)
    srwi r3, r5, 16
    extsh r6, r5
    lwz r7, 0xc(r1)
    extsh r5, r3
    srwi r0, r0, 16
    lwz r3, 0x0(r7)
    extsh r7, r0
    lwz r4, 0x0(r4)
    bl fn_8006E480
    addi r31, r30, 0x8
    b lbl_800A8E4C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_8006E3F8
    stw r3, 0x54(r30)
    b lbl_800A8E4C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r5, 0x0(r5)
    lwz r4, 0x0(r4)
    lwz r3, 0x3c(r5)
    lwz r3, 0x28(r3)
    cmplwi r3, 0x0
    bne lbl_800A8874
    li r0, -0x1
    b lbl_800A889C
lbl_800A8874:
    lha r3, 0x0(r3)
    extsh. r0, r3
    bgt lbl_800A8888
    li r0, -0x1
    b lbl_800A889C
lbl_800A8888:
    cmpw r4, r3
    blt lbl_800A8898
    li r0, -0x1
    b lbl_800A889C
lbl_800A8898:
    mr r0, r4
lbl_800A889C:
    cmpwi r0, 0x0
    blt lbl_800A88BC
    mulli r0, r0, 0xb4
    lwz r3, 0x8(r5)
    add r0, r3, r0
    stw r0, 0x4c(r30)
    stw r0, 0x54(r30)
    b lbl_800A8E4C
lbl_800A88BC:
    li r0, 0x0
    stw r0, 0x4c(r30)
    stw r0, 0x54(r30)
    b lbl_800A8E4C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0x8(r1)
    lis r4, 0x4330
    stw r4, 0x10(r1)
    mr r31, r3
    lwz r0, 0x0(r5)
    lwz r6, 0xc(r1)
    stw r0, 0x14(r1)
    lwz r3, 0x0(r6)
    lfd f2, lbl_80279708(r2)
    lfd f1, 0x10(r1)
    lwz r0, 0x0(r3)
    fsubs f1, f1, f2
    lfs f0, lbl_80279710(r2)
    rlwinm. r0, r0, 0, 30, 30
    fdivs f3, f1, f0
    bne lbl_800A8E4C
    lfs f2, 0x10(r3)
    lfs f0, lbl_80279700(r2)
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_800A8950
    lfs f1, 0xc(r3)
    lfs f0, lbl_80279714(r2)
    fadds f1, f1, f2
    fsubs f0, f3, f0
    fcmpo cr0, f1, f0
    bge lbl_800A8E4C
    li r31, 0x0
    b lbl_800A8E4C
lbl_800A8950:
    lfs f1, 0xc(r3)
    lfs f0, lbl_80279714(r2)
    fadds f1, f1, f2
    fadds f0, f0, f3
    fcmpo cr0, f1, f0
    ble lbl_800A8E4C
    li r31, 0x0
    b lbl_800A8E4C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0x8(r1)
    lis r0, 0x4330
    stw r0, 0x10(r1)
    mr r31, r3
    lwz r5, 0x0(r5)
    lwz r4, 0xc(r1)
    stw r5, 0x14(r1)
    lfd f2, lbl_80279708(r2)
    lfd f1, 0x10(r1)
    lfs f0, lbl_80279710(r2)
    fsubs f1, f1, f2
    lwz r3, 0x0(r4)
    fdivs f0, f1, f0
    stfs f0, 0x14(r3)
    b lbl_800A8E4C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r3, 0xc(r1)
    lwz r5, 0x5c(r30)
    lwz r3, 0x0(r3)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    lfs f1, 0x0(r31)
    bl fn_8006E8D8
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    stw r3, 0x54(r30)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800A8E4C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_8006EA0C
    stw r3, 0x54(r30)
    b lbl_800A8E4C
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r5, 0xc(r1)
    mr r31, r3
    li r4, 0x2
    lwz r3, 0x0(r5)
    bl fn_800704A4
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800A8E4C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r0, 0x0(r5)
    lwz r4, 0x0(r4)
    ori r3, r0, 0x2
    bl DeleteAllObj
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800A8E4C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r5, 0x0(r5)
    lwz r3, 0x0(r4)
    lwz r0, 0x0(r5)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800A8ACC
    lwz r4, 0x28(r5)
    b lbl_800A8AD0
lbl_800A8ACC:
    lwz r4, 0x24(r5)
lbl_800A8AD0:
    lha r0, 0x0(r4)
    cmpw r3, r0
    bge lbl_800A8AEC
    slwi r0, r3, 1
    add r3, r4, r0
    lha r4, 0x2(r3)
    b lbl_800A8AF0
lbl_800A8AEC:
    mr r4, r3
lbl_800A8AF0:
    lwz r3, 0x3c(r5)
    lwz r3, 0x28(r3)
    cmplwi r3, 0x0
    bne lbl_800A8B08
    li r0, -0x1
    b lbl_800A8B30
lbl_800A8B08:
    lha r3, 0x0(r3)
    extsh. r0, r3
    bgt lbl_800A8B1C
    li r0, -0x1
    b lbl_800A8B30
lbl_800A8B1C:
    cmpw r4, r3
    blt lbl_800A8B2C
    li r0, -0x1
    b lbl_800A8B30
lbl_800A8B2C:
    mr r0, r4
lbl_800A8B30:
    cmpwi r0, 0x0
    blt lbl_800A8B50
    mulli r0, r0, 0xb4
    lwz r3, 0x8(r5)
    add r0, r3, r0
    stw r0, 0x4c(r30)
    stw r0, 0x54(r30)
    b lbl_800A8E4C
lbl_800A8B50:
    li r0, 0x0
    stw r0, 0x4c(r30)
    stw r0, 0x54(r30)
    b lbl_800A8E4C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r5, 0x0(r5)
    lwz r3, 0x0(r4)
    lwz r0, 0x0(r5)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800A8B98
    lwz r4, 0x28(r5)
    b lbl_800A8B9C
lbl_800A8B98:
    lwz r4, 0x24(r5)
lbl_800A8B9C:
    lha r0, 0x0(r4)
    cmpw r3, r0
    bge lbl_800A8BB8
    slwi r0, r3, 1
    add r3, r4, r0
    lha r4, 0x2(r3)
    b lbl_800A8BBC
lbl_800A8BB8:
    mr r4, r3
lbl_800A8BBC:
    lwz r3, 0x3c(r5)
    lwz r3, 0x28(r3)
    cmplwi r3, 0x0
    bne lbl_800A8BD4
    li r0, -0x1
    b lbl_800A8BFC
lbl_800A8BD4:
    lha r3, 0x0(r3)
    extsh. r0, r3
    bgt lbl_800A8BE8
    li r0, -0x1
    b lbl_800A8BFC
lbl_800A8BE8:
    cmpw r4, r3
    blt lbl_800A8BF8
    li r0, -0x1
    b lbl_800A8BFC
lbl_800A8BF8:
    mr r0, r4
lbl_800A8BFC:
    cmpwi r0, 0x0
    blt lbl_800A8C24
    mulli r0, r0, 0xb4
    lwz r3, 0x8(r5)
    add r3, r3, r0
    lwz r3, 0xa8(r3)
    addi r0, r3, 0x44
    stw r0, 0x4c(r30)
    stw r0, 0x54(r30)
    b lbl_800A8E4C
lbl_800A8C24:
    li r0, 0x0
    stw r0, 0x4c(r30)
    stw r0, 0x54(r30)
    b lbl_800A8E4C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r5, 0x0(r5)
    lwz r3, 0x0(r4)
    lwz r0, 0x0(r5)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800A8C6C
    lwz r4, 0x28(r5)
    b lbl_800A8C70
lbl_800A8C6C:
    lwz r4, 0x24(r5)
lbl_800A8C70:
    lha r0, 0x0(r4)
    cmpw r3, r0
    bge lbl_800A8C8C
    slwi r0, r3, 1
    add r3, r4, r0
    lha r4, 0x2(r3)
    b lbl_800A8C90
lbl_800A8C8C:
    mr r4, r3
lbl_800A8C90:
    lwz r3, 0x3c(r5)
    lwz r3, 0x28(r3)
    cmplwi r3, 0x0
    bne lbl_800A8CA8
    li r0, -0x1
    b lbl_800A8CD0
lbl_800A8CA8:
    lha r3, 0x0(r3)
    extsh. r0, r3
    bgt lbl_800A8CBC
    li r0, -0x1
    b lbl_800A8CD0
lbl_800A8CBC:
    cmpw r4, r3
    blt lbl_800A8CCC
    li r0, -0x1
    b lbl_800A8CD0
lbl_800A8CCC:
    mr r0, r4
lbl_800A8CD0:
    cmpwi r0, 0x0
    blt lbl_800A8CF4
    mulli r0, r0, 0xb4
    lwz r3, 0x8(r5)
    add r3, r3, r0
    lwz r0, 0xa8(r3)
    stw r0, 0x4c(r30)
    stw r0, 0x54(r30)
    b lbl_800A8E4C
lbl_800A8CF4:
    li r0, 0x0
    stw r0, 0x4c(r30)
    stw r0, 0x54(r30)
    b lbl_800A8E4C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r5, 0x0(r5)
    lwz r3, 0x0(r4)
    lwz r0, 0x0(r5)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800A8D3C
    lwz r4, 0x28(r5)
    b lbl_800A8D40
lbl_800A8D3C:
    lwz r4, 0x24(r5)
lbl_800A8D40:
    lha r0, 0x0(r4)
    cmpw r3, r0
    bge lbl_800A8D5C
    slwi r0, r3, 1
    add r3, r4, r0
    lha r4, 0x2(r3)
    b lbl_800A8D60
lbl_800A8D5C:
    mr r4, r3
lbl_800A8D60:
    lwz r3, 0x3c(r5)
    lwz r3, 0x28(r3)
    cmplwi r3, 0x0
    bne lbl_800A8D78
    li r0, -0x1
    b lbl_800A8DA0
lbl_800A8D78:
    lha r3, 0x0(r3)
    extsh. r0, r3
    bgt lbl_800A8D8C
    li r0, -0x1
    b lbl_800A8DA0
lbl_800A8D8C:
    cmpw r4, r3
    blt lbl_800A8D9C
    li r0, -0x1
    b lbl_800A8DA0
lbl_800A8D9C:
    mr r0, r4
lbl_800A8DA0:
    cmpwi r0, 0x0
    blt lbl_800A8DC4
    mulli r0, r0, 0xb4
    lwz r3, 0x8(r5)
    add r3, r3, r0
    lwz r0, 0xb0(r3)
    stw r0, 0x4c(r30)
    stw r0, 0x54(r30)
    b lbl_800A8E4C
lbl_800A8DC4:
    li r0, 0x0
    stw r0, 0x4c(r30)
    stw r0, 0x54(r30)
    b lbl_800A8E4C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_8006EB0C
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800A8E4C
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r6, 0xc(r1)
    lwz r5, 0x5c(r30)
    lwz r3, 0x0(r6)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    bl fn_8006E994
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
lbl_800A8E4C:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm seqw* seq_opcode_group_12(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stmw r26, 0x38(r1)
    lwz r29, 0x0(r5)
    mr r30, r5
    mr r31, r4
    extrwi r0, r29, 8, 8
    cmplwi r0, 0x25
    bgt lbl_800A99D0
    lis r5, jumptable_8020E3DC@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020E3DC@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r0, 0x0(r4)
    lwz r4, 0x0(r5)
    ori r5, r0, 0x1
    bl fn_8006C0E8
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
lbl_800A8EE4:
    lwz r3, 0x0(r30)
    clrrwi. r0, r3, 24
    beq lbl_800A8F10
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_800A8F10
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_800A8F10
    clrlwi. r0, r3, 24
    beq lbl_800A8F10
    addi r30, r30, 0x4
    b lbl_800A8EE4
lbl_800A8F10:
    addi r30, r30, 0x4
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x5c(r31)
    mr r30, r3
    lwz r6, 0xc(r1)
    lwz r5, 0x8(r1)
    lwz r0, 0x0(r4)
    lwz r4, 0x0(r5)
    lwz r3, 0x0(r6)
    ori r5, r0, 0x1
    bl fn_8006C0E8
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    lwz r3, 0x5c(r31)
    addi r0, r3, 0x4
    stw r0, 0x5c(r31)
    b lbl_800A99D0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r3, 0x0(r4)
    lwz r3, 0x20(r3)
    bl DeleteObj
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r30, r3
    lwz r4, 0x8(r1)
    lwz r0, 0x0(r5)
    lwz r4, 0x0(r4)
    ori r3, r0, 0x1
    bl DeleteAllObj
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800A99D0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    beq lbl_800A99D0
    bl fn_8006BFC4
    b lbl_800A99D0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    srwi r0, r29, 8
    mr r30, r3
    extsb r0, r0
    cmpwi r0, 0x1
    beq lbl_800A903C
    bge lbl_800A9020
    cmpwi r0, 0x0
    bge lbl_800A902C
    b lbl_800A99D0
lbl_800A9020:
    cmpwi r0, 0x3
    bge lbl_800A99D0
    b lbl_800A9050
lbl_800A902C:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_80065CA4
    b lbl_800A99D0
lbl_800A903C:
    lwz r3, 0xc(r1)
    li r4, 0x0
    lwz r3, 0x0(r3)
    bl movement_calculate
    b lbl_800A99D0
lbl_800A9050:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_800651D8
    b lbl_800A99D0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    mr r30, r3
    b lbl_800A99D0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    mr r30, r3
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    mr r30, r3
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r30)
    lwz r4, 0x8(r1)
    srwi r0, r0, 16
    lwz r3, 0x0(r3)
    lwz r4, 0x0(r4)
    extsh r5, r0
    bl fn_800652F8
    addi r30, r30, 0x4
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r30, r3
    lwz r4, 0x8(r1)
    lwz r3, 0x0(r5)
    bl fn_800655C4
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_8006593C
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r30, r3
    lwz r4, 0x8(r1)
    lwz r3, 0x0(r5)
    bl movement_set_chr
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r3, 0x0(r4)
    bl fn_800654B4
    lwz r4, 0x8(r1)
    stw r3, 0x0(r4)
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r30, r3
    lwz r4, 0x8(r1)
    lwz r3, 0x0(r5)
    bl fn_80065500
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl correct_forward_movement_towards_opponent
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r30, r3
    lwz r4, 0x8(r1)
    lwz r5, 0x0(r5)
    lwz r3, 0x0(r4)
    lwz r4, 0x28(r5)
    cmplwi r4, 0x0
    bne lbl_800A91F8
    li r3, -0x1
    b lbl_800A9218
lbl_800A91F8:
    lha r4, 0x0(r4)
    extsh. r0, r4
    bgt lbl_800A920C
    li r3, -0x1
    b lbl_800A9218
lbl_800A920C:
    cmpw r3, r4
    blt lbl_800A9218
    li r3, -0x1
lbl_800A9218:
    cmpwi r3, 0x0
    blt lbl_800A9238
    mulli r0, r3, 0xb4
    lwz r3, 0x3c(r5)
    add r0, r3, r0
    stw r0, 0x4c(r31)
    stw r0, 0x54(r31)
    b lbl_800A99D0
lbl_800A9238:
    li r0, 0x0
    stw r0, 0x4c(r31)
    stw r0, 0x54(r31)
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r30, r3
    lwz r4, 0x8(r1)
    lwz r5, 0x0(r5)
    lwz r3, 0x0(r4)
    lwz r4, 0x28(r5)
    cmplwi r4, 0x0
    bne lbl_800A9280
    li r3, -0x1
    b lbl_800A92A0
lbl_800A9280:
    lha r4, 0x0(r4)
    extsh. r0, r4
    bgt lbl_800A9294
    li r3, -0x1
    b lbl_800A92A0
lbl_800A9294:
    cmpw r3, r4
    blt lbl_800A92A0
    li r3, -0x1
lbl_800A92A0:
    cmpwi r3, 0x0
    blt lbl_800A92C8
    mulli r0, r3, 0xb4
    lwz r3, 0x3c(r5)
    add r3, r3, r0
    lwz r3, 0xa8(r3)
    addi r0, r3, 0x44
    stw r0, 0x4c(r31)
    stw r0, 0x54(r31)
    b lbl_800A99D0
lbl_800A92C8:
    li r0, 0x0
    stw r0, 0x4c(r31)
    stw r0, 0x54(r31)
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r30, r3
    lwz r4, 0x8(r1)
    lwz r5, 0x0(r5)
    lwz r3, 0x0(r4)
    lwz r4, 0x28(r5)
    cmplwi r4, 0x0
    bne lbl_800A9310
    li r3, -0x1
    b lbl_800A9330
lbl_800A9310:
    lha r4, 0x0(r4)
    extsh. r0, r4
    bgt lbl_800A9324
    li r3, -0x1
    b lbl_800A9330
lbl_800A9324:
    cmpw r3, r4
    blt lbl_800A9330
    li r3, -0x1
lbl_800A9330:
    cmpwi r3, 0x0
    blt lbl_800A9354
    mulli r0, r3, 0xb4
    lwz r3, 0x3c(r5)
    add r3, r3, r0
    lwz r0, 0xa8(r3)
    stw r0, 0x4c(r31)
    stw r0, 0x54(r31)
    b lbl_800A99D0
lbl_800A9354:
    li r0, 0x0
    stw r0, 0x4c(r31)
    stw r0, 0x54(r31)
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r30, r3
    lwz r4, 0x8(r1)
    lwz r5, 0x0(r5)
    lwz r3, 0x0(r4)
    lwz r4, 0x28(r5)
    cmplwi r4, 0x0
    bne lbl_800A939C
    li r3, -0x1
    b lbl_800A93BC
lbl_800A939C:
    lha r4, 0x0(r4)
    extsh. r0, r4
    bgt lbl_800A93B0
    li r3, -0x1
    b lbl_800A93BC
lbl_800A93B0:
    cmpw r3, r4
    blt lbl_800A93BC
    li r3, -0x1
lbl_800A93BC:
    cmpwi r3, 0x0
    blt lbl_800A93E0
    mulli r0, r3, 0xb4
    lwz r3, 0x3c(r5)
    add r3, r3, r0
    lwz r0, 0xb0(r3)
    stw r0, 0x4c(r31)
    stw r0, 0x54(r31)
    b lbl_800A99D0
lbl_800A93E0:
    li r0, 0x0
    stw r0, 0x4c(r31)
    stw r0, 0x54(r31)
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r30, r3
    lwz r4, 0x8(r1)
    lwz r3, 0x0(r5)
    lwz r4, 0x0(r4)
    lwz r3, 0x34(r3)
    bl HSD_JObjSetFlagsAll
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r30, r3
    lwz r4, 0x8(r1)
    lwz r3, 0x0(r5)
    lwz r4, 0x0(r4)
    lwz r3, 0x34(r3)
    bl HSD_JObjClearFlagsAll
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r6, 0xc(r1)
    lwz r5, 0x5c(r31)
    lwz r3, 0x0(r6)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    bl fn_8006BD94
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    lwz r3, 0x5c(r31)
    addi r0, r3, 0x4
    stw r0, 0x5c(r31)
    b lbl_800A99D0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r3, 0x0(r4)
    lwz r3, 0x20(r3)
    lwz r3, 0x28(r3)
    bl fn_80088390
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80067034
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_8006428C
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80064BD8
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_80065FD0
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r6, 0xc(r1)
    lwz r5, 0x5c(r31)
    lwz r3, 0x0(r6)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    bl fn_8006BF00
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    lwz r3, 0x5c(r31)
    addi r0, r3, 0x4
    stw r0, 0x5c(r31)
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_8006BE8C
    stw r3, 0x4c(r31)
    stw r3, 0x54(r31)
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r0, 0x0(r4)
    cmplwi r0, 0x0
    beq lbl_800A9638
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_800A0434
    b lbl_800A99D0
lbl_800A9638:
    lwz r3, 0xc(r1)
    lwz r3, 0x0(r3)
    bl fn_800A0498
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r30, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_800A0504
    b lbl_800A99D0
    lwz r3, 0x4(r30)
    lwz r4, 0x8(r30)
    lwz r5, 0xc(r30)
    bl fn_800651C4
    addi r30, r30, 0x10
    b lbl_800A99D0
    bl fn_800A0410
    addi r30, r30, 0x4
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    mr r30, r3
    lwz r3, 0x0(r3)
    lwz r4, 0x8(r1)
    lis r0, 0x4330
    lwz r5, 0xc(r1)
    stw r3, 0x24(r1)
    lwz r4, 0x0(r4)
    stw r0, 0x20(r1)
    lwz r3, 0x0(r5)
    mulli r0, r4, 0xb4
    lfd f1, lbl_80279708(r2)
    lfd f0, 0x20(r1)
    lwz r4, 0x3c(r3)
    fsubs f1, f0, f1
    add r4, r4, r0
    bl fn_800A0370
    addi r30, r30, 0x4
    b lbl_800A99D0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r29, 0x0(r4)
    cmplwi r29, 0x0
    beq lbl_800A99D0
    mr r3, r29
    li r4, 0x0
    bl fn_8009FF68
    lwz r3, 0x124(r29)
    cmplwi r3, 0x0
    beq lbl_800A99D0
    li r4, 0x0
    bl fn_8009FF68
    b lbl_800A99D0
    mr r7, r30
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r30, r3
    lwz r3, 0x8(r1)
    lwz r4, 0x0(r4)
    lwz r29, 0x0(r3)
    lwz r3, 0x28(r4)
    cmplwi r3, 0x0
    bne lbl_800A976C
    li r29, -0x1
    b lbl_800A978C
lbl_800A976C:
    lha r3, 0x0(r3)
    extsh. r0, r3
    bgt lbl_800A9780
    li r29, -0x1
    b lbl_800A978C
lbl_800A9780:
    cmpw r29, r3
    blt lbl_800A978C
    li r29, -0x1
lbl_800A978C:
    cmpwi r29, 0x0
    blt lbl_800A97B8
    mulli r0, r29, 0xb4
    lwz r3, 0x3c(r4)
    lwz r4, 0x0(r30)
    add r3, r3, r0
    lwz r3, 0xa8(r3)
    bl HSD_JObjSetFlagsAll
    stw r29, 0x4c(r31)
    stw r29, 0x54(r31)
    b lbl_800A97C4
lbl_800A97B8:
    li r0, 0x0
    stw r0, 0x4c(r31)
    stw r0, 0x54(r31)
lbl_800A97C4:
    addi r30, r30, 0x4
    b lbl_800A99D0
    lfs f0, lbl_80279700(r2)
    mr r6, r30
    addi r5, r1, 0xc
    stfs f0, 0x10(r1)
    stfs f0, 0x14(r1)
    stfs f0, 0x18(r1)
    bl SEQ_RegCMD1
    mr r30, r3
    lis r0, 0x4330
    lwz r29, 0x0(r3)
    li r3, 0x0
    stw r0, 0x20(r1)
    srwi r0, r29, 16
    lfd f2, lbl_80279720(r2)
    extsh r0, r0
    lfs f0, lbl_8027971C(r2)
    xoris r0, r0, 0x8000
    lfs f3, lbl_80279718(r2)
    stw r0, 0x24(r1)
    lfd f4, lbl_802796E8(r2)
    lfd f1, 0x20(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    fmuls f0, f3, f0
    fmul f31, f4, f0
    frsp f31, f31
    bl fn_80062050
    lfs f0, 0xc(r3)
    li r3, 0x0
    fadds f0, f31, f0
    stfs f0, 0x10(r1)
    bl fn_80062090
    stfs f1, 0x14(r1)
    li r3, 0x0
    bl fn_80062050
    extsh r4, r29
    lis r0, 0x4330
    xoris r5, r4, 0x8000
    stw r0, 0x28(r1)
    lfd f2, lbl_80279720(r2)
    addi r4, r1, 0x10
    stw r5, 0x2c(r1)
    lfs f0, lbl_8027971C(r2)
    lfd f1, 0x28(r1)
    lfs f3, lbl_80279718(r2)
    fsubs f1, f1, f2
    lfd f2, lbl_802796E8(r2)
    lfs f4, 0x2c(r3)
    lwz r3, 0xc(r1)
    fmuls f0, f1, f0
    fmuls f0, f3, f0
    fmul f0, f2, f0
    frsp f0, f0
    fadds f0, f0, f4
    stfs f0, 0x18(r1)
    lwz r3, 0x0(r3)
    bl fn_800655C4
    addi r30, r30, 0x4
    b lbl_800A99D0
    mr r6, r30
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    mr r31, r3
    lwz r3, 0xc(r1)
    lwz r6, 0x4(r31)
    lwz r4, 0x8(r31)
    lwz r0, 0xc(r31)
    neg r5, r6
    lwz r7, 0x0(r3)
    neg r3, r4
    or r5, r5, r6
    cmpwi r0, 0x3
    or r3, r3, r4
    lwz r4, 0x30(r7)
    lfs f31, 0x0(r31)
    srwi r29, r5, 31
    srwi r30, r3, 31
    beq lbl_800A9924
    bge lbl_800A9918
    cmpwi r0, 0x1
    beq lbl_800A9924
    bge lbl_800A992C
    b lbl_800A9924
lbl_800A9918:
    cmpwi r0, 0x5
    bge lbl_800A9924
    b lbl_800A9934
lbl_800A9924:
    li r26, 0x0
    b lbl_800A9938
lbl_800A992C:
    li r26, 0x1
    b lbl_800A9938
lbl_800A9934:
    li r26, 0x2
lbl_800A9938:
    lwz r28, 0x28(r4)
    b lbl_800A99C4
lbl_800A9940:
    mr r3, r28
    bl HSD_JObjGetDObj
    mr r27, r3
    b lbl_800A99B8
lbl_800A9950:
    cmplwi r27, 0x0
    beq lbl_800A9960
    lwz r3, 0x8(r27)
    b lbl_800A9964
lbl_800A9960:
    li r3, 0x0
lbl_800A9964:
    bl HSD_MObjGetTObj
    li r0, 0x1
    b lbl_800A99AC
lbl_800A9970:
    lwz r4, 0x60(r3)
    cmplwi r4, 0x0
    beq lbl_800A9998
    stfs f31, 0x4(r4)
    lwz r4, 0x60(r3)
    stb r29, 0x8(r4)
    lwz r4, 0x60(r3)
    stb r30, 0x9(r4)
    lwz r4, 0x60(r3)
    stw r26, 0xc(r4)
lbl_800A9998:
    lwz r4, 0x58(r3)
    cmplwi r4, 0x0
    beq lbl_800A99A8
    stw r0, 0xc(r4)
lbl_800A99A8:
    lwz r3, 0x8(r3)
lbl_800A99AC:
    cmplwi r3, 0x0
    bne lbl_800A9970
    lwz r27, 0x4(r27)
lbl_800A99B8:
    cmplwi r27, 0x0
    bne lbl_800A9950
    lwz r28, 0x8(r28)
lbl_800A99C4:
    cmplwi r28, 0x0
    bne lbl_800A9940
    addi r30, r31, 0x10
lbl_800A99D0:
    mr r3, r30
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    lmw r26, 0x38(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm seqw* SEQ_CmdOBJ__FP6_SEQ_TP6SREG_TPUi(_SEQ_T* seq, SREG_T* r, seqw* pc) {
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
    cmplwi r0, 0x7
    bgt lbl_800A9C00
    lis r5, jumptable_8020E474@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020E474@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r4, 0x0(r4)
    bl LoadObj
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
lbl_800A9A58:
    lwz r3, 0x0(r31)
    clrrwi. r0, r3, 24
    beq lbl_800A9A84
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_800A9A84
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_800A9A84
    clrlwi. r0, r3, 24
    beq lbl_800A9A84
    addi r31, r31, 0x4
    b lbl_800A9A58
lbl_800A9A84:
    addi r31, r31, 0x4
    b lbl_800A9C00
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl LoadObj
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800A9C00
    li r3, 0xff
    lis r4, 0x1
    bl DeleteAllObj
    addi r31, r31, 0x4
    b lbl_800A9C00
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r5, 0x8(r1)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    bl DeleteNameObj
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
lbl_800A9B04:
    lwz r3, 0x0(r31)
    clrrwi. r0, r3, 24
    beq lbl_800A9B30
    rlwinm. r0, r3, 0, 8, 15
    beq lbl_800A9B30
    rlwinm. r0, r3, 0, 16, 23
    beq lbl_800A9B30
    clrlwi. r0, r3, 24
    beq lbl_800A9B30
    addi r31, r31, 0x4
    b lbl_800A9B04
lbl_800A9B30:
    addi r31, r31, 0x4
    b lbl_800A9C00
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r6, 0xc(r1)
    lwz r5, 0x5c(r30)
    lwz r3, 0x0(r6)
    lwz r4, 0x0(r4)
    lwz r5, 0x0(r5)
    bl DeleteNameObj
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800A9C00
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl DeleteObj
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800A9C00
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl DeleteAllObj
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800A9C00
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_80070158
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
lbl_800A9C00:
    lwz r0, 0x24(r1)
    mr r3, r31
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm seqw* seq_opcode_group_10(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r5
    stw r30, 0x28(r1)
    mr r30, r4
    stw r29, 0x24(r1)
    lwz r29, 0x0(r5)
    extrwi r0, r29, 8, 8
    cmplwi r0, 0x3c
    bgt lbl_800AA3A4
    lis r5, jumptable_8020E494@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020E494@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    mr r31, r3
    lwz r3, 0x10(r1)
    lwz r0, 0x0(r31)
    lwz r5, 0x0(r3)
    srwi r3, r0, 16
    extsh r4, r3
    clrlwi r3, r5, 16
    clrlwi r5, r0, 24
    clrlwi r4, r4, 24
    bl fn_801D7D88
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    stw r3, 0x54(r30)
    b lbl_800AA3A4
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    mr r31, r3
    lwz r3, 0x10(r1)
    lwz r0, 0x0(r31)
    lwz r5, 0x0(r3)
    srwi r3, r0, 16
    extsh r4, r3
    clrlwi r3, r5, 16
    clrlwi r5, r0, 24
    clrlwi r4, r4, 24
    bl fn_801D7DC4
    stw r3, 0x4c(r30)
    addi r31, r31, 0x4
    stw r3, 0x54(r30)
    b lbl_800AA3A4
    mr r7, r31
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r5, 0x10(r1)
    mr r31, r3
    lwz r4, 0xc(r1)
    lwz r0, 0x0(r5)
    lwz r4, 0x0(r4)
    clrlwi r3, r0, 16
    bl fn_801D7E34
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800AA3A4
    mr r7, r31
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r5, 0x10(r1)
    mr r31, r3
    lwz r4, 0xc(r1)
    lwz r0, 0x0(r5)
    lwz r4, 0x0(r4)
    clrlwi r3, r0, 16
    bl fn_801D7E00
    stw r3, 0x4c(r30)
    stw r3, 0x54(r30)
    b lbl_800AA3A4
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_801D7E68
    b lbl_800AA3A4
    mr r7, r31
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r6, 0x10(r1)
    lbz r4, lbl_80277AC3(r13)
    lwz r3, 0x0(r6)
    lwz r5, 0x0(r5)
    bl fn_801D8E70
    b lbl_800AA3A4
    mr r7, r31
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r6, 0x10(r1)
    lbz r4, lbl_80277AC0(r13)
    lwz r3, 0x0(r6)
    lwz r5, 0x0(r5)
    bl fn_801D8E70
    b lbl_800AA3A4
    mr r7, r31
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r6, 0x10(r1)
    lbz r4, lbl_80277AC1(r13)
    lwz r3, 0x0(r6)
    lwz r5, 0x0(r5)
    bl fn_801D8E70
    b lbl_800AA3A4
    mr r7, r31
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r6, 0x10(r1)
    lbz r4, lbl_80277AC2(r13)
    lwz r3, 0x0(r6)
    lwz r5, 0x0(r5)
    bl fn_801D8E70
    b lbl_800AA3A4
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    mr r30, r3
    lwz r3, 0x10(r1)
    lwz r31, 0x0(r30)
    lwz r3, 0x0(r3)
    srwi r0, r31, 16
    extsh r4, r0
    bl fn_800AA3C4
    lwz r5, 0x10(r1)
    mr r4, r3
    lwz r3, 0x0(r5)
    clrlwi r5, r31, 24
    bl fn_801D86B8
    addi r31, r30, 0x4
    b lbl_800AA3A4
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    mr r30, r3
    lwz r3, 0x10(r1)
    lwz r31, 0x0(r30)
    lwz r3, 0x0(r3)
    srwi r0, r31, 16
    extsh r4, r0
    bl fn_800AA3C4
    lwz r5, 0x10(r1)
    mr r4, r3
    lwz r3, 0x0(r5)
    clrlwi r5, r31, 24
    bl fn_801D8700
    addi r31, r30, 0x4
    b lbl_800AA3A4
    mr r7, r31
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    mr r30, r3
    lwz r3, 0x10(r1)
    lwz r0, 0x0(r30)
    lwz r3, 0x0(r3)
    srwi r0, r0, 16
    extsh r4, r0
    bl fn_800AA3C4
    lwz r5, 0xc(r1)
    mr r4, r3
    lwz r6, 0x10(r1)
    lwz r5, 0x0(r5)
    lwz r3, 0x0(r6)
    bl fn_801D878C
    addi r31, r30, 0x4
    b lbl_800AA3A4
    mr r7, r31
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    mr r30, r3
    lwz r3, 0x10(r1)
    lwz r0, 0x0(r30)
    lwz r3, 0x0(r3)
    srwi r0, r0, 16
    extsh r4, r0
    bl fn_800AA3C4
    lwz r5, 0xc(r1)
    mr r4, r3
    lwz r6, 0x10(r1)
    lwz r5, 0x0(r5)
    lwz r3, 0x0(r6)
    bl fn_801D8748
    addi r31, r30, 0x4
    b lbl_800AA3A4
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r5, 0x10(r1)
    srwi r0, r29, 8
    mr r30, r3
    lwz r29, 0x0(r3)
    lwz r3, 0x0(r5)
    extsb r4, r0
    bl fn_800AA3C4
    lwz r6, 0x10(r1)
    mr r4, r3
    srwi r3, r29, 16
    extsh r5, r3
    lwz r3, 0x0(r6)
    clrlwi r6, r29, 24
    clrlwi r5, r5, 24
    bl fn_801D8520
    addi r31, r30, 0x4
    b lbl_800AA3A4
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r5, 0x10(r1)
    srwi r0, r29, 8
    mr r30, r3
    lwz r29, 0x0(r3)
    lwz r3, 0x0(r5)
    extsb r4, r0
    bl fn_800AA3C4
    lwz r6, 0x10(r1)
    mr r4, r3
    srwi r3, r29, 16
    extsh r5, r3
    lwz r3, 0x0(r6)
    clrlwi r6, r29, 24
    clrlwi r5, r5, 24
    bl fn_801D85B4
    addi r31, r30, 0x4
    b lbl_800AA3A4
    mr r7, r31
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r0, 0x0(r3)
    mr r31, r3
    lwz r4, 0x10(r1)
    srwi r0, r0, 16
    lwz r3, 0x0(r4)
    extsh r4, r0
    bl fn_800AA3C4
    lwz r5, 0xc(r1)
    mr r4, r3
    lwz r6, 0x10(r1)
    lwz r5, 0x0(r5)
    lwz r3, 0x0(r6)
    bl fn_801D8680
    b lbl_800AA3A4
    mr r7, r31
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r0, 0x0(r3)
    mr r31, r3
    lwz r4, 0x10(r1)
    srwi r0, r0, 16
    lwz r3, 0x0(r4)
    extsh r4, r0
    bl fn_800AA3C4
    lwz r5, 0xc(r1)
    mr r4, r3
    lwz r6, 0x10(r1)
    lwz r5, 0x0(r5)
    lwz r3, 0x0(r6)
    bl fn_801D8648
    b lbl_800AA3A4
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    mr r5, r3
    mr r31, r5
    lwz r3, 0x0(r4)
    extrwi r4, r29, 8, 16
    bl fn_801D8CF0
    b lbl_800AA3A4
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    mr r5, r3
    mr r31, r5
    lwz r3, 0x0(r4)
    extrwi r4, r29, 8, 16
    bl fn_801D8D30
    b lbl_800AA3A4
    mr r7, r31
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r5, 0x10(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_801D8DB0
    b lbl_800AA3A4
    mr r7, r31
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r5, 0x10(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_801D8D70
    b lbl_800AA3A4
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    mr r30, r3
    lwz r3, 0x10(r1)
    lwz r0, 0x0(r30)
    lwz r3, 0x0(r3)
    extrwi r4, r0, 8, 8
    clrlwi r5, r0, 24
    bl fn_801D8B80
    addi r31, r30, 0x4
    b lbl_800AA3A4
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    mr r30, r3
    lwz r3, 0x10(r1)
    lwz r0, 0x0(r30)
    lwz r3, 0x0(r3)
    extrwi r4, r0, 8, 8
    clrlwi r5, r0, 24
    bl fn_801D8C04
    addi r31, r30, 0x4
    b lbl_800AA3A4
    mr r7, r31
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r5, 0x10(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_801D8CBC
    b lbl_800AA3A4
    mr r7, r31
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r5, 0x10(r1)
    lwz r4, 0x0(r4)
    lwz r3, 0x0(r5)
    bl fn_801D8C88
    b lbl_800AA3A4
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    mr r31, r3
    lwz r3, 0x0(r4)
    bl fn_801D87D0
    b lbl_800AA3A4
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r4, 0x10(r1)
    addi r31, r3, 0x8
    lwz r0, 0x0(r3)
    lwz r5, 0x4(r3)
    lwz r3, 0x0(r4)
    stw r5, 0x24(r3)
    stw r0, 0x20(r3)
    b lbl_800AA3A4
    mr r7, r31
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r4, 0xc(r1)
    mr r31, r3
    lwz r5, lbl_80277A9C(r13)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 2, 22, 29
    lwzx r4, r5, r0
    cmplwi r4, 0x0
    beq lbl_800AA3A4
    lbz r3, 0x6(r4)
    lbz r0, lbl_80277AC0(r13)
    cmpw r3, r0
    bne lbl_800AA3A4
    lwz r3, 0x28(r4)
    li r0, 0x0
    stb r0, 0x8(r1)
    cmplwi r3, 0x0
    stb r0, 0x9(r1)
    stb r0, 0xa(r1)
    beq lbl_800AA29C
    lwz r0, 0x8(r1)
    stw r0, 0x18(r3)
lbl_800AA29C:
    cmplwi r3, 0x0
    beq lbl_800AA2AC
    lfs f0, lbl_80279728(r2)
    stfs f0, 0x10(r3)
lbl_800AA2AC:
    cmplwi r3, 0x0
    beq lbl_800AA3A4
    lfs f0, lbl_8027972C(r2)
    stfs f0, 0x14(r3)
    b lbl_800AA3A4
    mr r7, r31
    addi r5, r1, 0x10
    addi r6, r1, 0xc
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r30, r3
    li r3, 0x0
    li r4, 0x1
    lwz r5, 0x0(r5)
    lwz r5, 0x4(r5)
    addi r5, r5, 0x1a
    bl __shl2i
    lwz r5, 0x10(r1)
    addi r31, r30, 0x8
    lwz r6, 0x4(r30)
    lwz r0, 0x0(r30)
    lwz r5, 0x0(r5)
    or r4, r6, r4
    or r0, r0, r3
    stw r4, 0x24(r5)
    stw r0, 0x20(r5)
    b lbl_800AA3A4
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    mr r30, r3
    lwz r3, 0x10(r1)
    lwz r4, 0x0(r30)
    lwz r7, 0x0(r3)
    lwz r8, 0x4(r30)
    srwi r3, r4, 16
    extsh r5, r4
    extsh r4, r3
    lwz r3, 0x28(r7)
    clrlwi r4, r4, 16
    clrlwi r5, r5, 16
    srwi r6, r8, 16
    clrlwi r7, r8, 16
    bl HSD_CObjSetScissorx4
    addi r31, r30, 0x8
    b lbl_800AA3A4
    mr r6, r31
    addi r5, r1, 0x10
    bl SEQ_RegCMD1
    lwz r0, 0x4(r3)
    mr r30, r3
    lwz r7, 0x10(r1)
    lwz r5, 0x0(r3)
    srwi r3, r0, 16
    extsh r6, r3
    lwz r3, 0x0(r7)
    srwi r4, r5, 16
    clrlwi r5, r5, 16
    clrlwi r6, r6, 16
    clrlwi r7, r0, 16
    bl HSD_CObjSetScissorx4
    addi r31, r30, 0x8
lbl_800AA3A4:
    lwz r0, 0x34(r1)
    mr r3, r31
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800AA3C4() {
    nofralloc
    lbz r3, 0x6(r3)
    lbz r0, lbl_80277AC3(r13)
    cmpw r3, r0
    bne lbl_800AA3E0
    lis r3, fn_80064120@ha
    addi r3, r3, fn_80064120@l
    blr
lbl_800AA3E0:
    lbz r0, lbl_80277AC0(r13)
    cmpw r3, r0
    bne lbl_800AA3F8
    lis r3, fn_80066F10@ha
    addi r3, r3, fn_80066F10@l
    blr
lbl_800AA3F8:
    lbz r0, lbl_80277AC1(r13)
    cmpw r3, r0
    bne lbl_800AA410
    lis r3, fn_80064C0C@ha
    addi r3, r3, fn_80064C0C@l
    blr
lbl_800AA410:
    lbz r0, lbl_80277AC2(r13)
    cmpw r3, r0
    bne lbl_800AA428
    lis r3, fn_8006BBF0@ha
    addi r3, r3, fn_8006BBF0@l
    blr
lbl_800AA428:
    li r3, 0x0
    blr
}
#else
#include "game/model.h"
int DeleteNameObj(char* path, u32 with, u32 without);
u32 fn_80070158(u32 flags);
void fn_800A0504(s32 a, s32 b);
GameModel* fn_8006C0E8(char* path, int idx, u32 flags); /* T5.44: firma del port (game/model.c) */
void fn_800A0410(void);
void fn_80064BD8(void* model, u32 x);
void fn_800A0434(void* model);
void fn_800A0498(void* model);
void fn_8009FF68(void* model, int x);

#define RES(v) do { s32 v_ = (s32)(v); r->r[0x13] = v_; r->r[0x15] = v_; } while (0)
#define SKIP_STRING(pc)                                                                              \
    for (;;) {                                                                                       \
        u32 w_ = SEQ_W(pc);                                                                          \
        if (!(w_ & 0xFF000000) || !(w_ & 0x00FF0000) || !(w_ & 0x0000FF00) || !(w_ & 0x000000FF)) { \
            break;                                                                                   \
        }                                                                                            \
        pc++;                                                                                        \
    }                                                                                                \
    pc++

/* grupo 0x11 = SEQ_CmdOBJ: caché de objetos (LoadObj/Delete*Obj de obj.c) */
seqw* SEQ_CmdOBJ__FP6_SEQ_TP6SREG_TPUi(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;
    s32 top;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* cargar «nombre» con tipos a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GA_RAW(LoadObj((char*)pc, SEQ_W(a))));
        SKIP_STRING(pc);
        break;
    case 0x01:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(GA_RAW(LoadObj(DP(char, SEQ_W(a)), SEQ_W(b))));
        break;
    case 0x02:
        DeleteAllObj(0xFF, 0x10000);
        pc++;
        break;
    case 0x03:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(DeleteNameObj((char*)pc, SEQ_W(a), SEQ_W(b)));
        SKIP_STRING(pc);
        break;
    case 0x04:
        top = SEQ_W(DP(seqw, r->r[ST_SP]));
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(DeleteNameObj(DP(char, SEQ_W(a)), SEQ_W(b), top));
        r->r[ST_SP] += 4;
        break;
    case 0x05:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GA_RAW(DeleteObj(DP(ObjEntry, SEQ_W(a)))));
        break;
    case 0x06:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(DeleteAllObj(SEQ_W(a), SEQ_W(b)));
        break;
    case 0x07:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(fn_80070158(SEQ_W(a)));
        break;
    }
    return pc;
}

/* RKO (27/09/26 12:17) — T5.25: grupo 0x10 = GObj de HSD (game/gobj*.c). Por frontera: crear/mover/destruir, objeto HSD,
 * listas de dibujo (el callback de render sale del tipo de objeto, fn_800AA3C4) y máscara de gx_link de la cámara;
 * del 0x1B en adelante, sin portar. */
extern u8 lbl_80277AC0;
extern u8 lbl_80277AC1;
extern u8 lbl_80277AC2;
extern u8 lbl_80277AC3;
void fn_801D8E70(HSD_GObj* gobj, u8 kind, void* obj);
void fn_801D8B80(HSD_GObj* gobj, u8 gx_link, u8 priority);
void fn_801D8C04(HSD_GObj* gobj, u8 gx_link, u8 priority);
void fn_801D8C88(HSD_GObj* gobj, HSD_GObj* other);
void fn_801D8CBC(HSD_GObj* gobj, HSD_GObj* other);
void fn_801D8CF0(HSD_GObj* gobj, u8 priority);
void fn_801D8D30(HSD_GObj* gobj, u8 priority);
void fn_801D8D70(HSD_GObj* gobj, HSD_GObj* other);
void fn_801D8DB0(HSD_GObj* gobj, HSD_GObj* other);
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
void fn_801D85B4(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
void fn_801D8648(HSD_GObj* gobj, void* cb, HSD_GObj* other);
void fn_801D8680(HSD_GObj* gobj, void* cb, HSD_GObj* other);
void fn_801D86B8(HSD_GObj* gobj, void* cb, u8 priority);
void fn_801D8700(HSD_GObj* gobj, void* cb, u8 priority);
void fn_801D8748(HSD_GObj* gobj, void* cb, HSD_GObj* other);
void fn_801D878C(HSD_GObj* gobj, void* cb, HSD_GObj* other);
/* RKO (30/09/26 22:58) — T5.45: callbacks de dibujo de GObj (gobj, pasada), como el C del port de fn_80064120
 * (scene_draw.c) y el prototipo de fn_8006BBF0 en battle.c; aquí solo se toma su dirección (GFNP) */
void fn_80064120(void* gobj, int pass);
void fn_80066F10(void* gobj, int pass);
void fn_80064C0C(void* gobj, int pass);
void fn_8006BBF0(void* gobj, int pass);

/* callback de render según el tipo del objeto HSD del GObj (el 2.º argumento no se usa) */
void* fn_800AA3C4(HSD_GObj* gobj, s16 unused) {
    (void)unused;
    if (gobj->obj_kind == lbl_80277AC3) {
        return GFNP(fn_80064120);
    }
    if (gobj->obj_kind == lbl_80277AC0) {
        return GFNP(fn_80066F10);
    }
    if (gobj->obj_kind == lbl_80277AC1) {
        return GFNP(fn_80064C0C);
    }
    if (gobj->obj_kind == lbl_80277AC2) {
        return GFNP(fn_8006BBF0);
    }
    return NULL;
}

/* RKO (30/09/26 22:53) — T5.45: lo que necesitan 0x1B-0x1D y 0x3C */
#include "guest/ppcint.h"
extern const gf32 lbl_80279728; /* -8000.0f: inicio de la niebla */
extern const gf32 lbl_8027972C; /* 38000.0f: fin de la niebla */
void HSD_CObjSetScissorx4(void* cobj, u16 l, u16 r, u16 t, u16 b); /* cobj.c: HSD_CObj* (tipo local de cobj.c) */

/* __shl2i del runtime de MSL (0x8018E6F4): (hi:lo) << s con la semántica de slw/srw de Gekko (6 bits bajos de cada
 * cantidad; 32-63 da 0), así que un s basura del script da lo mismo que en la consola */
static u64 g10_shl2i(u32 hi, u32 lo, u32 s) {
    u32 h = PPC_SLW(hi, s) | PPC_SRW(lo, 32 - s) | PPC_SLW(lo, s - 32);

    return ((u64)h << 32) | PPC_SLW(lo, s);
}

seqw* seq_opcode_group_10(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    u32 op = SEQ_W(pc);
    seqw* a;
    seqw* b;
    u32 w;

#define GOBJ_A DP(HSD_GObj, SEQ_W(a))
#define GOBJ_B DP(HSD_GObj, SEQ_W(b))
    switch ((op >> 16) & 0xFF) {
    case 0x00: /* crear (modo 0): clasificador a, p_link y prioridad en la palabra siguiente */
    case 0x01: /* crear (modo 1) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        w = SEQ_W(pc);
        if (((op >> 16) & 0xFF) == 0) {
            RES(GA_RAW(fn_801D7D88((u16)SEQ_W(a), (u8)(s16)(w >> 16), (u8)w)));
        } else {
            RES(GA_RAW(fn_801D7DC4((u16)SEQ_W(a), (u8)(s16)(w >> 16), (u8)w)));
        }
        pc++;
        break;
    case 0x02: /* crear delante de b */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(GA_RAW(fn_801D7E34((u16)SEQ_W(a), GOBJ_B)));
        break;
    case 0x03: /* crear detrás de b */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(GA_RAW(fn_801D7E00((u16)SEQ_W(a), GOBJ_B)));
        break;
    case 0x04: /* destruir */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_801D7E68(GOBJ_A);
        break;
    case 0x05: /* objeto HSD b de los tipos de HSD */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_801D8E70(GOBJ_A, lbl_80277AC3, DP(void, SEQ_W(b)));
        break;
    case 0x06:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_801D8E70(GOBJ_A, lbl_80277AC0, DP(void, SEQ_W(b)));
        break;
    case 0x07:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_801D8E70(GOBJ_A, lbl_80277AC1, DP(void, SEQ_W(b)));
        break;
    case 0x08:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_801D8E70(GOBJ_A, lbl_80277AC2, DP(void, SEQ_W(b)));
        break;
    case 0x09: /* al gx_link extra (modo 0), callback según el tipo de objeto; prioridad en la palabra siguiente */
    case 0x0A: /* ídem, modo 1 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        w = SEQ_W(pc);
        if (((op >> 16) & 0xFF) == 0x09) {
            fn_801D86B8(GOBJ_A, fn_800AA3C4(GOBJ_A, (s16)(w >> 16)), (u8)w);
        } else {
            fn_801D8700(GOBJ_A, fn_800AA3C4(GOBJ_A, (s16)(w >> 16)), (u8)w);
        }
        pc++;
        break;
    case 0x0B: /* al gx_link extra delante / detrás de b */
    case 0x0C:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        w = SEQ_W(pc);
        if (((op >> 16) & 0xFF) == 0x0B) {
            fn_801D878C(GOBJ_A, fn_800AA3C4(GOBJ_A, (s16)(w >> 16)), GOBJ_B);
        } else {
            fn_801D8748(GOBJ_A, fn_800AA3C4(GOBJ_A, (s16)(w >> 16)), GOBJ_B);
        }
        pc++;
        break;
    case 0x0D: /* a un gx_link (modo 0 / 1): gx_link y prioridad en la palabra siguiente */
    case 0x0E:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        w = SEQ_W(pc);
        if (((op >> 16) & 0xFF) == 0x0D) {
            fn_801D8520(GOBJ_A, fn_800AA3C4(GOBJ_A, (s8)(op >> 8)), (u8)(s16)(w >> 16), (u8)w);
        } else {
            fn_801D85B4(GOBJ_A, fn_800AA3C4(GOBJ_A, (s8)(op >> 8)), (u8)(s16)(w >> 16), (u8)w);
        }
        pc++;
        break;
    case 0x0F: /* delante / detrás de b en su gx_link (el original lee la palabra siguiente pero no avanza) */
    case 0x10:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        w = SEQ_W(pc);
        if (((op >> 16) & 0xFF) == 0x0F) {
            fn_801D8680(GOBJ_A, fn_800AA3C4(GOBJ_A, (s16)(w >> 16)), GOBJ_B);
        } else {
            fn_801D8648(GOBJ_A, fn_800AA3C4(GOBJ_A, (s16)(w >> 16)), GOBJ_B);
        }
        break;
    case 0x11: /* mover al gx_link extra, prioridad en el opcode */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_801D8CF0(GOBJ_A, (u8)(op >> 8));
        break;
    case 0x12:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_801D8D30(GOBJ_A, (u8)(op >> 8));
        break;
    case 0x13:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_801D8DB0(GOBJ_A, GOBJ_B);
        break;
    case 0x14:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_801D8D70(GOBJ_A, GOBJ_B);
        break;
    case 0x15: /* mover de gx_link: gx_link y prioridad en la palabra siguiente */
    case 0x16:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        w = SEQ_W(pc);
        if (((op >> 16) & 0xFF) == 0x15) {
            fn_801D8B80(GOBJ_A, (u8)(w >> 16), (u8)w);
        } else {
            fn_801D8C04(GOBJ_A, (u8)(w >> 16), (u8)w);
        }
        pc++;
        break;
    case 0x17:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_801D8CBC(GOBJ_A, GOBJ_B);
        break;
    case 0x18:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_801D8C88(GOBJ_A, GOBJ_B);
        break;
    case 0x19: /* quitar de las listas de dibujo */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_801D87D0(GOBJ_A);
        break;
    case 0x1A: /* máscara de gx_link de la cámara (64 bits en las dos palabras siguientes) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        GOBJ_A->gxlink_prios = ((u64)SEQ_W(pc) << 32) | SEQ_W(pc + 1);
        pc += 2;
        break;
    /* RKO (30/09/26 22:53) — T5.45: 0x1B-0x1D y 0x3C, escritos desde el asm (0x800AA238-0x800AA3A0); 0x1E-0x3B no
     * existen (van a la salida con el mismo pc) */
    case 0x1B: { /* 0x800AA238: niebla del primer GObj del gx_link (u8) b, si es de tipo niebla (lbl_80277AC0):
                  * color (0, 0, 0), inicio -8000, fin 38000 (HSD_FogSetColor/Start/End en línea) */
        HSD_GObj* g;

        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        g = DP(HSD_GObj, GARR(lbl_80277A9C, SEQ_W(b) & 0xFF));
        if (g != NULL && g->obj_kind == lbl_80277AC0) {
            u8* fog = DP(u8, g->hsd_obj);

            if (fog != NULL) {
                /* GXColor local con r, g, b = 0 y el alfa SIN inicializar (el asm copia la palabra 0x8(r1) con solo
                 * tres stb): en el port, 0 (GXSetFog no usa el alfa) */
                fog[0x18] = 0;
                fog[0x19] = 0;
                fog[0x1A] = 0;
                fog[0x1B] = 0;
                ((gf32*)(fog + 0x10))->v = lbl_80279728.v;
                ((gf32*)(fog + 0x14))->v = lbl_8027972C.v;
            }
        }
        break;
    }
    case 0x1C: /* 0x800AA2C0: máscara de gx_link de la cámara a = las dos palabras siguientes | 1 << ([b + 4] + 26) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        {
            u64 bit = g10_shl2i(0, 1, DP(gu32, SEQ_W(b) + 4)->v + 0x1A);

            GOBJ_A->gxlink_prios = (((u64)SEQ_W(pc) << 32) | SEQ_W(pc + 1)) | bit;
        }
        pc += 2;
        break;
    case 0x1D: /* 0x800AA318: tijera de la cámara del GObj a (hsd_obj): izquierda/derecha = palabra 0 (alta, baja),
                * arriba/abajo = palabra 1 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        HSD_CObjSetScissorx4(DP(void, GOBJ_A->hsd_obj), (u16)(SEQ_W(pc) >> 16), (u16)SEQ_W(pc),
                             (u16)(SEQ_W(pc + 1) >> 16), (u16)SEQ_W(pc + 1));
        pc += 2;
        break;
    case 0x3C: /* 0x800AA364: ídem con la cámara a directamente */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        HSD_CObjSetScissorx4(DP(void, SEQ_W(a)), (u16)(SEQ_W(pc) >> 16), (u16)SEQ_W(pc), (u16)(SEQ_W(pc + 1) >> 16),
                             (u16)SEQ_W(pc + 1));
        pc += 2;
        break;
    default: /* 0x1E-0x3B y > 0x3C: no existen (el asm devuelve el mismo pc) */
        SEQ_CASE_UNIMPL(pc);
    }
#undef GOBJ_A
#undef GOBJ_B
    return pc;
}

/* RKO (27/09/26 12:28) — T5.26: grupo 0x13 = movimientos de los modelos (game/model2.c). Crear el reproductor, cargar
 * .mot, avanzar/esperar fotogramas y consultar articulaciones (con las tablas de reasignación del reproductor). */
#include "game/model.h"
extern const gf32 lbl_80279700;   /* 0.0f */
extern const gf32 lbl_80279710;   /* fotogramas por unidad del script */
extern const gf32 lbl_80279714;   /* margen */
void fn_8006EB98(void* p);
void handle_mot_flags(void* p);
s32 fn_8006EA3C(void* p, u32 a, f32 blend);
void animation_parse(void* p);
void fn_8006C698(void* p);
/* RKO (10/10/26 08:16) — T5.58: prototipos de las definiciones de model2.c (tools/protoxtu.py): el reproductor de
 * origen (b) es un puntero (las definiciones lo desreferencian), así que se pasa con DP; fn_8006EA0C devuelve 0/1 */
void fn_8006E480(void* p, void* prev, s32 n, s32 b, s32 c);
s32 fn_8006E3F8(void* p, u32 a);
s32 fn_8006E8D8(void* p, void* q, s32 n, f32 blend);
s32 fn_8006EA0C(void* p);
s32 fn_800704A4(void* p, u32 a);
s32 fn_8006EB0C(void* p, u32 a);
s32 fn_8006E994(void* p, void* q, s32 n);

static s32 mot_slot_index(MotPlayer* p, s32 j) {
    s16* a = DP(s16, DP(GameModel, p->model)->animA);

    if (a == NULL || ((gs16*)a)->v <= 0 || j >= ((gs16*)a)->v) {
        return -1;
    }
    return j;
}

/* RKO (30/09/26 22:43) — T5.45: como el asm (0x800A8AB8): si i >= cuenta, i sigue ENTERO (mr r4, r3; no se trunca a
 * s16) y t + 2·i + 2 va en u32 (i negativo da la vuelta en 32 bits); lo vio ppcdiff */
static s32 mot_remap(MotPlayer* p, u32 i) {
    gs16* t = DP(gs16, (p->flags & 4) ? p->remapB : p->remapA);

    return mot_slot_index(p, (s32)i < t[0].v ? DP(gs16, GADDR(t) + (i << 1) + 2)->v : (s32)i);
}
/* dirección del hueco j (0 <= j < cuenta) en u32, como el asm (mulli + add; sin comprobar la ventana) */
#define MOT_SLOT_ADDR(p, j) ((p)->slots + (u32)(j) * 0xB4)

seqw* seq_opcode_group_13(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    u32 op = SEQ_W(pc);
    seqw* a;
    seqw* b;
    u32 w;
    s32 j;
    MotPlayer* mp;

#define PL_A DP(MotPlayer, SEQ_W(a))
    switch ((op >> 16) & 0xFF) {
    case 0x00: /* crear el reproductor del modelo a (tabla de b animaciones) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        w = SEQ_W(pc);
        RES(GA_RAW(fn_8006EBCC(DP(GameModel, SEQ_W(a)), (s16)(w >> 16), (s16)w, SEQ_W(b))));
        pc++;
        break;
    case 0x01:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        if (SEQ_W(a) != 0) {
            fn_8006EB98(PL_A);
        }
        break;
    case 0x02: /* a = .mot de «nombre» (tipos b | 2) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        ((gu32*)a)->v = DP(ObjEntry, GA_RAW(LoadObj((char*)pc, SEQ_W(b) | 2)))->mot;
        SKIP_STRING(pc);
        break;
    case 0x03:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        ((gu32*)a)->v = LoadObj(DP(char, SEQ_W(b)), SEQ_W(DP(seqw, r->r[ST_SP])) | 2)->mot;
        r->r[ST_SP] += 4;
        break;
    case 0x04:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        handle_mot_flags(PL_A);
        break;
    case 0x05:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(fn_8006EA3C(PL_A, SEQ_W(b), ((gf32*)pc)->v));   /* T5.34: la mezcla es un float (f1) */
        pc++;
        break;
    case 0x06: /* esperar a que el reproductor marque el bit 2 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        if (!(PL_A->flags & 2)) {
            pc = NULL;
        }
        break;
    case 0x07:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        animation_parse(PL_A);
        break;
    case 0x08:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_8006C698(PL_A);
        break;
    case 0x09:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_8006E480(PL_A, DP(void, SEQ_W(b)), (s16)(SEQ_W(pc) >> 16), (s16)SEQ_W(pc), (s16)(SEQ_W(pc + 1) >> 16));
        pc += 2;
        break;
    case 0x0A:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        r->r[0x15] = fn_8006E3F8(PL_A, SEQ_W(b));
        break;
    case 0x0B: /* hueco b del modelo */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        j = mot_slot_index(PL_A, SEQ_W(b));
        RES(j >= 0 ? MOT_SLOT_ADDR(PL_A, j) : 0);   /* RKO (30/09/26 22:43) — T5.45: u32 como el asm */
        break;
    case 0x0C: /* esperar a que el fotograma llegue a b */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        mp = PL_A;
        if (!(mp->flags & 2)) {
            /* RKO (30/09/26 22:40) — T5.45: b SIN signo (0x4330 con lbl_80279708 = 2^52, sin xoris); lo vio ppcdiff */
            f32 target = (f32)SEQ_W(b) / lbl_80279710.v;

            if (mp->speed >= lbl_80279700.v) {
                if (mp->frame + mp->speed < target - lbl_80279714.v) {
                    pc = NULL;
                }
            } else if (mp->frame + mp->speed > lbl_80279714.v + target) {
                pc = NULL;
            }
        }
        break;
    case 0x0D:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        PL_A->unk14 = (f32)SEQ_W(b) / lbl_80279710.v;   /* RKO (30/09/26 22:40) — T5.45: ídem, sin signo */
        break;
    case 0x0E:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(fn_8006E8D8(PL_A, DP(void, SEQ_W(b)), SEQ_W(DP(seqw, r->r[ST_SP])), ((gf32*)pc)->v));
        pc++;
        r->r[ST_SP] += 4;
        break;
    case 0x0F:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        r->r[0x15] = fn_8006EA0C(PL_A);
        break;
    case 0x10:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(fn_800704A4(DP(void, SEQ_W(a)), 2));
        break;
    case 0x11:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(DeleteAllObj(SEQ_W(a) | 2, SEQ_W(b)));
        break;
    case 0x12: /* hueco / matriz del JObj / JObj / DObj de la articulación b (reasignada) */
    case 0x13:
    case 0x14:
    case 0x15:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        j = mot_remap(PL_A, SEQ_W(b));
        if (j >= 0) {
            /* RKO (30/09/26 22:43) — T5.45: dirección del hueco en u32, como el asm (0x12 no la desreferencia) */
            u32 sa = MOT_SLOT_ADDR(PL_A, j);
            u32 v;

            switch ((op >> 16) & 0xFF) {
            case 0x12:
                v = sa;
                break;
            case 0x13: /* matriz del JObj */
                v = GA_RAW(DP(ModelSlot, sa)->jobj) + 0x44;
                break;
            case 0x14:
                v = GA_RAW(DP(ModelSlot, sa)->jobj);
                break;
            default:
                v = GA_RAW(DP(ModelSlot, sa)->dobj);
                break;
            }
            RES(v);
        } else {
            RES(0);
        }
        break;
    case 0x16:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(fn_8006EB0C(PL_A, SEQ_W(b)));
        break;
    case 0x17:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(fn_8006E994(PL_A, DP(void, SEQ_W(b)), SEQ_W(DP(seqw, r->r[ST_SP]))));
        r->r[ST_SP] += 4;
        break;
    default:
        SEQ_CASE_UNIMPL(pc);
    }
#undef PL_A
#undef MOT_SLOT_ADDR
    return pc;
}

/* RKO (27/09/26 13:09) — T5.29: grupo 0x14 = pool de huesos dinámicos (game/model1.c: 8 listas en lbl_80228F28): crear nodos
 * (al final / al principio), liberarlos o desengancharlos, rellenar restricciones (tipos 4, 8, 0x10, 0x20 con su JObj
 * de referencia: el del hueco o la cámara lbl_8022342C) y consultas. */
extern const gf64 lbl_802796E8;  /* 0.1 */
extern const gf32 lbl_80279700;  /* 0.0f */
extern u8 lbl_8022342C[];
extern u8 lbl_80228F28[];
u8* fn_80067E94(int n, void* l);
u8* fn_80067FBC(int n, void* l);
void fn_80067D14(u8* node, void* l);
void fn_80067A88(u8* node, void* l);
void fn_80067C50(void* node, int on);
/* RKO (10/10/26 08:16) — T5.58: r3 de fn_8006764C es una máscara (model1.c la usa con `and.`), como en code_800376b0.c:
 * el asm de 0x14/0C le pasa el valor del registro a, no un nodo (DP de una máscara abortaba) */
void fn_8006764C(u32 mask, u32 excl, u32 color, void* l);
s32 fn_8006B5AC(void* node, u32 a, u32 b, u32 c, void* l);
#include "guest/ppcfp.h"
/* RKO (30/09/26 21:29) — T5.44b: devuelven float (f1; lo detectó tools/callgraph.py protocheck): el grupo 0x14 guarda sus bits en
 * r19 y el valor truncado (fctiwz) en r21 */
f32 fn_800675D8(void* l, void* lists);
f32 fn_80067444(void* l);   /* model1.c (T5.51): solo lee r3; el r4 del asm es lo que deja el lis */
f32 fn_8006733C(void* node, void* l);
f32 fn_80067218(void* node, void* l);
/* r19 = bits del float v (stfs 0x4C), r21 = (s32)v (lfs + fctiwz + stfd/lwz → 0x54) */
static void g14_fres(SREG_T* r, f32 v) {
    ((gf32*)SEQ_REGP(r, 0x13))->v = v;
    r->r[0x15] = PPC_FCTIWZ(((gf32*)SEQ_REGP(r, 0x13))->v);
}
void fn_80067B98(void* node, u32 a);

/* RKO (30/09/26 22:33) — T5.45: lista i del pool en aritmética u32, como el asm (mulli + add): con un índice basura la
 * consola da la vuelta en 32 bits; en 64 bits el puntero del host salía de la ventana sin avisar (lo vio ppcdiff) */
#define POOL_LIST(i) DP(u8, GADDR(lbl_80228F28) + (u32)(i) * 0x18u)
#define TENTH14(x) ((f32)(lbl_802796E8.v * (f64)(x)))

/* JObj de referencia de una restricción: hueco j del modelo (matriz del JObj) o, con j < 0, la cámara */
static u32 dyn_ref_mtx(u8* model, s32 j) {
    gs16* a;

    if (j < 0) {
        return GADDR(lbl_8022342C);
    }
    a = DP(gs16, ((gu32*)model)[0x28 / 4].v);
    if (a == NULL || a->v <= 0 || j >= a->v) {
        return 0;
    }
    return GA_RAW(DP(ModelSlot, ((gu32*)model)[0x3C / 4].v)[j].jobj) + 0x44;
}

seqw* seq_opcode_group_14(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    u32 op = SEQ_W(pc);
    seqw* a;
    seqw* b;
    u8* c;
    u32 ref;
    gf32* w;

#define NODE_A DP(u8, SEQ_W(a))
/* RKO (30/09/26 22:36) — T5.45: restricción n de la tabla [nodo + 0x3C] en u32 (slwi + add del asm; n basura da la
 * vuelta en 32 bits en vez de salir a > 4 GB en el host) */
#define CONSTR(wd) DP(u8, ((gu32*)NODE_A)[0x3C / 4].v + ((u32)(s16)((wd) >> 16) << 6))
#define CONSTR_B DP(u8, ((gu32*)NODE_A)[0x3C / 4].v + (SEQ_W(b) << 6))
#define CU32(o) (((gu32*)(c + (o)))->v)
#define CF32(o) (((gf32*)(c + (o)))->v)
    switch ((op >> 16) & 0xFF) {
    case 0x00: /* nodo de a restricciones al final de la lista b */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(GA_RAW(fn_80067E94(SEQ_W(a), POOL_LIST(SEQ_W(b)))));
        break;
    case 0x01: /* ídem al principio */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(GA_RAW(fn_80067FBC(SEQ_W(a), POOL_LIST(SEQ_W(b)))));
        break;
    case 0x02:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        if (SEQ_W(a) != 0) {
            fn_80067D14(NODE_A, POOL_LIST(SEQ_W(b)));
        }
        break;
    case 0x03:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80067A88(NODE_A, POOL_LIST(SEQ_W(b)));
        break;
    case 0x04: /* restricción tipo 4 (punto) con referencia al hueco (s16) del modelo b */
    case 0x13: /* ídem con la matriz dada en b */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        c = CONSTR(SEQ_W(pc));
        ref = ((op >> 16) & 0xFF) == 0x04 ? dyn_ref_mtx(DP(u8, SEQ_W(b)), (s16)SEQ_W(pc)) : SEQ_W(b);
        w = (gf32*)pc;
        {
            f32 x = TENTH14(w[1].v), y = TENTH14(w[2].v), z = TENTH14(w[3].v), q = TENTH14(w[4].v);

            CU32(0x0) = 4;
            if (lbl_80279700.v == q) {
                CU32(0x0) |= 0x400;
            }
            if (lbl_80279700.v == x && lbl_80279700.v == y && lbl_80279700.v == z) {
                CU32(0x0) |= 0x800;
            }
            if (ref != 0) {
                CU32(0x4) = ref;
            }
            CF32(0x20) = x;
            CF32(0x24) = y;
            CF32(0x28) = z;
            CF32(0x2C) = q;
        }
        if (ref == 0) {
            CU32(0x0) |= 2;
        }
        CU32(0x0) |= 1;
        CU32(0x8) = (s16)SEQ_W(pc);
        pc += 5;
        break;
    case 0x05: /* tipo 8 (segmento) */
    case 0x14:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        c = CONSTR(SEQ_W(pc));
        ref = ((op >> 16) & 0xFF) == 0x05 ? dyn_ref_mtx(DP(u8, SEQ_W(b)), (s16)SEQ_W(pc)) : SEQ_W(b);
        w = (gf32*)pc;
        CU32(0x0) = 8;
        if (ref != 0) {
            CU32(0x4) = ref;
            CU32(0xC) = ref;
        }
        CF32(0x20) = TENTH14(w[1].v);
        CF32(0x24) = TENTH14(w[2].v);
        CF32(0x28) = TENTH14(w[3].v);
        CF32(0x2C) = TENTH14(w[7].v);
        CF32(0x30) = TENTH14(w[4].v);
        CF32(0x34) = TENTH14(w[5].v);
        CF32(0x38) = TENTH14(w[6].v);
        CF32(0x2C) = TENTH14(w[8].v);
        if (ref == 0) {
            CU32(0x0) |= 2;
        }
        CU32(0x0) |= 1;
        CU32(0x8) = (s16)SEQ_W(pc);
        pc += 9;
        break;
    case 0x06: /* tipo 0x10 / 0x20 (caja) con flags en la palabra 7 */
    case 0x07:
    case 0x15:
    case 0x16:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        c = CONSTR(SEQ_W(pc));
        w = (gf32*)pc;
        {
            u32 sub = (op >> 16) & 0xFF;
            u32 kind = (sub == 0x06 || sub == 0x15) ? 0x10 : 0x20;

            if (sub <= 0x07) {
                ref = dyn_ref_mtx(DP(u8, SEQ_W(b)), (s16)SEQ_W(pc));
                CU32(0x0) = SEQ_W(pc + 7) | kind;
            } else {
                ref = SEQ_W(b);
                CU32(0x0) = (u32)(lbl_802796E8.v * (f64)(f32)SEQ_W(pc + 7)) | kind;
            }
        }
        if (ref != 0) {
            CU32(0x4) = ref;
        }
        CF32(0x20) = TENTH14(w[1].v);
        CF32(0x24) = TENTH14(w[2].v);
        CF32(0x28) = TENTH14(w[3].v);
        CF32(0x30) = TENTH14(w[4].v);
        CF32(0x34) = TENTH14(w[5].v);
        CF32(0x38) = TENTH14(w[6].v);
        if (ref == 0) {
            CU32(0x0) |= 2;
        }
        CU32(0x0) |= 1;
        CU32(0x8) = (s16)SEQ_W(pc);
        pc += 8;
        break;
    case 0x08:
    case 0x09:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        fn_80067C50(NODE_A, ((op >> 16) & 0xFF) == 0x08);
        break;
    case 0x0A: /* apagar la restricción b (si es de tipo 4-0x20) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        c = CONSTR_B;
        if (CU32(0x0) & 0x3C) {
            CU32(0x0) &= ~1;
        }
        break;
    case 0x0B:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        c = CONSTR_B;
        CU32(0x0) |= 1;
        break;
    case 0x0C:
        {
            gu32* top = DP(gu32, r->r[ST_SP]);

            pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
            fn_8006764C(SEQ_W(a), SEQ_W(b), top[1].v, POOL_LIST(top[0].v));
            r->r[ST_SP] += 8;
        }
        break;
    case 0x0D:
        {
            gu32* top = DP(gu32, r->r[ST_SP]);

            pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
            RES(fn_8006B5AC(NODE_A, SEQ_W(b), top[2].v, top[1].v, POOL_LIST(top[0].v)));
            r->r[ST_SP] += 0xC;
        }
        break;
    case 0x0E:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        g14_fres(r, fn_800675D8(POOL_LIST(SEQ_W(a)), lbl_80228F28));
        break;
    case 0x0F:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        g14_fres(r, fn_80067444(POOL_LIST(SEQ_W(a))));
        break;
    case 0x10:
    case 0x11:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        if (((op >> 16) & 0xFF) == 0x10) {
            g14_fres(r, fn_8006733C(a, POOL_LIST(SEQ_W(b))));
        } else {
            g14_fres(r, fn_80067218(a, POOL_LIST(SEQ_W(b))));
        }
        break;
    case 0x12:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80067B98(NODE_A, SEQ_W(b));
        break;
    case 0x17:
    case 0x18:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc) + 2;
        break;
    default:
        SEQ_CASE_UNIMPL(pc);
    }
#undef NODE_A
#undef CONSTR
#undef CONSTR_B
#undef CU32
#undef CF32
    return pc;
}

/* grupo 0x12 = modelos (GameModel de game/model*.c): cargar/soltar, posición y orientación, huecos de 0xB4 B y el
 * árbol de JObj.
 * RKO (30/09/26 16:24) — T5.44: C de TODOS los subopcodes de jumptable_8020E3DC (0x00-0x25), escrito desde el asm;
 * de 0x26 en adelante no existen (el asm devuelve el mismo pc) y avisan con SEQ_CASE_UNIMPL. Prototipos: los del port
 * donde ya hay C (model.c, model0.c, model_pos.c, scene_draw.c, stage.c, sysdolphin/jobj5.c); el resto deducidos
 * del asm de la función llamada (lo que desreferencia → void*). */
#include "sysdolphin/mobj.h"

extern const gf32 lbl_80279718; /* 100.0 */
extern const gf32 lbl_8027971C; /* 1/256 */
void fn_8006BFC4(void* m);
void fn_80065CA4(u8* m);
void movement_calculate(u8* m, s32 keep);
void fn_800651D8(u8* m);
void fn_800652F8(void* model, void* prev, s32 x);
void fn_800655C4(u8* m, gf32* v);
void fn_8006593C(void* m, s32 x);
void movement_set_chr(u8* m, gf32* v);
s32 fn_800654B4(u8* m);
void fn_80065500(u8* m, gf32* v);
void correct_forward_movement_towards_opponent(u8* m, s32 ang);
void HSD_JObjSetFlagsAll(HSD_JObj* jobj, u32 flags);
void HSD_JObjClearFlagsAll(HSD_JObj* jobj, u32 flags);
HSD_DObj* HSD_JObjGetDObj(HSD_JObj* jobj);
HSD_TObj* HSD_MObjGetTObj(HSD_MObj* mobj);     /* mobj ? mobj->tobj : NULL */
void* fn_8006BD94(void* m, s32 i);              /* LObj i de la escena del .dat del modelo (solo lee r3/r4) */
s32 fn_80088390(void* scene);                   /* cuántas luces tiene la escena (lista nula en +8) */
void* fn_80067034(void* m);                     /* niebla (HSD_Fog) de la escena del modelo (solo lee r3) */
void* fn_8006428C(void* p);                     /* cámara (HSD_CObj) de la escena del modelo (solo lee r3) */
s32 fn_8006BF00(void* m, s32 n);                /* n copias del modelo; devuelve cuántas (solo lee r3/r4) */
void* fn_8006BE8C(void* model, s32 i);
void fn_800651C4(u8 a, u8 b, u8 c);             /* tres bytes a lbl_802770B8 */
s32 fn_800A0370(void* m, void* slot, f32 x);
void* fn_80062050(void);
f32 fn_80062090(void);

#define MDL_A DP(GameModel, SEQ_W(a))
#define MDL_SLOT(m, i) DP(ModelSlot, (m)->slots + (u32)(i) * 0xB4)   /* aritmética u32, como el asm */
#define G12_U32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
#define G12_F32(p, o) (((gf32*)((u8*)(p) + (o)))->v)

/* índice de hueco válido (0 ≤ i < cuenta de la tabla A) o -1 (el inline que repite el asm) */
static s32 mdl_slot_index(GameModel* m, s32 i) {
    gs16* t = DP(gs16, m->animA);

    if (t == NULL || t->v <= 0 || i >= t->v) {
        return -1;
    }
    return i;
}

seqw* seq_opcode_group_12(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    u32 op = SEQ_W(pc);
    seqw* a;
    seqw* b;
    s32 i;

    switch ((op >> 16) & 0xFF) {
    case 0x00: /* 0x800A8EB0: modelo idx a del .dat «nombre en línea», flags b | 1 → r19/r21 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(GADDR(fn_8006C0E8((char*)pc, SEQ_W(a), SEQ_W(b) | 1)));
        SKIP_STRING(pc);
        break;
    case 0x01: /* 0x800A8F18: modelo idx b del .dat a, flags de la pila | 1 → r19/r21 (T5.44: pila leída tras RegCMD2) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(GADDR(fn_8006C0E8(DP(char, SEQ_W(a)), SEQ_W(b), SEQ_W(DP(seqw, r->r[ST_SP])) | 1)));
        r->r[ST_SP] += 4;
        break;
    case 0x02: /* 0x800A8F64: soltar el .dat del modelo a (DeleteObj puede devolver el centinela 1: sin aserto) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(GA_RAW(DeleteObj(DP(ObjEntry, MDL_A->obj))));
        break;
    case 0x03: /* 0x800A8F90 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(DeleteAllObj(SEQ_W(a) | 1, SEQ_W(b)));
        break;
    case 0x04: /* 0x800A8FC8: fn_8006BFC4(modelo a) si no es nulo */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        if (SEQ_W(a) != 0) {
            fn_8006BFC4(DP(void, SEQ_W(a)));
        }
        break;
    case 0x05: /* 0x800A8FF0: recalcular el modelo a según el byte bajo de op >> 8 (con signo; fuera de 0-2, nada) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        switch ((s8)(op >> 8)) {
        case 0:
            fn_80065CA4(DP(u8, SEQ_W(a)));
            break;
        case 1:
            movement_calculate(DP(u8, SEQ_W(a)), 0);
            break;
        case 2:
            fn_800651D8(DP(u8, SEQ_W(a)));
            break;
        }
        break;
    case 0x06: /* 0x800A9060 */
    case 0x07: /* 0x800A9074: solo consumen el operando */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        break;
    case 0x08: /* 0x800A9088: fn_800652F8(modelo a, modelo b, s16 alto de la palabra siguiente) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_800652F8(DP(void, SEQ_W(a)), DP(void, SEQ_W(b)), (s16)(SEQ_W(pc) >> 16));
        pc++;
        break;
    case 0x09: /* 0x800A90C4, T5.30: poner el modelo a en la posición b (3 floats por referencia) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_800655C4(DP(u8, SEQ_W(a)), (gf32*)b);
        break;
    case 0x0A: /* 0x800A90EC, T5.30: fn_8006593C(modelo a, b) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_8006593C(DP(void, SEQ_W(a)), SEQ_W(b));
        break;
    case 0x0B: /* 0x800A9118: posición del modelo a → b (3 floats) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        movement_set_chr(DP(u8, SEQ_W(a)), (gf32*)b);
        break;
    case 0x0C: /* 0x800A9140: orientación del modelo a → b */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        SEQ_W(b) = fn_800654B4(DP(u8, SEQ_W(a)));
        break;
    case 0x0D: /* 0x800A916C: mover el modelo a lo que dice b (3 floats) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80065500(DP(u8, SEQ_W(a)), (gf32*)b);
        break;
    case 0x0E: /* 0x800A9194: girar el modelo a b (0x10000 por vuelta) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        correct_forward_movement_towards_opponent(DP(u8, SEQ_W(a)), SEQ_W(b));
        break;
    case 0x0F: /* 0x800A91C0: dirección del hueco b del modelo a → r19/r21 (0 si b no es válido) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        i = mdl_slot_index(MDL_A, SEQ_W(b));
        if (i >= 0) {
            RES(MDL_A->slots + (u32)i * 0xB4);
        } else {
            RES(0);
        }
        break;
    case 0x10: /* 0x800A9248: ídem, matriz del JObj del hueco (JObj + 0x44) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        i = mdl_slot_index(MDL_A, SEQ_W(b));
        if (i >= 0) {
            RES(MDL_SLOT(MDL_A, i)->jobj + 0x44);
        } else {
            RES(0);
        }
        break;
    case 0x11: /* 0x800A92D8: ídem, JObj del hueco */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        i = mdl_slot_index(MDL_A, SEQ_W(b));
        if (i >= 0) {
            RES(MDL_SLOT(MDL_A, i)->jobj);
        } else {
            RES(0);
        }
        break;
    case 0x12: /* 0x800A9364: ídem, DObj del hueco */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        i = mdl_slot_index(MDL_A, SEQ_W(b));
        if (i >= 0) {
            RES(MDL_SLOT(MDL_A, i)->dobj);
        } else {
            RES(0);
        }
        break;
    case 0x13: /* 0x800A93F0: flags b en todo el árbol del modelo a */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        HSD_JObjSetFlagsAll(DP(HSD_JObj, MDL_A->jobj), SEQ_W(b));
        break;
    case 0x14: /* 0x800A9420: quitar los flags b en todo el árbol del modelo a */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        HSD_JObjClearFlagsAll(DP(HSD_JObj, MDL_A->jobj), SEQ_W(b));
        break;
    case 0x15: /* 0x800A9450: LObj b de la escena del modelo a → r19/r21; saca una palabra de la pila (el asm la carga
                * en r5, pero fn_8006BD94 no la lee) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(GADDR(fn_8006BD94(DP(void, SEQ_W(a)), SEQ_W(b))));
        r->r[ST_SP] += 4;
        break;
    case 0x16: /* 0x800A9498: cuántas luces tiene la escena del .dat del modelo a */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        RES(fn_80088390(DP(void, DP(ObjEntry, MDL_A->obj)->scene)));
        break;
    case 0x17: /* 0x800A94C8: niebla de la escena del modelo a (el asm pasa b en r4; la función no lo lee) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(GADDR(fn_80067034(DP(void, SEQ_W(a)))));
        break;
    case 0x18: /* 0x800A94FC: cámara de la escena del modelo a (ídem con b) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(GADDR(fn_8006428C(DP(void, SEQ_W(a)))));
        break;
    case 0x19: /* 0x800A9530, T5.25 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80064BD8(DP(void, SEQ_W(a)), SEQ_W(b));
        break;
    case 0x1A: /* 0x800A955C */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_80065FD0(MDL_A, SEQ_W(b));
        break;
    case 0x1B: /* 0x800A9588: b copias del modelo a → r19/r21; saca una palabra de la pila (cargada en r5, no leída) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(fn_8006BF00(DP(void, SEQ_W(a)), SEQ_W(b)));
        r->r[ST_SP] += 4;
        break;
    case 0x1C: /* 0x800A95D0 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        RES(GADDR(fn_8006BE8C(DP(void, SEQ_W(a)), SEQ_W(b))));
        break;
    case 0x1D: /* 0x800A9604, T5.25: activar / desactivar el modelo a según b */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        if (SEQ_W(b) != 0) {
            fn_800A0434(DP(void, SEQ_W(a)));
        } else {
            fn_800A0498(DP(void, SEQ_W(a)));
        }
        break;
    case 0x1E: /* 0x800A9648 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_800A0504(SEQ_W(a), SEQ_W(b));
        break;
    case 0x1F: /* 0x800A9674: tres bytes de las palabras 1-3 (sin operandos) */
        fn_800651C4(SEQ_W(pc + 1), SEQ_W(pc + 2), SEQ_W(pc + 3));
        pc += 4;
        break;
    case 0x20: /* 0x800A968C */
        fn_800A0410();
        pc++;
        break;
    case 0x21: /* 0x800A9698: fn_800A0370(modelo a, hueco b SIN comprobar, (f32) palabra siguiente sin signo) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        fn_800A0370(DP(void, SEQ_W(a)), (void*)MDL_SLOT(MDL_A, SEQ_W(b)), (f32)SEQ_W(pc));
        pc++;
        break;
    case 0x22: /* 0x800A96F0, T5.25: el modelo a y su gemelo */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        if (SEQ_W(a) != 0) {
            fn_8009FF68(DP(void, SEQ_W(a)), 0);
            if (DP(GameModel, SEQ_W(a))->twin != 0) {
                fn_8009FF68(DP(void, DP(GameModel, SEQ_W(a))->twin), 0);
            }
        }
        break;
    case 0x23: /* 0x800A9734: flags (palabra siguiente) en el árbol del JObj del hueco b del modelo a; r19/r21 = b
                * (0 si b no es válido) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        i = mdl_slot_index(MDL_A, SEQ_W(b));
        if (i >= 0) {
            HSD_JObjSetFlagsAll(DP(HSD_JObj, MDL_SLOT(MDL_A, i)->jobj), SEQ_W(pc));
            RES(i);
        } else {
            RES(0);
        }
        pc++;
        break;
    case 0x24: { /* 0x800A97CC: poner el modelo a en (x, y, z) = traslación del escenario (fn_80062050 +0xC / +0x2C)
                  * + (s16 alto, s16 bajo) de la palabra siguiente × 1/256 × 100 × 0.1 en x/z; y = fn_80062090() */
        gf32 v[3];
        u32 w;
        f32 dx;

        v[0].v = v[1].v = v[2].v = lbl_80279700.v;
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        w = SEQ_W(pc);
        dx = (f32)(lbl_802796E8.v * (f64)(lbl_80279718.v * ((f32)(s16)(w >> 16) * lbl_8027971C.v)));
        v[0].v = dx + G12_F32(fn_80062050(), 0xC);
        v[1].v = fn_80062090();
        v[2].v = (f32)(lbl_802796E8.v * (f64)(lbl_80279718.v * ((f32)(s16)w * lbl_8027971C.v))) +
                 G12_F32(fn_80062050(), 0x2C);
        fn_800655C4(DP(u8, SEQ_W(a)), v);
        pc++;
        break;
    }
    case 0x25: { /* 0x800A98B8: LOD de todas las texturas del JObj [[modelo a + 0x30] + 0x28] y sus HERMANOS (no baja a
                  * los hijos): sesgo = f32 palabra 0, bias_clamp = palabra 1 != 0, edge_lod = palabra 2 != 0,
                  * anisotropía = palabra 3 (2 → 1, 4 → 2, resto → 0); y mipmap = 1 en la ImageDesc (+0xC) */
        HSD_JObj* j;
        HSD_DObj* d;
        HSD_TObj* t;
        f32 bias;
        u8 clamp;
        u8 edge;
        u32 aniso;

        pc = SEQ_RegCMD1(seq, r, &a, pc);
        clamp = SEQ_W(pc + 1) != 0;
        edge = SEQ_W(pc + 2) != 0;
        bias = ((gf32*)pc)->v;
        switch ((s32)SEQ_W(pc + 3)) {
        case 2:
            aniso = 1;
            break;
        case 4:
            aniso = 2;
            break;
        default:
            aniso = 0;
            break;
        }
        j = DP(HSD_JObj, G12_U32(DP(u8, G12_U32(DP(u8, SEQ_W(a)), 0x30)), 0x28));
        for (; j != NULL; j = DP(HSD_JObj, j->next)) {
            for (d = HSD_JObjGetDObj(j); d != NULL; d = DP(HSD_DObj, d->next)) {
                for (t = HSD_MObjGetTObj(d != NULL ? DP(HSD_MObj, d->mobj) : NULL); t != NULL;
                     t = DP(HSD_TObj, t->next)) {
                    u8* lod = DP(u8, t->lod);

                    if (lod != NULL) {
                        G12_F32(lod, 0x4) = bias;
                        lod[0x8] = clamp;
                        lod[0x9] = edge;
                        G12_U32(lod, 0xC) = aniso;
                    }
                    if (t->imagedesc != 0) {
                        G12_U32(DP(u8, t->imagedesc), 0xC) = 1;
                    }
                }
            }
        }
        pc += 4;
        break;
    }
    default: /* > 0x25: no existe (el asm devuelve el mismo pc) */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}
#undef MDL_A
#undef MDL_SLOT
#undef G12_U32
#undef G12_F32
#endif
EXTERN_C_END
