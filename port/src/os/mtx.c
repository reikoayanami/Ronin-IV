/* RKO (27/09/26 10:54) — T5.24: lo mínimo de dolphin/mtx para el port: las matrices viven en RAM de consola, así que se
 * escriben en big-endian. (El C de tp sigue solo para el DOL.) */
#include "game/sdk.h"
#include "guest/gmem.h"
#include "guest/ppcfp.h"
#include "guest/ppcfp_lote.h" /* RKO (26/11/26 16:39) — T9.4 (A): O2, los lotes exactos (port/src/os/ppcfp_lote.c) */

typedef struct DISC_STRUCT { f32 m[12]; } BEMtx;

void PSMTXIdentity(f32* m) {
    BEMtx* d = (BEMtx*)m;
    for (int i = 0; i < 12; i++) d->m[i] = (i % 5 == 0) ? 1.0f : 0.0f;
}

void PSMTXCopy(const f32* src, f32* dst) {
    if (src != dst) memcpy(dst, src, 0x30);
}

/* RKO (27/09/26 12:46) — T5.27: ab = a · b (3×4 afines, big-endian; ab puede ser a o b) */
/* RKO (30/09/26 22:55) — T5.45: como el asm de paired singles (ppcdiff daba ±0 y último bit distintos): por fila,
 * ps_muls0 + ps_madds1 + ps_madds0 (FMA, un redondeo) y la columna 2/3 acumula además 0·a[i][3] / 1·a[i][3] (el
 * par {0, 1} de lbl_80276A70). Todo el origen se lee antes de escribir. */
void PSMTXConcat(const f32* a, const f32* b, f32* ab) {
    const BEMtx* A = (const BEMtx*)a;
    const BEMtx* B = (const BEMtx*)b;
    f32 r[12];

    /* RKO (26/11/26 16:39) — T9.4 (A): O2: el lote exacto; si cae (o con SCON4_O2=lento), la vía de siempre */
    if (ppcfp_lote_on() && ppcfp_lote_concat(a, b, ab)) return;
    for (int i = 0; i < 3; i++) {
        f32 a0 = A->m[i * 4 + 0], a1 = A->m[i * 4 + 1], a2 = A->m[i * 4 + 2], a3 = A->m[i * 4 + 3];
        for (int j = 0; j < 4; j++) {
            f32 v = PPC_FMULS(B->m[0 * 4 + j], a0);
            v = PPC_FMADDS(B->m[1 * 4 + j], a1, v);
            v = PPC_FMADDS(B->m[2 * 4 + j], a2, v);
            if (j >= 2) v = PPC_FMADDS(j == 2 ? 0.0f : 1.0f, a3, v);
            r[i * 4 + j] = v;
        }
    }
    for (int i = 0; i < 12; i++) ((BEMtx*)ab)->m[i] = r[i];
}

/* RKO (27/09/26 12:57) — T5.28: escala, cuaternión → matriz y matriz · vector (big-endian) */
void PSMTXScale(f32* m, f32 x, f32 y, f32 z) {
    BEMtx* d = (BEMtx*)m;
    for (int i = 0; i < 12; i++) d->m[i] = 0.0f;
    d->m[0] = x;
    d->m[5] = y;
    d->m[10] = z;
}

typedef struct DISC_STRUCT { f32 x, y, z, w; } BEQuat;
typedef struct DISC_STRUCT { f32 x, y, z; } BEVec;

/* RKO (30/09/26 22:55) — T5.45: PSMTXQuat y PSMTXMultVec como el asm de paired singles (ppcdiff daba último bit
 * distinto con el C de tp): norma con ps_madd + ps_sum0, 2/n = 2·fres(n)·(2 - n·fres(n)) con ps_nmsub, términos con
 * ps_madd/ps_msub/ps_nmsub (un redondeo) y m03 = m13 = m23 = 1 - 1. */
void PSMTXQuat(f32* m, const void* q) {
    const BEQuat* Q = (const BEQuat*)q;
    BEMtx* d = (BEMtx*)m;
    f32 x = Q->x, y = Q->y, z = Q->z, w = Q->w;
    f32 one = 1.0f, zero = one - one, two = one + one;
    f32 xx = PPC_FMULS(x, x), yy = PPC_FMULS(y, y), zz = PPC_FMULS(z, z);
    f32 zx = PPC_FMADDS(z, z, xx), wy = PPC_FMADDS(w, w, yy);
    f32 n = zx + wy;
    f32 yw = PPC_FMULS(y, w), xw = PPC_FMULS(x, w), zw = PPC_FMULS(z, w);
    f32 est = PPC_FRES(n);
    f32 s2 = PPC_FMULS(PPC_FMULS(est, PPC_FNMSUBS(n, est, two)), two);
    f32 zy = zz + yy, xy = xx + yy;
    f32 xz_yw = PPC_FMADDS(x, z, yw), yz_xw = PPC_FMADDS(y, z, xw);

    d->m[3] = zero;
    d->m[11] = zero;
    d->m[10] = PPC_FNMSUBS(xy, s2, one);
    d->m[4] = PPC_FMULS(PPC_FMADDS(x, y, zw), s2);
    d->m[5] = PPC_FNMSUBS(zx, s2, one);
    d->m[0] = PPC_FNMSUBS(zy, s2, one);
    d->m[1] = PPC_FMULS(PPC_FMSUBS(x, y, zw), s2);
    d->m[2] = PPC_FMULS(xz_yw, s2);
    d->m[6] = PPC_FMULS(PPC_FNMSUBS(xw, two, yz_xw), s2);
    d->m[7] = zero;
    d->m[8] = PPC_FMULS(PPC_FNMSUBS(yw, two, xz_yw), s2);
    d->m[9] = PPC_FMULS(yz_xw, s2);
}

