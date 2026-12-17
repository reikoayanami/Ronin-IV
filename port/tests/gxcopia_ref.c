/* RKO (03/12/26 01:26) — T9.11 (B): el oráculo de las copias del EFB (contrato y fuentes en gxcopia_ref.h). C99, sin GL ni nada de gxgl. */
#include "gxcopia_ref.h"

#include <math.h>
#include <stddef.h>
#include <string.h>

/* aurora hace el rectángulo en float (gx_shared.cpp): con x87 (i686) los intermedios irían en 80 bits; así se redondea a float en cada paso */
static float f32(float v) {
    volatile float t = v;
    return t;
}
static int32_t lim(int32_t v, int32_t a, int32_t b) { return v < a ? a : v > b ? b : v; }

int gxcopia_ref_mutante = GXCR_M_NADA;
int gxcopia_ref_pesos = 0, gxcopia_ref_pesos_trunca = 0;
uint8_t* gxcopia_ref_mapa_dudosos = NULL;
const char* gxcopia_ref_mutante_nombre(int m) {
    static const char* const n[GXCR_M_N] = {"ninguno", "sin_doceavo", "caja_redondea", "alfa_efb", "q4_redondea", "borra_sin_mascara",
                                            "dst_logico", "cercano", "y709", "sin_clamp", "borra_sin_recorte"};
    return m >= 0 && m < GXCR_M_N ? n[m] : "?";
}

const char* gxcopia_ref_nombre(int fmt) {
    switch (fmt) {
    case GXCR_I4: return "I4";
    case GXCR_I8: return "I8";
    case GXCR_IA4: return "IA4";
    case GXCR_IA8: return "IA8";
    case GXCR_RGB565: return "RGB565";
    case GXCR_RGB5A3: return "RGB5A3";
    case GXCR_RGBA8: return "RGBA8";
    case GXCR_R4: return "R4";
    case GXCR_RA4: return "RA4";
    case GXCR_RA8: return "RA8";
    case GXCR_YUVA8: return "YUVA8";
    case GXCR_A8: return "A8";
    case GXCR_R8: return "R8";
    case GXCR_G8: return "G8";
    case GXCR_B8: return "B8";
    case GXCR_RG8: return "RG8";
    case GXCR_GB8: return "GB8";
    case GXCR_Z8: return "Z8";
    case GXCR_Z16: return "Z16";
    case GXCR_Z24X8: return "Z24X8";
    case GXCR_Z4: return "Z4";
    case GXCR_Z8M: return "Z8M";
    case GXCR_Z8L: return "Z8L";
    case GXCR_Z16L: return "Z16L";
    default: return "?";
    }
}

/* el formato de la copia desde el PE de BP 0x52 (bit 3 y bits 4-6), el bit de intensidad (15) y si es de Z (BP 0x43 = Z24): el SDK
 * GXSetTexCopyDst lo escribe como fmt & 0xF (Z16 0x13 → 0xB), bits 15-16 = 3 en I4/I8/IA4/IA8/YUVA8 y cpTexZ = fmt & 0x10 */
static int formato(unsigned pf, unsigned inten, unsigned z) {
    if (z) {
        switch (pf) {
        case 0x0: return GXCR_Z4;
        case 0x1: return GXCR_Z8;
        case 0x6: return GXCR_Z24X8;
        case 0x9: return GXCR_Z8M;
        case 0xA: return GXCR_Z8L;
        case 0xB: return GXCR_Z16;
        case 0xC: return GXCR_Z16L;
        default: return GXCR_DESCONOCIDO;
        }
    }
    if (inten) {
        switch (pf) {
        case 0x0: return GXCR_I4;
        case 0x1: return GXCR_I8;
        case 0x2: return GXCR_IA4;
        case 0x3: return GXCR_IA8;
        case 0x6: return GXCR_YUVA8;
        default: return GXCR_DESCONOCIDO;
        }
    }
    switch (pf) {
    case 0x0: return GXCR_R4;
    case 0x2: return GXCR_RA4;
    case 0x3: return GXCR_RA8;
    case 0x4: return GXCR_RGB565;
    case 0x5: return GXCR_RGB5A3;
    case 0x6: return GXCR_RGBA8;
    case 0x7: return GXCR_A8;
    case 0x8: return GXCR_R8;
    case 0x9: return GXCR_G8;
    case 0xA: return GXCR_B8;
    case 0xB: return GXCR_RG8;
    case 0xC: return GXCR_GB8;
    default: return GXCR_DESCONOCIDO; /* 0x1 sin intensidad: ningún formato del SDK lo da */
    }
}

