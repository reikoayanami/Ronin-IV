/* RKO (27/09/26 15:16) — T5.37: trozo de una TU sin nombre (0x80086CE8-0x80087B40, G4NJDA; tras gfx2d.c): mensajes de sistema, grabación/reproducción de partidas y el velo de pantalla (tarea fn_80087428: 4 canales de alfa/color con fundido por frames, cuadro a pantalla completa en el sistema 2D). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void F_LoadMalloc();
void HSD_CObjLoadDesc();
void TskExecFunc();
void TskFree();
void fn_8001D6E8();
void fn_80042C40();
void fn_800842DC();
void fn_800842F8();
void fn_800849C0();
void fn_80084A7C();
void fn_80084AB0();
void fn_80084BB4();
void fn_80084BE4();
void fn_80084C0C();
void fn_801D7E68();
void fn_801D8E20();
void init_tpl2();
extern u8 jumptable_8020BE58[];
extern u8 lbl_80222BA8[];
extern u8 lbl_80222FB0[];
extern u8 lbl_8022342C[];
extern u8 lbl_80224B58[];
extern u8 lbl_8022B1B8[];
extern u8 lbl_80277150[4];
extern u8 lbl_80277154[8];
extern const gf32 lbl_80279320;
extern const gf32 lbl_80279338;
void set_alpha();
void set_rgb();
void set_tex_stretch();
void set_system_message_type();
void fn_80086D70();
void fn_80086DBC();
void fn_80086E8C();
void handle_playback();
void get_recording_percent();
void finish_recording();
void handle_record();
void logical_and_flags();
void init_recording();
void reset_recording();
void fn_80087428();
void fn_80087820();
void fn_8008784C();
void fn_80087868();
void fn_8008788C();
void fn_800878A8();
void fn_800878C4();
void fn_800878D8();
void fn_800878EC();
void fn_80087990();
void fn_80087A28();
void fn_80087A3C();
void fn_80087ACC();
void fn_80087AE8();
void fn_80087B3C();

asm void set_system_message_type() {
    nofralloc
    addi r0, r3, 0x1
    lis r3, lbl_8022342C@ha
    cmplwi r0, 0xc
    li r5, 0x0
    addi r4, r3, lbl_8022342C@l
    stw r5, 0xc6c(r4)
    bgt lbl_80086D68
    lis r3, jumptable_8020BE58@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8020BE58@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r0, 0x4
    li r3, -0x1
    stw r0, 0xc6c(r4)
    blr
    li r0, 0x1
    li r3, 0x1
    stw r0, 0xc6c(r4)
    blr
    stw r5, 0xc6c(r4)
    li r3, 0x1
    blr
    li r0, 0x2
    li r3, 0x1
    stw r0, 0xc6c(r4)
    blr
    li r0, 0x3
    li r3, 0x1
    stw r0, 0xc6c(r4)
    blr
lbl_80086D68:
    li r3, 0x0
    blr
}

asm void fn_80086D70() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r4, 0x18(r3)
    stw r5, 0x1c(r3)
    bl HSD_CObjLoadDesc
    lhz r5, lbl_80277154(r13)
    cmplwi r5, 0x80
    bge lbl_80086DAC
    lis r4, lbl_8022B1B8@ha
    addi r0, r5, 0x1
    rlwinm r5, r5, 2, 14, 29
    sth r0, lbl_80277154(r13)
    addi r4, r4, lbl_8022B1B8@l
    stwx r3, r4, r5
lbl_80086DAC:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80086DBC() {
    nofralloc
    li r0, 0x0
    la r4, lbl_80277154(r13)
    lis r3, lbl_8022B1B8@ha
    sth r0, lbl_80277154(r13)
    addi r5, r3, lbl_8022B1B8@l
    li r6, 0x0
    sth r0, 0x2(r4)
    sth r0, 0x4(r4)
    sth r0, 0x6(r4)
lbl_80086DE0:
    li r0, 0x8
    mr r4, r5
    li r3, 0x0
    mtctr r0
lbl_80086DF0:
    stw r3, 0x0(r4)
    stw r3, 0x4(r4)
    stw r3, 0x8(r4)
    stw r3, 0xc(r4)
    stw r3, 0x10(r4)
    stw r3, 0x14(r4)
    stw r3, 0x18(r4)
    stw r3, 0x1c(r4)
    stw r3, 0x20(r4)
    stw r3, 0x24(r4)
    stw r3, 0x28(r4)
    stw r3, 0x2c(r4)
    stw r3, 0x30(r4)
    stw r3, 0x34(r4)
    stw r3, 0x38(r4)
    stw r3, 0x3c(r4)
    stw r3, 0x40(r4)
    stw r3, 0x44(r4)
    stw r3, 0x48(r4)
    stw r3, 0x4c(r4)
    stw r3, 0x50(r4)
    stw r3, 0x54(r4)
    stw r3, 0x58(r4)
    stw r3, 0x5c(r4)
    stw r3, 0x60(r4)
    stw r3, 0x64(r4)
    stw r3, 0x68(r4)
    stw r3, 0x6c(r4)
    stw r3, 0x70(r4)
    stw r3, 0x74(r4)
    stw r3, 0x78(r4)
    stw r3, 0x7c(r4)
    addi r4, r4, 0x80
    bdnz lbl_80086DF0
    addi r6, r6, 0x1
    addi r5, r5, 0x400
    cmplwi r6, 0x4
    blt lbl_80086DE0
    blr
}

asm void fn_80086E8C() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r3
    li r3, 0x0
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    mr r29, r5
    stw r28, 0x10(r1)
    mr r28, r4
    bl fn_8001D6E8
    lwz r0, 0x0(r31)
    rlwinm. r0, r0, 0, 27, 27
    bne lbl_80086F34
    lwz r6, 0x1ac(r28)
    lis r4, lbl_80224B58@ha
    lwz r5, 0x18(r31)
    addi r0, r4, lbl_80224B58@l
    add r4, r3, r6
    mr r3, r31
    slwi r6, r4, 16
    slwi r4, r5, 4
    srawi r6, r6, 16
    mr r5, r29
    srwi r6, r6, 31
    add r4, r0, r4
    xori r31, r6, 0x1
    addi r4, r4, 0x162c
    bl fn_80042C40
    cmpwi r31, 0x0
    mr r30, r3
    beq lbl_80086F34
    rlwinm. r0, r30, 0, 30, 30
    clrrwi r29, r30, 2
    beq lbl_80086F24
    ori r29, r29, 0x1
lbl_80086F24:
    clrlwi. r0, r30, 31
    beq lbl_80086F30
    ori r29, r29, 0x2
lbl_80086F30:
    mr r30, r29
lbl_80086F34:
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

asm void handle_playback() {
    nofralloc
    lwz r0, 0x4(r3)
    lis r4, 0x1
    subi r6, r4, 0x1
    cmplwi r0, 0x0
    beq lbl_80087058
    lwz r4, 0x0(r3)
    rlwinm. r0, r4, 0, 2, 2
    beq lbl_80087058
    rlwinm. r0, r4, 0, 3, 3
    bne lbl_80086FEC
    clrlwi. r0, r4, 31
    beq lbl_80086FC4
    rlwinm. r0, r4, 0, 1, 1
    beq lbl_80086FB8
    lwz r4, 0x10(r3)
    lwz r0, 0x8(r3)
    addi r4, r4, 0x1
    cmpw r4, r0
    blt lbl_80086FB0
    li r0, 0x0
    stw r0, 0x14(r3)
    b lbl_80086FCC
lbl_80086FB0:
    stw r4, 0x14(r3)
    b lbl_80086FCC
lbl_80086FB8:
    li r0, 0x0
    stw r0, 0x14(r3)
    b lbl_80086FCC
lbl_80086FC4:
    li r0, 0x0
    stw r0, 0x14(r3)
lbl_80086FCC:
    li r0, 0x0
    lis r4, 0x1
    sth r0, 0xc(r3)
    subi r0, r4, 0x1
    sth r0, 0xe(r3)
    lwz r0, 0x0(r3)
    oris r0, r0, 0x1000
    stw r0, 0x0(r3)
lbl_80086FEC:
    lhz r4, 0xc(r3)
    cmplwi r4, 0x0
    beq lbl_80087008
    subi r0, r4, 0x1
    sth r0, 0xc(r3)
    lhz r6, 0xe(r3)
    b lbl_80087058
lbl_80087008:
    lwz r0, 0x14(r3)
    lwz r4, 0x4(r3)
    slwi r0, r0, 2
    lwzx r5, r4, r0
    cmplwi r5, 0xffff
    beq lbl_80087058
    srwi r4, r5, 16
    clrlwi r0, r5, 16
    sth r4, 0xc(r3)
    mr r6, r0
    sth r5, 0xe(r3)
    lwz r4, 0x14(r3)
    addi r0, r4, 0x1
    stw r0, 0x14(r3)
    lwz r4, 0x14(r3)
    lwz r0, 0x8(r3)
    cmpw r4, r0
    ble lbl_80087058
    li r0, 0x0
    stw r0, 0x14(r3)
lbl_80087058:
    mr r3, r6
    blr
}

asm void get_recording_percent() {
    nofralloc
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 1, 1
    bne lbl_800870B8
    cmpwi r4, 0x1
    bne lbl_80087088
    lwz r4, 0x14(r3)
    lwz r0, 0x10(r3)
    mulli r3, r4, 0x64
    divw r3, r3, r0
    blr
lbl_80087088:
    cmpwi r4, 0x0
    beq lbl_800870A4
    lwz r4, 0x14(r3)
    lwz r0, 0x8(r3)
    mulli r3, r4, 0x64
    divw r3, r3, r0
    blr
lbl_800870A4:
    lwz r4, 0x10(r3)
    lwz r0, 0x8(r3)
    mulli r3, r4, 0x64
    divw r3, r3, r0
    blr
lbl_800870B8:
    li r3, 0x0
    blr
}

asm void finish_recording() {
    nofralloc
    lwz r4, 0x0(r3)
    rlwinm. r0, r4, 0, 2, 2
    beq lbl_800870D4
    lwz r3, 0x14(r3)
    blr
lbl_800870D4:
    lwz r6, 0x10(r3)
    lwz r0, 0x8(r3)
    cmpw r6, r0
    bge lbl_80087168
    rlwinm. r0, r4, 0, 1, 1
    beq lbl_8008710C
    lwz r5, 0x4(r3)
    slwi r4, r6, 2
    lwz r0, 0x14(r3)
    lwzx r4, r5, r4
    srwi r4, r4, 16
    addi r4, r4, 0x1
    subf r0, r4, r0
    stw r0, 0x14(r3)
lbl_8008710C:
    lhz r4, 0xc(r3)
    lwz r0, 0x10(r3)
    slwi r5, r4, 16
    lhz r6, 0xe(r3)
    lwz r4, 0x4(r3)
    slwi r0, r0, 2
    or r6, r6, r5
    stwx r6, r4, r0
    lwz r4, 0x10(r3)
    addi r0, r4, 0x1
    stw r0, 0x10(r3)
    lwz r0, 0x0(r3)
    rlwinm. r0, r0, 0, 1, 1
    beq lbl_80087168
    lwz r0, 0x10(r3)
    lwz r5, 0x4(r3)
    slwi r4, r0, 2
    lwz r0, 0x14(r3)
    lwzx r4, r5, r4
    srwi r4, r4, 16
    addi r4, r4, 0x1
    subf r0, r4, r0
    stw r0, 0x14(r3)
lbl_80087168:
    lwz r0, 0x10(r3)
    lis r4, 0x1
    lwz r5, 0x4(r3)
    subi r6, r4, 0x1
    slwi r4, r0, 2
    li r0, 0x0
    stwx r6, r5, r4
    sth r0, 0xc(r3)
    sth r6, 0xe(r3)
    lwz r0, 0x0(r3)
    oris r0, r0, 0x2000
    stw r0, 0x0(r3)
    lwz r3, 0x14(r3)
    blr
}

asm void handle_record() {
    nofralloc
    lwz r5, 0x0(r3)
    clrrwi. r0, r5, 31
    bne lbl_800871F4
    rlwinm. r0, r5, 0, 30, 30
    bne lbl_800871CC
    clrlwi r0, r4, 16
    andi. r0, r0, 0x3a7f
    beq lbl_800871D4
    oris r0, r5, 0x8000
    stw r0, 0x0(r3)
    b lbl_800871D4
lbl_800871CC:
    oris r0, r5, 0x8000
    stw r0, 0x0(r3)
lbl_800871D4:
    sth r4, 0xe(r3)
    li r4, 0x0
    li r0, 0x1
    sth r4, 0xc(r3)
    stw r0, 0x14(r3)
    stw r4, 0x10(r3)
    li r3, 0x0
    blr
lbl_800871F4:
    lwz r0, 0x10(r3)
    lwz r6, 0x8(r3)
    cmpw r0, r6
    blt lbl_80087258
    clrlwi. r0, r5, 31
    beq lbl_80087224
    oris r0, r5, 0x4000
    li r5, 0x0
    stw r0, 0x0(r3)
    li r0, 0x1
    stw r5, 0x10(r3)
    b lbl_8008725C
lbl_80087224:
    lis r5, 0x1
    lwz r4, 0x4(r3)
    subi r5, r5, 0x1
    slwi r0, r6, 2
    stwx r5, r4, r0
    li r0, 0x0
    sth r0, 0xc(r3)
    sth r5, 0xe(r3)
    lwz r0, 0x0(r3)
    oris r0, r0, 0x2000
    stw r0, 0x0(r3)
    li r3, -0x1
    blr
lbl_80087258:
    li r0, 0x0
lbl_8008725C:
    lhz r5, 0xe(r3)
    clrlwi r6, r4, 16
    cmplw r6, r5
    bne lbl_800872E8
    lhz r5, 0xc(r3)
    cmplwi r5, 0xffff
    bge lbl_80087284
    addi r4, r5, 0x1
    sth r4, 0xc(r3)
    b lbl_80087350
lbl_80087284:
    lwz r5, 0x0(r3)
    rlwinm. r5, r5, 0, 1, 1
    beq lbl_800872B4
    lwz r5, 0x10(r3)
    lwz r7, 0x4(r3)
    slwi r6, r5, 2
    lwz r5, 0x14(r3)
    lwzx r6, r7, r6
    srwi r6, r6, 16
    addi r6, r6, 0x1
    subf r5, r6, r5
    stw r5, 0x14(r3)
lbl_800872B4:
    lhz r7, 0xc(r3)
    li r5, 0x0
    lwz r6, 0x10(r3)
    slwi r8, r7, 16
    lwz r7, 0x4(r3)
    slwi r6, r6, 2
    rlwimi r8, r4, 0, 16, 31
    stwx r8, r7, r6
    sth r5, 0xc(r3)
    lwz r4, 0x10(r3)
    addi r4, r4, 0x1
    stw r4, 0x10(r3)
    b lbl_80087350
lbl_800872E8:
    lwz r5, 0x0(r3)
    rlwinm. r5, r5, 0, 1, 1
    beq lbl_80087318
    lwz r5, 0x10(r3)
    lwz r7, 0x4(r3)
    slwi r6, r5, 2
    lwz r5, 0x14(r3)
    lwzx r6, r7, r6
    srwi r6, r6, 16
    addi r6, r6, 0x1
    subf r5, r6, r5
    stw r5, 0x14(r3)
lbl_80087318:
    lhz r7, 0xc(r3)
    li r5, 0x0
    lwz r6, 0x10(r3)
    lhz r9, 0xe(r3)
    slwi r8, r7, 16
    lwz r7, 0x4(r3)
    slwi r6, r6, 2
    or r9, r9, r8
    stwx r9, r7, r6
    sth r5, 0xc(r3)
    lwz r5, 0x10(r3)
    addi r5, r5, 0x1
    stw r5, 0x10(r3)
    sth r4, 0xe(r3)
lbl_80087350:
    lwz r4, 0x14(r3)
    addi r4, r4, 0x1
    stw r4, 0x14(r3)
    mr r3, r0
    blr
}

asm void logical_and_flags() {
    nofralloc
    lwz r0, 0x0(r3)
    and r0, r0, r4
    stw r0, 0x0(r3)
    blr
}

asm void init_recording() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmpwi r6, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    beq lbl_800873C0
    lis r3, lbl_80222BA8@ha
    addi r4, r30, 0x4
    addi r3, r3, lbl_80222BA8@l
    bl F_LoadMalloc
    srawi r0, r30, 2
    stw r3, 0x4(r29)
    addze r0, r0
    stw r0, 0x8(r29)
lbl_800873C0:
    stw r31, 0x0(r29)
    li r4, 0x0
    lis r3, 0x1
    stw r4, 0x14(r29)
    subi r0, r3, 0x1
    stw r4, 0x10(r29)
    sth r4, 0xc(r29)
    sth r0, 0xe(r29)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void reset_recording() {
    nofralloc
    li r5, 0x0
    lis r4, 0x1
    stw r5, 0x4(r3)
    subi r0, r4, 0x1
    stw r5, 0x8(r3)
    stw r5, 0x0(r3)
    stw r5, 0x14(r3)
    stw r5, 0x10(r3)
    sth r5, 0xc(r3)
    sth r0, 0xe(r3)
    blr
}

asm void fn_80087428() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    cmplwi r4, 0x0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    mr r31, r3
    beq lbl_8008744C
    li r3, 0x0
    b lbl_8008780C
lbl_8008744C:
    lwz r0, 0x0(r31)
    cmpwi r0, 0xf0
    beq lbl_800877F0
    bge lbl_80087474
    cmpwi r0, 0x1
    beq lbl_80087514
    bge lbl_80087808
    cmpwi r0, 0x0
    bge lbl_80087480
    b lbl_80087808
lbl_80087474:
    cmpwi r0, 0xf2
    bge lbl_80087808
    b lbl_800877F8
lbl_80087480:
    lwz r0, lbl_80277150(r13)
    cmplwi r0, 0x0
    beq lbl_80087494
    bl TskFree
    b lbl_80087808
lbl_80087494:
    stw r31, lbl_80277150(r13)
    li r4, 0x0
    li r3, 0x1
    li r0, 0x7
    sth r4, 0x4(r31)
    lfs f0, lbl_80279338(r2)
    sth r3, 0x6(r31)
    sth r4, 0x8(r31)
    stb r4, 0xa(r31)
    stb r0, 0xb(r31)
    sth r4, 0xc(r31)
    sth r4, 0xe(r31)
    stfs f0, 0x1c(r31)
    stfs f0, 0x18(r31)
    stfs f0, 0x14(r31)
    stfs f0, 0x10(r31)
    stfs f0, 0x2c(r31)
    stfs f0, 0x28(r31)
    stfs f0, 0x24(r31)
    stfs f0, 0x20(r31)
    stfs f0, 0x3c(r31)
    stfs f0, 0x38(r31)
    stfs f0, 0x34(r31)
    stfs f0, 0x30(r31)
    stfs f0, 0x4c(r31)
    stfs f0, 0x48(r31)
    stfs f0, 0x44(r31)
    stfs f0, 0x40(r31)
    lwz r3, 0x0(r31)
    addi r0, r3, 0x1
    stw r0, 0x0(r31)
    b lbl_80087808
lbl_80087514:
    lhz r4, 0x6(r31)
    rlwinm. r0, r4, 0, 30, 30
    beq lbl_8008752C
    li r0, 0xf0
    stw r0, 0x0(r31)
    b lbl_800877F0
lbl_8008752C:
    clrlwi. r0, r4, 31
    beq lbl_80087558
    lhz r3, 0x8(r31)
    clrlwi. r0, r3, 31
    beq lbl_80087550
    rlwinm r0, r3, 0, 16, 30
    li r3, -0x5
    sth r0, 0x8(r31)
    bl fn_800842F8
lbl_80087550:
    li r3, 0x0
    b lbl_8008780C
lbl_80087558:
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    beq lbl_80087570
    rlwinm. r0, r4, 0, 25, 25
    bne lbl_8008768C
lbl_80087570:
    lhz r3, 0xc(r31)
    cmplwi r3, 0x0
    beq lbl_80087588
    subi r0, r3, 0x1
    sth r0, 0xc(r31)
    b lbl_8008768C
lbl_80087588:
    li r6, 0x0
    li r5, 0x0
    slwi r3, r6, 4
    lfs f3, lbl_80279338(r2)
    subfic r0, r5, 0x4
    add r4, r31, r3
    mtctr r0
    cmpwi r5, 0x4
    bge lbl_8008761C
lbl_800875AC:
    lfs f0, 0x10(r4)
    fcmpo cr0, f0, f3
    ble lbl_8008760C
    lfs f2, 0x1c(r4)
    lfs f1, 0x14(r4)
    lfs f0, lbl_80279320(r2)
    fadds f1, f2, f1
    stfs f1, 0x1c(r4)
    lfs f1, 0x10(r4)
    fsubs f0, f1, f0
    stfs f0, 0x10(r4)
    lfs f0, 0x10(r4)
    fcmpo cr0, f0, f3
    cror eq, lt, eq
    bne lbl_80087610
    lfs f0, 0x18(r4)
    li r0, 0x1
    slw r0, r0, r5
    addi r6, r6, 0x1
    stfs f0, 0x1c(r4)
    lbz r3, 0xa(r31)
    or r0, r3, r0
    stb r0, 0xa(r31)
    b lbl_80087610
lbl_8008760C:
    addi r6, r6, 0x1
lbl_80087610:
    addi r4, r4, 0x10
    addi r5, r5, 0x1
    bdnz lbl_800875AC
lbl_8008761C:
    cmpw r5, r6
    bne lbl_8008768C
    lhz r3, 0x6(r31)
    rlwinm. r0, r3, 0, 29, 29
    beq lbl_8008763C
    ori r0, r3, 0x1
    sth r0, 0x6(r31)
    b lbl_8008768C
lbl_8008763C:
    lha r4, 0xe(r31)
    cmpwi r4, 0x0
    blt lbl_8008768C
    lis r3, lbl_80222FB0@ha
    lha r0, lbl_80222FB0@l(r3)
    cmpwi r0, 0x0
    bne lbl_80087660
    subi r0, r4, 0x1
    sth r0, 0xe(r31)
lbl_80087660:
    lha r0, 0xe(r31)
    cmpwi r0, 0x0
    bne lbl_8008768C
    lhz r3, 0x6(r31)
    li r0, -0x1
    ori r3, r3, 0x1
    sth r3, 0x6(r31)
    lhz r3, 0x6(r31)
    ori r3, r3, 0x400
    sth r3, 0x6(r31)
    sth r0, 0xe(r31)
lbl_8008768C:
    lhz r0, 0x6(r31)
    rlwinm. r0, r0, 0, 19, 19
    bne lbl_800876AC
    lbz r0, 0xb(r31)
    cmplwi r0, 0x7
    beq lbl_800876AC
    li r0, 0x7
    stb r0, 0xb(r31)
lbl_800876AC:
    lhz r0, 0x6(r31)
    rlwinm. r0, r0, 0, 21, 21
    beq lbl_800876D8
    lhz r0, 0x8(r31)
    li r3, -0x9
    ori r0, r0, 0x1
    sth r0, 0x8(r31)
    bl fn_800842F8
    li r3, 0x4
    bl fn_800842DC
    b lbl_80087708
lbl_800876D8:
    lhz r0, 0x8(r31)
    li r3, -0x5
    rlwinm r0, r0, 0, 16, 30
    sth r0, 0x8(r31)
    bl fn_800842F8
    lhz r0, 0x6(r31)
    rlwinm. r0, r0, 0, 18, 18
    beq lbl_80087708
    li r0, 0x0
    li r3, 0x8
    stb r0, 0xb(r31)
    bl fn_800842DC
lbl_80087708:
    lha r0, 0xe(r31)
    cmpwi r0, 0x0
    ble lbl_80087808
    lbz r4, 0xb(r31)
    li r3, 0x0
    bl init_tpl2
    lhz r3, 0x6(r31)
    rlwinm. r0, r3, 0, 24, 24
    beq lbl_80087738
    li r3, 0x26
    bl fn_80084C0C
    b lbl_8008775C
lbl_80087738:
    rlwinm. r0, r3, 0, 23, 23
    beq lbl_8008774C
    li r3, 0x36
    bl fn_80084C0C
    b lbl_8008775C
lbl_8008774C:
    rlwinm. r0, r3, 0, 22, 22
    beq lbl_8008775C
    li r3, 0x46
    bl fn_80084C0C
lbl_8008775C:
    li r3, 0x140
    li r4, 0xf0
    bl fn_80084BB4
    li r3, 0x280
    li r4, 0x1e0
    bl set_tex_stretch
    lhz r0, 0x6(r31)
    rlwinm. r0, r0, 0, 28, 28
    beq lbl_800877B0
    li r3, 0x10
    bl fn_80084BE4
    lhz r0, 0x6(r31)
    rlwinm. r0, r0, 0, 27, 27
    beq lbl_8008779C
    lfs f1, 0x3c(r31)
    bl fn_80084A7C
lbl_8008779C:
    lhz r0, 0x6(r31)
    rlwinm. r0, r0, 0, 26, 26
    beq lbl_800877B0
    lfs f1, 0x4c(r31)
    bl fn_80084AB0
lbl_800877B0:
    lfs f0, 0x1c(r31)
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r3, 0xc(r1)
    bl set_alpha
    lfs f0, 0x2c(r31)
    fctiwz f0, f0
    stfd f0, 0x10(r1)
    stfd f0, 0x18(r1)
    lwz r3, 0x14(r1)
    stfd f0, 0x20(r1)
    lwz r4, 0x1c(r1)
    lwz r5, 0x24(r1)
    bl set_rgb
    bl fn_800849C0
    b lbl_80087808
lbl_800877F0:
    li r0, 0xf1
    stw r0, 0x0(r31)
lbl_800877F8:
    li r0, 0x0
    mr r3, r31
    stw r0, lbl_80277150(r13)
    bl TskFree
lbl_80087808:
    li r3, 0x0
lbl_8008780C:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80087820() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r3, lbl_80277150(r13)
    cmplwi r3, 0x0
    beq lbl_8008783C
    bl TskExecFunc
lbl_8008783C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008784C() {
    nofralloc
    lwz r3, lbl_80277150(r13)
    cmplwi r3, 0x0
    beq lbl_80087860
    lbz r3, 0xa(r3)
    blr
lbl_80087860:
    li r3, 0x0
    blr
}

asm void fn_80087868() {
    nofralloc
    lwz r4, lbl_80277150(r13)
    cmplwi r4, 0x0
    beq lbl_80087884
    lhz r4, 0x6(r4)
    clrlwi r0, r3, 16
    and r3, r4, r0
    blr
lbl_80087884:
    li r3, 0x0
    blr
}

asm void fn_8008788C() {
    nofralloc
    lwz r4, lbl_80277150(r13)
    cmplwi r4, 0x0
    beqlr
    lhz r0, 0x6(r4)
    and r0, r0, r3
    sth r0, 0x6(r4)
    blr
}

asm void fn_800878A8() {
    nofralloc
    lwz r4, lbl_80277150(r13)
    cmplwi r4, 0x0
    beqlr
    lhz r0, 0x6(r4)
    or r0, r0, r3
    sth r0, 0x6(r4)
    blr
}

asm void fn_800878C4() {
    nofralloc
    lwz r4, lbl_80277150(r13)
    cmplwi r4, 0x0
    beqlr
    sth r3, 0x6(r4)
    blr
}

asm void fn_800878D8() {
    nofralloc
    lwz r4, lbl_80277150(r13)
    cmplwi r4, 0x0
    beqlr
    stb r3, 0xb(r4)
    blr
}

asm void fn_800878EC() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    lwz r5, lbl_80277150(r13)
    cmplwi r5, 0x0
    beq lbl_8008797C
    cmplwi r3, 0x4
    bge lbl_8008797C
    lhz r0, 0x6(r5)
    rlwinm. r0, r0, 0, 20, 20
    bne lbl_8008797C
    li r0, 0x1
    lha r4, 0x4(r5)
    slw r0, r0, r3
    slwi r6, r3, 4
    nor r31, r0, r0
    and r0, r4, r31
    addi r3, r6, 0x10
    sth r0, 0x4(r5)
    lwz r0, lbl_80277150(r13)
    add r4, r0, r6
    stfs f1, 0x1c(r4)
    lwz r0, lbl_80277150(r13)
    add r4, r0, r6
    stfs f2, 0x18(r4)
    lwz r0, lbl_80277150(r13)
    add r4, r0, r6
    stfs f3, 0x10(r4)
    lwz r0, lbl_80277150(r13)
    add r3, r0, r3
    bl fn_80087ACC
    lwz r3, lbl_80277150(r13)
    lbz r0, 0xa(r3)
    and r0, r0, r31
    stb r0, 0xa(r3)
lbl_8008797C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80087990() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    lwz r5, lbl_80277150(r13)
    cmplwi r5, 0x0
    beq lbl_80087A14
    cmplwi r3, 0x4
    bge lbl_80087A14
    lhz r0, 0x6(r5)
    rlwinm. r0, r0, 0, 20, 20
    bne lbl_80087A14
    li r0, 0x1
    lha r4, 0x4(r5)
    slw r0, r0, r3
    slwi r6, r3, 4
    nor r31, r0, r0
    and r0, r4, r31
    addi r3, r6, 0x10
    sth r0, 0x4(r5)
    lwz r0, lbl_80277150(r13)
    add r4, r0, r6
    stfs f1, 0x18(r4)
    lwz r0, lbl_80277150(r13)
    add r4, r0, r6
    stfs f2, 0x10(r4)
    lwz r0, lbl_80277150(r13)
    add r3, r0, r3
    bl fn_80087ACC
    lwz r3, lbl_80277150(r13)
    lbz r0, 0xa(r3)
    and r0, r0, r31
    stb r0, 0xa(r3)
lbl_80087A14:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80087A28() {
    nofralloc
    lwz r4, lbl_80277150(r13)
    cmplwi r4, 0x0
    beqlr
    sth r3, 0xe(r4)
    blr
}

asm void fn_80087A3C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    lwz r5, lbl_80277150(r13)
    cmplwi r5, 0x0
    beq lbl_80087AB8
    rlwinm. r0, r4, 0, 21, 21
    clrlwi r3, r4, 16
    beq lbl_80087A74
    rlwinm r0, r3, 0, 22, 20
    sth r0, 0x6(r5)
    b lbl_80087A7C
lbl_80087A74:
    ori r0, r3, 0x400
    sth r0, 0x6(r5)
lbl_80087A7C:
    rlwinm. r0, r3, 0, 18, 18
    beq lbl_80087A9C
    lwz r4, lbl_80277150(r13)
    li r3, 0x8
    lhz r0, 0x6(r4)
    ori r0, r0, 0x2000
    sth r0, 0x6(r4)
    bl fn_800842DC
lbl_80087A9C:
    lwz r4, lbl_80277150(r13)
    li r0, 0x0
    li r3, -0x5
    stb r0, 0xa(r4)
    lwz r4, lbl_80277150(r13)
    sth r31, 0xc(r4)
    bl fn_800842F8
lbl_80087AB8:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80087ACC() {
    nofralloc
    lfs f2, 0x8(r3)
    lfs f1, 0xc(r3)
    lfs f0, 0x0(r3)
    fsubs f1, f2, f1
    fdivs f0, f1, f0
    stfs f0, 0x4(r3)
    blr
}

asm void fn_80087AE8() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    li r31, 0x0
    stw r30, 0x8(r1)
    mr r30, r3
    b lbl_80087B10
lbl_80087B08:
    bl fn_801D7E68
    addi r31, r31, 0x1
lbl_80087B10:
    mr r3, r30
    bl fn_801D8E20
    cmpwi r3, 0x0
    bne lbl_80087B08
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80087B3C() {
    nofralloc
    blr
}

#else
#include "game/tsk.h"

/* velo de pantalla (tarea de 0x50 B): +0 estado, +4 canales parados, +6 flags (1 congelado, 2 terminar, 4 parar al
 * acabar, 8 textura, 0x40 respeta la pausa, 0x400 encima de todo, 0x1000 conservar el modo, 0x2000 modo 0), +8 flags de
 * dibujo, +0xA canales acabados, +0xB modo, +0xC espera, +0xE duración; 4 canales de 0x10 desde +0x10 (frames, paso,
 * destino, valor): 0 alfa, 1 gris, 2 y 3 extra */
