/* RKO (02/10/26 14:12) — T5.47: sysdolphin/baselib/texp.c (0x801CF17C-0x801D2334, G4NJDA; decomp propio desde el asm de GNT4 — KAR no se copia): expresiones TEV de HSD (TExp: tipos, referencias, liberar, Tev/Cnst/ColorOp/AlphaOp/ColorIn/AlphaIn/Order), asignación de registros y constantes, conversión a descriptores TEV, HSD_TExpSetReg, HSD_TExpSetupTev y HSD_TExpCompile. En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GXPixModeSync();
void GXSetTevColor();
void GXSetTevKColor();
void HSD_Index2TevStage();
void HSD_Panic();
void HSD_SetupTevStage();
void HSD_StateAssignTev();
void HSD_StateInvalidate();
void HSD_TExpMakeDag();
void HSD_TExpSchedule();
void HSD_TExpSimplify();
void HSD_TExpSimplify2();
void __assert();
void _restgpr_23();
void _restgpr_24();
void _restgpr_25();
void _restgpr_26();
void _restgpr_27();
void _savegpr_23();
void _savegpr_24();
void _savegpr_25();
void _savegpr_26();
void _savegpr_27();
void hsdAllocMemPiece();
void hsdFreeMemPiece();
extern u8 jumptable_8021B430[];
extern u8 jumptable_8021B4D0[];
extern u8 lbl_8021B2D0[];
extern u8 lbl_8021B2DC[];
extern u8 lbl_8021B2F8[];
extern u8 lbl_8021B4EC[];
extern u8 lbl_8021B4FC[];
extern u8 lbl_8021B50C[];
extern u8 lbl_8021B51C[];
extern u8 lbl_8021B55C[];
extern u8 lbl_8021B56C[];
extern u8 lbl_8021B5AC[];
extern u8 lbl_80276F30[7];
extern u8 lbl_80276F38[5];
extern u8 lbl_80276F40[2];
extern u8 lbl_80276F44[5];
extern u8 lbl_80276F4C[8];
extern const gf32 lbl_8027C2B8;
extern const gf64 lbl_8027C2C0;
void memset();
void HSD_TExpGetType();
void HSD_TExpRef();
void HSD_TExpUnref();
void HSD_TExpFreeList();
void HSD_TExpTev();
void HSD_TExpCnst();
void HSD_TExpColorOp();
void HSD_TExpAlphaOp();
void HSD_TExpColorInSub();
void HSD_TExpColorIn();
void HSD_TExpAlphaInSub();
void HSD_TExpAlphaIn();
void HSD_TExpOrder();
void AssignColorReg();
void AssignColorKonst();
void AssignAlphaKonst();
void TExpAssignReg();
void TExp2TevDesc();
void HSD_TExpSetReg();
void HSD_TExpSetupTev();
void HSD_TExpCompile();
void HSD_TExpFreeTevDesc();

asm void HSD_TExpGetType() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_801CF18C
    li r3, 0x0
    blr
lbl_801CF18C:
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    bne lbl_801CF1A0
    li r3, 0x2
    blr
lbl_801CF1A0:
    cmplwi r0, 0xfffe
    bne lbl_801CF1B0
    li r3, 0x3
    blr
lbl_801CF1B0:
    lwz r3, 0x0(r3)
    blr
}

asm void HSD_TExpRef() {
    nofralloc
    cmplwi r3, 0x0
    bne lbl_801CF1C8
    li r0, 0x0
    b lbl_801CF1F0
lbl_801CF1C8:
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    bne lbl_801CF1DC
    li r0, 0x2
    b lbl_801CF1F0
lbl_801CF1DC:
    cmplwi r0, 0xfffe
    bne lbl_801CF1EC
    li r0, 0x3
    b lbl_801CF1F0
lbl_801CF1EC:
    lwz r0, 0x0(r3)
lbl_801CF1F0:
    cmpwi r0, 0x4
    beq lbl_801CF230
    bgelr
    cmpwi r0, 0x1
    bnelr
    clrlwi r0, r4, 24
    cmplwi r0, 0x1
    bne lbl_801CF220
    lwz r4, 0x8(r3)
    addi r0, r4, 0x1
    stw r0, 0x8(r3)
    blr
lbl_801CF220:
    lwz r4, 0x14(r3)
    addi r0, r4, 0x1
    stw r0, 0x14(r3)
    blr
lbl_801CF230:
    lbz r4, 0x10(r3)
    addi r0, r4, 0x1
    stb r0, 0x10(r3)
    blr
}

asm void HSD_TExpUnref() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r11, r1, 0x20
    bl _savegpr_26
    cmplwi r3, 0x0
    bne lbl_801CF264
    li r0, 0x0
    b lbl_801CF28C
lbl_801CF264:
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    bne lbl_801CF278
    li r0, 0x2
    b lbl_801CF28C
lbl_801CF278:
    cmplwi r0, 0xfffe
    bne lbl_801CF288
    li r0, 0x3
    b lbl_801CF28C
lbl_801CF288:
    lwz r0, 0x0(r3)
lbl_801CF28C:
    cmpwi r0, 0x4
    beq lbl_801CF790
    bge lbl_801CF7A4
    cmpwi r0, 0x1
    beq lbl_801CF2A4
    b lbl_801CF7A4
lbl_801CF2A4:
    clrlwi r0, r4, 24
    cmplwi r0, 0x1
    bne lbl_801CF2C8
    lwz r4, 0x8(r3)
    cmpwi r4, 0x0
    beq lbl_801CF2DC
    subi r0, r4, 0x1
    stw r0, 0x8(r3)
    b lbl_801CF2DC
lbl_801CF2C8:
    lwz r4, 0x14(r3)
    cmpwi r4, 0x0
    beq lbl_801CF2DC
    subi r0, r4, 0x1
    stw r0, 0x14(r3)
lbl_801CF2DC:
    lwz r0, 0x8(r3)
    cmpwi r0, 0x0
    bne lbl_801CF7A4
    lwz r0, 0x14(r3)
    cmpwi r0, 0x0
    bne lbl_801CF7A4
    li r28, 0x0
    mr r29, r3
lbl_801CF2FC:
    lwz r30, 0x28(r29)
    lbz r3, 0x25(r29)
    cmplwi r30, 0x0
    bne lbl_801CF314
    li r0, 0x0
    b lbl_801CF33C
lbl_801CF314:
    addis r0, r30, 0x1
    cmplwi r0, 0xffff
    bne lbl_801CF328
    li r0, 0x2
    b lbl_801CF33C
lbl_801CF328:
    cmplwi r0, 0xfffe
    bne lbl_801CF338
    li r0, 0x3
    b lbl_801CF33C
lbl_801CF338:
    lwz r0, 0x0(r30)
lbl_801CF33C:
    cmpwi r0, 0x4
    beq lbl_801CF528
    bge lbl_801CF53C
    cmpwi r0, 0x1
    beq lbl_801CF354
    b lbl_801CF53C
lbl_801CF354:
    cmplwi r3, 0x1
    bne lbl_801CF374
    lwz r3, 0x8(r30)
    cmpwi r3, 0x0
    beq lbl_801CF388
    subi r0, r3, 0x1
    stw r0, 0x8(r30)
    b lbl_801CF388
lbl_801CF374:
    lwz r3, 0x14(r30)
    cmpwi r3, 0x0
    beq lbl_801CF388
    subi r0, r3, 0x1
    stw r0, 0x14(r30)
lbl_801CF388:
    lwz r0, 0x8(r30)
    cmpwi r0, 0x0
    bne lbl_801CF53C
    lwz r0, 0x14(r30)
    cmpwi r0, 0x0
    bne lbl_801CF53C
    li r31, 0x0
lbl_801CF3A4:
    lwz r26, 0x28(r30)
    lbz r27, 0x25(r30)
    mr r3, r26
    bl HSD_TExpGetType
    cmpwi r3, 0x4
    beq lbl_801CF448
    bge lbl_801CF45C
    cmpwi r3, 0x1
    beq lbl_801CF3CC
    b lbl_801CF45C
lbl_801CF3CC:
    cmplwi r27, 0x1
    bne lbl_801CF3EC
    lwz r3, 0x8(r26)
    cmpwi r3, 0x0
    beq lbl_801CF400
    subi r0, r3, 0x1
    stw r0, 0x8(r26)
    b lbl_801CF400
lbl_801CF3EC:
    lwz r3, 0x14(r26)
    cmpwi r3, 0x0
    beq lbl_801CF400
    subi r0, r3, 0x1
    stw r0, 0x14(r26)
lbl_801CF400:
    lwz r0, 0x8(r26)
    cmpwi r0, 0x0
    bne lbl_801CF45C
    lwz r0, 0x14(r26)
    cmpwi r0, 0x0
    bne lbl_801CF45C
    li r27, 0x0
lbl_801CF41C:
    lwz r3, 0x28(r26)
    lbz r4, 0x25(r26)
    bl HSD_TExpUnref
    lwz r3, 0x48(r26)
    lbz r4, 0x45(r26)
    bl HSD_TExpUnref
    addi r27, r27, 0x1
    addi r26, r26, 0x8
    cmpwi r27, 0x4
    blt lbl_801CF41C
    b lbl_801CF45C
lbl_801CF448:
    lbz r3, 0x10(r26)
    cmplwi r3, 0x0
    beq lbl_801CF45C
    subi r0, r3, 0x1
    stb r0, 0x10(r26)
lbl_801CF45C:
    lwz r26, 0x48(r30)
    lbz r27, 0x45(r30)
    mr r3, r26
    bl HSD_TExpGetType
    cmpwi r3, 0x4
    beq lbl_801CF500
    bge lbl_801CF514
    cmpwi r3, 0x1
    beq lbl_801CF484
    b lbl_801CF514
lbl_801CF484:
    cmplwi r27, 0x1
    bne lbl_801CF4A4
    lwz r3, 0x8(r26)
    cmpwi r3, 0x0
    beq lbl_801CF4B8
    subi r0, r3, 0x1
    stw r0, 0x8(r26)
    b lbl_801CF4B8
lbl_801CF4A4:
    lwz r3, 0x14(r26)
    cmpwi r3, 0x0
    beq lbl_801CF4B8
    subi r0, r3, 0x1
    stw r0, 0x14(r26)
lbl_801CF4B8:
    lwz r0, 0x8(r26)
    cmpwi r0, 0x0
    bne lbl_801CF514
    lwz r0, 0x14(r26)
    cmpwi r0, 0x0
    bne lbl_801CF514
    li r27, 0x0
lbl_801CF4D4:
    lwz r3, 0x28(r26)
    lbz r4, 0x25(r26)
    bl HSD_TExpUnref
    lwz r3, 0x48(r26)
    lbz r4, 0x45(r26)
    bl HSD_TExpUnref
    addi r27, r27, 0x1
    addi r26, r26, 0x8
    cmpwi r27, 0x4
    blt lbl_801CF4D4
    b lbl_801CF514
lbl_801CF500:
    lbz r3, 0x10(r26)
    cmplwi r3, 0x0
    beq lbl_801CF514
    subi r0, r3, 0x1
    stb r0, 0x10(r26)
lbl_801CF514:
    addi r31, r31, 0x1
    addi r30, r30, 0x8
    cmpwi r31, 0x4
    blt lbl_801CF3A4
    b lbl_801CF53C
lbl_801CF528:
    lbz r3, 0x10(r30)
    cmplwi r3, 0x0
    beq lbl_801CF53C
    subi r0, r3, 0x1
    stb r0, 0x10(r30)
lbl_801CF53C:
    lwz r30, 0x48(r29)
    lbz r3, 0x45(r29)
    cmplwi r30, 0x0
    bne lbl_801CF554
    li r0, 0x0
    b lbl_801CF57C
lbl_801CF554:
    addis r0, r30, 0x1
    cmplwi r0, 0xffff
    bne lbl_801CF568
    li r0, 0x2
    b lbl_801CF57C
lbl_801CF568:
    cmplwi r0, 0xfffe
    bne lbl_801CF578
    li r0, 0x3
    b lbl_801CF57C
lbl_801CF578:
    lwz r0, 0x0(r30)
lbl_801CF57C:
    cmpwi r0, 0x4
    beq lbl_801CF768
    bge lbl_801CF77C
    cmpwi r0, 0x1
    beq lbl_801CF594
    b lbl_801CF77C
lbl_801CF594:
    cmplwi r3, 0x1
    bne lbl_801CF5B4
    lwz r3, 0x8(r30)
    cmpwi r3, 0x0
    beq lbl_801CF5C8
    subi r0, r3, 0x1
    stw r0, 0x8(r30)
    b lbl_801CF5C8
lbl_801CF5B4:
    lwz r3, 0x14(r30)
    cmpwi r3, 0x0
    beq lbl_801CF5C8
    subi r0, r3, 0x1
    stw r0, 0x14(r30)
lbl_801CF5C8:
    lwz r0, 0x8(r30)
    cmpwi r0, 0x0
    bne lbl_801CF77C
    lwz r0, 0x14(r30)
    cmpwi r0, 0x0
    bne lbl_801CF77C
    li r31, 0x0
lbl_801CF5E4:
    lwz r26, 0x28(r30)
    lbz r27, 0x25(r30)
    mr r3, r26
    bl HSD_TExpGetType
    cmpwi r3, 0x4
    beq lbl_801CF688
    bge lbl_801CF69C
    cmpwi r3, 0x1
    beq lbl_801CF60C
    b lbl_801CF69C
lbl_801CF60C:
    cmplwi r27, 0x1
    bne lbl_801CF62C
    lwz r3, 0x8(r26)
    cmpwi r3, 0x0
    beq lbl_801CF640
    subi r0, r3, 0x1
    stw r0, 0x8(r26)
    b lbl_801CF640
lbl_801CF62C:
    lwz r3, 0x14(r26)
    cmpwi r3, 0x0
    beq lbl_801CF640
    subi r0, r3, 0x1
    stw r0, 0x14(r26)
lbl_801CF640:
    lwz r0, 0x8(r26)
    cmpwi r0, 0x0
    bne lbl_801CF69C
    lwz r0, 0x14(r26)
    cmpwi r0, 0x0
    bne lbl_801CF69C
    li r27, 0x0
lbl_801CF65C:
    lwz r3, 0x28(r26)
    lbz r4, 0x25(r26)
    bl HSD_TExpUnref
    lwz r3, 0x48(r26)
    lbz r4, 0x45(r26)
    bl HSD_TExpUnref
    addi r27, r27, 0x1
    addi r26, r26, 0x8
    cmpwi r27, 0x4
    blt lbl_801CF65C
    b lbl_801CF69C
lbl_801CF688:
    lbz r3, 0x10(r26)
    cmplwi r3, 0x0
    beq lbl_801CF69C
    subi r0, r3, 0x1
    stb r0, 0x10(r26)
lbl_801CF69C:
    lwz r26, 0x48(r30)
    lbz r27, 0x45(r30)
    mr r3, r26
    bl HSD_TExpGetType
    cmpwi r3, 0x4
    beq lbl_801CF740
    bge lbl_801CF754
    cmpwi r3, 0x1
    beq lbl_801CF6C4
    b lbl_801CF754
lbl_801CF6C4:
    cmplwi r27, 0x1
    bne lbl_801CF6E4
    lwz r3, 0x8(r26)
    cmpwi r3, 0x0
    beq lbl_801CF6F8
    subi r0, r3, 0x1
    stw r0, 0x8(r26)
    b lbl_801CF6F8
lbl_801CF6E4:
    lwz r3, 0x14(r26)
    cmpwi r3, 0x0
    beq lbl_801CF6F8
    subi r0, r3, 0x1
    stw r0, 0x14(r26)
lbl_801CF6F8:
    lwz r0, 0x8(r26)
    cmpwi r0, 0x0
    bne lbl_801CF754
    lwz r0, 0x14(r26)
    cmpwi r0, 0x0
    bne lbl_801CF754
    li r27, 0x0
lbl_801CF714:
    lwz r3, 0x28(r26)
    lbz r4, 0x25(r26)
    bl HSD_TExpUnref
    lwz r3, 0x48(r26)
    lbz r4, 0x45(r26)
    bl HSD_TExpUnref
    addi r27, r27, 0x1
    addi r26, r26, 0x8
    cmpwi r27, 0x4
    blt lbl_801CF714
    b lbl_801CF754
lbl_801CF740:
    lbz r3, 0x10(r26)
    cmplwi r3, 0x0
    beq lbl_801CF754
    subi r0, r3, 0x1
    stb r0, 0x10(r26)
lbl_801CF754:
    addi r31, r31, 0x1
    addi r30, r30, 0x8
    cmpwi r31, 0x4
    blt lbl_801CF5E4
    b lbl_801CF77C
lbl_801CF768:
    lbz r3, 0x10(r30)
    cmplwi r3, 0x0
    beq lbl_801CF77C
    subi r0, r3, 0x1
    stb r0, 0x10(r30)
lbl_801CF77C:
    addi r28, r28, 0x1
    addi r29, r29, 0x8
    cmpwi r28, 0x4
    blt lbl_801CF2FC
    b lbl_801CF7A4
lbl_801CF790:
    lbz r4, 0x10(r3)
    cmplwi r4, 0x0
    beq lbl_801CF7A4
    subi r0, r4, 0x1
    stb r0, 0x10(r3)
lbl_801CF7A4:
    addi r11, r1, 0x20
    bl _restgpr_26
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_TExpFreeList() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmpwi r5, 0x0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    addi r31, r1, 0x8
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    stw r3, 0x8(r1)
    beq lbl_801CF914
    b lbl_801CF904
lbl_801CF7EC:
    cmpwi r30, 0x7
    beq lbl_801CF800
    lwz r0, 0x0(r3)
    cmpw r30, r0
    bne lbl_801CF8FC
lbl_801CF800:
    lwz r4, 0x0(r3)
    cmpwi r4, 0x4
    beq lbl_801CF884
    bge lbl_801CF8EC
    cmpwi r4, 0x1
    beq lbl_801CF81C
    b lbl_801CF8EC
lbl_801CF81C:
    cmplwi r3, 0x0
    lwz r29, 0x4(r3)
    bne lbl_801CF830
    li r4, 0x0
    b lbl_801CF850
lbl_801CF830:
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    bne lbl_801CF844
    li r4, 0x2
    b lbl_801CF850
lbl_801CF844:
    cmplwi r0, 0xfffe
    bne lbl_801CF850
    li r4, 0x3
lbl_801CF850:
    cmpwi r4, 0x4
    beq lbl_801CF874
    bge lbl_801CF87C
    cmpwi r4, 0x1
    beq lbl_801CF868
    b lbl_801CF87C
lbl_801CF868:
    li r4, 0x6c
    bl hsdFreeMemPiece
    b lbl_801CF87C
lbl_801CF874:
    li r4, 0x14
    bl hsdFreeMemPiece
lbl_801CF87C:
    stw r29, 0x0(r31)
    b lbl_801CF904
lbl_801CF884:
    cmplwi r3, 0x0
    lwz r29, 0x4(r3)
    bne lbl_801CF898
    li r4, 0x0
    b lbl_801CF8B8
lbl_801CF898:
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    bne lbl_801CF8AC
    li r4, 0x2
    b lbl_801CF8B8
lbl_801CF8AC:
    cmplwi r0, 0xfffe
    bne lbl_801CF8B8
    li r4, 0x3
lbl_801CF8B8:
    cmpwi r4, 0x4
    beq lbl_801CF8DC
    bge lbl_801CF8E4
    cmpwi r4, 0x1
    beq lbl_801CF8D0
    b lbl_801CF8E4
lbl_801CF8D0:
    li r4, 0x6c
    bl hsdFreeMemPiece
    b lbl_801CF8E4
lbl_801CF8DC:
    li r4, 0x14
    bl hsdFreeMemPiece
lbl_801CF8E4:
    stw r29, 0x0(r31)
    b lbl_801CF904
lbl_801CF8EC:
    la r3, lbl_80276F30(r13)
    li r4, 0xdc
    la r5, lbl_80276F40(r13)
    bl __assert
lbl_801CF8FC:
    lwz r3, 0x0(r31)
    addi r31, r3, 0x4
lbl_801CF904:
    lwz r3, 0x0(r31)
    cmplwi r3, 0x0
    bne lbl_801CF7EC
    b lbl_801CFABC
lbl_801CF914:
    cmpwi r30, 0x7
    beq lbl_801CF924
    cmpwi r30, 0x1
    bne lbl_801CFAB0
lbl_801CF924:
    lwz r29, 0x8(r1)
    b lbl_801CF968
lbl_801CF92C:
    lwz r0, 0x0(r29)
    cmpwi r0, 0x1
    beq lbl_801CF93C
    b lbl_801CF964
lbl_801CF93C:
    lwz r0, 0x8(r29)
    cmpwi r0, 0x0
    bne lbl_801CF964
    bne lbl_801CF964
    mr r3, r29
    li r4, 0x1
    bl HSD_TExpUnref
    mr r3, r29
    li r4, 0x5
    bl HSD_TExpUnref
lbl_801CF964:
    lwz r29, 0x4(r29)
lbl_801CF968:
    cmplwi r29, 0x0
    bne lbl_801CF92C
    b lbl_801CFAB0
lbl_801CF974:
    cmpwi r30, 0x7
    beq lbl_801CF988
    lwz r0, 0x0(r3)
    cmpw r30, r0
    bne lbl_801CFAA8
lbl_801CF988:
    lwz r4, 0x0(r3)
    cmpwi r4, 0x4
    beq lbl_801CFA24
    bge lbl_801CFA98
    cmpwi r4, 0x1
    beq lbl_801CF9A4
    b lbl_801CFA98
lbl_801CF9A4:
    lwz r0, 0x8(r3)
    cmpwi r0, 0x0
    bne lbl_801CFAA8
    lwz r0, 0x14(r3)
    cmpwi r0, 0x0
    bne lbl_801CFAA8
    cmplwi r3, 0x0
    lwz r29, 0x4(r3)
    bne lbl_801CF9D0
    li r4, 0x0
    b lbl_801CF9F0
lbl_801CF9D0:
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    bne lbl_801CF9E4
    li r4, 0x2
    b lbl_801CF9F0
lbl_801CF9E4:
    cmplwi r0, 0xfffe
    bne lbl_801CF9F0
    li r4, 0x3
lbl_801CF9F0:
    cmpwi r4, 0x4
    beq lbl_801CFA14
    bge lbl_801CFA1C
    cmpwi r4, 0x1
    beq lbl_801CFA08
    b lbl_801CFA1C
lbl_801CFA08:
    li r4, 0x6c
    bl hsdFreeMemPiece
    b lbl_801CFA1C
lbl_801CFA14:
    li r4, 0x14
    bl hsdFreeMemPiece
lbl_801CFA1C:
    stw r29, 0x0(r31)
    b lbl_801CFAB0
lbl_801CFA24:
    lbz r0, 0x10(r3)
    cmplwi r0, 0x0
    bne lbl_801CFAA8
    cmplwi r3, 0x0
    lwz r29, 0x4(r3)
    bne lbl_801CFA44
    li r4, 0x0
    b lbl_801CFA64
lbl_801CFA44:
    addis r0, r3, 0x1
    cmplwi r0, 0xffff
    bne lbl_801CFA58
    li r4, 0x2
    b lbl_801CFA64
lbl_801CFA58:
    cmplwi r0, 0xfffe
    bne lbl_801CFA64
    li r4, 0x3
lbl_801CFA64:
    cmpwi r4, 0x4
    beq lbl_801CFA88
    bge lbl_801CFA90
    cmpwi r4, 0x1
    beq lbl_801CFA7C
    b lbl_801CFA90
lbl_801CFA7C:
    li r4, 0x6c
    bl hsdFreeMemPiece
    b lbl_801CFA90
lbl_801CFA88:
    li r4, 0x14
    bl hsdFreeMemPiece
lbl_801CFA90:
    stw r29, 0x0(r31)
    b lbl_801CFAB0
lbl_801CFA98:
    la r3, lbl_80276F30(r13)
    li r4, 0x10c
    la r5, lbl_80276F40(r13)
    bl __assert
lbl_801CFAA8:
    lwz r3, 0x0(r31)
    addi r31, r3, 0x4
lbl_801CFAB0:
    lwz r3, 0x0(r31)
    cmplwi r3, 0x0
    bne lbl_801CF974
lbl_801CFABC:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r3, 0x8(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_TExpTev() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    stw r30, 0x8(r1)
    mr. r30, r3
    bne lbl_801CFB0C
    lis r4, lbl_8021B2D0@ha
    la r3, lbl_80276F30(r13)
    addi r5, r4, lbl_8021B2D0@l
    li r4, 0x127
    bl __assert
lbl_801CFB0C:
    li r3, 0x6c
    bl hsdAllocMemPiece
    mr. r31, r3
    bne lbl_801CFB2C
    la r3, lbl_80276F30(r13)
    li r4, 0x3f
    la r5, lbl_80276F38(r13)
    bl __assert
lbl_801CFB2C:
    mr r3, r31
    li r4, 0xff
    li r5, 0x6c
    bl memset
    li r3, 0x1
    li r0, 0x0
    stw r3, 0x0(r31)
    mr r3, r31
    lwz r4, 0x0(r30)
    stw r4, 0x4(r31)
    stw r31, 0x0(r30)
    stw r0, 0x8(r31)
    stw r0, 0x14(r31)
    stw r0, 0x64(r31)
    stw r0, 0x28(r31)
    stw r0, 0x48(r31)
    stw r0, 0x30(r31)
    stw r0, 0x50(r31)
    stw r0, 0x38(r31)
    stw r0, 0x58(r31)
    stw r0, 0x40(r31)
    stw r0, 0x60(r31)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_TExpCnst() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r11, r1, 0x20
    bl _savegpr_27
    mr. r30, r6
    mr r27, r3
    mr r28, r4
    mr r29, r5
    bne lbl_801CFBD8
    lis r4, lbl_8021B2D0@ha
    la r3, lbl_80276F30(r13)
    addi r5, r4, lbl_8021B2D0@l
    li r4, 0x16a
    bl __assert
lbl_801CFBD8:
    lwz r31, 0x0(r30)
    b lbl_801CFC30
lbl_801CFBE0:
    lwz r0, 0x0(r31)
    cmpwi r0, 0x4
    bne lbl_801CFC2C
    lwz r0, 0x8(r31)
    cmplw r0, r27
    bne lbl_801CFC2C
    lbz r0, 0xc(r31)
    cmpw r0, r28
    bne lbl_801CFC2C
    lbz r0, 0xd(r31)
    cmpw r0, r29
    beq lbl_801CFC24
    lis r4, lbl_8021B2DC@ha
    la r3, lbl_80276F30(r13)
    addi r5, r4, lbl_8021B2DC@l
    li r4, 0x171
    bl __assert
lbl_801CFC24:
    mr r3, r31
    b lbl_801CFCA4
lbl_801CFC2C:
    lwz r31, 0x4(r31)
lbl_801CFC30:
    cmplwi r31, 0x0
    bne lbl_801CFBE0
    cmpwi r28, 0x7
    bne lbl_801CFC48
    li r3, 0x0
    b lbl_801CFCA4
lbl_801CFC48:
    li r3, 0x14
    bl hsdAllocMemPiece
    mr. r31, r3
    bne lbl_801CFC68
    la r3, lbl_80276F30(r13)
    li r4, 0x47
    la r5, lbl_80276F38(r13)
    bl __assert
lbl_801CFC68:
    li r0, 0x4
    li r4, 0x0
    stw r0, 0x0(r31)
    li r0, 0xff
    mr r3, r31
    lwz r5, 0x0(r30)
    stw r5, 0x4(r31)
    stw r31, 0x0(r30)
    stb r4, 0x10(r31)
    stw r27, 0x8(r31)
    stb r28, 0xc(r31)
    stb r29, 0xd(r31)
    stb r0, 0xe(r31)
    stb r0, 0xf(r31)
    stb r4, 0x11(r31)
lbl_801CFCA4:
    addi r11, r1, 0x20
    bl _restgpr_27
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_TExpColorOp() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r11, r1, 0x20
    bl _savegpr_27
    mr. r27, r3
    mr r28, r4
    mr r29, r5
    mr r30, r6
    mr r31, r7
    bne lbl_801CFCF8
    la r3, lbl_80276F30(r13)
    li r4, 0x19a
    la r5, lbl_80276F38(r13)
    bl __assert
lbl_801CFCF8:
    cmplwi r27, 0x0
    bne lbl_801CFD08
    li r0, 0x0
    b lbl_801CFD30
lbl_801CFD08:
    addis r0, r27, 0x1
    cmplwi r0, 0xffff
    bne lbl_801CFD1C
    li r0, 0x2
    b lbl_801CFD30
lbl_801CFD1C:
    cmplwi r0, 0xfffe
    bne lbl_801CFD2C
    li r0, 0x3
    b lbl_801CFD30
lbl_801CFD2C:
    lwz r0, 0x0(r27)
lbl_801CFD30:
    cmpwi r0, 0x1
    beq lbl_801CFD4C
    lis r4, lbl_8021B2F8@ha
    la r3, lbl_80276F30(r13)
    addi r5, r4, lbl_8021B2F8@l
    li r4, 0x19b
    bl __assert
lbl_801CFD4C:
    clrlwi r3, r31, 24
    stb r28, 0xd(r27)
    neg r0, r3
    cmpwi r28, 0x0
    or r0, r0, r3
    srwi r0, r0, 31
    stb r0, 0xe(r27)
    beq lbl_801CFD74
    cmpwi r28, 0x1
    bne lbl_801CFD80
lbl_801CFD74:
    stb r29, 0xf(r27)
    stb r30, 0x10(r27)
    b lbl_801CFD8C
lbl_801CFD80:
    li r0, 0x0
    stb r0, 0xf(r27)
    stb r0, 0x10(r27)
lbl_801CFD8C:
    addi r11, r1, 0x20
    bl _restgpr_27
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_TExpAlphaOp() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r11, r1, 0x20
    bl _savegpr_27
    mr. r27, r3
    mr r28, r4
    mr r29, r5
    mr r30, r6
    mr r31, r7
    bne lbl_801CFDE0
    la r3, lbl_80276F30(r13)
    li r4, 0x1b4
    la r5, lbl_80276F38(r13)
    bl __assert
lbl_801CFDE0:
    cmplwi r27, 0x0
    bne lbl_801CFDF0
    li r0, 0x0
    b lbl_801CFE18
lbl_801CFDF0:
    addis r0, r27, 0x1
    cmplwi r0, 0xffff
    bne lbl_801CFE04
    li r0, 0x2
    b lbl_801CFE18
lbl_801CFE04:
    cmplwi r0, 0xfffe
    bne lbl_801CFE14
    li r0, 0x3
    b lbl_801CFE18
lbl_801CFE14:
    lwz r0, 0x0(r27)
lbl_801CFE18:
    cmpwi r0, 0x1
    beq lbl_801CFE34
    lis r4, lbl_8021B2F8@ha
    la r3, lbl_80276F30(r13)
    addi r5, r4, lbl_8021B2F8@l
    li r4, 0x1b5
    bl __assert
lbl_801CFE34:
    clrlwi r3, r31, 24
    stb r28, 0x19(r27)
    neg r0, r3
    cmpwi r28, 0x0
    or r0, r0, r3
    srwi r0, r0, 31
    stb r0, 0x1a(r27)
    beq lbl_801CFE5C
    cmpwi r28, 0x1
    bne lbl_801CFE68
lbl_801CFE5C:
    stb r29, 0x1b(r27)
    stb r30, 0x1c(r27)
    b lbl_801CFE74
lbl_801CFE68:
    li r0, 0x0
    stb r0, 0x1b(r27)
    stb r0, 0x1c(r27)
lbl_801CFE74:
    addi r11, r1, 0x20
    bl _restgpr_27
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_TExpColorInSub() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_24
    mr r27, r6
    mr r24, r3
    slwi r6, r6, 3
    mr. r26, r5
    add r30, r24, r6
    lis r5, lbl_8021B2D0@ha
    lwz r3, 0x24(r30)
    mr r25, r4
    lwz r0, 0x28(r30)
    addi r31, r5, lbl_8021B2D0@l
    stw r3, 0x8(r1)
    stw r0, 0xc(r1)
    bne lbl_801CFEDC
    li r0, 0x0
    b lbl_801CFF04
lbl_801CFEDC:
    addis r0, r26, 0x1
    cmplwi r0, 0xffff
    bne lbl_801CFEF0
    li r0, 0x2
    b lbl_801CFF04
lbl_801CFEF0:
    cmplwi r0, 0xfffe
    bne lbl_801CFF00
    li r0, 0x3
    b lbl_801CFF04
lbl_801CFF00:
    lwz r0, 0x0(r26)
lbl_801CFF04:
    stb r0, 0x24(r30)
    add r29, r24, r6
    cmpwi r25, 0xc
    li r0, 0xff
    stb r25, 0x25(r29)
    stw r26, 0x28(r29)
    stb r0, 0x26(r29)
    beq lbl_801CFF80
    bge lbl_801CFF40
    cmpwi r25, 0x8
    beq lbl_801CFF64
    bge lbl_801CFF9C
    cmpwi r25, 0x7
    bge lbl_801CFF4C
    b lbl_801D0044
lbl_801CFF40:
    cmpwi r25, 0x10
    bge lbl_801D0044
    b lbl_801CFF9C
lbl_801CFF4C:
    li r3, 0xf
    li r0, 0x0
    stb r3, 0x26(r29)
    stb r0, 0x24(r30)
    stw r0, 0x28(r29)
    b lbl_801D0420
lbl_801CFF64:
    li r0, 0xc
    li r3, 0x5
    stb r0, 0x26(r29)
    li r0, 0x0
    stb r3, 0x24(r30)
    stw r0, 0x28(r29)
    b lbl_801D0420
lbl_801CFF80:
    li r0, 0xd
    li r3, 0x5
    stb r0, 0x26(r29)
    li r0, 0x0
    stb r3, 0x24(r30)
    stw r0, 0x28(r29)
    b lbl_801D0420
lbl_801CFF9C:
    subi r0, r25, 0x9
    li r3, 0xe
    cmplwi r0, 0x6
    stb r3, 0x26(r29)
    bgt lbl_801CFFF8
    lis r3, jumptable_8021B430@ha
    slwi r0, r0, 2
    addi r3, r3, jumptable_8021B430@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    li r28, 0x7
    b lbl_801D0008
    li r28, 0x6
    b lbl_801D0008
    li r28, 0x5
    b lbl_801D0008
    li r28, 0x3
    b lbl_801D0008
    li r28, 0x2
    b lbl_801D0008
    li r28, 0x1
    b lbl_801D0008
lbl_801CFFF8:
    la r3, lbl_80276F30(r13)
    li r4, 0x1f4
    la r5, lbl_80276F40(r13)
    bl __assert
lbl_801D0008:
    lbz r3, 0x20(r24)
    cmplwi r3, 0xff
    bne lbl_801D001C
    stb r28, 0x20(r24)
    b lbl_801D0038
lbl_801D001C:
    clrlwi r0, r28, 24
    cmplw r3, r0
    bne lbl_801D0038
    addi r5, r31, 0x4c
    la r3, lbl_80276F30(r13)
    li r4, 0x1f9
    bl HSD_Panic
lbl_801D0038:
    li r0, 0x6
    stb r0, 0x24(r30)
    b lbl_801D0420
lbl_801D0044:
    lbz r0, 0x24(r30)
    cmpwi r0, 0x2
    beq lbl_801D0260
    bge lbl_801D0064
    cmpwi r0, 0x0
    beq lbl_801D0074
    bge lbl_801D0090
    b lbl_801D0410
lbl_801D0064:
    cmpwi r0, 0x4
    beq lbl_801D01C8
    bge lbl_801D0410
    b lbl_801D0338
lbl_801D0074:
    li r0, 0x0
    li r3, 0x7
    stb r0, 0x24(r30)
    li r0, 0xf
    stb r3, 0x25(r29)
    stb r0, 0x26(r29)
    b lbl_801D0420
lbl_801D0090:
    cmpwi r25, 0x1
    li r0, 0x0
    beq lbl_801D00A4
    cmpwi r25, 0x5
    bne lbl_801D00A8
lbl_801D00A4:
    li r0, 0x1
lbl_801D00A8:
    cmpwi r0, 0x0
    bne lbl_801D00C0
    addi r5, r31, 0x74
    la r3, lbl_80276F30(r13)
    li r4, 0x209
    bl __assert
lbl_801D00C0:
    cmpwi r27, 0x3
    li r3, 0x0
    beq lbl_801D00E0
    cmpwi r25, 0x1
    bne lbl_801D00E0
    lbz r0, 0xe(r26)
    cmplwi r0, 0x0
    beq lbl_801D00E4
lbl_801D00E0:
    li r3, 0x1
lbl_801D00E4:
    cmpwi r3, 0x0
    bne lbl_801D00FC
    addi r5, r31, 0x9c
    la r3, lbl_80276F30(r13)
    li r4, 0x20b
    bl __assert
lbl_801D00FC:
    cmpwi r27, 0x3
    li r3, 0x0
    beq lbl_801D011C
    cmpwi r25, 0x5
    bne lbl_801D011C
    lbz r0, 0x1a(r26)
    cmplwi r0, 0x0
    beq lbl_801D0120
lbl_801D011C:
    li r3, 0x1
lbl_801D0120:
    cmpwi r3, 0x0
    bne lbl_801D0138
    addi r5, r31, 0xd0
    la r3, lbl_80276F30(r13)
    li r4, 0x20c
    bl __assert
lbl_801D0138:
    lwz r4, 0x28(r29)
    lbz r3, 0x25(r29)
    cmplwi r4, 0x0
    bne lbl_801D0150
    li r0, 0x0
    b lbl_801D0178
lbl_801D0150:
    addis r0, r4, 0x1
    cmplwi r0, 0xffff
    bne lbl_801D0164
    li r0, 0x2
    b lbl_801D0178
lbl_801D0164:
    cmplwi r0, 0xfffe
    bne lbl_801D0174
    li r0, 0x3
    b lbl_801D0178
lbl_801D0174:
    lwz r0, 0x0(r4)
lbl_801D0178:
    cmpwi r0, 0x4
    beq lbl_801D01B8
    bge lbl_801D0420
    cmpwi r0, 0x1
    beq lbl_801D0190
    b lbl_801D0420
lbl_801D0190:
    cmplwi r3, 0x1
    bne lbl_801D01A8
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    b lbl_801D0420
lbl_801D01A8:
    lwz r3, 0x14(r4)
    addi r0, r3, 0x1
    stw r0, 0x14(r4)
    b lbl_801D0420
lbl_801D01B8:
    lbz r3, 0x10(r4)
    addi r0, r3, 0x1
    stb r0, 0x10(r4)
    b lbl_801D0420
lbl_801D01C8:
    lbz r0, 0xc(r26)
    stb r0, 0x25(r29)
    lwz r4, 0x28(r29)
    lbz r3, 0x25(r29)
    cmplwi r4, 0x0
    bne lbl_801D01E8
    li r0, 0x0
    b lbl_801D0210
lbl_801D01E8:
    addis r0, r4, 0x1
    cmplwi r0, 0xffff
    bne lbl_801D01FC
    li r0, 0x2
    b lbl_801D0210
lbl_801D01FC:
    cmplwi r0, 0xfffe
    bne lbl_801D020C
    li r0, 0x3
    b lbl_801D0210
lbl_801D020C:
    lwz r0, 0x0(r4)
lbl_801D0210:
    cmpwi r0, 0x4
    beq lbl_801D0250
    bge lbl_801D0420
    cmpwi r0, 0x1
    beq lbl_801D0228
    b lbl_801D0420
lbl_801D0228:
    cmplwi r3, 0x1
    bne lbl_801D0240
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    b lbl_801D0420
lbl_801D0240:
    lwz r3, 0x14(r4)
    addi r0, r3, 0x1
    stw r0, 0x14(r4)
    b lbl_801D0420
lbl_801D0250:
    lbz r3, 0x10(r4)
    addi r0, r3, 0x1
    stb r0, 0x10(r4)
    b lbl_801D0420
lbl_801D0260:
    cmpwi r25, 0x3
    li r26, 0xff
    beq lbl_801D02B0
    bge lbl_801D0280
    cmpwi r25, 0x1
    beq lbl_801D0290
    bge lbl_801D02A0
    b lbl_801D02DC
lbl_801D0280:
    cmpwi r25, 0x5
    beq lbl_801D02D0
    bge lbl_801D02DC
    b lbl_801D02C0
lbl_801D0290:
    li r0, 0x8
    li r26, 0x0
    stb r0, 0x26(r29)
    b lbl_801D02EC
lbl_801D02A0:
    li r0, 0x8
    li r26, 0x1
    stb r0, 0x26(r29)
    b lbl_801D02EC
lbl_801D02B0:
    li r0, 0x8
    li r26, 0x2
    stb r0, 0x26(r29)
    b lbl_801D02EC
lbl_801D02C0:
    li r0, 0x8
    li r26, 0x3
    stb r0, 0x26(r29)
    b lbl_801D02EC
lbl_801D02D0:
    li r0, 0x9
    stb r0, 0x26(r29)
    b lbl_801D02EC
lbl_801D02DC:
    la r3, lbl_80276F30(r13)
    li r4, 0x22f
    la r5, lbl_80276F40(r13)
    bl __assert
lbl_801D02EC:
    lbz r4, 0x1e(r24)
    cmplwi r4, 0xff
    bne lbl_801D0300
    stb r26, 0x1e(r24)
    b lbl_801D0420
lbl_801D0300:
    clrlwi r0, r26, 24
    li r3, 0x0
    cmplwi r0, 0xff
    beq lbl_801D0318
    cmplw r4, r0
    bne lbl_801D031C
lbl_801D0318:
    li r3, 0x1
lbl_801D031C:
    cmpwi r3, 0x0
    bne lbl_801D0420
    addi r5, r31, 0x100
    la r3, lbl_80276F30(r13)
    li r4, 0x234
    bl __assert
    b lbl_801D0420
lbl_801D0338:
    cmpwi r25, 0x3
    li r26, 0xff
    beq lbl_801D0388
    bge lbl_801D0358
    cmpwi r25, 0x1
    beq lbl_801D0368
    bge lbl_801D0378
    b lbl_801D03B4
lbl_801D0358:
    cmpwi r25, 0x5
    beq lbl_801D03A8
    bge lbl_801D03B4
    b lbl_801D0398
lbl_801D0368:
    li r0, 0xa
    li r26, 0x0
    stb r0, 0x26(r29)
    b lbl_801D03C4
lbl_801D0378:
    li r0, 0xa
    li r26, 0x1
    stb r0, 0x26(r29)
    b lbl_801D03C4
lbl_801D0388:
    li r0, 0xa
    li r26, 0x2
    stb r0, 0x26(r29)
    b lbl_801D03C4
lbl_801D0398:
    li r0, 0xa
    li r26, 0x3
    stb r0, 0x26(r29)
    b lbl_801D03C4
lbl_801D03A8:
    li r0, 0xb
    stb r0, 0x26(r29)
    b lbl_801D03C4
lbl_801D03B4:
    la r3, lbl_80276F30(r13)
    li r4, 0x25f
    la r5, lbl_80276F40(r13)
    bl __assert
lbl_801D03C4:
    lbz r4, 0x1f(r24)
    cmplwi r4, 0xff
    bne lbl_801D03D8
    stb r26, 0x1f(r24)
    b lbl_801D0420
lbl_801D03D8:
    clrlwi r0, r26, 24
    li r3, 0x0
    cmplwi r0, 0xff
    beq lbl_801D03F0
    cmplw r4, r0
    bne lbl_801D03F4
lbl_801D03F0:
    li r3, 0x1
lbl_801D03F4:
    cmpwi r3, 0x0
    bne lbl_801D0420
    addi r5, r31, 0x130
    la r3, lbl_80276F30(r13)
    li r4, 0x264
    bl __assert
    b lbl_801D0420
lbl_801D0410:
    la r3, lbl_80276F30(r13)
    li r4, 0x276
    la r5, lbl_80276F40(r13)
    bl __assert
lbl_801D0420:
    lwz r3, 0xc(r1)
    lbz r4, 0x9(r1)
    bl HSD_TExpUnref
    addi r11, r1, 0x30
    bl _restgpr_24
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void HSD_TExpColorIn() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_23
    mr. r23, r3
    lwz r31, 0x38(r1)
    mr r24, r4
    mr r25, r5
    mr r26, r6
    mr r27, r7
    mr r28, r8
    mr r29, r9
    mr r30, r10
    bne lbl_801D0490
    la r3, lbl_80276F30(r13)
    li r4, 0x2b5
    la r5, lbl_80276F38(r13)
    bl __assert
lbl_801D0490:
    cmplwi r23, 0x0
    bne lbl_801D04A0
    li r0, 0x0
    b lbl_801D04C8
lbl_801D04A0:
    addis r0, r23, 0x1
    cmplwi r0, 0xffff
    bne lbl_801D04B4
    li r0, 0x2
    b lbl_801D04C8
lbl_801D04B4:
    cmplwi r0, 0xfffe
    bne lbl_801D04C4
    li r0, 0x3
    b lbl_801D04C8
lbl_801D04C4:
    lwz r0, 0x0(r23)
lbl_801D04C8:
    cmpwi r0, 0x1
    beq lbl_801D04E4
    lis r4, lbl_8021B2F8@ha
    la r3, lbl_80276F30(r13)
    addi r5, r4, lbl_8021B2F8@l
    li r4, 0x2b6
    bl __assert
lbl_801D04E4:
    mr r3, r23
    mr r4, r24
    mr r5, r25
    li r6, 0x0
    bl HSD_TExpColorInSub
    mr r3, r23
    mr r4, r26
    mr r5, r27
    li r6, 0x1
    bl HSD_TExpColorInSub
    mr r3, r23
    mr r4, r28
    mr r5, r29
    li r6, 0x2
    bl HSD_TExpColorInSub
    mr r3, r23
    mr r4, r30
    mr r5, r31
    li r6, 0x3
    bl HSD_TExpColorInSub
    addi r11, r1, 0x30
    bl _restgpr_23
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void HSD_TExpAlphaInSub() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_27
    slwi r7, r6, 3
    mr r27, r6
    add r30, r3, r7
    mr. r29, r5
    lwz r5, 0x44(r30)
    lis r6, lbl_8021B2D0@ha
    lwz r0, 0x48(r30)
    addi r31, r6, lbl_8021B2D0@l
    stw r5, 0x8(r1)
    stb r4, 0x45(r30)
    stw r0, 0xc(r1)
    stw r29, 0x48(r30)
    bne lbl_801D059C
    li r0, 0x0
    b lbl_801D05C4
lbl_801D059C:
    addis r0, r29, 0x1
    cmplwi r0, 0xffff
    bne lbl_801D05B0
    li r0, 0x2
    b lbl_801D05C4
lbl_801D05B0:
    cmplwi r0, 0xfffe
    bne lbl_801D05C0
    li r0, 0x3
    b lbl_801D05C4
lbl_801D05C0:
    lwz r0, 0x0(r29)
lbl_801D05C4:
    stb r0, 0x44(r30)
    cmpwi r4, 0x7
    add r28, r3, r7
    li r0, 0xff
    stb r0, 0x46(r28)
    beq lbl_801D05EC
    blt lbl_801D06B0
    cmpwi r4, 0x10
    bge lbl_801D06B0
    b lbl_801D0604
lbl_801D05EC:
    li r3, 0x0
    li r0, 0x7
    stb r3, 0x44(r30)
    stb r0, 0x46(r28)
    stw r3, 0x48(r30)
    b lbl_801D0920
lbl_801D0604:
    li r5, 0x0
    subi r0, r4, 0x9
    stw r5, 0x48(r30)
    li r4, 0x6
    cmplwi r0, 0x6
    stb r4, 0x46(r28)
    bgt lbl_801D0670
    lis r4, jumptable_8021B4D0@ha
    slwi r0, r0, 2
    addi r4, r4, jumptable_8021B4D0@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    li r0, 0x7
    b lbl_801D0674
    li r0, 0x6
    b lbl_801D0674
    li r0, 0x5
    b lbl_801D0674
    li r0, 0x4
    b lbl_801D0674
    li r0, 0x3
    b lbl_801D0674
    li r0, 0x2
    b lbl_801D0674
    li r0, 0x1
    b lbl_801D0674
lbl_801D0670:
    li r0, 0x0
lbl_801D0674:
    lbz r4, 0x21(r3)
    cmplwi r4, 0xff
    bne lbl_801D0688
    stb r0, 0x21(r3)
    b lbl_801D06A4
lbl_801D0688:
    clrlwi r0, r0, 24
    cmplw r4, r0
    beq lbl_801D06A4
    addi r5, r31, 0x17c
    la r3, lbl_80276F30(r13)
    li r4, 0x2ee
    bl __assert
lbl_801D06A4:
    li r0, 0x6
    stb r0, 0x44(r30)
    b lbl_801D0920
lbl_801D06B0:
    lbz r0, 0x44(r30)
    cmpwi r0, 0x2
    beq lbl_801D08C8
    bge lbl_801D06D0
    cmpwi r0, 0x0
    beq lbl_801D06E0
    bge lbl_801D06FC
    b lbl_801D0910
lbl_801D06D0:
    cmpwi r0, 0x4
    beq lbl_801D07D8
    bge lbl_801D0910
    b lbl_801D08EC
lbl_801D06E0:
    li r3, 0x0
    li r0, 0x7
    stw r3, 0x48(r30)
    stb r3, 0x44(r30)
    stb r0, 0x45(r30)
    stb r0, 0x46(r28)
    b lbl_801D0920
lbl_801D06FC:
    cmpwi r4, 0x5
    beq lbl_801D0714
    addi r5, r31, 0x190
    la r3, lbl_80276F30(r13)
    li r4, 0x305
    bl __assert
lbl_801D0714:
    cmpwi r27, 0x3
    li r3, 0x0
    beq lbl_801D072C
    lbz r0, 0x1a(r29)
    cmplwi r0, 0x0
    beq lbl_801D0730
lbl_801D072C:
    li r3, 0x1
lbl_801D0730:
    cmpwi r3, 0x0
    bne lbl_801D0748
    addi r5, r31, 0x1a0
    la r3, lbl_80276F30(r13)
    li r4, 0x306
    bl __assert
lbl_801D0748:
    lwz r4, 0x48(r30)
    lbz r3, 0x45(r30)
    cmplwi r4, 0x0
    bne lbl_801D0760
    li r0, 0x0
    b lbl_801D0788
lbl_801D0760:
    addis r0, r4, 0x1
    cmplwi r0, 0xffff
    bne lbl_801D0774
    li r0, 0x2
    b lbl_801D0788
lbl_801D0774:
    cmplwi r0, 0xfffe
    bne lbl_801D0784
    li r0, 0x3
    b lbl_801D0788
lbl_801D0784:
    lwz r0, 0x0(r4)
lbl_801D0788:
    cmpwi r0, 0x4
    beq lbl_801D07C8
    bge lbl_801D0920
    cmpwi r0, 0x1
    beq lbl_801D07A0
    b lbl_801D0920
lbl_801D07A0:
    cmplwi r3, 0x1
    bne lbl_801D07B8
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    b lbl_801D0920
lbl_801D07B8:
    lwz r3, 0x14(r4)
    addi r0, r3, 0x1
    stw r0, 0x14(r4)
    b lbl_801D0920
lbl_801D07C8:
    lbz r3, 0x10(r4)
    addi r0, r3, 0x1
    stb r0, 0x10(r4)
    b lbl_801D0920
lbl_801D07D8:
    subi r3, r4, 0x5
    li r4, 0x1
    subfic r0, r3, 0x1
    orc r3, r4, r3
    srwi r0, r0, 1
    subf r0, r0, r3
    srwi. r0, r0, 31
    bne lbl_801D07FC
    li r4, 0x0
lbl_801D07FC:
    cmpwi r4, 0x0
    bne lbl_801D0814
    addi r5, r31, 0x1c0
    la r3, lbl_80276F30(r13)
    li r4, 0x30a
    bl __assert
lbl_801D0814:
    lbz r0, 0xc(r29)
    cmplwi r0, 0x6
    beq lbl_801D0830
    addi r5, r31, 0x1e4
    la r3, lbl_80276F30(r13)
    li r4, 0x30b
    bl __assert
lbl_801D0830:
    li r0, 0x6
    stb r0, 0x45(r30)
    lwz r4, 0x48(r30)
    lbz r3, 0x45(r30)
    cmplwi r4, 0x0
    bne lbl_801D0850
    li r0, 0x0
    b lbl_801D0878
lbl_801D0850:
    addis r0, r4, 0x1
    cmplwi r0, 0xffff
    bne lbl_801D0864
    li r0, 0x2
    b lbl_801D0878
lbl_801D0864:
    cmplwi r0, 0xfffe
    bne lbl_801D0874
    li r0, 0x3
    b lbl_801D0878
lbl_801D0874:
    lwz r0, 0x0(r4)
lbl_801D0878:
    cmpwi r0, 0x4
    beq lbl_801D08B8
    bge lbl_801D0920
    cmpwi r0, 0x1
    beq lbl_801D0890
    b lbl_801D0920
lbl_801D0890:
    cmplwi r3, 0x1
    bne lbl_801D08A8
    lwz r3, 0x8(r4)
    addi r0, r3, 0x1
    stw r0, 0x8(r4)
    b lbl_801D0920
lbl_801D08A8:
    lwz r3, 0x14(r4)
    addi r0, r3, 0x1
    stw r0, 0x14(r4)
    b lbl_801D0920
lbl_801D08B8:
    lbz r3, 0x10(r4)
    addi r0, r3, 0x1
    stb r0, 0x10(r4)
    b lbl_801D0920
lbl_801D08C8:
    cmpwi r4, 0x5
    beq lbl_801D08E0
    addi r5, r31, 0x190
    la r3, lbl_80276F30(r13)
    li r4, 0x310
    bl __assert
lbl_801D08E0:
    li r0, 0x4
    stb r0, 0x46(r28)
    b lbl_801D0920
lbl_801D08EC:
    cmpwi r4, 0x5
    beq lbl_801D0904
    addi r5, r31, 0x190
    la r3, lbl_80276F30(r13)
    li r4, 0x314
    bl __assert
lbl_801D0904:
    li r0, 0x5
    stb r0, 0x46(r28)
    b lbl_801D0920
lbl_801D0910:
    la r3, lbl_80276F30(r13)
    li r4, 0x318
    la r5, lbl_80276F40(r13)
    bl __assert
lbl_801D0920:
    lwz r3, 0xc(r1)
    lbz r4, 0x9(r1)
    bl HSD_TExpUnref
    addi r11, r1, 0x30
    bl _restgpr_27
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void HSD_TExpAlphaIn() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    addi r11, r1, 0x30
    bl _savegpr_23
    mr. r23, r3
    lwz r31, 0x38(r1)
    mr r24, r4
    mr r25, r5
    mr r26, r6
    mr r27, r7
    mr r28, r8
    mr r29, r9
    mr r30, r10
    bne lbl_801D0990
    la r3, lbl_80276F30(r13)
    li r4, 0x337
    la r5, lbl_80276F38(r13)
    bl __assert
lbl_801D0990:
    cmplwi r23, 0x0
    bne lbl_801D09A0
    li r0, 0x0
    b lbl_801D09C8
lbl_801D09A0:
    addis r0, r23, 0x1
    cmplwi r0, 0xffff
    bne lbl_801D09B4
    li r0, 0x2
    b lbl_801D09C8
lbl_801D09B4:
    cmplwi r0, 0xfffe
    bne lbl_801D09C4
    li r0, 0x3
    b lbl_801D09C8
lbl_801D09C4:
    lwz r0, 0x0(r23)
lbl_801D09C8:
    cmpwi r0, 0x1
    beq lbl_801D09E4
    lis r4, lbl_8021B2F8@ha
    la r3, lbl_80276F30(r13)
    addi r5, r4, lbl_8021B2F8@l
    li r4, 0x338
    bl __assert
lbl_801D09E4:
    mr r3, r23
    mr r4, r24
    mr r5, r25
    li r6, 0x0
    bl HSD_TExpAlphaInSub
    mr r3, r23
    mr r4, r26
    mr r5, r27
    li r6, 0x1
    bl HSD_TExpAlphaInSub
    mr r3, r23
    mr r4, r28
    mr r5, r29
    li r6, 0x2
    bl HSD_TExpAlphaInSub
    mr r3, r23
    mr r4, r30
    mr r5, r31
    li r6, 0x3
    bl HSD_TExpAlphaInSub
    addi r11, r1, 0x30
    bl _restgpr_23
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void HSD_TExpOrder() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr. r29, r3
    bne lbl_801D0A84
    la r3, lbl_80276F30(r13)
    li r4, 0x347
    la r5, lbl_80276F38(r13)
    bl __assert
lbl_801D0A84:
    cmplwi r29, 0x0
    bne lbl_801D0A94
    li r0, 0x0
    b lbl_801D0ABC
lbl_801D0A94:
    addis r0, r29, 0x1
    cmplwi r0, 0xffff
    bne lbl_801D0AA8
    li r0, 0x2
    b lbl_801D0ABC
lbl_801D0AA8:
    cmplwi r0, 0xfffe
    bne lbl_801D0AB8
    li r0, 0x3
    b lbl_801D0ABC
lbl_801D0AB8:
    lwz r0, 0x0(r29)
lbl_801D0ABC:
    cmpwi r0, 0x1
    beq lbl_801D0AD8
    lis r4, lbl_8021B2F8@ha
    la r3, lbl_80276F30(r13)
    addi r5, r4, lbl_8021B2F8@l
    li r4, 0x348
    bl __assert
lbl_801D0AD8:
    cmpwi r31, 0xff
    stw r30, 0x64(r29)
    bne lbl_801D0AF0
    li r0, 0xff
    stb r0, 0x68(r29)
    b lbl_801D0AF4
lbl_801D0AF0:
    stb r31, 0x68(r29)
lbl_801D0AF4:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void AssignColorReg() {
    nofralloc
    slwi r7, r4, 3
    add r6, r3, r7
    lwz r4, 0x28(r6)
    lbz r0, 0xe(r4)
    cmplwi r0, 0xff
    beq lbl_801D0B90
    cmplwi r0, 0x4
    bge lbl_801D0B38
    li r3, -0x1
    blr
lbl_801D0B38:
    li r0, 0x5
    stb r0, 0x24(r6)
    lbz r0, 0xc(r4)
    cmplwi r0, 0x6
    bne lbl_801D0B6C
    lbz r0, 0xe(r4)
    lis r3, lbl_8021B4EC@ha
    addi r3, r3, lbl_8021B4EC@l
    slwi r0, r0, 2
    add r3, r3, r0
    lwz r0, -0x10(r3)
    stb r0, 0x26(r6)
    b lbl_801D0B88
lbl_801D0B6C:
    lbz r0, 0xe(r4)
    lis r3, lbl_8021B4FC@ha
    addi r3, r3, lbl_8021B4FC@l
    slwi r0, r0, 2
    add r3, r3, r0
    lwz r0, -0x10(r3)
    stb r0, 0x26(r6)
lbl_801D0B88:
    li r3, 0x0
    blr
lbl_801D0B90:
    lbz r0, 0xc(r4)
    cmplwi r0, 0x6
    bne lbl_801D0C10
    li r0, 0x4
    addi r6, r5, 0x8
    li r8, 0x4
    mtctr r0
lbl_801D0BAC:
    lbz r0, 0xd(r6)
    cmplwi r0, 0x0
    bne lbl_801D0C00
    slwi r0, r8, 1
    add r6, r3, r7
    add r3, r5, r0
    li r7, 0x3
    li r0, 0x1
    li r5, 0x5
    stb r0, 0xd(r3)
    lis r3, lbl_8021B4EC@ha
    addi r3, r3, lbl_8021B4EC@l
    slwi r0, r8, 2
    stb r8, 0xe(r4)
    stb r7, 0xf(r4)
    add r4, r3, r0
    li r3, 0x0
    stb r5, 0x24(r6)
    lwz r0, -0x10(r4)
    stb r0, 0x26(r6)
    blr
lbl_801D0C00:
    addi r6, r6, 0x2
    addi r8, r8, 0x1
    bdnz lbl_801D0BAC
    b lbl_801D0C80
lbl_801D0C10:
    li r0, 0x4
    addi r6, r5, 0x8
    li r8, 0x4
    mtctr r0
lbl_801D0C20:
    lbz r0, 0xc(r6)
    cmplwi r0, 0x0
    bne lbl_801D0C74
    slwi r0, r8, 1
    add r6, r3, r7
    add r3, r5, r0
    li r7, 0x0
    li r0, 0x3
    li r5, 0x5
    stb r0, 0xc(r3)
    lis r3, lbl_8021B4FC@ha
    addi r3, r3, lbl_8021B4FC@l
    slwi r0, r8, 2
    stb r8, 0xe(r4)
    stb r7, 0xf(r4)
    add r4, r3, r0
    li r3, 0x0
    stb r5, 0x24(r6)
    lwz r0, -0x10(r4)
    stb r0, 0x26(r6)
    blr
lbl_801D0C74:
    addi r6, r6, 0x2
    addi r8, r8, 0x1
    bdnz lbl_801D0C20
lbl_801D0C80:
    li r3, -0x1
    blr
}

asm void AssignColorKonst() {
    nofralloc
    slwi r0, r4, 3
    add r8, r3, r0
    lwz r4, 0x28(r8)
    lbz r6, 0xe(r4)
    cmplwi r6, 0xff
    beq lbl_801D0D1C
    cmplwi r6, 0x4
    blt lbl_801D0CB0
    li r3, -0x1
    blr
lbl_801D0CB0:
    lbz r0, 0xc(r4)
    cmplwi r0, 0x6
    bne lbl_801D0CF0
    lbz r0, 0xf(r4)
    lis r5, lbl_8021B51C@ha
    rlwinm r7, r6, 4, 20, 27
    li r4, 0x6
    addi r6, r5, lbl_8021B51C@l
    slwi r5, r0, 2
    add r6, r6, r7
    li r0, 0xe
    lwzx r5, r6, r5
    stb r5, 0x20(r3)
    stb r4, 0x24(r8)
    stb r0, 0x26(r8)
    b lbl_801D0D14
lbl_801D0CF0:
    lis r4, lbl_8021B55C@ha
    rlwinm r0, r6, 2, 22, 29
    addi r5, r4, lbl_8021B55C@l
    lwzx r5, r5, r0
    li r4, 0x6
    li r0, 0xe
    stb r5, 0x20(r3)
    stb r4, 0x24(r8)
    stb r0, 0x26(r8)
lbl_801D0D14:
    li r3, 0x0
    blr
lbl_801D0D1C:
    lbz r6, 0xc(r4)
    cmplwi r6, 0x6
    bne lbl_801D0E34
    li r6, 0x3
    addi r7, r5, 0x2
    li r9, 0x1
    mtctr r6
lbl_801D0D38:
    lbz r6, 0xd(r7)
    cmplwi r6, 0x0
    bne lbl_801D0DA0
    slwi r7, r9, 1
    li r8, 0x3
    add r5, r5, r7
    lis r6, lbl_8021B51C@ha
    li r7, 0x1
    stb r7, 0xd(r5)
    addi r7, r6, lbl_8021B51C@l
    add r5, r3, r0
    li r6, 0x6
    stb r9, 0xe(r4)
    li r0, 0xe
    stb r8, 0xf(r4)
    lbz r8, 0xe(r4)
    lbz r4, 0xf(r4)
    slwi r8, r8, 4
    add r7, r7, r8
    slwi r4, r4, 2
    lwzx r4, r7, r4
    stb r4, 0x20(r3)
    li r3, 0x0
    stb r6, 0x24(r5)
    stb r0, 0x26(r5)
    blr
lbl_801D0DA0:
    addi r7, r7, 0x2
    addi r9, r9, 0x1
    bdnz lbl_801D0D38
    li r6, 0x4
    mr r7, r5
    li r8, 0x0
    mtctr r6
lbl_801D0DBC:
    lbz r6, 0xc(r7)
    cmplwi r6, 0x3
    bge lbl_801D0E24
    slwi r6, r8, 1
    stb r8, 0xe(r4)
    add r10, r5, r6
    lis r5, lbl_8021B51C@ha
    lbz r9, 0xc(r10)
    addi r7, r5, lbl_8021B51C@l
    add r5, r3, r0
    li r6, 0x6
    addi r8, r9, 0x1
    li r0, 0xe
    stb r8, 0xc(r10)
    stb r9, 0xf(r4)
    lbz r8, 0xe(r4)
    lbz r4, 0xf(r4)
    slwi r8, r8, 4
    add r7, r7, r8
    slwi r4, r4, 2
    lwzx r4, r7, r4
    stb r4, 0x20(r3)
    li r3, 0x0
    stb r6, 0x24(r5)
    stb r0, 0x26(r5)
    blr
lbl_801D0E24:
    addi r7, r7, 0x2
    addi r8, r8, 0x1
    bdnz lbl_801D0DBC
    b lbl_801D0EAC
lbl_801D0E34:
    li r6, 0x4
    mr r7, r5
    li r9, 0x0
    mtctr r6
lbl_801D0E44:
    lbz r6, 0xc(r7)
    cmplwi r6, 0x0
    bne lbl_801D0EA0
    slwi r7, r9, 1
    li r8, 0x0
    add r5, r5, r7
    lis r6, lbl_8021B55C@ha
    li r7, 0x3
    stb r7, 0xc(r5)
    addi r7, r6, lbl_8021B55C@l
    add r5, r3, r0
    li r6, 0x6
    stb r9, 0xe(r4)
    li r0, 0xe
    stb r8, 0xf(r4)
    lbz r4, 0xe(r4)
    slwi r4, r4, 2
    lwzx r4, r7, r4
    stb r4, 0x20(r3)
    li r3, 0x0
    stb r6, 0x24(r5)
    stb r0, 0x26(r5)
    blr
lbl_801D0EA0:
    addi r7, r7, 0x2
    addi r9, r9, 0x1
    bdnz lbl_801D0E44
lbl_801D0EAC:
    li r3, -0x1
    blr
}

asm void AssignAlphaKonst() {
    nofralloc
    slwi r10, r4, 3
    add r7, r3, r10
    lwz r4, 0x48(r7)
    lbz r0, 0xe(r4)
    cmplwi r0, 0xff
    beq lbl_801D0F10
    cmplwi r0, 0x4
    blt lbl_801D0EDC
    li r3, -0x1
    blr
lbl_801D0EDC:
    lbz r4, 0xf(r4)
    lis r5, lbl_8021B56C@ha
    rlwinm r6, r0, 4, 20, 27
    li r0, 0x6
    addi r5, r5, lbl_8021B56C@l
    slwi r4, r4, 2
    add r5, r5, r6
    lwzx r4, r5, r4
    stb r4, 0x21(r3)
    li r3, 0x0
    stb r0, 0x44(r7)
    stb r0, 0x46(r7)
    blr
lbl_801D0F10:
    li r0, 0x3
    addi r6, r5, 0x2
    li r8, 0x1
    mtctr r0
lbl_801D0F20:
    lbz r0, 0xd(r6)
    cmplwi r0, 0x0
    bne lbl_801D0F84
    slwi r0, r8, 1
    lis r6, lbl_8021B56C@ha
    add r5, r5, r0
    li r7, 0x3
    li r0, 0x1
    addi r6, r6, lbl_8021B56C@l
    stb r0, 0xd(r5)
    add r5, r3, r10
    li r0, 0x6
    stb r8, 0xe(r4)
    stb r7, 0xf(r4)
    lbz r7, 0xe(r4)
    lbz r4, 0xf(r4)
    slwi r7, r7, 4
    add r6, r6, r7
    slwi r4, r4, 2
    lwzx r4, r6, r4
    stb r4, 0x21(r3)
    li r3, 0x0
    stb r0, 0x44(r5)
    stb r0, 0x46(r5)
    blr
lbl_801D0F84:
    addi r6, r6, 0x2
    addi r8, r8, 0x1
    bdnz lbl_801D0F20
    li r0, 0x4
    mr r6, r5
    li r7, 0x0
    mtctr r0
lbl_801D0FA0:
    lbz r0, 0xc(r6)
    cmplwi r0, 0x3
    bge lbl_801D1004
    slwi r0, r7, 1
    stb r7, 0xe(r4)
    add r9, r5, r0
    lis r5, lbl_8021B56C@ha
    lbz r8, 0xc(r9)
    addi r6, r5, lbl_8021B56C@l
    add r5, r3, r10
    li r0, 0x6
    addi r7, r8, 0x1
    stb r7, 0xc(r9)
    stb r8, 0xf(r4)
    lbz r7, 0xe(r4)
    lbz r4, 0xf(r4)
    slwi r7, r7, 4
    add r6, r6, r7
    slwi r4, r4, 2
    lwzx r4, r6, r4
    stb r4, 0x21(r3)
    li r3, 0x0
    stb r0, 0x44(r5)
    stb r0, 0x46(r5)
    blr
lbl_801D1004:
    addi r6, r6, 0x2
    addi r7, r7, 0x1
    bdnz lbl_801D0FA0
    li r3, -0x1
    blr
}

asm void TExpAssignReg() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r11, r1, 0x20
    bl _savegpr_27
    lwz r0, 0x8(r3)
    mr r28, r4
    mr r29, r3
    cmpwi r0, 0x0
    ble lbl_801D1228
    lbz r0, 0x20(r29)
    cmplwi r0, 0xff
    beq lbl_801D10AC
    li r30, 0x0
    mr r27, r29
lbl_801D1054:
    lbz r0, 0x24(r27)
    cmplwi r0, 0x4
    bne lbl_801D1098
    mr r3, r29
    mr r4, r30
    mr r5, r28
    bl AssignColorReg
    mr. r31, r3
    bge lbl_801D1098
    bge lbl_801D1090
    lis r4, lbl_8021B5AC@ha
    la r3, lbl_80276F30(r13)
    addi r5, r4, lbl_8021B5AC@l
    li r4, 0x47d
    bl __assert
lbl_801D1090:
    mr r3, r31
    b lbl_801D16CC
lbl_801D1098:
    addi r30, r30, 0x1
    addi r27, r27, 0x8
    cmpwi r30, 0x4
    blt lbl_801D1054
    b lbl_801D1228
lbl_801D10AC:
    lbz r0, 0xd(r29)
    li r3, 0x0
    cmplwi r0, 0x0
    bne lbl_801D10F0
    lbz r0, 0x25(r29)
    cmplwi r0, 0x7
    bne lbl_801D10F0
    lbz r0, 0x2d(r29)
    cmplwi r0, 0x7
    bne lbl_801D10F0
    lbz r0, 0xf(r29)
    cmplwi r0, 0x0
    bne lbl_801D10F0
    lbz r0, 0x10(r29)
    cmplwi r0, 0x0
    bne lbl_801D10F0
    li r3, 0x1
lbl_801D10F0:
    cmpwi r3, 0x0
    beq lbl_801D1154
    lbz r0, 0x3c(r29)
    cmplwi r0, 0x4
    bne lbl_801D1154
    mr r3, r29
    mr r5, r28
    li r4, 0x3
    bl AssignColorReg
    cmpwi r3, 0x0
    bge lbl_801D1228
    mr r3, r29
    mr r5, r28
    li r4, 0x3
    bl AssignColorKonst
    mr. r27, r3
    bge lbl_801D1228
    bge lbl_801D114C
    lis r4, lbl_8021B5AC@ha
    la r3, lbl_80276F30(r13)
    addi r5, r4, lbl_8021B5AC@l
    li r4, 0x489
    bl __assert
lbl_801D114C:
    mr r3, r27
    b lbl_801D16CC
lbl_801D1154:
    li r30, 0x0
    mr r27, r29
lbl_801D115C:
    lbz r0, 0x24(r27)
    cmplwi r0, 0x4
    bne lbl_801D11B8
    mr r3, r29
    mr r4, r30
    mr r5, r28
    bl AssignColorKonst
    cmpwi r3, 0x0
    bge lbl_801D11B8
    mr r3, r29
    mr r4, r30
    mr r5, r28
    bl AssignColorReg
    mr. r31, r3
    bge lbl_801D11B8
    bge lbl_801D11B0
    lis r4, lbl_8021B5AC@ha
    la r3, lbl_80276F30(r13)
    addi r5, r4, lbl_8021B5AC@l
    li r4, 0x496
    bl __assert
lbl_801D11B0:
    mr r3, r31
    b lbl_801D16CC
lbl_801D11B8:
    addi r30, r30, 0x1
    addi r27, r27, 0x8
    cmpwi r30, 0x4
    blt lbl_801D115C
    slwi r0, r30, 3
    add r27, r29, r0
    b lbl_801D1220
lbl_801D11D4:
    lbz r0, 0x24(r27)
    cmplwi r0, 0x4
    bne lbl_801D1218
    mr r3, r29
    mr r4, r30
    mr r5, r28
    bl AssignColorReg
    mr. r31, r3
    bge lbl_801D1218
    bge lbl_801D1210
    lis r4, lbl_8021B5AC@ha
    la r3, lbl_80276F30(r13)
    addi r5, r4, lbl_8021B5AC@l
    li r4, 0x49f
    bl __assert
lbl_801D1210:
    mr r3, r31
    b lbl_801D16CC
lbl_801D1218:
    addi r27, r27, 0x8
    addi r30, r30, 0x1
lbl_801D1220:
    cmpwi r30, 0x4
    blt lbl_801D11D4
lbl_801D1228:
    lwz r0, 0x14(r29)
    cmpwi r0, 0x0
    ble lbl_801D16C8
    lbz r0, 0x21(r29)
    cmplwi r0, 0xff
    beq lbl_801D1348
    li r10, 0x0
    mr r9, r29
lbl_801D1248:
    lbz r0, 0x44(r9)
    cmplwi r0, 0x4
    bne lbl_801D1334
    lwz r8, 0x48(r9)
    lbz r0, 0xe(r8)
    cmplwi r0, 0xff
    beq lbl_801D12A0
    cmplwi r0, 0x4
    bge lbl_801D1274
    li r29, -0x1
    b lbl_801D130C
lbl_801D1274:
    li r0, 0x5
    lis r3, lbl_8021B50C@ha
    stb r0, 0x44(r9)
    addi r0, r3, lbl_8021B50C@l
    li r29, 0x0
    lbz r3, 0xe(r8)
    slwi r3, r3, 2
    add r3, r0, r3
    lwz r0, -0x10(r3)
    stb r0, 0x46(r9)
    b lbl_801D130C
lbl_801D12A0:
    li r7, 0x4
    addi r3, r28, 0x8
    mtctr r7
lbl_801D12AC:
    lbz r0, 0xd(r3)
    cmplwi r0, 0x0
    bne lbl_801D12FC
    slwi r4, r7, 1
    li r6, 0x3
    addi r0, r4, 0xd
    lis r3, lbl_8021B50C@ha
    li r4, 0x1
    li r5, 0x5
    stbx r4, r28, r0
    slwi r4, r7, 2
    addi r0, r3, lbl_8021B50C@l
    li r29, 0x0
    stb r7, 0xe(r8)
    add r3, r0, r4
    stb r6, 0xf(r8)
    stb r5, 0x44(r9)
    lwz r0, -0x10(r3)
    stb r0, 0x46(r9)
    b lbl_801D130C
lbl_801D12FC:
    addi r3, r3, 0x2
    addi r7, r7, 0x1
    bdnz lbl_801D12AC
    li r29, -0x1
lbl_801D130C:
    cmpwi r29, 0x0
    bge lbl_801D1334
    bge lbl_801D132C
    lis r4, lbl_8021B5AC@ha
    la r3, lbl_80276F30(r13)
    addi r5, r4, lbl_8021B5AC@l
    li r4, 0x4af
    bl __assert
lbl_801D132C:
    mr r3, r29
    b lbl_801D16CC
lbl_801D1334:
    addi r10, r10, 0x1
    addi r9, r9, 0x8
    cmpwi r10, 0x4
    blt lbl_801D1248
    b lbl_801D16C8
lbl_801D1348:
    lbz r0, 0x19(r29)
    li r3, 0x0
    cmplwi r0, 0x0
    bne lbl_801D138C
    lbz r0, 0x45(r29)
    cmplwi r0, 0x7
    bne lbl_801D138C
    lbz r0, 0x4d(r29)
    cmplwi r0, 0x7
    bne lbl_801D138C
    lbz r0, 0x1b(r29)
    cmplwi r0, 0x0
    bne lbl_801D138C
    lbz r0, 0x1c(r29)
    cmplwi r0, 0x0
    bne lbl_801D138C
    li r3, 0x1
lbl_801D138C:
    cmpwi r3, 0x0
    beq lbl_801D149C
    lbz r0, 0x5c(r29)
    cmplwi r0, 0x4
    bne lbl_801D149C
    lwz r7, 0x60(r29)
    lbz r0, 0xe(r7)
    cmplwi r0, 0xff
    beq lbl_801D13EC
    cmplwi r0, 0x4
    bge lbl_801D13C0
    li r5, -0x1
    b lbl_801D145C
lbl_801D13C0:
    li r0, 0x5
    lis r3, lbl_8021B50C@ha
    stb r0, 0x5c(r29)
    addi r3, r3, lbl_8021B50C@l
    li r5, 0x0
    lbz r0, 0xe(r7)
    slwi r0, r0, 2
    add r3, r3, r0
    lwz r0, -0x10(r3)
    stb r0, 0x5e(r29)
    b lbl_801D145C
lbl_801D13EC:
    li r0, 0x4
    addi r3, r28, 0x8
    li r6, 0x4
    mtctr r0
lbl_801D13FC:
    lbz r0, 0xd(r3)
    cmplwi r0, 0x0
    bne lbl_801D144C
    slwi r0, r6, 1
    lis r3, lbl_8021B50C@ha
    add r4, r28, r0
    li r5, 0x3
    li r0, 0x1
    addi r3, r3, lbl_8021B50C@l
    stb r0, 0xd(r4)
    slwi r0, r6, 2
    li r4, 0x5
    stb r6, 0xe(r7)
    add r3, r3, r0
    stb r5, 0xf(r7)
    li r5, 0x0
    stb r4, 0x5c(r29)
    lwz r0, -0x10(r3)
    stb r0, 0x5e(r29)
    b lbl_801D145C
lbl_801D144C:
    addi r3, r3, 0x2
    addi r6, r6, 0x1
    bdnz lbl_801D13FC
    li r5, -0x1
lbl_801D145C:
    cmpwi r5, 0x0
    bge lbl_801D16C8
    mr r3, r29
    mr r5, r28
    li r4, 0x3
    bl AssignAlphaKonst
    mr. r27, r3
    bge lbl_801D16C8
    bge lbl_801D1494
    lis r4, lbl_8021B5AC@ha
    la r3, lbl_80276F30(r13)
    addi r5, r4, lbl_8021B5AC@l
    li r4, 0x4bb
    bl __assert
lbl_801D1494:
    mr r3, r27
    b lbl_801D16CC
lbl_801D149C:
    li r30, 0x0
    mr r31, r29
lbl_801D14A4:
    lbz r0, 0x44(r31)
    cmplwi r0, 0x4
    bne lbl_801D15AC
    mr r3, r29
    mr r4, r30
    mr r5, r28
    bl AssignAlphaKonst
    cmpwi r3, 0x0
    bge lbl_801D15AC
    lwz r8, 0x48(r31)
    lbz r0, 0xe(r8)
    cmplwi r0, 0xff
    beq lbl_801D1514
    cmplwi r0, 0x4
    bge lbl_801D14E8
    li r27, -0x1
    b lbl_801D1584
lbl_801D14E8:
    li r0, 0x5
    lis r3, lbl_8021B50C@ha
    stb r0, 0x44(r31)
    addi r0, r3, lbl_8021B50C@l
    li r27, 0x0
    lbz r3, 0xe(r8)
    slwi r3, r3, 2
    add r3, r0, r3
    lwz r0, -0x10(r3)
    stb r0, 0x46(r31)
    b lbl_801D1584
lbl_801D1514:
    li r0, 0x4
    addi r3, r28, 0x8
    li r7, 0x4
    mtctr r0
lbl_801D1524:
    lbz r0, 0xd(r3)
    cmplwi r0, 0x0
    bne lbl_801D1574
    slwi r4, r7, 1
    li r6, 0x3
    addi r0, r4, 0xd
    lis r3, lbl_8021B50C@ha
    li r4, 0x1
    li r5, 0x5
    stbx r4, r28, r0
    slwi r4, r7, 2
    addi r0, r3, lbl_8021B50C@l
    li r27, 0x0
    stb r7, 0xe(r8)
    add r3, r0, r4
    stb r6, 0xf(r8)
    stb r5, 0x44(r31)
    lwz r0, -0x10(r3)
    stb r0, 0x46(r31)
    b lbl_801D1584
lbl_801D1574:
    addi r3, r3, 0x2
    addi r7, r7, 0x1
    bdnz lbl_801D1524
    li r27, -0x1
lbl_801D1584:
    cmpwi r27, 0x0
    bge lbl_801D15AC
    bge lbl_801D15A4
    lis r4, lbl_8021B5AC@ha
    la r3, lbl_80276F30(r13)
    addi r5, r4, lbl_8021B5AC@l
    li r4, 0x4c8
    bl __assert
lbl_801D15A4:
    mr r3, r27
    b lbl_801D16CC
lbl_801D15AC:
    addi r30, r30, 0x1
    addi r31, r31, 0x8
    cmpwi r30, 0x4
    blt lbl_801D14A4
    slwi r0, r30, 3
    add r9, r29, r0
    b lbl_801D16C0
lbl_801D15C8:
    lbz r0, 0x44(r9)
    cmplwi r0, 0x4
    bne lbl_801D16B8
    lwz r8, 0x48(r9)
    lbz r0, 0xe(r8)
    cmplwi r0, 0xff
    beq lbl_801D1620
    cmplwi r0, 0x4
    bge lbl_801D15F4
    li r27, -0x1
    b lbl_801D1690
lbl_801D15F4:
    li r0, 0x5
    lis r3, lbl_8021B50C@ha
    stb r0, 0x44(r9)
    addi r0, r3, lbl_8021B50C@l
    li r27, 0x0
    lbz r3, 0xe(r8)
    slwi r3, r3, 2
    add r3, r0, r3
    lwz r0, -0x10(r3)
    stb r0, 0x46(r9)
    b lbl_801D1690
lbl_801D1620:
    li r0, 0x4
    addi r3, r28, 0x8
    li r7, 0x4
    mtctr r0
lbl_801D1630:
    lbz r0, 0xd(r3)
    cmplwi r0, 0x0
    bne lbl_801D1680
    slwi r4, r7, 1
    li r6, 0x3
    addi r0, r4, 0xd
    lis r3, lbl_8021B50C@ha
    li r4, 0x1
    li r5, 0x5
    stbx r4, r28, r0
    slwi r4, r7, 2
    addi r0, r3, lbl_8021B50C@l
    li r27, 0x0
    stb r7, 0xe(r8)
    add r3, r0, r4
    stb r6, 0xf(r8)
    stb r5, 0x44(r9)
    lwz r0, -0x10(r3)
    stb r0, 0x46(r9)
    b lbl_801D1690
lbl_801D1680:
    addi r3, r3, 0x2
    addi r7, r7, 0x1
    bdnz lbl_801D1630
    li r27, -0x1
lbl_801D1690:
    cmpwi r27, 0x0
    bge lbl_801D16B8
    bge lbl_801D16B0
    lis r4, lbl_8021B5AC@ha
    la r3, lbl_80276F30(r13)
    addi r5, r4, lbl_8021B5AC@l
    li r4, 0x4d1
    bl __assert
lbl_801D16B0:
    mr r3, r27
    b lbl_801D16CC
lbl_801D16B8:
    addi r9, r9, 0x8
    addi r30, r30, 0x1
lbl_801D16C0:
    cmpwi r30, 0x4
    blt lbl_801D15C8
lbl_801D16C8:
    li r3, 0x0
lbl_801D16CC:
    addi r11, r1, 0x20
    bl _restgpr_27
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void TExp2TevDesc() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r11, r1, 0x20
    bl _savegpr_27
    mr. r30, r3
    lis r3, lbl_8021B2D0@ha
    mr r31, r4
    mr r27, r5
    mr r28, r6
    addi r29, r3, lbl_8021B2D0@l
    bne lbl_801D1724
    la r3, lbl_80276F30(r13)
    li r4, 0x509
    la r5, lbl_80276F38(r13)
    bl __assert
lbl_801D1724:
    cmplwi r31, 0x0
    bne lbl_801D173C
    la r3, lbl_80276F30(r13)
    li r4, 0x50a
    la r5, lbl_80276F44(r13)
    bl __assert
lbl_801D173C:
    cmplwi r30, 0x0
    bne lbl_801D174C
    li r0, 0x0
    b lbl_801D1774
lbl_801D174C:
    addis r0, r30, 0x1
    cmplwi r0, 0xffff
    bne lbl_801D1760
    li r0, 0x2
    b lbl_801D1774
lbl_801D1760:
    cmplwi r0, 0xfffe
    bne lbl_801D1770
    li r0, 0x3
    b lbl_801D1774
lbl_801D1770:
    lwz r0, 0x0(r30)
lbl_801D1774:
    cmpwi r0, 0x1
    beq lbl_801D178C
    addi r5, r29, 0x28
    la r3, lbl_80276F30(r13)
    li r4, 0x50b
    bl __assert
lbl_801D178C:
    li r3, 0x0
    li r0, 0x1
    stw r3, 0x0(r31)
    stw r0, 0x4(r31)
    lwz r0, 0x64(r30)
    stw r0, 0x74(r31)
    lwz r0, 0x64(r30)
    cmplwi r0, 0x0
    bne lbl_801D17BC
    li r0, 0xff
    stw r0, 0xc(r31)
    stw r0, 0x10(r31)
lbl_801D17BC:
    lbz r0, 0x68(r30)
    cmplwi r0, 0xff
    bne lbl_801D17CC
    li r0, 0xff
lbl_801D17CC:
    stw r0, 0x14(r31)
    lbz r0, 0x1f(r30)
    cmplwi r0, 0xff
    bne lbl_801D17E0
    li r0, 0x0
lbl_801D17E0:
    stw r0, 0x64(r31)
    lbz r0, 0x1e(r30)
    cmplwi r0, 0xff
    bne lbl_801D17F4
    li r0, 0x0
lbl_801D17F4:
    stw r0, 0x68(r31)
    lbz r0, 0x20(r30)
    cmplwi r0, 0xff
    bne lbl_801D1808
    li r0, 0x0
lbl_801D1808:
    stw r0, 0x6c(r31)
    lbz r0, 0x21(r30)
    cmplwi r0, 0xff
    bne lbl_801D181C
    li r0, 0x0
lbl_801D181C:
    stw r0, 0x70(r31)
    lbz r3, 0xd(r30)
    cmplwi r3, 0xff
    beq lbl_801D186C
    lwz r0, 0x8(r30)
    cmpwi r0, 0x0
    bne lbl_801D18B8
    lbz r0, 0x19(r30)
    cmplwi r0, 0x8
    beq lbl_801D18B8
    cmplwi r0, 0x9
    beq lbl_801D18B8
    cmplwi r0, 0xa
    beq lbl_801D18B8
    cmplwi r0, 0xb
    beq lbl_801D18B8
    cmplwi r0, 0xc
    beq lbl_801D18B8
    cmplwi r0, 0xd
    beq lbl_801D18B8
lbl_801D186C:
    li r4, 0x0
    li r3, 0xf
    stw r4, 0x18(r31)
    stw r3, 0x1c(r31)
    stw r3, 0x20(r31)
    stw r3, 0x24(r31)
    lwz r0, 0x0(r27)
    cmpwi r0, 0x0
    beq lbl_801D189C
    stw r4, 0x0(r27)
    stw r3, 0x28(r31)
    b lbl_801D18A0
lbl_801D189C:
    stw r4, 0x28(r31)
lbl_801D18A0:
    li r0, 0x0
    stw r0, 0x2c(r31)
    stw r0, 0x30(r31)
    stb r0, 0x34(r31)
    stw r0, 0x38(r31)
    b lbl_801D198C
lbl_801D18B8:
    stw r3, 0x18(r31)
    lbz r0, 0x26(r30)
    cmplwi r0, 0xff
    bne lbl_801D18CC
    li r0, 0xf
lbl_801D18CC:
    stw r0, 0x1c(r31)
    lbz r0, 0x2e(r30)
    cmplwi r0, 0xff
    bne lbl_801D18E0
    li r0, 0xf
lbl_801D18E0:
    stw r0, 0x20(r31)
    lbz r0, 0x36(r30)
    cmplwi r0, 0xff
    bne lbl_801D18F4
    li r0, 0xf
lbl_801D18F4:
    stw r0, 0x24(r31)
    lbz r0, 0x3e(r30)
    cmplwi r0, 0xff
    bne lbl_801D1908
    li r0, 0xf
lbl_801D1908:
    stw r0, 0x28(r31)
    lbz r0, 0x10(r30)
    cmplwi r0, 0xff
    bne lbl_801D191C
    li r0, 0x0
lbl_801D191C:
    stw r0, 0x2c(r31)
    lbz r0, 0xf(r30)
    cmplwi r0, 0xff
    bne lbl_801D1930
    li r0, 0x0
lbl_801D1930:
    stw r0, 0x30(r31)
    lbz r3, 0xe(r30)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stb r0, 0x34(r31)
    lbz r0, 0xc(r30)
    cmplwi r0, 0xff
    bne lbl_801D1964
    addi r5, r29, 0x2f8
    la r3, lbl_80276F30(r13)
    li r4, 0x54a
    bl __assert
lbl_801D1964:
    lbz r0, 0xc(r30)
    addi r3, r29, 0x2e8
    slwi r0, r0, 2
    lwzx r0, r3, r0
    stw r0, 0x38(r31)
    lwz r0, 0x38(r31)
    cmpwi r0, 0x0
    bne lbl_801D198C
    li r0, 0x0
    stw r0, 0x0(r27)
lbl_801D198C:
    lbz r3, 0x19(r30)
    cmplwi r3, 0xff
    beq lbl_801D19A4
    lwz r0, 0x14(r30)
    cmpwi r0, 0x0
    bne lbl_801D19F0
lbl_801D19A4:
    li r4, 0x0
    li r3, 0x7
    stw r4, 0x3c(r31)
    stw r3, 0x40(r31)
    stw r3, 0x44(r31)
    stw r3, 0x48(r31)
    lwz r0, 0x0(r28)
    cmpwi r0, 0x0
    beq lbl_801D19D4
    stw r4, 0x0(r28)
    stw r3, 0x4c(r31)
    b lbl_801D19D8
lbl_801D19D4:
    stw r4, 0x4c(r31)
lbl_801D19D8:
    li r0, 0x0
    stw r0, 0x50(r31)
    stw r0, 0x54(r31)
    stb r0, 0x58(r31)
    stw r0, 0x5c(r31)
    b lbl_801D1AC4
lbl_801D19F0:
    stw r3, 0x3c(r31)
    lbz r0, 0x46(r30)
    cmplwi r0, 0xff
    bne lbl_801D1A04
    li r0, 0x7
lbl_801D1A04:
    stw r0, 0x40(r31)
    lbz r0, 0x4e(r30)
    cmplwi r0, 0xff
    bne lbl_801D1A18
    li r0, 0x7
lbl_801D1A18:
    stw r0, 0x44(r31)
    lbz r0, 0x56(r30)
    cmplwi r0, 0xff
    bne lbl_801D1A2C
    li r0, 0x7
lbl_801D1A2C:
    stw r0, 0x48(r31)
    lbz r0, 0x5e(r30)
    cmplwi r0, 0xff
    bne lbl_801D1A40
    li r0, 0x7
lbl_801D1A40:
    stw r0, 0x4c(r31)
    lbz r0, 0x1c(r30)
    cmplwi r0, 0xff
    bne lbl_801D1A54
    li r0, 0x0
lbl_801D1A54:
    stw r0, 0x50(r31)
    lbz r0, 0x1b(r30)
    cmplwi r0, 0xff
    bne lbl_801D1A68
    li r0, 0x0
lbl_801D1A68:
    stw r0, 0x54(r31)
    lbz r3, 0x1a(r30)
    neg r0, r3
    or r0, r0, r3
    srwi r0, r0, 31
    stb r0, 0x58(r31)
    lbz r0, 0x18(r30)
    cmplwi r0, 0xff
    bne lbl_801D1A9C
    addi r5, r29, 0x314
    la r3, lbl_80276F30(r13)
    li r4, 0x56e
    bl __assert
lbl_801D1A9C:
    lbz r0, 0x18(r30)
    addi r3, r29, 0x2e8
    slwi r0, r0, 2
    lwzx r0, r3, r0
    stw r0, 0x5c(r31)
    lwz r0, 0x5c(r31)
    cmpwi r0, 0x0
    bne lbl_801D1AC4
    li r0, 0x0
    stw r0, 0x0(r28)
lbl_801D1AC4:
    li r0, 0x0
    addi r11, r1, 0x20
    stw r0, 0x60(r31)
    bl _restgpr_27
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_TExpSetReg() {
    nofralloc
    stwu r1, -0x70(r1)
    mflr r0
    stw r0, 0x74(r1)
    addi r11, r1, 0x70
    bl _savegpr_26
    lis r4, lbl_8021B2D0@ha
    mr r29, r3
    addi r31, r4, lbl_8021B2D0@l
    li r30, 0x0
    b lbl_801D1F1C
lbl_801D1B0C:
    lwz r0, 0x0(r29)
    cmpwi r0, 0x4
    beq lbl_801D1B28
    addi r5, r31, 0x34c
    la r3, lbl_80276F30(r13)
    li r4, 0x586
    bl __assert
lbl_801D1B28:
    lbz r6, 0xe(r29)
    cmplwi r6, 0x8
    bge lbl_801D1F18
    lbz r0, 0xc(r29)
    li r3, 0x1
    slw r3, r3, r6
    cmplwi r0, 0x1
    or r30, r30, r3
    bne lbl_801D1D5C
    lbz r0, 0xd(r29)
    cmpwi r0, 0x1
    beq lbl_801D1C18
    bge lbl_801D1B68
    cmpwi r0, 0x0
    bge lbl_801D1B74
    b lbl_801D1C18
lbl_801D1B68:
    cmpwi r0, 0x3
    bge lbl_801D1C18
    b lbl_801D1BA0
lbl_801D1B74:
    lwz r5, 0x8(r29)
    slwi r4, r6, 2
    addi r3, r1, 0x14
    lwz r5, 0x0(r5)
    addi r0, r4, 0x3
    lbzx r0, r3, r0
    stw r5, 0x10(r1)
    stb r0, 0x13(r1)
    lwz r0, 0x10(r1)
    stwx r0, r3, r4
    b lbl_801D1F18
lbl_801D1BA0:
    lwz r7, 0x8(r29)
    li r4, 0xff
    lwz r0, 0x0(r7)
    cmplwi r0, 0x100
    bge lbl_801D1BB8
    mr r4, r0
lbl_801D1BB8:
    lwz r5, 0x4(r7)
    rlwinm r0, r6, 2, 22, 29
    addi r3, r1, 0x14
    li r6, 0xff
    cmplwi r5, 0x100
    stbx r4, r3, r0
    bge lbl_801D1BD8
    mr r6, r5
lbl_801D1BD8:
    lbz r0, 0xe(r29)
    addi r3, r1, 0x14
    lwz r7, 0x8(r7)
    li r5, 0xff
    slwi r4, r0, 2
    addi r0, r4, 0x1
    cmplwi r7, 0x100
    stbx r6, r3, r0
    bge lbl_801D1C00
    mr r5, r7
lbl_801D1C00:
    lbz r0, 0xe(r29)
    addi r3, r1, 0x14
    slwi r4, r0, 2
    addi r0, r4, 0x2
    stbx r5, r3, r0
    b lbl_801D1F18
lbl_801D1C18:
    cmpwi r0, 0x2
    beq lbl_801D1C98
    bge lbl_801D1C30
    cmpwi r0, 0x1
    bge lbl_801D1C3C
    b lbl_801D1C98
lbl_801D1C30:
    cmpwi r0, 0x4
    bge lbl_801D1C98
    b lbl_801D1C50
lbl_801D1C3C:
    lwz r4, 0x8(r29)
    lhz r3, 0x0(r4)
    lhz r5, 0x2(r4)
    lhz r7, 0x4(r4)
    b lbl_801D1CDC
lbl_801D1C50:
    lwz r3, 0x8(r29)
    lfs f3, lbl_8027C2B8(r2)
    lfs f2, 0x0(r3)
    lfs f1, 0x4(r3)
    lfs f0, 0x8(r3)
    fmuls f2, f3, f2
    fmuls f1, f3, f1
    fmuls f0, f3, f0
    fctiwz f2, f2
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f2, 0x38(r1)
    stfd f1, 0x40(r1)
    lwz r3, 0x3c(r1)
    stfd f0, 0x48(r1)
    lwz r5, 0x44(r1)
    lwz r7, 0x4c(r1)
    b lbl_801D1CDC
lbl_801D1C98:
    lwz r3, 0x8(r29)
    lfd f3, lbl_8027C2C0(r2)
    lfd f2, 0x0(r3)
    lfd f1, 0x8(r3)
    lfd f0, 0x10(r3)
    fmul f2, f3, f2
    fmul f1, f3, f1
    fmul f0, f3, f0
    fctiwz f2, f2
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f2, 0x48(r1)
    stfd f1, 0x40(r1)
    lwz r3, 0x4c(r1)
    stfd f0, 0x38(r1)
    lwz r5, 0x44(r1)
    lwz r7, 0x3c(r1)
lbl_801D1CDC:
    cmpwi r3, 0xff
    ble lbl_801D1CEC
    li r4, 0xff
    b lbl_801D1CF4
lbl_801D1CEC:
    srawi r0, r3, 31
    andc r4, r3, r0
lbl_801D1CF4:
    cmpwi r5, 0xff
    rlwinm r0, r6, 2, 22, 29
    addi r3, r1, 0x14
    stbx r4, r3, r0
    ble lbl_801D1D10
    li r5, 0xff
    b lbl_801D1D18
lbl_801D1D10:
    srawi r0, r5, 31
    andc r5, r5, r0
lbl_801D1D18:
    lbz r0, 0xe(r29)
    cmpwi r7, 0xff
    addi r3, r1, 0x14
    slwi r4, r0, 2
    addi r0, r4, 0x1
    stbx r5, r3, r0
    ble lbl_801D1D3C
    li r5, 0xff
    b lbl_801D1D44
lbl_801D1D3C:
    srawi r0, r7, 31
    andc r5, r7, r0
lbl_801D1D44:
    lbz r0, 0xe(r29)
    addi r3, r1, 0x14
    slwi r4, r0, 2
    addi r0, r4, 0x2
    stbx r5, r3, r0
    b lbl_801D1F18
lbl_801D1D5C:
    lbz r0, 0xd(r29)
    cmpwi r0, 0x2
    beq lbl_801D1DBC
    bge lbl_801D1D7C
    cmpwi r0, 0x0
    beq lbl_801D1D88
    bge lbl_801D1D94
    b lbl_801D1E20
lbl_801D1D7C:
    cmpwi r0, 0x4
    bge lbl_801D1E20
    b lbl_801D1DE4
lbl_801D1D88:
    lwz r3, 0x8(r29)
    lbz r7, 0x0(r3)
    b lbl_801D1E58
lbl_801D1D94:
    lwz r3, 0x8(r29)
    lhz r3, 0x0(r3)
    cmpwi r3, 0xff
    ble lbl_801D1DAC
    li r0, 0xff
    b lbl_801D1DB4
lbl_801D1DAC:
    srawi r0, r3, 31
    andc r0, r3, r0
lbl_801D1DB4:
    clrlwi r7, r0, 24
    b lbl_801D1E58
lbl_801D1DBC:
    lwz r3, 0x8(r29)
    lwz r3, 0x0(r3)
    cmpwi r3, 0xff
    ble lbl_801D1DD4
    li r0, 0xff
    b lbl_801D1DDC
lbl_801D1DD4:
    srawi r0, r3, 31
    andc r0, r3, r0
lbl_801D1DDC:
    clrlwi r7, r0, 24
    b lbl_801D1E58
lbl_801D1DE4:
    lwz r3, 0x8(r29)
    lfs f1, lbl_8027C2B8(r2)
    lfs f0, 0x0(r3)
    fmuls f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x48(r1)
    lwz r3, 0x4c(r1)
    cmpwi r3, 0xff
    ble lbl_801D1E10
    li r0, 0xff
    b lbl_801D1E18
lbl_801D1E10:
    srawi r0, r3, 31
    andc r0, r3, r0
lbl_801D1E18:
    clrlwi r7, r0, 24
    b lbl_801D1E58
lbl_801D1E20:
    lwz r3, 0x8(r29)
    lfd f1, lbl_8027C2C0(r2)
    lfd f0, 0x0(r3)
    fmul f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x48(r1)
    lwz r3, 0x4c(r1)
    cmpwi r3, 0xff
    ble lbl_801D1E4C
    li r0, 0xff
    b lbl_801D1E54
lbl_801D1E4C:
    srawi r0, r3, 31
    andc r0, r3, r0
lbl_801D1E54:
    clrlwi r7, r0, 24
lbl_801D1E58:
    cmplwi r6, 0x4
    bge lbl_801D1ED4
    lbz r0, 0xf(r29)
    cmpwi r0, 0x1
    beq lbl_801D1E98
    bge lbl_801D1E7C
    cmpwi r0, 0x0
    bge lbl_801D1E88
    b lbl_801D1EC0
lbl_801D1E7C:
    cmpwi r0, 0x3
    bge lbl_801D1EC0
    b lbl_801D1EAC
lbl_801D1E88:
    rlwinm r0, r6, 2, 22, 29
    addi r3, r1, 0x14
    stbx r7, r3, r0
    b lbl_801D1F18
lbl_801D1E98:
    rlwinm r4, r6, 2, 22, 29
    addi r3, r1, 0x14
    addi r0, r4, 0x1
    stbx r7, r3, r0
    b lbl_801D1F18
lbl_801D1EAC:
    rlwinm r4, r6, 2, 22, 29
    addi r3, r1, 0x14
    addi r0, r4, 0x2
    stbx r7, r3, r0
    b lbl_801D1F18
lbl_801D1EC0:
    rlwinm r4, r6, 2, 22, 29
    addi r3, r1, 0x14
    addi r0, r4, 0x3
    stbx r7, r3, r0
    b lbl_801D1F18
lbl_801D1ED4:
    lbz r0, 0xf(r29)
    cmplwi r0, 0x3
    bne lbl_801D1EF4
    rlwinm r4, r6, 2, 22, 29
    addi r3, r1, 0x14
    addi r0, r4, 0x3
    stbx r7, r3, r0
    b lbl_801D1F18
lbl_801D1EF4:
    lbz r0, 0xe(r29)
    rlwinm r5, r6, 2, 22, 29
    addi r4, r1, 0x14
    slwi r3, r0, 2
    stbx r7, r4, r5
    addi r0, r3, 0x1
    stbx r7, r4, r0
    addi r0, r3, 0x2
    stbx r7, r4, r0
lbl_801D1F18:
    lwz r29, 0x4(r29)
lbl_801D1F1C:
    cmplwi r29, 0x0
    bne lbl_801D1B0C
    cmplwi r30, 0x0
    beq lbl_801D1FC8
    bl GXPixModeSync
    addi r28, r1, 0x14
    addi r27, r31, 0x330
    li r26, 0x0
    li r29, 0x1
lbl_801D1F40:
    slw r0, r29, r26
    and. r0, r30, r0
    beq lbl_801D1F60
    lwz r0, 0x0(r28)
    addi r4, r1, 0xc
    lwz r3, 0x0(r27)
    stw r0, 0xc(r1)
    bl GXSetTevKColor
lbl_801D1F60:
    addi r26, r26, 0x1
    addi r27, r27, 0x4
    cmpwi r26, 0x4
    addi r28, r28, 0x4
    blt lbl_801D1F40
    addi r28, r31, 0x340
    addi r27, r1, 0x24
    li r31, 0x4
    li r29, 0x1
    addi r28, r28, 0x10
lbl_801D1F88:
    slw r0, r29, r31
    and. r0, r30, r0
    beq lbl_801D1FA8
    lwz r0, 0x0(r27)
    addi r4, r1, 0x8
    stw r0, 0x8(r1)
    lwz r3, -0x10(r28)
    bl GXSetTevColor
lbl_801D1FA8:
    addi r31, r31, 0x1
    addi r28, r28, 0x4
    cmpwi r31, 0x7
    addi r27, r27, 0x4
    blt lbl_801D1F88
    li r3, 0x10
    bl HSD_StateInvalidate
    bl GXPixModeSync
lbl_801D1FC8:
    addi r11, r1, 0x70
    bl _restgpr_26
    lwz r0, 0x74(r1)
    mtlr r0
    addi r1, r1, 0x70
    blr
}

asm void HSD_TExpSetupTev() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r3
    mr r3, r4
    bl HSD_TExpSetReg
    b lbl_801D2030
lbl_801D2000:
    lwz r3, 0x74(r31)
    cmplwi r3, 0x0
    beq lbl_801D2020
    lwz r0, 0xc(r3)
    stw r0, 0x10(r31)
    lwz r3, 0x74(r31)
    lwz r0, 0xa4(r3)
    stw r0, 0xc(r31)
lbl_801D2020:
    bl HSD_StateAssignTev
    mr r3, r31
    bl HSD_SetupTevStage
    lwz r31, 0x0(r31)
lbl_801D2030:
    cmplwi r31, 0x0
    bne lbl_801D2000
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_TExpCompile() {
    nofralloc
    stwu r1, -0x5e0(r1)
    mflr r0
    stw r0, 0x5e4(r1)
    addi r11, r1, 0x5e0
    bl _savegpr_25
    li r0, 0x1
    mr. r30, r4
    stw r0, 0xc(r1)
    mr r29, r3
    mr r31, r5
    stw r0, 0x8(r1)
    bne lbl_801D208C
    la r3, lbl_80276F30(r13)
    li r4, 0x650
    la r5, lbl_80276F4C(r13)
    bl __assert
lbl_801D208C:
    cmplwi r31, 0x0
    bne lbl_801D20A8
    lis r4, lbl_8021B2D0@ha
    la r3, lbl_80276F30(r13)
    addi r5, r4, lbl_8021B2D0@l
    li r4, 0x651
    bl __assert
lbl_801D20A8:
    addi r3, r1, 0x10
    li r4, 0x0
    li r5, 0x2c
    bl memset
    cmplwi r29, 0x0
    bne lbl_801D20C8
    li r0, 0x0
    b lbl_801D20F0
lbl_801D20C8:
    addis r0, r29, 0x1
    cmplwi r0, 0xffff
    bne lbl_801D20DC
    li r0, 0x2
    b lbl_801D20F0
lbl_801D20DC:
    cmplwi r0, 0xfffe
    bne lbl_801D20EC
    li r0, 0x3
    b lbl_801D20F0
lbl_801D20EC:
    lwz r0, 0x0(r29)
lbl_801D20F0:
    cmpwi r0, 0x4
    beq lbl_801D2118
    bge lbl_801D2124
    cmpwi r0, 0x1
    beq lbl_801D2108
    b lbl_801D2124
lbl_801D2108:
    lwz r3, 0x8(r29)
    addi r0, r3, 0x1
    stw r0, 0x8(r29)
    b lbl_801D2124
lbl_801D2118:
    lbz r3, 0x10(r29)
    addi r0, r3, 0x1
    stb r0, 0x10(r29)
lbl_801D2124:
    cmplwi r29, 0x0
    bne lbl_801D2134
    li r0, 0x0
    b lbl_801D215C
lbl_801D2134:
    addis r0, r29, 0x1
    cmplwi r0, 0xffff
    bne lbl_801D2148
    li r0, 0x2
    b lbl_801D215C
lbl_801D2148:
    cmplwi r0, 0xfffe
    bne lbl_801D2158
    li r0, 0x3
    b lbl_801D215C
lbl_801D2158:
    lwz r0, 0x0(r29)
lbl_801D215C:
    cmpwi r0, 0x4
    beq lbl_801D2184
    bge lbl_801D2190
    cmpwi r0, 0x1
    beq lbl_801D2174
    b lbl_801D2190
lbl_801D2174:
    lwz r3, 0x14(r29)
    addi r0, r3, 0x1
    stw r0, 0x14(r29)
    b lbl_801D2190
lbl_801D2184:
    lbz r3, 0x10(r29)
    addi r0, r3, 0x1
    stb r0, 0x10(r29)
lbl_801D2190:
    mr r3, r29
    bl HSD_TExpSimplify
    mr r3, r29
    addi r4, r1, 0xbc
    bl HSD_TExpMakeDag
    mr r27, r3
    addi r4, r1, 0xbc
    addi r5, r1, 0x3c
    addi r6, r1, 0x10
    bl HSD_TExpSchedule
    lis r3, lbl_8021B5AC@ha
    addi r26, r1, 0x3c
    addi r28, r3, lbl_8021B5AC@l
    li r25, 0x0
    b lbl_801D21F8
lbl_801D21CC:
    lwz r3, 0x0(r26)
    addi r4, r1, 0x10
    bl TExpAssignReg
    cmpwi r3, 0x0
    bge lbl_801D21F0
    mr r5, r28
    la r3, lbl_80276F30(r13)
    li r4, 0x671
    bl __assert
lbl_801D21F0:
    addi r26, r26, 0x4
    addi r25, r25, 0x1
lbl_801D21F8:
    cmpw r25, r27
    blt lbl_801D21CC
    subi r27, r27, 0x1
    addi r26, r1, 0x3c
    slwi r0, r27, 2
    add r26, r26, r0
    b lbl_801D2224
lbl_801D2214:
    lwz r3, 0x0(r26)
    bl HSD_TExpSimplify2
    subi r26, r26, 0x4
    subi r27, r27, 0x1
lbl_801D2224:
    cmpwi r27, 0x0
    bge lbl_801D2214
    mr r3, r29
    addi r4, r1, 0xbc
    bl HSD_TExpMakeDag
    addi r4, r1, 0xbc
    mr r26, r3
    addi r5, r1, 0x3c
    addi r6, r1, 0x10
    bl HSD_TExpSchedule
    li r27, 0x0
    addi r29, r1, 0x3c
    stw r27, 0x0(r30)
    b lbl_801D22A8
lbl_801D225C:
    li r3, 0x78
    bl hsdAllocMemPiece
    mr r0, r3
    mr r3, r27
    mr r25, r0
    bl HSD_Index2TevStage
    subf r0, r27, r26
    stw r3, 0x8(r25)
    slwi r3, r0, 2
    mr r4, r25
    subi r0, r3, 0x4
    addi r5, r1, 0xc
    lwzx r3, r29, r0
    addi r6, r1, 0x8
    bl TExp2TevDesc
    lwz r0, 0x0(r30)
    addi r27, r27, 0x1
    stw r0, 0x0(r25)
    stw r25, 0x0(r30)
lbl_801D22A8:
    cmpw r27, r26
    blt lbl_801D225C
    lwz r3, 0x0(r31)
    li r4, 0x1
    li r5, 0x1
    bl HSD_TExpFreeList
    stw r3, 0x0(r31)
    li r4, 0x4
    li r5, 0x0
    lwz r3, 0x0(r31)
    bl HSD_TExpFreeList
    stw r3, 0x0(r31)
    mr r3, r26
    addi r11, r1, 0x5e0
    bl _restgpr_25
    lwz r0, 0x5e4(r1)
    mtlr r0
    addi r1, r1, 0x5e0
    blr
}

asm void HSD_TExpFreeTevDesc() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    b lbl_801D2318
lbl_801D2308:
    lwz r31, 0x0(r3)
    li r4, 0x78
    bl hsdFreeMemPiece
    mr r3, r31
lbl_801D2318:
    cmplwi r3, 0x0
    bne lbl_801D2308
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (02/10/26 14:38) — T5.47: C del port de las expresiones TEV de HSD (texp.c). Las TExp viven en RAM de consola
 * (piezas de hsdAllocMemPiece: etapa 0x6C B, constante 0x14 B) encadenadas en una lista cuya cabeza es un puntero de
 * consola (gu32); las entradas pueden ser HSD_TEXP_TEX/HSD_TEXP_RAS (-1/-2), que se guardan tal cual (GA_RAW).
 * HSD_TExpCompile asigna registros y konst (TExpAssignReg), convierte cada etapa en un HSD_TevDesc (TExp2TevDesc) y
 * libera lo que sobra; HSD_TExpSetupTev sube las constantes a GX (HSD_TExpSetReg) y prepara las etapas. Las llamadas a
 * GX son shims del port (render en F7). Varios asertos del original son raros (HSD_Panic de konst cuando kcsel YA es el
 * mismo; FreeList sin «all» solo mira c_ref) y se conservan tal cual. */
