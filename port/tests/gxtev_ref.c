/* RKO (28/11/26 21:08) — T9.10a (B): el evaluador independiente del TEV y del lado de los vértices (gxtev_ref.h). Escrito sin leer gxtev.c.
 *
 * FUENTES (cada regla las cita por letra):
 *  [S]  el SDK de libs/dolphin/src/gx: GXTev.c (campos de BP 0xC0-0xDF, 0xE0-0xE7, 0xF3, 0xF4/0xF5, 0xF6-0xFD, 0x28-0x2F), GXPixel.c (niebla
 *       0xE8-0xF2, PE 0x41-0x43), GXLight.c (XF 0x1009-0x1011 y las luces 0x600+), GXAttr.c (texgens XF 0x1040+/0x1050+ y matrices 0x1018/0x1019),
 *       GXInit.c/GXGeometry.c (genmode BP 0x00) y los enumerados de include/dolphin/gx/GXEnum.h.
 *  [Y]  YAGCD (Yet Another GameCube Documentation), «TEV», «Fog», «XF registers», «Lighting» (descripción del hardware).
 *  [C]  el contrato de T9.10a en port/src/gfx/gxtev.h y build/t910a/AVISOS.md (convenios donde el hardware no está documentado o el corpus
 *       no lo pisa: se dicen como tales).
 *  [a]  aurora 8e356df, lib/gx/shader.cpp (MIT): solo para contrastar (ningún trozo copiado).
 *
 * EL PÍXEL (aritmética entera de GX):
 *  - Etapas: genmode BP 0x00 bits 10-13 + 1 [S GXSetNumTevStages]. Etapa i: color BP 0xC0+2i, alfa 0xC1+2i [S GXSetTevColorIn/AlphaIn/Op]:
 *    color d 0-3, c 4-7, b 8-11, a 12-15, bias 16-17, op 18, clamp 19, escala 20-21, destino 22-23; alfa rswap 0-1, tswap 2-3, d 4-6, c 7-9,
 *    b 10-12, a 13-15 y lo mismo de 16 a 23. bias = 3 ⇒ modo COMP con op | escala << 1 como comparación [S GXSetTevColorOp: op > 1].
 *  - Orden de la etapa i: BP 0x28 + i/2, desplazado 12 si i es impar: mapa 0-2, coordenada 3-5, textura encendida 6, canal 7-9 [S GXSetTevOrder].
 *  - ksel: BP 0xF6 + i/2: kcsel en 4-8 (par) / 14-18 (impar), kasel 9-13 / 19-23; las tablas de swap t = BP 0xF6+2t bits 0-1 (R), 2-3 (G) y
 *    0xF7+2t bits 0-1 (B), 2-3 (A) [S GXSetTevKColorSel/KAlphaSel/SwapModeTable]. La etapa elige la tabla de RAS (rswap) y la de TEX (tswap).
 *  - Registros: PREV = BP 0xE0/0xE1, REG0-2 = 0xE2-0xE7 con el bit 23 = 0; konst K0-3 = las mismas con el bit 23 = 1 (la sombra GxTevBanco)
 *    [S GXSetTevColorS10, GXSetTevKColor]. ra: R bits 0-10, A 12-22; bg: B 0-10, G 12-22; con signo de 11 bits (−1024..1023). Las konst, los 8
 *    bits bajos de cada campo (el SDK escribe 8) [S].
 *  - Entradas: a, b, c son de 8 bits (de un registro, sus 8 bits bajos: el s11 en complemento a 2 & 255), d es el s11 entero [Y «TEV»; a
 *    tev_overflow en las entradas no normalizadas]. ONE = 255, HALF = 128, ZERO = 0, KONST = kcsel/kasel: 0-7 = 255, 223, 191, 159, 128, 96,
 *    64, 32 (1, 7/8, …, 1/8) [C §P5; el corpus solo usa la 0], 12-15 Kn.rgb, 16-19 Kn.r, 20-23 Kn.g, 24-27 Kn.b, 28-31 Kn.a; los reservados (kcsel 8-11, kasel 8-15) = 0 [C].
 *    TEXC/TEXA: el texel de la etapa (e->tex[i], antes del swap) con la tabla tswap; 255 si la orden tiene la textura apagada [C §P4; a GX_TEXMAP_NULL]. RASC/RASA:
 *    canal 0 = e->ras[0], 1 = e->ras[1], con la tabla rswap; 7 (GX_COLOR_NULL → 7, [S c2r]) y los demás (5/6 alfa de bump, solo marcados) = 0 [C].
 *  - ADD/SUB [Y «TEV»: lerp de 8 bits con c ampliado a 9 bits; redondeo y escala del hardware]: c' = c + (c >> 7); l = a·(256 − c') + b·c';
 *    l <<= desp (escala 1 → 1, 2 → 2; 0 y 3 → 0); l += (escala 3) ? 0 : (SUB ? 127 : 128); l >>= 8; con SUB, l = −l;
 *    v = ((d + bias) << desp) + l (bias 0, +128, −128); con escala 3 (÷2), v >>= 1 (suelo); clamp = 1 → [0, 255], 0 → [−1024, 1023].
 *  - COMP [S GXSetTevColorOp; Y]: v = d + (cmp(a, b) ? c : 0), con el clamp de la etapa; R8 = a.r vs b.r, GR16 = (g << 8 | r), BGR24 =
 *    (b << 16 | g << 8 | r), RGB8 (color) por canal y A8 (alfa) con las alfas. Las comparaciones R8/GR16/BGR24 del ALFA usan las entradas a y b
 *    del COLOR de la misma etapa (leídas antes de escribir nada) [Y; a «Packed alpha comparisons use color A/B»].
 *  - Una etapa lee todas sus entradas antes de escribir; escribe rgb en el destino de color y a en el de alfa.
 *  - Salida: el color del destino de la ÚLTIMA etapa (rgb del de color, a del de alfa) y sus 8 bits bajos [Y; a tev_overflow al final].
 *  - Niebla (BP 0xE8-0xF2) sobre el rgb de 8 bits; alpha compare (BP 0xF3) sobre la a de 8 bits: comp0 16-18, comp1 19-21, lógica 22-23,
 *    ref0 0-7, ref1 8-15 [S GXSetAlphaCompare]; descartado = !(c0 op c1). Alfa de destino (BP 0x42: bit 8 activo, 0-7 valor) [S GXSetDstAlpha]. */
