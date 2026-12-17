/* RKO (02/12/26 19:07) — T9.10b (A): gxsomb, los generadores de sombreadores (GLSL ES 1.00 y CG de vitaGL) desde la forma de gxtev. El contrato y la
 * disposición están en gxsomb.h; la semántica, en gxtev.h (§P, §V): cada paso remite a su regla. C99, solo libc. */
#include "gxsomb.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

/* ---------------------------------------------------------------- la salida (como snprintf) y el paso a CG */
typedef struct Sal {
    char* p;
    size_t n, len;
    unsigned cg;
} Sal;

static void poner(Sal* o, const char* s, size_t k) {
    if (o->len < o->n) {
        const size_t cabe = o->n - o->len - 1u < k ? o->n - o->len - 1u : k;
        memcpy(o->p + o->len, s, cabe);
        o->p[o->len + cabe] = 0;
    }
    o->len += k;
}
static int es_id(int c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_' || (c >= '0' && c <= '9'); }
static int es_dig(int c) { return c >= '0' && c <= '9'; }

/* Del GLSL al CG de vitaGL (mismo texto, otra sintaxis): vec2/3/4 → float2/3/4, texture2D → tex2D, int(x) → (int)(x), fuera highp/mediump/lowp
 * y la «f» en los literales de coma flotante (como glbanco.c). Solo toca palabras enteras; los números solo si no van pegados a un nombre. */
static void a_cg(Sal* o, const char* s) {
    while (*s) {
        if (es_id((unsigned char)*s) && !es_dig((unsigned char)*s)) {
            const char* i = s;
            size_t k;
            while (es_id((unsigned char)*s)) s++;
            k = (size_t)(s - i);
            if (k == 4 && memcmp(i, "vec", 3) == 0 && i[3] >= '2' && i[3] <= '4') {
                poner(o, "float", 5), poner(o, i + 3, 1);
            } else if (k == 9 && memcmp(i, "texture2D", 9) == 0) {
                poner(o, "tex2D", 5);
            } else if (k == 3 && memcmp(i, "int", 3) == 0 && *s == '(') {
                poner(o, "(int)", 5);
            } else if ((k == 5 && memcmp(i, "highp", 5) == 0) || (k == 7 && memcmp(i, "mediump", 7) == 0) || (k == 4 && memcmp(i, "lowp", 4) == 0)) {
                if (*s == ' ') s++;
            } else {
                poner(o, i, k);
            }
        } else if (es_dig((unsigned char)*s)) {
            const char* i = s;
            int flot = 0;
            while (es_dig((unsigned char)*s)) s++;
            if (*s == '.') {
                flot = 1, s++;
                while (es_dig((unsigned char)*s)) s++;
            }
            if ((*s == 'e' || *s == 'E') && (es_dig((unsigned char)s[1]) || ((s[1] == '-' || s[1] == '+') && es_dig((unsigned char)s[2])))) {
                flot = 1, s += 2;
                while (es_dig((unsigned char)*s)) s++;
            }
            poner(o, i, (size_t)(s - i));
            if (flot) poner(o, "f", 1);
        } else {
            poner(o, s, 1), s++;
        }
    }
}

static void pon(Sal* o, const char* fmt, ...) {
    char t[2048];
    va_list ap;
    int k;
    va_start(ap, fmt);
    k = vsnprintf(t, sizeof t, fmt, ap);
    va_end(ap);
    if (k < 0) return;
    if ((size_t)k >= sizeof t) k = (int)sizeof t - 1; /* no pasa: cada pon es una línea corta */
    if (o->cg) a_cg(o, t);
    else poner(o, t, (size_t)k);
}

static const char XYZW[] = "xyzw";
static const char RGBA[] = "rgba";

/* ---------------------------------------------------------------- qué lee la forma */
enum { L_TEXC = 1, L_TEXA = 2, L_RASC = 4, L_RASA = 8 };
static unsigned lee(const GxTevEtapa* e) {
    const uint8_t c[4] = {e->c_a, e->c_b, e->c_c, e->c_d}, a[4] = {e->a_a, e->a_b, e->a_c, e->a_d};
    unsigned l = 0, i;
    for (i = 0; i < 4; i++) {
        if (c[i] == 8) l |= L_TEXC;
        if (c[i] == 9) l |= L_TEXA;
        if (c[i] == 10) l |= L_RASC;
        if (c[i] == 11) l |= L_RASA;
        if (a[i] == 4) l |= L_TEXA;
        if (a[i] == 5) l |= L_RASA;
    }
    return l;
}

void gxsomb_disposicion(const GxTevForma* f, const GxSombOpc* o, GxSombDisp* d) {
    unsigned s, n, c, luces = 0, ftg = 0, k;
    memset(d, 0, sizeof *d);
    d->atrib = GXSOMB_A_POS | GXSOMB_A_NRM | GXSOMB_A_MPN;
    for (s = 0; s < f->n_etapas && s < GXTEV_NETAPAS; s++) {
        const GxTevEtapa* e = &f->etapa[s];
        const unsigned l = lee(e);
        if (e->tex) ftg |= 1u << (e->texcoord & 7u), d->mapas |= (uint8_t)(1u << (e->texmap & 7u));
        if ((l & (L_RASC | L_RASA)) && e->canal <= 1) d->ras |= (uint8_t)(1u << e->canal);
    }
    for (c = 0; c < 4; c++) {
        const GxTevCanal* ch = &f->canal[c];
        if (!ch->usado) continue;
        if (ch->mat_vtx || (ch->luz && ch->amb_vtx)) d->atrib |= (c & 1u) ? GXSOMB_A_CLR1 : GXSOMB_A_CLR0;
        if (ch->luz) luces |= ch->luces;
    }
    for (n = 0; n < GXTEV_NTEXGEN; n++) {
        const GxTevTexgen* t = &f->tg[n];
        if (!t->usado) continue;
        if (t->tipo == 0) {
            if (t->fila == 3 || t->fila == 4) d->atrib |= GXSOMB_A_BIN | GXSOMB_A_TAN;
            if (t->fila >= 5 && t->fila <= 12) d->atrib |= (uint32_t)GXSOMB_A_TEX0 << (t->fila - 5u);
            d->atrib |= n < 4 ? GXSOMB_A_MTG0 : GXSOMB_A_MTG1;
        } else if (t->tipo == 1) {
            d->atrib |= GXSOMB_A_BIN | GXSOMB_A_TAN;
            luces |= 1u << (t->emb_luz & 7u);
        }
        if (t->post) d->post[d->n_post++] = (uint8_t)n;
    }
    for (n = 0; n < 8; n++)
        if (ftg & (1u << n)) d->ftg[d->n_ftg++] = (uint8_t)n;
    for (n = 0; n < 8; n++)
        if (luces & (1u << n)) d->luz[d->n_luces++] = (uint8_t)n;
    for (k = 0; k < 17; k++)
        if (d->atrib & (1u << k)) d->n_atrib++;
    d->lee_z = f->niebla != 0;
    d->lee_x = f->niebla != 0 && f->niebla_rango;
    d->v_luz = 4;
    d->v_post = (uint16_t)(4u + 4u * d->n_luces);
    d->nv = (uint16_t)(d->v_post + 3u * d->n_post);
    d->unif_vert = (uint16_t)(d->nv + 3u * (o ? o->max_paleta : 0u) + (o && o->banco ? 0u : 4u));
    d->unif_frag = GXSOMB_NF;
    d->varyings = (uint8_t)((3u * d->n_ftg + 3u) / 4u + ((d->ras & 1u) ? 1u : 0u) + ((d->ras & 2u) ? 1u : 0u) + (d->lee_z ? 1u : 0u)); /* RKO (02/12/26 22:15) — T9.10c (A): + v_zw */
    d->paleta_gles2 = (uint16_t)(d->nv + 4u < 128u ? (128u - 4u - d->nv) / 3u : 0u);
}

/* ---------------------------------------------------------------- uniformes */
static float b2f(uint8_t b) { return (float)b / 255.0f; } /* el b2f de gxtev.c (§V) */

void gxsomb_unif_frag(const GxTevValores* v, float* out) {
    unsigned i, j;
    float p = 1.0f;
    memset(out, 0, GXSOMB_NF * 4u * sizeof *out);
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++) out[4 * i + j] = (float)v->reg[i][j], out[16 + 4 * i + j] = (float)v->kon[i][j];
    out[32] = (float)v->ac_ref0, out[33] = (float)v->ac_ref1, out[34] = (float)v->dst_alfa;
    for (i = 0; i < (v->niebla_bs & 31u); i++) p *= 0.5f; /* 2^-bs, exacto */
    out[36] = v->niebla_a, out[37] = v->niebla_c, out[38] = (float)(int32_t)v->niebla_bm, out[39] = p;
    out[40] = (float)v->niebla_color[0], out[41] = (float)v->niebla_color[1], out[42] = (float)v->niebla_color[2], out[43] = (float)v->niebla_centro;
    for (i = 0; i < 10; i++) out[44 + i] = (float)v->niebla_k[i];
    out[54] = 1.0f, out[55] = 0.0f; /* esc_x, desp_x */
}

