/* RKO (27/09/26 11:20) — T5.23: sysdolphin/baselib/archive.c (0x801CC338-0x801CCDC8, G4NJDA; decomp propio, KAR solo de
 * referencia): archivos HSD (.dat). Cabecera de 0x20 B (tamaño, datos, n.º de relocs, públicos y externos), datos,
 * tabla de relocs (desplazamientos de punteros dentro de los datos), símbolos públicos/externos (desplazamiento +
 * nombre) y tabla de nombres. HSD_ArchiveParse monta la struct (0x44 B) sobre un fichero ya cargado y aplica los
 * relocs (cada puntero += base de los datos). En el DOL, la TU entera en su asm original; en el port, C de lo que usa
 * el juego (parse, públicos, externos, liberar); las dependencias entre archivos avisan si aparecen. C en el DOL. */
#include "sysdolphin/archive.h"

#if defined(__MWERKS__)
extern char lbl_8021AEB8[];      /* cadenas de OSReport */
extern char lbl_8024CD58[0x400]; /* búferes de nombre */
extern char lbl_8024D158[0x400];
/* destinos de los `bl` del asm (declarados solo para MWCC) */
void HSD_Alloc();
HSD_Archive* HSD_ArchiveLoad(char* name);
HSD_Archive* HSD_ArchiveDefaultLoader(char* name, void* arg);
asm int HSD_ArchiveParse(HSD_Archive* ar, u8* data, u32 size) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r4
    stw r30, 0x18(r1)
    mr. r30, r3
    stw r29, 0x14(r1)
    mr r29, r5
    bne lbl_801CC368
    li r3, -0x1
    b lbl_801CC488
lbl_801CC368:
    li r4, 0x0
    li r5, 0x44
    bl memset
    lwz r0, 0x3c(r30)
    mr r3, r30
    mr r4, r31
    li r5, 0x20
    ori r0, r0, 0x1
    stw r0, 0x3c(r30)
    bl memcpy
    lwz r0, 0x0(r30)
    cmplw r0, r29
    beq lbl_801CC3B4
    lis r3, lbl_8021AEB8@ha
    addi r3, r3, lbl_8021AEB8@l
    crclr 6
    bl OSReport
    li r3, -0x1
    b lbl_801CC488
lbl_801CC3B4:
    lwz r0, 0x4(r30)
    li r3, 0x20
    cmplwi r0, 0x0
    beq lbl_801CC3D4
    addi r0, r31, 0x20
    stw r0, 0x20(r30)
    lwz r3, 0x4(r30)
    addi r3, r3, 0x20
lbl_801CC3D4:
    lwz r0, 0x8(r30)
    cmplwi r0, 0x0
    beq lbl_801CC3F4
    add r0, r31, r3
    stw r0, 0x24(r30)
    lwz r0, 0x8(r30)
    slwi r0, r0, 2
    add r3, r3, r0
lbl_801CC3F4:
    lwz r0, 0xc(r30)
    cmplwi r0, 0x0
    beq lbl_801CC414
    add r0, r31, r3
    stw r0, 0x28(r30)
    lwz r0, 0xc(r30)
    slwi r0, r0, 3
    add r3, r3, r0
lbl_801CC414:
    lwz r0, 0x10(r30)
    cmplwi r0, 0x0
    beq lbl_801CC434
    add r0, r31, r3
    stw r0, 0x2c(r30)
    lwz r0, 0x10(r30)
    slwi r0, r0, 3
    add r3, r3, r0
lbl_801CC434:
    lwz r0, 0x0(r30)
    cmplw r3, r0
    bge lbl_801CC448
    add r0, r31, r3
    stw r0, 0x30(r30)
lbl_801CC448:
    li r4, 0x0
    stw r31, 0x40(r30)
    mr r5, r4
    b lbl_801CC478
lbl_801CC458:
    lwz r3, 0x24(r30)
    addi r4, r4, 0x1
    lwz r6, 0x20(r30)
    lwzx r3, r3, r5
    addi r5, r5, 0x4
    lwzx r0, r6, r3
    add r0, r0, r6
    stwx r0, r6, r3
lbl_801CC478:
    lwz r0, 0x8(r30)
    cmplw r4, r0
    blt lbl_801CC458
    li r3, 0x0
lbl_801CC488:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void* HSD_ArchiveGetPublicAddress(HSD_Archive* ar, char* name) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    li r31, 0x0
    stw r30, 0x18(r1)
    li r30, 0x0
    stw r29, 0x14(r1)
    mr r29, r4
    stw r28, 0x10(r1)
    mr r28, r3
    b lbl_801CC518