/* el paso (BP 0x4D) que escribe GXSetTexCopyDst: __GetImageTileCount (teselas de 8×8 en 4 bits, 8×4 en 8 bits, 4×4 en 16 y 32; RGBA8 y
 * Z24X8: dos líneas de 32 bytes por tesela) */
static uint32_t paso_de(int fmt, uint32_t dw) {
    uint32_t tw, cmp = 1;
    switch (fmt) {
    case GXCR_I4: case GXCR_R4: case GXCR_Z4: tw = 8; break;
    case GXCR_I8: case GXCR_IA4: case GXCR_RA4: case GXCR_A8: case GXCR_R8: case GXCR_G8: case GXCR_B8: case GXCR_Z8: case GXCR_Z8M:
    case GXCR_Z8L: tw = 8; break;
    case GXCR_RGBA8: case GXCR_Z24X8: tw = 4, cmp = 2; break;
    case GXCR_IA8: case GXCR_RA8: case GXCR_RGB565: case GXCR_RGB5A3: case GXCR_RG8: case GXCR_GB8: case GXCR_Z16: case GXCR_Z16L: tw = 4; break;
    default: return 0;
    }
    return (dw + tw - 1u) / tw * cmp;
}

int gxcopia_ref_describir(const uint32_t bp[256], uint32_t W, uint32_t H, uint32_t lw, uint32_t lh, int interna, int antiparpadeo,
                          GxCopiaRef* c) {
    const uint32_t v = bp[0x52], s0 = bp[0x49], s1 = bp[0x4A];
    float sx, sy, oxf, oyf;
    int32_t l, t, r, b;
    memset(c, 0, sizeof *c);
    c->cpv = v;
    c->clamp = (uint8_t)(v & 3u);
    c->pf = (uint8_t)((((v >> 3) & 1u) << 3) | ((v >> 4) & 7u));
    c->gamma = (uint8_t)((v >> 7) & 3u);
    c->mip = (uint8_t)((v >> 9) & 1u);
    c->escala_y = (uint8_t)((v >> 10) & 1u);
    c->borrar = (uint8_t)((v >> 11) & 1u);
    c->f2f = (uint8_t)((v >> 12) & 3u);
    c->pantalla = (uint8_t)((v >> 14) & 1u);
    c->intensidad = (uint8_t)((v >> 15) & 1u);
    c->pix_fmt = (uint8_t)(bp[0x43] & 7u);
    c->efb_alfa = c->pix_fmt == 1u; /* RGBA6_Z24 (aurora efb_has_alpha) */
    c->z = !c->pantalla && c->pix_fmt == 3u;
    c->fmt = c->pantalla ? GXCR_DESCONOCIDO : formato(c->pf, c->intensidad, c->z);
    c->x = s0 & 0x3FFu, c->y = (s0 >> 10) & 0x3FFu;
    c->w = (s1 & 0x3FFu) + 1u, c->h = ((s1 >> 10) & 0x3FFu) + 1u;
    c->dw = c->mip && !c->pantalla ? c->w / 2u : c->w;
    c->dh = c->mip && !c->pantalla ? c->h / 2u : c->h;
    c->fis = (bp[0x4B] & 0x1FFFFFu) << 5;
    c->paso = bp[0x4D] & 0x3FFu;
    c->paso_esperado = c->pantalla ? (c->w * 2u + 31u) / 32u : paso_de(c->fmt, c->dw); /* XFB: GXSetDispCopyDst, ancho·2/32 */
    c->yscale = bp[0x4E] & 0x1FFu;
    /* borrado: GXCopyTex/GXCopyDisp escriben antes zmode y cmode0 (comparar siempre, sin mezcla); las máscaras siguen las del juego */
    c->borra_rgb = (uint8_t)((bp[0x41] >> 3) & 1u);
    c->borra_a = (uint8_t)(((bp[0x41] >> 4) & 1u) && c->efb_alfa);
    c->borra_z = (uint8_t)((bp[0x40] >> 4) & 1u);
    c->clr[0] = (uint8_t)(bp[0x4F] & 0xFFu), c->clr[3] = (uint8_t)((bp[0x4F] >> 8) & 0xFFu);
    c->clr[2] = (uint8_t)(bp[0x50] & 0xFFu), c->clr[1] = (uint8_t)((bp[0x50] >> 8) & 0xFFu);
    c->clr_z = bp[0x51] & 0xFFFFFFu;
    /* el filtro vertical (aurora resolve_pass_into, como lo combina la GC: 0+1 arriba, 2+3+4 centro, 5+6 abajo; 6 bits cada uno) */
    c->vf[0] = (bp[0x53] & 0x3Fu) + ((bp[0x53] >> 6) & 0x3Fu);
    c->vf[1] = ((bp[0x53] >> 12) & 0x3Fu) + ((bp[0x53] >> 18) & 0x3Fu) + (bp[0x54] & 0x3Fu);
    c->vf[2] = ((bp[0x54] >> 6) & 0x3Fu) + ((bp[0x54] >> 12) & 0x3Fu);
    c->filtro = (uint8_t)(antiparpadeo && (c->vf[0] | c->vf[1] | c->vf[2]) != 0);
    /* lo físico: map_logical_copy_rect (con el 1/12 de píxel, kPixelCenterOffset) */
    c->W = W, c->H = H, c->lw = lw, c->lh = lh;
    sx = f32((float)W / (float)lw), sy = f32((float)H / (float)lh);
    c->ex = sx, c->ey = sy;
    {
        const float d = gxcopia_ref_mutante == GXCR_M_SIN_DOCEAVO ? 0.f : f32(1.f / 12.f);
        oxf = f32((float)c->x - d);
        oyf = f32((float)c->y - d);
    }
    l = lim((int32_t)ceilf(f32(f32(oxf * sx) - 0.5f)), 0, (int32_t)W);
    t = lim((int32_t)ceilf(f32(f32(oyf * sy) - 0.5f)), 0, (int32_t)H);
    r = lim((int32_t)ceilf(f32(f32(f32(oxf + (float)c->w) * sx) - 0.5f)), 0, (int32_t)W);
    b = lim((int32_t)ceilf(f32(f32(f32(oyf + (float)c->h) * sy) - 0.5f)), 0, (int32_t)H);
    if (r <= l) r = l + 1 < (int32_t)W ? l + 1 : (int32_t)W;
    if (b <= t) b = t + 1 < (int32_t)H ? t + 1 : (int32_t)H;
    c->rx = l, c->ry = t, c->rw = r - l > 0 ? r - l : 0, c->rh = b - t > 0 ? b - t : 0;
    /* el destino: copy_tex (con mipmap y sin «interna» que reduzca, el tamaño lógico; si no, scale_copy_dst: lround(lógico·escala), mínimo 1) */
    {
        const int reduce = c->dw < c->w || c->dh < c->h;
        if (gxcopia_ref_mutante == GXCR_M_DST_LOGICO) interna = 0;
        if (c->mip && !(interna && reduce)) {
            c->DW = c->dw, c->DH = c->dh;
        } else {
            const long a = lroundf(f32((float)c->dw * sx)), bb = lroundf(f32((float)c->dh * sy));
            c->DW = a > 1 ? (uint32_t)a : 1u, c->DH = bb > 1 ? (uint32_t)bb : 1u;
        }
    }
    c->lineal = (uint8_t)(c->DW != (uint32_t)c->rw || c->DH != (uint32_t)c->rh);
    if (gxcopia_ref_mutante == GXCR_M_CERCANO) c->lineal = 0;
    return c->fmt == GXCR_DESCONOCIDO && !c->pantalla ? -1 : 0;
}

