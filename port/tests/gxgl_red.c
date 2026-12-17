/* RKO (02/12/26 21:56) — T9.10c (B): gxgl_red, la RED DE LA TRADUCCIÓN DE ESTADO de T9.10c (build/t910c/REGLAS.md, «Oráculo independiente»): la de A
 * (gxgl_traducir de port/src/gfx/gxgl.h, sin GL) frente a la de B (gxgl_ref_traducir, port/tests/gxgl_ref.c, desde los registros crudos)
 * dibujo a dibujo en las .dff; además el CENSO del estado de PE (modos de mezcla, operaciones lógicas, alfa de destino, Z, cull, scissor,
 * copias del EFB) y las CLASES de cada dibujo para el SSIM por zonas (tools/verify/gxgl_ssim.py).
 *
 *   gxgl_red [--clases DIR] [--alto H] [--difs K] [--lista FICH] FICHERO.dff…
 *
 * Recorre cada .dff como gxtev_red (registro inicial + FIFO de estado DFF_ESTADO_TLUT como un frame más; cada frame con dff_repro_frame_entero),
 * pero con gxdec a secas (sin gxestado: independiente de A). Dos pasadas por .dff: la 1.ª reúne las direcciones de destino de las copias del EFB
 * a textura (BP 0x52 bit 14 = 0, destino BP 0x4B); la 2.ª traduce, cuenta, clasifica y compara.
 * Numeración de dibujos: cada GXDEC_DIBUJO del frame (FIFO y DL en línea) desde 0, incluidos los de n = 0 (la de gxdec = GxPaqDibujo.num).
 * CLASES (desde los registros crudos; una por dibujo): C = lee un destino de copia del EFB (alguno de sus mapas del TEV o de las indirectas
 * activas apunta a una dirección que alguna copia a textura de la .dff escribe) · H = proyección ortográfica (HUD, 2D, fundidos) · P = perspectiva
 * con PNMTXIDX en el VCD (modelos con piel: personajes, como el censo de T9.0) · E = el resto (escenario). Con --clases DIR: DIR/<id>.clases
 * (TSV frame, dibujo, n, clase, n.º entre los de la FIFO —el de dffview --quitar-dibujos— o −1 dentro de una DL) e <id> = la ruta sin «build/», «/» → «_» y sin .dff (como build/t910c/b/refs.sh).
 * Comparación (con -DGXGL_RED_CON_A y gxgl.h): (1) mezcla por su EFECTO: las dos configuraciones (eq, factores separados, salida del sombreador,
 * alfa constante, máscara) evaluadas con gxgl_ref_mezclar en 256 esquinas (cada canal de s y d en 0/255) + 256 pares al azar: iguales byte a
 * byte (memo por combinación); los dibujos en modo lógico se cuentan aparte por operación (las tablas pueden diferir y se dice en qué);
 * (2) Z: test, función y escritura canónicos, cerca/lejos iguales en float (A los guarda en float); (3) el giro descartado en el EFB; (4) scissor recortado al EFB; (5) viewport
 * (px del EFB) a 1e-3; (6) proyección: 6 puntos de vista por dibujo por GX (gxgl_ref_proyectar) y por u_proy de A con glViewport(0,0,640,H) y
 * glDepthRangef(z_cerca, z_lejos): px a 1e-3 y z a 1e-6. Salida TSV por .dff y TOTAL; la primera diferencia de cada clase por stderr.
 * Código: 0 todo igual; 1 alguna diferencia; 77 sin .dff. */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dff.h"
#include "gxdec.h"
#include "gxgl_ref.h"
#ifdef GXGL_RED_CON_A
#include "gxgl.h"
#endif


/* ---- censo ---- */
typedef struct Censo {
    uint64_t frames, dibujos, dib_vacios, vertices;
    uint64_t modo[4], logica[16], raro_c0;            /* raro: bit 0 y bit 1 a la vez, o bit 11 sin bit 0 */
    uint64_t fmt[8], dstalfa_fmt0, dstalfa_fmt1;      /* factores DSTALPHA con formato sin alfa / con alfa */
    uint64_t alfa_cte, alfa_cte_escribe, alfa_cte_srcalfa; /* cmode1 bit 8; …con alfa escrito; …y factor SRC_ALPHA en la mezcla */
    uint64_t z_sin_test_esc, z_antes, z_antes_descarta, dither;
    uint64_t cull[4], sc_off, sc_fuera, vp_sy_pos, ortho;
    uint64_t copias_tex, copias_xfb, copias_borra, copias_medio; /* medio: con dibujos detrás en el mismo frame */
    uint64_t clase[4];                                 /* C H P E */
    uint64_t fact[8][8];                               /* mezcla: origen × destino de GX */
    /* comparación */
    uint64_t cmp, d_mezcla, d_logica[16], d_mask, d_z, d_cull, d_sc, d_vp, d_proy, sondas, d_dstalfa;
} Censo;
static Censo C, T;
static const char* g_dff;
static int g_difs = 3, g_vistas[8];
static uint32_t g_alto = 528;
static FILE* g_clases;

/* destinos de copia a textura de la .dff (1.ª pasada) */
static uint32_t* g_dest;
static uint32_t g_ndest, g_capdest;
static int es_dest(uint32_t dir) {
    for (uint32_t i = 0; i < g_ndest; i++)
        if (g_dest[i] == dir) return 1;
    return 0;
}
static void add_dest(uint32_t dir) {
    if (es_dest(dir)) return;
    if (g_ndest == g_capdest) g_dest = (uint32_t*)realloc(g_dest, (g_capdest = g_capdest ? 2u * g_capdest : 16u) * sizeof *g_dest);
    g_dest[g_ndest++] = dir;
}

