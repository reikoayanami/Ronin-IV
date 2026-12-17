/* RKO (16/11/26 14:38) — T8.5 (A): game/memory_card.c (0x8008D5AC-0x8008EBA0, G4NJDA; TU del mapa sin fuente: dtk enlazaba su asm extraído): capa fina del juego sobre el CARD del SDK (memory_card_mount/check/format/open/create/read/write/delete/close/unmount/set_status/get_status/free_blocks…, 21 funciones); cada una guarda el resultado por canal en lbl_80277160 y reintenta con CARDGetResultCode. Sin parches de SCON4 (inventory.csv). En el DOL, su asm original; en el port, C desde el asm. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void CARDCheckAsync();
void CARDClose();
void CARDCreateAsync();
void CARDDeleteAsync();
void CARDFormatAsync();
void CARDFreeBlocks();
void CARDGetResultCode();
void CARDGetSectorSize();
void CARDGetSize();
void CARDGetStatus();
void CARDGetWorkArea();
void CARDGetXferredBytes();
void CARDMountAsync();
void CARDOpen();
void CARDReadAsync();
void CARDSetStatusAsync();
void CARDUnmount();
void CARDWriteAsync();
extern u8 lbl_8022C1C0[];
extern u8 lbl_8022C1E8[];
extern u8 lbl_8027696C[8];
extern u8 lbl_80277160[8];
extern u8 lbl_80277168[8];
extern u8 lbl_80277170[8];
extern u8 lbl_80277178[2];
extern u8 lbl_8027717C[8];
extern u8 lbl_80277184[8];
extern u8 lbl_8027718C[2];
extern u8 lbl_80277190[8];
void memcpy();
void strcpy();
void strlen();
void memory_card_free_blocks();
void fn_8008D67C();
void fn_8008D6B0();
void fn_8008D70C();
void fn_8008D7B4();
void fn_8008D950();
void memory_card_set_status();
void memory_card_get_status();
void memory_card_get_xferred_bytes();
void memory_card_write();
void memory_card_read();
void memory_card_delete();
void memory_card_close();
void memory_card_create();
void memory_card_open();
void memory_card_check();
void memory_card_format();
void memory_card_unmount();
void memory_card_get_work_area();
void memory_card_get_sector_size();
void memory_card_mount();

asm void memory_card_free_blocks() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    mr r25, r3
    lis r3, 0x8000
    mr r26, r4
    mr r27, r5
    slwi r29, r25, 2
    subi r28, r3, 0x1
    la r31, lbl_80277160(r13)
    la r30, lbl_80277190(r13)
lbl_8008D5DC:
    mr r3, r25
    mr r4, r26
    mr r5, r27
    subi r28, r28, 0x1
    bl CARDFreeBlocks
    cmpwi r3, -0x3
    beq lbl_8008D654
    bge lbl_8008D614
    cmpwi r3, -0x6
    beq lbl_8008D648
    bge lbl_8008D654
    cmpwi r3, -0x80
    beq lbl_8008D654
    b lbl_8008D654
lbl_8008D614:
    cmpwi r3, 0x0
    beq lbl_8008D62C
    bge lbl_8008D654
    cmpwi r3, -0x1
    bge lbl_8008D63C
    b lbl_8008D654
lbl_8008D62C:
    li r0, 0x0
    li r28, 0x0
    stwx r0, r31, r29
    b lbl_8008D660
lbl_8008D63C:
    li r0, 0x5
    stwx r0, r31, r29
    b lbl_8008D660
lbl_8008D648:
    lwzx r0, r30, r29
    ori r0, r0, 0x10
    stwx r0, r30, r29
lbl_8008D654:
    li r0, 0x4
    li r28, 0x0
    stwx r0, r31, r29
lbl_8008D660:
    cmpwi r28, 0x0
    bne lbl_8008D5DC
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_8008D67C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    mulli r5, r3, 0x6c
    lis r3, lbl_8022C1E8@ha
    stw r0, 0x14(r1)
    addi r0, r3, lbl_8022C1E8@l
    add r3, r0, r5
    bl fn_8008D7B4
    lwz r0, 0x14(r1)
    li r3, 0x0
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008D6B0() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    mr r3, r31
    bl strlen
    cmplwi r3, 0x20
    ble lbl_8008D6E4
    li r3, 0x1
    b lbl_8008D6F4
lbl_8008D6E4:
    mr r4, r31
    addi r3, r30, 0x20
    bl strcpy
    li r3, 0x0
lbl_8008D6F4:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008D70C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    li r7, 0x1c0
    stw r0, 0x14(r1)
    lwz r0, 0x148(r3)
    cmplwi r0, 0x0
    beq lbl_8008D740
    lwz r0, 0x14c(r3)
    cmplwi r0, 0x0
    beq lbl_8008D73C
    li r7, 0xfc0
    b lbl_8008D740
lbl_8008D73C:
    li r7, 0x19c0
lbl_8008D740:
    lwz r0, 0x170(r3)
    cmplwi r0, 0x0
    beq lbl_8008D760
    lwz r0, 0x140(r3)
    slwi r0, r0, 10
    add r7, r0, r7
    addi r7, r7, 0x200
    b lbl_8008D76C
lbl_8008D760:
    lwz r0, 0x140(r3)
    slwi r0, r0, 11
    add r7, r7, r0
lbl_8008D76C:
    cmpw r7, r5
    ble lbl_8008D77C
    subf r3, r5, r7
    b lbl_8008D7A4
lbl_8008D77C:
    cmplwi r6, 0x0
    bne lbl_8008D798
    lwz r0, 0x144(r3)
    cmplwi r0, 0x0
    bne lbl_8008D79C
    li r3, 0x1
    b lbl_8008D7A4
lbl_8008D798:
    stw r6, 0x144(r3)
lbl_8008D79C:
    bl fn_8008D950
    li r3, 0x0
lbl_8008D7A4:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_8008D7B4() {
    nofralloc
    li r5, 0x0
    li r0, 0x1c0
    stw r5, 0x38(r3)
    stw r0, 0x30(r3)
    lwz r0, 0x148(r4)
    cmplwi r0, 0x0
    beq lbl_8008D804
    lwz r0, 0x14c(r4)
    cmplwi r0, 0x0
    beq lbl_8008D7F0
    lbz r0, 0x2e(r3)
    clrrwi r0, r0, 2
    ori r0, r0, 0x1
    stb r0, 0x2e(r3)
    b lbl_8008D810
lbl_8008D7F0:
    lbz r0, 0x2e(r3)
    clrrwi r0, r0, 2
    ori r0, r0, 0x2
    stb r0, 0x2e(r3)
    b lbl_8008D810
lbl_8008D804:
    lbz r0, 0x2e(r3)
    rlwinm r0, r0, 0, 24, 29
    stb r0, 0x2e(r3)
lbl_8008D810:
    lwz r0, 0x144(r4)
    rlwinm. r0, r0, 0, 15, 15
    beq lbl_8008D830
    lbz r0, 0x2e(r3)
    rlwinm r0, r0, 0, 30, 28
    ori r0, r0, 0x4
    stb r0, 0x2e(r3)
    b lbl_8008D83C
lbl_8008D830:
    lbz r0, 0x2e(r3)
    rlwinm r0, r0, 0, 30, 28
    stb r0, 0x2e(r3)
lbl_8008D83C:
    li r6, 0x0
    li r5, 0x0
    b lbl_8008D920
lbl_8008D848:
    lwz r0, 0x170(r4)
    cmplwi r0, 0x0
    beq lbl_8008D878
    li r0, 0x3
    lhz r8, 0x34(r3)
    slw r7, r0, r5
    li r0, 0x1
    andc r7, r8, r7
    slw r0, r0, r5
    or r0, r7, r0
    sth r0, 0x34(r3)
    b lbl_8008D898
lbl_8008D878:
    li r0, 0x3
    lhz r8, 0x34(r3)
    slw r7, r0, r5
    li r0, 0x2
    andc r7, r8, r7
    slw r0, r0, r5
    or r0, r7, r0
    sth r0, 0x34(r3)
lbl_8008D898:
    lwz r0, 0x144(r4)
    srw r0, r0, r5
    clrlwi r0, r0, 30
    cmpwi r0, 0x3
    beq lbl_8008D900
    bge lbl_8008D8B8
    cmpwi r0, 0x2
    bge lbl_8008D8DC
lbl_8008D8B8:
    li r0, 0x3
    lhz r8, 0x36(r3)
    slw r7, r0, r5
    li r0, 0x1
    andc r7, r8, r7
    slw r0, r0, r5
    or r0, r7, r0
    sth r0, 0x36(r3)
    b lbl_8008D918
lbl_8008D8DC:
    li r0, 0x3
    lhz r8, 0x36(r3)
    slw r7, r0, r5
    li r0, 0x2
    andc r7, r8, r7
    slw r0, r0, r5
    or r0, r7, r0
    sth r0, 0x36(r3)
    b lbl_8008D918
lbl_8008D900:
    li r7, 0x3
    lhz r0, 0x36(r3)
    slw r7, r7, r5
    andc r0, r0, r7
    or r0, r0, r7
    sth r0, 0x36(r3)
lbl_8008D918:
    addi r5, r5, 0x2
    addi r6, r6, 0x1
lbl_8008D920:
    lwz r0, 0x140(r4)
    cmpw r6, r0
    blt lbl_8008D848
    cmpwi r6, 0x8
    beqlr
    slwi r0, r6, 1
    li r4, 0x3
    lhz r5, 0x36(r3)
    slw r0, r4, r0
    andc r0, r5, r0
    sth r0, 0x36(r3)
    blr
}

asm void fn_8008D950() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    li r5, 0x140
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r4
    stw r28, 0x10(r1)
    mr r28, r3
    mr r3, r29
    mr r4, r28
    bl memcpy
    lwz r4, 0x148(r28)
    addi r29, r29, 0x1c0
    cmplwi r4, 0x0
    beq lbl_8008D9D4
    lwz r0, 0x14c(r28)
    cmplwi r0, 0x0
    beq lbl_8008D9C4
    mr r3, r29
    li r5, 0xc00
    bl memcpy
    lwz r4, 0x14c(r28)
    addi r3, r29, 0xc00
    li r5, 0x200
    bl memcpy
    addi r29, r29, 0xe00
    b lbl_8008D9D4
lbl_8008D9C4:
    mr r3, r29
    li r5, 0x1800
    bl memcpy
    addi r29, r29, 0x1800
lbl_8008D9D4:
    lwz r0, 0x170(r28)
    cmplwi r0, 0x0
    beq lbl_8008DA28
    mr r31, r28
    li r30, 0x0
    b lbl_8008DA08
lbl_8008D9EC:
    lwz r4, 0x150(r31)
    mr r3, r29
    li r5, 0x400
    bl memcpy
    addi r29, r29, 0x400
    addi r31, r31, 0x4
    addi r30, r30, 0x1
lbl_8008DA08:
    lwz r0, 0x140(r28)
    cmpw r30, r0
    blt lbl_8008D9EC
    lwz r4, 0x170(r28)
    mr r3, r29
    li r5, 0x200
    bl memcpy
    b lbl_8008DA5C
lbl_8008DA28:
    mr r31, r28
    li r30, 0x0
    b lbl_8008DA50
lbl_8008DA34:
    lwz r4, 0x150(r31)
    mr r3, r29
    li r5, 0x800
    bl memcpy
    addi r29, r29, 0x800
    addi r31, r31, 0x4
    addi r30, r30, 0x1
lbl_8008DA50:
    lwz r0, 0x140(r28)
    cmpw r30, r0
    blt lbl_8008DA34
lbl_8008DA5C:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void memory_card_set_status() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r5, 0x8000
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    mr r31, r3
    lis r3, lbl_8022C1E8@ha
    subi r25, r5, 0x1
    mulli r4, r31, 0x6c
    slwi r27, r31, 2
    addi r0, r3, lbl_8022C1E8@l
    li r26, 0x1
    add r30, r0, r4
    la r29, lbl_80277170(r13)
    la r28, lbl_80277160(r13)
lbl_8008DAB8:
    cmpwi r26, 0x0
    beq lbl_8008DAD8
    lwzx r4, r29, r27
    mr r3, r31
    mr r5, r30
    li r6, 0x0
    bl CARDSetStatusAsync
    b lbl_8008DAE0
lbl_8008DAD8:
    mr r3, r31
    bl CARDGetResultCode
lbl_8008DAE0:
    cmpwi r3, -0x4
    subi r25, r25, 0x1
    bge lbl_8008DB04
    cmpwi r3, -0xa
    beq lbl_8008DB50
    bge lbl_8008DB50
    cmpwi r3, -0x80
    beq lbl_8008DB50
    b lbl_8008DB50
lbl_8008DB04:
    cmpwi r3, -0x1
    beq lbl_8008DB44
    bge lbl_8008DB14
    b lbl_8008DB50
lbl_8008DB14:
    cmpwi r3, 0x1
    bge lbl_8008DB50
    cmpwi r26, 0x0
    beq lbl_8008DB34
    lis r4, 0x8000
    li r26, 0x0
    subi r25, r4, 0x1
    b lbl_8008DB38
lbl_8008DB34:
    li r25, 0x0
lbl_8008DB38:
    li r0, 0x0
    stwx r0, r28, r27
    b lbl_8008DB5C
lbl_8008DB44:
    li r0, 0x5
    stwx r0, r28, r27
    b lbl_8008DB5C
lbl_8008DB50:
    li r0, 0x4
    li r25, 0x0
    stwx r0, r28, r27
lbl_8008DB5C:
    cmpwi r25, 0x0
    bne lbl_8008DAB8
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void memory_card_get_status() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, 0x8000
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r30, r3
    slwi r31, r3, 2
    la r3, lbl_80277190(r13)
    subi r26, r4, 0x1
    lwzx r0, r3, r31
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8008DBB8
    la r27, lbl_80277170(r13)
    lwzx r0, r27, r31
    cmpwi r0, -0x1
    bne lbl_8008DBCC
lbl_8008DBB8:
    li r0, 0x18
    la r3, lbl_80277160(r13)
    stwx r0, r3, r31
    li r3, 0x0
    b lbl_8008DC5C
lbl_8008DBCC:
    mulli r4, r30, 0x6c
    lis r3, lbl_8022C1E8@ha
    la r28, lbl_80277160(r13)
    addi r0, r3, lbl_8022C1E8@l
    add r29, r0, r4
lbl_8008DBE0:
    lwzx r4, r27, r31
    mr r3, r30
    mr r5, r29
    subi r26, r26, 0x1
    bl CARDGetStatus
    cmpwi r3, -0x4
    bge lbl_8008DC14
    cmpwi r3, -0xa
    beq lbl_8008DC48
    bge lbl_8008DC48
    cmpwi r3, -0x80
    beq lbl_8008DC48
    b lbl_8008DC48
lbl_8008DC14:
    cmpwi r3, -0x1
    beq lbl_8008DC3C
    bge lbl_8008DC24
    b lbl_8008DC48
lbl_8008DC24:
    cmpwi r3, 0x1
    bge lbl_8008DC48
    li r0, 0x0
    li r26, 0x0
    stwx r0, r28, r31
    b lbl_8008DC54
lbl_8008DC3C:
    li r0, 0x5
    stwx r0, r28, r31
    b lbl_8008DC54
lbl_8008DC48:
    li r0, 0x4
    li r26, 0x0
    stwx r0, r28, r31
lbl_8008DC54:
    cmpwi r26, 0x0
    bne lbl_8008DBE0
lbl_8008DC5C:
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void memory_card_get_xferred_bytes() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr r30, r3
    bl CARDGetXferredBytes
    slwi r4, r30, 2
    la r5, lbl_80277168(r13)
    cmpwi r31, 0x0
    lwzx r0, r5, r4
    mr r6, r3
    subf r3, r0, r3
    beq lbl_8008DCB0
    stwx r6, r5, r4
lbl_8008DCB0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void memory_card_write() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stmw r20, 0x10(r1)
    mr r21, r4
    lis r4, 0x8000
    mr r20, r3
    clrlwi. r0, r21, 27
    li r25, 0x1
    subi r24, r4, 0x1
    beq lbl_8008DD0C
    slwi r0, r20, 2
    li r5, 0x17
    la r4, lbl_80277160(r13)
    li r3, 0x0
    stwx r5, r4, r0
    b lbl_8008DE30
lbl_8008DD0C:
    slwi r26, r20, 2
    la r3, lbl_80277184(r13)
    lwzx r8, r3, r26
    lis r3, lbl_8022C1C0@ha
    mulli r4, r20, 0x14
    clrlwi r31, r7, 31
    addi r0, r3, lbl_8022C1C0@l
    rlwinm r29, r7, 0, 30, 30
    mullw r22, r5, r8
    la r28, lbl_80277160(r13)
    add r30, r0, r4
    la r27, lbl_80277190(r13)
    mullw r23, r6, r8
lbl_8008DD40:
    cmpwi r31, 0x0
    bne lbl_8008DD50
    cmpwi r25, 0x0
    bne lbl_8008DD5C
lbl_8008DD50:
    mr r3, r20
    bl CARDGetResultCode
    b lbl_8008DD74
lbl_8008DD5C:
    mr r3, r30
    mr r4, r21
    mr r5, r22
    mr r6, r23
    li r7, 0x0
    bl CARDWriteAsync
lbl_8008DD74:
    cmpwi r3, -0x5
    subi r24, r24, 0x1
    beq lbl_8008DE10
    bge lbl_8008DDA8
    cmpwi r3, -0xe
    beq lbl_8008DE1C
    bge lbl_8008DD9C
    cmpwi r3, -0x80
    beq lbl_8008DE1C
    b lbl_8008DE1C
lbl_8008DD9C:
    cmpwi r3, -0x9
    bge lbl_8008DE1C
    b lbl_8008DE1C
lbl_8008DDA8:
    cmpwi r3, -0x1
    beq lbl_8008DDF8
    bge lbl_8008DDB8
    b lbl_8008DE1C
lbl_8008DDB8:
    cmpwi r3, 0x1
    bge lbl_8008DE1C
    cmpwi r25, 0x0
    beq lbl_8008DDE8
    cmpwi r31, 0x0
    bne lbl_8008DDE8
    cmpwi r29, 0x0
    beq lbl_8008DDE8
    lis r4, 0x8000
    li r25, 0x0
    subi r24, r4, 0x1
    b lbl_8008DDEC
lbl_8008DDE8:
    li r24, 0x0
lbl_8008DDEC:
    li r0, 0x0
    stwx r0, r28, r26
    b lbl_8008DE28
lbl_8008DDF8:
    li r0, 0x5
    cmpwi r29, 0x0
    stwx r0, r28, r26
    bne lbl_8008DE28
    li r24, 0x0
    b lbl_8008DE28
lbl_8008DE10:
    lwzx r0, r27, r26
    ori r0, r0, 0x10
    stwx r0, r27, r26
lbl_8008DE1C:
    li r0, 0x4
    li r24, 0x0
    stwx r0, r28, r26
lbl_8008DE28:
    cmpwi r24, 0x0
    bne lbl_8008DD40
lbl_8008DE30:
    lmw r20, 0x10(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void memory_card_read() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    stmw r20, 0x10(r1)
    mr r21, r4
    lis r4, 0x8000
    mr r20, r3
    clrlwi. r0, r21, 27
    li r25, 0x1
    subi r24, r4, 0x1
    beq lbl_8008DE88
    slwi r0, r20, 2
    li r5, 0x17
    la r4, lbl_80277160(r13)
    li r3, 0x0
    stwx r5, r4, r0
    b lbl_8008DFAC
lbl_8008DE88:
    slwi r26, r20, 2
    la r3, lbl_80277184(r13)
    lwzx r8, r3, r26
    lis r3, lbl_8022C1C0@ha
    mulli r4, r20, 0x14
    clrlwi r31, r7, 31
    addi r0, r3, lbl_8022C1C0@l
    rlwinm r29, r7, 0, 30, 30
    mullw r22, r5, r8
    la r28, lbl_80277160(r13)
    add r30, r0, r4
    la r27, lbl_80277190(r13)
    mullw r23, r6, r8
lbl_8008DEBC:
    cmpwi r31, 0x0
    bne lbl_8008DECC
    cmpwi r25, 0x0
    bne lbl_8008DED8
lbl_8008DECC:
    mr r3, r20
    bl CARDGetResultCode
    b lbl_8008DEF0
lbl_8008DED8:
    mr r3, r30
    mr r4, r21
    mr r5, r22
    mr r6, r23
    li r7, 0x0
    bl CARDReadAsync
lbl_8008DEF0:
    cmpwi r3, -0x5
    subi r24, r24, 0x1
    beq lbl_8008DF8C
    bge lbl_8008DF24
    cmpwi r3, -0xe
    beq lbl_8008DF98
    bge lbl_8008DF18
    cmpwi r3, -0x80
    beq lbl_8008DF98
    b lbl_8008DF98
lbl_8008DF18:
    cmpwi r3, -0x9
    bge lbl_8008DF98
    b lbl_8008DF98
lbl_8008DF24:
    cmpwi r3, -0x1
    beq lbl_8008DF74
    bge lbl_8008DF34
    b lbl_8008DF98
lbl_8008DF34:
    cmpwi r3, 0x1
    bge lbl_8008DF98
    cmpwi r25, 0x0
    beq lbl_8008DF64
    cmpwi r31, 0x0
    bne lbl_8008DF64
    cmpwi r29, 0x0
    beq lbl_8008DF64
    lis r4, 0x8000
    li r25, 0x0
    subi r24, r4, 0x1
    b lbl_8008DF68
lbl_8008DF64:
    li r24, 0x0
lbl_8008DF68:
    li r0, 0x0
    stwx r0, r28, r26
    b lbl_8008DFA4
lbl_8008DF74:
    li r0, 0x5
    cmpwi r29, 0x0
    stwx r0, r28, r26
    bne lbl_8008DFA4
    li r24, 0x0
    b lbl_8008DFA4
lbl_8008DF8C:
    lwzx r0, r27, r26
    ori r0, r0, 0x10
    stwx r0, r27, r26
lbl_8008DF98:
    li r0, 0x4
    li r24, 0x0
    stwx r0, r28, r26
lbl_8008DFA4:
    cmpwi r24, 0x0
    bne lbl_8008DEBC
lbl_8008DFAC:
    lmw r20, 0x10(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void memory_card_delete() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r26, r3
    lis r3, 0x8000
    mr r27, r4
    li r29, 0x1
    slwi r31, r26, 2
    subi r28, r3, 0x1
    la r30, lbl_80277160(r13)
lbl_8008DFEC:
    cmpwi r29, 0x0
    beq lbl_8008E008
    mr r3, r26
    mr r4, r27
    li r5, 0x0
    bl CARDDeleteAsync
    b lbl_8008E010
lbl_8008E008:
    mr r3, r26
    bl CARDGetResultCode
lbl_8008E010:
    cmpwi r3, -0x4
    subi r28, r28, 0x1
    bge lbl_8008E034
    cmpwi r3, -0xa
    beq lbl_8008E080
    bge lbl_8008E080
    cmpwi r3, -0x80
    beq lbl_8008E080
    b lbl_8008E080
lbl_8008E034:
    cmpwi r3, -0x1
    beq lbl_8008E074
    bge lbl_8008E044
    b lbl_8008E080
lbl_8008E044:
    cmpwi r3, 0x1
    bge lbl_8008E080
    cmpwi r29, 0x0
    beq lbl_8008E064
    lis r4, 0x8000
    li r29, 0x0
    subi r28, r4, 0x1
    b lbl_8008E068
lbl_8008E064:
    li r28, 0x0
lbl_8008E068:
    li r0, 0x0
    stwx r0, r30, r31
    b lbl_8008E08C
lbl_8008E074:
    li r0, 0x5
    stwx r0, r30, r31
    b lbl_8008E08C
lbl_8008E080:
    li r0, 0x4
    li r28, 0x0
    stwx r0, r30, r31
lbl_8008E08C:
    cmpwi r28, 0x0
    bne lbl_8008DFEC
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void memory_card_close() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, 0x8000
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    slwi r31, r3, 2
    la r30, lbl_80277190(r13)
    subi r26, r4, 0x1
    lwzx r0, r30, r31
    rlwinm. r0, r0, 0, 29, 29
    bne lbl_8008E0E8
    li r0, 0x16
    la r3, lbl_80277160(r13)
    stwx r0, r3, r31
    li r3, 0x0
    b lbl_8008E17C
lbl_8008E0E8:
    mulli r4, r3, 0x14
    lis r3, lbl_8022C1C0@ha
    la r28, lbl_80277170(r13)
    addi r0, r3, lbl_8022C1C0@l
    add r29, r0, r4
    la r27, lbl_80277160(r13)
lbl_8008E100:
    mr r3, r29
    subi r26, r26, 0x1
    bl CARDClose
    cmpwi r3, -0x2
    beq lbl_8008E168
    bge lbl_8008E128
    cmpwi r3, -0x80
    beq lbl_8008E168
    blt lbl_8008E168
    b lbl_8008E168
lbl_8008E128:
    cmpwi r3, 0x0
    beq lbl_8008E138
    bge lbl_8008E168
    b lbl_8008E15C
lbl_8008E138:
    lwzx r4, r30, r31
    li r5, -0x1
    li r0, 0x0
    stwx r5, r28, r31
    rlwinm r4, r4, 0, 30, 28
    li r26, 0x0
    stwx r4, r30, r31
    stwx r0, r27, r31
    b lbl_8008E174
lbl_8008E15C:
    li r0, 0x5
    stwx r0, r27, r31
    b lbl_8008E174
lbl_8008E168:
    li r0, 0x4
    li r26, 0x0
    stwx r0, r27, r31
lbl_8008E174:
    cmpwi r26, 0x0
    bne lbl_8008E100
lbl_8008E17C:
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void memory_card_create() {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    lis r7, 0x8000
    stw r0, 0x44(r1)
    stmw r20, 0x10(r1)
    mr r20, r3
    lis r3, lbl_8022C1C0@ha
    mr r21, r4
    mulli r6, r20, 0x14
    mr r22, r5
    addi r0, r3, lbl_8022C1C0@l
    subi r23, r7, 0x1
    add r26, r0, r6
    slwi r25, r20, 2
    addi r30, r26, 0x4
    li r24, 0x1
    la r31, lbl_80277184(r13)
    la r29, lbl_80277170(r13)
    la r28, lbl_80277190(r13)
    la r27, lbl_80277160(r13)
lbl_8008E1E0:
    cmpwi r24, 0x0
    beq lbl_8008E208
    lwzx r0, r31, r25
    mr r3, r20
    mr r4, r21
    mr r6, r26
    mullw r5, r22, r0
    li r7, 0x0
    bl CARDCreateAsync
    b lbl_8008E210
lbl_8008E208:
    mr r3, r20
    bl CARDGetResultCode
lbl_8008E210:
    cmpwi r3, -0x5
    subi r23, r23, 0x1
    beq lbl_8008E2AC
    bge lbl_8008E244
    cmpwi r3, -0xc
    beq lbl_8008E2B8
    bge lbl_8008E238
    cmpwi r3, -0x80
    beq lbl_8008E2B8
    b lbl_8008E2B8
lbl_8008E238:
    cmpwi r3, -0x6
    bge lbl_8008E2B8
    b lbl_8008E2B8
lbl_8008E244:
    cmpwi r3, -0x1
    beq lbl_8008E2A0
    bge lbl_8008E25C
    cmpwi r3, -0x3
    beq lbl_8008E2B8
    b lbl_8008E2B8
lbl_8008E25C:
    cmpwi r3, 0x1
    bge lbl_8008E2B8
    cmpwi r24, 0x0
    beq lbl_8008E27C
    lis r4, 0x8000
    li r24, 0x0
    subi r23, r4, 0x1
    b lbl_8008E294
lbl_8008E27C:
    lwzx r0, r28, r25
    li r23, 0x0
    lwz r4, 0x0(r30)
    ori r0, r0, 0x4
    stwx r4, r29, r25
    stwx r0, r28, r25
lbl_8008E294:
    li r0, 0x0
    stwx r0, r27, r25
    b lbl_8008E2C4
lbl_8008E2A0:
    li r0, 0x5
    stwx r0, r27, r25
    b lbl_8008E2C4
lbl_8008E2AC:
    lwzx r0, r28, r25
    ori r0, r0, 0x10
    stwx r0, r28, r25
lbl_8008E2B8:
    li r0, 0x4
    li r23, 0x0
    stwx r0, r27, r25
lbl_8008E2C4:
    cmpwi r23, 0x0
    bne lbl_8008E1E0
    lmw r20, 0x10(r1)
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}

asm void memory_card_open() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    lis r6, 0x8000
    stw r0, 0x34(r1)
    stmw r23, 0xc(r1)
    mr r23, r3
    lis r3, lbl_8022C1C0@ha
    mr r24, r4
    mulli r5, r23, 0x14
    subi r25, r6, 0x1
    addi r0, r3, lbl_8022C1C0@l
    slwi r26, r23, 2
    add r27, r0, r5
    la r31, lbl_80277160(r13)
    addi r30, r27, 0x4
    la r29, lbl_80277170(r13)
    la r28, lbl_80277190(r13)
lbl_8008E324:
    mr r3, r23
    mr r4, r24
    mr r5, r27
    subi r25, r25, 0x1
    bl CARDOpen
    cmpwi r3, -0x6
    beq lbl_8008E3D0
    bge lbl_8008E368
    cmpwi r3, -0xd
    beq lbl_8008E3DC
    bge lbl_8008E35C
    cmpwi r3, -0x80
    beq lbl_8008E3DC
    b lbl_8008E3DC
lbl_8008E35C:
    cmpwi r3, -0xa
    beq lbl_8008E3DC
    b lbl_8008E3DC
lbl_8008E368:
    cmpwi r3, -0x2
    beq lbl_8008E3DC
    bge lbl_8008E380
    cmpwi r3, -0x4
    beq lbl_8008E390
    b lbl_8008E3DC
lbl_8008E380:
    cmpwi r3, 0x0
    beq lbl_8008E3A0
    bge lbl_8008E3DC
    b lbl_8008E3C4
lbl_8008E390:
    li r0, 0x13
    li r25, 0x0
    stwx r0, r31, r26
    b lbl_8008E3E8
lbl_8008E3A0:
    lwzx r4, r28, r26
    li r0, 0x0
    lwz r5, 0x0(r30)
    li r25, 0x0
    ori r4, r4, 0x4
    stwx r0, r31, r26
    stwx r5, r29, r26
    stwx r4, r28, r26
    b lbl_8008E3E8
lbl_8008E3C4:
    li r0, 0x5
    stwx r0, r31, r26
    b lbl_8008E3E8
lbl_8008E3D0:
    lwzx r0, r28, r26
    ori r0, r0, 0x10
    stwx r0, r28, r26
lbl_8008E3DC:
    li r0, 0x4
    li r25, 0x0
    stwx r0, r31, r26
lbl_8008E3E8:
    cmpwi r25, 0x0
    bne lbl_8008E324
    lmw r23, 0xc(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void memory_card_check() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r26, 0x8(r1)
    mr r26, r3
    lis r3, 0x8000
    li r28, 0x1
    subi r27, r3, 0x1
    slwi r29, r26, 2
    la r31, lbl_80277160(r13)
    la r30, lbl_80277190(r13)
lbl_8008E430:
    cmpwi r28, 0x0
    beq lbl_8008E448
    mr r3, r26
    li r4, 0x0
    bl CARDCheckAsync
    b lbl_8008E450
lbl_8008E448:
    mr r3, r26
    bl CARDGetResultCode
lbl_8008E450:
    cmpwi r3, -0x6
    subi r27, r27, 0x1
    beq lbl_8008E4CC
    bge lbl_8008E478
    cmpwi r3, -0xd
    beq lbl_8008E4D8
    bge lbl_8008E4D8
    cmpwi r3, -0x80
    beq lbl_8008E4D8
    b lbl_8008E4D8
lbl_8008E478:
    cmpwi r3, -0x1
    beq lbl_8008E4C0
    bge lbl_8008E490
    cmpwi r3, -0x3
    beq lbl_8008E4D8
    b lbl_8008E4D8
lbl_8008E490:
    cmpwi r3, 0x1
    bge lbl_8008E4D8
    cmpwi r28, 0x0
    beq lbl_8008E4B0
    lis r4, 0x8000
    li r28, 0x0
    subi r27, r4, 0x1
    b lbl_8008E4B4
lbl_8008E4B0:
    li r27, 0x0
lbl_8008E4B4:
    li r0, 0x0
    stwx r0, r31, r29
    b lbl_8008E4E4
lbl_8008E4C0:
    li r0, 0x5
    stwx r0, r31, r29
    b lbl_8008E4E4
lbl_8008E4CC:
    lwzx r0, r30, r29
    ori r0, r0, 0x10
    stwx r0, r30, r29
lbl_8008E4D8:
    li r0, 0x4
    li r27, 0x0
    stwx r0, r31, r29
lbl_8008E4E4:
    cmpwi r27, 0x0
    bne lbl_8008E430
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void memory_card_format() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r25, 0x14(r1)
    mr r25, r3
    lis r3, 0x8000
    li r27, 0x1
    subi r26, r3, 0x1
    slwi r29, r25, 2
    la r31, lbl_80277160(r13)
    la r30, lbl_80277190(r13)
lbl_8008E52C:
    cmpwi r27, 0x0
    beq lbl_8008E544
    mr r3, r25
    li r4, 0x0
    bl CARDFormatAsync
    b lbl_8008E54C
lbl_8008E544:
    mr r3, r25
    bl CARDGetResultCode
lbl_8008E54C:
    cmpwi r3, -0x3
    mr r28, r3
    subi r26, r26, 0x1
    beq lbl_8008E638
    bge lbl_8008E578
    cmpwi r3, -0x5
    beq lbl_8008E62C
    bge lbl_8008E638
    cmpwi r3, -0x80
    beq lbl_8008E638
    b lbl_8008E638
lbl_8008E578:
    cmpwi r3, 0x0
    beq lbl_8008E590
    bge lbl_8008E638
    cmpwi r3, -0x1
    bge lbl_8008E620
    b lbl_8008E638
lbl_8008E590:
    cmpwi r27, 0x0
    beq lbl_8008E5A8
    lis r3, 0x8000
    li r27, 0x0
    subi r26, r3, 0x1
    b lbl_8008E608
lbl_8008E5A8:
    mr r3, r25
    li r26, 0x0
    li r4, 0x1
    bl memory_card_get_sector_size
    lwzx r0, r31, r29
    cmpwi r0, 0x0
    beq lbl_8008E5D0
    li r0, 0x10
    stwx r0, r31, r29
    b lbl_8008E644
lbl_8008E5D0:
    mr r3, r25
    li r4, 0x0
    bl memory_card_get_sector_size
    lwzx r0, r31, r29
    cmpwi r0, 0x0
    beq lbl_8008E608
    cmpwi r0, 0x7
    bne lbl_8008E5FC
    li r0, 0x11
    stwx r0, r31, r29
    b lbl_8008E644
lbl_8008E5FC:
    li r0, 0x12
    stwx r0, r31, r29
    b lbl_8008E644
lbl_8008E608:
    lwzx r3, r30, r29
    li r0, 0x0
    stwx r0, r31, r29
    rlwinm r0, r3, 0, 28, 26
    stwx r0, r30, r29
    b lbl_8008E644
lbl_8008E620:
    li r0, 0x5
    stwx r0, r31, r29
    b lbl_8008E644
lbl_8008E62C:
    lwzx r0, r30, r29
    ori r0, r0, 0x10
    stwx r0, r30, r29
lbl_8008E638:
    li r0, 0x4
    li r26, 0x0
    stwx r0, r31, r29
lbl_8008E644:
    cmpwi r26, 0x0
    bne lbl_8008E52C
    mr r3, r28
    lmw r25, 0x14(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void memory_card_unmount() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r4, 0x8000
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    slwi r29, r3, 2
    la r30, lbl_80277190(r13)
    mr r27, r3
    subi r28, r4, 0x1
    lwzx r0, r30, r29
    rlwinm. r0, r0, 0, 29, 29
    beq lbl_8008E698
    bl memory_card_close
lbl_8008E698:
    la r31, lbl_80277160(r13)
lbl_8008E69C:
    mr r3, r27
    subi r28, r28, 0x1
    bl CARDUnmount
    cmpwi r3, -0x2
    beq lbl_8008E704
    bge lbl_8008E6CC
    cmpwi r3, -0x80
    beq lbl_8008E704
    blt lbl_8008E704
    cmpwi r3, -0x3
    bge lbl_8008E6DC
    b lbl_8008E704
lbl_8008E6CC:
    cmpwi r3, 0x0
    beq lbl_8008E6DC
    bge lbl_8008E704
    b lbl_8008E6F8
lbl_8008E6DC:
    lwzx r4, r30, r29
    li r0, 0x0
    stwx r0, r31, r29
    li r28, 0x0
    rlwinm r0, r4, 0, 31, 29
    stwx r0, r30, r29
    b lbl_8008E710
lbl_8008E6F8:
    li r0, 0x5
    stwx r0, r31, r29
    b lbl_8008E710
lbl_8008E704:
    li r0, 0x4
    li r28, 0x0
    stwx r0, r31, r29
lbl_8008E710:
    cmpwi r28, 0x0
    bne lbl_8008E69C
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void memory_card_get_work_area() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r27, r3
    lis r3, 0x8000
    la r29, lbl_80277178(r13)
    slwi r0, r27, 1
    slwi r31, r27, 2
    add r29, r29, r0
    subi r28, r3, 0x1
    la r30, lbl_80277160(r13)
lbl_8008E75C:
    mr r3, r27
    mr r4, r29
    subi r28, r28, 0x1
    bl CARDGetWorkArea
    cmpwi r3, -0x2
    beq lbl_8008E7B4
    bge lbl_8008E788
    cmpwi r3, -0x80
    beq lbl_8008E7B4
    blt lbl_8008E7B4
    b lbl_8008E7B4
lbl_8008E788:
    cmpwi r3, 0x0
    beq lbl_8008E798
    bge lbl_8008E7B4
    b lbl_8008E7A8
lbl_8008E798:
    li r0, 0x0
    li r28, 0x0
    stwx r0, r30, r31
    b lbl_8008E7CC
lbl_8008E7A8:
    li r0, 0x5
    stwx r0, r30, r31
    b lbl_8008E7CC
lbl_8008E7B4:
    lis r3, 0x1
    li r0, 0x9
    subi r3, r3, 0x1
    stwx r0, r30, r31
    li r28, 0x0
    sth r3, 0x0(r29)
lbl_8008E7CC:
    cmpwi r28, 0x0
    bne lbl_8008E75C
    lhz r3, 0x0(r29)
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void memory_card_get_sector_size() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmpwi r4, 0x0
    lis r4, 0x8000
    stw r0, 0x24(r1)
    stmw r27, 0xc(r1)
    mr r30, r3
    subi r31, r4, 0x1
    beq lbl_8008E898
    slwi r0, r30, 1
    la r27, lbl_8027718C(r13)
    add r27, r27, r0
    slwi r29, r30, 2
    la r28, lbl_80277160(r13)
lbl_8008E824:
    mr r3, r30
    mr r4, r27
    subi r31, r31, 0x1
    bl CARDGetSize
    cmpwi r3, -0x2
    beq lbl_8008E87C
    bge lbl_8008E850
    cmpwi r3, -0x80
    beq lbl_8008E87C
    blt lbl_8008E87C
    b lbl_8008E87C
lbl_8008E850:
    cmpwi r3, 0x0
    beq lbl_8008E860
    bge lbl_8008E87C
    b lbl_8008E870
lbl_8008E860:
    li r0, 0x0
    li r31, 0x0
    stwx r0, r28, r29
    b lbl_8008E888
lbl_8008E870:
    li r0, 0x5
    stwx r0, r28, r29
    b lbl_8008E888
lbl_8008E87C:
    li r0, 0x6
    li r31, 0x0
    stwx r0, r28, r29
lbl_8008E888:
    cmpwi r31, 0x0
    bne lbl_8008E824
    lhz r3, 0x0(r27)
    b lbl_8008E930
lbl_8008E898:
    slwi r27, r30, 2
    la r29, lbl_80277184(r13)
    add r29, r29, r27
    la r28, lbl_80277160(r13)
lbl_8008E8A8:
    mr r3, r30
    mr r4, r29
    subi r31, r31, 0x1
    bl CARDGetSectorSize
    cmpwi r3, -0x2
    beq lbl_8008E918
    bge lbl_8008E8D4
    cmpwi r3, -0x80
    beq lbl_8008E918
    blt lbl_8008E918
    b lbl_8008E918
lbl_8008E8D4:
    cmpwi r3, 0x0
    beq lbl_8008E8E4
    bge lbl_8008E918
    b lbl_8008E90C
lbl_8008E8E4:
    lwz r0, 0x0(r29)
    li r31, 0x0
    cmplwi r0, 0x2000
    beq lbl_8008E900
    li r0, 0x8
    stwx r0, r28, r27
    b lbl_8008E924
lbl_8008E900:
    li r0, 0x0
    stwx r0, r28, r27
    b lbl_8008E924
lbl_8008E90C:
    li r0, 0x5
    stwx r0, r28, r27
    b lbl_8008E924
lbl_8008E918:
    li r0, 0x7
    li r31, 0x0
    stwx r0, r28, r27
lbl_8008E924:
    cmpwi r31, 0x0
    bne lbl_8008E8A8
    lwz r3, 0x0(r29)
lbl_8008E930:
    lmw r27, 0xc(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void memory_card_mount() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r22, 0x8(r1)
    mr r23, r3
    lis r3, 0x8000
    la r27, lbl_8027717C(r13)
    slwi r28, r23, 2
    li r24, 0x1
    subi r25, r3, 0x1
    lwzx r0, r27, r28
    cmplwi r0, 0x0
    beq lbl_8008EB68
    la r31, lbl_8027696C(r13)
    la r30, lbl_80277190(r13)
    la r29, lbl_80277160(r13)
lbl_8008E984:
    clrlwi. r22, r24, 31
    beq lbl_8008E9A4
    lwzx r4, r27, r28
    mr r3, r23
    lwzx r5, r31, r28
    li r6, 0x0
    bl CARDMountAsync
    b lbl_8008E9AC
lbl_8008E9A4:
    mr r3, r23
    bl CARDGetResultCode
lbl_8008E9AC:
    cmpwi r3, -0x5
    mr r26, r3
    subi r25, r25, 0x1
    beq lbl_8008EB38
    bge lbl_8008E9E4
    cmpwi r3, -0xd
    beq lbl_8008EAD8
    bge lbl_8008E9D8
    cmpwi r3, -0x80
    beq lbl_8008EB44
    b lbl_8008EB44
lbl_8008E9D8:
    cmpwi r3, -0x6
    bge lbl_8008EA9C
    b lbl_8008EB44
lbl_8008E9E4:
    cmpwi r3, -0x1
    beq lbl_8008EB2C
    bge lbl_8008E9F4
    b lbl_8008EB44
lbl_8008E9F4:
    cmpwi r3, 0x1
    bge lbl_8008EB44
    cmplwi r22, 0x0
    beq lbl_8008EA14
    lis r3, 0x8000
    clrrwi r24, r24, 1
    subi r25, r3, 0x1
    b lbl_8008EA90
lbl_8008EA14:
    lwzx r0, r30, r28
    mr r3, r23
    li r25, 0x0
    ori r0, r0, 0x2
    stwx r0, r30, r28
    bl memory_card_get_work_area
    mr r3, r23
    li r4, 0x1
    bl memory_card_get_sector_size
    lwzx r0, r29, r28
    cmpwi r0, 0x0
    beq lbl_8008EA50
    li r0, 0xb
    stwx r0, r29, r28
    b lbl_8008EB5C
lbl_8008EA50:
    mr r3, r23
    li r4, 0x0
    bl memory_card_get_sector_size
    lwzx r0, r29, r28
    cmpwi r0, 0x0
    beq lbl_8008EA88
    cmpwi r0, 0x7
    bne lbl_8008EA7C
    li r0, 0xc
    stwx r0, r29, r28
    b lbl_8008EB5C
lbl_8008EA7C:
    li r0, 0xd
    stwx r0, r29, r28
    b lbl_8008EB5C
lbl_8008EA88:
    mr r3, r23
    bl memory_card_check
lbl_8008EA90:
    li r0, 0x0
    stwx r0, r29, r28
    b lbl_8008EB5C
lbl_8008EA9C:
    rlwinm. r0, r24, 0, 27, 27
    beq lbl_8008EAC0
    lwzx r3, r30, r28
    li r0, 0x4
    stwx r0, r29, r28
    li r25, 0x0
    ori r0, r3, 0x12
    stwx r0, r30, r28
    b lbl_8008EB5C
lbl_8008EAC0:
    mr r3, r23
    bl memory_card_check
    lis r3, 0x8000
    ori r24, r24, 0x11
    subi r25, r3, 0x1
    b lbl_8008EB5C
lbl_8008EAD8:
    lwzx r0, r30, r28
    mr r3, r23
    li r25, 0x0
    li r4, 0x0
    ori r0, r0, 0x2
    stwx r0, r30, r28
    bl memory_card_get_sector_size
    lwzx r0, r29, r28
    cmpwi r0, 0x0
    beq lbl_8008EB20
    cmpwi r0, 0x7
    bne lbl_8008EB14
    li r0, 0xe
    stwx r0, r29, r28
    b lbl_8008EB5C
lbl_8008EB14:
    li r0, 0xf
    stwx r0, r29, r28
    b lbl_8008EB5C
lbl_8008EB20:
    li r0, 0x4
    stwx r0, r29, r28
    b lbl_8008EB5C
lbl_8008EB2C:
    li r0, 0x5
    stwx r0, r29, r28
    b lbl_8008EB5C
lbl_8008EB38:
    lwzx r0, r30, r28
    ori r0, r0, 0x10
    stwx r0, r30, r28
lbl_8008EB44:
    lwzx r3, r30, r28
    li r0, 0x4
    stwx r0, r29, r28
    li r25, 0x0
    rlwinm r0, r3, 0, 31, 29
    stwx r0, r30, r28
lbl_8008EB5C:
    cmpwi r25, 0x0
    bne lbl_8008E984
    b lbl_8008EB88
lbl_8008EB68:
    la r5, lbl_80277190(r13)
    li r0, 0xa
    lwzx r4, r5, r28
    la r3, lbl_80277160(r13)
    stwx r0, r3, r28
    li r26, 0x0
    rlwinm r0, r4, 0, 31, 29
    stwx r0, r5, r28
lbl_8008EB88:
    mr r3, r26
    lmw r22, 0x8(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

#else
/* RKO (16/11/26 14:43) — T8.5 (A): C del port de las 21 funciones de memory_card.c, desde el asm de GNT4. Capa del juego sobre el CARD del
 * SDK: cada operación guarda su resultado por canal en lbl_80277160 (0 bien, 4 error, 5 ocupada, 6-0x18 códigos propios) y repite en un
 * bucle con un contador de 0x7FFFFFFF intentos. Las asíncronas arrancan la orden y, con READY, siguen sondeando CARDGetResultCode (BUSY =
 * estado 5 y otra vuelta; el contador se repone a 0x7FFFFFFF al arrancar). Todas devuelven el último resultado del CARD (el r3 que deja el
 * asm), salvo las salidas tempranas (0). Estado por canal (.sbss, índices por canal en u32 como el asm):
 *   lbl_80277160 estado · lbl_80277168 bytes transferidos · lbl_80277170 fileNo (-1 = ninguno) · lbl_80277178 codificación (u16)
 *   lbl_8027717C área de trabajo · lbl_80277184 tamaño de sector · lbl_8027718C tamaño de la tarjeta (u16)
 *   lbl_80277190 banderas: 0x2 montada, 0x4 fichero abierto, 0x10 tarjeta con error de E/S o rota
 *   lbl_8022C1C0 CARDFileInfo por canal (0x14 B) · lbl_8022C1E8 CARDStat por canal (0x6C B) · lbl_8027696C callbacks de extracción.
 * Ninguna la alcanza todavía el juego del port (la máquina de la tarjeta es de T8.6): se validan con ppcdiff --mode card. */
