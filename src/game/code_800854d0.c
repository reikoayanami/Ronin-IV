/* RKO (01/10/26 08:08) — T5.46: game/code_800854d0.c (0x800854D0-0x80085D44, G4NJDA; trozo sin nombre en el hueco entre texture.c y d_put.c): fn_80085B2C, set_DAT_80277148 y vecinas (6 funciones). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void GXCopyTex();
void GXGetProjectionv();
void GXGetTexBufferSize();
void GXGetViewportv();
void GXPixModeSync();
void GXProject();
void GXSetAlphaCompare();
void GXSetAlphaUpdate();
void GXSetBlendMode();
void GXSetChanAmbColor();
void GXSetChanCtrl();
void GXSetChanMatColor();
void GXSetColorUpdate();
void GXSetNumChans();
void GXSetTevAlphaIn();
void GXSetTevAlphaOp();
void GXSetTevColorIn();
void GXSetTevColorOp();
void GXSetTevOp();
void GXSetTevSwapMode();
void GXSetTevSwapModeTable();
void GXSetTexCopyDst();
void GXSetTexCopySrc();
void GXSetZCompLoc();
void GXSetZMode();
void M_Alloc_Full();
extern u8 jumptable_8020BD58[];
extern u8 jumptable_8020BD98[];
extern u8 lbl_80222BA8[];
extern u8 lbl_802770F0[4];
extern u8 lbl_80277124[4];
extern u8 lbl_80277128[4];
extern u8 lbl_8027712C[4];
extern u8 lbl_80277148[8];
extern const gf32 lbl_802792A8;
extern const gf32 lbl_802792AC;
void fn_800854D0();
void fn_80085578();
void fn_80085838();
void fn_80085890();
void fn_80085B2C();
void set_DAT_80277148();

asm void fn_800854D0() {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stfd f31, 0xa8(r1)
    fmr f31, f3
    stfd f30, 0xa0(r1)
    fmr f30, f2
    stfd f29, 0x98(r1)
    fmr f29, f1
    stw r31, 0x94(r1)
    mr r31, r6
    stw r30, 0x90(r1)
    mr r30, r5
    stw r29, 0x8c(r1)
    mr r29, r4
    stw r28, 0x88(r1)
    mr r28, r3
    addi r3, r1, 0x48
    bl GXGetProjectionv
    addi r3, r1, 0x8
    bl GXGetViewportv
    fmr f1, f29
    mr r3, r28
    fmr f2, f30
    mr r6, r29
    fmr f3, f31
    mr r7, r30
    mr r8, r31
    addi r4, r1, 0x48
    addi r5, r1, 0x8
    bl GXProject
    lwz r0, 0xb4(r1)
    lfd f31, 0xa8(r1)
    lfd f30, 0xa0(r1)
    lfd f29, 0x98(r1)
    lwz r31, 0x94(r1)
    lwz r30, 0x90(r1)
    lwz r29, 0x8c(r1)
    lwz r28, 0x88(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}

asm void fn_80085578() {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stw r31, 0x2c(r1)
    stw r30, 0x28(r1)
    mr r30, r3
    li r3, 0x1
    stw r29, 0x24(r1)
    mr r29, r4
    bl GXSetColorUpdate
    li r3, 0x0
    bl GXSetAlphaUpdate
    extrwi r0, r30, 12, 16
    clrlwi r31, r30, 16
    cmpwi r0, 0x3
    beq lbl_80085624
    bge lbl_800855CC
    cmpwi r0, 0x1
    beq lbl_800855F4
    bge lbl_8008560C
    b lbl_800855DC
lbl_800855CC:
    cmpwi r0, 0x5
    beq lbl_80085654
    bge lbl_800855DC
    b lbl_8008563C
lbl_800855DC:
    li r3, 0x0
    li r4, 0x1
    li r5, 0x1
    li r6, 0xf
    bl GXSetBlendMode
    b lbl_80085668
lbl_800855F4:
    li r3, 0x1
    li r4, 0x4
    li r5, 0x5
    li r6, 0xf
    bl GXSetBlendMode
    b lbl_80085668
lbl_8008560C:
    li r3, 0x1
    li r4, 0x4
    li r5, 0x1
    li r6, 0xf
    bl GXSetBlendMode
    b lbl_80085668
lbl_80085624:
    li r3, 0x1
    li r4, 0x4
    li r5, 0x3
    li r6, 0xf
    bl GXSetBlendMode
    b lbl_80085668
lbl_8008563C:
    li r3, 0x2
    li r4, 0x1
    li r5, 0x1
    li r6, 0xb
    bl GXSetBlendMode
    b lbl_80085668
lbl_80085654:
    li r3, 0x3
    li r4, 0x1
    li r5, 0x1
    li r6, 0xf
    bl GXSetBlendMode
lbl_80085668:
    rlwinm. r30, r31, 0, 30, 30
    beq lbl_800856A0
    clrlwi. r0, r31, 31
    beq lbl_8008568C
    li r3, 0x1
    li r4, 0x7
    li r5, 0x0
    bl GXSetZMode
    b lbl_800856CC
lbl_8008568C:
    li r3, 0x1
    li r4, 0x3
    li r5, 0x0
    bl GXSetZMode
    b lbl_800856CC
lbl_800856A0:
    clrlwi. r0, r31, 31
    beq lbl_800856BC
    li r3, 0x1
    li r4, 0x7
    li r5, 0x1
    bl GXSetZMode
    b lbl_800856CC
lbl_800856BC:
    li r3, 0x1
    li r4, 0x3
    li r5, 0x1
    bl GXSetZMode
lbl_800856CC:
    cmpwi r30, 0x0
    bne lbl_80085710
    rlwinm. r0, r31, 0, 27, 27
    bne lbl_800856EC
    rlwinm. r0, r31, 0, 26, 26
    bne lbl_800856EC
    rlwinm. r0, r31, 0, 26, 27
    beq lbl_80085710
lbl_800856EC:
    li r3, 0x0
    bl GXSetZCompLoc
    li r3, 0x4
    li r4, 0x0
    li r5, 0x0
    li r6, 0x4
    li r7, 0x0
    bl GXSetAlphaCompare
    b lbl_80085730
lbl_80085710:
    li r3, 0x1
    bl GXSetZCompLoc
    li r3, 0x7
    li r4, 0x0
    li r5, 0x0
    li r6, 0x7
    li r7, 0x0
    bl GXSetAlphaCompare
lbl_80085730:
    li r3, 0x1
    bl GXSetNumChans
    lwz r5, lbl_802792AC(r2)
    addi r4, r1, 0xc
    lwz r0, lbl_802792A8(r2)
    li r3, 0x4
    stw r5, 0x10(r1)
    stw r0, 0xc(r1)
    bl GXSetChanAmbColor
    lwz r0, 0x10(r1)
    addi r4, r1, 0x8
    li r3, 0x4
    stw r0, 0x8(r1)
    bl GXSetChanMatColor
    rlwinm. r0, r31, 0, 29, 29
    beq lbl_80085794
    li r3, 0x4
    li r4, 0x0
    li r5, 0x0
    li r6, 0x1
    li r7, 0x0
    li r8, 0x2
    li r9, 0x2
    bl GXSetChanCtrl
    b lbl_800857E0
lbl_80085794:
    rlwinm. r0, r31, 0, 28, 28
    beq lbl_800857C0
    li r3, 0x4
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x2
    li r9, 0x2
    bl GXSetChanCtrl
    b lbl_800857E0
lbl_800857C0:
    li r3, 0x4
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x2
    li r9, 0x2
    bl GXSetChanCtrl
lbl_800857E0:
    cmpwi r29, 0x0
    beq lbl_8008581C
    bge lbl_800857F8
    cmpwi r29, -0x1
    bge lbl_80085810
    b lbl_8008581C
lbl_800857F8:
    cmpwi r29, 0x2
    bge lbl_8008581C
    lwz r0, lbl_802770F0(r13)
    ori r0, r0, 0x80
    stw r0, lbl_802770F0(r13)
    b lbl_8008581C
lbl_80085810:
    lwz r0, lbl_802770F0(r13)
    rlwinm r0, r0, 0, 25, 23
    stw r0, lbl_802770F0(r13)
lbl_8008581C:
    lwz r0, 0x34(r1)
    lwz r31, 0x2c(r1)
    lwz r30, 0x28(r1)
    lwz r29, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}

asm void fn_80085838() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    rlwinm. r0, r3, 0, 16, 16
    beq lbl_80085880
    li r3, 0x0
    li r4, 0x3
    li r5, 0x3
    bl GXSetTevSwapMode
    li r3, 0x3
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x3
    bl GXSetTevSwapModeTable
    lwz r0, lbl_802770F0(r13)
    ori r0, r0, 0x20
    stw r0, lbl_802770F0(r13)
lbl_80085880:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80085890() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    lwz r4, lbl_802770F0(r13)
    rlwinm. r0, r4, 0, 27, 27
    beq lbl_800858B8
    clrlwi r4, r4, 28
    clrlwi r0, r3, 28
    cmplw r4, r0
    beq lbl_80085B1C
lbl_800858B8:
    lwz r4, lbl_802770F0(r13)
    clrlwi r5, r3, 28
    ori r0, r5, 0x10
    clrrwi r3, r4, 4
    cmplwi r5, 0xf
    stw r3, lbl_802770F0(r13)
    or r0, r3, r0
    stw r0, lbl_802770F0(r13)
    bgt lbl_800858F4
    lis r3, jumptable_8020BD58@ha
    slwi r0, r5, 2
    addi r3, r3, jumptable_8020BD58@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
lbl_800858F4:
    li r3, 0x0
    li r4, 0xf
    li r5, 0x8
    li r6, 0xa
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevColorOp
    li r3, 0x0
    li r4, 0x7
    li r5, 0x4
    li r6, 0x5
    li r7, 0x7
    bl GXSetTevAlphaIn
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevAlphaOp
    b lbl_80085B1C
    li r3, 0x0
    li r4, 0xf
    li r5, 0x8
    li r6, 0xa
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x0
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x0
    li r8, 0x0
    bl GXSetTevColorOp
    li r3, 0x0
    li r4, 0x7
    li r5, 0x4
    li r6, 0x5
    li r7, 0x7
    bl GXSetTevAlphaIn
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevAlphaOp
    b lbl_80085B1C
    li r3, 0x0
    li r4, 0xa
    li r5, 0xf
    li r6, 0xf
    li r7, 0x8
    bl GXSetTevColorIn
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevColorOp
    li r3, 0x0
    li r4, 0x7
    li r5, 0x4
    li r6, 0x5
    li r7, 0x7
    bl GXSetTevAlphaIn
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevAlphaOp
    b lbl_80085B1C
    li r3, 0x0
    li r4, 0xa
    li r5, 0xf
    li r6, 0xf
    li r7, 0x8
    bl GXSetTevColorIn
    li r3, 0x0
    li r4, 0x1
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevColorOp
    li r3, 0x0
    li r4, 0x7
    li r5, 0x4
    li r6, 0x5
    li r7, 0x7
    bl GXSetTevAlphaIn
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevAlphaOp
    b lbl_80085B1C
    li r3, 0x0
    li r4, 0xf
    li r5, 0xd
    li r6, 0x8
    li r7, 0xf
    bl GXSetTevColorIn
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevColorOp
    li r3, 0x0
    li r4, 0x7
    li r5, 0x4
    li r6, 0x5
    li r7, 0x7
    bl GXSetTevAlphaIn
    li r3, 0x0
    li r4, 0x0
    li r5, 0x0
    li r6, 0x0
    li r7, 0x1
    li r8, 0x0
    bl GXSetTevAlphaOp
    b lbl_80085B1C
    li r3, 0x0
    li r4, 0x4
    bl GXSetTevOp
lbl_80085B1C:
    lwz r0, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void fn_80085B2C() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    cmplwi r3, 0x12
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    li r31, 0x0
    bgt lbl_80085D24
    lis r4, jumptable_8020BD98@ha
    slwi r0, r3, 2
    addi r3, r4, jumptable_8020BD98@l
    lwzx r0, r3, r0
    mtctr r0
    bctr
    lwz r0, lbl_80277124(r13)
    cmplwi r0, 0x0
    bne lbl_80085D24
    li r3, 0x140
    li r4, 0xf0
    li r5, 0x4
    li r6, 0x0
    li r7, 0x0
    bl GXGetTexBufferSize
    lis r5, lbl_80222BA8@ha
    mr r4, r3
    addi r3, r5, lbl_80222BA8@l
    bl M_Alloc_Full
    stw r3, lbl_80277124(r13)
    b lbl_80085D24
    lwz r0, lbl_80277124(r13)
    cmplwi r0, 0x0
    beq lbl_80085BDC
    li r3, 0x0
    li r4, 0x0
    li r5, 0x280
    li r6, 0x1e0
    bl GXSetTexCopySrc
    li r3, 0x140
    li r4, 0xf0
    li r5, 0x4
    li r6, 0x1
    bl GXSetTexCopyDst
    lwz r3, lbl_80277124(r13)
    li r4, 0x0
    bl GXCopyTex
lbl_80085BDC:
    lwz r31, lbl_80277124(r13)
    b lbl_80085D24
    lwz r0, lbl_8027712C(r13)
    cmpwi r0, 0x0
    beq lbl_80085C3C
    lwz r0, lbl_80277128(r13)
    cmplwi r0, 0x0
    beq lbl_80085C30
    li r3, 0x0
    li r4, 0x0
    li r5, 0x280
    li r6, 0x1e0
    bl GXSetTexCopySrc
    li r3, 0x140
    li r4, 0xf0
    li r5, 0x4
    li r6, 0x1
    bl GXSetTexCopyDst
    lwz r3, lbl_80277128(r13)
    li r4, 0x0
    bl GXCopyTex
lbl_80085C30:
    lwz r3, lbl_8027712C(r13)
    subi r0, r3, 0x1
    stw r0, lbl_8027712C(r13)
lbl_80085C3C:
    lwz r31, lbl_80277128(r13)
    b lbl_80085D24
    lwz r0, lbl_80277148(r13)
    cmpwi r0, 0x0
    beq lbl_80085C54
    b lbl_80085C9C
lbl_80085C54:
    lwz r0, lbl_80277124(r13)
    cmplwi r0, 0x0
    beq lbl_80085C94
    li r3, 0x0
    li r4, 0x0
    li r5, 0x280
    li r6, 0x1e0
    bl GXSetTexCopySrc
    li r3, 0x140
    li r4, 0xf0
    li r5, 0x4
    li r6, 0x1
    bl GXSetTexCopyDst
    lwz r3, lbl_80277124(r13)
    li r4, 0x0
    bl GXCopyTex
lbl_80085C94:
    lwz r31, lbl_80277124(r13)
    b lbl_80085D24
lbl_80085C9C:
    lwz r0, lbl_8027712C(r13)
    cmpwi r0, 0x0
    beq lbl_80085CF4
    lwz r0, lbl_80277124(r13)
    cmplwi r0, 0x0
    beq lbl_80085CE8
    li r3, 0x0
    li r4, 0x0
    li r5, 0x280
    li r6, 0x1e0
    bl GXSetTexCopySrc
    li r3, 0x140
    li r4, 0xf0
    li r5, 0x4
    li r6, 0x1
    bl GXSetTexCopyDst
    lwz r3, lbl_80277124(r13)
    li r4, 0x0
    bl GXCopyTex
lbl_80085CE8:
    lwz r3, lbl_8027712C(r13)
    subi r0, r3, 0x1
    stw r0, lbl_8027712C(r13)
lbl_80085CF4:
    lwz r31, lbl_80277124(r13)
    b lbl_80085D24
    bl GXPixModeSync
    b lbl_80085D24
    lwz r31, lbl_80277124(r13)
    b lbl_80085D24
    lwz r31, lbl_80277128(r13)
    b lbl_80085D24
    li r0, 0x2
    li r3, 0x1
    stw r0, lbl_8027712C(r13)
    bl set_DAT_80277148
lbl_80085D24:
    lwz r0, 0x14(r1)
    mr r3, r31
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void set_DAT_80277148() {
    nofralloc
    stw r3, lbl_80277148(r13)
    blr
}

#else
/* RKO (01/10/26 08:27) — T5.46: C del port de las copias de pantalla a textura (0x800854D0-0x80085D44), escrito
 * desde el asm: fn_80085B2C (órdenes 0-0x12 por tabla de salto: reservar el búfer de 320x240 RGBA8 lbl_80277124,
 * copiar el EFB a él o a lbl_80277128, devolverlos) y set_DAT_80277148. Lo de GX son los shims de port/src/os. */
