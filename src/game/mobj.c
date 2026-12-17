/* RKO (01/10/26 07:51) — T5.46: game/mobj.c (0x801ACC50-0x801AD220, G4NJDA; decomp propio desde el asm de GNT4 — KAR no se copia): primer trozo de mobj.c: MObj de HSD (MObj actual, flags y animación: añadir, pedir por flags, actualizar valores y animar). En el DOL, su asm original; en el port, C. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void HSD_AObjInterpretAnim();
void HSD_AObjLoadDesc();
void HSD_AObjRemove();
void HSD_AObjReqAnim();
void HSD_TObjAddAnim();
void HSD_TObjAnimAll();
void HSD_TObjReqAnimAllByFlags();
extern u8 jumptable_802193E4[];
extern u8 lbl_80277934[4];
extern const gf32 lbl_8027BF20;
extern const gf32 lbl_8027BF24;
extern const gf64 lbl_8027BF28;
void HSD_MObjSetCurrent();
void HSD_MObjSetFlags();
void HSD_MObjAddAnim();
void HSD_MObjReqAnimByFlags();
void MObjUpdateFunc();
void HSD_MObjAnim();

asm void HSD_MObjSetCurrent() {
    nofralloc
    stw r3, lbl_80277934(r13)
    blr
}

asm void HSD_MObjSetFlags() {
    nofralloc
    cmplwi r3, 0x0
    beqlr
    lwz r0, 0x4(r3)
    or r0, r0, r4
    stw r0, 0x4(r3)
    blr
}

asm void HSD_MObjAddAnim() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr r31, r4
    stw r30, 0x8(r1)
    mr. r30, r3
    beq lbl_801ACCC0
    cmplwi r31, 0x0
    beq lbl_801ACCC0
    lwz r3, 0x14(r30)
    cmplwi r3, 0x0
    beq lbl_801ACCA8
    bl HSD_AObjRemove
lbl_801ACCA8:
    lwz r3, 0x4(r31)
    bl HSD_AObjLoadDesc
    stw r3, 0x14(r30)
    lwz r3, 0x8(r30)
    lwz r4, 0x8(r31)
    bl HSD_TObjAddAnim
lbl_801ACCC0:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    lwz r30, 0x8(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

asm void HSD_MObjReqAnimByFlags() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stfd f31, 0x18(r1)
    fmr f31, f1
    stw r31, 0x14(r1)
    mr r31, r4
    stw r30, 0x10(r1)
    mr. r30, r3
    beq lbl_801ACD20
    rlwinm. r0, r31, 0, 29, 29
    beq lbl_801ACD10
    lwz r3, 0x14(r30)
    bl HSD_AObjReqAnim
lbl_801ACD10:
    fmr f1, f31
    lwz r3, 0x8(r30)
    mr r4, r31
    bl HSD_TObjReqAnimAllByFlags
lbl_801ACD20:
    lwz r0, 0x24(r1)
    lfd f31, 0x18(r1)
    lwz r31, 0x14(r1)
    lwz r30, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void MObjUpdateFunc() {
    nofralloc
    cmplwi r3, 0x0
    stwu r1, -0x10(r1)
    beq lbl_801AD1D0
    cmplwi r4, 0xd
    bgt lbl_801AD1D0
    lis r6, jumptable_802193E4@ha
    slwi r0, r4, 2
    addi r4, r6, jumptable_802193E4@l
    lwzx r0, r4, r0
    mtctr r0
    bctr
    lwz r3, 0xc(r3)
    cmplwi r3, 0x0
    beq lbl_801AD1D0
    lfs f0, 0x0(r5)
    lfs f1, lbl_8027BF20(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801ACD8C
    b lbl_801ACDA4
lbl_801ACD8C:
    lfs f1, lbl_8027BF24(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801ACDA0
    b lbl_801ACDA4
lbl_801ACDA0:
    fmr f1, f0
lbl_801ACDA4:
    lfs f0, lbl_8027BF28(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x0(r3)
    b lbl_801AD1D0
    lwz r3, 0xc(r3)
    cmplwi r3, 0x0
    beq lbl_801AD1D0
    lfs f0, 0x0(r5)
    lfs f1, lbl_8027BF20(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801ACDE4
    b lbl_801ACDFC
lbl_801ACDE4:
    lfs f1, lbl_8027BF24(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801ACDF8
    b lbl_801ACDFC
lbl_801ACDF8:
    fmr f1, f0
lbl_801ACDFC:
    lfs f0, lbl_8027BF28(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x1(r3)
    b lbl_801AD1D0
    lwz r3, 0xc(r3)
    cmplwi r3, 0x0
    beq lbl_801AD1D0
    lfs f0, 0x0(r5)
    lfs f1, lbl_8027BF20(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801ACE3C
    b lbl_801ACE54
lbl_801ACE3C:
    lfs f1, lbl_8027BF24(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801ACE50
    b lbl_801ACE54
lbl_801ACE50:
    fmr f1, f0
lbl_801ACE54:
    lfs f0, lbl_8027BF28(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x2(r3)
    b lbl_801AD1D0
    lwz r3, 0xc(r3)
    cmplwi r3, 0x0
    beq lbl_801AD1D0
    lfs f0, 0x0(r5)
    lfs f1, lbl_8027BF20(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801ACE94
    b lbl_801ACEAC
lbl_801ACE94:
    lfs f1, lbl_8027BF24(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801ACEA8
    b lbl_801ACEAC
lbl_801ACEA8:
    fmr f1, f0
lbl_801ACEAC:
    lfs f0, lbl_8027BF28(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x4(r3)
    b lbl_801AD1D0
    lwz r3, 0xc(r3)
    cmplwi r3, 0x0
    beq lbl_801AD1D0
    lfs f0, 0x0(r5)
    lfs f1, lbl_8027BF20(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801ACEEC
    b lbl_801ACF04
lbl_801ACEEC:
    lfs f1, lbl_8027BF24(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801ACF00
    b lbl_801ACF04
lbl_801ACF00:
    fmr f1, f0
lbl_801ACF04:
    lfs f0, lbl_8027BF28(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x5(r3)
    b lbl_801AD1D0
    lwz r3, 0xc(r3)
    cmplwi r3, 0x0
    beq lbl_801AD1D0
    lfs f0, 0x0(r5)
    lfs f1, lbl_8027BF20(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801ACF44
    b lbl_801ACF5C
lbl_801ACF44:
    lfs f1, lbl_8027BF24(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801ACF58
    b lbl_801ACF5C
lbl_801ACF58:
    fmr f1, f0
lbl_801ACF5C:
    lfs f0, lbl_8027BF28(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x6(r3)
    b lbl_801AD1D0
    lwz r3, 0xc(r3)
    cmplwi r3, 0x0
    beq lbl_801AD1D0
    lfs f1, lbl_8027BF24(r2)
    lfs f0, 0x0(r5)
    lfs f2, lbl_8027BF20(r2)
    fsubs f0, f1, f0
    fcmpo cr0, f0, f2
    cror eq, lt, eq
    bne lbl_801ACFA4
    b lbl_801ACFBC
lbl_801ACFA4:
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801ACFB8
    fmr f2, f1
    b lbl_801ACFBC
lbl_801ACFB8:
    fmr f2, f0
lbl_801ACFBC:
    stfs f2, 0xc(r3)
    b lbl_801AD1D0
    lwz r3, 0xc(r3)
    cmplwi r3, 0x0
    beq lbl_801AD1D0
    lfs f0, 0x0(r5)
    lfs f1, lbl_8027BF20(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801ACFE8
    b lbl_801AD000
lbl_801ACFE8:
    lfs f1, lbl_8027BF24(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801ACFFC
    b lbl_801AD000
lbl_801ACFFC:
    fmr f1, f0
lbl_801AD000:
    lfs f0, lbl_8027BF28(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x8(r3)
    b lbl_801AD1D0
    lwz r3, 0xc(r3)
    cmplwi r3, 0x0
    beq lbl_801AD1D0
    lfs f0, 0x0(r5)
    lfs f1, lbl_8027BF20(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801AD040
    b lbl_801AD058
lbl_801AD040:
    lfs f1, lbl_8027BF24(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801AD054
    b lbl_801AD058
lbl_801AD054:
    fmr f1, f0
lbl_801AD058:
    lfs f0, lbl_8027BF28(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x9(r3)
    b lbl_801AD1D0
    lwz r3, 0xc(r3)
    cmplwi r3, 0x0
    beq lbl_801AD1D0
    lfs f0, 0x0(r5)
    lfs f1, lbl_8027BF20(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801AD098
    b lbl_801AD0B0
lbl_801AD098:
    lfs f1, lbl_8027BF24(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801AD0AC
    b lbl_801AD0B0
lbl_801AD0AC:
    fmr f1, f0
lbl_801AD0B0:
    lfs f0, lbl_8027BF28(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0xa(r3)
    b lbl_801AD1D0
    lwz r3, 0x10(r3)
    cmplwi r3, 0x0
    beq lbl_801AD1D0
    lfs f0, 0x0(r5)
    lfs f1, lbl_8027BF20(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801AD0F0
    b lbl_801AD108
lbl_801AD0F0:
    lfs f1, lbl_8027BF24(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801AD104
    b lbl_801AD108
lbl_801AD104:
    fmr f1, f0
lbl_801AD108:
    lfs f0, lbl_8027BF28(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x1(r3)
    b lbl_801AD1D0
    lwz r3, 0x10(r3)
    cmplwi r3, 0x0
    beq lbl_801AD1D0
    lfs f0, 0x0(r5)
    lfs f1, lbl_8027BF20(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801AD148
    b lbl_801AD160
lbl_801AD148:
    lfs f1, lbl_8027BF24(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801AD15C
    b lbl_801AD160
lbl_801AD15C:
    fmr f1, f0
lbl_801AD160:
    lfs f0, lbl_8027BF28(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x2(r3)
    b lbl_801AD1D0
    lwz r3, 0x10(r3)
    cmplwi r3, 0x0
    beq lbl_801AD1D0
    lfs f0, 0x0(r5)
    lfs f1, lbl_8027BF20(r2)
    fcmpo cr0, f0, f1
    cror eq, lt, eq
    bne lbl_801AD1A0
    b lbl_801AD1B8
lbl_801AD1A0:
    lfs f1, lbl_8027BF24(r2)
    fcmpo cr0, f0, f1
    cror eq, gt, eq
    bne lbl_801AD1B4
    b lbl_801AD1B8
lbl_801AD1B4:
    fmr f1, f0
lbl_801AD1B8:
    lfs f0, lbl_8027BF28(r2)
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0x8(r1)
    lwz r0, 0xc(r1)
    stb r0, 0x3(r3)
lbl_801AD1D0:
    addi r1, r1, 0x10
    blr
}

asm void HSD_MObjAnim() {
    nofralloc
    stwu r1, -0x10(r1)
    mflr r0
    stw r0, 0x14(r1)
    stw r31, 0xc(r1)
    mr. r31, r3
    beq lbl_801AD20C
    lwz r5, 0x0(r31)
    mr r4, r31
    lwz r3, 0x14(r31)
    lwz r5, 0x4c(r5)
    bl HSD_AObjInterpretAnim
    lwz r3, 0x8(r31)
    bl HSD_TObjAnimAll
lbl_801AD20C:
    lwz r0, 0x14(r1)
    lwz r31, 0xc(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr
}

#else
/* RKO (01/10/26 08:07) — T5.46: C del port del primer trozo de mobj.c: MObj actual, flags de render, animación del material
 * (cargar la del .dat y la de sus TObj, pedir por flags: bit 0x4 = material) y MObjUpdateFunc, que fija los canales de
 * color del material (0-1 → 0-255 con fctiwz), el alfa (1 - valor, saturado) y los bytes del PE. Firmas con void* como
 * las declara dobj.c. */