/* ---- el frame en curso ---- */
static int g_pasada;
static uint32_t g_frame, g_ndib, g_ndib0, g_dib_tras_copia;
static uint8_t g_copia_pend;

/* mapas que lee el dibujo: órdenes del TEV (BP 0x28-0x2F: par = bits 0-2 mapa, 6 activo; impar = 12-14, 18) en las etapas activas (genMode
 * 10-13 + 1) y las indirectas activas (genMode 16-18; BP 0x27 iref: mapa 6i..6i+2). Dirección física de un mapa: image3 (BP 0x94-0x97, 0xB4-0xB7)
 * & 0x1FFFFF << 5 (GXInitTexObj / GXLoadTexObj: 21 bits de dirección >> 5). */
static uint32_t dir_mapa(const GxRegFile* r, unsigned m) {
    const unsigned reg = m < 4 ? 0x94u + m : 0xB4u + (m - 4u);
    return (r->bp[reg] & 0x1FFFFFu) << 5;
}
static int lee_copia(const GxRegFile* r) {
    const unsigned etapas = ((r->bp[0x00] >> 10) & 15u) + 1u, ind = (r->bp[0x00] >> 16) & 7u;
    if (g_ndest == 0) return 0;
    for (unsigned e = 0; e < etapas; e++) {
        const uint32_t o = r->bp[0x28u + e / 2u] >> (e & 1u ? 12 : 0);
        if (((o >> 6) & 1u) && es_dest(dir_mapa(r, o & 7u))) return 1;
    }
    for (unsigned i = 0; i < ind; i++)
        if (es_dest(dir_mapa(r, (r->bp[0x27] >> (6u * i)) & 7u))) return 1;
    return 0;
}
/* el alpha compare (BP 0xF3: comp0 16-18, comp1 19-21, op 22-23 AND OR XOR XNOR) ¿puede descartar? (no, si pasa siempre) */
static int puede_descartar(const GxRegFile* r) {
    const uint32_t a = r->bp[0xF3];
    const unsigned c0 = (a >> 16) & 7u, c1 = (a >> 19) & 7u, op = (a >> 22) & 3u;
    const int s0 = c0 == 7 ? 1 : c0 == 0 ? 0 : -1, s1 = c1 == 7 ? 1 : c1 == 0 ? 0 : -1; /* 1 siempre, 0 nunca, −1 depende */
    switch (op) {
    case 0: return !(s0 == 1 && s1 == 1);
    case 1: return !(s0 == 1 || s1 == 1);
    case 2: return !((s0 == 1 && s1 == 0) || (s0 == 0 && s1 == 1));
    default: return !((s0 == 1 && s1 == 1) || (s0 == 0 && s1 == 0));
    }
}

#ifdef GXGL_RED_CON_A
/* ---- comparación con A ---- */
static uint64_t g_s = 0x2545F4914F6CDD1Dull;
static uint32_t az(void) {
    g_s = g_s * 6364136223846793005ull + 1442695040888963407ull;
    return (uint32_t)(g_s >> 33);
}
typedef struct MemoMezcla {
    uint8_t clave[40];
    uint8_t igual;
} MemoMezcla;
static MemoMezcla* g_memo;
static uint32_t g_nmemo, g_capmemo;

static void primera(int clase, const char* que, const GxRegFile* r, const char* detalle) {
    char t[512];
    if (g_vistas[clase]++ >= g_difs) return;
    gxgl_ref_texto(r, t, sizeof t);
    fprintf(stderr, "DIF %s %s f%u d%u: %s | %s\n", g_dff, que, (unsigned)g_frame, (unsigned)g_ndib, detalle, t);
}

static double R01(double v) { return v < 0.0 ? 0.0 : v > 1.0 ? 1.0 : v; }

static int mezcla_igual(const GxGlRef* b, const GxGlEstado* a) {
    uint8_t k[40];
    uint32_t i;
    int igual = 1;
    memset(k, 0, sizeof k);
    memcpy(k + 0, &b->eq_rgb, 2), memcpy(k + 2, &b->eq_a, 2), memcpy(k + 4, &b->src_rgb, 2), memcpy(k + 6, &b->dst_rgb, 2);
    memcpy(k + 8, &b->src_a, 2), memcpy(k + 10, &b->dst_a, 2), k[12] = b->blend, k[13] = b->salida, k[14] = b->alfa_cte;
    memcpy(k + 15, b->mask, 4);
    {
        const uint16_t v[6] = {(uint16_t)a->eq_rgb, (uint16_t)a->eq_a, (uint16_t)a->src_rgb, (uint16_t)a->dst_rgb, (uint16_t)a->src_a,
                               (uint16_t)a->dst_a};
        memcpy(k + 19, v, 12);
    }
    k[31] = (uint8_t)a->blend, k[32] = (uint8_t)a->salida, k[33] = b->alfa_cte;
    for (i = 0; i < 4; i++) k[34 + i] = (uint8_t)a->mask[i];
    for (i = 0; i < g_nmemo; i++)
        if (!memcmp(g_memo[i].clave, k, sizeof k)) return g_memo[i].igual;
    for (i = 0; i < 512 && igual; i++) {
        uint8_t s[4], d[4], ob[4], oa[4], ma[4];
        for (int c = 0; c < 4; c++) {
            if (i < 256)
                s[c] = (i >> c) & 1u ? 255 : 0, d[c] = (i >> (c + 4)) & 1u ? 255 : 0;
            else
                s[c] = (uint8_t)az(), d[c] = (uint8_t)az();
            ma[c] = (uint8_t)a->mask[c];
        }
        gxgl_ref_mezclar(b->blend, b->eq_rgb, b->eq_a, b->src_rgb, b->dst_rgb, b->src_a, b->dst_a, b->salida, b->alfa_cte, b->mask, s, d, ob);
        gxgl_ref_mezclar((uint8_t)a->blend, (uint16_t)a->eq_rgb, (uint16_t)a->eq_a, (uint16_t)a->src_rgb, (uint16_t)a->dst_rgb,
                         (uint16_t)a->src_a, (uint16_t)a->dst_a,
                         (uint8_t)(a->salida & 0x10u ? (a->salida & ~0x10u) | GXGLR_SAL_ALFA_FRAG : a->salida), b->alfa_cte, ma, s, d, oa);
        if (memcmp(ob, oa, 4)) igual = 0;
    }
    if (g_nmemo == g_capmemo) g_memo = (MemoMezcla*)realloc(g_memo, (g_capmemo = g_capmemo ? 2u * g_capmemo : 64u) * sizeof *g_memo);
    memcpy(g_memo[g_nmemo].clave, k, sizeof k), g_memo[g_nmemo++].igual = (uint8_t)igual;
    return igual;
}