#include "sysdolphin/texp.h"
#include "sysdolphin/initialize.h" /* GXColor */
#include "guest/ppcfp.h"

extern char lbl_80276F30[];      /* "texp.c" */
extern char lbl_80276F38[];      /* "texp" */
extern char lbl_80276F40[];      /* "0" */
extern char lbl_80276F44[];      /* "desc" */
extern char lbl_80276F4C[];      /* "tevdesc" */
extern char lbl_8021B2D0[];      /* "texp_list"; desde +0x28 cadenas de asertos; +0x2E8 c_dst/a_dst → GXTevRegID
                                  * {1, 2, 3, 0}; +0x330 GXTevKColorID {0-3}; +0x340 GXTevRegID de los registros 4-6 */
extern char lbl_8021B2DC[];      /* "texp->cnst.ctype == type" */
extern char lbl_8021B2F8[];      /* "HSD_TExpGetType(texp) == HSD_TE_TEV" */
extern char lbl_8021B5AC[];      /* "val >= 0" */
extern gu32 lbl_8021B4EC[];      /* registro 4-7 → GX_CC_A0/A1/A2/APREV {3, 5, 7, 1} */
extern gu32 lbl_8021B4FC[];      /* registro 4-7 → GX_CC_C0/C1/C2/CPREV {2, 4, 6, 0} */
extern gu32 lbl_8021B50C[];      /* registro 4-7 → GX_CA_A0/A1/A2/APREV {1, 2, 3, 0} */
extern gu32 lbl_8021B51C[];      /* [konst 0-3][componente 0-3] → GX_TEV_KCSEL_Kn_{R,G,B,A} */
extern gu32 lbl_8021B55C[];      /* konst 0-3 → GX_TEV_KCSEL_Kn (RGB) */
extern gu32 lbl_8021B56C[];      /* [konst 0-3][componente 0-3] → GX_TEV_KASEL_Kn_{R,G,B,A} */
extern const gf32 lbl_8027C2B8;  /* 255.0f */
extern const gf64 lbl_8027C2C0;  /* 255.0 */

