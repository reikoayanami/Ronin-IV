/* RKO (23/11/26 06:45) — T8.20 (B): C del port de los nidos y los AOT del decodificador HVQM4 de Hudson (hvqm4/dec/hvqm4dec.c del DOL,
 * 0x801DA314-0x801DB3C4): MakeNest, MakeNestMinMax, WeightImBlock, IntraAotBlock, GetAotSum, GetAotBasis y GetAot1. Contrato:
 * port/include/hvqm4/hvqm4_port.h. ESCRITO DESDE EL ASM DEL DOL (build/G4NJDA/asm/hvqm4/dec/hvqm4dec.s); Tilka/hvqm4 solo leído para
 * entender (nada copiado; su versión no tiene los mapas de mínimo y máximo de GNT4).
 *
 * - Todo en la RAM de consola (decisión 16): el VideoState, el mapa de bloques, el nido y los flujos se leen y escriben por su dirección de
 *   consola en 32 bits (u32, con la vuelta de la consola: un desplazamiento negativo o un índice de plano grande caen donde caen en la
 *   consola, y DP los comprueba contra la ventana). Solo las locales de la consola (res[16], base[16], suma) viven en la pila del C.
 * - Lecturas de 16/32 bits byte a byte (el asm admite direcciones sin alinear: la palabra de los bloques tipo 6, `palabra` del flujo).
 * - El orden de lecturas y escrituras es el del asm donde importaría si se solaparan (punteros del flujo releídos tras escribirlos, la
 *   copia de un bloque tipo 6 que lee las 4 palabras antes de escribir, el nido que se escribe hacia delante leyendo detrás).
 * - Recortes por la tabla de la consola (lbl_8024DBB8 + 0x80 + v, sin tope: fuera de −0x80…0x17F lee lo que haya, como el lbzx del asm) y
 *   divisores por lbl_8024DDB8[máx − mín] (también sin tope).
 * - Aritmética de la consola: sumas y productos en u32 (mullw), desplazamientos con guest/ppcint.h (slw/sraw por registro: ≥ 32). */
#include "hvqm4/hvqm4_port.h"
#include "guest/ppcint.h"

static inline u8 rd8(u32 a) { return DP(gu8, a)->v; }
static inline void wr8(u32 a, u32 v) { DP(gu8, a)->v = (u8)v; }
static inline u32 rd32(u32 a) { return ((u32)rd8(a) << 24) | ((u32)rd8(a + 1) << 16) | ((u32)rd8(a + 2) << 8) | rd8(a + 3); }
static inline void wr32(u32 a, u32 v) {
    wr8(a, v >> 24);
    wr8(a + 1, v >> 16);
    wr8(a + 2, v >> 8);
    wr8(a + 3, v);
}

/* lbzx de la tabla de recorte: lbl_8024DBB8 + 0x80 + v (v con signo, sin tope) */
static inline u8 recorte(s32 v) { return rd8(GADDR(&lbl_8024DBB8[0]) + 0x80u + (u32)v); }

/* ---- MakeNest (0x801DA314): el nido de 70×38 (o 38×70) con el nibble alto del DC de cada bloque del plano 0 desde (nido_x, nido_y),
 * con espejo y ceros si el plano es más pequeño que el nido. Comparaciones con signo (cmpw) de los u16; los bucles con contador ≤ 0 no
 * entran (cmpwi; ble). `nido_w` se relee donde lo relee el asm (las copias de filas en espejo). */
void MakeNest(HVQM4VideoState* st, u32 nido_x, u32 nido_y) {
    u32 s = GADDR(st);
    s32 bw2 = st->planos[0].bw2, bw = st->planos[0].bw, bh = st->planos[0].bh;
    s32 nw = st->nido_w, nh;
    u32 p = st->planos[0].datos + ((nido_x + nido_y * (u32)bw2) << 1);
    u32 n = s + 0x6261, q;
    s32 hn, hesp, hvac, vn, vesp, vvac, i, j;

    if (bw < nw) {
        hn = bw;
        hesp = nw - bw;
        if (hesp > bw) hesp = bw;
        hvac = nw - (bw + hesp);
    } else {
        hn = nw;
        hvac = 0;
        hesp = 0;
    }
    nh = st->nido_h;
    if (bh < nh) {
        vn = bh;
        vesp = nh - bh;
        if (vesp > bh) vesp = bh;
        vvac = nh - (bh + vesp);
    } else {
        vn = nh;
        vvac = 0;
        vesp = 0;
    }

    for (i = vn; i > 0; i--) {
        q = p;
        for (j = hn; j > 0; j--) {
            wr8(n++, (rd8(q) >> 4) & 0xF);
            q += 2;
        }
        for (j = hesp; j > 0; j--) { /* espejo: hacia atrás desde el último */
            q -= 2;
            wr8(n++, (rd8(q) >> 4) & 0xF);
        }
        for (j = hvac; j > 0; j--) wr8(n++, 0);
        p += (u32)bw2 << 1;
    }

    q = n - st->nido_w; /* espejo vertical: la última fila escrita y hacia arriba */
    for (i = vesp; i > 0; i--) {
        u32 r = q;

        for (j = st->nido_w; j > 0; j--) wr8(n++, rd8(r++));
        q -= st->nido_w;
    }
    for (i = vvac; i > 0; i--)
        for (j = st->nido_w; j > 0; j--) wr8(n++, 0);
}

