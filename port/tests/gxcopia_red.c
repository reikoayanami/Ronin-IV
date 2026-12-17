/* RKO (03/12/26 01:29) — T9.11 (B): gxcopia_red, el CENSO de las copias del EFB en las .dff y la COMPARACIÓN del oráculo de B (gxcopia_ref.c, desde
 * los registros crudos) con lo que deja el sombreador de copia de A (build/t911/REGLAS.md, punto 5).
 *
 *   gxcopia_red --censo [--lista F] FICHERO.dff…      una fila por copia (TSV) y un resumen por .dff (stderr y fila «#total»)
 *   gxcopia_red --propio N [--semilla S]               el oráculo frente a una cuenta ingenua (escala 1 y 2: caja, formatos, borrado) en N
 *                                                      copias al azar (sin A: prueba el oráculo)
 *   gxcopia_red --comparar DIR [--modo gx|aurora] [--mutante K] [--antiparpadeo]
 *                                                      lo que dejó gxgl_render --copias DIR: por fila de DIR/<id>_copias.tsv, el oráculo
 *                                                      sobre <base>_efb.png (y _z.png) frente a <base>_dst.png y, con borrado,
 *                                                      <base>_tras.png (y _ztras.png): rectángulo, tamaño, texeles y EFB de después
 *
 * Censo: recorre cada .dff como gxgl_red (registro inicial + FIFO de estado DFF_ESTADO_TLUT; cada frame con dff_repro_frame_entero) con
 * gxdec a secas. Por copia (BP 0x52): formato (gxcopia_ref_describir), caja, borrado, tamaño, el paso 0x4D frente al de GXSetTexCopyDst,
 * gamma, escala vertical, filtro (BP 0x53/0x54), formato de PE; y sus LECTURAS: dibujos cuyos mapas activos (órdenes del TEV de las etapas
 * activas e indirectas, como gxgl_red) apuntan a la física del destino, en el mismo frame tras la copia o en frames siguientes, con el
 * formato y el tamaño con que se leen (image0); dibujos tras una copia al XFB en el mismo frame; destinos vivos.
 * RKO (03/12/26 01:35) — T9.11 (B): con -DGXCOPIA_CON_A (gxcopia_gl: gxgl.c + EGL sin superficie, como gxgl_render; nunca ventana):
 *   gxcopia_gl --sintetico N [--semilla S] [--escala E] [--aspecto W:H] [--modo gx|aurora] [--antiparpadeo] [--mutante K]
 *                                                      N copias al azar (todos los formatos de color, caja, borrado con sus máscaras,
 *                                                      EFB con y sin alfa, rectángulos en los bordes, filtro) sobre EFB al azar: el camino
 *                                                      de A (gxgl_copia_probar: sombreador y borrado) frente al oráculo, texel a texel y
 *                                                      el EFB de después byte a byte (sin el alfa si el EFB no tiene)
 * Códigos: 0 bien; 1 diferencias (comparar) o algo que el oráculo no sabe (censo); 77 sin datos (las .dff y las capturas son del juego). */
#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L /* opendir */
#endif
#include <dirent.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dff.h"
#include "gxcopia_ref.h"
#include "gxdec.h"

#ifdef GXCOPIA_PNG
#include <png.h>
#endif
#ifdef GXCOPIA_CON_A
#include <EGL/egl.h>
#include <EGL/eglext.h>

#include "gxgl.h"
#endif

/* ------------------------------------------------------------------ censo ---- */
typedef struct Dest {
    uint32_t fis, frame, n, fmt, dw, dh, copias, lect_mismo, lect_sig, lect_fmt_distinto, lect_tam_distinto;
    uint32_t ult_lect_frame, lect_antes, vista; /* lect_antes: leída antes de su primera copia (la RAM); vista: ya copiada en la 2.ª pasada */
} Dest;
static Dest* g_dest;
static uint32_t g_ndest, g_capdest;
static uint32_t g_frame, g_ncopia, g_tras_xfb, g_xfb_en_frame, g_pasada;
static const char* g_id;
typedef struct Tot {
    uint64_t copias, tex, xfb, borra, mip, desconocido, paso_mal, filtro_no0, gamma_no0, escala_no256, clamp_no0, z, efb_alfa;
    uint64_t fmt[64], lect_mismo, lect_sig, lect_fmt_distinto, lect_tam_distinto, dib_tras_xfb, frames_dib_tras_xfb, destinos, frames;
    uint64_t f2f_no0, borra_rgb, borra_a, borra_z, lect_antes;
} Tot;
static Tot C, T;

