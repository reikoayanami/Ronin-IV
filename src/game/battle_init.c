/* RKO (30/09/26 14:32) — T5.43: trozo sin nombre (0x80031120-0x80033CD0, G4NJDA; entre chr_obj2.c y battle.c): fn_80031120, la preparación de una partida: precarga los .fpk del escenario, los personajes y trajes de los dos equipos y los comunes (FDB o FTSK según el modo; 22 argumentos: la llaman el modo demo y el subopcode 0x01 del grupo 0x40 de la VM). En el DOL, su asm original; en el port, C. */
/* RKO (30/09/26 16:08) — T5.44: el trozo empieza ahora en 0x80030E48 e incluye fn_80030E48, la precarga en FTSK de los ficheros de UN personaje (subopcode 0x24 del grupo 0x40 de la VM). */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void SLIB_FdbCacheFile__FPcUiUlUl();
void SLIB_FtskCacheFile__FPcUiUi();
void fn_80010338();
void fn_80010970();
void fpk_sprintf_concat();
extern u8 lbl_801FE458[];
extern u8 lbl_802261D8[];
void fn_80030E48();
void fn_80031120();

asm void fn_80030E48() {
    nofralloc
    stwu r1, -0x130(r1)
    mflr r0
    cmpwi r6, 0x3
    lis r8, lbl_802261D8@ha
    stw r0, 0x134(r1)
    stmw r25, 0x114(r1)
    mr r25, r3
    mr r26, r4
    mr r27, r5
    mr r28, r7
    addi r31, r8, lbl_802261D8@l
    beq lbl_80030EC8
    bge lbl_80030E94
    cmpwi r6, 0x1
    beq lbl_80030EB0
    bge lbl_80030EBC
    cmpwi r6, 0x0
    bge lbl_80030EA4
    b lbl_80030EEC
lbl_80030E94:
    cmpwi r6, 0x5
    beq lbl_80030EE0
    bge lbl_80030EEC
    b lbl_80030ED4
lbl_80030EA4:
    lis r30, 0x2
    lis r29, 0x20
    b lbl_80030EF4
lbl_80030EB0:
    lis r30, 0x4
    lis r29, 0x40
    b lbl_80030EF4
lbl_80030EBC:
    lis r30, 0x8
    lis r29, 0x80
    b lbl_80030EF4
lbl_80030EC8:
    lis r30, 0x10
    lis r29, 0x100
    b lbl_80030EF4
lbl_80030ED4:
    lis r30, 0x2000
    lis r29, 0x800
    b lbl_80030EF4
lbl_80030EE0:
    lis r30, 0x4000
    lis r29, 0x1000
    b lbl_80030EF4
lbl_80030EEC:
    lis r30, 0x1
    lis r29, 0x1
lbl_80030EF4:
    cmpwi r25, 0x0
    ble lbl_80030F08
    or r3, r30, r29
    li r4, 0x0
    bl fn_80010970
lbl_80030F08:
    li r3, 0x0
    bl fn_80010338
    cmpwi r28, 0x3
    beq lbl_800310DC
    bge lbl_80030F28
    cmpwi r28, 0x1
    bge lbl_80030F30
    b lbl_8003110C
lbl_80030F28:
    cmpwi r28, 0x6
    bge lbl_8003110C
lbl_80030F30:
    cmpwi r25, 0x0
    ble lbl_8003110C
    addi r3, r1, 0x8
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    mr r5, r25
    addi r3, r1, 0x8
    li r4, 0x1
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    mr r4, r30
    addi r3, r1, 0x8
    bl SLIB_FtskCacheFile__FPcUiUi
    mr r5, r25
    mr r6, r26
    addi r3, r1, 0x8
    li r4, 0x1
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    mr r4, r29
    addi r3, r1, 0x8
    bl SLIB_FtskCacheFile__FPcUiUi
    lwz r0, 0x2300(r31)
    cmpwi r0, 0x2
    beq lbl_80031000
    bge lbl_80030FC0
    cmpwi r0, 0x1
    bge lbl_80030FCC
    b lbl_80031064
lbl_80030FC0:
    cmpwi r0, 0x4
    bge lbl_80031064
    b lbl_80031034
lbl_80030FCC:
    cmpwi r28, 0x2
    bne lbl_80031064
    mr r5, r25
    addi r3, r1, 0x8
    li r4, 0x1
    li r6, 0x28
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    mr r4, r30
    addi r3, r1, 0x8
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80031064
lbl_80031000:
    cmpwi r28, 0x2
    bne lbl_80031064
    mr r5, r25
    addi r3, r1, 0x8
    li r4, 0x1
    li r6, 0x29
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    mr r4, r30
    addi r3, r1, 0x8
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80031064
lbl_80031034:
    cmpwi r28, 0x2
    bne lbl_80031064
    mr r5, r25
    addi r3, r1, 0x8
    li r4, 0x1
    li r6, 0x2b
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    mr r4, r30
    addi r3, r1, 0x8
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80031064:
    cmpwi r28, 0x2
    bne lbl_8003110C
    rlwinm. r0, r27, 0, 8, 8
    bne lbl_8003110C
    rlwinm. r0, r27, 0, 7, 7
    bne lbl_8003110C
    cmpwi r25, 0xf
    beq lbl_80031088
    b lbl_8003110C
lbl_80031088:
    mr r6, r26
    addi r3, r1, 0x8
    li r4, 0x1
    li r5, 0xe
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    mr r4, r29
    addi r3, r1, 0x8
    bl SLIB_FtskCacheFile__FPcUiUi
    mr r5, r25
    addi r3, r1, 0x8
    li r4, 0x1
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    mr r4, r30
    addi r3, r1, 0x8
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_8003110C
lbl_800310DC:
    cmpwi r25, 0x0
    ble lbl_8003110C
    mr r5, r25
    addi r3, r1, 0x8
    li r4, 0x1
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    mr r4, r30
    addi r3, r1, 0x8
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_8003110C:
    lmw r25, 0x114(r1)
    lwz r0, 0x134(r1)
    mtlr r0
    addi r1, r1, 0x130
    blr
}