#include "game/slib.h"

extern gu32 lbl_80277124;           /* textura de la copia de pantalla (320x240, formato 4) */
extern gu32 lbl_80277128;           /* segunda textura de copia */
extern gs32 lbl_8027712C;           /* copias pendientes */
extern gs32 lbl_80277148;           /* modo de la orden 0xA: 0 = copia siempre, 1 = solo con copias pendientes */
u32 GXGetTexBufferSize(u16 w, u16 h, u32 fmt, u8 mipmap, u8 max_lod);
void GXSetTexCopySrc(u16 left, u16 top, u16 wd, u16 ht);
void GXSetTexCopyDst(u16 wd, u16 ht, u32 fmt, u8 mipmap);
void GXCopyTex(void* dest, u8 clear);
void GXPixModeSync(void);

void* fn_80085B2C(s32 cmd);
void set_DAT_80277148(s32 x);

/* RKO (09/10/26 18:09) — T5.56: fn_800854D0, desde el asm: proyección a pantalla con la proyección y el viewport en
 * curso de GX (envoltorio de GXProject; 7 llamadores, sobre todo code_8007a850.c). Los dos bloques van en la pila
 * (proyección en +0x48, viewport en +0x8); aquí, locales big-endian que leen los shims de port/src/os/gx.c. */
