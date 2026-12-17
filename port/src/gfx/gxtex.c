/* RKO (28/11/26 02:11) — T9.9b (A): gxtex, las texturas de GX en formatos de la Vita y su caché (contrato en gxtex.h). C99 puro: BE leído a
 * mano con desplazamientos, LE escrito byte a byte (nada depende del orden de bytes del host ni de la alineación de los datos de la RAM).
 *
 * Teselas de GX (YAGCD «Texture formats»; el SDK, GXGetTexBufferSize; gxestado_tam_textura): 32 bytes por tesela de 8×8 (I4, C4, CMPR),
 * 8×4 (I8, IA4, C8) y 4×4 (IA8, RGB565, RGB5A3, C14X2); RGBA8, 4×4 en 64 bytes (32 de pares A,R y luego 32 de pares G,B). Teselas en orden
 * de filas, texeles de la tesela en orden de filas; 4 bits: el texel par en el nibble ALTO; 16 bits: BE. CMPR: cada tesela de 8×8 son
 * cuatro bloques de 4×4 de 8 bytes (arriba-izquierda, arriba-derecha, abajo-izquierda, abajo-derecha) con color0 y color1 RGB565 BE y una
 * fila de 4 índices de 2 bits por byte, el texel 0 en los bits 7-6. Expansión a 8 bits por réplica de bits (n de k bits → los k bits
 * arriba y se repiten hacia abajo): 3 → (a<<5)|(a<<2)|(a>>1), 4 → n·17, 5 → (n<<3)|(n>>2), 6 → (n<<2)|(n>>4). Referencia citada (MIT,
 * sin copiar): aurora lib/gfx/texture_convert.cpp (DecodeTiled, BuildRGBA8FromGCN, BuildRGBA8FromCMPR, ExpandTo8). */
#include "gxtex.h"

#include <stdlib.h>
#include <string.h>

/* ---- utilidades ---- */
static uint32_t be16(const uint8_t* p) { return ((uint32_t)p[0] << 8) | (uint32_t)p[1]; }
static uint32_t alinear(uint32_t v, uint32_t a) { return (v + a - 1u) & ~(a - 1u); }
static uint32_t pot2(uint32_t v, uint32_t def) { return v != 0 && v <= 64u && (v & (v - 1u)) == 0 ? v : def; }
static uint8_t x5(uint32_t n) { return (uint8_t)((n << 3) | (n >> 2)); }
static uint8_t x6(uint32_t n) { return (uint8_t)((n << 2) | (n >> 4)); }
static uint8_t x3(uint32_t n) { return (uint8_t)((n << 5) | (n << 2) | (n >> 1)); }

static void opciones(const GxTexOpc* o, GxTexOpc* d) {
    d->alin_texeles = (uint8_t)pot2(o ? o->alin_texeles : 0u, 8u);
    d->alin_nivel = (uint8_t)pot2(o ? o->alin_nivel : 0u, 16u);
    d->p4_alto_primero = (uint8_t)(o ? o->p4_alto_primero != 0 : 0);
}

/* tesela del formato GX: ancho, alto (texeles) y bytes; 0 si no es de textura */
static int tesela(uint32_t fmt, uint32_t* tx, uint32_t* ty, uint32_t* tb) {
    switch (fmt) {
    case 0x0: case 0x8: case 0xE: *tx = 8, *ty = 8, *tb = 32; return 1;
    case 0x1: case 0x2: case 0x9: *tx = 8, *ty = 4, *tb = 32; return 1;
    case 0x3: case 0x4: case 0x5: case 0xA: *tx = 4, *ty = 4, *tb = 32; return 1;
    case 0x6: *tx = 4, *ty = 4, *tb = 64; return 1;
    default: return 0;
    }
}

static uint32_t dim_nivel(uint32_t d, uint32_t i) {
    d >>= i;
    return d ? d : 1u;
}

/* una entrada de la TLUT de GX (u16) → RGBA8 (fmt: 0 IA8, 1 RGB565, 2 RGB5A3; 3, que el SDK no define, se lee como RGB5A3) */
static void tlut_rgba(uint32_t fmt, uint32_t v, uint8_t* o) {
    if (fmt == 0) { /* IA8: byte alto = A, bajo = I */
        o[0] = o[1] = o[2] = (uint8_t)v, o[3] = (uint8_t)(v >> 8);
    } else if (fmt == 1) {
        o[0] = x5((v >> 11) & 31u), o[1] = x6((v >> 5) & 63u), o[2] = x5(v & 31u), o[3] = 255;
    } else if (v & 0x8000u) { /* RGB5A3 opaco: RGB555 */
        o[0] = x5((v >> 10) & 31u), o[1] = x5((v >> 5) & 31u), o[2] = x5(v & 31u), o[3] = 255;
    } else { /* RGB5A3 con alfa: A3 R4 G4 B4 */
        o[0] = (uint8_t)(((v >> 8) & 15u) * 17u), o[1] = (uint8_t)(((v >> 4) & 15u) * 17u), o[2] = (uint8_t)((v & 15u) * 17u);
        o[3] = x3((v >> 12) & 7u);
    }
}

/* RKO (28/11/26 08:32) — T9.9b (A): decisión del usuario (opción 2b de R, build/t99b/orq/informe_r.md). ¿Algún bloque de 3 colores (c0 ≤ c1 como
 * u16) usa el índice 3 en un texel DENTRO de ancho×alto de algún nivel? En GX ese texel es el COLOR MEDIO con alfa 0; en BC1 es NEGRO con
 * alfa 0: con filtro bilineal y mezcla, el negro se cuela en los bordes (el halo que vio R en 21-22 texturas del corpus). Esas texturas
 * van enteras (todos los niveles: un muestreador no mezcla formatos entre niveles) a RGBA8 decodificado como GX; las demás, a UBC1 (sin
 * índice 3 en 3 colores, la única diferencia con GX es el redondeo de los interpolados, ≤ 11/255, que R da por invisible). */
static int cmpr_indice3(const GxTexGx* g) {
    const uint8_t* s = g->datos;
    uint32_t i, w, h, nbx, nby, ntx, bx, by, y, x;
    for (i = 0; i < g->niveles; i++) {
        w = dim_nivel(g->ancho, i), h = dim_nivel(g->alto, i), nbx = (w + 3u) / 4u, nby = (h + 3u) / 4u, ntx = (w + 7u) / 8u;
        for (by = 0; by < nby; by++)
            for (bx = 0; bx < nbx; bx++) {
                const uint8_t* b = s + ((by / 2u) * ntx + bx / 2u) * 32u + ((by & 1u) * 2u + (bx & 1u)) * 8u;
                if (be16(b) > be16(b + 2)) continue; /* 4 colores */
                for (y = 0; y < 4u && by * 4u + y < h; y++)
                    for (x = 0; x < 4u && bx * 4u + x < w; x++)
                        if (((b[4u + y] >> (6u - 2u * x)) & 3u) == 3u) return 1;
            }
        s += (uint32_t)gxestado_tam_textura(0xE, w, h, 1);
    }
    return 0;
}

