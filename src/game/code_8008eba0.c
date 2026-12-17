/* RKO (04/10/26 08:54) — T5.53: game/code_8008eba0.c (0x8008EBA0-0x80090DE0, G4NJDA; trozo sin nombre en el hueco entre memory_card.c y seq_cmdtcg.c; decomp propio desde el asm de GNT4): tarjeta de memoria y sus mensajes (_CARDProbeAndSet, _CARDProbeAndSet2, MsgMoveCursor y vecinas, 54 funciones). SCON4 cambia un li en fn_80090320+0x14 (inventory.csv: li r3, 0x80 → 0xA0) → MatchingFor(G4NJDA); en el port, if (SCON4()) en fn_80090320. En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void CARDGetStatus();
void CARDInit();
void CARDProbe();
void DCStoreRange();
void M_Alloc_Full();
void SLIB_M_Free__FUlPv();
void do_nothing();
void fn_8000B0A8();
void fn_8000B0D4();
void fn_80082318();
void fn_8008233C();
void fn_80082674();
void fn_800827DC();
void fn_80082EDC();
void fn_800849BC();
void fn_8008CF28();
void fn_8008CF68();
void fn_8008D104();
void fn_8008D480();
extern u8 jumptable_8020CE70[];
extern u8 lbl_8020C4E8[];
extern u8 lbl_8020CD78[];
extern u8 lbl_8020CE60[];
extern u8 lbl_80222BA8[];
extern u8 lbl_80222E70[];
extern u8 lbl_8022342C[];
extern u8 lbl_8022C1E8[];
extern u8 lbl_8022C2C0[];
extern u8 lbl_80276968[4];
extern u8 lbl_80276978[2];
extern u8 lbl_80277160[8];
extern u8 lbl_80277168[8];
extern u8 lbl_80277170[8];
extern u8 lbl_80277178[2];
extern u8 lbl_8027717C[8];
extern u8 lbl_80277184[8];
extern u8 lbl_8027718C[2];
extern u8 lbl_80277190[8];
extern const u8 lbl_80279380[5];
extern const gf32 lbl_80279388;
extern const u8 lbl_8027938C[7];
extern const u8 lbl_80279394[5];
void memcpy();
void memory_card_close();
void memory_card_unmount();
void memset();
void set_text();
void set_text_color();
void set_text_p();
void set_text_position();
void set_text_position_2();
void set_text_properties();
void set_text_size();
void sprintf();
void strcmp();
void strcpy();
void strlen();
void strstr();
void fn_8008EBA0();
void fn_8008EBB4();
void fn_8008EBC4();
void fn_8008EBD4();
void fn_8008EBE8();
void fn_8008EC04();
void fn_8008EC20();
void _CARDProbeAndSet2();
void _CARDProbeAndSet();
void fn_8008ED54();
void fn_8008EE20();
void fn_8008EE70();
void fn_8008EEB0();
void fn_8008EF08();
void fn_8008EF94();
void fn_8008F070();
void fn_8008F288();
void fn_8008F680();
void fn_8008F704();
void fn_8008F778();
void fn_8008F814();
void fn_8008F9A4();
void MsgMoveCursor();
void fn_8008FBFC();
void fn_8008FD68();
void fn_8008FEC0();
void fn_8009009C();
void fn_80090168();
void fn_80090290();
void fn_80090320();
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
void fn_800908C8();
void fn_80090A84();
void fn_80090D70();

asm void fn_8008EBA0() {
    nofralloc
    mulli r4, r3, 0x6c
    lis r3, lbl_8022C1E8@ha
    addi r0, r3, lbl_8022C1E8@l
    add r3, r0, r4
    blr
}

asm void fn_8008EBB4() {
    nofralloc
    slwi r0, r3, 2
    la r3, lbl_80277184(r13)
    lwzx r3, r3, r0
    blr
}

asm void fn_8008EBC4() {
    nofralloc
    slwi r0, r3, 2
    la r3, lbl_80277160(r13)
    lwzx r3, r3, r0
    blr
}

asm void fn_8008EBD4() {
    nofralloc
    slwi r0, r3, 2
    la r3, lbl_80277190(r13)
    lwzx r0, r3, r0
    extrwi r3, r0, 1, 27
    blr
}

asm void fn_8008EBE8() {
    nofralloc
    slwi r0, r3, 2
    la r3, lbl_80277190(r13)
    lwzx r0, r3, r0
    rlwinm r0, r0, 0, 29, 29
    cntlzw r0, r0
    srwi r3, r0, 5
    blr
}

asm void fn_8008EC04() {
    nofralloc
    slwi r0, r3, 2
    la r3, lbl_80277190(r13)
    lwzx r0, r3, r0
    rlwinm r0, r0, 0, 30, 30
    cntlzw r0, r0
    srwi r3, r0, 5
    blr
}

asm void fn_8008EC20() {
    nofralloc
    slwi r0, r3, 2
    la r3, lbl_80277190(r13)
    lwzx r0, r3, r0
    clrlwi r0, r0, 31
    cntlzw r0, r0
    srwi r3, r0, 5
    blr
}

asm void _CARDProbeAndSet2() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    stw r28, 0x10(r1)
    mr r28, r3
    bl CARDProbe
    mr r29, r3
    cmpwi r29, 0x1
    bne lbl_8008EC90
    slwi r6, r28, 2
    la r5, lbl_80277190(r13)
    lwzx r4, r5, r6
    li r0, 0x0
    la r3, lbl_80277160(r13)
    ori r4, r4, 0x1
    stwx r0, r3, r6
    stwx r4, r5, r6
    b lbl_8008ECC0
lbl_8008EC90:
    slwi r30, r28, 2
    la r31, lbl_80277190(r13)
    lwzx r0, r31, r30
    rlwinm. r0, r0, 0, 30, 30
    beq lbl_8008ECAC
    mr r3, r28
    bl memory_card_unmount
lbl_8008ECAC:
    li r4, 0x0
    li r0, 0x4
    la r3, lbl_80277160(r13)
    stwx r4, r31, r30
    stwx r0, r3, r30
lbl_8008ECC0:
    lwz r0, 0x24(r1)
    mr r3, r29
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void _CARDProbeAndSet() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    bl CARDProbe
    cmpwi r3, 0x1
    bne lbl_8008ED24
    slwi r7, r31, 2
    li r6, 0x1
    la r5, lbl_80277190(r13)
    li r0, 0x0
    la r4, lbl_80277160(r13)
    stwx r6, r5, r7
    stwx r0, r4, r7
    b lbl_8008ED40
lbl_8008ED24:
    slwi r7, r31, 2
    li r6, 0x0
    la r5, lbl_80277190(r13)
    li r0, 0x4
    la r4, lbl_80277160(r13)
    stwx r6, r5, r7
    stwx r0, r4, r7
lbl_8008ED40:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008ED54() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r3, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    beq lbl_8008ED88
    lwz r0, lbl_80276968(r13)
    cmpwi r0, 0x0
    beq lbl_8008ED88
    bl CARDInit
    li r0, 0x0
    stw r0, lbl_80276968(r13)
lbl_8008ED88:
    lis r3, lbl_8022C2C0@ha
    li r30, 0x0
    addi r31, r3, lbl_8022C2C0@l
    lis r3, 0x1
    addis r7, r31, 0x1
    li r11, -0x1
    subi r12, r3, 0x1
    la r10, lbl_80277184(r13)
    la r9, lbl_8027718C(r13)
    la r8, lbl_80277190(r13)
    la r6, lbl_80277178(r13)
    la r5, lbl_80277170(r13)
    la r4, lbl_80277168(r13)
    la r3, lbl_80277160(r13)
    subi r0, r7, 0x6000
    la r7, lbl_8027717C(r13)
    stw r30, lbl_80277184(r13)
    sth r30, lbl_8027718C(r13)
    stw r30, lbl_80277190(r13)
    stw r31, lbl_8027717C(r13)
    sth r12, lbl_80277178(r13)
    stw r11, lbl_80277170(r13)
    stw r30, lbl_80277168(r13)
    stw r30, lbl_80277160(r13)
    stw r30, 0x4(r10)
    sth r30, 0x2(r9)
    stw r30, 0x4(r8)
    stw r0, 0x4(r7)
    sth r12, 0x2(r6)
    stw r11, 0x4(r5)
    stw r30, 0x4(r4)
    stw r30, 0x4(r3)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008EE20() {
    nofralloc
    la r4, lbl_80277190(r13)
    lwz r3, 0x4(r4)
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_8008EE40
    li r0, 0x3
    la r3, lbl_80277160(r13)
    stw r0, 0x4(r3)
    b lbl_8008EE64
lbl_8008EE40:
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_8008EE58
    li r0, 0x2
    la r3, lbl_80277160(r13)
    stw r0, 0x4(r3)
    b lbl_8008EE64
lbl_8008EE58:
    li r0, 0x1
    la r3, lbl_80277160(r13)
    stw r0, 0x4(r3)
lbl_8008EE64:
    li r0, 0x0
    stw r0, 0x4(r4)
    blr
}

asm void fn_8008EE70() {
    nofralloc
    lwz r3, lbl_80277190(r13)
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_8008EE88
    li r0, 0x3
    stw r0, lbl_80277160(r13)
    b lbl_8008EEA4
lbl_8008EE88:
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_8008EE9C
    li r0, 0x2
    stw r0, lbl_80277160(r13)
    b lbl_8008EEA4
lbl_8008EE9C:
    li r0, 0x1
    stw r0, lbl_80277160(r13)
lbl_8008EEA4:
    li r0, 0x0
    stw r0, lbl_80277190(r13)
    blr
}

asm void fn_8008EEB0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lbz r0, 0x43(r3)
    slwi r0, r0, 3
    add r6, r3, r0
    lwz r0, 0x80(r6)
    lwz r4, 0x70(r6)
    lwz r3, 0x84(r6)
    lwz r5, 0x74(r6)
    xor r0, r0, r4
    xor r3, r3, r5
    or. r0, r3, r0
    beq lbl_8008EEF8
    stw r5, 0x84(r6)
    lis r3, 0x800
    stw r4, 0x80(r6)
    bl fn_800907E0
lbl_8008EEF8:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008EF08() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    li r3, 0x20
    bl fn_800907BC
    cmpwi r3, 0x0
    bne lbl_8008EF60
    lbz r0, 0x43(r31)
    slwi r0, r0, 3
    add r3, r31, r0
    lwz r4, 0x80(r3)
    lwz r0, 0x70(r3)
    lwz r5, 0x84(r3)
    lwz r3, 0x74(r3)
    xor r0, r4, r0
    xor r3, r5, r3
    or. r0, r3, r0
    beq lbl_8008EF7C
    li r3, 0x1
    b lbl_8008EF80
lbl_8008EF60:
    lbz r0, 0x43(r31)
    slwi r0, r0, 3
    add r4, r31, r0
    lwz r0, 0x70(r4)
    lwz r3, 0x74(r4)
    stw r3, 0x84(r4)
    stw r0, 0x80(r4)
lbl_8008EF7C:
    li r3, 0x0
lbl_8008EF80:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008EF94() {
    nofralloc
    stwu r1, -0x80(r1)
    mflr r0
    stw r0, 0x84(r1)
    stw r31, 0x7c(r1)
    li r31, 0x0
    stw r30, 0x78(r1)
    mr r30, r3
lbl_8008EFB0:
    lbz r3, 0x43(r30)
    bl fn_8008EC20
    cmpwi r3, 0x0
    beq lbl_8008EFC8
    li r3, 0x1
    b lbl_8008F058
lbl_8008EFC8:
    lbz r3, 0x43(r30)
    mr r4, r31
    addi r5, r1, 0x8
    bl CARDGetStatus
    cmpwi r3, -0x1
    beq lbl_8008EFC8
    cmpwi r3, 0x0
    bne lbl_8008F048
    li r3, 0x40
    bl fn_8000B0A8
    cmpwi r3, 0x0
    bne lbl_8008F048
    lbz r0, 0x30(r1)
    cmplwi r0, 0x47
    bne lbl_8008F048
    lbz r0, 0x31(r1)
    cmplwi r0, 0x33
    bne lbl_8008F048
    lbz r0, 0x32(r1)
    cmplwi r0, 0x4e
    bne lbl_8008F048
    lbz r0, 0x33(r1)
    cmplwi r0, 0x4a
    bne lbl_8008F048
    lbz r0, 0x34(r1)
    cmplwi r0, 0x44
    bne lbl_8008F048
    lbz r0, 0x35(r1)
    cmplwi r0, 0x41
    bne lbl_8008F048
    li r3, 0x40
    bl fn_8000B0D4
lbl_8008F048:
    addi r31, r31, 0x1
    cmpwi r31, 0x7f
    blt lbl_8008EFB0
    li r3, 0x0
lbl_8008F058:
    lwz r0, 0x84(r1)
    lwz r31, 0x7c(r1)
    lwz r30, 0x78(r1)
    mtlr r0
    addi r1, r1, 0x80
    blr
}

asm void fn_8008F070() {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stw r31, 0x5c(r1)
    stw r30, 0x58(r1)
    mr r30, r3
    bl fn_8008F680
    lwz r0, 0xa4(r30)
    cmplwi r0, 0x0
    beq lbl_8008F150
    li r31, 0x0
lbl_8008F09C:
    lbz r3, 0x43(r30)
    bl fn_8008EC20
    cmpwi r3, 0x0
    beq lbl_8008F0B4
    li r3, 0x1
    b lbl_8008F270
lbl_8008F0B4:
    lbz r3, 0x43(r30)
    mr r4, r31
    lwz r5, 0xa4(r30)
    bl CARDGetStatus
    cmpwi r3, -0x1
    stw r3, 0x48(r30)
    beq lbl_8008F0B4
    lwz r0, 0x48(r30)
    cmpwi r0, 0x0
    bne lbl_8008F144
    li r0, 0x0
    addi r3, r1, 0x2c
    stw r0, 0x48(r30)
    addi r5, r30, 0x20
    la r4, lbl_80279380(r2)
    la r6, lbl_80279388(r2)
    crclr 6
    bl sprintf
    lwz r3, 0xa4(r30)
    addi r4, r1, 0x2c
    bl strcmp
    cmpwi r3, 0x0
    bne lbl_8008F118
    li r0, 0x1
    stw r0, 0x48(r30)
lbl_8008F118:
    lwz r0, 0x48(r30)
    cmpwi r0, 0x0
    beq lbl_8008F144
    lbz r4, 0x41(r30)
    mr r3, r30
    lhz r5, 0xb0(r30)
    li r7, 0x0
    lwz r6, 0x9c(r30)
    bl fn_8008F288
    cmpwi r3, 0x0
    beq lbl_8008F150
lbl_8008F144:
    addi r31, r31, 0x1
    cmpwi r31, 0x7f
    blt lbl_8008F09C
lbl_8008F150:
    lwz r0, 0xc4(r30)
    cmplwi r0, 0x0
    beq lbl_8008F26C
    lbz r0, 0xb4(r30)
    cmplwi r0, 0x0
    beq lbl_8008F26C
    li r31, 0x0
lbl_8008F16C:
    lbz r3, 0x43(r30)
    bl fn_8008EC20
    cmpwi r3, 0x0
    beq lbl_8008F184
    li r3, 0x1
    b lbl_8008F270
lbl_8008F184:
    lbz r0, 0xb5(r30)
    mr r4, r31
    lwz r5, 0xc4(r30)
    mulli r0, r0, 0x6c
    lbz r3, 0x43(r30)
    add r5, r5, r0
    bl CARDGetStatus
    cmpwi r3, -0x1
    stw r3, 0x48(r30)
    beq lbl_8008F184
    lwz r0, 0x48(r30)
    cmpwi r0, 0x0
    bne lbl_8008F260
    li r0, 0x0
    addi r3, r1, 0x8
    stw r0, 0x48(r30)
    addi r5, r30, 0x20
    la r4, lbl_80279380(r2)
    la r6, lbl_80279388(r2)
    crclr 6
    bl sprintf
    lbz r0, 0xb5(r30)
    addi r4, r30, 0x20
    lwz r3, 0xc4(r30)
    mulli r0, r0, 0x6c
    add r3, r3, r0
    bl strstr
    cmplwi r3, 0x0
    beq lbl_8008F220
    lbz r0, 0xb5(r30)
    addi r4, r1, 0x8
    lwz r3, 0xc4(r30)
    mulli r0, r0, 0x6c
    add r3, r3, r0
    bl strcmp
    cmpwi r3, 0x0
    beq lbl_8008F220
    li r0, 0x1
    stw r0, 0x48(r30)
lbl_8008F220:
    lwz r0, 0x48(r30)
    cmpwi r0, 0x0
    beq lbl_8008F260
    lbz r4, 0x41(r30)
    mr r3, r30
    lhz r5, 0xd0(r30)
    li r7, 0x1
    lwz r6, 0xb8(r30)
    bl fn_8008F288
    lbz r3, 0xb5(r30)
    addi r0, r3, 0x1
    stb r0, 0xb5(r30)
    lbz r3, 0xb5(r30)
    lbz r0, 0xb4(r30)
    cmplw r3, r0
    bge lbl_8008F26C
lbl_8008F260:
    addi r31, r31, 0x1
    cmpwi r31, 0x7f
    blt lbl_8008F16C
lbl_8008F26C:
    li r3, 0x0
lbl_8008F270:
    lwz r0, 0x64(r1)
    lwz r31, 0x5c(r1)
    lwz r30, 0x58(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void fn_8008F288() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    mr. r28, r7
    mr r25, r3
    mr r26, r5
    mr r27, r6
    beq lbl_8008F308
    lwz r3, 0xc4(r25)
    cmplwi r3, 0x0
    bne lbl_8008F2C0
    li r3, 0x1
    b lbl_8008F66C
lbl_8008F2C0:
    lbz r0, 0xb5(r25)
    addi r5, r1, 0x8
    mulli r0, r0, 0x6c
    add r30, r3, r0
    add r3, r30, r4
    li r4, 0x2
    bl fn_8008F778
    lbz r4, 0xb5(r25)
    lwz r3, 0xc0(r25)
    lwz r0, 0x8(r1)
    stbx r4, r3, r0
    lwz r4, 0xc8(r25)
    lwz r0, 0x8(r1)
    lwz r3, 0xcc(r25)
    mr r29, r4
    mullw r0, r4, r0
    add r31, r3, r0
    b lbl_8008F348
lbl_8008F308:
    lwz r3, 0xa4(r25)
    cmplwi r3, 0x0
    bne lbl_8008F31C
    li r3, 0x1
    b lbl_8008F66C
lbl_8008F31C:
    li r0, 0x1
    mr r30, r3
    stb r0, 0x44(r25)
    li r3, 0x20
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008F340
    lwz r31, 0x90(r25)
    b lbl_8008F344
lbl_8008F340:
    li r31, 0x0
lbl_8008F344:
    lwz r29, 0xa0(r25)
lbl_8008F348:
    lwz r3, 0x38(r30)
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    bne lbl_8008F38C
    cmpwi r28, 0x0
    beq lbl_8008F378
    lwz r4, 0xc0(r25)
    lwz r3, 0x8(r1)
    lbzx r0, r4, r3
    ori r0, r0, 0x20
    stbx r0, r4, r3
    b lbl_8008F384
lbl_8008F378:
    lbz r0, 0x44(r25)
    ori r0, r0, 0x20
    stb r0, 0x44(r25)
lbl_8008F384:
    li r3, 0x1
    b lbl_8008F66C
lbl_8008F38C:
    cmpwi r28, 0x0
    bne lbl_8008F3E8
    li r3, 0x20
    bl fn_800907BC
    cmpwi r3, 0x0
    bne lbl_8008F3D8
    lis r3, 0x4
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008F3D8
    lwz r0, 0x4c(r25)
    lwz r3, 0x24(r30)
    cmplw r0, r3
    beq lbl_8008F3D0
    lis r3, 0x8
    bl fn_800907E0
    b lbl_8008F3E0
lbl_8008F3D0:
    stw r3, 0x4c(r25)
    b lbl_8008F3E0
lbl_8008F3D8:
    lwz r0, 0x24(r30)
    stw r0, 0x4c(r25)
lbl_8008F3E0:
    lis r3, 0x4
    bl fn_800907E0
lbl_8008F3E8:
    cmplwi r31, 0x0
    beq lbl_8008F668
    bl fn_800906C0
    lbz r3, 0x43(r25)
    bl fn_8008EBB4
    mullw r3, r26, r3
    bl fn_80090570
    lwz r0, 0x98(r25)
    cmplwi r0, 0x0
    bne lbl_8008F44C
    cmpwi r28, 0x0
    beq lbl_8008F430
    lwz r4, 0xc0(r25)
    lwz r3, 0x8(r1)
    lbzx r0, r4, r3
    ori r0, r0, 0x20
    stbx r0, r4, r3
    b lbl_8008F43C
lbl_8008F430:
    lbz r0, 0x44(r25)
    ori r0, r0, 0x20
    stb r0, 0x44(r25)
lbl_8008F43C:
    li r3, 0x0
    bl fn_80090490
    li r3, 0x1
    b lbl_8008F66C
lbl_8008F44C:
    lbz r3, 0x43(r25)
    mr r4, r30
    mr r5, r26
    bl fn_8008D104
    cmpwi r3, 0x0
    beq lbl_8008F4A0
    cmpwi r28, 0x0
    beq lbl_8008F484
    lwz r4, 0xc0(r25)
    lwz r3, 0x8(r1)
    lbzx r0, r4, r3
    ori r0, r0, 0x20
    stbx r0, r4, r3
    b lbl_8008F490
lbl_8008F484:
    lbz r0, 0x44(r25)
    ori r0, r0, 0x20
    stb r0, 0x44(r25)
lbl_8008F490:
    li r3, 0x0
    bl fn_80090490
    li r3, 0x1
    b lbl_8008F66C
lbl_8008F4A0:
    lbz r3, 0x43(r25)
    mr r5, r26
    lwz r4, 0x98(r25)
    li r6, 0x0
    bl fn_8008CF68
    lbz r3, 0x43(r25)
    bl fn_8008EBC4
    cmpwi r3, 0x0
    beq lbl_8008F548
    cmpwi r28, 0x0
    beq lbl_8008F4E4
    lwz r4, 0xc0(r25)
    lwz r3, 0x8(r1)
    lbzx r0, r4, r3
    ori r0, r0, 0x20
    stbx r0, r4, r3
    b lbl_8008F4F0
lbl_8008F4E4:
    lbz r0, 0x44(r25)
    ori r0, r0, 0x20
    stb r0, 0x44(r25)
lbl_8008F4F0:
    li r3, 0x0
    bl fn_80090490
    li r3, 0x1
    b lbl_8008F66C
    b lbl_8008F548
lbl_8008F504:
    cmpwi r3, 0x1
    beq lbl_8008F548
    cmpwi r28, 0x0
    beq lbl_8008F52C
    lwz r4, 0xc0(r25)
    lwz r3, 0x8(r1)
    lbzx r0, r4, r3
    ori r0, r0, 0x20
    stbx r0, r4, r3
    b lbl_8008F538
lbl_8008F52C:
    lbz r0, 0x44(r25)
    ori r0, r0, 0x20
    stb r0, 0x44(r25)
lbl_8008F538:
    li r3, 0x0
    bl fn_80090490
    li r3, 0x1
    b lbl_8008F66C
lbl_8008F548:
    lbz r3, 0x43(r25)
    mr r5, r26
    lwz r4, 0x98(r25)
    li r6, 0x0
    bl fn_8008CF28
    cmpwi r3, 0x0
    bne lbl_8008F504
    lbz r3, 0x43(r25)
    bl memory_card_close
    lbz r3, 0x43(r25)
    bl fn_8008EBB4
    mullw r4, r26, r3
    lwz r3, 0x98(r25)
    subi r4, r4, 0x4
    bl fn_8008D480
    slwi r4, r26, 13
    lwz r6, 0x98(r25)
    subi r0, r4, 0x4
    lwzx r0, r6, r0
    cmplw r3, r0
    beq lbl_8008F5D8
    cmpwi r28, 0x0
    beq lbl_8008F5BC
    lwz r4, 0xc0(r25)
    lwz r3, 0x8(r1)
    lbzx r0, r4, r3
    ori r0, r0, 0x20
    stbx r0, r4, r3
    b lbl_8008F5C8
lbl_8008F5BC:
    lbz r0, 0x44(r25)
    ori r0, r0, 0x20
    stb r0, 0x44(r25)
lbl_8008F5C8:
    li r3, 0x0
    bl fn_80090490
    li r3, 0x1
    b lbl_8008F66C
lbl_8008F5D8:
    mr r3, r31
    mr r5, r29
    add r4, r6, r27
    bl memcpy
    mr r3, r31
    mr r4, r29
    bl DCStoreRange
    cmpwi r28, 0x0
    beq lbl_8008F658
    li r3, 0x1
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8008F660
    lis r3, lbl_8022342C@ha
    lbz r4, 0x5(r31)
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0xc68(r3)
    cmpw r4, r0
    beq lbl_8008F660
    lwz r0, 0x4c(r25)
    lwz r3, 0x24(r30)
    cmplw r0, r3
    bge lbl_8008F640
    stw r3, 0x4c(r25)
    lbz r0, 0x5(r31)
    stb r0, 0x45(r25)
lbl_8008F640:
    lwz r4, 0xc0(r25)
    lwz r3, 0x8(r1)
    lbzx r0, r4, r3
    ori r0, r0, 0x10
    stbx r0, r4, r3
    b lbl_8008F660
lbl_8008F658:
    lbz r0, 0x5(r31)
    stb r0, 0x45(r25)
lbl_8008F660:
    bl fn_80090514
    bl fn_8009067C
lbl_8008F668:
    li r3, 0x0
lbl_8008F66C:
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8008F680() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, 0xfff8
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    subi r3, r4, 0x1
    bl fn_800907CC
    li r4, 0x80
    li r0, 0x0
    stb r4, 0x44(r31)
    stb r0, 0xb5(r31)
    lbz r0, 0xb4(r31)
    cmplwi r0, 0x0
    beq lbl_8008F6F0
    li r6, 0x0
    b lbl_8008F6D0
lbl_8008F6C4:
    lwz r3, 0xc0(r31)
    stbx r4, r3, r6
    addi r6, r6, 0x1
lbl_8008F6D0:
    lbz r5, 0xb4(r31)
    cmpw r6, r5
    blt lbl_8008F6C4
    lwz r0, 0xc8(r31)
    li r4, 0x0
    lwz r3, 0xcc(r31)
    mullw r5, r0, r5
    bl memset
lbl_8008F6F0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008F704() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmpwi r5, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    beq lbl_8008F744
    lbz r6, 0xb6(r31)
    addi r5, r31, 0x20
    la r4, lbl_8027938C(r2)
    crclr 6
    bl sprintf
    lhz r0, 0xd0(r31)
    sth r0, 0xb2(r31)
    lhz r3, 0xb2(r31)
    b lbl_8008F764
lbl_8008F744:
    addi r5, r31, 0x20
    la r4, lbl_80279380(r2)
    la r6, lbl_80279388(r2)
    crclr 6
    bl sprintf
    lhz r0, 0xb0(r31)
    sth r0, 0xb2(r31)
    lhz r3, 0xb2(r31)
lbl_8008F764:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008F778() {
    nofralloc
    clrlwi. r0, r4, 16
    srawi r6, r4, 16
    li r7, 0x0
    li r4, 0x0
    mtctr r0
    ble lbl_8008F80C
lbl_8008F790:
    cmpwi r6, 0x0
    lbz r0, 0x0(r3)
    beq lbl_8008F7E8
    cmpwi r4, 0x0
    beq lbl_8008F7A8
    slwi r7, r7, 4
lbl_8008F7A8:
    clrlwi r0, r0, 24
    cmplwi r0, 0x61
    blt lbl_8008F7C0
    add r7, r0, r7
    subi r7, r7, 0x30
    b lbl_8008F800
lbl_8008F7C0:
    cmplwi r0, 0x41
    blt lbl_8008F7D4
    add r7, r0, r7
    subi r7, r7, 0x30
    b lbl_8008F800
lbl_8008F7D4:
    cmplwi r0, 0x30
    blt lbl_8008F800
    add r7, r0, r7
    subi r7, r7, 0x30
    b lbl_8008F800
lbl_8008F7E8:
    cmpwi r4, 0x0
    beq lbl_8008F7F4
    mulli r7, r7, 0xa
lbl_8008F7F4:
    clrlwi r0, r0, 24
    add r7, r0, r7
    subi r7, r7, 0x30
lbl_8008F800:
    addi r4, r4, 0x1
    addi r3, r3, 0x1
    bdnz lbl_8008F790
lbl_8008F80C:
    stw r7, 0x0(r5)
    blr
}

asm void fn_8008F814() {
    nofralloc
    lbz r6, 0x17(r3)
    li r0, 0x0
    cmplwi r6, 0x0
    beq lbl_8008F950
    lis r7, lbl_80222E70@ha
    lis r6, 0x1
    addi r7, r7, lbl_80222E70@l
    lwz r7, 0x20(r7)
    addi r6, r6, 0x8
    and. r6, r7, r6
    beq lbl_8008F854
    lbz r6, 0x14(r3)
    li r0, -0x1
    subi r6, r6, 0x1
    stb r6, 0x14(r3)
    b lbl_8008F874
lbl_8008F854:
    lis r6, 0x2
    addi r6, r6, 0x4
    and. r6, r7, r6
    beq lbl_8008F874
    lbz r6, 0x14(r3)
    li r0, 0x1
    addi r6, r6, 0x1
    stb r6, 0x14(r3)
lbl_8008F874:
    lbz r7, 0x14(r3)
    extsb. r6, r7
    bge lbl_8008F88C
    lbz r6, 0x17(r3)
    stb r6, 0x14(r3)
    b lbl_8008F8A4
lbl_8008F88C:
    lbz r6, 0x17(r3)
    extsb r7, r7
    cmpw r7, r6
    ble lbl_8008F8A4
    li r6, 0x0
    stb r6, 0x14(r3)
lbl_8008F8A4:
    lbz r8, 0x42(r3)
    cmplwi r8, 0x0
    beq lbl_8008F950
    cmplwi r8, 0x11
    bne lbl_8008F8C4
    li r6, 0x2
    stb r6, 0x14(r3)
    b lbl_8008F950
lbl_8008F8C4:
    cmpwi r0, -0x1
    bne lbl_8008F90C
    cmplwi r8, 0x10
    bne lbl_8008F8EC
    lbz r7, 0x14(r3)
    cmpwi r7, 0x1
    bne lbl_8008F8EC
    subi r6, r7, 0x1
    stb r6, 0x14(r3)
    b lbl_8008F950
lbl_8008F8EC:
    cmplwi r8, 0x1
    bne lbl_8008F950
    lbz r6, 0x14(r3)
    extsb. r6, r6
    bne lbl_8008F950
    lbz r6, 0x17(r3)
    stb r6, 0x14(r3)
    b lbl_8008F950
lbl_8008F90C:
    cmpwi r0, 0x1
    bne lbl_8008F950
    cmplwi r8, 0x10
    bne lbl_8008F934
    lbz r7, 0x14(r3)
    cmpwi r7, 0x1
    bne lbl_8008F934
    addi r6, r7, 0x1
    stb r6, 0x14(r3)
    b lbl_8008F950
lbl_8008F934:
    cmplwi r8, 0x1
    bne lbl_8008F950
    lbz r7, 0x14(r3)
    extsb. r6, r7
    bne lbl_8008F950
    addi r6, r7, 0x1
    stb r6, 0x14(r3)
lbl_8008F950:
    cmpwi r0, 0x0
    bne lbl_8008F99C
    cmplwi r4, 0x0
    beq lbl_8008F97C
    lis r3, lbl_80222E70@ha
    addi r3, r3, lbl_80222E70@l
    lwz r3, 0x28(r3)
    and. r3, r3, r4
    beq lbl_8008F97C
    li r0, 0xa
    b lbl_8008F99C
lbl_8008F97C:
    cmplwi r5, 0x0
    beq lbl_8008F99C
    lis r3, lbl_80222E70@ha
    addi r3, r3, lbl_80222E70@l
    lwz r3, 0x28(r3)
    and. r3, r3, r5
    beq lbl_8008F99C
    li r0, -0xa
lbl_8008F99C:
    mr r3, r0
    blr
}

asm void fn_8008F9A4() {
    nofralloc
    lbz r6, 0x17(r3)
    li r0, 0x0
    cmplwi r6, 0x0
    beq lbl_8008FA80
    lis r7, lbl_80222E70@ha
    lis r6, 0x1
    addi r7, r7, lbl_80222E70@l
    lwz r7, 0x20(r7)
    addi r6, r6, 0x8
    and. r6, r7, r6
    beq lbl_8008F9E4
    lbz r6, 0x14(r3)
    li r0, -0x1
    subi r6, r6, 0x1
    stb r6, 0x14(r3)
    b lbl_8008FA04
lbl_8008F9E4:
    lis r6, 0x2
    addi r6, r6, 0x4
    and. r6, r7, r6
    beq lbl_8008FA04
    lbz r6, 0x14(r3)
    li r0, 0x1
    addi r6, r6, 0x1
    stb r6, 0x14(r3)
lbl_8008FA04:
    lbz r7, 0x14(r3)
    extsb. r6, r7
    bge lbl_8008FA44
    lis r7, lbl_80222E70@ha
    lis r6, 0x1
    addi r7, r7, lbl_80222E70@l
    lwz r7, 0x28(r7)
    addi r6, r6, 0x8
    and. r6, r7, r6
    beq lbl_8008FA38
    lbz r6, 0x17(r3)
    stb r6, 0x14(r3)
    b lbl_8008FA80
lbl_8008FA38:
    li r6, 0x0
    stb r6, 0x14(r3)
    b lbl_8008FA80
lbl_8008FA44:
    lbz r8, 0x17(r3)
    extsb r6, r7
    cmpw r6, r8
    ble lbl_8008FA80
    lis r7, lbl_80222E70@ha
    lis r6, 0x2
    addi r7, r7, lbl_80222E70@l
    lwz r7, 0x28(r7)
    addi r6, r6, 0x4
    and. r6, r7, r6
    beq lbl_8008FA7C
    li r6, 0x0
    stb r6, 0x14(r3)
    b lbl_8008FA80
lbl_8008FA7C:
    stb r8, 0x14(r3)
lbl_8008FA80:
    cmpwi r0, 0x0
    bne lbl_8008FACC
    cmplwi r4, 0x0
    beq lbl_8008FAAC
    lis r3, lbl_80222E70@ha
    addi r3, r3, lbl_80222E70@l
    lwz r3, 0x28(r3)
    and. r3, r3, r4
    beq lbl_8008FAAC
    li r0, 0xa
    b lbl_8008FACC
lbl_8008FAAC:
    cmplwi r5, 0x0
    beq lbl_8008FACC
    lis r3, lbl_80222E70@ha
    addi r3, r3, lbl_80222E70@l
    lwz r3, 0x28(r3)
    and. r3, r3, r5
    beq lbl_8008FACC
    li r0, -0xa
lbl_8008FACC:
    mr r3, r0
    blr
}

asm void MsgMoveCursor() {
    nofralloc
    lbz r6, 0x17(r3)
    li r0, 0x0
    cmplwi r6, 0x0
    beq lbl_8008FBA8
    lis r7, lbl_80222E70@ha
    lis r6, 0x1
    addi r7, r7, lbl_80222E70@l
    lwz r7, 0x20(r7)
    addi r6, r6, 0x8
    and. r6, r7, r6
    beq lbl_8008FB14
    lbz r6, 0x14(r3)
    li r0, -0x1
    subi r6, r6, 0x1
    stb r6, 0x14(r3)
    b lbl_8008FB34
lbl_8008FB14:
    lis r6, 0x2
    addi r6, r6, 0x4
    and. r6, r7, r6
    beq lbl_8008FB34
    lbz r6, 0x14(r3)
    li r0, 0x1
    addi r6, r6, 0x1
    stb r6, 0x14(r3)
lbl_8008FB34:
    lwz r6, 0x10(r3)
    clrlwi. r6, r6, 31
    beq lbl_8008FB74
    lbz r7, 0x14(r3)
    extsb. r6, r7
    bge lbl_8008FB58
    lbz r6, 0x17(r3)
    stb r6, 0x14(r3)
    b lbl_8008FBA8
lbl_8008FB58:
    lbz r6, 0x17(r3)
    extsb r7, r7
    cmpw r7, r6
    ble lbl_8008FBA8
    li r6, 0x0
    stb r6, 0x14(r3)
    b lbl_8008FBA8
lbl_8008FB74:
    lbz r7, 0x14(r3)
    extsb. r6, r7
    bge lbl_8008FB90
    li r6, 0x0
    li r0, -0x2
    stb r6, 0x14(r3)
    b lbl_8008FBA8
lbl_8008FB90:
    lbz r8, 0x17(r3)
    extsb r6, r7
    cmpw r6, r8
    ble lbl_8008FBA8
    stb r8, 0x14(r3)
    li r0, 0x2
lbl_8008FBA8:
    cmpwi r0, 0x0
    bne lbl_8008FBF4
    cmplwi r4, 0x0
    beq lbl_8008FBD4
    lis r3, lbl_80222E70@ha
    addi r3, r3, lbl_80222E70@l
    lwz r3, 0x28(r3)
    and. r3, r3, r4
    beq lbl_8008FBD4
    li r0, 0xa
    b lbl_8008FBF4
lbl_8008FBD4:
    cmplwi r5, 0x0
    beq lbl_8008FBF4
    lis r3, lbl_80222E70@ha
    addi r3, r3, lbl_80222E70@l
    lwz r3, 0x28(r3)
    and. r3, r3, r5
    beq lbl_8008FBF4
    li r0, -0xa
lbl_8008FBF4:
    mr r3, r0
    blr
}

asm void fn_8008FBFC() {
    nofralloc
    stwu r1, -0x120(r1)
    mflr r0
    stw r0, 0x124(r1)
    stw r31, 0x11c(r1)
    mr r31, r3
    stw r30, 0x118(r1)
    stw r29, 0x114(r1)
    mr r29, r5
    stw r28, 0x110(r1)
    mr r28, r4
    slwi r0, r28, 4
    lwz r4, 0xe0(r3)
    li r3, 0x0
    add r30, r4, r0
    bl do_nothing
    mr r3, r29
    bl set_text_color
    lis r3, 0x5555
    lbz r0, 0xd6(r31)
    addi r3, r3, 0x5556
    mulhw r3, r3, r0
    srwi r0, r3, 31
    add r0, r3, r0
    clrlwi r3, r0, 24
    bl fn_800849BC
    lwz r3, 0x0(r30)
    cmplwi r3, 0x0
    beq lbl_8008FC74
    bl set_text_p
    b lbl_8008FC7C
lbl_8008FC74:
    la r3, lbl_80276978(r13)
    bl set_text_p
lbl_8008FC7C:
    lwz r3, 0x4(r30)
    cmplwi r3, 0x0
    beq lbl_8008FC8C
    bl set_text_p
lbl_8008FC8C:
    addi r0, r28, 0x1
    cmplwi r0, 0xf
    blt lbl_8008FD20
    lwz r3, 0x8(r30)
    cmplwi r3, 0x0
    beq lbl_8008FCA8
    bl set_text_p
lbl_8008FCA8:
    lwz r6, 0xc(r30)
    cmplwi r6, 0x0
    beq lbl_8008FD40
    addi r0, r28, 0x1
    cmplwi r0, 0x10
    bgt lbl_8008FCD8
    lhz r5, 0xb0(r31)
    addi r3, r1, 0x8
    la r4, lbl_80279394(r2)
    crclr 6
    bl sprintf
    b lbl_8008FD14
lbl_8008FCD8:
    cmplwi r0, 0x12
    bgt lbl_8008FCF8
    lhz r5, 0xd0(r31)
    addi r3, r1, 0x8
    la r4, lbl_80279394(r2)
    crclr 6
    bl sprintf
    b lbl_8008FD14
lbl_8008FCF8:
    lhz r5, 0xb0(r31)
    addi r3, r1, 0x8
    lhz r0, 0xd0(r31)
    la r4, lbl_80279394(r2)
    add r5, r5, r0
    crclr 6
    bl sprintf
lbl_8008FD14:
    addi r3, r1, 0x8
    bl set_text
    b lbl_8008FD40
lbl_8008FD20:
    lwz r3, 0x8(r30)
    cmplwi r3, 0x0
    beq lbl_8008FD30
    bl set_text_p
lbl_8008FD30:
    lwz r3, 0xc(r30)
    cmplwi r3, 0x0
    beq lbl_8008FD40
    bl set_text_p
lbl_8008FD40:
    li r3, 0x0
    bl fn_800849BC
    lwz r0, 0x124(r1)
    lwz r31, 0x11c(r1)
    lwz r30, 0x118(r1)
    lwz r29, 0x114(r1)
    lwz r28, 0x110(r1)
    mtlr r0
    addi r1, r1, 0x120
    blr
}

asm void fn_8008FD68() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    slwi r0, r4, 4
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r4, 0xdc(r3)
    li r3, 0x0
    add r31, r4, r0
    bl do_nothing
    la r3, lbl_80276978(r13)
    bl set_text_p
    lis r3, 0x5555
    lbz r0, 0xd6(r30)
    addi r3, r3, 0x5556
    mulhw r3, r3, r0
    srwi r0, r3, 31
    add r0, r3, r0
    clrlwi r3, r0, 24
    bl fn_800849BC
    lbz r0, 0x14(r30)
    extsb. r0, r0
    bne lbl_8008FDD4
    li r3, -0x1
    bl set_text_color
    b lbl_8008FDFC
lbl_8008FDD4:
    lbz r0, 0x42(r30)
    clrlwi. r0, r0, 31
    beq lbl_8008FDF0
    lis r3, 0x1010
    addi r3, r3, 0x40ff
    bl set_text_color
    b lbl_8008FDFC
lbl_8008FDF0:
    lis r3, 0x6060
    addi r3, r3, 0x60ff
    bl set_text_color
lbl_8008FDFC:
    lwz r3, 0x0(r31)
    cmplwi r3, 0x0
    beq lbl_8008FE0C
    bl set_text_p
lbl_8008FE0C:
    la r3, lbl_80276978(r13)
    bl set_text_p
    lbz r0, 0x14(r30)
    cmpwi r0, 0x1
    bne lbl_8008FE2C
    li r3, -0x1
    bl set_text_color
    b lbl_8008FE54
lbl_8008FE2C:
    lbz r0, 0x42(r30)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_8008FE48
    lis r3, 0x1010
    addi r3, r3, 0x40ff
    bl set_text_color
    b lbl_8008FE54
lbl_8008FE48:
    lis r3, 0x6060
    addi r3, r3, 0x60ff
    bl set_text_color
lbl_8008FE54:
    lwz r3, 0x4(r31)
    cmplwi r3, 0x0
    beq lbl_8008FE64
    bl set_text_p
lbl_8008FE64:
    la r3, lbl_80276978(r13)
    bl set_text_p
    lbz r0, 0x14(r30)
    cmpwi r0, 0x2
    bne lbl_8008FE84
    li r3, -0x1
    bl set_text_color
    b lbl_8008FE90
lbl_8008FE84:
    lis r3, 0x6060
    addi r3, r3, 0x60ff
    bl set_text_color
lbl_8008FE90:
    lwz r3, 0x8(r31)
    cmplwi r3, 0x0
    beq lbl_8008FEA0
    bl set_text_p
lbl_8008FEA0:
    li r3, 0x0
    bl fn_800849BC
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008FEC0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    slwi r0, r4, 4
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    lwz r4, 0xdc(r3)
    li r3, 0x0
    add r31, r4, r0
    bl do_nothing
    la r3, lbl_80276978(r13)
    bl set_text_p
    lbz r0, 0x14(r30)
    extsb. r0, r0
    bne lbl_8008FF2C
    lis r4, lbl_8022342C@ha
    lis r3, lbl_8020CE60@ha
    addi r4, r4, lbl_8022342C@l
    lwz r0, 0x34(r4)
    addi r3, r3, lbl_8020CE60@l
    extrwi r0, r0, 4, 27
    lbzx r3, r3, r0
    bl fn_800849BC
    li r3, -0x1
    bl set_text_color
    b lbl_8008FF40
lbl_8008FF2C:
    li r3, 0x0
    bl fn_800849BC
    lis r3, 0x4040
    addi r3, r3, 0x40ff
    bl set_text_color
lbl_8008FF40:
    lwz r3, 0x0(r31)
    cmplwi r3, 0x0
    beq lbl_8008FF50
    bl set_text_p
lbl_8008FF50:
    la r3, lbl_80276978(r13)
    bl set_text_p
    lbz r0, 0x14(r30)
    cmpwi r0, 0x1
    bne lbl_8008FF90
    lis r4, lbl_8022342C@ha
    lis r3, lbl_8020CE60@ha
    addi r4, r4, lbl_8022342C@l
    lwz r0, 0x34(r4)
    addi r3, r3, lbl_8020CE60@l
    extrwi r0, r0, 4, 27
    lbzx r3, r3, r0
    bl fn_800849BC
    li r3, -0x1
    bl set_text_color
    b lbl_8008FFA4
lbl_8008FF90:
    li r3, 0x0
    bl fn_800849BC
    lis r3, 0x4040
    addi r3, r3, 0x40ff
    bl set_text_color
lbl_8008FFA4:
    lwz r3, 0x4(r31)
    cmplwi r3, 0x0
    beq lbl_8008FFB4
    bl set_text_p
lbl_8008FFB4:
    la r3, lbl_80276978(r13)
    bl set_text_p
    lbz r0, 0x14(r30)
    cmpwi r0, 0x2
    bne lbl_8008FFF4
    lis r4, lbl_8022342C@ha
    lis r3, lbl_8020CE60@ha
    addi r4, r4, lbl_8022342C@l
    lwz r0, 0x34(r4)
    addi r3, r3, lbl_8020CE60@l
    extrwi r0, r0, 4, 27
    lbzx r3, r3, r0
    bl fn_800849BC
    li r3, -0x1
    bl set_text_color
    b lbl_80090008
lbl_8008FFF4:
    li r3, 0x0
    bl fn_800849BC
    lis r3, 0x4040
    addi r3, r3, 0x40ff
    bl set_text_color
lbl_80090008:
    lwz r3, 0x8(r31)
    cmplwi r3, 0x0
    beq lbl_80090018
    bl set_text_p
lbl_80090018:
    la r3, lbl_80276978(r13)
    bl set_text_p
    lbz r0, 0x14(r30)
    cmpwi r0, 0x3
    bne lbl_80090058
    lis r4, lbl_8022342C@ha
    lis r3, lbl_8020CE60@ha
    addi r4, r4, lbl_8022342C@l
    lwz r0, 0x34(r4)
    addi r3, r3, lbl_8020CE60@l
    extrwi r0, r0, 4, 27
    lbzx r3, r3, r0
    bl fn_800849BC
    li r3, -0x1
    bl set_text_color
    b lbl_8009006C
lbl_80090058:
    li r3, 0x0
    bl fn_800849BC
    lis r3, 0x4040
    addi r3, r3, 0x40ff
    bl set_text_color
lbl_8009006C:
    lwz r3, 0xc(r31)
    cmplwi r3, 0x0
    beq lbl_8009007C
    bl set_text_p
lbl_8009007C:
    li r3, 0x0
    bl fn_800849BC
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8009009C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    slwi r0, r4, 4
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r5
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r4, 0xd8(r3)
    li r3, 0x0
    add r31, r4, r0
    bl do_nothing
    mr r3, r30
    bl set_text_color
    lis r3, 0x5555
    lbz r0, 0xd6(r29)
    addi r3, r3, 0x5556
    mulhw r3, r3, r0
    srwi r0, r3, 31
    add r0, r3, r0
    clrlwi r3, r0, 24
    bl fn_800849BC
    lwz r3, 0x0(r31)
    cmplwi r3, 0x0
    beq lbl_8009010C
    bl set_text_p
    b lbl_80090114
lbl_8009010C:
    la r3, lbl_80276978(r13)
    bl set_text_p
lbl_80090114:
    lwz r3, 0x4(r31)
    cmplwi r3, 0x0
    beq lbl_80090124
    bl set_text_p
lbl_80090124:
    lwz r3, 0x8(r31)
    cmplwi r3, 0x0
    beq lbl_80090134
    bl set_text_p
lbl_80090134:
    lwz r3, 0xc(r31)
    cmplwi r3, 0x0
    beq lbl_80090144
    bl set_text_p
lbl_80090144:
    li r3, 0x0
    bl fn_800849BC
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80090168() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r3, 0x10(r3)
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_80090274
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_800901A8
    lwz r3, 0xd8(r29)
    addi r31, r3, 0x20
    b lbl_800901EC
lbl_800901A8:
    rlwinm. r0, r3, 0, 28, 28
    beq lbl_800901BC
    lwz r3, 0xd8(r29)
    addi r31, r3, 0x30
    b lbl_800901EC
lbl_800901BC:
    rlwinm. r0, r3, 0, 27, 27
    beq lbl_800901D0
    lwz r3, 0xd8(r29)
    addi r31, r3, 0x40
    b lbl_800901EC
lbl_800901D0:
    rlwinm. r0, r3, 0, 26, 26
    beq lbl_800901E4
    lwz r3, 0xd8(r29)
    addi r31, r3, 0x50
    b lbl_800901EC
lbl_800901E4:
    lwz r3, 0xd8(r29)
    addi r31, r3, 0x10
lbl_800901EC:
    li r3, 0x0
    bl do_nothing
    li r3, -0x1
    bl set_text_color
    mr r4, r30
    li r3, 0x10
    bl set_text_position_2
    lis r3, 0x5555
    lbz r0, 0xd6(r29)
    addi r3, r3, 0x5556
    mulhw r3, r3, r0
    srwi r0, r3, 31
    add r0, r3, r0
    clrlwi r3, r0, 24
    bl fn_800849BC
    lwz r3, 0x0(r31)
    cmplwi r3, 0x0
    beq lbl_80090238
    bl set_text_p
lbl_80090238:
    lwz r3, 0x4(r31)
    cmplwi r3, 0x0
    beq lbl_80090248
    bl set_text_p
lbl_80090248:
    lwz r3, 0x8(r31)
    cmplwi r3, 0x0
    beq lbl_80090258
    bl set_text_p
lbl_80090258:
    lwz r3, 0xc(r31)
    cmplwi r3, 0x0
    beq lbl_80090268
    bl set_text_p
lbl_80090268:
    li r3, 0x0
    bl fn_800849BC
    bl fn_800827DC
lbl_80090274:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80090290() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    lwz r31, 0xd8(r3)
    li r3, 0x0
    bl do_nothing
    li r3, -0x1
    bl set_text_color
    mr r4, r30
    li r3, 0x10
    bl set_text_position_2
    lbz r0, 0x43(r29)
    cmplwi r0, 0x0
    beq lbl_800902F0
    lwz r3, 0x4(r31)
    cmplwi r3, 0x0
    beq lbl_80090300
    bl set_text_p
    b lbl_80090300
lbl_800902F0:
    lwz r3, 0x0(r31)
    cmplwi r3, 0x0
    beq lbl_80090300
    bl set_text_p
lbl_80090300:
    bl fn_800827DC
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80090320() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r3, 0x0
    stw r0, 0x14(r1)
    bl do_nothing
    li r3, 0x80
    bl set_text_properties
    li r3, 0x0
    bl set_text_properties
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80090354() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl fn_80082318
    li r3, 0x400
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_80090380
    li r3, -0x14
    bl fn_80082EDC
    b lbl_80090388
lbl_80090380:
    li r3, -0x4
    bl fn_80082EDC
lbl_80090388:
    li r3, -0x401
    bl fn_800907CC
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800903A0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    li r3, 0x0
    bl do_nothing
    bl fn_8008233C
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0xd0
    li r7, 0x280
    li r8, 0x1e0
    li r9, 0x0
    bl fn_80082674
    lhz r0, 0xd2(r30)
    li r3, 0x10
    extsh r4, r0
    bl set_text_position
    lbz r3, 0xd6(r30)
    lbz r4, 0xd7(r30)
    bl set_text_size
    cmplwi r31, 0x0
    beq lbl_80090418
    li r3, 0x400
    bl fn_800907E0
    b lbl_80090420
lbl_80090418:
    li r3, -0x401
    bl fn_800907CC
lbl_80090420:
    li r3, 0x400
    bl fn_800907BC
    cmpwi r3, 0x0
    beq lbl_8009043C
    li r3, 0x13
    bl set_text_properties
    b lbl_80090444
lbl_8009043C:
    li r3, 0x3
    bl set_text_properties
lbl_80090444:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8009045C() {
    nofralloc
    lis r4, lbl_8020CD78@ha
    lwzu r0, lbl_8020CD78@l(r4)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_80090480
    lbz r0, 0x43(r4)
    clrlwi r5, r3, 24
    slwi r0, r0, 1
    add r4, r4, r0
    sth r5, 0x58(r4)
lbl_80090480:
    lis r4, lbl_8020CD78@ha
    addi r4, r4, lbl_8020CD78@l
    stb r3, 0x46(r4)
    blr
}

asm void fn_80090490() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    bl fn_8009067C
    lis r3, lbl_8020CD78@ha
    addi r31, r3, lbl_8020CD78@l
    lbz r3, 0x43(r31)
    bl fn_8008EBE8
    cmpwi r3, 0x0
    bne lbl_800904CC
    lbz r3, 0x43(r31)
    bl memory_card_close
lbl_800904CC:
    lis r3, lbl_8020CD78@ha
    lwz r0, lbl_8020CD78@l(r3)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_800904E0
    bl fn_80090514
lbl_800904E0:
    cmpwi r30, 0x0
    beq lbl_800904FC
    lis r3, lbl_8020CD78@ha
    lwz r0, lbl_8020CD78@l(r3)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_800904FC
    bl fn_800905E4
lbl_800904FC:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80090514() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8020CD78@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r3, lbl_8020CD78@l
    lwz r4, 0x98(r31)
    cmplwi r4, 0x0
    beq lbl_8009054C
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stw r0, 0x98(r31)
lbl_8009054C:
    lis r3, lbl_8020CD78@ha
    lwzu r0, lbl_8020CD78@l(r3)
    rlwinm r0, r0, 0, 28, 26
    stw r0, 0x0(r3)
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80090570() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_80222BA8@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr r30, r3
    addi r3, r4, lbl_80222BA8@l
    mr r4, r30
    bl M_Alloc_Full
    lis r4, lbl_8020CD78@ha
    cmplwi r3, 0x0
    addi r31, r4, lbl_8020CD78@l
    stw r3, 0x98(r31)
    beq lbl_800905C8
    mr r5, r30
    li r4, 0x0
    bl memset
    lis r3, lbl_8020CD78@ha
    lwzu r0, lbl_8020CD78@l(r3)
    ori r0, r0, 0x10
    stw r0, 0x0(r3)
lbl_800905C8:
    lwz r0, 0x14(r1)
    lwz r3, 0x98(r31)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800905E4() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8020CD78@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r3, lbl_8020CD78@l
    lbz r3, 0x43(r31)
    bl fn_8008EC04
    cmpwi r3, 0x0
    bne lbl_80090614
    lbz r3, 0x43(r31)
    bl memory_card_unmount
lbl_80090614:
    lis r3, lbl_8020CD78@ha
    lwzu r0, lbl_8020CD78@l(r3)
    rlwinm r0, r0, 0, 29, 27
    stw r0, 0x0(r3)
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80090638() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8020CD78@ha
    stw r0, 0x14(r1)
    addi r3, r3, lbl_8020CD78@l
    lbz r3, 0x43(r3)
    bl fn_8008EC04
    cmpwi r3, 0x0
    bne lbl_8009066C
    lis r3, lbl_8020CD78@ha
    lwzu r0, lbl_8020CD78@l(r3)
    ori r0, r0, 0x8
    stw r0, 0x0(r3)
lbl_8009066C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8009067C() {
    nofralloc
    lis r3, lbl_8020CD78@ha
    addi r3, r3, lbl_8020CD78@l
    lwz r3, 0x0(r3)
    rlwinm. r0, r3, 0, 29, 29
    bne lbl_800906AC
    rlwinm. r0, r3, 0, 30, 30
    beq lbl_800906AC
    lis r3, lbl_8022342C@ha
    addi r3, r3, lbl_8022342C@l
    lwz r0, 0xc74(r3)
    rlwinm r0, r0, 0, 23, 21
    stw r0, 0xc74(r3)
lbl_800906AC:
    lis r3, lbl_8020CD78@ha
    lwzu r0, lbl_8020CD78@l(r3)
    rlwinm r0, r0, 0, 31, 28
    stw r0, 0x0(r3)
    blr
}

asm void fn_800906C0() {
    nofralloc
    lis r3, lbl_8022342C@ha
    addi r5, r3, lbl_8022342C@l
    lwz r0, 0xc74(r5)
    rlwinm. r0, r0, 0, 22, 22
    beq lbl_800906E0
    lwz r0, 0x54(r5)
    ori r0, r0, 0x4
    stw r0, 0x54(r5)
lbl_800906E0:
    lis r3, lbl_8020CD78@ha
    lwz r0, 0xc74(r5)
    addi r4, r3, lbl_8020CD78@l
    lwz r3, 0x0(r4)
    ori r0, r0, 0x200
    stw r0, 0xc74(r5)
    ori r0, r3, 0x2
    stw r0, 0x0(r4)
    blr
}

asm void fn_80090704() {
    nofralloc
    lis r5, lbl_8020CD78@ha
    addi r5, r5, lbl_8020CD78@l
    stb r3, 0xd6(r5)
    stb r4, 0xd7(r5)
    blr
}

asm void fn_80090718() {
    nofralloc
    lis r5, lbl_8020CD78@ha
    addi r5, r5, lbl_8020CD78@l
    sth r3, 0xd2(r5)
    sth r4, 0xd4(r5)
    blr
}

asm void fn_8009072C() {
    nofralloc
    lis r4, lbl_8020CD78@ha
    addi r4, r4, lbl_8020CD78@l
    stw r3, 0x90(r4)
    blr
}

asm void fn_8009073C() {
    nofralloc
    lis r6, lbl_8020CD78@ha
    addi r6, r6, lbl_8020CD78@l
    sth r3, 0xd0(r6)
    stw r4, 0xb8(r6)
    stw r5, 0xbc(r6)
    blr
}

asm void fn_80090754() {
    nofralloc
    lis r6, lbl_8020CD78@ha
    addi r6, r6, lbl_8020CD78@l
    sth r3, 0xb0(r6)
    stw r4, 0x9c(r6)
    stw r5, 0xa0(r6)
    blr
}

asm void fn_8009076C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r4, lbl_8020CD78@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    addi r3, r4, lbl_8020CD78@l
    mr r4, r31
    addi r3, r3, 0x20
    bl strcpy
    mr r3, r31
    bl strlen
    lis r4, lbl_8020CD78@ha
    addi r4, r4, lbl_8020CD78@l
    stb r3, 0x41(r4)
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800907BC() {
    nofralloc
    lis r4, lbl_8020CD78@ha
    lwz r0, lbl_8020CD78@l(r4)
    and r3, r0, r3
    blr
}

asm void fn_800907CC() {
    nofralloc
    lis r4, lbl_8020CD78@ha
    lwzu r0, lbl_8020CD78@l(r4)
    and r0, r0, r3
    stw r0, 0x0(r4)
    blr
}

asm void fn_800907E0() {
    nofralloc
    lis r4, lbl_8020CD78@ha
    lwzu r0, lbl_8020CD78@l(r4)
    or r0, r0, r3
    stw r0, 0x0(r4)
    blr
}

asm void fn_800907F4() {
    nofralloc
    lis r3, lbl_8020CD78@ha
    addi r3, r3, lbl_8020CD78@l
    blr
}

asm void fn_80090800() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r3, lbl_8020CD78@ha
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    addi r31, r3, lbl_8020CD78@l
    lwz r4, 0xa4(r31)
    cmplwi r4, 0x0
    beq lbl_80090838
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stw r0, 0xa4(r31)
lbl_80090838:
    lis r3, lbl_8020CD78@ha
    addi r31, r3, lbl_8020CD78@l
    lwz r4, 0xc0(r31)
    cmplwi r4, 0x0
    beq lbl_80090860
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stw r0, 0xc0(r31)
lbl_80090860:
    lis r3, lbl_8020CD78@ha
    addi r31, r3, lbl_8020CD78@l
    lwz r4, 0xc4(r31)
    cmplwi r4, 0x0
    beq lbl_80090888
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stw r0, 0xc4(r31)
lbl_80090888:
    lis r3, lbl_8020CD78@ha
    addi r31, r3, lbl_8020CD78@l
    lwz r4, 0xcc(r31)
    cmplwi r4, 0x0
    beq lbl_800908B0
    lis r3, lbl_80222BA8@ha
    addi r3, r3, lbl_80222BA8@l
    bl SLIB_M_Free__FUlPv
    li r0, 0x0
    stw r0, 0xcc(r31)
lbl_800908B0:
    bl fn_80090320
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_800908C8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    lis r5, 0xfcf5
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    subi r3, r5, 0x2b21
    bl fn_800907CC
    lis r3, lbl_8020CD78@ha
    lwzu r0, lbl_8020CD78@l(r3)
    li r4, 0x0
    clrlwi. r0, r0, 31
    stw r4, 0x4(r3)
    stw r4, 0x8(r3)
    sth r4, 0xc(r3)
    sth r4, 0xe(r3)
    stw r4, 0x10(r3)
    stb r4, 0x14(r3)
    stb r4, 0x15(r3)
    stb r4, 0x16(r3)
    stb r4, 0x17(r3)
    sth r4, 0x18(r3)
    sth r4, 0x1a(r3)
    sth r4, 0x1c(r3)
    sth r4, 0x1e(r3)
    stb r4, 0x20(r3)
    stb r4, 0x41(r3)
    stb r4, 0x42(r3)
    stb r4, 0x43(r3)
    stb r4, 0x44(r3)
    stb r4, 0x46(r3)
    stb r4, 0x47(r3)
    stw r4, 0x48(r3)
    stw r4, 0x50(r3)
    sth r4, 0x58(r3)
    stw r4, 0x5c(r3)
    stw r4, 0x64(r3)
    stw r4, 0x54(r3)
    sth r4, 0x5a(r3)
    stw r4, 0x60(r3)
    stw r4, 0x68(r3)
    stw r4, 0x90(r3)
    stw r4, 0x94(r3)
    stw r4, 0x98(r3)
    sth r4, 0xb0(r3)
    stw r4, 0x9c(r3)
    stw r4, 0xa0(r3)
    stb r4, 0xb5(r3)
    stb r4, 0xb6(r3)
    sth r4, 0xd0(r3)
    stw r4, 0xb8(r3)
    stw r4, 0xbc(r3)
    stw r31, 0xc8(r3)
    bne lbl_800909C8
    lis r3, lbl_80222BA8@ha
    li r4, 0x6c
    addi r3, r3, lbl_80222BA8@l
    bl M_Alloc_Full
    lis r4, lbl_8020CD78@ha
    addi r4, r4, lbl_8020CD78@l
    stw r3, 0xa4(r4)
    b lbl_800909CC
lbl_800909C8:
    stw r4, 0xa4(r3)
lbl_800909CC:
    clrlwi r0, r30, 24
    cmplwi r0, 0xf
    ble lbl_800909DC
    li r30, 0xf
lbl_800909DC:
    clrlwi. r4, r30, 24
    beq lbl_80090A50
    cmplwi r31, 0x0
    beq lbl_80090A50
    lis r5, lbl_8020CD78@ha
    lis r3, lbl_80222BA8@ha
    addi r5, r5, lbl_8020CD78@l
    stb r30, 0xb4(r5)
    addi r3, r3, lbl_80222BA8@l
    bl M_Alloc_Full
    lis r4, lbl_8020CD78@ha
    clrlwi r30, r30, 24
    addi r6, r4, lbl_8020CD78@l
    lis r5, lbl_80222BA8@ha
    stw r3, 0xc0(r6)
    mulli r4, r30, 0x6c
    addi r3, r5, lbl_80222BA8@l
    bl M_Alloc_Full
    mullw r4, r31, r30
    lis r6, lbl_8020CD78@ha
    lis r5, lbl_80222BA8@ha
    addi r6, r6, lbl_8020CD78@l
    stw r3, 0xc4(r6)
    addi r3, r5, lbl_80222BA8@l
    bl M_Alloc_Full
    lis r4, lbl_8020CD78@ha
    addi r4, r4, lbl_8020CD78@l
    stw r3, 0xcc(r4)
    b lbl_80090A6C
lbl_80090A50:
    lis r3, lbl_8020CD78@ha
    li r0, 0x0
    addi r3, r3, lbl_8020CD78@l
    stb r0, 0xb4(r3)
    stw r0, 0xc0(r3)
    stw r0, 0xc4(r3)
    stw r0, 0xcc(r3)
lbl_80090A6C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80090A84() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r6, lbl_8020C4E8@ha
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r6, lbl_8020C4E8@l
    stw r30, 0x18(r1)
    mr r30, r5
    stw r29, 0x14(r1)
    mr r29, r4
    lwz r4, 0x890(r31)
    rlwinm. r0, r4, 0, 25, 25
    beq lbl_80090ABC
    or r3, r4, r3
lbl_80090ABC:
    addi r4, r31, 0x890
    li r5, 0x0
    rlwinm. r0, r3, 0, 25, 25
    stw r3, 0x890(r31)
    stw r5, 0x4(r4)
    stw r5, 0x8(r4)
    sth r5, 0xc(r4)
    sth r5, 0xe(r4)
    stw r5, 0x10(r4)
    stb r5, 0x14(r4)
    stb r5, 0x15(r4)
    stb r5, 0x16(r4)
    stb r5, 0x17(r4)
    sth r5, 0x18(r4)
    sth r5, 0x1a(r4)
    sth r5, 0x1c(r4)
    sth r5, 0x1e(r4)
    stb r5, 0x20(r4)
    stb r5, 0x41(r4)
    stb r5, 0x42(r4)
    stb r5, 0x43(r4)
    stb r5, 0x44(r4)
    stb r5, 0x45(r4)
    stb r5, 0x46(r4)
    stb r5, 0x47(r4)
    stw r5, 0x48(r4)
    stw r5, 0x4c(r4)
    stw r5, 0x50(r4)
    sth r5, 0x58(r4)
    stw r5, 0x5c(r4)
    stw r5, 0x64(r4)
    stw r5, 0x54(r4)
    sth r5, 0x5a(r4)
    stw r5, 0x60(r4)
    stw r5, 0x68(r4)
    stw r5, 0x90(r4)
    stw r5, 0x94(r4)
    stw r5, 0x98(r4)
    sth r5, 0xb0(r4)
    stw r5, 0x9c(r4)
    stw r5, 0xa0(r4)
    stb r5, 0xb5(r4)
    stb r5, 0xb6(r4)
    stb r5, 0xb7(r4)
    sth r5, 0xd0(r4)
    stw r5, 0xb8(r4)
    stw r5, 0xbc(r4)
    stw r30, 0xc8(r4)
    bne lbl_80090D54
    clrlwi. r0, r3, 31
    bne lbl_80090BA4
    lis r3, lbl_80222BA8@ha
    li r4, 0x6c
    addi r3, r3, lbl_80222BA8@l
    bl M_Alloc_Full
    addi r4, r31, 0x890
    stw r3, 0xa4(r4)
    b lbl_80090BA8
lbl_80090BA4:
    stw r5, 0xa4(r4)
lbl_80090BA8:
    clrlwi r0, r29, 24
    cmplwi r0, 0xf
    ble lbl_80090BB8
    li r29, 0xf
lbl_80090BB8:
    clrlwi. r4, r29, 24
    beq lbl_80090C1C
    cmplwi r30, 0x0
    beq lbl_80090C1C
    addi r5, r31, 0x890
    lis r3, lbl_80222BA8@ha
    stb r29, 0xb4(r5)
    addi r3, r3, lbl_80222BA8@l
    bl M_Alloc_Full
    addi r5, r31, 0x890
    clrlwi r29, r29, 24
    lis r4, lbl_80222BA8@ha
    stw r3, 0xc0(r5)
    addi r3, r4, lbl_80222BA8@l
    mulli r4, r29, 0x6c
    bl M_Alloc_Full
    mullw r4, r30, r29
    addi r6, r31, 0x890
    lis r5, lbl_80222BA8@ha
    stw r3, 0xc4(r6)
    addi r3, r5, lbl_80222BA8@l
    bl M_Alloc_Full
    addi r4, r31, 0x890
    stw r3, 0xcc(r4)
    b lbl_80090C34
lbl_80090C1C:
    addi r3, r31, 0x890
    li r0, 0x0
    stb r0, 0xb4(r3)
    stw r0, 0xc0(r3)
    stw r0, 0xc4(r3)
    stw r0, 0xcc(r3)
lbl_80090C34:
    lis r4, lbl_8022342C@ha
    addi r3, r31, 0x890
    addi r4, r4, lbl_8022342C@l
    li r0, 0x0
    lwz r4, 0xc68(r4)
    sth r0, 0xd4(r3)
    cmplwi r4, 0x6
    sth r0, 0xd2(r3)
    stb r0, 0xd7(r3)
    stb r0, 0xd6(r3)
    bgt lbl_80090D54
    lis r5, jumptable_8020CE70@ha
    slwi r4, r4, 2
    addi r5, r5, jumptable_8020CE70@l
    lwzx r4, r5, r4
    mtctr r4
    bctr
    addi r6, r31, 0x204
    addi r5, r31, 0x3b0
    addi r4, r31, 0x6b4
    stw r6, 0xd8(r3)
    stw r5, 0xdc(r3)
    stw r4, 0xe0(r3)
    stw r0, 0xe4(r3)
    b lbl_80090D54
    addi r6, r31, 0x314
    addi r5, r31, 0x3f0
    addi r4, r31, 0x7f4
    stw r6, 0xd8(r3)
    stw r5, 0xdc(r3)
    stw r4, 0xe0(r3)
    stw r0, 0xe4(r3)
    b lbl_80090D54
    addi r6, r31, 0x324
    addi r5, r31, 0x400
    addi r4, r31, 0x804
    stw r6, 0xd8(r3)
    stw r5, 0xdc(r3)
    stw r4, 0xe0(r3)
    stw r0, 0xe4(r3)
    b lbl_80090D54
    addi r6, r31, 0x334
    addi r5, r31, 0x410
    addi r4, r31, 0x814
    stw r6, 0xd8(r3)
    stw r5, 0xdc(r3)
    stw r4, 0xe0(r3)
    stw r0, 0xe4(r3)
    b lbl_80090D54
    addi r6, r31, 0x344
    addi r5, r31, 0x420
    addi r4, r31, 0x824
    stw r6, 0xd8(r3)
    stw r5, 0xdc(r3)
    stw r4, 0xe0(r3)
    stw r0, 0xe4(r3)
    b lbl_80090D54
    addi r6, r31, 0x354
    addi r5, r31, 0x430
    addi r4, r31, 0x834
    stw r6, 0xd8(r3)
    stw r5, 0xdc(r3)
    stw r4, 0xe0(r3)
    stw r0, 0xe4(r3)
    b lbl_80090D54
    addi r6, r31, 0x364
    addi r5, r31, 0x440
    addi r4, r31, 0x844
    stw r6, 0xd8(r3)
    stw r5, 0xdc(r3)
    stw r4, 0xe0(r3)
    stw r0, 0xe4(r3)
lbl_80090D54:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_80090D70() {
    nofralloc
    li r7, 0x0
lbl_80090D74:
    lbz r5, 0x3(r3)
    cmplwi r5, 0x80
    blt lbl_80090D88
    cmplwi r5, 0x9f
    ble lbl_80090D90
lbl_80090D88:
    cmplwi r5, 0xe0
    blt lbl_80090DA8
lbl_80090D90:
    add r6, r4, r7
    addi r7, r7, 0x2
    stb r5, 0x0(r6)
    lbz r0, 0x2(r3)
    stb r0, 0x1(r6)
    b lbl_80090DC8
lbl_80090DA8:
    lbz r0, 0x2(r3)
    cmplwi r0, 0x0
    bne lbl_80090DC8
    cmplwi r5, 0xa
    bne lbl_80090DC8
    li r0, 0xa
    stbx r0, r4, r7
    addi r7, r7, 0x1
lbl_80090DC8:
    lwzu r0, 0x4(r3)
    cmpwi r0, 0x1a
    bne lbl_80090D74
    li r0, 0x0
    stbx r0, r4, r7
    blr
}

#else
/* …C del port… */
/* RKO (04/10/26 09:29) — T5.53: C del port del estado de la tarjeta de memoria (trabajo «huecos», paso 3), desde el asm
 * de GNT4. lbl_8020CD78 (= lbl_8020C4E8 + 0x890) guarda las banderas en +0 y el estado de la operación en curso; sus
 * búferes salen del pool lbl_80222BA8 (M_Alloc_Full). La tarjeta del port aún no existe (F8): esto solo prepara el
 * estado que leen los menús. fn_800908C8 y fn_80090A84 dejan basura en r3; los llamadores no la usan (aquí, void). */
