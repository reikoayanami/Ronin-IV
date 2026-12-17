/* RKO (27/09/26 12:32) — T5.26: game/seq_cmdcmn4.c = 4.º trozo de seq_cmdcmn.c (0x800A32C0-0x800A3ED4, G4NJDA): grupo 0x08 =
 * SEQ_CmdF (aritmética en coma flotante de la VM: mov, + − × ÷, comparar con margen, raíz e inversa de la raíz con
 * frsqrte y 3 pasos de Newton, seno/coseno/tangente de tabla con el ángulo entero de 16 bits, atan2, clamp, aleatorio,
 * parte fraccionaria, valor absoluto) y 0x07 = SEQ_CmdIL. En el DOL, su asm (tablas de salto en el .data de la TU);
 * en el port, C de SEQ_CmdF. C++ en el DOL. */
#include "game/seq.h"
#include "guest/ppcfp.h"

#define SEQ_ACC 0x15

#ifndef __cplusplus
#define SEQ_CmdF SEQ_CmdF__FP6_SEQ_TP6SREG_TPUi
#define SEQ_CmdIL SEQ_CmdIL__FP6_SEQ_TP6SREG_TPUi
#endif

EXTERN_C_BEGIN
extern GPTR(f32) lbl_8027703C;      /* tabla de senos (0x4000 entradas) */
extern const gf32 lbl_802796A8;      /* margen de la comparación */
extern const gf32 lbl_802796B0;      /* 0.0f */
extern const gf32 lbl_802796B4;      /* 1.0f */
extern const gf32 lbl_802796BC;      /* 65536.0f (divisor del aleatorio) */
extern const gf64 lbl_802796C0;      /* conversión int → float */
extern const u8 lbl_802796D0[7];    /* formato de impresión */
extern const gf64 lbl_802796D8;      /* 0.5 */
extern const gf64 lbl_802796E0;      /* 3.0 */
int sprintf(char* s, const char* fmt, ...);
int HSD_Rand(void);
s32 MATH_atan2(f32 y, f32 x);
EXTERN_C_END