static GxTexFmtV destino(const GxTexGx* g) {
    switch (g->fmt) {
    case 0x0: case 0x1: return GXTEX_I8;
    case 0x2: case 0x3: return GXTEX_IA8;
    /* RKO (28/11/26 08:32) — T9.9b (A): decisión del usuario: RGB565 y RGB5A3, siempre a RGBA8 exacto (en GXM, U5U6U5/U1U5U5U5 se muestrean como
     * v/(2^n − 1) y GX replica bits: 14 códigos de 5/6 bits daban otro entero; el doble de memoria en estos formatos es casi nada) */
    case 0x4: case 0x5: case 0x6: case 0xA: return GXTEX_RGBA8;
    case 0x8: return GXTEX_P4;
    case 0x9: return GXTEX_P8;
    case 0xE: return cmpr_indice3(g) ? GXTEX_RGBA8 : GXTEX_BC1;
    default: return GXTEX_NINGUNO;
    }
}

static const uint32_t GXM[9] = {0, 0x00003000u, 0x07002000u, 0x05001000u, 0x04001000u, 0x0C000000u, 0x85000000u, 0x94000000u, 0x95000000u};
static const char* const NOMBRE[9] = {"-", "I8", "IA8", "565", "1555", "RGBA8", "BC1", "P4", "P8"};
const char* gxtex_nombre(GxTexFmtV f) { return (unsigned)f < 9u ? NOMBRE[f] : "-"; }

int gxtex_describir(const GxTexGx* g, const GxTexOpc* opc, GxTexVita* v) {
    GxTexOpc o;
    uint32_t tx, ty, tb, i, desp = 0;
    uint64_t tam;
    memset(v, 0, sizeof *v);
    opciones(opc, &o);
    if (!tesela(g->fmt, &tx, &ty, &tb)) return GXTEX_ERR_FORMATO;
    if (g->ancho == 0 || g->alto == 0 || g->ancho > 1024u || g->alto > 1024u || g->niveles == 0 || g->niveles > GXTEX_MAX_NIVELES)
        return GXTEX_ERR_TAM;
    tam = gxestado_tam_textura(g->fmt, g->ancho, g->alto, g->niveles);
    if (g->datos == NULL || tam > g->bytes) return GXTEX_ERR_DATOS;
    v->fmt = destino(g);
    v->gxm = GXM[v->fmt];
    v->ancho = g->ancho, v->alto = g->alto, v->niveles = g->niveles, v->bytes_gx = (uint32_t)tam;
    for (i = 0; i < g->niveles && i < GXTEX_MAX_NIVELES; i++) {
        GxTexNivel* n = &v->nivel[i];
        n->ancho = dim_nivel(g->ancho, i), n->alto = dim_nivel(g->alto, i);
        if (v->fmt == GXTEX_BC1) {
            n->paso = (n->ancho + 3u) / 4u * 8u;
            n->bytes = n->paso * ((n->alto + 3u) / 4u);
        } else {
            uint32_t wa = alinear(n->ancho, o.alin_texeles);
            switch (v->fmt) {
            case GXTEX_P4: n->paso = (wa + 1u) / 2u; break;
            case GXTEX_I8: case GXTEX_P8: n->paso = wa; break;
            case GXTEX_RGBA8: n->paso = 4u * wa; break;
            default: n->paso = 2u * wa; break;
            }
            n->bytes = n->paso * n->alto;
        }
        desp = alinear(desp, o.alin_nivel);
        n->desp = desp;
        desp += n->bytes;
    }
    v->bytes = desp;
    v->n_paleta = v->fmt == GXTEX_P4 ? 16u : v->fmt == GXTEX_P8 ? 256u : 0u;
    v->bytes_paleta = 4u * v->n_paleta;
    return GXTEX_OK;
}

/* ---- conversión ---- */
/* un byte con sus 4 grupos de 2 bits en orden inverso (índices de CMPR → BC1): REV2[b] = b7b6 → bits 1-0, b5b4 → 3-2, b3b2 → 5-4, b1b0 → 7-6
 * (constante: nada de estado global que guardar ni iniciar) */
static const uint8_t REV2[256] = {
    0x00, 0x40, 0x80, 0xC0, 0x10, 0x50, 0x90, 0xD0, 0x20, 0x60, 0xA0, 0xE0, 0x30, 0x70, 0xB0, 0xF0,
    0x04, 0x44, 0x84, 0xC4, 0x14, 0x54, 0x94, 0xD4, 0x24, 0x64, 0xA4, 0xE4, 0x34, 0x74, 0xB4, 0xF4,
    0x08, 0x48, 0x88, 0xC8, 0x18, 0x58, 0x98, 0xD8, 0x28, 0x68, 0xA8, 0xE8, 0x38, 0x78, 0xB8, 0xF8,
    0x0C, 0x4C, 0x8C, 0xCC, 0x1C, 0x5C, 0x9C, 0xDC, 0x2C, 0x6C, 0xAC, 0xEC, 0x3C, 0x7C, 0xBC, 0xFC,
    0x01, 0x41, 0x81, 0xC1, 0x11, 0x51, 0x91, 0xD1, 0x21, 0x61, 0xA1, 0xE1, 0x31, 0x71, 0xB1, 0xF1,
    0x05, 0x45, 0x85, 0xC5, 0x15, 0x55, 0x95, 0xD5, 0x25, 0x65, 0xA5, 0xE5, 0x35, 0x75, 0xB5, 0xF5,
    0x09, 0x49, 0x89, 0xC9, 0x19, 0x59, 0x99, 0xD9, 0x29, 0x69, 0xA9, 0xE9, 0x39, 0x79, 0xB9, 0xF9,
    0x0D, 0x4D, 0x8D, 0xCD, 0x1D, 0x5D, 0x9D, 0xDD, 0x2D, 0x6D, 0xAD, 0xED, 0x3D, 0x7D, 0xBD, 0xFD,
    0x02, 0x42, 0x82, 0xC2, 0x12, 0x52, 0x92, 0xD2, 0x22, 0x62, 0xA2, 0xE2, 0x32, 0x72, 0xB2, 0xF2,
    0x06, 0x46, 0x86, 0xC6, 0x16, 0x56, 0x96, 0xD6, 0x26, 0x66, 0xA6, 0xE6, 0x36, 0x76, 0xB6, 0xF6,
    0x0A, 0x4A, 0x8A, 0xCA, 0x1A, 0x5A, 0x9A, 0xDA, 0x2A, 0x6A, 0xAA, 0xEA, 0x3A, 0x7A, 0xBA, 0xFA,
    0x0E, 0x4E, 0x8E, 0xCE, 0x1E, 0x5E, 0x9E, 0xDE, 0x2E, 0x6E, 0xAE, 0xEE, 0x3E, 0x7E, 0xBE, 0xFE,
    0x03, 0x43, 0x83, 0xC3, 0x13, 0x53, 0x93, 0xD3, 0x23, 0x63, 0xA3, 0xE3, 0x33, 0x73, 0xB3, 0xF3,
    0x07, 0x47, 0x87, 0xC7, 0x17, 0x57, 0x97, 0xD7, 0x27, 0x67, 0xA7, 0xE7, 0x37, 0x77, 0xB7, 0xF7,
    0x0B, 0x4B, 0x8B, 0xCB, 0x1B, 0x5B, 0x9B, 0xDB, 0x2B, 0x6B, 0xAB, 0xEB, 0x3B, 0x7B, 0xBB, 0xFB,
    0x0F, 0x4F, 0x8F, 0xCF, 0x1F, 0x5F, 0x9F, 0xDF, 0x2F, 0x6F, 0xAF, 0xEF, 0x3F, 0x7F, 0xBF, 0xFF,
};