static void comparar(const GxRegFile* r, const GxGlRef* b) {
    GxGlEstado a;
    char det[256];
    unsigned culla;
    memset(&a, 0, sizeof a);
    gxgl_traducir(r, 640u, g_alto, &a);
    C.cmp++;
    if (!mezcla_igual(b, &a)) {
        if (b->modo == 3)
            C.d_logica[b->op]++;
        else if ((b->salida & GXGLR_SAL_ALFA_CTE) && b->mask[3] &&
                 (b->src_rgb == GXGLR_SRC_ALPHA || b->src_rgb == GXGLR_ONE_MINUS_SRC_ALPHA || b->dst_rgb == GXGLR_SRC_ALPHA ||
                  b->dst_rgb == GXGLR_ONE_MINUS_SRC_ALPHA))
            C.d_dstalfa++; /* conocida: alfa de destino + factor de alfa de origen (GXGL_M_DSTALFA_MEZCLA de A; 0 en el juego) */
        else {
            C.d_mezcla++;
            snprintf(det, sizeof det, "B blend=%u eq=%x/%x f=%x,%x/%x,%x sal=%x | A blend=%u eq=%x/%x f=%x,%x/%x,%x sal=%x", b->blend, b->eq_rgb,
                     b->eq_a, b->src_rgb, b->dst_rgb, b->src_a, b->dst_a, b->salida, (unsigned)a.blend, (unsigned)a.eq_rgb,
                     (unsigned)a.eq_a, (unsigned)a.src_rgb, (unsigned)a.dst_rgb, (unsigned)a.src_a, (unsigned)a.dst_a, (unsigned)a.salida);
            primera(0, "mezcla", r, det);
        }
    }
    if (memcmp(b->mask, (uint8_t[4]){(uint8_t)a.mask[0], (uint8_t)a.mask[1], (uint8_t)a.mask[2], (uint8_t)a.mask[3]}, 4)) {
        C.d_mask++;
        snprintf(det, sizeof det, "B %u%u%u%u A %u%u%u%u", b->mask[0], b->mask[1], b->mask[2], b->mask[3], (unsigned)a.mask[0],
                 (unsigned)a.mask[1], (unsigned)a.mask[2], (unsigned)a.mask[3]);
        primera(1, "mascara", r, det);
    }
    {
        const unsigned at = a.z_test ? 1u : 0u, af = at ? (unsigned)a.z_func : GXGLR_ALWAYS, ae = at && a.z_escribe;
        if (at != b->z_test || af != b->z_func || ae != b->z_esc || (float)R01(b->z_cerca) != a.z_cerca || (float)R01(b->z_lejos) != a.z_lejos) {
            /* glDepthRangef recorta a [0, 1] (oz = 16777216 da 1,00000006) y A guarda float: B recortado y redondeado a float */
            C.d_z++;
            snprintf(det, sizeof det, "B t%u f%x e%u %.9g..%.9g A t%u f%x e%u %.9g..%.9g", b->z_test, b->z_func, b->z_esc, b->z_cerca, b->z_lejos,
                     at, af, ae, (double)a.z_cerca, (double)a.z_lejos);
            primera(2, "z", r, det);
        }
    }
    /* A: glFrontFace(GL_CW) fijo (gxgl.h desde las 22:12) y la y de GL hacia arriba (la del EFB hacia abajo: el giro se invierte) → GL_BACK
     * descarta las antihorarias de GL = las HORARIAS del EFB; GL_FRONT, las antihorarias del EFB */
    culla = !a.cull ? GXGLR_CULL_NADA : a.cara == GXGLR_BACK ? GXGLR_CULL_CW : a.cara == GXGLR_FRONT ? GXGLR_CULL_CCW : GXGLR_CULL_TODO;
    if (culla != b->cull) {
        C.d_cull++;
        snprintf(det, sizeof det, "B %u (hw %u) A cull=%u cara=%x", b->cull, b->cull_hw, (unsigned)a.cull, (unsigned)a.cara);
        primera(3, "cull", r, det);
    }
    {
        /* scissor de A en GL (fila 0 abajo) → EFB; los dos recortados al EFB */
        const int32_t W = 640, H = (int32_t)g_alto;
        int32_t ax0 = a.sc_x, ax1 = a.sc_x + a.sc_w, ay0 = H - (a.sc_y + a.sc_h), ay1 = H - a.sc_y;
        int32_t bx0 = b->sc_x0, bx1 = b->sc_x1, by0 = b->sc_y0, by1 = b->sc_y1;
#define RC(v, lo, hi) ((v) < (lo) ? (lo) : (v) > (hi) ? (hi) : (v))
        ax0 = RC(ax0, 0, W), ax1 = RC(ax1, 0, W), ay0 = RC(ay0, 0, H), ay1 = RC(ay1, 0, H);
        bx0 = RC(bx0, 0, W), bx1 = RC(bx1, 0, W), by0 = RC(by0, 0, H), by1 = RC(by1, 0, H);
        if (ax1 < ax0) ax1 = ax0;
        if (ay1 < ay0) ay1 = ay0;
        if (bx1 < bx0) bx1 = bx0;
        if (by1 < by0) by1 = by0;
        if ((ax0 != bx0 || ax1 != bx1 || ay0 != by0 || ay1 != by1) && !((ax1 == ax0 || ay1 == ay0) && (bx1 == bx0 || by1 == by0))) {
            C.d_sc++;
            snprintf(det, sizeof det, "B [%d,%d)x[%d,%d) A [%d,%d)x[%d,%d)", bx0, bx1, by0, by1, ax0, ax1, ay0, ay1);
            primera(4, "scissor", r, det);
        }
    }
    if (fabs(a.vp_x - b->vp_x) > 1e-3 || fabs(a.vp_y - b->vp_y) > 1e-3 || fabs(a.vp_w - b->vp_w) > 1e-3 || fabs(a.vp_h - b->vp_h) > 1e-3) {
        C.d_vp++;
        snprintf(det, sizeof det, "B %.4f,%.4f %.4fx%.4f A %.4f,%.4f %.4fx%.4f", b->vp_x, b->vp_y, b->vp_w, b->vp_h, (double)a.vp_x,
                 (double)a.vp_y, (double)a.vp_w, (double)a.vp_h);
        primera(5, "viewport", r, det);
    }
    { /* proyección: puntos de vista a la vista de la proyección (perspectiva: z de −cerca·1,5 a −lejos/2; ortográfica: dentro del cubo) */
        int mal = 0;
        for (int i = 0; i < 6 && !mal; i++) {
            double v[3], pb[3], c4[4];
            const double u = (double)(az() % 2001u) / 1000.0 - 1.0, w = (double)(az() % 2001u) / 1000.0 - 1.0, t = (double)(az() % 1001u) / 1000.0;
            if (b->ortho) {
                v[0] = (u - b->p[1]) / (b->p[0] ? b->p[0] : 1.0f), v[1] = (w - b->p[3]) / (b->p[2] ? b->p[2] : 1.0f);
                v[2] = (-t - b->p[5]) / (b->p[4] ? b->p[4] : 1.0f);
            } else {
                v[2] = -(1.0 + 100.0 * t), v[0] = u * -v[2] / (b->p[0] ? b->p[0] : 1.0f), v[1] = w * -v[2] / (b->p[2] ? b->p[2] : 1.0f);
            }
            if (!gxgl_ref_proyectar(b, v, pb)) continue;
            for (int f = 0; f < 4; f++) c4[f] = a.proy[4 * f] * v[0] + a.proy[4 * f + 1] * v[1] + a.proy[4 * f + 2] * v[2] + a.proy[4 * f + 3];
            C.sondas++;
            if (!(c4[3] > 0.0)) {
                mal = 1;
            } else {
                const double ex = (c4[0] / c4[3] + 1.0) * 0.5 * 640.0, ey = (double)g_alto - (c4[1] / c4[3] + 1.0) * 0.5 * (double)g_alto;
                const double ez = a.z_cerca + (a.z_lejos - a.z_cerca) * (c4[2] / c4[3] + 1.0) * 0.5;
                /* tolerancia: 1e-3 px más el redondeo de float de A (u_proy en float) sobre la MAGNITUD de los términos (en la
                 * ortográfica del sintético p1 llega a ~800 y la cancelación en float da milésimas de píxel) */
                const double w0 = b->ortho ? 1.0 : -v[2];
                const double mx = (fabs(b->p[0] * v[0]) + fabs(b->p[1] * (b->ortho ? 1.0 : v[2]))) / w0;
                const double my = (fabs(b->p[2] * v[1]) + fabs(b->p[3] * (b->ortho ? 1.0 : v[2]))) / w0;
                const double mz = (fabs(b->p[4] * v[2]) + fabs(b->p[5])) / w0;
                if (fabs(ex - pb[0]) > 1e-3 + 1e-6 * (fabs(pb[0]) + fabs(b->sx) * (1.0 + mx)) ||
                    fabs(ey - pb[1]) > 1e-3 + 1e-6 * (fabs(pb[1]) + fabs(b->sy) * (1.0 + my)) || fabs(ez - pb[2]) > 1e-6 * (1.0 + mz)) {
                    mal = 1;
                    snprintf(det, sizeof det, "v=(%.4g,%.4g,%.4g) B (%.5f,%.5f,%.8f) A (%.5f,%.5f,%.8f)", v[0], v[1], v[2], pb[0], pb[1], pb[2],
                             ex, ey, ez);
                }
            }
        }
        if (mal) {
            C.d_proy++;
            primera(6, "proyeccion", r, det);
        }
    }
}
#endif