/* fila · (x, y, z, 1): ps_mul (x, y) + ps_madd (z, 1) y ps_sum0. Orden del asm: filas 0 y 1, dst.x, fila 2, dst.y, dst.z */
static f32 mtx_row_vec(const f32* row, f32 x, f32 y, f32 z) {
    const BEMtx* R = (const BEMtx*)row; /* solo m[0..3] */
    f32 p0 = PPC_FMADDS(R->m[2], z, PPC_FMULS(R->m[0], x));
    f32 p1 = PPC_FMADDS(R->m[3], 1.0f, PPC_FMULS(R->m[1], y));

    return p0 + p1;
}

void PSMTXMultVec(const f32* m, const void* src, void* dst) {
    const BEVec* v = (const BEVec*)src;
    f32 x = v->x, y = v->y, z = v->z;
    BEVec* o = (BEVec*)dst;
    f32 r0, r1, r2;

    /* RKO (26/11/26 16:39) — T9.4 (A): O2: el lote exacto; si cae (o con SCON4_O2=lento), la vía de siempre */
    if (ppcfp_lote_on() && ppcfp_lote_multvec(m, src, dst)) return;
    r0 = mtx_row_vec(m, x, y, z);
    r1 = mtx_row_vec(m + 4, x, y, z);

    o->x = r0;
    r2 = mtx_row_vec(m + 8, x, y, z);
    o->y = r1;
    o->z = r2;
}

/* RKO (27/09/26 14:11) — T5.32: PSVECMag / PSVECDistance como las de tp (vec.c): suma con ps_madd/ps_sum0 (un redondeo por
 * operación, FMA en la primera), frsqrte de Gekko y un paso de Newton en simple. */
#include "guest/ppcfp.h"

/* RKO (30/09/26 22:55) — T5.45: frsqrte deja un double (no redondeado a simple): los fmuls que lo usan redondean el
 * operando C a 25 bits (Force25), no a 24 → PPC_FMULS con el double, no (f32) antes (ppcdiff daba último bit distinto). */
static f32 ps_rsqrt_nr(f32 sq) {
    f64 r = PPC_FRSQRTE(sq);
    f32 n0 = PPC_FMULS(r, r);
    f32 n1 = PPC_FMULS(r, 0.5f);

    n0 = PPC_FNMSUBS(n0, sq, 3.0f);
    return PPC_FMULS(n0, n1);
}

static f32 sdk_sqrt_nr(f32 sq) {
    if (sq == 0.0f) return sq;
    return PPC_FMULS(sq, ps_rsqrt_nr(sq));
}

/* RKO (14/10/26 19:58) — T5.64 (diagnostico): PSVECMag y PSVECDistance con PPC_FMULS/PPC_FSUBS/PPC_FADDS en el orden de
 * operandos del asm (ps_mul, ps_sub a - b, ps_madd z·z + x² / dx·dx + dy², ps_sum0 con frA = la suma anterior). En C plano
 * GCC conmutaba la suma final y, con dos NaN, devolvía el del otro operando (Gekko da el de frA): con ppcdiff --strict-nan
 * y vectores con NaN de cargas distintas salían retornos distintos (0x7FC00002 frente a 0x7FC00003) */
f32 PSVECMag(const void* v) {
    const BEVec* a = (const BEVec*)v;
    f32 x2 = PPC_FMULS(a->x, a->x), y2 = PPC_FMULS(a->y, a->y);
    f32 sq = PPC_FMADDS(a->z, a->z, x2);

    sq = PPC_FADDS(sq, y2);
    return sdk_sqrt_nr(sq);
}

f32 PSVECDistance(const void* va, const void* vb) {
    const BEVec* a = (const BEVec*)va;
    const BEVec* b = (const BEVec*)vb;
    f32 dy = PPC_FSUBS(a->y, b->y), dz = PPC_FSUBS(a->z, b->z), dx = PPC_FSUBS(a->x, b->x);
    f32 dy2 = PPC_FMULS(dy, dy), dz2 = PPC_FMULS(dz, dz);
    f32 sq = PPC_FMADDS(dx, dx, dy2);

    sq = PPC_FADDS(sq, dz2);
    return sdk_sqrt_nr(sq);
}

/* RKO (27/09/26 15:36) — T5.38: lo que piden las cámaras de HSD (cobj.c): resta, normalizado y producto vectorial como los de tp
 * (vec.c, paired singles: FMA donde hay ps_madd/ps_msub, frsqrte y un paso de Newton en simple), C_MTXLookAt como el C de
 * tp, PSMTXMultVecSR (sin traslación) y PSMTXRotAxisRad. Pendiente de oráculo: sinf/cosf son las del host (la MSL de
 * GNT4 aún no está en el port) y __PSMTXRotAxisRadInternal se aproxima con la fórmula de C_MTXRotAxisRad.
 * (T5.45: resuelto; PSMTXMultVecSR y PSMTXRotAxisRad ya siguen el asm, validadas con ppcdiff.) */