void __assert(char* file, int line, char* cond);
void HSD_Panic(char* file, int line, char* msg);
void* hsdAllocMemPiece(s32 size);
void hsdFreeMemPiece(void* p, s32 size);
void HSD_StateInvalidate(int what);
void GXPixModeSync(void);
void GXSetTevKColor(u32 id, GXColor color);
void GXSetTevColor(u32 id, GXColor color);
s32 HSD_TExpSimplify(HSD_TExp* texp);                                     /* texpopt.c */
void HSD_TExpSimplify2(HSD_TExp* texp);                                   /* texpopt.c */
s32 HSD_TExpMakeDag(HSD_TExp* root, void* dags);                          /* texpdag.c */
void HSD_TExpSchedule(s32 num, void* dags, gu32* order, HSD_TExpRes* res); /* texpdag.c */

#define TEV(p)  ((HSD_TETev*)(p))
#define CNST(p) ((HSD_TECnst*)(p))
/* entrada idx de una etapa (base 0x24 color, 0x44 alfa); índice de 32 bits como el asm */
#define TEVIN(tev, base, idx) DP(HSD_TevInput, GADDR(tev) + (base) + (u32)(idx) * 8)
/* palabra de una tabla del DOL a un desplazamiento en bytes (u32: puede salirse de la tabla como en el asm) */
#define TBLW(tbl, off) (((gu32*)((u8*)(tbl) + (u32)(off)))->v)