/* ---- MakeNestMinMax (0x801DA6B4): mínimo y máximo de cada ventana 3×3 del nido (en pasos de 2) en nido_min/nido_max, que leen
 * GetAotBasis/GetAot1. Primero por filas (n[x] frente a n[x+2]) y luego por columnas (fila y frente a y+2), sin signo (cmplw) y con los
 * topes `nido_w − 2`/`nido_h − 2` en u32 releídos en cada vuelta (con nido_w < 2 el bucle no acaba en la ventana, como en la consola).
 * El paso de la fila y+2 (2·nido_w) se lee una vez, antes de la segunda pasada. */
void MakeNestMinMax(HVQM4VideoState* st) {
    u32 s = GADDR(st);
    u32 a = s + 0x6261, mx = s + 0x7729, mn = s + 0x6CC5, y, x, w2;

    for (y = 0; y < st->nido_h; y++) {
        for (x = 0; x < (u32)st->nido_w - 2u; x++) {
            u32 v0 = rd8(a), v2 = rd8(a + 2);

            if (v0 > v2) {
                wr8(mx++, v0);
                wr8(mn++, v2);
            } else {
                wr8(mx++, v2);
                wr8(mn++, v0);
            }
            a++;
        }
        a += 2;
        mx += 2;
        mn += 2;
    }

    w2 = (u32)st->nido_w << 1;
    mx = s + 0x7729;
    mn = s + 0x6CC5;
    for (y = 0; y < (u32)st->nido_h - 2u; y++) {
        u32 mx2 = w2 + mx, mn2 = w2 + mn;

        for (x = 0; x < (u32)st->nido_w - 2u; x++) {
            u32 b = rd8(mx2), c = rd8(mx), d = rd8(mn), e = rd8(mn2);

            if (!(c > b)) wr8(mx, b);
            if (!(d < e)) wr8(mn, e);
            mx++;
            mx2++;
            mn++;
            mn2++;
        }
        mx += 2;
        mn += 2;
    }
}

/* ---- WeightImBlock (0x801DA7CC): bloque 4×4 interpolado desde el DC propio (valor) y los de arriba, abajo, izquierda y derecha
 * (clrlwi 24 de cada uno). Cada muestra = recorte((suma + 4) >> 3) con las sumas en el orden del asm; recorte y escritura de una en una. */
void WeightImBlock(u8* dst, u32 paso, u32 valor, u32 arriba, u32 abajo, u32 izq, u32 der) {
    s32 ar = (u8)arriba, ab = (u8)abajo, iz = (u8)izq, de = (u8)der;
    s32 v2 = (s32)((u8)valor) << 1, c = ((s32)((u8)valor) << 3) + 4;  /* RKO (23/11/26 07:38) — T8.20 (R): nombres propios (ar/ab/iz/de, d_ = resta, s_ = suma); los de antes eran los de Tilka */
    s32 d_v = ar - ab, d_h = iz - de, dvh_s = d_v + d_h, dvh_r = d_v - d_h;
    s32 s_ai = ar + iz - v2, r_ai = ar - iz, r_ad = ar - de, s_ad = ar + de - v2;
    s32 s_bd = ab + de - v2, s_bi = iz + ab - v2, r_bd = ab - de, r_bi = ab - iz;
    u32 d = GADDR(dst);

    wr8(d + 0, recorte(PPC_SRAW(s_ai + (c + dvh_s), 3)));
    wr8(d + 1, recorte(PPC_SRAW(r_ai + (c + dvh_s), 3)));
    wr8(d + 2, recorte(PPC_SRAW(r_ad + (c + dvh_r), 3)));
    wr8(d + 3, recorte(PPC_SRAW(s_ad + (c + dvh_r), 3)));
    d += paso;
    wr8(d + 0, recorte(PPC_SRAW((c + dvh_s) - r_ai, 3)));
    wr8(d + 1, recorte(PPC_SRAW(c - s_bd, 3)));
    wr8(d + 2, recorte(PPC_SRAW(c - s_bi, 3)));
    wr8(d + 3, recorte(PPC_SRAW((c + dvh_r) - r_ad, 3)));
    d += paso;
    wr8(d + 0, recorte(PPC_SRAW((c - dvh_r) - r_bi, 3)));
    wr8(d + 1, recorte(PPC_SRAW(c - s_ad, 3)));
    wr8(d + 2, recorte(PPC_SRAW(c - s_ai, 3)));
    wr8(d + 3, recorte(PPC_SRAW((c - dvh_s) - r_bd, 3)));
    d += paso;
    wr8(d + 0, recorte(PPC_SRAW(s_bi + (c - dvh_r), 3)));
    wr8(d + 1, recorte(PPC_SRAW(r_bi + (c - dvh_r), 3)));
    wr8(d + 2, recorte(PPC_SRAW(r_bd + (c - dvh_s), 3)));
    wr8(d + 3, recorte(PPC_SRAW(s_bd + (c - dvh_s), 3)));
}