#include <math.h>

void PSVECSubtract(const void* va, const void* vb, void* vd) {
    const BEVec* a = (const BEVec*)va;
    const BEVec* b = (const BEVec*)vb;
    BEVec* d = (BEVec*)vd;
    f32 x = a->x - b->x, y = a->y - b->y, z = a->z - b->z;

    d->x = x;
    d->y = y;
    d->z = z;
}

/* RKO (09/10/26 18:16) — T5.56: PSVECAdd del DOL (8016E2A4), paired singles como PSVECSubtract: ps_add de (x, y) y de z,
 * una suma en simple cada componente. Como el asm, escribe (x, y) antes de leer las z. */
void PSVECAdd(const void* va, const void* vb, void* vd) {
    const BEVec* a = (const BEVec*)va;
    const BEVec* b = (const BEVec*)vb;
    BEVec* d = (BEVec*)vd;
    f32 x = a->x + b->x, y = a->y + b->y, z;

    d->x = x;
    d->y = y;
    z = a->z + b->z;
    d->z = z;
}

void PSVECNormalize(const void* vs, void* vd) {
    const BEVec* s = (const BEVec*)vs;
    BEVec* d = (BEVec*)vd;
    f32 x = s->x, y = s->y, z = s->z;
    f32 sq = PPC_FMADDS(z, z, x * x) + y * y;
    f32 r = ps_rsqrt_nr(sq);

    d->x = x * r;
    d->y = y * r;
    d->z = z * r;
}

void PSVECCrossProduct(const void* va, const void* vb, void* vd) {
    const BEVec* a = (const BEVec*)va;
    const BEVec* b = (const BEVec*)vb;
    BEVec* d = (BEVec*)vd;
    f32 ax = a->x, ay = a->y, az = a->z, bx = b->x, by = b->y, bz = b->z;
    f32 x = PPC_FMSUBS(ay, bz, by * az);
    f32 y = -PPC_FMSUBS(ax, bz, bx * az);
    f32 z = -PPC_FMSUBS(ay, bx, by * ax);

    d->x = x;
    d->y = y;
    d->z = z;
}

void C_MTXLookAt(f32* m, const void* cam, const void* up, const void* target) {
    const BEVec* c = (const BEVec*)cam;
    const BEVec* t = (const BEVec*)target;
    BEMtx* d = (BEMtx*)m;
    BEVec look, right, vup;

    look.x = c->x - t->x;
    look.y = c->y - t->y;
    look.z = c->z - t->z;
    PSVECNormalize(&look, &look);
    PSVECCrossProduct(up, &look, &right);
    PSVECNormalize(&right, &right);
    PSVECCrossProduct(&look, &right, &vup);
    d->m[0] = right.x;
    d->m[1] = right.y;
    d->m[2] = right.z;
    d->m[3] = -((c->z * right.z) + ((c->x * right.x) + (c->y * right.y)));
    d->m[4] = vup.x;
    d->m[5] = vup.y;
    d->m[6] = vup.z;
    d->m[7] = -((c->z * vup.z) + ((c->x * vup.x) + (c->y * vup.y)));
    d->m[8] = look.x;
    d->m[9] = look.y;
    d->m[10] = look.z;
    d->m[11] = -((c->z * look.z) + ((c->x * look.x) + (c->y * look.y)));
}

void PSMTXMultVecSR(const f32* m, const void* src, void* dst) {
    const BEMtx* M = (const BEMtx*)m;
    const BEVec* v = (const BEVec*)src;
    f32 x = v->x, y = v->y, z = v->z;
    BEVec* o = (BEVec*)dst;

    /* RKO (26/11/26 16:39) — T9.4 (A): O2: el lote exacto; si cae (o con SCON4_O2=lento), la vía de siempre */
    if (ppcfp_lote_on() && ppcfp_lote_multvecsr(m, src, dst)) return;
    /* RKO (30/09/26 22:55) — T5.45: como el asm: ps_mul + ps_sum0 de (x, y) y ps_madd de z (FMA, un redondeo) */
    /* RKO (15/10/26 17:06) — T5.65: las sumas con PPC_FADDS (NaN de frA; «dibujos» lo encontró en fn_8015F3A4 con --strict-nan) */
    f32 s0 = PPC_FADDS(PPC_FMULS(M->m[0], x), PPC_FMULS(M->m[1], y));
    f32 s1 = PPC_FADDS(PPC_FMULS(M->m[4], x), PPC_FMULS(M->m[5], y));
    f32 s2 = PPC_FADDS(PPC_FMULS(M->m[8], x), PPC_FMULS(M->m[9], y));

    o->x = PPC_FMADDS(M->m[2], z, s0);
    o->y = PPC_FMADDS(M->m[6], z, s1);
    o->z = PPC_FMADDS(M->m[10], z, s2);
}