int gxsomb_unif_vert(const GxTevForma* f, const GxTevValores* v, float* out) {
    GxSombDisp d;
    unsigned i, j;
    gxsomb_disposicion(f, NULL, &d);
    memset(out, 0, (size_t)d.nv * 4u * sizeof *out);
    for (i = 0; i < 2; i++)
        for (j = 0; j < 4; j++) out[4 * i + j] = b2f(v->mat[i][j]), out[8 + 4 * i + j] = b2f(v->amb[i][j]);
    for (i = 0; i < d.n_luces; i++) {
        const GxTevLuz* L = &v->luz[d.luz[i]];
        float* w = out + 4u * (d.v_luz + 4u * i);
        w[0] = L->pos[0], w[1] = L->pos[1], w[2] = L->pos[2], w[3] = L->a[0];
        w[4] = L->dir[0], w[5] = L->dir[1], w[6] = L->dir[2], w[7] = L->a[1];
        w[8] = L->k[0], w[9] = L->k[1], w[10] = L->k[2], w[11] = L->a[2];
        for (j = 0; j < 4; j++) w[12 + j] = b2f(L->color[j]);
    }
    for (i = 0; i < d.n_post; i++) memcpy(out + 4u * (d.v_post + 3u * i), v->post[d.post[i]], 12u * sizeof(float));
    return (int)d.nv;
}

void gxsomb_paleta(const uint32_t* w, unsigned n, float* out) { memcpy(out, w, (size_t)n * 12u * sizeof(uint32_t)); }

/* ---------------------------------------------------------------- el fragmento (§P) */
static const int KFRAC[8] = {255, 223, 191, 159, 128, 96, 64, 32}; /* P5 */
static const char* const CUERPO_INI = "// gx: cuerpo\n";
static const char* const CUERPO_FIN = "// gx: fin del cuerpo\n";

typedef struct Ent {
    char e[64];
    int reg; /* lee un registro (s11): hay que tomarlo de 8 bits (P6) */
    int cero;
} Ent;

/* P2-P5: la expresión de una entrada de color (vec3) */
static void ent_color(Ent* r, const GxTevForma* f, const GxTevEtapa* e, unsigned sel) {
    const uint8_t* swt = f->swap[e->swap_tex];
    const uint8_t* swr = f->swap[e->swap_ras];
    r->reg = sel < 8, r->cero = sel == 15;
    if (sel < 8) {
        if (sel & 1u) snprintf(r->e, sizeof r->e, "gx_v3(r%u.a)", sel >> 1);
        else snprintf(r->e, sizeof r->e, "r%u.rgb", sel >> 1);
    } else if (sel == 8 || sel == 9) {
        if (!e->tex) snprintf(r->e, sizeof r->e, "gx_v3(255.0)"); /* P4 */
        else if (sel == 8) snprintf(r->e, sizeof r->e, "tx.%c%c%c", RGBA[swt[0] & 3u], RGBA[swt[1] & 3u], RGBA[swt[2] & 3u]);
        else snprintf(r->e, sizeof r->e, "gx_v3(tx.%c)", RGBA[swt[3] & 3u]);
    } else if (sel == 10 || sel == 11) {
        if (e->canal > 1) snprintf(r->e, sizeof r->e, "gx_v3(0.0)"), r->cero = 1; /* P4: canal cero */
        else if (sel == 10) snprintf(r->e, sizeof r->e, "rs.%c%c%c", RGBA[swr[0] & 3u], RGBA[swr[1] & 3u], RGBA[swr[2] & 3u]);
        else snprintf(r->e, sizeof r->e, "gx_v3(rs.%c)", RGBA[swr[3] & 3u]);
    } else if (sel == 12) {
        snprintf(r->e, sizeof r->e, "gx_v3(255.0)");
    } else if (sel == 13) {
        snprintf(r->e, sizeof r->e, "gx_v3(128.0)");
    } else if (sel == 14) {
        const unsigned k = e->kcsel;
        if (k < 8) snprintf(r->e, sizeof r->e, "gx_v3(%d.0)", KFRAC[k]);
        else if (k < 12) snprintf(r->e, sizeof r->e, "gx_v3(0.0)"), r->cero = 1;
        else if (k < 16) snprintf(r->e, sizeof r->e, "u_f[%u].rgb", 4u + (k & 3u));
        else snprintf(r->e, sizeof r->e, "gx_v3(u_f[%u].%c)", 4u + (k & 3u), RGBA[(k - 16u) >> 2]);
    } else {
        snprintf(r->e, sizeof r->e, "gx_v3(0.0)");
    }
}
/* P2-P5: la de alfa (float) */
static void ent_alfa(Ent* r, const GxTevForma* f, const GxTevEtapa* e, unsigned sel) {
    const uint8_t* swt = f->swap[e->swap_tex];
    const uint8_t* swr = f->swap[e->swap_ras];
    r->reg = sel < 4, r->cero = sel == 7;
    if (sel < 4) snprintf(r->e, sizeof r->e, "r%u.a", sel);
    else if (sel == 4) {
        if (e->tex) snprintf(r->e, sizeof r->e, "tx.%c", RGBA[swt[3] & 3u]);
        else snprintf(r->e, sizeof r->e, "255.0");
    } else if (sel == 5) {
        if (e->canal <= 1) snprintf(r->e, sizeof r->e, "rs.%c", RGBA[swr[3] & 3u]);
        else snprintf(r->e, sizeof r->e, "0.0"), r->cero = 1;
    } else if (sel == 6) {
        const unsigned k = e->kasel;
        if (k < 8) snprintf(r->e, sizeof r->e, "%d.0", KFRAC[k]);
        else if (k < 16) snprintf(r->e, sizeof r->e, "0.0"), r->cero = 1;
        else snprintf(r->e, sizeof r->e, "u_f[%u].%c", 4u + (k & 3u), RGBA[(k - 16u) >> 2]);
    } else {
        snprintf(r->e, sizeof r->e, "0.0");
    }
}