#if defined(__MWERKS__)
EXTERN_C_BEGIN
void __cvt_fp2unsigned();
void __div2i();
void __shl2i();
void __shr2i();
EXTERN_C_END
extern u8 jumptable_8020DE60[];
extern u8 lbl_80201D8C[];
extern u8 jumptable_8020DEAC[];
asm seqw* SEQ_CmdF(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x150(r1)
    mflr r0
    stw r0, 0x154(r1)
    stfd f31, 0x140(r1)
    psq_st f31, 0x148(r1), 0, 0
    stw r31, 0x13c(r1)
    stw r30, 0x138(r1)
    stw r29, 0x134(r1)
    lwz r0, 0x0(r5)
    mr r31, r5
    mr r29, r3
    mr r30, r4
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x12
    bgt lbl_800A3860
    lis r5, jumptable_8020DE60@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020DE60@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r6, r31
    addi r5, r1, 0x20
    bl SEQ_RegCMD1
    lwz r4, 0x20(r1)
    mr r31, r3
    addi r3, r1, 0x24
    lfs f1, 0x0(r4)
    la r4, lbl_802796D0(r2)
    crset 6
    bl sprintf
    mr r3, r29
    addi r4, r1, 0x24
    bl SEQ_Print
    b lbl_800A3860
    mr r7, r31
    addi r5, r1, 0x20
    addi r6, r1, 0x1c
    bl SEQ_RegCMD2
    lwz r4, 0x1c(r1)
    mr r31, r3
    lwz r5, 0x20(r1)
    lfs f0, 0x0(r4)
    fctiwz f0, f0
    stfd f0, 0x128(r1)
    lwz r0, 0x12c(r1)
    stw r0, 0x0(r5)
    lwz r0, 0x0(r5)
    stw r0, 0x54(r30)
    b lbl_800A3860
    mr r7, r31
    addi r5, r1, 0x20
    addi r6, r1, 0x1c
    bl SEQ_RegCMD2
    lwz r5, 0x1c(r1)
    mr r31, r3
    lwz r4, 0x20(r1)
    lfs f0, 0x0(r5)
    stfs f0, 0x0(r4)
    b lbl_800A3860
    mr r7, r31
    addi r5, r1, 0x20
    addi r6, r1, 0x1c
    bl SEQ_RegCMD2
    lwz r5, 0x20(r1)
    mr r31, r3
    lwz r4, 0x1c(r1)
    lfs f1, 0x0(r5)
    lfs f0, 0x0(r4)
    fadds f0, f1, f0
    stfs f0, 0x0(r5)
    b lbl_800A3860
    mr r7, r31
    addi r5, r1, 0x20
    addi r6, r1, 0x1c
    bl SEQ_RegCMD2
    lwz r5, 0x20(r1)
    mr r31, r3
    lwz r4, 0x1c(r1)
    lfs f1, 0x0(r5)
    lfs f0, 0x0(r4)
    fsubs f0, f1, f0
    stfs f0, 0x0(r5)
    b lbl_800A3860
    mr r7, r31
    addi r5, r1, 0x20
    addi r6, r1, 0x1c
    bl SEQ_RegCMD2
    lwz r5, 0x20(r1)
    mr r31, r3
    lwz r4, 0x1c(r1)
    lfs f1, 0x0(r5)
    lfs f0, 0x0(r4)
    fmuls f0, f1, f0
    stfs f0, 0x0(r5)
    b lbl_800A3860
    mr r7, r31
    addi r5, r1, 0x20
    addi r6, r1, 0x1c
    bl SEQ_RegCMD2
    lwz r5, 0x20(r1)
    mr r31, r3
    lwz r4, 0x1c(r1)
    lfs f1, 0x0(r5)
    lfs f0, 0x0(r4)
    fdivs f0, f1, f0
    stfs f0, 0x0(r5)
    b lbl_800A3860
    mr r7, r31
    addi r5, r1, 0x20
    addi r6, r1, 0x1c
    bl SEQ_RegCMD2
    lwz r5, 0x20(r1)
    mr r31, r3
    lwz r4, 0x1c(r1)
    lfs f2, 0x0(r5)
    lfs f3, 0x0(r4)
    lfs f1, lbl_802796A8(r2)
    fsubs f0, f2, f3
    fcmpo cr0, f0, f1
    ble lbl_800A34B0
    li r0, 0x1
    stw r0, 0x54(r30)
    b lbl_800A3860
lbl_800A34B0:
    fsubs f0, f3, f2
    fcmpo cr0, f0, f1
    ble lbl_800A34C8
    li r0, -0x1
    stw r0, 0x54(r30)
    b lbl_800A3860
lbl_800A34C8:
    li r0, 0x0
    stw r0, 0x54(r30)
    b lbl_800A3860
    mr r7, r31
    addi r5, r1, 0x20
    addi r6, r1, 0x1c
    bl SEQ_RegCMD2
    lwz r5, 0x1c(r1)
    mr r31, r3
    lwz r4, 0x20(r1)
    lfs f0, 0x0(r5)
    fneg f0, f0
    stfs f0, 0x0(r4)
    b lbl_800A3860
    mr r7, r31
    addi r5, r1, 0x20
    addi r6, r1, 0x1c
    bl SEQ_RegCMD2
    lwz r4, 0x1c(r1)
    mr r31, r3
    lfs f0, lbl_802796B0(r2)
    lfs f4, 0x0(r4)
    fcmpo cr0, f4, f0
    ble lbl_800A3574
    frsqrte f1, f4
    lfd f3, lbl_802796D8(r2)
    lfd f2, lbl_802796E0(r2)
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f4, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f4, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f4, f0, f2
    fmul f0, f1, f0
    fmul f0, f4, f0
    frsp f0, f0
    stfs f0, 0xc(r1)
    lfs f4, 0xc(r1)
lbl_800A3574:
    lwz r3, 0x20(r1)
    stfs f4, 0x0(r3)
    b lbl_800A3860
    mr r7, r31
    addi r5, r1, 0x20
    addi r6, r1, 0x1c
    bl SEQ_RegCMD2
    lwz r4, 0x1c(r1)
    mr r31, r3
    lfs f2, lbl_802796B4(r2)
    lfs f1, 0x0(r4)
    lfs f0, lbl_802796B0(r2)
    fdivs f4, f2, f1
    fcmpo cr0, f4, f0
    ble lbl_800A35FC
    frsqrte f1, f4
    lfd f3, lbl_802796D8(r2)
    lfd f2, lbl_802796E0(r2)
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f4, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f4, f0, f2
    fmul f1, f1, f0
    fmul f0, f1, f1
    fmul f1, f3, f1
    fnmsub f0, f4, f0, f2
    fmul f0, f1, f0
    fmul f0, f4, f0
    frsp f0, f0
    stfs f0, 0x8(r1)
    lfs f4, 0x8(r1)
lbl_800A35FC:
    lwz r3, 0x20(r1)
    stfs f4, 0x0(r3)
    b lbl_800A3860
    mr r7, r31
    addi r5, r1, 0x20
    addi r6, r1, 0x1c
    bl SEQ_RegCMD2
    lwz r4, 0x1c(r1)
    mr r31, r3
    lwz r5, lbl_8027703C(r13)
    lwz r4, 0x0(r4)
    lwz r3, 0x20(r1)
    addi r0, r4, 0x2
    rlwinm r0, r0, 0, 16, 29
    lfsx f0, r5, r0
    stfs f0, 0x0(r3)
    b lbl_800A3860
    mr r7, r31
    addi r5, r1, 0x20
    addi r6, r1, 0x1c
    bl SEQ_RegCMD2
    lwz r4, 0x1c(r1)
    mr r31, r3
    lwz r5, lbl_8027703C(r13)
    lwz r4, 0x0(r4)
    lwz r3, 0x20(r1)
    addi r0, r4, 0x2
    srawi r4, r0, 2
    addi r0, r4, 0x1000
    rlwinm r0, r0, 2, 16, 29
    lfsx f0, r5, r0
    stfs f0, 0x0(r3)
    b lbl_800A3860
    mr r7, r31
    addi r5, r1, 0x20
    addi r6, r1, 0x1c
    bl SEQ_RegCMD2
    lwz r4, 0x1c(r1)
    mr r31, r3
    lwz r5, lbl_8027703C(r13)
    lwz r4, 0x0(r4)
    lwz r3, 0x20(r1)
    addi r0, r4, 0x2
    srawi r4, r0, 2
    addi r0, r4, 0x1000
    rlwinm r4, r4, 2, 16, 29
    rlwinm r0, r0, 2, 16, 29
    lfsx f1, r5, r4
    lfsx f0, r5, r0
    fdivs f0, f1, f0
    stfs f0, 0x0(r3)
    b lbl_800A3860
    lwz r29, 0x5c(r30)
    mr r7, r31
    addi r5, r1, 0x18
    addi r6, r1, 0x1c
    bl SEQ_RegCMD2
    lwz r4, 0x1c(r1)
    mr r31, r3
    lfs f2, 0x0(r29)
    lfs f1, 0x0(r4)
    bl MATH_atan2
    lwz r4, 0x18(r1)
    stw r3, 0x0(r4)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800A3860
    mr r7, r31
    addi r5, r1, 0x20
    addi r6, r1, 0x1c
    bl SEQ_RegCMD2
    lwz r5, 0x20(r1)
    mr r31, r3
    lwz r4, 0x1c(r1)
    lfs f0, 0x0(r5)
    lfs f1, 0x0(r4)
    lwz r3, 0x5c(r30)
    fcmpo cr0, f0, f1
    bge lbl_800A3740
    b lbl_800A3754
lbl_800A3740:
    lfs f1, 0x0(r3)
    fcmpo cr0, f0, f1
    ble lbl_800A3750
    b lbl_800A3754
lbl_800A3750:
    fmr f1, f0
lbl_800A3754:
    stfs f1, 0x0(r5)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800A3860
    mr r7, r31
    addi r5, r1, 0x20
    addi r6, r1, 0x1c
    bl SEQ_RegCMD2
    lwz r4, 0x1c(r1)
    mr r31, r3
    lwz r29, 0x5c(r30)
    lfs f31, 0x0(r4)
    bl HSD_Rand
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x12c(r1)
    lfs f0, 0x0(r29)
    stw r0, 0x128(r1)
    lfd f3, lbl_802796C0(r2)
    fsubs f1, f0, f31
    lfd f2, 0x128(r1)
    lfs f0, lbl_802796BC(r2)
    fsubs f2, f2, f3
    lwz r3, 0x20(r1)
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    fadds f0, f31, f0
    stfs f0, 0x0(r3)
    lwz r3, 0x5c(r30)
    addi r0, r3, 0x4
    stw r0, 0x5c(r30)
    b lbl_800A3860
    mr r7, r31
    addi r5, r1, 0x14
    addi r6, r1, 0x10
    bl SEQ_RegCMD2
    lwz r5, 0x14(r1)
    mr r31, r3
    lwz r4, 0x10(r1)
    lfs f1, 0x0(r5)
    lfs f0, 0x0(r4)
    fdivs f0, f1, f0
    stfs f0, 0x0(r5)
    lwz r30, 0x14(r1)
    lfs f1, 0x0(r30)
    bl __cvt_fp2unsigned
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x12c(r1)
    lfd f2, lbl_802796C0(r2)
    stw r0, 0x128(r1)
    lfs f0, 0x0(r30)
    lfd f1, 0x128(r1)
    fsubs f1, f1, f2
    fsubs f0, f0, f1
    stfs f0, 0x0(r30)
    b lbl_800A3860
    mr r6, r31
    addi r5, r1, 0x20
    bl SEQ_RegCMD1
    lwz r4, 0x20(r1)
    mr r31, r3
    lfs f0, 0x0(r4)
    fabs f0, f0
    frsp f0, f0
    stfs f0, 0x0(r4)
lbl_800A3860:
    mr r3, r31
    psq_l f31, 0x148(r1), 0, 0
    lwz r0, 0x154(r1)
    lfd f31, 0x140(r1)
    lwz r31, 0x13c(r1)
    lwz r30, 0x138(r1)
    lwz r29, 0x134(r1)
    mtlr r0
    addi r1, r1, 0x150
    blr
}