#include "game/slib.h"

#define CARD_U32(b, o) (((gu32*)((u8*)(b) + (o)))->v)
#define CARD_U16(b, o) (((gu16*)((u8*)(b) + (o)))->v)

extern u8 lbl_8020C4E8[];           /* textos y tablas de mensajes de la tarjeta */
extern u8 lbl_8020CD78[];           /* estado (lbl_8020C4E8 + 0x890) */
extern u8 lbl_8022342C[];           /* +0xC68: idioma/región (0-6) que elige los textos */

u32 fn_800907BC(u32 m);
void fn_800907CC(u32 m);
void fn_800907E0(u32 m);
void* fn_800907F4(void);
void fn_800908C8(s32 n, u32 size);
void fn_80090A84(u32 flags, s32 n, u32 size);

u32 fn_800907BC(u32 m) {
    return CARD_U32(lbl_8020CD78, 0x0) & m;
}

void fn_800907CC(u32 m) {
    CARD_U32(lbl_8020CD78, 0x0) &= m;
}

void fn_800907E0(u32 m) {
    CARD_U32(lbl_8020CD78, 0x0) |= m;
}

void* fn_800907F4(void) {
    return lbl_8020CD78;
}

/* campos de la operación que ponen a 0 las dos funciones siguientes (fn_80090A84 además +0x45, +0x4C y +0xB7) */
static void card_clear(u8* s) {
    CARD_U32(s, 0x4) = 0;
    CARD_U32(s, 0x8) = 0;
    CARD_U16(s, 0xC) = 0;
    CARD_U16(s, 0xE) = 0;
    CARD_U32(s, 0x10) = 0;
    s[0x14] = 0;
    s[0x15] = 0;
    s[0x16] = 0;
    s[0x17] = 0;
    CARD_U16(s, 0x18) = 0;
    CARD_U16(s, 0x1A) = 0;
    CARD_U16(s, 0x1C) = 0;
    CARD_U16(s, 0x1E) = 0;
    s[0x20] = 0;
    s[0x41] = 0;
    s[0x42] = 0;
    s[0x43] = 0;
    s[0x44] = 0;
    s[0x46] = 0;
    s[0x47] = 0;
    CARD_U32(s, 0x48) = 0;
    CARD_U32(s, 0x50) = 0;
    CARD_U16(s, 0x58) = 0;
    CARD_U32(s, 0x5C) = 0;
    CARD_U32(s, 0x64) = 0;
    CARD_U32(s, 0x54) = 0;
    CARD_U16(s, 0x5A) = 0;
    CARD_U32(s, 0x60) = 0;
    CARD_U32(s, 0x68) = 0;
    CARD_U32(s, 0x90) = 0;
    CARD_U32(s, 0x94) = 0;
    CARD_U32(s, 0x98) = 0;
    CARD_U16(s, 0xB0) = 0;
    CARD_U32(s, 0x9C) = 0;
    CARD_U32(s, 0xA0) = 0;
    s[0xB5] = 0;
    s[0xB6] = 0;
}