int gxsomb_rapido; /* RKO (11/12/26 11:19) — T9.19 (B): gxsomb.h */
static int s_rap; /* gxsomb_rapido && !banco, para el texto en curso (texto_frag) */
#define RAP0 (s_rap ? "(" : "floor(") /* floor(x * 255.0 + 0.5) → (x * 255.0) */
#define RAP1 (s_rap ? ")" : " + 0.5)")
/* P6 con bias ≠ 3 para una mitad: t = "vec3"/"float", bc = la difusión de un escalar ("gx_v3" o ""), x = sufijo de las variables ("c"/"a").
 * Lo que se pliega en el texto (exacto, y así el sombreador no depende de que el compilador pliegue 0·x): C = 0 → L = A·256 y (L·2^izq + K)>>8
 * = A·2^izq (K < 256); A = B = 0 → L = 0; A = 0 → L = B·C'; B = 0 → L = A·(256 − C'). */
static void formula(Sal* o, const char* bc, char x, const Ent* A, const Ent* B, const Ent* C, unsigned op, unsigned bias, unsigned esc) {
    static const char* const IZQ[4] = {"", " * 2.0", " * 4.0", ""};
    const char* L = NULL;
    char base[64];
    if (C->cero || (A->cero && B->cero)) {
        if (!A->cero) {
            if (esc == 1 || esc == 2) pon(o, "    l%c = %sa%s;\n", x, x == 'c' ? "c" : "a", IZQ[esc]), L = "l";
            else L = x == 'c' ? "ca" : "aa";
        }
    } else {
        if (s_rap) pon(o, "    %c2 = %cc * 1.00392157;\n", x, x); /* T9.19 (B): rápido, C' ≈ C·256/255 */
        else pon(o, "    %c2 = %cc + floor(%cc * 0.0078125);\n", x, x, x); /* C' = C + (C >> 7) */
        if (A->cero) pon(o, "    l%c = %cb * %c2;\n", x, x, x);
        else if (B->cero) pon(o, "    l%c = %ca * (256.0 - %c2);\n", x, x, x);
        else pon(o, "    l%c = %ca * (256.0 - %c2) + %cb * %c2;\n", x, x, x, x, x);
        if (s_rap) pon(o, "    l%c = l%c%s * 0.00390625;\n", x, x, IZQ[esc]); /* T9.19 (B): rápido, sin redondeo */
        else pon(o, "    l%c = floor((l%c%s + %s) * 0.00390625);\n", x, x, IZQ[esc], esc == 3 ? "0.0" : (op ? "127.0" : "128.0"));
        L = "l";
    }
    /* R = (D + B0)·2^izq ± L; R >> der */
    if (bias == 1 || bias == 2) snprintf(base, sizeof base, "(%cd %c %s(128.0))", x, bias == 1 ? '+' : '-', bc);
    else snprintf(base, sizeof base, "%cd", x);
    if (L) {
        if (L[0] == 'l') pon(o, "    r%c = %s%s %c l%c;\n", x, base, IZQ[esc], op ? '-' : '+', x);
        else pon(o, "    r%c = %s%s %c %s;\n", x, base, IZQ[esc], op ? '-' : '+', L);
    } else {
        pon(o, "    r%c = %s%s;\n", x, base, IZQ[esc]);
    }
    if (esc == 3) pon(o, s_rap ? "    r%c = r%c * 0.5;\n" : "    r%c = floor(r%c * 0.5);\n", x, x); /* T9.19 (B): rápido */
}

/* P6 con bias = 3 (comparación): cond sobre las entradas A y B de COLOR (ca, cb) de la etapa; alfa con modo 6-7 sobre aa, ab */
static void comparacion(Sal* o, char x, unsigned op, unsigned esc) {
    const unsigned modo = esc * 2u + op;
    const char* f = (modo & 1u) ? "gx_eq" : "gx_gt";
    switch (modo >> 1) {
    case 0: pon(o, "    rk = %s(ca.r, cb.r);\n", f); break;
    case 1: pon(o, "    rk = %s(ca.g * 256.0 + ca.r, cb.g * 256.0 + cb.r);\n", f); break;
    case 2: pon(o, "    rk = %s((ca.b * 65536.0 + ca.g * 256.0) + ca.r, (cb.b * 65536.0 + cb.g * 256.0) + cb.r);\n", f); break;
    default:
        if (x == 'c') {
            pon(o, "    rc = cd + cc * vec3(%s(ca.r, cb.r), %s(ca.g, cb.g), %s(ca.b, cb.b));\n", f, f, f);
            return;
        }
        pon(o, "    rk = %s(aa, ab);\n", f);
        break;
    }
    if (x == 'c') pon(o, "    rc = cd + cc * rk;\n");
    else pon(o, "    ra = ad + ac * rk;\n");
}

static void sujetar(Sal* o, char x, unsigned clamp) {
    if (x == 'c') {
        if (clamp) pon(o, "    rc = max(min(rc, gx_v3(255.0)), gx_v3(0.0));\n");
        else pon(o, "    rc = max(min(rc, gx_v3(1023.0)), gx_v3(-1024.0));\n");
    } else {
        if (clamp) pon(o, "    ra = max(min(ra, 255.0), 0.0);\n");
        else pon(o, "    ra = max(min(ra, 1023.0), -1024.0);\n");
    }
}

static const char* comp_alfa(unsigned c) {
    switch (c) {
    case 1: return "<";
    case 2: return "==";
    case 3: return "<=";
    case 4: return ">";
    case 5: return "!=";
    case 6: return ">=";
    default: return NULL;
    }
}
int gxsomb_descarte_trivial = 1; /* RKO (11/12/26 11:16) — T9.19 (B): gxsomb.h */
/* RKO (11/12/26 11:16) — T9.19 (B): la comparación de alfa pasa siempre (sin mirar o.a): con comp «siempre» (7) / «nunca» (0) en las dos y su operación */
static int alfa_siempre_pasa(const GxTevForma* f) {
    int p0, p1;
    if (comp_alfa(f->ac_comp0) || comp_alfa(f->ac_comp1)) return 0;
    p0 = f->ac_comp0 == 7, p1 = f->ac_comp1 == 7;
    switch (f->ac_op & 3u) {
    case 0: return p0 && p1;
    case 1: return p0 || p1;
    case 2: return p0 != p1;
    default: return p0 == p1;
    }
}

