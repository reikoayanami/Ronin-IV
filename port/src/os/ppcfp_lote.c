/* RKO (26/11/26 16:39) — T9.4 (A): O2 (ADR 008), lotes exactos de las matrices de estado (ver include/guest/ppcfp_lote.h). */
/* Cada lote es la función de port/src/os/mtx.c (o gx_transform.c) copiada operación por operación, con las macros de
 * ppcfp.h cambiadas por las l_* de abajo: para operandos f32 (todos lo son aquí) hacen la MISMA cuenta en doble que la
 * vía lenta (ppcfp_madd_fff / PPC_FMULS / PPC_FADDS…: producto exacto, un redondeo en doble, y luego a simple) sin sus
 * comprobaciones de NaN, NI y empate; esas se sustituyen por pruebas enteras que, si saltan, mandan a la vía lenta:
 *   - l_ent: entrada subnormal, inf o NaN. Sin ellas, todo doble intermedio que no sea 0 está en [2^-298, 2^257) (productos y
 *     sumas de floats normales): nunca subnormal ni infinito en doble, así que el FZ/DAZ del host no lo toca.
 *   - l_s (cada paso a simple): 0 < |r| < 2^-126 = «diminuto» antes de redondear. Es lo único en que ppcfp_single depende
 *     del NI; fuera de ahí, (f32)r del host = PPC_FRSP(r) (redondeo al más cercano de IEEE, sin NaN). Con NI = 1, ±0 como
 *     ppcfp_single (T9.4, R); con NI = 0, vía lenta.
 *   - el empate de FMADDS/FMSUBS: (palabra baja & 0x1FFFFFFF) == 0x10000000, la misma prueba que ppcfp_madd_fff; si
 *     salta, la misma corrección con 2Sum que ppcfp_madd_fff (l_madd); si no, la vía lenta tampoco toca r.
 *   - l_sal: NaN en una salida (el NaN de Gekko lo elige ppcfp.h; aquí saldría el del host). Un NaN intermedio llega
 *     siempre a alguna salida (la aritmética lo propaga y las comparaciones con NaN dan lo mismo con cualquier carga).
 *     Los infinitos que salen por desbordamiento se tratan igual en las dos vías (IEEE) y se dejan pasar.
 * Las operaciones de C plano de la función original (m02 - m02, est + est, p0 + p1) se copian tal cual: son la misma
 * instrucción del host en las dos vías. PPC_FRES es la misma función (entera). Las escrituras, todas al final y solo si
 * no saltó nada; si un destino solapa una entrada que la vía lenta lee DESPUÉS de una escritura, vía lenta. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "guest/gmem.h"
#include "guest/ppcfp.h"
#include "guest/ppcfp_lote.h"
#include "guest/ppcfp_lote_ops.h"

int ppcfp_lote_modo = -1;
u32 ppcfp_lote_cuenta[PPCFP_LOTE_N][2];
const char* const ppcfp_lote_nombre[PPCFP_LOTE_N] = {"PSMTXConcat", "PSMTXInverse", "PSMTXInvXpose", "PSMTXMultVec",
                                                     "PSMTXMultVecSR", "GXProject"};

static void ppcfp_lote_informe(void) {
    int i;

    for (i = 0; i < PPCFP_LOTE_N; i++)
        fprintf(stderr, "O2 %-15s lotes %10lu caídas %10lu\n", ppcfp_lote_nombre[i], (unsigned long)ppcfp_lote_cuenta[i][0],
                (unsigned long)ppcfp_lote_cuenta[i][1]);
}

/* SCON4_O2=lento → la vía de siempre; cualquier otra cosa (o nada) → rápido. SCON4_O2_CUENTAS=1: los contadores a
 * stderr al salir.
 * RKO (27/11/26 07:28) — T9.5 (A): arreglo: solo «rapido» o vacío/sin definir encienden O2; «lento» y cualquier otro valor («0», «off»…,
 * que antes lo encendían: R en T9.4) dan la vía de siempre, con un aviso si no es «lento». */