/* una toma del EFB (en [0, 1]) en la posición (px, py) en texeles (el centro del texel k está en k + 0,5); LINEAR con borde = el último */
static void toma(const GxCopiaRef* c, const uint8_t* rgba, double px, double py, double o[4]) {
    const int32_t W = (int32_t)c->W, H = (int32_t)c->H;
    unsigned k;
    if (!c->lineal) {
        const int32_t x = lim((int32_t)floor(px), 0, W - 1), y = lim((int32_t)floor(py), 0, H - 1);
        const uint8_t* p = rgba + ((size_t)y * (size_t)W + (size_t)x) * 4u;
        for (k = 0; k < 4u; k++) o[k] = p[k] / 255.0;
        return;
    } else {
        const double tx = px - 0.5, ty = py - 0.5, x0 = floor(tx), y0 = floor(ty);
        double fx = tx - x0, fy = ty - y0;
        if (gxcopia_ref_pesos > 0) { /* la precisión del filtro de la GPU: pesos en 1/2^k (k = gxcopia_ref_pesos), redondeados o truncados */
            const double q = ldexp(1.0, gxcopia_ref_pesos);
            fx = (gxcopia_ref_pesos_trunca ? floor(fx * q) : floor(fx * q + 0.5)) / q;
            fy = (gxcopia_ref_pesos_trunca ? floor(fy * q) : floor(fy * q + 0.5)) / q;
        }
        const int32_t xa = lim((int32_t)x0, 0, W - 1), xb = lim((int32_t)x0 + 1, 0, W - 1);
        const int32_t ya = lim((int32_t)y0, 0, H - 1), yb = lim((int32_t)y0 + 1, 0, H - 1);
        const uint8_t* p00 = rgba + ((size_t)ya * (size_t)W + (size_t)xa) * 4u;
        const uint8_t* p10 = rgba + ((size_t)ya * (size_t)W + (size_t)xb) * 4u;
        const uint8_t* p01 = rgba + ((size_t)yb * (size_t)W + (size_t)xa) * 4u;
        const uint8_t* p11 = rgba + ((size_t)yb * (size_t)W + (size_t)xb) * 4u;
        for (k = 0; k < 4u; k++)
            o[k] = ((1 - fx) * (1 - fy) * p00[k] + fx * (1 - fy) * p10[k] + (1 - fx) * fy * p01[k] + fx * fy * p11[k]) / 255.0;
    }
}