static int visitar(void* ud, const GxRegFile* r, const GxCmd* c) {
    (void)ud;
    if (c->tipo == GXDEC_BP && c->reg == 0x52) {
        const uint32_t v = r->bp[0x52];
        const int a_xfb = (v >> 14) & 1u;
        if (g_pasada == 1) {
            if (!a_xfb) add_dest((r->bp[0x4B] & 0x1FFFFFu) << 5);
            return 0;
        }
        if (a_xfb)
            C.copias_xfb++;
        else
            C.copias_tex++;
        if ((v >> 11) & 1u) C.copias_borra++;
        g_copia_pend = 1, g_dib_tras_copia = g_ndib;
        return 0;
    }
    if (c->tipo != GXDEC_DIBUJO || g_pasada == 1) return 0;
    {
        GxGlRef b;
        char cl;
        if (g_copia_pend) C.copias_medio++, g_copia_pend = 0; /* una copia con algún dibujo detrás en el frame */
        C.dibujos++, C.vertices += c->nvtx;
        if (c->nvtx == 0) {
            C.dib_vacios++;
            g_ndib++, g_ndib0 += c->prof == 0;
            return 0;
        }
        gxgl_ref_traducir(r, &b);
        C.modo[b.modo]++;
        if (b.modo == 3) C.logica[b.op]++;
        if (b.modo == 1) C.fact[(r->bp[0x41] >> 8) & 7u][(r->bp[0x41] >> 5) & 7u]++;
        {
            const uint32_t c0 = r->bp[0x41];
            if (((c0 & 3u) == 3u) || (((c0 >> 11) & 1u) && !(c0 & 1u))) C.raro_c0++;
            if (b.modo == 1) {
                const unsigned fs = (c0 >> 8) & 7u, fd = (c0 >> 5) & 7u;
                if (fs >= 6 || fd >= 6) b.fmt_pix == 1 ? C.dstalfa_fmt1++ : C.dstalfa_fmt0++;
            }
            if (b.salida & GXGLR_SAL_ALFA_CTE) {
                C.alfa_cte++;
                if (b.mask[3]) C.alfa_cte_escribe++;
                if (b.modo == 1 && (b.src_rgb == GXGLR_SRC_ALPHA || b.src_rgb == GXGLR_ONE_MINUS_SRC_ALPHA || b.dst_rgb == GXGLR_SRC_ALPHA ||
                                    b.dst_rgb == GXGLR_ONE_MINUS_SRC_ALPHA))
                    C.alfa_cte_srcalfa++;
            }
        }
        C.fmt[b.fmt_pix]++;
        if (b.z_test == 0 && ((r->bp[0x40] >> 4) & 1u)) C.z_sin_test_esc++;
        if (b.z_antes) {
            C.z_antes++;
            if (b.z_esc && puede_descartar(r)) C.z_antes_descarta++;
        }
        if (b.dither) C.dither++;
        C.cull[b.cull_hw]++;
        if (b.off_x || b.off_y) C.sc_off++;
        if (b.sc_x0 < 0 || b.sc_y0 < 0 || b.sc_x1 > 640 || b.sc_y1 > (int32_t)g_alto) C.sc_fuera++;
        if (b.sy > 0) C.vp_sy_pos++;
        if (b.ortho) C.ortho++;
        cl = lee_copia(r) ? 'C' : b.ortho ? 'H' : (r->cp[0x50] & 1u) ? 'P' : 'E';
        C.clase[cl == 'C' ? 0 : cl == 'H' ? 1 : cl == 'P' ? 2 : 3]++;
        if (g_clases) /* + el n.º entre los dibujos de la FIFO (prof 0), el que cuenta dffview --quitar-dibujos; −1 dentro de una DL */
            fprintf(g_clases, "%u\t%u\t%u\t%c\t%d\n", (unsigned)g_frame, (unsigned)g_ndib, (unsigned)c->nvtx, cl,
                    c->prof == 0 ? (int)g_ndib0 : -1);
#ifdef GXGL_RED_CON_A
        comparar(r, &b);
#endif
        g_ndib++, g_ndib0 += c->prof == 0;
    }
    return 0;
}