s32 HSD_TExpGetType(HSD_TExp* texp) {
    u32 a = GA_RAW(texp);

    if (a == 0) return HSD_TE_END;
    if (a == HSD_TEXP_TEX) return HSD_TE_TEX;
    if (a == HSD_TEXP_RAS) return HSD_TE_RAS;
    return DP(HSD_TExp, a)->type;
}

/* sel 1 (HSD_TE_RGB) cuenta en c_ref; cualquier otro, en a_ref */
void HSD_TExpRef(HSD_TExp* texp, u8 sel) {
    switch (HSD_TExpGetType(texp)) {
    case HSD_TE_TEV:
        if (sel == 1) TEV(texp)->c_ref++;
        else TEV(texp)->a_ref++;
        break;
    case HSD_TE_CNST:
        CNST(texp)->ref++;
        break;
    }
}

/* al quedarse una etapa sin referencias suelta sus 8 entradas (el asm lleva dos niveles de la recursión en línea) */
void HSD_TExpUnref(HSD_TExp* texp, u8 sel) {
    s32 i;

    switch (HSD_TExpGetType(texp)) {
    case HSD_TE_TEV: {
        HSD_TETev* t = TEV(texp);

        if (sel == 1) {
            if (t->c_ref != 0) t->c_ref--;
        } else {
            if (t->a_ref != 0) t->a_ref--;
        }
        if (t->c_ref == 0 && t->a_ref == 0) {
            for (i = 0; i < 4; i++) {
                HSD_TExpUnref(GP_RAW(HSD_TExp, t->c_in[i].exp), t->c_in[i].sel);
                HSD_TExpUnref(GP_RAW(HSD_TExp, t->a_in[i].exp), t->a_in[i].sel);
            }
        }
        break;
    }
    case HSD_TE_CNST:
        if (CNST(texp)->ref != 0) CNST(texp)->ref--;
        break;
    }
}

