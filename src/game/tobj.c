/* RKO (02/10/26 14:11) — T5.47: game/tobj.c (0x801A8138-0x801A8928, G4NJDA; decomp propio desde el asm de GNT4 — KAR no se copia): primer trozo de tobj.c: animación de las TObj (añadir AObj, pedir por flags, actualizar valores y animar la lista). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_AObjInterpretAnim();
void HSD_AObjLoadDesc();
void HSD_AObjRemove();
void HSD_AObjReqAnim();
void HSD_Alloc();
void HSD_Free();
void HSD_TlutFree();
void HSD_TlutLoadDesc();
void __assert();
void _restgpr_27();
void _savegpr_27();
extern u8 jumptable_80218B8C[];
extern u8 lbl_80218B7C[];
extern u8 lbl_80276C08[7];
extern const gf32 lbl_8027BEE0;
extern const gf32 lbl_8027BEE4;
extern const gf32 lbl_8027BEE8;
void HSD_TObjAddAnim();
void HSD_TObjReqAnimAllByFlags();
void TObjUpdateFunc();
void HSD_TObjAnimAll();

asm void HSD_TObjAddAnim() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    addi r11, r1, 0x20
    bl _savegpr_27
    cmplwi r3, 0x0
    mr r30, r4
    beq lbl_801A8274
    mr r31, r3
    b lbl_801A826C
lbl_801A8160:
    cmplwi r31, 0x0
    beq lbl_801A8268
    lhz r3, 0x4a(r31)
    mr r29, r30
    b lbl_801A8188
lbl_801A8174:
    lwz r0, 0x4(r29)
    cmpw r0, r3
    bne lbl_801A8184
    b lbl_801A8194
lbl_801A8184:
    lwz r29, 0x0(r29)
lbl_801A8188:
    cmplwi r29, 0x0
    bne lbl_801A8174
    li r29, 0x0
lbl_801A8194:
    cmplwi r29, 0x0
    beq lbl_801A8268
    lwz r3, 0x64(r31)
    cmplwi r3, 0x0
    beq lbl_801A81AC
    bl HSD_AObjRemove
lbl_801A81AC:
    lwz r3, 0x8(r29)
    bl HSD_AObjLoadDesc
    stw r3, 0x64(r31)
    lwz r0, 0xc(r29)
    stw r0, 0x68(r31)
    lwz r0, 0x6c(r31)
    cmplwi r0, 0x0
    beq lbl_801A81F4
    li r28, 0x0
    b lbl_801A81DC
lbl_801A81D4:
    bl HSD_TlutFree
    addi r28, r28, 0x4
lbl_801A81DC:
    lwz r4, 0x6c(r31)
    lwzx r3, r4, r28
    cmplwi r3, 0x0
    bne lbl_801A81D4
    mr r3, r4
    bl HSD_Free
lbl_801A81F4:
    lhz r3, 0x16(r29)
    cmplwi r3, 0x0
    beq lbl_801A8258
    addi r0, r3, 0x1
    slwi r3, r0, 2
    bl HSD_Alloc
    li r27, 0x0
    stw r3, 0x6c(r31)
    mr r28, r27
    b lbl_801A8238
lbl_801A821C:
    lwz r3, 0x10(r29)
    lwzx r3, r3, r28
    bl HSD_TlutLoadDesc
    lwz r4, 0x6c(r31)
    addi r27, r27, 0x1
    stwx r3, r4, r28
    addi r28, r28, 0x4
lbl_801A8238:
    lhz r0, 0x16(r29)
    cmpw r27, r0
    blt lbl_801A821C
    lwz r3, 0x6c(r31)
    slwi r0, r27, 2
    li r4, 0x0
    stwx r4, r3, r0
    b lbl_801A8260
lbl_801A8258:
    li r0, 0x0
    stw r0, 0x6c(r31)
lbl_801A8260:
    li r0, 0xff
    stb r0, 0x70(r31)
lbl_801A8268:
    lwz r31, 0x8(r31)
lbl_801A826C:
    cmplwi r31, 0x0
    bne lbl_801A8160
lbl_801A8274:
    addi r11, r1, 0x20
    bl _restgpr_27
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_TObjReqAnimAllByFlags() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x24(r1)
    stfd f31, 0x18(r1)
    fmr f31, f1
    stw r31, 0x14(r1)
    stw r30, 0x10(r1)
    beq lbl_801A82E4
    mr r30, r3
    rlwinm r31, r4, 0, 27, 27
    b lbl_801A82DC
lbl_801A82BC:
    cmplwi r30, 0x0
    beq lbl_801A82D8
    cmplwi r31, 0x0
    beq lbl_801A82D8
    fmr f1, f31
    lwz r3, 0x64(r30)
    bl HSD_AObjReqAnim
lbl_801A82D8:
    lwz r30, 0x8(r30)
lbl_801A82DC:
    cmplwi r30, 0x0
    bne lbl_801A82BC
lbl_801A82E4:
    lwz r0, 0x24(r1)
    lfd f31, 0x18(r1)
    lwz r31, 0x14(r1)
    lwz r30, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void TObjUpdateFunc() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr. r30, r3
    beq lbl_801A88B4
    cmplwi r4, 0x18
    bgt lbl_801A88B4
    lis r3, jumptable_80218B8C@ha
    slwi r0, r4, 2
    addi r3, r3, jumptable_80218B8C@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r0, 0x68(r30)
    cmplwi r0, 0x0
    bne lbl_801A8360
    lis r4, lbl_80218B7C@ha
    la r3, lbl_80276C08(r13)
    addi r5, r4, lbl_80218B7C@l
    li r4, 0x116
    bl __assert
lbl_801A8360:
    lfs f0, 0x0(r31)
    lwz r3, 0x68(r30)
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    slwi r0, r0, 2
    lwzx r0, r3, r0
    cmplwi r0, 0x0
    beq lbl_801A88B4
    stw r0, 0x58(r30)
    b lbl_801A88B4
    lwz r0, 0x6c(r30)
    cmplwi r0, 0x0
    beq lbl_801A88B4
    lfs f0, 0x0(r31)
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x70(r30)
    b lbl_801A88B4
    lfs f1, 0x0(r31)
    lfs f0, lbl_8027BEE0(r2)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_801A83C8
    b lbl_801A83E0
lbl_801A83C8:
    lfs f0, lbl_8027BEE4(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801A83DC
    b lbl_801A83E0
lbl_801A83DC:
    fmr f0, f1
lbl_801A83E0:
    stfs f0, 0x50(r30)
    b lbl_801A88B4
    lfs f0, 0x0(r31)
    stfs f0, 0x18(r30)
    b lbl_801A8438
    lfs f0, 0x0(r31)
    stfs f0, 0x1c(r30)
    b lbl_801A8438
    lfs f0, 0x0(r31)
    stfs f0, 0x20(r30)
    b lbl_801A8438
    lfs f0, 0x0(r31)
    stfs f0, 0x34(r30)
    b lbl_801A8438
    lfs f0, 0x0(r31)
    stfs f0, 0x38(r30)
    b lbl_801A8438
    lfs f0, 0x0(r31)
    stfs f0, 0x28(r30)
    b lbl_801A8438
    lfs f0, 0x0(r31)
    stfs f0, 0x2c(r30)
lbl_801A8438:
    lwz r0, 0x4c(r30)
    oris r0, r0, 0x8000
    stw r0, 0x4c(r30)
    b lbl_801A88B4
    lwz r3, 0x60(r30)
    cmplwi r3, 0x0
    beq lbl_801A88B4
    lfs f0, 0x0(r31)
    stfs f0, 0x4(r3)
    b lbl_801A88B4
    lwz r3, 0xa8(r30)
    cmplwi r3, 0x0
    beq lbl_801A88B4
    lfs f0, 0x0(r31)
    lfs f1, lbl_8027BEE0(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801A8484
    b lbl_801A849C
lbl_801A8484:
    lfs f1, lbl_8027BEE4(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801A8498
    b lbl_801A849C
lbl_801A8498:
    fmr f1, f0
lbl_801A849C:
    lfs f0, lbl_8027BEE8(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x10(r3)
    b lbl_801A88B4
    lwz r3, 0xa8(r30)
    cmplwi r3, 0x0
    beq lbl_801A88B4
    lfs f0, 0x0(r31)
    lfs f1, lbl_8027BEE0(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801A84DC
    b lbl_801A84F4
lbl_801A84DC:
    lfs f1, lbl_8027BEE4(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801A84F0
    b lbl_801A84F4
lbl_801A84F0:
    fmr f1, f0
lbl_801A84F4:
    lfs f0, lbl_8027BEE8(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x11(r3)
    b lbl_801A88B4
    lwz r3, 0xa8(r30)
    cmplwi r3, 0x0
    beq lbl_801A88B4
    lfs f0, 0x0(r31)
    lfs f1, lbl_8027BEE0(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801A8534
    b lbl_801A854C
lbl_801A8534:
    lfs f1, lbl_8027BEE4(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801A8548
    b lbl_801A854C
lbl_801A8548:
    fmr f1, f0
lbl_801A854C:
    lfs f0, lbl_8027BEE8(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x12(r3)
    b lbl_801A88B4
    lwz r3, 0xa8(r30)
    cmplwi r3, 0x0
    beq lbl_801A88B4
    lfs f0, 0x0(r31)
    lfs f1, lbl_8027BEE0(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801A858C
    b lbl_801A85A4
lbl_801A858C:
    lfs f1, lbl_8027BEE4(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801A85A0
    b lbl_801A85A4
lbl_801A85A0:
    fmr f1, f0
lbl_801A85A4:
    lfs f0, lbl_8027BEE8(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x13(r3)
    b lbl_801A88B4
    lwz r3, 0xa8(r30)
    cmplwi r3, 0x0
    beq lbl_801A88B4
    lfs f0, 0x0(r31)
    lfs f1, lbl_8027BEE0(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801A85E4
    b lbl_801A85FC
lbl_801A85E4:
    lfs f1, lbl_8027BEE4(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801A85F8
    b lbl_801A85FC
lbl_801A85F8:
    fmr f1, f0
lbl_801A85FC:
    lfs f0, lbl_8027BEE8(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x14(r3)
    b lbl_801A88B4
    lwz r3, 0xa8(r30)
    cmplwi r3, 0x0
    beq lbl_801A88B4
    lfs f0, 0x0(r31)
    lfs f1, lbl_8027BEE0(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801A863C
    b lbl_801A8654
lbl_801A863C:
    lfs f1, lbl_8027BEE4(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801A8650
    b lbl_801A8654
lbl_801A8650:
    fmr f1, f0
lbl_801A8654:
    lfs f0, lbl_8027BEE8(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x15(r3)
    b lbl_801A88B4
    lwz r3, 0xa8(r30)
    cmplwi r3, 0x0
    beq lbl_801A88B4
    lfs f0, 0x0(r31)
    lfs f1, lbl_8027BEE0(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801A8694
    b lbl_801A86AC
lbl_801A8694:
    lfs f1, lbl_8027BEE4(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801A86A8
    b lbl_801A86AC
lbl_801A86A8:
    fmr f1, f0
lbl_801A86AC:
    lfs f0, lbl_8027BEE8(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x16(r3)
    b lbl_801A88B4
    lwz r3, 0xa8(r30)
    cmplwi r3, 0x0
    beq lbl_801A88B4
    lfs f0, 0x0(r31)
    lfs f1, lbl_8027BEE0(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801A86EC
    b lbl_801A8704
lbl_801A86EC:
    lfs f1, lbl_8027BEE4(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801A8700
    b lbl_801A8704
lbl_801A8700:
    fmr f1, f0
lbl_801A8704:
    lfs f0, lbl_8027BEE8(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x17(r3)
    b lbl_801A88B4
    lwz r3, 0xa8(r30)
    cmplwi r3, 0x0
    beq lbl_801A88B4
    lfs f0, 0x0(r31)
    lfs f1, lbl_8027BEE0(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801A8744
    b lbl_801A875C
lbl_801A8744:
    lfs f1, lbl_8027BEE4(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801A8758
    b lbl_801A875C
lbl_801A8758:
    fmr f1, f0
lbl_801A875C:
    lfs f0, lbl_8027BEE8(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x18(r3)
    b lbl_801A88B4
    lwz r3, 0xa8(r30)
    cmplwi r3, 0x0
    beq lbl_801A88B4
    lfs f0, 0x0(r31)
    lfs f1, lbl_8027BEE0(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801A879C
    b lbl_801A87B4
lbl_801A879C:
    lfs f1, lbl_8027BEE4(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801A87B0
    b lbl_801A87B4
lbl_801A87B0:
    fmr f1, f0
lbl_801A87B4:
    lfs f0, lbl_8027BEE8(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x19(r3)
    b lbl_801A88B4
    lwz r3, 0xa8(r30)
    cmplwi r3, 0x0
    beq lbl_801A88B4
    lfs f0, 0x0(r31)
    lfs f1, lbl_8027BEE0(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801A87F4
    b lbl_801A880C
lbl_801A87F4:
    lfs f1, lbl_8027BEE4(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801A8808
    b lbl_801A880C
lbl_801A8808:
    fmr f1, f0
lbl_801A880C:
    lfs f0, lbl_8027BEE8(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x1a(r3)
    b lbl_801A88B4
    lwz r3, 0xa8(r30)
    cmplwi r3, 0x0
    beq lbl_801A88B4
    lfs f0, 0x0(r31)
    lfs f1, lbl_8027BEE0(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801A884C
    b lbl_801A8864
lbl_801A884C:
    lfs f1, lbl_8027BEE4(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801A8860
    b lbl_801A8864
lbl_801A8860:
    fmr f1, f0
lbl_801A8864:
    lfs f0, lbl_8027BEE8(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x1b(r3)
    b lbl_801A88B4
    lfs f1, 0x0(r31)
    lfs f0, lbl_8027BEE0(r2)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_801A8898
    b lbl_801A88B0
lbl_801A8898:
    lfs f0, lbl_8027BEE4(r2)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne lbl_801A88AC
    b lbl_801A88B0
lbl_801A88AC:
    fmr f0, f1
lbl_801A88B0:
    stfs f0, 0x50(r30)
lbl_801A88B4:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void HSD_TObjAnimAll() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    beq lbl_801A8914
    mr r31, r3
    b lbl_801A890C
lbl_801A88EC:
    cmplwi r31, 0x0
    beq lbl_801A8908
    lwz r5, 0x0(r31)
    mr r4, r31
    lwz r3, 0x64(r31)
    lwz r5, 0x48(r5)
    bl HSD_AObjInterpretAnim
lbl_801A8908:
    lwz r31, 0x8(r31)
lbl_801A890C:
    cmplwi r31, 0x0
    bne lbl_801A88EC
lbl_801A8914:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (02/10/26 14:17) — T5.47: C del port de la animación de las TObj: añadir a cada TObj de la lista la TexAnim de su
 * id (AObj nueva, tabla de imágenes y tabla de paletas propia, terminada en 0), pedir la animación por flags (solo con
 * TOBJ_ANIM 0x10), el update de las pistas (tabla de salto de 25 casos: imagen, paleta, transformación, mezcla, LOD y
 * colores de la TEV de textura) y animar la lista. */