#define V_U16(o) (((gu16*)(v + (o)))->v)
#define V_S16(o) (((gs16*)(v + (o)))->v)
#define V_F32(o) (((gf32*)(v + (o)))->v)
extern gu32 lbl_80277150;           /* velo activo */
extern gs16 lbl_80222FB0;           /* pausa del juego */
extern gf32 lbl_80279320;           /* 1.0 (un frame) */
extern gf32 lbl_80279338;           /* 0.0 */
void fn_800842F8(s32 x);
void fn_800842DC(s32 x);
void init_tpl2(s32 a, u8 mode);
void fn_80084C0C(s32 x);
void fn_80084BB4(s32 x, s32 y);
void set_tex_stretch(s32 w, s32 h);
void fn_80084BE4(s32 x);
void fn_80084A7C(f32 x);
void fn_80084AB0(f32 x);
void set_alpha(s32 a);
void set_rgb(s32 r, s32 g, s32 b);
void fn_800849C0(void);
#define VEIL() DP(u8, lbl_80277150.v)

s32 fn_80087428(u8* v, u32 msg) {
    s32 st;

    if (msg != 0) return 0;
    st = ((gs32*)v)->v;
    if (st == 0) {
        s32 k;

        if (lbl_80277150.v != 0) {
            TskFree(v);
            return 0;
        }
        DP_SET(lbl_80277150.v, v);
        V_S16(0x4) = 0;
        V_U16(0x6) = 1;
        V_U16(0x8) = 0;
        v[0xA] = 0;
        v[0xB] = 7;
        V_U16(0xC) = 0;
        V_S16(0xE) = 0;
        for (k = 0x10; k <= 0x4C; k += 4) V_F32(k) = lbl_80279338.v;
        ((gs32*)v)->v = st + 1;
        return 0;
    }
    if (st == 1) {
        u32 f = V_U16(0x6);

        if (f & 2) {
            ((gs32*)v)->v = 0xF0;
            st = 0xF0;
        } else {
            if (f & 1) { /* congelado */
                if (V_U16(0x8) & 1) {
                    V_U16(0x8) &= ~1;
                    fn_800842F8(-5);
                }
                return 0;
            }
            if (lbl_80222FB0.v == 0 || !(f & 0x40)) {
                if (V_U16(0xC) != 0) {
                    V_U16(0xC)--;
                } else {
                    s32 k, done = 0;

                    for (k = 0; k < 4; k++) {
                        u8* c = v + 0x10 + k * 0x10;
                        gf32* cf = (gf32*)c;

                        if (cf[0].v > lbl_80279338.v) {
                            cf[3].v = cf[3].v + cf[1].v;
                            cf[0].v = cf[0].v - lbl_80279320.v;
                            if (cf[0].v <= lbl_80279338.v) {
                                done++;
                                cf[3].v = cf[2].v;
                                v[0xA] |= 1 << k;
                            }
                        } else {
                            done++;
                        }
                    }
                    if (done == 4) {
                        if (V_U16(0x6) & 4) {
                            V_U16(0x6) |= 1;
                        } else if (V_S16(0xE) >= 0) {
                            if (lbl_80222FB0.v == 0) V_S16(0xE)--;
                            if (V_S16(0xE) == 0) {
                                V_U16(0x6) |= 1;
                                V_U16(0x6) |= 0x400;
                                V_S16(0xE) = -1;
                            }
                        }
                    }
                }
            }
            if (!(V_U16(0x6) & 0x1000) && v[0xB] != 7) v[0xB] = 7;
            if (V_U16(0x6) & 0x400) {
                V_U16(0x8) |= 1;
                fn_800842F8(-9);
                fn_800842DC(4);
            } else {
                V_U16(0x8) &= ~1;
                fn_800842F8(-5);
                if (V_U16(0x6) & 0x2000) {
                    v[0xB] = 0;
                    fn_800842DC(8);
                }
            }
            if (V_S16(0xE) > 0) { /* dibujar el cuadro a pantalla completa */
                u32 g = V_U16(0x6);
                f32 grey;

                init_tpl2(0, v[0xB]);
                if (g & 0x80) fn_80084C0C(0x26);
                else if (g & 0x100) fn_80084C0C(0x36);
                else if (g & 0x200) fn_80084C0C(0x46);
                fn_80084BB4(0x140, 0xF0);
                set_tex_stretch(0x280, 0x1E0);
                if (V_U16(0x6) & 8) {
                    fn_80084BE4(0x10);
                    if (V_U16(0x6) & 0x10) fn_80084A7C(V_F32(0x3C));
                    if (V_U16(0x6) & 0x20) fn_80084AB0(V_F32(0x4C));
                }
                set_alpha((s32)V_F32(0x1C));
                grey = V_F32(0x2C);
                set_rgb((s32)grey, (s32)grey, (s32)grey);
                fn_800849C0();
            }
            return 0;
        }
    }
    if (st == 0xF0) {
        ((gs32*)v)->v = 0xF1;
        st = 0xF1;
    }
    if (st == 0xF1) {
        lbl_80277150.v = 0;
        TskFree(v);
    }
    return 0;
}