int ppcfp_lote_iniciar(void) {
    const char* v = getenv("SCON4_O2");
    const char* c = getenv("SCON4_O2_CUENTAS");

    ppcfp_lote_modo = (v == NULL || v[0] == 0 || strcmp(v, "rapido") == 0) ? 1 : 0;
    if (!ppcfp_lote_modo && strcmp(v, "lento") != 0) fprintf(stderr, "SCON4_O2=«%s» no es «rapido» ni «lento»: lento\n", v);
    if (c != NULL && c[0] == '1') atexit(ppcfp_lote_informe);
    return ppcfp_lote_modo;
}

void ppcfp_lote_fijar(int on) { ppcfp_lote_modo = on != 0; }

void ppcfp_lote_cuentas_cero(void) { memset(ppcfp_lote_cuenta, 0, sizeof(ppcfp_lote_cuenta)); }

/* RKO (27/11/26 10:37) — T9.6 (A): las l_* (y el comentario de l_s) se mudan, con el mismo texto, a include/guest/ppcfp_lote_ops.h para
 * que O7 (HandleReverb, port/src/musyx/reverb.c) use las mismas (l_s_diminuto incluida, static en cada unidad: R). */

/* ---- PSMTXConcat: ab = a · b (mtx.c) ---- */
int ppcfp_lote_concat(const f32* a, const f32* b, f32* ab) {
    const gu32* A = (const gu32*)a;
    const gu32* B = (const gu32*)b;
    gu32* D = (gu32*)ab;
    u32 wa[12], wb[12], mal = 0;
    f32 fb[12], r[12];
    int i, j;

    ppcfp_lote_cuenta[PPCFP_LOTE_CONCAT][0]++;
    for (i = 0; i < 12; i++) {
        wa[i] = A[i].v;
        wb[i] = B[i].v;
        mal |= l_ent(wa[i]) | l_ent(wb[i]);
    }
    if (mal) goto lenta;
    for (i = 0; i < 12; i++) fb[i] = l_f(wb[i]);
    for (i = 0; i < 3; i++) {
        f32 a0 = l_f(wa[i * 4 + 0]), a1 = l_f(wa[i * 4 + 1]), a2 = l_f(wa[i * 4 + 2]), a3 = l_f(wa[i * 4 + 3]);
        for (j = 0; j < 4; j++) {
            f32 v = l_fmuls(fb[0 * 4 + j], a0, &mal);
            v = l_fmadds(fb[1 * 4 + j], a1, v, &mal);
            v = l_fmadds(fb[2 * 4 + j], a2, v, &mal);
            if (j >= 2) v = l_fmadds(j == 2 ? 0.0f : 1.0f, a3, v, &mal);
            r[i * 4 + j] = v;
        }
    }
    for (i = 0; i < 12; i++) mal |= l_sal(l_w(r[i]));
    if (mal) goto lenta;
    for (i = 0; i < 12; i++) D[i].v = l_w(r[i]);
    return 1;
lenta:
    ppcfp_lote_cuenta[PPCFP_LOTE_CONCAT][1]++;
    return 0;
}