/* el cuerpo del fragmento: funciones auxiliares + gx_tev (igual con banco = 0 y 1) */
static void cuerpo_frag(Sal* o, const GxTevForma* f) {
    unsigned s;
    const unsigned n = f->n_etapas >= 1 && f->n_etapas <= GXTEV_NETAPAS ? f->n_etapas : 1u;
    const GxTevEtapa* u = &f->etapa[n - 1u];
    pon(o, "%s", CUERPO_INI);
    pon(o, "vec3 gx_v3(float x) { return vec3(x, x, x); }\n");
    if (s_rap) { /* T9.19 (B): rápido, sin el & 255 (los registros sujetos ya están en 0-255) */
        pon(o, "float gx_u8a(float x) { return x; }\n");
        pon(o, "vec3 gx_u8c(vec3 x) { return x; }\n");
    } else {
        pon(o, "float gx_u8a(float x) { return x - 256.0 * floor(x * 0.00390625); }\n"); /* & 255 (P6, P7) */
        pon(o, "vec3 gx_u8c(vec3 x) { return x - 256.0 * floor(x * 0.00390625); }\n");
    }
    pon(o, "float gx_gt(float a, float b) { return a > b ? 1.0 : 0.0; }\n");
    pon(o, "float gx_eq(float a, float b) { return a == b ? 1.0 : 0.0; }\n");
    if (f->niebla && f->niebla_rango) /* la tabla k[0..9] sin índices dinámicos (GLSL ES 1.00, apéndice A: en el fragmento, solo constantes) */
        pon(o, "float gx_kn(float i) {\n  vec4 a = u_f[11];\n  vec4 b = u_f[12];\n  vec4 c = u_f[13];\n"
               "  return i < 4.0 ? (i < 2.0 ? (i < 1.0 ? a.x : a.y) : (i < 3.0 ? a.z : a.w))\n"
               "       : (i < 8.0 ? (i < 6.0 ? (i < 5.0 ? b.x : b.y) : (i < 7.0 ? b.z : b.w)) : (i < 9.0 ? c.x : c.y));\n}\n");
    pon(o, "void gx_tev(out vec4 sal, out float desc, out float aefb)\n{\n");
    pon(o, "  vec4 r0 = u_f[0];\n  vec4 r1 = u_f[1];\n  vec4 r2 = u_f[2];\n  vec4 r3 = u_f[3];\n"); /* P1 */
    pon(o, "  vec4 tx = vec4(0.0, 0.0, 0.0, 0.0);\n  vec4 rs = vec4(0.0, 0.0, 0.0, 0.0);\n");
    pon(o, "  vec3 ca; vec3 cb; vec3 cc; vec3 cd; vec3 c2; vec3 lc; vec3 rc;\n");
    pon(o, "  float aa; float ab; float ac; float ad; float a2; float la; float ra; float rk;\n");
    for (s = 0; s < n; s++) {
        const GxTevEtapa* e = &f->etapa[s];
        const unsigned l = lee(e);
        Ent A, B, C, D, a, b, c, d;
        pon(o, "  { // etapa %u\n", s);
        if (e->tex) pon(o, "    tx = gx_tex%u();\n", s);
        if ((l & (L_RASC | L_RASA)) && e->canal <= 1) pon(o, "    rs = gx_ras%u();\n", (unsigned)e->canal);
        ent_color(&A, f, e, e->c_a), ent_color(&B, f, e, e->c_b), ent_color(&C, f, e, e->c_c), ent_color(&D, f, e, e->c_d);
        ent_alfa(&a, f, e, e->a_a), ent_alfa(&b, f, e, e->a_b), ent_alfa(&c, f, e, e->a_c), ent_alfa(&d, f, e, e->a_d);
        /* P6: a, b, c de 8 bits (solo los registros pueden salirse de 0-255); d tal cual */
        pon(o, A.reg ? "    ca = gx_u8c(%s);\n" : "    ca = %s;\n", A.e);
        pon(o, B.reg ? "    cb = gx_u8c(%s);\n" : "    cb = %s;\n", B.e);
        pon(o, C.reg ? "    cc = gx_u8c(%s);\n" : "    cc = %s;\n", C.e);
        pon(o, "    cd = %s;\n", D.e);
        pon(o, a.reg ? "    aa = gx_u8a(%s);\n" : "    aa = %s;\n", a.e);
        pon(o, b.reg ? "    ab = gx_u8a(%s);\n" : "    ab = %s;\n", b.e);
        pon(o, c.reg ? "    ac = gx_u8a(%s);\n" : "    ac = %s;\n", c.e);
        pon(o, "    ad = %s;\n", d.e);
        if (e->c_bias != 3) formula(o, "gx_v3", 'c', &A, &B, &C, e->c_op, e->c_bias, e->c_esc);
        else comparacion(o, 'c', e->c_op, e->c_esc);
        sujetar(o, 'c', e->c_clamp);
        if (e->a_bias != 3) formula(o, "", 'a', &a, &b, &c, e->a_op, e->a_bias, e->a_esc);
        else comparacion(o, 'a', e->a_op, e->a_esc);
        sujetar(o, 'a', e->a_clamp);
        pon(o, "    r%u.rgb = rc;\n    r%u.a = ra;\n  }\n", e->c_dest & 3u, e->a_dest & 3u); /* las dos mitades leyeron los de antes */
    }
    /* P7 */
    pon(o, "  vec4 o = vec4(gx_u8c(r%u.rgb), gx_u8a(r%u.a));\n", u->c_dest & 3u, u->a_dest & 3u);
    /* P8 */
    {
        const char* c0 = comp_alfa(f->ac_comp0);
        const char* c1 = comp_alfa(f->ac_comp1);
        static const char* const OP[4] = {"p0 && p1", "p0 || p1", "p0 != p1", "p0 == p1"};
        if (c0) pon(o, "  bool p0 = o.a %s u_f[8].x;\n", c0);
        else pon(o, "  bool p0 = %s;\n", f->ac_comp0 == 7 ? "true" : "false");
        if (c1) pon(o, "  bool p1 = o.a %s u_f[8].y;\n", c1);
        else pon(o, "  bool p1 = %s;\n", f->ac_comp1 == 7 ? "true" : "false");
        pon(o, "  desc = (%s) ? 0.0 : 1.0;\n", OP[f->ac_op & 3u]);
    }
    /* P9 */
    if (f->niebla) {
        pon(o, "  {\n    float ze;\n");
        if (!f->niebla_orto) {
            pon(o, "    float den = u_f[9].z - floor(gx_z() * u_f[9].w);\n"); /* (int)bm − (int)(z >> bs), exacto */
            pon(o, "    ze = (u_f[9].x * 16777216.0) / den;\n");
        } else {
            pon(o, "    ze = (u_f[9].x * gx_z()) * 5.9604644775390625e-08;\n"); /* /2^24 = ·2^-24, el mismo redondeo */
        }
        if (f->niebla_rango) {
            pon(o, "    float dx = abs(gx_x() - u_f[10].w);\n    float ii = floor(dx * 0.03125);\n    float fr = dx - 32.0 * ii;\n");
            pon(o, "    float kb = ii < 0.5 ? 256.0 : gx_kn(min(ii - 1.0, 9.0));\n    float ka = gx_kn(min(ii, 9.0));\n");
            pon(o, "    ze = ze * ((kb * (32.0 - fr) + ka * fr) * 0.0001220703125);\n"); /* kf/8192 */
        }
        pon(o, "    float g = ze - u_f[9].y;\n    g = g > 0.0 ? min(g, 1.0) : 0.0;\n"); /* un NaN da 0 */
        switch (f->niebla) {
        case 4: pon(o, "    float fz = 1.0 - exp2(-8.0 * g);\n"); break;
        case 5: pon(o, "    float fz = 1.0 - exp2((-8.0 * g) * g);\n"); break;
        case 6: pon(o, "    float fz = exp2(-8.0 * (1.0 - g));\n"); break;
        case 7: pon(o, "    float h = 1.0 - g;\n    float fz = exp2((-8.0 * h) * h);\n"); break;
        default: pon(o, "    float fz = g;\n"); break;
        }
        pon(o, "    float q = max(min(floor(fz * 256.0 + 0.5), 256.0), 0.0);\n");
        pon(o, "    o.rgb = floor((o.rgb * (256.0 - q) + u_f[10].rgb * q) * 0.00390625);\n  }\n");
    }
    /* P10 */
    pon(o, "  sal = o;\n  aefb = %s;\n}\n", f->dst_alfa ? "u_f[8].z" : "o.a");
    pon(o, "%s", CUERPO_FIN);
}