void GXGetProjectionv(f32* p);
void GXGetViewportv(f32* vp);
void GXProject(f32 x, f32 y, f32 z, const void* mtx, const f32* pm, const f32* vp, f32* sx, f32* sy, f32* sz);

/* (x, y, z) por la matriz de modelo-vista m (3×4) → coordenadas de pantalla en sx, sy, sz */
void fn_800854D0(f32* m, f32* sx, f32* sy, f32* sz, f32 x, f32 y, f32 z) {
    gf32 pm[7];   /* tipo (0.0 = perspectiva) y los 6 parámetros */
    gf32 vp[6];   /* left, top, wd, ht, nearz, farz */

    GXGetProjectionv((f32*)pm);
    GXGetViewportv((f32*)vp);
    GXProject(x, y, z, m, (const f32*)pm, (const f32*)vp, sx, sy, sz);
}

/* RKO (04/10/26 09:02) — T5.53: estado de GX del dibujo 2D (tex2d, pantalla de texto y d_put), desde el asm:
 * fn_80085578 (mezcla, z, alfa y canales), fn_80085838 (tabla de swap para texturas I8/IA8) y fn_80085890 (etapa 0
 * del TEV por modo, con caché en lbl_802770F0). lbl_802770F0 lleva el estado GX «sucio»: bits 0-3 modo del TEV en
 * curso, 0x10 modo válido, 0x20 tabla de swap cambiada, 0x40 TEV indirecto, 0x80 mezcla fijada. Los GXColor van por
 * valor en el port (el DOL pasa un puntero a una copia en la pila). */