#include "game/sdk.h"
#include "guest/ppcint.h"

extern u8 lbl_8022C1C0[];   /* CARDFileInfo[2] */
extern u8 lbl_8022C1E8[];   /* CARDStat[2] */
extern u8 lbl_8027696C[];   /* .sdata: callbacks de extracción por canal (fn_8008EE70, fn_8008EE20) */
extern u8 lbl_80277160[];   /* estado por canal */
extern u8 lbl_80277168[];   /* bytes transferidos */
extern u8 lbl_80277170[];   /* fileNo */
extern u8 lbl_80277178[];   /* codificación (u16) */
extern u8 lbl_8027717C[];   /* área de trabajo */
extern u8 lbl_80277184[];   /* tamaño de sector */
extern u8 lbl_8027718C[];   /* tamaño de la tarjeta (u16) */
extern u8 lbl_80277190[];   /* banderas */

/* dirección del elemento chan de un array por canal (aritmética de 32 bits, como el asm) */
#define MC_AT(base, chan, sz) ((u32)GADDR(base) + (u32)(chan) * (u32)(sz))
#define MC_S32(base, chan)    (DP(gs32, MC_AT(base, chan, 4))->v)
#define MC_U32(base, chan)    (DP(gu32, MC_AT(base, chan, 4))->v)
#define MC_ST(chan)           MC_S32(lbl_80277160, chan)
#define MC_FLAGS(chan)        MC_U32(lbl_80277190, chan)
#define MC_FILENO(chan)       MC_S32(lbl_80277170, chan)
#define MC_W(p, o)            (((gu32*)((u8*)(p) + (o)))->v)
#define MC_RETRY              0x7FFFFFFF