/* el (s, t, q) del j-ésimo texgen empaquetado: floats 3j..3j+2 de v_t* */
static void tc_empaquetado(char* b, size_t n, unsigned j) {
    const unsigned f0 = 3u * j;
    snprintf(b, n, "vec3(v_t%u.%c, v_t%u.%c, v_t%u.%c)", f0 / 4u, XYZW[f0 % 4u], (f0 + 1u) / 4u, XYZW[(f0 + 1u) % 4u], (f0 + 2u) / 4u,
             XYZW[(f0 + 2u) % 4u]);
}

/* RKO (02/12/26 21:58) — T9.10c (A): lo que escribe el main de producción (GxSombOpc.salida; con 0, «s / 255.0» como siempre). En GLSL; el CG
 * pasa por la misma traducción de palabras que el resto (vec4 → float4) */
static const char* sal_expr(const GxSombOpc* op) {
    static const char* const base[6] = {"s / 255.0", "(255.0 - s) / 255.0", "vec4(0.0, 0.0, 0.0, 0.0)", "vec4(1.0, 1.0, 1.0, 1.0)", "u_id",
                                        /* 5: diagnóstico: la z de 24 bits (gx_z) en r (alta), g, b — GLES2 no lee la Z de un FBO */
                                        "vec4(floor(gx_z() / 65536.0), mod(floor(gx_z() / 256.0), 256.0), mod(gx_z(), 256.0), 255.0) / 255.0"};
    static const char* const conae[5] = {"vec4(s.rgb / 255.0, ae / 255.0)", "vec4((255.0 - s.rgb) / 255.0, ae / 255.0)",
                                         "vec4(0.0, 0.0, 0.0, ae / 255.0)", "vec4(1.0, 1.0, 1.0, ae / 255.0)", "vec4(u_id.rgb, ae / 255.0)"};
    const unsigned b = op->banco ? 0u : op->salida & 0xFu;
    if (b > 5u) return base[0];
    if (b == 5u) return base[5];
    return (!op->banco && (op->salida & 0x10u)) ? conae[b] : base[b];
}

static int texto_frag(Sal* o, const GxTevForma* f, const GxSombOpc* op) {
    GxSombDisp d;
    unsigned s, k, nvt;
    const unsigned n = f->n_etapas >= 1 && f->n_etapas <= GXTEV_NETAPAS ? f->n_etapas : 1u;
    const char* fc = o->cg ? "gx_fc" : "gl_FragCoord";
    gxsomb_disposicion(f, op, &d);
    s_rap = gxsomb_rapido && !op->banco; /* T9.19 (B) */
    if (!op->banco && (op->salida & 0xFu) == 5u) d.lee_z = 1; /* RKO (02/12/26 22:15) — T9.10c (A): la salida de la z (diagnóstico) lee gx_z */
    nvt = (3u * d.n_ftg + 3u) / 4u;
    if (!o->cg) pon(o, "#version 100\nprecision highp float;\n");
    pon(o, "// gxsomb: fragmento %s%s, %u etapas\n", o->cg ? "CG" : "GLSL ES 1.00", op->banco ? " (banco)" : "", n);
    pon(o, "uniform vec4 u_f[%u];\n", GXSOMB_NF);
    if (!op->banco && (op->salida & 0xFu) == 4u) pon(o, "uniform vec4 u_id;\n"); /* RKO (02/12/26 21:58) — T9.10c (A) */
    /* el prólogo */
    if (op->banco) {
        pon(o, "uniform sampler2D u_banco_dat;\nuniform vec4 u_banco;\n");
        if (o->cg) pon(o, "static vec4 gx_fc;\n");
        pon(o, "vec4 gx_dat(float k) {\n  float i = floor(%s.y) * u_banco.x + floor(%s.x);\n", fc, fc);
        pon(o, "  return floor(texture2D(u_banco_dat, vec2((k + 0.5) / %u.0, (i + 0.5) / u_banco.y)) * 255.0 + 0.5);\n}\n", GXSOMB_BANCO_TEXELS);
        for (s = 0; s < n; s++)
            if (f->etapa[s].tex) pon(o, "vec4 gx_tex%u() { return gx_dat(%u.0); }\n", s, s);
        for (k = 0; k < 2; k++)
            if (d.ras & (1u << k)) pon(o, "vec4 gx_ras%u() { return gx_dat(%u.0); }\n", k, 16u + k);
        if (d.lee_z) pon(o, "float gx_z() { vec4 v = gx_dat(18.0); return (v.b * 65536.0 + v.g * 256.0) + v.r; }\n");
        if (d.lee_x) pon(o, "float gx_x() { vec4 v = gx_dat(19.0); return (v.g * 256.0 + v.r) - 32768.0; }\n");
    } else {
        for (k = 0; k < 8; k++)
            if (d.mapas & (1u << k)) pon(o, "uniform sampler2D u_mapa%u;\n", k);
        /* RKO (02/12/26 22:37) — T9.10c (A): el LOD bias de GX de cada mapa (mode0 bits 9-16, s8/32; GLES2 no tiene GL_TEXTURE_LOD_BIAS): u_lod[m/4][m%4],
         * con el 3.er argumento de texture2D (GLSL ES 1.00 §8.7, solo en el fragmento) / tex2Dbias en CG */
        if (d.mapas) pon(o, "uniform vec4 u_lod[2];\n");
        if (o->cg) {
            for (k = 0; k < nvt; k++) pon(o, "static vec4 v_t%u;\n", k);
            for (k = 0; k < 2; k++)
                if (d.ras & (1u << k)) pon(o, "static vec4 v_c%u;\n", k);
            if (d.lee_z) pon(o, "static vec2 v_zw;\n");
            if (d.lee_x) pon(o, "static vec4 gx_fc;\n");
        } else {
            for (k = 0; k < nvt; k++) pon(o, "varying vec4 v_t%u;\n", k);
            for (k = 0; k < 2; k++)
                if (d.ras & (1u << k)) pon(o, "varying vec4 v_c%u;\n", k);
            if (d.lee_z) pon(o, "varying vec2 v_zw;\n");
        }
        if (d.lee_z) pon(o, "uniform vec4 u_zr;\n");
        for (s = 0; s < n; s++) {
            const GxTevEtapa* e = &f->etapa[s];
            char tc[96];
            unsigned j = 0;
            if (!e->tex) continue;
            while (j < d.n_ftg && d.ftg[j] != e->texcoord) j++;
            tc_empaquetado(tc, sizeof tc, j);
            if (o->cg)
                pon(o, "vec4 gx_tex%u() {\n  vec3 tc = %s;\n  return %stex2Dbias(u_mapa%u, vec4(tc.xy / tc.z, 0.0, u_lod[%u].%c)) * 255.0%s;\n}\n",
                    s, tc, RAP0, (unsigned)e->texmap, (unsigned)e->texmap / 4u, XYZW[e->texmap % 4u], RAP1);
            else
                pon(o, "vec4 gx_tex%u() {\n  vec3 tc = %s;\n  return %stexture2D(u_mapa%u, tc.xy / tc.z, u_lod[%u].%c) * 255.0%s;\n}\n", s, tc,
                    RAP0, (unsigned)e->texmap, (unsigned)e->texmap / 4u, XYZW[e->texmap % 4u], RAP1);
        }
        for (k = 0; k < 2; k++)
            if (d.ras & (1u << k))
                pon(o, "vec4 gx_ras%u() { return %smax(min(v_c%u, vec4(1.0, 1.0, 1.0, 1.0)), vec4(0.0, 0.0, 0.0, 0.0)) * 255.0%s; }\n", k, RAP0, k, RAP1);
        /* RKO (02/12/26 22:15) — T9.10c (A): la z NO sale de gl_FragCoord.z: en GLSL ES 1.00 gl_FragCoord es mediump (§7.2) y Mesa lo baja a 16 bits
         * (×16777215 daba 0: toda la niebla con z = 0). Sale del varying v_zw = (z, w) del clip de GL (v_zw.x/v_zw.y es la z de NDC, lineal en
         * pantalla como la del rasterizador) con u_zr = (sz/2, oz − sz/2) del viewport de GX (gxgl.c): la z de 24 bits de GX */
        if (d.lee_z) pon(o, "float gx_z() { return floor(u_zr.x * (v_zw.x / v_zw.y) + u_zr.y + 0.5); }\n");
        if (d.lee_x) pon(o, "float gx_x() { return floor(%s.x * u_f[13].z + u_f[13].w); }\n", fc);
    }
    cuerpo_frag(o, f);
    /* main */
    if (o->cg) {
        int coma = 0;
        pon(o, "vec4 main(");
        if (!op->banco) {
            for (k = 0; k < nvt; k++) pon(o, "%svec4 i_t%u : TEXCOORD%u", coma++ ? ", " : "", k, k);
            for (k = 0; k < 2; k++)
                if (d.ras & (1u << k)) pon(o, "%svec4 i_c%u : TEXCOORD%u", coma++ ? ", " : "", k, 6u + k);
        }
        if (!op->banco && d.lee_z) pon(o, "%svec2 i_zw : TEXCOORD8", coma++ ? ", " : "");
        if (op->banco || d.lee_x) pon(o, "%svec4 i_wpos : WPOS", coma++ ? ", " : "");
        pon(o, ") : COLOR\n{\n");
        if (!op->banco) {
            for (k = 0; k < nvt; k++) pon(o, "  v_t%u = i_t%u;\n", k, k);
            for (k = 0; k < 2; k++)
                if (d.ras & (1u << k)) pon(o, "  v_c%u = i_c%u;\n", k, k);
        }
        if (!op->banco && d.lee_z) pon(o, "  v_zw = i_zw;\n");
        if (op->banco || d.lee_x) pon(o, "  gx_fc = i_wpos;\n");
        pon(o, "  vec4 s;\n  float d;\n  float ae;\n  gx_tev(s, d, ae);\n");
        if (op->banco)
            pon(o, "  if (u_banco.z < 0.5) return s / 255.0;\n  if (u_banco.z < 1.5) return vec4(d, ae / 255.0, 0.0, 0.0);\n");
        pon(o, "%s  return %s;\n}\n", gxsomb_descarte_trivial || op->banco || !alfa_siempre_pasa(f) ? "  if (d > 0.5) discard;\n" : "", sal_expr(op)); /* T9.19 (B) */
    } else {
        pon(o, "void main()\n{\n  vec4 s;\n  float d;\n  float ae;\n  gx_tev(s, d, ae);\n");
        if (op->banco)
            pon(o, "  if (u_banco.z < 0.5) { gl_FragColor = s / 255.0; return; }\n"
                   "  if (u_banco.z < 1.5) { gl_FragColor = vec4(d, ae / 255.0, 0.0, 0.0); return; }\n");
        pon(o, "%s  gl_FragColor = %s;\n}\n", gxsomb_descarte_trivial || op->banco || !alfa_siempre_pasa(f) ? "  if (d > 0.5) discard;\n" : "", sal_expr(op)); /* T9.19 (B) */
    }
    return 0;
}