static Dest* buscar(uint32_t fis) {
    uint32_t i;
    for (i = 0; i < g_ndest; i++)
        if (g_dest[i].fis == fis) return &g_dest[i];
    return NULL;
}
static uint32_t dir_mapa(const GxRegFile* r, unsigned m) {
    const unsigned reg = m < 4 ? 0x94u + m : 0xB4u + (m - 4u);
    return (r->bp[reg] & 0x1FFFFFu) << 5;
}
static void leer_mapa(const GxRegFile* r, unsigned m) {
    const uint32_t i0 = r->bp[m < 4 ? 0x88u + m : 0xA8u + (m - 4u)];
    const uint32_t w = (i0 & 0x3FFu) + 1u, h = ((i0 >> 10) & 0x3FFu) + 1u, f = (i0 >> 20) & 0xFu;
    Dest* d = buscar(dir_mapa(r, m));
    if (d == NULL || d->ult_lect_frame == g_frame + 1u) return; /* una vez por frame y destino */
    d->ult_lect_frame = g_frame + 1u;
    if (!d->vista) { /* aún sin copia: lee la RAM */
        d->lect_antes++, C.lect_antes++;
        return;
    }
    if (d->frame == g_frame) d->lect_mismo++, C.lect_mismo++;
    else d->lect_sig++, C.lect_sig++;
    printf("#lee\t%s\t%u\t%08x\t%s\t%s\n", g_id, (unsigned)g_frame, (unsigned)d->fis, gxcopia_ref_nombre((int)d->fmt),
           d->frame == g_frame ? "mismo" : "otro"); /* frame en que se lee (una vez por frame y destino) */
    /* el formato de textura que lee (GXTexFmt 0-14) frente al de la copia: I4 ↔ R4, I8 ↔ R8/A8/G8/B8, IA4 ↔ RA4, IA8 ↔ RA8/RG8/GB8 (mismo tamaño) */
    {
        const uint32_t cf = d->fmt & 0xFu, cfb = (d->fmt & 0x20u) ? (cf == 0 ? 0u : cf == 2u ? 2u : cf == 3u ? 3u : cf == 7u || cf == 8u || cf == 9u || cf == 0xAu ? 1u : 3u) : cf;
        if (f != cfb) d->lect_fmt_distinto++, C.lect_fmt_distinto++;
    }
    if (w != d->dw || h != d->dh) d->lect_tam_distinto++, C.lect_tam_distinto++;
}
static int visitar(void* ud, const GxRegFile* r, const GxCmd* c) {
    (void)ud;
    if (c->tipo == GXDEC_BP && c->reg == 0x52) {
        GxCopiaRef k;
        const int rc = gxcopia_ref_describir(r->bp, 640, 480, 640, 480, 1, 0, &k);
        if (g_pasada == 1) { /* 1.ª pasada: los destinos (para ver las lecturas anteriores a la primera copia) */
            if (!k.pantalla && buscar(k.fis) == NULL) {
                Dest* d;
                if (g_ndest == g_capdest) g_dest = (Dest*)realloc(g_dest, (g_capdest = g_capdest ? 2u * g_capdest : 16u) * sizeof *g_dest);
                d = &g_dest[g_ndest++];
                memset(d, 0, sizeof *d);
                d->fis = k.fis, d->fmt = (uint32_t)k.fmt, d->dw = k.dw, d->dh = k.dh;
                C.destinos++;
            }
            return 0;
        }
        C.copias++;
        if (k.pantalla) {
            C.xfb++, g_xfb_en_frame = 1;
        } else {
            Dest* d = buscar(k.fis);
            C.tex++;
            if (rc != 0) C.desconocido++;
            else C.fmt[(unsigned)k.fmt & 63u]++;
            d->vista = 1;
            d->frame = g_frame, d->n = g_ncopia, d->fmt = (uint32_t)k.fmt, d->dw = k.dw, d->dh = k.dh, d->copias++;
            if (k.mip) C.mip++;
            if (k.z) C.z++;
        }
        if (k.borrar) C.borra++, C.borra_rgb += k.borra_rgb, C.borra_a += k.borra_a, C.borra_z += k.borra_z;
        if (k.paso != k.paso_esperado) C.paso_mal++;
        if (k.vf[0] | k.vf[2] || k.vf[1] != 64u) C.filtro_no0++;
        if (k.gamma) C.gamma_no0++;
        if (k.escala_y || (k.pantalla && k.yscale != 256u)) C.escala_no256++;
        if (k.clamp != 3u) C.clamp_no0++;
        if (k.f2f) C.f2f_no0++;
        if (k.efb_alfa) C.efb_alfa++;
        /* id frame n tipo fmt mip borrar(rgb,a,z) x y w h dw dh fis paso esperado gamma escala_y yscale clamp f2f pix vf */
        printf("%s\t%u\t%u\t%s\t%s\t%u\t%u%u%u%u\t%u\t%u\t%u\t%u\t%u\t%u\t%08x\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u/%u/%u\t%06x\n", g_id,
               (unsigned)g_frame, (unsigned)g_ncopia, k.pantalla ? "xfb" : "tex", k.pantalla ? "-" : gxcopia_ref_nombre(k.fmt), k.mip, k.borrar,
               k.borra_rgb, k.borra_a, k.borra_z, k.x, k.y, k.w, k.h, k.dw, k.dh, (unsigned)k.fis, k.paso, k.paso_esperado, k.gamma, k.escala_y,
               k.yscale, k.clamp, k.f2f, k.pix_fmt, k.vf[0], k.vf[1], k.vf[2], (unsigned)k.cpv);
        g_ncopia++;
        return 0;
    }
    if (c->tipo == GXDEC_DIBUJO && c->nvtx > 0 && g_pasada == 2) {
        const unsigned etapas = ((r->bp[0x00] >> 10) & 15u) + 1u, ind = (r->bp[0x00] >> 16) & 7u;
        unsigned e, i;
        if (g_xfb_en_frame) C.dib_tras_xfb++, g_tras_xfb = 1;
        if (g_ndest == 0) return 0;
        for (e = 0; e < etapas; e++) {
            const uint32_t o = r->bp[0x28u + e / 2u] >> (e & 1u ? 12 : 0);
            if ((o >> 6) & 1u) leer_mapa(r, o & 7u);
        }
        for (i = 0; i < ind; i++) leer_mapa(r, (r->bp[0x27] >> (6u * i)) & 7u);
    }
    return 0;
}
static int censar(const Dff* d, uint32_t pasada) {
    GxDec dec;
    DffRepro rp;
    GxRegFile ref;
    uint32_t n_est, f;
    uint8_t* est;
    if (dff_repro_iniciar(&rp, d, 1) != DFF_OK) return 1;
    n_est = dff_estado_fifo(d, DFF_ESTADO_TLUT, NULL, 0);
    est = (uint8_t*)malloc(n_est ? n_est : 1u);
    if (est == NULL) return 1;
    dff_estado_fifo(d, DFF_ESTADO_TLUT, est, n_est);
    dff_estado_regfile(d, &ref);
    gxdec_iniciar(&dec, &rp.mem);
    dec.r = ref;
    g_frame = UINT32_MAX, g_ncopia = 0, g_xfb_en_frame = 0, g_pasada = pasada;
    gxdec_run(&dec, est, n_est, visitar, NULL);
    for (f = 0; f < d->n_frames; f++) {
        const uint8_t* p;
        uint32_t n;
        int rc;
        dff_repro_frame_entero(&rp, f, &p, &n);
        g_frame = f, g_ncopia = 0, g_xfb_en_frame = 0, g_tras_xfb = 0;
        rc = gxdec_run(&dec, p, n, visitar, NULL);
        if (rc != GXDEC_OK) fprintf(stderr, "gxcopia_red: %s f%u: gxdec %d\n", g_id, (unsigned)f, rc);
        if (pasada == 2) C.frames_dib_tras_xfb += g_tras_xfb, C.frames++;
    }
    free(est);
    dff_repro_cerrar(&rp);
    return 0;
}
static void sumar(Tot* a, const Tot* b) {
    const uint64_t* s = (const uint64_t*)b;
    uint64_t* d = (uint64_t*)a;
    size_t i;
    for (i = 0; i < sizeof *a / sizeof(uint64_t); i++) d[i] += s[i];
}
static void resumen(const char* id, const Tot* t) {
    unsigned i;
    printf("#total\t%s\tframes %llu\tcopias %llu (tex %llu, xfb %llu)\tborra %llu (rgb %llu a %llu z %llu)\tcaja %llu\tz %llu\tdesconocido %llu\t"
           "paso_mal %llu\tfiltro≠(0,64,0) %llu\tgamma≠0 %llu\tescala_y %llu\tclamp≠3 %llu\tf2f %llu\tefb_alfa %llu\tdestinos %llu\t"
           "lecturas mismo %llu sig %llu antes %llu (fmt≠ %llu, tam≠ %llu)\tdib_tras_xfb %llu en %llu frames\tformatos",
           id, (unsigned long long)t->frames, (unsigned long long)t->copias, (unsigned long long)t->tex, (unsigned long long)t->xfb,
           (unsigned long long)t->borra, (unsigned long long)t->borra_rgb, (unsigned long long)t->borra_a, (unsigned long long)t->borra_z,
           (unsigned long long)t->mip, (unsigned long long)t->z, (unsigned long long)t->desconocido, (unsigned long long)t->paso_mal,
           (unsigned long long)t->filtro_no0, (unsigned long long)t->gamma_no0, (unsigned long long)t->escala_no256,
           (unsigned long long)t->clamp_no0, (unsigned long long)t->f2f_no0, (unsigned long long)t->efb_alfa, (unsigned long long)t->destinos,
           (unsigned long long)t->lect_mismo, (unsigned long long)t->lect_sig, (unsigned long long)t->lect_antes, (unsigned long long)t->lect_fmt_distinto,
           (unsigned long long)t->lect_tam_distinto, (unsigned long long)t->dib_tras_xfb, (unsigned long long)t->frames_dib_tras_xfb);
    for (i = 0; i < 64u; i++)
        if (t->fmt[i]) printf(" %s:%llu", gxcopia_ref_nombre((int)i), (unsigned long long)t->fmt[i]);
    printf("\n");
}