#include "sysdolphin/mobj.h"
#include "sysdolphin/aobj.h"
#include "guest/ppcfp.h"

typedef struct DISC_STRUCT HSD_MatAnim {
    DISC_PTR(struct HSD_MatAnim) next; /* 0x0 */
    DISC_PTR(HSD_AObjDesc) aobjdesc;   /* 0x4 */
    DISC_PTR(void) texanim;            /* 0x8 HSD_TexAnim */
} HSD_MatAnim;

extern GPTR(HSD_MObj) lbl_80277934;        /* MObj actual */
extern const gf32 lbl_8027BF20;             /* 0.0f */
extern const gf32 lbl_8027BF24;             /* 1.0f */
extern const gf32 lbl_8027BF28;             /* 255.0f */

void HSD_TObjAddAnim(HSD_TObj* tobj, void* texanim);
void HSD_TObjReqAnimAllByFlags(HSD_TObj* tobj, u32 flags, f32 frame);
void HSD_TObjAnimAll(HSD_TObj* tobj);

void HSD_MObjSetCurrent(void* mobj);
void HSD_MObjSetFlags(HSD_MObj* mobj, u32 flags);
void HSD_MObjAddAnim(void* mobj, void* anim);
void HSD_MObjReqAnimByFlags(void* mobj, u32 flags, f32 frame);
void MObjUpdateFunc(void* obj, u32 type, void* val);
void HSD_MObjAnim(void* mobj);