/* HSD_TExpFree (en línea en el asm) */
static void texp_free(HSD_TExp* t) {
    switch (HSD_TExpGetType(t)) {
    case HSD_TE_TEV:
        hsdFreeMemPiece((void*)t, 0x6C);
        break;
    case HSD_TE_CNST:
        hsdFreeMemPiece((void*)t, 0x14);
        break;
    }
}

/* libera de la lista las TExp del tipo pedido (7 = todas): con all, todas; sin all, solo las que no tienen
 * referencias (antes suelta las etapas con c_ref 0). Devuelve la nueva cabeza. */
HSD_TExp* HSD_TExpFreeList(HSD_TExp* texp_list, s32 type, s32 all) {
    gu32 head;
    gu32* handle = &head;

    head.v = GADDR(texp_list);
    if (all) {
        while (handle->v != 0) {
            HSD_TExp* t = DP(HSD_TExp, handle->v);

            if (type == HSD_TE_ALL || t->type == type) {
                s32 tt = t->type;

                if (tt == HSD_TE_TEV || tt == HSD_TE_CNST) {
                    u32 next = t->next;

                    texp_free(t);
                    handle->v = next;
                    continue;
                }
                __assert(lbl_80276F30, 0xDC, lbl_80276F40);
            }
            handle = (gu32*)(DP(u8, handle->v) + 4);
        }
    } else {
        if (type == HSD_TE_ALL || type == HSD_TE_TEV) {
            HSD_TExp* t;

            for (t = texp_list; t != NULL; t = DP(HSD_TExp, t->next)) {
                if (t->type == HSD_TE_TEV && TEV(t)->c_ref == 0) {
                    HSD_TExpUnref(t, 1);
                    HSD_TExpUnref(t, 5);
                }
            }
        }
        while (handle->v != 0) {
            HSD_TExp* t = DP(HSD_TExp, handle->v);

            if (type == HSD_TE_ALL || t->type == type) {
                s32 tt = t->type;
                s32 unused = 0;

                if (tt == HSD_TE_TEV) unused = TEV(t)->c_ref == 0 && TEV(t)->a_ref == 0;
                else if (tt == HSD_TE_CNST) unused = CNST(t)->ref == 0;
                else __assert(lbl_80276F30, 0x10C, lbl_80276F40);
                if (unused) {
                    u32 next = t->next;

                    texp_free(t);
                    handle->v = next;
                    continue;
                }
            }
            handle = (gu32*)(DP(u8, handle->v) + 4);
        }
    }
    return DP(HSD_TExp, head.v);
}

