/* RKO (27/11/26 23:07) — T9.9a (B): gxpaq_red, la red de triángulos de T9.9a (build/t99a/REGLAS.md, «Validación»): compara, primitivo a primitivo, la forma
 * canónica de gxpaq (gxpaq_canonico, de A) con la del ORÁCULO INDEPENDIENTE (gxpaq_oraculo.c, de B, escrito sin leer gxpaq.c), y comprueba que
 * cada lote es válido. No es un ctest (las .dff son datos del juego: sale 77 sin ellas, como gxtrad_flujo).
 *
 *   gxpaq_red [--modos m1,m2…] [--semilla S] [--lista FICH] FICHERO.dff…      gxpaq_red --sintetico N [--semilla S]
 *
 * Modos con .dff (un GxPaq y un GxEstado vivos por .dff; el registro inicial del .dff y la FIFO de estado inicial como un frame más; cada frame
 * del .dff entero, con sus actualizaciones de golpe, dff_repro_frame_entero):
 *   normal   dos pasadas seguidas con la caché viva: «fria» (empieza vacía) y «caliente» (la segunda: la caché ya trae las DL de la primera;
 *            el registro vuelve al inicial y la RAM se rehace desde el frame 0)
 *   sincache la pasada fría con la caché de DL vaciada antes de cada frame (gxpaq_cache_vaciar): separa los fallos de la conversión de los
 *            de la caché
 *   estres   la pasada con MUTACIONES entre frames, en la RAM del reproductor y en una copia de la FIFO (las ven igual gxpaq y el oráculo):
 *            M1 un byte de un elemento de array que leyó una DL del frame anterior; M2 un byte de un vértice de una DL (directo: al azar;
 *            índice: otro índice dentro de [mín, máx]); M3 el primitivo de un dibujo de una DL (TRIANGLES/STRIP/FAN entre sí, mismo VAT);
 *            M4 el VAT de un formato que usó una DL (frac de POS/TEX o formato del mismo tamaño); M5 el VCD (PNMTXIDX ↔ TEX0MTXIDX y
 *            vecinos: mismo tamaño y mismas posiciones); M6 la base de un array que usó una DL (+ un paso); M7 MATINDEX (CP 0x30/0x40).
 *            M4-M7 se aplican al frame entero (una escritura de CP al principio y las de la FIFO del frame reescritas igual); M1-M3 quedan
 *            en la RAM (hasta que una actualización del .dff las pise). La caché tiene que seguir al oráculo.
 *   paleta8  la pasada con cfg.max_paleta = 8 (los lotes se parten mucho más por la paleta llena)
 *   a169     la pasada con el 16:9 de gxestado (gxestado_ancho, k de 853×480): los lotes se parten también por la clase (ESCENA/HUD/TAL);
 *            si algún dibujo lleva las uv de la copia de pantalla corregidas (ninguna .dff, T9.8), se avisa por stderr (UV …)
 *   hashdec  la pasada con cfg.hash_dec = 1 (con acierto de la caché, es->dec.hash recorre la DL): el hash de gxdec también tiene que salir
 *            igual que con gxestado_frame
 * En todos los modos, además, el mismo frame va por un segundo GxEstado con gxestado_frame (sin gxpaq): el registro, las cuentas, el GXES
 * (estado_gx, T7.19) y el código tienen que salir iguales (gxpaq dice que su recorrido deja el estado igual), y el registro, igual al del
 * oráculo. La lista blanca de la red se compara al empezar, código a código, con gxpaq_lista_blanca.
 * --sintetico N: N frames de FIFO al azar (semilla fija) con DL en una RAM de prueba que se llaman varias veces por frame y entre frames
 *            con formatos que cambian sin cambiar el tamaño del vértice, DL con órdenes de estado dentro, todos los formatos válidos
 *            (componente 0-4, color 0-5, NBT y NBT3, índices de 8 y 16 bits, XY/XYZ, S/ST), todos los primitivos y mutaciones de la RAM
 *            entre frames: la parte de la red que no depende de los datos del juego.
 *
 * Por cada frame: (1) mismo código de gxdec; (2) mismos primitivos en el mismo orden: dibujo, clase, nv y vértices (triángulos: la misma
 * rotación cíclica; líneas y puntos: exactos); (3) LOTES VÁLIDOS: cada dibujo en un solo lote, lotes en orden, en un lote la misma clase
 * y la misma disposición canónica (npos, nnrm, hay_clr, ntex), el GxRegFile de cada dibujo igual al del primero del lote salvo la lista
 * blanca de gxpaq.h (W1-W8, revisada en build/t99a/AVISOS.md 27/11/26 22:55) y ningún suceso (BP 0x52, 0x60-0x66) entre dos dibujos del
 * mismo lote. Salida (stdout, TSV): una línea por (modo, dff, pasada) con las cuentas; la primera diferencia de cada (modo, dff), por stderr
 * con los dos primitivos en texto. Código: 0 todo igual; 1 alguna diferencia o lote mal; 77 sin .dff. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dff.h"
#include "gxdec.h"
#include "estado_gx.h"
#include "gxestado.h"
#include "gxpaq.h"
#include "gxpaq_oraculo.h"

/* ---- azar (semilla fija) ---- */
static uint64_t g_s = 0x9E3779B97F4A7C15ull;
static uint32_t az(void) {
    g_s = g_s * 6364136223846793005ull + 1442695040888963407ull;
    return (uint32_t)(g_s >> 33);
}
static uint32_t azn(uint32_t n) { return n ? az() % n : 0; }

static GxPaq g_p;

/* ---- lo que da A, a la forma del oráculo ---- */
typedef struct APrim {
    uint32_t dibujo, lote;
    uint8_t clase, nv;
    GxCanVtx v[3];
} APrim;
static APrim* g_a;
static uint32_t g_na, g_capa;

static void a_vtx(const GxPaqCanVtx* s, GxCanVtx* d) {
    unsigned i, j;
    memset(d, 0, sizeof *d);
    for (i = 0; i < 3; i++) d->pos[i] = s->pos[i];
    for (i = 0; i < 9; i++) d->nrm[i] = s->nrm[i];
    for (i = 0; i < 8; i++)
        for (j = 0; j < 2; j++) d->tex[i][j] = s->tex[i][j];
    d->m_pos = s->m_pos, d->m_nrm = s->m_nrm;
    for (i = 0; i < 8; i++) d->m_tex[i] = s->m_tex[i], d->ntex[i] = s->ntex[i];
    for (i = 0; i < 2; i++)
        for (j = 0; j < 4; j++) d->clr[i][j] = s->clr[i][j];
    d->npos = s->npos, d->nnrm = s->nnrm, d->hay_clr = s->hay_clr;
}
static int recoger(void* ud, const GxPaqCanPrim* p) {
    unsigned k;
    (void)ud;
    if (g_na == g_capa) {
        uint32_t nc = g_capa ? 2u * g_capa : 65536u;
        APrim* q = (APrim*)realloc(g_a, (size_t)nc * sizeof *q);
        if (q == NULL) return 1;
        g_a = q, g_capa = nc;
    }
    g_a[g_na].dibujo = p->dibujo, g_a[g_na].lote = p->lote, g_a[g_na].clase = p->clase, g_a[g_na].nv = p->nv;
    for (k = 0; k < 3; k++) {
        if (k < p->nv) a_vtx(&p->v[k], &g_a[g_na].v[k]);
        else memset(&g_a[g_na].v[k], 0, sizeof(GxCanVtx));
    }
    g_na++;
    return 0;
}

/* ---- cuentas de una pasada ---- */
typedef struct Cuentas {
    uint64_t frames, rc_distinto, rc_mal, prims, vertices, difs, frames_dif;
    uint64_t dib_lote, lote_mal[7]; /* 0 dibujo en dos lotes, 1 lotes desordenados, 2 clase, 3 disposición, 4 registro, 5 suceso, 6 estado del lote */
    uint64_t lotes;
    uint64_t mut[8], mut_dl_llamada; /* M1-M7 aplicadas; las de DL (M1-M3) cuya DL se volvió a llamar en el frame siguiente */
    uint64_t uv;
    int dif_impresa, lote_impreso;
} Cuentas;
static Cuentas C;
static const char* g_modo = "";
static const char* g_dff = "";
static const char* g_pasada = "";

static int vtx_igual(const GxCanVtx* a, const GxCanVtx* b) { return memcmp(a, b, sizeof *a) == 0; }

static void imprimir_prim(const char* quien, uint32_t dib, unsigned clase, unsigned nv, const GxCanVtx* const v[3], long lote) {
    char t[2048];
    unsigned k;
    fprintf(stderr, "  %s: dibujo %u clase %u nv %u lote %ld\n", quien, dib, clase, nv, lote);
    for (k = 0; k < nv; k++) {
        gxor_vtx_texto(v[k], t, sizeof t);
        fprintf(stderr, "    v%u %s\n", k, t);
    }
}