asm void fn_80031120() {
    nofralloc
    stwu r1, -0x160(r1)
    mflr r0
    lis r11, lbl_801FE458@ha
    stw r0, 0x164(r1)
    lwz r0, 0x16c(r1)
    stmw r14, 0x118(r1)
    mr. r15, r3
    lis r3, lbl_802261D8@ha
    lwz r0, 0x178(r1)
    lwz r0, 0x184(r1)
    mr r16, r4
    lwz r21, 0x168(r1)
    mr r17, r5
    lwz r22, 0x170(r1)
    mr r18, r7
    stw r6, 0x8(r1)
    mr r19, r8
    lwz r23, 0x174(r1)
    mr r20, r10
    lwz r24, 0x17c(r1)
    addi r30, r11, lbl_801FE458@l
    stw r9, 0xc(r1)
    addi r31, r3, lbl_802261D8@l
    lwz r25, 0x180(r1)
    lwz r26, 0x188(r1)
    lwz r14, 0x18c(r1)
    lwz r0, 0x190(r1)
    lwz r27, 0x194(r1)
    lwz r28, 0x198(r1)
    lwz r29, 0x19c(r1)
    ble lbl_800311BC
    lwz r0, 0x226c(r31)
    cmpw r0, r15
    beq lbl_800311BC
    lis r3, 0x1
    stw r15, 0x226c(r31)
    addi r3, r3, -0x8000
    li r4, 0x0
    bl fn_80010970
lbl_800311BC:
    lis r3, 0x79fe
    li r4, 0x0
    bl fn_80010970
    cmpwi r27, 0x0
    ble lbl_800311FC
    lwz r0, 0x2304(r31)
    cmpw r0, r27
    bne lbl_800311EC
    cmpwi r27, 0x4
    beq lbl_800311EC
    cmpwi r27, 0x5
    bne lbl_800311FC
lbl_800311EC:
    stw r27, 0x2304(r31)
    lis r3, 0x1
    li r4, 0x0
    bl fn_80010970
lbl_800311FC:
    stw r28, 0x2300(r31)
    li r3, 0x0
    bl fn_80010338
    cmpwi r29, 0x2
    beq lbl_800334B4
    bge lbl_80031224
    cmpwi r29, 0x0
    beq lbl_80031238
    bge lbl_80031E4C
    b lbl_80033CBC
lbl_80031224:
    cmpwi r29, 0x6
    bge lbl_80033CBC
    cmpwi r29, 0x4
    bge lbl_80031E4C
    b lbl_80033BFC
lbl_80031238:
    cmpwi r15, 0x0
    ble lbl_80031294
    addi r3, r1, 0x10
    li r4, 0x4
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1000
    bl SLIB_FdbCacheFile__FPcUiUlUl
    mr r5, r15
    addi r3, r1, 0x10
    li r4, 0x2
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    lis r4, 0x1
    addi r3, r1, 0x10
    addi r4, r4, -0x8000
    bl SLIB_FdbCacheFile__FPcUiUlUl
lbl_80031294:
    cmpwi r16, 0x0
    ble lbl_80031578
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1000
    bl SLIB_FdbCacheFile__FPcUiUlUl
    mr r5, r16
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x2
    bl SLIB_FdbCacheFile__FPcUiUlUl
    mr r5, r16
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x2
    bl SLIB_FdbCacheFile__FPcUiUlUl
    mr r5, r16
    mr r6, r17
    addi r3, r1, 0x10
    li r4, 0x1
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x20
    bl SLIB_FdbCacheFile__FPcUiUlUl
    cmpwi r28, 0x2
    beq lbl_80031380
    bge lbl_800313A8
    cmpwi r28, 0x1
    bge lbl_80031354
    b lbl_800313A8
lbl_80031354:
    mr r5, r16
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x28
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x2
    bl SLIB_FdbCacheFile__FPcUiUlUl
    b lbl_800313A8
lbl_80031380:
    mr r5, r16
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x29
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x2
    bl SLIB_FdbCacheFile__FPcUiUlUl
lbl_800313A8:
    lwz r0, 0x8(r1)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_8003151C
    cmpwi r16, 0xf
    beq lbl_80031578
    bge lbl_800313CC
    cmpwi r16, 0xe
    bge lbl_80031478
    b lbl_80031578
lbl_800313CC:
    cmpwi r16, 0x11
    bge lbl_80031578
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1000
    bl SLIB_FdbCacheFile__FPcUiUlUl
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x2
    bl SLIB_FdbCacheFile__FPcUiUlUl
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x2
    bl SLIB_FdbCacheFile__FPcUiUlUl
    mr r6, r17
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x20
    bl SLIB_FdbCacheFile__FPcUiUlUl
    b lbl_80031578
lbl_80031478:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1000
    bl SLIB_FdbCacheFile__FPcUiUlUl
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x2
    bl SLIB_FdbCacheFile__FPcUiUlUl
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x2
    bl SLIB_FdbCacheFile__FPcUiUlUl
    mr r6, r17
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x20
    bl SLIB_FdbCacheFile__FPcUiUlUl
    b lbl_80031578
lbl_8003151C:
    cmpwi r16, 0xf
    beq lbl_80031528
    b lbl_80031578
lbl_80031528:
    mr r6, r17
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xe
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x20
    bl SLIB_FdbCacheFile__FPcUiUlUl
    mr r5, r16
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x2
    bl SLIB_FdbCacheFile__FPcUiUlUl
lbl_80031578:
    cmpwi r18, 0x0
    ble lbl_8003185C
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1000
    bl SLIB_FdbCacheFile__FPcUiUlUl
    mr r5, r18
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x4
    bl SLIB_FdbCacheFile__FPcUiUlUl
    mr r5, r18
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x4
    bl SLIB_FdbCacheFile__FPcUiUlUl
    mr r5, r18
    mr r6, r19
    addi r3, r1, 0x10
    li r4, 0x1
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x40
    bl SLIB_FdbCacheFile__FPcUiUlUl
    cmpwi r28, 0x2
    beq lbl_80031664
    bge lbl_8003168C
    cmpwi r28, 0x1
    bge lbl_80031638
    b lbl_8003168C
lbl_80031638:
    mr r5, r18
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x28
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x4
    bl SLIB_FdbCacheFile__FPcUiUlUl
    b lbl_8003168C
lbl_80031664:
    mr r5, r18
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x29
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x4
    bl SLIB_FdbCacheFile__FPcUiUlUl
lbl_8003168C:
    lwz r0, 0xc(r1)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_80031800
    cmpwi r18, 0xf
    beq lbl_8003185C
    bge lbl_800316B0
    cmpwi r18, 0xe
    bge lbl_8003175C
    b lbl_8003185C
lbl_800316B0:
    cmpwi r18, 0x11
    bge lbl_8003185C
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1000
    bl SLIB_FdbCacheFile__FPcUiUlUl
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x4
    bl SLIB_FdbCacheFile__FPcUiUlUl
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x4
    bl SLIB_FdbCacheFile__FPcUiUlUl
    mr r6, r19
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x40
    bl SLIB_FdbCacheFile__FPcUiUlUl
    b lbl_8003185C
lbl_8003175C:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1000
    bl SLIB_FdbCacheFile__FPcUiUlUl
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x4
    bl SLIB_FdbCacheFile__FPcUiUlUl
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x4
    bl SLIB_FdbCacheFile__FPcUiUlUl
    mr r6, r19
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x40
    bl SLIB_FdbCacheFile__FPcUiUlUl
    b lbl_8003185C
lbl_80031800:
    cmpwi r18, 0xf
    beq lbl_8003180C
    b lbl_8003185C
lbl_8003180C:
    mr r6, r19
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xe
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x40
    bl SLIB_FdbCacheFile__FPcUiUlUl
    mr r5, r18
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x4
    bl SLIB_FdbCacheFile__FPcUiUlUl
lbl_8003185C:
    cmpwi r20, 0x0
    ble lbl_80031B40
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1000
    bl SLIB_FdbCacheFile__FPcUiUlUl
    mr r5, r20
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FdbCacheFile__FPcUiUlUl
    mr r5, r20
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FdbCacheFile__FPcUiUlUl
    mr r5, r20
    mr r6, r21
    addi r3, r1, 0x10
    li r4, 0x1
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x80
    bl SLIB_FdbCacheFile__FPcUiUlUl
    cmpwi r28, 0x2
    beq lbl_80031948
    bge lbl_80031970
    cmpwi r28, 0x1
    bge lbl_8003191C
    b lbl_80031970
lbl_8003191C:
    mr r5, r20
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x28
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FdbCacheFile__FPcUiUlUl
    b lbl_80031970
lbl_80031948:
    mr r5, r20
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x29
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FdbCacheFile__FPcUiUlUl
lbl_80031970:
    lwz r0, 0x16c(r1)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_80031AE4
    cmpwi r20, 0xf
    beq lbl_80031B40
    bge lbl_80031994
    cmpwi r20, 0xe
    bge lbl_80031A40
    b lbl_80031B40
lbl_80031994:
    cmpwi r20, 0x11
    bge lbl_80031B40
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1000
    bl SLIB_FdbCacheFile__FPcUiUlUl
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FdbCacheFile__FPcUiUlUl
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FdbCacheFile__FPcUiUlUl
    mr r6, r21
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x80
    bl SLIB_FdbCacheFile__FPcUiUlUl
    b lbl_80031B40
lbl_80031A40:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1000
    bl SLIB_FdbCacheFile__FPcUiUlUl
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FdbCacheFile__FPcUiUlUl
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FdbCacheFile__FPcUiUlUl
    mr r6, r21
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x80
    bl SLIB_FdbCacheFile__FPcUiUlUl
    b lbl_80031B40
lbl_80031AE4:
    cmpwi r20, 0xf
    beq lbl_80031AF0
    b lbl_80031B40
lbl_80031AF0:
    mr r6, r21
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xe
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x80
    bl SLIB_FdbCacheFile__FPcUiUlUl
    mr r5, r20
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FdbCacheFile__FPcUiUlUl
lbl_80031B40:
    cmpwi r22, 0x0
    ble lbl_80031E24
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1000
    bl SLIB_FdbCacheFile__FPcUiUlUl
    mr r5, r22
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x10
    bl SLIB_FdbCacheFile__FPcUiUlUl
    mr r5, r22
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x10
    bl SLIB_FdbCacheFile__FPcUiUlUl
    mr r5, r22
    mr r6, r23
    addi r3, r1, 0x10
    li r4, 0x1
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x100
    bl SLIB_FdbCacheFile__FPcUiUlUl
    cmpwi r28, 0x2
    beq lbl_80031C2C
    bge lbl_80031C54
    cmpwi r28, 0x1
    bge lbl_80031C00
    b lbl_80031C54
lbl_80031C00:
    mr r5, r22
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x28
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x10
    bl SLIB_FdbCacheFile__FPcUiUlUl
    b lbl_80031C54
lbl_80031C2C:
    mr r5, r22
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x29
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x10
    bl SLIB_FdbCacheFile__FPcUiUlUl
lbl_80031C54:
    lwz r0, 0x178(r1)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_80031DC8
    cmpwi r22, 0xf
    beq lbl_80031E24
    bge lbl_80031C78
    cmpwi r22, 0xe
    bge lbl_80031D24
    b lbl_80031E24
lbl_80031C78:
    cmpwi r22, 0x11
    bge lbl_80031E24
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1000
    bl SLIB_FdbCacheFile__FPcUiUlUl
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x10
    bl SLIB_FdbCacheFile__FPcUiUlUl
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x10
    bl SLIB_FdbCacheFile__FPcUiUlUl
    mr r6, r23
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x100
    bl SLIB_FdbCacheFile__FPcUiUlUl
    b lbl_80031E24
lbl_80031D24:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1000
    bl SLIB_FdbCacheFile__FPcUiUlUl
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x10
    bl SLIB_FdbCacheFile__FPcUiUlUl
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x10
    bl SLIB_FdbCacheFile__FPcUiUlUl
    mr r6, r23
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x100
    bl SLIB_FdbCacheFile__FPcUiUlUl
    b lbl_80031E24
lbl_80031DC8:
    cmpwi r22, 0xf
    beq lbl_80031DD4
    b lbl_80031E24
lbl_80031DD4:
    mr r6, r23
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xe
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x100
    bl SLIB_FdbCacheFile__FPcUiUlUl
    mr r5, r22
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x10
    bl SLIB_FdbCacheFile__FPcUiUlUl
lbl_80031E24:
    cmpwi r27, 0x0
    ble lbl_80033CBC
    cmpwi r27, 0x2
    beq lbl_80031E3C
    bge lbl_80033CBC
    b lbl_80033CBC
lbl_80031E3C:
    addi r3, r30, 0x210
    lis r4, 0x1
    bl SLIB_FdbCacheFile__FPcUiUlUl
    b lbl_80033CBC
lbl_80031E4C:
    cmpwi r16, 0x0
    ble lbl_800321F0
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    mr r5, r16
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x2
    bl SLIB_FtskCacheFile__FPcUiUi
    mr r5, r16
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    beq lbl_80031EC4
    cmpwi r29, 0x4
    bne lbl_80031ED0
lbl_80031EC4:
    addi r3, r1, 0x10
    lis r4, 0x2
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80031ED0:
    mr r5, r16
    mr r6, r17
    addi r3, r1, 0x10
    li r4, 0x1
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x20
    bl SLIB_FtskCacheFile__FPcUiUi
    cmpwi r28, 0x2
    beq lbl_80031F44
    bge lbl_80031F74
    cmpwi r28, 0x1
    bge lbl_80031F10
    b lbl_80031F74
lbl_80031F10:
    cmpwi r29, 0x2
    bne lbl_80031F74
    mr r5, r16
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x28
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x2
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80031F74
lbl_80031F44:
    cmpwi r29, 0x2
    bne lbl_80031F74
    mr r5, r16
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x29
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x2
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80031F74:
    cmpwi r29, 0x2
    beq lbl_80031F84
    cmpwi r29, 0x5
    bne lbl_800321F0
lbl_80031F84:
    lwz r0, 0x8(r1)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_80032194
    cmpwi r16, 0x10
    beq lbl_80031FB4
    bge lbl_80031FA8
    cmpwi r16, 0xe
    beq lbl_80032054
    b lbl_800321F0
lbl_80031FA8:
    cmpwi r16, 0x23
    beq lbl_800320F4
    b lbl_800321F0
lbl_80031FB4:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x2
    bl SLIB_FtskCacheFile__FPcUiUi
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80032028
    addi r3, r1, 0x10
    lis r4, 0x2
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80032028:
    mr r6, r17
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x20
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_800321F0
lbl_80032054:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x2
    bl SLIB_FtskCacheFile__FPcUiUi
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_800320C8
    addi r3, r1, 0x10
    lis r4, 0x2
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_800320C8:
    mr r6, r17
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x20
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_800321F0
lbl_800320F4:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x29
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x2
    bl SLIB_FtskCacheFile__FPcUiUi
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x29
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80032168
    addi r3, r1, 0x10
    lis r4, 0x2
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80032168:
    mr r6, r17
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x29
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x20
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_800321F0
lbl_80032194:
    cmpwi r16, 0xf
    beq lbl_800321A0
    b lbl_800321F0
lbl_800321A0:
    mr r6, r17
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xe
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x20
    bl SLIB_FtskCacheFile__FPcUiUi
    mr r5, r16
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x2
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_800321F0:
    cmpwi r18, 0x0
    ble lbl_80032594
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    mr r5, r18
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x4
    bl SLIB_FtskCacheFile__FPcUiUi
    mr r5, r18
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    beq lbl_80032268
    cmpwi r29, 0x4
    bne lbl_80032274
lbl_80032268:
    addi r3, r1, 0x10
    lis r4, 0x4
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80032274:
    mr r5, r18
    mr r6, r19
    addi r3, r1, 0x10
    li r4, 0x1
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x40
    bl SLIB_FtskCacheFile__FPcUiUi
    cmpwi r28, 0x2
    beq lbl_800322E8
    bge lbl_80032318
    cmpwi r28, 0x1
    bge lbl_800322B4
    b lbl_80032318
lbl_800322B4:
    cmpwi r29, 0x2
    bne lbl_80032318
    mr r5, r18
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x28
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x4
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80032318
lbl_800322E8:
    cmpwi r29, 0x2
    bne lbl_80032318
    mr r5, r18
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x29
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x4
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80032318:
    cmpwi r29, 0x2
    beq lbl_80032328
    cmpwi r29, 0x5
    bne lbl_80032594
lbl_80032328:
    lwz r0, 0xc(r1)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_80032538
    cmpwi r18, 0x10
    beq lbl_80032358
    bge lbl_8003234C
    cmpwi r18, 0xe
    beq lbl_800323F8
    b lbl_80032594
lbl_8003234C:
    cmpwi r18, 0x23
    beq lbl_80032498
    b lbl_80032594
lbl_80032358:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x4
    bl SLIB_FtskCacheFile__FPcUiUi
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_800323CC
    addi r3, r1, 0x10
    lis r4, 0x4
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_800323CC:
    mr r6, r19
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x40
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80032594
lbl_800323F8:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x4
    bl SLIB_FtskCacheFile__FPcUiUi
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_8003246C
    addi r3, r1, 0x10
    lis r4, 0x4
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_8003246C:
    mr r6, r19
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x40
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80032594
lbl_80032498:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x29
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x4
    bl SLIB_FtskCacheFile__FPcUiUi
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x29
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_8003250C
    addi r3, r1, 0x10
    lis r4, 0x4
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_8003250C:
    mr r6, r19
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x29
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x40
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80032594
lbl_80032538:
    cmpwi r18, 0xf
    beq lbl_80032544
    b lbl_80032594
lbl_80032544:
    mr r6, r19
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xe
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x40
    bl SLIB_FtskCacheFile__FPcUiUi
    mr r5, r18
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x4
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80032594:
    cmpwi r20, 0x0
    ble lbl_8003292C
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    mr r5, r20
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FtskCacheFile__FPcUiUi
    mr r5, r20
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80032610
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80032610:
    mr r5, r20
    mr r6, r21
    addi r3, r1, 0x10
    li r4, 0x1
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x80
    bl SLIB_FtskCacheFile__FPcUiUi
    cmpwi r28, 0x2
    beq lbl_80032684
    bge lbl_800326B4
    cmpwi r28, 0x1
    bge lbl_80032650
    b lbl_800326B4
lbl_80032650:
    cmpwi r29, 0x2
    bne lbl_800326B4
    mr r5, r20
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x28
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_800326B4
lbl_80032684:
    cmpwi r29, 0x2
    bne lbl_800326B4
    mr r5, r20
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x29
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_800326B4:
    cmpwi r29, 0x2
    beq lbl_800326C4
    cmpwi r29, 0x5
    bne lbl_8003292C
lbl_800326C4:
    lwz r0, 0x16c(r1)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_800328D4
    cmpwi r20, 0x10
    beq lbl_800326F4
    bge lbl_800326E8
    cmpwi r20, 0xe
    beq lbl_80032794
    b lbl_8003292C
lbl_800326E8:
    cmpwi r20, 0x23
    beq lbl_80032834
    b lbl_8003292C
lbl_800326F4:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FtskCacheFile__FPcUiUi
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80032768
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80032768:
    mr r6, r21
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x80
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_8003292C
lbl_80032794:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FtskCacheFile__FPcUiUi
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80032808
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80032808:
    mr r6, r21
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x80
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_8003292C
lbl_80032834:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x29
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FtskCacheFile__FPcUiUi
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x29
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_800328A8
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_800328A8:
    mr r6, r21
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x29
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x80
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_8003292C
lbl_800328D4:
    cmpwi r20, 0xf
    bne lbl_8003292C
    mr r6, r21
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xe
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x80
    bl SLIB_FtskCacheFile__FPcUiUi
    mr r5, r20
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_8003292C:
    cmpwi r22, 0x0
    ble lbl_80032CC4
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    mr r5, r22
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x10
    bl SLIB_FtskCacheFile__FPcUiUi
    mr r5, r22
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_800329A8
    addi r3, r1, 0x10
    lis r4, 0x10
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_800329A8:
    mr r5, r22
    mr r6, r23
    addi r3, r1, 0x10
    li r4, 0x1
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x100
    bl SLIB_FtskCacheFile__FPcUiUi
    cmpwi r28, 0x2
    beq lbl_80032A1C
    bge lbl_80032A4C
    cmpwi r28, 0x1
    bge lbl_800329E8
    b lbl_80032A4C
lbl_800329E8:
    cmpwi r29, 0x2
    bne lbl_80032A4C
    mr r5, r22
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x28
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x10
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80032A4C
lbl_80032A1C:
    cmpwi r29, 0x2
    bne lbl_80032A4C
    mr r5, r22
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x29
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x10
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80032A4C:
    cmpwi r29, 0x2
    beq lbl_80032A5C
    cmpwi r29, 0x5
    bne lbl_80032CC4
lbl_80032A5C:
    lwz r0, 0x178(r1)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_80032C6C
    cmpwi r22, 0x10
    beq lbl_80032A8C
    bge lbl_80032A80
    cmpwi r22, 0xe
    beq lbl_80032B2C
    b lbl_80032CC4
lbl_80032A80:
    cmpwi r22, 0x23
    beq lbl_80032BCC
    b lbl_80032CC4
lbl_80032A8C:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x10
    bl SLIB_FtskCacheFile__FPcUiUi
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80032B00
    addi r3, r1, 0x10
    lis r4, 0x10
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80032B00:
    mr r6, r23
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x100
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80032CC4
lbl_80032B2C:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x10
    bl SLIB_FtskCacheFile__FPcUiUi
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80032BA0
    addi r3, r1, 0x10
    lis r4, 0x10
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80032BA0:
    mr r6, r23
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x100
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80032CC4
lbl_80032BCC:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x29
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x10
    bl SLIB_FtskCacheFile__FPcUiUi
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x29
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80032C40
    addi r3, r1, 0x10
    lis r4, 0x10
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80032C40:
    mr r6, r23
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x29
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x100
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80032CC4
lbl_80032C6C:
    cmpwi r22, 0xf
    bne lbl_80032CC4
    mr r6, r23
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xe
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x100
    bl SLIB_FtskCacheFile__FPcUiUi
    mr r5, r22
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x10
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80032CC4:
    cmpwi r24, 0x0
    ble lbl_8003305C
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    mr r5, r24
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x2000
    bl SLIB_FtskCacheFile__FPcUiUi
    mr r5, r24
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80032D40
    addi r3, r1, 0x10
    lis r4, 0x2000
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80032D40:
    mr r5, r24
    mr r6, r25
    addi r3, r1, 0x10
    li r4, 0x1
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x800
    bl SLIB_FtskCacheFile__FPcUiUi
    cmpwi r28, 0x2
    beq lbl_80032DB4
    bge lbl_80032DE4
    cmpwi r28, 0x1
    bge lbl_80032D80
    b lbl_80032DE4
lbl_80032D80:
    cmpwi r29, 0x2
    bne lbl_80032DE4
    mr r5, r24
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x28
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x2000
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80032DE4
lbl_80032DB4:
    cmpwi r29, 0x2
    bne lbl_80032DE4
    mr r5, r24
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x29
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x2000
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80032DE4:
    cmpwi r29, 0x2
    beq lbl_80032DF4
    cmpwi r29, 0x5
    bne lbl_8003305C
lbl_80032DF4:
    lwz r0, 0x184(r1)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_80033004
    cmpwi r24, 0x10
    beq lbl_80032E24
    bge lbl_80032E18
    cmpwi r24, 0xe
    beq lbl_80032EC4
    b lbl_8003305C
lbl_80032E18:
    cmpwi r24, 0x23
    beq lbl_80032F64
    b lbl_8003305C
lbl_80032E24:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x2000
    bl SLIB_FtskCacheFile__FPcUiUi
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80032E98
    addi r3, r1, 0x10
    lis r4, 0x2000
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80032E98:
    mr r6, r25
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x800
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_8003305C
lbl_80032EC4:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x2000
    bl SLIB_FtskCacheFile__FPcUiUi
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80032F38
    addi r3, r1, 0x10
    lis r4, 0x2000
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80032F38:
    mr r6, r25
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x800
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_8003305C
lbl_80032F64:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x29
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x2000
    bl SLIB_FtskCacheFile__FPcUiUi
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x29
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80032FD8
    addi r3, r1, 0x10
    lis r4, 0x2000
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80032FD8:
    mr r6, r25
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x29
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x800
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_8003305C
lbl_80033004:
    cmpwi r24, 0xf
    bne lbl_8003305C
    mr r6, r25
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xe
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x800
    bl SLIB_FtskCacheFile__FPcUiUi
    mr r5, r24
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x2000
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_8003305C:
    cmpwi r26, 0x0
    ble lbl_800333F4
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    mr r5, r26
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x4000
    bl SLIB_FtskCacheFile__FPcUiUi
    mr r5, r26
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_800330D8
    addi r3, r1, 0x10
    lis r4, 0x4000
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_800330D8:
    mr r5, r26
    mr r6, r14
    addi r3, r1, 0x10
    li r4, 0x1
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x1000
    bl SLIB_FtskCacheFile__FPcUiUi
    cmpwi r28, 0x2
    beq lbl_8003314C
    bge lbl_8003317C
    cmpwi r28, 0x1
    bge lbl_80033118
    b lbl_8003317C
lbl_80033118:
    cmpwi r29, 0x2
    bne lbl_8003317C
    mr r5, r26
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x28
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x4000
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_8003317C
lbl_8003314C:
    cmpwi r29, 0x2
    bne lbl_8003317C
    mr r5, r26
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x29
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x4000
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_8003317C:
    cmpwi r29, 0x2
    beq lbl_8003318C
    cmpwi r29, 0x5
    bne lbl_800333F4
lbl_8003318C:
    lwz r0, 0x190(r1)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_8003339C
    cmpwi r26, 0x10
    beq lbl_800331BC
    bge lbl_800331B0
    cmpwi r26, 0xe
    beq lbl_8003325C
    b lbl_800333F4
lbl_800331B0:
    cmpwi r26, 0x23
    beq lbl_800332FC
    b lbl_800333F4
lbl_800331BC:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x4000
    bl SLIB_FtskCacheFile__FPcUiUi
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80033230
    addi r3, r1, 0x10
    lis r4, 0x4000
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80033230:
    mr r6, r14
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x1000
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_800333F4
lbl_8003325C:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x4000
    bl SLIB_FtskCacheFile__FPcUiUi
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_800332D0
    addi r3, r1, 0x10
    lis r4, 0x4000
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_800332D0:
    mr r6, r14
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x1000
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_800333F4
lbl_800332FC:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x29
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x4000
    bl SLIB_FtskCacheFile__FPcUiUi
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x29
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80033370
    addi r3, r1, 0x10
    lis r4, 0x4000
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80033370:
    mr r6, r14
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x29
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x1000
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_800333F4
lbl_8003339C:
    cmpwi r26, 0xf
    bne lbl_800333F4
    mr r6, r14
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xe
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x1000
    bl SLIB_FtskCacheFile__FPcUiUi
    mr r5, r26
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0xa
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x4000
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_800333F4:
    cmpwi r29, 0x4
    bne lbl_80033408
    addi r3, r30, 0x228
    lis r4, 0x1
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80033408:
    cmpwi r27, 0x0
    ble lbl_80033CBC
    cmpwi r27, 0x3
    beq lbl_80033448
    bge lbl_8003342C
    cmpwi r27, 0x1
    beq lbl_80033CBC
    bge lbl_80033438
    b lbl_80033CBC
lbl_8003342C:
    cmpwi r27, 0x5
    bge lbl_80033CBC
    b lbl_80033460
lbl_80033438:
    addi r3, r30, 0x210
    lis r4, 0x1
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80033CBC
lbl_80033448:
    addi r3, r30, 0x23c
    lis r4, 0x1
    bl SLIB_FtskCacheFile__FPcUiUi
    addi r3, r30, 0x250
    lis r4, 0x200
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80033460:
    lwz r5, 0x214(r31)
    addi r3, r1, 0x10
    li r4, 0xc
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x1
    bl SLIB_FtskCacheFile__FPcUiUi
    lwz r5, 0x4d0(r31)
    addi r3, r1, 0x10
    li r4, 0xc
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x1
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80033CBC
lbl_800334B4:
    cmpwi r15, 0x0
    ble lbl_80033510
    addi r3, r1, 0x10
    li r4, 0x4
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    li r4, 0x1000
    bl SLIB_FtskCacheFile__FPcUiUi
    mr r5, r15
    addi r3, r1, 0x10
    li r4, 0x2
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    lis r4, 0x1
    addi r3, r1, 0x10
    addi r4, r4, -0x8000
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80033510:
    cmpwi r16, 0x0
    ble lbl_80033620
    mr r5, r16
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    beq lbl_80033544
    cmpwi r29, 0x4
    bne lbl_80033550
lbl_80033544:
    addi r3, r1, 0x10
    lis r4, 0x2
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80033550:
    cmpwi r29, 0x2
    bne lbl_80033620
    lwz r0, 0x8(r1)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_80033620
    cmpwi r16, 0x10
    beq lbl_80033588
    bge lbl_8003357C
    cmpwi r16, 0xe
    beq lbl_800335BC
    b lbl_80033620
lbl_8003357C:
    cmpwi r16, 0x23
    beq lbl_800335F0
    b lbl_80033620
lbl_80033588:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80033620
    addi r3, r1, 0x10
    lis r4, 0x2
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80033620
lbl_800335BC:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80033620
    addi r3, r1, 0x10
    lis r4, 0x2
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80033620
lbl_800335F0:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x29
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80033620
    addi r3, r1, 0x10
    lis r4, 0x2
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80033620:
    cmpwi r18, 0x0
    ble lbl_80033730
    mr r5, r18
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    beq lbl_80033654
    cmpwi r29, 0x4
    bne lbl_80033660
lbl_80033654:
    addi r3, r1, 0x10
    lis r4, 0x4
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80033660:
    cmpwi r29, 0x2
    bne lbl_80033730
    lwz r0, 0xc(r1)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_80033730
    cmpwi r18, 0x10
    beq lbl_80033698
    bge lbl_8003368C
    cmpwi r18, 0xe
    beq lbl_800336CC
    b lbl_80033730
lbl_8003368C:
    cmpwi r18, 0x23
    beq lbl_80033700
    b lbl_80033730
lbl_80033698:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80033730
    addi r3, r1, 0x10
    lis r4, 0x4
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80033730
lbl_800336CC:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80033730
    addi r3, r1, 0x10
    lis r4, 0x4
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80033730
lbl_80033700:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x29
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80033730
    addi r3, r1, 0x10
    lis r4, 0x4
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80033730:
    cmpwi r20, 0x0
    ble lbl_80033838
    mr r5, r20
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80033768
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80033768:
    cmpwi r29, 0x2
    bne lbl_80033838
    lwz r0, 0x16c(r1)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_80033838
    cmpwi r20, 0x10
    beq lbl_800337A0
    bge lbl_80033794
    cmpwi r20, 0xe
    beq lbl_800337D4
    b lbl_80033838
lbl_80033794:
    cmpwi r20, 0x23
    beq lbl_80033808
    b lbl_80033838
lbl_800337A0:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80033838
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80033838
lbl_800337D4:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80033838
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80033838
lbl_80033808:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x29
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80033838
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80033838:
    cmpwi r22, 0x0
    ble lbl_80033940
    mr r5, r22
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80033870
    addi r3, r1, 0x10
    lis r4, 0x10
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80033870:
    cmpwi r29, 0x2
    bne lbl_80033940
    lwz r0, 0x178(r1)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_80033940
    cmpwi r22, 0x10
    beq lbl_800338A8
    bge lbl_8003389C
    cmpwi r22, 0xe
    beq lbl_800338DC
    b lbl_80033940
lbl_8003389C:
    cmpwi r22, 0x23
    beq lbl_80033910
    b lbl_80033940
lbl_800338A8:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80033940
    addi r3, r1, 0x10
    lis r4, 0x10
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80033940
lbl_800338DC:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80033940
    addi r3, r1, 0x10
    lis r4, 0x10
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80033940
lbl_80033910:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x29
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80033940
    addi r3, r1, 0x10
    lis r4, 0x10
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80033940:
    cmpwi r24, 0x0
    ble lbl_80033A48
    mr r5, r24
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80033978
    addi r3, r1, 0x10
    lis r4, 0x2000
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80033978:
    cmpwi r29, 0x2
    bne lbl_80033A48
    lwz r0, 0x184(r1)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_80033A48
    cmpwi r24, 0x10
    beq lbl_800339B0
    bge lbl_800339A4
    cmpwi r24, 0xe
    beq lbl_800339E4
    b lbl_80033A48
lbl_800339A4:
    cmpwi r24, 0x23
    beq lbl_80033A18
    b lbl_80033A48
lbl_800339B0:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80033A48
    addi r3, r1, 0x10
    lis r4, 0x2000
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80033A48
lbl_800339E4:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80033A48
    addi r3, r1, 0x10
    lis r4, 0x2000
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80033A48
lbl_80033A18:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x29
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80033A48
    addi r3, r1, 0x10
    lis r4, 0x2000
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80033A48:
    cmpwi r26, 0x0
    ble lbl_80033B50
    mr r5, r26
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80033A80
    addi r3, r1, 0x10
    lis r4, 0x4000
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80033A80:
    cmpwi r29, 0x2
    bne lbl_80033B50
    lwz r0, 0x190(r1)
    rlwinm. r0, r0, 0, 8, 8
    beq lbl_80033B50
    cmpwi r26, 0x10
    beq lbl_80033AB8
    bge lbl_80033AAC
    cmpwi r26, 0xe
    beq lbl_80033AEC
    b lbl_80033B50
lbl_80033AAC:
    cmpwi r26, 0x23
    beq lbl_80033B20
    b lbl_80033B50
lbl_80033AB8:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x11
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80033B50
    addi r3, r1, 0x10
    lis r4, 0x4000
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80033B50
lbl_80033AEC:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0xf
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80033B50
    addi r3, r1, 0x10
    lis r4, 0x4000
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80033B50
lbl_80033B20:
    addi r3, r1, 0x10
    li r4, 0x1
    li r5, 0x29
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    cmpwi r29, 0x2
    bne lbl_80033B50
    addi r3, r1, 0x10
    lis r4, 0x4000
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80033B50:
    cmpwi r27, 0x0
    ble lbl_80033CBC
    cmpwi r27, 0x3
    beq lbl_80033B90
    bge lbl_80033B74
    cmpwi r27, 0x1
    beq lbl_80033CBC
    bge lbl_80033B80
    b lbl_80033CBC
lbl_80033B74:
    cmpwi r27, 0x5
    bge lbl_80033CBC
    b lbl_80033BA8
lbl_80033B80:
    addi r3, r30, 0x210
    lis r4, 0x1
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80033CBC
lbl_80033B90:
    addi r3, r30, 0x23c
    lis r4, 0x1
    bl SLIB_FtskCacheFile__FPcUiUi
    addi r3, r30, 0x250
    lis r4, 0x200
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80033BA8:
    lwz r5, 0x214(r31)
    addi r3, r1, 0x10
    li r4, 0xc
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x1
    bl SLIB_FtskCacheFile__FPcUiUi
    lwz r5, 0x4d0(r31)
    addi r3, r1, 0x10
    li r4, 0xc
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x1
    bl SLIB_FtskCacheFile__FPcUiUi
    b lbl_80033CBC
lbl_80033BFC:
    cmpwi r16, 0x0
    ble lbl_80033C2C
    mr r5, r16
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x2
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80033C2C:
    cmpwi r18, 0x0
    ble lbl_80033C5C
    mr r5, r18
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x4
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80033C5C:
    cmpwi r20, 0x0
    ble lbl_80033C8C
    mr r5, r20
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80033C8C:
    cmpwi r22, 0x0
    ble lbl_80033CBC
    mr r5, r22
    addi r3, r1, 0x10
    li r4, 0x1
    li r6, 0x1e
    li r7, 0x0
    li r8, 0x0
    bl fpk_sprintf_concat
    addi r3, r1, 0x10
    lis r4, 0x8
    bl SLIB_FtskCacheFile__FPcUiUi
lbl_80033CBC:
    lmw r14, 0x118(r1)
    lwz r0, 0x164(r1)
    mtlr r0
    addi r1, r1, 0x160
    blr
}