#include "sysdolphin/initialize.h"  /* GXColor */

extern gu32 lbl_802770F0;           /* estado GX sucio del dibujo 2D */
extern const gu32 lbl_802792A8;     /* 0x80808040: color ambiente del canal 4 */
extern const gu32 lbl_802792AC;     /* 0xFFFFFFFF: color de material del canal 4 */
void GXSetColorUpdate(u8 on);
void GXSetAlphaUpdate(u8 on);
void GXSetBlendMode(s32 type, s32 src, s32 dst, s32 op);
void GXSetZMode(u8 enable, int func, u8 update);
void GXSetZCompLoc(u8 before_tex);
void GXSetAlphaCompare(int c0, u8 r0, int op, int c1, u8 r1);
void GXSetNumChans(u8 n);
void GXSetChanAmbColor(s32 chan, GXColor color);
void GXSetChanMatColor(s32 chan, GXColor color);
void GXSetChanCtrl(s32 chan, u8 enable, s32 amb_src, s32 mat_src, u32 light_mask, s32 diff_fn, s32 attn_fn);
void GXSetTevSwapMode(u32 stage, u32 ras_sel, u32 tex_sel);
void GXSetTevSwapModeTable(int id, int r, int g, int b, int a);
void GXSetTevColorIn(u32 stage, u32 a, u32 b, u32 c, u32 d);
void GXSetTevColorOp(u32 stage, s32 op, u32 bias, u32 scale, u32 clamp, u32 out_reg);
void GXSetTevAlphaIn(u32 stage, u32 a, u32 b, u32 c, u32 d);
void GXSetTevAlphaOp(u32 stage, s32 op, u32 bias, u32 scale, u32 clamp, u32 out_reg);
void GXSetTevOp(u32 stage, u32 mode);