/* RKO (30/09/26 23:10) — T5.45: PSMTXRotAxisRad = sinf/cosf de MSL ((float)sin/cos en double) + el asm de paired
 * singles de __PSMTXRotAxisRadInternal (normaliza en línea con frsqrte + Newton; sumas con ps_sum0/1 y los dos
 * términos cruzados de m01/m10 con fnmsubs/fmadds). Sustituye a la aproximación con C_MTXRotAxisRad de T5.38. */
void __PSMTXRotAxisRadInternal(f32* m, const void* axis, f32 s, f32 c) {
    const BEVec* a = (const BEVec*)axis;
    BEMtx* d = (BEMtx*)m;
    f32 h = 0.5f, one = h + h, zero = h - h;
    f32 ax = a->x, ay = a->y, az = a->z;
    f32 sq = PPC_FMADDS(az, az, PPC_FMULS(ax, ax)) + PPC_FMULS(ay, ay);
    f64 r = PPC_FRSQRTE(sq);
    f32 rs = PPC_FMULS(PPC_FNMSUBS(PPC_FMULS(r, r), sq, 3.0f), PPC_FMULS(r, h));
    f32 t = one - c;
    f32 nx = PPC_FMULS(ax, rs), ny = PPC_FMULS(ay, rs), nz = PPC_FMULS(az, rs);
    f32 nxt = PPC_FMULS(nx, t), nyt = PPC_FMULS(ny, t), nzt = PPC_FMULS(nz, t);
    f32 nxs = PPC_FMULS(nx, s), nys = PPC_FMULS(ny, s);
    f32 nxt_ny = PPC_FMULS(nxt, ny), nyt_ny = PPC_FMULS(nyt, ny), nxt_nx = PPC_FMULS(nxt, nx);
    f32 nxt_nz = PPC_FMULS(nxt, nz), nyt_nz = PPC_FMULS(nyt, nz), nzt_nz = PPC_FMULS(nzt, nz);

    d->m[2] = nxt_nz + nys;
    d->m[3] = zero;
    d->m[0] = nxt_nx + c;
    d->m[1] = PPC_FNMSUBS(nz, s, nxt_ny);
    d->m[4] = PPC_FMADDS(nz, s, nxt_ny);
    d->m[5] = c + nyt_ny;
    d->m[6] = -nxs + nyt_nz;
    d->m[7] = zero;
    d->m[8] = nxt_nz + -nys;
    d->m[9] = nxs + nyt_nz;
    d->m[10] = nzt_nz + c;
    d->m[11] = zero;
}

/* RKO (22/10/26 11:20) — T5.73: la libm de MSL (port/src/os/msl_math.c), no la del host */
f32 msl_sinf(f32 x);
f32 msl_cosf(f32 x);
f32 msl_tanf(f32 x);
void PSMTXRotAxisRad(f32* m, const void* axis, f32 rad) {
    f32 s = msl_sinf(rad), c = msl_cosf(rad);

    __PSMTXRotAxisRadInternal(m, axis, s, c);
}

/* RKO (30/09/26 22:43) — T5.45: PSMTXInverse como el asm de paired singles del DOL (mtx.c del SDK): cofactores con
 * ps_mul + ps_msub (FMA, un redondeo), determinante con ps_madd, 1/det = fres + un paso de Newton (ps_nmsub) y
 * traslación con ps_madd/ps_nmadd. El asm compara det con m02 - m02 (0, o NaN si m02 es inf/NaN): mismo test aquí.
 * Lee todo el origen antes de escribir (inv puede ser src). Devuelve 0 (sin escribir) si det == 0. */