#else
/* RKO (30/09/26 14:43) — T5.43: fn_80031120 en C para el port, escrito desde el asm. No crea personajes: PRECARGA
 * los .fpk de la partida. Purga la FDB (escenario si cambia, todos los huecos de personaje y los comunes si cambia su
 * juego) y, según el modo, los mete en la FDB (0: carga síncrona) o los encola en FTSK (1-5: en segundo plano).
 * Argumentos: escenario, 6 huecos (personaje, traje, flags; 0x800000 = trae su pareja: 0x10→0x11, 0xE→0xF,
 * 0x23→0x29), juego de comunes (cmn), variante de ficheros extra (0x28/0x29) y modo. Máscaras de la FDB/FTSK por
 * hueco: m (ficheros 10/30/extra) y mc (traje). Rutas de fpk_sprintf_concat: tipo 1 = «fpack/chr/<nombre>%02d00»,
 * 2 = escenario, 4 = «fpack/game0000», 12 = «fpack/unite/%03d0000». */
#include "game/game.h"
#include "game/slib.h"

EXTERN_C_BEGIN
void fpk_sprintf_concat(char* dst, u32 kind, int idx, int a, int b, char* ext); /* chr_file.c */
/* .rodata (0x1EC B; las rutas que se usan quedan tras el objeto, en lbl_801FE650): +0x210 «fpack/chr/scmn0000.fpk»,
 * +0x228 «fpack/game0100.fpk», +0x23C «fpack/game3005.fpk», +0x250 «fpack/cmn0001.fpk» */