/* ------------------------------------------------------------------ el oráculo frente a una cuenta ingenua ---- */
static uint64_t g_s = 0x9E3779B97F4A7C15ull;
static uint32_t az(void) {
    g_s ^= g_s << 13, g_s ^= g_s >> 7, g_s ^= g_s << 17;
    return (uint32_t)(g_s >> 16);
}
/* escala entera K (1 o 2), sin filtro: la copia del rectángulo lógico (x, y, w, h) con o sin caja; a K = 2 el texel es la media de su huella
 * de K×K píxeles (con caja, 2K×2K), truncada; luego el formato en modo aurora */
static int propio(uint32_t n) {
    uint32_t it, mal = 0, hechas = 0, empates = 0;
    static const int fmts[] = {GXCR_I4, GXCR_I8, GXCR_IA4, GXCR_IA8, GXCR_RGB565, GXCR_RGB5A3, GXCR_RGBA8, GXCR_R4, GXCR_RA4, GXCR_RA8,
                               GXCR_A8, GXCR_R8, GXCR_G8, GXCR_B8, GXCR_RG8, GXCR_GB8};
    const uint32_t lw = 64, lh = 48;
    for (it = 0; it < n; it++) {
        const uint32_t K = 1u + (az() & 1u), W = lw * K, H = lh * K;
        uint32_t bp[256], x, y, w, h, i, j, mip, pf, inten, fmt;
        uint8_t* efb = (uint8_t*)malloc((size_t)W * H * 4u);
        uint8_t *dst, *tras;
        GxCopiaRef c;
        long dud;
        memset(bp, 0, sizeof bp);
        for (i = 0; i < W * H * 4u; i++) efb[i] = (uint8_t)az();
        fmt = (uint32_t)fmts[az() % (sizeof fmts / sizeof fmts[0])];
        mip = az() & 1u;
        w = 2u + 2u * (az() % 16u), h = 2u + 2u * (az() % 12u);
        x = az() % (lw - w + 1u), y = az() % (lh - h + 1u);
        inten = (fmt & 0x20u) == 0 && (fmt & 0xFu) <= 3u;
        pf = fmt & 0xFu;
        bp[0x43] = (az() & 1u) ? 1u : 0u; /* RGBA6 o RGB8 */
        bp[0x41] = az() & 0x18u, bp[0x40] = az() & 0x10u;
        bp[0x4F] = az() & 0xFFFFu, bp[0x50] = az() & 0xFFFFu, bp[0x51] = az() & 0xFFFFFFu;
        bp[0x49] = x | y << 10, bp[0x4A] = (w - 1u) | (h - 1u) << 10, bp[0x4B] = 0x1234u;
        bp[0x52] = (((pf >> 3) & 1u) << 3) | ((pf & 7u) << 4) | (mip << 9) | ((az() & 1u) << 11) | (inten ? 3u : 2u) << 15 | 3u;
        if (gxcopia_ref_describir(bp, W, H, lw, lh, 1, 0, &c) != 0 || c.fmt != (int)fmt) { fprintf(stderr, "propio: formato %x → %d\n", fmt, c.fmt); mal++; free(efb); continue; }
        if (c.rx != (int32_t)(x * K) || c.ry != (int32_t)(y * K) || c.rw != (int32_t)(w * K) || c.rh != (int32_t)(h * K) ||
            c.DW != (mip ? w / 2u : w) * K || c.DH != (mip ? h / 2u : h) * K) {
            fprintf(stderr, "propio: rect/tamaño K%u (%u,%u,%u,%u) → (%d,%d,%d,%d) %ux%u\n", K, x, y, w, h, c.rx, c.ry, c.rw, c.rh, c.DW, c.DH);
            mal++;
        }
        dst = (uint8_t*)malloc((size_t)c.DW * c.DH * 4u);
        dud = gxcopia_ref_copiar(&c, GXCR_AURORA, efb, NULL, dst);
        empates += dud > 0 ? (uint32_t)dud : 0u; /* a escala entera solo pueden ser empates exactos de la intensidad (x,5): A los sube */
        for (j = 0; j < c.DH; j++) {
            for (i = 0; i < c.DW; i++) {
                /* huella: (mip ? 2 : 1) píxeles lógicos = q = (mip ? 2 : 1) físicos a K = 1… → q×q píxeles físicos en total */
                const uint32_t q = mip ? 2u : 1u, x0 = x * K + i * q, y0 = y * K + j * q;
                uint32_t s[4] = {0, 0, 0, 0}, a, b, k2;
                int v[4], o[4], yy;
                const uint8_t* d = dst + ((size_t)j * c.DW + i) * 4u;
                /* a K = 2 sin caja: DW = w·2 = rect → 1:1 (q = 1); con caja: DW = w/2·2 = w y rect = 2w → huella 2 */
                for (b = 0; b < q; b++)
                    for (a = 0; a < q; a++)
                        for (k2 = 0; k2 < 4u; k2++) s[k2] += efb[((size_t)(y0 + b) * W + x0 + a) * 4u + k2];
                for (k2 = 0; k2 < 4u; k2++) v[k2] = (int)(s[k2] / (q * q));
                if (bp[0x43] != 1u) v[3] = 255;
                yy = (257 * v[0] + 504 * v[1] + 98 * v[2] + 16500) / 1000;
                switch ((int)fmt) {
                case GXCR_I4: case GXCR_IA4: {
                    const int iv = (int)((257L * v[0] + 504L * v[1] + 98L * v[2] + 16000L) * 16L / 255000L) * 17;
                    o[0] = o[1] = o[2] = iv, o[3] = fmt == GXCR_I4 ? iv : (v[3] >> 4) * 17;
                    break;
                }
                case GXCR_I8: o[0] = o[1] = o[2] = o[3] = yy; break;
                case GXCR_IA8: o[0] = o[1] = o[2] = yy, o[3] = v[3]; break;
                case GXCR_RGB565: o[0] = v[0], o[1] = v[1], o[2] = v[2], o[3] = 255; break;
                case GXCR_RGB5A3: case GXCR_RGBA8: o[0] = v[0], o[1] = v[1], o[2] = v[2], o[3] = v[3]; break;
                case GXCR_R4: o[0] = o[1] = o[2] = o[3] = (v[0] >> 4) * 17; break;
                case GXCR_RA4: o[0] = o[1] = o[2] = (v[0] >> 4) * 17, o[3] = (v[3] >> 4) * 17; break;
                case GXCR_RA8: o[0] = o[1] = o[2] = v[0], o[3] = v[3]; break;
                case GXCR_A8: o[0] = o[1] = o[2] = o[3] = v[3]; break;
                case GXCR_R8: o[0] = o[1] = o[2] = o[3] = v[0]; break;
                case GXCR_G8: o[0] = o[1] = o[2] = o[3] = v[1]; break;
                case GXCR_B8: o[0] = o[1] = o[2] = o[3] = v[2]; break;
                case GXCR_RG8: o[0] = o[1] = o[2] = v[0], o[3] = v[1]; break;
                default: o[0] = o[1] = o[2] = v[1], o[3] = v[2]; break; /* GB8 */
                }
                if (o[0] != d[0] || o[1] != d[1] || o[2] != d[2] || o[3] != d[3]) {
                    if (mal < 10)
                        fprintf(stderr, "propio: %s K%u mip%u (%u,%u): oráculo %u,%u,%u,%u ingenuo %d,%d,%d,%d\n", gxcopia_ref_nombre(c.fmt), K, mip,
                                i, j, d[0], d[1], d[2], d[3], o[0], o[1], o[2], o[3]);
                    mal++;
                }
            }
        }
        /* el borrado: el rectángulo físico, con las máscaras */
        tras = (uint8_t*)malloc((size_t)W * H * 4u);
        memcpy(tras, efb, (size_t)W * H * 4u);
        gxcopia_ref_borrar(&c, tras, NULL);
        for (j = 0; j < H; j++) {
            for (i = 0; i < W; i++) {
                const int dentro = c.borrar && i >= x * K && i < (x + w) * K && j >= y * K && j < (y + h) * K;
                const uint8_t* p = efb + ((size_t)j * W + i) * 4u;
                const uint8_t* t = tras + ((size_t)j * W + i) * 4u;
                uint8_t e[4];
                memcpy(e, p, 4);
                if (dentro && (bp[0x41] & 8u)) e[0] = c.clr[0], e[1] = c.clr[1], e[2] = c.clr[2];
                if (dentro && (bp[0x41] & 16u) && bp[0x43] == 1u) e[3] = c.clr[3];
                if (memcmp(e, t, 4) != 0) {
                    if (mal < 10) fprintf(stderr, "propio: borrado (%u,%u)\n", i, j);
                    mal++;
                }
            }
        }
        hechas++;
        free(efb), free(dst), free(tras);
    }
    printf("propio: %u copias al azar (escala 1 y 2), %u diferencias entre el oráculo y la cuenta ingenua (%u empates exactos de la intensidad)\n",
           hechas, mal, empates);
    return mal ? 1 : 0;
}