/* compara el frame; devuelve las diferencias */
static uint64_t comparar(const GxOraculo* o, long f) {
    uint32_t i, n = o->n_prim < g_na ? o->n_prim : g_na;
    uint64_t d = 0;
    for (i = 0; i < n; i++) {
        const GxOrPrim* p = &o->prim[i];
        const APrim* a = &g_a[i];
        int igual = p->dibujo == a->dibujo && p->clase == a->clase && p->nv == a->nv;
        if (igual) {
            if (p->clase == GXOR_TRI) {
                unsigned r, ok = 0;
                for (r = 0; r < 3 && !ok; r++)
                    ok = vtx_igual(&o->vtx[p->v[0]], &a->v[r]) && vtx_igual(&o->vtx[p->v[1]], &a->v[(r + 1) % 3]) &&
                         vtx_igual(&o->vtx[p->v[2]], &a->v[(r + 2) % 3]);
                igual = (int)ok;
            } else {
                unsigned k;
                for (k = 0; k < p->nv; k++) igual = igual && vtx_igual(&o->vtx[p->v[k]], &a->v[k]);
            }
        }
        C.prims++, C.vertices += p->nv;
        if (!igual) {
            d++;
            if (!C.dif_impresa) {
                const GxCanVtx* vo[3] = {&o->vtx[p->v[0]], &o->vtx[p->v[1]], &o->vtx[p->v[2]]};
                const GxCanVtx* va[3] = {&a->v[0], &a->v[1], &a->v[2]};
                C.dif_impresa = 1;
                fprintf(stderr, "DIF %s %s %s frame %ld primitivo %u:\n", g_modo, g_dff, g_pasada, f, i);
                imprimir_prim("oráculo", p->dibujo, p->clase, p->nv, vo, -1);
                imprimir_prim("gxpaq  ", a->dibujo, a->clase, a->nv, va, (long)a->lote);
            }
        }
    }
    if (o->n_prim != g_na) {
        d += o->n_prim > g_na ? o->n_prim - g_na : g_na - o->n_prim;
        if (!C.dif_impresa) {
            C.dif_impresa = 1;
            fprintf(stderr, "DIF %s %s %s frame %ld: %u primitivos en el oráculo, %u en gxpaq\n", g_modo, g_dff, g_pasada, f, o->n_prim, g_na);
        }
    }
    if (d) C.frames_dif++;
    C.difs += d;
    return d;
}

/* ---- validez de los lotes ---- */
/* la lista blanca de A (gxpaq.h; AVISOS 27/11/26 22:54): lo que puede diferir entre dos dibujos de un lote */
static int bp_blanco(unsigned r) { return r == 0xFE || r == 0x45 || r == 0x47 || r == 0x48; }                       /* W7, W8 */
static int cp_blanco(unsigned r) { /* W3, W5 (los VAT de verdad: 0x70-0x77, 0x80-0x87, 0x90-0x97; no sus alias), W6 */
    return r == 0x30 || r == 0x40 || r == 0x50 || r == 0x60 || (r >= 0x70 && r <= 0x97 && (r & 0xFu) < 8u) || (r >= 0xA0 && r <= 0xBF);
}
static int xfm_blanco(unsigned a) { return a <= 0x10B || (a >= 0x400 && a <= 0x467); }                               /* W1, W2 */
static int xfr_blanco(unsigned a) { return a == 0x18 || a == 0x19; }                                                 /* W4 */
/* SUCESOS (cortan el lote aunque el registro quede igual), acordados con A (AVISOS 22:50, 22:54 y 23:14, S1/S2): BP 0x52 (copia del EFB: lee lo
 * dibujado antes), 0x60-0x63 (precarga de TMEM), 0x66 (invalidar la caché de texturas) y 0x65 (carga de TLUT) SALVO si recarga exactamente lo
 * mismo en la misma ranura que la última carga de esa ranura en este frame (BP 0x64 y 0x65 iguales, la carga cabe en su región: 16 unidades de
 * 32 bytes en GX_TLUT0-15 y 64 en BIGTLUT0-3; la RAM no cambia dentro del frame, así que la TMEM queda igual byte a byte). Una carga que no es de
 * una región por defecto o se sale de ella, o una precarga, olvida todas las ranuras. BP 0x64 solo es la dirección: se compara como estado. */
static int suceso_bp(unsigned reg, uint32_t v, const GxRegFile* r);

/* primer registro distinto fuera de la lista blanca (texto en out) o 0 */
static int reg_distinto(const GxRegFile* a, const GxRegFile* b, char* out, size_t n) {
    unsigned i;
    for (i = 0; i < 256; i++)
        if (!bp_blanco(i) && a->bp[i] != b->bp[i]) return snprintf(out, n, "BP %02x %06x→%06x", i, (unsigned)a->bp[i], (unsigned)b->bp[i]), 1;
    for (i = 0; i < 256; i++)
        if (!cp_blanco(i) && a->cp[i] != b->cp[i]) return snprintf(out, n, "CP %02x %08x→%08x", i, (unsigned)a->cp[i], (unsigned)b->cp[i]), 1;
    for (i = 0; i < GXDEC_XF_MEM; i++)
        if (!xfm_blanco(i) && a->xf_mem[i] != b->xf_mem[i])
            return snprintf(out, n, "XF %03x %08x→%08x", i, (unsigned)a->xf_mem[i], (unsigned)b->xf_mem[i]), 1;
    for (i = 0; i < GXDEC_XF_REG; i++)
        if (!xfr_blanco(i) && a->xf_reg[i] != b->xf_reg[i])
            return snprintf(out, n, "XF %04x %08x→%08x", 0x1000 + i, (unsigned)a->xf_reg[i], (unsigned)b->xf_reg[i]), 1;
    return 0;
}

typedef struct DlDib { /* un dibujo de una DL visto en el frame (para las mutaciones del estrés) */
    uint32_t dl_dir, dl_tam, op_fis, vtx_fis, vsz, nvtx;
    uint8_t prim, vat;
    GxVtxAttr at[GXDEC_NATTR];
    uint16_t mn[GXDEC_NATTR], mx[GXDEC_NATTR];
    uint32_t base[GXDEC_NATTR], paso[GXDEC_NATTR];
} DlDib;

static struct { uint32_t bp64, bp65; uint8_t ok; } g_tl[20];
static int suceso_bp(unsigned reg, uint32_t v, const GxRegFile* r) {
    if (reg == 0x52 || reg == 0x66) return 1;
    if (reg >= 0x60 && reg <= 0x63) {
        memset(g_tl, 0, sizeof g_tl);
        return 1;
    }
    if (reg == 0x65) {
        const int s = gxestado_ranura_tlut(v & 0x3FFu);
        const uint32_t n = (v >> 10) & 0x7FFu;
        if (s < 0 || n > (s < 16 ? 16u : 64u)) {
            memset(g_tl, 0, sizeof g_tl);
            return 1;
        }
        if (g_tl[s].ok && g_tl[s].bp64 == r->bp[0x64] && g_tl[s].bp65 == v) return 0;
        g_tl[s].ok = 1, g_tl[s].bp64 = r->bp[0x64], g_tl[s].bp65 = v;
        return 1;
    }
    return 0;
}

typedef struct Val {
    const GxOraculo* o;
    int32_t* lote_de;  /* por dibujo: el lote (−1 si no tiene primitivos) */
    uint32_t* pdib;    /* por dibujo: su primer primitivo en el oráculo */
    uint32_t dib;
    long lote_act;
    int suceso;
    GxRegFile r0;      /* registro del primer dibujo del lote */
    uint32_t kb0[2][8]; /* RKO (28/11/26 21:56) — T9.10a (R): el banco de 0xE0-0xE7 (g_kb) en el primer dibujo del lote */
    unsigned clase0, disp0[11];
    long f;
    const uint8_t* ram;
    /* para el estrés: las DL y sus dibujos */
    DlDib* dd;
    uint32_t ndd, capdd;
    uint32_t dl_dir, dl_tam;
    uint32_t* dls;     /* DL llamadas en el frame */
    uint32_t ndls, capdls;
} Val;
static Val V;
/* RKO (28/11/26 21:56) — T9.10a (R): banco PROPIO de BP 0xE0-0xE7: [bit 23][reg − 0xE0] = los 24 bits de la última escritura de cada mitad (los
 * registros TEV y las konst comparten dirección: GxRegFile.bp[] solo guarda la última; gxtev.h «LOS REGISTROS», GXTev.c GXSetTevKColor).
 * Vive entre frames y pasadas como el de gxpaq; al empezar cada frame, la última escritura del registro inicial va a su mitad. */
static uint32_t g_kb[2][8];
static void kb_bp(unsigned reg, uint32_t v) {
    if (reg >= 0xE0u && reg <= 0xE7u) g_kb[(v >> 23) & 1u][reg - 0xE0u] = v & 0xFFFFFFu;
}

static void disposicion(const GxCanVtx* v, unsigned d[11]) {
    unsigned k;
    d[0] = v->npos, d[1] = v->nnrm, d[2] = v->hay_clr;
    for (k = 0; k < 8; k++) d[3 + k] = v->ntex[k];
}
static void lote_mal(unsigned k, const char* que) {
    C.lote_mal[k]++;
    if (!C.lote_impreso) {
        C.lote_impreso = 1;
        fprintf(stderr, "LOTE %s %s %s frame %ld dibujo %u lote %ld: %s\n", g_modo, g_dff, g_pasada, V.f, V.dib, V.lote_act, que);
    }
}