/* La hoja de Huffman del lector aot[plano] (decodeHuff en línea en GetAotBasis/GetAot1).
 * RKO (23/11/26 07:39) — T8.20 (R): con hvqm4_huff del contrato (la misma bajada que la copia que había aquí, que era la de dec_bits.c). */
static s32 aot_hoja(u32 s, u32 plano) { return hvqm4_huff(s + 0x6150 + plano * 0x14); }

/* La parte común de GetAotBasis y GetAot1: los 2 bytes de fijo[plano] (ptr++ dos veces, releído tras escribirlo, como el asm), la posición
 * en el nido y los pasos, y el mínimo y el máximo de los 4 rincones de los mapas de MakeNestMinMax. */
typedef struct {
    u32 bits, nido, xs, ys;
    s32 mn, mx;
} AotPos;

static void aot_pos(HVQM4VideoState* st, u32 s, u32 plano, AotPos* ap) {
    u32 f = s + 0x61DC + (plano << 4);
    u32 p0 = rd32(f), nw = st->nido_w, p1, b0, off, xb, yb, o, sx, sy, m;
    u8 apaisado;
    s32 t;

    wr32(f, p0 + 1);
    p1 = rd32(f);
    b0 = rd8(p0);
    wr32(f, p1 + 1);
    apaisado = st->apaisado;
    ap->bits = (b0 << 8) | rd8(p1);
    if (apaisado != 0) {
        off = (ap->bits & 0x3F) + ((ap->bits >> 6) & 0x1F) * nw;
        xb = (ap->bits >> 11) & 1;
        yb = (ap->bits >> 12) & 1;
    } else {
        off = ((ap->bits >> 6) & 0x1F) + (ap->bits & 0x3F) * nw;
        xb = (ap->bits >> 12) & 1;
        yb = (ap->bits >> 11) & 1;
    }
    o = s + off;
    sx = 1u << (xb << 1);
    sy = nw << (yb << 1);

    m = o + 0x6CC5;
    ap->mn = rd8(m);
    t = rd8(m + sx);
    if (t < ap->mn) ap->mn = t;
    t = rd8(m + sy);
    if (t < ap->mn) ap->mn = t;
    t = rd8(m + sy + sx);
    if (t < ap->mn) ap->mn = t;

    m = o + 0x7729;
    ap->mx = rd8(m);
    t = rd8(m + sx);
    if (t > ap->mx) ap->mx = t;
    t = rd8(m + sy);
    if (t > ap->mx) ap->mx = t;
    t = rd8(m + sy + sx);
    if (t > ap->mx) ap->mx = t;

    ap->nido = o + 0x6261;
    ap->xs = 1u << xb;
    ap->ys = nw << yb;
}

/* divisor de lbl_8024DDB8[máx − mín] (lwzx, sin tope) */
static inline s32 aot_inv(const AotPos* ap) { return (s32)rd32(GADDR(&lbl_8024DDB8[0]) + ((u32)(ap->mx - ap->mn) << 2)); }

/* ---- GetAotBasis (0x801DAE1C): una base 4×4 del nido en base[16] y su factor = (suma + hoja + ((bits >> 13) & 3)) · inv, negado con el
 * bit 15; *suma acumula la hoja (stw y se relee, como el asm). La base se copia tras actualizar *suma. */