/* búferes de n entradas (como mucho 15) de size bytes: +0xC0 (n B), +0xC4 (n × 0x6C) y +0xCC (n × size) */
static void card_alloc(u8* s, s32 n, u32 size) {
    if ((u8)n > 0xF) n = 0xF;
    if ((u8)n != 0 && size != 0) {
        s[0xB4] = (u8)n;
        CARD_U32(s, 0xC0) = GADDR(M_Alloc_Full(lbl_80222BA8, (u8)n));
        CARD_U32(s, 0xC4) = GADDR(M_Alloc_Full(lbl_80222BA8, (u8)n * 0x6Cu));
        CARD_U32(s, 0xCC) = GADDR(M_Alloc_Full(lbl_80222BA8, size * (u8)n));
    } else {
        s[0xB4] = 0;
        CARD_U32(s, 0xC0) = 0;
        CARD_U32(s, 0xC4) = 0;
        CARD_U32(s, 0xCC) = 0;
    }
}

/* comprobación de la tarjeta: limpia las banderas 0x030B2B20 y el estado; con el bit 0 apagado, bloque de 0x6C B */
void fn_800908C8(s32 n, u32 size) {
    u8* s = lbl_8020CD78;
    u32 f;

    fn_800907CC(0xFCF4D4DFu);
    f = CARD_U32(s, 0x0);
    card_clear(s);
    CARD_U16(s, 0xD0) = 0;
    CARD_U32(s, 0xB8) = 0;
    CARD_U32(s, 0xBC) = 0;
    CARD_U32(s, 0xC8) = size;
    if ((f & 1) == 0) {
        CARD_U32(s, 0xA4) = GADDR(M_Alloc_Full(lbl_80222BA8, 0x6C));
    } else {
        CARD_U32(s, 0xA4) = 0;
    }
    card_alloc(s, n, size);
}