/* un nivel de CMPR → BC1 (s: el nivel en GX; d: el nivel en la Vita) */
static void nivel_cmpr(const uint8_t* s, const GxTexNivel* n, uint8_t* d) {
    const uint32_t nbx = (n->ancho + 3u) / 4u, nby = (n->alto + 3u) / 4u, ntx = (n->ancho + 7u) / 8u;
    uint32_t bx, by, k;
    for (by = 0; by < nby; by++)
        for (bx = 0; bx < nbx; bx++) {
            const uint8_t* b = s + ((by / 2u) * ntx + bx / 2u) * 32u + ((by & 1u) * 2u + (bx & 1u)) * 8u;
            uint8_t* o = d + by * n->paso + bx * 8u;
            o[0] = b[1], o[1] = b[0], o[2] = b[3], o[3] = b[2]; /* color0, color1: BE → LE (el valor no cambia: el modo c0 > c1 tampoco) */
            for (k = 0; k < 4u; k++) o[4u + k] = REV2[b[4u + k]]; /* fila k → byte k del u32 LE; texel x → bits 2x */
        }
}

/* RKO (28/11/26 08:32) — T9.9b (A): un nivel de CMPR → RGBA8 decodificado como GX (las texturas con índice 3 en 3 colores: cmpr_indice3). Extremos
 * RGB565 con réplica de bits; 4 colores (c0 > c1): c2 = (3·c1 + 5·c0) >> 3 y c3 = (3·c0 + 5·c1) >> 3 por canal sobre los 8 bits (el 3/8-5/8
 * de GX), alfa 255; 3 colores: c2 = (c0 + c1) >> 1 y c3 = ese mismo color con alfa 0. Referencia citada (MIT, sin copiar): aurora
 * lib/gfx/texture_convert.cpp, BuildRGBA8FromCMPR, S3TCBlend, HalfBlend y «GX fills with an alpha 0 midway point». */
static void nivel_cmpr_rgba8(const uint8_t* s, const GxTexNivel* n, uint8_t* d) {
    const uint32_t nbx = (n->ancho + 3u) / 4u, nby = (n->alto + 3u) / 4u, ntx = (n->ancho + 7u) / 8u;
    uint32_t bx, by, y, x, k, c0, c1;
    uint8_t t[4][4];
    for (by = 0; by < nby; by++)
        for (bx = 0; bx < nbx; bx++) {
            const uint8_t* b = s + ((by / 2u) * ntx + bx / 2u) * 32u + ((by & 1u) * 2u + (bx & 1u)) * 8u;
            c0 = be16(b), c1 = be16(b + 2);
            t[0][0] = x5((c0 >> 11) & 31u), t[0][1] = x6((c0 >> 5) & 63u), t[0][2] = x5(c0 & 31u), t[0][3] = 255;
            t[1][0] = x5((c1 >> 11) & 31u), t[1][1] = x6((c1 >> 5) & 63u), t[1][2] = x5(c1 & 31u), t[1][3] = 255;
            for (k = 0; k < 3u; k++) {
                if (c0 > c1) {
                    t[2][k] = (uint8_t)((3u * t[1][k] + 5u * t[0][k]) >> 3);
                    t[3][k] = (uint8_t)((3u * t[0][k] + 5u * t[1][k]) >> 3);
                } else {
                    t[2][k] = t[3][k] = (uint8_t)((t[0][k] + t[1][k]) >> 1);
                }
            }
            t[2][3] = 255, t[3][3] = (uint8_t)(c0 > c1 ? 255 : 0);
            for (y = 0; y < 4u && by * 4u + y < n->alto; y++) {
                uint8_t* fila = d + (by * 4u + y) * n->paso;
                for (x = 0; x < 4u && bx * 4u + x < n->ancho; x++) memcpy(fila + 4u * (bx * 4u + x), t[(b[4u + y] >> (6u - 2u * x)) & 3u], 4);
            }
        }
}

/* un nivel de los formatos de teselas → filas lineales (todo menos CMPR). El recorrido es el mismo para todos (teselas en orden de filas,
 * filas de la tesela, texeles de la fila recortados a ancho×alto: k = texel dentro de la tesela, X = columna en el nivel); el cuerpo, por
 * formato, fuera del bucle. Las filas de tesela enteras de I8/C8 (8 bytes) y de C4 (4 bytes, con los nibbles cambiados si el P4 de la Vita
 * lleva el texel par abajo) se copian de una vez. */
#define TESELAS(CUERPO)                                                                         \
    for (by = 0; by < nty; by++)                                                                \
        for (bx = 0; bx < ntx; bx++, s += tb)                                                   \
            for (y = 0; y < ty && by * ty + y < n->alto; y++) {                                 \
                uint8_t* fila = d + (by * ty + y) * n->paso;                                    \
                const uint32_t x0 = bx * tx, xn = n->ancho - x0 < tx ? n->ancho - x0 : tx;      \
                for (x = 0; x < xn; x++) {                                                      \
                    const uint32_t k = y * tx + x, X = x0 + x;                                  \
                    CUERPO                                                                      \
                }                                                                               \
            }