void fn_80087820(void) {
    if (lbl_80277150.v != 0) TskExecFunc(VEIL());
}

u8 fn_8008784C(void) {
    return lbl_80277150.v != 0 ? VEIL()[0xA] : 0;
}

u32 fn_80087868(u16 m) {
    return lbl_80277150.v != 0 ? (((gu16*)(VEIL() + 6))->v & m) : 0;
}

void fn_8008788C(u32 m) {
    if (lbl_80277150.v != 0) ((gu16*)(VEIL() + 6))->v &= m;
}

void fn_800878A8(u32 m) {
    if (lbl_80277150.v != 0) ((gu16*)(VEIL() + 6))->v |= m;
}

void fn_800878C4(s16 f) {
    if (lbl_80277150.v != 0) ((gu16*)(VEIL() + 6))->v = (u16)f;
}

void fn_800878D8(s8 mode) {
    if (lbl_80277150.v != 0) VEIL()[0xB] = (u8)mode;
}

/* paso del canal = (destino − valor) / frames */
void fn_80087ACC(gf32* c) {
    c[1].v = (c[2].v - c[3].v) / c[0].v;
}

/* fundir el canal k desde a hasta b en n frames */
void fn_800878EC(u32 k, f32 a, f32 b, f32 n) {
    u8* v = VEIL();

    if (v != NULL && k < 4 && !(V_U16(0x6) & 0x800)) {
        u32 m = ~((1u << k) | (1u << k));
        gf32* c = (gf32*)(v + 0x10 + k * 0x10);

        V_S16(0x4) &= (s16)m;
        c[3].v = a;
        c[2].v = b;
        c[0].v = n;
        fn_80087ACC(c);
        v[0xA] &= (u8)m;
    }
}