lbl_801CC4D4:
    lwz r3, 0x28(r28)
    addi r0, r31, 0x4
    lwz r5, 0x30(r28)
    mr r4, r29
    lwzx r0, r3, r0
    add r3, r5, r0
    bl strcmp
    cmpwi r3, 0x0
    bne lbl_801CC510
    lwz r3, 0x28(r28)
    slwi r0, r30, 3
    lwz r4, 0x20(r28)
    lwzx r0, r3, r0
    add r3, r4, r0
    b lbl_801CC528
lbl_801CC510:
    addi r31, r31, 0x8
    addi r30, r30, 0x1
lbl_801CC518:
    lwz r0, 0xc(r28)
    cmplw r30, r0
    blt lbl_801CC4D4
    li r3, 0x0
lbl_801CC528:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm char* HSD_ArchiveGetExtern(HSD_Archive* ar, int i) {
    nofralloc
    cmpwi r4, 0x0
    blt lbl_801CC55C
    lwz r0, 0x10(r3)
    cmplw r0, r4
    bgt lbl_801CC564
lbl_801CC55C:
    li r3, 0x0
    blr
lbl_801CC564:
    lwz r5, 0x2c(r3)
    slwi r0, r4, 3
    lwz r4, 0x30(r3)
    add r3, r5, r0
    lwz r0, 0x4(r3)
    add r3, r4, r0
    blr
}

asm void HSD_ArchiveLocateExtern(HSD_Archive* ar, char* name, void* addr) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r11, r1, 0x20
    bl _savegpr_26
    mr r26, r3
    mr r27, r4
    mr r28, r5
    li r30, -0x1
    li r29, 0x0
    li r31, 0x0
    b lbl_801CC5EC
lbl_801CC5B0:
    lwz r4, 0x2c(r26)
    addi r0, r31, 0x4
    lwz r5, 0x30(r26)
    mr r3, r27
    lwzx r0, r4, r0
    add r4, r5, r0
    bl strcmp
    cmpwi r3, 0x0
    bne lbl_801CC5E4
    lwz r3, 0x2c(r26)
    slwi r0, r29, 3
    lwzx r30, r3, r0
    b lbl_801CC5F8
lbl_801CC5E4:
    addi r31, r31, 0x8
    addi r29, r29, 0x1
lbl_801CC5EC:
    lwz r0, 0x10(r26)
    cmplw r29, r0
    blt lbl_801CC5B0
lbl_801CC5F8:
    addis r0, r30, 0x1
    cmplwi r0, 0xffff
    bne lbl_801CC61C
    b lbl_801CC63C
    b lbl_801CC61C
lbl_801CC60C:
    lwz r3, 0x20(r26)
    lwzx r0, r3, r30
    stwx r28, r3, r30
    mr r30, r0
lbl_801CC61C:
    addis r0, r30, 0x1
    cmplwi r0, 0xffff
    beq lbl_801CC63C
    lwz r0, 0x4(r26)
    cmplw r30, r0
    blt lbl_801CC60C
    b lbl_801CC63C
    b lbl_801CC61C