u32 PSMTXInverse(const f32* src, f32* inv) {
    const BEMtx* S = (const BEMtx*)src;
    BEMtx* D = (BEMtx*)inv;
    u32 lr;

    /* RKO (26/11/26 16:39) — T9.4 (A): O2: el lote exacto; si cae (o con SCON4_O2=lento), la vía de siempre */
    if (ppcfp_lote_on() && ppcfp_lote_inverse(src, inv, &lr)) return lr;
    f32 m00 = S->m[0], m01 = S->m[1], m02 = S->m[2], m03 = S->m[3];
    f32 m10 = S->m[4], m11 = S->m[5], m12 = S->m[6], m13 = S->m[7];
    f32 m20 = S->m[8], m21 = S->m[9], m22 = S->m[10], m23 = S->m[11];
    /* adjunta (fila 0 = f13/f12/f11 ps0, fila 1 = ps1, fila 2 = f10/f9/f8 ps0) */
    f32 c00 = PPC_FMSUBS(m11, m22, PPC_FMULS(m21, m12));
    f32 c10 = PPC_FMSUBS(m12, m20, PPC_FMULS(m22, m10));
    f32 c01 = PPC_FMSUBS(m21, m02, PPC_FMULS(m01, m22));
    f32 c11 = PPC_FMSUBS(m22, m00, PPC_FMULS(m02, m20));
    f32 c02 = PPC_FMSUBS(m01, m12, PPC_FMULS(m11, m02));
    f32 c12 = PPC_FMSUBS(m02, m10, PPC_FMULS(m12, m00));
    f32 c20 = PPC_FMSUBS(m10, m21, PPC_FMULS(m11, m20));
    f32 c21 = PPC_FMSUBS(m01, m20, PPC_FMULS(m00, m21));
    f32 c22 = PPC_FMSUBS(m00, m11, PPC_FMULS(m01, m10));
    f32 det = PPC_FMADDS(m20, c02, PPC_FMADDS(m10, c01, PPC_FMULS(m00, c00)));
    f32 zero = m02 - m02;
    f32 est, rdet;

    if (det == zero) return 0;
    est = PPC_FRES(det);
    rdet = PPC_FNMSUBS(det, PPC_FMULS(est, est), est + est);
    c00 = PPC_FMULS(c00, rdet);
    c01 = PPC_FMULS(c01, rdet);
    c02 = PPC_FMULS(c02, rdet);
    c10 = PPC_FMULS(c10, rdet);
    c11 = PPC_FMULS(c11, rdet);
    c12 = PPC_FMULS(c12, rdet);
    c20 = PPC_FMULS(c20, rdet);
    c21 = PPC_FMULS(c21, rdet);
    c22 = PPC_FMULS(c22, rdet);
    D->m[0] = c00;
    D->m[1] = c01;
    D->m[2] = c02;
    D->m[3] = PPC_FNMADDS(c02, m23, PPC_FMADDS(c01, m13, PPC_FMULS(c00, m03)));
    D->m[4] = c10;
    D->m[5] = c11;
    D->m[6] = c12;
    D->m[7] = PPC_FNMADDS(c12, m23, PPC_FMADDS(c11, m13, PPC_FMULS(c10, m03)));
    D->m[8] = c20;
    D->m[9] = c21;
    D->m[10] = c22;
    D->m[11] = PPC_FNMADDS(c22, m23, PPC_FMADDS(c21, m13, PPC_FMULS(c20, m03)));
    return 1;
}

/* RKO (02/10/26 19:48) — T5.49: PSMTXInvXpose (inversa traspuesta de la parte 3×3, para las matrices de normales) como su asm de
 * paired singles: cofactores con ps_mul + ps_msub (FMA, un redondeo), det = m00·c00 + m10·c01 + m20·c02 con ps_madd,
 * 1/det = fres + un paso de Newton (ps_nmsub). La columna de traslación sale como m01 − m01 (0, o NaN si m01 no es
 * finito) y el test de det se hace contra ese mismo valor. Lee todo antes de escribir (dst puede ser src). */
u32 PSMTXInvXpose(const f32* src, f32* dst) {
    const BEMtx* S = (const BEMtx*)src;
    BEMtx* D = (BEMtx*)dst;
    u32 lr;

    /* RKO (26/11/26 16:39) — T9.4 (A): O2: el lote exacto; si cae (o con SCON4_O2=lento), la vía de siempre */
    if (ppcfp_lote_on() && ppcfp_lote_invxpose(src, dst, &lr)) return lr;
    f32 m00 = S->m[0], m01 = S->m[1], m02 = S->m[2];
    f32 m10 = S->m[4], m11 = S->m[5], m12 = S->m[6];
    f32 m20 = S->m[8], m21 = S->m[9], m22 = S->m[10];
    f32 c00 = PPC_FMSUBS(m11, m22, PPC_FMULS(m21, m12));
    f32 c10 = PPC_FMSUBS(m12, m20, PPC_FMULS(m22, m10));
    f32 c01 = PPC_FMSUBS(m21, m02, PPC_FMULS(m01, m22));
    f32 c11 = PPC_FMSUBS(m22, m00, PPC_FMULS(m02, m20));
    f32 c02 = PPC_FMSUBS(m01, m12, PPC_FMULS(m11, m02));
    f32 c12 = PPC_FMSUBS(m02, m10, PPC_FMULS(m12, m00));
    f32 c20 = PPC_FMSUBS(m10, m21, PPC_FMULS(m11, m20));
    f32 c21 = PPC_FMSUBS(m01, m20, PPC_FMULS(m00, m21));
    f32 c22 = PPC_FMSUBS(m00, m11, PPC_FMULS(m01, m10));
    f32 det = PPC_FMADDS(m20, c02, PPC_FMADDS(m10, c01, PPC_FMULS(m00, c00)));
    f32 zero = m01 - m01;
    f32 est, rdet;

    if (det == zero) return 0;
    est = PPC_FRES(det);
    rdet = PPC_FNMSUBS(det, PPC_FMULS(est, est), est + est);
    D->m[3] = zero;
    D->m[7] = zero;
    D->m[11] = zero;
    D->m[0] = PPC_FMULS(c00, rdet);
    D->m[1] = PPC_FMULS(c10, rdet);
    D->m[4] = PPC_FMULS(c01, rdet);
    D->m[5] = PPC_FMULS(c11, rdet);
    D->m[8] = PPC_FMULS(c02, rdet);
    D->m[9] = PPC_FMULS(c12, rdet);
    D->m[2] = PPC_FMULS(c20, rdet);
    D->m[6] = PPC_FMULS(c21, rdet);
    D->m[10] = PPC_FMULS(c22, rdet);
    return 1;
}