asm seqw* SEQ_CmdIL(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    nofralloc
    stwu r1, -0x130(r1)
    mflr r0
    stw r0, 0x134(r1)
    stw r31, 0x12c(r1)
    mr r31, r5
    stw r30, 0x128(r1)
    mr r30, r4
    stw r29, 0x124(r1)
    mr r29, r3
    lwz r0, 0x0(r5)
    extrwi r0, r0, 8, 8
    cmplwi r0, 0x16
    bgt lbl_800A3EB4
    lis r5, jumptable_8020DEAC@ha
    slwi r0, r0, 2
    addi r5, r5, jumptable_8020DEAC@l
    lwzx r0, r5, r0
    mtctr r0
    bctr
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r6, 0xc(r1)
    mr r0, r3
    lis r4, lbl_80201D8C@ha
    addi r3, r1, 0x10
    lwz r5, 0x0(r6)
    addi r4, r4, lbl_80201D8C@l
    lwz r6, 0x4(r6)
    mr r31, r0
    mr r7, r5
    mr r8, r6
    crclr 6
    bl sprintf
    mr r3, r29
    addi r4, r1, 0x10
    bl SEQ_Print
    b lbl_800A3EB4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r4, 0x8(r1)
    lis r0, 0x4330
    stw r0, 0x110(r1)
    mr r31, r3
    lwz r0, 0x4(r4)
    lfd f1, lbl_802796C0(r2)
    xoris r0, r0, 0x8000
    lwz r3, 0xc(r1)
    stw r0, 0x114(r1)
    lfd f0, 0x110(r1)
    fsubs f0, f0, f1
    stfs f0, 0x0(r3)
    b lbl_800A3EB4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r6, 0x8(r1)
    mr r31, r3
    lwz r5, 0xc(r1)
    li r4, 0x0
    lwz r0, 0x0(r6)
    lwz r3, 0x4(r6)
    stw r3, 0x4(r5)
    stw r0, 0x0(r5)
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    lwz r3, 0x4(r3)
    xor r0, r0, r4
    xor r3, r3, r4
    or. r0, r3, r0
    beq lbl_800A39B4
    li r4, 0x1
lbl_800A39B4:
    stw r4, 0x54(r30)
    b lbl_800A3EB4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r7, 0xc(r1)
    mr r31, r3
    lwz r5, 0x8(r1)
    li r4, 0x0
    lwz r6, 0x0(r7)
    lwz r0, 0x0(r5)
    lwz r7, 0x4(r7)
    lwz r3, 0x4(r5)
    and r0, r6, r0
    xor r0, r0, r4
    and r3, r7, r3
    xor r3, r3, r4
    or. r0, r3, r0
    beq lbl_800A3A08
    li r4, 0x1
lbl_800A3A08:
    stw r4, 0x54(r30)
    b lbl_800A3EB4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0x8(r1)
    mr r31, r3
    lwz r7, 0xc(r1)
    li r4, 0x0
    lwz r0, 0x4(r5)
    lwz r6, 0x4(r7)
    lwz r3, 0x0(r5)
    nor r0, r0, r0
    lwz r5, 0x0(r7)
    and r0, r6, r0
    nor r3, r3, r3
    stw r0, 0x4(r7)
    and r0, r5, r3
    stw r0, 0x0(r7)
    lwz r3, 0xc(r1)
    lwz r0, 0x0(r3)
    lwz r3, 0x4(r3)
    xor r0, r0, r4
    xor r3, r3, r4
    or. r0, r3, r0
    beq lbl_800A3A78
    li r4, 0x1
lbl_800A3A78:
    stw r4, 0x54(r30)
    b lbl_800A3EB4
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r6, 0xc(r1)
    mr r31, r3
    li r0, 0x1
    li r4, 0x0
    lwz r5, 0x4(r6)
    lwz r3, 0x0(r6)
    addc r0, r5, r0
    stw r0, 0x4(r6)
    adde r0, r3, r4
    stw r0, 0x0(r6)
    lwz r3, 0xc(r1)
    lwz r0, 0x4(r3)
    stw r0, 0x54(r30)
    b lbl_800A3EB4
    mr r6, r31
    addi r5, r1, 0xc
    bl SEQ_RegCMD1
    lwz r5, 0xc(r1)
    mr r31, r3
    li r4, -0x1
    lwz r0, 0x4(r5)
    lwz r3, 0x0(r5)
    addc r0, r0, r4
    stw r0, 0x4(r5)
    adde r0, r3, r4
    stw r0, 0x0(r5)
    lwz r3, 0xc(r1)
    lwz r0, 0x4(r3)
    stw r0, 0x54(r30)
    b lbl_800A3EB4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r7, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r6, 0x4(r7)
    lwz r0, 0x4(r4)
    lwz r5, 0x0(r7)
    lwz r3, 0x0(r4)
    addc r0, r6, r0
    stw r0, 0x4(r7)
    adde r0, r5, r3
    stw r0, 0x0(r7)
    lwz r3, 0xc(r1)
    lwz r0, 0x4(r3)
    stw r0, 0x54(r30)
    b lbl_800A3EB4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r7, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r6, 0x4(r7)
    lwz r0, 0x4(r4)
    lwz r5, 0x0(r7)
    lwz r3, 0x0(r4)
    subfc r0, r0, r6
    stw r0, 0x4(r7)
    subfe r0, r3, r5
    stw r0, 0x0(r7)
    lwz r3, 0xc(r1)
    lwz r0, 0x4(r3)
    stw r0, 0x54(r30)
    b lbl_800A3EB4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r8, 0xc(r1)
    mr r31, r3
    lwz r5, 0x8(r1)
    lwz r7, 0x4(r8)
    lwz r4, 0x4(r5)
    lwz r6, 0x0(r8)
    mullw r0, r7, r4
    lwz r5, 0x0(r5)
    mulhwu r3, r7, r4
    stw r0, 0x4(r8)
    mullw r4, r6, r4
    mullw r0, r7, r5
    add r3, r3, r4
    add r0, r3, r0
    stw r0, 0x0(r8)
    lwz r3, 0xc(r1)
    lwz r0, 0x4(r3)
    stw r0, 0x54(r30)
    b lbl_800A3EB4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r6, 0x8(r1)
    mr r31, r3
    lwz r4, 0xc(r1)
    lwz r5, 0x0(r6)
    lwz r3, 0x0(r4)
    lwz r4, 0x4(r4)
    lwz r6, 0x4(r6)
    bl __div2i
    lwz r5, 0xc(r1)
    stw r4, 0x4(r5)
    stw r3, 0x0(r5)
    lwz r3, 0xc(r1)
    lwz r0, 0x4(r3)
    stw r0, 0x54(r30)
    b lbl_800A3EB4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0x8(r1)
    mr r31, r3
    lwz r4, 0xc(r1)
    lwz r5, 0x4(r5)
    lwz r3, 0x0(r4)
    lwz r4, 0x4(r4)
    bl __shl2i
    lwz r5, 0xc(r1)
    stw r4, 0x4(r5)
    stw r3, 0x0(r5)
    lwz r3, 0xc(r1)
    lwz r0, 0x4(r3)
    stw r0, 0x54(r30)
    b lbl_800A3EB4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0x8(r1)
    mr r31, r3
    lwz r4, 0xc(r1)
    lwz r5, 0x4(r5)
    lwz r3, 0x0(r4)
    lwz r4, 0x4(r4)
    bl __shr2i
    lwz r5, 0xc(r1)
    stw r4, 0x4(r5)
    stw r3, 0x0(r5)
    lwz r3, 0xc(r1)
    lwz r0, 0x4(r3)
    stw r0, 0x54(r30)
    b lbl_800A3EB4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r7, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r6, 0x4(r7)
    lwz r0, 0x4(r4)
    lwz r5, 0x0(r7)
    lwz r3, 0x0(r4)
    and r0, r6, r0
    stw r0, 0x4(r7)
    and r0, r5, r3
    stw r0, 0x0(r7)
    lwz r3, 0xc(r1)
    lwz r0, 0x4(r3)
    stw r0, 0x54(r30)
    b lbl_800A3EB4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r7, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r6, 0x4(r7)
    lwz r0, 0x4(r4)
    lwz r5, 0x0(r7)
    lwz r3, 0x0(r4)
    or r0, r6, r0
    stw r0, 0x4(r7)
    or r0, r5, r3
    stw r0, 0x0(r7)
    lwz r3, 0xc(r1)
    lwz r0, 0x4(r3)
    stw r0, 0x54(r30)
    b lbl_800A3EB4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r7, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r6, 0x4(r7)
    lwz r0, 0x4(r4)
    lwz r5, 0x0(r7)
    lwz r3, 0x0(r4)
    xor r0, r6, r0
    stw r0, 0x4(r7)
    xor r0, r5, r3
    stw r0, 0x0(r7)
    lwz r3, 0xc(r1)
    lwz r0, 0x4(r3)
    stw r0, 0x54(r30)
    b lbl_800A3EB4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0x8(r1)
    mr r31, r3
    lwz r4, 0xc(r1)
    lwz r0, 0x4(r5)
    lwz r3, 0x0(r5)
    nor r0, r0, r0
    stw r0, 0x4(r4)
    nor r0, r3, r3
    stw r0, 0x0(r4)
    lwz r3, 0xc(r1)
    lwz r0, 0x4(r3)
    stw r0, 0x54(r30)
    b lbl_800A3EB4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0xc(r1)
    mr r31, r3
    lwz r4, 0x8(r1)
    lwz r6, 0x4(r5)
    lwz r0, 0x4(r4)
    subfc r0, r0, r6
    stw r0, 0x54(r30)
    b lbl_800A3EB4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    lwz r5, 0x8(r1)
    mr r31, r3
    lwz r4, 0xc(r1)
    lwz r0, 0x4(r5)
    lwz r3, 0x0(r5)
    subfic r0, r0, 0x0
    stw r0, 0x4(r4)
    subfze r0, r3
    stw r0, 0x0(r4)
    lwz r3, 0xc(r1)
    lwz r0, 0x4(r3)
    stw r0, 0x54(r30)
    b lbl_800A3EB4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    mr r31, r3
    b lbl_800A3EB4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    mr r31, r3
    b lbl_800A3EB4
    mr r7, r31
    addi r5, r1, 0xc
    addi r6, r1, 0x8
    bl SEQ_RegCMD2
    mr r31, r3
lbl_800A3EB4:
    lwz r0, 0x134(r1)
    mr r3, r31
    lwz r31, 0x12c(r1)
    lwz r30, 0x128(r1)
    lwz r29, 0x124(r1)
    mtlr r0
    addi r1, r1, 0x130
    blr
}
#else
/* RKO (22/10/26 11:00) — T5.73: el sprintf de MSL (port/src/os/osreport.c), no el del host (ADR 005) */
int msl_sprintf(char* s, const char* fmt, ...);
#define FA (((gf32*)a)->v)
#define FB (((gf32*)b)->v)
#define POPF() (((gf32*)DP(seqw, r->r[ST_SP]))->v)