/* fundir el canal k desde su valor actual hasta b en n frames */
void fn_80087990(u32 k, f32 b, f32 n) {
    u8* v = VEIL();

    if (v != NULL && k < 4 && !(V_U16(0x6) & 0x800)) {
        u32 m = ~((1u << k) | (1u << k));
        gf32* c = (gf32*)(v + 0x10 + k * 0x10);

        V_S16(0x4) &= (s16)m;
        c[2].v = b;
        c[0].v = n;
        fn_80087ACC(c);
        v[0xA] &= (u8)m;
    }
}

void fn_80087A28(s16 n) {
    if (lbl_80277150.v != 0) ((gs16*)(VEIL() + 0xE))->v = n;
}

/* rearmar el velo con esperas de w frames y flags f */
void fn_80087A3C(s16 w, u16 f) {
    u8* v = VEIL();

    if (v == NULL) return;
    if (f & 0x400) V_U16(0x6) = f & ~0x400;
    else V_U16(0x6) = f | 0x400;
    if (f & 0x2000) {
        V_U16(0x6) |= 0x2000;
        fn_800842DC(8);
    }
    v[0xA] = 0;
    V_U16(0xC) = (u16)w;
    fn_800842F8(-5);
}

/* RKO (02/10/26 14:09) — T5.47: C del port de fn_80086D70, fn_80086DBC y fn_80087B3C, desde el asm. Registro de las
 * cámaras 2D: 4 tablas de 0x100 CObj (lbl_8022B1B8, 0x400 B cada una) con su cuenta u16 en lbl_80277154[0..3]; las
 * cámaras de fn_8007FE60 van a la tabla 0 (como mucho 0x80). */