#include "sysdolphin/mobj.h"
#include "sysdolphin/aobj.h"
#include "guest/ppcfp.h"

/* TexAnim de los .dat (lista por id de textura) */
typedef struct DISC_STRUCT HSD_TexAnim {
    DISC_PTR(struct HSD_TexAnim) next; /* 0x00 */
    s32 id;                    /* 0x04 */
    DISC_PTR(HSD_AObjDesc) aobjdesc; /* 0x08 */
    DISC_PTR(void) imagetbl;   /* 0x0C HSD_ImageDesc*[] */
    DISC_PTR(void) tlut_desc;  /* 0x10 HSD_TlutDesc*[] */
    u16 n_imagetbl;            /* 0x14 */
    u16 n_tluttbl;             /* 0x16 */
} HSD_TexAnim;
GMEM_ASSERT_SIZE(HSD_TexAnim, 0x18);

extern char lbl_80218B7C[];                /* "tobj->imagetbl" */
extern char lbl_80276C08[7];               /* "tobj.c" */
extern const gf32 lbl_8027BEE0;            /* 0 */
extern const gf32 lbl_8027BEE4;            /* 1 */
extern const gf32 lbl_8027BEE8;            /* 255 */

void __assert(char* file, int line, char* cond);
void HSD_Free(void* p);
void* HSD_Alloc(u32 size);
void HSD_TlutFree(void* tlut);
void* HSD_TlutLoadDesc(void* desc);