#ifdef GXCOPIA_PNG
/* ------------------------------------------------------------------ comparar con A ---- */
static uint8_t* leer_png(const char* ruta, uint32_t* w, uint32_t* h) {
    png_image im;
    uint8_t* b;
    memset(&im, 0, sizeof im);
    im.version = PNG_IMAGE_VERSION;
    if (!png_image_begin_read_from_file(&im, ruta)) return NULL;
    im.format = PNG_FORMAT_RGBA;
    b = (uint8_t*)malloc(PNG_IMAGE_SIZE(im));
    if (b == NULL || !png_image_finish_read(&im, NULL, b, 0, NULL)) {
        free(b);
        png_image_free(&im);
        return NULL;
    }
    *w = im.width, *h = im.height;
    return b;
}
static uint32_t* z_de_png(const uint8_t* p, uint32_t n) {
    uint32_t* z = (uint32_t*)malloc((size_t)n * 4u), i;
    for (i = 0; i < n; i++) z[i] = (uint32_t)p[i * 4u] << 16 | (uint32_t)p[i * 4u + 1u] << 8 | p[i * 4u + 2u];
    return z;
}
typedef struct Cmp {
    uint64_t copias, no_hechas, xfb_sin_dst, sin_png, rect_mal, tam_mal, texeles, tex_mal, tex_mal_dudosos, copias_mal, borradas, efb_mal, z_mal, dudosos, max_dif;
} Cmp;
static int comparar(const char* dir, int modo, int antiparpadeo, int verbo) {
    DIR* ls;
    struct dirent* e;
    Cmp t;
    memset(&t, 0, sizeof t);
    ls = opendir(dir);
    if (ls == NULL) return 77;
    while ((e = readdir(ls)) != NULL) {
        char ruta[2048], fila[4096];
        FILE* f;
        const size_t ln = strlen(e->d_name);
        if (ln < 11 || strcmp(e->d_name + ln - 11, "_copias.tsv") != 0) continue;
        snprintf(ruta, sizeof ruta, "%s/%s", dir, e->d_name);
        f = fopen(ruta, "r");
        if (f == NULL) continue;
        while (fgets(fila, sizeof fila, f)) {
            /* el TSV de gxgl_render --copias (A, AVISOS 01:39): frame n bp43 49 4A 4B 4D 4E 4F 50 51 52 53 54 40 41 ex ey x0 y0 w h dst_w dst_h
             * efb_w efb_h hecha lineal n_x n_y fmt pantalla; la base de los PNG = <id>_fNNNN_cKK (id = el nombre del TSV sin _copias.tsv) */
            char base[1024];
            unsigned fr, nn, v[14], a0, a1, a2, a3, dw, dh, W, H, hecha;
            float ex, ey;
            uint32_t bp[256], ew, eh, dw2, dh2, i;
            uint8_t *efb, *dst, *ora, *tras = NULL, *zp = NULL, *ztp = NULL;
            uint32_t *z = NULL, *zt = NULL;
            GxCopiaRef c;
            long dud;
            uint64_t malas = 0, malas_dud = 0;
            if (fila[0] == '#') continue;
            if (sscanf(fila, "%u %u %x %x %x %x %x %x %x %x %x %x %x %x %x %x %f %f %u %u %u %u %u %u %u %u %u", &fr, &nn, &v[0], &v[1], &v[2],
                       &v[3], &v[4], &v[5], &v[6], &v[7], &v[8], &v[9], &v[10], &v[11], &v[12], &v[13], &ex, &ey, &a0, &a1, &a2, &a3, &dw, &dh, &W,
                       &H, &hecha) != 27) {
                fprintf(stderr, "comparar: fila que no entiendo en %s: %s", ruta, fila);
                continue;
            }
            snprintf(base, sizeof base, "%.*s_f%04u_c%02u", (int)(ln - 11), e->d_name, fr, nn);
            memset(bp, 0, sizeof bp);
            {
                static const unsigned regs[14] = {0x43, 0x49, 0x4A, 0x4B, 0x4D, 0x4E, 0x4F, 0x50, 0x51, 0x52, 0x53, 0x54, 0x40, 0x41};
                for (i = 0; i < 14u; i++) bp[regs[i]] = v[i] & 0xFFFFFFu;
            }
            if (!hecha) {
                t.no_hechas++;
                continue;
            }
            t.copias++;
            /* el EFB lógico = físico / escala (a escala 1 con el FBO de 640×528 de 10c, 640×528: ey = 1) */
            gxcopia_ref_describir(bp, W, H, (uint32_t)lroundf((float)W / ex), (uint32_t)lroundf((float)H / ey), 1, antiparpadeo, &c);
            if ((int32_t)a0 != c.rx || (int32_t)a1 != c.ry || (int32_t)a2 != c.rw || (int32_t)a3 != c.rh) {
                t.rect_mal++;
                if (verbo) fprintf(stderr, "%s: rect A %u,%u %ux%u B %d,%d %dx%d\n", base, a0, a1, a2, a3, c.rx, c.ry, c.rw, c.rh);
            }
            if (dw != c.DW || dh != c.DH) {
                t.tam_mal++;
                if (verbo) fprintf(stderr, "%s: destino A %ux%u B %ux%u\n", base, dw, dh, c.DW, c.DH);
            }
            snprintf(ruta, sizeof ruta, "%s/%s_efb.png", dir, base);
            efb = leer_png(ruta, &ew, &eh);
            snprintf(ruta, sizeof ruta, "%s/%s_dst.png", dir, base);
            dst = leer_png(ruta, &dw2, &dh2); /* la del XFB solo si gxgl_render la vuelca */
            if (c.pantalla && dst == NULL) t.xfb_sin_dst++;
            if (efb == NULL || (!c.pantalla && dst == NULL) || ew != W || eh != H) {
                t.sin_png++;
                free(efb), free(dst);
                continue;
            }
            snprintf(ruta, sizeof ruta, "%s/%s_z.png", dir, base);
            zp = leer_png(ruta, &i, &i);
            if (zp) z = z_de_png(zp, W * H);
            if (dst != NULL && (dw2 != c.DW || dh2 != c.DH)) {
                t.tam_mal++;
            } else if (dst != NULL) {
                ora = (uint8_t*)malloc((size_t)c.DW * c.DH * 4u);
                dud = gxcopia_ref_copiar(&c, modo, efb, z, ora);
                if (dud < 0) {
                    fprintf(stderr, "%s: el oráculo no sabe %s\n", base, gxcopia_ref_nombre(c.fmt));
                } else {
                    t.dudosos += (uint64_t)dud;
                    for (i = 0; i < c.DW * c.DH; i++) {
                        int k, m = 0;
                        for (k = 0; k < 4; k++) {
                            const int d = abs((int)ora[i * 4u + k] - (int)dst[i * 4u + k]);
                            if (d > m) m = d;
                        }
                        if (m) {
                            malas++;
                            if ((uint64_t)m > t.max_dif) t.max_dif = (uint64_t)m;
                            if (m <= 1 && dud > 0) malas_dud++;
                            if (verbo > 1 && malas <= 3)
                                fprintf(stderr, "%s: texel (%u,%u) A %u,%u,%u,%u B %u,%u,%u,%u\n", base, i % c.DW, i / c.DW, dst[i * 4u], dst[i * 4u + 1u],
                                        dst[i * 4u + 2u], dst[i * 4u + 3u], ora[i * 4u], ora[i * 4u + 1u], ora[i * 4u + 2u], ora[i * 4u + 3u]);
                        }
                    }
                    t.texeles += (uint64_t)c.DW * c.DH, t.tex_mal += malas, t.tex_mal_dudosos += malas_dud;
                    if (malas) {
                        t.copias_mal++;
                        if (verbo) fprintf(stderr, "%s: %s %ux%u: %llu texeles distintos (%ld dudosos en el oráculo)\n", base, gxcopia_ref_nombre(c.fmt),
                                           c.DW, c.DH, (unsigned long long)malas, dud);
                    }
                }
                free(ora);
            }
            /* el EFB de después: el oráculo borra sobre el de antes (aurora: la copia al XFB no borra; gxgl decide: se dice aparte) */
            snprintf(ruta, sizeof ruta, "%s/%s_tras.png", dir, base);
            tras = leer_png(ruta, &ew, &eh);
            if (tras && ew == W && eh == H) {
                uint64_t em = 0;
                snprintf(ruta, sizeof ruta, "%s/%s_ztras.png", dir, base);
                ztp = leer_png(ruta, &ew, &eh);
                if (ztp && z) zt = z_de_png(ztp, W * H);
                gxcopia_ref_borrar(&c, efb, z);
                t.borradas++;
                for (i = 0; i < W * H * 4u; i++) {
                    if (((i & 3u) == 3u) && !c.efb_alfa) continue; /* sin alfa en el EFB, el alfa no se compara */
                    if (efb[i] != tras[i]) em++;
                }
                if (em) {
                    t.efb_mal++;
                    if (verbo) fprintf(stderr, "%s: EFB de después: %llu bytes distintos (borrar %u, máscaras %u%u%u)\n", base, (unsigned long long)em,
                                       c.borrar, c.borra_rgb, c.borra_a, c.borra_z);
                }
                if (zt)
                    for (i = 0; i < W * H; i++)
                        if (z[i] != zt[i]) {
                            t.z_mal++;
                            break;
                        }
            }
            free(efb), free(dst), free(tras), free(zp), free(ztp), free(z), free(zt);
        }
        fclose(f);
    }
    closedir(ls);
    printf("comparar %s (modo %s, mutante %s): copias %llu (no hechas por A %llu, XFB sin destino volcado %llu, sin PNG %llu); rect distinto %llu, tamaño distinto %llu; texeles %llu, distintos %llu "
           "(de ellos ±1 con dudosos %llu; máx. %llu) en %llu copias; dudosos del oráculo %llu; EFB tras borrado distinto en %llu de %llu; Z %llu\n",
           dir, modo == GXCR_GX ? "gx" : "aurora", gxcopia_ref_mutante_nombre(gxcopia_ref_mutante), (unsigned long long)t.copias,
           (unsigned long long)t.no_hechas, (unsigned long long)t.xfb_sin_dst, (unsigned long long)t.sin_png, (unsigned long long)t.rect_mal, (unsigned long long)t.tam_mal, (unsigned long long)t.texeles,
           (unsigned long long)t.tex_mal, (unsigned long long)t.tex_mal_dudosos, (unsigned long long)t.max_dif, (unsigned long long)t.copias_mal,
           (unsigned long long)t.dudosos, (unsigned long long)t.efb_mal, (unsigned long long)t.borradas, (unsigned long long)t.z_mal);
    if (t.copias == 0) return 77;
    return t.rect_mal || t.tam_mal || t.tex_mal || t.efb_mal || t.z_mal || t.sin_png ? 1 : 0;
}
#endif

