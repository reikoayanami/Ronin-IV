/* RKO (03/10/26 14:38) — T5.51: game/code_80088130.c (0x80088130-0x8008832C, G4NJDA; trozo sin nombre en el hueco entre vec3.c y vec4.c, sin parches de SCON4; decomp propio desde el asm de GNT4): utilidades de vectores y matrices de los huesos dinámicos (fn_80088130, fn_800881E4, fn_80088248 y vecinas, 5 funciones). En el DOL, su asm original; en el port, C de lo que se alcanza. */
#include "guest/gmem.h"
#include "game/cxx.h"

EXTERN_C_BEGIN
EXTERN_C_END

#if defined(__MWERKS__)
void fn_80087FF4();
void fn_80088130();
void fn_800881A0();
void fn_800881E4();
void fn_80088248();
void fn_800882E0();

asm void fn_80088130() {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r5
    stw r30, 0x18(r1)
    mr r30, r4
    stw r29, 0x14(r1)
    mr r29, r3
    lfs f1, 0x0(r3)
    mr r3, r30
    bl fn_80087FF4
    stfs f1, 0x0(r31)
    mr r3, r30
    lfs f1, 0x4(r29)
    bl fn_80087FF4
    stfs f1, 0x4(r31)
    mr r3, r30
    lfs f1, 0x8(r29)
    bl fn_80087FF4
    stfs f1, 0x8(r31)
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}

asm void fn_800881A0() {
    nofralloc
    lfs f0, 0x4(r3)
    fcmpo cr0, f0, f1
    bge lbl_800881B0
    stfs f1, 0x4(r4)
lbl_800881B0:
    lfs f0, 0x8(r3)
    fcmpo cr0, f0, f1
    bge lbl_800881C0
    stfs f1, 0x8(r4)
lbl_800881C0:
    lfs f0, 0x4(r3)
    fcmpo cr0, f0, f2
    ble lbl_800881D0
    stfs f2, 0x4(r4)
lbl_800881D0:
    lfs f0, 0x8(r3)
    fcmpo cr0, f0, f2
    blelr
    stfs f2, 0x8(r4)
    blr
}

asm void fn_800881E4() {
    nofralloc
    lfs f0, 0x0(r3)
    fcmpo cr0, f0, f1
    bge lbl_800881F4
    stfs f1, 0x0(r4)
lbl_800881F4:
    lfs f0, 0x4(r3)
    fcmpo cr0, f0, f1
    bge lbl_80088204
    stfs f1, 0x4(r4)
lbl_80088204:
    lfs f0, 0x8(r3)
    fcmpo cr0, f0, f1
    bge lbl_80088214
    stfs f1, 0x8(r4)
lbl_80088214:
    lfs f0, 0x0(r3)
    fcmpo cr0, f0, f2
    ble lbl_80088224
    stfs f2, 0x0(r4)
lbl_80088224:
    lfs f0, 0x4(r3)
    fcmpo cr0, f0, f2
    ble lbl_80088234
    stfs f2, 0x4(r4)
lbl_80088234:
    lfs f0, 0x8(r3)
    fcmpo cr0, f0, f2
    blelr
    stfs f2, 0x8(r4)
    blr
}

asm void fn_80088248() {
    nofralloc
    clrlwi r0, r4, 24
    cmpwi r0, 0x78
    beq lbl_8008828C
    bge lbl_8008827C
    cmpwi r0, 0x59
    beq lbl_800882A8
    bge lbl_80088270
    cmpwi r0, 0x58
    bge lbl_8008828C
    blr
lbl_80088270:
    cmpwi r0, 0x5b
    bgelr
    b lbl_800882C4
lbl_8008827C:
    cmpwi r0, 0x7a
    beq lbl_800882C4
    bgelr
    b lbl_800882A8
lbl_8008828C:
    lfs f0, 0x0(r3)
    stfs f0, 0x0(r5)
    lfs f0, 0x10(r3)
    stfs f0, 0x4(r5)
    lfs f0, 0x20(r3)
    stfs f0, 0x8(r5)
    blr
lbl_800882A8:
    lfs f0, 0x4(r3)
    stfs f0, 0x0(r5)
    lfs f0, 0x14(r3)
    stfs f0, 0x4(r5)
    lfs f0, 0x24(r3)
    stfs f0, 0x8(r5)
    blr
lbl_800882C4:
    lfs f0, 0x8(r3)
    stfs f0, 0x0(r5)
    lfs f0, 0x18(r3)
    stfs f0, 0x4(r5)
    lfs f0, 0x28(r3)
    stfs f0, 0x8(r5)
    blr
}