/* la toma (a, b) del texel (i, j) con el bilineal a mano en float32, en el orden convenido con A (AVISOS 01:46):
 * hx = rect_w/DW; px = rect_x + (i + 0,5)·hx + ((a + 0,5)/n − 0,5)·hx; t = px − 0,5; x0 = floor(t); w = t − x0; texeles x0, x0+1 recortados;
 * v = (1−wy)·((1−wx)·T00 + wx·T10) + wy·((1−wx)·T01 + wx·T11), T = byte/255 */
static int g_dud_coord;
static void toma_f32(const GxCopiaRef* c, const uint8_t* rgba, uint32_t i, uint32_t j, int a, int b, int nx, int ny, float dy, const float* cly,
                     float o[4]) {
    const float hx = f32((float)c->rw / (float)c->DW), hy = f32((float)c->rh / (float)c->DH);
    const float px = f32(f32((float)c->rx + f32(f32((float)i + 0.5f) * hx)) + f32(f32(f32(f32((float)a + 0.5f) / (float)nx) - 0.5f) * hx));
    float py = f32(f32(f32((float)c->ry + f32(f32((float)j + 0.5f) * hy)) + f32(f32(f32(f32((float)b + 0.5f) / (float)ny) - 0.5f) * hy)) + dy);
    if (cly != NULL) py = py < cly[0] ? cly[0] : py > cly[1] ? cly[1] : py;
    {
    const float tx = f32(px - 0.5f), ty = f32(py - 0.5f), x0 = floorf(tx), y0 = floorf(ty), wx = f32(tx - x0), wy = f32(ty - y0);
    /* dudoso de coordenada: la toma a menos de 1e-4 px del centro de un texel (un ulp distinto en la GPU cambia los texeles de la mezcla;
     * con peso ≈ 0 no importa salvo que el ulp cruce el entero: floor(t) salta y w pasa de ≈ 1 a ≈ 0, el mismo valor salvo redondeo) */
    if ((wx != 0.f && (wx < 1e-4f || 1.f - wx < 1e-4f)) || (wy != 0.f && (wy < 1e-4f || 1.f - wy < 1e-4f))) g_dud_coord = 1;
    const int32_t W = (int32_t)c->W, H = (int32_t)c->H;
    const int32_t xa = lim((int32_t)x0, 0, W - 1), xb = lim((int32_t)x0 + 1, 0, W - 1), ya = lim((int32_t)y0, 0, H - 1), yb = lim((int32_t)y0 + 1, 0, H - 1);
    unsigned k;
    for (k = 0; k < 4u; k++) {
        /* T = el byte en float (A lo reconstruye exacto: floor(t·255 + 0,5) de la lectura NEAREST; AVISOS 01:48) */
        const float t00 = (float)rgba[((size_t)ya * (size_t)W + (size_t)xa) * 4u + k], t10 = (float)rgba[((size_t)ya * (size_t)W + (size_t)xb) * 4u + k];
        const float t01 = (float)rgba[((size_t)yb * (size_t)W + (size_t)xa) * 4u + k], t11 = (float)rgba[((size_t)yb * (size_t)W + (size_t)xb) * 4u + k];
        const float f0 = f32(f32(f32(1.f - wx) * t00) + f32(wx * t10)), f1 = f32(f32(f32(1.f - wx) * t01) + f32(wx * t11));
        o[k] = f32(f32(f32(1.f - wy) * f0) + f32(wy * f1));
    }
    }
}