static int val_visitar(void* ud, const GxRegFile* r, const GxCmd* c) {
    (void)ud;
    if (c->tipo == GXDEC_CALL_DL) {
        V.dl_dir = c->dl_dir, V.dl_tam = c->dl_tam;
        if (V.ndls == V.capdls) {
            V.capdls = V.capdls ? 2 * V.capdls : 256;
            V.dls = (uint32_t*)realloc(V.dls, V.capdls * sizeof *V.dls);
        }
        V.dls[V.ndls++] = c->dl_dir;
    }
    if (c->tipo == GXDEC_BP && suceso_bp(c->reg, c->valor, r)) V.suceso = 1;
    if (c->tipo == GXDEC_BP) kb_bp(c->reg, c->valor); /* RKO (28/11/26 21:56) — T9.10a (R) */
    if (c->tipo != GXDEC_DIBUJO) return 0;
    {
        const uint32_t d = V.dib++;
        const long l = V.lote_de[d];
        if (c->prof == 1 && V.dd != NULL && c->nvtx > 0) { /* el estrés: los dibujos de las DL */
            DlDib* x;
            unsigned i;
            if (V.ndd == V.capdd) {
                V.capdd = V.capdd ? 2 * V.capdd : 1024;
                V.dd = (DlDib*)realloc(V.dd, V.capdd * sizeof *V.dd);
            }
            x = &V.dd[V.ndd++];
            x->dl_dir = V.dl_dir, x->dl_tam = V.dl_tam, x->op_fis = (uint32_t)(c->bytes - V.ram), x->vtx_fis = (uint32_t)(c->vtx - V.ram);
            x->vsz = c->vsz, x->nvtx = c->nvtx, x->prim = c->prim, x->vat = c->vat;
            gxdec_vtx(r, c->vat, x->at);
            for (i = 0; i < GXDEC_NATTR; i++) {
                x->mn[i] = c->idx_min[i], x->mx[i] = c->idx_max[i];
                x->base[i] = i >= GXDEC_ATTR_POS ? r->cp[0xA0 + x->at[i].array] & 0x3FFFFFFFu : 0;
                x->paso[i] = i >= GXDEC_ATTR_POS ? r->cp[0xB0 + x->at[i].array] & 0xFFu : 0;
            }
        }
        if (l < 0) return 0;
        C.dib_lote++;
        {
            unsigned disp[11];
            const GxOrPrim* p = &V.o->prim[V.pdib[d]];
            disposicion(&V.o->vtx[p->v[0]], disp);
            if (l != V.lote_act) {
                if (l < V.lote_act) lote_mal(1, "lote anterior al del dibujo previo");
                V.lote_act = l, V.suceso = 0, V.r0 = *r, V.clase0 = p->clase;
                memcpy(V.kb0, g_kb, sizeof g_kb); /* RKO (28/11/26 21:56) — T9.10a (R) */
                memcpy(V.disp0, disp, sizeof disp);
                /* el estado que el backend leerá del lote (GxPaqEstado) es el del registro en su primer dibujo */
                if ((uint32_t)l < g_p.n_lotes) {
                    const GxPaqEstado* e = g_p.lotes[l].est;
                    uint32_t luz = ((r->xf_reg[0x0E] | r->xf_reg[0x0F] | r->xf_reg[0x10] | r->xf_reg[0x11]) >> 1) & 1u, tgn = r->xf_reg[0x3F] & 0xFu, tgi;
                    /* RKO (28/11/26 21:11) — T9.10a (A): las luces también van al lote con un texgen EMBOSS (gxpaq.c, lote_nuevo; gxtev.h §V3) */
                    for (tgi = 0; tgi < tgn && tgi < 8u; tgi++)
                        if (((r->xf_reg[0x40 + tgi] >> 4) & 7u) == 1u) luz = 1;
                    if (memcmp(e->bp, r->bp, sizeof e->bp) != 0 || memcmp(e->xf_reg, r->xf_reg, sizeof e->xf_reg) != 0 ||
                        e->hay_luces != luz || (luz && memcmp(e->luces, &r->xf_mem[0x600], sizeof e->luces) != 0) ||
                        e->hay_post != (r->xf_reg[0x12] & 1u) || ((r->xf_reg[0x12] & 1u) && memcmp(e->post, &r->xf_mem[0x500], sizeof e->post) != 0) ||
                        g_p.lotes[l].clase != p->clase)
                        lote_mal(6, "el estado del lote (GxPaqEstado) no es el del registro en su primer dibujo");
                    else { /* RKO (28/11/26 21:57) — T9.10a (R): y su banco de 0xE0-0xE7, el propio de la red (g_kb) */
                        unsigned i, mal = 0;
                        for (i = 0; i < 4u; i++)
                            mal |= (e->banco.ra[i] != g_kb[0][2u * i]) | (e->banco.bg[i] != g_kb[0][2u * i + 1u]) |
                                   (e->banco.kra[i] != g_kb[1][2u * i]) | (e->banco.kbg[i] != g_kb[1][2u * i + 1u]);
                        if (mal) lote_mal(6, "el banco del lote (GxPaqEstado.banco) no es el de 0xE0-0xE7 en su primer dibujo");
                    }
                } else {
                    lote_mal(6, "lote fuera de p->lotes");
                }
                return 0;
            }
            if (V.suceso) lote_mal(5, "suceso (BP 0x52/0x60-0x66) dentro del lote");
            if (p->clase != V.clase0) lote_mal(2, "otra clase de primitivo en el lote");
            if (memcmp(disp, V.disp0, sizeof disp) != 0) lote_mal(3, "otra disposición canónica en el lote");
            {
                char t[128];
                if (reg_distinto(&V.r0, r, t, sizeof t)) lote_mal(4, t);
                /* RKO (28/11/26 21:56) — T9.10a (R): los registros TEV y las konst tampoco pueden cambiar dentro de un lote aunque bp[] quede igual */
                else if (memcmp(V.kb0, g_kb, sizeof g_kb) != 0) lote_mal(4, "banco de BP 0xE0-0xE7 (registros TEV / konst) distinto con bp[] igual");
            }
        }
    }
    return 0;
}

/* lotes del frame: de los primitivos de A (dibujo → lote) */
static void validar(const GxOraculo* o, const GxRegFile* r0, const uint8_t* fifo, uint32_t len, const GxMemView* mem, long f, int con_dl) {
    static GxDec dec;
    uint32_t i;
    V.o = o, V.f = f, V.dib = 0, V.lote_act = -1, V.suceso = 0, V.ram = mem->base, V.ndd = 0, V.ndls = 0;
    memset(g_tl, 0, sizeof g_tl); /* las cargas de TLUT se recuerdan dentro del frame */
    V.lote_de = (int32_t*)realloc(V.lote_de, (o->n_dibujos + 1u) * sizeof *V.lote_de);
    V.pdib = (uint32_t*)realloc(V.pdib, (o->n_dibujos + 1u) * sizeof *V.pdib);
    for (i = 0; i < o->n_dibujos; i++) V.lote_de[i] = -1;
    for (i = 0; i < o->n_prim; i++)
        if (i == 0 || o->prim[i].dibujo != o->prim[i - 1].dibujo) V.pdib[o->prim[i].dibujo] = i;
    for (i = 0; i < g_na; i++) {
        const uint32_t d = g_a[i].dibujo;
        if (d >= o->n_dibujos) continue; /* ya contado como diferencia */
        if (V.lote_de[d] >= 0 && (uint32_t)V.lote_de[d] != g_a[i].lote) C.lote_mal[0]++;
        V.lote_de[d] = (int32_t)g_a[i].lote;
        if (i == 0 || g_a[i].lote != g_a[i - 1].lote) C.lotes++;
    }
    if (con_dl && V.dd == NULL) V.capdd = 1024, V.dd = (DlDib*)malloc(V.capdd * sizeof *V.dd);
    if (!con_dl && V.dd != NULL) free(V.dd), V.dd = NULL, V.capdd = 0;
    gxdec_iniciar(&dec, mem);
    dec.r = *r0;
    for (i = 0; i < 8u; i++) kb_bp(0xE0u + i, r0->bp[0xE0 + i]); /* RKO (28/11/26 21:56) — T9.10a (R) */
    gxdec_run(&dec, fifo, len, val_visitar, NULL);
}

/* ---- un frame por los dos ---- */
static GxOraculo g_o;
static GxEstado g_es, g_es2; /* g_es2: el mismo frame con gxestado_frame (sin gxpaq): el estado tiene que salir igual */
static int g_hash_dec;
static uint64_t g_est_dif;