/* ---- PSMTXInverse y PSMTXInvXpose (mtx.c): cofactores, determinante, 1/det = fres + Newton ---- */
int ppcfp_lote_inverse(const f32* src, f32* inv, u32* ret) {
    const gu32* S = (const gu32*)src;
    gu32* D = (gu32*)inv;
    u32 w[12], o[12], mal = 0;
    int i;

    ppcfp_lote_cuenta[PPCFP_LOTE_INVERSE][0]++;
    for (i = 0; i < 12; i++) {
        w[i] = S[i].v;
        mal |= l_ent(w[i]);
    }
    if (mal) goto lenta;
    {
        f32 m00 = l_f(w[0]), m01 = l_f(w[1]), m02 = l_f(w[2]), m03 = l_f(w[3]);
        f32 m10 = l_f(w[4]), m11 = l_f(w[5]), m12 = l_f(w[6]), m13 = l_f(w[7]);
        f32 m20 = l_f(w[8]), m21 = l_f(w[9]), m22 = l_f(w[10]), m23 = l_f(w[11]);
        f32 c00 = l_fmsubs(m11, m22, l_fmuls(m21, m12, &mal), &mal);
        f32 c10 = l_fmsubs(m12, m20, l_fmuls(m22, m10, &mal), &mal);
        f32 c01 = l_fmsubs(m21, m02, l_fmuls(m01, m22, &mal), &mal);
        f32 c11 = l_fmsubs(m22, m00, l_fmuls(m02, m20, &mal), &mal);
        f32 c02 = l_fmsubs(m01, m12, l_fmuls(m11, m02, &mal), &mal);
        f32 c12 = l_fmsubs(m02, m10, l_fmuls(m12, m00, &mal), &mal);
        f32 c20 = l_fmsubs(m10, m21, l_fmuls(m11, m20, &mal), &mal);
        f32 c21 = l_fmsubs(m01, m20, l_fmuls(m00, m21, &mal), &mal);
        f32 c22 = l_fmsubs(m00, m11, l_fmuls(m01, m10, &mal), &mal);
        f32 det = l_fmadds(m20, c02, l_fmadds(m10, c01, l_fmuls(m00, c00, &mal), &mal), &mal);
        f32 zero = m02 - m02;
        f32 est, rdet;

        if (mal) goto lenta;
        if (det == zero) { /* la vía lenta devuelve 0 sin escribir, con el mismo det */
            *ret = 0;
            return 1;
        }
        est = PPC_FRES(det);
        rdet = l_fnmsubs(det, l_fmuls(est, est, &mal), est + est, &mal);
        c00 = l_fmuls(c00, rdet, &mal);
        c01 = l_fmuls(c01, rdet, &mal);
        c02 = l_fmuls(c02, rdet, &mal);
        c10 = l_fmuls(c10, rdet, &mal);
        c11 = l_fmuls(c11, rdet, &mal);
        c12 = l_fmuls(c12, rdet, &mal);
        c20 = l_fmuls(c20, rdet, &mal);
        c21 = l_fmuls(c21, rdet, &mal);
        c22 = l_fmuls(c22, rdet, &mal);
        o[0] = l_w(c00);
        o[1] = l_w(c01);
        o[2] = l_w(c02);
        o[3] = l_w(l_fnmadds(c02, m23, l_fmadds(c01, m13, l_fmuls(c00, m03, &mal), &mal), &mal));
        o[4] = l_w(c10);
        o[5] = l_w(c11);
        o[6] = l_w(c12);
        o[7] = l_w(l_fnmadds(c12, m23, l_fmadds(c11, m13, l_fmuls(c10, m03, &mal), &mal), &mal));
        o[8] = l_w(c20);
        o[9] = l_w(c21);
        o[10] = l_w(c22);
        o[11] = l_w(l_fnmadds(c22, m23, l_fmadds(c21, m13, l_fmuls(c20, m03, &mal), &mal), &mal));
    }
    for (i = 0; i < 12; i++) mal |= l_sal(o[i]);
    if (mal) goto lenta;
    for (i = 0; i < 12; i++) D[i].v = o[i];
    *ret = 1;
    return 1;
lenta:
    ppcfp_lote_cuenta[PPCFP_LOTE_INVERSE][1]++;
    return 0;
}