static void sumar(Censo* a, const Censo* b) {
    const uint64_t* pb = (const uint64_t*)b;
    uint64_t* pa = (uint64_t*)a;
    for (size_t i = 0; i < sizeof *a / sizeof(uint64_t); i++) pa[i] += pb[i];
}

static void escribir(const char* id, const Censo* k) {
    printf("%s\t%llu\t%llu\t%llu\t%llu/%llu/%llu/%llu", id, (unsigned long long)k->frames, (unsigned long long)k->dibujos,
           (unsigned long long)k->dib_vacios, (unsigned long long)k->modo[0], (unsigned long long)k->modo[1], (unsigned long long)k->modo[2],
           (unsigned long long)k->modo[3]);
    printf("\t");
    for (int i = 0; i < 16; i++)
        if (k->logica[i]) printf("%s:%llu ", gxgl_ref_logica((unsigned)i)->nombre, (unsigned long long)k->logica[i]);
    printf("\t%llu\t%llu/%llu\t%llu/%llu/%llu", (unsigned long long)k->raro_c0, (unsigned long long)k->dstalfa_fmt0,
           (unsigned long long)k->dstalfa_fmt1, (unsigned long long)k->alfa_cte, (unsigned long long)k->alfa_cte_escribe,
           (unsigned long long)k->alfa_cte_srcalfa);
    printf("\tf0:%llu f1:%llu f2:%llu", (unsigned long long)k->fmt[0], (unsigned long long)k->fmt[1], (unsigned long long)k->fmt[2]);
    printf("\t%llu\t%llu/%llu\t%llu", (unsigned long long)k->z_sin_test_esc, (unsigned long long)k->z_antes,
           (unsigned long long)k->z_antes_descarta, (unsigned long long)k->dither);
    printf("\t%llu/%llu/%llu/%llu\t%llu\t%llu\t%llu\t%llu", (unsigned long long)k->cull[0], (unsigned long long)k->cull[1],
           (unsigned long long)k->cull[2], (unsigned long long)k->cull[3], (unsigned long long)k->sc_off, (unsigned long long)k->sc_fuera,
           (unsigned long long)k->vp_sy_pos, (unsigned long long)k->ortho);
    printf("\t%llu/%llu/%llu/%llu", (unsigned long long)k->copias_tex, (unsigned long long)k->copias_xfb, (unsigned long long)k->copias_borra,
           (unsigned long long)k->copias_medio);
    printf("\t%llu/%llu/%llu/%llu", (unsigned long long)k->clase[0], (unsigned long long)k->clase[1], (unsigned long long)k->clase[2],
           (unsigned long long)k->clase[3]);
    printf("\t%llu\t%llu\t", (unsigned long long)k->cmp, (unsigned long long)k->sondas);
    for (int i = 0; i < 16; i++)
        if (k->d_logica[i]) printf("%s:%llu ", gxgl_ref_logica((unsigned)i)->nombre, (unsigned long long)k->d_logica[i]);
    printf("\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\n", (unsigned long long)k->d_dstalfa, (unsigned long long)k->d_mezcla, (unsigned long long)k->d_mask,
           (unsigned long long)k->d_z, (unsigned long long)k->d_cull, (unsigned long long)k->d_sc, (unsigned long long)k->d_vp,
           (unsigned long long)k->d_proy);
    fflush(stdout);
}