/* RKO (02/10/26 14:26) — T5.47: PSQUATDotProduct del DOL (8016E3A8). Pese al nombre del mapa, su asm es el PSVECDotProduct de tp:
 * solo lee x, y, z. Paired singles: ps_mul (y·y', z·z'), ps_madd (x·x' + y·y', FMA en simple) y ps_sum0 (+ z·z'). Lo
 * llaman HSD_CObjGetRoll y robj2.c (antes caían en el stub UNIMPL, que no devuelve float). */
f32 PSQUATDotProduct(const void* va, const void* vb) {
    const BEVec* a = (const BEVec*)va;
    const BEVec* b = (const BEVec*)vb;
    f32 y2 = PPC_FMULS(a->y, b->y), z2 = PPC_FMULS(a->z, b->z);
    f32 s = PPC_FMADDS(a->x, b->x, y2);

    return s + z2;
}

/* RKO (02/10/26 17:59) — T5.48: PSMTXTrans del DOL (8016DB84): matriz de traslación. C real (escribe en RAM de consola),
 * en el orden de los stfs/psq_st del asm (0 y 1 de .sdata2; psq_st escribe el par m01/m02 y m20/m21). */
void PSMTXTrans(f32* m, f32 x, f32 y, f32 z) {
    BEMtx* d = (BEMtx*)m;

    d->m[3] = x;
    d->m[7] = y;
    d->m[1] = 0.0f;
    d->m[2] = 0.0f;
    d->m[8] = 0.0f;
    d->m[9] = 0.0f;
    d->m[4] = 0.0f;
    d->m[5] = 1.0f;
    d->m[6] = 0.0f;
    d->m[10] = 1.0f;
    d->m[11] = z;
    d->m[0] = 1.0f;
}

/* RKO (03/10/26 14:56) — T5.51: PSQUATScale del DOL (8016E2EC). Pese al nombre del mapa, su asm es el PSVECScale de tp:
 * escala x, y, z (no toca un cuarto float). Paired singles: psq_l de (x, y) y de z, ps_muls0 por s (fmuls) y psq_st;
 * lee los tres antes de escribir (dst puede ser src). */
void PSQUATScale(const void* src, void* dst, f32 s) {
    const BEVec* a = (const BEVec*)src;
    BEVec* d = (BEVec*)dst;
    f32 x = a->x, y = a->y, z = a->z;

    d->x = PPC_FMULS(x, s);
    d->y = PPC_FMULS(y, s);
    d->z = PPC_FMULS(z, s);
}

/* RKO (03/10/26 17:23) — T5.51: PSMTXRotTrig (propuesto por el agente chrA desde el asm de dolphin/mtx): giro con (sen, cos) dados en
 * el eje x, y o z (sin distinguir mayúsculas: axis | 0x20, como el ori del asm); con otro eje no escribe nada. Los dos
 * valores pasan por frsp y -sen es ps_neg (cambia también el signo de un NaN). Lo usan la cámara (fn_8001F280,
 * fn_80021D48) y eft_proj.c. */
void PSMTXRotTrig(f32* m, char axis, f32 sinA, f32 cosA) {
    BEMtx* d = (BEMtx*)m;
    f32 s = PPC_FRSP(sinA), c = PPC_FRSP(cosA), ns = -s;
    f32 one = 1.0f, zero = 0.0f;
    int i;
    f32 r[12];

    switch ((u32)(u8)axis | 0x20) {
    case 'x':
        r[0] = one;  r[1] = zero; r[2] = zero;  r[3] = zero;
        r[4] = zero; r[5] = c;    r[6] = ns;    r[7] = zero;
        r[8] = zero; r[9] = s;    r[10] = c;    r[11] = zero;
        break;
    case 'y':
        r[0] = c;    r[1] = zero; r[2] = s;     r[3] = zero;
        r[4] = zero; r[5] = one;  r[6] = zero;  r[7] = zero;
        r[8] = ns;   r[9] = zero; r[10] = c;    r[11] = zero;
        break;
    case 'z':
        r[0] = c;    r[1] = ns;   r[2] = zero;  r[3] = zero;
        r[4] = s;    r[5] = c;    r[6] = zero;  r[7] = zero;
        r[8] = zero; r[9] = zero; r[10] = one;  r[11] = zero;
        break;
    default:
        return;
    }
    for (i = 0; i < 12; i++) d->m[i] = r[i];
}

/* RKO (08/10/26 13:34) — T5.54: PSMTXRotRad (mtx.c del SDK, 8016D944): sinf y cosf de MSL ((float)sin/cos en double,
 * con el frsp de sinf/cosf) y PSMTXRotTrig con los dos valores; el eje pasa tal cual (lo filtra RotTrig). */
void PSMTXRotRad(f32* m, char axis, f32 rad) {
    f32 s = msl_sinf(rad);
    f32 c = msl_cosf(rad);

    PSMTXRotTrig(m, axis, s, c);
}

/* RKO (04/10/26 09:00) — T5.53: C_MTXOrtho (mtx44.c del SDK, 8016E20C) y C_MTXLightFrustum (mtx.c, 8016DE10), desde el
 * asm: todo en simple (fsubs/fadds/fdivs/fmuls de Gekko, un redondeo por operación) con los recíprocos 1/(r-l), 1/(t-b)
 * y 1/(f-n) primero y los productos en el orden del asm; la matriz se escribe entera (4×4 / 3×4, big-endian) en orden.
 * Validado con ppcdiff (--tu port/src/os/mtx.c); C_MTXLightFrustum, con 9 floats, con una copia privada del arnés que
 * pasa los floats de más en la pila (tools/ppcdiff/pendiente/t552_particle_args_harness.diff). */