/* empezar la operación flags (si la actual tiene 0x40, se suman sus banderas; con 0x40 no se prepara nada más) y
 * elegir los textos según lbl_8022342C+0xC68 */
void fn_80090A84(u32 flags, s32 n, u32 size) {
    static const u16 msg[7][3] = {
        {0x204, 0x3B0, 0x6B4}, {0x314, 0x3F0, 0x7F4}, {0x324, 0x400, 0x804}, {0x334, 0x410, 0x814},
        {0x344, 0x420, 0x824}, {0x354, 0x430, 0x834}, {0x364, 0x440, 0x844},
    };
    u8* s = lbl_8020CD78;
    u32 old = CARD_U32(s, 0x0);
    u32 k;

    if (old & 0x40) flags = old | flags;
    CARD_U32(s, 0x0) = flags;
    card_clear(s);
    s[0x45] = 0;
    CARD_U32(s, 0x4C) = 0;
    s[0xB7] = 0;
    CARD_U16(s, 0xD0) = 0;
    CARD_U32(s, 0xB8) = 0;
    CARD_U32(s, 0xBC) = 0;
    CARD_U32(s, 0xC8) = size;
    if (flags & 0x40) return;
    if ((flags & 1) == 0) {
        CARD_U32(s, 0xA4) = GADDR(M_Alloc_Full(lbl_80222BA8, 0x6C));
    } else {
        CARD_U32(s, 0xA4) = 0;
    }
    card_alloc(s, n, size);
    k = CARD_U32(lbl_8022342C, 0xC68);
    CARD_U16(s, 0xD4) = 0;
    CARD_U16(s, 0xD2) = 0;
    s[0xD7] = 0;
    s[0xD6] = 0;
    if (k <= 6) {
        CARD_U32(s, 0xD8) = GADDR(lbl_8020C4E8 + msg[k][0]);
        CARD_U32(s, 0xDC) = GADDR(lbl_8020C4E8 + msg[k][1]);
        CARD_U32(s, 0xE0) = GADDR(lbl_8020C4E8 + msg[k][2]);
        CARD_U32(s, 0xE4) = 0;
    }
}


