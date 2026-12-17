/* RKO (23/11/26 10:23) — T8.21 (B): C del port de los AOT y los bloques con movimiento de los fotogramas P/B del decodificador HVQM4 de Hudson
 * (hvqm4/dec/hvqm4dec.c del DOL, 0x801DBE9C-0x801DD0B8): PrediAotBlock, GetMCAotSum, GetMCAotBasis, GetMCAot1, MCBlockDecMCNest y
 * MCBlockDecDCNest. Contrato: port/include/hvqm4/hvqm4_port.h. ESCRITO DESDE EL ASM DEL DOL (build/G4NJDA/asm/hvqm4/dec/hvqm4dec.s);
 * Tilka/hvqm4 solo leído para entender (nada copiado).
 *
 * - Todo en la RAM de consola (decisión 16), con el estilo de dec_aot.c (T8.20): el VideoState, el mapa de bloques, las imágenes y los
 *   flujos se leen y escriben por su dirección de consola en 32 bits (u32, con la vuelta de la consola), y DP los comprueba contra la
 *   ventana. Solo las locales de la consola (res[16], base[16], suma, el bloque de 4×4 de la compensación y sus diferencias) viven en la
 *   pila del C y se tocan por el puntero del host (también el bloque que llenan las _MotionComp de A en PrediAotBlock), igual que mc[3]:
 *   el HVQM4MCPlane es una local de BpicPlaneDec (pila del host en scon4-core video comprobar y en ppcdiff), así que sus campos se leen
 *   por el puntero del host (mc[pl].bloque/dst/ref, big-endian por DISC_STRUCT) y nunca con GADDR.
 * - Lecturas de 16/32 bits byte a byte (el asm admite direcciones sin alinear: las palabras de los bloques tipo 6 y los punteros fijo[]).
 * - El orden de lecturas y escrituras es el del asm donde importaría si se solaparan: fijo[].ptr releído tras escribirlo, la base escrita
 *   antes de sumar la hoja a *suma (al revés que GetAotBasis), *suma escrita y releída, res[] releído al sumar, las 4 palabras del tipo 6
 *   antes de escribir, el destino y el mapa releídos en cada bloque.
 * - Recortes por la tabla de la consola (lbl_8024DBB8 + 0x80 + v, sin tope, como el lbzx del asm); divisores por lbl_8024DDB8 (las bases)
 *   y lbl_8024DDF8 (la ganancia del residuo de PrediAotBlock), también sin tope.
 * - Aritmética de la consola: sumas y productos en u32 (mullw), desplazamientos por registro con guest/ppcint.h (slw/sraw: ≥ 32). */
#include "hvqm4/hvqm4_port.h"
#include "guest/ppcint.h"

static inline u8 rd8(u32 a) { return DP(gu8, a)->v; }
static inline void wr8(u32 a, u32 v) { DP(gu8, a)->v = (u8)v; }
static inline u32 rd16(u32 a) { return ((u32)rd8(a) << 8) | rd8(a + 1); }
static inline u32 rd32(u32 a) { return ((u32)rd8(a) << 24) | ((u32)rd8(a + 1) << 16) | ((u32)rd8(a + 2) << 8) | rd8(a + 3); }
static inline void wr32(u32 a, u32 v) {
    wr8(a, v >> 24);
    wr8(a + 1, v >> 16);
    wr8(a + 2, v >> 8);
    wr8(a + 3, v);
}

/* lbzx de la tabla de recorte: lbl_8024DBB8 + 0x80 + v (v con signo, sin tope) */
static inline u8 recorte(u32 v) { return rd8(GADDR(&lbl_8024DBB8[0]) + 0x80u + v); }

/* ---- GetMCAotBasis (0x801DC7BC): una base 4×4 tomada de la imagen de referencia (nibble alto de cada muestra) en base[16], con su
 * mínimo y su máximo, y su factor = (*suma + hoja + ((bits >> 13) & 3)) · lbl_8024DDB8[máx − mín], negado con el bit 15. Los 2 bytes
 * de fijo[plano] dan la posición (6 + 5 bits) y los pasos (bits 11 y 12) como en GetAotBasis, pero sobre `nido` (una dirección de la
 * imagen, con su paso) en vez del nido de 70×38. La base se escribe muestra a muestra al leerla; luego la hoja de aot[plano] se suma a
 * *suma (stw, y se relee para el factor). */