/* raíz con frsqrte y 3 pasos de Newton en doble, como el original.
 * RKO (22/10/26 12:35) — T5.73: cada paso es fmul, fmul y fnmsub (x·e² − 3 fusionado, con un solo redondeo; el NaN
 * sin cambiar de signo) y el final, fmul + frsp, como el asm (0x800A3528) y msl_sqrtf de chr_phys.c. El C plano de antes
 * redondeaba dos veces: con --sub 0A (1/b) ppcdiff daba 2 DISTINTOS en 2000 casos (con --sub 09, ninguno) */
static f32 seq_sqrt(f32 x) {
    if (x > lbl_802796B0.v) {
        f64 e = PPC_FRSQRTE(x);
        f64 t;
        int k;

        for (k = 0; k < 3; k++) {
            t = e * e;
            e = lbl_802796D8.v * e;
            t = PPC_FMSUB(x, t, lbl_802796E0.v);
            if (!isnan(t)) t = -t;
            e = e * t;
        }
        return PPC_FRSP((f64)x * e);
    }
    return x;
}

#define SIN_TAB(i) (GVP(f32, lbl_8027703C) + ((i) & 0x3FFF))
static f32 sin_tab(s32 i) { return ((gf32*)SIN_TAB(i))->v; }

seqw* SEQ_CmdF(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;
    char buf[0x100];
    s32 i;
    f32 lo;
    f32 hi;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* imprimir */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        msl_sprintf(buf, (const char*)lbl_802796D0, (f64)FA);
        SEQ_Print(seq, buf);
        break;
    case 0x01: /* RKO (30/09/26 22:09) — T5.44b: a = (s32) b float (fctiwz; el asm 0x800A334C convierte float → entero, no al
                * revés: lo encontró tools/ppcdiff.py) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        SEQ_W(a) = (u32)PPC_FCTIWZ(FB);
        r->r[SEQ_ACC] = SEQ_W(a);
        break;
    case 0x02:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        FA = FB;
        break;
    /* RKO (22/10/26 12:39) — T5.73: 03-06, 0A, 0D, 10 y 11 con PPC_FADDS/FSUBS/FMULS/FDIVS (frA = el primer operando
     * del asm), no con el C plano: con --cases 8000, 06 daba un DISTINTO (cociente subnormal: asm 0x7F, C 0xFF) y la raíz
     * de 0A otros dos (ver seq_sqrt); 07 solo compara (un NaN no pasa nunca) y se queda */
    case 0x03:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        FA = PPC_FADDS(FA, FB);
        break;
    case 0x04:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        FA = PPC_FSUBS(FA, FB);
        break;
    case 0x05:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        FA = PPC_FMULS(FA, FB);
        break;
    case 0x06:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        FA = PPC_FDIVS(FA, FB);
        break;
    case 0x07: /* comparar con margen → r21 = 1 / -1 / 0 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        if (FA - FB > lbl_802796A8.v) {
            r->r[SEQ_ACC] = 1;
        } else if (FB - FA > lbl_802796A8.v) {
            r->r[SEQ_ACC] = -1;
        } else {
            r->r[SEQ_ACC] = 0;
        }
        break;
    case 0x08:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        FA = -FB;
        break;
    case 0x09:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        FA = seq_sqrt(FB);
        break;
    case 0x0A:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        FA = seq_sqrt(PPC_FDIVS(lbl_802796B4.v, FB));
        break;
    case 0x0B: /* seno (ángulo entero de 16 bits) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        FA = sin_tab(((s32)SEQ_W(b) + 2) >> 2);
        break;
    case 0x0C: /* coseno */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        FA = sin_tab((((s32)SEQ_W(b) + 2) >> 2) + 0x1000);
        break;
    case 0x0D: /* tangente */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        i = ((s32)SEQ_W(b) + 2) >> 2;
        FA = PPC_FDIVS(sin_tab(i), sin_tab(i + 0x1000));
        break;
    case 0x0E: /* a (ángulo entero) = atan2(b, pop) */
        hi = POPF();
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        SEQ_W(a) = MATH_atan2(FB, hi);
        r->r[ST_SP] += 4;
        break;
    case 0x0F: /* clamp(a, b, pop) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        lo = FB;
        if (!(FA < lo)) {
            hi = POPF();
            lo = FA > hi ? hi : FA;
        }
        FA = lo;
        r->r[ST_SP] += 4;
        break;
    case 0x10: /* a = rand(b, pop) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        hi = POPF();
        lo = FB;
        FA = PPC_FADDS(lo, PPC_FDIVS(PPC_FMULS(PPC_FSUBS(hi, lo), (f32)(s32)HSD_Rand()), lbl_802796BC.v));
        r->r[ST_SP] += 4;
        break;
    case 0x11: /* parte fraccionaria de a / b */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        FA = PPC_FDIVS(FA, FB);
        /* RKO (30/09/26 22:10) — T5.44b: __cvt_fp2unsigned (negativos → 0, NaN y >= 2^32 → -1) */
        FA = PPC_FSUBS(FA, (f32)(s32)PPC_FP2U(FA));
        break;
    case 0x12:
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        FA = (f32)fabs(FA);
        break;
    default:
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}