/* las callbacks como void* (puntero del host de la función, GFNCALL): el CARD del port las tipa CARDCallback */
s32 CARDGetResultCode(s32 chan);
s32 CARDFreeBlocks(s32 chan, s32* byteNotUsed, s32* filesNotUsed);
s32 CARDGetWorkArea(s32 chan, u16* encode);
s32 CARDGetSize(s32 chan, u16* size);
s32 CARDGetSectorSize(s32 chan, u32* size);
s32 CARDCheckAsync(s32 chan, void* callback);
s32 CARDCreateAsync(s32 chan, const char* fileName, u32 size, void* fileInfo, void* callback);
s32 CARDDeleteAsync(s32 chan, const char* fileName, void* callback);
s32 CARDFormatAsync(s32 chan, void* callback);
s32 CARDMountAsync(s32 chan, void* workArea, void* detachCallback, void* attachCallback);
s32 CARDUnmount(s32 chan);
s32 CARDOpen(s32 chan, const char* fileName, void* fileInfo);
s32 CARDClose(void* fileInfo);
s32 CARDGetXferredBytes(s32 chan);
s32 CARDReadAsync(void* fileInfo, void* buf, s32 length, s32 offset, void* callback);
s32 CARDWriteAsync(void* fileInfo, void* buf, s32 length, s32 offset, void* callback);
s32 CARDGetStatus(s32 chan, s32 fileNo, void* stat);
s32 CARDSetStatusAsync(s32 chan, s32 fileNo, void* stat, void* callback);