#ifdef GXCOPIA_CON_A
/* ------------------------------------------------------------------ sintético frente a A (GL) ---- */
static int egl_iniciar(void) { /* como port/tests/gxgl_render.c: EGL_MESA_platform_surfaceless, sin superficie */
    PFNEGLGETPLATFORMDISPLAYEXTPROC gpd = (PFNEGLGETPLATFORMDISPLAYEXTPROC)eglGetProcAddress("eglGetPlatformDisplayEXT");
    EGLDisplay dpy = gpd ? gpd(EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, NULL) : EGL_NO_DISPLAY;
    const EGLint at[] = {EGL_SURFACE_TYPE, EGL_PBUFFER_BIT, EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT, EGL_NONE};
    const EGLint ca[] = {EGL_CONTEXT_MAJOR_VERSION, 2, EGL_NONE};
    EGLConfig cfg;
    EGLContext ctx;
    EGLint n = 0;
    if (dpy == EGL_NO_DISPLAY || !eglInitialize(dpy, NULL, NULL)) return 0;
    if (!eglChooseConfig(dpy, at, &cfg, 1, &n) || n < 1) return 0;
    if (!eglBindAPI(EGL_OPENGL_ES_API)) return 0;
    ctx = eglCreateContext(dpy, cfg, EGL_NO_CONTEXT, ca);
    return ctx != EGL_NO_CONTEXT && eglMakeCurrent(dpy, EGL_NO_SURFACE, EGL_NO_SURFACE, ctx);
}
/* un EFB al azar con zonas lisas (degradados: los redondeos de la caja y de la intensidad caen en todos los restos) y ruido */
static void efb_azar(uint8_t* p, uint32_t W, uint32_t H) {
    const uint32_t modo = az() % 3u, a = az(), b = az();
    uint32_t x, y, k;
    for (y = 0; y < H; y++)
        for (x = 0; x < W; x++)
            for (k = 0; k < 4u; k++) {
                uint8_t* q = p + ((size_t)y * W + x) * 4u + k;
                if (modo == 0) *q = (uint8_t)az();
                else if (modo == 1) *q = (uint8_t)((x * (1u + ((a >> (k * 4)) & 3u)) + y * (1u + ((b >> (k * 4)) & 3u)) + k * 61u) & 0xFFu);
                else *q = (uint8_t)(((x / (1u + (a & 7u))) * 37u + (y / (1u + (b & 7u))) * 91u + k * 53u + (az() & 3u)) & 0xFFu);
            }
}
static int sintetico(uint32_t n, float escala, float aspecto, int modo, int anti) {
    static const int fmts[] = {GXCR_I4, GXCR_I8, GXCR_IA4, GXCR_IA8, GXCR_RGB565, GXCR_RGB5A3, GXCR_RGBA8, GXCR_R4, GXCR_RA4, GXCR_RA8,
                               GXCR_A8, GXCR_R8, GXCR_G8, GXCR_B8, GXCR_RG8, GXCR_GB8};
    uint32_t W, H, it, hechas = 0, rect_mal = 0, tam_mal = 0, copias_mal = 0, efb_mal = 0, fallos = 0, por_fmt_mal[64], por_fmt_max[64];
    uint64_t texeles = 0, tex_mal = 0, dudosos = 0, maxd = 0;
    static uint64_t hist_menos[256], hist_mas[256];
    GxEstado es;
    GxGl g;
    GxGlCfg cfg;
    uint8_t *efb, *tras_a, *tras_b, *dst_a, *dst_b, *mapa_dud;
    uint64_t tex_mal_dud = 0;
    memset(por_fmt_mal, 0, sizeof por_fmt_mal);
    memset(por_fmt_max, 0, sizeof por_fmt_max);
    gxgl_tam(escala, aspecto, &W, &H);
    if (!egl_iniciar()) return fprintf(stderr, "gxcopia_gl: sin EGL sin superficie / GLES 2 (salta)\n"), 77;
    memset(&cfg, 0, sizeof cfg);
    cfg.ancho = W, cfg.alto = H, cfg.esc_x = (float)W / 640.f, cfg.esc_y = (float)H / 480.f;
    cfg.copias = 1, cfg.antiparpadeo = (uint8_t)anti, cfg.copia_aurora = (uint8_t)(modo == GXCR_AURORA);
    gxestado_iniciar(&es);
    if (gxgl_iniciar(&g, &cfg, &es) != 0) return fprintf(stderr, "gxcopia_gl: gxgl_iniciar: %s\n", g.error_txt), 1;
    efb = (uint8_t*)malloc((size_t)W * H * 4u), tras_a = (uint8_t*)malloc((size_t)W * H * 4u), tras_b = (uint8_t*)malloc((size_t)W * H * 4u);
    dst_a = (uint8_t*)malloc((size_t)W * H * 4u * 2u), dst_b = (uint8_t*)malloc((size_t)W * H * 4u * 2u);
    mapa_dud = (uint8_t*)calloc((size_t)W * H * 2u, 1);
    for (it = 0; it < n; it++) {
        uint32_t bp[256], x, y, w, h, fmt, pf, inten, mip, DW = 0, DH = 0, i;
        GxCopiaRef c;
        long dud;
        uint64_t malas = 0;
        uint32_t maxd_copia = 0;
        memset(bp, 0, sizeof bp);
        efb_azar(efb, W, H);
        fmt = (uint32_t)fmts[az() % (sizeof fmts / sizeof fmts[0])];
        mip = az() & 1u;
        /* rectángulos: la mitad pequeños y en cualquier sitio (también pegados al borde), algunos de pantalla entera */
        if ((az() & 7u) == 0) x = 0, y = 0, w = 640, h = 480;
        else {
            w = 1u + az() % 300u, h = 1u + az() % 300u;
            if (mip) w = (w + 1u) & ~1u, h = (h + 1u) & ~1u;
            x = az() % (641u - (w < 640u ? w : 640u)), y = az() % (481u - (h < 480u ? h : 480u));
            if (w > 640u - x) w = 640u - x;
            if (h > 480u - y) h = 480u - y;
            if (mip && (w < 2u || h < 2u)) w = h = 2u, x = x > 638u ? 638u : x, y = y > 478u ? 478u : y;
        }
        inten = (fmt & 0x20u) == 0 && (fmt & 0xFu) <= 3u;
        pf = fmt & 0xFu;
        bp[0x43] = (az() % 3u == 0) ? 1u : 0u; /* RGBA6_Z24 un tercio de las veces */
        bp[0x41] = az() & 0x18u, bp[0x40] = (az() & 0x10u) | 1u | (7u << 1);
        bp[0x4F] = az() & 0xFFFFu, bp[0x50] = az() & 0xFFFFu, bp[0x51] = az() & 0xFFFFFFu;
        bp[0x49] = x | y << 10, bp[0x4A] = (w - 1u) | (h - 1u) << 10, bp[0x4B] = (0x00C00000u + (az() % 8u) * 0x40000u) >> 5;
        bp[0x53] = az() & 0xFFFFFFu, bp[0x54] = az() & 0x3FFFFu;
        if ((az() & 3u) == 0) bp[0x53] = 8u | 8u << 6 | 10u << 12 | 12u << 18, bp[0x54] = 10u | 8u << 6 | 8u << 12; /* el del juego */
        bp[0x52] = (az() & 3u) | (((pf >> 3) & 1u) << 3) | ((pf & 7u) << 4) | (mip << 9) | ((az() & 1u) << 11) | (inten ? 3u : 2u) << 15;
        if (gxcopia_ref_describir(bp, W, H, 640, 480, 1, anti, &c) != 0) continue;
        bp[0x4D] = c.paso_esperado;
        gxcopia_ref_describir(bp, W, H, 640, 480, 1, anti, &c);
        memcpy(tras_b, efb, (size_t)W * H * 4u);
        if (gxgl_copia_probar(&g, bp, efb, NULL, W, H, dst_a, &DW, &DH, tras_a, NULL) != 0) {
            if (fallos++ < 5) fprintf(stderr, "gxcopia_gl: gxgl_copia_probar falla (%s %ux%u): %s\n", gxcopia_ref_nombre(c.fmt), w, h, g.error_txt);
            continue;
        }
        hechas++;
        if (DW != c.DW || DH != c.DH) {
            tam_mal++;
            if (tam_mal <= 5) fprintf(stderr, "gxcopia_gl: destino A %ux%u B %ux%u (%u,%u %ux%u)\n", DW, DH, c.DW, c.DH, x, y, w, h);
            continue;
        }
        gxcopia_ref_mapa_dudosos = mapa_dud;
        dud = gxcopia_ref_copiar(&c, modo, efb, NULL, dst_b);
        gxcopia_ref_mapa_dudosos = NULL;
        dudosos += dud > 0 ? (uint64_t)dud : 0u;
        for (i = 0; i < c.DW * c.DH; i++) {
            int k, m = 0;
            for (k = 0; k < 4; k++) {
                const int d = abs((int)dst_a[i * 4u + k] - (int)dst_b[i * 4u + k]);
                if (d > m) m = d;
            }
            if (m && !c.lineal) { /* diagnóstico: en las 1:1 (NEAREST), por valor del oráculo, cuántas veces A da uno menos / uno más */
                int k;
                for (k = 0; k < 4; k++) {
                    const int d = (int)dst_a[i * 4u + k] - (int)dst_b[i * 4u + k];
                    if (d == -1) hist_menos[dst_b[i * 4u + k]]++;
                    else if (d == 1) hist_mas[dst_b[i * 4u + k]]++;
                }
            }
            if (m && mapa_dud[i]) tex_mal_dud++;
            if (m) {
                if (malas == 0 && copias_mal < 8)
                    fprintf(stderr, "gxcopia_gl: %s caja%u K %.4fx%.4f rect (%u,%u %ux%u) → físico (%d,%d %dx%d) dst %ux%u: texel (%u,%u) A %u,%u,%u,%u B %u,%u,%u,%u "
                                    "(alfa EFB %u, filtro %u, lineal %u)\n", gxcopia_ref_nombre(c.fmt), mip, (double)c.ex, (double)c.ey, x, y, w, h,
                            c.rx, c.ry, c.rw, c.rh, c.DW, c.DH, i % c.DW, i / c.DW, dst_a[i * 4u], dst_a[i * 4u + 1u], dst_a[i * 4u + 2u],
                            dst_a[i * 4u + 3u], dst_b[i * 4u], dst_b[i * 4u + 1u], dst_b[i * 4u + 2u], dst_b[i * 4u + 3u], c.efb_alfa, c.filtro, c.lineal);
                malas++;
                if ((uint64_t)m > maxd) maxd = (uint64_t)m;
                if ((uint32_t)m > maxd_copia) maxd_copia = (uint32_t)m;
            }
        }
        texeles += (uint64_t)c.DW * c.DH, tex_mal += malas;
        if (malas) copias_mal++, por_fmt_mal[(unsigned)c.fmt & 63u]++;
        if (malas && maxd_copia > por_fmt_max[(unsigned)c.fmt & 63u]) por_fmt_max[(unsigned)c.fmt & 63u] = maxd_copia;
        gxcopia_ref_borrar(&c, tras_b, NULL);
        for (i = 0; i < W * H * 4u; i++) {
            if ((i & 3u) == 3u && !c.efb_alfa) continue;
            if (tras_a[i] != tras_b[i]) {
                if (efb_mal++ < 5)
                    fprintf(stderr, "gxcopia_gl: EFB de después distinto en (%u,%u) canal %u: A %u B %u (borrar %u máscaras %u%u%u rect %d,%d %dx%d)\n",
                            (i / 4u) % W, (i / 4u) / W, i & 3u, tras_a[i], tras_b[i], c.borrar, c.borra_rgb, c.borra_a, c.borra_z, c.rx, c.ry, c.rw, c.rh);
                break;
            }
        }
    }
    printf("sintetico (escala %g, aspecto %g, EFB %ux%u, modo %s, antiparpadeo %d, mutante %s): %u copias; tamaño distinto %u; texeles %llu, distintos %llu "
           "(máx. %llu; de ellos en texeles dudosos %llu) en %u copias; dudosos del oráculo %llu; EFB de después distinto en %u; fallos de A %u\n",
           (double)escala, (double)aspecto, W, H, modo == GXCR_GX ? "gx" : "aurora", anti, gxcopia_ref_mutante_nombre(gxcopia_ref_mutante), hechas,
           tam_mal, (unsigned long long)texeles, (unsigned long long)tex_mal, (unsigned long long)maxd, (unsigned long long)tex_mal_dud, copias_mal, (unsigned long long)dudosos,
           efb_mal, fallos);
    if (getenv("GXCOPIA_HIST")) { /* diagnóstico */
        printf("  1:1, A − B = −1 por valor de B:");
        for (it = 0; it < 256u; it++)
            if (hist_menos[it]) printf(" %u:%llu", it, (unsigned long long)hist_menos[it]);
        printf("\n  1:1, A − B = +1 por valor de B:");
        for (it = 0; it < 256u; it++)
            if (hist_mas[it]) printf(" %u:%llu", it, (unsigned long long)hist_mas[it]);
        printf("\n");
    }
    for (it = 0; it < 64u; it++)
        if (por_fmt_mal[it]) printf("  %s: %u copias distintas (máx. %u)\n", gxcopia_ref_nombre((int)it), por_fmt_mal[it], por_fmt_max[it]);
    gxgl_cerrar(&g);
    gxestado_cerrar(&es);
    free(efb), free(tras_a), free(tras_b), free(dst_a), free(dst_b), free(mapa_dud);
    (void)rect_mal;
    return tam_mal || tex_mal || efb_mal || fallos ? 1 : 0;
}
#endif