extern gu16 lbl_80277154[4];       /* cuentas de las 4 tablas */
extern gu32 lbl_8022B1B8[4 * 0x100]; /* 4 tablas de CObj */
void* HSD_CObjLoadDesc(void* desc);

/* CObj del descriptor desc con su ojo y su punto de mira (+0x18/+0x1C); se apunta en la tabla 0 si cabe */
void* fn_80086D70(void* desc, void* eye, void* interest) {
    void* cobj;
    u32 n;

    ((gu32*)((u8*)desc + 0x18))->v = GADDR(eye);
    ((gu32*)((u8*)desc + 0x1C))->v = GADDR(interest);
    cobj = HSD_CObjLoadDesc(desc);
    n = lbl_80277154[0].v;
    if (n < 0x80) {
        lbl_80277154[0].v = (u16)(n + 1);
        lbl_8022B1B8[n].v = GADDR(cobj);
    }
    return cobj;
}

/* vaciar las 4 tablas y sus cuentas */
void fn_80086DBC(void) {
    s32 i;

    lbl_80277154[0].v = 0;
    lbl_80277154[1].v = 0;
    lbl_80277154[2].v = 0;
    lbl_80277154[3].v = 0;
    for (i = 0; i < 4 * 0x100; i++) lbl_8022B1B8[i].v = 0;
}