static GXColor d2_color(u32 w) {
    GXColor c;

    c.r = (u8)(w >> 24);
    c.g = (u8)(w >> 16);
    c.b = (u8)(w >> 8);
    c.a = (u8)w;
    return c;
}

/* flags (los 16 bits bajos de a, que los llamadores pasan como byte): bits 4-15 = modo de mezcla (1-3 BLEND con
 * SRCALPHA y destino 5/1/3, 4 LOGIC, 5 SUBTRACT; 0 y el resto, NONE); bit 1 = sin escritura de z, bit 0 = z con
 * ALWAYS (7; si no, LEQUAL 3); con escritura de z y algún bit 0x30, test de alfa > 0 con z después de la textura
 * (si no, ALWAYS y z antes); bit 2 = material del vértice, bit 3 = luz 1 (si no, colores de registro).
 * b = 1 / -1: fijar / soltar la mezcla (bit 0x80 de lbl_802770F0); otros, nada. */
void fn_80085578(u8 a, s32 b) {
    u32 mode = ((u32)a >> 4) & 0xFFF;
    u32 fl = (u32)a & 0xFFFF;
    u32 noz;

    GXSetColorUpdate(1);
    GXSetAlphaUpdate(0);
    switch ((s32)mode) {
    case 1:
        GXSetBlendMode(1, 4, 5, 0xF);
        break;
    case 2:
        GXSetBlendMode(1, 4, 1, 0xF);
        break;
    case 3:
        GXSetBlendMode(1, 4, 3, 0xF);
        break;
    case 4:
        GXSetBlendMode(2, 1, 1, 0xB);
        break;
    case 5:
        GXSetBlendMode(3, 1, 1, 0xF);
        break;
    default:
        GXSetBlendMode(0, 1, 1, 0xF);
        break;
    }
    noz = fl & 2;
    if (noz != 0) {
        if (fl & 1) GXSetZMode(1, 7, 0);
        else GXSetZMode(1, 3, 0);
    } else {
        if (fl & 1) GXSetZMode(1, 7, 1);
        else GXSetZMode(1, 3, 1);
    }
    if (noz == 0 && ((fl & 0x10) || (fl & 0x20) || (fl & 0x30))) {
        GXSetZCompLoc(0);
        GXSetAlphaCompare(4, 0, 0, 4, 0);
    } else {
        GXSetZCompLoc(1);
        GXSetAlphaCompare(7, 0, 0, 7, 0);
    }
    GXSetNumChans(1);
    GXSetChanAmbColor(4, d2_color(lbl_802792A8.v));
    GXSetChanMatColor(4, d2_color(lbl_802792AC.v));
    if (fl & 4) {
        GXSetChanCtrl(4, 0, 0, 1, 0, 2, 2);
    } else if (fl & 8) {
        GXSetChanCtrl(4, 1, 0, 0, 1, 2, 2);
    } else {
        GXSetChanCtrl(4, 0, 0, 0, 0, 2, 2);
    }
    if (b == 1) {
        lbl_802770F0.v |= 0x80;
    } else if (b == -1) {
        lbl_802770F0.v &= ~0x80u;
    }
}