lbl_801CC63C:
    addi r11, r1, 0x20
    bl _restgpr_26
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm HSD_Archive* HSD_ArchiveLoad(char* name) {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    addi r11, r1, 0x60
    bl _savegpr_26
    lis r4, lbl_8021AEB8@ha
    mr r28, r3
    addi r31, r4, lbl_8021AEB8@l
    mr r4, r28
    addi r3, r31, 0x44
    crclr 6
    bl OSReport
    mr r3, r28
    addi r4, r1, 0x8
    bl DVDOpen
    cmpwi r3, 0x0
    bne lbl_801CC6AC
    addi r3, r31, 0x5c
    crclr 6
    bl OSReport
    li r3, 0x0
    b lbl_801CC97C
lbl_801CC6AC:
    li r3, 0x44
    bl HSD_Alloc
    mr. r30, r3
    beq lbl_801CC960
    li r4, 0x0
    li r5, 0x44
    bl memset
    mr r4, r30
    addi r3, r1, 0x8
    li r5, 0x20
    li r6, 0x0
    li r7, 0x2
    bl DVDReadPrio
    cmplwi r3, 0x20
    beq lbl_801CC6F8
    addi r3, r31, 0x70
    crclr 6
    bl OSReport
    b lbl_801CC960
lbl_801CC6F8:
    lwz r3, 0x0(r30)
    lwz r0, 0x3c(r1)
    cmplw r3, r0
    beq lbl_801CC718
    addi r3, r31, 0x9c
    crclr 6
    bl OSReport
    b lbl_801CC960
lbl_801CC718:
    lwz r26, 0x4(r30)
    addi r0, r26, 0x1f
    clrrwi r29, r0, 5
    mr r3, r29
    bl HSD_Alloc
    stw r3, 0x20(r30)
    lwz r0, 0x20(r30)
    cmplwi r0, 0x0
    beq lbl_801CC960
    li r0, 0x0
    mr r5, r29
    stw r0, 0x40(r30)
    addi r3, r1, 0x8
    li r6, 0x20
    li r7, 0x2
    lwz r4, 0x20(r30)
    bl DVDReadPrio
    cmplw r3, r26
    bge lbl_801CC774
    addi r3, r31, 0xe0
    crclr 6
    bl OSReport
    b lbl_801CC960
lbl_801CC774:
    lwz r0, 0x8(r30)
    addi r29, r26, 0x20
    cmplwi r0, 0x0
    beq lbl_801CC7D8
    slwi r26, r0, 2
    addi r0, r26, 0x1f
    clrrwi r27, r0, 5
    mr r3, r27
    bl HSD_Alloc
    stw r3, 0x24(r30)
    lwz r4, 0x24(r30)
    cmplwi r4, 0x0
    beq lbl_801CC960
    mr r5, r27
    mr r6, r29
    addi r3, r1, 0x8
    li r7, 0x2
    bl DVDReadPrio
    cmplw r3, r26
    bge lbl_801CC7D4
    addi r3, r31, 0x110
    crclr 6
    bl OSReport
    b lbl_801CC960
lbl_801CC7D4:
    add r29, r29, r26
lbl_801CC7D8:
    lwz r0, 0xc(r30)
    cmplwi r0, 0x0
    beq lbl_801CC838
    slwi r26, r0, 3
    addi r0, r26, 0x1f
    clrrwi r27, r0, 5
    mr r3, r27
    bl HSD_Alloc
    stw r3, 0x28(r30)
    lwz r4, 0x28(r30)
    cmplwi r4, 0x0
    beq lbl_801CC960
    mr r5, r27
    mr r6, r29
    addi r3, r1, 0x8
    li r7, 0x2
    bl DVDReadPrio
    cmplw r3, r26
    bge lbl_801CC834
    addi r3, r31, 0x140
    crclr 6
    bl OSReport
    b lbl_801CC960
lbl_801CC834:
    add r29, r29, r26
lbl_801CC838:
    lwz r0, 0x10(r30)
    cmplwi r0, 0x0
    beq lbl_801CC898
    slwi r26, r0, 3
    addi r0, r26, 0x1f
    clrrwi r27, r0, 5
    mr r3, r27
    bl HSD_Alloc
    stw r3, 0x2c(r30)
    lwz r4, 0x2c(r30)
    cmplwi r4, 0x0
    beq lbl_801CC960
    mr r5, r27
    mr r6, r29
    addi r3, r1, 0x8
    li r7, 0x2
    bl DVDReadPrio
    cmplw r3, r26
    bge lbl_801CC894
    addi r3, r31, 0x170
    crclr 6
    bl OSReport
    b lbl_801CC960
lbl_801CC894:
    add r29, r29, r26
lbl_801CC898:
    lwz r0, 0x0(r30)
    subf. r26, r29, r0
    beq lbl_801CC8F0
    addi r0, r26, 0x1f
    clrrwi r27, r0, 5
    mr r3, r27
    bl HSD_Alloc
    stw r3, 0x30(r30)
    lwz r4, 0x30(r30)
    cmplwi r4, 0x0
    beq lbl_801CC960
    mr r5, r27
    mr r6, r29
    addi r3, r1, 0x8
    li r7, 0x2
    bl DVDReadPrio
    cmplw r3, r26
    bge lbl_801CC8F0
    addi r3, r31, 0x1a0
    crclr 6
    bl OSReport
    b lbl_801CC960
lbl_801CC8F0:
    mr r3, r28
    bl strlen
    mr r29, r3
    addi r3, r29, 0x1
    bl HSD_Alloc
    stw r3, 0x38(r30)
    lwz r3, 0x38(r30)
    cmplwi r3, 0x0
    beq lbl_801CC960
    mr r4, r28
    addi r5, r29, 0x1
    bl memcpy
    li r4, 0x0
    mr r5, r4
    b lbl_801CC94C
lbl_801CC92C:
    lwz r3, 0x24(r30)
    addi r4, r4, 0x1
    lwz r6, 0x20(r30)
    lwzx r3, r3, r5
    addi r5, r5, 0x4
    lwzx r0, r6, r3
    add r0, r0, r6
    stwx r0, r6, r3
lbl_801CC94C:
    lwz r0, 0x8(r30)
    cmplw r4, r0
    blt lbl_801CC92C
    mr r3, r30
    b lbl_801CC97C
lbl_801CC960:
    addi r3, r1, 0x8
    bl DVDClose
    cmplwi r30, 0x0
    beq lbl_801CC978
    mr r3, r30
    bl HSD_ArchiveFree
lbl_801CC978:
    li r3, 0x0
lbl_801CC97C:
    addi r11, r1, 0x60
    bl _restgpr_26
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}