int ppcfp_lote_invxpose(const f32* src, f32* dst, u32* ret) {
    const gu32* S = (const gu32*)src;
    gu32* D = (gu32*)dst;
    u32 w[12], o[12], mal = 0;
    int i;

    ppcfp_lote_cuenta[PPCFP_LOTE_INVXPOSE][0]++;
    for (i = 0; i < 12; i++) {
        if ((i & 3) == 3) continue; /* la columna de traslación no se lee */
        w[i] = S[i].v;
        mal |= l_ent(w[i]);
    }
    if (mal) goto lenta;
    {
        f32 m00 = l_f(w[0]), m01 = l_f(w[1]), m02 = l_f(w[2]);
        f32 m10 = l_f(w[4]), m11 = l_f(w[5]), m12 = l_f(w[6]);
        f32 m20 = l_f(w[8]), m21 = l_f(w[9]), m22 = l_f(w[10]);
        f32 c00 = l_fmsubs(m11, m22, l_fmuls(m21, m12, &mal), &mal);
        f32 c10 = l_fmsubs(m12, m20, l_fmuls(m22, m10, &mal), &mal);
        f32 c01 = l_fmsubs(m21, m02, l_fmuls(m01, m22, &mal), &mal);
        f32 c11 = l_fmsubs(m22, m00, l_fmuls(m02, m20, &mal), &mal);
        f32 c02 = l_fmsubs(m01, m12, l_fmuls(m11, m02, &mal), &mal);
        f32 c12 = l_fmsubs(m02, m10, l_fmuls(m12, m00, &mal), &mal);
        f32 c20 = l_fmsubs(m10, m21, l_fmuls(m11, m20, &mal), &mal);
        f32 c21 = l_fmsubs(m01, m20, l_fmuls(m00, m21, &mal), &mal);
        f32 c22 = l_fmsubs(m00, m11, l_fmuls(m01, m10, &mal), &mal);
        f32 det = l_fmadds(m20, c02, l_fmadds(m10, c01, l_fmuls(m00, c00, &mal), &mal), &mal);
        f32 zero = m01 - m01;
        f32 est, rdet;

        if (mal) goto lenta;
        if (det == zero) {
            *ret = 0;
            return 1;
        }
        est = PPC_FRES(det);
        rdet = l_fnmsubs(det, l_fmuls(est, est, &mal), est + est, &mal);
        o[3] = o[7] = o[11] = l_w(zero);
        o[0] = l_w(l_fmuls(c00, rdet, &mal));
        o[1] = l_w(l_fmuls(c10, rdet, &mal));
        o[4] = l_w(l_fmuls(c01, rdet, &mal));
        o[5] = l_w(l_fmuls(c11, rdet, &mal));
        o[8] = l_w(l_fmuls(c02, rdet, &mal));
        o[9] = l_w(l_fmuls(c12, rdet, &mal));
        o[2] = l_w(l_fmuls(c20, rdet, &mal));
        o[6] = l_w(l_fmuls(c21, rdet, &mal));
        o[10] = l_w(l_fmuls(c22, rdet, &mal));
    }
    for (i = 0; i < 12; i++) mal |= l_sal(o[i]);
    if (mal) goto lenta;
    for (i = 0; i < 12; i++) D[i].v = o[i];
    *ret = 1;
    return 1;
lenta:
    ppcfp_lote_cuenta[PPCFP_LOTE_INVXPOSE][1]++;
    return 0;
}

/* ---- PSMTXMultVec (mtx_row_vec) y PSMTXMultVecSR (mtx.c) ---- */
L f32 l_fila(const f32* R, f32 x, f32 y, f32 z, u32* mal) {
    f32 p0 = l_fmadds(R[2], z, l_fmuls(R[0], x, mal), mal);
    f32 p1 = l_fmadds(R[3], 1.0f, l_fmuls(R[1], y, mal), mal);

    return p0 + p1; /* C plano, como mtx_row_vec */
}