/* proceso vacío de los GObj de cámara 2D (solo blr) */
void fn_80087B3C(void* gobj) {
    (void)gobj;
}
/* RKO (02/10/26 23:02) — T5.50: grabación del modo entrenamiento (registro de 0x18 B en el bloque global del script +0x64):
 * +0 modo, +4 búfer de entradas (F_LoadMalloc del pool de SLIB), +8 palabras del búfer, +0xC y +0xE (u16) posición y
 * fin (0xFFFF = vacío), +0x10/+0x14 contadores. Las llama el grupo 0x26 (0xE2 y 0xE8): como stubs, el 0xE8 con modo 2
 * liberaba un +4 basura. */
void* F_LoadMalloc(void* pool, u32 size);   /* slib.h (no se incluye: choca con la lbl_80222FB0 de arriba) */
extern u8 lbl_80222BA8[];                   /* pool de F_LoadMalloc */

void init_recording(void* rec, s32 size, s32 mode, s32 alloc) {
    u8* p = (u8*)rec;

    if (alloc != 0) {
        ((gu32*)(p + 0x4))->v = GADDR(F_LoadMalloc(lbl_80222BA8, size + 4));
        ((gs32*)(p + 0x8))->v = size / 4;
    }
    ((gs32*)(p + 0x0))->v = mode;
    ((gu32*)(p + 0x14))->v = 0;
    ((gu32*)(p + 0x10))->v = 0;
    ((gu16*)(p + 0xC))->v = 0;
    ((gu16*)(p + 0xE))->v = 0xFFFF;
}