/* etapa nueva al principio de la lista: todo a 0xFF (sin fijar) salvo referencias, textura y entradas */
HSD_TExp* HSD_TExpTev(gu32* list) {
    HSD_TETev* t;

    if (list == NULL) __assert(lbl_80276F30, 0x127, lbl_8021B2D0);
    t = (HSD_TETev*)hsdAllocMemPiece(0x6C);
    if (t == NULL) __assert(lbl_80276F30, 0x3F, lbl_80276F38);
    memset(t, 0xFF, 0x6C);
    t->type = HSD_TE_TEV;
    t->next = list->v;
    list->v = GADDR(t);
    t->c_ref = 0;
    t->a_ref = 0;
    t->tex = 0;
    t->c_in[0].exp = 0;
    t->a_in[0].exp = 0;
    t->c_in[1].exp = 0;
    t->a_in[1].exp = 0;
    t->c_in[2].exp = 0;
    t->a_in[2].exp = 0;
    t->c_in[3].exp = 0;
    t->a_in[3].exp = 0;
    return (HSD_TExp*)t;
}

/* constante: reutiliza la de la lista con el mismo valor y componente; HSD_TE_0 (7) no crea nada */
HSD_TExp* HSD_TExpCnst(void* val, u32 comp, u32 ctype, gu32* list) {
    HSD_TECnst* c;

    if (list == NULL) __assert(lbl_80276F30, 0x16A, lbl_8021B2D0);
    for (c = DP(HSD_TECnst, list->v); c != NULL; c = DP(HSD_TECnst, c->next)) {
        if (c->type == HSD_TE_CNST && c->val == GA_RAW(val) && (u32)c->comp == comp) {
            if ((u32)c->ctype != ctype) __assert(lbl_80276F30, 0x171, lbl_8021B2DC);
            return (HSD_TExp*)c;
        }
    }
    if (comp == 7) return NULL;
    c = (HSD_TECnst*)hsdAllocMemPiece(0x14);
    if (c == NULL) __assert(lbl_80276F30, 0x47, lbl_80276F38);
    c->type = HSD_TE_CNST;
    c->next = list->v;
    list->v = GADDR(c);
    c->ref = 0;
    c->val = GADDR(val);
    c->comp = (u8)comp;
    c->ctype = (u8)ctype;
    c->reg = 0xFF;
    c->idx = 0xFF;
    c->pad11[0] = 0;
    return (HSD_TExp*)c;
}