#ifdef GXGL_RED_CON_A
/* --sintetico N: registros al azar con TODO lo que leen las dos traducciones (las 16 operaciones lógicas, modos raros del cmode0, alfa de destino,
 * los 8 formatos, Z, cull, scissor con desplazamiento, viewport y proyección de las dos clases) → comparar */
static float fr(float a, float b) { return a + (b - a) * (float)(az() % 100001u) / 100000.0f; }
static void xf_pon(GxRegFile* r, unsigned dir, float v) { memcpy(&r->xf_reg[dir - 0x1000u], &v, 4); }
static int sintetico(uint32_t n) {
    static GxRegFile r;
    memset(&C, 0, sizeof C), memset(g_vistas, 0, sizeof g_vistas);
    g_dff = "sintetico";
    for (uint32_t i = 0; i < n; i++) {
        GxGlRef b;
        const float w = fr(1.0f, 700.0f), h = fr(1.0f, 600.0f), l = fr(-50.0f, 600.0f), t = fr(-50.0f, 500.0f);
        const float zs = 16777215.0f * (az() & 1u ? 1.0f : fr(0.5f, 1.0f)), zn = fr(0.0f, 0.5f), zf = fr(0.5f, 1.0f);
        const unsigned hx = 171u + (az() % 33u) - 16u, hy = 171u + (az() % 33u) - 16u;
        const unsigned x0 = 342u + az() % 700u, y0 = 342u + az() % 600u;
        memset(&r, 0, sizeof r);
        r.bp[0x00] = az() & 0xFFFFFFu;
        r.bp[0x40] = az() & 0x1Fu;
        r.bp[0x41] = az() & 0xFFFFu;
        r.bp[0x42] = az() & 0x1FFu;
        r.bp[0x43] = az() & 0x7Fu;
        r.bp[0x20] = (x0 << 12) | y0;
        r.bp[0x21] = ((x0 + az() % 700u) << 12) | (y0 + az() % 600u);
        r.bp[0x59] = (hy << 10) | hx;
        xf_pon(&r, 0x101A, w / 2), xf_pon(&r, 0x101B, -h / 2), xf_pon(&r, 0x101C, zs * (zf - zn));
        xf_pon(&r, 0x101D, 342.0f + l + w / 2), xf_pon(&r, 0x101E, 342.0f + t + h / 2), xf_pon(&r, 0x101F, zs * zf);
        r.xf_reg[0x26] = az() & 1u;
        if (r.xf_reg[0x26]) { /* ortográfica: −1..1 desde una caja */
            const float a = fr(-400, 0), bb = fr(1, 800), c = fr(-300, 0), d = fr(1, 600), ne = fr(0.1f, 10), fa = ne + fr(1, 5000);
            xf_pon(&r, 0x1020, 2 / bb), xf_pon(&r, 0x1021, -(2 * a + bb) / bb), xf_pon(&r, 0x1022, 2 / d), xf_pon(&r, 0x1023, -(2 * c + d) / d);
            xf_pon(&r, 0x1024, -1 / (fa - ne)), xf_pon(&r, 0x1025, -fa / (fa - ne));
        } else { /* perspectiva de GX (C_MTXPerspective) */
            const float ne = fr(0.1f, 50), fa = ne + fr(10, 100000), cot = fr(0.3f, 4), asp = fr(0.5f, 2);
            xf_pon(&r, 0x1020, cot / asp), xf_pon(&r, 0x1021, fr(-0.2f, 0.2f)), xf_pon(&r, 0x1022, cot), xf_pon(&r, 0x1023, fr(-0.2f, 0.2f));
            xf_pon(&r, 0x1024, -ne / (fa - ne)), xf_pon(&r, 0x1025, -(fa * ne) / (fa - ne));
        }
        g_frame = i, g_ndib = 0;
        gxgl_ref_traducir(&r, &b);
        C.dibujos++, C.modo[b.modo]++;
        if (b.modo == 3) C.logica[b.op]++;
        comparar(&r, &b);
    }
    sumar(&T, &C);
    escribir("sintetico", &C);
    return (C.d_mezcla | C.d_mask | C.d_z | C.d_cull | C.d_sc | C.d_vp | C.d_proy) != 0;
}
#endif

#ifdef GXGL_RED_CON_A
/* --tabla: las dos tablas de la operación lógica evaluadas con gxgl_ref_mezclar (la GPU en RGBA8) frente a la operación bit a bit en los 65 536
 * pares (s, d) de un canal: esquinas binarias mal, pares exactos, error medio y máximo; y si las cifras que A declara (exacta, err_medio,
 * err_max, extremos) son las que salen. Código 1 si alguna cifra declarada no cuadra. */