extern char lbl_801FE458[];
EXTERN_C_END

#define BI_FPK(k, i, a) fpk_sprintf_concat(path, (k), (i), (a), 0, NULL)
#define BI_FDB(m)       SLIB_FdbCacheFile(path, (m), 0, 0)
#define BI_FTSK(m)      SLIB_FtskCacheFile(path, (m), 0)
#define BI_FLAG_PAIR    0x800000                         /* rlwinm. 0, 8, 8 */
/* id de «unite» de cada equipo: PlayerCfg[n] (+0x14C + n·0x2BC) + 0xC8 = GameCfg+0x214 / +0x4D0 */
#define BI_UNITE(n)     (((gs32*)((u8*)&lbl_802261D8 + 0x214 + (n) * 0x2BC))->v)

/* modo 0, un hueco (0x80031294-0x80031578 = hueco 1; los 4 huecos son idénticos salvo registros y máscaras) */
static void bi_chr_fdb(char* path, s32 c, s32 cos, s32 fl, s32 variant, u32 m, u32 mc) {
    if (c > 0) {
        BI_FPK(1, 0, 0);
        BI_FDB(0x1000);
        BI_FPK(1, c, 10);
        BI_FDB(m);
        BI_FPK(1, c, 30);
        BI_FDB(m);
        BI_FPK(1, c, cos);
        BI_FDB(mc);
        switch (variant) {
        case 1:
            BI_FPK(1, c, 0x28);
            BI_FDB(m);
            break;
        case 2:
            BI_FPK(1, c, 0x29);
            BI_FDB(m);
            break;
        }
        if (fl & BI_FLAG_PAIR) {
            switch (c) {
            case 0x10: /* y su pareja 0x11 */
                BI_FPK(1, 0, 0);
                BI_FDB(0x1000);
                BI_FPK(1, 0x11, 10);
                BI_FDB(m);
                BI_FPK(1, 0x11, 30);
                BI_FDB(m);
                BI_FPK(1, 0x11, cos);
                BI_FDB(mc);
                break;
            case 0xE: /* y su pareja 0xF */
                BI_FPK(1, 0, 0);
                BI_FDB(0x1000);
                BI_FPK(1, 0xF, 10);
                BI_FDB(m);
                BI_FPK(1, 0xF, 30);
                BI_FDB(m);
                BI_FPK(1, 0xF, cos);
                BI_FDB(mc);
                break;
            case 0xF:
                break;
            }
        } else {
            switch (c) {
            case 0xF: /* sin el flag: traje con el nombre de 0xE y el «10» propio */
                BI_FPK(1, 0xE, cos);
                BI_FDB(mc);
                BI_FPK(1, c, 10);
                BI_FDB(m);
                break;
            }
        }
    }
}