/* bias y escala solo con ADD/SUB (op 0/1) */
void HSD_TExpColorOp(HSD_TExp* texp, u32 op, u32 bias, u32 scale, u32 clamp) {
    HSD_TETev* t = DP(HSD_TETev, GA_RAW(texp));

    if (texp == NULL) __assert(lbl_80276F30, 0x19A, lbl_80276F38);
    if (HSD_TExpGetType(texp) != HSD_TE_TEV) __assert(lbl_80276F30, 0x19B, lbl_8021B2F8);
    t->c_op = (u8)op;
    t->c_clamp = (u8)clamp != 0;
    if ((s32)op == 0 || (s32)op == 1) {
        t->c_bias = (u8)bias;
        t->c_scale = (u8)scale;
    } else {
        t->c_bias = 0;
        t->c_scale = 0;
    }
}

void HSD_TExpAlphaOp(HSD_TExp* texp, u32 op, u32 bias, u32 scale, u32 clamp) {
    HSD_TETev* t = DP(HSD_TETev, GA_RAW(texp));

    if (texp == NULL) __assert(lbl_80276F30, 0x1B4, lbl_80276F38);
    if (HSD_TExpGetType(texp) != HSD_TE_TEV) __assert(lbl_80276F30, 0x1B5, lbl_8021B2F8);
    t->a_op = (u8)op;
    t->a_clamp = (u8)clamp != 0;
    if ((s32)op == 0 || (s32)op == 1) {
        t->a_bias = (u8)bias;
        t->a_scale = (u8)scale;
    } else {
        t->a_bias = 0;
        t->a_scale = 0;
    }
}

/* entrada de color idx: 7 cero, 8 uno (GX_CC_ONE), 12 medio (GX_CC_HALF), 9-11/13-15 konst (kcsel 7-5/3-1); si no,
 * según el tipo de exp: etapa (sel RGB/A, con referencia), constante (sel = su componente, con referencia), textura
 * (GX_CC_TEXC/TEXA y swap) o rasterizado (GX_CC_RASC/RASA y swap). Suelta la entrada anterior. */
void HSD_TExpColorInSub(HSD_TETev* tev, u32 sel_, HSD_TExp* exp, s32 idx) {
    s32 sel = (s32)sel_;
    HSD_TevInput* in = TEVIN(tev, 0x24, idx);
    u8 old_sel = in->sel;
    u32 old_exp = in->exp;

    in->type = (u8)HSD_TExpGetType(exp);
    in->sel = (u8)sel;
    in->exp = GA_RAW(exp);
    in->arg = 0xFF;
    switch (sel) {
    case 7:
        in->arg = 0xF;
        in->type = 0;
        in->exp = 0;
        goto end;
    case 8:
        in->arg = 0xC;
        in->type = HSD_TE_IMM;
        in->exp = 0;
        goto end;
    case 12:
        in->arg = 0xD;
        in->type = HSD_TE_IMM;
        in->exp = 0;
        goto end;
    case 9: case 10: case 11: case 13: case 14: case 15: {
        u8 kcsel;

        in->arg = 0xE;
        switch (sel) {
        case 9: kcsel = 7; break;
        case 10: kcsel = 6; break;
        case 11: kcsel = 5; break;
        case 13: kcsel = 3; break;
        case 14: kcsel = 2; break;
        default: kcsel = 1; break;
        }
        if (tev->kcsel == 0xFF) tev->kcsel = kcsel;
        else if (tev->kcsel == kcsel) HSD_Panic(lbl_80276F30, 0x1F9, lbl_8021B2D0 + 0x4C); /* sic: igual, no distinto */
        in->type = HSD_TE_KONST;
        goto end;
    }
    }
    switch (in->type) {
    case HSD_TE_END:
        in->type = 0;
        in->sel = 7;
        in->arg = 0xF;
        break;
    case HSD_TE_TEV:
        if (!(sel == 1 || sel == 5)) __assert(lbl_80276F30, 0x209, lbl_8021B2D0 + 0x74);
        if (!(idx == 3 || sel != 1 || DP(HSD_TETev, GA_RAW(exp))->c_clamp != 0))
            __assert(lbl_80276F30, 0x20B, lbl_8021B2D0 + 0x9C);
        if (!(idx == 3 || sel != 5 || DP(HSD_TETev, GA_RAW(exp))->a_clamp != 0))
            __assert(lbl_80276F30, 0x20C, lbl_8021B2D0 + 0xD0);
        HSD_TExpRef(GP_RAW(HSD_TExp, in->exp), in->sel);
        break;
    case HSD_TE_CNST:
        in->sel = DP(HSD_TECnst, GA_RAW(exp))->comp;
        HSD_TExpRef(GP_RAW(HSD_TExp, in->exp), in->sel);
        break;
    case HSD_TE_TEX: {
        u8 swap = 0xFF;

        switch (sel) {
        case 1: in->arg = 8; swap = 0; break;
        case 2: in->arg = 8; swap = 1; break;
        case 3: in->arg = 8; swap = 2; break;
        case 4: in->arg = 8; swap = 3; break;
        case 5: in->arg = 9; break;
        default: __assert(lbl_80276F30, 0x22F, lbl_80276F40); break;
        }
        if (tev->tex_swap == 0xFF) tev->tex_swap = swap;
        else if (!(swap == 0xFF || tev->tex_swap == swap)) __assert(lbl_80276F30, 0x234, lbl_8021B2D0 + 0x100);
        break;
    }
    case HSD_TE_RAS: {
        u8 swap = 0xFF;

        switch (sel) {
        case 1: in->arg = 0xA; swap = 0; break;
        case 2: in->arg = 0xA; swap = 1; break;
        case 3: in->arg = 0xA; swap = 2; break;
        case 4: in->arg = 0xA; swap = 3; break;
        case 5: in->arg = 0xB; break;
        default: __assert(lbl_80276F30, 0x25F, lbl_80276F40); break;
        }
        if (tev->ras_swap == 0xFF) tev->ras_swap = swap;
        else if (!(swap == 0xFF || tev->ras_swap == swap)) __assert(lbl_80276F30, 0x264, lbl_8021B2D0 + 0x130);
        break;
    }
    default:
        __assert(lbl_80276F30, 0x276, lbl_80276F40);
        break;
    }
end:
    HSD_TExpUnref(GP_RAW(HSD_TExp, old_exp), old_sel);
}

void HSD_TExpColorIn(HSD_TExp* texp, u32 sel_a, HSD_TExp* exp_a, u32 sel_b, HSD_TExp* exp_b, u32 sel_c,
                     HSD_TExp* exp_c, u32 sel_d, HSD_TExp* exp_d) {
    if (texp == NULL) __assert(lbl_80276F30, 0x2B5, lbl_80276F38);
    if (HSD_TExpGetType(texp) != HSD_TE_TEV) __assert(lbl_80276F30, 0x2B6, lbl_8021B2F8);
    HSD_TExpColorInSub(TEV(texp), sel_a, exp_a, 0);
    HSD_TExpColorInSub(TEV(texp), sel_b, exp_b, 1);
    HSD_TExpColorInSub(TEV(texp), sel_c, exp_c, 2);
    HSD_TExpColorInSub(TEV(texp), sel_d, exp_d, 3);
}

/* entrada de alfa idx: 7 cero, 8-15 konst (kasel 0, 7-1); si no, según el tipo de exp (todas con sel A, salvo la
 * constante, que admite A o X y se fija en X). Suelta la entrada anterior. */
void HSD_TExpAlphaInSub(HSD_TETev* tev, u32 sel_, HSD_TExp* exp, s32 idx) {
    s32 sel = (s32)sel_;
    HSD_TevInput* in = TEVIN(tev, 0x44, idx);
    u8 old_sel = in->sel;
    u32 old_exp = in->exp;

    in->sel = (u8)sel;
    in->exp = GA_RAW(exp);
    in->type = (u8)HSD_TExpGetType(exp);
    in->arg = 0xFF;
    if (sel == 7) {
        in->type = 0;
        in->arg = 7;
        in->exp = 0;
        goto end;
    }
    if (sel > 7 && sel < 16) {
        u8 ksel;

        in->exp = 0;
        in->arg = 6;
        switch (sel) {
        case 9: ksel = 7; break;
        case 10: ksel = 6; break;
        case 11: ksel = 5; break;
        case 12: ksel = 4; break;
        case 13: ksel = 3; break;
        case 14: ksel = 2; break;
        case 15: ksel = 1; break;
        default: ksel = 0; break;
        }
        if (tev->kasel == 0xFF) tev->kasel = ksel;
        else if (tev->kasel != ksel) __assert(lbl_80276F30, 0x2EE, lbl_8021B2D0 + 0x17C);
        in->type = HSD_TE_KONST;
        goto end;
    }
    switch (in->type) {
    case HSD_TE_END:
        in->exp = 0;
        in->type = 0;
        in->sel = 7;
        in->arg = 7;
        break;
    case HSD_TE_TEV:
        if (sel != 5) __assert(lbl_80276F30, 0x305, lbl_8021B2D0 + 0x190);
        if (!(idx == 3 || DP(HSD_TETev, GA_RAW(exp))->a_clamp != 0)) __assert(lbl_80276F30, 0x306, lbl_8021B2D0 + 0x1A0);
        HSD_TExpRef(GP_RAW(HSD_TExp, in->exp), in->sel);
        break;
    case HSD_TE_CNST:
        if (!(sel == 5 || sel == 6)) __assert(lbl_80276F30, 0x30A, lbl_8021B2D0 + 0x1C0);
        if (DP(HSD_TECnst, GA_RAW(exp))->comp != 6) __assert(lbl_80276F30, 0x30B, lbl_8021B2D0 + 0x1E4);
        in->sel = 6;
        HSD_TExpRef(GP_RAW(HSD_TExp, in->exp), in->sel);
        break;
    case HSD_TE_TEX:
        if (sel != 5) __assert(lbl_80276F30, 0x310, lbl_8021B2D0 + 0x190);
        in->arg = 4;
        break;
    case HSD_TE_RAS:
        if (sel != 5) __assert(lbl_80276F30, 0x314, lbl_8021B2D0 + 0x190);
        in->arg = 5;
        break;
    default:
        __assert(lbl_80276F30, 0x318, lbl_80276F40);
        break;
    }
end:
    HSD_TExpUnref(GP_RAW(HSD_TExp, old_exp), old_sel);
}

void HSD_TExpAlphaIn(HSD_TExp* texp, u32 sel_a, HSD_TExp* exp_a, u32 sel_b, HSD_TExp* exp_b, u32 sel_c,
                     HSD_TExp* exp_c, u32 sel_d, HSD_TExp* exp_d) {
    if (texp == NULL) __assert(lbl_80276F30, 0x337, lbl_80276F38);
    if (HSD_TExpGetType(texp) != HSD_TE_TEV) __assert(lbl_80276F30, 0x338, lbl_8021B2F8);
    HSD_TExpAlphaInSub(TEV(texp), sel_a, exp_a, 0);
    HSD_TExpAlphaInSub(TEV(texp), sel_b, exp_b, 1);
    HSD_TExpAlphaInSub(TEV(texp), sel_c, exp_c, 2);
    HSD_TExpAlphaInSub(TEV(texp), sel_d, exp_d, 3);
}

/* textura (HSD_TObj) y canal de color de la etapa */
void HSD_TExpOrder(HSD_TExp* texp, void* tobj, u32 chan) {
    HSD_TETev* t = DP(HSD_TETev, GA_RAW(texp));

    if (texp == NULL) __assert(lbl_80276F30, 0x347, lbl_80276F38);
    if (HSD_TExpGetType(texp) != HSD_TE_TEV) __assert(lbl_80276F30, 0x348, lbl_8021B2F8);
    t->tex = GADDR(tobj);
    t->chan = chan == 0xFF ? 0xFF : (u8)chan;
}

/* constante de color en un registro TEV (4-7): la ya asignada o el primero libre (alfa si la constante es X) */
s32 AssignColorReg(HSD_TETev* tev, s32 idx, HSD_TExpRes* res) {
    HSD_TevInput* in = TEVIN(tev, 0x24, idx);
    HSD_TECnst* cnst = DP(HSD_TECnst, in->exp);
    s32 i;

    if (cnst->reg != 0xFF) {
        if (cnst->reg < 4) return -1;
        in->type = HSD_TE_IMM;
        if (cnst->comp == 6) in->arg = (u8)TBLW(lbl_8021B4EC, cnst->reg * 4 - 0x10);
        else in->arg = (u8)TBLW(lbl_8021B4FC, cnst->reg * 4 - 0x10);
        return 0;
    }
    if (cnst->comp == 6) {
        for (i = 4; i < 8; i++) {
            if (res->reg[i].alpha == 0) {
                res->reg[i].alpha = 1;
                cnst->reg = (u8)i;
                cnst->idx = 3;
                in->type = HSD_TE_IMM;
                in->arg = (u8)TBLW(lbl_8021B4EC, i * 4 - 0x10);
                return 0;
            }
        }
    } else {
        for (i = 4; i < 8; i++) {
            if (res->reg[i].color == 0) {
                res->reg[i].color = 3;
                cnst->reg = (u8)i;
                cnst->idx = 0;
                in->type = HSD_TE_IMM;
                in->arg = (u8)TBLW(lbl_8021B4FC, i * 4 - 0x10);
                return 0;
            }
        }
    }
    return -1;
}