static void nivel_teselas(const GxTexGx* g, const uint8_t* s, const GxTexNivel* n, uint8_t* d, uint32_t ntlut,
                          uint32_t* fuera, int p4_alto) {
    uint32_t tx = 1, ty = 1, tb = 0, ntx, nty, bx, by, y, x, t;
    (void)tesela(g->fmt, &tx, &ty, &tb);
    ntx = (n->ancho + tx - 1u) / tx, nty = (n->alto + ty - 1u) / ty;
    switch (g->fmt) {
    case 0x0: /* I4 → I8 (n·17); el texel par, en el nibble alto */
        TESELAS(t = (s[k / 2u] >> ((k & 1u) ? 0 : 4)) & 15u; fila[X] = (uint8_t)(t * 17u);)
        break;
    case 0x1: /* I8 */
    case 0x9: /* C8 → P8: los índices tal cual */
        for (by = 0; by < nty; by++)
            for (bx = 0; bx < ntx; bx++, s += tb)
                for (y = 0; y < ty && by * ty + y < n->alto; y++) {
                    const uint32_t x0 = bx * tx, xn = n->ancho - x0 < tx ? n->ancho - x0 : tx;
                    memcpy(d + (by * ty + y) * n->paso + x0, s + y * tx, xn);
                }
        break;
    case 0x2: /* IA4 (A en el nibble alto) → I, A */
        TESELAS(fila[2u * X] = (uint8_t)((s[k] & 15u) * 17u); fila[2u * X + 1u] = (uint8_t)((s[k] >> 4) * 17u);)
        break;
    case 0x3: /* IA8: A, I → I, A */
        TESELAS(fila[2u * X] = s[2u * k + 1u]; fila[2u * X + 1u] = s[2u * k];)
        break;
    case 0x4: /* RGB565 → RGBA8 (réplica de bits, A = 255: como una entrada de TLUT RGB565) */
        TESELAS(tlut_rgba(1, be16(s + 2u * k), fila + 4u * X);)
        break;
    case 0x5: /* RGB5A3 → RGBA8 */
        TESELAS(tlut_rgba(2, be16(s + 2u * k), fila + 4u * X);)
        break;
    case 0x6: /* RGBA8: A,R en la primera mitad de la tesela, G,B en la segunda */
        TESELAS(fila[4u * X] = s[2u * k + 1u]; fila[4u * X + 1u] = s[32u + 2u * k]; fila[4u * X + 2u] = s[32u + 2u * k + 1u];
                fila[4u * X + 3u] = s[2u * k];)
        break;
    case 0x8: /* C4 → P4 (x0 es múltiplo de 8: la fila de la tesela empieza en un byte entero) */
        for (by = 0; by < nty; by++)
            for (bx = 0; bx < ntx; bx++, s += tb)
                for (y = 0; y < ty && by * ty + y < n->alto; y++) {
                    uint8_t* fila = d + (by * ty + y) * n->paso;
                    const uint32_t x0 = bx * tx, xn = n->ancho - x0 < tx ? n->ancho - x0 : tx;
                    const uint8_t* q = s + y * 4u;
                    if (xn == 8u) {
                        if (p4_alto) memcpy(fila + x0 / 2u, q, 4);
                        else for (x = 0; x < 4u; x++) fila[x0 / 2u + x] = (uint8_t)((q[x] >> 4) | (q[x] << 4));
                    } else {
                        for (x = 0; x < xn; x++) {
                            const uint32_t X = x0 + x;
                            t = (q[x / 2u] >> ((x & 1u) ? 0 : 4)) & 15u;
                            if (((X & 1u) != 0) != (p4_alto != 0)) fila[X / 2u] = (uint8_t)(fila[X / 2u] | (t << 4));
                            else fila[X / 2u] = (uint8_t)(fila[X / 2u] | t);
                        }
                    }
                }
        break;
    case 0xA: /* C14X2 → RGBA8 por la TLUT */
        TESELAS(t = be16(s + 2u * k) & 0x3FFFu;
                if (t < ntlut) tlut_rgba(g->tlut_fmt, be16(g->tlut + 2u * t), fila + 4u * X);
                else { tlut_rgba(g->tlut_fmt, 0, fila + 4u * X); (*fuera)++; })
        break;
    default: break;
    }
}
#undef TESELAS

int gxtex_convertir(const GxTexGx* g, const GxTexOpc* opc, GxTexVita* v, uint8_t* datos, uint8_t* paleta) {
    GxTexOpc o;
    const uint8_t* s = g->datos;
    uint32_t i, ntlut = g->tlut != NULL ? g->tlut_entradas : 0u;
    opciones(opc, &o);
    if (v->fmt == GXTEX_NINGUNO || datos == NULL || (v->bytes_paleta != 0 && paleta == NULL)) return GXTEX_ERR_DATOS;
    v->datos = datos, v->paleta = v->bytes_paleta ? paleta : NULL, v->fuera_tlut = 0;
    memset(datos, 0, v->bytes); /* relleno = 0 (y P4 se escribe con |) */
    for (i = 0; i < v->n_paleta; i++) {
        if (i < ntlut) {
            tlut_rgba(g->tlut_fmt, be16(g->tlut + 2u * i), paleta + 4u * i);
        } else {
            tlut_rgba(g->tlut_fmt, 0, paleta + 4u * i);
            v->fuera_tlut++;
        }
    }
    for (i = 0; i < v->niveles; i++) {
        const GxTexNivel* n = &v->nivel[i];
        if (v->fmt == GXTEX_BC1) nivel_cmpr(s, n, datos + n->desp);
        else if (g->fmt == 0xE) nivel_cmpr_rgba8(s, n, datos + n->desp);
        else nivel_teselas(g, s, n, datos + n->desp, ntlut, &v->fuera_tlut, o.p4_alto_primero);
        s += (uint32_t)gxestado_tam_textura(g->fmt, n->ancho, n->alto, 1);
    }
    return GXTEX_OK;
}

/* ---- la caché ---- */
struct GxTexEntrada {
    GxTexClave k;
    GxTexVita v;
    void* mem;        /* el bloque de datos + paleta (NULL tras soltar_datos) */
    uint32_t bytes;   /* los que cuenta el tope (v.bytes + v.bytes_paleta) */
    uint32_t frame;   /* último uso */
    int32_t ant, sig; /* lista LRU (o de huecos: sig) */
    int32_t ranura;   /* en la tabla */
    uint8_t viva;
};

/* RKO (04/12/26 09:54) — T9.13a (B): antes un FNV-1a de 16 bytes (16 multiplicaciones serie); ahora cuatro multiplicaciones independientes y una
 * mezcla final. Solo decide la ranura de la tabla (nada que se vea fuera: la LRU va por listas, rehacer_tabla recorre e[]) */
static uint32_t hash_k(const GxTexClave* k) {
    uint32_t h = k->tex_id * 0x9E3779B1u ^ k->tex_ver * 0x85EBCA77u ^ k->tlut_id * 0xC2B2AE3Du ^ k->tlut_ver * 0x27D4EB2Fu;
    h ^= h >> 15;
    h *= 0x2C1B3C6Du;
    return h ^ (h >> 13);
}
static int misma(const GxTexClave* a, const GxTexClave* b) {
    return a->tex_id == b->tex_id && a->tex_ver == b->tex_ver && a->tlut_id == b->tlut_id && a->tlut_ver == b->tlut_ver;
}

void gxtex_cache_iniciar(GxTexCache* c, const GxTexCacheCfg* cfg) {
    memset(c, 0, sizeof *c);
    if (cfg != NULL) c->cfg = *cfg;
    else c->cfg.ver_modo = GXTEX_VER_DEF; /* RKO (04/12/26 11:19) — T9.13a (B): el defecto de la plataforma (gxtex.h) */
    if (c->cfg.tope_kb == 0) c->cfg.tope_kb = GXTEX_TOPE_KB_DEF;
    opciones(&c->cfg.opc, &c->cfg.opc);
    c->lru_ini = c->lru_fin = c->libre = -1;
}