s32 GetMCAotBasis(HVQM4VideoState* st, u8 base[16], gs32* suma, const u8* nido, u32 paso_nido, u32 plano) {
    u32 s = GADDR(st), f = s + 0x61DC + (plano << 4);
    u32 p0, p1, b0, bits, a, xs, ys, r;
    s32 mn, mx, hoja;
    int y, x;

    p0 = rd32(f);
    wr32(f, p0 + 1);
    p1 = rd32(f);
    b0 = rd8(p0);
    wr32(f, p1 + 1);
    if (st->apaisado != 0) {
        bits = rd8(p1) | (b0 << 8);
        a = ((bits >> 6) & 0x1F) * paso_nido + GADDR(nido) + (bits & 0x3F);
        xs = 1u << ((bits >> 11) & 1);
        ys = paso_nido << ((bits >> 12) & 1);
    } else {
        bits = rd8(p1) | (b0 << 8);
        a = (bits & 0x3F) * paso_nido + GADDR(nido) + ((bits >> 6) & 0x1F);
        xs = 1u << ((bits >> 12) & 1);
        ys = paso_nido << ((bits >> 11) & 1);
    }

    mn = mx = 0;
    for (y = 0; y < 4; y++) {
        for (x = 0; x < 4; x++) {
            s32 v = (rd8(a + (u32)x * xs) >> 4) & 0xF;

            base[y * 4 + x] = (u8)v;
            if (y == 0 && x == 0) {
                mn = mx = v;
            } else if (v > mx) {
                mx = v;
            } else if (v < mn) {
                mn = v;
            }
        }
        a += ys;
    }

    hoja = hvqm4_huff(s + 0x6150 + plano * 0x14);
    suma->v = (s32)((u32)suma->v + (u32)hoja);
    r = ((u32)suma->v + ((bits >> 13) & 3)) * rd32(GADDR(&lbl_8024DDB8[0]) + ((u32)(mx - mn) << 2));
    if (bits & 0x8000) r = 0u - r;
    return (s32)r;
}

/* ---- GetMCAotSum (0x801DC544): res[16] = Σ factor·base de `nbases` bases (contador de 8 bits: clrlwi. del asm; *suma acumula entre
 * bases) y la media (Σ res) >> 4. res se pone a cero de res[15] a res[0] y se lee de la memoria en cada suma, como el asm. */
s32 GetMCAotSum(HVQM4VideoState* st, gs32 res[16], u32 nbases, const u8* nido, u32 paso_nido, u32 plano) {
    gs32 suma;
    u8 base[16];
    u32 total;
    int i;

    suma.v = 0;
    for (i = 15; i >= 0; i--) res[i].v = 0;
    while ((nbases & 0xFF) != 0) {
        u32 f;

        nbases--;
        f = (u32)GetMCAotBasis(st, base, &suma, nido, paso_nido, plano);
        for (i = 0; i < 16; i++) res[i].v = (s32)((u32)res[i].v + f * base[i]);
    }
    total = 0;
    for (i = 1; i < 16; i++) total += (u32)res[i].v;
    total = (u32)res[0].v + total;
    return PPC_SRAW((s32)total, 4);
}

/* ---- GetMCAot1 (0x801DCBB8): una sola base (*suma empieza en 0): res[i] = factor·base[i] y la media (Σ res) >> 4, con res releído. */
s32 GetMCAot1(HVQM4VideoState* st, gs32 res[16], const u8* nido, u32 paso_nido, u32 plano) {
    gs32 suma;
    u8 base[16];
    u32 f, total;
    int i;

    suma.v = 0;
    f = (u32)GetMCAotBasis(st, base, &suma, nido, paso_nido, plano);
    for (i = 0; i < 16; i++) res[i].v = (s32)(f * base[i]);
    total = 0;
    for (i = 1; i < 16; i++) total += (u32)res[i].v;
    total = (u32)res[0].v + total;
    return PPC_SRAW((s32)total, 4);
}

/* La compensación de movimiento de un bloque 4×4 (las _MotionComp de A): medio_y elige la vertical y medio_x la horizontal (cmpwi: los
 * 32 bits), como en PrediAotBlock y MCBlockDecMCNest. */
static void mc_bloque(u8* dst, u32 paso_dst, const u8* ref, u32 paso_ref, u32 medio_x, u32 medio_y) {
    if (medio_y != 0) {
        if (medio_x != 0)
            _MotionComp_11(dst, paso_dst, ref, paso_ref);
        else
            _MotionComp_01(dst, paso_dst, ref, paso_ref);
    } else {
        if (medio_x != 0)
            _MotionComp_10(dst, paso_dst, ref, paso_ref);
        else
            _MotionComp_00(dst, paso_dst, ref, paso_ref);
    }
}

/* La suma de dos DC del lector dcv[plano] (decodeHuff en línea): hojas acumuladas mientras la hoja caiga en [−∞, mín] o [máx, ∞)
 * (cmpw: el valor de escape vuelve a leer y se suma). */