/* modos 1/4/5, un hueco (0x80031E4C-0x800321F0 = hueco 1). or4: el «30» también se encola en modo 4 (solo huecos
 * 1 y 2). Las comprobaciones de modo 2 son del original (aquí nunca se cumplen). */
static void bi_chr_ftsk(char* path, s32 c, s32 cos, s32 fl, s32 variant, s32 mode, u32 m, u32 mc, int or4) {
    if (c > 0) {
        BI_FPK(1, 0, 0); /* sin encolar */
        BI_FPK(1, c, 10);
        BI_FTSK(m);
        BI_FPK(1, c, 30);
        if (mode == 2 || (or4 && mode == 4)) {
            BI_FTSK(m);
        }
        BI_FPK(1, c, cos);
        BI_FTSK(mc);
        switch (variant) {
        case 1:
            if (mode == 2) {
                BI_FPK(1, c, 0x28);
                BI_FTSK(m);
            }
            break;
        case 2:
            if (mode == 2) {
                BI_FPK(1, c, 0x29);
                BI_FTSK(m);
            }
            break;
        }
        if (mode == 2 || mode == 5) {
            if (fl & BI_FLAG_PAIR) {
                switch (c) {
                case 0x10:
                    BI_FPK(1, 0, 0);
                    BI_FPK(1, 0x11, 10);
                    BI_FTSK(m);
                    BI_FPK(1, 0x11, 30);
                    if (mode == 2) {
                        BI_FTSK(m);
                    }
                    BI_FPK(1, 0x11, cos);
                    BI_FTSK(mc);
                    break;
                case 0xE:
                    BI_FPK(1, 0, 0);
                    BI_FPK(1, 0xF, 10);
                    BI_FTSK(m);
                    BI_FPK(1, 0xF, 30);
                    if (mode == 2) {
                        BI_FTSK(m);
                    }
                    BI_FPK(1, 0xF, cos);
                    BI_FTSK(mc);
                    break;
                case 0x23:
                    BI_FPK(1, 0, 0);
                    BI_FPK(1, 0x29, 10);
                    BI_FTSK(m);
                    BI_FPK(1, 0x29, 30);
                    if (mode == 2) {
                        BI_FTSK(m);
                    }
                    BI_FPK(1, 0x29, cos);
                    BI_FTSK(mc);
                    break;
                }
            } else if (c == 0xF) { /* huecos 1-2: switch de un caso; 3-6: if (mismo efecto) */
                BI_FPK(1, 0xE, cos);
                BI_FTSK(mc);
                BI_FPK(1, c, 10);
                BI_FTSK(m);
            }
        }
    }
}