void HSD_MObjSetCurrent(void* mobj) {
    DP_SET(GV(lbl_80277934), mobj);
}

void HSD_MObjSetFlags(HSD_MObj* mobj, u32 flags) {
    if (mobj == NULL) return;
    mobj->rendermode |= flags;
}

void HSD_MObjAddAnim(void* p, void* a) {
    HSD_MObj* mobj = (HSD_MObj*)p;
    HSD_MatAnim* anim = (HSD_MatAnim*)a;

    if (mobj == NULL || anim == NULL) return;
    if (mobj->aobj != 0) HSD_AObjRemove(DP(void, mobj->aobj));
    DP_SET(mobj->aobj, HSD_AObjLoadDesc(DP(HSD_AObjDesc, anim->aobjdesc)));
    HSD_TObjAddAnim(DP(HSD_TObj, mobj->tobj), DP(void, anim->texanim));
}

void HSD_MObjReqAnimByFlags(void* p, u32 flags, f32 frame) {
    HSD_MObj* mobj = (HSD_MObj*)p;

    if (mobj == NULL) return;
    if (flags & 0x4) HSD_AObjReqAnim(DP(HSD_AObj, mobj->aobj), frame);
    HSD_TObjReqAnimAllByFlags(DP(HSD_TObj, mobj->tobj), flags, frame);
}