s32 memory_card_free_blocks(s32 chan, s32* bytes, s32* files);
s32 fn_8008D67C(s32 chan, void* hdr);
s32 fn_8008D6B0(void* hdr, char* src);
s32 fn_8008D70C(void* hdr, void* buf, s32 size, u32 speed);
void fn_8008D7B4(void* stat, void* hdr);
void fn_8008D950(void* hdr, void* buf);
s32 memory_card_set_status(s32 chan);
s32 memory_card_get_status(s32 chan);
s32 memory_card_get_xferred_bytes(s32 chan, s32 update);
s32 memory_card_write(s32 chan, void* buf, s32 len, s32 ofs, u32 flags);
s32 memory_card_read(s32 chan, void* buf, s32 len, s32 ofs, u32 flags);
s32 memory_card_delete(s32 chan, char* name);
s32 memory_card_close(s32 chan);
s32 memory_card_create(s32 chan, char* name, u32 size);
s32 memory_card_open(s32 chan, char* name);
s32 memory_card_check(s32 chan);
s32 memory_card_format(s32 chan);
s32 memory_card_unmount(s32 chan);
u16 memory_card_get_work_area(s32 chan);
u32 memory_card_get_sector_size(s32 chan, s32 which);
s32 memory_card_mount(s32 chan);