void C_MTXOrtho(f32* m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f) {
    gf32* d = (gf32*)m;
    f32 irl = 1.0f / (r - l);
    f32 itb = 1.0f / (t - b);
    f32 ifn;

    d[0].v = 2.0f * irl;
    d[1].v = 0.0f;
    ifn = 1.0f / (f - n);
    d[2].v = 0.0f;
    d[3].v = irl * -(r + l);
    d[4].v = 0.0f;
    d[5].v = 2.0f * itb;
    d[6].v = 0.0f;
    d[7].v = itb * -(t + b);
    d[8].v = 0.0f;
    d[9].v = 0.0f;
    d[10].v = -1.0f * ifn;
    d[11].v = -f * ifn;
    d[12].v = 0.0f;
    d[13].v = 0.0f;
    d[14].v = 0.0f;
    d[15].v = 1.0f;
}

/* RKO (08/10/26 13:50) — T5.54: C_MTXFrustum (mtx44.c, 8016E0A0) y C_MTXPerspective (8016E13C), desde el asm, para la
 * proyección de las cámaras 3D (fn_8007FBA0). Todo en simple (fsubs/fadds/fdivs/fmuls, un redondeo por operación) con
 * los recíprocos primero y los operandos en el orden del asm; la 4×4 se escribe entera y en orden (big-endian). La
 * tangente es la tanf de MSL: (float)tan en double de 0,5·fovY·(π/180) (dos fmuls en simple). */
void C_MTXFrustum(f32* m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 f) {
    gf32* d = (gf32*)m;
    f32 irl = 1.0f / (r - l);
    f32 n2 = 2.0f * n;
    f32 itb = 1.0f / (t - b);
    f32 rl = r + l, tb = t + b, fn = f * n;
    f32 ifn = 1.0f / (f - n);

    d[0].v = n2 * irl;
    d[1].v = 0.0f;
    d[2].v = irl * rl;
    d[3].v = 0.0f;
    d[4].v = 0.0f;
    d[5].v = n2 * itb;
    d[6].v = itb * tb;
    d[7].v = 0.0f;
    d[8].v = 0.0f;
    d[9].v = 0.0f;
    d[10].v = -n * ifn;
    d[11].v = ifn * -fn;
    d[12].v = 0.0f;
    d[13].v = 0.0f;
    d[14].v = -1.0f;
    d[15].v = 0.0f;
}

void C_MTXPerspective(f32* m, f32 fovY, f32 aspect, f32 n, f32 f) {
    gf32* d = (gf32*)m;
    f32 a = 0.017453292f * (0.5f * fovY);
    f32 cot = 1.0f / msl_tanf(a);
    f32 fn = f * n;
    f32 ifn;

    d[0].v = cot / aspect;
    ifn = 1.0f / (f - n);
    d[1].v = 0.0f;
    d[2].v = 0.0f;
    d[3].v = 0.0f;
    d[4].v = 0.0f;
    d[5].v = cot;
    d[6].v = 0.0f;
    d[7].v = 0.0f;
    d[8].v = 0.0f;
    d[9].v = 0.0f;
    d[10].v = -n * ifn;
    d[11].v = ifn * -fn;
    d[12].v = 0.0f;
    d[13].v = 0.0f;
    d[14].v = -1.0f;
    d[15].v = 0.0f;
}

/* RKO (09/10/26 21:01) — T5.57 (rev-mixto): mtx_fadds sube aquí desde C_MTXLightOrtho para que lo use también
 * C_MTXLightFrustum. */
static inline f32 mtx_fadds(f32 a, f32 b) { return isnan(a) ? a + a : a + b; } /* fadds: con dos NaN, el de a */

/* matriz de proyección de textura de un foco (frustum): 2n·S/(r-l), S·(r+l)/(r-l) - transS, 2n·T/(t-b),
 * T·(t+b)/(t-b) - transT y -1 en la fila de z. transT es el 9.º float (en la pila del llamador en el DOL).
 * RKO (09/10/26 21:01) — T5.57 (rev-mixto): productos con PPC_FMULS y sumas con mtx_fadds en el orden de operandos del
 * asm (frA primero; las restas y divisiones ya lo conservan), como en C_MTXLightOrtho. Con dos NaN, Gekko devuelve el
 * de frA y GCC conmutaba mulss/addss: con --strict-nan y NaN distintos en r, l, scaleS…, d[0] = scaleS·sx salía con el
 * NaN de r en vez del de scaleS. */