/* con el bit 0x8000: rasterizado por la tabla 0 y textura por la 3, que pasa a ser (R, R, R, A); marca 0x20 */
void fn_80085838(u16 x) {
    if (x & 0x8000) {
        GXSetTevSwapMode(0, 3, 3);
        GXSetTevSwapModeTable(3, 0, 0, 0, 3);
        lbl_802770F0.v |= 0x20;
    }
}

/* etapa 0 del TEV por modo (m & 0xF): 1 color de la textura sin modular; 4/5 color del rasterizado (modulado o
 * sumado); 8 textura × rasterizado; 15 GXSetTevOp(0, 4) (paso del rasterizado); el resto, textura × rasterizado
 * con clamp. Alfa: textura × rasterizado. Nada si el modo en caché es el mismo. */
void fn_80085890(u32 m) {
    u32 st = lbl_802770F0.v;
    u32 k;

    if ((st & 0x10) && (st & 0xF) == (m & 0xF)) return;
    k = m & 0xF;
    st = lbl_802770F0.v & ~0xFu;
    lbl_802770F0.v = st;
    lbl_802770F0.v = st | (k | 0x10);
    switch (k) {
    case 1:
        GXSetTevColorIn(0, 0xF, 8, 0xA, 0xF);
        GXSetTevColorOp(0, 1, 0, 0, 0, 0);
        break;
    case 4:
        GXSetTevColorIn(0, 0xA, 0xF, 0xF, 8);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        break;
    case 5:
        GXSetTevColorIn(0, 0xA, 0xF, 0xF, 8);
        GXSetTevColorOp(0, 1, 0, 0, 1, 0);
        break;
    case 8:
        GXSetTevColorIn(0, 0xF, 0xD, 8, 0xF);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        break;
    case 0xF:
        GXSetTevOp(0, 4);
        return;
    default:
        GXSetTevColorIn(0, 0xF, 8, 0xA, 0xF);
        GXSetTevColorOp(0, 0, 0, 0, 1, 0);
        break;
    }
    GXSetTevAlphaIn(0, 7, 4, 5, 7);
    GXSetTevAlphaOp(0, 0, 0, 0, 1, 0);
}