static void lru_quitar(GxTexCache* c, int32_t i) {
    GxTexEntrada* e = c->e[i];
    if (e->ant >= 0) c->e[e->ant]->sig = e->sig;
    else c->lru_ini = e->sig;
    if (e->sig >= 0) c->e[e->sig]->ant = e->ant;
    else c->lru_fin = e->ant;
    e->ant = e->sig = -1;
}
static void lru_al_final(GxTexCache* c, int32_t i) {
    GxTexEntrada* e = c->e[i];
    e->sig = -1, e->ant = c->lru_fin;
    if (c->lru_fin >= 0) c->e[c->lru_fin]->sig = i;
    else c->lru_ini = i;
    c->lru_fin = i;
}

static void soltar(GxTexCache* c, int32_t i) {
    GxTexEntrada* e = c->e[i];
    if (c->cfg.cb_liberar != NULL) c->cfg.cb_liberar(c->cfg.ud, &e->v);
    free(e->mem);
    e->mem = NULL;
    c->bytes_vivos -= e->bytes;
    c->tabla[e->ranura] = -2;
    c->n_borradas++;
    e->viva = 0;
    c->st.entradas--;
    lru_quitar(c, i);
    e->sig = c->libre;
    c->libre = i;
}

static void memo_vaciar(GxTexCache* c); /* RKO (04/12/26 09:35) — T9.13a (B): la memo de versiones (abajo) */

void gxtex_cache_vaciar(GxTexCache* c) {
    while (c->lru_ini >= 0) soltar(c, c->lru_ini);
    if (c->tabla != NULL) memset(c->tabla, 0xFF, c->n_tabla * sizeof *c->tabla); /* -1: sin borrados */
    c->n_borradas = 0;
    c->st.kb_vivos = 0;
    memo_vaciar(c); /* RKO (04/12/26 09:35) — T9.13a (B): la memo de versiones también (fría = sin copias) */
}

void gxtex_cache_cerrar(GxTexCache* c) {
    uint32_t i;
    gxtex_cache_vaciar(c);
    for (i = 0; i < c->n_e; i++) free(c->e[i]);
    free(c->e);
    free(c->tabla);
    free(c->memo); /* RKO (04/12/26 09:35) — T9.13a (B): las copias ya las soltó gxtex_cache_vaciar */
    free(c->atajo); /* RKO (04/12/26 09:54) — T9.13a (B) */
    memset(c, 0, sizeof *c);
    c->lru_ini = c->lru_fin = c->libre = -1;
}

void gxtex_cache_frame(GxTexCache* c) {
    c->frame++;
    c->st.pedidas = c->st.aciertos = c->st.fallos = c->st.conversiones = c->st.expulsiones = 0;
    c->st.bytes_gx = c->st.bytes_vita = 0;
    c->st.memo_iguales = c->st.memo_hash = 0, c->st.memo_bytes_iguales = c->st.memo_bytes_hash = 0; /* RKO (04/12/26 09:35) — T9.13a (B) */
    c->st.lote_iguales = c->st.lote_usadas = c->st.ids_atajo = c->st.ids_lentos = 0, c->st.lote_bytes = 0; /* RKO (04/12/26 09:54) — T9.13a (B) */
}

/* tabla de n_tabla ranuras (potencia de 2) con las entradas vivas; -1 vacía, -2 borrada */
static int rehacer_tabla(GxTexCache* c, uint32_t n) {
    int32_t* t = (int32_t*)malloc(n * sizeof *t);
    uint32_t i;
    if (t == NULL) return -1;
    memset(t, 0xFF, n * sizeof *t);
    for (i = 0; i < c->n_e; i++)
        if (c->e[i]->viva) {
            uint32_t h = hash_k(&c->e[i]->k) & (n - 1u);
            while (t[h] != -1) h = (h + 1u) & (n - 1u);
            t[h] = (int32_t)i;
            c->e[i]->ranura = (int32_t)h;
        }
    free(c->tabla);
    c->tabla = t, c->n_tabla = n, c->n_borradas = 0;
    return 0;
}

static int32_t buscar(const GxTexCache* c, const GxTexClave* k, int32_t* hueco) {
    uint32_t h;
    *hueco = -1;
    if (c->n_tabla == 0) return -1;
    h = hash_k(k) & (c->n_tabla - 1u);
    for (;;) {
        int32_t i = c->tabla[h];
        if (i == -1) {
            if (*hueco < 0) *hueco = (int32_t)h;
            return -1;
        }
        if (i == -2) {
            if (*hueco < 0) *hueco = (int32_t)h;
        } else if (misma(&c->e[i]->k, k)) {
            return i;
        }
        h = (h + 1u) & (c->n_tabla - 1u);
    }
}

/* expulsa (LRU) lo que no se usó en este frame hasta quedar bajo el tope */
static void ajustar(GxTexCache* c) {
    const uint64_t tope = (uint64_t)c->cfg.tope_kb * 1024u;
    while (c->bytes_vivos > tope && c->lru_ini >= 0 && c->e[c->lru_ini]->frame != c->frame) {
        soltar(c, c->lru_ini);
        c->st.expulsiones++, c->st.acum_expulsiones++;
    }
    if (c->bytes_vivos > tope) c->st.sobre_tope++;
}