static void estado_comparar(long f) {
    static EstadoGx a, b;
    static uint8_t ba[ESTADO_GX_TAM], bb[ESTADO_GX_TAM];
    uint32_t na, nb;
    int dif = 0;
    memset(&a, 0, sizeof a), memset(&b, 0, sizeof b);
    estado_gx_tomar(&g_es, &a), estado_gx_tomar(&g_es2, &b);
    na = estado_gx_guardar(&a, ba, sizeof ba), nb = estado_gx_guardar(&b, bb, sizeof bb);
    if (na != nb || memcmp(ba, bb, na) != 0) dif = 1;
    if (memcmp(&g_es.dec.r, &g_es2.dec.r, sizeof g_es.dec.r) != 0 || g_es.dec.n_dibujos != g_es2.dec.n_dibujos ||
        g_es.dec.n_vertices != g_es2.dec.n_vertices || g_es.fin_frame != g_es2.fin_frame || g_es.rc != g_es2.rc ||
        memcmp(&g_es.st, &g_es2.st, sizeof g_es.st) != 0 || g_es.tex_vista != g_es2.tex_vista || g_es.tex_sucia != g_es2.tex_sucia)
        dif |= 2;
    if (g_hash_dec && g_es.dec.hash != g_es2.dec.hash) dif |= 4;
    if (memcmp(&g_es.dec.r, &g_o.dec.r, sizeof g_es.dec.r) != 0) dif |= 8;
    if (dif) {
        g_est_dif++;
        if (g_est_dif <= 3) fprintf(stderr, "ESTADO %s %s %s frame %ld: distinto (%d: 1 GXES, 2 registro/cuentas, 4 hash, 8 registro del oráculo)\n", g_modo, g_dff, g_pasada, f, dif);
    }
}

static void un_frame(const uint8_t* fifo, uint32_t len, const GxMemView* mem, long f, int con_dl) {
    static GxRegFile r0;
    int rc_a, rc_o;
    r0 = g_o.dec.r;
    rc_o = gxor_frame(&g_o, fifo, len, mem);
    rc_a = gxpaq_frame(&g_p, &g_es, fifo, len, mem);
    gxestado_frame(&g_es2, fifo, len, mem, NULL, NULL);
    estado_comparar(f);
    g_na = 0;
    gxpaq_canonico(&g_p, recoger, NULL);
    C.frames++;
    C.uv += g_p.st.uv_ancho; /* dibujos con las uv del 16:9 corregidas: el oráculo no las corrige (ninguna .dff las pisa: T9.8) */
    if (rc_a != rc_o) {
        C.rc_distinto++;
        if (!C.dif_impresa) C.dif_impresa = 1, fprintf(stderr, "DIF %s %s %s frame %ld: rc oráculo %d, gxpaq %d\n", g_modo, g_dff, g_pasada, f, rc_o, rc_a);
    }
    if (rc_o != GXDEC_OK) {
        C.rc_mal++;
        if (getenv("RED_RC") != NULL) fprintf(stderr, "rc %d frame %ld pos %x prof %u\n", rc_o, f, (unsigned)g_o.dec.err_pos, (unsigned)g_o.dec.err_prof);
    }
    comparar(&g_o, f);
    validar(&g_o, &r0, fifo, len, mem, f, con_dl);
}

static uint64_t g_ac0, g_fa0, g_in0, g_ed0;
static void cuentas_empezar(const char* pasada) {
    memset(&C, 0, sizeof C);
    g_pasada = pasada;
    g_ac0 = g_p.acum_aciertos, g_fa0 = g_p.acum_fallos, g_in0 = g_p.acum_invalidadas, g_ed0 = g_est_dif;
}
static int cuentas_escribir(void) {
    unsigned k;
    uint64_t mal = 0;
    for (k = 0; k < 7; k++) mal += C.lote_mal[k];
    printf("%s\t%s\t%s\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu\t%llu,%llu,%llu,%llu,%llu,%llu,%llu", g_modo, g_dff, g_pasada,
           (unsigned long long)C.frames, (unsigned long long)C.rc_mal, (unsigned long long)C.rc_distinto, (unsigned long long)C.prims,
           (unsigned long long)C.vertices, (unsigned long long)C.difs, (unsigned long long)C.frames_dif, (unsigned long long)C.dib_lote,
           (unsigned long long)C.lotes, (unsigned long long)C.lote_mal[0], (unsigned long long)C.lote_mal[1], (unsigned long long)C.lote_mal[2],
           (unsigned long long)C.lote_mal[3], (unsigned long long)C.lote_mal[4], (unsigned long long)C.lote_mal[5],
           (unsigned long long)C.lote_mal[6]);
    printf("\t%llu,%llu,%llu,%llu,%llu,%llu,%llu/%llu", (unsigned long long)C.mut[1], (unsigned long long)C.mut[2], (unsigned long long)C.mut[3],
           (unsigned long long)C.mut[4], (unsigned long long)C.mut[5], (unsigned long long)C.mut[6], (unsigned long long)C.mut[7],
           (unsigned long long)C.mut_dl_llamada);
    if (C.uv) fprintf(stderr, "UV %s %s %s: %llu dibujos con las uv del 16:9 corregidas (el oráculo no las corrige)\n", g_modo, g_dff, g_pasada, (unsigned long long)C.uv);
    printf("\t%llu,%llu,%llu\t%llu\n", (unsigned long long)(g_p.acum_aciertos - g_ac0), (unsigned long long)(g_p.acum_fallos - g_fa0),
           (unsigned long long)(g_p.acum_invalidadas - g_in0), (unsigned long long)(g_est_dif - g_ed0));
    fflush(stdout);
    return C.difs || C.rc_distinto || mal || g_est_dif != g_ed0;
}

/* ---- el estrés: mutaciones entre frames ---- */
static uint8_t g_fifo_mut[1u << 24];

/* reescribe en la FIFO (prof 0) las escrituras de CP del registro reg con fn y pone una al principio con fn(valor actual) */
typedef uint32_t (*MutFn)(uint32_t v, uint32_t arg);
static struct { unsigned reg; MutFn fn; uint32_t arg; } g_mcp[4];
static unsigned g_nmcp;
static int mut_cp_visitar(void* ud, const GxRegFile* r, const GxCmd* c) {
    unsigned k;
    (void)ud, (void)r;
    if (c->tipo == GXDEC_CP && c->prof == 0)
        for (k = 0; k < g_nmcp; k++)
            if (c->reg == g_mcp[k].reg) {
                uint8_t* p = (uint8_t*)(uintptr_t)(c->bytes + 2); /* es g_fifo_mut (la copia) */
                const uint32_t v = g_mcp[k].fn(c->valor, g_mcp[k].arg);
                p[0] = (uint8_t)(v >> 24), p[1] = (uint8_t)(v >> 16), p[2] = (uint8_t)(v >> 8), p[3] = (uint8_t)v;
            }
    return 0;
}
static uint32_t fn_xor(uint32_t v, uint32_t a) { return v ^ a; }
static uint32_t fn_suma(uint32_t v, uint32_t a) { return v + a; }
static uint32_t fn_vcd(uint32_t v, uint32_t k) { /* intercambia los bits k y k+1 de VCD_LO (MTXIDX vecinos) si solo hay uno */
    const uint32_t a = (v >> k) & 1u, b = (v >> (k + 1)) & 1u;
    return a != b ? v ^ (3u << k) : v;
}
/* formatos del mismo tamaño: componente u8↔s8, u16↔s16; color 565↔RGBA4, RGB8↔RGBA6, RGBX8↔RGBA8 */
static uint32_t fn_fmt(uint32_t v, uint32_t campo) { /* campo = bit del formato (3 bits) | 0x100 si es color */
    const unsigned b = campo & 0xFFu, f = (v >> b) & 7u;
    unsigned g = f;
    if (campo & 0x100u) g = f == 0 ? 3 : f == 3 ? 0 : f == 1 ? 4 : f == 4 ? 1 : f == 2 ? 5 : f == 5 ? 2 : f;
    else g = f < 4 ? f ^ 1u : f;
    return (v & ~(7u << b)) | ((uint32_t)g << b);
}

static uint32_t g_dl_mut[3], g_ndl_mut;
/* tras el frame mutado: ¿se volvieron a llamar las DL tocadas por M1-M3? (si no, la mutación no probó la caché) */
static void mut_contar_llamadas(void) {
    uint32_t k, j;
    for (k = 0; k < g_ndl_mut; k++)
        for (j = 0; j < V.ndls; j++)
            if (V.dls[j] == g_dl_mut[k]) {
                C.mut_dl_llamada++;
                break;
            }
}