int ppcfp_lote_multvec(const f32* m, const void* src, void* dst) {
    const gu32* M = (const gu32*)m;
    const gu32* V = (const gu32*)src;
    gu32* O = (gu32*)dst;
    u32 wm[12], wv[3], o[3], mal = 0;
    f32 fm[12], x, y, z;
    int i;

    ppcfp_lote_cuenta[PPCFP_LOTE_MULTVEC][0]++;
    /* la vía lenta escribe dst.x antes de leer la fila 2 */
    if (l_solapa(dst, 12, m, 48)) goto lenta;
    for (i = 0; i < 12; i++) {
        wm[i] = M[i].v;
        mal |= l_ent(wm[i]);
    }
    for (i = 0; i < 3; i++) {
        wv[i] = V[i].v;
        mal |= l_ent(wv[i]);
    }
    if (mal) goto lenta;
    for (i = 0; i < 12; i++) fm[i] = l_f(wm[i]);
    x = l_f(wv[0]);
    y = l_f(wv[1]);
    z = l_f(wv[2]);
    o[0] = l_w(l_fila(fm, x, y, z, &mal));
    o[1] = l_w(l_fila(fm + 4, x, y, z, &mal));
    o[2] = l_w(l_fila(fm + 8, x, y, z, &mal));
    mal |= l_sal(o[0]) | l_sal(o[1]) | l_sal(o[2]);
    if (mal) goto lenta;
    O[0].v = o[0];
    O[1].v = o[1];
    O[2].v = o[2];
    return 1;
lenta:
    ppcfp_lote_cuenta[PPCFP_LOTE_MULTVEC][1]++;
    return 0;
}

int ppcfp_lote_multvecsr(const f32* m, const void* src, void* dst) {
    const gu32* M = (const gu32*)m;
    const gu32* V = (const gu32*)src;
    gu32* O = (gu32*)dst;
    u32 wm[12], wv[3], o[3], mal = 0;
    f32 fm[12], x, y, z, s0, s1, s2;
    int i;

    ppcfp_lote_cuenta[PPCFP_LOTE_MULTVECSR][0]++;
    /* la vía lenta lee m[2], m[6] y m[10] entre las escrituras */
    if (l_solapa(dst, 12, m, 48)) goto lenta;
    for (i = 0; i < 12; i++) {
        if ((i & 3) == 3) continue;
        wm[i] = M[i].v;
        mal |= l_ent(wm[i]);
    }
    for (i = 0; i < 3; i++) {
        wv[i] = V[i].v;
        mal |= l_ent(wv[i]);
    }
    if (mal) goto lenta;
    for (i = 0; i < 12; i++)
        if ((i & 3) != 3) fm[i] = l_f(wm[i]);
    x = l_f(wv[0]);
    y = l_f(wv[1]);
    z = l_f(wv[2]);
    s0 = l_fadds(l_fmuls(fm[0], x, &mal), l_fmuls(fm[1], y, &mal), &mal);
    s1 = l_fadds(l_fmuls(fm[4], x, &mal), l_fmuls(fm[5], y, &mal), &mal);
    s2 = l_fadds(l_fmuls(fm[8], x, &mal), l_fmuls(fm[9], y, &mal), &mal);
    o[0] = l_w(l_fmadds(fm[2], z, s0, &mal));
    o[1] = l_w(l_fmadds(fm[6], z, s1, &mal));
    o[2] = l_w(l_fmadds(fm[10], z, s2, &mal));
    mal |= l_sal(o[0]) | l_sal(o[1]) | l_sal(o[2]);
    if (mal) goto lenta;
    O[0].v = o[0];
    O[1].v = o[1];
    O[2].v = o[2];
    return 1;
lenta:
    ppcfp_lote_cuenta[PPCFP_LOTE_MULTVECSR][1]++;
    return 0;
}