/* RKO (29/10/26 11:14) — T5.77 (P3): SEQ_CmdIL (grupo 0x07, 0x800A3888, jumptable_8020DEAC, 0x00-0x16) escrito desde el
 * asm: enteros de 64 bits en las dos palabras del operando ([0] = alta, [1] = baja). Las operaciones guardan primero la
 * palabra baja y dejan en r21 la palabra baja releída del operando (mov, test y and-not dejan «≠ 0»); todas leen los dos
 * operandos antes de escribir, así que con a = b dan lo mismo que el asm. / << >> van por __div2i, __shl2i y __shr2i del
 * runtime de MSL, transcritos aquí del asm (0x8018E3CC, 0x8018E6F4, 0x8018E73C): un divisor 0, el mínimo entre -1 o una
 * cuenta de desplazamiento basura dan lo que da la consola (la división de GCC atraparía). El 0x16 de la tabla salta al
 * epílogo: devuelve el mismo pc, como un subopcode inexistente. */
#include "guest/ppcint.h"
extern const u8 lbl_80201D8C[10];   /* "0x%x(%d) " */

static u32 il_clz(u32 x) { return x ? (u32)__builtin_clz(x) : 32; }
static u64 il_neg(u32 hi, u32 lo) { return (u64)0 - (((u64)hi << 32) | lo); }