static u32 dc_escape(u32 bt, s32 dmin, s32 dmax) {
    u32 acc = 0;
    s32 v;

    do {
        v = hvqm4_huff(bt);
        acc += (u32)v;
    } while (dmin >= v || v >= dmax);
    return acc;
}

/* ---- PrediAotBlock (0x801DBE9C): bloque 4×4 de un P/B con residuo AOT sobre la predicción por movimiento. tipo − 1 bases (clrlwi 24
 * == 1: GetMCAot1; si no, GetMCAotSum con tipo − 1 entero, que lo trunca a 8 bits) sacadas de `nido` (la referencia en el vector, de
 * MCBlockDecMCNest); la predicción b = _MotionComp(ref) en una local de 4×4 (paso 4); d = b − media(b) (redondeada: + 8 >> 4) con su
 * mínimo y máximo; dos DC con escape del lector dcv[plano]: el primero da el desplazamiento ((dc1 >> dc_shift_pb) << aot_shift) − media
 * de las bases y el segundo la ganancia (dc2 >> dc_shift_pb)·lbl_8024DDF8[máx − mín]; res += desplazamiento + ganancia·d, y cada
 * muestra = recorte(b + (res >> aot_shift)). aot_shift se lee una vez al principio; dc_max/dc_min y dc_shift_pb, donde los relee el asm. */
void PrediAotBlock(HVQM4VideoState* st, u8* dst, const u8* ref, u32 paso, u32 tipo, const u8* nido, u32 paso_nido, u32 plano,
                   u32 medio_x, u32 medio_y) {
    u32 s = GADDR(st), d = GADDR(dst), bt, sh, acc, desp, gan, media_b;
    gs32 res[16];
    u8 b[16];
    s32 dif[16], media, mn, mx;
    int i, y, x;

    tipo -= 1;
    if ((tipo & 0xFF) == 1)
        media = GetMCAot1(st, res, nido, paso_nido, plano);
    else
        media = GetMCAotSum(st, res, tipo, nido, paso_nido, plano);
    mc_bloque(b, 4, ref, paso, medio_x, medio_y);

    media_b = 8;
    for (i = 1; i < 16; i++) media_b += b[i];
    media_b = PPC_SRAW(b[0] + media_b, 4);
    mn = mx = dif[0] = (s32)(b[0] - media_b);
    for (i = 1; i < 16; i++) {
        dif[i] = (s32)(b[i] - media_b);
        if (dif[i] < mn)
            mn = dif[i];
        else if (dif[i] > mx)
            mx = dif[i];
    }

    bt = s + 0x60D8 + plano * 0x14;
    sh = st->aot_shift;
    acc = dc_escape(bt, st->dc_min, st->dc_max);
    desp = PPC_SLW(PPC_SRAW(acc, st->dc_shift_pb), sh) - (u32)media;
    acc = dc_escape(bt, st->dc_min, st->dc_max);
    gan = PPC_SRAW(acc, st->dc_shift_pb);
    gan = rd32(GADDR(&lbl_8024DDF8[0]) + ((u32)(mx - mn) << 2)) * gan;
    for (i = 0; i < 16; i++) res[i].v = (s32)(desp + (gan * (u32)dif[i] + (u32)res[i].v));

    for (y = 0; y < 4; y++) {
        for (x = 0; x < 4; x++) wr8(d + x, recorte(b[y * 4 + x] + (u32)PPC_SRAW(res[y * 4 + x].v, sh)));
        d += paso;
    }
}

/* ---- MCBlockDecMCNest (0x801DCD34): un macrobloque con vector (x, y en medias muestras de luma) de los 3 planos. El nido de las bases
 * es la referencia de luma en el vector menos 16 filas y 32 muestras (apaisado) o 32 filas y 16 muestras (vertical), con el paso de
 * luma. Por plano, el vector se escala con sraw por dx/dy (su bit 0 = media muestra) y cada bloque 4×4 del macrobloque (pbn, con
 * mcb_off/pb_off) según el bajo nibble de su tipo: 6 = 16 bytes sin comprimir de fijo[plano] (4 palabras leídas y luego escritas),
 * 0 = solo compensación, otro = PrediAotBlock. El mapa (mc.bloque) y el destino (mc.dst) se releen en cada bloque, como el asm. */