/* ---------------------------------------------------------------- el vértice (§V) */
static const char* const ATR_TIPO[17] = {"vec3", "vec3", "vec3", "vec3", "vec4", "vec4", "vec2", "vec2", "vec2", "vec2",
                                         "vec2", "vec2", "vec2", "vec2", "vec2", "vec4", "vec4"};
static void atr_nombre(char* b, size_t n, unsigned k) {
    static const char* const NOM[6] = {"a_pos", "a_nrm", "a_bin", "a_tan", "a_clr0", "a_clr1"};
    if (k < 6) snprintf(b, n, "%s", NOM[k]);
    else if (k < 14) snprintf(b, n, "a_tex%u", k - 6u);
    else snprintf(b, n, "%s", k == 14 ? "a_mpn" : k == 15 ? "a_mtg0" : "a_mtg1");
}

/* un canal (V2): c = 0 COLOR0 (.rgb de c0), 1 COLOR1, 2 ALPHA0 (.a de c0), 3 ALPHA1 */
static void canal(Sal* o, const GxTevForma* f, const GxSombDisp* d, unsigned c) {
    const GxTevCanal* ch = &f->canal[c];
    const unsigned col = c & 1u;
    const int rgb = c < 2;
    const char* t = rgb ? "vec3" : "float";
    const char* sw = rgb ? "rgb" : "a";
    unsigned i, r = 0;
    pon(o, "  { // canal %u\n", c);
    if (ch->mat_vtx) pon(o, "    %s mat = a_clr%u.%s;\n", t, col, sw);
    else pon(o, "    %s mat = u_v[%u].%s;\n", t, col, sw);
    if (!ch->luz) {
        pon(o, "    c%u.%s = mat;\n  }\n", col, sw);
        return;
    }
    if (ch->amb_vtx) pon(o, "    %s s = a_clr%u.%s;\n", t, col, sw);
    else pon(o, "    %s s = u_v[%u].%s;\n", t, 2u + col, sw);
    for (i = 0; i < 8; i++) {
        unsigned b;
        if (!(ch->luces & (1u << i))) continue;
        while (r < d->n_luces && d->luz[r] != i) r++;
        b = d->v_luz + 4u * r;
        pon(o, "    { // luz %u\n", i);
        pon(o, "      vec3 L = u_v[%u].xyz - P;\n      float d2 = gx_d3(L, L);\n      float dd = sqrt(d2);\n      if (d2 > 0.0) L = L / dd;\n", b);
        if (ch->atenuacion == 3) { /* SPOT */
            pon(o, "      float cs = gx_d3(L, u_v[%u].xyz);\n      cs = cs > 0.0 ? cs : 0.0;\n", b + 1u);
            pon(o, "      float ca = (u_v[%u].w + u_v[%u].w * cs) + u_v[%u].w * (cs * cs);\n", b, b + 1u, b + 2u);
            pon(o, "      float da = (u_v[%u].x + u_v[%u].y * dd) + u_v[%u].z * d2;\n", b + 2u, b + 2u, b + 2u);
            pon(o, "      float at = ca / da;\n      at = at > 0.0 ? at : 0.0;\n");
        } else if (ch->atenuacion == 1) { /* SPEC */
            pon(o, "      float t = gx_d3(N, L) >= 0.0 ? gx_d3(N, u_v[%u].xyz) : 0.0;\n      t = t > 0.0 ? t : 0.0;\n", b + 1u);
            pon(o, "      float ca = (u_v[%u].w + u_v[%u].w * t) + u_v[%u].w * (t * t);\n", b, b + 1u, b + 2u);
            pon(o, ch->difusa != 0 ? "      vec3 kk = gx_nrm(u_v[%u].xyz);\n" : "      vec3 kk = u_v[%u].xyz;\n", b + 2u);
            pon(o, "      float da = (kk.x + kk.y * t) + kk.z * (t * t);\n      float at = ca / da;\n      at = at > 0.0 ? at : 0.0;\n");
        } else {
            pon(o, "      float at = 1.0;\n");
        }
        if (ch->difusa == 1) pon(o, "      float df = gx_d3(L, N);\n");
        else if (ch->difusa == 2) pon(o, "      float df = gx_d3(L, N);\n      df = df > 0.0 ? df : 0.0;\n");
        else pon(o, "      float df = 1.0;\n");
        pon(o, "      s = s + (at * df) * u_v[%u].%s;\n    }\n", b + 3u, sw);
    }
    pon(o, "    c%u.%s = mat * %s(s);\n  }\n", col, sw, rgb ? "gx_sat3" : "gx_sat1");
}