/* RKO (15/10/26 19:56) — T5.66: los parámetros de la operación que pone fn_80089308 (code_80088390.c) antes de
 * arrancar la máquina de estados, y el cierre fn_80090800 (call_zz_80090800_), desde el asm. Eran stubs con 2
 * llamadas cada uno en la ejecución larga (fn_8009B90C/fn_8009BA2C en el arranque); con el cierre en stub, los
 * búferes de la operación (+0xA4, +0xC0, +0xC4, +0xCC, de M_Alloc_Full en lbl_80222BA8) no se liberaban nunca. */
#include "game/sdk.h"

void do_nothing(void);
void set_text_properties(s32 x);
void fn_80090320(void);
void fn_80090704(s32 a, s32 b);
void fn_80090718(s32 a, s32 b);
void fn_8009072C(void* buf);
void fn_8009073C(s32 a, u32 b, u32 c);
void fn_80090754(s32 a, u32 b, u32 c);
void fn_8009076C(char* name);
void fn_80090800(void);

/* propiedades del texto al acabar con la tarjeta: do_nothing(0) del asm (no lee r3), 0x80 y después 0. SCON4 cambia el
 * primer li (fn_80090320+0x14, li r3, 0x80 → 0xA0; docs/scon4/inventory.csv) */
void fn_80090320(void) {
    do_nothing();
    set_text_properties(SCON4() ? 0xA0 : 0x80);
    set_text_properties(0);
}