void reset_recording(void* rec) {
    u8* p = (u8*)rec;

    ((gu32*)(p + 0x4))->v = 0;
    ((gu32*)(p + 0x8))->v = 0;
    ((gu32*)(p + 0x0))->v = 0;
    ((gu32*)(p + 0x14))->v = 0;
    ((gu32*)(p + 0x10))->v = 0;
    ((gu16*)(p + 0xC))->v = 0;
    ((gu16*)(p + 0xE))->v = 0xFFFF;
}

/* RKO (16/10/26 18:58) — T5.68 (escenarios; bloque para empalmar en gfx2d2.c antes del #endif final): fn_80086E8C(c, rival, raw),
 * entrada del mando de un personaje del entrenamiento (la llama code_800bba48.c; 628 llamadas con
 * tools/pad/entreno_opciones.pad), desde el asm. Con el 0x10 de c+0x0, 0. Si no, fn_80042C40(c, configuración de
 * botones del puerto c+0x18 (lbl_80224B58 + 0x162C + 0x10·puerto), raw); y si (s16)(fn_8001D6E8(0) + rival+0x1AC) ≥ 0,
 * intercambia los bits 0x1 y 0x2 del resultado (izquierda/derecha según el lado de la cámara). */
#define FX_U32(p, o) (((gu32*)((u8*)(p) + (o)))->v)
extern u8 lbl_80224B58[];
s32 fn_8001D6E8(s32 i);
u32 fn_80042C40(void* c, void* pad, u32 raw);
u32 fn_80086E8C(void* a, void* b, u32 x);

u32 fn_80086E8C(void* a, void* b, u32 x) {
    s32 cam = fn_8001D6E8(0);
    u32 r = 0;

    if (!(FX_U32(a, 0x0) & 0x10)) {
        int pos = (s16)((u32)cam + FX_U32(b, 0x1AC)) >= 0;

        r = fn_80042C40(a, DP(void, GADDR(lbl_80224B58) + FX_U32(a, 0x18) * 0x10u + 0x162Cu), x);
        if (pos) {
            u32 q = r & ~3u;

            if (r & 2) q |= 1;
            if (r & 1) q |= 2;
            r = q;
        }
    }
    return r;
}
#undef FX_U32

/* RKO (30/10/26 08:07) — T5.79 (P4): C del port de la grabación y reproducción de la entrada (Training → 2P Action → Record /
 * Record:Counter: el guion hr/<pj>/0010.seq de SCON4 por el grupo 0x26, 0xE5/0xE9/0xEA; en G4NJDA sus bloques solo los
 * alcanzan los valores 0x1C/0x1D del muñeco, que el menú no da), desde el asm. Registro de 0x18 B (GameState-glob +0x64):
 * +0 flags (0x80000000 grabando, 0x40000000 el búfer dio la vuelta, 0x20000000 terminada, 0x10000000 reproduciendo;
 * 0x2 = empezar sin esperar entrada, 0x1 = búfer en anillo), +4 búfer de palabras (cuenta << 16 | entrada; 0xFFFF
 * termina), +8 palabras, +0xC (u16) repeticiones de la entrada actual, +0xE (u16) entrada actual (0xFFFF = ninguna),
 * +0x10 palabras escritas, +0x14 frames grabados o posición de la reproducción. Los índices del búfer, en u32 como el
 * asm (slwi + lwzx/stwx); el orden de las lecturas y escrituras es el del asm (el búfer puede pisar el registro). */
#include "guest/ppcint.h"
#define RC_U32(o) (((gu32*)(p + (o)))->v)
#define RC_S32(o) (((gs32*)(p + (o)))->v)
#define RC_U16(o) (((gu16*)(p + (o)))->v)
#define RC_BUF(i) (DP(gu32, RC_U32(0x4) + (u32)(i) * 4u)->v)

/* siguiente entrada de la reproducción (0xFFFF = nada: sin búfer, sin terminar o al llegar al 0xFFFF del final) */
u32 handle_playback(void* rec) {
    u8* p = (u8*)rec;
    u32 v = 0xFFFF;
    u32 f;
    u32 c;

    if (RC_U32(0x4) == 0) return v;
    f = RC_U32(0x0);
    if (!(f & 0x20000000)) return v;
    if (!(f & 0x10000000)) {
        /* primera llamada: empezar por el principio o, si el anillo dio la vuelta, tras la última palabra escrita */
        if (f & 1) {
            if (f & 0x40000000) {
                s32 n = RC_S32(0x10) + 1;

                if (n < RC_S32(0x8)) RC_S32(0x14) = n;
                else RC_S32(0x14) = 0;
            } else {
                RC_S32(0x14) = 0;
            }
        } else {
            RC_S32(0x14) = 0;
        }
        RC_U16(0xC) = 0;
        RC_U16(0xE) = 0xFFFF;
        RC_U32(0x0) = RC_U32(0x0) | 0x10000000;
    }
    c = RC_U16(0xC);
    if (c != 0) {
        RC_U16(0xC) = (u16)(c - 1);
        return RC_U16(0xE);
    }
    {
        u32 e = RC_BUF(RC_S32(0x14));

        if (e == 0xFFFF) return v;
        RC_U16(0xC) = (u16)(e >> 16);
        v = e & 0xFFFF;
        RC_U16(0xE) = (u16)e;
        RC_S32(0x14) = RC_S32(0x14) + 1;
        if (RC_S32(0x14) > RC_S32(0x8)) RC_S32(0x14) = 0;
    }
    return v;
}

/* progreso ×100: con 0x40000000, 0; x = 1: frames grabados / palabras escritas; otro x ≠ 0: frames / palabras del búfer;
 * x = 0: palabras escritas / palabras del búfer (divw de Gekko) */