static void cuerpo_vert(Sal* o, const GxTevForma* f, const GxSombDisp* d) {
    unsigned k, n, c, coma = 0;
    char nom[16];
    pon(o, "%s", CUERPO_INI);
    pon(o, "vec3 gx_v3(float x) { return vec3(x, x, x); }\n");
    pon(o, "float gx_f4(vec4 m, vec4 v) { return ((m.x * v.x + m.y * v.y) + m.z * v.z) + m.w * v.w; }\n");
    pon(o, "float gx_d3(vec3 a, vec3 b) { return (a.x * b.x + a.y * b.y) + a.z * b.z; }\n");
    pon(o, "vec3 gx_nrm(vec3 v) { float d2 = gx_d3(v, v); return d2 > 0.0 ? v / sqrt(d2) : v; }\n");
    pon(o, "float gx_sat1(float x) { return x > 0.0 ? min(x, 1.0) : 0.0; }\n");
    pon(o, "vec3 gx_sat3(vec3 x) { return vec3(gx_sat1(x.x), gx_sat1(x.y), gx_sat1(x.z)); }\n");
    pon(o, "void gx_vtx(");
    for (k = 0; k < 17; k++) {
        if (!(d->atrib & (1u << k))) continue;
        atr_nombre(nom, sizeof nom, k);
        pon(o, "%s%s %s", coma++ ? ", " : "", ATR_TIPO[k], nom);
    }
    pon(o, ",\n            out vec3 P, out vec3 N, out vec4 c0, out vec4 c1");
    for (n = 0; n < 8; n++) pon(o, ", out vec3 t%u", n);
    pon(o, ")\n{\n");
    /* V1 */
    pon(o, "  int ip = int(a_mpn.x) * 3;\n  vec4 p4 = vec4(a_pos, 1.0);\n");
    pon(o, "  P = vec3(gx_f4(u_pal[ip], p4), gx_f4(u_pal[ip + 1], p4), gx_f4(u_pal[ip + 2], p4));\n");
    pon(o, "  int in3 = int(a_mpn.y) * 3;\n  vec4 n0 = u_pal[in3];\n  vec4 n1 = u_pal[in3 + 1];\n  vec4 n2 = u_pal[in3 + 2];\n");
    pon(o, "  vec3 m0 = n0.xyz;\n  vec3 m1 = vec3(n0.w, n1.x, n1.y);\n  vec3 m2 = vec3(n1.z, n1.w, n2.x);\n");
    pon(o, "  N = vec3(gx_d3(m0, a_nrm), gx_d3(m1, a_nrm), gx_d3(m2, a_nrm));\n  if (gx_d3(N, N) > 1.0e-10) N = gx_nrm(N);\n");
    if (d->atrib & GXSOMB_A_TAN) {
        pon(o, "  vec3 T = vec3(gx_d3(m0, a_tan), gx_d3(m1, a_tan), gx_d3(m2, a_tan));\n");
        pon(o, "  vec3 B = vec3(gx_d3(m0, a_bin), gx_d3(m1, a_bin), gx_d3(m2, a_bin));\n");
    }
    pon(o, "  c0 = vec4(0.0, 0.0, 0.0, 0.0);\n  c1 = vec4(0.0, 0.0, 0.0, 0.0);\n");
    for (n = 0; n < 8; n++) pon(o, "  t%u = gx_v3(0.0);\n", n);
    /* V2 */
    for (c = 0; c < 4; c++)
        if (f->canal[c].usado) canal(o, f, d, c);
    /* V3 */
    for (n = 0; n < GXTEV_NTEXGEN; n++) {
        const GxTevTexgen* t = &f->tg[n];
        unsigned r = 0;
        if (!t->usado) continue;
        pon(o, "  { // texgen %u\n", n);
        if (t->tipo == 1) {
            const unsigned e = t->emb_src & 7u;
            while (r < d->n_luces && d->luz[r] != (t->emb_luz & 7u)) r++;
            pon(o, "    vec3 Le = gx_nrm(u_v[%u].xyz - P);\n", d->v_luz + 4u * r);
            if (e < n) pon(o, "    t%u = vec3(t%u.x + gx_d3(Le, T), t%u.y + gx_d3(Le, B), 1.0);\n  }\n", n, e, e);
            else pon(o, "    t%u = vec3(0.0 + gx_d3(Le, T), 0.0 + gx_d3(Le, B), 1.0);\n  }\n", n);
            continue;
        }
        if (t->tipo == 0) {
            char ent[32];
            if (t->fila == 0) snprintf(ent, sizeof ent, "a_pos");
            else if (t->fila == 1) snprintf(ent, sizeof ent, "a_nrm");
            else if (t->fila == 3) snprintf(ent, sizeof ent, "a_bin");
            else if (t->fila == 4) snprintf(ent, sizeof ent, "a_tan");
            else if (t->fila >= 5 && t->fila <= 12) snprintf(ent, sizeof ent, "vec3(a_tex%u, 1.0)", t->fila - 5u);
            else snprintf(ent, sizeof ent, "gx_v3(0.0)");
            pon(o, "    vec3 e = %s;\n    vec4 v = vec4(e.x, e.y, %s, 1.0);\n", ent, t->forma ? "e.z" : "1.0");
            pon(o, "    int it = int(a_mtg%u.%c) * 3;\n", n / 4u, XYZW[n % 4u]);
            pon(o, "    t%u = vec3(gx_f4(u_pal[it], v), gx_f4(u_pal[it + 1], v), %s);\n", n, t->proy ? "gx_f4(u_pal[it + 2], v)" : "1.0");
        } else {
            pon(o, "    t%u = vec3(c%u.r, c%u.g, 1.0);\n", n, t->tipo - 2u, t->tipo - 2u); /* SRTG */
        }
        if (t->post) {
            unsigned j = 0, b;
            while (j < d->n_post && d->post[j] != n) j++;
            b = d->v_post + 3u * j;
            if (t->normalizar) pon(o, "    t%u = gx_nrm(t%u);\n", n, n);
            pon(o, "    vec4 w = vec4(t%u, 1.0);\n    t%u = vec3(gx_f4(u_v[%u], w), gx_f4(u_v[%u], w), gx_f4(u_v[%u], w));\n", n, n, b, b + 1u, b + 2u);
        }
        pon(o, "  }\n");
    }
    pon(o, "}\n%s", CUERPO_FIN);
}