/* tamaño del texto de los mensajes (stb +0xD6, +0xD7) */
void fn_80090704(s32 a, s32 b) {
    lbl_8020CD78[0xD6] = (u8)a;
    lbl_8020CD78[0xD7] = (u8)b;
}

/* posición del texto de los mensajes (sth +0xD2, +0xD4) */
void fn_80090718(s32 a, s32 b) {
    CARD_U16(lbl_8020CD78, 0xD2) = (u16)a;
    CARD_U16(lbl_8020CD78, 0xD4) = (u16)b;
}

/* búfer de la partida (+0x90) */
void fn_8009072C(void* buf) {
    CARD_U32(lbl_8020CD78, 0x90) = GADDR(buf);
}

/* sth +0xD0, stw +0xB8 y +0xBC */
void fn_8009073C(s32 a, u32 b, u32 c) {
    CARD_U16(lbl_8020CD78, 0xD0) = (u16)a;
    CARD_U32(lbl_8020CD78, 0xB8) = b;
    CARD_U32(lbl_8020CD78, 0xBC) = c;
}

/* sth +0xB0, stw +0x9C y +0xA0 (fn_80089308: 2, 0x2000, 0x166C) */
void fn_80090754(s32 a, u32 b, u32 c) {
    CARD_U16(lbl_8020CD78, 0xB0) = (u16)a;
    CARD_U32(lbl_8020CD78, 0x9C) = b;
    CARD_U32(lbl_8020CD78, 0xA0) = c;
}

/* nombre del fichero en +0x20 (strcpy) y su longitud en +0x41 (stb del strlen) */
void fn_8009076C(char* name) {
    strcpy((char*)lbl_8020CD78 + 0x20, name);
    lbl_8020CD78[0x41] = (u8)strlen(name);
}

/* cierre de la operación: libera los cuatro búferes que haya (y los pone a 0) y restaura el texto (fn_80090320).
 * El asm recalcula la base y relee cada campo tras cada SLIB_M_Free. */
void fn_80090800(void) {
    if (CARD_U32(lbl_8020CD78, 0xA4) != 0) {
        SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, CARD_U32(lbl_8020CD78, 0xA4)));
        CARD_U32(lbl_8020CD78, 0xA4) = 0;
    }
    if (CARD_U32(lbl_8020CD78, 0xC0) != 0) {
        SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, CARD_U32(lbl_8020CD78, 0xC0)));
        CARD_U32(lbl_8020CD78, 0xC0) = 0;
    }
    if (CARD_U32(lbl_8020CD78, 0xC4) != 0) {
        SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, CARD_U32(lbl_8020CD78, 0xC4)));
        CARD_U32(lbl_8020CD78, 0xC4) = 0;
    }
    if (CARD_U32(lbl_8020CD78, 0xCC) != 0) {
        SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, CARD_U32(lbl_8020CD78, 0xCC)));
        CARD_U32(lbl_8020CD78, 0xCC) = 0;
    }
    fn_80090320();
}


/* RKO (16/10/26 14:47) — T5.67: fn_80090D70, desde el asm: texto del script (una palabra BE por carácter; fin en la
 * palabra 0x1A, que se mira después del primer carácter) → cadena C en dst: los caracteres Shift-JIS de dos bytes (byte 3
 * en 0x80-0x9F o ≥ 0xE0, segundo byte en el byte 2) se copian, la palabra 0x0A da un salto de línea y lo demás se
 * descarta; termina con 0. Sin tope, como el asm. La llaman tcg_upd.c (texto de las celdas) y su asm vecino. */
void fn_80090D70(void* src, char* dst);

void fn_80090D70(void* src, char* dst) {
    u8* p = (u8*)src;
    u32 n = 0;

    do {
        u8 b = p[3];

        if ((b >= 0x80 && b <= 0x9F) || b >= 0xE0) {
            dst[n] = (char)b;
            dst[n + 1] = (char)p[2];
            n += 2;
        } else if (p[2] == 0 && b == 0x0A) {
            dst[n] = 0x0A;
            n++;
        }
        p += 4;
    } while (CARD_U32(p, 0x0) != 0x1A);
    dst[n] = 0;
}

/* RKO (16/11/26 14:41) — T8.5 (B): las 39 funciones que quedaban de la TU, en C del port desde el asm de GNT4 (la capa baja de la
 * tarjeta del juego, docs/f8/tarjeta.md §1.1). Ninguna lleva parche de SCON4 (tools/cmpver.py --datos: mismo código y mismos datos).
 * Estado por canal en .sbss (2 × u32 salvo los u16): lbl_80277160 resultado de la última operación (0 bien, 1-4 errores del juego),
 * lbl_80277168 y lbl_80277170 (los usa memory_card.c), lbl_80277178 (u16, 0xFFFF), lbl_8027717C el área de trabajo del CARD (0x8022C2C0 y
 * +0xA000), lbl_80277184 el tamaño de sector, lbl_8027718C (u16) y lbl_80277190 las banderas (1 hay tarjeta, 2 montada, 4 abierta, 0x10).
 * La operación en curso es lbl_8020CD78 (fn_800907F4), que la máquina pasa como «s»: +0x14 cursor, +0x17 su máximo, +0x20 nombre del
 * fichero y +0x41 su longitud, +0x43 canal, +0x44 estado de la lectura (0x80 sin mirar, 1 leída, |0x20 mal, |0x10 de otro idioma),
 * +0x48 resultado del CARD, +0x4C hora de la partida elegida, +0x70/+0x80 serie de la tarjeta por canal (u64), +0x90 destino de la
 * partida, +0x98 búfer de lectura, +0x9C/+0xA0/+0xB0 desplazamiento, tamaño y bloques de la partida (fn_80089308), +0xA4 su CARDStat,
 * +0xB4/+0xB5 número de ficheros extra y el que toca, +0xC0/+0xC4/+0xCC sus estados, CARDStat y datos (+0xC8 B cada uno), +0xD0/+0xB8
 * bloques y tamaño de los extra, +0xD2 posición y +0xD6/+0xD7 tamaño del texto, +0xD8/+0xDC/+0xE0 tablas de textos (4 punteros por
 * mensaje). Las direcciones de consola se calculan en u32, como el asm, y se convierten con DP() solo al usarlas. */
#include <string.h>

struct CARDStat;
typedef struct CARDStat CARDStat;
void CARDInit(void);
BOOL CARDProbe(s32 chan);
s32 CARDGetStatus(s32 chan, s32 fileNo, CARDStat* stat);
void DCStoreRange(void* addr, u32 len);
int msl_sprintf(char* s, const char* fmt, ...);
u32 fn_8000B0A8(u32 m);
void fn_8000B0D4(u32 m);
void fn_800849BC(void);
void set_text(char* s);
void set_text_color(u32 rgba);
void set_text_p(const char* s);
void set_text_position(s32 x, s32 y);
void set_text_position_2(s32 x, s32 y);
void set_text_size(s32 w, s32 h);
void fn_80082318(void);
void fn_8008233C(void);
void fn_80082674(s32 tex, s32 x, s32 y, u32 rgba, s32 w, s32 h, u32 uv);
void fn_800827DC(void);
void fn_80082EDC(s32 x);
/* de A (code_80088390.c y memory_card.c; sus firmas del port, AVISOS de T8.5) */
s32 fn_8008CF28(s32 chan, void* buf, s32 len, s32 ofs);
s32 fn_8008CF68(s32 chan, void* buf, s32 len, s32 ofs);
s32 fn_8008D104(s32 chan, char* name);
u32 fn_8008D480(const u8* p, u32 n);
s32 memory_card_close(s32 chan);
s32 memory_card_unmount(s32 chan);

extern u8 lbl_8022C1E8[];           /* bloque por canal del juego (2 × 0x6C) */
extern u8 lbl_8022C2C0[];           /* área de trabajo del CARD (2 × 0xA000) */
extern gu32 lbl_80277160[2];        /* resultado por canal */
extern gu32 lbl_80277168[2];
extern gs32 lbl_80277170[2];
extern gu16 lbl_80277178[2];
extern gu32 lbl_8027717C[2];        /* área de trabajo por canal (dirección de consola) */
extern gu32 lbl_80277184[2];        /* tamaño de sector por canal */
extern gu16 lbl_8027718C[2];
extern gu32 lbl_80277190[2];        /* banderas por canal */
extern gs32 lbl_80276968;           /* .sdata = 1: CARDInit aún no llamado */
extern char lbl_80276978[];         /* "\n" */
extern u8 lbl_80222E70[];           /* el mando: +0x20 repetición, +0x28 pulsación */
extern u8 lbl_8020CE60[];           /* 16 B (desplazamientos de la fuente del cursor) */
extern char lbl_80279380[];         /* "%s%s" */
extern char lbl_80279388[];         /* "sys" */
extern char lbl_8027938C[];         /* "%s%02d" */
extern char lbl_80279394[];         /* "%d%s" */

void* fn_8008EBA0(s32 chan);
u32 fn_8008EBB4(s32 chan);
s32 fn_8008EBC4(s32 chan);
s32 fn_8008EBD4(s32 chan);
s32 fn_8008EBE8(s32 chan);
s32 fn_8008EC04(s32 chan);
s32 fn_8008EC20(s32 chan);
s32 _CARDProbeAndSet2(s32 chan);
s32 _CARDProbeAndSet(s32 chan);
void fn_8008ED54(s32 init);
void fn_8008EE20(void);
void fn_8008EE70(void);
void fn_8008EEB0(u8* s);
s32 fn_8008EF08(u8* s);
s32 fn_8008EF94(u8* s);
s32 fn_8008F070(u8* s);
s32 fn_8008F288(u8* s, u32 off, u32 n, u32 dataOff, s32 extra);
void fn_8008F680(u8* s);
u16 fn_8008F704(char* dst, u8* s, s32 extra);
void fn_8008F778(u8* p, s32 x, gs32* out);
s32 fn_8008F814(u8* s, u32 up, u32 down);
s32 fn_8008F9A4(u8* s, u32 up, u32 down);
s32 MsgMoveCursor(u8* s, u32 up, u32 down);
void fn_8008FBFC(u8* s, s32 k, u32 color);
void fn_8008FD68(u8* s, s32 k);
void fn_8008FEC0(u8* s, s32 k);
void fn_8009009C(u8* s, s32 k, u32 color);
void fn_80090168(u8* s, s32 y);
void fn_80090290(u8* s, s32 y);
void fn_80090354(void);
void fn_800903A0(u8* s, u32 on);
void fn_8009045C(s32 v);
void fn_80090490(s32 unmount);
void fn_80090514(void);
void* fn_80090570(u32 size);
void fn_800905E4(void);
void fn_80090638(void);
void fn_8009067C(void);
void fn_800906C0(void);

#define CARD_B(a)  (DP(u8, (u32)(a))[0])           /* byte en una dirección de consola calculada en u32 */
#define CARD_A32(a) (DP(gu32, (u32)(a))->v)        /* palabra en una dirección de consola calculada en u32 */

/* el bloque de 0x6C B del canal (el asm hace mulli con el canal tal cual) */
void* fn_8008EBA0(s32 chan) {
    return lbl_8022C1E8 + chan * 0x6C;
}

/* tamaño de sector del canal */
u32 fn_8008EBB4(s32 chan) {
    return lbl_80277184[chan].v;
}

/* resultado de la última operación del canal */
s32 fn_8008EBC4(s32 chan) {
    return lbl_80277160[chan].v;
}

/* bit 0x10 de las banderas */
s32 fn_8008EBD4(s32 chan) {
    return (lbl_80277190[chan].v >> 4) & 1;
}

/* 1 si el canal NO tiene el fichero abierto (bit 4) */
s32 fn_8008EBE8(s32 chan) {
    return (lbl_80277190[chan].v & 4) == 0;
}

/* 1 si el canal NO está montado (bit 2) */
s32 fn_8008EC04(s32 chan) {
    return (lbl_80277190[chan].v & 2) == 0;
}

/* 1 si en el canal NO hay tarjeta (bit 1) */
s32 fn_8008EC20(s32 chan) {
    return (lbl_80277190[chan].v & 1) == 0;
}

/* sondeo que conserva el estado: con tarjeta, resultado 0 y bit 1; sin ella, la desmonta si estaba montada, banderas a 0 y
 * resultado 4. Devuelve lo de CARDProbe. */