/* modo 2, un hueco (0x80033510-0x80033620 = hueco 1): solo el «30» del personaje y el de su pareja */
static void bi_chr_m2(char* path, s32 c, s32 fl, s32 mode, u32 m, int or4) {
    if (c > 0) {
        BI_FPK(1, c, 30);
        if (mode == 2 || (or4 && mode == 4)) {
            BI_FTSK(m);
        }
        if (mode == 2 && (fl & BI_FLAG_PAIR)) {
            switch (c) {
            case 0x10:
                BI_FPK(1, 0x11, 30);
                if (mode == 2) {
                    BI_FTSK(m);
                }
                break;
            case 0xE:
                BI_FPK(1, 0xF, 30);
                if (mode == 2) {
                    BI_FTSK(m);
                }
                break;
            case 0x23:
                BI_FPK(1, 0x29, 30);
                if (mode == 2) {
                    BI_FTSK(m);
                }
                break;
            }
        }
    }
}

/* comunes en FTSK (modos 1/4/5: 0x80033408-0x800334B4; modo 2: 0x80033B50-0x80033BFC) */
static void bi_cmn_ftsk(char* path, s32 cmn) {
    if (cmn > 0) {
        switch (cmn) {
        case 1:
            break;
        case 2:
            SLIB_FtskCacheFile(lbl_801FE458 + 0x210, 0x10000, 0);
            break;
        case 3:
            SLIB_FtskCacheFile(lbl_801FE458 + 0x23C, 0x10000, 0);
            SLIB_FtskCacheFile(lbl_801FE458 + 0x250, 0x2000000, 0);
            /* fallthrough */
        case 4:
            BI_FPK(12, BI_UNITE(0), 0);
            BI_FTSK(0x10000);
            BI_FPK(12, BI_UNITE(1), 0);
            BI_FTSK(0x10000);
            break;
        }
    }
}