asm void HSD_ArchiveFree(HSD_Archive* ar) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    beq lbl_801CCA20
    lwz r0, 0x3c(r31)
    clrlwi. r0, r0, 31
    bne lbl_801CCA18
    lwz r3, 0x20(r31)
    cmplwi r3, 0x0
    beq lbl_801CC9C8
    bl HSD_Free
lbl_801CC9C8:
    lwz r3, 0x24(r31)
    cmplwi r3, 0x0
    beq lbl_801CC9D8
    bl HSD_Free
lbl_801CC9D8:
    lwz r3, 0x28(r31)
    cmplwi r3, 0x0
    beq lbl_801CC9E8
    bl HSD_Free
lbl_801CC9E8:
    lwz r3, 0x2c(r31)
    cmplwi r3, 0x0
    beq lbl_801CC9F8
    bl HSD_Free
lbl_801CC9F8:
    lwz r3, 0x30(r31)
    cmplwi r3, 0x0
    beq lbl_801CCA08
    bl HSD_Free
lbl_801CCA08:
    lwz r3, 0x38(r31)
    cmplwi r3, 0x0
    beq lbl_801CCA18
    bl HSD_Free
lbl_801CCA18:
    mr r3, r31
    bl HSD_Free
lbl_801CCA20:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm HSD_Archive* HSD_ArchiveDefaultLoader(char* name, void* arg) {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    bl HSD_ArchiveLoad
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_ArchiveLoadDepends(HSD_Archive* ar, HSD_Archive* list, void* loader, void* arg) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_23
    mr. r27, r4
    mr r26, r3
    mr r28, r5
    mr r29, r6
    bne lbl_801CCA80
    mr r27, r26
lbl_801CCA80:
    cmplwi r28, 0x0
    bne lbl_801CCA98
    lis r3, HSD_ArchiveDefaultLoader@ha
    mr r29, r27
    addi r0, r3, HSD_ArchiveDefaultLoader@l
    mr r28, r0
lbl_801CCA98:
    li r30, 0x0
    li r31, 0x0
    b lbl_801CCB90
lbl_801CCAA4:
    cmpwi r30, 0x0
    blt lbl_801CCAB4
    cmplw r0, r30
    bgt lbl_801CCABC
lbl_801CCAB4:
    li r4, 0x0
    b lbl_801CCAD0
lbl_801CCABC:
    lwz r3, 0x2c(r26)
    addi r0, r31, 0x4
    lwz r4, 0x30(r26)
    lwzx r0, r3, r0
    add r4, r4, r0
lbl_801CCAD0:
    cmplwi r4, 0x0
    beq lbl_801CCB88
    lis r3, lbl_8024CD58@ha
    addi r3, r3, lbl_8024CD58@l
    bl strcpy
    lis r3, lbl_8024CD58@ha
    li r4, 0x3a
    addi r3, r3, lbl_8024CD58@l
    bl strchr
    cmplwi r3, 0x0
    beq lbl_801CCB04
    li r0, 0x0
    stb r0, 0x0(r3)
lbl_801CCB04:
    lis r3, lbl_8024CD58@ha
    mr r24, r27
    addi r25, r3, lbl_8024CD58@l
    li r23, 0x0
    b lbl_801CCB34
lbl_801CCB18:
    lwz r3, 0x38(r24)
    mr r4, r25
    bl strcmp
    cmpwi r3, 0x0
    beq lbl_801CCB3C
    mr r23, r24
    lwz r24, 0x34(r24)
lbl_801CCB34:
    cmplwi r24, 0x0
    bne lbl_801CCB18
lbl_801CCB3C:
    cmplwi r24, 0x0
    bne lbl_801CCB88
    lis r3, lbl_8024CD58@ha
    mr r12, r28
    addi r3, r3, lbl_8024CD58@l
    mr r4, r29
    mtctr r12
    bctrl
    cmplwi r3, 0x0
    beq lbl_801CCB88
    li r0, 0x0
    cmplwi r23, 0x0
    stw r0, 0x34(r3)
    beq lbl_801CCB78
    stw r3, 0x34(r23)
lbl_801CCB78:
    mr r4, r27
    mr r5, r28
    mr r6, r29
    bl HSD_ArchiveLoadDepends
lbl_801CCB88:
    addi r31, r31, 0x8
    addi r30, r30, 0x1
lbl_801CCB90:
    lwz r0, 0x10(r26)
    cmplw r30, r0
    blt lbl_801CCAA4
    addi r11, r1, 0x30
    bl _restgpr_23
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void HSD_ArchiveResolveReference(HSD_Archive* ar, HSD_Archive* list) {
    nofralloc
    stwu r1, -0x40(r1)
    mflr r0
    stw r0, 0x44(r1)
    addi r11, r1, 0x40
    bl _savegpr_20
    mr. r23, r4
    mr r22, r3
    bne lbl_801CCDA0
    mr r23, r22
    b lbl_801CCDA0
lbl_801CCBDC:
    li r26, 0x0
    li r28, 0x0
    b lbl_801CCD90
lbl_801CCBE8:
    cmpwi r26, 0x0
    blt lbl_801CCBF8
    cmplw r0, r26
    bgt lbl_801CCC00
lbl_801CCBF8:
    li r30, 0x0
    b lbl_801CCC14
lbl_801CCC00:
    lwz r3, 0x2c(r22)
    addi r0, r28, 0x4
    lwz r4, 0x30(r22)
    lwzx r0, r3, r0
    add r30, r4, r0
lbl_801CCC14:
    cmplwi r30, 0x0
    beq lbl_801CCD88
    lis r3, lbl_8024D158@ha
    mr r4, r30
    addi r3, r3, lbl_8024D158@l
    bl strcpy
    lis r3, lbl_8024D158@ha
    li r4, 0x3a
    addi r3, r3, lbl_8024D158@l
    bl strchr
    mr. r27, r3
    beq lbl_801CCC50
    li r0, 0x0
    stb r0, 0x0(r27)
    addi r27, r27, 0x1
lbl_801CCC50:
    lis r3, lbl_8024D158@ha
    mr r25, r23
    addi r31, r3, lbl_8024D158@l
    b lbl_801CCD80
lbl_801CCC60:
    lwz r3, 0x38(r25)
    mr r4, r31
    bl strcmp
    cmpwi r3, 0x0
    bne lbl_801CCD7C
    cmplwi r27, 0x0
    beq lbl_801CCCE4
    li r24, 0x0
    mr r21, r24
    b lbl_801CCCCC
lbl_801CCC88:
    lwz r3, 0x28(r25)
    addi r0, r21, 0x4
    lwz r5, 0x30(r25)
    mr r4, r27
    lwzx r0, r3, r0
    add r3, r5, r0
    bl strcmp
    cmpwi r3, 0x0
    bne lbl_801CCCC4
    lwz r3, 0x28(r25)
    slwi r0, r24, 3
    lwz r4, 0x20(r25)
    lwzx r0, r3, r0
    add r0, r4, r0
    b lbl_801CCCDC
lbl_801CCCC4:
    addi r21, r21, 0x8
    addi r24, r24, 0x1
lbl_801CCCCC:
    lwz r0, 0xc(r25)
    cmplw r24, r0
    blt lbl_801CCC88
    li r0, 0x0
lbl_801CCCDC:
    mr r24, r0
    b lbl_801CCCE8
lbl_801CCCE4:
    lwz r24, 0x20(r25)
lbl_801CCCE8:
    li r21, 0x0
    li r29, -0x1
    mr r20, r21
    b lbl_801CCD34
lbl_801CCCF8:
    lwz r4, 0x2c(r22)
    addi r0, r20, 0x4
    lwz r5, 0x30(r22)
    mr r3, r30
    lwzx r0, r4, r0
    add r4, r5, r0
    bl strcmp
    cmpwi r3, 0x0
    bne lbl_801CCD2C
    lwz r3, 0x2c(r22)
    slwi r0, r21, 3
    lwzx r29, r3, r0
    b lbl_801CCD40
lbl_801CCD2C:
    addi r20, r20, 0x8
    addi r21, r21, 0x1
lbl_801CCD34:
    lwz r0, 0x10(r22)
    cmplw r21, r0
    blt lbl_801CCCF8
lbl_801CCD40:
    addis r0, r29, 0x1
    cmplwi r0, 0xffff
    bne lbl_801CCD64
    b lbl_801CCD7C
    b lbl_801CCD64
lbl_801CCD54:
    lwz r3, 0x20(r22)
    lwzx r0, r3, r29
    stwx r24, r3, r29
    mr r29, r0
lbl_801CCD64:
    addis r0, r29, 0x1
    cmplwi r0, 0xffff
    beq lbl_801CCD7C
    lwz r0, 0x4(r22)
    cmplw r29, r0
    blt lbl_801CCD54
lbl_801CCD7C:
    lwz r25, 0x34(r25)
lbl_801CCD80:
    cmplwi r25, 0x0
    bne lbl_801CCC60
lbl_801CCD88:
    addi r28, r28, 0x8
    addi r26, r26, 0x1
lbl_801CCD90:
    lwz r0, 0x10(r22)
    cmplw r26, r0
    blt lbl_801CCBE8
    lwz r22, 0x34(r22)
lbl_801CCDA0:
    cmplwi r22, 0x0
    bne lbl_801CCBDC
    b lbl_801CCDB0
    b lbl_801CCD64
lbl_801CCDB0:
    addi r11, r1, 0x40
    bl _restgpr_20
    lwz r0, 0x44(r1)
    mtlr r0
    addi r1, r1, 0x40
    blr
}
#else
#include <stdio.h>

int HSD_ArchiveParse(HSD_Archive* ar, u8* data, u32 size) {
    u32 off;
    u32 i;

    if (ar == NULL) {
        return -1;
    }
    memset(ar, 0, sizeof(HSD_Archive));
    ar->flags |= 1;
    memcpy(ar, data, 0x20);
    if (ar->header.file_size != size) {
        return -1;
    }
    off = 0x20;
    if (ar->header.data_size != 0) {
        DP_SET(ar->data, data + 0x20);
        off = ar->header.data_size + 0x20;
    }
    if (ar->header.nb_reloc != 0) {
        DP_SET(ar->reloc, data + off);
        off += ar->header.nb_reloc * 4;
    }
    if (ar->header.nb_public != 0) {
        DP_SET(ar->pub, data + off);
        off += ar->header.nb_public * 8;
    }
    if (ar->header.nb_extern != 0) {
        DP_SET(ar->ext, data + off);
        off += ar->header.nb_extern * 8;
    }
    if (off < ar->header.file_size) {
        DP_SET(ar->symbols, data + off);
    }
    DP_SET(ar->top, data);
    for (i = 0; i < ar->header.nb_reloc; i++) {
        gu32* p = (gu32*)(DP(u8, ar->data) + ((gu32*)DP(void, ar->reloc))[i].v);
        p->v += ar->data;
    }
    return 0;
}

void* HSD_ArchiveGetPublicAddress(HSD_Archive* ar, char* name) {
    HSD_ArchiveSym* s = DP(HSD_ArchiveSym, ar->pub);
    u32 i;

    for (i = 0; i < ar->header.nb_public; i++) {
        if (strcmp(DP(char, ar->symbols) + s[i].name, name) == 0) {
            return DP(u8, ar->data) + s[i].offset;
        }
    }
    return NULL;
}

char* HSD_ArchiveGetExtern(HSD_Archive* ar, int i) {
    if (i < 0 || ar->header.nb_extern <= (u32)i) {
        return NULL;
    }
    return DP(char, ar->symbols) + DP(HSD_ArchiveSym, ar->ext)[i].name;
}

/* enlaza los usos del externo `name` (lista encadenada por la propia palabra) con `addr` */
void HSD_ArchiveLocateExtern(HSD_Archive* ar, char* name, void* addr) {
    HSD_ArchiveSym* s = DP(HSD_ArchiveSym, ar->ext);
    u32 off = 0xFFFFFFFF;
    u32 i;

    for (i = 0; i < ar->header.nb_extern; i++) {
        if (strcmp(name, DP(char, ar->symbols) + s[i].name) == 0) {
            off = s[i].offset;
            break;
        }
    }
    if (off == 0xFFFFFFFF) {
        return;
    }
    while (off != 0xFFFFFFFF && off < ar->header.data_size) {
        gu32* p = (gu32*)(DP(u8, ar->data) + off);
        u32 next = p->v;
        p->v = GA_RAW(addr);
        off = next;
    }
}

void HSD_ArchiveFree(HSD_Archive* ar) {
    if (ar == NULL) {
        return;
    }
    if (!(ar->flags & 1)) {
        if (ar->data != 0) HSD_Free(DP(void, ar->data));
        if (ar->reloc != 0) HSD_Free(DP(void, ar->reloc));
        if (ar->pub != 0) HSD_Free(DP(void, ar->pub));
        if (ar->ext != 0) HSD_Free(DP(void, ar->ext));
        if (ar->symbols != 0) HSD_Free(DP(void, ar->symbols));
        if (ar->name != 0) HSD_Free(DP(void, ar->name));
    }
    HSD_Free(ar);
}

/* RKO (04/11/26 18:14) — T5.80 (P4): HSD_ArchiveLoad y HSD_ArchiveDefaultLoader desde el asm. Carga un .dat del disco por partes:
 * la cabecera (0x20 B) en la propia struct, y los datos, los relocs, los públicos, los externos y la tabla de nombres en
 * bloques de HSD_Alloc (cada uno redondeado a 32 B; se lee el tamaño redondeado y basta con que lleguen los bytes útiles:
 * cmplw sin signo), copia el nombre y aplica los relocs. top (+0x40) = 0 y flags (+0x3C) = 0: HSD_ArchiveFree libera las
 * partes. Sin tamaño de la cabecera igual al del fichero, o con un fallo de lectura o de memoria, avisa por OSReport
 * (salvo sin memoria), cierra el fichero y libera lo reservado; si todo va bien NO cierra el fichero (como el asm). La usa
 * HSD_ArchiveLoadDepends como cargador por defecto (obj.c también pasa HSD_ArchiveLoad). */
extern char lbl_8021AEB8[];      /* cadenas de OSReport */
void* HSD_Alloc(u32 size);
void OSReport(const char* fmt, ...);
HSD_Archive* HSD_ArchiveLoad(char* name);
HSD_Archive* HSD_ArchiveDefaultLoader(char* name, void* arg);

/* lee n bytes útiles (size redondeado) en un bloque nuevo que se guarda antes en el campo `campo` de ar (así
 * HSD_ArchiveFree lo libera si la lectura falla); 0 sin memoria o sin bytes, con aviso */
static int archive_read_part(DVDFileInfo* fi, HSD_Archive* ar, u32 campo, u32 n, u32 off, u32 msg) {
    u32 size = OSRoundUp32B(n);
    gu32* dst = (gu32*)((u8*)ar + campo);

    dst->v = GADDR(HSD_Alloc(size));
    if (dst->v == 0) return 0;
    if ((u32)DVDReadPrio(fi, DP(void, dst->v), size, off, 2) < n) {
        OSReport(lbl_8021AEB8 + msg);
        return 0;
    }
    return 1;
}

HSD_Archive* HSD_ArchiveLoad(char* name) {
    DVDFileInfo fi;
    HSD_Archive* ar;
    u32 off, n, i;

    OSReport(lbl_8021AEB8 + 0x44, name);
    /* el DVDOpen del port rellena fi entero; a 0 antes para que uno que no escriba (el stub de ppcdiff) no deje basura del
     * host en fi.length */
    memset(&fi, 0, sizeof fi);
    if (!DVDOpen(name, &fi)) {
        OSReport(lbl_8021AEB8 + 0x5C);
        return NULL;
    }
    ar = (HSD_Archive*)HSD_Alloc(sizeof(HSD_Archive));
    if (ar == NULL) goto fallo;
    memset(ar, 0, sizeof(HSD_Archive));
    if (DVDReadPrio(&fi, (void*)ar, 0x20, 0, 2) != 0x20) {
        OSReport(lbl_8021AEB8 + 0x70);
        goto fallo;
    }
    if (ar->header.file_size != fi.length) {
        OSReport(lbl_8021AEB8 + 0x9C);
        goto fallo;
    }
    n = ar->header.data_size;
    DP_SET(ar->data, HSD_Alloc(OSRoundUp32B(n)));
    if (ar->data == 0) goto fallo;
    ar->top = 0;
    if ((u32)DVDReadPrio(&fi, DP(void, ar->data), OSRoundUp32B(n), 0x20, 2) < n) {
        OSReport(lbl_8021AEB8 + 0xE0);
        goto fallo;
    }
    off = n + 0x20;
    if (ar->header.nb_reloc != 0) {
        n = ar->header.nb_reloc << 2;
        if (!archive_read_part(&fi, ar, 0x24, n, off, 0x110)) goto fallo;
        off += n;
    }
    if (ar->header.nb_public != 0) {
        n = ar->header.nb_public << 3;
        if (!archive_read_part(&fi, ar, 0x28, n, off, 0x140)) goto fallo;
        off += n;
    }
    if (ar->header.nb_extern != 0) {
        n = ar->header.nb_extern << 3;
        if (!archive_read_part(&fi, ar, 0x2C, n, off, 0x170)) goto fallo;
        off += n;
    }
    n = ar->header.file_size - off;
    if (n != 0 && !archive_read_part(&fi, ar, 0x30, n, off, 0x1A0)) goto fallo;
    n = strlen(name);
    DP_SET(ar->name, HSD_Alloc(n + 1));
    if (ar->name == 0) goto fallo;
    memcpy(DP(char, ar->name), name, n + 1);
    for (i = 0; i < ar->header.nb_reloc; i++) {
        u32 at = ar->data + DP(gu32, ar->reloc + i * 4)->v; /* lwzx: direcciones en 32 bits */

        DP(gu32, at)->v += ar->data;
    }
    return ar;
fallo:
    DVDClose(&fi);
    if (ar != NULL) HSD_ArchiveFree(ar);
    return NULL;
}

HSD_Archive* HSD_ArchiveDefaultLoader(char* name, void* arg) {
    (void)arg;
    return HSD_ArchiveLoad(name);
}

/* RKO (04/11/26 19:45) — T5.80 (P4): dependencias entre archivos desde el asm (antes, un aviso HSD-UNIMPL si había externos; en
 * los 73 escenarios de T5.79 no salió nunca: los .dat del juego no tienen externos). Un externo se llama «archivo:símbolo»
 * (o solo «archivo»: se enlaza con el principio de sus datos).
 * HSD_ArchiveLoadDepends: por cada externo de ar cuyo archivo no esté aún en la lista (encadenada por +0x34 y buscada por
 * nombre, +0x38), lo carga con loader(nombre, arg) (por defecto HSD_ArchiveDefaultLoader con arg = la lista), lo añade al
 * final y carga sus dependencias (recursión). Sin lista, la lista empieza en ar. El nombre va en el búfer lbl_8024CD58. */
extern char lbl_8024CD58[];      /* búfer del nombre del archivo (0x400 B) */
extern char lbl_8024D158[];      /* búfer de «archivo:símbolo» de ResolveReference (0x400 B) */
typedef HSD_Archive* (*ArchiveLoader)(char* name, void* arg);

/* HSD_ArchiveGetExtern en línea: con signo frente a 0 y sin signo frente a la cuenta */
static char* archive_ext_name(HSD_Archive* ar, u32 i) {
    if ((s32)i < 0 || ar->header.nb_extern <= i) return NULL;
    return GP_RAW(char, ar->symbols + DP(HSD_ArchiveSym, ar->ext)[i].name);
}

void HSD_ArchiveLoadDepends(HSD_Archive* ar, HSD_Archive* list, void* loader, void* arg) {
    u32 i;

    if (list == NULL) list = ar;
    if (loader == NULL) {
        arg = (void*)list; /* RKO (04/11/26 20:43) — T5.80 (R): cast explícito (-Wscalar-storage-order) */
        loader = GFNP(HSD_ArchiveDefaultLoader);
    }
    for (i = 0; i < ar->header.nb_extern; i++) {
        char* name = archive_ext_name(ar, i);
        HSD_Archive* a;
        HSD_Archive* prev = NULL;
        char* c;

        if (name == NULL) continue;
        strcpy(lbl_8024CD58, name);
        c = strchr(lbl_8024CD58, ':');
        if (c != NULL) *c = 0;
        for (a = list; a != NULL; a = DP(HSD_Archive, a->next)) {
            if (strcmp(DP(char, a->name), lbl_8024CD58) == 0) break;
            prev = a;
        }
        if (a == NULL) {
            HSD_Archive* n = GFNCALL(ArchiveLoader, GA_RAW(loader))(lbl_8024CD58, arg);

            if (n != NULL) {
                n->next = 0;
                if (prev != NULL) DP_SET(prev->next, n);
                HSD_ArchiveLoadDepends(n, list, loader, arg);
            }
        }
    }
}

/* HSD_ArchiveResolveReference: por cada archivo de la cadena de ar y cada externo «archivo:símbolo», busca en la lista
 * (sin lista, desde ar) TODOS los archivos con ese nombre; la dirección es la del símbolo público (0 si no está) o, sin
 * símbolo, el principio de los datos; enlaza los usos del externo (lista encadenada por la propia palabra desde el
 * desplazamiento del externo con el mismo nombre completo, mientras quede dentro de los datos; −1 acaba), como
 * HSD_ArchiveLocateExtern. */
void HSD_ArchiveResolveReference(HSD_Archive* ar, HSD_Archive* list) {
    if (list == NULL) list = ar;
    for (; ar != NULL; ar = DP(HSD_Archive, ar->next)) {
        u32 i;

        for (i = 0; i < ar->header.nb_extern; i++) {
            char* name = archive_ext_name(ar, i);
            char* sym;
            HSD_Archive* a;

            if (name == NULL) continue;
            strcpy(lbl_8024D158, name);
            sym = strchr(lbl_8024D158, ':');
            if (sym != NULL) *sym++ = 0;
            for (a = list; a != NULL; a = DP(HSD_Archive, a->next)) {
                u32 addr, off, k;

                if (strcmp(DP(char, a->name), lbl_8024D158) != 0) continue;
                if (sym != NULL) {
                    addr = 0;
                    for (k = 0; k < a->header.nb_public; k++) {
                        if (strcmp(GP_RAW(char, a->symbols + DP(HSD_ArchiveSym, a->pub)[k].name), sym) == 0) {
                            addr = a->data + DP(HSD_ArchiveSym, a->pub)[k].offset;
                            break;
                        }
                    }
                } else {
                    addr = a->data;
                }
                off = 0xFFFFFFFF;
                for (k = 0; k < ar->header.nb_extern; k++) {
                    if (strcmp(name, GP_RAW(char, ar->symbols + DP(HSD_ArchiveSym, ar->ext)[k].name)) == 0) {
                        off = DP(HSD_ArchiveSym, ar->ext)[k].offset;
                        break;
                    }
                }
                while (off != 0xFFFFFFFF && off < ar->header.data_size) {
                    gu32* w = DP(gu32, ar->data + off); /* lwzx/stwx: direcciones en 32 bits */
                    u32 next = w->v;

                    w->v = addr;
                    off = next;
                }
            }
        }
    }
}
#endif