void HSD_TObjAddAnim(HSD_TObj* tobj, void* texanim);
void HSD_TObjReqAnimAllByFlags(HSD_TObj* tobj, u32 flags, f32 frame);
void TObjUpdateFunc(void* obj, u32 type, void* val);
void HSD_TObjAnimAll(HSD_TObj* tobj);

void HSD_TObjAddAnim(HSD_TObj* tobj, void* texanim) {
    HSD_TObj* tp;
    HSD_TexAnim* ta;
    s32 i;

    if (tobj == NULL) return;
    for (tp = tobj; tp != NULL; tp = DP(HSD_TObj, tp->next)) {
        for (ta = (HSD_TexAnim*)texanim; ta != NULL; ta = DP(HSD_TexAnim, ta->next)) {
            if (ta->id == (s32)tp->id) break;
        }
        if (ta == NULL) continue;
        if (tp->aobj != 0) HSD_AObjRemove(DP(void, tp->aobj));
        DP_SET(tp->aobj, HSD_AObjLoadDesc(DP(HSD_AObjDesc, ta->aobjdesc)));
        tp->imagetbl = ta->imagetbl;
        if (tp->tluttbl != 0) {
            u32 off;

            for (off = 0; DP(gu32, tp->tluttbl + off)->v != 0; off += 4) {
                HSD_TlutFree(DP(void, DP(gu32, tp->tluttbl + off)->v));
            }
            HSD_Free(DP(void, tp->tluttbl));
        }
        if (ta->n_tluttbl != 0) {
            DP_SET(tp->tluttbl, HSD_Alloc((u32)(ta->n_tluttbl + 1) << 2));
            for (i = 0; i < (s32)ta->n_tluttbl; i++) {
                void* t = HSD_TlutLoadDesc(DP(void, DP(gu32, ta->tlut_desc + ((u32)i << 2))->v));

                DP_SET(DP(gu32, tp->tluttbl + ((u32)i << 2))->v, t);
            }
            DP(gu32, tp->tluttbl + ((u32)i << 2))->v = 0;
        } else {
            tp->tluttbl = 0;
        }
        tp->tlut_no = 0xFF;
    }
}