void C_MTXLightFrustum(f32* m, f32 t, f32 b, f32 l, f32 r, f32 n, f32 scaleS, f32 scaleT, f32 transS, f32 transT) {
    gf32* d = (gf32*)m;
    f32 irl = 1.0f / (r - l);
    f32 n2 = 2.0f * n;
    f32 itb = 1.0f / (t - b);
    f32 sx = PPC_FMULS(n2, irl);
    f32 cx = PPC_FMULS(irl, mtx_fadds(r, l));
    f32 cy;

    cy = PPC_FMULS(itb, mtx_fadds(t, b));
    d[0].v = PPC_FMULS(scaleS, sx);
    d[1].v = 0.0f;
    d[2].v = PPC_FMULS(scaleS, cx) - transS;
    d[3].v = 0.0f;
    d[4].v = 0.0f;
    d[5].v = PPC_FMULS(scaleT, PPC_FMULS(n2, itb));
    d[6].v = PPC_FMULS(scaleT, cy) - transT;
    d[7].v = 0.0f;
    d[8].v = 0.0f;
    d[9].v = 0.0f;
    d[10].v = -1.0f;
    d[11].v = 0.0f;
}

/* RKO (09/10/26 20:18) — T5.57: C_MTXLightOrtho (mtx.c del SDK, 8016DF70), desde el asm; gemela de C_MTXLightFrustum.
 * Matriz de proyección de textura de una luz paralela (ortográfica): 2·S/(r-l), S·-(r+l)/(r-l) + transS, 2·T/(t-b),
 * T·-(t+b)/(t-b) + transT y 1 en la traslación de z (fila de z a 0). Todo en simple, recíprocos primero, fneg de las
 * sumas antes del producto y la 3×4 escrita en orden. RKO (09/10/26 20:32): productos con PPC_FMULS y sumas con
 * mtx_fadds, en el orden de operandos del asm (frA primero): con dos NaN, Gekko devuelve el de frA y GCC puede
 * intercambiar los operandos de mulss/addss (ppcdiff --strict-nan con argumentos NaN distintos: 3 de 3 DISTINTOS).
 * RKO (09/10/26 21:01) — T5.57 (rev-mixto): mtx_fadds está ahora encima de C_MTXLightFrustum, que también lo usa. */

void C_MTXLightOrtho(f32* m, f32 t, f32 b, f32 l, f32 r, f32 scaleS, f32 scaleT, f32 transS, f32 transT) {
    gf32* d = (gf32*)m;
    f32 irl = 1.0f / (r - l);
    f32 itb = 1.0f / (t - b);
    f32 nrl = -mtx_fadds(r, l);
    f32 ntb = -mtx_fadds(t, b);

    d[0].v = PPC_FMULS(2.0f * irl, scaleS);
    d[1].v = 0.0f;
    d[2].v = 0.0f;
    d[3].v = mtx_fadds(transS, PPC_FMULS(scaleS, PPC_FMULS(irl, nrl)));
    d[4].v = 0.0f;
    d[5].v = PPC_FMULS(2.0f * itb, scaleT);
    d[6].v = 0.0f;
    d[7].v = mtx_fadds(transT, PPC_FMULS(scaleT, PPC_FMULS(itb, ntb)));
    d[8].v = 0.0f;
    d[9].v = 0.0f;
    d[10].v = 0.0f;
    d[11].v = 1.0f;
}

/* PSVECSquareMag (vec.c, 8016E34C): |v|² como el asm de paired singles: ps_mul (x², y²), ps_madd z·z + x² (FMA, un
 * redondeo) y ps_sum0 (+ y²). La usan HSD_MtxGetScale y seq_cmdcmn5.c (devuelve float: con el stub UNIMPL el llamador
 * leía basura de xmm0). Validada con ppcdiff y vectores de mantisa completa (--poke), que distinguen la FMA. */
f32 PSVECSquareMag(const void* v) {
    const BEVec* a = (const BEVec*)v;
    f32 x2 = a->x * a->x, y2 = a->y * a->y;
    f32 sq = PPC_FMADDS(a->z, a->z, x2);

    return sq + y2;
}


/* RKO (12/10/26 17:35) — T5.62: PSMTXTranspose del DOL (8016D734), desde el asm de dolphin/mtx: xpose = traspuesta de la
 * parte 3×3 de src, con la traslación (columna 3) a lbl_8027B6D4 (0.0). Paired singles sin aritmética (psq_l/psq_st,
 * ps_merge): copias de palabras, en el orden de lecturas y escrituras del asm (src puede ser xpose). Lo usan 0x0B/20 y
 * 0x0B/27 (fn_800EF210) y 0x10/00 (fn_800EA538) de la VM de efectos, y la cámara (fn_80024794…). */
extern const gf32 lbl_8027B6D4; /* 0.0 */
void PSMTXTranspose(const f32* src, f32* xpose) {
    const gu32* s = (const gu32*)src;
    gu32* d = (gu32*)xpose;
    u32 z = ((const gu32*)&lbl_8027B6D4)->v;
    u32 s0 = s[0].v, s1 = s[1].v, s2, s4, s5, s6, s8, s9, s10;

    d[11].v = z;
    s4 = s[4].v;
    s5 = s[5].v;
    s2 = s[2].v;
    s6 = s[6].v;
    d[0].v = s0;
    d[1].v = s4;
    s8 = s[8].v;
    s9 = s[9].v;
    d[4].v = s1;
    d[5].v = s5;
    d[8].v = s2;
    d[9].v = s6;
    d[2].v = s8;
    d[3].v = z;
    s10 = s[10].v;
    d[6].v = s9;
    d[7].v = z;
    d[10].v = s10;
}