s32 _CARDProbeAndSet2(s32 chan) {
    s32 r = CARDProbe(chan);

    if (r == 1) {
        u32 f = lbl_80277190[chan].v;
        lbl_80277160[chan].v = 0;
        lbl_80277190[chan].v = f | 1;
    } else {
        if (lbl_80277190[chan].v & 2) memory_card_unmount(chan);
        lbl_80277190[chan].v = 0;
        lbl_80277160[chan].v = 4;
    }
    return r;
}

/* sondeo que empieza de cero: banderas = 1 y resultado 0 con tarjeta; 0 y 4 sin ella. El asm deja en r3 lo de CARDProbe. */
s32 _CARDProbeAndSet(s32 chan) {
    s32 r = CARDProbe(chan);

    if (r == 1) {
        lbl_80277190[chan].v = 1;
        lbl_80277160[chan].v = 0;
    } else {
        lbl_80277190[chan].v = 0;
        lbl_80277160[chan].v = 4;
    }
    return r;
}

/* inicio: CARDInit la primera vez que se pide (init != 0) y el estado de los dos canales a su valor de partida */
void fn_8008ED54(s32 init) {
    if (init != 0 && lbl_80276968.v != 0) {
        CARDInit();
        lbl_80276968.v = 0;
    }
    lbl_80277184[0].v = 0;
    lbl_8027718C[0].v = 0;
    lbl_80277190[0].v = 0;
    lbl_8027717C[0].v = GADDR(lbl_8022C2C0);
    lbl_80277178[0].v = 0xFFFF;
    lbl_80277170[0].v = -1;
    lbl_80277168[0].v = 0;
    lbl_80277160[0].v = 0;
    lbl_80277184[1].v = 0;
    lbl_8027718C[1].v = 0;
    lbl_80277190[1].v = 0;
    lbl_8027717C[1].v = GADDR(lbl_8022C2C0) + 0xA000;
    lbl_80277178[1].v = 0xFFFF;
    lbl_80277170[1].v = -1;
    lbl_80277168[1].v = 0;
    lbl_80277160[1].v = 0;
}

/* canal 1: resultado según lo que quedó abierto (3 fichero, 2 montada, 1 nada) y banderas a 0 */
void fn_8008EE20(void) {
    u32 f = lbl_80277190[1].v;

    if (f & 4) {
        lbl_80277160[1].v = 3;
    } else if (f & 2) {
        lbl_80277160[1].v = 2;
    } else {
        lbl_80277160[1].v = 1;
    }
    lbl_80277190[1].v = 0;
}

/* lo mismo con el canal 0 */
void fn_8008EE70(void) {
    u32 f = lbl_80277190[0].v;

    if (f & 4) {
        lbl_80277160[0].v = 3;
    } else if (f & 2) {
        lbl_80277160[0].v = 2;
    } else {
        lbl_80277160[0].v = 1;
    }
    lbl_80277190[0].v = 0;
}

/* si la serie leída del canal (+0x70) no es la guardada (+0x80), la guarda y marca la operación con 0x08000000 */
void fn_8008EEB0(u8* s) {
    u8* p = s + s[0x43] * 8;
    u32 b = CARD_U32(p, 0x70);
    u32 d = CARD_U32(p, 0x74);

    if (((CARD_U32(p, 0x84) ^ d) | (CARD_U32(p, 0x80) ^ b)) != 0) {
        CARD_U32(p, 0x84) = d;
        CARD_U32(p, 0x80) = b;
        fn_800907E0(0x08000000);
    }
}

/* ¿otra tarjeta? Sin la bandera 0x20: 1 si la serie leída difiere de la guardada. Con ella: guarda la leída y 0. */
s32 fn_8008EF08(u8* s) {
    u8* p;

    if (fn_800907BC(0x20) == 0) {
        p = s + s[0x43] * 8;
        if (((CARD_U32(p, 0x80) ^ CARD_U32(p, 0x70)) | (CARD_U32(p, 0x84) ^ CARD_U32(p, 0x74))) != 0) return 1;
    } else {
        p = s + s[0x43] * 8;
        CARD_U32(p, 0x84) = CARD_U32(p, 0x74);
        CARD_U32(p, 0x80) = CARD_U32(p, 0x70);
    }
    return 0;
}

/* la bonificación de GNT3: recorre las 127 entradas del directorio y, si hay un fichero de «G3NJ» «DA» y la partida aún no
 * tiene la bandera 0x40, se la pone (fn_8000B0D4). 1 si la tarjeta desaparece a mitad. CARD_BUSY (-1) se reintenta. */
s32 fn_8008EF94(u8* s) {
    u8 st[0x6C];    /* CARDStat en la pila (sp+0x8): gameName en +0x28, company en +0x2C */
    s32 i;
    s32 r;

    for (i = 0; i < 0x7F; i++) {
        if (fn_8008EC20(s[0x43]) != 0) return 1;
        do {
            r = CARDGetStatus(s[0x43], i, (CARDStat*)st);
        } while (r == -1);
        if (r == 0 && fn_8000B0A8(0x40) == 0 && st[0x28] == 'G' && st[0x29] == '3' && st[0x2A] == 'N' && st[0x2B] == 'J' &&
            st[0x2C] == 'D' && st[0x2D] == 'A') {
            fn_8000B0D4(0x40);
        }
    }
    return 0;
}

/* busca la partida («NARUTO4_DATA_» + «sys») en el directorio y la lee (fn_8008F288); después, si hay ficheros extra
 * (+0xC4, +0xB4), los que empiezan por el nombre y no son la partida, hasta tener +0xB4. 1 si la tarjeta desaparece. */
s32 fn_8008F070(u8* s) {
    char b[0x24];   /* sp+0x8 */
    char a[0x2C];   /* sp+0x2C */
    s32 i;

    fn_8008F680(s);
    if (CARD_U32(s, 0xA4) != 0) {
        for (i = 0; i < 0x7F; i++) {
            if (fn_8008EC20(s[0x43]) != 0) return 1;
            do {
                CARD_U32(s, 0x48) = CARDGetStatus(s[0x43], i, DP(CARDStat, CARD_U32(s, 0xA4)));
            } while ((s32)CARD_U32(s, 0x48) == -1);
            if ((s32)CARD_U32(s, 0x48) != 0) continue;
            CARD_U32(s, 0x48) = 0;
            msl_sprintf(a, lbl_80279380, (char*)s + 0x20, lbl_80279388);
            if (strcmp(DP(char, CARD_U32(s, 0xA4)), a) == 0) CARD_U32(s, 0x48) = 1;
            if ((s32)CARD_U32(s, 0x48) == 0) continue;
            if (fn_8008F288(s, s[0x41], CARD_U16(s, 0xB0), CARD_U32(s, 0x9C), 0) == 0) break;
        }
    }
    if (CARD_U32(s, 0xC4) != 0 && s[0xB4] != 0) {
        for (i = 0; i < 0x7F; i++) {
            if (fn_8008EC20(s[0x43]) != 0) return 1;
            do {
                CARD_U32(s, 0x48) = CARDGetStatus(s[0x43], i, DP(CARDStat, CARD_U32(s, 0xC4) + s[0xB5] * 0x6Cu));
            } while ((s32)CARD_U32(s, 0x48) == -1);
            if ((s32)CARD_U32(s, 0x48) != 0) continue;
            CARD_U32(s, 0x48) = 0;
            msl_sprintf(b, lbl_80279380, (char*)s + 0x20, lbl_80279388);
            if (strstr(DP(char, CARD_U32(s, 0xC4) + s[0xB5] * 0x6Cu), (char*)s + 0x20) != NULL &&
                strcmp(DP(char, CARD_U32(s, 0xC4) + s[0xB5] * 0x6Cu), b) != 0) {
                CARD_U32(s, 0x48) = 1;
            }
            if ((s32)CARD_U32(s, 0x48) == 0) continue;
            fn_8008F288(s, s[0x41], CARD_U16(s, 0xD0), CARD_U32(s, 0xB8), 1);
            s[0xB5]++;
            if (s[0xB5] >= s[0xB4]) break;
        }
    }
    return 0;
}

/* lectura con la suma propia de la partida (extra = 0) o de un fichero extra (extra != 0, su número son los 2 dígitos tras el
 * nombre en el CARDStat): comentario sin dirección (+0x38 = -1) → mal; la hora del fichero (+0x24) en +0x4C (con la bandera
 * 0x40000 ya puesta y otra hora: 0x80000); si hay destino, lee n bloques (fn_8008CF68 + fn_8008CF28 hasta 0; 1 = sigue), comprueba
 * la suma de los n·sector − 4 primeros bytes con la palabra en n·0x2000 − 4 y copia dataOff..+tamaño al destino. «Mal» marca +0x44 (o
 * el estado del extra) con 0x20 y suelta lo abierto (fn_80090490(0)); devuelve 1. */
#define CARD_MAL()                                                  \
    do {                                                            \
        if (extra != 0) {                                           \
            CARD_B(CARD_U32(s, 0xC0) + slot.v) |= 0x20;             \
        } else {                                                    \
            s[0x44] |= 0x20;                                        \
        }                                                           \
    } while (0)
s32 fn_8008F288(u8* s, u32 off, u32 n, u32 dataOff, s32 extra) {
    gs32 slot = {0}; /* sp+0x8 (big-endian: fn_8008F778 lo escribe como el asm); el asm solo lo lee con extra != 0, que es cuando lo escribe */
    u32 st;         /* r30: el CARDStat */
    u32 dst;        /* r31 */
    u32 size;       /* r29 */
    u32 buf;
    s32 r;

    if (extra != 0) {
        if (CARD_U32(s, 0xC4) == 0) return 1;
        st = CARD_U32(s, 0xC4) + s[0xB5] * 0x6Cu;
        fn_8008F778(DP(u8, st + off), 2, &slot);
        CARD_B(CARD_U32(s, 0xC0) + slot.v) = s[0xB5];
        size = CARD_U32(s, 0xC8);
        dst = CARD_U32(s, 0xCC) + size * slot.v;
    } else {
        if (CARD_U32(s, 0xA4) == 0) return 1;
        st = CARD_U32(s, 0xA4);
        s[0x44] = 1;
        if (fn_800907BC(0x20) != 0) {
            dst = CARD_U32(s, 0x90);
        } else {
            dst = 0;
        }
        size = CARD_U32(s, 0xA0);
    }
    if (CARD_A32(st + 0x38) == 0xFFFFFFFFu) {
        CARD_MAL();
        return 1;
    }
    if (extra == 0) {
        if (fn_800907BC(0x20) == 0 && fn_800907BC(0x40000) != 0) {
            u32 t = CARD_A32(st + 0x24);
            if (CARD_U32(s, 0x4C) != t) {
                fn_800907E0(0x80000);
            } else {
                CARD_U32(s, 0x4C) = t;
            }
        } else {
            CARD_U32(s, 0x4C) = CARD_A32(st + 0x24);
        }
        fn_800907E0(0x40000);
    }
    if (dst == 0) return 0;
    fn_800906C0();
    fn_80090570(n * fn_8008EBB4(s[0x43]));
    if (CARD_U32(s, 0x98) == 0) {
        CARD_MAL();
        fn_80090490(0);
        return 1;
    }
    if (fn_8008D104(s[0x43], DP(char, st)) != 0) {
        CARD_MAL();
        fn_80090490(0);
        return 1;
    }
    fn_8008CF68(s[0x43], DP(void, CARD_U32(s, 0x98)), n, 0);
    if (fn_8008EBC4(s[0x43]) != 0) {
        CARD_MAL();
        fn_80090490(0);
        return 1;
    }
    while ((r = fn_8008CF28(s[0x43], DP(void, CARD_U32(s, 0x98)), n, 0)) != 0) {
        if (r != 1) {
            CARD_MAL();
            fn_80090490(0);
            return 1;
        }
    }
    memory_card_close(s[0x43]);
    {
        u32 sum = fn_8008D480(DP(u8, CARD_U32(s, 0x98)), n * fn_8008EBB4(s[0x43]) - 4);
        buf = CARD_U32(s, 0x98);
        if (sum != CARD_A32(buf + (n << 13) - 4)) {
            CARD_MAL();
            fn_80090490(0);
            return 1;
        }
    }
    memcpy(DP(void, dst), DP(void, buf + dataOff), size);
    DCStoreRange(DP(void, dst), size);
    if (extra != 0) {
        if (fn_800907BC(1) != 0 && (s32)CARD_B(dst + 5) != (s32)CARD_U32(lbl_8022342C, 0xC68)) {
            u32 t = CARD_A32(st + 0x24);
            if (CARD_U32(s, 0x4C) < t) {
                CARD_U32(s, 0x4C) = t;
                s[0x45] = CARD_B(dst + 5);
            }
            CARD_B(CARD_U32(s, 0xC0) + slot.v) |= 0x10;
        }
    } else {
        s[0x45] = CARD_B(dst + 5);
    }
    fn_80090514();
    fn_8009067C();
    return 0;
}
#undef CARD_MAL

/* antes de buscar: quita 0x80000, la lectura «sin mirar» (+0x44 = 0x80), los extra sin mirar y sus datos a 0 */
void fn_8008F680(u8* s) {
    s32 i;
    u32 n;

    fn_800907CC(0xFFF7FFFFu);
    s[0x44] = 0x80;
    s[0xB5] = 0;
    if (s[0xB4] != 0) {
        for (i = 0; i < (s32)(n = s[0xB4]); i++) CARD_B(CARD_U32(s, 0xC0) + i) = 0x80;
        memset(DP(void, CARD_U32(s, 0xCC)), 0, CARD_U32(s, 0xC8) * n);
    }
}

/* nombre del fichero en dst: la partida («…sys», sus bloques +0xB0) o el extra +0xB6 («…%02d», bloques +0xD0); los guarda en +0xB2 */
u16 fn_8008F704(char* dst, u8* s, s32 extra) {
    if (extra != 0) {
        msl_sprintf(dst, lbl_8027938C, (char*)s + 0x20, s[0xB6]);
        CARD_U16(s, 0xB2) = CARD_U16(s, 0xD0);
    } else {
        msl_sprintf(dst, lbl_80279380, (char*)s + 0x20, lbl_80279388);
        CARD_U16(s, 0xB2) = CARD_U16(s, 0xB0);
    }
    return CARD_U16(s, 0xB2);
}

/* número de (x & 0xFFFF) caracteres (en *out, big-endian como el asm): en decimal, o en «hexadecimal» si x >> 16 != 0 (como el asm: las letras también restan '0' y lo
 * que está por debajo de '0' no suma) */
void fn_8008F778(u8* p, s32 x, gs32* out) {
    u32 n = (u16)x;
    s32 hex = x >> 16;
    s32 v = 0;
    s32 i = 0;

    for (; n != 0; n--, i++, p++) {
        u32 c = *p;

        if (hex != 0) {
            if (i != 0) v <<= 4;
            if (c >= 0x61) {
                v = c + v - 0x30;
            } else if (c >= 0x41) {
                v = c + v - 0x30;
            } else if (c >= 0x30) {
                v = c + v - 0x30;
            }
        } else {
            if (i != 0) v *= 10;
            v = c + v - 0x30;
        }
    }
    out->v = v;
}

/* cursor de las preguntas con opciones especiales (+0x42: 0x11 fija la 2; 0x10 salta la 1; 1 salta la 0) y vuelta al llegar al
 * final; sin movimiento: 10 si se pulsó up, -10 si down (+0x28 del mando) */