static uint32_t mutar(const uint8_t* fifo, uint32_t len, uint8_t* ram, const GxMemView* mem, uint32_t ram_tam) {
    uint32_t n = 0, k;
    g_nmcp = 0, g_ndl_mut = 0;
    if (V.ndd > 0) {
        /* M1-M3 en la RAM */
        for (k = 0; k < 3; k++) {
            const DlDib* x = &V.dd[azn(V.ndd)];
            const unsigned tipo = 1 + azn(3);
            int hecho = 0;
            if (tipo == 1) {
                unsigned a, intentos;
                for (intentos = 0; intentos < 8; intentos++) {
                    a = GXDEC_ATTR_POS + azn(12);
                    if (x->at[a].tipo >= 2 && x->mn[a] <= x->mx[a]) {
                        const uint32_t idx = x->mn[a] + azn((uint32_t)x->mx[a] - x->mn[a] + 1u), el = x->paso[a] ? x->paso[a] : 1u;
                        const uint32_t fis = x->base[a] + idx * x->paso[a] + azn(el);
                        if (fis < ram_tam) ram[fis] ^= (uint8_t)(1 + azn(255)), C.mut[1]++, hecho = 1;
                        break;
                    }
                }
            } else if (tipo == 2) {
                unsigned a, intentos;
                const uint32_t v = azn(x->nvtx);
                for (intentos = 0; intentos < 8; intentos++) {
                    a = azn(GXDEC_NATTR);
                    if (x->at[a].tipo == 0) continue;
                    {
                        uint8_t* p = ram + x->vtx_fis + v * x->vsz + x->at[a].desp;
                        if (x->at[a].tipo == 1) p[azn(x->at[a].tam)] ^= (uint8_t)(1 + azn(255));
                        else if (x->mn[a] <= x->mx[a]) {
                            const uint32_t idx = x->mn[a] + azn((uint32_t)x->mx[a] - x->mn[a] + 1u), parte = x->at[a].tipo == 2 ? x->at[a].tam : x->at[a].tam / 2u;
                            const uint32_t j = azn(parte);
                            if (x->at[a].tipo == 2) p[j] = (uint8_t)idx;
                            else p[2 * j] = (uint8_t)(idx >> 8), p[2 * j + 1] = (uint8_t)idx;
                        }
                        C.mut[2]++, hecho = 1;
                        break;
                    }
                }
            } else if (x->prim == 0x90 || x->prim == 0x98 || x->prim == 0xA0) {
                static const uint8_t pr[3] = {0x90, 0x98, 0xA0};
                uint8_t np = pr[azn(3)];
                if (np == x->prim) np = pr[(azn(2) + 1 + (x->prim - 0x90) / 8) % 3];
                ram[x->op_fis] = (uint8_t)(np | x->vat), C.mut[3]++, hecho = 1;
            }
            if (!hecho) continue;
            g_dl_mut[g_ndl_mut++] = x->dl_dir;
            n++;
        }
        /* M4-M7 en la FIFO */
        {
            const DlDib* x = &V.dd[azn(V.ndd)];
            const unsigned que = 4 + azn(4);
            if (que == 4) { /* VAT: frac de POS o de TEX0, o un formato del mismo tamaño */
                const unsigned w = azn(4);
                if (w == 0) g_mcp[g_nmcp].reg = 0x70 + x->vat, g_mcp[g_nmcp].fn = fn_xor, g_mcp[g_nmcp].arg = (1 + azn(31)) << 4;
                else if (w == 1) g_mcp[g_nmcp].reg = 0x70 + x->vat, g_mcp[g_nmcp].fn = fn_xor, g_mcp[g_nmcp].arg = (1 + azn(31)) << 25;
                else if (w == 2) g_mcp[g_nmcp].reg = 0x70 + x->vat, g_mcp[g_nmcp].fn = fn_fmt, g_mcp[g_nmcp].arg = 0x100u | (azn(2) ? 14u : 18u);
                else g_mcp[g_nmcp].reg = 0x70 + x->vat, g_mcp[g_nmcp].fn = fn_fmt, g_mcp[g_nmcp].arg = azn(2) ? 1u : 22u;
                g_nmcp++;
            } else if (que == 5) {
                g_mcp[g_nmcp].reg = 0x50, g_mcp[g_nmcp].fn = fn_vcd, g_mcp[g_nmcp].arg = azn(8), g_nmcp++;
            } else if (que == 6) {
                unsigned a, intentos;
                for (intentos = 0; intentos < 8; intentos++) {
                    a = GXDEC_ATTR_POS + azn(12);
                    if (x->at[a].tipo >= 2) {
                        g_mcp[g_nmcp].reg = 0xA0 + x->at[a].array, g_mcp[g_nmcp].fn = fn_suma, g_mcp[g_nmcp].arg = x->paso[a], g_nmcp++;
                        break;
                    }
                }
            } else {
                g_mcp[g_nmcp].reg = azn(2) ? 0x30 : 0x40, g_mcp[g_nmcp].fn = fn_xor, g_mcp[g_nmcp].arg = (uint32_t)(3 * (1 + azn(9))) << (6 * azn(4));
                g_nmcp++;
            }
        }
    }
    /* la FIFO: escrituras de CP al principio (con el valor de ahora) y las del frame reescritas */
    {
        uint32_t m = 0;
        for (k = 0; k < g_nmcp; k++) {
            const uint32_t v = g_mcp[k].fn(g_o.dec.r.cp[g_mcp[k].reg], g_mcp[k].arg);
            g_fifo_mut[m++] = 0x08, g_fifo_mut[m++] = (uint8_t)g_mcp[k].reg;
            g_fifo_mut[m++] = (uint8_t)(v >> 24), g_fifo_mut[m++] = (uint8_t)(v >> 16), g_fifo_mut[m++] = (uint8_t)(v >> 8), g_fifo_mut[m++] = (uint8_t)v;
            C.mut[g_mcp[k].reg == 0x50 ? 5 : g_mcp[k].reg >= 0xA0 ? 6 : (g_mcp[k].reg == 0x30 || g_mcp[k].reg == 0x40) ? 7 : 4]++;
        }
        if (len > sizeof g_fifo_mut - m) len = (uint32_t)(sizeof g_fifo_mut - m);
        memcpy(g_fifo_mut + m, fifo, len);
        if (g_nmcp) {
            static GxDec dec;
            gxdec_iniciar(&dec, mem);
            dec.r = g_o.dec.r;
            gxdec_run(&dec, g_fifo_mut + m, len, mut_cp_visitar, NULL);
        }
        (void)n;
        return m + len;
    }
}

/* ---- un .dff en un modo ---- */
static int pasar_dff(const char* modo, const char* ruta, const Dff* d) {
    static GxRegFile ref;
    DffRepro rp;
    uint32_t n_est, f;
    uint8_t* est;
    int mal = 0, pasada, npasadas;
    const int estres = strcmp(modo, "estres") == 0, sincache = strcmp(modo, "sincache") == 0;
    GxPaqConfig cfg;
    memset(&cfg, 0, sizeof cfg); /* RKO (04/12/26 09:35) — T9.13a (A): los ganchos (cb_lote, dec_run, reloj…) quedaban sin poner */
    cfg.max_paleta = strcmp(modo, "paleta8") == 0 ? 8u : GXPAQ_PALETA_DEF, cfg.cache_kb = GXPAQ_CACHE_KB_DEF;
    cfg.cache_dl = (uint8_t)!sincache, cfg.hash_dec = (uint8_t)(strcmp(modo, "hashdec") == 0);
    g_hash_dec = cfg.hash_dec;
    g_modo = modo, g_dff = ruta;
    npasadas = strcmp(modo, "normal") == 0 ? 2 : 1;
    if (dff_repro_iniciar(&rp, d, 1) != DFF_OK) return 1;
    n_est = dff_estado_fifo(d, DFF_ESTADO_TLUT, NULL, 0);
    est = (uint8_t*)malloc(n_est ? n_est : 1u);
    if (est == NULL) return 1;
    dff_estado_fifo(d, DFF_ESTADO_TLUT, est, n_est);
    dff_estado_regfile(d, &ref);
    gxestado_iniciar(&g_es), gxestado_iniciar(&g_es2);
    gxpaq_iniciar(&g_p, &cfg);
    memset(g_kb, 0, sizeof g_kb); /* RKO (28/11/26 22:02) — T9.10a (R): el banco de la red empieza con el GxPaq (a 0, como el suyo) */
    gxor_iniciar(&g_o, &ref);
    for (pasada = 0; pasada < npasadas; pasada++) {
        cuentas_empezar(pasada == 0 ? (npasadas == 2 ? "fria" : modo) : "caliente");
        gxestado_restaurar_registro(&g_es, &ref), gxestado_restaurar_registro(&g_es2, &ref);
        if (strcmp(modo, "a169") == 0) /* 16:9 (EFB de 853×480, como gxtrad_flujo): los lotes se parten también por la clase del 16:9 */
            gxestado_ancho(&g_es, 1, 640.0f / 480.0f * 480.0f / 853.0f), gxestado_ancho(&g_es2, 1, 640.0f / 480.0f * 480.0f / 853.0f);
        g_o.dec.r = ref;
        un_frame(est, n_est, &rp.mem, -1, 0);
        for (f = 0; f < d->n_frames; f++) {
            const uint8_t* p;
            uint32_t n;
            dff_repro_frame_entero(&rp, f, &p, &n);
            if (estres && f > 0) {
                n = mutar(p, n, rp.ram, &rp.mem, DFF_RAM_TAM);
                p = g_fifo_mut;
                un_frame(p, n, &rp.mem, (long)f, 1);
                mut_contar_llamadas();
            } else {
                un_frame(p, n, &rp.mem, (long)f, estres);
            }
        }
        mal |= cuentas_escribir();
    }
    gxpaq_cerrar(&g_p);
    gxestado_cerrar(&g_es), gxestado_cerrar(&g_es2);
    gxor_cerrar(&g_o);
    free(est);
    dff_repro_cerrar(&rp);
    return mal;
}

/* ---- --sintetico: FIFO y DL al azar sobre una RAM de prueba ---- */
#define S_RAM 0x200000u
#define S_ARR 0x10000u   /* arrays: 0x10000-0x80000 */
#define S_DL 0x100000u   /* DL: 0x100000 + 0x4000·k */
#define S_NDL 12u
typedef struct SFmt {
    uint32_t vcd_lo, vcd_hi, va, vb, vc, base[12], paso[12];
    uint8_t vat;
} SFmt;
typedef struct SDl {
    SFmt fmt;
    uint32_t tam;
    uint32_t vtx_ini[4], vtx_len[4], nd; /* bytes de vértices de cada dibujo */
    uint32_t mut_fis[48], n_mut;   /* bytes de vértices que se pueden mutar sin romper la DL: física | clase << 28 (0 directo, 1 índice
                                    * de 8 bits, 2 índice de 16 bits: el byte alto) */
    int con_estado;
} SDl;
static uint32_t* s_mut;
static uint32_t* s_nmut;
static uint32_t s_mut_base;
static uint8_t* s_ram;
static SDl s_dl[S_NDL];