void HSD_TObjReqAnimAllByFlags(HSD_TObj* tobj, u32 flags, f32 frame) {
    HSD_TObj* tp;

    if (tobj == NULL) return;
    for (tp = tobj; tp != NULL; tp = DP(HSD_TObj, tp->next)) {
        if (flags & 0x10) HSD_AObjReqAnim(DP(HSD_AObj, tp->aobj), frame);
    }
}

/* [0, 1]; un NaN pasa tal cual (las dos comparaciones fallan) */
static f32 tobj_clamp01(f32 v) {
    if (v <= lbl_8027BEE0.v) return lbl_8027BEE0.v;
    if (v >= lbl_8027BEE4.v) return lbl_8027BEE4.v;
    return v;
}

/* update de las pistas de la AObj de la TObj: type = HSD_A_T_*, val apunta al valor (f32) */
void TObjUpdateFunc(void* obj, u32 type, void* val) {
    HSD_TObj* tobj = (HSD_TObj*)obj;

#define VAL (((gf32*)val)->v) /* se lee tarde, como el asm: no en el caso 0 ni con el campo destino a NULL */
    if (tobj == NULL || type > 0x18) return;
    switch (type) {
    case 1: { /* imagen */
        u32 img;

        if (tobj->imagetbl == 0) __assert(lbl_80276C08, 0x116, lbl_80218B7C);
        img = DP(gu32, tobj->imagetbl + ((u32)PPC_FCTIWZ(VAL) << 2))->v;
        if (img != 0) tobj->imagedesc = img;
        break;
    }
    case 10: /* paleta */
        if (tobj->tluttbl != 0) tobj->tlut_no = (u8)PPC_FCTIWZ(VAL);
        break;
    case 9:
    case 24: /* mezcla */
        tobj->blending = tobj_clamp01(VAL);
        break;
    case 6: tobj->rotate[0] = VAL; tobj->flags |= 0x80000000u; break;
    case 7: tobj->rotate[1] = VAL; tobj->flags |= 0x80000000u; break;
    case 8: tobj->rotate[2] = VAL; tobj->flags |= 0x80000000u; break;
    case 2: tobj->translate.x = VAL; tobj->flags |= 0x80000000u; break;
    case 3: tobj->translate.y = VAL; tobj->flags |= 0x80000000u; break;
    case 4: tobj->scale.x = VAL; tobj->flags |= 0x80000000u; break;
    case 5: tobj->scale.y = VAL; tobj->flags |= 0x80000000u; break;
    case 11: /* LOD bias */
        if (tobj->lod != 0) DP(gf32, tobj->lod + 4)->v = VAL;
        break;
    default: /* 12..23: bytes 0x10..0x1B de la TEV de textura (colores constante/tev0/tev1) */
        if (type >= 12 && type <= 23 && tobj->tev != 0) {
            u8* tev = DP(u8, tobj->tev);

            tev[0x10 + (type - 12)] = (u8)PPC_FCTIWZ(PPC_FMULS(lbl_8027BEE8.v, tobj_clamp01(VAL)));
        }
        break;
    }
#undef VAL
}

void HSD_TObjAnimAll(HSD_TObj* tobj) {
    HSD_TObj* tp;

    if (tobj == NULL) return;
    for (tp = tobj; tp != NULL; tp = DP(HSD_TObj, tp->next)) {
        HSD_AObjInterpretAnim(DP(void, tp->aobj), (void*)tp, HSD_OBJ_INFO(tp)->m48);
    }
}
#endif