s32 fn_8008F814(u8* s, u32 up, u32 down) {
    s32 r = 0;

    if (s[0x17] != 0) {
        u32 rep = CARD_U32(lbl_80222E70, 0x20);
        u8 m;

        if (rep & 0x10008) {
            r = -1;
            s[0x14]--;
        } else if (rep & 0x20004) {
            r = 1;
            s[0x14]++;
        }
        if ((s8)s[0x14] < 0) {
            s[0x14] = s[0x17];
        } else if ((s8)s[0x14] > (s32)s[0x17]) {
            s[0x14] = 0;
        }
        m = s[0x42];
        if (m != 0) {
            if (m == 0x11) {
                s[0x14] = 2;
            } else if (r == -1) {
                if (m == 0x10 && s[0x14] == 1) {
                    s[0x14] = 0;
                } else if (m == 1 && (s8)s[0x14] == 0) {
                    s[0x14] = s[0x17];
                }
            } else if (r == 1) {
                if (m == 0x10 && s[0x14] == 1) {
                    s[0x14] = 2;
                } else if (m == 1 && (s8)s[0x14] == 0) {
                    s[0x14] = 1;
                }
            }
        }
    }
    if (r == 0) {
        if (up != 0 && (CARD_U32(lbl_80222E70, 0x28) & up)) {
            r = 10;
        } else if (down != 0 && (CARD_U32(lbl_80222E70, 0x28) & down)) {
            r = -10;
        }
    }
    return r;
}

/* cursor que da la vuelta solo con una pulsación nueva (+0x28 del mando); si no, se queda en el borde */
s32 fn_8008F9A4(u8* s, u32 up, u32 down) {
    s32 r = 0;

    if (s[0x17] != 0) {
        u32 rep = CARD_U32(lbl_80222E70, 0x20);

        if (rep & 0x10008) {
            r = -1;
            s[0x14]--;
        } else if (rep & 0x20004) {
            r = 1;
            s[0x14]++;
        }
        if ((s8)s[0x14] < 0) {
            if (CARD_U32(lbl_80222E70, 0x28) & 0x10008) {
                s[0x14] = s[0x17];
            } else {
                s[0x14] = 0;
            }
        } else {
            u8 mx = s[0x17];

            if ((s8)s[0x14] > (s32)mx) {
                if (CARD_U32(lbl_80222E70, 0x28) & 0x20004) {
                    s[0x14] = 0;
                } else {
                    s[0x14] = mx;
                }
            }
        }
    }
    if (r == 0) {
        if (up != 0 && (CARD_U32(lbl_80222E70, 0x28) & up)) {
            r = 10;
        } else if (down != 0 && (CARD_U32(lbl_80222E70, 0x28) & down)) {
            r = -10;
        }
    }
    return r;
}

/* el cursor de los mensajes: con el bit 0 de +0x10 da la vuelta; sin él se queda en el borde y devuelve -2/2 al chocar */
s32 MsgMoveCursor(u8* s, u32 up, u32 down) {
    s32 r = 0;

    if (s[0x17] != 0) {
        u32 rep = CARD_U32(lbl_80222E70, 0x20);

        if (rep & 0x10008) {
            r = -1;
            s[0x14]--;
        } else if (rep & 0x20004) {
            r = 1;
            s[0x14]++;
        }
        if (CARD_U32(s, 0x10) & 1) {
            if ((s8)s[0x14] < 0) {
                s[0x14] = s[0x17];
            } else if ((s8)s[0x14] > (s32)s[0x17]) {
                s[0x14] = 0;
            }
        } else {
            if ((s8)s[0x14] < 0) {
                s[0x14] = 0;
                r = -2;
            } else {
                u8 mx = s[0x17];

                if ((s8)s[0x14] > (s32)mx) {
                    s[0x14] = mx;
                    r = 2;
                }
            }
        }
    }
    if (r == 0) {
        if (up != 0 && (CARD_U32(lbl_80222E70, 0x28) & up)) {
            r = 10;
        } else if (down != 0 && (CARD_U32(lbl_80222E70, 0x28) & down)) {
            r = -10;
        }
    }
    return r;
}

/* el mensaje k de la tabla +0xE0 (4 textos por mensaje) con el color dado; del 14 en adelante el cuarto texto lleva delante un
 * número: los bloques de la partida (k ≤ 15), de los extra (k ≤ 17) o la suma. fn_800849BC (vacía) recibe en el asm el tamaño
 * +0xD6 / 3 y después 0. */
void fn_8008FBFC(u8* s, s32 k, u32 color) {
    char buf[0x108];    /* sp+0x8 */
    u32 e = CARD_U32(s, 0xE0) + ((u32)k << 4);

    do_nothing();
    set_text_color(color);
    fn_800849BC();
    if (CARD_A32(e + 0x0) != 0) {
        set_text_p(DP(char, CARD_A32(e + 0x0)));
    } else {
        set_text_p(lbl_80276978);
    }
    if (CARD_A32(e + 0x4) != 0) set_text_p(DP(char, CARD_A32(e + 0x4)));
    if ((u32)(k + 1) >= 0xF) {
        if (CARD_A32(e + 0x8) != 0) set_text_p(DP(char, CARD_A32(e + 0x8)));
        if (CARD_A32(e + 0xC) != 0) {
            u32 t = CARD_A32(e + 0xC);

            if ((u32)(k + 1) <= 0x10) {
                msl_sprintf(buf, lbl_80279394, (u32)CARD_U16(s, 0xB0), DP(char, t));
            } else if ((u32)(k + 1) <= 0x12) {
                msl_sprintf(buf, lbl_80279394, (u32)CARD_U16(s, 0xD0), DP(char, t));
            } else {
                msl_sprintf(buf, lbl_80279394, (u32)CARD_U16(s, 0xB0) + CARD_U16(s, 0xD0), DP(char, t));
            }
            set_text(buf);
        }
    } else {
        if (CARD_A32(e + 0x8) != 0) set_text_p(DP(char, CARD_A32(e + 0x8)));
        if (CARD_A32(e + 0xC) != 0) set_text_p(DP(char, CARD_A32(e + 0xC)));
    }
    fn_800849BC();
}

/* la pregunta k de la tabla +0xDC con 3 opciones: la del cursor en blanco; las demás, azules si +0x42 las marca (bit 0 la
 * primera, 0x10 la segunda) o grises */
void fn_8008FD68(u8* s, s32 k) {
    u32 e = CARD_U32(s, 0xDC) + ((u32)k << 4);

    do_nothing();
    set_text_p(lbl_80276978);
    fn_800849BC();
    if ((s8)s[0x14] == 0) {
        set_text_color(0xFFFFFFFFu);
    } else if (s[0x42] & 1) {
        set_text_color(0x101040FFu);
    } else {
        set_text_color(0x606060FFu);
    }
    if (CARD_A32(e + 0x0) != 0) set_text_p(DP(char, CARD_A32(e + 0x0)));
    set_text_p(lbl_80276978);
    if (s[0x14] == 1) {
        set_text_color(0xFFFFFFFFu);
    } else if (s[0x42] & 0x10) {
        set_text_color(0x101040FFu);
    } else {
        set_text_color(0x606060FFu);
    }
    if (CARD_A32(e + 0x4) != 0) set_text_p(DP(char, CARD_A32(e + 0x4)));
    set_text_p(lbl_80276978);
    if (s[0x14] == 2) {
        set_text_color(0xFFFFFFFFu);
    } else {
        set_text_color(0x606060FFu);
    }
    if (CARD_A32(e + 0x8) != 0) set_text_p(DP(char, CARD_A32(e + 0x8)));
    fn_800849BC();
}

/* la pregunta k de la tabla +0xDC con 4 opciones: la del cursor en blanco (el asm le pasa a fn_800849BC, vacía, el byte
 * lbl_8020CE60[(GameState+0x34 >> 1) & 0xF]); las demás en gris oscuro */
void fn_8008FEC0(u8* s, s32 k) {
    u32 e = CARD_U32(s, 0xDC) + ((u32)k << 4);
    s32 j;

    do_nothing();
    for (j = 0; j < 4; j++) {
        set_text_p(lbl_80276978);
        if (j == 0 ? (s8)s[0x14] == 0 : s[0x14] == j) {
            fn_800849BC();
            set_text_color(0xFFFFFFFFu);
        } else {
            fn_800849BC();
            set_text_color(0x404040FFu);
        }
        if (CARD_A32(e + 4 * j) != 0) set_text_p(DP(char, CARD_A32(e + 4 * j)));
    }
    fn_800849BC();
}

/* el mensaje k de la tabla +0xD8 con el color dado */
void fn_8009009C(u8* s, s32 k, u32 color) {
    u32 e = CARD_U32(s, 0xD8) + ((u32)k << 4);

    do_nothing();
    set_text_color(color);
    fn_800849BC();
    if (CARD_A32(e + 0x0) != 0) {
        set_text_p(DP(char, CARD_A32(e + 0x0)));
    } else {
        set_text_p(lbl_80276978);
    }
    if (CARD_A32(e + 0x4) != 0) set_text_p(DP(char, CARD_A32(e + 0x4)));
    if (CARD_A32(e + 0x8) != 0) set_text_p(DP(char, CARD_A32(e + 0x8)));
    if (CARD_A32(e + 0xC) != 0) set_text_p(DP(char, CARD_A32(e + 0xC)));
    fn_800849BC();
}

/* la línea de ayuda (bit 2 de +0x10): el mensaje 2-5 de la tabla +0xD8 según los bits 4/8/0x10/0x20, o el 1, en x = 0x10, y */
void fn_80090168(u8* s, s32 y) {
    u32 f = CARD_U32(s, 0x10);
    u32 e;

    if ((f & 2) == 0) return;
    if (f & 4) {
        e = CARD_U32(s, 0xD8) + 0x20;
    } else if (f & 8) {
        e = CARD_U32(s, 0xD8) + 0x30;
    } else if (f & 0x10) {
        e = CARD_U32(s, 0xD8) + 0x40;
    } else if (f & 0x20) {
        e = CARD_U32(s, 0xD8) + 0x50;
    } else {
        e = CARD_U32(s, 0xD8) + 0x10;
    }
    do_nothing();
    set_text_color(0xFFFFFFFFu);
    set_text_position_2(0x10, y);
    fn_800849BC();
    if (CARD_A32(e + 0x0) != 0) set_text_p(DP(char, CARD_A32(e + 0x0)));
    if (CARD_A32(e + 0x4) != 0) set_text_p(DP(char, CARD_A32(e + 0x4)));
    if (CARD_A32(e + 0x8) != 0) set_text_p(DP(char, CARD_A32(e + 0x8)));
    if (CARD_A32(e + 0xC) != 0) set_text_p(DP(char, CARD_A32(e + 0xC)));
    fn_800849BC();
    fn_800827DC();
}

/* el nombre de la ranura (A o B: los dos primeros textos de la tabla +0xD8) en x = 0x10, y */
void fn_80090290(u8* s, s32 y) {
    u32 t = CARD_U32(s, 0xD8);

    do_nothing();
    set_text_color(0xFFFFFFFFu);
    set_text_position_2(0x10, y);
    if (s[0x43] != 0) {
        if (CARD_A32(t + 0x4) != 0) set_text_p(DP(char, CARD_A32(t + 0x4)));
    } else {
        if (CARD_A32(t + 0x0) != 0) set_text_p(DP(char, CARD_A32(t + 0x0)));
    }
    fn_800827DC();
}

/* fin del dibujo de un frame de la máquina: fondo del texto (-0x14 con la bandera 0x400, -4 sin ella) y quita 0x400 */
void fn_80090354(void) {
    fn_80082318();
    if (fn_800907BC(0x400) != 0) {
        fn_80082EDC(-0x14);
    } else {
        fn_80082EDC(-4);
    }
    fn_800907CC(0xFFFFFBFFu);
}

/* principio del dibujo de un frame: el recuadro (fn_80082674 de 640×480 en 0xD0), posición y tamaño del texto y la bandera 0x400
 * (on), que elige las propiedades 0x13 o 3 */
void fn_800903A0(u8* s, u32 on) {
    do_nothing();
    fn_8008233C();
    fn_80082674(0, 0, 0, 0xD0, 0x280, 0x1E0, 0);
    set_text_position(0x10, (s16)CARD_U16(s, 0xD2));
    set_text_size(s[0xD6], s[0xD7]);
    if (on != 0) {
        fn_800907E0(0x400);
    } else {
        fn_800907CC(0xFFFFFBFFu);
    }
    if (fn_800907BC(0x400) != 0) {
        set_text_properties(0x13);
    } else {
        set_text_properties(3);
    }
}

/* resultado de la operación en +0x46 (y, con la bandera 0x20, también en el u16 del canal en +0x58) */
void fn_8009045C(s32 v) {
    if (CARD_U32(lbl_8020CD78, 0x0) & 0x20) CARD_U16(lbl_8020CD78, 0x58 + lbl_8020CD78[0x43] * 2) = (u8)v;
    lbl_8020CD78[0x46] = (u8)v;
}

/* suelta lo abierto: el aviso de acceso (fn_8009067C), el fichero si está abierto, el búfer de lectura y, con unmount y la
 * bandera 8, la tarjeta */
void fn_80090490(s32 unmount) {
    fn_8009067C();
    if (fn_8008EBE8(lbl_8020CD78[0x43]) == 0) memory_card_close(lbl_8020CD78[0x43]);
    if (CARD_U32(lbl_8020CD78, 0x0) & 0x10) fn_80090514();
    if (unmount != 0 && (CARD_U32(lbl_8020CD78, 0x0) & 8)) fn_800905E4();
}

/* libera el búfer de lectura (+0x98) y quita la bandera 0x10 */
void fn_80090514(void) {
    if (CARD_U32(lbl_8020CD78, 0x98) != 0) {
        SLIB_M_Free(GADDR(lbl_80222BA8), DP(void, CARD_U32(lbl_8020CD78, 0x98)));
        CARD_U32(lbl_8020CD78, 0x98) = 0;
    }
    CARD_U32(lbl_8020CD78, 0x0) &= ~0x10u;
}

/* reserva el búfer de lectura (+0x98, a cero) y pone la bandera 0x10; devuelve +0x98 (relee el campo, como el asm) */
void* fn_80090570(u32 size) {
    u32 p = GADDR(M_Alloc_Full(lbl_80222BA8, size));

    CARD_U32(lbl_8020CD78, 0x98) = p;
    if (p != 0) {
        memset(DP(void, p), 0, size);
        CARD_U32(lbl_8020CD78, 0x0) |= 0x10;
    }
    return DP(void, CARD_U32(lbl_8020CD78, 0x98));
}

/* desmonta la tarjeta si está montada y quita la bandera 8 */
void fn_800905E4(void) {
    if (fn_8008EC04(lbl_8020CD78[0x43]) == 0) memory_card_unmount(lbl_8020CD78[0x43]);
    CARD_U32(lbl_8020CD78, 0x0) &= ~8u;
}

/* bandera 8 (desmontar al acabar) si la tarjeta está montada */
void fn_80090638(void) {
    if (fn_8008EC04(lbl_8020CD78[0x43]) == 0) CARD_U32(lbl_8020CD78, 0x0) |= 8;
}

/* fin del acceso: si fn_800906C0 puso el aviso (bit 2) y no el 4, quita 0x200 de GameState+0xC74; quita los bits 2 y 4 */
void fn_8009067C(void) {
    u32 f = CARD_U32(lbl_8020CD78, 0x0);

    if ((f & 4) == 0 && (f & 2) != 0) CARD_U32(lbl_8022342C, 0xC74) &= ~0x200u;
    CARD_U32(lbl_8020CD78, 0x0) &= ~6u;
}

/* principio del acceso: GameState+0xC74 |= 0x200 (si ya estaba, GameState+0x54 |= 4) y el bit 2 de la operación */
void fn_800906C0(void) {
    if (CARD_U32(lbl_8022342C, 0xC74) & 0x200) CARD_U32(lbl_8022342C, 0x54) |= 4;
    CARD_U32(lbl_8022342C, 0xC74) |= 0x200;
    CARD_U32(lbl_8020CD78, 0x0) |= 2;
}

#endif
