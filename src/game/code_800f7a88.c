/* RKO (09/10/26 22:08) — T5.58: game/code_800f7a88.c (0x800F7A88-0x80103550, G4NJDA; el resto del hueco entre eft_scmd.c y code_80103550.c; sin parches de SCON4 en el tramo; decomp propio desde el asm de GNT4): secuencias de efectos (EFT_SEQ_Exec, EFT_MdlSetSeqTsk, EFT_SeqTskSetMem, EFT_SeqTskSet), efectos por tipo y su liberador call_zz_80014968_2, 81 funciones. En el DOL, su asm original; en el port, C de lo que se alcanza. */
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
void MATH_atan2();
void M_Alloc_Full();
void PSMTXConcat();
void PSMTXIdentity();
void PSMTXMultVec();
void PSMTXRotTrig();
void PSVECCrossProduct();
void PSVECMag();
void SLIB_M_Free__FUlPv();
void TskFree();
void TskReciveMsg();
void TskSendMsgTOT();
void cos();
void fn_80014F24();
void fn_80014FBC();
void fn_80015004();
void fn_8001D6E8();
void fn_800421C4();
void fn_80042254();
void fn_8004F234();
void fn_8004F2D8();
void fn_8004F3F0();
void fn_8004F460();
void fn_80062090();
void fn_80066ECC();
void fn_8006BE8C();
void fn_800710B0();
void fn_800E3440();
void fn_800E3608();
void fn_800E3684();
void fn_800E36AC();
void fn_800E3888();
void fn_800E38A4();
void fn_800E3B48();
void fn_800E3D88();
void fn_800E3E58();
void fn_800E3ED4();
void fn_800E4230();
void fn_800E42F0();
void fn_800E592C();
void fn_80114B0C();
void fn_8011B624();
void fn_801D7D88();
void fn_801D7E68();
void fn_801D8520();
void fn_801D87D0();
void fn_801D8F38();
void fog_disable();
extern u8 jumptable_80213270[];
extern u8 lbl_80202AB0[];
extern u8 lbl_80202AD0[];
extern u8 lbl_80202AE0[];
extern u8 lbl_80202B00[];
extern u8 lbl_80202B10[];
extern u8 lbl_80202B30[];
extern u8 lbl_80202B40[];
extern u8 lbl_80202B60[];
extern u8 lbl_80202B80[];
extern u8 lbl_80202BA0[];
extern u8 lbl_80202BC0[];
extern u8 lbl_80202C28[];
extern u8 lbl_80212C00[];
extern u8 lbl_80212C40[];
extern u8 lbl_80213298[];
extern u8 lbl_802133A0[];
extern u8 lbl_802133D0[];
extern u8 lbl_80213404[];
extern u8 lbl_80213448[];
extern u8 lbl_80222BA8[];
extern u8 lbl_80222FB0[];
extern u8 lbl_802233A8[];
extern u8 lbl_8022342C[];
extern u8 lbl_802261D8[];
extern u8 lbl_80243368[];
extern u8 lbl_80243398[];
extern u8 lbl_80243488[];
extern u8 lbl_8027703C[4];
extern u8 lbl_80277380[4];
extern u8 lbl_80277384[4];
extern u8 lbl_80277388[4];
extern u8 lbl_8027738C[4];
extern u8 lbl_802773A0[4];
extern u8 lbl_802773E8[4];
extern const gf32 lbl_8027A044;
extern const gf32 lbl_8027A0C4;
extern const gf32 lbl_8027A0C8;
extern const gf32 lbl_8027A0CC;
extern const gf32 lbl_8027A0D0;
extern const gf32 lbl_8027A0D4;
extern const gf32 lbl_8027A0D8;
extern const gf32 lbl_8027A0DC;
extern const gf32 lbl_8027A0E0;
extern const gf32 lbl_8027A0E4;
extern const gf32 lbl_8027A0E8;
extern const gf32 lbl_8027A0EC;
extern const gf32 lbl_8027A0F0;
extern const gf32 lbl_8027A0F4;
extern const gf32 lbl_8027A0F8;
extern const gf64 lbl_8027A100;
extern const gf64 lbl_8027A108;
extern const gf32 lbl_8027A110;
extern const gf64 lbl_8027A118;
extern const gf64 lbl_8027A120;
extern const gf32 lbl_8027A128;
extern const gf32 lbl_8027A12C;
extern const gf32 lbl_8027A130;
extern const gf32 lbl_8027A134;
extern const gf32 lbl_8027A138;
extern const gf32 lbl_8027A13C;
extern const gf32 lbl_8027A140;
extern const gf64 lbl_8027A148;
extern const gf32 lbl_8027A150;
extern const gf32 lbl_8027A154;
extern const gf64 lbl_8027A158;
extern const gf32 lbl_8027A160;
extern const gf64 lbl_8027A168;
extern const gf32 lbl_8027A170;
extern const gf32 lbl_8027A174;
extern const gf32 lbl_8027A178;
extern const gf32 lbl_8027A17C;
extern const gf32 lbl_8027A180;
extern const gf32 lbl_8027A184;
extern const gf32 lbl_8027A188;
extern const gf32 lbl_8027A18C;
extern const gf32 lbl_8027A190;
extern const gf32 lbl_8027A194;
extern const gf32 lbl_8027A1B8;
extern const gf32 lbl_8027A1BC;
extern const gf64 lbl_8027A1C0;
extern const gf64 lbl_8027A1C8;
extern const gf64 lbl_8027A1D0;
extern const gf64 lbl_8027A1D8;
extern const gf64 lbl_8027A1E0;
extern const gf64 lbl_8027A1E8;
extern const gf64 lbl_8027A1F0;
extern const gf64 lbl_8027A1F8;
extern const gf64 lbl_8027A200;
extern const gf32 lbl_8027A208;
extern const gf64 lbl_8027A210;
extern const gf64 lbl_8027A218;
extern const gf32 lbl_8027A220;
extern const gf32 lbl_8027A224;
extern const gf64 lbl_8027A228;
extern const gf32 lbl_8027A230;
extern const gf32 lbl_8027A234;
extern const gf64 lbl_8027A238;
extern const gf64 lbl_8027A240;
extern const gf64 lbl_8027A248;
extern const gf64 lbl_8027A400;
void memcpy();
void memset();
void sin();
void EFT_SEQ_Exec();
void fn_800F7F78();
void fn_800F857C();
void fn_800F862C();
void fn_800F87B8();
void EFT_MdlSetSeqTsk();
void EFT_SeqTskSetMem();
void fn_800F8CD4();
void EFT_SeqTskSet();
void fn_800F9A38();
void fn_800F9A78();
void fn_800F9C50();
void fn_800F9E50();
void fn_800F9F9C();
void fn_800FA0F0();
void fn_800FA740();
void fn_800FA944();
void fn_800FAAA4();
void fn_800FAC2C();
void fn_800FB3A0();
void fn_800FB3E0();
void fn_800FB6E0();
void fn_800FB8E0();
void fn_800FBA1C();
void fn_800FBBF4();
void fn_800FBFD8();
void fn_800FC160();
void fn_800FC6EC();
void fn_800FC72C();
void fn_800FC924();
void fn_800FCAFC();
void fn_800FCC48();
void fn_800FCDF4();
void fn_800FD038();
void fn_800FD1C0();
void fn_800FD98C();
void fn_800FD9CC();
void fn_800FDB5C();
void fn_800FDD5C();
void fn_800FDEA8();
void fn_800FDF70();
void fn_800FE060();
void fn_800FE1E8();
void fn_800FE898();
void fn_800FE8D8();
void fn_800FEB00();
void fn_800FECD8();
void fn_800FEE38();
void fn_800FEF38();
void fn_800FEFF0();
void fn_800FF178();
void fn_800FF810();
void fn_800FF850();
void fn_800FFAB8();
void fn_800FFCB8();
void fn_800FFE18();
void fn_800FFF18();
void fn_800FFFF8();
void fn_80100180();
void fn_8010094C();
void fn_8010098C();
void fn_80100C28();
void fn_80100E28();
void fn_80100F88();
void fn_80101088();
void fn_80101168();
void fn_801012F0();
void fn_8010197C();
void call_zz_80014968_2();
void fn_80101B08();
void fn_80101EC8();
void fn_801020C8();
void fn_801021DC();
void fn_80102600();
void fn_80102670();
void fn_80102704();
void fn_80102A28();
void fn_80103088();
void fn_8010335C();
void fn_801033B4();
void fn_80103484();

asm void EFT_SEQ_Exec() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    mr r25, r3
    beq lbl_800F7B60
    clrlwi. r0, r4, 31
    beq lbl_800F7ABC
    li r0, 0xf1
    li r3, 0x1
    stw r0, 0x4(r25)
    b lbl_800F7F64
lbl_800F7ABC:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_800F7B58
    lis r3, lbl_8022342C@ha
    addi r27, r3, lbl_8022342C@l
    lwz r0, 0x58(r27)
    cmpwi r0, 0x3e9
    bne lbl_800F7AF4
    lwz r0, 0x0(r25)
    rlwinm. r0, r0, 0, 30, 30
    bne lbl_800F7AF4
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r25)
    b lbl_800F7F64
lbl_800F7AF4:
    lis r3, lbl_8022342C@ha
    lwz r0, 0xc(r25)
    addi r3, r3, lbl_8022342C@l
    lwz r3, 0x54(r3)
    cmpw r3, r0
    bne lbl_800F7B58
    mr r28, r25
    li r29, 0x0
    li r26, 0x0
    b lbl_800F7B4C
lbl_800F7B1C:
    lwz r4, 0x10(r28)
    lwz r3, 0x58(r27)
    lwz r0, 0x78(r4)
    cmpw r3, r0
    bne lbl_800F7B44
    lwz r0, 0x5c(r4)
    stw r0, 0x60(r4)
    stw r26, 0x78(r4)
    stw r26, 0x70(r4)
    bl TskReciveMsg
lbl_800F7B44:
    addi r28, r28, 0x4
    addi r29, r29, 0x1
lbl_800F7B4C:
    lwz r0, 0x30(r25)
    cmpw r29, r0
    blt lbl_800F7B1C
lbl_800F7B58:
    li r3, 0x0
    b lbl_800F7F64
lbl_800F7B60:
    lwz r0, 0x4(r25)
    cmpwi r0, 0xf0
    beq lbl_800F7EE8
    bge lbl_800F7B88
    cmpwi r0, 0x1
    beq lbl_800F7B9C
    bge lbl_800F7F60
    cmpwi r0, 0x0
    bge lbl_800F7B94
    b lbl_800F7F60
lbl_800F7B88:
    cmpwi r0, 0xf2
    bge lbl_800F7F60
    b lbl_800F7EFC
lbl_800F7B94:
    li r0, 0x1
    stw r0, 0x4(r25)
lbl_800F7B9C:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_800F7BB4
    addi r3, r25, 0x58
    bl fn_800F7F78
lbl_800F7BB4:
    lis r4, lbl_802261D8@ha
    lis r3, lbl_80222FB0@ha
    mr r29, r25
    li r28, 0x0
    addi r30, r4, lbl_802261D8@l
    addi r31, r3, lbl_80222FB0@l
    b lbl_800F7DDC
lbl_800F7BD0:
    lha r0, 0x0(r31)
    lwz r27, 0x10(r29)
    cmpwi r0, 0x0
    lwz r26, 0x8(r25)
    bne lbl_800F7D9C
    lwz r3, 0x0(r25)
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_800F7CFC
    cmplwi r26, 0x0
    beq lbl_800F7CFC
    lwz r0, 0x0(r26)
    clrlwi. r0, r0, 31
    beq lbl_800F7CFC
    rlwinm r0, r3, 0, 28, 25
    stw r0, 0x0(r25)
    lwz r4, 0x0(r25)
    rlwinm. r0, r4, 0, 24, 24
    beq lbl_800F7C38
    lwz r3, 0x221c(r30)
    lwz r3, 0x3c(r3)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_800F7C38
    ori r0, r4, 0x10
    stw r0, 0x0(r25)
    b lbl_800F7D9C
lbl_800F7C38:
    rlwinm. r0, r4, 0, 22, 22
    beq lbl_800F7C5C
    lwz r0, lbl_802773E8(r13)
    clrlwi. r0, r0, 31
    beq lbl_800F7C5C
    lwz r0, 0x0(r25)
    ori r0, r0, 0x10
    stw r0, 0x0(r25)
    b lbl_800F7D9C
lbl_800F7C5C:
    mr r3, r26
    bl fn_8004F3F0
    cmpwi r3, 0x0
    beq lbl_800F7C7C
    lwz r0, 0x0(r25)
    ori r0, r0, 0x20
    stw r0, 0x0(r25)
    b lbl_800F7D9C
lbl_800F7C7C:
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_800F7CFC
    mr r3, r26
    bl fn_800E42F0
    cmpwi r3, 0x0
    beq lbl_800F7CAC
    lwz r0, 0x0(r25)
    ori r0, r0, 0x10
    stw r0, 0x0(r25)
    b lbl_800F7D9C
lbl_800F7CAC:
    lwz r0, 0x0(r25)
    rlwinm. r0, r0, 0, 20, 20
    bne lbl_800F7CE4
    mr r3, r26
    bl fn_800E4230
    cmpwi r3, 0x0
    beq lbl_800F7CE4
    lwz r0, 0x1c(r26)
    cmpwi r0, 0x12
    bne lbl_800F7EE8
    mr r3, r26
    li r4, 0x1
    bl fn_8011B624
    b lbl_800F7EE8
lbl_800F7CE4:
    lwz r3, 0x0(r25)
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_800F7CFC
    ori r0, r3, 0x10
    stw r0, 0x0(r25)
    b lbl_800F7D9C
lbl_800F7CFC:
    lwz r3, 0x0(r25)
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_800F7D38
    rlwinm r0, r3, 0, 26, 24
    stw r0, 0x0(r25)
    lwz r0, 0x86c(r26)
    cmpwi r0, 0x0
    bgt lbl_800F7D28
    lwz r0, 0x874(r26)
    cmpwi r0, 0x0
    ble lbl_800F7D38
lbl_800F7D28:
    lwz r0, 0x0(r25)
    ori r0, r0, 0x40
    stw r0, 0x0(r25)
    b lbl_800F7D9C
lbl_800F7D38:
    lwz r3, 0x70(r27)
    cmpwi r3, 0x0
    beq lbl_800F7D5C
    blt lbl_800F7D9C
    subi r0, r3, 0x1
    stw r0, 0x70(r27)
    lwz r0, 0x70(r27)
    cmpwi r0, 0x0
    bne lbl_800F7D9C
lbl_800F7D5C:
    lwz r5, 0x60(r27)
    cmplwi r5, 0x0
    beq lbl_800F7D9C
    lis r3, lbl_80212C40@ha
    addi r26, r3, lbl_80212C40@l
lbl_800F7D70:
    lwz r0, 0x0(r5)
    mr r3, r25
    mr r4, r27
    rlwinm r0, r0, 10, 22, 29
    lwzx r12, r26, r0
    mtctr r12
    bctrl
    mr. r5, r3
    beq lbl_800F7D9C
    stw r5, 0x60(r27)
    b lbl_800F7D70
lbl_800F7D9C:
    lwz r5, 0x74(r27)
    cmplwi r5, 0x0
    beq lbl_800F7DD4
    lis r3, lbl_80212C40@ha
    addi r26, r3, lbl_80212C40@l
lbl_800F7DB0:
    lwz r0, 0x0(r5)
    mr r3, r25
    mr r4, r27
    rlwinm r0, r0, 10, 22, 29
    lwzx r12, r26, r0
    mtctr r12
    bctrl
    mr. r5, r3
    bne lbl_800F7DB0
lbl_800F7DD4:
    addi r29, r29, 0x4
    addi r28, r28, 0x1
lbl_800F7DDC:
    lwz r0, 0x30(r25)
    cmpw r28, r0
    blt lbl_800F7BD0
    lwz r0, 0x0(r25)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_800F7E2C
    mr r4, r25
    li r5, 0x0
    b lbl_800F7E1C
lbl_800F7E00:
    lwz r3, 0x34(r4)
    addi r4, r4, 0x4
    addi r5, r5, 0x1
    lwz r3, 0x4(r3)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
lbl_800F7E1C:
    lwz r0, 0x54(r25)
    cmpw r5, r0
    blt lbl_800F7E00
    b lbl_800F7EDC
lbl_800F7E2C:
    li r3, 0x0
    bl fn_8004F2D8
    cmpwi r3, 0x0
    beq lbl_800F7E4C
    lwz r0, 0x0(r25)
    ori r0, r0, 0x1000
    stw r0, 0x0(r25)
    b lbl_800F7E58
lbl_800F7E4C:
    lwz r0, 0x0(r25)
    rlwinm r0, r0, 0, 20, 18
    stw r0, 0x0(r25)
lbl_800F7E58:
    mr r4, r25
    li r5, 0x0
    b lbl_800F7ED0
lbl_800F7E64:
    lwz r3, 0x34(r4)
    lwz r6, 0x4(r3)
    lwz r0, 0x0(r6)
    clrrwi r0, r0, 1
    stw r0, 0x0(r6)
    lwz r3, 0x34(r4)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_800F7E98
    lwz r0, 0x0(r6)
    ori r0, r0, 0x1
    stw r0, 0x0(r6)
    b lbl_800F7EC8
lbl_800F7E98:
    lwz r3, 0x0(r25)
    rlwinm. r0, r3, 0, 19, 19
    beq lbl_800F7EB4
    lwz r0, 0x0(r6)
    ori r0, r0, 0x80
    stw r0, 0x0(r6)
    b lbl_800F7EC8
lbl_800F7EB4:
    rlwinm. r0, r3, 0, 21, 21
    beq lbl_800F7EC8
    lwz r0, 0x0(r6)
    rlwinm r0, r0, 0, 25, 23
    stw r0, 0x0(r6)
lbl_800F7EC8:
    addi r4, r4, 0x4
    addi r5, r5, 0x1
lbl_800F7ED0:
    lwz r0, 0x54(r25)
    cmpw r5, r0
    blt lbl_800F7E64
lbl_800F7EDC:
    lwz r0, 0x4(r25)
    cmpwi r0, 0x1
    beq lbl_800F7F60
lbl_800F7EE8:
    lwz r0, 0x0(r25)
    clrlwi. r0, r0, 31
    bne lbl_800F7EFC
    mr r3, r25
    bl fn_800F862C
lbl_800F7EFC:
    lis r3, lbl_80212C40@ha
    mr r27, r25
    addi r26, r3, lbl_80212C40@l
    li r28, 0x0
    b lbl_800F7F4C
lbl_800F7F10:
    lwz r29, 0x10(r27)
    lwz r5, 0x7c(r29)
    cmplwi r5, 0x0
    beq lbl_800F7F44
lbl_800F7F20:
    lwz r0, 0x0(r5)
    mr r3, r25
    mr r4, r29
    rlwinm r0, r0, 10, 22, 29
    lwzx r12, r26, r0
    mtctr r12
    bctrl
    mr. r5, r3
    bne lbl_800F7F20
lbl_800F7F44:
    addi r27, r27, 0x4
    addi r28, r28, 0x1
lbl_800F7F4C:
    lwz r0, 0x30(r25)
    cmpw r28, r0
    blt lbl_800F7F10
    mr r3, r25
    bl fn_800F857C
lbl_800F7F60:
    li r3, 0x0
lbl_800F7F64:
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800F7F78() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    stw r29, 0x34(r1)
    lwz r30, 0x8(r3)
    b lbl_800F8554
lbl_800F7F98:
    lha r0, 0x0(r31)
    cmplwi r0, 0x9
    bgt lbl_800F8550
    lis r3, jumptable_80213270@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_80213270@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r3, 0x1c(r31)
    lfs f0, 0x10(r31)
    lfs f1, 0x0(r3)
    fadds f0, f1, f0
    stfs f0, 0x0(r3)
    lfs f1, 0x4(r3)
    lfs f0, 0x14(r31)
    fadds f0, f1, f0
    stfs f0, 0x4(r3)
    lfs f1, 0x8(r3)
    lfs f0, 0x18(r31)
    fadds f0, f1, f0
    stfs f0, 0x8(r3)
    lwz r3, 0x20(r31)
    subic. r0, r3, 0x1
    stw r0, 0x20(r31)
    bne lbl_800F8550
    lwz r4, 0x8(r31)
    subi r5, r31, 0x4
    lwz r3, 0xc(r31)
    stw r3, 0x8(r4)
    stw r4, 0x4(r3)
    lwz r3, lbl_80277380(r13)
    lwz r0, 0x0(r3)
    stw r0, -0x4(r31)
    stw r5, 0x0(r3)
    b lbl_800F8550
    lwz r4, 0x14(r31)
    lwz r0, 0x10(r31)
    lwz r3, 0x0(r4)
    add r0, r3, r0
    stw r0, 0x0(r4)
    lwz r3, 0x18(r31)
    subic. r0, r3, 0x1
    stw r0, 0x18(r31)
    bne lbl_800F8550
    lwz r4, 0x8(r31)
    subi r5, r31, 0x4
    lwz r3, 0xc(r31)
    stw r3, 0x8(r4)
    stw r4, 0x4(r3)
    lwz r3, lbl_80277380(r13)
    lwz r0, 0x0(r3)
    stw r0, -0x4(r31)
    stw r5, 0x0(r3)
    b lbl_800F8550
    lwz r3, 0x14(r31)
    lfs f0, 0x10(r31)
    lfs f1, 0x0(r3)
    fadds f0, f1, f0
    stfs f0, 0x0(r3)
    lwz r3, 0x18(r31)
    subic. r0, r3, 0x1
    stw r0, 0x18(r31)
    bne lbl_800F8550
    lwz r4, 0x8(r31)
    subi r5, r31, 0x4
    lwz r3, 0xc(r31)
    stw r3, 0x8(r4)
    stw r4, 0x4(r3)
    lwz r3, lbl_80277380(r13)
    lwz r0, 0x0(r3)
    stw r0, -0x4(r31)
    stw r5, 0x0(r3)
    b lbl_800F8550
    lwz r4, 0x18(r31)
    lwz r0, 0x10(r31)
    lwz r3, 0x0(r4)
    add r0, r3, r0
    stw r0, 0x0(r4)
    lwz r3, 0x10(r31)
    lwz r0, 0x14(r31)
    add r0, r3, r0
    stw r0, 0x10(r31)
    lwz r3, 0x1c(r31)
    subic. r0, r3, 0x1
    stw r0, 0x1c(r31)
    bne lbl_800F8550
    lwz r4, 0x8(r31)
    subi r5, r31, 0x4
    lwz r3, 0xc(r31)
    stw r3, 0x8(r4)
    stw r4, 0x4(r3)
    lwz r3, lbl_80277380(r13)
    lwz r0, 0x0(r3)
    stw r0, -0x4(r31)
    stw r5, 0x0(r3)
    b lbl_800F8550
    lwz r3, 0x18(r31)
    lfs f0, 0x10(r31)
    lfs f1, 0x0(r3)
    fadds f0, f1, f0
    stfs f0, 0x0(r3)
    lfs f1, 0x10(r31)
    lfs f0, 0x14(r31)
    fadds f0, f1, f0
    stfs f0, 0x10(r31)
    lwz r3, 0x1c(r31)
    subic. r0, r3, 0x1
    stw r0, 0x1c(r31)
    bne lbl_800F8550
    lwz r4, 0x8(r31)
    subi r5, r31, 0x4
    lwz r3, 0xc(r31)
    stw r3, 0x8(r4)
    stw r4, 0x4(r3)
    lwz r3, lbl_80277380(r13)
    lwz r0, 0x0(r3)
    stw r0, -0x4(r31)
    stw r5, 0x0(r3)
    b lbl_800F8550
    lwz r3, 0x28(r31)
    lfs f0, 0x10(r31)
    lfs f1, 0x0(r3)
    fadds f0, f1, f0
    stfs f0, 0x0(r3)
    lfs f1, 0x4(r3)
    lfs f0, 0x14(r31)
    fadds f0, f1, f0
    stfs f0, 0x4(r3)
    lfs f1, 0x8(r3)
    lfs f0, 0x18(r31)
    fadds f0, f1, f0
    stfs f0, 0x8(r3)
    lfs f1, 0x10(r31)
    lfs f0, 0x1c(r31)
    fadds f0, f1, f0
    stfs f0, 0x10(r31)
    lfs f1, 0x14(r31)
    lfs f0, 0x20(r31)
    fadds f0, f1, f0
    stfs f0, 0x14(r31)
    lfs f1, 0x18(r31)
    lfs f0, 0x24(r31)
    fadds f0, f1, f0
    stfs f0, 0x18(r31)
    lwz r3, 0x2c(r31)
    subic. r0, r3, 0x1
    stw r0, 0x2c(r31)
    bne lbl_800F8550
    lwz r4, 0x8(r31)
    subi r5, r31, 0x4
    lwz r3, 0xc(r31)
    stw r3, 0x8(r4)
    stw r4, 0x4(r3)
    lwz r3, lbl_80277380(r13)
    lwz r0, 0x0(r3)
    stw r0, -0x4(r31)
    stw r5, 0x0(r3)
    b lbl_800F8550
    lfs f1, 0x10(r31)
    lfs f0, 0x20(r31)
    fadds f0, f1, f0
    stfs f0, 0x10(r31)
    lfs f1, 0x14(r31)
    lfs f0, 0x24(r31)
    fadds f0, f1, f0
    stfs f0, 0x14(r31)
    lfs f1, 0x18(r31)
    lfs f0, 0x28(r31)
    fadds f0, f1, f0
    stfs f0, 0x18(r31)
    lfs f1, 0x1c(r31)
    lfs f0, 0x2c(r31)
    fadds f0, f1, f0
    stfs f0, 0x1c(r31)
    lfs f0, 0x10(r31)
    lwz r3, 0x30(r31)
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x0(r3)
    lfs f0, 0x14(r31)
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
    stb r0, 0x1(r3)
    lfs f0, 0x18(r31)
    fctiwz f0, f0
    stfd f0, 0x18(r1)
    lwz r0, 0x1c(r1)
    stb r0, 0x2(r3)
    lfs f0, 0x1c(r31)
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r0, 0x24(r1)
    stb r0, 0x3(r3)
    lwz r3, 0x34(r31)
    subic. r0, r3, 0x1
    stw r0, 0x34(r31)
    bne lbl_800F8550
    lwz r4, 0x8(r31)
    subi r5, r31, 0x4
    lwz r3, 0xc(r31)
    stw r3, 0x8(r4)
    stw r4, 0x4(r3)
    lwz r3, lbl_80277380(r13)
    lwz r0, 0x0(r3)
    stw r0, -0x4(r31)
    stw r5, 0x0(r3)
    b lbl_800F8550
    lwz r3, 0x20(r31)
    lwz r0, 0x24(r31)
    add r0, r3, r0
    stw r0, 0x20(r31)
    lwz r3, 0x24(r31)
    lwz r0, 0x28(r31)
    add r0, r3, r0
    stw r0, 0x24(r31)
    lwz r3, 0x20(r31)
    lwz r4, lbl_8027703C(r13)
    addi r0, r3, 0x2
    lfs f2, 0x1c(r31)
    srawi r3, r0, 2
    lfs f0, 0x10(r31)
    addi r0, r3, 0x1000
    lwz r3, 0x2c(r31)
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r4, r0
    fmadds f0, f2, f1, f0
    stfs f0, 0xc(r3)
    lwz r3, 0x20(r31)
    lwz r4, lbl_8027703C(r13)
    addi r0, r3, 0x2
    lfs f2, 0x1c(r31)
    rlwinm r0, r0, 0, 16, 29
    lfs f0, 0x18(r31)
    lfsx f1, r4, r0
    lwz r3, 0x2c(r31)
    fmadds f0, f2, f1, f0
    stfs f0, 0x2c(r3)
    lwz r3, 0x30(r31)
    subic. r0, r3, 0x1
    stw r0, 0x30(r31)
    bne lbl_800F8550
    lwz r4, 0x8(r31)
    subi r5, r31, 0x4
    lwz r3, 0xc(r31)
    stw r3, 0x8(r4)
    stw r4, 0x4(r3)
    lwz r3, lbl_80277380(r13)
    lwz r0, 0x0(r3)
    stw r0, -0x4(r31)
    stw r5, 0x0(r3)
    b lbl_800F8550
    lwz r3, 0x28(r31)
    lfs f0, 0x10(r31)
    lfs f1, 0xc(r3)
    fadds f0, f1, f0
    stfs f0, 0xc(r3)
    lfs f1, 0x1c(r3)
    lfs f0, 0x14(r31)
    fadds f0, f1, f0
    stfs f0, 0x1c(r3)
    lfs f1, 0x2c(r3)
    lfs f0, 0x18(r31)
    fadds f0, f1, f0
    stfs f0, 0x2c(r3)
    lfs f1, 0x10(r31)
    lfs f0, 0x1c(r31)
    fadds f0, f1, f0
    stfs f0, 0x10(r31)
    lfs f1, 0x14(r31)
    lfs f0, 0x20(r31)
    fadds f0, f1, f0
    stfs f0, 0x14(r31)
    lfs f1, 0x18(r31)
    lfs f0, 0x24(r31)
    fadds f0, f1, f0
    stfs f0, 0x18(r31)
    lwz r3, 0x2c(r31)
    subic. r0, r3, 0x1
    stw r0, 0x2c(r31)
    bne lbl_800F8550
    lwz r4, 0x8(r31)
    subi r5, r31, 0x4
    lwz r3, 0xc(r31)
    stw r3, 0x8(r4)
    stw r4, 0x4(r3)
    lwz r3, lbl_80277380(r13)
    lwz r0, 0x0(r3)
    stw r0, -0x4(r31)
    stw r5, 0x0(r3)
    b lbl_800F8550
    lwz r3, 0x40(r31)
    lfs f0, 0x28(r31)
    lfs f1, 0xc(r3)
    fadds f0, f1, f0
    stfs f0, 0xc(r3)
    lfs f1, 0x1c(r3)
    lfs f0, 0x2c(r31)
    fadds f0, f1, f0
    stfs f0, 0x1c(r3)
    lfs f1, 0x2c(r3)
    lfs f0, 0x30(r31)
    fadds f0, f1, f0
    stfs f0, 0x2c(r3)
    lfs f1, 0x28(r31)
    lfs f0, 0x34(r31)
    fadds f0, f1, f0
    stfs f0, 0x28(r31)
    lfs f1, 0x2c(r31)
    lfs f0, 0x38(r31)
    fadds f0, f1, f0
    stfs f0, 0x2c(r31)
    lfs f1, 0x30(r31)
    lfs f0, 0x3c(r31)
    fadds f0, f1, f0
    stfs f0, 0x30(r31)
    lfs f1, 0x2c(r31)
    lfs f0, 0x20(r31)
    fsubs f0, f1, f0
    stfs f0, 0x2c(r31)
    lwz r3, 0x40(r31)
    lfs f1, 0x18(r31)
    lfs f0, 0x1c(r3)
    lfs f2, 0x1c(r31)
    fsubs f0, f0, f1
    fcmpo cr0, f0, f2
    bge lbl_800F851C
    fadds f1, f2, f1
    lfs f0, lbl_8027A044(r2)
    stfs f1, 0x1c(r3)
    lfs f1, 0x2c(r31)
    fcmpo cr0, f1, f0
    bge lbl_800F84E4
    lfs f0, 0x24(r31)
    fneg f0, f0
    fmuls f0, f1, f0
    stfs f0, 0x2c(r31)
lbl_800F84E4:
    lwz r5, 0x14(r31)
    cmplwi r5, 0x0
    beq lbl_800F851C
    lis r3, lbl_80212C40@ha
    addi r29, r3, lbl_80212C40@l
lbl_800F84F8:
    lwz r0, 0x0(r5)
    lwz r4, 0x10(r31)
    rlwinm r0, r0, 10, 22, 29
    lwzx r12, r29, r0
    lwz r3, 0x64(r4)
    mtctr r12
    bctrl
    mr. r5, r3
    bne lbl_800F84F8
lbl_800F851C:
    lwz r3, 0x44(r31)
    subic. r0, r3, 0x1
    stw r0, 0x44(r31)
    bne lbl_800F8550
    lwz r4, 0x8(r31)
    subi r5, r31, 0x4
    lwz r3, 0xc(r31)
    stw r3, 0x8(r4)
    stw r4, 0x4(r3)
    lwz r3, lbl_80277380(r13)
    lwz r0, 0x0(r3)
    stw r0, -0x4(r31)
    stw r5, 0x0(r3)
lbl_800F8550:
    lwz r30, 0x8(r30)
lbl_800F8554:
    lwz r31, 0x0(r30)
    cmplwi r31, 0x1
    bne lbl_800F7F98
    lwz r0, 0x44(r1)
    lwz r31, 0x3c(r1)
    lwz r30, 0x38(r1)
    lwz r29, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void fn_800F857C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r6, 0x60(r3)
    b lbl_800F85A4
lbl_800F8590:
    lwz r5, lbl_80277380(r13)
    lwz r0, 0x0(r5)
    stwu r0, -0x4(r4)
    stw r4, 0x0(r5)
    lwz r6, 0x8(r6)
lbl_800F85A4:
    lwz r4, 0x0(r6)
    cmplwi r4, 0x1
    bne lbl_800F8590
    mr r5, r3
    li r7, 0x0
    b lbl_800F85D8
lbl_800F85BC:
    lwz r6, lbl_80277388(r13)
    addi r7, r7, 0x1
    lwz r4, 0x10(r5)
    addi r5, r5, 0x4
    lwz r0, 0x0(r6)
    stwu r0, -0x4(r4)
    stw r4, 0x0(r6)
lbl_800F85D8:
    lwz r0, 0x30(r3)
    cmpw r7, r0
    blt lbl_800F85BC
    mr r5, r3
    li r7, 0x0
    b lbl_800F860C
lbl_800F85F0:
    lwz r6, lbl_80277384(r13)
    addi r7, r7, 0x1
    lwz r4, 0x34(r5)
    addi r5, r5, 0x4
    lwz r0, 0x0(r6)
    stwu r0, -0x4(r4)
    stw r4, 0x0(r6)
lbl_800F860C:
    lwz r0, 0x54(r3)
    cmpw r7, r0
    blt lbl_800F85F0
    bl TskFree
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800F862C() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r22, 0x8(r1)
    mr r25, r3
    li r27, 0x0
    mr r28, r25
    b lbl_800F872C
lbl_800F864C:
    lwz r3, 0x34(r28)
    cmplwi r3, 0x0
    beq lbl_800F8724
    lwz r4, 0x0(r3)
    clrlwi. r0, r4, 30
    beq lbl_800F8724
    lwz r3, 0x8(r3)
    clrlwi r30, r4, 31
    rlwinm r29, r4, 0, 30, 30
    lwz r3, 0x38(r3)
    subi r26, r3, 0x1
    mulli r31, r26, 0xb4
    b lbl_800F871C
lbl_800F8680:
    lwz r3, 0x34(r28)
    cmpwi r30, 0x0
    addi r0, r31, 0xb0
    lwz r4, 0x8(r3)
    lwz r3, 0x4(r3)
    lwz r4, 0x3c(r4)
    lwz r3, 0x3c(r3)
    lwzx r23, r4, r0
    lwzx r24, r3, r0
    beq lbl_800F86E4
    mr r22, r24
    b lbl_800F86DC
lbl_800F86B0:
    lwz r3, 0x8(r22)
    li r5, 0x14
    lwz r4, 0x8(r23)
    lwz r3, 0xc(r3)
    lwz r4, 0xc(r4)
    bl memcpy
    lwz r4, 0x8(r23)
    lwz r3, 0x8(r22)
    lwz r0, 0x4(r4)
    stw r0, 0x4(r3)
    lwz r22, 0x4(r22)
lbl_800F86DC:
    cmplwi r22, 0x0
    bne lbl_800F86B0
lbl_800F86E4:
    cmpwi r29, 0x0
    beq lbl_800F8714
    b lbl_800F870C
lbl_800F86F0:
    lwz r3, 0x8(r24)
    li r5, 0xc
    lwz r4, 0x8(r23)
    lwz r3, 0x10(r3)
    lwz r4, 0x10(r4)
    bl memcpy
    lwz r24, 0x4(r24)
lbl_800F870C:
    cmplwi r24, 0x0
    bne lbl_800F86F0
lbl_800F8714:
    subi r31, r31, 0xb4
    subi r26, r26, 0x1
lbl_800F871C:
    cmpwi r26, 0x0
    bge lbl_800F8680
lbl_800F8724:
    addi r28, r28, 0x4
    addi r27, r27, 0x1
lbl_800F872C:
    lwz r0, 0x54(r25)
    cmpw r27, r0
    blt lbl_800F864C
    mr r26, r25
    li r27, 0x0
    b lbl_800F8798
lbl_800F8744:
    lwz r3, 0x34(r26)
    cmplwi r3, 0x0
    beq lbl_800F8790
    lwz r3, 0x4(r3)
    lwz r3, 0x30(r3)
    lbz r0, 0x3(r3)
    cmplwi r0, 0xff
    beq lbl_800F8768
    bl fn_801D87D0
lbl_800F8768:
    lwz r3, 0x34(r26)
    lwz r3, 0x4(r3)
    lwz r0, 0x0(r3)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r3)
    lwz r3, 0x34(r26)
    lwz r3, 0x4(r3)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
lbl_800F8790:
    addi r26, r26, 0x4
    addi r27, r27, 0x1
lbl_800F8798:
    lwz r0, 0x54(r25)
    cmpw r27, r0
    blt lbl_800F8744
    lmw r22, 0x8(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800F87B8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    mr r30, r5
    stw r29, 0x14(r1)
    mr r29, r4
    lwz r0, 0x54(r3)
    cmplw r30, r0
    blt lbl_800F87F0
    li r3, 0x0
    b lbl_800F8904
lbl_800F87F0:
    mr r3, r29
    li r4, 0x0
    bl fn_8006BE8C
    cmplwi r3, 0x0
    beq lbl_800F885C
    slwi r0, r30, 2
    lis r4, 0x1
    add r7, r31, r0
    li r6, 0x0
    lwz r5, 0x34(r7)
    addi r0, r4, 0x1
    stw r6, 0x0(r5)
    lwz r4, 0x34(r7)
    stw r3, 0x4(r4)
    lwz r4, 0x34(r7)
    stw r29, 0x8(r4)
    lwz r4, 0x0(r3)
    and r0, r4, r0
    stw r0, 0x0(r3)
    lwz r0, 0x4(r3)
    clrlwi r0, r0, 8
    stw r0, 0x4(r3)
    lwz r0, 0x0(r3)
    oris r0, r0, 0x2
    stw r0, 0x0(r3)
    li r3, 0x1
    b lbl_800F8904
lbl_800F885C:
    mr r4, r31
    li r6, 0x0
    b lbl_800F8884
lbl_800F8868:
    lwz r5, lbl_80277388(r13)
    addi r6, r6, 0x1
    lwz r3, 0x10(r4)
    addi r4, r4, 0x4
    lwz r0, 0x0(r5)
    stwu r0, -0x4(r3)
    stw r3, 0x0(r5)
lbl_800F8884:
    lwz r0, 0x30(r31)
    cmpw r6, r0
    blt lbl_800F8868
    mr r4, r31
    li r6, 0x0
    b lbl_800F88EC
lbl_800F889C:
    lwz r3, 0x34(r4)
    lwz r0, 0x0(r3)
    cmpwi r0, 0x0
    beq lbl_800F88D0
    lwz r3, 0x4(r3)
    lwz r0, 0x0(r3)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r3)
    lwz r3, 0x34(r4)
    lwz r3, 0x4(r3)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
lbl_800F88D0:
    lwz r5, lbl_80277384(r13)
    addi r6, r6, 0x1
    lwz r3, 0x34(r4)
    addi r4, r4, 0x4
    lwz r0, 0x0(r5)
    stwu r0, -0x4(r3)
    stw r3, 0x0(r5)
lbl_800F88EC:
    lwz r0, 0x54(r31)
    cmpw r6, r0
    blt lbl_800F889C
    mr r3, r31
    bl TskFree
    li r3, 0x0
lbl_800F8904:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void EFT_MdlSetSeqTsk() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r28, r5
    mr r30, r3
    mr r27, r4
    lwz r0, 0x54(r3)
    cmplw r28, r0
    blt lbl_800F8950
    li r3, 0x0
    b lbl_800F8AB0
lbl_800F8950:
    mr r3, r27
    li r4, -0x1
    bl fn_8006BE8C
    mr. r31, r3
    beq lbl_800F8A08
    slwi r0, r28, 2
    li r29, 0x0
    add r5, r30, r0
    lis r3, lbl_80212C00@ha
    lwz r4, 0x34(r5)
    addi r30, r3, lbl_80212C00@l
    li r28, 0x0
    stw r29, 0x0(r4)
    lwz r3, 0x34(r5)
    stw r31, 0x4(r3)
    lwz r3, 0x34(r5)
    stw r27, 0x8(r3)
    b lbl_800F89C8
lbl_800F8998:
    lwz r0, 0x3c(r31)
    addi r3, r29, 0x4
    mr r4, r30
    li r5, 0x40
    add r3, r0, r3
    bl memcpy
    lwz r0, 0x3c(r31)
    addi r3, r29, 0x74
    add r3, r0, r3
    bl PSMTXIdentity
    addi r29, r29, 0xb4
    addi r28, r28, 0x1
lbl_800F89C8:
    lwz r0, 0x38(r31)
    cmpw r28, r0
    blt lbl_800F8998
    lis r3, 0x1
    lwz r4, 0x0(r31)
    addi r0, r3, 0x1
    li r3, 0x1
    and r0, r4, r0
    stw r0, 0x0(r31)
    lwz r0, 0x4(r31)
    clrlwi r0, r0, 8
    stw r0, 0x4(r31)
    lwz r0, 0x0(r31)
    oris r0, r0, 0x2
    stw r0, 0x0(r31)
    b lbl_800F8AB0
lbl_800F8A08:
    mr r4, r30
    li r6, 0x0
    b lbl_800F8A30
lbl_800F8A14:
    lwz r5, lbl_80277388(r13)
    addi r6, r6, 0x1
    lwz r3, 0x10(r4)
    addi r4, r4, 0x4
    lwz r0, 0x0(r5)
    stwu r0, -0x4(r3)
    stw r3, 0x0(r5)
lbl_800F8A30:
    lwz r0, 0x30(r30)
    cmpw r6, r0
    blt lbl_800F8A14
    mr r4, r30
    li r6, 0x0
    b lbl_800F8A98
lbl_800F8A48:
    lwz r3, 0x34(r4)
    lwz r0, 0x0(r3)
    cmpwi r0, 0x0
    beq lbl_800F8A7C
    lwz r3, 0x4(r3)
    lwz r0, 0x0(r3)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r3)
    lwz r3, 0x34(r4)
    lwz r3, 0x4(r3)
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
lbl_800F8A7C:
    lwz r5, lbl_80277384(r13)
    addi r6, r6, 0x1
    lwz r3, 0x34(r4)
    addi r4, r4, 0x4
    lwz r0, 0x0(r5)
    stwu r0, -0x4(r3)
    stw r3, 0x0(r5)
lbl_800F8A98:
    lwz r0, 0x54(r30)
    cmpw r6, r0
    blt lbl_800F8A48
    mr r3, r30
    bl TskFree
    li r3, 0x0
lbl_800F8AB0:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void EFT_SeqTskSetMem() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r26, r4
    cmpwi r26, 0x8
    mr r29, r3
    mr r30, r5
    ble lbl_800F8AF0
    li r3, 0x0
    b lbl_800F8CC0
lbl_800F8AF0:
    cmpwi r30, 0x8
    ble lbl_800F8B00
    li r3, 0x0
    b lbl_800F8CC0
lbl_800F8B00:
    lis r3, EFT_SEQ_Exec@ha
    lwz r5, lbl_8027738C(r13)
    addi r4, r3, EFT_SEQ_Exec@l
    mr r3, r6
    bl fn_80014F24
    mr. r31, r3
    bne lbl_800F8B24
    li r3, 0x0
    b lbl_800F8CC0
lbl_800F8B24:
    li r4, 0x0
    li r5, 0x70
    bl memset
    mr r27, r31
    addi r28, r26, 0x1
    li r26, 0x0
    b lbl_800F8B9C
lbl_800F8B40:
    lwz r4, lbl_80277388(r13)
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    bne lbl_800F8B58
    li r3, 0x0
    b lbl_800F8B64
lbl_800F8B58:
    lwz r0, 0x0(r3)
    addi r3, r3, 0x4
    stw r0, 0x0(r4)
lbl_800F8B64:
    cmplwi r3, 0x0
    stw r3, 0x10(r27)
    beq lbl_800F8C4C
    lwz r3, 0x10(r27)
    li r4, 0x0
    li r5, 0x80
    bl memset
    lwz r3, 0x10(r27)
    addi r27, r27, 0x4
    addi r26, r26, 0x1
    stw r31, 0x64(r3)
    lwz r3, 0x30(r31)
    addi r0, r3, 0x1
    stw r0, 0x30(r31)
lbl_800F8B9C:
    cmpw r26, r28
    blt lbl_800F8B40
    lwz r3, 0x10(r31)
    mr r4, r31
    li r6, 0x0
    stw r29, 0x60(r3)
    mtctr r30
    cmpwi r30, 0x0
    ble lbl_800F8C14
lbl_800F8BC0:
    lwz r5, lbl_80277384(r13)
    lwz r3, 0x0(r5)
    cmplwi r3, 0x0
    bne lbl_800F8BD8
    li r3, 0x0
    b lbl_800F8BE4
lbl_800F8BD8:
    lwz r0, 0x0(r3)
    addi r3, r3, 0x4
    stw r0, 0x0(r5)
lbl_800F8BE4:
    cmplwi r3, 0x0
    stw r3, 0x34(r4)
    beq lbl_800F8C4C
    lwz r3, 0x54(r31)
    addi r0, r3, 0x1
    stw r0, 0x54(r31)
    lwz r3, 0x34(r4)
    stw r6, 0x0(r3)
    lwz r3, 0x34(r4)
    addi r4, r4, 0x4
    stw r6, 0xc(r3)
    bdnz lbl_800F8BC0
lbl_800F8C14:
    li r6, 0x0
    li r5, 0x1
    stw r6, 0x0(r31)
    addi r4, r31, 0x58
    addi r0, r31, 0x64
    mr r3, r31
    stw r6, 0x4(r31)
    stw r5, 0x58(r31)
    stw r4, 0x5c(r31)
    stw r4, 0x60(r31)
    stw r5, 0x64(r31)
    stw r0, 0x68(r31)
    stw r0, 0x6c(r31)
    b lbl_800F8CC0
lbl_800F8C4C:
    mr r4, r31
    li r6, 0x0
    b lbl_800F8C74
lbl_800F8C58:
    lwz r5, lbl_80277388(r13)
    addi r6, r6, 0x1
    lwz r3, 0x10(r4)
    addi r4, r4, 0x4
    lwz r0, 0x0(r5)
    stwu r0, -0x4(r3)
    stw r3, 0x0(r5)
lbl_800F8C74:
    lwz r0, 0x30(r31)
    cmpw r6, r0
    blt lbl_800F8C58
    mr r4, r31
    li r6, 0x0
    b lbl_800F8CA8
lbl_800F8C8C:
    lwz r5, lbl_80277384(r13)
    addi r6, r6, 0x1
    lwz r3, 0x34(r4)
    addi r4, r4, 0x4
    lwz r0, 0x0(r5)
    stwu r0, -0x4(r3)
    stw r3, 0x0(r5)
lbl_800F8CA8:
    lwz r0, 0x54(r31)
    cmpw r6, r0
    blt lbl_800F8C8C
    mr r3, r31
    bl TskFree
    li r3, 0x0
lbl_800F8CC0:
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800F8CD4() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stmw r23, 0x2c(r1)
    mr r26, r5
    cmpwi r26, 0x8
    mr r24, r3
    mr r25, r4
    mr r27, r6
    mr r28, r7
    ble lbl_800F8D08
    li r3, 0x0
    b lbl_800F9344
lbl_800F8D08:
    cmpwi r27, 0x8
    ble lbl_800F8D18
    li r3, 0x0
    b lbl_800F9344
lbl_800F8D18:
    addi r30, r1, 0x8
    lis r3, 0x1
    mr r31, r30
    li r29, 0x0
    addi r23, r3, 0x1
    b lbl_800F8E68
lbl_800F8D30:
    mr r3, r24
    li r4, 0x0
    bl fn_8006BE8C
    cmplwi r3, 0x0
    stw r3, 0x0(r31)
    bne lbl_800F8E30
    subic. r29, r29, 0x1
    addi r5, r1, 0x8
    slwi r0, r29, 2
    addi r3, r29, 0x1
    add r5, r5, r0
    blt lbl_800F8E28
    srwi. r0, r3, 2
    mtctr r0
    beq lbl_800F8DFC
lbl_800F8D6C:
    lwz r4, 0x0(r5)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x0(r5)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, -0x4(r5)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, -0x4(r5)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, -0x8(r5)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, -0x8(r5)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, -0xc(r5)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, -0xc(r5)
    subi r5, r5, 0x10
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    bdnz lbl_800F8D6C
    andi. r3, r3, 0x3
    beq lbl_800F8E28
lbl_800F8DFC:
    mtctr r3
lbl_800F8E00:
    lwz r4, 0x0(r5)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x0(r5)
    subi r5, r5, 0x4
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    bdnz lbl_800F8E00
lbl_800F8E28:
    li r3, 0x0
    b lbl_800F9344
lbl_800F8E30:
    lwz r3, 0x0(r31)
    addi r29, r29, 0x1
    lwz r0, 0x0(r3)
    and r0, r0, r23
    stw r0, 0x0(r3)
    lwz r3, 0x0(r31)
    lwz r0, 0x4(r3)
    clrlwi r0, r0, 8
    stw r0, 0x4(r3)
    lwz r3, 0x0(r31)
    addi r31, r31, 0x4
    lwz r0, 0x0(r3)
    oris r0, r0, 0x2
    stw r0, 0x0(r3)
lbl_800F8E68:
    cmpw r29, r27
    blt lbl_800F8D30
    lis r3, EFT_SEQ_Exec@ha
    lwz r5, lbl_8027738C(r13)
    addi r4, r3, EFT_SEQ_Exec@l
    mr r3, r28
    bl fn_80014F24
    mr. r31, r3
    bne lbl_800F9010
    cmpwi r27, 0x0
    li r3, 0x0
    ble lbl_800F9008
    cmpwi r27, 0x8
    subi r4, r27, 0x8
    ble lbl_800F8FC4
    addi r0, r4, 0x7
    srwi r0, r0, 3
    mtctr r0
    cmpwi r4, 0x0
    ble lbl_800F8FC4
lbl_800F8EB8:
    lwz r4, 0x0(r30)
    addi r3, r3, 0x8
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x0(r30)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0x4(r30)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x4(r30)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0x8(r30)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x8(r30)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0xc(r30)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0xc(r30)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0x10(r30)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x10(r30)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0x14(r30)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x14(r30)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0x18(r30)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x18(r30)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0x1c(r30)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x1c(r30)
    addi r30, r30, 0x20
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    bdnz lbl_800F8EB8
lbl_800F8FC4:
    slwi r4, r3, 2
    addi r5, r1, 0x8
    subf r0, r3, r27
    add r5, r5, r4
    mtctr r0
    cmpw r3, r27
    bge lbl_800F9008
lbl_800F8FE0:
    lwz r3, 0x0(r5)
    lwz r0, 0x0(r3)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r3)
    lwz r3, 0x0(r5)
    addi r5, r5, 0x4
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
    bdnz lbl_800F8FE0
lbl_800F9008:
    li r3, 0x0
    b lbl_800F9344
lbl_800F9010:
    li r4, 0x0
    li r5, 0x70
    bl memset
    mr r23, r31
    addi r26, r26, 0x1
    li r28, 0x0
    b lbl_800F9088
lbl_800F902C:
    lwz r4, lbl_80277388(r13)
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    bne lbl_800F9044
    li r3, 0x0
    b lbl_800F9050
lbl_800F9044:
    lwz r0, 0x0(r3)
    addi r3, r3, 0x4
    stw r0, 0x0(r4)
lbl_800F9050:
    cmplwi r3, 0x0
    stw r3, 0x10(r23)
    beq lbl_800F9154
    lwz r3, 0x10(r23)
    li r4, 0x0
    li r5, 0x80
    bl memset
    lwz r3, 0x10(r23)
    addi r23, r23, 0x4
    addi r28, r28, 0x1
    stw r31, 0x64(r3)
    lwz r3, 0x30(r31)
    addi r0, r3, 0x1
    stw r0, 0x30(r31)
lbl_800F9088:
    cmpw r28, r26
    blt lbl_800F902C
    lwz r3, 0x10(r31)
    mr r5, r31
    mr r6, r30
    stw r25, 0x60(r3)
    mtctr r27
    cmpwi r27, 0x0
    ble lbl_800F911C
lbl_800F90AC:
    lwz r4, lbl_80277384(r13)
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    bne lbl_800F90C4
    li r3, 0x0
    b lbl_800F90D0
lbl_800F90C4:
    lwz r0, 0x0(r3)
    addi r3, r3, 0x4
    stw r0, 0x0(r4)
lbl_800F90D0:
    cmplwi r3, 0x0
    stw r3, 0x34(r5)
    beq lbl_800F9154
    lwz r3, 0x54(r31)
    li r4, 0x0
    addi r0, r3, 0x1
    stw r0, 0x54(r31)
    lwz r3, 0x34(r5)
    stw r4, 0x0(r3)
    lwz r0, 0x0(r6)
    addi r6, r6, 0x4
    lwz r3, 0x34(r5)
    stw r0, 0x4(r3)
    lwz r3, 0x34(r5)
    stw r24, 0x8(r3)
    lwz r3, 0x34(r5)
    addi r5, r5, 0x4
    stw r4, 0xc(r3)
    bdnz lbl_800F90AC
lbl_800F911C:
    li r6, 0x0
    li r5, 0x1
    stw r6, 0x0(r31)
    addi r4, r31, 0x58
    addi r0, r31, 0x64
    mr r3, r31
    stw r6, 0x4(r31)
    stw r5, 0x58(r31)
    stw r4, 0x5c(r31)
    stw r4, 0x60(r31)
    stw r5, 0x64(r31)
    stw r0, 0x68(r31)
    stw r0, 0x6c(r31)
    b lbl_800F9344
lbl_800F9154:
    mr r4, r31
    li r6, 0x0
    b lbl_800F917C
lbl_800F9160:
    lwz r5, lbl_80277388(r13)
    addi r6, r6, 0x1
    lwz r3, 0x10(r4)
    addi r4, r4, 0x4
    lwz r0, 0x0(r5)
    stwu r0, -0x4(r3)
    stw r3, 0x0(r5)
lbl_800F917C:
    lwz r0, 0x30(r31)
    cmpw r6, r0
    blt lbl_800F9160
    mr r4, r31
    li r6, 0x0
    b lbl_800F91B0
lbl_800F9194:
    lwz r5, lbl_80277384(r13)
    addi r6, r6, 0x1
    lwz r3, 0x34(r4)
    addi r4, r4, 0x4
    lwz r0, 0x0(r5)
    stwu r0, -0x4(r3)
    stw r3, 0x0(r5)
lbl_800F91B0:
    lwz r0, 0x54(r31)
    cmpw r6, r0
    blt lbl_800F9194
    cmpwi r27, 0x0
    li r3, 0x0
    ble lbl_800F9338
    cmpwi r27, 0x8
    subi r4, r27, 0x8
    ble lbl_800F92F4
    addi r0, r4, 0x7
    srwi r0, r0, 3
    mtctr r0
    cmpwi r4, 0x0
    ble lbl_800F92F4
lbl_800F91E8:
    lwz r4, 0x0(r30)
    addi r3, r3, 0x8
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x0(r30)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0x4(r30)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x4(r30)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0x8(r30)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x8(r30)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0xc(r30)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0xc(r30)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0x10(r30)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x10(r30)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0x14(r30)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x14(r30)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0x18(r30)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x18(r30)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0x1c(r30)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x1c(r30)
    addi r30, r30, 0x20
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    bdnz lbl_800F91E8
lbl_800F92F4:
    slwi r4, r3, 2
    addi r5, r1, 0x8
    subf r0, r3, r27
    add r5, r5, r4
    mtctr r0
    cmpw r3, r27
    bge lbl_800F9338
lbl_800F9310:
    lwz r3, 0x0(r5)
    lwz r0, 0x0(r3)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r3)
    lwz r3, 0x0(r5)
    addi r5, r5, 0x4
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
    bdnz lbl_800F9310
lbl_800F9338:
    mr r3, r31
    bl TskFree
    li r3, 0x0
lbl_800F9344:
    lmw r23, 0x2c(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void EFT_SeqTskSet() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stmw r22, 0x28(r1)
    mr r26, r5
    cmpwi r26, 0x8
    mr r22, r3
    mr r23, r4
    mr r31, r6
    mr r24, r7
    ble lbl_800F938C
    li r3, 0x0
    b lbl_800F9A24
lbl_800F938C:
    cmpwi r31, 0x8
    ble lbl_800F939C
    li r3, 0x0
    b lbl_800F9A24
lbl_800F939C:
    addi r27, r1, 0x8
    lis r3, 0x1
    mr r30, r27
    li r25, 0x0
    addi r28, r3, 0x1
    b lbl_800F94EC
lbl_800F93B4:
    mr r3, r22
    li r4, -0x1
    bl fn_8006BE8C
    cmplwi r3, 0x0
    stw r3, 0x0(r30)
    bne lbl_800F94B4
    subic. r25, r25, 0x1
    addi r5, r1, 0x8
    slwi r0, r25, 2
    addi r3, r25, 0x1
    add r5, r5, r0
    blt lbl_800F94AC
    srwi. r0, r3, 2
    mtctr r0
    beq lbl_800F9480
lbl_800F93F0:
    lwz r4, 0x0(r5)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x0(r5)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, -0x4(r5)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, -0x4(r5)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, -0x8(r5)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, -0x8(r5)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, -0xc(r5)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, -0xc(r5)
    subi r5, r5, 0x10
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    bdnz lbl_800F93F0
    andi. r3, r3, 0x3
    beq lbl_800F94AC
lbl_800F9480:
    mtctr r3
lbl_800F9484:
    lwz r4, 0x0(r5)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x0(r5)
    subi r5, r5, 0x4
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    bdnz lbl_800F9484
lbl_800F94AC:
    li r3, 0x0
    b lbl_800F9A24
lbl_800F94B4:
    lwz r3, 0x0(r30)
    addi r25, r25, 0x1
    lwz r0, 0x0(r3)
    and r0, r0, r28
    stw r0, 0x0(r3)
    lwz r3, 0x0(r30)
    lwz r0, 0x4(r3)
    clrlwi r0, r0, 8
    stw r0, 0x4(r3)
    lwz r3, 0x0(r30)
    addi r30, r30, 0x4
    lwz r0, 0x0(r3)
    oris r0, r0, 0x2
    stw r0, 0x0(r3)
lbl_800F94EC:
    cmpw r25, r31
    blt lbl_800F93B4
    lis r3, EFT_SEQ_Exec@ha
    lwz r5, lbl_8027738C(r13)
    addi r4, r3, EFT_SEQ_Exec@l
    mr r3, r24
    bl fn_80014F24
    mr. r25, r3
    bne lbl_800F9694
    cmpwi r31, 0x0
    li r3, 0x0
    ble lbl_800F968C
    cmpwi r31, 0x8
    subi r4, r31, 0x8
    ble lbl_800F9648
    addi r0, r4, 0x7
    srwi r0, r0, 3
    mtctr r0
    cmpwi r4, 0x0
    ble lbl_800F9648
lbl_800F953C:
    lwz r4, 0x0(r27)
    addi r3, r3, 0x8
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x0(r27)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0x4(r27)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x4(r27)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0x8(r27)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x8(r27)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0xc(r27)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0xc(r27)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0x10(r27)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x10(r27)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0x14(r27)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x14(r27)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0x18(r27)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x18(r27)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0x1c(r27)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x1c(r27)
    addi r27, r27, 0x20
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    bdnz lbl_800F953C
lbl_800F9648:
    slwi r4, r3, 2
    addi r5, r1, 0x8
    subf r0, r3, r31
    add r5, r5, r4
    mtctr r0
    cmpw r3, r31
    bge lbl_800F968C
lbl_800F9664:
    lwz r3, 0x0(r5)
    lwz r0, 0x0(r3)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r3)
    lwz r3, 0x0(r5)
    addi r5, r5, 0x4
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
    bdnz lbl_800F9664
lbl_800F968C:
    li r3, 0x0
    b lbl_800F9A24
lbl_800F9694:
    li r4, 0x0
    li r5, 0x70
    bl memset
    mr r28, r25
    addi r24, r26, 0x1
    li r26, 0x0
    b lbl_800F970C
lbl_800F96B0:
    lwz r4, lbl_80277388(r13)
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    bne lbl_800F96C8
    li r3, 0x0
    b lbl_800F96D4
lbl_800F96C8:
    lwz r0, 0x0(r3)
    addi r3, r3, 0x4
    stw r0, 0x0(r4)
lbl_800F96D4:
    cmplwi r3, 0x0
    stw r3, 0x10(r28)
    beq lbl_800F9834
    lwz r3, 0x10(r28)
    li r4, 0x0
    li r5, 0x80
    bl memset
    lwz r3, 0x10(r28)
    addi r28, r28, 0x4
    addi r26, r26, 0x1
    stw r25, 0x64(r3)
    lwz r3, 0x30(r25)
    addi r0, r3, 0x1
    stw r0, 0x30(r25)
lbl_800F970C:
    cmpw r26, r24
    blt lbl_800F96B0
    lwz r4, 0x10(r25)
    lis r3, lbl_80212C00@ha
    mr r29, r25
    mr r28, r27
    stw r23, 0x60(r4)
    addi r23, r3, lbl_80212C00@l
    li r26, 0x0
    b lbl_800F97F4
lbl_800F9734:
    lwz r4, lbl_80277384(r13)
    lwz r3, 0x0(r4)
    cmplwi r3, 0x0
    bne lbl_800F974C
    li r3, 0x0
    b lbl_800F9758
lbl_800F974C:
    lwz r0, 0x0(r3)
    addi r3, r3, 0x4
    stw r0, 0x0(r4)
lbl_800F9758:
    cmplwi r3, 0x0
    stw r3, 0x34(r29)
    beq lbl_800F9834
    lwz r3, 0x54(r25)
    li r30, 0x0
    li r24, 0x0
    addi r0, r3, 0x1
    stw r0, 0x54(r25)
    lwz r3, 0x34(r29)
    stw r30, 0x0(r3)
    lwz r0, 0x0(r28)
    lwz r3, 0x34(r29)
    stw r0, 0x4(r3)
    lwz r3, 0x34(r29)
    stw r22, 0x8(r3)
    lwz r3, 0x34(r29)
    stw r30, 0xc(r3)
    b lbl_800F97D8
lbl_800F97A0:
    lwz r6, 0x0(r28)
    addi r3, r30, 0x4
    mr r4, r23
    li r5, 0x40
    lwz r0, 0x3c(r6)
    add r3, r0, r3
    bl memcpy
    lwz r4, 0x0(r28)
    addi r3, r30, 0x74
    lwz r0, 0x3c(r4)
    add r3, r0, r3
    bl PSMTXIdentity
    addi r30, r30, 0xb4
    addi r24, r24, 0x1
lbl_800F97D8:
    lwz r3, 0x8(r1)
    lwz r0, 0x38(r3)
    cmpw r24, r0
    blt lbl_800F97A0
    addi r29, r29, 0x4
    addi r28, r28, 0x4
    addi r26, r26, 0x1
lbl_800F97F4:
    cmpw r26, r31
    blt lbl_800F9734
    li r6, 0x0
    li r5, 0x1
    stw r6, 0x0(r25)
    addi r4, r25, 0x58
    addi r0, r25, 0x64
    mr r3, r25
    stw r6, 0x4(r25)
    stw r5, 0x58(r25)
    stw r4, 0x5c(r25)
    stw r4, 0x60(r25)
    stw r5, 0x64(r25)
    stw r0, 0x68(r25)
    stw r0, 0x6c(r25)
    b lbl_800F9A24
lbl_800F9834:
    mr r4, r25
    li r6, 0x0
    b lbl_800F985C
lbl_800F9840:
    lwz r5, lbl_80277388(r13)
    addi r6, r6, 0x1
    lwz r3, 0x10(r4)
    addi r4, r4, 0x4
    lwz r0, 0x0(r5)
    stwu r0, -0x4(r3)
    stw r3, 0x0(r5)
lbl_800F985C:
    lwz r0, 0x30(r25)
    cmpw r6, r0
    blt lbl_800F9840
    mr r4, r25
    li r6, 0x0
    b lbl_800F9890
lbl_800F9874:
    lwz r5, lbl_80277384(r13)
    addi r6, r6, 0x1
    lwz r3, 0x34(r4)
    addi r4, r4, 0x4
    lwz r0, 0x0(r5)
    stwu r0, -0x4(r3)
    stw r3, 0x0(r5)
lbl_800F9890:
    lwz r0, 0x54(r25)
    cmpw r6, r0
    blt lbl_800F9874
    cmpwi r31, 0x0
    li r3, 0x0
    ble lbl_800F9A18
    cmpwi r31, 0x8
    subi r4, r31, 0x8
    ble lbl_800F99D4
    addi r0, r4, 0x7
    srwi r0, r0, 3
    mtctr r0
    cmpwi r4, 0x0
    ble lbl_800F99D4
lbl_800F98C8:
    lwz r4, 0x0(r27)
    addi r3, r3, 0x8
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x0(r27)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0x4(r27)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x4(r27)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0x8(r27)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x8(r27)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0xc(r27)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0xc(r27)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0x10(r27)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x10(r27)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0x14(r27)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x14(r27)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0x18(r27)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x18(r27)
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    lwz r4, 0x1c(r27)
    lwz r0, 0x0(r4)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r4)
    lwz r4, 0x1c(r27)
    addi r27, r27, 0x20
    lwz r0, 0x0(r4)
    ori r0, r0, 0x1
    stw r0, 0x0(r4)
    bdnz lbl_800F98C8
lbl_800F99D4:
    slwi r4, r3, 2
    addi r5, r1, 0x8
    subf r0, r3, r31
    add r5, r5, r4
    mtctr r0
    cmpw r3, r31
    bge lbl_800F9A18
lbl_800F99F0:
    lwz r3, 0x0(r5)
    lwz r0, 0x0(r3)
    rlwinm r0, r0, 0, 15, 13
    stw r0, 0x0(r3)
    lwz r3, 0x0(r5)
    addi r5, r5, 0x4
    lwz r0, 0x0(r3)
    ori r0, r0, 0x1
    stw r0, 0x0(r3)
    bdnz lbl_800F99F0
lbl_800F9A18:
    mr r3, r25
    bl TskFree
    li r3, 0x0
lbl_800F9A24:
    lmw r22, 0x28(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800F9A38() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x3c(r31)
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

asm void fn_800F9A78() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stmw r27, 0x4c(r1)
    mr r28, r4
    mr r27, r3
    lis r31, 0xcc01
    lwz r29, 0x54(r4)
    b lbl_800F9C30
lbl_800F9A9C:
    mr r3, r27
    addi r4, r30, 0x34
    addi r5, r30, 0x64
    addi r6, r30, 0x94
    bl fn_800E3B48
    lwz r0, 0x30(r28)
    li r3, 0x80
    li r4, 0x0
    rlwinm r5, r0, 2, 16, 29
    bl GXBegin
    li r9, 0x0
    li r7, 0x0
    b lbl_800F9C20
lbl_800F9AD0:
    lwz r0, 0x2c(r30)
    li r6, 0xff
    lfs f1, 0x64(r30)
    li r5, 0x0
    add r8, r0, r7
    lfs f0, 0x68(r30)
    lfs f6, 0xc(r8)
    li r4, 0x1
    lfs f3, 0x10(r8)
    li r3, 0x2
    fadds f12, f6, f1
    lfs f2, 0x70(r30)
    fadds f11, f3, f0
    lfs f1, 0x74(r30)
    fadds f8, f6, f2
    lfs f0, 0x7c(r30)
    fadds f7, f3, f1
    lfs f4, 0x24(r8)
    fadds f5, f6, f0
    lfs f2, 0x80(r30)
    fctiwz f13, f4
    lfs f1, 0x88(r30)
    fadds f4, f3, f2
    lfs f0, 0x8c(r30)
    fadds f2, f6, f1
    lfs f10, 0x14(r8)
    fadds f1, f3, f0
    lfs f9, 0x6c(r30)
    lfs f6, 0x78(r30)
    fadds f9, f10, f9
    lfs f3, 0x84(r30)
    li r0, 0x3
    lfs f0, 0x90(r30)
    fadds f6, f10, f6
    stfd f13, 0x38(r1)
    fadds f3, f10, f3
    addi r7, r7, 0x60
    stfs f12, -0x8000(r31)
    fadds f0, f10, f0
    lwz r8, 0x3c(r1)
    addi r9, r9, 0x1
    stfs f11, -0x8000(r31)
    stfs f9, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r8, -0x8000(r31)
    stb r5, -0x8000(r31)
    stfs f8, -0x8000(r31)
    stfs f7, -0x8000(r31)
    stfs f6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r8, -0x8000(r31)
    stb r4, -0x8000(r31)
    stfs f5, -0x8000(r31)
    stfs f4, -0x8000(r31)
    stfs f3, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r8, -0x8000(r31)
    stb r3, -0x8000(r31)
    stfs f2, -0x8000(r31)
    stfs f1, -0x8000(r31)
    stfs f0, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r8, -0x8000(r31)
    stfs f12, 0x8(r1)
    stfs f11, 0xc(r1)
    stfs f9, 0x10(r1)
    stfs f8, 0x14(r1)
    stfs f7, 0x18(r1)
    stfs f6, 0x1c(r1)
    stfs f5, 0x20(r1)
    stfs f4, 0x24(r1)
    stfs f3, 0x28(r1)
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
    stb r0, -0x8000(r31)
lbl_800F9C20:
    lwz r0, 0x30(r28)
    cmpw r9, r0
    blt lbl_800F9AD0
    lwz r29, 0x8(r29)
lbl_800F9C30:
    lwz r30, 0x0(r29)
    cmplwi r30, 0x1
    bne lbl_800F9A9C
    lmw r27, 0x4c(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_800F9C50() {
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
    lwz r0, lbl_8027A0F4(r2)
    addi r4, r1, 0xc
    li r3, 0x4
    stw r0, 0xc(r1)
    bl GXSetChanAmbColor
    lwz r0, lbl_8027A0F8(r2)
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
    li r5, 0x1
    li r6, 0x0
    bl GXSetBlendMode
    lwz r3, 0xc(r31)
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
    bl GXSetNumTevStages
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
    bl fn_80066ECC
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800F9E50() {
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
    bne lbl_800F9F84
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    blt lbl_800F9F84
    mr r4, r31
    bl fn_8010197C
    cmpwi r3, 0x0
    beq lbl_800F9F84
    li r3, 0x0
    bl fn_8004F460
    cmpwi r3, 0x0
    bne lbl_800F9F84
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r0, 0x2e(r3)
    clrlwi. r0, r0, 31
    beq lbl_800F9F84
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    lwz r3, 0x3c(r3)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_800F9F84
    mr r3, r30
    mr r4, r31
    bl fn_800F9C50
    lis r4, lbl_80202BA0@ha
    li r3, 0xd
    addi r4, r4, lbl_80202BA0@l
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
    bl fn_800F9A78
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_800F9F84:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800F9F9C() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r27, 0x1c(r1)
    mr r29, r3
    lwz r30, 0x54(r3)
    b lbl_800FA0D0
lbl_800F9FB8:
    addi r3, r31, 0xa0
    bl fn_800E3440
    lfs f0, 0xa8(r31)
    li r27, 0x0
    li r28, 0x0
    stfs f0, 0x94(r31)
    stfs f0, 0x98(r31)
    stfs f0, 0x9c(r31)
    b lbl_800F9FFC
lbl_800F9FDC:
    lwz r0, 0x2c(r31)
    add r3, r0, r28
    lhz r4, 0x28(r3)
    subi r0, r4, 0x1
    sth r0, 0x28(r3)
    bl fn_800FA0F0
    addi r28, r28, 0x60
    addi r27, r27, 0x1
lbl_800F9FFC:
    lwz r0, 0x30(r29)
    cmpw r27, r0
    blt lbl_800F9FDC
    lwz r0, 0x28(r31)
    lwz r4, 0x2c(r31)
    mulli r3, r0, 0x60
    addi r0, r3, 0x28
    lhzx r3, r4, r0
    cmplwi r3, 0x3c
    bge lbl_800FA0CC
    lis r0, 0x4330
    li r5, 0x0
    stw r3, 0xc(r1)
    mr r4, r5
    lfd f2, lbl_8027A108(r2)
    stw r0, 0x8(r1)
    lfd f0, lbl_8027A100(r2)
    lfd f1, 0x8(r1)
    fsub f1, f1, f2
    fdiv f1, f1, f0
    frsp f1, f1
    b lbl_800FA070
lbl_800FA054:
    lwz r3, 0x2c(r31)
    addi r0, r4, 0x24
    addi r4, r4, 0x60
    addi r5, r5, 0x1
    lfsx f0, r3, r0
    fmuls f0, f0, f1
    stfsx f0, r3, r0
lbl_800FA070:
    lwz r0, 0x30(r29)
    cmpw r5, r0
    blt lbl_800FA054
    lwz r0, 0x28(r31)
    lwz r4, 0x2c(r31)
    mulli r3, r0, 0x60
    addi r0, r3, 0x28
    lhzx r0, r4, r0
    cmplwi r0, 0x0
    bne lbl_800FA0CC
    lwz r5, 0x14(r31)
    addi r4, r31, 0x1c
    lwz r3, 0x18(r31)
    addi r0, r29, 0x58
    stw r3, 0x8(r5)
    stw r5, 0x4(r3)
    lwz r3, 0x60(r29)
    stw r4, 0x4(r3)
    stw r31, 0x1c(r31)
    stw r0, 0x20(r31)
    lwz r0, 0x60(r29)
    stw r0, 0x24(r31)
    stw r4, 0x60(r29)
lbl_800FA0CC:
    lwz r30, 0x8(r30)
lbl_800FA0D0:
    lwz r31, 0x0(r30)
    cmplwi r31, 0x1
    bne lbl_800F9FB8
    lmw r27, 0x1c(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800FA0F0() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stw r31, 0x4c(r1)
    stw r30, 0x48(r1)
    stw r29, 0x44(r1)
    mr r31, r3
    lbz r0, 0x2c(r3)
    cmplwi r0, 0x0
    beq lbl_800FA4BC
    li r0, 0x4
    li r3, 0x0
    mtctr r0
lbl_800FA12C:
    lbz r0, 0x2c(r31)
    sraw r0, r0, r3
    clrlwi. r0, r0, 31
    beq lbl_800FA4B4
    cmpwi r3, 0x2
    beq lbl_800FA2F8
    bge lbl_800FA154
    cmpwi r3, 0x1
    bge lbl_800FA160
    b lbl_800FA4B4
lbl_800FA154:
    cmpwi r3, 0x4
    bge lbl_800FA4B4
    b lbl_800FA404
lbl_800FA160:
    lhz r4, 0x3c(r31)
    lhz r0, 0x3e(r31)
    cmplw r4, r0
    bge lbl_800FA244
    addi r0, r4, 0x1
    lis r4, 0x4330
    sth r0, 0x3c(r31)
    lfd f3, lbl_8027A108(r2)
    lhz r5, 0x3c(r31)
    lhz r0, 0x3e(r31)
    stw r5, 0xc(r1)
    lfs f1, 0x4c(r31)
    stw r4, 0x8(r1)
    lfs f0, 0x40(r31)
    lfd f2, 0x8(r1)
    stw r0, 0x14(r1)
    fsubs f1, f1, f0
    fsubs f2, f2, f3
    stw r4, 0x10(r1)
    lfd f0, 0x10(r1)
    fmuls f1, f2, f1
    stw r4, 0x18(r1)
    fsubs f0, f0, f3
    stw r4, 0x20(r1)
    fdivs f0, f1, f0
    stw r4, 0x28(r1)
    stw r4, 0x30(r1)
    stfs f0, 0x30(r31)
    lhz r4, 0x3c(r31)
    lhz r0, 0x3e(r31)
    stw r4, 0x1c(r1)
    lfs f1, 0x50(r31)
    lfd f2, 0x18(r1)
    lfs f0, 0x44(r31)
    stw r0, 0x24(r1)
    fsubs f2, f2, f3
    fsubs f1, f1, f0
    lfd f0, 0x20(r1)
    fmuls f1, f2, f1
    fsubs f0, f0, f3
    fdivs f0, f1, f0
    stfs f0, 0x34(r31)
    lhz r4, 0x3c(r31)
    lhz r0, 0x3e(r31)
    stw r4, 0x2c(r1)
    lfs f1, 0x54(r31)
    lfd f2, 0x28(r1)
    lfs f0, 0x48(r31)
    stw r0, 0x34(r1)
    fsubs f2, f2, f3
    fsubs f1, f1, f0
    lfd f0, 0x30(r1)
    fmuls f1, f2, f1
    fsubs f0, f0, f3
    fdivs f0, f1, f0
    stfs f0, 0x38(r31)
    b lbl_800FA4B4
lbl_800FA244:
    lfs f0, 0x30(r31)
    lfs f1, lbl_8027A110(r2)
    lfd f3, lbl_8027A118(r2)
    fmuls f0, f0, f1
    stfs f0, 0x30(r31)
    lfs f0, 0x34(r31)
    fmuls f0, f0, f1
    stfs f0, 0x34(r31)
    lfs f0, 0x38(r31)
    fmuls f0, f0, f1
    stfs f0, 0x38(r31)
    lfs f0, 0x30(r31)
    fabs f0, f0
    fcmpo cr0, f0, f3
    bge lbl_800FA4B4
    lfs f0, 0x34(r31)
    fcmpo cr0, f0, f3
    mfcr r0
    lis r4, 0x4330
    srwi r0, r0, 31
    stw r4, 0x30(r1)
    xoris r0, r0, 0x8000
    lfd f2, lbl_8027A148(r2)
    stw r0, 0x34(r1)
    lfd f1, lbl_8027A120(r2)
    lfd f0, 0x30(r1)
    fsub f0, f0, f2
    fabs f0, f0
    fcmpu cr0, f0, f1
    beq lbl_800FA4B4
    lfs f0, 0x38(r31)
    fcmpo cr0, f0, f3
    mfcr r0
    stw r4, 0x30(r1)
    srwi r0, r0, 31
    xoris r0, r0, 0x8000
    stw r0, 0x34(r1)
    lfd f0, 0x30(r1)
    fsub f0, f0, f2
    fabs f0, f0
    fcmpu cr0, f0, f1
    beq lbl_800FA4B4
    li r0, 0x0
    stb r0, 0x2c(r31)
    b lbl_800FA4B4
lbl_800FA2F8:
    lhz r4, 0x3c(r31)
    lhz r0, 0x3e(r31)
    cmplw r4, r0
    bge lbl_800FA39C
    addi r4, r4, 0x1
    lis r0, 0x4330
    sth r4, 0x3c(r31)
    lfd f2, lbl_8027A148(r2)
    lhz r4, 0x3c(r31)
    lhz r5, 0x3e(r31)
    mullw r4, r4, r4
    stw r0, 0x30(r1)
    lfs f1, 0x4c(r31)
    lfs f0, 0x40(r31)
    stw r0, 0x28(r1)
    fsubs f0, f1, f0
    mullw r0, r5, r5
    xoris r4, r4, 0x8000
    stw r4, 0x34(r1)
    lfd f1, 0x30(r1)
    xoris r0, r0, 0x8000
    fsubs f3, f1, f2
    stw r0, 0x2c(r1)
    lfd f1, 0x28(r1)
    fmuls f0, f3, f0
    fsubs f2, f1, f2
    fdivs f0, f0, f2
    stfs f0, 0x30(r31)
    lfs f1, 0x50(r31)
    lfs f0, 0x44(r31)
    fsubs f0, f1, f0
    fmuls f0, f3, f0
    fdivs f0, f0, f2
    stfs f0, 0x34(r31)
    lfs f1, 0x54(r31)
    lfs f0, 0x48(r31)
    fsubs f0, f1, f0
    fmuls f0, f3, f0
    fdivs f0, f0, f2
    stfs f0, 0x38(r31)
    b lbl_800FA4B4
lbl_800FA39C:
    lfs f0, 0x30(r31)
    lfs f2, lbl_8027A110(r2)
    lfd f1, lbl_8027A118(r2)
    fmuls f0, f0, f2
    stfs f0, 0x30(r31)
    lfs f0, 0x34(r31)
    fmuls f0, f0, f2
    stfs f0, 0x34(r31)
    lfs f0, 0x38(r31)
    fmuls f0, f0, f2
    stfs f0, 0x38(r31)
    lfs f0, 0x30(r31)
    fabs f0, f0
    fcmpo cr0, f0, f1
    bge lbl_800FA4B4
    lfs f0, 0x34(r31)
    fabs f0, f0
    fcmpo cr0, f0, f1
    bge lbl_800FA4B4
    lfs f0, 0x38(r31)
    fabs f0, f0
    fcmpo cr0, f0, f1
    bge lbl_800FA4B4
    li r0, 0x0
    stb r0, 0x2c(r31)
    b lbl_800FA4B4
lbl_800FA404:
    lhz r4, 0x3c(r31)
    lhz r0, 0x3e(r31)
    cmplw r4, r0
    bge lbl_800FA4AC
    addi r0, r4, 0x1
    lis r4, 0x4330
    sth r0, 0x3c(r31)
    lfd f2, lbl_8027A148(r2)
    lhz r6, 0x3e(r31)
    lhz r5, 0x3c(r31)
    mullw r0, r6, r6
    stw r4, 0x30(r1)
    subf r5, r5, r6
    lfs f1, 0x4c(r31)
    lfs f0, 0x40(r31)
    xoris r5, r5, 0x8000
    stw r5, 0x34(r1)
    xoris r0, r0, 0x8000
    fsubs f0, f1, f0
    lfd f1, 0x30(r1)
    stw r0, 0x2c(r1)
    fsubs f1, f1, f2
    stw r4, 0x28(r1)
    fmuls f3, f1, f1
    lfd f1, 0x28(r1)
    fsubs f2, f1, f2
    fmuls f0, f3, f0
    fdivs f0, f0, f2
    stfs f0, 0x30(r31)
    lfs f1, 0x50(r31)
    lfs f0, 0x44(r31)
    fsubs f0, f1, f0
    fmuls f0, f3, f0
    fdivs f0, f0, f2
    stfs f0, 0x34(r31)
    lfs f1, 0x54(r31)
    lfs f0, 0x48(r31)
    fsubs f0, f1, f0
    fmuls f0, f3, f0
    fdivs f0, f0, f2
    stfs f0, 0x38(r31)
    b lbl_800FA4B4
lbl_800FA4AC:
    li r0, 0x0
    stb r0, 0x2c(r31)
lbl_800FA4B4:
    addi r3, r3, 0x1
    bdnz lbl_800FA12C
lbl_800FA4BC:
    lfs f2, lbl_8027A128(r2)
    lfs f1, 0x58(r31)
    lfs f0, lbl_8027A12C(r2)
    fmuls f1, f2, f1
    fdivs f1, f1, f0
    bl sin
    lfs f2, lbl_8027A128(r2)
    frsp f31, f1
    lfs f1, 0x58(r31)
    lfs f0, lbl_8027A12C(r2)
    fmuls f1, f2, f1
    fdivs f1, f1, f0
    bl cos
    lfs f2, 0x58(r31)
    frsp f3, f1
    lfs f1, 0x5c(r31)
    lfs f0, lbl_8027A12C(r2)
    fadds f1, f2, f1
    stfs f1, 0x58(r31)
    lfs f1, 0x58(r31)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    beq lbl_800FA528
    lfs f0, lbl_8027A130(r2)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_800FA530
lbl_800FA528:
    lfs f0, lbl_8027A134(r2)
    stfs f0, 0x58(r31)
lbl_800FA530:
    lfs f0, 0x38(r31)
    lfs f1, 0x30(r31)
    fmuls f0, f0, f31
    lfs f2, 0xc(r31)
    fmsubs f0, f1, f3, f0
    fadds f0, f2, f0
    stfs f0, 0xc(r31)
    lfs f1, 0x10(r31)
    lfs f0, 0x34(r31)
    fadds f0, f1, f0
    stfs f0, 0x10(r31)
    lfs f0, 0x38(r31)
    lfs f1, 0x30(r31)
    fmuls f0, f0, f3
    lfs f2, 0x14(r31)
    fmadds f0, f1, f31, f0
    fadds f0, f2, f0
    stfs f0, 0x14(r31)
    lbz r0, 0x2c(r31)
    cmplwi r0, 0x0
    bne lbl_800FA71C
    lfs f0, lbl_8027A134(r2)
    stfs f0, 0x58(r31)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x34(r1)
    lfd f3, lbl_8027A148(r2)
    stw r0, 0x30(r1)
    lfs f2, lbl_8027A13C(r2)
    lfd f0, 0x30(r1)
    lfs f1, lbl_8027A140(r2)
    fsubs f3, f0, f3
    lfs f0, lbl_8027A138(r2)
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f0, f0, f1
    stfs f0, 0x5c(r31)
    bl HSD_Rand
    rlwinm r3, r3, 1, 15, 30
    li r0, 0x1
    srawi r3, r3, 16
    addze r3, r3
    addi r3, r3, 0x1
    slw r0, r0, r3
    stb r0, 0x2c(r31)
    lfs f0, 0xc(r31)
    stfs f0, 0x40(r31)
    lfs f0, 0x10(r31)
    stfs f0, 0x44(r31)
    lfs f0, 0x14(r31)
    stfs f0, 0x48(r31)
    lfs f31, 0x18(r31)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x2c(r1)
    fadds f3, f31, f31
    lfd f5, lbl_8027A148(r2)
    fneg f1, f31
    stw r0, 0x28(r1)
    lfs f2, lbl_8027A140(r2)
    lfd f4, 0x28(r1)
    lfs f0, 0x40(r31)
    fsubs f4, f4, f5
    fmuls f3, f3, f4
    fdivs f2, f3, f2
    fadds f1, f1, f2
    fadds f0, f0, f1
    stfs f0, 0x4c(r31)
    lfs f31, 0x1c(r31)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    fadds f3, f31, f31
    lfd f5, lbl_8027A148(r2)
    fneg f1, f31
    stw r0, 0x20(r1)
    lfs f2, lbl_8027A140(r2)
    lfd f4, 0x20(r1)
    lfs f0, 0x44(r31)
    fsubs f4, f4, f5
    fmuls f3, f3, f4
    fdivs f2, f3, f2
    fadds f1, f1, f2
    fadds f0, f0, f1
    stfs f0, 0x50(r31)
    lfs f31, 0x20(r31)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x1c(r1)
    fadds f3, f31, f31
    lfd f5, lbl_8027A148(r2)
    fneg f1, f31
    stw r0, 0x18(r1)
    lfs f2, lbl_8027A140(r2)
    lfd f4, 0x18(r1)
    lfs f0, 0x48(r31)
    fsubs f4, f4, f5
    fmuls f3, f3, f4
    fdivs f2, f3, f2
    fadds f1, f1, f2
    fadds f0, f0, f1
    stfs f0, 0x54(r31)
    lhz r30, 0x2a(r31)
    extrwi r29, r30, 14, 16
    bl HSD_Rand
    clrlwi r3, r3, 16
    subf r0, r29, r30
    mullw r0, r0, r3
    srawi r0, r0, 16
    addze r0, r0
    add r0, r29, r0
    sth r0, 0x3e(r31)
    bl HSD_Rand
    lhz r0, 0x2a(r31)
    clrlwi r3, r3, 16
    mullw r0, r0, r3
    srawi r0, r0, 16
    addze r0, r0
    sth r0, 0x3c(r31)
lbl_800FA71C:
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

asm void fn_800FA740() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stw r31, 0x4c(r1)
    stw r30, 0x48(r1)
    stw r29, 0x44(r1)
    mr r31, r3
    bl HSD_Rand
    rlwinm r3, r3, 1, 15, 30
    li r0, 0x1
    srawi r3, r3, 16
    lfs f0, lbl_8027A134(r2)
    addze r3, r3
    addi r3, r3, 0x1
    slw r0, r0, r3
    stb r0, 0x2c(r31)
    stfs f0, 0x58(r31)
    bl HSD_Rand
    clrlwi r3, r3, 16
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x8(r1)
    lfd f4, lbl_8027A148(r2)
    stw r3, 0xc(r1)
    lfs f2, lbl_8027A13C(r2)
    lfd f0, 0x8(r1)
    lfs f1, lbl_8027A140(r2)
    fsubs f3, f0, f4
    lfs f0, lbl_8027A138(r2)
    stw r0, 0x18(r1)
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    lwz r0, 0x14(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f4
    stfs f0, 0x5c(r31)
    lhz r30, 0x2a(r31)
    extrwi r29, r30, 14, 16
    bl HSD_Rand
    clrlwi r3, r3, 16
    subf r0, r29, r30
    mullw r0, r0, r3
    srawi r0, r0, 16
    addze r0, r0
    add r0, r29, r0
    sth r0, 0x3e(r31)
    bl HSD_Rand
    lhz r0, 0x2a(r31)
    clrlwi r3, r3, 16
    mullw r0, r0, r3
    srawi r0, r0, 16
    addze r0, r0
    sth r0, 0x3c(r31)
    lfs f0, 0xc(r31)
    stfs f0, 0x40(r31)
    lfs f0, 0x10(r31)
    stfs f0, 0x44(r31)
    lfs f0, 0x14(r31)
    stfs f0, 0x48(r31)
    lfs f31, 0x18(r31)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    fadds f3, f31, f31
    lfd f5, lbl_8027A148(r2)
    fneg f1, f31
    stw r0, 0x20(r1)
    lfs f2, lbl_8027A140(r2)
    lfd f4, 0x20(r1)
    lfs f0, 0x40(r31)
    fsubs f4, f4, f5
    fmuls f3, f3, f4
    fdivs f2, f3, f2
    fadds f1, f1, f2
    fadds f0, f0, f1
    stfs f0, 0x4c(r31)
    lfs f31, 0x1c(r31)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x2c(r1)
    fadds f3, f31, f31
    lfd f5, lbl_8027A148(r2)
    fneg f1, f31
    stw r0, 0x28(r1)
    lfs f2, lbl_8027A140(r2)
    lfd f4, 0x28(r1)
    lfs f0, 0x44(r31)
    fsubs f4, f4, f5
    fmuls f3, f3, f4
    fdivs f2, f3, f2
    fadds f1, f1, f2
    fadds f0, f0, f1
    stfs f0, 0x50(r31)
    lfs f31, 0x20(r31)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x34(r1)
    fadds f3, f31, f31
    lfd f5, lbl_8027A148(r2)
    fneg f1, f31
    stw r0, 0x30(r1)
    lfs f2, lbl_8027A140(r2)
    lfd f4, 0x30(r1)
    lfs f0, 0x48(r31)
    fsubs f4, f4, f5
    fmuls f3, f3, f4
    fdivs f2, f3, f2
    fadds f1, f1, f2
    fadds f0, f0, f1
    stfs f0, 0x54(r31)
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

asm void fn_800FA944() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stfd f30, 0x30(r1)
    psq_st f30, 0x38(r1), 0, 0
    stmw r24, 0x10(r1)
    mr r24, r3
    lfs f30, lbl_8027A150(r2)
    lfs f1, 0x38(r3)
    lfs f0, 0x34(r3)
    fadds f0, f1, f0
    stfs f0, 0x38(r3)
    lfs f0, 0x38(r3)
    fcmpo cr0, f0, f30
    blt lbl_800FAA80
    lis r3, lbl_80213404@ha
    lwz r27, 0x60(r24)
    lfs f31, lbl_8027A154(r2)
    addi r30, r3, lbl_80213404@l
    addi r31, r24, 0x4c
    b lbl_800FAA74
lbl_800FA9A0:
    lfs f1, lbl_8027A150(r2)
    addi r3, r28, 0xa0
    bl fn_800E3684
    lfs f1, lbl_8027A150(r2)
    mr r4, r30
    addi r3, r28, 0xa0
    bl fn_800E3608
    li r25, 0x0
    li r29, 0x0
    b lbl_800FAA1C
lbl_800FA9C8:
    lwz r0, 0x2c(r28)
    add r26, r0, r29
    lhz r0, 0x2a(r26)
    mr r3, r26
    sth r0, 0x28(r26)
    bl fn_800FA740
    stfs f31, 0x24(r26)
    addi r29, r29, 0x60
    addi r25, r25, 0x1
    lfs f0, 0x6c(r24)
    stfs f0, 0xc(r26)
    lfs f0, 0x70(r24)
    stfs f0, 0x10(r26)
    lfs f0, 0x74(r24)
    stfs f0, 0x14(r26)
    lfs f0, 0x0(r26)
    stfs f0, 0x6c(r24)
    lfs f0, 0x4(r26)
    stfs f0, 0x70(r24)
    lfs f0, 0x8(r26)
    stfs f0, 0x74(r24)
lbl_800FAA1C:
    lwz r0, 0x30(r24)
    cmpw r25, r0
    blt lbl_800FA9C8
    lwz r5, 0x20(r28)
    addi r4, r28, 0x10
    lwz r3, 0x24(r28)
    stw r3, 0x8(r5)
    stw r5, 0x4(r3)
    lwz r3, 0x54(r24)
    stw r4, 0x4(r3)
    stw r28, 0x10(r28)
    stw r31, 0x14(r28)
    lwz r0, 0x54(r24)
    stw r0, 0x18(r28)
    stw r4, 0x54(r24)
    lfs f0, 0x38(r24)
    fsubs f0, f0, f30
    stfs f0, 0x38(r24)
    lfs f0, 0x38(r24)
    fcmpo cr0, f0, f30
    blt lbl_800FAA80
    lwz r27, 0x8(r27)
lbl_800FAA74:
    lwz r28, 0x0(r27)
    cmplwi r28, 0x1
    bne lbl_800FA9A0
lbl_800FAA80:
    psq_l f31, 0x48(r1), 0, 0
    lfd f31, 0x40(r1)
    psq_l f30, 0x38(r1), 0, 0
    lfd f30, 0x30(r1)
    lmw r24, 0x10(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800FAAA4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    beq lbl_800FAB24
    clrlwi. r0, r4, 31
    beq lbl_800FAAE4
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_800FAC10
lbl_800FAAE4:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_800FAB1C
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_800FAB1C
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x58(r3)
    cmpwi r0, 0x3e9
    bne lbl_800FAB1C
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_800FAC10
lbl_800FAB1C:
    li r3, 0x0
    b lbl_800FAC10
lbl_800FAB24:
    lwz r0, 0x4(r31)
    cmpwi r0, 0xf2
    bge lbl_800FAB38
    cmpwi r0, 0xf0
    bge lbl_800FAB68
lbl_800FAB38:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    beq lbl_800FAB50
    li r3, 0x0
    b lbl_800FAC10
lbl_800FAB50:
    li r3, 0x0
    bl fn_8004F460
    cmpwi r3, 0x0
    beq lbl_800FAB68
    li r3, 0x0
    b lbl_800FAC10
lbl_800FAB68:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x2
    beq lbl_800FABDC
    bge lbl_800FAB88
    cmpwi r0, 0x0
    beq lbl_800FABA0
    bge lbl_800FABA8
    b lbl_800FAC0C
lbl_800FAB88:
    cmpwi r0, 0xf1
    beq lbl_800FABF8
    bge lbl_800FAC0C
    cmpwi r0, 0xf0
    bge lbl_800FABF0
    b lbl_800FAC0C
lbl_800FABA0:
    li r0, 0x1
    stw r0, 0x4(r31)
lbl_800FABA8:
    li r29, 0x0
    b lbl_800FABC4
lbl_800FABB0:
    mr r3, r31
    bl fn_800FA944
    mr r3, r31
    bl fn_800F9F9C
    addi r29, r29, 0x1
lbl_800FABC4:
    lwz r0, 0x68(r31)
    cmpw r29, r0
    blt lbl_800FABB0
    li r0, 0x2
    stw r0, 0x4(r31)
    b lbl_800FAC0C
lbl_800FABDC:
    mr r3, r31
    bl fn_800FA944
    mr r3, r31
    bl fn_800F9F9C
    b lbl_800FAC0C
lbl_800FABF0:
    li r0, 0xf1
    stw r0, 0x4(r31)
lbl_800FABF8:
    lwz r3, 0x8(r31)
    bl fn_801D7E68
    li r0, -0x1
    li r30, 0x1
    stw r0, 0x4(r31)
lbl_800FAC0C:
    mr r3, r30
lbl_800FAC10:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800FAC2C() {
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
    stfd f24, 0xb0(r1)
    psq_st f24, 0xb8(r1), 0, 0
    stmw r18, 0x78(r1)
    lis r4, lbl_802233A8@ha
    mr r28, r3
    addi r3, r4, lbl_802233A8@l
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_800FAC9C
    li r3, 0x0
    b lbl_800FB34C
lbl_800FAC9C:
    lis r4, lbl_802261D8@ha
    lis r3, lbl_80213298@ha
    addi r5, r4, lbl_802261D8@l
    li r4, 0x808
    lwz r0, 0x90(r5)
    addi r3, r3, lbl_80213298@l
    slwi r0, r0, 3
    lwzx r3, r3, r0
    bl fn_800710B0
    mr. r24, r3
    bne lbl_800FACD0
    li r3, 0x0
    b lbl_800FB34C
lbl_800FACD0:
    lis r4, fn_800FAAA4@ha
    li r3, 0x10
    addi r4, r4, fn_800FAAA4@l
    li r5, 0x78
    bl fn_80015004
    mr. r31, r3
    bne lbl_800FACF4
    li r3, 0x0
    b lbl_800FB34C
lbl_800FACF4:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_800F9E50@ha
    li r5, 0x19
    addi r4, r4, fn_800F9E50@l
    mr r18, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, fn_800F9A38@ha
    mr r3, r18
    addi r5, r4, fn_800F9A38@l
    mr r6, r31
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r31
    li r4, 0x0
    li r5, 0x78
    bl memset
    li r7, 0x1
    lis r4, 0x4330
    stw r7, 0x40(r31)
    addi r6, r31, 0x40
    addi r5, r31, 0x4c
    addi r3, r31, 0x58
    stw r6, 0x44(r31)
    li r0, 0x0
    lfs f0, lbl_8027A134(r2)
    stw r6, 0x48(r31)
    lfd f3, lbl_8027A148(r2)
    stw r7, 0x4c(r31)
    lfd f4, lbl_8027A158(r2)
    stw r5, 0x50(r31)
    stw r5, 0x54(r31)
    stw r7, 0x58(r31)
    stw r3, 0x5c(r31)
    stw r3, 0x60(r31)
    lwz r3, 0x0(r28)
    stw r4, 0x28(r1)
    stw r3, 0x0(r31)
    stw r0, 0x4(r31)
    stw r18, 0x8(r31)
    stw r24, 0xc(r31)
    lwz r0, 0x4(r28)
    stw r4, 0x20(r1)
    stw r0, 0x24(r31)
    lwz r0, 0x8(r28)
    stw r4, 0x18(r1)
    stw r0, 0x30(r31)
    lfs f1, 0xc(r28)
    stw r4, 0x30(r1)
    stfs f1, 0x34(r31)
    stfs f0, 0x38(r31)
    lwz r0, 0x10(r28)
    lwz r3, 0x14(r28)
    xoris r0, r0, 0x8000
    lwz r5, 0x18(r28)
    stw r0, 0x2c(r1)
    xoris r0, r3, 0x8000
    xoris r3, r5, 0x8000
    stw r0, 0x24(r1)
    lfd f0, 0x28(r1)
    stw r3, 0x1c(r1)
    fsubs f0, f0, f3
    lfd f1, 0x20(r1)
    lfd f2, 0x18(r1)
    fsubs f1, f1, f3
    stw r4, 0x40(r1)
    fmul f0, f4, f0
    stw r4, 0x50(r1)
    fsubs f2, f2, f3
    fmul f1, f4, f1
    fmul f2, f4, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x10(r31)
    stfs f1, 0x14(r31)
    stfs f2, 0x18(r31)
    lwz r0, 0x1c(r28)
    xoris r0, r0, 0x8000
    stw r0, 0x34(r1)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f3
    fmul f0, f4, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r0, 0x3c(r1)
    sth r0, 0x28(r31)
    lwz r0, 0x20(r28)
    xoris r0, r0, 0x8000
    stw r0, 0x44(r1)
    lfd f0, 0x40(r1)
    fsubs f0, f0, f3
    fmul f0, f4, f0
    fctiwz f0, f0
    stfd f0, 0x48(r1)
    lwz r0, 0x4c(r1)
    sth r0, 0x2a(r31)
    lwz r0, 0x24(r28)
    xoris r0, r0, 0x8000
    stw r0, 0x54(r1)
    lfd f0, 0x50(r1)
    fsubs f0, f0, f3
    fmul f0, f4, f0
    fctiwz f0, f0
    stfd f0, 0x58(r1)
    lwz r0, 0x5c(r1)
    sth r0, 0x2c(r31)
    lwz r0, 0x28(r28)
    lis r3, lbl_80222BA8@ha
    stw r4, 0x60(r1)
    addi r3, r3, lbl_80222BA8@l
    xoris r0, r0, 0x8000
    lfs f1, lbl_8027A160(r2)
    stw r0, 0x64(r1)
    lfd f0, 0x60(r1)
    fsubs f0, f0, f3
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x68(r1)
    lwz r0, 0x6c(r1)
    stw r0, 0x64(r31)
    lwz r0, 0x30(r31)
    lwz r5, 0x24(r31)
    mulli r4, r0, 0x60
    addi r0, r4, 0xcc
    mullw r18, r5, r0
    mr r4, r18
    bl M_Alloc_Full
    mr r5, r18
    mr r21, r3
    li r4, 0x0
    bl memset
    lis r3, lbl_80213404@ha
    stw r21, 0x3c(r31)
    lfd f25, lbl_8027A148(r2)
    addi r24, r31, 0x40
    lfs f26, lbl_8027A13C(r2)
    addi r25, r31, 0x58
    lfs f27, lbl_8027A140(r2)
    addi r26, r3, lbl_80213404@l
    lfs f28, lbl_8027A138(r2)
    li r19, 0x0
    lfs f29, lbl_8027A134(r2)
    lis r27, 0x4330
    lfd f30, lbl_8027A108(r2)
    lfs f31, lbl_8027A154(r2)
    b lbl_800FB214
lbl_800FAF50:
    lwz r3, 0x48(r31)
    addi r5, r21, 0x4
    addi r4, r21, 0x1c
    li r0, 0x0
    stw r5, 0x4(r3)
    mr r23, r21
    addi r20, r21, 0xcc
    stw r21, 0x4(r21)
    stw r24, 0x8(r21)
    lwz r3, 0x48(r31)
    stw r3, 0xc(r21)
    stw r5, 0x48(r31)
    lwz r3, 0x60(r31)
    stw r4, 0x4(r3)
    stw r21, 0x1c(r21)
    stw r25, 0x20(r21)
    lwz r3, 0x60(r31)
    stw r3, 0x24(r21)
    stw r4, 0x60(r31)
    stw r31, 0x0(r21)
    stb r0, 0x30(r21)
    lfs f24, 0x2c(r28)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lfs f0, 0x30(r28)
    stw r0, 0x6c(r1)
    addi r3, r21, 0x34
    fsubs f0, f0, f24
    stw r27, 0x68(r1)
    lfd f1, 0x68(r1)
    fsubs f1, f1, f25
    fmuls f0, f0, f1
    fdivs f0, f0, f27
    fadds f1, f24, f0
    fmr f2, f1
    bl fn_800E3D88
    lfs f1, lbl_8027A150(r2)
    addi r3, r21, 0xa0
    bl fn_800E3684
    lfs f1, lbl_8027A150(r2)
    mr r4, r26
    addi r3, r21, 0xa0
    bl fn_800E3608
    lwz r0, 0x30(r31)
    li r18, 0x0
    li r22, 0x0
    mulli r0, r0, 0x60
    stw r20, 0x2c(r21)
    add r21, r20, r0
    b lbl_800FB204
lbl_800FB018:
    lwz r0, 0x2c(r23)
    add r20, r0, r22
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r27, 0x68(r1)
    stw r0, 0x6c(r1)
    lfd f0, 0x68(r1)
    stfs f29, 0xc(r1)
    fsubs f0, f0, f25
    fmuls f0, f26, f0
    fdivs f0, f0, f27
    fadds f0, f28, f0
    stfs f0, 0x8(r1)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lhz r3, 0x2a(r31)
    stw r0, 0x64(r1)
    lhz r0, 0x28(r31)
    stw r27, 0x60(r1)
    lfs f2, 0x8(r1)
    lfd f0, 0x60(r1)
    stw r3, 0x5c(r1)
    fsubs f0, f0, f25
    stw r27, 0x58(r1)
    fmuls f3, f26, f0
    lfd f0, 0x58(r1)
    stw r0, 0x54(r1)
    fsubs f1, f0, f30
    fdivs f3, f3, f27
    stw r27, 0x50(r1)
    lfd f0, 0x50(r1)
    fadds f3, f28, f3
    fsubs f0, f0, f30
    fmuls f1, f2, f1
    stfs f3, 0x10(r1)
    fmuls f0, f3, f0
    stfs f1, 0x8(r1)
    stfs f0, 0x10(r1)
    bl HSD_Rand
    lhz r4, 0x2c(r31)
    clrlwi r3, r3, 16
    lfs f1, 0x10(r31)
    li r0, 0x0
    mullw r3, r4, r3
    lfs f0, 0x8(r1)
    stw r27, 0x48(r1)
    fadds f1, f1, f0
    lfs f0, 0x10(r1)
    srawi r3, r3, 16
    addze r3, r3
    stfs f1, 0x0(r20)
    xoris r3, r3, 0x8000
    stw r3, 0x4c(r1)
    lfs f1, 0x14(r31)
    lfd f2, 0x48(r1)
    fsubs f2, f2, f25
    fadds f1, f1, f2
    stfs f2, 0xc(r1)
    stfs f1, 0x4(r20)
    lfs f1, 0x18(r31)
    fadds f0, f1, f0
    stfs f0, 0x8(r20)
    sth r0, 0x28(r20)
    lwz r29, 0x34(r28)
    bl HSD_Rand
    lwz r0, 0x38(r28)
    clrlwi r3, r3, 16
    subf r0, r29, r0
    mullw r0, r0, r3
    srawi r0, r0, 16
    addze r0, r0
    add r0, r29, r0
    sth r0, 0x2a(r20)
    lwz r29, 0x38(r28)
    stfs f31, 0x24(r20)
    lfs f24, 0x3c(r28)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lfs f0, 0x40(r28)
    stw r0, 0x44(r1)
    fsubs f0, f0, f24
    stw r27, 0x40(r1)
    lfd f1, 0x40(r1)
    fsubs f1, f1, f25
    fmuls f0, f0, f1
    fdivs f0, f0, f27
    fadds f0, f24, f0
    stfs f0, 0x18(r20)
    lfs f24, 0x3c(r28)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lfs f0, 0x40(r28)
    stw r0, 0x3c(r1)
    fsubs f0, f0, f24
    stw r27, 0x38(r1)
    lfd f1, 0x38(r1)
    fsubs f1, f1, f25
    fmuls f0, f0, f1
    fdivs f0, f0, f27
    fadds f0, f24, f0
    stfs f0, 0x1c(r20)
    lfs f24, 0x3c(r28)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lfs f0, 0x40(r28)
    stw r0, 0x34(r1)
    fsubs f0, f0, f24
    stw r27, 0x30(r1)
    lfd f1, 0x30(r1)
    fsubs f1, f1, f25
    fmuls f0, f0, f1
    fdivs f0, f0, f27
    fadds f0, f24, f0
    stfs f0, 0x20(r20)
    lhz r0, 0x2a(r20)
    cmpw r0, r30
    bgt lbl_800FB1F4
    cmpwi r18, 0x0
    bne lbl_800FB1FC
lbl_800FB1F4:
    stw r18, 0x28(r23)
    lhz r30, 0x2a(r20)
lbl_800FB1FC:
    addi r22, r22, 0x60
    addi r18, r18, 0x1
lbl_800FB204:
    lwz r0, 0x30(r31)
    cmpw r18, r0
    blt lbl_800FB018
    addi r19, r19, 0x1
lbl_800FB214:
    lwz r0, 0x24(r31)
    cmpw r19, r0
    blt lbl_800FAF50
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x6c(r1)
    lfs f0, lbl_8027A134(r2)
    stw r0, 0x68(r1)
    lfd f2, lbl_8027A148(r2)
    lfd f1, 0x68(r1)
    lfs f3, lbl_8027A13C(r2)
    fsubs f4, f1, f2
    lfs f2, lbl_8027A140(r2)
    lfs f1, lbl_8027A138(r2)
    stfs f0, 0xc(r1)
    fmuls f0, f3, f4
    fdivs f0, f0, f2
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl HSD_Rand
    lis r6, 0x4330
    xoris r0, r3, 0x8000
    stw r0, 0x64(r1)
    xoris r0, r29, 0x8000
    lhz r5, 0x2a(r31)
    mr r3, r31
    stw r6, 0x60(r1)
    lfd f8, lbl_8027A148(r2)
    lfd f1, 0x60(r1)
    lfs f0, lbl_8027A13C(r2)
    fsubs f2, f1, f8
    lhz r4, 0x28(r31)
    lfs f1, lbl_8027A140(r2)
    stw r5, 0x5c(r1)
    fmuls f3, f0, f2
    lfd f2, lbl_8027A108(r2)
    stw r6, 0x58(r1)
    lfs f5, 0x8(r1)
    lfd f0, 0x58(r1)
    fdivs f7, f3, f1
    lfs f6, lbl_8027A138(r2)
    lfs f3, 0x10(r31)
    stw r4, 0x54(r1)
    lfs f1, 0xc(r1)
    stw r6, 0x50(r1)
    fsubs f4, f0, f2
    lfd f0, 0x50(r1)
    fadds f6, f6, f7
    stw r0, 0x4c(r1)
    fsubs f0, f0, f2
    lfd f2, lbl_8027A168(r2)
    fmuls f5, f5, f4
    stw r6, 0x48(r1)
    fmuls f4, f6, f0
    lfd f0, 0x48(r1)
    fadds f3, f3, f5
    stfs f6, 0x10(r1)
    fsubs f0, f0, f8
    stfs f5, 0x8(r1)
    stfs f3, 0x6c(r31)
    lfs f3, 0x14(r31)
    stfs f4, 0x10(r1)
    fadds f1, f3, f1
    stfs f1, 0x70(r31)
    lfs f1, 0x18(r31)
    fadds f1, f1, f4
    stfs f1, 0x74(r31)
    lfs f1, 0x14(r31)
    fdivs f0, f1, f0
    fmul f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x40(r1)
    lwz r0, 0x44(r1)
    srawi r4, r0, 31
    xor r0, r4, r0
    subf r0, r4, r0
    stw r0, 0x68(r31)
lbl_800FB34C:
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
    psq_l f24, 0xb8(r1), 0, 0
    lfd f24, 0xb0(r1)
    lmw r18, 0x78(r1)
    lwz r0, 0x134(r1)
    mtlr r0
    addi r1, r1, 0x130
    blr
}

asm void fn_800FB3A0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x3c(r31)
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

asm void fn_800FB3E0() {
    nofralloc
    stwu r1, -0x120(r1)
    mflr r0
    stw r0, 0x124(r1)
    stfd f31, 0x110(r1)
    psq_st f31, 0x118(r1), 0, 0
    stmw r23, 0xec(r1)
    mr r23, r3
    mr r31, r4
    addi r3, r1, 0x44
    bl PSMTXIdentity
    lwz r5, 0x28(r23)
    addi r3, r1, 0x8
    lwz r4, 0x24(r23)
    lfs f0, 0xc(r5)
    lfs f1, 0xc(r4)
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x10(r4)
    lfs f0, 0x10(r5)
    fsubs f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x14(r4)
    lfs f0, 0x14(r5)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl fn_80042254
    mr r30, r3
    addi r3, r1, 0x8
    bl fn_800421C4
    neg r3, r3
    lwz r6, lbl_8027703C(r13)
    addi r0, r3, 0x2
    li r4, 0x78
    srawi r5, r0, 2
    addi r3, r1, 0x14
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
    lis r3, 0x1
    lwz r6, lbl_8027703C(r13)
    addi r0, r3, -0x8000
    li r4, 0x79
    subf r5, r30, r0
    addi r3, r1, 0x14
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
    lfs f1, lbl_8027A150(r2)
    addi r28, r1, 0x80
    lfs f0, lbl_8027A134(r2)
    addi r4, r1, 0x74
    lfs f2, lbl_8027A138(r2)
    mr r5, r4
    stfs f1, 0x78(r1)
    addi r3, r1, 0x44
    stfs f2, 0x74(r1)
    stfs f0, 0x7c(r1)
    stfs f1, 0x80(r1)
    stfs f1, 0x84(r1)
    stfs f0, 0x88(r1)
    bl PSMTXMultVec
    mr r4, r28
    mr r5, r28
    addi r3, r1, 0x44
    bl PSMTXMultVec
    lwz r26, 0x54(r31)
    lis r30, 0xcc01
    b lbl_800FB6B8
lbl_800FB530:
    lwz r0, 0x30(r31)
    li r3, 0x80
    li r4, 0x0
    rlwinm r5, r0, 2, 16, 29
    bl GXBegin
    li r24, 0x0
    li r29, 0x0
    b lbl_800FB6A8
lbl_800FB550:
    lwz r0, 0x2c(r27)
    addi r3, r1, 0x44
    addi r4, r27, 0x34
    addi r5, r1, 0x74
    add r25, r0, r29
    lfs f0, 0x20(r25)
    fctiwz f0, f0
    stfd f0, 0xd8(r1)
    lwz r23, 0xdc(r1)
    bl PSMTXMultVec
    mr r5, r28
    addi r3, r1, 0x44
    addi r4, r27, 0x40
    bl PSMTXMultVec
    lfs f31, 0x0(r25)
    li r6, 0xff
    lfs f0, 0x74(r1)
    li r5, 0x0
    lfs f12, 0x4(r25)
    li r4, 0x1
    lfs f4, 0x78(r1)
    fadds f13, f31, f0
    fsubs f5, f31, f0
    lfs f2, 0x0(r28)
    fadds f11, f12, f4
    lfs f1, 0x4(r28)
    lfs f10, 0x8(r25)
    lfs f3, 0x7c(r1)
    lfs f0, 0x8(r28)
    fadds f8, f31, f2
    fadds f9, f10, f3
    li r3, 0x2
    stfs f13, -0x8000(r30)
    fadds f7, f12, f1
    fadds f6, f10, f0
    stfs f11, -0x8000(r30)
    fsubs f4, f12, f4
    li r0, 0x3
    stfs f9, -0x8000(r30)
    fsubs f3, f10, f3
    fsubs f2, f31, f2
    addi r29, r29, 0x40
    stb r6, -0x8000(r30)
    fsubs f1, f12, f1
    fsubs f0, f10, f0
    addi r24, r24, 0x1
    stb r6, -0x8000(r30)
    stb r6, -0x8000(r30)
    stb r23, -0x8000(r30)
    stb r5, -0x8000(r30)
    stfs f8, -0x8000(r30)
    stfs f7, -0x8000(r30)
    stfs f6, -0x8000(r30)
    stb r6, -0x8000(r30)
    stb r6, -0x8000(r30)
    stb r6, -0x8000(r30)
    stb r23, -0x8000(r30)
    stb r4, -0x8000(r30)
    stfs f5, -0x8000(r30)
    stfs f4, -0x8000(r30)
    stfs f3, -0x8000(r30)
    stb r6, -0x8000(r30)
    stb r6, -0x8000(r30)
    stb r6, -0x8000(r30)
    stb r23, -0x8000(r30)
    stb r3, -0x8000(r30)
    stfs f2, -0x8000(r30)
    stfs f1, -0x8000(r30)
    stfs f0, -0x8000(r30)
    stb r6, -0x8000(r30)
    stb r6, -0x8000(r30)
    stb r6, -0x8000(r30)
    stb r23, -0x8000(r30)
    stfs f13, 0xa4(r1)
    stfs f11, 0xa8(r1)
    stfs f9, 0xac(r1)
    stfs f8, 0xb0(r1)
    stfs f7, 0xb4(r1)
    stfs f6, 0xb8(r1)
    stfs f5, 0xbc(r1)
    stfs f4, 0xc0(r1)
    stfs f3, 0xc4(r1)
    stfs f2, 0xc8(r1)
    stfs f1, 0xcc(r1)
    stfs f0, 0xd0(r1)
    stb r0, -0x8000(r30)
lbl_800FB6A8:
    lwz r0, 0x30(r31)
    cmpw r24, r0
    blt lbl_800FB550
    lwz r26, 0x8(r26)
lbl_800FB6B8:
    lwz r27, 0x0(r26)
    cmplwi r27, 0x1
    bne lbl_800FB530
    psq_l f31, 0x118(r1), 0, 0
    lfd f31, 0x110(r1)
    lmw r23, 0xec(r1)
    lwz r0, 0x124(r1)
    mtlr r0
    addi r1, r1, 0x120
    blr
}

asm void fn_800FB6E0() {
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
    lwz r0, lbl_8027A0EC(r2)
    addi r4, r1, 0xc
    li r3, 0x4
    stw r0, 0xc(r1)
    bl GXSetChanAmbColor
    lwz r0, lbl_8027A0F0(r2)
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
    li r5, 0x1
    li r6, 0x0
    bl GXSetBlendMode
    lwz r3, 0xc(r31)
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
    bl GXSetNumTevStages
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

asm void fn_800FB8E0() {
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
    bne lbl_800FBA04
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    blt lbl_800FBA04
    li r3, 0x0
    bl fn_8004F460
    cmpwi r3, 0x0
    bne lbl_800FBA04
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r0, 0x2e(r3)
    clrlwi. r0, r0, 31
    beq lbl_800FBA04
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    lwz r3, 0x3c(r3)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_800FBA04
    mr r3, r30
    mr r4, r31
    bl fn_800FB6E0
    lis r4, lbl_80202B80@ha
    li r3, 0xd
    addi r4, r4, lbl_80202B80@l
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
    bl fn_800FB3E0
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_800FBA04:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800FBA1C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r26, r3
    lwz r29, 0x54(r3)
    b lbl_800FBBD4
lbl_800FBA38:
    li r27, 0x0
    li r31, 0x0
    b lbl_800FBB44
lbl_800FBA44:
    lwz r0, 0x2c(r30)
    add r28, r0, r31
    lfs f1, 0x0(r28)
    addi r3, r28, 0x20
    lfs f0, 0xc(r28)
    addi r4, r28, 0x30
    fadds f0, f1, f0
    stfs f0, 0x0(r28)
    lfs f1, 0x4(r28)
    lfs f0, 0x10(r28)
    fadds f0, f1, f0
    stfs f0, 0x4(r28)
    lfs f1, 0x8(r28)
    lfs f0, 0x14(r28)
    fadds f0, f1, f0
    stfs f0, 0x8(r28)
    bl fn_800E36AC
    lbz r3, 0x1c(r28)
    cmpwi r3, 0x1
    beq lbl_800FBAEC
    bge lbl_800FBAA4
    cmpwi r3, 0x0
    bge lbl_800FBAB0
    b lbl_800FBB3C
lbl_800FBAA4:
    cmpwi r3, 0x3
    bge lbl_800FBB3C
    b lbl_800FBB28
lbl_800FBAB0:
    lwz r0, 0x30(r28)
    clrlwi. r0, r0, 31
    beq lbl_800FBB3C
    addi r0, r3, 0x1
    addi r3, r28, 0x30
    stb r0, 0x1c(r28)
    li r4, 0x2
    lbz r0, 0x1c(r28)
    lfs f1, 0x20(r28)
    slwi r5, r0, 1
    lfs f2, 0x24(r28)
    addi r0, r5, 0x28
    lhzx r5, r28, r0
    bl fn_800E3888
    b lbl_800FBB3C
lbl_800FBAEC:
    lwz r0, 0x30(r28)
    clrlwi. r0, r0, 31
    beq lbl_800FBB3C
    addi r0, r3, 0x1
    lfs f2, lbl_8027A134(r2)
    stb r0, 0x1c(r28)
    addi r3, r28, 0x30
    li r4, 0x2
    lbz r0, 0x1c(r28)
    lfs f1, 0x20(r28)
    slwi r5, r0, 1
    addi r0, r5, 0x28
    lhzx r5, r28, r0
    bl fn_800E3888
    b lbl_800FBB3C
lbl_800FBB28:
    lwz r0, 0x30(r28)
    clrlwi. r0, r0, 31
    beq lbl_800FBB3C
    addi r0, r3, 0x1
    stb r0, 0x1c(r28)
lbl_800FBB3C:
    addi r31, r31, 0x40
    addi r27, r27, 0x1
lbl_800FBB44:
    lwz r0, 0x30(r26)
    cmpw r27, r0
    blt lbl_800FBA44
    lhz r0, 0x28(r30)
    lwz r4, 0x2c(r30)
    slwi r3, r0, 6
    addi r0, r3, 0x1c
    lbzx r0, r4, r0
    cmplwi r0, 0x3
    bne lbl_800FBBD0
    li r6, 0x0
    mr r5, r6
    mr r4, r6
    b lbl_800FBB90
lbl_800FBB7C:
    lwz r3, 0x2c(r30)
    addi r0, r5, 0x1c
    addi r5, r5, 0x40
    addi r6, r6, 0x1
    stbx r4, r3, r0
lbl_800FBB90:
    lwz r0, 0x30(r26)
    cmpw r6, r0
    blt lbl_800FBB7C
    lwz r5, 0x14(r30)
    addi r4, r30, 0x1c
    lwz r3, 0x18(r30)
    addi r0, r26, 0x58
    stw r3, 0x8(r5)
    stw r5, 0x4(r3)
    lwz r3, 0x60(r26)
    stw r4, 0x4(r3)
    stw r30, 0x1c(r30)
    stw r0, 0x20(r30)
    lwz r0, 0x60(r26)
    stw r0, 0x24(r30)
    stw r4, 0x60(r26)
lbl_800FBBD0:
    lwz r29, 0x8(r29)
lbl_800FBBD4:
    lwz r30, 0x0(r29)
    cmplwi r30, 0x1
    bne lbl_800FBA38
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800FBBF4() {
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
    stfd f25, 0x80(r1)
    psq_st f25, 0x88(r1), 0, 0
    stmw r22, 0x58(r1)
    mr r23, r3
    lfs f0, lbl_8027A150(r2)
    lfs f2, 0x38(r3)
    lfs f1, 0x34(r3)
    fadds f1, f2, f1
    stfs f1, 0x38(r3)
    lfs f1, 0x38(r3)
    fcmpo cr0, f1, f0
    blt lbl_800FBF8C
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r4, 0x221c(r3)
    lwz r3, 0x3c(r4)
    lfs f1, 0x88(r3)
    stfs f1, 0x14(r1)
    lfs f3, 0x98(r3)
    stfs f3, 0x18(r1)
    lfs f2, 0xa8(r3)
    stfs f2, 0x1c(r1)
    lwz r3, 0x40(r4)
    lfs f0, 0xe4(r3)
    stfs f0, 0x8(r1)
    fsubs f1, f1, f0
    lfs f0, 0xe8(r3)
    stfs f0, 0xc(r1)
    fsubs f0, f3, f0
    lfs f3, 0xec(r3)
    fsubs f2, f2, f3
    stfs f3, 0x10(r1)
    stfs f1, 0x2c(r1)
    stfs f0, 0x30(r1)
    stfs f2, 0x34(r1)
    bl MATH_atan2
    slwi r0, r3, 16
    lwz r4, lbl_8027703C(r13)
    srawi r3, r0, 16
    lfs f2, 0x6c(r23)
    addi r0, r3, 0x2
    lfs f0, 0x14(r1)
    srawi r5, r0, 2
    addis r3, r3, 0x1
    rlwinm r0, r5, 2, 16, 29
    lfs f25, lbl_8027A134(r2)
    lfsx f1, r4, r0
    addi r4, r5, 0x1000
    subi r0, r3, 0x7ffe
    lfs f26, lbl_8027A150(r2)
    fmadds f0, f2, f1, f0
    srawi r5, r0, 2
    addi r0, r5, 0x1000
    rlwinm r3, r4, 2, 16, 29
    lfd f27, lbl_8027A148(r2)
    rlwinm r29, r5, 2, 16, 29
    stfs f0, 0x10(r23)
    rlwinm r28, r0, 2, 16, 29
    lfs f28, lbl_8027A13C(r2)
    addi r22, r23, 0x4c
    lfs f0, 0x70(r23)
    lis r31, 0x4330
    lfs f29, lbl_8027A140(r2)
    stfs f0, 0x14(r23)
    lfs f30, lbl_8027A138(r2)
    lwz r4, lbl_8027703C(r13)
    lfs f2, 0x74(r23)
    lfsx f1, r4, r3
    lfs f0, 0x1c(r1)
    lfd f31, lbl_8027A108(r2)
    fmadds f0, f2, f1, f0
    stfs f0, 0x18(r23)
    lwz r26, 0x60(r23)
    b lbl_800FBF80
lbl_800FBD58:
    li r24, 0x0
    li r30, 0x0
    b lbl_800FBF28
lbl_800FBD64:
    lwz r0, 0x2c(r27)
    addi r3, r23, 0x10
    stfs f25, 0x14(r1)
    add r25, r0, r30
    stfs f26, 0x18(r1)
    stfs f25, 0x1c(r1)
    bl PSVECMag
    fcmpu cr0, f25, f1
    beq lbl_800FBDB8
    lfs f2, lbl_8027A150(r2)
    lfs f0, 0x10(r23)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x8(r1)
    lfs f0, 0x14(r23)
    fmuls f0, f0, f1
    stfs f0, 0xc(r1)
    lfs f0, 0x18(r23)
    fmuls f0, f0, f1
    stfs f0, 0x10(r1)
    b lbl_800FBDFC
lbl_800FBDB8:
    lfs f1, 0x10(r23)
    addi r3, r23, 0x10
    lfs f0, lbl_8027A170(r2)
    fadds f0, f1, f0
    stfs f0, 0x10(r23)
    bl PSVECMag
    lfs f2, lbl_8027A150(r2)
    lfs f0, 0x10(r23)
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    stfs f0, 0x8(r1)
    lfs f0, 0x14(r23)
    fmuls f0, f0, f1
    stfs f0, 0xc(r1)
    lfs f0, 0x18(r23)
    fmuls f0, f0, f1
    stfs f0, 0x10(r1)
lbl_800FBDFC:
    addi r3, r1, 0x14
    addi r4, r1, 0x8
    addi r5, r1, 0x20
    bl PSVECCrossProduct
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r31, 0x38(r1)
    stw r0, 0x3c(r1)
    lfd f0, 0x38(r1)
    stfs f25, 0x30(r1)
    fsubs f0, f0, f27
    fmuls f0, f28, f0
    fdivs f0, f0, f29
    fadds f0, f30, f0
    stfs f0, 0x2c(r1)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r31, 0x40(r1)
    lfs f1, 0x20(r1)
    li r3, 0x0
    stw r0, 0x44(r1)
    lfs f3, 0x2c(r1)
    lfd f0, 0x40(r1)
    stw r31, 0x48(r1)
    fsubs f2, f0, f27
    lfs f0, 0x28(r1)
    stw r31, 0x50(r1)
    fmuls f2, f28, f2
    fdivs f2, f2, f29
    fadds f4, f30, f2
    stfs f4, 0x34(r1)
    lhz r0, 0x2a(r23)
    stw r0, 0x4c(r1)
    lfd f2, 0x48(r1)
    fsubs f2, f2, f31
    fmuls f1, f2, f1
    fmuls f1, f3, f1
    stfs f1, 0x2c(r1)
    lhz r0, 0x28(r23)
    stw r0, 0x54(r1)
    lfd f1, 0x50(r1)
    fsubs f1, f1, f31
    fmuls f0, f1, f0
    fmuls f0, f4, f0
    stfs f0, 0x34(r1)
    bl fn_8001D6E8
    mr r5, r3
    mr r3, r25
    addi r4, r23, 0x10
    addi r6, r1, 0x2c
    bl fn_800E3E58
    lwz r4, lbl_8027703C(r13)
    li r0, 0x0
    lfs f1, 0x18(r25)
    addi r3, r25, 0x30
    lfsx f0, r29, r4
    li r4, 0x2
    fmuls f0, f1, f0
    stfs f0, 0xc(r25)
    stfs f25, 0x10(r25)
    lwz r5, lbl_8027703C(r13)
    lfs f1, 0x18(r25)
    lfsx f0, r28, r5
    fmuls f0, f1, f0
    stfs f0, 0x14(r25)
    stb r0, 0x1c(r25)
    lbz r0, 0x1c(r25)
    lfs f1, 0x20(r25)
    slwi r5, r0, 1
    lfs f2, 0x24(r25)
    addi r0, r5, 0x28
    lhzx r5, r25, r0
    bl fn_800E3888
    addi r30, r30, 0x40
    addi r24, r24, 0x1
lbl_800FBF28:
    lwz r0, 0x30(r23)
    cmpw r24, r0
    blt lbl_800FBD64
    lwz r5, 0x20(r27)
    addi r4, r27, 0x10
    lwz r3, 0x24(r27)
    stw r3, 0x8(r5)
    stw r5, 0x4(r3)
    lwz r3, 0x54(r23)
    stw r4, 0x4(r3)
    stw r27, 0x10(r27)
    stw r22, 0x14(r27)
    lwz r0, 0x54(r23)
    stw r0, 0x18(r27)
    stw r4, 0x54(r23)
    lfs f0, 0x38(r23)
    fsubs f0, f0, f26
    stfs f0, 0x38(r23)
    lfs f0, 0x38(r23)
    fcmpo cr0, f0, f26
    blt lbl_800FBF8C
    lwz r26, 0x8(r26)
lbl_800FBF80:
    lwz r27, 0x0(r26)
    cmplwi r27, 0x1
    bne lbl_800FBD58
lbl_800FBF8C:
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
    psq_l f25, 0x88(r1), 0, 0
    lfd f25, 0x80(r1)
    lmw r22, 0x58(r1)
    lwz r0, 0xf4(r1)
    mtlr r0
    addi r1, r1, 0xf0
    blr
}

asm void fn_800FBFD8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    beq lbl_800FC058
    clrlwi. r0, r4, 31
    beq lbl_800FC018
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_800FC144
lbl_800FC018:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_800FC050
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_800FC050
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x58(r3)
    cmpwi r0, 0x3e9
    bne lbl_800FC050
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_800FC144
lbl_800FC050:
    li r3, 0x0
    b lbl_800FC144
lbl_800FC058:
    lwz r0, 0x4(r31)
    cmpwi r0, 0xf2
    bge lbl_800FC06C
    cmpwi r0, 0xf0
    bge lbl_800FC09C
lbl_800FC06C:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    beq lbl_800FC084
    li r3, 0x0
    b lbl_800FC144
lbl_800FC084:
    li r3, 0x0
    bl fn_8004F460
    cmpwi r3, 0x0
    beq lbl_800FC09C
    li r3, 0x0
    b lbl_800FC144
lbl_800FC09C:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x2
    beq lbl_800FC110
    bge lbl_800FC0BC
    cmpwi r0, 0x0
    beq lbl_800FC0D4
    bge lbl_800FC0DC
    b lbl_800FC140
lbl_800FC0BC:
    cmpwi r0, 0xf1
    beq lbl_800FC12C
    bge lbl_800FC140
    cmpwi r0, 0xf0
    bge lbl_800FC124
    b lbl_800FC140
lbl_800FC0D4:
    li r0, 0x1
    stw r0, 0x4(r31)
lbl_800FC0DC:
    li r29, 0x0
    b lbl_800FC0F8
lbl_800FC0E4:
    mr r3, r31
    bl fn_800FBBF4
    mr r3, r31
    bl fn_800FBA1C
    addi r29, r29, 0x1
lbl_800FC0F8:
    lwz r0, 0x68(r31)
    cmpw r29, r0
    blt lbl_800FC0E4
    li r0, 0x2
    stw r0, 0x4(r31)
    b lbl_800FC140
lbl_800FC110:
    mr r3, r31
    bl fn_800FBBF4
    mr r3, r31
    bl fn_800FBA1C
    b lbl_800FC140
lbl_800FC124:
    li r0, 0xf1
    stw r0, 0x4(r31)
lbl_800FC12C:
    lwz r3, 0x8(r31)
    bl fn_801D7E68
    li r0, -0x1
    li r30, 0x1
    stw r0, 0x4(r31)
lbl_800FC140:
    mr r3, r30
lbl_800FC144:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800FC160() {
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
    stmw r19, 0x5c(r1)
    lis r4, lbl_802233A8@ha
    mr r29, r3
    addi r3, r4, lbl_802233A8@l
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_800FC1C0
    li r3, 0x0
    b lbl_800FC6A8
lbl_800FC1C0:
    lis r4, lbl_802261D8@ha
    lis r3, lbl_80213298@ha
    addi r5, r4, lbl_802261D8@l
    li r4, 0x808
    lwz r0, 0x90(r5)
    addi r3, r3, lbl_80213298@l
    slwi r0, r0, 3
    lwzx r3, r3, r0
    bl fn_800710B0
    mr. r26, r3
    bne lbl_800FC1F4
    li r3, 0x0
    b lbl_800FC6A8
lbl_800FC1F4:
    lis r4, fn_800FBFD8@ha
    li r3, 0x10
    addi r4, r4, fn_800FBFD8@l
    li r5, 0x78
    bl fn_80015004
    mr. r31, r3
    bne lbl_800FC218
    li r3, 0x0
    b lbl_800FC6A8
lbl_800FC218:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_800FB8E0@ha
    li r5, 0x19
    addi r4, r4, fn_800FB8E0@l
    mr r19, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, fn_800FB3A0@ha
    mr r3, r19
    addi r5, r4, fn_800FB3A0@l
    mr r6, r31
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r31
    li r4, 0x0
    li r5, 0x78
    bl memset
    li r7, 0x1
    lis r4, 0x4330
    stw r7, 0x40(r31)
    addi r6, r31, 0x40
    addi r5, r31, 0x4c
    addi r3, r31, 0x58
    stw r6, 0x44(r31)
    li r0, 0x0
    lfs f0, lbl_8027A134(r2)
    stw r6, 0x48(r31)
    lfd f4, lbl_8027A148(r2)
    stw r7, 0x4c(r31)
    lfd f5, lbl_8027A158(r2)
    stw r5, 0x50(r31)
    lfs f1, lbl_8027A160(r2)
    stw r5, 0x54(r31)
    stw r7, 0x58(r31)
    stw r3, 0x5c(r31)
    stw r3, 0x60(r31)
    lwz r3, 0x0(r29)
    stw r4, 0x18(r1)
    stw r3, 0x0(r31)
    stw r0, 0x4(r31)
    stw r19, 0x8(r31)
    stw r26, 0xc(r31)
    lwz r0, 0x4(r29)
    stw r4, 0x10(r1)
    stw r0, 0x24(r31)
    lwz r0, 0x8(r29)
    stw r4, 0x8(r1)
    stw r0, 0x30(r31)
    lfs f2, 0xc(r29)
    stw r4, 0x20(r1)
    stfs f2, 0x34(r31)
    stfs f0, 0x38(r31)
    lwz r0, 0x10(r29)
    lwz r3, 0x14(r29)
    xoris r0, r0, 0x8000
    lwz r5, 0x18(r29)
    stw r0, 0x1c(r1)
    xoris r0, r3, 0x8000
    xoris r3, r5, 0x8000
    stw r0, 0x14(r1)
    lfd f0, 0x18(r1)
    stw r3, 0xc(r1)
    fsubs f0, f0, f4
    lfd f2, 0x10(r1)
    lfd f3, 0x8(r1)
    fsubs f2, f2, f4
    stw r4, 0x30(r1)
    fmul f0, f5, f0
    stw r4, 0x40(r1)
    fsubs f3, f3, f4
    fmul f2, f5, f2
    fmul f3, f5, f3
    frsp f0, f0
    frsp f2, f2
    frsp f3, f3
    stfs f0, 0x10(r31)
    stfs f2, 0x14(r31)
    stfs f3, 0x18(r31)
    lwz r0, 0x1c(r29)
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f4
    fmul f0, f5, f0
    fctiwz f0, f0
    stfd f0, 0x28(r1)
    lwz r0, 0x2c(r1)
    sth r0, 0x28(r31)
    lwz r0, 0x20(r29)
    xoris r0, r0, 0x8000
    stw r0, 0x34(r1)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f4
    fmul f0, f5, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r0, 0x3c(r1)
    sth r0, 0x2a(r31)
    lwz r0, 0x24(r29)
    xoris r0, r0, 0x8000
    stw r0, 0x44(r1)
    lfd f0, 0x40(r1)
    fsubs f0, f0, f4
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x48(r1)
    lwz r0, 0x4c(r1)
    stw r0, 0x64(r31)
    lwz r0, 0x30(r31)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r5, 0x24(r31)
    slwi r4, r0, 6
    addi r0, r4, 0x70
    mullw r19, r5, r0
    mr r4, r19
    bl M_Alloc_Full
    mr r5, r19
    mr r22, r3
    li r4, 0x0
    bl memset
    stw r22, 0x3c(r31)
    addi r26, r31, 0x40
    lfd f31, lbl_8027A148(r2)
    addi r27, r31, 0x58
    lfs f28, lbl_8027A140(r2)
    li r20, 0x0
    lfs f29, lbl_8027A134(r2)
    lis r28, 0x4330
    lfs f30, lbl_8027A150(r2)
    b lbl_800FC654
lbl_800FC434:
    lwz r3, 0x48(r31)
    addi r5, r22, 0x4
    addi r4, r22, 0x1c
    li r0, 0x0
    stw r5, 0x4(r3)
    mr r25, r22
    addi r21, r22, 0x70
    stw r22, 0x4(r22)
    stw r26, 0x8(r22)
    lwz r3, 0x48(r31)
    stw r3, 0xc(r22)
    stw r5, 0x48(r31)
    lwz r3, 0x60(r31)
    stw r4, 0x4(r3)
    stw r22, 0x1c(r22)
    stw r27, 0x20(r22)
    lwz r3, 0x60(r31)
    stw r3, 0x24(r22)
    stw r4, 0x60(r31)
    stw r31, 0x0(r22)
    stb r0, 0x30(r22)
    lfs f27, 0x28(r29)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lfs f0, 0x2c(r29)
    stw r0, 0x4c(r1)
    fsubs f0, f0, f27
    lfs f26, 0x30(r29)
    stw r28, 0x48(r1)
    lfd f1, 0x48(r1)
    fsubs f1, f1, f31
    fmuls f0, f0, f1
    fdivs f0, f0, f28
    fadds f27, f27, f0
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lfs f0, 0x34(r29)
    stw r0, 0x44(r1)
    fmr f1, f27
    fsubs f0, f0, f26
    addi r3, r22, 0x34
    stw r28, 0x40(r1)
    lfd f2, 0x40(r1)
    fsubs f2, f2, f31
    fmuls f0, f0, f2
    fdivs f0, f0, f28
    fadds f2, f26, f0
    bl fn_800E3D88
    stfs f30, 0x64(r22)
    li r19, 0x0
    li r24, 0x0
    stfs f30, 0x68(r22)
    stfs f30, 0x6c(r22)
    lwz r0, 0x30(r31)
    slwi r0, r0, 6
    stw r21, 0x2c(r22)
    add r22, r21, r0
    b lbl_800FC644
lbl_800FC51C:
    lwz r0, 0x2c(r25)
    lfs f26, 0x38(r29)
    add r21, r0, r24
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lfs f0, 0x3c(r29)
    stw r0, 0x4c(r1)
    li r0, 0x0
    fsubs f0, f0, f26
    stw r28, 0x48(r1)
    lfd f1, 0x48(r1)
    fsubs f1, f1, f31
    fmuls f0, f0, f1
    fdivs f0, f0, f28
    fadds f0, f26, f0
    stfs f0, 0x18(r21)
    stb r0, 0x1c(r21)
    stfs f29, 0x20(r21)
    lfs f26, 0x40(r29)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lfs f0, 0x44(r29)
    stw r0, 0x44(r1)
    fsubs f0, f0, f26
    stw r28, 0x40(r1)
    lfd f1, 0x40(r1)
    fsubs f1, f1, f31
    fmuls f0, f0, f1
    fdivs f0, f0, f28
    fadds f0, f26, f0
    stfs f0, 0x24(r21)
    lwz r23, 0x48(r29)
    bl HSD_Rand
    lwz r0, 0x4c(r29)
    clrlwi r3, r3, 16
    subf r0, r23, r0
    mullw r0, r0, r3
    srawi r0, r0, 16
    addze r0, r0
    add r0, r23, r0
    sth r0, 0x28(r21)
    lwz r23, 0x50(r29)
    bl HSD_Rand
    lwz r0, 0x54(r29)
    clrlwi r3, r3, 16
    subf r0, r23, r0
    mullw r0, r0, r3
    srawi r0, r0, 16
    addze r0, r0
    add r0, r23, r0
    sth r0, 0x2a(r21)
    lwz r23, 0x58(r29)
    bl HSD_Rand
    lwz r0, 0x5c(r29)
    clrlwi r3, r3, 16
    subf r0, r23, r0
    mullw r0, r0, r3
    srawi r0, r0, 16
    addze r0, r0
    add r0, r23, r0
    sth r0, 0x2c(r21)
    lhz r4, 0x2c(r21)
    lhz r0, 0x2a(r21)
    lhz r3, 0x28(r21)
    add r0, r0, r4
    add r0, r3, r0
    cmpw r0, r30
    bgt lbl_800FC634
    cmpwi r19, 0x0
    bne lbl_800FC63C
lbl_800FC634:
    sth r19, 0x28(r25)
    mr r30, r0
lbl_800FC63C:
    addi r24, r24, 0x40
    addi r19, r19, 0x1
lbl_800FC644:
    lwz r0, 0x30(r31)
    cmpw r19, r0
    blt lbl_800FC51C
    addi r20, r20, 0x1
lbl_800FC654:
    lwz r0, 0x24(r31)
    cmpw r20, r0
    blt lbl_800FC434
    lfs f0, 0x10(r31)
    srwi r0, r30, 31
    add r0, r0, r30
    stfs f0, 0x6c(r31)
    srawi r19, r0, 1
    lfs f0, 0x14(r31)
    stfs f0, 0x70(r31)
    lfs f0, 0x18(r31)
    stfs f0, 0x74(r31)
    bl HSD_Rand
    clrlwi r3, r3, 16
    subf r0, r19, r30
    mullw r0, r0, r3
    mr r3, r31
    srawi r0, r0, 16
    addze r0, r0
    add r0, r19, r0
    stw r0, 0x68(r31)
lbl_800FC6A8:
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
    lmw r19, 0x5c(r1)
    lwz r0, 0xf4(r1)
    mtlr r0
    addi r1, r1, 0xf0
    blr
}

asm void fn_800FC6EC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x3c(r31)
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

asm void fn_800FC72C() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stmw r27, 0x4c(r1)
    mr r31, r4
    mr r30, r3
    lis r29, 0xcc01
    lwz r27, 0x54(r4)
    b lbl_800FC904
lbl_800FC750:
    lwz r3, 0xc(r31)
    li r6, 0x0
    lbz r4, 0x30(r28)
    li r7, 0x0
    lwz r3, 0x4(r3)
    mr r5, r4
    bl fn_800E592C
    lfs f1, 0xa0(r28)
    mr r3, r30
    addi r4, r28, 0x34
    addi r5, r28, 0x64
    addi r6, r28, 0x94
    bl fn_800E38A4
    lwz r0, 0x30(r31)
    li r3, 0x80
    li r4, 0x0
    rlwinm r5, r0, 2, 16, 29
    bl GXBegin
    li r9, 0x0
    li r7, 0x0
    b lbl_800FC8F4
lbl_800FC7A4:
    lwz r0, 0x2c(r28)
    li r6, 0xff
    lfs f1, 0x64(r28)
    li r5, 0x0
    add r8, r0, r7
    lfs f0, 0x68(r28)
    lfs f6, 0xc(r8)
    li r4, 0x1
    lfs f3, 0x10(r8)
    li r3, 0x2
    fadds f12, f6, f1
    lfs f2, 0x70(r28)
    fadds f11, f3, f0
    lfs f1, 0x74(r28)
    fadds f8, f6, f2
    lfs f0, 0x7c(r28)
    fadds f7, f3, f1
    lfs f4, 0x24(r8)
    fadds f5, f6, f0
    lfs f2, 0x80(r28)
    fctiwz f13, f4
    lfs f1, 0x88(r28)
    fadds f4, f3, f2
    lfs f0, 0x8c(r28)
    fadds f2, f6, f1
    lfs f10, 0x14(r8)
    fadds f1, f3, f0
    lfs f9, 0x6c(r28)
    lfs f6, 0x78(r28)
    fadds f9, f10, f9
    lfs f3, 0x84(r28)
    li r0, 0x3
    lfs f0, 0x90(r28)
    fadds f6, f10, f6
    stfd f13, 0x38(r1)
    fadds f3, f10, f3
    addi r7, r7, 0x30
    stfs f12, -0x8000(r29)
    fadds f0, f10, f0
    lwz r8, 0x3c(r1)
    addi r9, r9, 0x1
    stfs f11, -0x8000(r29)
    stfs f9, -0x8000(r29)
    stb r6, -0x8000(r29)
    stb r6, -0x8000(r29)
    stb r6, -0x8000(r29)
    stb r8, -0x8000(r29)
    stb r5, -0x8000(r29)
    stfs f8, -0x8000(r29)
    stfs f7, -0x8000(r29)
    stfs f6, -0x8000(r29)
    stb r6, -0x8000(r29)
    stb r6, -0x8000(r29)
    stb r6, -0x8000(r29)
    stb r8, -0x8000(r29)
    stb r4, -0x8000(r29)
    stfs f5, -0x8000(r29)
    stfs f4, -0x8000(r29)
    stfs f3, -0x8000(r29)
    stb r6, -0x8000(r29)
    stb r6, -0x8000(r29)
    stb r6, -0x8000(r29)
    stb r8, -0x8000(r29)
    stb r3, -0x8000(r29)
    stfs f2, -0x8000(r29)
    stfs f1, -0x8000(r29)
    stfs f0, -0x8000(r29)
    stb r6, -0x8000(r29)
    stb r6, -0x8000(r29)
    stb r6, -0x8000(r29)
    stb r8, -0x8000(r29)
    stfs f12, 0x8(r1)
    stfs f11, 0xc(r1)
    stfs f9, 0x10(r1)
    stfs f8, 0x14(r1)
    stfs f7, 0x18(r1)
    stfs f6, 0x1c(r1)
    stfs f5, 0x20(r1)
    stfs f4, 0x24(r1)
    stfs f3, 0x28(r1)
    stfs f2, 0x2c(r1)
    stfs f1, 0x30(r1)
    stfs f0, 0x34(r1)
    stb r0, -0x8000(r29)
lbl_800FC8F4:
    lwz r0, 0x30(r31)
    cmpw r9, r0
    blt lbl_800FC7A4
    lwz r27, 0x8(r27)
lbl_800FC904:
    lwz r28, 0x0(r27)
    cmplwi r28, 0x1
    bne lbl_800FC750
    lmw r27, 0x4c(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_800FC924() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    mr r31, r3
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
    lwz r0, lbl_8027A0E4(r2)
    addi r4, r1, 0xc
    li r3, 0x4
    stw r0, 0xc(r1)
    bl GXSetChanAmbColor
    lwz r0, lbl_8027A0E8(r2)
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
    mr r3, r31
    addi r4, r1, 0x10
    bl HSD_CObjGetViewingMtx
    addi r3, r1, 0x10
    li r4, 0x0
    bl GXLoadPosMtxImm
    li r3, 0x0
    bl GXSetCurrentMtx
    li r3, 0x0
    bl GXSetCullMode
    bl fn_80066ECC
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800FCAFC() {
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
    bne lbl_800FCC30
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    blt lbl_800FCC30
    mr r4, r31
    bl fn_8010197C
    cmpwi r3, 0x0
    beq lbl_800FCC30
    li r3, 0x0
    bl fn_8004F460
    cmpwi r3, 0x0
    bne lbl_800FCC30
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r0, 0x2e(r3)
    clrlwi. r0, r0, 31
    beq lbl_800FCC30
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    lwz r3, 0x3c(r3)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_800FCC30
    mr r3, r30
    mr r4, r31
    bl fn_800FC924
    lis r4, lbl_80202B60@ha
    li r3, 0xd
    addi r4, r4, lbl_80202B60@l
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
    bl fn_800FC72C
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_800FCC30:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800FCC48() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stfd f31, 0x20(r1)
    psq_st f31, 0x28(r1), 0, 0
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r30, r3
    lfd f31, lbl_8027A120(r2)
    lwz r31, 0x54(r3)
    b lbl_800FCDC4
lbl_800FCC78:
    lfs f1, 0xa0(r29)
    addi r3, r29, 0xa8
    lfs f0, 0xa4(r29)
    fadds f0, f1, f0
    stfs f0, 0xa0(r29)
    bl fn_800E3440
    lfs f0, 0xb0(r29)
    li r6, 0x0
    li r3, 0x0
    stfs f0, 0x94(r29)
    stfs f0, 0x98(r29)
    stfs f0, 0x9c(r29)
    b lbl_800FCD14
lbl_800FCCAC:
    lwz r0, 0x2c(r29)
    add r4, r0, r3
    lfs f1, 0xc(r4)
    lfs f0, 0x18(r4)
    fadds f0, f1, f0
    stfs f0, 0xc(r4)
    lfs f1, 0x10(r4)
    lfs f0, 0x1c(r4)
    fadds f0, f1, f0
    stfs f0, 0x10(r4)
    lfs f1, 0x14(r4)
    lfs f0, 0x20(r4)
    fadds f0, f1, f0
    stfs f0, 0x14(r4)
    lfs f1, 0x24(r4)
    lfs f0, 0x28(r4)
    fsubs f0, f1, f0
    stfs f0, 0x24(r4)
    lfs f0, 0x24(r4)
    fcmpo cr0, f0, f31
    cror eq, lt, eq
    bne lbl_800FCD0C
    lfs f0, lbl_8027A134(r2)
    stfs f0, 0x24(r4)
lbl_800FCD0C:
    addi r3, r3, 0x30
    addi r6, r6, 0x1
lbl_800FCD14:
    lwz r5, 0x30(r30)
    cmpw r6, r5
    blt lbl_800FCCAC
    lwz r0, 0x28(r29)
    lwz r4, 0x2c(r29)
    mulli r3, r0, 0x30
    addi r0, r3, 0x24
    lfsx f0, r4, r0
    fcmpo cr0, f0, f31
    cror eq, lt, eq
    bne lbl_800FCDC0
    cmpwi r5, 0x0
    li r4, 0x0
    ble lbl_800FCD8C
    cmpwi r5, 0x8
    subi r3, r5, 0x8
    ble lbl_800FCD74
    addi r0, r3, 0x7
    srwi r0, r0, 3
    mtctr r0
    cmpwi r3, 0x0
    ble lbl_800FCD74
lbl_800FCD6C:
    addi r4, r4, 0x8
    bdnz lbl_800FCD6C
lbl_800FCD74:
    subf r0, r4, r5
    mtctr r0
    cmpw r4, r5
    bge lbl_800FCD8C
lbl_800FCD84:
    addi r4, r4, 0x1
    bdnz lbl_800FCD84
lbl_800FCD8C:
    lwz r5, 0x14(r29)
    addi r4, r29, 0x1c
    lwz r3, 0x18(r29)
    addi r0, r30, 0x58
    stw r3, 0x8(r5)
    stw r5, 0x4(r3)
    lwz r3, 0x60(r30)
    stw r4, 0x4(r3)
    stw r29, 0x1c(r29)
    stw r0, 0x20(r29)
    lwz r0, 0x60(r30)
    stw r0, 0x24(r29)
    stw r4, 0x60(r30)
lbl_800FCDC0:
    lwz r31, 0x8(r31)
lbl_800FCDC4:
    lwz r29, 0x0(r31)
    cmplwi r29, 0x1
    bne lbl_800FCC78
    psq_l f31, 0x28(r1), 0, 0
    lwz r0, 0x34(r1)
    lfd f31, 0x20(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800FCDF4() {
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
    stfd f26, 0x70(r1)
    psq_st f26, 0x78(r1), 0, 0
    stfd f25, 0x60(r1)
    psq_st f25, 0x68(r1), 0, 0
    stmw r23, 0x3c(r1)
    mr r29, r3
    lfs f25, lbl_8027A150(r2)
    lfs f1, 0x38(r3)
    lfs f0, 0x34(r3)
    fadds f0, f1, f0
    stfs f0, 0x38(r3)
    lfs f0, 0x38(r3)
    fcmpo cr0, f0, f25
    blt lbl_800FCFEC
    lis r3, lbl_802133D0@ha
    lwz r30, 0x60(r29)
    lfd f26, lbl_8027A148(r2)
    addi r26, r3, lbl_802133D0@l
    lfs f27, lbl_8027A13C(r2)
    addi r28, r29, 0x4c
    lfs f28, lbl_8027A140(r2)
    lis r27, 0x4330
    lfs f29, lbl_8027A138(r2)
    lfs f30, lbl_8027A134(r2)
    lfd f31, lbl_8027A108(r2)
    b lbl_800FCFE0
lbl_800FCE90:
    lfs f1, lbl_8027A150(r2)
    addi r3, r31, 0xa8
    bl fn_800E3684
    lfs f1, lbl_8027A150(r2)
    mr r4, r26
    addi r3, r31, 0xa8
    bl fn_800E3608
    li r23, 0x0
    li r25, 0x0
    b lbl_800FCF88
lbl_800FCEB8:
    lwz r0, 0x2c(r31)
    add r24, r0, r25
    lfs f0, 0x2c(r24)
    stfs f0, 0x24(r24)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r27, 0x18(r1)
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    stfs f30, 0xc(r1)
    fsubs f0, f0, f26
    fmuls f0, f27, f0
    fdivs f0, f0, f28
    fadds f0, f29, f0
    stfs f0, 0x8(r1)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lhz r3, 0x2a(r29)
    stw r0, 0x24(r1)
    addi r25, r25, 0x30
    lhz r0, 0x28(r29)
    addi r23, r23, 0x1
    stw r27, 0x20(r1)
    lfs f4, 0x8(r1)
    lfd f0, 0x20(r1)
    stw r3, 0x2c(r1)
    fsubs f2, f0, f26
    lfs f1, 0x10(r29)
    stw r27, 0x28(r1)
    frsp f0, f30
    fmuls f5, f27, f2
    lfd f2, 0x28(r1)
    stw r0, 0x34(r1)
    fsubs f3, f2, f31
    fdivs f5, f5, f28
    stw r27, 0x30(r1)
    lfd f2, 0x30(r1)
    fmuls f3, f4, f3
    fadds f4, f29, f5
    fsubs f2, f2, f31
    fadds f1, f1, f3
    stfs f3, 0x8(r1)
    fmuls f2, f4, f2
    stfs f4, 0x10(r1)
    stfs f1, 0xc(r24)
    lfs f1, 0x14(r29)
    stfs f2, 0x10(r1)
    fadds f0, f1, f0
    stfs f0, 0x10(r24)
    lfs f0, 0x18(r29)
    fadds f0, f0, f2
    stfs f0, 0x14(r24)
lbl_800FCF88:
    lwz r0, 0x30(r29)
    cmpw r23, r0
    blt lbl_800FCEB8
    lwz r5, 0x20(r31)
    addi r4, r31, 0x10
    lwz r3, 0x24(r31)
    stw r3, 0x8(r5)
    stw r5, 0x4(r3)
    lwz r3, 0x54(r29)
    stw r4, 0x4(r3)
    stw r31, 0x10(r31)
    stw r28, 0x14(r31)
    lwz r0, 0x54(r29)
    stw r0, 0x18(r31)
    stw r4, 0x54(r29)
    lfs f0, 0x38(r29)
    fsubs f0, f0, f25
    stfs f0, 0x38(r29)
    lfs f0, 0x38(r29)
    fcmpo cr0, f0, f25
    blt lbl_800FCFEC
    lwz r30, 0x8(r30)
lbl_800FCFE0:
    lwz r31, 0x0(r30)
    cmplwi r31, 0x1
    bne lbl_800FCE90
lbl_800FCFEC:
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
    psq_l f26, 0x78(r1), 0, 0
    lfd f26, 0x70(r1)
    psq_l f25, 0x68(r1), 0, 0
    lfd f25, 0x60(r1)
    lmw r23, 0x3c(r1)
    lwz r0, 0xd4(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}

asm void fn_800FD038() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    beq lbl_800FD0B8
    clrlwi. r0, r4, 31
    beq lbl_800FD078
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_800FD1A4
lbl_800FD078:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_800FD0B0
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_800FD0B0
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x58(r3)
    cmpwi r0, 0x3e9
    bne lbl_800FD0B0
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_800FD1A4
lbl_800FD0B0:
    li r3, 0x0
    b lbl_800FD1A4
lbl_800FD0B8:
    lwz r0, 0x4(r31)
    cmpwi r0, 0xf2
    bge lbl_800FD0CC
    cmpwi r0, 0xf0
    bge lbl_800FD0FC
lbl_800FD0CC:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    beq lbl_800FD0E4
    li r3, 0x0
    b lbl_800FD1A4
lbl_800FD0E4:
    li r3, 0x0
    bl fn_8004F460
    cmpwi r3, 0x0
    beq lbl_800FD0FC
    li r3, 0x0
    b lbl_800FD1A4
lbl_800FD0FC:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x2
    beq lbl_800FD170
    bge lbl_800FD11C
    cmpwi r0, 0x0
    beq lbl_800FD134
    bge lbl_800FD13C
    b lbl_800FD1A0
lbl_800FD11C:
    cmpwi r0, 0xf1
    beq lbl_800FD18C
    bge lbl_800FD1A0
    cmpwi r0, 0xf0
    bge lbl_800FD184
    b lbl_800FD1A0
lbl_800FD134:
    li r0, 0x1
    stw r0, 0x4(r31)
lbl_800FD13C:
    li r29, 0x0
    b lbl_800FD158
lbl_800FD144:
    mr r3, r31
    bl fn_800FCDF4
    mr r3, r31
    bl fn_800FCC48
    addi r29, r29, 0x1
lbl_800FD158:
    lwz r0, 0x68(r31)
    cmpw r29, r0
    blt lbl_800FD144
    li r0, 0x2
    stw r0, 0x4(r31)
    b lbl_800FD1A0
lbl_800FD170:
    mr r3, r31
    bl fn_800FCDF4
    mr r3, r31
    bl fn_800FCC48
    b lbl_800FD1A0
lbl_800FD184:
    li r0, 0xf1
    stw r0, 0x4(r31)
lbl_800FD18C:
    lwz r3, 0x8(r31)
    bl fn_801D7E68
    li r0, -0x1
    li r30, 0x1
    stw r0, 0x4(r31)
lbl_800FD1A0:
    mr r3, r30
lbl_800FD1A4:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800FD1C0() {
    nofralloc
    stwu r1, -0x170(r1)
    mflr r0
    stw r0, 0x174(r1)
    stfd f31, 0x160(r1)
    psq_st f31, 0x168(r1), 0, 0
    stfd f30, 0x150(r1)
    psq_st f30, 0x158(r1), 0, 0
    stfd f29, 0x140(r1)
    psq_st f29, 0x148(r1), 0, 0
    stfd f28, 0x130(r1)
    psq_st f28, 0x138(r1), 0, 0
    stfd f27, 0x120(r1)
    psq_st f27, 0x128(r1), 0, 0
    stfd f26, 0x110(r1)
    psq_st f26, 0x118(r1), 0, 0
    stfd f25, 0x100(r1)
    psq_st f25, 0x108(r1), 0, 0
    stfd f24, 0xf0(r1)
    psq_st f24, 0xf8(r1), 0, 0
    stfd f23, 0xe0(r1)
    psq_st f23, 0xe8(r1), 0, 0
    stfd f22, 0xd0(r1)
    psq_st f22, 0xd8(r1), 0, 0
    stfd f21, 0xc0(r1)
    psq_st f21, 0xc8(r1), 0, 0
    stfd f20, 0xb0(r1)
    psq_st f20, 0xb8(r1), 0, 0
    stfd f19, 0xa0(r1)
    psq_st f19, 0xa8(r1), 0, 0
    stfd f18, 0x90(r1)
    psq_st f18, 0x98(r1), 0, 0
    stmw r20, 0x60(r1)
    lis r4, lbl_802233A8@ha
    mr r31, r3
    addi r3, r4, lbl_802233A8@l
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_800FD260
    li r3, 0x0
    b lbl_800FD908
lbl_800FD260:
    lis r3, lbl_802261D8@ha
    lis r5, lbl_80213298@ha
    addi r3, r3, lbl_802261D8@l
    li r4, 0x808
    lwz r0, 0x90(r3)
    addi r3, r5, lbl_80213298@l
    slwi r0, r0, 3
    add r3, r3, r0
    lwz r3, 0x4(r3)
    bl fn_800710B0
    mr. r27, r3
    bne lbl_800FD298
    li r3, 0x0
    b lbl_800FD908
lbl_800FD298:
    lis r4, fn_800FD038@ha
    li r3, 0x10
    addi r4, r4, fn_800FD038@l
    li r5, 0x78
    bl fn_80015004
    mr. r23, r3
    bne lbl_800FD2BC
    li r3, 0x0
    b lbl_800FD908
lbl_800FD2BC:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_800FCAFC@ha
    li r5, 0x19
    addi r4, r4, fn_800FCAFC@l
    mr r20, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, fn_800FC6EC@ha
    mr r3, r20
    addi r5, r4, fn_800FC6EC@l
    mr r6, r23
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r23
    li r4, 0x0
    li r5, 0x78
    bl memset
    li r7, 0x1
    lis r4, 0x4330
    stw r7, 0x40(r23)
    addi r6, r23, 0x40
    addi r5, r23, 0x4c
    addi r3, r23, 0x58
    stw r6, 0x44(r23)
    li r0, 0x0
    lfs f0, lbl_8027A134(r2)
    stw r6, 0x48(r23)
    lfd f4, lbl_8027A148(r2)
    stw r7, 0x4c(r23)
    lfd f5, lbl_8027A158(r2)
    stw r5, 0x50(r23)
    lfs f1, lbl_8027A160(r2)
    stw r5, 0x54(r23)
    stw r7, 0x58(r23)
    stw r3, 0x5c(r23)
    stw r3, 0x60(r23)
    lwz r3, 0x0(r31)
    stw r4, 0x28(r1)
    stw r3, 0x0(r23)
    stw r0, 0x4(r23)
    stw r20, 0x8(r23)
    stw r27, 0xc(r23)
    lwz r0, 0x4(r31)
    stw r4, 0x20(r1)
    stw r0, 0x24(r23)
    lwz r0, 0x8(r31)
    stw r4, 0x18(r1)
    stw r0, 0x30(r23)
    lfs f2, 0xc(r31)
    stw r4, 0x30(r1)
    stfs f2, 0x34(r23)
    stfs f0, 0x38(r23)
    lwz r0, 0x10(r31)
    lwz r3, 0x14(r31)
    xoris r0, r0, 0x8000
    lwz r5, 0x18(r31)
    stw r0, 0x2c(r1)
    xoris r0, r3, 0x8000
    xoris r3, r5, 0x8000
    stw r0, 0x24(r1)
    lfd f0, 0x28(r1)
    stw r3, 0x1c(r1)
    fsubs f0, f0, f4
    lfd f2, 0x20(r1)
    lfd f3, 0x18(r1)
    fsubs f2, f2, f4
    stw r4, 0x40(r1)
    fmul f0, f5, f0
    stw r4, 0x50(r1)
    fsubs f3, f3, f4
    fmul f2, f5, f2
    fmul f3, f5, f3
    frsp f0, f0
    frsp f2, f2
    frsp f3, f3
    stfs f0, 0x10(r23)
    stfs f2, 0x14(r23)
    stfs f3, 0x18(r23)
    lwz r0, 0x1c(r31)
    xoris r0, r0, 0x8000
    stw r0, 0x34(r1)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f4
    fmul f0, f5, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r0, 0x3c(r1)
    sth r0, 0x28(r23)
    lwz r0, 0x20(r31)
    xoris r0, r0, 0x8000
    stw r0, 0x44(r1)
    lfd f0, 0x40(r1)
    fsubs f0, f0, f4
    fmul f0, f5, f0
    fctiwz f0, f0
    stfd f0, 0x48(r1)
    lwz r0, 0x4c(r1)
    sth r0, 0x2a(r23)
    lwz r0, 0x2c(r31)
    xoris r0, r0, 0x8000
    stw r0, 0x54(r1)
    lfd f0, 0x50(r1)
    fsubs f0, f0, f4
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x58(r1)
    lwz r0, 0x5c(r1)
    stw r0, 0x64(r23)
    lwz r0, 0x30(r23)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r5, 0x24(r23)
    mulli r4, r0, 0x30
    addi r0, r4, 0xd4
    mullw r20, r5, r0
    mr r4, r20
    bl M_Alloc_Full
    mr r5, r20
    mr r24, r3
    li r4, 0x0
    bl memset
    stw r24, 0x3c(r23)
    lis r3, lbl_802133D0@ha
    lfs f0, lbl_8027A174(r2)
    addi r27, r23, 0x40
    lfs f19, 0x24(r31)
    addi r28, r23, 0x58
    lfs f18, 0x28(r31)
    addi r29, r3, lbl_802133D0@l
    lfd f26, lbl_8027A148(r2)
    li r21, 0x0
    fadds f1, f19, f18
    lfs f27, lbl_8027A13C(r2)
    fsubs f22, f18, f19
    lfs f28, lbl_8027A140(r2)
    lfs f29, lbl_8027A138(r2)
    lis r30, 0x4330
    fmuls f0, f1, f0
    lfs f30, lbl_8027A134(r2)
    lfd f31, lbl_8027A108(r2)
    lfs f25, lbl_8027A178(r2)
    fadds f24, f0, f0
    fneg f23, f0
    b lbl_800FD7E4
lbl_800FD50C:
    lwz r3, 0x48(r23)
    addi r5, r24, 0x4
    addi r4, r24, 0x1c
    mr r26, r24
    stw r5, 0x4(r3)
    addi r22, r24, 0xd4
    stw r24, 0x4(r24)
    stw r27, 0x8(r24)
    lwz r0, 0x48(r23)
    stw r0, 0xc(r24)
    stw r5, 0x48(r23)
    lwz r3, 0x60(r23)
    stw r4, 0x4(r3)
    stw r24, 0x1c(r24)
    stw r28, 0x20(r24)
    lwz r0, 0x60(r23)
    stw r0, 0x24(r24)
    stw r4, 0x60(r23)
    stw r23, 0x0(r24)
    lwz r25, 0x48(r31)
    bl HSD_Rand
    lwz r0, 0x4c(r31)
    clrlwi r3, r3, 16
    subf r0, r25, r0
    mullw r0, r0, r3
    srawi r0, r0, 16
    addze r0, r0
    add r0, r25, r0
    stb r0, 0x30(r24)
    lfs f21, 0x30(r31)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lfs f0, 0x34(r31)
    stw r0, 0x5c(r1)
    addi r3, r24, 0x34
    fsubs f0, f0, f21
    stw r30, 0x58(r1)
    lfd f1, 0x58(r1)
    fsubs f1, f1, f26
    fmuls f0, f0, f1
    fdivs f0, f0, f28
    fadds f1, f21, f0
    fmr f2, f1
    bl fn_800E3D88
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r30, 0x50(r1)
    lfs f1, lbl_8027A150(r2)
    addi r3, r24, 0xa8
    stw r0, 0x54(r1)
    lfd f0, 0x50(r1)
    fsubs f0, f0, f26
    fmuls f0, f25, f0
    fdivs f0, f0, f28
    stfs f0, 0xa0(r24)
    lfs f0, 0x38(r31)
    stfs f0, 0xa4(r24)
    bl fn_800E3684
    lfs f1, lbl_8027A150(r2)
    mr r4, r29
    addi r3, r24, 0xa8
    bl fn_800E3608
    lwz r0, 0x30(r23)
    li r20, 0x0
    li r25, 0x0
    mulli r0, r0, 0x30
    stw r22, 0x2c(r24)
    add r24, r22, r0
    b lbl_800FD7D4
lbl_800FD620:
    lwz r0, 0x2c(r26)
    add r22, r0, r25
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r30, 0x58(r1)
    stw r0, 0x5c(r1)
    lfd f0, 0x58(r1)
    stfs f30, 0xc(r1)
    fsubs f0, f0, f26
    fmuls f0, f27, f0
    fdivs f0, f0, f28
    fadds f0, f29, f0
    stfs f0, 0x8(r1)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lhz r3, 0x2a(r23)
    stw r0, 0x54(r1)
    lhz r0, 0x28(r23)
    stw r30, 0x50(r1)
    lfs f4, 0x8(r1)
    lfd f0, 0x50(r1)
    stw r3, 0x4c(r1)
    fsubs f2, f0, f26
    lfs f1, 0x10(r23)
    stw r30, 0x48(r1)
    frsp f0, f30
    fmuls f5, f27, f2
    lfd f2, 0x48(r1)
    stw r0, 0x44(r1)
    fsubs f3, f2, f31
    fdivs f5, f5, f28
    stw r30, 0x40(r1)
    lfd f2, 0x40(r1)
    fmuls f3, f4, f3
    fadds f4, f29, f5
    fsubs f2, f2, f31
    fadds f1, f1, f3
    stfs f3, 0x8(r1)
    fmuls f2, f4, f2
    stfs f4, 0x10(r1)
    stfs f1, 0x0(r22)
    lfs f1, 0x14(r23)
    stfs f2, 0x10(r1)
    fadds f0, f1, f0
    stfs f0, 0x4(r22)
    lfs f0, 0x18(r23)
    fadds f0, f0, f2
    stfs f0, 0x8(r22)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r30, 0x38(r1)
    stw r0, 0x3c(r1)
    lfd f0, 0x38(r1)
    fsubs f0, f0, f26
    fmuls f0, f24, f0
    fdivs f0, f0, f28
    fadds f0, f23, f0
    stfs f0, 0x18(r22)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r30, 0x30(r1)
    stw r0, 0x34(r1)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f26
    fmuls f0, f22, f0
    fdivs f0, f0, f28
    fadds f0, f19, f0
    stfs f0, 0x1c(r22)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r30, 0x28(r1)
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    stw r30, 0x20(r1)
    fsubs f0, f0, f26
    fmuls f0, f24, f0
    fdivs f0, f0, f28
    fadds f0, f23, f0
    stfs f0, 0x20(r22)
    lwz r0, 0x3c(r31)
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f26
    stfs f0, 0x24(r22)
    lfs f21, 0x40(r31)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lfs f0, 0x44(r31)
    stw r0, 0x1c(r1)
    fsubs f0, f0, f21
    stw r30, 0x18(r1)
    lfd f1, 0x18(r1)
    fsubs f1, f1, f26
    fmuls f0, f0, f1
    fdivs f0, f0, f28
    fadds f0, f21, f0
    stfs f0, 0x28(r22)
    lfs f0, 0x24(r22)
    stfs f0, 0x2c(r22)
    lfs f0, 0x28(r22)
    fcmpo cr0, f0, f20
    blt lbl_800FD7C4
    cmpwi r20, 0x0
    bne lbl_800FD7CC
lbl_800FD7C4:
    stw r20, 0x28(r26)
    lfs f20, 0x28(r22)
lbl_800FD7CC:
    addi r25, r25, 0x30
    addi r20, r20, 0x1
lbl_800FD7D4:
    lwz r0, 0x30(r23)
    cmpw r20, r0
    blt lbl_800FD620
    addi r21, r21, 0x1
lbl_800FD7E4:
    lwz r0, 0x24(r23)
    cmpw r21, r0
    blt lbl_800FD50C
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x5c(r1)
    lfs f0, lbl_8027A134(r2)
    stw r0, 0x58(r1)
    lfd f2, lbl_8027A148(r2)
    lfd f1, 0x58(r1)
    lfs f3, lbl_8027A13C(r2)
    fsubs f4, f1, f2
    lfs f2, lbl_8027A140(r2)
    lfs f1, lbl_8027A138(r2)
    stfs f0, 0xc(r1)
    fmuls f0, f3, f4
    fdivs f0, f0, f2
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl HSD_Rand
    lis r5, 0x4330
    xoris r0, r3, 0x8000
    stw r0, 0x54(r1)
    mr r3, r23
    lhz r4, 0x2a(r23)
    stw r5, 0x50(r1)
    lfd f2, lbl_8027A148(r2)
    lfd f0, 0x50(r1)
    lfs f1, lbl_8027A13C(r2)
    fsubs f2, f0, f2
    lhz r0, 0x28(r23)
    lfs f0, lbl_8027A140(r2)
    stw r4, 0x4c(r1)
    fmuls f2, f1, f2
    lfd f5, lbl_8027A108(r2)
    stw r5, 0x48(r1)
    lfs f6, 0x8(r1)
    lfd f1, 0x48(r1)
    fdivs f8, f2, f0
    lfs f7, lbl_8027A138(r2)
    lfs f2, 0x10(r23)
    stw r0, 0x44(r1)
    lfs f0, 0xc(r1)
    stw r5, 0x40(r1)
    fsubs f4, f1, f5
    lfd f3, 0x40(r1)
    fadds f7, f7, f8
    lfd f1, lbl_8027A168(r2)
    fsubs f3, f3, f5
    fmuls f4, f6, f4
    stfs f7, 0x10(r1)
    fmuls f3, f7, f3
    fadds f2, f2, f4
    stfs f4, 0x8(r1)
    stfs f3, 0x10(r1)
    stfs f2, 0x6c(r23)
    lfs f2, 0x14(r23)
    fadds f0, f2, f0
    stfs f0, 0x70(r23)
    lfs f0, 0x18(r23)
    fadds f0, f0, f3
    stfs f0, 0x74(r23)
    lfs f0, 0x14(r23)
    fdivs f0, f0, f18
    fmul f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r0, 0x3c(r1)
    srawi r4, r0, 31
    xor r0, r4, r0
    subf r0, r4, r0
    stw r0, 0x68(r23)
lbl_800FD908:
    psq_l f31, 0x168(r1), 0, 0
    lfd f31, 0x160(r1)
    psq_l f30, 0x158(r1), 0, 0
    lfd f30, 0x150(r1)
    psq_l f29, 0x148(r1), 0, 0
    lfd f29, 0x140(r1)
    psq_l f28, 0x138(r1), 0, 0
    lfd f28, 0x130(r1)
    psq_l f27, 0x128(r1), 0, 0
    lfd f27, 0x120(r1)
    psq_l f26, 0x118(r1), 0, 0
    lfd f26, 0x110(r1)
    psq_l f25, 0x108(r1), 0, 0
    lfd f25, 0x100(r1)
    psq_l f24, 0xf8(r1), 0, 0
    lfd f24, 0xf0(r1)
    psq_l f23, 0xe8(r1), 0, 0
    lfd f23, 0xe0(r1)
    psq_l f22, 0xd8(r1), 0, 0
    lfd f22, 0xd0(r1)
    psq_l f21, 0xc8(r1), 0, 0
    lfd f21, 0xc0(r1)
    psq_l f20, 0xb8(r1), 0, 0
    lfd f20, 0xb0(r1)
    psq_l f19, 0xa8(r1), 0, 0
    lfd f19, 0xa0(r1)
    psq_l f18, 0x98(r1), 0, 0
    lfd f18, 0x90(r1)
    lmw r20, 0x60(r1)
    lwz r0, 0x174(r1)
    mtlr r0
    addi r1, r1, 0x170
    blr
}

asm void fn_800FD98C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x3c(r31)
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

asm void fn_800FD9CC() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    lis r31, 0xcc01
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    mr r28, r4
    lwz r29, 0x54(r4)
    b lbl_800FDB30
lbl_800FD9F8:
    lwz r0, 0x30(r28)
    li r3, 0x80
    li r4, 0x0
    rlwinm r5, r0, 2, 16, 29
    bl GXBegin
    li r10, 0x0
    li r7, 0x0
    b lbl_800FDB20
lbl_800FDA18:
    lwz r0, 0x2c(r30)
    li r6, 0xff
    li r5, 0x0
    li r4, 0x1
    add r8, r0, r7
    li r3, 0x2
    lfs f4, 0x14(r8)
    li r0, 0x3
    lfs f0, 0x8(r8)
    addi r7, r7, 0x20
    lfs f2, 0x0(r8)
    addi r10, r10, 0x1
    lfs f1, 0x10(r8)
    fsubs f0, f0, f4
    lfs f3, 0xc(r8)
    fctiwz f2, f2
    fsubs f1, f1, f4
    stfs f0, -0x8000(r31)
    stfs f3, -0x8000(r31)
    stfs f1, -0x8000(r31)
    stb r6, -0x8000(r31)
    stfd f2, 0x8(r1)
    stb r6, -0x8000(r31)
    lwz r9, 0xc(r1)
    stb r6, -0x8000(r31)
    stb r9, -0x8000(r31)
    stb r5, -0x8000(r31)
    lfs f0, 0x8(r8)
    lfs f1, 0x10(r8)
    fadds f0, f0, f4
    lfs f2, 0xc(r8)
    fsubs f1, f1, f4
    stfs f0, -0x8000(r31)
    stfs f2, -0x8000(r31)
    stfs f1, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r9, -0x8000(r31)
    stb r4, -0x8000(r31)
    lfs f0, 0x8(r8)
    lfs f1, 0x10(r8)
    fadds f0, f0, f4
    lfs f2, 0xc(r8)
    fadds f1, f1, f4
    stfs f0, -0x8000(r31)
    stfs f2, -0x8000(r31)
    stfs f1, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r9, -0x8000(r31)
    stb r3, -0x8000(r31)
    lfs f0, 0x8(r8)
    lfs f1, 0x10(r8)
    fsubs f0, f0, f4
    lfs f2, 0xc(r8)
    fadds f1, f1, f4
    stfs f0, -0x8000(r31)
    stfs f2, -0x8000(r31)
    stfs f1, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r6, -0x8000(r31)
    stb r9, -0x8000(r31)
    stb r0, -0x8000(r31)
lbl_800FDB20:
    lwz r0, 0x30(r28)
    cmpw r10, r0
    blt lbl_800FDA18
    lwz r29, 0x8(r29)
lbl_800FDB30:
    lwz r30, 0x0(r29)
    cmplwi r30, 0x1
    bne lbl_800FD9F8
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800FDB5C() {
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
    lwz r0, lbl_8027A0DC(r2)
    addi r4, r1, 0xc
    li r3, 0x4
    stw r0, 0xc(r1)
    bl GXSetChanAmbColor
    lwz r0, lbl_8027A0E0(r2)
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
    lwz r3, 0xc(r31)
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    lwz r3, 0x8(r3)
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
    bl fn_80066ECC
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800FDD5C() {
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
    bne lbl_800FDE90
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    blt lbl_800FDE90
    mr r4, r31
    bl fn_8010197C
    cmpwi r3, 0x0
    beq lbl_800FDE90
    li r3, 0x0
    bl fn_8004F460
    cmpwi r3, 0x0
    bne lbl_800FDE90
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r0, 0x2e(r3)
    clrlwi. r0, r0, 31
    beq lbl_800FDE90
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    lwz r3, 0x3c(r3)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_800FDE90
    mr r3, r30
    mr r4, r31
    bl fn_800FDB5C
    lis r4, lbl_80202B40@ha
    li r3, 0xd
    addi r4, r4, lbl_80202B40@l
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
    bl fn_800FD9CC
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_800FDE90:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800FDEA8() {
    nofralloc
    lwz r8, 0x54(r3)
    lfs f1, lbl_8027A134(r2)
    b lbl_800FDF60
lbl_800FDEB4:
    li r6, 0x0
    li r4, 0x0
    b lbl_800FDF00
lbl_800FDEC0:
    lwz r0, 0x2c(r7)
    add r5, r0, r4
    lfs f2, 0x0(r5)
    lfs f0, 0x4(r5)
    fsubs f0, f2, f0
    stfs f0, 0x0(r5)
    lfs f2, 0x14(r5)
    lfs f0, 0x18(r5)
    fadds f0, f2, f0
    stfs f0, 0x14(r5)
    lfs f0, 0x0(r5)
    fcmpo cr0, f0, f1
    bge lbl_800FDEF8
    stfs f1, 0x0(r5)
lbl_800FDEF8:
    addi r4, r4, 0x20
    addi r6, r6, 0x1
lbl_800FDF00:
    lwz r0, 0x30(r3)
    cmpw r6, r0
    blt lbl_800FDEC0
    lwz r0, 0x28(r7)
    lwz r4, 0x2c(r7)
    slwi r0, r0, 5
    lfsx f0, r4, r0
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_800FDF5C
    lwz r6, 0x14(r7)
    addi r5, r7, 0x1c
    lwz r4, 0x18(r7)
    addi r0, r3, 0x58
    stw r4, 0x8(r6)
    stw r6, 0x4(r4)
    lwz r4, 0x60(r3)
    stw r5, 0x4(r4)
    stw r7, 0x1c(r7)
    stw r0, 0x20(r7)
    lwz r0, 0x60(r3)
    stw r0, 0x24(r7)
    stw r5, 0x60(r3)
lbl_800FDF5C:
    lwz r8, 0x8(r8)
lbl_800FDF60:
    lwz r7, 0x0(r8)
    cmplwi r7, 0x1
    bne lbl_800FDEB4
    blr
}

asm void fn_800FDF70() {
    nofralloc
    lfs f1, 0x38(r3)
    lfs f0, 0x34(r3)
    lfs f2, lbl_8027A150(r2)
    fadds f0, f1, f0
    stfs f0, 0x38(r3)
    lfs f0, 0x38(r3)
    fcmpo cr0, f0, f2
    bltlr
    lwz r9, 0x60(r3)
    addi r4, r3, 0x4c
    lfs f1, lbl_8027A154(r2)
    b lbl_800FE050
lbl_800FDFA0:
    li r7, 0x0
    li r5, 0x0
    b lbl_800FDFF8
lbl_800FDFAC:
    lwz r0, 0x2c(r8)
    addi r7, r7, 0x1
    add r6, r0, r5
    addi r5, r5, 0x20
    stfs f1, 0x0(r6)
    lfs f0, 0x1c(r6)
    stfs f0, 0x14(r6)
    lfs f0, 0x8(r6)
    stfs f0, 0x6c(r3)
    lfs f0, 0xc(r6)
    stfs f0, 0x70(r3)
    lfs f0, 0x10(r6)
    stfs f0, 0x74(r3)
    lfs f0, 0x6c(r3)
    stfs f0, 0x8(r6)
    lfs f0, 0x70(r3)
    stfs f0, 0xc(r6)
    lfs f0, 0x74(r3)
    stfs f0, 0x10(r6)
lbl_800FDFF8:
    lwz r0, 0x30(r3)
    cmpw r7, r0
    blt lbl_800FDFAC
    lwz r7, 0x20(r8)
    addi r6, r8, 0x10
    lwz r5, 0x24(r8)
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x54(r3)
    stw r6, 0x4(r5)
    stw r8, 0x10(r8)
    stw r4, 0x14(r8)
    lwz r0, 0x54(r3)
    stw r0, 0x18(r8)
    stw r6, 0x54(r3)
    lfs f0, 0x38(r3)
    fsubs f0, f0, f2
    stfs f0, 0x38(r3)
    lfs f0, 0x38(r3)
    fcmpo cr0, f0, f2
    bltlr
    lwz r9, 0x8(r9)
lbl_800FE050:
    lwz r8, 0x0(r9)
    cmplwi r8, 0x1
    bne lbl_800FDFA0
    blr
}

asm void fn_800FE060() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    beq lbl_800FE0E0
    clrlwi. r0, r4, 31
    beq lbl_800FE0A0
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_800FE1CC
lbl_800FE0A0:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_800FE0D8
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_800FE0D8
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x58(r3)
    cmpwi r0, 0x3e9
    bne lbl_800FE0D8
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_800FE1CC
lbl_800FE0D8:
    li r3, 0x0
    b lbl_800FE1CC
lbl_800FE0E0:
    lwz r0, 0x4(r31)
    cmpwi r0, 0xf2
    bge lbl_800FE0F4
    cmpwi r0, 0xf0
    bge lbl_800FE124
lbl_800FE0F4:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    beq lbl_800FE10C
    li r3, 0x0
    b lbl_800FE1CC
lbl_800FE10C:
    li r3, 0x0
    bl fn_8004F460
    cmpwi r3, 0x0
    beq lbl_800FE124
    li r3, 0x0
    b lbl_800FE1CC
lbl_800FE124:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x2
    beq lbl_800FE198
    bge lbl_800FE144
    cmpwi r0, 0x0
    beq lbl_800FE15C
    bge lbl_800FE164
    b lbl_800FE1C8
lbl_800FE144:
    cmpwi r0, 0xf1
    beq lbl_800FE1B4
    bge lbl_800FE1C8
    cmpwi r0, 0xf0
    bge lbl_800FE1AC
    b lbl_800FE1C8
lbl_800FE15C:
    li r0, 0x1
    stw r0, 0x4(r31)
lbl_800FE164:
    li r29, 0x0
    b lbl_800FE180
lbl_800FE16C:
    mr r3, r31
    bl fn_800FDF70
    mr r3, r31
    bl fn_800FDEA8
    addi r29, r29, 0x1
lbl_800FE180:
    lwz r0, 0x68(r31)
    cmpw r29, r0
    blt lbl_800FE16C
    li r0, 0x2
    stw r0, 0x4(r31)
    b lbl_800FE1C8
lbl_800FE198:
    mr r3, r31
    bl fn_800FDF70
    mr r3, r31
    bl fn_800FDEA8
    b lbl_800FE1C8
lbl_800FE1AC:
    li r0, 0xf1
    stw r0, 0x4(r31)
lbl_800FE1B4:
    lwz r3, 0x8(r31)
    bl fn_801D7E68
    li r0, -0x1
    li r30, 0x1
    stw r0, 0x4(r31)
lbl_800FE1C8:
    mr r3, r30
lbl_800FE1CC:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800FE1E8() {
    nofralloc
    stwu r1, -0x170(r1)
    mflr r0
    stw r0, 0x174(r1)
    stfd f31, 0x160(r1)
    psq_st f31, 0x168(r1), 0, 0
    stfd f30, 0x150(r1)
    psq_st f30, 0x158(r1), 0, 0
    stfd f29, 0x140(r1)
    psq_st f29, 0x148(r1), 0, 0
    stfd f28, 0x130(r1)
    psq_st f28, 0x138(r1), 0, 0
    stfd f27, 0x120(r1)
    psq_st f27, 0x128(r1), 0, 0
    stfd f26, 0x110(r1)
    psq_st f26, 0x118(r1), 0, 0
    stfd f25, 0x100(r1)
    psq_st f25, 0x108(r1), 0, 0
    stfd f24, 0xf0(r1)
    psq_st f24, 0xf8(r1), 0, 0
    stfd f23, 0xe0(r1)
    psq_st f23, 0xe8(r1), 0, 0
    stfd f22, 0xd0(r1)
    psq_st f22, 0xd8(r1), 0, 0
    stfd f21, 0xc0(r1)
    psq_st f21, 0xc8(r1), 0, 0
    stfd f20, 0xb0(r1)
    psq_st f20, 0xb8(r1), 0, 0
    stfd f19, 0xa0(r1)
    psq_st f19, 0xa8(r1), 0, 0
    stfd f18, 0x90(r1)
    psq_st f18, 0x98(r1), 0, 0
    stmw r22, 0x68(r1)
    lis r4, lbl_802233A8@ha
    mr r23, r3
    addi r3, r4, lbl_802233A8@l
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_800FE288
    li r3, 0x0
    b lbl_800FE814
lbl_800FE288:
    lis r4, lbl_802261D8@ha
    lis r3, lbl_80213298@ha
    addi r5, r4, lbl_802261D8@l
    li r4, 0x808
    lwz r0, 0x90(r5)
    addi r3, r3, lbl_80213298@l
    slwi r0, r0, 3
    lwzx r3, r3, r0
    bl fn_800710B0
    mr. r29, r3
    bne lbl_800FE2BC
    li r3, 0x0
    b lbl_800FE814
lbl_800FE2BC:
    lis r4, fn_800FE060@ha
    li r3, 0x10
    addi r4, r4, fn_800FE060@l
    li r5, 0x78
    bl fn_80015004
    mr. r25, r3
    bne lbl_800FE2E0
    li r3, 0x0
    b lbl_800FE814
lbl_800FE2E0:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_800FDD5C@ha
    li r5, 0x19
    addi r4, r4, fn_800FDD5C@l
    mr r24, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, fn_800FD98C@ha
    mr r3, r24
    addi r5, r4, fn_800FD98C@l
    mr r6, r25
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r25
    li r4, 0x0
    li r5, 0x78
    bl memset
    li r8, 0x1
    lis r0, 0x4330
    stw r8, 0x40(r25)
    addi r7, r25, 0x40
    addi r6, r25, 0x4c
    addi r5, r25, 0x58
    stw r7, 0x44(r25)
    li r4, 0x0
    lfs f0, lbl_8027A134(r2)
    li r3, 0x0
    stw r7, 0x48(r25)
    lfd f3, lbl_8027A148(r2)
    stw r8, 0x4c(r25)
    lfd f4, lbl_8027A158(r2)
    stw r6, 0x50(r25)
    stw r6, 0x54(r25)
    stw r8, 0x58(r25)
    stw r5, 0x5c(r25)
    stw r5, 0x60(r25)
    lwz r5, 0x0(r23)
    stw r0, 0x28(r1)
    stw r5, 0x0(r25)
    stw r4, 0x4(r25)
    stw r24, 0x8(r25)
    stw r29, 0xc(r25)
    lwz r4, 0x4(r23)
    stw r0, 0x20(r1)
    stw r4, 0x24(r25)
    lwz r4, 0x8(r23)
    stw r0, 0x18(r1)
    stw r4, 0x30(r25)
    lfs f1, 0xc(r23)
    stfs f1, 0x34(r25)
    stfs f0, 0x38(r25)
    lwz r0, 0x10(r23)
    lwz r4, 0x14(r23)
    xoris r0, r0, 0x8000
    lwz r5, 0x18(r23)
    stw r0, 0x2c(r1)
    xoris r0, r4, 0x8000
    xoris r4, r5, 0x8000
    stw r0, 0x24(r1)
    lfd f0, 0x28(r1)
    stw r4, 0x1c(r1)
    fsubs f0, f0, f3
    lfd f1, 0x20(r1)
    lfd f2, 0x18(r1)
    fsubs f1, f1, f3
    fmul f0, f4, f0
    fsubs f2, f2, f3
    fmul f1, f4, f1
    fmul f2, f4, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x10(r25)
    stfs f1, 0x14(r25)
    stfs f2, 0x18(r25)
    bl fn_80062090
    lfs f0, lbl_8027A17C(r2)
    lis r0, 0x4330
    lis r3, lbl_80222BA8@ha
    stw r0, 0x30(r1)
    fadds f0, f0, f1
    lfd f2, lbl_8027A148(r2)
    lfd f3, lbl_8027A158(r2)
    addi r3, r3, lbl_80222BA8@l
    stw r0, 0x40(r1)
    lfs f1, lbl_8027A160(r2)
    stfs f0, 0x14(r25)
    lwz r4, 0x1c(r23)
    stw r0, 0x50(r1)
    xoris r4, r4, 0x8000
    stw r4, 0x34(r1)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f2
    fmul f0, f3, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r0, 0x3c(r1)
    sth r0, 0x28(r25)
    lwz r0, 0x20(r23)
    xoris r0, r0, 0x8000
    stw r0, 0x44(r1)
    lfd f0, 0x40(r1)
    fsubs f0, f0, f2
    fmul f0, f3, f0
    fctiwz f0, f0
    stfd f0, 0x48(r1)
    lwz r0, 0x4c(r1)
    sth r0, 0x2a(r25)
    lwz r0, 0x34(r23)
    xoris r0, r0, 0x8000
    stw r0, 0x54(r1)
    lfd f0, 0x50(r1)
    fsubs f0, f0, f2
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x58(r1)
    lwz r0, 0x5c(r1)
    stw r0, 0x64(r25)
    lwz r0, 0x30(r25)
    lwz r5, 0x24(r25)
    slwi r4, r0, 5
    addi r0, r4, 0x30
    mullw r22, r5, r0
    mr r4, r22
    bl M_Alloc_Full
    mr r5, r22
    mr r26, r3
    li r4, 0x0
    bl memset
    stw r26, 0x3c(r25)
    addi r29, r25, 0x40
    lfd f25, lbl_8027A148(r2)
    addi r30, r25, 0x58
    lfs f21, 0x24(r23)
    li r24, 0x0
    lfs f20, 0x28(r23)
    lis r31, 0x4330
    lfs f19, 0x2c(r23)
    lfs f0, 0x30(r23)
    fsubs f24, f20, f21
    lfs f26, lbl_8027A13C(r2)
    fsubs f23, f0, f19
    lfs f27, lbl_8027A140(r2)
    lfs f28, lbl_8027A138(r2)
    lfd f29, lbl_8027A108(r2)
    lfd f30, lbl_8027A158(r2)
    lfs f31, lbl_8027A180(r2)
    lfs f18, lbl_8027A154(r2)
    b lbl_800FE714
lbl_800FE544:
    lwz r3, 0x48(r25)
    addi r5, r26, 0x4
    addi r4, r26, 0x1c
    fmr f22, f20
    stw r5, 0x4(r3)
    addi r6, r26, 0x30
    mr r28, r26
    li r23, 0x0
    stw r26, 0x4(r26)
    li r27, 0x0
    stw r29, 0x8(r26)
    lwz r0, 0x48(r25)
    stw r0, 0xc(r26)
    stw r5, 0x48(r25)
    lwz r3, 0x60(r25)
    stw r4, 0x4(r3)
    stw r26, 0x1c(r26)
    stw r30, 0x20(r26)
    lwz r0, 0x60(r25)
    stw r0, 0x24(r26)
    stw r4, 0x60(r25)
    stw r25, 0x0(r26)
    lwz r0, 0x30(r25)
    slwi r0, r0, 5
    stw r6, 0x2c(r26)
    add r26, r6, r0
    b lbl_800FE704
lbl_800FE5B0:
    lwz r0, 0x2c(r28)
    add r22, r0, r27
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lfs f0, 0x14(r25)
    stw r0, 0x5c(r1)
    stw r31, 0x58(r1)
    lfd f1, 0x58(r1)
    stfs f0, 0xc(r1)
    fsubs f0, f1, f25
    fmuls f0, f26, f0
    fdivs f0, f0, f27
    fadds f0, f28, f0
    stfs f0, 0x8(r1)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lhz r3, 0x2a(r25)
    stw r0, 0x54(r1)
    lhz r0, 0x28(r25)
    stw r31, 0x50(r1)
    lfs f4, 0x8(r1)
    lfd f0, 0x50(r1)
    stw r3, 0x4c(r1)
    fsubs f2, f0, f25
    lfs f1, 0x10(r25)
    stw r31, 0x48(r1)
    lfs f0, 0xc(r1)
    fmuls f5, f26, f2
    lfd f2, 0x48(r1)
    stw r0, 0x44(r1)
    fsubs f3, f2, f29
    fdivs f5, f5, f27
    stw r31, 0x40(r1)
    lfd f2, 0x40(r1)
    fmuls f3, f4, f3
    fadds f4, f28, f5
    fsubs f2, f2, f29
    fadds f1, f1, f3
    stfs f3, 0x8(r1)
    fmuls f2, f4, f2
    stfs f4, 0x10(r1)
    stfs f1, 0x8(r22)
    lfs f1, 0x14(r25)
    stfs f2, 0x10(r1)
    fadds f0, f1, f0
    stfs f0, 0xc(r22)
    lfs f0, 0x18(r25)
    fadds f0, f0, f2
    stfs f0, 0x10(r22)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r31, 0x38(r1)
    stw r0, 0x3c(r1)
    lfd f0, 0x38(r1)
    fsubs f0, f0, f25
    fmuls f0, f24, f0
    fdivs f0, f0, f27
    fadds f0, f21, f0
    stfs f0, 0x4(r22)
    lfs f0, 0x4(r22)
    fcmpo cr0, f0, f22
    cror eq, lt, eq
    bne lbl_800FE6B4
    stw r23, 0x28(r28)
    lfs f22, 0x4(r22)
lbl_800FE6B4:
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r31, 0x58(r1)
    addi r27, r27, 0x20
    addi r23, r23, 0x1
    stw r0, 0x5c(r1)
    lfd f0, 0x58(r1)
    fsubs f0, f0, f25
    fmuls f0, f23, f0
    fdivs f0, f0, f27
    fadds f0, f19, f0
    fmul f0, f30, f0
    frsp f0, f0
    stfs f0, 0x1c(r22)
    lfs f0, 0x4(r22)
    lfs f1, 0x1c(r22)
    fdivs f0, f18, f0
    fmuls f1, f31, f1
    fdivs f0, f1, f0
    stfs f0, 0x18(r22)
lbl_800FE704:
    lwz r0, 0x30(r25)
    cmpw r23, r0
    blt lbl_800FE5B0
    addi r24, r24, 0x1
lbl_800FE714:
    lwz r0, 0x24(r25)
    cmpw r24, r0
    blt lbl_800FE544
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x5c(r1)
    lfs f0, 0x14(r25)
    stw r0, 0x58(r1)
    lfd f2, lbl_8027A148(r2)
    lfd f1, 0x58(r1)
    lfs f3, lbl_8027A13C(r2)
    fsubs f4, f1, f2
    lfs f2, lbl_8027A140(r2)
    lfs f1, lbl_8027A138(r2)
    stfs f0, 0xc(r1)
    fmuls f0, f3, f4
    fdivs f0, f0, f2
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl HSD_Rand
    lis r5, 0x4330
    xoris r0, r3, 0x8000
    stw r0, 0x54(r1)
    mr r3, r25
    lhz r4, 0x2a(r25)
    stw r5, 0x50(r1)
    lfd f2, lbl_8027A148(r2)
    lfd f0, 0x50(r1)
    lfs f1, lbl_8027A13C(r2)
    fsubs f2, f0, f2
    lhz r0, 0x28(r25)
    lfs f0, lbl_8027A140(r2)
    stw r4, 0x4c(r1)
    fmuls f1, f1, f2
    lfd f4, lbl_8027A108(r2)
    stw r5, 0x48(r1)
    lfs f5, 0x8(r1)
    lfd f2, 0x48(r1)
    fdivs f7, f1, f0
    lfs f6, lbl_8027A138(r2)
    lfs f1, 0x10(r25)
    stw r0, 0x44(r1)
    lfs f0, 0xc(r1)
    stw r5, 0x40(r1)
    fsubs f3, f2, f4
    lfd f2, 0x40(r1)
    fadds f6, f6, f7
    fsubs f2, f2, f4
    fmuls f3, f5, f3
    stfs f6, 0x10(r1)
    fmuls f2, f6, f2
    fadds f1, f1, f3
    stfs f3, 0x8(r1)
    stfs f2, 0x10(r1)
    stfs f1, 0x6c(r25)
    lfs f1, 0x14(r25)
    fadds f0, f1, f0
    stfs f0, 0x70(r25)
    lfs f0, 0x18(r25)
    fadds f0, f0, f2
    stfs f0, 0x74(r25)
    lwz r0, 0x30(r25)
    stw r0, 0x68(r25)
lbl_800FE814:
    psq_l f31, 0x168(r1), 0, 0
    lfd f31, 0x160(r1)
    psq_l f30, 0x158(r1), 0, 0
    lfd f30, 0x150(r1)
    psq_l f29, 0x148(r1), 0, 0
    lfd f29, 0x140(r1)
    psq_l f28, 0x138(r1), 0, 0
    lfd f28, 0x130(r1)
    psq_l f27, 0x128(r1), 0, 0
    lfd f27, 0x120(r1)
    psq_l f26, 0x118(r1), 0, 0
    lfd f26, 0x110(r1)
    psq_l f25, 0x108(r1), 0, 0
    lfd f25, 0x100(r1)
    psq_l f24, 0xf8(r1), 0, 0
    lfd f24, 0xf0(r1)
    psq_l f23, 0xe8(r1), 0, 0
    lfd f23, 0xe0(r1)
    psq_l f22, 0xd8(r1), 0, 0
    lfd f22, 0xd0(r1)
    psq_l f21, 0xc8(r1), 0, 0
    lfd f21, 0xc0(r1)
    psq_l f20, 0xb8(r1), 0, 0
    lfd f20, 0xb0(r1)
    psq_l f19, 0xa8(r1), 0, 0
    lfd f19, 0xa0(r1)
    psq_l f18, 0x98(r1), 0, 0
    lfd f18, 0x90(r1)
    lmw r22, 0x68(r1)
    lwz r0, 0x174(r1)
    mtlr r0
    addi r1, r1, 0x170
    blr
}

asm void fn_800FE898() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x3c(r31)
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

asm void fn_800FE8D8() {
    nofralloc
    stwu r1, -0x100(r1)
    mflr r0
    stw r0, 0x104(r1)
    stfd f31, 0xf0(r1)
    psq_st f31, 0xf8(r1), 0, 0
    stmw r25, 0xd4(r1)
    lis r3, lbl_802133A0@ha
    lwz r27, 0x54(r4)
    addi r31, r3, lbl_802133A0@l
    mr r26, r4
    addi r29, r1, 0x74
    lis r25, 0xcc01
    addi r30, r31, 0xc
    b lbl_800FEAD8
lbl_800FE910:
    lwz r3, 0xc(r26)
    li r6, 0x0
    lwz r4, 0x5c(r28)
    li r7, 0x0
    lwz r3, 0x4(r3)
    mr r5, r4
    bl fn_800E592C
    li r3, 0x80
    li r4, 0x0
    li r5, 0x4
    bl GXBegin
    addi r3, r1, 0x38
    bl PSMTXIdentity
    lwz r5, 0x2c(r28)
    addi r3, r1, 0x8
    lwz r0, 0x30(r28)
    li r4, 0x78
    lwz r6, lbl_8027703C(r13)
    add r0, r5, r0
    neg r5, r0
    addi r0, r5, 0x2
    srawi r5, r0, 2
    addi r0, r5, 0x1000
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x38
    addi r3, r1, 0x8
    mr r5, r4
    bl PSMTXConcat
    lwz r5, 0x28(r28)
    addi r3, r1, 0x8
    lwz r6, lbl_8027703C(r13)
    li r4, 0x79
    addi r0, r5, 0x2
    srawi r5, r0, 2
    addi r0, r5, 0x1000
    rlwinm r5, r5, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r6, r5
    lfsx f2, r6, r0
    bl PSMTXRotTrig
    addi r4, r1, 0x38
    addi r3, r1, 0x8
    mr r5, r4
    bl PSMTXConcat
    mr r4, r31
    addi r3, r1, 0x38
    addi r5, r1, 0x68
    bl PSMTXMultVec
    mr r4, r30
    mr r5, r29
    addi r3, r1, 0x38
    bl PSMTXMultVec
    lfs f31, 0x44(r28)
    li r5, 0x0
    lfs f0, 0x68(r1)
    li r4, 0x1
    lfs f12, 0x48(r28)
    li r3, 0x2
    lfs f4, 0x6c(r1)
    fadds f13, f31, f0
    lfs f2, 0x0(r29)
    fsubs f5, f31, f0
    lfs f1, 0x78(r1)
    fadds f11, f12, f4
    lfs f10, 0x4c(r28)
    lfs f3, 0x70(r1)
    fadds f8, f31, f2
    lfs f0, 0x7c(r1)
    fadds f7, f12, f1
    fadds f9, f10, f3
    li r0, 0x3
    stfs f13, -0x8000(r25)
    fadds f6, f10, f0
    stfs f11, -0x8000(r25)
    fsubs f4, f12, f4
    fsubs f3, f10, f3
    stfs f9, -0x8000(r25)
    fsubs f2, f31, f2
    fsubs f1, f12, f1
    stb r5, -0x8000(r25)
    fsubs f0, f10, f0
    stb r5, -0x8000(r25)
    stfs f8, -0x8000(r25)
    stfs f7, -0x8000(r25)
    stfs f6, -0x8000(r25)
    stb r4, -0x8000(r25)
    stb r4, -0x8000(r25)
    stfs f5, -0x8000(r25)
    stfs f4, -0x8000(r25)
    stfs f3, -0x8000(r25)
    stb r3, -0x8000(r25)
    stb r3, -0x8000(r25)
    stfs f2, -0x8000(r25)
    stfs f1, -0x8000(r25)
    stfs f0, -0x8000(r25)
    stb r0, -0x8000(r25)
    stb r0, -0x8000(r25)
    stfs f13, 0x98(r1)
    lwz r27, 0x8(r27)
    stfs f11, 0x9c(r1)
    stfs f9, 0xa0(r1)
    stfs f8, 0xa4(r1)
    stfs f7, 0xa8(r1)
    stfs f6, 0xac(r1)
    stfs f5, 0xb0(r1)
    stfs f4, 0xb4(r1)
    stfs f3, 0xb8(r1)
    stfs f2, 0xbc(r1)
    stfs f1, 0xc0(r1)
    stfs f0, 0xc4(r1)
lbl_800FEAD8:
    lwz r28, 0x0(r27)
    cmplwi r28, 0x1
    bne lbl_800FE910
    psq_l f31, 0xf8(r1), 0, 0
    lfd f31, 0xf0(r1)
    lmw r25, 0xd4(r1)
    lwz r0, 0x104(r1)
    mtlr r0
    addi r1, r1, 0x100
    blr
}

asm void fn_800FEB00() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    mr r31, r3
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
    lwz r0, lbl_8027A0D4(r2)
    addi r4, r1, 0xc
    li r3, 0x4
    stw r0, 0xc(r1)
    bl GXSetChanAmbColor
    lwz r0, lbl_8027A0D8(r2)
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
    mr r3, r31
    addi r4, r1, 0x10
    bl HSD_CObjGetViewingMtx
    addi r3, r1, 0x10
    li r4, 0x0
    bl GXLoadPosMtxImm
    li r3, 0x0
    bl GXSetCurrentMtx
    li r3, 0x0
    bl GXSetCullMode
    bl fn_80066ECC
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800FECD8() {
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
    bne lbl_800FEE20
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    blt lbl_800FEE20
    mr r4, r31
    bl fn_8010197C
    cmpwi r3, 0x0
    beq lbl_800FEE20
    li r3, 0x0
    bl fn_8004F460
    cmpwi r3, 0x0
    bne lbl_800FEE20
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r0, 0x2e(r3)
    clrlwi. r0, r0, 31
    beq lbl_800FEE20
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    lwz r3, 0x3c(r3)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_800FEE20
    mr r3, r30
    mr r4, r31
    bl fn_800FEB00
    lis r4, lbl_80202B30@ha
    li r3, 0xb
    addi r4, r4, lbl_80202B30@l
    li r5, 0x4
    bl GXSetArray
    lis r4, lbl_80202B10@ha
    li r3, 0xd
    addi r4, r4, lbl_80202B10@l
    li r5, 0x8
    bl GXSetArray
    bl GXClearVtxDesc
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xb
    li r4, 0x2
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
    bl fn_800FE8D8
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_800FEE20:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800FEE38() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    stw r29, 0x24(r1)
    mr r29, r3
    lwz r30, 0x54(r3)
    b lbl_800FEF10
lbl_800FEE5C:
    lwz r4, 0x30(r31)
    li r3, 0x0
    lwz r0, 0x34(r31)
    add r0, r4, r0
    stw r0, 0x30(r31)
    lwz r4, 0x30(r31)
    lwz r5, lbl_8027703C(r13)
    addi r0, r4, 0x2
    lfs f2, 0x54(r31)
    rlwinm r0, r0, 0, 16, 29
    lfs f0, 0x50(r31)
    lfsx f4, r5, r0
    lfs f1, 0x58(r31)
    fmuls f3, f0, f4
    lfs f0, 0x44(r31)
    fmuls f1, f1, f4
    stfs f2, 0xc(r1)
    fadds f0, f0, f3
    stfs f3, 0x8(r1)
    stfs f1, 0x10(r1)
    stfs f0, 0x44(r31)
    lfs f0, 0x48(r31)
    fadds f0, f0, f2
    stfs f0, 0x48(r31)
    lfs f0, 0x4c(r31)
    fadds f0, f0, f1
    stfs f0, 0x4c(r31)
    bl fn_80062090
    lfs f0, 0x48(r31)
    fcmpo cr0, f0, f1
    bge lbl_800FEF0C
    lwz r5, 0x14(r31)
    addi r4, r31, 0x1c
    lwz r3, 0x18(r31)
    addi r0, r29, 0x58
    stw r3, 0x8(r5)
    stw r5, 0x4(r3)
    lwz r3, 0x60(r29)
    stw r4, 0x4(r3)
    stw r31, 0x1c(r31)
    stw r0, 0x20(r31)
    lwz r0, 0x60(r29)
    stw r0, 0x24(r31)
    stw r4, 0x60(r29)
lbl_800FEF0C:
    lwz r30, 0x8(r30)
lbl_800FEF10:
    lwz r31, 0x0(r30)
    cmplwi r31, 0x1
    bne lbl_800FEE5C
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_800FEF38() {
    nofralloc
    lfs f2, 0x38(r3)
    lfs f0, 0x34(r3)
    lfs f1, lbl_8027A150(r2)
    fadds f0, f2, f0
    stfs f0, 0x38(r3)
    lfs f0, 0x38(r3)
    fcmpo cr0, f0, f1
    bltlr
    lwz r9, 0x60(r3)
    addi r4, r3, 0x4c
    b lbl_800FEFE0
lbl_800FEF64:
    lfs f0, 0x6c(r3)
    addi r6, r8, 0x10
    stfs f0, 0x44(r8)
    lfs f0, 0x70(r3)
    stfs f0, 0x48(r8)
    lfs f0, 0x74(r3)
    stfs f0, 0x4c(r8)
    lfs f0, 0x38(r8)
    stfs f0, 0x6c(r3)
    lfs f0, 0x3c(r8)
    stfs f0, 0x70(r3)
    lfs f0, 0x40(r8)
    stfs f0, 0x74(r3)
    lwz r7, 0x20(r8)
    lwz r5, 0x24(r8)
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x54(r3)
    stw r6, 0x4(r5)
    stw r8, 0x10(r8)
    stw r4, 0x14(r8)
    lwz r0, 0x54(r3)
    stw r0, 0x18(r8)
    stw r6, 0x54(r3)
    lfs f0, 0x38(r3)
    fsubs f0, f0, f1
    stfs f0, 0x38(r3)
    lfs f0, 0x38(r3)
    fcmpo cr0, f0, f1
    bltlr
    lwz r9, 0x8(r9)
lbl_800FEFE0:
    lwz r8, 0x0(r9)
    cmplwi r8, 0x1
    bne lbl_800FEF64
    blr
}

asm void fn_800FEFF0() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    beq lbl_800FF070
    clrlwi. r0, r4, 31
    beq lbl_800FF030
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_800FF15C
lbl_800FF030:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_800FF068
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_800FF068
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x58(r3)
    cmpwi r0, 0x3e9
    bne lbl_800FF068
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_800FF15C
lbl_800FF068:
    li r3, 0x0
    b lbl_800FF15C
lbl_800FF070:
    lwz r0, 0x4(r31)
    cmpwi r0, 0xf2
    bge lbl_800FF084
    cmpwi r0, 0xf0
    bge lbl_800FF0B4
lbl_800FF084:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    beq lbl_800FF09C
    li r3, 0x0
    b lbl_800FF15C
lbl_800FF09C:
    li r3, 0x0
    bl fn_8004F460
    cmpwi r3, 0x0
    beq lbl_800FF0B4
    li r3, 0x0
    b lbl_800FF15C
lbl_800FF0B4:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x2
    beq lbl_800FF128
    bge lbl_800FF0D4
    cmpwi r0, 0x0
    beq lbl_800FF0EC
    bge lbl_800FF0F4
    b lbl_800FF158
lbl_800FF0D4:
    cmpwi r0, 0xf1
    beq lbl_800FF144
    bge lbl_800FF158
    cmpwi r0, 0xf0
    bge lbl_800FF13C
    b lbl_800FF158
lbl_800FF0EC:
    li r0, 0x1
    stw r0, 0x4(r31)
lbl_800FF0F4:
    li r29, 0x0
    b lbl_800FF110
lbl_800FF0FC:
    mr r3, r31
    bl fn_800FEF38
    mr r3, r31
    bl fn_800FEE38
    addi r29, r29, 0x1
lbl_800FF110:
    lwz r0, 0x68(r31)
    cmpw r29, r0
    blt lbl_800FF0FC
    li r0, 0x2
    stw r0, 0x4(r31)
    b lbl_800FF158
lbl_800FF128:
    mr r3, r31
    bl fn_800FEF38
    mr r3, r31
    bl fn_800FEE38
    b lbl_800FF158
lbl_800FF13C:
    li r0, 0xf1
    stw r0, 0x4(r31)
lbl_800FF144:
    lwz r3, 0x8(r31)
    bl fn_801D7E68
    li r0, -0x1
    li r30, 0x1
    stw r0, 0x4(r31)
lbl_800FF158:
    mr r3, r30
lbl_800FF15C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800FF178() {
    nofralloc
    stwu r1, -0x120(r1)
    mflr r0
    stw r0, 0x124(r1)
    stfd f31, 0x110(r1)
    psq_st f31, 0x118(r1), 0, 0
    stfd f30, 0x100(r1)
    psq_st f30, 0x108(r1), 0, 0
    stfd f29, 0xf0(r1)
    psq_st f29, 0xf8(r1), 0, 0
    stfd f28, 0xe0(r1)
    psq_st f28, 0xe8(r1), 0, 0
    stfd f27, 0xd0(r1)
    psq_st f27, 0xd8(r1), 0, 0
    stfd f26, 0xc0(r1)
    psq_st f26, 0xc8(r1), 0, 0
    stfd f25, 0xb0(r1)
    psq_st f25, 0xb8(r1), 0, 0
    stfd f24, 0xa0(r1)
    psq_st f24, 0xa8(r1), 0, 0
    stfd f23, 0x90(r1)
    psq_st f23, 0x98(r1), 0, 0
    stmw r23, 0x6c(r1)
    lis r4, lbl_802233A8@ha
    mr r24, r3
    addi r3, r4, lbl_802233A8@l
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_800FF1F0
    li r3, 0x0
    b lbl_800FF7B4
lbl_800FF1F0:
    lis r4, lbl_802261D8@ha
    lis r3, lbl_80213298@ha
    addi r5, r4, lbl_802261D8@l
    li r4, 0x808
    lwz r0, 0x90(r5)
    addi r3, r3, lbl_80213298@l
    slwi r0, r0, 3
    lwzx r3, r3, r0
    bl fn_800710B0
    mr. r29, r3
    bne lbl_800FF224
    li r3, 0x0
    b lbl_800FF7B4
lbl_800FF224:
    lis r4, fn_800FEFF0@ha
    li r3, 0x10
    addi r4, r4, fn_800FEFF0@l
    li r5, 0x78
    bl fn_80015004
    mr. r27, r3
    bne lbl_800FF248
    li r3, 0x0
    b lbl_800FF7B4
lbl_800FF248:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_800FECD8@ha
    li r5, 0x19
    addi r4, r4, fn_800FECD8@l
    mr r23, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, fn_800FE898@ha
    mr r3, r23
    addi r5, r4, fn_800FE898@l
    mr r6, r27
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r27
    li r4, 0x0
    li r5, 0x78
    bl memset
    li r8, 0x1
    lis r5, 0x4330
    stw r8, 0x40(r27)
    addi r7, r27, 0x40
    lis r3, lbl_80222BA8@ha
    addi r6, r27, 0x4c
    stw r7, 0x44(r27)
    addi r4, r27, 0x58
    li r0, 0x0
    lfs f0, lbl_8027A134(r2)
    stw r7, 0x48(r27)
    addi r3, r3, lbl_80222BA8@l
    lfd f4, lbl_8027A148(r2)
    stw r8, 0x4c(r27)
    lfd f5, lbl_8027A158(r2)
    stw r6, 0x50(r27)
    lfs f1, lbl_8027A160(r2)
    stw r6, 0x54(r27)
    stw r8, 0x58(r27)
    stw r4, 0x5c(r27)
    stw r4, 0x60(r27)
    lwz r4, 0x0(r24)
    stw r5, 0x28(r1)
    stw r4, 0x0(r27)
    stw r0, 0x4(r27)
    stw r23, 0x8(r27)
    stw r29, 0xc(r27)
    lwz r0, 0x4(r24)
    stw r5, 0x20(r1)
    stw r0, 0x24(r27)
    lwz r0, 0x8(r24)
    stw r5, 0x18(r1)
    stw r0, 0x30(r27)
    lfs f2, 0xc(r24)
    stw r5, 0x30(r1)
    stfs f2, 0x34(r27)
    stfs f0, 0x38(r27)
    lwz r0, 0x10(r24)
    lwz r4, 0x14(r24)
    xoris r0, r0, 0x8000
    lwz r6, 0x18(r24)
    stw r0, 0x2c(r1)
    xoris r0, r4, 0x8000
    xoris r4, r6, 0x8000
    stw r0, 0x24(r1)
    lfd f0, 0x28(r1)
    stw r4, 0x1c(r1)
    fsubs f0, f0, f4
    lfd f2, 0x20(r1)
    lfd f3, 0x18(r1)
    fsubs f2, f2, f4
    stw r5, 0x40(r1)
    fmul f0, f5, f0
    stw r5, 0x50(r1)
    fsubs f3, f3, f4
    fmul f2, f5, f2
    fmul f3, f5, f3
    frsp f0, f0
    frsp f2, f2
    frsp f3, f3
    stfs f0, 0x10(r27)
    stfs f2, 0x14(r27)
    stfs f3, 0x18(r27)
    lwz r0, 0x1c(r24)
    xoris r0, r0, 0x8000
    stw r0, 0x34(r1)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f4
    fmul f0, f5, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r0, 0x3c(r1)
    sth r0, 0x28(r27)
    lwz r0, 0x20(r24)
    xoris r0, r0, 0x8000
    stw r0, 0x44(r1)
    lfd f0, 0x40(r1)
    fsubs f0, f0, f4
    fmul f0, f5, f0
    fctiwz f0, f0
    stfd f0, 0x48(r1)
    lwz r0, 0x4c(r1)
    sth r0, 0x2a(r27)
    lwz r0, 0x2c(r24)
    lfs f24, 0x24(r24)
    xoris r0, r0, 0x8000
    lfs f23, 0x28(r24)
    stw r0, 0x54(r1)
    lfd f0, 0x50(r1)
    fsubs f0, f0, f4
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x58(r1)
    lwz r0, 0x5c(r1)
    stw r0, 0x64(r27)
    lwz r0, 0x24(r27)
    mulli r23, r0, 0x60
    mr r4, r23
    bl M_Alloc_Full
    mr r5, r23
    mr r26, r3
    li r4, 0x0
    bl memset
    fsubs f25, f23, f24
    stw r26, 0x3c(r27)
    lfd f26, lbl_8027A148(r2)
    addi r29, r27, 0x40
    lfs f27, lbl_8027A13C(r2)
    addi r30, r27, 0x58
    lfs f28, lbl_8027A140(r2)
    li r25, 0x0
    lfs f29, lbl_8027A138(r2)
    lis r31, 0x4330
    lfs f30, lbl_8027A134(r2)
    lfd f31, lbl_8027A108(r2)
    b lbl_800FF69C
lbl_800FF46C:
    lwz r3, 0x48(r27)
    addi r5, r26, 0x4
    addi r4, r26, 0x1c
    mr r28, r26
    stw r5, 0x4(r3)
    stw r26, 0x4(r26)
    stw r29, 0x8(r26)
    lwz r0, 0x48(r27)
    stw r0, 0xc(r26)
    stw r5, 0x48(r27)
    lwz r3, 0x60(r27)
    stw r4, 0x4(r3)
    stw r26, 0x1c(r26)
    stw r30, 0x20(r26)
    lwz r0, 0x60(r27)
    stw r0, 0x24(r26)
    stw r4, 0x60(r27)
    stw r27, 0x0(r26)
    addi r26, r26, 0x60
    lwz r23, 0x30(r24)
    bl HSD_Rand
    lwz r0, 0x34(r24)
    clrlwi r3, r3, 16
    subf r0, r23, r0
    mullw r0, r0, r3
    srawi r0, r0, 16
    addze r0, r0
    add r0, r23, r0
    stw r0, 0x5c(r28)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r31, 0x58(r1)
    stw r0, 0x5c(r1)
    lfd f0, 0x58(r1)
    stfs f30, 0xc(r1)
    fsubs f0, f0, f26
    fmuls f0, f27, f0
    fdivs f0, f0, f28
    fadds f0, f29, f0
    stfs f0, 0x8(r1)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lhz r3, 0x2a(r27)
    stw r0, 0x54(r1)
    lhz r0, 0x28(r27)
    stw r31, 0x50(r1)
    lfs f4, 0x8(r1)
    lfd f0, 0x50(r1)
    stw r3, 0x4c(r1)
    fsubs f2, f0, f26
    lfs f1, 0x10(r27)
    stw r31, 0x48(r1)
    frsp f0, f30
    fmuls f5, f27, f2
    lfd f2, 0x48(r1)
    stw r0, 0x44(r1)
    fsubs f3, f2, f31
    fdivs f5, f5, f28
    stw r31, 0x40(r1)
    lfd f2, 0x40(r1)
    fmuls f3, f4, f3
    fadds f4, f29, f5
    fsubs f2, f2, f31
    fadds f1, f1, f3
    stfs f3, 0x8(r1)
    fmuls f2, f4, f2
    stfs f4, 0x10(r1)
    stfs f1, 0x38(r28)
    lfs f1, 0x14(r27)
    stfs f2, 0x10(r1)
    fadds f0, f1, f0
    stfs f0, 0x3c(r28)
    lfs f0, 0x18(r27)
    fadds f0, f0, f2
    stfs f0, 0x40(r28)
    bl HSD_Rand
    slwi r0, r3, 16
    srawi r0, r0, 16
    addze r0, r0
    stw r0, 0x28(r28)
    bl HSD_Rand
    clrlwi r0, r3, 16
    mulli r0, r0, 0x1555
    srawi r0, r0, 16
    addze r3, r0
    addi r0, r3, 0x1555
    stw r0, 0x2c(r28)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r31, 0x38(r1)
    lwz r3, 0x28(r28)
    stw r0, 0x3c(r1)
    addi r0, r3, 0x2
    lwz r3, 0x2c(r28)
    lfd f0, 0x38(r1)
    rlwinm r4, r0, 0, 16, 29
    addi r0, r3, 0x2
    lwz r3, lbl_8027703C(r13)
    fsubs f2, f0, f26
    rlwinm r0, r0, 0, 16, 29
    lfsx f1, r3, r4
    lfsx f0, r3, r0
    fmuls f2, f25, f2
    fdivs f2, f2, f28
    fadds f3, f24, f2
    fmuls f2, f3, f1
    fneg f1, f3
    fmuls f0, f2, f0
    stfs f0, 0x50(r28)
    lwz r3, 0x2c(r28)
    lwz r4, lbl_8027703C(r13)
    addi r0, r3, 0x2
    srawi r3, r0, 2
    addi r0, r3, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfsx f0, r4, r0
    fmuls f0, f1, f0
    stfs f0, 0x54(r28)
    lwz r4, 0x28(r28)
    lwz r3, 0x2c(r28)
    addi r0, r4, 0x2
    lwz r5, lbl_8027703C(r13)
    srawi r4, r0, 2
    addi r0, r3, 0x2
    addi r3, r4, 0x1000
    rlwinm r3, r3, 2, 16, 29
    rlwinm r0, r0, 0, 16, 29
    lfsx f1, r5, r3
    lfsx f0, r5, r0
    fmuls f1, f3, f1
    fmuls f0, f1, f0
    stfs f0, 0x58(r28)
    bl HSD_Rand
    clrlwi r0, r3, 16
    addi r25, r25, 0x1
    mulli r0, r0, 0x16c
    srawi r0, r0, 16
    addze r3, r0
    addi r0, r3, 0xb6
    stw r0, 0x34(r28)
lbl_800FF69C:
    lwz r0, 0x24(r27)
    cmpw r25, r0
    blt lbl_800FF46C
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x5c(r1)
    lfs f0, lbl_8027A134(r2)
    stw r0, 0x58(r1)
    lfd f2, lbl_8027A148(r2)
    lfd f1, 0x58(r1)
    lfs f3, lbl_8027A13C(r2)
    fsubs f4, f1, f2
    lfs f2, lbl_8027A140(r2)
    lfs f1, lbl_8027A138(r2)
    stfs f0, 0xc(r1)
    fmuls f0, f3, f4
    fdivs f0, f0, f2
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl HSD_Rand
    lis r5, 0x4330
    xoris r0, r3, 0x8000
    stw r0, 0x54(r1)
    mr r3, r27
    lhz r4, 0x2a(r27)
    stw r5, 0x50(r1)
    lfd f2, lbl_8027A148(r2)
    lfd f0, 0x50(r1)
    lfs f1, lbl_8027A13C(r2)
    fsubs f2, f0, f2
    lhz r0, 0x28(r27)
    lfs f0, lbl_8027A140(r2)
    stw r4, 0x4c(r1)
    fmuls f2, f1, f2
    lfd f5, lbl_8027A108(r2)
    stw r5, 0x48(r1)
    lfs f6, 0x8(r1)
    lfd f1, 0x48(r1)
    fdivs f8, f2, f0
    lfs f7, lbl_8027A138(r2)
    lfs f2, 0x10(r27)
    stw r0, 0x44(r1)
    lfs f0, 0xc(r1)
    stw r5, 0x40(r1)
    fsubs f4, f1, f5
    lfd f3, 0x40(r1)
    fadds f7, f7, f8
    lfs f1, lbl_8027A184(r2)
    fsubs f3, f3, f5
    fmuls f4, f6, f4
    stfs f7, 0x10(r1)
    fmuls f3, f7, f3
    fadds f2, f2, f4
    stfs f4, 0x8(r1)
    stfs f3, 0x10(r1)
    stfs f2, 0x6c(r27)
    lfs f2, 0x14(r27)
    fadds f0, f2, f0
    stfs f0, 0x70(r27)
    lfs f0, 0x18(r27)
    fadds f0, f0, f3
    stfs f0, 0x74(r27)
    lfs f0, 0x14(r27)
    fdivs f0, f0, f23
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r0, 0x3c(r1)
    stw r0, 0x68(r27)
lbl_800FF7B4:
    psq_l f31, 0x118(r1), 0, 0
    lfd f31, 0x110(r1)
    psq_l f30, 0x108(r1), 0, 0
    lfd f30, 0x100(r1)
    psq_l f29, 0xf8(r1), 0, 0
    lfd f29, 0xf0(r1)
    psq_l f28, 0xe8(r1), 0, 0
    lfd f28, 0xe0(r1)
    psq_l f27, 0xd8(r1), 0, 0
    lfd f27, 0xd0(r1)
    psq_l f26, 0xc8(r1), 0, 0
    lfd f26, 0xc0(r1)
    psq_l f25, 0xb8(r1), 0, 0
    lfd f25, 0xb0(r1)
    psq_l f24, 0xa8(r1), 0, 0
    lfd f24, 0xa0(r1)
    psq_l f23, 0x98(r1), 0, 0
    lfd f23, 0x90(r1)
    lmw r23, 0x6c(r1)
    lwz r0, 0x124(r1)
    mtlr r0
    addi r1, r1, 0x120
    blr
}

asm void fn_800FF810() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x3c(r31)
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

asm void fn_800FF850() {
    nofralloc
    stwu r1, -0x100(r1)
    mflr r0
    stw r0, 0x104(r1)
    stmw r22, 0xd8(r1)
    mr r22, r3
    mr r24, r4
    addi r3, r1, 0x44
    bl PSMTXIdentity
    lwz r5, 0x28(r22)
    addi r3, r1, 0x8
    lwz r4, 0x24(r22)
    lfs f0, 0xc(r5)
    lfs f1, 0xc(r4)
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x10(r4)
    lfs f0, 0x10(r5)
    fsubs f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x14(r4)
    lfs f0, 0x14(r5)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl fn_80042254
    mr r23, r3
    addi r3, r1, 0x8
    bl fn_800421C4
    lis r3, 0x1
    lwz r6, lbl_8027703C(r13)
    addi r0, r3, -0x8000
    li r4, 0x79
    subf r5, r23, r0
    addi r3, r1, 0x14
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
    lwz r26, 0x54(r24)
    addi r30, r1, 0x80
    addi r29, r1, 0x8c
    addi r28, r1, 0x98
    lis r23, 0xcc01
    b lbl_800FFA98
lbl_800FF91C:
    lwz r0, 0x30(r24)
    li r3, 0x80
    li r4, 0x0
    rlwinm r5, r0, 2, 16, 29
    bl GXBegin
    li r25, 0x0
    li r31, 0x0
    b lbl_800FFA88
lbl_800FF93C:
    lwz r0, 0x2c(r27)
    addi r3, r1, 0x44
    addi r5, r1, 0x74
    add r22, r0, r31
    addi r4, r22, 0x18
    bl PSMTXMultVec
    mr r5, r30
    addi r3, r1, 0x44
    addi r4, r22, 0x24
    bl PSMTXMultVec
    mr r5, r29
    addi r3, r1, 0x44
    addi r4, r22, 0x30
    bl PSMTXMultVec
    mr r5, r28
    addi r3, r1, 0x44
    addi r4, r22, 0x3c
    bl PSMTXMultVec
    lfs f6, 0xc(r22)
    li r5, 0x0
    lfs f0, 0x74(r1)
    li r4, 0x1
    lfs f3, 0x10(r22)
    li r3, 0x2
    fadds f12, f6, f0
    lfs f0, 0x78(r1)
    lfs f2, 0x0(r30)
    li r0, 0x3
    fadds f11, f3, f0
    lfs f1, 0x84(r1)
    fadds f8, f6, f2
    lfs f0, 0x0(r29)
    fadds f7, f3, f1
    lfs f2, 0x90(r1)
    fadds f5, f6, f0
    lfs f1, 0x0(r28)
    fadds f4, f3, f2
    lfs f0, 0x9c(r1)
    fadds f2, f6, f1
    lfs f10, 0x14(r22)
    fadds f1, f3, f0
    lfs f9, 0x7c(r1)
    lfs f6, 0x88(r1)
    fadds f9, f10, f9
    lfs f3, 0x94(r1)
    addi r31, r31, 0x54
    lfs f0, 0xa0(r1)
    fadds f6, f10, f6
    fadds f3, f10, f3
    stfs f12, -0x8000(r23)
    fadds f0, f10, f0
    addi r25, r25, 0x1
    stfs f11, -0x8000(r23)
    stfs f9, -0x8000(r23)
    stb r5, -0x8000(r23)
    stb r5, -0x8000(r23)
    stfs f8, -0x8000(r23)
    stfs f7, -0x8000(r23)
    stfs f6, -0x8000(r23)
    stb r4, -0x8000(r23)
    stb r4, -0x8000(r23)
    stfs f5, -0x8000(r23)
    stfs f4, -0x8000(r23)
    stfs f3, -0x8000(r23)
    stb r3, -0x8000(r23)
    stb r3, -0x8000(r23)
    stfs f2, -0x8000(r23)
    stfs f1, -0x8000(r23)
    stfs f0, -0x8000(r23)
    stb r0, -0x8000(r23)
    stfs f12, 0xa4(r1)
    stfs f11, 0xa8(r1)
    stfs f9, 0xac(r1)
    stfs f8, 0xb0(r1)
    stfs f7, 0xb4(r1)
    stfs f6, 0xb8(r1)
    stfs f5, 0xbc(r1)
    stfs f4, 0xc0(r1)
    stfs f3, 0xc4(r1)
    stfs f2, 0xc8(r1)
    stfs f1, 0xcc(r1)
    stfs f0, 0xd0(r1)
    stb r0, -0x8000(r23)
lbl_800FFA88:
    lwz r0, 0x30(r24)
    cmpw r25, r0
    blt lbl_800FF93C
    lwz r26, 0x8(r26)
lbl_800FFA98:
    lwz r27, 0x0(r26)
    cmplwi r27, 0x1
    bne lbl_800FF91C
    lmw r22, 0xd8(r1)
    lwz r0, 0x104(r1)
    mtlr r0
    addi r1, r1, 0x100
    blr
}

asm void fn_800FFAB8() {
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
    lwz r0, lbl_8027A0CC(r2)
    addi r4, r1, 0xc
    li r3, 0x4
    stw r0, 0xc(r1)
    bl GXSetChanAmbColor
    lwz r0, lbl_8027A0D0(r2)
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
    li r5, 0x1
    li r6, 0x0
    bl GXSetBlendMode
    lwz r3, 0xc(r31)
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
    bl GXSetNumTevStages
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
    bl fn_80066ECC
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_800FFCB8() {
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
    bne lbl_800FFE00
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    blt lbl_800FFE00
    mr r4, r31
    bl fn_8010197C
    cmpwi r3, 0x0
    beq lbl_800FFE00
    li r3, 0x0
    bl fn_8004F460
    cmpwi r3, 0x0
    bne lbl_800FFE00
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r0, 0x2e(r3)
    clrlwi. r0, r0, 31
    beq lbl_800FFE00
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    lwz r3, 0x3c(r3)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_800FFE00
    mr r3, r30
    mr r4, r31
    bl fn_800FFAB8
    lis r4, lbl_80202B00@ha
    li r3, 0xb
    addi r4, r4, lbl_80202B00@l
    li r5, 0x4
    bl GXSetArray
    lis r4, lbl_80202AE0@ha
    li r3, 0xd
    addi r4, r4, lbl_80202AE0@l
    li r5, 0x8
    bl GXSetArray
    bl GXClearVtxDesc
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xb
    li r4, 0x2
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
    bl fn_800FF850
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_800FFE00:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800FFE18() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r30, 0x54(r3)
    b lbl_800FFEF0
lbl_800FFE3C:
    li r5, 0x0
    li r3, 0x0
    b lbl_800FFE88
lbl_800FFE48:
    lwz r0, 0x2c(r31)
    addi r5, r5, 0x1
    add r4, r0, r3
    addi r3, r3, 0x54
    lfs f1, 0xc(r4)
    lfs f0, 0x48(r4)
    fadds f0, f1, f0
    stfs f0, 0xc(r4)
    lfs f1, 0x10(r4)
    lfs f0, 0x4c(r4)
    fadds f0, f1, f0
    stfs f0, 0x10(r4)
    lfs f1, 0x14(r4)
    lfs f0, 0x50(r4)
    fadds f0, f1, f0
    stfs f0, 0x14(r4)
lbl_800FFE88:
    lwz r0, 0x30(r29)
    cmpw r5, r0
    blt lbl_800FFE48
    li r3, 0x0
    bl fn_80062090
    lwz r0, 0x28(r31)
    lwz r4, 0x2c(r31)
    mulli r3, r0, 0x54
    addi r0, r3, 0x10
    lfsx f0, r4, r0
    fcmpo cr0, f0, f1
    bge lbl_800FFEEC
    lwz r5, 0x14(r31)
    addi r4, r31, 0x1c
    lwz r3, 0x18(r31)
    addi r0, r29, 0x58
    stw r3, 0x8(r5)
    stw r5, 0x4(r3)
    lwz r3, 0x60(r29)
    stw r4, 0x4(r3)
    stw r31, 0x1c(r31)
    stw r0, 0x20(r31)
    lwz r0, 0x60(r29)
    stw r0, 0x24(r31)
    stw r4, 0x60(r29)
lbl_800FFEEC:
    lwz r30, 0x8(r30)
lbl_800FFEF0:
    lwz r31, 0x0(r30)
    cmplwi r31, 0x1
    bne lbl_800FFE3C
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800FFF18() {
    nofralloc
    lfs f2, 0x38(r3)
    lfs f0, 0x34(r3)
    lfs f1, lbl_8027A150(r2)
    fadds f0, f2, f0
    stfs f0, 0x38(r3)
    lfs f0, 0x38(r3)
    fcmpo cr0, f0, f1
    bltlr
    lwz r9, 0x60(r3)
    addi r4, r3, 0x4c
    b lbl_800FFFE8
lbl_800FFF44:
    li r7, 0x0
    li r5, 0x0
    b lbl_800FFF90
lbl_800FFF50:
    lwz r0, 0x2c(r8)
    addi r7, r7, 0x1
    lfs f0, 0x6c(r3)
    add r6, r0, r5
    addi r5, r5, 0x54
    stfs f0, 0xc(r6)
    lfs f0, 0x70(r3)
    stfs f0, 0x10(r6)
    lfs f0, 0x74(r3)
    stfs f0, 0x14(r6)
    lfs f0, 0x0(r6)
    stfs f0, 0x6c(r3)
    lfs f0, 0x4(r6)
    stfs f0, 0x70(r3)
    lfs f0, 0x8(r6)
    stfs f0, 0x74(r3)
lbl_800FFF90:
    lwz r0, 0x30(r3)
    cmpw r7, r0
    blt lbl_800FFF50
    lwz r7, 0x20(r8)
    addi r6, r8, 0x10
    lwz r5, 0x24(r8)
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x54(r3)
    stw r6, 0x4(r5)
    stw r8, 0x10(r8)
    stw r4, 0x14(r8)
    lwz r0, 0x54(r3)
    stw r0, 0x18(r8)
    stw r6, 0x54(r3)
    lfs f0, 0x38(r3)
    fsubs f0, f0, f1
    stfs f0, 0x38(r3)
    lfs f0, 0x38(r3)
    fcmpo cr0, f0, f1
    bltlr
    lwz r9, 0x8(r9)
lbl_800FFFE8:
    lwz r8, 0x0(r9)
    cmplwi r8, 0x1
    bne lbl_800FFF44
    blr
}

asm void fn_800FFFF8() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    beq lbl_80100078
    clrlwi. r0, r4, 31
    beq lbl_80100038
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_80100164
lbl_80100038:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_80100070
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_80100070
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x58(r3)
    cmpwi r0, 0x3e9
    bne lbl_80100070
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_80100164
lbl_80100070:
    li r3, 0x0
    b lbl_80100164
lbl_80100078:
    lwz r0, 0x4(r31)
    cmpwi r0, 0xf2
    bge lbl_8010008C
    cmpwi r0, 0xf0
    bge lbl_801000BC
lbl_8010008C:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    beq lbl_801000A4
    li r3, 0x0
    b lbl_80100164
lbl_801000A4:
    li r3, 0x0
    bl fn_8004F460
    cmpwi r3, 0x0
    beq lbl_801000BC
    li r3, 0x0
    b lbl_80100164
lbl_801000BC:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x2
    beq lbl_80100130
    bge lbl_801000DC
    cmpwi r0, 0x0
    beq lbl_801000F4
    bge lbl_801000FC
    b lbl_80100160
lbl_801000DC:
    cmpwi r0, 0xf1
    beq lbl_8010014C
    bge lbl_80100160
    cmpwi r0, 0xf0
    bge lbl_80100144
    b lbl_80100160
lbl_801000F4:
    li r0, 0x1
    stw r0, 0x4(r31)
lbl_801000FC:
    li r29, 0x0
    b lbl_80100118
lbl_80100104:
    mr r3, r31
    bl fn_800FFF18
    mr r3, r31
    bl fn_800FFE18
    addi r29, r29, 0x1
lbl_80100118:
    lwz r0, 0x68(r31)
    cmpw r29, r0
    blt lbl_80100104
    li r0, 0x2
    stw r0, 0x4(r31)
    b lbl_80100160
lbl_80100130:
    mr r3, r31
    bl fn_800FFF18
    mr r3, r31
    bl fn_800FFE18
    b lbl_80100160
lbl_80100144:
    li r0, 0xf1
    stw r0, 0x4(r31)
lbl_8010014C:
    lwz r3, 0x8(r31)
    bl fn_801D7E68
    li r0, -0x1
    li r30, 0x1
    stw r0, 0x4(r31)
lbl_80100160:
    mr r3, r30
lbl_80100164:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80100180() {
    nofralloc
    stwu r1, -0x1d0(r1)
    mflr r0
    stw r0, 0x1d4(r1)
    stfd f31, 0x1c0(r1)
    psq_st f31, 0x1c8(r1), 0, 0
    stfd f30, 0x1b0(r1)
    psq_st f30, 0x1b8(r1), 0, 0
    stfd f29, 0x1a0(r1)
    psq_st f29, 0x1a8(r1), 0, 0
    stfd f28, 0x190(r1)
    psq_st f28, 0x198(r1), 0, 0
    stfd f27, 0x180(r1)
    psq_st f27, 0x188(r1), 0, 0
    stfd f26, 0x170(r1)
    psq_st f26, 0x178(r1), 0, 0
    stfd f25, 0x160(r1)
    psq_st f25, 0x168(r1), 0, 0
    stfd f24, 0x150(r1)
    psq_st f24, 0x158(r1), 0, 0
    stfd f23, 0x140(r1)
    psq_st f23, 0x148(r1), 0, 0
    stfd f22, 0x130(r1)
    psq_st f22, 0x138(r1), 0, 0
    stfd f21, 0x120(r1)
    psq_st f21, 0x128(r1), 0, 0
    stfd f20, 0x110(r1)
    psq_st f20, 0x118(r1), 0, 0
    stfd f19, 0x100(r1)
    psq_st f19, 0x108(r1), 0, 0
    stfd f18, 0xf0(r1)
    psq_st f18, 0xf8(r1), 0, 0
    stmw r20, 0xc0(r1)
    lis r4, lbl_802233A8@ha
    mr r21, r3
    addi r3, r4, lbl_802233A8@l
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_80100220
    li r3, 0x0
    b lbl_801008C8
lbl_80100220:
    lis r4, lbl_802261D8@ha
    lis r3, lbl_80213298@ha
    addi r5, r4, lbl_802261D8@l
    li r4, 0x808
    lwz r0, 0x90(r5)
    addi r3, r3, lbl_80213298@l
    slwi r0, r0, 3
    lwzx r3, r3, r0
    bl fn_800710B0
    mr. r28, r3
    bne lbl_80100254
    li r3, 0x0
    b lbl_801008C8
lbl_80100254:
    lis r4, fn_800FFFF8@ha
    li r3, 0x10
    addi r4, r4, fn_800FFFF8@l
    li r5, 0x78
    bl fn_80015004
    mr. r24, r3
    bne lbl_80100278
    li r3, 0x0
    b lbl_801008C8
lbl_80100278:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_800FFCB8@ha
    li r5, 0x19
    addi r4, r4, fn_800FFCB8@l
    mr r20, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, fn_800FF810@ha
    mr r3, r20
    addi r5, r4, fn_800FF810@l
    mr r6, r24
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r24
    li r4, 0x0
    li r5, 0x78
    bl memset
    li r7, 0x1
    lis r4, 0x4330
    stw r7, 0x40(r24)
    addi r6, r24, 0x40
    addi r5, r24, 0x4c
    addi r3, r24, 0x58
    stw r6, 0x44(r24)
    li r0, 0x0
    lfs f0, lbl_8027A134(r2)
    stw r6, 0x48(r24)
    lfd f4, lbl_8027A148(r2)
    stw r7, 0x4c(r24)
    lfd f5, lbl_8027A158(r2)
    stw r5, 0x50(r24)
    lfs f1, lbl_8027A160(r2)
    stw r5, 0x54(r24)
    stw r7, 0x58(r24)
    stw r3, 0x5c(r24)
    stw r3, 0x60(r24)
    lwz r3, 0x0(r21)
    stw r4, 0x88(r1)
    stw r3, 0x0(r24)
    stw r0, 0x4(r24)
    stw r20, 0x8(r24)
    stw r28, 0xc(r24)
    lwz r0, 0x4(r21)
    stw r4, 0x80(r1)
    stw r0, 0x24(r24)
    lwz r0, 0x8(r21)
    stw r4, 0x78(r1)
    stw r0, 0x30(r24)
    lfs f2, 0xc(r21)
    stw r4, 0x90(r1)
    stfs f2, 0x34(r24)
    stfs f0, 0x38(r24)
    lwz r0, 0x10(r21)
    lwz r3, 0x14(r21)
    xoris r0, r0, 0x8000
    lwz r5, 0x18(r21)
    stw r0, 0x8c(r1)
    xoris r0, r3, 0x8000
    xoris r3, r5, 0x8000
    stw r0, 0x84(r1)
    lfd f0, 0x88(r1)
    stw r3, 0x7c(r1)
    fsubs f0, f0, f4
    lfd f2, 0x80(r1)
    lfd f3, 0x78(r1)
    fsubs f2, f2, f4
    stw r4, 0xa0(r1)
    fmul f0, f5, f0
    stw r4, 0xb0(r1)
    fsubs f3, f3, f4
    fmul f2, f5, f2
    fmul f3, f5, f3
    frsp f0, f0
    frsp f2, f2
    frsp f3, f3
    stfs f0, 0x10(r24)
    stfs f2, 0x14(r24)
    stfs f3, 0x18(r24)
    lwz r0, 0x1c(r21)
    xoris r0, r0, 0x8000
    stw r0, 0x94(r1)
    lfd f0, 0x90(r1)
    fsubs f0, f0, f4
    fmul f0, f5, f0
    fctiwz f0, f0
    stfd f0, 0x98(r1)
    lwz r0, 0x9c(r1)
    sth r0, 0x28(r24)
    lwz r0, 0x20(r21)
    xoris r0, r0, 0x8000
    stw r0, 0xa4(r1)
    lfd f0, 0xa0(r1)
    fsubs f0, f0, f4
    fmul f0, f5, f0
    fctiwz f0, f0
    stfd f0, 0xa8(r1)
    lwz r0, 0xac(r1)
    sth r0, 0x2a(r24)
    lwz r0, 0x2c(r21)
    xoris r0, r0, 0x8000
    stw r0, 0xb4(r1)
    lfd f0, 0xb0(r1)
    fsubs f0, f0, f4
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0xb8(r1)
    lwz r0, 0xbc(r1)
    stw r0, 0x64(r24)
    lwz r0, 0x30(r24)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r5, 0x24(r24)
    mulli r4, r0, 0x54
    addi r0, r4, 0x30
    mullw r20, r5, r0
    mr r4, r20
    bl M_Alloc_Full
    mr r5, r20
    mr r25, r3
    li r4, 0x0
    bl memset
    stw r25, 0x3c(r24)
    lis r3, 0x1
    lfs f0, lbl_8027A188(r2)
    addi r31, r3, -0x8000
    lfs f21, 0x24(r21)
    addi r28, r24, 0x40
    lfs f20, 0x28(r21)
    addi r29, r24, 0x58
    lfd f26, lbl_8027A148(r2)
    li r22, 0x0
    fadds f1, f21, f20
    lfs f27, lbl_8027A13C(r2)
    fsubs f23, f20, f21
    lfs f28, lbl_8027A140(r2)
    lfs f29, lbl_8027A138(r2)
    lis r30, 0x4330
    fmuls f0, f1, f0
    lfs f30, lbl_8027A134(r2)
    lfd f31, lbl_8027A108(r2)
    lfs f18, lbl_8027A18C(r2)
    fadds f25, f0, f0
    lfs f19, lbl_8027A190(r2)
    fneg f24, f0
    b lbl_801007B8
lbl_801004CC:
    lwz r3, 0x48(r24)
    addi r5, r25, 0x4
    addi r4, r25, 0x1c
    fmr f22, f20
    stw r5, 0x4(r3)
    addi r6, r25, 0x30
    mr r27, r25
    li r21, 0x0
    stw r25, 0x4(r25)
    li r26, 0x0
    stw r28, 0x8(r25)
    lwz r0, 0x48(r24)
    stw r0, 0xc(r25)
    stw r5, 0x48(r24)
    lwz r3, 0x60(r24)
    stw r4, 0x4(r3)
    stw r25, 0x1c(r25)
    stw r29, 0x20(r25)
    lwz r0, 0x60(r24)
    stw r0, 0x24(r25)
    stw r4, 0x60(r24)
    stw r24, 0x0(r25)
    lwz r0, 0x30(r24)
    mulli r0, r0, 0x54
    stw r6, 0x2c(r25)
    add r25, r6, r0
    b lbl_801007A8
lbl_80100538:
    lwz r0, 0x2c(r27)
    add r23, r0, r26
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r30, 0xb8(r1)
    stw r0, 0xbc(r1)
    lfd f0, 0xb8(r1)
    stfs f30, 0xc(r1)
    fsubs f0, f0, f26
    fmuls f0, f27, f0
    fdivs f0, f0, f28
    fadds f0, f29, f0
    stfs f0, 0x8(r1)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lhz r3, 0x2a(r24)
    stw r0, 0xb4(r1)
    lhz r0, 0x28(r24)
    stw r30, 0xb0(r1)
    lfs f4, 0x8(r1)
    lfd f0, 0xb0(r1)
    stw r3, 0xac(r1)
    fsubs f2, f0, f26
    lfs f1, 0x10(r24)
    stw r30, 0xa8(r1)
    frsp f0, f30
    fmuls f5, f27, f2
    lfd f2, 0xa8(r1)
    stw r0, 0xa4(r1)
    fsubs f3, f2, f31
    fdivs f5, f5, f28
    stw r30, 0xa0(r1)
    lfd f2, 0xa0(r1)
    fmuls f3, f4, f3
    fadds f4, f29, f5
    fsubs f2, f2, f31
    fadds f1, f1, f3
    stfs f3, 0x8(r1)
    fmuls f2, f4, f2
    stfs f4, 0x10(r1)
    stfs f1, 0x0(r23)
    lfs f1, 0x14(r24)
    stfs f2, 0x10(r1)
    fadds f0, f1, f0
    stfs f0, 0x4(r23)
    lfs f0, 0x18(r24)
    fadds f0, f0, f2
    stfs f0, 0x8(r23)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r30, 0x98(r1)
    stw r0, 0x9c(r1)
    lfd f0, 0x98(r1)
    fsubs f0, f0, f26
    fmuls f0, f25, f0
    fdivs f0, f0, f28
    fadds f0, f24, f0
    stfs f0, 0x48(r23)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r30, 0x90(r1)
    stw r0, 0x94(r1)
    lfd f0, 0x90(r1)
    fsubs f0, f0, f26
    fmuls f0, f23, f0
    fdivs f0, f0, f28
    fadds f0, f21, f0
    stfs f0, 0x4c(r23)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r30, 0x88(r1)
    stw r0, 0x8c(r1)
    lfd f0, 0x88(r1)
    fsubs f0, f0, f26
    fmuls f0, f25, f0
    fdivs f0, f0, f28
    fadds f0, f24, f0
    stfs f0, 0x50(r23)
    lfs f0, 0x4c(r23)
    fcmpo cr0, f0, f22
    cror eq, lt, eq
    bne lbl_80100688
    stw r21, 0x28(r27)
    lfs f22, 0x4c(r23)
lbl_80100688:
    lfs f0, 0x4c(r23)
    addi r3, r1, 0x44
    fneg f0, f0
    stfs f0, 0x4c(r23)
    stfs f18, 0x18(r23)
    stfs f30, 0x1c(r23)
    stfs f30, 0x20(r23)
    stfs f27, 0x24(r23)
    stfs f30, 0x28(r23)
    stfs f30, 0x2c(r23)
    stfs f27, 0x30(r23)
    stfs f19, 0x34(r23)
    stfs f30, 0x38(r23)
    stfs f18, 0x3c(r23)
    stfs f19, 0x40(r23)
    stfs f30, 0x44(r23)
    bl PSMTXIdentity
    addi r3, r23, 0x48
    bl fn_80042254
    mr r20, r3
    addi r3, r23, 0x48
    bl fn_800421C4
    subfic r3, r3, 0x4000
    lwz r6, lbl_8027703C(r13)
    addi r0, r3, 0x2
    li r4, 0x78
    srawi r5, r0, 2
    addi r3, r1, 0x14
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
    subf r3, r20, r31
    lwz r6, lbl_8027703C(r13)
    addi r0, r3, 0x2
    li r4, 0x79
    srawi r5, r0, 2
    addi r3, r1, 0x14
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
    addi r4, r23, 0x18
    addi r3, r1, 0x44
    mr r5, r4
    bl PSMTXMultVec
    addi r4, r23, 0x24
    addi r3, r1, 0x44
    mr r5, r4
    bl PSMTXMultVec
    addi r4, r23, 0x30
    addi r3, r1, 0x44
    mr r5, r4
    bl PSMTXMultVec
    addi r4, r23, 0x3c
    addi r3, r1, 0x44
    mr r5, r4
    bl PSMTXMultVec
    addi r26, r26, 0x54
    addi r21, r21, 0x1
lbl_801007A8:
    lwz r0, 0x30(r24)
    cmpw r21, r0
    blt lbl_80100538
    addi r22, r22, 0x1
lbl_801007B8:
    lwz r0, 0x24(r24)
    cmpw r22, r0
    blt lbl_801004CC
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xbc(r1)
    lfs f0, lbl_8027A134(r2)
    stw r0, 0xb8(r1)
    lfd f2, lbl_8027A148(r2)
    lfd f1, 0xb8(r1)
    lfs f3, lbl_8027A13C(r2)
    fsubs f4, f1, f2
    lfs f2, lbl_8027A140(r2)
    lfs f1, lbl_8027A138(r2)
    stfs f0, 0xc(r1)
    fmuls f0, f3, f4
    fdivs f0, f0, f2
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl HSD_Rand
    lis r5, 0x4330
    xoris r0, r3, 0x8000
    stw r0, 0xb4(r1)
    mr r3, r24
    lhz r4, 0x2a(r24)
    stw r5, 0xb0(r1)
    lfd f2, lbl_8027A148(r2)
    lfd f0, 0xb0(r1)
    lfs f1, lbl_8027A13C(r2)
    fsubs f2, f0, f2
    lhz r0, 0x28(r24)
    lfs f0, lbl_8027A140(r2)
    stw r4, 0xac(r1)
    fmuls f1, f1, f2
    lfd f4, lbl_8027A108(r2)
    stw r5, 0xa8(r1)
    lfs f5, 0x8(r1)
    lfd f2, 0xa8(r1)
    fdivs f7, f1, f0
    lfs f6, lbl_8027A138(r2)
    lfs f1, 0x10(r24)
    stw r0, 0xa4(r1)
    lfs f0, 0xc(r1)
    stw r5, 0xa0(r1)
    fsubs f3, f2, f4
    lfd f2, 0xa0(r1)
    fadds f6, f6, f7
    fsubs f2, f2, f4
    fmuls f3, f5, f3
    stfs f6, 0x10(r1)
    fmuls f2, f6, f2
    fadds f1, f1, f3
    stfs f3, 0x8(r1)
    stfs f2, 0x10(r1)
    stfs f1, 0x6c(r24)
    lfs f1, 0x14(r24)
    fadds f0, f1, f0
    stfs f0, 0x70(r24)
    lfs f0, 0x18(r24)
    fadds f0, f0, f2
    stfs f0, 0x74(r24)
    lfs f0, 0x14(r24)
    fdivs f0, f0, f20
    fctiwz f0, f0
    stfd f0, 0x98(r1)
    lwz r0, 0x9c(r1)
    stw r0, 0x68(r24)
lbl_801008C8:
    psq_l f31, 0x1c8(r1), 0, 0
    lfd f31, 0x1c0(r1)
    psq_l f30, 0x1b8(r1), 0, 0
    lfd f30, 0x1b0(r1)
    psq_l f29, 0x1a8(r1), 0, 0
    lfd f29, 0x1a0(r1)
    psq_l f28, 0x198(r1), 0, 0
    lfd f28, 0x190(r1)
    psq_l f27, 0x188(r1), 0, 0
    lfd f27, 0x180(r1)
    psq_l f26, 0x178(r1), 0, 0
    lfd f26, 0x170(r1)
    psq_l f25, 0x168(r1), 0, 0
    lfd f25, 0x160(r1)
    psq_l f24, 0x158(r1), 0, 0
    lfd f24, 0x150(r1)
    psq_l f23, 0x148(r1), 0, 0
    lfd f23, 0x140(r1)
    psq_l f22, 0x138(r1), 0, 0
    lfd f22, 0x130(r1)
    psq_l f21, 0x128(r1), 0, 0
    lfd f21, 0x120(r1)
    psq_l f20, 0x118(r1), 0, 0
    lfd f20, 0x110(r1)
    psq_l f19, 0x108(r1), 0, 0
    lfd f19, 0x100(r1)
    psq_l f18, 0xf8(r1), 0, 0
    lfd f18, 0xf0(r1)
    lmw r20, 0xc0(r1)
    lwz r0, 0x1d4(r1)
    mtlr r0
    addi r1, r1, 0x1d0
    blr
}

asm void fn_8010094C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lis r3, lbl_80222BA8@ha
    lwz r4, 0x3c(r31)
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

asm void fn_8010098C() {
    nofralloc
    stwu r1, -0x100(r1)
    mflr r0
    stw r0, 0x104(r1)
    stfd f31, 0xf0(r1)
    psq_st f31, 0xf8(r1), 0, 0
    stmw r27, 0xdc(r1)
    mr r27, r3
    mr r31, r4
    addi r3, r1, 0x44
    bl PSMTXIdentity
    lwz r5, 0x28(r27)
    addi r3, r1, 0x8
    lwz r4, 0x24(r27)
    lfs f0, 0xc(r5)
    lfs f1, 0xc(r4)
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x10(r4)
    lfs f0, 0x10(r5)
    fsubs f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x14(r4)
    lfs f0, 0x14(r5)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl fn_80042254
    mr r30, r3
    addi r3, r1, 0x8
    bl fn_800421C4
    neg r3, r3
    lwz r6, lbl_8027703C(r13)
    addi r0, r3, 0x2
    li r4, 0x78
    srawi r5, r0, 2
    addi r3, r1, 0x14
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
    lis r3, 0x1
    lwz r6, lbl_8027703C(r13)
    addi r0, r3, -0x8000
    li r4, 0x79
    subf r5, r30, r0
    addi r3, r1, 0x14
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
    lfs f1, lbl_8027A180(r2)
    addi r29, r1, 0x80
    lfs f0, lbl_8027A134(r2)
    addi r4, r1, 0x74
    lfs f2, lbl_8027A194(r2)
    mr r5, r4
    stfs f1, 0x78(r1)
    addi r3, r1, 0x44
    stfs f2, 0x74(r1)
    stfs f0, 0x7c(r1)
    stfs f1, 0x80(r1)
    stfs f1, 0x84(r1)
    stfs f0, 0x88(r1)
    bl PSMTXMultVec
    mr r4, r29
    mr r5, r29
    addi r3, r1, 0x44
    bl PSMTXMultVec
    lwz r27, 0x54(r31)
    lis r30, 0xcc01
    b lbl_80100C00
lbl_80100ADC:
    lwz r0, 0x30(r31)
    li r3, 0x80
    li r4, 0x0
    rlwinm r5, r0, 2, 16, 29
    bl GXBegin
    li r8, 0x0
    li r6, 0x0
    b lbl_80100BF0
lbl_80100AFC:
    lwz r0, 0x2c(r28)
    li r5, 0x0
    lfs f5, 0x74(r1)
    li r4, 0x1
    add r7, r0, r6
    lfs f4, 0x78(r1)
    lfs f31, 0xc(r7)
    li r3, 0x2
    lfs f12, 0x10(r7)
    li r0, 0x3
    fadds f13, f31, f5
    lfs f2, 0x80(r1)
    lfs f1, 0x4(r29)
    fadds f11, f12, f4
    lfs f10, 0x14(r7)
    fadds f8, f31, f2
    lfs f3, 0x7c(r1)
    fadds f7, f12, f1
    lfs f0, 0x8(r29)
    fsubs f5, f31, f5
    fadds f9, f10, f3
    stfs f13, 0xa4(r1)
    fadds f6, f10, f0
    stfs f13, -0x8000(r30)
    fsubs f4, f12, f4
    fsubs f3, f10, f3
    stfs f11, -0x8000(r30)
    fsubs f2, f31, f2
    fsubs f1, f12, f1
    addi r6, r6, 0x24
    stfs f9, -0x8000(r30)
    fsubs f0, f10, f0
    addi r8, r8, 0x1
    stb r5, -0x8000(r30)
    stb r5, -0x8000(r30)
    stfs f8, -0x8000(r30)
    stfs f7, -0x8000(r30)
    stfs f6, -0x8000(r30)
    stb r4, -0x8000(r30)
    stb r4, -0x8000(r30)
    stfs f5, -0x8000(r30)
    stfs f4, -0x8000(r30)
    stfs f3, -0x8000(r30)
    stb r3, -0x8000(r30)
    stb r3, -0x8000(r30)
    stfs f2, -0x8000(r30)
    stfs f1, -0x8000(r30)
    stfs f0, -0x8000(r30)
    stb r0, -0x8000(r30)
    stfs f11, 0xa8(r1)
    stfs f9, 0xac(r1)
    stfs f8, 0xb0(r1)
    stfs f7, 0xb4(r1)
    stfs f6, 0xb8(r1)
    stfs f5, 0xbc(r1)
    stfs f4, 0xc0(r1)
    stfs f3, 0xc4(r1)
    stfs f2, 0xc8(r1)
    stfs f1, 0xcc(r1)
    stfs f0, 0xd0(r1)
    stb r0, -0x8000(r30)
lbl_80100BF0:
    lwz r0, 0x30(r31)
    cmpw r8, r0
    blt lbl_80100AFC
    lwz r27, 0x8(r27)
lbl_80100C00:
    lwz r28, 0x0(r27)
    cmplwi r28, 0x1
    bne lbl_80100ADC
    psq_l f31, 0xf8(r1), 0, 0
    lfd f31, 0xf0(r1)
    lmw r27, 0xdc(r1)
    lwz r0, 0x104(r1)
    mtlr r0
    addi r1, r1, 0x100
    blr
}

asm void fn_80100C28() {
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
    lwz r0, lbl_8027A0C4(r2)
    addi r4, r1, 0xc
    li r3, 0x4
    stw r0, 0xc(r1)
    bl GXSetChanAmbColor
    lwz r0, lbl_8027A0C8(r2)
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
    li r5, 0x1
    li r6, 0x0
    bl GXSetBlendMode
    lwz r3, 0xc(r31)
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
    bl GXSetNumTevStages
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
    bl fn_80066ECC
    lwz r0, 0x54(r1)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void fn_80100E28() {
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
    bne lbl_80100F70
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    blt lbl_80100F70
    mr r4, r31
    bl fn_8010197C
    cmpwi r3, 0x0
    beq lbl_80100F70
    li r3, 0x0
    bl fn_8004F460
    cmpwi r3, 0x0
    bne lbl_80100F70
    lis r3, lbl_802233A8@ha
    addi r3, r3, lbl_802233A8@l
    lha r0, 0x2e(r3)
    clrlwi. r0, r0, 31
    beq lbl_80100F70
    lis r3, lbl_802261D8@ha
    addi r3, r3, lbl_802261D8@l
    lwz r3, 0x221c(r3)
    lwz r3, 0x3c(r3)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_80100F70
    mr r3, r30
    mr r4, r31
    bl fn_80100C28
    lis r4, lbl_80202AD0@ha
    li r3, 0xb
    addi r4, r4, lbl_80202AD0@l
    li r5, 0x4
    bl GXSetArray
    lis r4, lbl_80202AB0@ha
    li r3, 0xd
    addi r4, r4, lbl_80202AB0@l
    li r5, 0x8
    bl GXSetArray
    bl GXClearVtxDesc
    li r3, 0x9
    li r4, 0x1
    bl GXSetVtxDesc
    li r3, 0xb
    li r4, 0x2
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
    bl fn_8010098C
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_80100F70:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80100F88() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r30, 0x54(r3)
    b lbl_80101060
lbl_80100FAC:
    li r5, 0x0
    li r3, 0x0
    b lbl_80100FF8
lbl_80100FB8:
    lwz r0, 0x2c(r31)
    addi r5, r5, 0x1
    add r4, r0, r3
    addi r3, r3, 0x24
    lfs f1, 0xc(r4)
    lfs f0, 0x18(r4)
    fadds f0, f1, f0
    stfs f0, 0xc(r4)
    lfs f1, 0x10(r4)
    lfs f0, 0x1c(r4)
    fadds f0, f1, f0
    stfs f0, 0x10(r4)
    lfs f1, 0x14(r4)
    lfs f0, 0x20(r4)
    fadds f0, f1, f0
    stfs f0, 0x14(r4)
lbl_80100FF8:
    lwz r0, 0x30(r29)
    cmpw r5, r0
    blt lbl_80100FB8
    li r3, 0x0
    bl fn_80062090
    lwz r0, 0x28(r31)
    lwz r4, 0x2c(r31)
    mulli r3, r0, 0x24
    addi r0, r3, 0x10
    lfsx f0, r4, r0
    fcmpo cr0, f0, f1
    bge lbl_8010105C
    lwz r5, 0x14(r31)
    addi r4, r31, 0x1c
    lwz r3, 0x18(r31)
    addi r0, r29, 0x58
    stw r3, 0x8(r5)
    stw r5, 0x4(r3)
    lwz r3, 0x60(r29)
    stw r4, 0x4(r3)
    stw r31, 0x1c(r31)
    stw r0, 0x20(r31)
    lwz r0, 0x60(r29)
    stw r0, 0x24(r31)
    stw r4, 0x60(r29)
lbl_8010105C:
    lwz r30, 0x8(r30)
lbl_80101060:
    lwz r31, 0x0(r30)
    cmplwi r31, 0x1
    bne lbl_80100FAC
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80101088() {
    nofralloc
    lfs f2, 0x38(r3)
    lfs f0, 0x34(r3)
    lfs f1, lbl_8027A150(r2)
    fadds f0, f2, f0
    stfs f0, 0x38(r3)
    lfs f0, 0x38(r3)
    fcmpo cr0, f0, f1
    bltlr
    lwz r9, 0x60(r3)
    addi r4, r3, 0x4c
    b lbl_80101158
lbl_801010B4:
    li r7, 0x0
    li r5, 0x0
    b lbl_80101100
lbl_801010C0:
    lwz r0, 0x2c(r8)
    addi r7, r7, 0x1
    lfs f0, 0x6c(r3)
    add r6, r0, r5
    addi r5, r5, 0x24
    stfs f0, 0xc(r6)
    lfs f0, 0x70(r3)
    stfs f0, 0x10(r6)
    lfs f0, 0x74(r3)
    stfs f0, 0x14(r6)
    lfs f0, 0x0(r6)
    stfs f0, 0x6c(r3)
    lfs f0, 0x4(r6)
    stfs f0, 0x70(r3)
    lfs f0, 0x8(r6)
    stfs f0, 0x74(r3)
lbl_80101100:
    lwz r0, 0x30(r3)
    cmpw r7, r0
    blt lbl_801010C0
    lwz r7, 0x20(r8)
    addi r6, r8, 0x10
    lwz r5, 0x24(r8)
    stw r5, 0x8(r7)
    stw r7, 0x4(r5)
    lwz r5, 0x54(r3)
    stw r6, 0x4(r5)
    stw r8, 0x10(r8)
    stw r4, 0x14(r8)
    lwz r0, 0x54(r3)
    stw r0, 0x18(r8)
    stw r6, 0x54(r3)
    lfs f0, 0x38(r3)
    fsubs f0, f0, f1
    stfs f0, 0x38(r3)
    lfs f0, 0x38(r3)
    fcmpo cr0, f0, f1
    bltlr
    lwz r9, 0x8(r9)
lbl_80101158:
    lwz r8, 0x0(r9)
    cmplwi r8, 0x1
    bne lbl_801010B4
    blr
}

asm void fn_80101168() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    beq lbl_801011E8
    clrlwi. r0, r4, 31
    beq lbl_801011A8
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_801012D4
lbl_801011A8:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_801011E0
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_801011E0
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x58(r3)
    cmpwi r0, 0x3e9
    bne lbl_801011E0
    li r0, 0xf0
    li r3, 0x1
    stw r0, 0x4(r31)
    b lbl_801012D4
lbl_801011E0:
    li r3, 0x0
    b lbl_801012D4
lbl_801011E8:
    lwz r0, 0x4(r31)
    cmpwi r0, 0xf2
    bge lbl_801011FC
    cmpwi r0, 0xf0
    bge lbl_8010122C
lbl_801011FC:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    beq lbl_80101214
    li r3, 0x0
    b lbl_801012D4
lbl_80101214:
    li r3, 0x0
    bl fn_8004F460
    cmpwi r3, 0x0
    beq lbl_8010122C
    li r3, 0x0
    b lbl_801012D4
lbl_8010122C:
    lwz r0, 0x4(r31)
    cmpwi r0, 0x2
    beq lbl_801012A0
    bge lbl_8010124C
    cmpwi r0, 0x0
    beq lbl_80101264
    bge lbl_8010126C
    b lbl_801012D0
lbl_8010124C:
    cmpwi r0, 0xf1
    beq lbl_801012BC
    bge lbl_801012D0
    cmpwi r0, 0xf0
    bge lbl_801012B4
    b lbl_801012D0
lbl_80101264:
    li r0, 0x1
    stw r0, 0x4(r31)
lbl_8010126C:
    li r29, 0x0
    b lbl_80101288
lbl_80101274:
    mr r3, r31
    bl fn_80101088
    mr r3, r31
    bl fn_80100F88
    addi r29, r29, 0x1
lbl_80101288:
    lwz r0, 0x68(r31)
    cmpw r29, r0
    blt lbl_80101274
    li r0, 0x2
    stw r0, 0x4(r31)
    b lbl_801012D0
lbl_801012A0:
    mr r3, r31
    bl fn_80101088
    mr r3, r31
    bl fn_80100F88
    b lbl_801012D0
lbl_801012B4:
    li r0, 0xf1
    stw r0, 0x4(r31)
lbl_801012BC:
    lwz r3, 0x8(r31)
    bl fn_801D7E68
    li r0, -0x1
    li r30, 0x1
    stw r0, 0x4(r31)
lbl_801012D0:
    mr r3, r30
lbl_801012D4:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_801012F0() {
    nofralloc
    stwu r1, -0x150(r1)
    mflr r0
    stw r0, 0x154(r1)
    stfd f31, 0x140(r1)
    psq_st f31, 0x148(r1), 0, 0
    stfd f30, 0x130(r1)
    psq_st f30, 0x138(r1), 0, 0
    stfd f29, 0x120(r1)
    psq_st f29, 0x128(r1), 0, 0
    stfd f28, 0x110(r1)
    psq_st f28, 0x118(r1), 0, 0
    stfd f27, 0x100(r1)
    psq_st f27, 0x108(r1), 0, 0
    stfd f26, 0xf0(r1)
    psq_st f26, 0xf8(r1), 0, 0
    stfd f25, 0xe0(r1)
    psq_st f25, 0xe8(r1), 0, 0
    stfd f24, 0xd0(r1)
    psq_st f24, 0xd8(r1), 0, 0
    stfd f23, 0xc0(r1)
    psq_st f23, 0xc8(r1), 0, 0
    stfd f22, 0xb0(r1)
    psq_st f22, 0xb8(r1), 0, 0
    stfd f21, 0xa0(r1)
    psq_st f21, 0xa8(r1), 0, 0
    stfd f20, 0x90(r1)
    psq_st f20, 0x98(r1), 0, 0
    stmw r22, 0x68(r1)
    lis r4, lbl_802233A8@ha
    mr r23, r3
    addi r3, r4, lbl_802233A8@l
    lwz r0, 0x4(r3)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_80101380
    li r3, 0x0
    b lbl_80101908
lbl_80101380:
    lis r4, lbl_802261D8@ha
    lis r3, lbl_80213298@ha
    addi r5, r4, lbl_802261D8@l
    li r4, 0x808
    lwz r0, 0x90(r5)
    addi r3, r3, lbl_80213298@l
    slwi r0, r0, 3
    lwzx r3, r3, r0
    bl fn_800710B0
    mr. r29, r3
    bne lbl_801013B4
    li r3, 0x0
    b lbl_80101908
lbl_801013B4:
    lis r4, fn_80101168@ha
    li r3, 0x10
    addi r4, r4, fn_80101168@l
    li r5, 0x78
    bl fn_80015004
    mr. r25, r3
    bne lbl_801013D8
    li r3, 0x0
    b lbl_80101908
lbl_801013D8:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_80100E28@ha
    li r5, 0x19
    addi r4, r4, fn_80100E28@l
    mr r24, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, fn_8010094C@ha
    mr r3, r24
    addi r5, r4, fn_8010094C@l
    mr r6, r25
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r25
    li r4, 0x0
    li r5, 0x78
    bl memset
    li r7, 0x1
    lis r4, 0x4330
    stw r7, 0x40(r25)
    addi r6, r25, 0x40
    addi r5, r25, 0x4c
    addi r3, r25, 0x58
    stw r6, 0x44(r25)
    li r0, 0x0
    lfs f0, lbl_8027A134(r2)
    stw r6, 0x48(r25)
    lfd f4, lbl_8027A148(r2)
    stw r7, 0x4c(r25)
    lfd f5, lbl_8027A158(r2)
    stw r5, 0x50(r25)
    lfs f1, lbl_8027A160(r2)
    stw r5, 0x54(r25)
    stw r7, 0x58(r25)
    stw r3, 0x5c(r25)
    stw r3, 0x60(r25)
    lwz r3, 0x0(r23)
    stw r4, 0x28(r1)
    stw r3, 0x0(r25)
    stw r0, 0x4(r25)
    stw r24, 0x8(r25)
    stw r29, 0xc(r25)
    lwz r0, 0x4(r23)
    stw r4, 0x20(r1)
    stw r0, 0x24(r25)
    lwz r0, 0x8(r23)
    stw r4, 0x18(r1)
    stw r0, 0x30(r25)
    lfs f2, 0xc(r23)
    stw r4, 0x30(r1)
    stfs f2, 0x34(r25)
    stfs f0, 0x38(r25)
    lwz r0, 0x10(r23)
    lwz r3, 0x14(r23)
    xoris r0, r0, 0x8000
    lwz r5, 0x18(r23)
    stw r0, 0x2c(r1)
    xoris r0, r3, 0x8000
    xoris r3, r5, 0x8000
    stw r0, 0x24(r1)
    lfd f0, 0x28(r1)
    stw r3, 0x1c(r1)
    fsubs f0, f0, f4
    lfd f2, 0x20(r1)
    lfd f3, 0x18(r1)
    fsubs f2, f2, f4
    stw r4, 0x40(r1)
    fmul f0, f5, f0
    stw r4, 0x50(r1)
    fsubs f3, f3, f4
    fmul f2, f5, f2
    fmul f3, f5, f3
    frsp f0, f0
    frsp f2, f2
    frsp f3, f3
    stfs f0, 0x10(r25)
    stfs f2, 0x14(r25)
    stfs f3, 0x18(r25)
    lwz r0, 0x1c(r23)
    xoris r0, r0, 0x8000
    stw r0, 0x34(r1)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f4
    fmul f0, f5, f0
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r0, 0x3c(r1)
    sth r0, 0x28(r25)
    lwz r0, 0x20(r23)
    xoris r0, r0, 0x8000
    stw r0, 0x44(r1)
    lfd f0, 0x40(r1)
    fsubs f0, f0, f4
    fmul f0, f5, f0
    fctiwz f0, f0
    stfd f0, 0x48(r1)
    lwz r0, 0x4c(r1)
    sth r0, 0x2a(r25)
    lwz r0, 0x2c(r23)
    xoris r0, r0, 0x8000
    stw r0, 0x54(r1)
    lfd f0, 0x50(r1)
    fsubs f0, f0, f4
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x58(r1)
    lwz r0, 0x5c(r1)
    stw r0, 0x64(r25)
    lwz r0, 0x30(r25)
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    lwz r5, 0x24(r25)
    mulli r4, r0, 0x24
    addi r0, r4, 0x30
    mullw r22, r5, r0
    mr r4, r22
    bl M_Alloc_Full
    mr r5, r22
    mr r26, r3
    li r4, 0x0
    bl memset
    stw r26, 0x3c(r25)
    addi r29, r25, 0x40
    lfs f0, lbl_8027A174(r2)
    addi r30, r25, 0x58
    lfs f21, 0x24(r23)
    li r24, 0x0
    lfs f20, 0x28(r23)
    lis r31, 0x4330
    lfd f26, lbl_8027A148(r2)
    fadds f1, f21, f20
    lfs f27, lbl_8027A13C(r2)
    fsubs f23, f20, f21
    lfs f28, lbl_8027A140(r2)
    lfs f29, lbl_8027A138(r2)
    fmuls f0, f1, f0
    lfs f30, lbl_8027A134(r2)
    lfd f31, lbl_8027A108(r2)
    fadds f25, f0, f0
    fneg f24, f0
    b lbl_801017F8
lbl_8010161C:
    lwz r3, 0x48(r25)
    addi r5, r26, 0x4
    addi r4, r26, 0x1c
    fmr f22, f20
    stw r5, 0x4(r3)
    addi r6, r26, 0x30
    mr r28, r26
    li r23, 0x0
    stw r26, 0x4(r26)
    li r27, 0x0
    stw r29, 0x8(r26)
    lwz r0, 0x48(r25)
    stw r0, 0xc(r26)
    stw r5, 0x48(r25)
    lwz r3, 0x60(r25)
    stw r4, 0x4(r3)
    stw r26, 0x1c(r26)
    stw r30, 0x20(r26)
    lwz r0, 0x60(r25)
    stw r0, 0x24(r26)
    stw r4, 0x60(r25)
    stw r25, 0x0(r26)
    lwz r0, 0x30(r25)
    mulli r0, r0, 0x24
    stw r6, 0x2c(r26)
    add r26, r6, r0
    b lbl_801017E8
lbl_80101688:
    lwz r0, 0x2c(r28)
    add r22, r0, r27
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r31, 0x58(r1)
    stw r0, 0x5c(r1)
    lfd f0, 0x58(r1)
    stfs f30, 0xc(r1)
    fsubs f0, f0, f26
    fmuls f0, f27, f0
    fdivs f0, f0, f28
    fadds f0, f29, f0
    stfs f0, 0x8(r1)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    lhz r3, 0x2a(r25)
    stw r0, 0x54(r1)
    lhz r0, 0x28(r25)
    stw r31, 0x50(r1)
    lfs f4, 0x8(r1)
    lfd f0, 0x50(r1)
    stw r3, 0x4c(r1)
    fsubs f2, f0, f26
    lfs f1, 0x10(r25)
    stw r31, 0x48(r1)
    frsp f0, f30
    fmuls f5, f27, f2
    lfd f2, 0x48(r1)
    stw r0, 0x44(r1)
    fsubs f3, f2, f31
    fdivs f5, f5, f28
    stw r31, 0x40(r1)
    lfd f2, 0x40(r1)
    fmuls f3, f4, f3
    fadds f4, f29, f5
    fsubs f2, f2, f31
    fadds f1, f1, f3
    stfs f3, 0x8(r1)
    fmuls f2, f4, f2
    stfs f4, 0x10(r1)
    stfs f1, 0x0(r22)
    lfs f1, 0x14(r25)
    stfs f2, 0x10(r1)
    fadds f0, f1, f0
    stfs f0, 0x4(r22)
    lfs f0, 0x18(r25)
    fadds f0, f0, f2
    stfs f0, 0x8(r22)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r31, 0x38(r1)
    stw r0, 0x3c(r1)
    lfd f0, 0x38(r1)
    fsubs f0, f0, f26
    fmuls f0, f25, f0
    fdivs f0, f0, f28
    fadds f0, f24, f0
    stfs f0, 0x18(r22)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r31, 0x30(r1)
    stw r0, 0x34(r1)
    lfd f0, 0x30(r1)
    fsubs f0, f0, f26
    fmuls f0, f23, f0
    fdivs f0, f0, f28
    fadds f0, f21, f0
    stfs f0, 0x1c(r22)
    bl HSD_Rand
    xoris r0, r3, 0x8000
    stw r31, 0x28(r1)
    stw r0, 0x2c(r1)
    lfd f0, 0x28(r1)
    fsubs f0, f0, f26
    fmuls f0, f25, f0
    fdivs f0, f0, f28
    fadds f0, f24, f0
    stfs f0, 0x20(r22)
    lfs f0, 0x1c(r22)
    fcmpo cr0, f0, f22
    bge lbl_801017D4
    stw r23, 0x28(r28)
    lfs f22, 0x1c(r22)
lbl_801017D4:
    lfs f0, 0x1c(r22)
    addi r27, r27, 0x24
    addi r23, r23, 0x1
    fneg f0, f0
    stfs f0, 0x1c(r22)
lbl_801017E8:
    lwz r0, 0x30(r25)
    cmpw r23, r0
    blt lbl_80101688
    addi r24, r24, 0x1
lbl_801017F8:
    lwz r0, 0x24(r25)
    cmpw r24, r0
    blt lbl_8010161C
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x5c(r1)
    lfs f0, lbl_8027A134(r2)
    stw r0, 0x58(r1)
    lfd f2, lbl_8027A148(r2)
    lfd f1, 0x58(r1)
    lfs f3, lbl_8027A13C(r2)
    fsubs f4, f1, f2
    lfs f2, lbl_8027A140(r2)
    lfs f1, lbl_8027A138(r2)
    stfs f0, 0xc(r1)
    fmuls f0, f3, f4
    fdivs f0, f0, f2
    fadds f0, f1, f0
    stfs f0, 0x8(r1)
    bl HSD_Rand
    lis r5, 0x4330
    xoris r0, r3, 0x8000
    stw r0, 0x54(r1)
    mr r3, r25
    lhz r4, 0x2a(r25)
    stw r5, 0x50(r1)
    lfd f2, lbl_8027A148(r2)
    lfd f0, 0x50(r1)
    lfs f1, lbl_8027A13C(r2)
    fsubs f2, f0, f2
    lhz r0, 0x28(r25)
    lfs f0, lbl_8027A140(r2)
    stw r4, 0x4c(r1)
    fmuls f1, f1, f2
    lfd f4, lbl_8027A108(r2)
    stw r5, 0x48(r1)
    lfs f5, 0x8(r1)
    lfd f2, 0x48(r1)
    fdivs f7, f1, f0
    lfs f6, lbl_8027A138(r2)
    lfs f1, 0x10(r25)
    stw r0, 0x44(r1)
    lfs f0, 0xc(r1)
    stw r5, 0x40(r1)
    fsubs f3, f2, f4
    lfd f2, 0x40(r1)
    fadds f6, f6, f7
    fsubs f2, f2, f4
    fmuls f3, f5, f3
    stfs f6, 0x10(r1)
    fmuls f2, f6, f2
    fadds f1, f1, f3
    stfs f3, 0x8(r1)
    stfs f2, 0x10(r1)
    stfs f1, 0x6c(r25)
    lfs f1, 0x14(r25)
    fadds f0, f1, f0
    stfs f0, 0x70(r25)
    lfs f0, 0x18(r25)
    fadds f0, f0, f2
    stfs f0, 0x74(r25)
    lfs f0, 0x14(r25)
    fdivs f0, f0, f20
    fctiwz f0, f0
    stfd f0, 0x38(r1)
    lwz r0, 0x3c(r1)
    stw r0, 0x68(r25)
lbl_80101908:
    psq_l f31, 0x148(r1), 0, 0
    lfd f31, 0x140(r1)
    psq_l f30, 0x138(r1), 0, 0
    lfd f30, 0x130(r1)
    psq_l f29, 0x128(r1), 0, 0
    lfd f29, 0x120(r1)
    psq_l f28, 0x118(r1), 0, 0
    lfd f28, 0x110(r1)
    psq_l f27, 0x108(r1), 0, 0
    lfd f27, 0x100(r1)
    psq_l f26, 0xf8(r1), 0, 0
    lfd f26, 0xf0(r1)
    psq_l f25, 0xe8(r1), 0, 0
    lfd f25, 0xe0(r1)
    psq_l f24, 0xd8(r1), 0, 0
    lfd f24, 0xd0(r1)
    psq_l f23, 0xc8(r1), 0, 0
    lfd f23, 0xc0(r1)
    psq_l f22, 0xb8(r1), 0, 0
    lfd f22, 0xb0(r1)
    psq_l f21, 0xa8(r1), 0, 0
    lfd f21, 0xa0(r1)
    psq_l f20, 0x98(r1), 0, 0
    lfd f20, 0x90(r1)
    lmw r22, 0x68(r1)
    lwz r0, 0x154(r1)
    mtlr r0
    addi r1, r1, 0x150
    blr
}

asm void fn_8010197C() {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stw r31, 0x3c(r1)
    stw r30, 0x38(r1)
    stw r29, 0x34(r1)
    mr r30, r4
    mr r29, r3
    lwz r0, 0x64(r4)
    cmpwi r0, 0x0
    bge lbl_801019B8
    li r3, 0x1
    b lbl_80101AC4
lbl_801019B8:
    li r3, 0x0
    bl fn_8001D6E8
    lis r4, lbl_802261D8@ha
    mr r31, r3
    addi r4, r4, lbl_802261D8@l
    lfs f0, 0x10(r30)
    lwz r3, 0x221c(r4)
    lwz r3, 0x3c(r3)
    lfs f4, 0x88(r3)
    lfs f3, 0x98(r3)
    fsubs f1, f0, f4
    lfs f2, 0xa8(r3)
    stfs f4, 0x8(r1)
    stfs f1, 0x20(r1)
    lfs f0, 0x14(r30)
    stfs f2, 0x10(r1)
    fsubs f0, f0, f3
    stfs f3, 0xc(r1)
    stfs f0, 0x24(r1)
    lfs f0, 0x18(r30)
    fsubs f2, f0, f2
    stfs f2, 0x28(r1)
    bl MATH_atan2
    subf r3, r31, r3
    lwz r0, 0x64(r30)
    slwi r3, r3, 16
    srawi r4, r3, 16
    srawi r3, r4, 31
    xor r4, r3, r4
    subf r4, r3, r4
    cmpw r4, r0
    bge lbl_80101AC0
    lwz r4, 0x24(r29)
    addi r3, r1, 0x20
    lfs f4, 0x8(r1)
    lfs f0, 0xc(r4)
    lfs f3, 0xc(r1)
    fsubs f0, f0, f4
    lfs f2, 0x10(r1)
    lfs f1, lbl_8027A134(r2)
    stfs f0, 0x20(r1)
    lfs f0, 0x10(r4)
    fsubs f0, f0, f3
    stfs f0, 0x24(r1)
    lfs f0, 0x14(r4)
    fsubs f0, f0, f2
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    lfs f0, 0x10(r30)
    fsubs f0, f0, f4
    stfs f0, 0x14(r1)
    lfs f0, 0x14(r30)
    fsubs f0, f0, f3
    stfs f0, 0x18(r1)
    lfs f0, 0x18(r30)
    fsubs f0, f0, f2
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl PSVECMag
    fmr f31, f1
    addi r3, r1, 0x14
    bl PSVECMag
    fcmpo cr0, f31, f1
    bge lbl_80101AC0
    li r3, 0x0
    b lbl_80101AC4
lbl_80101AC0:
    li r3, 0x1
lbl_80101AC4:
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

asm void call_zz_80014968_2() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl TskFree
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80101B08() {
    nofralloc
    stwu r1, -0x190(r1)
    mflr r0
    stw r0, 0x194(r1)
    stfd f31, 0x180(r1)
    psq_st f31, 0x188(r1), 0, 0
    stfd f30, 0x170(r1)
    psq_st f30, 0x178(r1), 0, 0
    stfd f29, 0x160(r1)
    psq_st f29, 0x168(r1), 0, 0
    stfd f28, 0x150(r1)
    psq_st f28, 0x158(r1), 0, 0
    stfd f27, 0x140(r1)
    psq_st f27, 0x148(r1), 0, 0
    stfd f26, 0x130(r1)
    psq_st f26, 0x138(r1), 0, 0
    stfd f25, 0x120(r1)
    psq_st f25, 0x128(r1), 0, 0
    stw r31, 0x11c(r1)
    stw r30, 0x118(r1)
    stw r29, 0x114(r1)
    lwz r5, 0x28(r3)
    mr r31, r4
    lwz r4, 0x24(r3)
    addi r3, r1, 0x8
    lfs f0, 0xc(r5)
    lfs f1, 0xc(r4)
    fsubs f0, f1, f0
    stfs f0, 0x8(r1)
    lfs f1, 0x10(r4)
    lfs f0, 0x10(r5)
    fsubs f0, f1, f0
    stfs f0, 0xc(r1)
    lfs f1, 0x14(r4)
    lfs f0, 0x14(r5)
    fsubs f0, f1, f0
    stfs f0, 0x10(r1)
    bl fn_80042254
    mr r29, r3
    addi r3, r1, 0x8
    bl fn_800421C4
    mr r30, r3
    addi r3, r1, 0x44
    bl PSMTXIdentity
    neg r3, r30
    lwz r6, lbl_8027703C(r13)
    addi r0, r3, 0x2
    li r4, 0x78
    srawi r5, r0, 2
    addi r3, r1, 0x14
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
    lis r3, 0x1
    lwz r6, lbl_8027703C(r13)
    addi r0, r3, -0x8000
    li r4, 0x79
    subf r5, r29, r0
    addi r3, r1, 0x14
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
    lfs f1, 0x28(r31)
    addi r3, r1, 0xa4
    lfs f2, 0x2c(r31)
    bl fn_800E3D88
    addi r4, r1, 0xa4
    addi r3, r1, 0x44
    mr r5, r4
    bl PSMTXMultVec
    addi r4, r1, 0xb0
    addi r3, r1, 0x44
    mr r5, r4
    bl PSMTXMultVec
    addi r4, r1, 0xbc
    addi r3, r1, 0x44
    mr r5, r4
    bl PSMTXMultVec
    addi r4, r1, 0xc8
    addi r3, r1, 0x44
    mr r5, r4
    bl PSMTXMultVec
    lfs f8, 0x4c(r31)
    li r3, 0x80
    lfs f2, 0xa4(r1)
    li r4, 0x0
    lfs f1, 0xa8(r1)
    li r5, 0x4
    lfs f0, 0xac(r1)
    fmuls f7, f2, f8
    lfs f2, 0xb0(r1)
    fmuls f6, f1, f8
    lfs f1, 0xb4(r1)
    fmuls f5, f0, f8
    lfs f4, 0xb8(r1)
    lfs f0, 0xbc(r1)
    fmuls f25, f2, f8
    lfs f2, 0x34(r31)
    fmuls f26, f1, f8
    fmuls f28, f0, f8
    lfs f1, 0x38(r31)
    lfs f0, 0xc0(r1)
    lfs f3, 0xc4(r1)
    fmuls f27, f4, f8
    fmuls f29, f0, f8
    lfs f0, 0x3c(r31)
    fmuls f30, f3, f8
    lfs f3, 0xc8(r1)
    fadds f11, f2, f7
    lfs f4, 0xcc(r1)
    fmuls f31, f3, f8
    lfs f3, 0xd0(r1)
    fmuls f13, f4, f8
    lfs f4, 0x5c(r31)
    fmuls f12, f3, f8
    stfs f7, 0x74(r1)
    fctiwz f3, f4
    stfs f6, 0x78(r1)
    fadds f10, f1, f6
    fadds f9, f0, f5
    stfs f5, 0x7c(r1)
    fadds f8, f2, f25
    fadds f7, f1, f26
    stfd f3, 0x108(r1)
    fadds f6, f0, f27
    fadds f5, f2, f28
    stfs f25, 0x80(r1)
    fadds f4, f1, f29
    fadds f3, f0, f30
    stfs f26, 0x84(r1)
    fadds f2, f2, f31
    fadds f1, f1, f13
    stfs f27, 0x88(r1)
    fadds f0, f0, f12
    stfs f28, 0x8c(r1)
    lwz r29, 0x10c(r1)
    stfs f29, 0x90(r1)
    stfs f30, 0x94(r1)
    stfs f31, 0x98(r1)
    stfs f13, 0x9c(r1)
    stfs f12, 0xa0(r1)
    stfs f11, 0xd4(r1)
    stfs f10, 0xd8(r1)
    stfs f9, 0xdc(r1)
    stfs f8, 0xe0(r1)
    stfs f7, 0xe4(r1)
    stfs f6, 0xe8(r1)
    stfs f5, 0xec(r1)
    stfs f4, 0xf0(r1)
    stfs f3, 0xf4(r1)
    stfs f2, 0xf8(r1)
    stfs f1, 0xfc(r1)
    stfs f0, 0x100(r1)
    bl GXBegin
    lfs f0, 0xd4(r1)
    lis r7, 0xcc01
    lfs f1, 0xd8(r1)
    li r6, 0xff
    stfs f0, -0x8000(r7)
    li r5, 0x0
    lfs f0, 0xdc(r1)
    li r4, 0x1
    stfs f1, -0x8000(r7)
    li r3, 0x2
    lfs f1, 0xe0(r1)
    li r0, 0x3
    stfs f0, -0x8000(r7)
    lfs f0, 0xe4(r1)
    stb r6, -0x8000(r7)
    lfs f6, 0xe8(r1)
    stb r6, -0x8000(r7)
    lfs f5, 0xec(r1)
    stb r6, -0x8000(r7)
    lfs f4, 0xf0(r1)
    stb r29, -0x8000(r7)
    lfs f3, 0xf4(r1)
    stb r5, -0x8000(r7)
    lfs f2, 0xf8(r1)
    stfs f1, -0x8000(r7)
    lfs f1, 0xfc(r1)
    stfs f0, -0x8000(r7)
    lfs f0, 0x100(r1)
    stfs f6, -0x8000(r7)
    stb r6, -0x8000(r7)
    stb r6, -0x8000(r7)
    stb r6, -0x8000(r7)
    stb r29, -0x8000(r7)
    stb r4, -0x8000(r7)
    stfs f5, -0x8000(r7)
    stfs f4, -0x8000(r7)
    stfs f3, -0x8000(r7)
    stb r6, -0x8000(r7)
    stb r6, -0x8000(r7)
    stb r6, -0x8000(r7)
    stb r29, -0x8000(r7)
    stb r3, -0x8000(r7)
    stfs f2, -0x8000(r7)
    stfs f1, -0x8000(r7)
    stfs f0, -0x8000(r7)
    stb r6, -0x8000(r7)
    stb r6, -0x8000(r7)
    stb r6, -0x8000(r7)
    stb r29, -0x8000(r7)
    stb r0, -0x8000(r7)
    psq_l f31, 0x188(r1), 0, 0
    lfd f31, 0x180(r1)
    psq_l f30, 0x178(r1), 0, 0
    lfd f30, 0x170(r1)
    psq_l f29, 0x168(r1), 0, 0
    lfd f29, 0x160(r1)
    psq_l f28, 0x158(r1), 0, 0
    lfd f28, 0x150(r1)
    psq_l f27, 0x148(r1), 0, 0
    lfd f27, 0x140(r1)
    psq_l f26, 0x138(r1), 0, 0
    lfd f26, 0x130(r1)
    psq_l f25, 0x128(r1), 0, 0
    lfd f25, 0x120(r1)
    lwz r31, 0x11c(r1)
    lwz r30, 0x118(r1)
    lwz r0, 0x194(r1)
    lwz r29, 0x114(r1)
    mtlr r0
    addi r1, r1, 0x190
    blr
}

asm void fn_80101EC8() {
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
    lwz r0, lbl_8027A1B8(r2)
    addi r4, r1, 0xc
    li r3, 0x4
    stw r0, 0xc(r1)
    bl GXSetChanAmbColor
    lwz r0, lbl_8027A1BC(r2)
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
    li r5, 0x1
    li r6, 0x0
    bl GXSetBlendMode
    lwz r3, 0x10(r31)
    li r6, 0x0
    lbz r4, 0x24(r31)
    li r7, 0x0
    lwz r3, 0x4(r3)
    mr r5, r4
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

asm void fn_801020C8() {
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
    bne lbl_801021C4
    lhz r0, 0x4(r31)
    cmplwi r0, 0x1
    blt lbl_801021C4
    cmplwi r0, 0xf8
    blt lbl_8010210C
    b lbl_801021C4
lbl_8010210C:
    lwz r4, 0xc(r31)
    lwz r0, 0x868(r4)
    cmpwi r0, 0x0
    bgt lbl_801021C4
    mr r4, r31
    bl fn_80101EC8
    lis r4, lbl_80202C28@ha
    li r3, 0xd
    addi r4, r4, lbl_80202C28@l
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
    bl fn_80101B08
    li r3, 0x2
    bl GXSetCullMode
    li r3, -0x1
    bl HSD_StateInvalidate
lbl_801021C4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801021DC() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r3
    lbz r3, 0x24(r3)
    addi r0, r3, 0x1
    stb r0, 0x24(r31)
    lbz r0, 0x24(r31)
    cmplwi r0, 0x10
    blt lbl_80102210
    li r0, 0x0
    stb r0, 0x24(r31)
lbl_80102210:
    lbz r0, 0x6(r31)
    cmpwi r0, 0x2
    beq lbl_80102434
    bge lbl_801025C4
    cmpwi r0, 0x0
    bge lbl_8010222C
    b lbl_801025C4
lbl_8010222C:
    lwz r4, 0x30(r31)
    cmplwi r4, 0x0
    beq lbl_8010225C
    lwz r5, 0xc(r31)
    addi r3, r31, 0x34
    addi r6, r31, 0x40
    lwz r5, 0x1b0(r5)
    bl fn_800E3E58
    addi r3, r31, 0x4c
    addi r4, r31, 0x80
    bl fn_800E36AC
    b lbl_801025C4
lbl_8010225C:
    lwz r3, 0x0(r31)
    rlwinm. r0, r3, 0, 29, 29
    bne lbl_80102348
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_801022DC
    bl HSD_Rand
    clrlwi r3, r3, 16
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x8(r1)
    lfd f5, lbl_8027A218(r2)
    stw r3, 0xc(r1)
    lfd f3, lbl_8027A1C8(r2)
    lfd f0, 0x8(r1)
    lfd f2, lbl_8027A1D0(r2)
    fsub f4, f0, f5
    lfd f1, lbl_8027A1C0(r2)
    stw r0, 0x18(r1)
    lfs f0, 0x38(r31)
    fmul f3, f3, f4
    fdiv f2, f3, f2
    fadd f1, f1, f2
    fctiwz f1, f1
    stfd f1, 0x10(r1)
    lwz r0, 0x14(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x1c(r1)
    lfd f1, 0x18(r1)
    fsubs f1, f1, f5
    fadds f0, f0, f1
    stfs f0, 0x38(r31)
    b lbl_80102424
lbl_801022DC:
    bl HSD_Rand
    clrlwi r3, r3, 16
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x18(r1)
    lfd f5, lbl_8027A218(r2)
    stw r3, 0x1c(r1)
    lfd f3, lbl_8027A1E0(r2)
    lfd f0, 0x18(r1)
    lfd f2, lbl_8027A1D0(r2)
    fsub f4, f0, f5
    lfd f1, lbl_8027A1D8(r2)
    stw r0, 0x8(r1)
    lfs f0, 0x38(r31)
    fmul f3, f3, f4
    fdiv f2, f3, f2
    fadd f1, f1, f2
    fctiwz f1, f1
    stfd f1, 0x10(r1)
    lwz r0, 0x14(r1)
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f5
    fadds f0, f0, f1
    stfs f0, 0x38(r31)
    b lbl_80102424
lbl_80102348:
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_801023BC
    bl HSD_Rand
    clrlwi r3, r3, 16
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x18(r1)
    lfd f5, lbl_8027A218(r2)
    stw r3, 0x1c(r1)
    lfd f3, lbl_8027A1C8(r2)
    lfd f0, 0x18(r1)
    lfd f2, lbl_8027A1D0(r2)
    fsub f4, f0, f5
    lfd f1, lbl_8027A1C0(r2)
    stw r0, 0x8(r1)
    lfs f0, 0x38(r31)
    fmul f3, f3, f4
    fdiv f2, f3, f2
    fadd f1, f1, f2
    fctiwz f1, f1
    stfd f1, 0x10(r1)
    lwz r0, 0x14(r1)
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f5
    fadds f0, f0, f1
    stfs f0, 0x38(r31)
    b lbl_80102424
lbl_801023BC:
    bl HSD_Rand
    clrlwi r3, r3, 16
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x18(r1)
    lfd f5, lbl_8027A218(r2)
    stw r3, 0x1c(r1)
    lfd f3, lbl_8027A1F0(r2)
    lfd f0, 0x18(r1)
    lfd f2, lbl_8027A1D0(r2)
    fsub f4, f0, f5
    lfd f1, lbl_8027A1E8(r2)
    stw r0, 0x8(r1)
    lfs f0, 0x38(r31)
    fmul f3, f3, f4
    fdiv f2, f3, f2
    fadd f1, f1, f2
    fctiwz f1, f1
    stfd f1, 0x10(r1)
    lwz r0, 0x14(r1)
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f5
    fadds f0, f0, f1
    stfs f0, 0x38(r31)
lbl_80102424:
    addi r3, r31, 0x4c
    addi r4, r31, 0x80
    bl fn_800E36AC
    b lbl_801025C4
lbl_80102434:
    lwz r4, 0x18(r31)
    cmplwi r4, 0x0
    beq lbl_801024D8
    lfs f0, 0xc(r4)
    addi r3, r31, 0x34
    addi r5, r31, 0x40
    stfs f0, 0x34(r31)
    lfs f0, 0x1c(r4)
    stfs f0, 0x38(r31)
    lfs f0, 0x2c(r4)
    stfs f0, 0x3c(r31)
    lwz r4, 0xc(r31)
    lwz r4, 0x1b0(r4)
    bl fn_800E3ED4
    bl HSD_Rand
    clrlwi r3, r3, 16
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x18(r1)
    lfd f5, lbl_8027A218(r2)
    stw r3, 0x1c(r1)
    lfd f3, lbl_8027A1F8(r2)
    lfd f0, 0x18(r1)
    lfd f2, lbl_8027A1D0(r2)
    fsub f4, f0, f5
    lfd f1, lbl_8027A1E0(r2)
    stw r0, 0x8(r1)
    lfs f0, 0x44(r31)
    fmul f3, f3, f4
    fdiv f2, f3, f2
    fadd f1, f1, f2
    fctiwz f1, f1
    stfd f1, 0x10(r1)
    lwz r0, 0x14(r1)
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f5
    fadds f0, f0, f1
    stfs f0, 0x44(r31)
    b lbl_80102540
lbl_801024D8:
    bl HSD_Rand
    clrlwi r3, r3, 16
    lis r0, 0x4330
    xoris r3, r3, 0x8000
    stw r0, 0x18(r1)
    lfd f5, lbl_8027A218(r2)
    stw r3, 0x1c(r1)
    lfd f3, lbl_8027A200(r2)
    lfd f0, 0x18(r1)
    lfd f2, lbl_8027A1D0(r2)
    fsub f4, f0, f5
    lfd f1, lbl_8027A1F8(r2)
    stw r0, 0x8(r1)
    lfs f0, 0x38(r31)
    fmul f3, f3, f4
    fdiv f2, f3, f2
    fadd f1, f1, f2
    fctiwz f1, f1
    stfd f1, 0x10(r1)
    lwz r0, 0x14(r1)
    xoris r0, r0, 0x8000
    stw r0, 0xc(r1)
    lfd f1, 0x8(r1)
    fsubs f1, f1, f5
    fadds f0, f0, f1
    stfs f0, 0x38(r31)
lbl_80102540:
    addi r3, r31, 0x4c
    addi r4, r31, 0x80
    bl fn_800E36AC
    lha r3, 0x90(r31)
    cmpwi r3, 0x0
    ble lbl_801025C4
    subi r0, r3, 0x1
    sth r0, 0x90(r31)
    lha r0, 0x90(r31)
    cmpwi r0, 0x0
    bne lbl_801025C4
    lfs f0, 0x6c(r31)
    addi r3, r31, 0x70
    lfs f1, 0x5c(r31)
    li r4, 0x2
    fctiwz f0, f0
    lfs f2, lbl_8027A208(r2)
    stfd f0, 0x18(r1)
    lwz r5, 0x1c(r1)
    bl fn_800E3888
    lfs f0, 0x6c(r31)
    addi r3, r31, 0x80
    lfs f1, 0x4c(r31)
    li r4, 0x2
    fctiwz f0, f0
    lfs f2, lbl_8027A208(r2)
    stfd f0, 0x10(r1)
    lwz r5, 0x14(r1)
    bl fn_800E3888
    li r3, 0x0
    li r0, -0x1
    stw r3, 0x30(r31)
    sth r0, 0x90(r31)
lbl_801025C4:
    addi r3, r31, 0x5c
    addi r4, r31, 0x70
    bl fn_800E36AC
    lfs f1, 0x5c(r31)
    lfd f0, lbl_8027A210(r2)
    fcmpo cr0, f1, f0
    mfcr r0
    lwz r31, 0x2c(r1)
    srwi r0, r0, 31
    cntlzw r0, r0
    srwi r3, r0, 5
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80102600() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lfs f2, lbl_8027A208(r2)
    li r4, 0x2
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    lfs f0, 0x6c(r3)
    addi r3, r31, 0x70
    lfs f1, 0x5c(r31)
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r5, 0xc(r1)
    bl fn_800E3888
    lfs f0, 0x6c(r31)
    addi r3, r31, 0x80
    lfs f1, 0x4c(r31)
    li r4, 0x2
    fctiwz f0, f0
    lfs f2, lbl_8027A208(r2)
    stfd f0, 0x10(r1)
    lwz r5, 0x14(r1)
    bl fn_800E3888
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80102670() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    li r4, 0x2
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    lfs f0, 0x60(r3)
    addi r3, r31, 0x70
    stfs f0, 0x5c(r31)
    lfs f0, 0x68(r31)
    lfs f1, 0x60(r31)
    fctiwz f0, f0
    lfs f2, 0x64(r31)
    stfd f0, 0x8(r1)
    lwz r5, 0xc(r1)
    bl fn_800E3888
    lfs f0, 0x50(r31)
    addi r3, r31, 0x80
    li r4, 0x4
    stfs f0, 0x4c(r31)
    lfs f0, 0x58(r31)
    lfs f1, 0x50(r31)
    fctiwz f0, f0
    lfs f2, 0x54(r31)
    stfd f0, 0x10(r1)
    lwz r5, 0x14(r1)
    bl fn_800E3888
    bl HSD_Rand
    rlwinm r0, r3, 4, 12, 27
    srawi r0, r0, 16
    addze r0, r0
    stb r0, 0x24(r31)
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80102704() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    li r31, 0x0
    stw r30, 0x8(r1)
    mr r30, r3
    beq lbl_8010288C
    clrlwi. r0, r4, 31
    beq lbl_80102740
    li r0, 0xf0
    li r3, 0x1
    sth r0, 0x4(r30)
    b lbl_80102A10
lbl_80102740:
    rlwinm. r0, r4, 0, 20, 20
    beq lbl_80102884
    lwz r0, 0x0(r30)
    rlwinm. r0, r0, 0, 22, 22
    bne lbl_80102778
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0x58(r3)
    cmpwi r0, 0x3e9
    bne lbl_80102778
    li r0, 0xf0
    li r3, 0x1
    sth r0, 0x4(r30)
    b lbl_80102A10
lbl_80102778:
    lis r3, lbl_8022342C@ha
    lbz r0, 0x1c(r30)
    addi r4, r3, lbl_8022342C@l
    lwz r3, 0x54(r4)
    cmpw r3, r0
    bne lbl_80102884
    lwz r3, 0x58(r4)
    lhz r0, 0x1e(r30)
    cmpw r3, r0
    bne lbl_80102884
    lwz r5, 0x60(r4)
    cmpwi r5, 0x1
    beq lbl_80102810
    bge lbl_801027BC
    cmpwi r5, 0x0
    bge lbl_801027C8
    b lbl_8010287C
lbl_801027BC:
    cmpwi r5, 0x3
    bge lbl_8010287C
    b lbl_80102858
lbl_801027C8:
    lhz r0, 0x4(r30)
    cmplwi r0, 0xf8
    bne lbl_8010287C
    stb r5, 0x6(r30)
    li r0, 0x1
    mr r3, r30
    sth r0, 0x4(r30)
    lwz r0, 0x860(r4)
    stw r0, 0x30(r30)
    lwz r0, 0x64(r4)
    stw r0, 0x20(r30)
    bl fn_80102670
    lis r3, lbl_8022342C@ha
    addi r0, r30, 0x4c
    addi r3, r3, lbl_8022342C@l
    stw r0, 0x864(r3)
    bl TskReciveMsg
    b lbl_8010287C
lbl_80102810:
    lhz r0, 0x4(r30)
    cmplwi r0, 0x1
    bne lbl_8010287C
    lwz r3, 0x20(r30)
    lwz r0, 0x64(r4)
    cmpw r3, r0
    bne lbl_8010287C
    stb r5, 0x6(r30)
    li r0, 0x0
    mr r3, r30
    lwz r5, 0x0(r30)
    lwz r4, 0x68(r4)
    or r4, r5, r4
    stw r4, 0x0(r30)
    stw r0, 0x30(r30)
    bl fn_80102600
    bl TskReciveMsg
    b lbl_8010287C
lbl_80102858:
    lhz r0, 0x4(r30)
    cmplwi r0, 0xf8
    bne lbl_8010287C
    stb r5, 0x6(r30)
    li r0, 0x1
    mr r3, r30
    sth r0, 0x4(r30)
    bl fn_80102670
    bl TskReciveMsg
lbl_8010287C:
    li r3, 0x0
    b lbl_80102A10
lbl_80102884:
    li r3, 0x0
    b lbl_80102A10
lbl_8010288C:
    lhz r0, 0x4(r30)
    cmpwi r0, 0xf0
    bge lbl_801028A4
    cmpwi r0, 0x0
    beq lbl_8010297C
    b lbl_801028B0
lbl_801028A4:
    cmpwi r0, 0xf2
    bge lbl_801028B0
    b lbl_8010297C
lbl_801028B0:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    beq lbl_801028C8
    li r3, 0x0
    b lbl_80102A10
lbl_801028C8:
    lwz r3, 0xc(r30)
    lwz r0, 0x868(r3)
    cmpwi r0, 0x0
    ble lbl_801028E0
    li r3, 0x0
    b lbl_80102A10
lbl_801028E0:
    lwz r0, 0x86c(r3)
    cmpwi r0, 0x0
    ble lbl_801028F4
    li r3, 0x0
    b lbl_80102A10
lbl_801028F4:
    li r3, 0x0
    bl fn_8004F234
    cmpwi r3, 0x0
    beq lbl_80102950
    lwz r3, 0xc(r30)
    lwz r0, 0x140(r3)
    rlwinm. r0, r0, 0, 7, 7
    beq lbl_8010292C
    lwz r0, 0x12c(r3)
    rlwinm. r0, r0, 0, 5, 5
    bne lbl_801029E0
    lwz r0, 0x14c(r3)
    rlwinm. r0, r0, 0, 8, 8
    bne lbl_801029E0
lbl_8010292C:
    lwz r3, 0x0(r30)
    clrlwi. r0, r3, 31
    bne lbl_80102948
    ori r0, r3, 0x1
    stw r0, 0x0(r30)
    lwz r3, 0x8(r30)
    bl fn_801D87D0
lbl_80102948:
    li r3, 0x0
    b lbl_80102A10
lbl_80102950:
    lwz r3, 0x0(r30)
    clrlwi. r0, r3, 31
    beq lbl_8010297C
    clrrwi r0, r3, 1
    lis r3, fn_801020C8@ha
    stw r0, 0x0(r30)
    addi r4, r3, fn_801020C8@l
    li r5, 0x19
    li r6, 0xff
    lwz r3, 0x8(r30)
    bl fn_801D8520
lbl_8010297C:
    lhz r0, 0x4(r30)
    cmpwi r0, 0xf0
    beq lbl_801029E0
    bge lbl_801029A4
    cmpwi r0, 0x1
    beq lbl_801029C4
    bge lbl_80102A0C
    cmpwi r0, 0x0
    bge lbl_801029BC
    b lbl_80102A0C
lbl_801029A4:
    cmpwi r0, 0xf8
    beq lbl_80102A0C
    bge lbl_80102A0C
    cmpwi r0, 0xf2
    bge lbl_80102A0C
    b lbl_801029F4
lbl_801029BC:
    li r0, 0x1
    sth r0, 0x4(r30)
lbl_801029C4:
    mr r3, r30
    bl fn_801021DC
    cmpwi r3, 0x0
    bne lbl_80102A0C
    li r0, 0xf0
    sth r0, 0x4(r30)
    b lbl_80102A0C
lbl_801029E0:
    lis r3, 0x1
    li r0, 0xf1
    subi r3, r3, 0x1
    sth r3, 0x1e(r30)
    sth r0, 0x4(r30)
lbl_801029F4:
    lwz r3, 0x8(r30)
    bl fn_801D7E68
    lis r3, 0x1
    li r31, 0x1
    subi r0, r3, 0x1
    sth r0, 0x4(r30)
lbl_80102A0C:
    mr r3, r31
lbl_80102A10:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80102A28() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    stfd f31, 0x60(r1)
    psq_st f31, 0x68(r1), 0, 0
    stfd f30, 0x50(r1)
    psq_st f30, 0x58(r1), 0, 0
    stmw r25, 0x34(r1)
    lis r7, lbl_802233A8@ha
    fmr f30, f1
    addi r7, r7, lbl_802233A8@l
    lis r8, lbl_80202BC0@ha
    lwz r0, 0x4(r7)
    mr r26, r3
    mr r27, r4
    rlwinm. r0, r0, 0, 28, 28
    mr r28, r5
    mr r29, r6
    addi r3, r8, lbl_80202BC0@l
    bne lbl_80102A80
    li r3, 0x0
    b lbl_80103064
lbl_80102A80:
    cmplwi r26, 0x0
    bne lbl_80102A90
    li r3, 0x0
    b lbl_80103064
lbl_80102A90:
    lwz r0, 0x1c(r26)
    cmpwi r0, 0x17
    beq lbl_80102B0C
    bge lbl_80102AB8
    cmpwi r0, 0x13
    beq lbl_80102AE4
    bge lbl_80102B34
    cmpwi r0, 0x1
    beq lbl_80102AD0
    b lbl_80102B34
lbl_80102AB8:
    cmpwi r0, 0x25
    beq lbl_80102B20
    bge lbl_80102B34
    cmpwi r0, 0x1e
    beq lbl_80102AF8
    b lbl_80102B34
lbl_80102AD0:
    addi r3, r3, 0x88
    li r4, 0x808
    bl fn_800710B0
    mr r30, r3
    b lbl_80102B3C
lbl_80102AE4:
    addi r3, r3, 0x98
    li r4, 0x808
    bl fn_800710B0
    mr r30, r3
    b lbl_80102B3C
lbl_80102AF8:
    addi r3, r3, 0xa8
    li r4, 0x808
    bl fn_800710B0
    mr r30, r3
    b lbl_80102B3C
lbl_80102B0C:
    addi r3, r3, 0xb8
    li r4, 0x808
    bl fn_800710B0
    mr r30, r3
    b lbl_80102B3C
lbl_80102B20:
    addi r3, r3, 0xc8
    li r4, 0x808
    bl fn_800710B0
    mr r30, r3
    b lbl_80102B3C
lbl_80102B34:
    li r3, 0x0
    b lbl_80103064
lbl_80102B3C:
    cmplwi r30, 0x0
    bne lbl_80102B4C
    li r3, 0x0
    b lbl_80103064
lbl_80102B4C:
    lwz r0, 0x14(r26)
    lis r3, lbl_80243368@ha
    addi r3, r3, lbl_80243368@l
    lis r4, lbl_80243398@ha
    mulli r5, r0, 0x14
    slwi r0, r0, 2
    lwzx r0, r3, r0
    addi r3, r4, lbl_80243398@l
    lis r6, fn_80102704@ha
    add r3, r3, r5
    slwi r0, r0, 2
    addi r4, r6, fn_80102704@l
    lwzx r5, r3, r0
    li r3, 0x10
    bl fn_80014F24
    mr. r31, r3
    bne lbl_80102B98
    li r3, 0x0
    b lbl_80103064
lbl_80102B98:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_801020C8@ha
    li r5, 0x19
    addi r4, r4, fn_801020C8@l
    mr r25, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, call_zz_80014968_2@ha
    mr r3, r25
    addi r5, r4, call_zz_80014968_2@l
    mr r6, r31
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r31
    li r4, 0x0
    li r5, 0xa4
    bl memset
    stw r29, 0x0(r31)
    li r0, 0x1
    lfs f1, lbl_8027A224(r2)
    li r3, 0x2
    sth r0, 0x4(r31)
    li r0, 0x483
    lfd f0, lbl_8027A228(r2)
    fmuls f1, f30, f1
    stb r3, 0x6(r31)
    lfs f2, lbl_8027A220(r2)
    fmul f31, f0, f30
    stw r26, 0xc(r31)
    lwz r3, 0x4(r26)
    addi r3, r3, 0x1
    stb r3, 0x1c(r31)
    sth r0, 0x1e(r31)
    stw r25, 0x8(r31)
    stw r30, 0x10(r31)
    stfs f2, 0x28(r31)
    stfs f2, 0x2c(r31)
    stfs f1, 0x50(r31)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    fsub f1, f30, f31
    lfd f3, lbl_8027A218(r2)
    stw r0, 0x8(r1)
    lfd f0, lbl_8027A1D0(r2)
    lfd f2, 0x8(r1)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f0, f1, f0
    fadd f0, f31, f0
    frsp f0, f0
    stfs f0, 0x54(r31)
    bl HSD_Rand
    clrlwi r3, r3, 16
    lis r0, 0x4330
    mulli r3, r3, 0x5
    stw r0, 0x10(r1)
    lfd f3, lbl_8027A218(r2)
    lfs f1, lbl_8027A230(r2)
    srawi r0, r3, 16
    lfs f0, lbl_8027A234(r2)
    addze r3, r0
    addi r0, r3, 0x14
    xoris r0, r0, 0x8000
    stw r0, 0x14(r1)
    lfd f2, 0x10(r1)
    fsubs f2, f2, f3
    stfs f2, 0x58(r31)
    stfs f1, 0x60(r31)
    stfs f0, 0x64(r31)
    bl HSD_Rand
    clrlwi r3, r3, 16
    lis r0, 0x4330
    mulli r3, r3, 0x5
    stw r0, 0x18(r1)
    lfd f1, lbl_8027A218(r2)
    srawi r0, r3, 16
    addze r3, r0
    addi r0, r3, 0xa
    xoris r0, r0, 0x8000
    stw r0, 0x1c(r1)
    lfd f0, 0x18(r1)
    fsubs f0, f0, f1
    stfs f0, 0x68(r31)
    bl HSD_Rand
    clrlwi r3, r3, 16
    lis r0, 0x4330
    mulli r5, r3, 0x5
    stw r0, 0x20(r1)
    lfd f1, lbl_8027A218(r2)
    li r4, 0xa
    li r3, 0x0
    srawi r0, r5, 16
    addze r5, r0
    addi r5, r5, 0x14
    li r0, -0x1
    xoris r5, r5, 0x8000
    stw r5, 0x24(r1)
    lfd f0, 0x20(r1)
    fsubs f0, f0, f1
    stfs f0, 0x6c(r31)
    sth r4, 0x90(r31)
    stw r3, 0x18(r31)
    stw r3, 0x30(r31)
    stw r0, 0x20(r31)
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_80102D78
    lfs f0, 0x0(r28)
    stfs f0, 0x34(r31)
    lfs f0, 0x4(r28)
    stfs f0, 0x38(r31)
    lfs f0, 0x8(r28)
    stfs f0, 0x3c(r31)
    b lbl_80103058
lbl_80102D78:
    beq lbl_80103058
    bl HSD_Rand
    rlwinm r0, r3, 2, 14, 29
    lwz r3, 0x114(r27)
    srawi r0, r0, 16
    la r5, lbl_8027A400(r2)
    addze r0, r0
    lwz r4, 0x3c(r3)
    slwi r0, r0, 1
    li r6, -0x1
    lhax r5, r5, r0
    bl fn_80114B0C
    stw r3, 0x18(r31)
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_80102F04
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    bne lbl_80102E08
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f3, lbl_8027A218(r2)
    stw r0, 0x20(r1)
    lfd f1, lbl_8027A238(r2)
    lfd f2, 0x20(r1)
    lfd f0, lbl_8027A1D0(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f0, f1, f0
    frsp f0, f0
    fneg f31, f0
    b lbl_80102E3C
lbl_80102E08:
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x1c(r1)
    lfd f3, lbl_8027A218(r2)
    stw r0, 0x18(r1)
    lfd f1, lbl_8027A238(r2)
    lfd f2, 0x18(r1)
    lfd f0, lbl_8027A1D0(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f31, f1, f0
    frsp f31, f31
lbl_80102E3C:
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    bne lbl_80102E8C
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x14(r1)
    lfd f3, lbl_8027A218(r2)
    stw r0, 0x10(r1)
    lfd f1, lbl_8027A238(r2)
    lfd f2, 0x10(r1)
    lfd f0, lbl_8027A1D0(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f0, f1, f0
    frsp f0, f0
    fneg f1, f0
    b lbl_80102EC0
lbl_80102E8C:
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    lfd f3, lbl_8027A218(r2)
    stw r0, 0x8(r1)
    lfd f1, lbl_8027A238(r2)
    lfd f2, 0x8(r1)
    lfd f0, lbl_8027A1D0(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f1, f1, f0
    frsp f1, f1
lbl_80102EC0:
    lwz r0, 0x140(r27)
    rlwinm. r0, r0, 0, 20, 20
    beq lbl_80102EE8
    lfd f0, lbl_8027A240(r2)
    stfs f31, 0x40(r31)
    fmul f0, f0, f30
    frsp f0, f0
    stfs f0, 0x44(r31)
    stfs f1, 0x48(r31)
    b lbl_80103058
lbl_80102EE8:
    lfd f0, lbl_8027A1C0(r2)
    stfs f31, 0x40(r31)
    fmul f0, f0, f30
    frsp f0, f0
    stfs f0, 0x44(r31)
    stfs f1, 0x48(r31)
    b lbl_80103058
lbl_80102F04:
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    bne lbl_80102F54
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x24(r1)
    lfd f3, lbl_8027A218(r2)
    stw r0, 0x20(r1)
    lfd f1, lbl_8027A238(r2)
    lfd f2, 0x20(r1)
    lfd f0, lbl_8027A1D0(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f0, f1, f0
    frsp f0, f0
    fneg f31, f0
    b lbl_80102F88
lbl_80102F54:
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x1c(r1)
    lfd f3, lbl_8027A218(r2)
    stw r0, 0x18(r1)
    lfd f1, lbl_8027A238(r2)
    lfd f2, 0x18(r1)
    lfd f0, lbl_8027A1D0(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f31, f1, f0
    frsp f31, f31
lbl_80102F88:
    bl HSD_Rand
    rlwinm r0, r3, 1, 15, 30
    srawi r0, r0, 16
    addze. r0, r0
    bne lbl_80102FD8
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x14(r1)
    lfd f3, lbl_8027A218(r2)
    stw r0, 0x10(r1)
    lfd f1, lbl_8027A238(r2)
    lfd f2, 0x10(r1)
    lfd f0, lbl_8027A1D0(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f0, f1, f0
    frsp f0, f0
    fneg f1, f0
    b lbl_8010300C
lbl_80102FD8:
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    lfd f3, lbl_8027A218(r2)
    stw r0, 0x8(r1)
    lfd f1, lbl_8027A238(r2)
    lfd f2, 0x8(r1)
    lfd f0, lbl_8027A1D0(r2)
    fsub f2, f2, f3
    fmul f1, f1, f2
    fdiv f1, f1, f0
    frsp f1, f1
lbl_8010300C:
    lwz r0, 0x128(r27)
    rlwinm. r0, r0, 0, 6, 6
    bne lbl_80103024
    lwz r0, 0x12c(r27)
    rlwinm. r0, r0, 0, 13, 13
    beq lbl_80103040
lbl_80103024:
    lfd f0, lbl_8027A240(r2)
    stfs f31, 0x40(r31)
    fmul f0, f0, f30
    frsp f0, f0
    stfs f0, 0x44(r31)
    stfs f1, 0x48(r31)
    b lbl_80103058
lbl_80103040:
    lfd f0, lbl_8027A1C0(r2)
    stfs f31, 0x40(r31)
    fmul f0, f0, f30
    frsp f0, f0
    stfs f0, 0x44(r31)
    stfs f1, 0x48(r31)
lbl_80103058:
    mr r3, r31
    bl fn_80102670
    mr r3, r31
lbl_80103064:
    psq_l f31, 0x68(r1), 0, 0
    lfd f31, 0x60(r1)
    psq_l f30, 0x58(r1), 0, 0
    lfd f30, 0x50(r1)
    lmw r25, 0x34(r1)
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void fn_80103088() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r5, lbl_802233A8@ha
    lis r6, lbl_80202BC0@ha
    stw r0, 0x24(r1)
    addi r5, r5, lbl_802233A8@l
    stmw r27, 0xc(r1)
    mr r28, r3
    mr r29, r4
    addi r3, r6, lbl_80202BC0@l
    lwz r0, 0x4(r5)
    rlwinm. r0, r0, 0, 28, 28
    bne lbl_801030C4
    li r3, 0x0
    b lbl_80103348
lbl_801030C4:
    cmplwi r28, 0x0
    bne lbl_801030D4
    li r3, 0x0
    b lbl_80103348
lbl_801030D4:
    lwz r0, 0x1c(r28)
    cmpwi r0, 0x17
    beq lbl_80103150
    bge lbl_801030FC
    cmpwi r0, 0x13
    beq lbl_80103128
    bge lbl_80103178
    cmpwi r0, 0x1
    beq lbl_80103114
    b lbl_80103178
lbl_801030FC:
    cmpwi r0, 0x25
    beq lbl_80103164
    bge lbl_80103178
    cmpwi r0, 0x1e
    beq lbl_8010313C
    b lbl_80103178
lbl_80103114:
    addi r3, r3, 0x88
    li r4, 0x808
    bl fn_800710B0
    mr r30, r3
    b lbl_80103180
lbl_80103128:
    addi r3, r3, 0x98
    li r4, 0x808
    bl fn_800710B0
    mr r30, r3
    b lbl_80103180
lbl_8010313C:
    addi r3, r3, 0xa8
    li r4, 0x808
    bl fn_800710B0
    mr r30, r3
    b lbl_80103180
lbl_80103150:
    addi r3, r3, 0xb8
    li r4, 0x808
    bl fn_800710B0
    mr r30, r3
    b lbl_80103180
lbl_80103164:
    addi r3, r3, 0xc8
    li r4, 0x808
    bl fn_800710B0
    mr r30, r3
    b lbl_80103180
lbl_80103178:
    li r3, 0x0
    b lbl_80103348
lbl_80103180:
    cmplwi r30, 0x0
    bne lbl_80103190
    li r3, 0x0
    b lbl_80103348
lbl_80103190:
    lwz r0, 0x14(r28)
    lis r3, lbl_80243368@ha
    addi r3, r3, lbl_80243368@l
    lis r4, lbl_80243398@ha
    mulli r5, r0, 0x14
    slwi r0, r0, 2
    lwzx r0, r3, r0
    addi r3, r4, lbl_80243398@l
    lis r6, fn_80102704@ha
    add r3, r3, r5
    slwi r0, r0, 2
    addi r4, r6, fn_80102704@l
    lwzx r5, r3, r0
    li r3, 0x10
    bl fn_80014F24
    mr. r31, r3
    bne lbl_801031DC
    li r3, 0x0
    b lbl_80103348
lbl_801031DC:
    lis r3, 0x1
    li r4, 0x1e
    addi r3, r3, -0x8000
    li r5, 0x0
    bl fn_801D7D88
    lis r4, fn_801020C8@ha
    li r5, 0x19
    addi r4, r4, fn_801020C8@l
    mr r27, r3
    li r6, 0xff
    bl fn_801D8520
    lis r4, call_zz_80014968_2@ha
    mr r3, r27
    addi r5, r4, call_zz_80014968_2@l
    mr r6, r31
    li r4, 0x70
    bl fn_801D8F38
    mr r3, r31
    li r4, 0x0
    li r5, 0xa4
    bl memset
    lwz r0, 0x0(r29)
    li r4, 0x1
    li r6, 0x0
    li r5, 0x483
    stw r0, 0x0(r31)
    li r0, 0xa
    lfd f3, lbl_8027A248(r2)
    lis r3, lbl_8022342C@ha
    sth r4, 0x4(r31)
    addi r4, r3, lbl_8022342C@l
    lfd f1, lbl_8027A1F8(r2)
    mr r3, r31
    stb r6, 0x6(r31)
    stw r28, 0xc(r31)
    lwz r6, 0x4(r28)
    addi r6, r6, 0x1
    stb r6, 0x1c(r31)
    sth r5, 0x1e(r31)
    stw r27, 0x8(r31)
    stw r30, 0x10(r31)
    lfs f0, 0x8(r29)
    fmul f0, f3, f0
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0x28(r31)
    lfs f0, 0xc(r29)
    fmul f0, f3, f0
    fmul f0, f0, f1
    frsp f0, f0
    stfs f0, 0x2c(r31)
    lfs f0, 0x10(r29)
    stfs f0, 0x50(r31)
    lfs f0, 0x14(r29)
    stfs f0, 0x54(r31)
    lfs f0, 0x18(r29)
    stfs f0, 0x58(r31)
    lfs f0, 0x1c(r29)
    stfs f0, 0x60(r31)
    lfs f0, 0x20(r29)
    stfs f0, 0x64(r31)
    lfs f0, 0x24(r29)
    stfs f0, 0x68(r31)
    lfs f0, 0x28(r29)
    stfs f0, 0x6c(r31)
    lfs f0, 0x2c(r29)
    lfs f1, 0x30(r29)
    fmul f0, f3, f0
    lfs f2, 0x34(r29)
    fmul f1, f3, f1
    fmul f2, f3, f2
    frsp f0, f0
    frsp f1, f1
    frsp f2, f2
    stfs f0, 0x40(r31)
    stfs f1, 0x44(r31)
    stfs f2, 0x48(r31)
    sth r0, 0x90(r31)
    lwz r0, 0x860(r4)
    stw r0, 0x30(r31)
    lwz r0, 0x64(r4)
    stw r0, 0x20(r31)
    bl fn_80102670
    lis r3, lbl_8022342C@ha
    addi r4, r31, 0x4c
    addi r5, r3, lbl_8022342C@l
    addi r0, r31, 0x40
    stw r31, 0x864(r5)
    mr r3, r31
    stw r4, 0x864(r5)
    stw r0, 0x868(r5)
lbl_80103348:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_8010335C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r8, lbl_8022342C@ha
    stw r0, 0x14(r1)
    addi r8, r8, lbl_8022342C@l
    li r0, 0x483
    stw r4, 0x60(r8)
    li r4, 0x800
    stw r5, 0x64(r8)
    li r5, 0x1
    stw r7, 0x68(r8)
    stw r6, 0x860(r8)
    lwz r6, 0x4(r3)
    li r3, 0x10
    addi r6, r6, 0x1
    stw r0, 0x58(r8)
    stw r6, 0x54(r8)
    bl TskSendMsgTOT
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_801033B4() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_80243488@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r4, lbl_80243488@l
    stw r30, 0x18(r1)
    li r30, 0xc
    stw r29, 0x14(r1)
    li r29, 0x3
    stw r28, 0x10(r1)
    mr r28, r3
lbl_801033E4:
    lwz r0, 0x14(r28)
    mulli r4, r0, 0x14
    add r3, r31, r4
    lwzx r0, r3, r30
    cmpwi r0, 0x1
    bne lbl_80103458
    lis r3, lbl_80243398@ha
    lis r5, lbl_80222BA8@ha
    addi r0, r3, lbl_80243398@l
    add r4, r0, r4
    addi r3, r5, lbl_80222BA8@l
    lwzx r4, r4, r30
    bl SLIB_M_Free__FUlPv
    lwz r0, 0x14(r28)
    lis r5, lbl_80243398@ha
    lwz r3, lbl_802773A0(r13)
    lis r4, lbl_80243488@ha
    mulli r6, r0, 0x14
    addi r0, r5, lbl_80243398@l
    li r7, 0x0
    addi r4, r4, lbl_80243488@l
    add r5, r0, r6
    subi r0, r3, 0x1
    stwx r7, r5, r30
    lwz r3, 0x14(r28)
    mulli r3, r3, 0x14
    stw r0, lbl_802773A0(r13)
    add r3, r4, r3
    stwx r7, r3, r30
lbl_80103458:
    subic. r29, r29, 0x1
    subi r30, r30, 0x4
    bge lbl_801033E4
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80103484() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, lbl_80213448@ha
    lis r5, lbl_80243368@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r5, lbl_80243368@l
    stw r30, 0x18(r1)
    addi r30, r4, lbl_80213448@l
    stw r29, 0x14(r1)
    li r29, 0x0
    stw r28, 0x10(r1)
    mr r28, r3
lbl_801034B8:
    lwz r3, 0x1c(r28)
    lwz r0, 0x0(r30)
    cmpw r3, r0
    bne lbl_80103520
    li r3, 0x3c
    li r4, 0xa4
    bl fn_80014FBC
    lwz r0, 0x14(r28)
    addi r8, r31, 0x30
    lwz r10, lbl_802773A0(r13)
    addi r5, r31, 0x120
    mulli r0, r0, 0x14
    li r6, 0x1
    slwi r9, r10, 2
    addi r4, r31, 0x0
    add r7, r0, r9
    addi r0, r10, 0x1
    stwx r3, r8, r7
    lwz r3, 0x14(r28)
    mulli r3, r3, 0x14
    add r3, r3, r9
    stwx r6, r5, r3
    lwz r3, 0x14(r28)
    slwi r3, r3, 2
    stw r0, lbl_802773A0(r13)
    stwx r10, r4, r3
lbl_80103520:
    addi r29, r29, 0x1
    addi r30, r30, 0x4
    cmpwi r29, 0x5
    blt lbl_801034B8
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

#else
/* RKO (10/10/26 13:28) — T5.59: C del port de code_800f7a88.c, escrito desde el asm (sustituye al de T5.58).
 * VM de los scripts de efectos: la tarea T (EFT_SEQ_Exec) de EFT_SeqTskSetMem/EFT_SeqTskSet, su paso de interpoladores
 * (fn_800F7F78), la restauración de los huecos de las copias del modelo (fn_800F862C) y el liberador (fn_800F857C);
 * además call_zz_80014968_2, liberador de los GObj de fn_80102A28 y fn_80103088 (envoltorio de TskFree).
 *  - T (0x70 B): +0x0 flags, +0x4 estado (0 → 1 en marcha; 0xF0 fin restaurando los modelos; 0xF1 fin sin restaurar),
 *    +0x8 personaje, +0xC id de mensaje, +0x10 + 4·i bloque de registros i (0x80 B: +0x5C pc de reanudación, +0x60 pc,
 *    +0x64 T, +0x70 espera, +0x74 pc de cada frame, +0x78 mensaje esperado, +0x7C pc de fin), +0x30 nº de bloques,
 *    +0x34 + 4·i pila i (0x10 B: +0x0 flags de copia, +0x4 copia del modelo, +0x8 modelo), +0x54 nº de pilas,
 *    +0x58 centinela de la lista de interpoladores {dueño 1, anterior, siguiente} y +0x64 otro.
 *  - Paso de la VM: manejador de la tabla lbl_80212C40 por el byte alto de la palabra en pc, (T, bloque, pc) → pc
 *    siguiente, o NULL = esperar (el pc no cambia). Los manejadores no son de esta TU: EFT_Cmd* (eft_scmd.c, sin fuente)
 *    y fn_800F3480… fn_800E9594 (code_800e657c.c); mientras sean stubs, cada script espera en su primer opcode y la
 *    tarea solo acaba por mensaje (1, o 0x800 con el id 0x3E9) o cuando fn_800E4230(personaje) da ≠ 0.
 *  - EFT_SeqTskSetMem (T5.58, validada entonces y revalidada aquí) entra ahora junto con EFT_SEQ_Exec: con
 *    EFT_SEQ_Exec en stub, sus tareas no acababan nunca y fn_800E5BC4 liberaba los pools con ellas aún enlazadas. */
#include "game/game.h"
#include "game/gobj.h"
#include "game/slib.h"
#include "game/tsk.h"
#include "guest/ppcfp.h"
#include "sysdolphin/initialize.h" /* GXColor (T5.62) */
#include <math.h>
#include <string.h>

extern gu32 lbl_80277380;    /* pool de interpoladores (0xC8 × 0x48 B; fn_800E5D74) */
extern gu32 lbl_80277384;    /* pool de pilas (0xA0 × 0x10 B) */
extern gu32 lbl_80277388;    /* pool de bloques de registros (0xC8 × 0x80 B) */
extern gu32 lbl_8027738C;    /* pool de tareas de secuencia de efectos (0x46 × 0x70 B) */
extern gu32 lbl_8027703C;    /* tabla de senos (f32, 0x4000 por vuelta; coseno = +0x1000 entradas) */
extern gu32 lbl_802773E8;    /* bit 0: con el flag 0x200 de T, el efecto se oculta (.sbss) */
extern gu32 lbl_80212C40[];  /* .data: manejadores de la VM de efectos por byte alto del opcode (19 entradas) */
extern u8 lbl_80212C00[];    /* .data: 0x40 B con que EFT_SeqTskSet inicia cada hueco de la copia (escala 1) */
extern const gf32 lbl_8027A044; /* 0.0 */

void* fn_80014F24(int prio, void* fn, void* pool);
void* fn_8006BE8C(void* model, s32 i);
void fn_801D87D0(HSD_GObj* gobj);
s32 fn_8004F3F0(u8* c);
s32 fn_8004F234(s32 x);
s32 fn_8004F2D8(s32 x);
void PSMTXIdentity(f32* m);
/* code_800d9434.c, sin C del port */
s32 fn_800E4230(void* c);
s32 fn_800E42F0(void* c);
/* hueco sin TU entre code_80114b74.c y code_80148418.c, sin C del port */
void fn_8011B624(void* c, s32 x);

/* funciones de la TU */
s32 EFT_SEQ_Exec(void* data, int msg);
void fn_800F7F78(void* list);
void fn_800F857C(void* data);
void fn_800F862C(void* data);
s32 fn_800F87B8(void* eft, void* model, u32 i);
s32 EFT_MdlSetSeqTsk(void* eft, void* model, u32 i);
void* EFT_SeqTskSetMem(void* data, s32 n1, s32 n2, s32 prio);
void* EFT_SeqTskSet(void* model, void* data, s32 n1, s32 n2, s32 prio);
void call_zz_80014968_2(void* data);

/* manejadores de la tabla lbl_80212C40 por byte alto del opcode (0x00-0x09 en eft_scmd.c, sin fuente; 0x0A-0x11 en
 * code_800e657c.c; 0x12 = NULL): aquí solo fijan la firma de EftCmd (T, bloque, pc) → pc; evm_cmd los llama por su
 * dirección de consola. Sin C del port todavía: el stub UNIMPL devuelve 0 (esperar). */
u32* EFT_CmdSEQ0__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi(void* t, void* reg, u32* pc); /* 0x00 */
u32* EFT_CmdSEQ1__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi(void* t, void* reg, u32* pc); /* 0x01 */
u32* EFT_CmdTSK__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi(void* t, void* reg, u32* pc);  /* 0x02 */
u32* EFT_CmdI__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi(void* t, void* reg, u32* pc);    /* 0x03 */
u32* EFT_CmdIS__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi(void* t, void* reg, u32* pc);   /* 0x04 */
u32* EFT_CmdIC__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi(void* t, void* reg, u32* pc);   /* 0x05 */
u32* EFT_CmdF__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi(void* t, void* reg, u32* pc);    /* 0x06 */
u32* EFT_CmdP__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi(void* t, void* reg, u32* pc);    /* 0x07 */
u32* EFT_CmdV__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi(void* t, void* reg, u32* pc);    /* 0x08 */
u32* EFT_CmdM__FP9_EFTSEQ_TP14_tag_EFT_REG_TPUi(void* t, void* reg, u32* pc);    /* 0x09 */
u32* fn_800F3480(void* t, void* reg, u32* pc);                                   /* 0x0A */
u32* fn_800EF210(void* t, void* reg, u32* pc);                                   /* 0x0B */
u32* fn_800EED54(void* t, void* reg, u32* pc);                                   /* 0x0C */
u32* fn_800EC934(void* t, void* reg, u32* pc);                                   /* 0x0D */
u32* fn_800EC63C(void* t, void* reg, u32* pc);                                   /* 0x0E */
u32* return_param_3(void* t, void* reg, u32* pc); /* 0x0F: devuelve el mismo pc (bucle sin fin si un script lo usa) */
u32* fn_800EA538(void* t, void* reg, u32* pc);                                   /* 0x10 */
u32* fn_800E9594(void* t, void* reg, u32* pc);                                   /* 0x11 */

#define W32(p, o)  (((gu32*)((u8*)(p) + (o)))->v)
#define S32(p, o)  (((gs32*)((u8*)(p) + (o)))->v)
#define S16(p, o)  (((gs16*)((u8*)(p) + (o)))->v)
#define F32(p, o)  (((gf32*)((u8*)(p) + (o)))->v)
#define B8(p, o)   (*((u8*)(p) + (o)))
#define PTR(p, o)  DP(u8, W32(p, o))

/* manejador de un opcode de la VM de efectos: (T, bloque de registros, pc) → pc siguiente o NULL (esperar) */
typedef u32* (*EftCmd)(void* t, void* reg, u32* pc);

/* un paso de la VM: el manejador del byte alto de la palabra en pc (rlwinm 10,22,29 + lwzx de lbl_80212C40) */
static u32* evm_cmd(void* t, void* reg, u32* pc) {
    return GFNCALL(EftCmd, lbl_80212C40[((gu32*)pc)->v >> 24].v)(t, reg, pc);
}

/* fadds/fsubs con el NaN de frA (GCC puede conmutar los operandos de addss) */
static inline f32 evm_fadds(f32 a, f32 b) { return isnan(a) ? a + a : a + b; }
static inline f32 evm_fsubs(f32 a, f32 b) { return isnan(a) ? a + a : a - b; }

/* sacar un bloque de la lista libre de un pool de nodos (cabeza en +0, siguiente en +0 del bloque): el dato empieza en
 * +4; 0 si está vacía */
static u32 eft_pool_get(u32 pool) {
    u8* h = DP(u8, pool);
    u32 b = W32(h, 0x0);

    if (b == 0) return 0;
    W32(h, 0x0) = W32(DP(u8, b), 0x0);
    return b + 4;
}

/* devolver el dato d (bloque = d - 4) a la cabeza de la lista libre del pool */
static void eft_pool_put(u32 pool, u32 d) {
    u8* h = DP(u8, pool);

    W32(DP(u8, d - 4), 0x0) = W32(h, 0x0);
    W32(h, 0x0) = d - 4;
}

/* fin de un interpolador d: quita su enlace (d+4: anterior +8, siguiente +0xC) y devuelve su bloque al pool */
static void evm_ip_end(u8* d) {
    u32 pv = W32(d, 0x8);
    u32 nx = W32(d, 0xC);

    W32(DP(u8, pv), 0x8) = nx;
    W32(DP(u8, nx), 0x4) = pv;
    eft_pool_put(lbl_80277380.v, GADDR(d));
}

/* devolver una copia del modelo: deja de estar reservada (0x20000) y vuelve a ocultarse (bit 0), relee +0x0 */
static void evm_mdl_release(u8* m) {
    W32(m, 0x0) = W32(m, 0x0) & ~0x20000u;
    W32(m, 0x0) = W32(m, 0x0) | 1;
}

/* Tarea de la secuencia de efectos (prioridad y pool de EFT_SeqTskSet*). Con mensaje: 1 → estado 0xF1 y 1; 0x800 →
 * con el id 0x3E9 en GameState+0x58 y sin el flag 2, estado 0xF0 y 1; si no, si el mensaje va a este id (GameState+0x54
 * = T+0xC), los bloques que esperaban ese mensaje (+0x78) se reanudan en +0x5C (y se da por recibido); devuelve 0.
 * Sin mensaje, por frame: interpoladores (salvo en pausa), y por bloque el script de +0x60 (con los avisos del
 * personaje: flags 0x10 = oculto, 0x20 = modo especial, 0x40 = con +0x86C/+0x874; espera en +0x70) y el de +0x74
 * siempre; después, la visibilidad de las copias del modelo y, si el estado ya no es 1, el fin: restaura los huecos
 * (fn_800F862C, salvo con el flag 1), corre los scripts de fin (+0x7C) y libera la tarea (fn_800F857C). */
s32 EFT_SEQ_Exec(void* data, int msg) {
    u8* t = (u8*)data;
    u8* reg;
    u32* pc;
    u32 cw, f;
    s32 i, w;

    if (msg != 0) {
        if (msg & 1) {
            W32(t, 0x4) = 0xF1;
            return 1;
        }
        if (msg & 0x800) {
            if (S32(&lbl_8022342C, 0x58) == 0x3E9 && !(W32(t, 0x0) & 2)) {
                W32(t, 0x4) = 0xF0;
                return 1;
            }
            if (S32(&lbl_8022342C, 0x54) == S32(t, 0xC)) {
                for (i = 0; i < S32(t, 0x30); i++) {
                    reg = PTR(t, 0x10 + i * 4);
                    if (S32(&lbl_8022342C, 0x58) == S32(reg, 0x78)) {
                        W32(reg, 0x60) = W32(reg, 0x5C);
                        W32(reg, 0x78) = 0;
                        W32(reg, 0x70) = 0;
                        TskReciveMsg();
                    }
                }
            }
        }
        return 0;
    }
    switch (S32(t, 0x4)) {
    case 0:
        W32(t, 0x4) = 1;
        /* sigue */
    case 1:
        break;
    case 0xF0:
        goto end_f0;
    case 0xF1:
        goto end_f1;
    default:
        return 0;
    }

    if (lbl_80222FB0.value == 0) fn_800F7F78(t + 0x58);
    for (i = 0; i < S32(t, 0x30); i++) {
        s16 pause = lbl_80222FB0.value;

        reg = PTR(t, 0x10 + i * 4);
        cw = W32(t, 0x8); /* personaje (el asm lo relee en cada vuelta y solo lo comprueba en la rama del flag 4) */
        if (pause != 0) goto frame;
        f = W32(t, 0x0);
        if ((f & 4) && cw != 0 && (W32(DP(u8, cw), 0x0) & 1)) {
            W32(t, 0x0) = f & ~0x30u;
            f = W32(t, 0x0);
            if ((f & 0x80) && (W32(PTR(DP(u8, lbl_802261D8.sceneWork), 0x3C), 0x0) & 8)) {
                W32(t, 0x0) = f | 0x10;
                goto frame;
            }
            if ((f & 0x200) && (lbl_802773E8.v & 1)) {
                W32(t, 0x0) = W32(t, 0x0) | 0x10;
                goto frame;
            }
            if (fn_8004F3F0(DP(u8, cw)) != 0) {
                W32(t, 0x0) = W32(t, 0x0) | 0x20;
                goto frame;
            }
            if (fn_8004F234(0) != 0) {
                if (fn_800E42F0(DP(void, cw)) != 0) {
                    W32(t, 0x0) = W32(t, 0x0) | 0x10;
                    goto frame;
                }
                if (!(W32(t, 0x0) & 0x800) && fn_800E4230(DP(void, cw)) != 0) {
                    if (S32(DP(u8, cw), 0x1C) == 0x12) fn_8011B624(DP(void, cw), 1);
                    goto end_f0;
                }
                f = W32(t, 0x0);
                if (f & 0x100) {
                    W32(t, 0x0) = f | 0x10;
                    goto frame;
                }
            }
        }
        f = W32(t, 0x0);
        if (f & 8) {
            W32(t, 0x0) = f & ~0x40u;
            if (S32(DP(u8, cw), 0x86C) > 0 || S32(DP(u8, cw), 0x874) > 0) {
                W32(t, 0x0) = W32(t, 0x0) | 0x40;
                goto frame;
            }
        }
        w = S32(reg, 0x70);
        if (w != 0) {
            if (w < 0) goto frame;
            S32(reg, 0x70) = w - 1;
            if (S32(reg, 0x70) != 0) goto frame;
        }
        pc = DP(u32, W32(reg, 0x60));
        if (pc != NULL) {
            for (;;) {
                pc = evm_cmd(t, reg, pc);
                if (pc == NULL) break;
                W32(reg, 0x60) = GADDR(pc);
            }
        }
    frame:
        pc = DP(u32, W32(reg, 0x74));
        if (pc != NULL) {
            do {
                pc = evm_cmd(t, reg, pc);
            } while (pc != NULL);
        }
    }
    if (W32(t, 0x0) & 0x10) {
        for (i = 0; i < S32(t, 0x54); i++) {
            u8* m = PTR(PTR(t, 0x34 + i * 4), 0x4);

            W32(m, 0x0) = W32(m, 0x0) | 1;
        }
    } else {
        if (fn_8004F2D8(0) != 0) {
            W32(t, 0x0) = W32(t, 0x0) | 0x1000;
        } else {
            W32(t, 0x0) = W32(t, 0x0) & ~0x1000u;
        }
        for (i = 0; i < S32(t, 0x54); i++) {
            u8* m = PTR(PTR(t, 0x34 + i * 4), 0x4);

            W32(m, 0x0) = W32(m, 0x0) & ~1u;
            if (W32(PTR(t, 0x34 + i * 4), 0x0) & 4) {
                W32(m, 0x0) = W32(m, 0x0) | 1;
            } else {
                f = W32(t, 0x0);
                if (f & 0x1000) {
                    W32(m, 0x0) = W32(m, 0x0) | 0x80;
                } else if (f & 0x400) {
                    W32(m, 0x0) = W32(m, 0x0) & ~0x80u;
                }
            }
        }
    }
    if (S32(t, 0x4) == 1) return 0;
end_f0:
    if (!(W32(t, 0x0) & 1)) fn_800F862C(t);
end_f1:
    for (i = 0; i < S32(t, 0x30); i++) {
        reg = PTR(t, 0x10 + i * 4);
        pc = DP(u32, W32(reg, 0x7C));
        if (pc != NULL) {
            do {
                pc = evm_cmd(t, reg, pc);
            } while (pc != NULL);
        }
    }
    fn_800F857C(t);
    return 0;
}

/* Interpoladores de la lista de T+0x58 (nodos de 0x48 B del pool lbl_80277380; enlace en d+4, tipo s16 en d+0): suman
 * por frame un paso a un destino y, al agotar su cuenta, se quitan de la lista y vuelven al pool. Tipos: 0 vector
 * (destino +0x1C, cuenta +0x20); 1 entero y 2 float (destino +0x14, cuenta +0x18); 3 entero y 4 float con aceleración
 * (+0x18, +0x1C); 5 vector con aceleración (+0x28, +0x2C); 6 color RGBA (4 floats truncados a bytes en +0x30, cuenta
 * +0x34); 7 círculo en xz de una matriz (ángulo +0x20 con velocidad +0x24 y aceleración +0x28, radio +0x1C, centro
 * +0x10/+0x18; matriz +0x2C, cuenta +0x30); 8 traslación de una matriz con aceleración (+0x28, +0x2C); 9 traslación con
 * gravedad (+0x20) que rebota en el suelo (+0x18 + +0x1C, rebote −+0x24) y corre el script de +0x14 (bloque +0x10) en
 * cada rebote (+0x40, +0x44). Tipos fuera de 0-9 (lha + cmplwi): nada. */
void fn_800F7F78(void* list) {
    u8* n = PTR(list, 0x8);
    u32 o;

    while ((o = W32(n, 0x0)) != 1) {
        u8* d = DP(u8, o);
        u8* p;
        u8* tab;
        u8* reg;
        u32 a, cnt;
        u32* pc;
        f32 y, v, g, z;

        switch (S16(d, 0x0)) {
        case 0:
            p = PTR(d, 0x1C);
            F32(p, 0x0) = evm_fadds(F32(p, 0x0), F32(d, 0x10));
            F32(p, 0x4) = evm_fadds(F32(p, 0x4), F32(d, 0x14));
            F32(p, 0x8) = evm_fadds(F32(p, 0x8), F32(d, 0x18));
            cnt = W32(d, 0x20) - 1;
            W32(d, 0x20) = cnt;
            if (cnt == 0) evm_ip_end(d);
            break;
        case 1:
            p = PTR(d, 0x14);
            W32(p, 0x0) = W32(p, 0x0) + W32(d, 0x10);
            cnt = W32(d, 0x18) - 1;
            W32(d, 0x18) = cnt;
            if (cnt == 0) evm_ip_end(d);
            break;
        case 2:
            p = PTR(d, 0x14);
            F32(p, 0x0) = evm_fadds(F32(p, 0x0), F32(d, 0x10));
            cnt = W32(d, 0x18) - 1;
            W32(d, 0x18) = cnt;
            if (cnt == 0) evm_ip_end(d);
            break;
        case 3:
            p = PTR(d, 0x18);
            W32(p, 0x0) = W32(p, 0x0) + W32(d, 0x10);
            W32(d, 0x10) = W32(d, 0x10) + W32(d, 0x14);
            cnt = W32(d, 0x1C) - 1;
            W32(d, 0x1C) = cnt;
            if (cnt == 0) evm_ip_end(d);
            break;
        case 4:
            p = PTR(d, 0x18);
            F32(p, 0x0) = evm_fadds(F32(p, 0x0), F32(d, 0x10));
            F32(d, 0x10) = evm_fadds(F32(d, 0x10), F32(d, 0x14));
            cnt = W32(d, 0x1C) - 1;
            W32(d, 0x1C) = cnt;
            if (cnt == 0) evm_ip_end(d);
            break;
        case 5:
            p = PTR(d, 0x28);
            F32(p, 0x0) = evm_fadds(F32(p, 0x0), F32(d, 0x10));
            F32(p, 0x4) = evm_fadds(F32(p, 0x4), F32(d, 0x14));
            F32(p, 0x8) = evm_fadds(F32(p, 0x8), F32(d, 0x18));
            F32(d, 0x10) = evm_fadds(F32(d, 0x10), F32(d, 0x1C));
            F32(d, 0x14) = evm_fadds(F32(d, 0x14), F32(d, 0x20));
            F32(d, 0x18) = evm_fadds(F32(d, 0x18), F32(d, 0x24));
            cnt = W32(d, 0x2C) - 1;
            W32(d, 0x2C) = cnt;
            if (cnt == 0) evm_ip_end(d);
            break;
        case 6:
            F32(d, 0x10) = evm_fadds(F32(d, 0x10), F32(d, 0x20));
            F32(d, 0x14) = evm_fadds(F32(d, 0x14), F32(d, 0x24));
            F32(d, 0x18) = evm_fadds(F32(d, 0x18), F32(d, 0x28));
            F32(d, 0x1C) = evm_fadds(F32(d, 0x1C), F32(d, 0x2C));
            p = PTR(d, 0x30);
            B8(p, 0x0) = (u8)PPC_FCTIWZ(F32(d, 0x10));
            B8(p, 0x1) = (u8)PPC_FCTIWZ(F32(d, 0x14));
            B8(p, 0x2) = (u8)PPC_FCTIWZ(F32(d, 0x18));
            B8(p, 0x3) = (u8)PPC_FCTIWZ(F32(d, 0x1C));
            cnt = W32(d, 0x34) - 1;
            W32(d, 0x34) = cnt;
            if (cnt == 0) evm_ip_end(d);
            break;
        case 7:
            W32(d, 0x20) = W32(d, 0x20) + W32(d, 0x24);
            W32(d, 0x24) = W32(d, 0x24) + W32(d, 0x28);
            /* coseno: ((a + 2) >> 2 [srawi] + 0x1000) · 4 & 0xFFFC; seno: (a + 2) & 0xFFFC */
            a = W32(d, 0x20);
            tab = DP(u8, lbl_8027703C.v);
            F32(PTR(d, 0x2C), 0xC) = PPC_FMADDS(F32(d, 0x1C),
                                                F32(tab, (((u32)((s32)(a + 2) >> 2) + 0x1000) << 2) & 0xFFFC),
                                                F32(d, 0x10));
            a = W32(d, 0x20);
            tab = DP(u8, lbl_8027703C.v);
            F32(PTR(d, 0x2C), 0x2C) = PPC_FMADDS(F32(d, 0x1C), F32(tab, (a + 2) & 0xFFFC), F32(d, 0x18));
            cnt = W32(d, 0x30) - 1;
            W32(d, 0x30) = cnt;
            if (cnt == 0) evm_ip_end(d);
            break;
        case 8:
            p = PTR(d, 0x28);
            F32(p, 0xC) = evm_fadds(F32(p, 0xC), F32(d, 0x10));
            F32(p, 0x1C) = evm_fadds(F32(p, 0x1C), F32(d, 0x14));
            F32(p, 0x2C) = evm_fadds(F32(p, 0x2C), F32(d, 0x18));
            F32(d, 0x10) = evm_fadds(F32(d, 0x10), F32(d, 0x1C));
            F32(d, 0x14) = evm_fadds(F32(d, 0x14), F32(d, 0x20));
            F32(d, 0x18) = evm_fadds(F32(d, 0x18), F32(d, 0x24));
            cnt = W32(d, 0x2C) - 1;
            W32(d, 0x2C) = cnt;
            if (cnt == 0) evm_ip_end(d);
            break;
        case 9:
            p = PTR(d, 0x40);
            F32(p, 0xC) = evm_fadds(F32(p, 0xC), F32(d, 0x28));
            F32(p, 0x1C) = evm_fadds(F32(p, 0x1C), F32(d, 0x2C));
            F32(p, 0x2C) = evm_fadds(F32(p, 0x2C), F32(d, 0x30));
            F32(d, 0x28) = evm_fadds(F32(d, 0x28), F32(d, 0x34));
            F32(d, 0x2C) = evm_fadds(F32(d, 0x2C), F32(d, 0x38));
            F32(d, 0x30) = evm_fadds(F32(d, 0x30), F32(d, 0x3C));
            F32(d, 0x2C) = evm_fsubs(F32(d, 0x2C), F32(d, 0x20));
            p = PTR(d, 0x40);
            y = F32(d, 0x18);
            v = evm_fsubs(F32(p, 0x1C), y);
            g = F32(d, 0x1C);
            if (v < g) { /* fcmpo + bge: solo si es menor (con NaN no) */
                F32(p, 0x1C) = evm_fadds(g, y);
                z = F32(d, 0x2C);
                if (z < lbl_8027A044.v) F32(d, 0x2C) = PPC_FMULS(z, -F32(d, 0x24));
                pc = DP(u32, W32(d, 0x14));
                if (pc != NULL) {
                    do {
                        reg = PTR(d, 0x10);
                        pc = evm_cmd(PTR(reg, 0x64), reg, pc);
                    } while (pc != NULL);
                }
            }
            cnt = W32(d, 0x44) - 1;
            W32(d, 0x44) = cnt;
            if (cnt == 0) evm_ip_end(d);
            break;
        }
        n = PTR(n, 0x8);
    }
}

/* Libera la tarea T: los interpoladores que queden en su lista (al pool lbl_80277380), los bloques de registros y las
 * pilas (a sus pools; las cuentas se releen en cada vuelta) y la propia tarea (TskFree). */
void fn_800F857C(void* data) {
    u8* t = (u8*)data;
    u8* n = PTR(t, 0x60);
    u32 o;
    s32 i;

    while ((o = W32(n, 0x0)) != 1) {
        eft_pool_put(lbl_80277380.v, o);
        n = PTR(n, 0x8);
    }
    for (i = 0; i < S32(t, 0x30); i++) eft_pool_put(lbl_80277388.v, W32(t, 0x10 + i * 4));
    for (i = 0; i < S32(t, 0x54); i++) eft_pool_put(lbl_80277384.v, W32(t, 0x34 + i * 4));
    TskFree(t);
}

/* Fin con restauración: para cada pila con flags de copia (+0x0 bit 0: matrices/estado de +0xC, 0x14 B, y la palabra
 * +0x4; bit 1: vector de +0x10, 0xC B), del último hueco al primero (cuenta en modelo+0x38, huecos de 0xB4 B en +0x3C),
 * copia en cada nodo de la lista del hueco de la copia (+0xB0; siguiente en +0x4, datos en +0x8) los datos del PRIMER
 * nodo de la lista del mismo hueco del modelo (el asm no avanza el origen). Después, a cada copia le quita el enlace de
 * dibujo de su GObj (+0x30; si gx_link ≠ 0xFF) y la devuelve (fuera 0x20000, oculta). memcpy de MSL = memmove. */
void fn_800F862C(void* data) {
    u8* t = (u8*)data;
    s32 i, k;

    for (i = 0; i < S32(t, 0x54); i++) {
        u8* s;
        u32 f, off, m1, m2;

        if (W32(t, 0x34 + i * 4) == 0) continue;
        s = PTR(t, 0x34 + i * 4);
        f = W32(s, 0x0);
        if (!(f & 3)) continue;
        m1 = f & 1;
        m2 = f & 2;
        k = (s32)(W32(PTR(s, 0x8), 0x38) - 1);
        off = (u32)k * 0xB4;
        for (; k >= 0; k--, off -= 0xB4) {
            u8* q = PTR(t, 0x34 + i * 4);
            u32 src = W32(DP(u8, W32(PTR(q, 0x8), 0x3C) + off + 0xB0), 0x0);
            u32 dst = W32(DP(u8, W32(PTR(q, 0x4), 0x3C) + off + 0xB0), 0x0);
            u32 l;

            if (m1) {
                for (l = dst; l != 0; l = W32(DP(u8, l), 0x4)) {
                    memmove(PTR(PTR(DP(u8, l), 0x8), 0xC), PTR(PTR(DP(u8, src), 0x8), 0xC), 0x14);
                    W32(PTR(DP(u8, l), 0x8), 0x4) = W32(PTR(DP(u8, src), 0x8), 0x4);
                }
            }
            if (m2) {
                for (l = dst; l != 0; l = W32(DP(u8, l), 0x4)) {
                    memmove(PTR(PTR(DP(u8, l), 0x8), 0x10), PTR(PTR(DP(u8, src), 0x8), 0x10), 0xC);
                }
            }
        }
    }
    for (i = 0; i < S32(t, 0x54); i++) {
        u8* g;

        if (W32(t, 0x34 + i * 4) == 0) continue;
        g = PTR(PTR(PTR(t, 0x34 + i * 4), 0x4), 0x30);
        if (B8(g, 0x3) != 0xFF) fn_801D87D0((HSD_GObj*)g);
        /* el asm relee la pila y la copia antes de cada escritura */
        W32(PTR(PTR(t, 0x34 + i * 4), 0x4), 0x0) = W32(PTR(PTR(t, 0x34 + i * 4), 0x4), 0x0) & ~0x20000u;
        W32(PTR(PTR(t, 0x34 + i * 4), 0x4), 0x0) = W32(PTR(PTR(t, 0x34 + i * 4), 0x4), 0x0) | 1;
    }
}

/* RKO (10/10/26 14:55) — T5.59 (revisión de eftvm): fallo de fn_800F87B8/EFT_MdlSetSeqTsk (el mismo código en las dos):
 * libera la tarea entera (bloques y pilas a sus pools, devolviendo las copias de las pilas cuyo +0x0 no es 0) y TskFree. */
static void evm_set_fail(u8* t) {
    s32 j;

    for (j = 0; j < S32(t, 0x30); j++) eft_pool_put(lbl_80277388.v, W32(t, 0x10 + j * 4));
    for (j = 0; j < S32(t, 0x54); j++) {
        if (W32(PTR(t, 0x34 + j * 4), 0x0) != 0) { /* el asm relee la pila y la copia antes de la segunda escritura */
            W32(PTR(PTR(t, 0x34 + j * 4), 0x4), 0x0) = W32(PTR(PTR(t, 0x34 + j * 4), 0x4), 0x0) & ~0x20000u;
            W32(PTR(PTR(t, 0x34 + j * 4), 0x4), 0x0) = W32(PTR(PTR(t, 0x34 + j * 4), 0x4), 0x0) | 1;
        }
        eft_pool_put(lbl_80277384.v, W32(t, 0x34 + j * 4));
    }
    TskFree(t);
}

/* RKO (10/10/26 14:55) — T5.59 (revisión de eftvm): fn_800F87B8 (0x2A/1E de la VM), escrita desde el asm. Como
 * EFT_MdlSetSeqTsk, pero la pila i se queda con el propio modelo (fn_8006BE8C(modelo, 0): el modelo si no está reservado)
 * y no inicia huecos: +0x0 = 0, +0x4 = modelo, +0x8 = modelo, y lo reserva (flags &= 0x10001 y | 0x20000; +0x4 &=
 * 0xFFFFFF); devuelve 1. i fuera de rango: 0. Modelo reservado: libera la tarea (evm_set_fail) y devuelve 0. */
s32 fn_800F87B8(void* eft, void* model, u32 i) {
    u8* t = (u8*)eft;
    u8* c;

    if (i >= W32(t, 0x54)) return 0;
    c = (u8*)fn_8006BE8C(model, 0);
    if (c != NULL) {
        W32(PTR(t, 0x34 + i * 4), 0x0) = 0;
        W32(PTR(t, 0x34 + i * 4), 0x4) = GADDR(c);
        W32(PTR(t, 0x34 + i * 4), 0x8) = GADDR(model);
        W32(c, 0x0) = W32(c, 0x0) & 0x10001;
        W32(c, 0x4) = W32(c, 0x4) & 0x00FFFFFF;
        W32(c, 0x0) = W32(c, 0x0) | 0x20000;
        return 1;
    }
    evm_set_fail(t);
    return 0;
}

/* RKO (10/10/26 14:48) — T5.59 (revisión de eftvm): EFT_MdlSetSeqTsk (0x2A/14 de la VM), escrita desde el asm. Rellena la
 * pila i de una tarea de EFT_SeqTskSetMem, que solo pone a cero +0x0 y +0xC: toma una copia libre del modelo
 * (fn_8006BE8C(modelo, -1)), la guarda en +0x4 con el modelo en +0x8, inicia sus huecos (los 0x40 B de lbl_80212C00 en
 * +0x4 y la identidad en +0x74; cuenta de la propia copia) y la reserva como EFT_SeqTskSet; devuelve 1. Con i fuera de
 * rango (cmplw contra +0x54), 0 sin tocar nada. Sin copia libre, libera la tarea entera (evm_set_fail) y devuelve 0.
 * Sin ella (y sin fn_800F87B8), las pilas de esas tareas se quedaban con lo que hubiera en el pool y EFT_SEQ_Exec las
 * recorre en cada frame (visibilidad y fin). */
s32 EFT_MdlSetSeqTsk(void* eft, void* model, u32 i) {
    u8* t = (u8*)eft;
    u8* c;
    u32 off;
    s32 j;

    if (i >= W32(t, 0x54)) return 0;
    c = (u8*)fn_8006BE8C(model, -1);
    if (c != NULL) {
        W32(PTR(t, 0x34 + i * 4), 0x0) = 0;
        W32(PTR(t, 0x34 + i * 4), 0x4) = GADDR(c);
        W32(PTR(t, 0x34 + i * 4), 0x8) = GADDR(model);
        for (j = 0, off = 0; j < S32(c, 0x38); j++, off += 0xB4) {
            memmove(DP(void, W32(c, 0x3C) + off + 0x4), lbl_80212C00, 0x40);
            PSMTXIdentity(DP(f32, W32(c, 0x3C) + off + 0x74));
        }
        W32(c, 0x0) = W32(c, 0x0) & 0x10001;
        W32(c, 0x4) = W32(c, 0x4) & 0x00FFFFFF;
        W32(c, 0x0) = W32(c, 0x0) | 0x20000;
        return 1;
    }
    evm_set_fail(t);
    return 0;
}

/* T5.58: EFT_SeqTskSetMem (0x2A/13 de la VM): tarea de secuencia de efectos (EFT_SEQ_Exec, del pool lbl_8027738C) con
 * n1 + 1 bloques de registros (pool lbl_80277388) y n2 pilas (pool lbl_80277384). Los tres pools los crea
 * fn_800E5D74/fn_800E5F98 y los libera enteros fn_800E5BC4 al acabar la escena: la tarea tiene que haberse liberado antes
 * (EFT_SEQ_Exec, con el mensaje 1 o 0x800). n1 o n2 mayores que 8 (cmpwi) → NULL sin tocar nada; sin tarea → NULL. Si se
 * acaba un pool, devuelve todo lo sacado (los registros y luego las pilas, con las cuentas releídas), libera T y da NULL.
 * Con n1 < 0 no hay bloques y el asm escribe en [0 + 0x60] (cae igual en el port). Los pools se releen en cada vuelta,
 * como el asm. */
void* EFT_SeqTskSetMem(void* data, s32 n1, s32 n2, s32 prio) {
    u8* t;
    u32 b;
    s32 i;

    if (n1 > 8) return NULL;
    if (n2 > 8) return NULL;
    t = (u8*)fn_80014F24(prio, GFNP(EFT_SEQ_Exec), DP(void, lbl_8027738C.v));
    if (t == NULL) return NULL;
    memset(t, 0, 0x70);
    for (i = 0; i < n1 + 1; i++) {
        b = eft_pool_get(lbl_80277388.v);
        W32(t, 0x10 + i * 4) = b;
        if (b == 0) goto fail;
        memset(DP(void, W32(t, 0x10 + i * 4)), 0, 0x80);
        W32(DP(u8, W32(t, 0x10 + i * 4)), 0x64) = GADDR(t);
        W32(t, 0x30) = W32(t, 0x30) + 1;
    }
    W32(DP(u8, W32(t, 0x10)), 0x60) = GADDR(data);
    for (i = 0; i < n2; i++) {
        b = eft_pool_get(lbl_80277384.v);
        W32(t, 0x34 + i * 4) = b;
        if (b == 0) goto fail;
        W32(t, 0x54) = W32(t, 0x54) + 1;
        W32(DP(u8, W32(t, 0x34 + i * 4)), 0x0) = 0;
        W32(DP(u8, W32(t, 0x34 + i * 4)), 0xC) = 0;
    }
    W32(t, 0x0) = 0;
    W32(t, 0x4) = 0;
    W32(t, 0x58) = 1;
    W32(t, 0x5C) = GADDR(t) + 0x58;
    W32(t, 0x60) = GADDR(t) + 0x58;
    W32(t, 0x64) = 1;
    W32(t, 0x68) = GADDR(t) + 0x64;
    W32(t, 0x6C) = GADDR(t) + 0x64;
    return t;
fail:
    for (i = 0; i < S32(t, 0x30); i++) eft_pool_put(lbl_80277388.v, W32(t, 0x10 + i * 4));
    for (i = 0; i < S32(t, 0x54); i++) eft_pool_put(lbl_80277384.v, W32(t, 0x34 + i * 4));
    TskFree(t);
    return NULL;
}

/* EFT_SeqTskSet (0x2A/0F de la VM y EFT_CmdTSK): como EFT_SeqTskSetMem, pero cada pila i lleva una copia libre del modelo
 * (fn_8006BE8C(modelo, -1)) que queda reservada (flags &= 0x10001 y | 0x20000; +0x4 &= 0xFFFFFF), con sus huecos
 * iniciados (los 0x40 B de lbl_80212C00 en +0x4 y la identidad en +0x74; el asm toma la cuenta de huecos de la primera
 * copia, cp[0]+0x38, para todas).
 * Si falta una copia, devuelve las ya tomadas (de la última a la primera) y da NULL; sin tarea o sin bloques, devuelve
 * también las copias (todas las n2, en orden). */
void* EFT_SeqTskSet(void* model, void* data, s32 n1, s32 n2, s32 prio) {
    u8* cp[8];
    u8* t;
    u32 b, off;
    s32 i, j;

    if (n1 > 8) return NULL;
    if (n2 > 8) return NULL;
    for (i = 0; i < n2; i++) {
        cp[i] = (u8*)fn_8006BE8C(model, -1);
        if (cp[i] == NULL) {
            for (j = i - 1; j >= 0; j--) evm_mdl_release(cp[j]);
            return NULL;
        }
        W32(cp[i], 0x0) = W32(cp[i], 0x0) & 0x10001;
        W32(cp[i], 0x4) = W32(cp[i], 0x4) & 0x00FFFFFF;
        W32(cp[i], 0x0) = W32(cp[i], 0x0) | 0x20000;
    }
    t = (u8*)fn_80014F24(prio, GFNP(EFT_SEQ_Exec), DP(void, lbl_8027738C.v));
    if (t == NULL) {
        for (i = 0; i < n2; i++) evm_mdl_release(cp[i]);
        return NULL;
    }
    memset(t, 0, 0x70);
    for (i = 0; i < n1 + 1; i++) {
        b = eft_pool_get(lbl_80277388.v);
        W32(t, 0x10 + i * 4) = b;
        if (b == 0) goto fail;
        memset(DP(void, W32(t, 0x10 + i * 4)), 0, 0x80);
        W32(PTR(t, 0x10 + i * 4), 0x64) = GADDR(t);
        W32(t, 0x30) = W32(t, 0x30) + 1;
    }
    W32(PTR(t, 0x10), 0x60) = GADDR(data);
    for (i = 0; i < n2; i++) {
        b = eft_pool_get(lbl_80277384.v);
        W32(t, 0x34 + i * 4) = b;
        if (b == 0) goto fail;
        W32(t, 0x54) = W32(t, 0x54) + 1;
        W32(PTR(t, 0x34 + i * 4), 0x0) = 0;
        W32(PTR(t, 0x34 + i * 4), 0x4) = GADDR(cp[i]);
        W32(PTR(t, 0x34 + i * 4), 0x8) = GADDR(model);
        W32(PTR(t, 0x34 + i * 4), 0xC) = 0;
        for (j = 0, off = 0; j < S32(cp[0], 0x38); j++, off += 0xB4) {
            memmove(DP(void, W32(cp[i], 0x3C) + off + 0x4), lbl_80212C00, 0x40);
            PSMTXIdentity(DP(f32, W32(cp[i], 0x3C) + off + 0x74));
        }
    }
    W32(t, 0x0) = 0;
    W32(t, 0x4) = 0;
    W32(t, 0x58) = 1;
    W32(t, 0x5C) = GADDR(t) + 0x58;
    W32(t, 0x60) = GADDR(t) + 0x58;
    W32(t, 0x64) = 1;
    W32(t, 0x68) = GADDR(t) + 0x64;
    W32(t, 0x6C) = GADDR(t) + 0x64;
    return t;
fail:
    for (i = 0; i < S32(t, 0x30); i++) eft_pool_put(lbl_80277388.v, W32(t, 0x10 + i * 4));
    for (i = 0; i < S32(t, 0x54); i++) eft_pool_put(lbl_80277384.v, W32(t, 0x34 + i * 4));
    for (i = 0; i < n2; i++) evm_mdl_release(cp[i]);
    TskFree(t);
    return NULL;
}

/* liberador de los datos de usuario de los GObj de fn_80102A28 y fn_80103088: la propia tarea */
void call_zz_80014968_2(void* data) {
    TskFree(data);
}

/* RKO (10/10/26 18:23) — T5.60: fn_80103088 (el efecto de chakra de los proyectiles de fn_80109DA8, caso 0) con su tarea
 * fn_80102704, el paso por frame fn_801021DC, los arranques fn_80102670/fn_80102600, el mensaje fn_8010335C y los pools
 * por personaje fn_80103484/fn_801033B4, escritos desde el asm. Con fn_80103088 en stub, GameState +0x864/+0x868 se
 * quedaban sin rellenar y fn_80109DA8 escribía en [0] (SIGSEGV en el frame 21813 de la integración de T5.60).
 *  - T (0xA4 B, del pool del hueco del personaje): +0x0 flags (los de los parámetros; bit 0 = GObj sin dibujo, 4 y 8
 *    eligen el paso al azar, 0x200 = no acaba con el id 0x3E9), +0x4 estado u16 (0 → 1 en marcha; 0xF0 fin → 0xF1 →
 *    borrar el GObj y 0xFFFF; 0xF8 = a la espera de un mensaje de arranque), +0x6 modo u8 (0 = sigue la posición de
 *    +0x30, 1 = suelta, 2 = sigue la matriz de +0x18), +0x8 GObj, +0xC personaje, +0x10 fichero, +0x18 matriz,
 *    +0x1C id+1 del personaje, +0x1E id de mensaje 0x483, +0x20 GameState+0x64, +0x24 contador 0..15, +0x28/+0x2C
 *    escala·0.05, +0x30 posición seguida (GameState+0x860), +0x34 posición, +0x40 desplazamiento·0.1, +0x4C valor del
 *    interpolador +0x80 (de +0x50 a +0x54 en +0x58 frames), +0x5C valor del interpolador +0x70 (de +0x60 a +0x64 en
 *    +0x68 frames; < 1.0 = fin), +0x6C frames de la bajada, +0x90 cuenta atrás s16 del modo 2.
 *  - Pools: fn_80103484 (al cargar Sasuke, Orochimaru, Jiraiya, 0x1E y 0x25, por la tabla lbl_802135C8 del hueco sin TU)
 *    crea 0x3C × 0xA4 B en lbl_80243398[hueco][n] con n = lbl_802773A0 (y lbl_80243368[hueco] = n); fn_801033B4 los
 *    libera (tabla lbl_80213670). Los llamadores (fn_8011DE2C, fn_80129058, fn_80129870, fn_8012934C y sus pares de
 *    liberación) son stubs del hueco 0x80115DBC-0x80148418: mientras lo sean, el pool es 0 y fn_80014F24 cae como caería
 *    la consola. Bloques validados en build/t560/f103088/. */
#define U16(p, o) (((gu16*)((u8*)(p) + (o)))->v)

extern u8 lbl_80202BC0[];       /* .rodata: rutas chr/sas/1003 (+0x88), oro (+0x98), sar (+0xA8), jir (+0xB8), sa2 (+0xC8) */
extern gs32 lbl_80213448[5];    /* .data: personajes con pool (1, 0x13, 0x17, 0x1E, 0x25) */
extern gu32 lbl_80243368[12];   /* .bss: hueco → índice n de su pool en lbl_80243398 */
extern gu32 lbl_80243398[60];   /* .bss: pools de tareas, 0x14 B (5 entradas) por hueco */
extern gs32 lbl_80243488[60];   /* .bss: 1 = la entrada de lbl_80243398 es suya */
extern gs32 lbl_802773A0;       /* .sbss: nº de pools creados (índice del siguiente) */
extern const gf64 lbl_8027A1C0; /* 0.2 */
extern const gf64 lbl_8027A1C8; /* 0.4 */
extern const gf64 lbl_8027A1D0; /* 65536.0 */
extern const gf64 lbl_8027A1D8; /* 0.3 */
extern const gf64 lbl_8027A1E0; /* 0.7 */
extern const gf64 lbl_8027A1E8; /* 0.6 */
extern const gf64 lbl_8027A1F0; /* 1.4 */
extern const gf64 lbl_8027A1F8; /* 0.5 */
extern const gf64 lbl_8027A200; /* 0.2 - 2^-54 */
extern const gf32 lbl_8027A208; /* 0.0 */
extern const gf64 lbl_8027A210; /* 1.0 */
extern const gf64 lbl_8027A248; /* 0.1 */

u32 HSD_Rand(void);
void* fn_800710B0(char* path, u32 flags);
void* fn_80014FBC(int count, u32 size);
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
void fn_801D8F38(HSD_GObj* gobj, u8 kind, void* remove, void* data);
/* code_800d9434.c, sin C del port (bloques en build/t560/f103088/): interpolador (+0 modos 2/4/8, 1 = acabado; +4 de,
 * +8 a, +0xC frames u16, +0xE frame u16) y suma de un desplazamiento girado por la tabla de senos */
void fn_800E3888(void* ip, s32 mode, f32 a, f32 b, s32 n); /* misma firma que en code_80103550.c */
void fn_800E36AC(void* out, void* ip);
void fn_800E3E58(void* out, void* base, s32 ang, void* v);
void fn_800E3ED4(void* out, s32 ang, void* v);
/* dibujo del GObj (desde T5.62 con C del port, al final del fichero) */
void fn_801020C8(void* gobj, int pass);

void fn_80102600(void* data);
void fn_80102670(void* data);
s32 fn_801021DC(void* data);
s32 fn_80102704(void* data, int msg);
void* fn_80103088(void* c, void* data);
void fn_8010335C(void* c, s32 a, u32 b, void* v, s32 k);
void fn_801033B4(void* c);
void fn_80103484(void* c);

/* bajada a 0 de los dos interpoladores en +0x6C frames (desde el valor actual) */
void fn_80102600(void* data) {
    u8* t = (u8*)data;

    fn_800E3888(t + 0x70, 2, F32(t, 0x5C), lbl_8027A208.v, PPC_FCTIWZ(F32(t, 0x6C)));
    fn_800E3888(t + 0x80, 2, F32(t, 0x4C), lbl_8027A208.v, PPC_FCTIWZ(F32(t, 0x6C)));
}

/* arranque: +0x5C = +0x60 e interpolador +0x70 lineal de +0x60 a +0x64 en +0x68 frames; +0x4C = +0x50 e interpolador
 * +0x80 (modo 4) de +0x50 a +0x54 en +0x58 frames; contador +0x24 al azar (0..15) */
void fn_80102670(void* data) {
    u8* t = (u8*)data;

    W32(t, 0x5C) = W32(t, 0x60); /* lfs/stfs: copia de los bits */
    fn_800E3888(t + 0x70, 2, F32(t, 0x60), F32(t, 0x64), PPC_FCTIWZ(F32(t, 0x68)));
    W32(t, 0x4C) = W32(t, 0x50);
    fn_800E3888(t + 0x80, 4, F32(t, 0x50), F32(t, 0x54), PPC_FCTIWZ(F32(t, 0x58)));
    B8(t, 0x24) = (u8)((s32)((HSD_Rand() << 4) & 0xFFFF0) >> 16); /* rlwinm 4,12,27 + srawi/addze (positivo) */
}

/* paso al azar: (f32)(s32)(base + mul·(HSD_Rand() & 0xFFFF)/65536) en doble (fctiwz y vuelta por xoris/fsubs) */
static f32 eft_rand_step(f64 base, f64 mul) {
    f64 v = (f64)(s32)(HSD_Rand() & 0xFFFF);

    return (f32)PPC_FCTIWZ(base + (mul * v) / lbl_8027A1D0.v);
}

/* paso por frame de T: contador +0x24 (0..15); modos 0/1: con posición seguida (+0x30), esa posición más el
 * desplazamiento +0x40 girado por el ángulo del personaje (+0x1B0); si no, sube +0x38 al azar (0.2+0.4, 0.3+0.7 o
 * 0.6+1.4 según los bits 4 y 8). Modo 2: con matriz (+0x18) toma su traslación, le suma el desplazamiento girado y sube
 * +0x44; si no, sube +0x38; cuenta atrás +0x90 y, al llegar a 0, bajada (como fn_80102600), suelta la posición y -1.
 * Avanza el interpolador +0x4C (salvo en modos > 2) y el +0x5C; devuelve 0 cuando +0x5C < 1.0 (fcmpo: con NaN, 1). */
s32 fn_801021DC(void* data) {
    u8* t = (u8*)data;
    f32 d;
    u32 f;

    B8(t, 0x24) = (u8)(B8(t, 0x24) + 1);
    if (B8(t, 0x24) >= 0x10) B8(t, 0x24) = 0;
    switch (B8(t, 0x6)) {
    case 0:
    case 1:
        if (W32(t, 0x30) != 0) {
            u8* base = PTR(t, 0x30);

            fn_800E3E58(t + 0x34, base, S32(PTR(t, 0xC), 0x1B0), t + 0x40);
            fn_800E36AC(t + 0x4C, t + 0x80);
            break;
        }
        f = W32(t, 0x0);
        if (!(f & 4)) {
            if (f & 8) d = eft_rand_step(lbl_8027A1C0.v, lbl_8027A1C8.v);
            else d = eft_rand_step(lbl_8027A1D8.v, lbl_8027A1E0.v);
        } else {
            if (f & 8) d = eft_rand_step(lbl_8027A1C0.v, lbl_8027A1C8.v);
            else d = eft_rand_step(lbl_8027A1E8.v, lbl_8027A1F0.v);
        }
        F32(t, 0x38) = PPC_FADDS(F32(t, 0x38), d);
        fn_800E36AC(t + 0x4C, t + 0x80);
        break;
    case 2:
        if (W32(t, 0x18) != 0) {
            u8* m = PTR(t, 0x18);

            W32(t, 0x34) = W32(m, 0xC);
            W32(t, 0x38) = W32(m, 0x1C);
            W32(t, 0x3C) = W32(m, 0x2C);
            fn_800E3ED4(t + 0x34, S32(PTR(t, 0xC), 0x1B0), t + 0x40);
            d = eft_rand_step(lbl_8027A1E0.v, lbl_8027A1F8.v);
            F32(t, 0x44) = PPC_FADDS(F32(t, 0x44), d);
        } else {
            d = eft_rand_step(lbl_8027A1F8.v, lbl_8027A200.v);
            F32(t, 0x38) = PPC_FADDS(F32(t, 0x38), d);
        }
        fn_800E36AC(t + 0x4C, t + 0x80);
        if (S16(t, 0x90) > 0) {
            S16(t, 0x90) = (s16)(S16(t, 0x90) - 1);
            if (S16(t, 0x90) == 0) {
                fn_800E3888(t + 0x70, 2, F32(t, 0x5C), lbl_8027A208.v, PPC_FCTIWZ(F32(t, 0x6C)));
                fn_800E3888(t + 0x80, 2, F32(t, 0x4C), lbl_8027A208.v, PPC_FCTIWZ(F32(t, 0x6C)));
                W32(t, 0x30) = 0;
                S16(t, 0x90) = -1;
            }
        }
        break;
    }
    fn_800E36AC(t + 0x5C, t + 0x70);
    return !(F32(t, 0x5C) < lbl_8027A210.v);
}

/* Tarea de fn_80103088/fn_80102A28. Mensajes: 1 → 0xF0 y 1; 0x800 → 0xF0 y 1 con el id 0x3E9 (salvo el flag 0x200); si
 * va a este personaje (+0x54 = +0x1C) con este id (+0x58 = +0x1E), según GameState+0x60: 0 = arrancar desde 0xF8 (modo
 * 0, posición +0x860, +0x20 = +0x64, fn_80102670 y GameState+0x864 = T+0x4C); 1 = soltar si está en marcha con el mismo
 * +0x64 (flags |= +0x68, sin posición, bajada fn_80102600); 2 = arrancar desde 0xF8 en modo 2; los tres lo dan por
 * recibido. Sin mensaje (salvo en 0, 0xF0 y 0xF1): en pausa, con +0x868/+0x86C del personaje > 0 o con fn_8004F234(0)
 * no avanza (y en el último caso deja de dibujarse, o acaba si el personaje lleva 0x01000000 en +0x140 con 0x04000000
 * en +0x12C u 0x00800000 en +0x14C); si no, vuelve a dibujarse. 0 → 1; 1: fn_801021DC = 0 → 0xF0; 0xF0 → id 0xFFFF y
 * 0xF1; 0xF1 → borrar el GObj (su liberador hace TskFree de T; el asm escribe después +0x4 = 0xFFFF) y 1. */
s32 fn_80102704(void* data, int msg) {
    u8* t = (u8*)data;
    u8* gs = (u8*)&lbl_8022342C;
    u32 s;

    if (msg != 0) {
        if (msg & 1) {
            U16(t, 0x4) = 0xF0;
            return 1;
        }
        if (!(msg & 0x800)) return 0;
        if (!(W32(t, 0x0) & 0x200) && S32(gs, 0x58) == 0x3E9) {
            U16(t, 0x4) = 0xF0;
            return 1;
        }
        if (S32(gs, 0x54) != (s32)B8(t, 0x1C)) return 0;
        if (S32(gs, 0x58) != (s32)U16(t, 0x1E)) return 0;
        switch (S32(gs, 0x60)) {
        case 0:
            if (U16(t, 0x4) == 0xF8) {
                B8(t, 0x6) = 0;
                U16(t, 0x4) = 1;
                W32(t, 0x30) = W32(gs, 0x860);
                W32(t, 0x20) = W32(gs, 0x64);
                fn_80102670(t);
                W32(gs, 0x864) = GADDR(t) + 0x4C;
                TskReciveMsg();
            }
            break;
        case 1:
            if (U16(t, 0x4) == 1 && S32(t, 0x20) == S32(gs, 0x64)) {
                B8(t, 0x6) = 1;
                W32(t, 0x0) = W32(t, 0x0) | W32(gs, 0x68);
                W32(t, 0x30) = 0;
                fn_80102600(t);
                TskReciveMsg();
            }
            break;
        case 2:
            if (U16(t, 0x4) == 0xF8) {
                B8(t, 0x6) = 2;
                U16(t, 0x4) = 1;
                fn_80102670(t);
                TskReciveMsg();
            }
            break;
        }
        return 0;
    }
    s = U16(t, 0x4);
    if (s != 0 && s != 0xF0 && s != 0xF1) {
        u8* c;

        if (lbl_80222FB0.value != 0) return 0;
        c = PTR(t, 0xC);
        if (S32(c, 0x868) > 0) return 0;
        if (S32(c, 0x86C) > 0) return 0;
        if (fn_8004F234(0) != 0) {
            c = PTR(t, 0xC); /* el asm relee +0xC */

            if ((W32(c, 0x140) & 0x01000000) && ((W32(c, 0x12C) & 0x04000000) || (W32(c, 0x14C) & 0x00800000)))
                goto end_f0;
            if (!(W32(t, 0x0) & 1)) {
                W32(t, 0x0) = W32(t, 0x0) | 1;
                fn_801D87D0(DP(HSD_GObj, W32(t, 0x8)));
            }
            return 0;
        }
        if (W32(t, 0x0) & 1) {
            W32(t, 0x0) = W32(t, 0x0) & ~1u;
            fn_801D8520(DP(HSD_GObj, W32(t, 0x8)), GFNP(fn_801020C8), 0x19, 0xFF);
        }
    }
    switch (U16(t, 0x4)) {
    case 0:
        U16(t, 0x4) = 1;
        /* fallthrough */
    case 1:
        if (fn_801021DC(t) == 0) U16(t, 0x4) = 0xF0;
        return 0;
    case 0xF0:
        goto end_f0;
    case 0xF1:
        goto end_f1;
    default:
        return 0;
    }
end_f0:
    U16(t, 0x1E) = 0xFFFF;
    U16(t, 0x4) = 0xF1;
end_f1:
    fn_801D7E68(DP(HSD_GObj, W32(t, 0x8)));
    U16(t, 0x4) = 0xFFFF; /* T ya está libre (TskFree del liberador del GObj); el asm escribe igual */
    return 1;
}

/* crear el efecto de chakra para el personaje c con los parámetros d (+0x0 flags, +0x8/+0xC escala, +0x10…+0x28 los
 * dos interpoladores y la bajada, +0x2C desplazamiento): solo con el flag 8 de lbl_802233A8+4 y para los personajes con
 * fichero (1, 0x13, 0x17, 0x1E, 0x25). Tarea (prioridad 0x10, pool del hueco del personaje), GObj 0x8000 (p_link 0x1E,
 * dibujo fn_801020C8 en gx_link 0x19) con T de datos de usuario (liberador call_zz_80014968_2). Sigue la posición de
 * GameState+0x860 con el +0x64 del mensaje y devuelve en GameState+0x864 la dirección de +0x4C y en +0x868 la del
 * desplazamiento +0x40 (que el llamador escribe). Devuelve T, o NULL sin escribir +0x864/+0x868. */
void* fn_80103088(void* c, void* data) {
    u8* d = (u8*)data;
    u8* gs = (u8*)&lbl_8022342C;
    u8* t;
    void* fl;
    HSD_GObj* g;
    u32 slot, n;

    if (!(lbl_802233A8.flags4 & 8)) return NULL;
    if (c == NULL) return NULL;
    switch (S32(c, 0x1C)) {
    case 1:
        fl = fn_800710B0((char*)lbl_80202BC0 + 0x88, 0x808);
        break;
    case 0x13:
        fl = fn_800710B0((char*)lbl_80202BC0 + 0x98, 0x808);
        break;
    case 0x1E:
        fl = fn_800710B0((char*)lbl_80202BC0 + 0xA8, 0x808);
        break;
    case 0x17:
        fl = fn_800710B0((char*)lbl_80202BC0 + 0xB8, 0x808);
        break;
    case 0x25:
        fl = fn_800710B0((char*)lbl_80202BC0 + 0xC8, 0x808);
        break;
    default:
        return NULL;
    }
    if (fl == NULL) return NULL;
    slot = W32(c, 0x14);
    n = DP(gu32, GADDR(lbl_80243368) + (slot << 2))->v;
    t = (u8*)fn_80014F24(0x10, GFNP(fn_80102704), DP(void, DP(gu32, GADDR(lbl_80243398) + slot * 0x14 + (n << 2))->v));
    if (t == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_801020C8), 0x19, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(call_zz_80014968_2), t);
    memset(t, 0, 0xA4);
    W32(t, 0x0) = W32(d, 0x0);
    U16(t, 0x4) = 1;
    B8(t, 0x6) = 0;
    W32(t, 0xC) = GADDR(c);
    B8(t, 0x1C) = (u8)(W32(c, 0x4) + 1);
    U16(t, 0x1E) = 0x483;
    W32(t, 0x8) = GADDR(g);
    W32(t, 0x10) = GADDR(fl);
    F32(t, 0x28) = PPC_FRSP(lbl_8027A248.v * (f64)F32(d, 0x8) * lbl_8027A1F8.v);
    F32(t, 0x2C) = PPC_FRSP(lbl_8027A248.v * (f64)F32(d, 0xC) * lbl_8027A1F8.v);
    W32(t, 0x50) = W32(d, 0x10); /* lfs/stfs: copias de los bits */
    W32(t, 0x54) = W32(d, 0x14);
    W32(t, 0x58) = W32(d, 0x18);
    W32(t, 0x60) = W32(d, 0x1C);
    W32(t, 0x64) = W32(d, 0x20);
    W32(t, 0x68) = W32(d, 0x24);
    W32(t, 0x6C) = W32(d, 0x28);
    {
        f64 x = (f64)F32(d, 0x2C);
        f64 y = (f64)F32(d, 0x30);
        f64 z = (f64)F32(d, 0x34);

        F32(t, 0x40) = PPC_FRSP(lbl_8027A248.v * x);
        F32(t, 0x44) = PPC_FRSP(lbl_8027A248.v * y);
        F32(t, 0x48) = PPC_FRSP(lbl_8027A248.v * z);
    }
    S16(t, 0x90) = 0xA;
    W32(t, 0x30) = W32(gs, 0x860);
    W32(t, 0x20) = W32(gs, 0x64);
    fn_80102670(t);
    W32(gs, 0x864) = GADDR(t); /* el asm lo escribe y lo pisa enseguida */
    W32(gs, 0x864) = GADDR(t) + 0x4C;
    W32(gs, 0x868) = GADDR(t) + 0x40;
    return t;
}

/* mensaje 0x800 a las tareas de efectos de prioridad 0x10 (TskSendMsgTOT con 1 receptor): GameState +0x60 = a (orden de
 * fn_80102704), +0x64 = b, +0x68 = k, +0x860 = v (posición), +0x58 = id 0x483 y +0x54 = id+1 del personaje c */
void fn_8010335C(void* c, s32 a, u32 b, void* v, s32 k) {
    u8* gs = (u8*)&lbl_8022342C;

    S32(gs, 0x60) = a;
    W32(gs, 0x64) = b;
    S32(gs, 0x68) = k;
    W32(gs, 0x860) = GADDR(v);
    S32(gs, 0x58) = 0x483;
    S32(gs, 0x54) = S32(c, 0x4) + 1;
    TskSendMsgTOT(0x10, 0x800, 1);
}

/* liberar los pools del hueco del personaje c (entradas 3..0 de su fila con lbl_80243488 = 1): SLIB_M_Free, entrada y
 * marca a 0 y lbl_802773A0 - 1. El hueco (+0x14) se relee como el asm. */
void fn_801033B4(void* c) {
    u32 off;

    for (off = 0xC;; off -= 4) {
        if (DP(gs32, GADDR(lbl_80243488) + W32(c, 0x14) * 0x14 + off)->v == 1) {
            s32 cnt;

            SLIB_M_Free(GADDR(lbl_80222BA8),
                        DP(void, DP(gu32, GADDR(lbl_80243398) + W32(c, 0x14) * 0x14 + off)->v));
            cnt = lbl_802773A0.v;
            DP(gu32, GADDR(lbl_80243398) + W32(c, 0x14) * 0x14 + off)->v = 0;
            lbl_802773A0.v = cnt - 1;
            DP(gs32, GADDR(lbl_80243488) + W32(c, 0x14) * 0x14 + off)->v = 0;
        }
        if (off == 0) break;
    }
}

/* crear el pool de tareas (0x3C × 0xA4 B) del personaje c si es uno de los 5 de lbl_80213448 (mira las 5 entradas):
 * entrada n = lbl_802773A0 de su fila, marca 1, lbl_802773A0 + 1 y lbl_80243368[hueco] = n */
void fn_80103484(void* c) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (S32(c, 0x1C) == lbl_80213448[i].v) {
            void* p = fn_80014FBC(0x3C, 0xA4);
            s32 n = lbl_802773A0.v;

            DP(gu32, GADDR(lbl_80243398) + W32(c, 0x14) * 0x14 + ((u32)n << 2))->v = GADDR(p);
            DP(gs32, GADDR(lbl_80243488) + W32(c, 0x14) * 0x14 + ((u32)n << 2))->v = 1;
            lbl_802773A0.v = n + 1;
            DP(gs32, GADDR(lbl_80243368) + (W32(c, 0x14) << 2))->v = n;
        }
    }
}

/* RKO (12/10/26 17:24) — T5.62: el dibujo del efecto de fn_80103088, desde el asm: fn_801020C8 (callback GX del GObj),
 * el estado de GX fn_80101EC8 y el cuadro fn_80101B08. Con fn_801020C8 en stub (957 llamadas en la ejecución larga de
 * T5.61) el efecto no se dibujaba.
 *  - fn_801020C8 (pase 2): con T (gobj+0x2C) en estado 1..0xF7 y su personaje (+0xC) sin +0x868 > 0, el estado de GX,
 *    los vértices (posición f32, color directo, uv por índice de lbl_80202C28) y el cuadro; después culling 2 y
 *    HSD_StateInvalidate(-1). La cámara (HSD_CObjGetCurrent) se pide antes de mirar el pase, como el asm.
 *  - fn_80101EC8: como fn_8010387C (code_80103550.c) con los colores lbl_8027A1B8/BC y la textura del fichero de T
 *    (+0x10, su +0x4) con el byte +0x24 de T en los dos índices.
 *  - fn_80101B08: cuadro de lado (+0x28, +0x2C) (fn_800E3D88) girado hacia la cámara: x por (−ángulo vertical + 2) >> 2
 *    y luego y por (0x8000 − ángulo horizontal + 2) >> 2 del vector ojo − objetivo (CObj +0x24/+0x28, WObj +0xC),
 *    escalado por +0x4C y desplazado a +0x34; alfa = fctiwz(+0x5C). Cada producto y suma con el orden de frA del asm.
 *    fn_800E3D88 (code_800d9434.c) sigue sin C del port: hasta que se empalme su bloque (build/t562/mixtoB/), el cuadro
 *    sale de la pila sin iniciar (solo afecta a lo que va a la FIFO, que el port aún no dibuja).
 * La FIFO de GX (0xCC008000) no existe en el port: las escrituras van a eft_fifo_* (sin efecto hasta F7).
 * RKO (24/10/26 20:37) — T7.10 (R): desfasado: desde T7.7 los eft_fifo_* llaman a gxfifo_* y escriben la FIFO del port
 * (include/guest/gxfifo.h), que leen gxdec, el volcado .dff (SCON4_GXFIFO_DFF) y dffview; ya no van «sin efecto». */
extern u8 lbl_80202C28[];          /* .rodata: 4 pares uv (f32) del cuadro */
extern const GXColor lbl_8027A1B8; /* 0x80808080 */
extern const GXColor lbl_8027A1BC; /* 0xFFFFFFFF */
void* HSD_CObjGetCurrent(void);
void HSD_StateInvalidate(int what);
void PSMTXConcat(const f32* a, const f32* b, f32* ab);
void PSMTXRotTrig(f32* m, char axis, f32 sinA, f32 cosA);
void PSMTXMultVec(const f32* m, const void* src, void* dst);
s32 fn_80042254(gf32* v);          /* chr_phys.c: ángulo horizontal de un vector (0x10000 = 360°) */
s32 fn_800421C4(gf32* v);          /* chr_phys.c: ángulo vertical de un vector */
void fn_800E592C(void* tex, s32 img, s32 tlut, s32 map, s32 wrap); /* eft_main.c */
void fn_800E3D88(void* out, f32 w, f32 h); /* code_800d9434.c: 4 esquinas (∓w, ±h, 0) */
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
void GXSetCullMode(s32 mode);
void GXSetArray(s32 attr, void* base, u8 stride);
void GXClearVtxDesc(void);
void fn_80101B08(void* cobj, void* data);
void fn_80101EC8(void* cobj, void* data);

/* RKO (23/10/26 19:30) — T7.7: escrituras en la FIFO de GX (en el DOL, 0xCC008000) → escritor común del port
 * (guest/gxfifo.h: descartar, búfer o gancho); ppcdiff --fifo sigue enganchando estos shims */
#include "guest/gxfifo.h"
static void eft_fifo_f32(f32 v) { gxfifo_f32(v); }
static void eft_fifo_u8(u8 v) { gxfifo_u8(v); }

/* seno de la tabla lbl_8027703C para el ángulo a (0x4000 por vuelta; rlwinm 2,16,29) */
#define EFD_SIN(a) (DP(gf32, lbl_8027703C.v + (((u32)(a) << 2) & 0xFFFC))->v)

void fn_80101B08(void* cobj, void* data) {
    u8* t = (u8*)data;
    u8* eye = DP(u8, W32(cobj, 0x24));
    u8* tar = DP(u8, W32(cobj, 0x28));
    gf32 v[3], R[12], M[12], Q[12];
    f32 k, p[3], s[12], q[12];
    s32 ay, ax, a;
    u8 al;
    int i, n;

    v[0].v = PPC_FSUBS(F32(eye, 0xC), F32(tar, 0xC));
    v[1].v = PPC_FSUBS(F32(eye, 0x10), F32(tar, 0x10));
    v[2].v = PPC_FSUBS(F32(eye, 0x14), F32(tar, 0x14));
    ay = fn_80042254(v);
    ax = fn_800421C4(v);
    PSMTXIdentity((f32*)M);
    a = (s32)(0u - (u32)ax + 2) >> 2;
    PSMTXRotTrig((f32*)R, 'x', EFD_SIN(a), EFD_SIN(a + 0x1000));
    PSMTXConcat((f32*)R, (f32*)M, (f32*)M);
    a = (s32)(0x8000u - (u32)ay + 2) >> 2;
    PSMTXRotTrig((f32*)R, 'y', EFD_SIN(a), EFD_SIN(a + 0x1000));
    PSMTXConcat((f32*)R, (f32*)M, (f32*)M);
    fn_800E3D88((void*)Q, F32(t, 0x28), F32(t, 0x2C));
    PSMTXMultVec((f32*)M, (void*)&Q[0], (void*)&Q[0]);
    PSMTXMultVec((f32*)M, (void*)&Q[3], (void*)&Q[3]);
    PSMTXMultVec((f32*)M, (void*)&Q[6], (void*)&Q[6]);
    PSMTXMultVec((f32*)M, (void*)&Q[9], (void*)&Q[9]);
    k = F32(t, 0x4C);
    for (i = 0; i < 12; i++) s[i] = PPC_FMULS(Q[i].v, k); /* fmuls esquina · escala */
    p[0] = F32(t, 0x34);
    p[1] = F32(t, 0x38);
    p[2] = F32(t, 0x3C);
    al = (u8)PPC_FCTIWZ(F32(t, 0x5C));
    for (i = 0; i < 12; i++) q[i] = PPC_FADDS(p[i % 3], s[i]); /* fadds posición + esquina */
    GXBegin(0x80, 0, 4);
    for (n = 0; n < 4; n++) {
        eft_fifo_f32(q[3 * n + 0]);
        eft_fifo_f32(q[3 * n + 1]);
        eft_fifo_f32(q[3 * n + 2]);
        eft_fifo_u8(0xFF);
        eft_fifo_u8(0xFF);
        eft_fifo_u8(0xFF);
        eft_fifo_u8(al);
        eft_fifo_u8((u8)n);
    }
}
#undef EFD_SIN

void fn_80101EC8(void* cobj, void* data) {
    u8* t = (u8*)data;
    gf32 m[12];

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 1, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 0, 2, 2);
    GXSetChanAmbColor(4, lbl_8027A1B8);
    GXSetChanMatColor(4, lbl_8027A1BC);
    GXSetZMode(1, 1, 0);
    GXSetBlendMode(1, 4, 1, 0);
    fn_800E592C(DP(void, W32(PTR(t, 0x10), 4)), B8(t, 0x24), B8(t, 0x24), 0, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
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

void fn_801020C8(void* gobj, int pass) {
    u32 ta = W32(gobj, 0x2C);
    void* cobj = HSD_CObjGetCurrent();
    u8* t;
    u32 st;

    if ((u32)pass != 2) return;
    t = DP(u8, ta); /* el asm no lo desreferencia hasta aquí */
    st = U16(t, 0x4);
    if (st < 1) return;
    if (st >= 0xF8) return;
    if (S32(PTR(t, 0xC), 0x868) > 0) return;
    fn_80101EC8(cobj, t);
    GXSetArray(0xD, lbl_80202C28, 8);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 2);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    fn_80101B08(cobj, t);
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}

/* RKO (15/10/26 14:38) — T5.65: fn_80102A28, desde el asm: la variante «de golpe» de fn_80103088 (la llaman la resolución
 * de golpes de code_8005d4c8.c y eft_proj.c con (personaje c, el otro b como dirección, punto v, flags, f); 20 llamadas
 * como stub en la ejecución larga). Mismos requisitos (flag 8 de lbl_802233A8+4, personajes con fichero), misma tarea
 * fn_80102704 del pool del hueco de c, mismo GObj (dibujo fn_801020C8, liberador call_zz_80014968_2), pero en modo 2 y
 * con los parámetros propios:
 *  - +0x0 = flags, +0x28/+0x2C = 3.2, +0x50 = f·0.5 (fmuls); k = 0.75·f en doble (sin redondear) y +0x54 = frsp(k + (f -
 *    k)·(s32)HSD_Rand() / 65536) en doble; +0x58 / +0x68 / +0x6C = 20 / 10 / 20 + ((HSD_Rand() & 0xFFFF)·5 >> 16);
 *    +0x60/+0x64 = 64/160, +0x90 = 10, +0x18 = +0x30 = 0, +0x20 = -1.
 *  - Sin el flag 8: la posición +0x34 = v (copia exacta). Con él: la matriz del hueco lbl_8027A400[(HSD_Rand() >> 14) &
 *    3] (s16: 0, 3, 4, 5) de b en +0x18 (fn_80114B0C con su +0x114, sin alternativa) y el desplazamiento +0x40/+0x48 =
 *    ±2·(s32)HSD_Rand()/65536 (signo: bit 0x8000 de un HSD_Rand() previo; 0 = negativo), +0x44 = f·(-1.2) o f·0.2 en
 *    doble: -1.2 con el flag 4 si b+0x140 tiene 0x800 y, sin él, si b+0x128 tiene 0x02000000 o b+0x12C 0x00040000.
 *  - Arranque fn_80102670 y devuelve T (NULL en cualquier salida temprana). No escribe GameState.
 * Las operaciones en doble llevan el NaN de Gekko (ppcfp_nan2: el de frA, o el por defecto de PPC si se genera). */
extern gs16 lbl_8027A400[4];    /* .sdata2: huecos 0, 3, 4, 5 */
extern const gf64 lbl_8027A1C0; /* 0.2 */
extern const gf64 lbl_8027A1D0; /* 65536.0 */
extern const gf32 lbl_8027A220; /* 3.2 */
extern const gf32 lbl_8027A224; /* 0.5 */
extern const gf64 lbl_8027A228; /* 0.75 */
extern const gf32 lbl_8027A230; /* 64.0 */
extern const gf32 lbl_8027A234; /* 160.0 */
extern const gf64 lbl_8027A238; /* 2.0 */
extern const gf64 lbl_8027A240; /* -1.2 */
void* fn_80114B0C(void* ap, void* mp, s32 i, s32 alt); /* code_8010a6ac.c: matriz del hueco i */
void* fn_80102A28(void* c, u32 b, void* v, s32 flags, f32 f);

static f64 a28_dadd(f64 a, f64 b) { return ppcfp_nan2(a + b, a, b); }
static f64 a28_dsub(f64 a, f64 b) { return ppcfp_nan2(a - b, a, b); }
static f64 a28_dmul(f64 a, f64 c) { return ppcfp_nan2(a * c, a, c); }
static f64 a28_ddiv(f64 a, f64 b) { return ppcfp_nan2(a / b, a, b); }

/* (f32)(s32)(base + ((HSD_Rand() & 0xFFFF)·5 >> 16)) */
static f32 a28_rand5(s32 base) {
    u32 r = HSD_Rand() & 0xFFFF;

    return (f32)(s32)(((s32)(r * 5) >> 16) + base);
}

/* ±frsp(2.0·(s32)HSD_Rand() / 65536): negativo si el bit 0x8000 del HSD_Rand() anterior es 0 */
static f32 a28_rand_off(void) {
    if (((HSD_Rand() >> 15) & 1) == 0) {
        f64 v = (f64)(s32)HSD_Rand();

        return -PPC_FRSP(a28_ddiv(a28_dmul(lbl_8027A238.v, v), lbl_8027A1D0.v));
    } else {
        f64 v = (f64)(s32)HSD_Rand();

        return PPC_FRSP(a28_ddiv(a28_dmul(lbl_8027A238.v, v), lbl_8027A1D0.v));
    }
}

void* fn_80102A28(void* c, u32 b, void* v, s32 flags, f32 f) {
    u8* t;
    void* fl;
    HSD_GObj* g;
    u32 slot, n;
    f64 k, d;

    if (!(lbl_802233A8.flags4 & 8)) return NULL;
    if (c == NULL) return NULL;
    switch (S32(c, 0x1C)) {
    case 1:
        fl = fn_800710B0((char*)lbl_80202BC0 + 0x88, 0x808);
        break;
    case 0x13:
        fl = fn_800710B0((char*)lbl_80202BC0 + 0x98, 0x808);
        break;
    case 0x1E:
        fl = fn_800710B0((char*)lbl_80202BC0 + 0xA8, 0x808);
        break;
    case 0x17:
        fl = fn_800710B0((char*)lbl_80202BC0 + 0xB8, 0x808);
        break;
    case 0x25:
        fl = fn_800710B0((char*)lbl_80202BC0 + 0xC8, 0x808);
        break;
    default:
        return NULL;
    }
    if (fl == NULL) return NULL;
    slot = W32(c, 0x14);
    n = DP(gu32, GADDR(lbl_80243368) + (slot << 2))->v;
    t = (u8*)fn_80014F24(0x10, GFNP(fn_80102704), DP(void, DP(gu32, GADDR(lbl_80243398) + slot * 0x14 + (n << 2))->v));
    if (t == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_801020C8), 0x19, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(call_zz_80014968_2), t);
    memset(t, 0, 0xA4);
    W32(t, 0x0) = (u32)flags;
    U16(t, 0x4) = 1;
    k = a28_dmul(lbl_8027A228.v, (f64)f);   /* fmul en doble: k no se redondea a simple */
    B8(t, 0x6) = 2;
    W32(t, 0xC) = GADDR(c);
    B8(t, 0x1C) = (u8)(W32(c, 0x4) + 1);
    U16(t, 0x1E) = 0x483;
    W32(t, 0x8) = GADDR(g);
    W32(t, 0x10) = GADDR(fl);
    F32(t, 0x28) = lbl_8027A220.v;
    F32(t, 0x2C) = lbl_8027A220.v;
    F32(t, 0x50) = PPC_FMULS(f, lbl_8027A224.v);
    d = (f64)(s32)HSD_Rand();
    d = a28_ddiv(a28_dmul(a28_dsub((f64)f, k), d), lbl_8027A1D0.v);
    F32(t, 0x54) = PPC_FRSP(a28_dadd(k, d));
    F32(t, 0x58) = a28_rand5(0x14);
    F32(t, 0x60) = lbl_8027A230.v;
    F32(t, 0x64) = lbl_8027A234.v;
    F32(t, 0x68) = a28_rand5(0xA);
    F32(t, 0x6C) = a28_rand5(0x14);
    S16(t, 0x90) = 0xA;
    W32(t, 0x18) = 0;
    W32(t, 0x30) = 0;
    S32(t, 0x20) = -1;
    if (!(W32(t, 0x0) & 8)) {
        W32(t, 0x34) = W32(v, 0x0); /* lfs/stfs: copias de los bits */
        W32(t, 0x38) = W32(v, 0x4);
        W32(t, 0x3C) = W32(v, 0x8);
    } else {
        u32 i = ((HSD_Rand() << 2) & 0x3FFFC) >> 16;
        u8* bp = DP(u8, b);
        u8* ap = PTR(bp, 0x114);
        f32 x, z;
        f64 kk;

        W32(t, 0x18) = GADDR(fn_80114B0C(ap, DP(void, W32(ap, 0x3C)), lbl_8027A400[i].v, -1));
        x = a28_rand_off();
        z = a28_rand_off();
        if (W32(t, 0x0) & 4) {
            kk = (W32(bp, 0x140) & 0x800) ? lbl_8027A240.v : lbl_8027A1C0.v;
        } else {
            kk = ((W32(bp, 0x128) & 0x02000000) || (W32(bp, 0x12C) & 0x00040000)) ? lbl_8027A240.v : lbl_8027A1C0.v;
        }
        F32(t, 0x40) = x;
        F32(t, 0x44) = PPC_FRSP(a28_dmul(kk, (f64)f));
        F32(t, 0x48) = z;
    }
    fn_80102670(t);
    return t;
}

/* RKO (15/10/26 15:01) — T5.65: fn_800FF178 (3 llamadas como stub en la ejecución larga, desde la VM de seq6.c), su tarea
 * fn_800FEFF0 con los pasos fn_800FEF38 y fn_800FEE38, y su liberador fn_800FE898, desde el asm. Es una lluvia de
 * partículas (piedras o chispas) de un fichero de la escena: lbl_80213298[GameCfg+0x90] (palabra de cada 8 B).
 *  - T (0x78 B, tarea de prioridad 0x10 con M_Alloc_Full): +0x0 flags (d+0x0; 0x200 = no acaba con el id 0x3E9), +0x4
 *    estado (0 → 1: n pasos seguidos y 2; 2: un paso por frame; 0xF0 → 0xF1 → borrar el GObj y -1), +0x8 GObj, +0xC
 *    fichero, +0x10..0x18 origen = 0.1·(f32)d+0x10..0x18 (fmul en doble y frsp), +0x24 nº de nodos (d+0x4), +0x28/+0x2A
 *    u16 = fctiwz(0.1·d+0x1C / d+0x20) (ancho en z / en x), +0x30 = d+0x8, +0x34 ritmo (d+0xC, copia exacta), +0x38
 *    acumulador (0), +0x3C nodos, +0x40/+0x4C/+0x58 centinelas {1, siguiente, anterior} de las listas A (todos), B (en
 *    vuelo) y C (libres), +0x64 = fctiwz(182.04·(f32)d+0x2C), +0x68 nº de pasos iniciales = fctiwz(3·(+0x14 / d+0x28)),
 *    +0x6C..0x74 siguiente punto de salida.
 *  - Nodo (0x60 B): +0x0 T, enlaces A (+0x4), B (+0x10) y C (+0x1C) {dueño = el nodo, siguiente, anterior}, +0x28/+0x2C
 *    ángulos (s16 al azar; 0x1555 + (r·0x1555 >> 16)), +0x30 fase y +0x34 su paso (0xB6 + (r·0x16C >> 16)), +0x38..0x40
 *    punto de salida (origen + (u·+0x2A, 0, w·+0x28) con u, w = -1 + 2·r/65536), +0x44..0x4C posición, +0x50..0x58
 *    velocidad s·(sen a·sen b, -cos b, cos a·sen b) con s = d+0x24 + (d+0x28 - d+0x24)·r/65536, +0x5C = d+0x30 +
 *    (d+0x34 - d+0x30)·(r & 0xFFFF)/65536 (mullw, srawi/addze).
 *  - fn_800FEF38 (salida): acumulador += ritmo; mientras ≥ 1.0 (fcmpo: con NaN sigue), saca el último de C: posición =
 *    el punto de salida actual, el nuevo punto = el suyo, de C a B; acumulador -= 1.0.
 *  - fn_800FEE38 (vuelo): cada nodo de B, del último al primero: fase += paso, posición += velocidad (x y z por el seno
 *    de la fase, de la tabla lbl_8027703C) y, si su y es menor que el suelo (fn_80062090; fcmpo + bge: con NaN, no),
 *    de B a C.
 *  - fn_800FEFF0(T, msg): mensaje 1 → 0xF0 y 1; 0x800 sin el flag 0x200 con el id 0x3E9 → 0xF0 y 1. Sin mensaje y fuera
 *    de 0xF0/0xF1: en pausa (lbl_80222FB0, lha) o con fn_8004F460(0) ≠ 0, nada.
 *  - fn_800FE898(T): SLIB_M_Free de los nodos y TskFree(T).
 * El dibujo fn_800FECD8 (y sus fn_800FE8D8 y fn_800FEB00) sigue en stub (fn_8010197C tiene C desde T5.67): la lluvia vive y acaba bien, pero
 * no se dibuja. Los floats se copian palabra a palabra donde el asm hace lfs/stfs sin operar. */
#include "guest/ppcint.h"
extern u8 lbl_80213298[];       /* .data: fichero de cada escena (palabra; entradas de 8 B) */
extern const gf64 lbl_8027A108; /* 2^52 (u32 → doble) */
extern const gf32 lbl_8027A134; /* 0.0 */
extern const gf32 lbl_8027A138; /* -1.0 */
extern const gf32 lbl_8027A13C; /* 2.0 */
extern const gf32 lbl_8027A140; /* 65536.0 */
extern const gf32 lbl_8027A150; /* 1.0 */
extern const gf64 lbl_8027A158; /* 0.1 */
extern const gf32 lbl_8027A160; /* 65536/360 */
extern const gf32 lbl_8027A184; /* 3.0 */
s32 fn_8004F460(s32 x);         /* code_8004cfac.c */
f32 fn_80062090(void);          /* stage.c: y del suelo */
void fn_800FECD8(void* gobj, int pass); /* dibujo (stub) */
void fn_800FE898(void* data);
void fn_800FEE38(void* data);
void fn_800FEF38(void* data);
s32 fn_800FEFF0(void* data, int msg);
void* fn_800FF178(void* data);

#define RN_SIN(tb, a) (DP(gf32, (tb) + (((u32)(a) + 2u) & 0xFFFC))->v)
#define RN_COS(tb, a) (DP(gf32, (tb) + ((((u32)((s32)((u32)(a) + 2u) >> 2) + 0x1000u) << 2) & 0xFFFC))->v)

/* liberador de los datos de usuario del GObj de fn_800FF178: nodos (+0x3C) y la propia tarea */
void fn_800FE898(void* data) {
    SLIB_M_Free(GADDR(lbl_80222BA8), PTR(data, 0x3C));
    TskFree(data);
}

void fn_800FEF38(void* data) {
    u8* t = (u8*)data;
    u32 e;

    F32(t, 0x38) = PPC_FADDS(F32(t, 0x38), F32(t, 0x34));
    if (F32(t, 0x38) < lbl_8027A150.v) return;
    for (e = W32(t, 0x60); W32(DP(u8, e), 0x0) != 1; e = W32(DP(u8, e), 0x8)) {
        u8* q = PTR(DP(u8, e), 0x0);
        u32 nx, pv;

        W32(q, 0x44) = W32(t, 0x6C);
        W32(q, 0x48) = W32(t, 0x70);
        W32(q, 0x4C) = W32(t, 0x74);
        W32(t, 0x6C) = W32(q, 0x38);
        W32(t, 0x70) = W32(q, 0x3C);
        W32(t, 0x74) = W32(q, 0x40);
        /* de C (+0x1C) a B (+0x10, centinela T+0x4C); el asm lee los dos vecinos antes de escribir */
        nx = W32(q, 0x20);
        pv = W32(q, 0x24);
        W32(DP(u8, nx), 0x8) = pv;
        W32(DP(u8, pv), 0x4) = nx;
        DP(gu32, W32(t, 0x54) + 0x4)->v = GADDR(q) + 0x10;
        W32(q, 0x10) = GADDR(q);
        W32(q, 0x14) = GADDR(t) + 0x4C;
        W32(q, 0x18) = W32(t, 0x54);
        W32(t, 0x54) = GADDR(q) + 0x10;
        F32(t, 0x38) = PPC_FSUBS(F32(t, 0x38), lbl_8027A150.v);
        if (F32(t, 0x38) < lbl_8027A150.v) return;
    }
}

void fn_800FEE38(void* data) {
    u8* t = (u8*)data;
    u32 e;

    for (e = W32(t, 0x54); W32(DP(u8, e), 0x0) != 1; e = W32(DP(u8, e), 0x8)) {
        u8* q = PTR(DP(u8, e), 0x0);
        f32 s, vx, vy, vz, g;

        W32(q, 0x30) = W32(q, 0x30) + W32(q, 0x34);
        s = RN_SIN(lbl_8027703C.v, W32(q, 0x30));
        vy = F32(q, 0x54);
        vx = PPC_FMULS(F32(q, 0x50), s);
        vz = PPC_FMULS(F32(q, 0x58), s);
        F32(q, 0x44) = PPC_FADDS(F32(q, 0x44), vx);
        F32(q, 0x48) = PPC_FADDS(F32(q, 0x48), vy);
        F32(q, 0x4C) = PPC_FADDS(F32(q, 0x4C), vz);
        g = fn_80062090();
        if (F32(q, 0x48) < g) {
            /* de B (+0x10) a C (+0x1C, centinela T+0x58); el asm lee los dos vecinos antes de escribir */
            u32 nx = W32(q, 0x14);
            u32 pv = W32(q, 0x18);

            W32(DP(u8, nx), 0x8) = pv;
            W32(DP(u8, pv), 0x4) = nx;
            DP(gu32, W32(t, 0x60) + 0x4)->v = GADDR(q) + 0x1C;
            W32(q, 0x1C) = GADDR(q);
            W32(q, 0x20) = GADDR(t) + 0x58;
            W32(q, 0x24) = W32(t, 0x60);
            W32(t, 0x60) = GADDR(q) + 0x1C;
        }
    }
}

s32 fn_800FEFF0(void* data, int msg) {
    u8* t = (u8*)data;
    s32 s, i;

    if (msg != 0) {
        if (msg & 1) {
            S32(t, 0x4) = 0xF0;
            return 1;
        }
        if ((msg & 0x800) && !(W32(t, 0x0) & 0x200) && S32((u8*)&lbl_8022342C, 0x58) == 0x3E9) {
            S32(t, 0x4) = 0xF0;
            return 1;
        }
        return 0;
    }
    s = S32(t, 0x4);
    if (s >= 0xF2 || s < 0xF0) {
        if (lbl_80222FB0.value != 0) return 0;
        if (fn_8004F460(0) != 0) return 0;
    }
    switch (S32(t, 0x4)) {
    case 0:
        S32(t, 0x4) = 1;
        /* fallthrough */
    case 1:
        for (i = 0; i < S32(t, 0x68); i++) {
            fn_800FEF38(t);
            fn_800FEE38(t);
        }
        S32(t, 0x4) = 2;
        return 0;
    case 2:
        fn_800FEF38(t);
        fn_800FEE38(t);
        return 0;
    case 0xF0:
        S32(t, 0x4) = 0xF1;
        /* fallthrough */
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, W32(t, 0x8)));
        S32(t, 0x4) = -1; /* T ya está libre (TskFree del liberador del GObj); el asm escribe igual */
        return 1;
    default:
        return 0;
    }
}

/* (f32)(s32)r con r de HSD_Rand(): -1 + 2·r/65536 (fmuls, fdivs, fadds) */
static f32 rn_unit(void) {
    f32 r = (f32)(s32)HSD_Rand();

    return PPC_FADDS(lbl_8027A138.v, PPC_FDIVS(PPC_FMULS(lbl_8027A13C.v, r), lbl_8027A140.v));
}

void* fn_800FF178(void* data) {
    u8* d = (u8*)data;
    u8* t;
    u8* nd;
    void* fl;
    HSD_GObj* g;
    u32 size;
    s32 i;
    f32 lo, hi, span, u, w;

    if (!(lbl_802233A8.flags4 & 8)) return NULL;
    fl = fn_800710B0(DP(char, W32(lbl_80213298, (u32)((gs32*)((u8*)&lbl_802261D8 + 0x90))->v << 3)), 0x808);
    if (fl == NULL) return NULL;
    t = (u8*)fn_80015004(0x10, GFNP(fn_800FEFF0), 0x78);
    if (t == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_800FECD8), 0x19, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(fn_800FE898), t);
    memset(t, 0, 0x78);
    W32(t, 0x40) = 1;
    W32(t, 0x44) = GADDR(t) + 0x40;
    W32(t, 0x48) = GADDR(t) + 0x40;
    W32(t, 0x4C) = 1;
    W32(t, 0x50) = GADDR(t) + 0x4C;
    W32(t, 0x54) = GADDR(t) + 0x4C;
    W32(t, 0x58) = 1;
    W32(t, 0x5C) = GADDR(t) + 0x58;
    W32(t, 0x60) = GADDR(t) + 0x58;
    W32(t, 0x0) = W32(d, 0x0);
    W32(t, 0x4) = 0;
    W32(t, 0x8) = GADDR(g);
    W32(t, 0xC) = GADDR(fl);
    W32(t, 0x24) = W32(d, 0x4);
    W32(t, 0x30) = W32(d, 0x8);
    W32(t, 0x34) = W32(d, 0xC); /* lfs/stfs: copia de los bits */
    F32(t, 0x38) = lbl_8027A134.v;
    F32(t, 0x10) = PPC_FRSP(lbl_8027A158.v * (f64)(f32)S32(d, 0x10));
    F32(t, 0x14) = PPC_FRSP(lbl_8027A158.v * (f64)(f32)S32(d, 0x14));
    F32(t, 0x18) = PPC_FRSP(lbl_8027A158.v * (f64)(f32)S32(d, 0x18));
    S16(t, 0x28) = (s16)PPC_FCTIWZ(lbl_8027A158.v * (f64)(f32)S32(d, 0x1C));
    S16(t, 0x2A) = (s16)PPC_FCTIWZ(lbl_8027A158.v * (f64)(f32)S32(d, 0x20));
    lo = F32(d, 0x24);
    hi = F32(d, 0x28);
    S32(t, 0x64) = PPC_FCTIWZ(PPC_FMULS(lbl_8027A160.v, (f32)S32(d, 0x2C)));
    size = W32(t, 0x24) * 0x60;
    nd = (u8*)M_Alloc_Full(lbl_80222BA8, size);
    memset(nd, 0, size);
    span = PPC_FSUBS(hi, lo);
    W32(t, 0x3C) = GADDR(nd);
    for (i = 0; i < S32(t, 0x24); i++) {
        u8* q = nd;
        u32 a0, tb;
        f32 s, sa, sb;
        s32 base;

        /* enlace A (+0x4) al final de la lista de T+0x40 */
        W32(PTR(t, 0x48), 0x4) = GADDR(q) + 0x4;
        W32(q, 0x4) = GADDR(q);
        W32(q, 0x8) = GADDR(t) + 0x40;
        W32(q, 0xC) = W32(t, 0x48);
        W32(t, 0x48) = GADDR(q) + 0x4;
        /* enlace C (+0x1C) al final de la de T+0x58 (libres) */
        W32(PTR(t, 0x60), 0x4) = GADDR(q) + 0x1C;
        W32(q, 0x1C) = GADDR(q);
        W32(q, 0x20) = GADDR(t) + 0x58;
        W32(q, 0x24) = W32(t, 0x60);
        W32(t, 0x60) = GADDR(q) + 0x1C;
        W32(q, 0x0) = GADDR(t);
        nd += 0x60;
        base = S32(d, 0x30);
        {
            u32 r = HSD_Rand() & 0xFFFF;
            s32 m = (s32)((W32(d, 0x34) - (u32)base) * r);

            S32(q, 0x5C) = base + PPC_DIVW(m, 0x10000);
        }
        u = rn_unit();
        w = rn_unit();
        F32(q, 0x38) = PPC_FADDS(F32(t, 0x10), PPC_FMULS(u, (f32)U16(t, 0x2A)));
        F32(q, 0x3C) = PPC_FADDS(F32(t, 0x14), lbl_8027A134.v);
        F32(q, 0x40) = PPC_FADDS(F32(t, 0x18), PPC_FMULS(w, (f32)U16(t, 0x28)));
        S32(q, 0x28) = (s16)HSD_Rand();
        S32(q, 0x2C) = (s32)(((HSD_Rand() & 0xFFFF) * 0x1555) >> 16) + 0x1555;
        s = PPC_FADDS(lo, PPC_FDIVS(PPC_FMULS(span, (f32)(s32)HSD_Rand()), lbl_8027A140.v));
        a0 = W32(q, 0x28);
        tb = lbl_8027703C.v;
        sa = RN_SIN(tb, a0);
        sb = RN_SIN(tb, W32(q, 0x2C));
        F32(q, 0x50) = PPC_FMULS(PPC_FMULS(s, sa), sb);
        F32(q, 0x54) = PPC_FMULS(-s, RN_COS(lbl_8027703C.v, W32(q, 0x2C)));
        tb = lbl_8027703C.v;
        F32(q, 0x58) = PPC_FMULS(PPC_FMULS(s, RN_COS(tb, W32(q, 0x28))), RN_SIN(tb, W32(q, 0x2C)));
        S32(q, 0x34) = (s32)(((HSD_Rand() & 0xFFFF) * 0x16C) >> 16) + 0xB6;
    }
    u = rn_unit();
    w = rn_unit();
    F32(t, 0x6C) = PPC_FADDS(F32(t, 0x10), PPC_FMULS(u, (f32)U16(t, 0x2A)));
    F32(t, 0x70) = PPC_FADDS(F32(t, 0x14), lbl_8027A134.v);
    F32(t, 0x74) = PPC_FADDS(F32(t, 0x18), PPC_FMULS(w, (f32)U16(t, 0x28)));
    S32(t, 0x68) = PPC_FCTIWZ(PPC_FMULS(lbl_8027A184.v, PPC_FDIVS(F32(t, 0x14), hi)));
    return t;
}
#undef RN_SIN
#undef RN_COS
#undef U16

/* RKO (15/10/26 20:39) — T5.66: fn_801012F0 (4 llamadas como stub en la ejecución larga, desde la VM de seq6.c), su
 * tarea fn_80101168 con los pasos fn_80101088 y fn_80100F88, su liberador fn_8010094C y su dibujo fn_80100E28, desde
 * el asm. Gemelo de la lluvia de fn_800FF178 (T5.65, más arriba), con grupos de m partículas por nodo:
 *  - T (0x78 B, fn_80015004 con prioridad 0x10): como fn_800FF178 (+0x0 flags, +0x4 estado, +0x8 GObj, +0xC fichero
 *    lbl_80213298[GameCfg+0x90], +0x10..0x18 origen = 0.1·(f32)d+0x10..0x18, +0x24 nº de nodos (d+0x4), +0x28/+0x2A
 *    u16 = fctiwz(0.1·d+0x1C / d+0x20), +0x30 m (d+0x8), +0x34 ritmo (d+0xC, copia exacta), +0x38 acumulador, +0x3C
 *    nodos, centinelas +0x40 (A, todos), +0x4C (B, en vuelo) y +0x58 (C, libres), +0x64 = fctiwz(182.04·(f32)d+0x2C),
 *    +0x68 pasos iniciales = fctiwz(+0x14 / d+0x28) y +0x6C..0x74 siguiente punto de salida.
 *  - Nodo (0x30 B + m × 0x24): +0x0 T, enlaces A (+0x4), B (+0x10) y C (+0x1C), +0x28 índice de la partícula más baja
 *    (la de menor +0x1C bajo d+0x28 al crearla; fcmpo + bge), +0x2C partículas. Partícula: +0x0..0x8 punto de salida
 *    (origen + (u·+0x2A, 0, w·+0x28) con u, w = -1 + 2·r/65536), +0xC..0x14 posición, +0x18..0x20 velocidad (x, z =
 *    -k + 2k·r/65536 con k = 0.125·(d+0x24 + d+0x28); y = -(d+0x24 + (d+0x28 - d+0x24)·r/65536), con fneg).
 *  - fn_80101088 (salida): acumulador += ritmo; mientras ≥ 1.0 (fcmpo: con NaN sigue), saca el último nodo de C: cada
 *    partícula toma de posición el punto de salida de la anterior (la primera, el de T) y T se queda con el de la última;
 *    de C a B; acumulador -= 1.0.
 *  - fn_80100F88 (vuelo): cada nodo de B, del último al primero: posición += velocidad en todas sus partículas y, si la
 *    y de la más baja es menor que el suelo (fn_80062090; fcmpo + bge: con NaN, no), de B a C.
 *  - fn_80101168(T, msg): igual que fn_800FEFF0 con estos pasos.
 *  - fn_80100E28 (dibujo, pase 2 con estado ≥ 1): fn_8010197C(cámara, T) ≠ 0, fn_8004F460(0) = 0, bit 0 de
 *    MenuCursor+0x2E (lha) y sin el 8 de la escena (GameCfg+0x221C → +0x3C → +0x0): fn_80100C28, color lbl_80202AD0 (4
 *    B) y coordenadas lbl_80202AB0 (8 B) indexados, VAT 0, fn_8010098C, culling 2 y HSD_StateInvalidate(-1).
 * Seguían en stub fn_8010197C (en stub da 0: no se dibuja), fn_80100C28 y fn_8010098C (T5.67: ya con C). Los floats se
 * copian palabra a palabra donde el asm hace lfs/stfs sin operar. */
#define FD_U16(p, o) (((gu16*)((u8*)(p) + (o)))->v)
extern const gf32 lbl_8027A174;  /* 0.125 */
extern u8 lbl_80202AD0[];        /* .data: colores de fn_80100E28 */
extern u8 lbl_80202AB0[];        /* .data: coordenadas de textura de fn_80100E28 */
void GXSetArray(s32 attr, void* base, u8 stride);
void GXClearVtxDesc(void);
void GXSetVtxDesc(int attr, int type);
void GXSetVtxAttrFmt(int vtxfmt, int attr, int cnt, int type, u8 frac);
void GXSetCullMode(s32 mode);
void HSD_StateInvalidate(int mask);
s32 fn_8010197C(void* cobj, void* t);   /* visibilidad (C desde T5.67, al final) */
void fn_80100C28(void* cobj, void* t);  /* estado de GX (C desde T5.67, al final) */
void fn_8010098C(void* cobj, void* t);  /* dibujo (C desde T5.67, al final) */
void fn_8010094C(void* data);
void fn_80100E28(void* gobj, int pass);
void fn_80100F88(void* data);
void fn_80101088(void* data);
s32 fn_80101168(void* data, int msg);
void* fn_801012F0(void* data);

/* sacar el enlace l de su lista (el asm lee los dos vecinos antes de escribir) */
static void fd_unlink(u32 l) {
    u32 nx = DP(gu32, l + 0x4)->v;
    u32 pv = DP(gu32, l + 0x8)->v;

    DP(gu32, nx + 0x8)->v = pv;
    DP(gu32, pv + 0x4)->v = nx;
}

/* enlace l (dueño o) al final de la lista con centinela en T+h (el anterior del centinela se relee) */
static void fd_append(u8* t, u32 h, u32 l, u32 o) {
    DP(gu32, W32(t, h + 0x8) + 0x4)->v = l;
    DP(gu32, l)->v = o;
    DP(gu32, l + 0x4)->v = GADDR(t) + h;
    DP(gu32, l + 0x8)->v = W32(t, h + 0x8);
    W32(t, h + 0x8) = l;
}

void fn_8010094C(void* data) {
    SLIB_M_Free(GADDR(lbl_80222BA8), PTR(data, 0x3C));
    TskFree(data);
}

void fn_80100E28(void* gobj, int pass) {
    u32 ta = W32(gobj, 0x2C);
    void* cobj = HSD_CObjGetCurrent();
    u8* t;

    if ((u32)pass != 2) return;
    t = DP(u8, ta);
    if (S32(t, 0x4) < 1) return;
    if (fn_8010197C(cobj, t) == 0) return;
    if (fn_8004F460(0) != 0) return;
    if (!(S16((u8*)&lbl_802233A8, 0x2E) & 1)) return;
    if (W32(PTR(DP(u8, lbl_802261D8.sceneWork), 0x3C), 0x0) & 8) return;
    fn_80100C28(cobj, t);
    GXSetArray(0xB, (void*)lbl_80202AD0, 4);
    GXSetArray(0xD, (void*)lbl_80202AB0, 8);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 2);
    GXSetVtxDesc(0xD, 2);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    fn_8010098C(cobj, t);
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}

void fn_80100F88(void* data) {
    u8* t = (u8*)data;
    u32 e;

    for (e = W32(t, 0x54); W32(DP(u8, e), 0x0) != 1; e = W32(DP(u8, e), 0x8)) {
        u8* q = PTR(DP(u8, e), 0x0);
        s32 j;
        f32 y;

        for (j = 0; j < S32(t, 0x30); j++) {
            u8* s = DP(u8, W32(q, 0x2C) + (u32)j * 0x24);

            F32(s, 0xC) = PPC_FADDS(F32(s, 0xC), F32(s, 0x18));
            F32(s, 0x10) = PPC_FADDS(F32(s, 0x10), F32(s, 0x1C));
            F32(s, 0x14) = PPC_FADDS(F32(s, 0x14), F32(s, 0x20));
        }
        y = fn_80062090();
        if (F32(DP(u8, W32(q, 0x2C) + W32(q, 0x28) * 0x24), 0x10) < y) {
            fd_unlink(GADDR(q) + 0x10);
            fd_append(t, 0x58, GADDR(q) + 0x1C, GADDR(q));
        }
    }
}

void fn_80101088(void* data) {
    u8* t = (u8*)data;
    u32 e;

    F32(t, 0x38) = PPC_FADDS(F32(t, 0x38), F32(t, 0x34));
    if (F32(t, 0x38) < lbl_8027A150.v) return;
    for (e = W32(t, 0x60); W32(DP(u8, e), 0x0) != 1; e = W32(DP(u8, e), 0x8)) {
        u8* q = PTR(DP(u8, e), 0x0);
        s32 j;

        for (j = 0; j < S32(t, 0x30); j++) {
            u8* s = DP(u8, W32(q, 0x2C) + (u32)j * 0x24);

            W32(s, 0xC) = W32(t, 0x6C); /* lfs/stfs: copias de los bits */
            W32(s, 0x10) = W32(t, 0x70);
            W32(s, 0x14) = W32(t, 0x74);
            W32(t, 0x6C) = W32(s, 0x0);
            W32(t, 0x70) = W32(s, 0x4);
            W32(t, 0x74) = W32(s, 0x8);
        }
        fd_unlink(GADDR(q) + 0x1C);
        fd_append(t, 0x4C, GADDR(q) + 0x10, GADDR(q));
        F32(t, 0x38) = PPC_FSUBS(F32(t, 0x38), lbl_8027A150.v);
        if (F32(t, 0x38) < lbl_8027A150.v) return;
    }
}

s32 fn_80101168(void* data, int msg) {
    u8* t = (u8*)data;
    s32 i, s;

    if (msg != 0) {
        if (msg & 1) {
            S32(t, 0x4) = 0xF0;
            return 1;
        }
        if ((msg & 0x800) && !(W32(t, 0x0) & 0x200) && S32((u8*)&lbl_8022342C, 0x58) == 0x3E9) {
            S32(t, 0x4) = 0xF0;
            return 1;
        }
        return 0;
    }
    s = S32(t, 0x4);
    if (s >= 0xF2 || s < 0xF0) {
        if (lbl_80222FB0.value != 0) return 0;
        if (fn_8004F460(0) != 0) return 0;
    }
    switch (S32(t, 0x4)) {
    case 0:
        S32(t, 0x4) = 1;
        /* fallthrough */
    case 1:
        for (i = 0; i < S32(t, 0x68); i++) {
            fn_80101088(t);
            fn_80100F88(t);
        }
        S32(t, 0x4) = 2;
        return 0;
    case 2:
        fn_80101088(t);
        fn_80100F88(t);
        return 0;
    case 0xF0:
        S32(t, 0x4) = 0xF1;
        /* fallthrough */
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, W32(t, 0x8)));
        S32(t, 0x4) = -1; /* T ya está libre (TskFree del liberador del GObj); el asm escribe igual */
        return 1;
    default:
        return 0;
    }
}

void* fn_801012F0(void* data) {
    u8* d = (u8*)data;
    u8* t;
    void* fl;
    HSD_GObj* g;
    u32 size, a;
    s32 i, j;
    f32 lo, hi, k, k2, nk, span, u, w;

    if (!(lbl_802233A8.flags4 & 8)) return NULL;
    fl = fn_800710B0(DP(char, W32(lbl_80213298, (u32)((gs32*)((u8*)&lbl_802261D8 + 0x90))->v << 3)), 0x808);
    if (fl == NULL) return NULL;
    t = (u8*)fn_80015004(0x10, GFNP(fn_80101168), 0x78);
    if (t == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_80100E28), 0x19, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(fn_8010094C), t);
    memset(t, 0, 0x78);
    W32(t, 0x40) = 1;
    W32(t, 0x44) = GADDR(t) + 0x40;
    W32(t, 0x48) = GADDR(t) + 0x40;
    W32(t, 0x4C) = 1;
    W32(t, 0x50) = GADDR(t) + 0x4C;
    W32(t, 0x54) = GADDR(t) + 0x4C;
    W32(t, 0x58) = 1;
    W32(t, 0x5C) = GADDR(t) + 0x58;
    W32(t, 0x60) = GADDR(t) + 0x58;
    W32(t, 0x0) = W32(d, 0x0);
    W32(t, 0x4) = 0;
    W32(t, 0x8) = GADDR(g);
    W32(t, 0xC) = GADDR(fl);
    W32(t, 0x24) = W32(d, 0x4);
    W32(t, 0x30) = W32(d, 0x8);
    W32(t, 0x34) = W32(d, 0xC); /* lfs/stfs: copia de los bits */
    F32(t, 0x38) = lbl_8027A134.v;
    F32(t, 0x10) = PPC_FRSP(lbl_8027A158.v * (f64)(f32)S32(d, 0x10));
    F32(t, 0x14) = PPC_FRSP(lbl_8027A158.v * (f64)(f32)S32(d, 0x14));
    F32(t, 0x18) = PPC_FRSP(lbl_8027A158.v * (f64)(f32)S32(d, 0x18));
    S16(t, 0x28) = (s16)PPC_FCTIWZ(lbl_8027A158.v * (f64)(f32)S32(d, 0x1C));
    S16(t, 0x2A) = (s16)PPC_FCTIWZ(lbl_8027A158.v * (f64)(f32)S32(d, 0x20));
    S32(t, 0x64) = PPC_FCTIWZ(PPC_FMULS(lbl_8027A160.v, (f32)S32(d, 0x2C)));
    size = W32(t, 0x24) * (W32(t, 0x30) * 0x24 + 0x30);
    a = GADDR(M_Alloc_Full(lbl_80222BA8, size));
    memset(DP(void, a), 0, size);
    W32(t, 0x3C) = a;
    lo = F32(d, 0x24);
    hi = F32(d, 0x28);
    k = PPC_FMULS(PPC_FADDS(lo, hi), lbl_8027A174.v);
    span = PPC_FSUBS(hi, lo);
    k2 = PPC_FADDS(k, k);
    nk = -k;
    for (i = 0; i < S32(t, 0x24); i++) {
        u8* q = DP(u8, a);
        f32 low = hi;

        fd_append(t, 0x40, a + 0x4, a);
        fd_append(t, 0x58, a + 0x1C, a);
        W32(q, 0x0) = GADDR(t);
        W32(q, 0x2C) = a + 0x30;
        a = a + 0x30 + W32(t, 0x30) * 0x24;
        for (j = 0; j < S32(t, 0x30); j++) {
            u8* s = DP(u8, W32(q, 0x2C) + (u32)j * 0x24);

            u = rn_unit();
            w = rn_unit();
            F32(s, 0x0) = PPC_FADDS(F32(t, 0x10), PPC_FMULS(u, (f32)FD_U16(t, 0x2A)));
            F32(s, 0x4) = PPC_FADDS(F32(t, 0x14), lbl_8027A134.v);
            F32(s, 0x8) = PPC_FADDS(F32(t, 0x18), PPC_FMULS(w, (f32)FD_U16(t, 0x28)));
            F32(s, 0x18) = PPC_FADDS(nk, PPC_FDIVS(PPC_FMULS(k2, (f32)(s32)HSD_Rand()), lbl_8027A140.v));
            F32(s, 0x1C) = PPC_FADDS(lo, PPC_FDIVS(PPC_FMULS(span, (f32)(s32)HSD_Rand()), lbl_8027A140.v));
            F32(s, 0x20) = PPC_FADDS(nk, PPC_FDIVS(PPC_FMULS(k2, (f32)(s32)HSD_Rand()), lbl_8027A140.v));
            if (F32(s, 0x1C) < low) {
                S32(q, 0x28) = j;
                low = F32(s, 0x1C);
            }
            F32(s, 0x1C) = -F32(s, 0x1C);
        }
    }
    u = rn_unit();
    w = rn_unit();
    F32(t, 0x6C) = PPC_FADDS(F32(t, 0x10), PPC_FMULS(u, (f32)FD_U16(t, 0x2A)));
    F32(t, 0x70) = PPC_FADDS(F32(t, 0x14), lbl_8027A134.v);
    F32(t, 0x74) = PPC_FADDS(F32(t, 0x18), PPC_FMULS(w, (f32)FD_U16(t, 0x28)));
    S32(t, 0x68) = PPC_FCTIWZ(PPC_FDIVS(F32(t, 0x14), hi));
    return t;
}

/* RKO (15/10/26 20:47) — T5.66: fn_800FC160 (1 llamada como stub en la ejecución larga, desde la VM de seq6.c), su
 * tarea fn_800FBFD8 con los pasos fn_800FBBF4 y fn_800FBA1C, su liberador fn_800FB3A0 y su dibujo fn_800FB8E0, desde
 * el asm. Otro gemelo de la lluvia de fn_800FF178, con grupos de m partículas animadas por interpoladores
 * (code_800d9434.c) que salen alrededor de la cámara:
 *  - T (0x78 B): como fn_801012F0 (+0x64 = fctiwz(182.04·(f32)d+0x24)), y +0x68 = pasos iniciales elegidos al azar
 *    entre M/2 y M (M = la suma más alta de las tres duraciones de un nodo; ver abajo).
 *  - Nodo (0x70 B + m × 0x40): +0x0 T, enlaces A (+0x4), B (+0x10) y C (+0x1C), +0x28 (u16) la partícula más lenta
 *    (la de mayor suma de duraciones; la 0 si ninguna supera a la anterior), +0x2C partículas, +0x30 (u8) = 0, +0x34
 *    las 4 esquinas de fn_800E3D88 con ancho d+0x28..0x2C y alto d+0x30..0x34 al azar, +0x64..0x6C = 1.0.
 *    Partícula: +0x0..0x8 posición, +0xC..0x14 velocidad, +0x18 rapidez (d+0x38..0x3C al azar), +0x1C (u8) fase de
 *    0 a 3, +0x20 escala inicial (0.0) y +0x24 final (d+0x40..0x44 al azar), +0x28/+0x2A/+0x2C (u16) duraciones de las
 *    fases (d+0x48..0x4C, +0x50..0x54, +0x58..0x5C: base + (tope - base)·(r & 0xFFFF)/65536 con mullw y srawi/addze),
 *    +0x30 interpolador.
 *  - fn_800FBBF4 (salida): acumulador += ritmo; si llega a 1.0 (fcmpo: con NaN sigue), el origen se recoloca delante
 *    de la cámara (a = MATH_atan2(cámara − objetivo en x, en z) con la cámara en GameCfg+0x221C → +0x3C (+0x88/+0x98/
 *    +0xA8) y el objetivo en → +0x40 (+0xE4..0xEC): x = cámara + +0x6C·sen a, y = +0x70, z = cámara + +0x74·cos a,
 *    fmadds) y, mientras queden ≥ 1.0, saca el último nodo de C: cada partícula nace en el origen más un desplazamiento
 *    lateral (u·+0x2A·(arriba × dir), 0, w·+0x28·(arriba × dir).z; dir = el origen normalizado, y si su módulo es 0.0
 *    se le suma 1e-5 en x antes) colocado por fn_800E3E58 con el ángulo de la cámara 0 (fn_8001D6E8(0)), velocidad
 *    rapidez·(sen, 0, cos) de a + 0x8000, fase 0 e interpolador de escala hacia +0x24 en +0x28 frames; de C a B y
 *    acumulador -= 1.0.
 *  - fn_800FBA1C (vida): cada nodo de B, del último al primero: posición += velocidad, paso del interpolador
 *    (fn_800E36AC a +0x20) y, al acabar (bit 0 de +0x30), siguiente fase: 0 → 1 con interpolador hacia +0x24 en +0x2A
 *    frames, 1 → 2 hacia 0.0 en +0x2C, 2 → 3. Cuando la partícula más lenta llega a 3, todas vuelven a 0 y el nodo pasa
 *    de B a C.
 *  - fn_800FBFD8(T, msg) y fn_800FB3A0(T): como fn_800FEFF0 y fn_800FE898. fn_800FB8E0 (dibujo, pase 2 con estado ≥
 *    1, fn_8004F460(0) = 0, bit 0 de MenuCursor+0x2E y sin el 8 de la escena): fn_800FB6E0, coordenadas lbl_80202B80
 *    (8 B), VAT 0, fn_800FB3E0, culling 2 y HSD_StateInvalidate(-1); fn_800FB6E0 y fn_800FB3E0 (FIFO de GX) seguían en
 *    stub (T5.67: ya con C).
 * El asm de fn_800FC160 compara con r30 sin iniciarlo (la suma más alta empieza con el r30 del llamador): solo importa
 * si T+0x24 o T+0x30 son 0 (nadie la fija y queda tal cual). El port usa 0, como el arnés de ppcdiff. */
#define FC_U16(p, o) (((gu16*)((u8*)(p) + (o)))->v)
#define FC_SIN(tb, a) (DP(gf32, (tb) + (((u32)(a) + 2u) & 0xFFFC))->v)
#define FC_COS(tb, a) (DP(gf32, (tb) + ((((u32)((s32)((u32)(a) + 2u) >> 2) + 0x1000u) << 2) & 0xFFFC))->v)
extern const gf32 lbl_8027A170;  /* 1e-5 */
extern u8 lbl_80202B80[];        /* .data: coordenadas de textura de fn_800FB8E0 */
f32 PSVECMag(const void* v);
void PSVECCrossProduct(const void* a, const void* b, void* d);
s32 MATH_atan2(f32 y, f32 x);
s32 fn_8001D6E8(s32 i);                 /* camera.c: ángulo de la cámara i */
void fn_800FB6E0(void* cobj, void* t);  /* estado de GX (C desde T5.67, al final) */
void fn_800FB3E0(void* cobj, void* t);  /* dibujo (C desde T5.67, al final) */
void fn_800FB3A0(void* data);
void fn_800FB8E0(void* gobj, int pass);
void fn_800FBA1C(void* data);
void fn_800FBBF4(void* data);
s32 fn_800FBFD8(void* data, int msg);
void* fn_800FC160(void* data);

void fn_800FB3A0(void* data) {
    SLIB_M_Free(GADDR(lbl_80222BA8), PTR(data, 0x3C));
    TskFree(data);
}

void fn_800FB8E0(void* gobj, int pass) {
    u32 ta = W32(gobj, 0x2C);
    void* cobj = HSD_CObjGetCurrent();
    u8* t;

    if ((u32)pass != 2) return;
    t = DP(u8, ta);
    if (S32(t, 0x4) < 1) return;
    if (fn_8004F460(0) != 0) return;
    if (!(S16((u8*)&lbl_802233A8, 0x2E) & 1)) return;
    if (W32(PTR(DP(u8, lbl_802261D8.sceneWork), 0x3C), 0x0) & 8) return;
    fn_800FB6E0(cobj, t);
    GXSetArray(0xD, (void*)lbl_80202B80, 8);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 2);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    fn_800FB3E0(cobj, t);
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}

void fn_800FBA1C(void* data) {
    u8* t = (u8*)data;
    u32 e;

    for (e = W32(t, 0x54); W32(DP(u8, e), 0x0) != 1; e = W32(DP(u8, e), 0x8)) {
        u8* q = PTR(DP(u8, e), 0x0);
        s32 j;

        for (j = 0; j < S32(t, 0x30); j++) {
            u8* s = DP(u8, W32(q, 0x2C) + ((u32)j << 6));
            u8 k;

            F32(s, 0x0) = PPC_FADDS(F32(s, 0x0), F32(s, 0xC));
            F32(s, 0x4) = PPC_FADDS(F32(s, 0x4), F32(s, 0x10));
            F32(s, 0x8) = PPC_FADDS(F32(s, 0x8), F32(s, 0x14));
            fn_800E36AC(s + 0x20, s + 0x30);
            k = B8(s, 0x1C);
            switch (k) {
            case 0:
                if (W32(s, 0x30) & 1) {
                    B8(s, 0x1C) = (u8)(k + 1);
                    fn_800E3888(s + 0x30, 2, F32(s, 0x20), F32(s, 0x24), FC_U16(s, 0x28 + ((u32)B8(s, 0x1C) << 1)));
                }
                break;
            case 1:
                if (W32(s, 0x30) & 1) {
                    B8(s, 0x1C) = (u8)(k + 1);
                    fn_800E3888(s + 0x30, 2, F32(s, 0x20), lbl_8027A134.v, FC_U16(s, 0x28 + ((u32)B8(s, 0x1C) << 1)));
                }
                break;
            case 2:
                if (W32(s, 0x30) & 1) B8(s, 0x1C) = (u8)(k + 1);
                break;
            default:
                break;
            }
        }
        if (B8(PTR(q, 0x2C), ((u32)FC_U16(q, 0x28) << 6) + 0x1C) == 3) {
            for (j = 0; j < S32(t, 0x30); j++) B8(PTR(q, 0x2C), ((u32)j << 6) + 0x1C) = 0;
            fd_unlink(GADDR(q) + 0x10);
            fd_append(t, 0x58, GADDR(q) + 0x1C, GADDR(q));
        }
    }
}

void fn_800FBBF4(void* data) {
    u8* t = (u8*)data;
    gf32 up[3];         /* sp+0x14: primero la posición de la cámara; luego (0, 1, 0) */
    gf32 dir[3];        /* sp+0x8 */
    gf32 cr[3];         /* sp+0x20 */
    gf32 off[3];        /* sp+0x2C */
    u8* sw;
    u8* c0;
    u8* c1;
    s32 a;
    u32 e;
    f32 camx, camz;

    F32(t, 0x38) = PPC_FADDS(F32(t, 0x38), F32(t, 0x34));
    if (F32(t, 0x38) < lbl_8027A150.v) return;
    sw = DP(u8, lbl_802261D8.sceneWork);
    c0 = PTR(sw, 0x3C);
    camx = F32(c0, 0x88);
    camz = F32(c0, 0xA8);
    c1 = PTR(sw, 0x40);
    a = (s16)MATH_atan2(PPC_FSUBS(camx, F32(c1, 0xE4)), PPC_FSUBS(camz, F32(c1, 0xEC)));
    F32(t, 0x10) = PPC_FMADDS(F32(t, 0x6C), FC_SIN(lbl_8027703C.v, a), camx);
    W32(t, 0x14) = W32(t, 0x70); /* lfs/stfs: copia de los bits */
    F32(t, 0x18) = PPC_FMADDS(F32(t, 0x74), FC_COS(lbl_8027703C.v, a), camz);
    for (e = W32(t, 0x60); W32(DP(u8, e), 0x0) != 1; e = W32(DP(u8, e), 0x8)) {
        u8* q = PTR(DP(u8, e), 0x0);
        s32 j;

        for (j = 0; j < S32(t, 0x30); j++) {
            u8* s = DP(u8, W32(q, 0x2C) + ((u32)j << 6));
            f32 m, k, a1, a2;

            up[0].v = lbl_8027A134.v;
            up[1].v = lbl_8027A150.v;
            up[2].v = lbl_8027A134.v;
            m = PSVECMag(t + 0x10);
            if (lbl_8027A134.v == m) {
                F32(t, 0x10) = PPC_FADDS(F32(t, 0x10), lbl_8027A170.v);
                m = PSVECMag(t + 0x10);
            }
            k = PPC_FDIVS(lbl_8027A150.v, m);
            dir[0].v = PPC_FMULS(F32(t, 0x10), k);
            dir[1].v = PPC_FMULS(F32(t, 0x14), k);
            dir[2].v = PPC_FMULS(F32(t, 0x18), k);
            PSVECCrossProduct((void*)up, (void*)dir, (void*)cr);
            a1 = rn_unit();
            off[1].v = lbl_8027A134.v;
            a2 = rn_unit();
            off[0].v = PPC_FMULS(a1, PPC_FMULS((f32)FC_U16(t, 0x2A), cr[0].v));
            off[2].v = PPC_FMULS(a2, PPC_FMULS((f32)FC_U16(t, 0x28), cr[2].v));
            fn_800E3E58(s, t + 0x10, fn_8001D6E8(0), (void*)off);
            F32(s, 0xC) = PPC_FMULS(F32(s, 0x18), FC_SIN(lbl_8027703C.v, a + 0x8000));
            F32(s, 0x10) = lbl_8027A134.v;
            F32(s, 0x14) = PPC_FMULS(F32(s, 0x18), FC_COS(lbl_8027703C.v, a + 0x8000));
            B8(s, 0x1C) = 0;
            fn_800E3888(s + 0x30, 2, F32(s, 0x20), F32(s, 0x24), FC_U16(s, 0x28 + ((u32)B8(s, 0x1C) << 1)));
        }
        fd_unlink(GADDR(q) + 0x1C);
        fd_append(t, 0x4C, GADDR(q) + 0x10, GADDR(q));
        F32(t, 0x38) = PPC_FSUBS(F32(t, 0x38), lbl_8027A150.v);
        if (F32(t, 0x38) < lbl_8027A150.v) return;
    }
}

s32 fn_800FBFD8(void* data, int msg) {
    u8* t = (u8*)data;
    s32 i, s;

    if (msg != 0) {
        if (msg & 1) {
            S32(t, 0x4) = 0xF0;
            return 1;
        }
        if ((msg & 0x800) && !(W32(t, 0x0) & 0x200) && S32((u8*)&lbl_8022342C, 0x58) == 0x3E9) {
            S32(t, 0x4) = 0xF0;
            return 1;
        }
        return 0;
    }
    s = S32(t, 0x4);
    if (s >= 0xF2 || s < 0xF0) {
        if (lbl_80222FB0.value != 0) return 0;
        if (fn_8004F460(0) != 0) return 0;
    }
    switch (S32(t, 0x4)) {
    case 0:
        S32(t, 0x4) = 1;
        /* fallthrough */
    case 1:
        for (i = 0; i < S32(t, 0x68); i++) {
            fn_800FBBF4(t);
            fn_800FBA1C(t);
        }
        S32(t, 0x4) = 2;
        return 0;
    case 2:
        fn_800FBBF4(t);
        fn_800FBA1C(t);
        return 0;
    case 0xF0:
        S32(t, 0x4) = 0xF1;
        /* fallthrough */
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, W32(t, 0x8)));
        S32(t, 0x4) = -1; /* T ya está libre (TskFree del liberador del GObj); el asm escribe igual */
        return 1;
    default:
        return 0;
    }
}

/* base + (tope - base)·(r & 0xFFFF)/65536 en 32 bits (mullw, srawi + addze) */
static s32 fc_rand_range(s32 base, s32 top) {
    u32 r = HSD_Rand() & 0xFFFF;

    return base + PPC_DIVW((s32)(((u32)top - (u32)base) * r), 0x10000);
}

void* fn_800FC160(void* data) {
    u8* d = (u8*)data;
    u8* t;
    void* fl;
    HSD_GObj* g;
    u32 size, a;
    s32 i, j, best, half;

    if (!(lbl_802233A8.flags4 & 8)) return NULL;
    fl = fn_800710B0(DP(char, W32(lbl_80213298, (u32)((gs32*)((u8*)&lbl_802261D8 + 0x90))->v << 3)), 0x808);
    if (fl == NULL) return NULL;
    t = (u8*)fn_80015004(0x10, GFNP(fn_800FBFD8), 0x78);
    if (t == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_800FB8E0), 0x19, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(fn_800FB3A0), t);
    memset(t, 0, 0x78);
    W32(t, 0x40) = 1;
    W32(t, 0x44) = GADDR(t) + 0x40;
    W32(t, 0x48) = GADDR(t) + 0x40;
    W32(t, 0x4C) = 1;
    W32(t, 0x50) = GADDR(t) + 0x4C;
    W32(t, 0x54) = GADDR(t) + 0x4C;
    W32(t, 0x58) = 1;
    W32(t, 0x5C) = GADDR(t) + 0x58;
    W32(t, 0x60) = GADDR(t) + 0x58;
    W32(t, 0x0) = W32(d, 0x0);
    W32(t, 0x4) = 0;
    W32(t, 0x8) = GADDR(g);
    W32(t, 0xC) = GADDR(fl);
    W32(t, 0x24) = W32(d, 0x4);
    W32(t, 0x30) = W32(d, 0x8);
    W32(t, 0x34) = W32(d, 0xC); /* lfs/stfs: copia de los bits */
    F32(t, 0x38) = lbl_8027A134.v;
    F32(t, 0x10) = PPC_FRSP(lbl_8027A158.v * (f64)(f32)S32(d, 0x10));
    F32(t, 0x14) = PPC_FRSP(lbl_8027A158.v * (f64)(f32)S32(d, 0x14));
    F32(t, 0x18) = PPC_FRSP(lbl_8027A158.v * (f64)(f32)S32(d, 0x18));
    S16(t, 0x28) = (s16)PPC_FCTIWZ(lbl_8027A158.v * (f64)(f32)S32(d, 0x1C));
    S16(t, 0x2A) = (s16)PPC_FCTIWZ(lbl_8027A158.v * (f64)(f32)S32(d, 0x20));
    S32(t, 0x64) = PPC_FCTIWZ(PPC_FMULS(lbl_8027A160.v, (f32)S32(d, 0x24)));
    size = W32(t, 0x24) * ((W32(t, 0x30) << 6) + 0x70);
    a = GADDR(M_Alloc_Full(lbl_80222BA8, size));
    memset(DP(void, a), 0, size);
    W32(t, 0x3C) = a;
    best = 0; /* r30 sin iniciar en el asm (ver arriba) */
    for (i = 0; i < S32(t, 0x24); i++) {
        u8* q = DP(u8, a);
        f32 w0, h0, x;

        fd_append(t, 0x40, a + 0x4, a);
        fd_append(t, 0x58, a + 0x1C, a);
        W32(q, 0x0) = GADDR(t);
        B8(q, 0x30) = 0;
        w0 = F32(d, 0x28);
        x = (f32)(s32)HSD_Rand();
        w0 = PPC_FADDS(w0, PPC_FDIVS(PPC_FMULS(PPC_FSUBS(F32(d, 0x2C), w0), x), lbl_8027A140.v));
        h0 = F32(d, 0x30);
        x = (f32)(s32)HSD_Rand();
        h0 = PPC_FADDS(h0, PPC_FDIVS(PPC_FMULS(PPC_FSUBS(F32(d, 0x34), h0), x), lbl_8027A140.v));
        fn_800E3D88(q + 0x34, w0, h0);
        F32(q, 0x64) = lbl_8027A150.v;
        F32(q, 0x68) = lbl_8027A150.v;
        F32(q, 0x6C) = lbl_8027A150.v;
        W32(q, 0x2C) = a + 0x70;
        a = a + 0x70 + (W32(t, 0x30) << 6);
        for (j = 0; j < S32(t, 0x30); j++) {
            u8* s = DP(u8, W32(q, 0x2C) + ((u32)j << 6));
            f32 lo;
            s32 sum;

            lo = F32(d, 0x38);
            x = (f32)(s32)HSD_Rand();
            F32(s, 0x18) = PPC_FADDS(lo, PPC_FDIVS(PPC_FMULS(PPC_FSUBS(F32(d, 0x3C), lo), x), lbl_8027A140.v));
            B8(s, 0x1C) = 0;
            F32(s, 0x20) = lbl_8027A134.v;
            lo = F32(d, 0x40);
            x = (f32)(s32)HSD_Rand();
            F32(s, 0x24) = PPC_FADDS(lo, PPC_FDIVS(PPC_FMULS(PPC_FSUBS(F32(d, 0x44), lo), x), lbl_8027A140.v));
            S16(s, 0x28) = (s16)fc_rand_range(S32(d, 0x48), S32(d, 0x4C));
            S16(s, 0x2A) = (s16)fc_rand_range(S32(d, 0x50), S32(d, 0x54));
            S16(s, 0x2C) = (s16)fc_rand_range(S32(d, 0x58), S32(d, 0x5C));
            sum = (s32)((u32)FC_U16(s, 0x28) + ((u32)FC_U16(s, 0x2A) + (u32)FC_U16(s, 0x2C)));
            if (sum > best || j == 0) {
                S16(q, 0x28) = (s16)j;
                best = sum;
            }
        }
    }
    W32(t, 0x6C) = W32(t, 0x10); /* lfs/stfs: copias de los bits */
    W32(t, 0x70) = W32(t, 0x14);
    W32(t, 0x74) = W32(t, 0x18);
    half = best / 2;
    S32(t, 0x68) = half + PPC_DIVW((s32)((u32)(best - half) * (HSD_Rand() & 0xFFFF)), 0x10000);
    return t;
}
#undef FD_U16
#undef FC_U16
#undef FC_SIN
#undef FC_COS

/* RKO (16/10/26 14:47) — T5.67: frontera híbrida de esta TU, desde el asm:
 *  - fn_8010197C(cámara, T): ¿se ve la lluvia de T? (dibujo de fn_80100E28 y de la de fn_800FECD8). 1 si +0x64 < 0 (sin
 *    recorte); si no, con la cámara de la escena (GameCfg+0x221C → +0x3C, posición en +0x88/+0x98/+0xA8) y el ángulo
 *    d = (s16)(MATH_atan2(T − cámara en x, en z) − fn_8001D6E8(0)): 1 si |d| ≥ +0x64; si no, 0 solo si el ojo del CObj
 *    (+0x24, +0xC/+0x14) está más cerca de la cámara en el plano xz que el origen de T (+0x10/+0x18) (fcmpo + bge:
 *    con NaN, 1). Los vectores van a PSVECMag con y = 0.0 (el asm calcula la y y la pisa).
 *  - fn_80100C28 y fn_800FB6E0 (estado de GX de las lluvias de fn_80100E28 y fn_800FB8E0): como fn_80101EC8, con la
 *    textura del fichero de T (+0xC, su +0x4; índices 0) y sus colores; al final, la niebla de la escena (fn_80066ECC) o
 *    ninguna (fog_disable).
 *  - fn_8010098C y fn_800FB3E0 (los cuadros): la matriz que gira hacia la cámara de fn_80101B08 (x por (−ángulo vertical
 *    + 2) >> 2 e y por (0x8000 − ángulo horizontal + 2) >> 2 del vector ojo − objetivo del CObj) y, por cada nodo de la
 *    lista B (+0x54, del último al primero, siguiente en +0x8), un GXBegin de 4·m vértices (+0x30) con cuatro por
 *    partícula: posición ± las dos esquinas giradas. fn_8010098C: partículas de 0x24 B (posición en +0xC), esquinas
 *    (−0.25, 0.25, 0) y (0.25, 0.25, 0), color y uv por índice (k, k). fn_800FB3E0: partículas de 0x40 B (posición en
 *    +0x0, alfa = fctiwz(+0x20)), esquinas del nodo (+0x34 y +0x40, giradas para cada partícula; las de antes del bucle,
 *    (−1, 1, 0) y (1, 1, 0), se pisan), color directo (FF, FF, FF, alfa) y uv por índice k. Sumas y restas con frA del
 *    asm (PPC_FADDS/PPC_FSUBS); la FIFO va a eft_fifo_* (sin efecto hasta F7).
 *  - fn_800F8CD4 (0x2A/1D de la VM, seq12.c): como EFT_SeqTskSet, pero cada pila toma el propio modelo
 *    (fn_8006BE8C(modelo, 0): el modelo si no está reservado) y no inicia sus huecos.
 * RKO (24/10/26 20:37) — T7.10 (R): desfasado: desde T7.7 los eft_fifo_* llaman a gxfifo_* y escriben la FIFO del port
 * (include/guest/gxfifo.h), que leen gxdec, el volcado .dff (SCON4_GXFIFO_DFF) y dffview; ya no van «sin efecto». */
extern const GXColor lbl_8027A0C4; /* 0x80808040 */
extern const GXColor lbl_8027A0C8; /* 0xFFFFFFFF */
extern const GXColor lbl_8027A0EC; /* 0x80808080 */
extern const GXColor lbl_8027A0F0; /* 0xFFFFFFFF */
extern const gf32 lbl_8027A180;    /* 0.25 */
extern const gf32 lbl_8027A194;    /* -0.25 */
void fn_80066ECC(void);            /* model1.c: niebla de la escena (o ninguna) */
void* fn_800F8CD4(void* model, void* data, s32 n1, s32 n2, s32 prio);

/* seno de la tabla lbl_8027703C para el ángulo a (0x4000 por vuelta; rlwinm 2,16,29) */
#define RN_SIN(a) (DP(gf32, lbl_8027703C.v + (((u32)(a) << 2) & 0xFFFC))->v)

s32 fn_8010197C(void* cobj, void* data) {
    u8* t = (u8*)data;
    u8* cam;
    u8* eye;
    gf32 a[3]; /* sp+0x20 */
    gf32 b[3]; /* sp+0x14 */
    f32 cx, cy, cz, m;
    s32 yaw, d;

    if (S32(t, 0x64) < 0) return 1;
    yaw = fn_8001D6E8(0);
    cam = PTR(DP(u8, lbl_802261D8.sceneWork), 0x3C);
    cx = F32(cam, 0x88);
    cy = F32(cam, 0x98);
    cz = F32(cam, 0xA8);
    a[0].v = PPC_FSUBS(F32(t, 0x10), cx);
    a[1].v = PPC_FSUBS(F32(t, 0x14), cy);
    a[2].v = PPC_FSUBS(F32(t, 0x18), cz);
    d = (s16)(u32)((u32)MATH_atan2(a[0].v, a[2].v) - (u32)yaw);
    if (d < 0) d = -d;
    if (d >= S32(t, 0x64)) return 1;
    eye = PTR(cobj, 0x24);
    a[0].v = PPC_FSUBS(F32(eye, 0xC), cx);
    a[1].v = lbl_8027A134.v;
    a[2].v = PPC_FSUBS(F32(eye, 0x14), cz);
    b[0].v = PPC_FSUBS(F32(t, 0x10), cx);
    b[1].v = lbl_8027A134.v;
    b[2].v = PPC_FSUBS(F32(t, 0x18), cz);
    m = PSVECMag((void*)a);
    if (m < PSVECMag((void*)b)) return 0;
    return 1;
}

/* estado de GX de una lluvia: colores amb/mat, textura del fichero de T (+0xC → +0x4) y, al final, la niebla de la escena
 * (fog ≠ 0: fn_80066ECC) o ninguna (fog_disable) */
static void rn_gx_setup(void* cobj, u8* t, GXColor amb, GXColor mat, int fog) {
    gf32 m[12];

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 1, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 0, 2, 2);
    GXSetChanAmbColor(4, amb);
    GXSetChanMatColor(4, mat);
    GXSetZMode(1, 1, 0);
    GXSetBlendMode(1, 4, 1, 0);
    fn_800E592C(DP(void, W32(PTR(t, 0xC), 0x4)), 0, 0, 0, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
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
    if (fog) {
        fn_80066ECC();
    } else {
        fog_disable();
    }
}

void fn_80100C28(void* cobj, void* data) {
    rn_gx_setup(cobj, (u8*)data, lbl_8027A0C4, lbl_8027A0C8, 1);
}

void fn_800FB6E0(void* cobj, void* data) {
    rn_gx_setup(cobj, (u8*)data, lbl_8027A0EC, lbl_8027A0F0, 0);
}

/* matriz M que gira hacia la cámara (identidad, x y luego y) y las dos esquinas q1/q2 = (k1, k2, 0)/(k2, k2, 0) giradas */
static void rn_billboard(void* cobj, gf32* M, gf32* q1, gf32* q2, f32 k1, f32 k2) {
    u8* eye;
    u8* tar;
    gf32 v[3], R[12];
    s32 ay, ax, a;

    PSMTXIdentity((f32*)M);
    tar = PTR(cobj, 0x28);
    eye = PTR(cobj, 0x24);
    v[0].v = PPC_FSUBS(F32(eye, 0xC), F32(tar, 0xC));
    v[1].v = PPC_FSUBS(F32(eye, 0x10), F32(tar, 0x10));
    v[2].v = PPC_FSUBS(F32(eye, 0x14), F32(tar, 0x14));
    ay = fn_80042254(v);
    ax = fn_800421C4(v);
    a = (s32)(0u - (u32)ax + 2) >> 2;
    PSMTXRotTrig((f32*)R, 'x', RN_SIN(a), RN_SIN(a + 0x1000));
    PSMTXConcat((f32*)R, (f32*)M, (f32*)M);
    a = (s32)(0x8000u - (u32)ay + 2) >> 2;
    PSMTXRotTrig((f32*)R, 'y', RN_SIN(a), RN_SIN(a + 0x1000));
    PSMTXConcat((f32*)R, (f32*)M, (f32*)M);
    q1[0].v = k1;
    q1[1].v = k2;
    q1[2].v = lbl_8027A134.v;
    q2[0].v = k2;
    q2[1].v = k2;
    q2[2].v = lbl_8027A134.v;
    PSMTXMultVec((f32*)M, (void*)q1, (void*)q1);
    PSMTXMultVec((f32*)M, (void*)q2, (void*)q2);
}

/* un vértice: p ± q (sg = 1 suma, 0 resta, con frA = p) */
static void rn_pos(f32 x, f32 y, f32 z, gf32* q, int sg) {
    if (sg) {
        eft_fifo_f32(PPC_FADDS(x, q[0].v));
        eft_fifo_f32(PPC_FADDS(y, q[1].v));
        eft_fifo_f32(PPC_FADDS(z, q[2].v));
    } else {
        eft_fifo_f32(PPC_FSUBS(x, q[0].v));
        eft_fifo_f32(PPC_FSUBS(y, q[1].v));
        eft_fifo_f32(PPC_FSUBS(z, q[2].v));
    }
}

void fn_8010098C(void* cobj, void* data) {
    u8* t = (u8*)data;
    gf32 M[12], q1[3], q2[3];
    u32 e, o;

    rn_billboard(cobj, M, q1, q2, lbl_8027A194.v, lbl_8027A180.v);
    for (e = W32(t, 0x54); (o = W32(DP(u8, e), 0x0)) != 1; e = W32(DP(u8, e), 0x8)) {
        u8* q = DP(u8, o);
        u32 off;
        s32 j;

        GXBegin(0x80, 0, (u16)((u32)S32(t, 0x30) << 2));
        for (j = 0, off = 0; j < S32(t, 0x30); j++, off += 0x24) {
            u8* s = DP(u8, W32(q, 0x2C) + off);
            f32 x = F32(s, 0xC);
            f32 y = F32(s, 0x10);
            f32 z = F32(s, 0x14);

            rn_pos(x, y, z, q1, 1);
            eft_fifo_u8(0);
            eft_fifo_u8(0);
            rn_pos(x, y, z, q2, 1);
            eft_fifo_u8(1);
            eft_fifo_u8(1);
            rn_pos(x, y, z, q1, 0);
            eft_fifo_u8(2);
            eft_fifo_u8(2);
            rn_pos(x, y, z, q2, 0);
            eft_fifo_u8(3);
            eft_fifo_u8(3);
        }
    }
}

/* color directo (FF, FF, FF, al) y uv k */
static void rn_clr(u8 al, u8 k) {
    eft_fifo_u8(0xFF);
    eft_fifo_u8(0xFF);
    eft_fifo_u8(0xFF);
    eft_fifo_u8(al);
    eft_fifo_u8(k);
}

void fn_800FB3E0(void* cobj, void* data) {
    u8* t = (u8*)data;
    gf32 M[12], q1[3], q2[3];
    u32 e, o;

    rn_billboard(cobj, M, q1, q2, lbl_8027A138.v, lbl_8027A150.v);
    for (e = W32(t, 0x54); (o = W32(DP(u8, e), 0x0)) != 1; e = W32(DP(u8, e), 0x8)) {
        u8* q = DP(u8, o);
        u32 off;
        s32 j;

        GXBegin(0x80, 0, (u16)((u32)S32(t, 0x30) << 2));
        for (j = 0, off = 0; j < S32(t, 0x30); j++, off += 0x40) {
            u8* s = DP(u8, W32(q, 0x2C) + off);
            u8 al = (u8)PPC_FCTIWZ(F32(s, 0x20));
            f32 x, y, z;

            PSMTXMultVec((f32*)M, (void*)(q + 0x34), (void*)q1);
            PSMTXMultVec((f32*)M, (void*)(q + 0x40), (void*)q2);
            x = F32(s, 0x0);
            y = F32(s, 0x4);
            z = F32(s, 0x8);
            rn_pos(x, y, z, q1, 1);
            rn_clr(al, 0);
            rn_pos(x, y, z, q2, 1);
            rn_clr(al, 1);
            rn_pos(x, y, z, q1, 0);
            rn_clr(al, 2);
            rn_pos(x, y, z, q2, 0);
            rn_clr(al, 3);
        }
    }
}
#undef RN_SIN

void* fn_800F8CD4(void* model, void* data, s32 n1, s32 n2, s32 prio) {
    u8* cp[8];
    u8* t;
    u32 b;
    s32 i, j;

    if (n1 > 8) return NULL;
    if (n2 > 8) return NULL;
    for (i = 0; i < n2; i++) {
        cp[i] = (u8*)fn_8006BE8C(model, 0);
        if (cp[i] == NULL) {
            for (j = i - 1; j >= 0; j--) evm_mdl_release(cp[j]);
            return NULL;
        }
        W32(cp[i], 0x0) = W32(cp[i], 0x0) & 0x10001;
        W32(cp[i], 0x4) = W32(cp[i], 0x4) & 0x00FFFFFF;
        W32(cp[i], 0x0) = W32(cp[i], 0x0) | 0x20000;
    }
    t = (u8*)fn_80014F24(prio, GFNP(EFT_SEQ_Exec), DP(void, lbl_8027738C.v));
    if (t == NULL) {
        for (i = 0; i < n2; i++) evm_mdl_release(cp[i]);
        return NULL;
    }
    memset(t, 0, 0x70);
    for (i = 0; i < n1 + 1; i++) {
        b = eft_pool_get(lbl_80277388.v);
        W32(t, 0x10 + i * 4) = b;
        if (b == 0) goto fail;
        memset(DP(void, W32(t, 0x10 + i * 4)), 0, 0x80);
        W32(PTR(t, 0x10 + i * 4), 0x64) = GADDR(t);
        W32(t, 0x30) = W32(t, 0x30) + 1;
    }
    W32(PTR(t, 0x10), 0x60) = GADDR(data);
    for (i = 0; i < n2; i++) {
        b = eft_pool_get(lbl_80277384.v);
        W32(t, 0x34 + i * 4) = b;
        if (b == 0) goto fail;
        W32(t, 0x54) = W32(t, 0x54) + 1;
        W32(PTR(t, 0x34 + i * 4), 0x0) = 0;
        W32(PTR(t, 0x34 + i * 4), 0x4) = GADDR(cp[i]);
        W32(PTR(t, 0x34 + i * 4), 0x8) = GADDR(model);
        W32(PTR(t, 0x34 + i * 4), 0xC) = 0;
    }
    W32(t, 0x0) = 0;
    W32(t, 0x4) = 0;
    W32(t, 0x58) = 1;
    W32(t, 0x5C) = GADDR(t) + 0x58;
    W32(t, 0x60) = GADDR(t) + 0x58;
    W32(t, 0x64) = 1;
    W32(t, 0x68) = GADDR(t) + 0x64;
    W32(t, 0x6C) = GADDR(t) + 0x64;
    return t;
fail:
    for (i = 0; i < S32(t, 0x30); i++) eft_pool_put(lbl_80277388.v, W32(t, 0x10 + i * 4));
    for (i = 0; i < S32(t, 0x54); i++) eft_pool_put(lbl_80277384.v, W32(t, 0x34 + i * 4));
    for (i = 0; i < n2; i++) evm_mdl_release(cp[i]);
    TskFree(t);
    return NULL;
}
/* RKO (16/10/26 18:43) — T5.68: los efectos 3 y 1 de 0x4B/08 (seq6.c), que solo pide SCON4 (su personaje 10), desde el
 * asm. Dos gemelos más de la lluvia de fn_800FF178/fn_801012F0 (más arriba: mismo T de 0x78 B con las listas A +0x40,
 * B +0x54 en vuelo y C +0x58 libres, mismo creador de tarea, GObj y liberador, misma tarea de 2 pasos):
 *  - fn_800FE1E8 (efecto 3): nodos de 0x30 B + m × 0x20 con partículas que salen de un punto (origen + (u·+0x2A,
 *    +0x14, w·+0x28) con u, w = -1 + 2·r/65536; la y suma el +0x14 de T dos veces, como el asm), con alfa +0x0, ritmo
 *    de desvanecimiento +0x4 = d+0x24 + (d+0x28 − d+0x24)·r/65536, tamaño +0x14 que crece +0x18 por frame
 *    (0.25·+0x1C / (255 / +0x4)) y +0x1C = frsp(0.1·(d+0x2C + (d+0x30 − d+0x2C)·r/65536)). El origen y de T es
 *    0.06 + el suelo (fn_80062090) y +0x64 = fctiwz(182.04·(f32)d+0x34). +0x28 del nodo = la partícula de menor +0x4
 *    (fcmpo + cror: con empate, la última). fn_800FDF70 (salida): cada partícula del nodo sacado de C vuelve a alfa
 *    255 y a su tamaño inicial (+0x14 = +0x1C) y T se queda con la posición de la última (el asm la vuelve a escribir
 *    igual); fn_800FDEA8 (vida): alfa −= ritmo (con suelo en 0.0; fcmpo + bge) y tamaño += crecimiento; el nodo vuelve
 *    a C cuando el alfa de su partícula +0x28 es ≤ 0.0. fn_800FDD5C/fn_800FDB5C/fn_800FD9CC (dibujo): como
 *    fn_80100E28, con color directo (FF, FF, FF, fctiwz(alfa)) y uv por índice (lbl_80202B40); cuadrados horizontales
 *    de lado 2·tamaño en la posición (+0x8..0x10); estado de GX con fusión (1, 4, 5, 0) y la textura +0x8 del fichero.
 *  - fn_80100180 (efecto 1): nodos de 0x30 B + m × 0x54 con partículas que caen como la de fn_801012F0 (posición
 *    +0xC..0x14 que nace en el punto de salida +0x0..0x8 de la anterior, velocidad +0x48..0x50 = (-k + 2k·r/65536,
 *    -(d+0x24 + (d+0x28 − d+0x24)·r/65536), -k + 2k·r/65536) con k = 0.0625·(d+0x24 + d+0x28)) y cuatro esquinas
 *    (+0x18, +0x24, +0x30, +0x3C = (-2, 0, 0), (2, 0, 0), (2, -4, 0), (-2, -4, 0)) giradas hacia la velocidad (x por
 *    (0x4000 − ángulo vertical + 2) >> 2, y por (0x8000 − horizontal + 2) >> 2). fn_800FFF18/fn_800FFE18: como
 *    fn_80101088/fn_80100F88 con partículas de 0x54 B. Dibujo (fn_800FFCB8/fn_800FFAB8/fn_800FF850): como fn_80100E28
 *    con colores lbl_80202B00 y uv lbl_80202AE0 por índice (k, k), y cuadros con las esquinas de cada partícula sumadas
 *    a su posición, girados además hacia la cámara en y (fn_800FF850; el ángulo vertical se calcula y no se usa).
 * Sumas y productos con el frA del asm (PPC_*); las copias lfs/stfs sin operar van como palabras. */
#define WX_U16(p, o) (((gu16*)((u8*)(p) + (o)))->v)
#define WX_SIN(a) (DP(gf32, lbl_8027703C.v + (((u32)(a) << 2) & 0xFFFC))->v)
extern const GXColor lbl_8027A0CC; /* 0x80808040 */
extern const GXColor lbl_8027A0D0; /* 0xFFFFFFFF */
extern const GXColor lbl_8027A0DC; /* 0x80808040 */
extern const GXColor lbl_8027A0E0; /* 0xFFFFFFFF */
extern const gf32 lbl_8027A154;    /* 255.0 */
extern const gf32 lbl_8027A17C;    /* 0.06 */
extern const gf32 lbl_8027A188;    /* 0.0625 */
extern const gf32 lbl_8027A18C;    /* -2.0 */
extern const gf32 lbl_8027A190;    /* -4.0 */
extern u8 lbl_80202B40[];          /* .data: uv de fn_800FDD5C */
extern u8 lbl_80202B00[];          /* .data: colores de fn_800FFCB8 */
extern u8 lbl_80202AE0[];          /* .data: uv de fn_800FFCB8 */
void fn_800FD98C(void* data);
void fn_800FD9CC(void* cobj, void* data);
void fn_800FDB5C(void* cobj, void* data);
void fn_800FDD5C(void* gobj, int pass);
void fn_800FDEA8(void* data);
void fn_800FDF70(void* data);
s32 fn_800FE060(void* data, int msg);
void* fn_800FE1E8(void* data);
void fn_800FF810(void* data);
void fn_800FF850(void* cobj, void* data);
void fn_800FFAB8(void* cobj, void* data);
void fn_800FFCB8(void* gobj, int pass);
void fn_800FFE18(void* data);
void fn_800FFF18(void* data);
s32 fn_800FFFF8(void* data, int msg);
void* fn_80100180(void* data);

/* --- efecto 3 (fn_800FE1E8) --- */

void fn_800FD98C(void* data) {
    SLIB_M_Free(GADDR(lbl_80222BA8), PTR(data, 0x3C));
    TskFree(data);
}

/* un vértice: posición, color (FF, FF, FF, al) y uv k */
static void wx_vtx(f32 x, f32 y, f32 z, u8 al, u8 k) {
    eft_fifo_f32(x);
    eft_fifo_f32(y);
    eft_fifo_f32(z);
    rn_clr(al, k);
}

void fn_800FD9CC(void* cobj, void* data) {
    u8* t = (u8*)data;
    u32 e, o;

    (void)cobj;
    for (e = W32(t, 0x54); (o = W32(DP(u8, e), 0x0)) != 1; e = W32(DP(u8, e), 0x8)) {
        u8* q = DP(u8, o);
        u32 off;
        s32 j;

        GXBegin(0x80, 0, (u16)((u32)S32(t, 0x30) << 2));
        for (j = 0, off = 0; j < S32(t, 0x30); j++, off += 0x20) {
            u8* s = DP(u8, W32(q, 0x2C) + off);
            f32 sz = F32(s, 0x14);
            f32 x = F32(s, 0x8);
            f32 y = F32(s, 0xC);
            f32 z = F32(s, 0x10);
            u8 al = (u8)PPC_FCTIWZ(F32(s, 0x0));

            wx_vtx(PPC_FSUBS(x, sz), y, PPC_FSUBS(z, sz), al, 0);
            wx_vtx(PPC_FADDS(x, sz), y, PPC_FSUBS(z, sz), al, 1);
            wx_vtx(PPC_FADDS(x, sz), y, PPC_FADDS(z, sz), al, 2);
            wx_vtx(PPC_FSUBS(x, sz), y, PPC_FADDS(z, sz), al, 3);
        }
    }
}

/* como rn_gx_setup (fn_80100C28) con la fusión (1, 4, 5, 0) y la textura +0x8 del fichero de T */
void fn_800FDB5C(void* cobj, void* data) {
    u8* t = (u8*)data;
    gf32 m[12];

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 1, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 0, 2, 2);
    GXSetChanAmbColor(4, lbl_8027A0DC);
    GXSetChanMatColor(4, lbl_8027A0E0);
    GXSetZMode(1, 1, 0);
    GXSetBlendMode(1, 4, 5, 0);
    fn_800E592C(DP(void, W32(PTR(t, 0xC), 0x8)), 0, 0, 0, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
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
    fn_80066ECC();
}

void fn_800FDD5C(void* gobj, int pass) {
    u32 ta = W32(gobj, 0x2C);
    void* cobj = HSD_CObjGetCurrent();
    u8* t;

    if ((u32)pass != 2) return;
    t = DP(u8, ta);
    if (S32(t, 0x4) < 1) return;
    if (fn_8010197C(cobj, t) == 0) return;
    if (fn_8004F460(0) != 0) return;
    if (!(S16((u8*)&lbl_802233A8, 0x2E) & 1)) return;
    if (W32(PTR(DP(u8, lbl_802261D8.sceneWork), 0x3C), 0x0) & 8) return;
    fn_800FDB5C(cobj, t);
    GXSetArray(0xD, (void*)lbl_80202B40, 8);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 2);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    fn_800FD9CC(cobj, t);
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}

void fn_800FDEA8(void* data) {
    u8* t = (u8*)data;
    u32 e;

    for (e = W32(t, 0x54); W32(DP(u8, e), 0x0) != 1; e = W32(DP(u8, e), 0x8)) {
        u8* q = PTR(DP(u8, e), 0x0);
        s32 j;

        for (j = 0; j < S32(t, 0x30); j++) {
            u8* s = DP(u8, W32(q, 0x2C) + ((u32)j << 5));

            F32(s, 0x0) = PPC_FSUBS(F32(s, 0x0), F32(s, 0x4));
            F32(s, 0x14) = PPC_FADDS(F32(s, 0x14), F32(s, 0x18));
            if (F32(s, 0x0) < lbl_8027A134.v) F32(s, 0x0) = lbl_8027A134.v;
        }
        /* fcmpo + cror lt|eq: ≤ (con NaN, no) */
        if (F32(DP(u8, W32(q, 0x2C) + (W32(q, 0x28) << 5)), 0x0) <= lbl_8027A134.v) {
            fd_unlink(GADDR(q) + 0x10);
            fd_append(t, 0x58, GADDR(q) + 0x1C, GADDR(q));
        }
    }
}

void fn_800FDF70(void* data) {
    u8* t = (u8*)data;
    u32 e;

    F32(t, 0x38) = PPC_FADDS(F32(t, 0x38), F32(t, 0x34));
    if (F32(t, 0x38) < lbl_8027A150.v) return;
    for (e = W32(t, 0x60); W32(DP(u8, e), 0x0) != 1; e = W32(DP(u8, e), 0x8)) {
        u8* q = PTR(DP(u8, e), 0x0);
        s32 j;

        for (j = 0; j < S32(t, 0x30); j++) {
            u8* s = DP(u8, W32(q, 0x2C) + ((u32)j << 5));

            F32(s, 0x0) = lbl_8027A154.v;
            W32(s, 0x14) = W32(s, 0x1C);
            W32(t, 0x6C) = W32(s, 0x8);
            W32(t, 0x70) = W32(s, 0xC);
            W32(t, 0x74) = W32(s, 0x10);
            W32(s, 0x8) = W32(t, 0x6C);
            W32(s, 0xC) = W32(t, 0x70);
            W32(s, 0x10) = W32(t, 0x74);
        }
        fd_unlink(GADDR(q) + 0x1C);
        fd_append(t, 0x4C, GADDR(q) + 0x10, GADDR(q));
        F32(t, 0x38) = PPC_FSUBS(F32(t, 0x38), lbl_8027A150.v);
        if (F32(t, 0x38) < lbl_8027A150.v) return;
    }
}

/* tarea de los efectos: como fn_800FEFF0 con los pasos salida (step1) y vida (step2) */
static s32 wx_task(u8* t, int msg, void (*step1)(void*), void (*step2)(void*)) {
    s32 i, s;

    if (msg != 0) {
        if (msg & 1) {
            S32(t, 0x4) = 0xF0;
            return 1;
        }
        if ((msg & 0x800) && !(W32(t, 0x0) & 0x200) && S32((u8*)&lbl_8022342C, 0x58) == 0x3E9) {
            S32(t, 0x4) = 0xF0;
            return 1;
        }
        return 0;
    }
    s = S32(t, 0x4);
    if (s >= 0xF2 || s < 0xF0) {
        if (lbl_80222FB0.value != 0) return 0;
        if (fn_8004F460(0) != 0) return 0;
    }
    switch (S32(t, 0x4)) {
    case 0:
        S32(t, 0x4) = 1;
        /* fallthrough */
    case 1:
        for (i = 0; i < S32(t, 0x68); i++) {
            step1(t);
            step2(t);
        }
        S32(t, 0x4) = 2;
        return 0;
    case 2:
        step1(t);
        step2(t);
        return 0;
    case 0xF0:
        S32(t, 0x4) = 0xF1;
        /* fallthrough */
    case 0xF1:
        fn_801D7E68(DP(HSD_GObj, W32(t, 0x8)));
        S32(t, 0x4) = -1; /* T ya está libre (TskFree del liberador del GObj); el asm escribe igual */
        return 1;
    default:
        return 0;
    }
}

s32 fn_800FE060(void* data, int msg) {
    return wx_task((u8*)data, msg, fn_800FDF70, fn_800FDEA8);
}

/* creación común de T (fichero de la escena, tarea con prioridad 0x10, GObj con su dibujo y su liberador, listas y
 * copia de los parámetros d+0x0..0x20): NULL si falta algo */
static u8* wx_new(u8* d, void* task, void* draw, void* freer) {
    u8* t;
    void* fl;
    HSD_GObj* g;

    if (!(lbl_802233A8.flags4 & 8)) return NULL;
    fl = fn_800710B0(DP(char, W32(lbl_80213298, (u32)((gs32*)((u8*)&lbl_802261D8 + 0x90))->v << 3)), 0x808);
    if (fl == NULL) return NULL;
    t = (u8*)fn_80015004(0x10, task, 0x78);
    if (t == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, draw, 0x19, 0xFF);
    fn_801D8F38(g, 0x70, freer, t);
    memset(t, 0, 0x78);
    W32(t, 0x40) = 1;
    W32(t, 0x44) = GADDR(t) + 0x40;
    W32(t, 0x48) = GADDR(t) + 0x40;
    W32(t, 0x4C) = 1;
    W32(t, 0x50) = GADDR(t) + 0x4C;
    W32(t, 0x54) = GADDR(t) + 0x4C;
    W32(t, 0x58) = 1;
    W32(t, 0x5C) = GADDR(t) + 0x58;
    W32(t, 0x60) = GADDR(t) + 0x58;
    W32(t, 0x0) = W32(d, 0x0);
    W32(t, 0x4) = 0;
    W32(t, 0x8) = GADDR(g);
    W32(t, 0xC) = GADDR(fl);
    W32(t, 0x24) = W32(d, 0x4);
    W32(t, 0x30) = W32(d, 0x8);
    W32(t, 0x34) = W32(d, 0xC); /* lfs/stfs: copia de los bits */
    F32(t, 0x38) = lbl_8027A134.v;
    F32(t, 0x10) = PPC_FRSP(lbl_8027A158.v * (f64)(f32)S32(d, 0x10));
    F32(t, 0x14) = PPC_FRSP(lbl_8027A158.v * (f64)(f32)S32(d, 0x14));
    F32(t, 0x18) = PPC_FRSP(lbl_8027A158.v * (f64)(f32)S32(d, 0x18));
    return t;
}

void* fn_800FE1E8(void* data) {
    u8* d = (u8*)data;
    u8* t;
    u32 size, a;
    s32 i, j;
    f32 lo, hi, lo2, span, span2, low, u, w, vy;

    t = wx_new(d, GFNP(fn_800FE060), GFNP(fn_800FDD5C), GFNP(fn_800FD98C));
    if (t == NULL) return NULL;
    F32(t, 0x14) = PPC_FADDS(lbl_8027A17C.v, fn_80062090());
    S16(t, 0x28) = (s16)PPC_FCTIWZ(lbl_8027A158.v * (f64)(f32)S32(d, 0x1C));
    S16(t, 0x2A) = (s16)PPC_FCTIWZ(lbl_8027A158.v * (f64)(f32)S32(d, 0x20));
    S32(t, 0x64) = PPC_FCTIWZ(PPC_FMULS(lbl_8027A160.v, (f32)S32(d, 0x34)));
    size = W32(t, 0x24) * ((W32(t, 0x30) << 5) + 0x30);
    a = GADDR(M_Alloc_Full(lbl_80222BA8, size));
    memset(DP(void, a), 0, size);
    W32(t, 0x3C) = a;
    lo = F32(d, 0x24);
    hi = F32(d, 0x28);
    lo2 = F32(d, 0x2C);
    span = PPC_FSUBS(hi, lo);
    span2 = PPC_FSUBS(F32(d, 0x30), lo2);
    for (i = 0; i < S32(t, 0x24); i++) {
        u8* q = DP(u8, a);

        low = hi;
        fd_append(t, 0x40, a + 0x4, a);
        fd_append(t, 0x58, a + 0x1C, a);
        W32(q, 0x0) = GADDR(t);
        W32(q, 0x2C) = a + 0x30;
        a = a + 0x30 + (W32(t, 0x30) << 5);
        for (j = 0; j < S32(t, 0x30); j++) {
            u8* s = DP(u8, W32(q, 0x2C) + ((u32)j << 5));

            vy = F32(t, 0x14);
            u = rn_unit();
            w = rn_unit();
            F32(s, 0x8) = PPC_FADDS(F32(t, 0x10), PPC_FMULS(u, (f32)WX_U16(t, 0x2A)));
            F32(s, 0xC) = PPC_FADDS(F32(t, 0x14), vy);
            F32(s, 0x10) = PPC_FADDS(F32(t, 0x18), PPC_FMULS(w, (f32)WX_U16(t, 0x28)));
            F32(s, 0x4) = PPC_FADDS(lo, PPC_FDIVS(PPC_FMULS(span, (f32)(s32)HSD_Rand()), lbl_8027A140.v));
            if (F32(s, 0x4) <= low) {
                S32(q, 0x28) = j;
                low = F32(s, 0x4);
            }
            F32(s, 0x1C) = PPC_FRSP(lbl_8027A158.v *
                                    (f64)PPC_FADDS(lo2, PPC_FDIVS(PPC_FMULS(span2, (f32)(s32)HSD_Rand()), lbl_8027A140.v)));
            F32(s, 0x18) = PPC_FDIVS(PPC_FMULS(lbl_8027A180.v, F32(s, 0x1C)), PPC_FDIVS(lbl_8027A154.v, F32(s, 0x4)));
        }
    }
    vy = F32(t, 0x14);
    u = rn_unit();
    w = rn_unit();
    F32(t, 0x6C) = PPC_FADDS(F32(t, 0x10), PPC_FMULS(u, (f32)WX_U16(t, 0x2A)));
    F32(t, 0x70) = PPC_FADDS(F32(t, 0x14), vy);
    F32(t, 0x74) = PPC_FADDS(F32(t, 0x18), PPC_FMULS(w, (f32)WX_U16(t, 0x28)));
    S32(t, 0x68) = S32(t, 0x30);
    return t;
}

/* --- efecto 1 (fn_80100180) --- */

void fn_800FF810(void* data) {
    SLIB_M_Free(GADDR(lbl_80222BA8), PTR(data, 0x3C));
    TskFree(data);
}

void fn_800FF850(void* cobj, void* data) {
    u8* t = (u8*)data;
    u8* eye;
    u8* tar;
    gf32 M[12], R[12], v[3], c[4][3];
    s32 ay, a;
    u32 e, o;

    PSMTXIdentity((f32*)M);
    tar = PTR(cobj, 0x28);
    eye = PTR(cobj, 0x24);
    v[0].v = PPC_FSUBS(F32(eye, 0xC), F32(tar, 0xC));
    v[1].v = PPC_FSUBS(F32(eye, 0x10), F32(tar, 0x10));
    v[2].v = PPC_FSUBS(F32(eye, 0x14), F32(tar, 0x14));
    ay = fn_80042254(v);
    fn_800421C4(v); /* el asm lo calcula y no lo usa */
    a = (s32)(0x8000u - (u32)ay + 2) >> 2;
    PSMTXRotTrig((f32*)R, 'y', WX_SIN(a), WX_SIN(a + 0x1000));
    PSMTXConcat((f32*)R, (f32*)M, (f32*)M);
    for (e = W32(t, 0x54); (o = W32(DP(u8, e), 0x0)) != 1; e = W32(DP(u8, e), 0x8)) {
        u8* q = DP(u8, o);
        u32 off;
        s32 j, k;

        GXBegin(0x80, 0, (u16)((u32)S32(t, 0x30) << 2));
        for (j = 0, off = 0; j < S32(t, 0x30); j++, off += 0x54) {
            u8* s = DP(u8, W32(q, 0x2C) + off);
            f32 x, y, z;

            PSMTXMultVec((f32*)M, (void*)(s + 0x18), (void*)c[0]);
            PSMTXMultVec((f32*)M, (void*)(s + 0x24), (void*)c[1]);
            PSMTXMultVec((f32*)M, (void*)(s + 0x30), (void*)c[2]);
            PSMTXMultVec((f32*)M, (void*)(s + 0x3C), (void*)c[3]);
            x = F32(s, 0xC);
            y = F32(s, 0x10);
            z = F32(s, 0x14);
            for (k = 0; k < 4; k++) {
                eft_fifo_f32(PPC_FADDS(x, c[k][0].v));
                eft_fifo_f32(PPC_FADDS(y, c[k][1].v));
                eft_fifo_f32(PPC_FADDS(z, c[k][2].v));
                eft_fifo_u8((u8)k);
                eft_fifo_u8((u8)k);
            }
        }
    }
}

void fn_800FFAB8(void* cobj, void* data) {
    rn_gx_setup(cobj, (u8*)data, lbl_8027A0CC, lbl_8027A0D0, 1);
}

void fn_800FFCB8(void* gobj, int pass) {
    u32 ta = W32(gobj, 0x2C);
    void* cobj = HSD_CObjGetCurrent();
    u8* t;

    if ((u32)pass != 2) return;
    t = DP(u8, ta);
    if (S32(t, 0x4) < 1) return;
    if (fn_8010197C(cobj, t) == 0) return;
    if (fn_8004F460(0) != 0) return;
    if (!(S16((u8*)&lbl_802233A8, 0x2E) & 1)) return;
    if (W32(PTR(DP(u8, lbl_802261D8.sceneWork), 0x3C), 0x0) & 8) return;
    fn_800FFAB8(cobj, t);
    GXSetArray(0xB, (void*)lbl_80202B00, 4);
    GXSetArray(0xD, (void*)lbl_80202AE0, 8);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 2);
    GXSetVtxDesc(0xD, 2);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    fn_800FF850(cobj, t);
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}

void fn_800FFE18(void* data) {
    u8* t = (u8*)data;
    u32 e;

    for (e = W32(t, 0x54); W32(DP(u8, e), 0x0) != 1; e = W32(DP(u8, e), 0x8)) {
        u8* q = PTR(DP(u8, e), 0x0);
        s32 j;
        f32 y;

        for (j = 0; j < S32(t, 0x30); j++) {
            u8* s = DP(u8, W32(q, 0x2C) + (u32)j * 0x54);

            F32(s, 0xC) = PPC_FADDS(F32(s, 0xC), F32(s, 0x48));
            F32(s, 0x10) = PPC_FADDS(F32(s, 0x10), F32(s, 0x4C));
            F32(s, 0x14) = PPC_FADDS(F32(s, 0x14), F32(s, 0x50));
        }
        y = fn_80062090();
        if (F32(DP(u8, W32(q, 0x2C) + W32(q, 0x28) * 0x54 + 0x10), 0x0) < y) {
            fd_unlink(GADDR(q) + 0x10);
            fd_append(t, 0x58, GADDR(q) + 0x1C, GADDR(q));
        }
    }
}

void fn_800FFF18(void* data) {
    u8* t = (u8*)data;
    u32 e;

    F32(t, 0x38) = PPC_FADDS(F32(t, 0x38), F32(t, 0x34));
    if (F32(t, 0x38) < lbl_8027A150.v) return;
    for (e = W32(t, 0x60); W32(DP(u8, e), 0x0) != 1; e = W32(DP(u8, e), 0x8)) {
        u8* q = PTR(DP(u8, e), 0x0);
        s32 j;

        for (j = 0; j < S32(t, 0x30); j++) {
            u8* s = DP(u8, W32(q, 0x2C) + (u32)j * 0x54);

            W32(s, 0xC) = W32(t, 0x6C); /* lfs/stfs: copias de los bits */
            W32(s, 0x10) = W32(t, 0x70);
            W32(s, 0x14) = W32(t, 0x74);
            W32(t, 0x6C) = W32(s, 0x0);
            W32(t, 0x70) = W32(s, 0x4);
            W32(t, 0x74) = W32(s, 0x8);
        }
        fd_unlink(GADDR(q) + 0x1C);
        fd_append(t, 0x4C, GADDR(q) + 0x10, GADDR(q));
        F32(t, 0x38) = PPC_FSUBS(F32(t, 0x38), lbl_8027A150.v);
        if (F32(t, 0x38) < lbl_8027A150.v) return;
    }
}

s32 fn_800FFFF8(void* data, int msg) {
    return wx_task((u8*)data, msg, fn_800FFF18, fn_800FFE18);
}

void* fn_80100180(void* data) {
    u8* d = (u8*)data;
    u8* t;
    u32 size, a;
    s32 i, j;
    f32 lo, hi, k, k2, nk, span, low, u, w;
    gf32 M[12], R[12];

    t = wx_new(d, GFNP(fn_800FFFF8), GFNP(fn_800FFCB8), GFNP(fn_800FF810));
    if (t == NULL) return NULL;
    S16(t, 0x28) = (s16)PPC_FCTIWZ(lbl_8027A158.v * (f64)(f32)S32(d, 0x1C));
    S16(t, 0x2A) = (s16)PPC_FCTIWZ(lbl_8027A158.v * (f64)(f32)S32(d, 0x20));
    S32(t, 0x64) = PPC_FCTIWZ(PPC_FMULS(lbl_8027A160.v, (f32)S32(d, 0x2C)));
    size = W32(t, 0x24) * (W32(t, 0x30) * 0x54 + 0x30);
    a = GADDR(M_Alloc_Full(lbl_80222BA8, size));
    memset(DP(void, a), 0, size);
    W32(t, 0x3C) = a;
    lo = F32(d, 0x24);
    hi = F32(d, 0x28);
    k = PPC_FMULS(PPC_FADDS(lo, hi), lbl_8027A188.v);
    span = PPC_FSUBS(hi, lo);
    k2 = PPC_FADDS(k, k);
    nk = -k;
    for (i = 0; i < S32(t, 0x24); i++) {
        u8* q = DP(u8, a);

        low = hi;
        fd_append(t, 0x40, a + 0x4, a);
        fd_append(t, 0x58, a + 0x1C, a);
        W32(q, 0x0) = GADDR(t);
        W32(q, 0x2C) = a + 0x30;
        a = a + 0x30 + W32(t, 0x30) * 0x54;
        for (j = 0; j < S32(t, 0x30); j++) {
            u8* s = DP(u8, W32(q, 0x2C) + (u32)j * 0x54);
            s32 ay, ax, r;

            u = rn_unit();
            w = rn_unit();
            F32(s, 0x0) = PPC_FADDS(F32(t, 0x10), PPC_FMULS(u, (f32)WX_U16(t, 0x2A)));
            F32(s, 0x4) = PPC_FADDS(F32(t, 0x14), lbl_8027A134.v);
            F32(s, 0x8) = PPC_FADDS(F32(t, 0x18), PPC_FMULS(w, (f32)WX_U16(t, 0x28)));
            F32(s, 0x48) = PPC_FADDS(nk, PPC_FDIVS(PPC_FMULS(k2, (f32)(s32)HSD_Rand()), lbl_8027A140.v));
            F32(s, 0x4C) = PPC_FADDS(lo, PPC_FDIVS(PPC_FMULS(span, (f32)(s32)HSD_Rand()), lbl_8027A140.v));
            F32(s, 0x50) = PPC_FADDS(nk, PPC_FDIVS(PPC_FMULS(k2, (f32)(s32)HSD_Rand()), lbl_8027A140.v));
            if (F32(s, 0x4C) <= low) { /* fcmpo + cror lt|eq */
                S32(q, 0x28) = j;
                low = F32(s, 0x4C);
            }
            F32(s, 0x4C) = -F32(s, 0x4C);
            /* esquinas (-2, 0, 0), (2, 0, 0), (2, -4, 0), (-2, -4, 0) */
            F32(s, 0x18) = lbl_8027A18C.v;
            F32(s, 0x1C) = lbl_8027A134.v;
            F32(s, 0x20) = lbl_8027A134.v;
            F32(s, 0x24) = lbl_8027A13C.v;
            F32(s, 0x28) = lbl_8027A134.v;
            F32(s, 0x2C) = lbl_8027A134.v;
            F32(s, 0x30) = lbl_8027A13C.v;
            F32(s, 0x34) = lbl_8027A190.v;
            F32(s, 0x38) = lbl_8027A134.v;
            F32(s, 0x3C) = lbl_8027A18C.v;
            F32(s, 0x40) = lbl_8027A190.v;
            F32(s, 0x44) = lbl_8027A134.v;
            /* giradas hacia la velocidad: x y luego y */
            PSMTXIdentity((f32*)M);
            ay = fn_80042254((gf32*)(void*)(s + 0x48));
            ax = fn_800421C4((gf32*)(void*)(s + 0x48));
            r = (s32)(0x4000u - (u32)ax + 2) >> 2;
            PSMTXRotTrig((f32*)R, 'x', WX_SIN(r), WX_SIN(r + 0x1000));
            PSMTXConcat((f32*)R, (f32*)M, (f32*)M);
            r = (s32)(0x8000u - (u32)ay + 2) >> 2;
            PSMTXRotTrig((f32*)R, 'y', WX_SIN(r), WX_SIN(r + 0x1000));
            PSMTXConcat((f32*)R, (f32*)M, (f32*)M);
            PSMTXMultVec((f32*)M, (void*)(s + 0x18), (void*)(s + 0x18));
            PSMTXMultVec((f32*)M, (void*)(s + 0x24), (void*)(s + 0x24));
            PSMTXMultVec((f32*)M, (void*)(s + 0x30), (void*)(s + 0x30));
            PSMTXMultVec((f32*)M, (void*)(s + 0x3C), (void*)(s + 0x3C));
        }
    }
    u = rn_unit();
    w = rn_unit();
    F32(t, 0x6C) = PPC_FADDS(F32(t, 0x10), PPC_FMULS(u, (f32)WX_U16(t, 0x2A)));
    F32(t, 0x70) = PPC_FADDS(F32(t, 0x14), lbl_8027A134.v);
    F32(t, 0x74) = PPC_FADDS(F32(t, 0x18), PPC_FMULS(w, (f32)WX_U16(t, 0x28)));
    S32(t, 0x68) = PPC_FCTIWZ(PPC_FDIVS(F32(t, 0x14), hi));
    return t;
}
#undef WX_U16
#undef WX_SIN

/* RKO (21/10/26 22:53) — T5.72: los efectos que abre chr_vs_sin_kib desde T5.71 s2, desde el asm.
 * 1) Dibujo de la lluvia de fn_800FF178 (efecto 2 de 0x4B/08; T5.65, más arriba; 22 080 llamadas como stub):
 *  - fn_800FECD8 (pase 2 con estado ≥ 1, fn_8010197C(cámara, T) ≠ 0, fn_8004F460(0) = 0, bit 0 de MenuCursor+0x2E (lha)
 *    y sin el 8 de la escena): fn_800FEB00, colores lbl_80202B30 (4 B) y uv lbl_80202B10 (8 B) por índice, VAT 0,
 *    fn_800FE8D8, culling 2 y HSD_StateInvalidate(-1). La cámara se pide antes de mirar el pase, como el asm.
 *  - fn_800FEB00: el estado de GX de rn_gx_setup con fusión (1, 4, 5, 0), colores lbl_8027A0D4/D8, sin textura (la pone
 *    fn_800FE8D8 por gota) y la niebla de la escena (fn_80066ECC).
 *  - fn_800FE8D8: por cada gota de B (del último al primero), la textura +0x5C del fichero de T (+0xC → +0x4, índice en
 *    los dos argumentos), un cuadro de 4 vértices (posición +0x44..0x4C ± las esquinas (−0.8, 0.8, 0) y (0.8, 0.8, 0) de
 *    lbl_802133A0 giradas en x por (−(+0x2C + +0x30) + 2) >> 2 y luego en y por (+0x28 + 2) >> 2), color y uv por
 *    índice (k, k). Sumas y restas con frA = la posición.
 * 2) Efecto 4 de 0x4B/08 (fn_800FD1C0, desde seq_opcode_group_4B), otro gemelo de la lluvia (mismo T de 0x78 B con las
 *    listas A +0x40, B +0x54 en vuelo y C +0x58 libres, mismo creador de tarea, GObj y liberador, misma tarea de 2 pasos):
 *  - T: como wx_new, pero el fichero es la palabra +0x4 de la entrada de la escena en lbl_80213298 (wx_new usa la +0x0);
 *    +0x28/+0x2A u16 = fctiwz(0.1·(f32)d+0x1C / +0x20), +0x64 = fctiwz(182.04·(f32)d+0x2C), +0x68 = |fctiwz(3.0·(+0x14 /
 *    d+0x28))| (fdivs y fmul en doble; srawi/xor/subf) y +0x6C..0x74 el primer punto de salida.
 *  - Nodo (0xD4 B + m × 0x30): +0x0 T, enlaces A (+0x4), B (+0x10) y C (+0x1C), +0x28 la partícula de menor +0x28 (fcmpo
 *    + blt, la 0 siempre: el asm compara con un f20 sin iniciar solo en j > 0), +0x2C partículas, +0x30 (u8) imagen =
 *    d+0x48 + (d+0x4C − d+0x48)·(r & 0xFFFF)/65536 (mullw, srawi/addze), +0x34 las 4 esquinas de fn_800E3D88 con lado
 *    d+0x30 + (d+0x34 − d+0x30)·r/65536, +0x64 esquinas giradas (fn_800E38A4 en el dibujo), +0x94..0x9C escala (= +0xB0
 *    cada frame), +0xA0 giro (π·r/65536, += +0xA4 = d+0x38 por frame) y +0xA8 interpolador de tabla (code_800d9434.c,
 *    fn_800E3684/fn_800E3608 con 1.0 y lbl_802133D0; valor en +0xB0).
 *    Partícula: +0x0..0x8 punto de salida (origen + (u·+0x2A, 0, w·+0x28)), +0xC..0x14 posición, +0x18..0x20 velocidad
 *    (x, z = −k + 2k·r/65536 con k = 0.125·(d+0x24 + d+0x28); y = d+0x24 + (d+0x28 − d+0x24)·r/65536), +0x24 alfa
 *    ((f32)(s32)d+0x3C), +0x28 ritmo de desvanecimiento (d+0x40..0x44 al azar) y +0x2C alfa inicial (copia de +0x24).
 *  - fn_800FCDF4 (salida): acumulador += ritmo; mientras ≥ 1.0 (fcmpo: con NaN sigue), saca el último nodo de C: reinicia
 *    su interpolador, cada partícula vuelve al alfa inicial y nace en un punto nuevo (origen + (u·+0x2A, 0, w·+0x28)); de
 *    C a B y acumulador −= 1.0.
 *  - fn_800FCC48 (vida): cada nodo de B, del último al primero: giro += su paso, un paso del interpolador (fn_800E3440) y
 *    escala = su valor; en cada partícula, posición += velocidad y alfa −= ritmo (con suelo 0.0: fcmpo + cror ≤, sin NaN);
 *    si el alfa de la partícula +0x28 es ≤ 0.0, de B a C (el asm cuenta hasta m en un bucle vacío).
 *  - fn_800FD038(T, msg) = wx_task con estos pasos; fn_800FC6EC (liberador) como fn_800FE898.
 *  - fn_800FCAFC (dibujo): como fn_800FDD5C con fn_800FC924, uv lbl_80202B60 y fn_800FC72C. fn_800FC924: estado de GX con
 *    fusión (1, 4, 1, 0), colores lbl_8027A0E4/E8 y la niebla. fn_800FC72C: por nodo de B, la textura (u8) +0x30, las
 *    esquinas giradas hacia la cámara (fn_800E38A4(cámara, +0x34, +0x64, escala +0x94, giro +0xA0)) y, por partícula, 4
 *    vértices posición + esquina k (frA = la posición), color directo (FF, FF, FF, fctiwz(alfa)) y uv por índice k.
 * Los floats se copian palabra a palabra donde el asm hace lfs/stfs sin operar; la FIFO va a eft_fifo_* (sin efecto
 * hasta F7).
 * RKO (24/10/26 20:37) — T7.10 (R): desfasado: desde T7.7 los eft_fifo_* llaman a gxfifo_* y escriben la FIFO del port
 * (include/guest/gxfifo.h), que leen gxdec, el volcado .dff (SCON4_GXFIFO_DFF) y dffview; ya no van «sin efecto». */
extern const GXColor lbl_8027A0D4; /* 0x80808040 */
extern const GXColor lbl_8027A0D8; /* 0xFFFFFFFF */
extern const GXColor lbl_8027A0E4; /* 0x80808040 */
extern const GXColor lbl_8027A0E8; /* 0xFFFFFFFF */
extern const gf64 lbl_8027A120;    /* 0.0 */
extern const gf64 lbl_8027A168;    /* 3.0 */
extern const gf32 lbl_8027A178;    /* π */
extern u8 lbl_80202B10[];          /* .rodata: uv de fn_800FECD8 (4 pares f32) */
extern u8 lbl_80202B30[];          /* .rodata: colores de fn_800FECD8 (4 × FFFFFFFF) */
extern u8 lbl_80202B60[];          /* .rodata: uv de fn_800FCAFC */
extern u8 lbl_802133A0[];          /* .data: esquinas de las gotas (−0.8, 0.8, 0), (0.8, 0.8, 0), … */
extern u8 lbl_802133D0[];          /* .data: tabla del interpolador de escala de fn_800FD1C0 (2, 0.1, 1, 8, 1, 60, …, −3) */
/* code_800d9434.c */
void fn_800E38A4(void* cobj, void* q, void* out, void* k, f32 ang);
s32 fn_800E3440(void* ip);
void fn_800E3608(void* ip, f32 k, void* tab);
void fn_800E3684(void* ip, f32 v);
/* de este bloque */
void fn_800FC6EC(void* data);
void fn_800FC72C(void* cobj, void* data);
void fn_800FC924(void* cobj, void* data);
void fn_800FCAFC(void* gobj, int pass);
void fn_800FCC48(void* data);
void fn_800FCDF4(void* data);
s32 fn_800FD038(void* data, int msg);
void* fn_800FD1C0(void* data);
void fn_800FE8D8(void* cobj, void* data);
void fn_800FEB00(void* cobj, void* data);

#define FX_U16(p, o) (((gu16*)((u8*)(p) + (o)))->v)
/* seno de la tabla lbl_8027703C para el ángulo a (0x4000 por vuelta; rlwinm 2,16,29) */
#define FX_SIN(a) (DP(gf32, lbl_8027703C.v + (((u32)(a) << 2) & 0xFFFC))->v)

/* fmul en doble con el NaN de frA */
static f64 fx_dmul(f64 a, f64 c) { return ppcfp_nan2(a * c, a, c); }

/* estado de GX de fn_800FEB00 y fn_800FC924: como rn_gx_setup (con la niebla) sin textura y con el destino dst de la
 * fusión */
static void fx_gx_setup(void* cobj, GXColor amb, GXColor mat, s32 dst) {
    gf32 m[12];

    GXSetNumChans(1);
    GXSetChanCtrl(0, 0, 0, 1, 0, 2, 2);
    GXSetChanCtrl(2, 0, 0, 1, 0, 2, 2);
    GXSetChanAmbColor(4, amb);
    GXSetChanMatColor(4, mat);
    GXSetZMode(1, 1, 0);
    GXSetBlendMode(1, 4, dst, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0, 0, 4);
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
    fn_80066ECC();
}

/* comprobaciones comunes de los dibujos de pase 2 (como fn_800FDD5C): T con estado ≥ 1, visible desde la cámara, sin
 * fn_8004F460(0), con el bit 0 de MenuCursor+0x2E y sin el 8 de la escena */
static int fx_draw_ok(void* cobj, u8* t) {
    if (S32(t, 0x4) < 1) return 0;
    if (fn_8010197C(cobj, t) == 0) return 0;
    if (fn_8004F460(0) != 0) return 0;
    if (!(S16((u8*)&lbl_802233A8, 0x2E) & 1)) return 0;
    if (W32(PTR(DP(u8, lbl_802261D8.sceneWork), 0x3C), 0x0) & 8) return 0;
    return 1;
}

/* --- dibujo de la lluvia (fn_800FF178) --- */

void fn_800FE8D8(void* cobj, void* data) {
    u8* t = (u8*)data;
    gf32 M[12], R[12], q1[3], q2[3];
    u32 e, o;

    (void)cobj;
    for (e = W32(t, 0x54); (o = W32(DP(u8, e), 0x0)) != 1; e = W32(DP(u8, e), 0x8)) {
        u8* q = DP(u8, o);
        s32 a;
        f32 x, y, z;

        fn_800E592C(DP(void, W32(PTR(t, 0xC), 0x4)), S32(q, 0x5C), S32(q, 0x5C), 0, 0);
        GXBegin(0x80, 0, 4);
        PSMTXIdentity((f32*)M);
        a = (s32)(0u - (W32(q, 0x2C) + W32(q, 0x30)) + 2u) >> 2;
        PSMTXRotTrig((f32*)R, 'x', FX_SIN(a), FX_SIN(a + 0x1000));
        PSMTXConcat((f32*)R, (f32*)M, (f32*)M);
        a = (s32)(W32(q, 0x28) + 2u) >> 2;
        PSMTXRotTrig((f32*)R, 'y', FX_SIN(a), FX_SIN(a + 0x1000));
        PSMTXConcat((f32*)R, (f32*)M, (f32*)M);
        PSMTXMultVec((f32*)M, (void*)lbl_802133A0, (void*)q1);
        PSMTXMultVec((f32*)M, (void*)(lbl_802133A0 + 0xC), (void*)q2);
        x = F32(q, 0x44);
        y = F32(q, 0x48);
        z = F32(q, 0x4C);
        rn_pos(x, y, z, q1, 1);
        eft_fifo_u8(0);
        eft_fifo_u8(0);
        rn_pos(x, y, z, q2, 1);
        eft_fifo_u8(1);
        eft_fifo_u8(1);
        rn_pos(x, y, z, q1, 0);
        eft_fifo_u8(2);
        eft_fifo_u8(2);
        rn_pos(x, y, z, q2, 0);
        eft_fifo_u8(3);
        eft_fifo_u8(3);
    }
}

void fn_800FEB00(void* cobj, void* data) {
    (void)data;
    fx_gx_setup(cobj, lbl_8027A0D4, lbl_8027A0D8, 5);
}

void fn_800FECD8(void* gobj, int pass) {
    u32 ta = W32(gobj, 0x2C);
    void* cobj = HSD_CObjGetCurrent();
    u8* t;

    if ((u32)pass != 2) return;
    t = DP(u8, ta); /* el asm no lo desreferencia hasta aquí */
    if (!fx_draw_ok(cobj, t)) return;
    fn_800FEB00(cobj, t);
    GXSetArray(0xB, (void*)lbl_80202B30, 4);
    GXSetArray(0xD, (void*)lbl_80202B10, 8);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 2);
    GXSetVtxDesc(0xD, 2);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    fn_800FE8D8(cobj, t);
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}

/* --- efecto 4 (fn_800FD1C0) --- */

void fn_800FC6EC(void* data) {
    SLIB_M_Free(GADDR(lbl_80222BA8), PTR(data, 0x3C));
    TskFree(data);
}

void fn_800FC72C(void* cobj, void* data) {
    u8* t = (u8*)data;
    u32 e, o;

    for (e = W32(t, 0x54); (o = W32(DP(u8, e), 0x0)) != 1; e = W32(DP(u8, e), 0x8)) {
        u8* q = DP(u8, o);
        u32 off;
        s32 j;

        fn_800E592C(DP(void, W32(PTR(t, 0xC), 0x4)), B8(q, 0x30), B8(q, 0x30), 0, 0);
        fn_800E38A4(cobj, (void*)(q + 0x34), (void*)(q + 0x64), (void*)(q + 0x94), F32(q, 0xA0));
        GXBegin(0x80, 0, (u16)((u32)S32(t, 0x30) << 2));
        for (j = 0, off = 0; j < S32(t, 0x30); j++, off += 0x30) {
            u8* s = DP(u8, W32(q, 0x2C) + off);
            u8 al = (u8)PPC_FCTIWZ(F32(s, 0x24));
            f32 x = F32(s, 0xC);
            f32 y = F32(s, 0x10);
            f32 z = F32(s, 0x14);
            s32 k;

            for (k = 0; k < 4; k++) {
                rn_pos(x, y, z, (gf32*)(void*)(q + 0x64 + 0xC * k), 1);
                rn_clr(al, (u8)k);
            }
        }
    }
}

void fn_800FC924(void* cobj, void* data) {
    (void)data;
    fx_gx_setup(cobj, lbl_8027A0E4, lbl_8027A0E8, 1);
}

void fn_800FCAFC(void* gobj, int pass) {
    u32 ta = W32(gobj, 0x2C);
    void* cobj = HSD_CObjGetCurrent();
    u8* t;

    if ((u32)pass != 2) return;
    t = DP(u8, ta);
    if (!fx_draw_ok(cobj, t)) return;
    fn_800FC924(cobj, t);
    GXSetArray(0xD, (void*)lbl_80202B60, 8);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 2);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    fn_800FC72C(cobj, t);
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}

void fn_800FCC48(void* data) {
    u8* t = (u8*)data;
    u32 e;

    for (e = W32(t, 0x54); W32(DP(u8, e), 0x0) != 1; e = W32(DP(u8, e), 0x8)) {
        u8* q = PTR(DP(u8, e), 0x0);
        u32 v;
        s32 j;

        F32(q, 0xA0) = PPC_FADDS(F32(q, 0xA0), F32(q, 0xA4));
        fn_800E3440(q + 0xA8);
        v = W32(q, 0xB0); /* lfs/stfs: copia de los bits */
        W32(q, 0x94) = v;
        W32(q, 0x98) = v;
        W32(q, 0x9C) = v;
        for (j = 0; j < S32(t, 0x30); j++) {
            u8* s = DP(u8, W32(q, 0x2C) + (u32)j * 0x30);

            F32(s, 0xC) = PPC_FADDS(F32(s, 0xC), F32(s, 0x18));
            F32(s, 0x10) = PPC_FADDS(F32(s, 0x10), F32(s, 0x1C));
            F32(s, 0x14) = PPC_FADDS(F32(s, 0x14), F32(s, 0x20));
            F32(s, 0x24) = PPC_FSUBS(F32(s, 0x24), F32(s, 0x28));
            /* fcmpo + cror lt|eq: ≤ (con NaN, no) */
            if ((f64)F32(s, 0x24) <= lbl_8027A120.v) F32(s, 0x24) = lbl_8027A134.v;
        }
        if ((f64)F32(DP(u8, W32(q, 0x2C) + W32(q, 0x28) * 0x30), 0x24) <= lbl_8027A120.v) {
            fd_unlink(GADDR(q) + 0x10);
            fd_append(t, 0x58, GADDR(q) + 0x1C, GADDR(q));
        }
    }
}

void fn_800FCDF4(void* data) {
    u8* t = (u8*)data;
    u32 e;

    F32(t, 0x38) = PPC_FADDS(F32(t, 0x38), F32(t, 0x34));
    if (F32(t, 0x38) < lbl_8027A150.v) return;
    for (e = W32(t, 0x60); W32(DP(u8, e), 0x0) != 1; e = W32(DP(u8, e), 0x8)) {
        u8* q = PTR(DP(u8, e), 0x0);
        s32 j;

        fn_800E3684(q + 0xA8, lbl_8027A150.v);
        fn_800E3608(q + 0xA8, lbl_8027A150.v, (void*)lbl_802133D0);
        for (j = 0; j < S32(t, 0x30); j++) {
            u8* s = DP(u8, W32(q, 0x2C) + (u32)j * 0x30);
            f32 u, w;

            W32(s, 0x24) = W32(s, 0x2C); /* lfs/stfs: copia de los bits */
            u = rn_unit();
            w = rn_unit();
            F32(s, 0xC) = PPC_FADDS(F32(t, 0x10), PPC_FMULS(u, (f32)FX_U16(t, 0x2A)));
            F32(s, 0x10) = PPC_FADDS(F32(t, 0x14), lbl_8027A134.v);
            F32(s, 0x14) = PPC_FADDS(F32(t, 0x18), PPC_FMULS(w, (f32)FX_U16(t, 0x28)));
        }
        fd_unlink(GADDR(q) + 0x1C);
        fd_append(t, 0x4C, GADDR(q) + 0x10, GADDR(q));
        F32(t, 0x38) = PPC_FSUBS(F32(t, 0x38), lbl_8027A150.v);
        if (F32(t, 0x38) < lbl_8027A150.v) return;
    }
}

s32 fn_800FD038(void* data, int msg) {
    return wx_task((u8*)data, msg, fn_800FCDF4, fn_800FCC48);
}

/* lo + (hi − lo)·(f32)(s32)HSD_Rand() / 65536 (lo se lee antes del azar y hi después, como el asm) */
static f32 fx_rand_span(u8* d, u32 olo) {
    f32 lo = F32(d, olo);
    f32 r = (f32)(s32)HSD_Rand();

    return PPC_FADDS(lo, PPC_FDIVS(PPC_FMULS(PPC_FSUBS(F32(d, olo + 4), lo), r), lbl_8027A140.v));
}

void* fn_800FD1C0(void* data) {
    u8* d = (u8*)data;
    u8* t;
    void* fl;
    HSD_GObj* g;
    u32 size, a;
    s32 i, j, n;
    f32 lo, hi, k, k2, nk, span, sz, low, u, w;

    if (!(lbl_802233A8.flags4 & 8)) return NULL;
    fl = fn_800710B0(DP(char, W32(lbl_80213298, ((u32)((gs32*)((u8*)&lbl_802261D8 + 0x90))->v << 3) + 4)), 0x808);
    if (fl == NULL) return NULL;
    t = (u8*)fn_80015004(0x10, GFNP(fn_800FD038), 0x78);
    if (t == NULL) return NULL;
    g = fn_801D7D88(0x8000, 0x1E, 0);
    fn_801D8520(g, GFNP(fn_800FCAFC), 0x19, 0xFF);
    fn_801D8F38(g, 0x70, GFNP(fn_800FC6EC), t);
    memset(t, 0, 0x78);
    W32(t, 0x40) = 1;
    W32(t, 0x44) = GADDR(t) + 0x40;
    W32(t, 0x48) = GADDR(t) + 0x40;
    W32(t, 0x4C) = 1;
    W32(t, 0x50) = GADDR(t) + 0x4C;
    W32(t, 0x54) = GADDR(t) + 0x4C;
    W32(t, 0x58) = 1;
    W32(t, 0x5C) = GADDR(t) + 0x58;
    W32(t, 0x60) = GADDR(t) + 0x58;
    W32(t, 0x0) = W32(d, 0x0);
    W32(t, 0x4) = 0;
    W32(t, 0x8) = GADDR(g);
    W32(t, 0xC) = GADDR(fl);
    W32(t, 0x24) = W32(d, 0x4);
    W32(t, 0x30) = W32(d, 0x8);
    W32(t, 0x34) = W32(d, 0xC); /* lfs/stfs: copia de los bits */
    F32(t, 0x38) = lbl_8027A134.v;
    F32(t, 0x10) = PPC_FRSP(lbl_8027A158.v * (f64)(f32)S32(d, 0x10));
    F32(t, 0x14) = PPC_FRSP(lbl_8027A158.v * (f64)(f32)S32(d, 0x14));
    F32(t, 0x18) = PPC_FRSP(lbl_8027A158.v * (f64)(f32)S32(d, 0x18));
    S16(t, 0x28) = (s16)PPC_FCTIWZ(lbl_8027A158.v * (f64)(f32)S32(d, 0x1C));
    S16(t, 0x2A) = (s16)PPC_FCTIWZ(lbl_8027A158.v * (f64)(f32)S32(d, 0x20));
    S32(t, 0x64) = PPC_FCTIWZ(PPC_FMULS(lbl_8027A160.v, (f32)S32(d, 0x2C)));
    size = W32(t, 0x24) * (W32(t, 0x30) * 0x30 + 0xD4);
    a = GADDR(M_Alloc_Full(lbl_80222BA8, size));
    memset(DP(void, a), 0, size);
    W32(t, 0x3C) = a;
    lo = F32(d, 0x24);
    hi = F32(d, 0x28);
    k = PPC_FMULS(PPC_FADDS(lo, hi), lbl_8027A174.v);
    span = PPC_FSUBS(hi, lo);
    k2 = PPC_FADDS(k, k);
    nk = -k;
    low = lbl_8027A134.v; /* el asm deja f20 sin iniciar: solo se compara con j > 0, después de fijarlo en j = 0 */
    for (i = 0; i < S32(t, 0x24); i++) {
        u8* q = DP(u8, a);
        s32 base = S32(d, 0x48);
        u32 r;

        fd_append(t, 0x40, a + 0x4, a);
        fd_append(t, 0x58, a + 0x1C, a);
        W32(q, 0x0) = GADDR(t);
        r = HSD_Rand() & 0xFFFF;
        B8(q, 0x30) = (u8)(base + PPC_DIVW((s32)((W32(d, 0x4C) - (u32)base) * r), 0x10000));
        sz = fx_rand_span(d, 0x30);
        fn_800E3D88(q + 0x34, sz, sz);
        F32(q, 0xA0) = PPC_FDIVS(PPC_FMULS(lbl_8027A178.v, (f32)(s32)HSD_Rand()), lbl_8027A140.v);
        W32(q, 0xA4) = W32(d, 0x38); /* lfs/stfs: copia de los bits */
        fn_800E3684(q + 0xA8, lbl_8027A150.v);
        fn_800E3608(q + 0xA8, lbl_8027A150.v, (void*)lbl_802133D0);
        W32(q, 0x2C) = a + 0xD4;
        a = a + 0xD4 + W32(t, 0x30) * 0x30;
        for (j = 0; j < S32(t, 0x30); j++) {
            u8* s = DP(u8, W32(q, 0x2C) + (u32)j * 0x30);

            u = rn_unit();
            w = rn_unit();
            F32(s, 0x0) = PPC_FADDS(F32(t, 0x10), PPC_FMULS(u, (f32)FX_U16(t, 0x2A)));
            F32(s, 0x4) = PPC_FADDS(F32(t, 0x14), lbl_8027A134.v);
            F32(s, 0x8) = PPC_FADDS(F32(t, 0x18), PPC_FMULS(w, (f32)FX_U16(t, 0x28)));
            F32(s, 0x18) = PPC_FADDS(nk, PPC_FDIVS(PPC_FMULS(k2, (f32)(s32)HSD_Rand()), lbl_8027A140.v));
            F32(s, 0x1C) = PPC_FADDS(lo, PPC_FDIVS(PPC_FMULS(span, (f32)(s32)HSD_Rand()), lbl_8027A140.v));
            F32(s, 0x20) = PPC_FADDS(nk, PPC_FDIVS(PPC_FMULS(k2, (f32)(s32)HSD_Rand()), lbl_8027A140.v));
            F32(s, 0x24) = (f32)S32(d, 0x3C);
            F32(s, 0x28) = fx_rand_span(d, 0x40);
            W32(s, 0x2C) = W32(s, 0x24); /* lfs/stfs: copia de los bits */
            if (j == 0 || F32(s, 0x28) < low) { /* fcmpo + blt; en j = 0 siempre */
                S32(q, 0x28) = j;
                low = F32(s, 0x28);
            }
        }
    }
    u = rn_unit();
    w = rn_unit();
    F32(t, 0x6C) = PPC_FADDS(F32(t, 0x10), PPC_FMULS(u, (f32)FX_U16(t, 0x2A)));
    F32(t, 0x70) = PPC_FADDS(F32(t, 0x14), lbl_8027A134.v);
    F32(t, 0x74) = PPC_FADDS(F32(t, 0x18), PPC_FMULS(w, (f32)FX_U16(t, 0x28)));
    n = PPC_FCTIWZ(fx_dmul(lbl_8027A168.v, (f64)PPC_FDIVS(F32(t, 0x14), hi)));
    S32(t, 0x68) = (s32)(((u32)n ^ (u32)(n >> 31)) - (u32)(n >> 31));
    return t;
}
#undef FX_U16
#undef FX_SIN

/* RKO (22/10/26 07:10) — T5.72 (efectos, 2.ª pasada): el efecto 6 de 0x4B/08 (fn_800FAC2C, desde seq_opcode_group_4B),
 * desde el asm. Lo alcanza p889 con TODO el tramo integrado (con fn_8005BE48 en C la partida cambia de camino); en el
 * híbrido se interpretaba la familia entera. Otro gemelo de la lluvia (T de 0x78 B con las listas A +0x40, B +0x54 en vuelo
 * y C +0x58 libres; misma tarea de 2 pasos, mismo GObj y liberador):
 *  - T: wx_new (fichero +0x0 de la escena) con fn_800FAAA4, fn_800F9E50 y fn_800F9A38; +0x28/+0x2A/+0x2C (u16) =
 *    fctiwz(0.1·(f32)d+0x1C/+0x20/+0x24) (ancho z, ancho x, alto y de la salida), +0x64 = fctiwz(182.04·(f32)d+0x28),
 *    +0x68 = |fctiwz(3.0·(+0x14 / (f32)d+0x38))| (fdivs y fmul en doble; srawi/xor/subf) y +0x6C..0x74 el primer punto de
 *    salida (origen + (u·+0x2A, 0, w·+0x28)). OJO: el asm toma d+0x38 del r29 que deja la última partícula creada; con 0
 *    nodos o 0 partículas sería el r29 del llamador (T5.72 rev-efectos: el objeto SEQ de seq_opcode_group_4B, con el que
 *    sale +0x68 = 0; ver el final de fn_800FAC2C). El C lee d+0x38 si hay partículas y pone 0 si no.
 *  - Nodo (0xCC B + m × 0x60): +0x0 T, enlaces A +0x4, B +0x10 y C +0x1C, +0x28 la partícula de más vida (+0x2A; cmpw +
 *    bgt; la 0 siempre, así que el r30 sin iniciar con el que compara el asm en el primer nodo no cuenta), +0x2C
 *    partículas, +0x30 (u8) = 0, +0x34 las
 *    esquinas de fn_800E3D88 con lado d+0x2C + (d+0x30 − d+0x2C)·r/65536, +0x64 esquinas hacia la cámara (fn_800E3B48 en
 *    el dibujo), +0x94..0x9C escala (= +0xA8 cada frame) y +0xA0 el interpolador de tabla (code_800d9434.c, con 1.0 y
 *    lbl_80213404; valor en +0xA8).
 *    Partícula (0x60 B): +0x0..0x8 punto de salida (origen + (u·+0x2A, y, w·+0x28) con y = +0x2C·(r & 0xFFFF)/65536,
 *    mullw y srawi/addze), +0xC..0x14 posición, +0x18..0x20 amplitud del vagabundeo (d+0x3C..0x40 al azar en cada eje),
 *    +0x24 alfa (255.0), +0x28 (u16) vida restante, +0x2A (u16) vida (d+0x34 + (d+0x38 − d+0x34)·(r & 0xFFFF)/65536),
 *    +0x2C (u8) tramos activos (bit 1 lineal, 2 acelerado, 3 frenado; el 0 no hace nada), +0x30..0x38 paso, +0x3C/+0x3E
 *    (u16) frame del tramo y su duración, +0x40..0x48 origen del tramo, +0x4C..0x54 destino, +0x58 ángulo en grados y
 *    +0x5C su paso.
 *  - fn_800FA944 (salida): acumulador += ritmo; mientras ≥ 1.0 (fcmpo: con NaN sigue), saca el último nodo de C: reinicia
 *    su interpolador y cada partícula vuelve a su vida (+0x28 = +0x2A), elige tramo (fn_800FA740), alfa 255.0 y nace en
 *    el punto de salida de T, que pasa a ser el suyo (+0x0..0x8); de C a B y acumulador −= 1.0.
 *  - fn_800FA740 (tramo al salir): modo 1 << (1 + (2·(r & 0xFFFF)) >> 16) (2 o 4), ángulo 0, paso del ángulo
 *    fctiwz(−1 + 2·(r & 0xFFFF)/65536) (−1 o 0), duración +0x3E = v/4 + (v − v/4)·r/65536 y frame +0x3C = v·r/65536 con
 *    v = +0x2A, origen = posición y destino = origen + (−k + 2k·r/65536) por eje con k = +0x18..0x20.
 *  - fn_800F9F9C (vida): cada nodo de B, del último al primero: un paso del interpolador (fn_800E3440) y escala = su valor;
 *    en cada partícula, vida − 1 y fn_800FA0F0; si a la de más vida (+0x28) le quedan < 60 frames, alfa ·= vida/60 (fsub y
 *    fdiv en doble, frsp) en todas y, si llega a 0, de B a C.
 *  - fn_800FA0F0 (movimiento): por cada bit 1..3 de +0x2C (releído en cada vuelta): mientras frame < duración, frame + 1 y
 *    paso = f·(destino − origen)/g por eje con (f, g) = (c, n) lineal, (c², n²) acelerado o ((n − c)², n²) frenado
 *    (mullw: con signo); al acabar, el lineal y el acelerado frenan el paso (·0.985) y se apagan (+0x2C = 0) cuando
 *    |paso.x| < 0.01, paso.y < 0.01 y paso.z < 0.01 (el lineal: fabs solo en x, el asm convierte las otras dos
 *    comparaciones en 0/1) o los tres |·| < 0.01 (el acelerado); el frenado se apaga sin más. Luego posición += paso girado
 *    en y por 2π·ángulo/360 (sin/cos de MSL en doble y frsp; fmsubs/fmadds), ángulo += su paso (a 0 si llega a ≥ 360 o
 *    ≤ −360) y, si no queda tramo, uno nuevo (ángulo 0, paso del ángulo −1..1 sin truncar, modo, origen, destino,
 *    duración y frame: otro orden de HSD_Rand que fn_800FA740).
 *  - fn_800FAAA4(T, msg) = wx_task con estos pasos; fn_800F9A38 (liberador) como fn_800FC6EC.
 *  - fn_800F9E50 (dibujo): como fn_800FCAFC con fn_800F9C50 (= rn_gx_setup con niebla, colores lbl_8027A0F4/F8 y la
 *    textura del fichero), uv lbl_80202BA0 y fn_800F9A78: por nodo de B, las esquinas hacia la cámara (fn_800E3B48(cámara,
 *    +0x34, +0x64, escala +0x94)) y, por partícula, 4 vértices posición + esquina k (frA = la posición), color (FF, FF,
 *    FF, fctiwz(alfa)) y uv k.
 * Los floats se copian palabra a palabra donde el asm hace lfs/stfs sin operar; la FIFO va a eft_fifo_* (sin efecto
 * hasta F7).
 * RKO (24/10/26 20:37) — T7.10 (R): desfasado: desde T7.7 los eft_fifo_* llaman a gxfifo_* y escriben la FIFO del port
 * (include/guest/gxfifo.h), que leen gxdec, el volcado .dff (SCON4_GXFIFO_DFF) y dffview; ya no van «sin efecto». */
extern const GXColor lbl_8027A0F4; /* 0x80808080 */
extern const GXColor lbl_8027A0F8; /* 0xFFFFFFFF */
extern const gf64 lbl_8027A100;    /* 60.0 */
extern const gf32 lbl_8027A110;    /* 0.985 */
extern const gf64 lbl_8027A118;    /* 0.01 */
extern const gf32 lbl_8027A128;    /* 2π */
extern const gf32 lbl_8027A12C;    /* 360.0 */
extern const gf32 lbl_8027A130;    /* −360.0 */
extern u8 lbl_80202BA0[];          /* .rodata: uv de fn_800F9E50 (4 pares f32) */
extern u8 lbl_80213404[];          /* .data: tabla del interpolador de escala de fn_800FAC2C (2, 0.1, 1, 4, 1, 60, …, −4) */
f64 msl_sin(f64 x);   /* RKO (22/10/26 11:12) — T5.73: la libm de MSL (port/src/os/msl_math.c), no la del host */
f64 msl_cos(f64 x);
/* code_800d9434.c */
void fn_800E3B48(void* cobj, void* q, void* out, void* k);
/* de este bloque */
void fn_800F9A38(void* data);
void fn_800F9A78(void* cobj, void* data);
void fn_800F9C50(void* cobj, void* data);
void fn_800F9E50(void* gobj, int pass);
void fn_800F9F9C(void* data);
void fn_800FA0F0(void* p);
void fn_800FA740(void* p);
void fn_800FA944(void* data);
s32 fn_800FAAA4(void* data, int msg);
void* fn_800FAC2C(void* data);

#define FX_H16(p, o) (((gu16*)((u8*)(p) + (o)))->v)

/* modo al azar: 1 << (1 + (rlwinm 1,15,30 + srawi/addze 16)), es decir 2 o 4 */
static u8 fx6_mode(u32 r) {
    return (u8)(1u << (PPC_DIVW((s32)((r << 1) & 0x1FFFE), 0x10000) + 1));
}

/* duración +0x3E = v/4 + (v − v/4)·r/65536 y frame +0x3C = v·r/65536 (v = +0x2A, releído; mullw y divw con signo) */
static void fx6_frames(u8* s) {
    u32 v = FX_H16(s, 0x2A);
    u32 lo = (v >> 2) & 0x3FFF; /* extrwi 14,16 */
    u32 r = HSD_Rand() & 0xFFFF;

    FX_H16(s, 0x3E) = (u16)(lo + (u32)PPC_DIVW((s32)((v - lo) * r), 0x10000));
    r = HSD_Rand() & 0xFFFF;
    FX_H16(s, 0x3C) = (u16)PPC_DIVW((s32)((u32)FX_H16(s, 0x2A) * r), 0x10000);
}

/* origen del tramo = posición (copia de los bits) y destino = origen + (−k + 2k·r/65536) por eje, k = +0x18..0x20 (k se
 * lee antes del azar y el origen después, como el asm) */
static void fx6_dest(u8* s) {
    u32 i;

    W32(s, 0x40) = W32(s, 0xC);
    W32(s, 0x44) = W32(s, 0x10);
    W32(s, 0x48) = W32(s, 0x14);
    for (i = 0; i < 0xC; i += 4) {
        f32 k = F32(s, 0x18 + i);
        f32 r = (f32)(s32)HSD_Rand();

        F32(s, 0x4C + i) = PPC_FADDS(F32(s, 0x40 + i),
                                     PPC_FADDS(-k, PPC_FDIVS(PPC_FMULS(PPC_FADDS(k, k), r), lbl_8027A140.v)));
    }
}

/* paso del tramo por eje: f·(destino − origen)/g (fsubs, fmuls con frA = f, fdivs) */
static void fx6_step(u8* s, f32 f, f32 g) {
    F32(s, 0x30) = PPC_FDIVS(PPC_FMULS(f, PPC_FSUBS(F32(s, 0x4C), F32(s, 0x40))), g);
    F32(s, 0x34) = PPC_FDIVS(PPC_FMULS(f, PPC_FSUBS(F32(s, 0x50), F32(s, 0x44))), g);
    F32(s, 0x38) = PPC_FDIVS(PPC_FMULS(f, PPC_FSUBS(F32(s, 0x54), F32(s, 0x48))), g);
}

/* frenado del paso al acabar el tramo (·0.985, fmuls con frA = el paso) */
static void fx6_brake(u8* s) {
    F32(s, 0x30) = PPC_FMULS(F32(s, 0x30), lbl_8027A110.v);
    F32(s, 0x34) = PPC_FMULS(F32(s, 0x34), lbl_8027A110.v);
    F32(s, 0x38) = PPC_FMULS(F32(s, 0x38), lbl_8027A110.v);
}

void fn_800F9A38(void* data) {
    SLIB_M_Free(GADDR(lbl_80222BA8), PTR(data, 0x3C));
    TskFree(data);
}

void fn_800F9A78(void* cobj, void* data) {
    u8* t = (u8*)data;
    u32 e, o;

    for (e = W32(t, 0x54); (o = W32(DP(u8, e), 0x0)) != 1; e = W32(DP(u8, e), 0x8)) {
        u8* q = DP(u8, o);
        u32 off;
        s32 j;

        fn_800E3B48(cobj, (void*)(q + 0x34), (void*)(q + 0x64), (void*)(q + 0x94));
        GXBegin(0x80, 0, (u16)((u32)S32(t, 0x30) << 2));
        for (j = 0, off = 0; j < S32(t, 0x30); j++, off += 0x60) {
            u8* s = DP(u8, W32(q, 0x2C) + off);
            u8 al = (u8)PPC_FCTIWZ(F32(s, 0x24));
            f32 x = F32(s, 0xC);
            f32 y = F32(s, 0x10);
            f32 z = F32(s, 0x14);
            s32 k;

            for (k = 0; k < 4; k++) {
                rn_pos(x, y, z, (gf32*)(void*)(q + 0x64 + 0xC * k), 1);
                rn_clr(al, (u8)k);
            }
        }
    }
}

void fn_800F9C50(void* cobj, void* data) {
    rn_gx_setup(cobj, (u8*)data, lbl_8027A0F4, lbl_8027A0F8, 1);
}

void fn_800F9E50(void* gobj, int pass) {
    u32 ta = W32(gobj, 0x2C);
    void* cobj = HSD_CObjGetCurrent();
    u8* t;

    if ((u32)pass != 2) return;
    t = DP(u8, ta); /* el asm no lo desreferencia hasta aquí */
    if (!fx_draw_ok(cobj, t)) return;
    fn_800F9C50(cobj, t);
    GXSetArray(0xD, (void*)lbl_80202BA0, 8);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 2);
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    fn_800F9A78(cobj, t);
    GXSetCullMode(2);
    HSD_StateInvalidate(-1);
}

void fn_800FA0F0(void* p) {
    u8* s = (u8*)p;
    f32 a, sn, cs;
    s32 b;

    if (B8(s, 0x2C) != 0) {
        for (b = 0; b < 4; b++) {
            if (!((B8(s, 0x2C) >> b) & 1)) continue;
            switch (b) {
            case 1: /* lineal */
                if (FX_H16(s, 0x3C) < FX_H16(s, 0x3E)) {
                    FX_H16(s, 0x3C) = (u16)(FX_H16(s, 0x3C) + 1);
                    fx6_step(s, (f32)FX_H16(s, 0x3C), (f32)FX_H16(s, 0x3E));
                } else {
                    fx6_brake(s);
                    /* fabs solo en x: en y y z el asm compara el 0/1 de «paso < 0.01» (mfcr) con 0.0 (fcmpu) */
                    if (__builtin_fabsf(F32(s, 0x30)) < lbl_8027A118.v && F32(s, 0x34) < lbl_8027A118.v &&
                        F32(s, 0x38) < lbl_8027A118.v) {
                        B8(s, 0x2C) = 0;
                    }
                }
                break;
            case 2: /* acelerado */
                if (FX_H16(s, 0x3C) < FX_H16(s, 0x3E)) {
                    u32 c, n;

                    FX_H16(s, 0x3C) = (u16)(FX_H16(s, 0x3C) + 1);
                    c = FX_H16(s, 0x3C);
                    n = FX_H16(s, 0x3E);
                    fx6_step(s, (f32)(s32)(c * c), (f32)(s32)(n * n));
                } else {
                    fx6_brake(s);
                    if (__builtin_fabsf(F32(s, 0x30)) < lbl_8027A118.v && __builtin_fabsf(F32(s, 0x34)) < lbl_8027A118.v &&
                        __builtin_fabsf(F32(s, 0x38)) < lbl_8027A118.v) {
                        B8(s, 0x2C) = 0;
                    }
                }
                break;
            case 3: /* frenado */
                if (FX_H16(s, 0x3C) < FX_H16(s, 0x3E)) {
                    u32 n, c;
                    f32 f;

                    FX_H16(s, 0x3C) = (u16)(FX_H16(s, 0x3C) + 1);
                    n = FX_H16(s, 0x3E);
                    c = FX_H16(s, 0x3C);
                    f = (f32)(s32)(n - c);
                    fx6_step(s, PPC_FMULS(f, f), (f32)(s32)(n * n));
                } else {
                    B8(s, 0x2C) = 0;
                }
                break;
            default:
                break;
            }
        }
    }
    a = PPC_FDIVS(PPC_FMULS(lbl_8027A128.v, F32(s, 0x58)), lbl_8027A12C.v);
    sn = PPC_FRSP(msl_sin(a));
    a = PPC_FDIVS(PPC_FMULS(lbl_8027A128.v, F32(s, 0x58)), lbl_8027A12C.v);
    cs = PPC_FRSP(msl_cos(a));
    F32(s, 0x58) = PPC_FADDS(F32(s, 0x58), F32(s, 0x5C));
    /* fcmpo + cror: ≥ 360 o ≤ −360 (con NaN, ninguno) */
    if (F32(s, 0x58) >= lbl_8027A12C.v || F32(s, 0x58) <= lbl_8027A130.v) F32(s, 0x58) = lbl_8027A134.v;
    F32(s, 0xC) = PPC_FADDS(F32(s, 0xC), PPC_FMSUBS(F32(s, 0x30), cs, PPC_FMULS(F32(s, 0x38), sn)));
    F32(s, 0x10) = PPC_FADDS(F32(s, 0x10), F32(s, 0x34));
    F32(s, 0x14) = PPC_FADDS(F32(s, 0x14), PPC_FMADDS(F32(s, 0x30), sn, PPC_FMULS(F32(s, 0x38), cs)));
    if (B8(s, 0x2C) != 0) return;
    /* tramo nuevo */
    F32(s, 0x58) = lbl_8027A134.v;
    F32(s, 0x5C) = rn_unit();
    B8(s, 0x2C) = fx6_mode(HSD_Rand());
    fx6_dest(s);
    fx6_frames(s);
}

void fn_800FA740(void* p) {
    u8* s = (u8*)p;
    s32 v;

    B8(s, 0x2C) = fx6_mode(HSD_Rand());
    F32(s, 0x58) = lbl_8027A134.v;
    v = PPC_FCTIWZ(PPC_FADDS(lbl_8027A138.v,
                             PPC_FDIVS(PPC_FMULS(lbl_8027A13C.v, (f32)(s32)(HSD_Rand() & 0xFFFF)), lbl_8027A140.v)));
    F32(s, 0x5C) = (f32)v;
    fx6_frames(s);
    fx6_dest(s);
}

void fn_800F9F9C(void* data) {
    u8* t = (u8*)data;
    u32 e;

    for (e = W32(t, 0x54); W32(DP(u8, e), 0x0) != 1; e = W32(DP(u8, e), 0x8)) {
        u8* q = PTR(DP(u8, e), 0x0);
        u32 v, off, c;
        s32 j;

        fn_800E3440(q + 0xA0);
        v = W32(q, 0xA8); /* lfs/stfs: copia de los bits */
        W32(q, 0x94) = v;
        W32(q, 0x98) = v;
        W32(q, 0x9C) = v;
        for (j = 0, off = 0; j < S32(t, 0x30); j++, off += 0x60) {
            u8* s = DP(u8, W32(q, 0x2C) + off);

            FX_H16(s, 0x28) = (u16)(FX_H16(s, 0x28) - 1);
            fn_800FA0F0(s);
        }
        c = FX_H16(DP(u8, W32(q, 0x2C) + W32(q, 0x28) * 0x60), 0x28);
        if (c >= 0x3C) continue;
        {
            f32 k = PPC_FRSP((f64)c / lbl_8027A100.v); /* fsub y fdiv en doble */

            for (j = 0, off = 0; j < S32(t, 0x30); j++, off += 0x60) {
                gf32* al = DP(gf32, W32(q, 0x2C) + off + 0x24);

                al->v = PPC_FMULS(al->v, k);
            }
        }
        if (FX_H16(DP(u8, W32(q, 0x2C) + W32(q, 0x28) * 0x60), 0x28) == 0) {
            fd_unlink(GADDR(q) + 0x10);
            fd_append(t, 0x58, GADDR(q) + 0x1C, GADDR(q));
        }
    }
}

void fn_800FA944(void* data) {
    u8* t = (u8*)data;
    u32 e;

    F32(t, 0x38) = PPC_FADDS(F32(t, 0x38), F32(t, 0x34));
    if (F32(t, 0x38) < lbl_8027A150.v) return;
    for (e = W32(t, 0x60); W32(DP(u8, e), 0x0) != 1; e = W32(DP(u8, e), 0x8)) {
        u8* q = PTR(DP(u8, e), 0x0);
        u32 off;
        s32 j;

        fn_800E3684(q + 0xA0, lbl_8027A150.v);
        fn_800E3608(q + 0xA0, lbl_8027A150.v, (void*)lbl_80213404);
        for (j = 0, off = 0; j < S32(t, 0x30); j++, off += 0x60) {
            u8* s = DP(u8, W32(q, 0x2C) + off);

            FX_H16(s, 0x28) = FX_H16(s, 0x2A);
            fn_800FA740(s);
            F32(s, 0x24) = lbl_8027A154.v;
            /* lfs/stfs: copias de los bits, en el orden del asm */
            W32(s, 0xC) = W32(t, 0x6C);
            W32(s, 0x10) = W32(t, 0x70);
            W32(s, 0x14) = W32(t, 0x74);
            W32(t, 0x6C) = W32(s, 0x0);
            W32(t, 0x70) = W32(s, 0x4);
            W32(t, 0x74) = W32(s, 0x8);
        }
        fd_unlink(GADDR(q) + 0x1C);
        fd_append(t, 0x4C, GADDR(q) + 0x10, GADDR(q));
        F32(t, 0x38) = PPC_FSUBS(F32(t, 0x38), lbl_8027A150.v);
        if (F32(t, 0x38) < lbl_8027A150.v) return;
    }
}

s32 fn_800FAAA4(void* data, int msg) {
    return wx_task((u8*)data, msg, fn_800FA944, fn_800F9F9C);
}

void* fn_800FAC2C(void* data) {
    u8* d = (u8*)data;
    u8* t;
    u32 size, a;
    s32 i, j, n, best = 0;
    f32 sz, u, w;

    t = wx_new(d, GFNP(fn_800FAAA4), GFNP(fn_800F9E50), GFNP(fn_800F9A38));
    if (t == NULL) return NULL;
    S16(t, 0x28) = (s16)PPC_FCTIWZ(lbl_8027A158.v * (f64)(f32)S32(d, 0x1C));
    S16(t, 0x2A) = (s16)PPC_FCTIWZ(lbl_8027A158.v * (f64)(f32)S32(d, 0x20));
    S16(t, 0x2C) = (s16)PPC_FCTIWZ(lbl_8027A158.v * (f64)(f32)S32(d, 0x24));
    S32(t, 0x64) = PPC_FCTIWZ(PPC_FMULS(lbl_8027A160.v, (f32)S32(d, 0x28)));
    size = W32(t, 0x24) * (W32(t, 0x30) * 0x60 + 0xCC);
    a = GADDR(M_Alloc_Full(lbl_80222BA8, size));
    memset(DP(void, a), 0, size);
    W32(t, 0x3C) = a;
    for (i = 0; i < S32(t, 0x24); i++) {
        u8* q = DP(u8, a);
        u32 m, off;

        fd_append(t, 0x40, a + 0x4, a);
        fd_append(t, 0x58, a + 0x1C, a);
        W32(q, 0x0) = GADDR(t);
        B8(q, 0x30) = 0;
        sz = fx_rand_span(d, 0x2C);
        fn_800E3D88(q + 0x34, sz, sz);
        fn_800E3684(q + 0xA0, lbl_8027A150.v);
        fn_800E3608(q + 0xA0, lbl_8027A150.v, (void*)lbl_80213404);
        m = W32(t, 0x30) * 0x60;
        W32(q, 0x2C) = a + 0xCC;
        a = a + 0xCC + m;
        for (j = 0, off = 0; j < S32(t, 0x30); j++, off += 0x60) {
            u8* s = DP(u8, W32(q, 0x2C) + off);
            f32 vx, vz;
            s32 y, lo;
            u32 r;

            u = rn_unit();
            w = rn_unit();
            vx = PPC_FMULS(u, (f32)FX_H16(t, 0x2A));
            vz = PPC_FMULS(w, (f32)FX_H16(t, 0x28));
            r = HSD_Rand() & 0xFFFF;
            y = PPC_DIVW((s32)((u32)FX_H16(t, 0x2C) * r), 0x10000);
            F32(s, 0x0) = PPC_FADDS(F32(t, 0x10), vx);
            F32(s, 0x4) = PPC_FADDS(F32(t, 0x14), (f32)y);
            F32(s, 0x8) = PPC_FADDS(F32(t, 0x18), vz);
            FX_H16(s, 0x28) = 0;
            lo = S32(d, 0x34);
            r = HSD_Rand() & 0xFFFF;
            FX_H16(s, 0x2A) = (u16)((u32)lo + (u32)PPC_DIVW((s32)((W32(d, 0x38) - (u32)lo) * r), 0x10000));
            F32(s, 0x24) = lbl_8027A154.v;
            F32(s, 0x18) = fx_rand_span(d, 0x3C);
            F32(s, 0x1C) = fx_rand_span(d, 0x3C);
            F32(s, 0x20) = fx_rand_span(d, 0x3C);
            if (j == 0 || (s32)FX_H16(s, 0x2A) > best) { /* cmpw + bgt; en j = 0 siempre */
                S32(q, 0x28) = j;
                best = FX_H16(s, 0x2A);
            }
        }
    }
    u = rn_unit();
    w = rn_unit();
    F32(t, 0x6C) = PPC_FADDS(F32(t, 0x10), PPC_FMULS(u, (f32)FX_H16(t, 0x2A)));
    F32(t, 0x70) = PPC_FADDS(F32(t, 0x14), lbl_8027A134.v);
    F32(t, 0x74) = PPC_FADDS(F32(t, 0x18), PPC_FMULS(w, (f32)FX_H16(t, 0x28)));
    /* r29 del asm: d+0x38 de la última partícula creada (ver la cabecera).
     * RKO (22/10/26 08:33) — T5.72 (rev-efectos): sin ninguna partícula (+0x24 o +0x30 ≤ 0: no corre el bucle que lo carga)
     * el asm divide por el r29 del llamador, que no está sin iniciar: el único (seq_opcode_group_4B, 0x4B/08 tipo 6, sin
     * parches de SCON4) lo carga con su r3, el objeto SEQ, en MEM1. (f32)(s32) de una dirección de MEM1 es ≤ −2,12e9 y
     * |+0x14| ≤ 2,15e8 (frsp de 0,1·(f32)int), así que |3·(+0x14 / r29)| < 0,31 y fctiwz da 0: +0x68 = 0, sin precarga en
     * wx_task. Con d+0x38, el C precargaba |3·+0x14/d+0x38| pasos (0x7FFFFFFF con d+0x38 = 0: el port se colgaba donde la
     * consola no). En los datos de las dos ISO (stg/022 y stg/005 de SCON4) siempre hay 20 nodos de 2 partículas. ppcdiff
     * no lo puede ver: su r29 de entrada es 0 (el asm da 0x80000000 con 0 nodos o 0 partículas). */
    if (S32(t, 0x24) > 0 && S32(t, 0x30) > 0) {
        n = PPC_FCTIWZ(fx_dmul(lbl_8027A168.v, (f64)PPC_FDIVS(F32(t, 0x14), (f32)S32(d, 0x38))));
        S32(t, 0x68) = (s32)(((u32)n ^ (u32)(n >> 31)) - (u32)(n >> 31));
    } else {
        S32(t, 0x68) = 0;
    }
    return t;
}
#undef FX_H16
#endif