#include "gxtev_ref.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

/* ---- piezas ---- */
int gxtev_ref_s11(uint32_t c) {
    c &= 0x7FFu;
    return (c & 0x400u) ? (int)c - 2048 : (int)c;
}
static int recorta(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
static int suelo_medio(int v) { return v >= 0 ? v / 2 : -((-v + 1) / 2); } /* ⌊v/2⌋ sin depender del >> de un negativo */

int gxtev_ref_combinar(int a, int b, int c, int d, unsigned sub, unsigned bias, unsigned escala, unsigned clamp) {
    const int cc = c + (c >> 7);
    const int desp = escala == 1 ? 1 : escala == 2 ? 2 : 0;
    const int biasv = bias == 1 ? 128 : bias == 2 ? -128 : 0;
    long l = (long)a * (256 - cc) + (long)b * cc, v;
    l *= (1L << desp);
    l += escala == 3 ? 0 : (sub ? 127 : 128);
    l /= 256; /* l ≥ 0: la división es el >> 8 */
    if (sub) l = -l;
    v = (long)(d + biasv) * (1L << desp) + l;
    if (escala == 3) v = suelo_medio((int)v);
    return clamp ? recorta((int)v, 0, 255) : recorta((int)v, -1024, 1023);
}
unsigned gxtev_ref_konst_frac(unsigned sel) {
    static const unsigned f[8] = {255, 223, 191, 159, 128, 96, 64, 32}; /* RKO (28/11/26 21:10) — T9.10a (B): las de gxtev.h §P5 [C] (antes 127, 95, 63, 31) */
    return sel < 8 ? f[sel] : 0;
}
int gxtev_ref_acmp(unsigned comp, unsigned a, unsigned ref) {
    switch (comp & 7u) {
    case 0: return 0;          /* NEVER */
    case 1: return a < ref;    /* LESS */
    case 2: return a == ref;   /* EQUAL */
    case 3: return a <= ref;   /* LEQUAL */
    case 4: return a > ref;    /* GREATER */
    case 5: return a != ref;   /* NEQUAL */
    case 6: return a >= ref;   /* GEQUAL */
    default: return 1;         /* ALWAYS */
    }
}

/* ---- el banco de registros del TEV de un píxel (s11 por componente, en orden R, G, B, A) ---- */
typedef struct Reg4 {
    int v[4];
} Reg4;
static void reg_de(uint32_t ra, uint32_t bg, Reg4* o) {
    o->v[0] = gxtev_ref_s11(ra), o->v[3] = gxtev_ref_s11(ra >> 12);
    o->v[2] = gxtev_ref_s11(bg), o->v[1] = gxtev_ref_s11(bg >> 12);
}
static void konst_de(uint32_t kra, uint32_t kbg, unsigned o[4]) {
    o[0] = kra & 0xFFu, o[3] = (kra >> 12) & 0xFFu, o[2] = kbg & 0xFFu, o[1] = (kbg >> 12) & 0xFFu;
}
/* una tabla de swap aplicada a un color de 8 bits */
static void swap(const GxRegFile* r, unsigned t, const uint8_t in[4], unsigned out[4]) {
    const uint32_t k0 = r->bp[0xF6 + 2 * t], k1 = r->bp[0xF7 + 2 * t];
    out[0] = in[k0 & 3u], out[1] = in[(k0 >> 2) & 3u], out[2] = in[k1 & 3u], out[3] = in[(k1 >> 2) & 3u];
}

/* ---- niebla: ver la sección NIEBLA (más abajo) ---- */
static void niebla(const GxRegFile* r, const GxTevPixEnt* e, unsigned rgb[3]);

void gxtev_ref_pixel(const GxRegFile* r, const GxTevBanco* k, const GxTevPixEnt* e, GxTevPixSal* s) {
    const unsigned ntev = ((r->bp[0x00] >> 10) & 15u) + 1u;
    Reg4 R[4];
    unsigned K[4][4], i, j, ult_c = 0, ult_a = 0, rgb[3], alfa;
    for (i = 0; i < 4; i++) reg_de(k->ra[i], k->bg[i], &R[i]), konst_de(k->kra[i], k->kbg[i], K[i]);
    for (i = 0; i < ntev; i++) {
        const uint32_t ce = r->bp[0xC0 + 2 * i], ae = r->bp[0xC1 + 2 * i];
        const uint32_t ord = r->bp[0x28 + i / 2] >> ((i & 1) ? 12 : 0);
        const uint32_t ks = r->bp[0xF6 + i / 2] >> ((i & 1) ? 14 : 4);
        const unsigned kcsel = ks & 31u, kasel = (ks >> 5) & 31u;
        const unsigned tex_on = (ord >> 6) & 1u, canal = (ord >> 7) & 7u;
        const unsigned rsw = ae & 3u, tsw = (ae >> 2) & 3u;
        static const uint8_t cero[4] = {0, 0, 0, 0}, blanco[4] = {255, 255, 255, 255};
        unsigned tex[4], ras[4], kc[3], ka, sel[4], asel[4];
        int col_in[4][3], alf_in[4], ent_c8[4][3], ent_a8[4], res_c[3], res_a;
        const unsigned cb = (ce >> 16) & 3u, cop = (ce >> 18) & 1u, ccl = (ce >> 19) & 1u, csc = (ce >> 20) & 3u, cde = (ce >> 22) & 3u;
        const unsigned ab = (ae >> 16) & 3u, aop = (ae >> 18) & 1u, acl = (ae >> 19) & 1u, asc = (ae >> 20) & 3u, ade = (ae >> 22) & 3u;
        swap(r, tsw, tex_on ? e->tex[i] : blanco, tex);
        swap(r, rsw, canal == 0 ? e->ras[0] : canal == 1 ? e->ras[1] : cero, ras);
        /* konst de color y de alfa */
        if (kcsel < 8) kc[0] = kc[1] = kc[2] = gxtev_ref_konst_frac(kcsel);
        else if (kcsel >= 12 && kcsel < 16) kc[0] = K[kcsel - 12][0], kc[1] = K[kcsel - 12][1], kc[2] = K[kcsel - 12][2];
        else if (kcsel >= 16) kc[0] = kc[1] = kc[2] = K[kcsel & 3u][(kcsel - 16) / 4];
        else kc[0] = kc[1] = kc[2] = 0;
        if (kasel < 8) ka = gxtev_ref_konst_frac(kasel);
        else if (kasel >= 16) ka = K[kasel & 3u][(kasel - 16) / 4];
        else ka = 0;
        sel[0] = (ce >> 12) & 15u, sel[1] = (ce >> 8) & 15u, sel[2] = (ce >> 4) & 15u, sel[3] = ce & 15u;
        asel[0] = (ae >> 13) & 7u, asel[1] = (ae >> 10) & 7u, asel[2] = (ae >> 7) & 7u, asel[3] = (ae >> 4) & 7u;
        for (j = 0; j < 4; j++) {
            unsigned q;
            for (q = 0; q < 3; q++) {
                int v;
                switch (sel[j]) {
                case 0: case 2: case 4: case 6: v = R[sel[j] / 2].v[q]; break; /* CPREV, C0, C1, C2 */
                case 1: case 3: case 5: case 7: v = R[sel[j] / 2].v[3]; break; /* APREV, A0, A1, A2 */
                case 8: v = (int)tex[q]; break;
                case 9: v = (int)tex[3]; break;
                case 10: v = (int)ras[q]; break;
                case 11: v = (int)ras[3]; break;
                case 12: v = 255; break;
                case 13: v = 128; break;
                case 14: v = (int)kc[q]; break;
                default: v = 0; break;
                }
                col_in[j][q] = v, ent_c8[j][q] = v & 255;
            }
            {
                int v;
                switch (asel[j]) {
                case 0: case 1: case 2: case 3: v = R[asel[j]].v[3]; break; /* APREV, A0, A1, A2 */
                case 4: v = (int)tex[3]; break;
                case 5: v = (int)ras[3]; break;
                case 6: v = (int)ka; break;
                default: v = 0; break;
                }
                alf_in[j] = v, ent_a8[j] = v & 255;
            }
        }
        /* color */
        if (cb != 3) {
            for (j = 0; j < 3; j++) res_c[j] = gxtev_ref_combinar(ent_c8[0][j], ent_c8[1][j], ent_c8[2][j], col_in[3][j], cop, cb, csc, ccl);
        } else {
            const unsigned modo = cop | csc << 1;
            int sicmp[3];
            const uint32_t A = (uint32_t)ent_c8[0][0] | (uint32_t)ent_c8[0][1] << 8 | (uint32_t)ent_c8[0][2] << 16;
            const uint32_t B = (uint32_t)ent_c8[1][0] | (uint32_t)ent_c8[1][1] << 8 | (uint32_t)ent_c8[1][2] << 16;
            const uint32_t m = (modo >> 1) == 0 ? 0xFFu : (modo >> 1) == 1 ? 0xFFFFu : 0xFFFFFFu;
            for (j = 0; j < 3; j++) {
                if ((modo >> 1) == 3) sicmp[j] = (modo & 1) ? ent_c8[0][j] == ent_c8[1][j] : ent_c8[0][j] > ent_c8[1][j];
                else sicmp[j] = (modo & 1) ? (A & m) == (B & m) : (A & m) > (B & m);
                res_c[j] = col_in[3][j] + (sicmp[j] ? ent_c8[2][j] : 0);
                res_c[j] = ccl ? recorta(res_c[j], 0, 255) : recorta(res_c[j], -1024, 1023);
            }
        }
        /* alfa */
        if (ab != 3) {
            res_a = gxtev_ref_combinar(ent_a8[0], ent_a8[1], ent_a8[2], alf_in[3], aop, ab, asc, acl);
        } else {
            const unsigned modo = aop | asc << 1;
            int si;
            if ((modo >> 1) == 3) {
                si = (modo & 1) ? ent_a8[0] == ent_a8[1] : ent_a8[0] > ent_a8[1];
            } else {
                const uint32_t A = (uint32_t)ent_c8[0][0] | (uint32_t)ent_c8[0][1] << 8 | (uint32_t)ent_c8[0][2] << 16;
                const uint32_t B = (uint32_t)ent_c8[1][0] | (uint32_t)ent_c8[1][1] << 8 | (uint32_t)ent_c8[1][2] << 16;
                const uint32_t m = (modo >> 1) == 0 ? 0xFFu : (modo >> 1) == 1 ? 0xFFFFu : 0xFFFFFFu;
                si = (modo & 1) ? (A & m) == (B & m) : (A & m) > (B & m);
            }
            res_a = alf_in[3] + (si ? ent_a8[2] : 0);
            res_a = acl ? recorta(res_a, 0, 255) : recorta(res_a, -1024, 1023);
        }
        for (j = 0; j < 3; j++) R[cde].v[j] = res_c[j];
        R[ade].v[3] = res_a;
        ult_c = cde, ult_a = ade;
    }
    for (j = 0; j < 3; j++) rgb[j] = (unsigned)R[ult_c].v[j] & 255u;
    alfa = (unsigned)R[ult_a].v[3] & 255u;
    niebla(r, e, rgb);
    s->rgba[0] = (uint8_t)rgb[0], s->rgba[1] = (uint8_t)rgb[1], s->rgba[2] = (uint8_t)rgb[2], s->rgba[3] = (uint8_t)alfa;
    {
        const uint32_t af = r->bp[0xF3];
        const int c0 = gxtev_ref_acmp((af >> 16) & 7u, alfa, af & 0xFFu), c1 = gxtev_ref_acmp((af >> 19) & 7u, alfa, (af >> 8) & 0xFFu);
        int pasa;
        switch ((af >> 22) & 3u) {
        case 0: pasa = c0 && c1; break;
        case 1: pasa = c0 || c1; break;
        case 2: pasa = c0 != c1; break;
        default: pasa = c0 == c1; break;
        }
        s->descartado = (uint8_t)!pasa;
    }
    s->alfa_efb = (r->bp[0x42] & 0x100u) ? (uint8_t)(r->bp[0x42] & 0xFFu) : (uint8_t)alfa;
}

/* ---- NIEBLA ----
 * RKO (28/11/26 21:10) — T9.10a (B): [S GXSetFog] tipo = BP 0xF1 bits 21-23 (2 LIN, 4 EXP, 5 EXP2, 6 REVEXP, 7 REVEXP2; 0, 1 y 3 sin niebla [C]),
 * ortográfica = bit 20; a (BP 0xEE) y c (BP 0xF1) son flotantes de 20 bits: mantisa 0-10, exponente 11-18, signo 19 → f32 con
 * s << 31 | e << 23 | m << 12 [S: el SDK guarda (bits del f32 >> 12)]; b_m = BP 0xEF (24 bits), b_s = BP 0xF0 (5 bits).
 * El SDK codifica A/(B − z) con a = A/2^b_s, b_m = mantisa(B)·2^23 y b_s = exp(B) + 1, así que en la z de 24 bits:
 * ze = a·2^24 / (b_m − (z >> b_s)) [S; Y «Fog»]; ortográfica: ze = a·z/2^24 [S: A = (far − near)/(end − start) y z en [0,1]].
 * Rango (BP 0xE8: centro + 342 en 0-9, activo en 10; tabla k de 12 bits en 0xE9-0xED) [S GXSetFogRangeAdj/GXInitFogAdjTable]: k[i] es el
 * factor ·256 a 32·(i + 1) píxeles del centro; entre dos puntos, lineal, con 256 en el centro y k[9] más allá [C, gxtev.h §P9: no hay
 * hardware con el que medirlo]. Luego g = ze − c a [0, 1] (NaN → 0), la función con exp2f [a «Perspective fog»; C], el factor a 0-256
 * redondeado (·256 + 0,5) y la mezcla entera (rgb·(256 − q) + color·q) >> 8 [C]. Orden de las operaciones de coma flotante: el de gxtev.h §P9
 * (contrato), compilado con -ffp-contract=off como el port. */
static float f20(uint32_t v) {
    uint32_t b = ((v >> 19) & 1u) << 31 | ((v >> 11) & 0xFFu) << 23 | (v & 0x7FFu) << 12;
    float f;
    memcpy(&f, &b, 4);
    return f;
}
static void niebla(const GxRegFile* r, const GxTevPixEnt* e, unsigned rgb[3]) {
    const uint32_t f3 = r->bp[0xF1];
    const unsigned tipo = (f3 >> 21) & 7u;
    float a, c, ze, g, fz;
    int32_t q;
    unsigned j;
    if (tipo != 2 && tipo < 4) return;
    a = f20(r->bp[0xEE]), c = f20(f3);
    if ((f3 >> 20) & 1u) {
        ze = (a * (float)e->z) / 16777216.0f;
    } else {
        const int32_t bm = (int32_t)(r->bp[0xEF] & 0xFFFFFFu), bs = (int32_t)(r->bp[0xF0] & 31u);
        const float den = (float)(bm - (int32_t)(e->z >> bs));
        ze = (a * 16777216.0f) / den;
    }
    if ((r->bp[0xE8] >> 10) & 1u) {
        const int32_t centro = (int32_t)(r->bp[0xE8] & 0x3FFu) - 342;
        int32_t d = e->x - centro, i, f, kb, ka, kf;
        uint32_t kt[10];
        for (i = 0; i < 5; i++) kt[2 * i] = r->bp[0xE9 + i] & 0xFFFu, kt[2 * i + 1] = (r->bp[0xE9 + i] >> 12) & 0xFFFu;
        if (d < 0) d = -d;
        i = d / 32, f = d % 32;
        kb = i == 0 ? 256 : (int32_t)kt[i - 1 > 9 ? 9 : i - 1];
        ka = (int32_t)kt[i > 9 ? 9 : i];
        kf = kb * (32 - f) + ka * f;
        ze = ze * ((float)kf / 8192.0f);
    }
    g = ze - c;
    if (!(g > 0.0f)) g = 0.0f;
    if (g > 1.0f) g = 1.0f;
    switch (tipo) {
    case 2: fz = g; break;
    case 4: fz = 1.0f - exp2f(-8.0f * g); break;
    case 5: fz = 1.0f - exp2f((-8.0f * g) * g); break;
    case 6: fz = exp2f(-8.0f * (1.0f - g)); break;
    default: { const float h = 1.0f - g; fz = exp2f((-8.0f * h) * h); } break;
    }
    q = (int32_t)(fz * 256.0f + 0.5f);
    if (q < 0) q = 0;
    if (q > 256) q = 256;
    {
        const uint32_t col = r->bp[0xF2];
        const unsigned fc[3] = {(col >> 16) & 0xFFu, (col >> 8) & 0xFFu, col & 0xFFu};
        for (j = 0; j < 3; j++) rgb[j] = (rgb[j] * (unsigned)(256 - q) + fc[j] * (unsigned)q) >> 8;
    }
}

/* ---- QUÉ SE USA (para el vértice: los canales y texgens que ninguna etapa mira salen a 0, gxtev.h §V2/§V3 [C]) ----
 * Desde los registros: cada etapa < n lee sus 4 entradas de color y 4 de alfa. TEXC/TEXA con la textura activa en su orden → su coordenada.
 * RASC/RASA con canal 0/1 → por la tabla rswap: una componente r/g/b de la tabla (RASC mira sw.r, sw.g, sw.b; RASA mira sw.a) que vale 0-2
 * usa COLORc, que vale 3 usa ALPHAc. Un texgen SRTG usado usa COLOR0/1 (tipo 2/3); un emboss usado usa su origen (bits 12-14). */
static void usos(const GxRegFile* r, unsigned* canales, unsigned* texgens) {
    const unsigned ntev = ((r->bp[0x00] >> 10) & 15u) + 1u;
    unsigned i, cu = 0, tu = 0, n;
    for (i = 0; i < ntev; i++) {
        const uint32_t ce = r->bp[0xC0 + 2 * i], ae = r->bp[0xC1 + 2 * i];
        const uint32_t ord = r->bp[0x28 + i / 2] >> ((i & 1) ? 12 : 0);
        const unsigned canal = (ord >> 7) & 7u, rsw = ae & 3u;
        const uint32_t k0 = r->bp[0xF6 + 2 * rsw], k1 = r->bp[0xF7 + 2 * rsw];
        const unsigned sw[4] = {k0 & 3u, (k0 >> 2) & 3u, k1 & 3u, (k1 >> 2) & 3u};
        unsigned j, rc = 0, ra = 0, t = 0;
        for (j = 0; j < 4; j++) {
            const unsigned cs = (ce >> (4 * j)) & 15u, as = (ae >> (4 + 3 * j)) & 7u;
            if (cs == 8 || cs == 9 || as == 4) t = 1;
            if (cs == 10) rc = 1;
            if (cs == 11 || as == 5) ra = 1;
        }
        if (t && ((ord >> 6) & 1u)) tu |= 1u << ((ord >> 3) & 7u);
        if (canal < 2) {
            unsigned q;
            if (rc) for (q = 0; q < 3; q++) cu |= 1u << (sw[q] < 3 ? canal : 2 + canal);
            if (ra) cu |= 1u << (sw[3] < 3 ? canal : 2 + canal);
        }
    }
    { /* RKO (28/11/26 21:18) — T9.10a (B): cierre hasta el punto fijo (un origen puede ser un texgen posterior que a su vez es emboss: lo vio la red sintética) */
        unsigned antes;
        do {
            antes = tu;
            for (n = 0; n < 8; n++) {
                const uint32_t tg = r->xf_reg[0x40 + n];
                if ((tu >> n & 1u) && ((tg >> 4) & 7u) == 1u) tu |= 1u << ((tg >> 12) & 7u);
            }
        } while (tu != antes);
    }
    for (n = 0; n < 8; n++) {
        const unsigned tipo = (r->xf_reg[0x40 + n] >> 4) & 7u;
        if ((tu >> n & 1u) && (tipo == 2 || tipo == 3)) cu |= 1u << (tipo - 2);
    }
    *canales = cu, *texgens = tu;
}

/* ---- EL VÉRTICE ----
 * RKO (28/11/26 21:10) — T9.10a (B): [S GXLight.c, GXAttr.c; Y «XF», «Lighting»; C gxtev.h §V (orden de las operaciones)].
 *  - Posición de vista P = m_pos·(pos, 1); normal N0 = m_nrm·nrm, normalizada si dot > 1e-10 [C; a]; T, B = m_nrm·tan, m_nrm·bin.
 *  - Canal c (XF 0x100E + c: 0 COLOR0, 1 COLOR1, 2 ALPHA0, 3 ALPHA1) [S GXSetChanCtrl]: bit 0 material del vértice, 1 luz, 2-5 y 11-14 luces,
 *    6 ambiente del vértice, 7-8 difusa (0 NONE, 1 SIGN, 2 CLAMP), 9 atenuación ≠ NONE, 10 atenuación ≠ SPEC (bit 9 y 10: SPOT; solo 9: SPEC;
 *    si no, sin atenuación). Material XF 0x100C + c%2, ambiente 0x100A + c%2 (r en el byte alto) [S GXSetChanMatColor/AmbColor].
 *  - Luz i (XF 0x600 + 16·i) [S GXLoadLightObjImm]: palabra 3 color, 4-6 a0-a2, 7-9 k0-k2, 10-12 posición, 13-15 dirección.
 *    L = pos − P, d2 = L·L, d = √d2, L/d; SPOT: cos = máx(0, L·dir), (a0 + a1·cos + a2·cos²)/(k0 + k1·d + k2·d2) ≥ 0 [S GXInitLightSpot/
 *    DistAttn: los a y k que generan]; SPEC: t = (N·L ≥ 0) ? máx(0, N·dir) : 0 y los dos polinomios en t (k normalizado si la difusa no es
 *    NONE [C; a]) [S GXInitSpecularDir: dir = el vector medio, pos lejos]. Difusa SIGN = L·N, CLAMP = máx(0, L·N), NONE = 1.
 *    s = amb + Σ at·df·color; salida = material·sat(s) [Y; a].
 *  - Texgen n (XF 0x1040 + n) [S GXSetTexCoordGen2]: proyección bit 1, forma bit 2, tipo 4-6, fila 7-11, emboss 12-14 y 15-17; post XF
 *    0x1050 + n: fila 0-5 (palabra 0x500 + 4·fila), normalizar 8; post-matriz solo con XF 0x1012 bit 0 [Y «dual texture transform»; C]. */
static float bf(uint32_t w) { float f; memcpy(&f, &w, 4); return f; }
static float b255(unsigned b) { return (float)b / 255.0f; }
static float dot3(const float* u, const float* v) { return (u[0] * v[0] + u[1] * v[1]) + u[2] * v[2]; }
static void norm3(float* v) {
    const float d2 = dot3(v, v);
    if (d2 > 0.0f) {
        const float d = sqrtf(d2);
        v[0] = v[0] / d, v[1] = v[1] / d, v[2] = v[2] / d;
    }
}
static float sat(float x) { return !(x > 0.0f) ? 0.0f : x > 1.0f ? 1.0f : x; }
static unsigned byte_de(uint32_t rgba, unsigned j) { return (rgba >> (24 - 8 * j)) & 0xFFu; } /* j = 0 r … 3 a */

void gxtev_ref_vertice(const GxRegFile* r, const GxTevBanco* k, const GxTevVtxEnt* e, GxTevVtxSal* s) {
    float P[3], N[3], T[3], B[3], col[2][4] = {{0, 0, 0, 0}, {0, 0, 0, 0}}, tc[8][3];
    unsigned cu, tu, c, i, n;
    (void)k;
    usos(r, &cu, &tu);
    for (i = 0; i < 3; i++) {
        const float* m = &e->m_pos[4 * i];
        P[i] = ((m[0] * e->pos[0] + m[1] * e->pos[1]) + m[2] * e->pos[2]) + m[3] * 1.0f;
    }
    for (i = 0; i < 3; i++) {
        const float* m = &e->m_nrm[3 * i];
        N[i] = (m[0] * e->nrm[0] + m[1] * e->nrm[1]) + m[2] * e->nrm[2];
        T[i] = (m[0] * e->tan[0] + m[1] * e->tan[1]) + m[2] * e->tan[2];
        B[i] = (m[0] * e->bin[0] + m[1] * e->bin[1]) + m[2] * e->bin[2];
    }
    if (dot3(N, N) > 1e-10f) {
        const float d = sqrtf(dot3(N, N));
        N[0] = N[0] / d, N[1] = N[1] / d, N[2] = N[2] / d;
    }
    for (c = 0; c < 4; c++) {
        const uint32_t cc = r->xf_reg[0x0E + c];
        const unsigned ch = c & 1u, j0 = c < 2 ? 0 : 3, j1 = c < 2 ? 3 : 4;
        unsigned j;
        if (!(cu >> c & 1u)) continue;
        for (j = j0; j < j1; j++) {
            const float mat = (cc & 1u) ? b255(e->clr[ch][j]) : b255(byte_de(r->xf_reg[0x0C + ch], j));
            float sm;
            unsigned l;
            if (!((cc >> 1) & 1u)) { col[ch][j] = mat; continue; }
            sm = ((cc >> 6) & 1u) ? b255(e->clr[ch][j]) : b255(byte_de(r->xf_reg[0x0A + ch], j));
            for (l = 0; l < 8; l++) {
                const unsigned en = l < 4 ? (cc >> (2 + l)) & 1u : (cc >> (11 + l - 4)) & 1u;
                const uint32_t* w = &r->xf_mem[0x600 + 16 * l];
                const unsigned df_raw = (cc >> 7) & 3u, df_fn = df_raw == 3 ? 0u : df_raw, v = ((cc >> 9) & 1u) + 2u * ((cc >> 10) & 1u); /* RKO (28/11/26 21:17) — T9.10a (B): difusa 3 = NONE en todo, también para normalizar k en SPEC (§V2 [C]; lo vio la red sintética) */
                float L[3], lpos[3], ldir[3], d2, d, at, df;
                if (!en) continue;
                lpos[0] = bf(w[10]), lpos[1] = bf(w[11]), lpos[2] = bf(w[12]);
                ldir[0] = bf(w[13]), ldir[1] = bf(w[14]), ldir[2] = bf(w[15]);
                L[0] = lpos[0] - P[0], L[1] = lpos[1] - P[1], L[2] = lpos[2] - P[2];
                d2 = dot3(L, L), d = sqrtf(d2);
                if (d2 > 0.0f) L[0] = L[0] / d, L[1] = L[1] / d, L[2] = L[2] / d;
                if (v == 3) {
                    float cs = dot3(L, ldir), ca, da;
                    if (!(cs > 0.0f)) cs = 0.0f;
                    ca = (bf(w[4]) + bf(w[5]) * cs) + bf(w[6]) * (cs * cs);
                    da = (bf(w[7]) + bf(w[8]) * d) + bf(w[9]) * d2;
                    at = ca / da;
                    if (!(at > 0.0f)) at = 0.0f;
                } else if (v == 1) {
                    float t = (dot3(N, L) >= 0.0f) ? dot3(N, ldir) : 0.0f, ca, da, kk[3];
                    if (!(t > 0.0f)) t = 0.0f;
                    ca = (bf(w[4]) + bf(w[5]) * t) + bf(w[6]) * (t * t);
                    kk[0] = bf(w[7]), kk[1] = bf(w[8]), kk[2] = bf(w[9]);
                    if (df_fn != 0) norm3(kk);
                    da = (kk[0] + kk[1] * t) + kk[2] * (t * t);
                    at = ca / da;
                    if (!(at > 0.0f)) at = 0.0f;
                } else {
                    at = 1.0f;
                }
                if (df_fn == 1) df = dot3(L, N);
                else if (df_fn == 2) { df = dot3(L, N); if (!(df > 0.0f)) df = 0.0f; }
                else df = 1.0f;
                sm = sm + (at * df) * b255(byte_de(w[3], j));
            }
            col[ch][j] = mat * sat(sm);
        }
    }
    memset(tc, 0, sizeof tc);
    for (n = 0; n < 8; n++) {
        const uint32_t tg = r->xf_reg[0x40 + n], pt = r->xf_reg[0x50 + n];
        const unsigned proy = (tg >> 1) & 1u, forma = (tg >> 2) & 1u, tipo = (tg >> 4) & 7u, fila = (tg >> 7) & 31u;
        if (!(tu >> n & 1u)) continue;
        if (tipo == 1) {
            const unsigned src = (tg >> 12) & 7u, luz = (tg >> 15) & 7u;
            const uint32_t* w = &r->xf_mem[0x600 + 16 * luz];
            float Le[3], se = 0, te = 0;
            Le[0] = bf(w[10]) - P[0], Le[1] = bf(w[11]) - P[1], Le[2] = bf(w[12]) - P[2];
            norm3(Le);
            if (src < n) se = tc[src][0], te = tc[src][1];
            tc[n][0] = se + dot3(Le, T), tc[n][1] = te + dot3(Le, B), tc[n][2] = 1.0f;
            continue;
        }
        if (tipo == 2 || tipo == 3) {
            tc[n][0] = col[tipo - 2][0], tc[n][1] = col[tipo - 2][1], tc[n][2] = 1.0f;
        } else {
            float in[3] = {0, 0, 0}, v4[4];
            const float* m = e->m_tex[n];
            if (fila == 0) in[0] = e->pos[0], in[1] = e->pos[1], in[2] = e->pos[2];
            else if (fila == 1) in[0] = e->nrm[0], in[1] = e->nrm[1], in[2] = e->nrm[2];
            else if (fila == 3) in[0] = e->bin[0], in[1] = e->bin[1], in[2] = e->bin[2];
            else if (fila == 4) in[0] = e->tan[0], in[1] = e->tan[1], in[2] = e->tan[2];
            else if (fila >= 5 && fila <= 12) in[0] = e->tex[fila - 5][0], in[1] = e->tex[fila - 5][1], in[2] = 1.0f;
            v4[0] = in[0], v4[1] = in[1], v4[2] = forma ? in[2] : 1.0f, v4[3] = 1.0f;
            for (i = 0; i < 3; i++)
                tc[n][i] = ((m[4 * i] * v4[0] + m[4 * i + 1] * v4[1]) + m[4 * i + 2] * v4[2]) + m[4 * i + 3] * v4[3];
            if (!proy) tc[n][2] = 1.0f;
        }
        if (r->xf_reg[0x12] & 1u) {
            const uint32_t* w = &r->xf_mem[0x500 + 4 * (pt & 63u)];
            float v[3] = {tc[n][0], tc[n][1], tc[n][2]};
            if ((pt >> 8) & 1u) norm3(v);
            for (i = 0; i < 3; i++)
                tc[n][i] = ((bf(w[4 * i]) * v[0] + bf(w[4 * i + 1]) * v[1]) + bf(w[4 * i + 2]) * v[2]) + bf(w[4 * i + 3]) * 1.0f;
        }
    }
    memcpy(s->pos, P, sizeof P), memcpy(s->nrm, N, sizeof N);
    memcpy(s->clr, col, sizeof col), memcpy(s->tex, tc, sizeof tc);
}

int gxtev_ref_texto(const GxRegFile* r, const GxTevBanco* k, char* out, unsigned n) {
    unsigned i, ntev = ((r->bp[0x00] >> 10) & 15u) + 1u;
    int w = snprintf(out, n, "genmode=%06x", (unsigned)r->bp[0x00]);
    for (i = 0; i < ntev && w > 0 && (unsigned)w < n; i++)
        w += snprintf(out + w, n - (unsigned)w, " | E%u c=%06x a=%06x ord=%03x ks=%06x", i, (unsigned)r->bp[0xC0 + 2 * i], (unsigned)r->bp[0xC1 + 2 * i],
                      (unsigned)((r->bp[0x28 + i / 2] >> ((i & 1) ? 12 : 0)) & 0xFFFu), (unsigned)r->bp[0xF6 + i / 2]);
    if (w > 0 && (unsigned)w < n)
        w += snprintf(out + w, n - (unsigned)w, " | swaps=%06x,%06x,%06x,%06x,%06x,%06x,%06x,%06x | ac=%06x | niebla=%06x,%06x,%06x,%06x,%06x,%06x | dst=%06x",
                      (unsigned)r->bp[0xF6], (unsigned)r->bp[0xF7], (unsigned)r->bp[0xF8], (unsigned)r->bp[0xF9], (unsigned)r->bp[0xFA],
                      (unsigned)r->bp[0xFB], (unsigned)r->bp[0xFC], (unsigned)r->bp[0xFD], (unsigned)r->bp[0xF3], (unsigned)r->bp[0xE8],
                      (unsigned)r->bp[0xEE], (unsigned)r->bp[0xEF], (unsigned)r->bp[0xF0], (unsigned)r->bp[0xF1], (unsigned)r->bp[0xF2],
                      (unsigned)r->bp[0x42]);
    for (i = 0; i < 4 && w > 0 && (unsigned)w < n; i++)
        w += snprintf(out + w, n - (unsigned)w, " | R%u=%06x,%06x K%u=%06x,%06x", i, (unsigned)k->ra[i], (unsigned)k->bg[i], i, (unsigned)k->kra[i],
                      (unsigned)k->kbg[i]);
    if (w > 0 && (unsigned)w < n)
        w += snprintf(out + w, n - (unsigned)w, " | xf: nc=%x nt=%x dual=%x can=%04x,%04x,%04x,%04x mat=%08x,%08x amb=%08x,%08x", (unsigned)r->xf_reg[0x09],
                      (unsigned)r->xf_reg[0x3F], (unsigned)r->xf_reg[0x12], (unsigned)r->xf_reg[0x0E], (unsigned)r->xf_reg[0x0F], (unsigned)r->xf_reg[0x10],
                      (unsigned)r->xf_reg[0x11], (unsigned)r->xf_reg[0x0C], (unsigned)r->xf_reg[0x0D], (unsigned)r->xf_reg[0x0A], (unsigned)r->xf_reg[0x0B]);
    for (i = 0; i < 8 && w > 0 && (unsigned)w < n; i++)
        w += snprintf(out + w, n - (unsigned)w, " tg%u=%05x/%03x", i, (unsigned)r->xf_reg[0x40 + i], (unsigned)r->xf_reg[0x50 + i]);
    return w;
}