/* floor(v + 0,001) con la cuenta de dudosos: v a menos de GXCR_DUDA de un entero sin serlo (la GPU puede caer al otro lado) */
static double g_duda = GXCR_DUDA; /* RKO (03/12/26 02:47) — T9.11 (R): GXCR_DUDA_LIN en el camino lineal en float32 */
static int suelo(double v, long* dud) {
    /* el salto está en v + 0,001 entero (no en v): ahí es donde un ulp de float de la GPU decide */
    const double w = v + 0.001, d = fabs(w - floor(w + 0.5));
    if (d < g_duda) (*dud)++;
    return (int)floor(v + (gxcopia_ref_mutante == GXCR_M_CAJA_REDONDEA ? 0.5 : 0.001));
}

/* sample_efb (sin filtro) o sample_efb_filtered (con él) del texel (i, j): 4 valores enteros 0-255 (el alfa ya opaco si el EFB no tiene) */
static void muestra(const GxCopiaRef* c, const uint8_t* rgba, uint32_t i, uint32_t j, int out[4], long* dud) {
    const double hx = (double)c->rw / (double)c->DW, hy = (double)c->rh / (double)c->DH;
    const double cx = c->rx + (i + 0.5) * hx, cy = c->ry + (j + 0.5) * hy;
    int nx = (int)ceil(hx - 0.001), ny = (int)ceil(hy - 0.001), fila, k, a, bb;
    int filas[3][4];
    const int nfilas = c->filtro ? 3 : 1;
    nx = nx < 1 ? 1 : nx > 8 ? 8 : nx;
    ny = ny < 1 ? 1 : ny > 8 ? 8 : ny;
    for (fila = 0; fila < nfilas; fila++) {
        /* con el filtro: filas −1, 0, +1 lógicas (ey texeles físicos), la y de cada toma recortada a [arriba + 0,5, abajo − 0,5] */
        const double dy = c->filtro ? (fila - 1) * (double)c->ey : 0.0;
        const double arriba = (c->clamp & 1u) ? (double)(c->ry > 0 ? c->ry : 0) : 0.0;
        const double abajo = (c->clamp & 2u) ? (double)((c->ry + c->rh) < (int32_t)c->H ? (c->ry + c->rh) : (int32_t)c->H) : (double)c->H;
        double acc[4] = {0, 0, 0, 0}, o[4];
        float accf[4] = {0.f, 0.f, 0.f, 0.f};
        for (bb = 0; bb < ny; bb++) {
            for (a = 0; a < nx; a++) {
                double px = cx + ((a + 0.5) / nx - 0.5) * hx, py = cy + ((bb + 0.5) / ny - 0.5) * hy + dy;
                if (c->filtro && gxcopia_ref_mutante != GXCR_M_SIN_CLAMP) py = py < arriba + 0.5 ? arriba + 0.5 : py > abajo - 0.5 ? abajo - 0.5 : py;
                if (gxcopia_ref_pesos < 0 && c->lineal) { /* bilineal a mano en float32 (convenido con A, AVISOS 01:46 y 01:48) */
                    float fo[4], cly[2];
                    cly[0] = f32((float)arriba + 0.5f), cly[1] = f32((float)abajo - 0.5f);
                    toma_f32(c, rgba, i, j, a, bb, nx, ny, c->filtro ? f32((float)(fila - 1) * c->ey) : 0.f,
                             c->filtro && gxcopia_ref_mutante != GXCR_M_SIN_CLAMP ? cly : NULL, fo);
                    for (k = 0; k < 4; k++) accf[k] = f32(accf[k] + fo[k]);
                    continue;
                }
                toma(c, rgba, px, py, o);
                for (k = 0; k < 4; k++) acc[k] += o[k];
            }
        }
        if (gxcopia_ref_pesos < 0 && c->lineal) {
            const float inv = f32(1.f / f32((float)nx * (float)ny));
            g_duda = GXCR_DUDA_LIN;
            for (k = 0; k < 4; k++) filas[fila][k] = suelo((double)f32(accf[k] * inv), dud);
            g_duda = GXCR_DUDA;
        } else
            for (k = 0; k < 4; k++) filas[fila][k] = suelo(acc[k] / (nx * ny) * 255.0, dud);
    }
    if (c->filtro) {
        for (k = 0; k < 3; k++) {
            const int s = (int)((filas[0][k] * (int)c->vf[0] + filas[1][k] * (int)c->vf[1] + filas[2][k] * (int)c->vf[2]) / 64);
            out[k] = s > 255 ? 255 : s;
        }
        out[3] = filas[1][3];
    } else {
        for (k = 0; k < 4; k++) out[k] = filas[0][k];
    }
    if (!c->efb_alfa && gxcopia_ref_mutante != GXCR_M_ALFA_EFB) out[3] = 255;
}