static int tabla(void) {
    static const uint8_t m4[4] = {1, 1, 1, 1};
    int mal = 0;
    printf("#op\tnombre\tB(esq_mal,exactos,medio,max)\tA(esq_mal,exactos,medio,max)\tA_declara(exacta,medio,max,extremos)\tcuadra\tmisma_fila\t"
           "aurora_gx(esq_mal,exactos,medio,max)\n");
    for (unsigned op = 0; op < 16; op++) {
        const GxGlRefLogica* b = gxgl_ref_logica(op);
        const GxGlLogic* a = gxgl_logicop(op);
        unsigned eb = 0, ea = 0, xb = 0, xa = 0, mb = 0, ma = 0, eg = 0, xg = 0, mg = 0;
        double sb = 0, sa = 0, sg = 0;
        /* la de aurora (gxgl_logicop_gx: solo la mezcla de GX, {mezcla, resta, origen, destino} con GX_BL_*) traducida con los factores de GX:
         * origen 2/3 = DST_COLOR/1−DST_COLOR, destino 2/3 = SRC_COLOR/1−SRC_COLOR (GXEnum.h); resta = d − s sin factores */
        const uint8_t* gx = gxgl_logicop_gx(op);
        static const uint16_t FS[8] = {GXGLR_ZERO, GXGLR_ONE, GXGLR_DST_COLOR, GXGLR_ONE_MINUS_DST_COLOR, GXGLR_SRC_ALPHA,
                                       GXGLR_ONE_MINUS_SRC_ALPHA, GXGLR_DST_ALPHA, GXGLR_ONE_MINUS_DST_ALPHA};
        static const uint16_t FD[8] = {GXGLR_ZERO, GXGLR_ONE, GXGLR_SRC_COLOR, GXGLR_ONE_MINUS_SRC_COLOR, GXGLR_SRC_ALPHA,
                                       GXGLR_ONE_MINUS_SRC_ALPHA, GXGLR_DST_ALPHA, GXGLR_ONE_MINUS_DST_ALPHA};
        const uint16_t geq = gx[1] ? GXGLR_FUNC_REVERSE_SUBTRACT : GXGLR_FUNC_ADD, gfs = gx[1] ? GXGLR_ONE : FS[gx[2] & 7u],
                       gfd = gx[1] ? GXGLR_ONE : FD[gx[3] & 7u];
        for (unsigned s = 0; s < 256; s++)
            for (unsigned d = 0; d < 256; d++) {
                const uint8_t sv[4] = {(uint8_t)s, (uint8_t)s, (uint8_t)s, (uint8_t)s}, dv[4] = {(uint8_t)d, (uint8_t)d, (uint8_t)d, (uint8_t)d};
                uint8_t ob[4], oa[4];
                const unsigned v = gxgl_ref_logica_exacta(op, s, d);
                const int esq = (s == 0 || s == 255) && (d == 0 || d == 255);
                unsigned db, da;
                gxgl_ref_mezclar(1, b->eq, b->eq, b->src, b->dst, b->src, b->dst, b->salida, 0, m4, sv, dv, ob);
                gxgl_ref_mezclar(a->blend, (uint16_t)a->eq, (uint16_t)a->eq, (uint16_t)a->src, (uint16_t)a->dst, (uint16_t)a->src, (uint16_t)a->dst,
                                 a->salida, 0, m4, sv, dv, oa);
                {
                    uint8_t og[4];
                    unsigned dg;
                    gxgl_ref_mezclar(gx[0], geq, geq, gfs, gfd, gfs, gfd, 0, 0, m4, sv, dv, og);
                    dg = og[0] > v ? og[0] - v : v - og[0];
                    xg += dg == 0, sg += dg;
                    if (dg > mg) mg = dg;
                    if (esq) eg += dg != 0;
                }
                db = ob[0] > v ? ob[0] - v : v - ob[0], da = oa[0] > v ? oa[0] - v : v - oa[0];
                xb += db == 0, xa += da == 0, sb += db, sa += da;
                if (db > mb) mb = db;
                if (da > ma) ma = da;
                if (esq) eb += db != 0, ea += da != 0;
            }
        {
            const unsigned med = (unsigned)lrint(sa / 655.36);
            const int cuadra = (a->exacta == (xa == 65536u)) && (med == a->err_medio || (unsigned)abs((int)med - (int)a->err_medio) <= 1) &&
                               a->err_max == ma && a->extremos == (ea == 0);
            const int misma = b->salida == a->salida && b->eq == a->eq && b->src == a->src && b->dst == a->dst;
            mal |= !cuadra;
            printf("%u\t%s\t%u,%u,%.3f,%u\t%u,%u,%.3f,%u\t%u,%.2f,%u,%u\t%s\t%s\t%u,%u,%.3f,%u\n", op, b->nombre, eb, xb, sb / 65536.0, mb, ea, xa,
                   sa / 65536.0, ma, a->exacta, a->err_medio / 100.0, a->err_max, a->extremos, cuadra ? "sí" : "NO", misma ? "sí" : "no", eg, xg,
                   sg / 65536.0, mg);
        }
    }
    return mal;
}
#endif

static int pasar(const Dff* d, int pasada) {
    GxDec dec;
    DffRepro rp;
    GxRegFile ref;
    uint32_t n_est;
    uint8_t* est;
    if (dff_repro_iniciar(&rp, d, 1) != DFF_OK) return 1;
    n_est = dff_estado_fifo(d, DFF_ESTADO_TLUT, NULL, 0);
    est = (uint8_t*)malloc(n_est ? n_est : 1u);
    if (est == NULL) return 1;
    dff_estado_fifo(d, DFF_ESTADO_TLUT, est, n_est);
    dff_estado_regfile(d, &ref);
    gxdec_iniciar(&dec, &rp.mem);
    dec.r = ref;
    g_pasada = pasada, g_frame = UINT32_MAX, g_ndib = 0;
    gxdec_run(&dec, est, n_est, visitar, NULL);
    for (uint32_t f = 0; f < d->n_frames; f++) {
        const uint8_t* p;
        uint32_t n;
        int rc;
        dff_repro_frame_entero(&rp, f, &p, &n);
        g_frame = f, g_ndib = 0, g_ndib0 = 0, g_copia_pend = 0;
        rc = gxdec_run(&dec, p, n, visitar, NULL);
        if (rc != GXDEC_OK) fprintf(stderr, "gxgl_red: %s f%u: gxdec %d\n", g_dff, (unsigned)f, rc);
        if (pasada == 2) C.frames++;
    }
    free(est);
    dff_repro_cerrar(&rp);
    return 0;
}