s32 get_recording_percent(void* rec, u32 x) {
    u8* p = (u8*)rec;

    if (RC_U32(0x0) & 0x40000000) return 0;
    if ((s32)x == 1) return PPC_DIVW((s32)((u32)RC_S32(0x14) * 100u), RC_S32(0x10));
    if ((s32)x != 0) return PPC_DIVW((s32)((u32)RC_S32(0x14) * 100u), RC_S32(0x8));
    return PPC_DIVW((s32)((u32)RC_S32(0x10) * 100u), RC_S32(0x8));
}

/* cerrar la grabación: guarda la entrada en curso (si cabe), pone el 0xFFFF final y marca 0x20000000; devuelve +0x14 */
s32 finish_recording(void* rec) {
    u8* p = (u8*)rec;
    u32 f = RC_U32(0x0);
    s32 n;

    if (f & 0x20000000) return RC_S32(0x14);
    n = RC_S32(0x10);
    if (n < RC_S32(0x8)) {
        if (f & 0x40000000) RC_S32(0x14) = RC_S32(0x14) - (s32)((RC_BUF(n) >> 16) + 1);
        {
            u32 w = ((u32)RC_U16(0xC) << 16) | RC_U16(0xE);

            RC_BUF(RC_S32(0x10)) = w;
        }
        RC_S32(0x10) = RC_S32(0x10) + 1;
        if (RC_U32(0x0) & 0x40000000) RC_S32(0x14) = RC_S32(0x14) - (s32)((RC_BUF(RC_S32(0x10)) >> 16) + 1);
    }
    RC_BUF(RC_S32(0x10)) = 0xFFFF;
    RC_U16(0xC) = 0;
    RC_U16(0xE) = 0xFFFF;
    RC_U32(0x0) = RC_U32(0x0) | 0x20000000;
    return RC_S32(0x14);
}

/* un frame de grabación con la entrada in: sin 0x80000000 espera la primera entrada con algún botón de 0x3A7F (o empieza ya
 * con 0x2) y reinicia los contadores (0); lleno: con anillo (0x1) vuelve al principio y marca 0x40000000 (devuelve 1), si
 * no, cierra como finish_recording (-1); si no, cuenta la repetición o escribe la entrada anterior y toma la nueva (0) */
s32 handle_record(void* rec, u16 in) {
    u8* p = (u8*)rec;
    u32 f = RC_U32(0x0);
    s32 ret;

    if (!(f & 0x80000000)) {
        if (!(f & 2)) {
            if (in & 0x3A7F) RC_U32(0x0) = f | 0x80000000;
        } else {
            RC_U32(0x0) = f | 0x80000000;
        }
        RC_U16(0xE) = in;
        RC_U16(0xC) = 0;
        RC_S32(0x14) = 1;
        RC_S32(0x10) = 0;
        return 0;
    }
    {
        s32 m = RC_S32(0x8);

        if (RC_S32(0x10) >= m) {
            if (!(f & 1)) {
                RC_BUF(m) = 0xFFFF;
                RC_U16(0xC) = 0;
                RC_U16(0xE) = 0xFFFF;
                RC_U32(0x0) = RC_U32(0x0) | 0x20000000;
                return -1;
            }
            RC_U32(0x0) = f | 0x40000000;
            ret = 1;
            RC_S32(0x10) = 0;
        } else {
            ret = 0;
        }
    }
    if ((u32)in == RC_U16(0xE)) {
        u32 c = RC_U16(0xC);

        if (c < 0xFFFF) {
            RC_U16(0xC) = (u16)(c + 1);
        } else {
            if (RC_U32(0x0) & 0x40000000)
                RC_S32(0x14) = RC_S32(0x14) - (s32)((RC_BUF(RC_S32(0x10)) >> 16) + 1);
            {
                u32 w = ((u32)RC_U16(0xC) << 16) | in;

                RC_BUF(RC_S32(0x10)) = w;
            }
            RC_U16(0xC) = 0;
            RC_S32(0x10) = RC_S32(0x10) + 1;
        }
    } else {
        if (RC_U32(0x0) & 0x40000000)
            RC_S32(0x14) = RC_S32(0x14) - (s32)((RC_BUF(RC_S32(0x10)) >> 16) + 1);
        {
            u32 w = ((u32)RC_U16(0xC) << 16) | RC_U16(0xE);

            RC_BUF(RC_S32(0x10)) = w;
        }
        RC_U16(0xC) = 0;
        RC_S32(0x10) = RC_S32(0x10) + 1;
        RC_U16(0xE) = in;
    }
    RC_S32(0x14) = RC_S32(0x14) + 1;
    return ret;
}

void logical_and_flags(void* rec, u32 mask) {
    u8* p = (u8*)rec;

    RC_U32(0x0) = RC_U32(0x0) & mask;
}
#undef RC_U32
#undef RC_S32
#undef RC_U16
#undef RC_BUF

/* destruir todos los GObj de la clase cls (fn_801D8E20 da el primero; fn_801D7E68 lo destruye); devuelve cuántos */
#include "game/gobj.h"
HSD_GObj* fn_801D8E20(u16 classifier);
void fn_801D7E68(HSD_GObj* gobj);

s32 fn_80087AE8(u32 cls) {
    HSD_GObj* g;
    s32 n = 0;

    while ((g = fn_801D8E20((u16)cls)) != NULL) {
        fn_801D7E68(g);
        n++;
    }
    return n;
}

/* RKO (22/11/26 23:42) — T8.19 (B): C del port de set_system_message_type (0x80086CE8, 0x88), desde el asm. Convierte el estado de la
 * unidad (DVDGetDriveStatus, que fn_800CC884 —el reproductor de vídeo, su único llamador— guarda en GameState+0xC70) en el mensaje de
 * sistema GameState+0xC6C: primero lo pone a 0 y, por la tabla de saltos jumptable_8020BE58 (índice estado + 1, cmplwi 0xC), −1 (FATAL)
 * → 4 y devuelve −1; 4 (tapa abierta) → 1; 5 (sin disco) → 0 (lo vuelve a escribir); 6 (disco equivocado) → 2; 11 (reintentar) → 3, y
 * estos devuelven 1; el resto de −1…11 y lo que cae fuera (< −1 o > 11) deja el 0 y devuelve 0. */
extern u8 lbl_8022342C[];   /* GameState (game/game.h; aquí sin la cabecera, como el resto de este bloque) */
#define GS_SYSMSG (((gs32*)(lbl_8022342C + 0xC6C))->v)
s32 set_system_message_type(s32 estado);

s32 set_system_message_type(s32 estado) {
    GS_SYSMSG = 0;
    switch (estado) {
    case -1:
        GS_SYSMSG = 4;
        return -1;
    case 4:
        GS_SYSMSG = 1;
        return 1;
    case 5:
        GS_SYSMSG = 0;
        return 1;
    case 6:
        GS_SYSMSG = 2;
        return 1;
    case 11:
        GS_SYSMSG = 3;
        return 1;
    default:
        return 0;
    }
}
#undef GS_SYSMSG
#endif