static void s_fmt(SFmt* f) {
    unsigned i;
    memset(f, 0, sizeof *f);
    f->vat = (uint8_t)azn(8);
    f->vcd_lo = (azn(3) == 0 ? 1u : 0u);
    for (i = 1; i <= 8; i++) f->vcd_lo |= (azn(6) == 0 ? 1u : 0u) << i;
    f->vcd_lo |= (1u + azn(3)) << 9;          /* POS siempre */
    f->vcd_lo |= azn(4) << 11;                /* NRM */
    f->vcd_lo |= azn(4) << 13 | azn(4) << 15; /* CLR0, CLR1 */
    for (i = 0; i < 8; i++) f->vcd_hi |= (azn(i + 2) == 0 ? 0u : azn(4)) << (2 * i);
    /* VAT válidos: componente 0-4, color 0-5 */
    f->va = azn(2) | azn(5) << 1 | azn(32) << 4 | azn(2) << 9 | azn(5) << 10 | azn(2) << 13 | azn(6) << 14 | azn(2) << 17 | azn(6) << 18 |
            azn(2) << 21 | azn(5) << 22 | azn(32) << 25 | 1u << 30 | azn(2) << 31;
    f->vb = azn(2) | azn(5) << 1 | azn(32) << 4 | azn(2) << 9 | azn(5) << 10 | azn(32) << 13 | azn(2) << 18 | azn(5) << 19 | azn(32) << 22 |
            azn(2) << 27 | azn(5) << 28;
    f->vc = azn(32) | azn(2) << 5 | azn(5) << 6 | azn(32) << 9 | azn(2) << 14 | azn(5) << 15 | azn(32) << 18 | azn(2) << 23 | azn(5) << 24 |
            azn(32) << 27;
    for (i = 0; i < 12; i++) f->base[i] = (S_ARR + azn(0x40000u)) | (azn(2) ? 0x80000000u : 0), f->paso[i] = azn(256);
}
static void s_fmt_poner(GxRegFile* r, const SFmt* f) {
    unsigned i;
    r->cp[0x50] = f->vcd_lo, r->cp[0x60] = f->vcd_hi;
    r->cp[0x70 + f->vat] = f->va, r->cp[0x80 + f->vat] = f->vb, r->cp[0x90 + f->vat] = f->vc;
    for (i = 0; i < 12; i++) r->cp[0xA0 + i] = f->base[i], r->cp[0xB0 + i] = f->paso[i];
}
static uint32_t s_cp(uint8_t* b, uint32_t m, unsigned reg, uint32_t v) {
    b[m++] = 0x08, b[m++] = (uint8_t)reg;
    b[m++] = (uint8_t)(v >> 24), b[m++] = (uint8_t)(v >> 16), b[m++] = (uint8_t)(v >> 8), b[m++] = (uint8_t)v;
    return m;
}
static uint32_t s_fmt_fifo(uint8_t* b, uint32_t m, const SFmt* f) {
    unsigned i;
    m = s_cp(b, m, 0x50, f->vcd_lo), m = s_cp(b, m, 0x60, f->vcd_hi);
    m = s_cp(b, m, 0x70 + f->vat, f->va), m = s_cp(b, m, 0x80 + f->vat, f->vb), m = s_cp(b, m, 0x90 + f->vat, f->vc);
    for (i = 0; i < 12; i++) m = s_cp(b, m, 0xA0 + i, f->base[i]), m = s_cp(b, m, 0xB0 + i, f->paso[i]);
    return m;
}
/* un dibujo con el formato f en b[m..]: devuelve el final; *vi y *vl = los bytes de sus vértices */
static uint32_t s_dibujo(uint8_t* b, uint32_t m, const SFmt* f, uint32_t* vi, uint32_t* vl) {
    GxRegFile r;
    GxVtxAttr at[GXDEC_NATTR];
    uint32_t vsz, n, v, a, j;
    static const uint8_t prims[8] = {0x80, 0x88, 0x90, 0x98, 0xA0, 0xA8, 0xB0, 0xB8};
    memset(&r, 0, sizeof r);
    s_fmt_poner(&r, f);
    vsz = gxdec_vtx(&r, f->vat, at);
    n = azn(4) == 0 ? azn(4) : 3 + azn(10);
    b[m++] = (uint8_t)(prims[azn(8)] | f->vat), b[m++] = (uint8_t)(n >> 8), b[m++] = (uint8_t)n;
    *vi = m, *vl = n * vsz;
    for (v = 0; v < n; v++)
        for (a = 0; a < GXDEC_NATTR; a++) {
            if (at[a].tipo == 0) continue;
            if (s_nmut != NULL && *s_nmut < 48 && azn(4) == 0) /* un byte (o un índice) mutable de este atributo */
                s_mut[(*s_nmut)++] = (s_mut_base + m + (at[a].tipo == 1 && a >= GXDEC_ATTR_POS ? azn(at[a].tam) : 0)) |
                                     (uint32_t)(a < GXDEC_ATTR_POS || at[a].tipo == 1 ? 0 : at[a].tipo - 1) << 28;
            if (a < GXDEC_ATTR_POS) { b[m++] = (uint8_t)(azn(8) == 0 ? azn(256) : azn(3) == 0 ? azn(64) : 3 * azn(10)); continue; }
            if (at[a].tipo == 1) {
                for (j = 0; j < at[a].tam; j++) b[m++] = (uint8_t)az();
            } else if (at[a].tipo == 2) {
                for (j = 0; j < at[a].tam; j++) b[m++] = (uint8_t)azn(40);
            } else {
                for (j = 0; j < at[a].tam; j += 2) {
                    const uint32_t x = azn(300);
                    b[m++] = (uint8_t)(x >> 8), b[m++] = (uint8_t)x;
                }
            }
        }
    return m;
}
static void s_dl_hacer(unsigned k) {
    SDl* d = &s_dl[k];
    uint8_t* b = s_ram + S_DL + 0x4000u * k;
    uint32_t m = 0, i, nd;
    s_fmt(&d->fmt);
    d->con_estado = k % 5u == 4u;
    nd = 1 + azn(4);
    d->nd = 0, d->n_mut = 0;
    s_mut = d->mut_fis, s_nmut = &d->n_mut, s_mut_base = S_DL + 0x4000u * k;
    for (i = 0; i < nd; i++) {
        if (d->con_estado && i == 1) { /* una orden de estado dentro: XF de la matriz 0 (la DL no se puede guardar) */
            uint32_t w, q;
            b[m++] = 0x10, w = 0x0000u, b[m++] = 0, b[m++] = 0, b[m++] = (uint8_t)(w >> 8), b[m++] = (uint8_t)w;
            q = az();
            b[m++] = (uint8_t)(q >> 24), b[m++] = (uint8_t)(q >> 16), b[m++] = (uint8_t)(q >> 8), b[m++] = (uint8_t)q;
        }
        m = s_dibujo(b, m, &d->fmt, &d->vtx_ini[d->nd], &d->vtx_len[d->nd]);
        d->vtx_ini[d->nd] += S_DL + 0x4000u * k, d->nd++;
    }
    while (m % 32u) b[m++] = 0;
    d->tam = m;
    s_mut = NULL, s_nmut = NULL;
}
/* una variación del formato que no cambia el tamaño del vértice (frac, formato del mismo tamaño, MTXIDX vecinos, base) */
static void s_variar(SFmt* f) {
    switch (azn(6)) {
    case 0: f->va ^= (1 + azn(31)) << 4; break;
    case 1: f->va ^= (1 + azn(31)) << 25; break;
    case 2: f->va = fn_fmt(f->va, 0x100u | (azn(2) ? 14u : 18u)); break;
    case 3: f->va = fn_fmt(f->va, azn(2) ? 1u : 22u); break;
    case 4: f->vcd_lo = fn_vcd(f->vcd_lo, azn(8)); break;
    default: { const unsigned i = azn(12); f->base[i] += f->paso[i]; } break;
    }
}

/* casos fijos de los sucesos de TLUT (S2), cada uno un frame: «L» carga (BP 0x64 = 0x6000 >> 5 y BP 0x65 en la ranura 0, 16 unidades),
 * «Ll» la misma carga con 17 unidades (más larga que la región), «P» precarga (BP 0x60), «D» un dibujo (TRIANGLES de 3, POS f32 XYZ directo,
 * siempre el mismo formato y estado). La red comprueba los cortes con su propia regla (suceso_bp). */
