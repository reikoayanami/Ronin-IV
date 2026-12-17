/* RKO (27/09/26 11:18) — T5.24: trozo de sysdolphin/baselib/mtx.c (0x801C6A10-0x801C6CE8, G4NJDA; decomp propio): matriz 3×4 desde
 * escala, rotación de Euler (X, Y, Z) y traslación. Con la escala del padre, los términos fuera de la diagonal se
 * compensan (escala del padre / escala del eje ± épsilon). Las tres sumas de productos son fmadds/fmsubs de Gekko. */
#include "guest/ppcfp.h"
#include "sysdolphin/jobj.h"

extern const gf32 lbl_8027C168;   /* 0.0f */
extern const gf32 lbl_8027C16C;   /* 1.0f */
extern const gf32 lbl_8027C1A8;   /* épsilon */
double sin(double x);  /* RKO (22/10/26 14:02) — T5.73 (integración): el asm de MWCC (bl sin/cos) las necesita declaradas */
double cos(double x);
f64 msl_sin(f64 x);   /* RKO (22/10/26 11:12) — T5.73: la libm de MSL (port/src/os/msl_math.c), no la del host */
f64 msl_cos(f64 x);

typedef struct DISC_STRUCT HSD_Mtx {
    f32 m[3][4];
} HSD_Mtx;

static inline f32 inv_eps(f32 s) {
    return s >= lbl_8027C168.v ? lbl_8027C16C.v / (lbl_8027C1A8.v + s) : lbl_8027C16C.v / (s - lbl_8027C1A8.v);
}