/* bloques libres (CARDFreeBlocks hasta que no esté ocupada); BROKEN marca la tarjeta (0x10) */
s32 memory_card_free_blocks(s32 chan, s32* bytes, s32* files) {
    s32 n = MC_RETRY;
    s32 r;

    do {
        r = CARDFreeBlocks(chan, bytes, files);
        n--;
        if (r == 0) {
            MC_ST(chan) = 0;
            n = 0;
        } else if (r == -1) {
            MC_ST(chan) = 5;
        } else {
            if (r == -6) MC_FLAGS(chan) |= 0x10;
            MC_ST(chan) = 4;
            n = 0;
        }
    } while (n != 0);
    return r;
}

/* iconos y banner del CARDStat del canal desde la cabecera hdr; devuelve 0 */
s32 fn_8008D67C(s32 chan, void* hdr) {
    fn_8008D7B4(DP(void, MC_AT(lbl_8022C1E8, chan, 0x6C)), hdr);
    return 0;
}

/* comentario de la cabecera (hdr+0x20) = src si cabe en 32 caracteres; si no, 1 */
s32 fn_8008D6B0(void* hdr, char* src) {
    if (strlen(src) > 0x20) return 1;
    strcpy((char*)hdr + 0x20, src);
    return 0;
}

/* tamaño que ocupan la cabecera, el banner y los iconos de hdr (0x1C0 + banner 0xE00 con paleta o 0x1800 sin ella + n iconos de 0x400
 * con paleta común de 0x200, o de 0x800 sin ella): si no cabe en size, lo que falta; si cabe, guarda la velocidad (speed ≠ 0; con 0 hace
 * falta que hdr ya la tenga, si no 1) y copia todo a buf (fn_8008D950); 0 */