static uint32_t s_caso(uint8_t* b, const char* sec) {
    uint32_t m = 0, k;
    m = s_cp(b, m, 0x50, 1u << 9), m = s_cp(b, m, 0x60, 0), m = s_cp(b, m, 0x70, 1u | 4u << 1 | 1u << 30);
    for (; *sec; sec++) {
        if (*sec == 'L' || *sec == 'l') {
            const uint32_t v64 = 0x6000u >> 5, v65 = 0x200u | (sec[1] == 'l' ? 17u : 16u) << 10;
            if (sec[1] == 'l') sec++;
            b[m++] = 0x61, b[m++] = 0x64, b[m++] = (uint8_t)(v64 >> 16), b[m++] = (uint8_t)(v64 >> 8), b[m++] = (uint8_t)v64;
            b[m++] = 0x61, b[m++] = 0x65, b[m++] = (uint8_t)(v65 >> 16), b[m++] = (uint8_t)(v65 >> 8), b[m++] = (uint8_t)v65;
        } else if (*sec == 'P') {
            b[m++] = 0x61, b[m++] = 0x60, b[m++] = 0, b[m++] = 0, b[m++] = 0;
        } else if (*sec == 'D') {
            b[m++] = 0x90, b[m++] = 0, b[m++] = 3;
            for (k = 0; k < 9; k++) b[m++] = 0x3F, b[m++] = (uint8_t)(0x80 + k), b[m++] = 0, b[m++] = 0;
        }
    }
    return m;
}

static int sintetico_correr(uint32_t nframes) {
    static uint8_t fifo[1u << 20];
    GxMemView mem;
    uint32_t fr, k;
    int mal;
    s_ram = (uint8_t*)calloc(S_RAM, 1);
    if (s_ram == NULL) return 1;
    mem.base = s_ram, mem.size = S_RAM;
    for (k = S_ARR; k < 0x80000u; k++) s_ram[k] = (uint8_t)az();
    for (k = 0; k < S_NDL; k++) s_dl_hacer(k);
    g_modo = "sintetico", g_dff = "-";
    gxestado_iniciar(&g_es), gxestado_iniciar(&g_es2);
    gxpaq_iniciar(&g_p, NULL);
    memset(g_kb, 0, sizeof g_kb); /* RKO (28/11/26 22:02) — T9.10a (R) */
    gxor_iniciar(&g_o, NULL);
    cuentas_empezar("azar");
    {
        static const char* casos[] = {"LDLD", "LDPDLD", "LlDLlD", "LDLlDLD", "PLDLDPLD"};
        for (k = 0; k < sizeof casos / sizeof casos[0]; k++) un_frame(fifo, s_caso(fifo, casos[k]), &mem, -2 - (long)k, 0);
    }
    { /* caso fijo de la caché: una DL que lee un único elemento de POS (f32 XYZ, 12 bytes) que CRUZA un límite de 512 bytes; entre dos
       * frames cambia su último byte, que está en el bloque siguiente al de su primer byte: la entrada tiene que invalidarse */
        const uint32_t dl = 0x1F0000u, arr = 0x0F0000u + 512u - 4u;
        uint32_t m, t;
        uint8_t* d = s_ram + dl;
        d[0] = 0x90, d[1] = 0, d[2] = 3, d[3] = 0, d[4] = 0, d[5] = 0;
        memset(d + 6, 0, 26);
        for (k = 0; k < 12; k++) s_ram[arr + k] = (uint8_t)(0x40 + k);
        for (t = 0; t < 2; t++) {
            m = 0;
            m = s_cp(fifo, m, 0x50, 2u << 9), m = s_cp(fifo, m, 0x60, 0), m = s_cp(fifo, m, 0x70, 1u | 4u << 1 | 1u << 30);
            m = s_cp(fifo, m, 0xA0, arr), m = s_cp(fifo, m, 0xB0, 12);
            fifo[m++] = 0x40, fifo[m++] = (uint8_t)(dl >> 24), fifo[m++] = (uint8_t)(dl >> 16), fifo[m++] = (uint8_t)(dl >> 8), fifo[m++] = (uint8_t)dl;
            fifo[m++] = 0, fifo[m++] = 0, fifo[m++] = 0, fifo[m++] = 32;
            un_frame(fifo, m, &mem, -10 - (long)t, 0);
            s_ram[arr + 11] ^= 0x55;
        }
    }
    for (fr = 0; fr < nframes; fr++) {
        uint32_t m = 0, j, nl;
        /* matrices, numTexGens y MATINDEX */
        for (j = 0; j < 3; j++) {
            const uint32_t dir = azn(2) ? 3u * 4u * azn(10) : 0x400u + 9u * azn(10), nw = dir >= 0x400u ? 9u : 12u;
            uint32_t w;
            unsigned q;
            fifo[m++] = 0x10, w = ((nw - 1) << 16) | dir;
            fifo[m++] = (uint8_t)(w >> 24), fifo[m++] = (uint8_t)(w >> 16), fifo[m++] = (uint8_t)(w >> 8), fifo[m++] = (uint8_t)w;
            for (q = 0; q < nw; q++) {
                const uint32_t x = azn(3) ? 0x3F800000u + azn(1000) : az();
                fifo[m++] = (uint8_t)(x >> 24), fifo[m++] = (uint8_t)(x >> 16), fifo[m++] = (uint8_t)(x >> 8), fifo[m++] = (uint8_t)x;
            }
        }
        if (azn(4) == 0) { /* numTexGens */
            const uint32_t x = azn(9);
            fifo[m++] = 0x10, fifo[m++] = 0, fifo[m++] = 0, fifo[m++] = 0x10, fifo[m++] = 0x3F;
            fifo[m++] = 0, fifo[m++] = 0, fifo[m++] = 0, fifo[m++] = (uint8_t)x;
        }
        if (azn(3) == 0) m = s_cp(fifo, m, azn(2) ? 0x30 : 0x40, (uint32_t)(3 * azn(10)) << (6 * azn(4)) | (uint32_t)(3 * azn(10)));
        nl = 2 + azn(10);
        for (j = 0; j < nl; j++) {
            const uint32_t q = azn(28);
            if (q == 0) { /* copia del EFB o (a veces) precarga de TMEM: sucesos (cortan el lote; la precarga olvida las TLUT) */
                fifo[m++] = 0x61, fifo[m++] = azn(3) ? 0x52 : 0x60, fifo[m++] = 0, fifo[m++] = 0, fifo[m++] = (uint8_t)(1u << 3);
            } else if (q <= 2) { /* TEV: otro estado */
                const uint32_t x = az() & 0xFFFFFFu;
                fifo[m++] = 0x61, fifo[m++] = 0xC0, fifo[m++] = (uint8_t)(x >> 16), fifo[m++] = (uint8_t)(x >> 8), fifo[m++] = (uint8_t)x;
            } else if (q <= 6) { /* carga de TLUT (BP 0x64 + 0x65): la misma otra vez no corta (S2); otra, o más larga que su región, sí;
                                  * a veces repite exactamente la anterior y a veces deja 0x64 como estaba antes (la carga cambió la TMEM
                                  * con el registro igual: tiene que cortar igualmente) */
                static uint32_t u64 = 0x6000u >> 5, u65 = 0x200u | 16u << 10;
                uint32_t v64 = u64, v65 = u65;
                const uint32_t antes = g_o.dec.r.bp[0x64];
                if (azn(2)) {
                    const uint32_t dir = 0x6000u + 0x400u * azn(2), sl = azn(3) == 0 ? 16u + azn(2) : azn(3);
                    const uint32_t tm = sl < 16u ? 0x200u + 16u * sl : 0x300u + 64u * (sl - 16u), n = azn(6) == 0 ? (sl < 16u ? 17u : 65u) : (sl < 16u ? 16u : 64u);
                    v65 = tm | n << 10, v64 = dir >> 5;
                }
                u64 = v64, u65 = v65;
                fifo[m++] = 0x61, fifo[m++] = 0x64, fifo[m++] = (uint8_t)(v64 >> 16), fifo[m++] = (uint8_t)(v64 >> 8), fifo[m++] = (uint8_t)v64;
                fifo[m++] = 0x61, fifo[m++] = 0x65, fifo[m++] = (uint8_t)(v65 >> 16), fifo[m++] = (uint8_t)(v65 >> 8), fifo[m++] = (uint8_t)v65;
                if (azn(3) == 0) /* 0x64 vuelve a un valor anterior (el del registro al empezar el frame u otro) */
                    v64 = azn(2) ? antes : (0x6000u + 0x400u * azn(2)) >> 5,
                    fifo[m++] = 0x61, fifo[m++] = 0x64, fifo[m++] = (uint8_t)(v64 >> 16), fifo[m++] = (uint8_t)(v64 >> 8), fifo[m++] = (uint8_t)v64;
            } else if (q <= 9) { /* unas palabras sueltas de matrices (posición/textura o normal) en cualquier sitio (no corta) */
                const uint32_t nw = 1u + azn(4), dir = azn(2) ? azn(0x10Cu) : 0x400u + azn(0x68u), w = ((nw - 1u) << 16) | dir;
                unsigned qq;
                fifo[m++] = 0x10, fifo[m++] = (uint8_t)(w >> 24), fifo[m++] = (uint8_t)(w >> 16), fifo[m++] = (uint8_t)(w >> 8), fifo[m++] = (uint8_t)w;
                for (qq = 0; qq < nw; qq++) {
                    const uint32_t x = azn(2) ? 0x3F800000u : az();
                    fifo[m++] = (uint8_t)(x >> 24), fifo[m++] = (uint8_t)(x >> 16), fifo[m++] = (uint8_t)(x >> 8), fifo[m++] = (uint8_t)x;
                }
            } else if (q <= 11) { /* una matriz entre dibujos (no corta) */
                const uint32_t x = 0x3F800000u + azn(100);
                fifo[m++] = 0x10, fifo[m++] = 0, fifo[m++] = 0, fifo[m++] = 0, fifo[m++] = (uint8_t)(4u * 3u * azn(10));
                fifo[m++] = (uint8_t)(x >> 24), fifo[m++] = (uint8_t)(x >> 16), fifo[m++] = (uint8_t)(x >> 8), fifo[m++] = (uint8_t)x;
            } else if (q <= 13) { /* RKO (28/11/26 21:57) — T9.10a (R): BP 0xE0-0xE1 (registro TEV 0 / konst 0, misma dirección): 12 = konst al azar y
                                   * luego el registro con un valor fijo (bp[] queda igual pero la konst cambió: tiene que cortar); 13 = una
                                   * escritura al azar de cualquiera de los dos */
                const uint32_t rg = 0xE0u + azn(2), k = 0x800000u | (az() & 0xFF0FFu), x = q == 12 ? 0x000123u : (az() & 0xFFFFFFu);
                if (q == 12) fifo[m++] = 0x61, fifo[m++] = (uint8_t)rg, fifo[m++] = (uint8_t)(k >> 16), fifo[m++] = (uint8_t)(k >> 8), fifo[m++] = (uint8_t)k;
                fifo[m++] = 0x61, fifo[m++] = (uint8_t)rg, fifo[m++] = (uint8_t)(x >> 16), fifo[m++] = (uint8_t)(x >> 8), fifo[m++] = (uint8_t)x;
            }
            if (azn(6) == 0) { /* un dibujo directo en la FIFO */
                SFmt f;
                uint32_t vi, vl;
                s_fmt(&f);
                m = s_fmt_fifo(fifo, m, &f);
                m = s_dibujo(fifo, m, &f, &vi, &vl);
            } else { /* una DL (a veces la misma dos veces seguidas con el formato variado) */
                const unsigned kd = azn(S_NDL);
                SFmt f = s_dl[kd].fmt;
                const uint32_t dir = S_DL + 0x4000u * kd;
                unsigned veces = azn(4) == 0 ? 2 : 1, t;
                for (t = 0; t < veces; t++) {
                    if (azn(10) == 0 || (t == 1 && azn(2))) s_variar(&f);
                    m = s_fmt_fifo(fifo, m, &f);
                    fifo[m++] = 0x40;
                    fifo[m++] = (uint8_t)(dir >> 24), fifo[m++] = (uint8_t)(dir >> 16), fifo[m++] = (uint8_t)(dir >> 8), fifo[m++] = (uint8_t)dir;
                    fifo[m++] = (uint8_t)(s_dl[kd].tam >> 24), fifo[m++] = (uint8_t)(s_dl[kd].tam >> 16), fifo[m++] = (uint8_t)(s_dl[kd].tam >> 8),
                    fifo[m++] = (uint8_t)s_dl[kd].tam;
                }
            }
        }
        un_frame(fifo, m, &mem, (long)fr, 0);
        /* entre frames: bytes de arrays y de vértices de DL; a veces una DL nueva en el mismo sitio */
        for (j = 0; j < (azn(2) ? 1u : 0u); j++) {
            const unsigned q = azn(3);
            if (q == 0) s_ram[S_ARR + azn(0x50000u)] ^= (uint8_t)(1 + azn(255)), C.mut[1]++;
            else if (q == 1) {
                const SDl* d = &s_dl[azn(S_NDL)];
                if (d->n_mut) {
                    const uint32_t x = d->mut_fis[azn(d->n_mut)], fis = x & 0x0FFFFFFFu, cl = x >> 28;
                    if (cl == 0) s_ram[fis] ^= (uint8_t)(1 + azn(255));
                    else if (cl == 1) s_ram[fis] = (uint8_t)azn(40);
                    else {
                        const uint32_t i = azn(300);
                        s_ram[fis] = (uint8_t)(i >> 8), s_ram[fis + 1] = (uint8_t)i;
                    }
                    C.mut[2]++;
                }
            } else if (azn(8) == 0) {
                s_dl_hacer(azn(S_NDL)), C.mut[3]++;
            }
        }
        /* y con la misma RAM sin tocar, una DL repetida en el frame siguiente sigue igual: lo que no cambia, acierta */
    }
    mal = cuentas_escribir();
    fprintf(stderr, "sintetico: censo del oráculo: dibujos %llu vacíos %llu prims %llu/%llu/%llu nbt %llu nbt3 %llu frac %llu/%llu\n",
            (unsigned long long)g_o.censo.dibujos, (unsigned long long)g_o.censo.dibujos_vacios, (unsigned long long)g_o.censo.prims[0],
            (unsigned long long)g_o.censo.prims[1], (unsigned long long)g_o.censo.prims[2], (unsigned long long)g_o.censo.nbt,
            (unsigned long long)g_o.censo.nbt3, (unsigned long long)g_o.censo.frac_no0[0], (unsigned long long)g_o.censo.frac_no0[1]);
    gxpaq_cerrar(&g_p);
    gxestado_cerrar(&g_es), gxestado_cerrar(&g_es2);
    gxor_cerrar(&g_o);
    free(s_ram);
    return mal;
}