#if defined(__MWERKS__)
/* NONMATCHING en C: orden y registros de coma flotante. El DOL usa el asm original; el port, el C. */
asm void HSD_MtxSRT(HSD_Mtx* m, HSD_Vec3* vs, HSD_Vec3* vr, HSD_Vec3* vt, HSD_Vec3* sv) {
    nofralloc
    stwu r1, -0xd0(r1)
    mflr r0
    stw r0, 0xd4(r1)
    stfd f31, 0xc0(r1)
    psq_st f31, 0xc8(r1), 0, 0
    stfd f30, 0xb0(r1)
    psq_st f30, 0xb8(r1), 0, 0
    stfd f29, 0xa0(r1)
    psq_st f29, 0xa8(r1), 0, 0
    stfd f28, 0x90(r1)
    psq_st f28, 0x98(r1), 0, 0
    stfd f27, 0x80(r1)
    psq_st f27, 0x88(r1), 0, 0
    stfd f26, 0x70(r1)
    psq_st f26, 0x78(r1), 0, 0
    stfd f25, 0x60(r1)
    psq_st f25, 0x68(r1), 0, 0
    stfd f24, 0x50(r1)
    psq_st f24, 0x58(r1), 0, 0
    stfd f23, 0x40(r1)
    psq_st f23, 0x48(r1), 0, 0
    stfd f22, 0x30(r1)
    psq_st f22, 0x38(r1), 0, 0
    stfd f21, 0x20(r1)
    psq_st f21, 0x28(r1), 0, 0
    addi r11, r1, 0x20
    bl _savegpr_27
    mr r29, r5
    mr r27, r3
    lfs f1, 0x0(r5)
    mr r28, r4
    mr r30, r6
    mr r31, r7
    bl sin
    frsp f31, f1
    lfs f1, 0x0(r29)
    bl cos
    frsp f30, f1
    lfs f1, 0x4(r29)
    bl sin
    frsp f29, f1
    lfs f1, 0x4(r29)
    bl cos
    frsp f28, f1
    lfs f1, 0x8(r29)
    bl sin
    frsp f27, f1
    lfs f1, 0x8(r29)
    bl cos
    lfs f10, 0x0(r28)
    cmplwi r31, 0x0
    lfs f11, 0x4(r28)
    frsp f1, f1
    lfs f12, 0x8(r28)
    fmr f7, f10
    fmr f4, f10
    fmr f8, f11
    fmr f5, f11
    fmr f9, f12
    fmr f6, f12
    beq lbl_801C6BDC
    lfs f3, 0x0(r31)
    lfs f0, lbl_8027C168(r2)
    fcmpo cr0, f3, f0
    cror eq, gt, eq
    bne lbl_801C6B2C
    lfs f0, lbl_8027C1A8(r2)
    lfs f2, lbl_8027C16C(r2)
    fadds f0, f0, f3
    fdivs f0, f2, f0
    b lbl_801C6B3C
lbl_801C6B2C:
    lfs f0, lbl_8027C1A8(r2)
    lfs f2, lbl_8027C16C(r2)
    fsubs f0, f3, f0
    fdivs f0, f2, f0
lbl_801C6B3C:
    lfs f2, 0x4(r31)
    lfs f13, lbl_8027C168(r2)
    fcmpo cr0, f2, f13
    cror eq, gt, eq
    bne lbl_801C6B64
    lfs f13, lbl_8027C1A8(r2)
    lfs f24, lbl_8027C16C(r2)
    fadds f13, f13, f2
    fdivs f23, f24, f13
    b lbl_801C6B74
lbl_801C6B64:
    lfs f13, lbl_8027C1A8(r2)
    lfs f24, lbl_8027C16C(r2)
    fsubs f13, f2, f13
    fdivs f23, f24, f13
lbl_801C6B74:
    lfs f21, 0x8(r31)
    lfs f13, lbl_8027C168(r2)
    fcmpo cr0, f21, f13
    cror eq, gt, eq
    bne lbl_801C6B9C
    lfs f13, lbl_8027C1A8(r2)
    lfs f24, lbl_8027C16C(r2)
    fadds f13, f13, f21
    fdivs f22, f24, f13
    b lbl_801C6BAC
lbl_801C6B9C:
    lfs f13, lbl_8027C1A8(r2)
    lfs f24, lbl_8027C16C(r2)
    fsubs f13, f21, f13
    fdivs f22, f24, f13
lbl_801C6BAC:
    fmuls f24, f2, f0
    fmuls f25, f21, f0
    fmuls f26, f3, f23
    fmuls f13, f21, f23
    fmuls f3, f3, f22
    fmuls f0, f2, f22
    fmuls f5, f5, f24
    fmuls f6, f6, f25
    fmuls f7, f7, f26
    fmuls f9, f9, f13
    fmuls f10, f10, f3
    fmuls f11, f11, f0
lbl_801C6BDC:
    fmuls f0, f4, f28
    fmuls f4, f7, f28
    fneg f3, f10
    fmuls f7, f1, f0
    fmuls f13, f31, f29
    fmuls f2, f30, f27
    fmuls f0, f30, f1
    stfs f7, 0x0(r27)
    fmuls f10, f27, f4
    fmsubs f2, f1, f13, f2
    fmadds f7, f27, f13, f0
    fmuls f4, f11, f31
    stfs f10, 0x10(r27)
    fmuls f0, f3, f29
    fmuls f5, f5, f2
    fmuls f10, f30, f29
    fmuls f3, f31, f27
    stfs f0, 0x20(r27)
    fmuls f2, f31, f1
    fmuls f0, f12, f30
    stfs f5, 0x4(r27)
    fmuls f5, f8, f7
    fmadds f3, f1, f10, f3
    fmsubs f1, f27, f10, f2
    fmuls f4, f28, f4
    stfs f5, 0x14(r27)
    fmuls f2, f6, f3
    fmuls f1, f9, f1
    stfs f4, 0x24(r27)
    fmuls f0, f28, f0
    stfs f2, 0x8(r27)
    stfs f1, 0x18(r27)
    stfs f0, 0x28(r27)
    lfs f0, 0x0(r30)
    stfs f0, 0xc(r27)
    lfs f0, 0x4(r30)
    stfs f0, 0x1c(r27)
    lfs f0, 0x8(r30)
    stfs f0, 0x2c(r27)
    psq_l f31, 0xc8(r1), 0, 0
    lfd f31, 0xc0(r1)
    psq_l f30, 0xb8(r1), 0, 0
    lfd f30, 0xb0(r1)
    psq_l f29, 0xa8(r1), 0, 0
    lfd f29, 0xa0(r1)
    psq_l f28, 0x98(r1), 0, 0
    lfd f28, 0x90(r1)
    psq_l f27, 0x88(r1), 0, 0
    lfd f27, 0x80(r1)
    psq_l f26, 0x78(r1), 0, 0
    lfd f26, 0x70(r1)
    psq_l f25, 0x68(r1), 0, 0
    lfd f25, 0x60(r1)
    psq_l f24, 0x58(r1), 0, 0
    lfd f24, 0x50(r1)
    psq_l f23, 0x48(r1), 0, 0
    lfd f23, 0x40(r1)
    psq_l f22, 0x38(r1), 0, 0
    lfd f22, 0x30(r1)
    psq_l f21, 0x28(r1), 0, 0
    addi r11, r1, 0x20
    lfd f21, 0x20(r1)
    bl _restgpr_27
    lwz r0, 0xd4(r1)
    mtlr r0
    addi r1, r1, 0xd0
    blr
}
#else
void HSD_MtxSRT(HSD_Mtx* m, HSD_Vec3* vs, HSD_Vec3* vr, HSD_Vec3* vt, HSD_Vec3* sv) {
    f32 sx = msl_sin(vr->x);
    f32 cx = msl_cos(vr->x);
    f32 sy = msl_sin(vr->y);
    f32 cy = msl_cos(vr->y);
    f32 sz = msl_sin(vr->z);
    f32 cz = msl_cos(vr->z);
    f32 s00 = vs->x, s10 = vs->x, s20 = vs->x;
    f32 s01 = vs->y, s11 = vs->y, s21 = vs->y;
    f32 s02 = vs->z, s12 = vs->z, s22 = vs->z;

    if (sv != NULL) {
        f32 ix = inv_eps(sv->x);
        f32 iy = inv_eps(sv->y);
        f32 iz = inv_eps(sv->z);

        s01 *= sv->y * ix;
        s02 *= sv->z * ix;
        s10 *= sv->x * iy;
        s12 *= sv->z * iy;
        s20 *= sv->x * iz;
        s21 *= sv->y * iz;
    }
    m->m[0][0] = cz * (s00 * cy);
    m->m[1][0] = sz * (s10 * cy);
    m->m[2][0] = -s20 * sy;
    m->m[0][1] = s01 * PPC_FMSUBS(cz, sx * sy, cx * sz);
    m->m[1][1] = s11 * PPC_FMADDS(sz, sx * sy, cx * cz);
    m->m[2][1] = cy * (s21 * sx);
    m->m[0][2] = s02 * PPC_FMADDS(cz, cx * sy, sx * sz);
    m->m[1][2] = s12 * PPC_FMSUBS(sz, cx * sy, sx * cz);
    m->m[2][2] = cy * (s22 * cx);
    m->m[0][3] = vt->x;
    m->m[1][3] = vt->y;
    m->m[2][3] = vt->z;
}
#endif