const GxTexVita* gxtex_cache_textura(GxTexCache* c, const GxTexClave* k, const GxTexGx* g) {
    int32_t i, hueco;
    GxTexEntrada* e;
    GxTexVita v;
    uint8_t *mem, *datos, *pal;
    c->st.pedidas++, c->st.acum_pedidas++;
    i = buscar(c, k, &hueco);
    if (i >= 0) {
        e = c->e[i];
        e->frame = c->frame;
        lru_quitar(c, i);
        lru_al_final(c, i);
        c->st.aciertos++, c->st.acum_aciertos++;
        return &e->v;
    }
    c->st.fallos++, c->st.acum_fallos++;
    if (gxtex_describir(g, &c->cfg.opc, &v) != GXTEX_OK) {
        c->st.errores++;
        return NULL;
    }
    mem = (uint8_t*)malloc((size_t)v.bytes + v.bytes_paleta + 128u);
    if (mem == NULL) {
        c->st.errores++;
        return NULL;
    }
    datos = (uint8_t*)(((uintptr_t)mem + 15u) & ~(uintptr_t)15u);
    pal = v.bytes_paleta ? (uint8_t*)(((uintptr_t)(datos + v.bytes) + 63u) & ~(uintptr_t)63u) : NULL;
    (void)gxtex_convertir(g, &c->cfg.opc, &v, datos, pal);
    /* entrada nueva (un hueco de la lista o al final) y su ranura en la tabla (con la tabla a menos de la mitad, borrados incluidos) */
    if ((c->st.entradas + c->n_borradas + 1u) * 2u > c->n_tabla || hueco < 0) {
        uint32_t n = 256u;
        while (n < (c->st.entradas + 1u) * 4u) n *= 2u;
        if (rehacer_tabla(c, n) != 0) {
            free(mem);
            c->st.errores++;
            return NULL;
        }
        (void)buscar(c, k, &hueco);
    }
    if (c->libre >= 0) {
        i = c->libre;
        c->libre = c->e[i]->sig;
    } else {
        GxTexEntrada* ne;
        if (c->n_e == c->cap_e) { /* el índice crece; las entradas, una por bloque, no se mueven (el GxTexVita* devuelto sigue valiendo) */
            uint32_t cap = c->cap_e ? c->cap_e * 2u : 64u;
            GxTexEntrada** nv = (GxTexEntrada**)realloc(c->e, cap * sizeof *nv);
            if (nv == NULL) {
                free(mem);
                c->st.errores++;
                return NULL;
            }
            c->e = nv, c->cap_e = cap;
        }
        if ((ne = (GxTexEntrada*)malloc(sizeof *ne)) == NULL) {
            free(mem);
            c->st.errores++;
            return NULL;
        }
        i = (int32_t)c->n_e++;
        c->e[i] = ne;
    }
    e = c->e[i];
    memset(e, 0, sizeof *e);
    e->k = *k, e->v = v, e->mem = mem, e->bytes = v.bytes + v.bytes_paleta, e->frame = c->frame, e->ranura = hueco, e->viva = 1;
    e->ant = e->sig = -1;
    c->tabla[hueco] = i;
    lru_al_final(c, i);
    c->bytes_vivos += e->bytes;
    c->st.entradas++;
    c->st.conversiones++;
    c->st.bytes_gx += v.bytes_gx, c->st.bytes_vita += e->bytes;
    c->st.acum_bytes_gx += v.bytes_gx, c->st.acum_bytes_vita += e->bytes;
    c->st.por_fmt[v.fmt]++;
    if (g->fmt == 0xE && v.fmt == GXTEX_RGBA8) c->st.cmpr_rgba8++;
    if (c->cfg.cb_subir != NULL && c->cfg.cb_subir(c->cfg.ud, &e->v) != 0) {
        soltar(c, i);
        c->st.errores++;
        return NULL;
    }
    if (c->cfg.soltar_datos && c->cfg.cb_subir != NULL) {
        free(e->mem);
        e->mem = NULL, e->v.datos = NULL, e->v.paleta = NULL;
    }
    ajustar(c);
    c->st.kb_vivos = (uint32_t)((c->bytes_vivos + 1023u) / 1024u);
    if (c->st.kb_vivos > c->st.kb_pico) c->st.kb_pico = c->st.kb_vivos;
    return &c->e[i]->v;
}

/* ---- la memo de versiones ---- */
/* RKO (04/12/26 09:35) — T9.13a (B): la versión de una textura o TLUT sin hashear si sus bytes son los de la última vez (gxtex.h, ver_modo). EXACTA:
 * la versión de la copia es el hash de esos mismos bytes; sale el mismo número que daría gxestado_version (y deja e->frame y
 * es->st.bytes_hash igual). La memo va por id (GxEstId.id): dos claves con el mismo id (otro GxEstado, otra clase) solo cuestan un fallo,
 * nunca una versión falsa, porque lo que decide es el contenido. Coste: una lectura de los bytes de hoy y de la copia (ancho de banda), en
 * vez del hash (dos multiplicaciones de 64 bits cada 8 bytes: en el A9, ≈ 4-6 ciclos por byte). */
#if defined(__ARM_NEON) || defined(__ARM_NEON__)
#include <arm_neon.h>
#define GXTEX_NEON 1
#endif

int gxtex_iguales(const uint8_t* a, const uint8_t* b, uint32_t n) {
    /* de 256 en 256 bytes (la diferencia se mira una vez por bloque: en el A9, pasar de NEON a ARM para el salto cuesta), pld 512 por delante */
#if defined(GXTEX_NEON)
    while (n >= 256u) {
        uint8x16_t x = vdupq_n_u8(0);
        unsigned j;
        uint64x2_t y;
        for (j = 0; j < 256u; j += 64u) {
            /* RKO (04/12/26 10:20) — T9.13a (B): pld cada 32 bytes (la línea de la L1 del A9), 512 por delante en los dos */
            __builtin_prefetch(a + j + 512u), __builtin_prefetch(b + j + 512u), __builtin_prefetch(a + j + 544u), __builtin_prefetch(b + j + 544u);
            x = vorrq_u8(x, veorq_u8(vld1q_u8(a + j), vld1q_u8(b + j)));
            x = vorrq_u8(x, veorq_u8(vld1q_u8(a + j + 16u), vld1q_u8(b + j + 16u)));
            x = vorrq_u8(x, veorq_u8(vld1q_u8(a + j + 32u), vld1q_u8(b + j + 32u)));
            x = vorrq_u8(x, veorq_u8(vld1q_u8(a + j + 48u), vld1q_u8(b + j + 48u)));
        }
        y = vreinterpretq_u64_u8(x);
        if ((vgetq_lane_u64(y, 0) | vgetq_lane_u64(y, 1)) != 0) return 0;
        a += 256u, b += 256u, n -= 256u;
    }
#else
    while (n >= 256u) {
        uint64_t x = 0, u, v;
        unsigned j;
        __builtin_prefetch(a + 512), __builtin_prefetch(b + 512);
        for (j = 0; j < 256u; j += 8u) {
            memcpy(&u, a + j, 8), memcpy(&v, b + j, 8);
            x |= u ^ v;
        }
        if (x != 0) return 0;
        a += 256u, b += 256u, n -= 256u;
    }
#endif
    return n == 0 || memcmp(a, b, n) == 0;
}

static GxTexMemo* memo_de(GxTexCache* c, uint32_t id) {
    if (id >= c->n_memo) {
        uint32_t n = c->n_memo ? c->n_memo : 64u;
        GxTexMemo* nm;
        while (n <= id) n *= 2u;
        nm = (GxTexMemo*)realloc(c->memo, n * sizeof *nm);
        if (nm == NULL) return NULL;
        memset(nm + c->n_memo, 0, (n - c->n_memo) * sizeof *nm);
        c->memo = nm, c->n_memo = n;
    }
    return &c->memo[id];
}

/* RKO (04/12/26 09:54) — T9.13a (B): la suma de los modos SUMA: 16 polinomios de 32 bits, con n en el valor inicial; los bytes de la cola, con
 * ceros. RKO (04/12/26 10:20) — T9.13a (B): cada palabra pasa antes por x = w ^ (w >> 15) (biyectiva: lleva los bits altos abajo; sin ella el bit 31 de
 * dos palabras de un carril se cancelaba siempre) y P ≡ 3 mod 8 (orden 2^30); la clase de exactitud, en gxtex.h (junto a ver_modo). pld
 * cada 32 bytes (la línea de la L1 del A9 es de 32: antes, uno cada 64 dejaba la mitad sin pedir) a «pld» bytes por delante */