s32 fn_8008D70C(void* hdr, void* buf, s32 size, u32 speed) {
    u32 t = 0x1C0;

    if (MC_W(hdr, 0x148) != 0) {
        if (MC_W(hdr, 0x14C) != 0) t = 0xFC0;
        else t = 0x19C0;
    }
    if (MC_W(hdr, 0x170) != 0) {
        t = (MC_W(hdr, 0x140) << 10) + t + 0x200;
    } else {
        t = t + (MC_W(hdr, 0x140) << 11);
    }
    if ((s32)t > size) return (s32)(t - (u32)size);
    if (speed == 0) {
        if (MC_W(hdr, 0x144) == 0) return 1;
    } else {
        MC_W(hdr, 0x144) = speed;
    }
    fn_8008D950(hdr, buf);
    return 0;
}

/* CARDStat desde la cabecera: comentario en +0 (commentAddr 0) e iconos tras los 0x1C0 B; formato del banner (+0x2E bits 0-1: 1 con
 * paleta, 2 sin ella, 0 sin banner; bit 2: animación «ping-pong» si hdr+0x144 tiene el 0x10000), formato de cada icono (+0x34: 1 con
 * paleta común, 2 sin ella) y su velocidad (+0x36: la de hdr+0x144, 0 y 1 → 1, 2 → 2, 3 → 3); los iconos que faltan hasta 8, velocidad 0.
 * Desplazamientos de 32 o más dan 0, como slw/srw (PPC_SLW/PPC_SRW). */
void fn_8008D7B4(void* stat, void* hdr) {
    u8* s = (u8*)stat;
    s32 i;
    u32 sh;

    MC_W(s, 0x38) = 0;
    MC_W(s, 0x30) = 0x1C0;
    if (MC_W(hdr, 0x148) != 0) {
        if (MC_W(hdr, 0x14C) != 0) s[0x2E] = (u8)((s[0x2E] & ~3) | 1);
        else s[0x2E] = (u8)((s[0x2E] & ~3) | 2);
    } else {
        s[0x2E] = (u8)(s[0x2E] & 0xFC);
    }
    if (MC_W(hdr, 0x144) & 0x10000) s[0x2E] = (u8)((s[0x2E] & ~4) | 4);
    else s[0x2E] = (u8)(s[0x2E] & ~4);
    sh = 0;
    for (i = 0; i < (s32)MC_W(hdr, 0x140); i++) {
        gu16* fmt = (gu16*)(s + 0x34);
        gu16* spd = (gu16*)(s + 0x36);
        u32 k;

        if (MC_W(hdr, 0x170) != 0) fmt->v = (u16)((fmt->v & ~PPC_SLW(3, sh)) | PPC_SLW(1, sh));
        else fmt->v = (u16)((fmt->v & ~PPC_SLW(3, sh)) | PPC_SLW(2, sh));
        k = PPC_SRW(MC_W(hdr, 0x144), sh) & 3;
        if (k == 3) spd->v = (u16)((spd->v & ~PPC_SLW(3, sh)) | PPC_SLW(3, sh));
        else if (k == 2) spd->v = (u16)((spd->v & ~PPC_SLW(3, sh)) | PPC_SLW(2, sh));
        else spd->v = (u16)((spd->v & ~PPC_SLW(3, sh)) | PPC_SLW(1, sh));
        sh += 2;
    }
    if (i == 8) return;
    ((gu16*)(s + 0x36))->v = (u16)(((gu16*)(s + 0x36))->v & ~PPC_SLW(3, (u32)i << 1));
}