/* ---- GXProject (port/src/os/gx/gx_transform.c) ---- */
int ppcfp_lote_project(f32 x, f32 y, f32 z, const void* mtx, const f32* pm, const f32* vp, f32* sx, f32* sy, f32* sz) {
    const gu32* M = (const gu32*)mtx;
    const gu32* P = (const gu32*)pm;
    const gu32* V = (const gu32*)vp;
    u32 wm[12], wp[7], wv[6], o[3], mal = 0;
    f32 m[12], p[7], v[6], ex, ey, ez, xc, yc, zc, w, a;
    int i;

    ppcfp_lote_cuenta[PPCFP_LOTE_PROJECT][0]++;
    /* la vía lenta lee vp entre las escrituras */
    if (l_solapa(sx, 4, vp, 24) || l_solapa(sy, 4, vp, 24)) goto lenta;
    mal = l_ent(l_w(x)) | l_ent(l_w(y)) | l_ent(l_w(z));
    for (i = 0; i < 12; i++) {
        wm[i] = M[i].v;
        mal |= l_ent(wm[i]);
    }
    for (i = 0; i < 7; i++) {
        wp[i] = P[i].v;
        mal |= l_ent(wp[i]);
    }
    for (i = 0; i < 6; i++) {
        wv[i] = V[i].v;
        mal |= l_ent(wv[i]);
    }
    if (mal) goto lenta;
    for (i = 0; i < 12; i++) m[i] = l_f(wm[i]);
    for (i = 0; i < 7; i++) p[i] = l_f(wp[i]);
    for (i = 0; i < 6; i++) v[i] = l_f(wv[i]);
    ex = l_fadds(m[3], l_fadds(l_fmuls(m[2], z, &mal), l_fadds(l_fmuls(m[0], x, &mal), l_fmuls(m[1], y, &mal), &mal), &mal), &mal);
    ey = l_fadds(m[7], l_fadds(l_fmuls(m[6], z, &mal), l_fadds(l_fmuls(m[4], x, &mal), l_fmuls(m[5], y, &mal), &mal), &mal), &mal);
    ez = l_fadds(m[11], l_fadds(l_fmuls(m[10], z, &mal), l_fadds(l_fmuls(m[8], x, &mal), l_fmuls(m[9], y, &mal), &mal), &mal), &mal);
    if (0.0f == p[0]) {
        w = l_fdivs(1.0f, -ez, &mal);
        xc = l_fadds(l_fmuls(ex, p[1], &mal), l_fmuls(ez, p[2], &mal), &mal);
        yc = l_fadds(l_fmuls(ey, p[3], &mal), l_fmuls(ez, p[4], &mal), &mal);
        zc = l_fadds(p[6], l_fmuls(ez, p[5], &mal), &mal);
    } else {
        xc = l_fadds(p[2], l_fmuls(ex, p[1], &mal), &mal);
        yc = l_fadds(p[4], l_fmuls(ey, p[3], &mal), &mal);
        w = 1.0f;
        zc = l_fadds(p[6], l_fmuls(ez, p[5], &mal), &mal);
    }
    a = v[2];
    o[0] = l_w(l_fadds(l_fmuls(a, 0.5f, &mal), l_fadds(v[0], l_fmuls(w, l_fmuls(l_fmuls(xc, a, &mal), 0.5f, &mal), &mal), &mal), &mal));
    a = v[3];
    o[1] = l_w(l_fadds(l_fmuls(a, 0.5f, &mal), l_fadds(v[1], l_fmuls(w, l_fmuls(l_fmuls(-yc, a, &mal), 0.5f, &mal), &mal), &mal), &mal));
    a = v[5];
    o[2] = l_w(l_fadds(a, l_fmuls(w, l_fmuls(zc, l_fsubs(a, v[4], &mal), &mal), &mal), &mal));
    mal |= l_sal(o[0]) | l_sal(o[1]) | l_sal(o[2]);
    if (mal) goto lenta;
    ((gu32*)sx)->v = o[0];
    ((gu32*)sy)->v = o[1];
    ((gu32*)sz)->v = o[2];
    return 1;
lenta:
    ppcfp_lote_cuenta[PPCFP_LOTE_PROJECT][1]++;
    return 0;
}