void MCBlockDecMCNest(HVQM4VideoState* st, HVQM4MCPlane* mc, u32 x, u32 y) {
    u32 s = GADDR(st), nido;
    int pl, i;

    if (st->apaisado != 0)
        nido = (u32)PPC_SRAW(x, 1) + mc->ref + ((u32)PPC_SRAW(y, 1) - 0x10) * st->planos[0].ancho - 0x20;
    else
        nido = (u32)PPC_SRAW(x, 1) + mc->ref + ((u32)PPC_SRAW(y, 1) - 0x20) * st->planos[0].ancho - 0x10;

    for (pl = 0; pl < 3; pl++) {
        u32 de = s + (u32)pl * 0x38, fj = s + 0x61DC + ((u32)pl << 4);
        HVQM4MCPlane* mp = &mc[pl];
        u32 vx = PPC_SRAW(x, rd8(de + 0x30)), vy = PPC_SRAW(y, rd8(de + 0x31)), ancho = rd16(de + 0x28);
        u32 ref = mp->ref, mx_ = vx & 1, my_ = vy & 1, org;
        s32 n = rd8(de + 0x34);

        org = (u32)PPC_SRAW(vy, 1) * ancho + ref + (u32)PPC_SRAW(vx, 1);
        for (i = 0; i < n; i++) {
            u32 off = rd16(de + 0x10 + (u32)i * 2), pbo = rd32(de + 0x18 + (u32)i * 4);
            u32 tipo = rd8(mp->bloque + (off << 1) + 1) & 0xF, d = mp->dst + pbo;

            if (tipo == 6) {
                u32 p = rd32(fj), paso = rd16(de + 0x28);
                u32 w4 = rd32(p + 4), w8 = rd32(p + 8), wc = rd32(p + 0xC), w0 = rd32(p);

                wr32(d, w0);
                wr32(d + paso, w4);
                wr32(d + paso + paso, w8);
                wr32(d + paso + paso + paso, wc);
                wr32(fj, p + 0x10);
            } else if (tipo == 0) {
                u32 paso = rd16(de + 0x28);

                mc_bloque(DP(u8, d), paso, DP(u8, org + pbo), paso, mx_, my_);
            } else {
                PrediAotBlock(st, DP(u8, d), DP(u8, org + pbo), rd16(de + 0x28), tipo, DP(u8, nido), st->planos[0].ancho, (u32)pl, mx_,
                              my_);
            }
        }
    }
}

/* ---- MCBlockDecDCNest (0x801DCF3C): un macrobloque sin vector (intra) de los 3 planos. Cada bloque 4×4 según el bajo nibble de su
 * tipo: 0 = WeightImBlock con los DC de arriba, abajo, izquierda y derecha (el vecino con tipo & 0x77 ≠ 0 pone el DC propio), 8 = DC
 * plano (escrito de derecha a izquierda, fila a fila), otro = IntraAotBlock. El mapa, bw2, pbn y el paso se leen una vez por plano;
 * mcb_off, pb_off y el destino (mc.dst), en cada bloque. */
void MCBlockDecDCNest(HVQM4VideoState* st, HVQM4MCPlane* mc) {
    u32 s = GADDR(st);
    int pl, i, y;

    for (pl = 0; pl < 3; pl++) {
        u32 de = s + (u32)pl * 0x38;
        HVQM4MCPlane* mp = &mc[pl];
        u32 mapa = mp->bloque, bw2 = rd16(de + 0xC), paso = rd16(de + 0x28);
        s32 n = rd8(de + 0x34);

        for (i = 0; i < n; i++) {
            u32 off = rd16(de + 0x10 + (u32)i * 2), pbo = rd32(de + 0x18 + (u32)i * 4);
            u32 a = mapa + (off << 1), d = mp->dst + pbo;
            u32 tipo = rd8(a + 1), valor = rd8(a);

            if ((tipo & 0xF) == 0) {
                u32 v, ar, ab, iz, de_;

                v = mapa + ((off - bw2) << 1);
                ar = (rd8(v + 1) & 0x77) ? valor : rd8(v);
                iz = (rd8(a - 1) & 0x77) ? valor : rd8(a - 2);
                de_ = (rd8(a + 3) & 0x77) ? valor : rd8(a + 2);
                v = mapa + ((off + bw2) << 1);
                ab = (rd8(v + 1) & 0x77) ? valor : rd8(v);
                WeightImBlock(DP(u8, d), paso, valor, ar, ab, iz, de_);
            } else if ((tipo & 0xF) == 8) {
                u32 q = d;

                for (y = 0; y < 4; y++) {
                    wr8(q + 3, valor);
                    wr8(q + 2, valor);
                    wr8(q + 1, valor);
                    wr8(q + 0, valor);
                    q += paso;
                }
            } else {
                IntraAotBlock(st, DP(u8, d), paso, valor, tipo & 0xF, (u32)pl);
            }
        }
    }
}