s32 GetAotBasis(HVQM4VideoState* st, u8 base[16], gs32* suma, u32 plano) {
    u32 s = GADDR(st);
    AotPos ap;
    s32 hoja, r;
    int y, x;

    aot_pos(st, s, plano, &ap);
    hoja = aot_hoja(s, plano);
    suma->v = (s32)((u32)suma->v + (u32)hoja);
    r = (s32)(((u32)suma->v + ((ap.bits >> 13) & 3)) * (u32)aot_inv(&ap));
    if (ap.bits & 0x8000) r = (s32)(0u - (u32)r);
    for (y = 0; y < 4; y++)
        for (x = 0; x < 4; x++) base[y * 4 + x] = rd8(ap.nido + (u32)y * ap.ys + (u32)x * ap.xs);
    return r;
}

/* ---- GetAotSum (0x801DABA4): res[16] = Σ factor·base de `nbases` bases (contador de 8 bits: clrlwi. del asm) y la media (Σ res) >> 4.
 * res se pone a cero de res[15] a res[0], como el asm. */
s32 GetAotSum(HVQM4VideoState* st, gs32 res[16], u32 nbases, u32 plano) {
    gs32 suma;
    u8 base[16];
    u32 total = 0;
    int i;

    suma.v = 0;
    for (i = 15; i >= 0; i--) res[i].v = 0;
    while ((nbases & 0xFF) != 0) {
        u32 f;

        nbases--;
        f = (u32)GetAotBasis(st, base, &suma, plano);
        for (i = 0; i < 16; i++) res[i].v = (s32)((u32)res[i].v + f * base[i]);
    }
    for (i = 0; i < 16; i++) total += (u32)res[i].v;
    return PPC_SRAW((s32)total, 4);
}

/* ---- GetAot1 (0x801DB0BC): el caso de una sola base (tipo 1): res[i] = factor·base[i] con factor = (hoja + ((bits >> 13) & 3)) · inv
 * (negado con el bit 15), lectura y escritura de una en una, y la media (Σ res) >> 4. */
s32 GetAot1(HVQM4VideoState* st, gs32 res[16], u32 plano) {
    u32 s = GADDR(st), total = 0, f;
    AotPos ap;
    int y, x;

    aot_pos(st, s, plano, &ap);
    f = ((u32)aot_hoja(s, plano) + ((ap.bits >> 13) & 3)) * (u32)aot_inv(&ap);
    if (ap.bits & 0x8000) f = 0u - f;
    for (y = 0; y < 4; y++) {
        for (x = 0; x < 4; x++) {
            u32 v = f * rd8(ap.nido + (u32)y * ap.ys + (u32)x * ap.xs);

            res[y * 4 + x].v = (s32)v;
            total += v;
        }
    }
    return PPC_SRAW((s32)total, 4);
}

/* ---- IntraAotBlock (0x801DA97C): bloque 4×4 de un fotograma I. Tipo 6 (clrlwi 24): 16 bytes sin comprimir de fijo[plano] (lee las 4
 * palabras y luego escribe las filas; ptr += 16 al final). Si no: res por GetAot1 (tipo 1) o GetAotSum (tipo bases), y cada muestra =
 * recorte((res + (valor << aot_shift) − media) >> aot_shift) (slw/sraw: aot_shift se lee antes de las bases). */
void IntraAotBlock(HVQM4VideoState* st, u8* dst, u32 paso, u32 valor, u32 tipo, u32 plano) {
    u32 s = GADDR(st), d = GADDR(dst), sh, delta;
    gs32 res[16];
    int y, x;

    tipo &= 0xFF;
    if (tipo == 6) {
        u32 f = s + 0x61DC + (plano << 4);
        u32 p = rd32(f);
        u32 w4 = rd32(p + 4), w8 = rd32(p + 8), wc = rd32(p + 0xC), w0 = rd32(p);

        wr32(d, w0);
        wr32(d + paso, w4);
        wr32(d + paso + paso, w8);
        wr32(d + paso + paso + paso, wc);
        wr32(f, p + 0x10);
        return;
    }
    sh = st->aot_shift;
    delta = PPC_SLW(valor & 0xFF, sh);
    if (tipo == 1)
        delta -= (u32)GetAot1(st, res, plano);
    else
        delta -= (u32)GetAotSum(st, res, tipo, plano);
    for (y = 0; y < 4; y++) {
        for (x = 0; x < 4; x++) wr8(d + x, recorte(PPC_SRAW((s32)((u32)res[y * 4 + x].v + delta), sh)));
        d += paso;
    }
}