/* __div2i: restas desplazadas con el acarreo de adde/subfc/subfe tal cual (r3:r4 = a, r5:r6 = b) */
static u64 il_div2i(u32 r3, u32 r4, u32 r5, u32 r6) {
    u32 sa = r3 & 0x80000000u, sb = r5 & 0x80000000u;
    u32 r0, r7, r8, r9, r10, ctr, ca;
    u64 t;

    if (sa) { t = il_neg(r3, r4); r3 = (u32)(t >> 32); r4 = (u32)t; }
    if (sb) { t = il_neg(r5, r6); r5 = (u32)(t >> 32); r6 = (u32)t; }
    r0 = r3 != 0 ? il_clz(r3) : il_clz(r4) + 32;
    r9 = r5 != 0 ? il_clz(r5) : il_clz(r6) + 32;
    if ((s32)r0 > (s32)r9) return 0;   /* lab9: |a| < |b| (sin ajustar el signo) */
    r10 = 64 - r0;
    r9 = 64 - (r9 + 1);
    r0 = r0 + r9;
    r9 = r10 - r9;
    ctr = r9;                          /* ≥ 1 (clz(a) ≤ clz(b)) */
    if ((s32)r9 < 32) {
        r8 = PPC_SRW(r4, r9) | PPC_SLW(r3, 32 - r9);
        r7 = PPC_SRW(r3, r9);
    } else {
        r8 = PPC_SRW(r3, r9 - 32);
        r7 = 0;
    }
    if ((s32)r0 < 32) {
        r3 = PPC_SLW(r3, r0) | PPC_SRW(r4, 32 - r0);
        r4 = PPC_SLW(r4, r0);
    } else {
        r3 = PPC_SLW(r4, r0 - 32);
        r4 = 0;
    }
    ca = 0;   /* addic r7, r7, 0 */
#define IL_ADDE(x) do { t = (u64)(x) + (x) + ca; (x) = (u32)t; ca = (u32)(t >> 32); } while (0)
    do {
        u32 d0, d9;

        IL_ADDE(r4);
        IL_ADDE(r3);
        IL_ADDE(r8);
        IL_ADDE(r7);
        d0 = r8 - r6;                               /* subfc */
        ca = r8 >= r6;
        t = (u64)(u32)~r5 + r7 + ca;                /* subfe. (cr0 con signo) */
        d9 = (u32)t;
        ca = (u32)(t >> 32);
        if ((s32)d9 >= 0) {
            r8 = d0;
            r7 = d9;
            ca = 1;                                 /* addic r0, r10 (-1), 1 */
        }
    } while (--ctr != 0);
    IL_ADDE(r4);
    IL_ADDE(r3);
#undef IL_ADDE
    if (sa ^ sb) return il_neg(r3, r4);
    return ((u64)r3 << 32) | r4;
}