static int texto_vert(Sal* o, const GxTevForma* f, const GxSombOpc* op) {
    GxSombDisp d;
    unsigned k, n, nvt, coma = 0;
    char nom[16];
    if (o->cg && op->banco) return GXSOMB_ERR_OPC;
    gxsomb_disposicion(f, op, &d);
    s_rap = gxsomb_rapido && !op->banco; /* T9.19 (B) */
    if (!op->banco && (op->salida & 0xFu) == 5u) d.lee_z = 1; /* RKO (02/12/26 22:15) — T9.10c (A): la salida de la z (diagnóstico) lee gx_z */
    nvt = (3u * d.n_ftg + 3u) / 4u;
    if (!o->cg) pon(o, "#version 100\nprecision highp float;\n");
    pon(o, "// gxsomb: vértice %s%s\n", o->cg ? "CG" : "GLSL ES 1.00", op->banco ? " (banco)" : "");
    pon(o, "uniform vec4 u_v[%u];\nuniform vec4 u_pal[%u];\n", d.nv, 3u * op->max_paleta);
    if (!op->banco) pon(o, "uniform vec4 u_proy[4];\n");
    if (!o->cg) {
        for (k = 0; k < 17; k++) {
            if (!(d.atrib & (1u << k))) continue;
            atr_nombre(nom, sizeof nom, k);
            pon(o, "attribute %s %s;\n", ATR_TIPO[k], nom);
        }
        if (op->banco) {
            pon(o, "varying vec4 v_b_pos;\nvarying vec4 v_b_nrm;\nvarying vec4 v_b_clr0;\nvarying vec4 v_b_clr1;\n");
            for (n = 0; n < 8; n++) pon(o, "varying vec4 v_b_tg%u;\n", n);
        } else {
            for (k = 0; k < nvt; k++) pon(o, "varying vec4 v_t%u;\n", k);
            for (k = 0; k < 2; k++)
                if (d.ras & (1u << k)) pon(o, "varying vec4 v_c%u;\n", k);
            if (d.lee_z) pon(o, "varying vec2 v_zw;\n"); /* RKO (02/12/26 22:15) — T9.10c (A) */
        }
    }
    cuerpo_vert(o, f, &d);
    /* main */
    if (o->cg) {
        pon(o, "void main(");
        for (k = 0; k < 17; k++) {
            if (!(d.atrib & (1u << k))) continue;
            atr_nombre(nom, sizeof nom, k);
            pon(o, "%s%s %s", coma++ ? ", " : "", ATR_TIPO[k], nom);
        }
        pon(o, ",\n          out vec4 o_pos : POSITION");
        for (k = 0; k < nvt; k++) pon(o, ", out vec4 o_t%u : TEXCOORD%u", k, k);
        for (k = 0; k < 2; k++)
            if (d.ras & (1u << k)) pon(o, ", out vec4 o_c%u : TEXCOORD%u", k, 6u + k);
        if (d.lee_z) pon(o, ", out vec2 o_zw : TEXCOORD8");
        pon(o, ")\n{\n");
    } else {
        pon(o, "void main()\n{\n");
    }
    pon(o, "  vec3 P; vec3 N; vec4 c0; vec4 c1; vec3 t0; vec3 t1; vec3 t2; vec3 t3; vec3 t4; vec3 t5; vec3 t6; vec3 t7;\n  gx_vtx(");
    coma = 0;
    for (k = 0; k < 17; k++) {
        if (!(d.atrib & (1u << k))) continue;
        atr_nombre(nom, sizeof nom, k);
        pon(o, "%s%s", coma++ ? ", " : "", nom);
    }
    pon(o, ", P, N, c0, c1, t0, t1, t2, t3, t4, t5, t6, t7);\n");
    if (op->banco) {
        pon(o, "  v_b_pos = vec4(P, 0.0);\n  v_b_nrm = vec4(N, 0.0);\n  v_b_clr0 = c0;\n  v_b_clr1 = c1;\n");
        for (n = 0; n < 8; n++) pon(o, "  v_b_tg%u = vec4(t%u, 0.0);\n", n, n);
        pon(o, "  gl_Position = vec4(0.0, 0.0, 0.0, 1.0);\n}\n");
        return 0;
    }
    {
        const char* pos = o->cg ? "o_pos" : "gl_Position";
        const char* pre = o->cg ? "o_" : "v_";
        pon(o, "  vec4 p1 = vec4(P, 1.0);\n");
        pon(o, "  %s = vec4(dot(u_proy[0], p1), dot(u_proy[1], p1), dot(u_proy[2], p1), dot(u_proy[3], p1));\n", pos);
        for (k = 0; k < nvt; k++) {
            unsigned q;
            pon(o, "  %st%u = vec4(", pre, k);
            for (q = 0; q < 4; q++) {
                const unsigned fl = 4u * k + q;
                if (fl < 3u * d.n_ftg) pon(o, "%st%u.%c", q ? ", " : "", d.ftg[fl / 3u], XYZW[fl % 3u]);
                else pon(o, "%s0.0", q ? ", " : "");
            }
            pon(o, ");\n");
        }
        for (k = 0; k < 2; k++)
            if (d.ras & (1u << k)) pon(o, "  %sc%u = c%u;\n", pre, k, k);
        if (d.lee_z) pon(o, "  %szw = vec2(%s.z, %s.w);\n", pre, pos, pos);
    }
    pon(o, "}\n");
    return 0;
}

/* ---------------------------------------------------------------- la API */
int gxsomb_texto(const GxTevForma* f, const GxSombOpc* op, unsigned que, char* out, size_t n) {
    Sal o;
    int rc;
    if (op == NULL || op->max_paleta == 0 || op->lenguaje > GXSOMB_CG || que > GXSOMB_FRAG) return GXSOMB_ERR_OPC;
    o.p = out, o.n = n, o.len = 0, o.cg = op->lenguaje == GXSOMB_CG;
    if (n) out[0] = 0;
    rc = que == GXSOMB_FRAG ? texto_frag(&o, f, op) : texto_vert(&o, f, op);
    if (rc) return rc;
    return (int)o.len;
}

int gxsomb_cuerpo(const char* texto, size_t* ini, size_t* len) {
    const char* a = strstr(texto, CUERPO_INI);
    const char* b = a ? strstr(a, CUERPO_FIN) : NULL;
    if (!a || !b) return -1;
    *ini = (size_t)(a - texto);
    *len = (size_t)(b - a) + strlen(CUERPO_FIN);
    return 0;
}

int gxsomb_texto_banco_vtx_frag(char* out, size_t n) {
    Sal o;
    o.p = out, o.n = n, o.len = 0, o.cg = 0;
    if (n) out[0] = 0;
    pon(&o, "#version 100\nprecision highp float;\n// gxsomb: fragmento que enlaza con el vértice de banco (transform feedback)\n");
    pon(&o, "void main()\n{\n  gl_FragColor = vec4(0.0, 0.0, 0.0, 0.0);\n}\n");
    return (int)o.len;
}