/* copiar el EFB entero (640x480) a la textura de 320x240 tex (sin borrar) */
static void scr_copy(u32 tex) {
    GXSetTexCopySrc(0, 0, 0x280, 0x1E0);
    GXSetTexCopyDst(0x140, 0xF0, 4, 1);
    GXCopyTex(DP(void, tex), 0);
}

/* órdenes de la copia de pantalla; devuelve la textura que corresponda (NULL en las que no devuelven nada) */
void* fn_80085B2C(s32 cmd) {
    u32 r = 0;

    switch ((u32)cmd) {
    case 0:
    case 4:
        if (lbl_80277124.v == 0) {
            u32 size = GXGetTexBufferSize(0x140, 0xF0, 4, 0, 0);

            lbl_80277124.v = GADDR(M_Alloc_Full(lbl_80222BA8, size));
        }
        break;
    case 6:
    case 7:
        if (lbl_80277124.v != 0) scr_copy(lbl_80277124.v);
        r = lbl_80277124.v;
        break;
    case 8:
        if (lbl_8027712C.v != 0) {
            if (lbl_80277128.v != 0) scr_copy(lbl_80277128.v);
            lbl_8027712C.v = (s32)((u32)lbl_8027712C.v - 1);
        }
        r = lbl_80277128.v;
        break;
    case 9:
        GXPixModeSync();
        break;
    case 0xA:
        if (lbl_80277148.v == 0) {
            if (lbl_80277124.v != 0) scr_copy(lbl_80277124.v);
        } else if (lbl_8027712C.v != 0) {
            if (lbl_80277124.v != 0) scr_copy(lbl_80277124.v);
            lbl_8027712C.v = (s32)((u32)lbl_8027712C.v - 1);
        }
        r = lbl_80277124.v;
        break;
    case 0xB:
    case 0xC:
        r = lbl_80277124.v;
        break;
    case 0xD:
        r = lbl_80277128.v;
        break;
    case 0x12:
        lbl_8027712C.v = 2;
        set_DAT_80277148(1);
        break;
    default:
        break;
    }
    return DP(void, r);
}

void set_DAT_80277148(s32 x) { lbl_80277148.v = x; }
#endif