/* la intensidad de aurora (tex_copy_conv.cpp intensity: BT.601, 0,257 R + 0,504 G + 0,098 B + 16/255 sobre [0, 1]) en milésimas de nivel:
 * y·1000 = 257 R + 504 G + 98 B + 16000, exacta en enteros */
static long y_mil(const int c[4]) {
    if (gxcopia_ref_mutante == GXCR_M_Y709) return 183L * c[0] + 614L * c[1] + 62L * c[2] + 16000L;
    return 257L * c[0] + 504L * c[1] + 98L * c[2] + 16000L;
}
/* I8: round(y), el empate hacia arriba (convenido con A: (y·1000 + 500)/1000); un empate exacto es dudoso en la GPU */
static int y8(const int c[4], long* dud) {
    const long m = y_mil(c);
    if (m % 1000L == 500L) (*dud)++;
    return (int)((m + 500L) / 1000L);
}
/* aurora quantize4(v) = floor(16·v)/15, escrito en unorm8: 17·min(floor(16·v), 15) */
static int q4_y(const int c[4], long* dud) { /* v = y/255: floor(16·y·1000/255000) */
    const long m = y_mil(c) * 16L;
    long q = gxcopia_ref_mutante == GXCR_M_Q4_REDONDEA ? (15L * m + 127500L) / 255000L : m / 255000L;
    if (m % 255000L == 0 && q > 0) (*dud)++;
    if (q > 15) q = 15;
    return (int)q * 17;
}
static int q4(int v) { /* v entero 0-255: floor(16·v/255) = v >> 4 (para enteros son iguales: 16·v/255 − v/16 = v/4080 < 1/16) */
    long q = gxcopia_ref_mutante == GXCR_M_Q4_REDONDEA ? (15L * v + 127L) / 255L : 16L * v / 255L;
    if (q > 15) q = 15;
    return (int)q * 17;
}
static int rep5(int v) { v >>= 3; return (v << 3) | (v >> 2); }
static int rep6(int v) { v >>= 2; return (v << 2) | (v >> 4); }