int main(int argc, char** argv) {
    int a, modo_censo = 0, modo = GXCR_AURORA, anti = 0, verbo = 1, mal = 0, abiertos = 0;
    long nprop = -1, nsint = -1;
    float escala = 1.f, aspecto = 0.f;
    const char* dir_cmp = NULL;
    char** rutas = NULL;
    size_t n_rutas = 0, cap = 0, i;
    for (a = 1; a < argc; a++) {
        if (!strcmp(argv[a], "--censo")) modo_censo = 1;
        else if (!strcmp(argv[a], "--propio") && a + 1 < argc) nprop = atol(argv[++a]);
        else if (!strcmp(argv[a], "--semilla") && a + 1 < argc) g_s ^= strtoull(argv[++a], NULL, 0) * 0x2545F4914F6CDD1Dull;
        else if (!strcmp(argv[a], "--comparar") && a + 1 < argc) dir_cmp = argv[++a];
        else if (!strcmp(argv[a], "--modo") && a + 1 < argc) modo = !strcmp(argv[++a], "gx") ? GXCR_GX : GXCR_AURORA;
        else if (!strcmp(argv[a], "--mutante") && a + 1 < argc) gxcopia_ref_mutante = atoi(argv[++a]);
        else if (!strcmp(argv[a], "--antiparpadeo")) anti = 1;
        else if (!strcmp(argv[a], "--pesos") && a + 1 < argc) gxcopia_ref_pesos = atoi(argv[++a]);
        else if (!strcmp(argv[a], "--pesos-trunca")) gxcopia_ref_pesos_trunca = 1;
        else if (!strcmp(argv[a], "--sintetico") && a + 1 < argc) nsint = atol(argv[++a]);
        else if (!strcmp(argv[a], "--escala") && a + 1 < argc) escala = (float)atof(argv[++a]);
        else if (!strcmp(argv[a], "--aspecto") && a + 1 < argc) {
            const char* x = argv[++a];
            const char* dp = strchr(x, ':');
            aspecto = dp ? (float)(atof(x) / atof(dp + 1)) : (float)atof(x);
        }
        else if (!strcmp(argv[a], "--verbo") && a + 1 < argc) verbo = atoi(argv[++a]);
        else if (!strcmp(argv[a], "--lista") && a + 1 < argc) {
            FILE* l = fopen(argv[++a], "r");
            char s[2048];
            if (l == NULL) { fprintf(stderr, "gxcopia_red: no puedo abrir %s\n", argv[a]); return 2; }
            while (fgets(s, sizeof s, l)) {
                const size_t n = strcspn(s, "\r\n");
                s[n] = 0;
                if (!n || s[0] == '#') continue;
                if (n_rutas == cap) rutas = (char**)realloc(rutas, (cap = cap ? 2u * cap : 64u) * sizeof *rutas);
                rutas[n_rutas] = (char*)malloc(n + 1);
                memcpy(rutas[n_rutas++], s, n + 1);
            }
            fclose(l);
        } else if (argv[a][0] == '-') {
            fprintf(stderr, "uso: %s --censo [--lista F] FICHERO.dff… | --propio N [--semilla S] | --comparar DIR [--modo gx|aurora] [--mutante K] "
                            "[--antiparpadeo] [--verbo V]\n", argv[0]);
            return 2;
        } else {
            const size_t n = strlen(argv[a]);
            if (n_rutas == cap) rutas = (char**)realloc(rutas, (cap = cap ? 2u * cap : 64u) * sizeof *rutas);
            rutas[n_rutas] = (char*)malloc(n + 1);
            memcpy(rutas[n_rutas++], argv[a], n + 1);
        }
    }
    if (nprop >= 0) return propio((uint32_t)nprop);
    if (nsint >= 0) {
#ifdef GXCOPIA_CON_A
        return sintetico((uint32_t)nsint, escala, aspecto, modo, anti);
#else
        (void)escala, (void)aspecto;
        fprintf(stderr, "gxcopia_red: --sintetico necesita gxgl (gxcopia_gl)\n");
        return 2;
#endif
    }
    if (dir_cmp) {
#ifdef GXCOPIA_PNG
        return comparar(dir_cmp, modo, anti, verbo);
#else
        (void)modo, (void)anti, (void)verbo;
        fprintf(stderr, "gxcopia_red: --comparar necesita libpng (GXCOPIA_PNG)\n");
        return 2;
#endif
    }
    if (!modo_censo) {
        fprintf(stderr, "gxcopia_red: --censo, --propio o --comparar\n");
        return 2;
    }
    printf("#id\tframe\tn\ttipo\tfmt\tcaja\tborra(rgb,a,z)\tx\ty\tw\th\tdw\tdh\tfis\tpaso\tpaso_esperado\tgamma\tescala_y\tyscale\tclamp\tf2f\tpix\tvf\tcpv\n");
    for (i = 0; i < n_rutas; i++) {
        Dff d;
        char id[512];
        const char* s = rutas[i];
        size_t k = 0;
        if (dff_abrir(&d, rutas[i]) != DFF_OK) {
            fprintf(stderr, "gxcopia_red: %s: %s\n", rutas[i], d.error);
            mal = 1;
            continue;
        }
        abiertos++;
        if (!strncmp(s, "build/", 6)) s += 6;
        for (; *s && k + 1 < sizeof id; s++) id[k++] = *s == '/' ? '_' : *s;
        id[k] = 0;
        if (k > 4 && !strcmp(id + k - 4, ".dff")) id[k - 4] = 0;
        memset(&C, 0, sizeof C);
        g_id = id, g_ndest = 0;
        censar(&d, 1);
        censar(&d, 2);
        dff_cerrar(&d);
        {
            uint32_t q;
            for (q = 0; q < g_ndest; q++) /* por destino: física, formato, tamaño, copias, lecturas en el mismo frame / en otro */
                printf("#dest\t%s\t%08x\t%s\t%ux%u\tcopias %u\tlee_mismo %u\tlee_otro %u\tlee_antes %u\n", id, (unsigned)g_dest[q].fis,
                       gxcopia_ref_nombre((int)g_dest[q].fmt), g_dest[q].dw, g_dest[q].dh, g_dest[q].copias, g_dest[q].lect_mismo, g_dest[q].lect_sig,
                       g_dest[q].lect_antes);
        }
        resumen(id, &C);
        if (C.desconocido) mal = 1;
        sumar(&T, &C);
        free(rutas[i]);
    }
    free(rutas), free(g_dest);
    if (!abiertos) {
        fprintf(stderr, "gxcopia_red: ningún .dff (son datos del juego: no se versionan)\n");
        return 77;
    }
    resumen("TOTAL", &T);
    return mal;
}