/* canal de color: saturar a [0, 1] (NaN pasa tal cual) y 255·v truncado */
static u8 mobj_color_byte(f32 v) {
    f32 c;

    if (v <= lbl_8027BF20.v) {
        c = lbl_8027BF20.v;
    } else if (v >= lbl_8027BF24.v) {
        c = lbl_8027BF24.v;
    } else {
        c = v;
    }
    return (u8)PPC_FCTIWZ(lbl_8027BF28.v * c);
}

/* tipos 1-9: ambiente, difuso y especular (r, g, b); 10: alfa; 11-13: bytes 1-3 del PE */
void MObjUpdateFunc(void* obj, u32 type, void* val) {
    static const u8 mat_byte[10] = {0, 0, 1, 2, 4, 5, 6, 8, 9, 10};
    HSD_MObj* mobj = (HSD_MObj*)obj;
    f32 v;
    u8* dst;

    if (mobj == NULL || type > 13) return;
    switch (type) {
    case 0:
        return;
    case 10: {
        f32 one = lbl_8027BF24.v, a;

        dst = DP(u8, mobj->mat);
        if (dst == NULL) return;
        a = one - ((gf32*)val)->v;
        if (a <= lbl_8027BF20.v) {
            a = lbl_8027BF20.v;
        } else if (a >= one) {
            a = one;
        }
        ((HSD_Material*)dst)->alpha = a;
        return;
    }
    case 11:
    case 12:
    case 13:
        dst = DP(u8, mobj->pe);
        if (dst == NULL) return;
        v = ((gf32*)val)->v;
        dst[type - 10] = mobj_color_byte(v);
        return;
    default:
        dst = DP(u8, mobj->mat);
        if (dst == NULL) return;
        v = ((gf32*)val)->v;
        dst[mat_byte[type]] = mobj_color_byte(v);
        return;
    }
}

void HSD_MObjAnim(void* p) {
    HSD_MObj* mobj = (HSD_MObj*)p;

    if (mobj == NULL) return;
    HSD_AObjInterpretAnim(DP(void, mobj->aobj), (void*)mobj, HSD_OBJ_INFO(mobj)->m4C);
    HSD_TObjAnimAll(DP(HSD_TObj, mobj->tobj));
}
#endif