/* constante de color en un konst (0-3): X ocupa el alfa de K1-K3 o una componente de K0-K3; RGB, un konst entero */
s32 AssignColorKonst(HSD_TETev* tev, s32 idx, HSD_TExpRes* res) {
    HSD_TevInput* in = TEVIN(tev, 0x24, idx);
    HSD_TECnst* cnst = DP(HSD_TECnst, in->exp);
    u8 reg = cnst->reg;
    s32 i;

    if (reg != 0xFF) {
        if (reg >= 4) return -1;
        if (cnst->comp == 6) tev->kcsel = (u8)TBLW(lbl_8021B51C, reg * 16 + cnst->idx * 4);
        else tev->kcsel = (u8)TBLW(lbl_8021B55C, reg * 4);
        in->type = HSD_TE_KONST;
        in->arg = 0xE;
        return 0;
    }
    if (cnst->comp == 6) {
        for (i = 1; i < 4; i++) {
            if (res->reg[i].alpha == 0) {
                res->reg[i].alpha = 1;
                cnst->reg = (u8)i;
                cnst->idx = 3;
                tev->kcsel = (u8)TBLW(lbl_8021B51C, cnst->reg * 16 + cnst->idx * 4);
                in->type = HSD_TE_KONST;
                in->arg = 0xE;
                return 0;
            }
        }
        for (i = 0; i < 4; i++) {
            if (res->reg[i].color < 3) {
                u8 c;

                cnst->reg = (u8)i;
                c = res->reg[i].color;
                res->reg[i].color = c + 1;
                cnst->idx = c;
                tev->kcsel = (u8)TBLW(lbl_8021B51C, cnst->reg * 16 + cnst->idx * 4);
                in->type = HSD_TE_KONST;
                in->arg = 0xE;
                return 0;
            }
        }
        return -1;
    }
    for (i = 0; i < 4; i++) {
        if (res->reg[i].color == 0) {
            res->reg[i].color = 3;
            cnst->reg = (u8)i;
            cnst->idx = 0;
            tev->kcsel = (u8)TBLW(lbl_8021B55C, cnst->reg * 4);
            in->type = HSD_TE_KONST;
            in->arg = 0xE;
            return 0;
        }
    }
    return -1;
}

/* constante de alfa en un konst (0-3) */
s32 AssignAlphaKonst(HSD_TETev* tev, s32 idx, HSD_TExpRes* res) {
    HSD_TevInput* in = TEVIN(tev, 0x44, idx);
    HSD_TECnst* cnst = DP(HSD_TECnst, in->exp);
    u8 reg = cnst->reg;
    s32 i;

    if (reg != 0xFF) {
        if (reg >= 4) return -1;
        tev->kasel = (u8)TBLW(lbl_8021B56C, reg * 16 + cnst->idx * 4);
        in->type = HSD_TE_KONST;
        in->arg = 6;
        return 0;
    }
    for (i = 1; i < 4; i++) {
        if (res->reg[i].alpha == 0) {
            res->reg[i].alpha = 1;
            cnst->reg = (u8)i;
            cnst->idx = 3;
            tev->kasel = (u8)TBLW(lbl_8021B56C, cnst->reg * 16 + cnst->idx * 4);
            in->type = HSD_TE_KONST;
            in->arg = 6;
            return 0;
        }
    }
    for (i = 0; i < 4; i++) {
        if (res->reg[i].color < 3) {
            u8 c;

            cnst->reg = (u8)i;
            c = res->reg[i].color;
            res->reg[i].color = c + 1;
            cnst->idx = c;
            tev->kasel = (u8)TBLW(lbl_8021B56C, cnst->reg * 16 + cnst->idx * 4);
            in->type = HSD_TE_KONST;
            in->arg = 6;
            return 0;
        }
    }
    return -1;
}

/* AssignAlphaReg (en línea en TExpAssignReg): constante de alfa en el alfa de un registro TEV (4-7) */
static s32 assign_alpha_reg(HSD_TETev* tev, s32 idx, HSD_TExpRes* res) {
    HSD_TevInput* in = TEVIN(tev, 0x44, idx);
    HSD_TECnst* cnst = DP(HSD_TECnst, in->exp);
    s32 i;

    if (cnst->reg != 0xFF) {
        if (cnst->reg < 4) return -1;
        in->type = HSD_TE_IMM;
        in->arg = (u8)TBLW(lbl_8021B50C, cnst->reg * 4 - 0x10);
        return 0;
    }
    for (i = 4; i < 8; i++) {
        if (res->reg[i].alpha == 0) {
            res->reg[i].alpha = 1;
            cnst->reg = (u8)i;
            cnst->idx = 3;
            in->type = HSD_TE_IMM;
            in->arg = (u8)TBLW(lbl_8021B50C, i * 4 - 0x10);
            return 0;
        }
    }
    return -1;
}

/* registros/konst de las entradas constantes de una etapa. Si la etapa ya usa konst, todo a registros; si es una
 * copia simple (ADD de 0 + 0 + d sin bias ni escala) con d constante, d prefiere registro; si no, konst primero. */
s32 TExpAssignReg(HSD_TETev* tev, HSD_TExpRes* res) {
    s32 i, val;

    if (tev->c_ref > 0) {
        if (tev->kcsel != 0xFF) {
            for (i = 0; i < 4; i++) {
                if (tev->c_in[i].type == HSD_TE_CNST) {
                    val = AssignColorReg(tev, i, res);
                    if (val < 0) {
                        __assert(lbl_80276F30, 0x47D, lbl_8021B5AC);
                        return val;
                    }
                }
            }
        } else if (tev->c_op == 0 && tev->c_in[0].sel == 7 && tev->c_in[1].sel == 7 && tev->c_bias == 0 &&
                   tev->c_scale == 0 && tev->c_in[3].type == HSD_TE_CNST) {
            if (AssignColorReg(tev, 3, res) < 0) {
                val = AssignColorKonst(tev, 3, res);
                if (val < 0) {
                    __assert(lbl_80276F30, 0x489, lbl_8021B5AC);
                    return val;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (tev->c_in[i].type == HSD_TE_CNST && AssignColorKonst(tev, i, res) < 0) {
                    val = AssignColorReg(tev, i, res);
                    if (val < 0) {
                        __assert(lbl_80276F30, 0x496, lbl_8021B5AC);
                        return val;
                    }
                }
            }
        }
    }
    if (tev->a_ref > 0) {
        if (tev->kasel != 0xFF) {
            for (i = 0; i < 4; i++) {
                if (tev->a_in[i].type == HSD_TE_CNST) {
                    val = assign_alpha_reg(tev, i, res);
                    if (val < 0) {
                        __assert(lbl_80276F30, 0x4AF, lbl_8021B5AC);
                        return val;
                    }
                }
            }
        } else if (tev->a_op == 0 && tev->a_in[0].sel == 7 && tev->a_in[1].sel == 7 && tev->a_bias == 0 &&
                   tev->a_scale == 0 && tev->a_in[3].type == HSD_TE_CNST) {
            if (assign_alpha_reg(tev, 3, res) < 0) {
                val = AssignAlphaKonst(tev, 3, res);
                if (val < 0) {
                    __assert(lbl_80276F30, 0x4BB, lbl_8021B5AC);
                    return val;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (tev->a_in[i].type == HSD_TE_CNST && AssignAlphaKonst(tev, i, res) < 0) {
                    val = assign_alpha_reg(tev, i, res);
                    if (val < 0) {
                        __assert(lbl_80276F30, 0x4C8, lbl_8021B5AC);
                        return val;
                    }
                }
            }
        }
    }
    return 0;
}

static u32 ff_or(u8 v, u32 dflt) {
    return v == 0xFF ? dflt : v;
}

/* etapa → descriptor TEV. Color/alfa sin usar pasan el registro previo (la primera vez, cero); un destino PREV
 * hace que las siguientes ya no partan de cero. */
void TExp2TevDesc(HSD_TETev* tev, HSD_TevDesc* desc, gs32* init_cprev, gs32* init_aprev) {
    if (tev == NULL) __assert(lbl_80276F30, 0x509, lbl_80276F38);
    if (desc == NULL) __assert(lbl_80276F30, 0x50A, lbl_80276F44);
    if (HSD_TExpGetType((HSD_TExp*)tev) != HSD_TE_TEV) __assert(lbl_80276F30, 0x50B, lbl_8021B2D0 + 0x28);
    desc->next = 0;
    desc->flags = 1;
    desc->tobj = tev->tex;
    if (tev->tex == 0) {
        desc->coord = 0xFF;
        desc->map = 0xFF;
    }
    desc->color = tev->chan;
    desc->ras_swap = ff_or(tev->ras_swap, 0);
    desc->tex_swap = ff_or(tev->tex_swap, 0);
    desc->kcsel = ff_or(tev->kcsel, 0);
    desc->kasel = ff_or(tev->kasel, 0);
    {
        u8 op = tev->c_op;

        if (op != 0xFF && (tev->c_ref != 0 || (tev->a_op >= 8 && tev->a_op <= 13))) {
            desc->clr_op = op;
            desc->clr_a = ff_or(tev->c_in[0].arg, 0xF);
            desc->clr_b = ff_or(tev->c_in[1].arg, 0xF);
            desc->clr_c = ff_or(tev->c_in[2].arg, 0xF);
            desc->clr_d = ff_or(tev->c_in[3].arg, 0xF);
            desc->clr_scale = ff_or(tev->c_scale, 0);
            desc->clr_bias = ff_or(tev->c_bias, 0);
            desc->clr_clamp = tev->c_clamp != 0;
            if (tev->c_dst == 0xFF) __assert(lbl_80276F30, 0x54A, lbl_8021B2D0 + 0x2F8);
            desc->clr_out_reg = TBLW(lbl_8021B2D0, 0x2E8 + tev->c_dst * 4);
            if (desc->clr_out_reg == 0) init_cprev->v = 0;
        } else {
            desc->clr_op = 0;
            desc->clr_a = 0xF;
            desc->clr_b = 0xF;
            desc->clr_c = 0xF;
            if (init_cprev->v != 0) {
                init_cprev->v = 0;
                desc->clr_d = 0xF;
            } else {
                desc->clr_d = 0;
            }
            desc->clr_scale = 0;
            desc->clr_bias = 0;
            desc->clr_clamp = 0;
            desc->clr_out_reg = 0;
        }
    }
    {
        u8 op = tev->a_op;

        if (op != 0xFF && tev->a_ref != 0) {
            desc->alpha_op = op;
            desc->alpha_a = ff_or(tev->a_in[0].arg, 7);
            desc->alpha_b = ff_or(tev->a_in[1].arg, 7);
            desc->alpha_c = ff_or(tev->a_in[2].arg, 7);
            desc->alpha_d = ff_or(tev->a_in[3].arg, 7);
            desc->alpha_scale = ff_or(tev->a_scale, 0);
            desc->alpha_bias = ff_or(tev->a_bias, 0);
            desc->alpha_clamp = tev->a_clamp != 0;
            if (tev->a_dst == 0xFF) __assert(lbl_80276F30, 0x56E, lbl_8021B2D0 + 0x314);
            desc->alpha_out_reg = TBLW(lbl_8021B2D0, 0x2E8 + tev->a_dst * 4);
            if (desc->alpha_out_reg == 0) init_aprev->v = 0;
        } else {
            desc->alpha_op = 0;
            desc->alpha_a = 7;
            desc->alpha_b = 7;
            desc->alpha_c = 7;
            if (init_aprev->v != 0) {
                init_aprev->v = 0;
                desc->alpha_d = 7;
            } else {
                desc->alpha_d = 0;
            }
            desc->alpha_scale = 0;
            desc->alpha_bias = 0;
            desc->alpha_clamp = 0;
            desc->alpha_out_reg = 0;
        }
    }
    desc->mode = 0;
}

/* [0, 255] con signo */
static u8 clamp255(s32 x) {
    if (x > 0xFF) return 0xFF;
    return x < 0 ? 0 : (u8)x;
}

/* sube a GX los valores de las constantes asignadas: konst 0-3 (GXSetTevKColor) y registros 4-6 (GXSetTevColor) */
void HSD_TExpSetReg(HSD_TExp* texp) {
    u8 color[8][4];
    u32 done = 0;
    HSD_TECnst* c;
    s32 i;

    /* en el asm es pila sin inicializar: las componentes que ninguna constante fija no tienen valor definido */
    memset(color, 0, sizeof(color));
    for (c = (HSD_TECnst*)texp; c != NULL; c = DP(HSD_TECnst, c->next)) {
        u32 reg;

        if (c->type != HSD_TE_CNST) __assert(lbl_80276F30, 0x586, lbl_8021B2D0 + 0x34C);
        reg = c->reg;
        if (reg >= 8) continue;
        done |= 1u << reg;
        if (c->comp == 1) { /* HSD_TE_RGB */
            s32 r, g, b;

            switch (c->ctype) {
            case 0: {
                u8* v = DP(u8, c->val);

                color[reg][0] = v[0];
                color[reg][1] = v[1];
                color[reg][2] = v[2];
                continue;
            }
            case 2: {
                gu32* v = DP(gu32, c->val);

                color[reg][0] = v[0].v < 0x100 ? (u8)v[0].v : 0xFF;
                color[reg][1] = v[1].v < 0x100 ? (u8)v[1].v : 0xFF;
                color[reg][2] = v[2].v < 0x100 ? (u8)v[2].v : 0xFF;
                continue;
            }
            case 1: {
                gu16* v = DP(gu16, c->val);

                r = v[0].v;
                g = v[1].v;
                b = v[2].v;
                break;
            }
            case 3: {
                gf32* v = DP(gf32, c->val);

                r = PPC_FCTIWZ(PPC_FMULS(lbl_8027C2B8.v, v[0].v));
                g = PPC_FCTIWZ(PPC_FMULS(lbl_8027C2B8.v, v[1].v));
                b = PPC_FCTIWZ(PPC_FMULS(lbl_8027C2B8.v, v[2].v));
                break;
            }
            default: {
                gf64* v = DP(gf64, c->val);

                r = PPC_FCTIWZ(lbl_8027C2C0.v * v[0].v);
                g = PPC_FCTIWZ(lbl_8027C2C0.v * v[1].v);
                b = PPC_FCTIWZ(lbl_8027C2C0.v * v[2].v);
                break;
            }
            }
            color[reg][0] = clamp255(r);
            color[reg][1] = clamp255(g);
            color[reg][2] = clamp255(b);
        } else {
            u8 v;

            switch (c->ctype) {
            case 0: v = *DP(u8, c->val); break;
            case 1: v = clamp255(DP(gu16, c->val)->v); break;
            case 2: v = clamp255((s32)DP(gu32, c->val)->v); break;
            case 3: v = clamp255(PPC_FCTIWZ(PPC_FMULS(lbl_8027C2B8.v, DP(gf32, c->val)->v))); break;
            default: v = clamp255(PPC_FCTIWZ(lbl_8027C2C0.v * DP(gf64, c->val)->v)); break;
            }
            if (reg < 4) {
                switch (c->idx) {
                case 0: color[reg][0] = v; break;
                case 1: color[reg][1] = v; break;
                case 2: color[reg][2] = v; break;
                default: color[reg][3] = v; break;
                }
            } else if (c->idx == 3) {
                color[reg][3] = v;
            } else {
                color[reg][0] = v;
                color[reg][1] = v;
                color[reg][2] = v;
            }
        }
    }
    if (done == 0) return;
    GXPixModeSync();
    for (i = 0; i < 4; i++) {
        if (done & (1u << i)) {
            GXColor k;

            memcpy(&k, color[i], 4);
            GXSetTevKColor(TBLW(lbl_8021B2D0, 0x330 + i * 4), k);
        }
    }
    for (i = 4; i < 7; i++) {
        if (done & (1u << i)) {
            GXColor k;

            memcpy(&k, color[i], 4);
            GXSetTevColor(TBLW(lbl_8021B2D0, 0x340 + (i - 4) * 4), k);
        }
    }
    HSD_StateInvalidate(0x10);
    GXPixModeSync();
}

/* constantes a GX y cada etapa con su textura (mapa en tobj+0xC, coordenada en tobj+0xA4); el asm descarta el
 * resultado de HSD_StateAssignTev */
void HSD_TExpSetupTev(HSD_TevDesc* tevdesc, HSD_TExp* texp) {
    HSD_TevDesc* d;

    HSD_TExpSetReg(texp);
    for (d = tevdesc; d != NULL; d = DP(HSD_TevDesc, d->next)) {
        if (d->tobj != 0) {
            d->map = ((gu32*)(DP(u8, d->tobj) + 0xC))->v;
            d->coord = ((gu32*)(DP(u8, d->tobj) + 0xA4))->v;
        }
        HSD_StateAssignTev();
        HSD_SetupTevStage(d);
    }
}

/* compila la expresión: simplifica, ordena (DAG), asigna registros, vuelve a simplificar y a ordenar, y crea los
 * descriptores en *tevdesc (del último al primero); libera las etapas y constantes que ya no se usan. Devuelve el nº
 * de etapas. */
s32 HSD_TExpCompile(HSD_TExp* texp, gu32* tevdesc, gu32* texp_list) {
    gs32 init_cprev, init_aprev;
    HSD_TExpRes res;
    gu32 order[32];
    u8 dags[0x524];
    s32 num, i;

    init_cprev.v = 1;
    init_aprev.v = 1;
    if (tevdesc == NULL) __assert(lbl_80276F30, 0x650, lbl_80276F4C);
    if (texp_list == NULL) __assert(lbl_80276F30, 0x651, lbl_8021B2D0);
    memset(&res, 0, sizeof(res));
    memset(order, 0, sizeof(order)); /* lo rellena HSD_TExpSchedule (pila sin inicializar en el asm) */
    HSD_TExpRef(texp, 1);
    HSD_TExpRef(texp, 5);
    HSD_TExpSimplify(texp);
    num = HSD_TExpMakeDag(texp, dags);
    HSD_TExpSchedule(num, dags, order, &res);
    for (i = 0; i < num; i++) {
        if (TExpAssignReg(DP(HSD_TETev, order[i].v), &res) < 0) __assert(lbl_80276F30, 0x671, lbl_8021B5AC);
    }
    for (i = num - 1; i >= 0; i--) HSD_TExpSimplify2(DP(HSD_TExp, order[i].v));
    num = HSD_TExpMakeDag(texp, dags);
    HSD_TExpSchedule(num, dags, order, &res);
    tevdesc->v = 0;
    for (i = 0; i < num; i++) {
        HSD_TevDesc* td = (HSD_TevDesc*)hsdAllocMemPiece(0x78);

        td->stage = HSD_Index2TevStage((u32)i);
        TExp2TevDesc(DP(HSD_TETev, order[num - i - 1].v), td, &init_cprev, &init_aprev);
        td->next = tevdesc->v;
        tevdesc->v = GADDR(td);
    }
    texp_list->v = GADDR(HSD_TExpFreeList(DP(HSD_TExp, texp_list->v), HSD_TE_TEV, 1));
    texp_list->v = GADDR(HSD_TExpFreeList(DP(HSD_TExp, texp_list->v), HSD_TE_CNST, 0));
    return num;
}

void HSD_TExpFreeTevDesc(HSD_TevDesc* tdesc) {
    while (tdesc != NULL) {
        HSD_TevDesc* next = DP(HSD_TevDesc, tdesc->next);

        hsdFreeMemPiece((void*)tdesc, 0x78);
        tdesc = next;
    }
}
#endif