void fn_80031120(s32 stage, s32 c1, s32 cos1, s32 fl1, s32 c2, s32 cos2, s32 fl2, s32 c3, s32 cos3, s32 fl3, s32 c4,
                 s32 cos4, s32 fl4, s32 c5, s32 cos5, s32 fl5, s32 c6, s32 cos6, s32 fl6, s32 cmn, s32 variant,
                 s32 mode) {
    char path[0x100]; /* sp+0x10 */

    /* 0x80031120-0x80031208: purgas de la FDB */
    if (stage > 0 && lbl_802261D8.stageCached != stage) {
        lbl_802261D8.stageCached = stage;
        fn_80010970(0x8000, 0);
    }
    fn_80010970(0x79FE0000, 0); /* unión de las máscaras m y mc de los 6 huecos */
    if (cmn > 0 && (lbl_802261D8.cmnSet != cmn || cmn == 4 || cmn == 5)) {
        lbl_802261D8.cmnSet = cmn;
        fn_80010970(0x10000, 0);
    }
    lbl_802261D8.chrExtra = variant;
    fn_80010338(); /* el original le pasa un 0 que no usa */

    switch (mode) {
    case 0: /* 0x80031238-0x80031E4C: FDB, escenario + 4 huecos */
        if (stage > 0) {
            BI_FPK(4, 0, 0);
            BI_FDB(0x1000);
            BI_FPK(2, stage, 0);
            BI_FDB(0x8000);
        }
        bi_chr_fdb(path, c1, cos1, fl1, variant, 0x20000, 0x200000);
        bi_chr_fdb(path, c2, cos2, fl2, variant, 0x40000, 0x400000);
        bi_chr_fdb(path, c3, cos3, fl3, variant, 0x80000, 0x800000);
        bi_chr_fdb(path, c4, cos4, fl4, variant, 0x100000, 0x1000000);
        if (cmn > 0) {
            switch (cmn) {
            case 2:
                SLIB_FdbCacheFile(lbl_801FE458 + 0x210, 0x10000, 0, 0);
                break;
            }
        }
        break;
    case 1:
    case 4:
    case 5: /* 0x80031E4C-0x800334B4: FTSK, 6 huecos (sin escenario) */
        bi_chr_ftsk(path, c1, cos1, fl1, variant, mode, 0x20000, 0x200000, 1);
        bi_chr_ftsk(path, c2, cos2, fl2, variant, mode, 0x40000, 0x400000, 1);
        bi_chr_ftsk(path, c3, cos3, fl3, variant, mode, 0x80000, 0x800000, 0);
        bi_chr_ftsk(path, c4, cos4, fl4, variant, mode, 0x100000, 0x1000000, 0);
        bi_chr_ftsk(path, c5, cos5, fl5, variant, mode, 0x20000000, 0x8000000, 0);
        bi_chr_ftsk(path, c6, cos6, fl6, variant, mode, 0x40000000, 0x10000000, 0);
        if (mode == 4) {
            SLIB_FtskCacheFile(lbl_801FE458 + 0x228, 0x10000, 0);
        }
        bi_cmn_ftsk(path, cmn);
        break;
    case 2: /* 0x800334B4-0x80033BFC: FTSK, escenario + «30» de 6 huecos */
        if (stage > 0) {
            BI_FPK(4, 0, 0);
            BI_FTSK(0x1000);
            BI_FPK(2, stage, 0);
            BI_FTSK(0x8000);
        }
        bi_chr_m2(path, c1, fl1, mode, 0x20000, 1);
        bi_chr_m2(path, c2, fl2, mode, 0x40000, 1);
        bi_chr_m2(path, c3, fl3, mode, 0x80000, 0);
        bi_chr_m2(path, c4, fl4, mode, 0x100000, 0);
        bi_chr_m2(path, c5, fl5, mode, 0x20000000, 0);
        bi_chr_m2(path, c6, fl6, mode, 0x40000000, 0);
        bi_cmn_ftsk(path, cmn);
        break;
    case 3: /* 0x80033BFC-0x80033CBC: FTSK, «30» de 4 huecos */
        if (c1 > 0) {
            BI_FPK(1, c1, 30);
            BI_FTSK(0x20000);
        }
        if (c2 > 0) {
            BI_FPK(1, c2, 30);
            BI_FTSK(0x40000);
        }
        if (c3 > 0) {
            BI_FPK(1, c3, 30);
            BI_FTSK(0x80000);
        }
        if (c4 > 0) {
            BI_FPK(1, c4, 30);
            BI_FTSK(0x80000); /* sic: la del hueco 3, no 0x100000 */
        }
        break;
    }
}
/* RKO (30/09/26 16:09) — T5.44: fn_80030E48 en C para el port, desde el asm. Precarga en FTSK (segundo plano) los ficheros de
 * UN personaje: chr, traje cos, flags fl (0x800000 / 0x01000000 = trae pareja), hueco slot (0-5; fija las máscaras
 * m/mc, las mismas de fn_80031120; fuera de rango, 0x10000) y modo (1-5; 0 o ≥6 no carga nada; 3 = solo el xx30).
 * Purga antes la FDB del hueco (si chr > 0) y la compacta. En el modo 2 añade el fichero extra (chrExtra 1/2/3 →
 * xx40/xx41/xx43) y, para el personaje 0xF sin pareja, el traje del 0xE y otra vez su xx10. */