/* __shl2i / __shr2i: la cuenta entera (palabra baja de b) con la semántica de slw/srw/sraw (6 bits) */
static u64 il_shl2i(u32 hi, u32 lo, u32 s) {
    u32 h = PPC_SLW(hi, s) | PPC_SRW(lo, 32 - s) | PPC_SLW(lo, s - 32);

    return ((u64)h << 32) | PPC_SLW(lo, s);
}
static u64 il_shr2i(u32 hi, u32 lo, u32 s) {
    u32 l = PPC_SRW(lo, s) | PPC_SLW(hi, 32 - s);

    if ((s32)(s - 32) > 0) l |= (u32)PPC_SRAW((s32)hi, s - 32);
    return ((u64)(u32)PPC_SRAW((s32)hi, s) << 32) | l;
}

#define IL_HI(p) SEQ_W(p)
#define IL_LO(p) SEQ_W((p) + 1)
#define IL_A (((u64)IL_HI(a) << 32) | IL_LO(a))
#define IL_B (((u64)IL_HI(b) << 32) | IL_LO(b))
/* guarda v en a (la palabra baja primero, como el asm) y deja en r21 la palabra baja releída */
#define IL_SET(v) do { u64 v_ = (v); IL_LO(a) = (u32)v_; IL_HI(a) = (u32)(v_ >> 32); r->r[SEQ_ACC] = IL_LO(a); } while (0)

