/* RKO (27/09/26 12:57) — T5.28: trozo de sysdolphin/baselib/mtx.c (0x801C6CE8-0x801C7038, G4NJDA; decomp propio): HSD_MtxSRTQuat (escala · cuaternión + traslación, con compensación de la escala del padre), HSD_MtxScaledAdd y HSD_VecGetOrthogonal. En el DOL, su asm original; en el port, C de HSD_MtxSRTQuat y (T5.49) HSD_MtxScaledAdd. */
#include "guest/ppcfp.h"
#include "sysdolphin/jobj.h"

EXTERN_C_BEGIN
void HSD_MtxSRTQuat(f32* m, HSD_Vec3* vs, f32* q, HSD_Vec3* vt, HSD_Vec3* psv);
EXTERN_C_END

#if defined(__MWERKS__)
void PSMTXConcat();
void PSMTXQuat();
void PSMTXScale();
void PSVECCrossProduct();
extern const gf32 lbl_8027C168;
extern const gf32 lbl_8027C16C;
extern const gf32 lbl_8027C1A8;
void HSD_MtxScaledAdd();
void HSD_VecGetOrthogonal();

asm void HSD_MtxSRTQuat(f32* m, HSD_Vec3* vs, f32* q, HSD_Vec3* vt, HSD_Vec3* psv) {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stw r31, 0x4c(r1)
    mr r31, r7
    stw r30, 0x48(r1)
    mr r30, r6
    stw r29, 0x44(r1)
    mr r29, r5
    stw r28, 0x40(r1)
    mr r28, r3
    lfs f1, 0x0(r4)
    lfs f2, 0x4(r4)
    lfs f3, 0x8(r4)
    bl PSMTXScale
    mr r4, r29
    addi r3, r1, 0x8
    bl PSMTXQuat
    cmplwi r31, 0x0
    beq lbl_801C6E4C
    lfs f2, 0x0(r31)
    lfs f0, lbl_8027C168(r2)
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_801C6D60
    lfs f0, lbl_8027C1A8(r2)
    lfs f1, lbl_8027C16C(r2)
    fadds f0, f0, f2
    fdivs f4, f1, f0
    b lbl_801C6D70
lbl_801C6D60:
    lfs f0, lbl_8027C1A8(r2)
    lfs f1, lbl_8027C16C(r2)
    fsubs f0, f2, f0
    fdivs f4, f1, f0
lbl_801C6D70:
    lfs f3, 0x4(r31)
    lfs f0, lbl_8027C168(r2)
    fcmpo cr0, f3, f0
    cror eq, gt, eq
    bne lbl_801C6D98
    lfs f0, lbl_8027C1A8(r2)
    lfs f1, lbl_8027C16C(r2)
    fadds f0, f0, f3
    fdivs f7, f1, f0
    b lbl_801C6DA8
lbl_801C6D98:
    lfs f0, lbl_8027C1A8(r2)
    lfs f1, lbl_8027C16C(r2)
    fsubs f0, f3, f0
    fdivs f7, f1, f0
lbl_801C6DA8:
    lfs f2, 0x8(r31)
    lfs f0, lbl_8027C168(r2)
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne lbl_801C6DD0
    lfs f0, lbl_8027C1A8(r2)
    lfs f1, lbl_8027C16C(r2)
    fadds f0, f0, f2
    fdivs f8, f1, f0
    b lbl_801C6DE0
lbl_801C6DD0:
    lfs f0, lbl_8027C1A8(r2)
    lfs f1, lbl_8027C16C(r2)
    fsubs f0, f2, f0
    fdivs f8, f1, f0
lbl_801C6DE0:
    fmuls f0, f3, f4
    lfs f1, 0xc(r1)
    lfs f6, 0x10(r1)
    lfs f5, 0x18(r1)
    fmuls f0, f1, f0
    lfs f3, 0x20(r1)
    lfs f2, 0x28(r1)
    lfs f1, 0x2c(r1)
    stfs f0, 0xc(r1)
    lfs f0, 0x4(r31)
    fmuls f4, f0, f4
    fmuls f0, f0, f8
    fmuls f4, f6, f4
    fmuls f0, f1, f0
    stfs f4, 0x10(r1)
    lfs f1, 0x0(r31)
    fmuls f4, f1, f7
    fmuls f1, f1, f8
    fmuls f4, f5, f4
    fmuls f1, f2, f1
    stfs f4, 0x18(r1)
    lfs f2, 0x8(r31)
    fmuls f2, f2, f7
    stfs f1, 0x28(r1)
    stfs f0, 0x2c(r1)
    fmuls f0, f3, f2
    stfs f0, 0x20(r1)
lbl_801C6E4C:
    mr r4, r28
    mr r5, r28
    addi r3, r1, 0x8
    bl PSMTXConcat
    lfs f0, 0x0(r30)
    stfs f0, 0xc(r28)
    lfs f0, 0x4(r30)
    stfs f0, 0x1c(r28)
    lfs f0, 0x8(r30)
    stfs f0, 0x2c(r28)
    lwz r31, 0x4c(r1)
    lwz r30, 0x48(r1)
    lwz r29, 0x44(r1)
    lwz r28, 0x40(r1)
    lwz r0, 0x54(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}

asm void HSD_MtxScaledAdd() {
    nofralloc
    lfs f2, 0x0(r3)
    lfs f0, 0x0(r4)
    fmadds f0, f1, f2, f0
    stfs f0, 0x0(r5)
    lfs f2, 0x4(r3)
    lfs f0, 0x4(r4)
    fmadds f0, f1, f2, f0
    stfs f0, 0x4(r5)
    lfs f2, 0x8(r3)
    lfs f0, 0x8(r4)
    fmadds f0, f1, f2, f0
    stfs f0, 0x8(r5)
    lfs f2, 0xc(r3)
    lfs f0, 0xc(r4)
    fmadds f0, f1, f2, f0
    stfs f0, 0xc(r5)
    lfs f2, 0x10(r3)
    lfs f0, 0x10(r4)
    fmadds f0, f1, f2, f0
    stfs f0, 0x10(r5)
    lfs f2, 0x14(r3)
    lfs f0, 0x14(r4)
    fmadds f0, f1, f2, f0
    stfs f0, 0x14(r5)
    lfs f2, 0x18(r3)
    lfs f0, 0x18(r4)
    fmadds f0, f1, f2, f0
    stfs f0, 0x18(r5)
    lfs f2, 0x1c(r3)
    lfs f0, 0x1c(r4)
    fmadds f0, f1, f2, f0
    stfs f0, 0x1c(r5)
    lfs f2, 0x20(r3)
    lfs f0, 0x20(r4)
    fmadds f0, f1, f2, f0
    stfs f0, 0x20(r5)
    lfs f2, 0x24(r3)
    lfs f0, 0x24(r4)
    fmadds f0, f1, f2, f0
    stfs f0, 0x24(r5)
    lfs f2, 0x28(r3)
    lfs f0, 0x28(r4)
    fmadds f0, f1, f2, f0
    stfs f0, 0x28(r5)
    lfs f2, 0x2c(r3)
    lfs f0, 0x2c(r4)
    fmadds f0, f1, f2, f0
    stfs f0, 0x2c(r5)
    blr
}

asm void HSD_VecGetOrthogonal() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    mr r5, r4
    stw r0, 0x24(r1)
    lfs f1, 0x0(r3)
    lfs f2, 0x4(r3)
    fcmpo cr0, f1, f2
    cror eq, lt, eq
    bne lbl_801C6FD4
    lfs f0, 0x8(r3)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne lbl_801C6FB0
    lfs f0, lbl_8027C168(r2)
    mr r4, r3
    lfs f1, lbl_8027C16C(r2)
    addi r3, r1, 0x8
    stfs f0, 0xc(r1)
    stfs f1, 0x8(r1)
    stfs f0, 0x10(r1)
    bl PSVECCrossProduct
    b lbl_801C7028
lbl_801C6FB0:
    lfs f1, lbl_8027C168(r2)
    mr r4, r3
    lfs f0, lbl_8027C16C(r2)
    addi r3, r1, 0x8
    stfs f1, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    bl PSVECCrossProduct
    b lbl_801C7028
lbl_801C6FD4:
    lfs f0, 0x8(r3)
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne lbl_801C7008
    lfs f1, lbl_8027C168(r2)
    mr r4, r3
    lfs f0, lbl_8027C16C(r2)
    addi r3, r1, 0x8
    stfs f1, 0x8(r1)
    stfs f0, 0xc(r1)
    stfs f1, 0x10(r1)
    bl PSVECCrossProduct
    b lbl_801C7028
lbl_801C7008:
    lfs f1, lbl_8027C168(r2)
    mr r4, r3
    lfs f0, lbl_8027C16C(r2)
    addi r3, r1, 0x8
    stfs f1, 0x8(r1)
    stfs f1, 0xc(r1)
    stfs f0, 0x10(r1)
    bl PSVECCrossProduct
lbl_801C7028:
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

#else
extern const gf32 lbl_8027C168;  /* 0.0f */
extern const gf32 lbl_8027C16C;  /* 1.0f */
extern const gf32 lbl_8027C1A8;  /* épsilon */
void PSMTXScale(f32* m, f32 x, f32 y, f32 z);
void PSMTXQuat(f32* m, const void* q);
void PSMTXConcat(f32* a, f32* b, f32* ab);

static f32 inv_eps(f32 s) {
    return s >= lbl_8027C168.v ? lbl_8027C16C.v / (lbl_8027C1A8.v + s) : lbl_8027C16C.v / (s - lbl_8027C1A8.v);
}

/* como HSD_MtxSRT pero con la rotación en cuaternión; la compensación de la escala del padre usa psv.y en el término
 * (0, 2), como el original */
void HSD_MtxSRTQuat(f32* m, HSD_Vec3* vs, f32* q, HSD_Vec3* vt, HSD_Vec3* psv) {
    typedef struct DISC_STRUCT { f32 v[12]; } BEM;
    BEM r;

    PSMTXScale(m, vs->x, vs->y, vs->z);
    PSMTXQuat((f32*)&r, q);
    if (psv != NULL) {
        f32 ix = inv_eps(psv->x);
        f32 iy = inv_eps(psv->y);
        f32 iz = inv_eps(psv->z);

        r.v[1] *= psv->y * ix;
        r.v[2] *= psv->y * ix;
        r.v[4] *= psv->x * iy;
        r.v[8] *= psv->x * iz;
        r.v[9] *= psv->y * iz;
        r.v[6] *= psv->z * iy;
    }
    PSMTXConcat((f32*)&r, m, m);
    ((gf32*)m)[3].v = vt->x;
    ((gf32*)m)[7].v = vt->y;
    ((gf32*)m)[11].v = vt->z;
}

/* dst = scale·src + add, elemento a elemento (fmadds) sobre las 12 entradas de una Mtx */
void HSD_MtxScaledAdd(void* src, void* add, void* dst, f32 scale) {
    const gf32* s = (const gf32*)src;
    const gf32* a = (const gf32*)add;
    gf32* d = (gf32*)dst;
    int i;

    for (i = 0; i < 12; i++) {
        d[i].v = PPC_FMADDS(scale, s[i].v, a[i].v);
    }
}

/* RKO (04/11/26 18:11) — T5.80 (P4): HSD_VecGetOrthogonal desde el asm: dst = e × src, con e el eje (1, 0, 0), (0, 1, 0) o
 * (0, 0, 1) de la componente MENOR de src (con signo, no en valor absoluto; con empate gana la primera). Las comparaciones
 * son fcmpo + cror lt|eq: con NaN se toma la otra rama (x > y o NaN: se mira y frente a z; luego, z). El eje se escribe con
 * stfs de 0.0 y 1.0 (lbl_8027C168/C16C) en la pila. */
void PSVECCrossProduct(const void* a, const void* b, void* d);

void HSD_VecGetOrthogonal(const void* src, void* dst) {
    const gf32* v = (const gf32*)src;
    gf32 e[3];

    e[0].v = lbl_8027C168.v;
    e[1].v = lbl_8027C168.v;
    e[2].v = lbl_8027C168.v;
    if (v[0].v <= v[1].v) {
        if (v[0].v <= v[2].v) {
            e[0].v = lbl_8027C16C.v;
        } else {
            e[2].v = lbl_8027C16C.v;
        }
    } else if (v[1].v <= v[2].v) {
        e[1].v = lbl_8027C16C.v;
    } else {
        e[2].v = lbl_8027C16C.v;
    }
    PSVECCrossProduct((void*)e, src, dst);
}
#endif