void fn_80030E48(s32 chr, s32 cos, s32 fl, s32 slot, s32 mode) {
    char path[0x10C]; /* sp+0x8 */
    u32 m, mc;

    switch (slot) {
    case 0: m = 0x20000;    mc = 0x200000;   break;
    case 1: m = 0x40000;    mc = 0x400000;   break;
    case 2: m = 0x80000;    mc = 0x800000;   break;
    case 3: m = 0x100000;   mc = 0x1000000;  break;
    case 4: m = 0x20000000; mc = 0x8000000;  break;
    case 5: m = 0x40000000; mc = 0x10000000; break;
    default: m = 0x10000;   mc = 0x10000;    break;
    }
    if (chr > 0) {
        fn_80010970(m | mc, 0);
    }
    fn_80010338(); /* el original le pasa un 0 que no usa */
    if (mode == 3) {
        if (chr > 0) {
            BI_FPK(1, chr, 30);
            BI_FTSK(m);
        }
        return;
    }
    if (mode < 1 || mode >= 6 || chr <= 0) {
        return;
    }
    BI_FPK(1, 0, 0); /* sic: la primera ruta se sobrescribe sin usarse */
    BI_FPK(1, chr, 10);
    BI_FTSK(m);
    BI_FPK(1, chr, cos);
    BI_FTSK(mc);
    switch (lbl_802261D8.chrExtra) {
    case 1:
        if (mode == 2) {
            BI_FPK(1, chr, 0x28);
            BI_FTSK(m);
        }
        break;
    case 2:
        if (mode == 2) {
            BI_FPK(1, chr, 0x29);
            BI_FTSK(m);
        }
        break;
    case 3:
        if (mode == 2) {
            BI_FPK(1, chr, 0x2B);
            BI_FTSK(m);
        }
        break;
    }
    if (mode == 2 && !(fl & BI_FLAG_PAIR) && !(fl & 0x1000000) && chr == 0xF) {
        BI_FPK(1, 0xE, cos);
        BI_FTSK(mc);
        BI_FPK(1, chr, 10);
        BI_FTSK(m);
    }
}
#endif