asm void fn_800882E0() {
    nofralloc
    lfs f0, 0x0(r3)
    stfs f0, 0x0(r4)
    lfs f0, 0x10(r3)
    stfs f0, 0x10(r4)
    lfs f0, 0x20(r3)
    stfs f0, 0x20(r4)
    lfs f0, 0x4(r3)
    stfs f0, 0x4(r4)
    lfs f0, 0x14(r3)
    stfs f0, 0x14(r4)
    lfs f0, 0x24(r3)
    stfs f0, 0x24(r4)
    lfs f0, 0x8(r3)
    stfs f0, 0x8(r4)
    lfs f0, 0x18(r3)
    stfs f0, 0x18(r4)
    lfs f0, 0x28(r3)
    stfs f0, 0x28(r4)
    blr
}

#else
/* RKO (03/10/26 14:47) — T5.51: C del port de las 5 funciones, desde el asm. Vectores de 3 floats y matrices 3×4 en memoria
 * de consola; lecturas y escrituras en el orden del asm, porque los llamadores suelen pasar el mismo puntero de entrada y de
 * salida. fcmpo + bge/ble: el bloque se ejecuta solo con v < lo / v > hi (con NaN no se escribe nada). */
#define F(p, i) (((gf32*)(p))[i].v)
f32 fn_80087FF4(u32 n, f32 x);

/* dst = src con cada componente redondeada por fn_80087FF4(n, ·); src[1] y src[2] se leen tras escribir dst[0] y dst[1] */
void fn_80088130(f32* src, s32 n, f32* dst) {
    F(dst, 0) = fn_80087FF4((u32)n, F(src, 0));
    F(dst, 1) = fn_80087FF4((u32)n, F(src, 1));
    F(dst, 2) = fn_80087FF4((u32)n, F(src, 2));
}

/* acota y y z de v a [lo, hi] en out (primero las dos cotas inferiores, luego las superiores, releyendo v) */
void fn_800881A0(f32* v, f32* out, f32 lo, f32 hi) {
    if (F(v, 1) < lo) F(out, 1) = lo;
    if (F(v, 2) < lo) F(out, 2) = lo;
    if (F(v, 1) > hi) F(out, 1) = hi;
    if (F(v, 2) > hi) F(out, 2) = hi;
}

/* acota x, y y z de v a [lo, hi] en out (primero las tres cotas inferiores, luego las superiores, releyendo v) */
void fn_800881E4(f32* v, f32* out, f32 lo, f32 hi) {
    if (F(v, 0) < lo) F(out, 0) = lo;
    if (F(v, 1) < lo) F(out, 1) = lo;
    if (F(v, 2) < lo) F(out, 2) = lo;
    if (F(v, 0) > hi) F(out, 0) = hi;
    if (F(v, 1) > hi) F(out, 1) = hi;
    if (F(v, 2) > hi) F(out, 2) = hi;
}

/* columna del eje (byte bajo: 'X'/'x' = 0, 'Y'/'y' = 1, 'Z'/'z' = 2; otro, nada) de la matriz 3×4 → out[0..2] */
void fn_80088248(f32* mtx, s32 axis, f32* out) {
    int c;

    switch ((u8)axis) {
    case 'X':
    case 'x':
        c = 0;
        break;
    case 'Y':
    case 'y':
        c = 1;
        break;
    case 'Z':
    case 'z':
        c = 2;
        break;
    default:
        return;
    }
    F(out, 0) = F(mtx, c);
    F(out, 1) = F(mtx, 4 + c);
    F(out, 2) = F(mtx, 8 + c);
}

/* copia el bloque 3×3 (sin la traslación) de src a dst, columna a columna */
void fn_800882E0(f32* src, f32* dst) {
    int c;

    for (c = 0; c < 3; c++) {
        F(dst, c) = F(src, c);
        F(dst, 4 + c) = F(src, 4 + c);
        F(dst, 8 + c) = F(src, 8 + c);
    }
}
#undef F
#endif