long gxcopia_ref_copiar(const GxCopiaRef* c, int modo, const uint8_t* rgba, const uint32_t* z, uint8_t* dst) {
    long dud = 0;
    uint32_t i, j;
    /* la copia al XFB: aurora no la hace (bp_efb_copy: «display copy is not implemented»); gxgl la guarda RGB (sin el YUV 4:2:2 de GX) para
     * presentarla: el rect físico 1:1 con el alfa opaco y el filtro vertical si va; gamma ≠ 1,0 y la escala Y no se modelan (el juego: 0 y 1,0) */
    if (c->pantalla && (c->gamma != 0 || c->escala_y)) return -1;
    if (!c->pantalla && (c->fmt == GXCR_DESCONOCIDO || c->fmt == GXCR_YUVA8)) return -1; /* YUVA8: aurora no tiene sombreador */
    if (c->z && z == NULL) return -1;
    for (j = 0; j < c->DH; j++) {
        for (i = 0; i < c->DW; i++) {
            uint8_t* d = dst + ((size_t)j * c->DW + i) * 4u;
            int s[4], o[4], k;
            const long dud0 = dud;
            g_dud_coord = 0;
            if (c->z) {
                /* aurora gx_z24: UNA muestra en floor(uv·tamaño) (sin caja), uv del centro del texel de destino */
                const double cx = c->rx + (i + 0.5) * (double)c->rw / (double)c->DW, cy = c->ry + (j + 0.5) * (double)c->rh / (double)c->DH;
                const int32_t x = lim((int32_t)floor(cx), 0, (int32_t)c->W - 1), y = lim((int32_t)floor(cy), 0, (int32_t)c->H - 1);
                const uint32_t zz = z[(size_t)y * c->W + (size_t)x] & 0xFFFFFFu;
                const int hi = (int)(zz >> 16) & 0xFF, mi = (int)(zz >> 8) & 0xFF, lo = (int)zz & 0xFF;
                switch (c->fmt) {
                case GXCR_Z4: o[0] = o[1] = o[2] = o[3] = (int)((zz >> 20) & 0xFu) * 17; break;
                case GXCR_Z8: o[0] = o[1] = o[2] = o[3] = hi; break;
                case GXCR_Z8M: o[0] = o[1] = o[2] = o[3] = mi; break;
                case GXCR_Z8L: o[0] = o[1] = o[2] = o[3] = lo; break;
                case GXCR_Z16: o[0] = o[1] = o[2] = hi, o[3] = mi; break;
                case GXCR_Z16L: o[0] = o[1] = o[2] = mi, o[3] = lo; break;
                default: o[0] = hi, o[1] = mi, o[2] = lo, o[3] = 255; break; /* Z24X8 */
                }
            } else {
                muestra(c, rgba, i, j, s, &dud);
                switch (c->pantalla ? GXCR_RGBA8 : c->fmt) {
                case GXCR_I4: {
                    const int v = modo == GXCR_GX ? (y8(s, &dud) >> 4) * 17 : q4_y(s, &dud);
                    o[0] = o[1] = o[2] = o[3] = v;
                    break;
                }
                case GXCR_I8: o[0] = o[1] = o[2] = o[3] = y8(s, &dud); break;
                case GXCR_IA4: {
                    const int v = modo == GXCR_GX ? (y8(s, &dud) >> 4) * 17 : q4_y(s, &dud);
                    o[0] = o[1] = o[2] = v, o[3] = q4(s[3]);
                    break;
                }
                case GXCR_IA8: o[0] = o[1] = o[2] = y8(s, &dud), o[3] = s[3]; break;
                case GXCR_RGB565:
                    if (modo == GXCR_GX) o[0] = rep5(s[0]), o[1] = rep6(s[1]), o[2] = rep5(s[2]);
                    else o[0] = s[0], o[1] = s[1], o[2] = s[2];
                    o[3] = 255;
                    break;
                case GXCR_RGB5A3:
                    if (modo == GXCR_GX) {
                        if ((s[3] >> 5) == 7) {
                            o[0] = rep5(s[0]), o[1] = rep5(s[1]), o[2] = rep5(s[2]), o[3] = 255;
                        } else {
                            const int a3 = s[3] >> 5;
                            o[0] = (s[0] >> 4) * 17, o[1] = (s[1] >> 4) * 17, o[2] = (s[2] >> 4) * 17;
                            o[3] = (a3 << 5) | (a3 << 2) | (a3 >> 1);
                        }
                    } else {
                        for (k = 0; k < 4; k++) o[k] = s[k];
                    }
                    break;
                case GXCR_RGBA8: for (k = 0; k < 4; k++) o[k] = s[k]; break;
                case GXCR_R4: o[0] = o[1] = o[2] = o[3] = q4(s[0]); break;
                case GXCR_RA4: o[0] = o[1] = o[2] = q4(s[0]), o[3] = q4(s[3]); break;
                case GXCR_RA8: o[0] = o[1] = o[2] = s[0], o[3] = s[3]; break;
                case GXCR_A8: o[0] = o[1] = o[2] = o[3] = s[3]; break;
                case GXCR_R8: o[0] = o[1] = o[2] = o[3] = s[0]; break;
                case GXCR_G8: o[0] = o[1] = o[2] = o[3] = s[1]; break;
                case GXCR_B8: o[0] = o[1] = o[2] = o[3] = s[2]; break;
                case GXCR_RG8: o[0] = o[1] = o[2] = s[0], o[3] = s[1]; break;
                case GXCR_GB8: o[0] = o[1] = o[2] = s[1], o[3] = s[2]; break;
                default: return -1;
                }
            }
            for (k = 0; k < 4; k++) d[k] = (uint8_t)o[k];
            /* (g_dud_coord: tomas a < 1e-4 px de un centro de texel; no se suma: con escala no entera lo son casi todas, ver informe_b) */
            if (gxcopia_ref_mapa_dudosos != NULL) gxcopia_ref_mapa_dudosos[(size_t)j * c->DW + i] = (uint8_t)(dud != dud0);
        }
    }
    return dud;
}