int main(int argc, char** argv) {
    const char* dir_clases = NULL;
    char** rutas = NULL;
    size_t n_rutas = 0, cap = 0;
    int mal = 0, abiertos = 0;
    long sint = -1;
    for (int a = 1; a < argc; a++) {
        if (!strcmp(argv[a], "--clases") && a + 1 < argc)
            dir_clases = argv[++a];
        else if (!strcmp(argv[a], "--alto") && a + 1 < argc)
            g_alto = (uint32_t)strtoul(argv[++a], NULL, 10);
#ifdef GXGL_RED_CON_A
        else if (!strcmp(argv[a], "--sintetico") && a + 1 < argc)
            sint = atol(argv[++a]);
        else if (!strcmp(argv[a], "--tabla"))
            return tabla();
#endif
        else if (!strcmp(argv[a], "--difs") && a + 1 < argc)
            g_difs = atoi(argv[++a]);
        else if (!strcmp(argv[a], "--lista") && a + 1 < argc) {
            FILE* l = fopen(argv[++a], "r");
            char linea[1024];
            if (!l) {
                fprintf(stderr, "gxgl_red: no abre %s\n", argv[a]);
                return 2;
            }
            while (fgets(linea, sizeof linea, l)) {
                size_t n = strcspn(linea, "\r\n");
                linea[n] = 0;
                if (!n || linea[0] == '#') continue;
                if (n_rutas == cap) rutas = (char**)realloc(rutas, (cap = cap ? 2u * cap : 64u) * sizeof *rutas);
                rutas[n_rutas] = (char*)malloc(n + 1);
                memcpy(rutas[n_rutas++], linea, n + 1);
            }
            fclose(l);
        } else if (argv[a][0] == '-') {
            fprintf(stderr, "uso: %s [--clases DIR] [--alto H] [--difs K] [--lista F] FICHERO.dff…\n", argv[0]);
            return 2;
        } else {
            const size_t n = strlen(argv[a]);
            if (n_rutas == cap) rutas = (char**)realloc(rutas, (cap = cap ? 2u * cap : 64u) * sizeof *rutas);
            rutas[n_rutas] = (char*)malloc(n + 1);
            memcpy(rutas[n_rutas++], argv[a], n + 1);
        }
    }
    printf("#dff\tframes\tdibujos\tvacios\tmodo(copia/mezcla/resta/logica)\tlogicas\tc0_raro\tdstalfa(fmt0/fmt1)\talfa_cte(/escribe/srcalfa)\tfmt\t"
           "z_sin_test_esc\tz_antes(/descarta)\tdither\tcull_hw(0/1/2/3)\tsc_off\tsc_fuera\tvp_sy_pos\tortho\tcopias(tex/xfb/borra/medio)\t"
           "clases(C/H/P/E)\tcomparados\tsondas\tdif_logica\tdif_dstalfa(conocida)\tdif_mezcla\tdif_mask\tdif_z\tdif_cull\tdif_sc\tdif_vp\tdif_proy\n");
#ifdef GXGL_RED_CON_A
    if (sint >= 0) return sintetico((uint32_t)sint);
#endif
    for (size_t i = 0; i < n_rutas; i++) {
        Dff d;
        char id[512];
        const char* s = rutas[i];
        size_t k = 0;
        if (dff_abrir(&d, rutas[i]) != DFF_OK) {
            fprintf(stderr, "gxgl_red: %s: %s\n", rutas[i], d.error);
            mal = 1;
            continue;
        }
        abiertos++;
        if (!strncmp(s, "build/", 6)) s += 6;
        for (; *s && k + 1 < sizeof id; s++) id[k++] = *s == '/' ? '_' : *s;
        id[k] = 0;
        if (k > 4 && !strcmp(id + k - 4, ".dff")) id[k - 4] = 0;
        memset(&C, 0, sizeof C), memset(g_vistas, 0, sizeof g_vistas);
        g_dff = rutas[i], g_ndest = 0;
        pasar(&d, 1);
        g_clases = NULL;
        if (dir_clases) {
            char ruta[1024];
            snprintf(ruta, sizeof ruta, "%s/%s.clases", dir_clases, id);
            g_clases = fopen(ruta, "w");
            if (g_clases) {
                fprintf(g_clases, "#frame\tdibujo\tn\tclase\tdib_fifo\t(destinos de copia:");
                for (uint32_t j = 0; j < g_ndest; j++) fprintf(g_clases, " %08x", (unsigned)g_dest[j]);
                fprintf(g_clases, ")\n");
            }
        }
        pasar(&d, 2);
        if (g_clases) fclose(g_clases);
        dff_cerrar(&d);
        escribir(id, &C);
        if (C.d_mezcla | C.d_mask | C.d_z | C.d_cull | C.d_sc | C.d_vp | C.d_proy) mal = 1;
        sumar(&T, &C);
    }
    if (!abiertos) {
        fprintf(stderr, "gxgl_red: ningún .dff (son datos del juego: no se versionan)\n");
        return 77;
    }
    escribir("TOTAL", &T);
    for (size_t i = 0; i < n_rutas; i++) free(rutas[i]);
    free(rutas), free(g_dest);
#ifdef GXGL_RED_CON_A
    free(g_memo);
#endif
    return mal;
}