/* copia la cabecera a buf: 0x140 B, y desde +0x1C0 el banner (0xC00 + paleta 0x200, o 0x1800) y los iconos (0x400 cada uno + la paleta
 * común de 0x200, o 0x800 cada uno) */
void fn_8008D950(void* hdr, void* buf) {
    u8* p;
    s32 i;

    memcpy(buf, hdr, 0x140);
    p = (u8*)buf + 0x1C0;
    if (MC_W(hdr, 0x148) != 0) {
        if (MC_W(hdr, 0x14C) != 0) {
            memcpy(p, DP(void, MC_W(hdr, 0x148)), 0xC00);
            memcpy(p + 0xC00, DP(void, MC_W(hdr, 0x14C)), 0x200);
            p += 0xE00;
        } else {
            memcpy(p, DP(void, MC_W(hdr, 0x148)), 0x1800);
            p += 0x1800;
        }
    }
    if (MC_W(hdr, 0x170) != 0) {
        for (i = 0; i < (s32)MC_W(hdr, 0x140); i++) {
            memcpy(p, DP(void, DP(gu32, GADDR(hdr) + 0x150 + (u32)i * 4)->v), 0x400);
            p += 0x400;
        }
        memcpy(p, DP(void, MC_W(hdr, 0x170)), 0x200);
    } else {
        for (i = 0; i < (s32)MC_W(hdr, 0x140); i++) {
            memcpy(p, DP(void, DP(gu32, GADDR(hdr) + 0x150 + (u32)i * 4)->v), 0x800);
            p += 0x800;
        }
    }
}

/* CARDSetStatusAsync del CARDStat del canal (fichero abierto lbl_80277170) y espera */
s32 memory_card_set_status(s32 chan) {
    void* stat = DP(void, MC_AT(lbl_8022C1E8, chan, 0x6C));
    s32 first = 1;
    s32 n = MC_RETRY;
    s32 r;

    do {
        if (first != 0) r = CARDSetStatusAsync(chan, MC_FILENO(chan), stat, NULL);
        else r = CARDGetResultCode(chan);
        n--;
        if (r == 0) {
            if (first != 0) {
                first = 0;
                n = MC_RETRY;
            } else {
                n = 0;
            }
            MC_ST(chan) = 0;
        } else if (r == -1) {
            MC_ST(chan) = 5;
        } else {
            MC_ST(chan) = 4;
            n = 0;
        }
    } while (n != 0);
    return r;
}

/* CARDGetStatus del fichero abierto en el CARDStat del canal (sin fichero abierto, estado 0x18 y 0) */
s32 memory_card_get_status(s32 chan) {
    void* stat;
    s32 n = MC_RETRY;
    s32 r;

    if ((MC_FLAGS(chan) & 4) == 0 || MC_FILENO(chan) == -1) {
        MC_ST(chan) = 0x18;
        return 0;
    }
    stat = DP(void, MC_AT(lbl_8022C1E8, chan, 0x6C));
    do {
        r = CARDGetStatus(chan, MC_FILENO(chan), stat);
        n--;
        if (r == 0) {
            n = 0;
            MC_ST(chan) = 0;
        } else if (r == -1) {
            MC_ST(chan) = 5;
        } else {
            n = 0;
            MC_ST(chan) = 4;
        }
    } while (n != 0);
    return r;
}

/* bytes transferidos desde la última vez que se apuntaron (con update ≠ 0 se apuntan los de ahora) */
s32 memory_card_get_xferred_bytes(s32 chan, s32 update) {
    s32 x = CARDGetXferredBytes(chan);
    s32 d = (s32)((u32)x - MC_U32(lbl_80277168, chan));

    if (update != 0) MC_S32(lbl_80277168, chan) = x;
    return d;
}

/* E/S del fichero abierto: len y ofs en sectores (lbl_80277184). flags: bit 0 = solo esperar a la orden en curso; bit 1 = esperar a que
 * acabe (sin él, sale con la orden arrancada o con BUSY). buf sin alinear a 32: estado 0x17 y 0. IOERROR marca la tarjeta (0x10) */
#define MC_RW(NAME, CALL)                                                                                                                 \
    s32 NAME(s32 chan, void* buf, s32 len, s32 ofs, u32 flags) {                                                                          \
        s32 first = 1;                                                                                                                    \
        s32 n = MC_RETRY;                                                                                                                 \
        s32 poll, wait, bytes, off, r;                                                                                                    \
        void* fi;                                                                                                                         \
                                                                                                                                          \
        if ((uintptr_t)buf & 0x1F) {                                                                                                        \
            MC_ST(chan) = 0x17;                                                                                                           \
            return 0;                                                                                                                     \
        }                                                                                                                                 \
        poll = (s32)(flags & 1);                                                                                                          \
        wait = (s32)(flags & 2);                                                                                                          \
        bytes = (s32)((u32)len * MC_U32(lbl_80277184, chan));                                                                             \
        off = (s32)((u32)ofs * MC_U32(lbl_80277184, chan));                                                                               \
        fi = DP(void, MC_AT(lbl_8022C1C0, chan, 0x14));                                                                                   \
        do {                                                                                                                              \
            if (poll != 0 || first == 0) r = CARDGetResultCode(chan);                                                                     \
            else r = CALL(fi, buf, bytes, off, NULL);                                                                                     \
            n--;                                                                                                                          \
            if (r == 0) {                                                                                                                 \
                if (first != 0 && poll == 0 && wait != 0) {                                                                               \
                    first = 0;                                                                                                            \
                    n = MC_RETRY;                                                                                                         \
                } else {                                                                                                                  \
                    n = 0;                                                                                                                \
                }                                                                                                                         \
                MC_ST(chan) = 0;                                                                                                          \
            } else if (r == -1) {                                                                                                         \
                MC_ST(chan) = 5;                                                                                                          \
                if (wait == 0) n = 0;                                                                                                     \
            } else {                                                                                                                      \
                if (r == -5) MC_FLAGS(chan) |= 0x10;                                                                                      \
                MC_ST(chan) = 4;                                                                                                          \
                n = 0;                                                                                                                    \
            }                                                                                                                             \
        } while (n != 0);                                                                                                                 \
        return r;                                                                                                                         \
    }
MC_RW(memory_card_write, CARDWriteAsync)
MC_RW(memory_card_read, CARDReadAsync)
#undef MC_RW

/* CARDDeleteAsync del fichero name y espera */
s32 memory_card_delete(s32 chan, char* name) {
    s32 first = 1;
    s32 n = MC_RETRY;
    s32 r;

    do {
        if (first != 0) r = CARDDeleteAsync(chan, name, NULL);
        else r = CARDGetResultCode(chan);
        n--;
        if (r == 0) {
            if (first != 0) {
                first = 0;
                n = MC_RETRY;
            } else {
                n = 0;
            }
            MC_ST(chan) = 0;
        } else if (r == -1) {
            MC_ST(chan) = 5;
        } else {
            MC_ST(chan) = 4;
            n = 0;
        }
    } while (n != 0);
    return r;
}

/* CARDClose del fichero abierto (sin él, estado 0x16 y 0); con READY, fileNo -1 y sin la bandera 0x4 */
s32 memory_card_close(s32 chan) {
    void* fi;
    s32 n = MC_RETRY;
    s32 r;

    if ((MC_FLAGS(chan) & 4) == 0) {
        MC_ST(chan) = 0x16;
        return 0;
    }
    fi = DP(void, MC_AT(lbl_8022C1C0, chan, 0x14));
    do {
        r = CARDClose(fi);
        n--;
        if (r == 0) {
            u32 f = MC_FLAGS(chan);

            MC_FILENO(chan) = -1;
            n = 0;
            MC_FLAGS(chan) = f & ~4u;
            MC_ST(chan) = 0;
        } else if (r == -1) {
            MC_ST(chan) = 5;
        } else {
            MC_ST(chan) = 4;
            n = 0;
        }
    } while (n != 0);
    return r;
}

/* CARDCreateAsync de name con size sectores; al acabar, el fichero queda abierto (fileNo del CARDFileInfo, bandera 0x4).
 * IOERROR marca la tarjeta (0x10) */
s32 memory_card_create(s32 chan, char* name, u32 size) {
    void* fi = DP(void, MC_AT(lbl_8022C1C0, chan, 0x14));
    s32 first = 1;
    s32 n = MC_RETRY;
    s32 r;

    do {
        if (first != 0) r = CARDCreateAsync(chan, name, size * MC_U32(lbl_80277184, chan), fi, NULL);
        else r = CARDGetResultCode(chan);
        n--;
        if (r == 0) {
            if (first != 0) {
                first = 0;
                n = MC_RETRY;
            } else {
                u32 f = MC_FLAGS(chan);

                n = 0;
                MC_FILENO(chan) = ((gs32*)fi)[1].v;
                MC_FLAGS(chan) = f | 4;
            }
            MC_ST(chan) = 0;
        } else if (r == -1) {
            MC_ST(chan) = 5;
        } else {
            if (r == -5) MC_FLAGS(chan) |= 0x10;
            MC_ST(chan) = 4;
            n = 0;
        }
    } while (n != 0);
    return r;
}