long gxcopia_ref_borrar(const GxCopiaRef* c, uint8_t* rgba, uint32_t* z) {
    long n = 0;
    int32_t x, y, x0 = lim(c->rx, 0, (int32_t)c->W), y0 = lim(c->ry, 0, (int32_t)c->H);
    int32_t x1 = lim(c->rx + c->rw, x0, (int32_t)c->W), y1 = lim(c->ry + c->rh, y0, (int32_t)c->H);
    GxCopiaRef m = *c;
    if (gxcopia_ref_mutante == GXCR_M_BORRA_SIN_MASCARA) m.borra_rgb = m.borra_a = m.borra_z = 1;
    if (gxcopia_ref_mutante == GXCR_M_BORRA_SIN_RECORTE) { /* como un scissor: floor/ceil hacia fuera, sin el 1/12 */
        x0 = lim((int32_t)floor(c->x * (double)c->ex), 0, (int32_t)c->W), y0 = lim((int32_t)floor(c->y * (double)c->ey), 0, (int32_t)c->H);
        x1 = lim((int32_t)ceil((c->x + c->w) * (double)c->ex), x0, (int32_t)c->W), y1 = lim((int32_t)ceil((c->y + c->h) * (double)c->ey), y0, (int32_t)c->H);
    }
    c = &m;
    if (!c->borrar || !(c->borra_rgb || c->borra_a || c->borra_z)) return 0;
    for (y = y0; y < y1; y++) {
        for (x = x0; x < x1; x++) {
            const size_t p = (size_t)y * c->W + (size_t)x;
            if (c->borra_rgb) rgba[p * 4u] = c->clr[0], rgba[p * 4u + 1u] = c->clr[1], rgba[p * 4u + 2u] = c->clr[2];
            if (c->borra_a) rgba[p * 4u + 3u] = c->clr[3];
            if (c->borra_z && z != NULL) z[p] = c->clr_z;
            n++;
        }
    }
    return n;
}