#define SUMA_P 0x9E3779B3u
static void suma_ini(uint32_t s[16], uint32_t n) {
    uint32_t i;
    for (i = 0; i < 16u; i++) s[i] = n ^ (i * 0x85EBCA77u);
}
static uint32_t pld_de(uint32_t pld) { return pld ? (pld + 31u) & ~31u : GXTEX_PLD_DEF; }
void gxtex_suma_pld(const uint8_t* p, uint32_t n, uint32_t s[16], uint32_t pld) {
    uint32_t i = 0, w, k;
    suma_ini(s, n);
    pld = pld_de(pld);
#if defined(GXTEX_NEON)
    {
        uint32x4_t a0 = vld1q_u32(s), a1 = vld1q_u32(s + 4), a2 = vld1q_u32(s + 8), a3 = vld1q_u32(s + 12), x0, x1, x2, x3;
        const uint32x4_t pp = vdupq_n_u32(SUMA_P);
        for (; i + 64u <= n; i += 64u) {
            __builtin_prefetch(p + i + pld), __builtin_prefetch(p + i + pld + 32u);
            x0 = vreinterpretq_u32_u8(vld1q_u8(p + i)), x1 = vreinterpretq_u32_u8(vld1q_u8(p + i + 16u));
            x2 = vreinterpretq_u32_u8(vld1q_u8(p + i + 32u)), x3 = vreinterpretq_u32_u8(vld1q_u8(p + i + 48u));
            x0 = veorq_u32(x0, vshrq_n_u32(x0, 15)), x1 = veorq_u32(x1, vshrq_n_u32(x1, 15));
            x2 = veorq_u32(x2, vshrq_n_u32(x2, 15)), x3 = veorq_u32(x3, vshrq_n_u32(x3, 15));
            a0 = vmlaq_u32(x0, a0, pp), a1 = vmlaq_u32(x1, a1, pp), a2 = vmlaq_u32(x2, a2, pp), a3 = vmlaq_u32(x3, a3, pp);
        }
        vst1q_u32(s, a0), vst1q_u32(s + 4, a1), vst1q_u32(s + 8, a2), vst1q_u32(s + 12, a3);
    }
#else
    for (; i + 64u <= n; i += 64u)
        for (k = 0; k < 16u; k++) {
            memcpy(&w, p + i + 4u * k, 4);
            s[k] = s[k] * SUMA_P + (w ^ (w >> 15));
        }
#endif
    for (k = 0; i < n; i += 4u, k++) { /* la cola (< 64 bytes): palabra a palabra, con ceros detrás */
        uint8_t b[4] = {0, 0, 0, 0};
        memcpy(b, p + i, n - i < 4u ? n - i : 4u);
        w = (uint32_t)b[0] | ((uint32_t)b[1] << 8) | ((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 24);
        s[k] = s[k] * SUMA_P + (w ^ (w >> 15));
    }
}
void gxtex_suma(const uint8_t* p, uint32_t n, uint32_t s[16]) { gxtex_suma_pld(p, n, s, 0); }

static int modo_lote(const GxTexCache* c) { return c->cfg.ver_modo == GXTEX_VER_LOTE || c->cfg.ver_modo == GXTEX_VER_SUMA_LOTE; }
static int modo_suma(const GxTexCache* c) { return c->cfg.ver_modo == GXTEX_VER_SUMA || c->cfg.ver_modo == GXTEX_VER_SUMA_LOTE; }

/* ¿los bytes de p[0..n) son los de la memo? (copia o suma según el modo) */
static int memo_igual(const GxTexCache* c, const GxTexMemo* mo, const uint8_t* p, uint32_t n) {
    if (mo->n != n) return 0;
    if (modo_suma(c)) {
        uint32_t s[16];
        if (!mo->con_suma) return 0;
        gxtex_suma_pld(p, n, s, c->cfg.pld);
        return memcmp(s, mo->suma, sizeof s) == 0;
    }
    if (mo->copia == NULL) return 0;
    switch (c->cfg.ver_modo) {
    case GXTEX_VER_ABLACION: return 1;
    case GXTEX_VER_MEMO_LIBC: return memcmp(p, mo->copia, n) == 0;
    default: return gxtex_iguales(p, mo->copia, n);
    }
}

static uint32_t version_c(GxTexCache* c, GxEstado* es, GxEstId* e, const uint8_t* p, uint32_t n) {
    GxTexMemo* mo;
    uint32_t v;
    if (c == NULL || c->cfg.ver_modo == GXTEX_VER_HASH || e->frame == es->frame || (mo = memo_de(c, e->id)) == NULL)
        return gxestado_version(es, e, p, n);
    /* RKO (04/12/26 09:54) — T9.13a (B): validada en el lote de este frame con los mismos p y n: sin leer nada */
    if (modo_lote(c) && mo->val_frame == c->frame && mo->p == p && mo->n == n) {
        mo->frame = c->frame;
        e->version = mo->version, e->frame = es->frame;
        es->st.bytes_hash += n;
        c->st.lote_usadas++;
        return e->version;
    }
    mo->p = p, mo->frame = c->frame;
    if (memo_igual(c, mo, p, n)) { /* lo que haría gxestado_version con estos bytes */
        e->version = mo->version, e->frame = es->frame;
        es->st.bytes_hash += n;
        c->st.memo_iguales++, c->st.memo_bytes_iguales += n;
        return e->version;
    }
    v = gxestado_version(es, e, p, n);
    c->st.memo_hash++, c->st.memo_bytes_hash += n;
    if (modo_suma(c)) {
        gxtex_suma_pld(p, n, mo->suma, c->cfg.pld);
        mo->con_suma = 1, mo->n = n, mo->version = v;
        return v;
    }
    if (n > mo->cap) {
        uint8_t* nc = (uint8_t*)realloc(mo->copia, n);
        if (nc == NULL) { /* sin copia: la próxima vez, el hash */
            c->memo_bytes -= mo->cap;
            free(mo->copia);
            mo->copia = NULL, mo->cap = mo->n = 0;
            c->st.memo_kb = (uint32_t)((c->memo_bytes + 1023u) / 1024u);
            return v;
        }
        c->memo_bytes += n - mo->cap;
        mo->copia = nc, mo->cap = n;
        c->st.memo_kb = (uint32_t)((c->memo_bytes + 1023u) / 1024u);
    }
    memcpy(mo->copia, p, n);
    mo->n = n, mo->version = v;
    return v;
}

void gxtex_cache_validar(GxTexCache* c) {
    uint32_t i;
    if (!modo_lote(c)) return;
    for (i = 0; i < c->n_memo; i++) {
        GxTexMemo* mo = &c->memo[i];
        if (mo->p == NULL || mo->frame + 1u != c->frame) continue; /* solo lo usado en el frame anterior */
        if (memo_igual(c, mo, mo->p, mo->n)) {
            mo->val_frame = c->frame;
            c->st.lote_iguales++, c->st.lote_bytes += mo->n;
        }
    }
}

/* RKO (04/12/26 09:54) — T9.13a (B): gxestado_id con el atajo de c (c NULL: gxestado_id). Exacto: la entrada del atajo solo vale si la tabla de ids de es
 * es la misma (dirección y capacidad) y la entrada apuntada sigue en uso con la misma clave (en direccionamiento abierto, la única de esa
 * clave). Lo único que cambia frente a gxestado_id: una búsqueda que acierta aquí no hace crecer la tabla de ids (crecerá en el siguiente id
 * nuevo; los números de id no cambian) */
static GxEstId* id_c(GxTexCache* c, GxEstado* es, const uint32_t clave[GXESTADO_NCLAVE]) {
    GxTexIdAtajo* a;
    GxEstId* e;
    uint32_t h = 0, i;
    if (c == NULL) return gxestado_id(es, clave);
    if (c->atajo == NULL && (c->atajo = (GxTexIdAtajo*)calloc(GXTEX_ATAJO_N, sizeof *c->atajo)) == NULL) return gxestado_id(es, clave);
    if (es->ids != c->atajo_ids || es->cap_ids != c->atajo_cap) {
        memset(c->atajo, 0, GXTEX_ATAJO_N * sizeof *c->atajo);
        c->atajo_ids = es->ids, c->atajo_cap = es->cap_ids;
    }
    for (i = 0; i < GXESTADO_NCLAVE; i++) h = (h ^ clave[i]) * 0x9E3779B1u + i;
    h ^= h >> 16;
    a = &c->atajo[h & (GXTEX_ATAJO_N - 1u)];
    if (a->e != NULL && memcmp(a->clave, clave, sizeof a->clave) == 0 && a->e->usado && memcmp(a->e->clave, clave, sizeof a->clave) == 0) {
        c->st.ids_atajo++;
        return a->e;
    }
    e = gxestado_id(es, clave);
    c->st.ids_lentos++;
    if (e == NULL) return NULL;
    if (es->ids != c->atajo_ids || es->cap_ids != c->atajo_cap) { /* la tabla creció: lo apuntado ya no vale */
        memset(c->atajo, 0, GXTEX_ATAJO_N * sizeof *c->atajo);
        c->atajo_ids = es->ids, c->atajo_cap = es->cap_ids;
    }
    memcpy(a->clave, clave, sizeof a->clave);
    a->e = e;
    return e;
}

int gxtex_memo_frame(const GxTexCache* c, uint32_t* i, const uint8_t** p, const uint8_t** copia, uint32_t* n) {
    for (; *i < c->n_memo; (*i)++) {
        const GxTexMemo* mo = &c->memo[*i];
        if (mo->n != 0 && mo->frame == c->frame && mo->p != NULL) { /* copia NULL en los modos SUMA */
            *p = mo->p, *copia = mo->copia, *n = mo->n;
            (*i)++;
            return 1;
        }
    }
    return 0;
}

static void memo_vaciar(GxTexCache* c) {
    uint32_t i;
    for (i = 0; i < c->n_memo; i++) free(c->memo[i].copia);
    if (c->memo != NULL) memset(c->memo, 0, c->n_memo * sizeof *c->memo);
    c->memo_bytes = 0, c->st.memo_kb = 0;
}

/* ---- desde gxestado ---- */
static uint32_t version_c(GxTexCache* c, GxEstado* es, GxEstId* e, const uint8_t* p, uint32_t n);

int gxtex_entrada_mapa(GxEstado* es, const GxRegFile* r, unsigned m, GxTexGx* g, GxTexClave* k) { return gxtex_entrada_mapa_c(NULL, es, r, m, g, k); }

/* RKO (04/12/26 09:35) — T9.13a (B): lo de gxtex_entrada_mapa (T9.9b) con las versiones por version_c (la memo de c; c NULL = gxestado_version) */
int gxtex_entrada_mapa_c(GxTexCache* c, GxEstado* es, const GxRegFile* r, unsigned m, GxTexGx* g, GxTexClave* k) {
    GxEstTex d;
    uint32_t clave[GXESTADO_NCLAVE] = {0}, tfmt = 0;
    GxEstId* e;
    int reemitir, rs;
    memset(g, 0, sizeof *g);
    memset(k, 0, sizeof *k);
    gxestado_tex_desc(es, r, m, &d);
    rs = gxestado_tex_tlut(es, r, m, &reemitir); /* como gxtrad: la ranura toma el formato de la paleta de esta textura */
    if (d.p == NULL) return -1;
    g->fmt = d.fmt, g->ancho = d.ancho, g->alto = d.alto, g->niveles = d.niveles, g->datos = d.p, g->bytes = (uint32_t)d.tam;
    if (d.fmt == 0x8 || d.fmt == 0x9 || d.fmt == 0xA) {
        tfmt = (r->bp[d.bp + 0x18] >> 10) & 3u;
        g->tlut_fmt = tfmt;
        if (rs >= 0 && es->tlut[rs].cargada && es->tlut[rs].entradas != 0) {
            const GxEstTlut* t = &es->tlut[rs];
            const uint8_t* p = gxdec_host(&es->dec.mem, t->dir, 2u * t->entradas);
            if (p != NULL) {
                clave[0] = 4, clave[1] = t->dir, clave[2] = t->entradas;
                e = id_c(c, es, clave); /* RKO (04/12/26 09:54) — T9.13a (B): con el atajo */
                if (e != NULL) {
                    g->tlut = p, g->tlut_entradas = t->entradas;
                    k->tlut_id = e->id, k->tlut_ver = version_c(c, es, e, p, 2u * t->entradas);
                }
            }
        }
    }
    memset(clave, 0, sizeof clave);
    clave[0] = 3, clave[1] = d.fis, clave[2] = d.fmt, clave[3] = d.ancho, clave[4] = d.alto, clave[5] = d.niveles, clave[6] = tfmt;
    e = id_c(c, es, clave); /* RKO (04/12/26 09:54) — T9.13a (B): con el atajo */
    if (e == NULL) return -1;
    k->tex_id = e->id, k->tex_ver = version_c(c, es, e, d.p, (uint32_t)d.tam);
    return 0;
}

unsigned gxtex_mapas_usados(const GxRegFile* r) {
    const uint32_t gm = r->bp[0x00], nst = ((gm >> 10) & 0xFu) + 1u, nind = (gm >> 16) & 7u;
    unsigned u = 0, s;
    for (s = 0; s < nst; s++) {
        const uint32_t tr = r->bp[0x28 + s / 2u], x = (s & 1u) ? tr >> 12 : tr;
        if (x & 0x40u) u |= 1u << (x & 7u);
    }
    for (s = 0; s < nind && s < 4u; s++) u |= 1u << ((r->bp[0x27] >> (6u * s)) & 7u);
    return u;
}

const GxTexVita* gxtex_mapa(GxTexCache* c, GxEstado* es, const GxRegFile* r, unsigned m) {
    GxTexGx g;
    GxTexClave k;
    if (gxtex_entrada_mapa_c(c, es, r, m, &g, &k) != 0) return NULL; /* RKO (04/12/26 09:35) — T9.13a (B): con la memo de versiones */
    return gxtex_cache_textura(c, &k, &g);
}