/* CARDOpen de name (síncrona); NOFILE = estado 0x13; con READY, el fichero queda abierto. BROKEN marca la tarjeta (0x10) */
s32 memory_card_open(s32 chan, char* name) {
    void* fi = DP(void, MC_AT(lbl_8022C1C0, chan, 0x14));
    s32 n = MC_RETRY;
    s32 r;

    do {
        r = CARDOpen(chan, name, fi);
        n--;
        if (r == -4) {
            MC_ST(chan) = 0x13;
            n = 0;
        } else if (r == 0) {
            u32 f = MC_FLAGS(chan);
            s32 no = ((gs32*)fi)[1].v;

            n = 0;
            MC_ST(chan) = 0;
            MC_FILENO(chan) = no;
            MC_FLAGS(chan) = f | 4;
        } else if (r == -1) {
            MC_ST(chan) = 5;
        } else {
            if (r == -6) MC_FLAGS(chan) |= 0x10;
            MC_ST(chan) = 4;
            n = 0;
        }
    } while (n != 0);
    return r;
}

/* CARDCheckAsync y espera; BROKEN marca la tarjeta (0x10) */
s32 memory_card_check(s32 chan) {
    s32 first = 1;
    s32 n = MC_RETRY;
    s32 r;

    do {
        if (first != 0) r = CARDCheckAsync(chan, NULL);
        else r = CARDGetResultCode(chan);
        n--;
        if (r == 0) {
            if (first != 0) {
                first = 0;
                n = MC_RETRY;
            } else {
                n = 0;
            }
            MC_ST(chan) = 0;
        } else if (r == -1) {
            MC_ST(chan) = 5;
        } else {
            if (r == -6) MC_FLAGS(chan) |= 0x10;
            MC_ST(chan) = 4;
            n = 0;
        }
    } while (n != 0);
    return r;
}

/* CARDFormatAsync y espera; al acabar, relee el tamaño de la tarjeta (si falla, estado 0x10) y el del sector (si falla, 0x11 con
 * estado 7, 0x12 con otro); si todo va bien, estado 0 y sin la marca de error (0x10). IOERROR la pone */
s32 memory_card_format(s32 chan) {
    s32 first = 1;
    s32 n = MC_RETRY;
    s32 r;

    do {
        if (first != 0) r = CARDFormatAsync(chan, NULL);
        else r = CARDGetResultCode(chan);
        n--;
        if (r == 0) {
            if (first != 0) {
                first = 0;
                n = MC_RETRY;
            } else {
                n = 0;
                memory_card_get_sector_size(chan, 1);
                if (MC_ST(chan) != 0) {
                    MC_ST(chan) = 0x10;
                    continue;
                }
                memory_card_get_sector_size(chan, 0);
                if (MC_ST(chan) != 0) {
                    if (MC_ST(chan) == 7) MC_ST(chan) = 0x11;
                    else MC_ST(chan) = 0x12;
                    continue;
                }
            }
            {
                u32 f = MC_FLAGS(chan);

                MC_ST(chan) = 0;
                MC_FLAGS(chan) = f & ~0x10u;
            }
        } else if (r == -1) {
            MC_ST(chan) = 5;
        } else {
            if (r == -5) MC_FLAGS(chan) |= 0x10;
            MC_ST(chan) = 4;
            n = 0;
        }
    } while (n != 0);
    return r;
}

/* cierra el fichero abierto y CARDUnmount; READY o NOCARD = desmontada (sin la bandera 0x2) */
s32 memory_card_unmount(s32 chan) {
    s32 n = MC_RETRY;
    s32 r;

    if (MC_FLAGS(chan) & 4) memory_card_close(chan);
    do {
        r = CARDUnmount(chan);
        n--;
        if (r == 0 || r == -3) {
            u32 f = MC_FLAGS(chan);

            MC_ST(chan) = 0;
            n = 0;
            MC_FLAGS(chan) = f & ~2u;
        } else if (r == -1) {
            MC_ST(chan) = 5;
        } else {
            MC_ST(chan) = 4;
            n = 0;
        }
    } while (n != 0);
    return r;
}

/* codificación de la tarjeta (CARDGetWorkArea del DOL = CARDGetEncoding del SDK) en lbl_80277178; si falla, estado 9 y 0xFFFF */
u16 memory_card_get_work_area(s32 chan) {
    u32 p = MC_AT(lbl_80277178, chan, 2);
    s32 n = MC_RETRY;
    s32 r;

    do {
        r = CARDGetWorkArea(chan, DP(u16, p));
        n--;
        if (r == 0) {
            MC_ST(chan) = 0;
            n = 0;
        } else if (r == -1) {
            MC_ST(chan) = 5;
        } else {
            MC_ST(chan) = 9;
            n = 0;
            DP(gu16, p)->v = 0xFFFF;
        }
    } while (n != 0);
    return DP(gu16, p)->v;
}

/* which ≠ 0: tamaño de la tarjeta (CARDGetSize, u16 en lbl_8027718C; si falla, estado 6); which = 0: tamaño del sector
 * (CARDGetSectorSize en lbl_80277184; distinto de 0x2000, estado 8; si falla, 7). Devuelve el valor guardado */
u32 memory_card_get_sector_size(s32 chan, s32 which) {
    s32 n = MC_RETRY;
    s32 r;

    if (which != 0) {
        u32 p = MC_AT(lbl_8027718C, chan, 2);

        do {
            r = CARDGetSize(chan, DP(u16, p));
            n--;
            if (r == 0) {
                MC_ST(chan) = 0;
                n = 0;
            } else if (r == -1) {
                MC_ST(chan) = 5;
            } else {
                MC_ST(chan) = 6;
                n = 0;
            }
        } while (n != 0);
        return DP(gu16, p)->v;
    } else {
        u32 p = MC_AT(lbl_80277184, chan, 4);

        do {
            r = CARDGetSectorSize(chan, DP(u32, p));
            n--;
            if (r == 0) {
                n = 0;
                if (DP(gu32, p)->v != 0x2000) MC_ST(chan) = 8;
                else MC_ST(chan) = 0;
            } else if (r == -1) {
                MC_ST(chan) = 5;
            } else {
                MC_ST(chan) = 7;
                n = 0;
            }
        } while (n != 0);
        return DP(gu32, p)->v;
    }
}

/* CARDMountAsync con el área de trabajo del canal (sin ella, estado 0xA y 0) y espera. Montada: bandera 0x2, codificación, tamaño
 * de la tarjeta (si falla, estado 0xB) y del sector (0xC con estado 7, 0xD con otro) y CARDCheckAsync; estado 0. BROKEN: la primera
 * vez, CARDCheckAsync y vuelta a montar (f |= 0x11); la segunda, estado 4 y banderas 0x12. ENCODING: montada, tamaño del sector y
 * estado 4 (0xE con estado 7, 0xF con otro). IOERROR (0x10) y los demás errores: estado 4, sin la bandera 0x2 */
s32 memory_card_mount(s32 chan) {
    s32 n = MC_RETRY;
    u32 f = 1;
    s32 r;

    if (MC_U32(lbl_8027717C, chan) == 0) {
        MC_ST(chan) = 0xA;
        MC_FLAGS(chan) &= ~2u;
        return 0;
    }
    do {
        u32 start = f & 1;

        if (start != 0) {
            r = CARDMountAsync(chan, DP(void, MC_U32(lbl_8027717C, chan)), GFNCALL(void*, MC_U32(lbl_8027696C, chan)), NULL);
        } else {
            r = CARDGetResultCode(chan);
        }
        n--;
        if (r == 0) {
            if (start != 0) {
                f &= ~1u;
                n = MC_RETRY;
                MC_ST(chan) = 0;
            } else {
                MC_FLAGS(chan) |= 2;
                n = 0;
                memory_card_get_work_area(chan);
                memory_card_get_sector_size(chan, 1);
                if (MC_ST(chan) != 0) {
                    MC_ST(chan) = 0xB;
                    continue;
                }
                memory_card_get_sector_size(chan, 0);
                if (MC_ST(chan) != 0) {
                    if (MC_ST(chan) == 7) MC_ST(chan) = 0xC;
                    else MC_ST(chan) = 0xD;
                    continue;
                }
                memory_card_check(chan);
                MC_ST(chan) = 0;
            }
        } else if (r == -6) {
            if (f & 0x10) {
                MC_ST(chan) = 4;
                n = 0;
                MC_FLAGS(chan) |= 0x12;
            } else {
                memory_card_check(chan);
                f |= 0x11;
                n = MC_RETRY;
            }
        } else if (r == -13) {
            MC_FLAGS(chan) |= 2;
            n = 0;
            memory_card_get_sector_size(chan, 0);
            if (MC_ST(chan) != 0) {
                if (MC_ST(chan) == 7) MC_ST(chan) = 0xE;
                else MC_ST(chan) = 0xF;
            } else {
                MC_ST(chan) = 4;
            }
        } else if (r == -1) {
            MC_ST(chan) = 5;
        } else {
            if (r == -5) MC_FLAGS(chan) |= 0x10;
            MC_ST(chan) = 4;
            n = 0;
            MC_FLAGS(chan) &= ~2u;
        }
    } while (n != 0);
    return r;
}

#undef MC_AT
#undef MC_S32
#undef MC_U32
#undef MC_ST
#undef MC_FLAGS
#undef MC_FILENO
#undef MC_W
#undef MC_RETRY
#endif