int main(int argc, char** argv) {
    static Dff d;
    const char* modos[8] = {"normal", "sincache", "estres", "paleta8", "hashdec", "a169"};
    unsigned n_modos = 6, i, j, n_rutas = 0, cap = 0, abiertos = 0;
    char** rutas = NULL;
    long sintetico = -1;
    int a, mal = 0;
    for (a = 1; a < argc; a++) {
        if (strcmp(argv[a], "--modos") == 0 && a + 1 < argc) {
            char* s = argv[++a];
            n_modos = 0;
            for (char* t = strtok(s, ","); t != NULL && n_modos < 8; t = strtok(NULL, ",")) modos[n_modos++] = t;
        } else if (strcmp(argv[a], "--semilla") == 0 && a + 1 < argc) {
            g_s = strtoull(argv[++a], NULL, 0);
        } else if (strcmp(argv[a], "--sintetico") == 0 && a + 1 < argc) {
            sintetico = atol(argv[++a]);
        } else if (strcmp(argv[a], "--lista") == 0 && a + 1 < argc) {
            FILE* l = fopen(argv[++a], "r");
            char linea[4096];
            if (l == NULL) return fprintf(stderr, "gxpaq_red: no puedo leer %s\n", argv[a]), 2;
            while (fgets(linea, sizeof linea, l) != NULL) {
                size_t n = strcspn(linea, "\r\n");
                linea[n] = '\0';
                if (n == 0 || linea[0] == '#') continue;
                if (n_rutas == cap) rutas = (char**)realloc(rutas, (cap = cap ? 2u * cap : 64u) * sizeof *rutas);
                rutas[n_rutas] = (char*)malloc(n + 1);
                memcpy(rutas[n_rutas++], linea, n + 1);
            }
            fclose(l);
        } else if (argv[a][0] == '-') {
            fprintf(stderr, "uso: %s [--modos normal,sincache,estres,paleta8,hashdec,a169] [--semilla S] [--lista F] FICHERO.dff… | --sintetico N\n", argv[0]);
            return 2;
        } else {
            if (n_rutas == cap) rutas = (char**)realloc(rutas, (cap = cap ? 2u * cap : 64u) * sizeof *rutas);
            rutas[n_rutas++] = argv[a];
        }
    }
    {
        unsigned c, nd = 0;
        for (c = 0; c < GXPAQ_NREG; c++) {
            const int mia = c < 0x100 ? bp_blanco(c) : c < 0x200 ? cp_blanco(c - 0x100) : c < 0x880 ? xfm_blanco(c - 0x200) :
                            (c >= 0x900 && c < 0x958) ? xfr_blanco(c - 0x900) : 0;
            if (mia != (gxpaq_lista_blanca(c) != 0)) {
                if (nd++ < 8) fprintf(stderr, "LISTA BLANCA: código %03x: red %d, gxpaq %d\n", c, mia, gxpaq_lista_blanca(c) != 0);
                mal = 1;
            }
        }
    }
    printf("#modo\tdff\tpasada\tframes\trc_mal\trc_distinto\tprims\tvertices\tdifs\tframes_dif\tdib_en_lote\tlotes\tlote_mal(dos,orden,clase,disp,reg,suceso,estado)\tmut(M1..M7/dl_llamada)\tcache(aciertos,fallos,invalidadas)\testado_dif\n");
    if (sintetico >= 0) return sintetico_correr((uint32_t)sintetico);
    for (i = 0; i < n_rutas; i++) {
        if (dff_abrir(&d, rutas[i]) != DFF_OK) {
            fprintf(stderr, "gxpaq_red: %s: %s\n", rutas[i], d.error);
            mal = 1;
            continue;
        }
        abiertos++;
        for (j = 0; j < n_modos; j++) mal |= pasar_dff(modos[j], rutas[i], &d);
        dff_cerrar(&d);
    }
    if (abiertos == 0) {
        fprintf(stderr, "gxpaq_red: ningún .dff (son datos del juego: no se versionan)\n");
        return 77;
    }
    return mal;
}