seqw* SEQ_CmdIL(_SEQ_T* seq, SREG_T* r, seqw* pc) {
    seqw* a;
    seqw* b;
    char buf[0x100];
    u64 x, y;

    switch ((SEQ_W(pc) >> 16) & 0xFF) {
    case 0x00: /* 0x800A38D4: imprimir (alta en hexadecimal, baja en decimal) */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        msl_sprintf(buf, (const char*)lbl_80201D8C, IL_HI(a), IL_LO(a));
        SEQ_Print(seq, buf);
        break;
    case 0x01: /* 0x800A3920: a (float) = palabra baja de b (entero con signo) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        FA = (f32)(s32)IL_LO(b);
        break;
    case 0x02: /* 0x800A3964: a = b; r21 = a ≠ 0 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        y = IL_B;
        IL_LO(a) = (u32)y;
        IL_HI(a) = (u32)(y >> 32);
        r->r[SEQ_ACC] = (IL_HI(a) | IL_LO(a)) != 0;
        break;
    case 0x03: /* 0x800A39BC: r21 = (a & b) ≠ 0 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        r->r[SEQ_ACC] = (IL_A & IL_B) != 0;
        break;
    case 0x04: /* 0x800A3A10: a &= ~b; r21 = a ≠ 0 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        x = IL_A & ~IL_B;
        IL_LO(a) = (u32)x;
        IL_HI(a) = (u32)(x >> 32);
        r->r[SEQ_ACC] = (IL_HI(a) | IL_LO(a)) != 0;
        break;
    case 0x05: /* 0x800A3A80: a += 1 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        IL_SET(IL_A + 1);
        break;
    case 0x06: /* 0x800A3AC4: a -= 1 */
        pc = SEQ_RegCMD1(seq, r, &a, pc);
        IL_SET(IL_A - 1);
        break;
    case 0x07: /* 0x800A3B04 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        x = IL_A;
        y = IL_B;
        IL_SET(x + y);
        break;
    case 0x08: /* 0x800A3B50 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        x = IL_A;
        y = IL_B;
        IL_SET(x - y);
        break;
    case 0x09: /* 0x800A3B9C: producto (64 bits bajos) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        x = IL_A;
        y = IL_B;
        IL_SET(x * y);
        break;
    case 0x0A: /* 0x800A3BF8: __div2i */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        IL_SET(il_div2i(IL_HI(a), IL_LO(a), IL_HI(b), IL_LO(b)));
        break;
    case 0x0B: /* 0x800A3C44: __shl2i por la palabra baja de b */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        IL_SET(il_shl2i(IL_HI(a), IL_LO(a), IL_LO(b)));
        break;
    case 0x0C: /* 0x800A3C8C: __shr2i (aritmético) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        IL_SET(il_shr2i(IL_HI(a), IL_LO(a), IL_LO(b)));
        break;
    case 0x0D: /* 0x800A3CD4 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        x = IL_A;
        y = IL_B;
        IL_SET(x & y);
        break;
    case 0x0E: /* 0x800A3D20 */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        x = IL_A;
        y = IL_B;
        IL_SET(x | y);
        break;
    case 0x0F: /* 0x800A3D6C */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        x = IL_A;
        y = IL_B;
        IL_SET(x ^ y);
        break;
    case 0x10: /* 0x800A3DB8: a = ~b */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        IL_SET(~IL_B);
        break;
    case 0x11: /* 0x800A3DFC: r21 = palabra baja de a − palabra baja de b (no escribe a) */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        r->r[SEQ_ACC] = IL_LO(a) - IL_LO(b);
        break;
    case 0x12: /* 0x800A3E2C: a = −b */
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        IL_SET((u64)0 - IL_B);
        break;
    case 0x13: /* 0x800A3E70-0x800A3EB0: solo consumen los operandos */
    case 0x14:
    case 0x15:
        pc = SEQ_RegCMD2(seq, r, &a, &b, pc);
        break;
    default: /* 0x16 (la tabla salta al epílogo) y > 0x16 (0x800A3EB4): el asm devuelve el mismo pc */
        SEQ_CASE_UNIMPL(pc);
    }
    return pc;
}
#undef IL_HI
#undef IL_LO
#undef IL_A
#undef IL_B
#undef IL_SET
#endif
